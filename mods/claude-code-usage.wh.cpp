// ==WindhawkMod==
// @id              claude-code-usage
// @name            Claude Code Usage
// @description     Live Claude Code session status (working, waiting for you, done) and your 5-hour usage in a small taskbar widget, with a Fluent panel for details
// @version         1.0
// @author          rs4t
// @github          https://github.com/rs4t
// @homepage        https://github.com/rs4t/claude-code-usage
// @include         windhawk.exe
// @compilerOptions -ld2d1 -ldwrite -ldwmapi -lwinhttp -lshell32 -luser32 -ladvapi32 -lgdi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Claude Code Usage

Shows what your Claude Code sessions are doing, and how much of your 5-hour
limit is left, in a small widget on the taskbar just left of the tray icons.

![The panel open above the taskbar widget](https://raw.githubusercontent.com/rs4t/claude-code-usage/main/docs/images/panel.png)

- **Badge**: blue dot = working, amber `!` = waiting for your answer or
  permission, green check = done. No badge = idle.
- **Ring and number**: how much of your 5-hour limit is used. The ring turns
  amber at 75% and red at 90%.
- **Click**: opens a panel with the 5-hour and weekly usage, when they reset,
  and your active sessions. Clicking also clears the "done" check.
- **Right click**: refresh usage now, or clear finished sessions.

A session leaves the panel's list 5 minutes after it finishes. The widget
follows the taskbar's light/dark setting, your accent color and display
scaling, and hides while a fullscreen app is in front of the taskbar.

## How it differs from other usage mods

[Taskbar AI Usage](https://windhawk.net/mods/taskbar-ai-usage) and
[Taskbar AI Usage Quota](https://windhawk.net/mods/taskbar-ai-quota) show usage
limits for several AI services. This mod is for Claude Code only, and its main
job is the live session status above: it tells you when a session needs your
answer or has finished. With **Show usage** off, it does only that, with no
network access. It runs in its own process instead of inside Explorer.

## Setup

1. Enable this mod. The usage ring works right away.
2. For the session status, add the Claude Code hooks: download
   [install-hooks.ps1](https://github.com/rs4t/claude-code-usage/blob/main/install-hooks.ps1)
   and run `pwsh -File install-hooks.ps1` (PowerShell 7). It keeps your other
   hooks and backs up `~/.claude/settings.json` first. The hooks need Git
   Bash, which Claude Code on Windows already uses.

Hooks work in the Claude Code CLI, the desktop app's Code tab, and the VS Code
and JetBrains extensions.

Each hook writes the first 2000 bytes of its event to
`%LOCALAPPDATA%\windhawk-claude-code-usage`. The mod creates that folder when it starts,
reads and deletes the events, and deletes the folder when it stops. The hooks
never create the folder, so they write nothing while the mod is off.

**To remove everything**, run `pwsh -File install-hooks.ps1 -Uninstall`, then
remove the mod.

## Settings

- **Show usage** (on by default): read your Claude Code sign-in and ask
  Anthropic for your usage (see below). Turn it off for the session status
  only: the widget then shows just the status, and the mod sends nothing over
  the network.
- **Taskbar widget style**:

  | Ring and percentage | Number inside the ring | Percentage only |
  | --- | --- | --- |
  | ![Ring and percentage](https://raw.githubusercontent.com/rs4t/claude-code-usage/main/docs/images/style-ring-and-percent.png) | ![Number inside the ring](https://raw.githubusercontent.com/rs4t/claude-code-usage/main/docs/images/style-number-in-ring.png) | ![Percentage only](https://raw.githubusercontent.com/rs4t/claude-code-usage/main/docs/images/style-percent-only.png) |

  - *Ring and percentage side by side* (default): `◔ 42%`
  - *Number inside the ring*: the number sits in a larger ring, without the
    `%` sign.
  - *Percentage only*: just `42%`, with a small status dot in front. With no
    ring to change color, the number itself turns amber at 75% and red at 90%.
- **Status badge**: turn off the working / waiting / done badge on the widget.
- **Animations**: turn off the panel slide and fade, the bar fill and the ring
  and hover transitions. If Windows' own "Animation effects" setting is off,
  the mod keeps only short fades.
- **Reset times, Weekly usage, Sessions list**: hide those parts of the panel.
- **Usage refresh interval**: minutes between usage checks, 2 to 1440
  (default 5).

## How usage is read

With **Show usage** on, the mod sends `GET
https://api.anthropic.com/api/oauth/usage`, the same request Claude Code's
`/usage` makes, with your Claude Code sign-in token from
`~/.claude/.credentials.json` (or `%CLAUDE_CONFIG_DIR%`). The mod only reads
that file and never writes or refreshes the token. The endpoint is not
officially documented and may change.

Requests go out when the mod starts, every refresh interval, a minute after a
Claude Code turn ends, after the PC wakes from sleep, and when you pick
**Refresh usage**. Nothing is sent when there is no sign-in file or the token
has expired. If the server answers "too many requests", the mod waits at least
15 minutes before asking again.

The Claude Code CLI keeps the token fresh while it runs. If you only use the
desktop app, the token can expire; the panel then says so and keeps the last
known numbers until you run `claude` once.

## Supported setups

Windows 11 with the taskbar at the bottom or top of the screen. The widget
appears on the main taskbar only, and hides when the taskbar is on the left or
right side.

## Resource use

One thread that sleeps until a hook writes a file, the taskbar moves, or the
poll timer fires. One small HTTPS request per poll. The panel exists only while
it is open. Animations run a frame timer only while they play, a quarter of a
second at a time.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- ShowUsage: true
  $name: Show usage
  $description: Read your Claude Code sign-in and ask api.anthropic.com for your 5-hour and weekly usage. Turn off for session status only, with no network access.
- WidgetStyle: ringAndPercent
  $name: Taskbar widget style
  $options:
  - ringAndPercent: Ring and percentage side by side
  - ringWithNumber: Number inside the ring
  - percentOnly: Percentage only
- ShowBadge: true
  $name: Status badge
  $description: Show working, waiting for you and done on the taskbar widget
- Animations: true
  $name: Animations
  $description: Panel slide and fade, bar fill, ring and hover transitions. With Windows' Animation effects off, only short fades remain.
- ShowResetTimes: true
  $name: Reset times in the panel
- ShowWeek: true
  $name: Weekly usage in the panel
- ShowSessions: true
  $name: Sessions list in the panel
- PollMinutes: 5
  $name: Usage refresh interval (minutes)
  $description: How often to ask Anthropic for your usage, from 2 to 1440.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <winhttp.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

////////////////////////////////////////////////////////////////////////////////
// Small JSON helpers. Hook payloads are cut to 2000 bytes, so these read what
// they can and never require a complete document.

static size_t SkipWs(const std::string& j, size_t p) {
    while (p < j.size() &&
           (j[p] == ' ' || j[p] == '\t' || j[p] == '\r' || j[p] == '\n')) {
        p++;
    }
    return p;
}

// Returns the position of the value for "key", searching [from, to).
static size_t ValuePos(const std::string& j, const char* key, size_t from = 0,
                       size_t to = std::string::npos) {
    std::string pat = std::string("\"") + key + "\"";
    size_t p = j.find(pat, from);
    if (p == std::string::npos || (to != std::string::npos && p >= to)) {
        return std::string::npos;
    }
    p = SkipWs(j, p + pat.size());
    if (p >= j.size() || j[p] != ':') {
        return std::string::npos;
    }
    return SkipWs(j, p + 1);
}

static void AppendUtf8(std::string& out, unsigned cp) {
    if (cp < 0x80) {
        out += (char)cp;
    } else if (cp < 0x800) {
        out += (char)(0xC0 | (cp >> 6));
        out += (char)(0x80 | (cp & 0x3F));
    } else if (cp < 0x10000) {
        out += (char)(0xE0 | (cp >> 12));
        out += (char)(0x80 | ((cp >> 6) & 0x3F));
        out += (char)(0x80 | (cp & 0x3F));
    } else {
        out += (char)(0xF0 | (cp >> 18));
        out += (char)(0x80 | ((cp >> 12) & 0x3F));
        out += (char)(0x80 | ((cp >> 6) & 0x3F));
        out += (char)(0x80 | (cp & 0x3F));
    }
}

static bool JsonString(const std::string& j, const char* key, std::string& out,
                       size_t from = 0, size_t to = std::string::npos) {
    size_t p = ValuePos(j, key, from, to);
    if (p == std::string::npos || p >= j.size() || j[p] != '"') {
        return false;
    }
    out.clear();
    for (p++; p < j.size();) {
        char c = j[p++];
        if (c == '"') {
            return true;
        }
        if (c != '\\') {
            out += c;
            continue;
        }
        if (p >= j.size()) {
            break;
        }
        char e = j[p++];
        switch (e) {
            case 'n': out += '\n'; break;
            case 't': out += '\t'; break;
            case 'r': out += '\r'; break;
            case 'b': out += '\b'; break;
            case 'f': out += '\f'; break;
            case 'u': {
                if (p + 4 > j.size()) {
                    return false;
                }
                unsigned cp = strtoul(j.substr(p, 4).c_str(), nullptr, 16);
                p += 4;
                if (cp >= 0xD800 && cp < 0xDC00 && p + 6 <= j.size() &&
                    j[p] == '\\' && j[p + 1] == 'u') {
                    unsigned lo =
                        strtoul(j.substr(p + 2, 4).c_str(), nullptr, 16);
                    if (lo >= 0xDC00 && lo < 0xE000) {
                        cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                        p += 6;
                    }
                }
                AppendUtf8(out, cp);
                break;
            }
            default: out += e; break;  // \" \\ \/
        }
    }
    return false;  // Cut off mid-string.
}

static bool JsonNumber(const std::string& j, const char* key, double& out,
                       size_t from = 0, size_t to = std::string::npos) {
    size_t p = ValuePos(j, key, from, to);
    if (p == std::string::npos || p >= j.size()) {
        return false;
    }
    char* end;
    out = strtod(j.c_str() + p, &end);
    return end != j.c_str() + p;
}

// Span of the object value of "key" as [begin, end). False if null/missing.
static bool JsonObject(const std::string& j, const char* key, size_t& begin,
                       size_t& end) {
    size_t p = ValuePos(j, key);
    if (p == std::string::npos || p >= j.size() || j[p] != '{') {
        return false;
    }
    int depth = 0;
    bool inStr = false;
    for (size_t i = p; i < j.size(); i++) {
        char c = j[i];
        if (inStr) {
            if (c == '\\') {
                i++;
            } else if (c == '"') {
                inStr = false;
            }
        } else if (c == '"') {
            inStr = true;
        } else if (c == '{') {
            depth++;
        } else if (c == '}' && --depth == 0) {
            begin = p;
            end = i + 1;
            return true;
        }
    }
    return false;
}

// "2026-12-09T16:30:00.123+00:00" -> Unix seconds (UTC). 0 on failure.
static long long ParseIsoUtc(const std::string& s) {
    int y, mo, d, h, mi, sec;
    if (sscanf(s.c_str(), "%d-%d-%dT%d:%d:%d", &y, &mo, &d, &h, &mi, &sec) !=
        6) {
        return 0;
    }
    SYSTEMTIME st{};
    st.wYear = (WORD)y;
    st.wMonth = (WORD)mo;
    st.wDay = (WORD)d;
    st.wHour = (WORD)h;
    st.wMinute = (WORD)mi;
    st.wSecond = (WORD)sec;
    FILETIME ft;
    if (!SystemTimeToFileTime(&st, &ft)) {
        return 0;
    }
    long long t =
        (long long)((((ULONGLONG)ft.dwHighDateTime << 32) | ft.dwLowDateTime) -
                    116444736000000000ULL) /
        10000000LL;
    // Offset: the last '+' or '-' after the time part, as +HH:MM.
    size_t tz = s.find_last_of("+-");
    if (tz != std::string::npos && tz > 18) {
        int oh = 0, om = 0;
        if (sscanf(s.c_str() + tz + 1, "%d:%d", &oh, &om) >= 1) {
            long long off = oh * 3600LL + om * 60LL;
            t += (s[tz] == '+') ? -off : off;
        }
    }
    return t;
}

static long long NowUnix() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    return (long long)((((ULONGLONG)ft.dwHighDateTime << 32) |
                        ft.dwLowDateTime) -
                       116444736000000000ULL) /
           10000000LL;
}

static std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty()) {
        return {};
    }
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr,
                                0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), w.data(), n);
    return w;
}

