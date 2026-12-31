// ==WindhawkMod==
// @id              taskbar-tray-icons-monitor
// @name            Taskbar Tray Icons Monitor
// @description     Shows the tray icons of selected apps in a separate area of the taskbar, on the monitors you choose, optionally with their tooltip as text
// @version         1.0.0
// @author          DanRotaru
// @github          https://github.com/DanRotaru
// @donateUrl       https://buymeacoffee.com/widget/page/danrotaru
// @homepage        https://dan13.me/
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -luser32 -lshlwapi -lole32 -loleaut32 -lruntimeobject
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Tray Icons Monitor

Shows the tray icons of the apps you select in a separate area of the taskbar,
on the monitors you choose. It's meant for keeping an eye on a few status icons
(a build, sync, a VPN) from any monitor.

**This isn't a second system tray.** The mod only shows live copies of the
selected apps' icons. The real tray stays as it is, on the main taskbar. Other
icons, the hidden icons menu and the quick settings aren't copied.

![Taskbar Tray Icons Monitor](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/taskbar-tray-icons-monitor/screenshots/main.webp)

## Features

- **Your apps**: add apps by the full path of their exe
  (`C:\Program Files\App\app.exe`) or just its file name (`app.exe`).
  Environment variables such as `%LOCALAPPDATA%` are allowed.
- **Monitors**: show the icons on all monitors, or only on the ones you list
  (`2`, `2, 3`), counted from left to right. By default the main taskbar gets
  a copy too (handy for the text); list only your other monitors to leave it
  out.
- **Position**: at the left edge of the taskbar, before or after the tray icons,
  or before or after the clock. **Position offset** moves the icons further to
  the right or the left. The icons are part of the taskbar, which makes room for
  them if needed.
- **Tooltip as text**: shows the first line of each icon's tooltip next to it
  (e.g. "1 working · 2 idle"), with the text left or right of the icon, or text
  only (**Layout**). Cut parts you don't need with **Remove text**; the hover
  tooltip keeps the full text.
- **Text style**: color (automatic for a light or dark taskbar, or your own),
  opacity, font size and maximum width.
- **Icon size**: each icon's own size, pixel for pixel like the main tray
  (sharpest), or a custom size scaled with the monitor's DPI.
- **Works like the real icon**: left, right, middle and double clicks and the
  context menu are passed to the app.

## Styling

