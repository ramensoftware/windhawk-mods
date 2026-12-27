// ==WindhawkMod==
// @id              rocketdock-modern
// @name            RocketDock Modern
// @description     Keeps RocketDock visible on Show Desktop, gives its settings windows a Windows 11 look, and backs up its settings
// @version         1.0
// @author          Frankh93
// @github          https://github.com/frankh93
// @include         RocketDock.exe
// @architecture    x86
// @compilerOptions -lcomctl32 -lgdi32 -ldwmapi -luxtheme -lgdiplus -ladvapi32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# RocketDock Modern

![RocketDock Modern settings window](https://raw.githubusercontent.com/frankh93/Rocketdock-Modern/main/rocketdock-modern-preview.png)

## Stays on Show Desktop
Win+D and the taskbar's "Show desktop" corner no longer hide your dock. It may
flicker briefly as the desktop appears.

## Windows 11 settings windows
RocketDock's settings get the Segoe UI Variable font, rounded buttons, check
boxes, radio buttons, sliders and tabs, and an icon sidebar, all using your
accent color. Choose light or dark mode, or let the mod follow Windows.

## Settings backup
Turn on **Back up dock settings to a file** to save your settings and icon list
to `rocketdock-settings.ini`, with the previous version kept as a `.bak` file.
While it's on, the settings are restored from that file if RocketDock has none,
or whenever RocketDock starts with the **Restore** option on. Icon and skin
files aren't included.

The backup files, and any settings the mod restores, remain after the mod is
disabled or removed.

For backups to stay up to date, turn off RocketDock's "portable INI" option.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- dock:
  - stayOnShowDesktop: true
    $name: Stay on Show Desktop
    $description: Keeps the dock visible after Win+D or "Show desktop"
  $name: Dock
- style:
  - theme: system
    $name: Theme
    $options:
    - system: Follow Windows
    - light: Light
    - dark: Dark
  $name: Style
- backup:
  - enabled: false
    $name: Back up dock settings to a file
    $description: |-
      Saves your settings and icon list (not the icon or skin files) to rocketdock-settings.ini. The file remains if you remove the mod. Keep RocketDock's "portable INI" option unticked.
  - folder: 'Documents\RocketDock'
    $name: Backup folder
  - restoreOnStart: false
    $name: Restore
    $description: |-
      Loads the backup when RocketDock starts. No new backups are saved while on.

      Restore on a new PC:
      1. Quit RocketDock and copy the .ini into the backup folder.
      2. Turn on the backup and "Restore", save and start RocketDock.
      3. Turn "Restore" off.
  $name: Backup
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <commctrl.h>
#include <commdlg.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <shlobj.h>
#include <uxtheme.h>
#include <windowsx.h>

#include <map>
#include <atomic>
#include <mutex>
#include <set>
#include <string>
#include <vector>

struct {
    bool stayOnShowDesktop;
    int theme;  // 0 = system, 1 = light, 2 = dark
    bool backupSettings;
    bool restoreOnStart;
    std::wstring backupFolder;
} g_settings;

HANDLE g_thread;
DWORD g_threadId;
ULONG_PTR g_gdiplusToken;

////////////////////////////////////////////////////////////////////////////////
// Part 1: keep the dock visible on Show Desktop

// Dock windows we made topmost while the desktop is focused. Only touched by
// the worker thread.
std::set<HWND> g_raised;

bool HasClass(HWND hWnd, PCWSTR name) {
    WCHAR cls[64];
    return GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) && !_wcsicmp(cls, name);
}

bool IsDockWindow(HWND hWnd) {
    return HasClass(hWnd, L"ROCKETDOCK") || HasClass(hWnd, L"RDIconWnd");
}

bool IsDesktopHost(HWND hWnd) {
    return (HasClass(hWnd, L"Progman") || HasClass(hWnd, L"WorkerW")) &&
           FindWindowExW(hWnd, nullptr, L"SHELLDLL_DefView", nullptr);
}

BOOL CALLBACK CollectOwnWindow(HWND hWnd, LPARAM lParam) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId()) {
        ((std::vector<HWND>*)lParam)->push_back(hWnd);
    }
    return TRUE;
}

// This process's top level windows, top to bottom.
std::vector<HWND> GetOwnWindows() {
    std::vector<HWND> windows;
    EnumWindows(CollectOwnWindow, (LPARAM)&windows);
    return windows;
}

constexpr UINT kMoveFlags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;

bool IsTopmost(HWND hWnd) {
    return GetWindowLongW(hWnd, GWL_EXSTYLE) & WS_EX_TOPMOST;
}

// True while the dock is raised over the desktop, and while we're moving it.
// Read on RocketDock's thread.
std::atomic<bool> g_desktopShown;
std::atomic<bool> g_raising;
std::atomic<bool> g_lowering;

// RocketDock rewrites z-order changes, so while the desktop is shown the mod
// gets the last word.
LRESULT CALLBACK DockSubclassProc(HWND hWnd, UINT msg, WPARAM wParam,
                                  LPARAM lParam, DWORD_PTR) {
    if (msg != WM_WINDOWPOSCHANGING || !(g_desktopShown || g_lowering)) {
        return DefSubclassProc(hWnd, msg, wParam, lParam);
    }
    auto pos = (WINDOWPOS*)lParam;
    if (g_lowering) {
        WINDOWPOS wanted = *pos;
        LRESULT result = DefSubclassProc(hWnd, msg, wParam, lParam);
        pos->hwndInsertAfter = wanted.hwndInsertAfter;
        pos->flags = (pos->flags & ~SWP_NOZORDER) |
                     (wanted.flags & SWP_NOZORDER);
        return result;
    }
    bool asked = !(pos->flags & SWP_NOZORDER);
    LRESULT result = DefSubclassProc(hWnd, msg, wParam, lParam);
    if (!asked && (pos->flags & SWP_NOZORDER)) {
        return result;  // Only moving or resizing
    }
    if (!g_raising && IsTopmost(hWnd)) {
        // Already where it should be. Moving it again would make it blink.
        if (!IsDockWindow(pos->hwndInsertAfter)) {
            pos->flags |= SWP_NOZORDER;
        }
    } else {
        pos->hwndInsertAfter = HWND_TOPMOST;
        pos->flags &= ~SWP_NOZORDER;
    }
    return result;
}

// Show Desktop puts the desktop above all normal windows, so the dock has to be
// topmost to stay visible.
void RaiseDock() {
    std::vector<HWND> dock;
    for (HWND hWnd : GetOwnWindows()) {
        if (IsDockWindow(hWnd)) {
            dock.push_back(hWnd);
        }
    }
    bool needed = false;
    for (HWND hWnd : dock) {
        WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, DockSubclassProc,
                                                      0);
        if (!IsTopmost(hWnd)) {
            g_raised.insert(hWnd);
            needed = true;
        }
    }
    g_desktopShown = true;
    if (!needed) {
        return;
    }

    // All in one batch, so the dock is redrawn only once. Bottom to top, so the
    // icons stay above the dock background.
    g_raising = true;
    HDWP batch = BeginDeferWindowPos((int)dock.size());
    for (auto it = dock.rbegin(); batch && it != dock.rend(); ++it) {
        batch = DeferWindowPos(batch, *it, HWND_TOPMOST, 0, 0, 0, 0,
                               kMoveFlags | SWP_NOOWNERZORDER);
    }
    BOOL ok = batch && EndDeferWindowPos(batch);
    if (!ok) {
        Wh_Log(L"Raising the dock failed, error=%u", GetLastError());
    }
    g_raising = false;
}

// Puts raised windows back to normal, below the newly focused window.
void LowerDock(HWND foreground) {
    g_desktopShown = false;
    if (g_raised.empty()) {
        return;
    }
    bool below = foreground && IsWindowVisible(foreground) &&
                 !IsTopmost(foreground);
    HWND after = foreground;
    for (HWND hWnd : GetOwnWindows()) {  // Top to bottom
        if (!g_raised.count(hWnd)) {
            continue;
        }
        // RocketDock would refuse to stop being topmost.
        g_lowering = true;
        SetWindowPos(hWnd, HWND_NOTOPMOST, 0, 0, 0, 0, kMoveFlags);
        if (below) {
            SetWindowPos(hWnd, after, 0, 0, 0, 0, kMoveFlags);
        }
        g_lowering = false;
        // Ask once more, letting RocketDock apply its own layering option.
        SetWindowPos(hWnd, below ? after : HWND_NOTOPMOST, 0, 0, 0, 0,
                     kMoveFlags);
        if (below) {
            after = hWnd;
        }
    }
    g_raised.clear();
}

void RestoreIfMinimized(HWND hWnd) {
    if (IsIconic(hWnd)) {
        ShowWindowAsync(hWnd, SW_SHOWNOACTIVATE);
    }
}