// "2h 14m", "14m", "<1m".
static std::wstring FormatDuration(long long seconds) {
    WCHAR buf[32];
    long long m = seconds / 60;
    if (m < 1) {
        return L"<1m";
    }
    if (m < 60) {
        swprintf_s(buf, L"%lldm", m);
    } else if (m < 48 * 60) {
        swprintf_s(buf, L"%lldh %lldm", m / 60, m % 60);
    } else {
        swprintf_s(buf, L"%lldd %lldh", m / 1440, (m % 1440) / 60);
    }
    return buf;
}

////////////////////////////////////////////////////////////////////////////////
// Session state from hook events.

enum class State { Idle = 0, Done = 1, Working = 2, Waiting = 3 };

struct Session {
    std::wstring name;
    State state = State::Idle;
    ULONGLONG lastTick = 0;
    ULONGLONG doneTick = 0;
};

static std::map<std::string, Session> g_sessions;
// "Done" badges from before this tick were seen (widget clicked).
static ULONGLONG g_doneSeenTick;

static const ULONGLONG kListDoneMs = 5ULL * 60 * 1000;

struct HookEvent {
    std::string sessionId, event, notificationType, cwd;
};

static bool ParseHookEvent(const std::string& j, HookEvent& e) {
    if (!JsonString(j, "session_id", e.sessionId) ||
        !JsonString(j, "hook_event_name", e.event)) {
        return false;
    }
    JsonString(j, "notification_type", e.notificationType);
    JsonString(j, "cwd", e.cwd);
    return true;
}

// Applies one event. Returns true if a poll should follow soon (a turn ended).
static bool ApplyHookEvent(const HookEvent& e, ULONGLONG now) {
    if (e.event == "SessionEnd") {
        g_sessions.erase(e.sessionId);
        return false;
    }
    Session& s = g_sessions[e.sessionId];
    s.lastTick = now;
    if (!e.cwd.empty()) {
        std::string cwd = e.cwd;
        while (!cwd.empty() && (cwd.back() == '\\' || cwd.back() == '/')) {
            cwd.pop_back();
        }
        size_t slash = cwd.find_last_of("\\/");
        s.name = Utf8ToWide(slash == std::string::npos ? cwd
                                                       : cwd.substr(slash + 1));
    }
    const std::string& ev = e.event;
    if (ev == "UserPromptSubmit") {
        s.state = State::Working;
    } else if (ev == "PermissionRequest" || ev == "PreToolUse") {
        // PreToolUse is only registered for AskUserQuestion / ExitPlanMode.
        s.state = State::Waiting;
    } else if (ev == "Notification") {
        const std::string& t = e.notificationType;
        if (t == "permission_prompt" || t == "elicitation_dialog" ||
            t == "elicitation_url_dialog" || t == "agent_needs_input") {
            s.state = State::Waiting;
        }
    } else if (ev == "PostToolUse") {
        if (s.state == State::Waiting || s.state == State::Idle) {
            s.state = State::Working;
        }
    } else if (ev == "Stop" || ev == "StopFailure") {
        s.state = State::Done;
        s.doneTick = now;
        return true;
    }
    return false;
}

// What the badge shows: waiting > working > unseen done > idle.
static State OverallState() {
    State best = State::Idle;
    for (auto& [id, s] : g_sessions) {
        State st = s.state;
        if (st == State::Done && s.doneTick <= g_doneSeenTick) {
            st = State::Idle;
        }
        best = (std::max)(best, st);
    }
    return best;
}

// Sessions for the panel: active ones, and ones done in the last 5 minutes.
static std::vector<const Session*> ListedSessions(ULONGLONG now) {
    std::vector<const Session*> list;
    for (auto& [id, s] : g_sessions) {
        if (s.state == State::Working || s.state == State::Waiting ||
            (s.state == State::Done && now - s.doneTick < kListDoneMs)) {
            list.push_back(&s);
        }
    }
    std::stable_sort(list.begin(), list.end(),
                     [](const Session* a, const Session* b) {
                         return a->state > b->state;
                     });
    return list;
}

