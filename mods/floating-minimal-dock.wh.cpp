// ==WindhawkMod==
// @id              floating-minimal-dock
// @name            Floating Minimal Dock
// @description     A clean floating capsule dock for Windows 10: Start button, pinned and running apps, running indicators, and optional taskbar hiding.
// @version         1.0.0
// @author          mec2vu
// @github          https://github.com/m2vu
// @include         windhawk.exe
// @compilerOptions -lgdiplus -lshlwapi -lshcore -ldwmapi -lole32 -loleaut32 -luuid -lpropsys -lshell32 -luser32 -lgdi32 -ladvapi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Floating Minimal Dock

![Floating Minimal Dock](https://raw.githubusercontent.com/m2vu/windhawk-mods/assets/floating-minimal-dock/assets/floating-minimal-dock.png)

A horizontally centered, floating capsule dock for Windows 10. It shows a Start
button, your pinned taskbar apps, and any running app that is not pinned, with
small indicators for running and focused apps. It never draws a full-width bar.

## Features

- Dark translucent capsule with rounded corners, a soft shadow and a thin glass border
- Acrylic blur behind the capsule when Windows 10 supports the accent API (automatic fallback otherwise)
- Pinned apps come from the taskbar pins folder; add more with the **Extra pinned apps** setting
- Running apps that are not pinned are appended automatically (classic Win32 and UWP)
- Left click: launch, focus, restore, cycle windows, or minimize the active app's window
- Right click an app: open a new window or close the app's windows
- Start button: left click opens Start, right click opens the Win+X menu
- Optional **Hide the Windows taskbar**: hides the taskbar, expands the primary work area and restores everything on exit
- Optional hiding in full-screen apps
- All sizes are scaled for the monitor DPI and follow display changes
- Monitor selection: 0 = primary, 1 = first additional monitor, and so on

## Notes

- If Windhawk stops the mod or you disable it, the taskbar and work area are restored.
- If the process hosting the dock is killed while **Hide the Windows taskbar** is
  enabled, restart Explorer (Task Manager > Windows Explorer > Restart) or sign
  out and back in to bring the taskbar back.
- Acrylic uses the undocumented `SetWindowCompositionAttribute` API. It is
  optional and falls back to the translucent capsule if unavailable.
- Hiding secondary taskbars is supported visually, but Windows only lets a
  program change the primary work area, so maximized windows on secondary
  monitors keep their old work area until the dock restores the taskbar.

## Settings

- **Dock height / width / corner radius / icon size / icon spacing / side padding**: logical pixels at 100% display scaling. Width 0 fits the capsule to its content.
- **Background opacity**: 0-100%. With acrylic enabled the drawn capsule becomes lighter so the blur shows through.
- **Soft shadow / Acrylic backdrop / Start button / Hide in full-screen apps**: toggles.
- **Hide the Windows taskbar**: off by default.
- **Monitor**: 0 for the primary monitor, 1+ for additional monitors.
- **Extra pinned apps**: shortcut (`.lnk`) or executable paths separated by `|`, for example `notepad.exe|C:\Windows\System32\mspaint.exe`.

## Background

Floating Minimal Dock was vibe coded: it started as an AI test and was then
refined into a working dock. Author: mec2vu. Released under the MIT license.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- DockHeight: 56
  $name: Dock height
  $description: Height of the floating capsule in pixels at 100% display scaling. At least the icon size plus 8.
- DockWidth: 0
  $name: Dock width
  $description: Minimum capsule width in pixels at 100% scaling. 0 fits the capsule to its content.
- CornerRadius: 22
  $name: Corner radius
  $description: Corner radius of the capsule in pixels at 100% scaling (clamped to half the height).
- BackgroundOpacity: 86
  $name: Background opacity (%)
  $description: Opacity of the capsule background, 0-100. With acrylic enabled the capsule is drawn lighter so the blur shows through.
- IconSize: 36
  $name: Icon size
  $description: Icon size in pixels at 100% display scaling.
- IconSpacing: 10
  $name: Icon spacing
  $description: Gap between icons in pixels at 100% display scaling.
- SidePadding: 12
  $name: Side padding
  $description: Horizontal padding inside the capsule in pixels at 100% display scaling.
- TopMargin: 10
  $name: Top margin
  $description: Distance between the top of the work area and the capsule, in pixels at 100% scaling.
- Shadow: true
  $name: Soft shadow
  $description: Draws a soft shadow under the capsule.
- Acrylic: true
  $name: Acrylic backdrop
  $description: Tries to blur the desktop behind the capsule using the Windows 10 accent API. Falls back to the translucent capsule when unavailable.
- ShowStartButton: true
  $name: Start button
  $description: Shows a Start button with a separator on the left. Left click opens Start, right click opens Win+X.
- HideTaskbar: false
  $name: Hide the Windows taskbar
  $description: Hides the Windows taskbar while the dock is running and restores it when the mod stops.
- HideInFullscreen: true
  $name: Hide in full-screen apps
  $description: Hides the dock while a full-screen app is in the foreground.
- Monitor: 0
  $name: Monitor
  $description: 0 = primary monitor, 1 = first additional monitor, 2 = second additional monitor, and so on.
- ExtraPinnedApps: ""
  $name: Extra pinned apps
  $description: "Shortcut (.lnk) or executable paths separated by |, for example: notepad.exe|C:\\Windows\\System32\\mspaint.exe"
*/
// ==/WindhawkModSettings==

// ============================================================================
// Bundled from src/ and mod/mod_main.cpp by tools/build.ps1.
// This single file is the installable Windhawk mod source.
// ============================================================================

// ---- src/dock_common.h -----------------------------------------------------
// Floating Minimal Dock - shared declarations.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>

#include <algorithm>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace fmd {

// Thread message used by the Windhawk tool-mod host to ask the dock thread to
// re-read its settings. The harness uses the settings revision instead.
constexpr UINT kMsgReloadSettings = WM_APP + 101;

// Host services: the only difference between the Windhawk tool mod build and
// the standalone test harness is where settings and log lines go.
struct Host {
    virtual ~Host() = default;

    // Returns the integer/bool setting, or defaultValue when the key is absent
    // or empty.
    virtual int GetIntSetting(const wchar_t* name, int defaultValue) = 0;

    // Returns the string setting, or defaultValue when the key is absent.
    virtual std::wstring GetStringSetting(const wchar_t* name,
                                          const wchar_t* defaultValue) = 0;

    // Changes whenever the settings may have changed. Zero disables polling.
    virtual uint64_t SettingsRevision() { return 0; }

    virtual void Log(const std::wstring& message) = 0;
};

Host* GetHost();
void SetHost(Host* host);

// printf-style logging through the active Host.
void Log(const wchar_t* fmt, ...);

std::wstring ToLower(std::wstring value);
std::wstring Trim(const std::wstring& value);
std::vector<std::wstring> Split(const std::wstring& value, wchar_t separator);
std::wstring FileNameOf(const std::wstring& path);
std::wstring StemOf(const std::wstring& path);
std::wstring DirectoryOf(const std::wstring& path);
bool FileExists(const std::wstring& path);
bool DirectoryExists(const std::wstring& path);
std::wstring GetEnvString(const wchar_t* name);
std::wstring FormatString(const wchar_t* fmt, ...);

inline int ClampInt(int value, int low, int high) {
    return value < low ? low : (value > high ? high : value);
}

// True when Windows reports a full-screen app (D3D exclusive, presentation
// mode or "busy" notification state).
bool IsFullscreenAppActive();

// Call once on a thread before creating dock windows. Sets per-monitor DPI
// awareness for the calling thread (ignored if the process manifest already
// fixed it) and initializes COM in apartment-threaded mode.
void PrepareDockThread();

}  // namespace fmd

// ---- src/dock_settings.h ---------------------------------------------------
// Floating Minimal Dock - user settings.

namespace fmd {

struct DockSettings {
    int dockHeight = 56;      // Capsule height, logical px at 96 DPI.
    int dockWidth = 0;        // 0 = fit content; otherwise minimum capsule width.
    int cornerRadius = 22;    // Logical px, clamped to dockHeight / 2.
    int opacity = 86;         // Background opacity, percent (0-100).
    int iconSize = 36;        // Icon box, logical px.
    int spacing = 10;         // Gap between items, logical px.
    int padding = 12;         // Horizontal padding inside the capsule.
    int topMargin = 10;       // Gap between the work area top and the capsule.
    int shadow = 1;           // 1 = soft shadow under the capsule.
    int acrylic = 1;          // 1 = try an acrylic backdrop behind the capsule.
    int showStartButton = 1;  // 1 = Start button + separator on the left.
    int hideTaskbar = 0;      // 1 = hide the Windows taskbar while running.
    int hideInFullscreen = 1; // 1 = hide the dock in full-screen apps.
    int monitor = 0;          // 0 = primary, 1.. = additional monitors.
    std::wstring extraPinnedApps;  // '|'-separated extra pins.

    bool operator==(const DockSettings& other) const {
        return dockHeight == other.dockHeight && dockWidth == other.dockWidth &&
               cornerRadius == other.cornerRadius && opacity == other.opacity &&
               iconSize == other.iconSize && spacing == other.spacing &&
               padding == other.padding && topMargin == other.topMargin &&
               shadow == other.shadow && acrylic == other.acrylic &&
               showStartButton == other.showStartButton &&
               hideTaskbar == other.hideTaskbar &&
               hideInFullscreen == other.hideInFullscreen &&
               monitor == other.monitor &&
               extraPinnedApps == other.extraPinnedApps;
    }
    bool operator!=(const DockSettings& other) const {
        return !(*this == other);
    }
};

// Reads all settings from the active Host and clamps them to sane ranges.
DockSettings LoadSettings();

}  // namespace fmd

// ---- src/dock_geometry.h ---------------------------------------------------
// Floating Minimal Dock - pure layout math (no Win32 calls, unit-testable).

namespace fmd {

enum class HitKind { None, Start, App };

struct Hit {
    HitKind kind = HitKind::None;
    int index = -1;  // app index when kind == App

    bool operator==(const Hit& other) const {
        return kind == other.kind && index == other.index;
    }
    bool operator!=(const Hit& other) const { return !(*this == other); }
};

// Every rectangle is in physical pixels. Rectangles named *Local are relative
// to the top-left corner of the layered window (which includes the shadow
// padding); windowRect is in desktop coordinates.
struct DockLayout {
    float scale = 1.0f;
    int capsuleW = 0;
    int capsuleH = 0;
    int shadowPad = 0;
    int iconSize = 0;
    int itemPad = 0;  // hover highlight inflation around an icon
    int hoverRadius = 0;
    int dotSize = 0;  // indicator dot diameter
    int dotPillW = 0; // active indicator pill width
    int dotCenterY = 0;
    int separatorW = 0;
    int dockWidthUsed = 0; // capsule width setting after scaling (0 = auto)

    RECT windowRect{};     // desktop coordinates
    RECT capsuleLocal{};   // capsule inside the layered window
    RECT startRect{};      // icon box (empty if no Start button)
    RECT separatorLocal{}; // empty if no separator
    std::vector<RECT> appRects;  // icon boxes, one per app

    Hit HitTest(POINT local) const;
};

struct MonitorGeometry {
    RECT monitor{};   // full monitor bounds, desktop coordinates
    RECT workArea{};  // work area (excludes the taskbar unless it is hidden)
    UINT dpi = 96;
};

// Builds the layout for appCount applications currently shown in the dock.
DockLayout ComputeLayout(const DockSettings& settings, int appCount,
                         const MonitorGeometry& geo);

}  // namespace fmd

// ---- src/dock_icons.h ------------------------------------------------------
// Floating Minimal Dock - shell icon loading.

#include <objidl.h>
#include <gdiplus.h>

namespace fmd {

// Loads the largest available shell icon for a file, shortcut (.lnk) or
// executable name. Returns nullptr if no icon could be produced.
std::shared_ptr<Gdiplus::Bitmap> LoadShellIcon(const std::wstring& path);

// Converts an HICON (taking ownership of nothing; the caller still destroys
// it) into a GDI+ bitmap.
std::shared_ptr<Gdiplus::Bitmap> IconFromHicon(HICON hicon);

// Fallback used for UWP windows and apps whose executable has no icon.
std::shared_ptr<Gdiplus::Bitmap> LoadWindowIcon(HWND hwnd);

// Frees the shared system image list references before GDI+ shuts down.
void ReleaseIconResources();

}  // namespace fmd

// ---- src/dock_input.h ------------------------------------------------------
// Floating Minimal Dock - synthesized keyboard input (Start menu, Win+X).

namespace fmd {

// Sends a key chord (modifier + key) as scan-code input with retries.
// Pass key == 0 to tap the modifier alone (e.g. OpenStartMenu).
bool SendKeyChord(WORD modifierVk, WORD keyVk);

// Opens the Windows 10 Start menu by tapping the Windows key.
bool OpenStartMenu();

// Opens the Windows 10 Quick Link (Win+X) menu.
bool OpenWinXMenu();

}  // namespace fmd

// ---- src/dock_apps.h -------------------------------------------------------
// Floating Minimal Dock - application catalog (pinned + running apps).

#include <objidl.h>
#include <gdiplus.h>

#include <functional>
#include <unordered_map>

namespace fmd {

struct DockApp {
    std::wstring name;          // Tooltip / context menu name.
    std::wstring launchTarget;  // .lnk path, executable path or shell target.
    std::wstring arguments;     // Optional command line arguments.
    std::wstring aumid;         // Packaged app id when known.
    std::wstring key;           // Primary match key ("exe:..." or "aumid:...").
    std::vector<std::wstring> altKeys;  // Extra match keys.
    std::wstring iconSource;    // Icon cache key.
    bool pinned = false;
    std::shared_ptr<Gdiplus::Bitmap> icon;
    std::vector<HWND> windows;
    bool running = false;
    bool active = false;
};

// Owns the merged pinned + running app list. Refresh() is cheap enough to be
// called from a timer; icons are cached by source.
class AppCatalog {
public:
    AppCatalog();
    ~AppCatalog();

    // Rebuilds the catalog. Returns true when something that affects the
    // rendered dock (order, running/active state, icons, count) changed.
    bool Refresh(const DockSettings& settings, HWND ownWindow, DWORD ownPid);

    const std::vector<DockApp>& apps() const { return m_apps; }
    int appCount() const { return static_cast<int>(m_apps.size()); }

    // Drops cached pinned shortcuts so the next Refresh re-reads them.
    void InvalidatePinned();

    // Releases every bitmap (call before GDI+ shuts down).
    void Clear();

private:
    bool EnsurePinned(const DockSettings& settings);
    std::shared_ptr<Gdiplus::Bitmap> CachedIcon(
        const std::wstring& cacheKey,
        const std::function<std::shared_ptr<Gdiplus::Bitmap>()>& loader);

    std::vector<DockApp> m_pinned;
    std::wstring m_pinnedSignature;
    bool m_pinnedValid = false;
    std::vector<DockApp> m_apps;
    std::vector<std::wstring> m_unpinnedOrder;
    std::unordered_map<std::wstring, std::shared_ptr<Gdiplus::Bitmap>>
        m_iconCache;
};

// Launches a new instance of an app using its shortcut or executable.
bool LaunchApp(const DockApp& app);

// Brings a window to the foreground, restoring it if minimized.
void ActivateWindow(HWND hwnd);

// Asks every listed window to close (WM_CLOSE).
void CloseAppWindows(const std::vector<HWND>& windows);

// Localized display name for an executable ("Notepad" for notepad.exe).
std::wstring DisplayNameForExe(const std::wstring& exePath);

}  // namespace fmd

// ---- src/dock_taskbar.h ----------------------------------------------------
// Floating Minimal Dock - hides/restores the Windows taskbar and work area.

namespace fmd {

// Hides Shell_TrayWnd / Shell_SecondaryTrayWnd windows and expands the primary
// work area to the full monitor. Restoring puts both back. The controller is
// deliberately tolerant of Explorer restarts: ReapplyIfNeeded() re-hides any
// recreated taskbar and re-asserts the work area.
class TaskbarController {
public:
    bool hidden() const { return m_hidden; }

    // Saves the current work area (first time only), hides every taskbar and
    // sets the primary work area to the full primary monitor.
    bool ApplyHide();

    // Shows the taskbar(s) again and restores the saved work area.
    void Restore();

    // While hidden: hides any taskbar that became visible again and re-asserts
    // the expanded work area.
    void ReapplyIfNeeded();

