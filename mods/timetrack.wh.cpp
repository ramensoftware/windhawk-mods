// ==WindhawkMod==
// @id              timetrack
// @name            TimeTrack
// @description     Digital wellbeing and daily screen time monitor for Windows
// @version         1.0.0
// @author          Dev-StudioCode
// @github          https://github.com/Dev-StudioCode
// @homepage        https://github.com/Dev-StudioCode/TimeTrack
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -ladvapi32 -lgdi32 -lole32 -lshell32 -lshlwapi -luser32 -lwtsapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# TimeTrack

An ultra-lightweight, native digital wellbeing and active screen time monitor for
Windows. Runs in an isolated Windhawk tool process (`windhawk.exe`) without
injecting into `explorer.exe` or other system processes, with zero telemetry
and strictly local JSON storage.

### Features
* **Active Screen Time:** Measures genuine foreground screen time per
  application.
* **Smart Inactivity, Lock & Shutdown Detection:** Automatically pauses tracking
  when you step away from keyboard and mouse, lock your workstation (`Win + L`),
  or switch to a secure desktop, and flushes stats on sleep, lock, and
  sign-out/shutdown.
* **Per-App Duration & Focus Counts:** Records active duration and window focus
  switch counts for every executable.
* **Modern App Resolution:** Resolves Windows 10/11 UWP apps hosted inside
  `ApplicationFrameHost.exe` to their actual application binaries.
* **System Tray Integration:** Displays a custom tray icon with live daily
  totals on hover and a right-click menu with your top 5 applications, quick
  data folder access, and confirmation-guarded daily reset.
* **Per-User Local Storage:** Saves daily metrics per Windows account (isolated
  by user SID with a protected DACL) inside Windhawk's mod storage folder, with
  automatic midnight rollover into `history/YYYY-MM-DD.json`.
* **Zero Telemetry & Low Overhead:** Operates 100% offline with minimal memory
  usage and negligible CPU impact.

### Settings & Notes
* **Inactivity timeout (seconds):** Seconds without mouse or keyboard input
  before screen time pauses (default: `120`, range `5`-`86400`). Note that the
  final timeout interval before becoming idle is counted, and passive viewing
  without input stops counting once the timeout is reached (raise this setting
  if you watch long videos without input).
* **Auto-save interval (seconds):** Frequency to flush updated daily metrics to
  disk (default: `30`, range `5`-`3600`).
* **Show system tray icon:** Toggle whether the TimeTrack icon is shown in the
  notification area.

Daily logs (`timetrack_today.json` and `history/YYYY-MM-DD.json`) are stored per
user inside Windhawk's mod storage folder so multiple Windows accounts stay
private and separate, and Windhawk cleans up the storage when the mod is
uninstalled.

---

Source Code & Support: [GitHub Repository](https://github.com/Dev-StudioCode/TimeTrack)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- idleThresholdSeconds: 120
  $name: 'Inactivity timeout (seconds)'
  $description: 'Pause screen time counting when no keyboard or mouse activity is detected for this duration (5 to 86400 seconds).'
- saveIntervalSeconds: 30
  $name: 'Auto-save interval (seconds)'
  $description: 'How often in seconds to save updated daily stats to disk (5 to 3600 seconds).'
- showTrayIcon: true
  $name: 'Show system tray icon'
  $description: 'Display the TimeTrack tray icon in the Windows taskbar notification area.'
*/
// ==/WindhawkModSettings==

// clang-format off
#include <windows.h>
#include <sddl.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <strsafe.h>
#include <wtsapi32.h>
// clang-format on

#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#endif

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cwchar>
#include <cwctype>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

// ---------------------------------------------------------------------------
// Constants & Message IDs
// ---------------------------------------------------------------------------
constexpr UINT WM_TRAYICON = WM_USER + 101;
constexpr UINT WM_APP_STOP = WM_APP + 1;

constexpr UINT_PTR ID_TRAY_TITLE = 2001;
constexpr UINT_PTR ID_TRAY_TOTAL_TIME = 2002;
constexpr UINT_PTR ID_TRAY_ACTIVE_APP = 2003;
constexpr UINT_PTR ID_TRAY_TOP_APP_START = 2100;
constexpr UINT_PTR ID_TRAY_OPEN_FOLDER = 2201;
constexpr UINT_PTR ID_TRAY_RESET_CONFIRM = 2202;

constexpr DWORD kMaxJsonLoadBytes = 10 * 1024 * 1024;  // 10 MiB safety cap
constexpr WCHAR kTrayWndClass[] = L"TimeTrackTrayWndClass";

// ---------------------------------------------------------------------------
// Data Models
// ---------------------------------------------------------------------------
struct ModSettings {
    int idleThresholdSeconds = 120;
    int saveIntervalSeconds = 30;
    bool showTrayIcon = true;
};

struct AppUsageRecord {
    std::wstring exeName;
    uint32_t activeSeconds = 0;
    uint32_t focusCount = 0;
};

struct DailyStats {
    std::wstring dateString;  // YYYY-MM-DD
    uint32_t totalScreenTimeSeconds = 0;
    std::unordered_map<std::wstring, AppUsageRecord> apps;  // key: lowercased exeName
};

// ---------------------------------------------------------------------------
// Module State (worker-thread owned except g_trayHwndAtomic)
// ---------------------------------------------------------------------------
ModSettings g_settings;
DailyStats g_dailyStats;
std::wstring g_currentActiveAppKey;
std::wstring g_currentActiveAppDisplay;

bool g_isUserIdle = false;
bool g_isSessionLocked = false;
bool g_isSystemSuspended = false;
bool g_statsDirty = false;
bool g_storageReady = false;

std::wstring g_storageDirectory;
std::wstring g_todayJsonPath;
std::wstring g_historyDirectory;

HANDLE g_stopEvent = nullptr;
HANDLE g_settingsChangedEvent = nullptr;
HANDLE g_workerThread = nullptr;
std::atomic<HWND> g_trayHwndAtomic{nullptr};

HWND g_trayHwnd = nullptr;
NOTIFYICONDATAW g_nid = {};
HICON g_trayIcon = nullptr;
bool g_ownsTrayIcon = false;
bool g_trayIconAdded = false;
bool g_wtsRegistered = false;
bool g_wndClassRegistered = false;
UINT g_msgTaskbarCreated = 0;
std::wstring g_lastTrayTip;

// ---------------------------------------------------------------------------
// String & Time Utilities
// ---------------------------------------------------------------------------
std::wstring ToLowerAscii(const std::wstring& input) {
    std::wstring out = input;
    for (WCHAR& ch : out) {
        ch = static_cast<WCHAR>(std::towlower(ch));
    }
    return out;
}

bool IsValidDateString(const std::wstring& s) {
    if (s.size() != 10) {
        return false;
    }
    for (size_t i = 0; i < 10; ++i) {
        if (i == 4 || i == 7) {
            if (s[i] != L'-') {
                return false;
            }
        } else if (s[i] < L'0' || s[i] > L'9') {
            return false;
        }
    }
    return true;
}

std::wstring GetCurrentDateString() {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    WCHAR buffer[32];
    StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%04u-%02u-%02u",
                     static_cast<unsigned>(st.wYear),
                     static_cast<unsigned>(st.wMonth),
                     static_cast<unsigned>(st.wDay));
    return std::wstring(buffer);
}

