// ==WindhawkMod==
// @id              ping-diagnostics
// @name            Ping Diagnostics
// @name:pl-PL      Diagnoza pingu
// @description     A taskbar button with the current ping and a window that shows what causes connection problems: the router, the ISP or an app, plus Wi-Fi networks, ports in use and a problem log
// @description:pl-PL Guzik na pasku zadań z aktualnym pingiem i okienkiem, które pokazuje, skąd biorą się problemy z internetem: router, dostawca czy program, a także sieci Wi-Fi, zajęte porty i dziennik problemów
// @version         1.0
// @author          Parallax373
// @github          https://github.com/Parallax373
// @license         MIT
// @include         explorer.exe
// @include         windhawk.exe
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lole32 -loleaut32 -lruntimeobject -lshell32 -luser32 -liphlpapi -lws2_32 -lversion -lgdi32 -lwlanapi -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Ping Diagnostics

A taskbar button shows the current ping. Clicking it opens a small window that says
what is wrong and what to do about it.

![Ping Diagnostics](https://raw.githubusercontent.com/Parallax373/windhawk-mods/images/ping-diagnostics.png)

* **Cause**: the router, the ISP, a busy connection, or just one slow server. Hover over
  the icons to see the response time of each part of the route.
* **Advice**: whether restarting the router or closing an app is going to help.
* **Internet usage**: which apps are using the connection right now.
* **Wi-Fi networks**: connect, disconnect, and turn Wi-Fi on or off.
* **Ports in use**: which app is using a port, with an option to end it.
* **Problem history**: when a problem happened, how long it lasted, the ping and the
  cause. It's a CSV file separated by semicolons, kept
  separately for each user of the PC.

The interface is available in English and Polish.

## Good to know

* Windows 11 is required. Internet usage per app requires a recent version. It
  includes local traffic between programs on the same PC, and traffic of Windows
  services is shown as a single entry.
* While the mod is enabled, it pings four addresses once a second, also when the window is
  closed: the router, the first device of the ISP, the chosen address (1.1.1.1 by default)
  and 8.8.8.8, or 9.9.9.9 if 8.8.8.8 is the chosen address. The second address can't be
  changed. Only disabling the mod stops the pings. It doesn't send any other data.
* Windows shows the list of Wi-Fi networks only when location is turned on in Settings.
* Connecting to a new Wi-Fi network creates a regular Windows network profile with the
  password. Windows makes it available to all users of the PC and connects to the network
  automatically. The profile, and Wi-Fi being turned on or off, remain after the mod is
  disabled. Profiles can be removed in Settings > Network & internet > Wi-Fi.
* Measuring runs in a separate `windhawk.exe` process. The button, the window and the
  per-app usage are in Explorer.

## Styling

The window uses the Windows theme and can be styled with the Windows 11 Taskbar Styler
mod: `Button#PingDiagButton`, `FontIcon#PingDiagIcon`, `TextBlock#PingDiagText`,
`Border#PingDiagPanel`, `TextBlock#PingDiagTitle`, `TextBlock#PingDiagSubtitle`,
`FontIcon#PingDiagCauseIcon`, `TextBlock#PingDiagPing`.

Example: target `Border#PingDiagPanel`, style `CornerRadius=12`.

## Credits

Access to the taskbar's XAML tree is based on the method used in Taskbar Fluent Media
Player by Salyts (MIT license).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- position: start
  $name: Button position
  $name:pl-PL: Położenie guzika
  $options:
  - start: Next to Start and search
  - tray: On the right, before the tray and clock
  $options:pl-PL:
  - start: Obok Startu i wyszukiwarki
  - tray: Po prawej, przed zasobnikiem i zegarem
- showText: true
  $name: Show the number on the button
  $name:pl-PL: Pokazuj liczbę na guziku
- language: auto
  $name: Language
  $name:pl-PL: Język
  $options:
  - auto: Same as Windows
  - en: English
  - pl: Polski
  $options:pl-PL:
  - auto: Taki jak Windows
  - en: English
  - pl: Polski
- greenMax: 50
  $name: Green up to (ms)
  $name:pl-PL: Zielony do (ms)
- yellowMax: 80
  $name: Yellow up to (ms)
  $name:pl-PL: Żółty do (ms)
  $description: Above this value the ping is red and the problem is logged
  $description:pl-PL: Powyżej tej wartości ping jest czerwony, a problem trafia do dziennika
- target: 1.1.1.1
  $name: Address to ping
  $name:pl-PL: Adres do pomiaru pingu
  $description: An IPv4 address, e.g. of a game server
  $description:pl-PL: Adres IPv4, np. serwera gry
- busyKBs: 2000
  $name: Heavy traffic from (KB/s)
  $name:pl-PL: Duży ruch na łączu od (KB/s)
  $description: When the ping is high and the traffic exceeds this value, the cause is a busy connection
  $description:pl-PL: Gdy ping jest wysoki, a ruch przekracza tę wartość, przyczyną jest obciążone łącze
- logDays: 90
  $name: Days to keep the log
  $name:pl-PL: Ile dni trzymać dziennik
*/
// ==/WindhawkModSettings==

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iphlpapi.h>
#include <icmpapi.h>
#include <netioapi.h>
#include <shellapi.h>
#include <psapi.h>
#include <sddl.h>
#include <tlhelp32.h>
#include <wlanapi.h>

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cwctype>
#include <deque>
#include <map>
#include <string>
#include <vector>

// ============================================================================
// Shared: settings, state in shared memory, log
// ============================================================================

static bool g_polish;  // set together with the other settings

// Text in the interface language.
static PCWSTR T(PCWSTR english, PCWSTR polish) {
    return g_polish ? polish : english;
}

struct Config {
    bool atStart = true;
    bool showText = true;
    int greenMax = 50;
    int yellowMax = 80;
    int busyKBs = 2000;
    int logDays = 90;
    std::wstring target = L"1.1.1.1";
};

static Config LoadConfig() {
    Config c;
    auto position = WindhawkUtils::StringSetting::make(L"position");
    c.atStart = wcscmp(position, L"tray") != 0;
    auto language = WindhawkUtils::StringSetting::make(L"language");
    g_polish = !wcscmp(language, L"pl") || (wcscmp(language, L"en") && PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_POLISH);
    auto target = WindhawkUtils::StringSetting::make(L"target");
    if (*target.get()) c.target = target.get();
    c.showText = Wh_GetIntSetting(L"showText") != 0;
    c.greenMax = std::max(1, Wh_GetIntSetting(L"greenMax"));
    c.yellowMax = std::max(c.greenMax, Wh_GetIntSetting(L"yellowMax"));
    c.busyKBs = std::max(1, Wh_GetIntSetting(L"busyKBs"));
    c.logDays = std::max(1, Wh_GetIntSetting(L"logDays"));
    return c;
}

enum State : int {
    stMeasuring,
    stOk,
    stRouter,      // the first segment is slow or drops packets
    stNoRouter,    // the router doesn't respond at all
    stBusy,        // heavy traffic on the connection
    stIsp,         // high ping only past the router
    stNoInternet,  // the router responds, the internet doesn't
    stServer,      // only the chosen address is slow
    stCount
};

struct StateText {
    PCWSTR title;
    PCWSTR subtitle;
    PCWSTR glyph;
    int badSegment;  // 1 PC-router, 2 router-ISP, 3 ISP-internet, 0 none
};

static StateText GetStateText(int state) {
    const StateText texts[stCount] = {
        {T(L"Measuring", L"Trwa pomiar"), T(L"Results in a few seconds", L"Wynik za kilka sekund"), L"\xE774", 0},
        {T(L"Internet is working fine", L"Internet działa prawidłowo"), T(L"No problems detected", L"Nie wykryto problemów"), L"\xE73E", 0},
        {T(L"Router problem", L"Problem z routerem"), T(L"Check the cable or Wi-Fi", L"Sprawdź kabel lub Wi-Fi"), L"\xE701", 1},
        {T(L"No connection to the router", L"Brak połączenia z routerem"), T(L"Check the cable or Wi-Fi", L"Sprawdź kabel lub Wi-Fi"), L"\xE701", 1},
        {T(L"The connection is busy", L"Łącze jest obciążone"), T(L"Heavy traffic raises the ping", L"Duży ruch zwiększa ping"), L"\xE896", 2},
        {T(L"ISP problem", L"Problem u dostawcy"), T(L"This PC and the router work fine", L"Laptop i router działają prawidłowo"), L"\xEC05", 3},
        {T(L"No internet", L"Brak internetu"), T(L"The router works, the ISP doesn't respond", L"Router działa, dostawca nie odpowiada"), L"\xEC05", 2},
        {T(L"Slow target server", L"Wolny serwer docelowy"), T(L"Other connections are fine", L"Pozostałe połączenia są prawidłowe"), L"\xE774", 3},
    };
    return texts[state];
}

struct AppUse {
    int rxKBs;
    int txKBs;
    WCHAR name[48];
    WCHAR path[262];
};
constexpr int kMaxApps = 5;

struct Snapshot {
    alignas(8) ULONGLONG tick;  // GetTickCount64 of the last measurement
    int state;
    int ping;  // ms, -1 when there is no response
    int router;
    int isp;
    int jitter;
    int loss;  // percent
    int rxKBs;
    int txKBs;
    DWORD pid;
    int hasUsage;    // 1 when per-app usage is available
    int appCount;
    int dominant;  // 1 when the first app causes most of the traffic
    AppUse apps[kMaxApps];
};

struct SharedBlock {
    volatile LONG seq;  // odd value: write in progress
    Snapshot snap;
};
// windhawk.exe is 32-bit and Explorer is 64-bit, so the layout must match.
static_assert(offsetof(SharedBlock, snap) == 8 && offsetof(Snapshot, apps) == 56 &&
              sizeof(Snapshot) == 3200);

// Answers "what should I do?": restart the router, close an app or wait.
struct Advice {
    std::wstring restart = T(L"No", L"Nie"), program = T(L"No", L"Nie");
    std::wstring note;  // one sentence of explanation, or empty
    bool doRestart = false, doClose = false;
};

class Advisor {
   public:
    static constexpr ULONGLONG kRestartAfterMs = 120000;  // a short spike doesn't call for a restart
    static constexpr ULONGLONG kHoldMs = 15000;           // apps download in bursts

    Advice Update(Snapshot const& s, Config const& cfg, ULONGLONG now) {
        Advice a;
        if (s.state == stMeasuring) return {L"...", L"..."};
        bool line = s.state == stRouter || s.state == stNoRouter || s.state == stNoInternet;
        if (!line) since_ = 0;
        else if (!since_) since_ = now;

        if (s.state == stBusy || s.rxKBs + s.txKBs >= cfg.busyKBs) {
            auto names = Heaviest(s);
            if (!names.empty() || now - busyAt_ > kHoldMs) names_ = names;
            busyAt_ = now;
        }
        bool busy = busyAt_ && now - busyAt_ <= kHoldMs;

        // A saturated connection slows the router's replies too, so the app comes first.
        if (s.state == stBusy || (s.state == stRouter && busy)) {
            since_ = 0;  // time spent saturated doesn't point to a router fault
            if (names_.empty()) {
                a.program = T(L"Unknown", L"Nie wiadomo");
                a.note = s.hasUsage ? T(L"Can't tell which app is using the connection.", L"Nie widać, który program obciąża łącze.")
                                  : T(L"Per-app usage isn't available in this version of Windows.", L"Ta wersja Windows nie podaje ruchu programów.");
            } else if (names_ == T(L"Windows services", L"Usługi Windows")) {
                a.note = T(L"Windows is using the connection, usually for updates. Wait or pause them in Settings.", L"Łącze obciąża Windows, zwykle to aktualizacje. Poczekaj albo wstrzymaj je w Ustawieniach.");
            } else {
                a.program = T(L"Yes, ", L"Tak, ") + names_;
                a.doClose = true;
                a.note = T(L"Pausing its downloads or uploads is enough.", L"Możesz też tylko wstrzymać pobieranie lub wysyłanie.");
            }
            return a;
        }
        bool longEnough = since_ && now - since_ >= kRestartAfterMs;
        switch (s.state) {
            case stRouter:
            case stNoRouter:
            case stNoInternet:
                if (!longEnough) {
                    a.restart = T(L"Not yet", L"Jeszcze nie");
                    a.note = s.state == stNoInternet
                                 ? T(L"Wait 2 minutes, it may come back by itself.", L"Poczekaj 2 minuty, internet może sam wrócić.")
                                 : T(L"Check the cable or Wi-Fi first and wait 2 minutes.", L"Najpierw sprawdź kabel lub Wi-Fi i poczekaj 2 minuty.");
                } else {
                    a.restart = T(L"Yes", L"Tak");
                    a.doRestart = true;
                    a.note = T(L"Unplug the router for 30 seconds. If that doesn't help, ", L"Wyłącz router z prądu na 30 sekund. Jeśli to nie pomoże, ");
                    a.note += s.state == stNoInternet ? T(L"call your ISP.", L"zadzwoń do dostawcy.")
                                                      : T(L"check the cable or Wi-Fi.", L"sprawdź kabel lub Wi-Fi.");
                }
                break;
            case stIsp:
                if (s.isp > cfg.greenMax) {
                    a.restart = T(L"Might help", L"Może pomóc");
                    a.note = T(L"The delay is between the router and the ISP. If a restart doesn't help, report it to the ISP.", L"Opóźnienie powstaje między routerem a dostawcą. Jeśli restart nie pomoże, zgłoś to dostawcy.");
                } else {
                    a.restart = T(L"Won't help", L"Nie pomoże");
                    a.note = T(L"The problem is outside your home. If it doesn't go away, report it to the ISP.", L"Problem jest poza domem. Jeśli nie minie, zgłoś to dostawcy.");
                }
                break;
            case stServer:
                a.note = T(L"Only one server is slow. Wait or choose another one.", L"Wolny jest tylko jeden serwer. Poczekaj albo wybierz inny.");
                break;
        }
        return a;
    }

   private:
    // The app causing most of the traffic, or the two largest.
    static std::wstring Heaviest(Snapshot const& s) {
        auto kbs = [&](int i) { return s.apps[i].rxKBs + s.apps[i].txKBs; };
        if (!s.hasUsage || s.appCount < 1 || kbs(0) < 200) return {};
        std::wstring r = s.apps[0].name;
        if (!s.dominant && s.appCount > 1 && kbs(1) >= 200) r += std::wstring(T(L" and ", L" i ")) + s.apps[1].name;
        return r;
    }

    ULONGLONG since_ = 0, busyAt_ = 0;
    std::wstring names_;
};

// Per-app traffic, written by Explorer and read by the measuring process.
#define PD_USAGE_MAPPING L"Local\\PingDiagnostics_Usage"
constexpr int kMaxUsage = 64;
struct UsageEntry {
    alignas(8) ULONGLONG rx;
    ULONGLONG tx;
    DWORD pid;
    WCHAR path[262];
};
struct UsageBlock {
    volatile LONG seq;
    int count;
    alignas(8) ULONGLONG tick;
    int periodMs;
    int reserved;
    UsageEntry items[kMaxUsage];
};
static_assert(sizeof(UsageEntry) == 544 && offsetof(UsageBlock, items) == 24);

// App name from the file description, e.g. "Steam", or the file name if there is none.
static std::wstring FriendlyName(std::wstring const& path) {
    if (path.empty()) return T(L"Windows services", L"Usługi Windows");
    size_t slash = path.find_last_of(L"\\/");
    std::wstring file = slash == path.npos ? path : path.substr(slash + 1);
    if (!_wcsicmp(file.c_str(), L"svchost.exe") || !_wcsicmp(file.c_str(), L"System"))
        return T(L"Windows services", L"Usługi Windows");
    std::wstring name;
    DWORD zero, size = GetFileVersionInfoSizeW(path.c_str(), &zero);
    if (size) {
        std::vector<BYTE> data(size);
        struct Lang { WORD lang, page; } *langs = nullptr;
        UINT len = 0;
        if (GetFileVersionInfoW(path.c_str(), 0, size, data.data()) &&
            VerQueryValueW(data.data(), L"\\VarFileInfo\\Translation", (void**)&langs, &len) &&
            len >= sizeof(Lang)) {
            WCHAR key[80];
            swprintf_s(key, L"\\StringFileInfo\\%04x%04x\\FileDescription", langs->lang, langs->page);
            PCWSTR text = nullptr;
            if (VerQueryValueW(data.data(), key, (void**)&text, &len) && len > 1) name = text;
        }
    }
    while (!name.empty() && iswspace(name.back())) name.pop_back();
    if (name.empty() || name.size() > 40) {
        name = file;
        if (name.size() > 4 && !_wcsicmp(name.c_str() + name.size() - 4, L".exe"))
            name.resize(name.size() - 4);
    }
    std::replace(name.begin(), name.end(), L';', L',');
    return name.substr(0, 47);
}

#define PD_MAPPING L"Local\\PingDiagnostics_State"

static std::wstring UserSid() {
    std::wstring result;
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return result;
    alignas(TOKEN_USER) BYTE buf[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
    DWORD size;
    PWSTR sid;
    if (GetTokenInformation(token, TokenUser, buf, sizeof(buf), &size) &&
        ConvertSidToStringSidW(((TOKEN_USER*)buf)->User.Sid, &sid)) {
        result = sid;
        LocalFree(sid);
    }
    CloseHandle(token);
    return result;
}

// The storage folder is shared by all users of the PC, so each user has a separate file.
static std::wstring LogPath() {
    static const std::wstring path = [] {
        WCHAR dir[MAX_PATH]{};
        std::wstring sid = UserSid();
        if (sid.empty() || !Wh_GetModStoragePath(dir, ARRAYSIZE(dir))) return std::wstring();
        return std::wstring(dir) + L"\\internet-log-" + sid + L".csv";
    }();
    return path;
}

static std::wstring FromUtf8(std::string const& s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring w(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), w.data(), n);
    return w;
}

static std::string ToUtf8(std::wstring const& w) {
    int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), nullptr, 0,
                                nullptr, nullptr);
    std::string s(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), s.data(), n, nullptr,
                        nullptr);
    return s;
}

