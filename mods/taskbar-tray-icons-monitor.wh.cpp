// ==WindhawkMod==
// @id              taskbar-tray-icons-monitor
// @name            Taskbar Tray Icons Monitor
// @description     Duplicates the tray icons of the apps you choose on the taskbar of your other monitors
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

Shows the tray (notification area) icons of the apps you choose on the taskbar
of your other monitors. Windows only shows tray icons on the main taskbar.

![Taskbar Tray Icons Monitor](https://raw.githubusercontent.com/DanRotaru/windhawk-mods/master/taskbar-tray-icons-monitor/screenshots/main.webp)

## Features

- **Your apps**: add apps by the full path of their exe
  (`C:\Program Files\App\app.exe`) or just its file name (`app.exe`).
  Environment variables such as `%LOCALAPPDATA%` are allowed.
- **Monitors**: show the icons on all secondary monitors, or only on the ones
  you list (`2`, `2, 3`), numbered as in Settings > Display.
- **Position**: a row at the left or the right end of the taskbar, in the order
  of the list, with an adjustable offset and spacing.
- **Tooltip as text**: shows the first line of each icon's tooltip next to it
  (e.g. "1 working · 2 idle"), with the text left or right of the icon, or text
  only. Cut parts you don't need with **Remove text**; the hover tooltip keeps
  the full text.
- **Text style**: color, opacity, font size and maximum width.
- **Icon size**: each icon's own size, pixel for pixel like the main tray
  (sharpest), or a custom size scaled with the monitor's DPI.
- **Works like the real icon**: left, right, middle and double clicks and the
  context menu are passed to the app. The hover tooltip has the Windows 11 look
  and follows the taskbar's light or dark mode.

## Notes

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
    Numbers of the monitors to show the icons on, as in Settings > Display,
    e.g. 2 or 2, 3 or 2 3 or 2;3. Empty shows them on all secondary monitors.
    The main taskbar already has the real icons.
- position: left
  $name: Position
  $description: Where on the secondary taskbars the icons are shown
  $options:
    - left: Left
    - right: Right
- offset: 8
  $name: Offset from the edge (px)
- customIconSize: 0
  $name: Icon size (px)
  $description: >-
    0 draws each icon at its own size, pixel for pixel, as in the main tray
    (sharpest). Other values scale the icons with the monitor's DPI.
- padding: 8
  $name: Space around each icon (px)
- showText: true
  $name: Show the tooltip as text
  $description: Shows each icon's tooltip (its first line) as text on the taskbar
- layout: iconTextRight
  $name: Layout
  $description: Used when "Show the tooltip as text" is on
  $options:
    - iconOnly: Icon only
    - iconTextRight: Icon with the text on the right
    - iconTextLeft: Icon with the text on the left
    - textOnly: Text only
- removeText: "EiHAI -"
  $name: Remove text
  $description: >-
    Parts to remove from the text shown on the taskbar, separated by ;
    (e.g. "EiHAI - ;Status: "). The hover tooltip keeps the full text.
- textColor: "#FFFFFF"
  $name: Text color
  $description: Hex color, e.g. #FFFFFF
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

#include <commctrl.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <windowsx.h>

#include <algorithm>
#include <cmath>
#include <mutex>
#include <string>
#include <vector>

#undef GetCurrentTime  // clashes with a XAML method

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.h>

namespace wux = winrt::Windows::UI::Xaml;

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

struct Settings {
    std::vector<std::wstring> apps;  // lower case
    bool right = false;
    int offset = 8;
    int iconSize = 0;  // 0: native
    int padding = 8;
    bool showIcon = true;
    bool showText = true;
    bool textLeft = false;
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
    unsigned long long order = 0;
};

std::mutex g_lock;
Settings g_settings;
std::vector<TrayIcon> g_icons;
unsigned long long g_orderCounter = 0;

HINSTANCE g_hInstance = nullptr;
HANDLE g_thread = nullptr;
HANDLE g_stopEvent = nullptr;
HWND g_trayWnd = nullptr;
std::vector<HWND> g_secondaryTaskbars;  // subclassed, poll thread only

UINT g_msgCreateOverlay;
UINT g_msgDestroyOverlay;
UINT g_msgRefresh;
UINT g_msgTaskbarCreated;

const wchar_t kOverlayClass[] = L"WhTrayIconsMonitorOverlay";
const wchar_t kOverlayProp[] = L"WhTrayIconsMonitorOverlay";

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

// Index of the matching entry in the app list, or -1. Caller holds g_lock.
int MatchApp(const std::wstring& exePath) {
    if (exePath.empty()) {
        return -1;
    }
    const wchar_t* fileName = PathFindFileNameW(exePath.c_str());
    for (size_t i = 0; i < g_settings.apps.size(); i++) {
        const std::wstring& app = g_settings.apps[i];
        bool hasDir = app.find(L'\\') != std::wstring::npos;
        if (hasDir ? app == exePath : app == fileName) {
            return (int)i;
        }
    }
    return -1;
}

void PostRefreshToOverlays() {
    // Overlays are children of the secondary taskbars, found by class.
    HWND taskbar = nullptr;
    while ((taskbar = FindWindowExW(nullptr, taskbar,
                                    L"Shell_SecondaryTrayWnd", nullptr))) {
        if (HWND overlay = (HWND)GetPropW(taskbar, kOverlayProp)) {
            PostMessageW(overlay, g_msgRefresh, 0, 0);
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
            if (nid.uFlags & NIF_ICON) {
                if (icon.hIcon) {
                    DestroyIcon(icon.hIcon);
                }
                HICON source = (HICON)(ULONG_PTR)nid.hIcon;
                icon.hIcon = source ? CopyIcon(source) : nullptr;
            }
            if (nid.uFlags & NIF_TIP) {
                WCHAR tip[ARRAYSIZE(nid.szTip) + 1] = {};
                memcpy(tip, nid.szTip, sizeof(nid.szTip));
                icon.tip = tip;
            }
            if ((nid.uFlags & NIF_STATE) && (nid.dwStateMask & NIS_HIDDEN)) {
                icon.hidden = (nid.dwState & NIS_HIDDEN) != 0;
            }
            changed = MatchApp(icon.exePath) >= 0;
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
        PostRefreshToOverlays();
    }
}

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
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Overlay window (a child of each secondary taskbar, on the taskbar thread)
// ---------------------------------------------------------------------------

struct OverlayState {
    // Hover tooltip: a XAML ToolTip, opened from a small XAML island that
    // sits over the hovered icon, behind the taskbar's own content.
    wux::Hosting::WindowsXamlManager xamlManager{nullptr};
    wux::Hosting::DesktopWindowXamlSource xamlSource{nullptr};
    wux::Controls::Grid tipTarget{nullptr};
    wux::Controls::ToolTip tip{nullptr};
    HWND island = nullptr;
    bool xamlFailed = false;
    int tipCell = -1;  // cell the tooltip is shown for, -1: hidden
    std::wstring tipText;
    int tipLight = -1;  // theme applied to the tooltip, -1: none yet
    std::vector<std::wstring> tips;  // per item, the full tooltip text
    int hover = -1;
    bool tracking = false;
    std::vector<RECT> cells;  // per item, overlay client coordinates
    int count = 0;
};

bool IsLightTaskbar() {
    DWORD value = 0, size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                     L"Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr,
                     &value, &size) == ERROR_SUCCESS) {
        return value != 0;
    }
    return false;
}

