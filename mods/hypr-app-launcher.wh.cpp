// ==WindhawkMod==
// @id              hypr-app-launcher
// @name            Hyprland Smart App Launcher
// @description     Smart Toggle application launcher for Windows 11 (open, focus/restore, or minimize when already focused) with zero global keyboard hooks.
// @version         1.0.0
// @author          angelgcastillocode
// @github          https://github.com/angelgcastillocode
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -luser32 -lshell32 -ldwmapi -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Hyprland Smart App Launcher

Lightweight **Smart Toggle** application launcher for Windows 11 (`explorer.exe`) with 4 configurable slots and zero global low-level keyboard hooks (`WH_KEYBOARD_LL`).

## Smart Toggle Behavior (3 States)

Pressing a configured slot shortcut transitions the target application through three non-destructive states:

1. **Not running:** Launches the target executable or URL via `ShellExecuteW` (with automatic environment variable expansion and per-user `%LOCALAPPDATA%\Programs\<App>\<App>.exe` resolution).
2. **Running in background or minimized:** Restores the window if minimized (`SW_RESTORE`) and brings it to the foreground (`SetForegroundWindow`), including matching instances open on another virtual desktop (`DWM_CLOAKED_SHELL`) without opening duplicates.
3. **Already focused:** Minimizes the window (`SW_MINIMIZE`) when `minimizeOnRefocus` is enabled — never closing the process so your working session stays intact.

## Default Shortcuts

| Slot | Default Shortcut | Target | Match Rule |
| :--- | :--- | :--- | :--- |
| **Slot 1** | `Win + Alt + A` | `Antigravity.exe` | Process `Antigravity.exe` |
| **Slot 2** | `Win + Alt + G` | `https://gemini.google.com` | Title contains `"Gemini"` |
| **Slot 3** | *(Unassigned)* | *(Configurable)* | *(Configurable)* |
| **Slot 4** | *(Unassigned)* | *(Configurable)* | *(Configurable)* |

## Architecture Highlights

- **Dedicated Worker Thread (`HWND_MESSAGE`):** Runs `RegisterHotKey`, window enumeration, and `ShellExecuteW` completely off `explorer.exe`'s UI thread so disk or URL launches never stall the taskbar.
- **Hybrid Interception without `WH_KEYBOARD_LL`:** Uses `RegisterHotKey` on `HWND_MESSAGE` for free shortcuts (`Win + Alt + ...`) and activates a lightweight `DispatchMessageW` fallback only when a customized `Win + ...` shortcut is already reserved by `explorer.exe` (such as `Win + Q`).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- minimizeOnRefocus: true
  $name: Minimize window when already focused
  $description: Minimize the matched window when pressing its shortcut while already focused (never closes the app).
- app1Hotkey: "Win+Alt+A"
  $name: "Slot 1: Hotkey"
  $description: Shortcut for Slot 1 (e.g. Win+Alt+A, Win+Enter). Leave empty to disable slot.
- app1Target: "Antigravity.exe"
  $name: "Slot 1: Target executable or URL"
  $description: Executable name, full path (supports %LOCALAPPDATA%), or URL to open when not running.
- app1Args: ""
  $name: "Slot 1: Launch arguments"
  $description: Optional command-line arguments passed when launching Slot 1.
- app1MatchExe: "Antigravity.exe"
  $name: "Slot 1: Match process name (.exe)"
  $description: Optional process name to match existing windows (auto-inferred when Target ends with .exe).
- app1MatchTitle: ""
  $name: "Slot 1: Match window title substring"
  $description: Optional case-insensitive title substring used to locate an existing window.
- app2Hotkey: "Win+Alt+G"
  $name: "Slot 2: Hotkey"
  $description: Shortcut for Slot 2. Leave empty to disable slot.
- app2Target: "https://gemini.google.com"
  $name: "Slot 2: Target executable or URL"
  $description: Executable name, full path, or URL to open when no matching window exists.
- app2Args: ""
  $name: "Slot 2: Launch arguments"
  $description: Optional command-line arguments passed when launching Slot 2.
- app2MatchExe: ""
  $name: "Slot 2: Match process name (.exe)"
  $description: Optional browser/PWA executable filter for Slot 2 (leave empty to match any browser).
- app2MatchTitle: "Gemini"
  $name: "Slot 2: Match window title substring"
  $description: Case-insensitive title substring used to locate an existing Gemini tab/PWA window.
- app3Hotkey: ""
  $name: "Slot 3: Hotkey"
  $description: Shortcut for Slot 3. Leave empty to disable slot.
- app3Target: ""
  $name: "Slot 3: Target executable or URL"
  $description: Executable name, full path, or URL for Slot 3.
- app3Args: ""
  $name: "Slot 3: Launch arguments"
  $description: Optional command-line arguments passed when launching Slot 3.
- app3MatchExe: ""
  $name: "Slot 3: Match process name (.exe)"
  $description: Optional process name filter for Slot 3.
- app3MatchTitle: ""
  $name: "Slot 3: Match window title substring"
  $description: Optional case-insensitive title substring for Slot 3.
- app4Hotkey: ""
  $name: "Slot 4: Hotkey"
  $description: Shortcut for Slot 4. Leave empty to disable slot.
- app4Target: ""
  $name: "Slot 4: Target executable or URL"
  $description: Executable name, full path, or URL for Slot 4.
- app4Args: ""
  $name: "Slot 4: Launch arguments"
  $description: Optional command-line arguments passed when launching Slot 4.
