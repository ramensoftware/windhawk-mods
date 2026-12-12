// ==WindhawkMod==
// @id              icloud-reminders-notification-center
// @name            iCloud Reminders in Notification Center
// @description     Shows your Apple/iCloud Reminders, with tabs, between the notifications and the calendar
// @description:pt-BR Mostra seus Lembretes da Apple/iCloud, com abas, entre as notificações e o calendário
// @version         1.1
// @author          Gabriel Gularte
// @github          https://github.com/gabrielfgularte
// @include         ShellExperienceHost.exe
// @include         ShellHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lgdi32
// @license         GPL-3.0-only
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# iCloud Reminders in Notification Center

Adds a card with your Apple Reminders to the Windows 11 notification center
(Win+N), between the notification list and the calendar, with tabs to filter
by smart list (Urgent, Today, Scheduled, Flagged, All, Completed) or by any of
your own lists.

![Reminders card in the notification center](https://raw.githubusercontent.com/gabrielfgularte/icloud-reminders-for-windows/main/docs/screenshot.png)

## How it works

Apple has no public Reminders API on Windows, and current iCloud Reminders no
longer sync over CalDAV. So the mod comes with a small Python **collector**
that signs in to iCloud (with two-factor authentication), keeps a local copy of
your reminders up to date every couple of minutes and writes a
`reminders.json` file. The mod only **reads** that file: it never talks to the
network and never sees your Apple ID.

Collector, setup guide and source code:
https://github.com/gabrielfgularte/icloud-reminders-for-windows

Quick setup (Python 3.10+):

1. `py -m pip install -r requirements.txt`
2. `py reminders_collector.py login` (Apple ID, password, then the 2FA code)
3. `py reminders_collector.py test`
4. `py reminders_collector.py install` (lets the notification center read
   the data folder and starts the collector with Windows)

## Tabs and order

Tabs and their order are set in this mod's **Settings**. Each tab is a smart
list or one of your lists (type "List" + the list name as shown in the
Reminders app). Default: Urgent, Today, Scheduled, All. Add "Completed" if you
want it.

Reminders keep the order you see in the Reminders app: each list's manual
order, and the order you arranged by dragging in smart lists such as Today.

Click the card title or a reminder to open iCloud Reminders.

## Notes

- Read-only for now: complete or edit reminders in the Reminders app or on
  icloud.com. See the roadmap in the repository.
- The collector uses iCloud's unofficial web API (through pyicloud), which
  Apple may change.
- Windows updates can change the notification center. If the card stops
  showing up, enable logging and look for "Card inserted" in the mod log.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- tabs:
  - - type: urgent
      $name: Tab
      $name:pt-BR: Aba
      $options:
      - urgent: Urgent
      - today: Today
      - scheduled: Scheduled
      - flagged: Flagged
      - all: All
      - completed: Completed
      - list: List (enter the name below)
      $options:pt-BR:
      - urgent: Urgente
      - today: Hoje
      - scheduled: Programados
      - flagged: Sinalizados
      - all: Todos
      - completed: Concluídos
      - list: Lista (digite o nome abaixo)
    - list: ""
      $name: List name (only for "List")
      $name:pt-BR: Nome da lista (só para "Lista")
  - - type: today
    - list: ""
  - - type: scheduled
    - list: ""
  - - type: all
    - list: ""
  $name: Tabs (in display order)
  $name:pt-BR: Abas (na ordem de exibição)
  $description: The first tab opens by default. Add, remove or reorder entries to change the tabs.
  $description:pt-BR: A primeira aba abre por padrão. Adicione, remova ou reordene os itens para mudar as abas.
- appendAllLists: false
  $name: Also add a tab for every iCloud list
  $name:pt-BR: Adicionar também uma aba para cada lista do iCloud
  $description: Appended after the tabs above, in the same order as in the Reminders app.
  $description:pt-BR: Entram depois das abas acima, na mesma ordem do app Lembretes.
- hideEmptyTabs: false
  $name: Hide tabs with no reminders
  $name:pt-BR: Esconder abas sem lembretes
- showTabCounts: true
  $name: Show counts on tabs
  $name:pt-BR: Mostrar a quantidade nas abas
- showListName: true
  $name: Show the list name under each reminder
  $name:pt-BR: Mostrar o nome da lista em cada lembrete
- hideWhenEmpty: false
  $name: Hide the card when there are no open reminders
  $name:pt-BR: Esconder o cartão quando não houver lembretes pendentes
- maxHeight: 240
  $name: Maximum list height (px, 0 = unlimited)
  $name:pt-BR: Altura máxima da lista (px, 0 = sem limite)
- title: ""
  $name: Card title (empty = "Reminders")
  $name:pt-BR: Título do cartão (vazio = "Lembretes")
- staleMinutes: 30
  $name: Warn when data is older than (minutes, 0 = never)
  $name:pt-BR: Avisar quando os dados tiverem mais de (minutos, 0 = nunca)
- openUrl: https://www.icloud.com/reminders/
  $name: Link opened when clicking the title or a reminder
  $name:pt-BR: Link aberto ao clicar no título ou num lembrete
- jsonPath: ""
  $name: Path to reminders.json (empty = default)
  $name:pt-BR: Caminho do reminders.json (vazio = padrão)
  $description: Default is %USERPROFILE%\AppData\Local\iCloudRemindersForWindows\reminders.json
  $description:pt-BR: O padrão é %USERPROFILE%\AppData\Local\iCloudRemindersForWindows\reminders.json
*/
// ==/WindhawkModSettings==

// Reaching the notification center's XAML tree (hooking CreateWindowInBand(Ex),
// running code on the CoreWindow's UI thread and walking the tree from
// Window::Current()) follows the approach of the "Agenda in Calendar View" and
// "Windows 11 Notification Center Styler" mods.
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU General Public License as published by the Free
// Software Foundation, version 3 of the License.

#include <windows.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <mutex>
#include <cstdio>
#include <cmath>
#include <climits>
#include <cwctype>
#include <cwchar>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.h>

#include <windhawk_utils.h>

namespace wf = winrt::Windows::Foundation;
namespace wdj = winrt::Windows::Data::Json;
namespace ws = winrt::Windows::System;
namespace wu = winrt::Windows::UI;
namespace wuc = winrt::Windows::UI::Core;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxs = winrt::Windows::UI::Xaml::Shapes;

constexpr wchar_t kCardName[] = L"ICloudRemindersCard";

// ------------------------------------------------------------ localization

struct Strings {
    const wchar_t* title;
    const wchar_t* smart[6];  // Urgent, Today, Scheduled, Flagged, All, Completed
    const wchar_t* empty;
    const wchar_t* fileMissing;
    const wchar_t* accessDenied;
    const wchar_t* readError;
    const wchar_t* invalidFile;
    const wchar_t* oldFormat;
    const wchar_t* updateFailed;
    const wchar_t* stale;    // %d = minutes
    const wchar_t* updated;  // %ls = time of the last sync
};

const Strings kEnglish = {
    L"Reminders",
    {L"Urgent", L"Today", L"Scheduled", L"Flagged", L"All", L"Completed"},
    L"Nothing here",
    L"The collector hasn't run yet (reminders.json not found).",
    L"No permission to read reminders.json. Run: reminders_collector.py install",
    L"Could not read reminders.json (error %u).",
    L"reminders.json is invalid.",
    L"reminders.json is from an older collector version. Update the collector.",
    L"Update failed.",
    L"Out of date: the collector stopped %d min ago.",
    L"Updated %ls",
};

const Strings kPortuguese = {
    L"Lembretes",
    {L"Urgente", L"Hoje", L"Programados", L"Sinalizados", L"Todos", L"Concluídos"},
    L"Nada por aqui",
    L"O coletor ainda não rodou (reminders.json não encontrado).",
    L"Sem permissão para ler o reminders.json. Rode: reminders_collector.py install",
    L"Não consegui ler o reminders.json (erro %u).",
    L"O reminders.json é inválido.",
    L"O reminders.json é de uma versão antiga do coletor. Atualize o coletor.",
    L"Falha ao atualizar.",
    L"Desatualizado: o coletor parou há %d min.",
    L"Atualizado às %ls",
};

// ---------------------------------------------------------------- settings

enum class TabType { Urgent, Today, Scheduled, Flagged, All, Completed, List };

struct TabSetting {
    TabType type;
    std::wstring listName;
};

struct Settings {
    const Strings* str = &kEnglish;  // follows the Windows display language
    std::vector<TabSetting> tabs;
    bool appendAllLists = false;
    bool hideEmptyTabs = false;
    bool showTabCounts = true;
    bool showListName = true;
    bool hideWhenEmpty = false;
    int maxHeight = 240;
    std::wstring title;
    int staleMinutes = 30;
    std::wstring openUrl;
    std::wstring jsonPath;
};

// Settings are loaded on Windhawk's thread and read on the UI thread, so they
// are published as an immutable snapshot. The UI thread takes a snapshot when it
// renders (see S()) and uses it until the next render.
std::mutex g_settingsMutex;
std::shared_ptr<const Settings> g_settingsSnapshot;

std::shared_ptr<const Settings> CurrentSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settingsSnapshot;
}

bool ParseTabType(std::wstring const& s, TabType& out) {
    static const std::pair<const wchar_t*, TabType> kMap[] = {
        {L"urgent", TabType::Urgent},       {L"today", TabType::Today},
        {L"scheduled", TabType::Scheduled}, {L"flagged", TabType::Flagged},
        {L"all", TabType::All},             {L"completed", TabType::Completed},
        {L"list", TabType::List},
    };
    for (auto const& [name, type] : kMap) {
        if (s == name) {
            out = type;
            return true;
        }
    }
    return false;
}

