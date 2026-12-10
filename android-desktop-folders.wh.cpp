// ==WindhawkMod==
// @id              android-desktop-folders
// @name            Android Desktop Folders
// @description     Android-style app folders for the Windows desktop. Drag one desktop icon onto another to create a folder, then click it for a smooth glass popup that opens to the left or right.
// @version         1.0.0
// @author          iwishforyou
// @github          https://github.com/iwishforyou
// @homepage        https://discord.com/users/501352442248560640
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdiplus -lgdi32 -luser32 -lole32 -loleaut32 -luuid -lshell32 -lshlwapi -ladvapi32 -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Android Desktop Folders

Drag one desktop icon onto another to create an Android-style folder. Click
the folder to open a glass popup with the apps inside. The popup opens to the
left or right depending on the settings.

- Glass popup with six themes and custom accent colors
- Generated folder icons that preview the apps inside
- Add apps by dragging them onto the popup, remove them by dragging out
- Right-click menus, scrolling, labels and smooth animations
- Per-monitor DPI aware

## Links

- GitHub: https://github.com/iwishforyou
- Discord: https://discord.com/users/501352442248560640
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Theme: midnight
  $name: Theme
  $description: Visual material for the folder popup. Custom uses the tint, opacity and blur settings below.
  $options:
  - midnight: Midnight Glass (dark)
  - frosted: Frosted Light
  - liquid: Liquid Glass
  - clear: Clear
  - mica: Mica
  - custom: Custom
- AccentColor: "#8B7CFF"
  $name: Accent color
  $description: Hex color (#RRGGBB) used for highlights, the folder icon and small accents.
- TintColor: "#0B0E16"
  $name: Custom tint color
  $description: Hex color (#RRGGBB) for the Custom theme's panel tint.
- TintOpacity: 62
  $name: Custom tint opacity
  $description: Panel tint opacity for the Custom theme, 0-100.
- Blur: 24
  $name: Custom blur
  $description: Background blur amount for the Custom theme, 0-40.
- CornerRadius: 22
  $name: Corner radius
  $description: Popup corner roundness in pixels at 100% DPI.
- IconSize: 48
  $name: Icon size
  $description: App icon size in pixels at 100% DPI.
- Columns: 4
  $name: Columns
  $description: Maximum number of icons in one row.
- VisibleRows: 4
  $name: Rows visible
  $description: Maximum number of rows before the popup scrolls.
- Gap: 10
  $name: Grid gap
  $description: Space between cells in the popup.
- OpenSide: auto
  $name: Open side
  $description: Where the popup opens relative to the folder icon.
  $options:
  - auto: Auto (fit on screen)
  - right: Right
  - left: Left
- OpenOnSingleClick: true
  $name: Open on single click
  $description: Open the popup with one click. When off, use a double-click.
- ShowLabels: true
  $name: Show app names
  $description: Show a label under each app icon.
- Animations: true
  $name: Animations
  $description: Animate the popup opening, closing, hover and scrolling.
- FolderName: Apps
  $name: New folder name
  $description: Base name for folders created by dragging icons together.
- CustomFolderIcons: true
  $name: Custom folder icons
  $description: Generate a folder icon that previews the apps inside. Off keeps the normal Windows folder icon.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commoncontrols.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <shlguid.h>
#include <exdisp.h>
#include <servprov.h>
#include <gdiplus.h>
#include <objbase.h>
#include <ole2.h>
#include <oleidl.h>
#include <propidl.h>
#include <propkey.h>
#include <propvarutil.h>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include <set>
#include <unordered_map>

#ifndef WH_MOD_ID
#define WH_MOD_ID L"android-desktop-folders"
#endif

#include <windhawk_utils.h>

#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif

using namespace Gdiplus;

namespace {

#ifdef ADF_TEST
constexpr wchar_t kWindowClass[] = L"WindhawkAndroidDesktopFoldersTest";
#else
constexpr wchar_t kWindowClass[] = L"WindhawkAndroidDesktopFolders";
#endif
constexpr wchar_t kPanelTitle[] = L"Android Desktop Folders";
constexpr wchar_t kMarkerName[] = L".windhawk-folder";
constexpr wchar_t kFolderMarkerText[] = L"AndroidDesktopFolders/1\r\n";
constexpr UINT kMsgOpenFolder = WM_APP + 11;
constexpr UINT kMsgCloseFolder = WM_APP + 12;
constexpr UINT kMsgSettingsChanged = WM_APP + 13;
constexpr UINT kMsgQuit = WM_APP + 14;
constexpr UINT kMsgAddToFolder = WM_APP + 15;
constexpr UINT kMsgRefreshFolderIcon = WM_APP + 16;
constexpr UINT kMsgCreateFolder = WM_APP + 17;
constexpr UINT kMsgShowNotice = WM_APP + 18;
#ifdef ADF_TEST
constexpr UINT kMsgTestPosition = WM_APP + 19;
#endif
constexpr UINT_PTR kTimerAnim = 1;
constexpr UINT_PTR kTimerWatch = 2;
constexpr UINT_PTR kTimerOutside = 3;
constexpr UINT_PTR kTimerHover = 4;
constexpr UINT_PTR kTimerScroll = 5;
constexpr UINT_PTR kTimerPosition = 6;
constexpr UINT_PTR kTimerNotice = 7;

constexpr int kDragThresholdDip = 5;
constexpr int kShadowDip = 26;
constexpr int kPanelPadDip = 14;
constexpr int kHeaderDip = 46;
constexpr UINT kAnimationMs = 190;
constexpr UINT kCloseAnimationMs = 140;

struct Settings {
    std::wstring theme = L"midnight";
    std::wstring accentColor = L"#8B7CFF";
    std::wstring tintColor = L"#0B0E16";
    int tintOpacity = 62;
    int blur = 24;
    int cornerRadius = 22;
    int iconSize = 48;
    int columns = 4;
    int visibleRows = 4;
    int gap = 10;
    int openSide = 0;
    bool openOnSingleClick = true;
    bool showLabels = true;
    bool animations = true;
    std::wstring folderName = L"Apps";
    bool customFolderIcons = true;
};

std::mutex g_settingsMutex;
Settings g_settings;

std::atomic<HWND> g_panelHwnd{nullptr};
std::atomic<DWORD> g_panelThreadId{0};
HANDLE g_panelThread = nullptr;
HANDLE g_panelReadyEvent = nullptr;
std::atomic<HWND> g_desktopListView{nullptr};
std::atomic<bool> g_desktopHooked{false};
std::atomic<bool> g_shuttingDown{false};

thread_local bool g_inDesktopDragHook = false;

HGDIOBJ g_gdiplusToken = nullptr;
HDC g_screenDc = nullptr;

struct OpenRequest {
    std::wstring folderPath;
    RECT iconRect{};
    bool toggle = true;
};

struct CreateFolderRequest {
    std::wstring targetPath;
    std::vector<std::wstring> sourcePaths;
    POINT targetPosition{};
    RECT targetIconRect{};
};

struct AddToFolderRequest {
    std::wstring folderPath;
    std::vector<std::wstring> paths;
};

struct PositionRequest {
    std::wstring folderPath;
    POINT position{};
    int attempts = 0;
};

int ClampInt(int value, int lo, int hi) {
    if (value < lo) return lo;
    if (value > hi) return hi;
    return value;
}

double ClampDouble(double value, double lo, double hi) {
    if (value < lo) return lo;
    if (value > hi) return hi;
    return value;
}

std::wstring ToLower(std::wstring value) {
    for (auto& c : value) c = (wchar_t)towlower(c);
    return value;
}

std::wstring JoinPath(const std::wstring& dir, const std::wstring& name) {
    if (dir.empty()) return name;
    wchar_t last = dir.back();
    if (last == L'\\' || last == L'/') return dir + name;
    return dir + L"\\" + name;
}

std::wstring ParentPath(const std::wstring& path) {
    std::wstring copy = path;
    size_t slash = copy.find_last_of(L"\\/");
    if (slash == std::wstring::npos) return L"";
    if (slash == 2 && copy[1] == L':') return copy.substr(0, 3);
    return copy.substr(0, slash);
}

std::wstring FileNamePart(const std::wstring& path) {
    size_t slash = path.find_last_of(L"\\/");
    return slash == std::wstring::npos ? path : path.substr(slash + 1);
}

std::wstring StripShortcutExtension(std::wstring name) {
    if (name.size() > 4 &&
        (_wcsicmp(name.c_str() + name.size() - 4, L".lnk") == 0 ||
         _wcsicmp(name.c_str() + name.size() - 4, L".url") == 0)) {
        name.resize(name.size() - 4);
    }
    return name;
}

bool PathExists(const std::wstring& path) {
    return GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES;
}

bool IsDirectory(const std::wstring& path) {
    DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY);
}

std::wstring KnownFolder(REFKNOWNFOLDERID id) {
    PWSTR path = nullptr;
    std::wstring result;
    if (SUCCEEDED(SHGetKnownFolderPath(id, KF_FLAG_DEFAULT, nullptr, &path)) &&
        path) {
        result = path;
        CoTaskMemFree(path);
    }
    return result;
}

std::wstring DesktopPath() {
    static std::wstring path = KnownFolder(FOLDERID_Desktop);
    return path;
}

std::wstring PublicDesktopPath() {
    static std::wstring path = KnownFolder(FOLDERID_PublicDesktop);
    return path;
}

bool IsDesktopFolderPath(const std::wstring& path) {
    if (path.empty()) return false;
    std::wstring desktop = DesktopPath();
    std::wstring pub = PublicDesktopPath();
    auto sameParent = [&](const std::wstring& base) {
        if (base.empty()) return false;
        return _wcsicmp(ParentPath(path).c_str(), base.c_str()) == 0;
    };
    return sameParent(desktop) || sameParent(pub);
}

std::wstring FolderMarkerPath(const std::wstring& folder) {
    return JoinPath(folder, kMarkerName);
}

bool IsOurFolder(const std::wstring& folder) {
    if (!IsDirectory(folder)) return false;
    DWORD attrs = GetFileAttributesW(FolderMarkerPath(folder).c_str());
    return attrs != INVALID_FILE_ATTRIBUTES;
}

bool IsSelfOrAncestorPath(const std::wstring& source,
                          const std::wstring& folder) {
    if (source.empty() || folder.empty()) return false;
    if (_wcsicmp(source.c_str(), folder.c_str()) == 0) return true;
    std::wstring prefix = source;
    if (prefix.back() != L'\\') prefix += L'\\';
    return _wcsnicmp(folder.c_str(), prefix.c_str(), prefix.size()) == 0;
}

std::wstring FormatMessageText(DWORD error) {
    wchar_t* buffer = nullptr;
    DWORD length = FormatMessageW(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
            FORMAT_MESSAGE_IGNORE_INSERTS,
        nullptr, error, 0, (LPWSTR)&buffer, 0, nullptr);
    std::wstring result;
    if (length && buffer) {
        result.assign(buffer, length);
        while (!result.empty() &&
               (result.back() == L'\r' || result.back() == L'\n')) {
            result.pop_back();
        }
    }
    if (buffer) LocalFree(buffer);
    return result;
}

bool g_debugLogEnabled = false;
CRITICAL_SECTION g_logLock;
bool g_logLockInit = false;

void InitDebugLog() {
    wchar_t temp[MAX_PATH];
    DWORD len = GetTempPathW(ARRAYSIZE(temp), temp);
    if (len > 0 && len < ARRAYSIZE(temp)) {
        std::wstring flag = JoinPath(temp, L"adf-debug-on");
        g_debugLogEnabled = PathExists(flag);
    }
    if (!g_logLockInit) {
        InitializeCriticalSection(&g_logLock);
        g_logLockInit = true;
    }
}

void DebugLog(const wchar_t* format, ...) {
    if (!g_debugLogEnabled || !g_logLockInit) return;
    wchar_t temp[MAX_PATH];
    DWORD len = GetTempPathW(ARRAYSIZE(temp), temp);
    if (len == 0 || len >= ARRAYSIZE(temp)) return;
    std::wstring path = JoinPath(temp, L"android-desktop-folders.log");

    wchar_t line[2048];
    va_list args;
    va_start(args, format);
    int prefix = swprintf_s(line, L"[%llu] ", (unsigned long long)GetTickCount64());
    if (prefix < 0) prefix = 0;
    vswprintf_s(line + prefix, ARRAYSIZE(line) - prefix, format, args);
    va_end(args);

    EnterCriticalSection(&g_logLock);
    HANDLE file = CreateFileW(path.c_str(), FILE_APPEND_DATA,
                              FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                              OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file != INVALID_HANDLE_VALUE) {
        DWORD written = 0;
        WriteFile(file, line, (DWORD)(wcslen(line) * sizeof(wchar_t)), &written,
                  nullptr);
        WriteFile(file, L"\r\n", 2 * sizeof(wchar_t), &written, nullptr);
        CloseHandle(file);
    }
    LeaveCriticalSection(&g_logLock);
}

void LoadSettingsFromWindhawk() {
#ifdef ADF_TEST
    Settings s;
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = std::move(s);
    return;
#else
    Settings s;
    PCWSTR str = nullptr;
    auto getString = [&](PCWSTR name, std::wstring& target) {
        str = Wh_GetStringSetting(name);
        target = str ? str : L"";
        if (str) Wh_FreeStringSetting(str);
        str = nullptr;
    };

    getString(L"Theme", s.theme);
    getString(L"AccentColor", s.accentColor);
    getString(L"TintColor", s.tintColor);
    s.tintOpacity = ClampInt(Wh_GetIntSetting(L"TintOpacity"), 0, 100);
    s.blur = ClampInt(Wh_GetIntSetting(L"Blur"), 0, 40);
    s.cornerRadius = ClampInt(Wh_GetIntSetting(L"CornerRadius"), 0, 64);
    s.iconSize = ClampInt(Wh_GetIntSetting(L"IconSize"), 24, 96);
    s.columns = ClampInt(Wh_GetIntSetting(L"Columns"), 2, 6);
    s.visibleRows = ClampInt(Wh_GetIntSetting(L"VisibleRows"), 1, 8);
    s.gap = ClampInt(Wh_GetIntSetting(L"Gap"), 0, 32);
    s.openOnSingleClick = Wh_GetIntSetting(L"OpenOnSingleClick") != 0;
    s.showLabels = Wh_GetIntSetting(L"ShowLabels") != 0;
    s.animations = Wh_GetIntSetting(L"Animations") != 0;
    s.customFolderIcons = Wh_GetIntSetting(L"CustomFolderIcons") != 0;

    getString(L"FolderName", s.folderName);
    if (s.folderName.empty()) s.folderName = L"Apps";

    std::wstring openSide;
    getString(L"OpenSide", openSide);
    if (openSide == L"right") s.openSide = 1;
    else if (openSide == L"left") s.openSide = 2;
    else s.openSide = 0;

    if (s.theme.empty()) s.theme = L"midnight";

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = std::move(s);
#endif
}

Settings GetSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

Color ParseColor(const std::wstring& text, Color fallback) {
    std::wstring s = text;
    while (!s.empty() && iswspace(s.front())) s.erase(s.begin());
    while (!s.empty() && iswspace(s.back())) s.pop_back();
    if (!s.empty() && s[0] == L'#') s.erase(s.begin());
    if (s.size() != 6 && s.size() != 8) return fallback;
    wchar_t* end = nullptr;
    unsigned long value = wcstoul(s.c_str(), &end, 16);
    if (!end || *end) return fallback;
    if (s.size() == 6) {
        return Color(255, (BYTE)((value >> 16) & 0xFF),
                     (BYTE)((value >> 8) & 0xFF), (BYTE)(value & 0xFF));
    }
    return Color((BYTE)((value >> 24) & 0xFF), (BYTE)((value >> 16) & 0xFF),
                 (BYTE)((value >> 8) & 0xFF), (BYTE)(value & 0xFF));
}

int ColorA(Color c) { return c.GetA(); }
Color WithAlpha(Color c, int alpha) {
    return Color((BYTE)ClampInt(alpha, 0, 255), c.GetR(), c.GetG(), c.GetB());
}
Color Mix(Color a, Color b, double t) {
    t = ClampDouble(t, 0.0, 1.0);
    return Color(
        (BYTE)ClampInt((int)lround(a.GetA() + (b.GetA() - a.GetA()) * t), 0, 255),
        (BYTE)ClampInt((int)lround(a.GetR() + (b.GetR() - a.GetR()) * t), 0, 255),
        (BYTE)ClampInt((int)lround(a.GetG() + (b.GetG() - a.GetG()) * t), 0, 255),
        (BYTE)ClampInt((int)lround(a.GetB() + (b.GetB() - a.GetB()) * t), 0, 255));
}
Color Lighten(Color c, double amount) {
    return Mix(c, Color(c.GetA(), 255, 255, 255), amount);
}
Color Darken(Color c, double amount) {
    return Mix(c, Color(c.GetA(), 0, 0, 0), amount);
}

void AddRoundedRect(GraphicsPath& path, const RectF& rect, float radius) {
    if (radius < 0.5f) {
        path.AddRectangle(rect);
        return;
    }
    float diameter = radius * 2.0f;
    if (diameter > rect.Width) diameter = rect.Width;
    if (diameter > rect.Height) diameter = rect.Height;
    if (diameter < 2.0f) {
        path.AddRectangle(rect);
        return;
    }
    path.AddArc(rect.X, rect.Y, diameter, diameter, 180, 90);
    path.AddArc(rect.X + rect.Width - diameter, rect.Y, diameter, diameter, 270, 90);
    path.AddArc(rect.X + rect.Width - diameter, rect.Y + rect.Height - diameter,
                diameter, diameter, 0, 90);
    path.AddArc(rect.X, rect.Y + rect.Height - diameter, diameter, diameter, 90, 90);
    path.CloseFigure();
}

float ClampRoundRectRadius(const RectF& rect, float radius) {
    float maxRadius = std::min(rect.Width, rect.Height) * 0.5f;
    return ClampDouble(radius, 0.0, maxRadius);
}

using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);

UINT DpiForMonitor(HMONITOR monitor) {
    static auto getDpiForMonitor = []() -> GetDpiForMonitor_t {
        HMODULE shcore = LoadLibraryW(L"shcore.dll");
        if (!shcore) return nullptr;
        return (GetDpiForMonitor_t)GetProcAddress(shcore, "GetDpiForMonitor");
    }();
    if (getDpiForMonitor && monitor) {
        UINT dpiX = 96, dpiY = 96;
        if (SUCCEEDED(getDpiForMonitor(monitor, 0, &dpiX, &dpiY)) && dpiX > 0) {
            return dpiX;
        }
    }
    HDC dc = GetDC(nullptr);
    if (dc) {
        int dpi = GetDeviceCaps(dc, LOGPIXELSX);
        ReleaseDC(nullptr, dc);
        if (dpi > 0) return (UINT)dpi;
    }
    return 96;
}

UINT DpiForRect(const RECT& rect) {
    HMONITOR monitor = MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST);
    return DpiForMonitor(monitor);
}

int ScaleDip(int dip, UINT dpi) {
    return (int)lround(dip * (double)dpi / 96.0);
}

double ScaleDip(double dip, UINT dpi) {
    return dip * (double)dpi / 96.0;
}

bool IsDesktopFolderViewClass(HWND hWnd) {
    if (!hWnd) return false;
    WCHAR cls[64];
    if (!GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) ||
        _wcsicmp(cls, L"SysListView32")) {
        return false;
    }
    if (!GetWindowTextW(hWnd, cls, ARRAYSIZE(cls)) ||
        _wcsicmp(cls, L"FolderView")) {
        return false;
    }
    HWND defView = GetAncestor(hWnd, GA_PARENT);
    if (!defView) return false;
    if (!GetClassNameW(defView, cls, ARRAYSIZE(cls)) ||
        _wcsicmp(cls, L"SHELLDLL_DefView")) {
        return false;
    }
    HWND top = GetAncestor(defView, GA_PARENT);
    if (!top) return false;
    if ((!GetClassNameW(top, cls, ARRAYSIZE(cls)) ||
         _wcsicmp(cls, L"Progman")) &&
        top != GetShellWindow()) {
        return false;
    }
    return true;
}

HWND FindDesktopListView() {
    HWND shell = GetShellWindow();
    if (!shell) return nullptr;
    HWND defView = FindWindowExW(shell, nullptr, L"SHELLDLL_DefView", nullptr);
    if (!defView) {

        HWND worker = nullptr;
        while ((worker = FindWindowExW(nullptr, worker, L"WorkerW", nullptr))) {
            defView = FindWindowExW(worker, nullptr, L"SHELLDLL_DefView", nullptr);
            if (defView) break;
        }
    }
    if (!defView) return nullptr;
    HWND listView = FindWindowExW(defView, nullptr, L"SysListView32", L"FolderView");
    if (!listView) return nullptr;
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(listView, &pid) || pid != GetCurrentProcessId()) {
        return nullptr;
    }
    return listView;
}

std::wstring GetListViewItemText(HWND listView, int index) {
    if (!listView || index < 0) return L"";
    wchar_t buffer[512] = L"";
    LVITEMW item{};
    item.iSubItem = 0;
    item.cchTextMax = ARRAYSIZE(buffer);
    item.pszText = buffer;
    SendMessageW(listView, LVM_GETITEMTEXTW, (WPARAM)index, (LPARAM)&item);
    buffer[ARRAYSIZE(buffer) - 1] = 0;
    return buffer;
}

std::unordered_map<std::wstring, std::wstring> BuildDesktopNameMap() {
    std::unordered_map<std::wstring, std::wstring> map;
    auto addFolder = [&](const std::wstring& folder) {
        if (folder.empty()) return;
        std::wstring pattern = JoinPath(folder, L"*");
        WIN32_FIND_DATAW data{};
        HANDLE find = FindFirstFileW(pattern.c_str(), &data);
        if (find == INVALID_HANDLE_VALUE) return;
        do {
            if (data.cFileName[0] == L'.' && data.cFileName[1] == 0) continue;
            std::wstring path = JoinPath(folder, data.cFileName);
            SHFILEINFOW info{};
            if (SHGetFileInfoW(path.c_str(), 0, &info, sizeof(info),
                               SHGFI_DISPLAYNAME)) {
                map[ToLower(info.szDisplayName)] = path;
            }
        } while (FindNextFileW(find, &data));
        FindClose(find);
    };
    addFolder(DesktopPath());
    addFolder(PublicDesktopPath());
    return map;
}

std::wstring PathForListViewItem(HWND listView, int index,
                                 const std::unordered_map<std::wstring, std::wstring>& map) {
    std::wstring name = GetListViewItemText(listView, index);
    if (!name.empty()) {
        auto it = map.find(ToLower(name));
        if (it != map.end()) return it->second;
    }
    return L"";
}

RECT ListViewItemRectScreen(HWND listView, int index) {
    RECT rect{};
    rect.left = LVIR_ICON;
    if (!SendMessageW(listView, LVM_GETITEMRECT, (WPARAM)index, (LPARAM)&rect)) {
        return RECT{};
    }
    POINT topLeft{rect.left, rect.top};
    POINT bottomRight{rect.right, rect.bottom};
    ClientToScreen(listView, &topLeft);
    ClientToScreen(listView, &bottomRight);
    return RECT{topLeft.x, topLeft.y, bottomRight.x, bottomRight.y};
}

RECT ListViewItemBoundsScreen(HWND listView, int index) {
    RECT rect{};
    rect.left = LVIR_BOUNDS;
    if (!SendMessageW(listView, LVM_GETITEMRECT, (WPARAM)index, (LPARAM)&rect)) {
        return RECT{};
    }
    POINT topLeft{rect.left, rect.top};
    POINT bottomRight{rect.right, rect.bottom};
    ClientToScreen(listView, &topLeft);
    ClientToScreen(listView, &bottomRight);
    return RECT{topLeft.x, topLeft.y, bottomRight.x, bottomRight.y};
}