std::wstring GetCurrentTimestampString() {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    WCHAR buffer[64];
    StringCchPrintfW(buffer, ARRAYSIZE(buffer),
                     L"%04u-%02u-%02u %02u:%02u:%02u",
                     static_cast<unsigned>(st.wYear),
                     static_cast<unsigned>(st.wMonth),
                     static_cast<unsigned>(st.wDay),
                     static_cast<unsigned>(st.wHour),
                     static_cast<unsigned>(st.wMinute),
                     static_cast<unsigned>(st.wSecond));
    return std::wstring(buffer);
}

std::wstring FormatDuration(uint32_t totalSeconds, bool includeSeconds = false) {
    uint32_t hours = totalSeconds / 3600;
    uint32_t minutes = (totalSeconds % 3600) / 60;
    uint32_t seconds = totalSeconds % 60;

    WCHAR buffer[64];
    if (hours > 0) {
        if (includeSeconds) {
            StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%uh %um %us", hours,
                             minutes, seconds);
        } else {
            StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%uh %um", hours,
                             minutes);
        }
    } else if (minutes > 0) {
        if (includeSeconds) {
            StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%um %us", minutes,
                             seconds);
        } else {
            StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%um", minutes);
        }
    } else {
        StringCchPrintfW(buffer, ARRAYSIZE(buffer), L"%us", seconds);
    }
    return std::wstring(buffer);
}

std::wstring TruncateWithEllipsis(const std::wstring& s, size_t maxChars) {
    if (s.size() <= maxChars || maxChars < 4) {
        return s;
    }
    return s.substr(0, maxChars - 3) + L"...";
}

// ---------------------------------------------------------------------------
// JSON Helpers
// ---------------------------------------------------------------------------
std::wstring EscapeJsonString(const std::wstring& input) {
    std::wstring out;
    out.reserve(input.size() + 8);
    for (WCHAR ch : input) {
        switch (ch) {
            case L'\"':
                out += L"\\\"";
                break;
            case L'\\':
                out += L"\\\\";
                break;
            case L'\b':
                out += L"\\b";
                break;
            case L'\f':
                out += L"\\f";
                break;
            case L'\n':
                out += L"\\n";
                break;
            case L'\r':
                out += L"\\r";
                break;
            case L'\t':
                out += L"\\t";
                break;
            default:
                if (ch < 32) {
                    WCHAR hexBuf[8];
                    StringCchPrintfW(hexBuf, ARRAYSIZE(hexBuf), L"\\u%04x",
                                     static_cast<unsigned>(ch));
                    out += hexBuf;
                } else {
                    out += ch;
                }
                break;
        }
    }
    return out;
}

bool ParseJsonStringAt(const std::wstring& json,
                       size_t quoteStart,
                       std::wstring& outValue,
                       size_t& outAfterQuote) {
    if (quoteStart >= json.size() || json[quoteStart] != L'\"') {
        return false;
    }
    outValue.clear();
    size_t i = quoteStart + 1;
    while (i < json.size()) {
        WCHAR ch = json[i];
        if (ch == L'\"') {
            outAfterQuote = i + 1;
            return true;
        }
        if (ch == L'\\') {
            ++i;
            if (i >= json.size()) {
                return false;
            }
            WCHAR esc = json[i];
            switch (esc) {
                case L'\"':
                    outValue += L'\"';
                    break;
                case L'\\':
                    outValue += L'\\';
                    break;
                case L'/':
                    outValue += L'/';
                    break;
                case L'b':
                    outValue += L'\b';
                    break;
                case L'f':
                    outValue += L'\f';
                    break;
                case L'n':
                    outValue += L'\n';
                    break;
                case L'r':
                    outValue += L'\r';
                    break;
                case L't':
                    outValue += L'\t';
                    break;
                case L'u':
                    if (i + 4 < json.size()) {
                        WCHAR hex[5] = {json[i + 1], json[i + 2], json[i + 3],
                                        json[i + 4], L'\0'};
                        outValue += static_cast<WCHAR>(
                            std::wcstoul(hex, nullptr, 16));
                        i += 4;
                    }
                    break;
                default:
                    outValue += esc;
                    break;
            }
        } else {
            outValue += ch;
        }
        ++i;
    }
    return false;
}

bool ParseUintFieldInRange(const std::wstring& json,
                           size_t rangeStart,
                           size_t rangeEnd,
                           const std::wstring& keyToken,
                           uint32_t& outValue) {
    size_t pos = json.find(keyToken, rangeStart);
    if (pos == std::wstring::npos || pos >= rangeEnd) {
        return false;
    }
    size_t valStart = pos + keyToken.size();
    while (valStart < rangeEnd &&
           (json[valStart] == L' ' || json[valStart] == L'\t')) {
        ++valStart;
    }
    if (valStart >= rangeEnd || json[valStart] < L'0' ||
        json[valStart] > L'9') {
        return false;
    }
    unsigned long parsed = std::wcstoul(json.c_str() + valStart, nullptr, 10);
    outValue = static_cast<uint32_t>(parsed);
    return true;
}