void LoadSettings() {
    auto settings = std::make_shared<Settings>();
    Settings& cfg = *settings;

    LANGID lang = GetUserDefaultUILanguage();
    cfg.str = PRIMARYLANGID(lang) == LANG_PORTUGUESE ? &kPortuguese : &kEnglish;

    for (int i = 0; i < 32; i++) {
        auto type = WindhawkUtils::StringSetting::make(L"tabs[%d].type", i);
        std::wstring typeStr = type.get();
        if (typeStr.empty()) break;
        TabSetting tab;
        if (!ParseTabType(typeStr, tab.type)) continue;
        if (tab.type == TabType::List) {
            auto name = WindhawkUtils::StringSetting::make(L"tabs[%d].list", i);
            tab.listName = name.get();
            if (tab.listName.empty()) continue;
        }
        cfg.tabs.push_back(std::move(tab));
    }

    cfg.appendAllLists = Wh_GetIntSetting(L"appendAllLists") != 0;
    cfg.hideEmptyTabs = Wh_GetIntSetting(L"hideEmptyTabs") != 0;
    cfg.showTabCounts = Wh_GetIntSetting(L"showTabCounts") != 0;
    cfg.showListName = Wh_GetIntSetting(L"showListName") != 0;
    cfg.hideWhenEmpty = Wh_GetIntSetting(L"hideWhenEmpty") != 0;
    cfg.maxHeight = std::max(0, Wh_GetIntSetting(L"maxHeight"));
    cfg.staleMinutes = std::max(0, Wh_GetIntSetting(L"staleMinutes"));

    auto title = WindhawkUtils::StringSetting::make(L"title");
    cfg.title = title.get();
    if (cfg.title.empty()) cfg.title = cfg.str->title;

    auto url = WindhawkUtils::StringSetting::make(L"openUrl");
    cfg.openUrl = url.get();

    auto path = WindhawkUtils::StringSetting::make(L"jsonPath");
    std::wstring p = path.get();
    if (p.empty()) p = L"%USERPROFILE%\\AppData\\Local\\iCloudRemindersForWindows\\reminders.json";
    wchar_t expanded[MAX_PATH * 2];
    DWORD n = ExpandEnvironmentStringsW(p.c_str(), expanded, ARRAYSIZE(expanded));
    cfg.jsonPath = (n > 0 && n <= ARRAYSIZE(expanded)) ? expanded : p;

    Wh_Log(L"%zu configured tabs, data file: %s", cfg.tabs.size(), cfg.jsonPath.c_str());

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settingsSnapshot = std::move(settings);
}

// -------------------------------------------------------------------- data

struct Item {
    std::wstring title, listId, listName, color, dueText, completedText, dueDay;
    bool allDay = false;
    // Position in smart lists you arranged by hand in the app ("today" -> 3).
    std::vector<std::pair<std::wstring, int>> smartPos;
    long long dueTs = 0, completedTs = 0, createdTs = 0;  // 0 = none
    int listIndex = 0, pos = 0, priority = 0;
    bool overdue = false, today = false, scheduled = false, flagged = false, urgent = false,
         completed = false;
};

struct ListInfo {
    std::wstring id, name, color, sorting;
};

struct Data {
    bool ok = false;
    std::wstring error;
    std::wstring status, message, updatedText, updatedAt;
    long long updatedTs = 0;  // Unix time of the last sync (0 = not in the file)
    std::vector<ListInfo> lists;
    std::vector<Item> items;
};

std::wstring Utf8ToWide(std::string const& s) {
    if (s.empty()) return {};
    int len = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring w(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), w.data(), len);
    return w;
}

std::wstring Format(const wchar_t* fmt, long long value) {
    wchar_t buf[512];
    swprintf(buf, ARRAYSIZE(buf), fmt, (int)value);
    return buf;
}

bool EqualsIgnoreCase(std::wstring const& a, std::wstring const& b) {
    return CompareStringOrdinal(a.c_str(), (int)a.size(), b.c_str(), (int)b.size(), TRUE) ==
           CSTR_EQUAL;
}

std::wstring GetStr(wdj::JsonObject const& o, wchar_t const* key) {
    try {
        if (o.HasKey(key)) {
            auto v = o.GetNamedValue(key);
            if (v.ValueType() == wdj::JsonValueType::String) return std::wstring(v.GetString());
        }
    } catch (...) {
    }
    return {};
}

bool GetBool(wdj::JsonObject const& o, wchar_t const* key) {
    try {
        if (o.HasKey(key)) {
            auto v = o.GetNamedValue(key);
            if (v.ValueType() == wdj::JsonValueType::Boolean) return v.GetBoolean();
        }
    } catch (...) {
    }
    return false;
}

long long GetInt64(wdj::JsonObject const& o, wchar_t const* key) {
    try {
        if (o.HasKey(key)) {
            auto v = o.GetNamedValue(key);
            if (v.ValueType() == wdj::JsonValueType::Number) return (long long)v.GetNumber();
        }
    } catch (...) {
    }
    return 0;
}

int GetInt(wdj::JsonObject const& o, wchar_t const* key) {
    try {
        if (o.HasKey(key)) {
            auto v = o.GetNamedValue(key);
            if (v.ValueType() == wdj::JsonValueType::Number) return (int)v.GetNumber();
        }
    } catch (...) {
    }
    return 0;
}

bool ReadFileUtf8(std::wstring const& path, std::string& out, DWORD& err) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        err = GetLastError();
        return false;
    }
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(h, &size) || size.QuadPart > 8 * 1024 * 1024) {
        err = ERROR_FILE_TOO_LARGE;
        CloseHandle(h);
        return false;
    }
    out.resize((size_t)size.QuadPart);
    DWORD read = 0;
    BOOL ok = out.empty() ? TRUE : ReadFile(h, out.data(), (DWORD)out.size(), &read, nullptr);
    err = ok ? 0 : GetLastError();
    CloseHandle(h);
    if (!ok) return false;
    out.resize(read);
    if (out.size() >= 3 && (unsigned char)out[0] == 0xEF && (unsigned char)out[1] == 0xBB &&
        (unsigned char)out[2] == 0xBF) {
        out.erase(0, 3);  // UTF-8 BOM
    }
    return true;
}

Data LoadData(Settings const& cfg) {
    Data d;
    std::string raw;
    DWORD err = 0;
    if (!ReadFileUtf8(cfg.jsonPath, raw, err)) {
        if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND) {
            d.error = cfg.str->fileMissing;
        } else if (err == ERROR_ACCESS_DENIED) {
            d.error = cfg.str->accessDenied;
        } else {
            d.error = Format(cfg.str->readError, err);
        }
        Wh_Log(L"Read failed (%u): %s", err, cfg.jsonPath.c_str());
        return d;
    }

    wdj::JsonObject root{nullptr};
    if (!wdj::JsonObject::TryParse(Utf8ToWide(raw), root) || !root) {
        d.error = cfg.str->invalidFile;
        return d;
    }
    if (GetInt(root, L"version") < 2) {
        d.error = cfg.str->oldFormat;
        return d;
    }

    d.ok = true;
    d.status = GetStr(root, L"status");
    d.message = GetStr(root, L"message");
    d.updatedText = GetStr(root, L"updated_text");
    d.updatedAt = GetStr(root, L"updated_at");
    d.updatedTs = GetInt64(root, L"updated_ts");

    try {
        if (root.HasKey(L"lists")) {
            auto arr = root.GetNamedArray(L"lists");
            for (uint32_t i = 0; i < arr.Size(); i++) {
                auto v = arr.GetAt(i);
                if (v.ValueType() != wdj::JsonValueType::Object) continue;
                auto o = v.GetObject();
                d.lists.push_back({GetStr(o, L"id"), GetStr(o, L"name"), GetStr(o, L"color"),
                                   GetStr(o, L"sorting")});
            }
        }
        if (root.HasKey(L"items")) {
            auto arr = root.GetNamedArray(L"items");
            for (uint32_t i = 0; i < arr.Size(); i++) {
                auto v = arr.GetAt(i);
                if (v.ValueType() != wdj::JsonValueType::Object) continue;
                auto o = v.GetObject();
                Item it;
                it.title = GetStr(o, L"title");
                it.listId = GetStr(o, L"list_id");
                it.listName = GetStr(o, L"list");
                it.color = GetStr(o, L"color");
                it.dueText = GetStr(o, L"due_text");
                it.completedText = GetStr(o, L"completed_text");
                it.overdue = GetBool(o, L"overdue");
                it.today = GetBool(o, L"today");
                it.scheduled = GetBool(o, L"scheduled");
                it.flagged = GetBool(o, L"flagged");
                it.urgent = GetBool(o, L"urgent");
                it.completed = GetBool(o, L"completed");
                it.dueTs = GetInt64(o, L"due_ts");
                it.dueDay = GetStr(o, L"due_day");
                it.allDay = GetBool(o, L"all_day");
                it.completedTs = GetInt64(o, L"completed_ts");
                it.createdTs = GetInt64(o, L"created_ts");
                it.listIndex = GetInt(o, L"list_index");
                it.pos = GetInt(o, L"pos");
                it.priority = GetInt(o, L"priority");
                try {
                    if (o.HasKey(L"smart_pos")) {
                        auto sp = o.GetNamedValue(L"smart_pos");
                        if (sp.ValueType() == wdj::JsonValueType::Object) {
                            for (auto const& kv : sp.GetObject()) {
                                if (kv.Value().ValueType() == wdj::JsonValueType::Number) {
                                    it.smartPos.emplace_back(std::wstring(kv.Key()),
                                                             (int)kv.Value().GetNumber());
                                }
                            }
                        }
                    }
                } catch (...) {
                }
                d.items.push_back(std::move(it));
            }
        }
    } catch (...) {
    }
    return d;
}

