// ==WindhawkMod==
// @id              explorer-navigation-pane-filter
// @name            File Explorer Navigation Pane Customizer
// @name:ru-RU      Настройка панели навигации Проводника
// @description     Customize the Windows 11 File Explorer navigation pane: layout, row appearance, scrolling and clicks. Hide or reorder entries such as Home, Gallery and OneDrive.
// @description:ru-RU Настраивайте порядок, оформление, прокрутку и действия в панели навигации Проводника Windows 11. Управляйте видимостью пунктов, включая «Главную» (Home), «Галерею» (Gallery) и OneDrive.
// @version         1.34
// @compilerOptions -lole32 -lshell32 -lcomctl32 -lgdi32 -lmsimg32 -ldwmapi
// @author          Kirill Shchetinnikov
// @github          https://github.com/KirillShchetinnikov
// @include         %SystemRoot%\explorer.exe
// @architecture    x86-64
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# File Explorer Navigation Pane Customizer

Customize the left-hand navigation pane in Windows 11 File Explorer.
Choose which entries and dividers you see, organize entries within their groups,
style the rows, and set how the pane scrolls and responds to clicks. Enable each
option independently in **Settings**.

![File Explorer navigation pane before and after customization](https://raw.githubusercontent.com/KirillShchetinnikov/windhawk-mods/fb667c43779a3fe097deac952a5884a6302f097d/navigation-pane-readme-example.png)

The customized pane hides Home, Gallery, the upper divider, pin icons and the
scrollbar. The pinned folders stay visible and the mouse wheel still scrolls
the pane.

## Layout

* Choose Home, Gallery, OneDrive, This PC, Network, Linux, Libraries or
  Recycle Bin individually. The presets use shell identities across display languages.
  For work or school accounts, **Hide OneDrive** can also match unpinned
  entries named `OneDrive - <organization>`.
* Use **Also hide entries named** for pinned folders and other entries you
  want to match by their displayed name. Separate names with semicolons.
* In **Order by list**, enter the names in the order you want, separated by
  semicolons. The listed entries exchange positions within the same group.
  For example, if Home is above Gallery, enter `Gallery; Home` to swap them.
  Entries omitted from the list keep their positions.
* In **Exact entry positions**, enter `This PC = 1; Network = 4` to move
  entries to specific positions in their own group. Numbering starts at 1.
  A number beyond the last entry means the last position. Other entries
  shift to make room. When rules share a position, the first matching rule
  takes it. **Order by list** applies to entries without an assigned position.
* Use **Hide first divider from the top** and **Hide second divider from the
  top** to control the first two lines. To target additional lines, list the
  entries immediately below them in **Hide dividers before specified entries**.
  Scrolling and hiding a line do not change divider numbering.
* Layout rules cover top-level entries and the entries directly under Desktop
  when **Show all folders** groups them there. Hiding a section also hides its
  branch from the pane.

Turning off a hide option or disabling the mod refreshes the navigation tree
when the Explorer refresh symbol is available. If Windows does not provide
the symbol, reopen the Explorer window. Clear both ordering settings to
restore the normal order.

## Appearance

* Use **Font size (points)** to change the navigation pane text size. Set it
  to 0 to use Explorer's default.
* Enable **Use custom row effects**, then choose alternating row shading,
  hover, and selection independently. **Hide pin icons on the right** also
  works with the native row appearance.

## Scrolling and interaction

* Enable **Hide item name tooltips** to suppress hover popups in the navigation pane.
* Enable **Hide vertical scroll bar** to hide the bar in the navigation pane.
  You can still scroll with the mouse wheel or navigate with the keyboard.
* **Start new tabs at the top of the navigation pane** also applies to new
  windows. Switching tabs preserves their scroll positions.
* **Remember manual scroll position** keeps the viewport steady during
  background updates and lets Explorer reveal the folder you navigate to.
* **Reuse folder icons between tabs** reduces placeholder icon flicker.
* **Suppress provisional arrows on pinned folders** briefly skips drawing
  arrows while Explorer checks for subfolders.
* **Open a new tab with middle-click anywhere on a row** extends Explorer's
  middle-click behavior to the blank area of a navigation row.

## How this mod differs

* **Layout within Explorer's groups.** Reorder entries by list or assign exact
  positions. Exact positions take priority when both rules are set. Combine
  ordering with visibility rules and keep only the dividers the layout needs.
  Visibility and ordering also cover entries directly under Desktop when
  **Show all folders** is on.
* **Visibility and live updates.** The eight presets identify shell entries
  independently of the display language. Custom names support exact, prefix,
  and substring matching. The mod applies visibility and order when Explorer
  changes the tree and restores
  entries in open windows when their hide rules are removed. Hide Home, Gallery
  & OneDrive in Explorer focuses on hiding entries by label and uses a periodic
  scan. [Hide Home, Gallery & OneDrive in Explorer](https://windhawk.net/mods/hide-home-gallery-explorer)
* **Individual dividers.** The first and second dividers have separate switches.
  Other dividers can be targeted by the entry immediately below them. Hiding
  a divider also removes the space it reserved. Explorer TreeLine Killer
  provides a shared line-visibility control and separate upper and lower gap
  settings. [Explorer TreeLine Killer](https://windhawk.net/mods/explorer-treeline-killer)
* **Row appearance.** Alternating shading, hover highlighting, and selection
  highlighting can be enabled independently. Font size and pin visibility are
  also independent of the row effects. Explorer TreeItem Tweaker offers
  detailed settings for fonts, colors, borders, row geometry, and icons.
  [Explorer TreeItem Tweaker](https://windhawk.net/mods/explorer-treeitem-tweaker)
* **Space used by pins.** Hiding pins releases their slot in the row. The
  spacing mod offers configurable pin opacity, pane padding, a thin pane-edge
  divider, separator length, and vertical positioning for expand arrows.
  [File Explorer navigation pane spacing fixes](https://windhawk.net/mods/explorer-navigation-pane-spacing-fixes)
* **Scrolling and tooltips.** Hide the vertical scroll bar while keeping wheel
  and keyboard navigation. Control the full-name popup for clipped labels
  separately. New tabs and windows can start at the top of the pane, and
  existing tabs keep their scroll positions.
* **Full-row middle-click.** Middle-click the space beside a folder name to
  use Explorer's native action for opening that folder in a new tab.
* **New tab and window behavior.** The mod reuses known folder icons while
  Explorer loads them, suppresses temporary expand arrows on pinned shortcuts
  while Explorer checks for children, and prevents a filtered selection from
  redirecting the tab to a different folder.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- visibility:
    - home: false
      $name: Hide Home
      $name:ru-RU: Скрыть «Главная»
    - gallery: false
      $name: Hide Gallery
      $name:ru-RU: Скрыть «Галерея»
    - oneDrive: false
      $name: Hide OneDrive
      $name:ru-RU: Скрыть OneDrive
    - thisPC: false
      $name: Hide This PC
      $name:ru-RU: Скрыть «Этот компьютер»
    - network: false
      $name: Hide Network
      $name:ru-RU: Скрыть «Сеть»
    - linux: false
      $name: Hide Linux
      $name:ru-RU: Скрыть Linux
    - libraries: false
      $name: Hide Libraries
      $name:ru-RU: Скрыть «Библиотеки»
    - recycleBin: false
      $name: Hide Recycle Bin
      $name:ru-RU: Скрыть «Корзина»
    - additionalNames: ""
      $name: Also hide entries named
      $name:ru-RU: Также скрывать пункты с названиями
      $description: Enter names as shown in the pane, separated by semicolons.
      $description:ru-RU: Введите названия из панели через точку с запятой, например Загрузки; Документы.
    - additionalMatch: exact
      $name: How to match names
      $name:ru-RU: Как сопоставлять названия
      $description: Applies only to the additional names above.
      $description:ru-RU: Применяется только к названиям из поля выше.
      $options:
        - exact: Exact
        - prefix: Starts with
        - contains: Contains
      $options:ru-RU:
        - exact: Точное совпадение
        - prefix: Начинается с
        - contains: Содержит
  $name: Entry visibility
  $name:ru-RU: Видимость пунктов
- ordering:
    - entryOrder: ""
      $name: Order by list
      $name:ru-RU: Порядок по списку
      $description: Enter names in the desired order, for example Gallery; Home. Listed entries exchange positions within their group.
      $description:ru-RU: Введите названия в нужном порядке, например Галерея; Главная. Указанные пункты меняются местами внутри своей группы.
    - entryPositions: ""
      $name: Exact entry positions
      $name:ru-RU: Точные позиции пунктов
      $description: For example, Network = 2 moves Network to the second position in its group. Separate rules with semicolons. Exact positions take priority over the list order.
      $description:ru-RU: Например, Сеть = 2 ставит «Сеть» на второе место в её группе. Разделяйте правила точкой с запятой. Точные позиции имеют приоритет над порядком по списку.
  $name: Entry order
  $name:ru-RU: Порядок пунктов
- dividers:
    - hideFirstDivider: false
      $name: Hide first divider from the top
      $name:ru-RU: Скрыть первый разделитель сверху
      $description: Counting starts at the top of the pane regardless of the scroll position.
      $description:ru-RU: Отсчёт идёт от начала панели при любом положении прокрутки.
    - hideSecondDivider: false
      $name: Hide second divider from the top
      $name:ru-RU: Скрыть второй разделитель сверху
      $description: The second divider keeps its number when the first is hidden.
      $description:ru-RU: Второй разделитель сохраняет свой номер, даже если первый скрыт.
    - hideDividersBefore: ""
      $name: Hide dividers before specified entries
      $name:ru-RU: Скрыть разделители перед указанными пунктами
      $description: Enter the names directly below the dividers, separated by semicolons.
      $description:ru-RU: Перечислите через точку с запятой названия пунктов, расположенных сразу под нужными разделителями.
  $name: Dividers
  $name:ru-RU: Разделители
- appearance:
    - fontSize: 0
      $name: Font size (points)
      $name:ru-RU: Размер шрифта (пт)
      $description: Use 0 for the Explorer default or enter a size from 1 to 72 points.
      $description:ru-RU: 0 — размер Проводника. Можно задать от 1 до 72 пунктов.
    - styleRows: false
      $name: Use custom row effects
      $name:ru-RU: Использовать эффекты строк
    - stripes: true
      $name: Alternate row shading
      $name:ru-RU: Чередовать фон строк
      $description: Requires Use custom row effects.
      $description:ru-RU: Работает, когда включены эффекты строк.
    - hover: true
      $name: Highlight the hovered row
      $name:ru-RU: Подсвечивать строку при наведении
      $description: Requires Use custom row effects.
      $description:ru-RU: Работает, когда включены эффекты строк.
    - selection: true
      $name: Highlight the selected row
      $name:ru-RU: Выделять выбранную строку акцентным цветом
      $description: Requires Use custom row effects.
      $description:ru-RU: Работает, когда включены эффекты строк.
    - hidePins: false
      $name: Hide pin icons on the right
      $name:ru-RU: Скрывать значки закрепления справа
  $name: Appearance
  $name:ru-RU: Оформление
- interaction:
    - startAtTop: false
      $name: Start new tabs at the top of the navigation pane
      $name:ru-RU: Прокручивать панель вверх при открытии вкладки
      $description: Applies to new tabs and windows. You can scroll normally after opening them.
      $description:ru-RU: В новых вкладках и окнах список начинается с первого пункта. Затем его можно прокручивать как обычно.
    - rememberScroll: false
      $name: Remember manual scroll position
      $name:ru-RU: Запоминать положение при ручной прокрутке
      $description: Keeps the pane steady during background updates and lets Explorer reveal the folder you open.
      $description:ru-RU: Сохраняет положение панели при фоновых обновлениях и позволяет Проводнику показать открытую папку.
    - reuseIcons: false
      $name: Reuse folder icons between tabs
      $name:ru-RU: Использовать значки папок из других вкладок
      $description: Reduces placeholder icon flicker when opening tabs.
      $description:ru-RU: Уменьшает мигание временных значков при открытии вкладок.
    - suppressProvisionalArrows: false
      $name: Suppress provisional arrows on pinned folders
      $name:ru-RU: Скрывать временные стрелки у закреплённых папок
      $description: Briefly skips drawing arrows while Explorer checks for subfolders.
      $description:ru-RU: Ненадолго скрывает стрелки, пока Проводник проверяет наличие подпапок.
    - fullRowMiddleClick: false
      $name: Open a new tab with middle-click anywhere on a row
      $name:ru-RU: Открывать вкладку средним кликом по всей строке
      $description: Also accepts clicks in the blank area of a folder row.
      $description:ru-RU: Средний клик по свободному месту в строке папки тоже открывает вкладку.
    - hideScrollBar: false
      $name: Hide vertical scroll bar
      $name:ru-RU: Скрыть вертикальную полосу прокрутки
      $description: You can still use the mouse wheel and keyboard in the navigation pane.
      $description:ru-RU: В панели навигации по-прежнему можно пользоваться колёсиком мыши и клавиатурой.
    - hideItemTooltips: false
      $name: Hide item name tooltips
      $name:ru-RU: Скрыть подсказки с полными названиями пунктов
      $description: Hides the popup that shows a clipped name in full when you hover over it.
      $description:ru-RU: При наведении на обрезанное название подсказка с полным текстом не появится.
  $name: Navigation pane behavior
  $name:ru-RU: Поведение панели навигации
*/
// ==/WindhawkModSettings==

#include <commctrl.h>
#include <dwmapi.h>
#include <shlobj.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <cstdint>
#include <iterator>
#include <limits>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

using Text = std::wstring_view;

enum class Match { Exact, Prefix, Contains };

struct Rule {
    std::wstring name;
    Match mode;

    bool operator==(const Rule&) const = default;
};

using Rules = std::vector<Rule>;
using Pidl = std::unique_ptr<ITEMIDLIST_ABSOLUTE, decltype(&CoTaskMemFree)>;

struct PresetIdentity {
    unsigned preset;
    Pidl pidl;
};

struct EntryPositionRule {
    std::wstring name;
    size_t position;

    bool operator==(const EntryPositionRule&) const = default;
};

struct RowEffects {
    bool stripes = false;
    bool hover = false;
    bool selection = false;
    bool Any() const { return stripes || hover || selection; }
    bool operator==(const RowEffects&) const = default;
};

struct PaneInteraction {
    bool startAtTop = false;
    bool rememberScroll = false;
    bool reuseIcons = false;
    bool suppressProvisionalArrows = false;
    bool fullRowMiddleClick = false;

    bool Any() const {
        return startAtTop || rememberScroll || reuseIcons ||
               suppressProvisionalArrows || fullRowMiddleClick;
    }
    bool operator==(const PaneInteraction&) const = default;
};

struct Settings {
    Rules hidden;
    unsigned presetMask = 0;
    std::vector<PresetIdentity> presetIdentities;
    std::vector<std::wstring> order;
    std::vector<EntryPositionRule> positions;
    std::vector<std::wstring> dividers;
    bool hideItemTooltips = false;
    bool hideFirstDivider = false;
    bool hideSecondDivider = false;
    PaneInteraction interaction;
    int fontSize = 0;
    RowEffects rows;
    bool hidePins = false;
    bool hideScrollBar = false;

    bool HasCustomization() const {
        return interaction.Any() || fontSize || rows.Any() || hidePins ||
               hideScrollBar || hideItemTooltips || HasEntryRules() || HasDividerRules();
    }

    bool HasEntryRules() const {
        return HasHideRules() || HasOrderRules();
    }

    bool HasHideRules() const {
        return presetMask || !hidden.empty();
    }

    bool HasOrderRules() const {
        return !positions.empty() || order.size() >= 2;
    }

    bool HasDividerRules() const {
        return hideFirstDivider || hideSecondDivider || !dividers.empty();
    }
};

constexpr wchar_t kRequestName[] =
    L"Windhawk.ExplorerNavigationPaneFilter.Apply";
constexpr wchar_t kPendingProperty[] =
    L"Windhawk.ExplorerNavigationPaneFilter.Pending";
constexpr wchar_t kPendingRefreshProperty[] =
    L"Windhawk.ExplorerNavigationPaneFilter.PendingRefresh";

constexpr WPARAM kRefreshBeforeUpdate = 1;

std::mutex g_settingsMutex;
std::shared_ptr<const Settings> g_settings;
UINT g_applyMessage;
decltype(&SendMessageW) g_sendMessage;
decltype(&DispatchMessageW) g_dispatchMessage;

using NamespaceCustomDraw = LRESULT(WINAPI*)(void*, NMCUSTOMDRAW*);
using NamespaceDrawDivider = void(WINAPI*)(void*, HDC, HTREEITEM);
NamespaceCustomDraw g_namespaceCustomDraw;
NamespaceDrawDivider g_namespaceDrawDivider;
thread_local HWND g_customDrawTree;
HMODULE g_explorerFrame;
bool g_triedNamespaceHooks;
bool g_repaintOnUnload;

bool EqualText(Text first, Text second) {
    return first.size() == second.size() &&
           CompareStringOrdinal(first.data(), static_cast<int>(first.size()),
                                second.data(), static_cast<int>(second.size()),
                                TRUE) == CSTR_EQUAL;
}

bool Matches(Text label, const Rule& rule) {
    const Text name = rule.name;
    if (rule.mode == Match::Exact) {
        return EqualText(label, name);
    }
    if (label.size() < name.size()) {
        return false;
    }
    if (rule.mode == Match::Contains) {
        for (size_t offset = 0; offset <= label.size() - name.size();
             ++offset) {
            if (EqualText(label.substr(offset, name.size()), name)) {
                return true;
            }
        }
        return false;
    }
    return EqualText(label.substr(0, name.size()), name);
}

constexpr struct {
    PCWSTR key;
    PCWSTR location;
    PCWSTR alternate = nullptr;
} kPresets[] = {
    {L"visibility.home", L"shell:::{F874310E-B6B7-47DC-BC84-B9E6B38F5903}",
                         L"shell:::{679F85CB-0220-4080-B29B-5540CC05AAB6}"},
    {L"visibility.gallery", L"shell:::{E88865EA-0E1C-4E20-9AA6-EDCD0212C87C}"},
    {L"visibility.thisPC", L"shell:::{20D04FE0-3AEA-1069-A2D8-08002B30309D}"},
    {L"visibility.network", L"shell:::{F02C1A0D-BE21-4350-88B0-7367FC96EF3C}"},
    {L"visibility.linux", L"shell:::{B2B4A4D1-2754-4140-A2EB-9A76D9D7CDC6}"},
    {L"visibility.libraries", L"shell:::{031E4825-7B94-4DC3-B131-E946B44C8DD5}"},
    {L"visibility.recycleBin", L"shell:::{645FF040-5081-101B-9F08-00AA002F954E}"},
    {L"visibility.oneDrive", L"shell:::{018D5C66-4533-4307-9B53-224DE2ED1FE6}"},
};
constexpr unsigned kOneDrivePreset = 1u << (std::size(kPresets) - 1);

void AddPresetLocation(Settings& settings, unsigned preset, PCWSTR path) {
    PIDLIST_ABSOLUTE raw = nullptr;
    if (path && SUCCEEDED(SHParseDisplayName(path, nullptr, &raw, 0, nullptr)) && raw) {
        settings.presetIdentities.push_back({preset, Pidl(raw, CoTaskMemFree)});
    }
}

void AddOneDriveAccounts(Settings& settings) {
    HKEY accounts;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\OneDrive\\Accounts",
                      0, KEY_READ, &accounts) != ERROR_SUCCESS) return;
    for (DWORD index = 0;; ++index) {
        wchar_t account[256];
        DWORD length = std::size(account);
        auto status = RegEnumKeyExW(accounts, index, account, &length, nullptr, nullptr, nullptr, nullptr);
        if (status != ERROR_SUCCESS) break;
        wchar_t path[MAX_PATH];
        DWORD bytes = sizeof(path);
        if (RegGetValueW(accounts, account, L"UserFolder", RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ,
                         nullptr, path, &bytes) == ERROR_SUCCESS && *path) {
            AddPresetLocation(settings, kOneDrivePreset, path);
        }
    }
    RegCloseKey(accounts);
}

Text Trim(Text text) {
    constexpr Text whitespace = L" \t\r\n";
    size_t first = text.find_first_not_of(whitespace);
    if (first == Text::npos) {
        return {};
    }
    return text.substr(first, text.find_last_not_of(whitespace) - first + 1);
}

std::vector<std::wstring> ReadNames(PCWSTR setting) {
    auto value = WindhawkUtils::StringSetting::make(setting);
    std::vector<std::wstring> result;
    Text names = value.get();
    while (!names.empty()) {
        size_t separator = names.find(L';');
        Text field = Trim(names.substr(0, separator));
        if (!field.empty()) {
            result.emplace_back(field);
        }
        if (separator == Text::npos) {
            break;
        }
        names.remove_prefix(separator + 1);
    }
    return result;
}

size_t ParsePosition(Text number) {
    size_t position = 0;
    for (wchar_t character : number) {
        if (character < L'0' || character > L'9') {
            return 0;
        }
        auto digit = static_cast<size_t>(character - L'0');
        if (position > ((std::numeric_limits<size_t>::max)() - digit) / 10) {
            return 0;
        }
        position = position * 10 + digit;
    }
    return position;
}

std::shared_ptr<const Settings> ReadSettings() {
    auto settings = std::make_shared<Settings>();
    for (size_t i = 0; i < std::size(kPresets); ++i) {
        if (Wh_GetIntSetting(kPresets[i].key)) settings->presetMask |= 1u << i;
    }
    if (settings->presetMask) {
        const HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        for (size_t i = 0; i < std::size(kPresets); ++i) {
            const unsigned preset = 1u << i;
            if (!(settings->presetMask & preset)) continue;
            AddPresetLocation(*settings, preset, kPresets[i].location);
            AddPresetLocation(*settings, preset, kPresets[i].alternate);
        }
        if (settings->presetMask & kOneDrivePreset) AddOneDriveAccounts(*settings);
        if (SUCCEEDED(initialized)) CoUninitialize();
    }

    auto matchSetting = WindhawkUtils::StringSetting::make(L"visibility.additionalMatch");
    Text match = matchSetting.get();
    Match mode = Match::Exact;
    if (match == L"prefix") {
        mode = Match::Prefix;
    } else if (match == L"contains") {
        mode = Match::Contains;
    }

    for (auto& name : ReadNames(L"visibility.additionalNames")) {
        settings->hidden.push_back({std::move(name), mode});
    }
    settings->order = ReadNames(L"ordering.entryOrder");
    for (const auto& field : ReadNames(L"ordering.entryPositions")) {
        size_t equals = field.rfind(L'=');
        if (equals == std::wstring::npos) {
            continue;
        }
        const Text name = Trim(Text(field).substr(0, equals));
        const size_t position = ParsePosition(Trim(Text(field).substr(equals + 1)));
        if (!name.empty() && position) {
            settings->positions.push_back({std::wstring(name), position});
        }
    }
    settings->dividers = ReadNames(L"dividers.hideDividersBefore");
    settings->hideFirstDivider = Wh_GetIntSetting(L"dividers.hideFirstDivider") != 0;
    settings->hideSecondDivider = Wh_GetIntSetting(L"dividers.hideSecondDivider") != 0;
    settings->hideItemTooltips = Wh_GetIntSetting(L"interaction.hideItemTooltips") != 0;
    settings->fontSize = std::clamp(Wh_GetIntSetting(L"appearance.fontSize"), 0, 72);
    if (Wh_GetIntSetting(L"appearance.styleRows")) {
        settings->rows = {Wh_GetIntSetting(L"appearance.stripes") != 0,
                          Wh_GetIntSetting(L"appearance.hover") != 0,
                          Wh_GetIntSetting(L"appearance.selection") != 0};
    }
    settings->hidePins = Wh_GetIntSetting(L"appearance.hidePins") != 0;
    settings->hideScrollBar = Wh_GetIntSetting(L"interaction.hideScrollBar") != 0;
    settings->interaction = {
        .startAtTop = Wh_GetIntSetting(L"interaction.startAtTop") != 0,
        .rememberScroll = Wh_GetIntSetting(L"interaction.rememberScroll") != 0,
        .reuseIcons = Wh_GetIntSetting(L"interaction.reuseIcons") != 0,
        .suppressProvisionalArrows = Wh_GetIntSetting(L"interaction.suppressProvisionalArrows") != 0,
        .fullRowMiddleClick = Wh_GetIntSetting(L"interaction.fullRowMiddleClick") != 0,
    };
    return settings->HasCustomization() ? settings : nullptr;
}

bool HideRulesRemoved(const Settings& previous, const Settings* current) {
    if (previous.presetMask & ~(current ? current->presetMask : 0u)) return true;
    return std::ranges::any_of(previous.hidden, [&](const Rule& oldRule) {
        return !current ||
               std::ranges::none_of(current->hidden, [&](const Rule& newRule) {
                   return oldRule.mode == newRule.mode &&
                          EqualText(oldRule.name, newRule.name);
               });
    });
}

bool HasClass(HWND hwnd, Text expected) {
    wchar_t name[64];
    int length = GetClassNameW(hwnd, name, std::size(name));
    return length > 0 && Text(name, length) == expected;
}

bool IsNavigationTree(HWND hwnd) {
    return HasClass(hwnd, L"SysTreeView32") &&
           HasClass(GetParent(hwnd), L"NamespaceTreeControl") &&
           HasClass(GetAncestor(hwnd, GA_ROOT), L"CabinetWClass");
}

HTREEITEM RelatedItem(HWND tree, WPARAM relation, HTREEITEM item = nullptr) {
    return reinterpret_cast<HTREEITEM>(
        SendMessageW(tree, TVM_GETNEXTITEM, relation,
                     reinterpret_cast<LPARAM>(item)));
}

std::wstring ItemLabel(HWND tree, HTREEITEM item) {
    // Leave room to detect a truncated label before applying a prefix rule.
    wchar_t name[2048]{};
    TVITEMW request{};
    request.mask = TVIF_TEXT;
    request.hItem = item;
    request.pszText = name;
    request.cchTextMax = std::size(name);
    if (!SendMessageW(tree, TVM_GETITEMW, 0,
                      reinterpret_cast<LPARAM>(&request)) ||
        name[std::size(name) - 2] != L'\0') {
        return {};
    }
    return name;
}

// Ask Explorer for the absolute PIDL of this specific tree item on its own
// window thread. Only the namespace Desktop has an empty absolute PIDL.
using NamespaceWndProc = LRESULT(WINAPI*)(void*, HWND, UINT, WPARAM, LPARAM);
using NamespaceFullIdList = PIDLIST_ABSOLUTE(WINAPI*)(void*, HWND, HTREEITEM);
using NamespaceRefresh = HRESULT(WINAPI*)(void*);
NamespaceWndProc g_namespaceWndProc;
NamespaceFullIdList g_fullIdList;
NamespaceRefresh g_namespaceRefresh;
struct ItemIdQuery {
    HWND tree;
    HTREEITEM item;
    PIDLIST_ABSOLUTE pidl = nullptr;
};
thread_local ItemIdQuery* g_itemIdQuery;
struct TreeRefreshQuery {
    HWND parent;
    HRESULT result = E_NOTIMPL;
};
thread_local TreeRefreshQuery* g_treeRefreshQuery;

LRESULT WINAPI NamespaceWndProcHook(void* control, HWND hwnd, UINT message,
                                    WPARAM wParam, LPARAM lParam) {
    if (message == WM_NULL && g_itemIdQuery && g_fullIdList &&
        GetParent(g_itemIdQuery->tree) == hwnd) {
        auto* query = std::exchange(g_itemIdQuery, nullptr);
        query->pidl = g_fullIdList(control, query->tree, query->item);
        return 0;
    }
    if (message == WM_NULL && g_treeRefreshQuery && g_namespaceRefresh &&
        g_treeRefreshQuery->parent == hwnd) {
        auto* query = std::exchange(g_treeRefreshQuery, nullptr);
        query->result = g_namespaceRefresh(control);
        return 0;
    }
    return g_namespaceWndProc(control, hwnd, message, wParam, lParam);
}

bool RefreshNavigationTree(HWND tree) {
    if (!g_namespaceRefresh || !g_namespaceWndProc || !IsNavigationTree(tree)) return false;
    TreeRefreshQuery query{GetParent(tree)};
    auto* previous = std::exchange(g_treeRefreshQuery, &query);
    SendMessageW(query.parent, WM_NULL, 0, 0);
    g_treeRefreshQuery = previous;
    return SUCCEEDED(query.result);
}

Pidl AbsoluteItemId(HWND tree, HTREEITEM item) {
    ItemIdQuery query{tree, item};
    if (g_fullIdList && g_namespaceWndProc && item) {
        auto* previous = std::exchange(g_itemIdQuery, &query);
        SendMessageW(GetParent(tree), WM_NULL, 0, 0);
        g_itemIdQuery = previous;
    }
    return Pidl(query.pidl, CoTaskMemFree);
}

bool IsFlatEntry(HWND tree, HTREEITEM item) {
    TVITEMEXW entry{};
    entry.mask = TVIF_STATEEX;
    entry.hItem = item;
    return SendMessageW(tree, TVM_GETITEMW, 0, reinterpret_cast<LPARAM>(&entry)) &&
           (entry.uStateEx & TVIS_EX_FLAT);
}

enum class RootKind { Entry, Container, UnresolvedDesktop };

RootKind ClassifyRoot(HWND tree, HTREEITEM item, Text label) {
    // A flat root contributes children but never occupies a row itself.
    if (IsFlatEntry(tree, item)) {
        return RootKind::Container;
    }
    if (auto pidl = AbsoluteItemId(tree, item)) {
        return pidl->mkid.cb == 0 ? RootKind::Container : RootKind::Entry;
    }
    // A name alone cannot authorize traversing or removing this branch.
    if (EqualText(label, L"Desktop") || EqualText(label, L"Рабочий стол")) {
        return RootKind::UnresolvedDesktop;
    }
    return RootKind::Entry;
}

struct HiddenEntry {
    HTREEITEM item;
    std::wstring label;
    unsigned preset;
};

unsigned MatchPreset(HWND tree, HTREEITEM item, Text label, const Settings& settings) {
    if (!settings.presetMask ||
        (TreeView_GetItemState(tree, item, TVIS_STATEIMAGEMASK) & TVIS_STATEIMAGEMASK) ==
            INDEXTOSTATEIMAGEMASK(1)) {
        return 0;
    }
    if (auto id = AbsoluteItemId(tree, item)) {
        for (const auto& candidate : settings.presetIdentities) {
            if (ILIsEqual(id.get(), candidate.pidl.get())) return candidate.preset;
        }
    }
    // A work or school account's namespace ID can differ from its sync folder ID.
    constexpr Text oneDrivePrefix = L"OneDrive - ";
    if ((settings.presetMask & kOneDrivePreset) && label.size() > oneDrivePrefix.size() &&
        EqualText(label.substr(0, oneDrivePrefix.size()), oneDrivePrefix)) {
        return kOneDrivePreset;
    }
    return 0;
}

void FindHiddenEntries(HWND tree,
                       HTREEITEM first,
                       bool desktopMayContainSections,
                       const Settings& settings,
                       std::vector<HiddenEntry>& hidden) {
    for (HTREEITEM item = first; item; item = RelatedItem(tree, TVGN_NEXT, item)) {
        std::wstring label = ItemLabel(tree, item);
        if (desktopMayContainSections) {
            const auto kind = ClassifyRoot(tree, item, label);
            if (kind == RootKind::Container) {
                FindHiddenEntries(tree, RelatedItem(tree, TVGN_CHILD, item), false,
                                  settings, hidden);
            }
            if (kind != RootKind::Entry) {
                continue;
            }
        }
        const unsigned preset = MatchPreset(tree, item, label, settings);
        if (preset || (!label.empty() && std::ranges::any_of(settings.hidden, [&](const Rule& rule) {
                return Matches(label, rule);
            }))) {
            hidden.push_back({item, std::move(label), preset});
        }
    }
}

using ItemPositions = std::unordered_map<LPARAM, size_t>;

int CALLBACK CompareItemPositions(LPARAM first, LPARAM second, LPARAM context) {
    const auto& positions = *reinterpret_cast<const ItemPositions*>(context);
    const auto firstPosition = positions.find(first);
    const auto secondPosition = positions.find(second);
    if (firstPosition == positions.end()) {
        return secondPosition == positions.end() ? 0 : 1;
    }
    if (secondPosition == positions.end()) {
        return -1;
    }
    return (firstPosition->second > secondPosition->second) -
           (firstPosition->second < secondPosition->second);
}

struct PaneEntry {
    HTREEITEM item;
    std::wstring label;
};

void OrderUnpositionedEntries(std::vector<PaneEntry>& entries,
                              const std::vector<std::wstring>& order) {
    struct RankedItem {
        size_t slot;
        size_t rank;
    };

    std::vector<RankedItem> ranked;
    for (size_t slot = 0; slot < entries.size(); ++slot) {
        auto position = std::ranges::find_if(order, [&](Text name) {
            return EqualText(entries[slot].label, name);
        });
        if (position != order.end()) {
            ranked.push_back({slot, static_cast<size_t>(position - order.begin())});
        }
    }

    auto byRank = [](const RankedItem& first, const RankedItem& second) {
        return first.rank < second.rank;
    };
    if (std::ranges::is_sorted(ranked, byRank)) {
        return;
    }
    auto originalSlots = ranked;
    std::stable_sort(ranked.begin(), ranked.end(), byRank);
    std::vector<PaneEntry> ordered;
    ordered.reserve(ranked.size());
    for (const auto& entry : ranked) {
        ordered.push_back(std::move(entries[entry.slot]));
    }
    for (size_t i = 0; i < ranked.size(); ++i) {
        entries[originalSlots[i].slot] = std::move(ordered[i]);
    }
}

constexpr wchar_t kPaneState[] = L"Windhawk.ExplorerNavigationPaneFilter.State";
constexpr UINT kItemPadding = 0x400;
constexpr ULONGLONG kAwaitingFirstRow = (std::numeric_limits<ULONGLONG>::max)();
constexpr ULONGLONG kStartupScrollMs = 2000;

struct PaneState {
    std::unordered_map<HTREEITEM, std::vector<HTREEITEM>> nativeOrder;
    std::unordered_map<HTREEITEM, int> compactPadding;
    struct MovedDivider {
        std::wstring source;
        unsigned preset = 0;
        int addedPadding = 0;
    };
    // A group boundary follows the next sibling when its original row is filtered.
    std::unordered_map<HTREEITEM, MovedDivider> movedDividers;
    bool hideItemTooltips = false;
    bool addedNoTooltipsStyle = false;
    int fontSize = 0;
    RowEffects rows;
    bool hidePins = false;
    bool hideScrollBar = false;
    HFONT nativeFont = nullptr;
    HFONT sizedFont = nullptr;
    int nativeHeight = -1;
    int minimumHeight = 0;
    // Explorer owns this list while it is detached from the tree.
    HIMAGELIST originalPins = nullptr;
    bool paintStyledRows = false;
    HTREEITEM hoveredRow = nullptr;
    COLORREF accent = 0;
    COLORREF rowBackground = CLR_INVALID;
    bool sorting = false;
    unsigned updateDepth = 0;
    bool repaintDeferred = false;
    bool updateWatchdog = false;
    bool customizeLayout = false;
    bool filteredEntries = false;
    PaneInteraction interaction;
    bool painting = false;
    ULONGLONG provisionalArrowsUntil = 0;
    ULONGLONG keepTopUntil = 0;
    int manualScroll = -1;
    bool restoreManualScroll = false;
    bool redrawSuspended = false;
    bool revealCaretOnRedraw = false;
};

std::mutex g_trackingMutex;
std::unordered_set<HWND> g_trackedTrees;
bool g_unloading = false;
constexpr WPARAM kDetachTree = 2;

PaneState* State(HWND tree) {
    return static_cast<PaneState*>(GetPropW(tree, kPaneState));
}

bool UpdatePending(HWND tree) {
    return GetPropW(tree, kPendingProperty) || GetPropW(tree, kPendingRefreshProperty);
}

// A synchronous redraw can arrive inside a native change, before QueueUpdate,
// or partway through applying the rules. Keep the previous frame in both cases.
struct TreePaintGuard {
    HWND tree;
    PaneState& state;

    TreePaintGuard(HWND tree, PaneState& state) : tree(tree), state(state) {
        ++state.updateDepth;
    }

    ~TreePaintGuard() {
        if (State(tree) == &state && --state.updateDepth == 0 &&
            state.repaintDeferred && !UpdatePending(tree)) {
            state.repaintDeferred = false;
            InvalidateRect(tree, nullptr, TRUE);
        }
    }
};

bool ReadLayout(HWND tree, HTREEITEM item, TVITEMEXW& layout) {
    layout.mask = TVIF_INTEGRAL | kItemPadding;
    layout.hItem = item;
    return item && SendMessageW(tree, TVM_GETITEMW, 0,
                                reinterpret_cast<LPARAM>(&layout));
}

bool IsDividerLayout(const TVITEMEXW& layout) {
    return layout.iReserved > 0 && layout.iIntegral > layout.iReserved &&
           layout.iIntegral - layout.iReserved == layout.iReserved;
}

thread_local const TVITEMEXW* g_layoutWrite;

bool WriteLayout(HWND tree, TVITEMEXW& layout) {
    auto previous = std::exchange(g_layoutWrite, &layout);
    bool result = g_sendMessage(tree, TVM_SETITEMW, 0, reinterpret_cast<LPARAM>(&layout));
    g_layoutWrite = previous;
    return result;
}

HTREEITEM FirstDisplayedEntry(HWND tree) {
    auto item = RelatedItem(tree, TVGN_ROOT);
    // Explorer can expose the Desktop as a flat, zero-height root. Its
    // children are the top-level rows even when the viewport is scrolled.
    while (item) {
        if (!IsFlatEntry(tree, item)) {
            break;
        }
        item = RelatedItem(tree, TVGN_NEXTVISIBLE, item);
    }
    return item;
}

void ApplyFilters(HWND tree, const Settings& settings, PaneState& state) {
    std::vector<HiddenEntry> hidden;
    FindHiddenEntries(tree, RelatedItem(tree, TVGN_ROOT), true, settings, hidden);
    if (!hidden.empty()) {
        Wh_Log(L"Filtering %zu navigation rows", hidden.size());
    }
    for (auto& entry : hidden) {
        auto item = entry.item;
        // A new tab or window may still have Home selected while it opens
        // another folder. Deleting the caret's branch makes TreeView select
        // a neighbour, which Explorer treats as a new navigation request.
        auto caret = TreeView_GetSelection(tree);
        while (caret && caret != item) {
            caret = RelatedItem(tree, TVGN_PARENT, caret);
        }
        if (caret && !TreeView_SelectItem(tree, nullptr)) {
            continue;
        }
        TVITEMEXW layout{};
        auto next = RelatedItem(tree, TVGN_NEXT, item);
        auto moved = state.movedDividers.find(item);
        bool hasDivider = moved != state.movedDividers.end() ||
                          state.compactPadding.contains(item) ||
                          (ReadLayout(tree, item, layout) && IsDividerLayout(layout));
        if (next && hasDivider && ReadLayout(tree, next, layout) &&
            !IsDividerLayout(layout) && !state.compactPadding.contains(next)) {
            auto source = moved != state.movedDividers.end()
                ? PaneState::MovedDivider{moved->second.source, moved->second.preset}
                : PaneState::MovedDivider{std::move(entry.label), entry.preset};
            state.movedDividers.try_emplace(next, std::move(source));
        }
        if (SendMessageW(tree, TVM_DELETEITEM, 0, reinterpret_cast<LPARAM>(item))) {
            state.filteredEntries = true;
        }
    }
}

void RestoreMovedPadding(HWND tree, HTREEITEM item, const PaneState::MovedDivider& moved) {
    TVITEMEXW layout{};
    if (moved.addedPadding && ReadLayout(tree, item, layout) &&
        IsDividerLayout(layout) && layout.iReserved == moved.addedPadding) {
        layout.iIntegral -= layout.iReserved;
        layout.iReserved = 0;
        WriteLayout(tree, layout);
    }
}

void UpdateDividerSpacing(HWND tree, PaneState& state, const Settings& settings) {
    std::unordered_set<HTREEITEM> keepCompact;
    const auto first = FirstDisplayedEntry(tree);
    const unsigned lastNumberedDivider = settings.hideSecondDivider ? 2 :
                                         settings.hideFirstDivider ? 1 : 0;
    unsigned position = 0;
    for (auto item = first; item; item = RelatedItem(tree, TVGN_NEXTVISIBLE, item)) {
        if (state.movedDividers.empty() && settings.dividers.empty() &&
            position >= lastNumberedDivider && (item != first || !settings.HasHideRules())) {
            break;
        }
        TVITEMEXW layout{};
        if (!ReadLayout(tree, item, layout)) {
            continue;
        }
        auto moved = state.movedDividers.find(item);
        const auto saved = state.compactPadding.find(item);
        const bool compact = saved != state.compactPadding.end() &&
                             layout.iReserved == 0 && layout.iIntegral == saved->second;
        if (moved == state.movedDividers.end() && !compact && !IsDividerLayout(layout)) {
            continue;
        }
        ++position;
        bool hide = (item == first && settings.HasHideRules()) ||
                    (position == 1 && settings.hideFirstDivider) ||
                    (position == 2 && settings.hideSecondDivider);
        if (!hide && !settings.dividers.empty()) {
            const auto label = ItemLabel(tree, item);
            hide = std::ranges::any_of(settings.dividers, [&](Text name) {
                return EqualText(label, name) ||
                       (moved != state.movedDividers.end() && EqualText(moved->second.source, name));
            });
        }
        if (moved != state.movedDividers.end() && !compact) {
            if (hide && moved->second.addedPadding) {
                RestoreMovedPadding(tree, item, moved->second);
                moved->second.addedPadding = 0;
                continue;
            }
            if (!IsDividerLayout(layout)) {
                if (!hide && layout.iReserved == 0 && layout.iIntegral > 0) {
                    layout.iReserved = layout.iIntegral;
                    layout.iIntegral += layout.iReserved;
                    if (WriteLayout(tree, layout)) {
                        moved->second.addedPadding = layout.iReserved;
                    }
                }
                continue;
            }
        }
        if (hide) {
            keepCompact.insert(item);
            if (!compact) {
                int padding = layout.iReserved;
                layout.iIntegral -= padding;
                layout.iReserved = 0;
                if (WriteLayout(tree, layout)) {
                    state.compactPadding[item] = padding;
                }
            }
        }
    }

    std::erase_if(state.compactPadding, [&](const auto& saved) {
        const auto [item, padding] = saved;
        if (keepCompact.contains(item)) {
            return false;
        }
        TVITEMEXW layout{};
        if (ReadLayout(tree, item, layout) && layout.iReserved == 0 &&
            layout.iIntegral == padding) {
            layout.iReserved = padding;
            layout.iIntegral += padding;
            return WriteLayout(tree, layout);
        }
        return true;
    });
}

// Surviving entries retain their original relative order. Newly enumerated
// entries occupy the slots Explorer assigned them.
std::vector<HTREEITEM> RestoreKnownSlots(const std::vector<HTREEITEM>& current,
                                        const std::vector<HTREEITEM>& saved) {
    std::vector<HTREEITEM> surviving;
    for (auto item : saved) {
        if (std::ranges::find(current, item) != current.end()) {
            surviving.push_back(item);
        }
    }
    auto result = current;
    size_t next = 0;
    for (auto& item : result) {
        if (std::ranges::find(surviving, item) != surviving.end()) {
            item = surviving[next++];
        }
    }
    return result;
}

void ReorderSiblings(HWND tree, HTREEITEM parent, const Settings& settings,
                     PaneState& state) {
    std::vector<HTREEITEM> siblings;
    std::vector<size_t> movableSlots;
    std::vector<PaneEntry> movable;

    HTREEITEM first = parent == TVI_ROOT
                          ? RelatedItem(tree, TVGN_ROOT)
                          : RelatedItem(tree, TVGN_CHILD, parent);
    for (HTREEITEM item = first; item; item = RelatedItem(tree, TVGN_NEXT, item)) {
        siblings.push_back(item);
    }
    const auto current = siblings;
    auto saved = state.nativeOrder.find(parent);
    if (saved != state.nativeOrder.end()) {
        siblings = RestoreKnownSlots(current, saved->second);
        saved->second = siblings;
    }
    const auto native = siblings;
    for (size_t slot = 0; slot < siblings.size(); ++slot) {
        HTREEITEM item = siblings[slot];
        std::wstring label = ItemLabel(tree, item);
        const auto kind = parent == TVI_ROOT ? ClassifyRoot(tree, item, label) :
                                              RootKind::Entry;
        if (kind == RootKind::Container) {
            ReorderSiblings(tree, item, settings, state);
        } else if (kind == RootKind::Entry) {
            movableSlots.push_back(slot);
            movable.push_back({item, std::move(label)});
        }
    }
    if (movable.size() < 2) {
        return;
    }

    // Reserve explicit positions before applying the order list to the
    // remaining entries. Repeated updates leave the same relative order.
    std::vector<HTREEITEM> assigned(movable.size());
    for (const auto& rule : settings.positions) {
        size_t slot = (std::min)(rule.position, assigned.size()) - 1;
        if (assigned[slot]) {
            continue;
        }
        auto matches = [&](const PaneEntry& entry) {
            return EqualText(entry.label, rule.name);
        };
        auto found = std::ranges::find_if(movable, matches);
        if (found != movable.end() && found->item &&
            std::none_of(std::next(found), movable.end(), matches)) {
            assigned[slot] = std::exchange(found->item, nullptr);
        }
    }
    std::erase_if(movable, [](const PaneEntry& entry) { return !entry.item; });
    OrderUnpositionedEntries(movable, settings.order);

    size_t next = 0;
    for (size_t i = 0; i < movableSlots.size(); ++i) {
        HTREEITEM item = assigned[i] ? assigned[i] : movable[next++].item;
        siblings[movableSlots[i]] = item;
    }
    if (siblings == current) {
        return;
    }

    // The native comparison callback receives Explorer's item data, so
    // every sibling has to be distinguishable without changing that data.
    ItemPositions positions;
    positions.reserve(siblings.size());
    for (size_t i = 0; i < siblings.size(); ++i) {
        TVITEMW item{};
        item.mask = TVIF_PARAM;
        item.hItem = siblings[i];
        if (!SendMessageW(tree, TVM_GETITEMW, 0, reinterpret_cast<LPARAM>(&item))) {
            return;
        }
        if (!positions.try_emplace(item.lParam, i).second) {
            Wh_Log(L"Skipping reordering because sibling entries share item data");
            return;
        }
    }

    // Keep the existing items and their subtrees. Bypass our hook so our
    // own sort doesn't schedule another pass.
    TVSORTCB sort{parent, CompareItemPositions, reinterpret_cast<LPARAM>(&positions)};
    state.sorting = true;
    const bool sorted = g_sendMessage(tree, TVM_SORTCHILDRENCB, FALSE,
                                      reinterpret_cast<LPARAM>(&sort));
    state.sorting = false;
    if (sorted && settings.HasOrderRules()) {
        state.nativeOrder.try_emplace(parent, native);
    }
}

void UpdateTooltip(HWND tree, PaneState& state, bool hide) {
    if (hide == state.hideItemTooltips) {
        return;
    }
    state.hideItemTooltips = hide;
    const auto style = GetWindowLongPtrW(tree, GWL_STYLE);
    if (hide) {
        // The clipped-label popup is initiated by the tree itself.
        state.addedNoTooltipsStyle = !(style & TVS_NOTOOLTIPS);
        if (state.addedNoTooltipsStyle) {
            SetWindowLongPtrW(tree, GWL_STYLE, style | TVS_NOTOOLTIPS);
        }
        if (HWND tip = TreeView_GetToolTips(tree)) {
            SendMessageW(tip, TTM_POP, 0, 0);
        }
    } else if (state.addedNoTooltipsStyle) {
        SetWindowLongPtrW(tree, GWL_STYLE, style & ~TVS_NOTOOLTIPS);
        state.addedNoTooltipsStyle = false;
    }
}

void ApplySettings(HWND tree, const Settings& settings);
bool ApplyQueuedUpdate(HWND tree, bool refresh);
bool ChangesEntries(UINT message);
bool AffectsCustomizedEntries(HWND tree, UINT message, LPARAM data, LRESULT result);
void QueueUpdate(HWND tree, bool refresh = false);
std::shared_ptr<const Settings> CurrentSettings();

LRESULT DispatchTreeChange(HWND tree, PaneState& state, UINT message, WPARAM wParam, LPARAM lParam) {
    // Explorer can reapply its native divider metrics during interaction.
    // Keep an already compact row compact throughout that same message.
    if ((message == TVM_SETITEMW || message == TVM_SETITEMA) && lParam &&
        lParam != reinterpret_cast<LPARAM>(g_layoutWrite)) {
        auto applyCompact = [&](const auto* update) -> LRESULT {
            const UINT metrics = TVIF_INTEGRAL | kItemPadding;
            if ((update->mask & metrics) == metrics) {
                auto saved = state.compactPadding.find(update->hItem);
                if (saved != state.compactPadding.end() && update->iReserved > 0 &&
                    update->iIntegral - update->iReserved == update->iReserved) {
                    auto compact = *update;
                    compact.iIntegral -= compact.iReserved;
                    compact.iReserved = 0;
                    saved->second = compact.iIntegral;
                    return DefSubclassProc(tree, message, wParam,
                                           reinterpret_cast<LPARAM>(&compact));
                }
            }
            return DefSubclassProc(tree, message, wParam, lParam);
        };
        return message == TVM_SETITEMW
                   ? applyCompact(reinterpret_cast<const TVITEMEXW*>(lParam))
                   : applyCompact(reinterpret_cast<const TVITEMEXA*>(lParam));
    }
    return DefSubclassProc(tree, message, wParam, lParam);
}

void SetPaneFontSize(HWND tree, PaneState& state, int points) {
    if (state.fontSize == points) return;
    if (!state.fontSize) {
        state.nativeFont = reinterpret_cast<HFONT>(SendMessageW(tree, WM_GETFONT, 0, 0));
        state.nativeHeight = TreeView_GetItemHeight(tree);
    }
    if (state.nativeFont && GetObjectType(state.nativeFont) != OBJ_FONT)
        state.nativeFont = nullptr; // The control may own its default font.
    state.fontSize = points;
    // WM_SETFONT below also handles later font changes made by Explorer.
    SendMessageW(tree, WM_SETFONT, reinterpret_cast<WPARAM>(state.nativeFont), FALSE);
    if (!points) {
        TreeView_SetItemHeight(tree, state.nativeHeight);
        if (state.sizedFont) DeleteObject(std::exchange(state.sizedFont, nullptr));
        state.nativeFont = nullptr;
    }
    InvalidateRect(tree, nullptr, TRUE);
}

// The shell returns image 0 on the first paint, then posts the actual indices
// via TVM_SETITEMW. Tabs share a system image list, but not tree item handles.
// Cache indices only, keyed by the absolute shell ID and the exact image list.
struct PaneIcons {
    int normal;
    int selected;
    int expanded;
};

std::mutex g_iconMutex;
std::unordered_map<std::string, PaneIcons> g_icons;

std::string IconKey(HWND tree, HTREEITEM item, HIMAGELIST images) {
    if (!images) return {};
    auto pidl = AbsoluteItemId(tree, item);
    if (!pidl || !pidl->mkid.cb) return {};
    const auto size = ILGetSize(pidl.get());
    if (!size || size > 4096) return {};
    std::string key(reinterpret_cast<const char*>(&images), sizeof(images));
    key.append(reinterpret_cast<const char*>(pidl.get()), size);
    return key;
}

void RememberIcons(HWND tree, const TVITEMW& item) {
    if (!(item.mask & TVIF_IMAGE) || item.iImage < 0) return;
    auto key = IconKey(tree, item.hItem, TreeView_GetImageList(tree, TVSIL_NORMAL));
    if (key.empty()) return;
    const int expanded = (item.mask & TVIF_EXPANDEDIMAGE)
        ? reinterpret_cast<const TVITEMEXW&>(item).iExpandedImage : -1;
    PaneIcons icons{item.iImage, (item.mask & TVIF_SELECTEDIMAGE) ? item.iSelectedImage : -1,
                    expanded};
    std::lock_guard lock(g_iconMutex);
    if (!icons.normal) {
        g_icons.erase(key);
        return;
    }
    if (g_icons.size() >= 512 && !g_icons.contains(key)) g_icons.erase(g_icons.begin());
    g_icons.insert_or_assign(std::move(key), icons);
}

// When the mod is enabled in an open window, the shell may have already
// delivered its icon updates. Read just the rows currently in the viewport.
void RememberVisibleIcons(HWND tree) {
    if (!g_fullIdList || !g_namespaceWndProc) return;
    auto item = TreeView_GetFirstVisible(tree);
    auto remaining = TreeView_GetVisibleCount(tree) + 1;
    while (item && remaining--) {
        TVITEMEXW row{};
        row.hItem = item;
        row.mask = TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_EXPANDEDIMAGE;
        if (TreeView_GetItem(tree, &row) && row.iImage > 0) {
            RememberIcons(tree, reinterpret_cast<const TVITEMW&>(row));
        }
        item = TreeView_GetNextVisible(tree, item);
    }
}

void ReuseIcons(HWND tree, TVITEMW& item) {
    if (!(item.mask & TVIF_IMAGE) || item.iImage != 0 || !(item.mask & TVIF_DI_SETITEM)) return;
    auto images = TreeView_GetImageList(tree, TVSIL_NORMAL);
    auto key = IconKey(tree, item.hItem, images);
    if (key.empty()) return;
    const int count = ImageList_GetImageCount(images);
    std::lock_guard lock(g_iconMutex);
    auto found = g_icons.find(key);
    if (found == g_icons.end()) return;
    const auto& icons = found->second;
    if (icons.normal >= count) return;
    item.iImage = icons.normal;
    if ((item.mask & TVIF_SELECTEDIMAGE) && item.iSelectedImage == 0 &&
        icons.selected > 0 && icons.selected < count) {
        item.iSelectedImage = icons.selected;
    }
    if ((item.mask & TVIF_EXPANDEDIMAGE) && icons.expanded > 0 && icons.expanded < count) {
        auto& expanded = reinterpret_cast<TVITEMEXW&>(item).iExpandedImage;
        if (expanded == 0) expanded = icons.expanded;
    }
}

constexpr UINT kProvisionalArrowDelayMs = 250;
constexpr ULONGLONG kProvisionalArrowDelayFinished = 1;
const UINT_PTR kProvisionalArrowTimer = reinterpret_cast<UINT_PTR>(&kProvisionalArrowDelayMs);
constexpr UINT kUpdateWatchdogMs = 150;
const UINT_PTR kUpdateWatchdogTimer = reinterpret_cast<UINT_PTR>(&kUpdateWatchdogMs);

void EndProvisionalArrowDelay(HWND tree, PaneState& state) {
    if (state.provisionalArrowsUntil > kProvisionalArrowDelayFinished) {
        KillTimer(tree, kProvisionalArrowTimer);
        InvalidateRect(tree, nullptr, FALSE);
    }
    state.provisionalArrowsUntil = kProvisionalArrowDelayFinished;
}

bool DelayProvisionalArrow(HWND tree, PaneState& state) {
    const auto now = GetTickCount64();
    if (!state.provisionalArrowsUntil &&
        SetTimer(tree, kProvisionalArrowTimer, kProvisionalArrowDelayMs, nullptr)) {
        state.provisionalArrowsUntil = now + kProvisionalArrowDelayMs;
    }
    return now < state.provisionalArrowsUntil;
}

LRESULT CALLBACK TrackNamespace(HWND window, UINT message, WPARAM wParam, LPARAM lParam,
                                UINT_PTR id, DWORD_PTR) {
    if (message == WM_NCDESTROY) {
        RemoveWindowSubclass(window, TrackNamespace, id);
    }
    auto* header = reinterpret_cast<NMHDR*>(lParam);
    if (message != WM_NOTIFY || !header || header->code != TVN_GETDISPINFOW ||
        header->hwndFrom != reinterpret_cast<HWND>(id)) {
        return DefSubclassProc(window, message, wParam, lParam);
    }

    auto& item = reinterpret_cast<NMTVDISPINFOW*>(lParam)->item;
    const bool queryingIcons = (item.mask & (TVIF_IMAGE | TVIF_SELECTEDIMAGE | TVIF_EXPANDEDIMAGE)) != 0;
    const bool queryingChildren = (item.mask & TVIF_CHILDREN) != 0;
    auto result = DefSubclassProc(window, message, wParam, lParam);
    HWND tree = reinterpret_cast<HWND>(id);
    auto* state = State(tree);
    if (!state) return result;
    if (queryingIcons && state->interaction.reuseIcons) ReuseIcons(tree, item);

    // Hide the provisional button only for painting and only briefly. The
    // shell may never send TVM_SETITEM for a folder it confirms has children.
    if (state->interaction.suppressProvisionalArrows && state->painting &&
        queryingChildren && item.cChildren == 1 && (item.mask & TVIF_DI_SETITEM) &&
        !(GetWindowLongPtrW(tree, GWL_STYLE) & TVS_CHECKBOXES) &&
        (TreeView_GetItemState(tree, item.hItem, TVIS_STATEIMAGEMASK) &
         TVIS_STATEIMAGEMASK) == INDEXTOSTATEIMAGEMASK(1) &&
        !RelatedItem(tree, TVGN_CHILD, item.hItem) && DelayProvisionalArrow(tree, *state)) {
        // Keep the callback active so the next native query can restore the button.
        item.mask &= ~TVIF_DI_SETITEM;
        item.cChildren = 0;
    }
    return result;
}

bool ScrollInput(UINT message) {
    return message == WM_MOUSEWHEEL || message == WM_POINTERWHEEL ||
           message == WM_VSCROLL || message == WM_GESTURE;
}

bool PaneInput(UINT message) {
    switch (message) {
        case WM_MOUSEHWHEEL:
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
        case WM_NCLBUTTONDOWN:
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
        case WM_POINTERDOWN:
            return true;
        default:
            return false;
    }
}

LPARAM MiddleClickPosition(HWND tree, LPARAM position) {
    TVHITTESTINFO hit{{static_cast<short>(LOWORD(position)),
                       static_cast<short>(HIWORD(position))}};
    if (!TreeView_HitTest(tree, &hit) ||
        !(hit.flags & (TVHT_ONITEMRIGHT | TVHT_ONITEMINDENT))) {
        return position;
    }

    RECT label{}, client{};
    if (!TreeView_GetItemRect(tree, hit.hItem, &label, TRUE) ||
        !GetClientRect(tree, &client) || !PtInRect(&client, hit.pt)) {
        return position;
    }
    // A row can include extra space above its text for a divider.
    const LONG rowTop = (std::max)(label.top, label.bottom - TreeView_GetItemHeight(tree));
    const LONG textX = (std::max)(label.left, client.left);
    if (hit.pt.y < rowTop || hit.pt.y >= label.bottom ||
        textX >= (std::min)(label.right, client.right)) {
        return position;
    }

    // Explorer handles middle-button down on a label, but skips the row's
    // empty space. Give its existing handler a point on the same label.
    return MAKELPARAM(textX, hit.pt.y);
}

// A sort can bring an offscreen caret back into view. Restore the viewport
// without selecting an item. Handles can be replaced during a shell refresh.
void RestorePaneScroll(HWND tree, PaneState& state) {
    const bool manual = std::exchange(state.restoreManualScroll, false);
    if (!state.keepTopUntil && (!manual || state.manualScroll < 0)) return;
    SCROLLINFO info{sizeof(info), SIF_RANGE | SIF_PAGE | SIF_POS};
    if (!GetScrollInfo(tree, SB_VERT, &info)) return;
    const int last = (std::max)(info.nMin, info.nMax - (std::max)(0, int(info.nPage) - 1));
    const int target = state.keepTopUntil ? 0 : (std::min)(state.manualScroll, last);
    if (info.nPos == target) return;
    if (!target) {
        DefSubclassProc(tree, WM_VSCROLL, SB_TOP, 0);
        return;
    }
    // TreeView reads the live scrollbar track position for SB_THUMBPOSITION.
    // Find the row instead, accounting for the extra unit under dividers.
    auto row = FirstDisplayedEntry(tree);
    int offset = target;
    while (row && offset > 0) {
        TVITEMEXW layout{};
        if (!ReadLayout(tree, row, layout)) return;
        const int units = (std::max)(1, layout.iIntegral);
        if (offset < units) break;
        offset -= units;
        row = TreeView_GetNextVisible(tree, row);
    }
    if (!row) return;
    DefSubclassProc(tree, TVM_SELECTITEM, TVGN_FIRSTVISIBLE, reinterpret_cast<LPARAM>(row));
    if (offset && GetScrollPos(tree, SB_VERT) < target) {
        DefSubclassProc(tree, WM_VSCROLL, SB_LINEDOWN, 0);
    }
}

LRESULT CALLBACK TrackTree(HWND tree, UINT message, WPARAM wParam, LPARAM lParam,
                           UINT_PTR id, DWORD_PTR data) {
    auto& state = *reinterpret_cast<PaneState*>(data);
    if (message == WM_TIMER && wParam == kUpdateWatchdogTimer) {
        if (!state.updateWatchdog || state.updateDepth) return 0;
        KillTimer(tree, kUpdateWatchdogTimer);
        state.updateWatchdog = false;
        // The regular update can be consumed by an Explorer message loop.
        // Recover on the owner thread after the native operation completes.
        ApplyQueuedUpdate(tree, true);
        if (State(tree) == &state) ApplyQueuedUpdate(tree, false);
        return 0;
    }
    if (message == WM_TIMER && wParam == kProvisionalArrowTimer) {
        if (state.provisionalArrowsUntil > kProvisionalArrowDelayFinished &&
            GetTickCount64() >= state.provisionalArrowsUntil) {
            EndProvisionalArrowDelay(tree, state);
        }
        return 0;
    }
    const bool scrolling = ScrollInput(message);
    if (state.provisionalArrowsUntil > kProvisionalArrowDelayFinished &&
        (scrolling || PaneInput(message) || message == TVM_EXPAND)) {
        EndProvisionalArrowDelay(tree, state);
    }
    if (scrolling || PaneInput(message)) {
        state.keepTopUntil = 0;
        state.manualScroll = -1;
        state.restoreManualScroll = false;
        state.revealCaretOnRedraw = false;
        if (scrolling && state.interaction.rememberScroll) {
            // Native scrolling may paint synchronously. Let it finish before
            // remembering the new position, even during the startup period.
            auto result = DefSubclassProc(tree, message, wParam, lParam);
            if (State(tree) == &state) state.manualScroll = GetScrollPos(tree, SB_VERT);
            return result;
        }
    }
    if (state.interaction.fullRowMiddleClick && message == WM_MBUTTONDOWN) {
        return DefSubclassProc(tree, message, wParam, MiddleClickPosition(tree, lParam));
    }
    if (state.keepTopUntil && GetTickCount64() >= state.keepTopUntil) {
        state.keepTopUntil = 0;
    }
    if (message == WM_SETREDRAW) state.redrawSuspended = !wParam;
    const bool sort = message == TVM_SORTCHILDREN || message == TVM_SORTCHILDRENCB;
    if (state.manualScroll >= 0 && message == TVM_SELECTITEM &&
        (wParam & 0xff) == TVGN_CARET && lParam && !state.updateDepth &&
        reinterpret_cast<HTREEITEM>(lParam) != TreeView_GetSelection(tree)) {
        // Explorer can expand the parent before selecting the opened folder.
        // That pending restoration must not undo the new caret's scroll.
        state.manualScroll = -1;
        state.restoreManualScroll = false;
        state.revealCaretOnRedraw = state.redrawSuspended;
    }
    if (state.keepTopUntil || state.manualScroll >= 0) {
        if (sort || message == TVM_EXPAND || message == TVM_SELECTITEM ||
            message == TVM_ENSUREVISIBLE || (message == WM_SETREDRAW && wParam)) {
            state.restoreManualScroll = state.manualScroll >= 0;
            InvalidateRect(tree, nullptr, FALSE);
        } else if (state.manualScroll >= 0 &&
                   (message == TVM_INSERTITEMW || message == TVM_INSERTITEMA ||
                    message == TVM_DELETEITEM ||
                    (message == TVM_SETITEMW && lParam &&
                     (reinterpret_cast<const TVITEMW*>(lParam)->mask &
                      (TVIF_INTEGRAL | kItemPadding))))) {
            state.restoreManualScroll = true;
        }
    }
    if ((message == WM_SETREDRAW && wParam && UpdatePending(tree)) ||
        ((message == TVM_INSERTITEMW || message == TVM_INSERTITEMA) && state.customizeLayout)) {
        // TreeView can scroll existing pixels synchronously, even without
        // WM_PAINT. Mark them invalid before it can copy the old rows to the
        // new positions. Leave Explorer's redraw enable/disable pair intact.
        InvalidateRect(tree, nullptr, FALSE);
    }
    if (message == WM_SETREDRAW && wParam && std::exchange(state.revealCaretOnRedraw, false)) {
        // Selecting a folder with redraw off may leave the caret offscreen.
        const auto result = DefSubclassProc(tree, message, wParam, lParam);
        if (State(tree) == &state) {
            if (auto caret = TreeView_GetSelection(tree)) {
                DefSubclassProc(tree, TVM_ENSUREVISIBLE, 0, reinterpret_cast<LPARAM>(caret));
            }
        }
        return result;
    }
    // A message loop that bypasses DispatchMessageW must still finish the batch.
    if (message == g_applyMessage && (wParam == 0 || wParam == kRefreshBeforeUpdate)) {
        ApplyQueuedUpdate(tree, wParam == kRefreshBeforeUpdate);
        return 0;
    }
    const bool painting = message == WM_PAINT || message == WM_ERASEBKGND;
    if (painting && UpdatePending(tree) && !state.updateWatchdog) {
        state.updateWatchdog = SetTimer(tree, kUpdateWatchdogTimer, kUpdateWatchdogMs, nullptr) != 0;
    }
    if (painting && (state.updateDepth || (state.updateWatchdog && UpdatePending(tree)))) {
        // Explorer can still be using a just-inserted item. Never filter or
        // sort here, even after WM_SETREDRAW(TRUE). The posted update will
        // invalidate the finished layout once, including any skipped erase.
        state.repaintDeferred = true;
        if (message == WM_ERASEBKGND) return TRUE;
        ValidateRect(tree, nullptr);
        return 0;
    }
    if (message == WM_PAINT || message == WM_PRINTCLIENT) {
        // Slow tabs may spend a while with just the invisible Desktop root.
        // Bound the restoration period from the first populated frame.
        if (state.keepTopUntil == kAwaitingFirstRow && FirstDisplayedEntry(tree)) {
            state.keepTopUntil = GetTickCount64() + kStartupScrollMs;
        }
        RestorePaneScroll(tree, state);
    }
    if (state.fontSize && message == WM_SETFONT) {
        auto font = reinterpret_cast<HFONT>(wParam);
        if (font && font == state.sizedFont) return DefSubclassProc(tree, message, wParam, lParam);
        state.nativeFont = font;
        LOGFONTW spec{};
        if (!font || !GetObjectW(font, sizeof(spec), &spec)) {
            NONCLIENTMETRICSW metrics{sizeof(metrics)};
            if (!SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(metrics),
                                            &metrics, 0, GetDpiForWindow(tree)))
                return DefSubclassProc(tree, message, wParam, lParam);
            spec = metrics.lfMessageFont;
        }
        spec.lfHeight = -MulDiv(state.fontSize, GetDpiForWindow(tree), 72);
        spec.lfWidth = 0;
        HFONT replacement = CreateFontIndirectW(&spec);
        if (!replacement) return DefSubclassProc(tree, message, wParam, lParam);
        auto previous = std::exchange(state.sizedFont, replacement);
        auto result = DefSubclassProc(tree, WM_SETFONT, reinterpret_cast<WPARAM>(replacement), lParam);
        if (previous) DeleteObject(previous);
        HDC dc = GetDC(tree);
        TEXTMETRICW metrics{};
        if (dc) {
            auto old = SelectObject(dc, replacement);
            GetTextMetricsW(dc, &metrics);
            SelectObject(dc, old);
            ReleaseDC(tree, dc);
        }
        state.minimumHeight = (std::max)(int(metrics.tmHeight), int(-spec.lfHeight)) +
                              MulDiv(4, GetDpiForWindow(tree), 96);
        const int requested = state.nativeHeight < 0 ? TreeView_GetItemHeight(tree) : state.nativeHeight;
        DefSubclassProc(tree, TVM_SETITEMHEIGHT, (std::max)(requested, state.minimumHeight), 0);
        return result;
    }
    if (state.fontSize && message == TVM_SETITEMHEIGHT) {
        state.nativeHeight = static_cast<int>(wParam);
        if (state.nativeHeight >= 0)
            wParam = (std::max)(state.nativeHeight, state.minimumHeight);
        auto previous = DefSubclassProc(tree, message, wParam, lParam);
        if (state.nativeHeight < 0 && TreeView_GetItemHeight(tree) < state.minimumHeight)
            DefSubclassProc(tree, message, state.minimumHeight, lParam);
        return previous;
    }
    if (state.fontSize && message == WM_DPICHANGED_AFTERPARENT) {
        auto result = DefSubclassProc(tree, message, wParam, lParam);
        SendMessageW(tree, WM_SETFONT, reinterpret_cast<WPARAM>(state.nativeFont), TRUE);
        return result;
    }
    if (message == TVM_SETIMAGELIST && wParam == TVSIL_STATE && state.hidePins) {
        auto list = reinterpret_cast<HIMAGELIST>(lParam);
        // Detaching the shell's three-slot pin list also releases its layout
        // width. Keep Explorer's ownership and SETIMAGELIST return semantics.
        bool pins = list && !(GetWindowLongPtrW(tree, GWL_STYLE) & TVS_CHECKBOXES) &&
                    ImageList_GetImageCount(list) == 3;
        auto previous = std::exchange(state.originalPins, pins ? list : nullptr);
        auto replaced = DefSubclassProc(tree, message, wParam, pins ? 0 : lParam);
        return previous ? reinterpret_cast<LRESULT>(previous) : replaced;
    }
    if (state.rows.hover && (message == WM_MOUSEMOVE || message == WM_MOUSELEAVE)) {
        TVHITTESTINFO hit{};
        if (message == WM_MOUSEMOVE) {
            hit.pt = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            TreeView_HitTest(tree, &hit);
        }
        if (hit.hItem != state.hoveredRow) {
            state.hoveredRow = hit.hItem;
            if (hit.hItem) {
                TRACKMOUSEEVENT tracking{sizeof(tracking), TME_LEAVE, tree, 0};
                TrackMouseEvent(&tracking);
            }
            InvalidateRect(tree, nullptr, FALSE);
        }
    }
    if (message == WM_PAINT && state.rows.Any()) {
        // TreeView can invalidate just the label when selection changes.
        RECT dirty{}, client{};
        if (GetUpdateRect(tree, &dirty, FALSE) && GetClientRect(tree, &client)) {
            dirty.left = client.left;
            dirty.right = client.right;
            InvalidateRect(tree, &dirty, FALSE);
        }
    }
    if (state.interaction.suppressProvisionalArrows &&
        (message == WM_PAINT || message == WM_PRINTCLIENT)) {
        const bool previous = std::exchange(state.painting, true);
        const auto result = DefSubclassProc(tree, message, wParam, lParam);
        if (State(tree) == &state) state.painting = previous;
        return result;
    }
    if (message == WM_NCCALCSIZE && state.hideScrollBar &&
        (GetWindowLongPtrW(tree, GWL_STYLE) & WS_VSCROLL)) {
        // Both forms of WM_NCCALCSIZE start with the proposed window rect.
        // Keep the native scroll range, but give the scrollbar strip to the
        // client. The opposite edge supplies the tree's normal border width.
        auto* client = reinterpret_cast<RECT*>(lParam);
        const RECT window = *client;
        DefSubclassProc(tree, message, wParam, lParam);
        const LONG border = (std::min)(client->left - window.left,
                                       window.right - client->right);
        client->left = window.left + border;
        client->right = window.right - border;
        return 0;
    }
    if (message == TVM_SHOWINFOTIP && state.hideItemTooltips) {
        return 0;
    }
    if (ChangesEntries(message)) {
        TreePaintGuard guard(tree, state);
        const bool nativeChange = !state.sorting && !g_layoutWrite;
        if (nativeChange && sort) {
            auto parent = reinterpret_cast<HTREEITEM>(lParam);
            if (message == TVM_SORTCHILDRENCB && lParam) {
                parent = reinterpret_cast<const TVSORTCB*>(lParam)->hParent;
            }
            if (parent || message == TVM_SORTCHILDREN) {
                state.nativeOrder.erase(parent ? parent : TVI_ROOT);
            }
        }
        const auto result = DispatchTreeChange(tree, state, message, wParam, lParam);
        if (state.interaction.reuseIcons && result && message == TVM_SETITEMW &&
            lParam && !g_layoutWrite) {
            RememberIcons(tree, *reinterpret_cast<const TVITEMW*>(lParam));
        }
        // A delayed sort can scroll the caret into view without WM_PAINT.
        if (sort && !state.redrawSuspended) {
            RestorePaneScroll(tree, state);
        }
        if (nativeChange && result && !GetPropW(tree, kPendingProperty)) {
            const auto settings = CurrentSettings();
            if (settings && (settings->HasEntryRules() || settings->HasDividerRules()) &&
                AffectsCustomizedEntries(tree, message, lParam, result)) {
                QueueUpdate(tree);
            }
        }
        return result;
    }
    const bool detach = message == g_applyMessage && wParam == kDetachTree;
    if (message == WM_NCDESTROY || detach) {
        const bool restoreEntries = detach && state.filteredEntries;
        if (detach) {
            ApplySettings(tree, Settings{});
            if (state.repaintDeferred) InvalidateRect(tree, nullptr, TRUE);
        }
        {
            std::lock_guard lock(g_trackingMutex);
            g_trackedTrees.erase(tree);
        }
        RemovePropW(tree, kPaneState);
        if (state.updateWatchdog) KillTimer(tree, kUpdateWatchdogTimer);
        EndProvisionalArrowDelay(tree, state);
        RemoveWindowSubclass(GetParent(tree), TrackNamespace, reinterpret_cast<UINT_PTR>(tree));
        RemoveWindowSubclass(tree, TrackTree, id);
        if (state.originalPins) {
            TreeView_SetImageList(tree, state.originalPins, TVSIL_STATE);
        }
        HFONT sizedFont = state.sizedFont;
        delete &state;
        if (message == WM_NCDESTROY) {
            auto result = DefSubclassProc(tree, message, wParam, lParam);
            if (sizedFont) DeleteObject(sizedFont);
            return result;
        }
        if (detach) {
            if (restoreEntries) RefreshNavigationTree(tree);
            return 0;
        }
    } else if (message == TVM_DELETEITEM) {
        auto item = reinterpret_cast<HTREEITEM>(lParam);
        if (item == TVI_ROOT || !item) {
            state.nativeOrder.clear();
            state.compactPadding.clear();
            state.movedDividers.clear();
        } else {
            std::erase_if(state.movedDividers, [&](const auto& moved) {
                for (auto node = moved.first; node; node = RelatedItem(tree, TVGN_PARENT, node)) {
                    if (node == item) return true;
                }
                return false;
            });
            state.nativeOrder.erase(item);
            for (auto& [parent, order] : state.nativeOrder) {
                std::erase(order, item);
            }
            std::erase_if(state.compactPadding, [&](const auto& saved) {
                for (auto node = saved.first; node; node = RelatedItem(tree, TVGN_PARENT, node)) {
                    if (node == item) return true;
                }
                return false;
            });
        }
    }
    return DefSubclassProc(tree, message, wParam, lParam);
}

PaneState* EnsureState(HWND tree) {
    if (auto* existing = State(tree)) {
        return existing;
    }
    std::lock_guard lock(g_trackingMutex);
    if (g_unloading) {
        return nullptr;
    }
    auto state = std::make_unique<PaneState>();
    if (!SetPropW(tree, kPaneState, state.get())) {
        return nullptr;
    }
    if (!SetWindowSubclass(tree, TrackTree, 1, reinterpret_cast<DWORD_PTR>(state.get()))) {
        RemovePropW(tree, kPaneState);
        return nullptr;
    }
    g_trackedTrees.insert(tree);
    return state.release();
}

void ApplyInteraction(HWND tree, PaneState& state, const PaneInteraction& interaction) {
    const auto previous = std::exchange(state.interaction, interaction);
    if (!interaction.startAtTop) state.keepTopUntil = 0;
    if (!interaction.rememberScroll) {
        state.manualScroll = -1;
        state.restoreManualScroll = false;
        state.revealCaretOnRedraw = false;
    }
    if (previous.suppressProvisionalArrows != interaction.suppressProvisionalArrows) {
        EndProvisionalArrowDelay(tree, state);
        state.provisionalArrowsUntil = 0;
        InvalidateRect(tree, nullptr, FALSE);
    }
    HWND parent = GetParent(tree);
    const auto id = reinterpret_cast<UINT_PTR>(tree);
    if (interaction.reuseIcons || interaction.suppressProvisionalArrows) {
        SetWindowSubclass(parent, TrackNamespace, id, 0);
    } else if (previous.reuseIcons || previous.suppressProvisionalArrows) {
        RemoveWindowSubclass(parent, TrackNamespace, id);
    }
    if (interaction.reuseIcons && !previous.reuseIcons) RememberVisibleIcons(tree);
}

void ApplySettings(HWND tree, const Settings& settings) {
    auto* state = State(tree);
    if (!state && settings.HasCustomization()) {
        state = EnsureState(tree);
    }
    if (!state) {
        return;
    }
    TreePaintGuard guard(tree, *state);
    ApplyInteraction(tree, *state, settings.interaction);
    state->customizeLayout = settings.HasEntryRules() || settings.HasDividerRules();
    std::erase_if(state->movedDividers, [&](auto& entry) {
        if ((entry.second.preset & settings.presetMask) ||
            std::ranges::any_of(settings.hidden, [&](const Rule& rule) {
                return Matches(entry.second.source, rule);
            })) return false;
        RestoreMovedPadding(tree, entry.first, entry.second);
        return true;
    });
    if (settings.HasHideRules()) ApplyFilters(tree, settings, *state);
    UpdateTooltip(tree, *state, settings.hideItemTooltips);
    SetPaneFontSize(tree, *state, settings.fontSize);
    if (state->hidePins != settings.hidePins) {
        auto original = state->originalPins ? std::exchange(state->originalPins, nullptr)
                                            : TreeView_GetImageList(tree, TVSIL_STATE);
        state->hidePins = settings.hidePins;
        TreeView_SetImageList(tree, original, TVSIL_STATE);
        InvalidateRect(tree, nullptr, TRUE);
    }
    if (state->rows != settings.rows) {
        state->rows = settings.rows;
        state->hoveredRow = nullptr;
        InvalidateRect(tree, nullptr, TRUE);
    }
    if (state->hideScrollBar != settings.hideScrollBar) {
        state->hideScrollBar = settings.hideScrollBar;
        SetWindowPos(tree, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE |
                     SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
        RedrawWindow(tree, nullptr, nullptr, RDW_INVALIDATE | RDW_FRAME);
    }
    if (settings.HasOrderRules() || !state->nativeOrder.empty()) {
        ReorderSiblings(tree, TVI_ROOT, settings, *state);
        if (!settings.HasOrderRules()) {
            state->nativeOrder.clear();
        }
    }
    UpdateDividerSpacing(tree, *state, settings);
}

PCWSTR PendingProperty(bool refresh) {
    return refresh ? kPendingRefreshProperty : kPendingProperty;
}

// This helper is used both by the GUI thread and during settings reload.
void QueueUpdate(HWND tree, bool refresh) {
    DWORD processId = 0;
    GetWindowThreadProcessId(tree, &processId);
    // A regular pending update must not swallow a request to rebuild.
    PCWSTR property = PendingProperty(refresh);
    if (processId != GetCurrentProcessId() || !IsNavigationTree(tree) ||
        GetPropW(tree, property)) {
        return;
    }

    // Let synchronous Explorer operations finish before applying entry rules
    // on the thread that owns the tree.
    HANDLE marker = reinterpret_cast<HANDLE>(1);
    if (SetPropW(tree, property, marker) &&
        !PostMessageW(tree, g_applyMessage,
                      refresh ? kRefreshBeforeUpdate : 0, 0)) {
        RemovePropW(tree, property);
    }
}

bool ChangesEntries(UINT message) {
    switch (message) {
        case TVM_INSERTITEMW:
        case TVM_INSERTITEMA:
        case TVM_SETITEMW:
        case TVM_SETITEMA:
        case TVM_SORTCHILDREN:
        case TVM_SORTCHILDRENCB:
            return true;
        default:
            return false;
    }
}

bool IsCustomizedGroup(HWND tree, HTREEITEM parent) {
    return !parent || parent == TVI_ROOT ||
           (!RelatedItem(tree, TVGN_PARENT, parent) &&
            ClassifyRoot(tree, parent, ItemLabel(tree, parent)) == RootKind::Container);
}

bool AffectsCustomizedEntries(HWND tree,
                              UINT message,
                              LPARAM data,
                              LRESULT result) {
    if (GetPropW(tree, kPendingProperty) || !IsNavigationTree(tree)) {
        return false;
    }

    // Avoid querying item handles across threads. A text or order change
    // from another thread can still be handled by the pane's owner.
    const bool onOwnerThread =
        GetWindowThreadProcessId(tree, nullptr) == GetCurrentThreadId();
    auto isCustomizedItem = [&](HTREEITEM item) {
        return !onOwnerThread ||
               IsCustomizedGroup(tree, RelatedItem(tree, TVGN_PARENT, item));
    };
    auto isCustomizedParent = [&](HTREEITEM parent) {
        return !onOwnerThread || IsCustomizedGroup(tree, parent);
    };

    switch (message) {
        case TVM_INSERTITEMW:
        case TVM_INSERTITEMA:
            return isCustomizedItem(reinterpret_cast<HTREEITEM>(result));
        case TVM_SETITEMW: {
            const auto* update = reinterpret_cast<const TVITEMW*>(data);
            return update && (update->mask & (TVIF_TEXT | TVIF_INTEGRAL | kItemPadding)) &&
                   isCustomizedItem(update->hItem);
        }
        case TVM_SETITEMA: {
            const auto* update = reinterpret_cast<const TVITEMA*>(data);
            return update && (update->mask & (TVIF_TEXT | TVIF_INTEGRAL | kItemPadding)) &&
                   isCustomizedItem(update->hItem);
        }
        case TVM_SORTCHILDREN:
            return isCustomizedParent(reinterpret_cast<HTREEITEM>(data));
        case TVM_SORTCHILDRENCB: {
            const auto* sort = reinterpret_cast<const TVSORTCB*>(data);
            return sort && isCustomizedParent(sort->hParent);
        }
        default:
            return false;
    }
}

std::shared_ptr<const Settings> CurrentSettings() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings;
}

COLORREF Blend(COLORREF background, COLORREF ink, int percent) {
    auto mix = [percent](int a, int b) { return (a * (100 - percent) + b * percent + 50) / 100; };
    return RGB(mix(GetRValue(background), GetRValue(ink)),
               mix(GetGValue(background), GetGValue(ink)),
               mix(GetBValue(background), GetBValue(ink)));
}

// DIB pixels use 0xAARRGGBB. Infer coverage from a foreground sample
// with the same color direction relative to the native background.
int ForegroundCoverage(DWORD pixel, DWORD background, DWORD foreground) {
    int scale = 0, projection = 0, distance = 0;
    for (unsigned shift : {0u, 8u, 16u}) {
        int base = (background >> shift) & 255;
        int ink = int((foreground >> shift) & 255) - base;
        int value = int((pixel >> shift) & 255) - base;
        scale += ink * ink;
        projection += ink * value;
        distance += value * value;
    }
    if (!scale || projection <= 0 || projection >= scale) return 255;
    // Account for ClearType channel offsets while rejecting a different hue.
    if (static_cast<std::int64_t>(projection) * projection * 5 <
        static_cast<std::int64_t>(scale) * distance * 4) return 255;
    return (projection * 255 + scale / 2) / scale;
}

DWORD UnmattePixel(DWORD pixel, DWORD background, int alpha) {
    if (pixel == background) return 0;
    // Make the smallest adjustment needed to keep every recovered component
    // inside the range representable by a premultiplied alpha channel.
    for (unsigned shift : {0u, 8u, 16u}) {
        const int base = (background >> shift) & 255;
        const int value = (pixel >> shift) & 255;
        if (value == base) continue;
        const int extent = value > base ? 255 - base : base;
        alpha = (std::max)(alpha, (std::abs(value - base) * 255 + extent - 1) / extent);
    }
    DWORD output = DWORD(alpha) << 24;
    for (unsigned shift : {0u, 8u, 16u}) {
        const int base = (background >> shift) & 255;
        const int value = (pixel >> shift) & 255;
        const int ink = std::clamp(value - (base * (255 - alpha) + 127) / 255, 0, alpha);
        output |= DWORD(ink) << shift;
    }
    return output;
}

// Save the native foreground before replacing the row background. Explorer
// positions the text, shell image and expander, including theme padding.
struct NativeRowForeground {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ previous = nullptr;
    RECT bounds{};

    void Capture(HDC source, const RECT& row, const RECT& label, LONG contentRight,
                 int contentHeight, COLORREF paneBackground, COLORREF textColor) {
        const int height = (std::min)(contentHeight, int(row.bottom - row.top));
        const int cy = (row.top + row.bottom) / 2;
        bounds = {row.left, cy - height / 2, (std::min)(contentRight, row.right), cy - height / 2 + height};
        const int sampleTop = (std::max)(row.top, bounds.top - 1);
        const int sampleBottom = (std::min)(row.bottom, bounds.bottom + 1);
        const int sampleHeight = sampleBottom - sampleTop;
        const int first = bounds.top - sampleTop;
        const int width = bounds.right - bounds.left;
        if (width <= 0 || height <= 0) return;

        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), width, -sampleHeight, 1, 32, BI_RGB};
        dc = CreateCompatibleDC(source);
        if (!dc) return;
        void* bits = nullptr;
        bitmap = CreateDIBSection(source, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!bitmap) return;
        previous = SelectObject(dc, bitmap);
        if (!BitBlt(dc, 0, 0, width, sampleHeight, source, bounds.left, sampleTop, SRCCOPY)) return;
        GdiFlush();
        auto pixels = static_cast<DWORD*>(bits);
        auto toDib = [](COLORREF color) {
            return RGB(GetBValue(color), GetGValue(color), GetRValue(color));
        };
        const DWORD pane = toDib(paneBackground);
        const DWORD text = toDib(textColor);
        const std::vector<DWORD> native(pixels, pixels + size_t(width) * sampleHeight);
        for (int y = 0; y < height; ++y) {
            DWORD* line = pixels + (y + first) * width;
            const DWORD* sourceLine = native.data() + (y + first) * width;
            // Sample the empty band above or below the native artwork at
            // the same x. The indent and icon may have different backdrops.
            const DWORD* blank = first ? native.data() :
                (sampleBottom > bounds.bottom ? native.data() + (sampleHeight - 1) * width : nullptr);
            const DWORD gutter = sourceLine[width - 1] & 0xFFFFFF;
            for (int x = 0; x < width; ++x) {
                const DWORD rgb = sourceLine[x] & 0xFFFFFF;
                const DWORD background = blank ? blank[x] & 0xFFFFFF : gutter;
                if (rgb == background || (!blank && rgb == pane)) {
                    line[x] = 0;
                    continue;
                }
                int alpha = 255;
                if (bounds.left + x >= label.left && textColor != CLR_INVALID) {
                    alpha = ForegroundCoverage(rgb, background, text);
                } else {
                    // Shell icons and expanders can have several ink colors.
                    // Compare their edges with stronger nearby samples of
                    // the same hue against the same native backdrop.
                    bool touchesBackground = false;
                    int nearbyAlpha = 255;
                    for (int dy = -1; dy <= 1; ++dy) {
                        const int yy = y + first + dy;
                        if (yy < 0 || yy >= sampleHeight) continue;
                        for (int dx = -1; dx <= 1; ++dx) {
                            const int xx = x + dx;
                            if (xx < 0 || xx >= width ||
                                (blank && (blank[xx] & 0xFFFFFF) != background)) continue;
                            const DWORD sample = native[yy * width + xx] & 0xFFFFFF;
                            touchesBackground |= sample == background;
                            nearbyAlpha = (std::min)(nearbyAlpha,
                                ForegroundCoverage(rgb, background, sample));
                        }
                    }
                    if (touchesBackground) alpha = nearbyAlpha;
                }
                line[x] = UnmattePixel(rgb, background, alpha);
            }
        }
        sourceY = first;
        ready = true;
    }

    void Draw(HDC target) const {
        if (!ready) return;
        int w = bounds.right - bounds.left, h = bounds.bottom - bounds.top;
        AlphaBlend(target, bounds.left, bounds.top, w, h, dc, 0, sourceY, w, h,
                   {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA});
    }

    ~NativeRowForeground() {
        if (previous) SelectObject(dc, previous);
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
    }
    int sourceY = 0;
    bool ready = false;
};