// ---------------------------------------------------------------------------
// Per-User Storage Management & Persistence
// ---------------------------------------------------------------------------
std::wstring CurrentUserSid() {
    std::wstring result;
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        Wh_Log(L"OpenProcessToken failed, error %lu", GetLastError());
        return result;
    }

    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    if (size > 0) {
        std::vector<BYTE> buf(size);
        if (GetTokenInformation(token, TokenUser, buf.data(), size, &size)) {
            LPWSTR sid = nullptr;
            const auto* tokenUser =
                reinterpret_cast<const TOKEN_USER*>(buf.data());
            if (ConvertSidToStringSidW(tokenUser->User.Sid, &sid)) {
                result = sid;
                LocalFree(sid);
            } else {
                Wh_Log(L"ConvertSidToStringSidW failed, error %lu",
                       GetLastError());
            }
        } else {
            Wh_Log(L"GetTokenInformation failed, error %lu", GetLastError());
        }
    }

    CloseHandle(token);
    return result;
}

bool EnsureDirectory(const std::wstring& dir, PCWSTR sddl = nullptr) {
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, FALSE};
    PSECURITY_DESCRIPTOR sd = nullptr;
    if (sddl && ConvertStringSecurityDescriptorToSecurityDescriptorW(
                    sddl, SDDL_REVISION_1, &sd, nullptr)) {
        sa.lpSecurityDescriptor = sd;
    } else if (sddl) {
        Wh_Log(L"Couldn't build folder permissions (error %lu); using default",
               GetLastError());
    }

    bool ok = CreateDirectoryW(dir.c_str(), sd ? &sa : nullptr) != FALSE ||
              GetLastError() == ERROR_ALREADY_EXISTS;
    if (!ok) {
        Wh_Log(L"CreateDirectoryW(%s) failed, error %lu", dir.c_str(),
               GetLastError());
    }
    if (sd) {
        LocalFree(sd);
    }
    return ok;
}

bool InitializeStoragePaths() {
    g_storageReady = false;
    g_storageDirectory.clear();
    g_todayJsonPath.clear();
    g_historyDirectory.clear();

    WCHAR basePath[MAX_PATH] = {};
    if (!Wh_GetModStoragePath(basePath, ARRAYSIZE(basePath)) ||
        basePath[0] == L'\0') {
        Wh_Log(L"Wh_GetModStoragePath failed; tracking without persistence");
        return false;
    }

    std::wstring baseDir = basePath;
    if (!EnsureDirectory(baseDir)) {
        return false;
    }

    std::wstring sid = CurrentUserSid();
    if (sid.empty()) {
        Wh_Log(L"CurrentUserSid failed; tracking without persistence");
        return false;
    }

    std::wstring userDir = baseDir + L"\\" + sid;
    // Protected DACL: full access for this user, SYSTEM, and Administrators
    // so Windhawk can still remove the storage folder on uninstall.
    std::wstring sddl =
        L"D:P(A;OICI;FA;;;" + sid + L")(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)";
    if (!EnsureDirectory(userDir, sddl.c_str())) {
        return false;
    }

    std::wstring historyDir = userDir + L"\\history";
    if (!EnsureDirectory(historyDir)) {
        return false;
    }

    g_storageDirectory = userDir;
    g_todayJsonPath = userDir + L"\\timetrack_today.json";
    g_historyDirectory = historyDir;
    g_storageReady = true;
    return true;
}