// Minutes since the last sync. Uses "updated_ts" (Unix time) when the file has
// it; older collectors only wrote "updated_at", an ISO timestamp such as
// "2026-12-01T10:30:00-03:00" (fractional seconds and a missing offset, which
// means local time, are handled too).
long long NowUnix() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER u{{ft.dwLowDateTime, ft.dwHighDateTime}};
    return (long long)(u.QuadPart / 10000000ULL) - 11644473600LL;
}

bool ParseIsoToUnix(std::wstring const& iso, long long& out) {
    int Y, M, D, h, m, s, used = 0;
    if (swscanf(iso.c_str(), L"%d-%d-%dT%d:%d:%d%n", &Y, &M, &D, &h, &m, &s, &used) < 6 ||
        used <= 0) {
        return false;
    }
    const wchar_t* rest = iso.c_str() + used;
    if (*rest == L'.' || *rest == L',') {  // fractional seconds
        rest++;
        while (iswdigit(*rest)) rest++;
    }
    SYSTEMTIME st{(WORD)Y, (WORD)M, 0, (WORD)D, (WORD)h, (WORD)m, (WORD)s, 0};
    if (*rest == L'Z' || *rest == L'z' || *rest == L'+' || *rest == L'-') {
        int offsetMin = 0;
        if (*rest == L'+' || *rest == L'-') {
            int oh = 0, om = 0;
            if (swscanf(rest + 1, L"%d:%d", &oh, &om) < 1) return false;
            offsetMin = (oh * 60 + om) * (*rest == L'-' ? -1 : 1);
        }
        FILETIME ft;
        if (!SystemTimeToFileTime(&st, &ft)) return false;
        ULARGE_INTEGER u{{ft.dwLowDateTime, ft.dwHighDateTime}};
        out = (long long)(u.QuadPart / 10000000ULL) - 11644473600LL - offsetMin * 60LL;
        return true;
    }
    if (*rest) return false;
    SYSTEMTIME utc;  // no offset: local time
    FILETIME ft;
    if (!TzSpecificLocalTimeToSystemTime(nullptr, &st, &utc) || !SystemTimeToFileTime(&utc, &ft))
        return false;
    ULARGE_INTEGER u{{ft.dwLowDateTime, ft.dwHighDateTime}};
    out = (long long)(u.QuadPart / 10000000ULL) - 11644473600LL;
    return true;
}

int MinutesSinceUpdate(Data const& d) {
    long long ts = d.updatedTs;
    if (ts <= 0 && !ParseIsoToUnix(d.updatedAt, ts)) return -1;
    return (int)((NowUnix() - ts) / 60);
}

// -------------------------------------------------------------------- tabs

struct Tab {
    std::wstring key;  // stable id used to remember the selection
    std::wstring label;
    std::wstring color;  // list color for list tabs
    TabType type;
    std::wstring listId, listName;
};

bool Matches(Tab const& tab, Item const& it) {
    switch (tab.type) {
        case TabType::Urgent:
            return !it.completed && it.urgent;
        case TabType::Today:
            return !it.completed && it.today;
        case TabType::Scheduled:
            return !it.completed && it.scheduled;
        case TabType::Flagged:
            return !it.completed && it.flagged;
        case TabType::All:
            return !it.completed;
        case TabType::Completed:
            return it.completed;
        case TabType::List:
            return !it.completed && ((!tab.listId.empty() && it.listId == tab.listId) ||
                                     EqualsIgnoreCase(it.listName, tab.listName));
    }
    return false;
}

std::vector<Tab> BuildTabs(Data const& d, Settings const& cfg) {
    std::vector<Tab> tabs;
    auto addSmart = [&](TabType type) {
        // Smart lists are computed by the Reminders app and have no name in
        // iCloud data, so their tab labels follow the Windows display language.
        static const struct {
            TabType type;
            const wchar_t* key;
        } kSmart[] = {{TabType::Urgent, L"urgent"},       {TabType::Today, L"today"},
                      {TabType::Scheduled, L"scheduled"}, {TabType::Flagged, L"flagged"},
                      {TabType::All, L"all"},             {TabType::Completed, L"completed"}};
        for (size_t i = 0; i < ARRAYSIZE(kSmart); i++) {
            auto const& smart = kSmart[i];
            if (smart.type != type) continue;
            for (auto const& t : tabs)
                if (t.key == smart.key) return;  // no duplicates
            tabs.push_back({smart.key, cfg.str->smart[i], L"", type, L"", L""});
        }
    };
    auto addList = [&](std::wstring const& name) {
        std::wstring id, color, label = name;
        for (auto const& l : d.lists) {
            if (EqualsIgnoreCase(l.name, name)) {
                id = l.id;
                color = l.color;
                label = l.name;
                break;
            }
        }
        std::wstring key = L"list:" + (id.empty() ? name : id);
        for (auto const& t : tabs)
            if (t.key == key) return;
        tabs.push_back({key, label, color, TabType::List, id, name});
    };

    for (auto const& s : cfg.tabs) {
        if (s.type == TabType::List)
            addList(s.listName);
        else
            addSmart(s.type);
    }
    if (cfg.appendAllLists) {
        for (auto const& l : d.lists) addList(l.name);
    }
    if (tabs.empty()) addSmart(TabType::All);
    return tabs;
}

// --------------------------------------------------------- per-thread state

struct ThreadState {
    // Every event handler that lives in this mod is registered through a
    // revoker, so all of them can be removed before the mod is unloaded.
    wuc::CoreWindow coreWindow{nullptr};
    wuc::CoreWindow::Activated_revoker activatedRevoker;
    wuc::CoreWindow::VisibilityChanged_revoker visibilityRevoker;
    wux::FrameworkElement::LayoutUpdated_revoker layoutWatchRevoker;  // waits for RootContent
    wux::FrameworkElement::LayoutUpdated_revoker fitRevoker;          // keeps the space reserved
    std::vector<wux::UIElement::Tapped_revoker> tapRevokers;
    wux::DispatcherTimer::Tick_revoker regionTickRevoker;
    wux::FrameworkElement::ActualThemeChanged_revoker themeRevoker;

    wuxc::Grid rootContent{nullptr};
    wuxc::Grid card{nullptr};
    wuxc::Grid calendarGrid{nullptr};  // the card copies its look (see SyncCardStyle)
    double panelGap = 0;               // space between separate panels (0 when joined)

    wf::IInspectable notifMarginLocal{nullptr};
    double notifBaseBottom = 0;
    wux::FrameworkElement notifications{nullptr};
    wuxc::TextBlock notificationsTitle{nullptr};  // to copy its font
    wux::Style notificationsScrollStyle{nullptr};   // to copy the list's scrollbar look
    wuxc::ScrollViewer listScroll{nullptr};
    bool applying = false;
    int applyCount = 0;         // external margin resets since the panel opened (loop guard)
    double lastMarginSet = -1;  // last notification margin we set
    wux::DispatcherTimer regionTimer{nullptr};

    // Tabs of the current render: switching tabs only swaps the list (built
    // once per tab and cached) instead of rebuilding the whole card.
    std::vector<Tab> tabs;
    std::vector<wuxc::Border> pills;
    std::vector<wuxc::TextBlock> pillLabels;
    std::vector<std::pair<std::wstring, wuxc::StackPanel>> panelCache;
    bool dark = true;

    Data data;
    FILETIME lastWrite{};
    ULONGLONG lastLoadTick = 0;

    // Settings snapshot used by the current render.
    std::shared_ptr<const Settings> settings;
};

// The state holds XAML objects. It is torn down explicitly on the UI thread in
// Wh_ModUninit; at process exit XAML may already be gone, so it must not be
// destroyed automatically then.
[[clang::no_destroy]] thread_local std::optional<ThreadState> g_threadState;

ThreadState& T() {
    if (!g_threadState) g_threadState.emplace();
    return *g_threadState;
}

// Settings for the UI thread (refreshed by RefreshAndRender).
Settings const& S() {
    auto& t = T();
    if (!t.settings) t.settings = CurrentSettings();
    if (!t.settings) t.settings = std::make_shared<const Settings>();
    return *t.settings;
}
std::wstring g_selectedTab;  // survives closing/reopening the panel

// ---------------------------------------------------------------------- UI

double ListMaxHeight() {
    return S().maxHeight > 0 ? (double)S().maxHeight : std::numeric_limits<double>::infinity();
}

wu::Color ParseColor(std::wstring const& hex, wu::Color fallback) {
    if (hex.size() == 7 && hex[0] == L'#') {
        unsigned v = 0;
        if (swscanf(hex.c_str() + 1, L"%x", &v) == 1) {
            return wu::Color{255, (uint8_t)((v >> 16) & 0xFF), (uint8_t)((v >> 8) & 0xFF),
                             (uint8_t)(v & 0xFF)};
        }
    }
    return fallback;
}

wuxm::SolidColorBrush Brush(uint8_t a, uint8_t r, uint8_t g, uint8_t b) {
    return wuxm::SolidColorBrush(wu::Color{a, r, g, b});
}

void OpenUrl() {
    if (S().openUrl.empty()) return;
    try {
        ws::Launcher::LaunchUriAsync(wf::Uri(S().openUrl));
    } catch (...) {
        Wh_Log(L"LaunchUriAsync failed");
    }
}

