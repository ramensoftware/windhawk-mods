// ==WindhawkMod==
// @id              cursor-click-swap
// @name            Cursor Click Swap
// @description     Swaps the cursors (inverted colors, or the other scheme of a pair) while a mouse button (left, right or middle) is held down
// @version         0.5.3
// @author          Anqarium
// @github          https://github.com/Anqarium
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -lgdi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Cursor Click Swap

While you hold the left, the right or the middle mouse button (wheel click) (each can be turned off in the settings),
the system cursors change, and when you release the button, the cursors you had return.
There are two modes:

- **Invert** (`Invert cursor colors` on, the default): the cursors show their colors
  inverted. A light cursor turns dark and a dark cursor turns light. `Scheme A` and
  `Scheme B` are ignored.
- **Scheme pair** (`Invert cursor colors` off): you name two installed cursor schemes
  (for example a light and a dark one). While the button is held, the one of the two that
  is *not* the active scheme is shown. If the active scheme is neither of them (or one
  name is wrong), nothing changes and the log says why.

## How the invert mode works

The mod makes an inverted copy of each system cursor that is on screen and puts it on the
system cursor (`SetSystemCursor`). On release it reloads the cursors from the registry
scheme (`SPI_SETCURSORS`). Only pixels that are close to gray are inverted, so colored
parts (for example the red of the "not allowed" cursor) keep their color. The cursor
keeps its shape, size and hotspot. The text and crosshair cursors are not changed, and
neither are the busy cursors, because they already invert themselves or are animated.

## How the scheme pair mode works

The active scheme is the name in `HKCU\Control Panel\Cursors` (the default value; Cursor
Theme Sync 0.6.0 and Mouse settings write it). If that name is neither A nor B (Windows
keeps `Windows Default` for the scheme the list calls `Windows Aero`, and a mod that does not
write the name leaves it as it was), the arrow cursor file in use is compared with the arrow
file of A and of B. So the mod also works when no mod writes the scheme name. The other scheme is read
from `Control Panel\Cursors\Schemes` (user schemes first, then the built-in ones; a
trailing ` (system scheme)` is ignored, names are not case sensitive) and its cursor files
are put on the system cursors in memory only. Nothing is written to the registry.
Animated (`.ani`) cursors work too. A role whose file is empty or cannot be loaded keeps
the cursor it has.

## Both modes

The mouse buttons are read with a low-level mouse hook that runs on a thread of its own and
does nothing but pass the event on to a second thread, which does the cursor work, so the
hook is always answered in time. While a button is held, the mod also checks the button
state every 50 ms, so the cursors do not stay swapped if a release is missed (for example
over a window that runs as administrator).

## Notes

- The cursors come back from the registry scheme. A mod that only puts cursors on the
  system in memory (and does not write the scheme) is overridden after every release.
  Cursor Theme Sync 0.6.0 writes the scheme and works together with this mod.
- Known limitation: the mod does not see mouse clicks over windows of programs that run as
  administrator (Windows UI Privilege Isolation, UIPI). A low-level mouse hook of a normal
  process never receives input aimed at a higher-integrity window. Windhawk 1.7.x runs tool
  mods at normal privilege, so nothing can be done from inside the mod. Windhawk 2.0 can
  start a tool mod elevated or with UIAccess (`windhawk-mod-elevated.exe` /
  `windhawk-mod-uiaccess.exe` include patterns), which would lift the limit; this mod has
  not been tried that way yet.
- Programs that draw their own cursor (many games) are not affected. Swapping the cursors
  still costs time (the release reloads every cursor and tells all windows about it), which
  can show as a small frame drop in a game. So by default the mod does nothing while the
  cursor is hidden, as it is during play in most games (`Skip when cursor is hidden`). It
  can also skip while the foreground window is fullscreen (`Skip in fullscreen`, off by
  default) or one of the `Excluded programs` (empty by default) is in front.
- Windows does not redraw the cursor under a motionless pointer in every program. If the
  cursor changes only after you move the mouse, that is why.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- invert: true
  $name: Invert cursor colors
  $description: >-
    While a selected mouse button is held, show the cursors with light and dark colors
    swapped. While this is on, Scheme A and Scheme B are ignored. Turn it off to use the
    scheme pair instead.
- schemeA: ""
  $name: Scheme A
  $description: >-
    One scheme of the pair (used when Invert is off). Name of an installed cursor scheme,
    as in Mouse settings (built-in ones without "(system scheme)"). While the active
    scheme is B, holding the button shows A. Empty by default: enter both names to use
    the scheme pair.