// True if the desktop is above any dock window, as after Show Desktop.
bool IsDockCovered() {
    HWND progman = FindWindowW(L"Progman", nullptr);
    HWND host = progman && IsDesktopHost(progman) ? progman : nullptr;
    for (HWND w = nullptr;
         !host && (w = FindWindowExW(nullptr, w, L"WorkerW", nullptr));) {
        if (IsDesktopHost(w)) {
            host = w;
        }
    }
    if (!host) {
        return false;
    }
    for (HWND hWnd : GetOwnWindows()) {
        if (!IsDockWindow(hWnd) || !IsWindowVisible(hWnd)) {
            continue;
        }
        for (HWND above = hWnd; (above = GetWindow(above, GW_HWNDPREV));) {
            if (above == host) {
                return true;
            }
        }
    }
    return false;
}

// Windows the shell focuses while the desktop stays shown.
bool IsShellClass(PCWSTR cls) {
    static constexpr PCWSTR kClasses[] = {
        L"Shell_TrayWnd",       L"Shell_SecondaryTrayWnd",
        L"ForegroundStaging",   L"XamlExplorerHostIslandWindow",
        L"Windows.UI.Core.CoreWindow",
    };
    for (PCWSTR name : kClasses) {
        if (!_wcsicmp(cls, name)) {
            return true;
        }
    }
    return false;
}

// The window the dock was last lowered for, and one that turned out to leave
// the desktop shown, such as a dialog opened over it. Only used by the worker.
HWND g_loweredFor;
HWND g_keepRaisedFor;

void UpdateDock() {
    HWND foreground = GetForegroundWindow();
    WCHAR cls[64] = L"";
    if (foreground) {
        GetClassNameW(foreground, cls, ARRAYSIZE(cls));
    }
    // The focused desktop window isn't always the one holding the icons.
    bool desktop = !_wcsicmp(cls, L"Progman") || !_wcsicmp(cls, L"WorkerW");
    bool covered = IsDockCovered();
    // Clicking the desktop doesn't cover the dock, Show Desktop does.
    if (foreground != g_keepRaisedFor) {
        g_keepRaisedFor = nullptr;
    }
    if (covered) {
        // Lowering for this window hid the dock, so don't do it again.
        if (foreground == g_loweredFor) {
            g_keepRaisedFor = foreground;
        }
        RaiseDock();
    } else if (foreground && !desktop && !IsShellClass(cls) &&
               !IsDockWindow(foreground) && _wcsicmp(cls, L"RDTitleWnd") &&
               foreground != g_keepRaisedFor) {
        g_loweredFor = g_raised.empty() ? g_loweredFor : foreground;
        LowerDock(foreground);
    }
}

// Explorer may reorder windows a moment after an event, so the dock is checked
// right away and a few more times after. Only used by the worker thread.
constexpr UINT kRecheckDelays[] = {50, 100, 250, 600, 1000};
UINT_PTR g_dockTimer;
size_t g_dockStep;

void ScheduleDockCheck() {
    UpdateDock();
    g_dockStep = 0;
    g_dockTimer = SetTimer(nullptr, g_dockTimer, kRecheckDelays[0], nullptr);
}

void StopDockChecks() {
    if (g_dockTimer) {
        KillTimer(nullptr, g_dockTimer);
        g_dockTimer = 0;
    }
}

void OnDockTimer() {
    UpdateDock();
    if (++g_dockStep < ARRAYSIZE(kRecheckDelays)) {
        g_dockTimer = SetTimer(nullptr, g_dockTimer,
                               kRecheckDelays[g_dockStep], nullptr);
    } else {
        StopDockChecks();
    }
}


////////////////////////////////////////////////////////////////////////////////
// Part 2: Windows 11 look for the settings windows

enum class Kind { TopLevel, Child };

// A window's class never changes, so it's looked up once, when subclassing.
enum class Control { Other, Button, Static, Trackbar, Tabs, ListView, Dialog };

Control ControlOf(HWND hWnd) {
    static constexpr struct {
        PCWSTR name;
        Control control;
    } kClasses[] = {
        {L"Button", Control::Button},       {L"Static", Control::Static},
        {TRACKBAR_CLASSW, Control::Trackbar}, {WC_TABCONTROLW, Control::Tabs},
        {WC_LISTVIEWW, Control::ListView},  {L"#32770", Control::Dialog},
    };
    WCHAR cls[64];
    if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls))) {
        for (const auto& entry : kClasses) {
            if (!_wcsicmp(cls, entry.name)) {
                return entry.control;
            }
        }
    }
    return Control::Other;
}

// Passed to the subclass procedure as its reference data.
constexpr DWORD_PTR PackRefData(Kind kind, Control control) {
    return (DWORD_PTR)control << 1 | (DWORD_PTR)kind;
}

struct WindowState {
    HFONT originalFont = nullptr;
    HFONT newFont = nullptr;
    bool hot = false;
    bool borderRemoved = false;
    LONG originalStyle = 0;
    LONG originalExStyle = 0;
};

std::mutex g_mutex;
// Message hooks per UI thread. Only touched by the worker thread.
std::map<DWORD, HHOOK> g_hooks;
std::map<HWND, WindowState> g_windows;

bool g_dark;
COLORREF g_bg, g_control, g_hover, g_border, g_text, g_disabled, g_accent,
    g_onAccent;
HBRUSH g_bgBrush, g_controlBrush;
// Brushes are kept until unload, a window may still be using an old one.
std::map<COLORREF, HBRUSH> g_brushes;

DWORD ReadDword(PCWSTR key, PCWSTR value, DWORD fallback) {
    DWORD data = 0, size = sizeof(data);
    if (RegGetValueW(HKEY_CURRENT_USER, key, value, RRF_RT_REG_DWORD, nullptr,
                     &data, &size) != ERROR_SUCCESS) {
        return fallback;
    }
    return data;
}

void UpdatePalette() {
    g_dark =
        g_settings.theme == 2 ||
        (g_settings.theme == 0 &&
         !ReadDword(L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                    L"Personalize",
                    L"AppsUseLightTheme", 1));

    g_bg = g_dark ? RGB(32, 32, 32) : RGB(243, 243, 243);
    g_control = g_dark ? RGB(45, 45, 45) : RGB(255, 255, 255);
    g_hover = g_dark ? RGB(56, 56, 56) : RGB(234, 234, 234);
    g_border = g_dark ? RGB(72, 72, 72) : RGB(205, 205, 205);
    g_text = g_dark ? RGB(255, 255, 255) : RGB(26, 26, 26);
    g_disabled = g_dark ? RGB(130, 130, 130) : RGB(150, 150, 150);

    // Stored as ABGR, which matches COLORREF once alpha is removed.
    g_accent = ReadDword(L"Software\\Microsoft\\Windows\\DWM", L"AccentColor",
                         0x00D47800) &
               0x00FFFFFF;
    if (g_dark) {
        g_accent = RGB((GetRValue(g_accent) + 255) / 2,
                       (GetGValue(g_accent) + 255) / 2,
                       (GetBValue(g_accent) + 255) / 2);
    }
    int luma = (GetRValue(g_accent) * 299 + GetGValue(g_accent) * 587 +
                GetBValue(g_accent) * 114) /
               1000;
    g_onAccent = luma > 140 ? RGB(0, 0, 0) : RGB(255, 255, 255);

    auto brush = [](COLORREF c) {
        HBRUSH& b = g_brushes[c];
        if (!b) {
            b = CreateSolidBrush(c);
        }
        return b;
    };
    g_bgBrush = brush(g_bg);
    g_controlBrush = brush(g_control);
}

// Undocumented uxtheme functions are only exported by ordinal.
template <typename T>
T UxThemeProc(WORD ordinal) {
    HMODULE uxtheme = GetModuleHandleW(L"uxtheme.dll");
    return uxtheme ? (T)(void*)GetProcAddress(uxtheme,
                                              MAKEINTRESOURCEA(ordinal))
                   : nullptr;
}

// Without this, a window keeps light scrollbars even with a dark theme.
void AllowDark(HWND hWnd, bool dark) {
    using AllowDarkModeForWindow_t = bool(WINAPI*)(HWND, bool);
    static const auto allow = UxThemeProc<AllowDarkModeForWindow_t>(133);
    // List boxes can draw their selected row white with this, so skip them.
    if (allow && !HasClass(hWnd, L"ListBox") && !HasClass(hWnd, L"ComboLBox")) {
        allow(hWnd, dark);
    }
}

// Windows' open and save dialogs are left light: parts of them, like the
// search box, don't turn dark properly in this app. This holds the thread that
// is showing one, so that nothing on it gets themed meanwhile.
std::atomic<DWORD> g_pickerThread{0};

bool IsOnPickerThread(HWND hWnd) {
    DWORD thread = g_pickerThread;
    return thread && GetWindowThreadProcessId(hWnd, nullptr) == thread;
}

// The folder picker's tree is re-themed by the shell after we've themed it.
using SetWindowTheme_t = decltype(&SetWindowTheme);
SetWindowTheme_t SetWindowTheme_Original;
HRESULT WINAPI SetWindowTheme_Hook(HWND hWnd, LPCWSTR app, LPCWSTR ids) {
    if (g_dark && !IsOnPickerThread(hWnd) && app && !_wcsicmp(app, L"Explorer") &&
        HasClass(hWnd, WC_TREEVIEWW)) {
        AllowDark(hWnd, true);
        app = L"DarkMode_Explorer";
    }
    return SetWindowTheme_Original(hWnd, app, ids);
}