void PaintNavigationRow(HWND tree, const PaneState& state, NMTVCUSTOMDRAW& cd) {
    auto& draw = cd.nmcd;
    auto item = reinterpret_cast<HTREEITEM>(draw.dwItemSpec);
    RECT label{}, client{};
    if (!TreeView_GetItemRect(tree, item, &label, TRUE) || !GetClientRect(tree, &client)) return;
    int height = TreeView_GetItemHeight(tree);
    if (height <= 0) return;
    RECT row{client.left, (std::max)(label.top, label.bottom - height), client.right, label.bottom};
    bool selected = item == TreeView_GetSelection(tree);
    bool hovered = item == state.hoveredRow || (draw.uItemState & CDIS_HOT);
    bool highlight = (selected && state.rows.selection) || (hovered && state.rows.hover);
    bool stripe = state.rows.stripes && ((GetScrollPos(tree, SB_VERT) + row.top / height) & 1);
    const bool nativeSurface = (!highlight && (!stripe || selected || hovered)) ||
                               (draw.uItemState & (CDIS_DISABLED | CDIS_DROPHILITED));
    HDC dc = draw.hdc;
    int saved = SaveDC(dc);
    if (!saved) return;
    IntersectClipRect(dc, row.left, row.top, row.right, row.bottom);
    const int dpi = GetDpiForWindow(tree);
    const int pad = MulDiv(3, dpi, 96);
    RECT fill = row;
    InflateRect(&fill, -pad, -MulDiv(1, dpi, 96));

    // The pin column belongs to the pane, even on rows without a pin.
    auto states = TreeView_GetImageList(tree, TVSIL_STATE);
    int pinWidth = 0, pinHeight = 0;
    int pin = 0;
    if (!state.hidePins) {
        if (states && ImageList_GetIconSize(states, &pinWidth, &pinHeight)) {
            pin = TreeView_GetItemState(tree, item, TVIS_STATEIMAGEMASK) >> 12;
        } else {
            pinWidth = MulDiv(16, dpi, 96);
        }
        fill.right -= pinWidth + pad;
    }
    const LONG textRight = (std::max)(row.left, fill.right - pad);
    const int cy = (row.top + row.bottom) / 2;
    auto drawPin = [&] {
        if (pin) ImageList_Draw(states, pin, dc, row.right - pad - pinWidth,
                                cy - pinHeight / 2, ILD_TRANSPARENT);
    };
    auto brush = static_cast<HBRUSH>(GetStockObject(DC_BRUSH));
    SetDCBrushColor(dc, state.rowBackground);
    if (nativeSurface) {
        // Native and styled rows share one text column. The pin is painted
        // separately in the gutter, outside the highlight.
        RECT gutter{textRight, row.top, row.right, row.bottom};
        FillRect(dc, &gutter, brush);
        drawPin();
        RestoreDC(dc, saved);
        return;
    }
    int w = 0, h = 0;
    auto icons = TreeView_GetImageList(tree, TVSIL_NORMAL);
    if (icons) ImageList_GetIconSize(icons, &w, &h);
    TEXTMETRICW metrics{};
    GetTextMetricsW(dc, &metrics);
    const int contentHeight = (std::max)({h, static_cast<int>(metrics.tmHeight) + 2,
                                          state.sizedFont ? state.minimumHeight - 2 : 0,
                                          MulDiv(16, dpi, 96)});
    NativeRowForeground native;
    const COLORREF textColor = cd.clrText == CLR_DEFAULT ? GetTextColor(dc) : cd.clrText;
    native.Capture(dc, row, label, (std::min)(label.right, textRight),
                   contentHeight, state.rowBackground, textColor);
    if (!native.ready && textRight > row.left) {
        RestoreDC(dc, saved);
        return;
    }
    COLORREF base = state.rowBackground;
    SetDCBrushColor(dc, base);
    FillRect(dc, &row, brush);
    if (stripe) base = Blend(base, GetGValue(base) < 128 ? RGB(255,255,255) : 0, 4);
    if (highlight) {
        bool hot = hovered && state.rows.hover;
        base = Blend(base, state.accent, selected && state.rows.selection ? (hot ? 100 : 60) : 50);
    }
    int diameter = MulDiv(16, dpi, 96);
    SetDCBrushColor(dc, base);
    SelectObject(dc, brush);
    SelectObject(dc, GetStockObject(NULL_PEN));
    if (!IsRectEmpty(&fill)) RoundRect(dc, fill.left, fill.top, fill.right, fill.bottom, diameter, diameter);

    native.Draw(dc);
    drawPin();
    RestoreDC(dc, saved);
}
LRESULT WINAPI NamespaceCustomDrawHook(void* control, NMCUSTOMDRAW* draw) {
    HWND tree = draw->hdr.hwndFrom;
    HWND previous = std::exchange(g_customDrawTree, tree);
    auto* state = State(tree);
    bool styled = state && (state->rows.Any() || state->hidePins);
    if (styled && draw->dwDrawStage == CDDS_PREPAINT) {
        HIGHCONTRASTW contrast{sizeof(contrast)};
        state->paintStyledRows = SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast),
                &contrast, 0) && !(contrast.dwFlags & HCF_HIGHCONTRASTON);
        if (state->paintStyledRows) {
            COLORREF base = TreeView_GetBkColor(tree);
            if (base == CLR_NONE || base == CLR_DEFAULT) {
                RECT clip{};
                if (GetClipBox(draw->hdc, &clip) > NULLREGION)
                    base = GetPixel(draw->hdc, clip.left, clip.top);
            }
            if (base != CLR_INVALID && base != CLR_DEFAULT) state->rowBackground = base;
            if (state->rowBackground == CLR_INVALID) state->rowBackground = GetSysColor(COLOR_WINDOW);
            DWORD argb;
            BOOL opaque;
            state->accent = SUCCEEDED(DwmGetColorizationColor(&argb, &opaque)) && (argb >> 24)
                ? RGB((argb >> 16) & 255, (argb >> 8) & 255, argb & 255)
                : GetSysColor(COLOR_HIGHLIGHT);
        }
    }
    LRESULT result = g_namespaceCustomDraw(control, draw);
    if (styled && state->paintStyledRows) {
        if (draw->dwDrawStage == CDDS_PREPAINT) result |= CDRF_NOTIFYITEMDRAW;
        if (draw->dwDrawStage == CDDS_ITEMPREPAINT) result |= CDRF_NOTIFYPOSTPAINT;
        if (draw->dwDrawStage == CDDS_ITEMPOSTPAINT)
            PaintNavigationRow(tree, *state, *reinterpret_cast<NMTVCUSTOMDRAW*>(draw));
    }
    if (state && g_namespaceDrawDivider) {
        auto item = reinterpret_cast<HTREEITEM>(draw->dwItemSpec);
        auto moved = state->movedDividers.find(item);
        if (moved != state->movedDividers.end() && moved->second.addedPadding) {
            if (draw->dwDrawStage == CDDS_ITEMPREPAINT) result |= CDRF_NOTIFYPOSTPAINT;
            if (draw->dwDrawStage == CDDS_ITEMPOSTPAINT) {
                g_namespaceDrawDivider(control, draw->hdc, item);
            }
        }
    }
    g_customDrawTree = previous;
    return result;
}

