// ==WindhawkMod==
// @id                  remember-apps-in-tray
// @name                Remember Apps in Tray
// @description         Send windows to the tray with a right-click and remember rules for selected apps.
// @version             1.5.8
// @author              RoccoZero
// @github              https://github.com/RoccoZero
// @include             windhawk.exe
// @include             windhawk-mod.exe
// @include             windhawk-mod-uiaccess.exe
// @compilerOptions     -ldwmapi -lshell32 -lole32 -lbcrypt -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Remember Apps in Tray

[Watch the English demo (MP4)](https://raw.githubusercontent.com/RoccoZero/Windhawk/main/docs/remember-apps-in-tray/remember-apps-in-tray-demo.mp4)

![Remember Apps in Tray 1.5.1 settings showing Normal and Graphical mode rules](https://raw.githubusercontent.com/RoccoZero/Windhawk/main/docs/remember-apps-in-tray/settings-en.png)

The settings screenshot is from 1.5.1. New rules captured with right-click Close
are managed from the tray menu in 1.5.2.

### Window shortcuts

| Action | Result |
| --- | --- |
| Right-click Minimize | Send this window to the tray once. |
| Right-click Close | Remember the window and send it to the tray. The mod stores this rule locally. |
| Right-click Maximize | Toggle always-on-top. If the window is active and PowerToys Always On Top is available, the mod uses it. |
| Left-click the tray icon | Hide or restore the window. |
| Right-click the tray icon | Choose Hide or Restore, or close the app with its usual save prompts. Use **Copy rule** to copy a saved rule for Settings or **Forget this rule** to remove it. |

### Choose a rule mode

**Normal mode** uses Windows caption buttons. Start here for apps such as
Notepad++ and for browser windows with standard controls. Right-clicking Close
remembers the application. For browsers it also remembers the exact window title
so other browser windows can stay on the taskbar. To remove a remembered rule,
open the matching window's tray menu and choose **Forget this rule**.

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
**ПКМ по «Закрыть»** сохраняет правило в хранилище мода и убирает окно в трей.
В меню значка **Copy rule** копирует сохранённое правило для настроек Windhawk,
а **Forget this rule** удаляет его.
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

Windows must allow the AutoHotkey process to post to the mod host. If the call
fails with access denied, run the script at the host's integrity level or higher.

```ahk
DetectHiddenWindows true
host := WinExist("ahk_class WindhawkRememberAppsInTray")
target := WinExist("ahk_exe notepad++.exe")
if host && target
    PostMessage 0x8005, 0, target, host ; Hide, or use 1 to restore
```

### Compatibility

Supports Windhawk 1.7.3 and 2.0 on Windows 10 and 11. On Windhawk 2.0 the
UIAccess tool host can interact with windows running as administrator.
Portable Windhawk needs to start as administrator for UIAccess to be available.

Disabling the mod restores hidden windows. Windows pinned with the Maximize
shortcut stay pinned until you toggle always-on-top again. After a forced stop,
enabling the mod again can recover windows that were already hidden.

[Minimize to tray](https://windhawk.net/mods/minimize-to-tray) and this mod
both support one-off hiding with right-click Minimize. Remember Apps in Tray is
built around persistent rules for executables and window titles. Those rules
also govern ordinary Close and Minimize, startup hiding, and taskbar visibility.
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
  $description:ru: >-
    Для стандартных кнопок заголовка Windows. Одно правило на строку. Примеры: WhatsApp Web, notepad++.exe,
    thunderbird.exe Write или msedge.exe regex:^Outlook$. Имя файла с пробелами заключайте в кавычки.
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
#include <bcrypt.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <windowsx.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>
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
constexpr UINT kCaptionProbeMessage = WM_APP + 6;
constexpr UINT kForegroundCloseProbeMessage = WM_APP + 7;
constexpr UINT kForegroundCloseGestureMessage = WM_APP + 8;
constexpr int kMaxCaptionButtonSize = 250;
constexpr UINT_PTR kMinimizeTimer = 1;
constexpr UINT_PTR kStartupTimer = 2;
constexpr UINT_PTR kIconRefreshTimer = 3;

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

struct CaptionProbe {
    HWND hwnd = nullptr;
    DWORD thread = 0;
    RECT bounds{};
    std::optional<Action> right;
    std::optional<Action> left;
};

struct ForegroundCloseProbe {
    HWND hwnd = nullptr;
    RECT windowBounds{};
    RECT buttonBounds{};
};

struct Gesture {
    HWND hwnd = nullptr;
    DWORD thread = 0;
    Action action = Action::Hide;
    RECT foregroundCloseBounds{};
};

struct TrayWindow {
    HWND hwnd;
    UINT id;
    std::optional<GUID> iconGuid;
    bool browser = false;
    std::wstring title;
    bool observedHidden = false;
    bool restoreRequested = false;
    bool iconAdded = false;
    bool iconVisible = false;
    bool keepIconVisible = false;
    bool hideTaskbarButton = false;
    bool taskbarButtonHidden = false;
    ULONGLONG iconRefreshAt = 0;
    unsigned iconRefreshes = 0;
    bool hideWhenIconReady = false;
};

struct PendingMinimize {
    HWND hwnd;
    DWORD thread;
    ULONGLONG deadline;
};

HWND g_controller;
HANDLE g_thread;
HANDLE g_started;
HANDLE g_hookThread;
DWORD g_hookThreadId;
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
std::atomic_bool g_inMenu;
std::atomic_bool g_probePosted;
std::atomic<uint64_t> g_probePoint;
SRWLOCK g_probeLock = SRWLOCK_INIT;
CaptionProbe g_captionProbe;
SRWLOCK g_foregroundCloseLock = SRWLOCK_INIT;
ForegroundCloseProbe g_foregroundCloseProbe;
bool g_foregroundCloseProbePosted;
bool g_iconRefreshPending;
bool g_stopping;
UINT g_nextIconId = 1;
Gesture g_rightGesture;
Gesture g_leftGesture;
std::vector<Rule> g_rules;
std::vector<ApplicationRule> g_applicationRules;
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

std::wstring FormatSavedRule(const Rule& rule) {
    std::wstring_view executable = ExecutableName(rule.path);
    std::wstring text(executable);
    if (executable.find_first_of(L" \t") != std::wstring_view::npos || executable.size() <= 4 ||
        !EqualIgnoringCase(executable.substr(executable.size() - 4), L".exe")) {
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

bool IsRemembered(const Rule& window) {
    return FindSavedRule(window) != g_rules.end() ||
           std::ranges::any_of(g_applicationRules, [&](const ApplicationRule& rule) { return MatchesApplicationRule(rule, window); });
}

bool IsRemembered(HWND hwnd) {
    return HasRules() && IsRemembered(GetWindowIdentity(hwnd));
}

std::wstring_view TrimRule(std::wstring_view text) {
    size_t start = text.find_first_not_of(L" \t");
    if (start == std::wstring_view::npos) {
        return {};
    }

    return text.substr(start, text.find_last_not_of(L" \t") - start + 1);
}

std::wstring DecodeTitle(std::wstring_view encoded);

void LoadApplicationRules() {
    g_applicationRules.clear();
    g_hasGraphicalRules = false;
    for (int i = 0; i < static_cast<int>(kMaxRules) * 2; ++i) {
        bool graphical = i >= static_cast<int>(kMaxRules);
        int index = i % static_cast<int>(kMaxRules);
        PCWSTR setting = Wh_GetStringSetting(graphical ? L"graphicalRules[%d]" : L"applicationRules[%d]", index);
        std::wstring text(TrimRule(setting));
        Wh_FreeStringSetting(setting);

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
    g_rules.clear();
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
    return true;
}

bool IconHasVisiblePixels(HICON icon) {
    constexpr int size = 32;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = size;
    info.bmiHeader.biHeight = -size;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits{};
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) {
        return true;
    }

    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap) {
        DeleteDC(dc);
        return true;
    }

    HGDIOBJ previous = SelectObject(dc, bitmap);
    auto* pixels = static_cast<DWORD*>(bits);
    auto drawsPixels = [&](DWORD background) {
        std::fill_n(pixels, size * size, background);
        if (!DrawIconEx(dc, 0, 0, icon, size, size, 0, nullptr, DI_NORMAL)) {
            return false;
        }

        GdiFlush();
        return std::any_of(pixels, pixels + size * size, [background](DWORD pixel) {
            return ((pixel ^ background) & 0xFFFFFF) != 0;
        });
    };
    // Test both colors so a solid black or white icon is distinguishable from a transparent one.
    bool visible = !previous || drawsPixels(0xFF000000) || drawsPixels(0xFFFFFFFF);
    if (previous) {
        SelectObject(dc, previous);
    }
    DeleteObject(bitmap);
    DeleteDC(dc);
    return visible;
}

HICON CopyVisibleIcon(HICON icon) {
    HICON copy = icon ? CopyIcon(icon) : nullptr;
    if (copy && !IconHasVisiblePixels(copy)) {
        DestroyIcon(copy);
        return nullptr;
    }

    return copy;
}

HICON CopyAppIcon(const TrayWindow& window) {
    HWND hwnd = window.hwnd;
    UINT dpi = GetDpiForWindow(hwnd);
    auto smallClass = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICONSM));
    auto largeClass = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICON));
    for (WPARAM kind : {ICON_SMALL, ICON_BIG, ICON_SMALL2}) {
        if (window.browser && kind == ICON_SMALL2) {
            break;
        }
        DWORD_PTR result = 0;
        if (!SendMessageTimeoutW(hwnd, WM_GETICON, kind, dpi, SMTO_ABORTIFHUNG | SMTO_BLOCK, 40, &result)) {
            break;
        }
        auto icon = reinterpret_cast<HICON>(result);
        if (window.browser && (icon == smallClass || icon == largeClass)) {
            continue;
        }
        if (HICON copy = CopyVisibleIcon(icon)) {
            return copy;
        }
    }

    if (window.browser) {
        return nullptr;
    }

    HICON icon = CopyVisibleIcon(smallClass);
    return icon ? icon : CopyVisibleIcon(largeClass);
}