- schemeB: ""
  $name: Scheme B
  $description: >-
    The other scheme of the pair (used when Invert is off). While the active scheme is A,
    holding the button shows B.
- leftButton: true
  $name: Left button triggers
  $description: Hold the left mouse button to swap the cursors.
- rightButton: true
  $name: Right button triggers
  $description: Hold the right mouse button to swap the cursors.
- middleButton: true
  $name: Middle button triggers
  $description: Hold the middle mouse button (wheel click) to swap the cursors.
- skipHiddenCursor: true
  $name: Skip when cursor is hidden
  $description: >-
    Do not swap the cursors while the cursor is hidden (most games hide it during play).
    Avoids frame drops in games and keeps the mod working in menus where the cursor shows.
- skipFullscreen: false
  $name: Skip in fullscreen
  $description: >-
    Do not swap the cursors while the foreground window is fullscreen (no title bar,
    covers the whole monitor). This also covers fullscreen video and F11 browser mode.
- excludedProcesses: [""]
  $name: Excluded programs
  $description: >-
    Executable names (for example game.exe, not case sensitive). While one of these
    programs is the foreground window, the cursors are never swapped. Store apps run in
    ApplicationFrameHost.exe, so their own exe names do not match; that name excludes
    all of them.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <cstring>
#include <cwchar>
#include <mutex>
#include <string>
#include <vector>

