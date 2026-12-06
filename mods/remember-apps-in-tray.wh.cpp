// ==WindhawkMod==
// @id                  remember-apps-in-tray
// @name                Remember Apps in Tray
// @description         Send windows to the tray with a right-click and remember rules for selected apps.
// @version             1.5.1
// @author              RoccoZero
// @github              https://github.com/RoccoZero
// @include             windhawk.exe
// @include             windhawk-mod.exe
// @include             windhawk-mod-elevated.exe
// @compilerOptions     -ldwmapi -lshell32 -lole32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Remember Apps in Tray

[Watch the English demo (MP4)](https://raw.githubusercontent.com/RoccoZero/Windhawk/main/docs/remember-apps-in-tray/remember-apps-in-tray-demo.mp4)

![Remember Apps in Tray settings showing Normal and Graphical mode rules](https://raw.githubusercontent.com/RoccoZero/Windhawk/main/docs/remember-apps-in-tray/settings-en.png)

### Window shortcuts

| Action | Result |
| --- | --- |
| Right-click Minimize | Send this window to the tray once. |
| Right-click Close | Remember the window and send it to the tray. Windhawk 2.0 adds a rule in Settings. Windhawk 1.7.3 stores it locally. |
| Right-click Maximize | Toggle always-on-top. If the window is active and PowerToys Always On Top is available, the mod uses it. |
| Left-click the tray icon | Hide or restore the window. |
| Right-click the tray icon | Choose Hide or Restore, or close the app with its usual save prompts. Use **Forget this rule** to remove a locally saved rule. |

### Choose a rule mode

**Normal mode** uses Windows caption buttons. Start here for apps such as
Notepad++ and for browser windows with standard controls. Right-clicking Close
saves the executable name. For browsers it adds an exact window-title pattern
so other browser windows can stay on the taskbar.

**Graphical mode** is for custom title bars. It can detect buttons by their
position in the window's upper corner. Append a size such as `w55h50` when the
click zones need adjustment. The size describes one button at 100% display scaling.
If both types of rule match the same window, the graphical rule controls the
caption buttons.

Add one rule per row and save the settings.

| Rule | Windows it matches |
| --- | --- |
| `notepad++.exe` | All eligible Notepad++ windows. |
| `WhatsApp Web` | Browser windows whose titles contain “WhatsApp Web”. |
| `thunderbird.exe Write` | Thunderbird windows whose titles contain “Write”. |
| `notepad++.exe regex:^Daily Notes` | Notepad++ windows whose titles start with “Daily Notes”. |
| `msedge.exe regex:^Outlook$` | Edge windows whose title is exactly “Outlook”. |
| `"Example App.exe" Report` | Windows with “Report” in the title from an executable with spaces in its name. |
| `Obsidian.exe w55h50` | An Obsidian graphical rule with a 55×50 button area at 100% scaling. |

Plain text matches part of the actual window title, ignoring case.
`regex:` uses case-sensitive ECMAScript regular expressions. Use `^…$` for
an exact title or `^(Mail|Calendar)$` to match either of two titles.

### Make it work the way you want

- **Keep a messenger in the tray.** Add its executable or browser title and
  leave **Send to tray on Close** on. Clicking the window's Close button hides
  it. Alt+F4 and **Close** in the tray menu still close it.
- **Use Minimize for regular taskbar behavior.** Leave **Send to tray on
  Minimize** off and right-click Minimize whenever you want to hide a window.
  Turn the setting on to send matching windows to the tray on ordinary minimize.
- **Keep tray icons available.** **Keep tray icons visible** is on by default
  and shows icons for matching open windows. Turn it off to show only icons
  for windows hidden in the tray or removed from the taskbar.
- **Keep a utility off the taskbar.** Enable **Do not show on taskbar**.
  Matching windows retain their tray icons while open.
- **Start with a clear desktop.** Enable **Send open apps to the tray on
  startup** to hide matching windows that are open when the mod starts.
- **Peek at a window.** Enable **Bring visible windows to the foreground
  first**. The first tray click on a window behind another app brings it
  forward. The next click hides it.

### Как пользоваться

Нажмите **ПКМ по «Свернуть»**, чтобы один раз убрать окно в трей.
**ПКМ по «Закрыть»** запоминает окно и убирает его в трей.
**ПКМ по «Развернуть»** включает или выключает закрепление поверх других окон.
Щёлкните по значку в трее, чтобы скрыть или вернуть окно.

В настройках выберите **Правила обычного режима** для стандартных кнопок
Windows. Добавьте `notepad++.exe` для всех окон программы,
`WhatsApp Web` для заголовка браузера или `msedge.exe regex:^Outlook$`
для одного точного заголовка Edge.

Для приложений со своими кнопками заголовка используйте **Правила
графического режима**. Если зона кнопки не совпадает с её положением,
укажите размер одной кнопки при масштабе 100%, например `Obsidian.exe w55h50`.
Нажмите **Сохранить настройки**.

По умолчанию окно с правилом уходит в трей по кнопке «Закрыть». Обычный
левый клик по «Свернуть» можно настроить отдельно. Чтобы оставить значок
только в трее, включите **Не показывать на панели задач**.

### AutoHotkey v2

Run the script at the same privilege level as the mod host.

```ahk
DetectHiddenWindows true
host := WinExist("ahk_class WindhawkRememberAppsInTray")
target := WinExist("ahk_exe notepad++.exe")
if host && target
    PostMessage 0x8005, 0, target, host ; Hide, or use 1 to restore
```

### Compatibility

Supports Windhawk 1.7.3 and 2.0 on Windows 10 and 11. Windhawk 2.0 can use its
elevated tool host to manage windows running as administrator. For portable
Windhawk, start Windhawk as administrator to use that host.

Disabling the mod restores hidden windows. After a forced stop, enabling the
mod again can recover windows that were already hidden.

Inspired by [Trayy](https://github.com/alirezagsm/Trayy-Windows).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- rightClickMinimize: true
  $name: Right-click Minimize to send a window to the tray
  $name:ru: Правый клик по «Свернуть» отправляет окно в трей
  $description: Hides the window once, including windows without rules.
  $description:ru: Однократно скрывает окно, даже если для него нет правила.
- minimizeToTray: false
  $name: Send to tray on Minimize
  $name:ru: Отправлять в трей при сворачивании
  $description: Send windows that match a rule to the tray when minimized normally.
  $description:ru: Обычное сворачивание отправляет в трей только окна, подходящие под правило.
- closeToTray: true
  $name: Send to tray on Close
  $name:ru: Отправлять в трей при нажатии «Закрыть»
  $description: Clicking the title-bar Close button hides matching windows. Alt+F4 closes them normally.
  $description:ru: Кнопка «Закрыть» в заголовке скрывает окна, подходящие под правило. Alt+F4 закрывает их как обычно.
- keepIconsVisible: true
  $name: Keep tray icons visible
  $name:ru: Всегда показывать значки в трее
  $description: Show a tray icon for each matching open window. Click the icon to hide or restore the window.
  $description:ru: Показывает значок для каждого открытого окна с правилом. Щелчок по значку скрывает или возвращает окно.
- hideFromTaskbar: false
  $name: Do not show on taskbar
  $name:ru: Не показывать на панели задач
  $description: Remove matching windows from the taskbar even while they are visible and keep a tray icon for access.
  $description:ru: Убирает окна с правилом с панели задач, даже когда они видны. Открыть их можно через значок в трее.
- hideOnStartup: false
  $name: Send open apps to the tray on startup
  $name:ru: Отправлять открытые окна в трей при запуске мода
  $description: Hide open windows that match a rule once when the mod starts.
  $description:ru: При запуске мода однократно скрывает открытые окна, подходящие под правила.
- peekOnClick: false
  $name: Bring visible windows to the foreground first
  $name:ru: Сначала выводить открытое окно на передний план
  $description: If a visible window is behind another app, the first tray click brings it forward and the next click hides it.
  $description:ru: Если открытое окно перекрыто другим приложением, первый щелчок по значку поднимает его, а следующий скрывает.
- applicationRules: [""]
  $name: Normal mode rules
  $name:ru: Правила обычного режима
  $description: >-
    For standard Windows caption buttons. Add one rule per row, for example WhatsApp Web, notepad++.exe,
    thunderbird.exe Write, or msedge.exe regex:^Outlook$. Use quotes around executable names with spaces.
    On Windhawk 2.0, right-clicking Close can add a rule here.
  $description:ru: >-
    Для стандартных кнопок заголовка Windows. Одно правило на строку. Примеры: WhatsApp Web, notepad++.exe,
    thunderbird.exe Write или msedge.exe regex:^Outlook$. Имя файла с пробелами заключайте в кавычки.
    В Windhawk 2.0 сюда также добавляются правила по правому клику на «Закрыть».
- graphicalRules: [""]
  $name: Graphical mode rules
  $name:ru: Правила графического режима
  $description: >-
    For custom caption buttons. Use the same rule syntax as in normal mode. To adjust the click area, append
    the width and height of one button at 100% scaling, for example Obsidian.exe w55h50.
  $description:ru: >-
    Для приложений со своими кнопками заголовка. Формат правил тот же, что в обычном режиме.
    Чтобы уточнить зону нажатия, допишите ширину и высоту одной кнопки при масштабе 100%, например Obsidian.exe w55h50.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <windowsx.h>

#include <algorithm>
#include <array>
#include <iomanip>
#include <iterator>
#include <optional>
#include <regex>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

constexpr wchar_t kControllerClass[] = L"WindhawkRememberAppsInTray";
constexpr wchar_t kHiddenProperty[] = L"Windhawk.RememberAppsInTray.Hidden";
constexpr wchar_t kIconProperty[] = L"Windhawk.RememberAppsInTray.Icon";
constexpr wchar_t kRulesValue[] = L"Rules";
constexpr size_t kMaxRuleChars = 16000;
constexpr size_t kMaxRules = 64;
constexpr UINT kTrayMessage = WM_APP + 1;
constexpr UINT kGestureMessage = WM_APP + 2;
constexpr UINT kSettingsMessage = WM_APP + 3;
constexpr UINT kStopMessage = WM_APP + 4;
constexpr UINT kAutomationMessage = WM_APP + 5;
constexpr int kMaxCaptionButtonSize = 250;
constexpr UINT_PTR kMaintenanceTimer = 1;

bool EqualIgnoringCase(std::wstring_view left, std::wstring_view right) {
    return left.size() == right.size() &&
           (left.empty() || CompareStringOrdinal(left.data(), static_cast<int>(left.size()),
                                                 right.data(), static_cast<int>(right.size()), TRUE) == CSTR_EQUAL);
}

struct Rule {
    std::wstring path;
    std::wstring windowClass;
    std::wstring title;

    bool Matches(const Rule& window) const {
        return EqualIgnoringCase(path, window.path) && EqualIgnoringCase(windowClass, window.windowClass) &&
               (title.empty() || title == window.title);
    }

    bool operator==(const Rule& other) const {
        return Matches(other) && title == other.title;
    }
};

struct ApplicationRule {
    std::wstring executable;
    std::wstring title;
    std::optional<std::wregex> expression;
    std::optional<Rule> captured;
    bool graphical = false;
    SIZE buttonSize{};
};

enum class Action : WPARAM { Hide, Remember, CloseToTray, MinimizeToTray, ToggleTopmost };

struct Gesture {
    HWND hwnd = nullptr;
    DWORD thread = 0;
    LRESULT hit = HTNOWHERE;
    Action action = Action::Hide;
};

struct TrayWindow {
    HWND hwnd;
    UINT id;
    std::wstring title;
    bool observedHidden = false;
    bool restoreRequested = false;
    bool iconAdded = false;
    bool iconVisible = false;
    bool keepIconVisible = false;
    bool hideTaskbarButton = false;
    bool taskbarButtonHidden = false;
};

struct RuleSettingWrite {
    size_t index;
    std::wstring text;
};

struct PendingMinimize {
    HWND hwnd;
    DWORD thread;
    ULONGLONG deadline;
};

HWND g_controller;
HANDLE g_thread;
HANDLE g_started;
HHOOK g_mouseHook;
HWINEVENTHOOK g_minimizeHook;
UINT g_taskbarCreated;
UINT g_shellHookMessage;
ITaskbarList* g_taskbarList;
bool g_rightClickMinimize;
bool g_minimizeToTray;
bool g_closeToTray;
bool g_keepIconsVisible;
bool g_hideFromTaskbar;
bool g_peekOnClick;
bool g_hasGraphicalRules;
ULONGLONG g_startupHideAt;
ULONGLONG g_nextIconScan;
bool g_inMenu;
bool g_stopping;
UINT g_nextIconId = 1;
Gesture g_rightGesture;
Gesture g_leftGesture;
std::vector<Rule> g_rules;
std::vector<ApplicationRule> g_applicationRules;
std::array<std::wstring, kMaxRules> g_ruleSettings;
std::optional<RuleSettingWrite> g_legacyRewrite;
std::optional<RuleSettingWrite> g_pendingRuleSetting;
HANDLE g_settingsWriter;
std::optional<Rule> g_ruleBeingWritten;
bool g_publishRules;
std::vector<TrayWindow> g_windows;
std::vector<PendingMinimize> g_pendingMinimizes;

bool IsTopLevelApp(HWND hwnd) {
    if (!hwnd || hwnd == g_controller || !IsWindowVisible(hwnd) ||
        GetAncestor(hwnd, GA_ROOT) != hwnd || GetWindow(hwnd, GW_OWNER)) {
        return false;
    }

    LONG_PTR exStyle = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
    DWORD cloaked = 0;
    DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    return !(exStyle & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) && !cloaked;
}

bool HasNativeCaption(HWND hwnd) {
    constexpr LONG_PTR caption = WS_CAPTION | WS_SYSMENU;
    return (GetWindowLongPtrW(hwnd, GWL_STYLE) & caption) == caption;
}

Rule GetWindowIdentity(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return {};
    }

    wchar_t path[1024];
    DWORD length = ARRAYSIZE(path);
    BOOL found = QueryFullProcessImageNameW(process, 0, path, &length);
    CloseHandle(process);

    wchar_t windowClass[256];
    if (!found || !GetClassNameW(hwnd, windowClass, ARRAYSIZE(windowClass))) {
        return {};
    }

    wchar_t title[512]{};
    GetWindowTextW(hwnd, title, ARRAYSIZE(title));
    return {std::wstring(path, length), windowClass, title};
}

std::wstring_view ExecutableName(std::wstring_view path) {
    size_t slash = path.find_last_of(L"\\/");
    return slash == std::wstring_view::npos ? path : path.substr(slash + 1);
}

bool IsBrowser(std::wstring_view executable) {
    constexpr std::wstring_view browsers[] = {
        L"chrome.exe", L"msedge.exe", L"firefox.exe", L"opera.exe", L"iexplore.exe",
        L"brave.exe", L"vivaldi.exe", L"chromium.exe",
    };
    return std::ranges::any_of(browsers, [&](auto browser) { return EqualIgnoringCase(executable, browser); });
}

auto FindSavedRule(const Rule& window) {
    return std::ranges::find_if(g_rules, [&](const Rule& rule) { return rule.Matches(window); });
}

bool MatchesApplicationRule(const ApplicationRule& rule, const Rule& window) {
    if (rule.captured) {
        return rule.captured->Matches(window);
    }

    std::wstring_view executable = ExecutableName(window.path);
    if (rule.executable.empty() ? !IsBrowser(executable) : !EqualIgnoringCase(rule.executable, executable)) {
        return false;
    }

    if (rule.expression) {
        try {
            return std::regex_search(window.title, *rule.expression);
        } catch (const std::regex_error&) {
            return false;
        }
    }

    if (rule.title.empty()) {
        return true;
    }

    return std::ranges::search(window.title, rule.title, [](wchar_t left, wchar_t right) {
        return EqualIgnoringCase({&left, 1}, {&right, 1});
    }).begin() != window.title.end();
}

bool HasRules() {
    return !g_rules.empty() || !g_applicationRules.empty();
}

const ApplicationRule* FindGraphicalRule(const Rule& window) {
    auto rule = std::ranges::find_if(g_applicationRules, [&](const ApplicationRule& candidate) {
        return candidate.graphical && MatchesApplicationRule(candidate, window);
    });
    return rule == g_applicationRules.end() ? nullptr : &*rule;
}

bool IsAppWindow(HWND hwnd) {
    return IsTopLevelApp(hwnd) && (HasNativeCaption(hwnd) || (g_hasGraphicalRules && FindGraphicalRule(GetWindowIdentity(hwnd))));
}

bool IsRemembered(HWND hwnd) {
    if (!HasRules()) {
        return false;
    }

    Rule window = GetWindowIdentity(hwnd);
    return FindSavedRule(window) != g_rules.end() ||
           std::ranges::any_of(g_applicationRules, [&](const ApplicationRule& rule) { return MatchesApplicationRule(rule, window); });
}

std::wstring_view TrimRule(std::wstring_view text) {
    size_t start = text.find_first_not_of(L" \t");
    if (start == std::wstring_view::npos) {
        return {};
    }

    return text.substr(start, text.find_last_not_of(L" \t") - start + 1);
}

std::wstring FormatApplicationRule(const Rule& rule) {
    std::wstring_view executable = ExecutableName(rule.path);
    std::wstring text(executable);
    if (executable.find_first_of(L" \t") != std::wstring_view::npos) {
        text = L'"' + text + L'"';
    }
    if (rule.title.empty()) {
        return text;
    }

    text += L" regex:^";
    constexpr std::wstring_view operators = LR"(\.^$|()[]{}*+?)";
    constexpr wchar_t hex[] = L"0123456789abcdef";
    for (wchar_t character : rule.title) {
        if (character < L' ' || character == 0x7F) {
            text += {L'\\', L'x', hex[character >> 4], hex[character & 0xF]};
        } else {
            if (operators.find(character) != std::wstring_view::npos) {
                text += L'\\';
            }
            text += character;
        }
    }

    text += L'$';
    return text;
}

std::wstring DecodeTitle(std::wstring_view encoded);

void LoadApplicationRules() {
    g_applicationRules.clear();
    g_legacyRewrite.reset();
    g_hasGraphicalRules = false;
    for (int i = 0; i < static_cast<int>(kMaxRules) * 2; ++i) {
        bool graphical = i >= static_cast<int>(kMaxRules);
        int index = i % static_cast<int>(kMaxRules);
        PCWSTR setting = Wh_GetStringSetting(graphical ? L"graphicalRules[%d]" : L"applicationRules[%d]", index);
        std::wstring text(TrimRule(setting));
        Wh_FreeStringSetting(setting);

        if (!graphical) {
            g_ruleSettings[index] = text;
        }
        if (text.empty()) {
            continue;
        }

        if (!graphical && text.starts_with(L"window: ")) {
            std::wistringstream fields(text.substr(8));
            Rule captured;
            if (!(fields >> std::quoted(captured.path) >> std::quoted(captured.windowClass) >> std::quoted(captured.title)) ||
                captured.path.empty() || captured.windowClass.empty() || !(fields >> std::ws).eof()) {
                Wh_Log(L"Invalid captured window rule %d", i + 1);
                continue;
            }

            captured.title = DecodeTitle(captured.title);
            if (!g_legacyRewrite) {
                g_legacyRewrite = RuleSettingWrite{static_cast<size_t>(i), FormatApplicationRule(captured)};
            }
            g_applicationRules.push_back({.captured = std::move(captured)});
            continue;
        }

        std::wstring_view row(text);
        ApplicationRule rule{.graphical = graphical};
        if (graphical) {
            size_t suffix = row.find_last_of(L" \t");
            if (suffix != std::wstring_view::npos) {
                std::wstring_view size = row.substr(suffix + 1);
                size_t separator = size.find(L'h');
                if (size.starts_with(L'w') && separator != std::wstring_view::npos) {
                    auto parseDimension = [](std::wstring_view field) -> LONG {
                        if (field.empty() || field.size() > 3 || field.find_first_not_of(L"0123456789") != std::wstring_view::npos) {
                            return 0;
                        }

                        LONG value = 0;
                        for (wchar_t digit : field) {
                            value = value * 10 + digit - L'0';
                        }
                        return value <= kMaxCaptionButtonSize ? value : 0;
                    };
                    rule.buttonSize = {parseDimension(size.substr(1, separator - 1)), parseDimension(size.substr(separator + 1))};
                    if (rule.buttonSize.cx && rule.buttonSize.cy) {
                        row = TrimRule(row.substr(0, suffix));
                    } else {
                        rule.buttonSize = {};
                    }
                }
            }
        }

        size_t delimiter = row.find_first_of(L" \t");
        std::wstring_view executable = row.substr(0, delimiter);
        std::wstring_view title = row;
        if (row.starts_with(L'"')) {
            size_t closingQuote = row.find(L'"', 1);
            if (closingQuote == std::wstring_view::npos || (closingQuote + 1 < row.size() && row[closingQuote + 1] != L' ' &&
                                                             row[closingQuote + 1] != L'\t')) {
                Wh_Log(L"Invalid executable name in application rule %d", index + 1);
                continue;
            }

            rule.executable = ExecutableName(row.substr(1, closingQuote - 1));
            title = TrimRule(row.substr(closingQuote + 1));
        } else if (executable.size() > 4 && EqualIgnoringCase(executable.substr(executable.size() - 4), L".exe")) {
            rule.executable = ExecutableName(executable);
            title = delimiter == std::wstring_view::npos ? std::wstring_view{} : TrimRule(row.substr(delimiter + 1));
        }

        if (title.starts_with(L"regex:")) {
            title.remove_prefix(6);
            if (title.empty() || title.size() > 2048) {
                Wh_Log(L"Invalid title expression in application rule %d", index + 1);
                continue;
            }

            try {
                rule.expression.emplace(title.begin(), title.end(), std::regex::ECMAScript | std::regex::optimize);
            } catch (const std::regex_error&) {
                Wh_Log(L"Invalid title expression in application rule %d", index + 1);
                continue;
            }
        } else {
            rule.title = title;
        }

        g_hasGraphicalRules |= graphical;
        g_applicationRules.push_back(std::move(rule));
    }
}

std::wstring EncodeTitle(std::wstring_view title) {
    constexpr wchar_t hex[] = L"0123456789abcdef";
    std::wstring encoded;
    for (wchar_t character : title) {
        unsigned int value = character;
        if (character == L'%' || character == L'|' || character == L'>' || character < L' ') {
            encoded += {L'%', hex[value >> 4], hex[value & 0xF]};
        } else {
            encoded += character;
        }
    }

    return encoded;
}

std::wstring DecodeTitle(std::wstring_view encoded) {
    constexpr std::wstring_view hex = L"0123456789abcdef";
    std::wstring title;
    for (size_t i = 0; i < encoded.size(); ++i) {
        if (encoded[i] == L'%' && i + 2 < encoded.size()) {
            size_t high = hex.find(encoded[i + 1]);
            size_t low = hex.find(encoded[i + 2]);
            if (high < 16 && low < 16) {
                title += static_cast<wchar_t>(high * 16 + low);
                i += 2;
                continue;
            }
        }

        title += encoded[i];
    }

    return title;
}

void LoadRules() {
    std::array<wchar_t, kMaxRuleChars + 1> buffer{};
    size_t length = Wh_GetStringValue(kRulesValue, buffer.data(), buffer.size());
    std::wstring_view rules(buffer.data(), length);
    while (!rules.empty() && g_rules.size() < kMaxRules) {
        size_t end = rules.find(L'>');
        std::wstring_view line = rules.substr(0, end);
        size_t separator = line.find(L'|');
        if (separator != 0 && separator != std::wstring_view::npos && separator + 1 < line.size()) {
            auto classAndTitle = line.substr(separator + 1);
            size_t titleSeparator = classAndTitle.find(L'|');
            Rule rule{std::wstring(line.substr(0, separator)), std::wstring(classAndTitle.substr(0, titleSeparator))};
            if (titleSeparator != std::wstring_view::npos) {
                rule.title = DecodeTitle(classAndTitle.substr(titleSeparator + 1));
            }

            if (std::ranges::find(g_rules, rule) == g_rules.end()) {
                g_rules.push_back(std::move(rule));
            }
        }

        rules.remove_prefix(end == std::wstring_view::npos ? rules.size() : end + 1);
    }
}

bool SaveRules(std::vector<Rule> rules) {
    std::wstring value;
    for (const Rule& rule : rules) {
        value += rule.path + L'|' + rule.windowClass;
        if (!rule.title.empty()) {
            value += L'|' + EncodeTitle(rule.title);
        }

        value += L'>';
    }

    if (rules.size() > kMaxRules || value.size() > kMaxRuleChars ||
        !Wh_SetStringValue(kRulesValue, value.c_str())) {
        Wh_Log(L"Could not save tray rules");
        return false;
    }

    g_rules = std::move(rules);
    g_nextIconScan = 0;
    return true;
}

bool RuleIsInSettings(const Rule& rule) {
    return std::ranges::find(g_ruleSettings, FormatApplicationRule(rule)) != g_ruleSettings.end() ||
           std::ranges::any_of(g_applicationRules, [&](const ApplicationRule& application) {
               return application.captured && *application.captured == rule;
           });
}

// Quote one argument for Windows command-line parsing. The window title is
// data even when it contains quotes, backslashes, or command-line switches.
std::wstring QuoteArgument(std::wstring_view argument) {
    std::wstring result = L"\"";
    size_t backslashes = 0;
    for (wchar_t character : argument) {
        if (character == L'\\') {
            ++backslashes;
            continue;
        }

        result.append(character == L'"' ? backslashes * 2 + 1 : backslashes, L'\\');
        result += character;
        backslashes = 0;
    }

    result.append(backslashes * 2, L'\\');
    result += L'"';
    return result;
}

HANDLE StartSettingsWriter(const RuleSettingWrite& rule) {
    wchar_t path[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path)) {
        return nullptr;
    }

    std::wstring cli(path, length);
    size_t slash = cli.find_last_of(L'\\');
    if (slash == std::wstring::npos) {
        return nullptr;
    }

    cli.replace(slash + 1, std::wstring::npos, L"windhawk-cli.exe");
    if (GetFileAttributesW(cli.c_str()) == INVALID_FILE_ATTRIBUTES) {
        return nullptr;
    }

    std::wstring setting = L"applicationRules[" + std::to_wstring(rule.index) + L"]=" + rule.text;
    std::wstring command = QuoteArgument(cli) + L" mod settings set --quiet " + QuoteArgument(WH_MOD_ID) + L' ' +
                           QuoteArgument(setting);
    STARTUPINFOW startup{.cb = sizeof(startup)};
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(cli.c_str(), command.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr,
                        &startup, &process)) {
        Wh_Log(L"Could not start Windhawk settings writer");
        return nullptr;
    }

    CloseHandle(process.hThread);
    return process.hProcess;
}