// Renders an icon to premultiplied BGRA, deriving alpha from a black and a
// white background so that icons with and without an alpha channel both work.
void RenderIcon(HICON icon, int size, std::vector<DWORD>& out) {
    out.assign(size * size, 0);
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth = size;
    bmi.bmiHeader.biHeight = -size;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;

    HDC screen = GetDC(nullptr);
    HDC dc = CreateCompatibleDC(screen);
    ReleaseDC(nullptr, screen);

    DWORD* bits[2] = {};
    HBITMAP bmp[2] = {};
    for (int i = 0; i < 2; i++) {
        bmp[i] = CreateDIBSection(dc, &bmi, DIB_RGB_COLORS, (void**)&bits[i],
                                  nullptr, 0);
        if (!bmp[i]) {
            continue;
        }
        HGDIOBJ old = SelectObject(dc, bmp[i]);
        memset(bits[i], i ? 0xFF : 0x00, size * size * 4);
        DrawIconEx(dc, 0, 0, icon, size, size, 0, nullptr, DI_NORMAL);
        GdiFlush();
        SelectObject(dc, old);
    }

    if (bits[0] && bits[1]) {
        for (int p = 0; p < size * size; p++) {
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
}

// Fills a rounded rectangle, with anti-aliased corners.
void FillRoundRect(DWORD* px, int stride, int height, RECT rc, int radius,
                   DWORD color /* premultiplied */) {
    radius = std::min({radius, (int)(rc.right - rc.left) / 2,
                       (int)(rc.bottom - rc.top) / 2});
    for (int y = std::max(0, (int)rc.top); y < std::min(height, (int)rc.bottom);
         y++) {
        for (int x = std::max(0, (int)rc.left); x < std::min(stride, (int)rc.right);
             x++) {
            // Distance of the pixel center from the corner circle's center.
            float dx = x < rc.left + radius    ? rc.left + radius - (x + 0.5f)
                       : x >= rc.right - radius ? (x + 0.5f) - (rc.right - radius)
                                                : 0.0f;
            float dy = y < rc.top + radius     ? rc.top + radius - (y + 0.5f)
                       : y >= rc.bottom - radius ? (y + 0.5f) - (rc.bottom - radius)
                                                 : 0.0f;
            int coverage = 255;
            if (dx > 0 && dy > 0) {
                float edge = radius - sqrtf(dx * dx + dy * dy) + 0.5f;
                if (edge <= 0) {
                    continue;
                }
                coverage = edge >= 1 ? 255 : (int)(edge * 255);
            }
            if (coverage == 255) {
                px[y * stride + x] = color;
            } else {
                auto ch = [&](int shift) {
                    return (DWORD)(((color >> shift) & 0xFF) * coverage / 255)
                           << shift;
                };
                DWORD c = ch(24) | ch(16) | ch(8) | ch(0);
                // Keep the nearly transparent base that takes mouse input.
                px[y * stride + x] = (c >> 24) ? c : px[y * stride + x];
            }
        }
    }
}

void BlendOver(DWORD& dst, DWORD src) {
    int a = src >> 24;
    if (a == 0) {
        return;
    }
    int inv = 255 - a;
    auto ch = [&](int shift) {
        int s = (src >> shift) & 0xFF, d = (dst >> shift) & 0xFF;
        return (DWORD)std::min(255, s + d * inv / 255) << shift;
    };
    dst = ch(24) | ch(16) | ch(8) | ch(0);
}

// Number of the monitor a window is on, from its device name
// (\\.\DISPLAY2 -> 2), which is the number Windows shows in display settings.
int GetMonitorNumber(HWND hWnd) {
    MONITORINFOEXW info = {};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST),
                         &info)) {
        return 0;
    }
    const wchar_t* p = info.szDevice + wcslen(info.szDevice);
    while (p > info.szDevice && iswdigit(p[-1])) {
        p--;
    }
    return _wtoi(p);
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