namespace {

// System cursor ids (OCR_* values, as numbers because windows.h is included before this
// file and OEMRESOURCE cannot be defined). Wait and AppStarting are animated and left out;
// IBeam and Crosshair are monochrome and invert themselves.
constexpr DWORD kRoleIds[] = {
    32512,  // OCR_NORMAL
    32651,  // IDC_HELP
    32648,  // OCR_NO
    32645,  // OCR_SIZENS
    32644,  // OCR_SIZEWE
    32642,  // OCR_SIZENWSE
    32643,  // OCR_SIZENESW
    32646,  // OCR_SIZEALL
    32516,  // OCR_UP
    32649,  // OCR_HAND
    32631,  // NWPen
    32671,  // IDC_PIN
    32672,  // IDC_PERSON
};

// The 17 roles of a cursor scheme value (the order of the comma separated paths) with the
// system cursor each one replaces (OCR_* values).
constexpr DWORD kSchemeRoleIds[] = {
    32512,  // Arrow
    32651,  // Help
    32650,  // AppStarting
    32514,  // Wait
    32515,  // Crosshair
    32513,  // IBeam
    32631,  // NWPen
    32648,  // No
    32645,  // SizeNS
    32644,  // SizeWE
    32642,  // SizeNWSE
    32643,  // SizeNESW
    32646,  // SizeAll
    32516,  // UpArrow
    32649,  // Hand
    32671,  // Pin
    32672,  // Person
};

constexpr wchar_t kCursorsKey[] = L"Control Panel\\Cursors";
constexpr wchar_t kUserSchemesKey[] = L"Control Panel\\Cursors\\Schemes";
constexpr wchar_t kMachineSchemesKey[] =
    L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Control Panel\\Cursors\\Schemes";

constexpr UINT kMsgButton = WM_APP + 1;  // wParam: the mouse message of the event.
constexpr UINT kMsgRefresh = WM_APP + 2;  // Settings changed: evaluate again.
constexpr UINT kFailsafeMs = 50;
constexpr int kGrayTolerance = 48;  // Pixels with a larger spread of R, G, B keep their color.

// Two threads: the hook thread only installs the low-level hook and pumps messages, so it
// can always answer the hook in time. The worker thread does the cursor work.
HANDLE g_workerThread = nullptr;
DWORD g_workerThreadId = 0;
HANDLE g_workerReady = nullptr;
HANDLE g_hookThread = nullptr;
HANDLE g_hookReady = nullptr;
HHOOK g_hook = nullptr;

// Settings, written by the settings thread and read by the worker thread.
std::atomic<bool> g_invert{true};
std::atomic<bool> g_leftEnabled{true};
std::atomic<bool> g_rightEnabled{true};
std::atomic<bool> g_middleEnabled{true};
std::mutex g_schemeMutex;  // Guards the two scheme names.
std::wstring g_schemeA;
std::wstring g_schemeB;
std::atomic<bool> g_skipHiddenCursor{true};
std::atomic<bool> g_skipFullscreen{false};
std::mutex g_excludedMutex;  // Guards the excluded program names.
std::vector<std::wstring> g_excluded;

void LoadSettings() {
    g_invert = Wh_GetIntSetting(L"invert") != 0;
    {
        std::wstring a = WindhawkUtils::StringSetting::make(L"schemeA").get();
        std::wstring b = WindhawkUtils::StringSetting::make(L"schemeB").get();
        std::lock_guard<std::mutex> lock(g_schemeMutex);
        g_schemeA = std::move(a);
        g_schemeB = std::move(b);
    }
    g_leftEnabled = Wh_GetIntSetting(L"leftButton") != 0;
    g_rightEnabled = Wh_GetIntSetting(L"rightButton") != 0;
    g_middleEnabled = Wh_GetIntSetting(L"middleButton") != 0;
    g_skipHiddenCursor = Wh_GetIntSetting(L"skipHiddenCursor") != 0;
    g_skipFullscreen = Wh_GetIntSetting(L"skipFullscreen") != 0;

    std::vector<std::wstring> excluded;
    for (int i = 0; i < 64; i++) {
        std::wstring name = WindhawkUtils::StringSetting::make(L"excludedProcesses[%d]", i).get();
        if (name.empty()) {
            break;
        }
        excluded.push_back(std::move(name));
    }
    std::lock_guard<std::mutex> lock(g_excludedMutex);
    g_excluded = std::move(excluded);
}

// The buttons that count right now: bit 0 left, bit 1 right, bit 2 middle.
unsigned EnabledMask() {
    return (g_leftEnabled ? 1u : 0u) | (g_rightEnabled ? 2u : 0u) | (g_middleEnabled ? 4u : 0u);
}

// Only used on the worker thread.
UINT_PTR g_failsafeTimer = 0;  // 0 when no timer runs; else the id SetTimer returned.
unsigned g_down = 0;  // Bit 0: left button, bit 1: right button, bit 2: middle button.
bool g_swapped = false;

// Makes an inverted copy of a system cursor. Returns nullptr if the cursor has no alpha
// channel (monochrome cursor) or cannot be read.
HCURSOR MakeInvertedCursor(DWORD systemId) {
    HCURSOR source = LoadCursorW(nullptr, MAKEINTRESOURCEW(systemId));
    if (!source) {
        return nullptr;
    }

    ICONINFO info{};
    if (!GetIconInfo(source, &info)) {
        return nullptr;
    }

    HCURSOR result = nullptr;
    if (info.hbmColor) {
        BITMAP header{};
        GetObjectW(info.hbmColor, sizeof(header), &header);

        BITMAPINFO bitmapInfo{};
        bitmapInfo.bmiHeader.biSize = sizeof(bitmapInfo.bmiHeader);
        bitmapInfo.bmiHeader.biWidth = header.bmWidth;
        bitmapInfo.bmiHeader.biHeight = -header.bmHeight;  // Top-down rows.
        bitmapInfo.bmiHeader.biPlanes = 1;
        bitmapInfo.bmiHeader.biBitCount = 32;
        bitmapInfo.bmiHeader.biCompression = BI_RGB;

        std::vector<DWORD> pixels(static_cast<size_t>(header.bmWidth) * header.bmHeight);
        HDC dc = GetDC(nullptr);
        const int rows = GetDIBits(dc, info.hbmColor, 0, header.bmHeight, pixels.data(),
                                   &bitmapInfo, DIB_RGB_COLORS);

        bool hasAlpha = false;
        if (rows) {
            for (DWORD& pixel : pixels) {
                const DWORD alpha = pixel >> 24;
                if (!alpha) {
                    continue;
                }
                hasAlpha = true;
                const int r = (pixel >> 16) & 0xFF;
                const int g = (pixel >> 8) & 0xFF;
                const int b = pixel & 0xFF;
                const int spread = std::max({r, g, b}) - std::min({r, g, b});
                if (spread <= kGrayTolerance) {
                    pixel = (alpha << 24) | (~pixel & 0x00FFFFFF);
                }
            }
        }

        void* bits = nullptr;
        HBITMAP color = hasAlpha ? CreateDIBSection(dc, &bitmapInfo, DIB_RGB_COLORS, &bits, nullptr, 0)
                                 : nullptr;
        ReleaseDC(nullptr, dc);

        if (color) {
            memcpy(bits, pixels.data(), pixels.size() * sizeof(DWORD));
            ICONINFO inverted{};
            inverted.fIcon = FALSE;
            inverted.xHotspot = info.xHotspot;
            inverted.yHotspot = info.yHotspot;
            inverted.hbmMask = info.hbmMask;
            inverted.hbmColor = color;
            result = CreateIconIndirect(&inverted);  // Copies the bitmaps.
            DeleteObject(color);
        }
    }

    if (info.hbmColor) {
        DeleteObject(info.hbmColor);
    }
    if (info.hbmMask) {
        DeleteObject(info.hbmMask);
    }
    return result;
}

// Removes a trailing " (system scheme)", which Mouse settings adds to built-in schemes.
std::wstring StripSystemSuffix(std::wstring name) {
    constexpr wchar_t kSuffix[] = L" (system scheme)";
    const size_t length = ARRAYSIZE(kSuffix) - 1;
    if (name.size() >= length &&
        _wcsicmp(name.c_str() + name.size() - length, kSuffix) == 0) {
        name.resize(name.size() - length);
    }
    return name;
}

// The name of the scheme that is active now: the default value of HKCU\Control Panel\Cursors.
bool ReadActiveSchemeName(std::wstring& name) {
    wchar_t buffer[256];
    DWORD bytes = sizeof(buffer);
    if (RegGetValueW(HKEY_CURRENT_USER, kCursorsKey, nullptr, RRF_RT_REG_SZ, nullptr, buffer,
                     &bytes) != ERROR_SUCCESS) {
        return false;
    }
    name = StripSystemSuffix(buffer);
    return true;
}

// Reads the paths of a scheme (user schemes first, then built-in ones). Returns false if
// the scheme is not found. A scheme with fewer than 17 paths leaves the last roles alone.
bool ReadSchemePaths(const std::wstring& rawName, std::vector<std::wstring>& paths) {
    const std::wstring name = StripSystemSuffix(rawName);
    const struct {
        HKEY root;
        PCWSTR subKey;
    } sources[] = {{HKEY_CURRENT_USER, kUserSchemesKey}, {HKEY_LOCAL_MACHINE, kMachineSchemesKey}};

    constexpr DWORD kFlags = RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND;
    for (const auto& source : sources) {
        DWORD bytes = 0;
        if (RegGetValueW(source.root, source.subKey, name.c_str(), kFlags, nullptr, nullptr,
                         &bytes) != ERROR_SUCCESS) {
            continue;
        }
        std::wstring data(bytes / sizeof(wchar_t) + 1, L'\0');
        if (RegGetValueW(source.root, source.subKey, name.c_str(), kFlags, nullptr, data.data(),
                         &bytes) != ERROR_SUCCESS) {
            continue;
        }
        data.resize(wcslen(data.c_str()));

        paths.clear();
        size_t start = 0;
        while (start <= data.size()) {
            size_t comma = data.find(L',', start);
            if (comma == std::wstring::npos) {
                comma = data.size();
            }
            paths.push_back(data.substr(start, comma - start));
            start = comma + 1;
        }
        return true;
    }
    return false;
}

// The edge length of the cursors in use now (it follows the cursor size setting), taken
// from the current arrow cursor.
int CurrentCursorSize() {
    int size = GetSystemMetrics(SM_CXCURSOR);
    ICONINFO info{};
    if (GetIconInfo(LoadCursorW(nullptr, MAKEINTRESOURCEW(32512)), &info)) {
        BITMAP header{};
        if (info.hbmColor && GetObjectW(info.hbmColor, sizeof(header), &header) && header.bmWidth > 0) {
            size = header.bmWidth;
        }
        if (info.hbmColor) {
            DeleteObject(info.hbmColor);
        }
        if (info.hbmMask) {
            DeleteObject(info.hbmMask);
        }
    }
    return size;
}

// Puts the cursors of a scheme on the system cursors, in memory only. Returns how many
// roles were replaced.
int ApplyScheme(const std::wstring& schemeName) {
    std::vector<std::wstring> paths;
    if (!ReadSchemePaths(schemeName, paths)) {
        Wh_Log(L"Scheme \"%s\" not found", schemeName.c_str());
        return 0;
    }

    const int size = CurrentCursorSize();
    int applied = 0;
    for (size_t i = 0; i < ARRAYSIZE(kSchemeRoleIds) && i < paths.size(); i++) {
        if (paths[i].empty()) {
            continue;
        }
        wchar_t expanded[MAX_PATH];
        const DWORD length = ExpandEnvironmentStringsW(paths[i].c_str(), expanded, ARRAYSIZE(expanded));
        if (!length || length > ARRAYSIZE(expanded)) {
            continue;
        }
        HCURSOR cursor = static_cast<HCURSOR>(
            LoadImageW(nullptr, expanded, IMAGE_CURSOR, size, size, LR_LOADFROMFILE));
        if (!cursor) {
            Wh_Log(L"Cannot load \"%s\" (error %lu)", expanded, GetLastError());
            continue;
        }
        // On success SetSystemCursor owns the handle; on failure we must destroy it.
        if (SetSystemCursor(cursor, kSchemeRoleIds[i])) {
            applied++;
        } else {
            DestroyCursor(cursor);
        }
    }
    return applied;
}

// True if the arrow cursor file in HKCU\Control Panel\Cursors is the one the scheme names.
bool ActiveCursorsMatchScheme(const std::wstring& schemeName) {
    std::vector<std::wstring> paths;
    if (!ReadSchemePaths(schemeName, paths) || paths.empty() || paths[0].empty()) {
        return false;
    }
    wchar_t schemeArrow[MAX_PATH];
    const DWORD length = ExpandEnvironmentStringsW(paths[0].c_str(), schemeArrow, ARRAYSIZE(schemeArrow));
    if (!length || length > ARRAYSIZE(schemeArrow)) {
        return false;
    }
    wchar_t activeArrow[MAX_PATH];  // RegGetValueW expands REG_EXPAND_SZ here.
    DWORD bytes = sizeof(activeArrow);
    if (RegGetValueW(HKEY_CURRENT_USER, kCursorsKey, L"Arrow", RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ,
                     nullptr, activeArrow, &bytes) != ERROR_SUCCESS) {
        return false;
    }
    return _wcsicmp(activeArrow, schemeArrow) == 0;
}

// The scheme to show while a button is held: the one of the pair that is not active.
// Returns false (and logs why) if there is none.
bool PickCounterpartScheme(std::wstring& target) {
    std::wstring a, b;
    {
        std::lock_guard<std::mutex> lock(g_schemeMutex);
        a = StripSystemSuffix(g_schemeA);
        b = StripSystemSuffix(g_schemeB);
    }
    std::wstring active;
    if (a.empty() || b.empty() || _wcsicmp(a.c_str(), b.c_str()) == 0) {
        Wh_Log(L"Scheme pair mode needs two different scheme names (A and B)");
        return false;
    }
    if (!ReadActiveSchemeName(active)) {
        Wh_Log(L"Cannot read the active scheme");
        return false;
    }
    bool isA = _wcsicmp(active.c_str(), a.c_str()) == 0;
    bool isB = !isA && _wcsicmp(active.c_str(), b.c_str()) == 0;
    if (!isA && !isB) {
        // The name does not say: Windows keeps "Windows Default" for the built-in scheme
        // that the Schemes key calls "Windows Aero", and nothing updates the name when the
        // cursors are changed in another way. The cursor files in use tell which one it is.
        isA = ActiveCursorsMatchScheme(a);
        isB = !isA && ActiveCursorsMatchScheme(b);
    }
    if (isA) {
        target = b;
    } else if (isB) {
        target = a;
    } else {
        Wh_Log(L"Active scheme \"%s\" is neither A nor B, nothing changes", active.c_str());
        return false;
    }
    return true;
}

// Returns how many cursors were changed.
int SwapCursors() {
    LARGE_INTEGER start, end, frequency;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);