bool HasDividerPadding(HWND tree, HTREEITEM item) {
    if (auto* state = State(tree); state && (state->compactPadding.contains(item) || state->movedDividers.contains(item))) {
        return true;
    }
    TVITEMEXW layout{};
    return ReadLayout(tree, item, layout) && IsDividerLayout(layout);
}

bool HideDividerByPosition(HWND tree, HTREEITEM item, const Settings& settings) {
    if (!settings.hideFirstDivider && !settings.hideSecondDivider) {
        return false;
    }

    // Start at the actual divider being drawn and count earlier divider
    // rows regardless of scroll position or which lines the mod suppressed.
    unsigned position = 1;
    for (auto previous = RelatedItem(tree, TVGN_PREVIOUSVISIBLE, item); previous;
         previous = RelatedItem(tree, TVGN_PREVIOUSVISIBLE, previous)) {
        if (HasDividerPadding(tree, previous) && ++position > 2) {
            return false;
        }
    }
    return position == 1 ? settings.hideFirstDivider : settings.hideSecondDivider;
}

void WINAPI NamespaceDrawDividerHook(void* control, HDC dc, HTREEITEM item) {
    const auto settings = CurrentSettings();
    HWND tree = g_customDrawTree;
    if (tree && IsNavigationTree(tree)) {
        if (auto* state = State(tree); state && state->compactPadding.contains(item)) {
            return;
        }
    }
    if (settings && settings->HasDividerRules() && IsNavigationTree(tree)) {
        if (HideDividerByPosition(tree, item, *settings)) {
            return;
        }
        if (!settings->dividers.empty()) {
            const std::wstring label = ItemLabel(tree, item);
            if (!label.empty() &&
                std::ranges::any_of(settings->dividers, [&](Text name) {
                    return EqualText(label, name);
                })) {
                return;
            }
        }
    }
    g_namespaceDrawDivider(control, dc, item);
}

