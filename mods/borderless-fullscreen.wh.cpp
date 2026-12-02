// ==WindhawkMod==
// @id              borderless-fullscreen
// @name            Borderless Fullscreen
// @description     Removes the window border of selected apps/games and resizes them to fill the monitor they're running on (or a fixed size)
// @version         1.3.0
// @author          TomberWolf
// @github          https://github.com/TomberWolf
// @include         windhawk.exe
// @compilerOptions -lgdi32 -ladvapi32 -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Borderless Fullscreen

Add an executable name (e.g. `game.exe`) to the target list and the app
will automatically run without a title bar / border, stretched to fill
the current resolution of whichever monitor it's running on.

Optionally, set a fixed window size instead (the window will then be
centered on that same monitor) - useful for older games with a low
native resolution.

## Finding the executable name

Instead of looking up an executable name, focus the app or game you want
and press the copy hotkey (default: `Win+Ctrl+Alt+B`). The name of its
executable is copied to the clipboard, ready to be pasted into a new
entry of the *Target Applications* list.

- A short notification near the bottom of the screen shows the copied
  name, together with a system sound. If nothing was copied, the
  notification says why: the focused window can't be used (for example
  the desktop, the taskbar, a Store app or a window whose process can't
  be identified), or the app is already in the list. The texts follow
  the Windows display language (English, German, Italian, Spanish and
  French, other languages show English). The notification may not
  appear on top of games running in exclusive fullscreen mode, the sound
  still plays.
- The hotkey can be changed in the settings. Use `Ctrl`, `Alt`, `Shift`
  and/or `Win` plus one key, joined by `+` (e.g. `Win+Ctrl+Alt+B`
  or `Ctrl+Shift+F9`). Supported keys: letters, digits, `F1` to `F24`,
  `Space`, `Tab`, `Enter`, `Backspace`, `Esc`, `Insert`, `Delete`,
  `Home`, `End`, `PageUp`, `PageDown`, the arrow keys (`Up`, `Down`,
  `Left`, `Right`), `Pause`, `ScrollLock` and `PrintScreen`. At least one
  modifier is required, except for `F13` to `F24`, `Pause` and
  `ScrollLock`, because a hotkey without modifiers takes that key away
  from every other app. Leave the field empty to disable the hotkey.

## How it works

This mod runs in a separate, dedicated process and restores the original
window style and size automatically if the app is removed from the
target list, if the mod is disabled, or if the window is closed.

## Notes
- If a target doesn't react, double-check the *exact* process name in
  Task Manager's Details tab while it's running. Some launchers start a
  child process with a different executable name than expected.
- Windows doesn't let a regular process change the windows of an app
  that runs as administrator, so such apps may not react.
- Microsoft Store (UWP) apps, such as Calculator, are recognized by the
  name of the app itself (for example `CalculatorApp.exe`), not by the
  shared host process Windows shows them in. This only works while the
  app's window is visible; minimized or suspended Store apps can't be
  identified.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- exeNames:
  - ""
  $name: Target Applications
  $description: >-
    Enter the executable file name (e.g. game.exe, no path) of each
    app/game that should run borderless. Click "+" to add more entries.
    The copy hotkey below helps you find the name.
- copyHotkey: "Win+Ctrl+Alt+B"
  $name: Copy app name hotkey
  $description: >-
    Press this shortcut while an app or game is focused to copy its
    executable name to the clipboard, then paste it into a new entry of
    the list above. Format: the modifiers Ctrl, Alt, Shift and/or Win
    plus one key, joined by "+", for example Win+Ctrl+Alt+B or
    Ctrl+Shift+F9. At least one modifier is required, except for
    F13-F24, Pause and ScrollLock. Leave empty to disable.
- windowSize:
  - customWidth: 0
    $name: Width
    $description: >-
      0 = automatically use the current width of the monitor the window
      is running on
  - customHeight: 0
    $name: Height
    $description: >-
      0 = automatically use the current height of the monitor the
      window is running on
  $name: Window Size
  $description: >-
    Leave both at 0 to automatically stretch to the full resolution of
    whichever monitor the window is running on. Set fixed values only
    if you want a smaller, centered window instead.
*/
// ==/WindhawkModSettings==

#include <dwmapi.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <atomic>
#include <cstring>
#include <cwctype>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

std::mutex g_settingsMutex;
std::vector<std::wstring> g_targetExeNames;
std::wstring g_hotkeyText;
std::atomic<int> g_customWidth{0};
std::atomic<int> g_customHeight{0};

std::vector<std::wstring> GetTargetExeNames() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_targetExeNames;
}

void GetTargetSize(int& width, int& height) {
    width = g_customWidth.load();
    height = g_customHeight.load();
}

void LoadSettings() {
    std::vector<std::wstring> exeNames;
    for (int i = 0;; i++) {
        auto value = WindhawkUtils::StringSetting::make(L"exeNames[%d]", i);
        if (!*value.get()) {
            break;
        }
        exeNames.push_back(value.get());
    }

    std::wstring hotkeyText =
        WindhawkUtils::StringSetting::make(L"copyHotkey").get();

    int customWidth = Wh_GetIntSetting(L"windowSize.customWidth");
    int customHeight = Wh_GetIntSetting(L"windowSize.customHeight");

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_targetExeNames = std::move(exeNames);
        g_hotkeyText = std::move(hotkeyText);
    }
    g_customWidth = customWidth;
    g_customHeight = customHeight;
}

// ---------------------------------------------------------------------------
// Window/process helpers
// ---------------------------------------------------------------------------

bool GetExeNameForPid(DWORD pid, std::wstring& outName) {
    HANDLE hProcess =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProcess) {
        return false;
    }

    WCHAR path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    bool ok = QueryFullProcessImageNameW(hProcess, 0, path, &size);
    CloseHandle(hProcess);
    if (!ok) {
        return false;
    }

    WCHAR* fileName = wcsrchr(path, L'\\');
    outName = fileName ? (fileName + 1) : path;
    return true;
}

// Store (UWP) apps are shown in a frame window owned by the shared host
// process ApplicationFrameHost.exe. The app itself runs in a child window of
// the class Windows.UI.Core.CoreWindow, owned by the app's own process.
constexpr WCHAR kStoreAppHostExe[] = L"ApplicationFrameHost.exe";
constexpr WCHAR kStoreAppCoreWindowClass[] = L"Windows.UI.Core.CoreWindow";
constexpr DWORD kDwmCloaked = 14;