- app4MatchExe: ""
  $name: "Slot 4: Match process name (.exe)"
  $description: Optional process name filter for Slot 4.
- app4MatchTitle: ""
  $name: "Slot 4: Match window title substring"
  $description: Optional case-insensitive title substring for Slot 4.
- debugLogging: false
  $name: Enable diagnostic logging
  $description: Log hotkey registration mode, window matching results, and Smart Toggle transitions to Windhawk log output.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <shellapi.h>

#include <array>
#include <atomic>
#include <cstdint>
#include <cwchar>
#include <cwctype>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif

#ifndef DWM_CLOAKED_APP
#define DWM_CLOAKED_APP 0x0000001
#endif

#ifndef DWM_CLOAKED_SHELL
#define DWM_CLOAKED_SHELL 0x0000002
#endif

#ifndef DWM_CLOAKED_INHERITED
#define DWM_CLOAKED_INHERITED 0x0000004
#endif

#ifndef MOD_NOREPEAT
#define MOD_NOREPEAT 0x4000
#endif

namespace {

// -----------------------------------------------------------------------------
// RAII Handle Helper
// -----------------------------------------------------------------------------

class ScopedHandle {
   public:
    ScopedHandle() noexcept = default;
    explicit ScopedHandle(HANDLE handle) noexcept : handle_(handle) {}
    ~ScopedHandle() noexcept { Reset(); }

    ScopedHandle(const ScopedHandle&) = delete;
    ScopedHandle& operator=(const ScopedHandle&) = delete;

    ScopedHandle(ScopedHandle&& other) noexcept : handle_(other.handle_) {
        other.handle_ = nullptr;
    }

    ScopedHandle& operator=(ScopedHandle&& other) noexcept {
        if (this != &other) {
            Reset();
            handle_ = other.handle_;
            other.handle_ = nullptr;
        }
        return *this;
    }

    void Reset(HANDLE newHandle = nullptr) noexcept {
        if (handle_ && handle_ != INVALID_HANDLE_VALUE) {
            CloseHandle(handle_);
        }
        handle_ = newHandle;
    }

    HANDLE Get() const noexcept { return handle_; }
    explicit operator bool() const noexcept {
        return handle_ != nullptr && handle_ != INVALID_HANDLE_VALUE;
    }