wuxc::TextBlock MakeText(std::wstring const& text, double size, double opacity = 1.0) {
    wuxc::TextBlock tb;
    tb.Text(text);
    tb.FontSize(size);
    tb.Opacity(opacity);
    tb.TextTrimming(wux::TextTrimming::CharacterEllipsis);
    return tb;
}

wuxc::TextBlock FindTextBlockByName(wux::DependencyObject const& node, std::wstring_view name,
                                    int depth = 0) {
    if (!node || depth > 8) return nullptr;
    if (auto tb = node.try_as<wuxc::TextBlock>(); tb && tb.Name() == name) return tb;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; i++) {
        if (auto found = FindTextBlockByName(wuxm::VisualTreeHelper::GetChild(node, i), name,
                                             depth + 1))
            return found;
    }
    return nullptr;
}

wux::Style FindScrollViewerStyle(wux::DependencyObject const& node, int depth = 0) {
    if (!node || depth > 12) return nullptr;
    if (auto sv = node.try_as<wuxc::ScrollViewer>(); sv && sv.Name() == L"ScrollViewer") {
        if (auto style = sv.Style()) return style;
    }
    int count = wuxm::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; i++) {
        if (auto found = FindScrollViewerStyle(wuxm::VisualTreeHelper::GetChild(node, i), depth + 1))
            return found;
    }
    return nullptr;
}

void RenderUi();
void SelectTab(std::wstring const& key);

wux::UIElement MakeTabStrip(std::vector<Tab> const& tabs, std::vector<int> const& counts,
                            bool dark) {
    wuxc::StackPanel strip;
    strip.Orientation(wuxc::Orientation::Horizontal);
    strip.Spacing(4);

    T().pills.clear();
    T().pillLabels.clear();

    for (size_t i = 0; i < tabs.size(); i++) {
        auto const& tab = tabs[i];

        wuxc::Border pill;
        pill.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(4));
        pill.Padding(wux::ThicknessHelper::FromLengths(8, 3, 8, 4));
        pill.Background(Brush(0, 0, 0, 0));

        wuxc::StackPanel content;
        content.Orientation(wuxc::Orientation::Horizontal);
        content.Spacing(5);

        if (!tab.color.empty()) {
            wuxs::Ellipse dot;
            dot.Width(7);
            dot.Height(7);
            dot.Fill(wuxm::SolidColorBrush(ParseColor(tab.color, wu::Color{255, 0x8E, 0x8E, 0x93})));
            dot.VerticalAlignment(wux::VerticalAlignment::Center);
            content.Children().Append(dot);
        }

        auto label = MakeText(tab.label, 12, 0.75);
        content.Children().Append(label);

        if (S().showTabCounts) {
            content.Children().Append(MakeText(std::to_wstring(counts[i]), 12, 0.55));
        }
        pill.Child(content);

        std::wstring key = tab.key;
        T().tapRevokers.push_back(
            pill.Tapped(winrt::auto_revoke, [key](auto&&, auto&&) { SelectTab(key); }));
        strip.Children().Append(pill);
        T().pills.push_back(pill);
        T().pillLabels.push_back(label);
    }

    wuxc::ScrollViewer scroll;
    scroll.HorizontalScrollBarVisibility(wuxc::ScrollBarVisibility::Hidden);
    scroll.HorizontalScrollMode(wuxc::ScrollMode::Enabled);
    scroll.VerticalScrollBarVisibility(wuxc::ScrollBarVisibility::Disabled);
    scroll.VerticalScrollMode(wuxc::ScrollMode::Disabled);
    scroll.Content(strip);
    return scroll;
}

wux::UIElement MakeItemRow(Item const& it, bool dark) {
    auto red = dark ? Brush(255, 0xFF, 0x99, 0xA4) : Brush(255, 0xC4, 0x2B, 0x1C);
    auto orange = dark ? Brush(255, 0xFF, 0xB9, 0x00) : Brush(255, 0x9D, 0x5D, 0x00);
    auto listColor = wuxm::SolidColorBrush(ParseColor(it.color, wu::Color{255, 0x8E, 0x8E, 0x93}));

    wuxc::Grid row;
    row.Background(Brush(0, 0, 0, 0));  // makes the whole row clickable
    wuxc::ColumnDefinition a, b, c;
    a.Width(wux::GridLengthHelper::Auto());
    b.Width(wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star));
    c.Width(wux::GridLengthHelper::Auto());
    row.ColumnDefinitions().Append(a);
    row.ColumnDefinitions().Append(b);
    row.ColumnDefinitions().Append(c);

    // Ring in the list color, like the Reminders app; filled when completed.
    wuxs::Ellipse ring;
    ring.Width(10);
    ring.Height(10);
    ring.StrokeThickness(1.5);
    ring.Stroke(listColor);
    if (it.completed) ring.Fill(listColor);
    ring.VerticalAlignment(wux::VerticalAlignment::Top);
    ring.Margin(wux::ThicknessHelper::FromLengths(0, 5, 10, 0));
    row.Children().Append(ring);

    wuxc::StackPanel texts;
    auto title = MakeText(it.title, 13, it.completed ? 0.6 : 1.0);
    title.TextWrapping(wux::TextWrapping::Wrap);
    title.MaxLines(2);
    texts.Children().Append(title);

    std::wstring meta = it.completed ? it.completedText : it.dueText;
    if (S().showListName && !it.listName.empty()) {
        if (!meta.empty()) meta += L"  ·  ";
        meta += it.listName;
    }
    if (!meta.empty()) {
        bool late = it.overdue && !it.completed;
        auto metaTb = MakeText(meta, 12, late ? 1.0 : 0.7);
        if (late) metaTb.Foreground(red);
        texts.Children().Append(metaTb);
    }
    wuxc::Grid::SetColumn(texts, 1);
    row.Children().Append(texts);

    if (!it.completed && (it.urgent || it.flagged)) {
        // U+23F0 alarm clock for urgent, U+2691 flag for flagged.
        auto mark = MakeText(it.urgent ? L"⏰" : L"⚑", 13);
        mark.Foreground(it.urgent ? red : orange);
        mark.Margin(wux::ThicknessHelper::FromLengths(8, 0, 0, 0));
        wuxc::Grid::SetColumn(mark, 2);
        row.Children().Append(mark);
    }

    T().tapRevokers.push_back(row.Tapped(winrt::auto_revoke, [](auto&&, auto&&) { OpenUrl(); }));
    return row;
}

// Order inside one list, following how the list is sorted in the Reminders app.
bool ListOrderLess(Item const& a, Item const& b) {
    std::wstring sorting;
    for (auto const& l : T().data.lists) {
        if (l.id == a.listId) sorting = l.sorting;
    }
    for (auto& c : sorting) c = (wchar_t)towlower(c);
    auto dueKey = [](Item const& i) { return i.dueTs ? i.dueTs : LLONG_MAX; };
    auto prioKey = [](Item const& i) { return i.priority ? i.priority : 10; };  // 1 high .. 9 low
    if (sorting.find(L"due") != std::wstring::npos) {
        if (dueKey(a) != dueKey(b)) return dueKey(a) < dueKey(b);
    } else if (sorting.find(L"creat") != std::wstring::npos) {
        if (a.createdTs != b.createdTs) return a.createdTs < b.createdTs;
    } else if (sorting.find(L"prior") != std::wstring::npos) {
        if (prioKey(a) != prioKey(b)) return prioKey(a) < prioKey(b);
    } else if (sorting.find(L"title") != std::wstring::npos) {
        int cmp = CompareStringOrdinal(a.title.c_str(), (int)a.title.size(), b.title.c_str(),
                                       (int)b.title.size(), TRUE);
        if (cmp != CSTR_EQUAL) return cmp == CSTR_LESS_THAN;
    }
    return a.pos < b.pos;  // manual order (as arranged in the app)
}

// Sorts a tab's items the way the Reminders app shows that list.
void SortForTab(Tab const& tab, std::vector<Item const*>& items) {
    auto byList = [](Item const* a, Item const* b) {
        if (a->listIndex != b->listIndex) return a->listIndex < b->listIndex;
        return ListOrderLess(*a, *b);
    };
    switch (tab.type) {
        case TabType::Today:
            // The app lists overdue and all-day reminders first, in list order,
            // then the ones with a time today (Morning/Afternoon/Tonight) by time.
            std::stable_sort(items.begin(), items.end(), [&](Item const* a, Item const* b) {
                bool ua = a->allDay || a->overdue, ub = b->allDay || b->overdue;
                if (ua != ub) return ua;
                if (ua) return byList(a, b);
                if (a->dueTs != b->dueTs) return a->dueTs < b->dueTs;
                return byList(a, b);
            });
            break;
        case TabType::Scheduled:
        case TabType::Urgent:
            // By day; within a day, all-day first (in list order), then by time.
            std::stable_sort(items.begin(), items.end(), [&](Item const* a, Item const* b) {
                if (a->dueDay != b->dueDay) {
                    if (a->dueDay.empty() || b->dueDay.empty()) return !a->dueDay.empty();
                    return a->dueDay < b->dueDay;
                }
                if (a->allDay != b->allDay) return a->allDay;
                if (!a->allDay && a->dueTs != b->dueTs) return a->dueTs < b->dueTs;
                return byList(a, b);
            });
            break;
        case TabType::Completed:  // most recently completed first
            std::stable_sort(items.begin(), items.end(), [](Item const* a, Item const* b) {
                return a->completedTs > b->completedTs;
            });
            break;
        default:  // All, Flagged, a list: grouped by list, in each list's own order
            std::stable_sort(items.begin(), items.end(), byList);
            break;
    }

    // If you arranged this smart list by hand in the app, that order wins;
    // reminders not in it keep the order above, after the arranged ones.
    const wchar_t* smartKey = nullptr;
    switch (tab.type) {
        case TabType::Today: smartKey = L"today"; break;
        case TabType::Scheduled: smartKey = L"scheduled"; break;
        case TabType::Flagged: smartKey = L"flagged"; break;
        case TabType::All: smartKey = L"all"; break;
        case TabType::Urgent: smartKey = L"urgent"; break;
        default: break;
    }
    if (!smartKey) return;
    auto posOf = [smartKey](Item const* it) {
        for (auto const& [k, v] : it->smartPos)
            if (k == smartKey) return v;
        return INT_MAX;
    };
    std::stable_sort(items.begin(), items.end(),
                     [&](Item const* a, Item const* b) { return posOf(a) < posOf(b); });
}