struct StoreAppSearch {
    DWORD hostPid;
    DWORD appPid;
    bool ambiguous;
};

BOOL CALLBACK FindStoreAppChildProc(HWND hChild, LPARAM lParam) {
    auto* search = reinterpret_cast<StoreAppSearch*>(lParam);

    WCHAR className[64];
    if (!GetClassNameW(hChild, className, ARRAYSIZE(className)) ||
        wcscmp(className, kStoreAppCoreWindowClass) != 0) {
        return TRUE;
    }

    // Hidden (cloaked) windows belong to suspended apps.
    DWORD cloaked = 0;
    if (!IsWindowVisible(hChild) ||
        (SUCCEEDED(DwmGetWindowAttribute(hChild, kDwmCloaked, &cloaked,
                                         sizeof(cloaked))) &&
         cloaked)) {
        return TRUE;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hChild, &pid);
    if (!pid || pid == search->hostPid) {
        return TRUE;
    }

    if (search->appPid && search->appPid != pid) {
        search->ambiguous = true;
        return FALSE;
    }

    search->appPid = pid;
    return TRUE;
}

// Returns the process of the app shown in a Store app frame window, or 0 if
// it can't be told (for example right after the app was started, before its
// window is attached to the frame, or while the app is suspended).
DWORD FindStoreAppPid(HWND hFrame, DWORD hostPid) {
    StoreAppSearch search{hostPid, 0, false};
    EnumChildWindows(hFrame, FindStoreAppChildProc,
                     reinterpret_cast<LPARAM>(&search));
    return search.ambiguous ? 0 : search.appPid;
}

// For Store apps this is the name of the app itself (for example
// CalculatorApp.exe), not of the shared host process.
bool GetExeNameForWindow(HWND hWnd, std::wstring& outName) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == 0) {
        return false;
    }

    if (!GetExeNameForPid(pid, outName)) {
        return false;
    }

    if (_wcsicmp(outName.c_str(), kStoreAppHostExe) == 0) {
        DWORD appPid = FindStoreAppPid(hWnd, pid);
        std::wstring appName;
        if (appPid && GetExeNameForPid(appPid, appName)) {
            outName = appName;
        }
    }

    return true;
}

bool IsTargetExe(const std::wstring& exeName,
                 const std::vector<std::wstring>& targets) {
    for (const auto& target : targets) {
        if (_wcsicmp(target.c_str(), exeName.c_str()) == 0) {
            return true;
        }
    }
    return false;
}

bool IsEligibleWindow(HWND hWnd) {
    if (!IsWindow(hWnd))
        return false;
    if (!IsWindowVisible(hWnd))
        return false;
    if (GetWindowTextLengthW(hWnd) == 0)
        return false;

    LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_TOOLWINDOW)
        return false;

    RECT rc;
    if (!GetWindowRect(hWnd, &rc))
        return false;
    if ((rc.right - rc.left) < 200 || (rc.bottom - rc.top) < 150)
        return false;

    return true;
}

long WindowArea(HWND hWnd) {
    RECT rc;
    if (!GetWindowRect(hWnd, &rc))
        return 0;
    return (long)(rc.right - rc.left) * (long)(rc.bottom - rc.top);
}

struct BestWindowCtx {
    std::wstring exeName;
    HWND best = nullptr;
};

BOOL CALLBACK FindBestWindowProc(HWND hWnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<BestWindowCtx*>(lParam);

    if (!IsEligibleWindow(hWnd))
        return TRUE;

    std::wstring exeName;
    if (!GetExeNameForWindow(hWnd, exeName))
        return TRUE;
    if (_wcsicmp(exeName.c_str(), ctx->exeName.c_str()) != 0)
        return TRUE;

    if (!ctx->best || WindowArea(hWnd) > WindowArea(ctx->best)) {
        ctx->best = hWnd;
    }

    return TRUE;
}

// Among all currently visible top-level windows belonging to exeName,
// returns the largest one - used to avoid mistakenly targeting a splash
// screen or secondary tool window instead of the real main window.
HWND GetBestWindowForExe(const std::wstring& exeName) {
    BestWindowCtx ctx;
    ctx.exeName = exeName;
    EnumWindows(FindBestWindowProc, reinterpret_cast<LPARAM>(&ctx));
    return ctx.best;
}

// Returns the bounds (in physical pixels) of the monitor a window is
// currently on, regardless of this process' own DPI awareness setting.
RECT GetMonitorRectForWindow(HWND hWnd) {
    DPI_AWARENESS_CONTEXT previousContext = SetThreadDpiAwarenessContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    HMONITOR hMonitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    RECT result{0, 0, GetSystemMetrics(SM_CXSCREEN),
                GetSystemMetrics(SM_CYSCREEN)};
    if (hMonitor && GetMonitorInfo(hMonitor, &mi)) {
        result = mi.rcMonitor;
    }

    if (previousContext) {
        SetThreadDpiAwarenessContext(previousContext);
    }

    return result;
}

void ComputeTargetRect(HWND hWnd, int& x, int& y, int& width, int& height) {
    int customWidth, customHeight;
    GetTargetSize(customWidth, customHeight);

    RECT monitorRect = GetMonitorRectForWindow(hWnd);
    int monitorW = monitorRect.right - monitorRect.left;
    int monitorH = monitorRect.bottom - monitorRect.top;

    if (customWidth <= 0 || customHeight <= 0) {
        width = monitorW;
        height = monitorH;
        x = monitorRect.left;
        y = monitorRect.top;
    } else {
        width = customWidth;
        height = customHeight;
        x = monitorRect.left + (monitorW - width) / 2;
        y = monitorRect.top + (monitorH - height) / 2;
    }
}

bool IsAlreadyBorderlessAndSized(HWND hWnd,
                                 int targetWidth,
                                 int targetHeight,
                                 int targetX,
                                 int targetY) {
    LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_STYLE);
    if (style & (WS_CAPTION | WS_THICKFRAME)) {
        return false;
    }

    RECT rc;
    if (!GetWindowRect(hWnd, &rc)) {
        return false;
    }

    return rc.left == targetX && rc.top == targetY &&
           (rc.right - rc.left) == targetWidth &&
           (rc.bottom - rc.top) == targetHeight;
}

