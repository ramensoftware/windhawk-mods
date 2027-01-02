// ==WindhawkMod==
// @id minimize-everywhere
// @name Minimize everywhere
// @description Create invisible, configurable click zones around your taskbar to show the desktop and restore your windows.
// @version 1.10
// @author alisonrsrs
// @github https://github.com/alisonrsrs
// @homepage https://github.com/alisonrsrs/minimize-everywhere
// @include explorer.exe
// @architecture x86-64
// @compilerOptions -lole32 -luuid -lgdi32 -ldwmapi -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Minimize everywhere

Turn empty space around your taskbar into invisible shortcuts for **Show desktop**. Click inside a selected area to minimize your windows and reveal the desktop. Click again to restore them.

This mod was designed to be used with [Windows 11 Taskbar Styler](https://windhawk.net/mods/windows-11-taskbar-styler) themes that crop the taskbar into a floating dock, leaving empty space around it, but it does not require Taskbar Styler.

![Minimize everywhere demonstration](https://raw.githubusercontent.com/alisonrsrs/minimize-everywhere/main/assets/demo-v1.9.webp)

## How to use

![Area selection demonstration](https://raw.githubusercontent.com/alisonrsrs/minimize-everywhere/main/assets/area-selection-v1.8.webp)

The mod creates invisible buttons over your confirmed taskbar areas automatically, without another mod or a click-through setting. Use Windhawk's standard enable/disable control to activate or deactivate the mod.

With the mod enabled in Windhawk:

On first use, the area selector opens automatically once. Cancel or Esc closes it without activating new areas. It will not reopen automatically after cancellation, settings changes, or restarting Explorer. Use the selection shortcut below to open it again. Existing confirmed selections remain active when you cancel edits.

1. Move the pointer to the monitor you want to configure and press **Ctrl + Alt + F8** to open the area selector. This is the default shortcut; you can change it in the mod's **Settings**.
2. Drag a rectangle over each empty taskbar area you want to use. Selection is limited to the white taskbar frame, including its upper edge; blue outlines show the selected areas. Use **Enable on wallpaper** for clicks elsewhere on the desktop. Keep your selections away from taskbar icons, Start, search, the clock, and other controls.
3. Click **Confirm** to save and activate the selected areas, or **Cancel** to discard the current edits. **Reset** clears the draft selection. **Backspace** removes the last rectangle.
4. Click inside a saved area to show the desktop. Click again to restore the windows.
5. Press **Ctrl + Alt + F7** to preview the saved areas. Press it again to hide the preview early. This shortcut can also be changed in **Settings**.

A fresh installation is inactive until at least one area is selected and confirmed. Resetting and confirming an empty selection disables the click action. Turn on **Enable on wallpaper** to activate all empty wallpaper. Invisible taskbar buttons intercept clicks inside their selected rectangles, so select empty taskbar space only. Outside those rectangles, taskbar controls and desktop icons retain their own actions. Whole-wallpaper activation does not create taskbar buttons without confirmed areas. Dragging a selection rectangle does not trigger Show desktop.

In **Clicked monitor only** mode, the mod restores the windows minimized by its previous click on that monitor. Windows that were already minimized are excluded.

### Install from Windhawk

1. Download and install [Windhawk](https://windhawk.net/).
2. Open Windhawk and select **Explore**.
3. Search for **Minimize everywhere**.
4. Open the mod and click **Install**.

## Key Features

- **Invisible click areas.** Turn selected empty wallpaper into shortcuts to show the desktop and restore your windows.
- **Visual area selection.** Draw multiple rectangles, review their outlines, and confirm them together.
- **Resolution-aware areas.** Saved areas follow the monitor dimensions. Areas selected within the bottom taskbar strip also follow its height.
- **Monitor scope.** Apply the action to all monitors or only to the monitor you click.
- **Fullscreen protection.** Activation is blocked by default while a visible fullscreen application is detected.
- **Configurable gestures.** Choose left or right click, with an optional keyboard modifier.
- **Area preview.** Temporarily display rounded outlines with a custom HEX color and independent frame and fill opacity.

## Related mods

[Click on empty taskbar space](https://windhawk.net/mods/taskbar-empty-space-clicks) configures actions on the taskbar window. Minimize everywhere receives clicks on selected desktop wallpaper and uses its own invisible buttons for selected taskbar areas. The latter work with click-through disabled and do not alter taskbar input windows or clipping. Its visual editor supports multiple arbitrary, resolution-aware regions across monitors and a configurable preview. This submission keeps a focused Show desktop action with a region editor, stored monitor-relative layouts, previews, and owned invisible taskbar buttons. Adding this to the existing multi-action mod would introduce that separate configuration and persistence workflow. Such an extension is technically possible; keeping this focused workflow separate is a scope and maintenance proposal for the maintainer to assess.

[Win+D per monitor](https://windhawk.net/mods/win-d-per-monitor) provides a keyboard-based, per-monitor desktop action. The clicked-monitor setting here applies that scope to the user-defined wallpaper click areas.

Invisible taskbar buttons are owned by this mod and do not modify the taskbar region, subclass InputHost windows, or read another mod's settings. They implement Show desktop shortcuts, not general click-through to other applications. They hide while editing or while fullscreen protection is active, and follow confirmed areas after monitor layout changes. Taskbar buttons are part of the mod's standard behavior and are removed when you disable the mod in Windhawk.

## Configuration

Change these options in the mod's **Settings** tab and click **Save** to apply them. Invisible buttons are built in and activate after you confirm taskbar areas; use Windhawk's standard mod control to enable or disable the mod. The selector is limited to the taskbar frame. **Enable on wallpaper** separately enables clicks on empty desktop wallpaper.

| Setting | Default | Description |
| --- | --- | --- |
| Open area selector | Ctrl + Alt + F8 | Opens the selector for taskbar areas. Change the shortcut using Ctrl, Alt, Shift, or Win with F1 through F12. |
| Enable on wallpaper | Off | Minimize your windows by clicking empty wallpaper on the desktop. Click again to restore them. |
| Monitor scope | All monitors | Show or restore windows across all monitors, or choose Clicked monitor only. The clicked-monitor mode restores windows minimized by the previous click and excludes windows that were already minimized. |
| Allow activation with fullscreen apps | Off | By default, activation and previews are blocked while a fullscreen app is visible. Enabling this also permits invisible taskbar buttons over fullscreen content. **Warning: this may cause problems in games, including FPS games.** |
| Activation mouse button | Left click | Choose Left click or Right click to trigger Show desktop in selected areas and, when enabled, on desktop wallpaper. |
| Activation modifier | None | Choose None, Ctrl, Alt, Shift, or Ctrl + Alt. Hold the selected modifier combination while clicking. |
| Preview click areas shortcut | Ctrl + Alt + F7 | Shows the saved areas without opening the editor. Press again to hide. Change the shortcut using Ctrl, Alt, Shift, or Win with F1 through F12. |
| Preview duration (seconds) | 5 | Automatically hides a temporary preview after 1–30 seconds. Ignored when Always show preview is on. |
| Always show preview | Off | Keeps saved areas visible. Previews hide while editing or while fullscreen protection is active, and follow display layout changes. |
| Preview color (HEX) | #FFFFFF | Frame and fill color in #RRGGBB format. The default is white. |
| Frame opacity (%) | 100 | Preview frame opacity from 0 (transparent) to 100 (opaque). |
| Fill opacity (%) | 10 | Preview fill opacity from 0 (transparent) to 100 (opaque), independent of the frame. |
| Preview corner radius | 12 | Corner radius from 0 to 200 screen pixels. Use 0 for square corners. |

## License

MIT. See [LICENSE](https://github.com/alisonrsrs/minimize-everywhere/blob/main/LICENSE).

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- selectionHotkey: Ctrl+Alt+F8
  $name: Open area selector
  $description: "Enter a shortcut, such as Ctrl+Alt+F8 or Ctrl+Shift+F9, then save. Use Ctrl, Alt, Shift or Win with F1 through F12."
- wholeWallpaper: false
  $name: Enable on wallpaper
  $description: Minimize your windows by clicking empty wallpaper on the desktop. Click again to restore them.
- monitorScope: all
  $name: Monitor scope
  $options:
  - all: All monitors
  - clicked: Clicked monitor only
  $description: A second click restores the windows minimized by the first click. In clicked-monitor mode, windows are assigned by the monitor containing most of the window.
- allowFullscreen: false
  $name: Allow activation with fullscreen apps
  $description: "Warning: enabling this permits invisible taskbar buttons over fullscreen games and videos and may cause problems in some games, including FPS games. By default, activation and previews are blocked while a fullscreen app is visible."
- mouseButton: left
  $name: Activation mouse button
  $options:
  - left: Left click
  - right: Right click
- clickModifier: none
  $name: Activation modifier
  $options:
  - none: None
  - ctrl: Ctrl
  - alt: Alt
  - shift: Shift
  - ctrlAlt: Ctrl + Alt
- previewHotkey: Ctrl+Alt+F7
  $name: Preview click areas shortcut
  $description: "Shows rounded outlines without entering the editor. Press again to hide. Use Ctrl, Alt, Shift or Win with F1 through F12."
- previewSeconds: 5
  $name: Preview duration (seconds)
  $description: From 1 to 30 seconds. Ignored when Always show preview is enabled.
- previewAlwaysVisible: false
  $name: Always show preview
  $description: Keep the saved click areas visible until this option is turned off. Previews are hidden while editing or while fullscreen protection is active.
- previewColor: "#FFFFFF"
  $name: Preview color (HEX)
  $description: "Use #RRGGBB. The default is white (#FFFFFF)."
- frameOpacity: 100
  $name: Frame opacity (%)
  $description: 0 is fully transparent. 100 is fully opaque.
- fillOpacity: 10
  $name: Fill opacity (%)
  $description: 0 is fully transparent. 100 is fully opaque.
- cornerRadius: 12
  $name: Preview corner radius
  $description: From 0 to 200 screen pixels. Use 0 for square corners.
*/
// ==/WindhawkModSettings==
#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <shldisp.h>
#include <shobjidl.h>
#include <windowsx.h>
#include <windhawk_utils.h>
#include <atomic>
#include <memory>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cwctype>
#include <string>
#include <vector>

static std::wstring SettingText(PCWSTR key) {
    PCWSTR value = Wh_GetStringSetting(key);
    std::wstring result = value ? value : L"";
    if (value)
        Wh_FreeStringSetting(value);
    return result;
}

struct Options {
    bool wholeWallpaper = false;
    bool clickedMonitor = false, allowFullscreen = false, rightClick = false,
         previewAlwaysVisible = false;
    UINT modifier = 0;
    int previewSeconds = 5, frameAlpha = 255, fillAlpha = 26, radius = 12;
    COLORREF color = RGB(255, 255, 255);
};
static Options options;

static bool ParseHexColor(const std::wstring& value, COLORREF& color) {
    if (value.size() != 7 || value[0] != L'#')
        return false;
    unsigned rgb = 0;
    for (size_t i = 1; i < value.size(); ++i) {
        wchar_t c = towupper(value[i]);
        int digit = c >= L'0' && c <= L'9'   ? c - L'0'
                    : c >= L'A' && c <= L'F' ? c - L'A' + 10
                                             : -1;
        if (digit < 0)
            return false;
        rgb = (rgb << 4) | digit;
    }
    color = RGB((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255);
    return true;
}

static void LoadOptions() {
    options = Options{};
    options.wholeWallpaper = Wh_GetIntSetting(L"wholeWallpaper") != 0;
    options.clickedMonitor = SettingText(L"monitorScope") == L"clicked";
    options.allowFullscreen = Wh_GetIntSetting(L"allowFullscreen") != 0;
    options.rightClick = SettingText(L"mouseButton") == L"right";
    auto modifier = SettingText(L"clickModifier");
    if (modifier == L"ctrl")
        options.modifier = MOD_CONTROL;
    else if (modifier == L"alt")
        options.modifier = MOD_ALT;
    else if (modifier == L"shift")
        options.modifier = MOD_SHIFT;
    else if (modifier == L"ctrlAlt")
        options.modifier = MOD_CONTROL | MOD_ALT;
    options.previewSeconds =
        std::clamp(Wh_GetIntSetting(L"previewSeconds"), 1, 30);
    options.previewAlwaysVisible =
        Wh_GetIntSetting(L"previewAlwaysVisible") != 0;
    options.frameAlpha =
        MulDiv(std::clamp(Wh_GetIntSetting(L"frameOpacity"), 0, 100), 255, 100);
    options.fillAlpha =
        MulDiv(std::clamp(Wh_GetIntSetting(L"fillOpacity"), 0, 100), 255, 100);
    options.radius = std::clamp(Wh_GetIntSetting(L"cornerRadius"), 0, 200);
    ParseHexColor(SettingText(L"previewColor"), options.color);
}

static HANDLE threadHandle, stopEvent, settingsEvent;
static std::atomic<DWORD> workerThreadId{0};
static const UINT toggleMessage = WM_APP + 62;

static const wchar_t hudClass[] = L"WallpaperShowDesktop.AreaPicker";
static std::atomic<HWND> hud{nullptr};
static RECT box{};
struct Area {
    std::wstring display;
    bool bottomStrip;
    RECT basis, bounds;
};
static std::vector<Area> areas, draft;
static bool taskbarButtonAreasConfirmed = false;
static void RefreshTaskbarButtons();
static void ClearTaskbarButtons();
struct ClickConfiguration {
    Options options;
    std::vector<Area> areas;
};
static std::shared_ptr<const ClickConfiguration> clickConfiguration;

static void PublishClickConfiguration() {
    std::atomic_store(&clickConfiguration,
                      std::make_shared<const ClickConfiguration>(
                          ClickConfiguration{options, areas}));
}

static POINT anchor;
static bool drawing;
static HINSTANCE instance;
static constexpr int pickerHotkey = 0x4352;
static RECT cancelButton{}, confirmButton{}, resetButton{};
static HFONT hudFont;

static RECT BottomStrip(const MONITORINFOEXW& m) {
    return {m.rcMonitor.left, m.rcWork.bottom, m.rcMonitor.right,
            m.rcMonitor.bottom};
}

static RECT MapBounds(const Area& area, const MONITORINFOEXW& m) {
    RECT dst = area.bottomStrip ? BottomStrip(m) : m.rcMonitor;
    if (IsRectEmpty(&dst))
        return {};
    const RECT& src = area.basis;
    auto x = [&](LONG p) {
        return dst.left +
               MulDiv(p - src.left, dst.right - dst.left, src.right - src.left);
    };
    auto y = [&](LONG p) {
        return dst.top +
               MulDiv(p - src.top, dst.bottom - dst.top, src.bottom - src.top);
    };
    return {x(area.bounds.left), y(area.bounds.top), x(area.bounds.right),
            y(area.bounds.bottom)};
}

static bool FullscreenVisible();
static HWND previewWindow;
static ULONGLONG previewUntil;
static std::vector<RECT> previewRects;
static RECT previewScreen{};
static constexpr int previewHotkeyId = 0x4353;

static void HidePreview() {
    if (previewWindow)
        DestroyWindow(previewWindow);
    previewWindow = nullptr;
}

static bool InsideRoundedRect(double x, double y, const RECT& r, int radius) {
    if (x < r.left || x >= r.right || y < r.top || y >= r.bottom)
        return false;
    double corner = std::min<double>(
        radius, std::min(r.right - r.left, r.bottom - r.top) / 2.0);
    double cx = std::clamp(x, r.left + corner, r.right - corner);
    double cy = std::clamp(y, r.top + corner, r.bottom - corner);
    return (x - cx) * (x - cx) + (y - cy) * (y - cy) <= corner * corner;
}

static BOOL CALLBACK CollectPreviewRects(HMONITOR monitor,
                                         HDC,
                                         LPRECT,
                                         LPARAM param) {
    MONITORINFOEXW m{sizeof(m)};
    if (!GetMonitorInfoW(monitor, &m))
        return TRUE;
    auto& rects = *reinterpret_cast<std::vector<RECT>*>(param);
    if (options.wholeWallpaper)
        rects.push_back(m.rcMonitor);
    else
        for (const auto& area : areas)
            if (area.display == m.szDevice)
                rects.push_back(MapBounds(area, m));
    return TRUE;
}

static void ShowPreview() {
    if (!options.wholeWallpaper && areas.empty())
        return;
    if (previewWindow) {
        if (!options.previewAlwaysVisible)
            HidePreview();
        return;
    }
    if (hud || (!options.allowFullscreen && FullscreenVisible()))
        return;
    RECT screen{GetSystemMetrics(SM_XVIRTUALSCREEN),
                GetSystemMetrics(SM_YVIRTUALSCREEN), 0, 0};
    SIZE size{GetSystemMetrics(SM_CXVIRTUALSCREEN),
              GetSystemMetrics(SM_CYVIRTUALSCREEN)};
    screen.right = screen.left + size.cx;
    screen.bottom = screen.top + size.cy;
    if (size.cx <= 0 || size.cy <= 0)
        return;
    HDC dc = GetDC(nullptr), memory = CreateCompatibleDC(dc);
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER),
                      size.cx,
                      -size.cy,
                      1,
                      32,
                      BI_RGB,
                      0,
                      0,
                      0,
                      0,
                      0};
    void* raw = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(dc, &info, DIB_RGB_COLORS, &raw, nullptr, 0);
    if (!memory || !bitmap) {
        if (memory)
            DeleteDC(memory);
        if (bitmap)
            DeleteObject(bitmap);
        ReleaseDC(nullptr, dc);
        return;
    }
    auto old = SelectObject(memory, bitmap);
    auto pixels = static_cast<DWORD*>(raw);
    std::fill_n(pixels, static_cast<size_t>(size.cx) * size.cy, 0u);
    std::vector<RECT> rects;
    EnumDisplayMonitors(nullptr, nullptr, CollectPreviewRects,
                        reinterpret_cast<LPARAM>(&rects));
    previewRects = rects;
    previewScreen = screen;
    for (const auto& rect : rects) {
        RECT clip{};
        if (!IntersectRect(&clip, &rect, &screen))
            continue;
        RECT inner = rect;
        InflateRect(&inner, -2, -2);
        for (LONG y = clip.top; y < clip.bottom; ++y)
            for (LONG x = clip.left; x < clip.right; ++x) {
                if (!InsideRoundedRect(x + 0.5, y + 0.5, rect, options.radius))
                    continue;
                bool fill = InsideRoundedRect(x + 0.5, y + 0.5, inner,
                                              std::max(0, options.radius - 2));
                unsigned alpha = fill ? options.fillAlpha : options.frameAlpha;
                DWORD color = (alpha << 24) |
                              ((GetRValue(options.color) * alpha / 255) << 16) |
                              ((GetGValue(options.color) * alpha / 255) << 8) |
                              (GetBValue(options.color) * alpha / 255);
                auto& pixel =
                    pixels[static_cast<size_t>(y - screen.top) * size.cx + x -
                           screen.left];
                if (alpha >= (pixel >> 24))
                    pixel = color;
            }
    }
    previewWindow = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
            WS_EX_NOACTIVATE,
        L"STATIC", L"Minimize everywhere preview", WS_POPUP, screen.left,
        screen.top, size.cx, size.cy, nullptr, nullptr, instance, nullptr);
    POINT target{screen.left, screen.top}, source{};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (previewWindow &&
        UpdateLayeredWindow(previewWindow, dc, &target, &size, memory, &source,
                            0, &blend, ULW_ALPHA)) {
        ShowWindow(previewWindow, SW_SHOWNOACTIVATE);
        previewUntil = GetTickCount64() + options.previewSeconds * 1000;
    } else
        HidePreview();
    SelectObject(memory, old);
    DeleteObject(bitmap);
    DeleteDC(memory);
    ReleaseDC(nullptr, dc);
}

static bool InConfiguredArea(POINT p, const ClickConfiguration& config) {
    if (config.options.wholeWallpaper)
        return true;
    MONITORINFOEXW m{sizeof(m)};
    if (!GetMonitorInfoW(MonitorFromPoint(p, MONITOR_DEFAULTTONULL), &m))
        return false;
    for (const auto& area : config.areas) {
        if (area.display != m.szDevice)
            continue;
        RECT r = MapBounds(area, m);
        if (PtInRect(&r, p))
            return true;
    }
    return false;
}

static bool InArea(POINT p) {
    return InConfiguredArea(p, ClickConfiguration{options, areas});
}

static bool Store(const std::vector<Area>& items) {
    std::wstring value = L"v3;";
    for (const auto& a : items) {
        wchar_t field[240];
        const RECT &b = a.basis, &r = a.bounds;
        swprintf_s(field, L"%ls|%d,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld;",
                   a.display.c_str(), int(a.bottomStrip), b.left, b.top,
                   b.right, b.bottom, r.left, r.top, r.right, r.bottom);
        value += field;
    }
    return Wh_SetStringValue(L"clickAreasRelative", value.c_str());
}

static bool SaveDraft() {
    if (!Store(draft))
        return false;
    areas = draft;
    taskbarButtonAreasConfirmed =
        Wh_SetIntValue(L"taskbarButtonAreasConfirmed", 1) != FALSE;
    if (!taskbarButtonAreasConfirmed)
        return false;
    PublishClickConfiguration();
    return true;
}

static bool Anchor(RECT r, Area& result) {
    MONITORINFOEXW m{sizeof(m)};
    if (!GetMonitorInfoW(MonitorFromRect(&r, MONITOR_DEFAULTTONEAREST), &m))
        return false;
    RECT strip = BottomStrip(m), overlap{};
    bool bottom =
        IntersectRect(&overlap, &r, &strip) && EqualRect(&overlap, &r);
    result = {m.szDevice, bottom, bottom ? strip : m.rcMonitor, r};
    return true;
}

static void LoadAreas() {
    wchar_t data[16384]{};
    if (Wh_GetStringValue(L"clickAreasRelative", data, ARRAYSIZE(data)) &&
        wcsncmp(data, L"v3;", 3) == 0) {
        std::wstring value = data;
        for (size_t pos = 3; pos < value.size();) {
            size_t end = value.find(L';', pos), split = value.find(L'|', pos);
            if (end == value.npos || split >= end)
                break;
            Area a{};
            int strip = 0;
            RECT &b = a.basis, &r = a.bounds;
            if (swscanf_s(value.c_str() + split + 1,
                          L"%d,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld", &strip,
                          &b.left, &b.top, &b.right, &b.bottom, &r.left, &r.top,
                          &r.right, &r.bottom) == 9 &&
                !IsRectEmpty(&b) && !IsRectEmpty(&r)) {
                a.display = value.substr(pos, split - pos);
                a.bottomStrip = strip != 0;
                areas.push_back(a);
            }
            pos = end + 1;
        }
        return;
    }
    if (!Wh_GetStringValue(L"clickAreaPixels", data, ARRAYSIZE(data)))
        return;
    std::wstring value = data;
    std::vector<RECT> legacy;
    for (size_t pos = value.starts_with(L"v2;") ? 3 : 0; pos < value.size();) {
        RECT r{};
        if (swscanf_s(value.c_str() + pos, L"%ld,%ld,%ld,%ld", &r.left, &r.top,
                      &r.right, &r.bottom) != 4)
            break;
        if (!IsRectEmpty(&r))
            legacy.push_back(r);
        size_t end = value.find(L';', pos);
        if (end == value.npos)
            break;
        pos = end + 1;
    }
    for (const auto& r : legacy) {
        Area a{};
        if (!Anchor(r, a))
            return;
        // Recover paired edge strips drawn at an earlier resolution on a single
        // screen.
        if (GetSystemMetrics(SM_CMONITORS) == 1) {
            LONG right = 0, top = r.top;
            bool leftEdge = false;
            for (const auto& peer : legacy)
                if (peer.bottom == r.bottom && abs(peer.top - r.top) <= 8) {
                    leftEdge |= peer.left == 0;
                    right = std::max(right, peer.right);
                    top = std::min(top, peer.top);
                }
            DEVMODEW mode{};
            mode.dmSize = sizeof(mode);
            if (leftEdge && r.bottom - top < 200)
                for (DWORD i = 0;
                     EnumDisplaySettingsW(a.display.c_str(), i, &mode); ++i) {
                    if ((LONG)mode.dmPelsWidth == right + 1 &&
                        (LONG)mode.dmPelsHeight == r.bottom + 1) {
                        a.basis = {0, top, right + 1, r.bottom + 1};
                        a.bottomStrip = true;
                        break;
                    }
                }
        }
        areas.push_back(a);
    }
    Store(areas);
}
static RECT taskbarOutline{};

static BOOL CALLBACK FindMonitorBar(HWND window, LPARAM data) {
    wchar_t name[64]{};
    GetClassNameW(window, name, ARRAYSIZE(name));
    if (wcscmp(name, L"Shell_TrayWnd") &&
        wcscmp(name, L"Shell_SecondaryTrayWnd"))
        return TRUE;
    if (MonitorFromWindow(window, MONITOR_DEFAULTTONULL) !=
        reinterpret_cast<HMONITOR>(data))
        return TRUE;
    if (!GetWindowRect(window, &taskbarOutline))
        return TRUE;
    return FALSE;
}

static void PaintBox(HDC dc, RECT r, bool dragging) {
    HBRUSH blue = CreateSolidBrush(RGB(56, 160, 255));
    if (dragging) {
        HBRUSH fill = CreateSolidBrush(RGB(23, 78, 130));
        FillRect(dc, &r, fill);
        DeleteObject(fill);
    }
    FrameRect(dc, &r, blue);
    InflateRect(&r, -1, -1);
    if (!IsRectEmpty(&r))
        FrameRect(dc, &r, blue);
    DeleteObject(blue);
}
static void DragTo(POINT p) {
    if (IsRectEmpty(&taskbarOutline)) {
        box = {};
        return;
    }
    p.x = std::clamp(p.x, taskbarOutline.left, taskbarOutline.right);
    p.y = std::clamp(p.y, taskbarOutline.top, taskbarOutline.bottom);
    box = {std::min(anchor.x, p.x), std::min(anchor.y, p.y),
           std::max(anchor.x, p.x), std::max(anchor.y, p.y)};
}

static const RECT* hoveredButton = nullptr;

static void SetButtonHover(HWND w, const RECT* next) {
    if (next == hoveredButton)
        return;
    if (hoveredButton)
        InvalidateRect(w, hoveredButton, FALSE);
    hoveredButton = next;
    if (next) {
        InvalidateRect(w, next, FALSE);
        TRACKMOUSEEVENT trackingLeave{sizeof(TRACKMOUSEEVENT), TME_LEAVE, w, 0};
        TrackMouseEvent(&trackingLeave);
    }
}

static LRESULT CALLBACK HudProc(HWND w, UINT msg, WPARAM key, LPARAM lp) {
    POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC dc = BeginPaint(w, &ps);
            RECT client{};
            GetClientRect(w, &client);
            FillRect(dc, &ps.rcPaint, (HBRUSH)GetStockObject(BLACK_BRUSH));
            POINT zero{};
            ClientToScreen(w, &zero);
            if (!IsRectEmpty(&taskbarOutline))
                FrameRect(dc, &taskbarOutline,
                          (HBRUSH)GetStockObject(WHITE_BRUSH));
            MONITORINFOEXW monitor{sizeof(monitor)};
            if (GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST),
                                &monitor))
                for (const auto& a : draft)
                    if (a.display == monitor.szDevice) {
                        RECT r = MapBounds(a, monitor);
                        OffsetRect(&r, -zero.x, -zero.y);
                        if (!IsRectEmpty(&r))
                            PaintBox(dc, r, false);
                    }
            if (drawing)
                PaintBox(dc, box, true);
            auto old = SelectObject(dc, hudFont);
            SetTextColor(dc, RGB(255, 255, 255));
            SetBkMode(dc, TRANSPARENT);
            RECT heading = client;
            heading.top += 12;
            heading.bottom = cancelButton.top;
            DrawTextW(dc, L"Select empty space inside the taskbar frame", -1,
                      &heading, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            auto button = [&](const RECT& bounds, COLORREF color,
                              LPCWSTR label) {
                auto brush = CreateSolidBrush(color);
                FillRect(dc, &bounds, brush);
                DeleteObject(brush);
                if (hoveredButton == &bounds) {
                    RECT frame = bounds;
                    HBRUSH white = (HBRUSH)GetStockObject(WHITE_BRUSH);
                    FrameRect(dc, &frame, white);
                    InflateRect(&frame, -1, -1);
                    FrameRect(dc, &frame, white);
                }
                RECT text = bounds;
                DrawTextW(dc, label, -1, &text,
                          DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            };
            button(cancelButton, RGB(194, 38, 48), L"×  Cancel");
            button(confirmButton, RGB(16, 143, 68), L"✓  Confirm");
            button(resetButton, RGB(65, 75, 88), L"Reset");
            SelectObject(dc, old);
            EndPaint(w, &ps);
            return 0;
        }
        case WM_LBUTTONDOWN:
            if (PtInRect(&cancelButton, p)) {
                DestroyWindow(w);
                return 0;
            }
            if (PtInRect(&confirmButton, p)) {
                if (SaveDraft())
                    DestroyWindow(w);
                else
                    MessageBeep(MB_ICONERROR);
                return 0;
            }
            if (PtInRect(&resetButton, p)) {
                draft.clear();
                InvalidateRect(w, nullptr, FALSE);
                return 0;
            }
            if (!PtInRect(&taskbarOutline, p))
                return 0;
            anchor = p;
            drawing = true;
            DragTo(p);
            SetCapture(w);
            InvalidateRect(w, nullptr, FALSE);
            return 0;
        case WM_MOUSELEAVE:
            SetButtonHover(w, nullptr);
            return 0;
        case WM_MOUSEMOVE:
            SetButtonHover(w, PtInRect(&cancelButton, p)    ? &cancelButton
                              : PtInRect(&confirmButton, p) ? &confirmButton
                              : PtInRect(&resetButton, p)   ? &resetButton
                                                            : nullptr);
            if (drawing) {
                DragTo(p);
                InvalidateRect(w, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONUP:
            if (drawing) {
                drawing = false;
                ReleaseCapture();
                DragTo(p);
                RECT client{}, allowed{}, clipped{};
                GetClientRect(w, &client);
                IntersectRect(&allowed, &client, &taskbarOutline);
                IntersectRect(&clipped, &box, &allowed);
                if (clipped.right - clipped.left >= 6 &&
                    clipped.bottom - clipped.top >= 6) {
                    POINT zero{};
                    ClientToScreen(w, &zero);
                    OffsetRect(&clipped, zero.x, zero.y);
                    Area a{};
                    if (draft.size() < 64 && Anchor(clipped, a))
                        draft.push_back(a);
                    else
                        MessageBeep(MB_ICONERROR);
                    InvalidateRect(w, nullptr, FALSE);
                } else {
                    InvalidateRect(w, nullptr, FALSE);
                }
            }
            return 0;
        case WM_CAPTURECHANGED:
            drawing = false;
            return 0;
        case WM_KEYDOWN:
            if (key == VK_ESCAPE)
                DestroyWindow(w);
            else if (key == VK_DELETE) {
                draft.clear();
                InvalidateRect(w, nullptr, FALSE);
            } else if (key == VK_BACK && !draft.empty()) {
                draft.pop_back();
                InvalidateRect(w, nullptr, FALSE);
            } else if (key == VK_RETURN && SaveDraft())
                DestroyWindow(w);
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_CLOSE:
            DestroyWindow(w);
            return 0;
        case WM_DESTROY:
            hoveredButton = nullptr;
            hud = nullptr;
            drawing = false;
            return 0;
    }
    return DefWindowProcW(w, msg, key, lp);
}

static int GetDeviceCapsForHud() {
    HDC dc = GetDC(nullptr);
    int dpi = GetDeviceCaps(dc, LOGPIXELSY);
    ReleaseDC(nullptr, dc);
    return dpi;
}
static bool ShouldOpenFirstUsePicker() {
    return !taskbarButtonAreasConfirmed &&
           !Wh_GetIntValue(L"selectorShown", 0);
}
static void OpenPicker() {
    ClearTaskbarButtons();
    if (hud) {
        DestroyWindow(hud);
        return;
    }
    HidePreview();
    POINT cursor{};
    GetCursorPos(&cursor);
    MONITORINFOEXW monitor{sizeof(monitor)};
    if (!GetMonitorInfoW(MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST),
                         &monitor))
        return;
    const RECT r = monitor.rcMonitor;
    taskbarOutline = {};
    EnumWindows(FindMonitorBar, reinterpret_cast<LPARAM>(MonitorFromPoint(
                                    cursor, MONITOR_DEFAULTTONEAREST)));
    RECT screenBar{};
    IntersectRect(&screenBar, &taskbarOutline, &r);
    taskbarOutline = screenBar;
    OffsetRect(&taskbarOutline, -r.left, -r.top);
    draft.clear();
    for (const auto& area : areas) {
        if (area.display != monitor.szDevice) {
            draft.push_back(area);
            continue;
        }
        RECT mapped = MapBounds(area, monitor), clipped{};
        Area limited{};
        if (IntersectRect(&clipped, &mapped, &screenBar) &&
            Anchor(clipped, limited))
            draft.push_back(limited);
    }
    box = {};
    int mid = (r.right - r.left) / 2;
    int unit = MulDiv(48, GetDeviceCapsForHud(), 96);
    cancelButton = {mid - 4 * unit, unit + 8, mid - 4, 2 * unit + 8};
    confirmButton = {mid + 4, unit + 8, mid + 4 * unit, 2 * unit + 8};
    resetButton = {mid - 2 * unit, confirmButton.bottom + 8, mid + 2 * unit,
                   confirmButton.bottom + 8 + unit};
    drawing = false;
    hud = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED,
                          hudClass, L"Wallpaper click area", WS_POPUP, r.left,
                          r.top, r.right - r.left, r.bottom - r.top, nullptr,
                          nullptr, instance, nullptr);
    if (!hud)
        return;
    if (!Wh_SetIntValue(L"selectorShown", 1))
        Wh_Log(L"Could not remember that the area selector was shown");
    SetLayeredWindowAttributes(hud, 0, 156, LWA_ALPHA);
    ShowWindow(hud, SW_SHOW);
    SetForegroundWindow(hud);
    SetFocus(hud);
}

static bool ClassIs(HWND h, PCWSTR name) {
    wchar_t cls[100]{};
    return GetClassNameW(h, cls, ARRAYSIZE(cls)) && wcscmp(cls, name) == 0;
}

static bool AppWindow(HWND w) {
    if (!IsWindowVisible(w) || IsIconic(w) || GetWindow(w, GW_OWNER) ||
        w == hud || w == previewWindow)
        return false;
    if (GetWindowLongPtrW(w, GWL_EXSTYLE) &
        (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE))
        return false;
    if (ClassIs(w, L"Progman") || ClassIs(w, L"WorkerW") ||
        ClassIs(w, L"Shell_TrayWnd") || ClassIs(w, L"Shell_SecondaryTrayWnd"))
        return false;
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked)
        return false;
    RECT r{};
    return GetWindowRect(w, &r) && !IsRectEmpty(&r);
}

static BOOL CALLBACK FindFullscreen(HWND w, LPARAM data) {
    if (!AppWindow(w))
        return TRUE;
    RECT r{};
    MONITORINFO m{sizeof(m)};
    if (GetWindowRect(w, &r) &&
        GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), &m) &&
        r.left <= m.rcMonitor.left && r.top <= m.rcMonitor.top &&
        r.right >= m.rcMonitor.right && r.bottom >= m.rcMonitor.bottom) {
        *reinterpret_cast<bool*>(data) = true;
        return FALSE;
    }
    return TRUE;
}