// Sessions that went quiet: a crash or a closed window sends no SessionEnd.
static void ExpireSessions(ULONGLONG now) {
    const ULONGLONG kStuck = 30ULL * 60 * 1000;
    const ULONGLONG kGone = 12ULL * 60 * 60 * 1000;
    for (auto it = g_sessions.begin(); it != g_sessions.end();) {
        ULONGLONG age = now - it->second.lastTick;
        if (age > kGone) {
            it = g_sessions.erase(it);
            continue;
        }
        if (age > kStuck && (it->second.state == State::Working ||
                             it->second.state == State::Waiting)) {
            it->second.state = State::Idle;
        }
        ++it;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Usage response.

struct Usage {
    double fiveHour = -1, sevenDay = -1;  // Percent; -1 = unknown.
    long long fiveHourReset = 0, sevenDayReset = 0;
};

static bool ParseUsage(const std::string& j, Usage& u) {
    size_t b, e;
    bool any = false;
    if (JsonObject(j, "five_hour", b, e)) {
        std::string reset;
        if (JsonNumber(j, "utilization", u.fiveHour, b, e)) {
            any = true;
        }
        if (JsonString(j, "resets_at", reset, b, e)) {
            u.fiveHourReset = ParseIsoUtc(reset);
        }
    }
    if (JsonObject(j, "seven_day", b, e)) {
        std::string reset;
        if (JsonNumber(j, "utilization", u.sevenDay, b, e)) {
            any = true;
        }
        if (JsonString(j, "resets_at", reset, b, e)) {
            u.sevenDayReset = ParseIsoUtc(reset);
        }
    }
    return any;
}

#include <d2d1_1.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <windhawk_utils.h>

////////////////////////////////////////////////////////////////////////////////
// Paths and settings.

static std::wstring EnvPath(PCWSTR var, PCWSTR suffix) {
    WCHAR buf[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(var, buf, ARRAYSIZE(buf));
    if (n == 0 || n >= ARRAYSIZE(buf)) {
        return {};
    }
    return std::wstring(buf) + suffix;
}

// The folder the hooks drop events into. Empty if LOCALAPPDATA is unavailable:
// every caller must then skip the folder entirely, since an empty prefix
// would turn paths into the root of the current drive.
static std::wstring EventDir() {
    return EnvPath(L"LOCALAPPDATA", L"\\windhawk-claude-code-usage");
}

// Deletes the event files and the folder. Only *.json files are touched, so
// anything else in the folder stays, and so does the folder then.
static void RemoveEventDir(const std::wstring& dir) {
    if (dir.empty()) {
        return;
    }
    // A hook may drop a file between the delete and the remove: retry.
    for (int attempt = 0; attempt < 5; attempt++) {
        WIN32_FIND_DATAW fd;
        HANDLE find = FindFirstFileW((dir + L"\\*.json").c_str(), &fd);
        if (find != INVALID_HANDLE_VALUE) {
            do {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                    DeleteFileW((dir + L"\\" + fd.cFileName).c_str());
                }
            } while (FindNextFileW(find, &fd));
            FindClose(find);
        }
        if (RemoveDirectoryW(dir.c_str()) ||
            GetLastError() == ERROR_FILE_NOT_FOUND) {
            return;
        }
        Sleep(50);
    }
}

static std::wstring CredentialsPath() {
    std::wstring dir = EnvPath(L"CLAUDE_CONFIG_DIR", L"");
    if (dir.empty()) {
        dir = EnvPath(L"USERPROFILE", L"\\.claude");
    }
    return dir + L"\\.credentials.json";
}

// With exclusive set, a file that another process still has open for writing
// fails with ERROR_SHARING_VIOLATION instead of being read half-written.
static bool ReadFileUtf8(const std::wstring& path, std::string& out,
                         DWORD maxBytes, bool exclusive = false) {
    DWORD share = FILE_SHARE_READ | FILE_SHARE_DELETE |
                  (exclusive ? 0 : FILE_SHARE_WRITE);
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, share, nullptr,
                           OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        return false;
    }
    LARGE_INTEGER size;
    bool ok = GetFileSizeEx(h, &size) && size.QuadPart <= maxBytes;
    if (ok) {
        out.resize((size_t)size.QuadPart);
        DWORD read = 0;
        ok = size.QuadPart == 0 ||
             (ReadFile(h, out.data(), (DWORD)size.QuadPart, &read, nullptr) &&
              read == size.QuadPart);
    }
    CloseHandle(h);
    return ok;
}

static int g_pollMinutes = 5;

// StatusOnly isn't a setting: it's the widget when "Show usage" is off.
enum class WidgetStyle { RingAndPercent, RingWithNumber, PercentOnly, StatusOnly };

static struct {
    WidgetStyle style = WidgetStyle::RingAndPercent;
    bool usage = true, badge = true, animations = true, resetTimes = true,
         week = true, sessions = true;
} g_settings;

static void LoadSettings() {
    g_pollMinutes = std::clamp(Wh_GetIntSetting(L"PollMinutes"), 2, 24 * 60);
    auto style = WindhawkUtils::StringSetting::make(L"WidgetStyle");
    g_settings.style = !wcscmp(style, L"ringWithNumber")
                           ? WidgetStyle::RingWithNumber
                       : !wcscmp(style, L"percentOnly")
                           ? WidgetStyle::PercentOnly
                           : WidgetStyle::RingAndPercent;
    g_settings.usage = Wh_GetIntSetting(L"ShowUsage");
    g_settings.badge = Wh_GetIntSetting(L"ShowBadge");
    g_settings.animations = Wh_GetIntSetting(L"Animations");
    g_settings.resetTimes = Wh_GetIntSetting(L"ShowResetTimes");
    g_settings.week = Wh_GetIntSetting(L"ShowWeek");
    g_settings.sessions = Wh_GetIntSetting(L"ShowSessions");
}

////////////////////////////////////////////////////////////////////////////////
// Usage polling on a short-lived worker thread.

enum class UsageError { None, NoLogin, TokenExpired, Http, Network };

struct UsageResult {
    Usage usage;
    UsageError error = UsageError::None;
    DWORD httpStatus = 0;
    DWORD retryAfter = 0;  // Seconds, from a 429 response.
};

#define WM_APP_USAGE (WM_APP + 2)
#define WM_APP_SETTINGS (WM_APP + 3)

static HWND g_widget;
static volatile LONG g_pollBusy;
static ULONGLONG g_pollBlockedUntil;  // Backoff after HTTP 429.

static UsageError FetchUsage(Usage& u, DWORD& status, DWORD& retryAfter) {
    std::string creds;
    if (!ReadFileUtf8(CredentialsPath(), creds, 1 << 20)) {
        return UsageError::NoLogin;
    }
    size_t b, e;
    std::string token;
    double expiresAt = 0;
    bool found = JsonObject(creds, "claudeAiOauth", b, e);
    if (found) {
        // Room for the whole token up front: growing the string would free
        // buffers holding part of it without zeroing them.
        token.reserve(e - b);
        found = JsonString(creds, "accessToken", token, b, e);
    }
    if (found) {
        JsonNumber(creds, "expiresAt", expiresAt, b, e);
    }
    SecureZeroMemory(creds.data(), creds.size());
    if (!found || token.empty()) {
        return UsageError::NoLogin;
    }
    if (expiresAt > 0 && expiresAt / 1000 < (double)NowUnix()) {
        SecureZeroMemory(token.data(), token.size());
        return UsageError::TokenExpired;
    }

    // One pre-sized buffer, so no copy of the token is left unzeroed.
    std::wstring headers;
    headers.reserve(token.size() + 64);
    headers = L"Authorization: Bearer ";
    for (char c : token) {
        headers += (wchar_t)(unsigned char)c;  // The token is ASCII.
    }
    headers += L"\r\nanthropic-beta: oauth-2025-04-20\r\n";
    SecureZeroMemory(token.data(), token.size());

    UsageError result = UsageError::Network;
    HINTERNET session = WinHttpOpen(L"claude-code-usage/" WH_MOD_VERSION,
                                    WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                    WINHTTP_NO_PROXY_NAME,
                                    WINHTTP_NO_PROXY_BYPASS, 0);
    HINTERNET connect = nullptr, request = nullptr;
    if (session) {
        WinHttpSetTimeouts(session, 10000, 10000, 10000, 10000);
        connect = WinHttpConnect(session, L"api.anthropic.com",
                                 INTERNET_DEFAULT_HTTPS_PORT, 0);
    }
    if (connect) {
        request = WinHttpOpenRequest(connect, L"GET", L"/api/oauth/usage",
                                     nullptr, WINHTTP_NO_REFERER,
                                     WINHTTP_DEFAULT_ACCEPT_TYPES,
                                     WINHTTP_FLAG_SECURE);
    }
    if (request &&
        WinHttpSendRequest(request, headers.c_str(), (DWORD)headers.size(),
                           WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
        WinHttpReceiveResponse(request, nullptr)) {
        DWORD size = sizeof(status);
        WinHttpQueryHeaders(request,
                            WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                            WINHTTP_HEADER_NAME_BY_INDEX, &status, &size,
                            WINHTTP_NO_HEADER_INDEX);
        if (status == 429) {
            size = sizeof(retryAfter);
            WinHttpQueryHeaders(
                request, WINHTTP_QUERY_RETRY_AFTER | WINHTTP_QUERY_FLAG_NUMBER,
                WINHTTP_HEADER_NAME_BY_INDEX, &retryAfter, &size,
                WINHTTP_NO_HEADER_INDEX);
        }
        std::string body;
        DWORD avail;
        while (WinHttpQueryDataAvailable(request, &avail) && avail &&
               body.size() < (1 << 20)) {
            size_t old = body.size();
            body.resize(old + avail);
            DWORD read = 0;
            if (!WinHttpReadData(request, body.data() + old, avail, &read)) {
                break;
            }
            body.resize(old + read);
        }
        if (status == 401) {
            result = UsageError::TokenExpired;
        } else if (status != 200) {
            result = UsageError::Http;
        } else {
            result = ParseUsage(body, u) ? UsageError::None : UsageError::Http;
        }
    }
    SecureZeroMemory(headers.data(), headers.size() * sizeof(WCHAR));
    if (request) WinHttpCloseHandle(request);
    if (connect) WinHttpCloseHandle(connect);
    if (session) WinHttpCloseHandle(session);
    return result;
}

static DWORD WINAPI PollThread(LPVOID) {
    auto* r = new UsageResult();
    r->error = FetchUsage(r->usage, r->httpStatus, r->retryAfter);
    if (!PostMessageW(g_widget, WM_APP_USAGE, 0, (LPARAM)r)) {
        delete r;
    }
    InterlockedExchange(&g_pollBusy, 0);
    return 0;
}

static void StartPoll() {
    if (!g_settings.usage || GetTickCount64() < g_pollBlockedUntil ||
        InterlockedCompareExchange(&g_pollBusy, 1, 0) != 0) {
        return;
    }
    HANDLE t = CreateThread(nullptr, 0, PollThread, nullptr, 0, nullptr);
    if (t) {
        CloseHandle(t);
    } else {
        InterlockedExchange(&g_pollBusy, 0);
    }
}

static Usage g_usage;
static bool g_haveUsage;
static bool g_pollDone;  // At least one poll finished.
static UsageError g_usageError = UsageError::None;

// A window's percent, or -1 if unknown or that window has already reset.
static double WindowPercent(double pct, long long reset) {
    if (!g_haveUsage || pct < 0 || (reset && NowUnix() >= reset)) {
        return -1;
    }
    return (std::min)(100.0, (std::max)(0.0, pct));
}

////////////////////////////////////////////////////////////////////////////////
// Theme: Windows 11 colors for the taskbar's light/dark mode.

struct Theme {
    bool light;
    D2D1_COLOR_F text1, text2, text3, accent, caution, critical, success,
        onBadge, track, divider, hover, pressed;
    // Panel background tint over the blur, as 0xAABBGGRR. Opaque when
    // transparency effects are off.
    DWORD panelTint;
    bool transparency;
};

static D2D1_COLOR_F Rgba(BYTE r, BYTE g, BYTE b, float a = 1) {
    return D2D1::ColorF(r / 255.f, g / 255.f, b / 255.f, a);
}

static Theme GetTheme() {
    DWORD v = 0, size = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                 L"Personalize",
                 L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &size);
    Theme t;
    t.light = v != 0;
    if (t.light) {
        t.text1 = Rgba(0, 0, 0, 0.896f);
        t.text2 = Rgba(0, 0, 0, 0.606f);
        t.text3 = Rgba(0, 0, 0, 0.446f);
        t.accent = Rgba(0, 95, 184);
        t.caution = Rgba(157, 93, 0);
        t.critical = Rgba(196, 43, 28);
        t.success = Rgba(15, 123, 15);
        t.onBadge = Rgba(255, 255, 255);
        t.track = Rgba(0, 0, 0, 0.12f);
        t.divider = Rgba(0, 0, 0, 0.08f);
        t.hover = Rgba(0, 0, 0, 0.037f);
        t.pressed = Rgba(0, 0, 0, 0.024f);
    } else {
        t.text1 = Rgba(255, 255, 255);
        t.text2 = Rgba(255, 255, 255, 0.786f);
        t.text3 = Rgba(255, 255, 255, 0.545f);
        t.accent = Rgba(96, 205, 255);
        t.caution = Rgba(252, 225, 0);
        t.critical = Rgba(255, 153, 164);
        t.success = Rgba(108, 203, 95);
        t.onBadge = Rgba(0, 0, 0);
        t.track = Rgba(255, 255, 255, 0.16f);
        t.divider = Rgba(255, 255, 255, 0.0837f);
        t.hover = Rgba(255, 255, 255, 0.0605f);
        t.pressed = Rgba(255, 255, 255, 0.0419f);
    }
    // Same rules as the shell's own flyouts: neutral glass, or accent-tinted
    // glass when "Show accent color on Start and taskbar" is on.
    DWORD prevalence = 0, transparency = 1;
    size = sizeof(DWORD);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                 L"Personalize",
                 L"ColorPrevalence", RRF_RT_REG_DWORD, nullptr, &prevalence,
                 &size);
    size = sizeof(DWORD);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                 L"Personalize",
                 L"EnableTransparency", RRF_RT_REG_DWORD, nullptr,
                 &transparency, &size);
    t.transparency = transparency != 0;
    BYTE tint[3] = {0x1C, 0x1C, 0x1C};
    if (t.light) {
        tint[0] = tint[1] = tint[2] = 0xEE;
    }

    // The user's accent color, in the shade Windows uses for this mode.
    BYTE palette[32];
    DWORD psize = sizeof(palette);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\"
                     L"Accent",
                     L"AccentPalette", RRF_RT_REG_BINARY, nullptr, palette,
                     &psize) == ERROR_SUCCESS &&
        psize >= 32) {
        int i = t.light ? 4 /*Dark1*/ : 1 /*Light2*/;
        t.accent = Rgba(palette[i * 4], palette[i * 4 + 1], palette[i * 4 + 2]);
        // Accent surfaces are always dark (Dark1), so text stays light on them.
        if (prevalence && !t.light) {
            memcpy(tint, &palette[4 * 4], 3);
        }
    }
    BYTE alpha = t.transparency ? 0xD9 : 0xFF;
    t.panelTint = ((DWORD)alpha << 24) | ((DWORD)tint[2] << 16) |
                  ((DWORD)tint[1] << 8) | tint[0];
    return t;
}