wuxc::StackPanel BuildListPanel(Tab const& tab) {
    wuxc::StackPanel list;
    list.Spacing(14);
    list.Margin(wux::ThicknessHelper::FromLengths(0, 0, 16, 0));  // room for the scrollbar
    std::vector<Item const*> items;
    for (auto const& it : T().data.items) {
        if (Matches(tab, it)) items.push_back(&it);
    }
    SortForTab(tab, items);
    for (auto const* it : items) list.Children().Append(MakeItemRow(*it, T().dark));
    if (list.Children().Size() == 0) list.Children().Append(MakeText(S().str->empty, 13, 0.6));
    return list;
}

void SelectTab(std::wstring const& key) {
    if (T().tabs.empty() || !T().listScroll) return;
    size_t selected = 0;
    for (size_t i = 0; i < T().tabs.size(); i++) {
        if (T().tabs[i].key == key) selected = i;
    }
    g_selectedTab = T().tabs[selected].key;

    auto selectedBg = T().dark ? Brush(0x33, 0xFF, 0xFF, 0xFF) : Brush(0x1A, 0x00, 0x00, 0x00);
    for (size_t i = 0; i < T().pills.size(); i++) {
        bool on = i == selected;
        T().pills[i].Background(on ? selectedBg : Brush(0, 0, 0, 0));
        T().pillLabels[i].Opacity(on ? 1.0 : 0.75);
        T().pillLabels[i].FontWeight(on ? winrt::Windows::UI::Text::FontWeights::SemiBold()
                                      : winrt::Windows::UI::Text::FontWeights::Normal());
    }

    wuxc::StackPanel panel{nullptr};
    for (auto const& [k, p] : T().panelCache) {
        if (k == g_selectedTab) panel = p;
    }
    if (!panel) {
        panel = BuildListPanel(T().tabs[selected]);
        T().panelCache.emplace_back(g_selectedTab, panel);
    }
    T().listScroll.Content(panel);
    T().listScroll.ChangeView(nullptr, 0.0, nullptr, true);
}

void RenderUi() {
    auto card = T().card;
    if (!card) return;
    Data const& d = T().data;
    const bool dark = card.ActualTheme() != wux::ElementTheme::Light;
    T().dark = dark;
    T().tabs.clear();
    T().pills.clear();
    T().pillLabels.clear();
    T().panelCache.clear();
    T().tapRevokers.clear();  // before the elements they belong to are dropped
    auto orange = dark ? Brush(255, 0xFF, 0xB9, 0x00) : Brush(255, 0x9D, 0x5D, 0x00);

    card.Children().Clear();
    wuxc::StackPanel stack;
    stack.Spacing(0);

    // Header: title on the left, last update on the right.
    wuxc::Grid header;
    header.Background(Brush(0, 0, 0, 0));
    wuxc::ColumnDefinition c0, c1;
    c0.Width(wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star));
    c1.Width(wux::GridLengthHelper::Auto());
    header.ColumnDefinitions().Append(c0);
    header.ColumnDefinitions().Append(c1);
    auto title = MakeText(S().title, 14);
    // Same typography as the "Notifications" title.
    if (!T().notificationsTitle && T().notifications) {
        T().notificationsTitle = FindTextBlockByName(T().notifications, L"NotificationsTextBlock");
    }
    if (auto ref = T().notificationsTitle) {
        title.FontSize(ref.FontSize());
        title.FontWeight(ref.FontWeight());
        title.FontFamily(ref.FontFamily());
    }
    header.Children().Append(title);
    std::wstring updatedLabel;
    if (!d.updatedText.empty()) {
        wchar_t buf[128];
        swprintf(buf, ARRAYSIZE(buf), S().str->updated, d.updatedText.c_str());
        updatedLabel = buf;
    }
    auto updated = MakeText(updatedLabel, 12, 0.6);
    updated.VerticalAlignment(wux::VerticalAlignment::Center);
    wuxc::Grid::SetColumn(updated, 1);
    header.Children().Append(updated);
    header.MinHeight(48);  // same height as the notification panel's title row
    title.VerticalAlignment(wux::VerticalAlignment::Center);
    T().tapRevokers.push_back(
        header.Tapped(winrt::auto_revoke, [](auto&&, auto&&) { OpenUrl(); }));
    stack.Children().Append(header);

    // Warning line.
    std::wstring warning;
    if (!d.ok) {
        warning = d.error;
    } else if (d.status == L"auth_required" || d.status == L"error") {
        warning = d.message.empty() ? S().str->updateFailed : d.message;
    } else if (S().staleMinutes > 0) {
        int age = MinutesSinceUpdate(d);
        if (age > S().staleMinutes) warning = Format(S().str->stale, age);
    }
    if (!warning.empty()) {
        auto w = MakeText(warning, 12);
        w.TextWrapping(wux::TextWrapping::Wrap);
        w.Foreground(orange);
        w.Margin(wux::ThicknessHelper::FromLengths(0, 0, 0, 16));
        stack.Children().Append(w);
    }

    int openCount = 0;
    for (auto const& it : d.items)
        if (!it.completed) openCount++;

    if (d.ok) {
        // Tabs with counts.
        auto allTabs = BuildTabs(d, S());
        std::vector<Tab> tabs;
        std::vector<int> counts;
        for (auto const& tab : allTabs) {
            int n = 0;
            for (auto const& it : d.items)
                if (Matches(tab, it)) n++;
            if (S().hideEmptyTabs && n == 0 && allTabs.size() > 1) continue;
            tabs.push_back(tab);
            counts.push_back(n);
        }
        if (tabs.empty()) {  // everything hidden: keep the first tab anyway
            tabs.push_back(allTabs.front());
            counts.push_back(0);
        }

        T().tabs = tabs;
        if (tabs.size() > 1) {
            auto strip = MakeTabStrip(tabs, counts, dark).as<wux::FrameworkElement>();
            strip.Margin(wux::ThicknessHelper::FromLengths(0, 4, 0, 20));
            stack.Children().Append(strip);
        }

        wuxc::ScrollViewer scroll;
        // Same scrollbar as the notification list (thin indicator that only
        // expands on hover), placed at the card's edge like theirs.
        if (!T().notificationsScrollStyle && T().notifications) {
            T().notificationsScrollStyle = FindScrollViewerStyle(T().notifications);
        }
        if (T().notificationsScrollStyle) scroll.Style(T().notificationsScrollStyle);
        scroll.VerticalScrollBarVisibility(wuxc::ScrollBarVisibility::Auto);
        scroll.HorizontalScrollBarVisibility(wuxc::ScrollBarVisibility::Disabled);
        scroll.Margin(wux::ThicknessHelper::FromLengths(0, 0, -16, 0));
        scroll.MaxHeight(ListMaxHeight());
        T().listScroll = scroll;
        stack.Children().Append(scroll);
        SelectTab(g_selectedTab);
    }

    card.Children().Append(stack);

    bool hide = S().hideWhenEmpty && d.ok && openCount == 0 && warning.empty();
    card.Visibility(hide ? wux::Visibility::Collapsed : wux::Visibility::Visible);
}

// Reload the file if it changed (or every 60 s, for the stale warning), then render.
void RefreshAndRender(bool force) {
    T().settings = CurrentSettings();  // pick up changed settings
    FILETIME ft{};
    WIN32_FILE_ATTRIBUTE_DATA fad;
    if (GetFileAttributesExW(S().jsonPath.c_str(), GetFileExInfoStandard, &fad)) {
        ft = fad.ftLastWriteTime;
    }
    bool changed = CompareFileTime(&ft, &T().lastWrite) != 0;
    if (!force && !changed && GetTickCount64() - T().lastLoadTick < 60000) return;
    T().data = LoadData(S());
    T().lastWrite = ft;
    T().lastLoadTick = GetTickCount64();
    RenderUi();
}

// ------------------------------------------------- inserting into the tree

wuxc::Grid FindRootContent(wux::DependencyObject const& node, int depth = 0) {
    if (!node || depth > 40) return nullptr;
    if (auto grid = node.try_as<wuxc::Grid>(); grid && grid.Name() == L"RootContent") {
        bool n = false, c = false;
        for (auto const& child : grid.Children()) {
            if (auto fe = child.try_as<wux::FrameworkElement>()) {
                n |= fe.Name() == L"NotificationCenterGrid";
                c |= fe.Name() == L"CalendarCenterGrid";
            }
        }
        if (n && c) return grid;
    }
    int count = wuxm::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; i++) {
        if (auto found = FindRootContent(wuxm::VisualTreeHelper::GetChild(node, i), depth + 1))
            return found;
    }
    return nullptr;
}

// UI thread that hosts the card (0 = none yet). Other CoreWindow threads in the
// same process (Quick Settings, other flyouts) return early.
std::atomic<DWORD> g_ownerThreadId{0};