void PublishRules() {
    if (g_settingsWriter) {
        if (WaitForSingleObject(g_settingsWriter, 0) == WAIT_TIMEOUT) {
            return;
        }

        DWORD code = 1;
        GetExitCodeProcess(g_settingsWriter, &code);
        CloseHandle(std::exchange(g_settingsWriter, nullptr));
        if (code != 0) {
            g_publishRules = false;
            g_ruleBeingWritten.reset();
            g_pendingRuleSetting.reset();
            Wh_Log(L"Windhawk could not write the captured rule to Settings (exit code %lu)", code);
            return;
        }
    }

    g_ruleBeingWritten.reset();
    auto written = std::exchange(g_pendingRuleSetting, std::nullopt);
    if (!std::exchange(g_publishRules, false)) {
        return;
    }

    // Keep a locally captured rule until the same row appears in Settings.
    LoadApplicationRules();
    if (written && g_ruleSettings[written->index] != written->text) {
        Wh_Log(L"The saved rule is not visible in Windhawk Settings yet");
        return;
    }

    auto pending = g_rules;
    std::erase_if(pending, RuleIsInSettings);
    if (pending.size() != g_rules.size() && !SaveRules(std::move(pending))) {
        return;
    }

    std::optional<RuleSettingWrite> next;
    bool publishesLocalRule = false;
    if (g_legacyRewrite) {
        next = g_legacyRewrite;
    } else if (!g_rules.empty()) {
        auto free = std::ranges::find_if(g_ruleSettings, [](const auto& row) { return row.empty(); });
        if (free != g_ruleSettings.end()) {
            next = RuleSettingWrite{static_cast<size_t>(free - g_ruleSettings.begin()), FormatApplicationRule(g_rules.front())};
            publishesLocalRule = true;
        }
    }

    if (next) {
        g_settingsWriter = StartSettingsWriter(*next);
        if (g_settingsWriter) {
            g_pendingRuleSetting = std::move(next);
            if (publishesLocalRule) {
                g_ruleBeingWritten = g_rules.front();
            }
            g_publishRules = true;
        }
    }
}