// Gets dark menus and scrollbars.
void SetAppDarkMode(bool dark) {
    using SetPreferredAppMode_t = int(WINAPI*)(int);
    using Void_t = void(WINAPI*)();
    static const auto setMode = UxThemeProc<SetPreferredAppMode_t>(135);
    static const auto refresh = UxThemeProc<Void_t>(104);
    static const auto flush = UxThemeProc<Void_t>(136);
    if (setMode) {
        setMode(dark ? 2 : 3);  // ForceDark : ForceLight
    }
    if (refresh) {
        refresh();
    }
    if (flush) {
        flush();
    }
}

template <typename Show, typename Params>
BOOL ShowLightPicker(Show show, Params params) {
    DWORD previous = g_pickerThread.exchange(GetCurrentThreadId());
    SetAppDarkMode(false);
    BOOL result = show(params);
    g_pickerThread = previous;
    if (!previous) {
        SetAppDarkMode(g_dark);
    }
    return result;
}

using PickerW_t = BOOL(WINAPI*)(LPOPENFILENAMEW);
using PickerA_t = BOOL(WINAPI*)(LPOPENFILENAMEA);
PickerW_t GetOpenFileNameW_Original, GetSaveFileNameW_Original;
PickerA_t GetOpenFileNameA_Original, GetSaveFileNameA_Original;

BOOL WINAPI GetOpenFileNameW_Hook(LPOPENFILENAMEW params) {
    return ShowLightPicker(GetOpenFileNameW_Original, params);
}
BOOL WINAPI GetSaveFileNameW_Hook(LPOPENFILENAMEW params) {
    return ShowLightPicker(GetSaveFileNameW_Original, params);
}
BOOL WINAPI GetOpenFileNameA_Hook(LPOPENFILENAMEA params) {
    return ShowLightPicker(GetOpenFileNameA_Original, params);
}
BOOL WINAPI GetSaveFileNameA_Hook(LPOPENFILENAMEA params) {
    return ShowLightPicker(GetSaveFileNameA_Original, params);
}

void HookFilePickers() {
    HMODULE comdlg = LoadLibraryW(L"comdlg32.dll");
    if (!comdlg) {
        return;
    }
    auto hook = [comdlg](PCSTR name, void* replacement, void** original) {
        if (void* target = (void*)GetProcAddress(comdlg, name)) {
            Wh_SetFunctionHook(target, replacement, original);
        }
    };
    hook("GetOpenFileNameW", (void*)GetOpenFileNameW_Hook,
         (void**)&GetOpenFileNameW_Original);
    hook("GetSaveFileNameW", (void*)GetSaveFileNameW_Hook,
         (void**)&GetSaveFileNameW_Original);
    hook("GetOpenFileNameA", (void*)GetOpenFileNameA_Hook,
         (void**)&GetOpenFileNameA_Original);
    hook("GetSaveFileNameA", (void*)GetSaveFileNameA_Hook,
         (void**)&GetSaveFileNameA_Original);
}

Gdiplus::Color Argb(COLORREF c) {
    return Gdiplus::Color(255, GetRValue(c), GetGValue(c), GetBValue(c));
}

