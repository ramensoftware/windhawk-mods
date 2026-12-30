// ==WindhawkMod==
// @id              agent-manager
// @name            AgentManager
// @description     AI agent notch controller, global developer shortcuts, focused quick process killer, auto-clicker, and optional T3 Code chat sync
// @version         1.0
// @author          Parth Mohnot
// @github          https://github.com/parm2006
// @homepage        https://github.com/parm2006/AgentManager
// @include         windhawk.exe
// @compilerOptions -luser32 -lgdi32 -lshell32 -lole32 -loleaut32 -luuid
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# AgentManager

All-in-one AI agent overlay and developer workflow toolkit for Windows.

![AgentManager Relay Notch](https://raw.githubusercontent.com/parm2006/AgentManager/main/assets/relay-preview.png)

Source code, documentation, and companion releases live at
[github.com/parm2006/AgentManager](https://github.com/parm2006/AgentManager).

## Features

- **Agent Notch (Relay)**: Automatically launches and manages the primary-display
  AI agent notch overlay for **Claude Code**, **Codex**, **T3 Code**,
  **Antigravity**, **Cursor**, and **VS Code (Copilot)** — showing active
  top-level chats (subagents filtered out), live context usage, 5-hour/weekly
  rate-limit arcs, git branch/worktree badges, local dev servers, and inline
  permission/question controls (`A` allow, `D` deny, `Esc` close).
- **Win+Alt+W**: Requests a normal close of the active window (ignores desktop
  and taskbar; never force-kills).
- **Win+Alt+A**: Opens PowerShell in `%USERPROFILE%` at normal desktop user
  privileges.
- **Win+Alt+Q**: Opens the **Quick App & Process Killer** straight into
  foreground keyboard focus so you can type immediately. Only registered when
  the companion script is found.
- **Win+Alt+T**: Runs **T3 Code Chat Sync** when T3 Code and the sync launcher
  are installed. Only registered when both are detected.
- **Auto-clicker** (default `Off`): Optional 10 ms left-click auto-clicker
  (configure a shortcut such as `Win+Alt+C` in Settings to enable it). While
  active, it temporarily replaces session cursors via `SetSystemCursor` and
  restores the Windows cursor scheme via `SPI_SETCURSORS` when stopped (which
  also clears in-memory cursor changes made by other programs).

## Companion Pack Setup (for Notch, Quick Killer & T3 Sync)

Built-in hotkeys (`Win+Alt+W`, `Win+Alt+A`, and optional auto-clicker) work
out of the box with zero external files. Companion-only hotkeys (`Win+Alt+Q`
and `Win+Alt+T`) are skipped when their files (or T3 Code) are absent so no
keystrokes are swallowed.

To enable the **Agent Notch**, **Quick Killer**, and optional **T3 Code Sync**:

1. Download `AgentManager-Companion.zip` from the
   [latest GitHub Release](https://github.com/parm2006/AgentManager/releases/latest)
   and extract it to `%LOCALAPPDATA%\AgentManager` (or set a custom path in
   Settings).
2. Double-click `Setup-Hooks.cmd` once (requires Node.js on PATH) to wire hooks
   for Codex, Claude Code, Antigravity, Cursor, and VS Code.
3. Enable **AgentManager** in Windhawk (or re-save Settings after installing
   the companion pack or T3 Code so companion hotkeys register).

## Comparison with similar mods

- **Taskbar AI Usage / Taskbar AI Quota**: Display AI quota meters in the
  taskbar. AgentManager instead manages the external Relay notch overlay (live
  top-level agent sessions with subagent filtering, git branch/worktree badges,
  local dev servers, and inline permission/question prompts) alongside Quick
  Killer and optional T3 Code chat sync.
- **Keyboard Shortcut Actions**: Runs injected into `explorer.exe` for
  general-purpose shortcuts. AgentManager runs as a dedicated tool mod
  (`windhawk.exe`, without injecting into Explorer) and keeps its launcher
  shortcuts in the same editable table as companion actions.
- **WindowPilot**: Focused on window management with game protection and
  double-press confirmation. AgentManager only provides a simple `SC_CLOSE`
  binding in the same table; if you want dedicated window management, use
  WindowPilot and remove the `CLOSE_WINDOW` row here.
- **Auto-clicker**: Kept optional and set to `Off` by default so users who
  don't want it are unaffected.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enableNotch: true
  $name: Enable Agent Notch (Relay)
  $description: Automatically start the Relay agent notch overlay from the companion folder and stop it when this mod unloads.
- companionDir: "%LOCALAPPDATA%\\AgentManager"
  $name: Companion files folder
  $description: Folder where you extracted AgentManager-Companion.zip (Relay, QuickKill, t3-chat-sync). Environment variables like %LOCALAPPDATA% are supported.
- bindings:
  - - shortcut: Win+Alt+W
      $name: Shortcut
      $description: Use modifiers separated by +, followed by a letter, digit or F1-F24. Quick Killer and T3 Sync are only registered when their files (and T3 Code for T3 Sync) are found; re-save settings after installing them.
    - action: CLOSE_WINDOW
      $name: Action
      $options:
      - CLOSE_WINDOW: Close active window
      - OPEN_POWERSHELL: Open PowerShell
      - QUICK_KILLER: Open Quick App & Process Killer (focused)
      - T3_SYNC: Sync T3 Code chats (only if T3 Code is installed)
      - OPEN_TARGET: Open application, shortcut, folder or URL
    - target: ""
      $name: Target to open
      $description: Used for Open Target (or optional custom script path for Quick Killer / T3 Sync).
  - - shortcut: Win+Alt+A
    - action: OPEN_POWERSHELL
    - target: ""
  - - shortcut: Win+Alt+Q
    - action: QUICK_KILLER
    - target: ""
  - - shortcut: Win+Alt+T
    - action: T3_SYNC
    - target: ""
  $name: Keyboard shortcuts
- autoClickerShortcut: "Off"
  $name: Auto-clicker shortcut
  $description: Toggle left-clicking at the cursor every 10 ms (e.g. Win+Alt+C). Enter Off or leave empty to disable.
- powershellExecutable: powershell.exe
  $name: PowerShell executable
  $description: Used by Open PowerShell and Quick Killer. Enter powershell.exe or full path to pwsh.exe.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <shellapi.h>
#include <algorithm>
#include <atomic>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <initializer_list>
#include <string>
#include <vector>
#include <shlobj.h>
#include <exdisp.h>
#include <shldisp.h>
#include <wrl/client.h>

constexpr int kFirstHotkey = 0x5101;
constexpr int kAutoClickerHotkey = kFirstHotkey - 1;
constexpr LONG kAutoClickIntervalMs = 10;
constexpr wchar_t kAutoClickCursorActive[] = L"autoClickerCursorActive";

HANDLE g_stopEvent;
HANDLE g_readyEvent;
HANDLE g_hotkeyThread;
std::atomic<DWORD> g_hotkeyError;

bool g_relayEnabled;
std::wstring g_relayCompanionDir;
HANDLE g_relayShutdownEvent;
HANDLE g_relayThread;

enum class ActionKind {
    CloseWindow,
    OpenPowerShell,
    OpenTarget,
    QuickKiller,
    T3Sync,
};

struct KeyBinding {
    int row = 0;
    UINT modifiers = MOD_NOREPEAT;
    UINT key = 0;
    ActionKind kind = ActionKind::CloseWindow;
    std::wstring target;
    bool registered = false;
};

struct RelayWorkerContext {
    HANDLE stopEvent = nullptr;
    std::wstring companionDir;
};

std::wstring Trim(const std::wstring& input) {
    size_t left = input.find_first_not_of(L" \t\r\n");
    if (left == std::wstring::npos) return L"";
    size_t right = input.find_last_not_of(L" \t\r\n");
    return input.substr(left, right - left + 1);
}

std::wstring ExpandEnv(const std::wstring& input) {
    if (input.empty()) return L"";
    DWORD needed = ExpandEnvironmentStringsW(input.c_str(), nullptr, 0);
    if (!needed) return input;
    std::wstring out(needed, L'\0');
    DWORD written = ExpandEnvironmentStringsW(input.c_str(), out.data(), needed);
    if (!written || written > needed) return input;
    if (!out.empty() && out.back() == L'\0') out.pop_back();
    return out;
}

bool FileExists(const std::wstring& path) {
    if (path.empty()) return false;
    DWORD attr = GetFileAttributesW(path.c_str());
    return attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY);
}

bool DirExists(const std::wstring& path) {
    if (path.empty()) return false;
    DWORD attr = GetFileAttributesW(path.c_str());
    return attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY);
}

std::wstring DirName(const std::wstring& filePath) {
    size_t pos = filePath.find_last_of(L"\\/");
    return pos == std::wstring::npos ? L"" : filePath.substr(0, pos);
}

std::wstring CompanionRoot() {
    auto raw = WindhawkUtils::StringSetting::make(L"companionDir");
    std::wstring dir = ExpandEnv(Trim(raw.get()));
    while (!dir.empty() && (dir.back() == L'\\' || dir.back() == L'/')) dir.pop_back();
    return dir;
}

std::wstring PowerShellExecutable() {
    auto raw = WindhawkUtils::StringSetting::make(L"powershellExecutable");
    std::wstring exe = Trim(raw.get());
    return exe.empty() ? L"powershell.exe" : exe;
}

std::wstring FindRelayExe(const std::wstring& root) {
    if (root.empty()) return L"";
    std::wstring candidates[] = {
        root + L"\\Relay\\Relay.exe",
        root + L"\\Relay.exe",
    };
    for (auto const& c : candidates) {
        if (FileExists(c)) return c;
    }
    return L"";
}

std::wstring FindQuickKillerScript(const std::wstring& root, const std::wstring& customTarget) {
    if (!customTarget.empty()) {
        std::wstring expanded = ExpandEnv(customTarget);
        if (FileExists(expanded)) return expanded;
    }
    if (root.empty()) return L"";
    std::wstring candidates[] = {
        root + L"\\QuickKill\\kill-apps.ps1",
        root + L"\\quick-kill\\kill-apps.ps1",
        root + L"\\kill-apps.ps1",
    };
    for (auto const& c : candidates) {
        if (FileExists(c)) return c;
    }
    return L"";
}

bool IsT3CodeInstalled() {
    // Check standard T3 Code install folder for any T3 Code*.exe / t3code.exe
    std::wstring progDir = ExpandEnv(L"%LOCALAPPDATA%\\Programs\\t3code");
    if (DirExists(progDir)) {
        WIN32_FIND_DATAW fd{};
        HANDLE h = FindFirstFileW((progDir + L"\\*.exe").c_str(), &fd);
        if (h != INVALID_HANDLE_VALUE) {
            bool foundExe = false;
            do {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                    foundExe = true;
                    break;
                }
            } while (FindNextFileW(h, &fd));
            FindClose(h);
            if (foundExe) return true;
        }
    }
    // Also check T3 Code userdata database (custom T3CODE_HOME or default ~/.t3)
    std::wstring t3Home = ExpandEnv(L"%T3CODE_HOME%");
    if (!t3Home.empty() && t3Home != L"%T3CODE_HOME%" && FileExists(t3Home + L"\\userdata\\statev2.sqlite")) {
        return true;
    }
    if (FileExists(ExpandEnv(L"%USERPROFILE%\\.t3\\userdata\\statev2.sqlite"))) {
        return true;
    }
    return false;
}