The icons are native XAML elements, so they can be styled with the
[Windows 11 Taskbar Styler](https://windhawk.net/mods/windows-11-taskbar-styler)
mod. The targets are:

- `StackPanel#TrayIconsMonitor`: the area with all the icons
- `Button#TrayIconsMonitorButton`: the button of an icon
- `Image#TrayIconsMonitorIcon`: the icon
- `TextBlock#TrayIconsMonitorText`: the text

## Similar mods

- [Split Tray](https://windhawk.net/mods/split-tray) splits the tray between
  displays, with rules for which tray each icon goes to. This mod leaves the
  tray alone and shows copies of the icons.
- [Taskbar multi-tray](https://windhawk.net/mods/taskbar-multi-tray) shows the
  whole system tray on other monitors. This mod shows only the apps you select,
  and can show their tooltips as text.

## Notes

Windows 11 only.

Icons of apps that were already running when the mod started appear once the
app updates its icon. The mod asks the listed apps to add their icons again
when it starts, which works for most apps; otherwise restart the app.

Created with ❤️ by [DanRotaru](https://dan13.me/?utm_source=taskbar-tray-icons-monitor)
*/
// ==/WindhawkModReadme==

// clang-format off
// ==WindhawkModSettings==
/*
- apps: [""]
  $name: Apps
  $description: >-
    Full path of each app's exe, e.g. C:\Program Files\App\app.exe, or just
    its file name, e.g. app.exe. Environment variables such as %LOCALAPPDATA%
    are allowed.
- monitors: ""
  $name: Monitors
  $description: >-
    Numbers of the monitors to show the icons on, counted from left to right
    (the leftmost monitor is 1), e.g. 2 or 2, 3 or 2 3 or 2;3. Empty shows
    them on all monitors, the main one included.
- position: left
  $name: Position
  $description: >-
    Where on the taskbars the icons are shown. On a vertical taskbar, left is
    the top and right is the bottom.
  $options:
    - left: Left, at the edge of the taskbar
    - right: Right, before the tray icons
    - afterTray: Right, after the tray icons
    - beforeClock: Right, before the clock
    - afterClock: Right, after the clock
- positionOffset: 0
  $name: Position offset (px)
  $description: >-
    Moves the icons from their position. Positive numbers move them to the
    right, negative numbers to the left, e.g. -20 (down and up on a vertical
    taskbar). On the right, the icons next to them don't make room for this.
- customIconSize: 0
  $name: Icon size (px)
  $description: >-
    0 draws each icon at its own size, pixel for pixel, as in the main tray
    (sharpest). Other values scale the icons with the monitor's DPI.
- padding: 8
  $name: Space around each icon (px)
- layout: iconTextRight
  $name: Layout
  $description: >-
    The text is the first line of each icon's tooltip. A vertical taskbar shows
    only the icons.
  $options:
    - iconOnly: Icon only
    - iconTextRight: Icon with the text on the right
    - iconTextLeft: Icon with the text on the left
    - textOnly: Text only
- removeText: ""
  $name: Remove text
  $description: >-
    Parts to remove from the text shown on the taskbar, separated by ;
    (e.g. "MyApp - ;Status: "). The hover tooltip keeps the full text.
- textColor: auto
  $name: Text color
  $description: >-
    Hex color, e.g. #FFFFFF, or auto for white on a dark taskbar and black on
    a light one
- textOpacity: 75
  $name: Text opacity (%)
- fontSize: 10
  $name: Font size (px)
- maxTextWidth: 500
  $name: Maximum text width (px)
  $description: Longer text is cut with an ellipsis
*/
// ==/WindhawkModSettings==
// clang-format on

#include <windhawk_utils.h>

#include <shellapi.h>
#include <shlwapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#undef GetCurrentTime  // clashes with a XAML method

#include <winrt/Windows.Devices.Input.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;

// ---------------------------------------------------------------------------
// Tray message payload (what Shell_NotifyIcon sends to Shell_TrayWnd)
// ---------------------------------------------------------------------------

struct NOTIFYICONDATA32 {
    DWORD cbSize;
    DWORD hWnd;
    UINT uID;
    UINT uFlags;
    UINT uCallbackMessage;
    DWORD hIcon;
    WCHAR szTip[128];
    DWORD dwState;
    DWORD dwStateMask;
    WCHAR szInfo[256];
    UINT uTimeoutOrVersion;
    WCHAR szInfoTitle[64];
    DWORD dwInfoFlags;
    GUID guidItem;
    DWORD hBalloonIcon;
};
struct TRAYNOTIFYDATAW {
    DWORD dwSignature;
    DWORD dwMessage;
    NOTIFYICONDATA32 nid;
};
static_assert(sizeof(NOTIFYICONDATA32) == 956, "layout");

constexpr DWORD kTraySignature = 0x34753423;
constexpr ULONG_PTR kTrayCopyDataId = 1;

// ---------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------

enum class Position { Left, BeforeTray, AfterTray, BeforeClock, AfterClock };

struct Settings {
    std::vector<std::wstring> apps;  // lower case
    Position position = Position::Left;
    int offset = 0;
    int iconSize = 0;  // 0: native
    int padding = 8;
    bool showIcon = true;
    bool showText = true;
    bool textLeft = false;
    bool textColorAuto = true;  // white on a dark taskbar, black on light
    COLORREF textColor = RGB(255, 255, 255);
    int textOpacity = 75;
    int fontSize = 10;
    int maxTextWidth = 500;
    std::vector<std::wstring> removeTexts;
    std::vector<int> monitors;  // empty: all
};

struct TrayIcon {
    HWND hWnd = nullptr;
    UINT uID = 0;
    bool hasGuid = false;
    GUID guid{};
    UINT callbackMsg = 0;
    UINT version = 0;
    HICON hIcon = nullptr;  // our copy
    std::wstring tip;
    bool hidden = false;
    std::wstring exePath;  // lower case
    unsigned long long order = 0;  // also identifies the icon
    unsigned int revision = 0;     // changes with hIcon
};

std::mutex g_lock;
Settings g_settings;
std::vector<TrayIcon> g_icons;
unsigned long long g_orderCounter = 0;

std::atomic<bool> g_unloading{false};

// Subclassed taskbar windows. Found once at load, then caught as they are
// created (CreateWindowExW / CreateWindowInBand hooks), on any thread.
std::mutex g_taskbarsLock;
HWND g_trayWnd = nullptr;
std::vector<HWND> g_secondaryTaskbars;

// Messages to the subclassed taskbar windows.
UINT g_msgCreate;
UINT g_msgDestroy;
UINT g_msgRefresh;  // wParam: the settings have changed
UINT g_msgMakeRoom;

UINT g_msgTaskbarCreated;

const wchar_t kStateProp[] = L"WhTrayIconsMonitorState";

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

std::wstring ToLower(std::wstring s) {
    if (!s.empty()) {
        CharLowerBuffW(s.data(), (DWORD)s.size());
    }
    return s;
}

std::wstring GetWindowExePath(HWND hWnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (!pid) {
        return {};
    }
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        return {};
    }
    WCHAR path[MAX_PATH * 2];
    DWORD size = ARRAYSIZE(path);
    std::wstring result;
    if (QueryFullProcessImageNameW(process, 0, path, &size)) {
        result = ToLower(path);
    }
    CloseHandle(process);
    return result;
}

// Index of the matching entry in an app list, or -1.
int MatchAppIn(const std::vector<std::wstring>& apps,
               const std::wstring& exePath) {
    if (exePath.empty()) {
        return -1;
    }
    const wchar_t* fileName = PathFindFileNameW(exePath.c_str());
    for (size_t i = 0; i < apps.size(); i++) {
        const std::wstring& app = apps[i];
        bool hasDir = app.find(L'\\') != std::wstring::npos;
        if (hasDir ? app == exePath : app == fileName) {
            return (int)i;
        }
    }
    return -1;
}

// Index of the matching entry in the app list, or -1. Caller holds g_lock.
int MatchApp(const std::wstring& exePath) {
    return MatchAppIn(g_settings.apps, exePath);
}

// Updates the icons on all taskbars.
void PostRefresh(bool settingsChanged = false) {
    for (const wchar_t* className :
         {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        HWND taskbar = nullptr;
        while ((taskbar = FindWindowExW(nullptr, taskbar, className,
                                        nullptr))) {
            if (GetPropW(taskbar, kStateProp)) {
                PostMessageW(taskbar, g_msgRefresh, settingsChanged, 0);
            }
        }
    }
}

// Visible icons of listed apps, in display order. Caller holds g_lock.
std::vector<const TrayIcon*> GetShownIcons() {
    std::vector<std::pair<int, const TrayIcon*>> list;
    for (const TrayIcon& icon : g_icons) {
        if (icon.hidden || !icon.hIcon) {
            continue;
        }
        int index = MatchApp(icon.exePath);
        if (index >= 0) {
            list.push_back({index, &icon});
        }
    }
    std::stable_sort(list.begin(), list.end(), [](auto& a, auto& b) {
        if (a.first != b.first) {
            return a.first < b.first;
        }
        return a.second->order < b.second->order;
    });
    std::vector<const TrayIcon*> result;
    for (auto& item : list) {
        result.push_back(item.second);
    }
    return result;
}

// ---------------------------------------------------------------------------
// Tray message handling (runs on the taskbar thread)
// ---------------------------------------------------------------------------

void HandleTrayData(const TRAYNOTIFYDATAW* data) {
    const NOTIFYICONDATA32& nid = data->nid;
    HWND hWnd = (HWND)(ULONG_PTR)nid.hWnd;
    bool byGuid = (nid.uFlags & NIF_GUID) != 0;

    std::lock_guard<std::mutex> guard(g_lock);

    auto it = std::find_if(g_icons.begin(), g_icons.end(),
                           [&](const TrayIcon& icon) {
                               if (byGuid) {
                                   return icon.hasGuid &&
                                          IsEqualGUID(icon.guid, nid.guidItem);
                               }
                               return icon.hWnd == hWnd && icon.uID == nid.uID;
                           });

    bool changed = false;

    switch (data->dwMessage) {
        case NIM_ADD:
        case NIM_MODIFY: {
            if (it == g_icons.end()) {
                if (!hWnd) {
                    return;
                }
                TrayIcon icon;
                icon.hWnd = hWnd;
                icon.uID = nid.uID;
                icon.exePath = GetWindowExePath(hWnd);
                icon.order = ++g_orderCounter;
                g_icons.push_back(std::move(icon));
                it = g_icons.end() - 1;
            }
            TrayIcon& icon = *it;
            if (hWnd) {
                icon.hWnd = hWnd;
            }
            if (byGuid) {
                icon.hasGuid = true;
                icon.guid = nid.guidItem;
            }
            if (nid.uFlags & NIF_MESSAGE) {
                icon.callbackMsg = nid.uCallbackMessage;
            }
            bool listed = MatchApp(icon.exePath) >= 0;
            if (nid.uFlags & NIF_ICON) {
                if (icon.hIcon) {
                    DestroyIcon(icon.hIcon);
                }
                // Only the listed apps' icons are copied. When an app is
                // added to the list, it's asked to add its icons again.
                HICON source = (HICON)(ULONG_PTR)nid.hIcon;
                icon.hIcon = source && listed ? CopyIcon(source) : nullptr;
                icon.revision++;
            }
            if (nid.uFlags & NIF_TIP) {
                WCHAR tip[ARRAYSIZE(nid.szTip) + 1] = {};
                memcpy(tip, nid.szTip, sizeof(nid.szTip));
                icon.tip = tip;
            }
            if ((nid.uFlags & NIF_STATE) && (nid.dwStateMask & NIS_HIDDEN)) {
                icon.hidden = (nid.dwState & NIS_HIDDEN) != 0;
            }
            changed = listed;
            break;
        }
        case NIM_SETVERSION:
            if (it != g_icons.end()) {
                it->version = nid.uTimeoutOrVersion;
            }
            break;
        case NIM_DELETE:
            if (it != g_icons.end()) {
                changed = MatchApp(it->exePath) >= 0;
                if (it->hIcon) {
                    DestroyIcon(it->hIcon);
                }
                g_icons.erase(it);
            }
            break;
    }

    if (changed) {
        PostRefresh();
    }
}

LRESULT HandleTaskbarMessage(HWND hWnd, UINT uMsg, WPARAM wParam,
                             LPARAM lParam);

LRESULT CALLBACK TrayWndSubclassProc(HWND hWnd,
                                     UINT uMsg,
                                     WPARAM wParam,
                                     LPARAM lParam,
                                     DWORD_PTR dwRefData) {
    if (uMsg == WM_COPYDATA) {
        auto* cds = (const COPYDATASTRUCT*)lParam;
        if (cds && cds->dwData == kTrayCopyDataId &&
            cds->cbData >= offsetof(TRAYNOTIFYDATAW, nid) +
                               offsetof(NOTIFYICONDATA32, szInfo)) {
            // Copy into a full-size zeroed struct; old apps send less.
            TRAYNOTIFYDATAW data = {};
            memcpy(&data, cds->lpData,
                   std::min<size_t>(cds->cbData, sizeof(data)));
            if (data.dwSignature == kTraySignature) {
                HandleTrayData(&data);
            }
        }
    }
    // The main taskbar can show the icons too.
    return HandleTaskbarMessage(hWnd, uMsg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Taskbar XAML: finding the taskbar's element tree
// ---------------------------------------------------------------------------

// The XAML root of a taskbar is found as in "Multirow taskbar for Windows 11"
// by m417z.
void* CTaskBand_ITaskListWndSite_vftable;
void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;
GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

size_t g_taskbarElementOffset = 0;  // of the taskbar element in TaskbarHost

bool FindTaskbarElementOffset() {
#if defined(_M_X64)
    // 48:83EC 28 | sub rsp,28
    // 48:83C1 48 | add rcx,48
    const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
    if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
        b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
        g_taskbarElementOffset = b[7];
        return true;
    }
#elif defined(_M_ARM64)
    // 7f2303d5 pacibsp
    // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
    // fd030091 mov     fp, sp
    // 080c41f8 ldr     x8, [x0, #0x10]!
    const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
    if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
        p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
        g_taskbarElementOffset = (p[3] >> 12) & 0xFF;
        return true;
    }
#else
#error "Unsupported architecture"
#endif
    return false;
}

bool LoadTaskbarSymbols() {
    HMODULE module =
        LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"No taskbar.dll: the Windows 11 taskbar is required");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
    };
    if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                    ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"Loading the taskbar.dll symbols failed");
        return false;
    }
    if (!FindTaskbarElementOffset()) {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        return false;
    }
    return true;
}

// The root element of a taskbar's XAML, or null if it isn't ready yet.
// Taskbar thread only.
wux::FrameworkElement GetTaskbarRoot(HWND taskbar, bool secondary) {
    HWND taskSwWnd = secondary
                         ? FindWindowExW(taskbar, nullptr, L"WorkerW", nullptr)
                         : (HWND)GetPropW(taskbar, L"TaskbandHWND");
    void* taskBand =
        taskSwWnd ? (void*)GetWindowLongPtrW(taskSwWnd, 0) : nullptr;
    if (!taskBand) {
        return nullptr;
    }
    void* vftable = secondary ? CSecondaryTaskBand_ITaskListWndSite_vftable
                              : CTaskBand_ITaskListWndSite_vftable;
    void* site = taskBand;
    for (int i = 0; *(void**)site != vftable; i++) {
        if (i == 20) {
            return nullptr;
        }
        site = (void**)site + 1;
    }

    void* host[2] = {};  // std::shared_ptr<TaskbarHost>
    (secondary ? CSecondaryTaskBand_GetTaskbarHost_Original
               : CTaskBand_GetTaskbarHost_Original)(site, host);
    wux::FrameworkElement element{nullptr};
    if (host[0]) {
        if (auto* unknown =
                *(::IUnknown**)((BYTE*)host[0] + g_taskbarElementOffset)) {
            unknown->QueryInterface(winrt::guid_of<wux::FrameworkElement>(),
                                    winrt::put_abi(element));
        }
    }
    if (host[1]) {
        std__Ref_count_base__Decref_Original(host[1]);
    }
    auto xamlRoot = element ? element.XamlRoot() : nullptr;
    return xamlRoot ? xamlRoot.Content().try_as<wux::FrameworkElement>()
                    : nullptr;
}

template <typename Predicate>
wux::FrameworkElement FindDescendant(const wux::DependencyObject& parent,
                                     const Predicate& predicate,
                                     int depth = 24) {
    int count = wuxm::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(parent, i);
        auto element = child.try_as<wux::FrameworkElement>();
        if (element && predicate(element)) {
            return element;
        }
        if (depth > 1) {
            if (auto found = FindDescendant(child, predicate, depth - 1)) {
                return found;
            }
        }
    }
    return nullptr;
}

