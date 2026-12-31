// ==WindhawkMod==
// @id              tray-icon-toggle
// @name            Tray Icon Toggle
// @description     Hide tray icons you never use from the hidden icons menu: right-click its arrow (^) and turn them off
// @description:es   Quita del menú de iconos ocultos los iconos de la bandeja que nunca usas: haz clic derecho en la flecha (^) y desactívalos
// @description:pt-BR Tire do menu de ícones ocultos os ícones da bandeja que você nunca usa: clique com o botão direito na seta (^) e desligue cada um
// @description:fr   Retirez du menu des icônes cachées celles que vous n’utilisez jamais : faites un clic droit sur la flèche (^) et désactivez-les
// @description:de   Nie genutzte Infobereichssymbole aus dem Menü der ausgeblendeten Symbole entfernen: Rechtsklick auf den Pfeil (^) und ausschalten
// @description:it   Togli dal menu delle icone nascoste quelle che non usi mai: fai clic destro sulla freccia (^) e disattivale
// @description:nl   Haal systeemvakpictogrammen die je nooit gebruikt uit het menu met verborgen pictogrammen: klik met rechts op het pijltje (^) en zet ze uit
// @description:pl   Usuń z menu ukrytych ikon te, których nigdy nie używasz: kliknij prawym przyciskiem strzałkę (^) i je wyłącz
// @description:ru   Уберите из меню скрытых значков те, которыми не пользуетесь: щёлкните правой кнопкой по стрелке (^) и отключите их
// @description:uk   Приберіть з меню прихованих піктограм ті, якими не користуєтеся: клацніть правою кнопкою стрілку (^) і вимкніть їх
// @description:tr   Hiç kullanmadığınız simgeleri gizli simgeler menüsünden kaldırın: oka (^) sağ tıklayıp kapatın
// @description:zh-CN 从隐藏图标菜单中去掉你从不使用的托盘图标：右键单击箭头 (^)，将其关闭即可
// @description:zh-TW 從隱藏圖示功能表中移除你從不使用的系統匣圖示：以滑鼠右鍵按一下箭頭 (^)，將其關閉即可
// @description:ja   隠れているアイコンのメニューから、使わないトレイ アイコンを消せます。矢印 (^) を右クリックしてオフにするだけです
// @description:ko   숨겨진 아이콘 메뉴에서 쓰지 않는 트레이 아이콘을 없애세요. 화살표(^)를 마우스 오른쪽 버튼으로 클릭하고 끄면 됩니다
// @version         1.3
// @author          Leandro Ribeiro
// @homepage        https://leandroribeiro.dev/
// @github          https://github.com/leandroribeir0
// @include         explorer.exe
// @architecture    x86-64
// @license         GPL-3.0-only
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lversion -lgdi32 -lgdiplus -ldwmapi -lshlwapi -lshell32 -ld2d1 -ldwrite -lshcore
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.