NOTIFYICONDATAW IconData(const TrayWindow& window) {
    NOTIFYICONDATAW data{.cbSize = sizeof(data), .hWnd = g_controller, .uID = window.id};
    if (window.iconGuid) {
        data.uFlags = NIF_GUID;
        data.guidItem = *window.iconGuid;
    }
    return data;
}

bool AddIcon(const TrayWindow& window) {
    HICON icon = CopyAppIcon(window);
    if (!icon && !window.browser) {
        icon = CopyIcon(LoadIconW(nullptr, IDI_APPLICATION));
    }
    if (!icon) {
        return false;
    }

    auto data = IconData(window);
    data.uFlags |= NIF_ICON | NIF_MESSAGE | NIF_TIP | NIF_SHOWTIP;
    data.uCallbackMessage = kTrayMessage;
    data.hIcon = icon;
    wcsncpy_s(data.szTip, window.title.c_str(), _TRUNCATE);
    bool added = Shell_NotifyIconW(NIM_ADD, &data);
    DestroyIcon(icon);

    if (added) {
        data = IconData(window);
        data.uVersion = NOTIFYICON_VERSION_4;
        if (!Shell_NotifyIconW(NIM_SETVERSION, &data)) {
            Shell_NotifyIconW(NIM_DELETE, &data);
            return false;
        }
    }

    return added;
}