HICON CopyAppIcon(HWND hwnd) {
    DWORD_PTR result = 0;
    SendMessageTimeoutW(hwnd, WM_GETICON, ICON_SMALL2, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 40, &result);
    HICON icon = reinterpret_cast<HICON>(result ? result : GetClassLongPtrW(hwnd, GCLP_HICONSM));
    HICON copy = icon ? CopyIcon(icon) : nullptr;
    return copy ? copy : CopyIcon(LoadIconW(nullptr, IDI_APPLICATION));
}

bool AddIcon(UINT id, PCWSTR title, HWND app) {
    HICON icon = CopyAppIcon(app);
    if (!icon) {
        return false;
    }

    NOTIFYICONDATAW data{.cbSize = sizeof(data), .hWnd = g_controller, .uID = id,
                        .uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP | NIF_SHOWTIP,
                        .uCallbackMessage = kTrayMessage, .hIcon = icon};
    wcsncpy_s(data.szTip, title, _TRUNCATE);
    bool added = Shell_NotifyIconW(NIM_ADD, &data);
    DestroyIcon(icon);

    if (added) {
        data.uVersion = NOTIFYICON_VERSION_4;
        if (!Shell_NotifyIconW(NIM_SETVERSION, &data)) {
            Shell_NotifyIconW(NIM_DELETE, &data);
            return false;
        }
    }

    return added;
}