    // Called when the "TaskbarCreated" broadcast arrives.
    void OnTaskbarCreated();

private:
    void RefreshFullPrimary();

    bool m_hidden = false;
    bool m_savedValid = false;
    bool m_reapplyLogged = false;
    RECT m_savedWorkArea{};
    RECT m_fullPrimary{};
};

}  // namespace fmd

// ---- src/dock_renderer.h ---------------------------------------------------
// Floating Minimal Dock - GDI+ renderer for the layered (per-pixel alpha) dock.

#include <objidl.h>
#include <gdiplus.h>

namespace fmd {

struct AppVisual {
    Gdiplus::Bitmap* icon = nullptr;  // not owned
    bool running = false;
    bool active = false;
};

struct RenderState {
    DockLayout layout;
    DockSettings settings;
    bool acrylicActive = false;
    bool hoverStart = false;
    bool pressedStart = false;
    int hoverApp = -1;
    int pressedApp = -1;
    std::vector<AppVisual> apps;
};

// Draws a complete frame (shadow + capsule + icons + indicators) into an
// off-screen 32bpp surface and commits it with UpdateLayeredWindow.
class DockRenderer {
public:
    DockRenderer();
    ~DockRenderer();

    bool Init();
    void Shutdown();

    // Renders and commits the frame; also moves/resizes the layered window to
    // layout.windowRect.
    bool Render(HWND hwnd, const RenderState& state);

private:
    bool EnsureSurface(int width, int height);
    void ReleaseSurface();
    void EnsureShadow(const RenderState& state, int width, int height);

    ULONG_PTR m_token = 0;
    bool m_gdiplusReady = false;
    int m_width = 0;
    int m_height = 0;
    std::unique_ptr<Gdiplus::Bitmap> m_frame;
    HDC m_memDC = nullptr;
    HBITMAP m_bitmap = nullptr;
    HGDIOBJ m_oldBitmap = nullptr;
    void* m_bits = nullptr;

    std::vector<uint8_t> m_shadow;
    bool m_shadowValid = false;
    int m_shadowBlur = 0;
    int m_shadowOffsetY = 0;
    int m_shadowRadius = 0;
    RECT m_shadowCapsule{};
    bool m_shadowEnabled = false;
};

}  // namespace fmd

// ---- src/dock_window.h -----------------------------------------------------
// Floating Minimal Dock - the layered dock window (UI + timers + input).

namespace fmd {

class DockWindow {
public:
    DockWindow();
    ~DockWindow();

    // Creates the dock window, hides the taskbar if configured, renders the
    // first frame and starts the refresh timer.
    bool Create();

    // Restores the taskbar, stops timers and destroys windows/bits.
    void Destroy();

    HWND hwnd() const { return m_hwnd; }

    // Re-reads settings from the Host and applies them (layout, taskbar,
    // pinned apps, visibility).
    void ReloadSettings();

private:
    static LRESULT CALLBACK StaticWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                                          LPARAM lParam);
    static LRESULT CALLBACK BackdropWndProc(HWND hwnd, UINT msg,
                                            WPARAM wParam, LPARAM lParam);

    LRESULT WndProc(UINT msg, WPARAM wParam, LPARAM lParam);

    void ResolveMonitor();
    void ComputeDockLayout();
    RenderState MakeRenderState() const;
    bool Render();
    void Refresh(bool forceRender);
    void OnTimer();
    void ApplyTaskbarPolicy();
    void ApplyVisibility();
    void UpdateBackdrop();
    void DestroyBackdrop();
    bool ApplyAcrylic(HWND hwnd);
    void OnDisplayChange();

    Hit HitFromClientPoint(POINT pt) const;
    void OnMouseMove(POINT clientPt);
    void OnMouseLeave();
    void OnLButtonDown(POINT clientPt);
    void OnLButtonUp();
    void OnRButtonDown(POINT clientPt);
    void OnAppLeftClick(int index);
    void OnAppRightClick(int index, POINT screenPt);
    void OnStartClicked(bool rightClick);

    HWND m_hwnd = nullptr;
    HWND m_backdrop = nullptr;
    HINSTANCE m_hInstance = nullptr;
    UINT m_msgTaskbarCreated = 0;
    bool m_destroyed = false;

    DockRenderer m_renderer;
    AppCatalog m_catalog;
    DockSettings m_settings;
    DockLayout m_layout;
    MonitorGeometry m_geometry;
    TaskbarController m_taskbar;

    bool m_acrylicActive = false;
    bool m_inTaskbarPolicy = false;
    bool m_autoHidden = false;
    bool m_trackingMouse = false;
    Hit m_hover;
    Hit m_pressed;
    uint64_t m_lastRevision = 0;
};

}  // namespace fmd

// ---- src/dock_app.h --------------------------------------------------------
// Floating Minimal Dock - application entry point shared by the harness and
// the Windhawk tool-mod host.

namespace fmd {

// Creates the dock window and runs its message loop on the calling thread
// until WM_QUIT (or kMsgReloadSettings, which reloads settings in place).
// Restores the taskbar on every exit path after the loop ends. Returns 0 on
// success, non-zero if the dock window could not be created.
int RunDockApplication();

}  // namespace fmd

// ---- src/dock_common.cpp ---------------------------------------------------

#include <objbase.h>
#include <shellapi.h>

#include <cstdarg>
#include <cstdio>
#include <cwchar>

namespace fmd {
namespace {

Host* g_host = nullptr;

}  // namespace

Host* GetHost() {
    return g_host;
}

void SetHost(Host* host) {
    g_host = host;
}

std::wstring FormatString(const wchar_t* fmt, ...) {
    wchar_t buffer[2048];
    va_list args;
    va_start(args, fmt);
    vswprintf(buffer, 2048, fmt, args);
    va_end(args);
    buffer[2047] = L'\0';
    return buffer;
}

void Log(const wchar_t* fmt, ...) {
    wchar_t buffer[2048];
    va_list args;
    va_start(args, fmt);
    vswprintf(buffer, 2048, fmt, args);
    va_end(args);
    buffer[2047] = L'\0';
    if (g_host) {
        g_host->Log(buffer);
    }
}

std::wstring ToLower(std::wstring value) {
    if (!value.empty()) {
        CharLowerBuffW(value.data(), static_cast<DWORD>(value.size()));
    }
    return value;
}

std::wstring Trim(const std::wstring& value) {
    size_t begin = 0;
    size_t end = value.size();
    while (begin < end && (value[begin] == L' ' || value[begin] == L'\t' ||
                           value[begin] == L'\r' || value[begin] == L'\n')) {
        ++begin;
    }
    while (end > begin && (value[end - 1] == L' ' || value[end - 1] == L'\t' ||
                           value[end - 1] == L'\r' || value[end - 1] == L'\n')) {
        --end;
    }
    return value.substr(begin, end - begin);
}

std::vector<std::wstring> Split(const std::wstring& value,
                                wchar_t separator) {
    std::vector<std::wstring> parts;
    size_t start = 0;
    while (start <= value.size()) {
        size_t pos = value.find(separator, start);
        if (pos == std::wstring::npos) {
            parts.push_back(value.substr(start));
            break;
        }
        parts.push_back(value.substr(start, pos - start));
        start = pos + 1;
    }
    return parts;
}

std::wstring FileNameOf(const std::wstring& path) {
    size_t pos = path.find_last_of(L"\\/");
    return pos == std::wstring::npos ? path : path.substr(pos + 1);
}

std::wstring DirectoryOf(const std::wstring& path) {
    size_t pos = path.find_last_of(L"\\/");
    return pos == std::wstring::npos ? std::wstring() : path.substr(0, pos);
}

std::wstring StemOf(const std::wstring& path) {
    std::wstring name = FileNameOf(path);
    size_t dot = name.find_last_of(L'.');
    if (dot == std::wstring::npos || dot == 0) {
        return name;
    }
    return name.substr(0, dot);
}

bool FileExists(const std::wstring& path) {
    DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES &&
           !(attrs & FILE_ATTRIBUTE_DIRECTORY);
}

bool DirectoryExists(const std::wstring& path) {
    DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES &&
           (attrs & FILE_ATTRIBUTE_DIRECTORY);
}

std::wstring GetEnvString(const wchar_t* name) {
    DWORD needed = GetEnvironmentVariableW(name, nullptr, 0);
    if (needed == 0) {
        return std::wstring();
    }
    std::wstring value(needed, L'\0');
    DWORD written = GetEnvironmentVariableW(name, value.data(), needed);
    value.resize(written);
    return value;
}

bool IsFullscreenAppActive() {
    QUERY_USER_NOTIFICATION_STATE state = QUNS_ACCEPTS_NOTIFICATIONS;
    if (FAILED(SHQueryUserNotificationState(&state))) {
        return false;
    }
    return state == QUNS_BUSY || state == QUNS_RUNNING_D3D_FULL_SCREEN ||
           state == QUNS_PRESENTATION_MODE;
}

void PrepareDockThread() {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
}

}  // namespace fmd

// ---- src/dock_settings.cpp -------------------------------------------------

namespace fmd {

DockSettings LoadSettings() {
    DockSettings s;
    Host* host = GetHost();
    if (!host) {
        return s;
    }

    auto getInt = [host](const wchar_t* name, int fallback) {
        return host->GetIntSetting(name, fallback);
    };

    s.dockHeight = ClampInt(getInt(L"DockHeight", s.dockHeight), 32, 240);
    s.dockWidth = ClampInt(getInt(L"DockWidth", s.dockWidth), 0, 6000);
    s.cornerRadius = ClampInt(getInt(L"CornerRadius", s.cornerRadius), 0, 240);
    s.opacity = ClampInt(getInt(L"BackgroundOpacity", s.opacity), 0, 100);
    s.iconSize = ClampInt(getInt(L"IconSize", s.iconSize), 12, 192);
    s.spacing = ClampInt(getInt(L"IconSpacing", s.spacing), 0, 80);
    s.padding = ClampInt(getInt(L"SidePadding", s.padding), 0, 120);
    s.topMargin = ClampInt(getInt(L"TopMargin", s.topMargin), 0, 600);
    s.shadow = getInt(L"Shadow", s.shadow) ? 1 : 0;
    s.acrylic = getInt(L"Acrylic", s.acrylic) ? 1 : 0;
    s.showStartButton = getInt(L"ShowStartButton", s.showStartButton) ? 1 : 0;
    s.hideTaskbar = getInt(L"HideTaskbar", s.hideTaskbar) ? 1 : 0;
    s.hideInFullscreen =
        getInt(L"HideInFullscreen", s.hideInFullscreen) ? 1 : 0;
    s.monitor = ClampInt(getInt(L"Monitor", s.monitor), 0, 15);
    s.extraPinnedApps =
        Trim(host->GetStringSetting(L"ExtraPinnedApps", L""));

    // Keep the capsule tall enough to hold the icons.
    if (s.dockHeight < s.iconSize + 8) {
        s.dockHeight = s.iconSize + 8;
    }
    // A border radius larger than half the height would be clamped by the
    // shape anyway; clamp it here so settings and layout always agree.
    if (s.cornerRadius > s.dockHeight / 2) {
        s.cornerRadius = s.dockHeight / 2;
    }
    return s;
}

}  // namespace fmd

// ---- src/dock_geometry.cpp -------------------------------------------------

#include <cmath>

namespace fmd {
namespace {

int ScaleRound(int logical, float scale) {
    return static_cast<int>(std::lround(logical * scale));
}

int RectWidth(const RECT& r) {
    return r.right - r.left;
}

int RectHeight(const RECT& r) {
    return r.bottom - r.top;
}

void OffsetRectBy(RECT& r, int dx, int dy) {
    r.left += dx;
    r.right += dx;
    r.top += dy;
    r.bottom += dy;
}

bool PointInRect(const RECT& r, POINT p) {
    return r.left <= r.right && r.top <= r.bottom && p.x >= r.left &&
           p.x < r.right && p.y >= r.top && p.y < r.bottom;
}

}  // namespace

Hit DockLayout::HitTest(POINT local) const {
    // Icon boxes inflated by half the gap between items, so the clickable area
    // of neighbouring items meets exactly in the middle of the gap.
    const int pad = itemPad;
    if (dotSize > 0) {
        // nothing extra: itemPad already covers the gap
    }
    for (size_t i = 0; i < appRects.size(); ++i) {
        RECT r = appRects[i];
        r.left -= pad;
        r.right += pad;
        r.top -= pad;
        r.bottom += pad;
        if (PointInRect(r, local)) {
            return Hit{HitKind::App, static_cast<int>(i)};
        }
    }
    if (startRect.left < startRect.right) {
        RECT r = startRect;
        r.left -= pad;
        r.right += pad;
        r.top -= pad;
        r.bottom += pad;
        if (PointInRect(r, local)) {
            return Hit{HitKind::Start, -1};
        }
    }
    return Hit{};
}

DockLayout ComputeLayout(const DockSettings& settings, int appCount,
                         const MonitorGeometry& geo) {
    DockLayout layout;
    if (appCount < 0) {
        appCount = 0;
    }

    const float scale =
        geo.dpi > 0 ? static_cast<float>(geo.dpi) / 96.0f : 1.0f;
    layout.scale = scale;

    layout.capsuleH = ScaleRound(settings.dockHeight, scale);
    int icon = ScaleRound(settings.iconSize, scale);
    // The settings loader already keeps dockHeight >= iconSize + 8, but keep
    // the layout safe even for direct callers.
    if (layout.capsuleH < icon + 4) {
        layout.capsuleH = icon + 4;
    }
    int spacing = ScaleRound(settings.spacing, scale);
    int padding = ScaleRound(settings.padding, scale);
    int radius = ScaleRound(settings.cornerRadius, scale);
    radius = ClampInt(radius, 0, std::min(layout.capsuleH, 4000) / 2);
    layout.iconSize = icon;
    layout.itemPad = std::max(ScaleRound(3, scale), spacing / 2);
    layout.hoverRadius = std::max(2, ScaleRound(11, scale));
    layout.dotSize = std::max(3, ScaleRound(4, scale));
    layout.dotPillW = std::max(layout.dotSize, ScaleRound(10, scale));
    layout.dotCenterY = layout.capsuleH - ScaleRound(7, scale);
    layout.separatorW = std::max(1, ScaleRound(1, scale));
    layout.dockWidthUsed =
        settings.dockWidth > 0 ? ScaleRound(settings.dockWidth, scale) : 0;

    const bool showStart = settings.showStartButton != 0;
    const int iconY = (layout.capsuleH - icon) / 2;
    const int sepH = std::max(icon / 2, ScaleRound(18, scale));
    const int sepY = (layout.capsuleH - sepH) / 2;

    // Lay out items relative to the capsule's top-left corner.
    RECT startRel{};
    RECT sepRel{};
    std::vector<RECT> appRel;
    appRel.reserve(static_cast<size_t>(appCount));

    int x = padding;
    bool anyBefore = false;
    if (showStart) {
        startRel = RECT{x, iconY, x + icon, iconY + icon};
        x += icon;
        anyBefore = true;
    }
    if (anyBefore && appCount > 0) {
        x += spacing;
        sepRel = RECT{x, sepY, x + layout.separatorW, sepY + sepH};
        x += layout.separatorW + spacing;
    } else if (anyBefore) {
        // Start button alone: nothing follows the icon.
    }
    for (int i = 0; i < appCount; ++i) {
        if (i > 0) {
            x += spacing;
        }
        appRel.push_back(RECT{x, iconY, x + icon, iconY + icon});
        x += icon;
    }
    int contentW = x + padding;
    if (contentW < padding * 2) {
        contentW = padding * 2;
    }

    layout.capsuleW = std::max(contentW, layout.dockWidthUsed);
    const int extra = layout.capsuleW - contentW;
    if (extra > 0) {
        const int shift = extra / 2;
        if (showStart) {
            OffsetRectBy(startRel, shift, 0);
        }
        if (sepRel.left != sepRel.right) {
            OffsetRectBy(sepRel, shift, 0);
        }
        for (RECT& r : appRel) {
            OffsetRectBy(r, shift, 0);
        }
    }

    // Shadow padding: enough room for the blurred shadow (which is offset
    // downwards) on every side.
    int shadowPad = 2;
    if (settings.shadow) {
        const int blurRadius = std::max(3, ScaleRound(7, scale));
        const int offsetY = ScaleRound(4, scale);
        shadowPad = 3 * blurRadius + offsetY + 2;
    }
    layout.shadowPad = shadowPad;

    // Capsule position on the selected monitor.
    const int monitorCx = (geo.monitor.left + geo.monitor.right) / 2;
    int capsuleX = monitorCx - layout.capsuleW / 2;
    int capsuleY =
        geo.workArea.top + ScaleRound(settings.topMargin, scale);
    const int minX = geo.monitor.left + ScaleRound(4, scale);
    const int maxX = geo.monitor.right - layout.capsuleW - ScaleRound(4, scale);
    if (capsuleX < minX) {
        capsuleX = minX;
    }
    if (maxX >= minX && capsuleX > maxX) {
        capsuleX = maxX;
    }
    const int minY = geo.monitor.top + ScaleRound(4, scale);
    const int maxY =
        geo.workArea.bottom - layout.capsuleH - ScaleRound(4, scale);
    if (capsuleY < minY) {
        capsuleY = minY;
    }
    if (maxY >= minY && capsuleY > maxY) {
        capsuleY = maxY;
    }

    layout.windowRect = RECT{capsuleX - shadowPad, capsuleY - shadowPad,
                             capsuleX - shadowPad + layout.capsuleW +
                                 2 * shadowPad,
                             capsuleY - shadowPad + layout.capsuleH +
                                 2 * shadowPad};
    layout.capsuleLocal = RECT{shadowPad, shadowPad,
                               shadowPad + layout.capsuleW,
                               shadowPad + layout.capsuleH};

    // Convert items from capsule-relative to window-local coordinates.
    auto toLocal = [shadowPad](const RECT& r) {
        return RECT{r.left + shadowPad, r.top + shadowPad,
                    r.right + shadowPad, r.bottom + shadowPad};
    };
    layout.startRect = toLocal(startRel);
    layout.separatorLocal = toLocal(sepRel);
    layout.appRects.reserve(appRel.size());
    for (const RECT& r : appRel) {
        layout.appRects.push_back(toLocal(r));
    }

    // Silence unused warnings in case assertions are compiled out.
    (void)RectWidth;
    (void)RectHeight;
    return layout;
}

}  // namespace fmd