wux::FrameworkElement FindByName(const wux::DependencyObject& parent,
                                 std::wstring_view name,
                                 int depth = 24) {
    return FindDescendant(
        parent,
        [&](const wux::FrameworkElement& element) {
            return element.Name() == name;
        },
        depth);
}

// ---------------------------------------------------------------------------
// Icons and texts
// ---------------------------------------------------------------------------

// Renders an icon to premultiplied BGRA, deriving alpha from a black and a
// white background so that icons with and without an alpha channel both work.
std::vector<DWORD> RenderIcon(HICON icon, int width, int height) {
    size_t count = (size_t)width * height;
    std::vector<DWORD> out(count);
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;

    HDC dc = CreateCompatibleDC(nullptr);
    DWORD* bits[2] = {};
    HBITMAP bmp[2] = {};
    for (int i = 0; i < 2; i++) {
        bmp[i] = CreateDIBSection(dc, &bmi, DIB_RGB_COLORS, (void**)&bits[i],
                                  nullptr, 0);
        if (!bmp[i]) {
            continue;
        }
        HGDIOBJ old = SelectObject(dc, bmp[i]);
        memset(bits[i], i ? 0xFF : 0x00, count * 4);
        DrawIconEx(dc, 0, 0, icon, width, height, 0, nullptr, DI_NORMAL);
        GdiFlush();
        SelectObject(dc, old);
    }

    if (bits[0] && bits[1]) {
        for (size_t p = 0; p < count; p++) {
            DWORD b = bits[0][p], w = bits[1][p];
            int diff = (int)((w >> 8) & 0xFF) - (int)((b >> 8) & 0xFF);
            int alpha = std::clamp(255 - diff, 0, 255);
            int r = std::min((int)((b >> 16) & 0xFF), alpha);
            int g = std::min((int)((b >> 8) & 0xFF), alpha);
            int bl = std::min((int)(b & 0xFF), alpha);
            out[p] = (alpha << 24) | (r << 16) | (g << 8) | bl;
        }
    }

    for (HBITMAP b : bmp) {
        if (b) {
            DeleteObject(b);
        }
    }
    DeleteDC(dc);
    return out;
}

// Size of an icon's own image.
SIZE GetIconSize(HICON icon) {
    SIZE size = {0, 0};
    ICONINFO info;
    if (!GetIconInfo(icon, &info)) {
        return size;
    }
    BITMAP bm;
    if (info.hbmColor && GetObjectW(info.hbmColor, sizeof(bm), &bm)) {
        size = {bm.bmWidth, bm.bmHeight};
    } else if (info.hbmMask && GetObjectW(info.hbmMask, sizeof(bm), &bm)) {
        size = {bm.bmWidth, bm.bmHeight / 2};
    }
    if (info.hbmColor) {
        DeleteObject(info.hbmColor);
    }
    if (info.hbmMask) {
        DeleteObject(info.hbmMask);
    }
    return size;
}

// First line of a tooltip, without the parts listed in "Remove text".
std::wstring GetShownText(const std::wstring& tip,
                          const std::vector<std::wstring>& removeTexts) {
    size_t end = tip.find_first_of(L"\r\n");
    std::wstring text = end == std::wstring::npos ? tip : tip.substr(0, end);
    for (const std::wstring& part : removeTexts) {
        size_t pos;
        while ((pos = text.find(part)) != std::wstring::npos) {
            text.erase(pos, part.size());
        }
    }
    size_t first = text.find_first_not_of(L" \t");
    if (first == std::wstring::npos) {
        return {};
    }
    size_t last = text.find_last_not_of(L" \t");
    return text.substr(first, last - first + 1);
}