void DeleteIcon(UINT id) {
    NOTIFYICONDATAW data{.cbSize = sizeof(data), .hWnd = g_controller, .uID = id};
    Shell_NotifyIconW(NIM_DELETE, &data);
}

bool SetIconVisible(TrayWindow& window, bool visible) {
    if (window.iconAdded && window.iconVisible == visible) {
        return true;
    }

    if (window.iconAdded) {
        NOTIFYICONDATAW data{.cbSize = sizeof(data), .hWnd = g_controller, .uID = window.id,
                            .uFlags = NIF_STATE, .dwState = visible ? DWORD{0} : DWORD{NIS_HIDDEN},
                            .dwStateMask = NIS_HIDDEN};
        if (visible) {
            data.uFlags |= NIF_TIP | NIF_SHOWTIP;
            wcsncpy_s(data.szTip, window.title.c_str(), _TRUNCATE);
        }

        if (Shell_NotifyIconW(NIM_MODIFY, &data)) {
            window.iconVisible = visible;
            return true;
        }

        DeleteIcon(window.id);
        window.iconAdded = false;
        window.iconVisible = false;
    }

    if (!visible) {
        return true;
    }

    window.iconAdded = AddIcon(window.id, window.title.c_str(), window.hwnd);
    window.iconVisible = window.iconAdded;
    return window.iconAdded;
}