// Data lines of the log, without the header. False when the file can't be read.
static bool ReadLogLines(std::vector<std::wstring>& lines) {
    lines.clear();
    HANDLE f = CreateFileW(LogPath().c_str(), GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return GetLastError() == ERROR_FILE_NOT_FOUND;
    std::string data;
    char buf[8192];
    DWORD got = 0;
    BOOL ok;
    while ((ok = ReadFile(f, buf, sizeof(buf), &got, nullptr)) && got)
        data.append(buf, got);
    CloseHandle(f);
    if (!ok) return false;
    if (data.starts_with("\xEF\xBB\xBF")) data.erase(0, 3);
    std::wstring text = FromUtf8(data);
    size_t pos = 0;
    bool header = true;
    while (pos < text.size()) {
        size_t end = text.find(L'\n', pos);
        if (end == std::wstring::npos) end = text.size();
        std::wstring line = text.substr(pos, end - pos);
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        if (!header && !line.empty()) lines.push_back(line);
        header = false;
        pos = end + 1;
    }
    return true;
}

static std::vector<std::wstring> SplitFields(std::wstring const& line) {
    std::vector<std::wstring> out;
    size_t pos = 0;
    for (;;) {
        size_t end = line.find(L';', pos);
        out.push_back(line.substr(pos, end == std::wstring::npos ? end : end - pos));
        if (end == std::wstring::npos) return out;
        pos = end + 1;
    }
}

// ============================================================================
// Measuring: runs in a separate windhawk.exe process
// ============================================================================

namespace engine {

constexpr int kFail = -1;
constexpr int kNone = -2;
constexpr size_t kWindow = 15;
constexpr int kOpenAfterSec = 15;
constexpr int kCloseAfterSec = 30;

struct Sample {
    int router = kNone, isp = kNone, target = kNone, second = kNone;
};

struct Probe {
    HANDLE icmp = INVALID_HANDLE_VALUE;
    HANDLE event = nullptr;
    BYTE reply[sizeof(ICMP_ECHO_REPLY) + 128]{};
    bool pending = false;
    LARGE_INTEGER start{};

    bool Open() {
        icmp = IcmpCreateFile();
        event = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        return icmp != INVALID_HANDLE_VALUE && event;
    }
    void Close() {
        // Closing the handle cancels a pending request.
        if (icmp != INVALID_HANDLE_VALUE) IcmpCloseHandle(icmp);
        if (pending && event) WaitForSingleObject(event, 2000);
        if (event) CloseHandle(event);
        icmp = INVALID_HANDLE_VALUE;
        event = nullptr;
    }
    void Send(IPAddr addr, UCHAR ttl, DWORD timeoutMs) {
        static char payload[32] = "ping-diagnostics";
        pending = false;
        if (!addr) return;
        IP_OPTION_INFORMATION opt{};
        opt.Ttl = ttl;
        ResetEvent(event);
        QueryPerformanceCounter(&start);
        DWORD r = IcmpSendEcho2(icmp, event, nullptr, nullptr, addr, payload,
                                sizeof(payload), &opt, reply, sizeof(reply), timeoutMs);
        pending = r != 0 || GetLastError() == ERROR_IO_PENDING;
    }
    // Response time in ms, or kFail. `from` receives the address that replied.
    int Receive(bool expectExpired, IPAddr* from = nullptr) {
        if (!pending) return kFail;
        WaitForSingleObject(event, INFINITE);
        pending = false;
        if (!IcmpParseReplies(reply, sizeof(reply))) return kFail;
        auto* r = reinterpret_cast<ICMP_ECHO_REPLY*>(reply);
        bool good = r->Status == IP_SUCCESS ||
                    (expectExpired && r->Status == IP_TTL_EXPIRED_TRANSIT);
        if (!good) return kFail;
        if (from) *from = r->Address;
        return (int)r->RoundTripTime;
    }
};

static int Median(std::vector<int> v) {
    if (v.empty()) return kFail;
    std::nth_element(v.begin(), v.begin() + v.size() / 2, v.end());
    return v[v.size() / 2];
}

struct Stats {
    int median = kFail;
    int loss = 0;  // percent
    int jitter = 0;
    int count = 0;
    int trailingFails = 0;
};

static Stats Summarize(std::deque<Sample> const& w, int Sample::*field, size_t last) {
    Stats s;
    std::vector<int> ok;
    int fails = 0, jitterSum = 0, prev = -1;
    size_t from = w.size() > last ? w.size() - last : 0;
    for (size_t i = from; i < w.size(); i++) {
        int v = w[i].*field;
        if (v == kNone) continue;
        s.count++;
        if (v == kFail) {
            fails++;
            s.trailingFails++;
            continue;
        }
        s.trailingFails = 0;
        if (prev >= 0) jitterSum += std::abs(v - prev);
        prev = v;
        ok.push_back(v);
    }
    s.median = Median(ok);
    if (s.count) s.loss = fails * 100 / s.count;
    if (ok.size() > 1) s.jitter = jitterSum / (int)(ok.size() - 1);
    return s;
}

struct Verdict {
    State state = stMeasuring;
    bool logWorthy = false;
};

static Verdict Classify(std::deque<Sample> const& w, bool online, bool routerAnswers,
                        int trafficKBs, Config const& cfg) {
    if (!online) return {stNoRouter, true};
    if (w.size() < 5) return {};
    Stats router = Summarize(w, &Sample::router, kWindow);
    Stats target = Summarize(w, &Sample::target, kWindow);
    Stats second = Summarize(w, &Sample::second, kWindow);

    if (target.trailingFails >= 4 && second.trailingFails >= 4) {
        if (routerAnswers && router.trailingFails >= 4) return {stNoRouter, true};
        return {stNoInternet, true};
    }

    bool slow = target.median > cfg.greenMax;
    bool lossy = target.loss >= 10;
    if (!slow && !lossy) return {stOk, false};
    bool logWorthy = target.median > cfg.yellowMax || lossy;

    // Slow or lost router replies only matter when they also show up at the end
    // of the route. Otherwise the router just rarely answers pings.
    if (routerAnswers && (router.median > 20 || router.loss >= 20)) return {stRouter, true};

    // Compare losses when packets are lost, and times when the ping is high.
    bool secondFine = second.count >= 5 && second.median != kFail &&
                      second.median <= cfg.greenMax && second.loss < 10;
    if (secondFine) return {stServer, logWorthy};
    if (trafficKBs >= cfg.busyKBs) return {stBusy, logWorthy};
    return {stIsp, logWorthy};
}

static std::wstring FormatDateTime(FILETIME utc) {
    SYSTEMTIME t;
    SYSTEMTIME u;
    FileTimeToSystemTime(&utc, &u);
    SystemTimeToTzSpecificLocalTime(nullptr, &u, &t);
    WCHAR b[32];
    swprintf_s(b, L"%04d-%02d-%02d %02d:%02d", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute);
    return b;
}

// A date from the log or the clock, as shown in the window.
static std::wstring DisplayDate(SYSTEMTIME const& t) {
    WCHAR d[64]{}, h[32]{};
    if (g_polish) {
        swprintf_s(d, L"%02d.%02d.%04d", t.wDay, t.wMonth, t.wYear);
        swprintf_s(h, L"%02d:%02d", t.wHour, t.wMinute);
    } else {
        GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_SHORTDATE, &t, nullptr, d, ARRAYSIZE(d), nullptr);
        GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &t, nullptr, h, ARRAYSIZE(h));
    }
    return std::wstring(d) + L", " + h;
}

static bool ParseLogDate(std::wstring const& text, SYSTEMTIME& t) {
    int y, m, d, h, min;
    if (swscanf_s(text.c_str(), L"%d-%d-%d %d:%d", &y, &m, &d, &h, &min) != 5) return false;
    t = {};
    t.wYear = (WORD)y;
    t.wMonth = (WORD)m;
    t.wDay = (WORD)d;
    t.wHour = (WORD)h;
    t.wMinute = (WORD)min;
    return true;
}

static std::wstring FormatDuration(int sec) {
    WCHAR b[32];
    if (sec < 60)
        swprintf_s(b, L"%d s", sec);
    else if (sec < 3600)
        swprintf_s(b, L"%d min", sec / 60);
    else
        swprintf_s(b, L"%d h %d min", sec / 3600, sec % 3600 / 60);
    return b;
}

static PCWSTR CauseName(int state) {
    switch (state) {
        case stRouter: return T(L"Router problem", L"Problem z routerem");
        case stNoRouter: return T(L"No connection to the router", L"Brak połączenia z routerem");
        case stBusy: return T(L"Busy connection", L"Obciążone łącze");
        case stIsp: return T(L"ISP problem", L"Problem u dostawcy");
        case stNoInternet: return T(L"No internet", L"Brak internetu");
        case stServer: return T(L"Slow target server", L"Wolny serwer docelowy");
    }
    return T(L"Unknown cause", L"Przyczyna nieustalona");
}

class Journal {
   public:
    void Prune(int days) {
        std::vector<std::wstring> lines;
        if (!ReadLogLines(lines) || lines.empty()) return;
        FILETIME nowFt;
        GetSystemTimeAsFileTime(&nowFt);
        ULONGLONG now = ToU64(nowFt);
        std::vector<std::wstring> keep;
        for (auto& l : lines) {
            SYSTEMTIME t{};
            FILETIME ft{};
            if (ParseLogDate(l, t) && SystemTimeToFileTime(&t, &ft) &&
                now > ToU64(ft) + (ULONGLONG)(days + 1) * 86400 * 10000000)
                continue;
            keep.push_back(l);
        }
        if (keep.size() == lines.size()) return;
        std::wstring tmp = LogPath() + L".tmp";
        DeleteFileW(tmp.c_str());
        std::wstring all;
        for (auto& l : keep) all += l + L"\r\n";
        if (Append(tmp, all))
            MoveFileExW(tmp.c_str(), LogPath().c_str(), MOVEFILE_REPLACE_EXISTING);
    }

    // Called once per measurement.
    // `app`: the app using the connection, or an empty string.
    void Update(Verdict v, Sample const& s, int rxKBs, int txKBs, ULONGLONG nowMs,
                std::wstring const& app = {}) {
        if (v.logWorthy) {
            if (!bad_) {
                bad_ = true;
                Reset(nowMs);
            }
            lastBadMs_ = nowMs;
            causes_[v.state]++;
            if (v.state == stBusy && !app.empty()) apps_[app]++;
            Add(s, rxKBs, txKBs);
        } else if (bad_) {
            bool confirmed = lastBadMs_ - startMs_ >= kOpenAfterSec * 1000;
            if (!confirmed || nowMs - lastBadMs_ >= kCloseAfterSec * 1000) Finish();
        }
        Flush();
    }

    // Closes the current entry, e.g. after sleep or when the mod is disabled.
    void Finish() {
        if (bad_ && lastBadMs_ - startMs_ >= kOpenAfterSec * 1000) {
            int cause = (int)(std::max_element(causes_, causes_ + stCount) - causes_);
            std::wstring causeText = CauseName(cause);
            if (cause == stBusy && !apps_.empty())
                causeText += L": " + std::max_element(apps_.begin(), apps_.end(), [](auto& a, auto& b) {
                                         return a.second < b.second;
                                     })->first;
            WCHAR line[500];
            auto avg = [](LONGLONG sum, int n) { return n ? (int)(sum / n) : 0; };
            swprintf_s(line, L"%s;%s;%s;%s;%s;%d;%s;%s;%d;%d\r\n",
                       FormatDateTime(startFt_).c_str(),
                       FormatDuration((int)((lastBadMs_ - startMs_) / 1000)).c_str(),
                       causeText.c_str(), Num(maxPing_, pingN_).c_str(),
                       Num(avg(pingSum_, pingN_), pingN_).c_str(),
                       total_ ? (total_ - pingN_) * 100 / total_ : 0,
                       Num(avg(routerSum_, routerN_), routerN_).c_str(),
                       Num(avg(ispSum_, ispN_), ispN_).c_str(), avg(rxSum_, total_),
                       avg(txSum_, total_));
            pending_ += line;
        }
        bad_ = false;
        Flush();
    }

   private:
    static ULONGLONG ToU64(FILETIME f) {
        return ((ULONGLONG)f.dwHighDateTime << 32) | f.dwLowDateTime;
    }
    static std::wstring Num(int v, int n) { return n ? std::to_wstring(v) : T(L"none", L"brak"); }

    void Reset(ULONGLONG nowMs) {
        startMs_ = nowMs;
        GetSystemTimeAsFileTime(&startFt_);
        std::fill(causes_, causes_ + stCount, 0);
        apps_.clear();
        pingSum_ = routerSum_ = ispSum_ = rxSum_ = txSum_ = 0;
        total_ = pingN_ = routerN_ = ispN_ = maxPing_ = 0;
    }
    void Add(Sample const& s, int rx, int tx) {
        total_++;
        if (s.target >= 0) {
            pingSum_ += s.target;
            pingN_++;
            maxPing_ = std::max(maxPing_, s.target);
        }
        if (s.router >= 0) routerSum_ += s.router, routerN_++;
        if (s.isp >= 0) ispSum_ += s.isp, ispN_++;
        rxSum_ += rx;
        txSum_ += tx;
    }
    // A file open in Excel is locked: the entry waits in memory.
    void Flush() {
        if (!pending_.empty() && Append(LogPath(), pending_)) pending_.clear();
    }
    static bool Append(std::wstring const& path, std::wstring const& text) {
        HANDLE f = CreateFileW(path.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ, nullptr,
                               OPEN_ALWAYS, 0, nullptr);
        if (f == INVALID_HANDLE_VALUE) return false;
        LARGE_INTEGER size{};
        GetFileSizeEx(f, &size);
        std::string out;
        if (size.QuadPart == 0)
            out = "\xEF\xBB\xBF" +
                  ToUtf8(T(L"Start;Duration;Cause;Highest ping (ms);Average ping (ms);"
                           L"Packet loss (%);Router (ms);ISP (ms);Download (KB/s);Upload (KB/s)\r\n",
                           L"Początek;Czas trwania;Przyczyna;Najwyższy ping (ms);Średni ping (ms);"
                           L"Utracone pakiety (%);Router (ms);Dostawca (ms);Pobieranie (KB/s);"
                           L"Wysyłanie (KB/s)\r\n"));
        out += ToUtf8(text);
        DWORD written = 0;
        BOOL ok = WriteFile(f, out.data(), (DWORD)out.size(), &written, nullptr);
        CloseHandle(f);
        return ok && written == out.size();
    }

    bool bad_ = false;
    ULONGLONG startMs_ = 0, lastBadMs_ = 0;
    FILETIME startFt_{};
    int causes_[stCount]{};
    std::map<std::wstring, int> apps_;
    LONGLONG pingSum_ = 0, routerSum_ = 0, ispSum_ = 0, rxSum_ = 0, txSum_ = 0;
    int total_ = 0, pingN_ = 0, routerN_ = 0, ispN_ = 0, maxPing_ = 0;
    std::wstring pending_;
};

// Average usage per app over the last few seconds. An app that stops transferring
// data stays on the list for another kKeepMs.
class Usage {
   public:
    ~Usage() { Close(); }

    static constexpr ULONGLONG kKeepMs = 120000;

    // rxKBs, txKBs: traffic of the whole network adapter in the last second.
    void Fill(Snapshot& out, int rxKBs, int txKBs) {
        AddAdapter(rxKBs, txKBs);
        Poll();
        Summarize(out);
    }
    void AddAdapter(int rxKBs, int txKBs) {
        nic_.push_back({rxKBs, txKBs});
        if (nic_.size() > 6) nic_.pop_front();
    }

    void Summarize(Snapshot& out) {
        out.hasUsage = (LONGLONG)(GetTickCount64() - lastTick_) < 4000;
        if (!out.hasUsage || history_.empty()) return;
        std::map<std::wstring, std::pair<ULONGLONG, ULONGLONG>> sum;
        ULONGLONG period = 0;
        for (auto& h : history_) {
            period += h.periodMs;
            for (auto& i : h.items) {
                sum[i.path].first += i.rx;
                sum[i.path].second += i.tx;
            }
        }
        if (!period) return;
        std::vector<Row> list;
        for (auto& [path, r] : recent_) {
            auto it = sum.find(path);
            Row row{path, 0, 0, r.score};
            if (it != sum.end()) {
                row.rx = (int)(it->second.first * 1000 / 1024 / period);
                row.tx = (int)(it->second.second * 1000 / 1024 / period);
            }
            list.push_back(row);
        }
        LimitToAdapter(list);
        int total = 0;
        for (auto& row : list) total += row.rx + row.tx;
        // Noticeable traffic decides the order immediately. For light traffic the last
        // minute counts, so that rows don't swap places every second.
        auto loud = [](Row const& r) { return r.rx + r.tx >= 50 ? r.rx + r.tx : 0; };
        std::sort(list.begin(), list.end(), [&](Row const& a, Row const& b) {
            return loud(a) != loud(b) ? loud(a) > loud(b) : a.recent > b.recent;
        });
        for (auto& [path, rx, tx, recent] : list) {
            if (out.appCount == kMaxApps) break;
            AppUse& a = out.apps[out.appCount];
            a.rxKBs = rx;
            a.txKBs = tx;
            auto& name = names_[path];
            if (name.empty()) name = FriendlyName(path);
            wcsncpy_s(a.name, name.c_str(), _TRUNCATE);
            wcsncpy_s(a.path, path.c_str(), _TRUNCATE);
            if (!out.appCount)
                out.dominant = total && (rx + tx) * 2 >= total;
            out.appCount++;
        }
    }

   private:
    struct Item { std::wstring path; ULONGLONG rx, tx; };
    struct Second { int periodMs; std::vector<Item> items; };
    struct Row { std::wstring path; int rx, tx; double recent; };

    // The counters include local traffic, which never reaches the adapter. They don't
    // cover Windows services, which then show up as the part nobody accounts for.
    void LimitToAdapter(std::vector<Row>& list) {
        if (nic_.empty()) return;
        int maxRx = 0, maxTx = 0, all = 0, known = 0;
        for (auto& [rx, tx] : nic_) {
            maxRx = std::max(maxRx, rx);
            maxTx = std::max(maxTx, tx);
            all += rx + tx;
        }
        all /= (int)nic_.size();
        for (auto& r : list) {
            r.rx = std::min(r.rx, maxRx);
            r.tx = std::min(r.tx, maxTx);
            known += r.rx + r.tx;
        }
        int rest = all - known;
        if (rest < 200 || rest * 5 < all * 2) return;
        bool down = maxRx >= maxTx;
        std::erase_if(list, [](Row const& r) { return r.path.empty(); });
        list.push_back({L"", down ? rest : 0, down ? 0 : rest, 0});
    }

    void Close() {
        if (block_) UnmapViewOfFile(block_);
        if (map_) CloseHandle(map_);
        block_ = nullptr;
        map_ = nullptr;
    }
    void Poll() {
        if (!block_) {
            map_ = OpenFileMappingW(FILE_MAP_READ, FALSE, PD_USAGE_MAPPING);
            if (!map_) return;
            block_ = (const UsageBlock*)MapViewOfFile(map_, FILE_MAP_READ, 0, 0, sizeof(UsageBlock));
            if (!block_) return Close();
        }
        static UsageBlock copy;
        bool ok = false;
        for (int i = 0; i < 20 && !ok; i++) {
            LONG a = block_->seq;
            MemoryBarrier();
            memcpy((void*)&copy, (const void*)block_, sizeof(copy));
            MemoryBarrier();
            ok = !(a & 1) && a == block_->seq;
        }
        if (!ok) return;
        if (copy.tick && GetTickCount64() - copy.tick > 5000) {  // Explorer has exited
            history_.clear();
            recent_.clear();
            return Close();
        }
        if (copy.tick == lastTick_ || !copy.tick) return;
        Accept(copy);
    }