   private:
    HANDLE handle_ = nullptr;
};

// -----------------------------------------------------------------------------
// Constants, Messages & Data Structures
// -----------------------------------------------------------------------------

constexpr size_t kSlotCount = 4;
constexpr int kSlotHotkeyIdBase = 200;
constexpr wchar_t kLauncherWndClassName[] = L"Windhawk_HyprAppLauncher_MsgWnd";

constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 1;
constexpr UINT WM_APP_TRIGGER_SLOT = WM_APP + 2;
constexpr UINT WM_APP_SHUTDOWN = WM_APP + 3;

struct AppSlotConfig {
    std::wstring hotkey;
    std::wstring target;
    std::wstring args;
    std::wstring matchExe;
    std::wstring matchTitle;
    std::wstring effectiveMatchExeLower;
    std::wstring matchTitleLower;
};

struct LauncherSettings {
    bool minimizeOnRefocus = true;
    bool debugLogging = false;
    std::array<AppSlotConfig, kSlotCount> slots;
};

struct ParsedHotkey {
    UINT modifiers = 0;
    UINT vk = 0;
    bool valid = false;
};

struct ShellInterceptEntry {
    UINT modifiers = 0;
    UINT vk = 0;
    size_t slotIdx = 0;
};

// Shared settings bridge (Windhawk control thread -> launcher worker thread)
std::mutex g_settingsMutex;
LauncherSettings g_sharedSettings;

// Shell DispatchMessageW fallback intercept table (protected by mutex only when active)
std::mutex g_interceptsMutex;
std::vector<ShellInterceptEntry> g_shellIntercepts;

// Lock-free atomics for DispatchMessageW_Hook fast-path and shutdown
std::atomic<bool> g_hasShellIntercepts{false};
std::atomic<bool> g_shuttingDown{false};
std::atomic<bool> g_debugLogging{false};
std::atomic<HWND> g_launcherMsgHwnd{nullptr};

// Worker thread lifecycle handles
HANDLE g_launcherThread = nullptr;
HANDLE g_launcherReadyEvent = nullptr;
std::atomic<bool> g_launcherInitOk{false};

using DispatchMessageW_t = LRESULT(WINAPI*)(const MSG* lpMsg);
DispatchMessageW_t DispatchMessageW_Original = nullptr;

// -----------------------------------------------------------------------------
// String, Parsing & Path Resolution Utilities
// -----------------------------------------------------------------------------

std::wstring TrimWhitespace(std::wstring_view input) {
    size_t start = 0;
    while (start < input.size() && std::iswspace(input[start])) {
        ++start;
    }
    size_t end = input.size();
    while (end > start && std::iswspace(input[end - 1])) {
        --end;
    }
    return std::wstring(input.substr(start, end - start));
}

std::wstring ToLowerCopy(std::wstring_view input) {
    std::wstring out;
    out.reserve(input.size());
    for (wchar_t ch : input) {
        out.push_back(static_cast<wchar_t>(std::towlower(ch)));
    }
    return out;
}

bool EndsWithCaseInsensitive(std::wstring_view value, std::wstring_view suffix) {
    if (value.size() < suffix.size()) {
        return false;
    }
    const std::wstring tail = ToLowerCopy(value.substr(value.size() - suffix.size()));
    return tail == ToLowerCopy(suffix);
}

bool IsUrlTarget(std::wstring_view target) {
    return target.find(L"://") != std::wstring_view::npos;
}

std::wstring ExtractBaseFileName(std::wstring_view path) {
    size_t slashPos = path.find_last_of(L"\\/");
    std::wstring_view base = (slashPos == std::wstring_view::npos)
                                 ? path
                                 : path.substr(slashPos + 1);
    return std::wstring(base);
}

std::wstring DeduceEffectiveMatchExeLower(const std::wstring& target, const std::wstring& matchExe) {
    const std::wstring trimmedExe = TrimWhitespace(matchExe);
    if (!trimmedExe.empty()) {
        return ToLowerCopy(trimmedExe);
    }

    const std::wstring trimmedTarget = TrimWhitespace(target);
    if (!trimmedTarget.empty() && !IsUrlTarget(trimmedTarget) &&
        EndsWithCaseInsensitive(trimmedTarget, L".exe")) {
        return ToLowerCopy(ExtractBaseFileName(trimmedTarget));
    }

    return {};
}

std::wstring ExpandEnvVars(const std::wstring& input) {
    if (input.empty()) {
        return {};
    }
    DWORD required = ExpandEnvironmentStringsW(input.c_str(), nullptr, 0);
    if (required == 0) {
        return input;
    }
    std::wstring expanded(required, L'\0');
    DWORD written = ExpandEnvironmentStringsW(input.c_str(), expanded.data(), required);
    if (written == 0 || written > required) {
        return input;
    }
    if (!expanded.empty() && expanded.back() == L'\0') {
        expanded.pop_back();
    }
    return expanded;
}

bool FileExistsRegular(const std::wstring& path) {
    const DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

std::wstring ResolveLaunchTarget(const std::wstring& rawTarget) {
    const std::wstring trimmed = TrimWhitespace(rawTarget);
    if (trimmed.empty()) {
        return {};
    }

    const std::wstring expanded = ExpandEnvVars(trimmed);
    if (IsUrlTarget(expanded)) {
        return expanded;
    }

    const bool hasPathSeparator = (expanded.find_first_of(L"\\/") != std::wstring::npos);
    if (!hasPathSeparator && EndsWithCaseInsensitive(expanded, L".exe")) {
        // 1. Check standard PATH / current directory via SearchPathW
        wchar_t foundBuf[MAX_PATH] = {};
        if (SearchPathW(nullptr, expanded.c_str(), nullptr, MAX_PATH, foundBuf, nullptr) > 0) {
            return std::wstring(foundBuf);
        }

        // 2. Probe standard per-user and Program Files directories for <Stem>\<Stem>.exe
        const std::wstring stem = expanded.substr(0, expanded.size() - 4);
        const std::wstring localCandidate =
            ExpandEnvVars(L"%LOCALAPPDATA%\\Programs\\" + stem + L"\\" + expanded);
        if (FileExistsRegular(localCandidate)) {
            return localCandidate;
        }

        const std::wstring programFilesCandidate =
            ExpandEnvVars(L"%ProgramFiles%\\" + stem + L"\\" + expanded);
        if (FileExistsRegular(programFilesCandidate)) {
            return programFilesCandidate;
        }
    }

    return expanded;
}

ParsedHotkey ParseHotkeyString(const std::wstring& spec) {
    ParsedHotkey parsed{};
    const std::wstring trimmed = TrimWhitespace(spec);
    if (trimmed.empty()) {
        return parsed;
    }

    UINT mods = 0;
    UINT vk = 0;
    size_t keyTokenCount = 0;

    std::wstring_view view(trimmed);
    size_t pos = 0;
    while (pos <= view.size()) {
        size_t plus = view.find(L'+', pos);
        std::wstring_view rawTok = (plus == std::wstring_view::npos)
                                       ? view.substr(pos)
                                       : view.substr(pos, plus - pos);
        std::wstring tok = ToLowerCopy(TrimWhitespace(rawTok));
        if (!tok.empty()) {
            if (tok == L"win" || tok == L"super" || tok == L"meta") {
                mods |= MOD_WIN;
            } else if (tok == L"alt") {
                mods |= MOD_ALT;
            } else if (tok == L"ctrl" || tok == L"control") {
                mods |= MOD_CONTROL;
            } else if (tok == L"shift") {
                mods |= MOD_SHIFT;
            } else {
                ++keyTokenCount;
                if (tok.size() == 1) {
                    wchar_t c = tok[0];
                    if (c >= L'a' && c <= L'z') {
                        vk = static_cast<UINT>(L'A' + (c - L'a'));
                    } else if (c >= L'0' && c <= L'9') {
                        vk = static_cast<UINT>(c);
                    } else {
                        return ParsedHotkey{};
                    }
                } else if (tok[0] == L'f' && tok.size() <= 3) {
                    wchar_t* endPtr = nullptr;
                    unsigned long fNum = std::wcstoul(tok.c_str() + 1, &endPtr, 10);
                    if (endPtr && *endPtr == L'\0' && fNum >= 1 && fNum <= 24) {
                        vk = static_cast<UINT>(VK_F1 + (fNum - 1));
                    } else {
                        return ParsedHotkey{};
                    }
                } else if (tok == L"enter" || tok == L"return") {
                    vk = VK_RETURN;
                } else if (tok == L"esc" || tok == L"escape") {
                    vk = VK_ESCAPE;
                } else if (tok == L"space") {
                    vk = VK_SPACE;
                } else if (tok == L"tab") {
                    vk = VK_TAB;
                } else if (tok == L"backspace" || tok == L"back") {
                    vk = VK_BACK;
                } else if (tok == L"delete" || tok == L"del") {
                    vk = VK_DELETE;
                } else if (tok == L"up") {
                    vk = VK_UP;
                } else if (tok == L"down") {
                    vk = VK_DOWN;
                } else if (tok == L"left") {
                    vk = VK_LEFT;
                } else if (tok == L"right") {
                    vk = VK_RIGHT;
                } else {
                    return ParsedHotkey{};
                }
            }
        }

        if (plus == std::wstring_view::npos) {
            break;
        }
        pos = plus + 1;
    }

    if (mods == 0 || vk == 0 || keyTokenCount != 1) {
        return ParsedHotkey{};
    }

    parsed.modifiers = mods;
    parsed.vk = vk;
    parsed.valid = true;
    return parsed;
}

std::wstring GetSettingStringCopy(PCWSTR name, PCWSTR fallback) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring result = (raw != nullptr) ? std::wstring(raw) : std::wstring(fallback);
    if (raw != nullptr) {
        Wh_FreeStringSetting(raw);
    }
    return result;
}

LauncherSettings LoadSettingsFromWindhawk() {
    LauncherSettings s;
    s.minimizeOnRefocus = Wh_GetIntSetting(L"minimizeOnRefocus") != 0;
    s.debugLogging = Wh_GetIntSetting(L"debugLogging") != 0;

    constexpr struct SlotSettingNames {
        PCWSTR hotkey;
        PCWSTR target;
        PCWSTR args;
        PCWSTR matchExe;
        PCWSTR matchTitle;
    } kSlotNames[kSlotCount] = {
        {L"app1Hotkey", L"app1Target", L"app1Args", L"app1MatchExe", L"app1MatchTitle"},
        {L"app2Hotkey", L"app2Target", L"app2Args", L"app2MatchExe", L"app2MatchTitle"},
        {L"app3Hotkey", L"app3Target", L"app3Args", L"app3MatchExe", L"app3MatchTitle"},
        {L"app4Hotkey", L"app4Target", L"app4Args", L"app4MatchExe", L"app4MatchTitle"},
    };

    for (size_t i = 0; i < kSlotCount; ++i) {
        AppSlotConfig& slot = s.slots[i];
        slot.hotkey = TrimWhitespace(GetSettingStringCopy(kSlotNames[i].hotkey, L""));
        slot.target = TrimWhitespace(GetSettingStringCopy(kSlotNames[i].target, L""));
        slot.args = TrimWhitespace(GetSettingStringCopy(kSlotNames[i].args, L""));
        slot.matchExe = TrimWhitespace(GetSettingStringCopy(kSlotNames[i].matchExe, L""));
        slot.matchTitle = TrimWhitespace(GetSettingStringCopy(kSlotNames[i].matchTitle, L""));
        slot.effectiveMatchExeLower = DeduceEffectiveMatchExeLower(slot.target, slot.matchExe);
        slot.matchTitleLower = ToLowerCopy(slot.matchTitle);
    }

    g_debugLogging.store(s.debugLogging, std::memory_order_relaxed);
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_sharedSettings = s;
    }
    return s;
}