void ApplyBorderless(HWND hWnd) {
    if (IsZoomed(hWnd) || IsIconic(hWnd)) {
        ShowWindow(hWnd, SW_RESTORE);
    }

    LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);

    style &= ~(WS_CAPTION | WS_THICKFRAME);
    exStyle &= ~(WS_EX_DLGMODALFRAME | WS_EX_WINDOWEDGE | WS_EX_CLIENTEDGE |
                 WS_EX_STATICEDGE);

    SetWindowLongPtrW(hWnd, GWL_STYLE, style);
    SetWindowLongPtrW(hWnd, GWL_EXSTYLE, exStyle);

    SetWindowPos(hWnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);

    int x, y, width, height;
    ComputeTargetRect(hWnd, x, y, width, height);

    Wh_Log(L"Applying borderless to HWND %p (%dx%d at %d,%d)", hWnd, width,
           height, x, y);

    SetWindowPos(hWnd, nullptr, x, y, width, height,
                 SWP_NOZORDER | SWP_FRAMECHANGED);
}

// ---------------------------------------------------------------------------
// Tracked windows (for restoring the original state later)
// ---------------------------------------------------------------------------

struct SavedWindowState {
    LONG_PTR style;
    LONG_PTR exStyle;
    RECT rect;
};

std::mutex g_trackedWindowsMutex;
std::unordered_map<HWND, SavedWindowState> g_trackedWindows;

void RestoreWindow(HWND hWnd, const SavedWindowState& saved) {
    if (!IsWindow(hWnd)) {
        return;
    }

    Wh_Log(L"Restoring original style/size for HWND %p", hWnd);

    SetWindowLongPtrW(hWnd, GWL_STYLE, saved.style);
    SetWindowLongPtrW(hWnd, GWL_EXSTYLE, saved.exStyle);
    SetWindowPos(hWnd, nullptr, saved.rect.left, saved.rect.top,
                 saved.rect.right - saved.rect.left,
                 saved.rect.bottom - saved.rect.top,
                 SWP_NOZORDER | SWP_FRAMECHANGED);
}

void TrackAndApplyIfNeeded(HWND hWnd) {
    if (!IsWindow(hWnd))
        return;

    std::lock_guard<std::mutex> lock(g_trackedWindowsMutex);

    auto it = g_trackedWindows.find(hWnd);
    if (it == g_trackedWindows.end()) {
        SavedWindowState saved;
        saved.style = GetWindowLongPtrW(hWnd, GWL_STYLE);
        saved.exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
        if (!GetWindowRect(hWnd, &saved.rect))
            return;
        g_trackedWindows[hWnd] = saved;
        ApplyBorderless(hWnd);
        return;
    }

    int x, y, width, height;
    ComputeTargetRect(hWnd, x, y, width, height);
    if (!IsAlreadyBorderlessAndSized(hWnd, width, height, x, y)) {
        ApplyBorderless(hWnd);
    }
}

void UntrackWithoutRestoring(HWND hWnd) {
    std::lock_guard<std::mutex> lock(g_trackedWindowsMutex);
    g_trackedWindows.erase(hWnd);
}

// If a different tracked window belongs to the same exe as hWnd (e.g. a
// splash screen that has since been replaced by the real main window),
// restore and stop tracking it.
void RestoreOtherTrackedWindowsForSameExe(HWND hWnd,
                                          const std::wstring& exeName) {
    std::lock_guard<std::mutex> lock(g_trackedWindowsMutex);
    for (auto it = g_trackedWindows.begin(); it != g_trackedWindows.end();) {
        if (it->first != hWnd) {
            std::wstring trackedExe;
            if (GetExeNameForWindow(it->first, trackedExe) &&
                _wcsicmp(trackedExe.c_str(), exeName.c_str()) == 0) {
                RestoreWindow(it->first, it->second);
                it = g_trackedWindows.erase(it);
                continue;
            }
        }
        ++it;
    }
}

void RestoreAllTrackedWindows() {
    std::lock_guard<std::mutex> lock(g_trackedWindowsMutex);
    for (auto& entry : g_trackedWindows) {
        RestoreWindow(entry.first, entry.second);
    }
    g_trackedWindows.clear();
}

// ---------------------------------------------------------------------------
// Full rescan (used at startup and whenever settings change)
// ---------------------------------------------------------------------------

void RescanAllWindows() {
    auto targets = GetTargetExeNames();
    if (targets.empty()) {
        RestoreAllTrackedWindows();
        return;
    }

    std::unordered_map<HWND, bool> currentMatches;
    std::vector<HWND> bestWindows;
    for (const auto& exeName : targets) {
        if (HWND best = GetBestWindowForExe(exeName)) {
            currentMatches[best] = true;
            bestWindows.push_back(best);
        }
    }

    {
        std::lock_guard<std::mutex> lock(g_trackedWindowsMutex);
        for (auto it = g_trackedWindows.begin();
             it != g_trackedWindows.end();) {
            if (currentMatches.find(it->first) == currentMatches.end()) {
                RestoreWindow(it->first, it->second);
                it = g_trackedWindows.erase(it);
            } else {
                ++it;
            }
        }
    }

    for (HWND hWnd : bestWindows) {
        TrackAndApplyIfNeeded(hWnd);
    }
}

// ---------------------------------------------------------------------------
// Event-driven detection
// ---------------------------------------------------------------------------

std::atomic<bool> g_shuttingDown{false};

void StartSettleTimer(HWND hWnd);

// A busy app (for example a game that is still loading) may not answer
// window messages for a while, and changing its window would then block the
// thread until it does.
bool IsWindowResponsive(HWND hWnd) {
    DWORD_PTR result = 0;
    return SendMessageTimeoutW(hWnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 250,
                               &result) != 0;
}

void EvaluateSettledCandidate(HWND hWnd) {
    if (!IsWindow(hWnd))
        return;
    if (!IsEligibleWindow(hWnd))
        return;

    std::wstring exeName;
    if (!GetExeNameForWindow(hWnd, exeName))
        return;
    if (!IsTargetExe(exeName, GetTargetExeNames()))
        return;

    // Make sure this is still the best (largest) window for that exe -
    // it might have been superseded by another window in the meantime.
    if (GetBestWindowForExe(exeName) != hWnd)
        return;

    if (!IsWindowResponsive(hWnd)) {
        // Try again a bit later instead of blocking this thread.
        StartSettleTimer(hWnd);
        return;
    }

    RestoreOtherTrackedWindowsForSameExe(hWnd, exeName);
    TrackAndApplyIfNeeded(hWnd);
}