   public:
    void Accept(UsageBlock& copy) {
        lastTick_ = copy.tick;
        Second s{std::clamp(copy.periodMs, 1, 60000), {}};
        for (int i = 0; i < std::clamp(copy.count, 0, kMaxUsage); i++) {
            UsageEntry& u = copy.items[i];
            u.path[ARRAYSIZE(u.path) - 1] = 0;
            s.items.push_back({u.path, u.rx, u.tx});
        }
        for (auto& [path, r] : recent_) r.score *= 0.985;
        for (auto& i : s.items) {
            if (!(i.rx + i.tx)) continue;
            auto& r = recent_[i.path];
            r.score += (double)(i.rx + i.tx);
            r.tick = copy.tick;
        }
        std::erase_if(recent_, [&](auto& e) { return copy.tick - e.second.tick > kKeepMs; });
        history_.push_back(std::move(s));
        if (history_.size() > 5) history_.pop_front();
    }

   private:
    struct Recent { double score = 0; ULONGLONG tick = 0; };
    std::map<std::wstring, Recent> recent_;

    HANDLE map_ = nullptr;
    const UsageBlock* block_ = nullptr;
    ULONGLONG lastTick_ = 0;
    std::deque<Second> history_;
    std::deque<std::pair<int, int>> nic_;
    std::map<std::wstring, std::wstring> names_;
};

#ifdef _WIN64
// Traffic of each process, counted by Windows itself. Available in recent versions of Windows 11,
// without administrator rights, but only to 64-bit processes, so it runs in Explorer.
class Sampler {
   public:
    ~Sampler() { Close(); }

    // False when this version of Windows doesn't provide the counters.
    bool Open() {
        query_ = (Query_t)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryInformationProcess");
        Counters c;
        if (!query_ || !Read(GetCurrentProcess(), c)) return false;
        map_ = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(UsageBlock),
                                  PD_USAGE_MAPPING);
        if (map_) block_ = (UsageBlock*)MapViewOfFile(map_, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(UsageBlock));
        return block_ != nullptr;
    }

    void Sample() {
        ULONGLONG now = GetTickCount64();
        std::vector<DWORD> pids(4096);
        DWORD bytes = 0;
        if (!K32EnumProcesses(pids.data(), (DWORD)(pids.size() * sizeof(DWORD)), &bytes)) return;
        pids.resize(bytes / sizeof(DWORD));
        for (DWORD pid : pids) {
            auto [it, added] = known_.try_emplace(pid);
            Process& p = it->second;
            p.alive = true;
            if (!added) continue;
            // Protected processes can't be opened. They are remembered without a handle.
            p.handle = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
            // A process started since the last sample counts from zero.
            if (p.handle && !lastTick_) Read(p.handle, p.last);
        }
        std::map<std::wstring, Counters> byPath;
        for (auto it = known_.begin(); it != known_.end();) {
            Process& p = it->second;
            Counters c;
            if (p.handle && Read(p.handle, c)) {
                Counters d{c.rx - p.last.rx, c.tx - p.last.tx};
                if (c.rx >= p.last.rx && c.tx >= p.last.tx && d.rx + d.tx) {
                    if (p.path.empty()) {
                        WCHAR b[1024];
                        DWORD len = ARRAYSIZE(b);
                        if (QueryFullProcessImageNameW(p.handle, 0, b, &len)) p.path = b;
                    }
                    auto& sum = byPath[p.path];
                    sum.rx += d.rx;
                    sum.tx += d.tx;
                }
                p.last = c;
            }
            // The open handle keeps the PID from being reused, so close it soon.
            if (p.alive) {
                p.alive = false;
                ++it;
            } else {
                if (p.handle) CloseHandle(p.handle);
                it = known_.erase(it);
            }
        }

        std::vector<std::pair<std::wstring, Counters>> list(byPath.begin(), byPath.end());
        std::sort(list.begin(), list.end(), [](auto& a, auto& b) {
            return a.second.rx + a.second.tx > b.second.rx + b.second.tx;
        });
        if (list.size() > kMaxUsage) list.resize(kMaxUsage);
        InterlockedOr(&block_->seq, 1);
        MemoryBarrier();
        block_->count = (int)list.size();
        block_->periodMs = lastTick_ ? (int)(now - lastTick_) : 1000;
        for (size_t i = 0; i < list.size(); i++) {
            UsageEntry& u = block_->items[i];
            u.rx = list[i].second.rx;
            u.tx = list[i].second.tx;
            u.pid = 0;
            wcsncpy_s(u.path, list[i].first.c_str(), _TRUNCATE);
        }
        block_->tick = now;
        MemoryBarrier();
        InterlockedIncrement(&block_->seq);
        lastTick_ = now;
    }

   private:
    struct Counters { ULONGLONG rx = 0, tx = 0; };
    struct Process {
        HANDLE handle = nullptr;
        bool alive = false;
        Counters last;
        std::wstring path;
    };
    using Query_t = LONG(NTAPI*)(HANDLE, int, void*, ULONG, ULONG*);

    bool Read(HANDLE process, Counters& c) {
        constexpr int kProcessNetworkIoCounters = 114;
        return query_(process, kProcessNetworkIoCounters, &c, sizeof(c), nullptr) >= 0;
    }
    void Close() {
        for (auto& [pid, p] : known_)
            if (p.handle) CloseHandle(p.handle);
        known_.clear();
        if (block_) UnmapViewOfFile(block_);
        if (map_) CloseHandle(map_);
        block_ = nullptr;
        map_ = nullptr;
    }

    Query_t query_ = nullptr;
    HANDLE map_ = nullptr;
    UsageBlock* block_ = nullptr;
    ULONGLONG lastTick_ = 0;
    std::map<DWORD, Process> known_;
};
#endif

using PublishFn = void (*)(Snapshot const&);

// The measuring loop. Ends when the `stop` event is set.
static void Run(HANDLE stop, Config const& cfg, PublishFn publish) {
    Probe pr[4];
    bool opened = true;
    for (auto& p : pr) opened = p.Open() && opened;
    if (!opened) {
        Wh_Log(L"Can't open ICMP");
        for (auto& p : pr) p.Close();
        return;
    }

    IN_ADDR targetAddr{};
    if (InetPtonW(AF_INET, cfg.target.c_str(), &targetAddr) != 1)
        InetPtonW(AF_INET, L"1.1.1.1", &targetAddr);
    IN_ADDR secondAddr{};
    InetPtonW(AF_INET, L"8.8.8.8", &secondAddr);
    if (secondAddr.s_addr == targetAddr.s_addr) InetPtonW(AF_INET, L"9.9.9.9", &secondAddr);

    std::deque<Sample> window;
    std::deque<int> traffic;
    Journal journal;
    journal.Prune(cfg.logDays);
    Usage usage;

    IPAddr gateway = 0;  // 0 when the route has no next hop, e.g. in a VPN tunnel
    bool online = false;
    NET_LUID luid{};
    int hopTtl = 0, hopSearch = 2, hopTries = 0;
    bool routerAnswers = false;
    ULONG64 lastRx = 0, lastTx = 0;
    ULONGLONG lastMs = 0, trafficMs = 0;
    State shown = stMeasuring, candidate = stMeasuring;
    int candidateCount = 0;

    for (unsigned cycle = 0;; cycle++) {
        ULONGLONG begin = GetTickCount64();
        if (lastMs && begin - lastMs > 15000) {  // the PC was asleep
            journal.Finish();
            window.clear();
            traffic.clear();
            trafficMs = 0;
            shown = candidate = stMeasuring;
        }
        lastMs = begin;

        if (cycle % 5 == 0 || !online) {
            SOCKADDR_INET dest{}, source{};
            dest.si_family = AF_INET;
            dest.Ipv4.sin_addr = targetAddr;
            MIB_IPFORWARD_ROW2 route{};
            IPAddr gw = 0;
            NET_LUID newLuid{};
            online = GetBestRoute2(nullptr, 0, nullptr, &dest, 0, &route, &source) == NO_ERROR;
            if (online) {
                gw = route.NextHop.Ipv4.sin_addr.s_addr;
                newLuid = route.InterfaceLuid;
            }
            if (gw != gateway || newLuid.Value != luid.Value) {
                gateway = gw;
                luid = newLuid;
                hopTtl = 0;
                hopSearch = 2;
                hopTries = 0;
                routerAnswers = false;
                trafficMs = 0;
                window.clear();
                traffic.clear();
            }
        }

        int rxKBs = 0, txKBs = 0;
        MIB_IF_ROW2 row{};
        row.InterfaceLuid = luid;
        if (luid.Value && GetIfEntry2(&row) == NO_ERROR) {
            ULONGLONG now = GetTickCount64();
            if (trafficMs && now > trafficMs && row.InOctets >= lastRx &&
                row.OutOctets >= lastTx) {
                ULONGLONG dt = now - trafficMs;
                rxKBs = (int)((row.InOctets - lastRx) * 1000 / 1024 / dt);
                txKBs = (int)((row.OutOctets - lastTx) * 1000 / 1024 / dt);
            }
            lastRx = row.InOctets;
            lastTx = row.OutOctets;
            trafficMs = now;
        }
        traffic.push_back(rxKBs + txKBs);
        if (traffic.size() > 10) traffic.pop_front();
        int avgTraffic = 0;
        for (int t : traffic) avgTraffic += t;
        avgTraffic /= (int)traffic.size();

        Sample s;
        bool searching = !hopTtl && hopSearch <= 6;
        bool probeHop = gateway && (hopTtl || searching);
        if (online) {
            if (gateway) pr[0].Send(gateway, 64, 900);
            if (probeHop)
                pr[1].Send(targetAddr.s_addr, (UCHAR)(hopTtl ? hopTtl : hopSearch), 900);
            pr[2].Send(targetAddr.s_addr, 128, 900);
            pr[3].Send(secondAddr.s_addr, 128, 900);
            if (gateway) s.router = pr[0].Receive(false);
            if (probeHop) {
                IPAddr from = 0;
                int v = pr[1].Receive(true, &from);
                if (hopTtl) {
                    s.isp = v;
                } else if (v != kFail && from != targetAddr.s_addr) {
                    hopTtl = hopSearch;
                    s.isp = v;
                } else if (++hopTries >= 2) {
                    hopSearch++;
                    hopTries = 0;
                }
            }
            s.target = pr[2].Receive(false);
            s.second = pr[3].Receive(false);
            if (s.router >= 0) routerAnswers = true;
        }
        window.push_back(s);
        if (window.size() > kWindow) window.pop_front();

        Verdict v = Classify(window, online, routerAnswers, avgTraffic, cfg);
        Snapshot out{};
        usage.Fill(out, rxKBs, txKBs);
        journal.Update(v, s, rxKBs, txKBs, begin, out.dominant ? out.apps[0].name : L"");

        // The headline changes only after the new state has lasted a few seconds.
        if (v.state == candidate)
            candidateCount++;
        else
            candidate = v.state, candidateCount = 1;
        if (candidateCount >= 4 || shown == stMeasuring) shown = candidate;

        Stats recent = Summarize(window, &Sample::target, 5);
        Stats full = Summarize(window, &Sample::target, kWindow);
        out.tick = GetTickCount64();
        out.state = shown;
        out.ping = recent.median;
        out.router = Summarize(window, &Sample::router, kWindow).median;
        out.isp = Summarize(window, &Sample::isp, kWindow).median;
        out.jitter = full.jitter;
        out.loss = full.loss;
        out.rxKBs = rxKBs;
        out.txKBs = txKBs;
        out.pid = GetCurrentProcessId();
        publish(out);

        ULONGLONG spent = GetTickCount64() - begin;
        if (WaitForSingleObject(stop, spent < 1000 ? (DWORD)(1000 - spent) : 1) ==
            WAIT_OBJECT_0)
            break;
    }
    journal.Finish();
    for (auto& p : pr) p.Close();
}

}  // namespace engine

// ============================================================================
// Wi-Fi networks: a separate thread, so that a slow adapter can't block the taskbar
// ============================================================================

namespace wifi {

struct Net {
    std::string ssid;  // raw bytes, a network name isn't necessarily valid UTF-8
    std::wstring name, profile;
    int quality = 0;
    int auth = 1, cipher = 0;
    bool secured = false, connected = false;

    // A network with one shared password (WPA, WPA2, WPA3), or without a password.
    bool NeedsPassword() const { return auth == 4 || auth == 7 || auth == 9; }
    bool Supported() const { return !secured || NeedsPassword() || auth == 10; }
    PCWSTR Security() const {
        switch (auth) {
            case 3: case 4: return L"WPA";
            case 6: return T(L"WPA2 Enterprise", L"WPA2 firmowe");
            case 7: return L"WPA2";
            case 8: case 11: return T(L"WPA3 Enterprise", L"WPA3 firmowe");
            case 9: return L"WPA3";
            case 10: return T(L"encrypted, no password", L"szyfrowanie bez hasła");
        }
        return secured ? L"WEP" : T(L"none", L"brak");
    }
};

enum class Status { loading, ok, noAdapter, radioOff, denied };
enum class Op { none, working, connected, failed };

struct State {
    Status status = Status::loading;
    std::vector<Net> nets;
    std::wstring wired;  // name of the connection used for internet when it isn't Wi-Fi
    std::string opSsid;
    Op op = Op::none;
    std::wstring opText;
};

static std::wstring SsidName(std::string const& s) {
    WCHAR b[64];
    int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.data(), (int)s.size(), b, 64);
    if (!n) n = MultiByteToWideChar(1252, 0, s.data(), (int)s.size(), b, 64);
    return {b, (size_t)n};
}

static std::wstring XmlEscape(std::wstring const& s) {
    std::wstring r;
    r.reserve(s.size() * 6);
    for (WCHAR c : s) {
        if (c == L'&') r += L"&amp;";
        else if (c == L'<') r += L"&lt;";
        else if (c == L'>') r += L"&gt;";
        else if (c == L'"') r += L"&quot;";
        else if (c == L'\'') r += L"&apos;";
        else r += c;
    }
    return r;
}

static void Wipe(std::wstring& s) {
    if (!s.empty()) SecureZeroMemory(s.data(), s.size() * sizeof(WCHAR));
    s.clear();
}

static bool IsRawKey(std::wstring const& p) {
    return p.size() == 64 && p.find_first_not_of(L"0123456789abcdefABCDEF") == p.npos;
}

static bool PasswordOk(Net const& n, std::wstring const& p) {
    if (n.auth == 9) return !p.empty() && p.size() <= 63;
    return (p.size() >= 8 && p.size() <= 63) || IsRawKey(p);
}

// A profile in the Windows format. Windows itself then encrypts the password.
static std::wstring MakeProfile(Net const& n, std::wstring const& profile,
                                std::wstring const& password) {
    std::wstring hex;
    for (unsigned char c : n.ssid) {
        WCHAR b[3];
        swprintf_s(b, L"%02X", c);
        hex += b;
    }
    auto name = XmlEscape(n.name);
    PCWSTR auth = n.auth == 4    ? L"WPAPSK"
                  : n.auth == 7  ? L"WPA2PSK"
                  : n.auth == 9  ? L"WPA3SAE"
                  : n.auth == 10 ? L"OWE"
                                 : L"open";
    PCWSTR enc = !n.secured && n.auth != 10 ? L"none" : n.cipher == 2 ? L"TKIP" : L"AES";
    std::wstring x =
        L"<?xml version=\"1.0\"?><WLANProfile "
        L"xmlns=\"http://www.microsoft.com/networking/WLAN/profile/v1\"><name>" + XmlEscape(profile) +
        L"</name><SSIDConfig><SSID><hex>" + hex + L"</hex><name>" + name +
        L"</name></SSID></SSIDConfig><connectionType>ESS</connectionType>"
        L"<connectionMode>auto</connectionMode><MSM><security><authEncryption><authentication>" +
        auth + L"</authentication><encryption>" + enc +
        L"</encryption><useOneX>false</useOneX></authEncryption>";
    if (n.NeedsPassword()) {
        x.reserve(x.size() + 1024);  // no password copies left behind by buffer growth
        auto key = XmlEscape(password);
        x += L"<sharedKey><keyType>";
        x += IsRawKey(password) && n.auth != 9 ? L"networkKey" : L"passPhrase";
        x += L"</keyType><protected>false</protected><keyMaterial>";
        x += key;
        x += L"</keyMaterial></sharedKey>";
        Wipe(key);
    }
    x += L"</security></MSM></WLANProfile>";
    return x;
}

class Service {
   public:
    // Called from the taskbar thread. These don't wait for the adapter.
    void Activate(bool on) {
        AcquireSRWLockExclusive(&lock_);
        if (on && !active_) {
            state_.status = Status::loading;
            state_.nets.clear();
            if (state_.op != Op::working) state_.op = Op::none;
            lastScan_ = 0;
        }
        active_ = on;
        ReleaseSRWLockExclusive(&lock_);
        if (on && !thread_) {
            event_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
            thread_ = CreateThread(nullptr, 0, Main, this, 0, nullptr);
        }
        if (event_) SetEvent(event_);
    }
    void Connect(Net const& n, std::wstring password) {
        AcquireSRWLockExclusive(&lock_);
        if (state_.op != Op::working) {
            state_.op = Op::working;
            state_.opSsid = n.ssid;
            state_.opText = T(L"Connecting...", L"Łączenie...");
            commands_.push_back({Command::connect, n, password});
        }
        ReleaseSRWLockExclusive(&lock_);
        Wipe(password);
        if (event_) SetEvent(event_);
    }
    void Disconnect() { Push(Command::disconnect); }
    void Radio(bool on) { Push(on ? Command::radioOn : Command::radioOff); }
    State Get() {
        AcquireSRWLockShared(&lock_);
        State s = state_;
        ReleaseSRWLockShared(&lock_);
        return s;
    }
    void Stop() {
        if (!thread_) return;
        quit_ = true;
        SetEvent(event_);
        WaitForSingleObject(thread_, INFINITE);
        CloseHandle(thread_);
        CloseHandle(event_);
        thread_ = event_ = nullptr;
        quit_ = false;
    }

   private:
    struct Command {
        enum Kind { connect, disconnect, radioOn, radioOff } kind;
        Net net;
        std::wstring password;
    };

