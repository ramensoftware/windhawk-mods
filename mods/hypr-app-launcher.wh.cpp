// ==WindhawkMod==
// @id              hypr-app-launcher
// @name            Hyprland Smart App Launcher
// @description     Launch, focus/restore, or minimize apps and URLs with custom global shortcuts (Smart Toggle).
// @version         1.0.3
// @author          angelgcastillocode
// @github          https://github.com/angelgcastillocode
// @include         windhawk.exe
// @compilerOptions -lole32 -luser32 -lshell32 -ldwmapi -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Hyprland Smart App Launcher

Assign global keyboard shortcuts to launch, focus, or minimize your favorite applications and web apps using a 3-state **Smart Toggle** workflow.

## Smart Toggle Behavior (3 States)

Pressing a configured shortcut transitions the target app through three non-destructive states:

1. **Not running:** Opens the configured executable, path, or URL (supporting environment variables such as `%LOCALAPPDATA%` and `%ProgramW6432%`).
2. **Running in the background or minimized:** Restores the window if minimized and brings it to the foreground — including matching windows on another virtual desktop, without opening duplicate instances.
3. **Already focused:** Minimizes the window when **Minimize window when already focused** (`minimizeOnRefocus`) is enabled, keeping your session open.

## How Window Matching Works

- **Process name (`matchExe`):** Matches the executable name (for example, `Antigravity.exe` or `msedge.exe`), including UWP apps hosted inside `ApplicationFrameHost.exe`. When `matchExe` is left empty and `target` ends with `.exe`, the filename is inferred automatically.
- **Window title substring (`matchTitle`):** Case-insensitive substring matched against the window title (useful for browser tabs or PWAs such as `"Gemini"`). If both `matchExe` and `matchTitle` are set, both must match.

## Supported Shortcut Syntax

Combine one or more modifiers with a single key separated by `+`:

- **Modifiers:** `Win` (or `Super` / `Meta`), `Alt`, `Ctrl` (or `Control`), `Shift`
- **Keys:** `A`–`Z`, `0`–`9`, `F1`–`F24`, `Enter` (or `Return`), `Esc` (or `Escape`), `Space`, `Tab`, `Backspace` (or `Back`), `Delete` (or `Del`), `Up`, `Down`, `Left`, `Right`

> **Note:** Shortcuts already reserved by Windows, Explorer, or another running app (such as `Win+Q` or `Win+Alt+G` for Xbox Game Bar) cannot be registered by this mod.

## Example Shortcut Configurations

Add entries under **Shortcuts** in the mod's Settings tab:

| Hotkey | Target | Launch args | Match process | Match title |
| :--- | :--- | :--- | :--- | :--- |
| `Win+Alt+A` | `Antigravity.exe` | *(empty)* | `Antigravity.exe` | *(empty)* |
| `Win+Alt+E` | `https://gemini.google.com` | *(empty)* | *(empty)* | `Gemini` |

*(Tip: `Win+Alt+E` is shown for Gemini instead of `Win+Alt+G` because Windows assigns `Win+Alt+G` to Xbox Game Bar recording by default.)*

## How This Differs from Existing Mods

- **Compared to `Keyboard Shortcut Actions`:** `Keyboard Shortcut Actions` has an *"Open application, path or URL"* action that always starts a new launch. This mod adds **Smart Toggle** (launch if closed, restore/focus existing window including across virtual desktops, and minimize without closing when already focused) with process and window-title matching.
- **Compared to Windows taskbar `Win+1..9`:** Built-in `Win+1..9` only works for pinned taskbar items in position order; this mod works for unpinned apps, URLs/PWAs, and custom key combinations.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- minimizeOnRefocus: true
  $name: Minimize window when already focused
  $description: Minimize the matched window when pressing its shortcut while already focused (never closes the app).
- shortcuts:
  - - hotkey: ""
      $name: Hotkey
      $description: Shortcut such as Win+Alt+A or Ctrl+Shift+Space. Leave empty to skip.
    - target: ""
      $name: Target executable or URL
      $description: Executable name, full path (supports %LOCALAPPDATA% and %ProgramW6432%), or URL to open when not running.
    - args: ""
      $name: Launch arguments
      $description: Optional command-line arguments passed when launching the target.
    - matchExe: ""
      $name: Match process name (.exe)
      $description: Optional process name to match existing windows (auto-inferred when Target ends with .exe).
    - matchTitle: ""
      $name: Match window title substring
      $description: Optional case-insensitive title substring used to locate an existing window.
  $name: Shortcuts
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <objbase.h>
#include <shellapi.h>
#include <wchar.h>
#include <windhawk_utils.h>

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
// RAII Helpers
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

