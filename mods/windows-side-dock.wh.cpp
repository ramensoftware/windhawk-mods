// ==WindhawkMod==
// @id              windows-side-dock
// @name            Windows Side Dock
// @description     An auto-hiding dock on the right edge of the screen for your apps, Store apps and files
// @version         0.1.0
// @author          Ankit
// @github          https://github.com/ankit-2003-star
// @license         MIT
// @include         windhawk.exe
// @compilerOptions  -lole32 -lgdi32 -ldwmapi -lcomdlg32 -lshlwapi -lshell32 -luser32 -lmsimg32 -lversion
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows Side Dock

A small dock that stays hidden on the right edge of your primary screen and
slides in when you need it.

## How to use

- **Open the dock:** move the cursor to the right edge of the screen, level
  with the dock. It hides again shortly after the cursor leaves.
- **Add an app:** click **+**, choose **Add app...**, type to search, then
  press Enter or double-click. Microsoft Store apps are in this list too.
- **Add a file or shortcut:** click **+** and choose **Add file or
  shortcut...**, or drag files from File Explorer onto the open dock.
- **Launch:** click an icon.
- **More options:** right-click an icon to open it, open it as administrator
  or remove it from the dock.
- **See a name:** rest the cursor on an icon to show its label.

## Themes

- **Solid:** a plain dark background.
- **Blur, Glass, Mica:** a blurred and tinted picture of what is behind the
  dock, each with a different strength. These imitate the Windows materials.
  The picture refreshes when the dock slides in, so it does not move while
  the dock is open.

## Settings

You can change the dock width, theme, blur tint strength, corner roundness,
label size and delay, and the sliding animation speed.

**Blur percentage** applies to the Blur theme only. Set **Dock sliding
animation time** to 0 to turn the animation off.

## Notes

- Requires Windhawk 2.0 beta or newer.
- Your dock items are saved in `%LOCALAPPDATA%\WindowsSideDock\items.ini`.
*/
// ==/WindhawkModReadme==


 // ==WindhawkModSettings==
/*
- dockWidth: 78
  $name: Dock width
  $description: Width of the dock in pixels.
  #! $min: 60
  #! $max: 180
- theme: solid
  $name: Dock theme
  $description: Select the dock background material.
  $options:
  - glass: Glass
  - mica: Mica
  - blur: Blur
  - solid: Solid
- blurPercent: 55
  $name: Blur percentage
  $description: Controls the dark translucent tint strength for the Blur theme (0–100%).
  #! $min: 0
  #! $max: 100
- tooltipWidth: 220
  $name: Floating label width
  $description: Maximum width of the floating label; it shrinks to fit the name.
  #! $min: 140
  #! $max: 420
- tooltipHeight: 34
  $name: Floating label height
  $description: Height of the floating filename box in pixels.
  #! $min: 26
  #! $max: 80
- tooltipFontSize: 13
  $name: Floating label text size
  $description: Font size of the filename shown in the floating box.
  #! $min: 9
  #! $max: 24
- cornerRoundness: 12
  $name: Outer dock corner roundness
  $description: Roundness of the entire dock window (0 = square, 24 = very rounded).
  #! $min: 0
  #! $max: 24
- itemCornerRoundness: 12
  $name: Button and label corner roundness
  $description: Roundness of dock item buttons, the Add button and floating filename label.
  #! $min: 0
  #! $max: 24
- animationTime: 220
  $name: Dock sliding animation time
  $description: Duration of the dock slide-in and slide-out animation in milliseconds. Set to 0 to disable animation.
  #! $min: 0
  #! $max: 1000
- labelDelay: 500
  $name: Floating label appearance delay
  $description: Time to wait after hovering over an item before showing its label, in milliseconds. Set to 0 for immediate labels.
  #! $min: 0
  #! $max: 5000
*/
// ==/WindhawkModSettings==

// Requires Windhawk 2.0 beta or newer (windhawk_tool_mod.h).
// Build as a Windhawk tool mod. Configuration is stored in
// %LOCALAPPDATA%\WindowsSideDock\items.ini

#include <windhawk_tool_mod.h>
#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <commdlg.h>
#include <dwmapi.h>
#include <shlwapi.h>
#include <map>
#include <vector>
#include <string>
#include <algorithm>

#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "ole32.lib")

namespace {
constexpr wchar_t kClassName[] = L"WindhawkWindowsSideDock";
constexpr UINT_PTR kPollTimer = 1;
constexpr UINT_PTR kHideTimer = 2;
constexpr UINT_PTR kAnimationTimer = 3;
int g_dockW = 78;
enum class DockTheme { Glass, Mica, Blur, Solid };
DockTheme g_theme = DockTheme::Solid;
int g_blurPercent = 55;
int g_tooltipWidth = 220;
int g_tooltipHeight = 34;
int g_tooltipFontSize = 13;
int g_cornerRoundness = 12;
int g_itemCornerRoundness = 12;
int g_animationTime = 220;
int g_labelDelay = 500;
ULONGLONG g_hoverStartTick = 0;
int g_tooltipItem = -1;
int g_animationStartX = 0;
int g_animationTargetX = 0;
ULONGLONG g_animationStartTick = 0;
bool g_animating = false;
constexpr int kIcon = 40;
constexpr int kRowH = 58;
constexpr int kPad = 9;
constexpr UINT WM_APP_RELOAD = WM_APP + 10;

struct DockItem {
    std::wstring path;
    std::wstring name;
};

HWND g_hwnd = nullptr;
HANDLE g_thread = nullptr;
DWORD g_uiThreadId = 0;
std::vector<DockItem> g_items;
std::wstring g_iniPath;
int g_screenW = 0, g_screenH = 0;
int g_visibleX = 0, g_hiddenX = 0, g_y = 0, g_height = 0;
bool g_visible = false;
bool g_hidePending = false;
bool g_dragging = false;
int g_hover = -1;
HWND g_tooltipWnd = nullptr;
int g_contextIndex = -1;
bool g_comInitialized = false;

bool IsTranslucentTheme() {
    return g_theme != DockTheme::Solid;
}

DockTheme ReadThemeSetting() {
    PCWSTR value = Wh_GetStringSetting(L"theme");
    DockTheme result = DockTheme::Solid;
    if (value) {
        if (_wcsicmp(value, L"glass") == 0) result = DockTheme::Glass;
        else if (_wcsicmp(value, L"mica") == 0) result = DockTheme::Mica;
        else if (_wcsicmp(value, L"blur") == 0) result = DockTheme::Blur;
        Wh_FreeStringSetting(value);
    }
    return result;
}

// Undocumented-but-widely-used Windows accent composition API.
// Used only for the Acrylic-style Glass option; resolved dynamically so no
// extra import library is required.
enum ACCENT_STATE {
    ACCENT_DISABLED = 0,
    ACCENT_ENABLE_BLURBEHIND = 3,
    ACCENT_ENABLE_ACRYLICBLURBEHIND = 4
};
struct ACCENT_POLICY {
    int AccentState;
    int AccentFlags;
    DWORD GradientColor;
    int AnimationId;
};
struct WINDOWCOMPOSITIONATTRIBDATA {
    int Attribute;
    PVOID Data;
    SIZE_T SizeOfData;
};
using SetWindowCompositionAttributeFn =
    BOOL (WINAPI*)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);