// -----------------------------------------------------------------------------
// Window Introspection, Shell Protection & UWP Process Matching
// -----------------------------------------------------------------------------

std::wstring GetWindowClassString(HWND hwnd) {
    wchar_t buf[256] = {};
    int len = GetClassNameW(hwnd, buf, static_cast<int>(std::size(buf)));
    return (len > 0) ? std::wstring(buf, static_cast<size_t>(len)) : std::wstring();
}

std::wstring GetWindowTitleString(HWND hwnd) {
    wchar_t buf[512] = {};
    int len = GetWindowTextW(hwnd, buf, static_cast<int>(std::size(buf)));
    return (len > 0) ? std::wstring(buf, static_cast<size_t>(len)) : std::wstring();
}

bool IsShellProtectedWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return true;
    }

    const std::wstring className = GetWindowClassString(hwnd);
    if (className.empty()) {
        return true;
    }

    if (className == L"Progman" ||
        className == L"WorkerW" ||
        className == L"Shell_TrayWnd" ||
        className == L"Shell_SecondaryTrayWnd" ||
        className == L"XamlExplorerHostIslandWindow" ||
        className == L"#32768") {
        return true;
    }

    if (className == L"Windows.UI.Core.CoreWindow") {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == GetCurrentProcessId()) {
            return true;
        }
    }

    return false;
}

