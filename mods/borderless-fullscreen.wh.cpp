// ==WindhawkMod==
// @id              borderless-fullscreen
// @name            Borderless Fullscreen
// @description     Per-app / -game window rules: Borderless, target monitor, size and position
// @version         2.0.0
// @author          TomberWolf
// @github          https://github.com/TomberWolf
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -luser32 -lgdi32 -ldwmapi -ladvapi32 -lshell32 -lole32 -loleaut32 -lruntimeobject -luuid -lgdiplus
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Borderless Fullscreen

Define rules per app / game: remove the window border and title bar and set its size and position.

Open the settings window with `Win+Ctrl+Alt+F` (changeable in the mod
settings in Windhawk).

Add apps comfortably with *Pick window*, *Running apps*, by typing the executable
name, or by focusing the app and pressing `Win+Ctrl+Alt+B` (changeable in
the settings window).


## Overlay surroundings

Overlays everything around an app's or game's window while that
app has the focus, with a color and opacity of your choice and an
optional blur (uses the Windows transparency effects).

The original window is restored when a rule is removed or the mod is
disabled. Apps running as administrator can't be changed.

Each rule can be switched off temporarily in the list of apps. The window is
restored, and the settings of the rule are kept.

## Notes

* The mod runs in its own `explorer.exe` process, so you'll see an additional
  `explorer.exe` in Task Manager.
* Store apps are matched by the app's own executable (for example
  `CalculatorApp.exe`).
* Some launchers start a child process with a different name. Add the
  executable which owns the game window.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- openShortcut: Win+Ctrl+Alt+F
  $name: Shortcut to open the settings window
  $description: >-
    Everything else is set in the mod's own settings window, which opens by
    itself on the first start. Use this shortcut to open it again. Format: Ctrl,
    Alt, Shift and/or Win plus one key, joined by +, for example Win+Ctrl+Alt+F
    or Ctrl+Shift+F9. Keys: A-Z, 0-9, F1-F24, Space, Tab, Enter, Backspace,
    Esc, Insert, Delete, Home, End, PageUp, PageDown, Up, Down, Left, Right,
    Pause, ScrollLock, PrintScreen.
*/
// ==/WindhawkModSettings==

#include <dwmapi.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <windhawk_utils.h>
#undef GetCurrentTime

#include <unknwn.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

#include <objbase.h>
#include <propsys.h>
#include <windows.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#include <windowsx.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwctype>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxs = winrt::Windows::UI::Xaml::Shapes;
namespace wuxh = winrt::Windows::UI::Xaml::Hosting;
using winrt::Windows::UI::Color;

struct IGraphicsEffectD2D1Interop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name,
                                                              UINT* index,
                                                              int* mapping) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) = 0;
};
__CRT_UUID_DECL(IGraphicsEffectD2D1Interop,
                0x2fc57384,
                0xa068,
                0x44d7,
                0xa3,
                0x31,
                0x30,
                0x98,
                0x2f,
                0xcf,
                0x71,
                0x77)

namespace {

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

bool IsEligibleWindow(HWND hWnd) {
    DWORD ownerPid = 0;
    GetWindowThreadProcessId(hWnd, &ownerPid);
    if (ownerPid == GetCurrentProcessId())
        return false;  // our own windows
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

// ---------------------------------------------------------------------------
// Rules (everything here runs on the event thread)
// ---------------------------------------------------------------------------

enum { kSizeKeep, kSizeFill, kSizeCustom };
enum { kPosKeep, kPosCenter, kPosCustom };
constexpr int kMonitorCurrent = 0;
constexpr int kMonitorPrimary = -1;  // 1, 2, ... are monitor numbers

struct Rule {
    std::wstring exe;
    bool borderless = true;
    int monitor = kMonitorCurrent;
    int sizeMode = kSizeFill;
    int width = 1280;
    int height = 720;
    int posMode = kPosCenter;
    int x = 0;
    int y = 0;
    bool dim = false;
    int dimColor = 0;  // COLORREF
    int dimOpacity = 60;
    bool dimAcrylic = false;
    bool enabled = true;  // false: kept in the list, but not applied
};

std::vector<Rule> g_rules;
std::wstring g_addHotkeyText = L"Win+Ctrl+Alt+B";
std::wstring g_openHotkeyText = L"Win+Ctrl+Alt+F";
int g_language;  // 0 = system, then en, de, it, es, fr

Rule* FindRule(const std::wstring& exe) {
    for (auto& rule : g_rules) {
        if (_wcsicmp(rule.exe.c_str(), exe.c_str()) == 0)
            return &rule;
    }
    return nullptr;
}

// The rule to apply to an app, or nullptr if it has none or it's switched off.
Rule* FindActiveRule(const std::wstring& exe) {
    Rule* rule = FindRule(exe);
    return rule && rule->enabled ? rule : nullptr;
}

std::vector<std::wstring> GetTargetExeNames() {
    std::vector<std::wstring> names;
    for (const auto& rule : g_rules) {
        if (rule.enabled)
            names.push_back(rule.exe);
    }
    return names;
}

// Pending delayed save, see SaveRulesDelayed.
UINT_PTR g_saveTimer;

// The format of a stored rule: "exe|1|0|...".
std::wstring SerializeRule(const Rule& r) {
    int values[] = {r.borderless, r.monitor,  r.sizeMode,   r.width,
                    r.height,     r.posMode,  r.x,          r.y,
                    r.dim,        r.dimColor, r.dimOpacity, r.dimAcrylic,
                    r.enabled};
    std::wstring text = r.exe;
    for (int value : values)
        text += L"|" + std::to_wstring(value);
    return text;
}

bool ParseRule(const std::wstring& line, Rule& r) {
    size_t bar = line.find(L'|');
    if (bar == 0 || bar == std::wstring::npos)
        return false;
    r.exe = line.substr(0, bar);
    // Missing fields keep their defaults.
    int v[13] = {1, 0, kSizeFill, 1280, 720, kPosCenter,
                 0, 0, 0,         0,    60,  0,
                 1};
    swscanf_s(line.c_str() + bar, L"|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d|%d",
              &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6], &v[7], &v[8],
              &v[9], &v[10], &v[11], &v[12]);
    r.borderless = v[0] != 0;
    r.monitor = v[1];
    r.sizeMode = v[2];
    r.width = v[3];
    r.height = v[4];
    r.posMode = v[5];
    r.x = v[6];
    r.y = v[7];
    r.dim = v[8] != 0;
    r.dimColor = v[9];
    r.dimOpacity = v[10];
    r.dimAcrylic = v[11] != 0;
    r.enabled = v[12] != 0;
    return true;
}

// One value per rule: portable Windhawk keeps the mod storage in an INI file,
// which can't hold line breaks.
void SaveRules() {
    if (g_saveTimer) {
        KillTimer(nullptr, g_saveTimer);
        g_saveTimer = 0;
    }

    int oldCount = Wh_GetIntValue(L"ruleCount", 0);
    WCHAR name[32];
    for (int i = 0; i < (int)g_rules.size(); i++) {
        swprintf_s(name, L"rule%d", i);
        Wh_SetStringValue(name, SerializeRule(g_rules[i]).c_str());
    }
    for (int i = (int)g_rules.size(); i < oldCount; i++) {
        swprintf_s(name, L"rule%d", i);
        Wh_DeleteValue(name);
    }
    Wh_SetIntValue(L"ruleCount", (int)g_rules.size());
}

void CALLBACK SaveTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    SaveRules();
}

// For values which change many times in a row, such as while a slider is
// dragged: saves once after the changes stop.
void SaveRulesDelayed() {
    g_saveTimer = SetTimer(nullptr, g_saveTimer, 500, SaveTimerProc);
}

void LoadRules() {
    g_rules.clear();
    int count = Wh_GetIntValue(L"ruleCount", 0);
    for (int i = 0; i < count; i++) {
        WCHAR name[32];
        swprintf_s(name, L"rule%d", i);
        WCHAR line[1024] = L"";
        Wh_GetStringValue(name, line, ARRAYSIZE(line));
        Rule rule;
        if (ParseRule(line, rule))
            g_rules.push_back(rule);
    }

    WCHAR addHotkey[64] = L"";
    Wh_GetStringValue(L"addHotkey", addHotkey, ARRAYSIZE(addHotkey));
    if (*addHotkey)
        g_addHotkeyText = addHotkey;
    g_language = Wh_GetIntValue(L"language", 0);
}

// Takes over apps from the version 1.x settings. Every name is imported only
// once, so a rule removed in the window doesn't come back.
void ImportOldSettings() {
    std::vector<WCHAR> buffer(32768);
    Wh_GetStringValue(L"importedNames", buffer.data(), buffer.size());
    std::wstring imported = L"|" + std::wstring(buffer.data());
    if (imported.back() != L'|')
        imported += L'|';

    int width = Wh_GetIntSetting(L"windowSize.customWidth");
    int height = Wh_GetIntSetting(L"windowSize.customHeight");
    for (int i = 0;; i++) {
        auto value = WindhawkUtils::StringSetting::make(L"exeNames[%d]", i);
        if (!*value.get())
            break;

        std::wstring key = value.get();
        for (auto& c : key)
            c = (WCHAR)towlower(c);
        if (imported.find(L"|" + key + L"|") != std::wstring::npos)
            continue;
        imported += key + L"|";

        if (FindRule(value.get()))
            continue;
        Rule rule;
        rule.exe = value.get();
        if (width > 0 && height > 0) {
            rule.sizeMode = kSizeCustom;
            rule.width = width;
            rule.height = height;
        }
        g_rules.push_back(rule);
    }
    SaveRules();
    Wh_SetStringValue(L"importedNames", imported.c_str() + 1);
    Wh_SetIntValue(L"imported", 1);
}

// ---------------------------------------------------------------------------
// Applying rules
// ---------------------------------------------------------------------------

struct SavedWindowState {
    LONG_PTR style;
    LONG_PTR exStyle;
    RECT rect;
    int reapplies = 0;
    ULONGLONG lastMismatch = 0;
};

std::unordered_map<HWND, SavedWindowState> g_trackedWindows;
bool g_applying;

BOOL CALLBACK CollectMonitorProc(HMONITOR monitor, HDC, LPRECT, LPARAM param) {
    reinterpret_cast<std::vector<HMONITOR>*>(param)->push_back(monitor);
    return TRUE;
}

std::vector<HMONITOR> GetMonitors() {
    std::vector<HMONITOR> monitors;
    EnumDisplayMonitors(nullptr, nullptr, CollectMonitorProc,
                        reinterpret_cast<LPARAM>(&monitors));
    return monitors;
}

RECT ComputeTargetRect(HWND hWnd, const Rule& rule) {
    HMONITOR current = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    HMONITOR target = current;
    if (rule.monitor == kMonitorPrimary) {
        target = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    } else if (rule.monitor > 0) {
        auto monitors = GetMonitors();
        if (rule.monitor <= (int)monitors.size()) {
            target = monitors[rule.monitor - 1];
        }
    }

    MONITORINFO from{sizeof(from)};
    MONITORINFO to{sizeof(to)};
    GetMonitorInfoW(current, &from);
    GetMonitorInfoW(target, &to);
    RECT area = rule.borderless ? to.rcMonitor : to.rcWork;

    RECT window{};
    GetWindowRect(hWnd, &window);
    int width = window.right - window.left;
    int height = window.bottom - window.top;
    if (rule.sizeMode == kSizeFill)
        return area;
    if (rule.sizeMode == kSizeCustom) {
        width = rule.width;
        height = rule.height;
    }

    // "Unchanged" keeps the position relative to the monitor.
    int x = area.left + (window.left - from.rcMonitor.left);
    int y = area.top + (window.top - from.rcMonitor.top);
    if (rule.posMode == kPosCenter) {
        x = area.left + (area.right - area.left - width) / 2;
        y = area.top + (area.bottom - area.top - height) / 2;
    } else if (rule.posMode == kPosCustom) {
        x = area.left + rule.x;
        y = area.top + rule.y;
    } else if (target == current) {
        x = window.left;
        y = window.top;
    }
    return {x, y, x + width, y + height};
}

bool IsAlreadyApplied(HWND hWnd, const Rule& rule) {
    if (rule.borderless &&
        (GetWindowLongPtrW(hWnd, GWL_STYLE) & (WS_CAPTION | WS_THICKFRAME))) {
        return false;
    }
    RECT window{};
    GetWindowRect(hWnd, &window);
    RECT target = ComputeTargetRect(hWnd, rule);
    return EqualRect(&window, &target) != FALSE;
}

// Tells the user once per window (defined after the notification texts).
void WarnAccessDenied(HWND hWnd, const std::wstring& exe);

// Tells a window that a resize starts or has ended, as dragging its border
// does. Some apps only adapt their content then, for example Hyper-V's Virtual
// Machine Connection the screen resolution of an enhanced session.
void NotifySizeMove(HWND hWnd, UINT message) {
    DWORD_PTR result = 0;
    SendMessageTimeoutW(hWnd, message, 0, 0, SMTO_ABORTIFHUNG, 250, &result);
}

void ApplyRule(HWND hWnd, const Rule& rule, bool notify) {
    if (IsZoomed(hWnd) || IsIconic(hWnd))
        ShowWindow(hWnd, SW_RESTORE);

    if (notify)
        NotifySizeMove(hWnd, WM_ENTERSIZEMOVE);
    if (rule.borderless) {
        LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_STYLE);
        LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
        SetWindowLongPtrW(hWnd, GWL_STYLE,
                          style & ~(WS_CAPTION | WS_THICKFRAME));
        SetWindowLongPtrW(hWnd, GWL_EXSTYLE,
                          exStyle & ~(WS_EX_DLGMODALFRAME | WS_EX_WINDOWEDGE |
                                      WS_EX_CLIENTEDGE | WS_EX_STATICEDGE));
        SetWindowPos(hWnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                         SWP_FRAMECHANGED);
    }

    RECT r = ComputeTargetRect(hWnd, rule);
    if (!SetWindowPos(hWnd, nullptr, r.left, r.top, r.right - r.left,
                      r.bottom - r.top,
                      SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED) &&
        GetLastError() == ERROR_ACCESS_DENIED) {
        WarnAccessDenied(hWnd, rule.exe);
    }
    if (notify)
        NotifySizeMove(hWnd, WM_EXITSIZEMOVE);
}

void RestoreWindow(HWND hWnd, const SavedWindowState& saved, bool notify) {
    if (!IsWindow(hWnd))
        return;
    if (notify)
        NotifySizeMove(hWnd, WM_ENTERSIZEMOVE);
    SetWindowLongPtrW(hWnd, GWL_STYLE, saved.style);
    SetWindowLongPtrW(hWnd, GWL_EXSTYLE, saved.exStyle);
    SetWindowPos(hWnd, nullptr, saved.rect.left, saved.rect.top,
                 saved.rect.right - saved.rect.left,
                 saved.rect.bottom - saved.rect.top,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    if (notify)
        NotifySizeMove(hWnd, WM_EXITSIZEMOVE);
}

// Some apps resize their own window later (Hyper-V's Virtual Machine Connection
// does when the session connects). Such changes are corrected after a short
// delay, and only a few times in a row, so the two can't keep fighting.
constexpr int kMaxReapplies = 3;
constexpr ULONGLONG kQuietMs = 10000;

void TrackAndApplyIfNeeded(HWND hWnd, bool notify = true) {
    // Window events can arrive while a window is being changed.
    std::wstring exe;
    if (g_applying || !IsWindow(hWnd) || !GetExeNameForWindow(hWnd, exe))
        return;
    Rule* rule = FindActiveRule(exe);
    if (!rule)
        return;

    SavedWindowState state;
    auto it = g_trackedWindows.find(hWnd);
    if (it == g_trackedWindows.end()) {
        state.style = GetWindowLongPtrW(hWnd, GWL_STYLE);
        state.exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
        if (!GetWindowRect(hWnd, &state.rect))
            return;
    } else {
        if (IsAlreadyApplied(hWnd, *rule))
            return;
        ULONGLONG now = GetTickCount64();
        if (now - it->second.lastMismatch > kQuietMs)
            it->second.reapplies = 0;
        it->second.lastMismatch = now;
        if (it->second.reapplies >= kMaxReapplies)
            return;
        it->second.reapplies++;
        state = it->second;
    }

    g_applying = true;
    // Tracked before applying, so the original state isn't lost.
    g_trackedWindows[hWnd] = state;
    ApplyRule(hWnd, *rule, notify);
    g_applying = false;
}

// With |keepRuled|, windows which still have a rule aren't told about the
// restored size, as the rule is applied again right after.
void RestoreAllTrackedWindows(bool keepRuled = false) {
    // A copy, as window events can change the list while restoring.
    auto windows = std::move(g_trackedWindows);
    g_trackedWindows.clear();
    bool wasApplying = g_applying;
    g_applying = true;
    for (const auto& entry : windows) {
        std::wstring exe;
        bool ruled = keepRuled && GetExeNameForWindow(entry.first, exe) &&
                     FindActiveRule(exe);
        RestoreWindow(entry.first, entry.second, !ruled);
    }
    g_applying = wasApplying;
}

void UpdateDim();

// Restores everything and applies the current rules again.
void ReapplyAll() {
    // One start and one end signal around restoring and applying, so an app
    // sees a single change from its current size to the new one.
    std::vector<HWND> ruled;
    for (const auto& entry : g_trackedWindows) {
        std::wstring exe;
        if (GetExeNameForWindow(entry.first, exe) && FindActiveRule(exe))
            ruled.push_back(entry.first);
    }
    for (HWND hWnd : ruled)
        NotifySizeMove(hWnd, WM_ENTERSIZEMOVE);

    RestoreAllTrackedWindows(true);
    for (const auto& name : GetTargetExeNames()) {
        if (HWND best = GetBestWindowForExe(name)) {
            bool signalled =
                std::find(ruled.begin(), ruled.end(), best) != ruled.end();
            TrackAndApplyIfNeeded(best, !signalled);
        }
    }

    for (HWND hWnd : ruled)
        NotifySizeMove(hWnd, WM_EXITSIZEMOVE);
    UpdateDim();
}

void RulesChanged() {
    SaveRules();
    ReapplyAll();
}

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
// Texts (window and notification)
// ---------------------------------------------------------------------------

enum class Text {
    kAdded,
    kRuleCreated,
    kNothingAdded,
    kNoWindow,
    kAlreadyInList,
    kTitle,
    kApps,
    kPick,
    kRunning,
    kAdd,
    kRemove,
    kRule,
    kBorderless,
    kMonitor,
    kCurrent,
    kPrimary,
    kSize,
    kUnchanged,
    kFill,
    kCustom,
    kPosition,
    kCentered,
    kConfigWindow,
    kLanguage,
    kSystem,
    kAddHotkey,
    kOpenHotkey,
    kAdmin,
    kAppearance,
    kShortcuts,
    kTheme,
    kLight,
    kDark,
    kMaterial,
    kAcrylic,
    kSolid,
    kManual,
    kAppsInfo,
    kExeHint,
    kPressKeys,
    kNoApps,
    kOpenInfo,
    kInUse,
    kDimming,
    kDimAround,
    kColor,
    kOpacity,
    kAcrylicEffect,
    kCount,
};

// Columns: English, German, Italian, Spanish, French.
constexpr PCWSTR kTexts[(int)Text::kCount][5] = {
    {L"{0} added", L"{0} hinzugefügt", L"{0} aggiunto", L"{0} añadido",
     L"{0} ajouté"},
    {L"Rule created", L"Regel erstellt", L"Regola creata", L"Regla creada",
     L"Règle créée"},
    {L"Nothing added", L"Nichts hinzugefügt", L"Nessun elemento aggiunto",
     L"No se ha añadido nada", L"Rien n'a été ajouté"},
    {L"No suitable window", L"Kein geeignetes Fenster",
     L"Nessuna finestra adatta", L"Ninguna ventana adecuada",
     L"Aucune fenêtre appropriée"},
    {L"{0} is already in the list", L"{0} steht bereits in der Liste",
     L"{0} è già nell'elenco", L"{0} ya está en la lista",
     L"{0} est déjà dans la liste"},
    {L"Borderless Fullscreen – Settings",
     L"Borderless Fullscreen – Einstellungen",
     L"Borderless Fullscreen – Impostazioni",
     L"Borderless Fullscreen – Configuración",
     L"Borderless Fullscreen – Paramètres"},
    {L"Apps", L"Apps", L"App", L"Aplicaciones", L"Applications"},
    {L"Pick window", L"Fenster auswählen", L"Scegli finestra",
     L"Elegir ventana", L"Choisir une fenêtre"},
    {L"Running apps", L"Laufende Apps", L"App in esecuzione",
     L"Aplicaciones abiertas", L"Applications ouvertes"},
    {L"Add app", L"App hinzufügen", L"Aggiungi app", L"Añadir app",
     L"Ajouter une appli"},
    {L"Remove", L"Entfernen", L"Rimuovi", L"Quitar", L"Supprimer"},
    {L"Rules", L"Regeln", L"Regole", L"Reglas", L"Règles"},
    {L"Borderless", L"Rahmenlos", L"Senza bordi", L"Sin bordes",
     L"Sans bordure"},
    {L"Monitor", L"Zielmonitor", L"Monitor", L"Monitor", L"Écran"},
    {L"Current", L"Aktueller", L"Attuale", L"Actual", L"Actuel"},
    {L"Primary", L"Hauptmonitor", L"Principale", L"Principal", L"Principal"},
    {L"Size", L"Größe", L"Dimensioni", L"Tamaño", L"Taille"},
    {L"Unchanged", L"Unverändert", L"Invariato", L"Sin cambios", L"Inchangé"},
    {L"Fill monitor", L"Monitor ausfüllen", L"Riempi il monitor",
     L"Llenar el monitor", L"Remplir l'écran"},
    {L"Custom", L"Benutzerdefiniert", L"Personalizzato", L"Personalizado",
     L"Personnalisé"},
    {L"Position", L"Position", L"Posizione", L"Posición", L"Position"},
    {L"Centered", L"Zentriert", L"Centrato", L"Centrado", L"Centré"},
    {L"Settings window", L"Konfigurationsfenster",
     L"Finestra di configurazione", L"Ventana de configuración",
     L"Fenêtre de configuration"},
    {L"Language", L"Sprache", L"Lingua", L"Idioma", L"Langue"},
    {L"System", L"System", L"Sistema", L"Sistema", L"Système"},
    {L"Add active window", L"Aktives Fenster hinzufügen",
     L"Aggiungi finestra attiva", L"Añadir ventana activa",
     L"Ajouter la fenêtre active"},
    {L"Open settings window", L"Konfigurationsfenster öffnen",
     L"Apri finestra di configurazione", L"Abrir ventana de configuración",
     L"Ouvrir la fenêtre de configuration"},
    {L"Runs as administrator, can't be changed",
     L"Läuft als Administrator, kann nicht geändert werden",
     L"Eseguita come amministratore, non modificabile",
     L"Se ejecuta como administrador, no se puede cambiar",
     L"Exécutée en tant qu'administrateur, non modifiable"},
    {L"Appearance", L"Darstellung", L"Aspetto", L"Apariencia", L"Apparence"},
    {L"Shortcuts", L"Tastenkürzel", L"Scorciatoie", L"Atajos", L"Raccourcis"},
    {L"Mode", L"Modus", L"Modalità", L"Modo", L"Mode"},
    {L"Light", L"Hell", L"Chiaro", L"Claro", L"Clair"},
    {L"Dark", L"Dunkel", L"Scuro", L"Oscuro", L"Sombre"},
    {L"Transparency effect", L"Transparenzeffekt", L"Effetto trasparenza",
     L"Efecto de transparencia", L"Effet de transparence"},
    {L"Acrylic", L"Acryl", L"Acrilico", L"Acrílico", L"Acrylique"},
    {L"None", L"Keiner", L"Nessuno", L"Ninguno", L"Aucun"},
    {L"Enter manually", L"Manuell eingeben", L"Inserisci manualmente",
     L"Introducir manualmente", L"Saisir manuellement"},
    {L"Every app in this list gets its own window rule.",
     L"Jede App in dieser Liste bekommt ihre eigene Fensterregel.",
     L"Ogni app in questo elenco ha la propria regola.",
     L"Cada aplicación de la lista tiene su propia regla.",
     L"Chaque application de la liste a sa propre règle."},
    {L"Executable name, for example game.exe",
     L"Name der .exe, zum Beispiel game.exe",
     L"Nome del file, ad esempio game.exe",
     L"Nombre del ejecutable, por ejemplo game.exe",
     L"Nom de l'exécutable, par exemple game.exe"},
    {L"Press shortcut …", L"Tasten drücken …", L"Premi i tasti …",
     L"Pulsa las teclas …", L"Appuyez sur les touches …"},
    {L"No app added yet.", L"Noch keine App hinzugefügt.",
     L"Nessuna app aggiunta.", L"Aún no hay aplicaciones.",
     L"Aucune application ajoutée."},
    {L"Set in the mod settings in Windhawk.",
     L"Wird in den Mod-Einstellungen in Windhawk festgelegt.",
     L"Si imposta nelle impostazioni della mod in Windhawk.",
     L"Se define en los ajustes del mod en Windhawk.",
     L"Défini dans les paramètres du mod dans Windhawk."},
    {L"Already used by another app.",
     L"Wird bereits von einer anderen App verwendet.",
     L"Già usata da un'altra app.", L"Ya lo usa otra aplicación.",
     L"Déjà utilisé par une autre application."},
    {L"Focus", L"Fokus", L"Focus", L"Enfoque", L"Focus"},
    {L"Overlay surroundings", L"Umgebung überlagern", L"Sovrapponi l'area circostante",
     L"Superponer el entorno", L"Superposer les alentours"},
    {L"Color", L"Farbe", L"Colore", L"Color", L"Couleur"},
    {L"Opacity", L"Deckkraft", L"Opacità", L"Opacidad", L"Opacité"},
    {L"Acrylic effect", L"Acryl-Effekt", L"Effetto acrilico",
     L"Efecto acrílico", L"Effet acrylique"},
};

std::wstring GetText(Text text, const std::wstring& arg = L"") {
    int column = g_language - 1;
    if (g_language <= 0 || g_language > 5) {
        switch (PRIMARYLANGID(GetUserDefaultUILanguage())) {
            case LANG_GERMAN:
                column = 1;
                break;
            case LANG_ITALIAN:
                column = 2;
                break;
            case LANG_SPANISH:
                column = 3;
                break;
            case LANG_FRENCH:
                column = 4;
                break;
            default:
                column = 0;
                break;
        }
    }
    std::wstring result = kTexts[(int)text][column];
    size_t pos = result.find(L"{0}");
    if (pos != std::wstring::npos)
        result.replace(pos, 3, arg);
    return result;
}

// ---------------------------------------------------------------------------
// XAML window: state shared with the rest of the mod
// ---------------------------------------------------------------------------

constexpr int kAppsPage = -2;
constexpr int kAppearancePage = -3;
constexpr int kShortcutsPage = -4;
constexpr UINT kRebuildMessage = WM_APP + 4;
constexpr UINT kRecordedMessage = WM_APP + 5;
constexpr WCHAR kXamlClass[] = L"BorderlessFullscreenXaml";
constexpr DWORD kAttrDark = 20;
constexpr DWORD kAttrCaption = 35;
constexpr DWORD kAttrBackdrop = 38;

HWND g_window;  // the XAML window
HWND g_island;
int g_page = kAppsPage;  // >= 0: the rule with that index
bool g_uiDark;
[[clang::no_destroy]] wuxh::WindowsXamlManager g_xaml{nullptr};
[[clang::no_destroy]] wuxh::DesktopWindowXamlSource g_source{nullptr};
[[clang::no_destroy]] winrt::Windows::UI::Composition::SpriteVisual g_sprite{
    nullptr};

void PostRebuild();

constexpr WCHAR kDimClass[] = L"BorderlessFullscreenDim";
using DimStack = std::vector<HWND>;
enum { kDimColorLayer, kDimAcrylicLayer, kDimBlurLayer };
constexpr int kBlurPasses = 1;

bool IsWindows11();
DimStack g_dimMain;
std::vector<DimStack> g_dimBars;
UINT_PTR g_dimTimer;
COLORREF g_dimColor;
bool g_dimAcrylic;
int g_dimOpacity = -1;

void CALLBACK DimTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    UpdateDim();
}