// Draws text into a premultiplied BGRA buffer. GDI can't write alpha, so the
// text is drawn white on black (grayscale antialiasing) and the result is
// used as coverage.
void DrawTextLayer(DWORD* px, int stride, int height, HFONT font,
                   const std::wstring& text, RECT rc, COLORREF color,
                   int opacity) {
    int w = rc.right - rc.left, h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0 || text.empty()) {
        return;
    }
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    HDC dc = CreateCompatibleDC(nullptr);
    DWORD* bits = nullptr;
    HBITMAP bmp =
        CreateDIBSection(dc, &bmi, DIB_RGB_COLORS, (void**)&bits, nullptr, 0);
    if (!bmp) {
        DeleteDC(dc);
        return;
    }
    HGDIOBJ oldBmp = SelectObject(dc, bmp);
    HGDIOBJ oldFont = SelectObject(dc, font);
    memset(bits, 0, w * h * 4);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));
    RECT local = {0, 0, w, h};
    DrawTextW(dc, text.c_str(), (int)text.size(), &local,
              DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_END_ELLIPSIS |
                  DT_NOPREFIX);
    GdiFlush();

    int cr = GetRValue(color), cg = GetGValue(color), cb = GetBValue(color);
    for (int y = 0; y < h; y++) {
        int dy = rc.top + y;
        if (dy < 0 || dy >= height) {
            continue;
        }
        for (int x = 0; x < w; x++) {
            int dx = rc.left + x;
            if (dx < 0 || dx >= stride) {
                continue;
            }
            DWORD p = bits[y * w + x];
            int cov = (((p >> 16) & 0xFF) + ((p >> 8) & 0xFF) + (p & 0xFF)) / 3;
            if (!cov) {
                continue;
            }
            int a = cov * opacity / 100;
            DWORD src = (a << 24) | ((cr * a / 255) << 16) |
                        ((cg * a / 255) << 8) | (cb * a / 255);
            BlendOver(px[dy * stride + dx], src);
        }
    }
    SelectObject(dc, oldFont);
    SelectObject(dc, oldBmp);
    DeleteObject(bmp);
    DeleteDC(dc);
}