bool ListViewItemPosition(HWND listView, int index, POINT& position) {
    POINT pt{};
    if (!SendMessageW(listView, LVM_GETITEMPOSITION, (WPARAM)index, (LPARAM)&pt)) {
        return false;
    }
    position = pt;
    return true;
}

std::wstring UniqueFolderName(const std::wstring& base) {
    std::wstring desktop = DesktopPath();
    if (desktop.empty()) return L"";
    std::wstring cleaned = base;
    for (auto& c : cleaned) {
        if (wcschr(L"\\/:*?\"<>|", c)) c = L' ';
    }
    while (!cleaned.empty() && (cleaned.back() == L'.' || cleaned.back() == L' ')) {
        cleaned.pop_back();
    }
    if (cleaned.empty()) cleaned = L"Apps";
    for (int i = 1; i < 1000; ++i) {
        std::wstring name = cleaned;
        if (i > 1) name += L" " + std::to_wstring(i);
        std::wstring path = JoinPath(desktop, name);
        if (!PathExists(path)) return path;
    }
    return JoinPath(desktop, cleaned + L" " + std::to_wstring(GetTickCount()));
}

bool WriteAllBytes(const std::wstring& path, const std::vector<BYTE>& bytes) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    BOOL ok = WriteFile(file, bytes.data(), (DWORD)bytes.size(), &written, nullptr);
    CloseHandle(file);
    return ok && written == bytes.size();
}

std::vector<BYTE> Utf16LeWithBom(const std::wstring& text) {
    std::vector<BYTE> bytes;
    bytes.reserve(2 + text.size() * 2);
    bytes.push_back(0xFF);
    bytes.push_back(0xFE);
    const BYTE* raw = (const BYTE*)text.data();
    bytes.insert(bytes.end(), raw, raw + text.size() * 2);
    return bytes;
}

void WriteMarkerFile(const std::wstring& folder) {
    WriteAllBytes(FolderMarkerPath(folder), Utf16LeWithBom(kFolderMarkerText));
    SetFileAttributesW(FolderMarkerPath(folder).c_str(),
                       FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
}

bool MoveIntoFolder(const std::wstring& source, const std::wstring& folder,
                    bool copyOnly) {
    std::wstring name = FileNamePart(source);
    std::wstring dest = JoinPath(folder, name);
    if (_wcsicmp(source.c_str(), dest.c_str()) == 0) return true;
    if (PathExists(dest)) {
        std::wstring base = name;
        std::wstring ext;
        size_t dot = base.find_last_of(L'.');
        if (dot != std::wstring::npos && dot > 0) {
            ext = base.substr(dot);
            base.resize(dot);
        }
        for (int i = 2; i < 1000; ++i) {
            dest = JoinPath(folder, base + L" (" + std::to_wstring(i) + L")" + ext);
            if (!PathExists(dest)) break;
        }
    }
    if (copyOnly) {
        if (CopyFileW(source.c_str(), dest.c_str(), FALSE)) return true;
    } else {
        if (MoveFileExW(source.c_str(), dest.c_str(),
                        MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED)) {
            return true;
        }
        if (CopyFileW(source.c_str(), dest.c_str(), FALSE)) {

            if (DeleteFileW(source.c_str())) return true;
            SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATHW,
                           ParentPath(dest).c_str(), nullptr);
            return true;
        }
    }
    DebugLog(L"MoveIntoFolder failed: %s -> %s (%s)", source.c_str(),
             dest.c_str(), FormatMessageText(GetLastError()).c_str());
    return false;
}

std::shared_ptr<Bitmap> CopyBitmapOwned(Bitmap* source) {
    if (!source) return nullptr;
    int width = source->GetWidth();
    int height = source->GetHeight();
    if (width <= 0 || height <= 0) return nullptr;
    auto owned = std::make_unique<Bitmap>(width, height, PixelFormat32bppPARGB);
    if (owned->GetLastStatus() != Ok) return nullptr;
    Graphics graphics(owned.get());
    graphics.SetCompositingMode(CompositingModeSourceCopy);
    graphics.SetInterpolationMode(InterpolationModeNearestNeighbor);
    graphics.SetPixelOffsetMode(PixelOffsetModeHalf);
    graphics.DrawImage(source, 0, 0, width, height);
    if (owned->GetLastStatus() != Ok) return nullptr;
    return std::shared_ptr<Bitmap>(owned.release());
}

std::shared_ptr<Bitmap> CopyHBitmapToBitmap(HBITMAP hbmp) {
    if (!hbmp) return nullptr;
    BITMAP bm{};
    if (!GetObjectW(hbmp, sizeof(bm), &bm) || bm.bmWidth <= 0 || bm.bmHeight <= 0) {
        return nullptr;
    }
    std::unique_ptr<Bitmap> owned;
    if (bm.bmBits && bm.bmBitsPixel == 32 && bm.bmWidthBytes >= bm.bmWidth * 4) {
        owned = std::make_unique<Bitmap>(bm.bmWidth, bm.bmHeight,
                                         PixelFormat32bppPARGB);
        if (!owned || owned->GetLastStatus() != Ok) return nullptr;
        BitmapData data{};
        Rect rect(0, 0, bm.bmWidth, bm.bmHeight);
        if (owned->LockBits(&rect, ImageLockModeWrite, PixelFormat32bppPARGB,
                            &data) != Ok) {
            return nullptr;
        }
        bool bottomUp = true;
        DIBSECTION dib{};
        if (GetObjectW(hbmp, sizeof(dib), &dib) == sizeof(dib) &&
            dib.dsBmih.biSize == sizeof(BITMAPINFOHEADER)) {
            bottomUp = dib.dsBmih.biHeight > 0;
        }
        size_t rowBytes = (size_t)bm.bmWidth * 4;
        for (int y = 0; y < bm.bmHeight; ++y) {
            const BYTE* srcRow =
                (const BYTE*)bm.bmBits +
                (size_t)(bottomUp ? bm.bmHeight - 1 - y : y) * bm.bmWidthBytes;
            memcpy((BYTE*)data.Scan0 + (size_t)y * data.Stride, srcRow, rowBytes);
        }
        owned->UnlockBits(&data);
    } else {
        std::unique_ptr<Bitmap> source(Bitmap::FromHBITMAP(hbmp, nullptr));
        if (!source || source->GetLastStatus() != Ok) return nullptr;
        owned.reset(source.release());
    }
    if (owned->GetLastStatus() != Ok) return nullptr;
    return std::shared_ptr<Bitmap>(owned.release());
}

std::shared_ptr<Bitmap> LoadShellIconBitmap(const std::wstring& path, int px) {
    if (path.empty()) return nullptr;
    px = ClampInt(px, 16, 256);

    std::shared_ptr<Bitmap> result;
    IShellItem* item = nullptr;
    if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                               IID_PPV_ARGS(&item))) &&
        item) {
        IShellItemImageFactory* factory = nullptr;
        if (SUCCEEDED(item->QueryInterface(IID_PPV_ARGS(&factory))) && factory) {
            HBITMAP hbmp = nullptr;
            SIZE size{px, px};
            if (SUCCEEDED(factory->GetImage(
                    size, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &hbmp)) &&
                hbmp) {
                result = CopyHBitmapToBitmap(hbmp);
                DeleteObject(hbmp);
            }
            factory->Release();
        }
        item->Release();
    }
    if (!result) {
        SHFILEINFOW info{};
        if (SHGetFileInfoW(path.c_str(), 0, &info, sizeof(info),
                           SHGFI_ICON | SHGFI_LARGEICON) &&
            info.hIcon) {
            Bitmap* raw = Bitmap::FromHICON(info.hIcon);
            if (raw) {
                result = CopyBitmapOwned(raw);
                delete raw;
            }
            DestroyIcon(info.hIcon);
        }
    }
    return result;
}

int GetEncoderClsid(const WCHAR* format, CLSID* clsid) {
    UINT num = 0;
    UINT size = 0;
    if (GetImageEncodersSize(&num, &size) != Ok || size == 0) return -1;
    std::vector<BYTE> buffer(size);
    auto* codecs = (ImageCodecInfo*)buffer.data();
    if (GetImageEncoders(num, size, codecs) != Ok) return -1;
    for (UINT i = 0; i < num; ++i) {
        if (_wcsicmp(codecs[i].MimeType, format) == 0) {
            *clsid = codecs[i].Clsid;
            return (int)i;
        }
    }
    return -1;
}

std::vector<BYTE> EncodeBitmapAsPng(Bitmap& bitmap) {
    std::vector<BYTE> result;
    IStream* stream = nullptr;
    if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &stream)) || !stream) {
        return result;
    }
    CLSID pngClsid{};
    if (GetEncoderClsid(L"image/png", &pngClsid) >= 0) {
        if (bitmap.Save(stream, &pngClsid, nullptr) == Ok) {
            HGLOBAL global = nullptr;
            if (SUCCEEDED(GetHGlobalFromStream(stream, &global)) && global) {
                SIZE_T size = GlobalSize(global);
                void* data = GlobalLock(global);
                if (data && size > 0) {
                    result.assign((BYTE*)data, (BYTE*)data + size);
                }
                if (data) GlobalUnlock(global);
            }
        }
    }
    stream->Release();
    return result;
}

#pragma pack(push, 1)
struct IcoHeader {
    WORD reserved;
    WORD type;
    WORD count;
};
struct IcoEntry {
    BYTE width;
    BYTE height;
    BYTE colorCount;
    BYTE reserved;
    WORD planes;
    WORD bitCount;
    DWORD bytesInRes;
    DWORD imageOffset;
};
#pragma pack(pop)

bool SaveBitmapAsIco(Bitmap& master, const std::wstring& path) {
    static const int sizes[] = {16, 20, 24, 32, 40, 48, 64, 128, 256};
    struct PngEntry {
        int size;
        std::vector<BYTE> data;
    };
    std::vector<PngEntry> entries;
    entries.reserve(ARRAYSIZE(sizes));

    for (int size : sizes) {
        std::unique_ptr<Bitmap> scaled(
            new Bitmap(size, size, PixelFormat32bppPARGB));
        if (scaled->GetLastStatus() != Ok) continue;
        Graphics graphics(scaled.get());
        graphics.SetSmoothingMode(SmoothingModeHighQuality);
        graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        graphics.SetPixelOffsetMode(PixelOffsetModeHighQuality);
        graphics.Clear(Color(0, 0, 0, 0));
        graphics.DrawImage(&master, Rect(0, 0, size, size), 0, 0,
                           master.GetWidth(), master.GetHeight(), UnitPixel);
        std::vector<BYTE> png = EncodeBitmapAsPng(*scaled);
        if (!png.empty()) entries.push_back(PngEntry{size, std::move(png)});
    }
    if (entries.empty()) return false;

    IcoHeader header{0, 1, (WORD)entries.size()};
    DWORD offset = sizeof(IcoHeader) + sizeof(IcoEntry) * (DWORD)entries.size();
    std::vector<BYTE> bytes;
    bytes.insert(bytes.end(), (BYTE*)&header, (BYTE*)&header + sizeof(header));
    std::vector<IcoEntry> icoEntries;
    icoEntries.reserve(entries.size());
    for (const auto& entry : entries) {
        IcoEntry ico{};
        ico.width = (BYTE)(entry.size >= 256 ? 0 : entry.size);
        ico.height = (BYTE)(entry.size >= 256 ? 0 : entry.size);
        ico.planes = 1;
        ico.bitCount = 32;
        ico.bytesInRes = (DWORD)entry.data.size();
        ico.imageOffset = offset;
        offset += (DWORD)entry.data.size();
        icoEntries.push_back(ico);
    }
    for (const auto& entry : icoEntries) {
        bytes.insert(bytes.end(), (BYTE*)&entry, (BYTE*)&entry + sizeof(entry));
    }
    for (const auto& entry : entries) {
        bytes.insert(bytes.end(), entry.data.begin(), entry.data.end());
    }

    std::wstring dir = ParentPath(path);
    if (!dir.empty()) SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
    return WriteAllBytes(path, bytes);
}

std::wstring HashString(const std::wstring& text) {
    uint64_t hash = 1469598103934665603ull;
    for (wchar_t c : text) {
        hash ^= (uint64_t)c;
        hash *= 1099511628211ull;
    }
    wchar_t buffer[32];
    swprintf_s(buffer, L"%016llx", (unsigned long long)hash);
    return buffer;
}

void DrawGlyphPlus(Graphics& graphics, const RectF& rect, Color color,
                   float thickness) {
    Pen pen(color, thickness);
    pen.SetStartCap(LineCapRound);
    pen.SetEndCap(LineCapRound);
    graphics.DrawLine(&pen, rect.X + rect.Width * 0.5f, rect.Y + rect.Height * 0.22f,
                      rect.X + rect.Width * 0.5f, rect.Y + rect.Height * 0.78f);
    graphics.DrawLine(&pen, rect.X + rect.Width * 0.22f, rect.Y + rect.Height * 0.5f,
                      rect.X + rect.Width * 0.78f, rect.Y + rect.Height * 0.5f);
}

std::shared_ptr<Bitmap> RenderFolderIcon(const std::vector<std::wstring>& items,
                                         Color accent) {
    const int size = 256;
    auto bitmap = std::make_shared<Bitmap>(size, size, PixelFormat32bppPARGB);
    if (bitmap->GetLastStatus() != Ok) return nullptr;
    Graphics graphics(bitmap.get());
    graphics.SetSmoothingMode(SmoothingModeAntiAlias);
    graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    graphics.SetPixelOffsetMode(PixelOffsetModeHighQuality);
    graphics.SetTextRenderingHint(TextRenderingHintAntiAlias);
    graphics.Clear(Color(0, 0, 0, 0));

    GraphicsPath shape;
    GraphicsPath body;
    AddRoundedRect(body, RectF(18.0f, 46.0f, 220.0f, 192.0f), 42.0f);
    GraphicsPath tab;
    AddRoundedRect(tab, RectF(38.0f, 24.0f, 112.0f, 48.0f), 20.0f);
    shape.AddPath(&tab, FALSE);
    shape.AddPath(&body, FALSE);

    Color top = Mix(Color(255, 44, 46, 58), accent, 0.42);
    Color bottom = Mix(Color(255, 14, 16, 24), accent, 0.20);
    LinearGradientBrush fill(RectF(18.0f, 22.0f, 220.0f, 216.0f), top, bottom,
                             LinearGradientModeVertical);
    graphics.FillPath(&fill, &shape);

    GraphicsPath glowPath;
    glowPath.AddEllipse(-28.0f, 6.0f, 190.0f, 160.0f);
    PathGradientBrush glow(&glowPath);
    glow.SetCenterPoint(PointF(66.0f, 70.0f));
    glow.SetCenterColor(Color(90, accent.GetR(), accent.GetG(), accent.GetB()));
    Color transparentGlow(0, accent.GetR(), accent.GetG(), accent.GetB());
    int glowCount = 1;
    glow.SetSurroundColors(&transparentGlow, &glowCount);
    graphics.FillPath(&glow, &glowPath);

    GraphicsState clipState = graphics.Save();
    graphics.SetClip(&shape, CombineModeReplace);
    RectF glossRect(18.0f, 22.0f, 220.0f, 116.0f);
    LinearGradientBrush gloss(glossRect, Color(72, 255, 255, 255),
                              Color(0, 255, 255, 255),
                              LinearGradientModeVertical);
    graphics.FillRectangle(&gloss, glossRect);

    RectF bottomRect(18.0f, 168.0f, 220.0f, 70.0f);
    LinearGradientBrush shade(bottomRect, Color(0, 0, 0, 0),
                              Color(64, 0, 0, 0),
                              LinearGradientModeVertical);
    graphics.FillRectangle(&shade, bottomRect);
    graphics.Restore(clipState);

    Pen rimTop(Color(80, 255, 255, 255), 2.0f);
    graphics.DrawPath(&rimTop, &shape);
    Pen rimInner(Color(24, 255, 255, 255), 1.0f);
    GraphicsPath inner;
    AddRoundedRect(inner, RectF(21.0f, 49.0f, 214.0f, 186.0f), 39.0f);
    graphics.DrawPath(&rimInner, &inner);

    std::vector<std::shared_ptr<Bitmap>> icons;
    for (size_t i = 0; i < items.size() && i < 4; ++i) {
        auto icon = LoadShellIconBitmap(items[i], 96);
        icons.push_back(icon);
        if (icon) {

        }
    }

    struct Slot {
        float x, y, box;
    };
    std::vector<Slot> slots;
    if (icons.size() == 1) {
        slots.push_back(Slot{86.0f, 92.0f, 84.0f});
    } else if (icons.size() == 2) {
        slots.push_back(Slot{58.0f, 96.0f, 62.0f});
        slots.push_back(Slot{136.0f, 96.0f, 62.0f});
    } else if (icons.size() == 3) {
        slots.push_back(Slot{94.0f, 66.0f, 60.0f});
        slots.push_back(Slot{50.0f, 142.0f, 60.0f});
        slots.push_back(Slot{146.0f, 142.0f, 60.0f});
    } else if (icons.size() == 4) {
        slots.push_back(Slot{50.0f, 66.0f, 58.0f});
        slots.push_back(Slot{148.0f, 66.0f, 58.0f});
        slots.push_back(Slot{50.0f, 146.0f, 58.0f});
        slots.push_back(Slot{148.0f, 146.0f, 58.0f});
    }

    for (size_t i = 0; i < slots.size() && i < icons.size(); ++i) {
        const Slot& slot = slots[i];
        RectF box(slot.x, slot.y, slot.box, slot.box);

        GraphicsPath tile;
        AddRoundedRect(tile, box, slot.box * 0.26f);
        SolidBrush tileFill(Color(70, 7, 9, 14));
        graphics.FillPath(&tileFill, &tile);
        Pen tileRim(Color(38, 255, 255, 255), 1.0f);
        graphics.DrawPath(&tileRim, &tile);
        if (icons[i]) {
            float inset = slot.box * 0.09f;
            RectF iconRect(box.X + inset, box.Y + inset, box.Width - inset * 2,
                           box.Height - inset * 2);
            graphics.DrawImage(icons[i].get(), iconRect);
        } else {
            SolidBrush letter(Color(160, 255, 255, 255));
            Font font(L"Segoe UI", slot.box * 0.42f, FontStyleBold, UnitPixel);
            StringFormat format;
            format.SetAlignment(StringAlignmentCenter);
            format.SetLineAlignment(StringAlignmentCenter);
            graphics.DrawString(L"?", -1, &font, box, &format, &letter);
        }
    }

    if (icons.empty()) {
        GraphicsPath plus;
        AddRoundedRect(plus, RectF(88.0f, 96.0f, 80.0f, 80.0f), 24.0f);
        SolidBrush plusBg(Color(40, 255, 255, 255));
        graphics.FillPath(&plusBg, &plus);
        Pen plusPen(Color(190, 255, 255, 255), 6.0f);
        plusPen.SetStartCap(LineCapRound);
        plusPen.SetEndCap(LineCapRound);
        graphics.DrawLine(&plusPen, 128.0f, 112.0f, 128.0f, 160.0f);
        graphics.DrawLine(&plusPen, 104.0f, 136.0f, 152.0f, 136.0f);
    }

    Pen topLine(Color(115, 255, 255, 255), 1.5f);
    graphics.DrawLine(&topLine, 52.0f, 25.0f, 96.0f, 25.0f);

    return bitmap;
}

std::wstring FolderIconPath(const std::wstring& folder,
                            const std::vector<std::wstring>& items) {
    std::wstring storage;
#ifdef ADF_TEST
    PWSTR localAppData = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, KF_FLAG_DEFAULT,
                                        nullptr, &localAppData)) &&
        localAppData) {
        storage = localAppData;
        CoTaskMemFree(localAppData);
    }
    storage = JoinPath(storage, L"AndroidDesktopFoldersTest");
#else
    wchar_t buffer[MAX_PATH * 4] = L"";
    size_t length = Wh_GetModStoragePath(buffer, ARRAYSIZE(buffer));
    if (length > 0 && length < ARRAYSIZE(buffer)) {
        storage = buffer;
    }
#endif
    if (storage.empty()) {
        PWSTR localAppData = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData,
                                            KF_FLAG_DEFAULT, nullptr,
                                            &localAppData)) &&
            localAppData) {
            storage = localAppData;
            CoTaskMemFree(localAppData);
        }
        storage = JoinPath(storage, L"AndroidDesktopFolders");
    }
    std::wstring signature = folder;
    for (const auto& item : items) signature += L"|" + item;
    signature += L"|" + std::to_wstring((unsigned long long)GetTickCount64());
    std::wstring dir = JoinPath(storage, L"FolderIcons");
    return JoinPath(dir, HashString(signature) + L".ico");
}