// Number of the monitor a window is on, counting the monitors from left to
// right (then top to bottom), starting at 1. The \\.\DISPLAYn numbers often
// differ from the numbers in Settings > Display, so they aren't used.
int GetMonitorNumber(HWND hWnd) {
    HMONITOR target = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    std::vector<std::pair<RECT, HMONITOR>> monitors;
    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR monitor, HDC, LPRECT rect, LPARAM lParam) -> BOOL {
            ((std::vector<std::pair<RECT, HMONITOR>>*)lParam)
                ->push_back({*rect, monitor});
            return TRUE;
        },
        (LPARAM)&monitors);
    std::sort(monitors.begin(), monitors.end(), [](auto& a, auto& b) {
        if (a.first.left != b.first.left) {
            return a.first.left < b.first.left;
        }
        return a.first.top < b.first.top;
    });
    for (size_t i = 0; i < monitors.size(); i++) {
        if (monitors[i].second == target) {
            return (int)i + 1;
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// The icons on a taskbar: XAML elements in the taskbar's own tree. Each
// taskbar has a state (a window property), used only on the taskbar's thread.
// ---------------------------------------------------------------------------

// Names of the added elements, for styling (Windows 11 Taskbar Styler).
const wchar_t kPanelName[] = L"TrayIconsMonitor";
const wchar_t kItemName[] = L"TrayIconsMonitorItem";
const wchar_t kButtonName[] = L"TrayIconsMonitorButton";
const wchar_t kImageName[] = L"TrayIconsMonitorIcon";
const wchar_t kTextName[] = L"TrayIconsMonitorText";

// An icon on a taskbar.
struct ItemView {
    unsigned long long id = 0;  // TrayIcon::order
    unsigned int revision = 0;  // TrayIcon::revision of the rendered image
    // Fills the taskbar's height and takes the mouse input, so that clicks at
    // the edge of the screen work too. The button in it is the visible part.
    wuxc::Grid root{nullptr};
    wuxc::Button button{nullptr};
    wuxc::Image image{nullptr};
    wuxc::TextBlock text{nullptr};
    wuxc::ToolTip tip{nullptr};
    std::wstring tipText;
    bool textSet = false;

    // Event handlers, removed before the element is released.
    winrt::Windows::Foundation::IInspectable pressedHandler{nullptr};
    winrt::Windows::Foundation::IInspectable releasedHandler{nullptr};
    winrt::event_token movedToken, rightTappedToken, contextToken, clickToken;

    // The last press, to tell double clicks.
    UINT pressMsg = 0;
    ULONGLONG pressTime = 0;
    POINT pressPos = {};
    bool pointerClick = false;  // the next Click event is from the mouse
};

struct TaskbarState {
    HWND taskbar = nullptr;
    bool secondary = false;
    UINT retryMs = 0;

    // Null while nothing is shown on this taskbar.
    wuxc::StackPanel panel{nullptr};
    wuxc::Panel host{nullptr};                // what the panel was added to
    wuxc::ColumnDefinition column{nullptr};   // if the host is the tray's grid
    wux::FrameworkElement repeater{nullptr};  // the task buttons, if on the left
    winrt::event_token unloadedToken, layoutToken;
    bool unloaded = false;  // the taskbar has dropped its XAML tree
    bool vertical = false;
    UINT dpi = 0;

    // For the icons on the left: the first task button (usually Start) gets a
    // margin if the icons would overlap it. See MakeRoom.
    wux::FrameworkElement firstButton{nullptr};
    double ownMargin = 0;      // space added to its margin
    double appliedMargin = 0;  // its margin with it
    double lastStart = -1, lastEnd = -1;
    bool makeRoomPosted = false;

    std::vector<std::unique_ptr<ItemView>> items;
};

constexpr UINT kRetryMinMs = 1000;
constexpr UINT kRetryMaxMs = 30000;
constexpr UINT kPruneIntervalMs = 5000;
constexpr UINT kLongTouchMs = 500;
constexpr double kEdgeSpace = 8;      // before the icons on the left
constexpr double kButtonSize = 32;    // of the visible part of an icon
constexpr double kButtonSpace = 2;    // on each side of it
constexpr double kTextSpace = 6;      // between the icon and the text

// Timers of the taskbar windows; the addresses don't clash with Explorer's
// own timer IDs.
char g_retryTimer, g_pruneTimer;
const UINT_PTR kRetryTimerId = (UINT_PTR)&g_retryTimer;
const UINT_PTR kPruneTimerId = (UINT_PTR)&g_pruneTimer;

TaskbarState* GetTaskbarState(HWND taskbar) {
    return (TaskbarState*)GetPropW(taskbar, kStateProp);
}

// Runs XAML code that may fail; exceptions don't leave the mod.
template <typename Function>
bool Guarded(const wchar_t* what, const Function& function) {
    try {
        function();
        return true;
    } catch (...) {
        Wh_Log(L"%s failed: %08X", what, (unsigned)winrt::to_hresult());
        return false;
    }
}

// Sends mouse messages to the app owning an icon.
void ForwardToApp(TaskbarState* state, ItemView* item, UINT msg) {
    HWND target = nullptr;
    UINT uID = 0, callbackMsg = 0, version = 0;
    {
        std::lock_guard<std::mutex> guard(g_lock);
        auto it = std::find_if(
            g_icons.begin(), g_icons.end(),
            [&](const TrayIcon& icon) { return icon.order == item->id; });
        if (it == g_icons.end()) {
            return;
        }
        target = it->hWnd;
        uID = it->uID;
        callbackMsg = it->callbackMsg;
        version = it->version;
    }
    if (!target || !callbackMsg || !IsWindow(target)) {
        return;
    }

    if (msg != WM_MOUSEMOVE) {
        // A click may open the app's window or menu.
        DWORD pid = 0;
        GetWindowThreadProcessId(target, &pid);
        AllowSetForegroundWindow(pid);
    }

    auto send = [&](UINT m) {
        if (version >= NOTIFYICON_VERSION_4) {
            POINT pt;
            GetCursorPos(&pt);
            if (m == NIN_SELECT || m == WM_CONTEXTMENU) {
                // Anchor: the top center of the icon.
                RECT rc;
                GetWindowRect(state->taskbar, &rc);
                auto pos =
                    item->root
                        .TransformToVisual(item->root.XamlRoot().Content())
                        .TransformPoint(
                            {(float)item->root.ActualWidth() / 2, 0});
                double scale = state->dpi / 96.0;
                pt = {rc.left + std::lround(pos.X * scale),
                      rc.top + std::lround(pos.Y * scale)};
            }
            SendNotifyMessageW(target, callbackMsg,
                               MAKEWPARAM((SHORT)pt.x, (SHORT)pt.y),
                               MAKELPARAM(m, uID));
        } else {
            SendNotifyMessageW(target, callbackMsg, uID, m);
        }
    };

    send(msg);
    if (version >= NOTIFYICON_VERSION) {
        if (msg == WM_LBUTTONUP) {
            send(NIN_SELECT);
        } else if (msg == WM_RBUTTONUP) {
            send(WM_CONTEXTMENU);
        }
    }
}

void OnPointerPressed(TaskbarState* state,
                      ItemView* item,
                      const wux::Input::PointerRoutedEventArgs& args) {
    using winrt::Windows::UI::Input::PointerUpdateKind;
    UINT down, doubleClick;
    switch (args.GetCurrentPoint(item->root).Properties().PointerUpdateKind()) {
        case PointerUpdateKind::LeftButtonPressed:
            down = WM_LBUTTONDOWN;
            doubleClick = WM_LBUTTONDBLCLK;
            item->pointerClick = true;
            break;
        case PointerUpdateKind::RightButtonPressed:
            down = WM_RBUTTONDOWN;
            doubleClick = WM_RBUTTONDBLCLK;
            break;
        case PointerUpdateKind::MiddleButtonPressed:
            down = WM_MBUTTONDOWN;
            doubleClick = WM_MBUTTONDBLCLK;
            break;
        default:
            return;
    }

    // Like a window with the CS_DBLCLKS style: the second press is reported
    // as a double click instead of a press.
    ULONGLONG now = GetTickCount64();
    POINT pos;
    GetCursorPos(&pos);
    bool isDouble =
        item->pressMsg == down &&
        now - item->pressTime <= GetDoubleClickTime() &&
        std::abs(pos.x - item->pressPos.x) <= GetSystemMetrics(SM_CXDOUBLECLK) &&
        std::abs(pos.y - item->pressPos.y) <= GetSystemMetrics(SM_CYDOUBLECLK);
    item->pressMsg = isDouble ? 0 : down;
    item->pressTime = now;
    item->pressPos = pos;
    ForwardToApp(state, item, isDouble ? doubleClick : down);
}

void OnPointerReleased(TaskbarState* state,
                       ItemView* item,
                       const wux::Input::PointerRoutedEventArgs& args) {
    using winrt::Windows::Devices::Input::PointerDeviceType;
    using winrt::Windows::UI::Input::PointerUpdateKind;
    auto point = args.GetCurrentPoint(item->root);
    auto pos = point.Position();
    if (pos.X < 0 || pos.Y < 0 || pos.X >= item->root.ActualWidth() ||
        pos.Y >= item->root.ActualHeight()) {
        return;  // released elsewhere, the button had captured the pointer
    }
    switch (point.Properties().PointerUpdateKind()) {
        case PointerUpdateKind::LeftButtonReleased:
            // A long touch is a right click, see RightTapped.
            if (args.Pointer().PointerDeviceType() !=
                    PointerDeviceType::Touch ||
                GetTickCount64() - item->pressTime < kLongTouchMs) {
                ForwardToApp(state, item, WM_LBUTTONUP);
            }
            break;
        case PointerUpdateKind::RightButtonReleased:
            ForwardToApp(state, item, WM_RBUTTONUP);
            break;
        case PointerUpdateKind::MiddleButtonReleased:
            ForwardToApp(state, item, WM_MBUTTONUP);
            break;
        default:
            break;
    }
}

// The subtle look of the tray's own buttons, for both taskbar themes; the
// taskbar's theme picks the dictionary.
wux::ResourceDictionary MakeButtonResources() {
    auto makeTheme = [](BYTE color, BYTE hover, BYTE pressed) {
        wux::ResourceDictionary dictionary;
        auto put = [&](const wchar_t* key, BYTE alpha) {
            dictionary.Insert(winrt::box_value(winrt::hstring(key)),
                              wuxm::SolidColorBrush(winrt::Windows::UI::Color{
                                  alpha, color, color, color}));
        };
        put(L"ButtonBackground", 0);
        put(L"ButtonBackgroundPointerOver", hover);
        put(L"ButtonBackgroundPressed", pressed);
        put(L"ButtonBorderBrush", 0);
        put(L"ButtonBorderBrushPointerOver", 0);
        put(L"ButtonBorderBrushPressed", 0);
        return dictionary;
    };
    wux::ResourceDictionary resources;
    auto themes = resources.ThemeDictionaries();
    themes.Insert(winrt::box_value(L"Light"), makeTheme(0, 0x14, 0x0C));
    themes.Insert(winrt::box_value(L"Dark"), makeTheme(255, 0x1A, 0x12));
    return resources;
}

// Creates the elements of an icon. The settings are applied only here (the
// elements are created again when the settings change), so that styles set by
// other mods aren't overwritten.
std::unique_ptr<ItemView> CreateItem(TaskbarState* state,
                                     const Settings& s,
                                     unsigned long long id) {
    auto view = std::make_unique<ItemView>();
    ItemView* item = view.get();
    item->id = id;

    item->image = wuxc::Image();
    item->image.Name(kImageName);
    item->image.Stretch(wuxm::Stretch::Fill);
    item->image.VerticalAlignment(wux::VerticalAlignment::Center);

    item->text = wuxc::TextBlock();
    item->text.Name(kTextName);
    item->text.FontSize(s.fontSize);
    item->text.Opacity(s.textOpacity / 100.0);
    item->text.MaxWidth(s.maxTextWidth);
    item->text.TextWrapping(wux::TextWrapping::NoWrap);
    item->text.TextTrimming(wux::TextTrimming::CharacterEllipsis);
    item->text.VerticalAlignment(wux::VerticalAlignment::Center);
    if (!s.textColorAuto) {
        // Otherwise the text has the button's color, which follows the theme.
        item->text.Foreground(wuxm::SolidColorBrush(winrt::Windows::UI::Color{
            255, GetRValue(s.textColor), GetGValue(s.textColor),
            GetBValue(s.textColor)}));
    }

    wuxc::StackPanel content;
    content.Orientation(wuxc::Orientation::Horizontal);
    // Not StackPanel.Spacing, which also counts a hidden text.
    if (s.showIcon && s.showText) {
        item->text.Margin(s.textLeft ? wux::Thickness{0, 0, kTextSpace, 0}
                                     : wux::Thickness{kTextSpace, 0, 0, 0});
    }
    if (s.textLeft) {
        content.Children().Append(item->text);
        content.Children().Append(item->image);
    } else {
        content.Children().Append(item->image);
        content.Children().Append(item->text);
    }

    // The setting is the space around the icon, up to the next one.
    double padding = std::max(0.0, s.padding - kButtonSpace);
    item->button = wuxc::Button();
    item->button.Name(kButtonName);
    item->button.IsTabStop(false);
    item->button.AllowFocusOnInteraction(false);
    item->button.BorderThickness({0, 0, 0, 0});
    item->button.CornerRadius({4, 4, 4, 4});
    if (state->vertical) {
        item->button.MinWidth(kButtonSize);
        item->button.MinHeight(0);
        item->button.Padding({0, padding, 0, padding});
        item->button.Margin({0, kButtonSpace, 0, kButtonSpace});
    } else {
        item->button.MinWidth(0);
        item->button.MinHeight(kButtonSize);
        item->button.Padding({padding, 0, padding, 0});
        item->button.Margin({kButtonSpace, 0, kButtonSpace, 0});
    }
    item->button.HorizontalAlignment(wux::HorizontalAlignment::Center);
    item->button.VerticalAlignment(wux::VerticalAlignment::Center);
    item->button.HorizontalContentAlignment(wux::HorizontalAlignment::Center);
    item->button.VerticalContentAlignment(wux::VerticalAlignment::Center);
    item->button.Content(content);

    item->root = wuxc::Grid();
    item->root.Name(kItemName);
    item->root.Background(
        wuxm::SolidColorBrush(winrt::Windows::UI::Color{0, 0, 0, 0}));
    item->root.Children().Append(item->button);

    item->tip = wuxc::ToolTip();
    item->tip.Placement(wuxc::Primitives::PlacementMode::Top);

    // The button marks some of these events as handled; get them anyway.
    item->pressedHandler = winrt::box_value(wux::Input::PointerEventHandler(
        [state, item](const auto&,
                      const wux::Input::PointerRoutedEventArgs& args) {
            Guarded(L"PointerPressed",
                    [&] { OnPointerPressed(state, item, args); });
        }));
    item->releasedHandler = winrt::box_value(wux::Input::PointerEventHandler(
        [state, item](const auto&,
                      const wux::Input::PointerRoutedEventArgs& args) {
            Guarded(L"PointerReleased",
                    [&] { OnPointerReleased(state, item, args); });
        }));
    item->root.AddHandler(wux::UIElement::PointerPressedEvent(),
                          item->pressedHandler, true);
    item->root.AddHandler(wux::UIElement::PointerReleasedEvent(),
                          item->releasedHandler, true);
    item->movedToken =
        item->root.PointerMoved([state, item](const auto&, const auto&) {
            Guarded(L"PointerMoved",
                    [&] { ForwardToApp(state, item, WM_MOUSEMOVE); });
        });
    item->rightTappedToken = item->root.RightTapped(
        [state, item](const auto&,
                      const wux::Input::RightTappedRoutedEventArgs& args) {
            Guarded(L"RightTapped", [&] {
                args.Handled(true);  // instead of the taskbar's own menu
                if (args.PointerDeviceType() ==
                    winrt::Windows::Devices::Input::PointerDeviceType::Touch) {
                    ForwardToApp(state, item, WM_RBUTTONDOWN);
                    ForwardToApp(state, item, WM_RBUTTONUP);
                }
            });
        });
    item->contextToken = item->root.ContextRequested(
        [](const auto&, const wux::Input::ContextRequestedEventArgs& args) {
            Guarded(L"ContextRequested", [&] { args.Handled(true); });
        });
    item->clickToken =
        item->button.Click([state, item](const auto&, const auto&) {
            // Mouse clicks are forwarded by the handlers above. This is for
            // accessibility tools, which invoke the button.
            if (std::exchange(item->pointerClick, false)) {
                return;
            }
            Guarded(L"Click", [&] {
                ForwardToApp(state, item, WM_LBUTTONDOWN);
                ForwardToApp(state, item, WM_LBUTTONUP);
            });
        });
    return view;
}

void DestroyItem(ItemView* item) {
    Guarded(L"Removing the handlers", [&] {
        item->root.RemoveHandler(wux::UIElement::PointerPressedEvent(),
                                 item->pressedHandler);
        item->root.RemoveHandler(wux::UIElement::PointerReleasedEvent(),
                                 item->releasedHandler);
        item->root.PointerMoved(item->movedToken);
        item->root.RightTapped(item->rightTappedToken);
        item->root.ContextRequested(item->contextToken);
        item->button.Click(item->clickToken);
    });
    Guarded(L"Removing the tooltip", [&] {
        item->tip.IsOpen(false);
        wuxc::ToolTipService::SetToolTip(item->root, nullptr);
    });
}

// Position of an element in its parent, along the taskbar.
double GetStart(const TaskbarState* state, const wux::UIElement& element) {
    auto offset = element.ActualOffset();
    return state->vertical ? offset.y : offset.x;
}

// The task button closest to the start of the taskbar.
wux::FrameworkElement FindFirstButton(const TaskbarState* state) {
    wux::FrameworkElement first{nullptr};
    double firstStart = 0;
    int count = wuxm::VisualTreeHelper::GetChildrenCount(state->repeater);
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(state->repeater, i)
                         .try_as<wux::FrameworkElement>();
        if (!child || child.Visibility() != wux::Visibility::Visible ||
            child.ActualWidth() <= 0 || child.ActualHeight() <= 0) {
            continue;
        }
        double start = GetStart(state, child);
        // Unused buttons are kept far outside.
        if (start > -1000 && (!first || start < firstStart)) {
            first = child;
            firstStart = start;
        }
    }
    return first;
}

// Sets the space added to the first button's margin.
void SetOwnMargin(TaskbarState* state, double size) {
    if (!state->firstButton) {
        return;
    }
    auto margin = state->firstButton.Margin();
    double& side = state->vertical ? margin.Top : margin.Left;
    if (state->ownMargin != 0 &&
        std::abs(side - state->appliedMargin) >= 0.01) {
        state->ownMargin = 0;  // something else has replaced the margin
    }
    if (std::abs(size - state->ownMargin) < 0.01) {
        return;
    }
    side += size - state->ownMargin;
    state->ownMargin = size;
    state->appliedMargin = side;
    state->firstButton.Margin(margin);
}

// Moves the task buttons if the icons on the left would overlap them. With
// centered buttons there's usually enough space, and nothing is moved.
//
// The margin is set on the first button and not on the whole row: in newer
// versions of Windows 11 the system tray is a part of the row, and it's drawn
// in the wrong place if the row has a margin.
void MakeRoom(TaskbarState* state) {
    if (!state->repeater) {
        return;
    }
    auto first = FindFirstButton(state);
    if (first != state->firstButton) {
        SetOwnMargin(state, 0);
        state->firstButton = first;
        state->ownMargin = 0;
    }
    if (!first) {
        return;
    }
    double size = state->vertical ? state->panel.ActualHeight()
                                  : state->panel.ActualWidth();
    double end = size > 0 ? GetStart(state, state->panel) + size : 0;

    // Where the button would be without the added space. Centered buttons move
    // by half of it, so this is the least it can be.
    double start = GetStart(state, first) - state->ownMargin / 2;
    // Once there's a margin, it's kept until there's clearly enough space.
    bool overlaps = start < end + (state->ownMargin > 0 ? 8 : 0);
    SetOwnMargin(state, overlaps ? std::max(0.0, end) : 0);
}

// Called after each layout pass of the taskbar; has to be quick.
void OnLayoutUpdated(TaskbarState* state) {
    if (state->makeRoomPosted) {
        return;
    }
    auto first = FindFirstButton(state);
    double start = first ? GetStart(state, first) : -1;
    double end = GetStart(state, state->panel) +
                 (state->vertical ? state->panel.ActualHeight()
                                  : state->panel.ActualWidth());
    if (first == state->firstButton && start == state->lastStart &&
        end == state->lastEnd) {
        return;
    }
    state->lastStart = start;
    state->lastEnd = end;
    // Not from here: changing the layout in this event can make a loop.
    state->makeRoomPosted = PostMessageW(state->taskbar, g_msgMakeRoom, 0, 0);
}

// Takes the icons out of a taskbar and restores its layout.
void RemovePanel(TaskbarState* state) {
    for (auto& item : state->items) {
        DestroyItem(item.get());
    }
    if (state->panel) {
        Guarded(L"Removing the panel's handlers", [&] {
            state->panel.Unloaded(state->unloadedToken);
            if (state->repeater) {
                state->repeater.LayoutUpdated(state->layoutToken);
            }
        });
        Guarded(L"Restoring the task buttons",
                [&] { SetOwnMargin(state, 0); });
        Guarded(L"Removing the panel", [&] {
            uint32_t index = 0;
            if (state->host.Children().IndexOf(state->panel, index)) {
                state->host.Children().RemoveAt(index);
            }
            state->panel.Children().Clear();
            auto grid = state->host.try_as<wuxc::Grid>();
            if (grid && state->column &&
                grid.ColumnDefinitions().IndexOf(state->column, index)) {
                grid.ColumnDefinitions().RemoveAt(index);
                for (const auto& child : grid.Children()) {
                    auto element = child.try_as<wux::FrameworkElement>();
                    if (element &&
                        wuxc::Grid::GetColumn(element) > (int)index) {
                        wuxc::Grid::SetColumn(
                            element, wuxc::Grid::GetColumn(element) - 1);
                    }
                }
            }
        });
    }
    state->items.clear();
    state->panel = nullptr;
    state->host = nullptr;
    state->column = nullptr;
    state->repeater = nullptr;
    state->firstButton = nullptr;
    state->ownMargin = 0;
    state->lastStart = state->lastEnd = -1;
    state->makeRoomPosted = false;
    state->unloaded = false;
}

// The element of the notification area with this name or around it, or null.
wux::FrameworkElement FindTrayChild(const wuxc::Panel& tray,
                                    std::wstring_view name) {
    wux::DependencyObject element = FindByName(tray, name);
    while (element) {
        auto parent = wuxm::VisualTreeHelper::GetParent(element);
        if (parent == tray) {
            break;
        }
        element = parent;
    }
    return element.try_as<wux::FrameworkElement>();
}

// Where to add the panel in the notification area: before or after which of
// its elements (null: at the start).
wux::FrameworkElement FindTrayAnchor(const TaskbarState* state,
                                     const wuxc::Panel& tray,
                                     Position position,
                                     bool& after) {
    after = position == Position::AfterTray || position == Position::AfterClock;
    if (position == Position::BeforeTray) {
        return FindTrayChild(tray, L"NotifyIconStack");
    }
    if (position == Position::AfterTray) {
        // Next to the hidden icons button on newer versions of Windows 11, in
        // one element with it on older ones.
        auto icons = FindTrayChild(tray, L"NotificationAreaIcons");
        return icons ? icons : FindTrayChild(tray, L"NotifyIconStack");
    }
    if (state->secondary) {
        // Some versions of Windows 11 have another clock here.
        auto clock = FindTrayChild(tray, L"SecondaryClockStack");
        if (clock && clock.ActualWidth() > 0 &&
            clock.Visibility() == wux::Visibility::Visible) {
            return clock;
        }
    }
    return FindTrayChild(tray, L"NotificationCenterButton");
}

// Adds the panel to the taskbar: in the notification area, or at the start of
// the taskbar, before the task buttons. Returns false if the taskbar's XAML
// isn't ready.
bool AddPanel(TaskbarState* state, const Settings& s) {
    auto root = GetTaskbarRoot(state->taskbar, state->secondary);
    if (!root) {
        return false;
    }

    wuxc::Panel host{nullptr};
    wux::FrameworkElement repeater{nullptr};
    wux::FrameworkElement anchor{nullptr};
    bool inTray = s.position != Position::Left;
    bool after = false;
    if (inTray) {
        // A grid on older versions of Windows 11, a stack panel on newer ones.
        auto tray = FindByName(root, L"SystemTrayFrameGrid");
        if (!tray) {
            return false;
        }
        auto grid = tray.try_as<wuxc::Grid>();
        if (grid ? grid.ColumnDefinitions().Size() == 0
                 : !tray.try_as<wuxc::StackPanel>()) {
            return false;
        }
        host = tray.as<wuxc::Panel>();
        anchor = FindTrayAnchor(state, host, s.position, after);
        if (!anchor && s.position != Position::BeforeTray) {
            return false;
        }
    } else {
        // The root itself on newer versions of Windows 11, under it on older
        // ones.
        auto isFrame = [](const wux::FrameworkElement& element) {
            return winrt::get_class_name(element) == L"Taskbar.TaskbarFrame";
        };
        auto frame = isFrame(root) ? root : FindDescendant(root, isFrame);
        auto grid = frame ? FindByName(frame, L"RootGrid", 2) : nullptr;
        repeater = grid ? FindByName(grid, L"TaskbarFrameRepeater") : nullptr;
        if (!repeater || !grid.try_as<wuxc::Grid>()) {
            return false;
        }
        host = grid.as<wuxc::Panel>();
    }

    wuxc::StackPanel panel;
    panel.Name(kPanelName);
    panel.Resources(MakeButtonResources());
    panel.Orientation(state->vertical ? wuxc::Orientation::Vertical
                                      : wuxc::Orientation::Horizontal);
    // Above the elements it may be moved over by the offset.
    wuxc::Canvas::SetZIndex(panel, 1);
    if (inTray) {
        wuxm::TranslateTransform transform;
        (state->vertical ? transform.Y(s.offset) : transform.X(s.offset));
        panel.RenderTransform(transform);
    } else {
        double start = kEdgeSpace + s.offset;
        panel.Margin(state->vertical ? wux::Thickness{0, start, 0, 0}
                                     : wux::Thickness{start, 0, 0, 0});
    }
    panel.HorizontalAlignment(state->vertical
                                  ? wux::HorizontalAlignment::Stretch
                                  : wux::HorizontalAlignment::Left);
    panel.VerticalAlignment(state->vertical ? wux::VerticalAlignment::Top
                                            : wux::VerticalAlignment::Stretch);

    // From here on, RemovePanel undoes what was done.
    state->panel = panel;
    state->host = host;
    state->repeater = repeater;
    state->unloadedToken = panel.Unloaded([state](const auto&, const auto&) {
        // Explorer can create the taskbar's XAML again.
        state->unloaded = true;
        PostMessageW(state->taskbar, g_msgRefresh, 0, 0);
    });
    if (repeater) {
        state->layoutToken =
            repeater.LayoutUpdated([state](const auto&, const auto&) {
                Guarded(L"LayoutUpdated", [&] { OnLayoutUpdated(state); });
            });
    }

    auto grid = host.try_as<wuxc::Grid>();
    if (!grid) {
        uint32_t index = 0;
        if (anchor && host.Children().IndexOf(anchor, index) && after) {
            index++;
        }
        host.Children().InsertAt(index, panel);
        return true;
    }
    if (inTray) {
        int column = anchor ? wuxc::Grid::GetColumn(anchor) + after : 0;
        column = std::min(column, (int)grid.ColumnDefinitions().Size());
        state->column = wuxc::ColumnDefinition();
        state->column.Width({1, wux::GridUnitType::Auto});
        grid.ColumnDefinitions().InsertAt(column, state->column);
        for (const auto& child : grid.Children()) {
            auto element = child.try_as<wux::FrameworkElement>();
            if (element && wuxc::Grid::GetColumn(element) >= column) {
                wuxc::Grid::SetColumn(element,
                                      wuxc::Grid::GetColumn(element) + 1);
            }
        }
        wuxc::Grid::SetColumn(panel, column);
    } else {
        wuxc::Grid::SetColumnSpan(
            panel, std::max(1, (int)grid.ColumnDefinitions().Size()));
    }
    wuxc::Grid::SetRowSpan(panel,
                           std::max(1, (int)grid.RowDefinitions().Size()));
    grid.Children().Append(panel);
    return true;
}

void UpdateItemImage(TaskbarState* state, ItemView* item, HICON icon,
                     const Settings& s) {
    SIZE size = {};
    if (s.iconSize <= 0) {
        size = GetIconSize(icon);
    }
    if (size.cx <= 0 || size.cy <= 0) {
        int side = MulDiv(s.iconSize > 0 ? s.iconSize : 16, state->dpi, 96);
        size = {side, side};
    }
    std::vector<DWORD> pixels = RenderIcon(icon, size.cx, size.cy);
    wuxm::Imaging::WriteableBitmap bitmap(size.cx, size.cy);
    auto buffer = bitmap.PixelBuffer();
    memcpy(buffer.data(), pixels.data(),
           std::min<size_t>(buffer.Capacity(), pixels.size() * sizeof(DWORD)));
    bitmap.Invalidate();
    // One bitmap pixel per screen pixel.
    item->image.Width(size.cx * 96.0 / state->dpi);
    item->image.Height(size.cy * 96.0 / state->dpi);
    item->image.Source(bitmap);
}

void UpdateItemText(TaskbarState* state, ItemView* item,
                    const std::wstring& tip, const Settings& s) {
    if (item->textSet && tip == item->tipText) {
        return;
    }
    item->textSet = true;
    item->tipText = tip;

    // There's no room for text on a vertical taskbar.
    std::wstring text = s.showText && !state->vertical
                            ? GetShownText(tip, s.removeTexts)
                            : std::wstring();
    item->text.Text(text);
    item->text.Visibility(text.empty() ? wux::Visibility::Collapsed
                                       : wux::Visibility::Visible);
    // With "Text only", an icon without text is shown as an icon.
    item->image.Visibility(s.showIcon || text.empty()
                               ? wux::Visibility::Visible
                               : wux::Visibility::Collapsed);

    wux::Automation::AutomationProperties::SetName(item->button, tip);
    if (tip.empty()) {
        item->tip.IsOpen(false);
        wuxc::ToolTipService::SetToolTip(item->root, nullptr);
    } else {
        item->tip.Content(winrt::box_value(winrt::hstring(tip)));
        wuxc::ToolTipService::SetToolTip(item->root, item->tip);
    }
}

struct ShownIcon {
    unsigned long long id = 0;
    unsigned int revision = 0;
    std::wstring tip;
    HICON hIcon = nullptr;  // a copy, only if the image has to be rendered

    ShownIcon() = default;
    ShownIcon(ShownIcon&& other) noexcept
        : id(other.id),
          revision(other.revision),
          tip(std::move(other.tip)),
          hIcon(std::exchange(other.hIcon, nullptr)) {}
    ShownIcon& operator=(ShownIcon&&) = delete;
    ~ShownIcon() {
        if (hIcon) {
            DestroyIcon(hIcon);
        }
    }
};

ItemView* FindItem(TaskbarState* state, unsigned long long id) {
    for (auto& item : state->items) {
        if (item->id == id) {
            return item.get();
        }
    }
    return nullptr;
}

// Brings the icons on a taskbar up to date.
void UpdateTaskbar(TaskbarState* state) {
    HWND taskbar = state->taskbar;
    RECT rc = {};
    GetClientRect(taskbar, &rc);
    bool vertical = rc.bottom - rc.top > rc.right - rc.left;
    UINT dpi = GetDpiForWindow(taskbar);
    if (!dpi) {
        dpi = 96;
    }
    if (state->panel && (state->unloaded || state->vertical != vertical ||
                         state->dpi != dpi)) {
        RemovePanel(state);
    }
    state->vertical = vertical;
    state->dpi = dpi;

    Settings s;
    std::vector<ShownIcon> icons;
    int monitor = GetMonitorNumber(taskbar);
    {
        std::lock_guard<std::mutex> guard(g_lock);
        s = g_settings;
        if (s.monitors.empty() ||
            std::find(s.monitors.begin(), s.monitors.end(), monitor) !=
                s.monitors.end()) {
            for (const TrayIcon* icon : GetShownIcons()) {
                ShownIcon shown;
                shown.id = icon->order;
                shown.revision = icon->revision;
                shown.tip = icon->tip;
                ItemView* item = FindItem(state, icon->order);
                if (!item || item->revision != icon->revision) {
                    shown.hIcon = CopyIcon(icon->hIcon);
                }
                icons.push_back(std::move(shown));
            }
        }
    }

    KillTimer(taskbar, kRetryTimerId);
    if (icons.empty()) {
        RemovePanel(state);
        return;
    }
    if (!state->panel && !AddPanel(state, s)) {
        Wh_Log(L"The taskbar's XAML isn't ready or isn't supported");
        state->retryMs =
            std::clamp(state->retryMs * 2, kRetryMinMs, kRetryMaxMs);
        SetTimer(taskbar, kRetryTimerId, state->retryMs, nullptr);
        return;
    }

    bool sameIcons = std::equal(
        icons.begin(), icons.end(), state->items.begin(), state->items.end(),
        [](const ShownIcon& icon, const std::unique_ptr<ItemView>& item) {
            return icon.id == item->id;
        });
    if (!sameIcons) {
        // Remove the icons that are gone.
        auto isShown = [&](const std::unique_ptr<ItemView>& item) {
            return std::any_of(
                icons.begin(), icons.end(),
                [&](const ShownIcon& icon) { return icon.id == item->id; });
        };
        auto gone = std::stable_partition(state->items.begin(),
                                          state->items.end(), isShown);
        for (auto it = gone; it != state->items.end(); ++it) {
            DestroyItem(it->get());
        }
        state->items.erase(gone, state->items.end());

        // Add the new ones, then put all in order.
        for (const ShownIcon& icon : icons) {
            if (!FindItem(state, icon.id)) {
                state->items.push_back(CreateItem(state, s, icon.id));
            }
        }
        auto position = [&](const std::unique_ptr<ItemView>& item) {
            return std::find_if(icons.begin(), icons.end(),
                                [&](const ShownIcon& icon) {
                                    return icon.id == item->id;
                                }) -
                   icons.begin();
        };
        std::sort(state->items.begin(), state->items.end(),
                  [&](const auto& a, const auto& b) {
                      return position(a) < position(b);
                  });
        std::vector<wux::UIElement> elements;
        for (auto& item : state->items) {
            elements.push_back(item->root);
        }
        state->panel.Children().ReplaceAll(elements);
    }

    for (size_t i = 0; i < icons.size(); i++) {
        ItemView* item = state->items[i].get();
        if (icons[i].hIcon) {
            UpdateItemImage(state, item, icons[i].hIcon, s);
            item->revision = icons[i].revision;
        }
        UpdateItemText(state, item, icons[i].tip, s);
    }
    state->retryMs = 0;
}

void UpdateTaskbarOrRetry(TaskbarState* state) {
    if (!Guarded(L"Updating the icons", [&] { UpdateTaskbar(state); })) {
        // Start over later.
        RemovePanel(state);
        state->retryMs =
            std::clamp(state->retryMs * 2, kRetryMinMs, kRetryMaxMs);
        SetTimer(state->taskbar, kRetryTimerId, state->retryMs, nullptr);
    }
}

void PruneDeadIcons();
bool IsOwnWindowOfClass(HWND hWnd, const wchar_t* className);

void DestroyTaskbarState(HWND hWnd) {
    if (auto* state = (TaskbarState*)RemovePropW(hWnd, kStateProp)) {
        KillTimer(hWnd, kRetryTimerId);
        KillTimer(hWnd, kPruneTimerId);
        RemovePanel(state);
        delete state;
    }
}

// Adds, removes and updates the icons of a taskbar (main or secondary);
// called from their subclass procedures.
LRESULT HandleTaskbarMessage(HWND hWnd, UINT uMsg, WPARAM wParam,
                             LPARAM lParam) {
    if (uMsg == g_msgCreate) {
        if (!g_unloading && !GetTaskbarState(hWnd)) {
            auto* state = new TaskbarState();
            state->taskbar = hWnd;
            state->secondary =
                IsOwnWindowOfClass(hWnd, L"Shell_SecondaryTrayWnd");
            if (!SetPropW(hWnd, kStateProp, state)) {
                delete state;
                return 0;
            }
            // Removes the icons of apps that ended without removing them.
            // One timer is enough: only the main taskbar runs it.
            if (!state->secondary) {
                SetTimer(hWnd, kPruneTimerId, kPruneIntervalMs, nullptr);
            }
            UpdateTaskbarOrRetry(state);
        }
        return 0;
    }
    if (uMsg == g_msgDestroy) {
        DestroyTaskbarState(hWnd);
        return 0;
    }
    if (uMsg == g_msgRefresh) {
        if (auto* state = GetTaskbarState(hWnd)) {
            if (wParam) {
                RemovePanel(state);  // created again with the new settings
            }
            UpdateTaskbarOrRetry(state);
        }
        return 0;
    }
    if (uMsg == g_msgMakeRoom) {
        auto* state = GetTaskbarState(hWnd);
        if (state && state->panel) {
            state->makeRoomPosted = false;
            Guarded(L"Making room for the icons", [&] { MakeRoom(state); });
        }
        return 0;
    }
    if (uMsg == WM_TIMER && wParam == kRetryTimerId) {
        KillTimer(hWnd, kRetryTimerId);
        if (auto* state = GetTaskbarState(hWnd)) {
            UpdateTaskbarOrRetry(state);
        }
        return 0;
    }
    if (uMsg == WM_TIMER && wParam == kPruneTimerId) {
        PruneDeadIcons();
        return 0;
    }
    if (uMsg == WM_DESTROY) {
        DestroyTaskbarState(hWnd);  // while the XAML is still there
    }
    LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
    if ((uMsg == WM_SIZE || uMsg == WM_DPICHANGED ||
         uMsg == WM_DISPLAYCHANGE) &&
        GetTaskbarState(hWnd)) {
        PostMessageW(hWnd, g_msgRefresh, 0, 0);
    }
    return result;
}

LRESULT CALLBACK SecondaryTaskbarSubclassProc(HWND hWnd,
                                              UINT uMsg,
                                              WPARAM wParam,
                                              LPARAM lParam,
                                              DWORD_PTR dwRefData) {
    return HandleTaskbarMessage(hWnd, uMsg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Taskbar windows: found at load, then caught as they are created
// ---------------------------------------------------------------------------

// Asks the apps of an app list to add their tray icons again, so icons added
// before the mod loaded (or before the app was listed) are picked up.
void RequestIconsFromApps(const std::vector<std::wstring>& apps) {
    if (apps.empty()) {
        return;
    }
    std::vector<HWND> windows;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            ((std::vector<HWND>*)lParam)->push_back(hWnd);
            return TRUE;
        },
        (LPARAM)&windows);
    HWND msgWnd = nullptr;
    while ((msgWnd = FindWindowExW(HWND_MESSAGE, msgWnd, nullptr, nullptr))) {
        windows.push_back(msgWnd);
    }

    DWORD selfPid = GetCurrentProcessId();
    std::vector<std::pair<DWORD, bool>> pidCache;
    for (HWND hWnd : windows) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hWnd, &pid);
        if (!pid || pid == selfPid) {
            continue;
        }
        auto cached = std::find_if(pidCache.begin(), pidCache.end(),
                                   [&](auto& p) { return p.first == pid; });
        bool listed;
        if (cached != pidCache.end()) {
            listed = cached->second;
        } else {
            listed = MatchAppIn(apps, GetWindowExePath(hWnd)) >= 0;
            pidCache.push_back({pid, listed});
        }
        if (listed) {
            PostMessageW(hWnd, g_msgTaskbarCreated, 0, 0);
        }
    }
}