bool HasIconReservation(const TrayWindow& window) {
    return GetPropW(window.hwnd, kIconProperty) == reinterpret_cast<HANDLE>(static_cast<UINT_PTR>(window.id));
}

bool IsTracked(HWND hwnd) {
    return GetPropW(hwnd, kHiddenProperty) != nullptr;
}

bool RestoreWindow(HWND hwnd) {
    return IsTracked(hwnd) && ShowWindowAsync(hwnd, IsIconic(hwnd) ? SW_RESTORE : SW_SHOW);
}

void RefreshIconTitle(TrayWindow& window) {
    wchar_t title[256]{};
    if (!GetWindowTextW(window.hwnd, title, ARRAYSIZE(title))) {
        wcscpy_s(title, L"Application window");
    }

    if (window.title == title) {
        return;
    }

    window.title = title;
    if (window.iconVisible) {
        NOTIFYICONDATAW data{.cbSize = sizeof(data), .hWnd = g_controller, .uID = window.id, .uFlags = NIF_TIP | NIF_SHOWTIP};
        wcsncpy_s(data.szTip, title, _TRUNCATE);
        Shell_NotifyIconW(NIM_MODIFY, &data);
    }
}

TrayWindow* ReserveIcon(HWND hwnd) {
    auto window = std::ranges::find_if(g_windows, [hwnd](const TrayWindow& item) {
        return item.hwnd == hwnd && HasIconReservation(item);
    });
    if (window != g_windows.end()) {
        return &*window;
    }

    if (g_windows.size() >= 0xFFFF) {
        return nullptr;
    }

    UINT id;
    do {
        id = g_nextIconId++;
        if (g_nextIconId > 0xFFFF) {
            g_nextIconId = 1;
        }
    } while (std::ranges::find(g_windows, id, &TrayWindow::id) != g_windows.end());

    if (!SetPropW(hwnd, kIconProperty, reinterpret_cast<HANDLE>(static_cast<UINT_PTR>(id)))) {
        return nullptr;
    }

    g_windows.push_back({hwnd, id});
    RefreshIconTitle(g_windows.back());
    return &g_windows.back();
}

bool IsHiddenOrHiding(const TrayWindow& window) {
    return IsTracked(window.hwnd) &&
           (!IsWindowVisible(window.hwnd) || IsIconic(window.hwnd) || (!window.observedHidden && !window.restoreRequested));
}

bool HideWindow(HWND hwnd) {
    if (!IsAppWindow(hwnd)) {
        return false;
    }

    TrayWindow* window = ReserveIcon(hwnd);
    if (!window || (IsTracked(hwnd) && !window->observedHidden && !window->restoreRequested)) {
        return false;
    }

    RefreshIconTitle(*window);
    if (!SetIconVisible(*window, true)) {
        return false;
    }

    if (!SetPropW(hwnd, kHiddenProperty, reinterpret_cast<HANDLE>(1)) || !ShowWindowAsync(hwnd, SW_HIDE)) {
        RemovePropW(hwnd, kHiddenProperty);
        SetIconVisible(*window, window->keepIconVisible);
        return false;
    }

    window->observedHidden = false;
    window->restoreRequested = false;
    return true;
}

void ForgetRule(Rule rule) {
    if (g_ruleBeingWritten == rule) {
        return;
    }

    auto rules = g_rules;
    if (!std::erase(rules, rule) || !SaveRules(std::move(rules))) {
        return;
    }

    for (auto& window : g_windows) {
        if (IsTracked(window.hwnd) && rule.Matches(GetWindowIdentity(window.hwnd))) {
            window.restoreRequested = RestoreWindow(window.hwnd);
        }
    }

}

void HandleGesture(HWND hwnd, Action action) {
    if (!IsAppWindow(hwnd)) {
        return;
    }

    if (action == Action::ToggleTopmost) {
        if (GetForegroundWindow() == hwnd) {
            constexpr wchar_t pinEvent[] = L"Local\\AlwaysOnTopPinEvent-892e0aa2-cfa8-4cc4-b196-ddeb32314ce8";
            if (HANDLE event = OpenEventW(EVENT_MODIFY_STATE, FALSE, pinEvent)) {
                bool handled = GetForegroundWindow() == hwnd && SetEvent(event);
                CloseHandle(event);
                if (handled) {
                    return;
                }
            }
        }

        bool pinned = (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
        SetWindowPos(hwnd, pinned ? HWND_NOTOPMOST : HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
        return;
    }

    if (action == Action::Remember && !IsRemembered(hwnd)) {
        Rule rule = GetWindowIdentity(hwnd);
        if (rule.path.empty() || rule.windowClass.find_first_of(L"\r\n|>") != std::wstring::npos) {
            return;
        }

        std::wstring_view executable = ExecutableName(rule.path);
        if (!IsBrowser(executable)) {
            rule.title.clear();
        }

        if (std::ranges::find(g_rules, rule) == g_rules.end() && !RuleIsInSettings(rule)) {
            auto rules = g_rules;
            rules.push_back(std::move(rule));
            if (!SaveRules(std::move(rules))) {
                return;
            }

            g_publishRules = true;
        }
    }

    if (action == Action::MinimizeToTray) {
        if ((!g_minimizeToTray || !IsRemembered(hwnd) || !HideWindow(hwnd)) && !IsTracked(hwnd)) {
            ShowWindowAsync(hwnd, SW_MINIMIZE);
        }
        return;
    }

    if (action != Action::CloseToTray || (g_closeToTray && IsRemembered(hwnd))) {
        HideWindow(hwnd);
    }
}

bool IsNearCaptionButtons(HWND hwnd, POINT point) {
    RECT window{};
    if (!GetWindowRect(hwnd, &window) || !PtInRect(&window, point)) {
        return false;
    }

    point.x -= window.left;
    point.y -= window.top;
    RECT buttons{};
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CAPTION_BUTTON_BOUNDS, &buttons, sizeof(buttons))) &&
        PtInRect(&buttons, point)) {
        return true;
    }

    // The DWM button bounds can lag behind the window after a maximize/restore
    // transition. Let the window hit-test points in the native caption area.
    UINT dpi = GetDpiForWindow(hwnd);
    int frame = GetSystemMetricsForDpi(SM_CYSIZEFRAME, dpi) + GetSystemMetricsForDpi(SM_CXPADDEDBORDER, dpi);
    int height = GetSystemMetricsForDpi(SM_CYCAPTION, dpi) + frame;
    bool mirrored = (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) != 0;
    LONG distanceFromEdge = mirrored ? point.x : window.right - window.left - 1 - point.x;
    return point.y < height && distanceFromEdge < MulDiv(180, dpi, 96);
}