    void Push(Command::Kind k) {
        AcquireSRWLockExclusive(&lock_);
        commands_.push_back({k, {}, {}});
        ReleaseSRWLockExclusive(&lock_);
        if (event_) SetEvent(event_);
    }
    static DWORD WINAPI Main(void* self) {
        ((Service*)self)->Loop();
        return 0;
    }
    static void WINAPI Notify(PWLAN_NOTIFICATION_DATA d, void* self) {
        auto* s = (Service*)self;
        if (d->NotificationSource != WLAN_NOTIFICATION_SOURCE_ACM) return;
        if (d->NotificationCode == wlan_notification_acm_connection_complete && d->pData &&
            d->dwDataSize >= offsetof(WLAN_CONNECTION_NOTIFICATION_DATA, strProfileXml)) {
            auto* c = (WLAN_CONNECTION_NOTIFICATION_DATA*)d->pData;
            AcquireSRWLockExclusive(&s->lock_);
            if (s->opProfile_ == c->strProfileName) {
                s->reason_ = c->wlanReasonCode;
                s->complete_ = true;
            }
            ReleaseSRWLockExclusive(&s->lock_);
        }
        SetEvent(s->event_);
    }

    void Loop() {
        while (!quit_) {
            AcquireSRWLockShared(&lock_);
            bool busy = active_ || !commands_.empty() || state_.op == Op::working;
            ReleaseSRWLockShared(&lock_);
            if (!busy) Close();
            WaitForSingleObject(event_, busy ? pause_ : INFINITE);
            if (quit_) break;
            pause_ = 2000;
            Step();
        }
        // The mod is being unloaded during an attempt: don't leave a wrong password behind.
        if (wlan_) CheckConnect();
        if (wlan_ && Connecting()) Fail(L"");
        Close();
    }
    // Closing waits for a running notification, so lock_ must not be held.
    void Close() {
        if (wlan_) WlanCloseHandle(wlan_, nullptr);
        wlan_ = nullptr;
    }
    void SetStatus(Status st) {
        AcquireSRWLockExclusive(&lock_);
        state_.status = st;
        state_.wired = wired_;
        if (st != Status::ok) state_.nets.clear();
        ReleaseSRWLockExclusive(&lock_);
    }
    void Finish(Op op, std::wstring const& text) {
        AcquireSRWLockExclusive(&lock_);
        state_.op = op;
        state_.opText = text;
        opProfile_.clear();
        complete_ = false;
        ReleaseSRWLockExclusive(&lock_);
        previous_.clear();
        created_ = false;
    }

    void Step() {
        std::deque<Command> todo;
        AcquireSRWLockExclusive(&lock_);
        todo.swap(commands_);
        bool active = active_;
        ReleaseSRWLockExclusive(&lock_);

        bool ready = OpenAdapter();
        for (auto& c : todo) {
            if (!ready) {
                if (c.kind == Command::connect) Finish(Op::failed, T(L"No Wi-Fi adapter", L"Brak karty Wi-Fi"));
            } else if (c.kind == Command::connect) {
                StartConnect(c.net, c.password);
            } else if (c.kind == Command::disconnect) {
                WlanDisconnect(wlan_, &guid_, nullptr);
                pause_ = 500;
            } else {
                SetRadio(c.kind == Command::radioOn);
                pause_ = 500;
            }
            Wipe(c.password);
        }
        if (active) ReadWired();
        if (!ready) return SetStatus(Status::noAdapter);
        CheckConnect();
        if (active) Read();
    }

    bool OpenAdapter() {
        DWORD version;
        if (!wlan_) {
            if (WlanOpenHandle(2, nullptr, &version, &wlan_) != ERROR_SUCCESS) {
                wlan_ = nullptr;
                return false;
            }
            WlanRegisterNotification(wlan_, WLAN_NOTIFICATION_SOURCE_ACM, TRUE, Notify, this, nullptr,
                                     nullptr);
        }
        WLAN_INTERFACE_INFO_LIST* list = nullptr;
        if (WlanEnumInterfaces(wlan_, nullptr, &list) != ERROR_SUCCESS || !list) {
            Close();  // the Wi-Fi service may have restarted
            return false;
        }
        bool found = list->dwNumberOfItems > 0;
        if (found) {
            DWORD pick = 0;
            for (DWORD i = 0; i < list->dwNumberOfItems; i++)
                if (list->InterfaceInfo[i].isState == wlan_interface_state_connected) pick = i;
            guid_ = list->InterfaceInfo[pick].InterfaceGuid;
        }
        WlanFreeMemory(list);
        return found;
    }

    WLAN_RADIO_STATE* QueryRadio() {
        DWORD size = 0;
        void* r = nullptr;
        if (WlanQueryInterface(wlan_, &guid_, wlan_intf_opcode_radio_state, nullptr, &size, &r,
                               nullptr) != ERROR_SUCCESS)
            return nullptr;
        return (WLAN_RADIO_STATE*)r;
    }
    bool RadioOn() {
        auto* r = QueryRadio();
        if (!r) return true;
        bool on = !r->dwNumberOfPhys;
        for (DWORD i = 0; i < r->dwNumberOfPhys && i < WLAN_MAX_PHY_INDEX; i++)
            on = on || (r->PhyRadioState[i].dot11SoftwareRadioState == dot11_radio_state_on &&
                        r->PhyRadioState[i].dot11HardwareRadioState == dot11_radio_state_on);
        WlanFreeMemory(r);
        return on;
    }
    void SetRadio(bool on) {
        auto* r = QueryRadio();
        if (!r) return;
        for (DWORD i = 0; i < r->dwNumberOfPhys && i < WLAN_MAX_PHY_INDEX; i++) {
            WLAN_PHY_RADIO_STATE p = r->PhyRadioState[i];
            p.dot11SoftwareRadioState = on ? dot11_radio_state_on : dot11_radio_state_off;
            DWORD e = WlanSetInterface(wlan_, &guid_, wlan_intf_opcode_radio_state, sizeof(p), &p, nullptr);
            if (e) Wh_Log(L"Switching Wi-Fi failed: %u", e);
        }
        WlanFreeMemory(r);
        lastScan_ = 0;
    }

    void StartConnect(Net const& n, std::wstring const& password) {
        std::wstring profile = n.profile;
        created_ = false;
        previous_.clear();
        if (profile.empty() || !password.empty()) {
            if (!profile.empty()) {  // the old password is restored after a failed attempt
                LPWSTR old = nullptr;
                DWORD flags = 0;
                if (WlanGetProfile(wlan_, &guid_, profile.c_str(), nullptr, &old, &flags, nullptr) ==
                        ERROR_SUCCESS && old) {
                    previous_ = old;
                    previousFlags_ = flags;
                    WlanFreeMemory(old);
                }
            }
            // An existing profile keeps its name, which may differ from the network name.
            if (profile.empty()) profile = n.name;
            auto xml = MakeProfile(n, profile, password);
            DWORD reason = 0;
            DWORD flags = previous_.empty() ? 0 : previousFlags_;
            // A new profile must not replace one that belongs to another network.
            BOOL overwrite = !n.profile.empty();
            DWORD e = WlanSetProfile(wlan_, &guid_, flags, xml.c_str(), nullptr, overwrite, nullptr, &reason);
            if (e == ERROR_ACCESS_DENIED && previous_.empty())
                e = WlanSetProfile(wlan_, &guid_, WLAN_PROFILE_USER, xml.c_str(), nullptr, overwrite, nullptr,
                                   &reason);
            Wipe(xml);
            if (e != ERROR_SUCCESS) {
                Wh_Log(L"Wi-Fi profile not saved: %u, %08X", e, reason);
                return Finish(Op::failed, T(L"Windows rejected the settings of this network", L"Windows nie przyjął ustawień tej sieci"));
            }
            created_ = n.profile.empty();
        }
        withPassword_ = !password.empty();
        AcquireSRWLockExclusive(&lock_);
        opProfile_ = profile;
        complete_ = false;
        ReleaseSRWLockExclusive(&lock_);
        opStart_ = GetTickCount64();

        DOT11_SSID ssid{};
        ssid.uSSIDLength = (ULONG)std::min<size_t>(n.ssid.size(), DOT11_SSID_MAX_LENGTH);
        memcpy(ssid.ucSSID, n.ssid.data(), ssid.uSSIDLength);
        WLAN_CONNECTION_PARAMETERS p{};
        p.wlanConnectionMode = wlan_connection_mode_profile;
        p.strProfile = profile.c_str();
        p.pDot11Ssid = &ssid;
        p.dot11BssType = dot11_BSS_type_infrastructure;
        DWORD e = WlanConnect(wlan_, &guid_, &p, nullptr);
        if (e != ERROR_SUCCESS) {
            Wh_Log(L"WlanConnect: %u", e);
            Fail(T(L"Couldn't connect", L"Nie udało się połączyć"));
        }
    }
    bool Connecting() {
        AcquireSRWLockShared(&lock_);
        bool connecting = !opProfile_.empty();
        ReleaseSRWLockShared(&lock_);
        return connecting;
    }
    void CheckConnect() {
        AcquireSRWLockShared(&lock_);
        bool working = !opProfile_.empty(), complete = complete_;
        DWORD reason = reason_;
        ReleaseSRWLockShared(&lock_);
        if (!working) return;
        if (complete && reason == WLAN_REASON_CODE_SUCCESS) return Finish(Op::connected, L"");
        if (complete) {
            Wh_Log(L"Wi-Fi connection failed: %08X", reason);
            WCHAR text[256]{};
            if (!withPassword_) WlanReasonCodeToString(reason, ARRAYSIZE(text), text, nullptr);
            return Fail(withPassword_ ? std::wstring(T(L"Couldn't connect. Check the password.", L"Nie udało się połączyć. Sprawdź hasło."))
                        : *text       ? std::wstring(text)
                                      : std::wstring(T(L"Couldn't connect", L"Nie udało się połączyć")));
        }
        if (GetTickCount64() - opStart_ > 30000) Fail(T(L"The network didn't respond within 30 seconds", L"Sieć nie odpowiedziała w 30 sekund"));
    }
    // A failed attempt doesn't leave a profile with a wrong password behind.
    void Fail(std::wstring const& text) {
        AcquireSRWLockShared(&lock_);
        auto profile = opProfile_;
        ReleaseSRWLockShared(&lock_);
        DWORD reason;
        if (created_)
            WlanDeleteProfile(wlan_, &guid_, profile.c_str(), nullptr);
        else if (!previous_.empty())
            WlanSetProfile(wlan_, &guid_, previousFlags_, previous_.c_str(), nullptr, TRUE, nullptr,
                           &reason);
        Finish(Op::failed, text);
    }

    void Read() {
        if (!RadioOn()) return SetStatus(Status::radioOff);
        if (!lastScan_ || GetTickCount64() - lastScan_ > 15000) {
            WlanScan(wlan_, &guid_, nullptr, nullptr, nullptr);
            lastScan_ = GetTickCount64();
        }
        WLAN_AVAILABLE_NETWORK_LIST* list = nullptr;
        DWORD e = WlanGetAvailableNetworkList(wlan_, &guid_, 0, nullptr, &list);
        if (e == ERROR_ACCESS_DENIED) return SetStatus(Status::denied);
        if (e != ERROR_SUCCESS || !list) {
            Wh_Log(L"Wi-Fi network list: error %u", e);
            return;  // keep the previous list
        }
        std::map<std::string, Net> found;
        for (DWORD i = 0; i < list->dwNumberOfItems; i++) {
            auto& a = list->Network[i];
            if (!a.dot11Ssid.uSSIDLength || a.dot11BssType != dot11_BSS_type_infrastructure) continue;
            std::string ssid((char*)a.dot11Ssid.ucSSID,
                             std::min<ULONG>(a.dot11Ssid.uSSIDLength, DOT11_SSID_MAX_LENGTH));
            Net& n = found[ssid];
            bool connected = a.dwFlags & WLAN_AVAILABLE_NETWORK_CONNECTED;
            // Windows reports a saved network twice: with and without its profile.
            if (n.ssid.empty() || connected || (n.profile.empty() && *a.strProfileName)) {
                n.auth = (int)a.dot11DefaultAuthAlgorithm;
                n.cipher = (int)a.dot11DefaultCipherAlgorithm;
                n.secured = a.bSecurityEnabled;
                if (*a.strProfileName) n.profile = a.strProfileName;
            }
            n.ssid = ssid;
            n.name = SsidName(ssid);
            n.connected = n.connected || connected;
            n.quality = std::max(n.quality, (int)a.wlanSignalQuality);
        }
        WlanFreeMemory(list);
        std::vector<Net> nets;
        for (auto& [k, n] : found) nets.push_back(std::move(n));
        // Four signal levels instead of percentages, so that rows don't jump around.
        std::stable_sort(nets.begin(), nets.end(), [](Net const& a, Net const& b) {
            if (a.connected != b.connected) return a.connected;
            return std::min(a.quality / 25, 3) > std::min(b.quality / 25, 3);
        });
        AcquireSRWLockExclusive(&lock_);
        state_.status = Status::ok;
        state_.nets = std::move(nets);
        state_.wired = wired_;
        ReleaseSRWLockExclusive(&lock_);
    }
    void ReadWired() {
        wired_.clear();
        SOCKADDR_INET dest{}, source{};
        dest.si_family = AF_INET;
        InetPtonW(AF_INET, L"1.1.1.1", &dest.Ipv4.sin_addr);
        MIB_IPFORWARD_ROW2 route{};
        if (GetBestRoute2(nullptr, 0, nullptr, &dest, 0, &route, &source) != NO_ERROR) return;
        MIB_IF_ROW2 row{};
        row.InterfaceLuid = route.InterfaceLuid;
        if (GetIfEntry2(&row) == NO_ERROR && row.Type != IF_TYPE_IEEE80211) wired_ = row.Alias;
    }

    SRWLOCK lock_ = SRWLOCK_INIT;
    State state_;
    std::deque<Command> commands_;
    bool active_ = false;
    std::wstring opProfile_;
    bool complete_ = false;
    DWORD reason_ = 0;

    HANDLE thread_ = nullptr, event_ = nullptr;
    std::atomic<bool> quit_{false};
    std::atomic<ULONGLONG> lastScan_{0};

    // Network thread only.
    HANDLE wlan_ = nullptr;
    GUID guid_{};
    DWORD pause_ = 2000;
    std::wstring wired_, previous_;
    DWORD previousFlags_ = 0;
    bool created_ = false, withPassword_ = false;
    ULONGLONG opStart_ = 0;
};

}  // namespace wifi

// ============================================================================
// Measuring process
// ============================================================================

namespace tool {

static HANDLE g_stop, g_thread, g_mapping;
static SharedBlock* g_block;
static Config g_cfg;

static void Publish(Snapshot const& s) {
    InterlockedIncrement(&g_block->seq);
    g_block->snap = s;
    MemoryBarrier();
    InterlockedIncrement(&g_block->seq);
}

static DWORD WINAPI MeasureThread(void*) {
    engine::Run(g_stop, g_cfg, Publish);
    return 0;
}

static void StartMeasure() {
    g_cfg = LoadConfig();
    ResetEvent(g_stop);
    g_thread = CreateThread(nullptr, 0, MeasureThread, nullptr, 0, nullptr);
}

static void StopMeasure() {
    SetEvent(g_stop);
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}

}  // namespace tool

BOOL WhTool_ModInit() {
    using namespace tool;
    g_mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
                                   sizeof(SharedBlock), PD_MAPPING);
    if (!g_mapping) return FALSE;
    g_block = (SharedBlock*)MapViewOfFile(g_mapping, FILE_MAP_ALL_ACCESS, 0, 0, 0);
    if (!g_block) return FALSE;
    g_block->seq = 0;
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stop) return FALSE;
    StartMeasure();
    Wh_Log(L"The measuring process is running, log: %s", LogPath().c_str());
    return g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    tool::StopMeasure();
    tool::StartMeasure();
}

void WhTool_ModUninit() {
    tool::StopMeasure();
}

// ============================================================================
// Explorer: the button and the window
// ============================================================================

#undef GetCurrentTime
#include <unknwn.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

#include <robuffer.h>

namespace ui {

using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Media;
using winrt::Windows::Foundation::IInspectable;

static std::atomic<bool> g_unloading{false};
static HANDLE g_stopEvent, g_worker;
static Config g_cfg;  // changed only on the taskbar thread

// --- Access to the taskbar XAML tree (method from Taskbar Fluent Media Player, MIT) ---

using GetTaskbarHost_t = void*(WINAPI*)(void*, void*);
using FrameHeight_t = int(WINAPI*)(void*);
using Decref_t = void(WINAPI*)(void*);
static void* g_siteVftable;
static GetTaskbarHost_t g_getTaskbarHost;
static FrameHeight_t g_frameHeight;
static Decref_t g_decref;

static bool ResolveSymbols() {
    HMODULE h = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!h) return false;
    // taskbar.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &g_siteVftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &g_getTaskbarHost},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, &g_frameHeight},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, &g_decref},
    };
    return WindhawkUtils::HookSymbols(h, hooks, ARRAYSIZE(hooks));
}

static bool Readable(void* p) {
    MEMORY_BASIC_INFORMATION m{};
    return VirtualQuery(p, &m, sizeof(m)) && m.State == MEM_COMMIT &&
           !(m.Protect & (PAGE_GUARD | PAGE_NOACCESS));
}

static FrameworkElement TaskbarContent(HWND taskbar) {
    HWND band = (HWND)GetPropW(taskbar, L"TaskbandHWND");
    void** p = band ? (void**)GetWindowLongPtrW(band, 0) : nullptr;
    if (!p) return nullptr;
    for (int i = 0;; i++, p++) {
        if (i > 20 || !Readable(p)) return nullptr;
        if (*p == g_siteVftable) break;
    }
    // Offset of the XAML element in TaskbarHost, 0 when the code isn't recognized.
    size_t offset = 0;
#if defined(_M_X64)
    // 48:83EC 28 | sub rsp,28
    // 48:83C1 48 | add rcx,48
    const BYTE* b = (const BYTE*)g_frameHeight;
    if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 && b[5] == 0x83 &&
        b[6] == 0xC1 && b[7] <= 0x7F)
        offset = b[7];
#elif defined(_M_ARM64)
    // 7f2303d5 pacibsp
    // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
    // fd030091 mov     fp, sp
    // 080c41f8 ldr     x8, [x0, #0x10]!
    const DWORD* c = (const DWORD*)g_frameHeight;
    if (c[0] == 0xD503237F && (c[1] & 0xFFC07FFF) == 0xA9807BFD && c[2] == 0x910003FD &&
        (c[3] & 0xFFF00FE0) == 0xF8400C00)
        offset = (c[3] >> 12) & 0xFF;
#endif
    if (!offset) {
        Wh_Log(L"Unknown TaskbarHost::FrameHeight version");
        return nullptr;
    }
    void* host[2]{};
    g_getTaskbarHost(p, host);
    if (!host[0]) return nullptr;
    FrameworkElement result{nullptr};
    if (auto* unk = *(::IUnknown**)((BYTE*)host[0] + offset)) {
        FrameworkElement e{nullptr};
        unk->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(e));
        if (e && e.XamlRoot()) result = e.XamlRoot().Content().try_as<FrameworkElement>();
    }
    if (host[1]) g_decref(host[1]);
    return result;
}