bool SaveDailyStatsSnapshot(const std::wstring& targetPath,
                            const DailyStats& snapshot) {
    if (!g_storageReady || targetPath.empty() || snapshot.dateString.empty()) {
        return false;
    }

    std::vector<AppUsageRecord> sortedApps;
    sortedApps.reserve(snapshot.apps.size());
    for (const auto& pair : snapshot.apps) {
        sortedApps.push_back(pair.second);
    }

    std::sort(sortedApps.begin(), sortedApps.end(),
              [](const AppUsageRecord& a, const AppUsageRecord& b) {
                  return a.activeSeconds > b.activeSeconds;
              });

    std::wostringstream ss;
    ss << L"{\n";
    ss << L"  \"date\": \"" << EscapeJsonString(snapshot.dateString)
       << L"\",\n";
    ss << L"  \"totalScreenTimeSeconds\": " << snapshot.totalScreenTimeSeconds
       << L",\n";
    ss << L"  \"totalScreenTimeFormatted\": \""
       << EscapeJsonString(FormatDuration(snapshot.totalScreenTimeSeconds, true))
       << L"\",\n";
    ss << L"  \"lastUpdated\": \""
       << EscapeJsonString(GetCurrentTimestampString()) << L"\",\n";
    ss << L"  \"appCount\": " << sortedApps.size() << L",\n";
    ss << L"  \"apps\": [\n";

    for (size_t i = 0; i < sortedApps.size(); ++i) {
        const auto& app = sortedApps[i];
        ss << L"    {\n";
        ss << L"      \"exe\": \"" << EscapeJsonString(app.exeName) << L"\",\n";
        ss << L"      \"seconds\": " << app.activeSeconds << L",\n";
        ss << L"      \"formatted\": \""
           << EscapeJsonString(FormatDuration(app.activeSeconds)) << L"\",\n";
        ss << L"      \"focusCount\": " << app.focusCount << L"\n";
        ss << L"    }" << (i + 1 < sortedApps.size() ? L"," : L"") << L"\n";
    }

    ss << L"  ]\n";
    ss << L"}\n";

    std::wstring jsonContent = ss.str();
    int utf8Len = WideCharToMultiByte(
        CP_UTF8, 0, jsonContent.data(), static_cast<int>(jsonContent.size()),
        nullptr, 0, nullptr, nullptr);
    if (utf8Len <= 0) {
        return false;
    }

    std::string utf8Buffer(static_cast<size_t>(utf8Len), '\0');
    WideCharToMultiByte(CP_UTF8, 0, jsonContent.data(),
                        static_cast<int>(jsonContent.size()), utf8Buffer.data(),
                        utf8Len, nullptr, nullptr);

    std::wstring tempPath = targetPath + L".tmp";
    HANDLE hFile = CreateFileW(tempPath.c_str(), GENERIC_WRITE, 0, nullptr,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return false;
    }

    DWORD bytesWritten = 0;
    BOOL writeOk = WriteFile(hFile, utf8Buffer.data(),
                             static_cast<DWORD>(utf8Buffer.size()),
                             &bytesWritten, nullptr);
    CloseHandle(hFile);

    if (!writeOk || bytesWritten != utf8Buffer.size()) {
        DeleteFileW(tempPath.c_str());
        return false;
    }

    if (!MoveFileExW(tempPath.c_str(), targetPath.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(tempPath.c_str());
        return false;
    }

    return true;
}

void FlushTodayStatsToFile() {
    if (!g_storageReady) {
        return;
    }
    if (SaveDailyStatsSnapshot(g_todayJsonPath, g_dailyStats)) {
        g_statsDirty = false;
    }
}

void LoadTodayStatsFromFile() {
    std::wstring todayStr = GetCurrentDateString();
    g_dailyStats.dateString = todayStr;
    g_dailyStats.totalScreenTimeSeconds = 0;
    g_dailyStats.apps.clear();

    if (!g_storageReady) {
        return;
    }

    HANDLE hFile = CreateFileW(g_todayJsonPath.c_str(), GENERIC_READ,
                               FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                               FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return;
    }

    LARGE_INTEGER fileSize64{};
    if (!GetFileSizeEx(hFile, &fileSize64) || fileSize64.QuadPart <= 0 ||
        fileSize64.QuadPart > kMaxJsonLoadBytes) {
        CloseHandle(hFile);
        return;
    }

    DWORD fileSize = static_cast<DWORD>(fileSize64.QuadPart);
    std::string rawBytes(fileSize, '\0');
    DWORD bytesRead = 0;
    BOOL readOk = ReadFile(hFile, rawBytes.data(), fileSize, &bytesRead, nullptr);
    CloseHandle(hFile);

    if (!readOk || bytesRead == 0) {
        return;
    }
    rawBytes.resize(bytesRead);

    int wideLen = MultiByteToWideChar(CP_UTF8, 0, rawBytes.data(),
                                      static_cast<int>(rawBytes.size()),
                                      nullptr, 0);
    if (wideLen <= 0) {
        return;
    }

    std::wstring json(static_cast<size_t>(wideLen), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, rawBytes.data(),
                        static_cast<int>(rawBytes.size()), json.data(),
                        wideLen);

    const std::wstring dateKey = L"\"date\": \"";
    size_t datePos = json.find(dateKey);
    if (datePos != std::wstring::npos) {
        std::wstring fileDate;
        size_t afterQuote = 0;
        if (ParseJsonStringAt(json, datePos + dateKey.size() - 1, fileDate,
                              afterQuote) &&
            IsValidDateString(fileDate) && fileDate != todayStr) {
            std::wstring archivePath =
                g_historyDirectory + L"\\" + fileDate + L".json";
            MoveFileExW(g_todayJsonPath.c_str(), archivePath.c_str(),
                        MOVEFILE_REPLACE_EXISTING);
            return;
        }
    }

    size_t appsArrayPos = json.find(L"\"apps\": [");
    size_t headerLimit =
        (appsArrayPos != std::wstring::npos) ? appsArrayPos : json.size();
    ParseUintFieldInRange(json, 0, headerLimit,
                          L"\"totalScreenTimeSeconds\":",
                          g_dailyStats.totalScreenTimeSeconds);

    if (appsArrayPos == std::wstring::npos) {
        return;
    }

    size_t curPos = appsArrayPos;
    const std::wstring exeKey = L"\"exe\": \"";
    while (true) {
        size_t exePos = json.find(exeKey, curPos);
        if (exePos == std::wstring::npos) {
            break;
        }

        std::wstring exeName;
        size_t exeEnd = 0;
        if (!ParseJsonStringAt(json, exePos + exeKey.size() - 1, exeName,
                               exeEnd)) {
            break;
        }

        size_t objEnd = json.find(L'}', exeEnd);
        if (objEnd == std::wstring::npos) {
            break;
        }

        uint32_t seconds = 0;
        ParseUintFieldInRange(json, exeEnd, objEnd, L"\"seconds\":", seconds);

        uint32_t focusCount = 1;
        ParseUintFieldInRange(json, exeEnd, objEnd, L"\"focusCount\":",
                              focusCount);

        if (!exeName.empty()) {
            std::wstring key = ToLowerAscii(exeName);
            auto& record = g_dailyStats.apps[key];
            record.exeName = exeName;
            record.activeSeconds += seconds;
            record.focusCount += focusCount;
        }

        curPos = objEnd + 1;
    }
}

// ---------------------------------------------------------------------------
// Active Window & Process Resolution
// ---------------------------------------------------------------------------
std::wstring GetExecutableNameByPid(DWORD pid) {
    if (pid == 0) {
        return L"";
    }

    HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProcess) {
        return L"";
    }

    WCHAR fullPath[1024];
    DWORD pathSize = ARRAYSIZE(fullPath);
    std::wstring exeName;

    if (QueryFullProcessImageNameW(hProcess, 0, fullPath, &pathSize)) {
        PCWSTR fileName = PathFindFileNameW(fullPath);
        if (fileName && *fileName) {
            exeName = fileName;
        }
    }

    CloseHandle(hProcess);
    return exeName;
}

struct UwpChildSearch {
    DWORD hostPid;
    DWORD coreWindowPid;
    DWORD fallbackPid;
};

BOOL CALLBACK EnumUwpChildProc(HWND hChild, LPARAM lParam) {
    auto* search = reinterpret_cast<UwpChildSearch*>(lParam);
    DWORD childPid = 0;
    GetWindowThreadProcessId(hChild, &childPid);
    if (childPid == 0 || childPid == search->hostPid) {
        return TRUE;
    }

    WCHAR className[64] = {};
    if (GetClassNameW(hChild, className, ARRAYSIZE(className)) > 0 &&
        wcscmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
        search->coreWindowPid = childPid;
        return FALSE;
    }

    if (search->fallbackPid == 0) {
        search->fallbackPid = childPid;
    }
    return TRUE;
}