// ---- src/dock_icons.cpp ----------------------------------------------------

#include <commctrl.h>
#include <commoncontrols.h>
#include <shellapi.h>

namespace fmd {
namespace {

using Gdiplus::Bitmap;

// {46EB5926-582E-4017-9FDF-E8998DAA0950}
// Defined locally so the module does not depend on the import library
// exporting IID_IImageList (mingw's libuuid does not).
const GUID kImageListIid = {
    0x46eb5926, 0x582e, 0x4017, {0x9f, 0xdf, 0xe8, 0x99, 0x8d, 0xaa, 0x09, 0x50}};

// Converts the color + mask bitmaps of an icon into a 32bpp ARGB bitmap.
// Gdiplus::Bitmap::FromHICON loses the alpha channel for some shell icons
// (the transparent pixels turn opaque black), so the bits are read directly
// with GetDIBits instead: a real alpha channel is used when the icon has one,
// otherwise transparency comes from the 1bpp AND mask.
std::shared_ptr<Bitmap> BitmapFromIconBits(HBITMAP colorBitmap,
                                           HBITMAP maskBitmap) {
    BITMAP colorInfo{};
    if (!colorBitmap ||
        GetObjectW(colorBitmap, sizeof(colorInfo), &colorInfo) == 0 ||
        colorInfo.bmWidth <= 0 || colorInfo.bmHeight == 0 ||
        colorInfo.bmWidth > 2048 ||
        colorInfo.bmHeight > 2048 || colorInfo.bmHeight < -2048) {
        return nullptr;
    }
    const int width = colorInfo.bmWidth;
    const int height =
        colorInfo.bmHeight < 0 ? -colorInfo.bmHeight : colorInfo.bmHeight;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;  // top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    std::vector<uint8_t> pixels(static_cast<size_t>(width) * height * 4, 0);
    HDC dc = GetDC(nullptr);
    if (!dc) {
        return nullptr;
    }
    const int lines = GetDIBits(dc, colorBitmap, 0, static_cast<UINT>(height),
                                pixels.data(), &bmi, DIB_RGB_COLORS);

    bool hasAlpha = false;
    if (colorInfo.bmBitsPixel == 32) {
        for (size_t i = 3; i < pixels.size(); i += 4) {
            if (pixels[i] != 0) {
                hasAlpha = true;
                break;
            }
        }
    }

    std::vector<uint8_t> maskBits;
    int maskStride = 0;
    if (lines == height && !hasAlpha && maskBitmap) {
        BITMAP maskInfo{};
        if (GetObjectW(maskBitmap, sizeof(maskInfo), &maskInfo) != 0 &&
            maskInfo.bmWidth >= width && maskInfo.bmHeight >= height) {
            maskStride = ((width + 31) / 32) * 4;
            maskBits.assign(static_cast<size_t>(maskStride) * height, 0);
            BITMAPINFO maskBmi{};
            maskBmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            maskBmi.bmiHeader.biWidth = width;
            maskBmi.bmiHeader.biHeight = -height;
            maskBmi.bmiHeader.biPlanes = 1;
            maskBmi.bmiHeader.biBitCount = 1;
            maskBmi.bmiHeader.biCompression = BI_RGB;
            maskBmi.bmiHeader.biClrUsed = 2;
            if (GetDIBits(dc, maskBitmap, 0, static_cast<UINT>(height),
                          maskBits.data(), &maskBmi, DIB_RGB_COLORS) !=
                height) {
                maskBits.clear();
                maskStride = 0;
            }
        }
    }
    ReleaseDC(nullptr, dc);
    if (lines != height) {
        return nullptr;
    }

    std::unique_ptr<Bitmap> bitmap(
        new Bitmap(width, height, PixelFormat32bppARGB));
    if (!bitmap || bitmap->GetLastStatus() != Gdiplus::Ok) {
        return nullptr;
    }
    Gdiplus::BitmapData data{};
    Gdiplus::Rect lockRect(0, 0, width, height);
    if (bitmap->LockBits(&lockRect, Gdiplus::ImageLockModeWrite,
                         PixelFormat32bppARGB, &data) != Gdiplus::Ok) {
        return nullptr;
    }
    for (int y = 0; y < height; ++y) {
        const uint8_t* src =
            pixels.data() + static_cast<size_t>(y) * width * 4;
        uint8_t* dst = static_cast<uint8_t*>(data.Scan0) +
                       static_cast<size_t>(y) * data.Stride;
        for (int x = 0; x < width; ++x) {
            uint8_t alpha = src[x * 4 + 3];
            if (!hasAlpha) {
                bool transparent = false;
                if (!maskBits.empty()) {
                    const uint8_t byte =
                        maskBits[static_cast<size_t>(y) * maskStride +
                                 static_cast<size_t>(x >> 3)];
                    transparent = (byte & (0x80 >> (x & 7))) != 0;
                }
                alpha = transparent ? 0 : 255;
            }
            dst[x * 4 + 0] = src[x * 4 + 0];
            dst[x * 4 + 1] = src[x * 4 + 1];
            dst[x * 4 + 2] = src[x * 4 + 2];
            dst[x * 4 + 3] = alpha;
        }
    }
    bitmap->UnlockBits(&data);
    return std::shared_ptr<Bitmap>(bitmap.release());
}

std::shared_ptr<Bitmap> IconFromImageList(int imageList, int index) {
    IImageList* list = nullptr;
    if (FAILED(SHGetImageList(imageList, kImageListIid,
                              reinterpret_cast<void**>(&list))) ||
        !list) {
        return nullptr;
    }
    HICON hicon = nullptr;
    std::shared_ptr<Bitmap> result;
    if (SUCCEEDED(list->GetIcon(index, ILD_TRANSPARENT, &hicon)) && hicon) {
        result = IconFromHicon(hicon);
        DestroyIcon(hicon);
    }
    list->Release();
    return result;
}

}  // namespace

std::shared_ptr<Bitmap> IconFromHicon(HICON hicon) {
    if (!hicon) {
        return nullptr;
    }
    ICONINFO info{};
    if (GetIconInfo(hicon, &info)) {
        std::shared_ptr<Bitmap> converted;
        if (info.hbmColor) {
            converted = BitmapFromIconBits(info.hbmColor, info.hbmMask);
        }
        if (info.hbmColor) {
            DeleteObject(info.hbmColor);
        }
        if (info.hbmMask) {
            DeleteObject(info.hbmMask);
        }
        if (converted) {
            return converted;
        }
    }
    // Monochrome icons and anything GetDIBits cannot read: GDI+ fallback.
    std::unique_ptr<Bitmap> bitmap(Bitmap::FromHICON(hicon));
    if (!bitmap || bitmap->GetLastStatus() != Gdiplus::Ok ||
        bitmap->GetWidth() == 0 || bitmap->GetHeight() == 0) {
        return nullptr;
    }
    return std::shared_ptr<Bitmap>(bitmap.release());
}

std::shared_ptr<Bitmap> LoadShellIcon(const std::wstring& path) {
    if (path.empty()) {
        return nullptr;
    }
    SHFILEINFOW info{};
    bool found = SHGetFileInfoW(path.c_str(), 0, &info, sizeof(info),
                                SHGFI_SYSICONINDEX | SHGFI_LARGEICON) != 0;
    if (!found) {
        // The file may not exist (e.g. a bare "notepad.exe" entry); ask the
        // shell for the generic icon of that file type instead.
        info = {};
        found = SHGetFileInfoW(path.c_str(), FILE_ATTRIBUTE_NORMAL, &info,
                               sizeof(info),
                               SHGFI_SYSICONINDEX | SHGFI_LARGEICON |
                                   SHGFI_USEFILEATTRIBUTES) != 0;
    }
    if (!found) {
        return nullptr;
    }

    std::shared_ptr<Bitmap> icon;
    // Jumbo (256 px) first, then 48 px and 32 px lists.
    icon = IconFromImageList(SHIL_JUMBO, info.iIcon);
    if (!icon) {
        icon = IconFromImageList(SHIL_EXTRALARGE, info.iIcon);
    }
    if (!icon) {
        icon = IconFromImageList(SHIL_LARGE, info.iIcon);
    }
    return icon;
}

std::shared_ptr<Bitmap> LoadWindowIcon(HWND hwnd) {
    if (!hwnd) {
        return nullptr;
    }
    HICON hicon = nullptr;
    DWORD_PTR result = 0;
    const WPARAM iconTypes[] = {ICON_BIG, ICON_SMALL2, ICON_SMALL};
    for (WPARAM type : iconTypes) {
        if (SendMessageTimeoutW(hwnd, WM_GETICON, type, 0,
                                SMTO_ABORTIFHUNG | SMTO_BLOCK, 120,
                                &result) &&
            result) {
            hicon = reinterpret_cast<HICON>(result);
            break;
        }
    }
    if (!hicon) {
        hicon = reinterpret_cast<HICON>(
            GetClassLongPtrW(hwnd, GCLP_HICON));
    }
    if (!hicon) {
        hicon = reinterpret_cast<HICON>(
            GetClassLongPtrW(hwnd, GCLP_HICONSM));
    }
    if (!hicon) {
        return nullptr;
    }
    return IconFromHicon(hicon);
}

void ReleaseIconResources() {
    // Nothing cached globally; kept for symmetry and future use.
}

}  // namespace fmd

// ---- src/dock_input.cpp ----------------------------------------------------

namespace fmd {
namespace {

bool SendKeyEvent(WORD vk, bool keyUp, bool extended) {
    INPUT input{};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vk;
    input.ki.wScan = static_cast<WORD>(MapVirtualKeyW(vk, MAPVK_VK_TO_VSC));
    input.ki.dwFlags = (keyUp ? KEYEVENTF_KEYUP : 0) |
                       (extended ? KEYEVENTF_EXTENDEDKEY : 0);
    UINT sent = SendInput(1, &input, sizeof(INPUT));
    return sent == 1;
}

bool SendChordOnce(WORD modifierVk, WORD keyVk) {
    bool modifierExtended = modifierVk == VK_LWIN || modifierVk == VK_RWIN;
    bool ok = SendKeyEvent(modifierVk, false, modifierExtended);
    if (ok && keyVk != 0) {
        Sleep(20);
        ok = SendKeyEvent(keyVk, false, false);
        Sleep(20);
        ok = SendKeyEvent(keyVk, true, false) && ok;
    }
    Sleep(25);
    // Always release the modifier, even if a step above failed.
    ok = SendKeyEvent(modifierVk, true, modifierExtended) && ok;
    return ok;
}

}  // namespace

bool SendKeyChord(WORD modifierVk, WORD keyVk) {
    for (int attempt = 0; attempt < 3; ++attempt) {
        SetLastError(0);
        if (SendChordOnce(modifierVk, keyVk)) {
            return true;
        }
        Log(L"SendInput failed (attempt %d, error %lu)", attempt + 1,
            GetLastError());
        Sleep(40);
    }
    return false;
}

bool OpenStartMenu() {
    return SendKeyChord(VK_LWIN, 0);
}

bool OpenWinXMenu() {
    return SendKeyChord(VK_LWIN, 'X');
}

}  // namespace fmd

// ---- src/dock_apps.cpp -----------------------------------------------------


#include <dwmapi.h>
#include <propkey.h>
#include <propsys.h>
#include <shobjidl.h>
#include <shellapi.h>
#include <appmodel.h>

#include <cwctype>
#include <tuple>

namespace fmd {
namespace {

using Gdiplus::Bitmap;

struct RunningWindow {
    HWND hwnd = nullptr;
    DWORD pid = 0;
    std::wstring exePath;
    std::wstring aumid;
    std::wstring key;
    std::wstring altKey;
    std::wstring title;
};

std::wstring ExeKeyForPath(const std::wstring& exePath) {
    return L"exe:" + ToLower(FileNameOf(exePath));
}

std::wstring AumidKey(const std::wstring& aumid) {
    return L"aumid:" + ToLower(aumid);
}

size_t FindNoCase(const std::wstring& haystack, const std::wstring& needle) {
    return ToLower(haystack).find(ToLower(needle));
}

std::wstring TrimQuotes(std::wstring value) {
    value = Trim(value);
    while (value.size() >= 2 && value.front() == L'"' && value.back() == L'"') {
        value = value.substr(1, value.size() - 2);
    }
    return value;
}

// Extracts "shell:AppsFolder\<AUMID>" from a path/arguments string.
std::wstring ExtractAppsFolderAumid(const std::wstring& text) {
    static const std::wstring kMarker = L"shell:AppsFolder\\";
    size_t pos = FindNoCase(text, kMarker);
    if (pos == std::wstring::npos) {
        return std::wstring();
    }
    std::wstring rest = text.substr(pos + kMarker.size());
    // An AUMID has no spaces and ends at the first whitespace/quote.
    size_t end = rest.find_first_of(L" \t\"");
    if (end != std::wstring::npos) {
        rest = rest.substr(0, end);
    }
    return rest;
}

bool ResolveShortcut(const std::wstring& lnkPath, std::wstring& target,
                     std::wstring& args, std::wstring& aumid) {
    target.clear();
    args.clear();
    aumid.clear();

    bool loaded = false;
    IShellLinkW* link = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr,
                                   CLSCTX_INPROC_SERVER, IID_IShellLinkW,
                                   reinterpret_cast<void**>(&link))) &&
        link) {
        IPersistFile* file = nullptr;
        if (SUCCEEDED(link->QueryInterface(IID_IPersistFile,
                                           reinterpret_cast<void**>(&file))) &&
            file) {
            if (SUCCEEDED(file->Load(lnkPath.c_str(), STGM_READ))) {
                wchar_t buffer[2048] = {};
                if (SUCCEEDED(link->GetPath(buffer, 2048, nullptr, 0))) {
                    target = buffer;
                }
                buffer[0] = L'\0';
                if (SUCCEEDED(link->GetArguments(buffer, 2048))) {
                    args = buffer;
                }
                loaded = true;
            }
            file->Release();
        }
        link->Release();
    }

    // Packaged-app shortcuts carry their AUMID as a property and/or as
    // "shell:AppsFolder\<AUMID>" in the target or arguments.
    IPropertyStore* store = nullptr;
    if (SUCCEEDED(SHGetPropertyStoreFromParsingName(
            lnkPath.c_str(), nullptr, GPS_BESTEFFORT, IID_IPropertyStore,
            reinterpret_cast<void**>(&store))) &&
        store) {
        PROPVARIANT value;
        PropVariantInit(&value);
        if (SUCCEEDED(store->GetValue(PKEY_AppUserModel_ID, &value)) &&
            value.vt == VT_LPWSTR && value.pwszVal &&
            value.pwszVal[0] != L'\0') {
            aumid = value.pwszVal;
        }
        PropVariantClear(&value);
        store->Release();
    }
    if (aumid.empty()) {
        aumid = ExtractAppsFolderAumid(args);
    }
    if (aumid.empty()) {
        aumid = ExtractAppsFolderAumid(target);
    }

    // A shortcut that only points at "explorer.exe shell:AppsFolder\..." is a
    // packaged app; launching it through the activation manager is cleaner.
    if (!aumid.empty() &&
        ExtractAppsFolderAumid(args).empty() == false) {
        args.clear();
    }
    return loaded;
}