// Give a new window a moment to settle before touching it - acting on it
// immediately after creation can interfere with the app's own startup
// routine. The wait is a one-shot timer on the event thread.
constexpr UINT kSettleDelayMs = 1000;

// Windows waiting for the settle delay (timer id -> window). Only touched
// by the event thread.
std::unordered_map<UINT_PTR, HWND> g_settleTimers;

void CALLBACK SettleTimerProc(HWND, UINT, UINT_PTR timerId, DWORD) {
    KillTimer(nullptr, timerId);

    auto it = g_settleTimers.find(timerId);
    if (it == g_settleTimers.end())
        return;

    HWND hWnd = it->second;
    g_settleTimers.erase(it);

    if (!g_shuttingDown.load()) {
        EvaluateSettledCandidate(hWnd);
    }
}

void StartSettleTimer(HWND hWnd) {
    for (const auto& entry : g_settleTimers) {
        if (entry.second == hWnd)
            return;  // Already waiting.
    }

    UINT_PTR timerId = SetTimer(nullptr, 0, kSettleDelayMs, SettleTimerProc);
    if (timerId) {
        g_settleTimers[timerId] = hWnd;
    }
}

void CancelAllSettleTimers() {
    for (const auto& entry : g_settleTimers) {
        KillTimer(nullptr, entry.first);
    }
    g_settleTimers.clear();
}

void OnCandidateWindowEvent(HWND hWnd) {
    if (g_shuttingDown.load() || !hWnd)
        return;

    bool alreadyTracked;
    {
        std::lock_guard<std::mutex> lock(g_trackedWindowsMutex);
        alreadyTracked = g_trackedWindows.find(hWnd) != g_trackedWindows.end();
    }

    if (alreadyTracked) {
        // Already handled before - just make sure it's still in the
        // desired state (the app may have reset its own window style).
        TrackAndApplyIfNeeded(hWnd);
        return;
    }

    if (!IsEligibleWindow(hWnd))
        return;

    std::wstring exeName;
    if (!GetExeNameForWindow(hWnd, exeName))
        return;
    if (!IsTargetExe(exeName, GetTargetExeNames()))
        return;

    StartSettleTimer(hWnd);
}

void CALLBACK WinEventProc(HWINEVENTHOOK,
                           DWORD event,
                           HWND hwnd,
                           LONG idObject,
                           LONG idChild,
                           DWORD,
                           DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd) {
        return;
    }

    if (event == EVENT_OBJECT_DESTROY) {
        UntrackWithoutRestoring(hwnd);
        return;
    }

    OnCandidateWindowEvent(hwnd);
}

// ---------------------------------------------------------------------------
// Copy hotkey
// ---------------------------------------------------------------------------

constexpr int kCopyHotkeyId = 1;
constexpr UINT WM_APP_SETTINGS_CHANGED = WM_APP + 1;

// Only touched by the event thread (RegisterHotKey is bound to the thread).
bool g_hotkeyRegistered = false;

std::wstring TrimAndLower(const std::wstring& text) {
    size_t begin = text.find_first_not_of(L" \t");
    if (begin == std::wstring::npos)
        return L"";
    size_t end = text.find_last_not_of(L" \t");

    std::wstring result = text.substr(begin, end - begin + 1);
    for (auto& c : result) {
        c = (WCHAR)towlower(c);
    }
    return result;
}

// |name| must already be trimmed and lower-case. Returns 0 if unknown.
UINT VirtualKeyFromName(const std::wstring& name) {
    if (name.size() == 1) {
        WCHAR c = name[0];
        if (c >= L'a' && c <= L'z')
            return (UINT)(c - L'a' + L'A');
        if (c >= L'0' && c <= L'9')
            return (UINT)c;
        return 0;
    }

    if (name[0] == L'f' && name.size() <= 3) {
        int number = 0;
        bool allDigits = true;
        for (size_t i = 1; i < name.size(); i++) {
            if (name[i] < L'0' || name[i] > L'9') {
                allDigits = false;
                break;
            }
            number = number * 10 + (name[i] - L'0');
        }
        if (allDigits && number >= 1 && number <= 24) {
            return VK_F1 + (UINT)(number - 1);
        }
    }

    static const struct {
        const WCHAR* name;
        UINT vk;
    } kNamedKeys[] = {
        // clang-format off
        {L"space", VK_SPACE},
        {L"tab", VK_TAB},
        {L"enter", VK_RETURN},
        {L"return", VK_RETURN},
        {L"backspace", VK_BACK},
        {L"esc", VK_ESCAPE},
        {L"escape", VK_ESCAPE},
        {L"insert", VK_INSERT},
        {L"ins", VK_INSERT},
        {L"delete", VK_DELETE},
        {L"del", VK_DELETE},
        {L"home", VK_HOME},
        {L"end", VK_END},
        {L"pageup", VK_PRIOR},
        {L"pgup", VK_PRIOR},
        {L"pagedown", VK_NEXT},
        {L"pgdn", VK_NEXT},
        {L"up", VK_UP},
        {L"down", VK_DOWN},
        {L"left", VK_LEFT},
        {L"right", VK_RIGHT},
        {L"pause", VK_PAUSE},
        {L"scrolllock", VK_SCROLL},
        {L"printscreen", VK_SNAPSHOT},
        {L"prtsc", VK_SNAPSHOT},
        // clang-format on
    };
    for (const auto& entry : kNamedKeys) {
        if (name == entry.name)
            return entry.vk;
    }

    return 0;
}

// A hotkey without modifiers takes that key away from every other app, so
// it's only allowed for keys that are rarely typed.
bool IsAllowedWithoutModifier(UINT vk) {
    return (vk >= VK_F13 && vk <= VK_F24) || vk == VK_PAUSE || vk == VK_SCROLL;
}