std::wstring GetActiveProcessExecutableName() {
    HWND hwnd = GetForegroundWindow();
    if (!hwnd || !IsWindow(hwnd)) {
        return L"";
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    std::wstring exeName = GetExecutableNameByPid(pid);
    if (exeName.empty()) {
        return L"";
    }

    if (_wcsicmp(exeName.c_str(), L"ApplicationFrameHost.exe") == 0) {
        UwpChildSearch search{pid, 0, 0};
        EnumChildWindows(hwnd, EnumUwpChildProc,
                         reinterpret_cast<LPARAM>(&search));
        DWORD resolvedPid =
            search.coreWindowPid ? search.coreWindowPid : search.fallbackPid;
        if (resolvedPid != 0) {
            std::wstring childExe = GetExecutableNameByPid(resolvedPid);
            if (!childExe.empty()) {
                exeName = childExe;
            }
        }
    }

    if (_wcsicmp(exeName.c_str(), L"LockApp.exe") == 0) {
        return L"";
    }

    return exeName;
}

// ---------------------------------------------------------------------------
// User Inactivity & Lock Detection
// ---------------------------------------------------------------------------
bool CheckIsUserIdle(int thresholdSeconds) {
    if (g_isSystemSuspended || g_isSessionLocked) {
        return true;
    }

    HDESK hDesk = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS);
    if (!hDesk) {
        return true;
    }
    CloseDesktop(hDesk);

    LASTINPUTINFO lii = {};
    lii.cbSize = sizeof(LASTINPUTINFO);
    if (!GetLastInputInfo(&lii)) {
        return false;
    }

    // GetTickCount() matches LASTINPUTINFO.dwTime (32-bit tick counter).
    DWORD currentTick = GetTickCount();
    DWORD idleMs = currentTick - lii.dwTime;
    return idleMs >= static_cast<DWORD>(thresholdSeconds) * 1000U;
}

// ---------------------------------------------------------------------------
// Tracking Tick
// ---------------------------------------------------------------------------
bool OnTrackingTick(uint32_t elapsedSeconds) {
    // 1. Midnight rollover check
    std::wstring currentDate = GetCurrentDateString();
    if (g_dailyStats.dateString.empty()) {
        g_dailyStats.dateString = currentDate;
    } else if (g_dailyStats.dateString != currentDate) {
        if (g_storageReady && IsValidDateString(g_dailyStats.dateString)) {
            std::wstring archivePath = g_historyDirectory + L"\\" +
                                       g_dailyStats.dateString + L".json";
            SaveDailyStatsSnapshot(archivePath, g_dailyStats);
        }

        g_dailyStats.dateString = currentDate;
        g_dailyStats.totalScreenTimeSeconds = 0;
        g_dailyStats.apps.clear();
        g_currentActiveAppKey.clear();
        g_currentActiveAppDisplay.clear();

        if (g_storageReady) {
            SaveDailyStatsSnapshot(g_todayJsonPath, g_dailyStats);
        }
        g_statsDirty = false;
    }

    // 2. Idle / lock check
    bool wasIdle = g_isUserIdle;
    g_isUserIdle = CheckIsUserIdle(g_settings.idleThresholdSeconds);
    if (g_isUserIdle) {
        return wasIdle != g_isUserIdle;
    }

    // 3. Active application tracking
    std::wstring activeExe = GetActiveProcessExecutableName();
    if (activeExe.empty()) {
        return wasIdle != g_isUserIdle;
    }

    std::wstring activeKey = ToLowerAscii(activeExe);
    bool appChanged = false;

    g_dailyStats.totalScreenTimeSeconds += elapsedSeconds;

    auto& record = g_dailyStats.apps[activeKey];
    if (record.exeName.empty()) {
        record.exeName = activeExe;
        record.activeSeconds = 0;
        record.focusCount = 0;
    }

    if (activeKey != g_currentActiveAppKey) {
        record.focusCount++;
        record.exeName = activeExe;
        g_currentActiveAppKey = activeKey;
        g_currentActiveAppDisplay = activeExe;
        appChanged = true;
    }

    record.activeSeconds += elapsedSeconds;
    g_statsDirty = true;
    return (wasIdle != g_isUserIdle) || appChanged;
}

// ---------------------------------------------------------------------------
// Tray Icon Drawing & Lifecycle
// ---------------------------------------------------------------------------
HICON CreateClockTrayIcon() {
    int size = GetSystemMetrics(SM_CXSMICON);
    if (size < 16) {
        size = 16;
    } else if (size > 64) {
        size = 64;
    }

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;  // top-down DIB
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hColor =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hColor || !bits) {
        if (hColor) {
            DeleteObject(hColor);
        }
        return nullptr;
    }

    HBITMAP hMask = CreateBitmap(size, size, 1, 1, nullptr);
    if (!hMask) {
        DeleteObject(hColor);
        return nullptr;
    }

    auto* pixels = static_cast<uint32_t*>(bits);
    const float center = (size - 1) * 0.5f;
    const float outerRadius = size * 0.46f;
    const float innerRingRadius = size * 0.34f;
    const float handThickness = (std::max)(0.8f, size * 0.065f);

    auto blendPixel = [](uint8_t bgR,
                         uint8_t bgG,
                         uint8_t bgB,
                         uint8_t bgA,
                         uint8_t fgR,
                         uint8_t fgG,
                         uint8_t fgB,
                         float alpha) -> uint32_t {
        float a = std::clamp(alpha, 0.0f, 1.0f);
        float outA = a + (bgA / 255.0f) * (1.0f - a);
        uint8_t r = static_cast<uint8_t>(fgR * a + bgR * (1.0f - a));
        uint8_t g = static_cast<uint8_t>(fgG * a + bgG * (1.0f - a));
        uint8_t b = static_cast<uint8_t>(fgB * a + bgB * (1.0f - a));
        uint8_t finalA =
            static_cast<uint8_t>(std::clamp(outA * 255.0f, 0.0f, 255.0f));
        return (static_cast<uint32_t>(finalA) << 24) |
               (static_cast<uint32_t>(r) << 16) |
               (static_cast<uint32_t>(g) << 8) | static_cast<uint32_t>(b);
    };

    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            float dx = x - center;
            float dy = y - center;
            float dist = std::sqrt(dx * dx + dy * dy);

            uint32_t px = 0;
            if (dist < outerRadius + 1.0f) {
                float discAlpha =
                    std::clamp(outerRadius + 0.5f - dist, 0.0f, 1.0f);
                uint8_t discA = static_cast<uint8_t>(discAlpha * 235.0f);
                // Dark slate disc (#18202C)
                px = (static_cast<uint32_t>(discA) << 24) |
                     (0x18U << 16) | (0x20U << 8) | 0x2CU;

                // Cyan ring (#38BDF8)
                float ringOuter =
                    std::clamp(outerRadius - dist + 0.3f, 0.0f, 1.0f);
                float ringInner =
                    std::clamp(dist - innerRingRadius + 0.5f, 0.0f, 1.0f);
                float ringAlpha = (std::min)(ringOuter, ringInner) * discAlpha;
                if (ringAlpha > 0.01f) {
                    px = blendPixel(0x18, 0x20, 0x2C, discA, 0x38, 0xBD, 0xF8,
                                    ringAlpha);
                }

                // Vertical hand
                float vDistX = std::fabs(dx);
                bool inVertSpan = (dy <= handThickness * 0.5f) &&
                                  (dy >= -innerRingRadius * 0.72f);
                float vertAlpha = inVertSpan
                                      ? std::clamp(handThickness - vDistX + 0.4f,
                                                   0.0f, 1.0f)
                                      : 0.0f;

                // Horizontal hand
                float hDistY = std::fabs(dy);
                bool inHorizSpan = (dx >= -handThickness * 0.5f) &&
                                   (dx <= innerRingRadius * 0.56f);
                float horizAlpha =
                    inHorizSpan
                        ? std::clamp(handThickness - hDistY + 0.4f, 0.0f, 1.0f)
                        : 0.0f;

                float handAlpha = (std::max)(vertAlpha, horizAlpha);
                if (handAlpha > 0.01f) {
                    uint8_t bgA = static_cast<uint8_t>((px >> 24) & 0xFF);
                    uint8_t bgR = static_cast<uint8_t>((px >> 16) & 0xFF);
                    uint8_t bgG = static_cast<uint8_t>((px >> 8) & 0xFF);
                    uint8_t bgB = static_cast<uint8_t>(px & 0xFF);
                    px = blendPixel(bgR, bgG, bgB, bgA, 0xF8, 0xFA, 0xFC,
                                    handAlpha);
                }
            }
            pixels[y * size + x] = px;
        }
    }

    ICONINFO ii = {};
    ii.fIcon = TRUE;
    ii.hbmMask = hMask;
    ii.hbmColor = hColor;
    HICON hIcon = CreateIconIndirect(&ii);

    DeleteObject(hColor);
    DeleteObject(hMask);
    return hIcon;
}