static HWND FindTaskbar() {
    HWND found = nullptr;
    EnumWindows(
        [](HWND h, LPARAM lp) CALLBACK -> BOOL {
            DWORD pid = 0;
            WCHAR cls[32]{};
            GetWindowThreadProcessId(h, &pid);
            if (pid == GetCurrentProcessId() && GetClassNameW(h, cls, ARRAYSIZE(cls)) &&
                !_wcsicmp(cls, L"Shell_TrayWnd")) {
                *(HWND*)lp = h;
                return FALSE;
            }
            return TRUE;
        },
        (LPARAM)&found);
    return found;
}

// Runs `proc` on the taskbar thread and waits for it.
static std::atomic<void (*)()> g_pendingProc{nullptr};

static bool RunOnTaskbarThread(HWND hWnd, void (*proc)()) {
    static const UINT msg = RegisterWindowMessageW(L"Windhawk_RunOnTaskbar_" WH_MOD_ID);
    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;
    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM w, LPARAM l) CALLBACK -> LRESULT {
            if (code == HC_ACTION && ((CWPSTRUCT*)l)->message == msg)
                if (auto f = g_pendingProc.exchange(nullptr)) f();
            return CallNextHookEx(nullptr, code, w, l);
        },
        nullptr, tid);
    if (!hook) return false;
    g_pendingProc = proc;
    SendMessageW(hWnd, msg, 0, 0);
    bool ran = g_pendingProc.exchange(nullptr) == nullptr;
    UnhookWindowsHookEx(hook);
    return ran;
}

static FrameworkElement FindByClass(DependencyObject const& parent, PCWSTR cls, int depth) {
    int n = VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < n; i++) {
        auto c = VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        if (!c) continue;
        if (winrt::get_class_name(c) == cls) return c;
        if (depth > 1)
            if (auto f = FindByClass(c, cls, depth - 1)) return f;
    }
    return nullptr;
}

static FrameworkElement FindByName(DependencyObject const& parent, PCWSTR name, int depth) {
    int n = VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < n; i++) {
        auto c = VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        if (!c) continue;
        if (c.Name() == name) return c;
        if (depth > 1)
            if (auto f = FindByName(c, name, depth - 1)) return f;
    }
    return nullptr;
}

// --- Reading the state ---

static HANDLE g_mapping;
static const SharedBlock* g_block;

static bool ReadSnapshot(Snapshot& out) {
    if (!g_block) {
        g_mapping = OpenFileMappingW(FILE_MAP_READ, FALSE, PD_MAPPING);
        if (!g_mapping) return false;
        g_block = (const SharedBlock*)MapViewOfFile(g_mapping, FILE_MAP_READ, 0, 0, 0);
    }
    bool ok = false;
    for (int i = 0; g_block && i < 50 && !ok; i++) {
        LONG a = g_block->seq;
        MemoryBarrier();
        out = g_block->snap;
        MemoryBarrier();
        ok = !(a & 1) && a == g_block->seq;
    }
    if (ok && out.tick && GetTickCount64() - out.tick < 6000 && out.state >= 0 &&
        out.state < stCount)
        return true;
    // The measuring process exited or restarted: attach again.
    if (g_block) UnmapViewOfFile(g_block);
    if (g_mapping) CloseHandle(g_mapping);
    g_block = nullptr;
    g_mapping = nullptr;
    return false;
}

// --- XAML ---

#define PD_NS                                                              \
    L"xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' " \
    L"xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml' "
#define PD_ICONS L"FontFamily='Segoe Fluent Icons,Segoe MDL2 Assets' "

static PCWSTR kButtonXaml =
    L"<Button " PD_NS
    L"x:Name='PingDiagButton' Background='Transparent' BorderThickness='0' "
    L"CornerRadius='4' Padding='0' Height='40' "
    L"VerticalAlignment='Center' HorizontalAlignment='Left'>"
    L"<ContentControl x:Name='PingDiagButtonState' IsTabStop='False'>"
    L"<StackPanel Orientation='Horizontal' Spacing='7'>"
    L"<FontIcon x:Name='PingDiagIcon' " PD_ICONS L"FontSize='16' Glyph='&#xE774;'/>"
    L"<TextBlock x:Name='PingDiagText' FontSize='14' FontWeight='Bold' "
    L"VerticalAlignment='Center' Text='...'/>"
    L"</StackPanel></ContentControl></Button>";

static PCWSTR kPresenterStyleXaml =
    L"<Style " PD_NS
    L"TargetType='FlyoutPresenter'>"
    L"<Setter Property='Padding' Value='0'/>"
    L"<Setter Property='BorderThickness' Value='0'/>"
    L"<Setter Property='Background' Value='Transparent'/>"
    L"<Setter Property='CornerRadius' Value='8'/>"
    L"<Setter Property='MinWidth' Value='0'/>"
    L"<Setter Property='MaxWidth' Value='400'/>"
    L"<Setter Property='MaxHeight' Value='800'/>"
    L"<Setter Property='IsDefaultShadowEnabled' Value='True'/>"
    L"</Style>";

#define PD_MUTED L"Foreground='{ThemeResource SystemControlForegroundBaseMediumBrush}' "
#define PD_LINE L"Background='{ThemeResource SystemControlForegroundBaseLowBrush}' "
// The transparent background and padding enlarge the hover area.
#define PD_STEP(col, name, glyph)                                                        \
    L"<Border Grid.Column='" col L"' x:Name='PingDiagHop" name L"' "                     \
    L"Background='Transparent' Padding='8' Margin='-8'>"                                 \
    L"<FontIcon x:Name='PingDiagStep" name L"' " PD_ICONS PD_MUTED                       \
    L"FontSize='20' Glyph='&#x" glyph L";'/></Border>"
#define PD_SEG(col, name)                                                                \
    L"<Border Grid.Column='" col L"' " PD_LINE                                            \
    L"Height='2' Margin='10,0,10,0' VerticalAlignment='Center'/>"                        \
    L"<Border Grid.Column='" col L"' x:Name='PingDiagAlert" name                          \
    L"' Height='4' CornerRadius='2' Margin='10,0,10,0' VerticalAlignment='Center' "      \
    L"Visibility='Collapsed'/>"
#define PD_TOOL(name, glyph, tip)                                                          \
    L"<Button x:Name='" name L"' Width='32' Height='32' Padding='0' "                       \
    L"Background='Transparent' BorderThickness='0' CornerRadius='4' "                      \
    L"ToolTipService.ToolTip='" tip L"' AutomationProperties.Name='" tip L"'>"              \
    L"<FontIcon x:Name='" name L"Icon' " PD_ICONS L"FontSize='16' Glyph='&#x" glyph L";'/>" \
    L"</Button>"

#define PD_ASK(name, question)                                                        \
    L"<Grid ColumnSpacing='12' Margin='0,3,0,3'><Grid.ColumnDefinitions>"                 \
    L"<ColumnDefinition Width='Auto'/><ColumnDefinition/></Grid.ColumnDefinitions>"       \
    L"<TextBlock FontSize='14' Text='" question L"'/>"                                    \
    L"<ContentControl x:Name='" name L"State' Grid.Column='1' IsTabStop='False' "         \
    L"HorizontalAlignment='Right'><TextBlock x:Name='" name L"' FontSize='14' "           \
    L"FontWeight='SemiBold' TextAlignment='Right' TextWrapping='Wrap'/></ContentControl></Grid>"

static PCWSTR kPanelXaml =
    L"<Border " PD_NS
    L"x:Name='PingDiagPanel' Width='330' CornerRadius='8' BorderThickness='1' "
    L"Background='{ThemeResource SystemControlAcrylicWindowBrush}' "
    L"BorderBrush='{ThemeResource SystemControlForegroundBaseLowBrush}' "
    L"Padding='20,18,12,10'><StackPanel>"

    L"<Grid ColumnSpacing='14' Margin='0,0,8,0'><Grid.ColumnDefinitions>"
    L"<ColumnDefinition Width='36'/><ColumnDefinition/></Grid.ColumnDefinitions>"
    L"<ContentControl x:Name='PingDiagCause' IsTabStop='False' VerticalAlignment='Center' "
    L"HorizontalAlignment='Center'>"
    L"<Grid><FontIcon x:Name='PingDiagCauseIcon' " PD_ICONS L"FontSize='30'/>"
    L"<Image x:Name='PingDiagCauseImage' Width='36' Height='36' Visibility='Collapsed'/></Grid>"
    L"</ContentControl>"
    L"<StackPanel Grid.Column='1' VerticalAlignment='Center'>"
    L"<TextBlock x:Name='PingDiagTitle' FontSize='17' FontWeight='SemiBold' TextWrapping='Wrap'/>"
    L"<TextBlock x:Name='PingDiagSubtitle' FontSize='13' " PD_MUTED L"TextWrapping='Wrap'/>"
    L"</StackPanel></Grid>"

    L"<StackPanel x:Name='PingDiagNow'>"
    L"<Grid Margin='4,24,12,20'><Grid.ColumnDefinitions>"
    L"<ColumnDefinition Width='Auto'/><ColumnDefinition/><ColumnDefinition Width='Auto'/>"
    L"<ColumnDefinition/><ColumnDefinition Width='Auto'/><ColumnDefinition/>"
    L"<ColumnDefinition Width='Auto'/></Grid.ColumnDefinitions>"
    PD_STEP(L"0", L"Laptop", L"E7F8") PD_SEG(L"1", L"1") PD_STEP(L"2", L"Router", L"E701")
    PD_SEG(L"3", L"2") PD_STEP(L"4", L"Isp", L"EC05") PD_SEG(L"5", L"3")
    PD_STEP(L"6", L"Internet", L"E774")
    L"</Grid>"
    L"<Border " PD_LINE L"Height='1' Margin='0,0,8,10'/>"
    L"<StackPanel x:Name='PingDiagAdvice' Margin='0,0,8,10'>"
    PD_ASK(L"PingDiagRestart", L"Restart the router?")
    PD_ASK(L"PingDiagClose", L"Close an app?")
    L"<TextBlock x:Name='PingDiagAdviceNote' FontSize='13' Margin='0,4,0,0' " PD_MUTED
    L"TextWrapping='Wrap'/></StackPanel>"
    L"<Border " PD_LINE L"Height='1' Margin='0,0,8,10'/>"
    L"<StackPanel x:Name='PingDiagUsage' Visibility='Collapsed' Margin='0,0,8,8'>"
    L"<TextBlock FontSize='12' " PD_MUTED L"Margin='0,0,0,4' Text='Internet usage'/>"
    L"<StackPanel x:Name='PingDiagUsageList'/>"
    L"<TextBlock x:Name='PingDiagUsageEmpty' FontSize='14' Margin='0,4,0,6' TextWrapping='Wrap' "
    L"Text='No traffic in the last 2 minutes'/></StackPanel>"
    L"<Grid x:Name='PingDiagTotals' Margin='0,0,8,10'><Grid.ColumnDefinitions><ColumnDefinition/>"
    L"<ColumnDefinition Width='Auto'/></Grid.ColumnDefinitions>"
    L"<TextBlock FontSize='14' LineHeight='26' Text='Download&#10;Upload&#10;Packet loss'/>"
    L"<TextBlock x:Name='PingDiagValues' Grid.Column='1' FontSize='14' LineHeight='26' "
    L"TextAlignment='Right' " PD_MUTED L"/></Grid>"
    L"</StackPanel>"

    L"<StackPanel x:Name='PingDiagHistory' Visibility='Collapsed' Margin='0,16,0,10'>"
    L"<ScrollViewer MaxHeight='300' VerticalScrollBarVisibility='Auto' Padding='0,0,8,0'>"
    L"<StackPanel x:Name='PingDiagHistoryList' Spacing='12'/></ScrollViewer>"
    L"<Button x:Name='PingDiagOpenLog' HorizontalAlignment='Stretch' Margin='0,14,8,0' "
    L"CornerRadius='4' Content='Open the log file'/></StackPanel>"

    L"<StackPanel x:Name='PingDiagPorts' Visibility='Collapsed' Margin='0,16,0,10'>"
    L"<TextBox x:Name='PingDiagPortBox' PlaceholderText='Enter a port number' MaxLength='5' "
    L"InputScope='Number' Margin='0,0,8,10'/>"
    L"<ScrollViewer x:Name='PingDiagPortScroll' MaxHeight='260' VerticalScrollBarVisibility='Auto' "
    L"Padding='0,0,8,0'><StackPanel x:Name='PingDiagPortList'/></ScrollViewer>"
    L"<StackPanel x:Name='PingDiagPortDetail' Visibility='Collapsed' Margin='0,0,8,0'>"
    L"<Grid><Grid.ColumnDefinitions><ColumnDefinition Width='Auto'/><ColumnDefinition/>"
    L"</Grid.ColumnDefinitions>"
    L"<TextBlock FontSize='14' LineHeight='26' Text='Process&#10;PID'/>"
    L"<TextBlock x:Name='PingDiagPortValues' Grid.Column='1' FontSize='14' LineHeight='26' "
    L"TextAlignment='Right' TextTrimming='CharacterEllipsis' " PD_MUTED L"/></Grid>"
    L"<Button x:Name='PingDiagKill' HorizontalAlignment='Stretch' Margin='0,10,0,0' "
    L"CornerRadius='4' Content='End process'/></StackPanel></StackPanel>"

    L"<StackPanel x:Name='PingDiagWifi' Visibility='Collapsed' Margin='0,16,0,10'>"
    L"<TextBlock x:Name='PingDiagWifiEmpty' FontSize='14' Margin='0,4,8,6' TextWrapping='Wrap'/>"
    L"<ScrollViewer MaxHeight='300' VerticalScrollBarVisibility='Auto' Padding='0,0,8,0'>"
    L"<StackPanel x:Name='PingDiagWifiList'/></ScrollViewer>"
    L"<Grid ColumnSpacing='8' Margin='0,12,8,0'><Grid.ColumnDefinitions><ColumnDefinition/>"
    L"<ColumnDefinition/></Grid.ColumnDefinitions>"
    L"<Button x:Name='PingDiagWifiRadio' HorizontalAlignment='Stretch' CornerRadius='4'/>"
    L"<Button x:Name='PingDiagWifiSettings' Grid.Column='1' HorizontalAlignment='Stretch' "
    L"CornerRadius='4' Content='Settings'/></Grid></StackPanel>"

    L"<Border " PD_LINE L"Height='1' Margin='0,0,8,8'/>"
    L"<Grid><Grid.ColumnDefinitions><ColumnDefinition/><ColumnDefinition Width='Auto'/>"
    L"</Grid.ColumnDefinitions>"
    L"<ContentControl x:Name='PingDiagPingState' IsTabStop='False' VerticalAlignment='Center'>"
    L"<TextBlock x:Name='PingDiagPing' FontSize='18' FontWeight='Bold'/></ContentControl>"
    L"<StackPanel Grid.Column='1' Orientation='Horizontal'>"
    PD_TOOL(L"PingDiagWifiButton", L"E701", L"Wi-Fi networks")
    PD_TOOL(L"PingDiagHistoryButton", L"E81C", L"Problem history")
    PD_TOOL(L"PingDiagPortsButton", L"E839", L"Ports in use")
    PD_TOOL(L"PingDiagCopyButton", L"E8C8", L"Copy report")
    L"</StackPanel></Grid></StackPanel></Border>";

static PCWSTR kRowXaml =
    L"<Grid " PD_NS
    L"ColumnSpacing='12'><Grid.ColumnDefinitions><ColumnDefinition/>"
    L"<ColumnDefinition Width='Auto'/></Grid.ColumnDefinitions>"
    L"<StackPanel><TextBlock x:Name='Cause' FontSize='14'/>"
    L"<TextBlock x:Name='When' FontSize='12' " PD_MUTED L"/></StackPanel>"
    L"<TextBlock x:Name='Ping' Grid.Column='1' FontSize='14' FontWeight='Bold' "
    L"VerticalAlignment='Center'/></Grid>";

// App row: used in the usage list and the port list.
#define PD_APPROW                                                                          \
    L"<Grid.ColumnDefinitions><ColumnDefinition Width='20'/><ColumnDefinition/>"           \
    L"<ColumnDefinition Width='Auto'/></Grid.ColumnDefinitions>"                           \
    L"<FontIcon x:Name='PingDiagAppGlyph' " PD_ICONS PD_MUTED L"FontSize='16' "           \
    L"Glyph='&#xECAA;'/><Image x:Name='PingDiagAppIcon' Width='20' Height='20'/>"       \
    L"<TextBlock x:Name='PingDiagAppName' Grid.Column='1' FontSize='14' "                \
    L"VerticalAlignment='Center' TextTrimming='CharacterEllipsis'/>"                      \
    L"<TextBlock x:Name='PingDiagAppValue' Grid.Column='2' FontSize='13' " PD_MUTED      \
    L"VerticalAlignment='Center'/></Grid>"
static PCWSTR kAppRowXaml =
    L"<Grid " PD_NS L"Height='32' ColumnSpacing='12' Background='Transparent'>" PD_APPROW;
static PCWSTR kPortRowXaml =
    L"<Button " PD_NS
    L"Height='34' Padding='0' Background='Transparent' BorderThickness='0' CornerRadius='4' "
    L"HorizontalAlignment='Stretch' HorizontalContentAlignment='Stretch'>"
    L"<Grid ColumnSpacing='12'>" PD_APPROW L"</Button>";

// Expands below the selected network.
static PCWSTR kWifiDetailXaml =
    L"<StackPanel " PD_NS L"x:Name='PingDiagWifiDetail' Margin='32,2,0,10' Spacing='8'>"
    L"<TextBlock x:Name='PingDiagWifiInfo' FontSize='13' " PD_MUTED L"TextWrapping='Wrap'/>"
    L"<PasswordBox x:Name='PingDiagWifiPassword' PlaceholderText='Network password' MaxLength='64'/>"
    L"<Button x:Name='PingDiagWifiConnect' HorizontalAlignment='Stretch' CornerRadius='4'/>"
    L"</StackPanel>";