// Parses text such as "Win+Ctrl+Alt+B". Requires exactly one non-modifier key
// and at least one modifier (unless the key is allowed without one).
bool ParseHotkey(const std::wstring& text, UINT& modifiers, UINT& vk) {
    modifiers = 0;
    vk = 0;

    size_t start = 0;
    while (true) {
        size_t plus = text.find(L'+', start);
        std::wstring token = TrimAndLower(
            text.substr(start, plus == std::wstring::npos ? std::wstring::npos
                                                          : plus - start));

        if (token == L"ctrl" || token == L"control") {
            modifiers |= MOD_CONTROL;
        } else if (token == L"alt") {
            modifiers |= MOD_ALT;
        } else if (token == L"shift") {
            modifiers |= MOD_SHIFT;
        } else if (token == L"win" || token == L"windows") {
            modifiers |= MOD_WIN;
        } else {
            UINT key = token.empty() ? 0 : VirtualKeyFromName(token);
            if (!key || vk)
                return false;
            vk = key;
        }

        if (plus == std::wstring::npos)
            break;
        start = plus + 1;
    }

    return vk != 0 && (modifiers != 0 || IsAllowedWithoutModifier(vk));
}

// Must be called on the event thread.
void ReregisterHotkey() {
    if (g_hotkeyRegistered) {
        UnregisterHotKey(nullptr, kCopyHotkeyId);
        g_hotkeyRegistered = false;
    }

    std::wstring text;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        text = g_hotkeyText;
    }

    if (TrimAndLower(text).empty()) {
        return;  // Hotkey disabled.
    }

    UINT modifiers, vk;
    if (!ParseHotkey(text, modifiers, vk)) {
        Wh_Log(L"Invalid copy hotkey \"%s\" (needs one key and a modifier)",
               text.c_str());
        return;
    }

    if (RegisterHotKey(nullptr, kCopyHotkeyId, modifiers | MOD_NOREPEAT, vk)) {
        g_hotkeyRegistered = true;
        Wh_Log(L"Copy hotkey \"%s\" registered", text.c_str());
    } else {
        Wh_Log(
            L"RegisterHotKey failed for \"%s\" (error %u) - already in "
            L"use by another app?",
            text.c_str(), GetLastError());
    }
}

bool IsShellWindow(HWND hWnd) {
    WCHAR className[64];
    if (!GetClassNameW(hWnd, className, ARRAYSIZE(className))) {
        return false;
    }

    return _wcsicmp(className, L"Progman") == 0 ||
           _wcsicmp(className, L"WorkerW") == 0 ||
           _wcsicmp(className, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0;
}

// ---------------------------------------------------------------------------
// On-screen notification
// ---------------------------------------------------------------------------

enum class OsdKind { kSuccess, kError };

constexpr WCHAR kOsdClassName[] = L"BorderlessFullscreenOsd";
constexpr UINT_PTR kOsdHoldTimerId = 1;
constexpr UINT_PTR kOsdFadeTimerId = 2;
constexpr UINT kOsdHoldMs = 3000;
constexpr UINT kOsdFadeIntervalMs = 15;
constexpr BYTE kOsdFadeStep = 24;

// DWM window attributes (Windows 11), spelled out as numbers so that older
// SDK headers work too. Unsupported attributes are simply ignored.
constexpr DWORD kDwmWindowCornerPreference = 33;
constexpr DWORD kDwmBorderColor = 34;
constexpr int kDwmCornerRound = 2;

struct OsdState {
    HWND hWnd = nullptr;
    bool classRegistered = false;
    OsdKind kind = OsdKind::kSuccess;
    std::wstring title;
    std::wstring subtitle;
    BYTE alpha = 255;
};

// Only touched by the event thread.
OsdState g_osd;

struct OsdColors {
    COLORREF background;
    COLORREF border;
    COLORREF title;
    COLORREF subtitle;
    COLORREF accent;
};

struct OsdFonts {
    HFONT title;
    HFONT subtitle;
    HFONT icon;
};

struct OsdLayout {
    int padX;
    int padY;
    int iconWidth;
    int gap;
    int lineGap;
    int titleHeight;
    int subtitleHeight;
    int width;
    int height;
};

int ScaleForDpi(int value, UINT dpi) {
    return MulDiv(value, (int)dpi, 96);
}

OsdColors GetOsdColors(OsdKind kind) {
    // Follow the system theme (taskbar/flyout surfaces). Dark if unknown.
    DWORD lightTheme = 0;
    DWORD size = sizeof(lightTheme);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                 L"Personalize",
                 L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr,
                 &lightTheme, &size);

    bool success = kind == OsdKind::kSuccess;
    if (lightTheme) {
        return {RGB(249, 249, 249), RGB(215, 215, 215), RGB(26, 26, 26),
                RGB(96, 96, 96), success ? RGB(15, 123, 15) : RGB(196, 43, 28)};
    }
    return {RGB(44, 44, 44), RGB(66, 66, 66), RGB(255, 255, 255),
            RGB(200, 200, 200),
            success ? RGB(108, 203, 95) : RGB(255, 153, 164)};
}

HFONT CreateOsdFont(PCWSTR face, int pixelHeight, int weight, UINT dpi) {
    return CreateFontW(-ScaleForDpi(pixelHeight, dpi), 0, 0, 0, weight, FALSE,
                       FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                       CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                       DEFAULT_PITCH | FF_DONTCARE, face);
}

OsdFonts CreateOsdFonts(UINT dpi) {
    return {CreateOsdFont(L"Segoe UI", 15, FW_SEMIBOLD, dpi),
            CreateOsdFont(L"Segoe UI", 13, FW_NORMAL, dpi),
            CreateOsdFont(L"Segoe MDL2 Assets", 18, FW_NORMAL, dpi)};
}

void DestroyOsdFonts(const OsdFonts& fonts) {
    DeleteObject(fonts.title);
    DeleteObject(fonts.subtitle);
    DeleteObject(fonts.icon);
}