void RoundRectangle(HDC dc, RECT rc, int radius, COLORREF fill, COLORREF line,
                    bool filled = true) {
    Gdiplus::Graphics g(dc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    float x = (float)rc.left, y = (float)rc.top;
    float w = (float)(rc.right - rc.left - 1), h = (float)(rc.bottom - rc.top - 1);
    float d = (float)radius * 2;
    if (d > w) d = w;
    if (d > h) d = h;
    if (d < 1) return;

    Gdiplus::GraphicsPath path;
    path.AddArc(x, y, d, d, 180, 90);
    path.AddArc(x + w - d, y, d, d, 270, 90);
    path.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    path.AddArc(x, y + h - d, d, d, 90, 90);
    path.CloseFigure();

    if (filled) {
        Gdiplus::SolidBrush brush(Argb(fill));
        g.FillPath(&brush, &path);
    }
    Gdiplus::Pen pen(Argb(line), 1.0f);
    g.DrawPath(&pen, &path);
}

// The DPI doesn't change while the process runs.
int Scale(int value) {
    static const int dpi = [] {
        HDC dc = GetDC(nullptr);
        int result = GetDeviceCaps(dc, LOGPIXELSY);
        ReleaseDC(nullptr, dc);
        return result;
    }();
    return MulDiv(value, dpi, 96);
}

// Whether we can paint a button ourselves, going by its style.
bool HasPaintableStyle(HWND button) {
    LONG style = GetWindowLongW(button, GWL_STYLE);
    return !(style & (BS_BITMAP | BS_ICON)) &&
           (style & BS_TYPEMASK) != BS_OWNERDRAW;
}

bool IsCustomPaintedButton(HWND hWnd) {
    return HasClass(hWnd, L"Button") && HasPaintableStyle(hWnd);
}

void PaintButton(HWND hWnd, HDC dc, bool hot) {
    RECT rc;
    GetClientRect(hWnd, &rc);

    LONG style = GetWindowLongW(hWnd, GWL_STYLE);
    UINT type = style & BS_TYPEMASK;
    bool groupBox = type == BS_GROUPBOX;
    bool radio = type == BS_RADIOBUTTON || type == BS_AUTORADIOBUTTON;
    bool check = type == BS_CHECKBOX || type == BS_AUTOCHECKBOX ||
                 type == BS_3STATE || type == BS_AUTO3STATE;
    if (style & BS_PUSHLIKE) {
        radio = check = false;
    }

    bool enabled = IsWindowEnabled(hWnd);
    LRESULT checkState = SendMessageW(hWnd, BM_GETCHECK, 0, 0);
    LRESULT state = SendMessageW(hWnd, BM_GETSTATE, 0, 0);
    bool focusRing = (state & BST_FOCUS) &&
                     !(SendMessageW(hWnd, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS);

    WCHAR text[512] = L"";
    GetWindowTextW(hWnd, text, ARRAYSIZE(text));

    HFONT font = (HFONT)SendMessageW(hWnd, WM_GETFONT, 0, 0);
    HGDIOBJ oldFont = SelectObject(dc, font ? font : GetStockObject(DEFAULT_GUI_FONT));
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, enabled ? g_text : g_disabled);

    int radius = Scale(4);

    if (groupBox) {
        SIZE size{};
        GetTextExtentPoint32W(dc, text, lstrlenW(text), &size);
        if (!size.cy) size.cy = Scale(12);
        RECT card = rc;
        card.top += size.cy / 2;
        RoundRectangle(dc, card, radius * 2, 0, g_border, false);
        if (*text) {
            RECT label = {rc.left + Scale(8), rc.top,
                          rc.left + Scale(16) + size.cx, rc.top + size.cy};
            FillRect(dc, &label, g_bgBrush);
            DrawTextW(dc, text, -1, &label, DT_CENTER | DT_SINGLELINE);
        }
    } else if (check || radio) {
        FillRect(dc, &rc, g_bgBrush);
        int box = Scale(14);
        if (box > rc.bottom) box = rc.bottom;
        int top = (rc.bottom - box) / 2;
        RECT mark = {0, top, box, top + box};
        bool on = checkState != BST_UNCHECKED;
        COLORREF accent = enabled ? g_accent : g_disabled;
        RoundRectangle(dc, mark, radio ? box : radius,
                       on ? accent : hot ? g_hover : g_control,
                       on ? accent : g_disabled);
        if (on) {
            Gdiplus::Graphics g(dc);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            if (radio) {
                Gdiplus::SolidBrush dot(Argb(g_onAccent));
                g.FillEllipse(&dot, box * 0.29f, top + box * 0.29f, box * 0.38f,
                              box * 0.38f);
            } else {
                Gdiplus::Pen pen(Argb(g_onAccent), box / 9.0f);
                if (checkState == BST_INDETERMINATE) {
                    g.DrawLine(&pen, box * 0.25f, top + box * 0.5f, box * 0.72f,
                               top + box * 0.5f);
                } else {
                    Gdiplus::PointF p[] = {{box * 0.22f, top + box * 0.50f},
                                           {box * 0.42f, top + box * 0.68f},
                                           {box * 0.74f, top + box * 0.32f}};
                    g.DrawLines(&pen, p, 3);
                }
            }
        }
        RECT label = rc;
        label.left = box + Scale(6);
        UINT flags = DT_LEFT;
        if (style & BS_MULTILINE) {
            flags |= DT_WORDBREAK;
            RECT measured = label;
            DrawTextW(dc, text, -1, &measured, flags | DT_CALCRECT);
            int height = measured.bottom - measured.top;
            if (height < rc.bottom) label.top = (rc.bottom - height) / 2;
        } else {
            flags |= DT_VCENTER | DT_SINGLELINE;
        }
        DrawTextW(dc, text, -1, &label, flags);
        if (focusRing) {
            RoundRectangle(dc, rc, radius, 0, g_text, false);
        }
    } else {
        FillRect(dc, &rc, g_bgBrush);
        bool pushed = (state & BST_PUSHED) || checkState == BST_CHECKED;
        bool primary = type == BS_DEFPUSHBUTTON && enabled;
        COLORREF fill = primary ? g_accent : pushed || hot ? g_hover : g_control;
        COLORREF line = primary ? g_accent : g_border;
        RoundRectangle(dc, rc, radius, fill, focusRing ? g_text : line);
        if (primary) SetTextColor(dc, g_onAccent);
        RECT label = rc;
        InflateRect(&label, -3, -2);
        UINT flags = DT_CENTER;
        if (style & BS_MULTILINE) {
            flags |= DT_WORDBREAK;
        } else {
            flags |= DT_VCENTER | DT_SINGLELINE;
        }
        DrawTextW(dc, text, -1, &label, flags);
    }

    SelectObject(dc, oldFont);
}

// Draws off screen, and copies the result to the window when destroyed.
struct BackBuffer {
    HDC target;
    RECT rc;
    HDC dc;
    HBITMAP bitmap;
    HGDIOBJ oldBitmap;

    BackBuffer(HWND hWnd, HDC targetDc) : target(targetDc) {
        GetClientRect(hWnd, &rc);
        dc = CreateCompatibleDC(target);
        bitmap = CreateCompatibleBitmap(target, rc.right, rc.bottom);
        oldBitmap = SelectObject(dc, bitmap);
    }

    ~BackBuffer() {
        BitBlt(target, 0, 0, rc.right, rc.bottom, dc, 0, 0, SRCCOPY);
        SelectObject(dc, oldBitmap);
        DeleteObject(bitmap);
        DeleteDC(dc);
    }

    BackBuffer(const BackBuffer&) = delete;
    BackBuffer& operator=(const BackBuffer&) = delete;
};

// A group box is painted directly, since it must not paint over the controls
// inside it.
void PaintButtonBuffered(HWND hWnd, HDC target, bool hot) {
    if ((GetWindowLongW(hWnd, GWL_STYLE) & BS_TYPEMASK) == BS_GROUPBOX) {
        PaintButton(hWnd, target, hot);
        return;
    }
    BackBuffer buffer(hWnd, target);
    PaintButton(hWnd, buffer.dc, hot);
}

void PaintTabs(HWND hWnd, HDC dc) {
    RECT rc;
    GetClientRect(hWnd, &rc);

    int saved = SaveDC(dc);

    // Don't paint over sibling controls that sit on top of the tab control.
    HWND parent = GetParent(hWnd);
    for (HWND w = GetWindow(parent, GW_CHILD); w; w = GetWindow(w, GW_HWNDNEXT)) {
        if (w == hWnd || !IsWindowVisible(w)) continue;
        RECT r;
        GetWindowRect(w, &r);
        MapWindowPoints(nullptr, hWnd, (POINT*)&r, 2);
        ExcludeClipRect(dc, r.left, r.top, r.right, r.bottom);
    }

    FillRect(dc, &rc, g_bgBrush);

    HFONT font = (HFONT)SendMessageW(hWnd, WM_GETFONT, 0, 0);
    SelectObject(dc, font ? font : GetStockObject(DEFAULT_GUI_FONT));
    SetBkMode(dc, TRANSPARENT);

    int selected = TabCtrl_GetCurSel(hWnd);
    int count = TabCtrl_GetItemCount(hWnd);
    for (int i = 0; i < count; i++) {
        WCHAR text[256] = L"";
        TCITEMW item{};
        item.mask = TCIF_TEXT;
        item.pszText = text;
        item.cchTextMax = ARRAYSIZE(text);
        SendMessageW(hWnd, TCM_GETITEMW, i, (LPARAM)&item);

        RECT r;
        TabCtrl_GetItemRect(hWnd, i, &r);
        if (i == selected) {
            RoundRectangle(dc, r, Scale(4), g_control, g_border);
            RECT bar = {r.left + (r.right - r.left) / 3, r.bottom - Scale(3),
                        r.right - (r.right - r.left) / 3, r.bottom};
            RoundRectangle(dc, bar, Scale(2), g_accent, g_accent);
        }
        SetTextColor(dc, g_text);
        DrawTextW(dc, item.pszText, -1, &r,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

    RestoreDC(dc, saved);
}

void PaintTrackbar(HWND hWnd, HDC target) {
    // Double buffered, so the old thumb position never shows through.
    BackBuffer buffer(hWnd, target);
    HDC dc = buffer.dc;
    const RECT& client = buffer.rc;
    FillRect(dc, &client, g_bgBrush);

    bool vertical = GetWindowLongW(hWnd, GWL_STYLE) & TBS_VERT;
    bool enabled = IsWindowEnabled(hWnd);

    RECT channel{}, thumb{};
    SendMessageW(hWnd, TBM_GETCHANNELRECT, 0, (LPARAM)&channel);
    SendMessageW(hWnd, TBM_GETTHUMBRECT, 0, (LPARAM)&thumb);
    // For vertical trackbars the channel rect comes with x and y swapped.
    if (vertical) {
        channel = {channel.top, channel.left, channel.bottom, channel.right};
    }

    int size = Scale(4);
    int d = Scale(16);
    int cx = (thumb.left + thumb.right) / 2;
    int cy = (thumb.top + thumb.bottom) / 2;
    RECT filled;
    if (vertical) {
        if (d > client.right) d = client.right;
        channel.left = cx - size / 2;
        channel.right = channel.left + size;
        filled = channel;
        filled.bottom = cy;
    } else {
        if (d > client.bottom) d = client.bottom;
        channel.top = cy - size / 2;
        channel.bottom = channel.top + size;
        filled = channel;
        filled.right = cx;
    }

    COLORREF accent = enabled ? g_accent : g_disabled;
    RoundRectangle(dc, channel, size, g_border, g_border);
    RoundRectangle(dc, filled, size, accent, accent);

    RECT knob = {cx - d / 2, cy - d / 2, cx - d / 2 + d, cy - d / 2 + d};
    RoundRectangle(dc, knob, d, accent, g_control);
}

// The page list on the left of Dock Settings.
bool IsSidebarList(HWND listView) {
    return GetDlgCtrlID(listView) == 1052;
}

bool IsSidebar(HWND hWnd) {
    return IsSidebarList(hWnd) && HasClass(hWnd, WC_LISTVIEWW);
}

int CALLBACK FontFound(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM found) {
    *(bool*)found = true;
    return 0;
}

// Windows 11 has Segoe Fluent Icons, Windows 10 has the same glyphs in MDL2.
PCWSTR FindIconFont(HDC dc) {
    LOGFONTW lf{};
    lf.lfCharSet = DEFAULT_CHARSET;
    wcscpy_s(lf.lfFaceName, L"Segoe Fluent Icons");
    bool found = false;
    EnumFontFamiliesExW(dc, &lf, FontFound, (LPARAM)&found, 0);
    return found ? L"Segoe Fluent Icons" : L"Segoe MDL2 Assets";
}


void PaintSidebar(HWND hWnd, HDC target) {
    // General, Icons, Position, Style, Behavior, About
    static const WCHAR glyphs[] = {0xE713, 0xE71D, 0xE7C2,
                                   0xE790, 0xE945, 0xE946};

    BackBuffer buffer(hWnd, target);
    HDC dc = buffer.dc;
    const RECT& client = buffer.rc;
    FillRect(dc, &client, g_bgBrush);
    SetBkMode(dc, TRANSPARENT);

    HFONT textFont = (HFONT)SendMessageW(hWnd, WM_GETFONT, 0, 0);
    static const PCWSTR iconFontName = FindIconFont(dc);
    HFONT iconFont = CreateFontW(
        -Scale(22), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH, iconFontName);
    HGDIOBJ oldFont = SelectObject(dc, iconFont);

    int count = ListView_GetItemCount(hWnd);
    for (int i = 0; i < count; i++) {
        RECT r;
        if (!ListView_GetItemRect(hWnd, i, &r, LVIR_BOUNDS)) continue;
        // Use the same width for every item, whatever its label's length.
        r.left = client.left + Scale(3);
        r.right = client.right - Scale(3);

        bool selected =
            ListView_GetItemState(hWnd, i, LVIS_SELECTED) & LVIS_SELECTED;
        if (selected) {
            RoundRectangle(dc, r, Scale(6), g_hover, g_hover);
            int height = r.bottom - r.top;
            RECT bar = {r.left, r.top + height / 4, r.left + Scale(3),
                        r.bottom - height / 4};
            RoundRectangle(dc, bar, Scale(2), g_accent, g_accent);
        }

        RECT icon = r;
        icon.top += Scale(6);
        icon.bottom = icon.top + Scale(24);
        if (i < (int)ARRAYSIZE(glyphs)) {
            SelectObject(dc, iconFont);
            SetTextColor(dc, selected ? g_accent : g_text);
            DrawTextW(dc, &glyphs[i], 1, &icon,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP);
        }

        WCHAR text[64] = L"";
        LVITEMW item{};
        item.pszText = text;
        item.cchTextMax = ARRAYSIZE(text);
        SendMessageW(hWnd, LVM_GETITEMTEXTW, i, (LPARAM)&item);
        RECT label = r;
        label.top = icon.bottom + Scale(2);
        SelectObject(dc,
                     textFont ? textFont : GetStockObject(DEFAULT_GUI_FONT));
        SetTextColor(dc, g_text);
        DrawTextW(dc, item.pszText, -1, &label,
                  DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    }

    SelectObject(dc, oldFont);
    DeleteObject(iconFont);
}

// Disabled labels are drawn embossed by Windows, which is unreadable on dark.
bool IsDisabledLabel(HWND hWnd) {  // hWnd is a Static control
    if (IsWindowEnabled(hWnd)) {
        return false;
    }
    LONG type = GetWindowLongW(hWnd, GWL_STYLE) & SS_TYPEMASK;
    return type == SS_LEFT || type == SS_CENTER || type == SS_RIGHT ||
           type == SS_SIMPLE || type == SS_LEFTNOWORDWRAP;
}

void PaintDisabledLabel(HWND hWnd, HDC dc) {
    RECT rc;
    GetClientRect(hWnd, &rc);
    FillRect(dc, &rc, g_bgBrush);

    WCHAR text[512] = L"";
    GetWindowTextW(hWnd, text, ARRAYSIZE(text));
    HFONT font = (HFONT)SendMessageW(hWnd, WM_GETFONT, 0, 0);
    HGDIOBJ old = SelectObject(dc, font ? font : GetStockObject(DEFAULT_GUI_FONT));
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, g_disabled);

    LONG style = GetWindowLongW(hWnd, GWL_STYLE);
    LONG type = style & SS_TYPEMASK;
    UINT flags = type == SS_CENTER  ? DT_CENTER
                 : type == SS_RIGHT ? DT_RIGHT
                                    : DT_LEFT;
    flags |= type == SS_LEFTNOWORDWRAP || type == SS_SIMPLE ? DT_SINGLELINE
                                                            : DT_WORDBREAK;
    if (style & SS_NOPREFIX) flags |= DT_NOPREFIX;
    DrawTextW(dc, text, -1, &rc, flags);
    SelectObject(dc, old);
}

void ApplyControlTheme(HWND hWnd) {
    AllowDark(hWnd, g_dark);
    if (IsCustomPaintedButton(hWnd) || IsSidebar(hWnd)) {
        // We paint these. Without a theme there are no hover animations
        // drawing over our paint.
        SetWindowTheme(hWnd, L"", L"");
    } else if (HasClass(hWnd, L"ComboBox") || HasClass(hWnd, L"Edit")) {
        SetWindowTheme(hWnd, g_dark ? L"DarkMode_CFD" : nullptr, nullptr);
    } else {
        SetWindowTheme(hWnd, g_dark ? L"DarkMode_Explorer" : L"Explorer",
                       nullptr);
    }

    if (HasClass(hWnd, WC_LISTVIEWW)) {
        ListView_SetBkColor(hWnd, g_control);
        ListView_SetTextBkColor(hWnd, g_control);
        ListView_SetTextColor(hWnd, g_text);
    } else if (HasClass(hWnd, WC_TREEVIEWW)) {
        TreeView_SetBkColor(hWnd, g_control);
        TreeView_SetTextColor(hWnd, g_text);
    }
}

void ApplyFrameTheme(HWND hWnd) {
    BOOL dark = g_dark;
    DwmSetWindowAttribute(hWnd, 20 /* immersive dark mode */, &dark,
                          sizeof(dark));
    int corner = 2;  // Round
    DwmSetWindowAttribute(hWnd, 33 /* corner preference */, &corner,
                          sizeof(corner));
    COLORREF caption = g_bg;
    DwmSetWindowAttribute(hWnd, 35 /* caption color */, &caption,
                          sizeof(caption));
}

void ApplyFont(HWND hWnd) {
    HFONT original = (HFONT)SendMessageW(hWnd, WM_GETFONT, 0, 0);
    LOGFONTW lf{};
    if (!original || !GetObjectW(original, sizeof(lf), &lf)) {
        return;
    }
    // Leave symbol fonts alone.
    if (lf.lfCharSet == SYMBOL_CHARSET) {
        return;
    }
    // Same height as before, so fixed dialog layouts don't clip.
    wcscpy_s(lf.lfFaceName, L"Segoe UI Variable Text");
    lf.lfQuality = CLEARTYPE_QUALITY;
    HFONT font = CreateFontIndirectW(&lf);
    if (!font) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_windows[hWnd].originalFont = original;
        g_windows[hWnd].newFont = font;
    }
    SendMessageW(hWnd, WM_SETFONT, (WPARAM)font, TRUE);
}

BOOL CALLBACK ThemeChildProc(HWND child, LPARAM) {
    ApplyControlTheme(child);
    return TRUE;
}

// The highlight is wider than the list's own clickable area. Returns false for
// a click outside every highlight, otherwise moves the click onto the item.
bool SidebarHit(HWND hWnd, LPARAM& lParam) {
    POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    int count = ListView_GetItemCount(hWnd);
    for (int i = 0; i < count; i++) {
        RECT bounds, icon;
        if (!ListView_GetItemRect(hWnd, i, &bounds, LVIR_BOUNDS) ||
            !ListView_GetItemRect(hWnd, i, &icon, LVIR_ICON)) {
            continue;
        }
        if (pt.y >= bounds.top && pt.y < bounds.bottom) {
            lParam = MAKELPARAM((icon.left + icon.right) / 2,
                                (icon.top + icon.bottom) / 2);
            return true;
        }
    }
    return false;
}

// Lets the list handle a message without drawing anything itself.
LRESULT SidebarDefault(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    DefSubclassProc(hWnd, WM_SETREDRAW, FALSE, 0);
    LRESULT result = DefSubclassProc(hWnd, msg, wParam, lParam);
    if (IsWindow(hWnd)) {
        DefSubclassProc(hWnd, WM_SETREDRAW, TRUE, 0);
        RedrawWindow(hWnd, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_NOERASE | RDW_UPDATENOW);
    }
    return result;
}

LRESULT CALLBACK SettingsSubclassProc(HWND hWnd, UINT msg, WPARAM wParam,
                                      LPARAM lParam, DWORD_PTR refData) {
    Kind kind = (Kind)(refData & 1);
    Control control = (Control)(refData >> 1);
    bool sidebar = control == Control::ListView && IsSidebarList(hWnd);
    bool trackbar = control == Control::Trackbar;
    // Checked when needed, since a button's style can change.
    auto paintedButton = [&] {
        return control == Control::Button && HasPaintableStyle(hWnd);
    };

    if (sidebar) {
        switch (msg) {
            case WM_LBUTTONDOWN:
            case WM_LBUTTONDBLCLK:
            case WM_RBUTTONDOWN:
            case WM_RBUTTONDBLCLK: {
                // Clicks on empty space would clear the selection.
                if (!SidebarHit(hWnd, lParam)) {
                    return 0;
                }
                return SidebarDefault(hWnd, msg, wParam, lParam);
            }
            case WM_KEYDOWN:
            case WM_SETFOCUS:
            case WM_KILLFOCUS:
            case LVM_SETITEMSTATE:
                return SidebarDefault(hWnd, msg, wParam, lParam);
        }
    }

    // Slider position and mouse wheel changes.
    if ((msg == WM_MOUSEWHEEL || msg == TBM_SETPOS ||
         msg == TBM_SETRANGE) &&
        trackbar) {
        LRESULT result = DefSubclassProc(hWnd, msg, wParam, lParam);
        InvalidateRect(hWnd, nullptr, FALSE);
        return result;
    }

    switch (msg) {
        case WM_CTLCOLORDLG:
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLORBTN: {
            HDC dc = (HDC)wParam;
            bool enabled = IsWindowEnabled((HWND)lParam);
            SetTextColor(dc, enabled ? g_text : g_disabled);
            SetBkColor(dc, g_bg);
            return (LRESULT)g_bgBrush;
        }

        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX:
            SetTextColor((HDC)wParam, g_text);
            SetBkColor((HDC)wParam, g_control);
            return (LRESULT)g_controlBrush;

        case WM_ERASEBKGND:
            if (trackbar || sidebar ||
                (paintedButton() &&
                 (GetWindowLongW(hWnd, GWL_STYLE) & BS_TYPEMASK) !=
                     BS_GROUPBOX)) {
                return 1;
            }
            if (kind == Kind::TopLevel || control == Control::Dialog) {
                RECT rc;
                GetClientRect(hWnd, &rc);
                FillRect((HDC)wParam, &rc, g_bgBrush);
                return 1;
            }
            break;

        case WM_PAINT:
        case WM_PRINTCLIENT: {
            bool button = paintedButton();
            bool tabs = control == Control::Tabs;
            bool label = control == Control::Static && IsDisabledLabel(hWnd);
            if (!button && !tabs && !trackbar && !label && !sidebar) {
                break;
            }
            bool hot = false;
            {
                std::lock_guard<std::mutex> lock(g_mutex);
                hot = g_windows[hWnd].hot;
            }
            PAINTSTRUCT ps;
            HDC dc = wParam ? (HDC)wParam : BeginPaint(hWnd, &ps);
            if (button) {
                PaintButtonBuffered(hWnd, dc, hot);
            } else if (tabs) {
                PaintTabs(hWnd, dc);
            } else if (trackbar) {
                PaintTrackbar(hWnd, dc);
            } else if (sidebar) {
                PaintSidebar(hWnd, dc);
            } else {
                PaintDisabledLabel(hWnd, dc);
            }
            if (!wParam) {
                EndPaint(hWnd, &ps);
            }
            return 0;
        }

        case WM_MOUSEMOVE:
        case WM_MOUSELEAVE: {
            if (sidebar && GetCapture() != hWnd) {
                return 0;
            }
            if (trackbar) {
                LRESULT result = DefSubclassProc(hWnd, msg, wParam, lParam);
                if (GetCapture() == hWnd) {
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
                return result;
            }
            if (!paintedButton()) {
                break;
            }
            bool hot = msg == WM_MOUSEMOVE;
            bool changed;
            {
                std::lock_guard<std::mutex> lock(g_mutex);
                changed = g_windows[hWnd].hot != hot;
                g_windows[hWnd].hot = hot;
            }
            // The default hover handling draws straight to the screen. It's only
            // needed while the mouse button is held.
            LRESULT result = GetCapture() == hWnd
                                 ? DefSubclassProc(hWnd, msg, wParam, lParam)
                                 : 0;
            if (changed || GetCapture() == hWnd) {
                if (hot) {
                    TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hWnd, 0};
                    TrackMouseEvent(&tme);
                }
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return result;
        }

        // The classic button draws directly on these, so paint over it.
        case BM_SETCHECK:
        case BM_SETSTATE:
        case BM_SETSTYLE:
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
        case WM_LBUTTONUP:
        case WM_KEYDOWN:
        case WM_KEYUP:
        case WM_SETFOCUS:
        case WM_KILLFOCUS:
        case WM_ENABLE:
        case WM_SETTEXT:
        case WM_UPDATEUISTATE: {
            if (!paintedButton() && control != Control::Static && !sidebar &&
                !trackbar) {
                break;
            }
            LRESULT result = DefSubclassProc(hWnd, msg, wParam, lParam);
            // A click can destroy the window.
            if (IsWindow(hWnd)) {
                InvalidateRect(hWnd, nullptr, FALSE);
                UpdateWindow(hWnd);
            }
            return result;
        }

        case WM_SETTINGCHANGE:
            if (kind == Kind::TopLevel && lParam &&
                !wcscmp((PCWSTR)lParam, L"ImmersiveColorSet")) {
                UpdatePalette();
                SetAppDarkMode(g_dark);
                ApplyFrameTheme(hWnd);
                EnumChildWindows(hWnd, ThemeChildProc, 0);
                RedrawWindow(hWnd, nullptr, nullptr,
                             RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
            }
            break;

        case WM_NCDESTROY: {
            std::lock_guard<std::mutex> lock(g_mutex);
            auto it = g_windows.find(hWnd);
            if (it != g_windows.end()) {
                if (it->second.newFont) {
                    DeleteObject(it->second.newFont);
                }
                g_windows.erase(it);
            }
            break;
        }
    }

    return DefSubclassProc(hWnd, msg, wParam, lParam);
}

void RefreshFrame(HWND hWnd) {
    SetWindowPos(hWnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                     SWP_FRAMECHANGED);
}

void RemoveBorder(HWND hWnd) {
    LONG style = GetWindowLongW(hWnd, GWL_STYLE);
    LONG exStyle = GetWindowLongW(hWnd, GWL_EXSTYLE);
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        WindowState& state = g_windows[hWnd];
        state.borderRemoved = true;
        state.originalStyle = style;
        state.originalExStyle = exStyle;
    }
    SetWindowLongW(hWnd, GWL_STYLE, style & ~WS_BORDER);
    SetWindowLongW(hWnd, GWL_EXSTYLE,
                   exStyle & ~(WS_EX_CLIENTEDGE | WS_EX_STATICEDGE));
    RefreshFrame(hWnd);
}

bool AttachWindow(HWND hWnd, Kind kind) {
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (!g_windows.emplace(hWnd, WindowState{}).second) {
            return false;
        }
    }
    // Not called under the lock: it sends a message to the window's thread.
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(
            hWnd, SettingsSubclassProc, PackRefData(kind, ControlOf(hWnd)))) {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_windows.erase(hWnd);
        return false;
    }

    WCHAR cls[64] = L"";
    GetClassNameW(hWnd, cls, ARRAYSIZE(cls));
    WCHAR text[64] = L"";
    GetWindowTextW(hWnd, text, ARRAYSIZE(text));
    RECT rc{};
    GetWindowRect(hWnd, &rc);
    Wh_Log(L"class=%s style=%08X id=%d hwnd=%p parent=%p size=%dx%d "
           L"pos=%d,%d text=%s",
           cls, GetWindowLongW(hWnd, GWL_STYLE), GetDlgCtrlID(hWnd), hWnd,
           GetParent(hWnd), (int)(rc.right - rc.left),
           (int)(rc.bottom - rc.top), (int)rc.left, (int)rc.top, text);

    ApplyFont(hWnd);
    ApplyControlTheme(hWnd);
    if (IsSidebar(hWnd)) {
        RemoveBorder(hWnd);
    }
    if (kind == Kind::TopLevel) {
        ApplyFrameTheme(hWnd);
    }
    RedrawWindow(hWnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
    return true;
}

// A settings window is a dialog or form with standard controls, as
// opposed to the dock itself, menus, tooltips and system file dialogs.
bool IsSettingsWindow(HWND hWnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid != GetCurrentProcessId()) {
        return false;
    }
    if (IsDockWindow(hWnd) || HasClass(hWnd, L"#32768") ||
        HasClass(hWnd, TOOLTIPS_CLASSW) ||
        (GetWindowLongW(hWnd, GWL_EXSTYLE) & WS_EX_LAYERED) ||
        FindWindowExW(hWnd, nullptr, L"DUIViewWndClassName", nullptr) ||
        FindWindowExW(hWnd, nullptr, L"SHELLDLL_DefView", nullptr)) {
        return false;
    }
    return HasClass(hWnd, L"#32770") ||
           FindWindowExW(hWnd, nullptr, L"Button", nullptr);
}

BOOL CALLBACK AttachChildProc(HWND child, LPARAM added) {
    if (AttachWindow(child, Kind::Child)) {
        *(bool*)added = true;
    }
    return TRUE;
}

// Returns true if anything new was themed.
bool ThemeTree(HWND root) {
    bool added = AttachWindow(root, Kind::TopLevel);
    EnumChildWindows(root, AttachChildProc, (LPARAM)&added);
    // Redrawing when nothing changed only causes flicker.
    if (added) {
        RedrawWindow(root, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
    }
    return added;
}

void ThemeIfSettings(HWND hWnd) {
    HWND root = GetAncestor(hWnd, GA_ROOT);
    if (root && !IsOnPickerThread(root) && IsWindowVisible(root) &&
        IsSettingsWindow(root)) {
        ThemeTree(root);
    }
}

// Runs on the window's thread before the window appears, so it never shows up
// in the old colors.
LRESULT CALLBACK ShowHookProc(int code, WPARAM wParam, LPARAM lParam) {
    auto msg = (const CWPSTRUCT*)lParam;
    if (code == HC_ACTION && msg->message == WM_SHOWWINDOW && msg->wParam) {
        HWND hWnd = msg->hwnd;
        HWND root = GetAncestor(hWnd, GA_ROOT);
        if (root && !IsOnPickerThread(root) && IsSettingsWindow(root)) {
            ThemeTree(root);
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// Hooks a UI thread, if it doesn't have a hook yet.
void HookThread(DWORD tid) {
    if (!tid || tid == GetCurrentThreadId() || g_hooks.count(tid)) {
        return;
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, ShowHookProc, nullptr, tid);
    if (hook) {
        g_hooks[tid] = hook;
    }
}

void RemoveHooks() {
    for (auto& [tid, hook] : g_hooks) {
        UnhookWindowsHookEx(hook);
    }
    g_hooks.clear();
}

void RemoveTheme() {
    std::map<HWND, WindowState> windows;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        windows = g_windows;
    }
    for (auto& [hWnd, state] : windows) {
        if (!IsWindow(hWnd)) continue;
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd,
                                                         SettingsSubclassProc);
        if (state.borderRemoved) {
            SetWindowLongW(hWnd, GWL_STYLE, state.originalStyle);
            SetWindowLongW(hWnd, GWL_EXSTYLE, state.originalExStyle);
            RefreshFrame(hWnd);
        }
        if (state.originalFont) {
            SendMessageW(hWnd, WM_SETFONT, (WPARAM)state.originalFont, TRUE);
        }
        AllowDark(hWnd, false);
        SetWindowTheme(hWnd, nullptr, nullptr);
        if (!(GetWindowLongW(hWnd, GWL_STYLE) & WS_CHILD)) {
            BOOL dark = FALSE;
            DwmSetWindowAttribute(hWnd, 20, &dark, sizeof(dark));
            COLORREF caption = 0xFFFFFFFF;  // Default
            DwmSetWindowAttribute(hWnd, 35, &caption, sizeof(caption));
        }
        RedrawWindow(hWnd, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
    }
    std::lock_guard<std::mutex> lock(g_mutex);
    for (auto& [hWnd, state] : g_windows) {
        if (state.newFont) DeleteObject(state.newFont);
    }
    g_windows.clear();
}

////////////////////////////////////////////////////////////////////////////////
// Part 3: back up the registry settings to a file

constexpr WCHAR kRegKey[] = L"Software\\RocketDock";

std::wstring g_lastBackup;
std::mutex g_backupMutex;

std::wstring Escape(const std::wstring& in) {
    std::wstring out;
    out.reserve(in.size());
    for (wchar_t c : in) {
        if (c == L'\\') out += L"\\\\";
        else if (c == L'\r') out += L"\\r";
        else if (c == L'\n') out += L"\\n";
        else if (c == L'=') out += L"\\e";
        else if (c == L'\0') out += L"\\0";
        else out += c;
    }
    return out;
}

std::wstring Unescape(const std::wstring& in) {
    std::wstring out;
    out.reserve(in.size());
    for (size_t i = 0; i < in.size(); i++) {
        if (in[i] != L'\\' || i + 1 == in.size()) {
            out += in[i];
            continue;
        }
        wchar_t c = in[++i];
        out += c == L'r'   ? L'\r'
               : c == L'n' ? L'\n'
               : c == L'e' ? L'='
               : c == L'0' ? L'\0'
                           : c;
    }
    return out;
}

// Scratch space for reading registry values.
struct ValueBuffers {
    std::vector<WCHAR> name = std::vector<WCHAR>(16384);
    std::vector<BYTE> data = std::vector<BYTE>(65536);
};

// Appends "[subkey]" sections with "name=type:hex or text" lines.
void ExportKey(const std::wstring& path, std::wstring& out, int depth,
               ValueBuffers& buffers) {
    HKEY key;
    if (depth > 4 || RegOpenKeyExW(HKEY_CURRENT_USER, path.c_str(), 0, KEY_READ,
                                   &key) != ERROR_SUCCESS) {
        return;
    }

    out += L"[" + path + L"]\r\n";

    auto& [name, data] = buffers;
    for (DWORD i = 0;; i++) {
        DWORD nameLen = (DWORD)name.size(), size = (DWORD)data.size(), type = 0;
        LSTATUS status = RegEnumValueW(key, i, name.data(), &nameLen, nullptr,
                                       &type, data.data(), &size);
        if (status == ERROR_MORE_DATA) continue;
        if (status != ERROR_SUCCESS) break;

        out += Escape(std::wstring(name.data(), nameLen)) + L"=" +
               std::to_wstring(type) + L":";
        if (type == REG_SZ || type == REG_EXPAND_SZ) {
            std::wstring text((PCWSTR)data.data(), size / sizeof(WCHAR));
            if (!text.empty() && !text.back()) text.pop_back();
            out += Escape(text);
        } else {
            static const WCHAR hex[] = L"0123456789abcdef";
            for (DWORD b = 0; b < size; b++) {
                out += hex[data[b] >> 4];
                out += hex[data[b] & 15];
            }
        }
        out += L"\r\n";
    }

    for (DWORD i = 0;; i++) {
        WCHAR sub[256];
        DWORD len = ARRAYSIZE(sub);
        if (RegEnumKeyExW(key, i, sub, &len, nullptr, nullptr, nullptr,
                          nullptr) != ERROR_SUCCESS) {
            break;
        }
        ExportKey(path + L"\\" + sub, out, depth + 1, buffers);
    }

    RegCloseKey(key);
}

std::wstring BackupPath() {
    return g_settings.backupFolder + L"\\rocketdock-settings.ini";
}

void BackupSettings() {
    if (!g_settings.backupSettings || g_settings.restoreOnStart) {
        return;
    }
    std::lock_guard<std::mutex> lock(g_backupMutex);

    static ValueBuffers buffers;  // Guarded by g_backupMutex
    std::wstring text;
    text.reserve(g_lastBackup.size());
    ExportKey(kRegKey, text, 0, buffers);
    // Never replace a good backup with an empty one.
    if (text.find(L'=') == std::wstring::npos || text == g_lastBackup) {
        return;
    }

    CreateDirectoryW(g_settings.backupFolder.c_str(), nullptr);
    std::wstring path = BackupPath(), temp = path + L".tmp";
    HANDLE file = CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr,
                              CREATE_ALWAYS, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        Wh_Log(L"Can't write %s, error=%u", temp.c_str(), GetLastError());
        return;
    }
    DWORD written = 0, size = (DWORD)(text.size() * sizeof(WCHAR));
    WORD bom = 0xFEFF;
    bool ok = WriteFile(file, &bom, sizeof(bom), &written, nullptr) &&
              WriteFile(file, text.data(), size, &written, nullptr) &&
              written == size;
    CloseHandle(file);
    if (!ok) {
        return;
    }
    // Keep the previous version too.
    CopyFileW(path.c_str(), (path + L".bak").c_str(), FALSE);
    if (MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING)) {
        g_lastBackup = text;
    }
}

void RestoreSettings() {
    HANDLE file = CreateFileW(BackupPath().c_str(), GENERIC_READ,
                              FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0,
                              nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return;
    }
    DWORD size = GetFileSize(file, nullptr), read = 0;
    if (size < 2 || size > 8 * 1024 * 1024) {
        CloseHandle(file);
        return;
    }
    std::wstring text(size / sizeof(WCHAR), L'\0');
    bool ok = ReadFile(file, text.data(), size / 2 * 2, &read, nullptr);
    CloseHandle(file);
    if (!ok || text[0] != 0xFEFF) {
        return;
    }

    std::wstring root = kRegKey;
    HKEY key = nullptr;
    size_t start = 1;
    while (start < text.size()) {
        size_t end = text.find(L"\r\n", start);
        if (end == std::wstring::npos) end = text.size();
        std::wstring line = text.substr(start, end - start);
        start = end + 2;

        if (line.size() > 2 && line.front() == L'[' && line.back() == L']') {
            if (key) RegCloseKey(key);
            key = nullptr;
            std::wstring path = line.substr(1, line.size() - 2);
            // Only ever write below RocketDock's own key.
            if (path == root || path.rfind(root + L"\\", 0) == 0) {
                RegCreateKeyExW(HKEY_CURRENT_USER, path.c_str(), 0, nullptr, 0,
                                KEY_WRITE, nullptr, &key, nullptr);
            }
            continue;
        }

        size_t eq = line.find(L'=');
        size_t colon = line.find(L':', eq);
        if (!key || eq == std::wstring::npos || colon == std::wstring::npos) {
            continue;
        }
        std::wstring name = Unescape(line.substr(0, eq));
        DWORD type = wcstoul(line.c_str() + eq + 1, nullptr, 10);
        std::wstring value = line.substr(colon + 1);
        if (type == REG_SZ || type == REG_EXPAND_SZ) {
            value = Unescape(value);
            RegSetValueExW(key, name.c_str(), 0, type, (const BYTE*)value.c_str(),
                           (DWORD)((value.size() + 1) * sizeof(WCHAR)));
        } else {
            std::vector<BYTE> bytes;
            for (size_t i = 0; i + 1 < value.size(); i += 2) {
                bytes.push_back(
                    (BYTE)wcstoul(value.substr(i, 2).c_str(), nullptr, 16));
            }
            RegSetValueExW(key, name.c_str(), 0, type, bytes.data(),
                           (DWORD)bytes.size());
        }
    }
    if (key) RegCloseKey(key);
    Wh_Log(L"Settings restored from %s", BackupPath().c_str());
}

// Restores before RocketDock reads its settings.
void RestoreIfNeeded() {
    if (!g_settings.backupSettings) {
        return;
    }
    HKEY key;
    bool exists = RegOpenKeyExW(HKEY_CURRENT_USER, kRegKey, 0, KEY_READ, &key) ==
                  ERROR_SUCCESS;
    if (exists) RegCloseKey(key);
    if (!exists || g_settings.restoreOnStart) {
        RestoreSettings();
    }
}

// Signals an event when RocketDock's registry settings change. Until its key
// exists, watches for it to be created instead. Only used by the worker thread.
struct SettingsWatch {
    HANDLE event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    HKEY key = nullptr;
    bool onParent = false;

    // To be called at the start, and again after each signal.
    void Arm() {
        constexpr DWORD kFilter =
            REG_NOTIFY_CHANGE_NAME | REG_NOTIFY_CHANGE_LAST_SET;
        if (key && !onParent &&
            RegNotifyChangeKeyValue(key, TRUE, kFilter, event, TRUE) ==
                ERROR_SUCCESS) {
            return;
        }
        Close();
        ResetEvent(event);  // Closing a watched key signals it
        onParent = RegOpenKeyExW(HKEY_CURRENT_USER, kRegKey, 0, KEY_NOTIFY,
                                 &key) != ERROR_SUCCESS;
        if (onParent && RegOpenKeyExW(HKEY_CURRENT_USER, L"Software", 0,
                                      KEY_NOTIFY, &key) != ERROR_SUCCESS) {
            key = nullptr;
            return;
        }
        RegNotifyChangeKeyValue(key, !onParent, kFilter, event, TRUE);
    }

    void Close() {
        if (key) {
            RegCloseKey(key);
            key = nullptr;
        }
    }

    ~SettingsWatch() {
        Close();
        CloseHandle(event);
    }
};

// RocketDock may save while quitting.
using ExitProcess_t = decltype(&ExitProcess);
ExitProcess_t ExitProcess_Original;
void WINAPI ExitProcess_Hook(UINT code) {
    BackupSettings();
    ExitProcess_Original(code);
}

////////////////////////////////////////////////////////////////////////////////
// Worker thread and mod callbacks

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hWnd, LONG idObject,
                           LONG idChild, DWORD eventThread, DWORD) {
    if (!hWnd) return;
    bool stay = g_settings.stayOnShowDesktop;
    if (event == EVENT_SYSTEM_FOREGROUND) {
        if (stay) {
            ScheduleDockCheck();
        }
    } else if (event == EVENT_OBJECT_REORDER) {
        // The order of the top-level windows changed.
        if (stay && hWnd == GetDesktopWindow() && IsDockCovered()) {
            UpdateDock();
        }
    } else if (event == EVENT_SYSTEM_MINIMIZESTART) {
        if (stay && IsDockWindow(hWnd)) {
            ShowWindowAsync(hWnd, SW_SHOWNOACTIVATE);
        }
    } else if (idObject == OBJID_WINDOW && idChild == CHILDID_SELF) {
        if (event == EVENT_OBJECT_CREATE) {
            HookThread(eventThread);
        } else if (event == EVENT_OBJECT_SHOW) {
            if (!IsDockWindow(hWnd)) {
                ThemeIfSettings(hWnd);
            } else if (stay) {
                UpdateDock();
            }
        }
    }
}

BOOL CALLBACK ThemeExistingProc(HWND hWnd, LPARAM) {
    ThemeIfSettings(hWnd);
    return TRUE;
}

DWORD WINAPI WorkerThread(LPVOID readyEvent) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent((HANDLE)readyEvent);

    DWORD pid = GetCurrentProcessId();
    HWINEVENTHOOK eventHooks[] = {
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                        nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT),
        SetWinEventHook(EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZESTART,
                        nullptr, WinEventProc, pid, 0, WINEVENT_OUTOFCONTEXT),
        // Create and show.
        SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW, nullptr,
                        WinEventProc, pid, 0, WINEVENT_OUTOFCONTEXT),
        SetWinEventHook(EVENT_OBJECT_REORDER, EVENT_OBJECT_REORDER, nullptr,
                        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT),
    };

    // Threads and windows that were already there when the mod loaded.
    for (HWND hWnd : GetOwnWindows()) {
        HookThread(GetWindowThreadProcessId(hWnd, nullptr));
        if (g_settings.stayOnShowDesktop && IsDockWindow(hWnd)) {
            RestoreIfMinimized(hWnd);
        }
    }
    if (g_settings.stayOnShowDesktop) {
        ScheduleDockCheck();
    }
    EnumWindows(ThemeExistingProc, 0);

    SettingsWatch watch;
    DWORD watchCount = 0;
    if (g_settings.backupSettings && !g_settings.restoreOnStart &&
        watch.event) {
        watch.Arm();
        watchCount = 1;
        BackupSettings();
    }

    // RocketDock writes its settings in bursts, so the backup waits for a
    // quiet moment.
    UINT_PTR backupTimer = 0;
    for (bool quit = false; !quit;) {
        DWORD wait = MsgWaitForMultipleObjects(watchCount, &watch.event, FALSE,
                                               INFINITE, QS_ALLINPUT);
        if (watchCount && wait == WAIT_OBJECT_0) {
            watch.Arm();
            backupTimer = SetTimer(nullptr, backupTimer, 1000, nullptr);
            continue;
        }
        if (wait != WAIT_OBJECT_0 + watchCount) {
            break;
        }
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
                break;
            }
            if (msg.message == WM_TIMER && !msg.hwnd &&
                msg.wParam == backupTimer) {
                KillTimer(nullptr, backupTimer);
                backupTimer = 0;
                BackupSettings();
            } else if (msg.message == WM_TIMER && !msg.hwnd &&
                       msg.wParam == g_dockTimer) {
                OnDockTimer();
            }
            DispatchMessageW(&msg);
        }
    }

    if (backupTimer) KillTimer(nullptr, backupTimer);
    for (HWINEVENTHOOK hook : eventHooks) {
        if (hook) UnhookWinEvent(hook);
    }
    BackupSettings();
    StopDockChecks();
    LowerDock(nullptr);
    for (HWND hWnd : GetOwnWindows()) {
        if (IsDockWindow(hWnd)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd,
                                                             DockSubclassProc);
        }
    }
    RemoveHooks();
    RemoveTheme();
    return 0;
}

