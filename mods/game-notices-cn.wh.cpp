// ==WindhawkMod==
// @id              game-notices-cn
// @name            Fullscreen game notifications
// @name:zh-CN      全屏游戏通知
// @description     Stack click-through WinUI notifications above fullscreen games while keeping normal Windows banners elsewhere
// @description:zh-CN 仅在全屏游戏中逐条显示可穿透的 WinUI 3 顶部通知。桌面和窗口化应用沿用 Windows 原生通知。
// @version         3.0.1
// @author          TIANLI0
// @github          https://github.com/TIANLI0
// @homepage        https://github.com/TIANLI0/WinNotice
// @license         GPL-3.0
// @architecture    amd64
// @include         ShellExperienceHost.exe
// @include         explorer.exe
// @compilerOptions -lole32 -lshcore -lgdi32 -lwindowscodecs -ladvapi32 -lshell32 -luuid
// ==/WindhawkMod==

// Adapted locally on 2026-12-26 from Wheatlay's Compact Notifications v1.2, GPL-3.0.
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/compact-notifications.wh.cpp
// Upstream blob 16aac11fd07ba7b53f044bec3d9d3730483dafc2.
// Local changes: foreground game matching, WinUI 3 flyout, Chinese privacy rules. No desktop rendering or input handling.
// Banner detection originally from nikitor32's Toast auto-dismiss and m417z's Notifications placement (GPL-3.0).

// ==WindhawkModReadme==
/*
# Fullscreen game notifications

**Requires the WinNotice UI companion.** Use **仅安装浮层组件** (UI only) from [WinNotice setup 1.0.1 or newer](https://github.com/TIANLI0/WinNotice/releases/latest). This installs the self-contained WinUI companion in `%ProgramFiles%\WinNotice\GameNoticesUI`, independently of the Windhawk installation. The UI-only option also works with portable Windhawk on Windows 11 x64 24H2 or newer. Do not install another copy of this mod if you use the catalog version. Without the companion the game overlay stays off. The mod itself never downloads files.

![Seven synthetic messages in a fullscreen test window](https://raw.githubusercontent.com/TIANLI0/WinNotice/3b91e4265ba4423074a3842d8ba58e423507fc18/docs/media/stack.gif)

Up to three independent cards appear near the top of a fullscreen game. Extra messages wait briefly. Clicks pass through to the game and the keyboard stays focused. Windowed games, the desktop and other applications keep their usual banners. Use borderless fullscreen. Exclusive fullscreen and protected surfaces may not show the overlay.

Use the Windows game list or add executable names separated by a vertical bar. While a matching game is in the foreground, the mod reads new toasts from the local Windows notification database and sends display data to the companion through an anonymous pipe. No messages are uploaded or logged. Detection of sensitive messages is approximate. Use the app-only setting when sharing your screen.

Unlike [Compact Notifications](https://windhawk.net/mods/compact-notifications), which replaces desktop banners with interactive cards, this mod only draws passive cards during fullscreen gameplay. Do not enable both or combine this with other banner replacement mods. Win+N still shows the original notifications. Do Not Disturb and per-app banner settings are respected. Check Windows' automatic Do Not Disturb rules for games and fullscreen apps if no cards appear. The companion closes when you leave the game. Disable this mod to restore Windows banners throughout.

## 全屏游戏通知

**需要配套 WinUI 组件。** 使用 [WinNotice 安装包](https://github.com/TIANLI0/WinNotice/releases/latest) 1.0.1 或更新版本的“仅安装浮层组件”选项，安装到 `%ProgramFiles%\WinNotice\GameNoticesUI`。此选项也适用于 Windhawk 便携版。已通过模组库安装时，请勿再启用本地副本。

仅当前台进程匹配游戏名单，且游戏客户区覆盖所在显示器时，才显示居中的圆角亚克力提示。最多同时显示三条，按到达顺序排队，每张卡片独立计时。按 Win + N 可以查看系统保留的原通知。桌面、普通全屏应用和窗口化游戏均保留 Windows 原生横幅、原生声音和交互。此模组不会操作剪贴板。

**游戏识别** 使用 Windows 的游戏记录或额外的游戏进程名。支持无边框全屏。独占全屏、受保护画面和应用自绘弹窗可能无法覆盖。遵循系统请勿打扰和应用横幅开关。若游戏时没有提示，请检查 Windows 在玩游戏和全屏时自动开启请勿打扰的规则。

**隐私** 仅在全屏游戏中读取新到达的 Windows 通知。中文和英文验证码通过文本规则在本机判断，结果可能有误。默认隐藏匹配消息的标题和正文。此选项不会更改系统通知中心、原始消息和其他应用的显示。直播建议只显示应用名。

**组件** GameNoticesUI 使用 WinUI 3 的系统桌面亚克力。只在前台全屏游戏启动，退出游戏即关闭。组件无法启动时保留系统原生横幅。

**停用** 在 Windhawk 中关闭本模组即可恢复原生横幅。不要与其他替换横幅的模组同时启用。

基于 Wheatlay 的 [Compact Notifications 1.2](https://windhawk.net/mods/compact-notifications) 修改，GPL-3.0。适用于 Windows 11 x64。
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- game:
  - mode: auto
    $name: Banner style
    $name:zh-CN: 顶部提示
    $options:
    - auto: Overlay for fullscreen games
    - never: Standard Windows banners
    $options:zh-CN:
    - auto: 仅全屏游戏使用浮层
    - never: 全部使用原生通知
  - duration: 3500
    $name: Time per message (ms)
    $name:zh-CN: 显示时长（毫秒）
    $description: 1500 to 10000, including fades. Time spent waiting is separate.
    $description:zh-CN: 每条 1500 至 10000，包含淡入和淡出。队列时间不计入。
  - inset: 26
    $name: Top offset (DIPs)
    $name:zh-CN: 距屏幕顶部（逻辑像素）
    $description: 0 to 240. Leave room for the game HUD.
    $description:zh-CN: 0 至 240。可以往下移以避开比分和小地图。
  - width: 560
    $name: Maximum width (DIPs)
    $name:zh-CN: 最大宽度（逻辑像素）
    $description: 320 to 880. Short messages use less space.
    $description:zh-CN: 320 至 880。短消息会自动收窄。
  - privacy: mask
    $name: Verification codes in games
    $name:zh-CN: 游戏中的验证码
    $options:
    - mask: Hide message contents
    - digits: Only the recognized digits, otherwise hide contents
    - show: Original text
    - skip: Skip the notification
    $options:zh-CN:
    - mask: 只提示收到验证码，隐藏标题和正文
    - digits: 只显示识别到的数字，无法识别则隐藏
    - show: 显示通知原文
    - skip: 整条不显示
  - sourceOnly: false
    $name: Only show the app name
    $name:zh-CN: 只显示应用名（直播用）
    $description: Hide the title and message. Skip still takes priority for verification codes.
    $description:zh-CN: 所有游戏提示都隐藏标题和正文。验证码设为整条不显示时仍会跳过。
  - known: true
    $name: Use the Windows game list
    $name:zh-CN: 按 Windows 游戏记录识别全屏游戏
  - processes: ""
    $name: Additional game executables
    $name:zh-CN: 额外的游戏进程名
    $description: Separate file names with a vertical bar, for example MyGame.exe|AnotherGame.exe.
    $description:zh-CN: 用竖线隔开，例如 MyGame.exe|Example.exe。仅检查前台进程名。
  $name: Game notifications
  $name:zh-CN: 游戏通知
*/
// ==/WindhawkModSettings==

#include <shellapi.h>
#include <shellscalingapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <wincodec.h>
#include <windows.h>

#include <windhawk_utils.h>