void RefreshIconImage(const TrayWindow& window) {
    if (HICON icon = CopyAppIcon(window)) {
        auto data = IconData(window);
        data.uFlags |= NIF_ICON;
        data.hIcon = icon;
        Shell_NotifyIconW(NIM_MODIFY, &data);
        DestroyIcon(icon);
    }
}

void ScheduleIconRefresh(TrayWindow& window) {
    if (!g_iconRefreshPending) {
        g_iconRefreshPending = SetTimer(g_controller, kIconRefreshTimer, 250, nullptr) != 0;
    }
    if (g_iconRefreshPending && !window.iconRefreshes) {
        // A window may publish its real icon only after its first Show event.
        window.iconRefreshAt = GetTickCount64() + 250;
        window.iconRefreshes = window.browser && !window.iconAdded ? 10 : 2;
    }
}

void DeleteIcon(const TrayWindow& window) {
    auto data = IconData(window);
    Shell_NotifyIconW(NIM_DELETE, &data);
}

bool SetIconVisible(TrayWindow& window, bool visible) {
    if (window.iconAdded && window.iconVisible == visible) {
        return true;
    }

    if (window.iconAdded) {
        auto data = IconData(window);
        data.uFlags |= NIF_STATE;
        data.dwState = visible ? 0 : NIS_HIDDEN;
        data.dwStateMask = NIS_HIDDEN;
        if (visible) {
            data.uFlags |= NIF_TIP | NIF_SHOWTIP;
            wcsncpy_s(data.szTip, window.title.c_str(), _TRUNCATE);
        }

        if (Shell_NotifyIconW(NIM_MODIFY, &data)) {
            window.iconVisible = visible;
            if (visible) {
                ScheduleIconRefresh(window);
            }
            return true;
        }

        DeleteIcon(window);
        window.iconAdded = false;
        window.iconVisible = false;
    }

    if (!visible) {
        return true;
    }

    window.iconAdded = AddIcon(window);
    window.iconVisible = window.iconAdded;
    if (window.iconAdded || window.browser) {
        ScheduleIconRefresh(window);
    }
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
        auto data = IconData(window);
        data.uFlags |= NIF_TIP | NIF_SHOWTIP;
        wcsncpy_s(data.szTip, title, _TRUNCATE);
        Shell_NotifyIconW(NIM_MODIFY, &data);
        ScheduleIconRefresh(window);
    }
}

void RemoveStaleIcons() {
    std::erase_if(g_windows, [](const TrayWindow& window) {
        if (HasIconReservation(window)) {
            return false;
        }
        if (window.iconAdded) {
            DeleteIcon(window);
        }
        return true;
    });
}

std::optional<GUID> AllocateIconGuid(std::wstring path) {
    wchar_t hostPath[1024];
    DWORD hostLength = GetModuleFileNameW(nullptr, hostPath, ARRAYSIZE(hostPath));
    if (path.empty() || !hostLength || hostLength == ARRAYSIZE(hostPath)) {
        return std::nullopt;
    }

    // Explorer binds a GUID to the executable that registered the icon.
    path += L'|';
    path.append(hostPath, hostLength);
    int length = static_cast<int>(path.size());
    int normalizedLength = LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_UPPERCASE, path.data(), length,
                                         nullptr, 0, nullptr, nullptr, 0);
    if (!normalizedLength) {
        return std::nullopt;
    }

    constexpr std::wstring_view nameSpace = L"Windhawk.RememberAppsInTray.Icon/";
    std::wstring key(nameSpace);
    key.resize(key.size() + normalizedLength);
    if (!LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_UPPERCASE, path.data(), length, key.data() + nameSpace.size(),
                       normalizedLength, nullptr, nullptr, 0)) {
        return std::nullopt;
    }

    // Keep the first slot stable across launches, while allowing several windows of the same app.
    key += L'|';
    size_t prefixLength = key.size();
    BCRYPT_ALG_HANDLE algorithm{};
    if (!BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0))) {
        return std::nullopt;
    }

    std::optional<GUID> result;
    for (size_t slot = 0; slot <= g_windows.size(); ++slot) {
        key.resize(prefixLength);
        key += std::to_wstring(slot);
        std::array<UCHAR, 32> hash{};
        if (!BCRYPT_SUCCESS(BCryptHash(algorithm, nullptr, 0, reinterpret_cast<PUCHAR>(key.data()),
                                      static_cast<ULONG>(key.size() * sizeof(wchar_t)), hash.data(),
                                      static_cast<ULONG>(hash.size())))) {
            break;
        }

        GUID guid;
        std::memcpy(&guid, hash.data(), sizeof(guid));
        guid.Data3 = (guid.Data3 & 0x0FFF) | 0x8000;
        guid.Data4[0] = (guid.Data4[0] & 0x3F) | 0x80;
        if (std::ranges::none_of(g_windows, [&](const TrayWindow& window) {
                return window.iconGuid && IsEqualGUID(*window.iconGuid, guid);
            })) {
            result = guid;
            break;
        }
    }

    BCryptCloseAlgorithmProvider(algorithm, 0);
    return result;
}