std::wstring FindT3SyncLauncher(const std::wstring& root, const std::wstring& customTarget) {
    if (!customTarget.empty()) {
        std::wstring expanded = ExpandEnv(customTarget);
        if (FileExists(expanded)) return expanded;
    }
    if (root.empty()) return L"";
    std::wstring candidate = root + L"\\t3-chat-sync\\t3-sync-launch.vbs";
    return FileExists(candidate) ? candidate : L"";
}

bool ParseShortcut(std::wstring shortcut, KeyBinding& binding) {
    binding.modifiers = MOD_NOREPEAT;
    binding.key = 0;
    for (auto& ch : shortcut) ch = towupper(ch);
    size_t start = 0;
    for (;;) {
        size_t end = shortcut.find(L'+', start);
        std::wstring token = Trim(shortcut.substr(start, end - start));
        if (token.empty()) return false;
        UINT modifier = token == L"CTRL" || token == L"CONTROL" ? MOD_CONTROL :
                        token == L"SHIFT" ? MOD_SHIFT :
                        token == L"ALT" ? MOD_ALT :
                        token == L"WIN" ? MOD_WIN : 0;
        if (modifier) {
            if (binding.modifiers & modifier) return false;
            binding.modifiers |= modifier;
        } else if (!binding.key) {
            if (token.size() == 1 &&
                ((token[0] >= L'A' && token[0] <= L'Z') ||
                 (token[0] >= L'0' && token[0] <= L'9'))) binding.key = token[0];
            else if (token.size() >= 2 && token[0] == L'F') {
                wchar_t* after;
                long number = wcstol(token.c_str() + 1, &after, 10);
                if (*after || number < 1 || number > 24) return false;
                binding.key = VK_F1 + number - 1;
            } else return false;
        } else return false;
        if (end == std::wstring::npos) break;
        start = end + 1;
    }
    return binding.key && (binding.modifiers & (MOD_CONTROL | MOD_SHIFT | MOD_ALT | MOD_WIN));
}