LRESULT CALLBACK DimProc(HWND hWnd,
                         UINT message,
                         WPARAM wParam,
                         LPARAM lParam) {
    switch (message) {
        case WM_ERASEBKGND:
            // Acrylic layers aren't painted, the composition shows them.
            if (GetWindowLongPtrW(hWnd, GWLP_USERDATA) == kDimColorLayer) {
                RECT rc;
                GetClientRect(hWnd, &rc);
                HBRUSH brush = CreateSolidBrush(g_dimColor);
                FillRect((HDC)wParam, &rc, brush);
                DeleteObject(brush);
            }
            return 1;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
    }
    return DefWindowProcW(hWnd, message, wParam, lParam);
}

void StyleDimLayer(HWND layer, int kind) {
    struct AccentPolicy {
        int state;
        int flags;
        DWORD color;  // AABBGGRR
        int animation;
    };
    struct CompositionData {
        int attribute;
        void* data;
        SIZE_T size;
    };
    using SetAttributeFn = BOOL(WINAPI*)(HWND, CompositionData*);
    auto setAttribute = (SetAttributeFn)GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "SetWindowCompositionAttribute");

    int alpha = MulDiv(g_dimOpacity, 255, 100);
    if (alpha < 1)
        alpha = 1;
    if (kind != kDimColorLayer && setAttribute) {
        AccentPolicy accent{};
        if (kind == kDimBlurLayer) {
            accent.state = 3;  // blur behind, without any tint
        } else {
            accent.state = 4;  // acrylic blur behind
            accent.flags = 2;
            accent.color = ((DWORD)alpha << 24) | g_dimColor;
        }
        CompositionData data{19 /* accent policy */, &accent, sizeof(accent)};
        setAttribute(layer, &data);
    }
    BOOL disable = TRUE;
    DwmSetWindowAttribute(layer, DWMWA_TRANSITIONS_FORCEDISABLED, &disable,
                          sizeof(disable));
    SetLayeredWindowAttributes(
        layer, 0, (BYTE)(kind == kDimColorLayer ? alpha : 255), LWA_ALPHA);
    InvalidateRect(layer, nullptr, TRUE);
}

void DestroyStack(DimStack& stack) {
    for (HWND layer : stack)
        DestroyWindow(layer);
    stack.clear();
}

// The first layer is the top one.
DimStack CreateDimStack(bool topmost) {
    std::vector<int> kinds;
    if (!g_dimAcrylic) {
        kinds = {kDimColorLayer};
    } else if (IsWindows11()) {
        kinds = {kDimColorLayer};
        kinds.insert(kinds.end(), kBlurPasses, kDimBlurLayer);
    } else {
        kinds = {kDimAcrylicLayer};
    }

    DimStack stack;
    for (int kind : kinds) {
        // Layered and transparent: clicks pass through to other apps. A blur
        // layer has no content of its own which could cover the blur.
        DWORD exStyle = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE |
                        WS_EX_TOOLWINDOW | (topmost ? WS_EX_TOPMOST : 0);
        if (kind == kDimBlurLayer)
            exStyle |= WS_EX_NOREDIRECTIONBITMAP;
        HWND layer = CreateWindowExW(exStyle, kDimClass, nullptr, WS_POPUP, 0,
                                     0, 0, 0, nullptr, nullptr,
                                     GetModuleHandleW(nullptr), nullptr);
        if (!layer)
            continue;
        SetWindowLongPtrW(layer, GWLP_USERDATA, kind);
        StyleDimLayer(layer, kind);
        stack.push_back(layer);
    }
    return stack;
}