void PruneDeadIcons() {
    bool changed = false;
    {
        std::lock_guard<std::mutex> guard(g_lock);
        for (auto it = g_icons.begin(); it != g_icons.end();) {
            if (!IsWindow(it->hWnd)) {
                changed |= MatchApp(it->exePath) >= 0;
                if (it->hIcon) {
                    DestroyIcon(it->hIcon);
                }
                it = g_icons.erase(it);
            } else {
                ++it;
            }
        }
    }
    if (changed) {
        PostRefresh();
    }
}

bool IsOwnWindowOfClass(HWND hWnd, const wchar_t* className) {
    WCHAR name[64];
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    return pid == GetCurrentProcessId() &&
           GetClassNameW(hWnd, name, ARRAYSIZE(name)) &&
           _wcsicmp(name, className) == 0;
}

// Subclasses the main taskbar, to read the tray messages and show the
// icons. Returns true if it was newly subclassed.
//
// The lock isn't held while subclassing: from another thread,
// SetWindowSubclassFromAnyThread waits for the taskbar thread, which may be
// waiting for the lock in the CreateWindowExW hook.
bool AttachTray(HWND tray) {
    {
        std::lock_guard<std::mutex> guard(g_taskbarsLock);
        if (g_unloading || tray == g_trayWnd) {
            return false;
        }
        g_trayWnd = tray;  // subclassed below, outside the lock
    }
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(
            tray, TrayWndSubclassProc, 0)) {
        Wh_Log(L"Subclassing Shell_TrayWnd failed");
        std::lock_guard<std::mutex> guard(g_taskbarsLock);
        if (g_trayWnd == tray) {
            g_trayWnd = nullptr;
        }
        return false;
    }
    PostMessageW(tray, g_msgCreate, 0, 0);
    return true;
}

