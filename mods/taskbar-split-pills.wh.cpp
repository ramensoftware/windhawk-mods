// ==WindhawkMod==
// @id              taskbar-split-pills
// @name            Taskbar Split Pills (Dynamic Info, Audio & Cards)
// @description     Adds a gradient taskbar info capsule (network speed, weather, date, highlighted clock with hover cards) and a reactive audio spectrum, media controller, and notification preview.
// @version         1.0.0
// @author          tashrif
// @github          https://github.com/tashrifakon
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lgdiplus -liphlpapi -lwinhttp -lole32 -luuid -lgdi32 -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Split Pills

A modern, glassy Windows 11 taskbar enhancement running safely in a dedicated Windhawk tool process (`windhawk.exe`) without hooking `explorer.exe`.

### Why a separate mod?
While individual mods exist for clock formatting, network speed, media controls, or weather, **Taskbar Split Pills** unifies them into a single cohesive dual-capsule design with interactive, animated hover cards (per-app live network traffic + 30-day totals, 24-hour weather forecast curve, scrollable calendar, and mic/camera privacy indicators).

### Features
- **Right Info Capsule:** Displays live Download (`↓` Gold) & Upload (`↑` Cyan) speed, Temperature, Date, and a **Pill-in-Pill highlighted Clock** (`Clock > Internet > Date > Temp` visual hierarchy).
- **Interactive Hover Cards:**
  - **Network Card:** Real-time smoothed speed graph, per-app active traffic list with icons, and persistent 30-day total usage (`Today` / `30d`).
  - **Weather Card:** Automatic location detection (or custom city), dynamic weather illustration, and scrollable 24-hour temperature forecast curve.
  - **Clock + Calendar Card:** Bold digital clock with a mouse-wheel scrollable monthly calendar.
- **Left Reactive Zone:**
  - **32-Band Real-Time Audio Spectrum:** WASAPI Loopback FFT equalizer anchored to the taskbar bottom with dynamic peak coloring.
  - **Media Controller Hover Card:** Playing app thumbnail, Play/Pause/Prev/Next controls, and per-app volume slider.
  - **Live Event Pills:** Smooth center-expanding preview for **new Windows notifications**, **clipboard copies** (automatically skips sensitive password-manager entries), and **Mic / Camera privacy indicators**.

### Network Access & Local Storage Disclosure
- **Network requests (only when "Show Temperature in Right Pill" is enabled):**
  - `ipwho.is`: receives your IP address to auto-detect city/coordinates when *Weather City* is blank (or if city lookup fails).
  - `geocoding-api.open-meteo.com`: receives your configured *Weather City* name.
  - `api.open-meteo.com`: receives latitude/longitude to fetch weather and 24-hour forecast.
  - Runs once at startup (retrying every 30 s until first success) and then every 10 minutes. Turning off **Show Temperature in Right Pill** disables all network requests.
- **Local storage:** Saves daily network totals in `net_usage.txt` inside Windhawk's dedicated mod storage folder (`Wh_GetModStoragePath`), which is automatically removed when the mod is uninstalled.

### Recommended Setup
1. Optionally hide the default Windows corner clock: *Right-click clock -> Adjust date and time -> Show time and date in the system tray -> Off*.
2. Works alongside **Windows 11 Taskbar Styler** and **Taskbar height and icon size**.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- RightZoneEnabled: true
  $name: Enable Right Info Pill
  $description: Always show live network speed, temperature, date, and clock between taskbar icons and the system tray.
- LeftZoneEnabled: true
  $name: Enable Left Reactive Pill
  $description: Show mic/camera privacy dots, media controller card, and live audio visualizer bars on the left side of the taskbar.
- ClipboardPreviewEnabled: true
  $name: Show Clipboard Copy Preview
  $description: Briefly preview copied text on the taskbar (automatically ignores password-manager/sensitive entries).
- NotificationPreviewEnabled: true
  $name: Show Notification Preview
  $description: Briefly preview incoming Windows toast notifications on the taskbar.
- WeatherCity: ""
  $name: Weather City (optional)
  $description: Leave blank to auto-detect location via ipwho.is, or enter a city name (e.g. Dhaka).
- WeatherFahrenheit: false
  $name: Use Fahrenheit
- ShowDate: true
  $name: Show Date in Right Pill
- ShowTemp: true
  $name: Show Temperature in Right Pill
  $description: Also controls weather fetching; turn off to disable all external weather/location requests.
- ShowSeconds: false
  $name: Show Seconds in Clock
- PillBgHex: ""
  $name: Custom Pill Background Color (optional hex, e.g. #161822)
  $description: Leave blank for the default Warm Amber-Plum-Slate gradient, or enter a 6-digit hex color.
- BorderHex: ""
  $name: Custom Pill Border Color (optional hex, e.g. #FACC15)
  $description: Leave blank for the default Gold-Lavender rim, or enter a 6-digit hex color.
- PillOpacity: 235
  $name: Pill Opacity (0-255)
- VerticalInset: 3
  $name: Vertical Margin Inside Taskbar (px)
- TrayGap: 10
  $name: Gap Between Right Pill and System Tray (px)
- LeftMargin: 12
  $name: Gap From Left Screen Edge (px)
- HideInFullscreen: true
  $name: Hide Automatically in Fullscreen Apps
*/
// ==/WindhawkModSettings==

#include <winsock2.h>
#include <ws2ipdef.h>
#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#include <iphlpapi.h>
#include <netioapi.h>
#include <winhttp.h>
#include <mmdeviceapi.h>
#include <mmreg.h>
#include <audioclient.h>
#include <audiopolicy.h>
#include <endpointvolume.h>
#include <shellapi.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <vector>

BOOL WhTool_ModInit();
void WhTool_ModSettingsChanged();
void WhTool_ModUninit();

namespace {

// Settings
struct ModSettings {
    bool rightEnabled = true;
    bool leftEnabled = true;
    bool clipboardEnabled = true;
    bool notificationEnabled = true;
    std::wstring weatherCity;
    bool fahrenheit = false;
    bool showDate = true;
    bool showTemp = true;
    bool showSeconds = false;
    bool hasCustomBg = false;
    bool hasCustomBorder = false;
    COLORREF bgColor = RGB(11, 11, 14);
    COLORREF borderColor = RGB(85, 88, 102);
    int opacity = 235;
    int verticalInset = 3;
    int trayGap = 10;
    int leftMargin = 12;
    bool hideInFullscreen = true;
};

std::mutex g_settingsMtx;
ModSettings g_settings;

std::atomic<bool> g_running{false};
[[clang::no_destroy]] std::optional<std::thread> g_worker;
[[clang::no_destroy]] std::optional<std::thread> g_weatherThread;
[[clang::no_destroy]] std::optional<std::thread> g_thumbThread;
std::atomic<HINTERNET> g_weatherSession{nullptr};
HMODULE g_modInstance = nullptr;
HWND g_rightHwnd = nullptr;
HWND g_leftHwnd = nullptr;
HWND g_weatherHwnd = nullptr;
HWND g_clockHwnd = nullptr;
HWND g_netHwnd = nullptr;
HWND g_leftCardHwnd = nullptr;
HWND g_eventHwnd = nullptr;
ULONG_PTR g_gdipToken = 0;

// Smooth open/close animation state for hover cards (Network / Weather / Clock)
struct CardAnimState {
    float raw = 0.0f;          // linear 0..1 progress
    bool targetOpen = false;
    int anchorX = 0;
    int anchorTop = 0;
    int slideDir = 0;          // -1 from left, +1 from right, 0 pure vertical
    DWORD lastGraceUntil = 0;
};
CardAnimState g_netAnim;
CardAnimState g_weatherAnim;
CardAnimState g_clockAnim;
int g_lastActiveCardIdx = -1;  // 0=Net, 1=Weather, 2=Clock
ULONGLONG g_lastCardFrameMs = 0;

// Smooth center-outward animated Event Pill state (Clipboard / Notification / Mic / Cam)
bool g_prevMicState = false;
bool g_prevCamState = false;
double g_eventStartMs = 0.0;
int g_eventTargetW = 0;
std::wstring g_eventText;
COLORREF g_eventDotColor = RGB(251, 191, 36);
bool g_eventActive = false;

// Exact screen rects of segments inside the Right Pill and Left Pill for hover detection
std::atomic<int> g_leftPillLeft{0};
std::atomic<int> g_leftPillRight{0};
std::atomic<DWORD> g_leftCardGraceUntil{0};
std::atomic<int> g_netLeft{0};
std::atomic<int> g_netRight{0};
std::atomic<int> g_tempLeft{0};
std::atomic<int> g_tempRight{0};
std::atomic<int> g_clockLeft{0};
std::atomic<int> g_clockRight{0};
std::atomic<int> g_pillTop{0};
std::atomic<int> g_pillBottom{0};

struct ActiveNetApp {
    std::wstring name;
    std::wstring exePath;
    double downBps = 0.0;
    double upBps = 0.0;
    int connections = 0;
    bool hasRate = false;
};

std::map<std::wstring, HICON> g_appIconCache;

HICON GetCachedAppIcon(const std::wstring& exePath) {
    if (exePath.empty()) return nullptr;
    auto it = g_appIconCache.find(exePath);
    if (it != g_appIconCache.end()) return it->second;
    // Use ExtractIconExW instead of SHGetFileInfoW to avoid shell/COM re-entrancy crashes inside explorer.exe
    HICON hSmall = nullptr;
    if (ExtractIconExW(exePath.c_str(), 0, nullptr, &hSmall, 1) == 0) {
        hSmall = nullptr;
    }
    if (g_appIconCache.size() > 64) {
        for (auto& [p, hi] : g_appIconCache) {
            if (hi) DestroyIcon(hi);
        }
        g_appIconCache.clear();
    }
    g_appIconCache[exePath] = hSmall;
    return hSmall;
}

// Live telemetry state
struct ForecastSlot {
    std::wstring timeLabel;
    std::wstring temp;
    double tempNum = 20.0;
    int precipProb = 0;
    std::wstring wind;
    int code = 0;      // WMO weather code (Open-Meteo)
    bool isNight = false;
};

int g_weatherScroll = 0;  // 0..18 horizontal scroll offset for 24-hour forecast
int g_calMonthOffset = 0; // -120..120 month offset when scrolling calendar part of Clock card
std::atomic<bool> g_weatherFetching{false};

struct Telemetry {
    double downBps = 0.0;
    double upBps = 0.0;
    std::wstring tempText;
    std::wstring tempBig = L"--\x00B0";
    std::wstring weatherCity = L"Local";
    std::wstring weatherCond = L"Clear";
    std::wstring weatherHumidity = L"--";
    std::wstring weatherWind = L"--";
    std::wstring weatherFeels = L"--";
    std::wstring weatherHigh = L"--\x00B0";
    std::wstring weatherLow = L"--\x00B0";
    std::vector<ForecastSlot> forecast;
    std::array<double, 40> downHist{};
    std::array<double, 40> upHist{};
    int histIdx = 0;
    std::vector<ActiveNetApp> netApps;
    ULONG64 todayBytes = 0;
    ULONG64 month30Bytes = 0;
    bool weatherIsDay = true;
    bool hasTemp = false;
    bool micActive = false;
    bool camActive = false;
    float audioPeak = 0.0f;
};

DWORD g_lastClipSeq = 0;

std::mutex g_telMtx;
Telemetry g_tel;

struct AdapterPrev {
    ULONG64 inOctets = 0;
    ULONG64 outOctets = 0;
    bool primed = false;
};
std::map<ULONG64, AdapterPrev> g_adapters;
DWORD g_lastNetTick = 0;

// Helpers
std::wstring GetStringSetting(PCWSTR name) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring out = raw ? raw : L"";
    if (raw) Wh_FreeStringSetting(raw);
    return out;
}

COLORREF ParseHexColor(const std::wstring& s, COLORREF fallback) {
    std::wstring hex = s;
    if (!hex.empty() && hex[0] == L'#') hex.erase(0, 1);
    if (hex.size() != 6) return fallback;
    unsigned int val = 0;
    if (swscanf_s(hex.c_str(), L"%x", &val) != 1) return fallback;
    return RGB((val >> 16) & 0xFF, (val >> 8) & 0xFF, val & 0xFF);
}

void LoadSettings() {
    ModSettings s;
    s.rightEnabled = Wh_GetIntSetting(L"RightZoneEnabled") != 0;
    s.leftEnabled = Wh_GetIntSetting(L"LeftZoneEnabled") != 0;
    s.clipboardEnabled = Wh_GetIntSetting(L"ClipboardPreviewEnabled") != 0;
    s.notificationEnabled = Wh_GetIntSetting(L"NotificationPreviewEnabled") != 0;
    s.weatherCity = GetStringSetting(L"WeatherCity");
    s.fahrenheit = Wh_GetIntSetting(L"WeatherFahrenheit") != 0;
    s.showDate = Wh_GetIntSetting(L"ShowDate") != 0;
    s.showTemp = Wh_GetIntSetting(L"ShowTemp") != 0;
    s.showSeconds = Wh_GetIntSetting(L"ShowSeconds") != 0;
    const std::wstring bgHex = GetStringSetting(L"PillBgHex");
    const std::wstring bdHex = GetStringSetting(L"BorderHex");
    s.hasCustomBg = !bgHex.empty() && ParseHexColor(bgHex, RGB(0, 0, 0)) != RGB(0, 0, 0) || (bgHex == L"#000000" || bgHex == L"000000");
    s.bgColor = ParseHexColor(bgHex, RGB(11, 11, 14));
    s.hasCustomBorder = !bdHex.empty() && (ParseHexColor(bdHex, RGB(0, 0, 0)) != RGB(0, 0, 0) || bdHex == L"#000000" || bdHex == L"000000");
    s.borderColor = ParseHexColor(bdHex, RGB(85, 88, 102));
    s.opacity = std::clamp(Wh_GetIntSetting(L"PillOpacity"), 40, 255);
    s.verticalInset = std::clamp(Wh_GetIntSetting(L"VerticalInset"), 2, 16);
    s.trayGap = std::clamp(Wh_GetIntSetting(L"TrayGap"), 2, 60);
    s.leftMargin = std::clamp(Wh_GetIntSetting(L"LeftMargin"), 4, 80);
    s.hideInFullscreen = Wh_GetIntSetting(L"HideInFullscreen") != 0;
    std::lock_guard<std::mutex> lock(g_settingsMtx);
    g_settings = std::move(s);
}

ModSettings CopySettings() {
    std::lock_guard<std::mutex> lock(g_settingsMtx);
    return g_settings;
}

std::wstring FormatRate(double bps) {
    wchar_t buf[32] = {};
    if (bps < 0.0) bps = 0.0;
    if (bps >= 1024.0 * 1024.0 * 1024.0) {
        swprintf_s(buf, L"%.1fGB/s", bps / (1024.0 * 1024.0 * 1024.0));
    } else if (bps >= 1024.0 * 1024.0) {
        swprintf_s(buf, L"%.1fMB/s", bps / (1024.0 * 1024.0));
    } else if (bps >= 1024.0) {
        swprintf_s(buf, L"%.1fKB/s", bps / 1024.0);
    } else {
        swprintf_s(buf, L"%.0fB/s", bps);
    }
    return buf;
}

// Persistent 30-day rolling data usage tracker (%LocalAppData%\TaskbarSplitPills\net_usage.txt)
struct DailyUsage {
    ULONG64 downBytes = 0;
    ULONG64 upBytes = 0;
};
std::map<std::string, DailyUsage> g_dailyUsage;
DWORD g_lastUsageSave = 0;
bool g_usageLoaded = false;

std::wstring GetUsageFilePath() {
    wchar_t dirBuf[MAX_PATH] = {};
    const size_t n = Wh_GetModStoragePath(dirBuf, ARRAYSIZE(dirBuf));
    if (n == 0 || n >= ARRAYSIZE(dirBuf)) return L"";
    CreateDirectoryW(dirBuf, nullptr);
    return std::wstring(dirBuf) + L"\\net_usage.txt";
}

std::string TodayDateKey() {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    char buf[16] = {};
    snprintf(buf, sizeof(buf), "%04u-%02u-%02u", st.wYear, st.wMonth, st.wDay);
    return buf;
}

void PruneAndSumUsage(ULONG64& outToday, ULONG64& out30d) {
    while (g_dailyUsage.size() > 30) {
        g_dailyUsage.erase(g_dailyUsage.begin());
    }
    const std::string today = TodayDateKey();
    outToday = 0;
    out30d = 0;
    for (const auto& [dt, u] : g_dailyUsage) {
        const ULONG64 tot = u.downBytes + u.upBytes;
        out30d += tot;
        if (dt == today) outToday = tot;
    }
}

void SaveDailyNetUsage() {
    std::wstring path = GetUsageFilePath();
    if (path.empty()) return;
    FILE* fp = nullptr;
    if (_wfopen_s(&fp, path.c_str(), L"w") != 0 || !fp) return;
    for (const auto& [dt, u] : g_dailyUsage) {
        fprintf(fp, "%s %llu %llu\n", dt.c_str(), u.downBytes, u.upBytes);
    }
    fclose(fp);
}

void LoadDailyNetUsage() {
    if (g_usageLoaded) return;
    g_usageLoaded = true;
    std::wstring path = GetUsageFilePath();
    if (path.empty()) return;
    FILE* fp = nullptr;
    if (_wfopen_s(&fp, path.c_str(), L"r") != 0 || !fp) return;
    char dstr[32] = {};
    ULONG64 d = 0, u = 0;
    while (fscanf_s(fp, "%31s %llu %llu", dstr, static_cast<unsigned>(sizeof(dstr)), &d, &u) == 3) {
        g_dailyUsage[dstr] = {d, u};
    }
    fclose(fp);
    ULONG64 tBytes = 0, mBytes = 0;
    PruneAndSumUsage(tBytes, mBytes);
    std::lock_guard<std::mutex> lock(g_telMtx);
    g_tel.todayBytes = tBytes;
    g_tel.month30Bytes = mBytes;
}

std::wstring FormatBytesTotal(ULONG64 bytes) {
    wchar_t buf[32] = {};
    const double mb = static_cast<double>(bytes) / (1024.0 * 1024.0);
    if (mb < 1000.0) {
        swprintf_s(buf, L"%.0f MB", mb);
    } else {
        const double gb = static_cast<double>(bytes) / (1024.0 * 1024.0 * 1024.0);
        swprintf_s(buf, gb >= 100.0 ? L"%.1f GB" : L"%.2f GB", gb);
    }
    return buf;
}

// Network speed sampler (GetIfTable2, all hardware adapters)
void SampleNetwork() {
    const DWORD now = GetTickCount();
    const double dt = (g_lastNetTick == 0) ? 0.0 : (now - g_lastNetTick) / 1000.0;
    g_lastNetTick = now;

    MIB_IF_TABLE2* table = nullptr;
    if (GetIfTable2(&table) != NO_ERROR || !table) return;

    std::vector<std::array<uint8_t, 8>> seenMacs;
    ULONG64 deltaIn = 0, deltaOut = 0;

    for (ULONG i = 0; i < table->NumEntries && i < 256; ++i) {
        const MIB_IF_ROW2& r = table->Table[i];
        if (!r.InterfaceAndOperStatusFlags.HardwareInterface ||
            r.InterfaceAndOperStatusFlags.FilterInterface ||
            !r.InterfaceAndOperStatusFlags.ConnectorPresent ||
            r.InterfaceAndOperStatusFlags.EndPointInterface ||
            r.OperStatus != IfOperStatusUp ||
            r.Type == IF_TYPE_SOFTWARE_LOOPBACK ||
            r.Type == IF_TYPE_TUNNEL) {
            continue;
        }
        std::array<uint8_t, 8> mac{};
        memcpy(mac.data(), r.PermanentPhysicalAddress, std::min<size_t>(8, r.PhysicalAddressLength));
        if (std::find(seenMacs.begin(), seenMacs.end(), mac) != seenMacs.end()) continue;
        seenMacs.push_back(mac);

        auto& prev = g_adapters[r.InterfaceLuid.Value];
        if (prev.primed && r.InOctets >= prev.inOctets && r.OutOctets >= prev.outOctets) {
            deltaIn += (r.InOctets - prev.inOctets);
            deltaOut += (r.OutOctets - prev.outOctets);
        }
        prev.inOctets = r.InOctets;
        prev.outOctets = r.OutOctets;
        prev.primed = true;
    }
    FreeMibTable(table);

    if (dt >= 0.25) {
        if (!g_usageLoaded) LoadDailyNetUsage();
        if (deltaIn > 0 || deltaOut > 0) {
            auto& todayEntry = g_dailyUsage[TodayDateKey()];
            todayEntry.downBytes += deltaIn;
            todayEntry.upBytes += deltaOut;
        }
        ULONG64 tBytes = 0, mBytes = 0;
        PruneAndSumUsage(tBytes, mBytes);
        if (now - g_lastUsageSave > 15000) {
            g_lastUsageSave = now;
            SaveDailyNetUsage();
        }

        const double rawDown = static_cast<double>(deltaIn) / dt;
        const double rawUp = static_cast<double>(deltaOut) / dt;
        std::lock_guard<std::mutex> lock(g_telMtx);
        g_tel.downBps = g_tel.downBps * 0.35 + rawDown * 0.65;
        g_tel.upBps = g_tel.upBps * 0.35 + rawUp * 0.65;
        g_tel.todayBytes = tBytes;
        g_tel.month30Bytes = mBytes;
        g_tel.downHist[g_tel.histIdx % 40] = g_tel.downBps;
        g_tel.upHist[g_tel.histIdx % 40] = g_tel.upBps;
        g_tel.histIdx = (g_tel.histIdx + 1) % 40;
    }
}

// Real per-app live bytes/s via Windows 11 24H2 ProcessNetworkIoCounters (114)
// Falls back cleanly to active TCP connection count on older Windows builds.
using NtQueryInfoProcFn = LONG(NTAPI*)(HANDLE, ULONG, PVOID, ULONG, PULONG);
struct WhNetIoCounters {
    ULONGLONG bytesIn;
    ULONGLONG bytesOut;
};
struct PidNetPrev {
    ULONGLONG inBytes = 0;
    ULONGLONG outBytes = 0;
    bool primed = false;
    DWORD lastSeen = 0;
};
NtQueryInfoProcFn g_ntQueryProc = nullptr;
bool g_perAppRateSupported = false;
bool g_perAppProbed = false;
std::map<DWORD, PidNetPrev> g_pidNetPrev;
DWORD g_lastAppNetTick = 0;

void ProbePerAppNetSupport() {
    if (g_perAppProbed) return;
    g_perAppProbed = true;
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (!ntdll) return;
    g_ntQueryProc = reinterpret_cast<NtQueryInfoProcFn>(reinterpret_cast<void*>(GetProcAddress(ntdll, "NtQueryInformationProcess")));
    if (!g_ntQueryProc) return;
    WhNetIoCounters probe{};
    ULONG len = 0;
    if (g_ntQueryProc(GetCurrentProcess(), 114, &probe, sizeof(probe), &len) >= 0 && len >= sizeof(probe)) {
        g_perAppRateSupported = true;
    }
}

void SampleActiveNetApps() {
    ProbePerAppNetSupport();

    const DWORD now = GetTickCount();
    const double dt = (g_lastAppNetTick == 0) ? 0.0 : (now - g_lastAppNetTick) / 1000.0;
    g_lastAppNetTick = now;

    DWORD size = 0;
    GetExtendedTcpTable(nullptr, &size, FALSE, AF_INET, TCP_TABLE_OWNER_PID_CONNECTIONS, 0);
    if (size == 0) return;

    std::vector<BYTE> buf(size);
    if (GetExtendedTcpTable(buf.data(), &size, FALSE, AF_INET, TCP_TABLE_OWNER_PID_CONNECTIONS, 0) != NO_ERROR) return;

    auto* table = reinterpret_cast<MIB_TCPTABLE_OWNER_PID*>(buf.data());
    std::map<DWORD, int> pidConns;
    for (DWORD i = 0; i < table->dwNumEntries; ++i) {
        const auto& row = table->table[i];
        if (row.dwState != MIB_TCP_STATE_ESTAB) continue;
        if ((row.dwRemoteAddr & 0xFF) == 127) continue;
        if (row.dwOwningPid <= 4) continue;
        pidConns[row.dwOwningPid]++;
    }

    std::map<std::wstring, ActiveNetApp> byName;
    for (const auto& [pid, conns] : pidConns) {
        HANDLE hp = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!hp) continue;

        std::wstring name;
        std::wstring fullPath;
        wchar_t path[MAX_PATH] = {};
        DWORD plen = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(hp, 0, path, &plen)) {
            fullPath = path;
            size_t sl = fullPath.find_last_of(L"\\/");
            name = (sl != std::wstring::npos) ? fullPath.substr(sl + 1) : fullPath;
            if (name.size() > 4 && _wcsicmp(name.c_str() + name.size() - 4, L".exe") == 0) {
                name.resize(name.size() - 4);
            }
        }
        if (name.empty()) { CloseHandle(hp); continue; }

        auto& agg = byName[name];
        agg.name = name;
        if (agg.exePath.empty()) agg.exePath = fullPath;
        agg.connections += conns;

        if (g_perAppRateSupported && g_ntQueryProc) {
            WhNetIoCounters io{};
            ULONG len = 0;
            if (g_ntQueryProc(hp, 114, &io, sizeof(io), &len) >= 0 && len >= sizeof(io)) {
                auto& prev = g_pidNetPrev[pid];
                if (prev.primed && dt >= 0.25 && io.bytesIn >= prev.inBytes && io.bytesOut >= prev.outBytes) {
                    agg.downBps += static_cast<double>(io.bytesIn - prev.inBytes) / dt;
                    agg.upBps += static_cast<double>(io.bytesOut - prev.outBytes) / dt;
                }
                prev.inBytes = io.bytesIn;
                prev.outBytes = io.bytesOut;
                prev.primed = true;
                prev.lastSeen = now;
                agg.hasRate = true;
            }
        }
        CloseHandle(hp);
    }

    // Prune stale PID entries
    for (auto it = g_pidNetPrev.begin(); it != g_pidNetPrev.end();) {
        if (now - it->second.lastSeen > 15000) it = g_pidNetPrev.erase(it);
        else ++it;
    }

    std::vector<ActiveNetApp> list;
    for (auto& [nm, app] : byName) {
        if (app.hasRate && (app.downBps + app.upBps) < 1.0 && byName.size() > 5) continue;
        list.push_back(std::move(app));
    }

    std::sort(list.begin(), list.end(), [](const ActiveNetApp& a, const ActiveNetApp& b) {
        if (a.hasRate || b.hasRate) {
            const double ta = a.downBps + a.upBps;
            const double tb = b.downBps + b.upBps;
            if (std::fabs(ta - tb) > 10.0) return ta > tb;
        }
        return a.connections > b.connections;
    });
    if (list.size() > 6) list.resize(6);

    std::lock_guard<std::mutex> lock(g_telMtx);
    g_tel.netApps = std::move(list);
}