bool ParseShortcutApp(const std::wstring& lnkPath, DockApp& app) {
    std::wstring target;
    std::wstring args;
    std::wstring aumid;
    if (!ResolveShortcut(lnkPath, target, args, aumid)) {
        return false;
    }
    app = DockApp{};
    app.pinned = true;
    app.name = StemOf(lnkPath);
    app.launchTarget = lnkPath;
    app.aumid = aumid;
    app.iconSource = L"lnk:" + ToLower(lnkPath);
    if (!aumid.empty()) {
        app.key = AumidKey(aumid);
        if (!target.empty() && FindNoCase(target, L".exe") != std::wstring::npos) {
            app.altKeys.push_back(ExeKeyForPath(target));
        } else if (_wcsicmp(aumid.c_str(), L"Microsoft.Windows.Explorer") == 0) {
            app.altKeys.push_back(L"exe:explorer.exe");
        }
    } else if (!target.empty()) {
        app.key = ExeKeyForPath(target);
        app.arguments = args;
    } else {
        // Broken or unusual shortcut: still launchable via ShellExecute.
        app.key = L"lnk:" + ToLower(FileNameOf(lnkPath));
    }
    return true;
}

DockApp MakeExeApp(const std::wstring& path, bool pinned) {
    DockApp app;
    app.pinned = pinned;
    std::wstring resolved = path;
    wchar_t found[MAX_PATH];
    if (resolved.find(L'\\') == std::wstring::npos &&
        resolved.find(L'/') == std::wstring::npos) {
        const wchar_t* extension =
            resolved.find(L'.') == std::wstring::npos ? L".exe" : nullptr;
        DWORD n = SearchPathW(nullptr, resolved.c_str(), extension, MAX_PATH,
                              found, nullptr);
        if (n > 0 && n < MAX_PATH) {
            resolved = found;
        }
    }
    app.launchTarget = resolved;
    app.name = DisplayNameForExe(resolved);
    if (app.name.empty()) {
        app.name = StemOf(resolved);
    }
    app.key = ExeKeyForPath(resolved);
    app.iconSource = L"exe:" + ToLower(resolved);
    return app;
}

std::wstring PinFolderPath() {
    return GetEnvString(L"APPDATA") +
           L"\\Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar";
}

// Builds a signature of everything that influences the pinned app list.
std::wstring ComputePinnedSignature(const std::wstring& extraPinned) {
    std::wstring signature = extraPinned;
    signature += L"\n";
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileW((PinFolderPath() + L"\\*.lnk").c_str(), &data);
    if (find != INVALID_HANDLE_VALUE) {
        std::vector<std::wstring> entries;
        do {
            entries.push_back(
                FormatString(L"%s|%u|%08X%08X", data.cFileName,
                             data.nFileSizeLow, data.ftLastWriteTime.dwHighDateTime,
                             data.ftLastWriteTime.dwLowDateTime));
        } while (FindNextFileW(find, &data));
        FindClose(find);
        std::sort(entries.begin(), entries.end());
        for (const auto& entry : entries) {
            signature += entry;
            signature += L"\n";
        }
    }
    return signature;
}

std::wstring QueryExePath(DWORD pid) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return std::wstring();
    }
    wchar_t buffer[1024];
    DWORD size = 1024;
    std::wstring result;
    if (QueryFullProcessImageNameW(process, 0, buffer, &size)) {
        result.assign(buffer, size);
    }
    CloseHandle(process);
    return result;
}

std::wstring QueryAumid(DWORD pid) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return std::wstring();
    }
    UINT32 length = 0;
    std::wstring result;
    LONG rc = GetApplicationUserModelId(process, &length, nullptr);
    if (rc == ERROR_INSUFFICIENT_BUFFER && length > 0) {
        std::wstring buffer(length, L'\0');
        rc = GetApplicationUserModelId(process, &length, buffer.data());
        if (rc == ERROR_SUCCESS) {
            size_t nul = buffer.find(L'\0');
            if (nul != std::wstring::npos) {
                buffer.resize(nul);
            }
            result = buffer;
        }
    }
    CloseHandle(process);
    return result;
}

// Shell windows (notably File Explorer) carry their AppUserModelID as a
// window property even when the process itself has none.
// SHGetPropertyStoreForWindow is resolved dynamically: the import library
// bundled with Windhawk's mingw toolchain produces a bad static import for it
// (STATUS_ENTRYPOINT_NOT_FOUND at process start).
std::wstring QueryWindowAumid(HWND hwnd) {
    using SHGetPropertyStoreForWindowFn = HRESULT(WINAPI*)(HWND, REFIID, void**);
    static const SHGetPropertyStoreForWindowFn fn = [] {
        HMODULE shell = GetModuleHandleW(L"shell32.dll");
        return shell ? reinterpret_cast<SHGetPropertyStoreForWindowFn>(
                           GetProcAddress(shell, "SHGetPropertyStoreForWindow"))
                     : nullptr;
    }();
    if (!fn) {
        return std::wstring();
    }
    IPropertyStore* store = nullptr;
    if (FAILED(fn(hwnd, IID_IPropertyStore, reinterpret_cast<void**>(&store))) ||
        !store) {
        return std::wstring();
    }
    std::wstring result;
    PROPVARIANT value;
    PropVariantInit(&value);
    if (SUCCEEDED(store->GetValue(PKEY_AppUserModel_ID, &value)) &&
        value.vt == VT_LPWSTR && value.pwszVal && value.pwszVal[0] != L'\0') {
        result = value.pwszVal;
    }
    PropVariantClear(&value);
    store->Release();
    return result;
}

struct ChildSearch {
    DWORD pid = 0;
};

BOOL CALLBACK FindCoreWindowProc(HWND child, LPARAM lParam) {
    wchar_t cls[128];
    if (GetClassNameW(child, cls, 128) &&
        _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        auto* search = reinterpret_cast<ChildSearch*>(lParam);
        DWORD pid = 0;
        GetWindowThreadProcessId(child, &pid);
        if (pid != 0) {
            search->pid = pid;
            return FALSE;
        }
    }
    return TRUE;
}

bool IsSkippedClass(const wchar_t* cls) {
    static const wchar_t* const kSkipped[] = {
        L"Progman",
        L"WorkerW",
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"Windows.UI.Core.CoreWindow",
        L"ApplicationManager_ImmersiveShellWindow",
        L"MultitaskingViewFrame",
        L"ForegroundStaging",
        L"Xaml_WindowedPopupClass",
        L"#32768",
        L"tooltips_class32",
        L"FloatingMinimalDock",
        L"FloatingMinimalDockBackdrop",
    };
    for (const wchar_t* skip : kSkipped) {
        if (_wcsicmp(cls, skip) == 0) {
            return true;
        }
    }
    return false;
}

struct EnumContext {
    DWORD ownPid = 0;
    HWND ownWindow = nullptr;
    std::vector<RunningWindow> windows;
};

BOOL CALLBACK EnumRunningWindowProc(HWND hwnd, LPARAM lParam) {
    auto& ctx = *reinterpret_cast<EnumContext*>(lParam);
    if (hwnd == ctx.ownWindow) {
        return TRUE;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0 || pid == ctx.ownPid) {
        return TRUE;
    }
    if (!IsWindowVisible(hwnd)) {
        return TRUE;
    }
    if (GetWindow(hwnd, GW_OWNER) != nullptr) {
        return TRUE;
    }
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_TOOLWINDOW) {
        return TRUE;
    }
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if (!(style & WS_SYSMENU) && !(exStyle & WS_EX_APPWINDOW)) {
        return TRUE;
    }
    wchar_t cls[128] = {};
    if (GetClassNameW(hwnd, cls, 128) == 0 || IsSkippedClass(cls)) {
        return TRUE;
    }
    // Windows 10 keeps suspended UWP apps (and some hidden shell windows) as
    // cloaked top-level windows.
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked != 0) {
        return TRUE;
    }
    int titleLength = GetWindowTextLengthW(hwnd);
    if (titleLength <= 0) {
        return TRUE;
    }

    RunningWindow entry;
    entry.hwnd = hwnd;
    entry.pid = pid;
    entry.exePath = QueryExePath(pid);
    entry.aumid = QueryWindowAumid(hwnd);
    if (entry.aumid.empty()) {
        entry.aumid = QueryAumid(pid);
    }

    // UWP apps run inside ApplicationFrameWindow frames owned by
    // ApplicationFrameHost.exe. The real app process (and its AUMID) is the
    // process that owns the CoreWindow child of that frame.
    if (entry.aumid.empty() &&
        _wcsicmp(FileNameOf(entry.exePath).c_str(),
                 L"ApplicationFrameHost.exe") == 0) {
        ChildSearch search;
        EnumChildWindows(hwnd, FindCoreWindowProc,
                         reinterpret_cast<LPARAM>(&search));
        if (search.pid != 0 && search.pid != pid) {
            std::wstring realExe = QueryExePath(search.pid);
            std::wstring realAumid = QueryAumid(search.pid);
            if (!realExe.empty()) {
                entry.exePath = realExe;
                entry.pid = search.pid;
            }
            if (!realAumid.empty()) {
                entry.aumid = realAumid;
            } else if (entry.aumid.empty()) {
                // The frame may itself expose the packaged identity.
                std::wstring frameAumid = QueryWindowAumid(hwnd);
                if (!frameAumid.empty()) {
                    entry.aumid = frameAumid;
                }
            }
        }
    }

    if (entry.exePath.empty() && entry.aumid.empty()) {
        return TRUE;
    }
    if (!entry.aumid.empty()) {
        entry.key = AumidKey(entry.aumid);
        if (!entry.exePath.empty()) {
            entry.altKey = ExeKeyForPath(entry.exePath);
        }
    } else {
        entry.key = ExeKeyForPath(entry.exePath);
    }

    wchar_t title[512];
    int copied = GetWindowTextW(hwnd, title, 512);
    if (copied <= 0) {
        return TRUE;
    }
    entry.title.assign(title, copied);
    ctx.windows.push_back(std::move(entry));
    return TRUE;
}

std::vector<RunningWindow> EnumerateRunningWindows(HWND ownWindow,
                                                   DWORD ownPid) {
    EnumContext ctx;
    ctx.ownPid = ownPid;
    ctx.ownWindow = ownWindow;
    EnumWindows(EnumRunningWindowProc, reinterpret_cast<LPARAM>(&ctx));
    return std::move(ctx.windows);
}

}  // namespace

std::wstring DisplayNameForExe(const std::wstring& exePath) {
    if (exePath.empty()) {
        return std::wstring();
    }
    SHFILEINFOW info{};
    if (SHGetFileInfoW(exePath.c_str(), 0, &info, sizeof(info),
                       SHGFI_DISPLAYNAME) &&
        info.szDisplayName[0] != L'\0') {
        return info.szDisplayName;
    }
    return std::wstring();
}

void CloseAppWindows(const std::vector<HWND>& windows) {
    for (HWND hwnd : windows) {
        if (IsWindow(hwnd)) {
            PostMessageW(hwnd, WM_CLOSE, 0, 0);
        }
    }
}

bool LaunchApp(const DockApp& app) {
    if (!app.aumid.empty()) {
        IApplicationActivationManager* manager = nullptr;
        if (SUCCEEDED(CoCreateInstance(
                CLSID_ApplicationActivationManager, nullptr,
                CLSCTX_LOCAL_SERVER, IID_IApplicationActivationManager,
                reinterpret_cast<void**>(&manager))) &&
            manager) {
            DWORD pid = 0;
            HRESULT hr = manager->ActivateApplication(
                app.aumid.c_str(),
                app.arguments.empty() ? nullptr : app.arguments.c_str(),
                AO_NONE, &pid);
            manager->Release();
            if (SUCCEEDED(hr)) {
                return true;
            }
            Log(L"ActivateApplication failed (0x%08X) for %s", hr,
                app.aumid.c_str());
        }
    }

    std::wstring target = app.launchTarget;
    if (target.empty() && !app.aumid.empty()) {
        target = L"shell:AppsFolder\\" + app.aumid;
    }
    if (target.empty()) {
        Log(L"LaunchApp: nothing to launch for %s", app.name.c_str());
        return false;
    }

    SHELLEXECUTEINFOW info{};
    info.cbSize = sizeof(info);
    info.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_FLAG_NO_UI;
    info.lpVerb = L"open";
    info.lpFile = target.c_str();
    info.lpParameters = app.arguments.empty() ? nullptr : app.arguments.c_str();
    info.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&info)) {
        Log(L"ShellExecuteEx failed (%lu) for %s", GetLastError(),
            target.c_str());
        return false;
    }
    if (info.hProcess) {
        CloseHandle(info.hProcess);
    }
    return true;
}

void ActivateWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return;
    }
    if (IsIconic(hwnd)) {
        ShowWindow(hwnd, SW_RESTORE);
    }
    HWND foreground = GetForegroundWindow();
    if (foreground == hwnd) {
        BringWindowToTop(hwnd);
        return;
    }

    // Our dock never takes the foreground, so Windows may refuse
    // SetForegroundWindow. Attach to the foreground thread and, if needed, tap
    // Alt to lift the foreground lock, then fall back to SwitchToThisWindow.
    DWORD foregroundThread =
        foreground ? GetWindowThreadProcessId(foreground, nullptr) : 0;
    DWORD currentThread = GetCurrentThreadId();
    bool attached = false;
    if (foregroundThread != 0 && foregroundThread != currentThread) {
        attached =
            AttachThreadInput(currentThread, foregroundThread, TRUE) != FALSE;
    }
    SetForegroundWindow(hwnd);
    BringWindowToTop(hwnd);
    if (attached) {
        AttachThreadInput(currentThread, foregroundThread, FALSE);
    }

    if (GetForegroundWindow() != hwnd) {
        INPUT inputs[2] = {};
        inputs[0].type = INPUT_KEYBOARD;
        inputs[0].ki.wVk = VK_MENU;
        inputs[1] = inputs[0];
        inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
        SendInput(2, inputs, sizeof(INPUT));
        SetForegroundWindow(hwnd);
    }
    if (GetForegroundWindow() != hwnd) {
        SwitchToThisWindow(hwnd, TRUE);
    }
    if (IsIconic(hwnd)) {
        ShowWindow(hwnd, SW_RESTORE);
    }
}

AppCatalog::AppCatalog() = default;
AppCatalog::~AppCatalog() = default;

void AppCatalog::InvalidatePinned() {
    m_pinnedValid = false;
    m_pinnedSignature.clear();
}

void AppCatalog::Clear() {
    m_apps.clear();
    m_pinned.clear();
    m_unpinnedOrder.clear();
    m_iconCache.clear();
    m_pinnedValid = false;
    m_pinnedSignature.clear();
}

std::shared_ptr<Bitmap> AppCatalog::CachedIcon(
    const std::wstring& cacheKey,
    const std::function<std::shared_ptr<Bitmap>()>& loader) {
    auto it = m_iconCache.find(cacheKey);
    if (it != m_iconCache.end()) {
        return it->second;
    }
    std::shared_ptr<Bitmap> icon = loader();
    if (icon) {
        m_iconCache.emplace(cacheKey, icon);
    }
    return icon;
}