    int swapped = 0;
    if (!g_invert) {
        std::wstring target;
        if (PickCounterpartScheme(target)) {
            swapped = ApplyScheme(target);
        }
        QueryPerformanceCounter(&end);
        Wh_Log(L"Scheme swap: %d cursors in %lld us", swapped,
               (end.QuadPart - start.QuadPart) * 1000000 / frequency.QuadPart);
        return swapped;
    }

    for (DWORD id : kRoleIds) {
        HCURSOR inverted = MakeInvertedCursor(id);
        if (!inverted) {
            continue;
        }
        // On success SetSystemCursor owns the handle; on failure we must destroy it.
        if (SetSystemCursor(inverted, id)) {
            swapped++;
        } else {
            DestroyCursor(inverted);
        }
    }

    QueryPerformanceCounter(&end);
    Wh_Log(L"Swapped %d cursors in %lld us", swapped,
           (end.QuadPart - start.QuadPart) * 1000000 / frequency.QuadPart);
    return swapped;
}

void RestoreCursors() {
    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
}

bool AnyButtonDown() {
    const unsigned mask = EnabledMask();
    // GetAsyncKeyState reports the physical buttons, the hook the logical ones (after the
    // "primary button" swap), so the left and right buttons are mapped.
    const bool swapped = GetSystemMetrics(SM_SWAPBUTTON) != 0;
    return ((mask & 1) && (GetAsyncKeyState(swapped ? VK_RBUTTON : VK_LBUTTON) & 0x8000)) ||
           ((mask & 2) && (GetAsyncKeyState(swapped ? VK_LBUTTON : VK_RBUTTON) & 0x8000)) ||
           ((mask & 4) && (GetAsyncKeyState(VK_MBUTTON) & 0x8000));
}