// Shows the layers at |rc|, the first one right after |after| in the Z order.
void PlaceStack(const DimStack& stack, HWND after, const RECT& rc) {
    for (HWND layer : stack) {
        SetWindowPos(layer, after, rc.left, rc.top, rc.right - rc.left,
                     rc.bottom - rc.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        after = layer;
    }
}

HWND g_dimRaised;  // made topmost by the acrylic dimming

// Puts the raised window back among the normal windows, behind the window
// which has the focus now.
void LowerDimTarget() {
    HWND window = g_dimRaised;
    g_dimRaised = nullptr;
    if (!window || !IsWindow(window))
        return;
    constexpr UINT kKeep = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;
    SetWindowPos(window, HWND_NOTOPMOST, 0, 0, 0, 0, kKeep);
    HWND foreground = GetForegroundWindow();
    if (foreground && foreground != window &&
        !(GetWindowLongPtrW(foreground, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
        SetWindowPos(window, foreground, 0, 0, 0, 0, kKeep);
    }
}

void HideDim() {
    LowerDimTarget();
    DestroyStack(g_dimMain);
    for (auto& bar : g_dimBars)
        DestroyStack(bar);
    g_dimBars.clear();
    if (g_dimTimer)
        KillTimer(nullptr, g_dimTimer);
    g_dimTimer = 0;
    g_dimOpacity = -1;
}

// The focused window (or the owner of a focused dialog) if its rule dims.
HWND FindDimTarget(Rule& found) {
    HWND foreground = GetForegroundWindow();
    if (!foreground)
        return nullptr;
    for (HWND window : {GetAncestor(foreground, GA_ROOTOWNER), foreground}) {
        std::wstring exe;
        if (!window || !g_trackedWindows.count(window) || IsIconic(window) ||
            !GetExeNameForWindow(window, exe)) {
            continue;
        }
        Rule* rule = FindActiveRule(exe);
        if (rule && rule->dim) {
            found = *rule;
            return window;
        }
    }
    return nullptr;
}

void UpdateDimTaskbars(const RECT& target) {
    std::vector<RECT> bars;
    for (PCWSTR name : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        for (HWND bar = nullptr;
             (bar = FindWindowExW(nullptr, bar, name, nullptr));) {
            RECT rc, overlap;
            // A taskbar under the window is covered by the window anyway.
            if (IsWindowVisible(bar) && GetWindowRect(bar, &rc) &&
                !IntersectRect(&overlap, &rc, &target)) {
                bars.push_back(rc);
            }
        }
    }
    while (g_dimBars.size() > bars.size()) {
        DestroyStack(g_dimBars.back());
        g_dimBars.pop_back();
    }
    while (g_dimBars.size() < bars.size()) {
        g_dimBars.push_back(CreateDimStack(true));
    }
    for (size_t i = 0; i < bars.size(); i++) {
        PlaceStack(g_dimBars[i], HWND_TOPMOST, bars[i]);
    }
}

// Whether |window| is above |other| in the Z order.
bool IsAbove(HWND window, HWND other) {
    for (HWND w = other; (w = GetWindow(w, GW_HWNDPREV));) {
        if (w == window)
            return true;
    }
    return false;
}

void PlaceAcrylic(HWND target, const RECT& screen) {
    if (g_dimRaised != target) {
        LowerDimTarget();
        if (!(GetWindowLongPtrW(target, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
            g_dimRaised = target;
        }
    }
    HWND layer = g_dimMain.front();
    bool placed = IsWindowVisible(layer) && IsAbove(target, layer);
    for (PCWSTR name : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        for (HWND bar = nullptr;
             (bar = FindWindowExW(nullptr, bar, name, nullptr));) {
            placed = placed && !IsAbove(bar, layer);
        }
    }
    if (!placed) {
        PlaceStack(g_dimMain, HWND_TOPMOST, screen);
        SetWindowPos(target, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

void UpdateDim() {
    Rule rule;
    HWND target = FindDimTarget(rule);
    if (!target) {
        HideDim();
        return;
    }

    bool changed = g_dimOpacity != rule.dimOpacity ||
                   g_dimColor != (COLORREF)rule.dimColor ||
                   g_dimAcrylic != rule.dimAcrylic;
    if (changed)
        HideDim();
    g_dimOpacity = rule.dimOpacity;
    g_dimColor = (COLORREF)rule.dimColor;
    g_dimAcrylic = rule.dimAcrylic;
    if (g_dimMain.empty())
        g_dimMain = CreateDimStack(g_dimAcrylic);
    if (g_dimMain.empty())
        return;

    RECT screen{GetSystemMetrics(SM_XVIRTUALSCREEN),
                GetSystemMetrics(SM_YVIRTUALSCREEN), 0, 0};
    screen.right = screen.left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
    screen.bottom = screen.top + GetSystemMetrics(SM_CYVIRTUALSCREEN);

    if (g_dimAcrylic) {
        PlaceAcrylic(target, screen);
    } else {
        // Right below the window. Below a topmost window that means the top
        // of the normal windows, or the layer would become topmost as well.
        bool topmost = GetWindowLongPtrW(target, GWL_EXSTYLE) & WS_EX_TOPMOST;
        if (topmost || !IsWindowVisible(g_dimMain.front()) ||
            GetWindow(target, GW_HWNDNEXT) != g_dimMain.front()) {
            PlaceStack(g_dimMain, topmost ? HWND_TOP : target, screen);
        }
        RECT rc{};
        GetWindowRect(target, &rc);
        UpdateDimTaskbars(rc);
    }
    // Some apps reorder their windows without any event.
    if (!g_dimTimer)
        g_dimTimer = SetTimer(nullptr, 0, 250, DimTimerProc);
}

// Changes to the dimming don't need the windows to be applied again.
void DimChanged() {
    SaveRules();
    UpdateDim();
}

void EditDim(int index, int Rule::* member, int value) {
    if (index >= (int)g_rules.size())
        return;
    g_rules[index].*member = value;
    DimChanged();
}

// Like EditDim, but for the opacity slider, which reports every step.
void EditDimOpacity(int index, int value) {
    if (index >= (int)g_rules.size())
        return;
    g_rules[index].dimOpacity = value;
    SaveRulesDelayed();
    UpdateDim();
}

void EditDim(int index, bool Rule::* member, bool value) {
    if (index >= (int)g_rules.size())
        return;
    g_rules[index].*member = value;
    DimChanged();
}

void SetRuleEnabled(int index, bool enabled) {
    if (index >= (int)g_rules.size())
        return;
    g_rules[index].enabled = enabled;
    RulesChanged();
}

void CALLBACK
ForegroundProc(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
    UpdateDim();
}

// ---------------------------------------------------------------------------
// Adding apps (used by both settings windows and the shortcut)
// ---------------------------------------------------------------------------

constexpr WCHAR kWindowClass[] = L"BorderlessFullscreenSettings";
constexpr UINT WM_APP_SETTINGS_CHANGED = WM_APP + 1;
constexpr WCHAR kPickClass[] = L"BorderlessFullscreenPick";
constexpr int kAddHotkeyId = 1;
constexpr int kOpenHotkeyId = 2;

HWND g_settingsWindow;  // the Windows 10 window
bool g_filling;
HWND g_pickWindow;

bool g_openShortcutTaken;
void ReregisterHotkeys();  // defined with the event thread

// Returns false if the name is empty or already listed.
bool AddRule(std::wstring exe) {
    size_t slash = exe.find_last_of(L"\\/");
    if (slash != std::wstring::npos)
        exe = exe.substr(slash + 1);
    if (exe.empty() || exe.find(L'|') != std::wstring::npos)
        return false;
    if (FindRule(exe))
        return false;
    Rule rule;
    rule.exe = exe;
    g_rules.push_back(rule);
    RulesChanged();
    g_page = (int)g_rules.size() - 1;
    PostRebuild();
    return true;
}

// Parts of the Windows shell that own windows but aren't apps to set up.
bool IsShellComponent(const std::wstring& exe) {
    for (PCWSTR name :
         {L"ShellExperienceHost.exe", L"StartMenuExperienceHost.exe",
          L"SearchHost.exe", L"SearchApp.exe", L"TextInputHost.exe",
          L"ShellHost.exe", L"windhawk.exe"}) {
        if (_wcsicmp(exe.c_str(), name) == 0)
            return true;
    }
    return false;
}

// The exe of a window that can get a rule, or empty.
std::wstring ExeForRule(HWND hWnd) {
    std::wstring exe;
    DWORD cloaked = 0;
    if (!hWnd || !IsEligibleWindow(hWnd) || IsShellWindow(hWnd) ||
        (SUCCEEDED(DwmGetWindowAttribute(hWnd, kDwmCloaked, &cloaked,
                                         sizeof(cloaked))) &&
         cloaked) ||
        !GetExeNameForWindow(hWnd, exe) ||
        _wcsicmp(exe.c_str(), kStoreAppHostExe) == 0 || IsShellComponent(exe)) {
        return L"";
    }
    return exe;
}

void WarnAccessDenied(HWND hWnd, const std::wstring& exe) {
    static HWND lastWindow;
    if (hWnd == lastWindow)
        return;
    lastWindow = hWnd;
    MessageBeep(MB_ICONERROR);
    ShowOsd(OsdKind::kError, exe, GetText(Text::kAdmin));
}

void AddFromWindow(HWND hWnd) {
    std::wstring exe = ExeForRule(hWnd);
    bool added = !exe.empty() && AddRule(exe);
    MessageBeep(added ? MB_ICONINFORMATION : MB_ICONERROR);
    if (added) {
        ShowOsd(OsdKind::kSuccess, GetText(Text::kAdded, exe),
                GetText(Text::kRuleCreated));
    } else {
        ShowOsd(OsdKind::kError, GetText(Text::kNothingAdded),
                exe.empty() ? GetText(Text::kNoWindow)
                            : GetText(Text::kAlreadyInList, exe));
    }
}

struct RunningApp {
    std::wstring exe;
    std::wstring title;  // for Store apps this is the app's name
};

BOOL CALLBACK CollectRunningProc(HWND hWnd, LPARAM param) {
    auto* apps = reinterpret_cast<std::vector<RunningApp>*>(param);
    std::wstring exe = ExeForRule(hWnd);
    if (exe.empty() || FindRule(exe))
        return TRUE;
    for (const auto& app : *apps) {
        if (_wcsicmp(app.exe.c_str(), exe.c_str()) == 0)
            return TRUE;
    }
    WCHAR title[128] = L"";
    GetWindowTextW(hWnd, title, ARRAYSIZE(title));
    apps->push_back({exe, title});
    return TRUE;
}

HWND g_pickOwner;

void FinishPick(bool cancelled) {
    if (!g_pickWindow)
        return;
    HWND overlay = g_pickWindow;
    g_pickWindow = nullptr;

    POINT point;
    GetCursorPos(&point);
    ShowWindow(overlay, SW_HIDE);
    HWND target =
        cancelled ? nullptr : GetAncestor(WindowFromPoint(point), GA_ROOT);

    if (g_pickOwner) {
        ShowWindow(g_pickOwner, SW_SHOW);
        SetForegroundWindow(g_pickOwner);
    }
    DestroyWindow(overlay);
    if (target)
        AddFromWindow(target);
}

LRESULT CALLBACK PickProc(HWND hWnd,
                          UINT message,
                          WPARAM wParam,
                          LPARAM lParam) {
    switch (message) {
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_CROSS));
            return TRUE;
        case WM_LBUTTONUP:
            FinishPick(false);
            return 0;
        case WM_RBUTTONUP:
            FinishPick(true);
            return 0;
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE)
                FinishPick(true);
            return 0;
    }
    return DefWindowProcW(hWnd, message, wParam, lParam);
}

void StartPick(HWND owner) {
    if (g_pickWindow)
        return;
    g_pickWindow = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED, kPickClass, nullptr,
        WS_POPUP, GetSystemMetrics(SM_XVIRTUALSCREEN),
        GetSystemMetrics(SM_YVIRTUALSCREEN),
        GetSystemMetrics(SM_CXVIRTUALSCREEN),
        GetSystemMetrics(SM_CYVIRTUALSCREEN), nullptr, nullptr,
        GetModuleHandleW(nullptr), nullptr);
    if (!g_pickWindow)
        return;
    SetLayeredWindowAttributes(g_pickWindow, 0, 50, LWA_ALPHA);
    ShowWindow(g_pickWindow, SW_SHOW);
    SetForegroundWindow(g_pickWindow);
    g_pickOwner = owner;
    ShowWindow(owner, SW_HIDE);
}

// ---------------------------------------------------------------------------
// XAML building blocks (from Per-App Themes)
// ---------------------------------------------------------------------------

bool UiDark() {
    return g_uiDark;
}

wuxm::SolidColorBrush Brush(BYTE a, BYTE r, BYTE g, BYTE b) {
    return wuxm::SolidColorBrush(Color{a, r, g, b});
}

// White on dark, black on light, with the given opacity.
wuxm::SolidColorBrush Shade(BYTE alpha) {
    BYTE v = UiDark() ? 255 : 0;
    return Brush(alpha, v, v, v);
}

wuxm::SolidColorBrush Accent() {
    winrt::Windows::UI::ViewManagement::UISettings settings;
    return wuxm::SolidColorBrush(settings.GetColorValue(
        winrt::Windows::UI::ViewManagement::UIColorType::Accent));
}

wuxc::TextBlock Label(const std::wstring& text, double size = 14) {
    wuxc::TextBlock block;
    block.Text(text);
    block.FontSize(size);
    block.VerticalAlignment(wux::VerticalAlignment::Center);
    block.TextWrapping(wux::TextWrapping::Wrap);
    return block;
}

wuxc::FontIcon Glyph(PCWSTR glyph, double size = 16) {
    wuxc::FontIcon icon;
    icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons, Segoe MDL2 Assets"));
    icon.Glyph(glyph);
    icon.FontSize(size);
    return icon;
}

static constexpr GUID kXsClsidD2D1Flood = {
    0x61c23c20,
    0xae69,
    0x4d8e,
    {0x94, 0xcf, 0x50, 0x07, 0x8d, 0xf6, 0x38, 0xf2}};
static constexpr GUID kXsClsidD2D1Opacity = {
    0x811d79a4,
    0xde28,
    0x4454,
    {0x80, 0x94, 0xc6, 0x46, 0x85, 0xf8, 0xbd, 0x4c}};
static constexpr GUID kXsClsidD2D1GaussianBlur = {
    0x1feb6d69,
    0x2fe6,
    0x4ac9,
    {0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5}};
static constexpr GUID kXsClsidD2D1Composite = {
    0x48fc9f51,
    0xf6ac,
    0x48f1,
    {0x8b, 0x58, 0x3b, 0x28, 0xac, 0x46, 0xf7, 0x6d}};
static constexpr GUID kXsClsidD2D1Blend = {
    0x81c5b77b,
    0x13f8,
    0x4cdd,
    {0xad, 0x20, 0xc8, 0x90, 0x54, 0x7a, 0xc6, 0x5d}};

struct XsMicaEffect
    : winrt::implements<
          XsMicaEffect,
          winrt::Windows::Graphics::Effects::IGraphicsEffect,
          winrt::Windows::Graphics::Effects::IGraphicsEffectSource,
          IGraphicsEffectD2D1Interop> {
    GUID id{};
    std::vector<winrt::Windows::Foundation::IPropertyValue> properties;
    std::vector<winrt::Windows::Graphics::Effects::IGraphicsEffectSource>
        sources;
    winrt::hstring name;

    winrt::hstring Name() const { return name; }
    void Name(winrt::hstring const& value) { name = value; }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* out) override {
        if (!out)
            return E_POINTER;
        *out = id;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR,
                                                      UINT*,
                                                      int*) override {
        return E_INVALIDARG;
    }
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) override {
        if (!count)
            return E_POINTER;
        *count = (UINT)properties.size();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) override {
        if (!value)
            return E_POINTER;
        *value = nullptr;
        if (index >= properties.size())
            return E_INVALIDARG;
        winrt::copy_to_abi(properties[index], *value);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) override {
        if (!source)
            return E_POINTER;
        *source = nullptr;
        if (index >= sources.size())
            return E_INVALIDARG;
        winrt::copy_to_abi(sources[index], *source);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) override {
        if (!count)
            return E_POINTER;
        *count = (UINT)sources.size();
        return S_OK;
    }
};

static winrt::Windows::Graphics::Effects::IGraphicsEffect MakeXsEffect(
    GUID id,
    std::vector<winrt::Windows::Foundation::IInspectable> const& properties,
    std::vector<winrt::Windows::Graphics::Effects::IGraphicsEffectSource>
        sources) {
    auto effect = winrt::make_self<XsMicaEffect>();
    effect->id = id;
    for (auto const& property : properties)
        effect->properties.push_back(
            property.as<winrt::Windows::Foundation::IPropertyValue>());
    effect->sources = std::move(sources);
    return effect.as<winrt::Windows::Graphics::Effects::IGraphicsEffect>();
}

struct XsMicaRecipe {
    BYTE tintR, tintG, tintB;
    float tintOpacity;
    float luminosityOpacity;
};

static XsMicaRecipe GetXsMaterialRecipe(int material, bool light) {
    switch (material) {
        case 4:
            return light ? XsMicaRecipe{0xDA, 0xDA, 0xDA, 0.5f, 1.0f}
                         : XsMicaRecipe{0x0A, 0x0A, 0x0A, 0.0f, 1.0f};
        case 3:
            return light ? XsMicaRecipe{0xF3, 0xF3, 0xF3, 0.0f, 0.9f}
                         : XsMicaRecipe{0x20, 0x20, 0x20, 0.5f, 0.96f};
        case 5:
            return light ? XsMicaRecipe{0xD3, 0xD3, 0xD3, 0.0f, 0.44f}
                         : XsMicaRecipe{0x54, 0x54, 0x54, 0.0f, 0.64f};
        default:
            return light ? XsMicaRecipe{0xF3, 0xF3, 0xF3, 0.5f, 1.0f}
                         : XsMicaRecipe{0x20, 0x20, 0x20, 0.8f, 1.0f};
    }
}

// WinUI's MicaController effect graph: a luminosity blend and then a color
// blend of the tint over the system blurred-wallpaper brush, or for Acrylic
// what's behind the window (so a live wallpaper too, which the wallpaper brush
// can't see). Null if that brush is unavailable.
static winrt::Windows::UI::Composition::CompositionBrush MakeXsMicaBrush(
    winrt::Windows::UI::Composition::Compositor const& compositor,
    XsMicaRecipe const& recipe,
    bool behindWindow,
    float extraBlur = 0.f,
    float alpha = 1.f,
    winrt::Windows::UI::Color overlay = {0, 0, 0, 0}) {
    using winrt::Windows::Foundation::PropertyValue;
    using winrt::Windows::Graphics::Effects::IGraphicsEffectSource;
    auto backdropBrush =
        behindWindow ? compositor.CreateHostBackdropBrush()
                     : compositor.TryCreateBlurredWallpaperBackdropBrush();
    if (!backdropBrush)
        return nullptr;
    // D2D1_BLEND_MODE as MicaController passes them (Composition swaps Color
    // and Luminosity).
    constexpr uint32_t kBlendColor = 22, kBlendLuminosity = 23;
    auto flood = [&] {
        float color[4] = {recipe.tintR / 255.f, recipe.tintG / 255.f,
                          recipe.tintB / 255.f, 1.0f};
        return MakeXsEffect(kXsClsidD2D1Flood,
                            {PropertyValue::CreateSingleArray(color)}, {});
    };
    auto opacity = [](IGraphicsEffectSource const& source, float value) {
        return MakeXsEffect(kXsClsidD2D1Opacity,
                            {PropertyValue::CreateSingle(value)}, {source});
    };
    auto blend = [](uint32_t mode, IGraphicsEffectSource const& background,
                    IGraphicsEffectSource const& foreground) {
        return MakeXsEffect(kXsClsidD2D1Blend,
                            {PropertyValue::CreateUInt32(mode)},
                            {background, foreground});
    };
    winrt::Windows::UI::Composition::CompositionEffectSourceParameter
        backdropSource{L"BlurredWallpaperBackdrop"};
    IGraphicsEffectSource backdrop = backdropSource;
    if (extraBlur > 0.f) {
        // Windows' own blur can't be lowered, only added to. Standard
        // deviation, balanced, hard edges (a soft edge would fade to black
        // around the window).
        backdrop = MakeXsEffect(kXsClsidD2D1GaussianBlur,
                                {PropertyValue::CreateSingle(extraBlur),
                                 PropertyValue::CreateUInt32(1),
                                 PropertyValue::CreateUInt32(1)},
                                {backdropSource})
                       .as<IGraphicsEffectSource>();
    }
    auto luminosity = blend(kBlendColor, backdrop,
                            opacity(flood(), recipe.luminosityOpacity));
    winrt::Windows::Graphics::Effects::IGraphicsEffect result = blend(
        kBlendLuminosity, luminosity, opacity(flood(), recipe.tintOpacity));
    if (overlay.A) {  // the hover/press shade, over everything
        float shade[4] = {overlay.R / 255.f, overlay.G / 255.f,
                          overlay.B / 255.f, 1.0f};
        auto over =
            opacity(MakeXsEffect(kXsClsidD2D1Flood,
                                 {PropertyValue::CreateSingleArray(shade)}, {}),
                    overlay.A / 255.f);
        result = MakeXsEffect(kXsClsidD2D1Composite,
                              {PropertyValue::CreateUInt32(0)},
                              {result, over});  // source over
    }
    if (alpha < 1.f)
        result = opacity(result, std::max(0.f, alpha));
    auto brush = compositor.CreateEffectFactory(result).CreateBrush();
    brush.SetSourceParameter(L"BlurredWallpaperBackdrop", backdropBrush);
    return brush;
}

// Windows 11's control colors, which system XAML (still Windows 10's) lacks.
struct FluentColors {
    Color stroke, strokeEdge, strongStroke, fill, fillHover, fillPressed,
        subtleHover, subtlePressed, inputFocus;
};

const FluentColors& Fluent() {
    static const FluentColors dark{
        {0x12, 255, 255, 255}, {0x18, 255, 255, 255}, {0x8B, 255, 255, 255},
        {0x0F, 255, 255, 255}, {0x15, 255, 255, 255}, {0x08, 255, 255, 255},
        {0x0F, 255, 255, 255}, {0x0A, 255, 255, 255}, {0xFF, 0x1F, 0x1F, 0x1F}};
    static const FluentColors light{
        {0x0F, 0, 0, 0},          {0x29, 0, 0, 0},
        {0x72, 0, 0, 0},          {0xB3, 255, 255, 255},
        {0x80, 0xF9, 0xF9, 0xF9}, {0x4D, 0xF9, 0xF9, 0xF9},
        {0x09, 0, 0, 0},          {0x06, 0, 0, 0},
        {0xFF, 255, 255, 255}};
    return UiDark() ? dark : light;
}

std::wstring XamlColor(Color c) {
    wchar_t b[10];
    swprintf_s(b, L"#%02X%02X%02X%02X", c.A, c.R, c.G, c.B);
    return b;
}

// `rest`, with a band of `edge` along the bottom whatever the height.
wuxm::Brush BottomEdgeBrush(Color edge, Color rest, double edgePx) {
    wuxm::LinearGradientBrush b;
    b.MappingMode(wuxm::BrushMappingMode::Absolute);
    b.StartPoint({0.0f, 0.0f});
    b.EndPoint({0.0f, (float)edgePx});
    wuxm::ScaleTransform flip;
    flip.ScaleY(-1.0);
    flip.CenterY(0.5);
    b.RelativeTransform(flip);
    wuxm::GradientStop e, r;
    e.Offset(1.0);
    e.Color(edge);
    r.Offset(1.0);
    r.Color(rest);
    b.GradientStops().Append(e);
    b.GradientStops().Append(r);
    return b;
}

wuxc::ControlTemplate LoadTemplate(std::wstring xaml) {
    xaml.insert(
        xaml.find(L' '),
        L" xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation'"
        L" xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml'");
    return wux::Markup::XamlReader::Load(winrt::hstring{xaml})
        .as<wuxc::ControlTemplate>();
}

std::wstring ReplaceAll(std::wstring s,
                        const std::wstring& from,
                        const std::wstring& to) {
    for (size_t i = s.find(from); i != std::wstring::npos;
         i = s.find(from, i + to.size())) {
        s.replace(i, from.size(), to);
    }
    return s;
}

// Standard: a filled button with the bottom edge. Subtle: no fill until
// hovered.
void StyleButton(wuxc::Button const& b, bool subtle = false) {
    const FluentColors& f = Fluent();
    std::wstring x =
        LR"(<ControlTemplate TargetType="Button"><Grid Background="Transparent"><VisualStateManager.VisualStateGroups><VisualStateGroup x:Name="CommonStates"><VisualState x:Name="Normal"/><VisualState x:Name="PointerOver"><VisualState.Setters><Setter Target="Bd.Background" Value="HOVER"/></VisualState.Setters></VisualState><VisualState x:Name="Pressed"><VisualState.Setters><Setter Target="Bd.Background" Value="PRESSED"/><Setter Target="Cp.Opacity" Value="0.79"/></VisualState.Setters></VisualState><VisualState x:Name="Disabled"/></VisualStateGroup></VisualStateManager.VisualStateGroups><Border x:Name="Bd" Background="{TemplateBinding Background}" BorderBrush="{TemplateBinding BorderBrush}" BorderThickness="{TemplateBinding BorderThickness}" CornerRadius="{TemplateBinding CornerRadius}"><ContentPresenter x:Name="Cp" Margin="{TemplateBinding Padding}" HorizontalAlignment="{TemplateBinding HorizontalContentAlignment}" VerticalAlignment="{TemplateBinding VerticalContentAlignment}" Foreground="{TemplateBinding Foreground}"/></Border></Grid></ControlTemplate>)";
    x = ReplaceAll(x, L"HOVER",
                   XamlColor(subtle ? f.subtleHover : f.fillHover));
    x = ReplaceAll(x, L"PRESSED",
                   XamlColor(subtle ? f.subtlePressed : f.fillPressed));
    b.Template(LoadTemplate(x));
    b.CornerRadius({4, 4, 4, 4});
    if (subtle) {
        b.Background(Brush(0, 0, 0, 0));
        b.BorderThickness({0, 0, 0, 0});
    } else {
        b.Background(wuxm::SolidColorBrush(f.fill));
        b.BorderBrush(BottomEdgeBrush(f.strokeEdge, f.stroke, 1.0));
        b.BorderThickness({1, 1, 1, 1});
    }
}

// A strong line along the bottom, which turns into an accent underline while
// typing.
void StyleTextBox(wuxc::TextBox const& tb) {
    const FluentColors& f = Fluent();
    tb.Template(LoadTemplate(
        LR"(<ControlTemplate TargetType="TextBox"><Border Background="{TemplateBinding Background}" BorderBrush="{TemplateBinding BorderBrush}" BorderThickness="{TemplateBinding BorderThickness}" CornerRadius="4"><ScrollViewer x:Name="ContentElement" Margin="{TemplateBinding Padding}" HorizontalScrollMode="Disabled" VerticalScrollMode="Disabled" HorizontalScrollBarVisibility="Hidden" VerticalScrollBarVisibility="Hidden" ZoomMode="Disabled" IsTabStop="False" VerticalAlignment="Center"/></Border></ControlTemplate>)"));
    tb.MinHeight(32);
    tb.Padding({10, 0, 8, 0});
    tb.Background(wuxm::SolidColorBrush(f.fill));
    tb.BorderBrush(BottomEdgeBrush(f.strongStroke, f.stroke, 1.0));
    tb.BorderThickness({1, 1, 1, 1});
    tb.SelectionHighlightColor(Accent());
    tb.GotFocus([](auto const& s, auto const&) {
        auto t = s.template as<wuxc::TextBox>();
        t.Background(wuxm::SolidColorBrush(Fluent().inputFocus));
        t.BorderBrush(BottomEdgeBrush(Accent().Color(), Fluent().stroke, 2.0));
        t.BorderThickness({1, 1, 1, 2});
    });
    tb.LostFocus([](auto const& s, auto const&) {
        auto t = s.template as<wuxc::TextBox>();
        t.Background(wuxm::SolidColorBrush(Fluent().fill));
        t.BorderBrush(
            BottomEdgeBrush(Fluent().strongStroke, Fluent().stroke, 1.0));
        t.BorderThickness({1, 1, 1, 1});
    });
}

// A flyout with rounded corners for the lists of the dropdowns.
wuxc::Flyout ListFlyout() {
    wuxc::Flyout fly;
    fly.Placement(wuxc::Primitives::FlyoutPlacementMode::BottomEdgeAlignedLeft);
    wux::Style style(winrt::xaml_typename<wuxc::FlyoutPresenter>());
    auto set = [&](wux::DependencyProperty const& property, auto const& value) {
        style.Setters().Append(wux::Setter(property, winrt::box_value(value)));
    };
    set(wuxc::Control::PaddingProperty(), wux::Thickness{4, 4, 4, 4});
    set(wuxc::Control::CornerRadiusProperty(), wux::CornerRadius{8, 8, 8, 8});
    set(wux::FrameworkElement::MinWidthProperty(), 0.0);
    set(wux::FrameworkElement::RequestedThemeProperty(),
        UiDark() ? wux::ElementTheme::Dark : wux::ElementTheme::Light);
    style.Setters().Append(wux::Setter(
        wuxc::Control::BackgroundProperty(),
        UiDark() ? Brush(255, 44, 44, 44) : Brush(255, 249, 249, 249)));
    style.Setters().Append(
        wux::Setter(wuxc::Control::BorderBrushProperty(), Shade(24)));
    fly.FlyoutPresenterStyle(style);
    return fly;
}

// The entries of such a list, the current one with an accent mark.
wuxc::ScrollViewer List(const std::vector<std::wstring>& labels,
                        int current,
                        double width,
                        std::function<void(int)> onPick) {
    wuxc::StackPanel list;
    list.Spacing(2);
    for (int i = 0; i < (int)labels.size(); i++) {
        wuxc::StackPanel line;
        line.Orientation(wuxc::Orientation::Horizontal);
        wuxc::Border pill;
        pill.Width(3);
        pill.Height(16);
        pill.CornerRadius({1.5, 1.5, 1.5, 1.5});
        pill.Margin({0, 0, 10, 0});
        if (i == current)
            pill.Background(Accent());
        line.Children().Append(pill);
        line.Children().Append(Label(labels[i]));

        wuxc::Button item;
        StyleButton(item, true);
        item.Content(line);
        item.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        item.HorizontalContentAlignment(wux::HorizontalAlignment::Left);
        item.Padding({3, 7, 12, 8});
        if (i == current)
            item.Background(Shade(12));
        item.Click([onPick, i](auto&&, auto&&) { onPick(i); });
        list.Children().Append(item);
    }
    wuxc::ScrollViewer scroll;
    scroll.Content(list);
    scroll.MaxHeight(360);
    scroll.Width(width);
    return scroll;
}

struct DropdownState {
    std::vector<std::wstring> labels;
    int selected;
    std::function<void(int)> onPick;
    wuxc::TextBlock text{nullptr};
};

wuxc::Button Dropdown(const std::vector<std::wstring>& labels,
                      int selected,
                      std::function<void(int)> onPick) {
    auto state = std::make_shared<DropdownState>();
    state->labels = labels;
    state->selected = selected;
    state->onPick = std::move(onPick);

    wuxc::Grid content;
    wuxc::ColumnDefinition first, second;
    first.Width({1, wux::GridUnitType::Star});
    second.Width({0, wux::GridUnitType::Auto});
    content.ColumnDefinitions().Append(first);
    content.ColumnDefinitions().Append(second);
    state->text =
        Label(selected >= 0 && selected < (int)labels.size() ? labels[selected]
                                                             : L"");
    content.Children().Append(state->text);
    wuxc::FontIcon chevron = Glyph(L"\uE972", 10);
    chevron.Opacity(0.7);
    wuxc::Grid::SetColumn(chevron, 1);
    content.Children().Append(chevron);

    wuxc::Button button;
    StyleButton(button);
    button.Content(content);
    button.Width(190);
    button.Padding({11, 5, 10, 6});
    button.HorizontalContentAlignment(wux::HorizontalAlignment::Stretch);

    wuxc::Flyout fly = ListFlyout();
    winrt::weak_ref<wuxc::Flyout> weak = fly;
    button.Click([state, fly, weak](auto&& sender, auto&&) {
        auto anchor = sender.template as<wuxc::Button>();
        fly.Content(List(state->labels, state->selected,
                         anchor.ActualWidth() - 8, [state, weak](int i) {
                             if (auto f = weak.get())
                                 f.Hide();
                             if (i == state->selected)
                                 return;
                             state->selected = i;
                             state->text.Text(state->labels[i]);
                             state->onPick(i);
                         }));
        fly.ShowAt(anchor);
    });
    return button;
}

// Paint Brush and Cursor Click of the Fluent UI System Icons (20 px, regular),
// Copyright (c) 2020 Microsoft Corporation, MIT License:
// https://github.com/microsoft/fluentui-system-icons/blob/main/LICENSE
constexpr PCWSTR kPaintBrushIcon =
    L"M5.5 1.99902C5.22386 1.99902 5 2.22288 5 2.49902L5.00002 11.0034C5.00002 "
    L"12.1079 5.89545 13.0034 7.00002 13.0034H8.00411V16.0007C8.00411 17.1053 "
    L"8.89954 18.0007 10.0041 18.0007C11.1087 18.0007 12.0041 17.1053 12.0041 "
    L"16.0007V13.0034H13C14.1046 13.0034 15 12.1079 15 11.0034V9.50339L15 "
    L"9.49897V2.49902C15 2.22288 14.7761 1.99902 14.5 1.99902H5.5ZM6.00002 "
    L"10.0034H14V11.0034C14 11.5557 13.5523 12.0034 13 12.0034H11.5041C11.228 "
    L"12.0034 11.0041 12.2272 11.0041 12.5034V16.0007C11.0041 16.553 10.5564 "
    L"17.0007 10.0041 17.0007C9.45183 17.0007 9.00411 16.553 9.00411 "
    L"16.0007V12.5034C9.00411 12.2272 8.78026 12.0034 8.50411 "
    L"12.0034H7.00002C6.44773 12.0034 6.00002 11.5557 6.00002 "
    L"11.0034V10.0034ZM14 9.00339H6V2.99902H10V4.49902C10 4.77517 10.2239 "
    L"4.99902 10.5 4.99902C10.7761 4.99902 11 4.77517 11 "
    L"4.49902V2.99902H12V5.50122C12 5.77736 12.2239 6.00122 12.5 "
    L"6.00122C12.7761 6.00122 13 5.77736 13 5.50122V2.99902H14V9.00339Z";
constexpr PCWSTR kCursorHoverIcon =
    L"M 2 7.75 A 2.75 2.75 0 0 1 4.75 5 L 23.25 5 A 2.75 2.75 0 0 1 26 7.75 L "
    L"26 19.25 A 2.75 2.75 0 0 1 23.25 22 L 23.177 22 A 1.75 1.75 0 0 0 22.937 "
    L"20.5 L 23.25 20.5 C 23.94 20.5 24.5 19.94 24.5 19.25 L 24.5 7.75 C 24.5 "
    L"7.06 23.94 6.5 23.25 6.5 L 4.75 6.5 C 4.06 6.5 3.5 7.06 3.5 7.75 L 3.5 "
    L"19.25 C 3.5 19.94 4.06 20.5 4.75 20.5 L 10.75 20.5 L 10.75 22 L 4.75 22 "
    L"A 2.75 2.75 0 0 1 2 19.25 Z M 13.03 11.97 A 0.75 0.75 0 0 0 11.75 12.5 L "
    L"11.75 25.25 A 0.75 0.75 0 0 0 13.076 25.73 L 16.469 21.659 A 0.25 0.25 0 "
    L"0 1 16.696 21.571 L 21.394 22.242 A 0.75 0.75 0 0 0 22.03 20.97 Z M "
    L"13.25 23.178 L 13.25 14.311 L 19.379 20.439 L 16.909 20.087 A 1.75 1.75 "
    L"0 0 0 15.317 20.698 Z";  // 28 px grid

// The filled shape of such an icon, scaled from its grid (20 px, or 28 px for
// larger icons) to 18 px.
wux::FrameworkElement FluentPath(PCWSTR data, double grid = 20) {
    std::wstring xaml =
        L"<Path "
        L"xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' "
        L"Data='F1 " +
        std::wstring(data) + L"'/>";
    auto path =
        wux::Markup::XamlReader::Load(winrt::hstring{xaml}).as<wuxs::Path>();
    path.Fill(Shade(228));
    wuxc::Canvas canvas;
    canvas.Width(grid);
    canvas.Height(grid);
    canvas.Children().Append(path);
    wuxc::Viewbox box;
    box.Width(18);
    box.Height(18);
    box.Child(canvas);
    return box;
}

constexpr PCWSTR kPositionIcon =
    L"M12 22 7.925 17.925l1.1-1.1 2.225 2.225v-4.725h1.5v4.725l2.225-2.225 "
    L"1.1 1.1L12 22ZM5.95 15.95 2 12l3.975-3.975 1.1 1.1-2.125 "
    L"2.125h4.725v1.5H4.95l2.1 2.1-1.1 1.1Zm12.1 0-1.1-1.1 "
    L"2.1-2.1H14.35v-1.5h4.7l-2.1-2.1 1.1-1.1 3.95 3.95-3.95 3.95ZM11.25 "
    L"9.65v-4.7l-2.1 2.1-1.1-1.1 3.95-3.95 3.95 3.95-1.1 "
    L"1.1-2.1-2.1v4.7h-1.5Z";  // 24 px grid

wux::FrameworkElement MakeIcon(PCWSTR glyph, double size) {
    if (wcscmp(glyph, L"position") == 0)
        return FluentPath(kPositionIcon, 24);
    if (wcscmp(glyph, L"pick") == 0)
        return FluentPath(kCursorHoverIcon, 28);
    if (wcscmp(glyph, L"brush") == 0)
        return FluentPath(kPaintBrushIcon);
    return Glyph(glyph, size);
}

// Icon, title with optional description, and a control on the right.
wuxc::Grid RowContent(PCWSTR glyph,
                      const std::wstring& title,
                      const std::wstring& info,
                      wux::FrameworkElement const& control) {
    wuxc::Grid grid;
    for (int i = 0; i < 3; i++) {
        wuxc::ColumnDefinition column;
        column.Width(i == 1 ? wux::GridLength{1, wux::GridUnitType::Star}
                            : wux::GridLength{0, wux::GridUnitType::Auto});
        grid.ColumnDefinitions().Append(column);
    }
    grid.MinHeight(48);

    wux::FrameworkElement icon = MakeIcon(glyph, 18);
    icon.Margin({0, 0, 16, 0});
    icon.VerticalAlignment(wux::VerticalAlignment::Center);
    grid.Children().Append(icon);

    wuxc::StackPanel text;
    text.VerticalAlignment(wux::VerticalAlignment::Center);
    text.Margin({0, 0, 12, 0});
    text.Children().Append(Label(title));
    if (!info.empty()) {
        wuxc::TextBlock small = Label(info, 12);
        small.Opacity(0.6);
        text.Children().Append(small);
    }
    wuxc::Grid::SetColumn(text, 1);
    grid.Children().Append(text);

    if (control) {
        control.VerticalAlignment(wux::VerticalAlignment::Center);
        wuxc::Grid::SetColumn(control, 2);
        grid.Children().Append(control);
    }
    return grid;
}

// A section heading followed by one card which holds all its rows.
wuxc::StackPanel Section(wuxc::StackPanel const& page,
                         const std::wstring& title) {
    wuxc::TextBlock head = Label(title);
    head.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
    head.Margin({2, 20, 0, 8});
    page.Children().Append(head);

    wuxc::StackPanel rows;
    wuxc::Border card;
    card.Child(rows);
    card.CornerRadius({8, 8, 8, 8});
    card.BorderThickness({1, 1, 1, 1});
    card.BorderBrush(Shade(15));
    card.Background(UiDark() ? Brush(13, 255, 255, 255)
                             : Brush(180, 255, 255, 255));
    page.Children().Append(card);
    return rows;
}

void AddToCard(wuxc::StackPanel const& card, wux::UIElement const& content) {
    wuxc::Border line;
    line.Child(content);
    line.BorderBrush(Shade(20));
    line.BorderThickness({0, card.Children().Size() ? 1.0 : 0.0, 0, 0});
    card.Children().Append(line);
}

void Row(wuxc::StackPanel const& card,
         PCWSTR glyph,
         const std::wstring& title,
         const std::wstring& info,
         wux::FrameworkElement const& control) {
    wuxc::Grid grid = RowContent(glyph, title, info, control);
    grid.Padding({16, 8, 16, 8});
    AddToCard(card, grid);
}

// A row which is clickable as a whole.
wuxc::Button ClickRow(wuxc::StackPanel const& card,
                      PCWSTR glyph,
                      const std::wstring& title,
                      const std::wstring& info) {
    wuxc::Button button;
    button.Content(RowContent(glyph, title, info, Glyph(L"\uE76C", 12)));
    button.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    button.HorizontalContentAlignment(wux::HorizontalAlignment::Stretch);
    StyleButton(button, true);
    button.CornerRadius({7, 7, 7, 7});
    button.Padding({16, 8, 16, 8});
    AddToCard(card, button);
    return button;
}

// ---------------------------------------------------------------------------
// Shortcut recorder (as in Per-App Themes)
// ---------------------------------------------------------------------------

HHOOK g_keyHook;
HWND g_recordTarget;
int g_recording;  // hotkey id being recorded, or 0
UINT g_recordMods;

void StopRecording() {
    if (g_keyHook)
        UnhookWindowsHookEx(g_keyHook);
    g_keyHook = nullptr;
    g_recording = 0;
}

LRESULT CALLBACK KeyboardProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code != HC_ACTION || !g_recording) {
        return CallNextHookEx(nullptr, code, wParam, lParam);
    }
    DWORD key = ((KBDLLHOOKSTRUCT*)lParam)->vkCode;
    bool down = wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN;
    UINT mod = key == VK_LWIN || key == VK_RWIN           ? MOD_WIN
               : key == VK_LCONTROL || key == VK_RCONTROL ? MOD_CONTROL
               : key == VK_LMENU || key == VK_RMENU       ? MOD_ALT
               : key == VK_LSHIFT || key == VK_RSHIFT     ? MOD_SHIFT
                                                          : 0;
    if (mod) {
        g_recordMods = down ? g_recordMods | mod : g_recordMods & ~mod;
    } else if (down) {
        // Shift alone isn't enough, it would take over normal typing.
        bool usable = g_recordMods & (MOD_WIN | MOD_CONTROL | MOD_ALT);
        if (key == VK_ESCAPE || usable) {
            PostMessageW(g_recordTarget, kRecordedMessage,
                         key == VK_ESCAPE ? 0 : MAKELONG(key, g_recordMods),
                         g_recording);
            g_recording = 0;  // Unhooked by the message.
        }
    }
    return 1;
}