bool WriteFolderIconIni(const std::wstring& folder, const std::wstring& iconPath) {
    std::wstring content;
    content += L"[.ShellClassInfo]\r\n";
    content += L"IconResource=" + iconPath + L",0\r\n";
    content += L"IconFile=" + iconPath + L"\r\n";
    content += L"IconIndex=0\r\n";
    content += L"[ViewState]\r\n";
    content += L"Mode=\r\nVid=\r\nFolderType=Generic\r\n";
    std::wstring iniPath = JoinPath(folder, L"desktop.ini");

    SetFileAttributesW(iniPath.c_str(), FILE_ATTRIBUTE_NORMAL);
    bool written = false;
    std::wstring tempPath = iniPath + L".adf-tmp";
    for (int attempt = 0; attempt < 5 && !written; ++attempt) {
        if (WriteAllBytes(tempPath, Utf16LeWithBom(content))) {
            SetFileAttributesW(tempPath.c_str(), FILE_ATTRIBUTE_NORMAL);
            if (MoveFileExW(tempPath.c_str(), iniPath.c_str(),
                            MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
                written = true;
                break;
            }
            DeleteFileW(tempPath.c_str());
        }
        Sleep(30);
    }
    if (!written) {

        SetFileAttributesW(iniPath.c_str(), FILE_ATTRIBUTE_NORMAL);
        written = WriteAllBytes(iniPath, Utf16LeWithBom(content));
    }
    SetFileAttributesW(iniPath.c_str(),
                       FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
    DWORD attrs = GetFileAttributesW(folder.c_str());
    if (attrs != INVALID_FILE_ATTRIBUTES) {
        SetFileAttributesW(folder.c_str(),
                           attrs | FILE_ATTRIBUTE_READONLY |
                               FILE_ATTRIBUTE_SYSTEM);
    }
    if (!written) DebugLog(L"Writing desktop.ini failed for %s", folder.c_str());
    return written;
}

void BumpFolderIconCache(const std::wstring& folder) {
    DWORD attrs = GetFileAttributesW(folder.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) return;
    DWORD readOnlySystem = (attrs | FILE_ATTRIBUTE_READONLY |
                            FILE_ATTRIBUTE_SYSTEM);
    DWORD withoutSystem = ((attrs & ~FILE_ATTRIBUTE_SYSTEM) |
                           FILE_ATTRIBUTE_READONLY);
    SetFileAttributesW(folder.c_str(), withoutSystem);
    SHChangeNotify(SHCNE_ATTRIBUTES, SHCNF_PATHW | SHCNF_FLUSH, folder.c_str(),
                   nullptr);
    Sleep(60);
    SetFileAttributesW(folder.c_str(), readOnlySystem);
    SHChangeNotify(SHCNE_ATTRIBUTES, SHCNF_PATHW | SHCNF_FLUSH, folder.c_str(),
                   nullptr);
}

bool ApplyShellFolderIcon(const std::wstring& folder,
                          const std::wstring& iconPath) {
    DWORD attrs = GetFileAttributesW(folder.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) return false;
    SetFileAttributesW(folder.c_str(),
                       attrs | FILE_ATTRIBUTE_READONLY | FILE_ATTRIBUTE_SYSTEM);

    SHFOLDERCUSTOMSETTINGS fcs{};
    fcs.dwSize = sizeof(fcs);
    fcs.dwMask = FCSM_ICONFILE;
    fcs.dwFlags = FCS_FORCEWRITE;
    fcs.pszIconFile = const_cast<LPWSTR>(iconPath.c_str());
    fcs.cchIconFile = 0;
    fcs.iIconIndex = 0;
    HRESULT hr =
        SHGetSetFolderCustomSettings(&fcs, folder.c_str(), FCS_FORCEWRITE);

    attrs = GetFileAttributesW(folder.c_str());
    if (attrs != INVALID_FILE_ATTRIBUTES) {
        SetFileAttributesW(folder.c_str(),
                           attrs | FILE_ATTRIBUTE_READONLY |
                               FILE_ATTRIBUTE_SYSTEM);
    }
    std::wstring iniPath = JoinPath(folder, L"desktop.ini");
    SetFileAttributesW(iniPath.c_str(),
                       FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
    SHChangeNotify(SHCNE_ATTRIBUTES, SHCNF_PATHW | SHCNF_FLUSH, folder.c_str(),
                   nullptr);
    SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSH, folder.c_str(),
                   nullptr);
    if (FAILED(hr)) {
        DebugLog(L"SHGetSetFolderCustomSettings failed for %s: 0x%08lx",
                 folder.c_str(), (unsigned long)hr);
        return false;
    }
    return true;
}

void RefreshDesktopView();

void RefreshFolderIcon(const std::wstring& folder) {
    if (folder.empty() || !IsOurFolder(folder)) return;
    Settings settings = GetSettings();
    if (!settings.customFolderIcons) return;

    std::vector<std::wstring> items;
    WIN32_FIND_DATAW data{};
    std::wstring pattern = JoinPath(folder, L"*");
    HANDLE find = FindFirstFileW(pattern.c_str(), &data);
    if (find != INVALID_HANDLE_VALUE) {
        do {
            if (data.cFileName[0] == L'.' && data.cFileName[1] == 0) continue;
            if (data.cFileName[0] == L'.' && data.cFileName[1] == L'.') continue;
            if (_wcsicmp(data.cFileName, L"desktop.ini") == 0) continue;
            if (_wcsicmp(data.cFileName, kMarkerName) == 0) continue;
            if (data.dwFileAttributes &
                (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) {
                continue;
            }
            items.push_back(JoinPath(folder, data.cFileName));
        } while (FindNextFileW(find, &data));
        FindClose(find);
    }
    std::sort(items.begin(), items.end(), [](const std::wstring& a,
                                             const std::wstring& b) {
        return _wcsicmp(FileNamePart(a).c_str(), FileNamePart(b).c_str()) < 0;
    });

    Color accent = ParseColor(settings.accentColor, Color(255, 139, 124, 255));
    std::shared_ptr<Bitmap> icon = RenderFolderIcon(items, accent);
    if (!icon) return;
    std::wstring iconPath = FolderIconPath(folder, items);
    if (iconPath.empty() || !SaveBitmapAsIco(*icon, iconPath)) return;
    if (!WriteFolderIconIni(folder, iconPath)) {
        DebugLog(L"Could not write desktop.ini for %s", folder.c_str());
    }
    ApplyShellFolderIcon(folder, iconPath);
    SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW, folder.c_str(), nullptr);
    SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATHW, folder.c_str(), nullptr);
    BumpFolderIconCache(folder);
    DebugLog(L"Refreshed folder icon: %s -> %s", folder.c_str(), iconPath.c_str());
}

struct FolderEntry {
    std::wstring name;
    std::wstring path;
    bool isDir = false;
    uint64_t size = 0;
    uint64_t writeTime = 0;
    std::shared_ptr<Bitmap> icon;
    double hover = 0.0;
};

std::wstring EntryDisplayName(const WIN32_FIND_DATAW& data,
                              const std::wstring& path) {
    SHFILEINFOW info{};
    if (SHGetFileInfoW(path.c_str(), data.dwFileAttributes, &info, sizeof(info),
                       SHGFI_DISPLAYNAME)) {
        return info.szDisplayName;
    }
    return StripShortcutExtension(data.cFileName);
}

std::vector<FolderEntry> ReadFolderEntries(const std::wstring& folder) {
    std::vector<FolderEntry> entries;
    std::wstring pattern = JoinPath(folder, L"*");
    WIN32_FIND_DATAW data{};
    HANDLE find = FindFirstFileW(pattern.c_str(), &data);
    if (find == INVALID_HANDLE_VALUE) return entries;

    do {
        if (data.cFileName[0] == L'.' && data.cFileName[1] == 0) continue;
        if (data.cFileName[0] == L'.' && data.cFileName[1] == L'.') continue;
        if (_wcsicmp(data.cFileName, L"desktop.ini") == 0) continue;
        if (_wcsicmp(data.cFileName, kMarkerName) == 0) continue;
        if (data.dwFileAttributes &
            (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) {
            continue;
        }
        FolderEntry entry;
        entry.path = JoinPath(folder, data.cFileName);
        entry.name = EntryDisplayName(data, entry.path);
        entry.isDir = (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        entry.size = ((uint64_t)data.nFileSizeHigh << 32) | data.nFileSizeLow;
        entry.writeTime = ((uint64_t)data.ftLastWriteTime.dwHighDateTime << 32) |
                          data.ftLastWriteTime.dwLowDateTime;
        entries.push_back(std::move(entry));
    } while (FindNextFileW(find, &data));
    FindClose(find);

    std::sort(entries.begin(), entries.end(),
              [](const FolderEntry& a, const FolderEntry& b) {
                  if (a.isDir != b.isDir) return a.isDir > b.isDir;
                  return _wcsicmp(a.name.c_str(), b.name.c_str()) < 0;
              });
    return entries;
}

uint64_t FolderSignature(const std::vector<FolderEntry>& entries) {
    uint64_t hash = 1469598103934665603ull;
    for (const auto& entry : entries) {
        for (wchar_t c : entry.name) {
            hash ^= (uint64_t)c;
            hash *= 1099511628211ull;
        }
        hash ^= entry.size + entry.writeTime;
        hash *= 1099511628211ull;
    }
    return hash;
}

template <typename T>
class ComPtr {
  public:
    ComPtr() = default;
    ~ComPtr() { Reset(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    ComPtr(ComPtr&& other) noexcept : p_(other.p_) { other.p_ = nullptr; }
    ComPtr& operator=(ComPtr&& other) noexcept {
        if (this != &other) {
            Reset();
            p_ = other.p_;
            other.p_ = nullptr;
        }
        return *this;
    }
    T* Get() const { return p_; }
    T** put() {
        Reset();
        return &p_;
    }
    T* operator->() const { return p_; }
    explicit operator bool() const { return p_ != nullptr; }
    void Reset() {
        if (p_) {
            p_->Release();
            p_ = nullptr;
        }
    }

  private:
    T* p_ = nullptr;
};

bool GetDesktopFolderView(ComPtr<IFolderView>& folderView, HWND* defViewOut) {
    if (defViewOut) *defViewOut = nullptr;
    ComPtr<IShellWindows> shellWindows;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(shellWindows.put()))) ||
        !shellWindows) {
        return false;
    }
    VARIANT loc;
    VARIANT root;
    VariantInit(&loc);
    VariantInit(&root);
    long shellHwnd = 0;
    ComPtr<IDispatch> dispatch;
    HRESULT hr = shellWindows->FindWindowSW(&loc, &root, SWC_DESKTOP, &shellHwnd,
                                           SWFO_NEEDDISPATCH, dispatch.put());
    if (FAILED(hr) || !dispatch) return false;

    ComPtr<IServiceProvider> provider;
    if (FAILED(dispatch->QueryInterface(IID_PPV_ARGS(provider.put()))) ||
        !provider) {
        return false;
    }
    ComPtr<IShellBrowser> browser;
    if (FAILED(provider->QueryService(SID_STopLevelBrowser,
                                      IID_PPV_ARGS(browser.put()))) ||
        !browser) {
        return false;
    }
    ComPtr<IShellView> view;
    if (FAILED(browser->QueryActiveShellView(view.put()))) return false;
    if (defViewOut) view->GetWindow(defViewOut);
    if (FAILED(view->QueryInterface(IID_PPV_ARGS(folderView.put())))) {
        return false;
    }
    return true;
}

void RefreshDesktopView() {
    ComPtr<IShellWindows> shellWindows;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(shellWindows.put()))) ||
        !shellWindows) {
        return;
    }
    VARIANT loc;
    VARIANT root;
    VariantInit(&loc);
    VariantInit(&root);
    long shellHwnd = 0;
    ComPtr<IDispatch> dispatch;
    if (FAILED(shellWindows->FindWindowSW(&loc, &root, SWC_DESKTOP, &shellHwnd,
                                          SWFO_NEEDDISPATCH, dispatch.put())) ||
        !dispatch) {
        return;
    }
    ComPtr<IServiceProvider> provider;
    if (FAILED(dispatch->QueryInterface(IID_PPV_ARGS(provider.put()))) ||
        !provider) {
        return;
    }
    ComPtr<IShellBrowser> browser;
    if (FAILED(provider->QueryService(SID_STopLevelBrowser,
                                      IID_PPV_ARGS(browser.put()))) ||
        !browser) {
        return;
    }
    ComPtr<IShellView> view;
    if (SUCCEEDED(browser->QueryActiveShellView(view.put())) && view) {
        view->Refresh();
        DebugLog(L"Refreshed desktop shell view");
    }
}

bool PositionDesktopItem(const std::wstring& path, POINT position) {
    if (path.empty()) return false;
    ComPtr<IFolderView> view;
    if (!GetDesktopFolderView(view, nullptr) || !view) return false;

    PIDLIST_ABSOLUTE absolute = nullptr;
    if (FAILED(SHParseDisplayName(path.c_str(), nullptr, &absolute, 0, nullptr)) ||
        !absolute) {
        return false;
    }
    PCUITEMID_CHILD child = ILFindLastID(absolute);
    POINT pt = position;

    HWND listView = g_desktopListView.load();
    if (listView) {
        ClientToScreen(listView, &pt);
        HWND defView = GetParent(listView);
        if (defView) ScreenToClient(defView, &pt);
    }
    HRESULT hr = view->SelectAndPositionItems(1, &child, &pt,
                                              SVSI_POSITIONITEM);
    CoTaskMemFree(absolute);
    if (SUCCEEDED(hr)) {
        DebugLog(L"Positioned %s at %ld,%ld", path.c_str(), position.x,
                 position.y);
        return true;
    }
    DebugLog(L"SelectAndPositionItems failed for %s: 0x%08lx", path.c_str(),
             (unsigned long)hr);
    return false;
}

enum class PanelTheme {
    Midnight,
    Frosted,
    Liquid,
    Clear,
    Mica,
    Custom,
};

PanelTheme ParseTheme(const std::wstring& value) {
    if (value == L"frosted") return PanelTheme::Frosted;
    if (value == L"liquid") return PanelTheme::Liquid;
    if (value == L"clear") return PanelTheme::Clear;
    if (value == L"mica") return PanelTheme::Mica;
    if (value == L"custom") return PanelTheme::Custom;
    return PanelTheme::Midnight;
}

struct ThemeMaterial {
    bool lightText = false;
    Color tint = Color(255, 10, 13, 22);
    int tintAlpha = 170;
    int blur = 26;
    double saturation = 1.15;
    double contrast = 1.0;
    int noise = 5;
    int shadowAlpha = 10;
    int gloss = 30;
    int rimTop = 100;
    int rimBottom = 26;
    bool iridescent = false;
    Color accent = Color(255, 139, 124, 255);
};

ThemeMaterial BuildMaterial(const Settings& settings, double backdropLum) {
    ThemeMaterial m;
    m.accent = ParseColor(settings.accentColor, Color(255, 139, 124, 255));
    switch (ParseTheme(settings.theme)) {
        case PanelTheme::Midnight:
            m.tint = Color(255, 10, 13, 22);
            m.tintAlpha = 138;
            m.blur = 26;
            m.saturation = 1.35;
            m.contrast = 1.03;
            m.noise = 0;
            m.shadowAlpha = 11;
            m.gloss = 34;
            m.rimTop = 115;
            m.rimBottom = 30;
            m.lightText = false;
            break;
        case PanelTheme::Frosted:
            m.tint = Color(255, 247, 249, 253);
            m.tintAlpha = 184;
            m.blur = 30;
            m.saturation = 0.95;
            m.contrast = 1.02;
            m.noise = 4;
            m.shadowAlpha = 8;
            m.gloss = 66;
            m.rimTop = 150;
            m.rimBottom = 50;
            m.lightText = true;
            break;
        case PanelTheme::Liquid:
            m.tint = Color(255, 8, 12, 24);
            m.tintAlpha = 150;
            m.blur = 28;
            m.saturation = 1.55;
            m.contrast = 1.03;
            m.noise = 5;
            m.shadowAlpha = 12;
            m.gloss = 40;
            m.rimTop = 160;
            m.rimBottom = 36;
            m.iridescent = true;
            m.lightText = false;
            break;
        case PanelTheme::Clear:
            m.tint = Color(255, 255, 255, 255);
            m.tintAlpha = 38;
            m.blur = 10;
            m.saturation = 1.08;
            m.contrast = 1.0;
            m.noise = 3;
            m.shadowAlpha = 7;
            m.gloss = 26;
            m.rimTop = 120;
            m.rimBottom = 38;
            m.lightText = backdropLum > 0.56;
            break;
        case PanelTheme::Mica:
            m.tint = Color(255, 25, 27, 34);
            m.tintAlpha = 242;
            m.blur = 34;
            m.saturation = 0.9;
            m.contrast = 1.0;
            m.noise = 3;
            m.shadowAlpha = 8;
            m.gloss = 20;
            m.rimTop = 70;
            m.rimBottom = 18;
            m.lightText = false;
            break;
        case PanelTheme::Custom: {
            Color userTint = ParseColor(settings.tintColor, Color(255, 11, 14, 22));
            m.tint = userTint;
            m.tintAlpha = ClampInt(settings.tintOpacity * 255 / 100, 0, 255);
            m.blur = settings.blur;
            m.saturation = 1.12;
            m.contrast = 1.0;
            m.noise = 5;
            m.shadowAlpha = 10;
            m.gloss = 28;
            m.rimTop = 100;
            m.rimBottom = 30;
            double tintLum = (0.2126 * userTint.GetR() + 0.7152 * userTint.GetG() +
                              0.0722 * userTint.GetB()) /
                             255.0;
            double blended = backdropLum * (1.0 - m.tintAlpha / 255.0) +
                             tintLum * (m.tintAlpha / 255.0);
            m.lightText = blended > 0.55;
            break;
        }
    }
    return m;
}

struct FrameBuffer {
    int width = 0;
    int height = 0;
    HDC memDc = nullptr;
    HBITMAP dib = nullptr;
    HBITMAP oldBitmap = nullptr;
    std::unique_ptr<Bitmap> bitmap;
};

struct PanelUi {
    HWND hwnd = nullptr;
    Settings settings;
    std::wstring folderPath;
    std::wstring title;
    std::vector<FolderEntry> entries;
    uint64_t signature = 0;
    UINT dpi = 96;
    RECT iconRect{};
    int selectedSide = 1;
    int bodyW = 0;
    int bodyH = 0;
    int winW = 0;
    int winH = 0;
    int winX = 0;
    int winY = 0;
    int bodyX = 0;
    int bodyY = 0;
    int shadow = 0;
    int pad = 0;
    int headerH = 0;
    int iconPx = 0;
    int labelH = 0;
    int cellW = 0;
    int cellH = 0;
    int gap = 0;
    int gridW = 0;
    int gridH = 0;
    int gridX = 0;
    int gridY = 0;
    int cols = 4;
    int visibleRows = 1;
    int totalRows = 1;
    int radius = 20;
    bool visible = false;
    bool opening = false;
    bool closing = false;
    double anim = 0.0;
    double animFrom = 0.0;
    DWORD animStart = 0;
    double scroll = 0.0;
    int scrollTarget = 0;
    int hover = -1;
    int pressed = -1;
    POINT pressPoint{};
    bool mouseTracking = false;
    bool doubleClickSeen = false;
    bool draggingOut = false;
    bool ownDrag = false;
    bool externalDrag = false;
    bool externalDragInvalid = false;
    std::wstring notice;
    ULONGLONG noticeUntil = 0;
    bool timerNotice = false;
    bool outsideLmbDown = false;
    bool outsideRmbDown = false;
    bool escapeDown = false;
    bool backdropValid = false;
    std::shared_ptr<Bitmap> backdrop;
    double backdropLum = 0.5;
    ThemeMaterial material;
    FrameBuffer frame;
    std::unique_ptr<FontFamily> titleFamily;
    std::unique_ptr<Font> titleFont;
    std::unique_ptr<FontFamily> labelFamily;
    std::unique_ptr<Font> labelFont;
    std::unique_ptr<FontFamily> countFamily;
    std::unique_ptr<Font> countFont;
    std::unique_ptr<Font> emptyTitleFont;
    std::unique_ptr<Font> emptyHintFont;
    std::unique_ptr<Bitmap> noiseTexture;
    std::unique_ptr<Bitmap> shadowTexture;
    bool timerAnim = false;
    bool timerHover = false;
    bool timerScroll = false;
    bool timerOutside = false;
    bool timerWatch = false;
    bool timerPosition = false;
    DWORD lastHoverTick = 0;
    DWORD lastScrollTick = 0;
    std::map<std::wstring, std::shared_ptr<Bitmap>> iconCache;
    PositionRequest* pendingPosition = nullptr;
    bool menuActive = false;
};

PanelUi g_ui;

std::atomic<uint64_t> g_visibleFolderHash{0};

void RenderPanel();
void StartHoverTimer();
void HidePanelImmediate();
void BeginClosePanel();
void ReflowVisiblePanel();
void LoadAndShowPanel(OpenRequest* request);
void RefreshDesktopView();

uint64_t HashString64(const std::wstring& text) {
    uint64_t hash = 1469598103934665603ull;
    for (wchar_t c : text) {
        hash ^= (uint64_t)c;
        hash *= 1099511628211ull;
    }
    return hash;
}

void ResetFonts() {
    g_ui.titleFont.reset();
    g_ui.titleFamily.reset();
    g_ui.labelFont.reset();
    g_ui.labelFamily.reset();
    g_ui.countFont.reset();
    g_ui.countFamily.reset();
    g_ui.emptyTitleFont.reset();
    g_ui.emptyHintFont.reset();
}

void EnsureFonts(UINT dpi) {
    if (g_ui.titleFont && g_ui.labelFont && g_ui.countFont) return;
    ResetFonts();
    double titlePx = ScaleDip(15.5, dpi);
    double labelPx = ScaleDip(11.5, dpi);
    double countPx = ScaleDip(10.5, dpi);
    double emptyPx = ScaleDip(15.0, dpi);
    double hintPx = ScaleDip(10.5, dpi);

    auto makeFamily = [](const wchar_t* first, const wchar_t* fallback)
        -> std::unique_ptr<FontFamily> {
        auto family = std::make_unique<FontFamily>(first);
        if (family->GetLastStatus() != Ok || !family->IsAvailable()) {
            family = std::make_unique<FontFamily>(fallback);
        }
        if (family->GetLastStatus() != Ok || !family->IsAvailable()) {
            return nullptr;
        }
        return family;
    };

    g_ui.titleFamily = makeFamily(L"Segoe UI Variable Display", L"Segoe UI");
    g_ui.labelFamily = makeFamily(L"Segoe UI Variable Text", L"Segoe UI");
    g_ui.countFamily = makeFamily(L"Segoe UI Variable Text", L"Segoe UI");

    if (g_ui.titleFamily) {
        g_ui.titleFont = std::make_unique<Font>(
            g_ui.titleFamily.get(), (REAL)titlePx, FontStyleBold, UnitPixel);
    }
    if (g_ui.labelFamily) {
        g_ui.labelFont = std::make_unique<Font>(
            g_ui.labelFamily.get(), (REAL)labelPx, FontStyleRegular, UnitPixel);
        g_ui.emptyHintFont = std::make_unique<Font>(
            g_ui.labelFamily.get(), (REAL)hintPx, FontStyleRegular, UnitPixel);
    }
    if (g_ui.countFamily) {
        g_ui.countFont = std::make_unique<Font>(
            g_ui.countFamily.get(), (REAL)countPx, FontStyleRegular, UnitPixel);
    }
    if (g_ui.titleFamily) {
        g_ui.emptyTitleFont = std::make_unique<Font>(
            g_ui.titleFamily.get(), (REAL)emptyPx, FontStyleBold, UnitPixel);
    }
}

void EnsureFrameBuffer(int width, int height) {
    if (width <= 0 || height <= 0) return;
    if (g_ui.frame.width == width && g_ui.frame.height == height &&
        g_ui.frame.memDc) {
        return;
    }
    if (g_ui.frame.memDc) {
        g_ui.frame.bitmap.reset();
        if (g_ui.frame.oldBitmap) SelectObject(g_ui.frame.memDc, g_ui.frame.oldBitmap);
        if (g_ui.frame.dib) DeleteObject(g_ui.frame.dib);
        DeleteDC(g_ui.frame.memDc);
        g_ui.frame = FrameBuffer{};
    }
    if (!g_screenDc) g_screenDc = GetDC(nullptr);

    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(g_screenDc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib) DeleteObject(dib);
        return;
    }
    HDC mem = CreateCompatibleDC(g_screenDc);
    if (!mem) {
        DeleteObject(dib);
        return;
    }
    HBITMAP old = (HBITMAP)SelectObject(mem, dib);
    memset(bits, 0, (size_t)width * height * 4);
    g_ui.frame.width = width;
    g_ui.frame.height = height;
    g_ui.frame.memDc = mem;
    g_ui.frame.dib = dib;
    g_ui.frame.oldBitmap = old;
    g_ui.frame.bitmap = std::make_unique<Bitmap>(
        width, height, width * 4, PixelFormat32bppPARGB, (BYTE*)bits);
}

void PresentFrame(int alpha) {
    if (!g_ui.hwnd || !g_ui.frame.memDc || !g_ui.frame.bitmap) return;
    if (!g_screenDc) g_screenDc = GetDC(nullptr);
    POINT src{0, 0};
    SIZE size{g_ui.frame.width, g_ui.frame.height};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, (BYTE)ClampInt(alpha, 0, 255),
                        AC_SRC_ALPHA};
    UpdateLayeredWindow(g_ui.hwnd, g_screenDc, nullptr, &size, g_ui.frame.memDc,
                        &src, 0, &blend, ULW_ALPHA);
}

void CreateNoiseTexture() {
    if (g_ui.noiseTexture) return;
    auto texture = std::make_unique<Bitmap>(128, 128, PixelFormat32bppPARGB);
    if (texture->GetLastStatus() != Ok) return;
    BitmapData data{};
    Rect rect(0, 0, 128, 128);
    if (texture->LockBits(&rect, ImageLockModeWrite, PixelFormat32bppPARGB,
                          &data) == Ok) {
        uint32_t seed = 0x9e3779b9u;
        BYTE* base = (BYTE*)data.Scan0;
        for (int y = 0; y < 128; ++y) {
            BYTE* row = base + (size_t)y * data.Stride;
            for (int x = 0; x < 128; ++x) {
                seed = seed * 1664525u + 1013904223u;
                BYTE alpha = (BYTE)((seed >> 24) % 12);
                row[x * 4 + 0] = alpha;
                row[x * 4 + 1] = alpha;
                row[x * 4 + 2] = alpha;
                row[x * 4 + 3] = alpha;
            }
        }
        texture->UnlockBits(&data);
        g_ui.noiseTexture = std::move(texture);
    }
}