bool QueryProcessExeBaseNameLower(DWORD pid, std::wstring* outLower) {
    if (pid == 0 || !outLower) {
        return false;
    }
    ScopedHandle hProc(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    if (!hProc) {
        return false;
    }

    wchar_t pathBuf[1024] = {};
    DWORD pathLen = static_cast<DWORD>(std::size(pathBuf));
    if (!QueryFullProcessImageNameW(hProc.Get(), 0, pathBuf, &pathLen)) {
        return false;
    }

    *outLower = ToLowerCopy(ExtractBaseFileName(std::wstring_view(pathBuf, pathLen)));
    return !outLower->empty();
}

struct UwpChildSearch {
    DWORD hostPid = 0;
    DWORD childPid = 0;
};

BOOL CALLBACK EnumUwpChildProc(HWND childHwnd, LPARAM lParam) {
    auto* search = reinterpret_cast<UwpChildSearch*>(lParam);
    wchar_t cls[64] = {};
    int len = GetClassNameW(childHwnd, cls, static_cast<int>(std::size(cls)));
    if (len > 0 && std::wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        DWORD pid = 0;
        GetWindowThreadProcessId(childHwnd, &pid);
        if (pid != 0 && pid != search->hostPid) {
            search->childPid = pid;
            return FALSE;
        }
    }
    return TRUE;
}

bool WindowMatchesExeCriteria(HWND hwnd, const std::wstring& expectedExeLower) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0) {
        return false;
    }

    std::wstring exeLower;
    if (!QueryProcessExeBaseNameLower(pid, &exeLower)) {
        return false;
    }

    if (exeLower == expectedExeLower) {
        return true;
    }

    if (exeLower == L"applicationframehost.exe") {
        UwpChildSearch uwpSearch{pid, 0};
        EnumChildWindows(hwnd, EnumUwpChildProc, reinterpret_cast<LPARAM>(&uwpSearch));
        if (uwpSearch.childPid != 0) {
            std::wstring childExeLower;
            if (QueryProcessExeBaseNameLower(uwpSearch.childPid, &childExeLower)) {
                const std::wstring compositeLower = L"applicationframehost.exe:" + childExeLower;
                if (childExeLower == expectedExeLower || compositeLower == expectedExeLower) {
                    return true;
                }
            }
        }
    }

    return false;
}

// -----------------------------------------------------------------------------
// Worker Thread State & Smart Toggle Algorithm
// -----------------------------------------------------------------------------

struct LauncherWorkerState {
    LauncherSettings settings;
    HWND hwndMsg = nullptr;
    std::array<bool, kSlotCount> registeredOnMsgWnd{};
};

LauncherWorkerState* g_workerState = nullptr;

struct FindWindowContext {
    const AppSlotConfig* slot = nullptr;
    HWND msgHwnd = nullptr;
    HWND matchedHwnd = nullptr;
};

BOOL CALLBACK EnumMatchingWindowProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<FindWindowContext*>(lParam);
    if (!ctx || !ctx->slot) {
        return FALSE;
    }

    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd) || hwnd == ctx->msgHwnd) {
        return TRUE;
    }

    if (GetAncestor(hwnd, GA_ROOT) != hwnd || GetWindow(hwnd, GW_OWNER) != nullptr) {
        return TRUE;
    }

    if (IsShellProtectedWindow(hwnd)) {
        return TRUE;
    }

    const LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    const LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((style & WS_DISABLED) != 0 ||
        (exStyle & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) != 0) {
        return TRUE;
    }

    // Filter out zero-area invisible helper windows created by Chromium/Electron apps
    if (!IsIconic(hwnd)) {
        RECT rc{};
        if (!GetWindowRect(hwnd, &rc) || (rc.right - rc.left) <= 0 || (rc.bottom - rc.top) <= 0) {
            return TRUE;
        }
    }

    // Reject suspended/phantom UWP frames (DWM_CLOAKED_APP | DWM_CLOAKED_INHERITED),
    // but explicitly accept DWM_CLOAKED_SHELL so instances on other virtual desktops are focused.
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked)))) {
        if ((cloaked & (DWM_CLOAKED_APP | DWM_CLOAKED_INHERITED)) != 0) {
            return TRUE;
        }
    }

    const AppSlotConfig& slot = *ctx->slot;

    if (!slot.matchTitleLower.empty()) {
        const std::wstring titleLower = ToLowerCopy(GetWindowTitleString(hwnd));
        if (titleLower.find(slot.matchTitleLower) == std::wstring::npos) {
            return TRUE;
        }
    }

    if (!slot.effectiveMatchExeLower.empty()) {
        if (!WindowMatchesExeCriteria(hwnd, slot.effectiveMatchExeLower)) {
            return TRUE;
        }
    }

    ctx->matchedHwnd = hwnd;
    return FALSE;  // First match in Z-order wins
}

HWND FindMatchingWindow(const LauncherWorkerState* state, const AppSlotConfig& slot) {
    if (!state) {
        return nullptr;
    }
    if (slot.effectiveMatchExeLower.empty() && slot.matchTitleLower.empty()) {
        return nullptr;
    }

    FindWindowContext ctx;
    ctx.slot = &slot;
    ctx.msgHwnd = state->hwndMsg;
    EnumWindows(EnumMatchingWindowProc, reinterpret_cast<LPARAM>(&ctx));
    return ctx.matchedHwnd;
}