void ReadBindings(std::vector<KeyBinding>& bindings, const std::wstring& psExe) {
    for (int i = 0; i < 64; ++i) {
        auto shortcutSetting = WindhawkUtils::StringSetting::make(L"bindings[%d].shortcut", i);
        std::wstring shortcut = Trim(shortcutSetting.get());
        if (shortcut.empty()) continue;
        KeyBinding binding;
        binding.row = i + 1;
        if (!ParseShortcut(shortcut, binding)) {
            Wh_Log(L"Invalid shortcut in row %d: %s; skipping row", i + 1, shortcut.c_str());
            continue;
        }
        auto actionSetting = WindhawkUtils::StringSetting::make(L"bindings[%d].action", i);
        auto targetSetting = WindhawkUtils::StringSetting::make(L"bindings[%d].target", i);
        std::wstring action = actionSetting.get();
        binding.target = Trim(targetSetting.get());
        if (action == L"CLOSE_WINDOW") {
            binding.kind = ActionKind::CloseWindow;
        } else if (action == L"OPEN_POWERSHELL") {
            binding.kind = ActionKind::OpenPowerShell;
            binding.target = psExe;
        } else if (action == L"QUICK_KILLER") {
            binding.kind = ActionKind::QuickKiller;
        } else if (action == L"T3_SYNC") {
            binding.kind = ActionKind::T3Sync;
        } else if (action == L"OPEN_TARGET") {
            binding.kind = ActionKind::OpenTarget;
            if (binding.target.empty()) {
                Wh_Log(L"Empty target for Open Target in row %d; skipping row", i + 1);
                continue;
            }
        } else {
            Wh_Log(L"Unknown action in row %d: %s; skipping row", i + 1, action.c_str());
            continue;
        }
        bool duplicate = false;
        for (auto const& previous : bindings) {
            if (binding.key == previous.key && binding.modifiers == previous.modifiers) {
                Wh_Log(L"Duplicate shortcut in row %d: %s; skipping row", i + 1, shortcut.c_str());
                duplicate = true;
                break;
            }
        }
        if (!duplicate) bindings.push_back(std::move(binding));
    }
}