void StartRecording(int id) {
    StopRecording();
    // Registered shortcuts would fire instead of being recorded.
    UnregisterHotKey(nullptr, kAddHotkeyId);
    UnregisterHotKey(nullptr, kOpenHotkeyId);
    g_recording = id;
    g_recordTarget = g_window ? g_window : g_settingsWindow;
    g_recordMods = 0;
    g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc,
                                  GetModuleHandleW(nullptr), 0);
}

// The text for a recorded key, in the format of ParseHotkey().
std::wstring KeyName(UINT vk) {
    if ((vk >= 'A' && vk <= 'Z') || (vk >= '0' && vk <= '9')) {
        return std::wstring(1, (wchar_t)vk);
    }
    if (vk >= VK_F1 && vk <= VK_F24) {
        return L"F" + std::to_wstring(vk - VK_F1 + 1);
    }
    for (PCWSTR name :
         {L"Space", L"Tab", L"Enter", L"Backspace", L"Insert", L"Delete",
          L"Home", L"End", L"PageUp", L"PageDown", L"Up", L"Down", L"Left",
          L"Right", L"Pause", L"ScrollLock", L"PrintScreen"}) {
        if (VirtualKeyFromName(TrimAndLower(name)) == vk)
            return name;
    }
    return L"";
}

void FinishRecording(UINT value, int id) {
    StopRecording();
    UINT vk = LOWORD(value);
    UINT mods = HIWORD(value);
    std::wstring key = value ? KeyName(vk) : L"";
    if (!key.empty()) {
        std::wstring text;
        if (mods & MOD_WIN)
            text += L"Win+";
        if (mods & MOD_CONTROL)
            text += L"Ctrl+";
        if (mods & MOD_ALT)
            text += L"Alt+";
        if (mods & MOD_SHIFT)
            text += L"Shift+";
        text += key;
        (id == kAddHotkeyId ? g_addHotkeyText : g_openHotkeyText) = text;
        Wh_SetStringValue(id == kAddHotkeyId ? L"addHotkey" : L"openHotkey",
                          text.c_str());
    }
    ReregisterHotkeys();
    PostRebuild();
}

bool IsWindows11() {
    using RtlGetVersionFn = LONG(WINAPI*)(OSVERSIONINFOW*);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    auto getVersion =
        ntdll ? (RtlGetVersionFn)GetProcAddress(ntdll, "RtlGetVersion")
              : nullptr;
    OSVERSIONINFOW info = {sizeof(info)};
    return getVersion && getVersion(&info) == 0 && info.dwBuildNumber >= 22000;
}

// ---------------------------------------------------------------------------
// XAML window: pages
// ---------------------------------------------------------------------------

void RulesEdited() {
    RulesChanged();
    PostRebuild();
}

void SelectPage(int page) {
    g_page = page;
    PostRebuild();
}

wuxc::Button TextButton(Text text) {
    wuxc::Button button;
    StyleButton(button);
    button.Content(winrt::box_value(winrt::hstring(GetText(text))));
    button.Padding({16, 5, 16, 6});
    return button;
}

wuxc::TextBlock Info(const std::wstring& text) {
    wuxc::TextBlock block = Label(text, 12);
    block.Opacity(0.6);
    return block;
}

// The Windows 11 switch, system XAML only has the older one.
wuxc::Grid Switch(bool initial, std::function<void(bool)> onChange) {
    bool dark = UiDark();
    wuxc::Grid sw;
    sw.Width(40);
    sw.Height(20);
    sw.Background(Brush(0, 0, 0, 0));
    wuxc::Border track;
    track.CornerRadius({10, 10, 10, 10});
    track.BorderThickness({1, 1, 1, 1});
    wuxs::Ellipse knob;
    knob.Width(12);
    knob.Height(12);
    knob.HorizontalAlignment(wux::HorizontalAlignment::Left);
    knob.VerticalAlignment(wux::VerticalAlignment::Center);
    sw.Children().Append(track);
    sw.Children().Append(knob);

    auto state = std::make_shared<bool>(initial);
    auto paint = [=](bool on) {
        knob.Margin({on ? 24.0 : 4.0, 0, 0, 0});
        if (on) {
            wuxm::SolidColorBrush accent = Accent();
            Color c = accent.Color();
            bool light = (c.R * 299 + c.G * 587 + c.B * 114) / 1000 > 160;
            track.Background(accent);
            track.BorderBrush(accent);
            knob.Fill(light ? Brush(255, 0, 0, 0) : Brush(255, 255, 255, 255));
        } else {
            track.Background(Brush(0, 0, 0, 0));
            track.BorderBrush(dark ? Brush(160, 255, 255, 255)
                                   : Brush(140, 0, 0, 0));
            knob.Fill(dark ? Brush(220, 255, 255, 255) : Brush(210, 0, 0, 0));
        }
    };
    paint(initial);
    sw.Tapped([state, paint, onChange](auto&&, auto const&) {
        *state = !*state;
        paint(*state);
        onChange(*state);
    });
    return sw;
}

// A number field which applies its value on Enter or when it loses focus.
wuxc::TextBox NumberBox(int value, std::function<void(int)> onChange) {
    wuxc::TextBox box;
    StyleTextBox(box);
    box.Width(91);
    box.MaxLength(6);
    box.Text(std::to_wstring(value));
    auto last = std::make_shared<int>(value);
    auto apply = [last, onChange](wuxc::TextBox const& field) {
        std::wstring text{field.Text()};
        wchar_t* end = nullptr;
        long number = wcstol(text.c_str(), &end, 10);
        if (text.empty() || *end) {
            field.Text(std::to_wstring(*last));
        } else if (number != *last) {
            *last = (int)number;
            onChange(*last);
        }
    };
    box.LostFocus([apply](auto const& sender, auto const&) {
        apply(sender.template as<wuxc::TextBox>());
    });
    box.KeyDown([apply](auto const& sender, auto const& args) {
        if (args.Key() == winrt::Windows::System::VirtualKey::Enter) {
            apply(sender.template as<wuxc::TextBox>());
        }
    });
    return box;
}

wuxc::StackPanel Pair(wux::FrameworkElement const& first,
                      wux::FrameworkElement const& second) {
    wuxc::StackPanel panel;
    panel.Orientation(wuxc::Orientation::Horizontal);
    panel.Spacing(8);
    panel.Children().Append(first);
    panel.Children().Append(second);
    return panel;
}

void EditRule(int index, int Rule::* member, int value);