// ==WindhawkModReadme==
/*
# Tray Icon Toggle

Choose which icons show up in the hidden icons menu, the one that opens from the
`^` next to the clock. Right-click the arrow, turn an app off, and its icon is
gone from the menu.

![Demo](https://raw.githubusercontent.com/LeandroRibeir0/tray-icon-toggle/main/docs/demo-1.2.gif)

## How to use it

1. **Right-click the `^`.** The menu opens with a list of your apps next to it.
2. **Turn off the apps you don't want to see.** Their icons leave the menu right
   away.
3. **Click anywhere else** to close it.

If the menu is already open, you can also right-click any empty spot in it.

To bring an icon back, open the list again and turn the app on. The reset button
at the top brings every icon back at once. There's no undo.

### What's in the list

The list has two tabs.

**Running** has the apps with an icon in the menu right now. The ones you've
hidden stay here while they're running, so you can always bring them back.

**Other apps** has everything else you have installed that has ever put an icon
in the tray. You can hide one of these before it even starts.

## Good to know

- Hiding an icon doesn't close the app. It keeps running as usual.
- Only the hidden icons menu changes. Icons on the taskbar itself stay where they
  are, and you can still drag icons between the two.
- If you disable or uninstall the mod, every icon comes back right away.
- The list follows your Windows theme, accent color, language and animation
  settings. You can also choose the theme and the language yourself in the mod's
  settings. It comes in 15 languages and uses English for the rest.
- If the list opens when you don't mean it to, the settings can make the
  right-click work only while you hold Ctrl, Shift or Alt.
- It works with the taskbar on any side of the screen.

## Compatibility

Windows 11 only. I use it on version 26H2 (build 26300). On versions older than
24H2, icons are matched by the app's name instead of its executable, which is
less exact, and Windows' own icons, such as Bluetooth, aren't in the list.

The mod hooks into internal parts of the taskbar, so a Windows update can break
it.

## Something not working?

[Report it with this form](https://github.com/LeandroRibeir0/tray-icon-toggle/issues/new?template=problem.yml).
It asks for your Windows version and shows how to get the log, which usually
points to the cause. You need a GitHub account to send it.

## Have an idea?

[Share it with this form](https://github.com/LeandroRibeir0/tray-icon-toggle/issues/new?template=suggestion.yml).
You can suggest a feature or just tell me what you think of the mod. You need a
GitHub account for this one too.

## Why I made it

My hidden icons menu kept filling up with icons I never click. Windows lets you
move them between the taskbar and that menu, but not get rid of them. The mod
I'd been using for this wanted each app's executable name typed into its
settings, so I made one where you just flip a switch.

## Similar mods

[Disable Tray Icons](https://windhawk.net/mods/disable-tray-icons) stops an app
from creating its icon at all, so it's gone from the taskbar too. You type the
executable names in its settings.

[System Tray Folders](https://windhawk.net/mods/system-tray-folders) sorts the
icons in the same menu into folders.

[Nested Tray Drawer](https://windhawk.net/mods/nested-tray-drawer) moves the icons
you drag onto its arrow into a second drawer.

The last two keep every icon within reach. This one is for the icons you never
want to see.

I tested this mod together with Nested Tray Drawer 0.1.14. If you have a problem
using both,
[report it](https://github.com/LeandroRibeir0/tray-icon-toggle/issues/new?template=problem.yml).
With System Tray Folders, use one at a time.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- theme: auto
  $name: Theme
  $name:es: Tema
  $name:pt-BR: Tema
  $name:fr: Thème
  $name:de: Design
  $name:it: Tema
  $name:nl: Thema
  $name:pl: Motyw
  $name:ru: Тема
  $name:uk: Тема
  $name:tr: Tema
  $name:zh-CN: 主题
  $name:zh-TW: 佈景主題
  $name:ja: テーマ
  $name:ko: 테마
  $options:
  - auto: Follow Windows
  - light: Light
  - dark: Dark
  $options:es:
  - auto: Según Windows
  - light: Claro
  - dark: Oscuro
  $options:pt-BR:
  - auto: Seguir o Windows
  - light: Claro
  - dark: Escuro
  $options:fr:
  - auto: Suivre Windows
  - light: Clair
  - dark: Sombre
  $options:de:
  - auto: Wie Windows
  - light: Hell
  - dark: Dunkel
  $options:it:
  - auto: Come Windows
  - light: Chiaro
  - dark: Scuro
  $options:nl:
  - auto: Windows volgen
  - light: Licht
  - dark: Donker
  $options:pl:
  - auto: Zgodnie z Windows
  - light: Jasny
  - dark: Ciemny
  $options:ru:
  - auto: Как в Windows
  - light: Светлая
  - dark: Тёмная
  $options:uk:
  - auto: Як у Windows
  - light: Світла
  - dark: Темна
  $options:tr:
  - auto: Windows ile aynı
  - light: Açık
  - dark: Koyu
  $options:zh-CN:
  - auto: 跟随 Windows
  - light: 浅色
  - dark: 深色
  $options:zh-TW:
  - auto: 跟隨 Windows
  - light: 淺色
  - dark: 深色
  $options:ja:
  - auto: Windows に合わせる
  - light: ライト
  - dark: ダーク
  $options:ko:
  - auto: Windows 설정 따르기
  - light: 밝게
  - dark: 어둡게
- language: auto
  $name: Language
  $name:es: Idioma
  $name:pt-BR: Idioma
  $name:fr: Langue
  $name:de: Sprache
  $name:it: Lingua
  $name:nl: Taal
  $name:pl: Język
  $name:ru: Язык
  $name:uk: Мова
  $name:tr: Dil
  $name:zh-CN: 语言
  $name:zh-TW: 語言
  $name:ja: 言語
  $name:ko: 언어
  $options:
  - auto: Follow Windows
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
  $options:es:
  - auto: Según Windows
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
  $options:pt-BR:
  - auto: Seguir o Windows
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
  $options:fr:
  - auto: Suivre Windows
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
  $options:de:
  - auto: Wie Windows
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
  $options:it:
  - auto: Come Windows
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
  $options:nl:
  - auto: Windows volgen
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
  $options:pl:
  - auto: Zgodnie z Windows
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
  $options:ru:
  - auto: Как в Windows
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
  $options:uk:
  - auto: Як у Windows
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
  $options:tr:
  - auto: Windows ile aynı
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
  $options:zh-CN:
  - auto: 跟随 Windows
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
  $options:zh-TW:
  - auto: 跟隨 Windows
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
  $options:ja:
  - auto: Windows に合わせる
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
  $options:ko:
  - auto: Windows 설정 따르기
  - en: English
  - es: Español
  - pt-BR: Português (Brasil)
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - nl: Nederlands
  - pl: Polski
  - ru: Русский
  - uk: Українська
  - tr: Türkçe
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
  - ja: 日本語
  - ko: 한국어
- key: none
  $name: Key to hold
  $name:es: Tecla que mantener pulsada
  $name:pt-BR: Tecla para segurar
  $name:fr: Touche à maintenir
  $name:de: Zu haltende Taste
  $name:it: Tasto da tenere premuto
  $name:nl: Toets om ingedrukt te houden
  $name:pl: Klawisz do przytrzymania
  $name:ru: Удерживаемая клавиша
  $name:uk: Клавіша для утримання
  $name:tr: Basılı tutulacak tuş
  $name:zh-CN: 需按住的键
  $name:zh-TW: 需按住的按鍵
  $name:ja: 押し続けるキー
  $name:ko: 누르고 있을 키
  $description: The right-click opens the list only while this key is held
  $description:es: El clic derecho solo abre la lista mientras se mantiene pulsada esta tecla
  $description:pt-BR: O clique com o botão direito só abre a lista com esta tecla pressionada
  $description:fr: Le clic droit n’ouvre la liste que si cette touche est maintenue
  $description:de: Der Rechtsklick öffnet die Liste nur, solange diese Taste gedrückt ist
  $description:it: Il clic destro apre l’elenco solo mentre si tiene premuto questo tasto
  $description:nl: Rechtsklikken opent de lijst alleen als je deze toets ingedrukt houdt
  $description:pl: Kliknięcie prawym przyciskiem otwiera listę tylko przy wciśniętym tym klawiszu
  $description:ru: Щелчок правой кнопкой открывает список, только пока удерживается эта клавиша
  $description:uk: Клацання правою кнопкою відкриває список, лише поки утримується ця клавіша
  $description:tr: Sağ tıklama, listeyi yalnızca bu tuş basılıyken açar
  $description:zh-CN: 仅在按住此键时，右键单击才会打开列表
  $description:zh-TW: 只有按住此按鍵時，按一下滑鼠右鍵才會開啟清單
  $description:ja: このキーを押している間だけ、右クリックで一覧が開きます
  $description:ko: 이 키를 누르고 있을 때만 오른쪽 클릭으로 목록이 열립니다
  $options:
  - none: None
  - ctrl: Ctrl
  - shift: Shift
  - alt: Alt
  $options:es:
  - none: Ninguna
  - ctrl: Ctrl
  - shift: Mayús
  - alt: Alt
  $options:pt-BR:
  - none: Nenhuma
  - ctrl: Ctrl
  - shift: Shift
  - alt: Alt
  $options:fr:
  - none: Aucune
  - ctrl: Ctrl
  - shift: Maj
  - alt: Alt
  $options:de:
  - none: Keine
  - ctrl: Strg
  - shift: Umschalt
  - alt: Alt
  $options:it:
  - none: Nessuno
  - ctrl: Ctrl
  - shift: Maiusc
  - alt: Alt
  $options:nl:
  - none: Geen
  - ctrl: Ctrl
  - shift: Shift
  - alt: Alt
  $options:pl:
  - none: Brak
  - ctrl: Ctrl
  - shift: Shift
  - alt: Alt
  $options:ru:
  - none: Нет
  - ctrl: Ctrl
  - shift: Shift
  - alt: Alt
  $options:uk:
  - none: Немає
  - ctrl: Ctrl
  - shift: Shift
  - alt: Alt
  $options:tr:
  - none: Yok
  - ctrl: Ctrl
  - shift: Shift
  - alt: Alt
  $options:zh-CN:
  - none: 无
  - ctrl: Ctrl
  - shift: Shift
  - alt: Alt
  $options:zh-TW:
  - none: 無
  - ctrl: Ctrl
  - shift: Shift
  - alt: Alt
  $options:ja:
  - none: なし
  - ctrl: Ctrl
  - shift: Shift
  - alt: Alt
  $options:ko:
  - none: 없음
  - ctrl: Ctrl
  - shift: Shift
  - alt: Alt
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <d2d1.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <shlobj.h>
#include <shellscalingapi.h>
#include <shlwapi.h>
#include <windowsx.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

using std::max;
using std::min;
#include <gdiplus.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

using namespace winrt::Windows::UI::Xaml;
namespace wf = winrt::Windows::Foundation;
namespace wfc = winrt::Windows::Foundation::Collections;

std::atomic<bool> g_unloading;

enum class Theme { Windows, Light, Dark };

struct {
    std::atomic<Theme> theme;
    std::atomic<LANGID> language;  // 0 for the one of Windows
    std::atomic<int> key;          // to hold for the right-click, 0 for none
} g_settings;

void LoadSettings() {
    using WindhawkUtils::StringSetting;
    auto theme = StringSetting::make(L"theme");
    g_settings.theme = !wcscmp(theme, L"light")  ? Theme::Light
                       : !wcscmp(theme, L"dark") ? Theme::Dark
                                                 : Theme::Windows;
    // An empty name would be the neutral language.
    auto language = StringSetting::make(L"language");
    g_settings.language = *language && wcscmp(language, L"auto")
                              ? LANGIDFROMLCID(LocaleNameToLCID(language, 0))
                              : 0;
    auto key = StringSetting::make(L"key");
    g_settings.key = !wcscmp(key, L"ctrl")    ? VK_CONTROL
                     : !wcscmp(key, L"shift") ? VK_SHIFT
                     : !wcscmp(key, L"alt")   ? VK_MENU
                                              : 0;
}

bool IsKeyHeld() {
    int key = g_settings.key;
    return !key || GetAsyncKeyState(key) < 0;
}

////////////////////////////////////////////////////////////////////////////////
// Strings

std::wstring Trim(std::wstring const& s) {
    size_t a = s.find_first_not_of(L" \t\r\n");
    if (a == std::wstring::npos) {
        return L"";
    }
    size_t b = s.find_last_not_of(L" \t\r\n");
    return s.substr(a, b - a + 1);
}

std::wstring FirstLine(std::wstring const& s) {
    return Trim(s.substr(0, s.find_first_of(L"\r\n")));
}

// No-break and other fixed-width spaces that apps put in tooltips.
bool IsOddSpace(WCHAR c) {
    return c == 0xA0 || c == 0x2007 || c == 0x202F;
}

WCHAR FoldChar(WCHAR c) {
    return IsOddSpace(c) ? L' ' : towlower(c);
}

bool ContainsI(std::wstring_view haystack, std::wstring_view needle) {
    if (needle.empty() || haystack.size() < needle.size()) {
        return false;
    }
    for (size_t i = 0; i + needle.size() <= haystack.size(); i++) {
        size_t j = 0;
        while (j < needle.size() &&
               FoldChar(haystack[i + j]) == FoldChar(needle[j])) {
            j++;
        }
        if (j == needle.size()) {
            return true;
        }
    }
    return false;
}

// Longest name the list shows from a tooltip or a Store package.
constexpr size_t kMaxDisplayName = 32;

std::wstring NormalizeSpaces(std::wstring const& raw) {
    std::wstring text;
    for (WCHAR c : FirstLine(raw)) {
        if (IsOddSpace(c) || c == L'\t') {
            c = L' ';
        }
        if (c != L' ' || text.empty() || text.back() != L' ') {
            text.push_back(c);
        }
    }
    return Trim(text);
}

// Drops a status suffix ("Steam - Sincronizando", "AltSnap (Off)") and a name
// said twice ("PowerToys Awake PowerToys Awake").
std::wstring DropStatus(std::wstring text) {
    for (PCWSTR dash : {L" - ", L" \u2013 ", L" \u2014 "}) {
        if (size_t pos = text.find(dash); pos != std::wstring::npos) {
            text = Trim(text.substr(0, pos));
        }
    }
    if (text.size() % 2 == 1) {
        size_t half = text.size() / 2;
        if (text[half] == L' ' &&
            text.compare(0, half, text, half + 1, half) == 0) {
            text.resize(half);
        }
    }
    if (!text.empty() && text.back() == L')') {
        if (size_t open = text.rfind(L" ("); open != std::wstring::npos) {
            text = Trim(text.substr(0, open));
        }
    }
    return text;
}

bool IsVersionWord(std::wstring const& word) {
    if (_wcsicmp(word.c_str(), L"version") == 0 ||
        _wcsicmp(word.c_str(), L"vers\u00e3o") == 0) {
        return true;
    }
    // A bare number isn't a version: "Office 365" and "Windows 11" keep it.
    size_t start = word.size() > 1 && towlower(word[0]) == L'v' ? 1 : 0;
    if (word.size() <= start || !iswdigit(word[start]) ||
        (start == 0 && word.find(L'.') == std::wstring::npos)) {
        return false;
    }
    return std::all_of(word.begin() + start, word.end(),
                       [](WCHAR c) { return iswdigit(c) || c == L'.'; });
}

// "Handy v0.9.8" -> "Handy", "Core Temp version 1.18" -> "Core Temp".
std::wstring DropVersion(std::wstring text) {
    for (int pass = 0; pass < 2; pass++) {
        size_t space = text.find_last_of(L' ');
        if (space == std::wstring::npos || !IsVersionWord(text.substr(space + 1))) {
            break;
        }
        text = Trim(text.substr(0, space));
    }
    return text;
}

// A script or document ("Untitled.ahk") names a file, not the app; names
// like "Paint.NET" or "Node.js" aren't files.
bool IsFileName(std::wstring const& text) {
    size_t dot = text.find_last_of(L'.');
    if (dot == std::wstring::npos) {
        return false;
    }
    std::wstring ext = text.substr(dot + 1);
    for (PCWSTR fileExt : {L"ahk", L"ah2", L"txt", L"log", L"ini", L"ps1", L"bat",
                           L"cmd", L"py", L"pyw", L"vbs", L"exe", L"lnk", L"json",
                           L"xml", L"md"}) {
        if (_wcsicmp(ext.c_str(), fileExt) == 0) {
            return true;
        }
    }
    return false;
}

// A display name from tooltip text ("Definições da NVIDIA", "Handy v0.9.8"),
// or empty if it doesn't read as a name ("Clique esquerdo: Laragon...").
std::wstring CleanDisplayName(std::wstring const& raw) {
    std::wstring text = DropVersion(DropStatus(NormalizeSpaces(raw)));
    if (IsFileName(text) || text.size() < 2 || text.size() > kMaxDisplayName ||
        text.find_first_of(L":\\/") != std::wstring::npos) {
        return L"";
    }
    return text;
}

// "PowerToys.Awake" -> "PowerToys Awake" for names that are really IDs.
std::wstring UndotName(std::wstring name) {
    if (name.find(L' ') == std::wstring::npos) {
        std::replace_if(
            name.begin(), name.end(),
            [](WCHAR c) { return c == L'.' || c == L'_'; }, L' ');
    }
    return name;
}

////////////////////////////////////////////////////////////////////////////////
// Tray history: apps that ever had a tray icon, from
// HKCU\Control Panel\NotifyIconSettings

struct TrayApp {
    std::wstring key;                  // lowercase file name, "discord.exe"
    std::wstring id;                   // tells apart programs with that name
    std::vector<std::wstring> paths;   // lowercase, as the history keeps them
    bool hosted = false;               // an icon of Windows itself
    std::wstring name;
    std::vector<std::wstring> names;     // exact names the app goes by
    std::vector<std::wstring> products;  // its product name, often shared
    std::vector<std::wstring> tokens;  // matched against tray icon labels
    std::vector<BYTE> png;             // icon snapshot
    std::wstring path;
};

std::wstring ResolveKnownFolderPath(std::wstring const& path) {
    // Paths start with a known folder ID: "{6D809377-...}\Discord\...".
    size_t close = path.find(L'}');
    if (path.empty() || path[0] != L'{' || close == std::wstring::npos) {
        return path;
    }
    GUID id;
    PWSTR folder = nullptr;
    if (FAILED(CLSIDFromString(path.substr(0, close + 1).c_str(), &id)) ||
        FAILED(SHGetKnownFolderPath(id, 0, nullptr, &folder))) {
        return path;
    }
    std::wstring result = folder + path.substr(close + 1);
    CoTaskMemFree(folder);
    return result;
}

std::wstring VersionString(std::vector<BYTE>& info, PCWSTR field) {
    struct LangCp {
        WORD lang, cp;
    }* trans = nullptr;
    UINT len = 0;
    if (info.empty() ||
        !VerQueryValue(info.data(), L"\\VarFileInfo\\Translation",
                       (void**)&trans, &len) ||
        len < sizeof(LangCp)) {
        return L"";
    }
    WCHAR query[96];
    swprintf_s(query, L"\\StringFileInfo\\%04x%04x\\%s", trans->lang,
               trans->cp, field);
    WCHAR* value = nullptr;
    if (!VerQueryValue(info.data(), query, (void**)&value, &len) || !len) {
        return L"";
    }
    return Trim(value);
}

std::string ReadTextFile(std::wstring const& path) {
    HANDLE file = CreateFile(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                             OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return "";
    }
    std::string text;
    LARGE_INTEGER size;
    if (GetFileSizeEx(file, &size) && size.QuadPart < 4 * 1024 * 1024) {
        text.resize((size_t)size.QuadPart);
        DWORD read = 0;
        ReadFile(file, text.data(), (DWORD)text.size(), &read, nullptr);
        text.resize(read);
    }
    CloseHandle(file);
    return text;
}

// Value of the first attr="..." at or after pos, within the same element.
std::string XmlAttr(std::string const& xml, size_t pos, char const* attr) {
    size_t end = xml.find('>', pos);
    std::string key = std::string(attr) + "=\"";
    for (size_t at = xml.find(key, pos); at != std::string::npos && at < end;
         at = xml.find(key, at + 1)) {
        // A whole attribute name: after a space, tab or line break.
        if (at > 0 && isspace((unsigned char)xml[at - 1])) {
            at += key.size();
            return xml.substr(at, xml.find('"', at) - at);
        }
    }
    return "";
}

// The DisplayName a package manifest gives the app that runs rel (a path
// inside the package), else the package's own; may be an "ms-resource:".
std::string ManifestDisplayName(std::string const& xml, std::string const& rel) {
    for (size_t pos = 0; (pos = xml.find("<Application ", pos)) != std::string::npos;
         pos++) {
        if (_stricmp(XmlAttr(xml, pos, "Executable").c_str(), rel.c_str()) == 0) {
            size_t visual = xml.find("VisualElements", pos);
            std::string value =
                visual == std::string::npos ? "" : XmlAttr(xml, visual, "DisplayName");
            if (!value.empty()) {
                return value;
            }
            break;
        }
    }
    size_t open = xml.find("<DisplayName>");
    if (open == std::string::npos) {
        return "";
    }
    open += 13;
    return xml.substr(open, xml.find('<', open) - open);
}

// Text of an "ms-resource:AppName" reference, from the package's resources.
std::wstring LoadPackageString(std::wstring const& fullName,
                               std::wstring const& packageName,
                               std::wstring const& reference) {
    std::wstring res = reference.substr(12);  // after "ms-resource:"
    std::vector<std::wstring> uris;
    if (res.rfind(L"//", 0) == 0) {
        uris.push_back(reference);
    } else {
        res.erase(0, res.find_first_not_of(L'/'));
        uris.push_back(L"ms-resource://" + packageName + L"/Resources/" + res);
        uris.push_back(L"ms-resource://" + packageName + L"/" + res);
    }
    for (auto& uri : uris) {
        std::wstring indirect = L"@{" + fullName + L"?" + uri + L"}";
        WCHAR out[256];
        if (SUCCEEDED(SHLoadIndirectString(indirect.c_str(), out,
                                           ARRAYSIZE(out), nullptr))) {
            return Trim(out);
        }
    }
    return L"";
}

std::wstring Utf8ToWide(std::string const& text) {
    int len = MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(),
                                  nullptr, 0);
    std::wstring wide(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(), wide.data(),
                        len);
    return wide;
}

// Where the package folder ("SpotifyAB.SpotifyMusic_1.2.3.0_x64__zpdnekdrzrea0")
// starts and ends in a Store app's path. An empty range for other apps.
std::pair<size_t, size_t> PackageFolder(std::wstring const& exePath) {
    constexpr std::wstring_view kAppsFolder = L"\\windowsapps\\";
    for (size_t i = 0; i + kAppsFolder.size() < exePath.size(); i++) {
        if (_wcsnicmp(exePath.c_str() + i, kAppsFolder.data(),
                      kAppsFolder.size()) == 0) {
            size_t start = i + kAppsFolder.size();
            size_t slash = exePath.find(L'\\', start);
            return {start, slash == std::wstring::npos ? start : slash};
        }
    }
    return {};
}

// The package name in a Store app's path, the same in every version, or empty.
std::wstring PackageName(std::wstring const& exePath) {
    auto [start, end] = PackageFolder(exePath);
    std::wstring folder = exePath.substr(start, end - start);
    return folder.substr(0, folder.find(L'_'));
}

// The display name of a Store app ("Vincular ao Celular" for
// PhoneExperienceHost.exe), as the Start menu shows it.
std::wstring PackagedAppName(std::wstring const& exePath) {
    auto [start, slash] = PackageFolder(exePath);
    if (start == slash) {
        return L"";
    }
    std::wstring fullName = exePath.substr(start, slash - start);
    std::wstring packageName = PackageName(exePath);
    std::string xml =
        ReadTextFile(exePath.substr(0, slash + 1) + L"AppxManifest.xml");
    if (xml.empty()) {
        return L"";
    }

    std::wstring relW = exePath.substr(slash + 1);
    std::string rel(relW.begin(), relW.end());  // package paths are ASCII
    std::wstring value = Utf8ToWide(ManifestDisplayName(xml, rel));
    if (value.rfind(L"ms-resource:", 0) == 0) {
        return LoadPackageString(fullName, packageName, value);
    }
    return Trim(value);
}

std::vector<BYTE> ReadVersionInfo(std::wstring const& path) {
    DWORD size = GetFileVersionInfoSize(path.c_str(), nullptr);
    std::vector<BYTE> info(size);
    if (!size || !GetFileVersionInfo(path.c_str(), 0, size, info.data())) {
        info.clear();
    }
    return info;
}

void AddToken(std::vector<std::wstring>& tokens, std::wstring const& raw) {
    std::wstring t = Trim(raw);
    if (t.size() < 3) {
        return;
    }
    for (auto& existing : tokens) {
        if (_wcsicmp(existing.c_str(), t.c_str()) == 0) {
            return;
        }
    }
    tokens.push_back(t);
}

std::wstring RegString(HKEY key, PCWSTR sub, PCWSTR value) {
    DWORD size = 0;
    if (RegGetValue(key, sub, value, RRF_RT_REG_SZ, nullptr, nullptr, &size) !=
        ERROR_SUCCESS) {
        return L"";
    }
    std::wstring text(size / sizeof(WCHAR) + 1, L'\0');
    size = (DWORD)(text.size() * sizeof(WCHAR));
    if (RegGetValue(key, sub, value, RRF_RT_REG_SZ, nullptr, text.data(),
                    &size) != ERROR_SUCCESS) {
        return L"";
    }
    text.resize(wcslen(text.c_str()));
    return text;
}

std::vector<BYTE> RegBinary(HKEY key, PCWSTR sub, PCWSTR value) {
    DWORD size = 0;
    if (RegGetValue(key, sub, value, RRF_RT_REG_BINARY, nullptr, nullptr,
                    &size) != ERROR_SUCCESS) {
        return {};
    }
    std::vector<BYTE> data(size);
    if (RegGetValue(key, sub, value, RRF_RT_REG_BINARY, nullptr, data.data(),
                    &size) != ERROR_SUCCESS) {
        return {};
    }
    data.resize(size);
    return data;
}

std::wstring FileName(std::wstring const& path) {
    return path.substr(path.find_last_of(L"\\/") + 1);
}

// The file name in an app's key.
std::wstring KeyFile(std::wstring const& key) {
    return key.substr(0, key.find(L'|'));
}

// Everything the history knows about one executable, merged across its
// entries (old versions, moved installs).
struct HistoryEntry {
    TrayApp app;
    std::wstring path;
    std::wstring tooltipName;
};

std::wstring Lowercase(std::wstring text) {
    std::transform(text.begin(), text.end(), text.begin(), towlower);
    return text;
}

// Windows' own icons live in processes shared by unrelated icons, so each icon
// is an app of its own, told apart by its GUID or number (its slot).
bool IsSharedHost(std::wstring const& file) {
    return file == L"rundll32.exe" || file == L"explorer.exe";
}

constexpr WCHAR kEjectKey[] = L"explorer.exe|eject";
constexpr WCHAR kBluetoothKey[] =
    L"explorer.exe|{6da68f06-00f1-4e6e-8158-7f1ffd4f9db9}";

// Empty for an icon that can't be told apart from others.
std::wstring HostedKey(std::wstring const& file, std::wstring const& slot) {
    // "Safely Remove Hardware": the GUID is recent, the number is older.
    if (slot == L"{7820ae78-23e3-4229-82c1-e41cb67d5b9c}" || slot == L"#1124") {
        return kEjectKey;
    }
    // Numbers are the app's choice: unrelated DLLs run by rundll32 repeat them.
    if (file == L"rundll32.exe" && slot[0] == L'#') {
        return L"";
    }
    return file + L"|" + slot;
}

// Windows saves no tooltip for the best known ones.
std::wstring HostedName(std::wstring const& key, std::wstring const& tooltipName) {
    if (key == kBluetoothKey) {
        return L"Bluetooth";
    }
    if (key == kEjectKey) {
        WCHAR name[128];
        bool loaded = SUCCEEDED(SHLoadIndirectString(
            L"@%SystemRoot%\\System32\\stobject.dll,-211", name, ARRAYSIZE(name),
            nullptr));
        return loaded && name[0] ? name : L"Safely Remove Hardware";
    }
    return tooltipName;
}

std::wstring IconSlot(std::wstring const& guid, DWORD uid) {
    return guid.empty() ? L"#" + std::to_wstring(uid) : Lowercase(guid);
}

struct HistoryItem {
    std::wstring rawPath;  // as Windows writes it, known folder ID included
    std::wstring slot;
    std::wstring path;
    bool exists = false;
    std::wstring tooltip;
    std::vector<BYTE> png;
};

std::vector<HistoryItem> ReadHistoryItems(bool withIcons) {
    std::vector<HistoryItem> items;
    HKEY root;
    if (RegOpenKeyEx(HKEY_CURRENT_USER, L"Control Panel\\NotifyIconSettings", 0,
                     KEY_READ, &root) != ERROR_SUCCESS) {
        return items;
    }
    WCHAR sub[256];
    for (DWORD i = 0;; i++) {
        DWORD subLen = ARRAYSIZE(sub);
        if (RegEnumKeyEx(root, i, sub, &subLen, nullptr, nullptr, nullptr,
                         nullptr) != ERROR_SUCCESS) {
            break;
        }
        HistoryItem item;
        item.rawPath = RegString(root, sub, L"ExecutablePath");
        item.path = ResolveKnownFolderPath(item.rawPath);
        if (FileName(item.path).empty()) {
            continue;
        }
        item.exists = GetFileAttributes(item.path.c_str()) != INVALID_FILE_ATTRIBUTES;
        item.tooltip = RegString(root, sub, L"InitialTooltip");
        DWORD uid = 0, uidSize = sizeof(uid);
        RegGetValue(root, sub, L"UID", RRF_RT_REG_DWORD, nullptr, &uid, &uidSize);
        item.slot = IconSlot(RegString(root, sub, L"IconGuid"), uid);
        if (withIcons) {
            item.png = RegBinary(root, sub, L"IconSnapshot");
        }
        items.push_back(std::move(item));
    }
    RegCloseKey(root);
    return items;
}

// What tells apart programs that share a file name: the package name of a
// Store app, else the product name. By executable path, and per file name.
struct HistoryPrograms {
    std::map<std::wstring, std::wstring> byPath;
    std::map<std::wstring, std::vector<std::wstring>> byFile;
};

HistoryPrograms ReadPrograms(std::vector<HistoryItem> const& items) {
    HistoryPrograms result;
    for (auto& item : items) {
        std::wstring lowerPath = Lowercase(item.path);
        std::wstring file = FileName(lowerPath);
        if (!item.exists || IsSharedHost(file) || result.byPath.count(lowerPath)) {
            continue;
        }
        std::wstring id = PackageName(lowerPath);
        if (id.empty()) {
            auto info = ReadVersionInfo(item.path);
            id = Lowercase(VersionString(info, L"ProductName"));
        }
        result.byPath[lowerPath] = id;
        auto& ids = result.byFile[file];
        if (std::find(ids.begin(), ids.end(), id) == ids.end()) {
            ids.push_back(id);
        }
    }
    return result;
}

// The installed program an entry belongs to, or nothing when it's gone or
// there's no telling which one it was.
std::optional<std::wstring> ProgramOf(HistoryItem const& item,
                                      HistoryPrograms const& programs) {
    std::wstring lowerPath = Lowercase(item.path);
    if (item.exists) {
        return programs.byPath.at(lowerPath);
    }
    auto it = programs.byFile.find(FileName(lowerPath));
    if (it == programs.byFile.end()) {
        return std::nullopt;
    }
    auto& ids = it->second;
    std::wstring package = PackageName(lowerPath);
    if (!package.empty()) {
        // An old version of an installed Store app.
        bool installed = std::find(ids.begin(), ids.end(), package) != ids.end();
        return installed ? std::optional(package) : std::nullopt;
    }
    return ids.size() == 1 ? std::optional(ids[0]) : std::nullopt;
}

// The key is the file name, so old versions and moved installs stay one app.
// Programs sharing a file name add what tells them apart ("update.exe|acme
// updater"), only then because product names change with updates and the
// display language.
std::map<std::wstring, HistoryEntry> ReadTrayHistory(bool withIcons) {
    auto items = ReadHistoryItems(withIcons);
    auto programs = ReadPrograms(items);

    std::map<std::wstring, HistoryEntry> byKey;
    for (auto& item : items) {
        std::wstring file = Lowercase(FileName(item.path));
        bool hosted = IsSharedHost(file);
        std::wstring key, id;
        if (hosted) {
            key = HostedKey(file, item.slot);
            if (key.empty()) {
                continue;
            }
        } else if (auto program = ProgramOf(item, programs)) {
            id = *program;
            key = programs.byFile[file].size() > 1 ? file + L"|" + id : file;
        } else {
            continue;
        }

        auto& e = byKey[key];
        e.app.key = key;
        e.app.id = id;
        e.app.hosted = hosted;
        e.app.paths.push_back(Lowercase(item.rawPath));
        if (item.exists && e.path.empty()) {
            e.path = item.path;
        }
        // Prefer what belongs to the existing executable.
        AddToken(e.app.tokens, FirstLine(item.tooltip));
        if (auto clean = CleanDisplayName(item.tooltip);
            !clean.empty() && (e.tooltipName.empty() || item.exists)) {
            e.tooltipName = clean;
        }
        if (!item.png.empty() && (e.app.png.empty() || item.exists)) {
            e.app.png = std::move(item.png);
        }
    }
    return byKey;
}

// Longer descriptions read as sentences rather than names.
constexpr size_t kMaxShortName = 24;

struct ProgramIdentity {
    std::wstring name;
    std::vector<std::wstring> names;
    std::vector<std::wstring> products;
    std::vector<std::wstring> tokens;
};

// Stable name for the program, unlike the tooltip, which changes with its
// state ("Vincular ao Celular - Conectado"). Also collects the texts that
// identify the program.
ProgramIdentity IdentifyProgram(std::wstring const& path,
                                std::wstring const& stem,
                                std::wstring const& tooltipName) {
    ProgramIdentity id;
    auto& names = id.names;
    auto& products = id.products;
    auto& tokens = id.tokens;
    auto info = ReadVersionInfo(path);
    std::wstring desc = VersionString(info, L"FileDescription");
    std::wstring product = VersionString(info, L"ProductName");
    // What Windows may call the app in the flyout (its AppFriendlyName). The
    // product name is often shared by a vendor's programs ("PowerToys"), so
    // it's kept apart and only used when nothing else matches.
    for (auto const& name : {desc, stem, FileName(path)}) {
        AddToken(names, name);
    }
    AddToken(products, product);

    std::wstring name = desc.substr(0, desc.find(L" - "));
    // The product name instead, when the description is a sentence or a
    // tagline unrelated to it ("Freedom to Stream" for Stremio).
    if (_wcsicmp(product.c_str(), stem.c_str()) == 0) {
        product.clear();  // just the file name
    }
    if (!product.empty() && product.size() <= kMaxShortName &&
        (name.empty() || name.size() > kMaxShortName ||
         (!ContainsI(name, product) && !ContainsI(product, name)))) {
        name = product;
    }
    // A saved tooltip that names the file ("Stremio" for stremio-shell-ng.exe)
    // beats an unrelated description.
    if (!tooltipName.empty() && !ContainsI(name, tooltipName) &&
        (ContainsI(stem, tooltipName) || ContainsI(product, tooltipName))) {
        name = tooltipName;
    }
    if (name.empty()) {
        name = tooltipName;
    }
    if (name.empty()) {
        name = stem;
    }
    AddToken(tokens, desc);
    AddToken(tokens, name);
    AddToken(tokens, stem);
    name = UndotName(Trim(name));

    std::wstring packaged = PackagedAppName(path);
    AddToken(names, packaged);
    AddToken(tokens, packaged);
    if (!packaged.empty() && packaged.size() <= kMaxDisplayName) {
        name = packaged;
    }
    id.name = name;
    return id;
}

// Different executables with the same name get their file stem appended, or
// their product name when the stems are the same too (two Update.exe).
void TellApartSameNames(std::vector<TrayApp>& apps,
                        std::vector<std::wstring> const& stems) {
    std::vector<bool> dup(apps.size()), sameStem(apps.size());
    for (size_t i = 0; i < apps.size(); i++) {
        for (size_t j = i + 1; j < apps.size(); j++) {
            if (_wcsicmp(apps[i].name.c_str(), apps[j].name.c_str()) == 0) {
                dup[i] = dup[j] = true;
                if (_wcsicmp(stems[i].c_str(), stems[j].c_str()) == 0) {
                    sameStem[i] = sameStem[j] = true;
                }
            }
        }
    }
    for (size_t i = 0; i < apps.size(); i++) {
        if (!dup[i]) {
            continue;
        }
        bool useProduct = sameStem[i] && !apps[i].products.empty();
        apps[i].name +=
            L" (" + (useProduct ? apps[i].products[0] : stems[i]) + L")";
    }
}

// Whether an icon's executable was read. Known once the flyout has opened, and
// the list only opens from it.
std::atomic<bool> g_iconPathsWork;

std::vector<TrayApp> ScanTrayApps(bool withIcons) {
    std::vector<TrayApp> apps;
    std::vector<std::wstring> stems;
    for (auto& [key, e] : ReadTrayHistory(withIcons)) {
        if (e.path.empty()) {
            continue;  // uninstalled
        }
        if (e.app.hosted) {
            // Without its path and slot, such an icon can't be recognized.
            e.app.name = HostedName(key, e.tooltipName);
            if (g_iconPathsWork && !e.app.name.empty()) {
                e.app.tokens.clear();
                stems.push_back(KeyFile(key));
                apps.push_back(std::move(e.app));
            }
            continue;
        }
        std::wstring stem = FileName(e.path);
        stem = stem.substr(0, stem.find_last_of(L'.'));
        auto id = IdentifyProgram(e.path, stem, e.tooltipName);
        e.app.name = id.name;
        e.app.names = id.names;
        e.app.products = id.products;
        for (auto& token : id.tokens) {
            AddToken(e.app.tokens, token);
        }
        e.app.path = e.path;
        apps.push_back(std::move(e.app));
        stems.push_back(stem);
    }
    TellApartSameNames(apps, stems);
    return apps;
}

// COM for the current thread, which the shell APIs used by the worker
// threads want (SHDefExtractIcon, SHLoadIndirectString).
class ComApartment {
   public:
    ComApartment() : hr_(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)) {}
    ~ComApartment() {
        if (SUCCEEDED(hr_)) {
            CoUninitialize();
        }
    }
    ComApartment(ComApartment const&) = delete;
    ComApartment& operator=(ComApartment const&) = delete;

   private:
    HRESULT hr_;
};

////////////////////////////////////////////////////////////////////////////////
// Hidden apps, by executable key, and the label tokens of every known app

class ExclusiveLock {
   public:
    explicit ExclusiveLock(SRWLOCK& lock) : lock_(lock) {
        AcquireSRWLockExclusive(&lock_);
    }
    ~ExclusiveLock() { ReleaseSRWLockExclusive(&lock_); }
    ExclusiveLock(ExclusiveLock const&) = delete;
    ExclusiveLock& operator=(ExclusiveLock const&) = delete;

   private:
    SRWLOCK& lock_;
};

class SharedLock {
   public:
    explicit SharedLock(SRWLOCK& lock) : lock_(lock) {
        AcquireSRWLockShared(&lock_);
    }
    ~SharedLock() { ReleaseSRWLockShared(&lock_); }
    SharedLock(SharedLock const&) = delete;
    SharedLock& operator=(SharedLock const&) = delete;

   private:
    SRWLOCK& lock_;
};

struct IconIdentity {
    // The executable, lowercase, written as the history writes it, and the
    // icon's slot. Empty when this Windows version doesn't let them be read.
    std::wstring path;
    std::wstring slot;
    std::wstring appName;  // the name Windows keeps for the icon's app
    std::wstring labels;   // accessible names and tooltips: "|Discord|tip:..."
    bool retried = false;  // looked for its labels again, as they came up empty

    bool empty() const { return path.empty() && appName.empty() && labels.empty(); }
};

// An app hidden by the user. The program id says which one it is if another
// program with its file name shows up; empty in lists saved by version 1.0.
struct HiddenApp {
    std::wstring key;
    std::wstring id;
};

struct AppMatch {
    std::vector<std::wstring> names;
    std::vector<std::wstring> products;
    std::vector<std::wstring> tokens;
    std::wstring id;
};

SRWLOCK g_lock = SRWLOCK_INIT;
std::vector<HiddenApp> g_hidden;
std::map<std::wstring, AppMatch> g_apps;
std::map<std::wstring, std::wstring> g_keyByPath;
// The icons in the flyout at the last check, hidden ones included.
std::vector<IconIdentity> g_currentIcons;

void SaveHidden(std::vector<HiddenApp> const& hidden);

// Held from taking a snapshot of g_hidden until it's written, so two saves
// (the startup scan and a switch flipped at the same time) can't interleave
// and leave the older list in storage. Taken before g_lock, never after.
SRWLOCK g_saveLock = SRWLOCK_INIT;

// Caller holds g_lock.
bool DedupeHiddenLocked() {
    std::vector<HiddenApp> unique;
    for (auto& hidden : g_hidden) {
        auto sameKey = [&](HiddenApp const& other) { return other.key == hidden.key; };
        if (std::none_of(unique.begin(), unique.end(), sameKey)) {
            unique.push_back(hidden);
        }
    }
    bool changed = unique.size() != g_hidden.size();
    g_hidden = std::move(unique);
    return changed;
}

// A hidden key that no app has anymore (another program with its file name
// came or went, or it's from an earlier version) moves to the program it stands
// for, and every app's program id is brought up to date. Returns whether
// anything changed. Caller holds g_lock.
bool RetargetHiddenLocked(std::vector<TrayApp> const& apps) {
    bool changed = false;
    std::vector<HiddenApp> next;
    for (auto& hidden : g_hidden) {
        auto same = std::find_if(apps.begin(), apps.end(), [&](TrayApp const& app) {
            return app.key == hidden.key;
        });
        if (same != apps.end()) {
            changed = changed || hidden.id != same->id;
            next.push_back({hidden.key, same->id});
            continue;
        }
        size_t bar = hidden.key.find(L'|');
        std::wstring program =
            bar == std::wstring::npos ? hidden.id : hidden.key.substr(bar + 1);
        bool moved = false;
        for (auto& app : apps) {
            if (app.hosted || KeyFile(app.key) != KeyFile(hidden.key)) {
                continue;
            }
            // Version 1.0 had one row for all the programs with a file name, so
            // without an id they all stay hidden. It also used the product name
            // for Store apps.
            if (program.empty() || app.id == program ||
                (!app.products.empty() && Lowercase(app.products[0]) == program)) {
                next.push_back({app.key, app.id});
                moved = true;
            }
        }
        if (moved) {
            changed = true;
        } else {
            next.push_back(hidden);
        }
    }
    g_hidden = std::move(next);
    return DedupeHiddenLocked() || changed;
}

void UpdateApps(std::vector<TrayApp> const& apps) {
    ExclusiveLock saving(g_saveLock);
    std::vector<HiddenApp> toSave;
    {
        ExclusiveLock lock(g_lock);
        // From scratch: a key an app no longer has would still match icons.
        g_apps.clear();
        g_keyByPath.clear();
        for (auto& app : apps) {
            g_apps[app.key] = {app.names, app.products, app.tokens, app.id};
            for (auto& path : app.paths) {
                if (!app.hosted) {
                    g_keyByPath[path] = app.key;
                }
            }
        }
        if (RetargetHiddenLocked(apps)) {
            toSave = g_hidden;
        }
    }
    if (!toSave.empty()) {
        SaveHidden(toSave);
    }
}

bool EqualsI(std::wstring_view a, std::wstring_view b) {
    return a.size() == b.size() && ContainsI(a, b);
}

// The app an icon belongs to, by the longest of its tokens found in the
// icon's labels, so "PowerToys Awake" goes to Awake, not to PowerToys.
// Caller holds g_lock.
std::wstring AppForLabelsLocked(std::wstring const& labels) {
    std::wstring best;
    size_t bestLen = 0;
    for (auto& [key, match] : g_apps) {
        for (auto& token : match.tokens) {
            if (token.size() > bestLen && ContainsI(labels, token)) {
                best = key;
                bestLen = token.size();
            }
        }
    }
    return best;
}

// The only app with a name equal to appName in the given list, or empty
// when none or several have one. Caller holds g_lock.
std::wstring UniqueAppNamedLocked(std::wstring const& appName,
                                  std::vector<std::wstring> AppMatch::*list) {
    std::wstring found;
    for (auto& [key, match] : g_apps) {
        for (auto& name : match.*list) {
            if (EqualsI(name, appName)) {
                if (!found.empty()) {
                    return L"";
                }
                found = key;
                break;
            }
        }
    }
    return found;
}

// The app an icon belongs to going by the name Windows has for it (by
// description, file or Store name, then by product name), else by a guess from
// the icon's tooltip. Caller holds g_lock.
std::wstring AppForNamesLocked(IconIdentity const& icon) {
    if (!icon.appName.empty()) {
        for (auto list : {&AppMatch::names, &AppMatch::products}) {
            if (auto key = UniqueAppNamedLocked(icon.appName, list); !key.empty()) {
                return key;
            }
        }
    }
    return AppForLabelsLocked(icon.labels);
}

// The app an icon belongs to by its executable, or empty when several share
// the file name and there's no telling which. Caller holds g_lock.
std::wstring AppForPathLocked(IconIdentity const& icon) {
    std::wstring file = FileName(icon.path);
    if (IsSharedHost(file)) {
        std::wstring key = HostedKey(file, icon.slot);
        return key.empty() ? file : key;  // a key no app has
    }
    if (auto it = g_keyByPath.find(icon.path); it != g_keyByPath.end()) {
        return it->second;
    }
    // Not in the history when it was last read: an update that changed the
    // folder, or the first scan isn't done.
    std::vector<std::wstring> sameFile;
    for (auto& [key, match] : g_apps) {
        if (KeyFile(key) == file) {
            sameFile.push_back(key);
        }
    }
    if (sameFile.size() <= 1) {
        return sameFile.empty() ? file : sameFile[0];
    }
    std::wstring packaged = file + L"|" + PackageName(icon.path);
    return g_apps.count(packaged) ? packaged : L"";
}

// Caller holds g_lock.
std::wstring AppForIconLocked(IconIdentity const& icon) {
    if (!icon.path.empty()) {
        if (auto key = AppForPathLocked(icon); !key.empty()) {
            return key;
        }
    }
    return AppForNamesLocked(icon);
}

bool IsHiddenLocked(std::wstring const& key) {
    return std::any_of(g_hidden.begin(), g_hidden.end(),
                       [&](HiddenApp const& hidden) { return hidden.key == key; });
}

bool IsHidden(std::wstring const& key) {
    SharedLock lock(g_lock);
    return IsHiddenLocked(key);
}

bool AnyHidden() {
    SharedLock lock(g_lock);
    return !g_hidden.empty();
}

bool ShouldHideIcon(IconIdentity const& icon) {
    SharedLock lock(g_lock);
    std::wstring key = AppForIconLocked(icon);
    return !key.empty() && IsHiddenLocked(key);
}

// The hidden list is stored one app per value ("Hidden0", "Hidden1"..., with
// the program ids in "HiddenId0"...) and a count, so keys never collide with a
// separator. Called without g_lock: storage writes shouldn't hold up the flyout.
std::wstring HiddenValueName(int index) {
    return L"Hidden" + std::to_wstring(index);
}

std::wstring HiddenIdValueName(int index) {
    return L"HiddenId" + std::to_wstring(index);
}

void SaveHidden(std::vector<HiddenApp> const& hidden) {
    int oldCount = Wh_GetIntValue(L"HiddenCount", 0);
    int count = (int)hidden.size();
    for (int i = 0; i < count; i++) {
        Wh_SetStringValue(HiddenValueName(i).c_str(), hidden[i].key.c_str());
        Wh_SetStringValue(HiddenIdValueName(i).c_str(), hidden[i].id.c_str());
    }
    for (int i = count; i < oldCount; i++) {
        Wh_DeleteValue(HiddenValueName(i).c_str());
        Wh_DeleteValue(HiddenIdValueName(i).c_str());
    }
    Wh_SetIntValue(L"HiddenCount", count);
}

void SetHidden(std::wstring const& key, bool hide) {
    ExclusiveLock saving(g_saveLock);
    std::vector<HiddenApp> toSave;
    {
        ExclusiveLock lock(g_lock);
        if (IsHiddenLocked(key) == hide) {
            return;
        }
        if (hide) {
            auto app = g_apps.find(key);
            g_hidden.push_back({key, app != g_apps.end() ? app->second.id : L""});
        } else {
            std::erase_if(g_hidden, [&](HiddenApp const& hidden) {
                return hidden.key == key;
            });
        }
        toSave = g_hidden;
    }
    SaveHidden(toSave);
}

void ClearHidden() {
    ExclusiveLock saving(g_saveLock);
    {
        ExclusiveLock lock(g_lock);
        g_hidden.clear();
    }
    SaveHidden({});
}

// Version 1.0 knew icons by name only and could take one for another app
// ("NVIDIA Container" is two executables). Until the flyout has opened once
// with the exact match, an icon hidden that way keeps hidden.
std::atomic<bool> g_adoptGuesses;

void AdoptGuessedIcons() {
    if (!g_adoptGuesses || !g_iconPathsWork) {
        return;
    }
    std::vector<std::wstring> adopted;
    {
        SharedLock lock(g_lock);
        if (g_apps.empty()) {
            return;  // the first scan isn't done
        }
        for (auto& icon : g_currentIcons) {
            if (icon.path.empty()) {
                continue;
            }
            std::wstring key = AppForPathLocked(icon);
            std::wstring guess = AppForNamesLocked(icon);
            if (g_apps.count(key) && key != guess && IsHiddenLocked(guess)) {
                adopted.push_back(key);
            }
        }
    }
    for (auto& key : adopted) {
        SetHidden(key, true);
    }
    g_adoptGuesses = false;
    Wh_SetIntValue(L"ExactMatch", 1);
}

void LoadHidden() {
    g_adoptGuesses = !Wh_GetIntValue(L"ExactMatch", 0);
    std::vector<HiddenApp> hidden;
    int count = Wh_GetIntValue(L"HiddenCount", 0);
    for (int i = 0; i < count; i++) {
        WCHAR key[1024];
        if (Wh_GetStringValue(HiddenValueName(i).c_str(), key, ARRAYSIZE(key)) &&
            key[0]) {
            WCHAR id[1024]{};
            Wh_GetStringValue(HiddenIdValueName(i).c_str(), id, ARRAYSIZE(id));
            hidden.push_back({key, id});
        }
    }

    if (hidden.empty() && g_adoptGuesses) {
        g_adoptGuesses = false;  // nothing hidden by version 1.0
        Wh_SetIntValue(L"ExactMatch", 1);
    }

    ExclusiveLock lock(g_lock);
    g_hidden = std::move(hidden);
}

////////////////////////////////////////////////////////////////////////////////
// Flyout visual tree

bool IsIconView(DependencyObject const& obj) {
    auto cls = winrt::get_class_name(obj);
    return cls == L"SystemTray.NotifyIconView" || cls == L"SystemTray.IconView";
}

// Icons have a right-click of their own, and so may a button that another mod adds.
bool HasOwnRightClick(DependencyObject obj) {
    for (; obj; obj = Media::VisualTreeHelper::GetParent(obj)) {
        if (IsIconView(obj) || obj.try_as<Controls::Button>()) {
            return true;
        }
    }
    return false;
}

void ForEachIconView(DependencyObject const& obj,
                     std::function<void(FrameworkElement const&)> const& cb,
                     int depth = 0) {
    if (depth > 40) {
        return;
    }
    if (IsIconView(obj)) {
        if (auto fe = obj.try_as<FrameworkElement>()) {
            cb(fe);
        }
        return;
    }
    int count = Media::VisualTreeHelper::GetChildrenCount(obj);
    for (int i = 0; i < count; i++) {
        ForEachIconView(Media::VisualTreeHelper::GetChild(obj, i), cb,
                        depth + 1);
    }
}

// The accessible names and tooltips of an icon, joined: "|Discord|tip:...".
void CollectLabels(DependencyObject const& obj, std::wstring& out, int depth) {
    if (auto ui = obj.try_as<UIElement>()) {
        auto add = [&out](winrt::hstring const& text, PCWSTR prefix) {
            if (!text.empty() && !ContainsI(out, text)) {
                out += prefix;
                out += text;
            }
        };
        add(Automation::AutomationProperties::GetName(ui), L"|");
        auto tip = Controls::ToolTipService::GetToolTip(ui);
        if (auto toolTip = tip.try_as<Controls::ToolTip>()) {
            tip = toolTip.Content();
        }
        if (auto value = tip.try_as<wf::IPropertyValue>();
            value && value.Type() == wf::PropertyType::String) {
            add(value.GetString(), L"|tip:");
        }
    }
    if (depth > 0) {
        int count = Media::VisualTreeHelper::GetChildrenCount(obj);
        for (int i = 0; i < count; i++) {
            CollectLabels(Media::VisualTreeHelper::GetChild(obj, i), out,
                          depth - 1);
        }
    }
}

std::wstring IconLabels(FrameworkElement const& iconView) {
    std::wstring labels;
    CollectLabels(iconView, labels, 8);
    return labels;
}

FrameworkElement FindElement(DependencyObject const& obj, PCWSTR name,
                             int depth = 0) {
    if (auto element = obj.try_as<FrameworkElement>();
        element && element.Name() == name) {
        return element;
    }
    if (obj && depth < 12) {
        int count = Media::VisualTreeHelper::GetChildrenCount(obj);
        for (int i = 0; i < count; i++) {
            if (auto found = FindElement(Media::VisualTreeHelper::GetChild(obj, i),
                                         name, depth + 1)) {
                return found;
            }
        }
    }
    return nullptr;
}

winrt::weak_ref<UIElement> g_flyoutRoot;  // XAML thread only

// The flyout's window is larger than its background: how much of each side doesn't
// show, in DIPs. Themes change it. XAML thread only.
Thickness FlyoutMargin() {
    auto overflow = g_flyoutRoot.get();
    auto root = FindElement(overflow, L"OverflowRootGrid");
    auto background = FindElement(root, L"OverflowFlyoutBackgroundBorder");
    if (!background) {
        return {};
    }
    // From the layout: on the screen, everything slides into place as it opens.
    auto at = root.ActualOffset() + background.ActualOffset();
    auto end = at + wf::Numerics::float3(background.ActualSize(), 0);
    auto window = overflow.ActualSize();
    return {std::max(at.x, 0.0f), std::max(at.y, 0.0f),
            std::max(window.x - end.x, 0.0f), std::max(window.y - end.y, 0.0f)};
}

////////////////////////////////////////////////////////////////////////////////
// The app behind each flyout icon, as Windows names it (AppFriendlyName).
// Based on System Tray Folders by Ris Peng (GPL-3.0).

// WindowsUdk.UI.Shell.INotificationAreaIcon6, from the public WinRT metadata
// in windowsudk.winmd, where the IID and the member order come from.
constexpr GUID IID_INotificationAreaIcon6 = {
    0xD76CAD80,
    0x3103,
    0x54F4,
    {0x9A, 0xBE, 0x5F, 0x04, 0x7C, 0xBF, 0xE8, 0x5C}};
constexpr int kNotificationAreaIcon6_get_AppFriendlyName = 6;

// Internal SystemTray.dll types, resolved from symbols.
GUID* g_iconConfigurationIid;
void* g_iconConfigurationVftable;
void* g_iconConfiguration_get_DataModel;
GUID* g_iconsDataModelIid;
void* g_iconsDataModelVftable;
void* g_iconsDataModel_get_UDKObject;

// Internal taskbar.dll functions of the object behind an icon. Its identity
// holds the text Windows writes to the history as ExecutablePath.
using NotificationAreaIcon2_Identity_t = void*(WINAPI*)(void* pThis, void* result);
NotificationAreaIcon2_Identity_t NotificationAreaIcon2_Identity;
using NotificationAreaIconIdentity_Destroy_t = void(WINAPI*)(void* pThis);
NotificationAreaIconIdentity_Destroy_t NotificationAreaIconIdentity_Destroy;

// The public getter of the app name calls this one with the object itself,
// which can't be had from the interface without knowing the object's layout.
std::atomic<DWORD> g_captureThreadId;
void* g_capturedIcon;  // capture thread only

using NotificationAreaIcon2_AppFriendlyName_t = void*(WINAPI*)(void* pThis,
                                                               void* result);
NotificationAreaIcon2_AppFriendlyName_t NotificationAreaIcon2_AppFriendlyName_Original;
void* WINAPI NotificationAreaIcon2_AppFriendlyName_Hook(void* pThis, void* result) {
    if (g_captureThreadId == GetCurrentThreadId()) {
        g_capturedIcon = pThis;
    }
    return NotificationAreaIcon2_AppFriendlyName_Original(pThis, result);
}

// Fills in the executable and the slot of the icon behind nativeIcon.
void ReadIconPath(void* nativeIcon, IconIdentity& icon) {
    // NotificationAreaIconIdentity, with the std::wstring of Microsoft's STL.
    struct Identity {
        HWND hWnd;
        UINT uid;
        GUID guid;
        union {
            WCHAR* pointer;
            WCHAR inPlace[8];
        } path;
        size_t pathSize;
        size_t pathCapacity;
    };
    static_assert(offsetof(Identity, guid) == 0xC && offsetof(Identity, path) == 0x20);
    // Larger than the structure, in case a Windows update adds to it.
    alignas(16) BYTE buffer[512]{};
    NotificationAreaIcon2_Identity(nativeIcon, buffer);

    auto const& id = *(Identity const*)buffer;
    if (id.pathSize <= id.pathCapacity && id.pathCapacity < 0x8000) {
        PCWSTR text = id.pathCapacity < ARRAYSIZE(id.path.inPlace) ? id.path.inPlace
                                                                   : id.path.pointer;
        // Reading it this way fails, instead of crashing Explorer, if a Windows
        // update changes the layout and the pointer isn't one.
        std::wstring path(id.pathSize, L'\0');
        if (!ReadProcessMemory(GetCurrentProcess(), text, path.data(),
                               path.size() * sizeof(WCHAR), nullptr)) {
            path.clear();
        }
        path = Lowercase(path);
        if (path.find(L'\\') != std::wstring::npos && !FileName(path).empty()) {
            WCHAR guid[40]{};
            if (id.guid != GUID{}) {
                StringFromGUID2(id.guid, guid, ARRAYSIZE(guid));
            }
            icon.path = path;
            icon.slot = IconSlot(guid, id.uid);
            g_iconPathsWork = true;
        }
    }
    NotificationAreaIconIdentity_Destroy(buffer);
}

// Properties of Windows' own types, which aren't in its public metadata. XAML thread
// only.
[[clang::no_destroy]] Markup::IXamlMember g_configurationMember{nullptr};
[[clang::no_destroy]] Markup::IXamlMember g_overflowIconsMember{nullptr};

// The property's value, or nullptr when this version of Windows doesn't have it.
wf::IInspectable GetProperty(Markup::IXamlMember& member, PCWSTR type, PCWSTR name,
                             wf::IInspectable const& object) {
    if (!member) {
        auto provider = Application::Current().try_as<Markup::IXamlMetadataProvider>();
        auto xamlType = provider ? provider.GetXamlType(type) : nullptr;
        member = xamlType ? xamlType.GetMember(name) : nullptr;
    }
    return member ? member.GetValue(object) : nullptr;
}

// An interface of an internal type, only if it's backed by the expected
// implementation, which makes calling that implementation's getters safe.
winrt::com_ptr<IUnknown> QueryVerifiedInterface(wf::IInspectable const& object,
                                                GUID const* iid,
                                                void* expectedVftable) {
    winrt::com_ptr<IUnknown> result;
    if (!object || !iid || !expectedVftable) {
        return result;
    }
    ((IUnknown*)winrt::get_abi(object))->QueryInterface(*iid, result.put_void());
    if (result && *(void**)result.get() != expectedVftable) {
        result = nullptr;
    }
    return result;
}

void* CallAbiGetter(IUnknown* object, void* getter) {
    void* value = nullptr;
    HRESULT hr = ((HRESULT(WINAPI*)(void*, void**))getter)(object, &value);
    return SUCCEEDED(hr) ? value : nullptr;
}

// The app name, executable and slot of a flyout item (an IconViewModel), or
// what can be read of them.
IconIdentity ReadIconIdentity(wf::IInspectable const& viewModel) {
    IconIdentity icon;
    if (!g_iconConfiguration_get_DataModel || !g_iconsDataModel_get_UDKObject) {
        return icon;
    }
    try {
        auto configuration = QueryVerifiedInterface(
            GetProperty(g_configurationMember, L"SystemTray.IconViewModel",
                        L"Configuration", viewModel),
            g_iconConfigurationIid, g_iconConfigurationVftable);
        if (!configuration) {
            return icon;
        }
        wf::IInspectable dataModel{nullptr};
        winrt::attach_abi(dataModel, CallAbiGetter(configuration.get(),
                                                   g_iconConfiguration_get_DataModel));
        auto dataModelInterface = QueryVerifiedInterface(
            dataModel, g_iconsDataModelIid, g_iconsDataModelVftable);
        if (!dataModelInterface) {
            return icon;
        }
        wf::IInspectable udkIcon{nullptr};
        winrt::attach_abi(udkIcon, CallAbiGetter(dataModelInterface.get(),
                                                 g_iconsDataModel_get_UDKObject));
        if (!udkIcon) {
            return icon;
        }
        // A public interface: no vtable check needed.
        winrt::com_ptr<IUnknown> icon6;
        ((IUnknown*)winrt::get_abi(udkIcon))
            ->QueryInterface(IID_INotificationAreaIcon6, icon6.put_void());
        if (!icon6) {
            return icon;
        }
        void* getter =
            (*(void***)icon6.get())[kNotificationAreaIcon6_get_AppFriendlyName];
        winrt::hstring name;
        g_capturedIcon = nullptr;
        g_captureThreadId = GetCurrentThreadId();
        void* nameAbi = CallAbiGetter(icon6.get(), getter);
        g_captureThreadId = 0;
        winrt::attach_abi(name, nameAbi);
        icon.appName = NormalizeSpaces(std::wstring(name));
        if (g_capturedIcon && NotificationAreaIcon2_Identity) {
            ReadIconPath(g_capturedIcon, icon);
        }
    } catch (...) {
        Wh_Log(L"Reading an icon's identity failed");
    }
    return icon;
}

////////////////////////////////////////////////////////////////////////////////
// Flyout filter. The flyout's grid shows a copy of its item list without the
// hidden icons, so it closes the gaps. Touched only on the XAML thread.

using ItemVector = wfc::IObservableVector<wf::IInspectable>;

struct Filter {
    winrt::weak_ref<Controls::ItemsControl> itemsControl;
    ItemVector original{nullptr};
    ItemVector filtered{nullptr};
    Data::Binding binding{nullptr};  // of the grid to the original, if any
    winrt::event_token vectorChangedToken{};
    int64_t sourceChangedToken = 0;
    bool shown = false;
    bool opening = false;
    ULONGLONG deadline = 0;  // for the list of another mod to follow this one
    bool settingSource = false;
    bool minSizeSet = false;
    // Identity per item. Labels come from the item's view, so they're kept
    // for hidden items, which have none.
    std::vector<std::pair<wf::IInspectable, IconIdentity>> icons;
};

// Holds XAML objects: released by DetachFilter on the XAML thread, never by
// the automatic destructor at process exit.
[[clang::no_destroy]] std::optional<Filter> g_filter;

IconIdentity const* CachedIcon(wf::IInspectable const& item) {
    for (auto& [cached, icon] : g_filter->icons) {
        if (cached == item) {
            return &icon;
        }
    }
    return nullptr;
}

// Labels only matter for icons matched by name, when the app name isn't enough.
bool LacksLabels(IconIdentity const& icon) {
    if (!icon.labels.empty() || !(icon.path.empty() || g_adoptGuesses)) {
        return false;
    }
    SharedLock lock(g_lock);
    return AppForNamesLocked(icon).empty();
}

void RefreshIcons() {
    auto ic = g_filter->itemsControl.get();
    if (!ic) {
        return;
    }
    // Another mod may have moved icons out of this grid, where their labels are read:
    // show them all again for that, for a new icon and once more as the flyout opens.
    bool canShowAll = ic.ItemsSource() != g_filter->filtered && AnyHidden();
    bool opening = std::exchange(g_filter->opening, false);
    std::vector<std::pair<wf::IInspectable, IconIdentity>> next;
    std::vector<IconIdentity> current;
    for (auto const& item : g_filter->original) {
        IconIdentity icon = ReadIconIdentity(item);
        if (auto container = LacksLabels(icon) ? ic.ContainerFromItem(item) : nullptr) {
            ForEachIconView(container, [&icon](FrameworkElement const& view) {
                icon.labels = IconLabels(view);
            });
        }
        auto cached = CachedIcon(item);
        if (icon.labels.empty() && cached) {
            icon.labels = cached->labels;
        }
        icon.retried = cached && cached->retried;
        if (canShowAll && LacksLabels(icon) && (!cached || (opening && !icon.retried))) {
            icon.retried = cached != nullptr;
            g_filter->shown = false;
        }
        if (!icon.empty()) {
            current.push_back(icon);
        }
        next.emplace_back(item, std::move(icon));
    }
    g_filter->icons = std::move(next);

    ExclusiveLock lock(g_lock);
    g_currentIcons = std::move(current);
}

// Makes the list equal to desired touching only the items that differ, so the
// icons that stay aren't built again (which makes them all blink). Returns whether
// any did.
bool SyncItems(ItemVector const& list, std::vector<wf::IInspectable> const& desired) {
    if (!list.Size() || desired.empty()) {
        if (list.Size() == desired.size()) {
            return false;
        }
        list.ReplaceAll(desired);
        return true;
    }
    bool changed = false;
    for (uint32_t i = list.Size(); i-- > 0;) {
        if (std::find(desired.begin(), desired.end(), list.GetAt(i)) ==
            desired.end()) {
            list.RemoveAt(i);
            changed = true;
        }
    }
    for (uint32_t i = 0; i < desired.size(); i++) {
        if (i < list.Size() && list.GetAt(i) == desired[i]) {
            continue;
        }
        if (uint32_t from; list.IndexOf(desired[i], from)) {
            list.RemoveAt(from);
        }
        list.InsertAt(i, desired[i]);
        changed = true;
    }
    return changed;
}

// With every icon hidden, the flyout would shrink to nothing, leaving no spot
// to right-click to bring them back.
void KeepClickable(Controls::ItemsControl const& ic, bool isEmpty) {
    if (g_filter->minSizeSet == isEmpty) {
        return;
    }
    g_filter->minSizeSet = isEmpty;
    if (isEmpty) {
        ic.MinWidth(40);
        ic.MinHeight(40);
    } else {
        ic.ClearValue(FrameworkElement::MinWidthProperty());
        ic.ClearValue(FrameworkElement::MinHeightProperty());
    }
}

void Refilter();
void RefilterIn(UINT ms);
bool AnyMouseButtonDown();
bool TakeOriginal(Controls::ItemsControl const& ic, bool gridIsWindows = false);

// Another mod may put off its update until these are over.
bool IsMenuOrDragOn() {
    GUITHREADINFO info{sizeof(info)};
    return AnyMouseButtonDown() || (GetGUIThreadInfo(0, &info) &&
                                    info.flags & (GUI_INMENUMODE | GUI_POPUPMENUMODE));
}

void RebuildFilter() {
    std::vector<wf::IInspectable> desired;
    bool lacksLabels = false;
    for (auto const& item : g_filter->original) {
        auto icon = CachedIcon(item);
        if (!icon || icon->empty() || !ShouldHideIcon(*icon)) {
            desired.push_back(item);
        }
        lacksLabels |= icon && LacksLabels(*icon);
    }

    auto filtered = g_filter->filtered;
    bool changed = SyncItems(filtered, desired);

    auto ic = g_filter->itemsControl.get();
    if (!ic) {
        return;
    }
    KeepClickable(ic, desired.empty() && g_filter->original.Size() > 0);

    auto source = ic.ItemsSource();
    if (g_filter->shown && source != g_filter->original) {
        // Another mod may show a list of its own, made from this one. It can stay for as
        // long as it follows this one: with no other icons, and replaced on a change.
        bool behind = source != filtered &&
                      (g_filter->deadline || changed || !source ||
                       !std::ranges::all_of(ic.Items(), [&desired](auto const& item) {
                           return std::ranges::find(desired, item) != desired.end();
                       }));
        if (!behind) {
            g_filter->deadline = 0;
            return;
        }
        if (!g_filter->deadline || IsMenuOrDragOn()) {
            constexpr UINT kTimeToFollow = 1500;
            g_filter->deadline = GetTickCount64() + kTimeToFollow;
            RefilterIn(kTimeToFollow + 50);
        }
        if (GetTickCount64() < g_filter->deadline) {
            return;
        }
        g_filter->shown = false;
        TakeOriginal(ic, true);
        Refilter();
        return;
    }
    g_filter->settingSource = true;
    ic.ItemsSource(filtered);
    g_filter->settingSource = false;
    g_filter->shown = true;
    g_filter->deadline = 0;
    if (lacksLabels) {
        // Read them now: another mod may be about to move some icons out of this grid.
        ic.UpdateLayout();
        Refilter();
    }
}

void Refilter() {
    if (!g_filter || g_unloading) {
        return;
    }
    try {
        RefreshIcons();
        RebuildFilter();
    } catch (...) {
        Wh_Log(L"Refilter failed");
        g_filter->settingSource = false;
    }
}

void UnhookOriginal() {
    if (g_filter->original && g_filter->vectorChangedToken) {
        g_filter->original.VectorChanged(g_filter->vectorChangedToken);
        g_filter->vectorChangedToken = {};
    }
}

// The icons as Windows lists them. Not what the grid shows: that may be the list of
// another mod, which goes away along with it.
ItemVector WindowsList(UIElement const& overflow, Controls::ItemsControl const& ic,
                       bool gridIsWindows) {
    ItemVector list{nullptr};
    try {
        list = GetProperty(g_overflowIconsMember,
                           L"SystemTray.NotificationAreaOverflow", L"OverflowIcons",
                           overflow)
                   .try_as<ItemVector>();
    } catch (...) {
        Wh_Log(L"Reading the flyout's icons failed");
    }
    if (list) {
        return list;
    }
    // Then it's the grid's, unless another mod seems to have made that one from the list
    // there was: fewer icons, and none of them new.
    auto known = g_filter->original;
    list = ic.ItemsSource().try_as<ItemVector>();
    uint32_t index;
    bool isPart = known && (!list || (!gridIsWindows && list.Size() < known.Size() &&
                                      std::ranges::all_of(list, [&](auto const& item) {
                                          return known.IndexOf(item, index);
                                      })));
    return isPart ? known : list;
}

bool TakeOriginal(Controls::ItemsControl const& ic, bool gridIsWindows) {
    auto overflow = g_flyoutRoot.get();
    auto original = overflow ? WindowsList(overflow, ic, gridIsWindows) : nullptr;
    if (!original) {
        Wh_Log(L"Unexpected flyout item list");
        return false;
    }
    UnhookOriginal();
    g_filter->original = original;
    auto expression =
        ic.GetBindingExpression(Controls::ItemsControl::ItemsSourceProperty());
    g_filter->binding = expression ? expression.ParentBinding() : nullptr;
    g_filter->vectorChangedToken = original.VectorChanged(
        [](auto const&, auto const&) { Refilter(); });
    return true;
}

Controls::ItemsControl FindIconGrid(UIElement const& overflow) {
    if (auto named = FindElement(overflow, L"OverflowItemsControl")) {
        return named.try_as<Controls::ItemsControl>();
    }
    // Windows 11 23H2 doesn't name it.
    if (auto root =
            FindElement(overflow, L"OverflowRootGrid").try_as<Controls::Panel>()) {
        for (auto const& child : root.Children()) {
            if (winrt::get_class_name(child) ==
                winrt::name_of<Controls::ItemsControl>()) {
                return child.as<Controls::ItemsControl>();
            }
        }
    }
    return nullptr;
}

void DetachFilter();

void EnsureFilter(UIElement const& overflow) {
    auto ic = FindIconGrid(overflow);
    if (!ic || (g_filter && g_filter->itemsControl.get() == ic)) {
        return;
    }
    DetachFilter();
    g_filter.emplace();
    g_filter->itemsControl = winrt::make_weak(ic);
    if (!TakeOriginal(ic)) {
        g_filter.reset();
        return;
    }
    // XAML's own list, and not one of this module's: another mod may still have it when
    // this one unloads. It works for as long as its owner lives, so the grid keeps that.
    Controls::ItemsControl owner;
    g_filter->filtered = owner.Items();
    ic.Resources().Insert(winrt::box_value(WH_MOD_ID), owner);
    g_filter->sourceChangedToken = ic.RegisterPropertyChangedCallback(
        Controls::ItemsControl::ItemsSourceProperty(),
        [](DependencyObject const& sender, DependencyProperty const&) {
            if (g_unloading || !g_filter || g_filter->settingSource) {
                return;
            }
            // Windows replaced the list: filter the new one.
            auto ic = sender.as<Controls::ItemsControl>();
            if (ic.ItemsSource() != g_filter->filtered && TakeOriginal(ic)) {
                g_filter->deadline = 0;
                Refilter();
            }
        });
}

void DetachFilter() {
    if (!g_filter) {
        return;
    }
    try {
        UnhookOriginal();
        if (auto ic = g_filter->itemsControl.get()) {
            KeepClickable(ic, false);
            auto property = Controls::ItemsControl::ItemsSourceProperty();
            ic.UnregisterPropertyChangedCallback(property,
                                                 g_filter->sourceChangedToken);
            if (g_filter->binding) {
                ic.SetBinding(property, g_filter->binding);
            } else {
                ic.ItemsSource(g_filter->original);
            }
            // A mod that unloads next may put the filtered list back: from here on, it's
            // the same as Windows' own.
            ic.Resources()
                .Lookup(winrt::box_value(WH_MOD_ID))
                .as<Controls::ItemsControl>()
                .ItemsSource(g_filter->original);
        }
    } catch (...) {
        Wh_Log(L"Restoring the flyout failed");
    }
    g_filter.reset();
}

////////////////////////////////////////////////////////////////////////////////
// Animation

// How far something has come (y) for how much of its time has passed (x): a
// cubic Bezier from (0, 0) to (1, 1), as in CSS.
struct Curve {
    float x1, y1, x2, y2;
};

// The curves and durations Windows itself uses, so the list moves like
// everything around it:
// https://learn.microsoft.com/windows/apps/design/signature-experiences/motion
constexpr Curve kFade{0, 0, 1, 1};
constexpr Curve kEnterOrLeave{0, 0, 0, 1};
constexpr Curve kPointToPoint{0.55f, 0.55f, 0, 1};
constexpr Curve kToggleKnob{0.1f, 0.9f, 0.2f, 1};
constexpr float kFasterMs = 83;
constexpr float kFastMs = 167;
constexpr float kNormalMs = 250;
constexpr float kToggleKnobMs = 367;
constexpr float kAtOnce = 10000;  // longer than any of them

float Bezier(float a, float b, float t) {
    float r = 1 - t;
    return 3 * r * r * t * a + 3 * r * t * t * b + t * t * t;
}

float BezierSlope(float a, float b, float t) {
    float r = 1 - t;
    return 3 * r * r * a + 6 * r * t * (b - a) + 3 * t * t * (1 - b);
}

// The Bezier's own parameter where it passes x, which only grows along it.
float CurveParameter(Curve const& curve, float x) {
    float low = 0, high = 1;
    for (int i = 0; i < 20; i++) {
        float mid = (low + high) / 2;
        (Bezier(curve.x1, curve.x2, mid) < x ? low : high) = mid;
    }
    return (low + high) / 2;
}

struct Animated {
    float value = 0;
    float from = 0, to = 0;
    float ms = 0, duration = 0;
    Curve curve = kFade;

    void Set(float v) { value = from = to = v; }
    bool Moving() const { return value != to; }

    void Go(float target, float length, Curve const& along) {
        if (target != to) {
            from = value;
            to = target;
            ms = 0;
            duration = length;
            curve = along;
        }
    }

    // Returns false once it has arrived.
    bool Step(float elapsed) {
        if (!Moving()) {
            return false;
        }
        ms += elapsed;
        float t = CurveParameter(curve, ms / duration);
        value = ms < duration ? from + (to - from) * Bezier(curve.y1, curve.y2, t) : to;
        return true;
    }

    // Per millisecond.
    float Velocity() const {
        if (!Moving()) {
            return 0;
        }
        float t = CurveParameter(curve, ms / duration);
        float run = BezierSlope(curve.x1, curve.x2, t);
        float rise = BezierSlope(curve.y1, curve.y2, t);
        return rise / run * (to - from) / duration;
    }
};

struct FrameClock {
    std::chrono::steady_clock::time_point last;
    BOOL animate = TRUE;

    void Start() {
        last = std::chrono::steady_clock::now();
        SystemParametersInfo(SPI_GETCLIENTAREAANIMATION, 0, &animate, 0);
    }

    float Tick() {
        auto now = std::chrono::steady_clock::now();
        std::chrono::duration<float, std::milli> elapsed = now - last;
        last = now;
        // A frame that took long delays the rest instead of skipping them.
        return animate ? std::min(elapsed.count(), 34.0f) : kAtOnce;
    }
};

////////////////////////////////////////////////////////////////////////////////
// XAML thread

std::atomic<DWORD> g_xamlThreadId;

SRWLOCK g_runLock = SRWLOCK_INIT;

// Runs proc on the XAML thread and waits for it. One call at a time: every
// installed hook would run every call's proc.
bool RunOnXamlThread(std::function<void()> proc) {
    static const UINT message =
        RegisterWindowMessage(L"Windhawk_RunOnThread_" WH_MOD_ID);
    DWORD threadId = g_xamlThreadId;
    if (!threadId) {
        return false;
    }
    if (threadId == GetCurrentThreadId()) {
        proc();
        return true;
    }

    HWND target = nullptr;
    EnumThreadWindows(
        threadId,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            *(HWND*)lParam = hWnd;
            return FALSE;
        },
        (LPARAM)&target);
    if (!target) {
        return false;
    }

    ExclusiveLock lock(g_runLock);
    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                auto cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == message) {
                    try {
                        (*(std::function<void()>*)cwp->lParam)();
                    } catch (...) {
                        Wh_Log(L"XAML thread call failed");
                    }
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook) {
        return false;
    }
    SendMessage(target, message, 0, (LPARAM)&proc);
    UnhookWindowsHookEx(hook);
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Window: contents and layout (window thread only)

constexpr UINT WM_APP_SHOW = WM_APP + 1;
constexpr UINT_PTR IDT_WATCH = 1;   // flyout closed, clicks outside
constexpr UINT_PTR IDT_DELAY = 2;   // before the tooltip of a name
constexpr UINT kTipDelayMs = 600;

// Layout in DIPs.
constexpr float kWidth = 320;
constexpr float kGap = 8;  // from the flyout
constexpr float kOpenRise = 20;
constexpr float kCloseDrop = 8;
constexpr float kPad = 16;
constexpr float kTitleH = 36;
constexpr float kTabsH = 37;
constexpr float kTabX = 8;  // of the first one
constexpr float kTabY = kTitleH + 3;
constexpr float kTabW = (kWidth - 2 * kTabX) / 2;
constexpr float kButton = 28;
constexpr float kButtonIcon = 16;
// In a list, which scrolls: the hint, then a card with a row for each app.
constexpr float kInset = 12;
constexpr float kHintH = 16;
constexpr float kCardTop = kInset + kHintH + 8;
constexpr float kRowH = 44;
constexpr float kRowPad = 12;
constexpr float kIcon = 18;  // most fill their square: at 20, they outweigh the names
constexpr float kIconX = kInset + kRowPad + 1;
constexpr float kToggleW = 40;
constexpr float kToggleH = 20;
constexpr float kNameX = kIconX + kIcon + 15;
constexpr float kToggleX = kWidth - kInset - kRowPad - kToggleW;
constexpr float kNameW = kToggleX - 14 - kNameX;
constexpr float kMaxViewH = kCardTop + 8.5f * kRowH;
constexpr float kScrollZone = kInset;  // scrollbar hit area from the right edge
// What the mouse can be on, besides a row, which goes by its index.
constexpr int kOnNothing = -1;
constexpr int kOnScrollbar = -2;
constexpr int kOnButton = -3;
constexpr int kOnTab = -5;  // the first one; -4 is the other

constexpr PCWSTR kName = L"Tray Icon Toggle";

// Window text in the Windows display language, English when it isn't listed.
LANGID ListLanguage() {
    LANGID language = g_settings.language;
    return language ? language : GetUserDefaultUILanguage();
}

struct Strings {
    PCWSTR hint, running, others, reset;
};

Strings const& Text() {
    static const Strings en{L"Turn off to hide", L"Running", L"Other apps",
                            L"Reset to default"};
    static const Strings es{L"Desactiva para ocultar", L"En ejecución",
                            L"Otras aplicaciones",
                            L"Restablecer valores predeterminados"};
    static const Strings pt{L"Desative para ocultar", L"Em execução",
                            L"Outros apps", L"Voltar ao padrão"};
    static const Strings fr{L"Désactivez pour masquer", L"En cours d’exécution",
                            L"Autres applications",
                            L"Rétablir les valeurs par défaut"};
    static const Strings de{L"Zum Ausblenden ausschalten", L"Wird ausgeführt",
                            L"Andere Apps", L"Auf Standard zurücksetzen"};
    static const Strings it{L"Disattiva per nascondere", L"In esecuzione",
                            L"Altre app", L"Ripristina impostazioni predefinite"};
    static const Strings nl{L"Uitschakelen om te verbergen", L"Actief",
                            L"Andere apps", L"Standaardinstellingen herstellen"};
    static const Strings pl{L"Wyłącz, aby ukryć", L"Uruchomione", L"Inne aplikacje",
                            L"Przywróć domyślne"};
    static const Strings ru{L"Отключите, чтобы скрыть", L"Запущенные",
                            L"Другие приложения",
                            L"Восстановить значения по умолчанию"};
    static const Strings uk{L"Вимкніть, щоб приховати", L"Запущені",
                            L"Інші програми", L"Повернути типові налаштування"};
    static const Strings tr{L"Gizlemek için kapatın", L"Çalışıyor",
                            L"Diğer uygulamalar", L"Varsayılana sıfırla"};
    static const Strings zhHans{L"关闭即可隐藏", L"正在运行", L"其他应用",
                                L"恢复默认设置"};
    static const Strings zhHant{L"關閉即可隱藏", L"執行中", L"其他應用程式",
                                L"還原為預設值"};
    static const Strings ja{L"オフにすると非表示になります", L"実行中",
                            L"その他のアプリ", L"既定値に戻す"};
    static const Strings ko{L"끄면 숨겨집니다", L"실행 중", L"기타 앱",
                            L"기본값으로 초기화"};

    LANGID lang = ListLanguage();
    switch (PRIMARYLANGID(lang)) {
        case LANG_SPANISH: return es;
        case LANG_PORTUGUESE: return pt;
        case LANG_FRENCH: return fr;
        case LANG_GERMAN: return de;
        case LANG_ITALIAN: return it;
        case LANG_DUTCH: return nl;
        case LANG_POLISH: return pl;
        case LANG_RUSSIAN: return ru;
        case LANG_UKRAINIAN: return uk;
        case LANG_TURKISH: return tr;
        case LANG_JAPANESE: return ja;
        case LANG_KOREAN: return ko;
        case LANG_CHINESE: {
            WORD sub = SUBLANGID(lang);
            return sub == SUBLANG_CHINESE_TRADITIONAL ||
                           sub == SUBLANG_CHINESE_HONGKONG ||
                           sub == SUBLANG_CHINESE_MACAU
                       ? zhHant
                       : zhHans;
        }
        default: return en;
    }
}

struct Row {
    TrayApp app;
    std::unique_ptr<Gdiplus::Bitmap> icon;
    bool oneColor = false;               // drawn in the color of the text
    winrt::com_ptr<ID2D1Bitmap> bitmap;  // the icon as it was last drawn,
    float bitmapShown = 0;               // with its app this much shown
    // From hidden, 0, to shown, 1: where the toggle's knob is, the toggle's
    // colors, and the icon's and the name's.
    Animated knob, fill, shown;
    Animated hover, press;
};

struct WindowState {
    std::vector<Row> rows;
    int openCount = 0;   // rows in the first list, the apps in the flyout now
    int tab = 0;         // the selected list, 0 or 1
    Animated page;       // the list in view, on its way to the selected one
    Animated scroll[2];  // of each list
    Animated tabGlow[2], buttonGlow, barWide;  // under the mouse
    // The window: how far to the right of its place and below it, in DIPs, and its
    // opacity.
    Animated offsetX, offsetY, fade;
    bool layered = false;
    bool animating = false;  // the window thread draws a frame per refresh
    FrameClock clock;
    float scale = 1;
    int hover = kOnNothing;    // what the mouse is on,
    int pressed = kOnNothing;  // and what it was pressed on
    bool sbDrag = false;
    float dragStartY = 0;
    float dragStartScroll = 0;
    HWND tooltip = nullptr;
    int tooltipFor = kOnNothing;
    std::wstring tooltipText;
    HWND flyout = nullptr;  // the flyout the list was opened from
    RECT flyoutRect{};      // where it was when the list was last placed
    Thickness flyoutMargin{};
    float maxViewH = kMaxViewH;
    int rise = 1;  // the way it opens: 1 upwards, -1 downwards
    int finalX = 0;
    int finalY = 0;
    bool closing = false;
    bool mouseInside = false;
    bool buttonsDown = false;
    HKEY historyKey = nullptr;     // watched for changes, so the list is
    HANDLE historyEvent = nullptr;  // read again only when Windows edits it
};

// Holds COM objects, as g_draw and g_style do: released in WM_DESTROY, on the
// window's thread, never by the automatic destructor at process exit.
[[clang::no_destroy]] WindowState g_w;
HANDLE g_windowThread;
DWORD g_windowThreadId;
std::atomic<HWND> g_hWnd;
std::atomic<ULONGLONG> g_dismissedAt;  // when a click elsewhere closed the list

// With apps in only one of the lists, there's nothing to switch to.
bool HasTabs() {
    return g_w.openCount < (int)g_w.rows.size();
}

float ListTop() {
    return HasTabs() ? kTitleH + kTabsH : kTitleH;
}

struct RowRange {
    int first, end;
};

RowRange RowsOf(int tab) {
    return tab == 0 ? RowRange{0, g_w.openCount}
                    : RowRange{g_w.openCount, (int)g_w.rows.size()};
}

float ContentHeight(int tab) {
    auto rows = RowsOf(tab);
    return kCardTop + (rows.end - rows.first) * kRowH + kInset;
}

// Of the longest list, so that the window keeps its size.
float FullHeight() {
    return std::min(std::max(ContentHeight(0), ContentHeight(1)), kMaxViewH);
}

float ViewHeight() {
    return std::min(FullHeight(), g_w.maxViewH);
}

float MaxScroll(int tab) {
    return std::max(0.0f, ContentHeight(tab) - ViewHeight());
}

Animated& CurrentScroll() {
    return g_w.scroll[g_w.tab];
}

int Px(float v) {
    return (int)std::lround(v * g_w.scale);
}

// To whole pixels, where edges are sharp and nothing shakes as it scrolls.
float Snap(float v) {
    return Px(v) / g_w.scale;
}

// Where something in a list is in the window.
float ListY(int tab, float y) {
    return Snap(ListTop() + y - g_w.scroll[tab].value);
}

float RowTop(int row) {
    int tab = row >= g_w.openCount ? 1 : 0;
    return ListY(tab, kCardTop + (row - RowsOf(tab).first) * kRowH);
}

std::unique_ptr<Gdiplus::Bitmap> DecodePng(std::vector<BYTE> const& data) {
    IStream* stream =
        data.empty() ? nullptr : SHCreateMemStream(data.data(), (UINT)data.size());
    if (!stream) {
        return nullptr;
    }
    std::unique_ptr<Gdiplus::Bitmap> result;
    {
        Gdiplus::Bitmap decoded(stream);
        if (decoded.GetLastStatus() == Gdiplus::Ok) {
            // Copy, so the bitmap doesn't depend on the stream.
            result = std::make_unique<Gdiplus::Bitmap>(
                decoded.GetWidth(), decoded.GetHeight(), PixelFormat32bppPARGB);
            Gdiplus::Graphics(result.get())
                .DrawImage(&decoded, 0, 0, decoded.GetWidth(),
                           decoded.GetHeight());
        }
    }
    stream->Release();
    return result;
}

template <typename Check>
bool AllPixels(Gdiplus::Bitmap& bitmap, Check check) {
    Gdiplus::BitmapData data;
    Gdiplus::Rect rect(0, 0, bitmap.GetWidth(), bitmap.GetHeight());
    if (bitmap.LockBits(&rect, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB,
                        &data) != Gdiplus::Ok) {
        return false;
    }
    bool all = true;
    for (UINT y = 0; all && y < data.Height; y++) {
        auto line = (DWORD*)((BYTE*)data.Scan0 + y * data.Stride);
        all = std::all_of(line, line + data.Width, check);
    }
    bitmap.UnlockBits(&data);
    return all;
}

// Nearly invisible: no pixel more than faintly opaque.
bool IsBlank(Gdiplus::Bitmap* bitmap) {
    return !bitmap ||
           AllPixels(*bitmap, [](Gdiplus::Color c) { return c.GetA() < 40; });
}

// The executable's own icon, large enough to scale down sharply.
std::unique_ptr<Gdiplus::Bitmap> ExeIcon(std::wstring const& path) {
    constexpr int size = 64;
    HICON icon = nullptr;
    if (FAILED(SHDefExtractIcon(path.c_str(), 0, 0, &icon, nullptr, size)) ||
        !icon) {
        return nullptr;
    }
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), size, -size, 1, 32, BI_RGB};
    void* bits = nullptr;
    HDC dc = CreateCompatibleDC(nullptr);
    HBITMAP dib = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    std::unique_ptr<Gdiplus::Bitmap> result;
    if (dib) {
        HGDIOBJ old = SelectObject(dc, dib);
        DrawIconEx(dc, 0, 0, icon, size, size, 0, nullptr, DI_NORMAL);
        GdiFlush();
        Gdiplus::Bitmap wrapped(size, size, size * 4, PixelFormat32bppPARGB,
                                (BYTE*)bits);
        result = std::make_unique<Gdiplus::Bitmap>(size, size,
                                                   PixelFormat32bppPARGB);
        Gdiplus::Graphics(result.get()).DrawImage(&wrapped, 0, 0, size, size);
        SelectObject(dc, old);
        DeleteObject(dib);
    }
    DeleteDC(dc);
    // Icons without an alpha channel draw as fully transparent above: let
    // GDI+ apply their mask instead.
    if (IsBlank(result.get())) {
        result.reset(Gdiplus::Bitmap::FromHICON(icon));
    }
    DestroyIcon(icon);
    return result;
}

// Whether the tray history changed since the last read (or was never read).
bool HistoryChanged() {
    bool changed = g_w.rows.empty() || !g_w.historyKey ||
                   WaitForSingleObject(g_w.historyEvent, 0) == WAIT_OBJECT_0;
    if (!changed) {
        return false;
    }
    if (!g_w.historyEvent) {
        g_w.historyEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    }
    if (!g_w.historyKey) {
        RegOpenKeyEx(HKEY_CURRENT_USER, L"Control Panel\\NotifyIconSettings", 0,
                     KEY_NOTIFY, &g_w.historyKey);
    }
    ResetEvent(g_w.historyEvent);
    if (g_w.historyKey && g_w.historyEvent) {
        RegNotifyChangeKeyValue(g_w.historyKey, TRUE,
                                REG_NOTIFY_CHANGE_NAME | REG_NOTIFY_CHANGE_LAST_SET,
                                g_w.historyEvent, TRUE);
    }
    return true;
}

// Whether it's all white or all black, made for the theme of the taskbar, which
// may not be the list's.
bool IsWhiteOrBlack(Gdiplus::Bitmap& icon) {
    auto isWhite = [](Gdiplus::Color c) {
        return c.GetA() < 40 || std::min({c.GetR(), c.GetG(), c.GetB()}) > 200;
    };
    auto isBlack = [](Gdiplus::Color c) {
        return c.GetA() < 40 || std::max({c.GetR(), c.GetG(), c.GetB()}) < 55;
    };
    return AllPixels(icon, isWhite) || AllPixels(icon, isBlack);
}

void ReloadRows() {
    auto apps = ScanTrayApps(true);
    UpdateApps(apps);
    g_w.rows.clear();
    g_w.rows.resize(apps.size());
    for (size_t i = 0; i < apps.size(); i++) {
        auto& row = g_w.rows[i];
        // The executable's icon is sharper than the small snapshot Windows
        // keeps of the tray icon, which is the fallback.
        if (!apps[i].hosted) {
            row.icon = ExeIcon(apps[i].path);
        }
        if (IsBlank(row.icon.get())) {
            row.icon = DecodePng(apps[i].png);
            row.oneColor = row.icon && IsWhiteOrBlack(*row.icon);
        }
        apps[i].png = {};
        row.app = std::move(apps[i]);
    }
}

// Puts apps with an icon in the flyout first, each group by name, and
// returns how many there are.
int SortRows() {
    std::vector<std::wstring> open;
    {
        SharedLock lock(g_lock);
        for (auto& icon : g_currentIcons) {
            open.push_back(AppForIconLocked(icon));
        }
    }
    auto isOpen = [&open](Row const& row) {
        return std::find(open.begin(), open.end(), row.app.key) != open.end();
    };
    auto& rows = g_w.rows;
    auto mid = std::stable_partition(rows.begin(), rows.end(), isOpen);
    auto byName = [](Row const& a, Row const& b) {
        return _wcsicmp(a.app.name.c_str(), b.app.name.c_str()) < 0;
    };
    std::sort(rows.begin(), mid, byName);
    std::sort(mid, rows.end(), byName);
    return (int)(mid - rows.begin());
}

bool StepContents(float ms) {
    bool moving = false;
    auto step = [&](Animated& value, float target, float duration,
                    Curve const& curve) {
        value.Go(target, duration, curve);
        moving |= value.Step(ms);
    };
    for (int i = 0; i < (int)g_w.rows.size(); i++) {
        auto& row = g_w.rows[i];
        float shown = IsHidden(row.app.key) ? 0 : 1;
        bool hover = i == g_w.hover, pressed = hover && i == g_w.pressed;
        step(row.knob, shown, kToggleKnobMs, kToggleKnob);
        step(row.fill, shown, kFasterMs, kFade);
        step(row.shown, shown, kFastMs, kFade);
        step(row.hover, hover, kFasterMs, kFade);
        step(row.press, pressed, kFasterMs, kEnterOrLeave);
    }
    step(g_w.page, g_w.tab, kNormalMs, kPointToPoint);
    for (int tab : {0, 1}) {
        step(g_w.tabGlow[tab], g_w.hover == kOnTab + tab, kFasterMs, kFade);
    }
    step(g_w.buttonGlow, g_w.hover == kOnButton, kFasterMs, kFade);
    step(g_w.barWide, g_w.hover == kOnScrollbar || g_w.sbDrag, kFastMs,
         kEnterOrLeave);
    return moving;
}

void LoadRows() {
    // Scanning the history and extracting icons is slow: keep the rows until
    // Windows changes the history.
    if (HistoryChanged()) {
        ReloadRows();
    }
    int open = SortRows();
    // With nothing in the flyout, all go in one list.
    g_w.openCount = open ? open : (int)g_w.rows.size();
    g_w.tab = 0;
    for (auto& scroll : g_w.scroll) {
        scroll.Set(0);
    }
    g_w.hover = g_w.pressed = kOnNothing;
    g_w.sbDrag = false;
    StepContents(kAtOnce);  // it opens with everything where it should be
}

struct Thumb {
    float trackTop, trackH, y, h;
};

Thumb GetThumb(int tab) {
    float viewH = ViewHeight();
    Thumb t;
    t.trackTop = ListTop() + 4;
    t.trackH = viewH - 8;
    t.h = std::max(24.0f, t.trackH * viewH / ContentHeight(tab));
    float maxScroll = MaxScroll(tab);
    t.y = t.trackTop +
          (maxScroll > 0 ? (t.trackH - t.h) *
                               std::min(g_w.scroll[tab].value / maxScroll, 1.0f)
                         : 0);
    return t;
}

////////////////////////////////////////////////////////////////////////////////
// Window: drawing

bool IsDarkTheme() {
    if (Theme theme = g_settings.theme; theme != Theme::Windows) {
        return theme == Theme::Dark;
    }
    DWORD value = 0, size = sizeof(value);
    return RegGetValue(
               HKEY_CURRENT_USER,
               L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
               L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
               &size) != ERROR_SUCCESS ||
           value == 0;
}

using Color = D2D1_COLOR_F;

Color WithAlpha(Color c, float alpha) {
    return {c.r, c.g, c.b, c.a * alpha};
}

Color Mix(Color a, Color b, float k) {
    return {a.r + (b.r - a.r) * k, a.g + (b.g - a.g) * k, a.b + (b.b - a.b) * k,
            a.a + (b.a - a.a) * k};
}

// The accent shade Windows uses for toggles: lighter in dark mode, darker in
// light mode (AccentPalette: light3, light2, light1, accent, dark1, ...).
Color AccentColor(bool dark) {
    BYTE palette[32];
    DWORD size = sizeof(palette);
    if (RegGetValue(HKEY_CURRENT_USER,
                    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
                    L"AccentPalette", RRF_RT_REG_BINARY, nullptr, palette,
                    &size) == ERROR_SUCCESS &&
        size >= 32) {
        BYTE* c = palette + (dark ? 1 : 4) * 4;
        return {c[0] / 255.0f, c[1] / 255.0f, c[2] / 255.0f, 1};
    }
    return D2D1::ColorF(dark ? 0x4CC2FF : 0x005FB8);
}

struct Palette {
    Color bg, titleBar, text, muted, button, hover, card, edge, offStroke,
        offKnob, onKnob, tooltip, accent;
};

Palette GetPalette() {
    bool dark = IsDarkTheme();
    using D2D1::ColorF;
    if (dark) {
        return {.bg = ColorF(0x2C2C2C),
                .titleBar = ColorF(0x000000, 0.3f),
                .text = ColorF(0xFFFFFF),
                .muted = ColorF(0xB8B8B8),
                .button = ColorF(0xFFFFFF, 0.07f),
                .hover = ColorF(0xFFFFFF, 0.04f),
                .card = ColorF(0xFFFFFF, 0.05f),
                .edge = ColorF(0xFFFFFF, 0.085f),
                .offStroke = ColorF(0x9A9A9A),
                .offKnob = ColorF(0xCFCFCF),
                .onKnob = ColorF(0x000000),
                .tooltip = ColorF(0x4A4A4A),
                .accent = AccentColor(true)};
    }
    return {.bg = ColorF(0xF9F9F9),
            .titleBar = ColorF(0x000000, 0.06f),
            .text = ColorF(0x1A1A1A),
            .muted = ColorF(0x555555),
            .button = ColorF(0x000000, 0.05f),
            .hover = ColorF(0x000000, 0.035f),
            .card = ColorF(0xFFFFFF, 0.62f),
            .edge = ColorF(0x000000, 0.095f),
            .offStroke = ColorF(0x868686),
            .offKnob = ColorF(0x5C5C5C),
            .onKnob = ColorF(0xFFFFFF),
            .tooltip = ColorF(0xFFFFFF),
            .accent = AccentColor(false)};
}

constexpr D2D1_PIXEL_FORMAT kPixelFormat{DXGI_FORMAT_B8G8R8A8_UNORM,
                                         D2D1_ALPHA_MODE_PREMULTIPLIED};

struct Renderer {
    winrt::com_ptr<ID2D1Factory> factory;
    winrt::com_ptr<IDWriteFactory> write;
    winrt::com_ptr<ID2D1DCRenderTarget> target;
    winrt::com_ptr<ID2D1SolidColorBrush> brush;
    winrt::com_ptr<ID2D1PathGeometry> resetIcon;
    winrt::com_ptr<ID2D1StrokeStyle> roundStroke;
};

[[clang::no_destroy]] Renderer g_draw;

// "undo-2" from Lucide (https://lucide.dev), on its 24x24 grid.
//
// ISC License
//
// Copyright (c) 2026 Lucide Icons and Contributors
//
// Permission to use, copy, modify, and/or distribute this software for any
// purpose with or without fee is hereby granted, provided that the above
// copyright notice and this permission notice appear in all copies.
//
// THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
// WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
// MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
// ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
// WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
// ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
// OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
winrt::com_ptr<ID2D1PathGeometry> MakeResetIcon() {
    winrt::com_ptr<ID2D1PathGeometry> icon;
    winrt::com_ptr<ID2D1GeometrySink> sink;
    if (FAILED(g_draw.factory->CreatePathGeometry(icon.put())) ||
        FAILED(icon->Open(sink.put()))) {
        return nullptr;
    }
    sink->BeginFigure({9, 14}, D2D1_FIGURE_BEGIN_HOLLOW);
    sink->AddLine({4, 9});
    sink->AddLine({9, 4});
    sink->EndFigure(D2D1_FIGURE_END_OPEN);
    sink->BeginFigure({4, 9}, D2D1_FIGURE_BEGIN_HOLLOW);
    sink->AddLine({14.5f, 9});
    sink->AddArc(D2D1::ArcSegment({14.5f, 20}, {5.5f, 5.5f}, 0,
                                  D2D1_SWEEP_DIRECTION_CLOCKWISE,
                                  D2D1_ARC_SIZE_SMALL));
    sink->AddLine({11, 20});
    sink->EndFigure(D2D1_FIGURE_END_OPEN);
    return SUCCEEDED(sink->Close()) ? icon : nullptr;
}

void StartRenderer() {
    D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, g_draw.factory.put());
    DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                        (IUnknown**)g_draw.write.put());
    // In memory: the window is small, and a graphics card's context costs more to
    // keep in Explorer than it saves.
    auto properties =
        D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_SOFTWARE, kPixelFormat);
    if (!g_draw.factory || !g_draw.write ||
        FAILED(g_draw.factory->CreateDCRenderTarget(&properties,
                                                    g_draw.target.put()))) {
        Wh_Log(L"Direct2D isn't available: the list can't be drawn");
        return;
    }
    g_draw.target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    g_draw.target->CreateSolidColorBrush(D2D1::ColorF(0), g_draw.brush.put());
    g_draw.resetIcon = MakeResetIcon();
    g_draw.factory->CreateStrokeStyle(
        D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                                    D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND),
        nullptr, 0, g_draw.roundStroke.put());
}

// Starts drawing in dc, in DIPs, on the given color. Nothing shows until EndDraw,
// which copies the whole frame at once.
bool BeginDraw(HDC dc, RECT const& rc, Color background) {
    if (FAILED(g_draw.target->BindDC(dc, &rc))) {
        return false;
    }
    g_draw.target->SetDpi(96 * g_w.scale, 96 * g_w.scale);
    g_draw.target->BeginDraw();
    g_draw.target->Clear(background);
    return true;
}

ID2D1SolidColorBrush* Ink(Color c) {
    g_draw.brush->SetColor(c);
    return g_draw.brush.get();
}

struct Box {
    float x, y, w, h;

    D2D1_RECT_F Edges() const { return {x, y, x + w, y + h}; }
    bool Contains(float px, float py) const {
        return px >= x && px < x + w && py >= y && py < y + h;
    }
};

// The thinnest line that's sharp at any scale.
float Hairline() {
    return std::max(1.0f, std::floor(g_w.scale)) / g_w.scale;
}

void FillBox(Color c, Box box, float radius = 0) {
    if (radius > 0) {
        g_draw.target->FillRoundedRectangle({box.Edges(), radius, radius}, Ink(c));
    } else {
        g_draw.target->FillRectangle(box.Edges(), Ink(c));
    }
}

void StrokeBox(Color c, Box box, float radius) {
    float line = Hairline(), half = line / 2;
    g_draw.target->DrawRoundedRectangle(
        {Box{box.x + half, box.y + half, box.w - line, box.h - line}.Edges(),
         radius - half, radius - half},
        Ink(c), line);
}

using TextFont = winrt::com_ptr<IDWriteTextFormat>;

// Text that doesn't fit is cut at its end or, given a character, before the last one.
TextFont MakeFont(LANGID language, PCWSTR family, float size,
                  DWRITE_FONT_WEIGHT weight, WCHAR cutBefore = 0) {
    TextFont font;
    // Tells Chinese characters from Japanese ones, which share their codes.
    WCHAR locale[LOCALE_NAME_MAX_LENGTH] = L"";
    LCIDToLocaleName(language, locale, ARRAYSIZE(locale), 0);
    if (FAILED(g_draw.write->CreateTextFormat(
            family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, size, locale, font.put()))) {
        return nullptr;
    }
    winrt::com_ptr<IDWriteInlineObject> ellipsis;
    g_draw.write->CreateEllipsisTrimmingSign(font.get(), ellipsis.put());
    DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, cutBefore,
                             cutBefore ? 1u : 0u};
    font->SetTrimming(&trimming, ellipsis.get());
    font->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    font->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    return font;
}

float TextWidth(TextFont const& font, std::wstring_view text) {
    winrt::com_ptr<IDWriteTextLayout> layout;
    DWRITE_TEXT_METRICS metrics{};
    if (font && SUCCEEDED(g_draw.write->CreateTextLayout(
                    text.data(), (UINT32)text.size(), font.get(), 10000, 100,
                    layout.put()))) {
        layout->GetMetrics(&metrics);
    }
    return metrics.width;
}

// Centered vertically in the box.
void DrawString(TextFont const& font, Color c, std::wstring_view text, Box box,
                bool centered = false) {
    if (font) {
        font->SetTextAlignment(centered ? DWRITE_TEXT_ALIGNMENT_CENTER
                                        : DWRITE_TEXT_ALIGNMENT_LEADING);
        g_draw.target->DrawText(text.data(), (UINT32)text.size(), font.get(),
                                box.Edges(), Ink(c));
    }
}

// Shows every hidden icon again.
Box ButtonBox() {
    constexpr float margin = (kTitleH - kButton) / 2;
    return {kWidth - margin - kButton, margin, kButton, kButton};
}

Box TabBox(int tab) {
    return {kTabX + tab * kTabW, kTabY, kTabW, kTitleH + kTabsH - kTabY};
}

Box CardBox(int tab) {
    auto rows = RowsOf(tab);
    return {kInset, RowTop(rows.first), kWidth - 2 * kInset,
            (rows.end - rows.first) * kRowH};
}

// The selected tab, where the first one goes. It opens to its list, like the tabs
// of File Explorer.
winrt::com_ptr<ID2D1PathGeometry> MakeTabShape() {
    winrt::com_ptr<ID2D1PathGeometry> tab;
    winrt::com_ptr<ID2D1GeometrySink> sink;
    if (FAILED(g_draw.factory->CreatePathGeometry(tab.put())) ||
        FAILED(tab->Open(sink.put()))) {
        return nullptr;
    }
    auto arc = [&](float x, float y, float radius, D2D1_SWEEP_DIRECTION sweep) {
        sink->AddArc(D2D1::ArcSegment({x, y}, {radius, radius}, 0, sweep,
                                      D2D1_ARC_SIZE_SMALL));
    };
    constexpr float kCorner = 7, kFoot = 6;
    float left = Snap(kTabX), right = Snap(kTabX + kTabW);
    float top = Snap(kTabY), bottom = Snap(kTitleH + kTabsH);
    sink->BeginFigure({left - kFoot, bottom}, D2D1_FIGURE_BEGIN_FILLED);
    arc(left, bottom - kFoot, kFoot, D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE);
    sink->AddLine({left, top + kCorner});
    arc(left + kCorner, top, kCorner, D2D1_SWEEP_DIRECTION_CLOCKWISE);
    sink->AddLine({right - kCorner, top});
    arc(right, top + kCorner, kCorner, D2D1_SWEEP_DIRECTION_CLOCKWISE);
    sink->AddLine({right, bottom - kFoot});
    arc(right + kFoot, bottom, kFoot, D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE);
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    return SUCCEEDED(sink->Close()) ? tab : nullptr;
}

// What the list is drawn with, made once per opening: none of it changes while
// it's open.
struct ListStyle {
    Palette palette;
    TextFont name, tab, otherTab, small;    // in the language of the list
    TextFont row, rowWithEnding, smallRow;  // in the one of Windows, for app names
    winrt::com_ptr<ID2D1PathGeometry> tabShape;
};

[[clang::no_destroy]] ListStyle g_style;

void PrepareStyle() {
    g_style.palette = GetPalette();
    PCWSTR text = L"Segoe UI Variable Text", small = L"Segoe UI Variable Small";
    LANGID list = ListLanguage(), windows = GetUserDefaultUILanguage();
    g_style.name = MakeFont(list, small, 12, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    g_style.tab = MakeFont(list, text, 14, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    g_style.otherTab = MakeFont(list, text, 14, DWRITE_FONT_WEIGHT_NORMAL);
    g_style.small = MakeFont(list, small, 12, DWRITE_FONT_WEIGHT_NORMAL);
    g_style.row = MakeFont(windows, text, 14, DWRITE_FONT_WEIGHT_NORMAL);
    g_style.rowWithEnding =
        MakeFont(windows, text, 14, DWRITE_FONT_WEIGHT_NORMAL, L'(');
    g_style.smallRow = MakeFont(windows, small, 12, DWRITE_FONT_WEIGHT_NORMAL);
    g_style.tabShape = MakeTabShape();
}

std::vector<DWORD> ScaleIcon(Gdiplus::Bitmap& icon, int size) {
    std::vector<DWORD> pixels(size * size);
    Gdiplus::Bitmap scaled(size, size, size * 4, PixelFormat32bppPARGB,
                           (BYTE*)pixels.data());
    Gdiplus::Graphics g(&scaled);
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
    g.DrawImage(&icon, 0, 0, size, size);
    return pixels;
}

// Hidden apps, at 0, are gray and faded.
std::vector<DWORD> FadeIcon(std::vector<DWORD> pixels, float shown) {
    float alpha = 0.45f + 0.55f * shown;
    for (auto& pixel : pixels) {
        auto c = (BYTE*)&pixel;  // B, G, R, A
        float gray = 0.11f * c[0] + 0.59f * c[1] + 0.3f * c[2];
        for (int i = 0; i < 3; i++) {
            c[i] = (BYTE)((gray + (c[i] - gray) * shown) * alpha);
        }
        c[3] = (BYTE)(c[3] * alpha);
    }
    return pixels;
}

void DrawAppIcon(Palette const& p, Row& row, float x, float y) {
    if (!row.icon) {
        return;
    }
    UINT size = Px(kIcon);
    float shown = row.shown.value;
    if (!row.bitmap || row.bitmap->GetPixelSize().width != size ||
        row.bitmapShown != shown) {
        auto pixels = FadeIcon(ScaleIcon(*row.icon, size), shown);
        row.bitmap = nullptr;
        g_draw.target->CreateBitmap({size, size}, pixels.data(), size * 4,
                                    D2D1::BitmapProperties(kPixelFormat),
                                    row.bitmap.put());
        row.bitmapShown = shown;
    }
    if (!row.bitmap) {
        return;
    }
    auto edges = Box{Snap(x), Snap(y), size / g_w.scale, size / g_w.scale}.Edges();
    if (row.oneColor) {
        // Direct2D only fills a mask without antialiasing.
        g_draw.target->SetAntialiasMode(D2D1_ANTIALIAS_MODE_ALIASED);
        g_draw.target->FillOpacityMask(row.bitmap.get(), Ink(p.text),
                                       D2D1_OPACITY_MASK_CONTENT_GRAPHICS, &edges);
        g_draw.target->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    } else {
        g_draw.target->DrawBitmap(row.bitmap.get(), edges);
    }
}

// Sized and animated like Windows' own toggles.
void DrawToggle(Palette const& p, Row const& row, Box box) {
    float on = row.fill.value, press = row.press.value;
    if (on < 1) {
        StrokeBox(WithAlpha(p.offStroke, 1 - on), box, box.h / 2);
    }
    if (on > 0) {
        FillBox(WithAlpha(p.accent, on), box, box.h / 2);
    }
    float h = 12 + 2 * std::max(row.hover.value, press), w = h + 3 * press;
    float margin = (box.h - h) / 2;
    float x = box.x + margin + (box.w - 2 * margin - w) * row.knob.value;
    FillBox(Mix(p.offKnob, p.onKnob, on), {x, box.y + margin, w, h}, h / 2);
}

// An ending in parentheses tells apart apps of the same name, so it's kept if it fits.
TextFont const& FontForName(std::wstring const& name) {
    size_t ending = name.ends_with(L')') ? name.rfind(L'(') : std::wstring::npos;
    bool keep = ending != std::wstring::npos &&
                TextWidth(g_style.row, L"…" + name.substr(ending)) < kNameW;
    return keep ? g_style.rowWithEnding : g_style.row;
}

void DrawRow(Palette const& p, int index, float y) {
    auto& row = g_w.rows[index];
    DrawAppIcon(p, row, kIconX, y + (kRowH - kIcon) / 2);
    DrawString(FontForName(row.app.name),
               WithAlpha(p.text, 0.6f + 0.4f * row.shown.value), row.app.name,
               {kNameX, y, kNameW, kRowH});
    DrawToggle(p, row, {kToggleX, y + (kRowH - kToggleH) / 2, kToggleW, kToggleH});
}

void DrawCard(Palette const& p, int tab) {
    auto rows = RowsOf(tab);
    if (rows.first == rows.end) {
        return;
    }
    constexpr float kRadius = 7;
    auto card = CardBox(tab);
    FillBox(p.card, card, kRadius);
    for (int i = rows.first; i < rows.end; i++) {
        float y = RowTop(i);
        if (y + kRowH < ListTop() || y > ListTop() + ViewHeight()) {
            continue;
        }
        if (float hover = g_w.rows[i].hover.value; hover > 0) {
            // The card, cut to the row, for its corners.
            g_draw.target->PushAxisAlignedClip(Box{card.x, y, card.w, kRowH}.Edges(),
                                               D2D1_ANTIALIAS_MODE_ALIASED);
            FillBox(WithAlpha(p.hover, hover), card, kRadius);
            g_draw.target->PopAxisAlignedClip();
        }
        if (i > rows.first) {
            // Between the card's edges, which are translucent too.
            float line = Hairline();
            FillBox(p.edge, {card.x + line, y, card.w - 2 * line, line});
        }
        DrawRow(p, i, y);
    }
    StrokeBox(p.edge, card, kRadius);
}

// Over the list's right margin, so that it never moves the content.
void DrawScrollbar(Palette const& p, int tab) {
    if (MaxScroll(tab) == 0) {
        return;
    }
    auto t = GetThumb(tab);
    bool current = tab == g_w.tab;
    float wide = current ? g_w.barWide.value : 0;
    float w = 3 + 3 * wide, x = kWidth - 3 - w;
    FillBox(WithAlpha(p.muted, 0.14f * wide), {x, t.trackTop, w, t.trackH}, w / 2);
    FillBox(WithAlpha(p.muted, current && g_w.sbDrag ? 0.9f : 0.47f + 0.28f * wide),
            {x, t.y, w, t.h}, w / 2);
}

void DrawLists(Palette const& p) {
    float top = Snap(ListTop()), bottom = Snap(ListTop() + ViewHeight());
    g_draw.target->PushAxisAlignedClip(Box{0, top, kWidth, bottom - top}.Edges(),
                                       D2D1_ANTIALIAS_MODE_ALIASED);
    for (int tab : {0, 1}) {
        float x = (tab - g_w.page.value) * kWidth;
        if (std::abs(x) >= kWidth) {
            continue;
        }
        g_draw.target->SetTransform(D2D1::Matrix3x2F::Translation(x, 0));
        DrawString(g_style.small, p.muted, Text().hint,
                   {kPad, ListY(tab, kInset), kWidth - 2 * kPad, kHintH});
        DrawCard(p, tab);
        // Where it's cut once it scrolls: the tab above is open to it.
        float scrolled = std::min(g_w.scroll[tab].value / kInset, 1.0f);
        FillBox(WithAlpha(p.edge, scrolled),
                {0, top, kWidth, Hairline()});
        DrawScrollbar(p, tab);
    }
    g_draw.target->SetTransform(D2D1::Matrix3x2F::Identity());
    g_draw.target->PopAxisAlignedClip();
}

void DrawTabs(Palette const& p) {
    float page = g_w.page.value;
    auto drawShape = [](float tab, Color c) {
        if (g_style.tabShape) {
            g_draw.target->SetTransform(
                D2D1::Matrix3x2F::Translation(tab * kTabW, 0));
            g_draw.target->FillGeometry(g_style.tabShape.get(), Ink(c));
            g_draw.target->SetTransform(D2D1::Matrix3x2F::Identity());
        }
    };
    // Under the mouse, a tab starts to open. The selected one slides over them.
    for (int tab : {0, 1}) {
        drawShape(tab, WithAlpha(p.bg, 0.5f * g_w.tabGlow[tab].value));
    }
    drawShape(page, p.bg);
    for (int tab : {0, 1}) {
        float on = tab == 0 ? 1 - page : page;
        DrawString(tab == g_w.tab ? g_style.tab : g_style.otherTab,
                   Mix(p.muted, p.text, std::max(on, g_w.tabGlow[tab].value)),
                   tab == 0 ? Text().running : Text().others, TabBox(tab), true);
    }
}

bool AnyRowHidden() {
    return std::any_of(g_w.rows.begin(), g_w.rows.end(),
                       [](Row const& row) { return IsHidden(row.app.key); });
}

void DrawHeader(Palette const& p) {
    auto button = ButtonBox();
    FillBox(p.titleBar, {0, 0, kWidth, Snap(ListTop())});
    DrawString(g_style.name, p.text, kName, {kPad, 0, button.x - kPad, kTitleH});
    if (HasTabs()) {
        DrawTabs(p);
    }
    bool enabled = AnyRowHidden();
    if (enabled) {
        FillBox(WithAlpha(p.button, g_w.buttonGlow.value), button, 6);
    }
    if (g_draw.resetIcon) {
        float inset = (kButton - kButtonIcon) / 2, unit = kButtonIcon / 24;
        g_draw.target->SetTransform(
            D2D1::Matrix3x2F::Scale(unit, unit) *
            D2D1::Matrix3x2F::Translation(button.x + inset, button.y + inset));
        g_draw.target->DrawGeometry(
            g_draw.resetIcon.get(),
            Ink(enabled ? p.text : WithAlpha(p.offStroke, 0.6f)), 2.25f,
            g_draw.roundStroke.get());
        g_draw.target->SetTransform(D2D1::Matrix3x2F::Identity());
    }
}

void Paint(HWND hWnd, HDC hdc) {
    RECT rc;
    GetClientRect(hWnd, &rc);
    Palette const& p = g_style.palette;
    if (BeginDraw(hdc, rc, p.bg)) {
        DrawLists(p);
        DrawHeader(p);
        g_draw.target->EndDraw();
    }
}

////////////////////////////////////////////////////////////////////////////////
// Window: tooltip

void HideTooltip() {
    KillTimer(g_w.tooltip, IDT_DELAY);
    ShowWindow(g_w.tooltip, SW_HIDE);
    g_w.tooltipFor = kOnNothing;
}

TextFont const& TooltipFont() {
    return g_w.tooltipFor == kOnButton ? g_style.small : g_style.smallRow;
}

void ShowTooltip() {
    int target = g_w.tooltipFor;
    if (target == kOnNothing || g_w.closing) {
        return;
    }
    bool onButton = target == kOnButton;
    g_w.tooltipText = onButton ? Text().reset : g_w.rows[target].app.name;
    int w = Px(std::ceil(TextWidth(TooltipFont(), g_w.tooltipText)) + 2 * 10);
    int h = Px(30);

    // Above what it describes, or below when there's no room.
    float top = onButton ? 0 : RowTop(target);
    float bottom = top + (onButton ? kTitleH : kRowH);
    int x = g_w.finalX + (onButton ? Px(ButtonBox().x + kButton / 2) - w / 2
                                   : Px(kNameX) - Px(9));
    int y = g_w.finalY + Px(top) - Px(4) - h;
    POINT at{g_w.finalX, g_w.finalY};
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfo(MonitorFromPoint(at, MONITOR_DEFAULTTONEAREST), &mi);
    if (y < mi.rcWork.top) {
        y = g_w.finalY + Px(bottom) + Px(4);
    }
    x = std::max((int)mi.rcWork.left, std::min(x, (int)mi.rcWork.right - w));
    // Without the list, which stays behind the flyout.
    SetWindowPos(g_w.tooltip, HWND_TOPMOST, x, y, w, h,
                 SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW);
}

bool IsTruncated(Row const& row) {
    return TextWidth(g_style.row, row.app.name) > kNameW;
}

// What the button does shows at once, to be read before a click. A name that
// doesn't fit waits for the list to stop and the mouse to rest on it.
void UpdateTooltip() {
    int target = g_w.hover;
    if (target != kOnButton && (target < 0 || CurrentScroll().Moving() ||
                                !IsTruncated(g_w.rows[target]))) {
        target = kOnNothing;
    }
    if (target == g_w.tooltipFor) {
        return;
    }
    HideTooltip();
    g_w.tooltipFor = target;
    if (target == kOnButton) {
        ShowTooltip();
    } else if (target >= 0) {
        SetTimer(g_w.tooltip, IDT_DELAY, kTipDelayMs, nullptr);
    }
}

void PaintTooltip(HWND hWnd, HDC hdc) {
    RECT rc;
    GetClientRect(hWnd, &rc);
    if (BeginDraw(hdc, rc, g_style.palette.tooltip)) {
        DrawString(TooltipFont(), g_style.palette.text, g_w.tooltipText,
                   {0, 0, rc.right / g_w.scale, rc.bottom / g_w.scale}, true);
        g_draw.target->EndDraw();
    }
}

constexpr PCWSTR kTooltipClass = L"Windhawk_" WH_MOD_ID L"_tooltip";

LRESULT CALLBACK TooltipProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;  // the mouse goes to the list under it
        case WM_TIMER:
            KillTimer(hWnd, wParam);
            ShowTooltip();
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            PaintTooltip(hWnd, hdc);
            EndPaint(hWnd, &ps);
            return 0;
        }
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

////////////////////////////////////////////////////////////////////////////////
// Window: behavior

// The flyout's window, when it's open.
HWND FindFlyoutWindow() {
    HWND found = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid;
            WCHAR cls[64];
            if (GetWindowThreadProcessId(hWnd, &pid) &&
                pid == GetCurrentProcessId() && IsWindowVisible(hWnd) &&
                GetClassName(hWnd, cls, ARRAYSIZE(cls)) &&
                _wcsicmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0) {
                *(HWND*)lParam = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        (LPARAM)&found);
    return found;
}

bool AnyMouseButtonDown() {
    return (GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON) |
            GetAsyncKeyState(VK_MBUTTON)) &
           0x8000;
}

void ApplyWindowTheme(HWND hWnd, DWM_WINDOW_CORNER_PREFERENCE corner) {
    BOOL dark = IsDarkTheme();
    DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark,
                          sizeof(dark));
    DwmSetWindowAttribute(hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner,
                          sizeof(corner));
}

void SetLayered(HWND hWnd, bool layered) {
    LONG_PTR ex = GetWindowLongPtr(hWnd, GWL_EXSTYLE);
    SetWindowLongPtr(hWnd, GWL_EXSTYLE,
                     layered ? ex | WS_EX_LAYERED : ex & ~WS_EX_LAYERED);
    g_w.layered = layered;
}

void ApplyFade(HWND hWnd) {
    SetLayeredWindowAttributes(hWnd, 0, (BYTE)(255 * g_w.fade.value), LWA_ALPHA);
}

void StartAnimating() {
    if (!g_w.animating) {
        g_w.animating = true;
        g_w.clock.Start();
    }
}

void HideNow(HWND hWnd) {
    g_w.closing = g_w.animating = g_w.mouseInside = false;
    HideTooltip();
    ShowWindow(hWnd, SW_HIDE);
}

void HideWindow(HWND hWnd) {
    if (!IsWindowVisible(hWnd) || g_w.closing) {
        return;
    }
    KillTimer(hWnd, IDT_WATCH);
    HideTooltip();
    g_w.closing = true;
    SetLayered(hWnd, true);
    ApplyFade(hWnd);
    g_w.fade.Go(0, kFasterMs, kFade);
    g_w.offsetY.Go(g_w.rise * kCloseDrop, kFastMs, kEnterOrLeave);
    StartAnimating();
}

int WindowHeight(float viewH) {
    return Px(ListTop() + viewH);
}

// Sets where the window goes: above the flyout or, when there's no room there
// (taskbar at the top), below it, aligned to its right edge. The list gets
// shorter to fit; when it wouldn't show even a few apps, it goes to the side.
void PlaceNextTo(RECT const& anchor, RECT const& work) {
    int gap = Px(kGap);
    int w = Px(kWidth);
    float full = FullHeight();
    int least = WindowHeight(std::min(full, kCardTop + 3 * kRowH));
    int above = anchor.top - gap - work.top;
    int below = work.bottom - gap - anchor.bottom;
    auto fit = [full](int room) {
        return std::min(full, room / g_w.scale - ListTop() - 1);
    };

    g_w.finalX = std::clamp((int)anchor.right - w, (int)work.left,
                            std::max((int)work.left, (int)work.right - w));
    g_w.rise = 1;
    if (WindowHeight(full) <= above || (above >= below && least <= above)) {
        g_w.maxViewH = WindowHeight(full) <= above ? full : fit(above);
        g_w.finalY = anchor.top - gap - WindowHeight(g_w.maxViewH);
    } else if (least <= below) {
        g_w.maxViewH = WindowHeight(full) <= below ? full : fit(below);
        g_w.finalY = anchor.bottom + gap;
        g_w.rise = -1;
    } else {
        g_w.maxViewH = std::max(kRowH, fit(work.bottom - work.top));
        int left = anchor.left - gap - w;
        g_w.finalX = left >= work.left ? left
                                       : std::min((int)anchor.right + gap,
                                                  (int)work.right - w);
        g_w.finalY = std::clamp(
            (int)anchor.top, (int)work.top,
            std::max((int)work.top,
                     (int)work.bottom - WindowHeight(g_w.maxViewH)));
    }
    for (int tab : {0, 1}) {
        if (float end = MaxScroll(tab); g_w.scroll[tab].to > end) {
            g_w.scroll[tab].Go(end, kFastMs, kPointToPoint);
        }
    }
}

// The flyout as it shows, without the margin its window has around it.
bool GetFlyoutRect(RECT* rect) {
    if (!GetWindowRect(g_w.flyout, rect)) {
        return false;
    }
    auto const& margin = g_w.flyoutMargin;
    rect->left += Px(margin.Left);
    rect->top += Px(margin.Top);
    rect->right -= Px(margin.Right);
    rect->bottom -= Px(margin.Bottom);
    return true;
}

bool FlyoutChanged() {
    RECT flyout;
    return GetFlyoutRect(&flyout) && !EqualRect(&flyout, &g_w.flyoutRect);
}

void PlaceWindow() {
    GetFlyoutRect(&g_w.flyoutRect);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfo(MonitorFromRect(&g_w.flyoutRect, MONITOR_DEFAULTTONEAREST), &mi);
    PlaceNextTo(g_w.flyoutRect, mi.rcWork);
}

// Windows resizes the flyout all at once. The list slides to its new place next to
// it, for the eye to follow.
void FollowFlyout() {
    int x = g_w.finalX, y = g_w.finalY;
    PlaceWindow();
    auto slide = [](Animated& offset, int from, int to) {
        if (from != to) {
            offset.Set(offset.value + (from - to) / g_w.scale);
            offset.Go(0, kFastMs, kPointToPoint);
        }
    };
    slide(g_w.offsetX, x, g_w.finalX);
    slide(g_w.offsetY, y, g_w.finalY);
    if (IsWindowVisible(g_w.tooltip)) {
        HideTooltip();
    }
}

void MoveToPlace(HWND hWnd, HWND after, UINT flags) {
    SetWindowPos(hWnd, after, g_w.finalX + Px(g_w.offsetX.value),
                 g_w.finalY + Px(g_w.offsetY.value), Px(kWidth),
                 WindowHeight(ViewHeight()), SWP_NOACTIVATE | flags);
}

void ShowList(HWND hWnd) {
    HideTooltip();
    g_w.flyout = FindFlyoutWindow();
    LoadRows();
    if (!g_draw.brush || !IsWindowVisible(g_w.flyout)) {
        return;  // nothing to draw with, or the flyout closed in the meantime
    }
    g_w.closing = false;
    ApplyWindowTheme(hWnd, DWMWCP_ROUND);
    ApplyWindowTheme(g_w.tooltip, DWMWCP_ROUNDSMALL);
    COLORREF edge = IsDarkTheme() ? RGB(0x70, 0x70, 0x70) : RGB(0xB8, 0xB8, 0xB8);
    DwmSetWindowAttribute(g_w.tooltip, DWMWA_BORDER_COLOR, &edge, sizeof(edge));
    // Of the monitor the window goes to, not of the one it was last on.
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(MonitorFromWindow(g_w.flyout, MONITOR_DEFAULTTONEAREST),
                     MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
    g_w.scale = dpiX / 96.0f;
    PrepareStyle();
    g_w.flyoutMargin = {};
    RunOnXamlThread([] { g_w.flyoutMargin = FlyoutMargin(); });
    PlaceWindow();

    // Comes from the flyout's side and fades in, like the flyouts of the taskbar.
    if (!IsWindowVisible(hWnd)) {
        g_w.fade.Set(0);
        g_w.offsetX.Set(0);
        g_w.offsetY.Set(g_w.rise * kOpenRise);
    }
    SetLayered(hWnd, true);  // until it's opaque, see StepWindow
    ApplyFade(hWnd);
    // Behind the flyout, which Windows brings to the front whenever it sizes it.
    // Never take focus: the flyout closes when it loses it.
    MoveToPlace(hWnd, g_w.flyout, SWP_SHOWWINDOW);
    // The first frame takes the longest: before the animation, not during it.
    InvalidateRect(hWnd, nullptr, FALSE);
    UpdateWindow(hWnd);
    g_w.fade.Go(1, kFasterMs, kFade);
    g_w.offsetY.Go(0, kNormalMs, kEnterOrLeave);
    g_w.animating = true;
    g_w.clock.Start();

    g_w.buttonsDown = AnyMouseButtonDown();
    SetTimer(hWnd, IDT_WATCH, 30, nullptr);
}

void Watch(HWND hWnd) {
    bool down = AnyMouseButtonDown();
    bool pressed = down && !g_w.buttonsDown;
    g_w.buttonsDown = down;
    POINT pt;
    GetCursorPos(&pt);
    RECT r;
    GetWindowRect(hWnd, &r);
    bool flyoutClosed = !IsWindowVisible(g_w.flyout);
    bool dismissed = pressed && !PtInRect(&r, pt);
    if (dismissed && !g_w.closing) {
        g_dismissedAt = GetTickCount64();
    }
    // While the list slides, a second click on an app can miss it.
    if ((dismissed && !g_w.offsetY.Moving()) || flyoutClosed) {
        HideWindow(hWnd);
    } else if (FlyoutChanged()) {
        StartAnimating();  // for StepWindow to go along
    }
}

void SetScroll(HWND hWnd, float to) {
    auto& scroll = CurrentScroll();
    to = std::clamp(to, 0.0f, MaxScroll(g_w.tab));
    if (to != scroll.value) {
        if (g_w.tooltipFor >= 0) {
            HideTooltip();  // the name moves away from it
        }
        InvalidateRect(hWnd, nullptr, FALSE);
    }
    scroll.Set(to);
}

// Moves as Chromium does with the wheel: for a short while, longer for shorter
// ways, and keeping its speed when the wheel turns again before it arrives. Not
// when it turns back, though: the list would go on the old way, past its end.
void ScrollTo(float to) {
    auto& scroll = CurrentScroll();
    to = std::clamp(to, 0.0f, MaxScroll(g_w.tab));
    if (to == scroll.to) {
        return;
    }
    float left = to - scroll.value;
    float speed = scroll.Velocity();
    float ms = std::clamp(200 - (std::abs(left) - 120) * 100 / 360, 100.0f, 200.0f);
    float slope = 0;
    if (speed * left > 0) {
        ms = std::min(ms, 2.5f * left / speed);
        slope = speed * ms / left;
    }
    scroll.Go(to, ms, {0.42f, 0.42f * slope, 0.58f, 1});
    StartAnimating();
}

int TargetAt(int x, int y) {
    float fx = x / g_w.scale, fy = y / g_w.scale;
    if (ButtonBox().Contains(fx, fy)) {
        return kOnButton;
    }
    for (int tab : {0, 1}) {
        if (HasTabs() && TabBox(tab).Contains(fx, fy)) {
            return kOnTab + tab;
        }
    }
    if (fy < ListTop() || fy >= ListTop() + ViewHeight()) {
        return kOnNothing;
    }
    if (MaxScroll(g_w.tab) > 0 && fx >= kWidth - kScrollZone) {
        return kOnScrollbar;
    }
    auto card = CardBox(g_w.tab);
    if (!card.Contains(fx, fy)) {
        return kOnNothing;
    }
    // At some scales, the last pixel rounds up to a row that isn't there.
    auto rows = RowsOf(g_w.tab);
    return std::min(rows.first + (int)((fy - card.y) / kRowH), rows.end - 1);
}

void UpdateHover(int target) {
    if (target != g_w.hover) {
        g_w.hover = target;
        StartAnimating();
    }
    UpdateTooltip();
}

void OnMouseMove(HWND hWnd, int x, int y) {
    if (!g_w.mouseInside) {
        TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hWnd, 0};
        TrackMouseEvent(&tme);
        g_w.mouseInside = true;
    }
    if (g_w.sbDrag) {
        auto t = GetThumb(g_w.tab);
        float travel = std::max(1.0f, t.trackH - t.h);
        SetScroll(hWnd, g_w.dragStartScroll +
                            (y / g_w.scale - g_w.dragStartY) * MaxScroll(g_w.tab) /
                                travel);
        return;
    }
    UpdateHover(TargetAt(x, y));
}

void OnLeftDown(HWND hWnd, int x, int y) {
    g_w.buttonsDown = true;  // so Watch doesn't take it for a click elsewhere
    // Another app is coming under the mouse, as the list moves next to the flyout or
    // back from past its end.
    if (g_w.offsetY.Moving() || CurrentScroll().value > MaxScroll(g_w.tab)) {
        return;
    }
    HideTooltip();
    g_w.tooltipFor = g_w.hover;  // and not again until the mouse leaves this
    auto& scroll = CurrentScroll();
    int target = TargetAt(x, y);
    if (target != kOnScrollbar) {
        scroll.Set(scroll.value);  // what's pressed stays under the mouse
        g_w.pressed = target;
        StartAnimating();
        return;
    }
    auto t = GetThumb(g_w.tab);
    float fy = y / g_w.scale;
    if (fy >= t.y && fy <= t.y + t.h) {
        scroll.Set(scroll.value);
        g_w.sbDrag = true;
        g_w.dragStartY = fy;
        g_w.dragStartScroll = scroll.value;
        SetCapture(hWnd);
        InvalidateRect(hWnd, nullptr, FALSE);
    } else {
        float page = ViewHeight() * 0.9f;
        ScrollTo(scroll.to + (fy < t.y ? -page : page));
    }
}

void OnLeftUp(int x, int y) {
    if (g_w.sbDrag) {
        ReleaseCapture();  // ends the drag in WM_CAPTURECHANGED
        return;
    }
    int pressed = std::exchange(g_w.pressed, kOnNothing);
    int target = TargetAt(x, y);
    if (target == kOnNothing || target != pressed) {
        return;
    }
    StartAnimating();
    if (target == kOnTab || target == kOnTab + 1) {
        g_w.tab = target - kOnTab;
        return;
    }
    if (target != kOnButton) {
        auto& key = g_w.rows[target].app.key;
        SetHidden(key, !IsHidden(key));
    } else if (AnyRowHidden()) {
        ClearHidden();
    }
    RunOnXamlThread(Refilter);
}

bool StepWindow(HWND hWnd, float ms) {
    bool moved = false;
    if (!g_w.closing && FlyoutChanged()) {
        FollowFlyout();
        InvalidateRect(hWnd, nullptr, FALSE);  // it's shorter when there's less room
        moved = true;
    }
    moved |= g_w.offsetX.Step(ms);
    moved |= g_w.offsetY.Step(ms);
    if (moved) {
        MoveToPlace(hWnd, nullptr, SWP_NOZORDER);
    }
    bool faded = g_w.fade.Step(ms);
    if (faded) {
        ApplyFade(hWnd);
    }
    if (g_w.layered && !g_w.closing && g_w.fade.value == 1) {
        SetLayered(hWnd, false);  // only the fade needs it
    }
    return moved || faded;
}

void StepAnimations(HWND hWnd) {
    float ms = g_w.clock.Tick();
    bool moving = StepContents(ms);
    moving |= g_w.scroll[1 - g_w.tab].Step(ms);
    if (CurrentScroll().Step(ms)) {
        moving = true;
        if (g_w.mouseInside && !g_w.sbDrag) {
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(hWnd, &pt);
            OnMouseMove(hWnd, pt.x, pt.y);
        }
    }
    if (moving) {
        InvalidateRect(hWnd, nullptr, FALSE);
    }
    g_w.animating = StepWindow(hWnd, ms) || moving;
    if (g_w.closing && g_w.fade.value == 0) {
        HideNow(hWnd);
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            // Explorer mirrors its windows in right-to-left languages, and what's drawn
            // in this one would be too.
            SetWindowLongPtr(hWnd, GWL_EXSTYLE,
                             GetWindowLongPtr(hWnd, GWL_EXSTYLE) & ~WS_EX_LAYOUTRTL);
            g_w.tooltip = CreateWindowEx(
                WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, kTooltipClass,
                nullptr, WS_POPUP, 0, 0, 0, 0, hWnd, nullptr,
                GetModuleHandle(nullptr), nullptr);
            return 0;
        case WM_APP_SHOW:
            ShowList(hWnd);
            return 0;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE:
            OnMouseMove(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            return 0;
        case WM_MOUSELEAVE:
            g_w.mouseInside = false;
            g_w.pressed = kOnNothing;
            UpdateHover(kOnNothing);
            return 0;
        case WM_LBUTTONDOWN:
            OnLeftDown(hWnd, GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            return 0;
        case WM_LBUTTONUP:
            OnLeftUp(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
            return 0;
        case WM_CAPTURECHANGED:
            if (g_w.sbDrag) {
                g_w.sbDrag = false;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        case WM_MOUSEWHEEL: {
            // Touchpads send steps of any size, which are smooth already.
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            float to = CurrentScroll().to - (float)delta / WHEEL_DELTA * 2 * kRowH;
            if (delta % WHEEL_DELTA != 0) {
                SetScroll(hWnd, to);
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ScreenToClient(hWnd, &pt);
                OnMouseMove(hWnd, pt.x, pt.y);
            } else {
                ScrollTo(to);
            }
            return 0;
        }
        case WM_TIMER:
            if (wParam == IDT_WATCH) {
                Watch(hWnd);
            }
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            Paint(hWnd, hdc);
            EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_CLOSE:
            if (g_unloading) {
                DestroyWindow(hWnd);
            } else {
                HideWindow(hWnd);
            }
            return 0;
        case WM_DESTROY:
            if (g_w.historyKey) {
                RegCloseKey(g_w.historyKey);
            }
            if (g_w.historyEvent) {
                CloseHandle(g_w.historyEvent);
            }
            g_w = {};
            g_style = {};
            g_draw = {};
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

// Until the screen's next refresh. The compositor's clock follows the screen better
// than DwmFlush, but returns at once while it's off.
void WaitForFrame() {
    using DCompositionWaitForCompositorClock_t =
        DWORD(WINAPI*)(UINT count, HANDLE const* handles, DWORD timeoutInMs);
    static auto wait = (DCompositionWaitForCompositorClock_t)GetProcAddress(
        LoadLibraryEx(L"dcomp.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32),
        "DCompositionWaitForCompositorClock");
    if ((!wait || wait(0, nullptr, 100) != WAIT_OBJECT_0) && FAILED(DwmFlush())) {
        Sleep(10);
    }
}

void RunMessageLoop(HWND hWnd) {
    while (true) {
        MSG msg;
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                return;
            }
            DispatchMessage(&msg);
        }
        if (g_w.animating) {
            // A frame for each refresh of the screen: timers are too coarse.
            StepAnimations(hWnd);
            UpdateWindow(hWnd);
            WaitForFrame();
        } else {
            WaitMessage();
        }
    }
}

DWORD WINAPI WindowThread(void*) {
    ComApartment com;

    Gdiplus::GdiplusStartupInput gdiplusInput;
    ULONG_PTR gdiplusToken = 0;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusInput, nullptr);

    WNDCLASS wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = L"Windhawk_" WH_MOD_ID;
    RegisterClass(&wc);
    WNDCLASS tooltip{};
    tooltip.lpfnWndProc = TooltipProc;
    tooltip.hInstance = wc.hInstance;
    tooltip.lpszClassName = kTooltipClass;
    RegisterClass(&tooltip);

    HWND hWnd = CreateWindowEx(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                               wc.lpszClassName, kName, WS_POPUP, 0,
                               0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
    if (hWnd) {
        g_hWnd = hWnd;
        // The mod may have started unloading before the window existed, when
        // nothing could close it yet.
        if (!g_unloading) {
            StartRenderer();
            PostMessage(hWnd, WM_APP_SHOW, 0, 0);
            RunMessageLoop(hWnd);
        }
        if (IsWindow(hWnd)) {
            DestroyWindow(hWnd);
        }
        g_hWnd = nullptr;
    }

    UnregisterClass(wc.lpszClassName, wc.hInstance);
    UnregisterClass(kTooltipClass, wc.hInstance);
    Gdiplus::GdiplusShutdown(gdiplusToken);
    return 0;
}

void OpenWindow() {
    if (HWND hWnd = g_hWnd) {
        PostMessage(hWnd, WM_APP_SHOW, 0, 0);
    } else if (!g_windowThread) {
        g_windowThread =
            CreateThread(nullptr, 0, WindowThread, nullptr, 0, &g_windowThreadId);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Flyout hooks

std::vector<UINT_PTR> g_refilterTimers;  // XAML thread only

wf::IInspectable g_rightTappedHandler{nullptr};

// Right-click on the flyout's empty area opens the window.
void AttachFlyout(UIElement const& overflow) {
    g_xamlThreadId = GetCurrentThreadId();
    if (g_flyoutRoot.get() != overflow) {
        if (auto old = g_flyoutRoot.get()) {
            old.RemoveHandler(UIElement::RightTappedEvent(), g_rightTappedHandler);
        }
        g_rightTappedHandler = winrt::box_value(Input::RightTappedEventHandler(
            [](auto const&, Input::RightTappedRoutedEventArgs const& e) {
                auto source = e.OriginalSource().try_as<DependencyObject>();
                if (!g_unloading && source && !HasOwnRightClick(source) &&
                    IsKeyHeld()) {
                    e.Handled(true);
                    OpenWindow();
                }
            }));
        overflow.AddHandler(UIElement::RightTappedEvent(), g_rightTappedHandler,
                            true);
        g_flyoutRoot = winrt::make_weak(overflow);
    }
    EnsureFilter(overflow);
}

void KillRefilterTimers() {
    for (UINT_PTR id : g_refilterTimers) {
        KillTimer(nullptr, id);
    }
    g_refilterTimers.clear();
}

// A click on the arrow to repeat if the flyout closes in spite of it. XAML thread only.
[[clang::no_destroy]] winrt::com_ptr<IUnknown> g_arrow, g_arrowClick;
UINT_PTR g_reopenTimer;

void KillReopenTimer() {
    if (g_reopenTimer) {
        KillTimer(nullptr, g_reopenTimer);
    }
    g_reopenTimer = 0;
    g_arrow = nullptr;
    g_arrowClick = nullptr;
}

void DetachFlyout() {
    KillRefilterTimers();
    KillReopenTimer();
    DetachFilter();
    if (auto root = g_flyoutRoot.get()) {
        root.RemoveHandler(UIElement::RightTappedEvent(), g_rightTappedHandler);
    }
    g_flyoutRoot = nullptr;
    g_rightTappedHandler = nullptr;
    g_configurationMember = nullptr;
    g_overflowIconsMember = nullptr;
}

std::atomic<bool> g_inShow;

void CALLBACK RefilterTimerProc(HWND, UINT, UINT_PTR id, DWORD) {
    KillTimer(nullptr, id);
    std::erase(g_refilterTimers, id);
    Refilter();
    // At the last check every icon has its labels.
    if (g_refilterTimers.empty() && g_adoptGuesses && g_filter && !g_unloading) {
        AdoptGuessedIcons();
        Refilter();
    }
}

void RefilterIn(UINT ms) {
    if (UINT_PTR id = SetTimer(nullptr, 0, ms, RefilterTimerProc)) {
        g_refilterTimers.push_back(id);
    }
}

// While Show positions the flyout, it measures the overflow control: filter
// right before that, so the flyout opens at the right size.
using NotificationAreaOverflow_Measure_t =
    void(WINAPI*)(void* pThis, wf::Size const* availableSize);
NotificationAreaOverflow_Measure_t NotificationAreaOverflow_Measure_Original;
void WINAPI NotificationAreaOverflow_Measure_Hook(void* pThis,
                                                  wf::Size const* availableSize) {
    if (g_inShow && !g_unloading) {
        try {
            if (auto overflow = reinterpret_cast<wf::IInspectable const*>(pThis)
                                    ->try_as<UIElement>()) {
                AttachFlyout(overflow);
                if (g_filter) {
                    g_filter->opening = true;
                }
                Refilter();
            }
        } catch (...) {
            Wh_Log(L"Attaching to the flyout failed");
        }
    }
    NotificationAreaOverflow_Measure_Original(pThis, availableSize);
}

// Set while a right-click on the arrow opens the flyout. XAML thread only.
bool g_openListOnShow;

using OverflowXamlIslandManager_Show_t = void(WINAPI*)(void* pThis,
                                                       POINT pt,
                                                       int inputDeviceKind);
OverflowXamlIslandManager_Show_t OverflowXamlIslandManager_Show_Original;
void WINAPI OverflowXamlIslandManager_Show_Hook(void* pThis,
                                                POINT pt,
                                                int inputDeviceKind) {
    // Known before the timers below, so unloading can always reach them.
    g_xamlThreadId = GetCurrentThreadId();
    g_inShow = true;
    OverflowXamlIslandManager_Show_Original(pThis, pt, inputDeviceKind);
    g_inShow = false;
    // The first time, Windows only starts loading the flyout here and calls
    // this again once it can be shown.
    if (g_openListOnShow && !g_unloading && FindFlyoutWindow()) {
        g_openListOnShow = false;
        OpenWindow();
    }
    if (!g_unloading) {
        // New icons get their labels only once laid out: check again then.
        RefilterIn(60);
        RefilterIn(400);
    }
}

// Whether the list is open, or was until the press of the current click.
bool WasListOpen() {
    HWND hWnd = g_hWnd;
    return (hWnd && IsWindowVisible(hWnd)) || GetTickCount64() - g_dismissedAt < 500;
}

void* g_iconClickedEventArgsVftable;
using IconClickedEventArgs_get_IsSecondaryAction_t = HRESULT(WINAPI*)(void* pThis,
                                                                     bool* value);
IconClickedEventArgs_get_IsSecondaryAction_t
    IconClickedEventArgs_get_IsSecondaryAction;
using IconClickedEventArgs_put_IsSecondaryAction_t = HRESULT(WINAPI*)(void* pThis,
                                                                     bool value);
IconClickedEventArgs_put_IsSecondaryAction_t
    IconClickedEventArgs_put_IsSecondaryAction;

using ChevronDataModel_OnIconClicked_t = HRESULT(WINAPI*)(void* pThis, void* args);
ChevronDataModel_OnIconClicked_t ChevronDataModel_OnIconClicked_Original;

HRESULT PassOnAsLeftClick(void* pThis, void* args) {
    IconClickedEventArgs_put_IsSecondaryAction(args, false);
    HRESULT hr = ChevronDataModel_OnIconClicked_Original(pThis, args);
    IconClickedEventArgs_put_IsSecondaryAction(args, true);
    return hr;
}

void CALLBACK ReopenTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    auto arrow = std::move(g_arrow), click = std::move(g_arrowClick);
    KillReopenTimer();
    if (!FindFlyoutWindow()) {
        g_openListOnShow = true;
        PassOnAsLeftClick(arrow.get(), click.get());
    }
}

// Any click on the arrow. Windows ignores the right button: pass it on as the
// left one, which opens the flyout, and open the list along with it. With both
// already open, it closes them, as the left button does.
HRESULT WINAPI ChevronDataModel_OnIconClicked_Hook(void* pThis, void* args) {
    g_openListOnShow = false;
    KillReopenTimer();
    bool secondary = false;
    // The getter and setter are only safe on the implementation they're from.
    if (g_unloading || !args || !g_iconClickedEventArgsVftable ||
        *(void**)args != g_iconClickedEventArgsVftable ||
        !IconClickedEventArgs_get_IsSecondaryAction ||
        !IconClickedEventArgs_put_IsSecondaryAction ||
        FAILED(IconClickedEventArgs_get_IsSecondaryAction(args, &secondary)) ||
        !secondary || !IsKeyHeld()) {
        return ChevronDataModel_OnIconClicked_Original(pThis, args);
    }

    HWND flyout = FindFlyoutWindow();
    bool flyoutOpen = flyout != nullptr;
    bool listOpen = WasListOpen();
    g_dismissedAt = 0;  // the next click is another one
    Wh_Log(L"Right-click on the arrow: flyout=%d list=%d", flyoutOpen, listOpen);
    if (flyoutOpen && !listOpen) {
        // This click took the focus from the flyout, which would soon close. If the
        // button was held for long, it's closing already: open it again then.
        SetForegroundWindow(flyout);
        OpenWindow();
        g_arrow.copy_from((IUnknown*)pThis);
        g_arrowClick.copy_from((IUnknown*)args);
        g_reopenTimer = SetTimer(nullptr, g_reopenTimer, 250, ReopenTimerProc);
        return S_OK;
    }
    if (!flyoutOpen && listOpen) {
        return S_OK;  // the press of this click has just closed both
    }
    g_openListOnShow = !flyoutOpen;
    return PassOnAsLeftClick(pThis, args);
}

////////////////////////////////////////////////////////////////////////////////
// Module loading

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE module) {
    HRSRC res = FindResource(module, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    HGLOBAL global = res ? LoadResource(module, res) : nullptr;
    void* data = global ? LockResource(global) : nullptr;
    void* info = nullptr;
    UINT len = 0;
    if (!data || !VerQueryValue(data, L"\\", &info, &len) || !len) {
        return nullptr;
    }
    return (VS_FIXEDFILEINFO*)info;
}

HMODULE GetSystemTrayModule() {
    if (HMODULE module = GetModuleHandle(L"SystemTray.dll")) {
        return module;
    }
    // Before Taskbar.View.dll 2604, the tray lived there.
    if (HMODULE module = GetModuleHandle(L"Taskbar.View.dll")) {
        auto info = GetModuleVersionInfo(module);
        WORD major = info ? HIWORD(info->dwFileVersionMS) : 0;
        if (major && major < 2604) {
            return module;
        }
    }
    return GetModuleHandle(L"ExplorerExtensions.dll");
}

std::atomic<bool> g_systemTrayHooked;

bool HookSystemTray(HMODULE module) {
    // SystemTray.dll, Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(public: void __cdecl winrt::SystemTray::OverflowXamlIslandManager::Show(struct tagPOINT,enum winrt::WindowsUdk::UI::Shell::InputDeviceKind))"},
            &OverflowXamlIslandManager_Show_Original,
            OverflowXamlIslandManager_Show_Hook,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IUIElement<struct winrt::SystemTray::NotificationAreaOverflow>::Measure(struct winrt::Windows::Foundation::Size const &)const )"},
            &NotificationAreaOverflow_Measure_Original,
            NotificationAreaOverflow_Measure_Hook,
        },
        // Optional: without them, only the flyout's empty area opens the list.
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::ChevronSystemTrayIconDataModel2,struct winrt::SystemTray::IIconDataModel>::OnIconClicked(void *))",
             LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::ChevronSystemTrayIconDataModel,struct winrt::SystemTray::IIconDataModel>::OnIconClicked(void *))"},
            &ChevronDataModel_OnIconClicked_Original,
            ChevronDataModel_OnIconClicked_Hook,
            true,
        },
        {
            {LR"(const winrt::impl::produce<struct winrt::SystemTray::implementation::IconClickedEventArgs,struct winrt::SystemTray::IIconClickedEventArgs>::`vftable')"},
            &g_iconClickedEventArgsVftable,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::IconClickedEventArgs,struct winrt::SystemTray::IIconClickedEventArgs>::get_IsSecondaryAction(bool *))"},
            &IconClickedEventArgs_get_IsSecondaryAction,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::IconClickedEventArgs,struct winrt::SystemTray::IIconClickedEventArgs>::put_IsSecondaryAction(bool))"},
            &IconClickedEventArgs_put_IsSecondaryAction,
            nullptr,
            true,
        },
        // Optional: without them, icons are matched by their tooltip only.
        {
            {LR"(struct guid::guid const winrt::impl::guid_v<struct winrt::SystemTray::IIconConfiguration>)"},
            &g_iconConfigurationIid,
            nullptr,
            true,
        },
        {
            {LR"(const winrt::impl::produce<struct winrt::SystemTray::implementation::IconConfiguration,struct winrt::SystemTray::IIconConfiguration>::`vftable')"},
            &g_iconConfigurationVftable,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::IconConfiguration,struct winrt::SystemTray::IIconConfiguration>::get_DataModel(void * *))"},
            &g_iconConfiguration_get_DataModel,
            nullptr,
            true,
        },
        {
            {LR"(struct guid::guid const winrt::impl::guid_v<struct winrt::SystemTray::INotificationAreaIconsDataModel>)"},
            &g_iconsDataModelIid,
            nullptr,
            true,
        },
        {
            {LR"(const winrt::impl::produce<struct winrt::SystemTray::implementation::NotificationAreaIconsDataModel,struct winrt::SystemTray::INotificationAreaIconsDataModel>::`vftable')"},
            &g_iconsDataModelVftable,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::NotificationAreaIconsDataModel,struct winrt::SystemTray::INotificationAreaIconsDataModel>::get_UDKObject(void * *))"},
            &g_iconsDataModel_get_UDKObject,
            nullptr,
            true,
        },
    };
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"Couldn't hook the system tray");
        return false;
    }
    if (!ChevronDataModel_OnIconClicked_Original || !g_iconClickedEventArgsVftable ||
        !IconClickedEventArgs_get_IsSecondaryAction ||
        !IconClickedEventArgs_put_IsSecondaryAction) {
        Wh_Log(L"Right-clicking the arrow won't work: its symbols weren't found");
    }
    return true;
}

// Without these, icons are matched by the name of their app. All optional, so
// Windhawk remembers which ones a Windows version lacks instead of looking them
// up again at every start.
void HookTaskbar() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    // taskbar.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(public: struct NotificationAreaIconIdentity __cdecl winrt::WindowsUdk::UI::Shell::implementation::NotificationAreaIcon2::Identity(void)const )"},
            &NotificationAreaIcon2_Identity,
            nullptr,
            true,
        },
        {
            {LR"(public: __cdecl NotificationAreaIconIdentity::~NotificationAreaIconIdentity(void))"},
            &NotificationAreaIconIdentity_Destroy,
            nullptr,
            true,
        },
        {
            {LR"(public: struct winrt::hstring __cdecl winrt::WindowsUdk::UI::Shell::implementation::NotificationAreaIcon2::AppFriendlyName(void))"},
            &NotificationAreaIcon2_AppFriendlyName_Original,
            NotificationAreaIcon2_AppFriendlyName_Hook,
            true,
        },
    };
    if (!module || !WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks)) ||
        !NotificationAreaIcon2_Identity || !NotificationAreaIconIdentity_Destroy) {
        Wh_Log(L"Can't read icon paths: matching icons by name");
        NotificationAreaIcon2_Identity = nullptr;
        NotificationAreaIconIdentity_Destroy = nullptr;
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(name, file, flags);
    if (module && !g_systemTrayHooked && GetSystemTrayModule() == module &&
        !g_systemTrayHooked.exchange(true) && HookSystemTray(module)) {
        Wh_ApplyHookOperations();
    }
    return module;
}

////////////////////////////////////////////////////////////////////////////////
// Lifecycle

// Reads the tray history off Explorer's startup path: icons are matched to
// apps only once the flyout opens, and the scan reads many files.
HANDLE g_scanThread;

DWORD WINAPI ScanThread(void*) {
    {
        ComApartment com;
        UpdateApps(ScanTrayApps(false));
    }
    // Hidden icons in a flyout that opened before the scan finished.
    if (!g_unloading) {
        RunOnXamlThread(Refilter);
    }
    return 0;
}

// Folder windows can have an explorer.exe of their own, without the taskbar.
bool IsFolderProcess() {
    return StrStrI(GetCommandLine(), L" /factory,") != nullptr;
}

BOOL Wh_ModInit() {
    if (IsFolderProcess()) {
        return FALSE;
    }

    LoadSettings();
    LoadHidden();

    if (HMODULE module = GetSystemTrayModule()) {
        g_systemTrayHooked = true;
        if (!HookSystemTray(module)) {
            return FALSE;
        }
    } else {
        // The tray isn't loaded yet: hook it once it is.
        auto loadLibraryExW = (LoadLibraryExW_t)GetProcAddress(
            GetModuleHandle(L"kernelbase.dll"), "LoadLibraryExW");
        if (!loadLibraryExW ||
            !WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook,
                                            &LoadLibraryExW_Original)) {
            return FALSE;
        }
    }

    HookTaskbar();

    // Last: after a failed Wh_ModInit, Wh_ModBeforeUninit isn't called, so
    // the thread wouldn't be joined.
    g_scanThread = CreateThread(nullptr, 0, ScanThread, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModAfterInit() {
    // The tray may have loaded during Wh_ModInit, before the hook that waits
    // for it was in place.
    if (g_systemTrayHooked) {
        return;
    }
    HMODULE module = GetSystemTrayModule();
    if (module && !g_systemTrayHooked.exchange(true) && HookSystemTray(module)) {
        Wh_ApplyHookOperations();
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModBeforeUninit() {
    g_unloading = true;

    if (g_scanThread) {
        WaitForSingleObject(g_scanThread, INFINITE);
        CloseHandle(g_scanThread);
        g_scanThread = nullptr;
    }

    // Give the flyout its own list back: hidden icons show again at once.
    if (!RunOnXamlThread(DetachFlyout) && g_filter) {
        Wh_Log(L"Couldn't restore the flyout");
    }

    // Stop the window thread, whatever point it has reached: closing the
    // window ends its loop, WM_QUIT does if the window isn't set yet, and a
    // thread still creating it sees g_unloading. Its code must be gone before
    // the mod is.
    if (g_windowThread) {
        if (HWND hWnd = g_hWnd) {
            PostMessage(hWnd, WM_CLOSE, 0, 0);
        }
        PostThreadMessage(g_windowThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_windowThread, INFINITE);
        CloseHandle(g_windowThread);
        g_windowThread = nullptr;
    }
}