class ScopedComInit {
   public:
    ScopedComInit() noexcept {
        hr_ = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
        shouldUninit_ = (hr_ == S_OK || hr_ == S_FALSE);
    }

    ~ScopedComInit() noexcept {
        if (shouldUninit_) {
            CoUninitialize();
        }
    }

    ScopedComInit(const ScopedComInit&) = delete;
    ScopedComInit& operator=(const ScopedComInit&) = delete;

    bool IsReady() const noexcept {
        return hr_ == S_OK || hr_ == S_FALSE || hr_ == RPC_E_CHANGED_MODE;
    }

    HRESULT Result() const noexcept { return hr_; }

   private:
    HRESULT hr_ = E_FAIL;
    bool shouldUninit_ = false;
};

// -----------------------------------------------------------------------------
// Constants, Messages & Data Structures
// -----------------------------------------------------------------------------

constexpr size_t kMaxShortcutEntries = 100;
constexpr int kSlotHotkeyIdBase = 200;
constexpr wchar_t kLauncherWndClassName[] = L"Windhawk_HyprAppLauncher_MsgWnd";

constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 1;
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
    std::vector<AppSlotConfig> slots;
};

struct ParsedHotkey {
    UINT modifiers = 0;
    UINT vk = 0;
    bool valid = false;
};

// Shared settings bridge (Windhawk control thread -> launcher worker thread)
std::mutex g_settingsMutex;
LauncherSettings g_sharedSettings;

// Lock-free atomics for worker lifecycle
std::atomic<bool> g_shuttingDown{false};
std::atomic<HWND> g_launcherMsgHwnd{nullptr};

// Worker thread lifecycle handles
HANDLE g_launcherThread = nullptr;
HANDLE g_launcherReadyEvent = nullptr;
std::atomic<bool> g_launcherInitOk{false};

// -----------------------------------------------------------------------------
// String, Parsing & 32-bit/64-bit Path Resolution Utilities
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

bool StartsWithCaseInsensitive(std::wstring_view value, std::wstring_view prefix) {
    if (value.size() < prefix.size()) {
        return false;
    }
    return ToLowerCopy(value.substr(0, prefix.size())) == ToLowerCopy(prefix);
}