// Privacy dot check via Windows ConsentStore registry
bool CheckSubkeyInUse(HKEY root, const wchar_t* path) {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(root, path, 0, KEY_READ, &hKey) != ERROR_SUCCESS) return false;

    bool active = false;
    wchar_t subName[256] = {};
    for (DWORD i = 0; !active; ++i) {
        DWORD nameLen = ARRAYSIZE(subName);
        if (RegEnumKeyExW(hKey, i, subName, &nameLen, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) break;

        HKEY hSub = nullptr;
        if (RegOpenKeyExW(hKey, subName, 0, KEY_READ, &hSub) != ERROR_SUCCESS) continue;

        if (_wcsicmp(subName, L"NonPackaged") == 0) {
            wchar_t child[256] = {};
            for (DWORD j = 0; !active; ++j) {
                DWORD childLen = ARRAYSIZE(child);
                if (RegEnumKeyExW(hSub, j, child, &childLen, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) break;
                HKEY hChild = nullptr;
                if (RegOpenKeyExW(hSub, child, 0, KEY_READ, &hChild) == ERROR_SUCCESS) {
                    ULONGLONG stop = 1;
                    DWORD sz = sizeof(stop);
                    if (RegQueryValueExW(hChild, L"LastUsedTimeStop", nullptr, nullptr, reinterpret_cast<LPBYTE>(&stop), &sz) == ERROR_SUCCESS && stop == 0) {
                        active = true;
                    }
                    RegCloseKey(hChild);
                }
            }
        } else {
            ULONGLONG stop = 1;
            DWORD sz = sizeof(stop);
            if (RegQueryValueExW(hSub, L"LastUsedTimeStop", nullptr, nullptr, reinterpret_cast<LPBYTE>(&stop), &sz) == ERROR_SUCCESS && stop == 0) {
                active = true;
            }
        }
        RegCloseKey(hSub);
    }
    RegCloseKey(hKey);
    return active;
}

void TriggerEventPill(const std::wstring& text, COLORREF dotColor) {
    g_eventText = text;
    g_eventDotColor = dotColor;
    g_eventStartMs = static_cast<double>(GetTickCount64());
    g_eventActive = true;
}

void SamplePrivacy() {
    const bool mic = CheckSubkeyInUse(HKEY_CURRENT_USER, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\CapabilityAccessManager\\ConsentStore\\microphone");
    const bool cam = CheckSubkeyInUse(HKEY_CURRENT_USER, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\CapabilityAccessManager\\ConsentStore\\webcam");
    if (CopySettings().leftEnabled) {
        if (mic && !g_prevMicState) TriggerEventPill(L"Mic Active", RGB(255, 149, 0));
        if (cam && !g_prevCamState) TriggerEventPill(L"Cam Active", RGB(52, 199, 89));
    }
    g_prevMicState = mic;
    g_prevCamState = cam;
    std::lock_guard<std::mutex> lock(g_telMtx);
    g_tel.micActive = mic;
    g_tel.camActive = cam;
}

// Live Clipboard Copy Preview
void SampleClipboard(bool enabled) {
    const DWORD seq = GetClipboardSequenceNumber();
    if (g_lastClipSeq == 0) {
        g_lastClipSeq = seq;
        return;
    }
    if (seq == g_lastClipSeq) return;
    g_lastClipSeq = seq;
    if (!enabled) return;

    static const UINT fmtExclude = RegisterClipboardFormatW(L"ExcludeClipboardContentFromMonitorProcessing");
    static const UINT fmtHistory = RegisterClipboardFormatW(L"CanIncludeInClipboardHistory");

    std::wstring preview;
    bool skipSensitive = false;
    bool truncated = false;
    if (OpenClipboard(nullptr)) {
        if (fmtExclude && IsClipboardFormatAvailable(fmtExclude)) {
            skipSensitive = true;
        } else if (fmtHistory && IsClipboardFormatAvailable(fmtHistory)) {
            HANDLE hHist = GetClipboardData(fmtHistory);
            if (hHist && GlobalSize(hHist) >= sizeof(DWORD)) {
                const DWORD* allow = static_cast<const DWORD*>(GlobalLock(hHist));
                if (allow && *allow == 0) skipSensitive = true;
                if (allow) GlobalUnlock(hHist);
            }
        }

        if (!skipSensitive) {
            HANDLE hData = GetClipboardData(CF_UNICODETEXT);
            if (hData) {
                const SIZE_T maxChars = GlobalSize(hData) / sizeof(wchar_t);
                const wchar_t* txt = static_cast<const wchar_t*>(GlobalLock(hData));
                if (txt && maxChars > 0) {
                    size_t i = 0;
                    for (; i < maxChars && txt[i] != L'\0' && preview.size() < 120; ++i) {
                        const wchar_t ch = txt[i];
                        if (ch == L'\r' || ch == L'\n' || ch == L'\t') {
                            if (!preview.empty() && preview.back() != L' ') preview += L' ';
                        } else {
                            preview += ch;
                        }
                    }
                    if (i < maxChars && txt[i] != L'\0') truncated = true;
                    GlobalUnlock(hData);
                }
            }
        }
        CloseClipboard();
    }
    if (skipSensitive) return;
    if (truncated) preview += L"\x2026";
    while (!preview.empty() && preview.front() == L' ') preview.erase(preview.begin());
    if (preview.empty()) preview = L"Copied item";

    TriggerEventPill(L"Copied: " + preview, RGB(251, 191, 36));
}

// Windows 11 Toast Notification listener (wpndatabase.db-wal)
std::wstring DecodeXmlEntities(std::wstring s) {
    auto rep = [&](const wchar_t* from, const wchar_t* to) {
        size_t pos = 0;
        const size_t flen = wcslen(from);
        const size_t tlen = wcslen(to);
        while ((pos = s.find(from, pos)) != std::wstring::npos) {
            s.replace(pos, flen, to);
            pos += tlen;
        }
    };
    rep(L"&amp;", L"&");
    rep(L"&lt;", L"<");
    rep(L"&gt;", L">");
    rep(L"&quot;", L"\"");
    rep(L"&apos;", L"'");
    rep(L"&#39;", L"'");
    return s;
}

std::wstring ExtractLatestToastFromWal(const std::wstring& path) {
    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ,
                               FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                               nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return L"";

    LARGE_INTEGER sz{};
    if (!GetFileSizeEx(hFile, &sz) || sz.QuadPart <= 0) {
        CloseHandle(hFile);
        return L"";
    }
    const DWORD tailBytes = static_cast<DWORD>((std::min)(sz.QuadPart, static_cast<LONGLONG>(65536)));
    LARGE_INTEGER seekPos{};
    seekPos.QuadPart = sz.QuadPart - tailBytes;
    SetFilePointerEx(hFile, seekPos, nullptr, FILE_BEGIN);

    std::string buf(tailBytes, '\0');
    DWORD rd = 0;
    const bool ok = ReadFile(hFile, &buf[0], tailBytes, &rd, nullptr) && rd > 0;
    CloseHandle(hFile);
    if (!ok) return L"";
    buf.resize(rd);

    // Find the latest <toast ... </toast> XML block in the WAL tail
    const size_t toastPos = buf.rfind("<toast");
    if (toastPos == std::string::npos) return L"";
    size_t toastEnd = buf.find("</toast>", toastPos);
    if (toastEnd == std::string::npos) toastEnd = buf.size();

    std::string block = buf.substr(toastPos, toastEnd - toastPos);
    std::vector<std::string> texts;
    size_t cur = 0;
    while (texts.size() < 2) {
        const size_t tOpen = block.find("<text", cur);
        if (tOpen == std::string::npos) break;
        const size_t tGt = block.find('>', tOpen);
        if (tGt == std::string::npos) break;
        if (tGt > tOpen && block[tGt - 1] == '/') { cur = tGt + 1; continue; }
        const size_t tClose = block.find("</text>", tGt + 1);
        if (tClose == std::string::npos) break;
        std::string inner = block.substr(tGt + 1, tClose - (tGt + 1));
        for (char& ch : inner) {
            if (ch == '\r' || ch == '\n' || ch == '\t') ch = ' ';
        }
        while (!inner.empty() && inner.front() == ' ') inner.erase(inner.begin());
        while (!inner.empty() && inner.back() == ' ') inner.pop_back();
        if (!inner.empty()) texts.push_back(inner);
        cur = tClose + 7;
    }
    if (texts.empty()) return L"";

    std::string combined = texts[0];
    if (texts.size() > 1) combined += ": " + texts[1];

    int wlen = MultiByteToWideChar(CP_UTF8, 0, combined.c_str(), static_cast<int>(combined.size()), nullptr, 0);
    if (wlen <= 0) return L"";
    std::wstring wres(wlen, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, combined.c_str(), static_cast<int>(combined.size()), &wres[0], wlen);
    return DecodeXmlEntities(std::move(wres));
}

void SampleToastNotification(bool enabled) {
    static bool s_inited = false;
    static ULONGLONG s_lastWalTime = 0;
    static DWORD s_lastWalSize = 0;
    static ULONGLONG s_lastDbTime = 0;
    static DWORD s_lastTick = 0;
    static std::wstring s_lastToastText;

    wchar_t localApp[MAX_PATH] = {};
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", localApp, ARRAYSIZE(localApp))) return;
    const std::wstring base = std::wstring(localApp) + L"\\Microsoft\\Windows\\Notifications\\wpndatabase.db";
    const std::wstring wal = base + L"-wal";

    WIN32_FILE_ATTRIBUTE_DATA walAttr{}, dbAttr{};
    const bool hasWal = GetFileAttributesExW(wal.c_str(), GetFileExInfoStandard, &walAttr) != 0;
    const bool hasDb = GetFileAttributesExW(base.c_str(), GetFileExInfoStandard, &dbAttr) != 0;

    auto toU64 = [](const FILETIME& ft) -> ULONGLONG {
        return (static_cast<ULONGLONG>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
    };
    const ULONGLONG walTime = hasWal ? toU64(walAttr.ftLastWriteTime) : 0;
    const DWORD walSize = hasWal ? walAttr.nFileSizeLow : 0;
    const ULONGLONG dbTime = hasDb ? toU64(dbAttr.ftLastWriteTime) : 0;

    if (!s_inited) {
        s_inited = true;
        s_lastWalTime = walTime;
        s_lastWalSize = walSize;
        s_lastDbTime = dbTime;
        if (hasWal && walSize > 0) s_lastToastText = ExtractLatestToastFromWal(wal);
        return;
    }

    const bool walChanged = hasWal && (walTime != s_lastWalTime || walSize != s_lastWalSize);
    const bool dbChanged = hasDb && (dbTime != s_lastDbTime);
    if (!walChanged && !dbChanged) return;

    const bool walGrew = hasWal && (walSize > s_lastWalSize);
    s_lastWalTime = walTime;
    s_lastWalSize = walSize;
    s_lastDbTime = dbTime;
    if (!enabled) return;

    const DWORD now = GetTickCount();
    if (now - s_lastTick < 1200) return;

    std::wstring msg = hasWal ? ExtractLatestToastFromWal(wal) : L"";
    if (msg.empty() && hasDb) msg = ExtractLatestToastFromWal(base);
    if (!msg.empty() && msg != s_lastToastText) {
        s_lastToastText = msg;
        s_lastTick = now;
        TriggerEventPill(msg, RGB(167, 139, 250));
    } else if (walGrew) {
        s_lastTick = now;
        TriggerEventPill(L"New notification", RGB(167, 139, 250));
    }
}

// Live audio peak meter (for equalizer bars in left pill)
// Minimal ABI-stable IAudioMeterInformation interface (MinGW endpointvolume.h only forward-declares it).
static const GUID kIidIAudioMeterInfo = {0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}};
struct WhAudioMeterInfo : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* pfPeak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* pnChannelCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT32 u32ChannelCount, float* afPeakValues) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* pdwHardwareSupportMask) = 0;
};

WhAudioMeterInfo* g_audioMeter = nullptr;
// Real-time WASAPI Loopback FFT Spectrum Analyzer (32 sharp frequency bands)
constexpr int kFftSize = 512;
constexpr int kSpecBands = 32;
IAudioClient* g_loopbackClient = nullptr;
IAudioCaptureClient* g_loopbackCap = nullptr;
WAVEFORMATEX* g_loopbackFmt = nullptr;
std::array<float, kFftSize> g_pcmRing{};
int g_pcmWrite = 0;
std::array<float, kSpecBands> g_specLevels{};
std::mutex g_specMtx;

void ReleaseLoopbackCapture() {
    if (g_loopbackClient) g_loopbackClient->Stop();
    if (g_loopbackCap) { g_loopbackCap->Release(); g_loopbackCap = nullptr; }
    if (g_loopbackClient) { g_loopbackClient->Release(); g_loopbackClient = nullptr; }
    if (g_loopbackFmt) { CoTaskMemFree(g_loopbackFmt); g_loopbackFmt = nullptr; }
}

bool InitLoopbackCapture() {
    if (g_loopbackCap) return true;
    IMMDeviceEnumerator* en = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&en))) || !en) return false;
    IMMDevice* dev = nullptr;
    if (FAILED(en->GetDefaultAudioEndpoint(eRender, eMultimedia, &dev)) || !dev) { en->Release(); return false; }
    HRESULT hr = dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&g_loopbackClient));
    dev->Release();
    en->Release();
    if (FAILED(hr) || !g_loopbackClient) return false;

    if (FAILED(g_loopbackClient->GetMixFormat(&g_loopbackFmt)) || !g_loopbackFmt) {
        ReleaseLoopbackCapture();
        return false;
    }
    hr = g_loopbackClient->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_LOOPBACK,
                                      400000 /* 40ms */, 0, g_loopbackFmt, nullptr);
    if (FAILED(hr)) { ReleaseLoopbackCapture(); return false; }
    hr = g_loopbackClient->GetService(__uuidof(IAudioCaptureClient), reinterpret_cast<void**>(&g_loopbackCap));
    if (FAILED(hr) || !g_loopbackCap) { ReleaseLoopbackCapture(); return false; }
    if (FAILED(g_loopbackClient->Start())) { ReleaseLoopbackCapture(); return false; }
    return true;
}

void ComputeSpectrumBands() {
    static std::array<float, kFftSize> re{};
    static std::array<float, kFftSize> im{};
    constexpr float kTwoPi = 6.283185307f;

    // Copy ordered samples + Hann window
    for (int i = 0; i < kFftSize; ++i) {
        const float s = g_pcmRing[(g_pcmWrite + i) % kFftSize];
        const float w = 0.5f * (1.0f - std::cos(kTwoPi * static_cast<float>(i) / static_cast<float>(kFftSize - 1)));
        re[i] = s * w;
        im[i] = 0.0f;
    }

    // Iterative Cooley-Tukey radix-2 FFT
    for (int i = 1, j = 0; i < kFftSize; ++i) {
        int bit = kFftSize >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) {
            std::swap(re[i], re[j]);
            std::swap(im[i], im[j]);
        }
    }
    for (int len = 2; len <= kFftSize; len <<= 1) {
        const float ang = -kTwoPi / static_cast<float>(len);
        const float wLenR = std::cos(ang);
        const float wLenI = std::sin(ang);
        for (int i = 0; i < kFftSize; i += len) {
            float wr = 1.0f, wi = 0.0f;
            for (int j = 0; j < len / 2; ++j) {
                const float ur = re[i + j];
                const float ui = im[i + j];
                const float vr = re[i + j + len / 2] * wr - im[i + j + len / 2] * wi;
                const float vi = re[i + j + len / 2] * wi + im[i + j + len / 2] * wr;
                re[i + j] = ur + vr;
                im[i + j] = ui + vi;
                re[i + j + len / 2] = ur - vr;
                im[i + j + len / 2] = ui - vi;
                const float nwr = wr * wLenR - wi * wLenI;
                wi = wr * wLenI + wi * wLenR;
                wr = nwr;
            }
        }
    }

    const int half = kFftSize / 2;
    const float sampleRate = (g_loopbackFmt && g_loopbackFmt->nSamplesPerSec > 0) ? static_cast<float>(g_loopbackFmt->nSamplesPerSec) : 48000.0f;
    const float minF = 42.0f;
    const float maxF = (std::min)(13000.0f, sampleRate * 0.45f);
    const float logRatio = std::log(maxF / minF);

    std::lock_guard<std::mutex> lock(g_specMtx);
    for (int b = 0; b < kSpecBands; ++b) {
        const float f0 = minF * std::exp(logRatio * static_cast<float>(b) / static_cast<float>(kSpecBands));
        const float f1 = minF * std::exp(logRatio * static_cast<float>(b + 1) / static_cast<float>(kSpecBands));
        int k0 = std::clamp(static_cast<int>(f0 * kFftSize / sampleRate), 1, half - 1);
        int k1 = std::clamp(static_cast<int>(f1 * kFftSize / sampleRate), k0, half - 1);

        float sumMag = 0.0f;
        int cnt = 0;
        for (int k = k0; k <= k1; ++k) {
            const float mag = std::sqrt(re[k] * re[k] + im[k] * im[k]) / (kFftSize * 0.25f);
            if (mag > sumMag) sumMag = mag;  // peak bin in band for sharp Rainmeter look
            cnt++;
        }
        (void)cnt;
        // Mild treble boost so mids & highs stand out crisply alongside bass
        const float tilt = 1.0f + 1.85f * (static_cast<float>(b) / static_cast<float>(kSpecBands - 1));
        float level = std::pow(sumMag * tilt * 2.2f, 0.72f);
        level = std::clamp(level, 0.0f, 1.0f);

        float prev = g_specLevels[b];
        if (level > prev) g_specLevels[b] = prev + (level - prev) * 0.72f;   // snappy attack
        else g_specLevels[b] = prev * 0.72f;                                // smooth decay
        if (g_specLevels[b] < 0.008f) g_specLevels[b] = 0.0f;
    }
}

void SampleAudioSpectrum() {
    if (!InitLoopbackCapture()) return;
    const WORD ch = g_loopbackFmt->nChannels;
    const WORD bits = g_loopbackFmt->wBitsPerSample;
    const bool isFloat = (g_loopbackFmt->wFormatTag == WAVE_FORMAT_IEEE_FLOAT) ||
                         (g_loopbackFmt->wFormatTag == WAVE_FORMAT_EXTENSIBLE && bits == 32);

    UINT32 packetLen = 0;
    bool gotAny = false;
    while (SUCCEEDED(g_loopbackCap->GetNextPacketSize(&packetLen)) && packetLen > 0) {
        BYTE* data = nullptr;
        UINT32 frames = 0;
        DWORD flags = 0;
        if (FAILED(g_loopbackCap->GetBuffer(&data, &frames, &flags, nullptr, nullptr))) {
            ReleaseLoopbackCapture();
            return;
        }
        if ((flags & AUDCLNT_BUFFERFLAGS_SILENT) || !data) {
            for (UINT32 i = 0; i < frames; ++i) {
                g_pcmRing[g_pcmWrite] = 0.0f;
                g_pcmWrite = (g_pcmWrite + 1) % kFftSize;
            }
        } else if (isFloat && ch > 0) {
            const float* fdata = reinterpret_cast<const float*>(data);
            for (UINT32 i = 0; i < frames; ++i) {
                float mono = 0.0f;
                for (WORD c = 0; c < ch; ++c) mono += fdata[i * ch + c];
                g_pcmRing[g_pcmWrite] = mono / static_cast<float>(ch);
                g_pcmWrite = (g_pcmWrite + 1) % kFftSize;
            }
        } else if (bits == 16 && ch > 0) {
            const short* sdata = reinterpret_cast<const short*>(data);
            for (UINT32 i = 0; i < frames; ++i) {
                float mono = 0.0f;
                for (WORD c = 0; c < ch; ++c) mono += sdata[i * ch + c] / 32768.0f;
                g_pcmRing[g_pcmWrite] = mono / static_cast<float>(ch);
                g_pcmWrite = (g_pcmWrite + 1) % kFftSize;
            }
        }
        g_loopbackCap->ReleaseBuffer(frames);
        gotAny = true;
    }
    (void)gotAny;
    ComputeSpectrumBands();
}

void SampleAudioPeak() {
    if (!g_audioMeter) {
        IMMDeviceEnumerator* enumerator = nullptr;
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&enumerator))) && enumerator) {
            IMMDevice* device = nullptr;
            if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, &device)) && device) {
                device->Activate(kIidIAudioMeterInfo, CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&g_audioMeter));
                device->Release();
            }
            enumerator->Release();
        }
    }
    float peak = 0.0f;
    if (g_audioMeter && FAILED(g_audioMeter->GetPeakValue(&peak))) {
        g_audioMeter->Release();
        g_audioMeter = nullptr;
        peak = 0.0f;
    }
    if (peak > 0.01f) {
        SampleAudioSpectrum();
    } else {
        std::lock_guard<std::mutex> lock(g_specMtx);
        for (float& v : g_specLevels) v *= 0.65f;
    }
    std::lock_guard<std::mutex> lock(g_telMtx);
    g_tel.audioPeak = peak;
}

// Minimal targeted JSON string helper (avoids external JSON dependency)
std::string JsonFindString(const std::string& obj, const char* key, size_t startPos = 0) {
    std::string pat = std::string("\"") + key + "\"";
    size_t p = obj.find(pat, startPos);
    if (p == std::string::npos) return "";
    p = obj.find(':', p + pat.size());
    if (p == std::string::npos) return "";
    p = obj.find('"', p + 1);
    if (p == std::string::npos) return "";
    size_t e = obj.find('"', p + 1);
    if (e == std::string::npos) return "";
    return obj.substr(p + 1, e - p - 1);
}