// Subclasses a secondary taskbar, to show the icons. Like AttachTray, the list
// is updated under the lock and the subclass is set outside it.
void AttachSecondaryTaskbar(HWND taskbar) {
    {
        std::lock_guard<std::mutex> guard(g_taskbarsLock);
        if (g_unloading) {
            return;
        }
        g_secondaryTaskbars.erase(
            std::remove_if(g_secondaryTaskbars.begin(),
                           g_secondaryTaskbars.end(),
                           [](HWND h) { return !IsWindow(h); }),
            g_secondaryTaskbars.end());
        if (std::find(g_secondaryTaskbars.begin(), g_secondaryTaskbars.end(),
                      taskbar) != g_secondaryTaskbars.end()) {
            return;
        }
        g_secondaryTaskbars.push_back(taskbar);
    }
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(
            taskbar, SecondaryTaskbarSubclassProc, 0)) {
        Wh_Log(L"Subclassing Shell_SecondaryTrayWnd failed");
        std::lock_guard<std::mutex> guard(g_taskbarsLock);
        g_secondaryTaskbars.erase(
            std::remove(g_secondaryTaskbars.begin(), g_secondaryTaskbars.end(),
                        taskbar),
            g_secondaryTaskbars.end());
        return;
    }
    // Handled on the taskbar's own thread, once it's done with creation.
    PostMessageW(taskbar, g_msgCreate, 0, 0);
}