OsdLayout ComputeOsdLayout(HDC hdc, const OsdFonts& fonts, UINT dpi) {
    OsdLayout layout{};
    layout.padX = ScaleForDpi(16, dpi);
    layout.padY = ScaleForDpi(14, dpi);
    layout.iconWidth = ScaleForDpi(24, dpi);
    layout.gap = ScaleForDpi(12, dpi);
    layout.lineGap = ScaleForDpi(2, dpi);

    TEXTMETRIC metrics{};
    SIZE titleSize{};
    SIZE subtitleSize{};

    HGDIOBJ previous = SelectObject(hdc, fonts.title);
    GetTextMetrics(hdc, &metrics);
    layout.titleHeight = metrics.tmHeight;
    GetTextExtentPoint32W(hdc, g_osd.title.c_str(), (int)g_osd.title.size(),
                          &titleSize);

    SelectObject(hdc, fonts.subtitle);
    GetTextMetrics(hdc, &metrics);
    layout.subtitleHeight = metrics.tmHeight;
    GetTextExtentPoint32W(hdc, g_osd.subtitle.c_str(),
                          (int)g_osd.subtitle.size(), &subtitleSize);
    SelectObject(hdc, previous);

    int textWidth =
        titleSize.cx > subtitleSize.cx ? titleSize.cx : subtitleSize.cx;
    int maxTextWidth = ScaleForDpi(420, dpi);
    if (textWidth > maxTextWidth) {
        textWidth = maxTextWidth;
    }

    int minWidth = ScaleForDpi(260, dpi);
    layout.width = layout.padX * 2 + layout.iconWidth + layout.gap + textWidth;
    if (layout.width < minWidth) {
        layout.width = minWidth;
    }
    layout.height = layout.padY * 2 + layout.titleHeight + layout.lineGap +
                    layout.subtitleHeight;
    return layout;
}

void PaintOsd(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    UINT dpi = GetDpiForWindow(hWnd);
    OsdColors colors = GetOsdColors(g_osd.kind);
    OsdFonts fonts = CreateOsdFonts(dpi);
    OsdLayout layout = ComputeOsdLayout(hdc, fonts, dpi);

    RECT client;
    GetClientRect(hWnd, &client);
    HBRUSH background = CreateSolidBrush(colors.background);
    FillRect(hdc, &client, background);
    DeleteObject(background);

    SetBkMode(hdc, TRANSPARENT);
    HGDIOBJ previousFont = GetCurrentObject(hdc, OBJ_FONT);

    // Icon: check mark or cross (Segoe MDL2 Assets).
    RECT iconRect = {layout.padX, 0, layout.padX + layout.iconWidth,
                     client.bottom};
    SelectObject(hdc, fonts.icon);
    SetTextColor(hdc, colors.accent);
    DrawTextW(hdc, g_osd.kind == OsdKind::kSuccess ? L"\uE73E" : L"\uE711", -1,
              &iconRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);

    int textLeft = layout.padX + layout.iconWidth + layout.gap;
    int textRight = client.right - layout.padX;
    UINT textFlags = DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS;

    RECT titleRect = {textLeft, layout.padY, textRight,
                      layout.padY + layout.titleHeight};
    SelectObject(hdc, fonts.title);
    SetTextColor(hdc, colors.title);
    DrawTextW(hdc, g_osd.title.c_str(), -1, &titleRect, textFlags);

    int subtitleTop = titleRect.bottom + layout.lineGap;
    RECT subtitleRect = {textLeft, subtitleTop, textRight,
                         subtitleTop + layout.subtitleHeight};
    SelectObject(hdc, fonts.subtitle);
    SetTextColor(hdc, colors.subtitle);
    DrawTextW(hdc, g_osd.subtitle.c_str(), -1, &subtitleRect, textFlags);

    SelectObject(hdc, previousFont);
    DestroyOsdFonts(fonts);
    EndPaint(hWnd, &ps);
}

void DestroyOsd() {
    if (g_osd.hWnd) {
        HWND hWnd = g_osd.hWnd;
        g_osd.hWnd = nullptr;
        DestroyWindow(hWnd);
    }
}

LRESULT CALLBACK OsdWndProc(HWND hWnd,
                            UINT message,
                            WPARAM wParam,
                            LPARAM lParam) {
    switch (message) {
        case WM_ERASEBKGND:
            return 1;

        case WM_NCHITTEST:
            return HTTRANSPARENT;

        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_PAINT:
            PaintOsd(hWnd);
            return 0;

        case WM_TIMER:
            if (wParam == kOsdHoldTimerId) {
                KillTimer(hWnd, kOsdHoldTimerId);
                SetTimer(hWnd, kOsdFadeTimerId, kOsdFadeIntervalMs, nullptr);
            } else if (wParam == kOsdFadeTimerId) {
                if (g_osd.alpha <= kOsdFadeStep) {
                    DestroyOsd();
                } else {
                    g_osd.alpha = (BYTE)(g_osd.alpha - kOsdFadeStep);
                    SetLayeredWindowAttributes(hWnd, 0, g_osd.alpha, LWA_ALPHA);
                }
            }
            return 0;
    }

    return DefWindowProc(hWnd, message, wParam, lParam);
}

bool RegisterOsdClass() {
    WNDCLASSW wc{};
    wc.lpfnWndProc = OsdWndProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = kOsdClassName;
    g_osd.classRegistered = RegisterClassW(&wc) != 0;
    return g_osd.classRegistered;
}

void UnregisterOsdClass() {
    DestroyOsd();
    if (g_osd.classRegistered) {
        UnregisterClassW(kOsdClassName, GetModuleHandle(nullptr));
        g_osd.classRegistered = false;
    }
}