std::wstring ToWideAscii(const std::string& s) {
    std::wstring out;
    for (unsigned char c : s) {
        if (c >= 32 && c < 127) out += static_cast<wchar_t>(c);
    }
    return out;
}

std::string HttpGetSimple(const wchar_t* host, const std::wstring& path, bool https = true, size_t maxBytes = 90000) {
    std::string body;
    if (!g_running.load()) return body;
    HINTERNET hSession = WinHttpOpen(L"TaskbarSplitPills/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, nullptr, nullptr, 0);
    if (!hSession) return body;
    g_weatherSession.store(hSession);
    HINTERNET hConnect = WinHttpConnect(hSession, host, https ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT, 0);
    if (!hConnect) {
        HINTERNET prev = g_weatherSession.exchange(nullptr);
        if (prev) WinHttpCloseHandle(prev);
        return body;
    }
    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", path.c_str(), nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, https ? WINHTTP_FLAG_SECURE : 0);
    if (!hRequest) {
        WinHttpCloseHandle(hConnect);
        HINTERNET prev = g_weatherSession.exchange(nullptr);
        if (prev) WinHttpCloseHandle(prev);
        return body;
    }

    WinHttpSetTimeouts(hRequest, 3000, 3000, 3000, 3000);
    if (g_running.load() && WinHttpSendRequest(hRequest, nullptr, 0, nullptr, 0, 0, 0) && WinHttpReceiveResponse(hRequest, nullptr)) {
        DWORD avail = 0;
        while (g_running.load() && WinHttpQueryDataAvailable(hRequest, &avail) && avail > 0 && body.size() < maxBytes) {
            std::string chunk(avail, '\0');
            DWORD read = 0;
            if (WinHttpReadData(hRequest, chunk.data(), avail, &read) && read > 0) {
                body.append(chunk.data(), read);
            } else {
                break;
            }
        }
    }
    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    HINTERNET prev = g_weatherSession.exchange(nullptr);
    if (prev) WinHttpCloseHandle(prev);
    return body;
}

std::string JsonFindNumberStr(const std::string& obj, const char* key) {
    std::string pat = std::string("\"") + key + "\"";
    size_t p = obj.find(pat);
    if (p == std::string::npos) return "";
    p = obj.find(':', p + pat.size());
    if (p == std::string::npos) return "";
    p++;
    while (p < obj.size() && (obj[p] == ' ' || obj[p] == '\t')) p++;
    size_t e = p;
    while (e < obj.size() && ((obj[e] >= '0' && obj[e] <= '9') || obj[e] == '.' || obj[e] == '-')) e++;
    return (e > p) ? obj.substr(p, e - p) : "";
}

// WMO weather code (Open-Meteo) -> friendly description
std::wstring WmoToDesc(int code) {
    if (code == 0) return L"Clear Sky";
    if (code == 1) return L"Mainly Clear";
    if (code == 2) return L"Partly Cloudy";
    if (code == 3) return L"Overcast";
    if (code == 45 || code == 48) return L"Fog / Haze";
    if (code >= 51 && code <= 57) return L"Drizzle";
    if (code >= 61 && code <= 65) return L"Rain";
    if (code == 66 || code == 67) return L"Freezing Rain";
    if (code >= 71 && code <= 77) return L"Snow";
    if (code >= 80 && code <= 82) return L"Rain Shower";
    if (code == 85 || code == 86) return L"Snow Shower";
    if (code >= 95) return L"Thunderstorm";
    return L"Clear";
}

// Parse JSON array of numbers starting after key (e.g. "temperature_2m":[19.1,20.2,...])
std::vector<double> JsonFindNumberArray(const std::string& obj, const char* key, size_t startPos = 0, size_t maxItems = 48) {
    std::vector<double> out;
    std::string pat = std::string("\"") + key + "\"";
    size_t p = obj.find(pat, startPos);
    if (p == std::string::npos) return out;
    p = obj.find('[', p + pat.size());
    if (p == std::string::npos) return out;
    size_t end = obj.find(']', p + 1);
    if (end == std::string::npos) return out;

    size_t i = p + 1;
    while (i < end && out.size() < maxItems) {
        while (i < end && (obj[i] == ' ' || obj[i] == ',' || obj[i] == '\n' || obj[i] == '\r')) i++;
        if (i >= end) break;
        size_t s = i;
        while (i < end && ((obj[i] >= '0' && obj[i] <= '9') || obj[i] == '.' || obj[i] == '-')) i++;
        if (i > s) out.push_back(std::atof(obj.substr(s, i - s).c_str()));
        else i++;
    }
    return out;
}

std::vector<std::string> JsonFindStringArray(const std::string& obj, const char* key, size_t startPos = 0, size_t maxItems = 48) {
    std::vector<std::string> out;
    std::string pat = std::string("\"") + key + "\"";
    size_t p = obj.find(pat, startPos);
    if (p == std::string::npos) return out;
    p = obj.find('[', p + pat.size());
    if (p == std::string::npos) return out;
    size_t end = obj.find(']', p + 1);
    if (end == std::string::npos) return out;

    size_t i = p + 1;
    while (i < end && out.size() < maxItems) {
        size_t q1 = obj.find('"', i);
        if (q1 == std::string::npos || q1 >= end) break;
        size_t q2 = obj.find('"', q1 + 1);
        if (q2 == std::string::npos || q2 > end) break;
        out.push_back(obj.substr(q1 + 1, q2 - q1 - 1));
        i = q2 + 1;
    }
    return out;
}

void FetchWeatherThread(std::wstring city, bool fahrenheit) {
    std::string lat, lon;
    std::wstring resolvedCity = city;

    if (!city.empty()) {
        // Resolve manual city via Open-Meteo Geocoding API
        std::wstring q;
        for (wchar_t ch : city) q += (ch == L' ') ? L"%20" : std::wstring(1, ch);
        std::string gbody = HttpGetSimple(L"geocoding-api.open-meteo.com", L"/v1/search?name=" + q + L"&count=1&format=json", true, 8192);
        lat = JsonFindNumberStr(gbody, "latitude");
        lon = JsonFindNumberStr(gbody, "longitude");
        std::string nm = JsonFindString(gbody, "name");
        if (!nm.empty()) resolvedCity = ToWideAscii(nm);
    }

    if (lat.empty() || lon.empty()) {
        // Auto-locate accurately via ipwho.is
        std::string geo = HttpGetSimple(L"ipwho.is", L"/", true, 8192);
        lat = JsonFindNumberStr(geo, "latitude");
        lon = JsonFindNumberStr(geo, "longitude");
        std::string geoCity = JsonFindString(geo, "city");
        if (resolvedCity.empty() && !geoCity.empty()) resolvedCity = ToWideAscii(geoCity);
    }

    if (lat.empty() || lon.empty()) {
        // Fallback coordinates (Dhaka) only if all GeoIP APIs fail
        lat = "23.8103";
        lon = "90.4125";
        if (resolvedCity.empty()) resolvedCity = L"Dhaka";
    }

    std::wstring path = L"/v1/forecast?latitude=" + ToWideAscii(lat) +
                        L"&longitude=" + ToWideAscii(lon) +
                        L"&current=temperature_2m,apparent_temperature,relative_humidity_2m,wind_speed_10m,weather_code,is_day" +
                        L"&hourly=temperature_2m,weather_code,precipitation_probability,wind_speed_10m" +
                        L"&daily=temperature_2m_max,temperature_2m_min" +
                        L"&timezone=auto&forecast_days=2" +
                        (fahrenheit ? L"&temperature_unit=fahrenheit&wind_speed_unit=mph" : L"");

    std::string body = HttpGetSimple(L"api.open-meteo.com", path, true, 120000);
    g_weatherFetching.store(false);
    if (!g_running.load() || body.size() < 120) return;

    size_t curPos = body.find("\"current\"");
    if (curPos == std::string::npos) return;
    std::string curT = JsonFindNumberStr(body.substr(curPos), "temperature_2m");
    if (curT.empty()) return;
    std::string curFeels = JsonFindNumberStr(body.substr(curPos), "apparent_temperature");
    std::string curHum = JsonFindNumberStr(body.substr(curPos), "relative_humidity_2m");
    std::string curWind = JsonFindNumberStr(body.substr(curPos), "wind_speed_10m");
    std::string curCodeS = JsonFindNumberStr(body.substr(curPos), "weather_code");
    std::string curIsDayS = JsonFindNumberStr(body.substr(curPos), "is_day");

    const double tempVal = std::atof(curT.c_str());
    const double feelsVal = curFeels.empty() ? tempVal : std::atof(curFeels.c_str());
    const int curCode = curCodeS.empty() ? 0 : std::atoi(curCodeS.c_str());
    const bool isDay = curIsDayS.empty() ? true : (std::atoi(curIsDayS.c_str()) != 0);

    size_t dailyPos = body.find("\"daily\"");
    std::vector<double> maxArr = (dailyPos != std::string::npos) ? JsonFindNumberArray(body, "temperature_2m_max", dailyPos, 2) : std::vector<double>{};
    std::vector<double> minArr = (dailyPos != std::string::npos) ? JsonFindNumberArray(body, "temperature_2m_min", dailyPos, 2) : std::vector<double>{};

    size_t hrPos = body.find("\"hourly\"");
    std::vector<std::string> hrTimes = (hrPos != std::string::npos) ? JsonFindStringArray(body, "time", hrPos, 48) : std::vector<std::string>{};
    std::vector<double> hrTemps = (hrPos != std::string::npos) ? JsonFindNumberArray(body, "temperature_2m", hrPos, 48) : std::vector<double>{};
    std::vector<double> hrCodes = (hrPos != std::string::npos) ? JsonFindNumberArray(body, "weather_code", hrPos, 48) : std::vector<double>{};
    std::vector<double> hrPrecip = (hrPos != std::string::npos) ? JsonFindNumberArray(body, "precipitation_probability", hrPos, 48) : std::vector<double>{};
    std::vector<double> hrWinds = (hrPos != std::string::npos) ? JsonFindNumberArray(body, "wind_speed_10m", hrPos, 48) : std::vector<double>{};

    // Find current hour index ("YYYY-MM-DDTHH:00")
    SYSTEMTIME st{};
    GetLocalTime(&st);
    char curHourPrefix[20] = {};
    sprintf_s(curHourPrefix, "%04d-%02d-%02dT%02d", st.wYear, st.wMonth, st.wDay, st.wHour);
    size_t startIdx = 0;
    for (size_t i = 0; i < hrTimes.size(); ++i) {
        if (hrTimes[i].rfind(curHourPrefix, 0) == 0) { startIdx = i; break; }
    }

    std::vector<ForecastSlot> slots;
    for (size_t k = 0; k < 24 && (startIdx + k) < hrTemps.size(); ++k) {
        const size_t i = startIdx + k;
        ForecastSlot sl;
        int hh = (st.wHour + static_cast<int>(k)) % 24;
        if (i < hrTimes.size() && hrTimes[i].size() >= 13) {
            hh = std::atoi(hrTimes[i].substr(11, 2).c_str());
        }
        if (k == 0) {
            sl.timeLabel = L"Now";
            sl.tempNum = tempVal;
        } else {
            wchar_t tbuf[12] = {};
            swprintf_s(tbuf, L"%02d:00", hh);
            sl.timeLabel = tbuf;
            sl.tempNum = hrTemps[i];
        }
        wchar_t tpBuf[16] = {};
        swprintf_s(tpBuf, L"%.0f\x00B0", std::round(sl.tempNum));
        sl.temp = tpBuf;
        sl.code = (i < hrCodes.size()) ? static_cast<int>(hrCodes[i]) : curCode;
        sl.precipProb = (i < hrPrecip.size()) ? static_cast<int>(hrPrecip[i]) : 0;
        if (i < hrWinds.size()) {
            wchar_t wb[20] = {};
            swprintf_s(wb, L"%.0f%s", hrWinds[i], fahrenheit ? L"mph" : L"km/h");
            sl.wind = wb;
        } else {
            sl.wind = L"--";
        }
        sl.isNight = (hh < 6 || hh >= 19);
        slots.push_back(std::move(sl));
    }

    wchar_t tPill[16] = {}, fBuf[16] = {}, hiBuf[16] = {}, loBuf[16] = {}, wBuf[24] = {}, hBuf[16] = {};
    swprintf_s(tPill, L"%.0f\x00B0", std::round(tempVal));
    swprintf_s(fBuf, L"%.0f\x00B0", std::round(feelsVal));
    swprintf_s(hiBuf, L"%.0f\x00B0", !maxArr.empty() ? std::round(maxArr[0]) : std::round(tempVal));
    swprintf_s(loBuf, L"%.0f\x00B0", !minArr.empty() ? std::round(minArr[0]) : std::round(tempVal));
    swprintf_s(wBuf, L"%s%s", ToWideAscii(curWind).c_str(), fahrenheit ? L" mph" : L" km/h");
    swprintf_s(hBuf, L"%s%%", curHum.empty() ? L"--" : ToWideAscii(curHum).c_str());

    std::lock_guard<std::mutex> lock(g_telMtx);
    g_tel.tempText = tPill;
    g_tel.tempBig = tPill;
    g_tel.weatherCity = resolvedCity;
    g_tel.weatherCond = WmoToDesc(curCode);
    g_tel.weatherFeels = fBuf;
    g_tel.weatherHigh = hiBuf;
    g_tel.weatherLow = loBuf;
    g_tel.weatherWind = wBuf;
    g_tel.weatherHumidity = hBuf;
    g_tel.weatherIsDay = isDay;
    if (!slots.empty()) g_tel.forecast = std::move(slots);
    g_tel.hasTemp = true;
}

// Fullscreen detection
bool IsFullscreenOnPrimary() {
    HWND fg = GetForegroundWindow();
    if (!fg || fg == GetShellWindow() || fg == GetDesktopWindow()) return false;
    wchar_t cls[64] = {};
    GetClassNameW(fg, cls, ARRAYSIZE(cls));
    if (_wcsicmp(cls, L"Shell_TrayWnd") == 0 || _wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0) return false;
    RECT rc{};
    if (!GetWindowRect(fg, &rc)) return false;
    HMONITOR hm = MonitorFromWindow(fg, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(hm, &mi)) return false;
    return rc.left <= mi.rcMonitor.left && rc.top <= mi.rcMonitor.top &&
           rc.right >= mi.rcMonitor.right && rc.bottom >= mi.rcMonitor.bottom;
}

// GDI+ Rounded Pill helper
void AddRoundRect(Gdiplus::GraphicsPath& path, float x, float y, float w, float h, float r) {
    const float d = r * 2.0f;
    path.AddArc(x, y, d, d, 180.0f, 90.0f);
    path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

float g_dpiScale = 1.0f;

float PtToPxBase(float pt) {
    return pt * (96.0f / 72.0f);
}

float PtToPx(float pt) {
    return pt * (96.0f / 72.0f) * g_dpiScale;
}

int DpiPx(float basePx) {
    return static_cast<int>(std::lround(basePx * g_dpiScale));
}

float DpiF(float basePx) {
    return basePx * g_dpiScale;
}

float MeasureTextExact(Gdiplus::Graphics& g, Gdiplus::Font& font, const std::wstring& s) {
    Gdiplus::StringFormat fmt(Gdiplus::StringFormat::GenericTypographic());
    fmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap | Gdiplus::StringFormatFlagsMeasureTrailingSpaces);
    Gdiplus::RectF bound{};
    g.MeasureString(s.c_str(), static_cast<INT>(s.size()), &font, Gdiplus::PointF(0, 0), &fmt, &bound);
    return bound.Width;
}

int MeasureSegmentWidth(Gdiplus::Graphics& g, Gdiplus::Font& font, const std::wstring& s) {
    const size_t dotPos = s.find(L"\x00B7");
    if (dotPos != std::wstring::npos) {
        std::wstring timePart = s.substr(0, dotPos);
        while (!timePart.empty() && timePart.back() == L' ') timePart.pop_back();
        std::wstring datePart = s.substr(dotPos);
        Gdiplus::Font clockFont(L"Segoe UI", PtToPx(12.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font dateFont(L"Segoe UI", PtToPx(9.6f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        return static_cast<int>(std::ceil(MeasureTextExact(g, clockFont, timePart) + DpiF(14.0f) + DpiF(6.0f) + MeasureTextExact(g, dateFont, datePart))) + DpiPx(2);
    }
    const size_t upPos = s.find(L'\x2191');
    if (upPos != std::wstring::npos && upPos > 0) {
        std::wstring leftPart = s.substr(0, upPos);
        while (!leftPart.empty() && leftPart.back() == L' ') leftPart.pop_back();
        std::wstring rightPart = s.substr(upPos);
        return static_cast<int>(std::ceil(MeasureTextExact(g, font, leftPart) + DpiF(8.0f) + MeasureTextExact(g, font, rightPart))) + DpiPx(2);
    }
    if (s.find(L'\x00B0') != std::wstring::npos) {
        Gdiplus::Font tempFont(L"Segoe UI", PtToPx(9.6f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        return static_cast<int>(std::ceil(MeasureTextExact(g, tempFont, s))) + DpiPx(2);
    }
    if (s.find(L':') != std::wstring::npos) {
        Gdiplus::Font clockFont(L"Segoe UI", PtToPx(12.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        return static_cast<int>(std::ceil(MeasureTextExact(g, clockFont, s) + DpiF(14.0f))) + DpiPx(2);
    }
    return static_cast<int>(std::ceil(MeasureTextExact(g, font, s))) + DpiPx(2);
}

void UpdatePillSurface(HWND hwnd, int x, int y, int w, int h, const std::vector<std::wstring>& segments,
                       int netSegIdx, int tempSegIdx, int clockSegIdx, bool isLeft, bool mic, bool cam, float audioPeak,
                       const std::wstring& toastText, bool toastIsClip, int phase, const ModSettings& s) {
    if (!hwnd || w <= 0 || h <= 0) {
        if (hwnd) ShowWindow(hwnd, SW_HIDE);
        return;
    }

    HDC screenDC = GetDC(nullptr);
    HDC memDC = CreateCompatibleDC(screenDC);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screenDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ oldBmp = SelectObject(memDC, bmp);

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));

        if (!isLeft) {
            const float r = (h - 2.0f) * 0.5f;
            Gdiplus::GraphicsPath path;
            AddRoundRect(path, 1.0f, 1.0f, static_cast<float>(w - 2), static_cast<float>(h - 2), r);

            if (s.hasCustomBg) {
                const BYTE r0 = GetRValue(s.bgColor), g0 = GetGValue(s.bgColor), b0 = GetBValue(s.bgColor);
                const BYTE r1 = static_cast<BYTE>((std::max)(0, static_cast<int>(r0) - 16));
                const BYTE g1 = static_cast<BYTE>((std::max)(0, static_cast<int>(g0) - 16));
                const BYTE b1 = static_cast<BYTE>((std::max)(0, static_cast<int>(b0) - 16));
                Gdiplus::LinearGradientBrush bg(
                    Gdiplus::PointF(0, 0), Gdiplus::PointF(static_cast<float>(w), static_cast<float>(h)),
                    Gdiplus::Color(static_cast<BYTE>(s.opacity), r0, g0, b0),
                    Gdiplus::Color(static_cast<BYTE>(s.opacity), r1, g1, b1));
                g.FillPath(&bg, &path);
            } else {
                Gdiplus::LinearGradientBrush bg(
                    Gdiplus::PointF(0, 0), Gdiplus::PointF(static_cast<float>(w), static_cast<float>(h)),
                    Gdiplus::Color(static_cast<BYTE>(s.opacity), 61, 40, 20),
                    Gdiplus::Color(static_cast<BYTE>(s.opacity), 22, 36, 59));
                Gdiplus::Color bgCols[3] = {
                    Gdiplus::Color(static_cast<BYTE>(s.opacity), 61, 40, 20),
                    Gdiplus::Color(static_cast<BYTE>(s.opacity), 42, 31, 61),
                    Gdiplus::Color(static_cast<BYTE>(s.opacity), 22, 36, 59)
                };
                Gdiplus::REAL bgPos[3] = { 0.0f, 0.5f, 1.0f };
                bg.SetInterpolationColors(bgCols, bgPos, 3);
                g.FillPath(&bg, &path);
            }

            // Subtle top glass sheen
            g.SetClip(&path);
            Gdiplus::LinearGradientBrush sheen(
                Gdiplus::PointF(0, 0), Gdiplus::PointF(0, static_cast<float>(h) * 0.5f),
                Gdiplus::Color(28, 255, 255, 255), Gdiplus::Color(0, 255, 255, 255));
            g.FillRectangle(&sheen, 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h) * 0.5f);
            g.ResetClip();

            if (s.hasCustomBorder) {
                Gdiplus::Pen border(Gdiplus::Color(220, GetRValue(s.borderColor), GetGValue(s.borderColor), GetBValue(s.borderColor)), 1.5f);
                g.DrawPath(&border, &path);
            } else {
                // Warm Amber -> Lavender gradient outer border
                Gdiplus::LinearGradientBrush borderGrad(
                    Gdiplus::PointF(0, 0), Gdiplus::PointF(static_cast<float>(w), static_cast<float>(h)),
                    Gdiplus::Color(225, 250, 204, 21), Gdiplus::Color(200, 167, 139, 250));
                Gdiplus::Pen border(&borderGrad, 1.5f);
                g.DrawPath(&border, &path);
            }
        }

        if (!isLeft) {
            // Right Info Pill with crisp vertical dividers between Speed | Temp | Date | Time
            Gdiplus::Font font(L"Segoe UI", PtToPx(10.6f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
            Gdiplus::SolidBrush txt(Gdiplus::Color(242, 236, 242, 250));
            Gdiplus::Pen divPen(Gdiplus::Color(115, 255, 255, 255), 1.0f);
            Gdiplus::StringFormat fmt(Gdiplus::StringFormat::GenericTypographic());
            fmt.SetAlignment(Gdiplus::StringAlignmentCenter);
            fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            fmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

            const float padX = DpiF(11.0f);
            const float gapX = DpiF(7.0f);
            const float divTop = DpiF(7.0f);
            const float divBot = static_cast<float>(h) - DpiF(7.0f);

            std::vector<float> segWidths;
            float totalW = 0.0f;
            for (size_t i = 0; i < segments.size(); ++i) {
                const float sw = static_cast<float>(MeasureSegmentWidth(g, font, segments[i]));
                segWidths.push_back(sw);
                totalW += sw;
                if (i + 1 < segments.size()) totalW += gapX * 2.0f + 1.0f;
            }
            float cx = (static_cast<float>(w) - totalW) * 0.5f;
            if (cx < padX) cx = padX;

            for (size_t i = 0; i < segments.size(); ++i) {
                Gdiplus::RectF rect(cx, 0.0f, segWidths[i], static_cast<float>(h));
                if (static_cast<int>(i) == netSegIdx) {
                    // Color-code Download arrow (Yellow) & Upload arrow (Cyan) directly inside the taskbar pill!
                    const std::wstring& seg = segments[i];
                    const size_t upPos = seg.find(L'\x2191');
                    Gdiplus::SolidBrush downGold(Gdiplus::Color(255, 250, 204, 21));
                    Gdiplus::SolidBrush upCyan(Gdiplus::Color(255, 92, 216, 255));
                    Gdiplus::Font arrowFont(L"Segoe UI", PtToPx(11.4f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
                    Gdiplus::StringFormat lfmt(Gdiplus::StringFormat::GenericTypographic());
                    lfmt.SetAlignment(Gdiplus::StringAlignmentNear);
                    lfmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                    lfmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

                    auto drawNetPart = [&](float px, const std::wstring& part) -> float {
                        if (part.empty()) return px;
                        const wchar_t first = part[0];
                        if (first == L'\x2193' || first == L'\x2191') {
                            std::wstring arr(1, first);
                            std::wstring rest = part.substr(1);
                            const float aw = MeasureTextExact(g, arrowFont, arr) + 2.0f;
                            g.DrawString(arr.c_str(), 1, &arrowFont, Gdiplus::RectF(px, 0.0f, aw + 2.0f, static_cast<float>(h)), &lfmt,
                                         (first == L'\x2193') ? &downGold : &upCyan);
                            if (!rest.empty()) {
                                const float rw = MeasureTextExact(g, font, rest);
                                g.DrawString(rest.c_str(), static_cast<INT>(rest.size()), &font,
                                             Gdiplus::RectF(px + aw, 0.0f, rw + 4.0f, static_cast<float>(h)), &lfmt, &txt);
                                return px + aw + rw;
                            }
                            return px + aw;
                        }
                        const float pw = MeasureTextExact(g, font, part);
                        g.DrawString(part.c_str(), static_cast<INT>(part.size()), &font,
                                     Gdiplus::RectF(px, 0.0f, pw + 4.0f, static_cast<float>(h)), &lfmt, &txt);
                        return px + pw;
                    };

                    if (upPos != std::wstring::npos && upPos > 0) {
                        std::wstring leftPart = segments[i].substr(0, upPos);
                        while (!leftPart.empty() && leftPart.back() == L' ') leftPart.pop_back();
                        std::wstring rightPart = segments[i].substr(upPos);
                        float curX = cx;
                        curX = drawNetPart(curX, leftPart);
                        curX += 8.0f;
                        drawNetPart(curX, rightPart);
                    } else {
                        drawNetPart(cx, segments[i]);
                    }
                } else if (static_cast<int>(i) == clockSegIdx) {
                    const size_t dotPos = segments[i].find(L"\x00B7");
                    std::wstring timePart = (dotPos != std::wstring::npos) ? segments[i].substr(0, dotPos) : segments[i];
                    while (!timePart.empty() && timePart.back() == L' ') timePart.pop_back();
                    std::wstring datePart = (dotPos != std::wstring::npos) ? segments[i].substr(dotPos) : L"";

                    Gdiplus::Font clockFont(L"Segoe UI", PtToPx(12.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
                    Gdiplus::SolidBrush clockTxt(Gdiplus::Color(255, 255, 255, 255));
                    Gdiplus::StringFormat lfmt(Gdiplus::StringFormat::GenericTypographic());
                    lfmt.SetAlignment(Gdiplus::StringAlignmentNear);
                    lfmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                    lfmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

                    const float tw = MeasureTextExact(g, clockFont, timePart);
                    const float badgeW = tw + DpiF(14.0f);
                    const float badgeH = static_cast<float>(h) - DpiF(10.0f);
                    Gdiplus::GraphicsPath badgePath;
                    AddRoundRect(badgePath, cx, DpiF(5.0f), badgeW, badgeH, badgeH * 0.5f);
                    Gdiplus::SolidBrush badgeBg(Gdiplus::Color(38, 255, 255, 255));
                    Gdiplus::Pen badgeRim(Gdiplus::Color(95, 250, 204, 21), 1.0f);
                    g.FillPath(&badgeBg, &badgePath);
                    g.DrawPath(&badgeRim, &badgePath);

                    g.DrawString(timePart.c_str(), static_cast<INT>(timePart.size()), &clockFont,
                                 Gdiplus::RectF(cx + DpiF(7.0f), 0.0f, tw + DpiF(4.0f), static_cast<float>(h)), &lfmt, &clockTxt);

                    if (!datePart.empty()) {
                        Gdiplus::Font dateFont(L"Segoe UI", PtToPx(9.6f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
                        Gdiplus::SolidBrush dateBr(Gdiplus::Color(200, 203, 213, 225));
                        const float dw = MeasureTextExact(g, dateFont, datePart);
                        g.DrawString(datePart.c_str(), static_cast<INT>(datePart.size()), &dateFont,
                                     Gdiplus::RectF(cx + badgeW + DpiF(6.0f), 0.0f, dw + DpiF(4.0f), static_cast<float>(h)), &lfmt, &dateBr);
                    }
                } else if (static_cast<int>(i) == tempSegIdx) {
                    Gdiplus::Font tempFont(L"Segoe UI", PtToPx(9.6f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
                    Gdiplus::SolidBrush tempBr(Gdiplus::Color(200, 203, 213, 225));
                    g.DrawString(segments[i].c_str(), static_cast<INT>(segments[i].size()), &tempFont, rect, &fmt, &tempBr);
                } else {
                    g.DrawString(segments[i].c_str(), static_cast<INT>(segments[i].size()), &font, rect, &fmt, &txt);
                }
                if (static_cast<int>(i) == netSegIdx) {
                    g_netLeft.store(x + static_cast<int>(cx - 8.0f));
                    g_netRight.store(x + static_cast<int>(cx + segWidths[i] + 8.0f));
                    g_pillTop.store(y);
                    g_pillBottom.store(y + h);
                }
                if (static_cast<int>(i) == tempSegIdx) {
                    g_tempLeft.store(x + static_cast<int>(cx - 8.0f));
                    g_tempRight.store(x + static_cast<int>(cx + segWidths[i] + 8.0f));
                    g_pillTop.store(y);
                    g_pillBottom.store(y + h);
                }
                if (static_cast<int>(i) == clockSegIdx) {
                    g_clockLeft.store(x + static_cast<int>(cx - 8.0f));
                    g_clockRight.store(x + static_cast<int>(cx + segWidths[i] + 8.0f));
                    g_pillTop.store(y);
                    g_pillBottom.store(y + h);
                }
                cx += segWidths[i];
                if (i + 1 < segments.size()) {
                    cx += gapX;
                    g.DrawLine(&divPen, cx, divTop, cx, divBot);
                    cx += 1.0f + gapX;
                }
            }
            if (netSegIdx < 0) { g_netLeft.store(0); g_netRight.store(0); }
            if (tempSegIdx < 0) { g_tempLeft.store(0); g_tempRight.store(0); }
            if (clockSegIdx < 0) { g_clockLeft.store(0); g_clockRight.store(0); }
        } else {
            // Wide Left Reactive Pill: Toast/Clipboard preview OR Mic/Cam labels + colorful visualizer
            float cx = 14.0f;
            const float cy = h * 0.5f;
            if (!toastText.empty()) {
                Gdiplus::SolidBrush dotB(toastIsClip ? Gdiplus::Color(255, 251, 191, 36) : Gdiplus::Color(255, 167, 139, 250));
                g.FillEllipse(&dotB, cx - 3.5f, cy - 3.5f, 7.0f, 7.0f);
                Gdiplus::Font tf(L"Segoe UI", PtToPx(8.8f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
                Gdiplus::SolidBrush tw(Gdiplus::Color(255, 248, 250, 252));
                Gdiplus::StringFormat ell;
                ell.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                ell.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
                ell.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
                g.DrawString(toastText.c_str(), -1, &tf, Gdiplus::RectF(cx + 9.0f, 0.0f, static_cast<float>(w) - cx - 18.0f, static_cast<float>(h)), &ell, &tw);
            } else {
                Gdiplus::Font lblFont(L"Segoe UI", PtToPx(7.6f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
                Gdiplus::StringFormat lfmt;
                lfmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                if (mic) {
                    Gdiplus::SolidBrush micGlow(Gdiplus::Color(90, 255, 149, 0));
                    g.FillEllipse(&micGlow, cx - 6.0f, cy - 6.0f, 12.0f, 12.0f);
                    Gdiplus::SolidBrush micB(Gdiplus::Color(255, 255, 149, 0));
                    g.FillEllipse(&micB, cx - 3.8f, cy - 3.8f, 7.6f, 7.6f);
                    g.DrawString(L"MIC", -1, &lblFont, Gdiplus::RectF(cx + 6.0f, 0.0f, 26.0f, static_cast<float>(h)), &lfmt, &micB);
                    cx += 36.0f;
                }
                if (cam) {
                    Gdiplus::SolidBrush camGlow(Gdiplus::Color(90, 52, 199, 89));
                    g.FillEllipse(&camGlow, cx - 6.0f, cy - 6.0f, 12.0f, 12.0f);
                    Gdiplus::SolidBrush camB(Gdiplus::Color(255, 52, 199, 89));
                    g.FillEllipse(&camB, cx - 3.8f, cy - 3.8f, 7.6f, 7.6f);
                    g.DrawString(L"CAM", -1, &lblFont, Gdiplus::RectF(cx + 6.0f, 0.0f, 28.0f, static_cast<float>(h)), &lfmt, &camB);
                    cx += 38.0f;
                }
                if (audioPeak > 0.015f) {
                    const float startX = (mic || cam) ? (cx + 2.0f) : 4.0f;
                    const float availW = static_cast<float>(w) - startX - 4.0f;
                    const int barCount = kSpecBands;
                    const float step = availW / static_cast<float>(barCount);
                    const float bw = (std::max)(1.8f, step - 2.4f);  // Crisp thin white lines
                    const float baseY = static_cast<float>(h) - 1.0f;
                    const float maxH = static_cast<float>(h) - 4.0f;

                    std::array<float, kSpecBands> bands{};
                    {
                        std::lock_guard<std::mutex> lock(g_specMtx);
                        bands = g_specLevels;
                    }

                    // Very subtle white ambient glow along the bottom edge (no hard border)
                    const float auraAlpha = std::clamp(audioPeak * 34.0f, 6.0f, 22.0f);
                    Gdiplus::LinearGradientBrush haloGrad(
                        Gdiplus::PointF(0.0f, baseY), Gdiplus::PointF(0.0f, baseY - maxH),
                        Gdiplus::Color(static_cast<BYTE>(auraAlpha), 255, 255, 255),
                        Gdiplus::Color(0, 255, 255, 255));
                    g.FillRectangle(&haloGrad, startX - 2.0f, baseY - maxH, availW + 4.0f, maxH);

                    Gdiplus::SolidBrush dimTick(Gdiplus::Color(90, 255, 255, 255));
                    for (int i = 0; i < barCount; ++i) {
                        const float lv = bands[i];
                        const float bx = startX + i * step + (step - bw) * 0.5f;
                        if (lv <= 0.015f) {
                            g.FillRectangle(&dimTick, bx, baseY - 1.5f, bw, 1.5f);
                        } else {
                            const float bh = std::clamp(lv * maxH, 2.0f, maxH);
                            // Flat/low stays pure white; higher tones shift smoothly: White -> Soft Cyan -> Amber -> Coral
                            BYTE rr = 255, gg = 255, bb = 255;
                            if (lv > 0.80f) {
                                const float k = std::clamp((lv - 0.80f) / 0.20f, 0.0f, 1.0f);
                                rr = 255;
                                gg = static_cast<BYTE>(196 + (96 - 196) * k);
                                bb = static_cast<BYTE>(86 + (112 - 86) * k);
                            } else if (lv > 0.55f) {
                                const float k = (lv - 0.55f) / 0.25f;
                                rr = static_cast<BYTE>(112 + (255 - 112) * k);
                                gg = static_cast<BYTE>(228 + (196 - 228) * k);
                                bb = static_cast<BYTE>(255 + (86 - 255) * k);
                            } else if (lv > 0.28f) {
                                const float k = (lv - 0.28f) / 0.27f;
                                rr = static_cast<BYTE>(255 + (112 - 255) * k);
                                gg = static_cast<BYTE>(255 + (228 - 255) * k);
                                bb = 255;
                            }
                            if (lv > 0.28f) {
                                // Smooth gradient from crisp white base up to peak tone color
                                Gdiplus::LinearGradientBrush barGrad(
                                    Gdiplus::PointF(0.0f, baseY), Gdiplus::PointF(0.0f, baseY - bh),
                                    Gdiplus::Color(255, 255, 255, 255), Gdiplus::Color(255, rr, gg, bb));
                                g.FillRectangle(&barGrad, bx, baseY - bh, bw, bh);
                            } else {
                                Gdiplus::SolidBrush barW(Gdiplus::Color(255, 255, 255, 255));
                                g.FillRectangle(&barW, bx, baseY - bh, bw, bh);
                            }
                        }
                    }
                }
            }
        }
    }

    POINT ptSrc{0, 0};
    POINT ptDst{x, y};
    SIZE sz{w, h};
    BLENDFUNCTION bf{};
    bf.BlendOp = AC_SRC_OVER;
    bf.SourceConstantAlpha = 255;
    bf.AlphaFormat = AC_SRC_ALPHA;

    UpdateLayeredWindow(hwnd, screenDC, &ptDst, &sz, memDC, &ptSrc, 0, &bf, ULW_ALPHA);
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);

    SelectObject(memDC, oldBmp);
    DeleteObject(bmp);
    DeleteDC(memDC);
    ReleaseDC(nullptr, screenDC);
}

int MeasureSegmentsPillWidth(const std::vector<std::wstring>& segs) {
    HDC screenDC = GetDC(nullptr);
    Gdiplus::Graphics g(screenDC);
    Gdiplus::Font font(L"Segoe UI", PtToPx(10.6f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
    int total = DpiPx(22);
    for (size_t i = 0; i < segs.size(); ++i) {
        total += MeasureSegmentWidth(g, font, segs[i]);
        if (i + 1 < segs.size()) total += DpiPx(15);  // 7px gap + 1px divider + 7px gap
    }
    ReleaseDC(nullptr, screenDC);
    return total;
}

struct MediaInfo {
    HWND hwnd = nullptr;
    DWORD pid = 0;
    std::wstring title = L"Live Audio";
};

MediaInfo g_mediaInfo;
std::mutex g_mediaMtx;
float g_appVolume = 1.0f;
bool g_appMuted = false;
DWORD g_lastThumbTick = 0;
Gdiplus::Bitmap* g_cachedThumb = nullptr;
std::mutex g_thumbMtx;
std::atomic<bool> g_thumbCapturing{false};
bool g_volExpanded = false;
bool g_volDragging = false;
DWORD g_volExpandGraceUntil = 0;

// Per-app audio session volume (controls ONLY the playing app: YouTube/Firefox/VLC/etc.)
ISimpleAudioVolume* FindPlayingAppVolume(DWORD targetPid, bool& outMuted, float& outVol) {
    outMuted = false;
    outVol = 1.0f;
    IMMDeviceEnumerator* enumerator = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&enumerator))) || !enumerator) return nullptr;
    IMMDevice* device = nullptr;
    if (FAILED(enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, &device)) || !device) {
        enumerator->Release();
        return nullptr;
    }
    IAudioSessionManager2* mgr = nullptr;
    if (FAILED(device->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&mgr))) || !mgr) {
        device->Release();
        enumerator->Release();
        return nullptr;
    }
    IAudioSessionEnumerator* se = nullptr;
    if (FAILED(mgr->GetSessionEnumerator(&se)) || !se) {
        mgr->Release();
        device->Release();
        enumerator->Release();
        return nullptr;
    }

    int count = 0;
    se->GetCount(&count);
    ISimpleAudioVolume* exactMatch = nullptr;
    ISimpleAudioVolume* activeFallback = nullptr;
    float bestPeak = 0.0f;

    for (int i = 0; i < count; ++i) {
        IAudioSessionControl* ctrl = nullptr;
        if (FAILED(se->GetSession(i, &ctrl)) || !ctrl) continue;

        AudioSessionState st = AudioSessionStateInactive;
        ctrl->GetState(&st);

        IAudioSessionControl2* c2 = nullptr;
        DWORD spid = 0;
        if (SUCCEEDED(ctrl->QueryInterface(__uuidof(IAudioSessionControl2), reinterpret_cast<void**>(&c2))) && c2) {
            c2->GetProcessId(&spid);
            c2->Release();
        }

        ISimpleAudioVolume* vol = nullptr;
        if (SUCCEEDED(ctrl->QueryInterface(__uuidof(ISimpleAudioVolume), reinterpret_cast<void**>(&vol))) && vol) {
            if (targetPid != 0 && spid == targetPid && !exactMatch) {
                exactMatch = vol;
                exactMatch->AddRef();
            }
            if (st == AudioSessionStateActive && spid != 0) {
                float pk = 0.01f;
                WhAudioMeterInfo* mi = nullptr;
                if (SUCCEEDED(ctrl->QueryInterface(kIidIAudioMeterInfo, reinterpret_cast<void**>(&mi))) && mi) {
                    mi->GetPeakValue(&pk);
                    mi->Release();
                }
                if (pk >= bestPeak) {
                    bestPeak = pk;
                    if (activeFallback) activeFallback->Release();
                    activeFallback = vol;
                    activeFallback->AddRef();
                }
            }
            vol->Release();
        }
        ctrl->Release();
    }

    se->Release();
    mgr->Release();
    device->Release();
    enumerator->Release();

    // Prefer actively playing session (handles multi-process browsers like Firefox/Chrome cleanly)
    ISimpleAudioVolume* chosen = activeFallback ? activeFallback : exactMatch;
    if (chosen == activeFallback && exactMatch) exactMatch->Release();
    if (chosen == exactMatch && activeFallback) activeFallback->Release();
    if (chosen) {
        BOOL m = FALSE;
        chosen->GetMute(&m);
        chosen->GetMasterVolume(&outVol);
        outMuted = (m != FALSE);
    }
    return chosen;
}

void AdjustPlayingAppVolume(float delta) {
    DWORD pid = 0;
    { std::lock_guard<std::mutex> lock(g_mediaMtx); pid = g_mediaInfo.pid; }
    bool muted = false;
    float vol = 1.0f;
    ISimpleAudioVolume* sv = FindPlayingAppVolume(pid, muted, vol);
    if (!sv) return;
    float next = std::clamp(vol + delta, 0.0f, 1.0f);
    sv->SetMasterVolume(next, nullptr);
    if (muted && next > 0.01f) sv->SetMute(FALSE, nullptr);
    g_appVolume = next;
    g_appMuted = (next <= 0.005f);
    sv->Release();
}

void RefreshPlayingAppVolume() {
    DWORD pid = 0;
    { std::lock_guard<std::mutex> lock(g_mediaMtx); pid = g_mediaInfo.pid; }
    bool muted = false;
    float vol = 1.0f;
    ISimpleAudioVolume* sv = FindPlayingAppVolume(pid, muted, vol);
    if (sv) {
        g_appVolume = vol;
        g_appMuted = muted;
        sv->Release();
    }
}

void SetPlayingAppVolume(float level) {
    DWORD pid = 0;
    { std::lock_guard<std::mutex> lock(g_mediaMtx); pid = g_mediaInfo.pid; }
    bool muted = false;
    float vol = 1.0f;
    ISimpleAudioVolume* sv = FindPlayingAppVolume(pid, muted, vol);
    if (!sv) return;
    float next = std::clamp(level, 0.0f, 1.0f);
    sv->SetMasterVolume(next, nullptr);
    sv->SetMute(next <= 0.005f ? TRUE : FALSE, nullptr);
    g_appVolume = next;
    g_appMuted = (next <= 0.005f);
    sv->Release();
}

void CaptureMediaWindowThumb(HWND srcHwnd, bool isYouTube) {
    if (!srcHwnd || !IsWindow(srcHwnd) || IsIconic(srcHwnd) || IsHungAppWindow(srcHwnd)) return;
    RECT rc{};
    if (!GetClientRect(srcHwnd, &rc)) return;
    const int sw = rc.right - rc.left;
    const int sh = rc.bottom - rc.top;
    if (sw < 160 || sh < 120) return;

    HDC wdc = GetDC(srcHwnd);
    if (!wdc) return;
    HDC mdc = CreateCompatibleDC(wdc);
    HBITMAP bmp = CreateCompatibleBitmap(wdc, sw, sh);
    HGDIOBJ old = SelectObject(mdc, bmp);

    BOOL ok = PrintWindow(srcHwnd, mdc, 2 /* PW_RENDERFULLCONTENT */);
    if (!ok) ok = BitBlt(mdc, 0, 0, sw, sh, wdc, 0, 0, SRCCOPY);

    SelectObject(mdc, old);
    DeleteDC(mdc);
    ReleaseDC(srcHwnd, wdc);

    if (ok && g_running.load()) {
        Gdiplus::Bitmap* raw = Gdiplus::Bitmap::FromHBITMAP(bmp, nullptr);
        if (raw && raw->GetLastStatus() == Gdiplus::Ok) {
            Gdiplus::Bitmap* nextBmp = raw;
            if (isYouTube && sw > 500 && sh > 300) {
                const int cx = static_cast<int>(sw * 0.018f);
                const int cy = static_cast<int>(sh * 0.145f);
                const int cw = static_cast<int>(sw * 0.685f);
                const int ch = static_cast<int>(sh * 0.675f);
                Gdiplus::Bitmap* cropped = new Gdiplus::Bitmap(cw, ch, PixelFormat32bppARGB);
                Gdiplus::Graphics cg(cropped);
                cg.DrawImage(raw, Gdiplus::Rect(0, 0, cw, ch), cx, cy, cw, ch, Gdiplus::UnitPixel);
                delete raw;
                nextBmp = cropped;
            }
            if (g_running.load()) {
                std::lock_guard<std::mutex> lock(g_thumbMtx);
                if (g_cachedThumb) delete g_cachedThumb;
                g_cachedThumb = nextBmp;
            } else {
                delete nextBmp;
            }
        } else if (raw) {
            delete raw;
        }
    }
    DeleteObject(bmp);
}

void QueueMediaThumbCapture(HWND srcHwnd, bool isYouTube) {
    if (!srcHwnd || !g_running.load() || g_thumbCapturing.exchange(true)) return;
    if (g_thumbThread && g_thumbThread->joinable()) {
        g_thumbThread->join();
        g_thumbThread.reset();
    }
    g_thumbThread.emplace([srcHwnd, isYouTube]() {
        CaptureMediaWindowThumb(srcHwnd, isYouTube);
        g_thumbCapturing.store(false);
    });
}

// Window proc
void SendMediaKey(WORD vk) {
    INPUT inputs[2]{};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = vk;
    inputs[0].ki.dwFlags = KEYEVENTF_EXTENDEDKEY;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = vk;
    inputs[1].ki.dwFlags = KEYEVENTF_EXTENDEDKEY | KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

LRESULT CALLBACK PillWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_MOUSEACTIVATE) {
        return MA_NOACTIVATE;
    }
    if (msg == WM_MOUSEWHEEL && hwnd == g_weatherHwnd) {
        const short wheel = GET_WHEEL_DELTA_WPARAM(wp);
        g_weatherScroll = std::clamp(g_weatherScroll + (wheel > 0 ? -1 : 1), 0, 18);
        return 0;
    }
    if (msg == WM_MOUSEWHEEL && hwnd == g_clockHwnd) {
        POINT pt{};
        GetCursorPos(&pt);
        RECT rc{};
        if (GetWindowRect(g_clockHwnd, &rc) && (pt.x - rc.left) >= DpiPx(158)) {
            const short wheel = GET_WHEEL_DELTA_WPARAM(wp);
            // Scroll down -> next month, scroll up -> previous month
            g_calMonthOffset = std::clamp(g_calMonthOffset + (wheel > 0 ? -1 : 1), -120, 120);
        }
        return 0;
    }
    if (msg == WM_MOUSEWHEEL && hwnd == g_leftCardHwnd) {
        const short wheel = GET_WHEEL_DELTA_WPARAM(wp);
        AdjustPlayingAppVolume(wheel > 0 ? 0.05f : -0.05f);
        return 0;
    }
    if (msg == WM_MOUSEMOVE && hwnd == g_leftCardHwnd && g_volDragging) {
        const int mx = static_cast<short>(LOWORD(lp));
        // Expanded slider track inside card (x = 186..288 at 100% DPI)
        const float level = std::clamp(static_cast<float>(mx - DpiPx(186)) / DpiF(102.0f), 0.0f, 1.0f);
        SetPlayingAppVolume(level);
        return 0;
    }
    if (msg == WM_LBUTTONUP && hwnd == g_leftCardHwnd && g_volDragging) {
        g_volDragging = false;
        ReleaseCapture();
        return 0;
    }
    if (msg == WM_LBUTTONDOWN) {
        if (hwnd == g_leftCardHwnd) {
            const int mx = static_cast<short>(LOWORD(lp));
            const int my = static_cast<short>(HIWORD(lp));
            // Expanded volume slider pill click / drag
            if (g_volExpanded && my >= DpiPx(20) && my <= DpiPx(60) && mx >= DpiPx(178) && mx <= DpiPx(298)) {
                g_volDragging = true;
                SetCapture(hwnd);
                const float level = std::clamp(static_cast<float>(mx - DpiPx(186)) / DpiF(102.0f), 0.0f, 1.0f);
                SetPlayingAppVolume(level);
                return 0;
            }
            // Collapsed single speaker button (toggle mute on direct click)
            if (my >= DpiPx(20) && my <= DpiPx(60) && mx >= DpiPx(292) && mx <= DpiPx(332)) {
                SetPlayingAppVolume(g_appMuted ? 0.8f : 0.0f);
                return 0;
            }
            // Bottom centered glass circular buttons: Prev | Play/Pause | Next (base w=348, h=248)
            if (my >= DpiPx(178) && my <= DpiPx(232)) {
                if (mx >= DpiPx(96) && mx < DpiPx(146)) {
                    SendMediaKey(VK_MEDIA_PREV_TRACK);
                } else if (mx >= DpiPx(146) && mx <= DpiPx(202)) {
                    SendMediaKey(VK_MEDIA_PLAY_PAUSE);
                } else if (mx > DpiPx(202) && mx <= DpiPx(252)) {
                    SendMediaKey(VK_MEDIA_NEXT_TRACK);
                }
            }
            return 0;
        }
    }
    if (msg == WM_LBUTTONUP && hwnd == g_rightHwnd) {
        POINT pt{};
        GetCursorPos(&pt);
        if (pt.x >= g_clockLeft.load() && pt.x <= g_clockRight.load()) {
            ShellExecuteW(nullptr, L"open", L"ms-settings:dateandtime", nullptr, nullptr, SW_SHOWNORMAL);
        }
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

float GetTaskbarDpiScale(HWND taskbar) {
    UINT dpi = taskbar ? GetDpiForWindow(taskbar) : 96;
    if (dpi == 0) dpi = 96;
    return static_cast<float>(dpi) / 96.0f;
}

DWORD ReadExplorerAdvancedDword(PCWSTR name, DWORD fallback) {
    HKEY hk = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", 0, KEY_READ, &hk) == ERROR_SUCCESS) {
        DWORD val = fallback, sz = sizeof(val);
        const LONG r = RegQueryValueExW(hk, name, nullptr, nullptr, reinterpret_cast<BYTE*>(&val), &sz);
        RegCloseKey(hk);
        if (r == ERROR_SUCCESS) return val;
    }
    return fallback;
}

bool IsWindowCloaked(HWND hw) {
    using DwmGetWindowAttributeFn = HRESULT(WINAPI*)(HWND, DWORD, PVOID, DWORD);
    static DwmGetWindowAttributeFn fn = []() -> DwmGetWindowAttributeFn {
        HMODULE mod = LoadLibraryW(L"dwmapi.dll");
        return mod ? reinterpret_cast<DwmGetWindowAttributeFn>(GetProcAddress(mod, "DwmGetWindowAttribute")) : nullptr;
    }();
    if (!fn) return false;
    DWORD cloaked = 0;
    if (SUCCEEDED(fn(hw, 14 /* DWMWA_CLOAKED */, &cloaked, sizeof(cloaked)))) {
        return cloaked != 0;
    }
    return false;
}

BOOL CALLBACK CountVisibleTaskbarAppsProc(HWND hw, LPARAM lp) {
    if (!IsWindowVisible(hw)) return TRUE;
    if (GetWindow(hw, GW_OWNER) != nullptr) return TRUE;
    const LONG_PTR ex = GetWindowLongPtrW(hw, GWL_EXSTYLE);
    if (ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) return TRUE;
    if (IsWindowCloaked(hw)) return TRUE;
    RECT wrc{};
    if (!GetWindowRect(hw, &wrc) || (wrc.right - wrc.left) < 40 || (wrc.bottom - wrc.top) < 40) return TRUE;
    wchar_t title[4] = {};
    if (GetWindowTextW(hw, title, ARRAYSIZE(title)) <= 0) return TRUE;
    (*reinterpret_cast<int*>(lp))++;
    return TRUE;
}

void GetTaskbarZones(RECT& taskbarRc, int& trayLeft, int& estimatedCenterLeft, int& estimatedCenterRight,
                     bool& outLeftAligned, bool& outWidgetsEnabled) {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!taskbar) {
        SetRectEmpty(&taskbarRc);
        return;
    }
    GetWindowRect(taskbar, &taskbarRc);
    g_dpiScale = GetTaskbarDpiScale(taskbar);
    HWND tray = FindWindowExW(taskbar, nullptr, L"TrayNotifyWnd", nullptr);
    RECT trayRc{};
    if (tray && GetWindowRect(tray, &trayRc)) {
        trayLeft = trayRc.left;
    } else {
        trayLeft = taskbarRc.right - DpiPx(160);
    }

    int appCount = 0;
    EnumWindows(CountVisibleTaskbarAppsProc, reinterpret_cast<LPARAM>(&appCount));

    outLeftAligned = (ReadExplorerAdvancedDword(L"TaskbarAl", 1) == 0);
    outWidgetsEnabled = (ReadExplorerAdvancedDword(L"TaskbarDa", 1) != 0);

    const int approxIcons = std::clamp(appCount + 6, 6, 18);
    if (outLeftAligned) {
        estimatedCenterLeft = taskbarRc.left + DpiPx(44);
        estimatedCenterRight = taskbarRc.left + DpiPx((approxIcons + 3) * 44);
    } else {
        const int clusterHalf = DpiPx(approxIcons * 22.0f);
        const int centerX = (taskbarRc.left + taskbarRc.right) / 2;
        estimatedCenterLeft = centerX - clusterHalf;
        estimatedCenterRight = centerX + clusterHalf;
    }
}

// Shared Minimal Glassy Chrome Helper (top sheen + dual-tone glass rim)
void FillGlassyCard(Gdiplus::Graphics& g, Gdiplus::GraphicsPath& card, float w, float h,
                    Gdiplus::Color topCol, Gdiplus::Color botCol) {
    Gdiplus::LinearGradientBrush bg(Gdiplus::PointF(0, 0), Gdiplus::PointF(0, h), topCol, botCol);
    g.FillPath(&bg, &card);

    // Subtle specular glass sheen along the upper third
    g.SetClip(&card);
    Gdiplus::LinearGradientBrush sheen(
        Gdiplus::PointF(0, 0), Gdiplus::PointF(0, h * 0.44f),
        Gdiplus::Color(34, 255, 255, 255), Gdiplus::Color(0, 255, 255, 255));
    g.FillRectangle(&sheen, 0.0f, 0.0f, w, h * 0.44f);
    // Soft bottom vignette for premium depth
    Gdiplus::LinearGradientBrush botVig(
        Gdiplus::PointF(0, h * 0.72f), Gdiplus::PointF(0, h),
        Gdiplus::Color(0, 0, 0, 0), Gdiplus::Color(48, 0, 0, 0));
    g.FillRectangle(&botVig, 0.0f, h * 0.72f, w, h * 0.28f);
    g.ResetClip();
}

void DrawGlassyRim(Gdiplus::Graphics& g, Gdiplus::GraphicsPath& card, float h) {
    // Subtle dark outer halo for floating glass separation
    Gdiplus::Pen halo(Gdiplus::Color(68, 0, 0, 0), 2.4f);
    g.DrawPath(&halo, &card);

    // Crisp dual-tone gradient glass rim
    Gdiplus::LinearGradientBrush rimGrad(
        Gdiplus::PointF(0, 0), Gdiplus::PointF(0, h),
        Gdiplus::Color(175, 255, 255, 255), Gdiplus::Color(48, 255, 255, 255));
    Gdiplus::Pen rim(&rimGrad, 1.25f);
    g.DrawPath(&rim, &card);
}

inline float EaseOutCubic(float t) {
    const float inv = 1.0f - std::clamp(t, 0.0f, 1.0f);
    return 1.0f - inv * inv * inv;
}

inline float EaseInCubic(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return t * t * t;
}

// Minimal Modern Weather Hover Card
bool ContainsNoCase(const std::wstring& hay, const wchar_t* needle) {
    std::wstring h = hay, n = needle;
    std::transform(h.begin(), h.end(), h.begin(), ::towlower);
    std::transform(n.begin(), n.end(), n.begin(), ::towlower);
    return h.find(n) != std::wstring::npos;
}

void DrawWeatherIcon(Gdiplus::Graphics& g, float cx, float cy, float size, bool isNight, bool isCloud, bool isRain, bool isThunder = false) {
    const float r = size * 0.34f;
    if (isNight && !isRain && !isCloud && !isThunder) {
        Gdiplus::SolidBrush moon(Gdiplus::Color(255, 240, 226, 185));
        g.FillEllipse(&moon, cx - r, cy - r, r * 2.0f, r * 2.0f);
        Gdiplus::SolidBrush cut(Gdiplus::Color(255, 34, 41, 56));
        g.FillEllipse(&cut, cx - r * 0.25f, cy - r * 1.15f, r * 1.75f, r * 1.75f);
        return;
    }
    if (!isRain && !isThunder) {
        Gdiplus::SolidBrush sun(Gdiplus::Color(255, 246, 198, 92));
        const float ox = isCloud ? -size * 0.14f : 0.0f;
        const float oy = isCloud ? -size * 0.12f : 0.0f;
        g.FillEllipse(&sun, cx + ox - r * 0.85f, cy + oy - r * 0.85f, r * 1.7f, r * 1.7f);
    }
    if (isCloud || isRain || isThunder) {
        Gdiplus::SolidBrush cl(Gdiplus::Color(245, 228, 232, 240));
        const float cw = size * 0.68f;
        const float ch = size * 0.34f;
        g.FillEllipse(&cl, cx - cw * 0.50f, cy + size * 0.00f, cw * 0.52f, ch);
        g.FillEllipse(&cl, cx - cw * 0.22f, cy - size * 0.16f, cw * 0.56f, ch * 1.35f);
        g.FillEllipse(&cl, cx + cw * 0.06f, cy + size * 0.00f, cw * 0.44f, ch);
        g.FillRectangle(&cl, cx - cw * 0.26f, cy + size * 0.11f, cw * 0.54f, ch * 0.60f);
    }
    if (isThunder) {
        Gdiplus::PointF bolt[6] = {
            {cx + size * 0.04f, cy + size * 0.18f},
            {cx - size * 0.12f, cy + size * 0.38f},
            {cx + size * 0.00f, cy + size * 0.38f},
            {cx - size * 0.08f, cy + size * 0.58f},
            {cx + size * 0.14f, cy + size * 0.32f},
            {cx + size * 0.01f, cy + size * 0.32f}
        };
        Gdiplus::SolidBrush yellow(Gdiplus::Color(255, 250, 204, 21));
        g.FillPolygon(&yellow, bolt, 6);
    } else if (isRain) {
        Gdiplus::Pen drop(Gdiplus::Color(235, 96, 185, 248), 1.8f);
        drop.SetStartCap(Gdiplus::LineCapRound);
        drop.SetEndCap(Gdiplus::LineCapRound);
        g.DrawLine(&drop, cx - size * 0.16f, cy + size * 0.36f, cx - size * 0.22f, cy + size * 0.50f);
        g.DrawLine(&drop, cx, cy + size * 0.36f, cx - size * 0.06f, cy + size * 0.50f);
        g.DrawLine(&drop, cx + size * 0.16f, cy + size * 0.36f, cx + size * 0.10f, cy + size * 0.50f);
    }
}

void DrawWeatherHeroScene(Gdiplus::Graphics& g, float w, float h, bool isNight, bool isCloud, bool isRain, bool isThunder, int phase) {
    // Rich sky backdrop matching current weather
    Gdiplus::Color skyTop, skyBot, hillCol;
    if (isThunder) {
        skyTop = Gdiplus::Color(255, 22, 28, 48);
        skyBot = Gdiplus::Color(255, 34, 42, 66);
        hillCol = Gdiplus::Color(255, 16, 22, 34);
    } else if (isRain) {
        skyTop = Gdiplus::Color(255, 38, 66, 78);
        skyBot = Gdiplus::Color(255, 58, 92, 102);
        hillCol = Gdiplus::Color(255, 26, 48, 56);
    } else if (isNight) {
        skyTop = Gdiplus::Color(255, 16, 22, 46);
        skyBot = Gdiplus::Color(255, 32, 42, 76);
        hillCol = Gdiplus::Color(255, 14, 18, 34);
    } else if (isCloud) {
        skyTop = Gdiplus::Color(255, 52, 68, 92);
        skyBot = Gdiplus::Color(255, 78, 94, 114);
        hillCol = Gdiplus::Color(255, 36, 48, 64);
    } else {
        skyTop = Gdiplus::Color(255, 42, 108, 178);
        skyBot = Gdiplus::Color(255, 116, 168, 206);
        hillCol = Gdiplus::Color(255, 32, 78, 102);
    }
    Gdiplus::LinearGradientBrush sky(Gdiplus::PointF(0, 0), Gdiplus::PointF(0, h), skyTop, skyBot);
    g.FillRectangle(&sky, 0.0f, 0.0f, w, h);

    // Sun / Moon / Stars / Lightning
    if (isNight && !isRain && !isThunder) {
        Gdiplus::SolidBrush star(Gdiplus::Color(190, 255, 255, 255));
        const float sx[] = {175, 210, 248, 290, 330, 362, 228, 315};
        const float sy[] = {24, 42, 18, 34, 22, 48, 58, 52};
        for (int i = 0; i < 8; ++i) g.FillEllipse(&star, sx[i], sy[i], 2.2f, 2.2f);
        Gdiplus::SolidBrush moon(Gdiplus::Color(255, 248, 232, 180));
        g.FillEllipse(&moon, 296.0f, 24.0f, 44.0f, 44.0f);
        Gdiplus::SolidBrush mCut(skyTop);
        g.FillEllipse(&mCut, 310.0f, 18.0f, 40.0f, 40.0f);
    } else if (!isRain && !isThunder && !isCloud) {
        Gdiplus::SolidBrush sunGlow(Gdiplus::Color(70, 255, 220, 120));
        g.FillEllipse(&sunGlow, 272.0f, 8.0f, 94.0f, 94.0f);
        Gdiplus::SolidBrush sun(Gdiplus::Color(255, 253, 210, 88));
        g.FillEllipse(&sun, 292.0f, 28.0f, 54.0f, 54.0f);
    }
    if (isCloud || isRain || isThunder) {
        if (isCloud && !isRain && !isThunder && !isNight) {
            // Soft warm sun peeking behind the cloud
            Gdiplus::SolidBrush sg(Gdiplus::Color(55, 253, 210, 88));
            g.FillEllipse(&sg, 286.0f, 12.0f, 76.0f, 76.0f);
            Gdiplus::SolidBrush sun(Gdiplus::Color(255, 253, 210, 96));
            g.FillEllipse(&sun, 302.0f, 28.0f, 44.0f, 44.0f);
        }
        // Solid unified cloud (zero internal overlap seams!)
        Gdiplus::Color clCol = isThunder ? Gdiplus::Color(255, 62, 72, 96) : Gdiplus::Color(255, 224, 232, 240);
        Gdiplus::SolidBrush cl(clCol);
        g.FillEllipse(&cl, 240.0f, 48.0f, 58.0f, 40.0f);
        g.FillEllipse(&cl, 268.0f, 28.0f, 70.0f, 56.0f);
        g.FillEllipse(&cl, 314.0f, 46.0f, 56.0f, 42.0f);
        g.FillRectangle(&cl, 264.0f, 62.0f, 80.0f, 26.0f);
    }
    if (isThunder) {
        Gdiplus::PointF bolt[6] = {{306,44},{288,76},{304,76},{292,110},{322,68},{305,68}};
        Gdiplus::SolidBrush ylw(Gdiplus::Color(245, 250, 204, 21));
        g.FillPolygon(&ylw, bolt, 6);
    }

    // Distant rolling hills / shoreline
    Gdiplus::GraphicsPath hills;
    hills.AddLine(0.0f, h, 0.0f, h - 32.0f);
    hills.AddBezier(0.0f, h - 36.0f, 110.0f, h - 54.0f, 240.0f, h - 22.0f, w, h - 38.0f);
    hills.AddLine(w, h, 0.0f, h);
    Gdiplus::SolidBrush hb(hillCol);
    g.FillPath(&hb, &hills);

    // Raindrops + person holding an umbrella (like user's reference!)
    if (isRain || isThunder) {
        Gdiplus::SolidBrush umb(Gdiplus::Color(255, 108, 92, 198));
        g.FillPie(&umb, 266.0f, 58.0f, 64.0f, 36.0f, 180.0f, 180.0f);
        Gdiplus::Pen pole(Gdiplus::Color(235, 220, 225, 235), 2.0f);
        g.DrawLine(&pole, 298.0f, 76.0f, 298.0f, 104.0f);
        // Silhouette person
        Gdiplus::SolidBrush fig(Gdiplus::Color(255, 24, 38, 52));
        g.FillEllipse(&fig, 293.0f, 84.0f, 11.0f, 11.0f);
        g.FillRectangle(&fig, 291.0f, 96.0f, 15.0f, 28.0f);
        g.FillRectangle(&fig, 293.0f, 124.0f, 5.0f, 16.0f);
        g.FillRectangle(&fig, 300.0f, 124.0f, 5.0f, 16.0f);

        Gdiplus::Pen rain(Gdiplus::Color(115, 220, 240, 255), 1.2f);
        for (int i = 0; i < 18; ++i) {
            const float rx = std::fmod(i * 23.0f + phase * 3.0f, w);
            const float ry = std::fmod(i * 19.0f + phase * 9.0f, h - 14.0f);
            g.DrawLine(&rain, rx, ry, rx - 3.0f, ry + 11.0f);
        }
    }
}

void UpdateWeatherCard(HWND hwnd, int centerX, int anchorTop, const Telemetry& tel, const ModSettings& s, float anim = 1.0f, int slideDir = 0) {
    (void)s;
    if (!hwnd) return;
    anim = std::clamp(anim, 0.0f, 1.0f);
    const int w = 424;
    const int h = 358;
    const int heroH = 168;
    const int slideX = static_cast<int>(slideDir * (1.0f - anim) * 28.0f);
    const int bw = DpiPx(w), bh = DpiPx(h);
    int x = centerX - bw / 2 + DpiPx(static_cast<float>(slideX));
    const int slideY = DpiPx((1.0f - anim) * 14.0f);
    const int y = anchorTop - bh - DpiPx(10) + slideY;
    const int scrW = GetSystemMetrics(SM_CXSCREEN);
    if (x + bw > scrW - DpiPx(10)) x = scrW - bw - DpiPx(10);
    if (x < DpiPx(10)) x = DpiPx(10);

    static int s_anim = 0;
    s_anim++;

    const bool isThunder = ContainsNoCase(tel.weatherCond, L"thunder");
    const bool isRain = !isThunder && (ContainsNoCase(tel.weatherCond, L"rain") || ContainsNoCase(tel.weatherCond, L"drizzle") || ContainsNoCase(tel.weatherCond, L"shower"));
    const bool isCloud = ContainsNoCase(tel.weatherCond, L"cloud") || ContainsNoCase(tel.weatherCond, L"overcast") || ContainsNoCase(tel.weatherCond, L"fog") || ContainsNoCase(tel.weatherCond, L"haze");
    const bool isNight = !tel.weatherIsDay;

    HDC screenDC = GetDC(nullptr);
    HDC memDC = CreateCompatibleDC(screenDC);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = bw;
    bi.bmiHeader.biHeight = -bh;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screenDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ oldBmp = SelectObject(memDC, bmp);

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));
        g.ScaleTransform(g_dpiScale, g_dpiScale);

        Gdiplus::GraphicsPath card;
        AddRoundRect(card, 1.5f, 1.5f, static_cast<float>(w - 3), static_cast<float>(h - 3), 28.0f);
        g.SetClip(&card);

        // Style 1: Smoky Dark Glass + Dynamic Weather Hero Scene at top + Golden-Amber Curve
        DrawWeatherHeroScene(g, static_cast<float>(w), static_cast<float>(heroH), isNight, isCloud, isRain, isThunder, s_anim);

        // Smoky dark glass bottom panel (matching Style 1: 34,42,58 -> 22,26,38 -> 38,32,58)
        Gdiplus::LinearGradientBrush botBg(
            Gdiplus::PointF(0.0f, static_cast<float>(heroH - 18)),
            Gdiplus::PointF(static_cast<float>(w), static_cast<float>(h)),
            Gdiplus::Color(242, 26, 32, 46), Gdiplus::Color(246, 38, 32, 58));
        g.FillRectangle(&botBg, 0.0f, static_cast<float>(heroH - 18), static_cast<float>(w), static_cast<float>(h - heroH + 18));
        Gdiplus::LinearGradientBrush fade(Gdiplus::PointF(0, static_cast<float>(heroH - 54)), Gdiplus::PointF(0, static_cast<float>(heroH - 14)),
                                          Gdiplus::Color(0, 26, 32, 46), Gdiplus::Color(242, 26, 32, 46));
        g.FillRectangle(&fade, 0.0f, static_cast<float>(heroH - 54), static_cast<float>(w), 40.0f);
        Gdiplus::LinearGradientBrush topSheen(Gdiplus::PointF(0, 0), Gdiplus::PointF(0, 78.0f),
                                              Gdiplus::Color(30, 255, 255, 255), Gdiplus::Color(0, 255, 255, 255));
        g.FillRectangle(&topSheen, 0.0f, 0.0f, static_cast<float>(w), 78.0f);
        g.ResetClip();

        DrawGlassyRim(g, card, static_cast<float>(h));

        // Hero Overlay Text (Style 1 typography + Golden-Amber Wind/Humidity accent)
        Gdiplus::SolidBrush white(Gdiplus::Color(255, 246, 248, 252));
        Gdiplus::SolidBrush softWhite(Gdiplus::Color(235, 224, 232, 244));
        Gdiplus::SolidBrush muted(Gdiplus::Color(205, 168, 178, 198));
        Gdiplus::SolidBrush goldAmber(Gdiplus::Color(255, 250, 204, 21));

        Gdiplus::Font bigFont(L"Segoe UI", PtToPxBase(34.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font condFont(L"Segoe UI", PtToPxBase(12.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font metaFont(L"Segoe UI", PtToPxBase(9.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font cityFont(L"Segoe UI", PtToPxBase(8.8f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);

        const float padX = 28.0f;
        g.DrawString(tel.tempBig.c_str(), -1, &bigFont, Gdiplus::PointF(padX, 18.0f), &white);
        g.DrawString(tel.weatherCond.c_str(), -1, &condFont, Gdiplus::PointF(padX, 84.0f), &white);
        std::wstring hlLine = tel.weatherCity + L"  \x00B7  Feels " + tel.weatherFeels + L"  \x00B7  \x2191" + tel.weatherHigh + L" \x2193" + tel.weatherLow;
        g.DrawString(hlLine.c_str(), -1, &metaFont, Gdiplus::PointF(padX, 114.0f), &softWhite);
        std::wstring whLine = L"Wind " + tel.weatherWind + L"   \x00B7   Humidity " + tel.weatherHumidity;
        g.DrawString(whLine.c_str(), -1, &metaFont, Gdiplus::PointF(padX, 138.0f), &goldAmber);

        // Bottom Scrollable 24-Hour Forecast Curve Card (aligned strictly to padX)
        g.DrawString(L"24-hour forecast  \x00B7  scroll", -1, &cityFont, Gdiplus::PointF(padX, 182.0f), &muted);

        const size_t total = tel.forecast.size();
        const int maxScroll = (total > 6) ? static_cast<int>(total - 6) : 0;
        const int off = std::clamp(g_weatherScroll, 0, maxScroll);
        const size_t count = (std::min)(static_cast<size_t>(6), (total > static_cast<size_t>(off)) ? (total - static_cast<size_t>(off)) : static_cast<size_t>(0));

        if (count > 0) {
            const float slotW = static_cast<float>(w - 32) / static_cast<float>(count);
            double minT = tel.forecast[off].tempNum, maxT = tel.forecast[off].tempNum;
            for (size_t i = 1; i < count; ++i) {
                const double tv = tel.forecast[off + i].tempNum;
                if (tv < minT) minT = tv;
                if (tv > maxT) maxT = tv;
            }
            const double span = (maxT - minT < 1.0) ? 1.0 : (maxT - minT);
            const float curveTop = 284.0f;
            const float curveBot = 330.0f;

            Gdiplus::Font hrFont(L"Segoe UI", PtToPxBase(8.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
            Gdiplus::Font rainFont(L"Segoe UI", PtToPxBase(7.4f), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
            Gdiplus::Font htFont(L"Segoe UI", PtToPxBase(9.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
            Gdiplus::SolidBrush rainCol(Gdiplus::Color(255, 110, 198, 250));
            Gdiplus::StringFormat cfmt;
            cfmt.SetAlignment(Gdiplus::StringAlignmentCenter);
            cfmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            cfmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

            std::vector<Gdiplus::PointF> pts;
            for (size_t i = 0; i < count; ++i) {
                const float cx = 16.0f + i * slotW + slotW * 0.5f;
                const float norm = static_cast<float>((tel.forecast[off + i].tempNum - minT) / span);
                pts.emplace_back(cx, curveBot - norm * (curveBot - curveTop));
            }

            if (pts.size() >= 2) {
                // Style 1: Warm Golden-Yellow area gradient fill underneath the curve
                Gdiplus::GraphicsPath wArea;
                wArea.AddCurve(pts.data(), static_cast<INT>(pts.size()), 0.45f);
                wArea.AddLine(pts.back().X, 342.0f, pts.front().X, 342.0f);
                wArea.CloseFigure();
                Gdiplus::LinearGradientBrush wFill(
                    Gdiplus::PointF(0.0f, curveTop - 16.0f), Gdiplus::PointF(0.0f, 342.0f),
                    Gdiplus::Color(86, 250, 204, 21), Gdiplus::Color(0, 250, 204, 21));
                g.FillPath(&wFill, &wArea);

                Gdiplus::Pen curvePen(Gdiplus::Color(255, 250, 204, 21), 2.5f);
                curvePen.SetStartCap(Gdiplus::LineCapRound);
                curvePen.SetEndCap(Gdiplus::LineCapRound);
                g.DrawCurve(&curvePen, pts.data(), static_cast<INT>(pts.size()), 0.45f);
            }

            for (size_t i = 0; i < count; ++i) {
                const auto& sl = tel.forecast[off + i];
                const float sx = 16.0f + i * slotW;
                const float cx = pts[i].X;
                const float cy = pts[i].Y;

                // Time label
                g.DrawString(sl.timeLabel.c_str(), -1, &hrFont, Gdiplus::RectF(sx, 208.0f, slotW, 15.0f), &cfmt, (off + i == 0) ? &white : &muted);

                // Accurate WMO icon (Thunder > Rain > Cloud > Clear)
                const bool slTh = (sl.code >= 95);
                const bool slRn = !slTh && ((sl.code >= 51 && sl.code <= 67) || (sl.code >= 80 && sl.code <= 82));
                const bool slCl = (sl.code >= 2 && sl.code <= 48);
                DrawWeatherIcon(g, cx, 234.0f, 20.0f, sl.isNight, slCl, slRn, slTh);

                // Precipitation chance
                wchar_t pb[12] = {};
                swprintf_s(pb, L"%d%%", sl.precipProb);
                g.DrawString(pb, -1, &rainFont, Gdiplus::RectF(sx, 250.0f, slotW, 13.0f), &cfmt, sl.precipProb > 0 ? &rainCol : &muted);

                // White marker dot + temp above curve
                g.FillEllipse(&white, cx - 3.3f, cy - 3.3f, 6.6f, 6.6f);
                g.DrawString(sl.temp.c_str(), -1, &htFont, Gdiplus::RectF(sx, cy - 21.0f, slotW, 16.0f), &cfmt, &white);
            }
        }
    }

    POINT ptSrc{0, 0};
    POINT ptDst{x, y};
    SIZE sz{bw, bh};
    const BYTE cardAlpha = static_cast<BYTE>(std::clamp(anim * 255.0f, 0.0f, 255.0f));
    BLENDFUNCTION bf{AC_SRC_OVER, 0, cardAlpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(hwnd, screenDC, &ptDst, &sz, memDC, &ptSrc, 0, &bf, ULW_ALPHA);
    if (!IsWindowVisible(hwnd)) ShowWindow(hwnd, SW_SHOWNOACTIVATE);

    SelectObject(memDC, oldBmp);
    DeleteObject(bmp);
    DeleteDC(memDC);
    ReleaseDC(nullptr, screenDC);
}

// Stacked Cyan Clock + Compact Monthly Calendar Hover Card
int DaysInMonth(int year, int month) {
    static const int md[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int d = md[std::clamp(month - 1, 0, 11)];
    if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))) d = 29;
    return d;
}

// Sakamoto's algorithm: returns 0 = Monday .. 6 = Sunday
int DayOfWeekMonStart(int y, int m, int d) {
    static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    if (m < 3) y -= 1;
    int sun0 = (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7;
    return (sun0 + 6) % 7;
}

void UpdateClockCalendarCard(HWND hwnd, int centerX, int anchorTop, const Telemetry& tel, float anim = 1.0f, int slideDir = 0) {
    if (!hwnd) return;
    anim = std::clamp(anim, 0.0f, 1.0f);
    const int w = 426;
    const int h = 262;
    const int slideX = static_cast<int>(slideDir * (1.0f - anim) * 28.0f);
    const int bw = DpiPx(w), bh = DpiPx(h);
    int x = centerX - bw / 2 + DpiPx(static_cast<float>(slideX));
    const int slideY = DpiPx((1.0f - anim) * 14.0f);
    const int y = anchorTop - bh - DpiPx(10) + slideY;
    const int scrW = GetSystemMetrics(SM_CXSCREEN);
    if (x + bw > scrW - DpiPx(10)) x = scrW - bw - DpiPx(10);
    if (x < DpiPx(10)) x = DpiPx(10);

    SYSTEMTIME st{};
    GetLocalTime(&st);
    int h12 = st.wHour % 12;
    if (h12 == 0) h12 = 12;
    const wchar_t* ampm = (st.wHour >= 12) ? L"PM" : L"AM";
    wchar_t timeBuf[16] = {}, yearBuf[8] = {};
    swprintf_s(timeBuf, L"%02d:%02d", h12, st.wMinute);

    // Apply scroll month offset cleanly (supports wrapping across years)
    int dispTotal = static_cast<int>(st.wYear) * 12 + (static_cast<int>(st.wMonth) - 1) + g_calMonthOffset;
    if (dispTotal < 12) dispTotal = 12;
    const int dispYear = dispTotal / 12;
    const int dispMonth = (dispTotal % 12) + 1;
    const bool isCurrentMonth = (dispYear == st.wYear && dispMonth == st.wMonth);
    swprintf_s(yearBuf, L"%04d", dispYear);

    static const wchar_t* kMonthsUpper[] = {
        L"JANUARY", L"FEBRUARY", L"MARCH", L"APRIL", L"MAY", L"JUNE",
        L"JULY", L"AUGUST", L"SEPTEMBER", L"OCTOBER", L"NOVEMBER", L"DECEMBER"
    };
    static const wchar_t* kMonthsFull[] = {
        L"January", L"February", L"March", L"April", L"May", L"June",
        L"July", L"August", L"September", L"October", L"November", L"December"
    };
    static const wchar_t* kDaysUpper[] = {
        L"SUNDAY", L"MONDAY", L"TUESDAY", L"WEDNESDAY", L"THURSDAY", L"FRIDAY", L"SATURDAY"
    };
    wchar_t subLine[32] = {}, dateLine[32] = {};
    swprintf_s(subLine, L"%s  \x00B7  %s", ampm, kDaysUpper[st.wDayOfWeek % 7]);
    swprintf_s(dateLine, L"%d %s", st.wDay, kMonthsFull[(st.wMonth - 1) % 12]);

    HDC screenDC = GetDC(nullptr);
    HDC memDC = CreateCompatibleDC(screenDC);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = bw;
    bi.bmiHeader.biHeight = -bh;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screenDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ oldBmp = SelectObject(memDC, bmp);

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));
        g.ScaleTransform(g_dpiScale, g_dpiScale);

        // Style 4: Full-Card Teal-Slate to Plum-Violet Frosted Gradient (Suite Harmony with Network Card!)
        Gdiplus::GraphicsPath card;
        AddRoundRect(card, 1.5f, 1.5f, static_cast<float>(w - 3), static_cast<float>(h - 3), 28.0f);
        g.SetClip(&card);

        Gdiplus::LinearGradientBrush diagBg(
            Gdiplus::PointF(0.0f, 0.0f), Gdiplus::PointF(static_cast<float>(w), static_cast<float>(h)),
            Gdiplus::Color(242, 30, 64, 82), Gdiplus::Color(246, 50, 36, 72));
        Gdiplus::Color cols[3] = {
            Gdiplus::Color(242, 30, 64, 82),
            Gdiplus::Color(244, 24, 29, 42),
            Gdiplus::Color(246, 50, 36, 72)
        };
        Gdiplus::REAL pos[3] = {0.0f, 0.50f, 1.0f};
        diagBg.SetInterpolationColors(cols, pos, 3);
        g.FillRectangle(&diagBg, 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h));

        Gdiplus::LinearGradientBrush crossBg(
            Gdiplus::PointF(static_cast<float>(w), 0.0f), Gdiplus::PointF(0.0f, static_cast<float>(h)),
            Gdiplus::Color(65, 24, 28, 40), Gdiplus::Color(70, 20, 24, 36));
        g.FillRectangle(&crossBg, 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h));

        Gdiplus::LinearGradientBrush topSheen(
            Gdiplus::PointF(0.0f, 0.0f), Gdiplus::PointF(0.0f, static_cast<float>(h) * 0.35f),
            Gdiplus::Color(22, 255, 255, 255), Gdiplus::Color(0, 255, 255, 255));
        g.FillRectangle(&topSheen, 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h) * 0.35f);
        g.ResetClip();

        DrawGlassyRim(g, card, static_cast<float>(h));

        // Subtle vertical glass divider between Left Clock and Right Calendar
        Gdiplus::Pen div(Gdiplus::Color(36, 255, 255, 255), 1.0f);
        g.DrawLine(&div, 180.0f, 26.0f, 180.0f, static_cast<float>(h - 26));

        // Left: Horizontal Bold Time + PM Â· SUNDAY + Full Date
        Gdiplus::Font bigClock(L"Segoe UI", PtToPxBase(33.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font subFont(L"Segoe UI", PtToPxBase(9.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font dateFont(L"Segoe UI", PtToPxBase(11.4f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::SolidBrush mintCyan(Gdiplus::Color(255, 31, 224, 200));
        Gdiplus::SolidBrush tealFill(Gdiplus::Color(255, 20, 184, 166));
        Gdiplus::SolidBrush mintGlow(Gdiplus::Color(58, 31, 224, 200));
        Gdiplus::SolidBrush white(Gdiplus::Color(255, 246, 248, 252));
        Gdiplus::SolidBrush softMuted(Gdiplus::Color(205, 164, 174, 192));
        Gdiplus::StringFormat cfmt;
        cfmt.SetAlignment(Gdiplus::StringAlignmentCenter);
        cfmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        cfmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

        g.DrawString(timeBuf, -1, &bigClock, Gdiplus::RectF(8.0f, 64.0f, 168.0f, 62.0f), &cfmt, &white);
        g.DrawString(subLine, -1, &subFont, Gdiplus::RectF(8.0f, 132.0f, 168.0f, 24.0f), &cfmt, &mintCyan);
        g.DrawString(dateLine, -1, &dateFont, Gdiplus::RectF(8.0f, 160.0f, 168.0f, 28.0f), &cfmt, &white);

        // Right: Monthly Calendar (Mint-Cyan Accent + Ice-Cyan Fri/Sat Weekend)
        Gdiplus::SolidBrush weekendTxt(Gdiplus::Color(235, 165, 243, 252));
        Gdiplus::SolidBrush weekendTint(Gdiplus::Color(16, 56, 189, 248));
        Gdiplus::Font monthFont(L"Segoe UI", PtToPxBase(12.6f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font yearFont(L"Segoe UI", PtToPxBase(10.2f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font calHeadFont(L"Segoe UI", PtToPxBase(9.2f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font calDayFont(L"Segoe UI", PtToPxBase(9.6f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);

        const float calX = 192.0f;
        const float cellW = 29.8f;
        const float cellH = 30.0f;

        g.DrawString(kMonthsUpper[(dispMonth - 1) % 12], -1, &monthFont, Gdiplus::PointF(calX + 4.0f, 26.0f), &mintCyan);
        Gdiplus::StringFormat rfmt;
        rfmt.SetAlignment(Gdiplus::StringAlignmentFar);
        g.DrawString(yearBuf, -1, &yearFont, Gdiplus::RectF(calX, 29.0f, cellW * 7.0f - 4.0f, 22.0f), &rfmt, &softMuted);

        // Soft vertical tint strip behind Friday (col 4) & Saturday (col 5) â€” Fri/Sat weekend highlight
        const int totalDays = DaysInMonth(dispYear, dispMonth);
        const int firstCol = DayOfWeekMonStart(dispYear, dispMonth, 1);
        const int totalRows = (firstCol + totalDays + 6) / 7;
        Gdiplus::GraphicsPath wkndBg;
        AddRoundRect(wkndBg, calX + 4.0f * cellW + 1.0f, 58.0f, cellW * 2.0f - 2.0f, 28.0f + totalRows * cellH + 4.0f, 10.0f);
        g.FillPath(&weekendTint, &wkndBg);

        static const wchar_t* kWeekCols[] = {L"M", L"T", L"W", L"T", L"F", L"S", L"S"};
        for (int c = 0; c < 7; ++c) {
            const bool isWeekend = (c == 4 || c == 5);  // Fri & Sat
            Gdiplus::RectF hr(calX + c * cellW, 60.0f, cellW, 20.0f);
            g.DrawString(kWeekCols[c], -1, &calHeadFont, hr, &cfmt, isWeekend ? &weekendTxt : &white);
        }

        int row = 0, col = firstCol;
        for (int d = 1; d <= totalDays; ++d) {
            const float dx = calX + col * cellW;
            const float dy = 86.0f + row * cellH;
            const bool isToday = (isCurrentMonth && d == st.wDay);
            const bool isWeekend = (col == 4 || col == 5);  // Fri & Sat
            if (isToday) {
                Gdiplus::GraphicsPath tg, tb;
                AddRoundRect(tg, dx + 0.5f, dy + 0.5f, cellW - 1.0f, cellH - 1.0f, 8.0f);
                AddRoundRect(tb, dx + 2.5f, dy + 2.5f, cellW - 5.0f, cellH - 5.0f, 7.0f);
                g.FillPath(&mintGlow, &tg);
                g.FillPath(&tealFill, &tb);
            }
            wchar_t dbuf[8] = {};
            swprintf_s(dbuf, L"%d", d);
            Gdiplus::SolidBrush* dayCol = isToday ? &white : (isWeekend ? &weekendTxt : &white);
            g.DrawString(dbuf, -1, &calDayFont, Gdiplus::RectF(dx, dy, cellW, cellH), &cfmt, dayCol);
            col++;
            if (col >= 7) { col = 0; row++; }
        }

        // Subtle 3 vertical scroll indicator dots on the far right of the calendar
        const int activeDot = (g_calMonthOffset < 0) ? 0 : ((g_calMonthOffset > 0) ? 2 : 1);
        const float dotX = static_cast<float>(w) - 14.5f;
        const float dotMidY = 148.0f;
        Gdiplus::SolidBrush dotDim(Gdiplus::Color(92, 255, 255, 255));
        for (int i = 0; i < 3; ++i) {
            const float cy = dotMidY + (i - 1) * 13.0f;
            if (i == activeDot) {
                g.FillEllipse(&mintCyan, dotX - 3.0f, cy - 3.0f, 6.0f, 6.0f);
            } else {
                g.FillEllipse(&dotDim, dotX - 2.0f, cy - 2.0f, 4.0f, 4.0f);
            }
        }
    }

    POINT ptSrc{0, 0};
    POINT ptDst{x, y};
    SIZE sz{bw, bh};
    const BYTE cardAlpha = static_cast<BYTE>(std::clamp(anim * 255.0f, 0.0f, 255.0f));
    BLENDFUNCTION bf{AC_SRC_OVER, 0, cardAlpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(hwnd, screenDC, &ptDst, &sz, memDC, &ptSrc, 0, &bf, ULW_ALPHA);
    if (!IsWindowVisible(hwnd)) ShowWindow(hwnd, SW_SHOWNOACTIVATE);

    SelectObject(memDC, oldBmp);
    DeleteObject(bmp);
    DeleteDC(memDC);
    ReleaseDC(nullptr, screenDC);
}

// Minimal Modern Network Hover Card (live graph + active connected apps)
void UpdateNetworkCard(HWND hwnd, int centerX, int anchorTop, const Telemetry& tel, float anim = 1.0f, int slideDir = 0) {
    if (!hwnd) return;
    anim = std::clamp(anim, 0.0f, 1.0f);
    const int w = 408;
    const int appRows = static_cast<int>(tel.netApps.size());
    const int h = 266 + (appRows > 0 ? appRows * 32 + 12 : 30);
    const int slideX = static_cast<int>(slideDir * (1.0f - anim) * 28.0f);
    const int bw = DpiPx(w), bh = DpiPx(h);
    int x = centerX - bw / 2 + DpiPx(static_cast<float>(slideX));
    const int slideY = DpiPx((1.0f - anim) * 14.0f);
    const int y = anchorTop - bh - DpiPx(10) + slideY;
    const int scrW = GetSystemMetrics(SM_CXSCREEN);
    if (x + bw > scrW - DpiPx(10)) x = scrW - bw - DpiPx(10);
    if (x < DpiPx(10)) x = DpiPx(10);

    HDC screenDC = GetDC(nullptr);
    HDC memDC = CreateCompatibleDC(screenDC);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = bw;
    bi.bmiHeader.biHeight = -bh;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screenDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ oldBmp = SelectObject(memDC, bmp);

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));
        g.ScaleTransform(g_dpiScale, g_dpiScale);

        // Style 5 Exact Match: Full-Card Continuous Teal-Slate to Plum-Violet Frosted Gradient (no hard circles!)
        Gdiplus::GraphicsPath card;
        AddRoundRect(card, 1.5f, 1.5f, static_cast<float>(w - 3), static_cast<float>(h - 3), 28.0f);
        g.SetClip(&card);

        // Primary diagonal mesh gradient across the entire card (Top-Left Teal -> Center Slate -> Bottom-Right Plum-Violet)
        Gdiplus::LinearGradientBrush diagBg(
            Gdiplus::PointF(0.0f, 0.0f), Gdiplus::PointF(static_cast<float>(w), static_cast<float>(h)),
            Gdiplus::Color(242, 34, 70, 90), Gdiplus::Color(246, 56, 40, 76));
        Gdiplus::Color cols[3] = {
            Gdiplus::Color(242, 34, 72, 92),
            Gdiplus::Color(244, 28, 33, 46),
            Gdiplus::Color(246, 58, 42, 78)
        };
        Gdiplus::REAL pos[3] = {0.0f, 0.50f, 1.0f};
        diagBg.SetInterpolationColors(cols, pos, 3);
        g.FillRectangle(&diagBg, 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h));

        // Cross-diagonal subtle balance (Top-Right dark slate -> Bottom-Left deep charcoal)
        Gdiplus::LinearGradientBrush crossBg(
            Gdiplus::PointF(static_cast<float>(w), 0.0f), Gdiplus::PointF(0.0f, static_cast<float>(h)),
            Gdiplus::Color(70, 26, 30, 42), Gdiplus::Color(75, 22, 26, 38));
        g.FillRectangle(&crossBg, 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h));

        // Subtle top glass sheen
        Gdiplus::LinearGradientBrush topSheen(
            Gdiplus::PointF(0.0f, 0.0f), Gdiplus::PointF(0.0f, static_cast<float>(h) * 0.35f),
            Gdiplus::Color(22, 255, 255, 255), Gdiplus::Color(0, 255, 255, 255));
        g.FillRectangle(&topSheen, 0.0f, 0.0f, static_cast<float>(w), static_cast<float>(h) * 0.35f);
        g.ResetClip();

        DrawGlassyRim(g, card, static_cast<float>(h));

        Gdiplus::Font lblFont(L"Segoe UI", PtToPxBase(9.4f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font valFont(L"Segoe UI", PtToPxBase(16.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font rowFont(L"Segoe UI", PtToPxBase(9.8f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font spdFont(L"Segoe UI", PtToPxBase(9.2f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font badgeFont(L"Segoe UI", PtToPxBase(8.2f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);

        Gdiplus::SolidBrush downGold(Gdiplus::Color(255, 250, 204, 21));  // Same yellow as Weather card!
        Gdiplus::SolidBrush cyan(Gdiplus::Color(255, 92, 216, 255));       // Upload in crisp Cyan
        Gdiplus::SolidBrush white(Gdiplus::Color(255, 246, 248, 252));
        Gdiplus::SolidBrush softTxt(Gdiplus::Color(235, 206, 214, 228));
        Gdiplus::SolidBrush muted(Gdiplus::Color(215, 164, 174, 192));

        const float padX = 30.0f;

        // Roomy Download (Yellow) & Upload (Cyan) headers matching arrow & graph colors
        g.DrawString(L"Download", -1, &lblFont, Gdiplus::PointF(padX, 26.0f), &muted);
        g.DrawString(L"\x2193", -1, &valFont, Gdiplus::PointF(padX, 47.0f), &downGold);
        g.DrawString(FormatRate(tel.downBps).c_str(), -1, &valFont, Gdiplus::PointF(padX + 21.0f, 47.0f), &white);

        const float upX = 204.0f;
        g.DrawString(L"Upload", -1, &lblFont, Gdiplus::PointF(upX, 26.0f), &muted);
        g.DrawString(L"\x2191", -1, &valFont, Gdiplus::PointF(upX, 47.0f), &cyan);
        g.DrawString(FormatRate(tel.upBps).c_str(), -1, &valFont, Gdiplus::PointF(upX + 21.0f, 47.0f), &white);

        // Smooth, responsive floating Bezier waves (perceptual scaling so low KB/s traffic stays lively!)
        const float gx = padX, gy = 102.0f, gw = static_cast<float>(w) - padX * 2.0f, gh = 86.0f;
        double maxRate = 2048.0;  // 2 KB/s minimum scale
        for (int i = 0; i < 40; ++i) {
            if (tel.downHist[i] > maxRate) maxRate = tel.downHist[i];
            if (tel.upHist[i] > maxRate) maxRate = tel.upHist[i];
        }

        constexpr int kWavePts = 16;
        std::vector<Gdiplus::PointF> dPts, uPts;
        for (int p = 0; p < kWavePts; ++p) {
            const int startI = (p * 40) / kWavePts;
            const int endI = (std::max)(startI + 1, ((p + 1) * 40) / kWavePts);
            double dSum = 0.0, uSum = 0.0, dMax = 0.0, uMax = 0.0;
            int cnt = 0;
            for (int j = startI; j < endI; ++j) {
                const int idx = (tel.histIdx + j) % 40;
                const double dv = tel.downHist[idx];
                const double uv = tel.upHist[idx];
                dSum += dv; uSum += uv;
                if (dv > dMax) dMax = dv;
                if (uv > uMax) uMax = uv;
                cnt++;
            }
            const double dVal = (cnt > 0) ? (0.45 * (dSum / cnt) + 0.55 * dMax) : 0.0;
            const double uVal = (cnt > 0) ? (0.45 * (uSum / cnt) + 0.55 * uMax) : 0.0;
            const double dNorm = std::pow(std::clamp(dVal / maxRate, 0.0, 1.0), 0.45);
            const double uNorm = std::pow(std::clamp(uVal / maxRate, 0.0, 1.0), 0.45);
            const float px = gx + gw * (static_cast<float>(p) / static_cast<float>(kWavePts - 1));
            const float dy = gy + gh - 6.0f - static_cast<float>(dNorm * (gh - 14.0f));
            const float uy = gy + gh - 6.0f - static_cast<float>(uNorm * (gh - 14.0f));
            dPts.emplace_back(px, dy);
            uPts.emplace_back(px, uy);
        }

        if (dPts.size() >= 2) {
            Gdiplus::GraphicsPath dArea;
            dArea.AddCurve(dPts.data(), static_cast<INT>(dPts.size()), 0.5f);
            dArea.AddLine(dPts.back().X, gy + gh, dPts.front().X, gy + gh);
            dArea.CloseFigure();
            Gdiplus::LinearGradientBrush dFill(
                Gdiplus::PointF(0.0f, gy), Gdiplus::PointF(0.0f, gy + gh),
                Gdiplus::Color(84, 250, 204, 21), Gdiplus::Color(0, 250, 204, 21));
            g.FillPath(&dFill, &dArea);

            Gdiplus::GraphicsPath uArea;
            uArea.AddCurve(uPts.data(), static_cast<INT>(uPts.size()), 0.5f);
            uArea.AddLine(uPts.back().X, gy + gh, uPts.front().X, gy + gh);
            uArea.CloseFigure();
            Gdiplus::LinearGradientBrush uFill(
                Gdiplus::PointF(0.0f, gy), Gdiplus::PointF(0.0f, gy + gh),
                Gdiplus::Color(58, 92, 216, 255), Gdiplus::Color(0, 92, 216, 255));
            g.FillPath(&uFill, &uArea);

            Gdiplus::Pen upPen(Gdiplus::Color(235, 92, 216, 255), 2.1f);
            upPen.SetStartCap(Gdiplus::LineCapRound);
            upPen.SetEndCap(Gdiplus::LineCapRound);
            g.DrawCurve(&upPen, uPts.data(), static_cast<INT>(uPts.size()), 0.5f);

            Gdiplus::Pen downPen(Gdiplus::Color(255, 250, 204, 21), 2.6f);
            downPen.SetStartCap(Gdiplus::LineCapRound);
            downPen.SetEndCap(Gdiplus::LineCapRound);
            g.DrawCurve(&downPen, dPts.data(), static_cast<INT>(dPts.size()), 0.5f);
        }

        // Spacious, clean app list with 32px row spacing
        Gdiplus::StringFormat rfmt, cfmt;
        rfmt.SetAlignment(Gdiplus::StringAlignmentFar);
        cfmt.SetAlignment(Gdiplus::StringAlignmentCenter);
        cfmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);

        if (tel.netApps.empty()) {
            g.DrawString(L"No active traffic", -1, &spdFont, Gdiplus::PointF(padX, 214.0f), &muted);
        } else {
            float ry = 214.0f;
            for (const auto& app : tel.netApps) {
                // Draw clean fallback letter badge when an .exe has no embedded icon (e.g. CLI tools)
                if (!GetCachedAppIcon(app.exePath)) {
                    Gdiplus::GraphicsPath fb;
                    AddRoundRect(fb, padX, ry + 2.0f, 18.0f, 18.0f, 5.0f);
                    Gdiplus::SolidBrush fbBg(Gdiplus::Color(68, 120, 148, 190));
                    g.FillPath(&fbBg, &fb);
                    wchar_t ch[2] = { static_cast<wchar_t>(towupper(app.name[0])), 0 };
                    g.DrawString(ch, -1, &badgeFont, Gdiplus::RectF(padX, ry + 2.0f, 18.0f, 18.0f), &cfmt, &white);
                }

                g.DrawString(app.name.c_str(), -1, &rowFont, Gdiplus::PointF(padX + 28.0f, ry + 1.0f), &white);
                if (app.hasRate) {
                    std::wstring rateStr = L"\x2193 " + FormatRate(app.downBps) + L"   \x2191 " + FormatRate(app.upBps);
                    Gdiplus::SolidBrush* col = (app.downBps + app.upBps >= 1024.0) ? &softTxt : &muted;
                    g.DrawString(rateStr.c_str(), -1, &spdFont, Gdiplus::RectF(186.0f, ry + 2.0f, static_cast<float>(w) - padX - 186.0f, 22.0f), &rfmt, col);
                } else {
                    std::wstring conn = std::to_wstring(app.connections) + (app.connections == 1 ? L" conn" : L" conns");
                    g.DrawString(conn.c_str(), -1, &spdFont, Gdiplus::RectF(210.0f, ry + 2.0f, static_cast<float>(w) - padX - 210.0f, 22.0f), &rfmt, &muted);
                }
                ry += 32.0f;
            }
        }

        // Sleek single-line Today + Last 30 Days total footer (Option 2)
        const float footLineY = static_cast<float>(h) - 42.0f;
        Gdiplus::Pen footDiv(Gdiplus::Color(34, 255, 255, 255), 1.0f);
        g.DrawLine(&footDiv, padX, footLineY, static_cast<float>(w) - padX, footLineY);

        const float footY = static_cast<float>(h) - 31.0f;
        std::wstring todayStr = L"Today  " + FormatBytesTotal(tel.todayBytes);
        std::wstring m30Str = L"30d  " + FormatBytesTotal(tel.month30Bytes);
        g.DrawString(todayStr.c_str(), -1, &spdFont, Gdiplus::PointF(padX, footY), &softTxt);
        g.DrawString(m30Str.c_str(), -1, &spdFont, Gdiplus::RectF(190.0f, footY, static_cast<float>(w) - padX - 190.0f, 22.0f), &rfmt, &cyan);
    }

    // Draw crisp 18Ã-18 native app icons aligned with each 32px row
    if (!tel.netApps.empty()) {
        GdiFlush();
        int iy = 216;
        for (const auto& app : tel.netApps) {
            if (HICON hIcon = GetCachedAppIcon(app.exePath)) {
                DrawIconEx(memDC, 30, iy, hIcon, 18, 18, 0, nullptr, DI_NORMAL);
            }
            iy += 32;
        }
    }

    POINT ptSrc{0, 0};
    POINT ptDst{x, y};
    SIZE sz{bw, bh};
    const BYTE cardAlpha = static_cast<BYTE>(std::clamp(anim * 255.0f, 0.0f, 255.0f));
    BLENDFUNCTION bf{AC_SRC_OVER, 0, cardAlpha, AC_SRC_ALPHA};
    UpdateLayeredWindow(hwnd, screenDC, &ptDst, &sz, memDC, &ptSrc, 0, &bf, ULW_ALPHA);
    if (!IsWindowVisible(hwnd)) ShowWindow(hwnd, SW_SHOWNOACTIVATE);

    SelectObject(memDC, oldBmp);
    DeleteObject(bmp);
    DeleteDC(memDC);
    ReleaseDC(nullptr, screenDC);
}

// Modern Frosted Glass Media Card with Full-Bleed Thumbnail & App Volume
BOOL CALLBACK FindMediaWindowProc(HWND hw, LPARAM lp) {
    if (!IsWindowVisible(hw)) return TRUE;
    wchar_t t[256] = {};
    if (GetWindowTextW(hw, t, ARRAYSIZE(t)) <= 0) return TRUE;
    std::wstring s = t;
    std::wstring low = s;
    std::transform(low.begin(), low.end(), low.begin(), ::towlower);
    if (low.find(L"youtube") != std::wstring::npos ||
        low.find(L"spotify") != std::wstring::npos ||
        low.find(L"soundcloud") != std::wstring::npos ||
        low.find(L"vlc") != std::wstring::npos ||
        low.find(L"music") != std::wstring::npos) {
        auto* out = reinterpret_cast<MediaInfo*>(lp);
        out->hwnd = hw;
        out->title = s;
        GetWindowThreadProcessId(hw, &out->pid);
        return FALSE;
    }
    return TRUE;
}

MediaInfo FindActiveMediaInfo() {
    MediaInfo info;
    EnumWindows(FindMediaWindowProc, reinterpret_cast<LPARAM>(&info));
    if (info.title.size() > 26) info.title = info.title.substr(0, 25) + L"\x2026";
    return info;
}

void UpdateLeftControlCard(HWND hwnd, int centerX, int anchorTop, const Telemetry& tel, int phase) {
    if (!hwnd) return;
    const int w = 348;
    const int h = 248;
    const int bw = DpiPx(w), bh = DpiPx(h);
    int x = centerX - bw / 2;
    const int y = anchorTop - bh - DpiPx(8);
    const int scrW = GetSystemMetrics(SM_CXSCREEN);
    if (x + bw > scrW - DpiPx(10)) x = scrW - bw - DpiPx(10);
    if (x < DpiPx(10)) x = DpiPx(10);

    MediaInfo mi = FindActiveMediaInfo();
    {
        std::lock_guard<std::mutex> lock(g_mediaMtx);
        g_mediaInfo = mi;
    }
    std::wstring lowTitle = mi.title;
    std::transform(lowTitle.begin(), lowTitle.end(), lowTitle.begin(), ::towlower);
    const bool isYT = (lowTitle.find(L"youtube") != std::wstring::npos);

    const DWORD nowMs = GetTickCount();
    bool hasThumb = false;
    {
        std::lock_guard<std::mutex> lock(g_thumbMtx);
        hasThumb = (g_cachedThumb != nullptr);
    }
    if (mi.hwnd && (nowMs - g_lastThumbTick > 1400 || !hasThumb)) {
        g_lastThumbTick = nowMs;
        QueueMediaThumbCapture(mi.hwnd, isYT);
        if (!g_volDragging) RefreshPlayingAppVolume();
    }

    // Check if cursor is hovering the single Speaker button (or expanded slider pill)
    POINT cur{};
    GetCursorPos(&cur);
    const int lx = cur.x - x;
    const int ly = cur.y - y;
    const bool overVolTrigger = (ly >= 18 && ly <= 62 && lx >= 286 && lx <= 334);
    const bool overVolExpanded = g_volExpanded && (ly >= 18 && ly <= 62 && lx >= 174 && lx <= 334);
    if (g_volDragging || overVolTrigger || overVolExpanded) {
        g_volExpanded = true;
        g_volExpandGraceUntil = nowMs + 400;
    } else if (nowMs > g_volExpandGraceUntil) {
        g_volExpanded = false;
    }

    HDC screenDC = GetDC(nullptr);
    HDC memDC = CreateCompatibleDC(screenDC);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = bw;
    bi.bmiHeader.biHeight = -bh;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screenDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ oldBmp = SelectObject(memDC, bmp);

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));
        g.ScaleTransform(g_dpiScale, g_dpiScale);

        // Modern frosted dark glass outer shell
        Gdiplus::GraphicsPath outer;
        AddRoundRect(outer, 1.0f, 1.0f, static_cast<float>(w - 2), static_cast<float>(h - 2), 30.0f);
        Gdiplus::SolidBrush outerBg(Gdiplus::Color(228, 20, 20, 26));
        g.FillPath(&outerBg, &outer);

        // Inner full-bleed rounded thumbnail frame
        Gdiplus::GraphicsPath inner;
        AddRoundRect(inner, 10.0f, 10.0f, static_cast<float>(w - 20), static_cast<float>(h - 20), 23.0f);
        g.SetClip(&inner);

        bool drewThumb = false;
        {
            std::lock_guard<std::mutex> lock(g_thumbMtx);
            if (g_cachedThumb) {
                const float iw = static_cast<float>(g_cachedThumb->GetWidth());
                const float ih = static_cast<float>(g_cachedThumb->GetHeight());
                const float cw = static_cast<float>(w - 20);
                const float ch = static_cast<float>(h - 20);
                const float scale = (std::max)(cw / iw, ch / ih);
                const float dw = iw * scale;
                const float dh = ih * scale;
                const float dx = 10.0f + (cw - dw) * 0.5f;
                const float dy = 10.0f + (ch - dh) * 0.5f;
                g.DrawImage(g_cachedThumb, Gdiplus::RectF(dx, dy, dw, dh));
                drewThumb = true;
            }
        }
        if (drewThumb) {
            const float cw = static_cast<float>(w - 20);
            const float ch = static_cast<float>(h - 20);

            // Soft glass vignette top & bottom so controls read cleanly
            Gdiplus::LinearGradientBrush botScrim(
                Gdiplus::PointF(0.0f, 132.0f), Gdiplus::PointF(0.0f, static_cast<float>(h)),
                Gdiplus::Color(0, 0, 0, 0), Gdiplus::Color(205, 10, 10, 15));
            g.FillRectangle(&botScrim, 10.0f, 132.0f, cw, ch - 122.0f);
            Gdiplus::LinearGradientBrush topScrim(
                Gdiplus::PointF(0.0f, 10.0f), Gdiplus::PointF(0.0f, 82.0f),
                Gdiplus::Color(150, 10, 10, 15), Gdiplus::Color(0, 0, 0, 0));
            g.FillRectangle(&topScrim, 10.0f, 10.0f, cw, 72.0f);
        } else {
            Gdiplus::LinearGradientBrush grad(
                Gdiplus::PointF(10.0f, 10.0f),
                Gdiplus::PointF(static_cast<float>(w - 10), static_cast<float>(h - 10)),
                Gdiplus::Color(255, 48, 44, 56), Gdiplus::Color(255, 18, 17, 22));
            g.FillPath(&grad, &inner);
        }
        g.ResetClip();

        Gdiplus::SolidBrush white(Gdiplus::Color(255, 255, 255, 255));
        Gdiplus::SolidBrush subWhite(Gdiplus::Color(225, 232, 234, 240));
        Gdiplus::SolidBrush glassPillBg(Gdiplus::Color(145, 20, 22, 28));
        Gdiplus::Pen glassRim(Gdiplus::Color(85, 255, 255, 255), 1.0f);

        // Top-left glass info pill (shrinks gently when volume slider expands)
        const float infoW = g_volExpanded ? 148.0f : 262.0f;
        Gdiplus::GraphicsPath topPill;
        AddRoundRect(topPill, 20.0f, 20.0f, infoW, 40.0f, 20.0f);
        g.FillPath(&glassPillBg, &topPill);
        g.DrawPath(&glassRim, &topPill);

        Gdiplus::SolidBrush disc(Gdiplus::Color(255, 16, 16, 20));
        g.FillEllipse(&disc, 25.0f, 25.0f, 30.0f, 30.0f);
        Gdiplus::SolidBrush discDot(Gdiplus::Color(255, 251, 146, 60));
        g.FillEllipse(&discDot, 36.0f, 36.0f, 8.0f, 8.0f);

        Gdiplus::Font titleFont(L"Segoe UI", PtToPxBase(9.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font subFont(L"Segoe UI", PtToPxBase(7.6f), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::StringFormat ell;
        ell.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        ell.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
        g.DrawString(mi.title.c_str(), -1, &titleFont, Gdiplus::RectF(61.0f, 24.0f, infoW - 50.0f, 16.0f), &ell, &white);

        wchar_t volBuf[24] = {};
        if (g_appMuted) swprintf_s(volBuf, L"Muted");
        else swprintf_s(volBuf, L"%d%%", static_cast<int>(std::round(g_appVolume * 100.0f)));
        std::wstring status = (tel.micActive ? L"Mic On \x00B7 " : (tel.camActive ? L"Cam On \x00B7 " : (tel.audioPeak > 0.015f ? L"Vol " : L"Paused \x00B7 "))) + std::wstring(volBuf);
        g.DrawString(status.c_str(), -1, &subFont, Gdiplus::PointF(61.0f, 40.0f), &subWhite);

        // Top-right: SINGLE Speaker button that smoothly expands into a draggable volume slider pill!
        Gdiplus::StringFormat cfmt;
        cfmt.SetAlignment(Gdiplus::StringAlignmentCenter);
        cfmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        Gdiplus::Font spkFont(L"Segoe UI Symbol", PtToPxBase(11.5f), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);

        if (g_volExpanded) {
            // Expanded pill containing draggable slider line (x=186..288) + speaker icon (right)
            Gdiplus::GraphicsPath vp;
            AddRoundRect(vp, 174.0f, 20.0f, 154.0f, 40.0f, 20.0f);
            g.FillPath(&glassPillBg, &vp);
            g.DrawPath(&glassRim, &vp);

            // Track
            Gdiplus::GraphicsPath vt;
            AddRoundRect(vt, 186.0f, 37.5f, 102.0f, 5.0f, 2.5f);
            Gdiplus::SolidBrush vtBg(Gdiplus::Color(95, 255, 255, 255));
            g.FillPath(&vtBg, &vt);

            // Active fill + thumb knob
            const float fw = (std::max)(5.0f, 102.0f * (g_appMuted ? 0.0f : g_appVolume));
            Gdiplus::GraphicsPath vf;
            AddRoundRect(vf, 186.0f, 37.5f, fw, 5.0f, 2.5f);
            g.FillPath(&white, &vf);

            const float knobX = 186.0f + 102.0f * (g_appMuted ? 0.0f : g_appVolume);
            g.FillEllipse(&white, knobX - 6.5f, 33.5f, 13.0f, 13.0f);

            g.DrawString(g_appMuted ? L"\xD83D\xDD07" : L"\xD83D\xDD0A", -1, &spkFont, Gdiplus::RectF(292.0f, 20.0f, 34.0f, 40.0f), &cfmt, &white);
        } else {
            // Single sleek circular glass Speaker button
            Gdiplus::GraphicsPath sp;
            AddRoundRect(sp, 290.0f, 20.0f, 40.0f, 40.0f, 20.0f);
            g.FillPath(&glassPillBg, &sp);
            g.DrawPath(&glassRim, &sp);
            g.DrawString(g_appMuted ? L"\xD83D\xDD07" : L"\xD83D\xDD0A", -1, &spkFont, Gdiplus::RectF(290.0f, 20.0f, 40.0f, 40.0f), &cfmt, &white);
        }

        // Bottom sleek progress bar
        Gdiplus::GraphicsPath trk;
        AddRoundRect(trk, 28.0f, 162.0f, static_cast<float>(w - 56), 4.2f, 2.1f);
        Gdiplus::SolidBrush trkBg(Gdiplus::Color(115, 255, 255, 255));
        g.FillPath(&trkBg, &trk);
        const float prog = tel.audioPeak > 0.015f ? (0.28f + 0.42f * (0.5f + 0.5f * std::sin(phase * 0.02f))) : 0.35f;
        Gdiplus::GraphicsPath fill;
        AddRoundRect(fill, 28.0f, 162.0f, static_cast<float>(w - 56) * prog, 4.2f, 2.1f);
        g.FillPath(&white, &fill);

        // Bottom 3 centered frosted circular controls: Prev | Play/Pause | Next
        Gdiplus::Font btnFont(L"Segoe UI Symbol", PtToPxBase(14.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::SolidBrush ctrlBg(Gdiplus::Color(145, 20, 22, 28));
        Gdiplus::SolidBrush playBg(Gdiplus::Color(175, 28, 30, 38));

        g.FillEllipse(&ctrlBg, 100.0f, 182.0f, 44.0f, 44.0f);
        g.DrawEllipse(&glassRim, 100.0f, 182.0f, 44.0f, 44.0f);
        g.DrawString(L"\x23EE", -1, &btnFont, Gdiplus::RectF(100.0f, 182.0f, 44.0f, 44.0f), &cfmt, &white);

        g.FillEllipse(&playBg, 150.0f, 179.0f, 50.0f, 50.0f);
        g.DrawEllipse(&glassRim, 150.0f, 179.0f, 50.0f, 50.0f);
        g.DrawString(L"\x23EF", -1, &btnFont, Gdiplus::RectF(150.0f, 179.0f, 50.0f, 50.0f), &cfmt, &white);

        g.FillEllipse(&ctrlBg, 206.0f, 182.0f, 44.0f, 44.0f);
        g.DrawEllipse(&glassRim, 206.0f, 182.0f, 44.0f, 44.0f);
        g.DrawString(L"\x23ED", -1, &btnFont, Gdiplus::RectF(206.0f, 182.0f, 44.0f, 44.0f), &cfmt, &white);

        // Outer glass highlight border
        Gdiplus::Pen outerRim(Gdiplus::Color(110, 255, 255, 255), 1.15f);
        g.DrawPath(&outerRim, &outer);
    }

    POINT ptSrc{0, 0};
    POINT ptDst{x, y};
    SIZE sz{bw, bh};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(hwnd, screenDC, &ptDst, &sz, memDC, &ptSrc, 0, &bf, ULW_ALPHA);
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);

    SelectObject(memDC, oldBmp);
    DeleteObject(bmp);
    DeleteDC(memDC);
    ReleaseDC(nullptr, screenDC);
}

int MeasureEventPillWidth(const std::wstring& s) {
    HDC screenDC = GetDC(nullptr);
    Gdiplus::Graphics g(screenDC);
    Gdiplus::Font font(L"Segoe UI", PtToPx(9.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
    Gdiplus::StringFormat fmt;
    fmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
    Gdiplus::RectF bound;
    g.MeasureString(s.c_str(), static_cast<INT>(s.size()), &font, Gdiplus::PointF(0, 0), &fmt, &bound);
    ReleaseDC(nullptr, screenDC);
    return static_cast<int>(std::ceil(bound.Width)) + 36;  // dot + horizontal padding
}

void UpdateEventPill(HWND hwnd, int centerX, int y, int curW, int h, float alpha, const std::wstring& text, COLORREF dotColor, const ModSettings& s) {
    if (!hwnd || curW < 18 || alpha <= 0.02f) {
        if (hwnd) ShowWindow(hwnd, SW_HIDE);
        return;
    }
    const int x = centerX - curW / 2;
    HDC screenDC = GetDC(nullptr);
    HDC memDC = CreateCompatibleDC(screenDC);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = curW;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screenDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ oldBmp = SelectObject(memDC, bmp);

    {
        Gdiplus::Graphics g(memDC);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));

        const float r = (h - 2.0f) * 0.5f;
        Gdiplus::GraphicsPath path;
        AddRoundRect(path, 1.0f, 1.0f, static_cast<float>(curW - 2), static_cast<float>(h - 2), r);

        const BYTE bgA = static_cast<BYTE>(std::clamp(s.opacity * alpha, 0.0f, 255.0f));
        Gdiplus::SolidBrush bg(Gdiplus::Color(bgA, GetRValue(s.bgColor), GetGValue(s.bgColor), GetBValue(s.bgColor)));
        g.FillPath(&bg, &path);

        const BYTE bdA = static_cast<BYTE>(std::clamp(230.0f * alpha, 0.0f, 255.0f));
        Gdiplus::Pen border(Gdiplus::Color(bdA, GetRValue(s.borderColor), GetGValue(s.borderColor), GetBValue(s.borderColor)), 1.25f);
        g.DrawPath(&border, &path);

        if (curW >= 46) {
            g.SetClip(&path);
            const BYTE dA = static_cast<BYTE>(std::clamp(255.0f * alpha, 0.0f, 255.0f));
            const float cy = h * 0.5f;
            Gdiplus::SolidBrush dotGlow(Gdiplus::Color(static_cast<BYTE>(dA * 0.35f), GetRValue(dotColor), GetGValue(dotColor), GetBValue(dotColor)));
            g.FillEllipse(&dotGlow, 9.0f, cy - 6.0f, 12.0f, 12.0f);
            Gdiplus::SolidBrush dotB(Gdiplus::Color(dA, GetRValue(dotColor), GetGValue(dotColor), GetBValue(dotColor)));
            g.FillEllipse(&dotB, 11.2f, cy - 3.8f, 7.6f, 7.6f);

            const float textFade = std::clamp((curW - 46.0f) / 48.0f, 0.0f, 1.0f) * alpha;
            if (textFade > 0.04f) {
                Gdiplus::Font tf(L"Segoe UI", PtToPx(9.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
                Gdiplus::SolidBrush tw(Gdiplus::Color(static_cast<BYTE>(255.0f * textFade), 248, 250, 252));
                Gdiplus::StringFormat ell;
                ell.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                ell.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
                ell.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
                g.DrawString(text.c_str(), -1, &tf, Gdiplus::RectF(25.0f, 0.0f, static_cast<float>(curW - 36), static_cast<float>(h)), &ell, &tw);
            }
            g.ResetClip();
        }
    }

    POINT ptSrc{0, 0};
    POINT ptDst{x, y};
    SIZE sz{curW, h};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(hwnd, screenDC, &ptDst, &sz, memDC, &ptSrc, 0, &bf, ULW_ALPHA);
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);

    SelectObject(memDC, oldBmp);
    DeleteObject(bmp);
    DeleteDC(memDC);
    ReleaseDC(nullptr, screenDC);
}

void PumpMessagesFor(DWORD ms) {
    const DWORD end = GetTickCount() + ms;
    while (g_running.load()) {
        MSG msg{};
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        const DWORD now = GetTickCount();
        if (now >= end) break;
        const DWORD rem = end - now;
        MsgWaitForMultipleObjects(0, nullptr, FALSE, rem < 20 ? rem : 20, QS_ALLINPUT);
    }
}

void WorkerLoop() {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    Gdiplus::GdiplusStartupInput gi;
    Gdiplus::GdiplusStartup(&g_gdipToken, &gi, nullptr);

    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = PillWndProc;
    wc.hInstance = g_modInstance ? g_modInstance : GetModuleHandleW(nullptr);
    wc.lpszClassName = L"TaskbarSplitPillsWnd";
    wc.hCursor = LoadCursorW(nullptr, IDC_HAND);
    if (!RegisterClassExW(&wc)) {
        if (g_gdipToken) { Gdiplus::GdiplusShutdown(g_gdipToken); g_gdipToken = 0; }
        CoUninitialize();
        return;
    }

    const DWORD exStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED;
    g_rightHwnd = CreateWindowExW(exStyle, wc.lpszClassName, L"SplitPillRight", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr, wc.hInstance, nullptr);
    g_leftHwnd = CreateWindowExW(exStyle, wc.lpszClassName, L"SplitPillLeft", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr, wc.hInstance, nullptr);
    g_weatherHwnd = CreateWindowExW(exStyle, wc.lpszClassName, L"SplitPillWeather", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr, wc.hInstance, nullptr);
    g_clockHwnd = CreateWindowExW(exStyle, wc.lpszClassName, L"SplitPillClock", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr, wc.hInstance, nullptr);
    g_netHwnd = CreateWindowExW(exStyle, wc.lpszClassName, L"SplitPillNet", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr, wc.hInstance, nullptr);
    g_leftCardHwnd = CreateWindowExW(exStyle, wc.lpszClassName, L"SplitPillLeftCard", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr, wc.hInstance, nullptr);
    g_eventHwnd = CreateWindowExW(exStyle, wc.lpszClassName, L"SplitPillEvent", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr, wc.hInstance, nullptr);

    int tick = 0;
    DWORD lastWeather = 0;

    while (g_running.load()) {
        const ModSettings s = CopySettings();

        // Refresh weather every 10 minutes (or retry after 30s if not loaded yet!)
        const DWORD nowTick = GetTickCount();
        bool needWeather = false;
        {
            std::lock_guard<std::mutex> lock(g_telMtx);
            needWeather = !g_tel.hasTemp;
        }
        const DWORD interval = needWeather ? 30 * 1000 : 10 * 60 * 1000;
        if (s.showTemp && !g_weatherFetching.load() && (lastWeather == 0 || nowTick - lastWeather > interval)) {
            if (g_weatherThread && g_weatherThread->joinable()) {
                g_weatherThread->join();
                g_weatherThread.reset();
            }
            lastWeather = nowTick;
            g_weatherFetching.store(true);
            g_weatherThread.emplace(FetchWeatherThread, s.weatherCity, s.fahrenheit);
        }

        // Sample network + privacy every ~1s, clipboard & toast every tick (~160ms)
        if (tick % 6 == 0) {
            SampleNetwork();
            SamplePrivacy();
            SampleActiveNetApps();
        }
        SampleClipboard(s.clipboardEnabled);
        SampleToastNotification(s.notificationEnabled);
        SampleAudioPeak();

        RECT tbRc{};
        int trayLeft = 0, cLeft = 0, cRight = 0;
        bool leftAligned = false, widgetsEnabled = false;
        GetTaskbarZones(tbRc, trayLeft, cLeft, cRight, leftAligned, widgetsEnabled);

        const bool hide = IsRectEmpty(&tbRc) || (s.hideInFullscreen && IsFullscreenOnPrimary());
        if (hide) {
            ShowWindow(g_rightHwnd, SW_HIDE);
            ShowWindow(g_leftHwnd, SW_HIDE);
            g_netAnim.raw = 0.0f; g_netAnim.targetOpen = false;
            g_weatherAnim.raw = 0.0f; g_weatherAnim.targetOpen = false;
            g_clockAnim.raw = 0.0f; g_clockAnim.targetOpen = false;
            ShowWindow(g_weatherHwnd, SW_HIDE);
            ShowWindow(g_clockHwnd, SW_HIDE);
            ShowWindow(g_netHwnd, SW_HIDE);
            ShowWindow(g_leftCardHwnd, SW_HIDE);
            ShowWindow(g_eventHwnd, SW_HIDE);
            PumpMessagesFor(250);
            tick++;
            continue;
        }

        const int inset = DpiPx(static_cast<float>(s.verticalInset));
        const int pillH = std::max(DpiPx(24), static_cast<int>(tbRc.bottom - tbRc.top) - inset * 2);
        const int pillY = tbRc.top + inset;

        Telemetry tel;
        {
            std::lock_guard<std::mutex> lock(g_telMtx);
            tel = g_tel;
        }

        int rightPillLeft = trayLeft - DpiPx(static_cast<float>(s.trayGap));

        // Right Info Pill with Progressive Auto-Compact
        if (s.rightEnabled) {
            SYSTEMTIME st{};
            GetLocalTime(&st);
            wchar_t timeBuf[32] = {};
            GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, s.showSeconds ? 0 : TIME_NOSECONDS, &st, nullptr, timeBuf, ARRAYSIZE(timeBuf));
            wchar_t dateBuf[32] = {};
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"d MMM", dateBuf, ARRAYSIZE(dateBuf), nullptr);

            const std::wstring netFull = L"\x2193" + FormatRate(tel.downBps) + L"  \x2191" + FormatRate(tel.upBps);
            const std::wstring netMini = L"\x2193" + FormatRate(tel.downBps);

            const bool hasTempSeg = s.showTemp && tel.hasTemp;
            const std::wstring clockFull = s.showDate
                ? (std::wstring(timeBuf) + L" \x00B7 " + dateBuf)
                : std::wstring(timeBuf);

            // Priority order (highest -> lowest): Clock > Internet Speed > Date > Temperature
            std::vector<std::wstring> fullSegs{netFull};
            if (hasTempSeg) fullSegs.push_back(tel.tempText);
            fullSegs.push_back(clockFull);

            std::vector<std::wstring> noTempFullSegs{netFull, clockFull};
            std::vector<std::wstring> noTempMiniNetSegs{netMini, clockFull};
            std::vector<std::wstring> netClockOnlySegs{netMini, timeBuf};
            std::vector<std::wstring> clockOnlySegs{clockFull};

            const int availRight = (trayLeft - DpiPx(static_cast<float>(s.trayGap))) - (cRight + DpiPx(8));
            const int wFull = MeasureSegmentsPillWidth(fullSegs);
            const int wNoTempFull = MeasureSegmentsPillWidth(noTempFullSegs);
            const int wNoTempMini = MeasureSegmentsPillWidth(noTempMiniNetSegs);
            const int wNetClock = MeasureSegmentsPillWidth(netClockOnlySegs);
            const int wClockOnly = MeasureSegmentsPillWidth(clockOnlySegs);

            std::vector<std::wstring> chosen;
            int w = 0;
            int netIdx = 0;
            int tempIdx = -1;
            int clockIdx = -1;
            if (availRight >= wFull) {
                chosen = std::move(fullSegs);
                w = wFull;
                if (hasTempSeg) tempIdx = 1;
                clockIdx = static_cast<int>(chosen.size()) - 1;
            } else if (availRight >= wNoTempFull) {
                chosen = std::move(noTempFullSegs);
                w = wNoTempFull;
                clockIdx = 1;
            } else if (availRight >= wNoTempMini) {
                chosen = std::move(noTempMiniNetSegs);
                w = wNoTempMini;
                clockIdx = 1;
            } else if (availRight >= wNetClock) {
                chosen = std::move(netClockOnlySegs);
                w = wNetClock;
                clockIdx = 1;
            } else if (availRight >= wClockOnly) {
                chosen = std::move(clockOnlySegs);
                w = wClockOnly;
                netIdx = -1;
                clockIdx = 0;
            }

            if (!chosen.empty()) {
                const int px = trayLeft - DpiPx(static_cast<float>(s.trayGap)) - w;
                rightPillLeft = px;
                UpdatePillSurface(g_rightHwnd, px, pillY, w, pillH, chosen, netIdx, tempIdx, clockIdx, false, false, false, 0.0f, L"", false, tick, s);
            } else {
                g_netLeft.store(0);
                g_netRight.store(0);
                g_tempLeft.store(0);
                g_tempRight.store(0);
                g_clockLeft.store(0);
                g_clockRight.store(0);
                ShowWindow(g_rightHwnd, SW_HIDE);
            }
        } else {
            g_netLeft.store(0);
            g_netRight.store(0);
            g_tempLeft.store(0);
            g_tempRight.store(0);
            g_clockLeft.store(0);
            g_clockRight.store(0);
            ShowWindow(g_rightHwnd, SW_HIDE);
        }

        // Hover popup cards (Net, Weather, Clock+Calendar) with smooth open/close
        POINT cur{};
        GetCursorPos(&cur);
        const int pt = g_pillTop.load();
        const int pb = g_pillBottom.load();
        const ULONGLONG nowFrameMs = GetTickCount64();
        float dtMs = (g_lastCardFrameMs == 0) ? 16.0f : static_cast<float>(nowFrameMs - g_lastCardFrameMs);
        g_lastCardFrameMs = nowFrameMs;
        dtMs = std::clamp(dtMs, 4.0f, 64.0f);

        // Exact pill-segment hit-testing FIRST (prevents wide card rects from stealing neighbor hover!)
        const int nl = g_netLeft.load(), nr = g_netRight.load();
        const int tl = g_tempLeft.load(), tr = g_tempRight.load();
        const int cl = g_clockLeft.load(), cr = g_clockRight.load();
        const bool inPillBand = (cur.y >= pt - 6 && cur.y <= pb + 4);

        const bool overNetSeg = inPillBand && (nr > nl) && (cur.x >= nl && cur.x <= nr);
        const bool overTempSeg = inPillBand && s.showTemp && tel.hasTemp && (tr > tl) && (cur.x >= tl && cur.x <= tr);
        const bool overClockSeg = inPillBand && (cr > cl) && (cur.x >= cl && cur.x <= cr);

        int activeIdx = -1;
        if (overNetSeg) activeIdx = 0;
        else if (overTempSeg) activeIdx = 1;
        else if (overClockSeg) activeIdx = 2;

        // If cursor is ABOVE the taskbar inside an already-open card (or crossing its own narrow gap), keep it open
        if (activeIdx < 0) {
            auto isCursorInCardOrGap = [&](HWND hw, const CardAnimState& st, int segL, int segR) -> bool {
                if (st.raw <= 0.05f || !hw) return false;
                RECT rc{};
                if (!GetWindowRect(hw, &rc)) return false;
                const bool insideCard = (cur.x >= rc.left && cur.x <= rc.right && cur.y >= rc.top && cur.y <= rc.bottom + 4);
                const bool inOwnGap = (segR > segL) && (cur.x >= segL && cur.x <= segR && cur.y >= rc.bottom && cur.y <= pt);
                return insideCard || inOwnGap;
            };
            if (isCursorInCardOrGap(g_netHwnd, g_netAnim, nl, nr)) activeIdx = 0;
            else if (isCursorInCardOrGap(g_weatherHwnd, g_weatherAnim, tl, tr)) activeIdx = 1;
            else if (isCursorInCardOrGap(g_clockHwnd, g_clockAnim, cl, cr)) activeIdx = 2;
        }

        // Handle smooth directional transition when switching directly between Net â†” Weather â†” Clock
        if (activeIdx >= 0 && activeIdx != g_lastActiveCardIdx) {
            const int prevIdx = g_lastActiveCardIdx;
            if (prevIdx >= 0) {
                const int dir = (activeIdx > prevIdx) ? 1 : -1;
                if (prevIdx == 0) g_netAnim.slideDir = -dir;
                if (prevIdx == 1) g_weatherAnim.slideDir = -dir;
                if (prevIdx == 2) g_clockAnim.slideDir = -dir;
                if (activeIdx == 0) g_netAnim.slideDir = dir;
                if (activeIdx == 1) g_weatherAnim.slideDir = dir;
                if (activeIdx == 2) g_clockAnim.slideDir = dir;
            } else {
                if (activeIdx == 0) g_netAnim.slideDir = 0;
                if (activeIdx == 1) g_weatherAnim.slideDir = 0;
                if (activeIdx == 2) g_clockAnim.slideDir = 0;
            }
            g_lastActiveCardIdx = activeIdx;
        } else if (activeIdx < 0 && g_netAnim.raw <= 0.01f && g_weatherAnim.raw <= 0.01f && g_clockAnim.raw <= 0.01f) {
            g_lastActiveCardIdx = -1;
        }

        const bool wantNet = (activeIdx == 0);
        const bool wantWeather = (activeIdx == 1);
        const bool wantClock = (activeIdx == 2);

        if (wantNet) { g_netAnim.anchorX = (nl + nr) / 2; g_netAnim.anchorTop = pt; g_netAnim.lastGraceUntil = nowTick + 100; }
        if (wantWeather) { g_weatherAnim.anchorX = (tl + tr) / 2; g_weatherAnim.anchorTop = pt; g_weatherAnim.lastGraceUntil = nowTick + 100; }
        if (wantClock) { g_clockAnim.anchorX = (cl + cr) / 2; g_clockAnim.anchorTop = pt; g_clockAnim.lastGraceUntil = nowTick + 100; }

        g_netAnim.targetOpen = wantNet || (g_netAnim.targetOpen && activeIdx < 0 && nowTick < g_netAnim.lastGraceUntil);
        g_weatherAnim.targetOpen = wantWeather || (g_weatherAnim.targetOpen && activeIdx < 0 && nowTick < g_weatherAnim.lastGraceUntil);
        g_clockAnim.targetOpen = wantClock || (g_clockAnim.targetOpen && activeIdx < 0 && nowTick < g_clockAnim.lastGraceUntil);

        constexpr float kOpenMs = 230.0f;
        constexpr float kCloseMs = 190.0f;
        auto stepCard = [&](CardAnimState& st) -> bool {
            const float prev = st.raw;
            if (st.targetOpen) st.raw = (std::min)(1.0f, st.raw + dtMs / kOpenMs);
            else st.raw = (std::max)(0.0f, st.raw - dtMs / kCloseMs);
            return (st.raw != prev) || (st.raw > 0.0f && st.raw < 1.0f);
        };

        const bool netMoving = stepCard(g_netAnim);
        const bool weatherMoving = stepCard(g_weatherAnim);
        const bool clockMoving = stepCard(g_clockAnim);
        const bool animatingCards = netMoving || weatherMoving || clockMoving;

        if (g_netAnim.raw > 0.005f) {
            const float eased = g_netAnim.targetOpen ? EaseOutCubic(g_netAnim.raw) : EaseInCubic(g_netAnim.raw);
            UpdateNetworkCard(g_netHwnd, g_netAnim.anchorX, g_netAnim.anchorTop, tel, eased, g_netAnim.slideDir);
        } else if (IsWindowVisible(g_netHwnd)) {
            ShowWindow(g_netHwnd, SW_HIDE);
        }

        if (g_weatherAnim.raw > 0.005f) {
            const float eased = g_weatherAnim.targetOpen ? EaseOutCubic(g_weatherAnim.raw) : EaseInCubic(g_weatherAnim.raw);
            UpdateWeatherCard(g_weatherHwnd, g_weatherAnim.anchorX, g_weatherAnim.anchorTop, tel, s, eased, g_weatherAnim.slideDir);
        } else if (IsWindowVisible(g_weatherHwnd)) {
            ShowWindow(g_weatherHwnd, SW_HIDE);
        }

        if (g_clockAnim.raw > 0.005f) {
            const float eased = g_clockAnim.targetOpen ? EaseOutCubic(g_clockAnim.raw) : EaseInCubic(g_clockAnim.raw);
            UpdateClockCalendarCard(g_clockHwnd, g_clockAnim.anchorX, g_clockAnim.anchorTop, tel, eased, g_clockAnim.slideDir);
        } else if (IsWindowVisible(g_clockHwnd)) {
            g_calMonthOffset = 0;
            ShowWindow(g_clockHwnd, SW_HIDE);
        }

        // Left Reactive Pill (Music Visualizer + Mic/Cam - avoids Widgets & taskbar buttons)
        const int leftZoneStart = leftAligned
            ? (cRight + DpiPx(12))
            : (tbRc.left + (widgetsEnabled ? DpiPx(164) : DpiPx(static_cast<float>(s.leftMargin))));
        const int leftZoneEnd = leftAligned
            ? (rightPillLeft - DpiPx(12))
            : (cLeft - DpiPx(8));
        int musicEnd = leftZoneStart;
        if (s.leftEnabled && (tel.micActive || tel.camActive || tel.audioPeak > 0.015f || IsWindowVisible(g_leftCardHwnd))) {
            int contentW = DpiPx(20);
            if (tel.micActive) contentW += DpiPx(36);
            if (tel.camActive) contentW += DpiPx(38);
            if (tel.audioPeak > 0.015f || IsWindowVisible(g_leftCardHwnd)) contentW += DpiPx(172);
            const int availLeft = leftZoneEnd - leftZoneStart;
            const int finalW = (std::min)(contentW, availLeft);
            if (finalW >= DpiPx(34)) {
                const int lx = leftZoneStart;
                musicEnd = lx + finalW;
                g_leftPillLeft.store(lx);
                g_leftPillRight.store(lx + finalW);
                g_pillTop.store(pillY);
                g_pillBottom.store(pillY + pillH);
                const int leftH = (std::max)(pillH, static_cast<int>(tbRc.bottom - pillY));
                UpdatePillSurface(g_leftHwnd, lx, pillY, finalW, leftH, {}, -1, -1, -1, true, tel.micActive, tel.camActive, tel.audioPeak, L"", false, tick, s);

                const int ll = g_leftPillLeft.load();
                const int lr = g_leftPillRight.load();
                const bool overLeft = (cur.x >= ll - 8 && cur.x <= lr + 8 && cur.y >= pt - 22 && cur.y <= tbRc.bottom);
                RECT lrc{};
                const bool cardVis = IsWindowVisible(g_leftCardHwnd);
                const bool overLeftCard = cardVis && GetWindowRect(g_leftCardHwnd, &lrc) &&
                                          (cur.x >= lrc.left - 8 && cur.x <= lrc.right + 8 &&
                                           cur.y >= lrc.top - 8 && cur.y <= pb + 6);
                const DWORD nowMs = GetTickCount();
                if (overLeft || overLeftCard) {
                    g_leftCardGraceUntil.store(nowMs + 450);
                    UpdateLeftControlCard(g_leftCardHwnd, (ll + lr) / 2, pt, tel, tick);
                } else if (cardVis && nowMs < g_leftCardGraceUntil.load()) {
                    UpdateLeftControlCard(g_leftCardHwnd, (ll + lr) / 2, pt, tel, tick);
                } else {
                    ShowWindow(g_leftCardHwnd, SW_HIDE);
                }
            } else {
                g_leftPillLeft.store(0);
                g_leftPillRight.store(0);
                ShowWindow(g_leftHwnd, SW_HIDE);
                ShowWindow(g_leftCardHwnd, SW_HIDE);
            }
        } else {
            g_leftPillLeft.store(0);
            g_leftPillRight.store(0);
            ShowWindow(g_leftHwnd, SW_HIDE);
            ShowWindow(g_leftCardHwnd, SW_HIDE);
        }

        // Animated Center-Outward Event Pill (Clipboard / Notification / Mic / Cam)
        // Sits strictly in the FREE GAP between Music Pill and center app icons â€” NEVER overlaps!
        bool animatingEvent = false;
        if (g_eventActive) {
            const double elapsed = static_cast<double>(GetTickCount64()) - g_eventStartMs;
            constexpr double kInMs = 360.0;
            constexpr double kHoldMs = 4200.0;
            constexpr double kOutMs = 380.0;
            constexpr double kTotalMs = kInMs + kHoldMs + kOutMs;

            if (elapsed >= kTotalMs) {
                g_eventActive = false;
                ShowWindow(g_eventHwnd, SW_HIDE);
            } else {
                float progress = 1.0f;
                float alpha = 1.0f;
                if (elapsed < kInMs) {
                    const float t = static_cast<float>(elapsed / kInMs);
                    progress = 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);  // easeOutCubic
                    alpha = progress;
                    animatingEvent = true;
                } else if (elapsed > kInMs + kHoldMs) {
                    const float t = static_cast<float>((elapsed - kInMs - kHoldMs) / kOutMs);
                    const float inv = 1.0f - t;
                    progress = inv * inv * inv;  // easeInCubic shrink back to center
                    alpha = progress;
                    animatingEvent = true;
                }

                const int slotLeft = (musicEnd > leftZoneStart) ? (musicEnd + DpiPx(10)) : leftZoneStart;
                const int availGap = leftZoneEnd - slotLeft;
                const int neededW = MeasureEventPillWidth(g_eventText);
                const int targetW = (std::min)(neededW, availGap);
                if (targetW >= DpiPx(54)) {
                    const int curW = (std::max)(DpiPx(22), static_cast<int>(DpiF(22.0f) + (targetW - DpiF(22.0f)) * progress));
                    const int centerSlotX = slotLeft + targetW / 2;
                    UpdateEventPill(g_eventHwnd, centerSlotX, pillY, curW, pillH, alpha, g_eventText, g_eventDotColor, s);
                } else {
                    ShowWindow(g_eventHwnd, SW_HIDE);
                }
            }
        } else {
            ShowWindow(g_eventHwnd, SW_HIDE);
        }

        tick++;
        const bool audioAnimating = (tel.audioPeak > 0.015f);
        PumpMessagesFor((animatingEvent || animatingCards || audioAnimating) ? 24 : 160);
    }

    // Join background threads before GdiplusShutdown
    {
        HINTERNET hSess = g_weatherSession.exchange(nullptr);
        if (hSess) WinHttpCloseHandle(hSess);
    }
    if (g_weatherThread && g_weatherThread->joinable()) {
        g_weatherThread->join();
        g_weatherThread.reset();
    }
    if (g_thumbThread && g_thumbThread->joinable()) {
        g_thumbThread->join();
        g_thumbThread.reset();
    }

    for (auto& [p, hi] : g_appIconCache) {
        if (hi) DestroyIcon(hi);
    }
    g_appIconCache.clear();
    SaveDailyNetUsage();
    ReleaseLoopbackCapture();
    {
        std::lock_guard<std::mutex> lock(g_thumbMtx);
        if (g_cachedThumb) { delete g_cachedThumb; g_cachedThumb = nullptr; }
    }
    if (g_audioMeter) { g_audioMeter->Release(); g_audioMeter = nullptr; }
    if (g_rightHwnd) { DestroyWindow(g_rightHwnd); g_rightHwnd = nullptr; }
    if (g_leftHwnd) { DestroyWindow(g_leftHwnd); g_leftHwnd = nullptr; }
    if (g_weatherHwnd) { DestroyWindow(g_weatherHwnd); g_weatherHwnd = nullptr; }
    if (g_clockHwnd) { DestroyWindow(g_clockHwnd); g_clockHwnd = nullptr; }
    if (g_netHwnd) { DestroyWindow(g_netHwnd); g_netHwnd = nullptr; }
    if (g_leftCardHwnd) { DestroyWindow(g_leftCardHwnd); g_leftCardHwnd = nullptr; }
    if (g_eventHwnd) { DestroyWindow(g_eventHwnd); g_eventHwnd = nullptr; }
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    if (g_gdipToken) { Gdiplus::GdiplusShutdown(g_gdipToken); g_gdipToken = 0; }
    CoUninitialize();
}

}  // namespace

BOOL WhTool_ModInit() {
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&WhTool_ModInit), &g_modInstance);
    LoadSettings();
    g_running.store(true);
    g_worker.emplace(WorkerLoop);
    return TRUE;
}

void WhTool_ModUninit() {
    g_running.store(false);
    {
        HINTERNET hSess = g_weatherSession.exchange(nullptr);
        if (hSess) WinHttpCloseHandle(hSess);
    }
    if (g_worker && g_worker->joinable()) {
        g_worker->join();
        g_worker.reset();
    }
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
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