bool AppCatalog::EnsurePinned(const DockSettings& settings) {
    std::wstring signature = ComputePinnedSignature(settings.extraPinnedApps);
    if (m_pinnedValid && signature == m_pinnedSignature) {
        return false;
    }
    m_pinnedSignature = signature;
    m_pinnedValid = true;

    m_pinned.clear();

    // 1. Taskbar pinned shortcuts, in a stable (name-sorted) order.
    std::vector<std::wstring> pinFiles;
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileW((PinFolderPath() + L"\\*.lnk").c_str(), &data);
    if (find != INVALID_HANDLE_VALUE) {
        do {
            pinFiles.push_back(PinFolderPath() + L"\\" + data.cFileName);
        } while (FindNextFileW(find, &data));
        FindClose(find);
    }
    std::sort(pinFiles.begin(), pinFiles.end(),
              [](const std::wstring& a, const std::wstring& b) {
                  return _wcsicmp(a.c_str(), b.c_str()) < 0;
              });
    for (const std::wstring& lnk : pinFiles) {
        DockApp app;
        if (ParseShortcutApp(lnk, app)) {
            m_pinned.push_back(std::move(app));
        }
    }

    // 2. Additional user pins from settings, separated by '|'.
    for (const std::wstring& raw : Split(settings.extraPinnedApps, L'|')) {
        std::wstring entry = Trim(raw);
        if (entry.empty()) {
            continue;
        }
        DockApp app;
        if (FindNoCase(entry, L".lnk") != std::wstring::npos &&
            FileExists(entry)) {
            if (ParseShortcutApp(entry, app)) {
                m_pinned.push_back(std::move(app));
            }
            continue;
        }
        if (FileExists(entry) || entry.find(L'\\') == std::wstring::npos) {
            m_pinned.push_back(MakeExeApp(entry, true));
        } else {
            // Unknown path: still show it and try to launch it.
            app.pinned = true;
            app.launchTarget = entry;
            app.name = StemOf(entry);
            app.key = L"extra:" + ToLower(entry);
            app.iconSource = L"extra:" + ToLower(entry);
            m_pinned.push_back(std::move(app));
        }
    }

    // Attach icons (cached across refreshes).
    for (DockApp& app : m_pinned) {
        app.icon = CachedIcon(app.iconSource, [&app]() {
            return LoadShellIcon(app.launchTarget);
        });
    }
    return true;
}

bool AppCatalog::Refresh(const DockSettings& settings, HWND ownWindow,
                         DWORD ownPid) {
    EnsurePinned(settings);

    std::vector<RunningWindow> running =
        EnumerateRunningWindows(ownWindow, ownPid);
    HWND foreground = GetForegroundWindow();
    HWND foregroundRoot =
        foreground ? GetAncestor(foreground, GA_ROOT) : nullptr;
    if (foregroundRoot == ownWindow) {
        foregroundRoot = nullptr;
    }

    const size_t pinnedCount = m_pinned.size();
    std::vector<DockApp> next = m_pinned;

    auto matches = [](const DockApp& app, const std::wstring& key) {
        if (key.empty()) {
            return false;
        }
        if (app.key == key) {
            return true;
        }
        for (const std::wstring& alt : app.altKeys) {
            if (alt == key) {
                return true;
            }
        }
        return false;
    };

    for (const RunningWindow& window : running) {
        int found = -1;
        for (size_t i = 0; i < next.size(); ++i) {
            if (matches(next[i], window.key) ||
                matches(next[i], window.altKey)) {
                found = static_cast<int>(i);
                break;
            }
        }
        if (found < 0) {
            // A running app that is not pinned: add it after the pinned apps.
            DockApp app;
            app.pinned = false;
            app.running = true;
            app.key = window.key.empty() ? window.altKey : window.key;
            app.altKeys.push_back(window.key);
            if (!window.altKey.empty()) {
                app.altKeys.push_back(window.altKey);
                if (app.key == window.altKey) {
                    app.altKeys.push_back(window.key);
                }
            }
            app.aumid = window.aumid;
            app.launchTarget = window.exePath;
            app.name = window.aumid.empty() ? DisplayNameForExe(window.exePath)
                                            : window.title;
            if (app.name.empty()) {
                app.name = window.title;
            }
            HWND frameHwnd = window.hwnd;
            std::wstring exePath = window.exePath;
            bool uwp = !window.aumid.empty();
            app.iconSource = std::wstring(uwp ? L"run-uwp:" : L"run:") + app.key;
            app.icon = CachedIcon(app.iconSource, [frameHwnd, exePath, uwp]() {
                std::shared_ptr<Bitmap> icon;
                if (uwp) {
                    icon = LoadWindowIcon(frameHwnd);
                }
                if (!icon && !exePath.empty() &&
                    _wcsicmp(FileNameOf(exePath).c_str(),
                             L"ApplicationFrameHost.exe") != 0) {
                    icon = LoadShellIcon(exePath);
                }
                if (!icon && uwp) {
                    icon = LoadWindowIcon(frameHwnd);
                }
                return icon;
            });
            next.push_back(std::move(app));
            found = static_cast<int>(next.size()) - 1;
        }
        DockApp& app = next[found];
        app.running = true;
        app.windows.push_back(window.hwnd);
        if (window.hwnd == foregroundRoot) {
            app.active = true;
        }
        // A pinned entry that matched through an alternate key (for example a
        // packaged app launched from a plain shortcut) learns its AUMID here so
        // a later launch can use the activation manager.
        if (app.aumid.empty() && !window.aumid.empty() &&
            app.key == window.key) {
            app.aumid = window.aumid;
        }
    }

    // Keep the previous order of unpinned apps; append newly seen ones.
    if (next.size() > pinnedCount) {
        std::vector<DockApp> tail(next.begin() + pinnedCount, next.end());
        std::vector<DockApp> ordered;
        std::vector<bool> used(tail.size(), false);
        for (const std::wstring& key : m_unpinnedOrder) {
            for (size_t i = 0; i < tail.size(); ++i) {
                if (!used[i] && tail[i].key == key) {
                    ordered.push_back(std::move(tail[i]));
                    used[i] = true;
                    break;
                }
            }
        }
        for (size_t i = 0; i < tail.size(); ++i) {
            if (!used[i]) {
                ordered.push_back(std::move(tail[i]));
            }
        }
        next.resize(pinnedCount);
        for (DockApp& app : ordered) {
            next.push_back(std::move(app));
        }
    }
    m_unpinnedOrder.clear();
    for (size_t i = pinnedCount; i < next.size(); ++i) {
        m_unpinnedOrder.push_back(next[i].key);
    }

    bool changed = next.size() != m_apps.size();
    if (!changed) {
        for (size_t i = 0; i < next.size(); ++i) {
            const DockApp& a = m_apps[i];
            const DockApp& b = next[i];
            if (a.key != b.key || a.pinned != b.pinned ||
                a.running != b.running || a.active != b.active ||
                a.icon.get() != b.icon.get()) {
                changed = true;
                break;
            }
        }
    }
    m_apps = std::move(next);
    return changed;
}

}  // namespace fmd

// ---- src/dock_taskbar.cpp --------------------------------------------------

namespace fmd {
namespace {

struct TraySearch {
    std::vector<HWND> windows;
    HWND primary = nullptr;
};

BOOL CALLBACK EnumTrayProc(HWND hwnd, LPARAM lParam) {
    auto* search = reinterpret_cast<TraySearch*>(lParam);
    wchar_t cls[64];
    if (GetClassNameW(hwnd, cls, 64) == 0) {
        return TRUE;
    }
    if (_wcsicmp(cls, L"Shell_TrayWnd") == 0) {
        search->windows.push_back(hwnd);
        search->primary = hwnd;
    } else if (_wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
        search->windows.push_back(hwnd);
    }
    return TRUE;
}

TraySearch FindTrayWindows() {
    TraySearch search;
    EnumWindows(EnumTrayProc, reinterpret_cast<LPARAM>(&search));
    return search;
}

bool GetPrimaryMonitorRect(RECT& rect) {
    HMONITOR monitor = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    if (!monitor) {
        monitor = MonitorFromWindow(GetDesktopWindow(), MONITOR_DEFAULTTOPRIMARY);
    }
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (!monitor || !GetMonitorInfoW(monitor, &info)) {
        return false;
    }
    rect = info.rcMonitor;
    return true;
}

BOOL CALLBACK NotifyWorkAreaProc(HWND hwnd, LPARAM) {
    if (!IsWindowVisible(hwnd)) {
        return TRUE;
    }
    wchar_t cls[64] = {};
    if (GetClassNameW(hwnd, cls, 64) == 0) {
        return TRUE;
    }
    // Explorer's desktop WorkerW answers a work-area WM_SETTINGCHANGE by
    // resetting the work area to the rectangle based on the (hidden)
    // taskbar. Keep the shell out of this notification; the remaining
    // visible application windows still learn about the new work area.
    if (_wcsicmp(cls, L"WorkerW") == 0 || _wcsicmp(cls, L"Progman") == 0 ||
        _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
        _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
        return TRUE;
    }
    DWORD_PTR result = 0;
    SendMessageTimeoutW(hwnd, WM_SETTINGCHANGE, SPI_SETWORKAREA, 0,
                        SMTO_ABORTIFHUNG, 200, &result);
    return TRUE;
}

// Changes the work area without SPIF_SENDCHANGE (which broadcasts to
// Explorer's WorkerW and is immediately undone), then notifies the visible
// top-level windows directly.
void SetWorkArea(const RECT& area) {
    RECT rect = area;
    SystemParametersInfoW(SPI_SETWORKAREA, 0, &rect, 0);
    EnumWindows(NotifyWorkAreaProc, 0);
}

}  // namespace

void TaskbarController::RefreshFullPrimary() {
    RECT primary{};
    if (GetPrimaryMonitorRect(primary)) {
        m_fullPrimary = primary;
    } else {
        m_fullPrimary = RECT{0, 0, GetSystemMetrics(SM_CXSCREEN),
                             GetSystemMetrics(SM_CYSCREEN)};
    }
}

bool TaskbarController::ApplyHide() {
    if (!m_savedValid) {
        RECT workArea{};
        if (SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0)) {
            m_savedWorkArea = workArea;
            m_savedValid = true;
        }
    }
    RefreshFullPrimary();

    TraySearch trays = FindTrayWindows();
    for (HWND tray : trays.windows) {
        ShowWindow(tray, SW_HIDE);
    }
    SetWorkArea(m_fullPrimary);
    m_hidden = true;
    m_reapplyLogged = false;
    Log(L"Taskbar hidden (%zu taskbar window(s), work area %ld,%ld,%ld,%ld)",
        trays.windows.size(), m_savedWorkArea.left, m_savedWorkArea.top,
        m_savedWorkArea.right, m_savedWorkArea.bottom);
    return true;
}

void TaskbarController::Restore() {
    if (!m_hidden && !m_savedValid) {
        return;
    }
    TraySearch trays = FindTrayWindows();
    for (HWND tray : trays.windows) {
        ShowWindow(tray, SW_SHOW);
    }
    if (m_savedValid) {
        // Only put the saved rectangle back if it still belongs to the current
        // primary monitor. If the display layout changed while the taskbar was
        // hidden, showing the taskbar lets Explorer compute the new work area
        // instead of restoring out-of-date coordinates.
        RECT primary{};
        const bool havePrimary = GetPrimaryMonitorRect(primary);
        const bool fitsPrimary =
            !havePrimary ||
            (m_savedWorkArea.left >= primary.left &&
             m_savedWorkArea.top >= primary.top &&
             m_savedWorkArea.right <= primary.right &&
             m_savedWorkArea.bottom <= primary.bottom);
        if (fitsPrimary) {
            SetWorkArea(m_savedWorkArea);
        }
    }
    Log(L"Taskbar restored");
    m_hidden = false;
    m_savedValid = false;
    m_reapplyLogged = false;
}

void TaskbarController::ReapplyIfNeeded() {
    if (!m_hidden) {
        return;
    }
    // The primary monitor rectangle may have changed since hiding.
    RefreshFullPrimary();

    TraySearch trays = FindTrayWindows();
    bool changed = false;
    for (HWND tray : trays.windows) {
        if (IsWindowVisible(tray)) {
            ShowWindow(tray, SW_HIDE);
            changed = true;
        }
    }
    RECT workArea{};
    if (SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0) &&
        !EqualRect(&workArea, &m_fullPrimary)) {
        SetWorkArea(m_fullPrimary);
        changed = true;
    }
    if (changed) {
        // Log once per episode instead of on every timer tick: another
        // application bar may legitimately keep part of the work area.
        if (!m_reapplyLogged) {
            Log(L"Taskbar hide policy re-applied");
            m_reapplyLogged = true;
        }
    } else {
        m_reapplyLogged = false;
    }
}

void TaskbarController::OnTaskbarCreated() {
    if (m_hidden) {
        Log(L"Taskbar created broadcast received while hidden; re-hiding");
        m_reapplyLogged = false;
        ReapplyIfNeeded();
    }
}

}  // namespace fmd

// ---- src/dock_renderer.cpp -------------------------------------------------

#include <cmath>
#include <cstring>