// Whether `node` is still part of the window's live visual tree.
bool IsInLiveTree(wux::DependencyObject const& node) {
    auto window = wux::Window::Current();
    if (!window) return false;
    auto content = window.Content();
    if (!content) return false;
    for (wux::DependencyObject n = node; n; n = wuxm::VisualTreeHelper::GetParent(n)) {
        if (n == content) return true;
    }
    return false;
}

bool IsAttached() {
    auto& t = T();
    if (!t.card || !t.rootContent) return false;
    try {
        uint32_t idx;
        if (!t.rootContent.Children().IndexOf(t.card, idx)) return false;
        // If the shell rebuilt the panel, the old RootContent still holds the
        // card but is no longer shown.
        return t.rootContent.XamlRoot() && IsInLiveTree(t.rootContent);
    } catch (...) {
        return false;
    }
}

// ---- placing the card ------------------------------------------------------
// The notification center's panels fit together: where the notification list
// and the calendar touch, the joint has square corners and one divider line.
// The card goes into that joint. It sits at the bottom of the notifications
// row, and the notification panel gets a bottom margin of the card's height, so
// it ends right above the card. Windows manages the calendar's margins itself,
// so the calendar is left untouched.

// ---- visible region -------------------------------------------------------
// The notification center window is as tall as the screen; Windows shows only
// the bottom part of it with a window region (SetWindowRgn), sized from its own
// panels. We hook SetWindowRgn and add a strip of the card's height on top of
// that region (keeping Windows' own shape).

std::mutex g_rgnMutex;
HWND g_cardHwnd = nullptr;     // window that hosts our card
HRGN g_shellRgn = nullptr;     // copy of the last region Windows asked for
HRGN g_appliedRgn = nullptr;   // copy of the last region we set
std::atomic<int> g_extraPx{0};  // extra height (physical pixels) we add on top

using SetWindowRgn_t = int(WINAPI*)(HWND, HRGN, BOOL);
SetWindowRgn_t SetWindowRgn_Original;

HRGN CopyRegion(HRGN src) {
    if (!src) return nullptr;
    HRGN r = CreateRectRgn(0, 0, 0, 0);
    if (r && CombineRgn(r, src, nullptr, RGN_COPY) == ERROR) {
        DeleteObject(r);
        r = nullptr;
    }
    return r;
}

void ReplaceRegion(HRGN& slot, HRGN value) {  // call with g_rgnMutex held
    if (slot) DeleteObject(slot);
    slot = value;
}

// `base` plus a strip `extra` pixels tall right above it; null if there is
// nothing to add.
HRGN MakeExpandedRegion(HRGN base, int extra) {
    RECT box{};
    int type = GetRgnBox(base, &box);
    if (type == ERROR || type == NULLREGION || extra <= 0 || box.top <= 0) return nullptr;
    HRGN strip = CreateRectRgn(box.left, std::max<LONG>(0, box.top - extra), box.right, box.top);
    if (!strip) return nullptr;
    HRGN result = CreateRectRgn(0, 0, 0, 0);
    if (result && CombineRgn(result, base, strip, RGN_OR) == ERROR) {
        DeleteObject(result);
        result = nullptr;
    }
    DeleteObject(strip);
    return result;
}

int WINAPI SetWindowRgn_Hook(HWND hWnd, HRGN hRgn, BOOL redraw) {
    bool ours;
    {
        std::lock_guard<std::mutex> lock(g_rgnMutex);
        ours = hWnd && hWnd == g_cardHwnd;
    }
    if (!ours) return SetWindowRgn_Original(hWnd, hRgn, redraw);

    if (!hRgn) {
        std::lock_guard<std::mutex> lock(g_rgnMutex);
        ReplaceRegion(g_shellRgn, nullptr);
        ReplaceRegion(g_appliedRgn, nullptr);
        return SetWindowRgn_Original(hWnd, hRgn, redraw);
    }

    // Once SetWindowRgn succeeds the system owns the region it was given, so we
    // only keep copies.
    HRGN shellCopy = CopyRegion(hRgn);
    {
        std::lock_guard<std::mutex> lock(g_rgnMutex);
        ReplaceRegion(g_shellRgn, shellCopy ? CopyRegion(shellCopy) : nullptr);
    }

    if (HRGN expanded = MakeExpandedRegion(hRgn, g_extraPx.load())) {
        HRGN expandedCopy = CopyRegion(expanded);
        int result = SetWindowRgn_Original(hWnd, expanded, redraw);
        if (result) {
            // The caller handed hRgn over to the system; we used ours instead.
            DeleteObject(hRgn);
            if (shellCopy) DeleteObject(shellCopy);
            std::lock_guard<std::mutex> lock(g_rgnMutex);
            ReplaceRegion(g_appliedRgn, expandedCopy);
            return result;
        }
        DeleteObject(expanded);
        if (expandedCopy) DeleteObject(expandedCopy);
    }

    int result = SetWindowRgn_Original(hWnd, hRgn, redraw);
    {
        std::lock_guard<std::mutex> lock(g_rgnMutex);
        if (result) {
            ReplaceRegion(g_appliedRgn, shellCopy);
            shellCopy = nullptr;
        }
    }
    if (shellCopy) DeleteObject(shellCopy);
    return result;
}

// Re-applies Windows' last region plus our extra height (after the card resized).
void ReapplyRegion() {
    HWND hwnd;
    HRGN base;
    {
        std::lock_guard<std::mutex> lock(g_rgnMutex);
        if (!g_cardHwnd || !g_shellRgn) return;
        hwnd = g_cardHwnd;
        base = CopyRegion(g_shellRgn);
    }
    if (!base) return;
    HRGN rgn = MakeExpandedRegion(base, g_extraPx.load());
    if (rgn) {
        DeleteObject(base);
    } else {
        rgn = base;
    }
    HRGN copy = CopyRegion(rgn);
    if (SetWindowRgn_Original(hwnd, rgn, TRUE)) {
        std::lock_guard<std::mutex> lock(g_rgnMutex);
        ReplaceRegion(g_appliedRgn, copy);
    } else {
        DeleteObject(rgn);
        if (copy) DeleteObject(copy);
    }
}

// Windows may set the region from code we don't see (or before our hook was in
// place), so also check it directly: whenever the current region isn't the one
// we set, treat it as Windows' new base and grow it.
void EnsureRegion() {
    HWND hwnd;
    {
        std::lock_guard<std::mutex> lock(g_rgnMutex);
        hwnd = g_cardHwnd;
    }
    if (!hwnd || !IsWindowVisible(hwnd)) return;
    HRGN probe = CreateRectRgn(0, 0, 0, 0);
    if (!probe) return;
    int type = GetWindowRgn(hwnd, probe);
    if (type == ERROR || type == NULLREGION) {
        DeleteObject(probe);
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_rgnMutex);
        if (g_appliedRgn && EqualRgn(probe, g_appliedRgn)) {  // still ours
            DeleteObject(probe);
            return;
        }
        ReplaceRegion(g_shellRgn, probe);
    }
    if (g_extraPx.load() > 0) {
        Wh_Log(L"New region from Windows; growing it by %d px", g_extraPx.load());
        ReapplyRegion();
    }
}

void RestoreRegion() {
    HWND hwnd;
    HRGN base;
    {
        std::lock_guard<std::mutex> lock(g_rgnMutex);
        hwnd = g_cardHwnd;
        base = g_shellRgn;
        g_shellRgn = nullptr;
        ReplaceRegion(g_appliedRgn, nullptr);
        g_cardHwnd = nullptr;
    }
    if (!base) return;
    // Runs from Wh_ModUninit, after Windhawk removed the hooks: call the real
    // function, not the trampoline.
    if (!hwnd || !IsWindow(hwnd) || !SetWindowRgn(hwnd, base, TRUE)) DeleteObject(base);
}

HWND CoreWindowOfCurrentThread() {
    HWND found = nullptr;
    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            WCHAR cls[64];
            if (GetClassName(hWnd, cls, ARRAYSIZE(cls)) &&
                _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
                *(HWND*)lParam = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        (LPARAM)&found);
    return found;
}

// Height the card takes from the notifications row. DesiredSize includes the
// card's bottom margin, which is the space the notification panel already had
// below it, so only the rest is new.
double CardReserve() {
    auto& t = T();
    if (!t.card || t.card.Visibility() != wux::Visibility::Visible) return 0;
    return std::max(0.0, t.card.DesiredSize().Height - t.notifBaseBottom) + t.panelGap;
}

void UpdateExtraRegion() {
    auto& t = T();
    if (!t.card) return;
    auto root = t.card.XamlRoot();
    if (!root) return;
    int extra = (int)std::ceil(CardReserve() * root.RasterizationScale());
    if (extra != g_extraPx.load()) {
        g_extraPx = extra;
        Wh_Log(L"Visible region grows by %d px", extra);
        ReapplyRegion();
    }
}

// The card copies the calendar panel's look. Plain Windows 11 draws the
// notification list and the calendar as two separate cards (rounded corners, a
// gap between them, a shadow). Some styles, such as the Windows 11 Notification
// Center Styler mod, join them into one stack with square corners where they
// meet. If the calendar's top corners are square the panels are joined, and the
// card fits into the joint; otherwise it is a third separate card.
// On a theme change Windows gives the calendar new brushes (it doesn't recolor
// the old ones), so this runs again whenever the layout or the theme changes.
bool SameThickness(wux::Thickness const& a, wux::Thickness const& b) {
    return std::abs(a.Left - b.Left) < 0.5 && std::abs(a.Top - b.Top) < 0.5 &&
           std::abs(a.Right - b.Right) < 0.5 && std::abs(a.Bottom - b.Bottom) < 0.5;
}