void LoadSettings() {
    PCWSTR theme = Wh_GetStringSetting(L"style.theme");
    g_settings.theme = !wcscmp(theme, L"light")  ? 1
                       : !wcscmp(theme, L"dark") ? 2
                                                 : 0;
    Wh_FreeStringSetting(theme);

    g_settings.stayOnShowDesktop =
        Wh_GetIntSetting(L"dock.stayOnShowDesktop");
    g_settings.backupSettings = Wh_GetIntSetting(L"backup.enabled");
    g_settings.restoreOnStart = Wh_GetIntSetting(L"backup.restoreOnStart");
    PCWSTR folder = Wh_GetStringSetting(L"backup.folder");
    WCHAR expanded[MAX_PATH];
    DWORD len = ExpandEnvironmentStringsW(folder, expanded, ARRAYSIZE(expanded));
    g_settings.backupFolder = len > 1 && len <= ARRAYSIZE(expanded) ? expanded : L"";
    // "Documents\..." means the real Documents folder, which may have been
    // moved, to OneDrive for example.
    PCWSTR path = g_settings.backupFolder.c_str();
    if (!_wcsnicmp(path, L"Documents", 9) && (!path[9] || path[9] == L'\\')) {
        WCHAR documents[MAX_PATH];
        if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_PERSONAL, nullptr,
                                       SHGFP_TYPE_CURRENT, documents))) {
            g_settings.backupFolder.replace(0, 9, documents);
        } else {
            g_settings.backupFolder.clear();
        }
    }
    Wh_FreeStringSetting(folder);
    if (g_settings.backupFolder.empty()) {
        g_settings.backupSettings = false;
    }
    g_lastBackup.clear();
}