bool ReadTitleBar(HWND hwnd, TITLEBARINFOEX& titlebar) {
    titlebar.cbSize = sizeof(titlebar);
    return SendMessageTimeoutW(hwnd, WM_GETTITLEBARINFOEX, 0, reinterpret_cast<LPARAM>(&titlebar),
                               SMTO_ABORTIFHUNG | SMTO_BLOCK | SMTO_ERRORONEXIT, 80, nullptr);
}

bool IsOverTitleBarButton(const TITLEBARINFOEX& titlebar, size_t button, POINT point) {
    constexpr DWORD unavailable = STATE_SYSTEM_UNAVAILABLE | STATE_SYSTEM_INVISIBLE | STATE_SYSTEM_OFFSCREEN;
    return !(titlebar.rgstate[button] & unavailable) && PtInRect(&titlebar.rgrect[button], point);
}

LRESULT CaptionHit(HWND hwnd, POINT point) {
    TITLEBARINFOEX titlebar{};
    if (ReadTitleBar(hwnd, titlebar)) {
        // The individual DWM rectangles can be more accurate than a
        // cross-process WM_NCHITTEST at non-default DPI.
        if (IsOverTitleBarButton(titlebar, 2, point)) {
            return HTMINBUTTON;
        }
        if (IsOverTitleBarButton(titlebar, 3, point)) {
            return HTMAXBUTTON;
        }
        if (IsOverTitleBarButton(titlebar, 5, point)) {
            return HTCLOSE;
        }
    }

    LPARAM coordinates = MAKELPARAM(point.x, point.y);
    DWORD_PTR hit = HTNOWHERE;
    if (SendMessageTimeoutW(hwnd, WM_NCHITTEST, 0, coordinates,
                            SMTO_ABORTIFHUNG | SMTO_BLOCK | SMTO_ERRORONEXIT, 80, &hit)) {
        return hit;
    }

    RECT window{};
    RECT buttons{};
    if (!GetWindowRect(hwnd, &window) ||
        FAILED(DwmGetWindowAttribute(hwnd, DWMWA_CAPTION_BUTTON_BOUNDS, &buttons, sizeof(buttons)))) {
        return HTNOWHERE;
    }

    point.x -= window.left;
    point.y -= window.top;
    if (!PtInRect(&buttons, point)) {
        return HTNOWHERE;
    }

    // Stay inside the Close end of the native DWM button row when the
    // application's UI thread cannot answer either hit-test message.
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    int buttonCount = (style & (WS_MINIMIZEBOX | WS_MAXIMIZEBOX)) ? 3 : (exStyle & WS_EX_CONTEXTHELP) ? 2 : 1;
    LONG closeWidth = (buttons.right - buttons.left) / buttonCount;
    LONG offset = (exStyle & WS_EX_LAYOUTRTL) ? point.x - buttons.left : buttons.right - 1 - point.x;
    return offset < closeWidth ? HTCLOSE : HTNOWHERE;
}

LRESULT HitCaptionButton(HWND hwnd, POINT point) {
    if (!hwnd) {
        return HTNOWHERE;
    }

    if (g_hasGraphicalRules) {
        RECT frame{};
        if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &frame, sizeof(frame)))) {
            GetWindowRect(hwnd, &frame);
        }

        UINT dpi = GetDpiForWindow(hwnd);
        bool mirrored = (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) != 0;
        LONG x = mirrored ? point.x - frame.left : frame.right - 1 - point.x;
        LONG y = point.y - frame.top;
        int maxSize = MulDiv(kMaxCaptionButtonSize, dpi, 96);
        if (PtInRect(&frame, point) && x < maxSize * 3 && y < maxSize && IsTopLevelApp(hwnd)) {
            if (const auto* rule = FindGraphicalRule(GetWindowIdentity(hwnd))) {
                if (!rule->buttonSize.cx) {
                    // Some custom frames still expose their buttons via the native API.
                    LRESULT hit = IsNearCaptionButtons(hwnd, point) ? CaptionHit(hwnd, point) : HTNOWHERE;
                    if (hit == HTMINBUTTON || hit == HTMAXBUTTON || hit == HTCLOSE) {
                        return hit;
                    }
                }

                int width = MulDiv(rule->buttonSize.cx ? rule->buttonSize.cx : 46, dpi, 96);
                int height = MulDiv(rule->buttonSize.cy ? rule->buttonSize.cy : 32, dpi, 96);
                if (width > 0 && y < height && x < width * 3 && frame.right - frame.left >= width * 3) {
                    constexpr LRESULT buttons[] = {HTCLOSE, HTMAXBUTTON, HTMINBUTTON};
                    return buttons[x / width];
                }

                return HTNOWHERE;
            }
        }
    }

    return IsNearCaptionButtons(hwnd, point) && HasNativeCaption(hwnd) && IsTopLevelApp(hwnd)
               ? CaptionHit(hwnd, point)
               : HTNOWHERE;
}

LRESULT CALLBACK MouseHook(int code, WPARAM message, LPARAM data) {
    if (code != HC_ACTION || g_stopping ||
        (message != WM_RBUTTONDOWN && message != WM_RBUTTONUP &&
         message != WM_LBUTTONDOWN && message != WM_LBUTTONUP)) {
        return CallNextHookEx(nullptr, code, message, data);
    }

    bool right = message == WM_RBUTTONDOWN || message == WM_RBUTTONUP;
    Gesture& gesture = right ? g_rightGesture : g_leftGesture;
    POINT point = reinterpret_cast<const MSLLHOOKSTRUCT*>(data)->pt;
    if (message == WM_RBUTTONUP || message == WM_LBUTTONUP) {
        Gesture pressed = std::exchange(gesture, {});
        if (pressed.hwnd) {
            if (!g_inMenu && GetAncestor(WindowFromPoint(point), GA_ROOT) == pressed.hwnd &&
                GetWindowThreadProcessId(pressed.hwnd, nullptr) == pressed.thread &&
                HitCaptionButton(pressed.hwnd, point) == pressed.hit) {
                PostMessageW(g_controller, kGestureMessage, static_cast<WPARAM>(pressed.action),
                             reinterpret_cast<LPARAM>(pressed.hwnd));
            }

            return 1;
        }
    } else if (!g_inMenu && (right || ((g_minimizeToTray || g_closeToTray) && HasRules()))) {
        HWND hwnd = GetAncestor(WindowFromPoint(point), GA_ROOT);
        LRESULT hit = HitCaptionButton(hwnd, point);
        if (right && (hit == HTCLOSE || hit == HTMAXBUTTON || (hit == HTMINBUTTON && g_rightClickMinimize))) {
            Action action = hit == HTCLOSE ? Action::Remember : hit == HTMAXBUTTON ? Action::ToggleTopmost : Action::Hide;
            gesture = {hwnd, GetWindowThreadProcessId(hwnd, nullptr), hit, action};
            return 1;
        }

        if (!right && ((hit == HTMINBUTTON && g_minimizeToTray) || (hit == HTCLOSE && g_closeToTray)) && IsRemembered(hwnd)) {
            Action action = hit == HTMINBUTTON ? Action::MinimizeToTray : Action::CloseToTray;
            gesture = {hwnd, GetWindowThreadProcessId(hwnd, nullptr), hit, action};
            return 1;
        }
    }

    return CallNextHookEx(nullptr, code, message, data);
}