static D2D1_COLOR_F UsageColor(const Theme& t, double pct, D2D1_COLOR_F normal) {
    return pct >= 90 ? t.critical : pct >= 75 ? t.caution : normal;
}

////////////////////////////////////////////////////////////////////////////////
// Direct2D helpers.

template <class T>
struct Com {
    T* p = nullptr;
    Com() = default;
    Com(const Com&) = delete;
    Com& operator=(const Com&) = delete;
    ~Com() { Reset(); }
    void Reset() {
        if (p) {
            p->Release();
            p = nullptr;
        }
    }
    T** operator&() {
        Reset();
        return &p;
    }
    T* operator->() const { return p; }
    operator T*() const { return p; }
};

static ID2D1Factory* g_d2d;
static IDWriteFactory* g_dwrite;
static ID2D1StrokeStyle* g_roundStroke;

static void DrawArc(ID2D1RenderTarget* rt, D2D1_POINT_2F c, float r,
                    float sweepDeg, ID2D1Brush* brush, float width) {
    if (sweepDeg >= 359.9f) {
        rt->DrawEllipse(D2D1::Ellipse(c, r, r), brush, width, g_roundStroke);
        return;
    }
    auto at = [&](float deg) {
        float a = (deg - 90) * 3.14159265f / 180;
        return D2D1::Point2F(c.x + r * cosf(a), c.y + r * sinf(a));
    };
    Com<ID2D1PathGeometry> geo;
    Com<ID2D1GeometrySink> sink;
    if (FAILED(g_d2d->CreatePathGeometry(&geo)) || FAILED(geo->Open(&sink))) {
        return;
    }
    sink->BeginFigure(at(0), D2D1_FIGURE_BEGIN_HOLLOW);
    sink->AddArc(D2D1::ArcSegment(
        at(sweepDeg), D2D1::SizeF(r, r), 0, D2D1_SWEEP_DIRECTION_CLOCKWISE,
        sweepDeg > 180 ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
    sink->EndFigure(D2D1_FIGURE_END_OPEN);
    sink->Close();
    rt->DrawGeometry(geo, brush, width, g_roundStroke);
}

// Usage ring: track plus an arc for pct (skipped when pct < 0).
static void DrawRing(ID2D1RenderTarget* rt, const Theme& t, D2D1_POINT_2F c,
                     float r, float width, double pct, D2D1_COLOR_F fg) {
    Com<ID2D1SolidColorBrush> track, arc;
    rt->CreateSolidColorBrush(t.track, &track);
    rt->DrawEllipse(D2D1::Ellipse(c, r, r), track, width);
    if (pct > 0) {
        rt->CreateSolidColorBrush(UsageColor(t, pct, fg), &arc);
        DrawArc(rt, c, r, (float)(std::max)(pct * 3.6, 8.0), arc, width);
    }
}

// Status badge: blue dot, amber "!", or green check.
static void DrawBadge(ID2D1RenderTarget* rt, const Theme& t, D2D1_POINT_2F c,
                      float r, State state) {
    if (state == State::Idle) {
        return;
    }
    D2D1_COLOR_F fill = state == State::Working   ? t.accent
                        : state == State::Waiting ? t.caution
                                                  : t.success;
    Com<ID2D1SolidColorBrush> brush, glyph;
    rt->CreateSolidColorBrush(fill, &brush);
    rt->FillEllipse(D2D1::Ellipse(c, r, r), brush);
    rt->CreateSolidColorBrush(t.onBadge, &glyph);
    float w = (std::max)(1.0f, r * 0.3f);
    if (state == State::Waiting) {
        rt->DrawLine({c.x, c.y - r * 0.5f}, {c.x, c.y + r * 0.08f}, glyph, w,
                     g_roundStroke);
        rt->FillEllipse(D2D1::Ellipse({c.x, c.y + r * 0.5f}, w * 0.6f, w * 0.6f),
                        glyph);
    } else if (state == State::Done) {
        rt->DrawLine({c.x - r * 0.48f, c.y + r * 0.02f},
                     {c.x - r * 0.12f, c.y + r * 0.38f}, glyph, w,
                     g_roundStroke);
        rt->DrawLine({c.x - r * 0.12f, c.y + r * 0.38f},
                     {c.x + r * 0.5f, c.y - r * 0.36f}, glyph, w, g_roundStroke);
    }
}

struct TextStyle {
    PCWSTR font;
    float size;
    DWRITE_FONT_WEIGHT weight;
};

static const TextStyle kCaption{L"Segoe UI Variable Text", 12,
                                DWRITE_FONT_WEIGHT_NORMAL};
static const TextStyle kBody{L"Segoe UI Variable Text", 14,
                             DWRITE_FONT_WEIGHT_NORMAL};
static const TextStyle kDisplay{L"Segoe UI Variable Display", 28,
                                DWRITE_FONT_WEIGHT_SEMI_BOLD};

// Draws one line of text in [x, x + maxW) and returns its width. With rt null,
// only measures. Text that doesn't fit ends in an ellipsis.
static float Text(ID2D1RenderTarget* rt, const std::wstring& s,
                  const TextStyle& st, D2D1_COLOR_F color, float x, float y,
                  float maxW, DWRITE_TEXT_ALIGNMENT align =
                                  DWRITE_TEXT_ALIGNMENT_LEADING) {
    Com<IDWriteTextFormat> fmt;
    if (FAILED(g_dwrite->CreateTextFormat(
            st.font, nullptr, st.weight, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, st.size, L"", &fmt))) {
        return 0;
    }
    fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    fmt->SetTextAlignment(align);
    Com<IDWriteInlineObject> ellipsis;
    g_dwrite->CreateEllipsisTrimmingSign(fmt, &ellipsis);
    DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    fmt->SetTrimming(&trim, ellipsis);
    Com<IDWriteTextLayout> layout;
    if (FAILED(g_dwrite->CreateTextLayout(s.c_str(), (UINT32)s.size(), fmt,
                                          maxW, st.size * 2, &layout))) {
        return 0;
    }
    DWRITE_TEXT_METRICS m{};
    layout->GetMetrics(&m);
    if (rt) {
        Com<ID2D1SolidColorBrush> brush;
        rt->CreateSolidColorBrush(color, &brush);
        rt->DrawTextLayout({x, y}, layout, brush);
    }
    return m.widthIncludingTrailingWhitespace;
}

////////////////////////////////////////////////////////////////////////////////
// Taskbar geometry.

// The primary taskbar only. Left and right taskbars aren't supported: the
// widget hides there.
struct TaskbarInfo {
    HWND taskbar = nullptr;
    HMONITOR monitor = nullptr;
    RECT rect{};       // Taskbar, physical pixels.
    LONG trayLeft = 0;  // Left edge of the tray icons.
    UINT dpi = 96;
    bool top = false;  // At the top of the screen (panel opens below).
    bool visible = false;
};

static TaskbarInfo GetTaskbarInfo() {
    TaskbarInfo info;
    info.taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!info.taskbar || !GetWindowRect(info.taskbar, &info.rect)) {
        return info;
    }
    info.dpi = GetDpiForWindow(info.taskbar);
    if (!info.dpi) {
        info.dpi = 96;
    }
    RECT tray;
    HWND notify = FindWindowExW(info.taskbar, nullptr, L"TrayNotifyWnd", nullptr);
    if (notify && GetWindowRect(notify, &tray) && tray.left > info.rect.left) {
        info.trayLeft = tray.left;
    } else {
        info.trayLeft = info.rect.right - MulDiv(300, info.dpi, 96);
    }
    info.monitor = MonitorFromWindow(info.taskbar, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(info.monitor, &mi);
    int w = info.rect.right - info.rect.left;
    int h = info.rect.bottom - info.rect.top;
    info.top = info.rect.top - mi.rcMonitor.top <
               mi.rcMonitor.bottom - info.rect.bottom;
    // An auto-hidden taskbar slides off its monitor: show the widget only
    // while most of the taskbar is on screen.
    int onScreen = (std::min)(info.rect.bottom, mi.rcMonitor.bottom) -
                   (std::max)(info.rect.top, mi.rcMonitor.top);
    info.visible = IsWindowVisible(info.taskbar) && w > h && h > 8 &&
                   onScreen > h / 2;
    return info;
}

// A fullscreen window on the taskbar's monitor. One on another monitor
// doesn't hide the widget.
static bool FullscreenAppInFront(HMONITOR taskbarMonitor) {
    HWND fg = GetForegroundWindow();
    if (!fg) {
        return false;
    }
    WCHAR cls[64];
    GetClassNameW(fg, cls, ARRAYSIZE(cls));
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") ||
        !wcscmp(cls, L"Shell_TrayWnd")) {
        return false;
    }
    RECT r;
    MONITORINFO mi{sizeof(mi)};
    HMONITOR mon = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
    if (mon != taskbarMonitor || !GetWindowRect(fg, &r) ||
        !GetMonitorInfoW(mon, &mi)) {
        return false;
    }
    return r.left <= mi.rcMonitor.left && r.top <= mi.rcMonitor.top &&
           r.right >= mi.rcMonitor.right && r.bottom >= mi.rcMonitor.bottom;
}

////////////////////////////////////////////////////////////////////////////////
// Taskbar widget: a layered window drawn with Direct2D into a DIB.

static bool g_hover, g_pressed, g_widgetShown;
static RECT g_widgetRect;
static HWND g_flyout;
static ULONGLONG g_flyoutClosedTick;

////////////////////////////////////////////////////////////////////////////////
// Motion. Animations run a 10 ms timer only while they play. With Windows'
// "Animation effects" off, movement is dropped and fades get short.

static const UINT_PTR kWidgetAnimTimer = 5, kFlyoutAnimTimer = 7;

static bool MotionEnabled() {
    if (!g_settings.animations) {
        return false;
    }
    BOOL on = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &on, 0);
    return on;
}