void ExecuteSmartToggleForSlot(const LauncherWorkerState* state, size_t slotIdx) {
    if (!state || slotIdx >= kSlotCount) {
        return;
    }

    const AppSlotConfig& slot = state->settings.slots[slotIdx];
    const size_t slotNum = slotIdx + 1;

    HWND targetHwnd = FindMatchingWindow(state, slot);

    // State 1: No running instance found -> resolve path and launch via ShellExecuteW
    if (!targetHwnd) {
        if (slot.target.empty()) {
            if (state->settings.debugLogging) {
                Wh_Log(L"[hypr-app-launcher] Slot %llu triggered but target is empty",
                       static_cast<unsigned long long>(slotNum));
            }
            return;
        }

        const std::wstring resolvedTarget = ResolveLaunchTarget(slot.target);
        const std::wstring expandedArgs = ExpandEnvVars(slot.args);

        if (state->settings.debugLogging) {
            Wh_Log(L"[hypr-app-launcher] Slot %llu [LAUNCH]: target=\"%s\" resolved=\"%s\" args=\"%s\"",
                   static_cast<unsigned long long>(slotNum),
                   slot.target.c_str(),
                   resolvedTarget.c_str(),
                   expandedArgs.c_str());
        }

        HINSTANCE hRes = ShellExecuteW(
            nullptr,
            L"open",
            resolvedTarget.c_str(),
            expandedArgs.empty() ? nullptr : expandedArgs.c_str(),
            nullptr,
            SW_SHOWNORMAL
        );
        const INT_PTR code = reinterpret_cast<INT_PTR>(hRes);
        if (code <= 32) {
            Wh_Log(L"[hypr-app-launcher] Slot %llu ShellExecuteW failed (code=%lld) for \"%s\"",
                   static_cast<unsigned long long>(slotNum),
                   static_cast<long long>(code),
                   resolvedTarget.c_str());
        }
        return;
    }

    const HWND fgHwnd = GetForegroundWindow();

    // State 2: Instance exists and is NOT currently focused -> restore if minimized & focus
    if (fgHwnd != targetHwnd) {
        const bool wasIconic = IsIconic(targetHwnd) != FALSE;
        if (wasIconic) {
            ShowWindowAsync(targetHwnd, SW_RESTORE);
        }

        AllowSetForegroundWindow(GetCurrentProcessId());
        if (!SetForegroundWindow(targetHwnd)) {
            SwitchToThisWindow(targetHwnd, TRUE);
        }

        if (state->settings.debugLogging) {
            Wh_Log(L"[hypr-app-launcher] Slot %llu [FOCUS%s]: HWND=%p title=\"%s\"",
                   static_cast<unsigned long long>(slotNum),
                   wasIconic ? L"+RESTORE" : L"",
                   static_cast<const void*>(targetHwnd),
                   GetWindowTitleString(targetHwnd).c_str());
        }
        return;
    }

    // State 3: Instance exists and IS already focused -> minimize without closing
    if (state->settings.minimizeOnRefocus && !IsShellProtectedWindow(targetHwnd)) {
        ShowWindowAsync(targetHwnd, SW_MINIMIZE);
        if (state->settings.debugLogging) {
            Wh_Log(L"[hypr-app-launcher] Slot %llu [MINIMIZE]: HWND=%p title=\"%s\"",
                   static_cast<unsigned long long>(slotNum),
                   static_cast<const void*>(targetHwnd),
                   GetWindowTitleString(targetHwnd).c_str());
        }
    }
}

// -----------------------------------------------------------------------------
// Hybrid Hotkey Registration (RegisterHotKey + DispatchMessageW Fallback)
// -----------------------------------------------------------------------------

void UnregisterAllSlotHotkeys(LauncherWorkerState* state) {
    g_hasShellIntercepts.store(false, std::memory_order_release);
    {
        std::lock_guard<std::mutex> lock(g_interceptsMutex);
        g_shellIntercepts.clear();
    }

    if (!state || !state->hwndMsg) {
        return;
    }

    for (size_t i = 0; i < kSlotCount; ++i) {
        if (state->registeredOnMsgWnd[i]) {
            UnregisterHotKey(state->hwndMsg, kSlotHotkeyIdBase + static_cast<int>(i));
            state->registeredOnMsgWnd[i] = false;
        }
    }
}

void RegisterAllSlotHotkeys(LauncherWorkerState* state) {
    UnregisterAllSlotHotkeys(state);
    if (!state || !state->hwndMsg) {
        return;
    }

    std::vector<ShellInterceptEntry> newIntercepts;

    for (size_t i = 0; i < kSlotCount; ++i) {
        const AppSlotConfig& slot = state->settings.slots[i];
        const size_t slotNum = i + 1;
        if (slot.hotkey.empty()) {
            continue;
        }

        const ParsedHotkey parsed = ParseHotkeyString(slot.hotkey);
        if (!parsed.valid) {
            Wh_Log(L"[hypr-app-launcher] Slot %llu has invalid hotkey format: \"%s\"",
                   static_cast<unsigned long long>(slotNum),
                   slot.hotkey.c_str());
            continue;
        }

        const int hotkeyId = kSlotHotkeyIdBase + static_cast<int>(i);
        if (RegisterHotKey(state->hwndMsg, hotkeyId, parsed.modifiers | MOD_NOREPEAT, parsed.vk)) {
            state->registeredOnMsgWnd[i] = true;
            Wh_Log(L"[hypr-app-launcher] Slot %llu registered \"%s\" via RegisterHotKey on HWND_MESSAGE (target=\"%s\", matchExe=\"%s\", matchTitle=\"%s\")",
                   static_cast<unsigned long long>(slotNum),
                   slot.hotkey.c_str(),
                   slot.target.c_str(),
                   slot.effectiveMatchExeLower.c_str(),
                   slot.matchTitle.c_str());
        } else {
            const DWORD err = GetLastError();
            if (err == ERROR_HOTKEY_ALREADY_REGISTERED) {
                newIntercepts.push_back(ShellInterceptEntry{parsed.modifiers, parsed.vk, i});
                Wh_Log(L"[hypr-app-launcher] Slot %llu \"%s\" returned ERROR_HOTKEY_ALREADY_REGISTERED; enabled DispatchMessageW fallback",
                       static_cast<unsigned long long>(slotNum),
                       slot.hotkey.c_str());
            } else {
                Wh_Log(L"[hypr-app-launcher] Slot %llu failed to register \"%s\" (err=%lu)",
                       static_cast<unsigned long long>(slotNum),
                       slot.hotkey.c_str(),
                       static_cast<unsigned long>(err));
            }
        }
    }

    if (!newIntercepts.empty()) {
        {
            std::lock_guard<std::mutex> lock(g_interceptsMutex);
            g_shellIntercepts = std::move(newIntercepts);
        }
        g_hasShellIntercepts.store(true, std::memory_order_release);
    }
}