void CALLBACK OnMinimize(HWINEVENTHOOK, DWORD, HWND hwnd, LONG object, LONG child, DWORD, DWORD) {
    if (g_minimizeToTray && object == OBJID_WINDOW && child == CHILDID_SELF && !g_stopping &&
        IsAppWindow(hwnd) && !IsTracked(hwnd) && IsRemembered(hwnd) &&
        std::ranges::find(g_pendingMinimizes, hwnd, &PendingMinimize::hwnd) == g_pendingMinimizes.end()) {
        g_pendingMinimizes.push_back({hwnd, GetWindowThreadProcessId(hwnd, nullptr), GetTickCount64() + 1000});
    }
}

BOOL CALLBACK MarkMatchingWindow(HWND hwnd, LPARAM hideOnStartup) {
    if ((IsTracked(hwnd) || IsAppWindow(hwnd)) && IsRemembered(hwnd)) {
        if (g_keepIconsVisible || (g_hideFromTaskbar && g_taskbarList)) {
            if (TrayWindow* window = ReserveIcon(hwnd)) {
                window->hideTaskbarButton = g_hideFromTaskbar && g_taskbarList;
                window->keepIconVisible = g_keepIconsVisible || window->hideTaskbarButton;
                RefreshIconTitle(*window);
            }
        }

        if (hideOnStartup && !IsTracked(hwnd)) {
            HideWindow(hwnd);
        }
    }

    return TRUE;
}

void RefreshMatchingWindows(bool hideOnStartup) {
    for (auto& window : g_windows) {
        window.keepIconVisible = false;
        window.hideTaskbarButton = false;
    }

    if ((g_keepIconsVisible || g_hideFromTaskbar || hideOnStartup) && HasRules()) {
        EnumWindows(MarkMatchingWindow, hideOnStartup);
    }
}

void MaintainWindows() {
    PublishRules();
    ULONGLONG now = GetTickCount64();
    bool hideOnStartup = g_startupHideAt && now >= g_startupHideAt;
    bool scan = now >= g_nextIconScan || hideOnStartup;
    if (scan) {
        g_nextIconScan = now + 1000;
        RefreshMatchingWindows(hideOnStartup);
        if (hideOnStartup) {
            g_startupHideAt = 0;
        }
    }

    std::erase_if(g_pendingMinimizes, [now](const PendingMinimize& pending) {
        if (pending.deadline < now || GetWindowThreadProcessId(pending.hwnd, nullptr) != pending.thread) {
            return true;
        }

        if (!IsIconic(pending.hwnd)) {
            return false;
        }

        if (IsRemembered(pending.hwnd)) {
            HideWindow(pending.hwnd);
        }

        return true;
    });

    std::erase_if(g_windows, [scan](TrayWindow& window) {
        if (!HasIconReservation(window)) {
            if (window.iconAdded) {
                DeleteIcon(window.id);
            }

            return true;
        }

        if (IsTracked(window.hwnd)) {
            window.observedHidden |= !IsWindowVisible(window.hwnd);
            if (IsHiddenOrHiding(window)) {
                SetIconVisible(window, true);
                window.taskbarButtonHidden = false;
                return false;
            }

            RemovePropW(window.hwnd, kHiddenProperty);
        }

        // Keep the same notification-area entry between hide/restore cycles.
        SetIconVisible(window, window.keepIconVisible);
        if (g_taskbarList && IsWindowVisible(window.hwnd)) {
            if (window.hideTaskbarButton && window.iconVisible && (scan || !window.taskbarButtonHidden)) {
                window.taskbarButtonHidden = SUCCEEDED(g_taskbarList->DeleteTab(window.hwnd));
            } else if (!window.hideTaskbarButton && window.taskbarButtonHidden) {
                window.taskbarButtonHidden = FAILED(g_taskbarList->AddTab(window.hwnd));
            }
        }
        return false;
    });
}


UINT ShowMenu(HMENU menu, POINT point) {
    if (point.x == -1 && point.y == -1) {
        GetCursorPos(&point);
    }

    SetForegroundWindow(g_controller);
    g_inMenu = true;
    UINT command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                                  point.x, point.y, 0, g_controller, nullptr);
    g_inMenu = false;
    PostMessageW(g_controller, WM_NULL, 0, 0);
    DestroyMenu(menu);
    return g_stopping ? 0 : command;
}

void OnTrayIcon(UINT id, UINT event, POINT point) {
    bool select = event == WM_LBUTTONUP || event == NIN_KEYSELECT;
    if ((event != WM_CONTEXTMENU && !select) || g_inMenu) {
        return;
    }

    if (event == WM_CONTEXTMENU) {
        NOTIFYICONIDENTIFIER icon{.cbSize = sizeof(icon), .hWnd = g_controller, .uID = id};
        RECT bounds{};
        if (SUCCEEDED(Shell_NotifyIconGetRect(&icon, &bounds))) {
            point = {bounds.left, bounds.top};
        } else {
            GetCursorPos(&point);
        }
    }

    auto item = std::ranges::find(g_windows, id, &TrayWindow::id);
    if (item == g_windows.end() || !item->iconVisible || !HasIconReservation(*item)) {
        return;
    }

    HWND hwnd = item->hwnd;
    UINT command = IsHiddenOrHiding(*item) ? 1 : 4;
    if (select && command == 4 && g_peekOnClick && GetForegroundWindow() != hwnd) {
        if (IsIconic(hwnd)) {
            ShowWindowAsync(hwnd, SW_RESTORE);
        }
        SetForegroundWindow(hwnd);
        return;
    }
    if (!select) {
        HMENU menu = CreatePopupMenu();
        if (!menu) {
            return;
        }

        AppendMenuW(menu, MF_STRING, command, command == 1 ? L"Restore" : L"Hide");
        AppendMenuW(menu, MF_STRING, 2, L"Close");
        if (FindSavedRule(GetWindowIdentity(hwnd)) != g_rules.end()) {
            AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
            AppendMenuW(menu, MF_STRING, 3, L"Forget this rule");
        }

        command = ShowMenu(menu, point);
    }

    item = std::ranges::find(g_windows, id, &TrayWindow::id);
    if (item == g_windows.end() || item->hwnd != hwnd || !item->iconVisible || !HasIconReservation(*item)) {
        return;
    }

    switch (command) {
        case 1:
            if (IsHiddenOrHiding(*item)) {
                item->restoreRequested = RestoreWindow(hwnd);
                if (item->restoreRequested) {
                    SetForegroundWindow(hwnd);
                }
            }
            break;
        case 2:
            // Restore first so a save prompt is usable if the app cancels closing.
            if (!IsTracked(hwnd) || (item->restoreRequested = RestoreWindow(hwnd))) {
                PostMessageW(hwnd, WM_CLOSE, 0, 0);
            }
            break;
        case 3: {
            auto rule = FindSavedRule(GetWindowIdentity(hwnd));
            if (rule != g_rules.end()) {
                ForgetRule(*rule);
            }

            break;
        }
        case 4:
            if (item->keepIconVisible && !IsHiddenOrHiding(*item) && IsRemembered(hwnd)) {
                HideWindow(hwnd);
            }
            break;
    }
}