bool StartWorker() {
    UpdatePalette();
    SetAppDarkMode(g_dark);
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, WorkerThread, ready, 0, &g_threadId);
    if (g_thread) {
        WaitForSingleObject(ready, INFINITE);
    }
    CloseHandle(ready);
    return g_thread != nullptr;
}

void StopWorker() {
    if (!g_thread) return;
    PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    g_thread = nullptr;
}

BOOL Wh_ModInit() {
    Gdiplus::GdiplusStartupInput input;
    if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &input, nullptr) !=
        Gdiplus::Ok) {
        return FALSE;
    }
    LoadSettings();
    RestoreIfNeeded();
    Wh_SetFunctionHook((void*)SetWindowTheme, (void*)SetWindowTheme_Hook,
                       (void**)&SetWindowTheme_Original);
    HookFilePickers();
    Wh_SetFunctionHook((void*)ExitProcess, (void*)ExitProcess_Hook,
                       (void**)&ExitProcess_Original);
    return TRUE;
}

// The worker starts here so that it isn't running if initialization fails.
void Wh_ModAfterInit() {
    StartWorker();
}

void Wh_ModBeforeUninit() {
    StopWorker();
    SetAppDarkMode(false);
}

void Wh_ModUninit() {
    for (auto& [color, brush] : g_brushes) {
        DeleteObject(brush);
    }
    g_brushes.clear();
    Gdiplus::GdiplusShutdown(g_gdiplusToken);
}

void Wh_ModSettingsChanged() {
    StopWorker();
    LoadSettings();
    StartWorker();
}