namespace fmd {
namespace {

using namespace Gdiplus;

void AddRoundedRect(GraphicsPath& path, float x, float y, float w, float h,
                    float radius) {
    if (w <= 0.0f || h <= 0.0f) {
        return;
    }
    radius = std::min(radius, std::min(w, h) / 2.0f);
    if (radius < 0.5f) {
        path.AddRectangle(RectF(x, y, w, h));
        return;
    }
    const float d = radius * 2.0f;
    path.AddArc(x, y, d, d, 180.0f, 90.0f);
    path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

void FillRoundedRect(Graphics& g, const RectF& rect, float radius,
                     const Color& color) {
    GraphicsPath path;
    AddRoundedRect(path, rect.X, rect.Y, rect.Width, rect.Height, radius);
    SolidBrush brush(color);
    g.FillPath(&brush, &path);
}

bool InsideRoundedRect(const RECT& rect, float radius, float px, float py) {
    if (px < rect.left || px > rect.right || py < rect.top ||
        py > rect.bottom) {
        return false;
    }
    const float left = static_cast<float>(rect.left);
    const float top = static_cast<float>(rect.top);
    const float right = static_cast<float>(rect.right);
    const float bottom = static_cast<float>(rect.bottom);
    float cx = px;
    float cy = py;
    if (px < left + radius) {
        cx = left + radius;
    } else if (px > right - radius) {
        cx = right - radius;
    }
    if (py < top + radius) {
        cy = top + radius;
    } else if (py > bottom - radius) {
        cy = bottom - radius;
    }
    const float dx = px - cx;
    const float dy = py - cy;
    return dx * dx + dy * dy <= radius * radius;
}

void BoxBlurPass(std::vector<float>& data, std::vector<float>& temp, int w,
                 int h, int radius) {
    const float norm = 1.0f / static_cast<float>(2 * radius + 1);
    // Horizontal pass: data -> temp.
    for (int y = 0; y < h; ++y) {
        const float* row = data.data() + static_cast<size_t>(y) * w;
        float* out = temp.data() + static_cast<size_t>(y) * w;
        float sum = 0.0f;
        for (int x = -radius; x <= radius; ++x) {
            if (x >= 0 && x < w) {
                sum += row[x];
            }
        }
        for (int x = 0; x < w; ++x) {
            out[x] = sum * norm;
            const int add = x + radius + 1;
            const int sub = x - radius;
            if (add < w) {
                sum += row[add];
            }
            if (sub >= 0) {
                sum -= row[sub];
            }
        }
    }
    // Vertical pass: temp -> data.
    for (int x = 0; x < w; ++x) {
        float sum = 0.0f;
        for (int y = -radius; y <= radius; ++y) {
            if (y >= 0 && y < h) {
                sum += temp[static_cast<size_t>(y) * w + x];
            }
        }
        for (int y = 0; y < h; ++y) {
            data[static_cast<size_t>(y) * w + x] = sum * norm;
            const int add = y + radius + 1;
            const int sub = y - radius;
            if (add < h) {
                sum += temp[static_cast<size_t>(add) * w + x];
            }
            if (sub >= 0) {
                sum -= temp[static_cast<size_t>(sub) * w + x];
            }
        }
    }
}

void DrawWindowsLogo(Graphics& g, const RECT& iconRect, float alpha) {
    const float size = (iconRect.right - iconRect.left) * 0.50f;
    const float cx = (iconRect.left + iconRect.right) * 0.5f;
    const float cy = (iconRect.top + iconRect.bottom) * 0.5f;
    const float gap = std::max(1.5f, size * 0.11f);
    const float pane = (size - gap) * 0.5f;
    const float x0 = cx - size * 0.5f;
    const float y0 = cy - size * 0.5f;
    const float radius = std::max(1.0f, pane * 0.22f);
    const Color paneColor(static_cast<BYTE>(ClampInt(static_cast<int>(alpha), 0, 255)),
                          255, 255, 255);
    FillRoundedRect(g, RectF(x0, y0, pane, pane), radius, paneColor);
    FillRoundedRect(g, RectF(x0 + pane + gap, y0, pane, pane), radius,
                    paneColor);
    FillRoundedRect(g, RectF(x0, y0 + pane + gap, pane, pane), radius,
                    paneColor);
    FillRoundedRect(g,
                    RectF(x0 + pane + gap, y0 + pane + gap, pane, pane),
                    radius, paneColor);
}

}  // namespace

DockRenderer::DockRenderer() = default;

DockRenderer::~DockRenderer() {
    Shutdown();
}

bool DockRenderer::Init() {
    if (m_gdiplusReady) {
        return true;
    }
    GdiplusStartupInput input;
    if (GdiplusStartup(&m_token, &input, nullptr) != Ok) {
        return false;
    }
    m_gdiplusReady = true;
    return true;
}

void DockRenderer::ReleaseSurface() {
    if (m_memDC && m_oldBitmap) {
        SelectObject(m_memDC, m_oldBitmap);
        m_oldBitmap = nullptr;
    }
    if (m_bitmap) {
        DeleteObject(m_bitmap);
        m_bitmap = nullptr;
    }
    if (m_memDC) {
        DeleteDC(m_memDC);
        m_memDC = nullptr;
    }
    m_bits = nullptr;
    m_frame.reset();
    m_width = 0;
    m_height = 0;
    m_shadow.clear();
    m_shadowValid = false;
}

void DockRenderer::Shutdown() {
    ReleaseSurface();
    if (m_gdiplusReady) {
        GdiplusShutdown(m_token);
        m_gdiplusReady = false;
        m_token = 0;
    }
}

bool DockRenderer::EnsureSurface(int width, int height) {
    if (width <= 0 || height <= 0) {
        return false;
    }
    if (m_frame && m_width == width && m_height == height) {
        return true;
    }
    ReleaseSurface();

    m_frame = std::make_unique<Bitmap>(width, height, PixelFormat32bppARGB);
    if (!m_frame || m_frame->GetLastStatus() != Ok) {
        ReleaseSurface();
        return false;
    }

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;  // top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    m_memDC = CreateCompatibleDC(nullptr);
    if (!m_memDC) {
        ReleaseSurface();
        return false;
    }
    void* bits = nullptr;
    m_bitmap = CreateDIBSection(m_memDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!m_bitmap || !bits) {
        ReleaseSurface();
        return false;
    }
    m_bits = bits;
    m_oldBitmap = SelectObject(m_memDC, m_bitmap);
    m_width = width;
    m_height = height;
    return true;
}

void DockRenderer::EnsureShadow(const RenderState& state, int width,
                                int height) {
    const DockLayout& layout = state.layout;
    const float scale = layout.scale > 0.0f ? layout.scale : 1.0f;
    const int blurRadius = std::max(3, static_cast<int>(std::lround(7.0f * scale)));
    const int offsetY = static_cast<int>(std::lround(4.0f * scale));
    const int capH = layout.capsuleLocal.bottom - layout.capsuleLocal.top;
    const int capW = layout.capsuleLocal.right - layout.capsuleLocal.left;
    const int radius = ClampInt(
        static_cast<int>(std::lround(state.settings.cornerRadius * scale)), 0,
        std::min(capW, capH) / 2);
    const bool enabled = state.settings.shadow != 0;

    if (m_shadowValid && m_shadowBlur == blurRadius &&
        m_shadowOffsetY == offsetY && m_shadowRadius == radius &&
        m_shadowEnabled == enabled &&
        EqualRect(&m_shadowCapsule, &layout.capsuleLocal) &&
        static_cast<int>(m_shadow.size()) == width * height * 4) {
        return;
    }

    m_shadow.assign(static_cast<size_t>(width) * height * 4, 0);
    m_shadowValid = true;
    m_shadowBlur = blurRadius;
    m_shadowOffsetY = offsetY;
    m_shadowRadius = radius;
    m_shadowEnabled = enabled;
    m_shadowCapsule = layout.capsuleLocal;

    if (!enabled) {
        return;
    }

    RECT blurred = layout.capsuleLocal;
    blurred.top += offsetY;
    blurred.bottom += offsetY;
    // Slightly tightens the shadow so it stays close to the capsule.
    blurred.left += 1;
    blurred.right -= 1;

    std::vector<float> mask(static_cast<size_t>(width) * height, 0.0f);
    for (int y = 0; y < height; ++y) {
        const float py = static_cast<float>(y) + 0.5f;
        if (py < blurred.top || py > blurred.bottom) {
            continue;
        }
        float* row = mask.data() + static_cast<size_t>(y) * width;
        for (int x = 0; x < width; ++x) {
            const float px = static_cast<float>(x) + 0.5f;
            if (px < blurred.left || px > blurred.right) {
                continue;
            }
            if (InsideRoundedRect(blurred, static_cast<float>(radius), px, py)) {
                row[x] = 1.0f;
            }
        }
    }

    std::vector<float> temp(static_cast<size_t>(width) * height, 0.0f);
    for (int pass = 0; pass < 3; ++pass) {
        BoxBlurPass(mask, temp, width, height, blurRadius);
    }

    const float strength = 0.46f;
    for (size_t i = 0; i < mask.size(); ++i) {
        int a = static_cast<int>(mask[i] * strength * 255.0f + 0.5f);
        a = ClampInt(a, 0, 255);
        m_shadow[i * 4 + 0] = 0;
        m_shadow[i * 4 + 1] = 0;
        m_shadow[i * 4 + 2] = 0;
        m_shadow[i * 4 + 3] = static_cast<uint8_t>(a);
    }
}

bool DockRenderer::Render(HWND hwnd, const RenderState& state) {
    if (!m_gdiplusReady || !hwnd) {
        return false;
    }
    const DockLayout& layout = state.layout;
    const int width = layout.windowRect.right - layout.windowRect.left;
    const int height = layout.windowRect.bottom - layout.windowRect.top;
    if (!EnsureSurface(width, height)) {
        return false;
    }
    EnsureShadow(state, width, height);

    // Start from the cached shadow layer.
    {
        BitmapData data{};
        Rect lockRect(0, 0, width, height);
        if (m_frame->LockBits(&lockRect, ImageLockModeWrite,
                              PixelFormat32bppARGB, &data) != Ok) {
            return false;
        }
        const size_t rowBytes = static_cast<size_t>(width) * 4;
        for (int y = 0; y < height; ++y) {
            std::memcpy(static_cast<uint8_t*>(data.Scan0) +
                            static_cast<size_t>(y) * data.Stride,
                        m_shadow.data() + static_cast<size_t>(y) * rowBytes,
                        rowBytes);
        }
        m_frame->UnlockBits(&data);
    }

    {
        Graphics g(m_frame.get());
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetCompositingQuality(CompositingQualityHighQuality);
        g.SetTextRenderingHint(TextRenderingHintAntiAlias);

        const float scale = layout.scale > 0.0f ? layout.scale : 1.0f;
        const float capX = static_cast<float>(layout.capsuleLocal.left);
        const float capY = static_cast<float>(layout.capsuleLocal.top);
        const float capW = static_cast<float>(layout.capsuleLocal.right -
                                             layout.capsuleLocal.left);
        const float capH = static_cast<float>(layout.capsuleLocal.bottom -
                                             layout.capsuleLocal.top);
        const float radius = static_cast<float>(
            ClampInt(static_cast<int>(std::lround(state.settings.cornerRadius *
                                                  scale)),
                     0, static_cast<int>(std::min(capW, capH) / 2.0f)));

        // Capsule fill (vertical charcoal gradient).
        int alpha = static_cast<int>(std::lround(
            ClampInt(state.settings.opacity, 0, 100) / 100.0f * 255.0f));
        if (alpha > 0) {
            GraphicsPath capsule;
            AddRoundedRect(capsule, capX, capY, capW, capH, radius);
            const Color top(static_cast<BYTE>(alpha), 38, 38, 45);
            const Color bottom(static_cast<BYTE>(alpha), 17, 17, 21);
            LinearGradientBrush brush(PointF(capX, capY),
                                      PointF(capX, capY + capH), top, bottom);
            g.FillPath(&brush, &capsule);
        }

        // Hover / pressed highlights behind icons.
        const float hoverRadius = static_cast<float>(layout.hoverRadius);
        const float pad = static_cast<float>(layout.itemPad);
        auto drawHighlight = [&](const RECT& item, bool hovered,
                                 bool pressed) {
            if (!hovered && !pressed) {
                return;
            }
            const RectF rect(static_cast<float>(item.left) - pad,
                             static_cast<float>(item.top) - pad,
                             static_cast<float>(item.right - item.left) +
                                 2.0f * pad,
                             static_cast<float>(item.bottom - item.top) +
                                 2.0f * pad);
            const BYTE fill = pressed ? 66 : 34;
            FillRoundedRect(g, rect, hoverRadius, Color(fill, 255, 255, 255));
        };

        if (state.settings.showStartButton) {
            drawHighlight(layout.startRect, state.hoverStart,
                          state.pressedStart);
        }
        for (size_t i = 0; i < layout.appRects.size(); ++i) {
            drawHighlight(layout.appRects[i],
                          state.hoverApp == static_cast<int>(i),
                          state.pressedApp == static_cast<int>(i));
        }

        // Separator line.
        if (layout.separatorLocal.left < layout.separatorLocal.right &&
            layout.separatorLocal.top < layout.separatorLocal.bottom) {
            SolidBrush separator(Color(48, 255, 255, 255));
            const Rect sep(layout.separatorLocal.left,
                           layout.separatorLocal.top,
                           layout.separatorLocal.right -
                               layout.separatorLocal.left,
                           layout.separatorLocal.bottom -
                               layout.separatorLocal.top);
            g.FillRectangle(&separator, sep);
        }

        // Icons.
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.SetPixelOffsetMode(PixelOffsetModeHighQuality);
        g.SetCompositingQuality(CompositingQualityHighQuality);
        const size_t appCount = std::min(layout.appRects.size(),
                                         state.apps.size());
        for (size_t i = 0; i < layout.appRects.size(); ++i) {
            const RECT& target = layout.appRects[i];
            Bitmap* icon =
                i < state.apps.size() ? state.apps[i].icon : nullptr;
            const RectF dest(static_cast<float>(target.left),
                             static_cast<float>(target.top),
                             static_cast<float>(target.right - target.left),
                             static_cast<float>(target.bottom - target.top));
            if (icon && icon->GetWidth() > 0 && icon->GetHeight() > 0) {
                g.DrawImage(icon, dest, 0.0f, 0.0f,
                            static_cast<REAL>(icon->GetWidth()),
                            static_cast<REAL>(icon->GetHeight()), UnitPixel);
            } else {
                // Placeholder tile for apps whose icon is unavailable.
                const float inset = dest.Width * 0.16f;
                FillRoundedRect(g, RectF(dest.X + inset, dest.Y + inset,
                                         dest.Width - 2.0f * inset,
                                         dest.Height - 2.0f * inset),
                                dest.Width * 0.2f, Color(70, 255, 255, 255));
            }
        }
        (void)appCount;
        g.SetPixelOffsetMode(PixelOffsetModeDefault);

        // Start button logo (drawn as vector so it stays crisp at any DPI).
        if (state.settings.showStartButton) {
            DrawWindowsLogo(g, layout.startRect,
                            state.pressedStart ? 255.0f : 238.0f);
        }

        // Running indicators on top of everything else.
        const float cy = static_cast<float>(layout.capsuleLocal.top +
                                            layout.dotCenterY);
        const float dotH = static_cast<float>(layout.dotSize);
        const float pillW = static_cast<float>(layout.dotPillW);
        for (size_t i = 0; i < layout.appRects.size() &&
                           i < state.apps.size();
             ++i) {
            const AppVisual& app = state.apps[i];
            if (!app.running) {
                continue;
            }
            const float cx = (layout.appRects[i].left +
                              layout.appRects[i].right) * 0.5f;
            if (app.active) {
                const float w = std::max(pillW, dotH);
                FillRoundedRect(g, RectF(cx - w * 0.5f, cy - dotH * 0.5f, w, dotH),
                                dotH * 0.5f, Color(242, 255, 255, 255));
            } else {
                SolidBrush dot(Color(158, 255, 255, 255));
                g.FillEllipse(&dot, cx - dotH * 0.5f, cy - dotH * 0.5f, dotH,
                              dotH);
            }
        }

        // Thin glass-like border around the capsule.
        {
            const float stroke = std::max(1.0f, scale);
            const float inset = stroke * 0.5f;
            GraphicsPath border;
            AddRoundedRect(border, capX + inset, capY + inset,
                           std::max(0.0f, capW - stroke),
                           std::max(0.0f, capH - stroke),
                           std::max(0.0f, radius - inset));
            Pen pen(Color(34, 255, 255, 255), stroke);
            g.DrawPath(&pen, &border);
        }
        g.Flush(FlushIntentionSync);
    }

    // Convert the non-premultiplied ARGB frame to premultiplied BGRA and copy
    // it into the DIB that UpdateLayeredWindow reads.
    {
        BitmapData data{};
        Rect lockRect(0, 0, width, height);
        if (m_frame->LockBits(&lockRect, ImageLockModeRead,
                              PixelFormat32bppARGB, &data) != Ok) {
            return false;
        }
        uint8_t* dst = static_cast<uint8_t*>(m_bits);
        for (int y = 0; y < height; ++y) {
            const uint8_t* src = static_cast<const uint8_t*>(data.Scan0) +
                                 static_cast<size_t>(y) * data.Stride;
            uint8_t* out = dst + static_cast<size_t>(y) * width * 4;
            for (int x = 0; x < width; ++x) {
                const uint32_t b = src[x * 4 + 0];
                const uint32_t g = src[x * 4 + 1];
                const uint32_t r = src[x * 4 + 2];
                const uint32_t a = src[x * 4 + 3];
                out[x * 4 + 0] = static_cast<uint8_t>((b * a + 127) / 255);
                out[x * 4 + 1] = static_cast<uint8_t>((g * a + 127) / 255);
                out[x * 4 + 2] = static_cast<uint8_t>((r * a + 127) / 255);
                out[x * 4 + 3] = static_cast<uint8_t>(a);
            }
        }
        m_frame->UnlockBits(&data);
    }

    POINT destination{layout.windowRect.left, layout.windowRect.top};
    SIZE size{width, height};
    POINT source{0, 0};
    BLENDFUNCTION blend{};
    blend.BlendOp = AC_SRC_OVER;
    blend.BlendFlags = 0;
    blend.SourceConstantAlpha = 255;
    blend.AlphaFormat = AC_SRC_ALPHA;
    if (!UpdateLayeredWindow(hwnd, nullptr, &destination, &size, m_memDC,
                             &source, 0, &blend, ULW_ALPHA)) {
        Log(L"UpdateLayeredWindow failed (%lu)", GetLastError());
        return false;
    }
    return true;
}

}  // namespace fmd

// ---- src/dock_window.cpp ---------------------------------------------------


#include <dwmapi.h>
#include <shellscalingapi.h>
#include <windowsx.h>

namespace fmd {
namespace {

constexpr wchar_t kDockClass[] = L"FloatingMinimalDock";
constexpr wchar_t kBackdropClass[] = L"FloatingMinimalDockBackdrop";
constexpr UINT_PTR kTimerRefresh = 1;
constexpr UINT kRefreshIntervalMs = 600;

// --- Undocumented Windows 10 acrylic accent -------------------------------
// SetWindowCompositionAttribute is not part of the public SDK. It is optional:
// when unavailable or rejected the dock falls back to its own translucent
// capsule and never depends on the backdrop window.
enum AccentState : DWORD {
    kAccentDisabled = 0,
    kAccentEnableGradient = 1,
    kAccentEnableTransparentGradient = 2,
    kAccentEnableBlurBehind = 3,
    kAccentEnableAcrylicBlurBehind = 4,
};

struct AccentPolicy {
    DWORD accentState;
    DWORD accentFlags;
    DWORD gradientColor;  // 0xAABBGGRR
    DWORD animationId;
};

struct WindowCompositionAttribData {
    DWORD attrib;
    PVOID data;
    SIZE_T size;
};

constexpr DWORD kWindowCompositionAttribAccentPolicy = 19;

using SetWindowCompositionAttributeFn =
    BOOL(WINAPI*)(HWND, WindowCompositionAttribData*);

struct MonitorSearch {
    int wanted = 0;
    int nonPrimarySeen = 0;
    HMONITOR primary = nullptr;
    HMONITOR first = nullptr;
    HMONITOR found = nullptr;
};

BOOL CALLBACK EnumMonitorProc(HMONITOR monitor, HDC, LPRECT, LPARAM lParam) {
    auto* search = reinterpret_cast<MonitorSearch*>(lParam);
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) {
        return TRUE;
    }
    if (!search->first) {
        search->first = monitor;
    }
    const bool primary = (info.dwFlags & MONITORINFOF_PRIMARY) != 0;
    if (primary) {
        if (!search->primary) {
            search->primary = monitor;
        }
    } else {
        ++search->nonPrimarySeen;
        if (search->wanted > 0 && search->nonPrimarySeen == search->wanted) {
            search->found = monitor;
        }
    }
    return TRUE;
}

struct FallbackSearch {
    HWND excludeA = nullptr;
    HWND excludeB = nullptr;
    HWND found = nullptr;
};

bool IsEligibleAppWindow(HWND hwnd, HWND excludeA, HWND excludeB) {
    if (!hwnd || hwnd == excludeA || hwnd == excludeB) {
        return false;
    }
    if (!IsWindowVisible(hwnd)) {
        return false;
    }
    if (GetWindow(hwnd, GW_OWNER) != nullptr) {
        return false;
    }
    const LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((exStyle & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) != 0) {
        return false;
    }
    if (GetWindowTextLengthW(hwnd) == 0) {
        return false;
    }
    wchar_t cls[64] = {};
    if (GetClassNameW(hwnd, cls, 64) == 0) {
        return false;
    }
    if (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0 ||
        _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
        _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
        _wcsicmp(cls, kDockClass) == 0 ||
        _wcsicmp(cls, kBackdropClass) == 0) {
        return false;
    }
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked != 0) {
        return false;
    }
    return true;
}

BOOL CALLBACK FallbackEnumProc(HWND hwnd, LPARAM lParam) {
    auto* search = reinterpret_cast<FallbackSearch*>(lParam);
    if (IsEligibleAppWindow(hwnd, search->excludeA, search->excludeB)) {
        search->found = hwnd;
        return FALSE;
    }
    return TRUE;
}

// Picks the topmost visible application window (EnumWindows walks the Z-order
// from top to bottom) to receive the focus when the window that had it has
// just been closed from the dock's context menu.
HWND FindFallbackForeground(HWND excludeA, HWND excludeB) {
    FallbackSearch search;
    search.excludeA = excludeA;
    search.excludeB = excludeB;
    EnumWindows(FallbackEnumProc, reinterpret_cast<LPARAM>(&search));
    return search.found;
}

std::wstring DescribeApps(const AppCatalog& catalog) {
    std::wstring summary;
    for (const DockApp& app : catalog.apps()) {
        summary += L" [";
        summary += app.key;
        if (app.pinned) {
            summary += L" pinned";
        }
        if (app.running) {
            summary += L" run";
        }
        if (app.active) {
            summary += L" active";
        }
        if (!app.aumid.empty()) {
            summary += L" aumid=";
            summary += app.aumid;
        }
        for (const std::wstring& alt : app.altKeys) {
            summary += L" alt=";
            summary += alt;
        }
        summary += L"]";
    }
    return summary;
}

}  // namespace