void EnsureNamespaceHooks(const Settings& settings, bool applyImmediately) {
    if (g_triedNamespaceHooks ||
        !(settings.rows.Any() || settings.hidePins || settings.HasDividerRules() ||
          settings.HasEntryRules() || settings.interaction.reuseIcons)) {
        return;
    }
    g_triedNamespaceHooks = true;
    g_explorerFrame = LoadLibraryExW(L"ExplorerFrame.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_explorerFrame) {
        Wh_Log(L"ExplorerFrame.dll is unavailable for navigation pane customization");
        return;
    }

    // Windhawk caches the symbol set for the module as a whole.
    const WindhawkUtils::SYMBOL_HOOK explorerFrameDllHooks[] = {
        {{L"private: __int64 __cdecl CNscTree::_OnCDNotify("
          L"struct tagNMCUSTOMDRAWINFO *)"},
         &g_namespaceCustomDraw, NamespaceCustomDrawHook, true},
        {{L"private: void __cdecl CNscTree::DrawDivider("
          L"struct HDC__ *,struct _TREEITEM *)"},
         &g_namespaceDrawDivider, NamespaceDrawDividerHook, true},
        {{L"private: struct _ITEMIDLIST_ABSOLUTE * __cdecl "
          L"CNscTree::_GetFullIDList(struct HWND__ *,struct _TREEITEM *)"},
         &g_fullIdList, nullptr, true},
        {{L"private: virtual __int64 __cdecl CNscTree::v_WndProc("
          L"struct HWND__ *,unsigned int,unsigned __int64,__int64)"},
         &g_namespaceWndProc, NamespaceWndProcHook, true},
        {{L"private: long __cdecl CNscTree::_Refresh(void)"},
         &g_namespaceRefresh, nullptr, true},
    };
    const bool hooksReady = WindhawkUtils::HookSymbols(
        g_explorerFrame, explorerFrameDllHooks, std::size(explorerFrameDllHooks));
    if ((applyImmediately && !Wh_ApplyHookOperations()) || !hooksReady) {
        Wh_Log(L"Explorer namespace hooks are unavailable");
    }
}