void KillFailsafeTimer() {
    if (g_failsafeTimer) {
        KillTimer(nullptr, g_failsafeTimer);
        g_failsafeTimer = 0;
    }
}

// The file name of the program that owns a window, or empty if it cannot be read.
std::wstring ProcessNameOfWindow(HWND window) {
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    if (!processId) {
        return L"";
    }
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return L"";
    }
    wchar_t path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    std::wstring name;
    if (QueryFullProcessImageNameW(process, 0, path, &size)) {
        const wchar_t* slash = wcsrchr(path, L'\\');
        name = slash ? slash + 1 : path;
    }
    CloseHandle(process);
    return name;
}

// A window without a title bar that covers its whole monitor (a game, fullscreen video).
bool IsFullscreenWindow(HWND window) {
    wchar_t className[64] = L"";
    GetClassNameW(window, className, ARRAYSIZE(className));
    if (!wcscmp(className, L"Progman") || !wcscmp(className, L"WorkerW") ||
        !wcscmp(className, L"Shell_TrayWnd")) {
        return false;  // The desktop and the taskbar are not fullscreen programs.
    }
    if ((GetWindowLongW(window, GWL_STYLE) & WS_CAPTION) == WS_CAPTION) {
        return false;  // A maximized normal window keeps its title bar.
    }
    RECT rect;
    MONITORINFO monitor{sizeof(monitor)};
    HMONITOR handle = MonitorFromWindow(window, MONITOR_DEFAULTTONULL);
    if (!handle || !GetWindowRect(window, &rect) || !GetMonitorInfoW(handle, &monitor)) {
        return false;
    }
    return rect.left <= monitor.rcMonitor.left && rect.top <= monitor.rcMonitor.top &&
           rect.right >= monitor.rcMonitor.right && rect.bottom >= monitor.rcMonitor.bottom;
}