bool ParseColor(const std::wstring& text, COLORREF* color) {
    if (text.size() != 7 || text[0] != L'#')
        return false;
    wchar_t* end = nullptr;
    unsigned long rgb = wcstoul(text.c_str() + 1, &end, 16);
    if (*end)
        return false;
    *color = RGB((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
    return true;
}

// The color picker's own text fields have the old look, so it gets ours. Values
// apply while typing, because closing the flyout doesn't wait for the field.
wux::UIElement PickerPanel(wuxc::ColorPicker const& picker) {
    picker.IsHexInputVisible(false);
    picker.IsColorChannelTextInputVisible(false);

    wuxc::StackPanel fields;
    fields.Orientation(wuxc::Orientation::Horizontal);
    fields.Spacing(8);
    fields.Margin({0, 12, 0, 0});
    std::vector<wuxc::TextBox> boxes;
    for (PCWSTR name : {L"Hex", L"R", L"G", L"B"}) {
        wuxc::StackPanel field;
        field.Spacing(4);
        field.Children().Append(Label(name, 12));
        wuxc::TextBox box;
        StyleTextBox(box);
        box.Width(boxes.empty() ? 108 : 60);
        box.MaxLength(boxes.empty() ? 7 : 3);
        field.Children().Append(box);
        fields.Children().Append(field);
        boxes.push_back(box);
    }

    auto show = [](std::vector<wuxc::TextBox> const& list, Color c) {
        WCHAR hex[8];
        swprintf_s(hex, L"#%02X%02X%02X", c.R, c.G, c.B);
        const std::wstring values[] = {hex, std::to_wstring(c.R),
                                       std::to_wstring(c.G),
                                       std::to_wstring(c.B)};
        for (int i = 0; i < 4; i++) {
            // Don't overwrite what is being typed.
            if (list[i].FocusState() == wux::FocusState::Unfocused) {
                list[i].Text(values[i]);
            }
        }
    };
    show(boxes, picker.Color());
    picker.ColorChanged([boxes, show](auto&&, auto const& args) {
        show(boxes, args.NewColor());
    });

    winrt::weak_ref<wuxc::ColorPicker> weak = picker;
    for (int i = 0; i < 4; i++) {
        boxes[i].TextChanged([weak, i](auto const& sender, auto&&) {
            auto box = sender.template as<wuxc::TextBox>();
            auto target = weak.get();
            if (!target || box.FocusState() == wux::FocusState::Unfocused) {
                return;
            }
            std::wstring text{box.Text()};
            Color c = target.Color();
            if (i == 0) {
                if (!text.empty() && text[0] != L'#')
                    text = L"#" + text;
                COLORREF rgb;
                if (!ParseColor(text, &rgb))
                    return;
                c = {255, GetRValue(rgb), GetGValue(rgb), GetBValue(rgb)};
            } else {
                wchar_t* end = nullptr;
                unsigned long value = wcstoul(text.c_str(), &end, 10);
                if (text.empty() || *end || value > 255)
                    return;
                (i == 1 ? c.R : i == 2 ? c.G : c.B) = (uint8_t)value;
            }
            target.Color(c);
        });
    }

    wuxc::StackPanel panel;
    panel.Padding({8, 8, 8, 8});
    panel.Children().Append(picker);
    panel.Children().Append(fields);
    return panel;
}

// Swatch which opens the color picker; the color applies when it closes.
wux::FrameworkElement ColorButton(COLORREF rgb,
                                  std::function<void(COLORREF)> apply) {
    Color current{255, GetRValue(rgb), GetGValue(rgb), GetBValue(rgb)};
    wuxc::Border swatch;
    swatch.Width(28);
    swatch.Height(20);
    swatch.CornerRadius({4, 4, 4, 4});
    swatch.Background(wuxm::SolidColorBrush(current));

    wuxc::ColorPicker picker;
    picker.IsAlphaEnabled(false);
    picker.Color(current);
    wuxc::Flyout flyout = ListFlyout();
    flyout.Content(PickerPanel(picker));
    flyout.Closed([picker, rgb, apply](auto&&, auto&&) {
        Color c = picker.Color();
        if (RGB(c.R, c.G, c.B) != rgb) {
            apply(RGB(c.R, c.G, c.B));
            PostRebuild();
        }
    });

    wuxc::Button button;
    button.Content(swatch);
    button.Flyout(flyout);
    StyleButton(button);
    button.Padding({6, 5, 6, 6});
    return button;
}

std::wstring Percent(int value) {
    return std::to_wstring(value) + L" %";
}

wuxc::StackPanel OpacitySlider(int index, int value) {
    wuxc::TextBlock label = Label(Percent(value), 13);
    label.Width(44);
    wuxc::Slider slider;
    slider.Minimum(1);
    slider.Maximum(100);
    slider.Width(180);
    slider.Value(value);
    slider.ValueChanged([index, label](auto&&, auto const& args) {
        int percent = (int)(args.NewValue() + 0.5);
        label.Text(Percent(percent));
        EditDimOpacity(index, percent);
    });
    return Pair(slider, label);
}

void DimSection(wuxc::StackPanel const& page, int index, const Rule& r) {
    wuxc::StackPanel card = Section(page, GetText(Text::kDimming));
    Row(card, L"\uE706", GetText(Text::kDimAround), L"",
        Switch(r.dim, [index](bool on) {
            EditDim(index, &Rule::dim, on);
            PostRebuild();
        }));
    if (!r.dim)
        return;
    Row(card, L"\uE790", GetText(Text::kColor), L"",
        ColorButton((COLORREF)r.dimColor, [index](COLORREF color) {
            EditDim(index, &Rule::dimColor, (int)color);
        }));
    Row(card, L"\uE7B3", GetText(Text::kOpacity), L"",
        OpacitySlider(index, r.dimOpacity));
    Row(card, L"\uF5EF", GetText(Text::kAcrylicEffect), L"",
        Switch(r.dimAcrylic, [index](bool on) {
            EditDim(index, &Rule::dimAcrylic, on);
            PostRebuild();
        }));
}

void RulePage(wuxc::StackPanel const& page) {
    int index = g_page;
    Rule r = g_rules[index];
    wuxc::StackPanel card = Section(page, GetText(Text::kRule));
    auto change = [index](auto member, int value, bool rebuild) {
        if (index >= (int)g_rules.size())
            return;
        g_rules[index].*member = value;
        RulesChanged();
        if (rebuild)
            PostRebuild();
    };

    Row(card, L"\uE740", GetText(Text::kBorderless), L"",
        Switch(r.borderless, [index](bool on) {
            if (index >= (int)g_rules.size())
                return;
            g_rules[index].borderless = on;
            RulesChanged();
        }));

    std::vector<std::wstring> monitors = {GetText(Text::kCurrent),
                                          GetText(Text::kPrimary)};
    for (size_t i = 1; i <= GetMonitors().size(); i++) {
        monitors.push_back(L"Monitor " + std::to_wstring(i));
    }
    int monitor = r.monitor == kMonitorPrimary ? 1
                  : r.monitor > 0              ? r.monitor + 1
                                               : 0;
    Row(card, L"\uE7F4", GetText(Text::kMonitor), L"",
        Dropdown(monitors, monitor, [change](int i) {
            change(&Rule::monitor,
                   i == 1  ? kMonitorPrimary
                   : i > 1 ? i - 1
                           : kMonitorCurrent,
                   false);
        }));

    Row(card, L"\uE9A6", GetText(Text::kSize), L"",
        Dropdown({GetText(Text::kUnchanged), GetText(Text::kFill),
                  GetText(Text::kCustom)},
                 r.sizeMode,
                 [change](int i) { change(&Rule::sizeMode, i, true); }));
    if (r.sizeMode == kSizeCustom) {
        Row(card, L"\uE7C2", GetText(Text::kSize), L"px",
            Pair(NumberBox(r.width,
                           [change](int v) {
                               change(&Rule::width, v < 200 ? 200 : v, false);
                           }),
                 NumberBox(r.height, [change](int v) {
                     change(&Rule::height, v < 150 ? 150 : v, false);
                 })));
    }
    if (r.sizeMode != kSizeFill) {
        Row(card, L"position", GetText(Text::kPosition), L"",
            Dropdown({GetText(Text::kUnchanged), GetText(Text::kCentered),
                      GetText(Text::kCustom)},
                     r.posMode,
                     [change](int i) { change(&Rule::posMode, i, true); }));
        if (r.posMode == kPosCustom) {
            Row(card, L"position", GetText(Text::kPosition), L"X / Y",
                Pair(NumberBox(r.x,
                               [change](int v) { change(&Rule::x, v, false); }),
                     NumberBox(r.y, [change](int v) {
                         change(&Rule::y, v, false);
                     })));
        }
    }

    DimSection(page, index, r);

    wuxc::Button remove = TextButton(Text::kRemove);
    remove.Margin({0, 16, 0, 0});
    remove.Click([index](auto&&, auto&&) {
        if (index >= (int)g_rules.size())
            return;
        g_rules.erase(g_rules.begin() + index);
        g_page = kAppsPage;
        RulesEdited();
    });
    page.Children().Append(remove);
}

void ShowRunningFlyout(wuxc::Button const& anchor) {
    auto apps = std::make_shared<std::vector<RunningApp>>();
    EnumWindows(CollectRunningProc, reinterpret_cast<LPARAM>(apps.get()));
    if (apps->empty())
        return;
    std::vector<std::wstring> labels;
    for (const auto& app : *apps) {
        labels.push_back(app.title + L"  (" + app.exe + L")");
    }
    wuxc::Flyout fly = ListFlyout();
    winrt::weak_ref<wuxc::Flyout> weak = fly;
    fly.Content(List(labels, -1, 380, [apps, weak](int i) {
        if (auto f = weak.get())
            f.Hide();
        AddRule((*apps)[i].exe);
    }));
    fly.ShowAt(anchor);
}

void ShowManualEntry(wuxc::Button const& anchor) {
    wuxc::Flyout fly = ListFlyout();
    winrt::weak_ref<wuxc::Flyout> weak = fly;
    wuxc::StackPanel panel;
    panel.Width(300);
    panel.Spacing(8);
    panel.Padding({8, 8, 8, 8});
    panel.Children().Append(Info(GetText(Text::kExeHint)));
    wuxc::TextBox box;
    StyleTextBox(box);
    box.MaxLength(260);
    panel.Children().Append(box);
    wuxc::Button add = TextButton(Text::kAdd);
    add.HorizontalAlignment(wux::HorizontalAlignment::Right);
    panel.Children().Append(add);

    auto confirm = [box, weak]() {
        std::wstring name{box.Text()};
        size_t first = name.find_first_not_of(L" \t");
        if (first == std::wstring::npos)
            return;
        name = name.substr(first, name.find_last_not_of(L" \t") - first + 1);
        if (auto f = weak.get())
            f.Hide();
        if (!AddRule(name))
            MessageBeep(MB_ICONERROR);
    };
    box.KeyDown([confirm](auto&&, auto const& args) {
        if (args.Key() == winrt::Windows::System::VirtualKey::Enter)
            confirm();
    });
    add.Click([confirm](auto&&, auto&&) { confirm(); });
    fly.Opened(
        [box](auto&&, auto&&) { box.Focus(wux::FocusState::Programmatic); });
    fly.Content(panel);
    fly.ShowAt(anchor);
}

// A row which opens the rule, with a switch to turn the rule on and off. The
// switch lies on top of the button rather than inside it, so using it doesn't
// open the rule.
void AppRow(wuxc::StackPanel const& list, int index) {
    wuxc::Button button =
        ClickRow(list, L"\uECAA", g_rules[index].exe, L"");
    button.Click([index](auto&&, auto&&) { SelectPage(index); });

    wuxc::Grid toggle = Switch(g_rules[index].enabled, [index](bool on) {
        // No rebuild: the switch paints itself, and the list keeps its place.
        SetRuleEnabled(index, on);
    });
    toggle.HorizontalAlignment(wux::HorizontalAlignment::Right);
    toggle.VerticalAlignment(wux::VerticalAlignment::Center);
    toggle.Margin({0, 0, 48, 0});

    // ClickRow wrapped the button in the line between the rows.
    auto line = list.Children()
                    .GetAt(list.Children().Size() - 1)
                    .as<wuxc::Border>();
    wuxc::Grid row;
    line.Child(row);
    row.Children().Append(button);
    row.Children().Append(toggle);
}

void AppsPage(wuxc::StackPanel const& page) {
    wuxc::StackPanel add = Section(page, GetText(Text::kAdd));
    ClickRow(add, L"pick", GetText(Text::kPick), L"").Click([](auto&&, auto&&) {
        StartPick(g_window);
    });
    wuxc::Button running =
        ClickRow(add, L"\uE737", GetText(Text::kRunning), L"");
    running.Click([](winrt::Windows::Foundation::IInspectable const& sender,
                     wux::RoutedEventArgs const&) {
        ShowRunningFlyout(sender.as<wuxc::Button>());
    });
    wuxc::Button manual = ClickRow(add, L"\uE70F", GetText(Text::kManual), L"");
    manual.Click([](winrt::Windows::Foundation::IInspectable const& sender,
                    wux::RoutedEventArgs const&) {
        ShowManualEntry(sender.as<wuxc::Button>());
    });

    wuxc::StackPanel list = Section(page, GetText(Text::kApps));
    if (g_rules.empty()) {
        Row(list, L"\uE946", GetText(Text::kNoApps), L"", nullptr);
    }
    for (int i = 0; i < (int)g_rules.size(); i++) {
        AppRow(list, i);
    }
}

void StoredDropdown(wuxc::StackPanel const& card,
                    PCWSTR glyph,
                    Text title,
                    PCWSTR key,
                    const std::vector<std::wstring>& items) {
    Row(card, glyph, GetText(title), L"",
        Dropdown(items, Wh_GetIntValue(key, 0), [key](int i) {
            Wh_SetIntValue(key, i);
            if (wcscmp(key, L"language") == 0)
                g_language = i;
            PostRebuild();
        }));
}

void AppearancePage(wuxc::StackPanel const& page) {
    wuxc::StackPanel card = Section(page, GetText(Text::kConfigWindow));
    StoredDropdown(
        card, L"brush", Text::kTheme, L"uiTheme",
        {GetText(Text::kSystem), GetText(Text::kLight), GetText(Text::kDark)});
    StoredDropdown(card, L"\uF5EF", Text::kMaterial, L"uiMaterial",
                   {L"Mica", GetText(Text::kAcrylic), GetText(Text::kSolid)});
    StoredDropdown(card, L"\uF2B7", Text::kLanguage, L"language",
                   {GetText(Text::kSystem), L"English", L"Deutsch", L"Italiano",
                    L"Español", L"Français"});
}

wuxc::Button KeyButton(int id) {
    wuxc::Button button;
    StyleButton(button);
    button.MinWidth(190);
    button.Padding({11, 5, 11, 6});
    button.Content(winrt::box_value(winrt::hstring(
        id == kAddHotkeyId ? g_addHotkeyText : g_openHotkeyText)));
    button.Click([id](auto const& sender, auto&&) {
        StartRecording(id);
        sender.template as<wuxc::Button>().Content(
            winrt::box_value(winrt::hstring(GetText(Text::kPressKeys))));
    });
    return button;
}

void ShortcutsPage(wuxc::StackPanel const& page) {
    wuxc::StackPanel keys = Section(page, GetText(Text::kConfigWindow));
    wuxc::TextBlock current = Label(g_openHotkeyText);
    current.Opacity(0.7);
    Row(keys, L"\uE765", GetText(Text::kOpenHotkey),
        GetText(g_openShortcutTaken ? Text::kInUse : Text::kOpenInfo), current);
    Row(keys, L"pick", GetText(Text::kAddHotkey), L"", KeyButton(kAddHotkeyId));
}

// The same effect Windows uses for Mica and Acrylic, over the solid color which
// Windows shows while a window is inactive. So it matches the title bar.
wux::UIElement BuildBackground() {
    bool dark = UiDark();
    int material = Wh_GetIntValue(L"uiMaterial", 0);
    BYTE base = dark ? 32 : 243;
    wuxc::Grid back;
    back.Background(Brush(255, base, base, base));
    g_sprite = nullptr;
    if (material == 2)
        return back;
    try {
        wuxc::Border host;
        auto compositor =
            wuxh::ElementCompositionPreview::GetElementVisual(host)
                .Compositor();
        auto brush = MakeXsMicaBrush(
            compositor, GetXsMaterialRecipe(material == 0 ? 2 : 3, !dark),
            material == 1);
        if (brush) {
            g_sprite = compositor.CreateSpriteVisual();
            g_sprite.RelativeSizeAdjustment({1.0f, 1.0f});
            g_sprite.Brush(brush);
            g_sprite.Opacity(GetForegroundWindow() == g_window ? 1.0f : 0.0f);
            wuxh::ElementCompositionPreview::SetElementChildVisual(host,
                                                                   g_sprite);
            back.Children().Append(host);
        }
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"Backdrop effect not available: %s", error.message().c_str());
    }
    return back;
}

// The title bar shows the title but no icon, the taskbar keeps the icon.
void HideTitleBarIcon(HWND hwnd) {
    using SetAttributeFn = HRESULT(WINAPI*)(HWND, int, void*, DWORD);
    HMODULE theme =
        LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto set =
        theme ? (SetAttributeFn)GetProcAddress(theme, "SetWindowThemeAttribute")
              : nullptr;
    if (!set)
        return;
    struct {
        DWORD flags, mask;
    } options{2, 3};  // WTNCA_NODRAWICON
    set(hwnd, 1 /*WTA_NONCLIENT*/, &options, sizeof(options));
}

// The mod's icon is drawn at runtime: the four corners of a fullscreen symbol
// around a borderless window, on a blue tile. All measures are whole pixels, so
// the edges stay sharp in the small taskbar sizes.
DWORD AppIconPixel(int px, int py, int size) {
    auto part = [size](int percent) { return (size * percent + 50) / 100; };
    int margin = part(17);
    int stroke = part(10) < 2 ? 2 : part(10);
    int arm = part(22);
    int insetX = margin + stroke + (part(7) < 1 ? 1 : part(7));
    int insetY = insetX + part(3);
    float radius = size * 0.22f;

    // Mirrored into the top left quarter, as the symbol is symmetric.
    int qx = px < size - 1 - px ? px : size - 1 - px;
    int qy = py < size - 1 - py ? py : size - 1 - py;
    bool corner = qx >= margin && qy >= margin &&
                  ((qy < margin + stroke && qx < margin + arm) ||
                   (qx < margin + stroke && qy < margin + arm));
    bool window = qx >= insetX && qy >= insetY;

    // 4x4 samples per pixel for smooth round corners of the tile.
    int covered = 0;
    for (int i = 0; i < 16; i++) {
        int column = i % 4;
        int row = i / 4;
        float x = qx + (column + 0.5f) / 4;
        float y = qy + (row + 0.5f) / 4;
        float dx = x < radius ? radius - x : 0;
        float dy = y < radius ? radius - y : 0;
        if (dx * dx + dy * dy <= radius * radius)
            covered++;
    }

    // Top to bottom from #2B90E0 to #00508F.
    int t = size > 1 ? py * 255 / (size - 1) : 0;
    DWORD red = 0x2B - 0x2B * t / 255;
    DWORD green = 0x90 - (0x90 - 0x50) * t / 255;
    DWORD blue = 0xE0 - (0xE0 - 0x8F) * t / 255;
    if (corner || window)
        red = green = blue = 0xFF;

    DWORD alpha = covered * 255 / 16;
    return (alpha << 24) | (red << 16) | (green << 8) | blue;
}

HICON CreateAppIcon(int size) {
    BITMAPINFO info = {};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), size, -size, 1, 32, BI_RGB};
    DWORD* pixels = nullptr;
    HBITMAP color = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS,
                                     (void**)&pixels, nullptr, 0);
    if (!color)
        return LoadIconW(nullptr, IDI_APPLICATION);

    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++)
            pixels[y * size + x] = AppIconPixel(x, y, size);
    }

    HBITMAP mask = CreateBitmap(size, size, 1, 1, nullptr);
    ICONINFO icon = {TRUE, 0, 0, mask, color};
    HICON result = CreateIconIndirect(&icon);
    DeleteObject(mask);
    DeleteObject(color);
    return result;
}

HICON g_iconBig, g_iconSmall;

// A separate app ID gives the window its own taskbar button instead of being
// grouped with File Explorer.
void SetWindowIdentity(HWND hwnd) {
    constexpr PROPERTYKEY kAppId = {
        {0x9F4C2855,
         0x9F79,
         0x4B39,
         {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}},
        5};
    IPropertyStore* store = nullptr;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&store)))) {
        WCHAR id[] = L"TomberWolf.BorderlessFullscreen";
        PROPVARIANT value = {};
        value.vt = VT_LPWSTR;
        value.pwszVal = id;
        store->SetValue(kAppId, value);
        store->Release();
    }
    SendMessageW(hwnd, WM_SETICON, ICON_BIG, (LPARAM)g_iconBig);
    SendMessageW(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)g_iconSmall);
}

void NavItem(wuxc::StackPanel const& list,
             PCWSTR glyph,
             Text title,
             int page,
             bool selected) {
    wuxc::StackPanel content;
    content.Orientation(wuxc::Orientation::Horizontal);
    wuxc::Border pill;
    pill.Width(3);
    pill.Height(16);
    pill.CornerRadius({2, 2, 2, 2});
    pill.Margin({0, 0, 10, 0});
    if (selected)
        pill.Background(Accent());
    content.Children().Append(pill);
    wuxc::FontIcon icon = Glyph(glyph);
    icon.Margin({0, 0, 14, 0});
    content.Children().Append(icon);
    content.Children().Append(Label(GetText(title)));

    wuxc::Button button;
    button.Content(content);
    button.Height(36);
    button.Margin({8, 2, 8, 2});
    button.Padding({2, 0, 8, 0});
    StyleButton(button, true);
    button.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    button.HorizontalContentAlignment(wux::HorizontalAlignment::Left);
    button.Background(Shade(selected ? 10 : 0));
    button.Click([page](auto&&, auto&&) { SelectPage(page); });
    list.Children().Append(button);
}

void NavHeading(wuxc::StackPanel const& list, Text title) {
    wuxc::TextBlock head = Label(GetText(title), 12);
    head.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
    head.Opacity(0.6);
    head.Margin({22, 14, 0, 6});
    list.Children().Append(head);
}

wux::UIElement BuildSidebar() {
    wuxc::StackPanel list;
    NavHeading(list, Text::kRule);
    NavItem(list, L"\uE71D", Text::kApps, kAppsPage,
            g_page == kAppsPage || g_page >= 0);
    NavHeading(list, Text::kConfigWindow);
    NavItem(list, L"\uE790", Text::kAppearance, kAppearancePage,
            g_page == kAppearancePage);
    NavItem(list, L"\uE765", Text::kShortcuts, kShortcutsPage,
            g_page == kShortcutsPage);
    return list;
}

void RefreshUiSettings() {
    DWORD light = 1;
    DWORD size = sizeof(light);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                 L"Personalize",
                 L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light,
                 &size);
    int theme = Wh_GetIntValue(L"uiTheme", 0);
    g_uiDark = theme ? theme == 2 : !light;
}

void Rebuild() {
    if (!g_source)
        return;
    RefreshUiSettings();
    try {
        BOOL dark = UiDark();
        DwmSetWindowAttribute(g_window, kAttrDark, &dark, sizeof(dark));
        int material = Wh_GetIntValue(L"uiMaterial", 0);
        DWORD type = material == 0 ? 2 : material == 1 ? 3 : 1;
        DwmSetWindowAttribute(g_window, kAttrBackdrop, &type, sizeof(type));
        // No separate title bar color, so that the material continues there.
        COLORREF caption = material != 2 ? 0xFFFFFFFE
                           : dark        ? RGB(32, 32, 32)
                                         : RGB(243, 243, 243);
        DwmSetWindowAttribute(g_window, kAttrCaption, &caption,
                              sizeof(caption));
        SetWindowTextW(g_window, GetText(Text::kTitle).c_str());

        if (g_page >= (int)g_rules.size())
            g_page = kAppsPage;

        wuxc::Grid root;
        root.RequestedTheme(dark ? wux::ElementTheme::Dark
                                 : wux::ElementTheme::Light);
        wuxc::ColumnDefinition left, right;
        left.Width({220, wux::GridUnitType::Pixel});
        right.Width({1, wux::GridUnitType::Star});
        root.ColumnDefinitions().Append(left);
        root.ColumnDefinitions().Append(right);

        wux::UIElement back = BuildBackground();
        wuxc::Grid::SetColumnSpan(back.as<wux::FrameworkElement>(), 2);
        root.Children().Append(back);
        root.Children().Append(BuildSidebar());

        wuxc::StackPanel page;
        page.Margin({24, 8, 24, 24});
        page.MaxWidth(760);
        if (g_page >= 0) {
            wuxc::Button crumb;
            crumb.Content(winrt::box_value(
                winrt::hstring(std::wstring(L"‹  ") + GetText(Text::kApps))));
            StyleButton(crumb, true);
            crumb.Padding({6, 4, 8, 4});
            crumb.Click([](auto&&, auto&&) { SelectPage(kAppsPage); });
            page.Children().Append(crumb);
        }
        std::wstring title =
            g_page >= 0                 ? g_rules[g_page].exe
            : g_page == kAppearancePage ? GetText(Text::kAppearance)
            : g_page == kShortcutsPage  ? GetText(Text::kShortcuts)
                                        : GetText(Text::kApps);
        wuxc::TextBlock head = Label(title, 28);
        head.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
        page.Children().Append(head);

        if (g_page >= 0) {
            RulePage(page);
        } else if (g_page == kAppearancePage) {
            AppearancePage(page);
        } else if (g_page == kShortcutsPage) {
            ShortcutsPage(page);
        } else {
            page.Children().Append(Info(GetText(Text::kAppsInfo)));
            AppsPage(page);
        }
        wuxc::ScrollViewer scroll;
        scroll.Content(page);
        // Rebuilding the page which is already shown keeps its position.
        static int shownPage;
        double offset = 0;
        if (auto old = g_source.Content().try_as<wuxc::Grid>();
            old && shownPage == g_page && old.Children().Size()) {
            auto last = old.Children().GetAt(old.Children().Size() - 1);
            if (auto viewer = last.try_as<wuxc::ScrollViewer>())
                offset = viewer.VerticalOffset();
        }
        shownPage = g_page;
        if (offset > 0) {
            scroll.Loaded([offset](auto const& sender, auto&&) {
                sender.template as<wuxc::ScrollViewer>().ChangeView(
                    nullptr, offset, nullptr, true);
            });
        }
        wuxc::Grid::SetColumn(scroll, 1);
        root.Children().Append(scroll);
        g_source.Content(root);
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"Building the window failed: 0x%08X %s",
               (unsigned)error.code().value, error.message().c_str());
    }
}