#include <wchar.h>
#include <climits>

#include <algorithm>
#include <atomic>
#include <string>
#include <vector>

// The banner window title in every Windows display language (String resource
// \ActionCenter\AC_ToastCenter_Title in Windows.UI.ShellCommon.<locale>.pri).
// The list comes from the "Notifications placement" mod by m417z, which
// collected it from https://github.com/m417z/windows-language-files.
// clang-format off
const wchar_t* const kBannerTitles[] = {
    L"Nuwe kennisgewing", // AF-ZA
    L"አዲስ ማሳወቂያ", // AM-ET
    L"নতুন জাননী", // AS-IN
    L"Yeni bildiriş", // AZ-LATN-AZ
    L"Новае апавяшчэнне", // BE-BY
    L"নতুন বিজ্ঞপ্তি", // BN-IN
    L"Novo obavještenje", // BS-LATN-BA
    L"Notificació nova", // CA-ES-VALENCIA
    L"ᎢᏤᎢ ᎧᏃᎮᏓ", // CHR-CHER-US
    L"Hysbysiad newydd", // CY-GB
    L"اعلان جدید", // FA-IR
    L"Bagong notification", // FIL-PH
    L"Fógra nua", // GA-IE
    L"Brath ùr", // GD-GB
    L"નવી સૂચના", // GU-IN
    L"नई अधिसूचना", // HI-IN
    L"Նոր ծանուցում", // HY-AM
    L"Ný tilkynning", // IS-IS
    L"ახალი შეტყობინება", // KA-GE
    L"Жаңа хабарландыру", // KK-KZ
    L"ការ\u200bជូន\u200bដំណឹង\u200bថ្មី", // KM-KH
    L"ಹೊಸ ಪ್ರಕಟಣೆ", // KN-IN
    L"नवी अधिसुचोवणी", // KOK-IN
    L"Nei Notifikatioun", // LB-LU
    L"ການແຈ້ງເຕືອນໃໝ່", // LO-LA
    L"Whakamōhiotanga hōu", // MI-NZ
    L"Ново известување", // MK-MK
    L"പുതിയ അറിയിപ്പ്", // ML-IN
    L"नवीन सूचना", // MR-IN
    L"Pemberitahuan baharu", // MS-MY
    L"Notifika ġdida", // MT-MT
    L"नयाँ सूचना", // NE-NP
    L"Nytt varsel", // NN-NO
    L"ନୂତନ ବିଜ୍ଞପ୍ତି", // OR-IN
    L"ਨਵੀਂ ਸੂਚਨਾ", // PA-IN
    L"Musuq willana", // QUZ-PE
    L"Njoftim i ri", // SQ-AL
    L"Ново обавјештење", // SR-CYRL-BA
    L"Ново обавештење", // SR-CYRL-RS
    L"புதிய அறிவிப்பு", // TA-IN
    L"కొత్త నోటిఫికేషన్", // TE-IN
    L"Яңа белдерү", // TT-RU
    L"يېڭى ئۇقتۇرۇش", // UG-CN
    L"نئی اطلاع", // UR-PK
    L"Yangi xabarnoma", // UZ-LATN-UZ
    L"\u200f\u200fإعلام جديد", // AR-SA
    L"Ново известие", // BG-BG
    L"Notificació nova", // CA-ES
    L"Nové oznámení", // CS-CZ
    L"Ny meddelelse", // DA-DK
    L"Neue Benachrichtigung", // DE-DE
    L"Νέα ειδοποίηση", // EL-GR
    L"New notification", // EN-GB
    L"New notification", // EN-US
    L"Notificación nueva", // ES-ES
    L"Nueva notificación", // ES-MX
    L"Uus teatis", // ET-EE
    L"Jakinarazpen berria", // EU-ES
    L"Uusi ilmoitus", // FI-FI
    L"Nouvelle notification", // FR-CA
    L"Nouvelle notification", // FR-FR
    L"Nova notificación", // GL-ES
    L"הודעה חדשה", // HE-IL
    L"Nova obavijesti", // HR-HR
    L"Új értesítés", // HU-HU
    L"Pemberitahuan baru", // ID-ID
    L"Nuova notifica", // IT-IT
    L"新しい通知", // JA-JP
    L"새 알림", // KO-KR
    L"Naujas pranešimas", // LT-LT
    L"Jauns paziņojums", // LV-LV
    L"Ny varsling", // NB-NO
    L"Nieuwe melding", // NL-NL
    L"Nowe powiadomienie", // PL-PL
    L"Nova notificação", // PT-BR
    L"Nova notificação", // PT-PT
    L"Notificare nouă", // RO-RO
    L"Новое уведомление", // RU-RU
    L"Nové oznámenie", // SK-SK
    L"Novo obvestilo", // SL-SI
    L"Novo obaveštenje", // SR-LATN-RS
    L"Nytt meddelande", // SV-SE
    L"การแจ้งให้ทราบใหม่", // TH-TH
    L"Yeni bildirim", // TR-TR
    L"Нове сповіщення", // UK-UA
    L"Thông báo mới", // VI-VN
    L"新通知", // ZH-CN
    L"新通知", // ZH-TW
};
// clang-format on

bool IsBannerTitle(HWND hwnd) {
    WCHAR title[64];
    if (!InternalGetWindowText(hwnd, title, ARRAYSIZE(title))) {
        return false;
    }
    for (auto known : kBannerTitles) {
        if (wcscmp(title, known) == 0) {
            return true;
        }
    }
    return false;
}

bool IsCoreWindowClass(HWND hwnd) {
    WCHAR className[32];
    return GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
           wcscmp(className, L"Windows.UI.Core.CoreWindow") == 0;
}

bool ProcessIsShellExperienceHost(DWORD pid) {
    bool result = false;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (h) {
        WCHAR path[MAX_PATH] = {};
        DWORD size = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(h, 0, path, &size)) {
            const WCHAR* base = wcsrchr(path, L'\\');
            result = _wcsicmp(base ? base + 1 : path,
                              L"ShellExperienceHost.exe") == 0;
        }
        CloseHandle(h);
    }
    return result;
}

// The banner window, cached by handle: a window never changes process or class.
bool IsBannerWindow(HWND hwnd) {
    static std::atomic<HWND> lastYes{nullptr};
    if (!hwnd || !IsCoreWindowClass(hwnd) || !IsBannerTitle(hwnd)) {
        return false;
    }
    if (lastYes.load() == hwnd) {
        return true;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!ProcessIsShellExperienceHost(pid)) {
        return false;
    }
    lastYes.store(hwnd);
    return true;
}

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original;

int OffscreenX() {
    return GetSystemMetrics(SM_XVIRTUALSCREEN) +
           GetSystemMetrics(SM_CXVIRTUALSCREEN) + 200;
}
bool g_explorer =
    false;  // this copy runs in explorer (else in ShellExperienceHost)

std::atomic<int> g_bannerX{
    INT_MIN};  // where Windows last put the banner, for RestoreBanner