bool SameCorners(wux::CornerRadius const& a, wux::CornerRadius const& b) {
    return std::abs(a.TopLeft - b.TopLeft) < 0.5 && std::abs(a.TopRight - b.TopRight) < 0.5 &&
           std::abs(a.BottomRight - b.BottomRight) < 0.5 &&
           std::abs(a.BottomLeft - b.BottomLeft) < 0.5;
}

void SyncCardStyle() {
    auto& t = T();
    if (!t.card || !t.calendarGrid) return;
    auto const& card = t.card;
    auto const& cal = t.calendarGrid;

    auto bg = cal.Background();
    if (card.Background() != bg) card.Background(bg);
    auto border = cal.BorderBrush();
    if (card.BorderBrush() != border) card.BorderBrush(border);

    auto corners = cal.CornerRadius();
    bool joined = corners.TopLeft < 0.5 && corners.TopRight < 0.5;
    auto b = cal.BorderThickness();
    double bw = std::max({b.Left, b.Top, b.Right, b.Bottom});

    wux::Thickness thickness;
    wux::CornerRadius radius;
    wuxm::Shadow shadow{nullptr};
    winrt::Windows::Foundation::Numerics::float3 translation{};
    double gap = 0;
    if (joined) {
        // Square corners; the divider line at the bottom, like the notification
        // panel (which draws the line above us). The stack casts the shadow.
        thickness = wux::ThicknessHelper::FromLengths(bw, 0, bw, bw);
        radius = wux::CornerRadiusHelper::FromUniformRadius(0);
    } else {
        thickness = b;
        radius = corners;
        shadow = cal.Shadow();
        translation = cal.Translation();
        // Same gap as between the notifications and the calendar.
        gap = std::max(0.0, t.notifBaseBottom + cal.Margin().Top);
    }
    if (!SameThickness(card.BorderThickness(), thickness)) card.BorderThickness(thickness);
    if (!SameCorners(card.CornerRadius(), radius)) card.CornerRadius(radius);
    if (card.Shadow() != shadow) card.Shadow(shadow);
    auto tr = card.Translation();
    if (tr.x != translation.x || tr.y != translation.y || tr.z != translation.z)
        card.Translation(translation);
    t.panelGap = gap;
}

void ApplyReserve() {
    auto& t = T();
    if (t.applying || !t.card || !t.notifications) return;
    t.applying = true;
    try {
        SyncCardStyle();
        double want = t.notifBaseBottom + CardReserve();
        auto m = t.notifications.Margin();
        if (std::abs(m.Bottom - want) > 0.5) {
            // Never fight Windows: if something else keeps resetting the margin
            // we set, stop trying until the panel is opened again (prevents a
            // hang). Our own changes (the card got taller/shorter) don't count.
            bool resetByOthers = t.lastMarginSet >= 0 && std::abs(m.Bottom - t.lastMarginSet) > 0.5;
            if (resetByOthers && ++t.applyCount > 4) {
                if (t.applyCount == 5) {
                    Wh_Log(L"Notification margin keeps being reset (%.0f); giving up for now",
                           m.Bottom);
                }
            } else {
                Wh_Log(L"Notification bottom margin %.0f -> %.0f", m.Bottom, want);
                m.Bottom = want;
                t.notifications.Margin(m);
                t.lastMarginSet = want;
            }
        }
        UpdateExtraRegion();
        EnsureRegion();
    } catch (...) {
    }
    t.applying = false;
}

// The region is checked every 250 ms, only while the panel is shown.
void StartRegionTimer() {
    auto& t = T();
    if (!t.card) return;
    try {
        if (!t.regionTimer) {
            t.regionTimer = wux::DispatcherTimer();
            t.regionTimer.Interval(std::chrono::milliseconds(250));
            t.regionTickRevoker = t.regionTimer.Tick(winrt::auto_revoke, [](auto&&, auto&&) {
                try {
                    EnsureRegion();
                } catch (...) {
                }
            });
        }
        if (!t.regionTimer.IsEnabled()) t.regionTimer.Start();
    } catch (...) {
    }
}

void StopRegionTimer() {
    auto& t = T();
    if (!t.regionTimer) return;
    try {
        t.regionTimer.Stop();
    } catch (...) {
    }
}

void Detach() {
    auto& t = T();
    // First remove every handler, so nothing in the shell can call into the mod
    // after this.
    t.tapRevokers.clear();
    t.themeRevoker = {};
    t.fitRevoker = {};
    StopRegionTimer();
    t.regionTickRevoker = {};
    t.regionTimer = nullptr;

    if (t.rootContent) {
        try {
            uint32_t idx;
            if (t.card && t.rootContent.Children().IndexOf(t.card, idx)) {
                t.rootContent.Children().RemoveAt(idx);
            }
        } catch (...) {
            Wh_Log(L"Detach failed");
        }
    }
    if (t.notifications) {
        try {
            auto prop = wux::FrameworkElement::MarginProperty();
            if (!t.notifMarginLocal || t.notifMarginLocal == wux::DependencyProperty::UnsetValue())
                t.notifications.ClearValue(prop);
            else
                t.notifications.SetValue(prop, t.notifMarginLocal);
        } catch (...) {
        }
    }
    t.notifMarginLocal = nullptr;
    t.notificationsTitle = nullptr;
    t.notificationsScrollStyle = nullptr;
    t.notifications = nullptr;
    t.listScroll = nullptr;
    t.tabs.clear();
    t.pills.clear();
    t.pillLabels.clear();
    t.panelCache.clear();
    t.card = nullptr;
    t.calendarGrid = nullptr;
    t.panelGap = 0;
    t.rootContent = nullptr;

    DWORD self = GetCurrentThreadId();
    g_ownerThreadId.compare_exchange_strong(self, 0);
}

bool Attach(wuxc::Grid const& rootContent) {
    wux::FrameworkElement calendar{nullptr}, notifications{nullptr};
    for (auto const& child : rootContent.Children()) {
        if (auto fe = child.try_as<wux::FrameworkElement>()) {
            if (fe.Name() == L"CalendarCenterGrid") calendar = fe;
            if (fe.Name() == L"NotificationCenterGrid") notifications = fe;
        }
    }
    if (!calendar || !notifications) return false;

    DWORD self = GetCurrentThreadId(), expected = 0;
    if (!g_ownerThreadId.compare_exchange_strong(expected, self) && expected != self) return false;

    auto& t = T();
    auto notifMargin = notifications.Margin();
    Wh_Log(L"Notifications row %d, margin %.0f,%.0f,%.0f,%.0f",
           wuxc::Grid::GetRow(notifications), notifMargin.Left, notifMargin.Top,
           notifMargin.Right, notifMargin.Bottom);

    wuxc::Grid card;
    card.Name(kCardName);
    wuxc::Grid::SetRow(card, wuxc::Grid::GetRow(notifications));
    wuxc::Grid::SetColumn(card, wuxc::Grid::GetColumn(notifications));
    card.VerticalAlignment(wux::VerticalAlignment::Bottom);

    // Background, border, corners and shadow: see SyncCardStyle.
    auto calGrid = calendar.try_as<wuxc::Grid>();
    auto calMargin = calendar.Margin();
    card.Margin(wux::ThicknessHelper::FromLengths(calMargin.Left, 0, calMargin.Right,
                                                  notifMargin.Bottom));
    card.HorizontalAlignment(calendar.HorizontalAlignment());
    card.Width(calendar.Width());
    card.MaxWidth(calendar.MaxWidth());
    // Same rhythm as the notification panel: a 48 px title row, then content.
    card.Padding(wux::ThicknessHelper::FromLengths(16, 0, 16, 16));

    rootContent.Children().Append(card);

    t.rootContent = rootContent;
    t.card = card;
    t.calendarGrid = calGrid;
    t.notifications = notifications;
    t.notifMarginLocal = notifications.ReadLocalValue(wux::FrameworkElement::MarginProperty());
    t.notifBaseBottom = notifMargin.Bottom;
    SyncCardStyle();
    t.lastWrite = {};
    t.applyCount = 0;
    t.lastMarginSet = -1;
    {
        std::lock_guard<std::mutex> lock(g_rgnMutex);
        g_cardHwnd = CoreWindowOfCurrentThread();
    }
    t.fitRevoker = rootContent.LayoutUpdated(winrt::auto_revoke, [](auto&&, auto&&) { ApplyReserve(); });
    // Light/dark switch: re-render with the new palette.
    t.themeRevoker = card.ActualThemeChanged(winrt::auto_revoke, [](auto&&, auto&&) {
        try {
            SyncCardStyle();
            RenderUi();
        } catch (...) {
        }
    });
    StartRegionTimer();
    Wh_Log(L"Card inserted below the notifications");
    return true;
}

void RevokeLayoutWatch() {
    T().layoutWatchRevoker = {};
}

bool TryAttachNow() {
    auto window = wux::Window::Current();
    if (!window || !window.Content()) return false;
    auto root = FindRootContent(window.Content());
    if (!root || !Attach(root)) return false;
    RefreshAndRender(true);
    return true;
}