void BoxBlur(Bitmap& bitmap, int radius) {
    if (radius < 1) return;
    int width = (int)bitmap.GetWidth();
    int height = (int)bitmap.GetHeight();
    if (width < 2 || height < 2) return;
    BitmapData data{};
    Rect rect(0, 0, width, height);
    if (bitmap.LockBits(&rect, ImageLockModeRead | ImageLockModeWrite,
                        PixelFormat32bppPARGB, &data) != Ok) {
        return;
    }
    int stride = data.Stride;
    BYTE* base = (BYTE*)data.Scan0;
    std::vector<BYTE> temp((size_t)stride * height);

    for (int y = 0; y < height; ++y) {
        BYTE* row = base + (size_t)y * stride;
        BYTE* out = temp.data() + (size_t)y * stride;
        for (int c = 0; c < 3; ++c) {
            int sum = 0;
            int window = 0;
            for (int dx = -radius; dx <= radius; ++dx) {
                int x = ClampInt(dx, 0, width - 1);
                sum += row[x * 4 + c];
                ++window;
            }
            for (int x = 0; x < width; ++x) {
                out[x * 4 + c] = (BYTE)(sum / window);
                int addX = ClampInt(x + radius + 1, 0, width - 1);
                int subX = ClampInt(x - radius, 0, width - 1);
                sum += row[addX * 4 + c] - row[subX * 4 + c];
            }
        }
        for (int x = 0; x < width; ++x) out[x * 4 + 3] = row[x * 4 + 3];
    }
    for (int x = 0; x < width; ++x) {
        for (int c = 0; c < 3; ++c) {
            int sum = 0;
            int window = 0;
            for (int dy = -radius; dy <= radius; ++dy) {
                int y = ClampInt(dy, 0, height - 1);
                sum += temp[(size_t)y * stride + x * 4 + c];
                ++window;
            }
            for (int y = 0; y < height; ++y) {
                base[(size_t)y * stride + x * 4 + c] = (BYTE)(sum / window);
                int addY = ClampInt(y + radius + 1, 0, height - 1);
                int subY = ClampInt(y - radius, 0, height - 1);
                sum += temp[(size_t)addY * stride + x * 4 + c] -
                       temp[(size_t)subY * stride + x * 4 + c];
            }
        }
    }
    bitmap.UnlockBits(&data);
}

double BitmapLuminance(Bitmap& bitmap) {
    int width = (int)bitmap.GetWidth();
    int height = (int)bitmap.GetHeight();
    if (width < 1 || height < 1) return 0.5;
    BitmapData data{};
    Rect rect(0, 0, width, height);
    if (bitmap.LockBits(&rect, ImageLockModeRead, PixelFormat32bppPARGB, &data) !=
        Ok) {
        return 0.5;
    }
    int stepX = std::max(1, width / 32);
    int stepY = std::max(1, height / 16);
    double sum = 0.0;
    int count = 0;
    for (int y = 0; y < height; y += stepY) {
        BYTE* row = (BYTE*)data.Scan0 + (size_t)y * data.Stride;
        for (int x = 0; x < width; x += stepX) {
            BYTE* p = row + x * 4;
            sum += 0.0722 * p[0] + 0.7152 * p[1] + 0.2126 * p[2];
            ++count;
        }
    }
    bitmap.UnlockBits(&data);
    return count ? ClampDouble(sum / (count * 255.0), 0.0, 1.0) : 0.5;
}

void AdjustBackdrop(Bitmap& bitmap, double saturation, double contrast) {
    if (std::fabs(saturation - 1.0) < 0.001 &&
        std::fabs(contrast - 1.0) < 0.001) {
        return;
    }
    int width = (int)bitmap.GetWidth();
    int height = (int)bitmap.GetHeight();
    BitmapData data{};
    Rect rect(0, 0, width, height);
    if (bitmap.LockBits(&rect, ImageLockModeRead | ImageLockModeWrite,
                        PixelFormat32bppPARGB, &data) != Ok) {
        return;
    }
    for (int y = 0; y < height; ++y) {
        BYTE* row = (BYTE*)data.Scan0 + (size_t)y * data.Stride;
        for (int x = 0; x < width; ++x) {
            BYTE* p = row + x * 4;
            double b = p[0], g = p[1], r = p[2];
            double luma = 0.299 * r + 0.587 * g + 0.114 * b;
            r = luma + (r - luma) * saturation;
            g = luma + (g - luma) * saturation;
            b = luma + (b - luma) * saturation;
            r = (r - 128.0) * contrast + 128.0;
            g = (g - 128.0) * contrast + 128.0;
            b = (b - 128.0) * contrast + 128.0;
            p[2] = (BYTE)ClampInt((int)lround(r), 0, 255);
            p[1] = (BYTE)ClampInt((int)lround(g), 0, 255);
            p[0] = (BYTE)ClampInt((int)lround(b), 0, 255);
        }
    }
    bitmap.UnlockBits(&data);
}

void CaptureBackdrop() {
    g_ui.backdrop.reset();
    g_ui.backdropValid = false;
    if (!g_ui.hwnd || g_ui.bodyW < 16 || g_ui.bodyH < 16) return;
    if (!g_screenDc) g_screenDc = GetDC(nullptr);

    int capW = g_ui.bodyW;
    int capH = g_ui.bodyH;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = capW;
    info.bmiHeader.biHeight = -capH;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(g_screenDc, &info, DIB_RGB_COLORS, &bits,
                                   nullptr, 0);
    if (!dib || !bits) {
        if (dib) DeleteObject(dib);
        return;
    }
    HDC mem = CreateCompatibleDC(g_screenDc);
    HBITMAP old = mem ? (HBITMAP)SelectObject(mem, dib) : nullptr;
    BOOL copied = FALSE;
    if (mem) {
        copied = BitBlt(mem, 0, 0, capW, capH, g_screenDc, g_ui.bodyX,
                        g_ui.bodyY, SRCCOPY);
        SelectObject(mem, old);
        DeleteDC(mem);
    }
    if (!copied) {
        DeleteObject(dib);
        return;
    }
    BYTE* bytes = (BYTE*)bits;
    for (int i = 0; i < capW * capH; ++i) bytes[i * 4 + 3] = 255;

    auto backdrop =
        std::make_unique<Bitmap>(capW, capH, PixelFormat32bppPARGB);
    if (backdrop->GetLastStatus() == Ok) {
        {
            Bitmap source(capW, capH, capW * 4, PixelFormat32bppPARGB, bytes);
            Graphics graphics(backdrop.get());
            graphics.SetCompositingMode(CompositingModeSourceCopy);
            graphics.SetInterpolationMode(InterpolationModeNearestNeighbor);
            graphics.DrawImage(&source, 0, 0, capW, capH);
        }
        int blurRadius =
            (int)lround(g_ui.material.blur * g_ui.dpi / 96.0);
        blurRadius = ClampInt(blurRadius, 0, 48);
        if (blurRadius > 0) {
            BoxBlur(*backdrop, blurRadius);
            BoxBlur(*backdrop, blurRadius);
        }
        AdjustBackdrop(*backdrop, g_ui.material.saturation,
                       g_ui.material.contrast);
        g_ui.backdropLum = BitmapLuminance(*backdrop);
        if (ParseTheme(g_ui.settings.theme) == PanelTheme::Custom ||
            ParseTheme(g_ui.settings.theme) == PanelTheme::Clear) {
            g_ui.material = BuildMaterial(g_ui.settings, g_ui.backdropLum);
        }
        g_ui.backdrop = std::move(backdrop);
        g_ui.backdropValid = true;
    }
    DeleteObject(dib);
}

Color TextColor() {
    if (g_ui.material.lightText) return Color(255, 27, 29, 36);
    return Color(255, 250, 250, 255);
}

Color DimTextColor(int alpha) {
    if (g_ui.material.lightText) return Color((BYTE)alpha, 45, 47, 56);
    return Color((BYTE)alpha, 240, 242, 250);
}

void SetFontIfNeeded() {
    EnsureFonts(g_ui.dpi);
}

double PanelAnchorX() {
    return (double)((g_ui.iconRect.left + g_ui.iconRect.right) / 2 - g_ui.winX);
}

double PanelAnchorY() {
    return (double)((g_ui.iconRect.top + g_ui.iconRect.bottom) / 2 - g_ui.winY);
}

double AnimationScale() {
    return 0.90 + 0.10 * ClampDouble(g_ui.anim, 0.0, 1.0);
}

double AnimationShiftX() {
    double t = 1.0 - ClampDouble(g_ui.anim, 0.0, 1.0);
    double direction = g_ui.selectedSide > 0 ? -1.0 : 1.0;
    return direction * t * ScaleDip(9.0, g_ui.dpi);
}

void ComputePanelLayout() {
    g_ui.winX = g_ui.winX;
    g_ui.dpi = DpiForRect(g_ui.iconRect);
    SetFontIfNeeded();
    int count = (int)g_ui.entries.size();
    g_ui.shadow = ScaleDip(kShadowDip, g_ui.dpi);
    g_ui.pad = ScaleDip(kPanelPadDip, g_ui.dpi);
    g_ui.gap = ScaleDip(g_ui.settings.gap, g_ui.dpi);
    g_ui.iconPx = ScaleDip(g_ui.settings.iconSize, g_ui.dpi);
    g_ui.labelH = g_ui.settings.showLabels ? ScaleDip(31, g_ui.dpi) : 0;
    g_ui.cellW = g_ui.iconPx + ScaleDip(28, g_ui.dpi);
    g_ui.cellH = g_ui.iconPx + g_ui.labelH + ScaleDip(16, g_ui.dpi);
    g_ui.headerH = ScaleDip(kHeaderDip, g_ui.dpi);
    g_ui.radius = ScaleDip(g_ui.settings.cornerRadius, g_ui.dpi);

    int cols = g_ui.settings.columns;
    if (count > 0) {
        cols = std::min(cols, std::max(2, count));
    } else {
        cols = 2;
    }
    g_ui.cols = std::max(2, cols);
    g_ui.totalRows = count > 0 ? (count + g_ui.cols - 1) / g_ui.cols : 1;
    g_ui.visibleRows = std::min(
        std::max(1, g_ui.settings.visibleRows),
        std::max(1, g_ui.totalRows));
    g_ui.gridW = g_ui.cols * g_ui.cellW + (g_ui.cols - 1) * g_ui.gap;
    g_ui.gridH = g_ui.visibleRows * g_ui.cellH +
                 (g_ui.visibleRows - 1) * g_ui.gap;
    g_ui.bodyW = std::max(ScaleDip(286, g_ui.dpi), g_ui.gridW + g_ui.pad * 2);
    g_ui.bodyH = g_ui.headerH + g_ui.gridH + g_ui.pad + ScaleDip(4, g_ui.dpi);
    if (count == 0) {
        g_ui.bodyW = ScaleDip(304, g_ui.dpi);
        g_ui.bodyH = ScaleDip(178, g_ui.dpi);
    }
    g_ui.winW = g_ui.bodyW + g_ui.shadow * 2;
    g_ui.winH = g_ui.bodyH + g_ui.shadow * 2;
    g_ui.gridX = g_ui.shadow + g_ui.pad;
    g_ui.gridY = g_ui.shadow + g_ui.headerH;
    g_ui.scrollTarget = ClampInt(
        g_ui.scrollTarget, 0, std::max(0, g_ui.totalRows - g_ui.visibleRows));
    if (g_ui.scrollTarget == 0) g_ui.scroll = 0.0;
    g_ui.scroll = ClampDouble(g_ui.scroll, 0.0,
                              (double)std::max(0, g_ui.totalRows -
                                                      g_ui.visibleRows));
}

void PositionPanelWindow() {
    if (!g_ui.hwnd) return;
    HMONITOR monitor = MonitorFromRect(&g_ui.iconRect, MONITOR_DEFAULTTONEAREST);
    MONITORINFO monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    GetMonitorInfoW(monitor, &monitorInfo);
    RECT work = monitorInfo.rcWork;
    int margin = ScaleDip(10, g_ui.dpi);
    int gap = ScaleDip(12, g_ui.dpi);

    int iconCenterY = (g_ui.iconRect.top + g_ui.iconRect.bottom) / 2;
    int rightSpace = work.right - g_ui.iconRect.right;
    int leftSpace = g_ui.iconRect.left - work.left;

    int side = g_ui.settings.openSide;
    if (side == 0) {
        side = (rightSpace >= g_ui.bodyW + gap + margin ||
                rightSpace >= leftSpace)
                   ? 1
                   : 2;
    }
    if (side == 1 && rightSpace < g_ui.bodyW + gap + margin) {
        if (leftSpace >= g_ui.bodyW + gap + margin) {
            side = 2;
        }
    } else if (side == 2 && leftSpace < g_ui.bodyW + gap + margin) {
        if (rightSpace >= g_ui.bodyW + gap + margin) {
            side = 1;
        }
    }
    g_ui.selectedSide = side;

    int bodyLeft = side == 1 ? g_ui.iconRect.right + gap
                             : g_ui.iconRect.left - gap - g_ui.bodyW;
    bodyLeft = ClampInt(bodyLeft, work.left + margin,
                        work.right - g_ui.bodyW - margin);
    int bodyTop = iconCenterY - g_ui.bodyH * 42 / 100;
    bodyTop = ClampInt(bodyTop, work.top + margin,
                       work.bottom - g_ui.bodyH - margin);
    g_ui.bodyX = bodyLeft;
    g_ui.bodyY = bodyTop;
    g_ui.winX = bodyLeft - g_ui.shadow;
    g_ui.winY = bodyTop - g_ui.shadow;

    SetWindowPos(g_ui.hwnd, HWND_TOPMOST, g_ui.winX, g_ui.winY, g_ui.winW,
                 g_ui.winH, SWP_NOACTIVATE | SWP_NOOWNERZORDER);
}

void RebuildEntries() {
    g_ui.entries = ReadFolderEntries(g_ui.folderPath);
    g_ui.signature = FolderSignature(g_ui.entries);
    g_ui.iconCache.clear();
    int iconRequest = g_ui.iconPx > 0 ? g_ui.iconPx : 64;
    for (auto& entry : g_ui.entries) {
        auto it = g_ui.iconCache.find(entry.path);
        if (it == g_ui.iconCache.end()) {
            auto icon = LoadShellIconBitmap(entry.path, iconRequest);
            it = g_ui.iconCache.emplace(entry.path, icon).first;
        }
        entry.icon = it->second;
    }
}

void ReloadPanelEntries(bool reflow) {
    if (g_ui.folderPath.empty()) return;
    g_ui.entries = ReadFolderEntries(g_ui.folderPath);
    uint64_t newSignature = FolderSignature(g_ui.entries);
    bool changed = newSignature != g_ui.signature;
    g_ui.signature = newSignature;
    if (!changed && !reflow) return;

    int iconRequest = g_ui.iconPx > 0 ? g_ui.iconPx : 64;
    for (auto& entry : g_ui.entries) {
        auto it = g_ui.iconCache.find(entry.path);
        if (it == g_ui.iconCache.end()) {
            auto icon = LoadShellIconBitmap(entry.path, iconRequest);
            it = g_ui.iconCache.emplace(entry.path, icon).first;
        }
        entry.icon = it->second;
        entry.hover = 0.0;
    }
    if (g_ui.hover >= (int)g_ui.entries.size()) g_ui.hover = -1;
    if (g_ui.pressed >= (int)g_ui.entries.size()) g_ui.pressed = -1;
    g_ui.iconCache.clear();
    for (const auto& entry : g_ui.entries) {
        auto it = g_ui.iconCache.find(entry.path);
        if (it == g_ui.iconCache.end()) {
            g_ui.iconCache.emplace(entry.path, entry.icon);
        }
    }
    if (reflow) {
        if (g_ui.visible) {
            ReflowVisiblePanel();
        } else {
            ComputePanelLayout();
            PositionPanelWindow();
            g_ui.backdrop.reset();
            g_ui.backdropValid = false;
        }
    }
}

void DrawTextShadowed(Graphics& graphics, const std::wstring& text, Font* font,
                      const RectF& rect, StringFormat* format, Color color,
                      bool shadow) {
    if (!font || text.empty()) return;
    if (shadow) {
        SolidBrush shadowBrush(Color(90, 0, 0, 0));
        RectF shifted(rect.X, rect.Y + 1.0f, rect.Width, rect.Height);
        graphics.DrawString(text.c_str(), -1, font, shifted, format, &shadowBrush);
    }
    SolidBrush brush(color);
    graphics.DrawString(text.c_str(), -1, font, rect, format, &brush);
}

void DrawFolderGlyph(Graphics& graphics, const RectF& rect, Color color) {
    GraphicsPath path;
    AddRoundedRect(path, RectF(rect.X, rect.Y + rect.Height * 0.16f, rect.Width,
                               rect.Height * 0.84f),
                   rect.Height * 0.22f);
    GraphicsPath tab;
    AddRoundedRect(tab, RectF(rect.X + rect.Width * 0.08f, rect.Y,
                              rect.Width * 0.42f, rect.Height * 0.36f),
                   rect.Height * 0.12f);
    path.AddPath(&tab, FALSE);
    SolidBrush brush(color);
    graphics.FillPath(&brush, &path);
}

void DrawPanelMaterial(Graphics& graphics, const RectF& body) {
    float radius = ClampRoundRectRadius(body, (float)g_ui.radius);
    GraphicsPath bodyPath;
    AddRoundedRect(bodyPath, body, radius);

    int shadowStrength = std::max(10, g_ui.material.shadowAlpha);
    for (int i = 6; i >= 1; --i) {
        double expand = i * ScaleDip(2.8, g_ui.dpi);
        RectF shadowRect(body.X - (REAL)expand,
                         body.Y - (REAL)(expand * 0.42) + ScaleDip(1.5, g_ui.dpi),
                         body.Width + (REAL)(expand * 2),
                         body.Height + (REAL)(expand * 2));
        GraphicsPath shadowPath;
        AddRoundedRect(shadowPath, shadowRect,
                       (float)(radius + expand));
        int alpha = (int)lround(shadowStrength * 1.7);
        SolidBrush brush(Color((BYTE)ClampInt(alpha, 4, 255), 0, 0, 0));
        graphics.FillPath(&brush, &shadowPath);
    }

    GraphicsState state = graphics.Save();
    graphics.SetClip(&bodyPath, CombineModeReplace);

    if (g_ui.backdropValid && g_ui.backdrop) {
        graphics.DrawImage(g_ui.backdrop.get(), body);
    } else {
        LinearGradientBrush fallback(body,
                                     Mix(WithAlpha(g_ui.material.tint, 255),
                                         Color(255, 255, 255, 255), 0.12),
                                     WithAlpha(g_ui.material.tint, 255),
                                     LinearGradientModeVertical);
        graphics.FillRectangle(&fallback, body);
    }

    if (g_ui.material.tintAlpha > 0) {
        SolidBrush tint(WithAlpha(g_ui.material.tint, g_ui.material.tintAlpha));
        graphics.FillRectangle(&tint, body);
    }

    {
        GraphicsPath glowPath;
        glowPath.AddEllipse(body.X - body.Width * 0.22f,
                            body.Y - body.Height * 0.30f, body.Width * 0.9f,
                            body.Height * 0.85f);
        PathGradientBrush glow(&glowPath);
        glow.SetCenterPoint(PointF(body.X + body.Width * 0.16f,
                                   body.Y + body.Height * 0.08f));
        glow.SetCenterColor(
            WithAlpha(g_ui.material.accent, g_ui.material.lightText ? 34 : 44));
        Color surround(0, g_ui.material.accent.GetR(),
                       g_ui.material.accent.GetG(),
                       g_ui.material.accent.GetB());
        int colors = 1;
        glow.SetSurroundColors(&surround, &colors);
        graphics.FillPath(&glow, &glowPath);
    }

    if (g_ui.material.gloss > 0) {
        RectF glossRect(body.X, body.Y, body.Width, body.Height * 0.45f);
        LinearGradientBrush gloss(
            glossRect,
            Color((BYTE)g_ui.material.gloss, 255, 255, 255),
            Color(0, 255, 255, 255), LinearGradientModeVertical);
        graphics.FillRectangle(&gloss, glossRect);
    }

    {
        RectF shadeRect(body.X, body.Y + body.Height * 0.56f, body.Width,
                        body.Height * 0.44f);
        LinearGradientBrush shade(shadeRect, Color(0, 0, 0, 0),
                                  Color(g_ui.material.lightText ? 14 : 34, 0, 0,
                                        0),
                                  LinearGradientModeVertical);
        graphics.FillRectangle(&shade, shadeRect);
    }

    graphics.Restore(state);

    LinearGradientBrush rimBrush(
        RectF(body.X, body.Y, body.Width, body.Height),
        Color((BYTE)g_ui.material.rimTop, 255, 255, 255),
        Color((BYTE)g_ui.material.rimBottom, 255, 255, 255),
        LinearGradientModeVertical);
    Pen rim(&rimBrush, (REAL)std::max(1.0, ScaleDip(1.0, g_ui.dpi)));
    graphics.DrawPath(&rim, &bodyPath);

    Pen outer(Color(g_ui.material.lightText ? 34 : 28, 0, 0, 0), 1.0f);
    graphics.DrawPath(&outer, &bodyPath);

    if (g_ui.material.iridescent) {
        RectF inner(body.X + 1.5f, body.Y + 1.5f, body.Width - 3.0f,
                    body.Height - 3.0f);
        GraphicsPath innerPath;
        AddRoundedRect(innerPath, inner, std::max(2.0f, radius - 1.5f));
        Color colors[] = {Color(0, 255, 255, 255),
                          Color(92, 120, 220, 255),
                          Color(72, 255, 190, 255),
                          Color(84, 255, 180, 255),
                          Color(0, 255, 255, 255)};
        REAL positions[] = {0.0f, 0.28f, 0.55f, 0.8f, 1.0f};
        LinearGradientBrush irid(RectF(body.X, body.Y, body.Width, body.Height),
                                 Color(0, 255, 255, 255),
                                 Color(0, 255, 255, 255),
                                 LinearGradientModeHorizontal);
        irid.SetInterpolationColors(colors, positions, 5);
        Pen pen(&irid, 1.2f);
        graphics.DrawPath(&pen, &innerPath);
    }

    {
        double anchorY = ClampDouble(PanelAnchorY(),
                                     body.Y + radius + 8.0,
                                     body.Y + body.Height - radius - 8.0);
        double dotX = g_ui.selectedSide == 1
                          ? body.X - ScaleDip(9.0, g_ui.dpi)
                          : body.X + body.Width + ScaleDip(9.0, g_ui.dpi);
        double glowSize = ScaleDip(26.0, g_ui.dpi);
        GraphicsPath glowPath;
        glowPath.AddEllipse((REAL)(dotX - glowSize / 2),
                            (REAL)(anchorY - glowSize / 2), (REAL)glowSize,
                            (REAL)glowSize);
        PathGradientBrush glow(&glowPath);
        glow.SetCenterColor(WithAlpha(g_ui.material.accent, 145));
        Color surround(0, g_ui.material.accent.GetR(),
                       g_ui.material.accent.GetG(),
                       g_ui.material.accent.GetB());
        int colors = 1;
        glow.SetSurroundColors(&surround, &colors);
        graphics.FillPath(&glow, &glowPath);
        SolidBrush dot(g_ui.material.accent);
        graphics.FillEllipse(&dot, (REAL)(dotX - 2.5), (REAL)(anchorY - 2.5),
                            5.0f, 5.0f);
    }
}

std::wstring CountLabel(int count) {
    if (count == 1) return L"1 app";
    return std::to_wstring(count) + L" apps";
}