constexpr wchar_t markerClass[] = L"GameNotices.Fullscreen.Ready";
bool CoversScreen(HWND w, HMONITOR mon) {
    if (!w || !mon || IsIconic(w) || !IsWindowVisible(w))
        return false;
    RECT client{};
    MONITORINFO info{sizeof(info)};
    POINT pt{};
    if (!GetClientRect(w, &client) || !ClientToScreen(w, &pt) ||
        !GetMonitorInfoW(mon, &info))
        return false;
    OffsetRect(&client, pt.x, pt.y);
    const RECT& target = info.rcMonitor;
    return std::abs(client.left - target.left) <= 2 &&
           std::abs(client.top - target.top) <= 2 &&
           std::abs(client.right - target.right) <= 2 &&
           std::abs(client.bottom - target.bottom) <= 2;
}
void MarkerFor(HWND game, WCHAR (&title)[64]) {
    swprintf_s(title, ARRAYSIZE(title), L"GameNotice.%p", game);
}
// The shell never changes a desktop banner. An invisible marker is issued by
// Explorer only for the exact foreground game once the WinUI process and
// notification queue are both ready.
bool ActiveForCurrentWindow() {
    HWND fg = GetForegroundWindow();
    if (!fg)
        return false;
    WCHAR marker[64]{};
    MarkerFor(fg, marker);
    HWND state = FindWindowW(markerClass, marker);
    if (!state)
        return false;
    DWORD owner = 0, shell = 0;
    GetWindowThreadProcessId(state, &owner);
    GetWindowThreadProcessId(GetShellWindow(), &shell);
    return owner && owner == shell &&
           CoversScreen(fg, MonitorFromWindow(fg, MONITOR_DEFAULTTONULL));
}

BOOL WINAPI SetWindowPos_Hook(HWND w,
                              HWND after,
                              int x,
                              int y,
                              int cx,
                              int cy,
                              UINT flags) {
    if ((flags & (SWP_NOMOVE | SWP_NOSIZE)) != (SWP_NOMOVE | SWP_NOSIZE) &&
        IsBannerWindow(w) && ActiveForCurrentWindow()) {
        if (flags & SWP_NOMOVE) {
            RECT r{};
            if (!GetWindowRect(w, &r))
                return SetWindowPos_Original(w, after, x, y, cx, cy, flags);
            y = r.top;
            flags &= ~SWP_NOMOVE;
        } else if (x < OffscreenX())
            g_bannerX = x;
        x = OffscreenX();
        flags |= SWP_NOACTIVATE;
    }
    return SetWindowPos_Original(w, after, x, y, cx, cy, flags);
}
// This process's banner window, if it has one (ShellExperienceHost).
HWND OwnBanner() {
    HWND hwnd = nullptr;
    while ((hwnd = FindWindowExW(HWND_DESKTOP, hwnd,
                                 L"Windows.UI.Core.CoreWindow", nullptr)) !=
           nullptr) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == GetCurrentProcessId() && IsBannerWindow(hwnd)) {
            return hwnd;
        }
    }
    return nullptr;
}

void RestoreBanner() {
    HWND hwnd = OwnBanner();
    RECT rc{};
    int x = g_bannerX;
    if (hwnd && x != INT_MIN && GetWindowRect(hwnd, &rc) &&
        rc.left >= OffscreenX()) {
        SetWindowPos_Original(hwnd, nullptr, x, rc.top, 0, 0,
                              SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}
struct ToastInfo {
    std::wstring id, app, title, text, aumid;
    long long arrival = 0;
};
struct sqlite3;
struct sqlite3_stmt;
struct Sqlite {
    int (*open_v2)(const char*, sqlite3**, int, const char*);
    int (*prepare_v2)(sqlite3*, const char*, int, sqlite3_stmt**, const char**);
    int (*step)(sqlite3_stmt*);
    const void* (*column_blob)(sqlite3_stmt*, int);
    int (*column_bytes)(sqlite3_stmt*, int);
    int (*finalize)(sqlite3_stmt*);
    int (*close)(sqlite3*);
    HMODULE module = nullptr;
    bool loaded = false;
} g_sqlite;

constexpr int SQLITE_OPEN_READONLY = 0x1;
constexpr int SQLITE_ROW = 100;
constexpr int SQLITE_DONE = 101;

bool LoadSqlite() {
    if (g_sqlite.loaded) {
        return true;
    }
    HMODULE module = LoadLibraryExW(L"winsqlite3.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"winsqlite3.dll unavailable");
        return false;
    }
    auto get = [module](const char* name) {
        return (void*)GetProcAddress(module, name);
    };
    *(void**)&g_sqlite.open_v2 = get("sqlite3_open_v2");
    *(void**)&g_sqlite.prepare_v2 = get("sqlite3_prepare_v2");
    *(void**)&g_sqlite.step = get("sqlite3_step");
    *(void**)&g_sqlite.column_blob = get("sqlite3_column_blob");
    *(void**)&g_sqlite.column_bytes = get("sqlite3_column_bytes");
    *(void**)&g_sqlite.finalize = get("sqlite3_finalize");
    *(void**)&g_sqlite.close = get("sqlite3_close");
    g_sqlite.loaded = g_sqlite.open_v2 && g_sqlite.prepare_v2 &&
                      g_sqlite.step && g_sqlite.column_blob &&
                      g_sqlite.column_bytes && g_sqlite.finalize &&
                      g_sqlite.close;
    if (g_sqlite.loaded)
        g_sqlite.module = module;
    else
        FreeLibrary(module);
    return g_sqlite.loaded;
}

std::string ToUtf8(const std::wstring& text) {
    int size = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(),
                                   nullptr, 0, nullptr, nullptr);
    std::string result(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(),
                        result.data(), size, nullptr, nullptr);
    return result;
}

std::wstring FromUtf8(const std::string& text) {
    int size = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), (int)text.size(),
                                   nullptr, 0);
    std::wstring result(size, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.c_str(), (int)text.size(),
                        result.data(), size);
    return result;
}

std::string XmlUnescape(std::string s) {
    const std::pair<const char*, const char*> entities[] = {
        {"&lt;", "<"},   {"&gt;", ">"},   {"&quot;", "\""},
        {"&apos;", "'"}, {"&#xA;", "\n"}, {"&amp;", "&"}};
    for (auto [from, to] : entities) {
        for (size_t at = 0; (at = s.find(from, at)) != std::string::npos;
             at += strlen(to)) {
            s.replace(at, strlen(from), to);
        }
    }
    return s;
}
// Value of an attribute inside one tag, still XML-escaped.
std::string Attribute(const std::string& tag, const char* name) {
    std::string key = std::string(" ") + name + "=\"";
    size_t at = tag.find(key);
    if (at == std::string::npos) {
        return {};
    }
    at += key.size();
    size_t end = tag.find('"', at);
    return end == std::string::npos ? std::string() : tag.substr(at, end - at);
}
std::wstring NotificationFolder() {
    WCHAR localAppData[MAX_PATH];
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData,
                                 ARRAYSIZE(localAppData))) {
        return {};
    }
    return std::wstring(localAppData) + L"\\Microsoft\\Windows\\Notifications";
}

// One read-only connection, opened when first needed and kept by the worker
// thread (the only one that reads the database) until it ends: the worker reads
// every pass while cards are up. Closed and opened again after an error.
sqlite3* g_db = nullptr;

sqlite3* OpenNotificationDb() {
    if (g_db) {
        return g_db;
    }
    std::wstring folder = NotificationFolder();
    if (folder.empty() || !LoadSqlite()) {
        return nullptr;
    }
    std::string path = ToUtf8(folder + L"\\wpndatabase.db");
    if (g_sqlite.open_v2(path.c_str(), &g_db, SQLITE_OPEN_READONLY, nullptr) !=
        0) {
        Wh_Log(L"Opening the notification database failed");
        if (g_db) {
            g_sqlite.close(g_db);
            g_db = nullptr;
        }
    }
    return g_db;
}

void CloseNotificationDb() {
    if (g_db) {
        g_sqlite.close(g_db);
        g_db = nullptr;
    }
}

// Runs a query on the shared connection; on a failed prepare the connection is
// dropped, so the next read reopens it.
sqlite3_stmt* Prepare(const std::string& sql) {
    sqlite3* db = OpenNotificationDb();
    sqlite3_stmt* stmt = nullptr;
    if (db && g_sqlite.prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != 0) {
        stmt = nullptr;
        CloseNotificationDb();
    }
    return stmt;
}