static float Progress(ULONGLONG start, ULONGLONG now, float durationMs) {
    return (std::min)(1.0f, (float)(now - start) / durationMs);
}

// Strong ease-out for things entering or leaving.
static float EaseOut(float t) {
    return 1 - powf(1 - t, 4);
}

// Ease-in-out for a value moving in place.
static float EaseInOut(float t) {
    return t < 0.5f ? 8 * t * t * t * t : 1 - powf(-2 * t + 2, 4) / 2;
}

// Widget: the ring glides to a new percent; the hover plate fades.
static double g_ringFrom = -1, g_ringTo = -1;
static ULONGLONG g_ringStart;
static float g_plateFrom, g_plateTo;
static ULONGLONG g_plateStart;

static void RenderWidget() {
    if (!g_widget) {
        return;
    }
    TaskbarInfo tb = GetTaskbarInfo();
    if (!tb.taskbar || !tb.visible || FullscreenAppInFront(tb.monitor)) {
        KillTimer(g_widget, kWidgetAnimTimer);
        if (g_widgetShown) {
            ShowWindow(g_widget, SW_HIDE);
            g_widgetShown = false;
        }
        return;
    }

    Theme t = GetTheme();
    float scale = tb.dpi / 96.0f;
    float tbH = (tb.rect.bottom - tb.rect.top) / scale;
    double pct = WindowPercent(g_usage.fiveHour, g_usage.fiveHourReset);

    ULONGLONG now = GetTickCount64();
    bool motion = MotionEnabled(), animating = false;
    auto ringAt = [&]() {
        if (g_ringTo < 0 || !motion) {
            return g_ringTo;
        }
        float p = Progress(g_ringStart, now, 300);
        animating |= p < 1;
        double from = (std::max)(0.0, g_ringFrom);  // First value fills from 0.
        return from + (g_ringTo - from) * EaseInOut(p);
    };
    if (pct != g_ringTo) {
        g_ringFrom = ringAt();
        g_ringTo = pct;
        g_ringStart = now;
    }
    double ringPct = ringAt();

    float plateTarget = (g_hover || g_pressed || g_flyout) ? 1.0f : 0.0f;
    auto plateAt = [&]() {
        float p = motion ? Progress(g_plateStart, now, 100) : 1;
        animating |= p < 1;
        return g_plateFrom + (g_plateTo - g_plateFrom) * p;
    };
    if (plateTarget != g_plateTo) {
        g_plateFrom = plateAt();
        g_plateTo = plateTarget;
        g_plateStart = now;
    }
    float plate = plateAt();
    if (animating) {
        SetTimer(g_widget, kWidgetAnimTimer, 10, nullptr);
    } else {
        KillTimer(g_widget, kWidgetAnimTimer);
    }

    // Without usage, the widget shows only the session status.
    WidgetStyle style =
        g_settings.usage ? g_settings.style : WidgetStyle::StatusOnly;
    State state = (g_settings.badge || style == WidgetStyle::StatusOnly)
                      ? OverallState()
                      : State::Idle;
    // Inside the ring there is no room for the % sign.
    std::wstring label;
    if (pct >= 0) {
        WCHAR buf[16];
        swprintf_s(buf, style == WidgetStyle::RingWithNumber ? L"%.0f" : L"%.0f%%",
                   pct);
        label = buf;
    } else {
        label = L"\x2014";
    }

    // Layout in DIPs.
    const float padX = 8, gap = 6, dotR = 3.5f;
    const float ring = style == WidgetStyle::RingWithNumber ? 24 : 16;
    float h = (std::min)(40.0f, (std::max)(24.0f, tbH - 8));
    float textW = Text(nullptr, label, kCaption, t.text1, 0, 0, 200);
    float w;
    switch (style) {
        case WidgetStyle::RingAndPercent:
            w = padX + ring + gap + ceilf(textW) + padX;
            break;
        case WidgetStyle::RingWithNumber:
        case WidgetStyle::StatusOnly:
            w = padX + ring + padX;
            break;
        case WidgetStyle::PercentOnly:
            w = padX + (state != State::Idle ? 2 * dotR + gap : 0) +
                ceilf(textW) + padX;
            break;
    }
    int pw = (int)ceilf(w * scale), ph = (int)ceilf(h * scale);
    int x = tb.trayLeft - MulDiv(4, tb.dpi, 96) - pw;
    int y = tb.rect.top + ((tb.rect.bottom - tb.rect.top) - ph) / 2;

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = pw;
    bi.bmiHeader.biHeight = -ph;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits;
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    HBITMAP dib = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ old = SelectObject(mem, dib);

    Com<ID2D1DCRenderTarget> rt;
    D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_PREMULTIPLIED),
        (float)tb.dpi, (float)tb.dpi);
    RECT bind{0, 0, pw, ph};
    if (dib && SUCCEEDED(g_d2d->CreateDCRenderTarget(&props, &rt)) &&
        SUCCEEDED(rt->BindDC(mem, &bind))) {
        rt->BeginDraw();
        rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        // Alpha must not be 0, or clicks fall through to the taskbar.
        rt->Clear(D2D1::ColorF(0, 0, 0, 1 / 255.f));
        if (plate > 0) {
            Com<ID2D1SolidColorBrush> brush;
            rt->CreateSolidColorBrush(g_pressed ? t.pressed : t.hover, &brush);
            brush->SetOpacity(plate);
            rt->FillRoundedRectangle(
                D2D1::RoundedRect(D2D1::RectF(0, 0, w, h), 4, 4), brush);
        }
        // Badge on the ring, with a transparent gap cut around it like
        // Windows badges.
        auto ringBadge = [&](D2D1_POINT_2F bc, float br) {
            if (state == State::Idle) {
                return;
            }
            Com<ID2D1DeviceContext> dc;
            if (SUCCEEDED(rt->QueryInterface(__uuidof(ID2D1DeviceContext),
                                             (void**)&dc))) {
                Com<ID2D1SolidColorBrush> clear;
                dc->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 1 / 255.f),
                                          &clear);
                dc->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_COPY);
                dc->FillEllipse(D2D1::Ellipse(bc, br + 1.5f, br + 1.5f), clear);
                dc->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_SOURCE_OVER);
            }
            DrawBadge(rt, t, bc, br, state);
        };
        float lineH = kCaption.size * 1.33f;
        float ty = (h - lineH) / 2;
        D2D1_POINT_2F c{padX + ring / 2, h / 2};
        switch (style) {
            case WidgetStyle::RingAndPercent:
                DrawRing(rt, t, c, ring / 2 - 1, 2, ringPct, t.text1);
                ringBadge({c.x + 5, c.y + 5}, 4);
                Text(rt, label, kCaption, t.text1, padX + ring + gap, ty,
                     textW + 2);
                break;
            case WidgetStyle::RingWithNumber: {
                DrawRing(rt, t, c, ring / 2 - 1, 2, ringPct, t.text1);
                static const TextStyle kInRing{L"Segoe UI Variable Text", 10,
                                               DWRITE_FONT_WEIGHT_SEMI_BOLD};
                Text(rt, label, kInRing, t.text1, c.x - ring / 2,
                     c.y - kInRing.size * 1.33f / 2, ring,
                     DWRITE_TEXT_ALIGNMENT_CENTER);
                ringBadge({c.x + ring * 0.36f, c.y + ring * 0.36f}, 4);
                break;
            }
            case WidgetStyle::StatusOnly:
                if (state == State::Idle) {
                    DrawRing(rt, t, c, ring / 2 - 1, 2, -1, t.text1);
                } else {
                    DrawBadge(rt, t, c, ring / 2 - 1, state);
                }
                break;
            case WidgetStyle::PercentOnly: {
                float tx = padX;
                if (state != State::Idle) {
                    DrawBadge(rt, t, {padX + dotR, h / 2}, dotR, state);
                    tx += 2 * dotR + gap;
                }
                Text(rt, label, kCaption,
                     pct >= 0 ? UsageColor(t, pct, t.text1) : t.text1, tx, ty,
                     textW + 2);
                break;
            }
        }
        rt->EndDraw();

        POINT src{0, 0}, dst{x, y};
        SIZE size{pw, ph};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(g_widget, screen, &dst, &size, mem, &src, 0, &blend,
                            ULW_ALPHA);
        g_widgetRect = {x, y, x + pw, y + ph};
        if (!g_widgetShown) {
            ShowWindow(g_widget, SW_SHOWNOACTIVATE);
            g_widgetShown = true;
        }
        SetWindowPos(g_widget, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }

    SelectObject(mem, old);
    if (dib) DeleteObject(dib);
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
}