void SetAccentMaterial(HWND hwnd, int state, DWORD color) {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    auto fn = user32 ? reinterpret_cast<SetWindowCompositionAttributeFn>(
        GetProcAddress(user32, "SetWindowCompositionAttribute")) : nullptr;
    if (!fn) return;
    ACCENT_POLICY policy{state, 2, color, 0};
    WINDOWCOMPOSITIONATTRIBDATA data{19, &policy, sizeof(policy)};
    fn(hwnd, &data);
}

void ApplyRoundedCorners(HWND hwnd) {
    if (!hwnd) return;

    // Keep the original DWM/Acrylic/Mica backdrop, but prevent DWM from
    // adding its own corner treatment or outline on top of our custom shape.
    const DWORD cornerPreference = 1u; // DWMWCP_DONOTROUND
    DwmSetWindowAttribute(hwnd, (DWMWINDOWATTRIBUTE)33,
                          &cornerPreference, sizeof(cornerPreference));
    const DWORD noBorder = 0xFFFFFFFEu; // DWMWA_COLOR_NONE
    DwmSetWindowAttribute(hwnd, (DWMWINDOWATTRIBUTE)34,
                          &noBorder, sizeof(noBorder));

    if (g_cornerRoundness <= 0) {
        SetWindowRgn(hwnd, nullptr, TRUE);
        return;
    }

    RECT rc{};
    GetWindowRect(hwnd, &rc);
    const int width = std::max(1, static_cast<int>(rc.right - rc.left));
    const int height = std::max(1, static_cast<int>(rc.bottom - rc.top));

    HRGN region = CreateRoundRectRgn(
        0, 0, width + 1, height + 1,
        g_cornerRoundness * 2, g_cornerRoundness * 2);
    if (region && !SetWindowRgn(hwnd, region, TRUE)) {
        DeleteObject(region);
    }
}

// The floating label is a separate popup, so round its actual window region,
// not just the text background painted inside its square window.
void ApplyTooltipCorners(HWND hwnd) {
    if (!hwnd) return;
    if (g_itemCornerRoundness <= 0) {
        SetWindowRgn(hwnd, nullptr, TRUE);
        return;
    }
    RECT rc{};
    GetWindowRect(hwnd, &rc);
    const int width = std::max(1, static_cast<int>(rc.right - rc.left));
    const int height = std::max(1, static_cast<int>(rc.bottom - rc.top));
    HRGN region = CreateRoundRectRgn(
        0, 0, width + 1, height + 1,
        g_itemCornerRoundness * 2, g_itemCornerRoundness * 2);
    if (region && !SetWindowRgn(hwnd, region, TRUE)) {
        DeleteObject(region);
    }
}

// Blur, Glass and Mica are drawn by the mod itself: a blurred, tinted snapshot
// of the screen behind the dock. The window stays opaque, so the same rounded
// region used by Solid works for every theme.
HBITMAP g_backdrop = nullptr;
int g_backdropW = 0, g_backdropH = 0;

void BoxBlurLine(const DWORD* src, DWORD* dst, int count, int step, int r) {
    const int div = r * 2 + 1;
    int sum[3] = {};
    for (int i = -r; i <= r; ++i) {
        DWORD p = src[std::clamp(i, 0, count - 1) * step];
        for (int c = 0; c < 3; ++c) sum[c] += (p >> (c * 8)) & 255;
    }
    for (int i = 0; i < count; ++i) {
        dst[i * step] = (sum[0] / div) | ((sum[1] / div) << 8) |
                        ((sum[2] / div) << 16);
        DWORD in = src[std::min(i + r + 1, count - 1) * step];
        DWORD out = src[std::max(i - r, 0) * step];
        for (int c = 0; c < 3; ++c)
            sum[c] += static_cast<int>((in >> (c * 8)) & 255) -
                      static_cast<int>((out >> (c * 8)) & 255);
    }
}

// Blurred, theme-tinted picture of a screen area (caller deletes it).
HBITMAP MakeSnapshot(int srcX, int srcY, int srcW, int w, int h) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    HBITMAP bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits,
                                   nullptr, 0);
    if (bmp) {
        HGDIOBJ old = SelectObject(mem, bmp);
        SetStretchBltMode(mem, HALFTONE);
        StretchBlt(mem, 0, 0, w, h, screen, srcX, srcY, srcW, h,
                   SRCCOPY);
        GdiFlush();

        // Blur radius and tint for each theme (tint is R, G, B).
        int radius = 12, alpha = (g_blurPercent * 220) / 100;
        int tint[3] = {24, 28, 34};
        if (g_theme == DockTheme::Glass) {
            radius = 8;
            alpha = 150;
        } else if (g_theme == DockTheme::Mica) {
            radius = 30;
            alpha = 215;
            tint[0] = tint[1] = tint[2] = 32;
        }

        DWORD* px = static_cast<DWORD*>(bits);
        std::vector<DWORD> tmp(static_cast<size_t>(w) * h);
        for (int pass = 0; pass < 3; ++pass) {
            for (int y = 0; y < h; ++y)
                BoxBlurLine(px + y * w, tmp.data() + y * w, w, 1, radius);
            for (int x = 0; x < w; ++x)
                BoxBlurLine(tmp.data() + x, px + x, h, w, radius);
        }
        for (int i = 0; i < w * h; ++i) {
            const DWORD p = px[i];
            const int r = (((p >> 16) & 255) * (255 - alpha) + tint[0] * alpha) / 255;
            const int g = (((p >> 8) & 255) * (255 - alpha) + tint[1] * alpha) / 255;
            const int b = ((p & 255) * (255 - alpha) + tint[2] * alpha) / 255;
            px[i] = (r << 16) | (g << 8) | b;
        }
        SelectObject(mem, old);

    }
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    return bmp;
}

void CaptureBackdrop(HWND hwnd, bool forSliver = false) {
    if (!hwnd || g_theme == DockTheme::Solid) return;
    const int w = g_dockW, h = g_height;

    // Keep the dock itself out of the snapshot.
    RECT rc{};
    GetWindowRect(hwnd, &rc);
    int srcW = w;
    bool rehide = false;
    if (IsWindowVisible(hwnd)) {
        if (rc.left >= g_hiddenX) {
            srcW = g_hiddenX - g_visibleX;  // Skip the visible sliver.
        } else {
            ShowWindow(hwnd, SW_HIDE);
            DwmFlush();
            rehide = true;
        }
    }

    // For the hidden sliver, sample right beside it so its colour matches.
    int srcX = g_visibleX;
    if (forSliver) {
        srcX = g_hiddenX - 16;
        srcW = 16;
    }

    HBITMAP bmp = MakeSnapshot(srcX, g_y, srcW, w, h);
    if (bmp) {
        if (g_backdrop) DeleteObject(g_backdrop);
        g_backdrop = bmp;
        g_backdropW = w;
        g_backdropH = h;
    }
    if (rehide) ShowWindow(hwnd, SW_SHOWNOACTIVATE);
}