DockWindow::DockWindow() = default;

DockWindow::~DockWindow() {
    Destroy();
}

LRESULT CALLBACK DockWindow::BackdropWndProc(HWND hwnd, UINT msg,
                                             WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;
        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

LRESULT CALLBACK DockWindow::StaticWndProc(HWND hwnd, UINT msg, WPARAM wParam,
                                           LPARAM lParam) {
    DockWindow* self = nullptr;
    if (msg == WM_NCCREATE) {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        self = static_cast<DockWindow*>(create->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(self));
        if (self) {
            self->m_hwnd = hwnd;
        }
    } else {
        self = reinterpret_cast<DockWindow*>(
            GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    }
    if (self) {
        return self->WndProc(msg, wParam, lParam);
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool DockWindow::Create() {
    if (m_hwnd) {
        return true;
    }
    m_hInstance = GetModuleHandleW(nullptr);
    if (!m_renderer.Init()) {
        Log(L"GDI+ failed to initialize");
        return false;
    }

    WNDCLASSW wc{};
    wc.lpfnWndProc = StaticWndProc;
    wc.hInstance = m_hInstance;
    wc.lpszClassName = kDockClass;
    if (!RegisterClassW(&wc) &&
        GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        Log(L"RegisterClass(dock) failed (%lu)", GetLastError());
        return false;
    }
    WNDCLASSW backdropClass{};
    backdropClass.lpfnWndProc = BackdropWndProc;
    backdropClass.hInstance = m_hInstance;
    backdropClass.lpszClassName = kBackdropClass;
    if (!RegisterClassW(&backdropClass) &&
        GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        Log(L"RegisterClass(backdrop) failed (%lu)", GetLastError());
    }

    m_hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kDockClass, L"Floating Minimal Dock", WS_POPUP, 0, 0, 1, 1, nullptr,
        nullptr, m_hInstance, this);
    if (!m_hwnd) {
        Log(L"CreateWindowEx(dock) failed (%lu)", GetLastError());
        m_renderer.Shutdown();
        return false;
    }
    m_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");

    Host* host = GetHost();
    m_lastRevision = host ? host->SettingsRevision() : 0;
    m_settings = LoadSettings();

    ApplyTaskbarPolicy();
    ResolveMonitor();
    m_catalog.Refresh(m_settings, m_hwnd, GetCurrentProcessId());
    Log(L"App list:%s", DescribeApps(m_catalog).c_str());
    ComputeDockLayout();
    Render();
    ShowWindow(m_hwnd, SW_SHOWNOACTIVATE);
    UpdateBackdrop();

    SetTimer(m_hwnd, kTimerRefresh, kRefreshIntervalMs, nullptr);
    Log(L"Dock created: %d app(s), capsule %dx%d at (%ld,%ld), acrylic=%d",
        m_catalog.appCount(), m_layout.capsuleW, m_layout.capsuleH,
        m_layout.windowRect.left + m_layout.capsuleLocal.left,
        m_layout.windowRect.top + m_layout.capsuleLocal.top,
        m_acrylicActive ? 1 : 0);
    return true;
}

void DockWindow::Destroy() {
    if (m_destroyed) {
        return;
    }
    m_destroyed = true;

    // Put the taskbar back first so cleanup below can never leave the desktop
    // without one.
    if (m_taskbar.hidden()) {
        m_inTaskbarPolicy = true;
        m_taskbar.Restore();
        m_inTaskbarPolicy = false;
    }
    if (m_hwnd) {
        KillTimer(m_hwnd, kTimerRefresh);
    }
    DestroyBackdrop();
    if (m_hwnd) {
        HWND hwnd = m_hwnd;
        m_hwnd = nullptr;
        DestroyWindow(hwnd);
    }
    // Icons must be released before GDI+ shuts down.
    m_catalog.Clear();
    m_renderer.Shutdown();
}

void DockWindow::ResolveMonitor() {
    MonitorSearch search;
    search.wanted = m_settings.monitor;
    EnumDisplayMonitors(nullptr, nullptr, EnumMonitorProc,
                        reinterpret_cast<LPARAM>(&search));
    HMONITOR monitor = nullptr;
    if (search.wanted <= 0) {
        monitor = search.primary ? search.primary : search.first;
    } else {
        monitor = search.found ? search.found
                              : (search.primary ? search.primary
                                                : search.first);
    }
    if (!monitor) {
        monitor = MonitorFromWindow(m_hwnd ? m_hwnd : GetDesktopWindow(),
                                    MONITOR_DEFAULTTOPRIMARY);
    }
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (monitor && GetMonitorInfoW(monitor, &info)) {
        m_geometry.monitor = info.rcMonitor;
        m_geometry.workArea = info.rcWork;
    } else {
        m_geometry.monitor = RECT{0, 0, GetSystemMetrics(SM_CXSCREEN),
                                  GetSystemMetrics(SM_CYSCREEN)};
        m_geometry.workArea = m_geometry.monitor;
    }
    UINT dpiX = 96;
    UINT dpiY = 96;
    if (monitor && SUCCEEDED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI,
                                              &dpiX, &dpiY)) &&
        dpiX > 0) {
        m_geometry.dpi = dpiX;
    } else {
        m_geometry.dpi = 96;
    }
}

void DockWindow::ComputeDockLayout() {
    m_layout = ComputeLayout(m_settings, m_catalog.appCount(), m_geometry);
}

RenderState DockWindow::MakeRenderState() const {
    RenderState state;
    state.layout = m_layout;
    state.settings = m_settings;
    state.acrylicActive = m_acrylicActive;
    state.hoverStart = m_hover.kind == HitKind::Start;
    state.pressedStart = m_pressed.kind == HitKind::Start;
    state.hoverApp = m_hover.kind == HitKind::App ? m_hover.index : -1;
    state.pressedApp = m_pressed.kind == HitKind::App ? m_pressed.index : -1;
    const std::vector<DockApp>& apps = m_catalog.apps();
    state.apps.reserve(apps.size());
    for (const DockApp& app : apps) {
        AppVisual visual;
        visual.icon = app.icon.get();
        visual.running = app.running;
        visual.active = app.active;
        state.apps.push_back(visual);
    }
    return state;
}

bool DockWindow::Render() {
    if (!m_hwnd || m_autoHidden) {
        return false;
    }
    return m_renderer.Render(m_hwnd, MakeRenderState());
}

void DockWindow::Refresh(bool forceRender) {
    const bool changed =
        m_catalog.Refresh(m_settings, m_hwnd, GetCurrentProcessId());
    if (changed) {
        Log(L"App list:%s", DescribeApps(m_catalog).c_str());
    }
    if (static_cast<int>(m_layout.appRects.size()) != m_catalog.appCount()) {
        ComputeDockLayout();
        UpdateBackdrop();
        if (!m_autoHidden) {
            Render();
        }
        return;
    }
    if ((changed || forceRender) && !m_autoHidden) {
        Render();
    }
}

void DockWindow::OnTimer() {
    Host* host = GetHost();
    const uint64_t revision = host ? host->SettingsRevision() : 0;
    if (revision != m_lastRevision) {
        m_lastRevision = revision;
        ReloadSettings();
        return;
    }

    const bool shouldHide =
        m_settings.hideInFullscreen != 0 && IsFullscreenAppActive();
    if (shouldHide != m_autoHidden) {
        m_autoHidden = shouldHide;
        ApplyVisibility();
    }

    if (m_settings.hideTaskbar) {
        m_taskbar.ReapplyIfNeeded();
    }
    if (!m_autoHidden) {
        Refresh(false);
    } else {
        // Keep the catalog current while hidden so the dock is up to date the
        // moment the full-screen app goes away.
        m_catalog.Refresh(m_settings, m_hwnd, GetCurrentProcessId());
    }
}

void DockWindow::ReloadSettings() {
    Host* host = GetHost();
    m_lastRevision = host ? host->SettingsRevision() : m_lastRevision;
    const DockSettings next = LoadSettings();
    const bool changed = next != m_settings;
    m_settings = next;
    if (changed) {
        Log(L"Settings reloaded (height=%d, width=%d, radius=%d, opacity=%d, "
            L"icon=%d, spacing=%d, shadow=%d, acrylic=%d, start=%d, "
            L"hideTaskbar=%d, hideInFullscreen=%d, monitor=%d)",
            m_settings.dockHeight, m_settings.dockWidth,
            m_settings.cornerRadius, m_settings.opacity, m_settings.iconSize,
            m_settings.spacing, m_settings.shadow, m_settings.acrylic,
            m_settings.showStartButton, m_settings.hideTaskbar,
            m_settings.hideInFullscreen, m_settings.monitor);
        m_catalog.InvalidatePinned();
        ApplyTaskbarPolicy();
    }
    ResolveMonitor();
    m_catalog.Refresh(m_settings, m_hwnd, GetCurrentProcessId());
    ComputeDockLayout();
    UpdateBackdrop();
    if (m_autoHidden) {
        m_autoHidden = m_settings.hideInFullscreen != 0 &&
                       IsFullscreenAppActive();
        ApplyVisibility();
    } else {
        Render();
    }
}

void DockWindow::ApplyTaskbarPolicy() {
    // SPI_SETWORKAREA broadcasts WM_SETTINGCHANGE synchronously; do not let
    // the resulting OnDisplayChange() re-enter while the taskbar state (and
    // possibly the initial window setup) is only half updated.
    m_inTaskbarPolicy = true;
    if (m_settings.hideTaskbar) {
        if (!m_taskbar.hidden()) {
            m_taskbar.ApplyHide();
        }
    } else if (m_taskbar.hidden()) {
        m_taskbar.Restore();
    }
    m_inTaskbarPolicy = false;
}

void DockWindow::ApplyVisibility() {
    if (!m_hwnd) {
        return;
    }
    if (m_autoHidden) {
        ShowWindow(m_hwnd, SW_HIDE);
        if (m_backdrop) {
            ShowWindow(m_backdrop, SW_HIDE);
        }
        m_hover = Hit{};
        m_pressed = Hit{};
        m_trackingMouse = false;
        Log(L"Dock hidden (full-screen app)");
    } else {
        Render();
        ShowWindow(m_hwnd, SW_SHOWNOACTIVATE);
        SetWindowPos(m_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                         SWP_SHOWWINDOW);
        UpdateBackdrop();
        Log(L"Dock shown");
    }
}

bool DockWindow::ApplyAcrylic(HWND hwnd) {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (!user32) {
        return false;
    }
    auto setAttribute = reinterpret_cast<SetWindowCompositionAttributeFn>(
        GetProcAddress(user32, "SetWindowCompositionAttribute"));
    if (!setAttribute) {
        return false;
    }
    AccentPolicy policy{};
    policy.accentState = kAccentEnableAcrylicBlurBehind;
    policy.accentFlags = 2;
    // No tint of its own: the accent only blurs what is behind the backdrop.
    // The visible charcoal capsule (with its rounded corners and shadow) is
    // drawn by the layered window on top. A tinted accent would reveal the
    // square corners of the backdrop window, because Windows 10 does not clip
    // the accent blur to the window region.
    policy.gradientColor = 0x00000000;
    policy.animationId = 0;
    WindowCompositionAttribData data{kWindowCompositionAttribAccentPolicy,
                                     &policy, sizeof(policy)};
    return setAttribute(hwnd, &data) != FALSE;
}

void DockWindow::DestroyBackdrop() {
    if (m_backdrop) {
        HWND backdrop = m_backdrop;
        m_backdrop = nullptr;
        DestroyWindow(backdrop);
    }
    m_acrylicActive = false;
}

void DockWindow::UpdateBackdrop() {
    if (!m_hwnd) {
        return;
    }
    if (!m_settings.acrylic) {
        DestroyBackdrop();
        return;
    }
    if (!m_backdrop) {
        m_backdrop = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
                WS_EX_TRANSPARENT,
            kBackdropClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
            m_hInstance, nullptr);
        if (!m_backdrop) {
            Log(L"Backdrop window creation failed (%lu)", GetLastError());
            m_acrylicActive = false;
            return;
        }
        if (!ApplyAcrylic(m_backdrop)) {
            Log(L"Acrylic accent unavailable; using translucent capsule only");
            DestroyWindow(m_backdrop);
            m_backdrop = nullptr;
            m_acrylicActive = false;
            return;
        }
        Log(L"Acrylic backdrop enabled");
    }

    const RECT& cap = m_layout.capsuleLocal;
    const int width = cap.right - cap.left;
    const int height = cap.bottom - cap.top;
    if (width <= 0 || height <= 0) {
        return;
    }
    const int x = m_layout.windowRect.left + cap.left;
    const int y = m_layout.windowRect.top + cap.top;
    const float scale = m_layout.scale > 0.0f ? m_layout.scale : 1.0f;
    const int radius = ClampInt(
        static_cast<int>(lround(m_settings.cornerRadius * scale)), 0,
        std::min(width, height) / 2);
    HRGN region = CreateRoundRectRgn(0, 0, width + 1, height + 1, radius * 2,
                                     radius * 2);
    if (region) {
        SetWindowRgn(m_backdrop, region, FALSE);  // system owns region now
    }
    UINT flags = SWP_NOACTIVATE;
    if (!m_autoHidden) {
        flags |= SWP_SHOWWINDOW;
    }
    // Insert directly below the dock so it never covers the icons.
    SetWindowPos(m_backdrop, m_hwnd, x, y, width, height, flags);
    m_acrylicActive = true;
}

