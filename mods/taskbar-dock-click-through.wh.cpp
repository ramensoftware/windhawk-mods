// ==WindhawkMod==
// @id              taskbar-dock-click-through
// @name            Taskbar Dock Click-Through
// @description     Make the empty, transparent parts of a dock-style taskbar click-through, keeping only chosen rectangles clickable
// @version         1.0.0
// @author          Maciel
// @github          https://github.com/AjudanteMaciel
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ladvapi32 -lcomctl32 -ldwmapi -lgdi32 -lole32 -lshell32 -luser32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Dock Click-Through

When the taskbar is styled as a floating dock (for example with the *Windows 11
Taskbar Styler* mod and a transparent theme), the empty transparent area around
the dock still belongs to the taskbar and swallows clicks. This mod clips the
taskbar so that only the rectangles you configure remain visible and clickable;
clicks anywhere else go to whatever is underneath.

![Demo](https://raw.githubusercontent.com/AjudanteMaciel/windhawk-dock-click-through/main/assets/demo.gif)

## Getting started

By default the single rectangle covers the whole taskbar, so nothing changes
until you configure it. A typical setup has two rectangles:

1. **Dock**: horizontal anchor *Center*, vertical anchor *Bottom*, the dock's
   width, height 0. Turn on *Grow with taskbar icons* if the dock changes size.
2. **System tray**: horizontal anchor *Right*, width of the tray, height 0.

Turn on **Show dock overlay** while adjusting: it paints the clickable area and
never receives clicks. Turn it off when done.

## Rectangle settings

The clickable area is the union of all rectangles. With an empty list the
taskbar is left untouched.

- **Anchors**: each rectangle is anchored horizontally (left/center/right) and
  vertically (top/center/bottom) to the taskbar, so it works with the taskbar on
  any screen edge.
- **Offsets** move the rectangle away from an edge anchor, toward the inside of
  the taskbar. With a center anchor, positive values move it right/down.
- **Width/height zero** means the full taskbar width/height.
- **Grow with taskbar icons**: the width becomes
  `baseWidth + icon count × iconWidth`. The icon count is the pinned apps plus
  running apps that are not pinned. Start is not counted, so include its width
  in *Base width*, which may be negative. To calibrate, measure the dock at two
  icon counts: *Width per icon* is the difference divided by the icon
  difference.

## Why is it manual?

The Windows 11 taskbar dock is XAML inside Explorer. UI Automation does not
expose it, and reading the XAML tree means hooking internal Explorer functions
that change between Windows builds, themes and other taskbar mods. This mod
avoids those hooks. It clips the taskbar window with a documented Win32 call
(`SetWindowRgn`), which works with any theme and taskbar position. Instead of
measuring the dock, it counts the apps the dock shows. You calibrate the width
once.

## How icons are counted

The mod counts pinned shortcuts, pinned Store apps (read from the taskbar's
`Taskband` registry data, which is undocumented) and running windows that would
get a taskbar button. It tries to merge a running app with its pin the way
Windows does: by AppUserModelID when the window and shortcut expose one, and
otherwise by package name or executable path. Squirrel installs such as Discord
and GitHub Desktop are handled. The count only updates when windows appear,
disappear or change virtual desktop, or when the pinned list changes; nothing
runs in between. The count is written to the mod log when it changes.

## Limitations

- The clip also hides taskbar content outside the rectangles, including hover
  animations that grow past them, so leave some margin.
- The count assumes buttons are combined (the Windows default). With *Never
  combine*, every window is a button and the dock is wider than counted.
- Windows on other virtual desktops are not counted, even if the taskbar is set
  to show them.
- Apps running as administrator, and some UWP apps, are identified by window
  title and may be counted twice or not merged with their pin.
- Maximized windows still stop at the taskbar's reserved area, so clicks through
  the transparent part only reach windows that extend there (for example with
  the taskbar set to auto-hide).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- rectangles:
  - - horizontalAnchor: center
      $name: Horizontal anchor
      $options:
      - left: Left
      - center: Center
      - right: Right
    - verticalAnchor: bottom
      $name: Vertical anchor
      $options:
      - top: Top
      - center: Center
      - bottom: Bottom
    - width: 0
      $name: Width (px; zero = full taskbar width)
    - height: 0
      $name: Height (px; zero = full taskbar height)
    - offsetX: 0
      $name: Horizontal offset from anchor (px)
    - offsetY: 0
      $name: Vertical offset from anchor (px)
    - growWithIcons: false
      $name: Grow with taskbar icons
      $description: >-
        Ignores Width and uses Base width + icons x Width per icon. Icons are
        counted as pinned apps plus running apps that are not pinned.
    - iconWidth: 44
      $name: Width per icon (px)
    - baseWidth: 60
      $name: Base width (px; may be negative)
  $name: Clickable rectangles
- showOverlay: false
  $name: Show dock overlay
- overlayColor: '#80FF0000'
  $name: Overlay color (#AARRGGBB)
- applyToSecondaryMonitors: true
  $name: Apply to secondary monitors
- scaleWithDpi: true
  $name: Scale values with taskbar monitor DPI
*/
// ==/WindhawkModSettings==

#include <windows.h>

#include <dwmapi.h>
#include <shlobj.h>
#include <propsys.h>
#include <shobjidl.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cwchar>
#include <mutex>
#include <set>
#include <string>
#include <vector>

namespace {

constexpr UINT kApplyMessage = WM_APP + 0x534;
constexpr UINT kRestoreMessage = WM_APP + 0x535;
// Window events are coalesced for this long before recounting.
constexpr DWORD kDebounceMs = 250;
// Cross-thread calls into the taskbar thread never block longer than this.
constexpr UINT kSendTimeoutMs = 2000;
constexpr wchar_t kOverlayClass[] = L"WindhawkDockClickthroughOverlay";

enum class Anchor { Start, Center, End };

struct DockSpec {
    Anchor h;
    Anchor v;
    int width;
    int height;
    int offsetX;
    int offsetY;
    bool grow;
    int iconWidth;
    int baseWidth;
};

struct Settings {
    std::vector<DockSpec> docks;
    bool showOverlay;
    bool applyToSecondaryMonitors;
    bool scaleWithDpi;
    COLORREF color;
    BYTE alpha;
};

struct Taskbar {
    HWND hwnd;
    HWND overlay = nullptr;
    bool applying = false;
    // Set on WM_NCDESTROY: the HWND may be reused, so never trust it again.
    std::atomic<bool> dead{false};
};

[[clang::no_destroy]] Settings g_settings{};
std::atomic<int> g_iconCount{0};
bool IsTaskbar(HWND hwnd, bool* secondary);

std::wstring Lower(std::wstring value) {
    for (auto& c : value) c = towlower(c);
    return value;
}

// {9F4C2855-9F79-4B39-A8D0-E1D42DE1D5F3}, 5
const PROPERTYKEY kAppUserModelId = {
    {0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}},
    5};

std::wstring ReadAumid(IPropertyStore* store) {
    std::wstring result;
    PROPVARIANT value;
    PropVariantInit(&value);
    if (SUCCEEDED(store->GetValue(kAppUserModelId, &value)) &&
        value.vt == VT_LPWSTR && value.pwszVal)
        result = Lower(value.pwszVal);
    PropVariantClear(&value);
    return result;
}

std::wstring WindowAumid(HWND hwnd) {
    IPropertyStore* store = nullptr;
    if (FAILED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&store))))
        return L"";
    std::wstring result = ReadAumid(store);
    store->Release();
    return result;
}