std::vector<std::pair<std::string, std::string>> Elements(
    const std::string& xml,
    const char* name) {
    std::vector<std::pair<std::string, std::string>> result;
    std::string open = std::string("<") + name,
                close = std::string("</") + name + ">";
    for (size_t at = 0; (at = xml.find(open, at)) != std::string::npos;
         at += open.size()) {
        char next = at + open.size() < xml.size() ? xml[at + open.size()] : 0;
        if (next != ' ' && next != '>' && next != '/') {
            continue;  // <actions> when looking for <action>
        }
        size_t end = xml.find('>', at);
        if (end == std::string::npos) {
            break;
        }
        std::string content;
        if (xml[end - 1] != '/') {
            size_t stop = xml.find(close, end);
            if (stop == std::string::npos) {
                break;
            }
            content = xml.substr(end + 1, stop - end - 1);
        }
        result.push_back({xml.substr(at, end - at), content});
    }
    return result;
}

// The app's name as the banner shows it: what Start shows for the
// AppUserModelID, else the name the app registered for its notifications
// (HKCU\Software\Classes\AppUserModelId\<id>, e.g. Firefox's per-install id).
std::wstring AppName(const std::wstring& aumid) {
    std::wstring name;
    IShellItem* item = nullptr;
    if (SUCCEEDED(
            SHCreateItemFromParsingName((L"shell:AppsFolder\\" + aumid).c_str(),
                                        nullptr, IID_PPV_ARGS(&item)))) {
        PWSTR display = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &display)) &&
            display) {
            name = display;
            CoTaskMemFree(display);
        }
        item->Release();
    }
    if (name.empty()) {
        WCHAR value[256];
        DWORD size = sizeof(value);
        if (RegGetValueW(
                HKEY_CURRENT_USER,
                (L"Software\\Classes\\AppUserModelId\\" + aumid).c_str(),
                L"DisplayName", RRF_RT_REG_SZ, nullptr, value,
                &size) == ERROR_SUCCESS) {
            name = value;
        }
    }
    return name;
}

DWORD UserDword(const std::wstring& key, const wchar_t* name, DWORD missing) {
    DWORD value = 0, size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, key.c_str(), name, RRF_RT_REG_DWORD,
                        nullptr, &value, &size) == ERROR_SUCCESS
               ? value
               : missing;
}

// The only processes this mod runs in are the two Windows shell processes.
// The foreground game's path is compared locally, without input hooks or game
// integration.
struct OverlayOptions {
    std::wstring mode = L"auto", privacy = L"mask", extra;
    int duration = 3500, inset = 26, width = 560;
    bool known = true, sourceOnly = false;
    std::vector<std::wstring> gamePaths;
};
OverlayOptions g_overlay;

void LoadOverlayOptions() {
    OverlayOptions a;
    auto str = [](const wchar_t* key) {
        return std::wstring(
            WindhawkUtils::StringSetting(Wh_GetStringSetting(key)).get());
    };
    auto bounded = [](const wchar_t* key, int fallback, int lo, int hi) {
        int n = Wh_GetIntSetting(key);
        return std::clamp(n ? n : fallback, lo, hi);
    };
    a.mode = str(L"game.mode");
    a.privacy = str(L"game.privacy");
    a.extra = str(L"game.processes");
    a.duration = bounded(L"game.duration", 3500, 1500, 10000);
    a.inset = bounded(L"game.inset", 0, 0, 240);
    a.width = bounded(L"game.width", 560, 320, 880);
    a.known = Wh_GetIntSetting(L"game.known") != 0;
    a.sourceOnly = Wh_GetIntSetting(L"game.sourceOnly") != 0;
    HKEY list;
    if (a.known &&
        RegOpenKeyExW(HKEY_CURRENT_USER, L"System\\GameConfigStore\\Children",
                      0, KEY_READ, &list) == ERROR_SUCCESS) {
        for (DWORD i = 0; i < 4096; ++i) {
            WCHAR key[256], path[2048];
            DWORD n = ARRAYSIZE(key), bytes = sizeof(path);
            if (RegEnumKeyExW(list, i, key, &n, nullptr, nullptr, nullptr,
                              nullptr) != ERROR_SUCCESS)
                break;
            if (RegGetValueW(list, key, L"MatchedExeFullPath", RRF_RT_REG_SZ,
                             nullptr, path, &bytes) != ERROR_SUCCESS)
                continue;
            const wchar_t* base = wcsrchr(path, L'\\');
            if (!base || !_wcsicmp(base + 1, L"java.exe") ||
                !_wcsicmp(base + 1, L"javaw.exe") ||
                !_wcsicmp(base + 1, L"python.exe") ||
                !_wcsicmp(base + 1, L"chrome.exe") ||
                !_wcsicmp(base + 1, L"msedge.exe"))
                continue;
            a.gamePaths.emplace_back(path);
        }
        RegCloseKey(list);
    }
    g_overlay = std::move(a);
}

bool InGameList(const std::wstring& extra, const std::wstring& file) {
    for (size_t i = 0; i < extra.size();) {
        auto next = extra.find_first_of(L"|;\n；", i);
        std::wstring p = extra.substr(i, next - i);
        auto first = p.find_first_not_of(L" \t\r");
        if (first != std::wstring::npos) {
            p = p.substr(first, p.find_last_not_of(L" \t\r") - first + 1);
            if (!_wcsicmp(file.c_str(), p.c_str()))
                return true;
        }
        if (next == std::wstring::npos)
            break;
        i = next + 1;
    }
    return false;
}

// Called once on arrival and while an overlay is up, never on the game render
// path.
HMONITOR OverlayMonitor(bool* matchedGame = nullptr) {
    if (matchedGame)
        *matchedGame = false;
    HWND w = GetForegroundWindow();
    if (!w || w == GetDesktopWindow() || w == GetShellWindow() || IsIconic(w))
        return nullptr;
    WCHAR cls[96]{};
    GetClassNameW(w, cls, ARRAYSIZE(cls));
    if (!wcscmp(cls, L"WorkerW") || !wcscmp(cls, L"Progman") ||
        !wcscmp(cls, L"Shell_TrayWnd") ||
        !wcscmp(cls, L"Shell_SecondaryTrayWnd") ||
        !wcscmp(cls, L"GameNoticesCN"))
        return nullptr;
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    HMONITOR mon = MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST);
    if (!mon || !pid)
        return nullptr;
    if (g_overlay.mode == L"never")
        return nullptr;
    if (pid == GetCurrentProcessId())
        return nullptr;
    if (g_overlay.extra.empty() && g_overlay.gamePaths.empty())
        return nullptr;
    thread_local DWORD lastPid = 0;
    thread_local HWND lastWnd = nullptr;
    thread_local std::wstring lastExe;
    if (lastPid != pid || lastWnd != w) {
        lastExe.clear();
        if (HANDLE h =
                OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
            WCHAR path[2048];
            DWORD len = ARRAYSIZE(path);
            if (QueryFullProcessImageNameW(h, 0, path, &len))
                lastExe.assign(path, len);
            CloseHandle(h);
        }
        lastPid = pid;
        lastWnd = w;
    }
    if (lastExe.empty())
        return nullptr;
    auto matched = [&]() -> HMONITOR {
        if (matchedGame)
            *matchedGame = true;
        return CoversScreen(w, mon) ? mon : nullptr;
    };
    if (!g_overlay.extra.empty() &&
        InGameList(g_overlay.extra,
                   lastExe.substr(lastExe.find_last_of(L'\\') + 1)))
        return matched();
    for (const auto& path : g_overlay.gamePaths)
        if (!_wcsicmp(path.c_str(), lastExe.c_str()))
            return matched();
    return nullptr;
}