bool RegisterAutoClickerHotkey() {
    auto raw = WindhawkUtils::StringSetting::make(L"autoClickerShortcut");
    std::wstring shortcut = Trim(raw.get());
    if (shortcut.empty() || _wcsicmp(shortcut.c_str(), L"Off") == 0) return false;
    KeyBinding binding;
    if (!ParseShortcut(shortcut, binding)) {
        Wh_Log(L"Invalid auto-clicker shortcut: %s", shortcut.c_str());
        return false;
    }
    if (!RegisterHotKey(nullptr, kAutoClickerHotkey, binding.modifiers, binding.key)) {
        Wh_Log(L"Could not register auto-clicker shortcut %s: %u", shortcut.c_str(), GetLastError());
        return false;
    }
    return true;
}

bool InsideAutoClickCursor(double x, double y) {
    const double dx = (x - 222.5) / 130.5;
    if (dx <= -1 || dx >= 1) return false;
    if (y < 172) {
        if (x >= 211 && x < 230) return false;
        const double dy = (y - 158.5) / 131;
        return dy >= 0 || dx * dx + dy * dy <= 1;
    }
    if (y < 189) return false;
    const double dy = (y - 292) / 131;
    return dy <= 0 || dx * dx + dy * dy <= 1;
}

HCURSOR CreateAutoClickCursor() {
    constexpr int size = 32;
    constexpr DWORD hotspotX = 16;
    constexpr DWORD hotspotY = 12;
    constexpr double gapCenterX = (211 + 230) / 2.0;
    constexpr double gapCenterY = (172 + 189) / 2.0;
    constexpr double unitsPerPixel = 13.5;
    constexpr unsigned samples = 4;
    constexpr unsigned sampleCount = samples * samples;
    constexpr DWORD gray = 0xA1;

    BITMAPINFO colorInfo{};
    colorInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    colorInfo.bmiHeader.biWidth = size;
    colorInfo.bmiHeader.biHeight = -size;
    colorInfo.bmiHeader.biPlanes = 1;
    colorInfo.bmiHeader.biBitCount = 32;
    colorInfo.bmiHeader.biCompression = BI_RGB;
    void* colorBits;
    HBITMAP color = CreateDIBSection(nullptr, &colorInfo, DIB_RGB_COLORS, &colorBits, nullptr, 0);
    if (!color) return nullptr;

    struct {
        BITMAPINFOHEADER header;
        RGBQUAD palette[2];
    } maskInfo{colorInfo.bmiHeader, {{0, 0, 0, 0}, {255, 255, 255, 0}}};
    maskInfo.header.biBitCount = 1;
    void* maskBits;
    HBITMAP mask = CreateDIBSection(nullptr, reinterpret_cast<BITMAPINFO*>(&maskInfo),
                                    DIB_RGB_COLORS, &maskBits, nullptr, 0);
    if (!mask) {
        DeleteObject(color);
        return nullptr;
    }

    auto* pixels = static_cast<DWORD*>(colorBits);
    auto* transparency = static_cast<BYTE*>(maskBits);
    std::memset(transparency, 0, size * size / 8);
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            unsigned covered = 0;
            for (unsigned row = 0; row < samples; ++row) {
                const double svgY = gapCenterY +
                    (y - static_cast<double>(hotspotY) + (row + 0.5) / samples - 0.5) * unitsPerPixel;
                for (unsigned col = 0; col < samples; ++col) {
                    const double svgX = gapCenterX +
                        (x - static_cast<double>(hotspotX) + (col + 0.5) / samples - 0.5) * unitsPerPixel;
                    covered += InsideAutoClickCursor(svgX, svgY);
                }
            }
            const DWORD alpha = (covered * 255 + sampleCount / 2) / sampleCount;
            const DWORD premultipliedGray = (covered * gray + sampleCount / 2) / sampleCount;
            pixels[y * size + x] = (alpha << 24) | (premultipliedGray * 0x010101);
            if (!covered) transparency[y * (size / 8) + x / 8] |= 0x80 >> (x % 8);
        }
    }

    ICONINFO info{FALSE, hotspotX, hotspotY, mask, color};
    auto cursor = reinterpret_cast<HCURSOR>(CreateIconIndirect(&info));
    DeleteObject(mask);
    DeleteObject(color);
    return cursor;
}

void RestoreAutoClickCursor() {
    if (SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0)) {
        Wh_SetIntValue(kAutoClickCursorActive, 0);
    } else {
        Wh_Log(L"Could not reload the Windows cursor scheme: %u", GetLastError());
    }
}