TrayWindow* ReserveIcon(HWND hwnd) {
    auto window = std::ranges::find_if(g_windows, [hwnd](const TrayWindow& item) {
        return item.hwnd == hwnd && HasIconReservation(item);
    });
    if (window != g_windows.end()) {
        return &*window;
    }

    RemoveStaleIcons();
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

    auto path = GetWindowIdentity(hwnd).path;
    bool browser = IsBrowser(ExecutableName(path));
    g_windows.push_back({.hwnd = hwnd, .id = id, .iconGuid = AllocateIconGuid(std::move(path)), .browser = browser});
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
    bool wasVisible = window->iconVisible;
    if (!SetIconVisible(*window, true)) {
        // Keep the window accessible until there is a tray icon to bring it back.
        window->hideWhenIconReady = window->browser && window->iconRefreshes != 0;
        return window->hideWhenIconReady;
    }
    window->hideWhenIconReady = false;
    if (wasVisible) {
        RefreshIconImage(*window);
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

void RefreshMatchingWindows(bool hideOnStartup);

void ForgetRule(Rule rule) {
    auto rules = g_rules;
    if (!std::erase(rules, rule) || !SaveRules(std::move(rules))) {
        return;
    }

    for (auto& window : g_windows) {
        if (IsTracked(window.hwnd) && rule.Matches(GetWindowIdentity(window.hwnd))) {
            window.restoreRequested = RestoreWindow(window.hwnd);
        }
    }

    RefreshMatchingWindows(false);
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

        if (std::ranges::find(g_rules, rule) == g_rules.end()) {
            auto rules = g_rules;
            rules.push_back(std::move(rule));
            if (!SaveRules(std::move(rules))) {
                return;
            }

            RefreshMatchingWindows(false);
        }
    }

    if (action == Action::MinimizeToTray) {
        if ((!g_minimizeToTray || !IsRemembered(hwnd) || !HideWindow(hwnd)) && !IsTracked(hwnd)) {
            ShowWindowAsync(hwnd, SW_MINIMIZE);
        }
        return;
    }

    if (action == Action::CloseToTray) {
        if ((!g_closeToTray || !IsRemembered(hwnd) || !HideWindow(hwnd)) && !IsTracked(hwnd)) {
            PostMessageW(hwnd, WM_SYSCOMMAND, SC_CLOSE, 0);
        }
    } else {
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

bool GetDwmCloseBounds(HWND hwnd, RECT& bounds) {
    RECT window{};
    RECT buttons{};
    if (!GetWindowRect(hwnd, &window) ||
        FAILED(DwmGetWindowAttribute(hwnd, DWMWA_CAPTION_BUTTON_BOUNDS, &buttons, sizeof(buttons)))) {
        return false;
    }

    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    int buttonCount = (style & (WS_MINIMIZEBOX | WS_MAXIMIZEBOX)) ? 3 : (exStyle & WS_EX_CONTEXTHELP) ? 2 : 1;
    LONG closeWidth = (buttons.right - buttons.left) / buttonCount;
    if (exStyle & WS_EX_LAYOUTRTL) {
        buttons.right = buttons.left + closeWidth;
    } else {
        buttons.left = buttons.right - closeWidth;
    }

    OffsetRect(&buttons, window.left, window.top);
    return IntersectRect(&bounds, &buttons, &window);
}

LRESULT CaptionHit(HWND hwnd, POINT point, RECT& bounds) {
    TITLEBARINFOEX titlebar{};
    if (ReadTitleBar(hwnd, titlebar)) {
        // The individual DWM rectangles can be more accurate than a
        // cross-process WM_NCHITTEST at non-default DPI.
        if (IsOverTitleBarButton(titlebar, 2, point)) {
            bounds = titlebar.rgrect[2];
            return HTMINBUTTON;
        }
        if (IsOverTitleBarButton(titlebar, 3, point)) {
            bounds = titlebar.rgrect[3];
            return HTMAXBUTTON;
        }
        if (IsOverTitleBarButton(titlebar, 5, point)) {
            bounds = titlebar.rgrect[5];
            return HTCLOSE;
        }
    }

    LPARAM coordinates = MAKELPARAM(point.x, point.y);
    DWORD_PTR hit = HTNOWHERE;
    if (SendMessageTimeoutW(hwnd, WM_NCHITTEST, 0, coordinates,
                            SMTO_ABORTIFHUNG | SMTO_BLOCK | SMTO_ERRORONEXIT, 80, &hit)) {
        return hit;
    }

    return GetDwmCloseBounds(hwnd, bounds) && PtInRect(&bounds, point) ? HTCLOSE : HTNOWHERE;
}

LRESULT HitCaptionButton(HWND hwnd, POINT point, RECT& bounds) {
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
                    LRESULT hit = IsNearCaptionButtons(hwnd, point) ? CaptionHit(hwnd, point, bounds) : HTNOWHERE;
                    if (hit == HTMINBUTTON || hit == HTMAXBUTTON || hit == HTCLOSE) {
                        return hit;
                    }
                }

                int width = MulDiv(rule->buttonSize.cx ? rule->buttonSize.cx : 46, dpi, 96);
                int height = MulDiv(rule->buttonSize.cy ? rule->buttonSize.cy : 32, dpi, 96);
                if (width > 0 && y < height && x < width * 3 && frame.right - frame.left >= width * 3) {
                    constexpr LRESULT buttons[] = {HTCLOSE, HTMAXBUTTON, HTMINBUTTON};
                    LONG button = x / width;
                    LONG left = mirrored ? frame.left + button * width : frame.right - (button + 1) * width;
                    bounds = {left, frame.top, left + width, frame.top + height};
                    return buttons[button];
                }

                return HTNOWHERE;
            }
        }
    }

    return IsNearCaptionButtons(hwnd, point) && HasNativeCaption(hwnd) && IsTopLevelApp(hwnd)
               ? CaptionHit(hwnd, point, bounds)
               : HTNOWHERE;
}