void DockWindow::OnDisplayChange() {
    if (m_inTaskbarPolicy) {
        return;
    }
    ResolveMonitor();
    ComputeDockLayout();
    UpdateBackdrop();
    if (!m_autoHidden) {
        Render();
    }
}

Hit DockWindow::HitFromClientPoint(POINT pt) const {
    return m_layout.HitTest(pt);
}

void DockWindow::OnMouseMove(POINT clientPt) {
    if (!m_trackingMouse) {
        TRACKMOUSEEVENT track{};
        track.cbSize = sizeof(track);
        track.dwFlags = TME_LEAVE;
        track.hwndTrack = m_hwnd;
        if (TrackMouseEvent(&track)) {
            m_trackingMouse = true;
        }
    }
    const Hit hit = HitFromClientPoint(clientPt);
    if (hit != m_hover) {
        m_hover = hit;
        Render();
    }
}

void DockWindow::OnMouseLeave() {
    m_trackingMouse = false;
    if (m_hover.kind != HitKind::None) {
        m_hover = Hit{};
        if (!m_autoHidden) {
            Render();
        }
    }
}

void DockWindow::OnStartClicked(bool rightClick) {
    const bool ok = rightClick ? OpenWinXMenu() : OpenStartMenu();
    if (!ok) {
        Log(L"Failed to synthesize %s key", rightClick ? L"Win+X" : L"Win");
    }
}

void DockWindow::OnAppLeftClick(int index) {
    if (index < 0 || index >= m_catalog.appCount()) {
        return;
    }
    const DockApp& app = m_catalog.apps()[static_cast<size_t>(index)];
    if (app.windows.empty()) {
        LaunchApp(app);
        return;
    }
    HWND foreground = GetForegroundWindow();
    if (foreground) {
        foreground = GetAncestor(foreground, GA_ROOT);
    }
    auto it = std::find(app.windows.begin(), app.windows.end(), foreground);
    if (it != app.windows.end()) {
        if (app.windows.size() == 1) {
            // Clicking the active app's only window minimizes it, like the
            // Windows taskbar button.
            ShowWindow(app.windows[0], SW_MINIMIZE);
            return;
        }
        // Multiple windows: cycle to the next window of this app.
        const size_t start = static_cast<size_t>(it - app.windows.begin());
        for (size_t step = 1; step < app.windows.size(); ++step) {
            HWND candidate =
                app.windows[(start + step) % app.windows.size()];
            if (IsWindow(candidate)) {
                ActivateWindow(candidate);
                return;
            }
        }
        ActivateWindow(app.windows[0]);
        return;
    }
    HWND target = nullptr;
    for (HWND window : app.windows) {
        if (IsWindow(window) && !IsIconic(window)) {
            target = window;
            break;
        }
    }
    if (!target) {
        for (HWND window : app.windows) {
            if (IsWindow(window)) {
                target = window;
                break;
            }
        }
    }
    if (target) {
        ActivateWindow(target);
    }
}

void DockWindow::OnAppRightClick(int index, POINT screenPt) {
    if (index < 0 || index >= m_catalog.appCount()) {
        return;
    }
    // Copy the entry: the popup menu runs a modal message loop during which
    // the refresh timer may rebuild the catalog.
    DockApp app = m_catalog.apps()[static_cast<size_t>(index)];

    HMENU menu = CreatePopupMenu();
    if (!menu) {
        return;
    }
    AppendMenuW(menu, MF_STRING, 1, L"Open new window");
    AppendMenuW(menu, MF_STRING | (app.windows.empty() ? MF_GRAYED : 0), 2,
                L"Close");
    // The menu needs a foreground owner to close when clicking elsewhere.
    // Remember the real foreground window so it can get the focus back when
    // the menu closes (the dock itself never keeps the foreground).
    HWND previousForeground = GetForegroundWindow();
    if (previousForeground == m_hwnd || previousForeground == m_backdrop) {
        previousForeground = nullptr;
    }
    SetForegroundWindow(m_hwnd);
    const int command = TrackPopupMenuEx(
        menu, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY, screenPt.x,
        screenPt.y, m_hwnd, nullptr);
    DestroyMenu(menu);
    PostMessageW(m_hwnd, WM_NULL, 0, 0);

    if (command == 2) {
        CloseAppWindows(app.windows);
        // Closing is asynchronous (WM_CLOSE is posted), so wait briefly for
        // the app's windows to disappear before deciding who gets the focus.
        // If one stays open (for example a "save changes?" prompt), leave the
        // focus alone.
        bool anyRemaining = false;
        for (int attempt = 0; attempt < 30; ++attempt) {
            anyRemaining = false;
            for (HWND window : app.windows) {
                if (IsWindow(window)) {
                    anyRemaining = true;
                    break;
                }
            }
            if (!anyRemaining) {
                break;
            }
            Sleep(25);
        }
        // If the app owned the foreground window, closing it may have left
        // the focus on the dock (the menu owner) or nowhere at all. Hand it
        // to the next visible application window instead.
        const HWND foreground = GetForegroundWindow();
        if (!anyRemaining &&
            (!foreground || foreground == m_hwnd ||
             foreground == m_backdrop)) {
            HWND fallback = FindFallbackForeground(m_hwnd, m_backdrop);
            if (fallback) {
                if (IsIconic(fallback)) {
                    ShowWindow(fallback, SW_RESTORE);
                }
                SetForegroundWindow(fallback);
            }
        }
        return;
    }

    if (previousForeground && IsWindow(previousForeground)) {
        SetForegroundWindow(previousForeground);
    }
    if (command == 1) {
        LaunchApp(app);
    }
}

void DockWindow::OnLButtonDown(POINT clientPt) {
    const Hit hit = HitFromClientPoint(clientPt);
    m_pressed = hit;
    if (hit.kind == HitKind::Start) {
        m_hover = hit;
        Render();
        OnStartClicked(false);
    } else if (hit.kind == HitKind::App) {
        m_hover = hit;
        Render();
        OnAppLeftClick(hit.index);
    } else {
        m_pressed = Hit{};
    }
}

void DockWindow::OnLButtonUp() {
    if (m_pressed.kind != HitKind::None) {
        m_pressed = Hit{};
        if (!m_autoHidden) {
            Render();
        }
    }
}

void DockWindow::OnRButtonDown(POINT clientPt) {
    const Hit hit = HitFromClientPoint(clientPt);
    if (hit.kind == HitKind::Start) {
        OnStartClicked(true);
    } else if (hit.kind == HitKind::App) {
        POINT screen = clientPt;
        ClientToScreen(m_hwnd, &screen);
        OnAppRightClick(hit.index, screen);
    }
}

LRESULT DockWindow::WndProc(UINT msg, WPARAM wParam, LPARAM lParam) {
    if (m_msgTaskbarCreated != 0 && msg == m_msgTaskbarCreated) {
        m_taskbar.OnTaskbarCreated();
        return 0;
    }
    switch (msg) {
        case WM_NCCREATE:
            return TRUE;
        case WM_NCHITTEST: {
            // Only the capsule itself should catch the mouse; the transparent
            // shadow padding and rounded corners let clicks pass through.
            POINT screen{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            POINT local = screen;
            ScreenToClient(m_hwnd, &local);
            RECT cap = m_layout.capsuleLocal;
            if (cap.left <= local.x && local.x < cap.right &&
                cap.top <= local.y && local.y < cap.bottom) {
                return HTCLIENT;
            }
            return HTTRANSPARENT;
        }
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT) {
                POINT cursor;
                if (GetCursorPos(&cursor)) {
                    ScreenToClient(m_hwnd, &cursor);
                    const Hit hit = HitFromClientPoint(cursor);
                    SetCursor(LoadCursorW(
                        nullptr, hit.kind != HitKind::None ? IDC_HAND
                                                          : IDC_ARROW));
                    return TRUE;
                }
            }
            break;
        case WM_MOUSEMOVE:
            OnMouseMove(POINT{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});
            return 0;
        case WM_MOUSELEAVE:
            OnMouseLeave();
            return 0;
        case WM_LBUTTONDOWN:
            OnLButtonDown(POINT{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});
            return 0;
        case WM_LBUTTONUP:
            OnLButtonUp();
            return 0;
        case WM_CAPTURECHANGED:
            if (m_pressed.kind != HitKind::None) {
                m_pressed = Hit{};
                if (!m_autoHidden) {
                    Render();
                }
            }
            return 0;
        case WM_RBUTTONDOWN:
            OnRButtonDown(POINT{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});
            return 0;
        case WM_RBUTTONUP:
            return 0;
        case WM_TIMER:
            if (wParam == kTimerRefresh) {
                OnTimer();
            }
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            OnDisplayChange();
            return 0;
        case WM_SETTINGCHANGE:
            // Work area / display metrics may have changed.
            OnDisplayChange();
            return 0;
        case WM_CLOSE:
            DestroyWindow(m_hwnd);
            return 0;
        case WM_DESTROY:
            KillTimer(m_hwnd, kTimerRefresh);
            if (m_hwnd) {
                SetWindowLongPtrW(m_hwnd, GWLP_USERDATA, 0);
            }
            m_hwnd = nullptr;
            PostQuitMessage(0);
            return 0;
        default:
            break;
    }
    return DefWindowProcW(m_hwnd, msg, wParam, lParam);
}

}  // namespace fmd

// ---- src/dock_app.cpp ------------------------------------------------------


namespace fmd {

int RunDockApplication() {
    PrepareDockThread();

    DockWindow window;
    if (!window.Create()) {
        Log(L"Floating Minimal Dock failed to start");
        return 1;
    }

    int exitCode = 0;
    MSG msg;
    for (;;) {
        const BOOL result = GetMessageW(&msg, nullptr, 0, 0);
        if (result == 0) {
            exitCode = static_cast<int>(msg.wParam);
            break;
        }
        if (result == -1) {
            Log(L"GetMessage failed (%lu)", GetLastError());
            exitCode = 1;
            break;
        }
        if (msg.hwnd == nullptr && msg.message == kMsgReloadSettings) {
            window.ReloadSettings();
            continue;
        }
        if (msg.hwnd == nullptr) {
            // Thread messages we do not handle (for example WM_APP echoes).
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    window.Destroy();
    return exitCode;
}

}  // namespace fmd

// ---- mod/mod_main.cpp ------------------------------------------------------
// Floating Minimal Dock - Windhawk tool-mod host integration.
//
// This file is compiled as part of the bundled dist/floating-minimal-dock.wh.cpp.
// The dock itself runs in a dedicated `windhawk.exe -tool-mod` process: the
// installed Windhawk instance injects the mod there because the metadata
// includes windhawk.exe. The launcher boilerplate below follows the official
// "Mods as tools" pattern.

#include <cwchar>

namespace {

class WindhawkHost final : public fmd::Host {
public:
    int GetIntSetting(const wchar_t* name, int defaultValue) override {
        const std::wstring value = GetStringSetting(name, L"");
        if (value.empty()) {
            return defaultValue;
        }
        if (_wcsicmp(value.c_str(), L"true") == 0 ||
            _wcsicmp(value.c_str(), L"yes") == 0 ||
            _wcsicmp(value.c_str(), L"on") == 0) {
            return 1;
        }
        if (_wcsicmp(value.c_str(), L"false") == 0 ||
            _wcsicmp(value.c_str(), L"no") == 0 ||
            _wcsicmp(value.c_str(), L"off") == 0) {
            return 0;
        }
        wchar_t* end = nullptr;
        const long parsed = wcstol(value.c_str(), &end, 10);
        if (end == value.c_str()) {
            return defaultValue;
        }
        return static_cast<int>(parsed);
    }

    std::wstring GetStringSetting(const wchar_t* name,
                                  const wchar_t* defaultValue) override {
        PCWSTR raw = Wh_GetStringSetting(name);
        std::wstring result = raw ? raw : L"";
        Wh_FreeStringSetting(raw);
        if (result.empty()) {
            return defaultValue ? defaultValue : L"";
        }
        return result;
    }

    void Log(const std::wstring& message) override {
        Wh_Log(L"%s", message.c_str());
    }
};

WindhawkHost g_windhawkHost;
HANDLE g_toolThread = nullptr;
DWORD g_toolThreadId = 0;

bool g_isToolModProcessLauncher = false;
HANDLE g_toolModProcessMutex = nullptr;

DWORD WINAPI ToolThreadProc(LPVOID) {
    fmd::SetHost(&g_windhawkHost);
    const DWORD rc = static_cast<DWORD>(fmd::RunDockApplication());
    fmd::SetHost(nullptr);
    return rc;
}

// The engine calls this once the real entry point of the `-tool-mod` host
// process is reached. Exiting the main thread leaves the dock thread running.
void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

}  // namespace

// --- Tool callbacks (called by the Windhawk boilerplate below) -------------

BOOL WhTool_ModInit() {
    Wh_Log(L">");
    g_toolThread =
        CreateThread(nullptr, 0, ToolThreadProc, nullptr, 0, &g_toolThreadId);
    if (!g_toolThread) {
        Wh_Log(L"CreateThread failed");
        g_toolThreadId = 0;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModUninit() {
    Wh_Log(L">");
    // Tell a replacement instance (update/recompile) that this one is going
    // away. The event object intentionally lives until the process exits.
    if (HANDLE closing = CreateEventW(
            nullptr, TRUE, FALSE, L"windhawk-tool-mod-closing_" WH_MOD_ID)) {
        SetEvent(closing);
    }
    if (g_toolThread) {
        if (g_toolThreadId) {
            PostThreadMessageW(g_toolThreadId, WM_QUIT, 0, 0);
        }
        // The dock thread restores the taskbar before it exits.
        WaitForSingleObject(g_toolThread, INFINITE);
        CloseHandle(g_toolThread);
        g_toolThread = nullptr;
        g_toolThreadId = 0;
    }
}

void WhTool_ModSettingsChanged() {
    if (g_toolThreadId) {
        PostThreadMessageW(g_toolThreadId, fmd::kMsgReloadSettings, 0, 0);
    }
}

// --- Windhawk entry points --------------------------------------------------

BOOL Wh_ModInit() {
    DWORD sessionId = 0;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }
    for (int i = 1; i < argc; ++i) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }
    for (int i = 1; i < argc - 1; ++i) {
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
            // A previous instance may still be closing (for example right after
            // an update). Wait briefly for its mutex to disappear.
            CloseHandle(g_toolModProcessMutex);
            g_toolModProcessMutex = nullptr;
            const ULONGLONG start = GetTickCount64();
            for (;;) {
                Sleep(100);
                HANDLE mutex = CreateMutex(
                    nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
                if (mutex && GetLastError() != ERROR_ALREADY_EXISTS) {
                    g_toolModProcessMutex = mutex;
                    break;
                }
                if (mutex) {
                    CloseHandle(mutex);
                }
                bool closing = false;
                if (HANDLE event = OpenEventW(
                        SYNCHRONIZE, FALSE,
                        L"windhawk-tool-mod-closing_" WH_MOD_ID)) {
                    closing = WaitForSingleObject(event, 0) == WAIT_OBJECT_0;
                    CloseHandle(event);
                }
                if (GetTickCount64() - start >
                    static_cast<ULONGLONG>(closing ? 15000 : 3000)) {
                    break;
                }
            }
            if (!g_toolModProcessMutex) {
                Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
                ExitProcess(1);
            }
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandle(nullptr));
        IMAGE_NT_HEADERS* ntHeaders = reinterpret_cast<IMAGE_NT_HEADERS*>(
            reinterpret_cast<BYTE*>(dosHeader) + dosHeader->e_lfanew);
        DWORD entryPointRva = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint =
            reinterpret_cast<BYTE*>(dosHeader) + entryPointRva;
        Wh_SetFunctionHook(entryPoint,
                           reinterpret_cast<void*>(EntryPoint_Hook), nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    // This is the regular windhawk.exe process: act as the launcher.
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
    CreateProcessInternalW_t createProcessInternal =
        reinterpret_cast<CreateProcessInternalW_t>(
            GetProcAddress(kernelModule, "CreateProcessInternalW"));
    if (!createProcessInternal) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO startupInfo{};
    startupInfo.cb = sizeof(STARTUPINFO);
    startupInfo.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION processInfo{};
    if (!createProcessInternal(nullptr, currentProcessPath, commandLine,
                               nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                               nullptr, nullptr, &startupInfo, &processInfo,
                               nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }
    CloseHandle(processInfo.hProcess);
    CloseHandle(processInfo.hThread);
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