// Squirrel installs (Discord, GitHub Desktop, ...) run from
// "<root>\\app-1.2.3\\X.exe"; normalize to "<root>\\x.exe".
std::wstring NormalizeExe(const std::wstring& lowerPath) {
    size_t file = lowerPath.rfind(L'\\');
    if (file == std::wstring::npos || file == 0) return lowerPath;
    size_t parent = lowerPath.rfind(L'\\', file - 1);
    if (parent == std::wstring::npos) return lowerPath;
    if (lowerPath.compare(parent + 1, 4, L"app-") != 0) return lowerPath;
    return lowerPath.substr(0, parent) + lowerPath.substr(file);
}

// Pinned taskbar shortcuts, keyed by target exe (or shortcut name when the
// shortcut has no file target, e.g. Store apps).
void AddPinned(std::set<std::wstring>* apps, std::set<std::wstring>* names,
               std::set<std::wstring>* aumids,
               std::set<std::wstring>* pathsWithoutAumid) {
    wchar_t appData[MAX_PATH]{};
    if (FAILED(SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, appData)))
        return;
    std::wstring dir = std::wstring(appData) +
        L"\\Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar\\";
    WIN32_FIND_DATAW data{};
    HANDLE find = FindFirstFileW((dir + L"*.lnk").c_str(), &data);
    if (find == INVALID_HANDLE_VALUE) return;
    do {
        std::wstring key;
        IShellLinkW* link = nullptr;
        if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr,
                                       CLSCTX_INPROC_SERVER,
                                       IID_PPV_ARGS(&link)))) {
            IPersistFile* file = nullptr;
            if (SUCCEEDED(link->QueryInterface(IID_PPV_ARGS(&file)))) {
                if (SUCCEEDED(file->Load((dir + data.cFileName).c_str(),
                                         STGM_READ))) {
                    wchar_t target[MAX_PATH]{};
                    if (SUCCEEDED(link->GetPath(target, MAX_PATH, nullptr,
                                                SLGP_RAWPATH)) &&
                        *target) {
                        wchar_t expanded[MAX_PATH]{};
                        ExpandEnvironmentStringsW(target, expanded, MAX_PATH);
                        key = Lower(expanded);
                        // Squirrel: Update.exe --processStart "X.exe"
                        const std::wstring updater = L"\\update.exe";
                        if (key.size() > updater.size() &&
                            key.compare(key.size() - updater.size(),
                                        updater.size(), updater) == 0) {
                            wchar_t args[1024]{};
                            link->GetArguments(args, ARRAYSIZE(args));
                            std::wstring a = Lower(args);
                            size_t at = a.find(L"--processstart");
                            if (at != std::wstring::npos) {
                                size_t b = a.find_first_not_of(L" =\"", at + 14);
                                size_t e = b == std::wstring::npos
                                               ? b
                                               : a.find_first_of(L" \"", b);
                                if (b != std::wstring::npos)
                                    key = key.substr(0, key.size() -
                                                            updater.size() + 1) +
                                          a.substr(b, e == std::wstring::npos
                                                          ? std::wstring::npos
                                                          : e - b);
                            }
                        }
                        key = NormalizeExe(key);
                    }
                    std::wstring aumid;
                    IPropertyStore* store = nullptr;
                    if (SUCCEEDED(link->QueryInterface(IID_PPV_ARGS(&store)))) {
                        aumid = ReadAumid(store);
                        store->Release();
                    }
                    if (!aumid.empty())
                        aumids->insert(aumid);
                    else if (!key.empty())
                        pathsWithoutAumid->insert(key);
                }
                file->Release();
            }
            link->Release();
        }
        std::wstring name = data.cFileName;
        name = Lower(name.substr(0, name.size() - 4));
        names->insert(name);
        apps->insert(key.empty() ? L"lnk:" + name : key);
    } while (FindNextFileW(find, &data));
    FindClose(find);
}