static bool FullscreenVisible() {
    bool found = false;
    EnumWindows(FindFullscreen, reinterpret_cast<LPARAM>(&found));
    return found;
}

struct MonitorWindows {
    HMONITOR monitor;
    std::vector<HWND> windows;
};
static std::vector<MonitorWindows> minimizedGroups;

static BOOL CALLBACK CollectMonitorWindows(HWND w, LPARAM data) {
    auto& group = *reinterpret_cast<MonitorWindows*>(data);
    if (AppWindow(w) &&
        MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST) == group.monitor)
        group.windows.push_back(w);
    return TRUE;
}

static void ToggleMonitor(POINT point) {
    HMONITOR monitor = MonitorFromPoint(point, MONITOR_DEFAULTTONULL);
    if (!monitor)
        return;
    auto group =
        std::find_if(minimizedGroups.begin(), minimizedGroups.end(),
                     [&](const auto& g) { return g.monitor == monitor; });
    if (group != minimizedGroups.end()) {
        for (HWND w : group->windows)
            if (IsWindow(w) && IsIconic(w))
                ShowWindowAsync(w, SW_RESTORE);
        minimizedGroups.erase(group);
        return;
    }
    MonitorWindows next{monitor, {}};
    EnumWindows(CollectMonitorWindows, reinterpret_cast<LPARAM>(&next));
    if (next.windows.empty())
        return;
    for (HWND w : next.windows)
        PostMessageW(w, WM_SYSCOMMAND, SC_MINIMIZE, 0);
    minimizedGroups.push_back(std::move(next));
}