void SetCaptionProbe(const CaptionProbe& probe) {
    AcquireSRWLockExclusive(&g_probeLock);
    g_captionProbe = probe;
    ReleaseSRWLockExclusive(&g_probeLock);
}

CaptionProbe GetCaptionProbe() {
    if (!TryAcquireSRWLockShared(&g_probeLock)) {
        return {};
    }

    CaptionProbe probe = g_captionProbe;
    ReleaseSRWLockShared(&g_probeLock);
    return probe;
}

void SetForegroundCloseProbe(const ForegroundCloseProbe& probe) {
    AcquireSRWLockExclusive(&g_foregroundCloseLock);
    g_foregroundCloseProbe = probe;
    ReleaseSRWLockExclusive(&g_foregroundCloseLock);
}

ForegroundCloseProbe GetForegroundCloseProbe() {
    if (!TryAcquireSRWLockShared(&g_foregroundCloseLock)) {
        return {};
    }

    ForegroundCloseProbe probe = g_foregroundCloseProbe;
    ReleaseSRWLockShared(&g_foregroundCloseLock);
    return probe;
}

void QueueForegroundCloseProbe() {
    SetForegroundCloseProbe({});
    if (g_closeToTray && HasRules() && !g_foregroundCloseProbePosted) {
        g_foregroundCloseProbePosted = PostMessageW(g_controller, kForegroundCloseProbeMessage, 0, 0);
    }
}

void UpdateForegroundCloseProbe() {
    g_foregroundCloseProbePosted = false;
    HWND hwnd = GetForegroundWindow();
    if (g_stopping || !g_closeToTray || !HasRules() || !IsTopLevelApp(hwnd) || !HasNativeCaption(hwnd) || IsIconic(hwnd)) {
        return;
    }

    Rule window = GetWindowIdentity(hwnd);
    if (!IsRemembered(window) || (g_hasGraphicalRules && FindGraphicalRule(window))) {
        return;
    }

    ForegroundCloseProbe probe{.hwnd = hwnd};
    TITLEBARINFOEX titlebar{};
    constexpr size_t closeButton = 5;
    constexpr DWORD unavailable = STATE_SYSTEM_UNAVAILABLE | STATE_SYSTEM_INVISIBLE | STATE_SYSTEM_OFFSCREEN;
    if (!GetWindowRect(hwnd, &probe.windowBounds)) {
        return;
    }

    if (ReadTitleBar(hwnd, titlebar) && !IsRectEmpty(&titlebar.rgrect[closeButton])) {
        if (titlebar.rgstate[closeButton] & unavailable ||
            !IntersectRect(&probe.buttonBounds, &probe.windowBounds, &titlebar.rgrect[closeButton])) {
            return;
        }
    } else if (!GetDwmCloseBounds(hwnd, probe.buttonBounds)) {
        return;
    }

    if (GetForegroundWindow() == hwnd) {
        SetForegroundCloseProbe(probe);
    }
}

void QueueCaptionProbe(POINT point) {
    uint64_t packed = (static_cast<uint64_t>(static_cast<uint32_t>(point.x)) << 32) | static_cast<uint32_t>(point.y);
    g_probePoint.store(packed);
    if (!g_probePosted.exchange(true) && !PostMessageW(g_controller, kCaptionProbeMessage, 0, 0)) {
        g_probePosted.store(false);
    }
}

void InvalidateCaptionProbe() {
    SetCaptionProbe({});
    POINT point;
    if (GetCursorPos(&point)) {
        QueueCaptionProbe(point);
    }
}

void UpdateCaptionProbe() {
    g_probePosted.store(false);
    if (g_stopping || g_inMenu) {
        return;
    }

    uint64_t packed = g_probePoint.load();
    POINT point{static_cast<LONG>(packed >> 32), static_cast<LONG>(packed)};
    HWND hwnd = GetAncestor(WindowFromPoint(point), GA_ROOT);
    CaptionProbe previous = GetCaptionProbe();
    if (previous.hwnd == hwnd && PtInRect(&previous.bounds, point)) {
        return;
    }

    CaptionProbe probe;
    probe.bounds = {point.x, point.y, point.x + 1, point.y + 1};
    LRESULT hit = HitCaptionButton(hwnd, point, probe.bounds);
    if (hit == HTCLOSE || hit == HTMAXBUTTON || hit == HTMINBUTTON) {
        probe.hwnd = hwnd;
        probe.thread = GetWindowThreadProcessId(hwnd, nullptr);
        switch (hit) {
            case HTCLOSE:
                probe.right = Action::Remember;
                if (g_closeToTray && IsRemembered(hwnd)) {
                    probe.left = Action::CloseToTray;
                }
                break;
            case HTMAXBUTTON:
                probe.right = Action::ToggleTopmost;
                break;
            case HTMINBUTTON:
                if (g_rightClickMinimize) {
                    probe.right = Action::Hide;
                }
                if (g_minimizeToTray && IsRemembered(hwnd)) {
                    probe.left = Action::MinimizeToTray;
                }
                break;
        }
    }

    // Discard the probe if the pointer moved to a different button while the target was busy.
    packed = g_probePoint.load();
    POINT latest{static_cast<LONG>(packed >> 32), static_cast<LONG>(packed)};
    SetCaptionProbe(PtInRect(&probe.bounds, latest) ? probe : CaptionProbe{});
}