LRESULT CALLBACK XamlWindowProc(HWND hwnd,
                                UINT msg,
                                WPARAM wParam,
                                LPARAM lParam) {
    switch (msg) {
        case WM_SIZE:
            if (g_island) {
                MoveWindow(g_island, 0, 0, LOWORD(lParam), HIWORD(lParam),
                           TRUE);
            }
            return 0;
        case WM_ACTIVATE:
            if (g_sprite) {
                g_sprite.Opacity(LOWORD(wParam) == WA_INACTIVE ? 0.0f : 1.0f);
            }
            if (LOWORD(wParam) == WA_INACTIVE && g_keyHook) {
                StopRecording();
                ReregisterHotkeys();
                PostRebuild();
            }
            break;
        case WM_SETFOCUS:
            if (g_island)
                SetFocus(g_island);
            return 0;
        case kRebuildMessage:
            Rebuild();
            return 0;
        case kRecordedMessage:
            FinishRecording((UINT)wParam, (int)lParam);
            return 0;
        case WM_SETTINGCHANGE:
            // The system switched between light and dark.
            if (lParam && wcscmp((PCWSTR)lParam, L"ImmersiveColorSet") == 0) {
                PostRebuild();
            }
            break;
        case WM_GETMINMAXINFO: {
            int dpi = GetDpiForWindow(hwnd);
            ((MINMAXINFO*)lParam)->ptMinTrackSize = {MulDiv(760, dpi, 96),
                                                     MulDiv(520, dpi, 96)};
            return 0;
        }
        case WM_DPICHANGED: {
            RECT* r = (RECT*)lParam;
            SetWindowPos(hwnd, nullptr, r->left, r->top, r->right - r->left,
                         r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
            return 0;
        }
        case WM_DESTROY:
            if (g_keyHook) {
                StopRecording();
                ReregisterHotkeys();
            }
            g_sprite = nullptr;
            if (g_source)
                g_source.Close();
            g_source = nullptr;
            g_island = nullptr;
            g_window = nullptr;
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// Fluent cursor-hover and the position icon as drawing commands.
constexpr float kCursorShape[] = {
    0,      2.00f,  7.75f,  2,      2.00f,  7.39f,  2.07f,  7.03f,  2.21f,
    6.70f,  2,      2.35f,  6.37f,  2.55f,  6.06f,  2.81f,  5.81f,  2,
    3.06f,  5.55f,  3.37f,  5.35f,  3.70f,  5.21f,  2,      4.03f,  5.07f,
    4.39f,  5.00f,  4.75f,  5.00f,  1,      23.25f, 5.00f,  2,      23.61f,
    5.00f,  23.97f, 5.07f,  24.30f, 5.21f,  2,      24.63f, 5.35f,  24.94f,
    5.55f,  25.19f, 5.81f,  2,      25.45f, 6.06f,  25.65f, 6.37f,  25.79f,
    6.70f,  2,      25.93f, 7.03f,  26.00f, 7.39f,  26.00f, 7.75f,  1,
    26.00f, 19.25f, 2,      26.00f, 19.61f, 25.93f, 19.97f, 25.79f, 20.30f,
    2,      25.65f, 20.63f, 25.45f, 20.94f, 25.19f, 21.19f, 2,      24.94f,
    21.45f, 24.63f, 21.65f, 24.30f, 21.79f, 2,      23.97f, 21.93f, 23.61f,
    22.00f, 23.25f, 22.00f, 1,      23.18f, 22.00f, 2,      23.21f, 21.87f,
    23.24f, 21.74f, 23.25f, 21.61f, 2,      23.26f, 21.48f, 23.25f, 21.35f,
    23.23f, 21.22f, 2,      23.21f, 21.09f, 23.17f, 20.97f, 23.12f, 20.84f,
    2,      23.07f, 20.72f, 23.01f, 20.61f, 22.94f, 20.50f, 1,      23.25f,
    20.50f, 2,      23.94f, 20.50f, 24.50f, 19.94f, 24.50f, 19.25f, 1,
    24.50f, 7.75f,  2,      24.50f, 7.06f,  23.94f, 6.50f,  23.25f, 6.50f,
    1,      4.75f,  6.50f,  2,      4.06f,  6.50f,  3.50f,  7.06f,  3.50f,
    7.75f,  1,      3.50f,  19.25f, 2,      3.50f,  19.94f, 4.06f,  20.50f,
    4.75f,  20.50f, 1,      10.75f, 20.50f, 1,      10.75f, 22.00f, 1,
    4.75f,  22.00f, 2,      4.39f,  22.00f, 4.03f,  21.93f, 3.70f,  21.79f,
    2,      3.37f,  21.65f, 3.06f,  21.45f, 2.81f,  21.19f, 2,      2.55f,
    20.94f, 2.35f,  20.63f, 2.21f,  20.30f, 2,      2.07f,  19.97f, 2.00f,
    19.61f, 2.00f,  19.25f, 3,      0,      13.03f, 11.97f, 2,      12.93f,
    11.87f, 12.79f, 11.79f, 12.65f, 11.77f, 2,      12.50f, 11.74f, 12.35f,
    11.75f, 12.21f, 11.81f, 2,      12.08f, 11.86f, 11.96f, 11.96f, 11.88f,
    12.08f, 2,      11.79f, 12.21f, 11.75f, 12.35f, 11.75f, 12.50f, 1,
    11.75f, 25.25f, 2,      11.75f, 25.40f, 11.80f, 25.56f, 11.89f, 25.68f,
    2,      11.97f, 25.81f, 12.10f, 25.90f, 12.24f, 25.95f, 2,      12.39f,
    26.01f, 12.55f, 26.01f, 12.70f, 25.97f, 2,      12.84f, 25.93f, 12.98f,
    25.85f, 13.08f, 25.73f, 1,      16.47f, 21.66f, 2,      16.48f, 21.64f,
    16.50f, 21.63f, 16.52f, 21.62f, 2,      16.53f, 21.60f, 16.55f, 21.59f,
    16.57f, 21.59f, 2,      16.59f, 21.58f, 16.61f, 21.57f, 16.63f, 21.57f,
    2,      16.65f, 21.57f, 16.68f, 21.57f, 16.70f, 21.57f, 1,      21.39f,
    22.24f, 2,      21.55f, 22.26f, 21.71f, 22.24f, 21.85f, 22.16f, 2,
    21.99f, 22.09f, 22.10f, 21.97f, 22.17f, 21.83f, 2,      22.24f, 21.70f,
    22.26f, 21.53f, 22.24f, 21.38f, 2,      22.21f, 21.23f, 22.14f, 21.08f,
    22.03f, 20.97f, 3,      0,      13.25f, 23.18f, 1,      13.25f, 14.31f,
    1,      19.38f, 20.44f, 1,      16.91f, 20.09f, 2,      16.76f, 20.07f,
    16.61f, 20.06f, 16.46f, 20.08f, 2,      16.32f, 20.10f, 16.17f, 20.13f,
    16.03f, 20.19f, 2,      15.89f, 20.24f, 15.76f, 20.31f, 15.64f, 20.40f,
    2,      15.52f, 20.48f, 15.41f, 20.58f, 15.32f, 20.70f, 3,
};
constexpr float kPositionShape[] = {
    0,      12.00f, 22.00f, 1,      7.92f,  17.93f, 1,      9.03f,  16.82f,
    1,      11.25f, 19.05f, 1,      11.25f, 14.33f, 1,      12.75f, 14.33f,
    1,      12.75f, 19.05f, 1,      14.97f, 16.82f, 1,      16.07f, 17.93f,
    1,      12.00f, 22.00f, 3,      0,      5.95f,  15.95f, 1,      2.00f,
    12.00f, 1,      5.97f,  8.03f,  1,      7.07f,  9.12f,  1,      4.95f,
    11.25f, 1,      9.67f,  11.25f, 1,      9.67f,  12.75f, 1,      4.95f,
    12.75f, 1,      7.05f,  14.85f, 1,      5.95f,  15.95f, 3,      0,
    18.05f, 15.95f, 1,      16.95f, 14.85f, 1,      19.05f, 12.75f, 1,
    14.35f, 12.75f, 1,      14.35f, 11.25f, 1,      19.05f, 11.25f, 1,
    16.95f, 9.15f,  1,      18.05f, 8.05f,  1,      22.00f, 12.00f, 1,
    18.05f, 15.95f, 3,      0,      11.25f, 9.65f,  1,      11.25f, 4.95f,
    1,      9.15f,  7.05f,  1,      8.05f,  5.95f,  1,      12.00f, 2.00f,
    1,      15.95f, 5.95f,  1,      14.85f, 7.05f,  1,      12.75f, 4.95f,
    1,      12.75f, 9.65f,  1,      11.25f, 9.65f,  3,
};

// ---------------------------------------------------------------------------
// Settings window for Windows 10: the layout of the XAML window, drawn with
// GDI and GDI+.
// ---------------------------------------------------------------------------

constexpr WCHAR kDropClass[] = L"BorderlessFullscreenDropdown";
constexpr int kFirstEditId = 1000;

struct Palette {
    COLORREF back, card, border, hover, control, text, sub, accent;
};

struct Element {
    RECT rc;  // in content coordinates (before scrolling)
    std::function<void(HDC, RECT, bool)> draw;
    std::function<void(RECT)> click;  // gets the rectangle on screen
    bool fixed;                       // the sidebar doesn't scroll
};

struct EditField {
    HWND hWnd;
    RECT rc;
    std::function<void(const std::wstring&)> apply;
};

Palette g_colors;
std::vector<Element> g_elements;
std::vector<EditField> g_edits;
HFONT g_fontBody, g_fontSmall, g_fontBold, g_fontTitle, g_fontIcon;
HBRUSH g_editBrush;
int g_scroll;
int g_contentHeight;
int g_hover = -1;
int g_uiDpi = 96;
bool g_manualOpen;

struct SliderState {
    RECT rc;  // in content coordinates, empty if the page has no slider
    int value;
    int rule;
    bool dragging;
};

SliderState g_slider;

int Px(int value) {
    return MulDiv(value, g_uiDpi, 96);
}

RECT Box(int x, int y, int w, int h) {
    return {x, y, x + w, y + h};
}

Gdiplus::Color Gp(COLORREF color) {
    return Gdiplus::Color(255, GetRValue(color), GetGValue(color),
                          GetBValue(color));
}

// An anti-aliased rounded rectangle.
void FillRound(HDC hdc, RECT rc, int radius, COLORREF fill, COLORREF border) {
    Gdiplus::Graphics graphics(hdc);
    graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    float x = (float)rc.left + 0.5f;
    float y = (float)rc.top + 0.5f;
    float w = (float)(rc.right - rc.left) - 1;
    float h = (float)(rc.bottom - rc.top) - 1;
    float d = (float)radius * 2;
    Gdiplus::GraphicsPath path;
    path.AddArc(x, y, d, d, 180, 90);
    path.AddArc(x + w - d, y, d, d, 270, 90);
    path.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    path.AddArc(x, y + h - d, d, d, 90, 90);
    path.CloseFigure();
    Gdiplus::SolidBrush brush(Gp(fill));
    graphics.FillPath(&brush, &path);
    Gdiplus::Pen pen(Gp(border), 1);
    graphics.DrawPath(&pen, &path);
}

void DrawString(HDC hdc,
                const std::wstring& text,
                RECT rc,
                HFONT font,
                COLORREF color,
                UINT flags = DT_LEFT | DT_VCENTER) {
    SelectObject(hdc, font);
    SetTextColor(hdc, color);
    SetBkMode(hdc, TRANSPARENT);
    DrawTextW(hdc, text.c_str(), -1, &rc,
              flags | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
}

void Add(RECT rc,
         std::function<void(HDC, RECT, bool)> draw,
         std::function<void(RECT)> click = nullptr,
         bool fixed = false) {
    g_elements.push_back({rc, std::move(draw), std::move(click), fixed});
}

void AddText(RECT rc, const std::wstring& text, HFONT font, COLORREF color) {
    Add(rc,
        [=](HDC hdc, RECT r, bool) { DrawString(hdc, text, r, font, color); });
}

// --- dropdown list ---------------------------------------------------------

struct DropState {
    std::vector<std::wstring> items;
    int current;
    int hover;
    int scroll;
    std::function<void(int)> pick;
};

HWND g_drop;
DropState g_dropState;

void CloseDropdown() {
    if (!g_drop)
        return;
    HWND drop = g_drop;
    g_drop = nullptr;
    DestroyWindow(drop);
}

LRESULT CALLBACK DropProc(HWND hWnd,
                          UINT message,
                          WPARAM wParam,
                          LPARAM lParam) {
    int itemHeight = Px(34);
    RECT client;
    GetClientRect(hWnd, &client);
    int index = (GET_Y_LPARAM(lParam) + g_dropState.scroll - Px(4)) /
                (itemHeight > 0 ? itemHeight : 1);
    bool valid = index >= 0 && index < (int)g_dropState.items.size();
    switch (message) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            HBRUSH back = CreateSolidBrush(g_colors.card);
            FillRect(hdc, &client, back);
            DeleteObject(back);
            for (int i = 0; i < (int)g_dropState.items.size(); i++) {
                RECT rc =
                    Box(Px(4), Px(4) + i * itemHeight - g_dropState.scroll,
                        client.right - Px(8), itemHeight - Px(2));
                if (i == g_dropState.hover || i == g_dropState.current) {
                    FillRound(hdc, rc, Px(4), g_colors.hover, g_colors.hover);
                }
                if (i == g_dropState.current) {
                    RECT pill = Box(rc.left, rc.top + Px(8), Px(3), Px(16));
                    FillRound(hdc, pill, 1, g_colors.accent, g_colors.accent);
                }
                rc.left += Px(12);
                DrawString(hdc, g_dropState.items[i], rc, g_fontBody,
                           g_colors.text);
            }
            FrameRect(hdc, &client, (HBRUSH)GetStockObject(GRAY_BRUSH));
            EndPaint(hWnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE:
            if (g_dropState.hover != (valid ? index : -1)) {
                g_dropState.hover = valid ? index : -1;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        case WM_MOUSEWHEEL: {
            int max = (int)g_dropState.items.size() * itemHeight + Px(8) -
                      client.bottom;
            int scroll = g_dropState.scroll -
                         GET_WHEEL_DELTA_WPARAM(wParam) / 120 * itemHeight;
            scroll = scroll > max ? max : scroll;
            g_dropState.scroll = scroll < 0 ? 0 : scroll;
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }
        case WM_LBUTTONUP:
            if (valid) {
                auto pick = g_dropState.pick;
                CloseDropdown();
                pick(index);
            }
            return 0;
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE)
                CloseDropdown();
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE)
                CloseDropdown();
            return 0;
    }
    return DefWindowProcW(hWnd, message, wParam, lParam);
}

void OpenDropdown(RECT anchor,
                  int width,
                  std::vector<std::wstring> items,
                  int current,
                  std::function<void(int)> pick) {
    CloseDropdown();
    g_dropState = {std::move(items), current, -1, 0, std::move(pick)};
    int height = (int)g_dropState.items.size() * Px(34) + Px(8);
    if (height > Px(360))
        height = Px(360);

    MONITORINFO monitor{sizeof(monitor)};
    GetMonitorInfoW(MonitorFromRect(&anchor, MONITOR_DEFAULTTONEAREST),
                    &monitor);
    int y = anchor.bottom + Px(2);
    if (y + height > monitor.rcWork.bottom)
        y = anchor.top - height - Px(2);
    g_drop = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kDropClass,
                             nullptr, WS_POPUP, anchor.right - width, y, width,
                             height, g_settingsWindow, nullptr,
                             GetModuleHandleW(nullptr), nullptr);
    if (!g_drop)
        return;
    ShowWindow(g_drop, SW_SHOW);
    SetForegroundWindow(g_drop);
}

// --- color picker (the layout of the XAML one) -------------------------------

constexpr WCHAR kPickerClass[] = L"BorderlessFullscreenColor";

struct PickerState {
    float hue, saturation, value;
    COLORREF original;
    int drag;  // 1 spectrum, 2 value slider
    bool updating;
    HWND edits[4];
    std::function<void(COLORREF)> apply;
};

HWND g_picker;
PickerState g_pick;
HFONT g_pickerFont;

COLORREF FromHsv(float hue, float saturation, float value) {
    float c = value * saturation;
    float x = c * (1 - fabsf(fmodf(hue / 60, 2) - 1));
    float m = value - c;
    float r = 0, g = 0, b = 0;
    if (hue < 60) {
        r = c, g = x;
    } else if (hue < 120) {
        r = x, g = c;
    } else if (hue < 180) {
        g = c, b = x;
    } else if (hue < 240) {
        g = x, b = c;
    } else if (hue < 300) {
        r = x, b = c;
    } else {
        r = c, b = x;
    }
    return RGB((int)((r + m) * 255 + 0.5f), (int)((g + m) * 255 + 0.5f),
               (int)((b + m) * 255 + 0.5f));
}

void SetPickerColor(COLORREF color) {
    float r = GetRValue(color) / 255.f;
    float g = GetGValue(color) / 255.f;
    float b = GetBValue(color) / 255.f;
    float high = fmaxf(r, fmaxf(g, b));
    float delta = high - fminf(r, fminf(g, b));
    float hue = 0;
    if (delta > 0) {
        if (high == r) {
            hue = 60 * fmodf((g - b) / delta, 6);
        } else if (high == g) {
            hue = 60 * ((b - r) / delta + 2);
        } else {
            hue = 60 * ((r - g) / delta + 4);
        }
    }
    g_pick.hue = hue < 0 ? hue + 360 : hue;
    g_pick.saturation = high > 0 ? delta / high : 0;
    g_pick.value = high;
}

COLORREF PickerColor() {
    return FromHsv(g_pick.hue, g_pick.saturation, g_pick.value);
}

std::wstring HexColor(COLORREF color) {
    WCHAR hex[8];
    swprintf_s(hex, L"#%02X%02X%02X", GetRValue(color), GetGValue(color),
               GetBValue(color));
    return hex;
}

// Writes the color into the fields, except the one being typed in.
void ShowPickerFields() {
    COLORREF color = PickerColor();
    const std::wstring values[] = {
        HexColor(color), std::to_wstring(GetRValue(color)),
        std::to_wstring(GetGValue(color)), std::to_wstring(GetBValue(color))};
    g_pick.updating = true;
    for (int i = 0; i < 4; i++) {
        if (g_pick.edits[i] != GetFocus()) {
            SetWindowTextW(g_pick.edits[i], values[i].c_str());
        }
    }
    g_pick.updating = false;
}

RECT SpectrumRect() {
    return Box(Px(12), Px(12), Px(276), Px(180));
}

RECT SliderRect() {
    return Box(Px(12), Px(204), Px(276), Px(12));
}

void DrawGradient(HDC hdc,
                  RECT rc,
                  const std::function<COLORREF(float, float)>& color) {
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    std::vector<DWORD> pixels((size_t)w * h);
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            COLORREF c = color(x / (float)(w - 1), y / (float)(h - 1));
            pixels[(size_t)y * w + x] =
                (GetRValue(c) << 16) | (GetGValue(c) << 8) | GetBValue(c);
        }
    }
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(info.bmiHeader), w, -h, 1, 32, BI_RGB};
    SetDIBitsToDevice(hdc, rc.left, rc.top, w, h, 0, 0, 0, h, pixels.data(),
                      &info, DIB_RGB_COLORS);
}

void PaintPicker(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    RECT client;
    GetClientRect(hWnd, &client);
    HBRUSH back = CreateSolidBrush(g_colors.card);
    FillRect(hdc, &client, back);
    DeleteObject(back);

    DrawGradient(hdc, SpectrumRect(), [](float x, float y) {
        return FromHsv(x * 359.9f, 1 - y, 1);
    });
    DrawGradient(hdc, SliderRect(), [](float x, float) {
        return FromHsv(g_pick.hue, g_pick.saturation, x);
    });

    RECT spectrum = SpectrumRect();
    int x = spectrum.left + (int)(g_pick.hue / 360 * Px(275));
    int y = spectrum.top + (int)((1 - g_pick.saturation) * Px(179));
    RECT slider = SliderRect();
    int value = slider.left + (int)(g_pick.value * Px(275));
    FillRound(hdc, Box(x - Px(6), y - Px(6), Px(12), Px(12)), Px(6),
              PickerColor(), RGB(255, 255, 255));
    FillRound(hdc, Box(value - Px(7), slider.top - Px(2), Px(14), Px(16)),
              Px(7), PickerColor(), g_colors.text);

    PCWSTR names[] = {L"Hex", L"R", L"G", L"B"};
    int left = Px(12);
    for (int i = 0; i < 4; i++) {
        int width = Px(i ? 50 : 102);
        DrawString(hdc, names[i], Box(left, Px(226), width, Px(18)),
                   g_pickerFont, g_colors.sub);
        FillRound(hdc, Box(left, Px(246), width, Px(30)), Px(4),
                  g_colors.control, g_colors.border);
        left += width + Px(8);
    }
    FrameRect(hdc, &client, (HBRUSH)GetStockObject(GRAY_BRUSH));
    EndPaint(hWnd, &ps);
}

void DragPicker(HWND hWnd, POINT point) {
    RECT rc = g_pick.drag == 1 ? SpectrumRect() : SliderRect();
    float x = (point.x - rc.left) / (float)(rc.right - rc.left - 1);
    float y = (point.y - rc.top) / (float)(rc.bottom - rc.top - 1);
    x = fminf(1.f, fmaxf(0.f, x));
    y = fminf(1.f, fmaxf(0.f, y));
    if (g_pick.drag == 1) {
        g_pick.hue = x * 359.9f;
        g_pick.saturation = 1 - y;
    } else {
        g_pick.value = x;
    }
    ShowPickerFields();
    InvalidateRect(hWnd, nullptr, FALSE);
}

// Applies the color, as closing the flyout does in the XAML window.
void ClosePicker() {
    if (!g_picker)
        return;
    HWND picker = g_picker;
    g_picker = nullptr;
    COLORREF color = PickerColor();
    auto apply = g_pick.apply;
    DestroyWindow(picker);
    if (color != g_pick.original && apply) {
        apply(color);
        PostRebuild();
    }
}

LRESULT CALLBACK PickerProc(HWND hWnd,
                            UINT message,
                            WPARAM wParam,
                            LPARAM lParam) {
    POINT point{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    switch (message) {
        case WM_PAINT:
            PaintPicker(hWnd);
            return 0;
        case WM_LBUTTONDOWN: {
            RECT spectrum = SpectrumRect();
            RECT slider = SliderRect();
            InflateRect(&slider, Px(4), Px(6));
            g_pick.drag = PtInRect(&spectrum, point) ? 1
                          : PtInRect(&slider, point) ? 2
                                                     : 0;
            if (g_pick.drag) {
                SetFocus(hWnd);
                SetCapture(hWnd);
                DragPicker(hWnd, point);
            }
            return 0;
        }
        case WM_MOUSEMOVE:
            if (g_pick.drag)
                DragPicker(hWnd, point);
            return 0;
        case WM_LBUTTONUP:
            if (g_pick.drag)
                ReleaseCapture();
            g_pick.drag = 0;
            return 0;
        case WM_COMMAND:
            if (HIWORD(wParam) == EN_CHANGE && !g_pick.updating) {
                int i = LOWORD(wParam) - 1;
                if (i < 0 || i > 3)
                    return 0;
                WCHAR text[16] = L"";
                GetWindowTextW(g_pick.edits[i], text, ARRAYSIZE(text));
                COLORREF color = PickerColor();
                if (i == 0) {
                    std::wstring hex = text;
                    if (!hex.empty() && hex[0] != L'#')
                        hex = L"#" + hex;
                    if (!ParseColor(hex, &color))
                        return 0;
                } else {
                    wchar_t* end = nullptr;
                    unsigned long value = wcstoul(text, &end, 10);
                    if (!*text || *end || value > 255)
                        return 0;
                    BYTE rgb[] = {GetRValue(color), GetGValue(color),
                                  GetBValue(color)};
                    rgb[i - 1] = (BYTE)value;
                    color = RGB(rgb[0], rgb[1], rgb[2]);
                }
                SetPickerColor(color);
                ShowPickerFields();
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        case WM_CTLCOLOREDIT:
            SetTextColor((HDC)wParam, g_colors.text);
            SetBkColor((HDC)wParam, g_colors.control);
            return (LRESULT)g_editBrush;
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE)
                ClosePicker();
            return 0;
    }
    return DefWindowProcW(hWnd, message, wParam, lParam);
}

void OpenColorPicker(RECT anchor,
                     COLORREF color,
                     std::function<void(COLORREF)> apply) {
    ClosePicker();
    g_pick = {};
    g_pick.original = color;
    g_pick.apply = std::move(apply);
    SetPickerColor(color);
    if (g_pickerFont)
        DeleteObject(g_pickerFont);
    g_pickerFont = CreateOsdFont(L"Segoe UI", 13, FW_NORMAL, (UINT)g_uiDpi);

    MONITORINFO monitor{sizeof(monitor)};
    GetMonitorInfoW(MonitorFromRect(&anchor, MONITOR_DEFAULTTONEAREST),
                    &monitor);
    int height = Px(288);
    int y = anchor.bottom + Px(2);
    if (y + height > monitor.rcWork.bottom)
        y = anchor.top - height - Px(2);
    g_picker = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kPickerClass, nullptr,
        WS_POPUP | WS_CLIPCHILDREN, anchor.right - Px(300), y, Px(300), height,
        g_settingsWindow, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!g_picker)
        return;

    int left = Px(12);
    for (int i = 0; i < 4; i++) {
        int width = Px(i ? 50 : 102);
        g_pick.edits[i] = CreateWindowExW(
            0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
            left + Px(7), Px(252), width - Px(12), Px(20), g_picker,
            (HMENU)(INT_PTR)(i + 1), GetModuleHandleW(nullptr), nullptr);
        SendMessageW(g_pick.edits[i], WM_SETFONT, (WPARAM)g_pickerFont, TRUE);
        SendMessageW(g_pick.edits[i], EM_SETLIMITTEXT, i ? 3 : 7, 0);
        left += width + Px(8);
    }
    ShowPickerFields();
    ShowWindow(g_picker, SW_SHOW);
    SetForegroundWindow(g_picker);
}

// --- page building blocks ---------------------------------------------------

struct Card {
    int x, width, top, y, rows;
    size_t background;
};

Card BeginCard(int x, int& y, int width, const std::wstring& title) {
    AddText(Box(x + Px(2), y + Px(16), width, Px(22)), title, g_fontBold,
            g_colors.text);
    y += Px(46);
    Add({}, nullptr);  // the background, sized when the card is complete
    return {x, width, y, y, 0, g_elements.size() - 1};
}