void EnsureTrayIconInitialized() {
    if (!g_trayIcon) {
        g_trayIcon = CreateClockTrayIcon();
        if (g_trayIcon) {
            g_ownsTrayIcon = true;
        } else {
            g_trayIcon = LoadIconW(
                nullptr, reinterpret_cast<LPCWSTR>(IDI_APPLICATION));
            g_ownsTrayIcon = false;
        }
    }
}

void RemoveTrayIcon() {
    if (g_trayIconAdded && g_trayHwnd) {
        Shell_NotifyIconW(NIM_DELETE, &g_nid);
        g_trayIconAdded = false;
    }
    g_lastTrayTip.clear();
}

void UpdateTrayTooltip() {
    if (!g_trayIconAdded || !g_trayHwnd) {
        return;
    }

    std::wstring activeApp = g_currentActiveAppDisplay.empty()
                                 ? L"None"
                                 : g_currentActiveAppDisplay;
    std::wstring durationStr =
        FormatDuration(g_dailyStats.totalScreenTimeSeconds);
    std::wstring shortApp = TruncateWithEllipsis(activeApp, 48);

    WCHAR tip[128];
    if (g_isUserIdle) {
        StringCchPrintfW(tip, ARRAYSIZE(tip),
                         L"TimeTrack: %s (Idle)\nActive: %s",
                         durationStr.c_str(), shortApp.c_str());
    } else {
        StringCchPrintfW(tip, ARRAYSIZE(tip), L"TimeTrack: %s\nActive: %s",
                         durationStr.c_str(), shortApp.c_str());
    }

    if (g_lastTrayTip == tip) {
        return;
    }

    g_lastTrayTip = tip;
    StringCchCopyW(g_nid.szTip, ARRAYSIZE(g_nid.szTip), tip);
    Shell_NotifyIconW(NIM_MODIFY, &g_nid);
}

void SyncTrayIconVisibility() {
    if (!g_trayHwnd) {
        return;
    }

    if (g_settings.showTrayIcon && !g_trayIconAdded) {
        EnsureTrayIconInitialized();
        ZeroMemory(&g_nid, sizeof(g_nid));
        g_nid.cbSize = sizeof(NOTIFYICONDATAW);
        g_nid.hWnd = g_trayHwnd;
        g_nid.uID = 1;
        g_nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
        g_nid.uCallbackMessage = WM_TRAYICON;
        g_nid.hIcon = g_trayIcon;
        StringCchCopyW(g_nid.szTip, ARRAYSIZE(g_nid.szTip),
                       L"TimeTrack: Starting...");

        if (Shell_NotifyIconW(NIM_ADD, &g_nid)) {
            g_trayIconAdded = true;
            g_lastTrayTip.clear();
            UpdateTrayTooltip();
        }
    } else if (!g_settings.showTrayIcon && g_trayIconAdded) {
        RemoveTrayIcon();
    }
}