bool ShowAutoClickCursor() {
    HCURSOR cursor = CreateAutoClickCursor();
    if (!cursor) return false;
    Wh_SetIntValue(kAutoClickCursorActive, 1);
    for (auto role : {IDC_ARROW, IDC_IBEAM, IDC_WAIT, IDC_CROSS, IDC_UPARROW, IDC_SIZENWSE,
                      IDC_SIZENESW, IDC_SIZEWE, IDC_SIZENS, IDC_SIZEALL, IDC_NO, IDC_HAND,
                      IDC_APPSTARTING}) {
        HCURSOR copy = CopyCursor(cursor);
        if (!copy || !SetSystemCursor(copy, LOWORD(role))) {
            DestroyCursor(cursor);
            RestoreAutoClickCursor();
            return false;
        }
    }
    DestroyCursor(cursor);
    return true;
}

HANDLE StartAutoClicker() {
    HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                          TIMER_MODIFY_STATE | SYNCHRONIZE);
    if (!timer) return nullptr;
    LARGE_INTEGER due{};
    due.QuadPart = -10'000LL * kAutoClickIntervalMs;
    if (!SetWaitableTimer(timer, &due, kAutoClickIntervalMs, nullptr, nullptr, FALSE)) {
        CloseHandle(timer);
        return nullptr;
    }
    if (!ShowAutoClickCursor()) {
        CloseHandle(timer);
        return nullptr;
    }
    return timer;
}

void StopAutoClicker(HANDLE& timer) {
    if (!timer) return;
    CloseHandle(timer);
    timer = nullptr;
    RestoreAutoClickCursor();
}

bool SendAutoClick() {
    for (int key : {VK_CONTROL, VK_MENU, VK_SHIFT, VK_LWIN, VK_RWIN, VK_LBUTTON}) {
        if (GetAsyncKeyState(key) & 0x8000) return true;
    }
    INPUT clicks[2]{};
    clicks[0].type = clicks[1].type = INPUT_MOUSE;
    clicks[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    clicks[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;
    UINT inserted = SendInput(ARRAYSIZE(clicks), clicks, sizeof(INPUT));
    if (inserted == ARRAYSIZE(clicks)) return true;
    if (inserted == 1) SendInput(1, &clicks[1], sizeof(INPUT));
    return false;
}

// Launch targets through the desktop Explorer shell at normal user privilege level.
HRESULT OpenTargetFromExplorer(PCWSTR target, PCWSTR args = nullptr, PCWSTR workDir = nullptr, int showCmd = SW_SHOWNORMAL) {
    using Microsoft::WRL::ComPtr;
    HWND shellWindow = GetShellWindow();
    DWORD shellPid = 0;
    if (!shellWindow || !GetWindowThreadProcessId(shellWindow, &shellPid) || !shellPid) {
        return HRESULT_FROM_WIN32(ERROR_NOT_READY);
    }
    AllowSetForegroundWindow(shellPid);
    ComPtr<IShellWindows> windows;
    HRESULT hr = CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_LOCAL_SERVER,
                                  IID_PPV_ARGS(&windows));
    if (FAILED(hr)) return hr;
    VARIANT location{};
    location.vt = VT_I4;
    location.lVal = CSIDL_DESKTOP;
    VARIANT empty{};
    long desktopWindow = 0;
    ComPtr<IDispatch> desktop;
    hr = windows->FindWindowSW(&location, &empty, SWC_DESKTOP, &desktopWindow,
                               SWFO_NEEDDISPATCH, &desktop);
    if (FAILED(hr) || !desktop) return FAILED(hr) ? hr : E_FAIL;
    ComPtr<IServiceProvider> provider;
    if (FAILED(hr = desktop.As(&provider))) return hr;
    ComPtr<IShellBrowser> browser;
    if (FAILED(hr = provider->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&browser)))) return hr;
    ComPtr<IShellView> view;
    if (FAILED(hr = browser->QueryActiveShellView(&view))) return hr;
    ComPtr<IDispatch> viewDispatch;
    if (FAILED(hr = view->GetItemObject(SVGIO_BACKGROUND, IID_PPV_ARGS(&viewDispatch)))) return hr;
    ComPtr<IShellFolderViewDual> folder;
    if (FAILED(hr = viewDispatch.As(&folder))) return hr;
    ComPtr<IDispatch> application;
    if (FAILED(hr = folder->get_Application(&application))) return hr;
    ComPtr<IShellDispatch2> shell;
    if (FAILED(hr = application.As(&shell))) return hr;

    BSTR bPath = SysAllocString(target);
    if (!bPath) return E_OUTOFMEMORY;
    VARIANT vArgs{};
    if (args && *args) {
        vArgs.vt = VT_BSTR;
        vArgs.bstrVal = SysAllocString(args);
    }
    VARIANT vDir{};
    if (workDir && *workDir) {
        vDir.vt = VT_BSTR;
        vDir.bstrVal = SysAllocString(workDir);
    }
    VARIANT vShow{};
    vShow.vt = VT_I4;
    vShow.lVal = showCmd;
    if ((vArgs.vt == VT_BSTR && !vArgs.bstrVal) || (vDir.vt == VT_BSTR && !vDir.bstrVal)) {
        hr = E_OUTOFMEMORY;
    } else {
        hr = shell->ShellExecute(bPath, vArgs, vDir, empty, vShow);
    }
    SysFreeString(bPath);
    if (vArgs.vt == VT_BSTR) SysFreeString(vArgs.bstrVal);
    if (vDir.vt == VT_BSTR) SysFreeString(vDir.bstrVal);
    return hr;
}