void EndCard(const Card& card, int& y) {
    g_elements[card.background].rc =
        Box(card.x, card.top, card.width, card.y - card.top);
    g_elements[card.background].draw = [](HDC hdc, RECT rc, bool) {
        FillRound(hdc, rc, Px(8), g_colors.card, g_colors.border);
    };
    y = card.y;
}

// A row with icon and title; returns the rectangle of the row.
// An icon given as path commands (move, line, curve, close).
template <size_t N>
void DrawShape(HDC hdc,
               RECT box,
               const float (&shape)[N],
               float grid,
               COLORREF color) {
    Gdiplus::GraphicsPath path(Gdiplus::FillModeWinding);
    Gdiplus::PointF at, start;
    for (size_t i = 0; i < N;) {
        int command = (int)shape[i++];
        if (command == 0) {
            path.StartFigure();
            at = start = {shape[i], shape[i + 1]};
            i += 2;
        } else if (command == 1) {
            Gdiplus::PointF to(shape[i], shape[i + 1]);
            path.AddLine(at, to);
            at = to;
            i += 2;
        } else if (command == 2) {
            Gdiplus::PointF to(shape[i + 4], shape[i + 5]);
            path.AddBezier(at, {shape[i], shape[i + 1]},
                           {shape[i + 2], shape[i + 3]}, to);
            at = to;
            i += 6;
        } else {
            path.CloseFigure();
            at = start;
        }
    }
    Gdiplus::Graphics graphics(hdc);
    graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
    float size = (float)Px(18);
    graphics.TranslateTransform(box.left + (box.right - box.left - size) / 2,
                                box.top + (box.bottom - box.top - size) / 2);
    graphics.ScaleTransform(size / grid, size / grid);
    Gdiplus::SolidBrush brush(Gp(color));
    graphics.FillPath(&brush, &path);
}

void DrawIcon(HDC hdc, const std::wstring& icon, RECT box) {
    if (icon == L"pick") {
        DrawShape(hdc, box, kCursorShape, 28, g_colors.text);
    } else if (icon == L"position") {
        DrawShape(hdc, box, kPositionShape, 24, g_colors.text);
    } else {
        DrawString(hdc, icon, box, g_fontIcon, g_colors.text,
                   DT_CENTER | DT_VCENTER);
    }
}

RECT Row(Card& card,
         PCWSTR glyph,
         const std::wstring& title,
         std::function<void(RECT)> click = nullptr,
         const std::wstring& info = L"") {
    RECT rc = Box(card.x, card.y, card.width, Px(56));
    bool line = card.rows++ > 0;
    bool clickable = click != nullptr;
    std::wstring icon = glyph;
    Add(
        rc,
        [=](HDC hdc, RECT r, bool hover) {
            if (hover && clickable) {
                RECT in = r;
                InflateRect(&in, -1, -1);
                FillRound(hdc, in, Px(7), g_colors.hover, g_colors.hover);
            }
            if (line) {
                RECT top = {r.left + 1, r.top, r.right - 1, r.top + 1};
                SetDCBrushColor(hdc, g_colors.border);
                FillRect(hdc, &top, (HBRUSH)GetStockObject(DC_BRUSH));
            }
            DrawIcon(hdc, icon,
                     Box(r.left + Px(16), r.top, Px(20), r.bottom - r.top));
            RECT text = {r.left + Px(52), r.top, r.right - Px(220), r.bottom};
            if (!info.empty()) {
                text.bottom = r.top + Px(31);
                text.top = r.top + Px(9);
                RECT second = {text.left, text.bottom, text.right,
                               text.bottom + Px(18)};
                DrawString(hdc, info, second, g_fontSmall, g_colors.sub);
            }
            DrawString(hdc, title, text, g_fontBody, g_colors.text);
            if (clickable) {
                DrawString(
                    hdc, L"\uE76C",
                    Box(r.right - Px(34), r.top, Px(18), r.bottom - r.top),
                    g_fontIcon, g_colors.sub, DT_CENTER | DT_VCENTER);
            }
        },
        click);
    card.y = rc.bottom;
    return rc;
}

void Button(RECT rc,
            const std::wstring& text,
            std::function<void(RECT)> click,
            bool chevron = false) {
    Add(
        rc,
        [=](HDC hdc, RECT r, bool hover) {
            FillRound(hdc, r, Px(4), hover ? g_colors.hover : g_colors.control,
                      g_colors.border);
            RECT in = {r.left + Px(11), r.top, r.right - Px(11), r.bottom};
            if (chevron) {
                in.right -= Px(16);
                DrawString(
                    hdc, L"\uE70D",
                    Box(r.right - Px(26), r.top, Px(16), r.bottom - r.top),
                    g_fontIcon, g_colors.sub, DT_CENTER | DT_VCENTER);
            }
            DrawString(hdc, text, in, g_fontBody, g_colors.text,
                       (chevron ? DT_LEFT : DT_CENTER) | DT_VCENTER);
        },
        std::move(click));
}

RECT Right(RECT row, int width, int offset = 0) {
    return Box(row.right - Px(16) - width - offset, row.top + Px(12), width,
               Px(32));
}

void Choice(Card& card,
            PCWSTR glyph,
            const std::wstring& title,
            std::vector<std::wstring> items,
            int selected,
            std::function<void(int)> change) {
    RECT row = Row(card, glyph, title);
    std::wstring value =
        selected >= 0 && selected < (int)items.size() ? items[selected] : L"";
    Button(
        Right(row, Px(190)), value,
        [=](RECT anchor) {
            OpenDropdown(anchor, Px(190), items, selected, [=](int i) {
                change(i);
                PostRebuild();
            });
        },
        true);
}

void SwitchElement(RECT rc, bool on, std::function<void(bool)> change) {
    Add(
        rc,
        [on](HDC hdc, RECT r, bool) {
            FillRound(hdc, r, Px(10), on ? g_colors.accent : g_colors.card,
                      on ? g_colors.accent : g_colors.sub);
            RECT knob =
                Box(r.left + Px(on ? 24 : 4), r.top + Px(4), Px(12), Px(12));
            COLORREF color = on ? RGB(255, 255, 255) : g_colors.sub;
            FillRound(hdc, knob, Px(6), color, color);
        },
        [=](RECT) {
            change(!on);
            PostRebuild();
        });
}

void Toggle(Card& card,
            PCWSTR glyph,
            const std::wstring& title,
            bool on,
            std::function<void(bool)> change) {
    RECT row = Row(card, glyph, title);
    SwitchElement(Box(row.right - Px(56), row.top + Px(18), Px(40), Px(20)), on,
                  std::move(change));
}

// The opacity slider (1 to 100 percent).
void Slider(Card& card,
            PCWSTR glyph,
            const std::wstring& title,
            int rule,
            int value) {
    RECT row = Row(card, glyph, title);
    g_slider = {Box(row.right - Px(246), row.top + Px(18), Px(180), Px(20)),
                value, rule, false};
    Add(g_slider.rc, [](HDC hdc, RECT r, bool) {
        int middle = (r.top + r.bottom) / 2;
        int knob = r.left + Px(10) +
                   MulDiv(g_slider.value - 1, r.right - r.left - Px(20), 99);
        FillRound(hdc, {r.left, middle - Px(2), r.right, middle + Px(2)}, Px(2),
                  g_colors.sub, g_colors.sub);
        FillRound(hdc, {r.left, middle - Px(2), knob, middle + Px(2)}, Px(2),
                  g_colors.accent, g_colors.accent);
        FillRound(hdc, Box(knob - Px(10), middle - Px(10), Px(20), Px(20)),
                  Px(10), g_colors.control, g_colors.border);
        FillRound(hdc, Box(knob - Px(6), middle - Px(6), Px(12), Px(12)), Px(6),
                  g_colors.accent, g_colors.accent);
        DrawString(hdc, std::to_wstring(g_slider.value) + L" %",
                   Box(r.right + Px(6), r.top, Px(46), r.bottom - r.top),
                   g_fontBody, g_colors.text, DT_RIGHT | DT_VCENTER);
    });
}

void DragSlider(HWND hWnd, int x) {
    int width = g_slider.rc.right - g_slider.rc.left - Px(20);
    int value = 1 + MulDiv(x - g_slider.rc.left - Px(10), 99, width);
    value = value < 1 ? 1 : value > 100 ? 100 : value;
    if (value != g_slider.value) {
        g_slider.value = value;
        EditDimOpacity(g_slider.rule, value);
        InvalidateRect(hWnd, nullptr, FALSE);
    }
}

// A text field: a drawn frame around a borderless edit control.
void Field(RECT rc,
           const std::wstring& value,
           std::function<void(const std::wstring&)> apply) {
    Add(rc, [](HDC hdc, RECT r, bool) {
        FillRound(hdc, r, Px(4), g_colors.control, g_colors.border);
        RECT line = {r.left + Px(3), r.bottom - 2, r.right - Px(3),
                     r.bottom - 1};
        SetDCBrushColor(hdc, g_colors.sub);
        FillRect(hdc, &line, (HBRUSH)GetStockObject(DC_BRUSH));
    });
    RECT inner = {rc.left + Px(10), rc.top + Px(6), rc.right - Px(8),
                  rc.bottom - Px(6)};
    HWND edit = CreateWindowExW(
        0, L"EDIT", value.c_str(),
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL, 0, 0, 0, 0,
        g_settingsWindow, (HMENU)(INT_PTR)(kFirstEditId + (int)g_edits.size()),
        GetModuleHandleW(nullptr), nullptr);
    SendMessageW(edit, WM_SETFONT, (WPARAM)g_fontBody, TRUE);
    g_edits.push_back({edit, inner, std::move(apply)});
}

void NumberField(RECT rc,
                 int value,
                 int minimum,
                 std::function<void(int)> change) {
    Field(rc, std::to_wstring(value), [=](const std::wstring& text) {
        wchar_t* end = nullptr;
        long number = wcstol(text.c_str(), &end, 10);
        if (text.empty() || *end)
            return;
        if (number < minimum)
            number = minimum;
        if (number != value) {
            change((int)number);
            PostRebuild();
        }
    });
}

// --- pages
// --------------------------------------------------------------------

void EditRule(int index, int Rule::* member, int value) {
    if (index >= (int)g_rules.size())
        return;
    g_rules[index].*member = value;
    RulesChanged();
}

void BuildRulePage(int x, int& y, int width) {
    int index = g_page;
    Rule r = g_rules[index];
    Card card = BeginCard(x, y, width, GetText(Text::kRule));

    Toggle(card, L"\uE740", GetText(Text::kBorderless), r.borderless,
           [index](bool on) {
               if (index >= (int)g_rules.size())
                   return;
               g_rules[index].borderless = on;
               RulesChanged();
           });

    std::vector<std::wstring> monitors = {GetText(Text::kCurrent),
                                          GetText(Text::kPrimary)};
    for (size_t i = 1; i <= GetMonitors().size(); i++) {
        monitors.push_back(L"Monitor " + std::to_wstring(i));
    }
    int monitor = r.monitor == kMonitorPrimary ? 1
                  : r.monitor > 0              ? r.monitor + 1
                                               : 0;
    Choice(card, L"\uE7F4", GetText(Text::kMonitor), monitors, monitor,
           [index](int i) {
               EditRule(index, &Rule::monitor,
                        i == 1  ? kMonitorPrimary
                        : i > 1 ? i - 1
                                : kMonitorCurrent);
           });
    Choice(card, L"\uE9A6", GetText(Text::kSize),
           {GetText(Text::kUnchanged), GetText(Text::kFill),
            GetText(Text::kCustom)},
           r.sizeMode, [index](int i) { EditRule(index, &Rule::sizeMode, i); });
    if (r.sizeMode == kSizeCustom) {
        RECT row = Row(card, L"\uE7C2", GetText(Text::kSize) + L" (px)");
        NumberField(Right(row, Px(91), Px(99)), r.width, 200,
                    [index](int v) { EditRule(index, &Rule::width, v); });
        NumberField(Right(row, Px(91)), r.height, 150,
                    [index](int v) { EditRule(index, &Rule::height, v); });
    }
    if (r.sizeMode != kSizeFill) {
        Choice(card, L"position", GetText(Text::kPosition),
               {GetText(Text::kUnchanged), GetText(Text::kCentered),
                GetText(Text::kCustom)},
               r.posMode,
               [index](int i) { EditRule(index, &Rule::posMode, i); });
        if (r.posMode == kPosCustom) {
            RECT row =
                Row(card, L"position", GetText(Text::kPosition) + L" (X / Y)");
            NumberField(Right(row, Px(91), Px(99)), r.x, -100000,
                        [index](int v) { EditRule(index, &Rule::x, v); });
            NumberField(Right(row, Px(91)), r.y, -100000,
                        [index](int v) { EditRule(index, &Rule::y, v); });
        }
    }
    EndCard(card, y);

    Card dim = BeginCard(x, y, width, GetText(Text::kDimming));
    Toggle(dim, L"\uE706", GetText(Text::kDimAround), r.dim,
           [index](bool on) { EditDim(index, &Rule::dim, on); });
    if (r.dim) {
        RECT row = Row(dim, L"\uE790", GetText(Text::kColor));
        COLORREF color = (COLORREF)r.dimColor;
        Add(
            Right(row, Px(40)),
            [color](HDC hdc, RECT rc, bool hover) {
                FillRound(hdc, rc, Px(4),
                          hover ? g_colors.hover : g_colors.control,
                          g_colors.border);
                InflateRect(&rc, -Px(6), -Px(6));
                FillRound(hdc, rc, Px(4), color, g_colors.border);
            },
            [index, color](RECT anchor) {
                OpenColorPicker(anchor, color, [index](COLORREF picked) {
                    EditDim(index, &Rule::dimColor, (int)picked);
                });
            });
        Slider(dim, L"\uE7B3", GetText(Text::kOpacity), index, r.dimOpacity);
        Toggle(dim, L"\uF5EF", GetText(Text::kAcrylicEffect), r.dimAcrylic,
               [index](bool on) { EditDim(index, &Rule::dimAcrylic, on); });
    }
    EndCard(dim, y);

    y += Px(16);
    Button(Box(x, y, Px(150), Px(32)), GetText(Text::kRemove), [index](RECT) {
        if (index >= (int)g_rules.size())
            return;
        g_rules.erase(g_rules.begin() + index);
        g_page = kAppsPage;
        RulesEdited();
    });
    y += Px(32);
}

void AddTyped(std::wstring name) {
    size_t first = name.find_first_not_of(L" \t");
    if (first == std::wstring::npos)
        return;
    name = name.substr(first, name.find_last_not_of(L" \t") - first + 1);
    if (!AddRule(name))
        MessageBeep(MB_ICONERROR);
}

void BuildAppsPage(int x, int& y, int width) {
    AddText(Box(x, y, width, Px(18)), GetText(Text::kAppsInfo), g_fontSmall,
            g_colors.sub);
    y += Px(18);
    Card add = BeginCard(x, y, width, GetText(Text::kAdd));
    Row(add, L"pick", GetText(Text::kPick),
        [](RECT) { StartPick(g_settingsWindow); });
    Row(add, L"\uE737", GetText(Text::kRunning), [](RECT anchor) {
        std::vector<RunningApp> apps;
        EnumWindows(CollectRunningProc, reinterpret_cast<LPARAM>(&apps));
        if (apps.empty())
            return;
        std::vector<std::wstring> labels;
        for (const auto& app : apps) {
            labels.push_back(app.title + L"  (" + app.exe + L")");
        }
        OpenDropdown(anchor, Px(420), labels, -1,
                     [apps](int i) { AddRule(apps[i].exe); });
    });
    Row(add, L"\uE70F", GetText(Text::kManual), [](RECT) {
        g_manualOpen = !g_manualOpen;
        PostRebuild();
    });
    if (g_manualOpen) {
        RECT row = Box(add.x, add.y, add.width, Px(56));
        AddText(
            Box(row.left + Px(52), row.top - Px(4), add.width - Px(60), Px(18)),
            GetText(Text::kExeHint), g_fontSmall, g_colors.sub);
        RECT field = Box(row.left + Px(52), row.top + Px(16),
                         add.width - Px(226), Px(32));
        size_t edit = g_edits.size();
        // Enter adds the name, leaving the field doesn't.
        Field(field, L"", nullptr);
        Button(Box(row.right - Px(166), row.top + Px(16), Px(150), Px(32)),
               GetText(Text::kAdd), [edit](RECT) {
                   if (edit >= g_edits.size())
                       return;
                   WCHAR name[260] = L"";
                   GetWindowTextW(g_edits[edit].hWnd, name, ARRAYSIZE(name));
                   AddTyped(name);
               });
        add.y = row.bottom + Px(4);
    }
    EndCard(add, y);

    Card list = BeginCard(x, y, width, GetText(Text::kApps));
    if (g_rules.empty())
        Row(list, L"\uE946", GetText(Text::kNoApps));
    for (int i = 0; i < (int)g_rules.size(); i++) {
        RECT row = Row(list, L"\uECAA", g_rules[i].exe,
                       [i](RECT) { SelectPage(i); });
        // Added after the row, so clicks on it don't open the rule.
        SwitchElement(Box(row.right - Px(96), row.top + Px(18), Px(40), Px(20)),
                      g_rules[i].enabled,
                      [i](bool on) { SetRuleEnabled(i, on); });
    }
    EndCard(list, y);
}

void StoredChoice(Card& card,
                  PCWSTR glyph,
                  Text title,
                  PCWSTR key,
                  std::vector<std::wstring> items) {
    Choice(card, glyph, GetText(title), std::move(items),
           Wh_GetIntValue(key, 0), [key](int i) {
               Wh_SetIntValue(key, i);
               if (wcscmp(key, L"language") == 0)
                   g_language = i;
           });
}

void BuildOtherPage(int x, int& y, int width) {
    if (g_page == kAppearancePage) {
        Card card = BeginCard(x, y, width, GetText(Text::kConfigWindow));
        StoredChoice(card, L"\uE771", Text::kTheme, L"uiTheme",
                     {GetText(Text::kSystem), GetText(Text::kLight),
                      GetText(Text::kDark)});
        StoredChoice(card, L"\uF2B7", Text::kLanguage, L"language",
                     {GetText(Text::kSystem), L"English", L"Deutsch",
                      L"Italiano", L"Español", L"Français"});
        EndCard(card, y);
        return;
    }
    Card card = BeginCard(x, y, width, GetText(Text::kConfigWindow));
    RECT open =
        Row(card, L"\uE765", GetText(Text::kOpenHotkey), nullptr,
            GetText(g_openShortcutTaken ? Text::kInUse : Text::kOpenInfo));
    Add(Right(open, Px(190)), [](HDC hdc, RECT r, bool) {
        DrawString(hdc, g_openHotkeyText, r, g_fontBody, g_colors.sub,
                   DT_RIGHT | DT_VCENTER);
    });
    RECT row = Row(card, L"pick", GetText(Text::kAddHotkey));
    std::wstring value = g_recording == kAddHotkeyId ? GetText(Text::kPressKeys)
                                                     : g_addHotkeyText;
    Button(Right(row, Px(190)), value, [](RECT) {
        StartRecording(kAddHotkeyId);
        PostRebuild();
    });
    EndCard(card, y);
}

void BuildSidebarItems() {
    auto heading = [](Text text, int y) {
        Add(
            Box(Px(22), y, Px(180), Px(20)),
            [text](HDC hdc, RECT r, bool) {
                DrawString(hdc, GetText(text), r, g_fontSmall, g_colors.sub);
            },
            nullptr, true);
    };
    auto item = [](PCWSTR glyph, Text text, int page, int y) {
        bool selected = g_page == page || (page == kAppsPage && g_page >= 0);
        std::wstring icon = glyph;
        Add(
            Box(Px(8), y, Px(204), Px(36)),
            [=](HDC hdc, RECT r, bool hover) {
                if (selected || hover) {
                    FillRound(hdc, r, Px(4), g_colors.hover, g_colors.hover);
                }
                if (selected) {
                    RECT pill =
                        Box(r.left + Px(2), r.top + Px(10), Px(3), Px(16));
                    FillRound(hdc, pill, 1, g_colors.accent, g_colors.accent);
                }
                DrawString(hdc, icon,
                           Box(r.left + Px(15), r.top, Px(18), Px(36)),
                           g_fontIcon, g_colors.text, DT_CENTER | DT_VCENTER);
                DrawString(hdc, GetText(text),
                           {r.left + Px(47), r.top, r.right, r.bottom},
                           g_fontBody, g_colors.text);
            },
            [page](RECT) {
                g_manualOpen = false;
                g_scroll = 0;
                SelectPage(page);
            },
            true);
    };
    heading(Text::kRule, Px(14));
    item(L"\uE71D", Text::kApps, kAppsPage, Px(38));
    heading(Text::kConfigWindow, Px(92));
    item(L"\uE790", Text::kAppearance, kAppearancePage, Px(116));
    item(L"\uE765", Text::kShortcuts, kShortcutsPage, Px(156));
}

// --- window
// -------------------------------------------------------------------

void DestroyPageResources() {
    for (HFONT* font :
         {&g_fontBody, &g_fontSmall, &g_fontBold, &g_fontTitle, &g_fontIcon}) {
        if (*font)
            DeleteObject(*font);
        *font = nullptr;
    }
    if (g_editBrush)
        DeleteObject(g_editBrush);
    g_editBrush = nullptr;
}