// True if swapping now would cost frame time for nothing: an excluded program is in front,
// or (each with its own setting) the cursor is hidden or the foreground window is fullscreen.
bool IsExcludedProcess(HWND window) {
    std::vector<std::wstring> excluded;
    {
        std::lock_guard<std::mutex> lock(g_excludedMutex);
        excluded = g_excluded;
    }
    if (excluded.empty()) {
        return false;  // Nothing to compare: skip the process query.
    }
    const std::wstring name = ProcessNameOfWindow(window);
    for (const std::wstring& entry : excluded) {
        if (!name.empty() && _wcsicmp(name.c_str(), entry.c_str()) == 0) {
            return true;
        }
    }
    return false;
}

bool ShouldSkipSwap() {
    HWND foreground = GetForegroundWindow();
    if (foreground && IsExcludedProcess(foreground)) {
        return true;
    }
    if (g_skipHiddenCursor) {
        CURSORINFO cursor{sizeof(cursor)};
        // Hidden by ShowCursor (not showing) or by SetCursor(nullptr) (no cursor).
        if (GetCursorInfo(&cursor) && (!(cursor.flags & CURSOR_SHOWING) || !cursor.hCursor)) {
            return true;
        }
    }
    return g_skipFullscreen && foreground && IsFullscreenWindow(foreground);
}