void DrawHeader(Graphics& graphics, const RectF& body) {
    double dpi = g_ui.dpi;
    Color text = TextColor();
    double pad = g_ui.pad;
    double headerTop = body.Y;
    double iconSize = ScaleDip(17.0, dpi);
    RectF glyph(body.X + pad, headerTop + (g_ui.headerH - iconSize) / 2,
                iconSize, iconSize);
    DrawFolderGlyph(graphics, glyph, WithAlpha(g_ui.material.accent, 235));

    double titleX = glyph.X + glyph.Width + ScaleDip(9.0, dpi);
    double chipWidth = 0.0;
    std::wstring chip = CountLabel((int)g_ui.entries.size());
    StringFormat chipFormat;
    chipFormat.SetAlignment(StringAlignmentCenter);
    chipFormat.SetLineAlignment(StringAlignmentCenter);
    chipFormat.SetFormatFlags(StringFormatFlagsNoWrap);
    if (g_ui.countFont) {
        RectF measure;
        RectF limit(0, 0, 300.0f, g_ui.headerH);
        graphics.MeasureString(chip.c_str(), -1, g_ui.countFont.get(), limit,
                               &chipFormat, &measure);
        chipWidth = measure.Width + ScaleDip(18.0, dpi);
    }
    double chipHeight = ScaleDip(22.0, dpi);
    double chipX = body.X + body.Width - pad - chipWidth;
    double chipY = headerTop + (g_ui.headerH - chipHeight) / 2;
    if (!g_ui.entries.empty() && g_ui.countFont) {
        GraphicsPath chipPath;
        AddRoundedRect(chipPath, RectF((REAL)chipX, (REAL)chipY,
                                       (REAL)chipWidth, (REAL)chipHeight),
                       (float)(chipHeight / 2));
        SolidBrush chipFill(
            g_ui.material.lightText ? Color(24, 25, 27, 34)
                                    : Color(24, 255, 255, 255));
        graphics.FillPath(&chipFill, &chipPath);
        if (g_ui.material.lightText) {
            Pen chipRim(Color(26, 0, 0, 0), 1.0f);
            graphics.DrawPath(&chipRim, &chipPath);
        }
        SolidBrush chipText(DimTextColor(g_ui.material.lightText ? 150 : 160));
        graphics.DrawString(chip.c_str(), -1, g_ui.countFont.get(),
                            RectF((REAL)chipX, (REAL)chipY, (REAL)chipWidth,
                                  (REAL)chipHeight),
                            &chipFormat, &chipText);
    }

    double titleRight = (g_ui.entries.empty() || !g_ui.countFont)
                            ? body.X + body.Width - pad
                            : chipX - ScaleDip(10.0, dpi);
    RectF titleRect((REAL)titleX, (REAL)headerTop,
                    (REAL)std::max(10.0, titleRight - titleX),
                    (REAL)g_ui.headerH);
    StringFormat titleFormat;
    titleFormat.SetAlignment(StringAlignmentNear);
    titleFormat.SetLineAlignment(StringAlignmentCenter);
    titleFormat.SetFormatFlags(StringFormatFlagsNoWrap);
    titleFormat.SetTrimming(StringTrimmingEllipsisCharacter);
    DrawTextShadowed(graphics, g_ui.title, g_ui.titleFont.get(), titleRect,
                     &titleFormat, text, true);

    Pen line(g_ui.material.lightText ? Color(22, 20, 22, 30)
                                     : Color(18, 255, 255, 255),
             (REAL)std::max(1.0, ScaleDip(1.0, dpi)));
    double lineY = headerTop + g_ui.headerH - 1;
    graphics.DrawLine(&line, (REAL)(body.X + pad), (REAL)lineY,
                      (REAL)(body.X + body.Width - pad), (REAL)lineY);
}

RectF CellRect(int index) {
    if (index < 0 || index >= (int)g_ui.entries.size()) return RectF();
    int row = index / g_ui.cols;
    int col = index % g_ui.cols;
    int rowCount = std::min(g_ui.cols, (int)g_ui.entries.size() - row * g_ui.cols);
    int rowWidth = rowCount * g_ui.cellW + (rowCount - 1) * g_ui.gap;
    double rowStart = g_ui.gridX + (g_ui.gridW - rowWidth) / 2.0;
    double x = rowStart + col * (g_ui.cellW + g_ui.gap);
    double y = g_ui.gridY + row * (g_ui.cellH + g_ui.gap) -
               g_ui.scroll * (g_ui.cellH + g_ui.gap);
    return RectF((REAL)x, (REAL)y, (REAL)g_ui.cellW, (REAL)g_ui.cellH);
}

void DrawItem(Graphics& graphics, int index) {
    if (index < 0 || index >= (int)g_ui.entries.size()) return;
    const FolderEntry& entry = g_ui.entries[index];
    RectF cell = CellRect(index);
    if (cell.Y + cell.Height < g_ui.gridY - 2 ||
        cell.Y > g_ui.gridY + g_ui.gridH + 2) {
        return;
    }
    double hover = ClampDouble(entry.hover, 0.0, 1.0);
    double dpi = g_ui.dpi;

    GraphicsState itemState = graphics.Save();
    RectF clip((REAL)(g_ui.gridX - g_ui.pad), (REAL)g_ui.gridY,
               (REAL)(g_ui.gridW + g_ui.pad * 2), (REAL)g_ui.gridH);
    graphics.SetClip(clip, CombineModeIntersect);

    if (hover > 0.001) {
        RectF highlight(cell.X - ScaleDip(3.0, dpi), cell.Y - ScaleDip(3.0, dpi),
                        cell.Width + ScaleDip(6.0, dpi),
                        cell.Height + ScaleDip(6.0, dpi));
        GraphicsPath highlightPath;
        AddRoundedRect(highlightPath, highlight,
                       (float)ScaleDip(14.0, dpi));
        SolidBrush fill(WithAlpha(g_ui.material.accent,
                                  (int)lround(38.0 * hover)));
        graphics.FillPath(&fill, &highlightPath);
        Pen rim(WithAlpha(g_ui.material.accent,
                          (int)lround(78.0 * hover)),
                (REAL)std::max(1.0, ScaleDip(1.0, dpi)));
        graphics.DrawPath(&rim, &highlightPath);
    }

    double iconSize = g_ui.iconPx * (1.0 + 0.035 * hover);
    double iconX = cell.X + (cell.Width - iconSize) / 2.0;
    double iconY = cell.Y + ScaleDip(4.0, dpi) -
                   ScaleDip(1.5, dpi) * hover;
    RectF iconRect((REAL)iconX, (REAL)iconY, (REAL)iconSize, (REAL)iconSize);

    if (entry.icon) {
        graphics.DrawImage(entry.icon.get(), iconRect);
    } else {
        GraphicsPath placeholder;
        AddRoundedRect(placeholder, iconRect, (float)(iconSize * 0.24));
        SolidBrush fill(g_ui.material.lightText ? Color(36, 20, 22, 30)
                                                : Color(52, 255, 255, 255));
        graphics.FillPath(&fill, &placeholder);
        wchar_t letter[2] = {
            (wchar_t)towupper(entry.name.empty() ? L'?' : entry.name[0]), 0};
        SolidBrush letterBrush(DimTextColor(200));
        StringFormat centered;
        centered.SetAlignment(StringAlignmentCenter);
        centered.SetLineAlignment(StringAlignmentCenter);
        if (g_ui.titleFont) {
            graphics.DrawString(letter, -1, g_ui.titleFont.get(), iconRect,
                                &centered, &letterBrush);
        }
    }

    if (g_ui.settings.showLabels && g_ui.labelFont) {
        RectF labelRect((REAL)(cell.X + 2), (REAL)(iconRect.Y + iconSize +
                                                  ScaleDip(5.0, dpi)),
                        (REAL)(cell.Width - 4), (REAL)g_ui.labelH);
        StringFormat labelFormat;
        labelFormat.SetAlignment(StringAlignmentCenter);
        labelFormat.SetLineAlignment(StringAlignmentNear);
        labelFormat.SetTrimming(StringTrimmingEllipsisCharacter);
        labelFormat.SetFormatFlags(StringFormatFlagsLineLimit);
        int alpha = (int)lround(196.0 + 59.0 * hover);
        Color color = DimTextColor(alpha);
        if (g_ui.material.lightText) {
            color = Color((BYTE)alpha, 28, 30, 37);
        } else {
            color = Color((BYTE)alpha, 246, 247, 253);
        }
        SolidBrush text(color);
        graphics.DrawString(entry.name.c_str(), -1, g_ui.labelFont.get(), labelRect,
                            &labelFormat, &text);
    }

    graphics.Restore(itemState);
}

void DrawEmptyState(Graphics& graphics, const RectF& body) {
    double dpi = g_ui.dpi;
    double iconSize = ScaleDip(48.0, dpi);
    RectF glyph(body.X + (body.Width - iconSize) / 2,
                body.Y + body.Height * 0.24f, (REAL)iconSize, (REAL)iconSize);
    DrawFolderGlyph(graphics, glyph, WithAlpha(g_ui.material.accent, 150));

    StringFormat format;
    format.SetAlignment(StringAlignmentCenter);
    format.SetLineAlignment(StringAlignmentCenter);
    format.SetFormatFlags(StringFormatFlagsNoWrap);

    if (g_ui.emptyTitleFont) {
        SolidBrush text(TextColor());
        graphics.DrawString(L"Empty folder", -1, g_ui.emptyTitleFont.get(),
                            RectF(body.X + g_ui.pad,
                                  body.Y + body.Height * 0.49f,
                                  body.Width - g_ui.pad * 2,
                                  ScaleDip(26, dpi)),
                            &format, &text);
    }
    if (g_ui.emptyHintFont) {
        SolidBrush hint(DimTextColor(140));
        graphics.DrawString(L"Drag apps onto this folder", -1,
                            g_ui.emptyHintFont.get(),
                            RectF(body.X + g_ui.pad,
                                  body.Y + body.Height * 0.64f,
                                  body.Width - g_ui.pad * 2,
                                  ScaleDip(24, dpi)),
                            &format, &hint);
    }
}

void DrawScrollbar(Graphics& graphics, const RectF& body) {
    if (g_ui.totalRows <= g_ui.visibleRows) return;
    double dpi = g_ui.dpi;
    double trackX = body.X + body.Width - ScaleDip(7.0, dpi);
    double trackY = g_ui.gridY + ScaleDip(2.0, dpi);
    double trackH = g_ui.gridH - ScaleDip(4.0, dpi);
    double thumbH = std::max(ScaleDip(28.0, dpi),
                            trackH * g_ui.visibleRows / g_ui.totalRows);
    double scrollRange = (double)std::max(1, g_ui.totalRows - g_ui.visibleRows);
    double t = ClampDouble(g_ui.scroll / scrollRange, 0.0, 1.0);
    double thumbY = trackY + (trackH - thumbH) * t;

    GraphicsPath track;
    AddRoundedRect(track, RectF((REAL)(trackX - 1.5), (REAL)trackY,
                                (REAL)3.0, (REAL)trackH),
                   (float)1.5);
    SolidBrush trackFill(WithAlpha(TextColor(), 30));
    graphics.FillPath(&trackFill, &track);

    GraphicsPath thumb;
    AddRoundedRect(thumb, RectF((REAL)(trackX - 2.0), (REAL)thumbY,
                                (REAL)4.0, (REAL)thumbH),
                   (float)2.0);
    SolidBrush thumbFill(WithAlpha(g_ui.material.accent, 185));
    graphics.FillPath(&thumbFill, &thumb);
}

void DrawStatusPill(Graphics& graphics, const RectF& body,
                    const std::wstring& text, Color fillColor,
                    Color textColor) {
    if (!g_ui.countFont || text.empty()) return;
    double dpi = g_ui.dpi;
    StringFormat format;
    format.SetAlignment(StringAlignmentCenter);
    format.SetLineAlignment(StringAlignmentCenter);
    format.SetFormatFlags(StringFormatFlagsNoWrap);
    RectF measureRect;
    RectF limit(0, 0, 400.0f, 200.0f);
    graphics.MeasureString(text.c_str(), -1, g_ui.countFont.get(), limit,
                           &format, &measureRect);
    double pillW = measureRect.Width + ScaleDip(24.0, dpi);
    double pillH = ScaleDip(26.0, dpi);
    RectF pill((REAL)(body.X + (body.Width - pillW) / 2),
               (REAL)(body.Y + body.Height - pillH - ScaleDip(12.0, dpi)),
               (REAL)pillW, (REAL)pillH);
    GraphicsPath pillPath;
    AddRoundedRect(pillPath, pill, (float)(pillH / 2));
    SolidBrush pillFill(WithAlpha(fillColor, 235));
    graphics.FillPath(&pillFill, &pillPath);
    SolidBrush textBrush(textColor);
    graphics.DrawString(text.c_str(), -1, g_ui.countFont.get(), pill, &format,
                        &textBrush);
}

void DrawExternalDropState(Graphics& graphics, const RectF& body) {
    if (!g_ui.externalDrag) return;
    double dpi = g_ui.dpi;
    bool invalid = g_ui.externalDragInvalid;
    Color status = invalid ? Color(255, 255, 105, 105)
                           : g_ui.material.accent;
    float radius = ClampRoundRectRadius(body, (float)g_ui.radius);
    RectF inner(body.X + 4, body.Y + 4, body.Width - 8, body.Height - 8);
    GraphicsPath path;
    AddRoundedRect(path, inner, std::max(2.0f, radius - 4.0f));
    if (invalid) {
        SolidBrush wash(Color(20, 255, 80, 80));
        graphics.FillPath(&wash, &path);
    }
    Pen pen(WithAlpha(status, 220), (REAL)std::max(1.0, ScaleDip(1.5, dpi)));
    pen.SetDashStyle(DashStyleDash);
    graphics.DrawPath(&pen, &path);

    std::wstring text = invalid ? L"Can't move a folder into itself"
                                : L"Drop to add";
    Color textColor = invalid ? Color(255, 255, 255, 255)
                              : (g_ui.material.lightText
                                     ? Color(255, 20, 22, 30)
                                     : Color(255, 255, 255, 255));
    DrawStatusPill(graphics, body, text, status, textColor);
}

void DrawNotice(Graphics& graphics, const RectF& body) {
    if (g_ui.notice.empty() || g_ui.externalDrag) return;
    DrawStatusPill(graphics, body, g_ui.notice, Color(255, 255, 105, 105),
                   Color(255, 255, 255, 255));
}

void RenderPanel() {
    if (!g_ui.frame.bitmap) return;
    SetFontIfNeeded();
    Graphics graphics(g_ui.frame.bitmap.get());
    graphics.SetSmoothingMode(SmoothingModeAntiAlias);
    graphics.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    graphics.SetPixelOffsetMode(PixelOffsetModeHighQuality);
    graphics.SetTextRenderingHint(TextRenderingHintAntiAlias);
    graphics.Clear(Color(0, 0, 0, 0));

    double anchorX = PanelAnchorX();
    double anchorY = PanelAnchorY();
    double scale = AnimationScale();
    double shiftX = AnimationShiftX();

    GraphicsState globalState = graphics.Save();
    graphics.TranslateTransform((REAL)(anchorX + shiftX), (REAL)anchorY);
    graphics.ScaleTransform((REAL)scale, (REAL)scale);
    graphics.TranslateTransform((REAL)-anchorX, (REAL)-anchorY);

    RectF body((REAL)(g_ui.shadow), (REAL)(g_ui.shadow), (REAL)g_ui.bodyW,
               (REAL)g_ui.bodyH);
    DrawPanelMaterial(graphics, body);

    GraphicsState clipState = graphics.Save();
    GraphicsPath bodyPath;
    AddRoundedRect(bodyPath, body,
                   ClampRoundRectRadius(body, (float)g_ui.radius));
    graphics.SetClip(&bodyPath, CombineModeIntersect);

    DrawHeader(graphics, body);
    if (g_ui.entries.empty()) {
        DrawEmptyState(graphics, body);
    } else {
        for (int i = 0; i < (int)g_ui.entries.size(); ++i) {
            DrawItem(graphics, i);
        }
    }
    DrawScrollbar(graphics, body);
    DrawExternalDropState(graphics, body);
    DrawNotice(graphics, body);
    graphics.Restore(clipState);
    graphics.Restore(globalState);

    int alpha = (int)lround(255.0 * ClampDouble(g_ui.anim, 0.0, 1.0));
    PresentFrame(alpha);
}

double EaseOutCubic(double t) {
    t = ClampDouble(t, 0.0, 1.0);
    return 1.0 - std::pow(1.0 - t, 3.0);
}

void StopTimer(UINT_PTR id, bool& flag) {
    if (g_ui.hwnd && flag) {
        KillTimer(g_ui.hwnd, id);
        flag = false;
    }
}

void StartAnimTimer() {
    if (!g_ui.hwnd) return;
    if (!g_ui.timerAnim) {
        g_ui.animStart = GetTickCount();
        g_ui.animFrom = g_ui.anim;
        SetTimer(g_ui.hwnd, kTimerAnim, 8, nullptr);
        g_ui.timerAnim = true;
    }
}

void StartHoverTimer() {
    if (!g_ui.hwnd || !g_ui.settings.animations) {
        for (int i = 0; i < (int)g_ui.entries.size(); ++i) {
            g_ui.entries[i].hover = i == g_ui.hover ? 1.0 : 0.0;
        }
        RenderPanel();
        return;
    }
    if (!g_ui.timerHover) {
        g_ui.lastHoverTick = GetTickCount();
        SetTimer(g_ui.hwnd, kTimerHover, 15, nullptr);
        g_ui.timerHover = true;
    }
}

void StartScrollTimer() {
    if (!g_ui.hwnd || !g_ui.settings.animations) {
        g_ui.scroll = g_ui.scrollTarget;
        RenderPanel();
        return;
    }
    if (!g_ui.timerScroll) {
        g_ui.lastScrollTick = GetTickCount();
        SetTimer(g_ui.hwnd, kTimerScroll, 15, nullptr);
        g_ui.timerScroll = true;
    }
}

void ShowPanelNotice(const std::wstring& text) {
    if (!g_ui.hwnd || text.empty()) return;
    if (!g_ui.visible) {
        MessageBeep(MB_ICONWARNING);
        return;
    }
    g_ui.notice = text;
    g_ui.noticeUntil = GetTickCount64() + 1800;
    if (!g_ui.timerNotice) {
        SetTimer(g_ui.hwnd, kTimerNotice, 100, nullptr);
        g_ui.timerNotice = true;
    }
    RenderPanel();
}

void StopOutsideTimer() {
    StopTimer(kTimerOutside, g_ui.timerOutside);
}

void StopWatchTimer() {
    StopTimer(kTimerWatch, g_ui.timerWatch);
}

void StopAllPanelTimers() {
    if (!g_ui.hwnd) return;
    KillTimer(g_ui.hwnd, kTimerAnim);
    KillTimer(g_ui.hwnd, kTimerWatch);
    KillTimer(g_ui.hwnd, kTimerOutside);
    KillTimer(g_ui.hwnd, kTimerHover);
    KillTimer(g_ui.hwnd, kTimerScroll);
    KillTimer(g_ui.hwnd, kTimerNotice);
    g_ui.timerNotice = false;
    g_ui.timerAnim = false;
    g_ui.timerHover = false;
    g_ui.timerScroll = false;
    g_ui.timerOutside = false;
    g_ui.timerWatch = false;

}

void ReflowVisiblePanel() {
    if (!g_ui.hwnd) return;
    bool wasVisible = g_ui.visible && IsWindowVisible(g_ui.hwnd);
    if (wasVisible) ShowWindow(g_ui.hwnd, SW_HIDE);
    ComputePanelLayout();
    PositionPanelWindow();
    EnsureFrameBuffer(g_ui.winW, g_ui.winH);
    g_ui.backdrop.reset();
    g_ui.backdropValid = false;
    g_ui.material = BuildMaterial(g_ui.settings, g_ui.backdropLum);
    CaptureBackdrop();
    RenderPanel();
    if (wasVisible) {
        ShowWindow(g_ui.hwnd, SW_SHOWNOACTIVATE);
        SetWindowPos(g_ui.hwnd, HWND_TOPMOST, g_ui.winX, g_ui.winY, g_ui.winW,
                     g_ui.winH, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}

void HidePanelImmediate() {
    if (!g_ui.hwnd) return;
    g_ui.visible = false;
    g_ui.opening = false;
    g_ui.closing = false;
    g_ui.anim = 0.0;
    g_ui.draggingOut = false;
    g_ui.externalDrag = false;
    g_ui.externalDragInvalid = false;
    g_ui.notice.clear();
    g_ui.noticeUntil = 0;
    g_ui.hover = -1;
    g_ui.pressed = -1;
    g_visibleFolderHash.store(0);
    ShowWindow(g_ui.hwnd, SW_HIDE);
    StopAllPanelTimers();
}

void BeginClosePanel() {
    if (!g_ui.visible) return;
    g_visibleFolderHash.store(0);
    if (!g_ui.settings.animations) {
        HidePanelImmediate();
        return;
    }
    g_ui.closing = true;
    g_ui.opening = false;
    g_ui.animFrom = g_ui.anim;
    g_ui.animStart = GetTickCount();
    StartAnimTimer();
}

void LoadAndShowPanel(OpenRequest* request) {
    if (!request) return;
    std::wstring path = request->folderPath;
    RECT iconRect = request->iconRect;
    bool toggle = request->toggle;
    delete request;

    if (path.empty() || !IsOurFolder(path)) {
        DebugLog(L"Open panel requested for invalid folder: %s", path.c_str());
        return;
    }
    if (g_ui.visible && _wcsicmp(g_ui.folderPath.c_str(), path.c_str()) == 0 &&
        !g_ui.closing) {
        if (toggle) BeginClosePanel();
        return;
    }

    g_ui.settings = GetSettings();
    g_ui.folderPath = path;
    g_ui.title = FileNamePart(path);
    g_ui.iconRect = iconRect;
    g_ui.scroll = 0.0;
    g_ui.scrollTarget = 0;
    g_ui.hover = -1;
    g_ui.pressed = -1;
    g_ui.closing = false;
    g_ui.draggingOut = false;
    g_ui.externalDrag = false;
    g_ui.externalDragInvalid = false;
    g_ui.notice.clear();
    g_ui.noticeUntil = 0;
    g_ui.mouseTracking = false;
    g_ui.iconCache.clear();
    ResetFonts();

    ShowWindow(g_ui.hwnd, SW_HIDE);
    StopAllPanelTimers();
    g_ui.visible = true;

    g_ui.dpi = DpiForRect(iconRect);
    g_ui.entries = ReadFolderEntries(path);
    g_ui.signature = FolderSignature(g_ui.entries);
    g_ui.iconPx = ScaleDip(g_ui.settings.iconSize, g_ui.dpi);
    g_ui.iconCache.clear();
    for (auto& entry : g_ui.entries) {
        auto icon = LoadShellIconBitmap(entry.path, g_ui.iconPx);
        entry.icon = icon;
        g_ui.iconCache[entry.path] = icon;
        entry.hover = 0.0;
    }
    ComputePanelLayout();
    g_ui.material = BuildMaterial(g_ui.settings, 0.5);
    PositionPanelWindow();
    EnsureFrameBuffer(g_ui.winW, g_ui.winH);
    if (g_ui.settings.animations) {
        g_ui.anim = g_ui.visible ? 0.0 : 0.0;
    } else {
        g_ui.anim = 1.0;
    }
    CaptureBackdrop();
    g_visibleFolderHash.store(HashString64(path));

    RenderPanel();
    ShowWindow(g_ui.hwnd, SW_SHOWNOACTIVATE);
    SetWindowPos(g_ui.hwnd, HWND_TOPMOST, g_ui.winX, g_ui.winY, g_ui.winW,
                 g_ui.winH, SWP_NOACTIVATE | SWP_SHOWWINDOW);

    if (g_ui.settings.animations) {
        g_ui.opening = true;
        g_ui.animStart = GetTickCount();
        g_ui.animFrom = 0.0;
        StartAnimTimer();
    } else {
        g_ui.anim = 1.0;
        RenderPanel();
    }

    if (!g_ui.timerOutside) {
        SetTimer(g_ui.hwnd, kTimerOutside, 30, nullptr);
        g_ui.timerOutside = true;
    }
    if (!g_ui.timerWatch) {
        SetTimer(g_ui.hwnd, kTimerWatch, 700, nullptr);
        g_ui.timerWatch = true;
    }
    DebugLog(L"Opened panel for %s (%zu items)", path.c_str(),
             g_ui.entries.size());
}

void AddToFolderNow(AddToFolderRequest* request) {
    if (!request) return;
    std::wstring folder = request->folderPath;
    std::vector<std::wstring> paths = std::move(request->paths);
    delete request;
    if (!IsOurFolder(folder)) return;
    bool changed = false;
    for (const auto& path : paths) {
        if (path.empty()) continue;
        if (_wcsicmp(ParentPath(path).c_str(), folder.c_str()) == 0) continue;
        if (IsDirectory(path) &&
            path.size() >= folder.size() &&
            _wcsnicmp(path.c_str(), folder.c_str(), path.size()) == 0) {
            continue;
        }
        if (MoveIntoFolder(path, folder, false)) changed = true;
    }
    if (changed) {
        SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATHW, DesktopPath().c_str(),
                       nullptr);
    }

    if (IsOurFolder(folder)) {
        RefreshFolderIcon(folder);
        SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW, folder.c_str(), nullptr);
        if (g_ui.visible &&
            _wcsicmp(g_ui.folderPath.c_str(), folder.c_str()) == 0) {
            ReloadPanelEntries(true);
            RenderPanel();
        }
    }
}