////////////////////////////////////////////////////////////////////////////////
// Usage panel: an acrylic flyout above the widget, created only while open.

// Reset in WM_DESTROY; no_destroy keeps exit from releasing it on another
// thread if the UI thread was cut short.
[[clang::no_destroy]] static Com<ID2D1HwndRenderTarget> g_flyoutRt;
static const float kFlyoutW = 272, kPad = 14;

static std::wstring FormatLocalTime(long long unixTime) {
    unixTime += 30;  // Nearest minute: the server sends times like 20:59:59.
    ULONGLONG ft = (ULONGLONG)unixTime * 10000000ULL + 116444736000000000ULL;
    FILETIME f{(DWORD)ft, (DWORD)(ft >> 32)};
    SYSTEMTIME utc, local;
    FileTimeToSystemTime(&f, &utc);
    SystemTimeToTzSpecificLocalTime(nullptr, &utc, &local);
    static const PCWSTR days[] = {L"Sun", L"Mon", L"Tue", L"Wed",
                                  L"Thu", L"Fri", L"Sat"};
    WCHAR buf[32];
    swprintf_s(buf, L"%s %02d:%02d", days[local.wDayOfWeek % 7], local.wHour,
               local.wMinute);
    return buf;
}

// Panel animation state. g_barFill grows from 0 to 1 as the panel opens.
static ULONGLONG g_flyStart;
static bool g_flyClosing;
static RECT g_flyFinal;
static bool g_flyBelow;
static float g_barFill = 1;

static void Bar(ID2D1RenderTarget* rt, const Theme& t, float x, float y,
                float w, float h, double pct) {
    if (!rt) {
        return;
    }
    Com<ID2D1SolidColorBrush> track, fill;
    rt->CreateSolidColorBrush(t.track, &track);
    rt->FillRoundedRectangle(
        D2D1::RoundedRect(D2D1::RectF(x, y, x + w, y + h), h / 2, h / 2), track);
    if (pct > 0 && g_barFill > 0.02f) {
        float fw = (std::max)(h, (float)(w * pct / 100) * g_barFill);
        rt->CreateSolidColorBrush(UsageColor(t, pct, t.accent), &fill);
        rt->FillRoundedRectangle(
            D2D1::RoundedRect(D2D1::RectF(x, y, x + fw, y + h), h / 2, h / 2),
            fill);
    }
}

// The usage part of the panel: 5-hour and weekly bars, and why numbers may
// be missing. Returns the new y.
static float LayoutUsage(ID2D1RenderTarget* rt, const Theme& t, float y) {
    const float inner = kFlyoutW - 2 * kPad;
    long long now = NowUnix();

    // 5-hour window: label, big number, reset countdown, bar.
    double five = WindowPercent(g_usage.fiveHour, g_usage.fiveHourReset);
    Text(rt, L"5-hour limit", kCaption, t.text2, kPad, y, inner);
    if (g_settings.resetTimes && five >= 0 && g_usage.fiveHourReset > now) {
        Text(rt, L"Resets in " + FormatDuration(g_usage.fiveHourReset - now),
             kCaption, t.text2, kPad, y, inner, DWRITE_TEXT_ALIGNMENT_TRAILING);
    }
    y += 16;
    WCHAR buf[64];
    if (five >= 0) {
        swprintf_s(buf, L"%.0f%%", five);
    } else {
        wcscpy_s(buf, L"\x2014");
    }
    Text(rt, buf, kDisplay, five >= 0 ? t.text1 : t.text3, kPad - 1, y, inner);
    y += 40;
    Bar(rt, t, kPad, y, inner, 4, five);
    y += 4;

    // Week: one quiet line and a thin bar.
    if (g_settings.week) {
        y += 14;
        double week = WindowPercent(g_usage.sevenDay, g_usage.sevenDayReset);
        float lx = kPad + Text(rt, L"Week  ", kCaption, t.text2, kPad, y, inner);
        if (week >= 0) {
            swprintf_s(buf, L"%.0f%%", week);
        } else {
            wcscpy_s(buf, L"\x2014");
        }
        Text(rt, buf, kCaption, t.text1, lx, y, inner);
        if (g_settings.resetTimes && week >= 0 && g_usage.sevenDayReset > now) {
            Text(rt, L"Resets " + FormatLocalTime(g_usage.sevenDayReset),
                 kCaption, t.text3, kPad, y, inner,
                 DWRITE_TEXT_ALIGNMENT_TRAILING);
        }
        y += 18;
        Bar(rt, t, kPad, y, inner, 3, week);
        y += 3;
    }

    // Why the numbers may be missing or old.
    PCWSTR note = nullptr;
    switch (g_usageError) {
        case UsageError::TokenExpired:
            note = L"Login is stale. Run claude in a terminal once.";
            break;
        case UsageError::NoLogin:
            note = L"Not signed in to Claude Code.";
            break;
        case UsageError::Http:
        case UsageError::Network:
            note = L"Usage unavailable right now.";
            break;
        case UsageError::None:
            if (!g_pollDone) {
                note = L"Checking usage\x2026";
            }
            break;
    }
    std::wstring backoff;
    ULONGLONG tick = GetTickCount64();
    if (tick < g_pollBlockedUntil) {
        backoff = L"Rate limited. Retrying " +
                  FormatLocalTime(NowUnix() +
                                  (long long)(g_pollBlockedUntil - tick) / 1000) +
                  L".";
        note = backoff.c_str();
    }
    if (note) {
        y += 10;
        Text(rt, note, kCaption,
             g_usageError == UsageError::None ? t.text3 : t.caution, kPad, y,
             inner);
        y += 16;
    }

    return y;
}

// Lays out the panel and draws it when rt is set. Returns the height in DIPs.
static float LayoutFlyout(ID2D1RenderTarget* rt, const Theme& t) {
    const float inner = kFlyoutW - 2 * kPad;
    float y = kPad;
    if (g_settings.usage) {
        y = LayoutUsage(rt, t, y);
        if (!g_settings.sessions) {
            return y + kPad;
        }
        // Divider between usage and sessions.
        y += 12;
        if (rt) {
            Com<ID2D1SolidColorBrush> div;
            rt->CreateSolidColorBrush(t.divider, &div);
            rt->FillRectangle(D2D1::RectF(0, y, kFlyoutW, y + 1), div);
        }
        y += 1 + 10;
    }

    // Sessions.
    Text(rt, L"Sessions", kCaption, t.text2, kPad, y, inner);
    y += 20;
    auto list = ListedSessions(GetTickCount64());
    if (list.empty()) {
        Text(rt, L"No active sessions", kCaption, t.text3, kPad, y, inner);
        y += 18;
    }
    static const PCWSTR names[] = {L"Idle", L"Done", L"Working",
                                   L"Waiting for you"};
    for (const Session* s : list) {
        if (rt) {
            DrawBadge(rt, t, {kPad + 5, y + 9}, 5, s->state);
        }
        float stateW = Text(nullptr, names[(int)s->state], kCaption, t.text2, 0,
                            0, inner);
        Text(rt, s->name.empty() ? L"Session" : s->name, kBody, t.text1,
             kPad + 18, y, inner - 18 - stateW - 10);
        Text(rt, names[(int)s->state], kCaption,
             s->state == State::Waiting ? t.caution : t.text2, kPad, y + 1,
             inner, DWRITE_TEXT_ALIGNMENT_TRAILING);
        y += 24;
    }
    return y + kPad - 6;
}

static void CloseFlyout() {
    if (g_flyout) {
        PostMessageW(g_flyout, WM_CLOSE, 0, 0);
    }
}

static void ApplyFlyoutFrame();

static void PlaceFlyout() {
    if (!g_flyout) {
        return;
    }
    UINT dpi = GetDpiForWindow(g_flyout);
    float scale = dpi / 96.0f;
    Theme t = GetTheme();
    int pw = (int)ceilf(kFlyoutW * scale);
    int ph = (int)ceilf(LayoutFlyout(nullptr, t) * scale);
    TaskbarInfo tb = GetTaskbarInfo();
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromRect(&g_widgetRect, MONITOR_DEFAULTTONEAREST),
                    &mi);
    int margin = MulDiv(12, dpi, 96);
    int x = (std::min)(g_widgetRect.right, mi.rcWork.right - margin) - pw;
    x = (std::max)(x, (int)mi.rcWork.left + margin);
    g_flyBelow = tb.taskbar && tb.top;
    if (g_flyBelow) {  // Top taskbar: open below it.
        int top = tb.rect.bottom + margin;
        g_flyFinal = {x, top, x + pw, top + ph};
    } else {
        int bottom = (tb.taskbar ? tb.rect.top : mi.rcWork.bottom) - margin;
        g_flyFinal = {x, bottom - ph, x + pw, bottom};
    }
    if (g_flyoutRt) {
        g_flyoutRt->Resize(D2D1::SizeU(pw, ph));
    }
    ApplyFlyoutFrame();
    InvalidateRect(g_flyout, nullptr, FALSE);
}