LRESULT WINAPI SendMessageHook(HWND hwnd,
                               UINT message,
                               WPARAM wParam,
                               LPARAM lParam) {
    LRESULT result = g_sendMessage(hwnd, message, wParam, lParam);
    if (result && ChangesEntries(message)) {
        DWORD lastError = GetLastError();
        const auto settings = CurrentSettings();
        if (settings && !State(hwnd) &&
            AffectsCustomizedEntries(hwnd, message, lParam, result)) {
            // Only arm a newly created tree. Reapplying settings, refreshing
            // an existing tab or switching back to it must retain its position.
            const auto& interaction = settings->interaction;
            if ((interaction.startAtTop || interaction.reuseIcons ||
                 interaction.suppressProvisionalArrows) && message == TVM_INSERTITEMW &&
                GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId() &&
                TreeView_GetCount(hwnd) == 1) {
                if (auto* state = EnsureState(hwnd)) {
                    if (interaction.startAtTop) state->keepTopUntil = kAwaitingFirstRow;
                    ApplyInteraction(hwnd, *state, interaction);
                }
            }
            QueueUpdate(hwnd);
        }
        SetLastError(lastError);
    }
    return result;
}

bool ApplyQueuedUpdate(HWND tree, bool refresh) {
    if (GetWindowThreadProcessId(tree, nullptr) != GetCurrentThreadId() ||
        !RemovePropW(tree, PendingProperty(refresh))) {
        return false;
    }
    if (IsNavigationTree(tree)) {
        if (const auto settings = CurrentSettings()) {
            if (refresh && State(tree) && State(tree)->filteredEntries && RefreshNavigationTree(tree)) {
                if (auto* state = State(tree)) state->filteredEntries = false;
            }
            ApplySettings(tree, *settings);
        } else if (State(tree)) {
            SendMessageW(tree, g_applyMessage, kDetachTree, 0);
        }
    }
    return true;
}