// Shows a small notification at the bottom center of the monitor with the
// focused window. A notification that is still visible is replaced.
void ShowOsd(OsdKind kind,
             const std::wstring& title,
             const std::wstring& subtitle) {
    if (!g_osd.classRegistered) {
        return;
    }

    DestroyOsd();

    g_osd.kind = kind;
    g_osd.title = title;
    g_osd.subtitle = subtitle;
    g_osd.alpha = 255;

    // Work in physical pixels, whatever this process's DPI awareness is.
    // The window keeps the DPI awareness it was created with.
    DPI_AWARENESS_CONTEXT previousContext = SetThreadDpiAwarenessContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    HMONITOR monitor =
        MonitorFromWindow(GetForegroundWindow(), MONITOR_DEFAULTTOPRIMARY);

    if (monitor && GetMonitorInfo(monitor, &mi)) {
        // Created inside the target monitor, so that it gets that
        // monitor's DPI.
        HWND hWnd = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
                WS_EX_TRANSPARENT | WS_EX_LAYERED,
            kOsdClassName, nullptr, WS_POPUP, mi.rcWork.left, mi.rcWork.top, 1,
            1, nullptr, nullptr, GetModuleHandle(nullptr), nullptr);

        if (hWnd) {
            g_osd.hWnd = hWnd;

            UINT dpi = GetDpiForWindow(hWnd);
            OsdColors colors = GetOsdColors(kind);
            OsdFonts fonts = CreateOsdFonts(dpi);
            HDC hdc = GetDC(nullptr);
            OsdLayout layout = ComputeOsdLayout(hdc, fonts, dpi);
            ReleaseDC(nullptr, hdc);
            DestroyOsdFonts(fonts);

            int workWidth = mi.rcWork.right - mi.rcWork.left;
            int x = mi.rcWork.left + (workWidth - layout.width) / 2;
            int y = mi.rcWork.bottom - layout.height - ScaleForDpi(48, dpi);

            // Rounded corners and a thin border on Windows 11.
            int cornerPreference = kDwmCornerRound;
            DwmSetWindowAttribute(hWnd, kDwmWindowCornerPreference,
                                  &cornerPreference, sizeof(cornerPreference));
            COLORREF borderColor = colors.border;
            DwmSetWindowAttribute(hWnd, kDwmBorderColor, &borderColor,
                                  sizeof(borderColor));

            SetLayeredWindowAttributes(hWnd, 0, g_osd.alpha, LWA_ALPHA);
            SetWindowPos(hWnd, HWND_TOPMOST, x, y, layout.width, layout.height,
                         SWP_NOACTIVATE | SWP_SHOWWINDOW);
            SetTimer(hWnd, kOsdHoldTimerId, kOsdHoldMs, nullptr);
        }
    }

    if (previousContext) {
        SetThreadDpiAwarenessContext(previousContext);
    }
}

// ---------------------------------------------------------------------------
// Notification texts (localized)
// ---------------------------------------------------------------------------

// The notification follows the Windows display language. English is the
// default and the fallback. Log messages always stay in English.

enum class Language { kEnglish, kGerman, kItalian, kSpanish, kFrench };

enum class Text {
    kDetected,  // {0} = executable name
    kCopiedToClipboard,
    kNothingCopied,
    kNoSuitableWindow,
    kCantIdentifyApp,
    kWindhawkItself,
    kCantIdentifyStoreApp,
    kAlreadyInList,  // {0} = executable name
    kClipboardUnavailable,
};

constexpr int kLanguageCount = 5;
constexpr int kTextCount = 9;

// Indexed by [Language][Text].
constexpr PCWSTR kTexts[kLanguageCount][kTextCount] = {
    // English
    {
        L"{0} detected",
        L"Name copied to clipboard",
        L"Nothing copied",
        L"No suitable window is in focus",
        L"Couldn't identify the focused app",
        L"Windhawk itself can't be added",
        L"Couldn't identify this Store app",
        L"{0} is already in the list",
        L"The clipboard isn't available",
    },
    // German
    {
        L"{0} erkannt",
        L"Name in die Zwischenablage kopiert",
        L"Nichts kopiert",
        L"Kein geeignetes Fenster im Fokus",
        L"Die fokussierte App konnte nicht erkannt werden",
        L"Windhawk selbst kann nicht hinzugefügt werden",
        L"Diese Store-App konnte nicht erkannt werden",
        L"{0} steht bereits in der Liste",
        L"Die Zwischenablage ist nicht verfügbar",
    },
    // Italian
    {
        L"{0} rilevato",
        L"Nome copiato negli appunti",
        L"Nessun elemento copiato",
        L"Nessuna finestra adatta in primo piano",
        L"Impossibile identificare l'app in primo piano",
        L"Windhawk stesso non può essere aggiunto",
        L"Impossibile identificare questa app di Microsoft Store",
        L"{0} è già nell'elenco",
        L"Gli appunti non sono disponibili",
    },
    // Spanish
    {
        L"{0} detectado",
        L"Nombre copiado al portapapeles",
        L"No se ha copiado nada",
        L"No hay ninguna ventana adecuada en primer plano",
        L"No se pudo identificar la aplicación en primer plano",
        L"No se puede añadir Windhawk",
        L"No se pudo identificar esta aplicación de Microsoft Store",
        L"{0} ya está en la lista",
        L"El portapapeles no está disponible",
    },
    // French
    {
        L"{0} détecté",
        L"Nom copié dans le presse-papiers",
        L"Rien n'a été copié",
        L"Aucune fenêtre appropriée au premier plan",
        L"Impossible d'identifier l'application au premier plan",
        L"Windhawk lui-même ne peut pas être ajouté",
        L"Impossible d'identifier cette application Microsoft Store",
        L"{0} est déjà dans la liste",
        L"Le presse-papiers n'est pas disponible",
    },
};

Language GetDisplayLanguage() {
    switch (PRIMARYLANGID(GetUserDefaultUILanguage())) {
        case LANG_GERMAN:
            return Language::kGerman;
        case LANG_ITALIAN:
            return Language::kItalian;
        case LANG_SPANISH:
            return Language::kSpanish;
        case LANG_FRENCH:
            return Language::kFrench;
        default:
            return Language::kEnglish;
    }
}

// Returns the text in the display language, with {0} replaced by |arg|.
std::wstring GetText(Text text, const std::wstring& arg = L"") {
    PCWSTR pattern = kTexts[(int)GetDisplayLanguage()][(int)text];
    if (!pattern) {
        pattern = kTexts[(int)Language::kEnglish][(int)text];
    }

    std::wstring result = pattern;
    size_t pos = result.find(L"{0}");
    if (pos != std::wstring::npos) {
        result.replace(pos, 3, arg);
    }
    return result;
}

// Sound plus notification for a successful copy.
void NotifyCopied(const std::wstring& exeName) {
    MessageBeep(MB_ICONINFORMATION);
    ShowOsd(OsdKind::kSuccess, GetText(Text::kDetected, exeName),
            GetText(Text::kCopiedToClipboard));
}

// Sound plus notification when nothing was copied.
void NotifyNothingCopied(const std::wstring& reason) {
    MessageBeep(MB_ICONERROR);
    ShowOsd(OsdKind::kError, GetText(Text::kNothingCopied), reason);
}