LRESULT CALLBACK MouseHook(int code, WPARAM message, LPARAM data) {
    if (code != HC_ACTION) {
        return CallNextHookEx(nullptr, code, message, data);
    }

    POINT point = reinterpret_cast<const MSLLHOOKSTRUCT*>(data)->pt;
    if (message == WM_MOUSEMOVE) {
        QueueCaptionProbe(point);
        return CallNextHookEx(nullptr, code, message, data);
    }

    if (message != WM_RBUTTONDOWN && message != WM_RBUTTONUP &&
        message != WM_LBUTTONDOWN && message != WM_LBUTTONUP) {
        return CallNextHookEx(nullptr, code, message, data);
    }

    bool right = message == WM_RBUTTONDOWN || message == WM_RBUTTONUP;
    Gesture& gesture = right ? g_rightGesture : g_leftGesture;
    if (!right && message == WM_LBUTTONDOWN && !g_inMenu) {
        // Native Close must still work if the button-down beats the hover probe.
        ForegroundCloseProbe foreground = GetForegroundCloseProbe();
        if (foreground.hwnd && PtInRect(&foreground.buttonBounds, point) && GetForegroundWindow() == foreground.hwnd &&
            GetAncestor(WindowFromPoint(point), GA_ROOT) == foreground.hwnd) {
            gesture = {.hwnd = foreground.hwnd, .action = Action::CloseToTray, .foregroundCloseBounds = foreground.buttonBounds};
            return 1;
        }
    }

    CaptionProbe probe = GetCaptionProbe();
    auto action = right ? probe.right : probe.left;
    bool onButton = action && probe.thread && PtInRect(&probe.bounds, point) && !g_inMenu;
    if (message == WM_RBUTTONUP || message == WM_LBUTTONUP) {
        Gesture pressed = std::exchange(gesture, {});
        if (pressed.hwnd) {
            if (!IsRectEmpty(&pressed.foregroundCloseBounds)) {
                if (!g_inMenu && PtInRect(&pressed.foregroundCloseBounds, point) && GetForegroundWindow() == pressed.hwnd) {
                    PostMessageW(g_controller, kForegroundCloseGestureMessage, reinterpret_cast<WPARAM>(pressed.hwnd),
                                 MAKELPARAM(point.x, point.y));
                }
            } else if (onButton && probe.hwnd == pressed.hwnd && probe.thread == pressed.thread && action == pressed.action) {
                PostMessageW(g_controller, kGestureMessage, static_cast<WPARAM>(pressed.action),
                             reinterpret_cast<LPARAM>(pressed.hwnd));
            }
            return 1;
        }
    } else if (onButton && GetAncestor(WindowFromPoint(point), GA_ROOT) == probe.hwnd) {
        gesture = {probe.hwnd, probe.thread, *action};
        return 1;
    } else {
        QueueCaptionProbe(point);
    }

    return CallNextHookEx(nullptr, code, message, data);
}

struct HookStartup {
    HANDLE ready;
    bool installed;
};

DWORD WINAPI MouseHookThread(void* context) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    auto& startup = *static_cast<HookStartup*>(context);
    MSG message;
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, MouseHook, GetModuleHandleW(nullptr), 0);
    startup.installed = hook != nullptr;
    SetEvent(startup.ready);
    if (!hook) {
        return 1;
    }

    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        DispatchMessageW(&message);
    }

    UnhookWindowsHookEx(hook);
    return 0;
}

bool StartMouseHook() {
    HookStartup startup{CreateEventW(nullptr, FALSE, FALSE, nullptr), false};
    if (!startup.ready) {
        return false;
    }

    g_hookThread = CreateThread(nullptr, 0, MouseHookThread, &startup, 0, &g_hookThreadId);
    if (g_hookThread) {
        WaitForSingleObject(startup.ready, INFINITE);
    }
    CloseHandle(startup.ready);
    return startup.installed;
}

void QueueMinimize(HWND hwnd) {
    if (g_minimizeToTray && IsAppWindow(hwnd) && !IsTracked(hwnd) && IsRemembered(hwnd) &&
        std::ranges::find(g_pendingMinimizes, hwnd, &PendingMinimize::hwnd) == g_pendingMinimizes.end()) {
        g_pendingMinimizes.push_back({hwnd, GetWindowThreadProcessId(hwnd, nullptr), GetTickCount64() + 1000});
        SetTimer(g_controller, kMinimizeTimer, 75, nullptr);
    }
}

void FinishPendingMinimizes() {
    ULONGLONG now = GetTickCount64();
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
    if (g_pendingMinimizes.empty()) {
        KillTimer(g_controller, kMinimizeTimer);
    }
}

void UpdateTrayWindow(TrayWindow& window) {
    HWND hwnd = window.hwnd;
    if (IsTracked(hwnd)) {
        window.observedHidden |= !IsWindowVisible(hwnd);
        if (IsHiddenOrHiding(window)) {
            SetIconVisible(window, true);
            window.taskbarButtonHidden = false;
            return;
        }

        RemovePropW(hwnd, kHiddenProperty);
    }

    // Keep the same notification-area entry between hide/restore cycles.
    SetIconVisible(window, window.keepIconVisible);
    if (g_taskbarList && IsWindowVisible(hwnd)) {
        if (window.hideTaskbarButton && window.iconVisible && !window.taskbarButtonHidden) {
            window.taskbarButtonHidden = SUCCEEDED(g_taskbarList->DeleteTab(hwnd));
        } else if (!window.hideTaskbarButton && window.taskbarButtonHidden) {
            window.taskbarButtonHidden = FAILED(g_taskbarList->AddTab(hwnd));
        }
    } else if (!IsWindowVisible(hwnd)) {
        window.taskbarButtonHidden = false;
    }
}