static bool MatchingModifier(UINT expected) {
    UINT held = 0;
    if (GetAsyncKeyState(VK_CONTROL) & 0x8000)
        held |= MOD_CONTROL;
    if (GetAsyncKeyState(VK_MENU) & 0x8000)
        held |= MOD_ALT;
    if (GetAsyncKeyState(VK_SHIFT) & 0x8000)
        held |= MOD_SHIFT;
    if ((GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN)) & 0x8000)
        held |= MOD_WIN;
    return held == expected;
}

static constexpr wchar_t taskbarButtonClass[] =
    L"MinimizeEverywhere.TaskbarButton";
struct TaskbarButton {
    HWND window = nullptr;
    RECT bounds{};
    POINT origin{};
    bool tracking = false;
};
static std::vector<std::unique_ptr<TaskbarButton>> taskbarButtons;
static bool taskbarButtonClassRegistered = false;

static LRESULT CALLBACK TaskbarButtonProc(HWND w,
                                          UINT msg,
                                          WPARAM wp,
                                          LPARAM lp) {
    auto* button =
        reinterpret_cast<TaskbarButton*>(GetWindowLongPtrW(w, GWLP_USERDATA));
    if (msg == WM_NCCREATE) {
        button = static_cast<TaskbarButton*>(
            reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        SetWindowLongPtrW(w, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(button));
    }
    if (!button)
        return DefWindowProcW(w, msg, wp, lp);
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT paint{};
            HDC dc = BeginPaint(w, &paint);
            FillRect(dc, &paint.rcPaint,
                     static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
            EndPaint(w, &paint);
            return 0;
        }
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN: {
            POINT point{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ClientToScreen(w, &point);
            button->tracking =
                !hud.load() && (msg == WM_RBUTTONDOWN) == options.rightClick &&
                MatchingModifier(options.modifier) && InArea(point) &&
                (options.allowFullscreen || !FullscreenVisible());
            button->origin = point;
            if (button->tracking)
                SetCapture(w);
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (button->tracking) {
                POINT point{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
                ClientToScreen(w, &point);
                if (abs(point.x - button->origin.x) >
                        GetSystemMetrics(SM_CXDRAG) / 2 ||
                    abs(point.y - button->origin.y) >
                        GetSystemMetrics(SM_CYDRAG) / 2)
                    button->tracking = false;
            }
            return 0;
        }
        case WM_LBUTTONUP:
        case WM_RBUTTONUP: {
            POINT point{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ClientToScreen(w, &point);
            bool activate = button->tracking && !hud.load() &&

                            (msg == WM_RBUTTONUP) == options.rightClick &&
                            PtInRect(&button->bounds, point) && InArea(point) &&
                            MatchingModifier(options.modifier);
            button->tracking = false;
            if (GetCapture() == w)
                ReleaseCapture();
            if (activate)
                PostThreadMessageW(workerThreadId.load(), toggleMessage,
                                   point.x, point.y);
            return 0;
        }
        case WM_CANCELMODE:
            button->tracking = false;
            if (GetCapture() == w)
                ReleaseCapture();
            return 0;
        case WM_CAPTURECHANGED:
            button->tracking = false;
            return 0;
        case WM_NCDESTROY:
            button->window = nullptr;
            button->tracking = false;
            SetWindowLongPtrW(w, GWLP_USERDATA, 0);
            break;
    }
    return DefWindowProcW(w, msg, wp, lp);
}

static void ClearTaskbarButtons() {
    for (const auto& button : taskbarButtons)
        if (button->window)
            DestroyWindow(button->window);
    taskbarButtons.clear();
}

static BOOL CALLBACK CollectTaskbarButtonRects(HWND bar, LPARAM data) {
    if (!ClassIs(bar, L"Shell_TrayWnd") &&
        !ClassIs(bar, L"Shell_SecondaryTrayWnd"))
        return TRUE;
    RECT barRect{}, visible{};
    MONITORINFOEXW monitor{sizeof(monitor)};
    if (!IsWindowVisible(bar) || !GetWindowRect(bar, &barRect) ||
        !GetMonitorInfoW(MonitorFromWindow(bar, MONITOR_DEFAULTTONULL),
                         &monitor) ||
        !IntersectRect(&visible, &barRect, &monitor.rcMonitor))
        return TRUE;
    // A folded/auto-hidden taskbar must retain its reveal edge.
    if (visible.bottom - visible.top <= 2 || visible.right - visible.left <= 2)
        return TRUE;
    auto& rects = *reinterpret_cast<std::vector<RECT>*>(data);
    for (const auto& area : areas) {
        if (area.display != monitor.szDevice)
            continue;
        RECT mapped = MapBounds(area, monitor), intersection{};
        if (IntersectRect(&intersection, &mapped, &visible))
            rects.push_back(intersection);
    }
    return TRUE;
}

static void RaiseTaskbarButtons() {
    for (const auto& button : taskbarButtons) {
        if (!button->window)
            continue;
        const auto& rect = button->bounds;
        POINT center{rect.left + (rect.right - rect.left) / 2,
                     rect.top + (rect.bottom - rect.top) / 2};
        HWND hit = WindowFromPoint(center);
        if (hit == button->window)
            continue;
        HWND coveringBar = GetAncestor(hit, GA_ROOT);
        if (!ClassIs(coveringBar, L"Shell_TrayWnd") &&
            !ClassIs(coveringBar, L"Shell_SecondaryTrayWnd"))
            continue;
        // Restore only above the taskbar, below any other windows above it.
        // Raising to HWND_TOPMOST here would also overtake capture overlays,
        // tool windows, and always-on-top applications.
        HWND aboveBar = GetWindow(coveringBar, GW_HWNDPREV);
        if (aboveBar == button->window)
            aboveBar = GetWindow(aboveBar, GW_HWNDPREV);
        if (!IsWindowVisible(button->window) || IsIconic(button->window))
            ShowWindow(button->window, SW_SHOWNOACTIVATE);
        SetWindowPos(button->window, aboveBar ? aboveBar : HWND_TOPMOST, 0, 0,
                     0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}

static void RefreshTaskbarButtons() {
    if (!taskbarButtonAreasConfirmed || !taskbarButtonClassRegistered ||
        hud.load() || areas.empty() ||
        (!options.allowFullscreen && FullscreenVisible())) {
        ClearTaskbarButtons();
        return;
    }
    std::vector<RECT> rects;
    EnumWindows(CollectTaskbarButtonRects, reinterpret_cast<LPARAM>(&rects));
    bool same = rects.size() == taskbarButtons.size();
    for (size_t i = 0; same && i < rects.size(); ++i)
        same = EqualRect(&rects[i], &taskbarButtons[i]->bounds) &&
               IsWindow(taskbarButtons[i]->window);
    if (same) {
        RaiseTaskbarButtons();
        return;
    }
    ClearTaskbarButtons();
    std::vector<std::unique_ptr<TaskbarButton>> next;
    for (const auto& rect : rects) {
        auto button = std::make_unique<TaskbarButton>();
        button->bounds = rect;
        HWND window = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED,
            taskbarButtonClass, L"Minimize everywhere click area", WS_POPUP,
            rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top,
            nullptr, nullptr, instance, button.get());
        if (!window)
            break;
        button->window = window;
        // Alpha 1 is visually imperceptible but still participates in hit testing.
        if (!SetLayeredWindowAttributes(window, 0, 1, LWA_ALPHA)) {
            DestroyWindow(window);
            break;
        }
        next.push_back(std::move(button));
    }
    if (next.size() != rects.size()) {
        for (const auto& button : next)
            DestroyWindow(button->window);
        return;
    }
    taskbarButtons = std::move(next);
    for (const auto& button : taskbarButtons)
        ShowWindow(button->window, SW_SHOWNOACTIVATE);
}

struct DesktopWindow {
    HWND window;
    std::atomic<bool> alive{true};
    bool tracking = false;
    bool rightSequence = false;
    POINT origin{};
    std::shared_ptr<const ClickConfiguration> config;
    explicit DesktopWindow(HWND h) : window(h) {}
};
static std::vector<std::unique_ptr<DesktopWindow>> desktopWindows;
static bool fullscreenBlocked = false;

// Called on the desktop window's own thread. Hit testing is local to that
// thread; expensive work is queued to the separate worker.
static bool EmptyDesktopPoint(HWND w, POINT client) {
    if (!ClassIs(w, L"SysListView32"))
        return true;
    LVHITTESTINFO hit{};
    hit.pt = client;
    return SendMessageW(w, LVM_HITTEST, 0, reinterpret_cast<LPARAM>(&hit)) ==
           -1;
}

static LRESULT CALLBACK
DesktopSubclass(HWND w, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR data) {
    auto& state = *reinterpret_cast<DesktopWindow*>(data);
    if (msg == WM_NCDESTROY) {
        state.alive = false;
        return DefSubclassProc(w, msg, wp, lp);
    }
    if (msg == WM_CANCELMODE) {
        state.tracking = false;
        return DefSubclassProc(w, msg, wp, lp);
    }
    // The list view can consume the release in its internal tracking loop.
    // Its parent receives NM_CLICK only once a native click is completed.
    if (msg == WM_NOTIFY && lp) {
        const auto* header = reinterpret_cast<const NMHDR*>(lp);
        if (header->code == NM_CLICK &&
            ClassIs(header->hwndFrom, L"SysListView32")) {
            const auto* click = reinterpret_cast<const NMITEMACTIVATE*>(lp);
            POINT client = click->ptAction;
            POINT screen = client;
            ClientToScreen(header->hwndFrom, &screen);
            auto config = std::atomic_load(&clickConfiguration);
            if (click->iItem == -1 && config && !config->options.rightClick &&
                !hud.load() && MatchingModifier(config->options.modifier) &&
                InConfiguredArea(screen, *config) &&
                EmptyDesktopPoint(header->hwndFrom, client))
                PostThreadMessageW(workerThreadId.load(), toggleMessage,
                                   screen.x, screen.y);
        }
        return DefSubclassProc(w, msg, wp, lp);
    }
    if (ClassIs(w, L"SysListView32") &&
        (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONUP))
        return DefSubclassProc(w, msg, wp, lp);
    if (msg != WM_LBUTTONDOWN && msg != WM_RBUTTONDOWN && msg != WM_LBUTTONUP &&
        msg != WM_RBUTTONUP && msg != WM_MOUSEMOVE)
        return DefSubclassProc(w, msg, wp, lp);
    POINT client{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
    POINT screen = client;
    ClientToScreen(w, &screen);
    if (msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN) {
        auto config = std::atomic_load(&clickConfiguration);
        state.tracking = false;
        state.rightSequence = false;
        state.config.reset();
        bool right = msg == WM_RBUTTONDOWN;
        if (!hud.load() && config && right == config->options.rightClick &&
            MatchingModifier(config->options.modifier) &&
            InConfiguredArea(screen, *config) && EmptyDesktopPoint(w, client)) {
            state.config = config;
            state.origin = screen;
            state.tracking = true;
            state.rightSequence = right;
            if (right)
                return 0;
        }
    } else if (msg == WM_MOUSEMOVE && state.tracking) {
        if (abs(screen.x - state.origin.x) > GetSystemMetrics(SM_CXDRAG) / 2 ||
            abs(screen.y - state.origin.y) > GetSystemMetrics(SM_CYDRAG) / 2)
            state.tracking = false;
    } else if (msg == WM_LBUTTONUP || msg == WM_RBUTTONUP) {
        bool right = msg == WM_RBUTTONUP;
        bool consume = right && state.rightSequence;
        bool activate = state.tracking && state.config &&
                        right == state.config->options.rightClick &&
                        !hud.load() &&
                        std::atomic_load(&clickConfiguration) == state.config &&
                        MatchingModifier(state.config->options.modifier) &&
                        InConfiguredArea(screen, *state.config) &&
                        EmptyDesktopPoint(w, client);
        state.tracking = false;
        state.rightSequence = false;
        state.config.reset();
        if (activate)
            PostThreadMessageW(workerThreadId.load(), toggleMessage, screen.x,
                               screen.y);
        if (consume)
            return 0;
    }
    return DefSubclassProc(w, msg, wp, lp);
}

static void AttachDesktopWindow(HWND w) {
    if (!w)
        return;
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    if (pid != GetCurrentProcessId())
        return;
    for (const auto& item : desktopWindows)
        if (item->alive && item->window == w)
            return;
    auto state = std::make_unique<DesktopWindow>(w);
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(
            w, DesktopSubclass, reinterpret_cast<DWORD_PTR>(state.get())))
        desktopWindows.push_back(std::move(state));
}

static BOOL CALLBACK FindDesktop(HWND root, LPARAM) {
    if (!ClassIs(root, L"Progman") && !ClassIs(root, L"WorkerW"))
        return TRUE;
    HWND defView = FindWindowExW(root, nullptr, L"SHELLDLL_DefView", nullptr);
    if (defView) {
        AttachDesktopWindow(defView);
        AttachDesktopWindow(
            FindWindowExW(defView, nullptr, L"SysListView32", nullptr));
    }
    return TRUE;
}

static void RefreshDesktopWindows() {
    EnumWindows(FindDesktop, 0);
}

static bool ParseShortcut(std::wstring text, UINT& modifiers, UINT& key) {
    text.erase(std::remove_if(text.begin(), text.end(),
                              [](wchar_t c) { return iswspace(c); }),
               text.end());
    std::transform(text.begin(), text.end(), text.begin(),
                   [](wchar_t c) { return towupper(c); });
    modifiers = MOD_NOREPEAT;
    key = 0;
    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find(L'+', start);
        auto token = text.substr(start, end == text.npos ? end : end - start);
        UINT modifier = 0;
        if (token == L"CTRL")
            modifier = MOD_CONTROL;
        else if (token == L"ALT")
            modifier = MOD_ALT;
        else if (token == L"SHIFT")
            modifier = MOD_SHIFT;
        else if (token == L"WIN" || token == L"WINDOWS")
            modifier = MOD_WIN;
        else {
            if (key || token.size() < 2 || token[0] != L'F')
                return false;
            wchar_t* rest = nullptr;
            long number = wcstol(token.c_str() + 1, &rest, 10);
            if (*rest || number < 1 || number > 12)
                return false;
            key = VK_F1 + static_cast<UINT>(number) - 1;
        }
        modifiers |= modifier;
        if (end == text.npos)
            break;
        start = end + 1;
        if (start == text.size())
            return false;
    }
    return key && modifiers != MOD_NOREPEAT;
}

static void ReadShortcut(UINT& modifiers,
                         UINT& key,
                         PCWSTR setting = L"selectionHotkey",
                         UINT fallback = VK_F8) {
    PCWSTR value = Wh_GetStringSetting(setting);
    bool valid = value && ParseShortcut(value, modifiers, key);
    if (value)
        Wh_FreeStringSetting(value);
    if (!valid) {
        modifiers = MOD_CONTROL | MOD_ALT | MOD_NOREPEAT;
        key = fallback;
    }
}
static DWORD WINAPI Run(void*) {
    using SetDpi = DPI_AWARENESS_CONTEXT(WINAPI*)(DPI_AWARENESS_CONTEXT);
    auto setDpi = reinterpret_cast<SetDpi>(GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext"));
    auto dpi =
        setDpi ? setDpi(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2) : nullptr;
    HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(init))
        return 1;
    MSG m{};
    PeekMessageW(&m, nullptr, 0, 0, PM_NOREMOVE);
    HINSTANCE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&Run), &module);
    while (WaitForSingleObject(stopEvent, 250) == WAIT_TIMEOUT) {
        HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD owner = 0;
        if (tray)
            GetWindowThreadProcessId(tray, &owner);
        if (!owner)
            continue;
        if (owner != GetCurrentProcessId()) {
            CoUninitialize();
            if (dpi)
                setDpi(dpi);
            return 0;
        }
        break;
    }
    instance = module;
    workerThreadId = GetCurrentThreadId();
    LoadAreas();
    taskbarButtonAreasConfirmed =
        Wh_GetIntValue(L"taskbarButtonAreasConfirmed", 0) != 0;
    LoadOptions();
    PublishClickConfiguration();
    fullscreenBlocked = !options.allowFullscreen && FullscreenVisible();
    hudFont = CreateFontW(-MulDiv(18, GetDeviceCapsForHud(), 72), 0, 0, 0,
                          FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0,
                          0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    WNDCLASSW cls{};
    cls.lpfnWndProc = HudProc;
    cls.hInstance = module;
    cls.lpszClassName = hudClass;
    cls.hCursor = LoadCursorW(nullptr, IDC_CROSS);
    bool registered = RegisterClassW(&cls) != 0;
    WNDCLASSW buttonClass{};
    buttonClass.lpfnWndProc = TaskbarButtonProc;
    buttonClass.hInstance = module;
    buttonClass.lpszClassName = taskbarButtonClass;
    buttonClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    taskbarButtonClassRegistered = RegisterClassW(&buttonClass) != 0;
    RefreshDesktopWindows();
    RefreshTaskbarButtons();
    UINT modifiers = 0, shortcutKey = 0;
    ReadShortcut(modifiers, shortcutKey);
    bool hotkey = registered &&
                  RegisterHotKey(nullptr, pickerHotkey, modifiers, shortcutKey);
    if (registered && !hotkey)
        Wh_Log(L"Selection shortcut unavailable: %lu", GetLastError());
    UINT previewModifiers = 0, previewKey = 0;
    ReadShortcut(previewModifiers, previewKey, L"previewHotkey", VK_F7);
    bool previewRegistered =
        registered &&
        RegisterHotKey(nullptr, previewHotkeyId, previewModifiers, previewKey);
    if (registered && !previewRegistered)
        Wh_Log(L"Preview shortcut unavailable: %lu", GetLastError());
    UINT_PTR refreshTimer = registered ? SetTimer(nullptr, 0, 500, nullptr) : 0;
    if (registered && ShouldOpenFirstUsePicker())
        OpenPicker();
    else if (registered && options.previewAlwaysVisible)
        ShowPreview();
    HANDLE events[]{stopEvent, settingsEvent};
    while (registered) {
        DWORD wait =
            MsgWaitForMultipleObjects(2, events, FALSE, INFINITE, QS_ALLINPUT);
        if (wait == WAIT_OBJECT_0 || wait == WAIT_FAILED)
            break;
        if (wait == WAIT_OBJECT_0 + 1) {
            LoadOptions();
            PublishClickConfiguration();
            ClearTaskbarButtons();
            RefreshTaskbarButtons();
            fullscreenBlocked = !options.allowFullscreen && FullscreenVisible();
            HidePreview();
            UINT nextPreviewModifiers = 0, nextPreviewKey = 0;
            ReadShortcut(nextPreviewModifiers, nextPreviewKey, L"previewHotkey",
                         VK_F7);
            if (registered && (!previewRegistered ||
                               nextPreviewModifiers != previewModifiers ||
                               nextPreviewKey != previewKey)) {
                if (previewRegistered)
                    UnregisterHotKey(nullptr, previewHotkeyId);
                if (RegisterHotKey(nullptr, previewHotkeyId,
                                   nextPreviewModifiers, nextPreviewKey)) {
                    previewModifiers = nextPreviewModifiers;
                    previewKey = nextPreviewKey;
                    previewRegistered = true;
                } else {
                    Wh_Log(L"Preview shortcut unavailable: %lu",
                           GetLastError());
                    previewRegistered =
                        RegisterHotKey(nullptr, previewHotkeyId,
                                       previewModifiers, previewKey) != FALSE;
                }
            }
            UINT nextModifiers = 0, nextKey = 0;
            ReadShortcut(nextModifiers, nextKey);
            if (registered && (!hotkey || nextModifiers != modifiers ||
                               nextKey != shortcutKey)) {
                if (hotkey)
                    UnregisterHotKey(nullptr, pickerHotkey);
                if (RegisterHotKey(nullptr, pickerHotkey, nextModifiers,
                                   nextKey)) {
                    hotkey = true;
                    modifiers = nextModifiers;
                    shortcutKey = nextKey;
                } else {
                    Wh_Log(L"Selection shortcut unavailable: %lu",
                           GetLastError());
                    hotkey = RegisterHotKey(nullptr, pickerHotkey, modifiers,
                                            shortcutKey) != FALSE;
                }
            }
            continue;
        }
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            if (!m.hwnd && m.message == WM_TIMER && refreshTimer &&
                m.wParam == refreshTimer) {
                RefreshDesktopWindows();
                RefreshTaskbarButtons();
                fullscreenBlocked =
                    (previewWindow || options.previewAlwaysVisible) &&
                    !options.allowFullscreen && FullscreenVisible();
                if (previewWindow && (fullscreenBlocked || hud ||
                                      (!options.previewAlwaysVisible &&
                                       GetTickCount64() >= previewUntil)))
                    HidePreview();
                if (previewWindow && options.previewAlwaysVisible) {
                    RECT screen{GetSystemMetrics(SM_XVIRTUALSCREEN),
                                GetSystemMetrics(SM_YVIRTUALSCREEN), 0, 0};
                    screen.right =
                        screen.left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
                    screen.bottom =
                        screen.top + GetSystemMetrics(SM_CYVIRTUALSCREEN);
                    std::vector<RECT> current;
                    EnumDisplayMonitors(nullptr, nullptr, CollectPreviewRects,
                                        reinterpret_cast<LPARAM>(&current));
                    bool same = EqualRect(&screen, &previewScreen) &&
                                current.size() == previewRects.size();
                    for (size_t i = 0; same && i < current.size(); ++i)
                        same = EqualRect(&current[i], &previewRects[i]);
                    if (!same)
                        HidePreview();
                }
                if (options.previewAlwaysVisible && !previewWindow && !hud &&
                    !fullscreenBlocked)
                    ShowPreview();
                continue;
            }
            if (m.message == WM_HOTKEY && m.wParam == pickerHotkey) {
                OpenPicker();
                continue;
            }
            if (m.message == WM_HOTKEY && m.wParam == previewHotkeyId) {
                ShowPreview();
                continue;
            }
            if (m.message == toggleMessage && !m.hwnd) {
                POINT release{(LONG)m.wParam, (LONG)m.lParam};
                if (hud || !InArea(release))
                    continue;
                if (!options.allowFullscreen && FullscreenVisible())
                    continue;
                if (options.clickedMonitor) {
                    ToggleMonitor(release);
                    continue;
                }
                IShellDispatch4* shell = nullptr;
                if (SUCCEEDED(CoCreateInstance(CLSID_Shell, nullptr, CLSCTX_ALL,
                                               IID_PPV_ARGS(&shell)))) {
                    HRESULT hr = shell->ToggleDesktop();
                    Wh_Log(L"ToggleDesktop: %08X", static_cast<UINT>(hr));
                    shell->Release();
                    RaiseTaskbarButtons();
                }
            } else {
                TranslateMessage(&m);
                DispatchMessageW(&m);
            }
        }
    }
    if (refreshTimer)
        KillTimer(nullptr, refreshTimer);
    ClearTaskbarButtons();
    if (taskbarButtonClassRegistered) {
        UnregisterClassW(taskbarButtonClass, module);
        taskbarButtonClassRegistered = false;
    }
    HidePreview();
    if (hud)
        DestroyWindow(hud);
    if (hudFont)
        DeleteObject(hudFont);
    if (hotkey)
        UnregisterHotKey(nullptr, pickerHotkey);
    if (previewRegistered)
        UnregisterHotKey(nullptr, previewHotkeyId);
    if (registered)
        UnregisterClassW(hudClass, module);
    for (const auto& state : desktopWindows)
        if (state->alive)
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(state->window,
                                                             DesktopSubclass);
    desktopWindows.clear();
    std::atomic_store(&clickConfiguration,
                      std::shared_ptr<const ClickConfiguration>{});
    workerThreadId = 0;
    CoUninitialize();
    if (dpi)
        setDpi(dpi);
    return 0;
}
BOOL Wh_ModInit() {
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!stopEvent)
        return FALSE;
    settingsEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!settingsEvent) {
        CloseHandle(stopEvent);
        return FALSE;
    }
    threadHandle = CreateThread(nullptr, 0, Run, nullptr, 0, nullptr);
    if (!threadHandle) {
        CloseHandle(settingsEvent);
        CloseHandle(stopEvent);
    }
    return threadHandle != nullptr;
}
void Wh_ModUninit() {
    SetEvent(stopEvent);
    WaitForSingleObject(threadHandle, INFINITE);
    CloseHandle(threadHandle);
    CloseHandle(settingsEvent);
    CloseHandle(stopEvent);
}

void Wh_ModSettingsChanged() {
    SetEvent(settingsEvent);
}