// Do not disturb (Focus assist): SHQueryUserNotificationState doesn't report it
// on Windows 11. The shell publishes the active profile as the WNF state
// WNF_SHEL_QUIETHOURS_ACTIVE_PROFILE_CHANGED (0 off, 1 priority only, 2 alarms
// only), read through ntdll's NtQueryWnfStateData (undocumented; if it's
// missing or fails, the check is skipped).
bool QuietHours() {
    using Query = LONG(NTAPI*)(const ULONGLONG*, const void*, const void*,
                               ULONG*, void*, ULONG*);
    static Query query = (Query)(void*)GetProcAddress(
        GetModuleHandleW(L"ntdll.dll"), "NtQueryWnfStateData");
    if (!query) {
        return false;
    }
    const ULONGLONG name = 0x0D83063EA3BF1C75;
    ULONG changeStamp = 0, profile = 0, size = sizeof(profile);
    return query(&name, nullptr, nullptr, &changeStamp, &profile, &size) >= 0 &&
           size == sizeof(profile) && profile;
}

// In a foreground game allow the passive overlay even when full-screen
// suppresses normal Windows banners. Respect DND and explicit per-app settings.
bool BannerAllowed(const std::wstring& aumid) {
    QUERY_USER_NOTIFICATION_STATE state;
    if (SUCCEEDED(SHQueryUserNotificationState(&state)) &&
        state != QUNS_ACCEPTS_NOTIFICATIONS && state != QUNS_APP) {
        if ((state != QUNS_RUNNING_D3D_FULL_SCREEN && state != QUNS_BUSY) ||
            !OverlayMonitor())
            return false;
    }
    if (QuietHours()) {
        return false;
    }
    const std::wstring settings =
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Setting"
        L"s";
    return UserDword(
               L"Software\\Microsoft\\Windows\\CurrentVersion\\PushNotification"
               L"s",
               L"ToastEnabled", 1) &&
           UserDword(settings, L"NOC_GLOBAL_SETTING_TOASTS_ENABLED", 1) &&
           UserDword(settings + L"\\" + aumid, L"Enabled", 1) &&
           UserDword(settings + L"\\" + aumid, L"ShowBanner", 1);
}
ToastInfo ToastFromPayload(const std::string& payload,
                           const std::wstring& aumid) {
    ToastInfo info;
    std::vector<std::wstring> texts;
    for (auto& [tag, content] : Elements(payload, "text")) {
        if (!content.empty() && Attribute(tag, "placement") != "attribution") {
            texts.push_back(FromUtf8(XmlUnescape(content)));
        }
    }
    for (size_t i = 0; i < texts.size(); i++) {
        if (i == 0) {
            info.title = texts[0];
        } else {
            info.text += (i > 1 ? L"\n" : L"") + texts[i];
        }
    }
    info.aumid = aumid;
    info.app = AppName(aumid);
    if (info.app.empty() && aumid.size() < 32 &&
        aumid.find_first_of(L":\\/") == std::wstring::npos)
        info.app = aumid;
    return info;
}

std::string Column(sqlite3_stmt* stmt, int index) {
    auto data = (const char*)g_sqlite.column_blob(stmt, index);
    int size = g_sqlite.column_bytes(stmt, index);
    return data && size > 0 ? std::string(data, size) : std::string();
}

// Toasts that arrived after lastArrival (ArrivalTime, a FILETIME). Not [Order]:
// it is the row id, and when an app removes its newest toasts (Discord does
// once a message is read) the next ones get the same numbers again. The first
// call (lastArrival -1) only finds the newest one: older toasts came before the
// mod.
std::vector<ToastInfo> NewStoredToasts(long long& lastArrival) {
    std::vector<ToastInfo> result;
    bool first = lastArrival < 0;
    bool read = false;  // a row came back: only then the first call sets where
                        // reading starts
    std::string sql = first ? "SELECT MAX(ArrivalTime) FROM Notification"
                            : "SELECT n.ArrivalTime, n.Payload, h.PrimaryId "
                              "FROM Notification n JOIN NotificationHandler h "
                              "ON h.RecordId = n.HandlerId WHERE n.Type = "
                              "'toast' AND n.ArrivalTime > " +
                                  std::to_string(lastArrival) +
                                  " ORDER BY n.ArrivalTime";
    if (sqlite3_stmt* stmt = Prepare(sql)) {
        while (g_sqlite.step(stmt) == SQLITE_ROW) {
            read = true;
            long long arrival = atoll(Column(stmt, 0).c_str());
            lastArrival = std::max(lastArrival, arrival);
            if (first) {
                break;
            }
            std::wstring aumid = FromUtf8(Column(stmt, 2));
            if (!BannerAllowed(aumid)) {
                continue;
            }
            ToastInfo info = ToastFromPayload(Column(stmt, 1), aumid);
            if (info.title.empty() && info.text.empty()) {
                continue;
            }
            info.id = L"stored#" + std::to_wstring(arrival);
            info.arrival = arrival;
            result.push_back(info);
        }
        g_sqlite.finalize(stmt);
    }
    // A failed first read (database busy or missing) tries again next time;
    // starting from 0 would make a card of every toast in the database.
    if (!first || read) {
        lastArrival = std::max(lastArrival, 0LL);
    }
    return result;
}
HANDLE g_stopEvent = nullptr, g_thread = nullptr, g_reload = nullptr;
IWICImagingFactory* g_wic = nullptr;
// The cards belong to the shell's explorer, the one that owns the desktop
// window. Others (folder windows in their own process, "Launch folder windows
// in a separate process") come and go, so they don't draw. At logon the desktop
// window may not exist yet. False: another process is the shell, or the mod is
// unloading.
bool IsShellProcess() {
    for (;;) {
        if (HWND shell = GetShellWindow()) {
            DWORD pid = 0;
            GetWindowThreadProcessId(shell, &pid);
            return pid == GetCurrentProcessId();
        }
        if (WaitForSingleObject(g_stopEvent, 500) == WAIT_OBJECT_0) {
            return false;
        }
    }
}
bool SystemUsesLightTheme() {
    DWORD value = 0, size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER,
                        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes"
                        L"\\Personalize",
                        L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr,
                        &value, &size) == ERROR_SUCCESS &&
           value != 0;
}
// Native WinUI is isolated from Explorer. Only the display-ready strings (after
// privacy rules) and the application icon enter this single-session, unnamed,
// one-way pipe. No notification logs.
extern "C" IMAGE_DOS_HEADER __ImageBase;
// The companion has its own machine-wide location. No Windhawk paths or
// user-controlled executable locations are consulted by Explorer.
std::wstring CompanionDirectory() {
    PWSTR base = nullptr;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_ProgramFiles, 0, nullptr, &base)))
        return {};
    std::wstring dir(base);
    CoTaskMemFree(base);
    return dir + L"\\WinNotice\\GameNoticesUI";
}