void RefreshPendingIcons() {
    ULONGLONG now = GetTickCount64();
    bool pending = false;
    for (auto& window : g_windows) {
        if (!window.iconRefreshes) {
            continue;
        }
        if (!HasIconReservation(window) ||
            (!window.iconVisible && !window.keepIconVisible && !window.hideWhenIconReady && !IsTracked(window.hwnd))) {
            window.iconRefreshes = 0;
            window.hideWhenIconReady = false;
            continue;
        }
        if (now >= window.iconRefreshAt) {
            --window.iconRefreshes;
            window.iconRefreshAt = now + 1000;
            if (window.iconVisible) {
                RefreshIconImage(window);
            } else if (!window.iconAdded && AddIcon(window)) {
                window.iconAdded = true;
                window.iconVisible = true;
                window.iconRefreshes = 0;
                if (std::exchange(window.hideWhenIconReady, false) && IsWindowVisible(window.hwnd)) {
                    HideWindow(window.hwnd);
                }
                UpdateTrayWindow(window);
            } else if (!window.iconRefreshes) {
                window.hideWhenIconReady = false;
                if (IsTracked(window.hwnd)) {
                    window.restoreRequested = RestoreWindow(window.hwnd);
                }
            }
        }
        pending |= window.iconRefreshes != 0;
    }

    if (!pending) {
        KillTimer(g_controller, kIconRefreshTimer);
        g_iconRefreshPending = false;
    }
}

void UpdateMatchingWindow(HWND hwnd, bool hideOnStartup = false) {
    auto item = std::ranges::find(g_windows, hwnd, &TrayWindow::hwnd);
    TrayWindow* tray = item != g_windows.end() && HasIconReservation(*item) ? &*item : nullptr;
    bool matching = (g_keepIconsVisible || g_hideFromTaskbar || hideOnStartup) &&
                    (IsTracked(hwnd) || IsAppWindow(hwnd)) && IsRemembered(hwnd);
    bool hideTaskbarButton = matching && g_hideFromTaskbar && g_taskbarList;
    bool keepIconVisible = matching && (g_keepIconsVisible || hideTaskbarButton);
    if (!tray && keepIconVisible) {
        tray = ReserveIcon(hwnd);
    }
    if (tray) {
        tray->hideTaskbarButton = hideTaskbarButton;
        tray->keepIconVisible = keepIconVisible;
        if (tray->keepIconVisible || IsTracked(hwnd)) {
            RefreshIconTitle(*tray);
        }
        UpdateTrayWindow(*tray);
    }
    if (matching && hideOnStartup && !IsTracked(hwnd)) {
        HideWindow(hwnd);
    }
}

BOOL CALLBACK RefreshWindow(HWND hwnd, LPARAM hideOnStartup) {
    UpdateMatchingWindow(hwnd, hideOnStartup != 0);
    return TRUE;
}

void RefreshMatchingWindows(bool hideOnStartup) {
    RemoveStaleIcons();
    EnumWindows(RefreshWindow, hideOnStartup);
    QueueForegroundCloseProbe();
    InvalidateCaptionProbe();
}

void CALLBACK OnWindowEvent(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG object, LONG child, DWORD, DWORD) {
    if (!hwnd || hwnd == g_controller || object != OBJID_WINDOW || child != CHILDID_SELF || g_stopping) {
        return;
    }

    if (event == EVENT_OBJECT_DESTROY) {
        std::erase_if(g_windows, [hwnd](const TrayWindow& window) {
            if (window.hwnd != hwnd) {
                return false;
            }
            if (window.iconAdded) {
                DeleteIcon(window);
            }
            return true;
        });
        if (GetCaptionProbe().hwnd == hwnd) {
            InvalidateCaptionProbe();
        }
        if (GetForegroundCloseProbe().hwnd == hwnd) {
            QueueForegroundCloseProbe();
        }
        return;
    }

    if (event == EVENT_OBJECT_LOCATIONCHANGE) {
        if (GetCaptionProbe().hwnd == hwnd) {
            InvalidateCaptionProbe();
        }
        if (g_closeToTray && HasRules() && GetForegroundWindow() == hwnd) {
            RECT current{};
            ForegroundCloseProbe probe = GetForegroundCloseProbe();
            if (GetWindowRect(hwnd, &current) && !EqualRect(&current, &probe.windowBounds)) {
                QueueForegroundCloseProbe();
            }
        }
        return;
    }

    if (GetAncestor(hwnd, GA_ROOT) != hwnd) {
        return;
    }

    if (event == EVENT_SYSTEM_MINIMIZESTART) {
        QueueMinimize(hwnd);
    } else if (event != EVENT_SYSTEM_FOREGROUND) {
        if (event == EVENT_OBJECT_HIDE) {
            auto item = std::ranges::find(g_windows, hwnd, &TrayWindow::hwnd);
            if (item != g_windows.end() && HasIconReservation(*item) && IsTracked(hwnd)) {
                item->observedHidden = true;
            }
        }
        UpdateMatchingWindow(hwnd);
    }

    if (event != EVENT_OBJECT_NAMECHANGE || GetCaptionProbe().hwnd == hwnd) {
        InvalidateCaptionProbe();
    }
    if (event == EVENT_SYSTEM_FOREGROUND || GetForegroundWindow() == hwnd || GetForegroundCloseProbe().hwnd == hwnd) {
        QueueForegroundCloseProbe();
    }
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
    InvalidateCaptionProbe();
    PostMessageW(g_controller, WM_NULL, 0, 0);
    DestroyMenu(menu);
    return g_stopping ? 0 : command;
}

bool CopyRuleToClipboard(const Rule& rule) {
    std::wstring text = FormatSavedRule(rule);
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, (text.size() + 1) * sizeof(wchar_t));
    if (!memory) {
        return false;
    }

    auto* buffer = static_cast<wchar_t*>(GlobalLock(memory));
    if (!buffer) {
        GlobalFree(memory);
        return false;
    }

    std::copy_n(text.c_str(), text.size() + 1, buffer);
    GlobalUnlock(memory);
    bool copied = false;
    if (OpenClipboard(g_controller)) {
        copied = EmptyClipboard() && SetClipboardData(CF_UNICODETEXT, memory);
        CloseClipboard();
    }

    if (!copied) {
        GlobalFree(memory);
    }
    return copied;
}