void UpdateOverlay(HWND overlay) {
    auto* state = (OverlayState*)GetWindowLongPtrW(overlay, GWLP_USERDATA);
    HWND taskbar = GetParent(overlay);
    if (!state || !taskbar) {
        return;
    }

    UINT dpi = GetDpiForWindow(taskbar);
    RECT client;
    GetClientRect(taskbar, &client);
    int height = client.bottom - client.top;

    struct Item {
        HICON icon;
        std::wstring tip;
        std::wstring text;
        SIZE iconSize;
        int textWidth;
        RECT cell;
    };
    std::vector<Item> items;
    Settings s;
    {
        std::lock_guard<std::mutex> guard(g_lock);
        for (const TrayIcon* icon : GetShownIcons()) {
            items.push_back(
                {CopyIcon(icon->hIcon), icon->tip,
                 GetShownText(icon->tip, g_settings.removeTexts), {}, 0, {}});
        }
        s = g_settings;
        s.apps.clear();
    }
    int padding = MulDiv(s.padding, dpi, 96);
    int offset = MulDiv(s.offset, dpi, 96);
    int gap = MulDiv(6, dpi, 96);
    int maxTextWidth = MulDiv(std::max(16, s.maxTextWidth), dpi, 96);

    HFONT font = nullptr;
    if (s.showText) {
        LOGFONTW lf = {};
        lf.lfHeight = -MulDiv(s.fontSize, dpi, 96);
        lf.lfWeight = FW_NORMAL;
        lf.lfCharSet = DEFAULT_CHARSET;
        lf.lfQuality = ANTIALIASED_QUALITY;
        wcscpy_s(lf.lfFaceName, L"Segoe UI Variable Text");
        font = CreateFontIndirectW(&lf);
    }

    // Measure.
    HDC measureDc = CreateCompatibleDC(nullptr);
    HGDIOBJ oldFont = font ? SelectObject(measureDc, font) : nullptr;
    int x = 0;
    for (Item& item : items) {
        if (s.iconSize > 0) {
            int size = MulDiv(s.iconSize, dpi, 96);
            item.iconSize = {size, size};
        } else {
            item.iconSize = GetIconSize(item.icon);
            if (item.iconSize.cx <= 0 || item.iconSize.cy <= 0) {
                int size = MulDiv(16, dpi, 96);
                item.iconSize = {size, size};
            }
        }
        if (font && !item.text.empty()) {
            RECT rc = {0, 0, maxTextWidth, height};
            DrawTextW(measureDc, item.text.c_str(), (int)item.text.size(), &rc,
                      DT_SINGLELINE | DT_CALCRECT | DT_NOPREFIX);
            item.textWidth = std::min((int)(rc.right - rc.left), maxTextWidth);
        }
        int width = padding * 2;
        bool icon = s.showIcon;
        bool text = item.textWidth > 0;
        if (icon) {
            width += item.iconSize.cx;
        }
        if (text) {
            width += item.textWidth + (icon ? gap : 0);
        }
        if (!icon && !text) {
            width += item.iconSize.cx;  // text-only with an empty tooltip
        }
        item.cell = {x, 0, x + width, height};
        x += width;
    }
    if (oldFont) {
        SelectObject(measureDc, oldFont);
    }
    DeleteDC(measureDc);

    int width = x;
    state->cells.clear();
    for (Item& item : items) {
        state->cells.push_back(item.cell);
    }
    state->count = (int)items.size();
    if (state->hover >= state->count) {
        state->hover = -1;
    }

    state->tips.clear();
    for (Item& item : items) {
        state->tips.push_back(item.tip);
    }

    bool onListedMonitor =
        s.monitors.empty() ||
        std::find(s.monitors.begin(), s.monitors.end(),
                  GetMonitorNumber(taskbar)) != s.monitors.end();

    if (items.empty() || height <= 0 || width <= 0 || !onListedMonitor) {
        ShowWindow(overlay, SW_HIDE);
    } else {
        int left = s.right ? client.right - offset - width : offset;
        SetWindowPos(overlay, HWND_TOP, left, 0, width, height,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);

        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
        bmi.bmiHeader.biWidth = width;
        bmi.bmiHeader.biHeight = -height;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        HDC screen = GetDC(nullptr);
        HDC dc = CreateCompatibleDC(screen);
        DWORD* px = nullptr;
        HBITMAP bmp = CreateDIBSection(dc, &bmi, DIB_RGB_COLORS, (void**)&px,
                                       nullptr, 0);
        if (bmp) {
            HGDIOBJ old = SelectObject(dc, bmp);
            // Nearly transparent background so the whole strip gets mouse
            // input.
            std::fill(px, px + width * height, 0x01000000);

            if (state->hover >= 0) {
                bool light = IsLightTaskbar();
                int a = light ? 0x14 : 0x1A;
                int c = light ? 0 : a;  // premultiplied white or black
                DWORD color = (a << 24) | (c << 16) | (c << 8) | c;
                RECT cell = items[state->hover].cell;
                int vmargin = std::max(MulDiv(4, dpi, 96),
                                       (height - MulDiv(32, dpi, 96)) / 2);
                RECT rc = {cell.left + MulDiv(2, dpi, 96), vmargin,
                           cell.right - MulDiv(2, dpi, 96), height - vmargin};
                FillRoundRect(px, width, height, rc, MulDiv(6, dpi, 96),
                              color);
            }

            std::vector<DWORD> iconPx;
            for (size_t i = 0; i < items.size(); i++) {
                const Item& item = items[i];
                bool text = item.textWidth > 0;
                bool icon = s.showIcon || !text;
                int cx = item.cell.left + padding;
                int iconX = cx, textX = cx;
                if (icon && text) {
                    if (s.textLeft) {
                        iconX = cx + item.textWidth + gap;
                    } else {
                        textX = cx + item.iconSize.cx + gap;
                    }
                }

                if (icon) {
                    int iw = item.iconSize.cx, ih = item.iconSize.cy;
                    int iy = (height - ih) / 2;
                    // RenderIcon renders square images.
                    int size = std::max(iw, ih);
                    RenderIcon(item.icon, size, iconPx);
                    for (int yy = 0; yy < ih; yy++) {
                        for (int xx = 0; xx < iw; xx++) {
                            int dx = iconX + xx, dy = iy + yy;
                            if (dx >= 0 && dx < width && dy >= 0 &&
                                dy < height) {
                                BlendOver(px[dy * width + dx],
                                          iconPx[yy * size + xx]);
                            }
                        }
                    }
                }

                if (text) {
                    RECT rc = {textX, 0, textX + item.textWidth, height};
                    DrawTextLayer(px, width, height, font, item.text, rc,
                                  s.textColor, s.textOpacity);
                }
            }

            POINT src = {0, 0};
            SIZE size = {width, height};
            BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
            UpdateLayeredWindow(overlay, nullptr, nullptr, &size, dc, &src, 0,
                                &blend, ULW_ALPHA);
            SelectObject(dc, old);
            DeleteObject(bmp);
        }
        DeleteDC(dc);
        ReleaseDC(nullptr, screen);
    }

    if (font) {
        DeleteObject(font);
    }
    for (Item& item : items) {
        if (item.icon) {
            DestroyIcon(item.icon);
        }
    }
}

