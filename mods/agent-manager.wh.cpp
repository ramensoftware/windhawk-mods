// ==WindhawkMod==
// @id              agent-manager
// @name            AgentManager
// @description     AI agent notch controller, global developer shortcuts, focused quick process killer, auto-clicker, and optional T3 Code chat sync
// @version         1.0
// @author          Parth Mohnot
// @github          https://github.com/parm2006
// @homepage        https://github.com/parm2006/AgentManager
// @include         windhawk.exe
// @compilerOptions -luser32 -lgdi32 -lshell32 -lole32 -loleaut32 -luuid -ladvapi32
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
- **Ctrl+Shift+W**: Requests a normal close of the active window (ignores desktop
  and taskbar; never force-kills).
- **Ctrl+Alt+A**: Opens PowerShell at normal desktop user privileges.
- **Ctrl+Shift+K**: Opens the **Quick App & Process Killer** straight into
  foreground keyboard focus so you can type immediately.
- **Ctrl+Alt+T**: Runs **T3 Code Chat Sync** when T3 Code is installed (silently
  does nothing if T3 Code is not installed).
- **Ctrl+Alt+C**: Toggles a 10 ms left-click auto-clicker (set to `Off` in
  Settings to disable).

## Companion Pack Setup (for Notch, Quick Killer & T3 Sync)

Built-in hotkeys (`Ctrl+Shift+W`, `Ctrl+Alt+A`, `Ctrl+Alt+C`) work out of the
box with zero external files. To enable the **Agent Notch**, **Quick Killer**,
and optional **T3 Code Sync**:

1. Download `AgentManager-Companion.zip` from the
   [latest GitHub Release](https://github.com/parm2006/AgentManager/releases/latest)
   and extract it to `%LOCALAPPDATA%\AgentManager` (or set a custom path in
   Settings).
2. Double-click `Setup-Hooks.cmd` once (requires Node.js on PATH) to wire hooks
   for Codex, Claude Code, Antigravity, Cursor, and VS Code.
3. Enable **AgentManager** in Windhawk.

The dedicated-process helper below is from Windhawk's tool-mod implementation,
as used by lost_husky's MIT-licensed Win-X Hot Corners mod.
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
  - - shortcut: Ctrl+Shift+W
      $name: Shortcut
      $description: Use modifiers separated by +, followed by a letter, digit or F1-F24.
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
  - - shortcut: Ctrl+Alt+A
    - action: OPEN_POWERSHELL
    - target: ""
  - - shortcut: Ctrl+Shift+K
    - action: QUICK_KILLER
    - target: ""
  - - shortcut: Ctrl+Alt+T
    - action: T3_SYNC
    - target: ""
  $name: Keyboard shortcuts
- autoClickerShortcut: Ctrl+Alt+C
  $name: Auto-clicker shortcut
  $description: Toggle left-clicking at the cursor every 10 ms. Enter Off to disable the shortcut.
- powershellExecutable: powershell.exe
  $name: PowerShell executable
  $description: Used by Open PowerShell and Quick Killer. Enter powershell.exe or full path to pwsh.exe.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <atomic>
#include <cstring>
#include <initializer_list>
#include <cwchar>
#include <string>
#include <vector>
#include <cwctype>
#include <shlobj.h>
#include <exdisp.h>
#include <shldisp.h>
#include <wrl/client.h>
#include <sddl.h>

constexpr int kCloseHotkey = 0x5101;
constexpr int kFirstHotkey = kCloseHotkey;
constexpr int kAutoClickerHotkey = kFirstHotkey - 1;
constexpr LONG kAutoClickIntervalMs = 10;
constexpr wchar_t kAutoClickCursorActive[] = L"autoClickerCursorActive";

HANDLE g_stopEvent;
HANDLE g_readyEvent;
HANDLE g_hotkeyThread;
HANDLE g_relayStopEvent;
std::atomic<DWORD> g_hotkeyError;

enum class ActionKind {
    CloseWindow,
    OpenTarget,
    QuickKiller,
    T3Sync,
};

struct KeyBinding {
    UINT modifiers = MOD_NOREPEAT;
    UINT key = 0;
    ActionKind kind = ActionKind::CloseWindow;
    std::wstring target;
};

std::wstring ExpandEnv(const std::wstring& input) {
    if (input.empty()) return L"";
    DWORD needed = ExpandEnvironmentStringsW(input.c_str(), nullptr, 0);
    if (!needed) return input;
    std::wstring out(needed, L'\0');
    DWORD written = ExpandEnvironmentStringsW(input.c_str(), out.data(), needed);
    if (!written) return input;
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

std::wstring GetStringSettingSafe(PCWSTR name, PCWSTR fallback) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring val = (raw && *raw) ? raw : fallback;
    Wh_FreeStringSetting(raw);
    return val;
}

std::wstring CompanionRoot() {
    std::wstring dir = ExpandEnv(GetStringSettingSafe(L"companionDir", L"%LOCALAPPDATA%\\AgentManager"));
    while (!dir.empty() && (dir.back() == L'\\' || dir.back() == L'/')) dir.pop_back();
    return dir;
}

std::wstring FindRelayExe() {
    std::wstring root = CompanionRoot();
    std::wstring candidates[] = {
        root + L"\\Relay\\Relay.exe",
        root + L"\\Relay.exe",
        ExpandEnv(L"%LOCALAPPDATA%\\AgentRelay\\Relay.exe"),
    };
    for (auto const& c : candidates) {
        if (FileExists(c)) return c;
    }
    return L"";
}

std::wstring FindQuickKillerScript(const std::wstring& customTarget) {
    if (!customTarget.empty()) {
        std::wstring expanded = ExpandEnv(customTarget);
        if (FileExists(expanded)) return expanded;
    }
    std::wstring root = CompanionRoot();
    std::wstring candidates[] = {
        root + L"\\QuickKill\\kill-apps.ps1",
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

std::wstring FindT3SyncLauncher(const std::wstring& customTarget) {
    if (!customTarget.empty()) {
        std::wstring expanded = ExpandEnv(customTarget);
        if (FileExists(expanded)) return expanded;
    }
    std::wstring root = CompanionRoot();
    std::wstring candidates[] = {
        root + L"\\t3-chat-sync\\t3-sync-launch.vbs",
        ExpandEnv(L"%ProgramData%\\Windhawk\\t3-chat-sync\\t3-sync-launch.vbs"),
    };
    for (auto const& c : candidates) {
        if (FileExists(c)) return c;
    }
    return L"";
}

bool ParseShortcut(std::wstring shortcut, KeyBinding& binding) {
    binding.modifiers = MOD_NOREPEAT;
    binding.key = 0;
    for (auto& ch : shortcut) ch = towupper(ch);
    size_t start = 0;
    for (;;) {
        size_t end = shortcut.find(L'+', start);
        std::wstring token = shortcut.substr(start, end - start);
        size_t left = token.find_first_not_of(L" \t");
        if (left == std::wstring::npos) return false;
        token = token.substr(left, token.find_last_not_of(L" \t") - left + 1);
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

std::wstring BindingSetting(PCWSTR format, int index) {
    PCWSTR raw = Wh_GetStringSetting(format, index);
    std::wstring result = raw ? raw : L"";
    Wh_FreeStringSetting(raw);
    return result;
}

bool ReadBindings(std::vector<KeyBinding>& bindings) {
    std::wstring psExe = GetStringSettingSafe(L"powershellExecutable", L"powershell.exe");
    for (int i = 0; i < 64; ++i) {
        auto shortcut = BindingSetting(L"bindings[%d].shortcut", i);
        if (shortcut.empty()) break;
        KeyBinding binding;
        if (!ParseShortcut(shortcut, binding)) {
            Wh_Log(L"Invalid shortcut in row %d: %s", i + 1, shortcut.c_str());
            return false;
        }
        auto action = BindingSetting(L"bindings[%d].action", i);
        binding.target = BindingSetting(L"bindings[%d].target", i);
        if (action == L"CLOSE_WINDOW") {
            binding.kind = ActionKind::CloseWindow;
        } else if (action == L"OPEN_POWERSHELL") {
            binding.kind = ActionKind::OpenTarget;
            binding.target = psExe;
        } else if (action == L"QUICK_KILLER") {
            binding.kind = ActionKind::QuickKiller;
        } else if (action == L"T3_SYNC") {
            binding.kind = ActionKind::T3Sync;
        } else if (action == L"OPEN_TARGET") {
            binding.kind = ActionKind::OpenTarget;
            if (binding.target.empty()) return false;
        } else {
            return false;
        }
        for (auto const& previous : bindings) {
            if (binding.key == previous.key && binding.modifiers == previous.modifiers) {
                Wh_Log(L"Duplicate shortcut in row %d", i + 1);
                return false;
            }
        }
        bindings.push_back(std::move(binding));
    }
    // Fallback to built-in defaults if Settings subkey has not been populated yet.
    if (bindings.empty()) {
        struct Def { PCWSTR sc; ActionKind kind; std::wstring target; };
        Def defs[] = {
            {L"Ctrl+Shift+W", ActionKind::CloseWindow, L""},
            {L"Ctrl+Alt+A",   ActionKind::OpenTarget,  psExe},
            {L"Ctrl+Shift+K", ActionKind::QuickKiller, L""},
            {L"Ctrl+Alt+T",   ActionKind::T3Sync,      L""},
        };
        for (auto& d : defs) {
            KeyBinding b;
            if (ParseShortcut(d.sc, b)) {
                b.kind = d.kind;
                b.target = std::move(d.target);
                bindings.push_back(std::move(b));
            }
        }
    }
    return !bindings.empty();
}

bool RegisterAutoClickerHotkey() {
    std::wstring shortcut = GetStringSettingSafe(L"autoClickerShortcut", L"Ctrl+Alt+C");
    if (_wcsicmp(shortcut.c_str(), L"Off") == 0) return false;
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
    AllowSetForegroundWindow(ASFW_ANY);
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
    hr = shell->ShellExecute(bPath, vArgs, vDir, empty, vShow);
    SysFreeString(bPath);
    if (vArgs.vt == VT_BSTR) SysFreeString(vArgs.bstrVal);
    if (vDir.vt == VT_BSTR) SysFreeString(vDir.bstrVal);
    return hr;
}

void StartRelayNotch() {
    // Default to enabled when setting has not been explicitly turned off (only 0 when user disables it).
    PCWSTR rawNotch = Wh_GetStringSetting(L"companionDir");
    bool hasSettings = rawNotch && *rawNotch;
    Wh_FreeStringSetting(rawNotch);
    if (hasSettings && !Wh_GetIntSetting(L"enableNotch")) return;
    std::wstring exe = FindRelayExe();
    if (exe.empty()) {
        Wh_Log(L"AgentManager: Relay.exe not found in companionDir; notch skipped.");
        return;
    }
    std::wstring evName = L"Local\\Relay.AM." + std::to_wstring(GetCurrentProcessId()) + L"." + std::to_wstring(GetTickCount64());
    SECURITY_ATTRIBUTES sa{};
    sa.nLength = sizeof(sa);
    PSECURITY_DESCRIPTOR sd = nullptr;
    if (ConvertStringSecurityDescriptorToSecurityDescriptorW(L"D:(A;;0x00100002;;;WD)", SDDL_REVISION_1, &sd, nullptr)) {
        sa.lpSecurityDescriptor = sd;
    }
    g_relayStopEvent = CreateEventW(sd ? &sa : nullptr, TRUE, FALSE, evName.c_str());
    if (sd) LocalFree(sd);
    std::wstring workDir = DirName(exe);
    HRESULT hr = OpenTargetFromExplorer(exe.c_str(), evName.c_str(), workDir.c_str(), SW_SHOWNORMAL);
    if (FAILED(hr)) {
        Wh_Log(L"AgentManager: failed to launch Relay.exe: 0x%08X", static_cast<UINT>(hr));
        if (g_relayStopEvent) { CloseHandle(g_relayStopEvent); g_relayStopEvent = nullptr; }
    }
}

void StopRelayNotch() {
    if (g_relayStopEvent) {
        SetEvent(g_relayStopEvent);
        CloseHandle(g_relayStopEvent);
        g_relayStopEvent = nullptr;
    }
}

void LaunchQuickKiller(const std::wstring& customTarget) {
    std::wstring script = FindQuickKillerScript(customTarget);
    if (script.empty()) {
        Wh_Log(L"AgentManager: QuickKiller script not found in companionDir.");
        return;
    }
    std::wstring psExe = ExpandEnv(GetStringSettingSafe(L"powershellExecutable", L"powershell.exe"));
    std::wstring args = L"-NoProfile -ExecutionPolicy Bypass -File \"" + script + L"\"";
    std::wstring workDir = DirName(script);
    HRESULT hr = OpenTargetFromExplorer(psExe.c_str(), args.c_str(), workDir.c_str(), SW_SHOWNORMAL);
    if (FAILED(hr)) Wh_Log(L"AgentManager: QuickKiller launch failed: 0x%08X", static_cast<UINT>(hr));
}

void LaunchT3Sync(const std::wstring& customTarget) {
    // Strictly do nothing (no error, no spinning wheel) if T3 Code is not installed.
    if (!IsT3CodeInstalled()) {
        Wh_Log(L"AgentManager: T3 Code not installed; ignoring Ctrl+Alt+T.");
        return;
    }
    std::wstring launcher = FindT3SyncLauncher(customTarget);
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
    size_t registered = 0;
    if (FAILED(com)) g_hotkeyError = com;
    else if (!ReadBindings(bindings)) g_hotkeyError = ERROR_INVALID_DATA;
    else {
        for (size_t i = 0; i < bindings.size(); ++i) {
            if (!RegisterHotKey(nullptr, kFirstHotkey + static_cast<int>(i),
                                bindings[i].modifiers, bindings[i].key)) {
                DWORD err = GetLastError();
                if (g_hotkeyError == ERROR_SUCCESS) g_hotkeyError = err;
                Wh_Log(L"Could not register shortcut row %u: %u", static_cast<UINT>(i + 1), err);
                continue;
            }
            ++registered;
        }
    }
    bool ready = SUCCEEDED(com);
    bool autoClickerRegistered = ready && RegisterAutoClickerHotkey();
    if (ready) StartRelayNotch();
    HANDLE clickTimer = nullptr;
    Wh_SetIntValue(L"lastError", static_cast<int>(g_hotkeyError.load()));
    Wh_SetIntValue(L"registered", ready ? 1 : 0);
    Wh_SetIntValue(L"bindingCount", static_cast<int>(registered));
    if (ready) g_hotkeyError = ERROR_SUCCESS;
    Wh_SetIntValue(L"processId", static_cast<int>(GetCurrentProcessId()));
    SetEvent(g_readyEvent);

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
                    case ActionKind::QuickKiller:
                        LaunchQuickKiller(binding.target);
                        break;
                    case ActionKind::T3Sync:
                        LaunchT3Sync(binding.target);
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

    StopRelayNotch();
    StopAutoClicker(clickTimer);
    if (autoClickerRegistered) UnregisterHotKey(nullptr, kAutoClickerHotkey);
    for (size_t i = 0; i < bindings.size(); ++i) UnregisterHotKey(nullptr, kFirstHotkey + static_cast<int>(i));
    Wh_SetIntValue(L"registered", 0);
    Wh_SetIntValue(L"bindingCount", 0);
    if (SUCCEEDED(com)) CoUninitialize();
    return 0;
}

BOOL WhTool_ModInit() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent || !g_readyEvent) return FALSE;
    g_hotkeyError = ERROR_SUCCESS;
    g_hotkeyThread = CreateThread(nullptr, 0, HotkeyThread, nullptr, 0, nullptr);
    if (!g_hotkeyThread) return FALSE;
    if (WaitForSingleObject(g_readyEvent, 5000) != WAIT_OBJECT_0) {
        Wh_Log(L"AgentManager initialization timed out");
        SetEvent(g_stopEvent);
        return FALSE;
    }
    if (g_hotkeyError != ERROR_SUCCESS) {
        Wh_Log(L"AgentManager hotkey registration failed: %u", g_hotkeyError.load());
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModUninit();

void WhTool_ModSettingsChanged() {
    WhTool_ModUninit();
    if (g_hotkeyThread) return;
    if (!WhTool_ModInit()) Wh_Log(L"Could not apply AgentManager settings");
}

void WhTool_ModUninit() {
    SetEvent(g_stopEvent);
    if (WaitForSingleObject(g_hotkeyThread, 3000) != WAIT_OBJECT_0) return;
    CloseHandle(g_hotkeyThread);
    CloseHandle(g_readyEvent);
    CloseHandle(g_stopEvent);
    g_hotkeyThread = g_readyEvent = g_stopEvent = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod helper (dedicated windhawk.exe process)
////////////////////////////////////////////////////////////////////////////////

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0) return FALSE;

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) return FALSE;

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
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) isCurrentToolModProcess = true;
            break;
        }
    }
    LocalFree(argv);

    if (isExcluded) return FALSE;

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex = CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex || GetLastError() == ERROR_ALREADY_EXISTS) ExitProcess(1);
        if (!WhTool_ModInit()) ExitProcess(1);

        IMAGE_DOS_HEADER* dosHeader = (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders = (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);
        void* entryPoint = (BYTE*)dosHeader + ntHeaders->OptionalHeader.AddressOfEntryPoint;
        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) return FALSE;
    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) return;
    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath, ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            return;
    }
    WCHAR commandLine[MAX_PATH + 2 + (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath, WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) kernelModule = GetModuleHandle(L"kernel32.dll");
    if (!kernelModule) return;

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES,
        WINBOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION, PHANDLE);
    auto pCreateProcessInternalW = (CreateProcessInternalW_t)GetProcAddress(kernelModule, "CreateProcessInternalW");
    if (!pCreateProcessInternalW) return;

    STARTUPINFO si{ .cb = sizeof(STARTUPINFO), .dwFlags = STARTF_FORCEOFFFEEDBACK };
    PROCESS_INFORMATION pi;
    if (pCreateProcessInternalW(nullptr, currentProcessPath, commandLine, nullptr, nullptr,
                                FALSE, NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi, nullptr)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

void Wh_ModSettingsChanged() {
    if (!g_isToolModProcessLauncher) WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (!g_isToolModProcessLauncher) {
        WhTool_ModUninit();
        ExitProcess(0);
    }
}