// -----------------------------------------------------------------------------
// Worker Window Procedure & Thread Entrypoint
// -----------------------------------------------------------------------------

LRESULT CALLBACK LauncherWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    LauncherWorkerState* state = g_workerState;

    switch (msg) {
        case WM_HOTKEY: {
            const int id = static_cast<int>(wParam);
            if (id >= kSlotHotkeyIdBase && id < kSlotHotkeyIdBase + static_cast<int>(kSlotCount)) {
                ExecuteSmartToggleForSlot(state, static_cast<size_t>(id - kSlotHotkeyIdBase));
            }
            return 0;
        }

        case WM_APP_TRIGGER_SLOT: {
            const size_t slotIdx = static_cast<size_t>(wParam);
            if (slotIdx < kSlotCount) {
                ExecuteSmartToggleForSlot(state, slotIdx);
            }
            return 0;
        }

        case WM_APP_RELOAD_SETTINGS:
            if (state) {
                {
                    std::lock_guard<std::mutex> lock(g_settingsMutex);
                    state->settings = g_sharedSettings;
                }
                RegisterAllSlotHotkeys(state);
                Wh_Log(L"[hypr-app-launcher] Settings reloaded (minimizeOnRefocus=%d, debug=%d)",
                       state->settings.minimizeOnRefocus ? 1 : 0,
                       state->settings.debugLogging ? 1 : 0);
            }
            return 0;

        case WM_APP_SHUTDOWN:
            if (state) {
                UnregisterAllSlotHotkeys(state);
                g_launcherMsgHwnd.store(nullptr, std::memory_order_release);
                state->hwndMsg = nullptr;
            }
            DestroyWindow(hwnd);
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

HMODULE GetSelfModuleHandle() {
    HMODULE hMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&LauncherWndProc),
        &hMod
    );
    return hMod;
}

DWORD WINAPI LauncherThreadProc(LPVOID /*lpParam*/) {
    LauncherWorkerState state;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        state.settings = g_sharedSettings;
    }
    g_workerState = &state;

    HMODULE hSelfMod = GetSelfModuleHandle();
    const std::wstring className =
        std::wstring(kLauncherWndClassName) + L"_" + std::to_wstring(GetCurrentThreadId());

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = LauncherWndProc;
    wc.hInstance = hSelfMod;
    wc.lpszClassName = className.c_str();

    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"[hypr-app-launcher] RegisterClassExW failed (err=%lu)",
               static_cast<unsigned long>(GetLastError()));
        g_workerState = nullptr;
        g_launcherInitOk.store(false, std::memory_order_release);
        if (g_launcherReadyEvent) {
            SetEvent(g_launcherReadyEvent);
        }
        return 1;
    }

    HWND hwndMsg = CreateWindowExW(
        0,
        className.c_str(),
        L"",
        0,
        0, 0, 0, 0,
        HWND_MESSAGE,
        nullptr,
        hSelfMod,
        nullptr
    );
    if (!hwndMsg) {
        Wh_Log(L"[hypr-app-launcher] CreateWindowExW(HWND_MESSAGE) failed (err=%lu)",
               static_cast<unsigned long>(GetLastError()));
        UnregisterClassW(className.c_str(), hSelfMod);
        g_workerState = nullptr;
        g_launcherInitOk.store(false, std::memory_order_release);
        if (g_launcherReadyEvent) {
            SetEvent(g_launcherReadyEvent);
        }
        return 2;
    }

    state.hwndMsg = hwndMsg;
    g_launcherMsgHwnd.store(hwndMsg, std::memory_order_release);

    RegisterAllSlotHotkeys(&state);

    Wh_Log(L"[hypr-app-launcher] Worker thread started, HWND_MESSAGE=%p created",
           static_cast<const void*>(hwndMsg));

    g_launcherInitOk.store(true, std::memory_order_release);
    if (g_launcherReadyEvent) {
        SetEvent(g_launcherReadyEvent);
    }

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    // Defensive cleanup if WM_QUIT arrived without WM_APP_SHUTDOWN
    UnregisterAllSlotHotkeys(&state);
    if (state.hwndMsg) {
        g_launcherMsgHwnd.store(nullptr, std::memory_order_release);
        DestroyWindow(state.hwndMsg);
        state.hwndMsg = nullptr;
    }

    UnregisterClassW(className.c_str(), hSelfMod);
    g_workerState = nullptr;
    return 0;
}

// -----------------------------------------------------------------------------
// DispatchMessageW Fallback Hook (Active ONLY for Shell-Reserved Slot Hotkeys)
// -----------------------------------------------------------------------------

