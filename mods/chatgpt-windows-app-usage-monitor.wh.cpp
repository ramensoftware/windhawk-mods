// ==WindhawkMod==
// @id              chatgpt-windows-app-usage-monitor
// @name            ChatGPT Windows App Usage monitor
// @description     Shows remaining weekly usage and time until reset by your ChatGPT profile name. Optionally replaces the tray icon with the percentage left.
// @version         0.5
// @author          hyobd
// @github          https://github.com/hyobd
// @include         ChatGPT.exe
// @include         Codex.exe
// @architecture    x86-64
// @compilerOptions -luser32 -lgdi32 -lshell32 -lcomctl32 -lole32 -loleaut32 -luiautomationcore -lruntimeobject -lwindowsapp
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# ChatGPT Windows App Usage monitor

Shows the weekly allowance remaining for the signed-in ChatGPT account. For
example, **U: 98% | R: <6d7h** means 98% remains and the reset is within six
days and seven hours. A partial hour rounds up. The countdown uses elapsed
time, even across daylight saving changes.

The mod reads usage at startup and then on local clock boundaries. The first
slider selects the interval in minutes.

| Position | Minutes | Scheduled reads |
| --- | --- | --- |
| 1 | 15 | On the hour and at 15, 30 and 45 minutes past |
| 2 | 30 | On the hour and half hour |
| 3 | 60 | On the hour (default) |
| 4 | 120 | At midnight and every even hour |

Changing the interval schedules the next matching time without an extra
request. The reset countdown can change locally between reads. After sleep
the mod catches up once if a read was missed. A manual or paid reset is
reflected at the next successful read, including any change to the reset time.
A credit balance by itself does not change the percentage. The mod never
redeems a reset or buys credits.

**U:? R:?** means a read is pending or no current weekly window is available.
An expired window is discarded. The mod does not assume a fresh 100% balance.
Check the editor log if the status stays unknown.

## Setup and compatibility

- The mod starts with bold gray text and three independently transparent
  backgrounds. Switch off transparency for an area to use its color picker.
  Both hover tooltips use the same colors.
- Designed for Windows 11 and the 64-bit ChatGPT desktop app powered by Codex
  and OWL. Older Codex desktop builds with the same layout may work too.
  The profile name must be visible in the expanded sidebar. The current
  detector recognizes English profile button labels.
- If the full status does not fit, hover over the shortened text for the
  complete reading. Resizing or expanding the sidebar remeasures the gap
  without fetching usage. With no space for even an ellipsis it stays hidden.