// "...\\WindowsApps\\Microsoft.WindowsTerminal_1.2_x64__8wekyb3d8bbwe\\..."
// -> "pkg:microsoft.windowsterminal". Empty when not a packaged app path.
std::wstring PackageKey(const std::wstring& lowerPath) {
    static const std::wstring marker = L"\\windowsapps\\";
    size_t at = lowerPath.find(marker);
    if (at == std::wstring::npos) return L"";
    size_t start = at + marker.size();
    size_t end = lowerPath.find_first_of(L"_\\", start);
    if (end == std::wstring::npos || end == start) return L"";
    return L"pkg:" + lowerPath.substr(start, end - start);
}

// Pinned Store apps have no .lnk; they live in the Taskband Favorites blob.
void AddPinnedPackages(std::set<std::wstring>* apps) {
    DWORD size = 0;
    const wchar_t* key =
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Taskband";
    if (RegGetValueW(HKEY_CURRENT_USER, key, L"Favorites", RRF_RT_REG_BINARY,
                     nullptr, nullptr, &size) != ERROR_SUCCESS || !size)
        return;
    std::vector<BYTE> data(size);
    if (RegGetValueW(HKEY_CURRENT_USER, key, L"Favorites", RRF_RT_REG_BINARY,
                     nullptr, data.data(), &size) != ERROR_SUCCESS)
        return;
    // The blob holds UTF-16 strings at arbitrary (even or odd) offsets.
    for (size_t shift = 0; shift < 2; ++shift) {
        std::wstring text;
        for (size_t i = shift; i + 1 < size; i += 2) {
            wchar_t c = static_cast<wchar_t>(data[i] | (data[i + 1] << 8));
            text.push_back(c >= 0x20 && c < 0xD800 ? towlower(c) : L'|');
        }
        size_t pos = 0;
        while ((pos = text.find(L"\\windowsapps\\", pos)) != std::wstring::npos) {
            std::wstring pkg = PackageKey(text.substr(pos, 300));
            if (!pkg.empty()) apps->insert(pkg);
            pos += 13;
        }
    }
}

bool ShownOnTaskbar(HWND hwnd) {
    if (!IsWindowVisible(hwnd) || IsTaskbar(hwnd, nullptr)) return false;
    wchar_t cls[64]{};
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    // Start, Search, Action Center, input panel, etc. are CoreWindows that
    // never get a taskbar button.
    if (wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0 ||
        wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0 ||
        wcscmp(cls, L"XamlExplorerHostIslandWindow") == 0)
        return false;
    LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    bool appWindow = ex & WS_EX_APPWINDOW;
    if (!appWindow && (GetWindow(hwnd, GW_OWNER) || (ex & WS_EX_TOOLWINDOW)))
        return false;
    if (ex & WS_EX_NOACTIVATE && !appWindow) return false;
    BOOL cloaked = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) && cloaked)
        return false;
    return GetWindowTextLengthW(hwnd) > 0;
}