LRESULT WINAPI DispatchMessageW_Hook(const MSG* lpMsg) {
    if (!g_hasShellIntercepts.load(std::memory_order_relaxed) || !lpMsg ||
        lpMsg->message != WM_HOTKEY) {
        return DispatchMessageW_Original(lpMsg);
    }

    const HWND workerHwnd = g_launcherMsgHwnd.load(std::memory_order_acquire);
    if (!workerHwnd || lpMsg->hwnd == workerHwnd ||
        g_shuttingDown.load(std::memory_order_acquire)) {
        return DispatchMessageW_Original(lpMsg);
    }

    const UINT modifiers = LOWORD(lpMsg->lParam) & ~MOD_NOREPEAT;
    const UINT vk = HIWORD(lpMsg->lParam);

    bool matched = false;
    size_t matchedSlotIdx = 0;
    {
        std::lock_guard<std::mutex> lock(g_interceptsMutex);
        for (const auto& entry : g_shellIntercepts) {
            if (entry.modifiers == modifiers && entry.vk == vk) {
                matched = true;
                matchedSlotIdx = entry.slotIdx;
                break;
            }
        }
    }

    if (matched) {
        if (g_debugLogging.load(std::memory_order_relaxed)) {
            Wh_Log(L"[hypr-app-launcher] Intercepted Shell WM_HOTKEY for Slot %llu (mods=0x%X, vk=0x%X)",
                   static_cast<unsigned long long>(matchedSlotIdx + 1),
                   modifiers,
                   vk);
        }
        AllowSetForegroundWindow(GetCurrentProcessId());
        PostMessageW(workerHwnd, WM_APP_TRIGGER_SLOT, static_cast<WPARAM>(matchedSlotIdx), 0);
        return 0;
    }

    return DispatchMessageW_Original(lpMsg);
}

}  // namespace

// -----------------------------------------------------------------------------
// Windhawk Mod Lifecycle Entrypoints
// -----------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"[hypr-app-launcher] Initializing (v1.0.0)");

    g_shuttingDown.store(false, std::memory_order_release);
    g_hasShellIntercepts.store(false, std::memory_order_release);
    g_launcherInitOk.store(false, std::memory_order_release);

    LoadSettingsFromWindhawk();

    if (!Wh_SetFunctionHook(
            reinterpret_cast<void*>(DispatchMessageW),
            reinterpret_cast<void*>(DispatchMessageW_Hook),
            reinterpret_cast<void**>(&DispatchMessageW_Original))) {
        Wh_Log(L"[hypr-app-launcher] Failed to hook user32.dll!DispatchMessageW");
        return FALSE;
    }

    g_launcherReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_launcherReadyEvent) {
        Wh_Log(L"[hypr-app-launcher] CreateEventW failed (err=%lu)",
               static_cast<unsigned long>(GetLastError()));
        return FALSE;
    }

    g_launcherThread = CreateThread(nullptr, 0, LauncherThreadProc, nullptr, 0, nullptr);
    if (!g_launcherThread) {
        Wh_Log(L"[hypr-app-launcher] CreateThread failed (err=%lu)",
               static_cast<unsigned long>(GetLastError()));
        CloseHandle(g_launcherReadyEvent);
        g_launcherReadyEvent = nullptr;
        return FALSE;
    }

    const DWORD readyWait = WaitForSingleObject(g_launcherReadyEvent, 5000);
    if (readyWait != WAIT_OBJECT_0 || !g_launcherInitOk.load(std::memory_order_acquire)) {
        Wh_Log(L"[hypr-app-launcher] Worker thread failed to initialize (wait=%lu)",
               static_cast<unsigned long>(readyWait));
        g_shuttingDown.store(true, std::memory_order_release);
        HWND hwndMsg = g_launcherMsgHwnd.load(std::memory_order_acquire);
        if (hwndMsg) {
            PostMessageW(hwndMsg, WM_APP_SHUTDOWN, 0, 0);
        }
        WaitForSingleObject(g_launcherThread, 3000);
        CloseHandle(g_launcherThread);
        g_launcherThread = nullptr;
        CloseHandle(g_launcherReadyEvent);
        g_launcherReadyEvent = nullptr;
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"[hypr-app-launcher] Uninitializing");

    g_shuttingDown.store(true, std::memory_order_release);
    g_hasShellIntercepts.store(false, std::memory_order_release);

    if (g_launcherThread) {
        HWND hwndMsg = g_launcherMsgHwnd.load(std::memory_order_acquire);
        if (hwndMsg) {
            PostMessageW(hwndMsg, WM_APP_SHUTDOWN, 0, 0);
        } else {
            PostThreadMessageW(GetThreadId(g_launcherThread), WM_QUIT, 0, 0);
        }

        const DWORD waitRes = WaitForSingleObject(g_launcherThread, 3000);
        CloseHandle(g_launcherThread);
        g_launcherThread = nullptr;

        if (waitRes == WAIT_OBJECT_0) {
            Wh_Log(L"[hypr-app-launcher] Worker thread exited cleanly (WAIT_OBJECT_0)");
        } else {
            Wh_Log(L"[hypr-app-launcher] Worker thread shutdown returned wait code %lu",
                   static_cast<unsigned long>(waitRes));
        }
    }

    if (g_launcherReadyEvent) {
        CloseHandle(g_launcherReadyEvent);
        g_launcherReadyEvent = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"[hypr-app-launcher] Settings changed, reloading");

    LoadSettingsFromWindhawk();

    HWND hwndMsg = g_launcherMsgHwnd.load(std::memory_order_acquire);
    if (hwndMsg && !g_shuttingDown.load(std::memory_order_acquire)) {
        PostMessageW(hwndMsg, WM_APP_RELOAD_SETTINGS, 0, 0);
    }
}