// One frame of the open/close animation: like the Windows flyouts, the panel
// rises 16 px and fades in (250 ms), and sinks 8 px and fades out (167 ms).
static void ApplyFlyoutFrame() {
    ULONGLONG now = GetTickCount64();
    bool motion = MotionEnabled();
    // Animations setting off: instant. Windows' animation effects off: a
    // short fade with no movement.
    float dur = !g_settings.animations ? 1
                : !motion              ? 120
                : g_flyClosing         ? 167
                                       : 250;
    float e = EaseOut(Progress(g_flyStart, now, dur));
    float scale = GetDpiForWindow(g_flyout) / 96.0f;
    // Negative = toward the taskbar: it opens from there and closes into it.
    float rise = motion ? (g_flyClosing ? -e * 8 : -(1 - e) * 16) : 0;
    if (g_flyBelow) {
        rise = -rise;  // Away from a top taskbar instead.
    }
    float alpha = g_flyClosing ? 1 - e : e;
    SetWindowPos(g_flyout, HWND_TOPMOST, g_flyFinal.left,
                 g_flyFinal.top - (int)lroundf(rise * scale),
                 g_flyFinal.right - g_flyFinal.left,
                 g_flyFinal.bottom - g_flyFinal.top, SWP_NOACTIVATE);
    SetLayeredWindowAttributes(g_flyout, 0, (BYTE)lroundf(alpha * 255),
                               LWA_ALPHA);

    float fill = (motion && !g_flyClosing)
                     ? EaseOut(Progress(g_flyStart, now, 300))
                     : 1;
    if (fill != g_barFill) {
        g_barFill = fill;
        InvalidateRect(g_flyout, nullptr, FALSE);
    }
    bool done = (float)(now - g_flyStart) >= (std::max)(dur, motion ? 300.f : 0.f);
    if (g_flyClosing && (float)(now - g_flyStart) >= dur) {
        DestroyWindow(g_flyout);
    } else if (done) {
        KillTimer(g_flyout, kFlyoutAnimTimer);
    }
}

static void PaintFlyout() {
    PAINTSTRUCT ps;
    BeginPaint(g_flyout, &ps);
    RECT rc;
    GetClientRect(g_flyout, &rc);
    UINT dpi = GetDpiForWindow(g_flyout);
    if (!g_flyoutRt) {
        auto props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED),
            (float)dpi, (float)dpi);
        g_d2d->CreateHwndRenderTarget(
            props,
            D2D1::HwndRenderTargetProperties(
                g_flyout, D2D1::SizeU(rc.right, rc.bottom)),
            &g_flyoutRt);
    }
    if (g_flyoutRt) {
        g_flyoutRt->SetDpi((float)dpi, (float)dpi);
        g_flyoutRt->BeginDraw();
        g_flyoutRt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        g_flyoutRt->Clear(D2D1::ColorF(0, 0, 0, 0));  // Acrylic shows through.
        LayoutFlyout(g_flyoutRt, GetTheme());
        if (g_flyoutRt->EndDraw() == D2DERR_RECREATE_TARGET) {
            g_flyoutRt.Reset();
        }
    }
    EndPaint(g_flyout, &ps);
}

static LRESULT CALLBACK FlyoutProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE) {
                CloseFlyout();
            }
            return 0;
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE) {
                CloseFlyout();
            }
            return 0;
        case WM_CLOSE:  // Play the closing animation, then destroy.
            if (!g_flyClosing) {
                g_flyClosing = true;
                g_flyStart = GetTickCount64();
                SetTimer(hwnd, kFlyoutAnimTimer, 10, nullptr);
            }
            return 0;
        case WM_TIMER:
            if (wp == kFlyoutAnimTimer) {
                ApplyFlyoutFrame();
            } else if (!g_flyClosing) {
                PlaceFlyout();  // Countdown, and done sessions leaving the list.
            }
            return 0;
        case WM_PAINT:
            PaintFlyout();
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_DPICHANGED:
            g_flyoutRt.Reset();
            PlaceFlyout();
            return 0;
        case WM_DESTROY:
            g_flyoutRt.Reset();
            g_flyout = nullptr;
            g_flyClosing = false;
            g_flyoutClosedTick = GetTickCount64();
            RenderWidget();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static void OpenFlyout() {
    if (g_flyout) {
        return;
    }
    Theme t = GetTheme();
    g_flyout = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_LAYERED,
        L"ClaudeCodeUsageFlyout", L"Claude Code usage", WS_POPUP, 0, 0, 1, 1,
        g_widget, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!g_flyout) {
        return;
    }
    g_flyClosing = false;
    g_flyStart = GetTickCount64();
    g_barFill = 0;
    SetLayeredWindowAttributes(g_flyout, 0, 0, LWA_ALPHA);
    BOOL dark = !t.light;
    DwmSetWindowAttribute(g_flyout, 20 /*DWMWA_USE_IMMERSIVE_DARK_MODE*/, &dark,
                          sizeof(dark));
    int corner = 2;  // DWMWCP_ROUND
    DwmSetWindowAttribute(g_flyout, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/,
                          &corner, sizeof(corner));
    // The shell's flyout blur. Unlike DWMWA_SYSTEMBACKDROP_TYPE it doesn't
    // turn gray when the window isn't focused, and it takes a tint color.
    struct AccentPolicy {
        int state, flags;
        DWORD color;
        int animationId;
    };
    struct CompositionData {
        int attribute;
        void* data;
        SIZE_T size;
    };
    using SetWindowCompositionAttribute_t =
        BOOL(WINAPI*)(HWND, CompositionData*);
    auto swca = (SetWindowCompositionAttribute_t)GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute");
    AccentPolicy accent{t.transparency ? 4 /*ACRYLICBLURBEHIND*/
                                       : 1 /*GRADIENT*/,
                        2, t.panelTint, 0};
    CompositionData cd{19 /*WCA_ACCENT_POLICY*/, &accent, sizeof(accent)};
    if (!swca || !swca(g_flyout, &cd)) {
        Wh_Log(L"SetWindowCompositionAttribute failed");
    }
    MARGINS m{-1, -1, -1, -1};
    DwmExtendFrameIntoClientArea(g_flyout, &m);
    PlaceFlyout();
    ShowWindow(g_flyout, SW_SHOW);
    SetForegroundWindow(g_flyout);
    SetTimer(g_flyout, 1, 30 * 1000, nullptr);
    SetTimer(g_flyout, kFlyoutAnimTimer, 10, nullptr);
    RenderWidget();
}

static void RefreshUi() {
    RenderWidget();
    if (g_flyout) {
        PlaceFlyout();
    }
}

////////////////////////////////////////////////////////////////////////////////
// Widget input and context menu.