void InjectItemsIntoFolder(const std::wstring& folder,
                           const std::vector<std::wstring>& paths) {
    if (folder.empty() || paths.empty()) return;
    auto* request = new AddToFolderRequest{folder, paths};
    if (g_ui.hwnd) {
        PostMessageW(g_ui.hwnd, kMsgAddToFolder, 0, (LPARAM)request);
        return;
    }
    delete request;
}

void CreateFolderNow(CreateFolderRequest* request) {
    if (!request) return;
    std::wstring target = request->targetPath;
    std::vector<std::wstring> sources = std::move(request->sourcePaths);
    POINT targetPos = request->targetPosition;
    RECT targetRect = request->targetIconRect;
    delete request;

    Settings settings = GetSettings();
    if (target.empty()) return;

    if (IsOurFolder(target)) {
        InjectItemsIntoFolder(target, sources);
        return;
    }
    if (IsDirectory(target)) return;

    std::wstring folder = UniqueFolderName(settings.folderName);
    if (folder.empty()) return;
    SHCreateDirectoryExW(nullptr, folder.c_str(), nullptr);
    if (!IsDirectory(folder)) {
        DebugLog(L"Create folder failed: %s (%s)", folder.c_str(),
                 FormatMessageText(GetLastError()).c_str());
        return;
    }
    WriteMarkerFile(folder);

    bool movedAny = false;
    if (PathExists(target) && !IsDirectory(target)) {
        if (MoveIntoFolder(target, folder, false)) movedAny = true;
    }
    for (const auto& path : sources) {
        if (path.empty()) continue;
        if (_wcsicmp(path.c_str(), target.c_str()) == 0) continue;
        if (PathExists(path) && MoveIntoFolder(path, folder, false)) {
            movedAny = true;
        }
    }
    if (!movedAny) {

        RemoveDirectoryW(folder.c_str());
        return;
    }

    RefreshFolderIcon(folder);
    SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATHW, DesktopPath().c_str(), nullptr);
    SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW, folder.c_str(), nullptr);

    if (!PositionDesktopItem(folder, targetPos) && g_ui.hwnd) {
        if (g_ui.pendingPosition) {
            delete g_ui.pendingPosition;
            g_ui.pendingPosition = nullptr;
        }
        g_ui.pendingPosition = new PositionRequest{folder, targetPos, 0};
        SetTimer(g_ui.hwnd, kTimerPosition, 180, nullptr);
        g_ui.timerPosition = true;
    }

    DebugLog(L"Created folder %s", folder.c_str());
    auto* open = new OpenRequest{folder, targetRect, false};
    PostMessageW(g_ui.hwnd, kMsgOpenFolder, 0, (LPARAM)open);
}

void RemoveFromFolder(int index) {
    if (index < 0 || index >= (int)g_ui.entries.size()) return;
    std::wstring source = g_ui.entries[index].path;
    std::wstring desktop = DesktopPath();
    if (desktop.empty() || !PathExists(source)) return;
    std::wstring name = FileNamePart(source);
    std::wstring dest = JoinPath(desktop, name);
    if (PathExists(dest)) {
        std::wstring base = StripShortcutExtension(name);
        std::wstring ext = name.size() > base.size() ? name.substr(base.size())
                                                     : L"";
        for (int i = 2; i < 1000; ++i) {
            dest = JoinPath(desktop, base + L" (" + std::to_wstring(i) + L")" +
                                        ext);
            if (!PathExists(dest)) break;
        }
    }
    if (!MoveFileExW(source.c_str(), dest.c_str(),
                     MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING)) {
        MessageBeep(MB_ICONERROR);
        return;
    }
    RefreshFolderIcon(g_ui.folderPath);
    SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATHW, desktop.c_str(), nullptr);
    ReloadPanelEntries(true);
    RenderPanel();
}

void DeleteFromFolder(int index) {
    if (index < 0 || index >= (int)g_ui.entries.size()) return;
    std::wstring path = g_ui.entries[index].path;
    if (!PathExists(path)) return;
    std::wstring doubleNull;
    doubleNull.reserve(path.size() + 2);
    doubleNull.append(path.c_str(), path.size());
    doubleNull.push_back(0);
    doubleNull.push_back(0);
    SHFILEOPSTRUCTW op{};
    op.wFunc = FO_DELETE;
    op.pFrom = doubleNull.c_str();
    op.fFlags = FOF_ALLOWUNDO | FOF_NOCONFIRMATION | FOF_SILENT |
                FOF_NOERRORUI;
    if (SHFileOperationW(&op) == 0) {
        RefreshFolderIcon(g_ui.folderPath);
        SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATHW, DesktopPath().c_str(),
                       nullptr);
        ReloadPanelEntries(true);
        RenderPanel();
    }
}

void LaunchItem(int index) {
    if (index < 0 || index >= (int)g_ui.entries.size()) return;
    std::wstring path = g_ui.entries[index].path;
    if (!PathExists(path)) return;
    SHELLEXECUTEINFOW exec{};
    exec.cbSize = sizeof(exec);
    exec.fMask = SEE_MASK_NOASYNC | SEE_MASK_UNICODE;
    exec.lpVerb = L"open";
    exec.lpFile = path.c_str();
    exec.nShow = SW_SHOWNORMAL;
    if (ShellExecuteExW(&exec)) {
        BeginClosePanel();
    } else {
        MessageBeep(MB_ICONERROR);
    }
}

void ShowInExplorer(const std::wstring& path) {
    std::wstring args = L"/select,\"" + path + L"\"";
    ShellExecuteW(nullptr, L"open", L"explorer.exe", args.c_str(), nullptr,
                  SW_SHOWNORMAL);
}

void OpenFolderInExplorer(const std::wstring& folder) {
    ShellExecuteW(nullptr, L"open", folder.c_str(), nullptr, nullptr,
                  SW_SHOWNORMAL);
}

void ShowItemContextMenu(int index, POINT screen) {
    if (index < 0 || index >= (int)g_ui.entries.size()) return;
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, 1, L"Open");
    AppendMenuW(menu, MF_STRING, 2, L"Show in Explorer");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 3, L"Remove from folder");
    AppendMenuW(menu, MF_STRING, 4, L"Delete");
    g_ui.menuActive = true;
    int command = TrackPopupMenuEx(
        menu, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY, screen.x,
        screen.y, g_ui.hwnd, nullptr);
    g_ui.menuActive = false;
    DestroyMenu(menu);
    PostMessageW(g_ui.hwnd, WM_NULL, 0, 0);
    switch (command) {
        case 1:
            LaunchItem(index);
            break;
        case 2:
            ShowInExplorer(g_ui.entries[index].path);
            break;
        case 3:
            RemoveFromFolder(index);
            break;
        case 4:
            DeleteFromFolder(index);
            break;
        default:
            break;
    }
}

void ShowPanelContextMenu(POINT screen) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, 1, L"Open folder");
    AppendMenuW(menu, MF_STRING, 2, L"Refresh");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 3, L"Close");
    g_ui.menuActive = true;
    int command = TrackPopupMenuEx(
        menu, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY, screen.x,
        screen.y, g_ui.hwnd, nullptr);
    g_ui.menuActive = false;
    DestroyMenu(menu);
    PostMessageW(g_ui.hwnd, WM_NULL, 0, 0);
    if (command == 1) {
        OpenFolderInExplorer(g_ui.folderPath);
    } else if (command == 2) {
        ReloadPanelEntries(true);
        RenderPanel();
    } else if (command == 3) {
        BeginClosePanel();
    }
}

int HitTestItem(POINT client) {
    if (client.x < g_ui.gridX || client.x > g_ui.gridX + g_ui.gridW ||
        client.y < g_ui.gridY || client.y > g_ui.gridY + g_ui.gridH) {
        return -1;
    }
    for (int i = 0; i < (int)g_ui.entries.size(); ++i) {
        RectF cell = CellRect(i);
        if (cell.Y + cell.Height < g_ui.gridY ||
            cell.Y > g_ui.gridY + g_ui.gridH) {
            continue;
        }
        if (client.x >= cell.X && client.x <= cell.X + cell.Width &&
            client.y >= cell.Y && client.y <= cell.Y + cell.Height) {
            return i;
        }
    }
    return -1;
}

bool PointInBodyScreen(POINT screen) {
    return screen.x >= g_ui.bodyX && screen.x < g_ui.bodyX + g_ui.bodyW &&
           screen.y >= g_ui.bodyY && screen.y < g_ui.bodyY + g_ui.bodyH;
}

void StartItemDrag(int index) {
    if (index < 0 || index >= (int)g_ui.entries.size()) return;
    std::wstring path = g_ui.entries[index].path;
    if (!PathExists(path)) return;
    ReleaseCapture();

    std::wstring folder = g_ui.folderPath;
    std::wstring parent = ParentPath(path);

    PIDLIST_ABSOLUTE parentPidl = nullptr;
    PIDLIST_ABSOLUTE itemPidl = nullptr;
    if (FAILED(SHParseDisplayName(parent.c_str(), nullptr, &parentPidl, 0,
                                  nullptr)) ||
        !parentPidl) {
        return;
    }
    if (FAILED(SHParseDisplayName(path.c_str(), nullptr, &itemPidl, 0, nullptr)) ||
        !itemPidl) {
        CoTaskMemFree(parentPidl);
        return;
    }
    PCUITEMID_CHILD child = ILFindLastID(itemPidl);
    IDataObject* data = nullptr;
    HRESULT hr = SHCreateDataObject(parentPidl, 1, &child, nullptr,
                                     IID_IDataObject, (void**)&data);
    CoTaskMemFree(parentPidl);
    CoTaskMemFree(itemPidl);
    if (FAILED(hr) || !data) {
        DebugLog(L"SHCreateDataObject failed: 0x%08lx", (unsigned long)hr);
        return;
    }

    class DragSource final : public IDropSource {
      public:
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
            if (!ppv) return E_POINTER;
            if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IDropSource)) {
                *ppv = static_cast<IDropSource*>(this);
                AddRef();
                return S_OK;
            }
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        ULONG STDMETHODCALLTYPE AddRef() override {
            return (ULONG)InterlockedIncrement(&ref_);
        }
        ULONG STDMETHODCALLTYPE Release() override {
            LONG count = InterlockedDecrement(&ref_);
            if (count == 0) delete this;
            return (ULONG)count;
        }
        HRESULT STDMETHODCALLTYPE QueryContinueDrag(BOOL escape, DWORD keys) override {
            if (escape) return DRAGDROP_S_CANCEL;
            if (!(keys & MK_LBUTTON)) return DRAGDROP_S_DROP;
            return S_OK;
        }
        HRESULT STDMETHODCALLTYPE GiveFeedback(DWORD) override {
            return DRAGDROP_S_USEDEFAULTCURSORS;
        }

      private:
        LONG ref_ = 1;
    };

    auto* source = new DragSource();
    g_ui.ownDrag = true;
    g_ui.draggingOut = true;
    g_ui.pressed = -1;
    RenderPanel();
    DWORD effect = DROPEFFECT_MOVE | DROPEFFECT_COPY;
    hr = DoDragDrop(data, source, DROPEFFECT_MOVE | DROPEFFECT_COPY, &effect);
    source->Release();
    data->Release();
    g_ui.ownDrag = false;
    g_ui.draggingOut = false;

    if (PathExists(path)) {

        ReloadPanelEntries(true);
    } else {
        RefreshFolderIcon(folder);
        SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATHW, DesktopPath().c_str(),
                       nullptr);
        ReloadPanelEntries(true);
    }
    if (g_ui.hover >= (int)g_ui.entries.size()) g_ui.hover = -1;
    RenderPanel();
    if (hr == DRAGDROP_S_CANCEL) {
        DebugLog(L"Drag cancelled");
    }
}

void EnsureHoverTracking(HWND hwnd) {
    if (!g_ui.mouseTracking) {
        TRACKMOUSEEVENT track{};
        track.cbSize = sizeof(track);
        track.dwFlags = TME_LEAVE;
        track.hwndTrack = hwnd;
        if (TrackMouseEvent(&track)) g_ui.mouseTracking = true;
    }
}

void UpdateOutsideTimer() {
    if (!g_ui.visible || g_ui.menuActive || g_ui.draggingOut) return;
    bool lmb = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    bool rmb = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
    bool esc = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0;

    if (esc && !g_ui.escapeDown) {
        g_ui.escapeDown = true;
        BeginClosePanel();
        return;
    }
    if (!esc) g_ui.escapeDown = false;

    bool lmbPressed = lmb && !g_ui.outsideLmbDown;
    bool rmbPressed = rmb && !g_ui.outsideRmbDown;
    g_ui.outsideLmbDown = lmb;
    g_ui.outsideRmbDown = rmb;
    if (!lmbPressed && !rmbPressed) return;

    POINT pt{};
    GetCursorPos(&pt);
    if (PointInBodyScreen(pt)) return;

    RECT anchor = g_ui.iconRect;
    anchor.left -= ScaleDip(18, g_ui.dpi);
    anchor.right += ScaleDip(18, g_ui.dpi);
    anchor.top -= ScaleDip(6, g_ui.dpi);
    anchor.bottom += ScaleDip(42, g_ui.dpi);
    if (lmbPressed && PtInRect(&anchor, pt)) return;
    BeginClosePanel();
}

void UpdateWatchTimer() {
    if (!g_ui.visible || g_ui.menuActive || g_ui.draggingOut) return;
    if (g_ui.folderPath.empty() || !IsOurFolder(g_ui.folderPath)) {
        HidePanelImmediate();
        return;
    }
    auto entries = ReadFolderEntries(g_ui.folderPath);
    uint64_t sig = FolderSignature(entries);
    if (sig != g_ui.signature) {
        g_ui.entries = std::move(entries);
        g_ui.signature = sig;
        for (auto& entry : g_ui.entries) {
            auto it = g_ui.iconCache.find(entry.path);
            if (it == g_ui.iconCache.end()) {
                auto icon = LoadShellIconBitmap(entry.path, g_ui.iconPx);
                it = g_ui.iconCache.emplace(entry.path, icon).first;
            }
            entry.icon = it->second;
            entry.hover = 0.0;
        }
        if (g_ui.hover >= (int)g_ui.entries.size()) g_ui.hover = -1;
        RefreshFolderIcon(g_ui.folderPath);
        ReflowVisiblePanel();
    }
}

void HandlePositionTimer() {
    if (!g_ui.pendingPosition) {
        KillTimer(g_ui.hwnd, kTimerPosition);
        g_ui.timerPosition = false;
        return;
    }
    PositionRequest* request = g_ui.pendingPosition;
    if (PositionDesktopItem(request->folderPath, request->position) ||
        ++request->attempts >= 15) {
        g_ui.pendingPosition = nullptr;
        delete request;
        KillTimer(g_ui.hwnd, kTimerPosition);
        g_ui.timerPosition = false;
    }
}

UINT ShellIdListFormat() {
    static UINT format = RegisterClipboardFormatW(L"Shell IDList Array");
    return format;
}

bool CanAcceptData(IDataObject* data) {
    if (!data) return false;
    FORMATETC format{};
    format.dwAspect = DVASPECT_CONTENT;
    format.lindex = -1;
    format.tymed = TYMED_HGLOBAL;
    format.cfFormat = CF_HDROP;
    if (data->QueryGetData(&format) == S_OK) return true;
    format.cfFormat = (CLIPFORMAT)ShellIdListFormat();
    return format.cfFormat && data->QueryGetData(&format) == S_OK;
}

void ExtractDataPaths(IDataObject* data, std::vector<std::wstring>& paths) {
    paths.clear();
    if (!data) return;
    ComPtr<IShellItemArray> array;
    if (SUCCEEDED(SHCreateShellItemArrayFromDataObject(
            data, IID_PPV_ARGS(array.put()))) &&
        array) {
        DWORD count = 0;
        if (SUCCEEDED(array->GetCount(&count))) {
            for (DWORD i = 0; i < count; ++i) {
                ComPtr<IShellItem> item;
                if (SUCCEEDED(array->GetItemAt(i, item.put())) && item) {
                    PWSTR path = nullptr;
                    if (SUCCEEDED(item->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING,
                                                       &path)) &&
                        path) {
                        paths.emplace_back(path);
                        CoTaskMemFree(path);
                    }
                }
            }
        }
    }
    if (!paths.empty()) return;

    FORMATETC format{};
    format.cfFormat = CF_HDROP;
    format.dwAspect = DVASPECT_CONTENT;
    format.lindex = -1;
    format.tymed = TYMED_HGLOBAL;
    STGMEDIUM medium{};
    if (data->GetData(&format, &medium) != S_OK) return;
    if (medium.tymed == TYMED_HGLOBAL && medium.hGlobal) {
        HDROP drop = (HDROP)medium.hGlobal;
        UINT count = DragQueryFileW(drop, 0xFFFFFFFF, nullptr, 0);
        for (UINT i = 0; i < count; ++i) {
            UINT length = DragQueryFileW(drop, i, nullptr, 0);
            if (length == 0) continue;
            std::vector<wchar_t> buffer((size_t)length + 1, 0);
            if (DragQueryFileW(drop, i, buffer.data(), length + 1) > 0) {
                paths.emplace_back(buffer.data());
            }
        }
    }
    ReleaseStgMedium(&medium);
}