LRESULT WINAPI DispatchMessageHook(const MSG* message) {
    if (message && message->hwnd && message->message == g_applyMessage) {
        DWORD lastError = GetLastError();
        bool applied = ApplyQueuedUpdate(message->hwnd,
                                         message->wParam == kRefreshBeforeUpdate);
        SetLastError(lastError);
        if (applied) {
            return 0;
        }
    }
    return g_dispatchMessage(message);
}

enum class WindowUpdate { Apply, Refresh, Redraw, ClearPending };

void UpdateOpenWindows(WindowUpdate update) {
    EnumWindows(
        [](HWND window, LPARAM update) -> BOOL {
            DWORD processId = 0;
            GetWindowThreadProcessId(window, &processId);
            if (processId == GetCurrentProcessId() &&
                HasClass(window, L"CabinetWClass")) {
                EnumChildWindows(
                    window,
                    [](HWND child, LPARAM update) -> BOOL {
                        const auto action = static_cast<WindowUpdate>(update);
                        if (action == WindowUpdate::ClearPending) {
                            RemovePropW(child, kPendingProperty);
                            RemovePropW(child, kPendingRefreshProperty);
                        } else if (action == WindowUpdate::Redraw) {
                            if (IsNavigationTree(child)) {
                                InvalidateRect(child, nullptr, TRUE);
                            }
                        } else {
                            QueueUpdate(child, action == WindowUpdate::Refresh);
                        }
                        return TRUE;
                    },
                    update);
            }
            return TRUE;
        },
        static_cast<LPARAM>(update));
}

}  // namespace