// Native menus follow the app theme; match them to the taskbar instead.
static void ApplyMenuTheme() {
    HMODULE ux = GetModuleHandleW(L"uxtheme.dll");
    if (!ux) {
        ux = LoadLibraryExW(L"uxtheme.dll", nullptr,
                            LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!ux) {
        return;
    }
    using SetPreferredAppMode_t = int(WINAPI*)(int);
    using FlushMenuThemes_t = void(WINAPI*)();
    auto setMode =
        (SetPreferredAppMode_t)GetProcAddress(ux, MAKEINTRESOURCEA(135));
    auto flush = (FlushMenuThemes_t)GetProcAddress(ux, MAKEINTRESOURCEA(136));
    if (setMode) {
        setMode(GetTheme().light ? 3 /*ForceLight*/ : 2 /*ForceDark*/);
    }
    if (flush) {
        flush();
    }
}

static void ClearFinished() {
    for (auto it = g_sessions.begin(); it != g_sessions.end();) {
        if (it->second.state == State::Done) {
            it = g_sessions.erase(it);
        } else {
            ++it;
        }
    }
    RefreshUi();
}

static void ShowMenu() {
    HMENU menu = CreatePopupMenu();
    AppendMenuW(menu, MF_STRING | (g_settings.usage ? 0 : MF_GRAYED), 1,
                L"Refresh usage");
    AppendMenuW(menu, MF_STRING, 2, L"Clear finished sessions");
    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(g_widget);
    UINT cmd = TrackPopupMenu(
        menu, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_BOTTOMALIGN | TPM_NONOTIFY,
        pt.x, pt.y, 0, g_widget, nullptr);
    PostMessageW(g_widget, WM_NULL, 0, 0);
    DestroyMenu(menu);
    if (cmd == 1) {
        StartPoll();
    } else if (cmd == 2) {
        ClearFinished();
    }
}

////////////////////////////////////////////////////////////////////////////////
// Event folder.

static void ScanEvents(bool startup) {
    std::wstring dir = EventDir();
    if (dir.empty()) {
        return;
    }
    WIN32_FIND_DATAW fd;
    HANDLE find = FindFirstFileW((dir + L"\\*.json").c_str(), &fd);
    if (find == INVALID_HANDLE_VALUE) {
        return;
    }
    struct Item {
        std::wstring name;
        ULONGLONG size, ageMs;
    };
    std::vector<Item> items;
    FILETIME nowFt;
    GetSystemTimeAsFileTime(&nowFt);
    ULONGLONG now = ((ULONGLONG)nowFt.dwHighDateTime << 32) | nowFt.dwLowDateTime;
    do {
        ULONGLONG t = ((ULONGLONG)fd.ftLastWriteTime.dwHighDateTime << 32) |
                      fd.ftLastWriteTime.dwLowDateTime;
        items.push_back({fd.cFileName,
                         ((ULONGLONG)fd.nFileSizeHigh << 32) | fd.nFileSizeLow,
                         now > t ? (now - t) / 10000 : 0});
    } while (FindNextFileW(find, &fd));
    FindClose(find);

    // Names start with microseconds since 1970, so name order is event order.
    std::sort(items.begin(), items.end(),
              [](const Item& a, const Item& b) { return a.name < b.name; });

    bool pollSoon = false;
    ULONGLONG tick = GetTickCount64();
    for (const Item& it : items) {
        std::wstring path = dir + L"\\" + it.name;
        bool old = it.ageMs > (startup ? 12ULL * 3600 * 1000 : 60ULL * 1000);
        if (it.size == 0 && !old) {
            continue;  // Still being written; the write wakes us again.
        }
        std::string json;
        if (!old) {
            if (!ReadFileUtf8(path, json, 64 * 1024, /*exclusive=*/true)) {
                if (GetLastError() == ERROR_SHARING_VIOLATION) {
                    // The hook is still writing it: look again shortly.
                    SetTimer(g_widget, 4, 200, nullptr);
                    break;  // Keep event order: later files wait too.
                }
            } else {
                HookEvent e;
                if (ParseHookEvent(json, e)) {
                    pollSoon |= ApplyHookEvent(e, tick);
                }
            }
        }
        DeleteFileW(path.c_str());
    }
    if (pollSoon) {
        // One usage refresh a minute after a turn ends, not one per turn.
        SetTimer(g_widget, 2, 60 * 1000, nullptr);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Taskbar tracking: follow moves of the taskbar and tray, stay above the
// taskbar when it is activated, hide for fullscreen apps.

static HWINEVENTHOOK g_fgHook, g_moveHook;
static UINT g_taskbarCreatedMsg;

static void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                                  LONG idObject, LONG, DWORD, DWORD) {
    if (!g_widget || hwnd == g_widget) {
        return;
    }
    if (event == EVENT_OBJECT_LOCATIONCHANGE) {
        if (idObject != OBJID_WINDOW || !hwnd) {
            return;
        }
        WCHAR cls[32];
        GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
        if (wcscmp(cls, L"Shell_TrayWnd") && wcscmp(cls, L"TrayNotifyWnd")) {
            return;
        }
    } else if (g_flyout) {
        // Another app came to the front: close the panel, even if Windows
        // never let it take focus (then it gets no WM_ACTIVATE).
        CloseFlyout();
    }
    // Coalesce bursts (taskbar animations) into one redraw.
    SetTimer(g_widget, 3, 50, nullptr);
}

static void HookTaskbar() {
    if (g_moveHook) {
        UnhookWinEvent(g_moveHook);
        g_moveHook = nullptr;
    }
    DWORD pid = 0;
    HWND tb = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (tb) {
        GetWindowThreadProcessId(tb, &pid);
    }
    if (pid) {
        g_moveHook = SetWinEventHook(
            EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
            WinEventProc, pid, 0, WINEVENT_OUTOFCONTEXT);
    }
    if (!g_fgHook) {
        g_fgHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND,
                                   EVENT_SYSTEM_FOREGROUND, nullptr,
                                   WinEventProc, 0, 0,
                                   WINEVENT_OUTOFCONTEXT |
                                       WINEVENT_SKIPOWNPROCESS);
    }
}

static void UnhookTaskbar() {
    if (g_moveHook) UnhookWinEvent(g_moveHook);
    if (g_fgHook) UnhookWinEvent(g_fgHook);
    g_moveHook = g_fgHook = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Widget window.

static LRESULT CALLBACK WidgetProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == g_taskbarCreatedMsg && g_taskbarCreatedMsg) {
        HookTaskbar();  // Explorer restarted.
        RenderWidget();
        return 0;
    }
    switch (msg) {
        case WM_MOUSEMOVE:
            if (!g_hover) {
                g_hover = true;
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                RenderWidget();
            }
            return 0;
        case WM_MOUSELEAVE:
            g_hover = g_pressed = false;
            RenderWidget();
            return 0;
        case WM_LBUTTONDOWN:
            g_pressed = true;
            RenderWidget();
            return 0;
        case WM_LBUTTONUP:
            if (g_pressed) {
                g_pressed = false;
                g_doneSeenTick = GetTickCount64();
                // A click that just closed the panel should not reopen it.
                if (!g_flyout && GetTickCount64() - g_flyoutClosedTick > 300) {
                    OpenFlyout();
                } else {
                    CloseFlyout();
                }
                RenderWidget();
            }
            return 0;
        case WM_RBUTTONUP:
            ShowMenu();
            return 0;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_APP_USAGE: {
            auto* r = (UsageResult*)lp;
            g_usageError = r->error;
            g_pollDone = true;
            if (r->error == UsageError::None) {
                g_usage = r->usage;
                g_haveUsage = true;
            }
            if (r->error == UsageError::Http) {
                Wh_Log(L"Usage request failed, HTTP %u", r->httpStatus);
            }
            if (r->httpStatus == 429) {
                // Rate limited: wait as long as the server asks, at least
                // 15 minutes.
                g_pollBlockedUntil =
                    GetTickCount64() +
                    (std::max)(15ULL * 60, (ULONGLONG)r->retryAfter) * 1000;
            }
            delete r;
            RefreshUi();
            return 0;
        }

        case WM_APP_SETTINGS: {
            bool hadUsage = g_settings.usage;
            LoadSettings();
            SetTimer(hwnd, 1, g_pollMinutes * 60 * 1000, nullptr);
            if (g_settings.usage && !hadUsage) {
                StartPoll();
            }
            RefreshUi();
            return 0;
        }

        case WM_TIMER:
            if (wp == kWidgetAnimTimer) {
                RenderWidget();
                return 0;
            }
            if (wp == 4) {  // An event file was still being written.
                KillTimer(hwnd, 4);
                ScanEvents(false);
                RefreshUi();
                return 0;
            }
            if (wp == 3) {  // Taskbar moved or foreground changed.
                KillTimer(hwnd, 3);
                RenderWidget();
                return 0;
            }
            if (wp == 2) {
                KillTimer(hwnd, 2);
            }
            ExpireSessions(GetTickCount64());
            StartPoll();
            RefreshUi();
            return 0;

        case WM_SETTINGCHANGE:
            if (lp && (!wcscmp((PCWSTR)lp, L"ImmersiveColorSet") ||
                       !wcscmp((PCWSTR)lp, L"TraySettings"))) {
                ApplyMenuTheme();
                if (g_flyout) {
                    CloseFlyout();
                }
                RenderWidget();
            }
            return 0;

        case WM_DWMCOLORIZATIONCOLORCHANGED:
        case WM_DISPLAYCHANGE:
            SetTimer(hwnd, 3, 200, nullptr);
            return 0;

        case WM_ENDSESSION:
            if (wp) {  // Sign-out or shutdown: no uninit follows.
                RemoveEventDir(EventDir());
            }
            return 0;

        case WM_POWERBROADCAST:
            if (wp == PBT_APMRESUMEAUTOMATIC) {
                StartPoll();
            }
            return TRUE;

        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            CloseFlyout();
            UnhookTaskbar();
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static HANDLE g_thread;
static HANDLE g_readyEvent;

static DWORD WINAPI UiThread(LPVOID) {
    HINSTANCE inst = GetModuleHandleW(nullptr);

    D2D1_FACTORY_OPTIONS opts{};
    D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory),
                      &opts, (void**)&g_d2d);
    DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                        (IUnknown**)&g_dwrite);
    if (g_d2d) {
        g_d2d->CreateStrokeStyle(
            D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND,
                                        D2D1_CAP_STYLE_ROUND,
                                        D2D1_CAP_STYLE_ROUND,
                                        D2D1_LINE_JOIN_ROUND),
            nullptr, 0, &g_roundStroke);
    }

    WNDCLASSW wc{};
    wc.lpfnWndProc = WidgetProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = L"ClaudeCodeUsageWidget";
    RegisterClassW(&wc);
    WNDCLASSW fc{};
    fc.lpfnWndProc = FlyoutProc;
    fc.hInstance = inst;
    fc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    fc.lpszClassName = L"ClaudeCodeUsageFlyout";
    RegisterClassW(&fc);
    g_taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");

    if (g_d2d && g_dwrite) {
        g_widget = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
            wc.lpszClassName, L"Claude Code usage", WS_POPUP, 0, 0, 0, 0,
            nullptr, nullptr, inst, nullptr);
    }
    SetEvent(g_readyEvent);
    if (!g_widget) {
        Wh_Log(L"Startup failed: %u", GetLastError());
        if (g_roundStroke) g_roundStroke->Release();
        if (g_dwrite) g_dwrite->Release();
        if (g_d2d) g_d2d->Release();
        return 1;
    }
    // If the tool process runs elevated (portable Windhawk started as admin),
    // let Explorer's TaskbarCreated broadcast through to this window.
    ChangeWindowMessageFilterEx(g_widget, g_taskbarCreatedMsg, MSGFLT_ALLOW,
                                nullptr);

    std::wstring dir = EventDir();
    HANDLE change = nullptr;
    if (dir.empty()) {
        Wh_Log(L"LOCALAPPDATA unavailable, session status disabled");
    } else {
        CreateDirectoryW(dir.c_str(), nullptr);
        change = FindFirstChangeNotificationW(
            dir.c_str(), FALSE,
            FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE);
        if (change == INVALID_HANDLE_VALUE) {
            Wh_Log(L"Cannot watch %s: %u", dir.c_str(), GetLastError());
            change = nullptr;
        }
    }

    ApplyMenuTheme();
    HookTaskbar();
    ScanEvents(true);
    RenderWidget();
    SetTimer(g_widget, 1, g_pollMinutes * 60 * 1000, nullptr);
    StartPoll();

    MSG msg;
    for (;;) {
        DWORD r = MsgWaitForMultipleObjects(change ? 1 : 0, &change, FALSE,
                                            INFINITE, QS_ALLINPUT);
        if (change && r == WAIT_OBJECT_0) {
            FindNextChangeNotification(change);
            ScanEvents(false);
            RefreshUi();
            continue;
        }
        bool quit = false;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (quit) {
            break;
        }
    }

    if (change) {
        FindCloseChangeNotification(change);
    }
    // Remove the event folder, so hooks that are still installed write
    // nothing while the mod is off (they never create the folder).
    RemoveEventDir(dir);
    g_widget = nullptr;
    if (g_roundStroke) g_roundStroke->Release();
    g_dwrite->Release();
    g_d2d->Release();
    return 0;
}

BOOL WhTool_ModInit() {
    LoadSettings();
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    if (!g_thread) {
        return FALSE;
    }
    WaitForSingleObject(g_readyEvent, 5000);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (g_widget) {
        PostMessageW(g_widget, WM_APP_SETTINGS, 0, 0);
    }
}

void WhTool_ModUninit() {
    if (g_widget) {
        PostMessageW(g_widget, WM_CLOSE, 0, 0);
    }
    if (g_thread) {
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
    }
}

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