class FolderDropTarget final : public IDropTarget {
  public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IDropTarget)) {
            *ppv = static_cast<IDropTarget*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return (ULONG)InterlockedIncrement(&ref_);
    }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG count = InterlockedDecrement(&ref_);
        if (count == 0) delete this;
        return (ULONG)count;
    }

    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* data, DWORD allowed,
                                        POINTL, DWORD* effect) override {
        if (!effect) return E_POINTER;
        if (g_ui.ownDrag || !CanAcceptData(data)) {
            *effect = DROPEFFECT_NONE;
            return S_OK;
        }
        std::vector<std::wstring> paths;
        ExtractDataPaths(data, paths);
        bool invalid = false;
        for (const auto& path : paths) {
            if (IsSelfOrAncestorPath(path, g_ui.folderPath)) {
                invalid = true;
                break;
            }
        }
        g_ui.externalDrag = true;
        g_ui.externalDragInvalid = invalid;
        g_ui.hover = -1;
        allowed_ = allowed;
        RenderPanel();
        *effect = invalid
                      ? DROPEFFECT_NONE
                      : ((allowed & DROPEFFECT_MOVE) ? DROPEFFECT_MOVE
                                                     : DROPEFFECT_COPY);
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE DragOver(DWORD, POINTL, DWORD* effect) override {
        if (!effect) return E_POINTER;
        if (!g_ui.externalDrag || g_ui.ownDrag ||
            g_ui.externalDragInvalid) {
            *effect = DROPEFFECT_NONE;
        } else {
            *effect = (allowed_ & DROPEFFECT_MOVE) ? DROPEFFECT_MOVE
                                                   : DROPEFFECT_COPY;
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE DragLeave() override {
        g_ui.externalDrag = false;
        g_ui.externalDragInvalid = false;
        RenderPanel();
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE Drop(IDataObject* data, DWORD, POINTL,
                                   DWORD* effect) override {
        if (!effect) return E_POINTER;
        std::vector<std::wstring> paths;
        ExtractDataPaths(data, paths);
        bool invalid = g_ui.externalDragInvalid;
        if (!invalid) {
            for (const auto& path : paths) {
                if (IsSelfOrAncestorPath(path, g_ui.folderPath)) {
                    invalid = true;
                    break;
                }
            }
        }
        g_ui.externalDrag = false;
        g_ui.externalDragInvalid = false;
        if (invalid) {
            ShowPanelNotice(L"Can't move a folder into itself");
            *effect = DROPEFFECT_NONE;
            RenderPanel();
            return S_OK;
        }
        if (paths.empty() || g_ui.folderPath.empty()) {
            *effect = DROPEFFECT_NONE;
            RenderPanel();
            return S_OK;
        }
        auto* request = new AddToFolderRequest{g_ui.folderPath, paths};
        PostMessageW(g_ui.hwnd, kMsgAddToFolder, 0, (LPARAM)request);
        *effect = (allowed_ & DROPEFFECT_MOVE) ? DROPEFFECT_MOVE
                                               : DROPEFFECT_COPY;
        RenderPanel();
        return S_OK;
    }

  private:
    ~FolderDropTarget() = default;
    LONG ref_ = 1;
    DWORD allowed_ = DROPEFFECT_COPY;
};

FolderDropTarget* g_dropTarget = nullptr;

void HandleLeftButtonUp(HWND hwnd, POINT client) {
    int hit = HitTestItem(client);
    if (hit >= 0 && hit == g_ui.pressed) {
        POINT screen{client.x, client.y};
        ClientToScreen(hwnd, &screen);
        POINT down = g_ui.pressPoint;
        int threshold = ScaleDip(kDragThresholdDip, g_ui.dpi);
        bool isClick = abs(screen.x - down.x) <= threshold &&
                       abs(screen.y - down.y) <= threshold;
        g_ui.pressed = -1;
        if (isClick) {
            LaunchItem(hit);
        }
        return;
    }
    g_ui.pressed = -1;
}

LRESULT CALLBACK PanelWndProc(HWND hwnd, UINT message, WPARAM wParam,
                              LPARAM lParam) {
    switch (message) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST: {
            POINT point{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(hwnd, &point);
            RECT body{g_ui.shadow, g_ui.shadow,
                      g_ui.shadow + g_ui.bodyW,
                      g_ui.shadow + g_ui.bodyH};
            if (!PtInRect(&body, point)) return HTTRANSPARENT;
            return HTCLIENT;
        }
        case kMsgOpenFolder:
            LoadAndShowPanel((OpenRequest*)lParam);
            return 0;
        case kMsgCloseFolder:
            BeginClosePanel();
            return 0;
        case kMsgShowNotice: {
            auto* text = (std::wstring*)lParam;
            if (text) {
                ShowPanelNotice(*text);
                delete text;
            }
            return 0;
        }
        case kMsgSettingsChanged: {
            g_ui.settings = GetSettings();
            ResetFonts();
            if (g_ui.visible) {
                ReflowVisiblePanel();
            }
            auto refreshDir = [](const std::wstring& base) {
                if (base.empty()) return;
                std::wstring pattern = JoinPath(base, L"*");
                WIN32_FIND_DATAW data{};
                HANDLE find = FindFirstFileW(pattern.c_str(), &data);
                if (find == INVALID_HANDLE_VALUE) return;
                do {
                    if (!(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) continue;
                    if (data.cFileName[0] == L'.') continue;
                    std::wstring folder = JoinPath(base, data.cFileName);
                    if (IsOurFolder(folder)) RefreshFolderIcon(folder);
                } while (FindNextFileW(find, &data));
                FindClose(find);
            };
            refreshDir(DesktopPath());
            refreshDir(PublicDesktopPath());
            return 0;
        }
        case kMsgAddToFolder:
            AddToFolderNow((AddToFolderRequest*)lParam);
            return 0;
        case kMsgRefreshFolderIcon:
            if (wParam) RefreshFolderIcon(std::wstring((wchar_t*)lParam));
            return 0;
        case kMsgCreateFolder:
            CreateFolderNow((CreateFolderRequest*)lParam);
            return 0;
#ifdef ADF_TEST
        case kMsgTestPosition: {
            auto* request = (PositionRequest*)lParam;
            if (request) {
                PositionDesktopItem(request->folderPath, request->position);
                delete request;
            }
            return 0;
        }
#endif
        case kMsgQuit:
            PostQuitMessage(0);
            return 0;
        case WM_TIMER:
            switch (wParam) {
                case kTimerAnim: {
                    DWORD now = GetTickCount();
                    UINT duration = g_ui.closing ? kCloseAnimationMs
                                                 : kAnimationMs;
                    double t = duration ? (now - g_ui.animStart) / (double)duration
                                        : 1.0;
                    double eased = EaseOutCubic(t);
                    if (g_ui.closing) {
                        g_ui.anim = g_ui.animFrom * (1.0 - eased);
                    } else {
                        g_ui.anim = g_ui.animFrom +
                                    (1.0 - g_ui.animFrom) * eased;
                    }
                    if (t >= 1.0) {
                        KillTimer(hwnd, kTimerAnim);
                        g_ui.timerAnim = false;
                        if (g_ui.closing) {
                            HidePanelImmediate();
                            return 0;
                        }
                        g_ui.opening = false;
                        g_ui.anim = 1.0;
                    }
                    RenderPanel();
                    return 0;
                }
                case kTimerHover: {
                    DWORD now = GetTickCount();
                    double dt = (now - g_ui.lastHoverTick) / 1000.0;
                    g_ui.lastHoverTick = now;
                    if (dt <= 0) dt = 0.016;
                    bool moving = false;
                    for (int i = 0; i < (int)g_ui.entries.size(); ++i) {
                        double target = (i == g_ui.hover) ? 1.0 : 0.0;
                        double& value = g_ui.entries[i].hover;
                        double delta = target - value;
                        if (std::fabs(delta) > 0.01) {
                            value += delta * ClampDouble(dt * 20.0, 0.0, 1.0);
                            moving = true;
                        } else {
                            value = target;
                        }
                    }
                    if (!moving) {
                        KillTimer(hwnd, kTimerHover);
                        g_ui.timerHover = false;
                    }
                    RenderPanel();
                    return 0;
                }
                case kTimerScroll: {
                    DWORD now = GetTickCount();
                    double dt = (now - g_ui.lastScrollTick) / 1000.0;
                    g_ui.lastScrollTick = now;
                    if (dt <= 0) dt = 0.016;
                    double target = g_ui.scrollTarget;
                    double delta = target - g_ui.scroll;
                    if (std::fabs(delta) > 0.01) {
                        g_ui.scroll += delta * ClampDouble(dt * 22.0, 0.0, 1.0);
                    } else {
                        g_ui.scroll = target;
                        KillTimer(hwnd, kTimerScroll);
                        g_ui.timerScroll = false;
                    }
                    RenderPanel();
                    return 0;
                }
                case kTimerOutside:
                    UpdateOutsideTimer();
                    return 0;
                case kTimerWatch:
                    UpdateWatchTimer();
                    return 0;
                case kTimerPosition:
                    HandlePositionTimer();
                    return 0;
                case kTimerNotice:
                    if (GetTickCount64() >= g_ui.noticeUntil) {
                        g_ui.notice.clear();
                        KillTimer(hwnd, kTimerNotice);
                        g_ui.timerNotice = false;
                        RenderPanel();
                    }
                    return 0;
            }
            break;
        case WM_LBUTTONDBLCLK:
            return 0;
        case WM_MOUSEMOVE: {
            EnsureHoverTracking(hwnd);
            POINT client{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (g_ui.pressed >= 0 && !g_ui.draggingOut) {
                POINT screen = client;
                ClientToScreen(hwnd, &screen);
                int threshold = ScaleDip(kDragThresholdDip, g_ui.dpi);
                if (abs(screen.x - g_ui.pressPoint.x) > threshold ||
                    abs(screen.y - g_ui.pressPoint.y) > threshold) {
                    int pressed = g_ui.pressed;
                    g_ui.pressed = -1;
                    StartItemDrag(pressed);
                    return 0;
                }
            }
            int hit = HitTestItem(client);
            if (hit != g_ui.hover) {
                g_ui.hover = hit;
                StartHoverTimer();
            }
            SetCursor(LoadCursorW(nullptr, hit >= 0 ? IDC_HAND : IDC_ARROW));
            return 0;
        }
        case WM_MOUSELEAVE:
            g_ui.mouseTracking = false;
            if (g_ui.hover != -1) {
                g_ui.hover = -1;
                StartHoverTimer();
            }
            return 0;
        case WM_LBUTTONDOWN: {
            POINT client{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            POINT screen = client;
            ClientToScreen(hwnd, &screen);
            int hit = HitTestItem(client);
            g_ui.pressed = hit;
            g_ui.pressPoint = screen;
            SetCapture(hwnd);
            return 0;
        }
        case WM_LBUTTONUP: {
            POINT client{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            HandleLeftButtonUp(hwnd, client);
            ReleaseCapture();
            g_ui.pressPoint = POINT{};
            return 0;
        }
        case WM_RBUTTONUP: {
            POINT client{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            POINT screen = client;
            ClientToScreen(hwnd, &screen);
            int hit = HitTestItem(client);
            if (hit >= 0) {
                ShowItemContextMenu(hit, screen);
            } else {
                ShowPanelContextMenu(screen);
            }
            return 0;
        }
        case WM_MOUSEWHEEL: {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            int rows = std::max(0, g_ui.totalRows - g_ui.visibleRows);
            if (rows > 0) {
                if (delta > 0) g_ui.scrollTarget--;
                else if (delta < 0) g_ui.scrollTarget++;
                g_ui.scrollTarget = ClampInt(g_ui.scrollTarget, 0, rows);
                StartScrollTimer();
            }
            return 0;
        }
        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT) {
                POINT pt{};
                GetCursorPos(&pt);
                ScreenToClient(hwnd, &pt);
                SetCursor(LoadCursorW(nullptr, HitTestItem(pt) >= 0 ? IDC_HAND
                                                                    : IDC_ARROW));
                return TRUE;
            }
            break;
        case WM_CAPTURECHANGED:
            if ((HWND)lParam != hwnd) {
                g_ui.pressed = -1;
            }
            return 0;
        case WM_MOUSEHWHEEL:
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            BeginPaint(hwnd, &ps);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

DWORD WINAPI PanelThreadProc(void*) {
    OleInitialize(nullptr);
    GdiplusStartupInput input;
    ULONG_PTR token = 0;
    if (GdiplusStartup(&token, &input, nullptr) != Ok) {
        DebugLog(L"GdiplusStartup failed");
        if (g_panelReadyEvent) SetEvent(g_panelReadyEvent);
        OleUninitialize();
        return 1;
    }
    g_gdiplusToken = (HGDIOBJ)token;
    InitDebugLog();
    CreateNoiseTexture();

    HINSTANCE instance = GetModuleHandleW(nullptr);
    UnregisterClassW(kWindowClass, instance);
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = PanelWndProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kWindowClass;
    if (!RegisterClassExW(&wc)) {
        DebugLog(L"RegisterClassEx failed: %lu", GetLastError());
        if (g_panelReadyEvent) SetEvent(g_panelReadyEvent);
        GdiplusShutdown(token);
        OleUninitialize();
        return 1;
    }

    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
        kWindowClass, kPanelTitle, WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
        instance, nullptr);
    if (!hwnd) {
        DebugLog(L"CreateWindowEx failed: %lu", GetLastError());
        if (g_panelReadyEvent) SetEvent(g_panelReadyEvent);
        GdiplusShutdown(token);
        OleUninitialize();
        return 1;
    }

    if (HMODULE dwmapi = LoadLibraryW(L"dwmapi.dll")) {
        using DwmSetWindowAttribute_t =
            HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
        auto setAttribute =
            (DwmSetWindowAttribute_t)GetProcAddress(dwmapi,
                                                    "DwmSetWindowAttribute");
        if (setAttribute) {
            DWORD borderNone = 0xFFFFFFFEu;
            setAttribute(hwnd, 34 , &borderNone,
                         sizeof(borderNone));
            DWORD cornerDoNotRound = 1;
            setAttribute(hwnd, 33 ,
                         &cornerDoNotRound, sizeof(cornerDoNotRound));
        }
        FreeLibrary(dwmapi);
    }

    g_ui.hwnd = hwnd;
    g_panelHwnd.store(hwnd);
    g_panelThreadId.store(GetCurrentThreadId());
    g_dropTarget = new FolderDropTarget();
    if (FAILED(RegisterDragDrop(hwnd, g_dropTarget))) {
        DebugLog(L"RegisterDragDrop failed");
    }
    if (g_panelReadyEvent) SetEvent(g_panelReadyEvent);
    DebugLog(L"Panel thread ready (hwnd=%p)", hwnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_dropTarget) {
        RevokeDragDrop(hwnd);
        g_dropTarget->Release();
        g_dropTarget = nullptr;
    }
    if (IsWindow(hwnd)) DestroyWindow(hwnd);
    if (g_ui.pendingPosition) {
        delete g_ui.pendingPosition;
        g_ui.pendingPosition = nullptr;
    }
    g_ui.entries.clear();
    g_ui.iconCache.clear();
    g_ui.backdrop.reset();
    g_ui.noiseTexture.reset();
    g_ui.shadowTexture.reset();
    if (g_ui.frame.memDc) {
        g_ui.frame.bitmap.reset();
        if (g_ui.frame.oldBitmap) {
            SelectObject(g_ui.frame.memDc, g_ui.frame.oldBitmap);
        }
        if (g_ui.frame.dib) DeleteObject(g_ui.frame.dib);
        DeleteDC(g_ui.frame.memDc);
        g_ui.frame = FrameBuffer{};
    }
    ResetFonts();
    if (g_screenDc) {
        ReleaseDC(nullptr, g_screenDc);
        g_screenDc = nullptr;
    }
    g_ui.hwnd = nullptr;
    g_panelHwnd.store(nullptr);
    g_panelThreadId.store(0);
    UnregisterClassW(kWindowClass, instance);
    GdiplusShutdown(token);
    g_gdiplusToken = nullptr;
    OleUninitialize();
    DebugLog(L"Panel thread exited");
    return 0;
}

bool StartPanelThreadIfNeeded() {
    if (g_panelHwnd.load()) return true;
    if (g_shuttingDown.load()) return false;

    static std::mutex startMutex;
    std::lock_guard<std::mutex> lock(startMutex);
    if (g_panelHwnd.load()) return true;
    if (g_panelThread) {
        WaitForSingleObject(g_panelReadyEvent, 3000);
        return g_panelHwnd.load() != nullptr;
    }

    if (!g_panelReadyEvent) {
        g_panelReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!g_panelReadyEvent) return false;
    } else {
        ResetEvent(g_panelReadyEvent);
    }

    DWORD threadId = 0;
    HANDLE thread = CreateThread(nullptr, 0, PanelThreadProc, nullptr, 0,
                                 &threadId);
    if (!thread) {
        DebugLog(L"CreateThread for panel failed: %lu", GetLastError());
        return false;
    }
    g_panelThread = thread;
    WaitForSingleObject(g_panelReadyEvent, 3000);
    if (!g_panelHwnd.load()) {
        DebugLog(L"Panel thread did not become ready");
        return false;
    }
    return true;
}

void StopPanelThread() {
    if (!g_panelThread) return;
    HWND hwnd = g_panelHwnd.load();
    if (hwnd) {
        PostMessageW(hwnd, kMsgQuit, 0, 0);
    } else {
        DWORD tid = g_panelThreadId.load();
        if (tid) PostThreadMessageW(tid, WM_QUIT, 0, 0);
    }
    DWORD wait = WaitForSingleObject(g_panelThread, 5000);
    if (wait == WAIT_TIMEOUT) {
        DebugLog(L"Panel thread did not exit in time");
    }
    CloseHandle(g_panelThread);
    g_panelThread = nullptr;
    g_panelHwnd.store(nullptr);
    g_panelThreadId.store(0);
    if (g_panelReadyEvent) {
        CloseHandle(g_panelReadyEvent);
        g_panelReadyEvent = nullptr;
    }
}

struct DesktopClickState {
    int index = -1;
    std::wstring path;
    bool downOnOurFolder = false;
    bool moved = false;
    bool doubleClickSeen = false;
    POINT downScreen{};
};

DesktopClickState g_click;

int HitTestDesktopItem(HWND listView, POINT client, std::wstring* pathOut) {
    LVHITTESTINFO hit{};
    hit.pt = client;
    SendMessageW(listView, LVM_HITTEST, 0, (LPARAM)&hit);
    if (hit.iItem < 0 ||
        !(hit.flags & (LVHT_ONITEMICON | LVHT_ONITEMLABEL |
                       LVHT_ONITEMSTATEICON))) {
        return -1;
    }
    if (pathOut) {
        auto map = BuildDesktopNameMap();
        *pathOut = PathForListViewItem(listView, hit.iItem, map);
    }
    return hit.iItem;
}

void PostOpenFolder(const std::wstring& path, RECT iconRect, bool toggle) {
    if (path.empty() || !IsOurFolder(path)) return;
    if (!StartPanelThreadIfNeeded()) return;
    HWND hwnd = g_panelHwnd.load();
    if (!hwnd) return;
    auto* request = new OpenRequest{path, iconRect, toggle};
    if (!PostMessageW(hwnd, kMsgOpenFolder, 0, (LPARAM)request)) {
        delete request;
    }
}

void OpenFolderFromDesktopItem(HWND listView, int index, bool toggle) {
    if (index < 0) return;
    auto map = BuildDesktopNameMap();
    std::wstring path = PathForListViewItem(listView, index, map);
    if (!IsOurFolder(path)) return;
    RECT rect = ListViewItemRectScreen(listView, index);
    if (rect.right <= rect.left || rect.bottom <= rect.top) {
        POINT cursor{};
        GetCursorPos(&cursor);
        rect = RECT{cursor.x - 24, cursor.y - 24, cursor.x + 24, cursor.y + 24};
    }
    PostOpenFolder(path, rect, toggle);
}

std::wstring FindDesktopFolderPathByName(const std::wstring& name) {
    auto map = BuildDesktopNameMap();
    auto it = map.find(ToLower(name));
    if (it != map.end()) return it->second;
    return L"";
}

void OpenPanelForDebugPath(const std::wstring& path) {
    if (!IsOurFolder(path)) return;
    HWND listView = g_desktopListView.load();
    RECT rect{};
    if (listView) {
        auto map = BuildDesktopNameMap();
        int count = (int)SendMessageW(listView, LVM_GETITEMCOUNT, 0, 0);
        for (int i = 0; i < count; ++i) {
            if (_wcsicmp(PathForListViewItem(listView, i, map).c_str(),
                         path.c_str()) == 0) {
                rect = ListViewItemRectScreen(listView, i);
                break;
            }
        }
    }
    if (rect.right <= rect.left) {
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        GetMonitorInfoW(MonitorFromWindow(GetShellWindow(),
                                          MONITOR_DEFAULTTOPRIMARY),
                        &mi);
        int cx = (mi.rcWork.left + mi.rcWork.right) / 2;
        int cy = (mi.rcWork.top + mi.rcWork.bottom) / 2;
        rect = RECT{cx - 24, cy - 24, cx + 24, cy + 24};
    }
    PostOpenFolder(path, rect, false);
}

#ifdef ADF_TEST
void TestSyntheticDrag(const std::wstring& sourcePath,
                       const std::wstring& targetPath);
#endif

LRESULT CALLBACK DesktopListSubclass(HWND hWnd, UINT uMsg, WPARAM wParam,
                                     LPARAM lParam, DWORD_PTR) {
    switch (uMsg) {
        case WM_LBUTTONDOWN: {
            g_click = DesktopClickState{};
            POINT client{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            POINT screen = client;
            ClientToScreen(hWnd, &screen);
            g_click.downScreen = screen;
            std::wstring path;
            int index = HitTestDesktopItem(hWnd, client, &path);
            if (index >= 0 && IsOurFolder(path)) {
                g_click.index = index;
                g_click.path = path;
                g_click.downOnOurFolder = true;
                DebugLog(L"Desktop folder press: %s", path.c_str());
            }
            break;
        }
        case WM_MOUSEMOVE: {
            if ((wParam & MK_LBUTTON) && g_click.downOnOurFolder) {
                POINT screen{};
                GetCursorPos(&screen);
                UINT dpi = DpiForMonitor(MonitorFromPoint(g_click.downScreen,
                                                          MONITOR_DEFAULTTONEAREST));
                int threshold = std::max(4, ScaleDip(kDragThresholdDip, dpi));
                if (abs(screen.x - g_click.downScreen.x) > threshold ||
                    abs(screen.y - g_click.downScreen.y) > threshold) {
                    g_click.moved = true;
                }
            }
            break;
        }
        case WM_LBUTTONDBLCLK: {
            POINT client{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            std::wstring path;
            int index = HitTestDesktopItem(hWnd, client, &path);
            if (index >= 0 && IsOurFolder(path)) {
                g_click.doubleClickSeen = true;
                OpenFolderFromDesktopItem(hWnd, index, false);
                return 0;
            }
            break;
        }
        case WM_LBUTTONUP: {
            if (g_click.downOnOurFolder) {
                POINT client{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                POINT screen = client;
                ClientToScreen(hWnd, &screen);
                UINT dpi = DpiForMonitor(MonitorFromPoint(
                    g_click.downScreen, MONITOR_DEFAULTTONEAREST));
                int threshold = std::max(4, ScaleDip(kDragThresholdDip, dpi));
                bool moved = g_click.moved ||
                             abs(screen.x - g_click.downScreen.x) > threshold ||
                             abs(screen.y - g_click.downScreen.y) > threshold;
                if (!moved && !g_click.doubleClickSeen) {
                    Settings settings = GetSettings();
                    if (settings.openOnSingleClick) {
                        std::wstring path;
                        int index = HitTestDesktopItem(hWnd, client, &path);
                        if (index >= 0 && index == g_click.index &&
                            _wcsicmp(path.c_str(), g_click.path.c_str()) == 0) {
                            g_click.downOnOurFolder = false;
                            OpenFolderFromDesktopItem(hWnd, index, true);
                        }
                    }
                }
                g_click.downOnOurFolder = false;
            }
            break;
        }
        case WM_KEYDOWN: {
            if (wParam == VK_RETURN) {
                int index = (int)SendMessageW(hWnd, LVM_GETNEXTITEM, (WPARAM)-1,
                                              LVNI_SELECTED);
                if (index >= 0) {
                    auto map = BuildDesktopNameMap();
                    std::wstring path = PathForListViewItem(hWnd, index, map);
                    if (IsOurFolder(path)) {
                        OpenFolderFromDesktopItem(hWnd, index, true);
                        return 0;
                    }
                }
            }
            break;
        }
#ifdef ADF_TEST
        case WM_COPYDATA: {
            auto* data = (COPYDATASTRUCT*)lParam;
            if (data && data->dwData == 0x4144463A && data->lpData &&
                data->cbData >= sizeof(wchar_t)) {
                std::wstring path((const wchar_t*)data->lpData,
                                  data->cbData / sizeof(wchar_t));
                while (!path.empty() && path.back() == 0) path.pop_back();
                OpenPanelForDebugPath(path);
                return TRUE;
            }
            if (data && data->dwData == 0x41444631 && data->lpData &&
                data->cbData >= sizeof(wchar_t)) {
                std::wstring path((const wchar_t*)data->lpData,
                                  data->cbData / sizeof(wchar_t));
                while (!path.empty() && path.back() == 0) path.pop_back();
                DebugLog(L"Debug open request: %s", path.c_str());
                OpenPanelForDebugPath(path);
                return TRUE;
            }
            if (data && data->dwData == 0x41444632 && data->lpData &&
                data->cbData >= sizeof(wchar_t)) {
                std::wstring payload((const wchar_t*)data->lpData,
                                     data->cbData / sizeof(wchar_t));
                while (!payload.empty() && payload.back() == 0) payload.pop_back();
                std::vector<std::wstring> parts;
                size_t start = 0;
                while (start <= payload.size()) {
                    size_t sep = payload.find(L'|', start);
                    parts.push_back(payload.substr(
                        start, sep == std::wstring::npos ? std::wstring::npos
                                                         : sep - start));
                    if (sep == std::wstring::npos) break;
                    start = sep + 1;
                }
                if (!parts.empty()) {
                    std::wstring target = parts[0];
                    int targetIndex = -1;
                    POINT targetPos{};
                    RECT targetRect{};
                    auto map = BuildDesktopNameMap();
                    int count = (int)SendMessageW(hWnd, LVM_GETITEMCOUNT, 0, 0);
                    for (int i = 0; i < count; ++i) {
                        if (_wcsicmp(PathForListViewItem(hWnd, i, map).c_str(),
                                     target.c_str()) == 0) {
                            targetIndex = i;
                            ListViewItemPosition(hWnd, i, targetPos);
                            targetRect = ListViewItemRectScreen(hWnd, i);
                            break;
                        }
                    }
                    if (targetIndex >= 0) {
                        auto* request = new CreateFolderRequest{};
                        request->targetPath = target;
                        for (size_t i = 1; i < parts.size(); ++i) {
                            if (!parts[i].empty()) request->sourcePaths.push_back(parts[i]);
                        }
                        request->targetPosition = targetPos;
                        request->targetIconRect = targetRect;
                        DebugLog(L"Test create-folder request target=%s sources=%zu",
                                 target.c_str(), request->sourcePaths.size());
                        if (g_panelHwnd.load()) {
                            PostMessageW(g_panelHwnd.load(), kMsgCreateFolder, 0,
                                         (LPARAM)request);
                        } else {
                            delete request;
                        }
                    } else {
                        DebugLog(L"Test create-folder: target not found: %s",
                                 target.c_str());
                    }
                }
                return TRUE;
            }
            if (data && data->dwData == 0x41444634 && data->lpData &&
                data->cbData >= sizeof(wchar_t)) {
                std::wstring payload((const wchar_t*)data->lpData,
                                     data->cbData / sizeof(wchar_t));
                while (!payload.empty() && payload.back() == 0) payload.pop_back();
                size_t sep1 = payload.find(L'|');
                size_t sep2 = sep1 == std::wstring::npos
                                  ? std::wstring::npos
                                  : payload.find(L'|', sep1 + 1);
                if (sep1 != std::wstring::npos && sep2 != std::wstring::npos) {
                    std::wstring path = payload.substr(0, sep1);
                    int x = _wtoi(payload.substr(sep1 + 1, sep2 - sep1 - 1).c_str());
                    int y = _wtoi(payload.substr(sep2 + 1).c_str());
                    RECT rect{x - 24, y - 24, x + 24, y + 24};
                    PostOpenFolder(path, rect, false);
                }
                return TRUE;
            }
            if (data && data->dwData == 0x41444635 && data->lpData &&
                data->cbData >= sizeof(wchar_t)) {
                std::wstring payload((const wchar_t*)data->lpData,
                                     data->cbData / sizeof(wchar_t));
                while (!payload.empty() && payload.back() == 0) payload.pop_back();
                std::vector<std::wstring> parts;
                size_t start = 0;
                while (start <= payload.size()) {
                    size_t sep = payload.find(L'|', start);
                    parts.push_back(payload.substr(
                        start, sep == std::wstring::npos ? std::wstring::npos
                                                         : sep - start));
                    if (sep == std::wstring::npos) break;
                    start = sep + 1;
                }
                Settings settings = GetSettings();
                if (parts.size() > 0 && !parts[0].empty()) settings.theme = parts[0];
                if (parts.size() > 1 && !parts[1].empty()) settings.accentColor = parts[1];
                if (parts.size() > 2) settings.openSide = _wtoi(parts[2].c_str());
                if (parts.size() > 3) settings.columns = ClampInt(_wtoi(parts[3].c_str()), 2, 6);
                if (parts.size() > 4) settings.iconSize = ClampInt(_wtoi(parts[4].c_str()), 24, 96);
                if (parts.size() > 5) settings.cornerRadius = ClampInt(_wtoi(parts[5].c_str()), 0, 64);
                {
                    std::lock_guard<std::mutex> lock(g_settingsMutex);
                    g_settings = settings;
                }
                if (g_panelHwnd.load()) {
                    PostMessageW(g_panelHwnd.load(), kMsgSettingsChanged, 0, 0);
                }
                DebugLog(L"Test settings: theme=%s accent=%s side=%d",
                         settings.theme.c_str(), settings.accentColor.c_str(),
                         settings.openSide);
                return TRUE;
            }
            if (data && data->dwData == 0x41444636 && data->lpData &&
                data->cbData >= sizeof(wchar_t)) {
                std::wstring payload((const wchar_t*)data->lpData,
                                     data->cbData / sizeof(wchar_t));
                while (!payload.empty() && payload.back() == 0) payload.pop_back();
                std::vector<std::wstring> parts;
                size_t start = 0;
                while (start <= payload.size()) {
                    size_t sep = payload.find(L'|', start);
                    parts.push_back(payload.substr(
                        start, sep == std::wstring::npos ? std::wstring::npos
                                                         : sep - start));
                    if (sep == std::wstring::npos) break;
                    start = sep + 1;
                }
                if (parts.size() > 1) {
                    std::wstring folder = parts[0];
                    std::vector<std::wstring> paths(parts.begin() + 1, parts.end());
                    DebugLog(L"Test add-items to %s: %zu", folder.c_str(),
                             paths.size());
                    if (g_panelHwnd.load()) {
                        auto* request = new AddToFolderRequest{folder, paths};
                        PostMessageW(g_panelHwnd.load(), kMsgAddToFolder, 0,
                                     (LPARAM)request);
                    }
                }
                return TRUE;
            }
            if (data && data->dwData == 0x41444638 && data->lpData &&
                data->cbData >= sizeof(wchar_t)) {
                std::wstring payload((const wchar_t*)data->lpData,
                                     data->cbData / sizeof(wchar_t));
                while (!payload.empty() && payload.back() == 0) payload.pop_back();
                size_t sep1 = payload.find(L'|');
                size_t sep2 = sep1 == std::wstring::npos
                                  ? std::wstring::npos
                                  : payload.find(L'|', sep1 + 1);
                if (sep1 != std::wstring::npos && sep2 != std::wstring::npos) {
                    std::wstring path = payload.substr(0, sep1);
                    POINT screen{_wtoi(payload.substr(sep1 + 1, sep2 - sep1 - 1).c_str()),
                                 _wtoi(payload.substr(sep2 + 1).c_str())};
                    POINT client = screen;
                    ScreenToClient(hWnd, &client);
                    auto* request = new PositionRequest{path, client, 0};
                    if (g_panelHwnd.load()) {
                        PostMessageW(g_panelHwnd.load(), kMsgTestPosition, 0,
                                     (LPARAM)request);
                        DebugLog(L"Test position queued %s at %ld,%ld",
                                 path.c_str(), screen.x, screen.y);
                    } else {
                        delete request;
                    }
                }
                return TRUE;
            }
            if (data && data->dwData == 0x41444639 && data->lpData &&
                data->cbData >= sizeof(wchar_t)) {
                std::wstring payload((const wchar_t*)data->lpData,
                                     data->cbData / sizeof(wchar_t));
                while (!payload.empty() && payload.back() == 0) payload.pop_back();
                size_t sep = payload.find(L'|');
                if (sep != std::wstring::npos) {
                    TestSyntheticDrag(payload.substr(0, sep),
                                      payload.substr(sep + 1));
                }
                return TRUE;
            }
            break;
        }
#endif
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

void AttachDesktopHooks(HWND listView) {
    if (!listView) return;
    HWND previous = g_desktopListView.exchange(listView);
    if (previous && previous != listView) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(previous,
                                                        DesktopListSubclass);
    }
    if (previous != listView) {
        if (WindhawkUtils::SetWindowSubclassFromAnyThread(
                listView, DesktopListSubclass, 0)) {
            g_desktopHooked.store(true);
            DebugLog(L"Attached desktop list view subclass");
        } else {
            DebugLog(L"Failed to subclass desktop list view");
        }
    }
    StartPanelThreadIfNeeded();
}

using SHDoDragDrop_t = HRESULT(WINAPI*)(HWND, IDataObject*, IDropSource*, DWORD,
                                        DWORD*);
SHDoDragDrop_t SHDoDragDrop_Original = nullptr;
using DoDragDrop_t = HRESULT(WINAPI*)(IDataObject*, IDropSource*, DWORD, DWORD*);
DoDragDrop_t DoDragDrop_Original = nullptr;

std::atomic<DWORD> g_activeDesktopDragThread{0};

bool IsDesktopDragSource(HWND hwnd, HWND* listViewOut) {
    HWND listView = g_desktopListView.load();
    if (!listView || !IsWindow(listView) || !hwnd) return false;
    *listViewOut = listView;
    if (hwnd == listView) return true;
    HWND defView = GetParent(listView);
    if (defView && hwnd == defView) return true;
    HWND top = defView ? GetAncestor(defView, GA_PARENT) : nullptr;
    return top && hwnd == top;
}

bool PointIsOnDesktop(POINT screenPt) {
    HWND under = WindowFromPoint(screenPt);
    if (!under) return false;
    WCHAR cls[64] = L"";
    GetClassNameW(under, cls, ARRAYSIZE(cls));
    if (!_wcsicmp(cls, L"Progman") || !_wcsicmp(cls, L"WorkerW") ||
        !_wcsicmp(cls, L"SHELLDLL_DefView")) {
        return true;
    }
    if (!_wcsicmp(cls, L"SysListView32")) {
        return IsDesktopFolderViewClass(under);
    }
    return false;
}

std::vector<std::wstring> CaptureSelectedDesktopPaths(HWND listView) {
    std::vector<std::wstring> sources;
    if (!listView) return sources;
    auto nameMap = BuildDesktopNameMap();
    for (int index = -1;
         (index = (int)SendMessageW(listView, LVM_GETNEXTITEM, (WPARAM)index,
                                    LVNI_SELECTED)) >= 0;) {
        std::wstring path = PathForListViewItem(listView, index, nameMap);
        if (!path.empty()) sources.push_back(path);
    }
    if (sources.empty()) {
        POINT cursor{};
        GetCursorPos(&cursor);
        POINT client = cursor;
        ScreenToClient(listView, &client);
        std::wstring path;
        int index = HitTestDesktopItem(listView, client, &path);
        if (index >= 0 && !path.empty()) sources.push_back(path);
    }
    return sources;
}

struct DragIconSnapshot {
    std::wstring path;
    std::wstring pathLower;
    RECT bounds{};
    POINT position{};
};

class DragTargetPoller {
  public:
    void Start(HWND listView, const std::vector<std::wstring>& sources) {
        if (!listView) return;
        sourceSet_.clear();
        for (const auto& source : sources) sourceSet_.insert(ToLower(source));

        int count = (int)SendMessageW(listView, LVM_GETITEMCOUNT, 0, 0);
        if (count <= 0) return;
        auto nameMap = BuildDesktopNameMap();
        icons_.reserve(count);
        for (int i = 0; i < count; ++i) {
            DragIconSnapshot item;
            item.path = PathForListViewItem(listView, i, nameMap);
            if (item.path.empty()) continue;
            item.pathLower = ToLower(item.path);
            if (sourceSet_.count(item.pathLower)) continue;
            item.bounds = ListViewItemBoundsScreen(listView, i);
            if (item.bounds.right <= item.bounds.left) continue;
            ListViewItemPosition(listView, i, item.position);
            icons_.push_back(std::move(item));
        }
        if (icons_.empty()) return;

        stopEvent_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!stopEvent_) return;
        thread_ = CreateThread(nullptr, 0, ThreadProc, this, 0, nullptr);
        if (!thread_) {
            CloseHandle(stopEvent_);
            stopEvent_ = nullptr;
        }
    }

    void Stop() {
        if (stopEvent_) SetEvent(stopEvent_);
        if (thread_) {
            WaitForSingleObject(thread_, 2000);
            CloseHandle(thread_);
            thread_ = nullptr;
        }
        if (stopEvent_) {
            CloseHandle(stopEvent_);
            stopEvent_ = nullptr;
        }
    }

    bool GetTarget(std::wstring& path, POINT& position, RECT& rect) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (targetPath_.empty()) return false;
        path = targetPath_;
        position = targetPosition_;
        rect = targetRect_;
        return true;
    }

  private:
    static DWORD WINAPI ThreadProc(void* param) {
        auto* self = (DragTargetPoller*)param;
        for (;;) {
            DWORD wait = WaitForSingleObject(self->stopEvent_, 14);
            if (wait != WAIT_TIMEOUT) break;
            POINT cursor{};
            if (!GetCursorPos(&cursor)) continue;
            const DragIconSnapshot* hit = nullptr;
            for (const auto& icon : self->icons_) {
                if (PtInRect(&icon.bounds, cursor)) {
                    hit = &icon;
                    break;
                }
            }
            std::lock_guard<std::mutex> lock(self->mutex_);
            if (hit) {
                self->targetPath_ = hit->path;
                self->targetPosition_ = hit->position;
                self->targetRect_ = hit->bounds;
            } else {
                self->targetPath_.clear();
            }
        }
        return 0;
    }

    HANDLE stopEvent_ = nullptr;
    HANDLE thread_ = nullptr;
    std::mutex mutex_;
    std::wstring targetPath_;
    POINT targetPosition_{};
    RECT targetRect_{};
    std::vector<DragIconSnapshot> icons_;
    std::set<std::wstring> sourceSet_;
};

void HandleDesktopDropResult(HWND listView,
                             const std::vector<std::wstring>& sources,
                             HRESULT hr, const std::wstring& polledPath,
                             POINT polledPosition, RECT polledRect) {
    if (sources.empty()) return;
    if (!g_panelHwnd.load() && !StartPanelThreadIfNeeded()) return;
    if (FAILED(hr) || hr == ((HRESULT)0x00040101L)) {
        DebugLog(L"Desktop drag cancelled: 0x%08lx", (unsigned long)hr);
        return;
    }
    POINT cursor{};
    GetCursorPos(&cursor);
    if (!PointIsOnDesktop(cursor)) {
        DebugLog(L"Drag ended off the desktop");
        return;
    }
    std::wstring targetPath = polledPath;
    POINT targetPosition = polledPosition;
    RECT targetRect = polledRect;
    if (targetPath.empty()) {
        POINT client = cursor;
        ScreenToClient(listView, &client);
        int targetIndex = HitTestDesktopItem(listView, client, &targetPath);
        if (targetIndex < 0 || targetPath.empty()) {
            DebugLog(L"Drag ended without a target icon");
            return;
        }
        ListViewItemPosition(listView, targetIndex, targetPosition);
        targetRect = ListViewItemRectScreen(listView, targetIndex);
    } else {
        DebugLog(L"Drag used polled target %s", targetPath.c_str());
    }
    auto exactSelf = std::any_of(
        sources.begin(), sources.end(), [&](const std::wstring& p) {
            return _wcsicmp(p.c_str(), targetPath.c_str()) == 0;
        });
    bool selfFolderDrop = false;
    if (IsOurFolder(targetPath)) {
        for (const auto& source : sources) {
            if (IsSelfOrAncestorPath(source, targetPath)) {
                selfFolderDrop = true;
                break;
            }
        }
    }
    if (selfFolderDrop) {
        DebugLog(L"Rejected self folder drop: %s", targetPath.c_str());
        bool popupOpen =
            g_visibleFolderHash.load() == HashString64(targetPath);
        if (popupOpen && g_panelHwnd.load()) {
            auto* text = new std::wstring(L"Can't move a folder into itself");
            PostMessageW(g_panelHwnd.load(), kMsgShowNotice, 0, (LPARAM)text);
        } else {
            MessageBoxW(nullptr,
                        L"You can't drag a folder into itself.",
                        L"Android Desktop Folders",
                        MB_OK | MB_ICONINFORMATION | MB_TOPMOST);
        }
        return;
    }
    if (exactSelf) return;
    DebugLog(L"Drag target: %s (%zu sources)", targetPath.c_str(), sources.size());
    if (IsOurFolder(targetPath)) {
        if (g_panelHwnd.load()) {
            auto* request = new AddToFolderRequest{targetPath, sources};
            PostMessageW(g_panelHwnd.load(), kMsgAddToFolder, 0,
                         (LPARAM)request);
        }
        return;
    }
    if (IsDirectory(targetPath)) {

        return;
    }

    if (g_panelHwnd.load()) {
        auto* request = new CreateFolderRequest{};
        request->targetPath = targetPath;
        request->sourcePaths = sources;
        request->targetPosition = targetPosition;
        request->targetIconRect = targetRect;
        PostMessageW(g_panelHwnd.load(), kMsgCreateFolder, 0,
                     (LPARAM)request);
    }
}

HRESULT WINAPI SHDoDragDrop_Hook(HWND hwnd, IDataObject* data,
                                 IDropSource* source, DWORD allowed,
                                 DWORD* effect) {
    if (!SHDoDragDrop_Original) return E_FAIL;
    if (g_inDesktopDragHook) {
        return SHDoDragDrop_Original(hwnd, data, source, allowed, effect);
    }

    HWND listView = nullptr;
    if (!IsDesktopDragSource(hwnd, &listView)) {
        return SHDoDragDrop_Original(hwnd, data, source, allowed, effect);
    }

    g_inDesktopDragHook = true;
    DWORD previousThread =
        g_activeDesktopDragThread.exchange(GetCurrentThreadId());
    std::vector<std::wstring> sources = CaptureSelectedDesktopPaths(listView);
    DebugLog(L"Desktop drag start (SH) hwnd=%p sources=%zu", hwnd,
             sources.size());

    DragTargetPoller poller;
    if (!sources.empty()) poller.Start(listView, sources);
    HRESULT hr = SHDoDragDrop_Original(hwnd, data, source, allowed, effect);
    poller.Stop();
    g_inDesktopDragHook = false;
    g_activeDesktopDragThread.store(previousThread);
    std::wstring polledPath;
    POINT polledPosition{};
    RECT polledRect{};
    poller.GetTarget(polledPath, polledPosition, polledRect);
    HandleDesktopDropResult(listView, sources, hr, polledPath, polledPosition,
                            polledRect);
    return hr;
}

HRESULT WINAPI DoDragDrop_Hook(IDataObject* data, IDropSource* source,
                               DWORD allowed, DWORD* effect) {
    if (!DoDragDrop_Original) return E_FAIL;
    if (g_inDesktopDragHook || g_activeDesktopDragThread.load() != 0) {
        return DoDragDrop_Original(data, source, allowed, effect);
    }

    HWND listView = nullptr;
    HWND capture = GetCapture();
    bool isDesktop = IsDesktopDragSource(capture, &listView);
    if (!isDesktop) {
        POINT cursor{};
        GetCursorPos(&cursor);
        isDesktop = IsDesktopDragSource(WindowFromPoint(cursor), &listView);
    }
    if (!isDesktop) {
        return DoDragDrop_Original(data, source, allowed, effect);
    }

    g_inDesktopDragHook = true;
    g_activeDesktopDragThread.store(GetCurrentThreadId());
    std::vector<std::wstring> sources = CaptureSelectedDesktopPaths(listView);
    DebugLog(L"Desktop drag start (fallback) sources=%zu", sources.size());

    DragTargetPoller poller;
    if (!sources.empty()) poller.Start(listView, sources);
    HRESULT hr = DoDragDrop_Original(data, source, allowed, effect);
    poller.Stop();
    g_inDesktopDragHook = false;
    g_activeDesktopDragThread.store(0);
    std::wstring polledPath;
    POINT polledPosition{};
    RECT polledRect{};
    poller.GetTarget(polledPath, polledPosition, polledRect);
    HandleDesktopDropResult(listView, sources, hr, polledPath, polledPosition,
                            polledRect);
    return hr;
}

#ifdef ADF_TEST
void TestSyntheticDrag(const std::wstring& sourcePath,
                       const std::wstring& targetPath) {
    HWND listView = g_desktopListView.load();
    if (!listView || !IsWindow(listView)) {
        DebugLog(L"Test drag: no desktop list view");
        return;
    }
    auto nameMap = BuildDesktopNameMap();
    int count = (int)SendMessageW(listView, LVM_GETITEMCOUNT, 0, 0);
    int sourceIndex = -1;
    int targetIndex = -1;
    for (int i = 0; i < count; ++i) {
        std::wstring path = PathForListViewItem(listView, i, nameMap);
        if (_wcsicmp(path.c_str(), sourcePath.c_str()) == 0) sourceIndex = i;
        if (_wcsicmp(path.c_str(), targetPath.c_str()) == 0) targetIndex = i;
    }
    if (sourceIndex < 0 || targetIndex < 0) {
        DebugLog(L"Test drag: item not found source=%d target=%d", sourceIndex,
                 targetIndex);
        return;
    }

    for (int i = 0; i < count; ++i) {
        LVITEMW item{};
        item.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
        item.state = (i == sourceIndex)
                         ? (LVIS_SELECTED | LVIS_FOCUSED)
                         : 0;
        SendMessageW(listView, LVM_SETITEMSTATE, (WPARAM)i, (LPARAM)&item);
    }
    SetFocus(listView);

    RECT targetRect = ListViewItemBoundsScreen(listView, targetIndex);
    POINT targetPoint{(targetRect.left + targetRect.right) / 2,
                      (targetRect.top + targetRect.bottom) / 2};
    SetCursorPos(targetPoint.x, targetPoint.y);
    DebugLog(L"Test drag: source=%s target=%s cursor=%ld,%ld", sourcePath.c_str(),
             targetPath.c_str(), targetPoint.x, targetPoint.y);
    Sleep(100);

    std::wstring parent = ParentPath(sourcePath);
    PIDLIST_ABSOLUTE parentPidl = nullptr;
    PIDLIST_ABSOLUTE itemPidl = nullptr;
    if (FAILED(SHParseDisplayName(parent.c_str(), nullptr, &parentPidl, 0,
                                  nullptr)) ||
        !parentPidl) {
        return;
    }
    if (FAILED(SHParseDisplayName(sourcePath.c_str(), nullptr, &itemPidl, 0,
                                  nullptr)) ||
        !itemPidl) {
        CoTaskMemFree(parentPidl);
        return;
    }
    PCUITEMID_CHILD child = ILFindLastID(itemPidl);
    IDataObject* data = nullptr;
    HRESULT hr = SHCreateDataObject(parentPidl, 1, &child, nullptr,
                                    IID_IDataObject, (void**)&data);
    CoTaskMemFree(parentPidl);
    CoTaskMemFree(itemPidl);
    if (FAILED(hr) || !data) {
        DebugLog(L"Test drag: SHCreateDataObject failed 0x%08lx",
                 (unsigned long)hr);
        return;
    }

    class TestDropSource final : public IDropSource {
      public:
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
            if (!ppv) return E_POINTER;
            if (IsEqualIID(riid, IID_IUnknown) ||
                IsEqualIID(riid, IID_IDropSource)) {
                *ppv = static_cast<IDropSource*>(this);
                AddRef();
                return S_OK;
            }
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        ULONG STDMETHODCALLTYPE AddRef() override {
            return (ULONG)InterlockedIncrement(&ref_);
        }
        ULONG STDMETHODCALLTYPE Release() override {
            LONG count = InterlockedDecrement(&ref_);
            if (count == 0) delete this;
            return (ULONG)count;
        }
        HRESULT STDMETHODCALLTYPE QueryContinueDrag(BOOL escape,
                                                    DWORD) override {
            if (escape) return DRAGDROP_S_CANCEL;
            Sleep(160);
            return DRAGDROP_S_DROP;
        }
        HRESULT STDMETHODCALLTYPE GiveFeedback(DWORD) override {
            return DRAGDROP_S_USEDEFAULTCURSORS;
        }

      private:
        LONG ref_ = 1;
    };

    if (!DoDragDrop_Original) {
        DoDragDrop_Original = (DoDragDrop_t)GetProcAddress(
            GetModuleHandleW(L"ole32.dll"), "DoDragDrop");
    }
    if (!DoDragDrop_Original) {
        data->Release();
        return;
    }

    auto* dropSource = new TestDropSource();
    DWORD effect = DROPEFFECT_MOVE | DROPEFFECT_COPY;
    hr = DoDragDrop_Hook(data, dropSource, DROPEFFECT_MOVE | DROPEFFECT_COPY,
                         &effect);
    dropSource->Release();
    data->Release();
    DebugLog(L"Test drag finished: hr=0x%08lx effect=0x%lx",
             (unsigned long)hr, effect);
}
#endif

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original = nullptr;

HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className,
                                 LPCWSTR windowName, DWORD style, int x, int y,
                                 int width, int height, HWND parent,
                                 HMENU menu, HINSTANCE instance, PVOID param) {
    HWND hwnd = CreateWindowExW_Original(exStyle, className, windowName, style, x,
                                         y, width, height, parent, menu, instance,
                                         param);
    if (hwnd && IsDesktopFolderViewClass(hwnd)) {
        AttachDesktopHooks(hwnd);
    }
    return hwnd;
}

}

#ifndef ADF_TEST

BOOL Wh_ModInit() {
    InitDebugLog();
    LoadSettingsFromWindhawk();
    DebugLog(L"Android Desktop Folders loading in process %lu",
             GetCurrentProcessId());

    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);

    HMODULE shell32 = GetModuleHandleW(L"shell32.dll");
    if (shell32) {
        auto target = (void*)GetProcAddress(shell32, "SHDoDragDrop");
        if (target) {
            if (!Wh_SetFunctionHook(target, (void*)SHDoDragDrop_Hook,
                                    (void**)&SHDoDragDrop_Original)) {
                DebugLog(L"SHDoDragDrop hook failed");
            }
        } else {
            DebugLog(L"SHDoDragDrop export not found");
        }
    }
    HMODULE ole32 = GetModuleHandleW(L"ole32.dll");
    if (ole32) {
        auto target = (void*)GetProcAddress(ole32, "DoDragDrop");
        if (target) {
            if (!Wh_SetFunctionHook(target, (void*)DoDragDrop_Hook,
                                    (void**)&DoDragDrop_Original)) {
                DebugLog(L"DoDragDrop hook failed");
            }
        }
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    DebugLog(L"Android Desktop Folders after init");
    HWND listView = FindDesktopListView();
    if (listView) {
        AttachDesktopHooks(listView);
    }
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    LoadSettingsFromWindhawk();
    HWND hwnd = g_panelHwnd.load();
    if (hwnd) PostMessageW(hwnd, kMsgSettingsChanged, 0, 0);
    if (bReload) *bReload = FALSE;
    return TRUE;
}

void Wh_ModBeforeUninit() {
    g_shuttingDown.store(true);
    HWND listView = g_desktopListView.load();
    if (listView) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(listView,
                                                        DesktopListSubclass);
        g_desktopListView.store(nullptr);
    }
    StopPanelThread();
    g_desktopHooked.store(false);
}

void Wh_ModUninit() {
    DebugLog(L"Android Desktop Folders unloading");
}

#else

DWORD WINAPI TestThreadProc(void*) {
    Sleep(100);
    InitDebugLog();
    LoadSettingsFromWindhawk();
    DebugLog(L"Test build initializing in process %lu", GetCurrentProcessId());
    for (int i = 0; i < 100; ++i) {
        HWND listView = FindDesktopListView();
        if (listView) {
            AttachDesktopHooks(listView);
            DebugLog(L"Test build attached");
            return 0;
        }
        Sleep(100);
    }
    DebugLog(L"Test build could not find the desktop list view");
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(instance);
        HANDLE thread =
            CreateThread(nullptr, 0, TestThreadProc, nullptr, 0, nullptr);
        if (thread) CloseHandle(thread);
    }
    return TRUE;
}

#endif