void ShowTrayContextMenu(HWND hWnd) {
    POINT pt{};
    GetCursorPos(&pt);

    HMENU hMenu = CreatePopupMenu();
    if (!hMenu) {
        return;
    }

    std::wstring activeApp = g_currentActiveAppDisplay.empty()
                                 ? L"None"
                                 : g_currentActiveAppDisplay;
    std::vector<AppUsageRecord> sortedApps;
    sortedApps.reserve(g_dailyStats.apps.size());
    for (const auto& pair : g_dailyStats.apps) {
        sortedApps.push_back(pair.second);
    }

    std::sort(sortedApps.begin(), sortedApps.end(),
              [](const AppUsageRecord& a, const AppUsageRecord& b) {
                  return a.activeSeconds > b.activeSeconds;
              });

    AppendMenuW(hMenu, MF_STRING | MF_DISABLED, ID_TRAY_TITLE,
                L"TimeTrack - Daily Screen Time");

    WCHAR totalBuf[128];
    StringCchPrintfW(
        totalBuf, ARRAYSIZE(totalBuf), L"  Today: %s%s",
        FormatDuration(g_dailyStats.totalScreenTimeSeconds, true).c_str(),
        g_isUserIdle ? L" (Idle)" : L"");
    AppendMenuW(hMenu, MF_STRING | MF_DISABLED, ID_TRAY_TOTAL_TIME, totalBuf);

    WCHAR activeBuf[128];
    StringCchPrintfW(activeBuf, ARRAYSIZE(activeBuf), L"  Active: %s",
                     TruncateWithEllipsis(activeApp, 48).c_str());
    AppendMenuW(hMenu, MF_STRING | MF_DISABLED, ID_TRAY_ACTIVE_APP, activeBuf);

    AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);

    if (!sortedApps.empty()) {
        AppendMenuW(hMenu, MF_STRING | MF_DISABLED, 0, L"Top Apps Today:");
        size_t displayCount =
            (std::min)(static_cast<size_t>(5), sortedApps.size());
        for (size_t i = 0; i < displayCount; ++i) {
            WCHAR appBuf[128];
            StringCchPrintfW(
                appBuf, ARRAYSIZE(appBuf), L"   %zu. %s (%s)", i + 1,
                TruncateWithEllipsis(sortedApps[i].exeName, 36).c_str(),
                FormatDuration(sortedApps[i].activeSeconds).c_str());
            AppendMenuW(hMenu, MF_STRING | MF_DISABLED,
                        static_cast<UINT_PTR>(ID_TRAY_TOP_APP_START + i),
                        appBuf);
        }
        AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
    }

    UINT openFlags = MF_STRING | (g_storageReady ? 0 : MF_DISABLED);
    AppendMenuW(hMenu, openFlags, ID_TRAY_OPEN_FOLDER, L"Open Data Folder");

    HMENU hResetSubmenu = CreatePopupMenu();
    if (hResetSubmenu) {
        AppendMenuW(hResetSubmenu, MF_STRING, ID_TRAY_RESET_CONFIRM,
                    L"Confirm Reset Today's Stats");
        AppendMenuW(hMenu, MF_POPUP, reinterpret_cast<UINT_PTR>(hResetSubmenu),
                    L"Reset Today's Stats");
    }

    SetForegroundWindow(hWnd);
    TrackPopupMenu(hMenu, TPM_RIGHTBUTTON | TPM_BOTTOMALIGN, pt.x, pt.y, 0,
                   hWnd, nullptr);
    PostMessageW(hWnd, WM_NULL, 0, 0);
    DestroyMenu(hMenu);
}

// ---------------------------------------------------------------------------
// Settings Loader
// ---------------------------------------------------------------------------
void LoadModSettings() {
    int idleThreshold = Wh_GetIntSetting(L"idleThresholdSeconds");
    if (idleThreshold <= 0) {
        idleThreshold = 120;
    } else if (idleThreshold < 5) {
        idleThreshold = 5;
    } else if (idleThreshold > 86400) {
        idleThreshold = 86400;
    }

    int saveInterval = Wh_GetIntSetting(L"saveIntervalSeconds");
    if (saveInterval <= 0) {
        saveInterval = 30;
    } else if (saveInterval < 5) {
        saveInterval = 5;
    } else if (saveInterval > 3600) {
        saveInterval = 3600;
    }

    g_settings.idleThresholdSeconds = idleThreshold;
    g_settings.saveIntervalSeconds = saveInterval;
    g_settings.showTrayIcon = Wh_GetIntSetting(L"showTrayIcon") != 0;
}

// ---------------------------------------------------------------------------
// Tray Window Procedure & Worker Thread
// ---------------------------------------------------------------------------
LRESULT CALLBACK TrayWndProc(HWND hWnd,
                             UINT uMsg,
                             WPARAM wParam,
                             LPARAM lParam) {
    if (g_msgTaskbarCreated != 0 && uMsg == g_msgTaskbarCreated) {
        g_trayIconAdded = false;
        SyncTrayIconVisibility();
        return 0;
    }

    switch (uMsg) {
        case WM_TRAYICON:
            if (lParam == WM_RBUTTONUP || lParam == WM_LBUTTONUP) {
                ShowTrayContextMenu(hWnd);
            }
            return 0;

        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case ID_TRAY_OPEN_FOLDER:
                    if (g_storageReady) {
                        ShellExecuteW(nullptr, L"open",
                                      g_storageDirectory.c_str(), nullptr,
                                      nullptr, SW_SHOWNORMAL);
                    }
                    break;

                case ID_TRAY_RESET_CONFIRM:
                    g_dailyStats.totalScreenTimeSeconds = 0;
                    g_dailyStats.apps.clear();
                    g_currentActiveAppKey.clear();
                    g_currentActiveAppDisplay.clear();
                    g_statsDirty = true;
                    FlushTodayStatsToFile();
                    UpdateTrayTooltip();
                    break;
            }
            return 0;

        case WM_WTSSESSION_CHANGE:
            if (wParam == WTS_SESSION_LOCK ||
                wParam == WTS_CONSOLE_DISCONNECT ||
                wParam == WTS_REMOTE_DISCONNECT) {
                g_isSessionLocked = true;
                g_isUserIdle = true;
                UpdateTrayTooltip();
                if (g_statsDirty) {
                    FlushTodayStatsToFile();
                }
            } else if (wParam == WTS_SESSION_UNLOCK ||
                       wParam == WTS_CONSOLE_CONNECT ||
                       wParam == WTS_REMOTE_CONNECT) {
                g_isSessionLocked = false;
            }
            return 0;

        case WM_POWERBROADCAST:
            if (wParam == PBT_APMSUSPEND) {
                g_isSystemSuspended = true;
                g_isUserIdle = true;
                if (g_statsDirty) {
                    FlushTodayStatsToFile();
                }
            } else if (wParam == PBT_APMRESUMEAUTOMATIC ||
                       wParam == PBT_APMRESUMESUSPEND) {
                g_isSystemSuspended = false;
            }
            return 0;

        case WM_ENDSESSION:
            if (wParam && g_statsDirty) {
                FlushTodayStatsToFile();
            }
            return 0;

        case WM_APP_STOP:
            PostQuitMessage(0);
            return 0;

        case WM_DESTROY:
            RemoveTrayIcon();
            return 0;
    }

    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