void ApplyBackdrop(HWND hwnd) {
    if (!hwnd) return;

    // First clear both older accent material and DWM blur/frame settings.
    SetAccentMaterial(hwnd, ACCENT_DISABLED, 0);

    DWM_BLURBEHIND disableBlur{};
    disableBlur.dwFlags = DWM_BB_ENABLE;
    disableBlur.fEnable = FALSE;
    DwmEnableBlurBehindWindow(hwnd, &disableBlur);

    // Do not extend the DWM glass frame into the client area. The accent
    // policy below already supplies Acrylic/Blur. Extending a full glass
    // frame (-1 margins) creates a second DWM surface which can remain
    // square/black at the corners even though SetWindowRgn is rounded.
    // Zero margins leave the client surface to the accent material and let
    // the custom window region clip the dock consistently.
    MARGINS noGlassMargins{0, 0, 0, 0};
    DwmExtendFrameIntoClientArea(hwnd, &noGlassMargins);

    const BOOL dark = TRUE;
    DwmSetWindowAttribute(hwnd, (DWMWINDOWATTRIBUTE)20,
                          &dark, sizeof(dark));

    // DWMWA_SYSTEMBACKDROP_TYPE (38): 1 = None, 2 = Mica.
    const DWORD none = 1;
    DwmSetWindowAttribute(hwnd, (DWMWINDOWATTRIBUTE)38,
                          &none, sizeof(none));

}

std::wstring GetConfigPath() {
    wchar_t base[MAX_PATH]{};
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", base, ARRAYSIZE(base));
    std::wstring dir = n && n < ARRAYSIZE(base) ? base : L".";
    dir += L"\\WindowsSideDock";
    CreateDirectoryW(dir.c_str(), nullptr);
    return dir + L"\\items.ini";
}

std::map<std::wstring, HBITMAP> g_icons;

// Ask the shell for the icon at exactly the size we draw, so it isn't stretched.
HBITMAP GetIconBitmap(const std::wstring& path) {
    auto found = g_icons.find(path);
    if (found != g_icons.end()) return found->second;

    std::wstring target = path;
    // Store app IDs saved by earlier versions.
    if (path.find(L'!') != std::wstring::npos &&
        path.find(L'\\') == std::wstring::npos)
        target = L"shell:AppsFolder\\" + path;

    IShellItemImageFactory* factory = nullptr;
    HBITMAP bmp = nullptr;
    if (SUCCEEDED(SHCreateItemFromParsingName(target.c_str(), nullptr,
                                              IID_PPV_ARGS(&factory)))) {
        if (FAILED(factory->GetImage({kIcon, kIcon}, SIIGBF_ICONONLY, &bmp)))
            bmp = nullptr;
        factory->Release();
    }
    if (bmp) g_icons[path] = bmp;
    return bmp;
}

bool DrawShellIcon(HDC dc, const std::wstring& path, int x, int y, int size) {
    HBITMAP bmp = GetIconBitmap(path);
    if (!bmp) return false;
    BITMAP info{};
    GetObjectW(bmp, sizeof(info), &info);
    HDC mem = CreateCompatibleDC(dc);
    HGDIOBJ old = SelectObject(mem, bmp);
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    AlphaBlend(dc, x, y, size, size, mem, 0, 0, info.bmWidth, info.bmHeight,
               blend);
    SelectObject(mem, old);
    DeleteDC(mem);
    return true;
}

// The program's own description, e.g. "Google Chrome" for chrome.exe.
std::wstring GetFileDescription(const std::wstring& path) {
    DWORD unused = 0;
    DWORD size = GetFileVersionInfoSizeW(path.c_str(), &unused);
    if (!size) return L"";
    std::vector<BYTE> data(size);
    if (!GetFileVersionInfoW(path.c_str(), 0, size, data.data())) return L"";
    struct Lang { WORD language, codepage; }* lang = nullptr;
    UINT len = 0;
    if (!VerQueryValueW(data.data(), L"\\VarFileInfo\\Translation",
                        reinterpret_cast<void**>(&lang), &len) ||
        len < sizeof(Lang)) return L"";
    wchar_t key[64];
    wsprintfW(key, L"\\StringFileInfo\\%04x%04x\\FileDescription",
              lang->language, lang->codepage);
    wchar_t* text = nullptr;
    if (!VerQueryValueW(data.data(), key, reinterpret_cast<void**>(&text),
                        &len) || !len) return L"";
    return text;
}

std::wstring GetName(const std::wstring& path) {
    LPCWSTR ext = PathFindExtensionW(path.c_str());
    if (_wcsicmp(ext, L".exe") == 0) {
        std::wstring description = GetFileDescription(path);
        if (!description.empty()) return description;
    }

    std::wstring name;
    IShellItem* item = nullptr;
    if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                              IID_PPV_ARGS(&item)))) {
        PWSTR text = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &text))) {
            name = text;
            CoTaskMemFree(text);
        }
        item->Release();
    }
    if (name.empty()) name = PathFindFileNameW(path.c_str());

    LPCWSTR nameExt = PathFindExtensionW(name.c_str());
    if (_wcsicmp(nameExt, L".exe") == 0 || _wcsicmp(nameExt, L".lnk") == 0)
        name.resize(name.size() - 4);
    return name;
}

void SaveItems() {
    // INI format safely handles ordinary Windows paths, including spaces.
    WritePrivateProfileStringW(L"Dock", L"Count",
        std::to_wstring(g_items.size()).c_str(), g_iniPath.c_str());
    for (size_t i = 0; i < g_items.size(); ++i) {
        std::wstring key = L"Path" + std::to_wstring(i);
        WritePrivateProfileStringW(L"Items", key.c_str(),
            g_items[i].path.c_str(), g_iniPath.c_str());
        key = L"Name" + std::to_wstring(i);
        WritePrivateProfileStringW(L"Items", key.c_str(),
            g_items[i].name.c_str(), g_iniPath.c_str());
    }
    // Remove stale entries after deletions/reordering.
    for (size_t i = g_items.size(); i < 512; ++i) {
        std::wstring key = L"Path" + std::to_wstring(i);
        WritePrivateProfileStringW(L"Items", key.c_str(), nullptr, g_iniPath.c_str());
        key = L"Name" + std::to_wstring(i);
        WritePrivateProfileStringW(L"Items", key.c_str(), nullptr, g_iniPath.c_str());
    }
}