struct NativeHud {
    HANDLE process = nullptr, writer = nullptr, ready = nullptr;
    ULONGLONG retryAt = 0;
    bool showing = false;
    void close() {
        for (auto h : {writer, ready, process})
            if (h)
                CloseHandle(h);
        process = writer = ready = nullptr;
        showing = false;
    }
    void leaveGame() {
        if (running()) {
            close();
            retryAt = 0;
        }
    }
    bool running() {
        if (process && WaitForSingleObject(process, 0) == WAIT_OBJECT_0)
            close();
        return process != nullptr;
    }
    bool start(const std::wstring& folder) {
        if (running())
            return true;
        if (GetTickCount64() < retryAt)
            return false;
        retryAt = GetTickCount64() + 30000;
        if (folder.empty())
            return false;
        std::wstring exe = folder + L"\\GameNoticesUI.exe";
        if (GetFileAttributesW(exe.c_str()) == INVALID_FILE_ATTRIBUTES)
            return false;
        SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
        HANDLE reader = nullptr;
        if (!CreatePipe(&reader, &writer, &sa, 65536))
            return false;
        SetHandleInformation(writer, HANDLE_FLAG_INHERIT, 0);
        ready = CreateEventW(&sa, TRUE, FALSE, nullptr);
        HANDLE pass[]{reader, ready};
        SIZE_T bytes = 0;
        InitializeProcThreadAttributeList(nullptr, 1, 0, &bytes);
        std::vector<unsigned char> buf(bytes);
        STARTUPINFOEXW si{};
        si.StartupInfo.cb = sizeof(si);
        si.lpAttributeList = (LPPROC_THREAD_ATTRIBUTE_LIST)buf.data();
        if (ready && InitializeProcThreadAttributeList(si.lpAttributeList, 1, 0,
                                                       &bytes)) {
            if (UpdateProcThreadAttribute(
                    si.lpAttributeList, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
                    pass, sizeof(pass), nullptr, nullptr)) {
                std::wstring args = L"\"" + exe + L"\" " +
                                    std::to_wstring((uintptr_t)reader) + L" " +
                                    std::to_wstring((uintptr_t)ready);
                PROCESS_INFORMATION child{};
                if (CreateProcessW(exe.c_str(), args.data(), nullptr, nullptr,
                                   TRUE, EXTENDED_STARTUPINFO_PRESENT, nullptr,
                                   folder.c_str(), &si.StartupInfo, &child)) {
                    CloseHandle(child.hThread);
                    process = child.hProcess;
                }
            }
            DeleteProcThreadAttributeList(si.lpAttributeList);
        }
        CloseHandle(reader);
        if (!process)
            close();
        return process != nullptr;
    }
    bool send(const void* data, DWORD size) {
        if (!running() || WaitForSingleObject(g_stopEvent, 0) != WAIT_TIMEOUT)
            return false;
        DWORD wrote = 0;
        if (!WriteFile(writer, data, size, &wrote, nullptr) || wrote != size) {
            close();
            return false;
        }
        return true;
    }
    void hide() {
        if (showing) {
            int end = 0;
            send(&end, sizeof(end));
            showing = false;
        }
    }
    bool isReady() {
        return running() && WaitForSingleObject(ready, 0) == WAIT_OBJECT_0;
    }
};
NativeHud g_native;
// A frame carries a native-pixel icon. Sample the high-resolution Shell
// artwork once, using premultiplied alpha right through to the WinUI bitmap.
struct IconEntry {
    std::wstring key;
    int size;
    std::vector<unsigned char> pixels;
};
std::vector<IconEntry> g_iconCache;
std::vector<unsigned char> g_logoPixels;
void LoadIconPixels(const ToastInfo& t, int side) {
    g_logoPixels.assign(side * side * 4, 0);
    if (!g_wic)
        return;
    std::wstring aumid = t.aumid;
    if (aumid.empty()) {
        if (!_wcsicmp(t.app.c_str(), L"Outlook") || t.app == L"Outlook (new)")
            aumid =
                L"Microsoft.OutlookForWindows_8wekyb3d8bbwe!Microsoft."
                L"OutlookforWindows";
        else if (t.app == L"QQ")
            aumid = L"QQ";
        else if (t.app == L"飞书")
            aumid = L"com.electron.Feishu";
        else if (t.app == L"Telegram Desktop")
            aumid =
                L"TelegramMessengerLLP.TelegramDesktop_t4vj0pshhgkwm!Telegram."
                L"TelegramDesktop.Store";
    }
    if (!aumid.empty() && aumid.size() <= 240 &&
        aumid.find_first_of(L"\\/:") == std::wstring::npos) {
        for (const auto& hit : g_iconCache) {
            if (hit.size == side && hit.key == aumid) {
                g_logoPixels = hit.pixels;
                return;
            }
        }
        IShellItemImageFactory* factory = nullptr;
        if (SUCCEEDED(SHCreateItemFromParsingName(
                (L"shell:AppsFolder\\" + aumid).c_str(), nullptr,
                IID_PPV_ARGS(&factory)))) {
            HBITMAP bmp = nullptr;
            if (SUCCEEDED(factory->GetImage(
                    {256, 256}, (SIIGBF)(SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK),
                    &bmp)) &&
                bmp) {
                IWICBitmap* src = nullptr;
                if (SUCCEEDED(g_wic->CreateBitmapFromHBITMAP(
                        bmp, nullptr, WICBitmapUsePremultipliedAlpha, &src))) {
                    IWICFormatConverter* converter = nullptr;
                    if (SUCCEEDED(g_wic->CreateFormatConverter(&converter))) {
                        if (SUCCEEDED(converter->Initialize(
                                src, GUID_WICPixelFormat32bppPBGRA,
                                WICBitmapDitherTypeNone, nullptr, 0,
                                WICBitmapPaletteTypeMedianCut))) {
                            IWICBitmapScaler* small = nullptr;
                            if (SUCCEEDED(g_wic->CreateBitmapScaler(&small))) {
                                // Windows 11 WIC HighQualityCubic (4) has a
                                // prefilter for large ratios.
                                auto filter =
                                    static_cast<WICBitmapInterpolationMode>(4);
                                HRESULT hr = small->Initialize(converter, side,
                                                               side, filter);
                                if (FAILED(hr))
                                    hr = small->Initialize(
                                        converter, side, side,
                                        WICBitmapInterpolationModeFant);
                                if (SUCCEEDED(hr) &&
                                    SUCCEEDED(small->CopyPixels(
                                        nullptr, side * 4,
                                        (UINT)g_logoPixels.size(),
                                        g_logoPixels.data()))) {
                                    if (g_iconCache.size() >= 20)
                                        g_iconCache.erase(g_iconCache.begin());
                                    g_iconCache.push_back(
                                        {aumid, side, g_logoPixels});
                                }
                                small->Release();
                            }
                        }
                        converter->Release();
                    }
                    src->Release();
                }
                DeleteObject(bmp);
            }
            factory->Release();
        }
    }
}
struct CodeMatch {
    bool sensitive = false;
    std::wstring value;
};