void CleanupWorkerResources(HINSTANCE hInst) {
    g_trayHwndAtomic.store(nullptr);
    RemoveTrayIcon();

    if (g_wtsRegistered && g_trayHwnd) {
        WTSUnRegisterSessionNotification(g_trayHwnd);
        g_wtsRegistered = false;
    }

    if (g_trayHwnd) {
        DestroyWindow(g_trayHwnd);
        g_trayHwnd = nullptr;
    }

    if (g_wndClassRegistered) {
        UnregisterClassW(kTrayWndClass, hInst);
        g_wndClassRegistered = false;
    }

    if (g_trayIcon) {
        if (g_ownsTrayIcon) {
            DestroyIcon(g_trayIcon);
        }
        g_trayIcon = nullptr;
        g_ownsTrayIcon = false;
    }
}

DWORD WINAPI TimeTrackWorkerThread(LPVOID) {
    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    LoadModSettings();
    InitializeStoragePaths();
    LoadTodayStatsFromFile();

    HINSTANCE hInst = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(TimeTrackWorkerThread), &hInst);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = TrayWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = kTrayWndClass;

    if (RegisterClassExW(&wc)) {
        g_wndClassRegistered = true;
    }

    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    g_trayHwnd = CreateWindowExW(WS_EX_TOOLWINDOW, kTrayWndClass,
                                 L"TimeTrackTrayWnd", WS_POPUP, 0, 0, 0, 0,
                                 nullptr, nullptr, hInst, nullptr);
    if (!g_trayHwnd) {
        Wh_Log(L"Failed to create TimeTrack tray window (error %lu)",
               GetLastError());
        CleanupWorkerResources(hInst);
        if (SUCCEEDED(hrCom)) {
            CoUninitialize();
        }
        return 1;
    }

    g_trayHwndAtomic.store(g_trayHwnd);
    g_wtsRegistered =
        WTSRegisterSessionNotification(g_trayHwnd, NOTIFY_FOR_THIS_SESSION) !=
        FALSE;

    SyncTrayIconVisibility();

    const HANDLE events[] = {g_stopEvent, g_settingsChangedEvent};
    ULONGLONG lastTickMs = GetTickCount64();
    ULONGLONG nextTickMs = lastTickMs + 1000;
    ULONGLONG pendingMs = 0;
    int saveCounter = 0;

    while (WaitForSingleObject(g_stopEvent, 0) != WAIT_OBJECT_0) {
        ULONGLONG nowMs = GetTickCount64();
        DWORD waitMs =
            (nowMs >= nextTickMs) ? 0 : static_cast<DWORD>(nextTickMs - nowMs);

        DWORD waitResult = MsgWaitForMultipleObjectsEx(
            2, events, waitMs, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (waitResult == WAIT_OBJECT_0 || waitResult == WAIT_FAILED) {
            break;
        }

        if (waitResult == WAIT_OBJECT_0 + 1) {
            LoadModSettings();
            SyncTrayIconVisibility();
            UpdateTrayTooltip();
        }

        MSG msg{};
        for (int n = 0; n < 64 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE);
             ++n) {
            if (msg.message == WM_QUIT) {
                goto shutdown;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        nowMs = GetTickCount64();
        if (nowMs >= nextTickMs) {
            ULONGLONG elapsedMs = nowMs - lastTickMs;
            lastTickMs = nowMs;

            if (elapsedMs > 5000) {
                // Drop large gaps (sleep/suspend or blocking popup) rather than
                // crediting unverified time.
                pendingMs = 0;
                elapsedMs = 1000;
            }

            pendingMs += elapsedMs;
            uint32_t elapsedSec = static_cast<uint32_t>(pendingMs / 1000);
            pendingMs %= 1000;
            if (elapsedSec == 0) {
                elapsedSec = 1;
            }

            nextTickMs += 1000;
            if (nextTickMs <= nowMs) {
                nextTickMs = nowMs + 1000;
            }

            OnTrackingTick(elapsedSec);
            UpdateTrayTooltip();

            saveCounter += static_cast<int>(elapsedSec);
            if (saveCounter >= g_settings.saveIntervalSeconds) {
                saveCounter = 0;
                if (g_statsDirty) {
                    FlushTodayStatsToFile();
                }
            }
        }
    }

shutdown:
    if (g_statsDirty) {
        FlushTodayStatsToFile();
    }
    CleanupWorkerResources(hInst);

    if (SUCCEEDED(hrCom)) {
        CoUninitialize();
    }
    return 0;
}

void CloseHandleIfSet(HANDLE& handle) {
    if (handle) {
        CloseHandle(handle);
        handle = nullptr;
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// Windhawk Tool Mod Lifecycle Callbacks
// ---------------------------------------------------------------------------
BOOL WhTool_ModInit() {
    Wh_Log(L"TimeTrack initializing...");

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_settingsChangedEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_stopEvent && g_settingsChangedEvent) {
        g_workerThread =
            CreateThread(nullptr, 0, TimeTrackWorkerThread, nullptr, 0, nullptr);
    }

    if (g_workerThread) {
        Wh_Log(L"TimeTrack initialized successfully.");
        return TRUE;
    }

    Wh_Log(L"Failed to launch TimeTrack background worker thread.");
    CloseHandleIfSet(g_settingsChangedEvent);
    CloseHandleIfSet(g_stopEvent);
    return FALSE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"TimeTrack settings changed.");
    if (g_settingsChangedEvent) {
        SetEvent(g_settingsChangedEvent);
    }
}

void WhTool_ModUninit() {
    Wh_Log(L"TimeTrack uninitializing...");

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }

    if (HWND hwnd = g_trayHwndAtomic.load()) {
        PostMessageW(hwnd, WM_CANCELMODE, 0, 0);
        PostMessageW(hwnd, WM_APP_STOP, 0, 0);
    }

    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 5000);
        CloseHandleIfSet(g_workerThread);
    }

    CloseHandleIfSet(g_settingsChangedEvent);
    CloseHandleIfSet(g_stopEvent);

    Wh_Log(L"TimeTrack uninitialized.");
}

// clang-format off
#if !__has_include(<windhawk_tool_mod.h>)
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
// clang-format on