bool IsRelayMutexPresent() {
    HANDLE mutex = OpenMutexW(SYNCHRONIZE, FALSE, L"Local\\ParthAgentRelay");
    if (mutex) {
        CloseHandle(mutex);
        return true;
    }
    return GetLastError() != ERROR_FILE_NOT_FOUND;
}

// Keep Explorer COM calls off the hotkey thread so sign-in delays cannot
// stall init or hotkey dispatch. Retry until Explorer is ready and launch succeeds.
DWORD WINAPI RelayWorker(void* param) {
    auto* ctx = static_cast<RelayWorkerContext*>(param);
    std::wstring exe = FindRelayExe(ctx->companionDir);
    if (exe.empty()) {
        Wh_Log(L"AgentManager: Relay.exe not found in companionDir; notch skipped.");
        CloseHandle(ctx->stopEvent);
        delete ctx;
        return 0;
    }

    // Wait briefly if a previous Relay instance is still shutting down
    // (e.g. after a mod update, quick disable/enable, or companionDir change).
    constexpr DWORD kMutexPollMs = 500;
    constexpr DWORD kMutexWaitMaxMs = 8000;
    DWORD waitedMs = 0;
    while (IsRelayMutexPresent()) {
        if (waitedMs >= kMutexWaitMaxMs) {
            Wh_Log(L"AgentManager: Relay is already running.");
            CloseHandle(ctx->stopEvent);
            delete ctx;
            return 0;
        }
        if (WaitForSingleObject(ctx->stopEvent, kMutexPollMs) != WAIT_TIMEOUT) {
            CloseHandle(ctx->stopEvent);
            delete ctx;
            return 0;
        }
        waitedMs += kMutexPollMs;
    }

    std::wstring workDir = DirName(exe);
    std::wstring eventName;
    HANDLE relayStopEvent = nullptr;
    bool comInitialized = false;
    bool launched = false;
    unsigned shellWaitCount = 0;
    unsigned launchFailures = 0;
    DWORD delay = 0;

    while (WaitForSingleObject(ctx->stopEvent, delay) == WAIT_TIMEOUT) {
        if (IsRelayMutexPresent()) {
            Wh_Log(L"AgentManager: Relay is already running.");
            break;
        }
        if (!GetShellWindow()) {
            if (shellWaitCount < 5) ++shellWaitCount;
            delay = std::min<DWORD>(10000, 2000 * shellWaitCount);
            continue;
        }
        if (!comInitialized) {
            HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
            if (FAILED(hr)) {
                Wh_Log(L"AgentManager: Relay worker COM init failed: 0x%08X", static_cast<UINT>(hr));
                break;
            }
            comInitialized = true;
        }
        if (!relayStopEvent) {
            eventName = L"Local\\Relay.AM." + std::to_wstring(GetCurrentProcessId()) +
                        L"." + std::to_wstring(GetTickCount64());
            relayStopEvent = CreateEventW(nullptr, TRUE, FALSE, eventName.c_str());
            if (!relayStopEvent) {
                Wh_Log(L"AgentManager: failed to create Relay stop event: %u", GetLastError());
                break;
            }
        }
        if (WaitForSingleObject(ctx->stopEvent, 0) != WAIT_TIMEOUT) break;
        HRESULT hr = OpenTargetFromExplorer(exe.c_str(), eventName.c_str(), workDir.c_str(), SW_SHOWNORMAL);
        if (SUCCEEDED(hr)) {
            launched = true;
            break;
        }
        Wh_Log(L"AgentManager: failed to launch Relay.exe: 0x%08X", static_cast<UINT>(hr));
        ++launchFailures;
        if (launchFailures >= 10) {
            Wh_Log(L"AgentManager: stopping Relay launch retries after %u failures.", launchFailures);
            break;
        }
        delay = std::min<DWORD>(30000, 3000 * launchFailures);
    }

    // Release COM before waiting for shutdown so no STA sits idle without a message pump.
    if (comInitialized) CoUninitialize();

    if (relayStopEvent) {
        if (launched && WaitForSingleObject(ctx->stopEvent, 0) != WAIT_OBJECT_0) {
            WaitForSingleObject(ctx->stopEvent, INFINITE);
        }
        SetEvent(relayStopEvent);
        CloseHandle(relayStopEvent);
    }
    CloseHandle(ctx->stopEvent);
    delete ctx;
    return 0;
}