- **Percent left replaces GPT tray icon** uses the whole tray icon for the
  number. For example, **98** means 98% remaining. A question mark means
  usage is unavailable or loading. Hover for the full status. The number
  uses the same digit shapes and sizing as
  [System Tray BreakTimer](https://windhawk.net/mods/system-tray-breaktimer).
- Enable the tray icon in ChatGPT too. Clicks and the context menu still
  go to ChatGPT. Turning off replacement or disabling the mod restores
  the original icon and tooltip.
- Layout measurements verified against ChatGPT 26.1215.61830. No hard-coded
  package versions, private symbols or app file modifications.
- Windows UI Automation locates the profile button. To measure the name, a
  narrow strip of the visible button is sampled in memory and discarded.
  Nothing is recorded or uploaded. An obscured profile keeps its last valid
  position. Bring ChatGPT to the front if it was covered on first load.
- The mod starts the app's own bundled Codex app server briefly over private
  standard I/O for each refresh. It uses the server's normal sign-in and
  [read-only rate limits method](https://developers.openai.com/codex/app-server/).
  If the bundled server uses a different login, its account is the one shown.
  The mod does not read credential files, parse conversation logs, open a
  debugging port or send data to third parties.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- updateIntervalPreset: 3
  $name: Update interval (minutes)
  $description: 1 = 15 min, 2 = 30 min, 3 = 60 min (default), 4 = 120 min. Updates align to the local clock.
  #! $min: 1
  #! $max: 4
  #! $format: slider
- trayOverlay: false
  $name: Percent left replaces GPT tray icon
  $description: Show the number alone, without a percent sign. Hover for the full status. Requires ChatGPT's tray icon.
- statusTextColor: "#757575"
  $name: Status text color
  #! $format: colorRgb
- statusTransparent: true
  $name: Transparent status background
- statusBackgroundColor: "#FFFFFF"
  $name: Status background color
  #! $format: colorRgb
  #! $showIf: {statusTransparent: false}
- trayTextColor: "#757575"
  $name: Tray percentage text color
  #! $format: colorRgb
  #! $showIf: {trayOverlay: true}
- overlayTransparent: true
  $name: Transparent tray percentage background
  #! $showIf: {trayOverlay: true}
- trayBackgroundColor: "#FFFFFF"
  $name: Tray percentage background color
  #! $format: colorRgb
  #! $showIf: {trayOverlay: true, overlayTransparent: false}
- tooltipTextColor: "#757575"
  $name: Tooltip text color
  $description: Applies to the tray tooltip and the full reading over a shortened status.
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
#include <uiautomation.h>
#include <winrt/Windows.Data.Json.h>
#include <wrl/client.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cwchar>
#include <new>
#include <string>
#include <string_view>

namespace {
using Microsoft::WRL::ComPtr;
using namespace winrt::Windows::Data::Json;

struct Settings {
    bool trayOverlay;
    bool statusTransparent, overlayTransparent, tooltipTransparent;
    COLORREF statusText, statusBackground, overlayText, overlayBackground;
    COLORREF tooltipText, tooltipBackground;
    int intervalMinutes = 60;
};

constexpr int IntervalMinutes(int preset) {
    constexpr int minutes[] = {15, 30, 60, 120};
    return preset >= 1 && preset <= 4 ? minutes[preset - 1] : 60;
}

constexpr UINT WM_TRAY_CHANGED = WM_APP + 1;
constexpr UINT WM_TRAY_HOVER = WM_APP + 2;
constexpr UINT WM_SETTINGS = WM_APP + 3;
enum Timer { T_UPDATE = 1, T_READ, T_LAYOUT, T_HOVER, T_COUNTDOWN, T_BADGE_HOVER };
std::atomic<HWND> g_worker{};
HANDLE g_thread, g_stop;
Settings g_settings{};
int g_left = -1;
wchar_t g_status[64] = L"U:? R:?";

COLORREF Color(PCWSTR key, COLORREF fallback) {
    PCWSTR s = Wh_GetStringSetting(key);
    COLORREF result = fallback;
    if (s && *s == L'#' && wcslen(s) == 7 &&
        wcsspn(s + 1, L"0123456789abcdefABCDEF") == 6) {
        unsigned long n = wcstoul(s + 1, nullptr, 16);
        result = RGB(n >> 16, n >> 8, n);
    }
    Wh_FreeStringSetting(s);
    return result;
}

Settings ReadSettings() {
    constexpr COLORREF gray = RGB(117, 117, 117), white = RGB(255, 255, 255);
    return {Wh_GetIntSetting(L"trayOverlay") != 0,
            Wh_GetIntSetting(L"statusTransparent") != 0,
            Wh_GetIntSetting(L"overlayTransparent") != 0,
            Wh_GetIntSetting(L"tooltipTransparent") != 0,
            Color(L"statusTextColor", gray),
            Color(L"statusBackgroundColor", white),
            Color(L"trayTextColor", gray),
            Color(L"trayBackgroundColor", white),
            Color(L"tooltipTextColor", gray),
            Color(L"tooltipBackgroundColor", white),
            IntervalMinutes(Wh_GetIntSetting(L"updateIntervalPreset"))};
}

void ShowTip(RECT iconRect);
void HideTip();
void DisplayChanged();

// Only a real seven-day account window is eligible. A reset credit, model
// allowance or the short-term usage bucket must never stand in for it.
struct Weekly {
    int left = -1;
    int64_t reset = 0;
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
    if (q.left < 0 || q.reset <= now) {
        g_left = -1;
        wcscpy_s(g_status, L"U:? R:?");
        return;
    }
    g_left = q.left;
    int64_t hours = (q.reset - now + 3599) / 3600;
    swprintf_s(g_status, L"U: %d%% | R: <%lldd%lldh", q.left, hours / 24, hours % 24);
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
    DisplayChanged();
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

// This object lives on the worker stack. Read only while a request is in
// flight. No resident child, script interpreter, socket, or polling at idle.
class Request {
    Handle process, input, output;
    std::string buffer;
    ULONGLONG deadline = 0;
    bool initialized = false;

    bool Send(std::string_view s) {
        DWORD done = 0;
        return WriteFile(input.value, s.data(), DWORD(s.size()), &done, nullptr) &&
               done == s.size();
    }

    bool Launch(const std::wstring& file) {
        if (file.empty()) return false;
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
        std::wstring cmd = L"\"" + file + L"\" app-server --listen stdio://";
        std::wstring dir = file.substr(0, file.find_last_of(L'\\'));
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

    void Finish(Weekly q) {
        input.close(); // EOF asks the private stdio server to exit.
        output.close();
        std::string{}.swap(buffer);
        if (q.left < 0) Wh_Log(L"No current weekly allowance returned by the app server");
        Publish(q);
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
            Finish({});
            return;
        }
        if (!json.TryParse(winrt::to_hstring(line), msg)) return;
        auto id = JsonNumber(msg, L"id", -1);
        if (id != (initialized ? 2 : 1)) return;
        auto result = JsonChild(msg, L"result");
        if (!result) {
            Wh_Log(L"App server rejected the usage request or initialization");
            Finish({});
        } else if (!initialized) {
            initialized = true;
            if (!Send(R"({"method":"initialized","params":{}})" "\n"
                      R"({"id":2,"method":"account/rateLimits/read","params":{"excludeResetCreditDetails":true}})" "\n"))
                Finish({});
        } else {
            Finish(ReadWeekly(result, Now()));
        }
    }

public:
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

    void Begin(const std::wstring& path) {
        if (input.value) return;
        if (process.value) Close();
        if (g_left >= 0) Publish({});
        initialized = false;
        deadline = GetTickCount64() + 25000;
        if (!Launch(path) ||
            !Send(R"({"method":"initialize","id":1,"params":{"clientInfo":{"name":"windhawk_usage_monitor","version":"0.5","title":"ChatGPT Windows App Usage monitor"}}})" "\n") ||
            !SetTimer(g_worker.load(), T_READ, 100, nullptr)) {
            Wh_Log(L"Could not start the bundled app server");
            Finish({});
        }
    }

    void Poll() {
        if (!input.value) {
            if (!process.value || WaitForSingleObject(process.value, 0) == WAIT_OBJECT_0 ||
                GetTickCount64() >= deadline) Close();
            return;
        }
        if (GetTickCount64() >= deadline) {
            Wh_Log(L"Usage request timed out");
            Finish({});
            return;
        }
        char chunk[4096];
        DWORD available, n;
        // Bound per-dispatch work as well as the size of any one JSON line.
        for (int i = 0; i < 16 && input.value; ++i) {
            if (!PeekNamedPipe(output.value, nullptr, 0, nullptr, &available, nullptr)) {
                Finish({});
                return;
            }
            if (!available) break;
            if (!ReadFile(output.value, chunk, std::min<DWORD>(available, sizeof(chunk)),
                          &n, nullptr) || !n || buffer.size() + n > 512 * 1024) {
                Finish({});
                return;
            }
            buffer.append(chunk, n);
            while (input.value) {
                auto pos = buffer.find('\n');
                if (pos == std::string::npos) break;
                std::string line = buffer.substr(0, pos);
                buffer.erase(0, pos + 1);
                try {
                    Message(line);
                } catch (const winrt::hresult_error&) {
                    Wh_Log(L"Unexpected response from the bundled app server");
                    Finish({});
                }
            }
        }
    }
};
}  // namespace usage

struct Layout {
    RECT profile{}, client{};
    int textRight = 0;
};

int Width(RECT r) { return r.right - r.left; }
int Height(RECT r) { return r.bottom - r.top; }
int MidY(RECT r) { return (r.top + r.bottom) / 2; }

enum class Button { Unknown, Other, Profile, Surface };

Button Identify(IUIAutomation* automation, POINT pt, RECT& bounds) {
    ComPtr<IUIAutomationElement> e;
    if (FAILED(automation->ElementFromPoint(pt, &e)) || !e) return Button::Unknown;
    ComPtr<IUIAutomationTreeWalker> walker;
    bool surface = false;
    for (int level = 0; level < 4 && e; ++level) {
        CONTROLTYPEID role = 0;
        if (FAILED(e->get_CurrentControlType(&role))) return Button::Unknown;
        if (role == UIA_DocumentControlTypeId || role == UIA_PaneControlTypeId ||
            role == UIA_EditControlTypeId) surface = true;
        if (role == UIA_ButtonControlTypeId) {
            if (FAILED(e->get_CurrentBoundingRectangle(&bounds))) break;
            BSTR name = nullptr;
            e->get_CurrentName(&name);
            if (!name) break;
            Button kind = Button::Other;
            if (!_wcsicmp(name, L"Open profile menu") ||
                !_wcsicmp(name, L"Open account menu") ||
                !_wcsicmp(name, L"Profile menu") || !_wcsicmp(name, L"Profile")) {
                kind = Button::Profile;
            }
            SysFreeString(name);
            return kind;
        }
        if (!walker && FAILED(automation->get_RawViewWalker(&walker))) break;
        ComPtr<IUIAutomationElement> parent;
        if (FAILED(walker->GetParentElement(e.Get(), &parent))) break;
        e = parent;
    }
    return surface ? Button::Surface : Button::Unknown;
}

// OWL exposes the whole account button, not the text span. Measure the end
// of the printed name inside that button only. No OCR or persistent bitmap.
// Ignore the already drawn badge when measuring again after a resize.
int PrintedEnd(HWND host, RECT button, RECT previous) {
    int h = Height(button);
    int x = button.left + h * 4 / 5;
    int y = button.top + h / 5;
    int w = std::min(Width(button) - h, h * 20);
    int rows = h * 3 / 5;
    if (w < 5 || rows < 5) return 0;
    for (int a : {x, x + w / 2, x + w - 1}) {
        POINT pt{a, MidY(button)};
        if (!PtInRect(&previous, pt) && GetAncestor(WindowFromPoint(pt), GA_ROOT) != host)
            return 0;
    }

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -rows;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    HDC dc = GetDC(nullptr);
    if (!dc) return 0;
    HDC mem = CreateCompatibleDC(dc);
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    int right = 0;
    if (mem && bitmap && bits) {
        auto old = SelectObject(mem, bitmap);
        if (BitBlt(mem, 0, 0, w, rows, dc, x, y, SRCCOPY)) {
            GdiFlush();
            const auto pixels = static_cast<const RGBQUAD*>(bits);
            int last = -1;
            for (int col = 0; col < w; ++col) {
                if (PtInRect(&previous, {x + col, MidY(button)})) break;
                auto bg = pixels[col];
                int ink = 0;
                for (int j = 1; j < rows; ++j) {
                    auto p = pixels[j * w + col];
                    if (abs(p.rgbRed - bg.rgbRed) + abs(p.rgbGreen - bg.rgbGreen) +
                        abs(p.rgbBlue - bg.rgbBlue) > 78) ++ink;
                }
                if (ink >= 2) last = col;
                if (last >= 0 && col - last > h / 3) break;
            }
            if (last >= h / 4) right = x + last + 1;
        }
        SelectObject(mem, old);
    }
    if (bitmap) DeleteObject(bitmap);
    if (mem) DeleteDC(mem);
    ReleaseDC(nullptr, dc);
    return right;
}

RECT ClientArea(HWND host) {
    RECT client{};
    if (!host || !IsWindowVisible(host) || IsIconic(host) ||
        !GetClientRect(host, &client)) return {};
    MapWindowPoints(host, nullptr, reinterpret_cast<POINT*>(&client), 2);
    return client;
}

enum class Probe { Ready, Covered, Pending, Missing };

Probe Locate(IUIAutomation* automation, HWND host, RECT previous,
             const Layout& last, Layout& out) {
    RECT client = ClientArea(host);
    if (!automation || IsRectEmpty(&client)) return Probe::Pending;
    out.client = client;
    int dpi = GetDpiForWindow(host);
    RECT b{};
    int exposed = 0, surfaces = 0;
    bool otherButton = false;
    for (int dy : {22, 13, 35}) {
        POINT pt{client.left + MulDiv(46, dpi, 96), client.bottom - MulDiv(dy, dpi, 96)};
        if (GetAncestor(WindowFromPoint(pt), GA_ROOT) != host) continue;
        ++exposed;
        Button kind = Identify(automation, pt, b);
        if (kind == Button::Other) otherButton = true;
        if (kind == Button::Surface) ++surfaces;
        if (kind == Button::Profile) {
            int h = Height(b);
            if (h < 14 || h > 160 || Width(b) < h * 2 ||
                b.left < client.left || b.left > client.left + 2 * h ||
                b.right > client.right || b.bottom > client.bottom) return Probe::Missing;
            out.profile = b;
            out.textRight = PrintedEnd(host, b, previous);
            if (!out.textRight && last.profile.left == b.left &&
                Height(last.profile) == h && last.textRight < b.right)
                out.textRight = last.textRight;
            return out.textRight ? Probe::Ready : Probe::Pending;
        }
    }
    if (!exposed) return Probe::Covered;
    // After a collapse the same area can be an empty document. Require
    // unobstructed hits and confirmation before clearing a valid overlay.
    if (exposed == 3 && (otherButton || surfaces == 3)) return Probe::Missing;
    return Probe::Pending;
}

constexpr wchar_t kClass[] = L"Windhawk.Usage." WH_MOD_ID L"." WH_MOD_VERSION;
constexpr UINT WM_BADGE_HOVER = WM_APP + 7;
std::atomic<HWND> g_hoverTarget{};
std::atomic<bool> g_hoverPosted{};
HINSTANCE g_module;
HWND g_host, g_badge, g_tip;
bool g_badgeHover;
Layout g_layout;

struct TextBox {
    wchar_t text[64]{};
    HFONT font = nullptr;
    int size = 0;
    COLORREF fg{}, bg{};
    bool clipped = false, transparent = true;

    void SetSize(int px) {
        if (font && size == px) return;
        if (font) DeleteObject(font);
        size = px;
        font = CreateFontW(-px, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                           DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                           ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    }

    int Fit(int available, int pad) {
        wcscpy_s(text, g_status);
        int length = int(wcslen(text));
        HDC dc = GetDC(nullptr);
        auto old = SelectObject(dc, font);
        SIZE extent{};
        GetTextExtentPoint32W(dc, text, length, &extent);
        clipped = extent.cx + pad * 2 > available;
        if (clipped) {
            SIZE dot{};
            GetTextExtentPoint32W(dc, L"\u2026", 1, &dot);
            int fit = 0;
            if (available > 2 * pad + dot.cx) {
                GetTextExtentExPointW(dc, text, length, available - 2 * pad - dot.cx,
                                      &fit, nullptr, &extent);
                while (fit > 0 && text[fit - 1] == L' ') --fit;
            }
            text[fit] = L'\u2026';
            text[fit + 1] = 0;
            GetTextExtentPoint32W(dc, text, fit + 1, &extent);
        }
        SelectObject(dc, old);
        ReleaseDC(nullptr, dc);
        return extent.cx > available ? 0 : std::min(available, int(extent.cx) + 2 * pad);
    }
    void Free() {
        if (font) DeleteObject(font);
        font = nullptr;
    }
};
TextBox g_appText, g_tipText;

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

bool Render(HWND window, RECT r) {
    int w = Width(r), h = Height(r);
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
        const TextBox& box = window == g_tip ? g_tipText : g_appText;
        std::fill_n(pixels, w * h, 0u);
        auto oldFont = SelectObject(mem, box.font);
        SetBkMode(mem, TRANSPARENT);
        SetTextColor(mem, RGB(255, 255, 255));
        RECT local{0, 0, w, h};
        DrawTextW(mem, box.text, -1, &local,
                  DT_NOPREFIX | DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        GdiFlush();
        SelectObject(mem, oldFont);
        for (int i = 0; i < w * h; ++i) {
            pixels[i] = Pixel(box.fg, box.bg, pixels[i] & 255, box.transparent);
        }
        POINT pos{r.left, r.top}, origin{};
        SIZE size{w, h};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        ok = UpdateLayeredWindow(window, nullptr, &pos, &size, mem, &origin,
                                 0, &blend, ULW_ALPHA) != FALSE;
        SelectObject(mem, old);
    }
    if (dib) DeleteObject(dib);
    DeleteDC(mem);
    return ok;
}

void Hide(HWND window) {
    if (window && IsWindowVisible(window)) ShowWindow(window, SW_HIDE);
}

void HideTip() {
    if (g_badgeHover && g_worker.load()) KillTimer(g_worker.load(), T_BADGE_HOVER);
    Hide(g_tip);
    g_badgeHover = false;
    g_hoverPosted.store(false);
}

void Place(HWND& window, HWND owner, RECT r, int radius) {
    if (IsRectEmpty(&r)) {
        Hide(window);
        return;
    }
    if (!IsWindow(window)) {
        window = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED |
                                  WS_EX_TRANSPARENT,
                                  kClass, L"", WS_POPUP, 0, 0, 1, 1, owner, nullptr, g_module, nullptr);
        if (!window) {
            Wh_Log(L"Overlay creation failed (%lu)", GetLastError());
            return;
        }
    }
    int w = Width(r), h = Height(r);
    if (radius) {
        HRGN clip = CreateRoundRectRgn(0, 0, w + 1, h + 1, radius * 2, radius * 2);
        if (clip && !SetWindowRgn(window, clip, FALSE)) DeleteObject(clip);
    }
    if (!Render(window, r)) {
        Wh_Log(L"Overlay rendering failed");
        return;
    }
    // A color change in Windhawk must not lift an owned popup above Windhawk.
    UINT flags = SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW |
                 SWP_NOSIZE | SWP_NOMOVE;
    if (owner && GetForegroundWindow() != owner) flags |= SWP_NOZORDER;
    SetWindowPos(window, window == g_tip ? HWND_TOPMOST : HWND_TOP,
                 0, 0, 0, 0, flags);
}

void ShowTip(RECT anchor) {
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(MonitorFromRect(&anchor, MONITOR_DEFAULTTONEAREST), &info)) return;
    int dpi = GetDpiForWindow(g_badgeHover ? g_badge : GetShellWindow());
    if (!dpi) dpi = 96;
    int pad = MulDiv(10, dpi, 96);
    g_tipText.SetSize(MulDiv(14, dpi, 96));
    g_tipText.transparent = g_settings.tooltipTransparent;
    g_tipText.fg = g_settings.tooltipText;
    g_tipText.bg = g_settings.tooltipBackground;
    int w = g_tipText.Fit(Width(info.rcWork), pad);
    int h = MulDiv(32, dpi, 96);
    if (w <= 0) return;
    int x = std::clamp(int((anchor.left + anchor.right - w) / 2),
                       int(info.rcWork.left), int(info.rcWork.right) - w);
    int y = anchor.top - h - pad;
    if (y < info.rcWork.top) y = anchor.bottom + pad;
    y = std::min(y, int(info.rcWork.bottom) - h);
    Place(g_tip, nullptr, {x, y, x + w, y + h}, pad * 4 / 5);
}

// Hover is detected on the underlying app. The whole label stays clickable
// through its transparent areas and its painted glyphs alike.
void CheckBadgeHover() {
    HWND badge = g_hoverTarget.load();
    POINT p{};
    RECT r{};
    if (!badge || !IsWindowVisible(badge) || !GetCursorPos(&p) ||
        !GetWindowRect(badge, &r) || !PtInRect(&r, p) ||
        GetAncestor(WindowFromPoint(p), GA_ROOT) != g_host) {
        if (g_badgeHover) HideTip();
        g_hoverPosted.store(false);
    } else if (!g_badgeHover) {
        if (SetTimer(g_worker.load(), T_BADGE_HOVER, 140, nullptr)) {
            g_badgeHover = true;
            ShowTip(r);
        } else {
            g_hoverPosted.store(false);
        }
    }
}

void DrawLayout() {
    RECT b = g_layout.profile;
    int h = Height(b);
    if (!h || !g_layout.textRight) {
        g_hoverTarget.store(nullptr);
        Hide(g_badge);
        if (g_badgeHover) HideTip();
        return;
    }
    int x = g_layout.textRight + h / 4;
    int available = b.right - x - h / 10;
    int height = MulDiv(22, h, 32);
    int top = MidY(b) - height / 2;
    g_appText.SetSize(MulDiv(13, h, 32));
    g_appText.transparent = g_settings.statusTransparent;
    g_appText.fg = g_settings.statusText;
    g_appText.bg = g_settings.statusBackground;
    // A fixed inset keeps the number of visible characters monotonic as
    // the divider moves. Fit shrinks the padding around a lone ellipsis.
    int width = g_appText.Fit(available, h / 5);
    if (!g_host || !IsWindowVisible(g_host) || IsIconic(g_host)) return;
    RECT badge{x, top, x + width, top + height};
    Place(g_badge, g_host, badge, height / 3);
    g_hoverTarget.store(width && g_appText.clipped ? g_badge : nullptr);
    if (g_badgeHover) {
        if (width && g_appText.clipped) ShowTip(badge);
        else HideTip();
    }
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
bool decorated, requested;
RECT hoverRect;
UINT renderedDpi;

void NotifyWorker(UINT message) {
    if (HWND worker = g_worker.load()) {
        PostMessageW(worker, message, 0, 0);
    }
}

void ClearSaved() {
    if (saved.hIcon) {
        DestroyIcon(saved.hIcon);
    }
    saved = {};
}

BOOL WINAPI Observe(DWORD action, PNOTIFYICONDATAW icon) {
    BOOL ok = original(action, icon);
    if (!ok || !icon || icon->cbSize < NOTIFYICONDATAW_V1_SIZE ||
        (action != NIM_ADD && action != NIM_MODIFY &&
         action != NIM_DELETE && action != NIM_SETVERSION)) {
        return ok;
    }

    DWORD error = GetLastError();
    DWORD pid = 0;
    GetWindowThreadProcessId(icon->hWnd, &pid);
    // Some apps use the same API to send transient balloon notifications.
    bool candidate = (action == NIM_ADD || action == NIM_MODIFY) &&
                     (icon->uFlags & (NIF_MESSAGE | NIF_ICON)) &&
                     !(icon->uFlags & NIF_INFO);
    AcquireSRWLockExclusive(&lock);
    bool match = saved.hWnd && saved.hWnd == icon->hWnd &&
                 saved.uID == icon->uID;
    if (pid == GetCurrentProcessId() && !stopping &&
        (match || (!saved.hWnd && candidate))) {
        if (action == NIM_DELETE) {
            ClearSaved();
        } else if (action == NIM_SETVERSION) {
            if (icon->cbSize >= NOTIFYICONDATAW_V2_SIZE) {
                saved.uVersion = icon->uVersion;
            }
        } else {
            if (action == NIM_ADD) {
                ClearSaved();
                // The initial tip is known, even when the app starts with none.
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
            if (icon->uFlags & NIF_MESSAGE) {
                saved.uCallbackMessage = icon->uCallbackMessage;
            }
            if (icon->uFlags & NIF_ICON) {
                if (saved.hIcon) {
                    DestroyIcon(saved.hIcon);
                }
                saved.hIcon = icon->hIcon ? CopyIcon(icon->hIcon) : nullptr;
            }
            if (icon->uFlags & NIF_TIP) {
                saved.uFlags = (saved.uFlags & NIF_GUID) | NIF_TIP |
                               (icon->uFlags & NIF_SHOWTIP);
                size_t count = icon->cbSize >= NOTIFYICONDATAW_V2_SIZE ? 128 : 64;
                wcsncpy_s(saved.szTip, icon->szTip, count - 1);
            }
        }
        if (!queued && g_worker.load()) {
            queued = true;
            NotifyWorker(WM_TRAY_CHANGED);
        }
    }
    ReleaseSRWLockExclusive(&lock);
    SetLastError(error);
    return ok;
}

bool Install() {
    stopping = queued = decorated = requested = false;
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
    digit(question,20)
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

void drawNumerals(std::wstring_view glyph, float* coverage, int size) {
    const int height = static_cast<int>(std::lround(size*.75));
    const int top = (size-height)/2;
    const double sy = height/32.0;
    const int gap = (std::max)(1, size/16);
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

HICON NumberIcon(int remaining, UINT dpi) {
    using namespace numerals;
    wchar_t text[4] = L"?";
    if (remaining >= 0) swprintf_s(text, L"%d", std::min(remaining, 100));
    const COLORREF fg = g_settings.overlayText;
    const COLORREF bg = g_settings.overlayBackground;
    const int size = std::clamp(GetSystemMetricsForDpi(SM_CXSMICON, dpi), 16, 128);
    const size_t count = static_cast<size_t>(size) * size;
    auto* coverage = new(std::nothrow) float[count]();
    if (!coverage) return nullptr;
    drawNumerals(text, coverage, size);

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

void Apply(bool enabled, bool shutdown) {
    if (!original) return;
    AcquireSRWLockExclusive(&lock);
    queued = false;
    stopping = shutdown;
    NOTIFYICONDATAW data = saved;
    if (shutdown) {
        // Move our last copy to the restoring call. Do not depend on another
        // GDI allocation succeeding during unload.
        saved = {};
    } else {
        data.hIcon = data.hIcon && (enabled || decorated) ? CopyIcon(data.hIcon) : nullptr;
    }
    ReleaseSRWLockExclusive(&lock);

    if (!enabled) requested = false;
    bool complete = data.hIcon && data.uCallbackMessage && (data.uFlags & NIF_TIP);
    HWND target = enabled && complete ? data.hWnd : nullptr;
    if (subclassed && subclassed != target) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(subclassed, Callback);
        subclassed = nullptr;
        EndHover();
    }
    if (target && !subclassed &&
        WindhawkUtils::SetWindowSubclassFromAnyThread(target, Callback, 0)) {
        subclassed = target;
    }
    if (enabled && !requested && !complete) {
        requested = true;
        RequestIcon();
    }
    if (data.hIcon && (data.uFlags & NIF_TIP) && (target || decorated)) {
        UINT dpi = target ? IconDpi() : 0;
        HICON replacement = target ? NumberIcon(g_left, dpi) : nullptr;
        HICON base = data.hIcon;
        data.uFlags |= NIF_ICON | NIF_TIP;
        if (replacement) {
            data.hIcon = replacement;
            data.uFlags &= ~NIF_SHOWTIP;
            if (subclassed) {
                data.szTip[0] = 0;
            } else {
                wcscpy_s(data.szTip, g_status);
                data.uFlags |= NIF_SHOWTIP;
            }
        }
        if (original(NIM_MODIFY, &data)) {
            decorated = replacement != nullptr;
            renderedDpi = decorated ? dpi : 0;
        } else if (decorated && !replacement) {
            // The shell may have restarted between capture and restoration.
            RequestIcon();
            decorated = false;
        }
        if (replacement) DestroyIcon(replacement);
        data.hIcon = base;
    } else if (!data.hWnd) {
        decorated = false;
    } else if (!enabled && decorated) {
        // A failed icon copy must not strand our replacement or suppress the tip.
        RequestIcon();
        decorated = false;
    }
    if (data.hIcon) DestroyIcon(data.hIcon);
    BeginHover();
}

void Update() {
    Apply(g_settings.trayOverlay, false);
}

void CheckDpi() {
    if (g_settings.trayOverlay && decorated && renderedDpi != IconDpi()) Update();
}

void Start() {
    Update();
}

void Message(UINT msg) {
    if (msg == WM_TRAY_CHANGED) Update();
    if (msg == WM_TRAY_HOVER) BeginHover();
}

void Shutdown() {
    Apply(false, true);
    EndHover();
    decorated = requested = false;
    renderedDpi = 0;
}

}  // namespace tray

constexpr UINT WM_REFLOW = WM_APP + 4;
constexpr UINT WM_SELECT_HOST = WM_APP + 5;
constexpr UINT WM_MOVED = WM_APP + 6;
IUIAutomation* g_automation;
int g_retries, g_misses;
std::atomic<bool> g_wakeOnInput{}, g_closing{};
HWND g_render;
usage::Request* g_request;
int64_t g_slot = -1;
std::atomic<int> g_sidebarEdge{};
std::atomic<bool> g_sidebarPress{};

// Re-measure only after a window change or a possible sidebar interaction.
// No network work takes place here or on the application's UI thread.
void Reflow(UINT delay, int retries = 0) {
    g_wakeOnInput.store(false);
    g_retries = std::max(g_retries, retries);
    SetTimer(g_worker.load(), T_LAYOUT, delay, nullptr);
}

void ForgetLayout() {
    g_sidebarEdge.store(0);
    g_layout = {};
    DrawLayout();
}

// Keep the last good position through transient failures. An occluded
// sidebar and a collapsed sidebar require different handling.
void ProbeFailed(Probe state, RECT client) {
    if (state == Probe::Missing) ++g_misses;
    else g_misses = 0;
    if (g_misses >= 2 || !EqualRect(&client, &g_layout.client)) ForgetLayout();
    if (g_misses == 1 && g_layout.textRight && g_retries == 0) g_retries = 1;
    if (g_retries > 0) {
        --g_retries;
        UINT delay = state == Probe::Covered ? 1350 : (g_retries >= 3 ? 350 : 850);
        SetTimer(g_worker.load(), T_LAYOUT, delay, nullptr);
    } else {
        // Stop polling. The next activation or pointer input wakes discovery.
        g_wakeOnInput.store(state != Probe::Missing);
    }
}

void Measure() {
    KillTimer(g_worker.load(), T_LAYOUT);
    RECT client = ClientArea(g_host);
    if (IsRectEmpty(&client)) {
        ForgetLayout();
        return;
    }
    RECT previous{};
    if (g_badge && IsWindowVisible(g_badge)) GetWindowRect(g_badge, &previous);
    Layout next{};
    Probe state = Locate(g_automation, g_host, previous, g_layout, next);
    if (state != Probe::Ready) {
        ProbeFailed(state, client);
        return;
    }
    g_layout = next;
    g_misses = g_retries = 0;
    g_wakeOnInput.store(false);
    POINT edge{next.profile.right + 5 * Height(next.profile), MidY(next.profile)};
    ScreenToClient(g_host, &edge);
    g_sidebarEdge.store(edge.x);
    DrawLayout();
}

bool HaveLayout() {
    RECT now = ClientArea(g_host);
    return g_layout.textRight && !IsRectEmpty(&now) && EqualRect(&now, &g_layout.client);
}

void DisplayChanged() {
    tray::Update();
    if (HaveLayout()) DrawLayout();
    else if (g_host) Reflow(120, 3);
}

void ApplySettings(Settings next) {
    Settings old = g_settings;
    g_settings = next;
    // A slider change replaces the timer without re-reading the account.
    // A queued tick from the old schedule will see the current slot.
    if (old.intervalMinutes != next.intervalMinutes) g_slot = ArmUpdate();
    bool tipChanged = old.tooltipText != next.tooltipText ||
                      old.tooltipBackground != next.tooltipBackground ||
                      old.tooltipTransparent != next.tooltipTransparent;
    if (old.trayOverlay != next.trayOverlay || old.overlayText != next.overlayText ||
        old.overlayBackground != next.overlayBackground ||
        old.overlayTransparent != next.overlayTransparent || tipChanged) tray::Update();
    if (!HaveLayout()) {
        Reflow(100, 5);
        return;
    }
    if (old.statusText != next.statusText || old.statusBackground != next.statusBackground ||
        old.statusTransparent != next.statusTransparent || (tipChanged && g_badgeHover)) {
        DrawLayout();
    }
}

void Post(UINT msg) {
    if (!g_closing.load()) {
        if (HWND hwnd = g_worker.load()) PostMessageW(hwnd, msg, 0, 0);
    }
}

LRESULT CALLBACK WatchWindow(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR main) {
    switch (msg) {
        case WM_ACTIVATE:
            if (main && LOWORD(wp) != WA_INACTIVE) Post(WM_SELECT_HOST);
            break;
        case WM_SETFOCUS:
            Post(WM_SELECT_HOST);
            break;
        case WM_MOUSEMOVE: {
            if (g_wakeOnInput.load() && g_wakeOnInput.exchange(false)) Post(WM_SELECT_HOST);
            HWND badge = g_hoverTarget.load();
            if (badge && !g_hoverPosted.load()) {
                RECT r{};
                POINT p{};
                if (GetWindowRect(badge, &r) && GetCursorPos(&p) && PtInRect(&r, p) &&
                    !g_hoverPosted.exchange(true)) Post(WM_BADGE_HOVER);
            }
            break;
        }
        case WM_SIZE:
        case WM_MOVE:
        case WM_SHOWWINDOW:
        case WM_DPICHANGED:
        case WM_EXITSIZEMOVE:
            if (main) Post(WM_MOVED);
            break;
        case WM_NCDESTROY:
            Post(WM_SELECT_HOST);
            break;
        case WM_LBUTTONDOWN: {
            // Include the right-hand buttons and the resize divider. A drag
            // can end far outside the sidebar, so remember where it began.
            POINT p{short(LOWORD(lp)), short(HIWORD(lp))};
            HWND root = GetAncestor(hwnd, GA_ROOT);
            if (root != hwnd) MapWindowPoints(hwnd, root, &p, 1);
            int edge = g_sidebarEdge.load();
            g_sidebarPress.store(!edge || p.x <= edge);
            break;
        }
        case WM_LBUTTONUP:
        case WM_CAPTURECHANGED:
            if (g_sidebarPress.exchange(false)) Post(WM_REFLOW);
            break;
        case WM_PARENTNOTIFY:
            if (main && LOWORD(wp) == WM_CREATE) Post(WM_SELECT_HOST);
            break;
        case WM_POINTERUP:
        case WM_THEMECHANGED:
            Post(WM_REFLOW);
            break;
        case WM_KEYUP:
            if (wp == VK_ESCAPE || wp == VK_F11 ||
                ((wp == 'B' || wp == 'S' || wp == VK_OEM_MINUS ||
                  wp == VK_OEM_PLUS || wp == '0') && (GetKeyState(VK_CONTROL) & 0x8000)))
                Post(WM_REFLOW);
            break;
        case WM_MOUSEWHEEL:
            if (GET_KEYSTATE_WPARAM(wp) & MK_CONTROL) Post(WM_REFLOW);
            break;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

bool IsMainWindow(HWND h) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid != GetCurrentProcessId() || !IsWindowVisible(h) || IsIconic(h) ||
        GetWindow(h, GW_OWNER)) return false;
    wchar_t cls[80];
    RECT r{};
    return GetClassNameW(h, cls, ARRAYSIZE(cls)) &&
           !_wcsicmp(cls, L"Chrome_WidgetWin_1") && GetClientRect(h, &r) &&
           Width(r) >= 340 && Height(r) >= 220;
}

BOOL CALLBACK Largest(HWND h, LPARAM param) {
    if (IsMainWindow(h)) {
        auto& best = *reinterpret_cast<HWND*>(param);
        RECT a{}, b{};
        GetClientRect(h, &a);
        if (best) GetClientRect(best, &b);
        if (Width(a) * Height(a) > Width(b) * Height(b)) best = h;
    }
    return TRUE;
}

void DestroyOverlay(HWND& h) {
    if (h && IsWindow(h)) DestroyWindow(h);
    h = nullptr;
}

void Detach() {
    if (g_render && IsWindow(g_render))
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(g_render, WatchWindow);
    if (g_host && IsWindow(g_host))
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(g_host, WatchWindow);
    ForgetLayout();
    DestroyOverlay(g_badge);
    g_host = g_render = nullptr;
    g_wakeOnInput.store(false);
    g_sidebarPress.store(false);
    g_misses = g_retries = 0;
}

void SelectHost() {
    HWND h = GetForegroundWindow();
    if (!IsMainWindow(h)) {
        h = nullptr;
        EnumWindows(Largest, reinterpret_cast<LPARAM>(&h));
    }
    if (h != g_host) {
        Detach();
        g_host = h;
        if (h) WindhawkUtils::SetWindowSubclassFromAnyThread(h, WatchWindow, 1);
    }
    if (!h) return;
    HWND render = FindWindowExW(h, nullptr, L"Chrome_RenderWidgetHostHWND", nullptr);
    if (render != g_render) {
        if (g_render && IsWindow(g_render))
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(g_render, WatchWindow);
        g_render = render;
        if (render) WindhawkUtils::SetWindowSubclassFromAnyThread(render, WatchWindow, 0);
    }
    Reflow(100, 6);
}

void CALLBACK OnWindow(HWINEVENTHOOK, DWORD event, HWND h, LONG object,
                       LONG child, DWORD, DWORD) {
    if (!h || object != OBJID_WINDOW || child != CHILDID_SELF) return;
    if (event == EVENT_SYSTEM_FOREGROUND || IsMainWindow(h) || h == g_host)
        Post(WM_SELECT_HOST);
}

void RefreshInterval() {
    int64_t slot = ArmUpdate();
    if (slot != g_slot) {
        g_slot = slot;
        g_request->Begin(usage::ServerPath());
    } else if (g_left >= 0) {
        Publish(g_weekly);
    }
}

LRESULT CALLBACK WindowProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (h != g_worker.load()) {
        if (msg == WM_NCDESTROY) {
            if (h == g_badge) {
                g_badge = nullptr;
                g_hoverTarget.store(nullptr);
            }
            if (h == g_tip) g_tip = nullptr;
        }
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
            } else if (wp == T_LAYOUT) {
                Measure();
            } else if (wp == T_HOVER) {
                tray::Tick();
            } else if (wp == T_BADGE_HOVER) {
                CheckBadgeHover();
            }
            return 0;
        case WM_TRAY_CHANGED:
        case WM_TRAY_HOVER:
            tray::Message(msg);
            return 0;
        case WM_BADGE_HOVER:
            CheckBadgeHover();
            return 0;
        case WM_SETTINGS:
            ApplySettings(ReadSettings());
            return 0;
        case WM_SELECT_HOST:
            SelectHost();
            return 0;
        case WM_MOVED:
            if (!HaveLayout()) ForgetLayout();
            Reflow(120, 3);
            return 0;
        case WM_REFLOW:
            Reflow(280, 1);
            return 0;
        case WM_TIMECHANGE:
            RefreshInterval();
            return 0;
        case WM_POWERBROADCAST:
            if (wp == PBT_APMRESUMEAUTOMATIC || wp == PBT_APMRESUMESUSPEND) {
                RefreshInterval();
                Post(WM_SELECT_HOST);
            }
            return TRUE;
        case WM_DISPLAYCHANGE:
        case WM_SETTINGCHANGE:
            tray::CheckDpi();
            Post(WM_SELECT_HOST);
            return 0;
        case WM_CLOSE:
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

void Run(HWND h) {
    usage::Request request;
    g_request = &request;
    ComPtr<IUIAutomation2> automation;
    if (SUCCEEDED(CoCreateInstance(__uuidof(CUIAutomation8), nullptr, CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(&automation)))) {
        automation->put_ConnectionTimeout(1000);
        automation->put_TransactionTimeout(1200);
        g_automation = automation.Get();
    } else {
        Wh_Log(L"UI Automation unavailable. The sidebar cannot be located");
    }
    g_settings = ReadSettings();
    g_worker.store(h);
    HWINEVENTHOOK shown = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_HIDE, nullptr,
        OnWindow, GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK active = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
        nullptr, OnWindow, GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
    if (!shown || !active) Wh_Log(L"Window event registration incomplete");
    tray::Start();
    SelectHost();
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
    if (active) UnhookWinEvent(active);
    if (shown) UnhookWinEvent(shown);
    for (UINT timer : {T_UPDATE, T_READ, T_LAYOUT, T_HOVER, T_COUNTDOWN, T_BADGE_HOVER})
        KillTimer(h, timer);
    g_hoverTarget.store(nullptr);
    HideTip();
    tray::Shutdown();
    Detach();
#if __has_include(<windhawk_tool_mod.h>)
    // Windhawk 2.0 also tracks subclasses. The calls above remove each one on 1.x and 2.0.
    WindhawkUtils::RemoveAllWindowSubclasses();
#endif
    DestroyOverlay(g_tip);
    g_appText.Free();
    g_tipText.Free();
    request.Close();
    g_worker.store(nullptr);
    g_automation = nullptr;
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

BOOL Wh_ModInit() {
    // Only the desktop browser process owns the sidebar and notification icon.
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
    if (!tray::Install()) Wh_Log(L"Tray API hook unavailable. Sidebar only");
    return TRUE;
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
    Post(WM_SETTINGS);
}