LRESULT CALLBACK ControllerProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (g_shellHookMessage && message == g_shellHookMessage) {
        if (g_hideFromTaskbar && wParam == HSHELL_WINDOWCREATED) {
            g_nextIconScan = 0;
        }
        return 0;
    }

    if (g_taskbarCreated && message == g_taskbarCreated) {
        for (auto& window : g_windows) {
            window.iconAdded = false;
            window.iconVisible = false;
        }

        g_nextIconScan = 0;
        MaintainWindows();
        return 0;
    }

    switch (message) {
        case kTrayMessage:
            OnTrayIcon(HIWORD(lParam), LOWORD(lParam), {GET_X_LPARAM(wParam), GET_Y_LPARAM(wParam)});
            return 0;
        case kGestureMessage:
            if (!g_stopping) {
                HandleGesture(reinterpret_cast<HWND>(lParam), static_cast<Action>(wParam));
            }
            return 0;
        case kAutomationMessage: {
            HWND target = reinterpret_cast<HWND>(lParam);
            if (!g_stopping) {
                if (wParam == 0) {
                    HideWindow(target);
                } else if (wParam == 1) {
                    auto window = std::ranges::find(g_windows, target, &TrayWindow::hwnd);
                    if (window != g_windows.end() && HasIconReservation(*window) && IsHiddenOrHiding(*window)) {
                        window->restoreRequested = RestoreWindow(target);
                        if (window->restoreRequested) {
                            SetForegroundWindow(target);
                        }
                    }
                }
            }
            return 0;
        }
        case kSettingsMessage:
            g_rightClickMinimize = Wh_GetIntSetting(L"rightClickMinimize");
            g_minimizeToTray = Wh_GetIntSetting(L"minimizeToTray");
            if (!g_minimizeToTray) {
                g_pendingMinimizes.clear();
            }

            g_closeToTray = Wh_GetIntSetting(L"closeToTray");
            g_keepIconsVisible = Wh_GetIntSetting(L"keepIconsVisible");
            g_hideFromTaskbar = Wh_GetIntSetting(L"hideFromTaskbar");
            g_peekOnClick = Wh_GetIntSetting(L"peekOnClick");
            if (!Wh_GetIntSetting(L"hideOnStartup")) {
                g_startupHideAt = 0;
            }
            LoadApplicationRules();
            g_publishRules |= g_legacyRewrite.has_value();
            g_nextIconScan = 0;
            return 0;
        case kStopMessage:
            g_stopping = true;
            if (g_inMenu) {
                EndMenu();
            }
            PostQuitMessage(0);
            return 0;
        case WM_TIMER:
            if (wParam == kMaintenanceTimer && !g_stopping) {
                MaintainWindows();
            }
            return 0;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

BOOL CALLBACK RecoverWindow(HWND hwnd, LPARAM) {
    if (RestoreWindow(hwnd)) {
        RemovePropW(hwnd, kHiddenProperty);
    }

    return TRUE;
}

DWORD WINAPI ControllerThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSW windowClass{.lpfnWndProc = ControllerProc, .hInstance = instance, .lpszClassName = kControllerClass};
    if (!RegisterClassW(&windowClass)) {
        SetEvent(g_started);
        return 1;
    }

    // A hidden top-level window receives the TaskbarCreated broadcast.
    g_controller = CreateWindowExW(WS_EX_TOOLWINDOW, kControllerClass, L"Remember Apps in Tray",
                                   WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, instance, nullptr);

    g_taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    // Explorer may be at a lower integrity level than the tool host.
    if (g_controller && g_taskbarCreated &&
        ChangeWindowMessageFilterEx(g_controller, kTrayMessage, MSGFLT_ALLOW, nullptr) &&
        ChangeWindowMessageFilterEx(g_controller, g_taskbarCreated, MSGFLT_ALLOW, nullptr)) {
        g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseHook, instance, 0);
        g_minimizeHook = SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZESTART,
                                       nullptr, OnMinimize, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    }

    if (g_mouseHook && g_minimizeHook && SetTimer(g_controller, kMaintenanceTimer, 150, nullptr)) {
        bool comInitialized = SUCCEEDED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED));
        if (comInitialized && SUCCEEDED(CoCreateInstance(__uuidof(TaskbarList), nullptr, CLSCTX_INPROC_SERVER,
                                                         IID_PPV_ARGS(&g_taskbarList)))) {
            if (FAILED(g_taskbarList->HrInit())) {
                std::exchange(g_taskbarList, nullptr)->Release();
            } else {
                g_shellHookMessage = RegisterWindowMessageW(L"SHELLHOOK");
                if (g_shellHookMessage) {
                    ChangeWindowMessageFilterEx(g_controller, g_shellHookMessage, MSGFLT_ALLOW, nullptr);
                    RegisterShellHookWindow(g_controller);
                }
            }
        }

        SendMessageW(g_controller, kSettingsMessage, 0, 0);
        if (Wh_GetIntSetting(L"hideOnStartup")) {
            ULONGLONG now = GetTickCount64();
            g_startupHideAt = now + (now < 300000 ? 11000 : 150);
        }
        LoadRules();
        g_publishRules = !g_rules.empty() || g_legacyRewrite.has_value();
        EnumWindows(RecoverWindow, 0);

        SetEvent(g_started);
        MSG message;
        while (GetMessageW(&message, nullptr, 0, 0) > 0) {
            DispatchMessageW(&message);
        }

        if (g_taskbarList) {
            DeregisterShellHookWindow(g_controller);
            for (const auto& window : g_windows) {
                if (window.taskbarButtonHidden && HasIconReservation(window) && IsWindowVisible(window.hwnd)) {
                    g_taskbarList->AddTab(window.hwnd);
                }
            }
            std::exchange(g_taskbarList, nullptr)->Release();
        }

        if (comInitialized) {
            CoUninitialize();
        }
    } else {
        Wh_Log(L"Could not start the tray controller");
        if (g_controller) {
            DestroyWindow(std::exchange(g_controller, nullptr));
        }

        SetEvent(g_started);
    }

    if (g_settingsWriter) {
        CloseHandle(std::exchange(g_settingsWriter, nullptr));
    }

    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
    }

    if (g_minimizeHook) {
        UnhookWinEvent(g_minimizeHook);
    }

    if (g_controller) {
        for (const auto& window : g_windows) {
            if (HasIconReservation(window)) {
                if (RestoreWindow(window.hwnd)) {
                    RemovePropW(window.hwnd, kHiddenProperty);
                }

                RemovePropW(window.hwnd, kIconProperty);
            }

            if (window.iconAdded) {
                DeleteIcon(window.id);
            }
        }

        DestroyWindow(g_controller);
    }

    UnregisterClassW(kControllerClass, instance);
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    g_started = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_started) {
        return FALSE;
    }

    g_thread = CreateThread(nullptr, 0, ControllerThread, nullptr, 0, nullptr);
    if (g_thread) {
        WaitForSingleObject(g_started, INFINITE);
    }

    CloseHandle(g_started);
    return g_thread && g_controller;
}

void WhTool_ModSettingsChanged() {
    PostMessageW(g_controller, kSettingsMessage, 0, 0);
}

void WhTool_ModUninit() {
    PostMessageW(g_controller, kStopMessage, 0, 0);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
}

#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#else
////////////////////////////////////////////////////////////////////////////////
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