CodeMatch ParseCode(const std::wstring& title, const std::wstring& body) {
    std::wstring s = title.substr(0, 1024) + L"\n" + body.substr(0, 4096);
    for (auto& c : s) {
        if (c == L'，')
            c = L'、';  // “验证码 012345，5 分钟有效” is not a grouped or
                        // decimal number
        else if (c >= 0xff01 && c <= 0xff5e)
            c -= 0xfee0;
        if (c == 0x3000 || c == 0xa0 || c == 0x200b || c == 0x202f)
            c = L' ';
        if (c >= L'A' && c <= L'Z')
            c += 32;
    }
    auto asciiLetter = [](wchar_t c) { return c >= L'a' && c <= L'z'; };
    auto dig = [](wchar_t c) { return c >= L'0' && c <= L'9'; };
    auto at = [&](size_t i) -> wchar_t { return i < s.size() ? s[i] : 0; };
    const wchar_t* terms[] = {L"验证码",
                              L"驗證碼",
                              L"校验码",
                              L"校驗碼",
                              L"认证码",
                              L"認證碼",
                              L"确认码",
                              L"確認碼",
                              L"动态码",
                              L"動態碼",
                              L"动态口令",
                              L"動態口令",
                              L"动态密码",
                              L"動態密碼",
                              L"一次性密码",
                              L"一次性密碼",
                              L"一次性口令",
                              L"一次性代码",
                              L"一次性代碼",
                              L"临时密码",
                              L"临时口令",
                              L"登录码",
                              L"登入碼",
                              L"登錄碼",
                              L"安全码",
                              L"安全碼",
                              L"安全代码",
                              L"安全代碼",
                              L"验证代码",
                              L"验证数字",
                              L"驗證代碼",
                              L"驗証碼",
                              L"验证口令",
                              L"短信码",
                              L"手機認證碼",
                              L"授權碼",
                              L"授权码",
                              L"二次验证",
                              L"两步验证",
                              L"二步验证",
                              L"双重认证",
                              L"verification code",
                              L"security code",
                              L"login code",
                              L"sign-in code",
                              L"one-time code",
                              L"one-time password",
                              L"one time password",
                              L"one time code",
                              L"authentication code",
                              L"confirmation code",
                              L"passcode",
                              L"otp",
                              L"2fa",
                              L"pin code",
                              L"your code",
                              L"code is",
                              L"kod",
                              L"código",
                              L"blik"};
    std::vector<std::pair<size_t, size_t>> marks;
    CodeMatch r;
    if (s.rfind(L"code:", 0) == 0 || s.rfind(L"code\n", 0) == 0)
        marks.emplace_back(0, 4);
    for (auto t : terms) {
        const size_t n = wcslen(t);
        for (size_t i = s.find(t); i != s.npos && marks.size() < 48;
             i = s.find(t, i + n)) {
            if (asciiLetter(*t) &&
                (asciiLetter(at(i - 1)) || asciiLetter(at(i + n))))
                continue;
            marks.emplace_back(i, i + n);
        }
    }
    r.sensitive = !marks.empty();
    if (!r.sensitive)
        return r;
    size_t best = 1000;
    bool tie = false;
    auto trim = [](std::wstring x) {
        constexpr wchar_t chars[] =
            L" \t\r\n:.,。,【】[]()「」『』\"'“”<>·#=-!、";
        auto a = x.find_first_not_of(chars);
        return a == x.npos ? std::wstring()
                           : x.substr(a, x.find_last_not_of(chars) + 1 - a);
    };
    auto allowedGap = [&](std::wstring g) {
        g = trim(g);
        static const wchar_t* bridges[] = {
            L"是",       L"为",           L"為",         L"是您",
            L"作为",     L"作為",         L"您的",       L"你的",
            L"您本次的", L"您本次登录的", L"本次登录的", L"的",
            L"登录",     L"登陆",         L"手机",       L"短信",
            L"安全",     L"邮箱",         L"为您提供的", L"请使用",
            L"请输入",   L"请填写",       L"请查收",     L"请勿泄露",
            L"本次",     L"本次登录",     L"is",         L"your",
            L"the",      L"for",          L"to log in",  L"to sign in",
            L"use",      L"to verify",    L"here is",    L"code",
            L"to login"};
        for (int j = 0; j < 6 && !g.empty(); j++) {
            size_t n = 0;
            for (auto w : bridges)
                if (g.rfind(w, 0) == 0)
                    n = std::max(n, wcslen(w));
            if (!n)
                return false;
            g = trim(g.substr(n));
        }
        return g.empty();
    };
    for (size_t i = 0; i < s.size();) {
        if (!dig(s[i])) {
            ++i;
            continue;
        }
        size_t a = i;
        std::wstring digits;
        while (dig(at(i)))
            digits += s[i++];
        if (digits.size() == 3 && (at(i) == L' ' || at(i) == L'-') &&
            dig(at(i + 1)) && dig(at(i + 2)) && dig(at(i + 3)) &&
            !dig(at(i + 4))) {
            digits += s.substr(i + 1, 3);
            i += 4;
        }
        if (digits.size() < 4 || digits.size() > 8 || asciiLetter(at(a - 1)) ||
            asciiLetter(at(i)) || at(a - 1) == L'+' || at(i) == L'%' ||
            at(i) == L'元' || at(i) == L'年' || at(i) == L'分' ||
            at(i) == L'秒' || at(i) == L'点' ||
            (wcschr(L".,/-:", at(i)) && dig(at(i + 1))) ||
            (wcschr(L".,/-:", at(a - 1)) && dig(at(a - 2))))
            continue;
        for (auto [lo, hi] : marks) {
            if (a < hi && i > lo)
                continue;
            bool after = a >= hi;
            size_t gap = after ? a - hi : lo - i;
            if (gap > 26)
                continue;
            auto bridge = s.substr(after ? hi : i, gap);
            if (!allowedGap(bridge))
                continue;
            // Prefer the number directly adjacent to the cue. Do not choose
            // between two equally plausible codes.
            auto score = trim(bridge).size() + (after ? 0u : 2u);
            if (score < best) {
                best = score;
                r.value = digits;
                tie = false;
            } else if (score == best && digits != r.value)
                tie = true;
        }
    }
    if (tie)
        r.value.clear();
    return r;
}
struct TopNotice {
    std::wstring id, source, headline, detail;
    ULONGLONG started = 0;
    int count = 0;
    bool secret = false;
};
std::wstring OneLine(const std::wstring& original, size_t limit = 160) {
    std::wstring result;
    for (wchar_t c : original) {
        if (result.size() >= limit) {
            if (!result.empty() && IS_HIGH_SURROGATE(result.back()))
                result.pop_back();
            result += L"…";
            break;
        }
        if ((c >= 0x202a && c <= 0x202e) || (c >= 0x2066 && c <= 0x2069))
            continue;
        if (iswspace(c) || c < 32 || c == 0x2028 || c == 0x2029) {
            if (!result.empty() && result.back() != L' ')
                result += L' ';
        } else
            result += c;
    }
    if (!result.empty() && result.back() == L' ')
        result.pop_back();
    return result;
}

TopNotice MakeTop(const ToastInfo& item,
                  const CodeMatch& match,
                  const OverlayOptions& options,
                  ULONGLONG now,
                  bool chinese = PRIMARYLANGID(GetUserDefaultUILanguage()) ==
                                 LANG_CHINESE) {
    TopNotice n;
    if (match.sensitive && options.privacy == L"skip")
        return n;
    n.id = item.id;
    n.started = now;
    n.count = 1;
    n.source = OneLine(item.app, 36);
    if (n.source.empty())
        n.source = chinese ? L"通知" : L"Notification";
    n.secret = match.sensitive;
    if (options.sourceOnly)
        n.headline = chinese ? L"有新通知" : L"New notification";
    else if (match.sensitive && options.privacy == L"digits" &&
             !match.value.empty())
        n.headline = (chinese ? L"验证码  " : L"Code  ") + match.value;
    else if (match.sensitive && options.privacy != L"show")
        n.headline = chinese ? L"收到验证码" : L"Verification code received";
    else {
        n.headline = OneLine(item.title, 64);
        n.detail = OneLine(item.text);
        if (n.detail == n.headline)
            n.detail.clear();
        if (n.headline == n.source || n.headline.empty()) {
            if (!n.detail.empty()) {
                n.headline = n.detail;
                n.detail.clear();
            } else if (n.headline.empty())
                n.headline = chinese ? L"有新通知" : L"New notification";
        }
    }
    return n;
}
bool Present(HMONITOR gameMonitor,
             HWND target,
             const ToastInfo& src,
             const TopNotice& n) {
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(gameMonitor, &mi))
        return false;
    RECT screen = mi.rcMonitor;
    DWORD life = g_overlay.duration;
    BOOL animateTop = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animateTop, 0);
    UINT dx = 96, dy = 96;
    GetDpiForMonitor(gameMonitor, MDT_EFFECTIVE_DPI, &dx, &dy);
    int flags = (n.secret ? 1 : 0) | (animateTop ? 2 : 0) |
                (SystemUsesLightTheme() ? 4 : 0);
    int side = std::clamp(MulDiv(24, dx, 96), 16, 96);
    LoadIconPixels(src, side);
    if (GetForegroundWindow() != target || !CoversScreen(target, gameMonitor))
        return false;
    int meta[] = {2,
                  (int)screen.left,
                  (int)screen.top,
                  (int)(screen.right - screen.left),
                  (int)(dx * 1000 / 96),
                  g_overlay.width,
                  g_overlay.inset,
                  (int)life,
                  flags,
                  side};
    std::vector<unsigned char> packet;
    auto append = [&](const void* p, size_t bytes) {
        auto data = static_cast<const unsigned char*>(p);
        packet.insert(packet.end(), data, data + bytes);
    };
    append(meta, sizeof(meta));
    auto foreground = (uint64_t)(uintptr_t)target;
    append(&foreground, sizeof(foreground));
    for (auto str : {&n.source, &n.headline, &n.detail}) {
        int bytes = (int)(str->size() * sizeof(wchar_t));
        append(&bytes, sizeof(bytes));
        append(str->data(), bytes);
    }
    append(g_logoPixels.data(), g_logoPixels.size());
    bool frameSent = g_native.send(packet.data(), (DWORD)packet.size());
    g_native.showing = frameSent;
    return frameSent;
}