void StartRelayWorker(const std::wstring& companionDir) {
    g_relayShutdownEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_relayShutdownEvent) {
        Wh_Log(L"AgentManager: failed to create Relay shutdown event: %u", GetLastError());
        return;
    }
    HANDLE workerStop = nullptr;
    if (!DuplicateHandle(GetCurrentProcess(), g_relayShutdownEvent,
                         GetCurrentProcess(), &workerStop, 0, FALSE,
                         DUPLICATE_SAME_ACCESS)) {
        Wh_Log(L"AgentManager: failed to duplicate Relay stop handle: %u", GetLastError());
        CloseHandle(g_relayShutdownEvent);
        g_relayShutdownEvent = nullptr;
        return;
    }
    auto* ctx = new RelayWorkerContext{workerStop, companionDir};
    g_relayThread = CreateThread(nullptr, 0, RelayWorker, ctx, 0, nullptr);
    if (!g_relayThread) {
        Wh_Log(L"AgentManager: Relay worker creation failed: %u", GetLastError());
        CloseHandle(workerStop);
        delete ctx;
        CloseHandle(g_relayShutdownEvent);
        g_relayShutdownEvent = nullptr;
        return;
    }
    g_relayEnabled = true;
    g_relayCompanionDir = companionDir;
}

void StopRelayWorker() {
    if (g_relayShutdownEvent) SetEvent(g_relayShutdownEvent);
    if (g_relayThread) {
        WaitForSingleObject(g_relayThread, 2000);
        CloseHandle(g_relayThread);
        g_relayThread = nullptr;
    }
    if (g_relayShutdownEvent) {
        CloseHandle(g_relayShutdownEvent);
        g_relayShutdownEvent = nullptr;
    }
    g_relayEnabled = false;
    g_relayCompanionDir.clear();
}

void LaunchQuickKiller(const std::wstring& companionDir, const std::wstring& customTarget) {
    std::wstring script = FindQuickKillerScript(companionDir, customTarget);
    if (script.empty()) {
        Wh_Log(L"AgentManager: QuickKiller script not found.");
        return;
    }
    std::wstring psExe = ExpandEnv(PowerShellExecutable());
    std::wstring args = L"-NoProfile -ExecutionPolicy Bypass -File \"" + script + L"\"";
    std::wstring workDir = DirName(script);
    HRESULT hr = OpenTargetFromExplorer(psExe.c_str(), args.c_str(), workDir.c_str(), SW_SHOWNORMAL);
    if (FAILED(hr)) Wh_Log(L"AgentManager: QuickKiller launch failed: 0x%08X", static_cast<UINT>(hr));
}

void LaunchT3Sync(const std::wstring& companionDir, const std::wstring& customTarget) {
    if (!IsT3CodeInstalled()) {
        Wh_Log(L"AgentManager: T3 Code not installed; ignoring T3 sync shortcut.");
        return;
    }
    std::wstring launcher = FindT3SyncLauncher(companionDir, customTarget);
    if (launcher.empty()) {
        Wh_Log(L"AgentManager: T3 sync launcher not found.");
        return;
    }
    std::wstring workDir = DirName(launcher);
    HRESULT hr = OpenTargetFromExplorer(launcher.c_str(), nullptr, workDir.c_str(), SW_SHOWNORMAL);
    if (FAILED(hr)) Wh_Log(L"AgentManager: T3 sync launch failed: 0x%08X", static_cast<UINT>(hr));
}

bool RequestWindowClose(HWND window) {
    if (!window || !IsWindow(window) || window == GetDesktopWindow() ||
        window == GetShellWindow()) return false;
    wchar_t className[80];
    if (!GetClassNameW(window, className, ARRAYSIZE(className))) return false;
    for (const wchar_t* excluded : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
                                    L"Progman", L"WorkerW"}) {
        if (wcscmp(className, excluded) == 0) return false;
    }
    return PostMessageW(window, WM_SYSCOMMAND, SC_CLOSE, 0) != FALSE;
}