// Polish versions of the texts above.
static const struct {
    PCWSTR english, polish;
} kXamlPolish[] = {
    {L"'Download&#10;Upload&#10;Packet loss'", L"'Pobieranie&#10;Wysyłanie&#10;Utracone pakiety'"},
    {L"'No traffic in the last 2 minutes'", L"'Brak ruchu w ostatnich 2 minutach'"},
    {L"'Open the log file'", L"'Otwórz plik dziennika'"},
    {L"'Restart the router?'", L"'Zrestartować router?'"},
    {L"'Problem history'", L"'Historia problemów'"},
    {L"'Enter a port number'", L"'Wpisz numer portu'"},
    {L"'Close an app?'", L"'Zamknąć program?'"},
    {L"'Internet usage'", L"'Użycie internetu'"},
    {L"'Process&#10;PID'", L"'Proces&#10;PID'"},
    {L"'End process'", L"'Zakończ proces'"},
    {L"'Copy report'", L"'Kopiuj raport'"},
    {L"'Ports in use'", L"'Zajęte porty'"},
    {L"'Wi-Fi networks'", L"'Sieci Wi-Fi'"},
    {L"'Network password'", L"'Hasło sieci'"},
    {L"'Settings'", L"'Ustawienia'"},
};

template <typename T>
static T LoadXaml(PCWSTR source) {
    std::wstring xaml = source;
    for (auto& t : kXamlPolish) {
        size_t len = wcslen(t.english);
        for (size_t pos = 0; g_polish && (pos = xaml.find(t.english, pos)) != xaml.npos;) {
            xaml.replace(pos, len, t.polish);
            pos += wcslen(t.polish);
        }
    }
    return Markup::XamlReader::Load(xaml).as<T>();
}

enum class Level { neutral, ok, warn, bad };

static SolidColorBrush LevelBrush(Level l, bool light) {
    winrt::Windows::UI::Color c{255, 160, 160, 160};
    if (l == Level::neutral && light) c = {255, 95, 95, 95};
    if (l == Level::ok) c = light ? decltype(c){255, 26, 122, 60} : decltype(c){255, 127, 214, 148};
    if (l == Level::warn) c = light ? decltype(c){255, 154, 91, 0} : decltype(c){255, 255, 194, 75};
    if (l == Level::bad) c = light ? decltype(c){255, 179, 38, 30} : decltype(c){255, 255, 138, 128};
    return SolidColorBrush(c);
}

static Level PingLevel(int ping) {
    if (ping < 0) return Level::bad;
    return ping <= g_cfg.greenMax ? Level::ok : ping <= g_cfg.yellowMax ? Level::warn : Level::bad;
}

enum class Page { now, history, ports, wifi };

struct AppRow {
    Grid root{nullptr};
    std::wstring path;
};

// All objects live and die on the taskbar thread.
struct View {
    Grid rootGrid{nullptr};
    FrameworkElement repeater{nullptr}, tray{nullptr};
    Button button{nullptr};
    ContentControl buttonState{nullptr};
    TextBlock buttonText{nullptr};
    Flyout flyout{nullptr};
    FrameworkElement panel{nullptr};
    DispatcherTimer timer{nullptr};
    Page page = Page::now;
    AppRow apps[kMaxApps];
    std::map<std::wstring, ImageSource> icons;
    std::vector<Button::Click_revoker> portClicks;
    DWORD killPid = 0;
    FILETIME killCreated{};
    bool killArmed = false;
    bool haveSnap = false;
    wifi::State net;
    std::string wifiSelected;            // the network whose details are open
    std::string wifiPicked;              // the network clicked since the last refresh
    std::vector<std::string> wifiOrder;  // row order on screen
    std::vector<Button> wifiRows;
    std::vector<Button::Click_revoker> wifiClicks;
    FrameworkElement wifiDetail{nullptr};
    DispatcherTimer wifiTimer{nullptr};
    ULONGLONG wifiHold = 0;  // the password hint stays until then
    bool wifiOn = false;
    Button::Click_revoker wifiClick, wifiConnect, wifiRadio, wifiSettings;
    DispatcherTimer::Tick_revoker wifiTick;
    UIElement::KeyDown_revoker wifiKey;
    Snapshot snap{};
    Advisor advisor;
    Advice advice;
    TextBlock hopTips[4]{nullptr, nullptr, nullptr, nullptr};
    int brushKey = -1;  // level and theme of the last color set

    FrameworkElement anchor{nullptr};  // the element after which space was made
    Thickness anchorMargin{};
    bool anchorHadMargin = false;
    TranslateTransform shift;
    double gap = 0;

    Button::Click_revoker click, portsClick, killClick, historyClick, copyClick, logClick;
    Grid::LayoutUpdated_revoker layout;
    DispatcherTimer::Tick_revoker tick;
    Flyout::Closed_revoker closed;
    TextBox::TextChanged_revoker portText;
    ULONGLONG closedAt = 0;

    template <typename T>
    T Get(PCWSTR name) {
        return panel.FindName(name).as<T>();
    }
};

static View* g_view;

static void ReleaseGap(View& v) {
    if (v.anchor) {
        try {
            if (v.anchorHadMargin)
                v.anchor.Margin(v.anchorMargin);
            else
                v.anchor.ClearValue(FrameworkElement::MarginProperty());
        } catch (...) {
        }
    }
    v.anchor = nullptr;
    v.gap = 0;
}

static FrameworkElement FindStartAnchor(View& v) {
    FrameworkElement start{nullptr}, search{nullptr};
    int n = VisualTreeHelper::GetChildrenCount(v.repeater);
    for (int i = 0; i < n; i++) {
        auto c = VisualTreeHelper::GetChild(v.repeater, i).try_as<FrameworkElement>();
        if (!c || c.ActualWidth() < 1) continue;
        std::wstring id{Automation::AutomationProperties::GetAutomationId(c)};
        std::wstring name{c.Name()};
        if (id == L"StartButton" || name == L"StartButton")
            start = c;
        else if (id.find(L"Search") != id.npos || name.find(L"Search") != name.npos)
            search = c;
    }
    return search ? search : start;
}

// Picks the element that the button follows and makes space after it. Once a second.
static void UpdateAnchor(View& v) {
    if (!g_cfg.atStart) return;
    auto anchor = FindStartAnchor(v);
    if (!anchor) return;
    if (anchor != v.anchor) {
        ReleaseGap(v);
        v.anchor = anchor;
        v.anchorMargin = anchor.Margin();
        v.anchorHadMargin = anchor.ReadLocalValue(FrameworkElement::MarginProperty()) !=
                            DependencyProperty::UnsetValue();
        Wh_Log(L"Button placed after: %s / %s", anchor.Name().c_str(),
              Automation::AutomationProperties::GetAutomationId(anchor).c_str());
    }
    double gap = v.button.Width() + 4;
    if (std::abs(gap - v.gap) > 0.5) {
        Thickness m = v.anchorMargin;
        m.Right += gap;
        anchor.Margin(m);
        v.gap = gap;
    }
}

// Moves the button into place. The transform doesn't trigger a taskbar layout pass.
static void Place(View& v) {
    double x;
    if (g_cfg.atStart) {
        if (!v.anchor) return;
        x = v.anchor.TransformToVisual(v.rootGrid).TransformPoint({0, 0}).X +
            v.anchor.ActualWidth() + 2;
    } else {
        if (!v.tray) return;
        x = v.tray.TransformToVisual(v.rootGrid).TransformPoint({0, 0}).X - v.button.Width() - 4;
    }
    if (std::abs(v.shift.X() - x) > 0.5) v.shift.X(x);
}

static std::wstring Speed(int kbs) {
    WCHAR b[32];
    if (kbs < 1000) {
        swprintf_s(b, L"%d KB/s", kbs);
    } else {
        int tenths = (int)(kbs * 10LL / 1024);
        swprintf_s(b, T(L"%d.%d MB/s", L"%d,%d MB/s"), tenths / 10, tenths % 10);
    }
    return b;
}

static std::wstring PingText(View& v) {
    if (!v.haveSnap || v.snap.state == stMeasuring) return L"...";
    return v.snap.ping < 0 ? T(L"none", L"brak") : std::to_wstring(v.snap.ping) + L" ms";
}

static Level StateLevel(int state) {
    switch (state) {
        case stMeasuring: return Level::neutral;
        case stOk: return Level::ok;
        case stNoRouter:
        case stNoInternet: return Level::bad;
    }
    return Level::warn;
}

// App icon from the exe file. Empty when there is no icon or the file can't be read.
static ImageSource AppIcon(View& v, std::wstring const& path) {
    auto it = v.icons.find(path);
    if (it != v.icons.end()) return it->second;
    ImageSource result{nullptr};
    constexpr int size = 64;
    HICON icon = nullptr;
    UINT id = 0;
    if (!path.empty() && path.size() < MAX_PATH &&
        PrivateExtractIconsW(path.c_str(), 0, size, size, &icon, &id, 1, 0) == 1 && icon) {
        BITMAPINFO bi{};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), size, -size, 1, 32, BI_RGB};
        void* bits = nullptr;
        HDC dc = CreateCompatibleDC(nullptr);
        HBITMAP bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (bmp) {
            HGDIOBJ old = SelectObject(dc, bmp);
            memset(bits, 0, size * size * 4);
            DrawIconEx(dc, 0, 0, icon, size, size, 0, nullptr, DI_NORMAL);
            GdiFlush();
            Imaging::WriteableBitmap wb(size, size);
            BYTE* dest = nullptr;
            wb.PixelBuffer().as<::Windows::Storage::Streams::IBufferByteAccess>()->Buffer(&dest);
            if (dest) {
                memcpy(dest, bits, size * size * 4);
                wb.Invalidate();
                result = wb;
            }
            SelectObject(dc, old);
            DeleteObject(bmp);
        }
        DeleteDC(dc);
    }
    if (icon) DestroyIcon(icon);
    v.icons.insert_or_assign(path, result);
    return result;
}

static void SetAppRow(View& v, FrameworkElement const& row, std::wstring const& path,
                      std::wstring const& name, std::wstring const& value) {
    auto icon = AppIcon(v, path);
    row.FindName(L"PingDiagAppIcon").as<Image>().Source(icon);
    row.FindName(L"PingDiagAppGlyph")
        .as<FontIcon>()
        .Visibility(icon ? Visibility::Collapsed : Visibility::Visible);
    row.FindName(L"PingDiagAppName").as<TextBlock>().Text(name);
    row.FindName(L"PingDiagAppValue").as<TextBlock>().Text(value);
}

static void SetHeader(View& v, std::wstring const& title, std::wstring const& subtitle,
                      PCWSTR glyph, Level level, std::wstring const& iconPath = {}) {
    bool light = v.button.ActualTheme() == ElementTheme::Light;
    auto icon = iconPath.empty() ? ImageSource{nullptr} : AppIcon(v, iconPath);
    auto image = v.Get<Image>(L"PingDiagCauseImage");
    auto font = v.Get<FontIcon>(L"PingDiagCauseIcon");
    image.Source(icon);
    image.Visibility(icon ? Visibility::Visible : Visibility::Collapsed);
    font.Visibility(icon ? Visibility::Collapsed : Visibility::Visible);
    font.Glyph(glyph);
    v.Get<ContentControl>(L"PingDiagCause").Foreground(LevelBrush(level, light));
    v.Get<TextBlock>(L"PingDiagTitle").Text(title);
    v.Get<TextBlock>(L"PingDiagSubtitle").Text(subtitle);
}

static void UpdateUsage(View& v) {
    bool hasUsage = v.haveSnap && v.snap.hasUsage;
    v.Get<FrameworkElement>(L"PingDiagUsage")
        .Visibility(hasUsage ? Visibility::Visible : Visibility::Collapsed);
    v.Get<FrameworkElement>(L"PingDiagTotals")
        .Visibility(hasUsage ? Visibility::Collapsed : Visibility::Visible);
    if (!hasUsage) return;
    int count = std::clamp(v.snap.appCount, 0, kMaxApps);
    v.Get<FrameworkElement>(L"PingDiagUsageEmpty")
        .Visibility(count ? Visibility::Collapsed : Visibility::Visible);
    for (int i = 0; i < kMaxApps; i++) {
        AppRow& row = v.apps[i];
        if (!row.root) {
            row.root = LoadXaml<Grid>(kAppRowXaml);
            v.Get<StackPanel>(L"PingDiagUsageList").Children().Append(row.root);
        }
        row.root.Visibility(i < count ? Visibility::Visible : Visibility::Collapsed);
        if (i >= count) continue;
        AppUse const& a = v.snap.apps[i];
        if (row.path != a.path || !i) {
            ToolTipService::SetToolTip(row.root, winrt::box_value(T(L"Download ", L"Pobieranie ") + Speed(a.rxKBs) +
                                                                  T(L", upload ", L", wysyłanie ") + Speed(a.txKBs)));
        }
        row.path = a.path;
        SetAppRow(v, row.root, a.path, a.name, Speed(a.rxKBs + a.txKBs));
    }
}

// Tooltips of the PC, router, ISP and internet icons. The text updates while they are open.
static void UpdateHops(View& v) {
    static PCWSTR const hops[] = {L"PingDiagHopLaptop", L"PingDiagHopRouter", L"PingDiagHopIsp",
                                  L"PingDiagHopInternet"};
    Snapshot const& s = v.snap;
    bool ready = v.haveSnap && s.state != stMeasuring;
    auto answer = [](int ms) {
        return ms < 1 ? std::wstring(T(L"under 1 ms", L"poniżej 1 ms")) : std::to_wstring(ms) + L" ms";
    };
    // Some devices ignore pings on purpose, although they pass traffic.
    auto silent = [&](bool works) {
        return works ? T(L"Doesn't answer pings, but passes traffic", L"Nie odpowiada na ping, ale przepuszcza ruch") : T(L"Not responding", L"Nie odpowiada");
    };
    std::wstring text[4] = {T(L"This PC", L"Ten laptop"), L"Router", T(L"Internet provider", L"Dostawca internetu"), L"Internet"};
    if (!ready) {
        for (auto& t : text) t += T(L"\nMeasuring", L"\nTrwa pomiar");
    } else {
        text[0] += T(L"\nDownload: ", L"\nPobieranie: ") + Speed(s.rxKBs) + T(L"\nUpload: ", L"\nWysyłanie: ") + Speed(s.txKBs);
        text[1] += L"\n";
        text[1] += s.router >= 0 ? T(L"Response time: ", L"Odpowiada w: ") + answer(s.router) : silent(s.ping >= 0);
        text[2] += L"\n";
        text[2] += s.isp >= 0 ? T(L"Response time: ", L"Odpowiada w: ") + answer(s.isp) : silent(s.ping >= 0);
        text[3] += T(L"\nMeasured server: ", L"\nSerwer pomiarowy: ") + g_cfg.target + L"\n";
        text[3] += s.ping >= 0 ? T(L"Response time: ", L"Odpowiada w: ") + answer(s.ping) + T(L"\nJitter: ", L"\nWahania: ") +
                                     std::to_wstring(s.jitter) + L" ms"
                               : std::wstring(T(L"Not responding", L"Nie odpowiada"));
        text[3] += T(L"\nPacket loss: ", L"\nUtracone pakiety: ") + std::to_wstring(s.loss) + L"%";
    }
    for (int i = 0; i < 4; i++) {
        auto hop = v.Get<FrameworkElement>(hops[i]);
        if (!v.hopTips[i]) {
            v.hopTips[i] = TextBlock();
            ToolTip tip;
            tip.Content(v.hopTips[i]);
            tip.Placement(Primitives::PlacementMode::Top);
            ToolTipService::SetToolTip(hop, tip);
        }
        if (v.hopTips[i].Text() != text[i]) {
            v.hopTips[i].Text(text[i]);
            Automation::AutomationProperties::SetName(hop, text[i]);
        }
    }
}

static void UpdateAdvice(View& v, bool light) {
    auto set = [&](std::wstring const& name, std::wstring const& text, bool act) {
        v.Get<TextBlock>(name.c_str()).Text(text);
        v.Get<ContentControl>((name + L"State").c_str())
            .Foreground(LevelBrush(act ? Level::warn : Level::neutral, light));
    };
    Advice const& a = v.advice;
    set(L"PingDiagRestart", a.restart, a.doRestart);
    set(L"PingDiagClose", a.program, a.doClose);
    auto note = v.Get<TextBlock>(L"PingDiagAdviceNote");
    note.Text(a.note);
    note.Visibility(a.note.empty() ? Visibility::Collapsed : Visibility::Visible);
}

static void UpdatePanel(View& v) {
    if (!v.panel) return;
    bool light = v.button.ActualTheme() == ElementTheme::Light;
    int state = v.haveSnap ? v.snap.state : stMeasuring;
    StateText t = GetStateText(state);
    if (v.page == Page::now) {
        if (!v.haveSnap) {
            SetHeader(v, T(L"No data", L"Brak danych"), T(L"The measuring process isn't running yet", L"Proces pomiarowy jeszcze nie działa"), L"\xE774",
                      Level::neutral);
        } else if (state == stBusy && v.snap.dominant && v.snap.appCount > 0) {
            AppUse const& a = v.snap.apps[0];
            SetHeader(v, std::wstring(a.name) + T(L" is using the connection", L" obciąża łącze"),
                      a.rxKBs >= a.txKBs ? T(L"Its downloads raise the ping", L"Pobieranie zwiększa ping") : T(L"Its uploads raise the ping", L"Wysyłanie zwiększa ping"),
                      t.glyph, Level::warn, a.path);
        } else {
            SetHeader(v, t.title, t.subtitle, t.glyph, StateLevel(state));
        }
        // The first ISP hop is already slow: mark the earlier segment.
        if (v.haveSnap && state == stIsp && v.snap.isp > g_cfg.greenMax) t.badSegment = 2;
        PCWSTR alerts[] = {L"PingDiagAlert1", L"PingDiagAlert2", L"PingDiagAlert3"};
        for (int i = 0; i < 3; i++) {
            auto a = v.Get<Border>(alerts[i]);
            bool on = t.badSegment == i + 1;
            if (on) a.Background(LevelBrush(StateLevel(state), light));
            a.Visibility(on ? Visibility::Visible : Visibility::Collapsed);
        }
        std::wstring values = v.haveSnap ? Speed(v.snap.rxKBs) + L"\n" + Speed(v.snap.txKBs) +
                                               L"\n" + std::to_wstring(v.snap.loss) + L"%"
                                         : L"-\n-\n-";
        v.Get<TextBlock>(L"PingDiagValues").Text(values);
        UpdateHops(v);
        UpdateAdvice(v, light);
        UpdateUsage(v);
    }
    v.Get<TextBlock>(L"PingDiagPing").Text(v.haveSnap && v.snap.state != stMeasuring && v.snap.ping < 0
                                             ? std::wstring(T(L"No response", L"Brak odpowiedzi"))
                                             : L"Ping " + PingText(v));
    v.Get<ContentControl>(L"PingDiagPingState")
        .Foreground(LevelBrush(state == stMeasuring ? Level::neutral : PingLevel(v.snap.ping), light));
}