bool EndsWithCaseInsensitive(std::wstring_view value, std::wstring_view suffix) {
    if (value.size() < suffix.size()) {
        return false;
    }
    return ToLowerCopy(value.substr(value.size() - suffix.size())) == ToLowerCopy(suffix);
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

bool IsRunningUnderWow64() {
#if defined(_WIN64)
    return false;
#else
    static const bool s_isWow64 = []() {
        HMODULE hKernel32 = GetModuleHandleW(L"kernel32.dll");
        if (hKernel32) {
            using IsWow64Process2_t = BOOL(WINAPI*)(HANDLE, USHORT*, USHORT*);
            auto pIsWow64Process2 = reinterpret_cast<IsWow64Process2_t>(
                GetProcAddress(hKernel32, "IsWow64Process2"));
            if (pIsWow64Process2) {
                USHORT processMachine = IMAGE_FILE_MACHINE_UNKNOWN;
                USHORT nativeMachine = IMAGE_FILE_MACHINE_UNKNOWN;
                if (pIsWow64Process2(GetCurrentProcess(), &processMachine, &nativeMachine)) {
                    return processMachine != IMAGE_FILE_MACHINE_UNKNOWN;
                }
            }
        }
        BOOL isWow64 = FALSE;
        if (IsWow64Process(GetCurrentProcess(), &isWow64)) {
            return isWow64 != FALSE;
        }
        return false;
    }();
    return s_isWow64;
#endif
}

std::wstring RewriteSystem32ForWow64(const std::wstring& path) {
    if (!IsRunningUnderWow64() || path.empty()) {
        return path;
    }

    const std::wstring sys32Prefix = ExpandEnvVars(L"%SystemRoot%\\System32\\");
    if (StartsWithCaseInsensitive(path, sys32Prefix)) {
        const std::wstring sysnativePrefix = ExpandEnvVars(L"%SystemRoot%\\Sysnative\\");
        return sysnativePrefix + path.substr(sys32Prefix.size());
    }
    return path;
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
        // 1. Under 32-bit WOW64 (Windhawk 1.7.3), prefer native 64-bit System32 tools via Sysnative
        if (IsRunningUnderWow64()) {
            const std::wstring sysnativeCandidate =
                ExpandEnvVars(L"%SystemRoot%\\Sysnative\\" + expanded);
            if (FileExistsRegular(sysnativeCandidate)) {
                return sysnativeCandidate;
            }
        }

        // 2. Check standard PATH / current directory via SearchPathW
        wchar_t foundBuf[MAX_PATH] = {};
        if (SearchPathW(nullptr, expanded.c_str(), nullptr, MAX_PATH, foundBuf, nullptr) > 0) {
            return RewriteSystem32ForWow64(std::wstring(foundBuf));
        }

        // 3. Probe per-user and 64-bit/native Program Files directories for <Stem>\<Stem>.exe
        const std::wstring stem = expanded.substr(0, expanded.size() - 4);
        const std::wstring localCandidate =
            ExpandEnvVars(L"%LOCALAPPDATA%\\Programs\\" + stem + L"\\" + expanded);
        if (FileExistsRegular(localCandidate)) {
            return localCandidate;
        }

        const std::wstring programW6432 = ExpandEnvVars(L"%ProgramW6432%");
        if (!programW6432.empty() && programW6432 != L"%ProgramW6432%") {
            const std::wstring w6432Candidate = programW6432 + L"\\" + stem + L"\\" + expanded;
            if (FileExistsRegular(w6432Candidate)) {
                return w6432Candidate;
            }
        }

        const std::wstring programFilesCandidate =
            ExpandEnvVars(L"%ProgramFiles%\\" + stem + L"\\" + expanded);
        if (FileExistsRegular(programFilesCandidate)) {
            return programFilesCandidate;
        }
    }

    return RewriteSystem32ForWow64(expanded);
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

LauncherSettings LoadSettingsFromWindhawk() {
    using WindhawkUtils::StringSetting;

    LauncherSettings s;
    s.minimizeOnRefocus = Wh_GetIntSetting(L"minimizeOnRefocus") != 0;

    for (size_t i = 0; i < kMaxShortcutEntries; ++i) {
        const int idx = static_cast<int>(i);
        std::wstring hotkey = TrimWhitespace(StringSetting::make(L"shortcuts[%d].hotkey", idx).get());
        std::wstring target = TrimWhitespace(StringSetting::make(L"shortcuts[%d].target", idx).get());
        std::wstring args = TrimWhitespace(StringSetting::make(L"shortcuts[%d].args", idx).get());
        std::wstring matchExe = TrimWhitespace(StringSetting::make(L"shortcuts[%d].matchExe", idx).get());
        std::wstring matchTitle = TrimWhitespace(StringSetting::make(L"shortcuts[%d].matchTitle", idx).get());

        if (hotkey.empty() && target.empty() && args.empty() &&
            matchExe.empty() && matchTitle.empty()) {
            break;
        }

        AppSlotConfig slot;
        slot.hotkey = std::move(hotkey);
        slot.target = std::move(target);
        slot.args = std::move(args);
        slot.matchExe = std::move(matchExe);
        slot.matchTitle = std::move(matchTitle);
        slot.effectiveMatchExeLower = DeduceEffectiveMatchExeLower(slot.target, slot.matchExe);
        slot.matchTitleLower = ToLowerCopy(slot.matchTitle);
        s.slots.push_back(std::move(slot));
    }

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
        wchar_t pathBuf[512] = {};
        DWORD pathLen = static_cast<DWORD>(std::size(pathBuf));
        ScopedHandle hProc(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
        if (hProc && QueryFullProcessImageNameW(hProc.Get(), 0, pathBuf, &pathLen)) {
            if (ToLowerCopy(ExtractBaseFileName(std::wstring_view(pathBuf, pathLen))) == L"explorer.exe") {
                return true;
            }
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
    std::vector<int> registeredHotkeyIds;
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
    // while accepting DWM_CLOAKED_SHELL so instances on other virtual desktops are focused.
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
    if (!state || slotIdx >= state->settings.slots.size()) {
        return;
    }

    const AppSlotConfig& slot = state->settings.slots[slotIdx];
    const size_t slotNum = slotIdx + 1;

    HWND targetHwnd = FindMatchingWindow(state, slot);

    // State 1: No running instance found -> resolve path and launch via ShellExecuteW
    if (!targetHwnd) {
        if (slot.target.empty()) {
            Wh_Log(L"Shortcut %llu triggered but target is empty",
                   static_cast<unsigned long long>(slotNum));
            return;
        }

        const std::wstring resolvedTarget = ResolveLaunchTarget(slot.target);
        const std::wstring expandedArgs = ExpandEnvVars(slot.args);

        Wh_Log(L"Shortcut %llu [LAUNCH]: target=\"%s\" resolved=\"%s\" args=\"%s\"",
               static_cast<unsigned long long>(slotNum),
               slot.target.c_str(),
               resolvedTarget.c_str(),
               expandedArgs.c_str());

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
            Wh_Log(L"Shortcut %llu ShellExecuteW failed (code=%lld) for \"%s\"",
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

        Wh_Log(L"Shortcut %llu [FOCUS%s]: HWND=%p title=\"%s\"",
               static_cast<unsigned long long>(slotNum),
               wasIconic ? L"+RESTORE" : L"",
               static_cast<const void*>(targetHwnd),
               GetWindowTitleString(targetHwnd).c_str());
        return;
    }

    // State 3: Instance exists and IS already focused -> minimize without closing
    if (state->settings.minimizeOnRefocus && !IsShellProtectedWindow(targetHwnd)) {
        if (!PostMessageW(targetHwnd, WM_SYSCOMMAND, SC_MINIMIZE, 0)) {
            ShowWindowAsync(targetHwnd, SW_MINIMIZE);
        }
        Wh_Log(L"Shortcut %llu [MINIMIZE]: HWND=%p title=\"%s\"",
               static_cast<unsigned long long>(slotNum),
               static_cast<const void*>(targetHwnd),
               GetWindowTitleString(targetHwnd).c_str());
    }
}

// -----------------------------------------------------------------------------
// Hotkey Registration on Dedicated Message Window
// -----------------------------------------------------------------------------

void UnregisterAllSlotHotkeys(LauncherWorkerState* state) {
    if (!state || !state->hwndMsg) {
        return;
    }

    for (int id : state->registeredHotkeyIds) {
        UnregisterHotKey(state->hwndMsg, id);
    }
    state->registeredHotkeyIds.clear();
}

void RegisterAllSlotHotkeys(LauncherWorkerState* state) {
    UnregisterAllSlotHotkeys(state);
    if (!state || !state->hwndMsg) {
        return;
    }

    for (size_t i = 0; i < state->settings.slots.size(); ++i) {
        const AppSlotConfig& slot = state->settings.slots[i];
        const size_t slotNum = i + 1;
        if (slot.hotkey.empty()) {
            continue;
        }

        const ParsedHotkey parsed = ParseHotkeyString(slot.hotkey);
        if (!parsed.valid) {
            Wh_Log(L"Shortcut %llu has invalid hotkey format: \"%s\"",
                   static_cast<unsigned long long>(slotNum),
                   slot.hotkey.c_str());
            continue;
        }

        const int hotkeyId = kSlotHotkeyIdBase + static_cast<int>(i);
        if (RegisterHotKey(state->hwndMsg, hotkeyId, parsed.modifiers | MOD_NOREPEAT, parsed.vk)) {
            state->registeredHotkeyIds.push_back(hotkeyId);
            Wh_Log(L"Shortcut %llu registered \"%s\" (target=\"%s\", matchExe=\"%s\", matchTitle=\"%s\")",
                   static_cast<unsigned long long>(slotNum),
                   slot.hotkey.c_str(),
                   slot.target.c_str(),
                   slot.effectiveMatchExeLower.c_str(),
                   slot.matchTitle.c_str());
        } else {
            const DWORD err = GetLastError();
            if (err == ERROR_HOTKEY_ALREADY_REGISTERED) {
                Wh_Log(L"Shortcut %llu \"%s\" is already registered by Windows or another app and could not be registered",
                       static_cast<unsigned long long>(slotNum),
                       slot.hotkey.c_str());
            } else {
                Wh_Log(L"Shortcut %llu failed to register \"%s\" (err=%lu)",
                       static_cast<unsigned long long>(slotNum),
                       slot.hotkey.c_str(),
                       static_cast<unsigned long>(err));
            }
        }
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
            if (state && id >= kSlotHotkeyIdBase &&
                id < kSlotHotkeyIdBase + static_cast<int>(state->settings.slots.size())) {
                ExecuteSmartToggleForSlot(state, static_cast<size_t>(id - kSlotHotkeyIdBase));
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
                Wh_Log(L"Settings reloaded (minimizeOnRefocus=%d, shortcuts=%llu)",
                       state->settings.minimizeOnRefocus ? 1 : 0,
                       static_cast<unsigned long long>(state->settings.slots.size()));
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
    ScopedComInit comInit;
    if (!comInit.IsReady()) {
        Wh_Log(L"Worker CoInitializeEx failed: hr=0x%08X", comInit.Result());
    }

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
        Wh_Log(L"RegisterClassExW failed (err=%lu)",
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
        Wh_Log(L"CreateWindowExW(HWND_MESSAGE) failed (err=%lu)",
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

    Wh_Log(L"Worker thread started, HWND_MESSAGE=%p created",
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

}  // namespace

// -----------------------------------------------------------------------------
// Windhawk Tool Mod Lifecycle Entrypoints
// -----------------------------------------------------------------------------

BOOL WhTool_ModInit() {
    Wh_Log(L"Initializing (v1.0.3)");

    g_shuttingDown.store(false, std::memory_order_release);
    g_launcherInitOk.store(false, std::memory_order_release);

    LoadSettingsFromWindhawk();

    g_launcherReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_launcherReadyEvent) {
        Wh_Log(L"CreateEventW failed (err=%lu)",
               static_cast<unsigned long>(GetLastError()));
        return FALSE;
    }

    g_launcherThread = CreateThread(nullptr, 0, LauncherThreadProc, nullptr, 0, nullptr);
    if (!g_launcherThread) {
        Wh_Log(L"CreateThread failed (err=%lu)",
               static_cast<unsigned long>(GetLastError()));
        CloseHandle(g_launcherReadyEvent);
        g_launcherReadyEvent = nullptr;
        return FALSE;
    }

    const DWORD readyWait = WaitForSingleObject(g_launcherReadyEvent, INFINITE);
    if (readyWait != WAIT_OBJECT_0 || !g_launcherInitOk.load(std::memory_order_acquire)) {
        Wh_Log(L"Worker thread failed to initialize (wait=%lu)",
               static_cast<unsigned long>(readyWait));
        g_shuttingDown.store(true, std::memory_order_release);
        HWND hwndMsg = g_launcherMsgHwnd.load(std::memory_order_acquire);
        if (hwndMsg) {
            PostMessageW(hwndMsg, WM_APP_SHUTDOWN, 0, 0);
        }
        WaitForSingleObject(g_launcherThread, INFINITE);
        CloseHandle(g_launcherThread);
        g_launcherThread = nullptr;
        CloseHandle(g_launcherReadyEvent);
        g_launcherReadyEvent = nullptr;
        return FALSE;
    }

    return TRUE;
}

void WhTool_ModUninit() {
    Wh_Log(L"Uninitializing");

    g_shuttingDown.store(true, std::memory_order_release);

    if (g_launcherThread) {
        HWND hwndMsg = g_launcherMsgHwnd.load(std::memory_order_acquire);
        if (hwndMsg) {
            PostMessageW(hwndMsg, WM_APP_SHUTDOWN, 0, 0);
        } else {
            PostThreadMessageW(GetThreadId(g_launcherThread), WM_QUIT, 0, 0);
        }

        const DWORD waitRes = WaitForSingleObject(g_launcherThread, INFINITE);
        CloseHandle(g_launcherThread);
        g_launcherThread = nullptr;

        if (waitRes == WAIT_OBJECT_0) {
            Wh_Log(L"Worker thread exited cleanly (WAIT_OBJECT_0)");
        } else {
            Wh_Log(L"Worker thread shutdown returned wait code %lu",
                   static_cast<unsigned long>(waitRes));
        }
    }

    if (g_launcherReadyEvent) {
        CloseHandle(g_launcherReadyEvent);
        g_launcherReadyEvent = nullptr;
    }
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"Settings changed, reloading");

    LoadSettingsFromWindhawk();

    HWND hwndMsg = g_launcherMsgHwnd.load(std::memory_order_acquire);
    if (hwndMsg && !g_shuttingDown.load(std::memory_order_acquire)) {
        PostMessageW(hwndMsg, WM_APP_RELOAD_SETTINGS, 0, 0);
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