DWORD WINAPI HotkeyThread(void*) {
    if (Wh_GetIntValue(kAutoClickCursorActive, 0)) RestoreAutoClickCursor();
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    std::vector<KeyBinding> bindings;
    std::wstring companionDir;
    bool autoClickerRegistered = false;
    bool ready = SUCCEEDED(com);
    if (!ready) {
        g_hotkeyError = static_cast<DWORD>(com);
    } else {
        companionDir = CompanionRoot();
        ReadBindings(bindings, PowerShellExecutable());
        for (size_t i = 0; i < bindings.size(); ++i) {
            auto& binding = bindings[i];
            if (binding.kind == ActionKind::QuickKiller &&
                FindQuickKillerScript(companionDir, binding.target).empty()) {
                Wh_Log(L"Skipping Quick Killer shortcut (row %d): script not found",
                       binding.row);
                continue;
            }
            if (binding.kind == ActionKind::T3Sync &&
                (!IsT3CodeInstalled() || FindT3SyncLauncher(companionDir, binding.target).empty())) {
                Wh_Log(L"Skipping T3 sync shortcut (row %d): T3 Code or launcher not found",
                       binding.row);
                continue;
            }
            if (!RegisterHotKey(nullptr, kFirstHotkey + static_cast<int>(i),
                                binding.modifiers, binding.key)) {
                Wh_Log(L"Could not register shortcut row %d: %u",
                       binding.row, GetLastError());
                continue;
            }
            binding.registered = true;
        }
        autoClickerRegistered = RegisterAutoClickerHotkey();
    }
    SetEvent(g_readyEvent);

    HANDLE clickTimer = nullptr;
    while (ready) {
        HANDLE events[] = {g_stopEvent, clickTimer};
        DWORD count = clickTimer ? ARRAYSIZE(events) : 1;
        DWORD wait = MsgWaitForMultipleObjectsEx(
            count, events, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (wait == WAIT_OBJECT_0 || wait == WAIT_FAILED) break;

        bool clickDue = clickTimer && wait == WAIT_OBJECT_0 + 1;
        MSG message;
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == WM_HOTKEY && message.wParam == kAutoClickerHotkey) {
                clickDue = false;
                if (clickTimer) {
                    StopAutoClicker(clickTimer);
                } else if (autoClickerRegistered) {
                    clickTimer = StartAutoClicker();
                }
            } else if (message.message == WM_HOTKEY && message.wParam >= kFirstHotkey &&
                       message.wParam < kFirstHotkey + bindings.size()) {
                auto const& binding = bindings[message.wParam - kFirstHotkey];
                switch (binding.kind) {
                    case ActionKind::CloseWindow:
                        RequestWindowClose(GetForegroundWindow());
                        break;
                    case ActionKind::OpenPowerShell: {
                        std::wstring expanded = ExpandEnv(binding.target);
                        std::wstring home = ExpandEnv(L"%USERPROFILE%");
                        PCWSTR workDir = DirExists(home) ? home.c_str() : nullptr;
                        HRESULT hr = OpenTargetFromExplorer(expanded.c_str(), nullptr, workDir);
                        if (FAILED(hr)) Wh_Log(L"Open PowerShell failed: 0x%08X", static_cast<UINT>(hr));
                        break;
                    }
                    case ActionKind::QuickKiller:
                        LaunchQuickKiller(companionDir, binding.target);
                        break;
                    case ActionKind::T3Sync:
                        LaunchT3Sync(companionDir, binding.target);
                        break;
                    case ActionKind::OpenTarget: {
                        std::wstring expanded = ExpandEnv(binding.target);
                        HRESULT hr = OpenTargetFromExplorer(expanded.c_str());
                        if (FAILED(hr)) Wh_Log(L"Open target failed: 0x%08X", static_cast<UINT>(hr));
                        break;
                    }
                }
            } else {
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
        }
        if (clickDue && WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT && !SendAutoClick()) {
            StopAutoClicker(clickTimer);
        }
    }

    StopAutoClicker(clickTimer);
    if (autoClickerRegistered) UnregisterHotKey(nullptr, kAutoClickerHotkey);
    for (size_t i = 0; i < bindings.size(); ++i) {
        if (bindings[i].registered) UnregisterHotKey(nullptr, kFirstHotkey + static_cast<int>(i));
    }
    if (SUCCEEDED(com)) CoUninitialize();
    return 0;
}

bool StartHotkeyThread() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent || !g_readyEvent) {
        if (g_stopEvent) CloseHandle(g_stopEvent);
        if (g_readyEvent) CloseHandle(g_readyEvent);
        g_stopEvent = g_readyEvent = nullptr;
        return false;
    }
    g_hotkeyError = ERROR_SUCCESS;
    g_hotkeyThread = CreateThread(nullptr, 0, HotkeyThread, nullptr, 0, nullptr);
    if (!g_hotkeyThread) {
        CloseHandle(g_readyEvent);
        CloseHandle(g_stopEvent);
        g_readyEvent = g_stopEvent = nullptr;
        return false;
    }
    if (WaitForSingleObject(g_readyEvent, 5000) != WAIT_OBJECT_0) {
        Wh_Log(L"AgentManager initialization timed out");
        SetEvent(g_stopEvent);
        return false;
    }
    if (g_hotkeyError != ERROR_SUCCESS) {
        Wh_Log(L"AgentManager initialization failed: %u", g_hotkeyError.load());
        return false;
    }
    return true;
}

void StopHotkeyThread() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (!g_hotkeyThread) return;
    if (WaitForSingleObject(g_hotkeyThread, 3000) != WAIT_OBJECT_0) return;
    CloseHandle(g_hotkeyThread);
    CloseHandle(g_readyEvent);
    CloseHandle(g_stopEvent);
    g_hotkeyThread = g_readyEvent = g_stopEvent = nullptr;
}

BOOL WhTool_ModInit() {
    if (!StartHotkeyThread()) return FALSE;
    if (Wh_GetIntSetting(L"enableNotch") != 0) {
        StartRelayWorker(CompanionRoot());
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    StopHotkeyThread();
    if (!g_hotkeyThread && !StartHotkeyThread()) {
        Wh_Log(L"Could not apply AgentManager settings");
    }
    bool enableNotch = Wh_GetIntSetting(L"enableNotch") != 0;
    std::wstring companionDir = CompanionRoot();
    bool workerRunning = g_relayThread && WaitForSingleObject(g_relayThread, 0) == WAIT_TIMEOUT;
    if (!enableNotch) {
        StopRelayWorker();
    } else if (!workerRunning || !g_relayEnabled ||
               _wcsicmp(companionDir.c_str(), g_relayCompanionDir.c_str()) != 0) {
        StopRelayWorker();
        StartRelayWorker(companionDir);
    }
}

void WhTool_ModUninit() {
    StopHotkeyThread();
    StopRelayWorker();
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