void HandleCreatedWindow(HWND hWnd) {
    // Child windows are skipped by the hooks.
    if (!hWnd || g_unloading) {
        return;
    }
    if (IsOwnWindowOfClass(hWnd, L"Shell_TrayWnd")) {
        // Created before any app adds its icons: nothing to ask for.
        AttachTray(hWnd);
    } else if (IsOwnWindowOfClass(hWnd, L"Shell_SecondaryTrayWnd")) {
        AttachSecondaryTaskbar(hWnd);
    }
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle,
                                 LPCWSTR lpClassName,
                                 LPCWSTR lpWindowName,
                                 DWORD dwStyle,
                                 int X,
                                 int Y,
                                 int nWidth,
                                 int nHeight,
                                 HWND hWndParent,
                                 HMENU hMenu,
                                 HINSTANCE hInstance,
                                 LPVOID lpParam) {
    HWND hWnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                         dwStyle, X, Y, nWidth, nHeight,
                                         hWndParent, hMenu, hInstance, lpParam);
    if (!(dwStyle & WS_CHILD)) {
        HandleCreatedWindow(hWnd);
    }
    return hWnd;
}

// Undocumented, used by Explorer for some shell windows.
using CreateWindowInBand_t = HWND(WINAPI*)(DWORD dwExStyle,
                                           LPCWSTR lpClassName,
                                           LPCWSTR lpWindowName,
                                           DWORD dwStyle,
                                           int X,
                                           int Y,
                                           int nWidth,
                                           int nHeight,
                                           HWND hWndParent,
                                           HMENU hMenu,
                                           HINSTANCE hInstance,
                                           LPVOID lpParam,
                                           DWORD dwBand);
