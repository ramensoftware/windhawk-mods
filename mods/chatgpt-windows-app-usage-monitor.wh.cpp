// ==WindhawkMod==
// @id              chatgpt-windows-app-usage-monitor
// @name            ChatGPT Windows App Usage monitor
// @description     Replaces the ChatGPT tray icon with weekly usage remaining. Hover for the reset countdown and the last successful check when offline.
// @version         0.6
// @author          hyobd
// @github          https://github.com/hyobd
// @include         ChatGPT.exe
// @architecture    x86-64
// @compilerOptions -luser32 -lgdi32 -lshell32 -lcomctl32 -lruntimeobject -lwindowsapp -lshcore
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# ChatGPT Windows App Usage monitor

![ChatGPT's tray icon before and after replacement, with normal and failed refresh tooltips](https://raw.githubusercontent.com/hyobd/windhawk-mods/chatgpt-usage-monitor-media/chatgpt-windows-app-usage-monitor-v0.6.png)

**98** in the Windows tray means 98% of the weekly Codex allowance remains.
Hover to see **98% <6d7h**. The reset is due within six days and seven hours.
Partial hours round up. Switch off **Hide U and R labels and separator in
tooltip** for **U: 98% | R: <6d7h**.

## Setup

- Enable the tray icon in ChatGPT. If Windows hides it, check the tray
  overflow menu. The mod replaces the existing icon while enabled. It
  preserves ChatGPT's clicks and context menu and never adds a second icon.
- Closing the window can leave ChatGPT running in the tray. When ChatGPT
  removes its icon on exit, the number disappears too. Disable the mod
  while ChatGPT is running to restore the app's icon and tooltip.
- Designed for Windows 11 and 64-bit `ChatGPT.exe`. The mod does not
  load into `Codex.exe` processes. It works entirely in the tray and
  never inspects the conversation window, captures screen pixels or
  invokes Windows UI Automation.
- The number uses the digit shapes from
  [System Tray BreakTimer](https://windhawk.net/mods/system-tray-breaktimer).
  The number and tooltip default to `#71AEFF` on independent transparent
  backgrounds. The illustration uses a solid dark background for contrast.
  For a light taskbar, try darker text or a solid background. Windhawk 2.0
  has color pickers. Earlier versions accept `#RRGGBB` values.
- The rounded tooltip scales to the tray monitor. If custom hover handling
  is unavailable, Windows shows the same information in its standard tooltip.

## When the numbers change

The mod checks at startup or when enabled, then on local clock boundaries.
Windhawk 2.0 shows a slider. In older versions, the number field accepts
either a preset number or actual minutes.

| Preset | Minutes | Scheduled checks |
| --- | --- | --- |
| 1 | 15 | On the hour and at 15, 30 and 45 minutes past |
| 2 | 30 | On the hour and half hour |
| 3 | 60 | On the hour (default) |
| 4 | 120 | At midnight and every even hour |

Changing settings and hovering do not request new usage data. After sleep
or a clock change, a new time slot triggers one catch-up check. The reset
countdown updates locally between checks. An early or paid reset appears on
the next successful read. Credits alone do not change the percentage.
The mod never buys or redeems credits.

- **?** means there is no usable reading yet. The tooltip shows **? ?**
  or **U:? R:?**. Later refreshes keep the previous reading visible.
- A **~** above the number indicates a failed refresh. The digits keep
  their original size. The tooltip shows the last known percentage with
  a **~**, the remaining time and the last successful update in local time.
  The next scheduled check tries again.
- A passed reset deadline, a reported account change, a sign-in rejection
  or a reply without a current seven-day allowance clears the reading.
  The mod never assumes a fresh 100% balance. Readings stay in memory only.

## Network and shared sign-in

Each check briefly starts the app's bundled Codex server over private
standard input and output. The mod identifies itself as
`windhawk_usage_monitor` and requests
[`account/rateLimits/read`](https://developers.openai.com/codex/app-server/).
The server normally contacts `chatgpt.com` at `/backend-api/wham/usage`
using its signed-in account. The request can include authentication,
account and client identifiers. Some managed accounts use `gov.chatgpt.com`.
The mod uses the weekly percentage and reset time. It sends no conversations.

The helper may share its sign-in with other Codex sessions. Its account
can differ from the visible profile. Codex may renew the session through
`auth.openai.com`. A conflicting renewal could require signing in again.
Provider settings and helper startup behavior can change which services
are contacted. The mod does not read credential files or force a renewal.
Checks run one at a time. The helper closes after use. There is no separate
network switch. Disable the mod to stop its checks.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- updateIntervalPreset: 3
  $name: Update interval preset
  $description: 1 = 15 min, 2 = 30 min, 3 = 60 min (default), 4 = 120 min. In a number field you may also enter 15, 30, 60 or 120.
  #! $min: 1
  #! $max: 4
  #! $format: slider
- hideLabels: true
  $name: Hide U and R labels and separator in tooltip
  $description: 'Show 98% <6d7h instead of U: 98% | R: <6d7h.'
- trayTextColor: "#71AEFF"
  $name: Tray percentage text color
  #! $format: colorRgb
- overlayTransparent: true
  $name: Transparent tray percentage background
- trayBackgroundColor: "#FFFFFF"
  $name: Tray percentage background color
  #! $format: colorRgb
  #! $showIf: {overlayTransparent: false}
- tooltipTextColor: "#71AEFF"
  $name: Tooltip text color
  $description: Applies to the usage, reset countdown and last update time.
  #! $format: colorRgb
- tooltipTransparent: true
  $name: Transparent tooltip background
- tooltipBackgroundColor: "#FFFFFF"
  $name: Tooltip background color
  #! $format: colorRgb
  #! $showIf: {tooltipTransparent: false}
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <commctrl.h>
#include <shellapi.h>
#include <roapi.h>
#include <shellscalingapi.h>
#include <winrt/Windows.Data.Json.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <cstring>
#include <new>
#include <string>
#include <string_view>

namespace {
using namespace winrt::Windows::Data::Json;

struct Settings {
    bool overlayTransparent, tooltipTransparent;
    COLORREF overlayText, overlayBackground, tooltipText, tooltipBackground;
    int intervalMinutes = 60;
    bool compact = true;
};

constexpr int IntervalMinutes(int preset) {
    constexpr int minutes[] = {15, 30, 60, 120};
    for (int m : minutes) if (preset == m) return m;
    return preset >= 1 && preset <= 4 ? minutes[preset - 1] : 60;
}

constexpr UINT WM_TRAY_CHANGED = WM_APP + 1;
constexpr UINT WM_TRAY_HOVER = WM_APP + 2;
constexpr UINT WM_SETTINGS = WM_APP + 3;
enum Timer { T_UPDATE = 1, T_READ, T_HOVER, T_COUNTDOWN };
std::atomic<HWND> g_worker{};
HANDLE g_thread, g_stop;
Settings g_settings{};
int g_left = -1;
bool g_stale = false;
wchar_t g_tooltip[96] = L"? ?";

COLORREF Color(PCWSTR key, COLORREF fallback) {
    auto value = WindhawkUtils::StringSetting::make(key);
    PCWSTR s = value.get();
    COLORREF result = fallback;
    if (*s == L'#' && wcslen(s) == 7 &&
        wcsspn(s + 1, L"0123456789abcdefABCDEF") == 6) {
        unsigned long n = wcstoul(s + 1, nullptr, 16);
        result = RGB(n >> 16, n >> 8, n);
    }
    return result;
}

Settings ReadSettings() {
    constexpr COLORREF blue = RGB(113, 174, 255), white = RGB(255, 255, 255);
    return {
        Wh_GetIntSetting(L"overlayTransparent") != 0,
        Wh_GetIntSetting(L"tooltipTransparent") != 0,
        Color(L"trayTextColor", blue),
        Color(L"trayBackgroundColor", white),
        Color(L"tooltipTextColor", blue),
        Color(L"tooltipBackgroundColor", white),
        IntervalMinutes(Wh_GetIntSetting(L"updateIntervalPreset")),
        Wh_GetIntSetting(L"hideLabels") != 0
    };
}

namespace tray {
void Update();
}

// Only a real seven-day account window is eligible. A reset credit, model
// allowance or the short-term usage bucket must never stand in for it.
struct Weekly {
    int left = -1;
    int64_t reset = 0;
    int64_t checked = 0;
    bool stale = false;
};
Weekly g_weekly;

int64_t Now() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    return ((int64_t(ft.dwHighDateTime) << 32) | ft.dwLowDateTime)
               / 10000000 - 11644473600LL;
}

// WinRT's typed GetNamed* defaults cover missing properties only. Check
// explicit JSON nulls too, so an empty primary cannot hide a weekly secondary.
JsonObject JsonChild(const JsonObject& obj, PCWSTR key) {
    if (!obj) return nullptr;
    auto value = obj.GetNamedValue(key, nullptr);
    return value && value.ValueType() == JsonValueType::Object
               ? value.GetObject() : JsonObject{nullptr};
}

double JsonNumber(const JsonObject& obj, PCWSTR key, double fallback) {
    auto value = obj.GetNamedValue(key, nullptr);
    return value && value.ValueType() == JsonValueType::Number
               ? value.GetNumber() : fallback;
}

winrt::hstring JsonText(const JsonObject& obj, PCWSTR key) {
    auto value = obj.GetNamedValue(key, nullptr);
    return value && value.ValueType() == JsonValueType::String
               ? value.GetString() : winrt::hstring{};
}

Weekly ReadWeekly(const JsonObject& result, int64_t now) {
    auto byId = JsonChild(result, L"rateLimitsByLimitId");
    auto quota = JsonChild(byId, L"codex");
    if (!quota) {
        quota = JsonChild(result, L"rateLimits");
        if (!quota) return {};
        auto id = JsonText(quota, L"limitId");
        if (!id.empty() && id != L"codex") return {};
        if (id.empty()) {
            auto name = JsonText(quota, L"limitName");
            if (!name.empty() && name != L"codex" && name != L"Codex") return {};
        }
    }
    for (auto key : {L"primary", L"secondary"}) {
        auto window = JsonChild(quota, key);
        if (!window || JsonNumber(window, L"windowDurationMins", 0) != 10080)
            continue;
        double used = JsonNumber(window, L"usedPercent", -1);
        double reset = JsonNumber(window, L"resetsAt", 0);
        if (std::isfinite(used) && used >= 0 && reset > now &&
            reset < 100000000000.0) {
            return {int(std::round(std::max(0.0, 100.0 - used))), int64_t(reset)};
        }
    }
    return {};
}

void Format(Weekly q, int64_t now) {
    wchar_t status[64];
    g_left = q.reset > now ? q.left : -1;
    g_stale = g_left >= 0 && q.stale;
    if (g_left < 0) {
        wcscpy_s(status, g_settings.compact ? L"? ?" : L"U:? R:?");
    } else {
        int64_t hours = (q.reset - now + 3599) / 3600;
        auto pattern = g_settings.compact ? L"%ls%d%% <%lldd%lldh"
                                          : L"U: %ls%d%% | R: <%lldd%lldh";
        swprintf_s(status, pattern, g_stale ? L"~" : L"", g_left, hours / 24, hours % 24);
    }
    wcscpy_s(g_tooltip, status);
    if (g_stale && q.checked > 0) {
        ULARGE_INTEGER ticks{};
        ticks.QuadPart = (q.checked + 11644473600LL) * 10000000ULL;
        FILETIME ft{ticks.LowPart, ticks.HighPart};
        SYSTEMTIME utc{}, local{};
        if (FileTimeToSystemTime(&ft, &utc) &&
            SystemTimeToTzSpecificLocalTime(nullptr, &utc, &local)) {
            swprintf_s(g_tooltip, L"%ls   Last updated %04u-%02u-%02u %02u:%02u",
                       status, local.wYear, local.wMonth, local.wDay, local.wHour, local.wMinute);
        }
    }
}

struct UpdateTime {
    int64_t slot;
    UINT delayMs;
};

// Every preset divides a day evenly. Measuring from local midnight anchors
// 120 minutes to even hours and avoids drift from request duration.
constexpr UpdateTime NextUpdate(SYSTEMTIME time, int minutes) {
    int minute = time.wHour * 60 + time.wMinute;
    int elapsed = minute % minutes;
    int64_t date = (int64_t(time.wYear) * 13 + time.wMonth) * 32 + time.wDay;
    return {date * 1440 + minute - elapsed,
            UINT((minutes - elapsed) * 60000 - time.wSecond * 1000 - time.wMilliseconds)};
}

int64_t ArmUpdate() {
    SYSTEMTIME local;
    GetLocalTime(&local);
    auto next = NextUpdate(local, g_settings.intervalMinutes);
    if (!SetTimer(g_worker.load(), T_UPDATE, next.delayMs, nullptr))
        Wh_Log(L"Could not schedule the next usage check");
    return next.slot;
}

// Update the displayed ceiling locally when it changes, even on the
// two-hour schedule. This timer never starts the app server.
void Publish(Weekly q) {
    int64_t now = Now();
    HWND w = g_worker.load();
    KillTimer(w, T_COUNTDOWN);
    g_weekly = q.left >= 0 && q.reset > now ? q : Weekly{};
    Format(g_weekly, now);
    if (g_left >= 0) {
        UINT seconds = UINT((q.reset - now - 1) % 3600 + 1);
        SetTimer(w, T_COUNTDOWN, seconds * 1000, nullptr);
    }
    tray::Update();
}

namespace usage {
struct Handle {
    HANDLE value = nullptr;
    Handle() = default;
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
    void close() {
        if (value && value != INVALID_HANDLE_VALUE) CloseHandle(value);
        value = nullptr;
    }
    ~Handle() { close(); }
};

std::wstring ServerPath() {
    wchar_t path[4096];
    DWORD n = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!n || n >= ARRAYSIZE(path)) return {};
    auto slash = wcsrchr(path, L'\\');
    if (!slash) return {};
    *slash = 0;
    // Resolve only the program shipped beside this desktop app. Never search
    // PATH or the working directory, and don't run in the CLI itself.
    std::wstring file = std::wstring(path) + L"\\resources\\codex.exe";
    DWORD attributes = GetFileAttributesW(file.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES ||
        (attributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT))) return {};
    return file;
}

// The app server wraps HTTP failures in JSON-RPC errors. Treat ambiguous
// account or authorization errors as invalidation. Never log response data.
bool TemporaryError(const JsonObject& error) {
    if (!error) return false;
    auto code = JsonNumber(error, L"code", 0);
    auto message = JsonText(error, L"message");
    auto contains = [&](PCWSTR term) {
        return !message.empty() &&
               FindStringOrdinal(FIND_FROMSTART, message.c_str(), int(message.size()),
                                 term, -1, TRUE) >= 0;
    };
    if (code == 401 || code == 403 || code == -32600 || code == -32602) return false;
    for (auto term : {L"401", L"403", L"unauthorized", L"forbidden", L"authentication",
                      L"not logged in", L"login", L"sign in", L"sign-in", L"signed out",
                      L"token", L"no snapshots", L"not authenticated", L"invalidated",
                      L"not authorized", L"account changed"}) {
        if (contains(term)) return false;
    }
    return code == -32603 || code == 429 || (code >= 500 && code <= 599) ||
           contains(L"timeout") || contains(L"timed out") || contains(L"network") ||
           contains(L"connection") || contains(L"offline");
}

// This object lives on the worker stack. Read only while a request is in
// flight. No resident child, script interpreter, socket, or polling at idle.
class Request {
    Handle process, input, output;
    std::string buffer;
    ULONGLONG deadline = 0;
    bool initialized = false;
    bool deferred = false;

    bool Send(std::string_view s) {
        DWORD done = 0;
        return WriteFile(input.value, s.data(), DWORD(s.size()), &done, nullptr) &&
               done == s.size();
    }

    bool Launch(const std::wstring& file) {
        if (file.empty()) return false;
        std::wstring cmd = L"\"" + file + L"\" app-server --listen stdio://";
        std::wstring dir = file.substr(0, file.find_last_of(L'\\'));
        Handle childIn, childOut, nullDevice;
        SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
        if (!CreatePipe(&childIn.value, &input.value, &sa, 4096) ||
            !SetHandleInformation(input.value, HANDLE_FLAG_INHERIT, 0) ||
            !CreatePipe(&output.value, &childOut.value, &sa, 4096) ||
            !SetHandleInformation(output.value, HANDLE_FLAG_INHERIT, 0)) return false;

        nullDevice.value = CreateFileW(L"NUL", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                       &sa, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (nullDevice.value == INVALID_HANDLE_VALUE) return false;
        STARTUPINFOEXW si{};
        si.StartupInfo.cb = sizeof(si);
        si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
        si.StartupInfo.hStdInput = childIn.value;
        si.StartupInfo.hStdOutput = childOut.value;
        si.StartupInfo.hStdError = nullDevice.value;
        HANDLE inherit[] = {childIn.value, childOut.value, nullDevice.value};
        SIZE_T bytes = 0;
        InitializeProcThreadAttributeList(nullptr, 1, 0, &bytes);
        if (!bytes) return false;
        auto list = static_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(
            HeapAlloc(GetProcessHeap(), 0, bytes));
        if (!list) return false;
        PROCESS_INFORMATION pi{};
        if (InitializeProcThreadAttributeList(list, 1, 0, &bytes)) {
            si.lpAttributeList = list;
            if (UpdateProcThreadAttribute(list, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
                                          inherit, sizeof(inherit), nullptr, nullptr)) {
                if (CreateProcessW(file.c_str(), cmd.data(), nullptr, nullptr, TRUE,
                                   CREATE_NO_WINDOW | EXTENDED_STARTUPINFO_PRESENT,
                                   nullptr, dir.c_str(), &si.StartupInfo, &pi)) {
                    CloseHandle(pi.hThread);
                    process.value = pi.hProcess;
                }
            }
            DeleteProcThreadAttributeList(list);
        }
        HeapFree(GetProcessHeap(), 0, list);
        return process.value != nullptr;
    }

    // A transport failure says nothing about the balance. An explicit
    // sign-out or a successful reply without a weekly allowance invalidates it.
    void Finish(Weekly q, bool retryable = false) {
        input.close(); // EOF asks the private stdio server to exit.
        output.close();
        std::string{}.swap(buffer);
        if (retryable && g_weekly.left >= 0 && g_weekly.reset > Now()) {
            q = g_weekly;
            q.stale = true;
        } else if (q.left >= 0) {
            q.checked = Now();
        } else {
            Wh_Log(L"No current weekly allowance returned by the app server");
        }
        Publish(q);
        if (deferred) {
            deferred = false;
            PostMessageW(g_worker.load(), WM_TIMER, T_UPDATE, 0);
        }
        if (process.value) {
            deadline = GetTickCount64() + 3000;
            if (!SetTimer(g_worker.load(), T_READ, 200, nullptr)) Close();
        } else {
            KillTimer(g_worker.load(), T_READ);
        }
    }

    void Message(std::string_view line) {
        JsonObject msg{nullptr};
        // Use a local factory reference. The static TryParse projection
        // caches a WinRT object beyond this worker's COM apartment lifetime.
        auto json = winrt::try_get_activation_factory<JsonObject, IJsonObjectStatics>();
        if (!json) {
            Wh_Log(L"Cannot initialize the JSON reader");
            Finish({}, true);
            return;
        }
        if (!json.TryParse(winrt::to_hstring(line), msg)) return;
        if (JsonText(msg, L"method") == L"account/updated") {
            // A change of account also invalidates a cached balance.
            if (g_left >= 0) Publish({});
            return;
        }
        auto id = JsonNumber(msg, L"id", -1);
        if (id != (initialized ? 2 : 1)) return;
        auto result = JsonChild(msg, L"result");
        if (!result) {
            Wh_Log(L"App server rejected the usage request or initialization");
            Finish({}, TemporaryError(JsonChild(msg, L"error")));
        } else if (!initialized) {
            initialized = true;
            if (!Send(R"({"method":"initialized","params":{}})" "\n"
                      R"({"id":2,"method":"account/rateLimits/read","params":{"excludeResetCreditDetails":true}})" "\n"))
                Finish({}, true);
        } else {
            Finish(ReadWeekly(result, Now()));
        }
    }

public:
    // A new clock boundary may arrive while the previous request is in
    // flight. Recheck the current slot once after the pending read ends.
    bool DeferIfBusy() {
        if (!input.value) return false;
        deferred = true;
        return true;
    }

    void Close() {
        KillTimer(g_worker.load(), T_READ);
        input.close();
        output.close();
        if (process.value) {
            if (WaitForSingleObject(process.value, 350) == WAIT_TIMEOUT)
                TerminateProcess(process.value, ERROR_TIMEOUT);
            process.close();
        }
        buffer.clear();
    }

    void Begin(const std::wstring& path) try {
        if (input.value) return;
        if (process.value) Close();
        if (g_left >= 0 && g_weekly.reset <= Now()) Publish({});
        initialized = false;
        deadline = GetTickCount64() + 25000;
        if (!Launch(path) ||
            !Send(R"({"method":"initialize","id":1,"params":{"clientInfo":{"name":"windhawk_usage_monitor","version":"0.6","title":"ChatGPT Windows App Usage monitor"}}})" "\n") ||
            !SetTimer(g_worker.load(), T_READ, 100, nullptr)) {
            Wh_Log(L"Could not start the bundled app server");
            Finish({}, true);
        }
    } catch (const std::bad_alloc&) {
        Wh_Log(L"Insufficient memory starting usage check");
        Finish({}, true);
    }

    void Poll() try {
        if (!input.value) {
            if (!process.value || WaitForSingleObject(process.value, 0) == WAIT_OBJECT_0 ||
                GetTickCount64() >= deadline) Close();
            return;
        }
        if (GetTickCount64() >= deadline) {
            Wh_Log(L"Usage request timed out");
            Finish({}, true);
            return;
        }
        char chunk[4096];
        DWORD available, n;
        // Bound per-dispatch work as well as the size of any one JSON line.
        for (int i = 0; i < 16 && input.value; ++i) {
            if (!PeekNamedPipe(output.value, nullptr, 0, nullptr, &available, nullptr)) {
                Finish({}, true);
                return;
            }
            if (!available) break;
            if (!ReadFile(output.value, chunk, std::min<DWORD>(available, sizeof(chunk)),
                          &n, nullptr) || !n || buffer.size() + n > 512 * 1024) {
                Finish({}, true);
                return;
            }
            buffer.append(chunk, n);
            while (input.value) {
                auto pos = buffer.find('\n');
                if (pos == std::string::npos) break;
                std::string line = buffer.substr(0, pos);
                buffer.erase(0, pos + 1);
                Message(line);
            }
        }
    } catch (const winrt::hresult_error&) {
        Wh_Log(L"Unexpected response from the bundled app server");
        Finish({}, true);
    } catch (const std::bad_alloc&) {
        // Covers pipe buffering, line extraction and WinRT string conversions.
        Wh_Log(L"Insufficient memory reading usage");
        Finish({}, true);
    }
};
}  // namespace usage

constexpr wchar_t kClass[] = L"Windhawk.Usage." WH_MOD_ID L"." WH_MOD_VERSION;
HINSTANCE g_module;
HWND g_tip;
HFONT g_font;
int g_fontSize;

// Draw the glyph mask in grayscale, then convert to premultiplied BGRA.
// A transparent pixel has zero alpha, even in the spaces between letters.
DWORD Pixel(COLORREF fg, COLORREF bg, unsigned coverage, bool transparent) {
    unsigned back = transparent ? 0 : 255 - coverage;
    auto blend = [=](int f, int b) {
        return (f * coverage + b * back + 127) / 255;
    };
    return ((coverage + back) << 24) |
           (blend(GetRValue(fg), GetRValue(bg)) << 16) |
           (blend(GetGValue(fg), GetGValue(bg)) << 8) |
           blend(GetBValue(fg), GetBValue(bg));
}

bool RenderTip(RECT r) {
    int w = r.right - r.left, h = r.bottom - r.top;
    if (w <= 0 || h <= 0 || w > 4096 || h > 512) return false;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    HDC mem = CreateCompatibleDC(nullptr);
    if (!mem) return false;
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(mem, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = false;
    if (dib && bits) {
        auto old = SelectObject(mem, dib);
        auto pixels = static_cast<DWORD*>(bits);
        std::fill_n(pixels, w * h, 0u);
        auto oldFont = SelectObject(mem, g_font);
        SetBkMode(mem, TRANSPARENT);
        SetTextColor(mem, RGB(255, 255, 255));
        RECT local{0, 0, w, h};
        DrawTextW(mem, g_tooltip, -1, &local,
                  DT_NOPREFIX | DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        GdiFlush();
        SelectObject(mem, oldFont);
        for (int i = 0; i < w * h; ++i) {
            pixels[i] = Pixel(g_settings.tooltipText, g_settings.tooltipBackground,
                              pixels[i] & 255, g_settings.tooltipTransparent);
        }
        POINT pos{r.left, r.top}, origin{};
        SIZE size{w, h};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        ok = UpdateLayeredWindow(g_tip, nullptr, &pos, &size, mem, &origin,
                                 0, &blend, ULW_ALPHA) != FALSE;
        SelectObject(mem, old);
    }
    if (dib) DeleteObject(dib);
    DeleteDC(mem);
    return ok;
}

void HideTip() {
    if (g_tip && IsWindowVisible(g_tip)) ShowWindow(g_tip, SW_HIDE);
}

// Only the worker owns and updates this unowned tooltip.
void ShowTip(RECT anchor) {
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    HMONITOR monitor = MonitorFromRect(&anchor, MONITOR_DEFAULTTONEAREST);
    if (!GetMonitorInfoW(monitor, &info)) return;
    UINT dpi = 0, dpiY = 0;
    if (FAILED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpi, &dpiY)) || !dpi)
        dpi = GetDpiForSystem();

    int px = MulDiv(14, dpi, 96);
    if (!g_font || g_fontSize != px) {
        if (g_font) DeleteObject(g_font);
        g_fontSize = px;
        g_font = CreateFontW(-px, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    }
    if (!g_font) return;
    HDC dc = GetDC(nullptr);
    if (!dc) return;
    auto old = SelectObject(dc, g_font);
    SIZE extent{};
    GetTextExtentPoint32W(dc, g_tooltip, int(wcslen(g_tooltip)), &extent);
    SelectObject(dc, old);
    ReleaseDC(nullptr, dc);
    const RECT& area = info.rcWork;
    int pad = MulDiv(10, dpi, 96);
    int w = std::min<int>(extent.cx + 2 * pad, area.right - area.left);
    int h = MulDiv(32, dpi, 96);
    if (w <= 0 || h <= 0 || area.bottom - area.top < h) return;
    int x = std::clamp<int>((anchor.left + anchor.right - w) / 2, area.left, area.right - w);
    int y = anchor.top - h - pad;
    if (y < area.top) y = anchor.bottom + pad;
    y = std::clamp<int>(y, area.top, area.bottom - h);
    if (!g_tip) {
        g_tip = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED |
                                WS_EX_TRANSPARENT, kClass, L"", WS_POPUP,
                                0, 0, 1, 1, nullptr, nullptr, g_module, nullptr);
        if (!g_tip) return;
    }
    int diameter = MulDiv(16, dpi, 96);
    HRGN clip = CreateRoundRectRgn(0, 0, w + 1, h + 1, diameter, diameter);
    if (clip && !SetWindowRgn(g_tip, clip, FALSE)) DeleteObject(clip);
    if (!RenderTip({x, y, x + w, y + h})) {
        HideTip();
        return;
    }
    SetWindowPos(g_tip, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOSIZE | SWP_NOMOVE);
}

namespace tray {

// Observe the app's icon. Keep a private copy since the app may free its
// HICON immediately after Shell_NotifyIconW returns. Never change callbacks.
decltype(&Shell_NotifyIconW) original;
SRWLOCK lock = SRWLOCK_INIT;
NOTIFYICONDATAW saved{};
bool stopping, queued;
std::atomic<bool> hovering{};
HWND subclassed;
bool decorated;
RECT hoverRect;
UINT renderedDpi;

void NotifyWorker(UINT message) {
    if (HWND worker = g_worker.load()) {
        PostMessageW(worker, message, 0, 0);
    }
}

// Only the worker reads settings. The hook snapshots the rendered icon
// and tip under lock so an app update never has to flash the original first.
HICON currentIcon;
wchar_t currentTip[128]{};
unsigned revision;

void Cache(HICON icon, PCWSTR tip = L"") {
    if (currentIcon) DestroyIcon(currentIcon);
    currentIcon = icon;
    wcscpy_s(currentTip, tip);
    ++revision;
}

void ClearSaved() {
    if (saved.hIcon) DestroyIcon(saved.hIcon);
    saved = {};
}

bool Matches(const NOTIFYICONDATAW& data) {
    if (!saved.hWnd || data.hWnd != saved.hWnd || data.uID != saved.uID)
        return false;
    return !(saved.uFlags & data.uFlags & NIF_GUID) ||
           (data.cbSize >= NOTIFYICONDATAW_V3_SIZE &&
            IsEqualGUID(data.guidItem, saved.guidItem));
}

BOOL WINAPI Observe(DWORD action, PNOTIFYICONDATAW icon) {
    if (!icon || icon->cbSize < NOTIFYICONDATAW_V1_SIZE ||
        (action != NIM_ADD && action != NIM_MODIFY &&
         action != NIM_DELETE && action != NIM_SETVERSION)) {
        return original(action, icon);
    }

    DWORD previous = GetLastError();
    DWORD pid = 0;
    GetWindowThreadProcessId(icon->hWnd, &pid);
    if (pid != GetCurrentProcessId()) {
        SetLastError(previous);
        return original(action, icon);
    }

    bool update = action == NIM_ADD || action == NIM_MODIFY;
    bool hasIcon = update && (icon->uFlags & NIF_ICON);
    bool hasTip = update && (icon->uFlags & NIF_TIP);
    bool candidate = update && (icon->uFlags & (NIF_MESSAGE | NIF_ICON)) &&
                     !(icon->uFlags & NIF_INFO);
    size_t tipLength = icon->cbSize >= NOTIFYICONDATAW_V2_SIZE ? 128 : 64;
    NOTIFYICONDATAW local{};
    HICON base = hasIcon && icon->hIcon ? CopyIcon(icon->hIcon) : nullptr;
    bool changed = false;
    unsigned stamp = 0;
    if ((hasIcon || hasTip) && (!hasIcon || base) && icon->cbSize <= sizeof(local)) {
        AcquireSRWLockShared(&lock);
        if (!stopping && currentIcon && Matches(*icon)) {
            memcpy(&local, icon, icon->cbSize);
            if (hasIcon) local.hIcon = CopyIcon(currentIcon);
            if (!hasIcon || local.hIcon) {
                if (hasTip) {
                    local.uFlags &= ~NIF_SHOWTIP;
                    wcsncpy_s(local.szTip, currentTip, tipLength - 1);
                    if (currentTip[0]) local.uFlags |= NIF_SHOWTIP;
                }
                changed = true;
                stamp = revision;
            }
        }
        ReleaseSRWLockShared(&lock);
    }

    SetLastError(previous);
    BOOL ok = original(action, changed ? &local : icon);
    DWORD error = GetLastError();
    if (changed && hasIcon) DestroyIcon(local.hIcon);
    bool notify = false;
    bool restore = false;
    if (ok) {
        AcquireSRWLockExclusive(&lock);
        bool match = Matches(*icon);
        bool callbackChanged = update && (icon->uFlags & NIF_MESSAGE) &&
                               icon->uCallbackMessage != saved.uCallbackMessage;
        // Disable may have overtaken this call while the shell was busy.
        restore = changed && !currentIcon && (stopping || match);
        if (!stopping && (match || (!saved.hWnd && candidate))) {
            if (action == NIM_DELETE) {
                ClearSaved();
                Cache(nullptr);
            } else if (action == NIM_SETVERSION) {
                if (icon->cbSize >= NOTIFYICONDATAW_V2_SIZE)
                    saved.uVersion = icon->uVersion;
            } else {
                if (action == NIM_ADD) {
                    ClearSaved();
                    // On a new icon the initial tip is known, even if empty.
                    // A late NIM_MODIFY by itself cannot tell us the old tip.
                    saved.uFlags = NIF_TIP;
                }
                saved.cbSize = sizeof(saved);
                saved.hWnd = icon->hWnd;
                saved.uID = icon->uID;
                if ((icon->uFlags & NIF_GUID) &&
                    icon->cbSize >= NOTIFYICONDATAW_V3_SIZE) {
                    saved.uFlags |= NIF_GUID;
                    saved.guidItem = icon->guidItem;
                }
                if (icon->uFlags & NIF_MESSAGE)
                    saved.uCallbackMessage = icon->uCallbackMessage;
                if (hasIcon && (base || !icon->hIcon)) {
                    if (saved.hIcon) DestroyIcon(saved.hIcon);
                    saved.hIcon = base;
                    base = nullptr;
                }
                if (hasTip) {
                    saved.uFlags = (saved.uFlags & NIF_GUID) | NIF_TIP |
                                   (icon->uFlags & NIF_SHOWTIP);
                    wcsncpy_s(saved.szTip, icon->szTip, tipLength - 1);
                }
            }
            // An ordinary replacement already reached Explorer in one call.
            if (!(changed && stamp == revision && action == NIM_MODIFY &&
                  !callbackChanged) &&
                !queued && g_worker.load()) {
                queued = notify = true;
            }
        }
        ReleaseSRWLockExclusive(&lock);
    }
    if (base) DestroyIcon(base);
    if (restore) {
        memcpy(&local, icon, icon->cbSize);
        local.uFlags &= NIF_GUID | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
        original(NIM_MODIFY, &local);
    }
    if (notify) NotifyWorker(WM_TRAY_CHANGED);
    SetLastError(error);
    return ok;
}

bool Install() {
    stopping = queued = decorated = false;
    hovering.store(false);
    hoverRect = {};
    renderedDpi = 0;
    subclassed = nullptr;
    original = nullptr;
    return WindhawkUtils::SetFunctionHook(Shell_NotifyIconW, Observe, &original);
}

// Digit outlines and area-coverage renderer adapted from the author's
// System Tray BreakTimer v0.2.3 (hyobd, MIT). The complete notification
// icon is rendered from these paths. Only the saved original is restored.
namespace numerals {
double overlap(double left, double right, int pixel) {
    return (std::max)(0.0, (std::min)(right, pixel + 1.0) -
                          (std::max)(left, static_cast<double>(pixel)));
}

struct Point {
    int x, y;
    bool control = false;
};
constexpr Point curve(int x, int y) { return {x, y, true}; }
constexpr Point nextContour{-1,-1};

// Original sans-serif outlines on a 32-unit cap height. A control point
// between two vertices describes a quadratic Bézier. Each contour closes.
constexpr Point zero[] = {
    {10,0},curve(20,0),{20,16},curve(20,32),{10,32},curve(0,32),{0,16},curve(0,0),{10,0},
    nextContour,{10,6},curve(6,6),{6,16},curve(6,26),{10,26},curve(14,26),{14,16},curve(14,6),{10,6}
};
constexpr Point one[] = {
    {0,6},{8,0},{14,0},{14,32},{8,32},{8,8},{1,13}
};
constexpr Point two[] = {
    {0,4},curve(4,0),{10,0},curve(20,0),{20,9},curve(20,15),{15,20},{8,26},{20,26},
    {20,32},{0,32},{0,26},{11,15},curve(14,12),{14,9},curve(14,6),{10,6},curve(6,6),{2,10}
};
constexpr Point three[] = {
    {1,2},curve(5,0),{10,0},curve(19,0),{19,8},curve(19,13),{14,15},curve(20,16),{20,23},
    curve(20,32),{9,32},curve(4,32),{0,30},{1,24},curve(5,27),{9,27},curve(14,27),{14,22},
    curve(14,18),{9,18},{5,18},{5,13},{9,13},curve(13,13),{13,9},curve(13,5),{9,5},
    curve(5,5),{2,8}
};
constexpr Point four[] = {
    {13,0},{19,0},{19,20},{22,20},{22,25},{19,25},{19,32},{13,32},{13,25},{0,25},{0,20},
    nextContour,{6,20},{13,20},{13,8}
};
constexpr Point five[] = {
    {2,0},{19,0},{19,6},{7,6},{7,12},curve(9,11),{11,11},curve(20,11),{20,21},
    curve(20,32),{9,32},curve(4,32),{0,30},{1,24},curve(4,27),{9,27},curve(14,27),{14,22},
    curve(14,17),{9,17},curve(6,17),{1,18}
};
constexpr Point six[] = {
    {18,1},{17,7},curve(15,6),{12,6},curve(7,6),{6,14},curve(8,12),{12,12},
    curve(20,12),{20,21},curve(20,32),{10,32},curve(0,32),{0,19},curve(0,0),{13,0},
    curve(16,0),{18,1},nextContour,{6,21},curve(6,27),{10,27},curve(14,27),{14,22},
    curve(14,17),{10,17},curve(7,17),{6,20}
};
constexpr Point seven[] = {
    {0,0},{20,0},{20,5},{9,32},{2,32},{13,6},{0,6}
};
constexpr Point eight[] = {
    {10,0},curve(19,0),{19,8},curve(19,13),{15,15},curve(20,17),{20,23},curve(20,32),{10,32},
    curve(0,32),{0,23},curve(0,18),{5,15},curve(1,13),{1,8},curve(1,0),{10,0},
    nextContour,{10,5},curve(7,5),{7,9},curve(7,12),{10,13},curve(13,12),{13,9},curve(13,5),{10,5},
    nextContour,{10,18},curve(6,20),{6,23},curve(6,27),{10,27},curve(14,27),{14,23},curve(14,20),{10,18}
};
constexpr Point nine[] = {
    {2,31},{3,25},curve(6,27),{9,27},curve(14,27),{14,18},curve(12,20),{8,20},
    curve(0,20),{0,11},curve(0,0),{10,0},curve(20,0),{20,13},curve(20,32),{8,32},
    curve(4,32),{2,31},nextContour,{14,11},curve(14,5),{10,5},curve(6,5),{6,11},curve(6,15),{10,15},
    curve(13,15),{14,13}
};

constexpr Point question[] = {
    {0,5},curve(3,0),{10,0},curve(20,0),{20,9},curve(20,14),{14,18},
    curve(12,19),{12,22},{6,22},curve(6,17),{10,14},curve(14,11),{14,9},
    curve(14,6),{10,6},curve(6,6),{4,10},
    nextContour,{6,26},{12,26},{12,32},{6,32}
};

// The stale mark shares the same antialiasing and foreground as the digits.
constexpr Point tilde[] = {
    {0,15},curve(6,-9),{16,7},curve(26,23),{32,0},
    {32,17},curve(26,41),{16,25},curve(6,9),{0,32}
};

struct Digit {
    const Point* points;
    size_t count;
    int width;
};
template<size_t N>
constexpr Digit digit(const Point (&points)[N], int width) { return {points, N, width}; }
constexpr Digit digits[] = {
    digit(zero,20), digit(one,14), digit(two,20), digit(three,20), digit(four,22),
    digit(five,20), digit(six,20), digit(seven,20), digit(eight,20), digit(nine,20),
    digit(question,20), digit(tilde,32)
};

constexpr size_t curveSteps = 8;

// Reserve for all line segments of any digit. Counting the first vertex of
// each contour covers its closing edge, even when it is implicit.
constexpr size_t maxDigitEdges = [] {
    size_t maximum = 0;
    for (const Digit& shape : digits) {
        size_t bound = 0;
        for (size_t i = 0; i < shape.count; ++i)
            bound += shape.points[i].control ? curveSteps : 1;
        maximum = (std::max)(maximum, bound);
    }
    return maximum;
}();

struct Edge { double x, y, endY, slope; };

void fillDigit(const Digit& shape, double left, double top, double sx, double sy,
               float* coverage, int size) {
    constexpr int subrows = 8;
    std::array<Edge, maxDigitEdges> edges;
    size_t edgeCount = 0;
    auto line = [&](double x0, double y0, double x1, double y1) {
        if (y0 == y1) return;
        if (y1 < y0) { std::swap(x0,x1); std::swap(y0,y1); }
        edges[edgeCount++] = {left + x0*sx, top + y0*sy, top + y1*sy,
                              (x1-x0)*sx / ((y1-y0)*sy)};
    };
    size_t i = 0;
    while (i < shape.count) {
        const Point first = shape.points[i++];
        Point prev = first;
        while (i < shape.count && shape.points[i].x >= 0) {
            Point end = shape.points[i++];
            if (end.control) {
                const Point control = end;
                end = shape.points[i++];
                double x = prev.x, y = prev.y;
                for (size_t j=1; j<=curveSteps; ++j) {
                    const double t = static_cast<double>(j) / curveSteps, u = 1-t;
                    const double nx = u*u*prev.x + 2*u*t*control.x + t*t*end.x;
                    const double ny = u*u*prev.y + 2*u*t*control.y + t*t*end.y;
                    line(x,y,nx,ny);
                    x = nx; y = ny;
                }
            } else {
                line(prev.x,prev.y,end.x,end.y);
            }
            prev = end;
        }
        line(prev.x,prev.y,first.x,first.y);
        ++i;  // Next contour, if present.
    }
    // Integrate horizontal spans at eight heights per pixel. Even-odd fill
    // leaves the counters open and produces a single grayscale alpha channel.
    for (int y=static_cast<int>(top); y<static_cast<int>(std::ceil(top+32*sy)); ++y) {
        for (int sample=0; sample<subrows; ++sample) {
            const double scanY = y+(sample+.5)/subrows;
            std::array<double, maxDigitEdges> crossings;
            size_t count = 0;
            for (size_t k=0; k<edgeCount; ++k) {
                const auto& e = edges[k];
                if (scanY >= e.y && scanY < e.endY)
                    crossings[count++] = e.x + (scanY-e.y)*e.slope;
            }
            std::sort(crossings.begin(), crossings.begin()+count);
            for (size_t k=1; k<count; k+=2) {
                const double x0=crossings[k-1], x1=crossings[k];
                const int end = (std::min)(size, static_cast<int>(std::ceil(x1)));
                for (int x = static_cast<int>(x0); x < end; ++x)
                    coverage[y * size + x] += static_cast<float>(overlap(x0, x1, x) / subrows);
            }
        }
    }
}

const Digit& Shape(wchar_t ch) {
    return digits[ch == L'?' ? 10 : ch - L'0'];
}

void drawNumerals(std::wstring_view glyph, float* coverage, int size, bool stale = false) {
    const int height = static_cast<int>(std::lround(size*.75));
    const int gap = (std::max)(1, size/16);
    // Keep the exact digit size. Shift the two margins above the number
    // and reserve an empty row between the tilde and digits at 100% DPI.
    const int top = stale ? size-height : (size-height)/2;
    if (stale) {
        const double width = size * .625;
        fillDigit(digits[11], (size-width)/2, 0, width/32, (top-gap)/32.0,
                  coverage, size);
    }
    const double sy = height/32.0;
    const int gaps = static_cast<int>(glyph.size()-1)*gap;
    int units = 0;
    for (wchar_t ch : glyph) units += Shape(ch).width;
    const double sx = (std::min)(sy, (size-gap-gaps)/static_cast<double>(units));
    double left = (size-units*sx-gaps)/2.0;
    for (wchar_t ch : glyph) {
        const auto& shape = Shape(ch);
        fillDigit(shape, left, top, sx, sy, coverage, size);
        left += shape.width*sx + gap;
    }
}

struct MonoBitmapInfo {
    BITMAPINFOHEADER header{};
    RGBQUAD palette[2]{};
};

BITMAPINFOHEADER bitmapHeader(int w, int h, WORD depth) {
    BITMAPINFOHEADER header{};
    header.biSize = sizeof(header);
    header.biWidth = w;
    header.biHeight = -h;  // Top-down image, including the monochrome AND mask.
    header.biPlanes = 1;
    header.biBitCount = depth;
    header.biCompression = BI_RGB;
    return header;
}
}  // namespace numerals

UINT IconDpi() {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    UINT dpi = taskbar ? GetDpiForWindow(taskbar) : GetDpiForSystem();
    return dpi ? dpi : 96;
}

HICON NumberIcon(int remaining, UINT dpi, bool stale = false) {
    using namespace numerals;
    wchar_t text[4] = L"?";
    if (remaining >= 0) swprintf_s(text, L"%d", std::min(remaining, 100));
    const COLORREF fg = g_settings.overlayText;
    const COLORREF bg = g_settings.overlayBackground;
    const int size = std::clamp(GetSystemMetricsForDpi(SM_CXSMICON, dpi), 16, 128);
    const size_t count = static_cast<size_t>(size) * size;
    auto* coverage = new(std::nothrow) float[count]();
    if (!coverage) return nullptr;
    drawNumerals(text, coverage, size, stale && remaining >= 0);

    BITMAPINFO colorInfo{};
    colorInfo.bmiHeader = bitmapHeader(size, size, 32);
    MonoBitmapInfo maskInfo{};
    maskInfo.header = bitmapHeader(size, size, 1);
    maskInfo.palette[1] = RGBQUAD{255, 255, 255, 0};
    void* pixels = nullptr;
    void* bits = nullptr;
    HBITMAP color = CreateDIBSection(nullptr, &colorInfo, DIB_RGB_COLORS, &pixels, nullptr, 0);
    HBITMAP mask = CreateDIBSection(nullptr, reinterpret_cast<BITMAPINFO*>(&maskInfo),
                                    DIB_RGB_COLORS, &bits, nullptr, 0);
    HICON icon = nullptr;
    if (color && mask && pixels && bits) {
        const int stride = ((size + 31) / 32) * 4;
        auto* out = static_cast<std::uint32_t*>(pixels);
        auto* andMask = static_cast<unsigned char*>(bits);
        std::fill_n(andMask, stride * size, static_cast<unsigned char>(0));
        const double opacity = g_settings.overlayTransparent ? 0.0 : 1.0;
        for (int y = 0; y < size; ++y) {
            for (int x = 0; x < size; ++x) {
                const int i = y * size + x;
                const double ink = std::clamp(static_cast<double>(coverage[i]), 0.0, 1.0);
                const double backing = (1.0 - ink) * opacity;
                const auto channel = [ink, backing](int foreground, int background) {
                    return static_cast<std::uint32_t>(std::lround(ink * foreground + backing * background));
                };
                const auto a = static_cast<std::uint32_t>(std::lround((ink + backing) * 255));
                out[i] = (a << 24) | (channel(GetRValue(fg), GetRValue(bg)) << 16) |
                         (channel(GetGValue(fg), GetGValue(bg)) << 8) |
                         channel(GetBValue(fg), GetBValue(bg));
                if (!a) andMask[y * stride + x / 8] |= static_cast<unsigned char>(0x80 >> (x % 8));
            }
        }
        ICONINFO info{};
        info.fIcon = TRUE;
        info.hbmColor = color;
        info.hbmMask = mask;
        icon = CreateIconIndirect(&info);
    }
    if (mask) DeleteObject(mask);
    if (color) DeleteObject(color);
    delete[] coverage;
    return icon;
}

LRESULT CALLBACK Callback(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR) {
    if (LOWORD(lp) == WM_MOUSEMOVE || LOWORD(lp) == NIN_POPUPOPEN) {
        AcquireSRWLockShared(&lock);
        bool match = !stopping && saved.hWnd == hwnd &&
                     saved.uCallbackMessage == msg &&
                     (saved.uVersion == NOTIFYICON_VERSION_4
                          ? HIWORD(lp) == LOWORD(saved.uID)
                          : wp == saved.uID);
        ReleaseSRWLockShared(&lock);
        if (match && !hovering.exchange(true)) {
            NotifyWorker(WM_TRAY_HOVER);
        }
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

void EndHover() {
    if (hovering.exchange(false)) {
        KillTimer(g_worker.load(), T_HOVER);
        HideTip();
    }
}

void BeginHover() {
    if (!hovering.load()) return;
    NOTIFYICONIDENTIFIER id{};
    id.cbSize = sizeof(id);
    AcquireSRWLockShared(&lock);
    id.hWnd = saved.hWnd;
    id.uID = saved.uID;
    id.guidItem = saved.guidItem;
    ReleaseSRWLockShared(&lock);
    POINT pt;
    if (!decorated || !subclassed ||
        FAILED(Shell_NotifyIconGetRect(&id, &hoverRect)) ||
        !GetCursorPos(&pt) || !PtInRect(&hoverRect, pt) ||
        !SetTimer(g_worker.load(), T_HOVER, 150, nullptr)) {
        EndHover();
    } else {
        ShowTip(hoverRect);
    }
}

void Tick() {
    // Avoid IPC with Explorer on each tick. Re-read geometry on icon changes.
    POINT pt;
    if (hovering.load() && (!GetCursorPos(&pt) || !PtInRect(&hoverRect, pt))) {
        EndHover();
    }
}

// On late attachment, let just this process's existing tray host re-register.
// No broadcast, extra tray icon, Explorer injection or desktop polling.
void RequestIcon() {
    UINT msg = RegisterWindowMessageW(L"TaskbarCreated");
    if (!msg) return;
    for (auto name : {L"OwlElectron_NotifyIconHostWindow",
                      L"Electron_NotifyIconHostWindow", L"Chrome_StatusTrayWindow"}) {
        HWND host = nullptr;
        while ((host = FindWindowExW(nullptr, host, name, nullptr))) {
            DWORD pid = 0;
            GetWindowThreadProcessId(host, &pid);
            if (pid == GetCurrentProcessId()) {
                PostMessageW(host, msg, 0, 0);
                return;
            }
        }
    }
}

void Apply(bool shutdown) {
    if (!original) return;
    AcquireSRWLockExclusive(&lock);
    queued = false;
    stopping = shutdown;
    if (shutdown) Cache(nullptr);
    NOTIFYICONDATAW data = saved;
    if (shutdown) {
        // Move our last copy to the restoring call. Do not depend on another
        // GDI allocation succeeding during unload.
        saved = {};
    } else {
        data.hIcon = data.hIcon ? CopyIcon(data.hIcon) : nullptr;
    }
    ReleaseSRWLockExclusive(&lock);

    bool complete = data.hIcon && data.uCallbackMessage && (data.uFlags & NIF_TIP);
    HWND target = !shutdown && complete ? data.hWnd : nullptr;
    if (subclassed && subclassed != target) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(subclassed, Callback);
        subclassed = nullptr;
        EndHover();
    }
    if (target && !subclassed &&
        WindhawkUtils::SetWindowSubclassFromAnyThread(target, Callback, 0)) {
        subclassed = target;
    }
    if (data.hIcon && (data.uFlags & NIF_TIP) && (target || decorated)) {
        UINT dpi = target ? IconDpi() : 0;
        HICON replacement = target ? NumberIcon(g_left, dpi, g_stale) : nullptr;
        HICON base = data.hIcon;
        data.uFlags |= NIF_ICON | NIF_TIP;
        if (replacement) {
            data.hIcon = replacement;
            data.uFlags &= ~NIF_SHOWTIP;
            if (subclassed) {
                data.szTip[0] = 0;
            } else {
                wcscpy_s(data.szTip, g_tooltip);
                data.uFlags |= NIF_SHOWTIP;
            }
        }
        if (original(NIM_MODIFY, &data)) {
            decorated = replacement != nullptr;
            renderedDpi = decorated ? dpi : 0;
            AcquireSRWLockExclusive(&lock);
            if (Matches(data)) {
                Cache(replacement, data.szTip);
                replacement = nullptr;  // Ownership transferred to the hook cache.
            }
            ReleaseSRWLockExclusive(&lock);
        } else if (decorated && !replacement) {
            AcquireSRWLockExclusive(&lock);
            Cache(nullptr);
            ReleaseSRWLockExclusive(&lock);
            // The shell may have restarted between capture and restoration.
            decorated = false;
        }
        if (replacement) DestroyIcon(replacement);
        data.hIcon = base;
    } else if (!data.hWnd) {
        decorated = false;
    }
    if (data.hIcon) DestroyIcon(data.hIcon);
    BeginHover();
}

void Update() {
    Apply(false);
}

void CheckDpi() {
    if (decorated && renderedDpi != IconDpi()) Update();
}

void Start() {
    Update();
    // Only ask on late attachment. Never ask for another registration
    // in response to ChatGPT deleting its icon on exit.
    if (!decorated) RequestIcon();
}

void Message(UINT msg) {
    if (msg == WM_TRAY_CHANGED) Update();
    if (msg == WM_TRAY_HOVER) BeginHover();
}

void Shutdown() {
    Apply(true);
    EndHover();
    decorated = false;
    renderedDpi = 0;
}

}  // namespace tray

std::atomic<bool> g_closing{};
usage::Request* g_request;
int64_t g_slot = -1;

void ApplySettings(Settings next) {
    int previous = g_settings.intervalMinutes;
    g_settings = next;
    if (previous != next.intervalMinutes) g_slot = ArmUpdate();
    Publish(g_weekly);
}

void RefreshInterval() {
    int64_t slot = ArmUpdate();
    if (slot != g_slot) {
        if (g_request->DeferIfBusy()) return;
        g_slot = slot;
        try {
            g_request->Begin(usage::ServerPath());
        } catch (const std::bad_alloc&) {
            Weekly stale = g_weekly;
            stale.stale = true;
            Publish(stale);
        }
    } else if (g_left >= 0) {
        Publish(g_weekly);
    }
}

LRESULT CALLBACK WindowProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (h != g_worker.load()) {
        if (msg == WM_NCDESTROY && h == g_tip) g_tip = nullptr;
        if (msg == WM_ERASEBKGND) return TRUE;
        if (msg == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
        if (msg == WM_CLOSE) return 0;
        return DefWindowProcW(h, msg, wp, lp);
    }
    if (g_closing.load()) return DefWindowProcW(h, msg, wp, lp);
    switch (msg) {
        case WM_TIMER:
            if (wp == T_UPDATE) {
                KillTimer(h, T_UPDATE);
                RefreshInterval();
            } else if (wp == T_COUNTDOWN) {
                Publish(g_weekly);
            } else if (wp == T_READ) {
                g_request->Poll();
            } else if (wp == T_HOVER) {
                tray::Tick();
            }
            return 0;
        case WM_TRAY_CHANGED:
        case WM_TRAY_HOVER:
            tray::Message(msg);
            return 0;
        case WM_SETTINGS:
            ApplySettings(ReadSettings());
            return 0;
        case WM_TIMECHANGE:
            RefreshInterval();
            return 0;
        case WM_POWERBROADCAST:
            if (wp == PBT_APMRESUMEAUTOMATIC || wp == PBT_APMRESUMESUSPEND) {
                RefreshInterval();
            }
            return TRUE;
        case WM_DISPLAYCHANGE:
        case WM_SETTINGCHANGE:
            tray::CheckDpi();
            return 0;
        case WM_CLOSE:
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

void Run(HWND h) {
    usage::Request request;
    g_request = &request;
    g_settings = ReadSettings();
    Format({}, Now());
    g_worker.store(h);
    tray::Start();
    RefreshInterval();
    while (MsgWaitForMultipleObjectsEx(1, &g_stop, INFINITE, QS_ALLINPUT,
                                       MWMO_INPUTAVAILABLE) == WAIT_OBJECT_0 + 1) {
        MSG m;
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            if (m.message == WM_QUIT) {
                SetEvent(g_stop);
                break;
            }
            DispatchMessageW(&m);
            if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0) break;
        }
    }
    g_closing.store(true);
    for (UINT timer : {T_UPDATE, T_READ, T_HOVER, T_COUNTDOWN})
        KillTimer(h, timer);
    HideTip();
    tray::Shutdown();
    if (g_tip) DestroyWindow(g_tip);
    if (g_font) DeleteObject(g_font);
    g_font = nullptr;
    request.Close();
    g_worker.store(nullptr);
    g_request = nullptr;
}

DWORD WINAPI Worker(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (FAILED(RoInitialize(RO_INIT_MULTITHREADED))) {
        Wh_Log(L"Cannot initialize the Windows Runtime");
        return 1;
    }
    WNDCLASSW wc{};
    wc.hInstance = g_module;
    wc.lpfnWndProc = WindowProc;
    wc.lpszClassName = kClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    if (RegisterClassW(&wc)) {
        // Hidden top-level window receives power and time-change broadcasts.
        HWND h = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kClass, L"",
                                 WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, g_module, nullptr);
        if (h) {
            Run(h);
            DestroyWindow(h);
        } else {
            Wh_Log(L"Cannot create worker window (%lu)", GetLastError());
        }
        if (!UnregisterClassW(kClass, g_module))
            Wh_Log(L"Window class cleanup failed (%lu)", GetLastError());
    } else {
        Wh_Log(L"Window class registration failed (%lu)", GetLastError());
    }
    RoUninitialize();
    return 0;
}
}  // namespace

BOOL Wh_ModInit() try {
    // Only the main ChatGPT process owns the notification icon.
    if (wcsstr(GetCommandLineW(), L"--type=") || usage::ServerPath().empty())
        return FALSE;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(Worker), &g_module)) return FALSE;
    g_closing.store(false);
    g_slot = -1;
    g_weekly = {};
    Format({}, Now());
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stop) return FALSE;
    if (!tray::Install()) {
        CloseHandle(g_stop);
        g_stop = nullptr;
        return FALSE;
    }
    return TRUE;
} catch (const std::bad_alloc&) {
    return FALSE;
}

void Wh_ModAfterInit() {
    g_thread = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
    if (!g_thread) Wh_Log(L"Could not start the usage monitor");
}

void Wh_ModBeforeUninit() {
    g_closing.store(true);
    if (g_stop) SetEvent(g_stop);
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}

void Wh_ModUninit() {
    // The worker may have failed to start after the tray hook was installed.
    tray::ClearSaved();
    if (g_stop) CloseHandle(g_stop);
    g_stop = nullptr;
}

void Wh_ModSettingsChanged() {
    if (!g_closing.load()) tray::NotifyWorker(WM_SETTINGS);
}