void OnTrayIcon(UINT id, UINT event, POINT point) {
    bool select = event == WM_LBUTTONUP || event == NIN_KEYSELECT;
    if ((event != WM_CONTEXTMENU && !select) || g_inMenu) {
        return;
    }

    auto item = std::ranges::find(g_windows, id, &TrayWindow::id);
    if (item == g_windows.end() || !item->iconVisible || !HasIconReservation(*item)) {
        return;
    }

    if (event == WM_CONTEXTMENU) {
        NOTIFYICONIDENTIFIER icon{.cbSize = sizeof(icon), .hWnd = g_controller, .uID = id};
        if (item->iconGuid) {
            icon.guidItem = *item->iconGuid;
        }
        RECT bounds{};
        if (SUCCEEDED(Shell_NotifyIconGetRect(&icon, &bounds))) {
            point = {bounds.left, bounds.top};
        } else {
            GetCursorPos(&point);
        }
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
            AppendMenuW(menu, MF_STRING, 5, L"Copy rule");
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
        case 3:
        case 5: {
            auto rule = FindSavedRule(GetWindowIdentity(hwnd));
            if (rule != g_rules.end()) {
                if (command == 3) {
                    ForgetRule(*rule);
                } else if (!CopyRuleToClipboard(*rule)) {
                    Wh_Log(L"Could not copy the saved rule to the clipboard");
                }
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
            HWND target = reinterpret_cast<HWND>(lParam);
            auto item = std::ranges::find(g_windows, target, &TrayWindow::hwnd);
            if (item != g_windows.end() && HasIconReservation(*item)) {
                item->taskbarButtonHidden = false;
            }
            UpdateMatchingWindow(target);
        }
        return 0;
    }

    if (g_taskbarCreated && message == g_taskbarCreated) {
        for (auto& window : g_windows) {
            window.iconAdded = false;
            window.iconVisible = false;
            window.taskbarButtonHidden = false;
        }

        RefreshMatchingWindows(false);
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
        case kCaptionProbeMessage:
            UpdateCaptionProbe();
            return 0;
        case kForegroundCloseProbeMessage:
            UpdateForegroundCloseProbe();
            return 0;
        case kForegroundCloseGestureMessage: {
            HWND target = reinterpret_cast<HWND>(wParam);
            POINT point{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            // Check for an overlapping window on the controller, off the input path.
            if (!g_stopping && GetAncestor(WindowFromPoint(point), GA_ROOT) == target) {
                HandleGesture(target, Action::CloseToTray);
            }
            return 0;
        }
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
                KillTimer(hwnd, kMinimizeTimer);
            }

            g_closeToTray = Wh_GetIntSetting(L"closeToTray");
            g_keepIconsVisible = Wh_GetIntSetting(L"keepIconsVisible");
            g_hideFromTaskbar = Wh_GetIntSetting(L"hideFromTaskbar");
            g_peekOnClick = Wh_GetIntSetting(L"peekOnClick");
            if (!Wh_GetIntSetting(L"hideOnStartup")) {
                KillTimer(hwnd, kStartupTimer);
            }
            LoadApplicationRules();
            RefreshMatchingWindows(false);
            return 0;
        case kStopMessage:
            g_stopping = true;
            if (g_inMenu) {
                EndMenu();
            }
            PostQuitMessage(0);
            return 0;
        case WM_TIMER:
            if (!g_stopping) {
                if (wParam == kMinimizeTimer) {
                    FinishPendingMinimizes();
                } else if (wParam == kStartupTimer) {
                    KillTimer(hwnd, kStartupTimer);
                    RefreshMatchingWindows(true);
                } else if (wParam == kIconRefreshTimer) {
                    RefreshPendingIcons();
                }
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
    constexpr std::array eventRanges{
        std::pair{EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
        std::pair{EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZESTART},
        std::pair{EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE},
        std::pair{EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE},
        std::pair{EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
    };
    std::array<HWINEVENTHOOK, eventRanges.size()> windowHooks{};
    // Explorer can be at a lower integrity level than the tool host.
    if (g_controller && g_taskbarCreated &&
        ChangeWindowMessageFilterEx(g_controller, kTrayMessage, MSGFLT_ALLOW, nullptr) &&
        ChangeWindowMessageFilterEx(g_controller, g_taskbarCreated, MSGFLT_ALLOW, nullptr)) {
        for (size_t i = 0; i < eventRanges.size(); ++i) {
            auto [first, last] = eventRanges[i];
            windowHooks[i] = SetWinEventHook(first, last, nullptr, OnWindowEvent, 0, 0,
                                            WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        }
    }

    if (std::ranges::all_of(windowHooks, [](HWINEVENTHOOK hook) { return hook != nullptr; }) && StartMouseHook()) {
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

        LoadRules();
        EnumWindows(RecoverWindow, 0);
        SendMessageW(g_controller, kSettingsMessage, 0, 0);
        if (Wh_GetIntSetting(L"hideOnStartup")) {
            SetTimer(g_controller, kStartupTimer, GetTickCount64() < 300000 ? 11000 : 150, nullptr);
        }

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

    if (g_hookThread) {
        PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hookThread, INFINITE);
        CloseHandle(g_hookThread);
    }

    for (HWINEVENTHOOK hook : windowHooks) {
        if (hook) {
            UnhookWinEvent(hook);
        }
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
                DeleteIcon(window);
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