// Out-of-context events are dispatched by the installing thread's message
// loop. Ignore unrelated window messages when no game is in the foreground.
bool g_foregroundChanged = false;
void CALLBACK
ForegroundEvent(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
    g_foregroundChanged = true;
}

DWORD NextWait(bool matchedGame, bool fullscreen) {
    if (!matchedGame)
        return INFINITE;
    return fullscreen ? 120 : 350;
}

DWORD WINAPI NoticeThread(void*) {
    if (!IsShellProcess() ||
        FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)))
        return 0;
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                     IID_PPV_ARGS(&g_wic));
    WNDCLASSW wc{};
    wc.hInstance = (HINSTANCE)&__ImageBase;
    wc.lpfnWndProc = DefWindowProcW;
    wc.lpszClassName = markerClass;
    if (!RegisterClassW(&wc)) {
        if (g_wic)
            g_wic->Release();
        CoUninitialize();
        return 0;
    }
    HWND marker = CreateWindowExW(
        WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT, markerClass,
        L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
    HWND active = nullptr;
    HMONITOR monitor = nullptr;
    long long last = -1;
    bool ready = false;
    auto pause = [&]() {
        if (ready)
            SetWindowTextW(marker, L"");
        ready = false;
        last = -1;
        g_native.hide();
        CloseNotificationDb();
    };
    HANDLE events[] = {g_stopEvent, g_reload};
    LoadOverlayOptions();
    const auto uiDir = CompanionDirectory();
    HWINEVENTHOOK hook =
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                        nullptr, ForegroundEvent, 0, 0, WINEVENT_OUTOFCONTEXT);
    DWORD wait = 0;
    g_foregroundChanged = true;
    while (marker && hook) {
        DWORD ev =
            MsgWaitForMultipleObjects(2, events, FALSE, wait, QS_ALLINPUT);
        if (ev == WAIT_OBJECT_0 || ev == WAIT_FAILED)
            break;
        if (ev == WAIT_OBJECT_0 + 1) {
            pause();
            active = nullptr;
            LoadOverlayOptions();
        }
        MSG msg{};
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (ev == WAIT_OBJECT_0 + 2 && !g_foregroundChanged)
            continue;
        g_foregroundChanged = false;
        HWND fg = GetForegroundWindow();
        bool matchedGame = false;
        HMONITOR mon = OverlayMonitor(&matchedGame);
        wait = NextWait(matchedGame, mon != nullptr);
        if (!mon || fg != GetForegroundWindow()) {
            if (active || ready)
                pause();
            active = nullptr;
            g_native.leaveGame();
            continue;
        }
        if (active != fg || monitor != mon) {
            pause();
            active = fg;
            monitor = mon;
        }
        if (QuietHours()) {
            if (ready)
                pause();
            continue;
        }
        if (!g_native.start(uiDir) || !g_native.isReady()) {
            if (ready)
                pause();
            continue;
        }
        if (!ready) {
            // Never replay a pre-game notification. The first query only gets a
            // timestamp.
            last = -1;
            NewStoredToasts(last);
            if (last < 0 || !g_db || fg != GetForegroundWindow() ||
                !CoversScreen(fg, mon))
                continue;
            WCHAR title[64]{};
            MarkerFor(fg, title);
            ready = SetWindowTextW(marker, title) != FALSE;
            continue;
        }
        auto current = NewStoredToasts(last);
        if (!g_db) {
            pause();
            continue;
        }
        if (current.empty())
            continue;
        // Forward each toast, even when multiple records arrived in the very
        // same poll. The UI owns row positions and per-card lifetimes.
        for (const auto& info : current) {
            TopNotice item = MakeTop(info, ParseCode(info.title, info.text),
                                     g_overlay, GetTickCount64());
            if (!item.count)
                continue;
            if (GetForegroundWindow() != fg || !CoversScreen(fg, mon) ||
                QuietHours() || !g_native.isReady() ||
                !Present(mon, fg, info, item)) {
                pause();
                break;
            }
        }
    }
    if (hook)
        UnhookWinEvent(hook);
    pause();
    g_native.close();
    if (marker)
        DestroyWindow(marker);
    UnregisterClassW(markerClass, wc.hInstance);
    if (g_wic)
        g_wic->Release();
    if (g_sqlite.module)
        FreeLibrary(g_sqlite.module);
    g_overlay = OverlayOptions{};
    std::vector<IconEntry>().swap(g_iconCache);
    std::vector<unsigned char>().swap(g_logoPixels);
    CoUninitialize();
    return 0;
}
BOOL Wh_ModInit() {
    WCHAR path[MAX_PATH];
    if (!GetModuleFileName(nullptr, path, ARRAYSIZE(path))) {
        return FALSE;
    }
    const WCHAR* base = wcsrchr(path, L'\\');
    base = base ? base + 1 : path;
    bool explorer = _wcsicmp(base, L"explorer.exe") == 0;
    if (!explorer && _wcsicmp(base, L"ShellExperienceHost.exe") != 0) {
        return FALSE;
    }
    if (explorer) {
        if (HWND shell = GetShellWindow()) {
            DWORD pid = 0;
            GetWindowThreadProcessId(shell, &pid);
            if (pid && pid != GetCurrentProcessId())
                return FALSE;
        }
    } else if (!WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook,
                                               &SetWindowPos_Original)) {
        return FALSE;
    }
    g_explorer = explorer;
    return TRUE;
}
void Wh_ModAfterInit() {
    if (!g_explorer)
        return;
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_reload = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_stopEvent && g_reload)
        g_thread = CreateThread(nullptr, 0, NoticeThread, nullptr, 0, nullptr);
}
void Wh_ModSettingsChanged() {
    if (g_reload)
        SetEvent(g_reload);
}
void Wh_ModBeforeUninit() {
    if (g_stopEvent)
        SetEvent(g_stopEvent);
    if (!g_explorer && SetWindowPos_Original)
        RestoreBanner();
}
void Wh_ModUninit() {
    if (g_stopEvent)
        SetEvent(g_stopEvent);
    if (g_thread) {
        while (WaitForSingleObject(g_thread, 100) == WAIT_TIMEOUT)
            CancelSynchronousIo(g_thread);
    }
    for (auto h : {g_thread, g_reload, g_stopEvent})
        if (h)
            CloseHandle(h);
}