CreateWindowInBand_t CreateWindowInBand_Original;
HWND WINAPI CreateWindowInBand_Hook(DWORD dwExStyle,
                                    LPCWSTR lpClassName,
                                    LPCWSTR lpWindowName,
                                    DWORD dwStyle,
                                    int X,
                                    int Y,
                                    int nWidth,
                                    int nHeight,
                                    HWND hWndParent,
                                    HMENU hMenu,
                                    HINSTANCE hInstance,
                                    LPVOID lpParam,
                                    DWORD dwBand) {
    HWND hWnd = CreateWindowInBand_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand);
    if (!(dwStyle & WS_CHILD)) {
        HandleCreatedWindow(hWnd);
    }
    return hWnd;
}

// ---------------------------------------------------------------------------
// Settings and mod lifecycle
// ---------------------------------------------------------------------------

void LoadSettings() {
    using WindhawkUtils::StringSetting;
    Settings settings;
    for (int i = 0; i < 1000; i++) {
        std::wstring value = StringSetting::make(L"apps[%d]", i).get();
        // Trim spaces and quotes.
        size_t start = value.find_first_not_of(L" \t\"");
        size_t end = value.find_last_not_of(L" \t\"");
        if (start == std::wstring::npos) {
            if (i == 0) {
                continue;  // the default empty entry
            }
            break;
        }
        value = value.substr(start, end - start + 1);
        WCHAR expanded[MAX_PATH * 2];
        if (ExpandEnvironmentStringsW(value.c_str(), expanded,
                                      ARRAYSIZE(expanded))) {
            value = expanded;
        }
        std::replace(value.begin(), value.end(), L'/', L'\\');
        settings.apps.push_back(ToLower(value));
    }

    // Monitor numbers: any non-digit separates them ("1, 2", "1 2", "1;2").
    StringSetting monitors = StringSetting::make(L"monitors");
    for (const wchar_t* p = monitors.get(); *p;) {
        if (iswdigit(*p)) {
            int number = 0;
            while (iswdigit(*p)) {
                number = std::min(number * 10 + (*p++ - L'0'), 1000);
            }
            if (number > 0) {
                settings.monitors.push_back(number);
            }
        } else {
            p++;
        }
    }

    std::wstring position = StringSetting::make(L"position").get();
    settings.position = position == L"right"         ? Position::BeforeTray
                        : position == L"afterTray"   ? Position::AfterTray
                        : position == L"beforeClock" ? Position::BeforeClock
                        : position == L"afterClock"  ? Position::AfterClock
                                                     : Position::Left;
    settings.offset =
        std::clamp(Wh_GetIntSetting(L"positionOffset"), -5000, 5000);
    int iconSize = Wh_GetIntSetting(L"customIconSize");
    settings.iconSize = iconSize <= 0 ? 0 : std::clamp(iconSize, 8, 64);
    settings.padding = std::clamp(Wh_GetIntSetting(L"padding"), 0, 32);

    std::wstring layout = StringSetting::make(L"layout").get();
    settings.showText = layout != L"iconOnly";
    settings.textLeft = layout == L"iconTextLeft";
    settings.showIcon = layout != L"textOnly";

    // A hex color, or anything else (e.g. "auto") for the automatic color.
    std::wstring hex = StringSetting::make(L"textColor").get();
    hex.erase(std::remove_if(hex.begin(), hex.end(),
                             [](wchar_t c) { return c == L'#' || c == L' '; }),
              hex.end());
    if (hex.size() == 3) {  // #RGB
        hex = {hex[0], hex[0], hex[1], hex[1], hex[2], hex[2]};
    }
    if (hex.size() == 6 &&
        hex.find_first_not_of(L"0123456789abcdefABCDEF") == std::wstring::npos) {
        unsigned long rgb = wcstoul(hex.c_str(), nullptr, 16);
        settings.textColorAuto = false;
        settings.textColor =
            RGB((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
    }
    settings.textOpacity = std::clamp(Wh_GetIntSetting(L"textOpacity"), 0, 100);
    settings.fontSize = std::clamp(Wh_GetIntSetting(L"fontSize"), 6, 48);

    std::wstring remove = StringSetting::make(L"removeText").get();
    for (size_t start = 0; start <= remove.size();) {
        size_t sep = remove.find(L';', start);
        if (sep == std::wstring::npos) {
            sep = remove.size();
        }
        std::wstring part = remove.substr(start, sep - start);
        if (part.find_first_not_of(L" \t") != std::wstring::npos) {
            settings.removeTexts.push_back(part);
        }
        start = sep + 1;
    }

    settings.maxTextWidth =
        std::clamp(Wh_GetIntSetting(L"maxTextWidth"), 16, 2000);

    std::lock_guard<std::mutex> guard(g_lock);
    g_settings = std::move(settings);
}

BOOL Wh_ModInit() {
    Wh_Log(L">");
    if (!LoadTaskbarSymbols()) {
        return FALSE;
    }
    g_msgCreate = RegisterWindowMessageW(L"WhTrayIconsMonitor_Create");
    g_msgDestroy = RegisterWindowMessageW(L"WhTrayIconsMonitor_Destroy");
    g_msgRefresh = RegisterWindowMessageW(L"WhTrayIconsMonitor_Refresh");
    g_msgMakeRoom = RegisterWindowMessageW(L"WhTrayIconsMonitor_MakeRoom");
    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");

    LoadSettings();

    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);
    if (auto createWindowInBand = (CreateWindowInBand_t)GetProcAddress(
            GetModuleHandleW(L"user32.dll"), "CreateWindowInBand")) {
        WindhawkUtils::SetFunctionHook(createWindowInBand,
                                       CreateWindowInBand_Hook,
                                       &CreateWindowInBand_Original);
    }
    return TRUE;
}

// Taskbar windows that existed before the hooks were active.
void Wh_ModAfterInit() {
    Wh_Log(L">");
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (tray && IsOwnWindowOfClass(tray, L"Shell_TrayWnd") &&
        AttachTray(tray)) {
        // Explorer was already running: apps have added their icons.
        std::vector<std::wstring> apps;
        {
            std::lock_guard<std::mutex> guard(g_lock);
            apps = g_settings.apps;
        }
        RequestIconsFromApps(apps);
    }
    HWND taskbar = nullptr;
    while ((taskbar = FindWindowExW(nullptr, taskbar, L"Shell_SecondaryTrayWnd",
                                    nullptr))) {
        if (IsOwnWindowOfClass(taskbar, L"Shell_SecondaryTrayWnd")) {
            AttachSecondaryTaskbar(taskbar);
        }
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    g_unloading = true;
}

void Wh_ModUninit() {
    Wh_Log(L">");
    g_unloading = true;

    std::vector<HWND> taskbars;
    HWND tray;
    {
        std::lock_guard<std::mutex> guard(g_taskbarsLock);
        taskbars.swap(g_secondaryTaskbars);
        tray = g_trayWnd;
        g_trayWnd = nullptr;
    }
    for (HWND taskbar : taskbars) {
        if (IsWindow(taskbar)) {
            SendMessageW(taskbar, g_msgDestroy, 0, 0);
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                taskbar, SecondaryTaskbarSubclassProc);
        }
    }
    if (tray && IsWindow(tray)) {
        SendMessageW(tray, g_msgDestroy, 0, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(tray,
                                                         TrayWndSubclassProc);
    }

    std::lock_guard<std::mutex> guard(g_lock);
    for (TrayIcon& icon : g_icons) {
        if (icon.hIcon) {
            DestroyIcon(icon.hIcon);
        }
    }
    g_icons.clear();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    std::vector<std::wstring> oldApps;
    {
        std::lock_guard<std::mutex> guard(g_lock);
        oldApps = g_settings.apps;
    }
    LoadSettings();

    // Only apps that were added to the list are asked for their icons; the
    // others' icons are already known.
    std::vector<std::wstring> addedApps;
    {
        std::lock_guard<std::mutex> guard(g_lock);
        for (const std::wstring& app : g_settings.apps) {
            if (std::find(oldApps.begin(), oldApps.end(), app) ==
                oldApps.end()) {
                addedApps.push_back(app);
            }
        }
    }
    bool hasTray;
    {
        std::lock_guard<std::mutex> guard(g_taskbarsLock);
        hasTray = g_trayWnd != nullptr;
    }
    if (hasTray) {
        RequestIconsFromApps(addedApps);
    }
    PostRefresh(/*settingsChanged=*/true);
}