static void Refresh(View& v) {
    UpdateAnchor(v);
    Place(v);
    v.haveSnap = ReadSnapshot(v.snap);
    v.advice = v.haveSnap ? v.advisor.Update(v.snap, g_cfg, GetTickCount64()) : Advice{L"...", L"..."};
    bool measuring = !v.haveSnap || v.snap.state == stMeasuring;
    bool light = v.button.ActualTheme() == ElementTheme::Light;
    Level level = measuring ? Level::neutral : PingLevel(v.snap.ping);
    int key = (int)level * 2 + light;
    if (key != v.brushKey) {
        v.buttonState.Foreground(LevelBrush(level, light));
        v.brushKey = key;
    }
    auto text = PingText(v);
    if (v.buttonText.Text() != text) {
        v.buttonText.Text(text);
        Automation::AutomationProperties::SetName(v.button, L"Ping " + text);
    }
    if (v.flyout.IsOpen()) UpdatePanel(v);
}

static void FillHistory(View& v) {
    bool light = v.button.ActualTheme() == ElementTheme::Light;
    auto list = v.Get<StackPanel>(L"PingDiagHistoryList");
    list.Children().Clear();
    std::vector<std::wstring> lines;
    ReadLogLines(lines);
    int shown = 0;
    for (auto it = lines.rbegin(); it != lines.rend() && shown < 30; ++it) {
        auto f = SplitFields(*it);
        if (f.size() < 4) continue;
        auto row = LoadXaml<Grid>(kRowXaml);
        row.FindName(L"Cause").as<TextBlock>().Text(f[2]);
        SYSTEMTIME when;
        row.FindName(L"When").as<TextBlock>().Text(
            (engine::ParseLogDate(f[0], when) ? engine::DisplayDate(when) : f[0]) + T(L", duration: ", L", czas: ") + f[1]);
        auto ping = row.FindName(L"Ping").as<TextBlock>();
        int ms = !f[3].empty() && iswdigit(f[3][0]) ? _wtoi(f[3].c_str()) : -1;
        ping.Text(ms < 0 ? T(L"none", L"brak") : f[3] + L" ms");
        ping.Foreground(LevelBrush(PingLevel(ms), light));
        list.Children().Append(row);
        shown++;
    }
    SetHeader(v, T(L"Problem history", L"Historia problemów"),
              shown ? T(L"Recorded problems: ", L"Zapisane problemy: ") + std::to_wstring(lines.size())
                    : std::wstring(T(L"No problems recorded yet", L"Nie zapisano jeszcze żadnego problemu")),
              L"\xE81C", Level::neutral);
    v.Get<Button>(L"PingDiagOpenLog")
        .Visibility(shown ? Visibility::Visible : Visibility::Collapsed);
}

// --- Ports ---

struct PortUse {
    int port;
    DWORD pid;
    int kind;  // 0 TCP listener, 1 UDP, 2 active TCP connection
};

template <typename Table, typename Fn>
static void ReadTable(Fn call, std::vector<BYTE>& buf, Table*& table) {
    DWORD size = 0;
    call(nullptr, &size);
    for (int i = 0; i < 4; i++) {
        size += 4096;
        buf.resize(size);
        if (call(buf.data(), &size) == NO_ERROR) {
            table = (Table*)buf.data();
            return;
        }
    }
    table = nullptr;
}

static std::vector<PortUse> ScanPorts() {
    std::vector<PortUse> out;
    std::vector<BYTE> buf;
    auto port = [](DWORD p) { return (int)ntohs((u_short)p); };
    auto tcp = [&](auto* t) {
        for (DWORD i = 0; t && i < t->dwNumEntries; i++)
            if (t->table[i].dwOwningPid)
                out.push_back({port(t->table[i].dwLocalPort), t->table[i].dwOwningPid,
                               t->table[i].dwState == MIB_TCP_STATE_LISTEN ? 0 : 2});
    };
    auto udp = [&](auto* t) {
        for (DWORD i = 0; t && i < t->dwNumEntries; i++)
            out.push_back({port(t->table[i].dwLocalPort), t->table[i].dwOwningPid, 1});
    };
    MIB_TCPTABLE_OWNER_PID* t4;
    MIB_TCP6TABLE_OWNER_PID* t6;
    MIB_UDPTABLE_OWNER_PID* u4;
    MIB_UDP6TABLE_OWNER_PID* u6;
    auto tcpCall = [](ULONG family) {
        return [family](void* p, DWORD* s) {
            return GetExtendedTcpTable(p, s, FALSE, family, TCP_TABLE_OWNER_PID_ALL, 0);
        };
    };
    auto udpCall = [](ULONG family) {
        return [family](void* p, DWORD* s) {
            return GetExtendedUdpTable(p, s, FALSE, family, UDP_TABLE_OWNER_PID, 0);
        };
    };
    ReadTable(tcpCall(AF_INET), buf, t4);
    tcp(t4);
    ReadTable(tcpCall(AF_INET6), buf, t6);
    tcp(t6);
    ReadTable(udpCall(AF_INET), buf, u4);
    udp(u4);
    ReadTable(udpCall(AF_INET6), buf, u6);
    udp(u6);
    return out;
}

struct ProcessInfo {
    std::wstring path;  // empty for inaccessible system processes
    std::wstring file;
    FILETIME created{};
    bool system = true;
};

static ProcessInfo InspectProcess(DWORD pid) {
    ProcessInfo r;
    if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        WCHAR b[1024];
        DWORD n = ARRAYSIZE(b);
        if (QueryFullProcessImageNameW(p, 0, b, &n)) r.path = b;
        FILETIME x;
        GetProcessTimes(p, &r.created, &x, &x, &x);
        CloseHandle(p);
    }
    if (!r.path.empty()) {
        r.file = r.path.substr(r.path.find_last_of(L'\\') + 1);
        WCHAR win[MAX_PATH];
        UINT n = GetSystemWindowsDirectoryW(win, ARRAYSIZE(win));
        r.system = !_wcsnicmp(r.path.c_str(), win, n) && r.path[n] == L'\\';
        return r;
    }
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32W e{sizeof(e)};
    for (BOOL ok = Process32FirstW(snap, &e); ok; ok = Process32NextW(snap, &e))
        if (e.th32ProcessID == pid) r.file = e.szExeFile;
    CloseHandle(snap);
    return r;
}

// Windows (mostly Hyper-V) reserves port ranges without any process.
static bool IsReserved(int port) {
    WSADATA d;
    if (WSAStartup(MAKEWORD(2, 2), &d)) return false;
    bool reserved = false;
    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s != INVALID_SOCKET) {
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_port = htons((u_short)port);
        a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        reserved = bind(s, (sockaddr*)&a, sizeof(a)) && WSAGetLastError() == WSAEACCES;
        closesocket(s);
    }
    WSACleanup();
    return reserved;
}

static void ShowPortList(View& v) {
    v.killArmed = false;
    v.killPid = 0;
    v.Get<FrameworkElement>(L"PingDiagPortScroll").Visibility(Visibility::Visible);
    v.Get<FrameworkElement>(L"PingDiagPortDetail").Visibility(Visibility::Collapsed);
    SetHeader(v, T(L"Ports in use", L"Zajęte porty"), T(L"TCP ports, without Windows processes", L"Porty TCP bez procesów Windows"), L"\xE839", Level::neutral);

    std::map<std::wstring, std::vector<int>> byApp;
    std::map<DWORD, ProcessInfo> seen;
    for (auto& u : ScanPorts()) {
        if (u.kind != 0) continue;
        auto it = seen.find(u.pid);
        if (it == seen.end()) it = seen.emplace(u.pid, InspectProcess(u.pid)).first;
        if (!it->second.system) byApp[it->second.path].push_back(u.port);
    }
    auto list = v.Get<StackPanel>(L"PingDiagPortList");
    list.Children().Clear();
    v.portClicks.clear();
    for (auto& [path, ports] : byApp) {
        std::sort(ports.begin(), ports.end());
        ports.erase(std::unique(ports.begin(), ports.end()), ports.end());
        std::wstring text, all;
        for (size_t i = 0; i < ports.size(); i++) {
            all += (i ? L", " : L"") + std::to_wstring(ports[i]);
            if (i < 2) text = all;
        }
        if (ports.size() > 2) text += T(L" and ", L" i ") + std::to_wstring(ports.size() - 2);
        auto row = LoadXaml<Button>(kPortRowXaml);
        SetAppRow(v, row, path, FriendlyName(path), text);
        ToolTipService::SetToolTip(row, winrt::box_value(all));
        int first = ports[0];
        v.portClicks.push_back(
            row.Click(winrt::auto_revoke, [first](IInspectable const&, RoutedEventArgs const&) {
                if (g_unloading || !g_view) return;
                try {
                    g_view->Get<TextBox>(L"PingDiagPortBox").Text(std::to_wstring(first));
                } catch (...) {
                }
            }));
        list.Children().Append(row);
    }
}

static void ShowPortDetail(View& v, int port) {
    v.killArmed = false;
    v.killPid = 0;
    v.Get<FrameworkElement>(L"PingDiagPortScroll").Visibility(Visibility::Collapsed);
    auto detail = v.Get<FrameworkElement>(L"PingDiagPortDetail");
    detail.Visibility(Visibility::Collapsed);
    auto title = L"Port " + std::to_wstring(port);
    if (port < 1 || port > 65535) {
        SetHeader(v, T(L"Invalid port", L"Nieprawidłowy port"), T(L"Enter a number from 1 to 65535", L"Wpisz liczbę od 1 do 65535"), L"\xE839", Level::neutral);
        return;
    }
    PortUse best{0, 0, 9};
    for (auto& u : ScanPorts())
        if (u.port == port && u.kind < best.kind) best = u;
    if (best.kind == 9) {
        if (IsReserved(port))
            SetHeader(v, title + T(L" is reserved", L" jest zarezerwowany"), T(L"Blocked by Windows, not by an app", L"Blokuje go Windows, nie żaden program"),
                      L"\xE72E", Level::warn);
        else
            SetHeader(v, title + T(L" is free", L" jest wolny"), T(L"No app is using it", L"Nie używa go żaden program"), L"\xE73E", Level::ok);
        return;
    }
    ProcessInfo p = InspectProcess(best.pid);
    std::wstring name = p.path.empty() ? (p.file.empty() ? std::wstring(T(L"a system process", L"proces systemowy")) : p.file)
                                       : FriendlyName(p.path);
    PCWSTR how[] = {L" (TCP)", L" (UDP)", T(L" (active connection)", L" (trwające połączenie)")};
    SetHeader(v, title + T(L" is in use", L" jest zajęty"), T(L"Used by ", L"Używa go ") + name + how[best.kind], L"\xE839",
              Level::neutral, p.path);
    v.Get<TextBlock>(L"PingDiagPortValues")
        .Text((p.file.empty() ? std::wstring(L"System") : p.file) + L"\n" + std::to_wstring(best.pid));
    auto kill = v.Get<Button>(L"PingDiagKill");
    kill.Content(winrt::box_value(T(L"End process", L"Zakończ proces")));
    kill.Visibility(p.system ? Visibility::Collapsed : Visibility::Visible);
    if (!p.system) {
        v.killPid = best.pid;
        v.killCreated = p.created;
    }
    detail.Visibility(Visibility::Visible);
}

static void UpdatePorts(View& v) {
    std::wstring text{v.Get<TextBox>(L"PingDiagPortBox").Text()};
    if (text.empty())
        ShowPortList(v);
    else if (text.find_first_not_of(L"0123456789") != text.npos)
        ShowPortDetail(v, 0);
    else
        ShowPortDetail(v, _wtoi(text.c_str()));
}

// The first click asks for confirmation, the second one ends the process.
static void KillClicked(View& v) {
    auto button = v.Get<Button>(L"PingDiagKill");
    if (!v.killPid) return;
    if (!v.killArmed) {
        v.killArmed = true;
        button.Content(winrt::box_value(T(L"Click again to end it", L"Kliknij ponownie, aby zakończyć")));
        return;
    }
    v.killArmed = false;
    bool done = false;
    if (HANDLE p = OpenProcess(PROCESS_TERMINATE | SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION,
                               FALSE, v.killPid)) {
        // The PID may have been reused in the meantime.
        FILETIME created{}, x;
        GetProcessTimes(p, &created, &x, &x, &x);
        if (!CompareFileTime(&created, &v.killCreated) && TerminateProcess(p, 1))
            done = WaitForSingleObject(p, 1000) == WAIT_OBJECT_0;
        CloseHandle(p);
    }
    if (done)
        UpdatePorts(v);
    else
        button.Content(winrt::box_value(T(L"Couldn't end the process", L"Nie udało się zakończyć procesu")));
}

// --- Wi-Fi networks ---

static wifi::Service g_wifi;

static PCWSTR SignalGlyph(int quality) {
    return quality >= 75 ? L"\xE701" : quality >= 50 ? L"\xE874" : L"\xE873";  // the weaker glyph is a barely visible dot
}

static void OpenWithShell(View& v, PCWSTR target) {
    ShellExecuteW(nullptr, L"open", target, nullptr, nullptr, SW_SHOWNORMAL);
    v.flyout.Hide();
}

static void SetButtonText(Button const& b, PCWSTR text) {
    if (winrt::unbox_value_or<winrt::hstring>(b.Content(), L"") != text)
        b.Content(winrt::box_value(text));
}

static PasswordBox WifiPassword(View& v) {
    return v.wifiDetail.FindName(L"PingDiagWifiPassword").as<PasswordBox>();
}

static wifi::Net const* SelectedNet(View& v) {
    for (auto& n : v.net.nets)
        if (n.ssid == v.wifiSelected) return &n;
    return nullptr;
}

static void UpdateWifiDetail(View& v) {
    auto const* n = SelectedNet(v);
    if (!n) return;
    bool mine = v.net.opSsid == n->ssid;
    bool working = v.net.op == wifi::Op::working;
    bool failed = mine && v.net.op == wifi::Op::failed;
    bool foreign = !n->connected && n->profile.empty() && !n->Supported();
    std::wstring text = std::wstring(T(L"Security: ", L"Zabezpieczenia: ")) + n->Security() + T(L", signal: ", L", zasięg: ") +
                        std::to_wstring(n->quality) + L"%";
    if (foreign) text = T(L"Sign in to this network in Windows Settings", L"Do tej sieci zalogujesz się w Ustawieniach Windows");
    if (!n->connected && mine && (working || failed)) text = v.net.opText;
    v.wifiDetail.FindName(L"PingDiagWifiInfo").as<TextBlock>().Text(text);
    bool ask = !n->connected && n->NeedsPassword() && (n->profile.empty() || failed) && !(mine && working);
    WifiPassword(v).Visibility(ask ? Visibility::Visible : Visibility::Collapsed);
    auto button = v.wifiDetail.FindName(L"PingDiagWifiConnect").as<Button>();
    button.IsEnabled(!working);
    SetButtonText(button, n->connected ? T(L"Disconnect", L"Rozłącz") : foreign ? T(L"Open Settings", L"Otwórz Ustawienia") : T(L"Connect", L"Połącz"));
}

static void WifiConnectClicked(View& v) {
    auto const* n = SelectedNet(v);
    if (!n || v.net.op == wifi::Op::working) return;
    if (n->connected) return g_wifi.Disconnect();
    if (n->profile.empty() && !n->Supported()) return OpenWithShell(v, L"ms-settings:network-wifi");
    auto box = WifiPassword(v);
    std::wstring password;
    if (box.Visibility() == Visibility::Visible) password = box.Password();
    // Empty box for a saved network: try the saved password again.
    bool needed = n->NeedsPassword() && n->profile.empty();
    if ((needed || !password.empty()) && !wifi::PasswordOk(*n, password)) {
        v.wifiDetail.FindName(L"PingDiagWifiInfo")
            .as<TextBlock>()
            .Text(n->auth == 9 ? T(L"Enter the password", L"Wpisz hasło") : T(L"The password has 8 to 63 characters", L"Hasło ma od 8 do 63 znaków"));
        v.wifiHold = GetTickCount64() + 4000;
    } else {
        g_wifi.Connect(*n, password);
        box.Password(L"");
        v.wifiHold = 0;
    }
    wifi::Wipe(password);
}

static void UpdateWifi(View& v) {
    v.net = g_wifi.Get();
    auto& s = v.net;
    using wifi::Status;
    std::wstring connected;
    for (auto& n : s.nets)
        if (n.connected) connected = n.name;
    std::wstring sub = !s.wired.empty()     ? T(L"Internet goes through: ", L"Internet idzie przez: ") + s.wired
                       : !connected.empty() ? T(L"Connected to: ", L"Połączono z: ") + connected
                                            : std::wstring(T(L"Not connected", L"Nie połączono"));
    SetHeader(v, T(L"Wi-Fi networks", L"Sieci Wi-Fi"), s.status == Status::loading ? T(L"Searching", L"Szukanie sieci") : sub, L"\xE701",
              Level::neutral);

    PCWSTR empty = s.status == Status::loading     ? T(L"Searching for networks...", L"Szukanie sieci...")
                   : s.status == Status::noAdapter ? T(L"No Wi-Fi adapter found", L"Nie znaleziono karty Wi-Fi")
                   : s.status == Status::radioOff  ? T(L"Wi-Fi is off", L"Wi-Fi jest wyłączone")
                   : s.status == Status::denied
                       ? T(L"Windows hides the network list because location is off. Turn it on in Settings.", L"Windows ukrywa listę sieci, bo lokalizacja jest wyłączona. Włącz ją w Ustawieniach.")
                   : s.nets.empty() ? T(L"No networks found", L"Nie widać żadnej sieci")
                                    : L"";
    auto message = v.Get<TextBlock>(L"PingDiagWifiEmpty");
    message.Text(empty);
    message.Visibility(*empty ? Visibility::Visible : Visibility::Collapsed);
    auto radio = v.Get<Button>(L"PingDiagWifiRadio");
    SetButtonText(radio, s.status == Status::radioOff ? T(L"Turn Wi-Fi on", L"Włącz Wi-Fi") : T(L"Turn Wi-Fi off", L"Wyłącz Wi-Fi"));
    radio.IsEnabled(s.status == Status::ok || s.status == Status::radioOff);

    if (!v.wifiSelected.empty() && !SelectedNet(v)) {
        v.wifiSelected.clear();
        v.wifiRows.clear();
    }
    // Rows keep their order while a network is open, so nothing moves under the mouse.
    if (!v.wifiSelected.empty()) {
        auto pos = [&](wifi::Net const& n) {
            return std::find(v.wifiOrder.begin(), v.wifiOrder.end(), n.ssid) - v.wifiOrder.begin();
        };
        std::stable_sort(s.nets.begin(), s.nets.end(),
                         [&](wifi::Net const& a, wifi::Net const& b) { return pos(a) < pos(b); });
    }
    std::vector<std::string> order;
    for (auto& n : s.nets) order.push_back(n.ssid);
    auto items = v.Get<StackPanel>(L"PingDiagWifiList").Children();
    if (order != v.wifiOrder || v.wifiRows.size() != order.size()) {
        bool typing = WifiPassword(v).FocusState() != FocusState::Unfocused;
        items.Clear();
        v.wifiClicks.clear();
        v.wifiRows.clear();
        for (auto& ssid : order) {
            auto row = LoadXaml<Button>(kPortRowXaml);
            v.wifiClicks.push_back(
                row.Click(winrt::auto_revoke, [ssid](IInspectable const&, RoutedEventArgs const&) {
                    if (g_unloading || !g_view) return;
                    // The list changes on the next timer tick, not during the click:
                    // rebuilding removes the row that is handling it.
                    g_view->wifiPicked = ssid;
                }));
            items.Append(row);
            v.wifiRows.push_back(row);
            if (ssid == v.wifiSelected) items.Append(v.wifiDetail);
        }
        v.wifiOrder = order;
        if (typing) WifiPassword(v).Focus(FocusState::Programmatic);
    }
    for (size_t i = 0; i < s.nets.size(); i++) {
        auto& n = s.nets[i];
        auto row = v.wifiRows[i];
        row.FindName(L"PingDiagAppGlyph").as<FontIcon>().Glyph(SignalGlyph(n.quality));
        row.FindName(L"PingDiagAppName").as<TextBlock>().Text(n.name);
        row.FindName(L"PingDiagAppValue")
            .as<TextBlock>()
            .Text(n.connected          ? T(L"Connected", L"Połączono")
                  : !n.profile.empty() ? T(L"Saved", L"Zapisana")
                  : !n.secured         ? T(L"Open", L"Otwarta")
                                       : L"");
    }
    if (GetTickCount64() > v.wifiHold) UpdateWifiDetail(v);
}