// Sends a mouse message to the app owning the icon in the given cell.
void ForwardToApp(HWND overlay, int cellIndex, UINT msg) {
    auto* state = (OverlayState*)GetWindowLongPtrW(overlay, GWLP_USERDATA);
    if (!state || cellIndex < 0 || cellIndex >= (int)state->cells.size()) {
        return;
    }

    HWND target = nullptr;
    UINT uID = 0, callbackMsg = 0, version = 0;
    {
        std::lock_guard<std::mutex> guard(g_lock);
        std::vector<const TrayIcon*> shown = GetShownIcons();
        if (cellIndex >= (int)shown.size()) {
            return;
        }
        const TrayIcon* icon = shown[cellIndex];
        target = icon->hWnd;
        uID = icon->uID;
        callbackMsg = icon->callbackMsg;
        version = icon->version;
    }
    if (!target || !callbackMsg || !IsWindow(target)) {
        return;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(target, &pid);
    AllowSetForegroundWindow(pid);

    auto send = [&](UINT m) {
        if (version >= NOTIFYICON_VERSION_4) {
            POINT pt;
            if (m == NIN_SELECT || m == NIN_KEYSELECT || m == WM_CONTEXTMENU) {
                // Anchor: the icon's cell.
                RECT rc;
                GetWindowRect(overlay, &rc);
                const RECT& cell = state->cells[cellIndex];
                pt = {rc.left + (cell.left + cell.right) / 2, rc.top};
            } else {
                GetCursorPos(&pt);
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

// ---------------------------------------------------------------------------
// Hover tooltip: the XAML ToolTip of Windows 11, like the main taskbar's.
// The taskbar thread already runs XAML, so a XAML island (a child of the
// secondary taskbar, behind its own content, never seen) is placed over the
// hovered icon and its ToolTip is opened above it.
// ---------------------------------------------------------------------------

constexpr UINT_PTR kTipTimer = 1;
constexpr UINT kTipDelayMs = 400;

// {3cbcf1bf-2f76-4e9c-96ab-e84b37972554}
struct DECLSPEC_NOVTABLE IDesktopWindowXamlSourceNative : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE AttachToWindow(HWND parentWnd) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_WindowHandle(HWND* hWnd) = 0;
};
constexpr IID IID_IDesktopWindowXamlSourceNative = {
    0x3cbcf1bf,
    0x2f76,
    0x4e9c,
    {0x96, 0xab, 0xe8, 0x4b, 0x37, 0x97, 0x25, 0x54}};

bool EnsureTipXaml(HWND taskbar, OverlayState* state) {
    if (state->tip) {
        return true;
    }
    if (state->xamlFailed) {
        return false;
    }
    try {
        state->xamlManager =
            wux::Hosting::WindowsXamlManager::InitializeForCurrentThread();
        state->xamlSource = wux::Hosting::DesktopWindowXamlSource();
        winrt::com_ptr<IDesktopWindowXamlSourceNative> native;
        winrt::check_hresult(winrt::get_unknown(state->xamlSource)
                                 ->QueryInterface(
                                     IID_IDesktopWindowXamlSourceNative,
                                     native.put_void()));
        winrt::check_hresult(native->AttachToWindow(taskbar));
        winrt::check_hresult(native->get_WindowHandle(&state->island));

        state->tipTarget = wux::Controls::Grid();
        state->tipTarget.IsHitTestVisible(false);
        state->tip = wux::Controls::ToolTip();
        state->tip.Placement(wux::Controls::Primitives::PlacementMode::Top);
        wux::Controls::ToolTipService::SetToolTip(state->tipTarget,
                                                 state->tip);
        state->xamlSource.Content(state->tipTarget);
        // Behind the taskbar's own content, out of the way of the mouse.
        EnableWindow(state->island, FALSE);
        SetWindowPos(state->island, HWND_BOTTOM, 0, 0, 1, 1,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
        return true;
    } catch (...) {
        Wh_Log(L"XAML tooltip unavailable: %08X",
               (unsigned)winrt::to_hresult());
        state->xamlFailed = true;
        state->tip = nullptr;
        state->tipTarget = nullptr;
        if (state->xamlSource) {
            state->xamlSource.Close();
            state->xamlSource = nullptr;
        }
        state->island = nullptr;
        return false;
    }
}

void DestroyTipXaml(OverlayState* state) {
    try {
        if (state->tip) {
            state->tip.IsOpen(false);
        }
        state->tip = nullptr;
        state->tipTarget = nullptr;
        if (state->xamlSource) {
            state->xamlSource.Close();
        }
    } catch (...) {
    }
    state->xamlSource = nullptr;
    state->xamlManager = nullptr;
    state->island = nullptr;
}

void HideTip(HWND overlay, OverlayState* state) {
    KillTimer(overlay, kTipTimer);
    if (state->tipCell >= 0 && state->tip) {
        try {
            state->tip.IsOpen(false);
        } catch (...) {
        }
    }
    state->tipCell = -1;
}

// Opens the tooltip of a cell above the icon (XAML flips it below the icon
// for a top taskbar).
void ShowTip(HWND overlay, OverlayState* state, int cellIndex) {
    HWND taskbar = GetParent(overlay);
    if (!taskbar || cellIndex < 0 || cellIndex >= (int)state->tips.size() ||
        cellIndex >= (int)state->cells.size() ||
        state->tips[cellIndex].empty() || !EnsureTipXaml(taskbar, state)) {
        HideTip(overlay, state);
        return;
    }
    try {
        int light = IsLightTaskbar() ? 1 : 0;
        if (light != state->tipLight) {
            state->tipLight = light;
            auto theme = light ? wux::ElementTheme::Light
                               : wux::ElementTheme::Dark;
            state->tipTarget.RequestedTheme(theme);
            state->tip.RequestedTheme(theme);
        }

        const std::wstring& text = state->tips[cellIndex];
        bool moved = cellIndex != state->tipCell;
        if (text != state->tipText || !state->tip.Content()) {
            state->tipText = text;
            state->tip.Content(winrt::box_value(winrt::hstring(text)));
        }
        if (moved || !state->tip.IsOpen()) {
            // The island covers the icon's cell, in taskbar coordinates.
            RECT overlayRect;
            GetWindowRect(overlay, &overlayRect);
            MapWindowPoints(nullptr, taskbar, (POINT*)&overlayRect, 2);
            const RECT& cell = state->cells[cellIndex];
            state->tip.IsOpen(false);
            SetWindowPos(state->island, HWND_BOTTOM,
                         overlayRect.left + cell.left,
                         overlayRect.top + cell.top, cell.right - cell.left,
                         cell.bottom - cell.top,
                         SWP_NOACTIVATE | SWP_SHOWWINDOW);
            state->tipTarget.UpdateLayout();
            state->tip.IsOpen(true);
        }
        state->tipCell = cellIndex;
    } catch (...) {
        Wh_Log(L"Showing the tooltip failed: %08X",
               (unsigned)winrt::to_hresult());
        state->tipCell = -1;
    }
}

LRESULT CALLBACK OverlayWndProc(HWND hWnd,
                                UINT uMsg,
                                WPARAM wParam,
                                LPARAM lParam) {
    auto* state = (OverlayState*)GetWindowLongPtrW(hWnd, GWLP_USERDATA);

    if (uMsg == g_msgRefresh) {
        UpdateOverlay(hWnd);
        if (state && state->tipCell >= 0) {
            ShowTip(hWnd, state, state->tipCell);  // new text or position
        }
        return 0;
    }

    auto cellAt = [&](LPARAM lp) {
        if (!state) {
            return -1;
        }
        int x = GET_X_LPARAM(lp);
        for (size_t i = 0; i < state->cells.size(); i++) {
            if (x >= state->cells[i].left && x < state->cells[i].right) {
                return (int)i;
            }
        }
        return -1;
    };

    switch (uMsg) {
        case WM_CREATE: {
            state = new OverlayState();
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, (LONG_PTR)state);
            return 0;
        }
        case WM_DESTROY:
            if (state) {
                KillTimer(hWnd, kTipTimer);
                DestroyTipXaml(state);
                delete state;
                SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
            }
            return 0;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE: {
            int cell = cellAt(lParam);
            if (state && !state->tracking) {
                TRACKMOUSEEVENT tme = {sizeof(tme), TME_LEAVE, hWnd, 0};
                TrackMouseEvent(&tme);
                state->tracking = true;
            }
            if (state && cell != state->hover) {
                state->hover = cell;
                UpdateOverlay(hWnd);
                if (cell < 0) {
                    HideTip(hWnd, state);
                } else if (state->tipCell >= 0) {
                    ShowTip(hWnd, state, cell);  // moving between icons
                } else {
                    SetTimer(hWnd, kTipTimer, kTipDelayMs, nullptr);
                }
            }
            ForwardToApp(hWnd, cell, WM_MOUSEMOVE);
            return 0;
        }
        case WM_MOUSELEAVE:
            if (state) {
                state->tracking = false;
                HideTip(hWnd, state);
                if (state->hover != -1) {
                    state->hover = -1;
                    UpdateOverlay(hWnd);
                }
            }
            return 0;
        case WM_TIMER:
            if (wParam == kTipTimer && state) {
                KillTimer(hWnd, kTipTimer);
                if (state->hover >= 0) {
                    ShowTip(hWnd, state, state->hover);
                }
                return 0;
            }
            break;
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
            if (state) {
                HideTip(hWnd, state);
            }
            ForwardToApp(hWnd, cellAt(lParam), uMsg);
            return 0;
        case WM_LBUTTONUP:
        case WM_LBUTTONDBLCLK:
        case WM_RBUTTONUP:
        case WM_RBUTTONDBLCLK:
        case WM_MBUTTONUP:
            ForwardToApp(hWnd, cellAt(lParam), uMsg);
            return 0;
        case WM_CONTEXTMENU:
            return 0;  // handled via WM_RBUTTONUP
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK SecondaryTaskbarSubclassProc(HWND hWnd,
                                              UINT uMsg,
                                              WPARAM wParam,
                                              LPARAM lParam,
                                              DWORD_PTR dwRefData) {
    if (uMsg == g_msgCreateOverlay) {
        if (!GetPropW(hWnd, kOverlayProp)) {
            WNDCLASSW wc = {};
            wc.style = CS_DBLCLKS;
            wc.lpfnWndProc = OverlayWndProc;
            wc.hInstance = g_hInstance;
            wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
            wc.lpszClassName = kOverlayClass;
            RegisterClassW(&wc);  // fails harmlessly if already registered
            HWND overlay = CreateWindowExW(
                WS_EX_LAYERED | WS_EX_NOACTIVATE, kOverlayClass, nullptr,
                WS_CHILD | WS_CLIPSIBLINGS, 0, 0, 0, 0, hWnd, nullptr,
                wc.hInstance, nullptr);
            if (overlay) {
                SetPropW(hWnd, kOverlayProp, overlay);
                UpdateOverlay(overlay);
            } else {
                Wh_Log(L"Overlay creation failed: %u", GetLastError());
            }
        }
        return 0;
    }
    if (uMsg == g_msgDestroyOverlay) {
        if (HWND overlay = (HWND)RemovePropW(hWnd, kOverlayProp)) {
            DestroyWindow(overlay);
        }
        return 0;
    }
    LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
    if (uMsg == WM_SIZE || uMsg == WM_WINDOWPOSCHANGED ||
        uMsg == WM_DPICHANGED || uMsg == WM_SETTINGCHANGE) {
        if (HWND overlay = (HWND)GetPropW(hWnd, kOverlayProp)) {
            PostMessageW(overlay, g_msgRefresh, 0, 0);
        }
    }
    return result;
}

// ---------------------------------------------------------------------------
// Poll thread: attaches to the taskbars as they come and go
// ---------------------------------------------------------------------------

// Asks the listed apps to add their tray icons again, so icons added before
// the mod loaded are picked up.
void RequestIconsFromListedApps() {
    struct Ctx {
        std::vector<HWND> windows;
    } ctx;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            ((Ctx*)lParam)->windows.push_back(hWnd);
            return TRUE;
        },
        (LPARAM)&ctx);
    HWND msgWnd = nullptr;
    while ((msgWnd = FindWindowExW(HWND_MESSAGE, msgWnd, nullptr, nullptr))) {
        ctx.windows.push_back(msgWnd);
    }

    DWORD selfPid = GetCurrentProcessId();
    std::vector<std::pair<DWORD, bool>> pidCache;
    for (HWND hWnd : ctx.windows) {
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
            std::wstring path = GetWindowExePath(hWnd);
            {
                std::lock_guard<std::mutex> guard(g_lock);
                listed = MatchApp(path) >= 0;
            }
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
        PostRefreshToOverlays();
    }
}

DWORD WINAPI PollThread(LPVOID) {
    bool requested = false;
    do {
        HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (tray && tray != g_trayWnd) {
            DWORD pid = 0;
            GetWindowThreadProcessId(tray, &pid);
            if (pid == GetCurrentProcessId() &&
                WindhawkUtils::SetWindowSubclassFromAnyThread(
                    tray, TrayWndSubclassProc, 0)) {
                g_trayWnd = tray;
                requested = false;
            }
        }
        if (g_trayWnd && !requested) {
            RequestIconsFromListedApps();
            requested = true;
        }

        // Forget taskbars that are gone, attach to new ones.
        g_secondaryTaskbars.erase(
            std::remove_if(g_secondaryTaskbars.begin(),
                           g_secondaryTaskbars.end(),
                           [](HWND h) { return !IsWindow(h); }),
            g_secondaryTaskbars.end());
        HWND taskbar = nullptr;
        while ((taskbar = FindWindowExW(nullptr, taskbar,
                                        L"Shell_SecondaryTrayWnd", nullptr))) {
            DWORD pid = 0;
            GetWindowThreadProcessId(taskbar, &pid);
            if (pid != GetCurrentProcessId()) {
                continue;
            }
            if (std::find(g_secondaryTaskbars.begin(),
                          g_secondaryTaskbars.end(),
                          taskbar) == g_secondaryTaskbars.end()) {
                if (WindhawkUtils::SetWindowSubclassFromAnyThread(
                        taskbar, SecondaryTaskbarSubclassProc, 0)) {
                    g_secondaryTaskbars.push_back(taskbar);
                    SendMessageW(taskbar, g_msgCreateOverlay, 0, 0);
                }
            }
        }

        PruneDeadIcons();
    } while (WaitForSingleObject(g_stopEvent, 1000) == WAIT_TIMEOUT);
    return 0;
}

// ---------------------------------------------------------------------------
// Settings and mod lifecycle
// ---------------------------------------------------------------------------

void LoadSettings() {
    Settings settings;
    for (int i = 0; i < 1000; i++) {
        PCWSTR raw = Wh_GetStringSetting(L"apps[%d]", i);
        std::wstring value = raw ? raw : L"";
        Wh_FreeStringSetting(raw);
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
    PCWSTR monitors = Wh_GetStringSetting(L"monitors");
    for (const wchar_t* p = monitors ? monitors : L""; *p;) {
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
    Wh_FreeStringSetting(monitors);

    PCWSTR position = Wh_GetStringSetting(L"position");
    settings.right = position && wcscmp(position, L"right") == 0;
    Wh_FreeStringSetting(position);
    settings.offset = Wh_GetIntSetting(L"offset");
    int iconSize = Wh_GetIntSetting(L"customIconSize");
    settings.iconSize = iconSize <= 0 ? 0 : std::clamp(iconSize, 8, 64);
    settings.padding = std::clamp(Wh_GetIntSetting(L"padding"), 0, 32);

    settings.showText = Wh_GetIntSetting(L"showText") != 0;
    if (settings.showText) {
        PCWSTR layout = Wh_GetStringSetting(L"layout");
        std::wstring value = layout ? layout : L"";
        Wh_FreeStringSetting(layout);
        if (value == L"iconOnly") {
            settings.showText = false;
        } else if (value == L"iconTextLeft") {
            settings.textLeft = true;
        } else if (value == L"textOnly") {
            settings.showIcon = false;
        }
    }

    PCWSTR color = Wh_GetStringSetting(L"textColor");
    std::wstring hex = color ? color : L"";
    Wh_FreeStringSetting(color);
    hex.erase(std::remove_if(hex.begin(), hex.end(),
                             [](wchar_t c) { return c == L'#' || c == L' '; }),
              hex.end());
    if (hex.size() == 3) {  // #RGB
        hex = {hex[0], hex[0], hex[1], hex[1], hex[2], hex[2]};
    }
    if (hex.size() == 6 &&
        hex.find_first_not_of(L"0123456789abcdefABCDEF") == std::wstring::npos) {
        unsigned long rgb = wcstoul(hex.c_str(), nullptr, 16);
        settings.textColor =
            RGB((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
    }
    settings.textOpacity = std::clamp(Wh_GetIntSetting(L"textOpacity"), 0, 100);
    settings.fontSize = std::clamp(Wh_GetIntSetting(L"fontSize"), 6, 48);
    PCWSTR removeText = Wh_GetStringSetting(L"removeText");
    std::wstring remove = removeText ? removeText : L"";
    Wh_FreeStringSetting(removeText);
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
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&Wh_ModInit, &g_hInstance);
    g_msgCreateOverlay =
        RegisterWindowMessageW(L"WhTrayIconsMonitor_CreateOverlay");
    g_msgDestroyOverlay =
        RegisterWindowMessageW(L"WhTrayIconsMonitor_DestroyOverlay");
    g_msgRefresh = RegisterWindowMessageW(L"WhTrayIconsMonitor_Refresh");
    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");

    LoadSettings();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, PollThread, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L">");
    if (g_thread) {
        SetEvent(g_stopEvent);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    CloseHandle(g_stopEvent);

    for (HWND taskbar : g_secondaryTaskbars) {
        if (IsWindow(taskbar)) {
            SendMessageW(taskbar, g_msgDestroyOverlay, 0, 0);
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                taskbar, SecondaryTaskbarSubclassProc);
        }
    }
    g_secondaryTaskbars.clear();
    if (g_trayWnd && IsWindow(g_trayWnd)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(g_trayWnd,
                                                         TrayWndSubclassProc);
    }
    g_trayWnd = nullptr;

    UnregisterClassW(kOverlayClass, g_hInstance);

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
    LoadSettings();
    RequestIconsFromListedApps();
    PostRefreshToOverlays();
}