void PositionEdits() {
    for (const auto& edit : g_edits) {
        SetWindowPos(edit.hWnd, nullptr, edit.rc.left, edit.rc.top - g_scroll,
                     edit.rc.right - edit.rc.left, edit.rc.bottom - edit.rc.top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

void ScrollTo(int position) {
    RECT client;
    GetClientRect(g_settingsWindow, &client);
    int max = g_contentHeight - client.bottom;
    if (position > max)
        position = max;
    g_scroll = position < 0 ? 0 : position;
    PositionEdits();
    RedrawWindow(g_settingsWindow, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ALLCHILDREN);
}

// Builds the current page anew.
void BuildPage() {
    if (!g_settingsWindow)
        return;
    g_filling = true;
    for (const auto& edit : g_edits)
        DestroyWindow(edit.hWnd);
    g_filling = false;
    g_edits.clear();
    g_elements.clear();
    g_slider = {};
    DestroyPageResources();
    g_hover = -1;
    if (g_page >= (int)g_rules.size())
        g_page = kAppsPage;

    g_uiDpi = GetDpiForWindow(g_settingsWindow);
    RefreshUiSettings();
    DWORD colorization = 0;
    BOOL opaque = FALSE;
    COLORREF accent = RGB(0, 103, 192);
    if (SUCCEEDED(DwmGetColorizationColor(&colorization, &opaque))) {
        accent = RGB((colorization >> 16) & 0xFF, (colorization >> 8) & 0xFF,
                     colorization & 0xFF);
    }
    g_colors = g_uiDark ? Palette{RGB(32, 32, 32),    RGB(43, 43, 43),
                                  RGB(58, 58, 58),    RGB(52, 52, 52),
                                  RGB(55, 55, 55),    RGB(255, 255, 255),
                                  RGB(168, 168, 168), accent}
                        : Palette{RGB(243, 243, 243), RGB(251, 251, 251),
                                  RGB(229, 229, 229), RGB(234, 234, 234),
                                  RGB(255, 255, 255), RGB(26, 26, 26),
                                  RGB(95, 95, 95),    accent};
    BOOL dark = g_uiDark;
    DwmSetWindowAttribute(g_settingsWindow, kAttrDark, &dark, sizeof(dark));
    // Windows 10 repaints the title bar only when the activation changes.
    static int shownDark = -1;
    static HWND shownWindow;
    if (shownDark != dark || shownWindow != g_settingsWindow) {
        shownDark = dark;
        shownWindow = g_settingsWindow;
        BOOL active = GetActiveWindow() == g_settingsWindow;
        SendMessageW(g_settingsWindow, WM_NCACTIVATE, !active, 0);
        SendMessageW(g_settingsWindow, WM_NCACTIVATE, active, 0);
    }
    SetWindowTextW(g_settingsWindow, GetText(Text::kTitle).c_str());

    UINT dpi = (UINT)g_uiDpi;
    g_fontBody = CreateOsdFont(L"Segoe UI", 14, FW_NORMAL, dpi);
    g_fontSmall = CreateOsdFont(L"Segoe UI", 12, FW_NORMAL, dpi);
    g_fontBold = CreateOsdFont(L"Segoe UI", 14, FW_SEMIBOLD, dpi);
    g_fontTitle = CreateOsdFont(L"Segoe UI", 28, FW_SEMIBOLD, dpi);
    g_fontIcon = CreateOsdFont(L"Segoe MDL2 Assets", 16, FW_NORMAL, dpi);
    g_editBrush = CreateSolidBrush(g_colors.control);

    BuildSidebarItems();

    RECT client;
    GetClientRect(g_settingsWindow, &client);
    int x = Px(244);
    int width = client.right - x - Px(24);
    if (width > Px(760))
        width = Px(760);
    int y = Px(8);
    if (g_page >= 0) {
        Button(Box(x, y, Px(120), Px(28)), L"‹  " + GetText(Text::kApps),
               [](RECT) {
                   g_scroll = 0;
                   SelectPage(kAppsPage);
               });
        y += Px(32);
    }
    std::wstring title = g_page >= 0 ? g_rules[g_page].exe
                         : g_page == kAppearancePage
                             ? GetText(Text::kAppearance)
                         : g_page == kShortcutsPage ? GetText(Text::kShortcuts)
                                                    : GetText(Text::kApps);
    AddText(Box(x, y, width, Px(40)), title, g_fontTitle, g_colors.text);
    y += Px(44);

    if (g_page >= 0) {
        BuildRulePage(x, y, width);
    } else if (g_page == kAppsPage) {
        BuildAppsPage(x, y, width);
    } else {
        BuildOtherPage(x, y, width);
    }
    g_contentHeight = y + Px(24);
    ScrollTo(g_scroll);
}

RECT ViewRect(const Element& element) {
    RECT rc = element.rc;
    if (!element.fixed)
        OffsetRect(&rc, 0, -g_scroll);
    return rc;
}

int ElementAt(POINT point) {
    for (int i = (int)g_elements.size() - 1; i >= 0; i--) {
        RECT rc = ViewRect(g_elements[i]);
        if (g_elements[i].click && PtInRect(&rc, point))
            return i;
    }
    return -1;
}

void PaintPage(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC screen = BeginPaint(hWnd, &ps);
    RECT client;
    GetClientRect(hWnd, &client);
    HDC hdc = CreateCompatibleDC(screen);
    HBITMAP bitmap =
        CreateCompatibleBitmap(screen, client.right, client.bottom);
    HGDIOBJ previous = SelectObject(hdc, bitmap);
    HBRUSH back = CreateSolidBrush(g_colors.back);
    FillRect(hdc, &client, back);
    DeleteObject(back);

    int saved = SaveDC(hdc);
    for (int i = 0; i < (int)g_elements.size(); i++) {
        if (g_elements[i].draw) {
            g_elements[i].draw(hdc, ViewRect(g_elements[i]), i == g_hover);
        }
    }
    RestoreDC(hdc, saved);

    if (g_contentHeight > client.bottom) {
        int height = client.bottom * client.bottom / g_contentHeight;
        int top = g_scroll * client.bottom / g_contentHeight;
        FillRound(hdc, Box(client.right - Px(7), top, Px(4), height), Px(2),
                  g_colors.sub, g_colors.sub);
    }
    BitBlt(screen, 0, 0, client.right, client.bottom, hdc, 0, 0, SRCCOPY);
    SelectObject(hdc, previous);
    DeleteObject(bitmap);
    DeleteDC(hdc);
    EndPaint(hWnd, &ps);
}

void ApplyEdit(int index) {
    if (g_filling || index < 0 || index >= (int)g_edits.size() ||
        !g_edits[index].apply) {
        return;
    }
    WCHAR text[260] = L"";
    GetWindowTextW(g_edits[index].hWnd, text, ARRAYSIZE(text));
    auto apply = g_edits[index].apply;
    apply(text);
}

LRESULT CALLBACK SettingsProc(HWND hWnd,
                              UINT message,
                              WPARAM wParam,
                              LPARAM lParam) {
    POINT point{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    switch (message) {
        case WM_PAINT:
            PaintPage(hWnd);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED)
                PostRebuild();
            return 0;
        case kRebuildMessage:
            BuildPage();
            return 0;
        case kRecordedMessage:
            FinishRecording((UINT)wParam, (int)lParam);
            return 0;
        case WM_MOUSEMOVE: {
            if (g_slider.dragging) {
                DragSlider(hWnd, point.x);
                return 0;
            }
            int hover = ElementAt(point);
            if (hover != g_hover) {
                g_hover = hover;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hWnd, 0};
            TrackMouseEvent(&track);
            return 0;
        }
        case WM_MOUSELEAVE:
            g_hover = -1;
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        case WM_LBUTTONDOWN:
            SetFocus(hWnd);  // applies the text field which had the focus
            {
                RECT slider = g_slider.rc;
                OffsetRect(&slider, 0, -g_scroll);
                if (PtInRect(&slider, point)) {
                    g_slider.dragging = true;
                    SetCapture(hWnd);
                    DragSlider(hWnd, point.x);
                }
            }
            return 0;
        case WM_LBUTTONUP: {
            if (g_slider.dragging) {
                g_slider.dragging = false;
                ReleaseCapture();
                return 0;
            }
            int index = ElementAt(point);
            if (index < 0)
                return 0;
            RECT rc = ViewRect(g_elements[index]);
            MapWindowPoints(hWnd, nullptr, (POINT*)&rc, 2);
            auto click = g_elements[index].click;
            click(rc);
            return 0;
        }
        case WM_MOUSEWHEEL:
            ScrollTo(g_scroll - GET_WHEEL_DELTA_WPARAM(wParam) * Px(56) / 120);
            return 0;
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            if (id == IDCANCEL) {
                SendMessageW(hWnd, WM_CLOSE, 0, 0);
            } else if (id == IDOK) {
                for (int i = 0; i < (int)g_edits.size(); i++) {
                    if (g_edits[i].hWnd != GetFocus())
                        continue;
                    if (g_edits[i].apply) {
                        ApplyEdit(i);
                    } else {
                        WCHAR name[260] = L"";
                        GetWindowTextW(g_edits[i].hWnd, name, ARRAYSIZE(name));
                        AddTyped(name);
                    }
                    break;
                }
            } else if (HIWORD(wParam) == EN_KILLFOCUS) {
                ApplyEdit(id - kFirstEditId);
            }
            return 0;
        }
        case WM_CTLCOLOREDIT:
            SetTextColor((HDC)wParam, g_colors.text);
            SetBkColor((HDC)wParam, g_colors.control);
            return (LRESULT)g_editBrush;
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE && g_keyHook) {
                StopRecording();
                ReregisterHotkeys();
                PostRebuild();
            }
            break;
        case WM_SETTINGCHANGE:
            // The system switched between light and dark.
            if (lParam && wcscmp((PCWSTR)lParam, L"ImmersiveColorSet") == 0) {
                PostRebuild();
            }
            break;
        case WM_GETMINMAXINFO: {
            int dpi = GetDpiForWindow(hWnd);
            ((MINMAXINFO*)lParam)->ptMinTrackSize = {MulDiv(760, dpi, 96),
                                                     MulDiv(520, dpi, 96)};
            return 0;
        }
        case WM_DPICHANGED: {
            RECT* r = (RECT*)lParam;
            SetWindowPos(hWnd, nullptr, r->left, r->top, r->right - r->left,
                         r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
            return 0;
        }
        case WM_CLOSE:
            SetFocus(hWnd);
            CloseDropdown();
            DestroyWindow(hWnd);
            return 0;
        case WM_DESTROY:
            if (g_keyHook) {
                StopRecording();
                ReregisterHotkeys();
            }
            g_filling = true;  // the edits are destroyed with the window
            g_edits.clear();
            g_elements.clear();
            DestroyPageResources();
            g_settingsWindow = nullptr;
            g_filling = false;
            return 0;
    }
    return DefWindowProcW(hWnd, message, wParam, lParam);
}

void OpenWin32Window() {
    if (g_settingsWindow) {
        ShowWindow(g_settingsWindow, SW_RESTORE);
        SetForegroundWindow(g_settingsWindow);
        return;
    }
    g_page = kAppsPage;
    g_scroll = 0;
    g_manualOpen = false;
    g_settingsWindow = CreateWindowExW(
        WS_EX_APPWINDOW, kWindowClass, GetText(Text::kTitle).c_str(),
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, CW_USEDEFAULT,
        100, 100, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!g_settingsWindow)
        return;
    SetWindowIdentity(g_settingsWindow);
    int dpi = GetDpiForWindow(g_settingsWindow);
    SetWindowPos(g_settingsWindow, nullptr, 0, 0, MulDiv(940, dpi, 96),
                 MulDiv(700, dpi, 96), SWP_NOMOVE | SWP_NOZORDER);
    BuildPage();
    ShowWindow(g_settingsWindow, SW_SHOWNORMAL);
    SetForegroundWindow(g_settingsWindow);
}

void PostRebuild() {
    HWND window = g_window ? g_window : g_settingsWindow;
    if (window)
        PostMessageW(window, kRebuildMessage, 0, 0);
}

// Returns false if the XAML window can't be used.
bool OpenXamlWindow() {
    if (g_window) {
        ShowWindow(g_window, SW_RESTORE);
        SetForegroundWindow(g_window);
        return true;
    }
    RefreshUiSettings();
    try {
        if (!g_xaml) {
            g_xaml = wuxh::WindowsXamlManager::InitializeForCurrentThread();
        }
        g_window = CreateWindowExW(0, kXamlClass, GetText(Text::kTitle).c_str(),
                                   WS_OVERLAPPEDWINDOW, CW_USEDEFAULT,
                                   CW_USEDEFAULT, 100, 100, nullptr, nullptr,
                                   GetModuleHandleW(nullptr), nullptr);
        if (!g_window)
            return false;
        SetWindowIdentity(g_window);
        HideTitleBarIcon(g_window);
        g_source = wuxh::DesktopWindowXamlSource();
        auto native = g_source.as<IDesktopWindowXamlSourceNative>();
        winrt::check_hresult(native->AttachToWindow(g_window));
        winrt::check_hresult(native->get_WindowHandle(&g_island));
        int dpi = GetDpiForWindow(g_window);
        SetWindowPos(g_window, nullptr, 0, 0, MulDiv(940, dpi, 96),
                     MulDiv(756, dpi, 96), SWP_NOMOVE | SWP_NOZORDER);
        RECT rc;
        GetClientRect(g_window, &rc);
        SetWindowPos(g_island, nullptr, 0, 0, rc.right, rc.bottom,
                     SWP_SHOWWINDOW | SWP_NOZORDER);
        g_page = kAppsPage;
        Rebuild();
        ShowWindow(g_window, SW_SHOWNORMAL);
        SetForegroundWindow(g_window);
        return true;
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"XAML window failed: 0x%08X %s", (unsigned)error.code().value,
               error.message().c_str());
        if (g_window)
            DestroyWindow(g_window);
        return false;
    }
}

void OpenSettingsWindow() {
    // XAML windows only work here on Windows 11.
    if (IsWindows11() && OpenXamlWindow())
        return;
    OpenWin32Window();
}

// ---------------------------------------------------------------------------
// Window events and the event thread
// ---------------------------------------------------------------------------

std::atomic<bool> g_shuttingDown{false};
constexpr UINT kSettleDelayMs = 1000;
std::unordered_map<UINT_PTR, HWND> g_settleTimers;
void StartSettleTimer(HWND hWnd);

// A busy app would block this thread while its window is being changed.
bool IsWindowResponsive(HWND hWnd) {
    DWORD_PTR result = 0;
    return SendMessageTimeoutW(hWnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 250,
                               &result) != 0;
}

void EvaluateSettledCandidate(HWND hWnd) {
    std::wstring exe;
    if (!IsEligibleWindow(hWnd) || !GetExeNameForWindow(hWnd, exe) ||
        !FindActiveRule(exe) || GetBestWindowForExe(exe) != hWnd) {
        return;
    }
    if (!IsWindowResponsive(hWnd)) {
        StartSettleTimer(hWnd);
        return;
    }
    TrackAndApplyIfNeeded(hWnd);
    UpdateDim();
}

void CALLBACK SettleTimerProc(HWND, UINT, UINT_PTR timerId, DWORD) {
    KillTimer(nullptr, timerId);
    auto it = g_settleTimers.find(timerId);
    if (it == g_settleTimers.end())
        return;
    HWND hWnd = it->second;
    g_settleTimers.erase(it);
    if (!g_shuttingDown)
        EvaluateSettledCandidate(hWnd);
}

void StartSettleTimer(HWND hWnd) {
    for (const auto& entry : g_settleTimers) {
        if (entry.second == hWnd)
            return;
    }
    UINT_PTR id = SetTimer(nullptr, 0, kSettleDelayMs, SettleTimerProc);
    if (id)
        g_settleTimers[id] = hWnd;
}

void CALLBACK WinEventProc(HWINEVENTHOOK,
                           DWORD event,
                           HWND hWnd,
                           LONG idObject,
                           LONG idChild,
                           DWORD,
                           DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hWnd ||
        g_shuttingDown) {
        return;
    }
    if (event == EVENT_OBJECT_DESTROY) {
        g_trackedWindows.erase(hWnd);
        UpdateDim();
    } else if (g_trackedWindows.count(hWnd)) {
        StartSettleTimer(hWnd);
    } else if (IsEligibleWindow(hWnd)) {
        std::wstring exe;
        if (GetExeNameForWindow(hWnd, exe) && FindActiveRule(exe)) {
            StartSettleTimer(hWnd);
        }
    }
}

void ReregisterHotkeys() {
    for (auto [id, text] : {std::pair{kAddHotkeyId, g_addHotkeyText},
                            std::pair{kOpenHotkeyId, g_openHotkeyText}}) {
        UnregisterHotKey(nullptr, id);
        if (id == kOpenHotkeyId)
            g_openShortcutTaken = false;
        UINT modifiers, vk;
        if (!ParseHotkey(text, modifiers, vk) ||
            !RegisterHotKey(nullptr, id, modifiers | MOD_NOREPEAT, vk)) {
            Wh_Log(L"Shortcut not registered: %s", text.c_str());
            if (id == kOpenHotkeyId)
                g_openShortcutTaken = true;
        }
    }
}

HANDLE g_eventThread;
HANDLE g_eventThreadReady;
DWORD g_eventThreadId;

void ApplyWindhawkSettings() {
    std::wstring text =
        WindhawkUtils::StringSetting::make(L"openShortcut").get();
    UINT modifiers, vk;
    g_openHotkeyText =
        ParseHotkey(text, modifiers, vk) ? text : L"Win+Ctrl+Alt+F";
}

DWORD WINAPI EventThreadProc(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent(g_eventThreadReady);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    bool firstStart = !Wh_GetIntValue(L"imported", 0);
    LoadRules();
    ImportOldSettings();
    ApplyWindhawkSettings();

    WNDCLASSW wc{};
    wc.lpfnWndProc = SettingsProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    wc.lpszClassName = kWindowClass;
    RegisterClassW(&wc);
    WNDCLASSW pick{};
    pick.lpfnWndProc = PickProc;
    pick.hInstance = wc.hInstance;
    pick.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    pick.lpszClassName = kPickClass;
    RegisterClassW(&pick);
    g_iconBig = CreateAppIcon(GetSystemMetrics(SM_CXICON));
    g_iconSmall = CreateAppIcon(GetSystemMetrics(SM_CXSMICON));
    WNDCLASSW xamlClass = wc;
    xamlClass.lpfnWndProc = XamlWindowProc;
    xamlClass.hbrBackground = nullptr;
    xamlClass.lpszClassName = kXamlClass;
    RegisterClassW(&xamlClass);
    ULONG_PTR gdiplus = 0;
    Gdiplus::GdiplusStartupInput gdiplusInput;
    Gdiplus::GdiplusStartup(&gdiplus, &gdiplusInput, nullptr);
    WNDCLASSW dropClass{};
    dropClass.lpfnWndProc = DropProc;
    dropClass.hInstance = wc.hInstance;
    dropClass.style = CS_DROPSHADOW;
    dropClass.hCursor = wc.hCursor;
    dropClass.lpszClassName = kDropClass;
    RegisterClassW(&dropClass);
    RegisterOsdClass();

    HWINEVENTHOOK hookA =
        SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW, nullptr,
                        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    HWINEVENTHOOK hookB =
        SetWinEventHook(EVENT_OBJECT_STATECHANGE, EVENT_OBJECT_LOCATIONCHANGE,
                        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    WNDCLASSW dimClass{};
    dimClass.lpfnWndProc = DimProc;
    dimClass.hInstance = wc.hInstance;
    dimClass.lpszClassName = kDimClass;
    RegisterClassW(&dimClass);
    WNDCLASSW pickerClass = dimClass;
    pickerClass.lpfnWndProc = PickerProc;
    pickerClass.style = CS_DROPSHADOW;
    pickerClass.hCursor = wc.hCursor;
    pickerClass.lpszClassName = kPickerClass;
    RegisterClassW(&pickerClass);
    HWINEVENTHOOK hookForeground =
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                        nullptr, ForegroundProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    ReregisterHotkeys();
    ReapplyAll();
    if (firstStart)
        OpenSettingsWindow();

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!msg.hwnd && msg.message == WM_HOTKEY) {
            if (msg.wParam == kAddHotkeyId)
                AddFromWindow(GetForegroundWindow());
            if (msg.wParam == kOpenHotkeyId)
                OpenSettingsWindow();
            continue;
        }
        if (!msg.hwnd && msg.message == WM_APP_SETTINGS_CHANGED) {
            ApplyWindhawkSettings();
            ReregisterHotkeys();
            PostRebuild();
            continue;
        }
        if (g_settingsWindow && IsDialogMessageW(g_settingsWindow, &msg)) {
            continue;
        }
        // Keyboard input inside the XAML island.
        if (g_source) {
            BOOL handled = FALSE;
            if (auto native =
                    g_source.try_as<IDesktopWindowXamlSourceNative2>()) {
                native->PreTranslateMessage(&msg, &handled);
            }
            if (handled)
                continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_saveTimer)
        SaveRules();  // a change which is still waiting to be saved
    for (const auto& entry : g_settleTimers)
        KillTimer(nullptr, entry.first);
    g_settleTimers.clear();
    UnregisterHotKey(nullptr, kAddHotkeyId);
    UnregisterHotKey(nullptr, kOpenHotkeyId);
    if (hookA)
        UnhookWinEvent(hookA);
    if (hookB)
        UnhookWinEvent(hookB);
    if (hookForeground)
        UnhookWinEvent(hookForeground);
    HideDim();
    ClosePicker();
    UnregisterClassW(kDimClass, GetModuleHandleW(nullptr));
    UnregisterClassW(kPickerClass, GetModuleHandleW(nullptr));
    if (g_window)
        DestroyWindow(g_window);
    if (g_settingsWindow)
        DestroyWindow(g_settingsWindow);
    if (g_xaml)
        g_xaml.Close();
    g_xaml = nullptr;
    UnregisterClassW(kXamlClass, GetModuleHandleW(nullptr));
    CloseDropdown();
    UnregisterClassW(kDropClass, GetModuleHandleW(nullptr));
    Gdiplus::GdiplusShutdown(gdiplus);
    if (g_iconBig)
        DestroyIcon(g_iconBig);
    if (g_iconSmall)
        DestroyIcon(g_iconSmall);
    if (g_pickWindow)
        DestroyWindow(g_pickWindow);
    UnregisterClassW(kPickClass, GetModuleHandleW(nullptr));
    UnregisterClassW(kWindowClass, GetModuleHandleW(nullptr));
    UnregisterOsdClass();
    RestoreAllTrackedWindows();
    CoUninitialize();
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    g_eventThreadReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_eventThreadReady)
        return FALSE;
    g_eventThread =
        CreateThread(nullptr, 0, EventThreadProc, nullptr, 0, &g_eventThreadId);
    if (g_eventThread)
        WaitForSingleObject(g_eventThreadReady, INFINITE);
    CloseHandle(g_eventThreadReady);
    return g_eventThread != nullptr;
}

void WhTool_ModSettingsChanged() {
    PostThreadMessageW(g_eventThreadId, WM_APP_SETTINGS_CHANGED, 0, 0);
}

void WhTool_ModUninit() {
    g_shuttingDown = true;
    if (!g_eventThread)
        return;
    PostThreadMessageW(g_eventThreadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_eventThread, INFINITE);
    CloseHandle(g_eventThread);
    g_eventThread = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated explorer.exe process.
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