// Clicking a network expands its details, clicking again collapses them.
static void SelectNet(View& v, std::string const& ssid) {
    v.wifiSelected = v.wifiSelected == ssid ? std::string() : ssid;
    WifiPassword(v).Password(L"");
    v.wifiHold = 0;
    v.wifiRows.clear();  // forces the list to be rebuilt
    UpdateWifi(v);
}

// Starts or stops reading networks together with the view.
static void WatchWifi(View& v, bool on) {
    if (on == v.wifiOn) return;
    v.wifiOn = on;
    v.wifiSelected.clear();
    v.wifiPicked.clear();
    v.wifiRows.clear();
    v.wifiHold = 0;
    WifiPassword(v).Password(L"");
    g_wifi.Activate(on);
    if (on)
        v.wifiTimer.Start();
    else
        v.wifiTimer.Stop();
}

static void ShowPage(View& v, Page page) {
    v.page = page;
    WatchWifi(v, page == Page::wifi);
    auto show = [&](PCWSTR name, bool on) {
        v.Get<FrameworkElement>(name).Visibility(on ? Visibility::Visible : Visibility::Collapsed);
    };
    show(L"PingDiagNow", page == Page::now);
    show(L"PingDiagHistory", page == Page::history);
    show(L"PingDiagPorts", page == Page::ports);
    show(L"PingDiagWifi", page == Page::wifi);
    auto tool = [&](PCWSTR name, PCWSTR iconName, bool active, PCWSTR glyph, PCWSTR tip) {
        auto b = v.Get<Button>(name);
        v.Get<FontIcon>(iconName).Glyph(active ? L"\xE72B" : glyph);
        ToolTipService::SetToolTip(b, winrt::box_value(active ? T(L"Back", L"Wróć") : tip));
        Automation::AutomationProperties::SetName(b, active ? T(L"Back", L"Wróć") : tip);
    };
    tool(L"PingDiagHistoryButton", L"PingDiagHistoryButtonIcon", page == Page::history, L"\xE81C",
         T(L"Problem history", L"Historia problemów"));
    tool(L"PingDiagPortsButton", L"PingDiagPortsButtonIcon", page == Page::ports, L"\xE839",
         T(L"Ports in use", L"Zajęte porty"));
    tool(L"PingDiagWifiButton", L"PingDiagWifiButtonIcon", page == Page::wifi, L"\xE701",
         T(L"Wi-Fi networks", L"Sieci Wi-Fi"));
    if (page == Page::history) FillHistory(v);
    if (page == Page::wifi) UpdateWifi(v);
    if (page == Page::ports) {
        auto box = v.Get<TextBox>(L"PingDiagPortBox");
        box.Text(L"");
        ShowPortList(v);
        box.Focus(FocusState::Programmatic);
    }
    UpdatePanel(v);
}

static void CopyReport(View& v) {
    if (!v.haveSnap) return;
    auto ms = [](int x) { return x < 0 ? std::wstring(T(L"no response", L"brak odpowiedzi")) : std::to_wstring(x) + L" ms"; };
    SYSTEMTIME t;
    GetLocalTime(&t);
    std::wstring r = std::wstring(T(L"Internet diagnosis, ", L"Diagnoza internetu, ")) + engine::DisplayDate(t) + L"\r\n" +
                     GetStateText(v.snap.state).title + T(L"\r\nPing to ", L"\r\nPing do ") + g_cfg.target + L": " +
                     ms(v.snap.ping) + T(L"\r\nJitter: ", L"\r\nWahania: ") + std::to_wstring(v.snap.jitter) +
                     T(L" ms\r\nPacket loss: ", L" ms\r\nUtracone pakiety: ") + std::to_wstring(v.snap.loss) +
                     L"%\r\nRouter: " + ms(v.snap.router) + T(L"\r\nFirst ISP hop: ", L"\r\nPierwszy węzeł dostawcy: ") +
                     ms(v.snap.isp) + T(L"\r\nDownload: ", L"\r\nPobieranie: ") + Speed(v.snap.rxKBs) +
                     T(L"\r\nUpload: ", L"\r\nWysyłanie: ") + Speed(v.snap.txKBs) +
                     T(L"\r\nRestart the router? ", L"\r\nZrestartować router? ") + v.advice.restart + T(L"\r\nClose an app? ", L"\r\nZamknąć program? ") +
                     v.advice.program + L"\r\n" + (v.advice.note.empty() ? L"" : v.advice.note + L"\r\n");
    for (int i = 0; i < std::clamp(v.snap.appCount, 0, kMaxApps); i++)
        r += std::wstring(i ? L"" : T(L"Internet usage:\r\n", L"Użycie internetu:\r\n")) + L"  " + v.snap.apps[i].name + L": " +
             Speed(v.snap.apps[i].rxKBs + v.snap.apps[i].txKBs) + L"\r\n";
    bool copied = false;
    if (OpenClipboard(nullptr)) {
        EmptyClipboard();
        size_t bytes = (r.size() + 1) * sizeof(WCHAR);
        if (HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, bytes)) {
            memcpy(GlobalLock(mem), r.c_str(), bytes);
            GlobalUnlock(mem);
            copied = SetClipboardData(CF_UNICODETEXT, mem) != nullptr;
            if (!copied) GlobalFree(mem);
        }
        CloseClipboard();
    }
    v.Get<TextBlock>(L"PingDiagPing").Text(copied ? T(L"Report copied", L"Skopiowano raport") : T(L"Not copied", L"Nie skopiowano"));
}

static void BuildPanel(View& v) {
    v.panel = LoadXaml<FrameworkElement>(kPanelXaml);
    v.flyout = Flyout();
    v.flyout.Content(v.panel);
    v.flyout.FlyoutPresenterStyle(LoadXaml<Style>(kPresenterStyleXaml));
    v.flyout.ShouldConstrainToRootBounds(false);
    v.flyout.Placement(Primitives::FlyoutPlacementMode::Top);

    auto guard = [](auto fn) {
        return [fn](IInspectable const&, RoutedEventArgs const&) {
            if (g_unloading || !g_view) return;
            try {
                fn(*g_view);
            } catch (winrt::hresult_error const& e) {
                Wh_Log(L"Window error: %08X %s", (unsigned)e.code().value, e.message().c_str());
            } catch (...) {
                Wh_Log(L"Window error");
            }
        };
    };
    v.click = v.button.Click(winrt::auto_revoke, guard([](View& v) {
        if (v.flyout.IsOpen()) {
            v.flyout.Hide();
            return;
        }
        if (GetTickCount64() - v.closedAt < 250) return;
        v.panel.RequestedTheme(v.button.ActualTheme());
        ShowPage(v, Page::now);
        v.flyout.ShowAt(v.button);
    }));
    v.closed = v.flyout.Closed(winrt::auto_revoke, [](IInspectable const&, IInspectable const&) {
        if (g_unloading || !g_view) return;
        g_view->closedAt = GetTickCount64();
        try {
            WatchWifi(*g_view, false);
        } catch (...) {
            Wh_Log(L"Network list error");
        }
    });
    v.historyClick = v.Get<Button>(L"PingDiagHistoryButton")
                         .Click(winrt::auto_revoke, guard([](View& v) {
                             ShowPage(v, v.page == Page::history ? Page::now : Page::history);
                         }));
    v.portsClick = v.Get<Button>(L"PingDiagPortsButton").Click(winrt::auto_revoke, guard([](View& v) {
        ShowPage(v, v.page == Page::ports ? Page::now : Page::ports);
    }));
    v.wifiDetail = LoadXaml<FrameworkElement>(kWifiDetailXaml);
    v.wifiTimer = DispatcherTimer();
    v.wifiTimer.Interval(std::chrono::milliseconds(150));
    v.wifiTick = v.wifiTimer.Tick(winrt::auto_revoke, [](IInspectable const&, IInspectable const&) {
        if (g_unloading || !g_view || g_view->page != Page::wifi) return;
        try {
            auto picked = std::exchange(g_view->wifiPicked, {});
            if (picked.empty())
                UpdateWifi(*g_view);
            else
                SelectNet(*g_view, picked);
        } catch (...) {
            Wh_Log(L"Network list error");
        }
    });
    v.wifiClick = v.Get<Button>(L"PingDiagWifiButton").Click(winrt::auto_revoke, guard([](View& v) {
        ShowPage(v, v.page == Page::wifi ? Page::now : Page::wifi);
    }));
    v.wifiConnect = v.wifiDetail.FindName(L"PingDiagWifiConnect")
                        .as<Button>()
                        .Click(winrt::auto_revoke, guard(WifiConnectClicked));
    v.wifiKey = WifiPassword(v).KeyDown(
        winrt::auto_revoke, [](IInspectable const&, Input::KeyRoutedEventArgs const& e) {
            if (g_unloading || !g_view || e.Key() != winrt::Windows::System::VirtualKey::Enter) return;
            try {
                e.Handled(true);
                WifiConnectClicked(*g_view);
            } catch (...) {
                Wh_Log(L"Network connection error");
            }
        });
    v.wifiRadio = v.Get<Button>(L"PingDiagWifiRadio").Click(winrt::auto_revoke, guard([](View& v) {
        g_wifi.Radio(v.net.status == wifi::Status::radioOff);
    }));
    v.wifiSettings = v.Get<Button>(L"PingDiagWifiSettings").Click(winrt::auto_revoke, guard([](View& v) {
        OpenWithShell(v, v.net.status == wifi::Status::denied ? L"ms-settings:privacy-location"
                                                             : L"ms-settings:network-wifi");
    }));
    v.killClick = v.Get<Button>(L"PingDiagKill").Click(winrt::auto_revoke, guard(KillClicked));
    v.portText = v.Get<TextBox>(L"PingDiagPortBox")
                     .TextChanged(winrt::auto_revoke,
                                  [](IInspectable const&, TextChangedEventArgs const&) {
                                      if (g_unloading || !g_view || g_view->page != Page::ports) return;
                                      try {
                                          UpdatePorts(*g_view);
                                      } catch (...) {
                                          Wh_Log(L"Port view error");
                                      }
                                  });
    v.copyClick = v.Get<Button>(L"PingDiagCopyButton")
                      .Click(winrt::auto_revoke, guard([](View& v) { CopyReport(v); }));
    v.logClick = v.Get<Button>(L"PingDiagOpenLog").Click(winrt::auto_revoke, guard([](View& v) {
        OpenWithShell(v, LogPath().c_str());
    }));
}

static void RemoveView() {
    if (!g_view) return;
    View* v = g_view;
    g_view = nullptr;
    v->tick.revoke();
    v->layout.revoke();
    v->click.revoke();
    v->closed.revoke();
    v->historyClick.revoke();
    v->portsClick.revoke();
    v->killClick.revoke();
    v->wifiClick.revoke();
    v->wifiConnect.revoke();
    v->wifiRadio.revoke();
    v->wifiSettings.revoke();
    v->wifiTick.revoke();
    v->wifiKey.revoke();
    v->wifiClicks.clear();
    if (v->wifiOn) g_wifi.Activate(false);
    v->portText.revoke();
    v->portClicks.clear();
    v->copyClick.revoke();
    v->logClick.revoke();
    try {
        if (v->timer) v->timer.Stop();
        if (v->wifiTimer) v->wifiTimer.Stop();
        if (v->flyout) v->flyout.Hide();
        ReleaseGap(*v);
        uint32_t i;
        if (v->button && v->rootGrid.Children().IndexOf(v->button, i))
            v->rootGrid.Children().RemoveAt(i);
    } catch (...) {
        Wh_Log(L"Exception while removing the button");
    }
    delete v;
    Wh_Log(L"Button removed");
}

static void CreateView(HWND taskbar) {
    auto content = TaskbarContent(taskbar);
    if (!content) return;
    auto frame = FindByClass(content, L"Taskbar.TaskbarFrame", 3);
    if (!frame) return;
    auto root = FindByName(frame, L"RootGrid", 3).try_as<Grid>();
    if (!root) return;
    auto repeater = FindByName(root, L"TaskbarFrameRepeater", 4);
    if (!repeater) return;

    g_view = new View();
    View& v = *g_view;
    v.rootGrid = root;
    v.repeater = repeater;
    v.tray = FindByClass(content, L"SystemTray.SystemTrayFrame", 3);
    v.button = LoadXaml<Button>(kButtonXaml);
    v.buttonState = v.button.FindName(L"PingDiagButtonState").as<ContentControl>();
    v.buttonText = v.button.FindName(L"PingDiagText").as<TextBlock>();
    v.buttonText.Visibility(g_cfg.showText ? Visibility::Visible : Visibility::Collapsed);
    // Fixed width: a changing number doesn't move the taskbar icons.
    v.button.Width(g_cfg.showText ? 92 : 40);
    v.button.RenderTransform(v.shift);
    if (uint32_t n = root.ColumnDefinitions().Size()) Grid::SetColumnSpan(v.button, (int)n);
    BuildPanel(v);
    Canvas::SetZIndex(v.button, 1000);
    root.Children().Append(v.button);

    v.layout = root.LayoutUpdated(winrt::auto_revoke, [](IInspectable const&, IInspectable const&) {
        if (g_unloading || !g_view) return;
        try {
            Place(*g_view);
        } catch (...) {
        }
    });
    v.timer = DispatcherTimer();
    v.timer.Interval(std::chrono::seconds(1));
    v.tick = v.timer.Tick(winrt::auto_revoke, [](IInspectable const&, IInspectable const&) {
        if (g_unloading || !g_view) return;
        try {
            Refresh(*g_view);
        } catch (winrt::hresult_error const& e) {
            Wh_Log(L"Refresh error: %08X", (unsigned)e.code().value);
        } catch (...) {
            Wh_Log(L"Refresh error");
        }
    });
    v.timer.Start();
    Refresh(v);
    Wh_Log(L"Button added: columns=%u, tray=%d, position=%s, data=%d",
          root.ColumnDefinitions().Size(), v.tray != nullptr, g_cfg.atStart ? L"start" : L"tray",
          v.haveSnap);
}

static std::atomic<bool> g_rebuild{true};

// Called every 2 s on the taskbar thread: adds the button, or recreates it with the taskbar.
static void Ensure() {
    if (g_unloading) return;
    try {
        if (g_view && (g_rebuild || !VisualTreeHelper::GetParent(g_view->button) ||
                       !g_view->button.IsLoaded()))
            RemoveView();
        if (!g_view) {
            g_cfg = LoadConfig();
            g_rebuild = false;
            CreateView(FindTaskbar());
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"Button not added: %08X %s", (unsigned)e.code().value, e.message().c_str());
        RemoveView();
    } catch (...) {
        Wh_Log(L"Button not added");
        RemoveView();
    }
}

static DWORD WINAPI Worker(void*) {
#ifdef _WIN64
    engine::Sampler sampler;
    bool sampling = false;
#endif
    bool tried = false;
    for (unsigned second = 0;; second++) {
        HWND h = FindTaskbar();
        if (h && second % 2 == 0) RunOnTaskbarThread(h, Ensure);
        // Other explorer.exe processes have no taskbar and don't measure anything.
        if (h && !tried) {
            tried = true;
#ifdef _WIN64
            sampling = sampler.Open();
            if (!sampling) Wh_Log(L"Per-app usage isn't available in this version of Windows");
#endif
        }
#ifdef _WIN64
        if (sampling) sampler.Sample();
#endif
        if (WaitForSingleObject(g_stopEvent, 1000) != WAIT_TIMEOUT) return 0;
    }
}


static BOOL Init() {
    if (!ResolveSymbols()) {
        Wh_Log(L"Couldn't load taskbar.dll symbols");
        return FALSE;
    }
    Wh_Log(L"taskbar.dll symbols loaded");
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    return g_stopEvent != nullptr;
}

static void AfterInit() {
    g_worker = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
}

static void Uninit() {
    g_unloading = true;
    SetEvent(g_stopEvent);
    if (g_worker) {
        WaitForSingleObject(g_worker, INFINITE);
        CloseHandle(g_worker);
    }
    // The button must be gone before the library is unloaded, otherwise Explorer
    // would call code that no longer exists.
    for (int i = 0; i < 50 && g_view; i++) {
        HWND h = FindTaskbar();
        if (!h || !RunOnTaskbarThread(h, RemoveView)) Sleep(100);
    }
    g_wifi.Stop();
    if (g_block) UnmapViewOfFile(g_block);
    if (g_mapping) CloseHandle(g_mapping);
    CloseHandle(g_stopEvent);
}

}  // namespace ui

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

bool g_isExplorer;
bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

static bool IsExplorer() {
    WCHAR path[MAX_PATH]{};
    GetModuleFileName(nullptr, path, ARRAYSIZE(path));
    PCWSTR name = wcsrchr(path, L'\\');
    return name && _wcsicmp(name + 1, L"explorer.exe") == 0;
}

BOOL Wh_ModInit() {
    if (IsExplorer()) {
        g_isExplorer = true;
        return ui::Init();
    }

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
    if (g_isExplorer) {
        ui::AfterInit();
        return;
    }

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
    if (g_isExplorer) {
        ui::g_rebuild = true;
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isExplorer) {
        ui::Uninit();
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