BOOL Wh_ModInit() {
    g_applyMessage = RegisterWindowMessageW(kRequestName);
    if (!g_applyMessage ||
        !WindhawkUtils::SetFunctionHook(SendMessageW, SendMessageHook,
                                       &g_sendMessage) ||
        !WindhawkUtils::SetFunctionHook(DispatchMessageW, DispatchMessageHook,
                                       &g_dispatchMessage)) {
        return FALSE;
    }

    auto settings = ReadSettings();
    if (settings) EnsureNamespaceHooks(*settings, false);
    std::lock_guard lock(g_settingsMutex);
    g_settings = std::move(settings);
    return TRUE;
}

void Wh_ModAfterInit() {
    if (const auto settings = CurrentSettings()) {
        UpdateOpenWindows(WindowUpdate::Apply);
        if (settings->HasDividerRules()) {
            UpdateOpenWindows(WindowUpdate::Redraw);
        }
    }
}

void Wh_ModSettingsChanged() {
    auto settings = ReadSettings();
    if (settings) EnsureNamespaceHooks(*settings, true);
    std::shared_ptr<const Settings> previous;
    {
        std::lock_guard lock(g_settingsMutex);
        previous = std::exchange(g_settings, settings);
    }
    const Settings empty{};
    const Settings& before = previous ? *previous : empty;
    const Settings& after = settings ? *settings : empty;
    if (HideRulesRemoved(before, settings.get())) {
        UpdateOpenWindows(WindowUpdate::Refresh);
    } else if ((after.HasEntryRules() || before.HasOrderRules()) &&
               (before.hidden != after.hidden || before.presetMask != after.presetMask ||
                before.order != after.order ||
                before.positions != after.positions)) {
        UpdateOpenWindows(WindowUpdate::Apply);
    }
    if (before.fontSize != after.fontSize || before.rows != after.rows || before.hidePins != after.hidePins || before.hideItemTooltips != after.hideItemTooltips ||
        before.hideScrollBar != after.hideScrollBar || before.interaction != after.interaction) {
        UpdateOpenWindows(WindowUpdate::Apply);
    }
    if (before.hideFirstDivider != after.hideFirstDivider ||
        before.hideSecondDivider != after.hideSecondDivider ||
        before.dividers != after.dividers) {
        UpdateOpenWindows(WindowUpdate::Apply);
        UpdateOpenWindows(WindowUpdate::Redraw);
    }
}

void Wh_ModBeforeUninit() {
    {
        std::lock_guard lock(g_settingsMutex);
        g_repaintOnUnload = g_settings && (g_settings->rows.Any() || g_settings->HasDividerRules());
        g_settings.reset();
    }
    std::vector<HWND> trees;
    {
        std::lock_guard lock(g_trackingMutex);
        g_unloading = true;
        trees.assign(g_trackedTrees.begin(), g_trackedTrees.end());
    }
    for (HWND tree : trees) {
        DWORD pid = 0;
        GetWindowThreadProcessId(tree, &pid);
        if (pid == GetCurrentProcessId()) {
            SendMessageW(tree, g_applyMessage, kDetachTree, 0);
        }
    }
}

void Wh_ModUninit() {
    UpdateOpenWindows(WindowUpdate::ClearPending);
    if (g_repaintOnUnload) {
        UpdateOpenWindows(WindowUpdate::Redraw);
    }
    if (g_explorerFrame) {
        FreeLibrary(g_explorerFrame);
    }
}