int CountTaskbarIcons() {
    std::set<std::wstring> apps, pinnedNames, pinnedAumids, pinnedPlainPaths;
    AddPinned(&apps, &pinnedNames, &pinnedAumids, &pinnedPlainPaths);
    AddPinnedPackages(&apps);
    struct Ctx {
        std::set<std::wstring>* apps;
        std::set<std::wstring>* names;
        std::set<std::wstring>* aumids;
        std::set<std::wstring>* plainPaths;
    };
    Ctx ctx{&apps, &pinnedNames, &pinnedAumids, &pinnedPlainPaths};
    EnumWindows(
        [](HWND hwnd, LPARAM param) -> BOOL {
            auto* ctx = reinterpret_cast<Ctx*>(param);
            if (!ShownOnTaskbar(hwnd)) return TRUE;
            // Same AppUserModelID as a pinned shortcut: already counted.
            std::wstring aumid = WindowAumid(hwnd);
            if (!aumid.empty() && ctx->aumids->count(aumid)) return TRUE;
            DWORD pid = 0;
            GetWindowThreadProcessId(hwnd, &pid);
            std::wstring key;
            HANDLE process =
                OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
            if (process) {
                wchar_t path[1024]{};
                DWORD size = ARRAYSIZE(path);
                if (QueryFullProcessImageNameW(process, 0, path, &size))
                    key = Lower(path);
                CloseHandle(process);
            }
            std::wstring pkg = PackageKey(key);
            key = pkg.empty() ? NormalizeExe(key) : pkg;
            // Windows groups buttons by AppUserModelID. A window with its own
            // ID (Chrome PWAs and profiles, Electron apps) is its own button
            // unless a pinned shortcut without an ID points to the same exe.
            if (!aumid.empty() && !ctx->plainPaths->count(key) &&
                key.find(L"applicationframehost.exe") == std::wstring::npos) {
                bool shell = false;
                for (auto* host : {L"\\startmenuexperiencehost.exe",
                                   L"\\searchhost.exe",
                                   L"\\shellexperiencehost.exe"}) {
                    size_t n = wcslen(host);
                    shell |= key.size() >= n &&
                             key.compare(key.size() - n, n, host) == 0;
                }
                if (!shell) {
                    ctx->apps->insert(L"aumid:" + aumid);
                    return TRUE;
                }
            }
            static const wchar_t* kShellHosts[] = {
                L"\\startmenuexperiencehost.exe", L"\\searchhost.exe",
                L"\\shellexperiencehost.exe", L"\\textinputhost.exe",
                L"\\lockapp.exe", L"\\searchapp.exe",
                L"\\shellhost.exe"};
            for (auto* host : kShellHosts) {
                size_t n = wcslen(host);
                if (key.size() >= n &&
                    key.compare(key.size() - n, n, host) == 0)
                    return TRUE;
            }
            // UWP windows all belong to ApplicationFrameHost: count each one.
            if (key.empty() ||
                key.find(L"applicationframehost.exe") != std::wstring::npos) {
                wchar_t title[256]{};
                GetWindowTextW(hwnd, title, 256);
                std::wstring t = Lower(title);
                if (ctx->names->count(t)) return TRUE;  // pinned Store app
                key = L"wnd:" + t;
            }
            ctx->apps->insert(key);
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
    return static_cast<int>(apps.size());
}
[[clang::no_destroy]] std::mutex g_settingsMutex;
HANDLE g_stopEvent = nullptr;
HANDLE g_refreshEvent = nullptr;
HANDLE g_worker = nullptr;
HINSTANCE g_instance = nullptr;
UINT g_taskbarCreatedMessage = 0;

int HexDigit(wchar_t c) {
    if (c >= L'0' && c <= L'9') return c - L'0';
    if (c >= L'A' && c <= L'F') return c - L'A' + 10;
    if (c >= L'a' && c <= L'f') return c - L'a' + 10;
    return -1;
}

bool ParseColor(PCWSTR value, COLORREF* color, BYTE* alpha) {
    if (!value || wcslen(value) != 9 || value[0] != L'#') return false;
    unsigned number = 0;
    for (int i = 1; i < 9; ++i) {
        int digit = HexDigit(value[i]);
        if (digit < 0) return false;
        number = (number << 4) | digit;
    }
    *alpha = (number >> 24) & 0xff;
    *color = RGB((number >> 16) & 0xff, (number >> 8) & 0xff,
                 number & 0xff);
    return true;
}

Settings LoadSettings() {
    Settings settings{};
    for (int i = 0;; ++i) {
        PCWSTR h = Wh_GetStringSetting(L"rectangles[%d].horizontalAnchor", i);
        PCWSTR v = Wh_GetStringSetting(L"rectangles[%d].verticalAnchor", i);
        bool done = !*h || !*v;
        DockSpec spec{};
        if (!done) {
            spec.h = wcscmp(h, L"left") == 0    ? Anchor::Start
                     : wcscmp(h, L"right") == 0 ? Anchor::End
                                                : Anchor::Center;
            spec.v = wcscmp(v, L"top") == 0      ? Anchor::Start
                     : wcscmp(v, L"bottom") == 0 ? Anchor::End
                                                 : Anchor::Center;
        }
        Wh_FreeStringSetting(h);
        Wh_FreeStringSetting(v);
        if (done) break;
        spec.width = std::max(0, Wh_GetIntSetting(L"rectangles[%d].width", i));
        spec.height = std::max(0, Wh_GetIntSetting(L"rectangles[%d].height", i));
        spec.offsetX = Wh_GetIntSetting(L"rectangles[%d].offsetX", i);
        spec.offsetY = Wh_GetIntSetting(L"rectangles[%d].offsetY", i);
        spec.grow = Wh_GetIntSetting(L"rectangles[%d].growWithIcons", i) != 0;
        spec.iconWidth =
            std::max(0, Wh_GetIntSetting(L"rectangles[%d].iconWidth", i));
        spec.baseWidth = Wh_GetIntSetting(L"rectangles[%d].baseWidth", i);
        settings.docks.push_back(spec);
    }
    settings.showOverlay = Wh_GetIntSetting(L"showOverlay") != 0;
    settings.applyToSecondaryMonitors =
        Wh_GetIntSetting(L"applyToSecondaryMonitors") != 0;
    settings.scaleWithDpi = Wh_GetIntSetting(L"scaleWithDpi") != 0;
    PCWSTR color = Wh_GetStringSetting(L"overlayColor");
    if (!ParseColor(color, &settings.color, &settings.alpha)) {
        Wh_Log(L"Invalid overlayColor; using #80FF0000");
        ParseColor(L"#80FF0000", &settings.color, &settings.alpha);
    }
    Wh_FreeStringSetting(color);
    return settings;
}

bool IsTaskbar(HWND hwnd, bool* secondary = nullptr) {
    DWORD processId = 0;
    if (!GetWindowThreadProcessId(hwnd, &processId) ||
        processId != GetCurrentProcessId()) return false;
    wchar_t className[64]{};
    if (!GetClassNameW(hwnd, className, ARRAYSIZE(className))) return false;
    bool isSecondary = wcscmp(className, L"Shell_SecondaryTrayWnd") == 0;
    if (secondary) *secondary = isSecondary;
    return isSecondary || wcscmp(className, L"Shell_TrayWnd") == 0;
}

UINT WindowDpi(HWND hwnd) {
    using GetDpiForWindowFn = UINT(WINAPI*)(HWND);
    static auto fn = reinterpret_cast<GetDpiForWindowFn>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    UINT dpi = fn ? fn(hwnd) : 0;
    return dpi ? dpi : USER_DEFAULT_SCREEN_DPI;
}

int Scale(int value, UINT dpi, bool enabled) {
    return enabled ? MulDiv(value, dpi, USER_DEFAULT_SCREEN_DPI) : value;
}

int Place(Anchor anchor, int total, int size, int offset) {
    switch (anchor) {
        case Anchor::Start: return offset;
        case Anchor::End: return total - size - offset;
        default: return (total - size) / 2 + offset;
    }
}

// Builds the union of all configured rectangles in window coordinates.
// Returns nullptr when no rectangle is configured.
HRGN DockRegion(HWND hwnd, const Settings& settings) {
    if (settings.docks.empty()) return nullptr;
    RECT window{};
    GetWindowRect(hwnd, &window);
    int taskbarWidth = window.right - window.left;
    int taskbarHeight = window.bottom - window.top;
    UINT dpi = WindowDpi(hwnd);
    bool s = settings.scaleWithDpi;
    HRGN region = CreateRectRgn(0, 0, 0, 0);
    RECT bounds{0, 0, taskbarWidth, taskbarHeight};
    for (const auto& d : settings.docks) {
        int w = d.grow
                    ? Scale(std::max(0, d.baseWidth + g_iconCount.load() * d.iconWidth), dpi, s)
                    : d.width == 0 ? taskbarWidth : Scale(d.width, dpi, s);
        int h = d.height == 0 ? taskbarHeight : Scale(d.height, dpi, s);
        int x = Place(d.h, taskbarWidth, w, Scale(d.offsetX, dpi, s));
        int y = Place(d.v, taskbarHeight, h, Scale(d.offsetY, dpi, s));
        RECT dock{x, y, x + w, y + h};
        RECT clipped{};
        if (!IntersectRect(&clipped, &dock, &bounds)) continue;
        HRGN part = CreateRectRgnIndirect(&clipped);
        CombineRgn(region, region, part, RGN_OR);
        DeleteObject(part);
    }
    return region;
}

LRESULT CALLBACK OverlayProc(HWND hwnd, UINT message, WPARAM wParam,
                             LPARAM lParam) {
    if (message == WM_NCHITTEST) return HTTRANSPARENT;
    if (message == WM_PAINT) {
        PAINTSTRUCT paint{};
        HDC dc = BeginPaint(hwnd, &paint);
        auto brush = CreateSolidBrush(static_cast<COLORREF>(
            GetWindowLongPtrW(hwnd, GWLP_USERDATA)));
        FillRect(dc, &paint.rcPaint, brush);
        DeleteObject(brush);
        EndPaint(hwnd, &paint);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void DestroyOverlay(Taskbar* taskbar) {
    if (!taskbar->overlay) return;
    DestroyWindow(taskbar->overlay);
    taskbar->overlay = nullptr;
}

void Apply(Taskbar* taskbar) {
    if (taskbar->applying || !IsWindow(taskbar->hwnd)) return;
    taskbar->applying = true;
    Settings settings;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        settings = g_settings;
    }
    bool secondary = false;
    IsTaskbar(taskbar->hwnd, &secondary);
    if (secondary && !settings.applyToSecondaryMonitors) {
        SetWindowRgn(taskbar->hwnd, nullptr, TRUE);
        DestroyOverlay(taskbar);
        taskbar->applying = false;
        return;
    }

    HRGN region = DockRegion(taskbar->hwnd, settings);
    if (!region) {
        // No rectangles configured: leave the taskbar untouched.
        SetWindowRgn(taskbar->hwnd, nullptr, TRUE);
        DestroyOverlay(taskbar);
        taskbar->applying = false;
        return;
    }
    RECT box{};
    bool empty = GetRgnBox(region, &box) == NULLREGION;
    HRGN overlayRegion = CreateRectRgn(0, 0, 0, 0);
    CombineRgn(overlayRegion, region, nullptr, RGN_COPY);
    OffsetRgn(overlayRegion, -box.left, -box.top);
    if (!SetWindowRgn(taskbar->hwnd, region, TRUE)) {
        DeleteObject(region);  // SetWindowRgn owns the region only on success.
        DeleteObject(overlayRegion);
        DestroyOverlay(taskbar);
        Wh_Log(L"SetWindowRgn failed for %p", taskbar->hwnd);
        taskbar->applying = false;
        return;
    }

    if (!settings.showOverlay || empty) {
        DeleteObject(overlayRegion);
        DestroyOverlay(taskbar);
        taskbar->applying = false;
        return;
    }
    RECT taskbarRect{};
    GetWindowRect(taskbar->hwnd, &taskbarRect);
    POINT origin{taskbarRect.left + box.left, taskbarRect.top + box.top};
    int width = box.right - box.left;
    int height = box.bottom - box.top;
    if (!taskbar->overlay) {
        taskbar->overlay = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
                WS_EX_NOACTIVATE | WS_EX_TOPMOST,
            kOverlayClass, L"", WS_POPUP, origin.x, origin.y, width, height,
            nullptr, nullptr, g_instance, nullptr);
        if (!taskbar->overlay) Wh_Log(L"Overlay creation failed");
    }
    if (taskbar->overlay) {
        SetWindowLongPtrW(taskbar->overlay, GWLP_USERDATA, settings.color);
        SetLayeredWindowAttributes(taskbar->overlay, 0, settings.alpha,
                                   LWA_ALPHA);
        SetWindowPos(taskbar->overlay, HWND_TOPMOST, origin.x, origin.y,
                     width, height, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        if (!SetWindowRgn(taskbar->overlay, overlayRegion, TRUE))
            DeleteObject(overlayRegion);
        overlayRegion = nullptr;
        InvalidateRect(taskbar->overlay, nullptr, TRUE);
    }
    if (overlayRegion) DeleteObject(overlayRegion);
    taskbar->applying = false;
}

LRESULT CALLBACK TaskbarProc(HWND hwnd, UINT message, WPARAM wParam,
                             LPARAM lParam, DWORD_PTR refData) {
    auto* taskbar = reinterpret_cast<Taskbar*>(refData);
    if (message == kApplyMessage) {
        Apply(taskbar);
        return 0;
    }
    if (message == kRestoreMessage) {
        SetWindowRgn(hwnd, nullptr, TRUE);
        DestroyOverlay(taskbar);
        return 0;
    }
    if (message == WM_NCDESTROY) {
        DestroyOverlay(taskbar);
        taskbar->dead = true;
        return DefSubclassProc(hwnd, message, wParam, lParam);
    }
    LRESULT result = DefSubclassProc(hwnd, message, wParam, lParam);
    if (message == WM_WINDOWPOSCHANGED || message == WM_DISPLAYCHANGE ||
        message == WM_DPICHANGED || message == g_taskbarCreatedMessage) {
        Apply(taskbar);
    }
    return result;
}

bool SendToTaskbar(Taskbar* taskbar, UINT message) {
    if (taskbar->dead || !IsWindow(taskbar->hwnd)) return false;
    DWORD_PTR result = 0;
    if (!SendMessageTimeoutW(taskbar->hwnd, message, 0, 0,
                             SMTO_ABORTIFHUNG | SMTO_BLOCK, kSendTimeoutMs,
                             &result)) {
        Wh_Log(L"Taskbar %p did not respond", taskbar->hwnd);
        return false;
    }
    return true;
}

bool AnyGrow() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    for (const auto& d : g_settings.docks)
        if (d.grow) return true;
    return false;
}

// Recounts icons when needed. Returns true when the count changed.
bool UpdateIconCount() {
    if (!AnyGrow()) return false;
    int count = CountTaskbarIcons();
    bool changed = g_iconCount.exchange(count) != count;
    if (changed) Wh_Log(L"Taskbar icons counted: %d", count);
    return changed;
}

// Drops destroyed taskbars and subclasses new ones. Returns true when a
// taskbar was added.
bool Discover(std::vector<Taskbar*>* taskbars) {
    for (auto it = taskbars->begin(); it != taskbars->end();) {
        if ((*it)->dead || !IsWindow((*it)->hwnd)) {
            delete *it;
            it = taskbars->erase(it);
        } else {
            ++it;
        }
    }
    struct Ctx {
        std::vector<Taskbar*>* taskbars;
        bool added;
    } ctx{taskbars, false};
    EnumWindows(
        [](HWND hwnd, LPARAM param) -> BOOL {
            auto* ctx = reinterpret_cast<Ctx*>(param);
            if (!IsTaskbar(hwnd, nullptr)) return TRUE;
            for (auto* taskbar : *ctx->taskbars)
                if (taskbar->hwnd == hwnd) return TRUE;
            auto* taskbar = new Taskbar{hwnd};
            if (!WindhawkUtils::SetWindowSubclassFromAnyThread(
                    hwnd, TaskbarProc, reinterpret_cast<DWORD_PTR>(taskbar))) {
                Wh_Log(L"Failed to subclass taskbar %p", hwnd);
                delete taskbar;
                return TRUE;
            }
            ctx->taskbars->push_back(taskbar);
            ctx->added = true;
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
    return ctx.added;
}

std::atomic<bool> g_windowsChanged{false};

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObject,
                           LONG idChild, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF) return;
    // Destroyed windows can no longer be inspected; accept them as-is.
    if (hwnd && IsWindow(hwnd) &&
        GetAncestor(hwnd, GA_PARENT) != GetDesktopWindow())
        return;
    g_windowsChanged = true;
}

// Event driven: nothing runs while no top-level window appears, disappears or
// changes virtual desktop, and the pinned list does not change.
DWORD WINAPI DiscoveryThread(void*) {
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    std::vector<Taskbar*> taskbars;

    // Foreground changes also catch windows of killed processes, whose
    // destroy events are not always reported.
    HWINEVENTHOOK hooks[] = {
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                        nullptr, WinEventProc, 0, 0,
                        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNTHREAD),
        SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_HIDE, nullptr,
                        WinEventProc, 0, 0,
                        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNTHREAD),
        SetWinEventHook(0x8017 /* EVENT_OBJECT_CLOAKED */, 0x8018 /* UNCLOAKED */, nullptr,
                        WinEventProc, 0, 0,
                        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNTHREAD)};

    // Pinned items: Store pins live in the registry, others in a folder.
    HANDLE registryEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    HKEY taskband = nullptr;
    RegOpenKeyExW(HKEY_CURRENT_USER,
                  L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Taskband",
                  0, KEY_NOTIFY, &taskband);
    auto armRegistry = [&] {
        if (taskband && registryEvent)
            RegNotifyChangeKeyValue(taskband, FALSE, REG_NOTIFY_CHANGE_LAST_SET,
                                    registryEvent, TRUE);
    };
    armRegistry();
    HANDLE folderChange = INVALID_HANDLE_VALUE;
    wchar_t appData[MAX_PATH]{};
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, appData))) {
        std::wstring dir = std::wstring(appData) +
            L"\\Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar";
        folderChange = FindFirstChangeNotificationW(
            dir.c_str(), FALSE,
            FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE);
    }

    std::vector<HANDLE> handles{g_stopEvent, g_refreshEvent};
    if (registryEvent && taskband) handles.push_back(registryEvent);
    size_t registryIndex = registryEvent && taskband ? 2 : SIZE_MAX;
    size_t folderIndex = SIZE_MAX;
    if (folderChange != INVALID_HANDLE_VALUE) {
        folderIndex = handles.size();
        handles.push_back(folderChange);
    }

    // Count first so a growing rectangle starts at the right width.
    UpdateIconCount();
    Discover(&taskbars);
    for (auto* taskbar : taskbars) SendToTaskbar(taskbar, kApplyMessage);

    bool dirty = false;
    DWORD dirtySince = 0;
    for (;;) {
        DWORD timeout = INFINITE;
        if (dirty) {
            DWORD elapsed = GetTickCount() - dirtySince;
            timeout = elapsed >= kDebounceMs ? 0 : kDebounceMs - elapsed;
        }
        DWORD wait = MsgWaitForMultipleObjects(
            static_cast<DWORD>(handles.size()), handles.data(), FALSE, timeout,
            QS_ALLINPUT);
        if (wait == WAIT_OBJECT_0) break;
        bool refresh = wait == WAIT_OBJECT_0 + 1;
        if (wait == WAIT_OBJECT_0 + handles.size()) {
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        } else if (wait == WAIT_OBJECT_0 + registryIndex) {
            armRegistry();
            g_windowsChanged = true;
        } else if (wait == WAIT_OBJECT_0 + folderIndex) {
            FindNextChangeNotification(folderChange);
            g_windowsChanged = true;
        }
        if (g_windowsChanged.exchange(false) && !dirty) {
            dirty = true;
            dirtySince = GetTickCount();
        }
        bool debounced = dirty && GetTickCount() - dirtySince >= kDebounceMs;
        if (!refresh && !debounced) continue;
        dirty = false;
        bool added = Discover(&taskbars);
        bool countChanged = UpdateIconCount();
        if (refresh || added || countChanged)
            for (auto* taskbar : taskbars) SendToTaskbar(taskbar, kApplyMessage);
    }

    for (auto hook : hooks)
        if (hook) UnhookWinEvent(hook);
    if (folderChange != INVALID_HANDLE_VALUE)
        FindCloseChangeNotification(folderChange);
    if (taskband) RegCloseKey(taskband);
    if (registryEvent) CloseHandle(registryEvent);
    for (auto* taskbar : taskbars) {
        if (SendToTaskbar(taskbar, kRestoreMessage)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(taskbar->hwnd,
                                                               TaskbarProc);
            delete taskbar;
        }
        // A taskbar that did not respond keeps its record: its subclass may
        // still reference it.
    }
    if (SUCCEEDED(com)) CoUninitialize();
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
    // File Explorer windows may run in separate explorer.exe processes
    // ("/factory,{...} -Embedding"). Only the shell process owns the taskbar.
    std::wstring commandLine = Lower(GetCommandLineW());
    if (commandLine.find(L"/factory") != std::wstring::npos ||
        commandLine.find(L"-embedding") != std::wstring::npos)
        return FALSE;
    g_settings = LoadSettings();
    g_taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&OverlayProc), &g_instance);
    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = OverlayProc;
    windowClass.hInstance = g_instance;
    windowClass.lpszClassName = kOverlayClass;
    if (!RegisterClassW(&windowClass)) return FALSE;
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_refreshEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_refreshEvent) {
        if (g_stopEvent) CloseHandle(g_stopEvent);
        if (g_refreshEvent) CloseHandle(g_refreshEvent);
        UnregisterClassW(kOverlayClass, g_instance);
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    g_worker = CreateThread(nullptr, 0, DiscoveryThread, nullptr, 0, nullptr);
    if (!g_worker) Wh_Log(L"Failed to start taskbar discovery");
}

BOOL Wh_ModSettingsChanged(BOOL*) {
    Settings settings = LoadSettings();
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = settings;
    }
    if (g_refreshEvent) SetEvent(g_refreshEvent);
    return TRUE;
}

void Wh_ModUninit() {
    if (g_worker) {
        SetEvent(g_stopEvent);
        WaitForSingleObject(g_worker, INFINITE);
        CloseHandle(g_worker);
        g_worker = nullptr;
    }
    CloseHandle(g_stopEvent);
    CloseHandle(g_refreshEvent);
    UnregisterClassW(kOverlayClass, g_instance);
}