void LoadItems() {
    g_items.clear();
    wchar_t countText[32]{};
    GetPrivateProfileStringW(L"Dock", L"Count", L"0",
        countText, ARRAYSIZE(countText), g_iniPath.c_str());
    int count = std::clamp(_wtoi(countText), 0, 500);
    for (int i = 0; i < count; ++i) {
        wchar_t path[32768]{}, name[1024]{};
        std::wstring key = L"Path" + std::to_wstring(i);
        GetPrivateProfileStringW(L"Items", key.c_str(), L"",
            path, ARRAYSIZE(path), g_iniPath.c_str());
        key = L"Name" + std::to_wstring(i);
        GetPrivateProfileStringW(L"Items", key.c_str(), L"",
            name, ARRAYSIZE(name), g_iniPath.c_str());
        if (path[0]) {
            DockItem item;
            item.path = path;
            const wchar_t* fileName = PathFindFileNameW(path);
            item.name = name[0] && _wcsicmp(name, fileName) != 0
                ? std::wstring(name) : GetName(item.path);
            g_items.push_back(std::move(item));
        }
    }
}

void LayoutDock();

void ApplySettings() {
    int width = Wh_GetIntSetting(L"dockWidth");
    g_dockW = std::clamp(width, 60, 180);
    g_theme = ReadThemeSetting();
    g_blurPercent = std::clamp(Wh_GetIntSetting(L"blurPercent"), 0, 100);
    g_tooltipWidth = std::clamp(Wh_GetIntSetting(L"tooltipWidth"), 140, 420);
    g_tooltipHeight = std::clamp(Wh_GetIntSetting(L"tooltipHeight"), 26, 80);
    g_tooltipFontSize = std::clamp(Wh_GetIntSetting(L"tooltipFontSize"), 9, 24);
    g_cornerRoundness = std::clamp(Wh_GetIntSetting(L"cornerRoundness"), 0, 24);
    g_itemCornerRoundness = std::clamp(
        Wh_GetIntSetting(L"itemCornerRoundness"), 0, 24);
    g_animationTime = std::clamp(Wh_GetIntSetting(L"animationTime"), 0, 1000);
    g_labelDelay = std::clamp(Wh_GetIntSetting(L"labelDelay"), 0, 5000);
    LayoutDock();
    if (g_hwnd) {
        SetWindowPos(g_hwnd, HWND_TOPMOST,
            g_visible ? g_visibleX : g_hiddenX, g_y,
            g_dockW, g_height, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        ApplyBackdrop(g_hwnd);
        ApplyRoundedCorners(g_hwnd);
        CaptureBackdrop(g_hwnd);
        InvalidateRect(g_hwnd, nullptr, TRUE);
    }
}

void LayoutDock() {
    g_screenW = GetSystemMetrics(SM_CXSCREEN);
    g_screenH = GetSystemMetrics(SM_CYSCREEN);
    g_height = std::min(g_screenH - 100,
        std::max(130, static_cast<int>(g_items.size()) * kRowH + 61));
    g_y = (g_screenH - g_height) / 2;
    g_visibleX = g_screenW - g_dockW; // Flush against the right edge; no side gap.
    g_hiddenX = g_screenW - 7;
}

void SetDockVisible(bool show) {
    if (!g_hwnd || g_visible == show) return;

    if (show) {
        RECT now{};
        GetWindowRect(g_hwnd, &now);
        if (now.left >= g_hiddenX) {  // Only when fully hidden.
            CaptureBackdrop(g_hwnd);
            InvalidateRect(g_hwnd, nullptr, FALSE);
        }
    }

    g_visible = show;
    const int targetX = show ? g_visibleX : g_hiddenX;

    if (g_animationTime <= 0) {
        KillTimer(g_hwnd, kAnimationTimer);
        g_animating = false;
        SetWindowPos(g_hwnd, HWND_TOPMOST, targetX, g_y, g_dockW, g_height,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
        InvalidateRect(g_hwnd, nullptr, TRUE);
        return;
    }

    RECT current{};
    GetWindowRect(g_hwnd, &current);
    g_animationStartX = current.left;
    g_animationTargetX = targetX;
    g_animationStartTick = GetTickCount64();
    g_animating = true;
    SetWindowPos(g_hwnd, HWND_TOPMOST, current.left, g_y, g_dockW, g_height,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SetTimer(g_hwnd, kAnimationTimer, 15, nullptr);
}

void AddPath(const std::wstring& path, const std::wstring& name = L"") {
    if (path.empty()) return;
    for (const auto& item : g_items) {
        if (_wcsicmp(item.path.c_str(), path.c_str()) == 0) return;
    }
    DockItem item{path, name.empty() ? GetName(path) : name};
    g_items.push_back(std::move(item));
    SaveItems();
    LayoutDock();
    if (g_hwnd) {
        SetWindowPos(g_hwnd, HWND_TOPMOST, g_visibleX, g_y,
            g_dockW, g_height, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        g_visible = true;
        InvalidateRect(g_hwnd, nullptr, TRUE);
    }
}

void AddWithPicker() {
    wchar_t file[MAX_PATH * 4]{};
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_hwnd;
    ofn.lpstrFile = file;
    ofn.nMaxFile = ARRAYSIZE(file);
    ofn.lpstrTitle = L"Add an application, file, or shortcut";
    ofn.lpstrFilter =
        L"All files and shortcuts (*.*)\0*.*\0"
        L"Applications (*.exe;*.lnk)\0*.exe;*.lnk\0"
        L"All files (*.*)\0*.*\0";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_EXPLORER;
    if (GetOpenFileNameW(&ofn)) AddPath(file);
}

struct AppEntry {
    std::wstring name;
    std::wstring path;
};

std::vector<AppEntry> g_apps;
HWND g_pickerEdit = nullptr, g_pickerList = nullptr;
bool g_pickerOpen = false, g_pickerDone = false;
int g_pickerChoice = -1;

// BHID_EnumItems, defined here because Windhawk's libraries don't export it.
const GUID kEnumItemsHandler = {0x94f60519, 0x2850, 0x4924,
    {0xaa, 0x5a, 0xd1, 0x5e, 0x84, 0x86, 0x80, 0x39}};

// Same app list that Start shows under "All apps".
void LoadApps() {
    g_apps.clear();
    IShellItem* folder = nullptr;
    if (FAILED(SHCreateItemFromParsingName(L"shell:AppsFolder", nullptr,
                                           IID_PPV_ARGS(&folder)))) return;
    IEnumShellItems* items = nullptr;
    if (SUCCEEDED(folder->BindToHandler(nullptr, kEnumItemsHandler,
                                        IID_PPV_ARGS(&items)))) {
        IShellItem* item = nullptr;
        while (items->Next(1, &item, nullptr) == S_OK) {
            PWSTR name = nullptr, id = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) &&
                SUCCEEDED(item->GetDisplayName(SIGDN_PARENTRELATIVEPARSING,
                                               &id))) {
                g_apps.push_back({name,
                    std::wstring(L"shell:AppsFolder\\") + id});
            }
            CoTaskMemFree(name);
            CoTaskMemFree(id);
            item->Release();
        }
        items->Release();
    }
    folder->Release();
    std::sort(g_apps.begin(), g_apps.end(),
        [](const AppEntry& a, const AppEntry& b) {
            return lstrcmpiW(a.name.c_str(), b.name.c_str()) < 0;
        });
}

void FilterApps() {
    wchar_t query[256]{};
    GetWindowTextW(g_pickerEdit, query, ARRAYSIZE(query));
    SendMessageW(g_pickerList, WM_SETREDRAW, FALSE, 0);
    SendMessageW(g_pickerList, LB_RESETCONTENT, 0, 0);
    for (size_t i = 0; i < g_apps.size(); ++i) {
        if (!query[0] || StrStrIW(g_apps[i].name.c_str(), query))
            SendMessageW(g_pickerList, LB_ADDSTRING, 0, static_cast<LPARAM>(i));
    }
    SendMessageW(g_pickerList, LB_SETCURSEL, 0, 0);
    SendMessageW(g_pickerList, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(g_pickerList, nullptr, TRUE);
}

void ChooseSelectedApp() {
    LRESULT sel = SendMessageW(g_pickerList, LB_GETCURSEL, 0, 0);
    if (sel == LB_ERR) return;
    g_pickerChoice = static_cast<int>(
        SendMessageW(g_pickerList, LB_GETITEMDATA, sel, 0));
    g_pickerDone = true;
}

LRESULT CALLBACK PickerProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_COMMAND:
        if ((HWND)lp == g_pickerEdit && HIWORD(wp) == EN_CHANGE) FilterApps();
        if ((HWND)lp == g_pickerList && HIWORD(wp) == LBN_DBLCLK)
            ChooseSelectedApp();
        return 0;
    case WM_MEASUREITEM:
        reinterpret_cast<MEASUREITEMSTRUCT*>(lp)->itemHeight = 40;
        return TRUE;
    case WM_DRAWITEM: {
        auto* d = reinterpret_cast<DRAWITEMSTRUCT*>(lp);
        const size_t i = static_cast<size_t>(d->itemData);
        if (d->itemID == static_cast<UINT>(-1) || i >= g_apps.size())
            return TRUE;
        const bool selected = (d->itemState & ODS_SELECTED) != 0;
        FillRect(d->hDC, &d->rcItem,
            GetSysColorBrush(selected ? COLOR_HIGHLIGHT : COLOR_WINDOW));
        DrawShellIcon(d->hDC, g_apps[i].path, d->rcItem.left + 8,
                      d->rcItem.top + 4, 32);
        RECT text = d->rcItem;
        text.left += 50;
        SetBkMode(d->hDC, TRANSPARENT);
        SetTextColor(d->hDC,
            GetSysColor(selected ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOWTEXT));
        HGDIOBJ old = SelectObject(d->hDC, GetStockObject(DEFAULT_GUI_FONT));
        DrawTextW(d->hDC, g_apps[i].name.c_str(), -1, &text,
            DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
        SelectObject(d->hDC, old);
        return TRUE;
    }
    case WM_CLOSE:
        g_pickerDone = true;
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void AddFromAppList() {
    if (g_pickerOpen) return;
    g_pickerOpen = true;
    g_pickerDone = false;
    g_pickerChoice = -1;
    LoadApps();

    static const wchar_t className[] = L"WindowsSideDockAppPicker";
    HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = PickerProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    wc.lpszClassName = className;
    RegisterClassExW(&wc);

    const int width = 420, height = 540;
    HWND picker = CreateWindowExW(WS_EX_TOPMOST, className,
        L"Add an app (type to search)", WS_CAPTION | WS_SYSMENU,
        (g_screenW - width) / 2, (g_screenH - height) / 2, width, height,
        nullptr, nullptr, instance, nullptr);
    if (picker) {
        RECT rc{};
        GetClientRect(picker, &rc);
        g_pickerEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
            WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
            8, 8, rc.right - 16, 28, picker, nullptr, instance, nullptr);
        g_pickerList = CreateWindowExW(WS_EX_CLIENTEDGE, L"LISTBOX", L"",
            WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_NOTIFY |
            LBS_OWNERDRAWFIXED | LBS_NOINTEGRALHEIGHT,
            8, 44, rc.right - 16, rc.bottom - 52, picker, nullptr,
            instance, nullptr);
        SendMessageW(g_pickerEdit, WM_SETFONT,
            (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);
        FilterApps();
        ShowWindow(picker, SW_SHOW);
        SetForegroundWindow(picker);
        SetFocus(g_pickerEdit);

        MSG msg{};
        while (!g_pickerDone) {
            if (GetMessageW(&msg, nullptr, 0, 0) <= 0) {
                PostQuitMessage(static_cast<int>(msg.wParam));
                break;
            }
            if (msg.message == WM_KEYDOWN &&
                (msg.hwnd == g_pickerEdit || msg.hwnd == g_pickerList)) {
                if (msg.wParam == VK_ESCAPE) break;
                if (msg.wParam == VK_RETURN) {
                    ChooseSelectedApp();
                    continue;
                }
                if (msg.wParam == VK_UP || msg.wParam == VK_DOWN ||
                    msg.wParam == VK_PRIOR || msg.wParam == VK_NEXT)
                    msg.hwnd = g_pickerList;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        DestroyWindow(picker);
    }
    g_pickerOpen = false;
    if (g_pickerChoice >= 0 &&
        g_pickerChoice < static_cast<int>(g_apps.size())) {
        AddPath(g_apps[g_pickerChoice].path, g_apps[g_pickerChoice].name);
    }
}

void ShowAddMenu(POINT pt) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, 1, L"Add app...");
    AppendMenuW(menu, MF_STRING, 2, L"Add file or shortcut...");
    SetForegroundWindow(g_hwnd);
    int cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
        pt.x, pt.y, 0, g_hwnd, nullptr);
    DestroyMenu(menu);
    if (cmd == 1) AddFromAppList();
    else if (cmd == 2) AddWithPicker();
}

void LaunchItem(const DockItem& item, bool elevated = false) {
    if (item.path.find(L"!") != std::wstring::npos &&
        item.path.find(L"\\") == std::wstring::npos) {
        // Store app AUMID: package-family!ApplicationId
        std::wstring target = L"shell:AppsFolder\\" + item.path;
        ShellExecuteW(nullptr, L"open", target.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        return;
    }
    ShellExecuteW(nullptr, elevated ? L"runas" : L"open",
        item.path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

void ShowContextMenu(int index, POINT pt) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, 1, L"Open");
    AppendMenuW(menu, MF_STRING, 2, L"Open as administrator");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 3, L"Remove from dock");
    g_contextIndex = index;
    SetForegroundWindow(g_hwnd);
    int cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
        pt.x, pt.y, 0, g_hwnd, nullptr);
    DestroyMenu(menu);
    if (index < 0 || index >= static_cast<int>(g_items.size())) return;
    if (cmd == 1) LaunchItem(g_items[index]);
    else if (cmd == 2) LaunchItem(g_items[index], true);
    else if (cmd == 3) {
        g_items.erase(g_items.begin() + index);
        SaveItems();
        LayoutDock();
        SetWindowPos(g_hwnd, HWND_TOPMOST,
            g_visible ? g_visibleX : g_hiddenX, g_y, g_dockW, g_height,
            SWP_NOACTIVATE);
        InvalidateRect(g_hwnd, nullptr, TRUE);
    }
}

void DrawTextCentered(HDC dc, const std::wstring& text, RECT rc,
                      COLORREF color, int size, bool bold) {
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    HFONT font = CreateFontW(size, 0, 0, 0, bold ? FW_SEMIBOLD : FW_NORMAL,
        FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    HFONT old = (HFONT)SelectObject(dc, font);
    DrawTextW(dc, text.c_str(), -1, &rc, DT_CENTER | DT_VCENTER |
        DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(dc, old);
    DeleteObject(font);
}

void DrawIconForPath(HDC dc, const std::wstring& path, int x, int y) {
    if (DrawShellIcon(dc, path, x, y, kIcon)) return;
    SHFILEINFOW sfi{};
    DWORD_PTR result = SHGetFileInfoW(path.c_str(), 0, &sfi, sizeof(sfi),
        SHGFI_ICON | SHGFI_LARGEICON);
    if (result && sfi.hIcon) {
        DrawIconEx(dc, x, y, sfi.hIcon, kIcon, kIcon, 0, nullptr, DI_NORMAL);
        DestroyIcon(sfi.hIcon);
    } else {
        DrawTextCentered(dc, L"?", {x, y, x + kIcon, y + kIcon},
            RGB(255,255,255), 25, true);
    }
}

int ItemsStartTop() {
    // Center the complete icon group in the space above the Add button.
    const int addTop = std::max(8, g_height - 48);
    const int areaTop = 8;
    const int areaBottom = addTop - 8;
    const int itemsHeight = static_cast<int>(g_items.size()) * kRowH - 3;
    const int freeSpace = areaBottom - areaTop - itemsHeight;
    return areaTop + std::max(0, freeSpace / 2);
}

void ShadeRect(HDC dc, RECT rc) {
    const BYTE kShade = 80;  // 0 = invisible, 255 = solid black.
    HDC shade = CreateCompatibleDC(dc);
    HBITMAP pixel = CreateCompatibleBitmap(dc, 1, 1);
    HGDIOBJ oldPixel = SelectObject(shade, pixel);
    SetPixelV(shade, 0, 0, RGB(0, 0, 0));
    BLENDFUNCTION blend{AC_SRC_OVER, 0, kShade, 0};
    AlphaBlend(dc, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top,
               shade, 0, 0, 1, 1, blend);
    SelectObject(shade, oldPixel);
    DeleteObject(pixel);
    DeleteDC(shade);
}

void PaintDock(HWND hwnd) {
    PAINTSTRUCT ps{};
    HDC dc = BeginPaint(hwnd, &ps);
    RECT client{};
    GetClientRect(hwnd, &client);

    HDC draw = CreateCompatibleDC(dc);
    HBITMAP bmp = CreateCompatibleBitmap(dc,
        std::max<LONG>(1, client.right),
        std::max<LONG>(1, client.bottom));
    HBITMAP oldBmp = (HBITMAP)SelectObject(draw, bmp);

    if (g_theme != DockTheme::Solid && g_backdrop) {
        HDC back = CreateCompatibleDC(dc);
        HGDIOBJ oldBack = SelectObject(back, g_backdrop);
        StretchBlt(draw, 0, 0, client.right, client.bottom,
                   back, 0, 0, g_backdropW, g_backdropH, SRCCOPY);
        SelectObject(back, oldBack);
        DeleteDC(back);
    } else {
        HBRUSH bg = CreateSolidBrush(RGB(29, 31, 39));
        FillRect(draw, &client, bg);
        DeleteObject(bg);
    }

    // No outer border: the Acrylic/blur material itself forms the dock surface.

    for (int i = 0; i < static_cast<int>(g_items.size()); ++i) {
        int top = ItemsStartTop() + i * kRowH;
        RECT row{5, top, g_dockW - 5, top + kRowH - 3};
        if (i == g_hover) {
            HBRUSH hover = CreateSolidBrush(RGB(68, 74, 91));
            HPEN hoverPen = CreatePen(PS_SOLID, 1, RGB(68, 74, 91));
            HPEN prevPen = (HPEN)SelectObject(draw, hoverPen);
            HBRUSH prevBrush = (HBRUSH)SelectObject(draw, hover);
            RoundRect(draw, row.left, row.top, row.right, row.bottom, g_itemCornerRoundness * 2, g_itemCornerRoundness * 2);
            SelectObject(draw, prevBrush);
            SelectObject(draw, prevPen);
            DeleteObject(hover);
            DeleteObject(hoverPen);
        }
        int ix = (g_dockW - kIcon) / 2;
        DrawIconForPath(draw, g_items[i].path, ix, top + (kRowH - 3 - kIcon) / 2);
    }

    int addTop = static_cast<int>(
        std::max<LONG>(8, client.bottom - 48)
    );
    RECT addRc{12, addTop, g_dockW - 12, addTop + 40};
    // Translucent dark button: the dock background shows through it.
    {
        HRGN shape = CreateRoundRectRgn(addRc.left, addRc.top,
            addRc.right + 1, addRc.bottom + 1,
            g_itemCornerRoundness * 2, g_itemCornerRoundness * 2);
        const int saved = SaveDC(draw);
        SelectClipRgn(draw, shape);
        ShadeRect(draw, addRc);
        RestoreDC(draw, saved);
        DeleteObject(shape);
    }
    DrawTextCentered(draw, L"+", addRc, RGB(255,255,255), 28, false);

    BitBlt(dc, 0, 0, client.right, client.bottom, draw, 0, 0, SRCCOPY);
    SelectObject(draw, oldBmp);
    DeleteObject(bmp);
    DeleteDC(draw);
    EndPaint(hwnd, &ps);
}

int HitItem(POINT p) {
    for (int i = 0; i < static_cast<int>(g_items.size()); ++i) {
        int top = ItemsStartTop() + i * kRowH;
        if (p.y >= top && p.y < top + kRowH - 3) return i;
    }
    return -1;
}

HBITMAP g_labelBack = nullptr;

HFONT CreateLabelFont(HWND hwnd) {
    return CreateFontW(
        -MulDiv(g_tooltipFontSize, GetDpiForWindow(hwnd), 96),
        0, 0, 0, FW_MEDIUM, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
}

LRESULT CALLBACK DockTooltipProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(hwnd, &ps);
        RECT rc{};
        GetClientRect(hwnd, &rc);

        if (g_theme != DockTheme::Solid && g_labelBack) {
            HDC back = CreateCompatibleDC(dc);
            HGDIOBJ old = SelectObject(back, g_labelBack);
            BitBlt(dc, 0, 0, rc.right, rc.bottom, back, 0, 0, SRCCOPY);
            SelectObject(back, old);
            DeleteDC(back);
        } else {
            HBRUSH bg = CreateSolidBrush(RGB(29, 31, 39));
            FillRect(dc, &rc, bg);
            DeleteObject(bg);
        }
        ShadeRect(dc, rc);

        if (g_tooltipItem >= 0 && g_tooltipItem < static_cast<int>(g_items.size())) {
            const int insetX = std::max(8, g_tooltipFontSize);
            RECT textRc{insetX, 3, rc.right - insetX, rc.bottom - 3};
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(248, 249, 252));
            HFONT font = CreateLabelFont(hwnd);
            HFONT oldFont = (HFONT)SelectObject(dc, font);
            DrawTextW(dc, g_items[g_tooltipItem].name.c_str(), -1, &textRc,
                      DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
            SelectObject(dc, oldFont);
            DeleteObject(font);
        }
        EndPaint(hwnd, &ps);
        return 0;
    }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void UpdateDockTooltip(int itemIndex) {
    if (itemIndex < 0 || itemIndex >= static_cast<int>(g_items.size())) {
        g_tooltipItem = -1;
        if (g_tooltipWnd) ShowWindow(g_tooltipWnd, SW_HIDE);
        return;
    }

    if (!g_tooltipWnd) {
        static const wchar_t className[] = L"WindowsSideDockHoverTooltip";
        WNDCLASSEXW wc{sizeof(wc)};
        wc.lpfnWndProc = DockTooltipProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = className;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        RegisterClassExW(&wc);

        g_tooltipWnd = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            className, L"", WS_POPUP,
            0, 0, 240, 38, nullptr, nullptr,
            GetModuleHandleW(nullptr), nullptr);
    }
    if (!g_tooltipWnd) return;
    g_tooltipItem = itemIndex;

    RECT dock{};
    GetWindowRect(g_hwnd, &dock);
    const int rowTop = ItemsStartTop() + itemIndex * kRowH;
    const int inset = std::max(8, g_tooltipFontSize);
    HDC measureDc = GetDC(g_tooltipWnd);
    HFONT measureFont = CreateLabelFont(g_tooltipWnd);
    HGDIOBJ previous = SelectObject(measureDc, measureFont);
    SIZE textSize{};
    GetTextExtentPoint32W(measureDc, g_items[itemIndex].name.c_str(),
        static_cast<int>(g_items[itemIndex].name.size()), &textSize);
    SelectObject(measureDc, previous);
    DeleteObject(measureFont);
    ReleaseDC(g_tooltipWnd, measureDc);
    const int tooltipWidth = std::min(
        static_cast<int>(textSize.cx) + inset * 2 + 2, g_tooltipWidth);
    const int tooltipHeight = g_tooltipHeight;
    int x = dock.left - tooltipWidth - 12;
    int y = dock.top + rowTop + (kRowH - tooltipHeight) / 2;

    // Keep the tooltip within the current monitor's work area.
    HMONITOR monitor = MonitorFromWindow(g_hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    if (GetMonitorInfoW(monitor, &mi)) {
        x = static_cast<int>(std::max<LONG>(
            mi.rcWork.left, static_cast<LONG>(x)));
        y = static_cast<int>(std::clamp<LONG>(
            static_cast<LONG>(y),
            mi.rcWork.top,
            std::max<LONG>(
                mi.rcWork.top,
                mi.rcWork.bottom - static_cast<LONG>(tooltipHeight))));
    }

    // Take the picture while the label is hidden, so it isn't in it.
    if (IsWindowVisible(g_tooltipWnd)) {
        ShowWindow(g_tooltipWnd, SW_HIDE);
        DwmFlush();
    }
    if (g_labelBack) DeleteObject(g_labelBack);
    g_labelBack = g_theme == DockTheme::Solid ? nullptr
        : MakeSnapshot(x, y, tooltipWidth, tooltipWidth, tooltipHeight);

    SetWindowPos(g_tooltipWnd, HWND_TOPMOST, x, y,
                 tooltipWidth, tooltipHeight,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    ApplyTooltipCorners(g_tooltipWnd);
    InvalidateRect(g_tooltipWnd, nullptr, TRUE);
}

LRESULT CALLBACK DockProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_APP_RELOAD:
        ApplySettings();
        return 0;
    case WM_SIZE:
        ApplyRoundedCorners(hwnd);
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    case WM_ERASEBKGND:
        // Do not erase over DWM-provided material backgrounds.
        return 1;
    case WM_PAINT:
        PaintDock(hwnd);
        return 0;
    case WM_MOUSEMOVE: {
        KillTimer(hwnd, kHideTimer);
        g_hidePending = false;
        POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        int h = HitItem(p);
        if (h != g_hover) {
            g_hover = h;
            g_hoverStartTick = GetTickCount64();
            UpdateDockTooltip(-1);
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
        TrackMouseEvent(&tme);
        return 0;
    }
    case WM_MOUSELEAVE: {
        POINT cursor{};
        GetCursorPos(&cursor);
        RECT tipRect{};
        const bool overTooltip = g_tooltipWnd &&
            IsWindowVisible(g_tooltipWnd) &&
            GetWindowRect(g_tooltipWnd, &tipRect) &&
            PtInRect(&tipRect, cursor);
        if (!overTooltip) {
            g_hover = -1;
            g_hoverStartTick = 0;
            UpdateDockTooltip(-1);
            InvalidateRect(hwnd, nullptr, FALSE);
            if (!g_hidePending) {
                SetTimer(hwnd, kHideTimer, 650, nullptr);
                g_hidePending = true;
            }
        }
        return 0;
    }
    case WM_LBUTTONUP: {
        POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        if (p.y >= g_height - 52) {
            ClientToScreen(hwnd, &p);
            ShowAddMenu(p);
        } else {
            int i = HitItem(p);
            if (i >= 0 && i < static_cast<int>(g_items.size()))
                LaunchItem(g_items[i]);
        }
        return 0;
    }
    case WM_RBUTTONUP: {
        POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        int i = HitItem(p);
        if (i >= 0) {
            ClientToScreen(hwnd, &p);
            ShowContextMenu(i, p);
        }
        return 0;
    }
    case WM_DROPFILES: {
        HDROP drop = (HDROP)wp;
        UINT n = DragQueryFileW(drop, 0xFFFFFFFF, nullptr, 0);
        for (UINT i = 0; i < n; ++i) {
            UINT len = DragQueryFileW(drop, i, nullptr, 0);
            std::wstring path(len + 1, L'\0');
            DragQueryFileW(drop, i, path.data(), len + 1);
            path.resize(len);
            AddPath(path);
        }
        DragFinish(drop);
        return 0;
    }
    case WM_TIMER:
        if (wp == kAnimationTimer) {
            if (!g_animating) {
                KillTimer(hwnd, kAnimationTimer);
                return 0;
            }

            const ULONGLONG elapsed = GetTickCount64() - g_animationStartTick;
            const double linear = std::min(
                1.0, static_cast<double>(elapsed) /
                     static_cast<double>(std::max(1, g_animationTime)));
            // Smooth ease-out cubic for a natural slide.
            const double progress = 1.0 - (1.0 - linear) *
                                           (1.0 - linear) * (1.0 - linear);
            const int x = static_cast<int>(
                g_animationStartX +
                (g_animationTargetX - g_animationStartX) * progress);

            SetWindowPos(hwnd, HWND_TOPMOST, x, g_y, g_dockW, g_height,
                         SWP_NOACTIVATE | SWP_SHOWWINDOW);

            if (linear >= 1.0) {
                g_animating = false;
                KillTimer(hwnd, kAnimationTimer);
                SetWindowPos(hwnd, HWND_TOPMOST, g_animationTargetX, g_y,
                             g_dockW, g_height,
                             SWP_NOACTIVATE | SWP_SHOWWINDOW);
            }
            return 0;
        } else if (wp == kPollTimer) {
            // Keep the hidden sliver in step with whatever is on screen now.
            static ULONGLONG lastSliverRefresh = 0;
            if (!g_visible && !g_animating && g_theme != DockTheme::Solid &&
                GetTickCount64() - lastSliverRefresh >= 300) {
                lastSliverRefresh = GetTickCount64();
                CaptureBackdrop(hwnd, true);
                InvalidateRect(hwnd, nullptr, FALSE);
            }

            POINT p{};
            GetCursorPos(&p);

            // Keep hover state synchronized with the real screen cursor.
            // WM_MOUSELEAVE can be missed on non-activating/topmost popup
            // windows, leaving the last item visually highlighted.
            int currentHover = -1;
            RECT dockRect{};
            GetWindowRect(hwnd, &dockRect);
            if (g_visible && PtInRect(&dockRect, p)) {
                POINT clientPoint = p;
                ScreenToClient(hwnd, &clientPoint);
                currentHover = HitItem(clientPoint);
            } else if (g_tooltipWnd && IsWindowVisible(g_tooltipWnd)) {
                RECT tipRect{};
                if (GetWindowRect(g_tooltipWnd, &tipRect) &&
                    PtInRect(&tipRect, p)) {
                    currentHover = g_hover; // Keep label open while cursor is on it.
                }
            }
            if (currentHover != g_hover) {
                g_hover = currentHover;
                g_hoverStartTick = currentHover >= 0 ? GetTickCount64() : 0;
                UpdateDockTooltip(-1);
                InvalidateRect(hwnd, nullptr, FALSE);
            }

            // Show the floating label only after the configured hover delay.
            if (g_hover >= 0 && g_tooltipItem != g_hover &&
                GetTickCount64() - g_hoverStartTick >=
                    static_cast<ULONGLONG>(g_labelDelay)) {
                UpdateDockTooltip(g_hover);
            }

            const bool atDockEdge = p.x >= g_screenW - 3 &&
                p.y >= g_y && p.y < g_y + g_height;
            if (atDockEdge) {
                SetDockVisible(true);
                KillTimer(hwnd, kHideTimer);
                g_hidePending = false;
            } else if (g_visible && !g_dragging) {
                RECT r{};
                GetWindowRect(hwnd, &r);
                if (!PtInRect(&r, p)) {
                    if (!IsWindowVisible(hwnd)) return 0;
                    if (!g_hidePending) {
                        SetTimer(hwnd, kHideTimer, 650, nullptr);
                        g_hidePending = true;
                    }
                } else if (g_hidePending) {
                    KillTimer(hwnd, kHideTimer);
                    g_hidePending = false;
                }
            }
        } else if (wp == kHideTimer) {
            POINT p{};
            RECT r{};
            GetCursorPos(&p);
            GetWindowRect(hwnd, &r);
            const bool atDockEdge = p.x >= g_screenW - 3 &&
                p.y >= g_y && p.y < g_y + g_height;
            if (!PtInRect(&r, p) && !atDockEdge) {
                if (g_hover != -1) {
                    g_hover = -1;
                    g_hoverStartTick = 0;
                    UpdateDockTooltip(-1);
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
                SetDockVisible(false);
            }
            KillTimer(hwnd, kHideTimer);
            g_hidePending = false;
        }
        return 0;
    case WM_DISPLAYCHANGE:
        LayoutDock();
        SetWindowPos(hwnd, HWND_TOPMOST, g_visible ? g_visibleX : g_hiddenX,
            g_y, g_dockW, g_height, SWP_NOACTIVATE);
        return 0;
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        KillTimer(hwnd, kAnimationTimer);
        g_animating = false;
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

DWORD WINAPI DockThread(void*) {
    g_uiThreadId = GetCurrentThreadId();
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    g_comInitialized = SUCCEEDED(hr);

    g_iniPath = GetConfigPath();
    LoadItems();
    g_dockW = std::clamp(Wh_GetIntSetting(L"dockWidth"), 60, 180);
    g_theme = ReadThemeSetting();
    g_blurPercent = std::clamp(Wh_GetIntSetting(L"blurPercent"), 0, 100);
    LayoutDock();

    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = DockProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    // No class background brush: a black brush can show through at the
    // rounded DWM/acrylic corners during theme changes or repainting.
    wc.hbrBackground = nullptr;
    wc.lpszClassName = kClassName;
    RegisterClassExW(&wc);

    g_hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
        WS_EX_ACCEPTFILES,
        kClassName, L"Windows Side Dock", WS_POPUP,
        g_hiddenX, g_y, g_dockW, g_height,
        nullptr, nullptr, wc.hInstance, nullptr);

    if (g_hwnd) {
        // Keep the dock client area opaque. Extending the DWM glass frame
        // across the entire popup can make GDI-painted backgrounds disappear
        // against the desktop on some Windows builds, leaving only icons visible.
        // Solid paints an opaque background; material themes leave it to DWM.
        ApplyBackdrop(g_hwnd);
        // Apply the same adjustable clipping region in every theme.
        ApplyRoundedCorners(g_hwnd);

        DragAcceptFiles(g_hwnd, TRUE);
        CaptureBackdrop(g_hwnd);
        ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
        ApplyBackdrop(g_hwnd);
        ApplyRoundedCorners(g_hwnd);
        SetTimer(g_hwnd, kPollTimer, 70, nullptr);

        MSG msg{};
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        g_hwnd = nullptr;
    }

    if (g_backdrop) {
        DeleteObject(g_backdrop);
        g_backdrop = nullptr;
    }
    for (auto& icon : g_icons) DeleteObject(icon.second);
    g_icons.clear();
    if (g_comInitialized) CoUninitialize();
    return 0;
}
} // namespace

BOOL WhTool_ModInit() {
    g_thread = CreateThread(nullptr, 0, DockThread, nullptr, 0, nullptr);
    return g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    if (g_hwnd) PostMessageW(g_hwnd, WM_APP_RELOAD, 0, 0);
}

void WhTool_ModUninit() {
    if (g_tooltipWnd) {
        DestroyWindow(g_tooltipWnd);
        g_tooltipWnd = nullptr;
    }
    if (g_hwnd) PostMessageW(g_hwnd, WM_CLOSE, 0, 0);
    if (g_thread) {
        WaitForSingleObject(g_thread, 3000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}