// Puts text on the clipboard. Returns false on failure.
bool CopyTextToClipboard(const std::wstring& text) {
    size_t bytes = (text.size() + 1) * sizeof(WCHAR);
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!hMem) {
        return false;
    }

    void* data = GlobalLock(hMem);
    if (!data) {
        GlobalFree(hMem);
        return false;
    }
    memcpy(data, text.c_str(), bytes);
    GlobalUnlock(hMem);

    // The clipboard needs an owner window, otherwise SetClipboardData
    // fails. A temporary message-only window of a system class will do.
    HWND hOwner = CreateWindowEx(0, L"STATIC", nullptr, 0, 0, 0, 0, 0,
                                 HWND_MESSAGE, nullptr, nullptr, nullptr);

    // Another app may hold the clipboard open for a moment.
    bool opened = false;
    for (int i = 0; i < 10 && !opened; i++) {
        opened = OpenClipboard(hOwner) != FALSE;
        if (!opened) {
            Sleep(20);
        }
    }

    bool ok = false;
    if (opened) {
        ok = EmptyClipboard() &&
             SetClipboardData(CF_UNICODETEXT, hMem) != nullptr;
        CloseClipboard();
    }

    if (hOwner) {
        DestroyWindow(hOwner);
    }

    if (!ok) {
        GlobalFree(hMem);  // Only owned by the system after success.
    }
    return ok;
}

// Copies the executable name of the focused window to the clipboard.
void HandleCopyHotkey() {
    HWND hWnd = GetForegroundWindow();
    if (!hWnd || !IsEligibleWindow(hWnd) || IsShellWindow(hWnd)) {
        Wh_Log(L"Copy hotkey: no suitable focused window");
        NotifyNothingCopied(GetText(Text::kNoSuitableWindow));
        return;
    }

    std::wstring exeName;
    if (!GetExeNameForWindow(hWnd, exeName)) {
        Wh_Log(L"Copy hotkey: couldn't identify the process of %p", hWnd);
        NotifyNothingCopied(GetText(Text::kCantIdentifyApp));
        return;
    }

    // Windhawk's own windows are never a useful target.
    if (_wcsicmp(exeName.c_str(), L"windhawk.exe") == 0) {
        Wh_Log(L"Copy hotkey: ignoring windhawk.exe");
        NotifyNothingCopied(GetText(Text::kWindhawkItself));
        return;
    }

    // A Store app whose window isn't attached to its frame yet (or that is
    // suspended) still shows up as the shared host process.
    if (_wcsicmp(exeName.c_str(), kStoreAppHostExe) == 0) {
        Wh_Log(L"Copy hotkey: couldn't identify the Store app");
        NotifyNothingCopied(GetText(Text::kCantIdentifyStoreApp));
        return;
    }

    if (IsTargetExe(exeName, GetTargetExeNames())) {
        Wh_Log(L"Copy hotkey: %s is already in the list", exeName.c_str());
        NotifyNothingCopied(GetText(Text::kAlreadyInList, exeName));
        return;
    }

    if (!CopyTextToClipboard(exeName)) {
        Wh_Log(L"Copy hotkey: couldn't access the clipboard");
        NotifyNothingCopied(GetText(Text::kClipboardUnavailable));
        return;
    }

    Wh_Log(L"Copy hotkey: copied %s", exeName.c_str());
    NotifyCopied(exeName);
}

HWINEVENTHOOK g_hWinEventHookA;
HWINEVENTHOOK g_hWinEventHookB;
HANDLE g_eventThread;
HANDLE g_eventThreadReady;
DWORD g_eventThreadId;

DWORD WINAPI EventThreadProc(LPVOID) {
    // Make sure the thread has a message queue, so that other threads can
    // post messages to it right away.
    MSG queueInit;
    PeekMessage(&queueInit, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_eventThreadReady);

    // CREATE / DESTROY / SHOW
    g_hWinEventHookA =
        SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW, nullptr,
                        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    // STATECHANGE / LOCATIONCHANGE
    g_hWinEventHookB =
        SetWinEventHook(EVENT_OBJECT_STATECHANGE, EVENT_OBJECT_LOCATIONCHANGE,
                        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);

    if (!g_hWinEventHookA || !g_hWinEventHookB) {
        Wh_Log(L"SetWinEventHook failed");
    }

    RegisterOsdClass();
    ReregisterHotkey();

    // Catch apps that were already running when the mod started.
    RescanAllWindows();

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        if (!msg.hwnd) {
            if (msg.message == WM_HOTKEY && msg.wParam == kCopyHotkeyId) {
                HandleCopyHotkey();
                continue;
            }

            if (msg.message == WM_APP_SETTINGS_CHANGED) {
                ReregisterHotkey();
                RescanAllWindows();
                continue;
            }
        }

        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    CancelAllSettleTimers();
    UnregisterOsdClass();

    if (g_hotkeyRegistered) {
        UnregisterHotKey(nullptr, kCopyHotkeyId);
        g_hotkeyRegistered = false;
    }

    if (g_hWinEventHookA) {
        UnhookWinEvent(g_hWinEventHookA);
        g_hWinEventHookA = nullptr;
    }
    if (g_hWinEventHookB) {
        UnhookWinEvent(g_hWinEventHookB);
        g_hWinEventHookB = nullptr;
    }

    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    LoadSettings();

    g_eventThreadReady = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!g_eventThreadReady) {
        return FALSE;
    }

    g_eventThread =
        CreateThread(nullptr, 0, EventThreadProc, nullptr, 0, &g_eventThreadId);
    if (g_eventThread) {
        // Wait until the thread has a message queue, so that messages posted
        // to it from now on can't get lost.
        WaitForSingleObject(g_eventThreadReady, INFINITE);
    }

    CloseHandle(g_eventThreadReady);
    g_eventThreadReady = nullptr;

    return g_eventThread != nullptr;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();

    // Re-registering the hotkey and rescanning happen on the event thread,
    // which owns the hotkey and keeps window handling on a single thread.
    if (!g_eventThreadId ||
        !PostThreadMessage(g_eventThreadId, WM_APP_SETTINGS_CHANGED, 0, 0)) {
        Wh_Log(L"Couldn't notify the event thread about the settings change");
    }
}

void WhTool_ModUninit() {
    g_shuttingDown = true;

    if (g_eventThreadId) {
        PostThreadMessage(g_eventThreadId, WM_QUIT, 0, 0);
    }
    if (g_eventThread) {
        WaitForSingleObject(g_eventThread, INFINITE);
        CloseHandle(g_eventThread);
        g_eventThread = nullptr;
    }

    RestoreAllTrackedWindows();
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