void OnPanelOpened() {
    try {
        DWORD owner = g_ownerThreadId.load();
        if (owner && owner != GetCurrentThreadId()) {
            // The card lives on another thread. Take over only if that thread's
            // window is gone (the shell recreated the notification center).
            HWND hwnd;
            {
                std::lock_guard<std::mutex> lock(g_rgnMutex);
                hwnd = g_cardHwnd;
            }
            if (hwnd && IsWindow(hwnd)) return;
            g_ownerThreadId.compare_exchange_strong(owner, 0);
        }

        if (IsAttached()) {
            T().applyCount = 0;
            StartRegionTimer();
            RefreshAndRender(false);
            return;
        }

        // Never inserted, or the shell rebuilt the panel: forget the old tree.
        Detach();

        if (TryAttachNow()) return;

        // Tree not ready yet: watch layout until RootContent shows up (only while
        // the window is shown; see RegisterCoreWindowEvents).
        if (!T().layoutWatchRevoker) {
            auto window = wux::Window::Current();
            if (!window || !window.Content()) return;
            auto fe = window.Content().try_as<wux::FrameworkElement>();
            if (!fe) return;
            T().layoutWatchRevoker = fe.LayoutUpdated(winrt::auto_revoke, [](auto&&, auto&&) {
                try {
                    if (IsAttached() || TryAttachNow()) RevokeLayoutWatch();
                } catch (...) {
                }
            });
        }
    } catch (...) {
        Wh_Log(L"OnPanelOpened failed: %08X", (unsigned)winrt::to_hresult().value);
    }
}

void OnPanelHidden() {
    RevokeLayoutWatch();
    StopRegionTimer();
}

// ----------------------------------------------------- core window events

void RegisterCoreWindowEvents() {
    try {
        auto cw = wuc::CoreWindow::GetForCurrentThread();
        auto& t = T();
        if (!cw || (t.coreWindow && t.coreWindow == cw)) return;
        t.coreWindow = cw;
        t.activatedRevoker = cw.Activated(
            winrt::auto_revoke, [](auto&&, wuc::WindowActivatedEventArgs const& a) {
                if (a.WindowActivationState() != wuc::CoreWindowActivationState::Deactivated)
                    OnPanelOpened();
                else
                    RevokeLayoutWatch();
            });
        t.visibilityRevoker = cw.VisibilityChanged(
            winrt::auto_revoke, [](auto&&, wuc::VisibilityChangedEventArgs const& a) {
                if (a.Visible())
                    OnPanelOpened();
                else
                    OnPanelHidden();
            });
    } catch (...) {
        Wh_Log(L"RegisterCoreWindowEvents failed");
    }
}

void UnregisterCoreWindowEvents() {
    auto& t = T();
    RevokeLayoutWatch();
    t.activatedRevoker = {};
    t.visibilityRevoker = {};
    t.coreWindow = nullptr;
}

// ----------------------------------------- running code on a window thread

using RunProc_t = void(WINAPI*)(PVOID);

// Posted calls that haven't run yet. Each one keeps a WH_GETMESSAGE hook
// installed until its message arrives; if the window goes away first, the
// message never comes, so Wh_ModUninit removes the leftovers.
struct PendingPost {
    RunProc_t proc;
    PVOID param;
    HHOOK hook;
};
std::mutex g_pendingPostsMutex;
std::vector<PendingPost*> g_pendingPosts;

bool TakePendingPost(PendingPost* p) {
    std::lock_guard<std::mutex> lock(g_pendingPostsMutex);
    auto it = std::find(g_pendingPosts.begin(), g_pendingPosts.end(), p);
    if (it == g_pendingPosts.end()) return false;
    g_pendingPosts.erase(it);
    return true;
}

void CancelPendingPosts() {
    std::vector<PendingPost*> pending;
    {
        std::lock_guard<std::mutex> lock(g_pendingPostsMutex);
        pending.swap(g_pendingPosts);
    }
    for (auto* p : pending) {
        UnhookWindowsHookEx(p->hook);
        delete p;
    }
}

bool RunFromWindowThreadViaPostMessage(HWND hWnd, RunProc_t proc, PVOID param) {
    static const UINT msgId =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThreadViaPostMessage_" WH_MOD_ID);
    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;
    HHOOK hook = SetWindowsHookEx(
        WH_GETMESSAGE,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION && wParam == PM_REMOVE) {
                MSG* msg = (MSG*)lParam;
                if (msg->message == msgId && msg->lParam) {
                    // Only pointers still in the pending list are used; a
                    // cancelled one is just compared, never dereferenced.
                    auto* p = (PendingPost*)msg->lParam;
                    msg->lParam = 0;
                    if (TakePendingPost(p)) {
                        p->proc(p->param);
                        UnhookWindowsHookEx(p->hook);
                        delete p;
                    }
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, tid);
    if (!hook) return false;
    auto* p = new PendingPost{proc, param, hook};
    {
        std::lock_guard<std::mutex> lock(g_pendingPostsMutex);
        g_pendingPosts.push_back(p);
    }
    if (!PostMessage(hWnd, msgId, 0, (LPARAM)p)) {
        if (TakePendingPost(p)) {
            UnhookWindowsHookEx(hook);
            delete p;
        }
        return false;
    }
    return true;
}

bool RunFromWindowThread(HWND hWnd, RunProc_t proc, PVOID param) {
    static const UINT msgId = RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    struct P {
        RunProc_t proc;
        PVOID param;
    };
    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) {
        proc(param);
        return true;
    }
    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION) {
                auto* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == msgId) {
                    auto* p = (P*)cwp->lParam;
                    p->proc(p->param);
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, tid);
    if (!hook) return false;
    P p{proc, param};
    SendMessage(hWnd, msgId, 0, (LPARAM)&p);
    UnhookWindowsHookEx(hook);
    return true;
}

std::vector<HWND> GetCoreWnds() {
    std::vector<HWND> result;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid = 0;
            if (!GetWindowThreadProcessId(hWnd, &pid) || pid != GetCurrentProcessId()) return TRUE;
            WCHAR cls[64];
            if (GetClassName(hWnd, cls, ARRAYSIZE(cls)) &&
                _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
                ((std::vector<HWND>*)lParam)->push_back(hWnd);
            }
            return TRUE;
        },
        (LPARAM)&result);
    return result;
}

// ------------------------------------------------------------------- hooks

void OnWindowCreated(HWND hWnd, LPCWSTR cls) {
    bool isString = ((ULONG_PTR)cls & ~(ULONG_PTR)0xFFFF) != 0;
    if (isString && _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        Wh_Log(L"CoreWindow created: %08X", (DWORD)(ULONG_PTR)hWnd);
        RunFromWindowThreadViaPostMessage(
            hWnd, [](PVOID) { RegisterCoreWindowEvents(); }, nullptr);
    }
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int,
                                           HWND, HMENU, HINSTANCE, PVOID, DWORD);
CreateWindowInBand_t CreateWindowInBand_Original;
HWND WINAPI CreateWindowInBand_Hook(DWORD exStyle, LPCWSTR cls, LPCWSTR name, DWORD style, int x,
                                    int y, int w, int h, HWND parent, HMENU menu,
                                    HINSTANCE inst, PVOID param, DWORD band) {
    HWND hWnd = CreateWindowInBand_Original(exStyle, cls, name, style, x, y, w, h, parent, menu,
                                            inst, param, band);
    if (hWnd) OnWindowCreated(hWnd, cls);
    return hWnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int,
                                             HWND, HMENU, HINSTANCE, PVOID, DWORD, DWORD);
CreateWindowInBandEx_t CreateWindowInBandEx_Original;
HWND WINAPI CreateWindowInBandEx_Hook(DWORD exStyle, LPCWSTR cls, LPCWSTR name, DWORD style,
                                      int x, int y, int w, int h, HWND parent, HMENU menu,
                                      HINSTANCE inst, PVOID param, DWORD band,
                                      DWORD typeFlags) {
    HWND hWnd = CreateWindowInBandEx_Original(exStyle, cls, name, style, x, y, w, h, parent,
                                              menu, inst, param, band, typeFlags);
    if (hWnd) OnWindowCreated(hWnd, cls);
    return hWnd;
}

// --------------------------------------------------------------- lifecycle

BOOL Wh_ModInit() {
    Wh_Log(L">");
    LoadSettings();

    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (user32) {
        if (auto p = (SetWindowRgn_t)GetProcAddress(user32, "SetWindowRgn")) {
            WindhawkUtils::SetFunctionHook(p, SetWindowRgn_Hook, &SetWindowRgn_Original);
        }
        if (auto p = (CreateWindowInBand_t)GetProcAddress(user32, "CreateWindowInBand")) {
            WindhawkUtils::SetFunctionHook(p, CreateWindowInBand_Hook,
                                           &CreateWindowInBand_Original);
        }
        if (auto p = (CreateWindowInBandEx_t)GetProcAddress(user32, "CreateWindowInBandEx")) {
            WindhawkUtils::SetFunctionHook(p, CreateWindowInBandEx_Hook,
                                           &CreateWindowInBandEx_Original);
        }
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    for (HWND hWnd : GetCoreWnds()) {
        RunFromWindowThread(
            hWnd,
            [](PVOID) {
                RegisterCoreWindowEvents();
                OnPanelOpened();
            },
            nullptr);
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
    CancelPendingPosts();
    // On each UI thread: revoke every handler, take the card out and free the
    // thread's state (XAML objects included) while XAML is still running.
    for (HWND hWnd : GetCoreWnds()) {
        RunFromWindowThread(
            hWnd,
            [](PVOID) {
                if (!g_threadState) return;
                UnregisterCoreWindowEvents();
                Detach();
                g_threadState.reset();
            },
            nullptr);
    }
    g_extraPx = 0;
    RestoreRegion();
}

// New settings are applied in place: re-render the card with them.
void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    LoadSettings();
    for (HWND hWnd : GetCoreWnds()) {
        RunFromWindowThread(
            hWnd,
            [](PVOID) {
                if (IsAttached()) RefreshAndRender(true);
            },
            nullptr);
    }
}