void UpdateSwap() {
    const unsigned active = g_down & EnabledMask();
    if (active && !g_swapped) {
        if (ShouldSkipSwap()) {
            return;
        }
        // Nothing to restore (and no timer needed) if no cursor was changed.
        if (SwapCursors() > 0) {
            g_swapped = true;
            g_failsafeTimer = SetTimer(nullptr, 0, kFailsafeMs, nullptr);
        }
    } else if (!active && g_swapped) {
        g_swapped = false;
        KillFailsafeTimer();
        RestoreCursors();
    }
}

// Runs in the hook thread inside the input path, so it only passes the event on to the
// worker thread, which is a different thread.
LRESULT CALLBACK MouseProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        switch (wParam) {
            case WM_LBUTTONDOWN:
            case WM_LBUTTONUP:
            case WM_RBUTTONDOWN:
            case WM_RBUTTONUP:
            case WM_MBUTTONDOWN:
            case WM_MBUTTONUP:
                PostThreadMessageW(g_workerThreadId, kMsgButton, wParam, 0);
                break;
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// Owns only the hook, so that it can always answer it in time.
DWORD WINAPI HookThreadProc(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // Creates the message queue.

    g_hook = SetWindowsHookExW(WH_MOUSE_LL, MouseProc, GetModuleHandleW(nullptr), 0);
    if (!g_hook) {
        Wh_Log(L"SetWindowsHookExW failed (error %lu)", GetLastError());
    }
    SetEvent(g_hookReady);
    if (!g_hook) {
        return 1;
    }

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
    }

    UnhookWindowsHookEx(g_hook);
    g_hook = nullptr;
    return 0;
}

// Does the cursor work: button state, swap, restore and the failsafe timer.
DWORD WINAPI WorkerThreadProc(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // Creates the message queue.
    SetEvent(g_workerReady);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == kMsgButton) {
            switch (msg.wParam) {
                case WM_LBUTTONDOWN: g_down |= 1; break;
                case WM_LBUTTONUP:   g_down &= ~1u; break;
                case WM_RBUTTONDOWN: g_down |= 2; break;
                case WM_RBUTTONUP:   g_down &= ~2u; break;
                case WM_MBUTTONDOWN: g_down |= 4; break;
                case WM_MBUTTONUP:   g_down &= ~4u; break;
            }
            UpdateSwap();
        } else if (msg.message == kMsgRefresh) {
            UpdateSwap();
        } else if (msg.message == WM_TIMER && g_failsafeTimer && msg.wParam == g_failsafeTimer) {
            // A release the hook did not see: the button is not down any more.
            if (g_swapped && !AnyButtonDown()) {
                g_down = 0;
                UpdateSwap();
            }
        }
    }

    KillFailsafeTimer();
    if (g_swapped) {
        g_swapped = false;
        RestoreCursors();
    }
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    LoadSettings();
    g_workerReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_hookReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_workerReady || !g_hookReady) {
        Wh_Log(L"CreateEventW failed (error %lu)", GetLastError());
        if (g_workerReady) CloseHandle(g_workerReady);
        if (g_hookReady) CloseHandle(g_hookReady);
        g_workerReady = g_hookReady = nullptr;
        return FALSE;
    }

    // The worker starts first and must have its message queue before the hook can post to it.
    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, &g_workerThreadId);
    if (!g_workerThread) {
        Wh_Log(L"CreateThread failed (error %lu)", GetLastError());
    } else {
        WaitForSingleObject(g_workerReady, 5000);
        g_hookThread = CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, nullptr);
        if (!g_hookThread) {
            Wh_Log(L"CreateThread failed (error %lu)", GetLastError());
        } else {
            WaitForSingleObject(g_hookReady, 5000);
        }
    }
    CloseHandle(g_workerReady);
    CloseHandle(g_hookReady);
    g_workerReady = g_hookReady = nullptr;

    if (g_hookThread && g_hook) {
        return TRUE;
    }

    // Failed: stop whatever was started.
    if (g_hookThread) {
        WaitForSingleObject(g_hookThread, 1000);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
    }
    if (g_workerThread) {
        PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    return FALSE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings();
    if (g_workerThread) {
        PostThreadMessageW(g_workerThreadId, kMsgRefresh, 0, 0);
    }
}

void WhTool_ModUninit() {
    // The threads must end before the DLL unloads, otherwise the tool process crashes. The
    // hook goes first, so that nothing posts to the worker any more when it ends.
    if (g_hookThread) {
        DWORD hookThreadId = GetThreadId(g_hookThread);
        PostThreadMessageW(hookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hookThread, INFINITE);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
    }
    if (g_workerThread) {
        PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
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
