// ==WindhawkMod==
// @id              alt-tab-proportional-thumbnails
// @name            Alt+Tab Proportional Thumbnails
// @name:zh-TW      Alt+Tab 縮圖按視窗大小比例顯示
// @description     Scales every Alt+Tab thumbnail by the same factor, so large windows look large and small windows look small
// @description:zh-TW Alt+Tab 內所有縮圖用同一比例縮小，大視窗看起來大，小視窗看起來小
// @version         1.0
// @author          LUCAS88TSOI
// @github          https://github.com/LUCAS88TSOI
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -lshcore -lversion
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Alt+Tab Proportional Thumbnails

Windows 11 shrinks large windows to a common height in Alt+Tab and never enlarges
small ones. A 400x250 window can therefore look about as big as a 1600x1000 one.
This mod applies one common scale factor to all thumbnails, so
their relative sizes match the real windows.

![Native Alt+Tab compared with this mod](https://raw.githubusercontent.com/LUCAS88TSOI/alt-tab-proportional-thumbnails/main/images/comparison.png)

- The factor is recalculated each time Alt+Tab opens. It is as large as possible
  without Windows shrinking any thumbnail further.
- Only Alt+Tab is changed. Task View keeps its native sizes.
- Disabling the mod restores the native behavior.

## Settings

- **Fixed scale**: 0 selects the scale automatically. A value from 1 to 100
  fixes it. Windows still shrinks thumbnails that exceed its own limit, so a
  high value makes large windows lose their true proportion.
- **Minimum side**: enlarges very small thumbnails so that they stay readable.
  Those windows are then no longer shown to scale, and Windows may shrink larger
  thumbnails to make room. 0 turns this off.

## Compatibility

- For Windows 11 24H2, 25H2 and 26H2, which share the same shell files. On other
  versions the mod doesn't load.
- Tested on 26H2 (build 26300.10251), x64, on a 2560x1440 primary display at
  100% scaling. ARM64 and other scaling levels are untested.
- The mod relies on private shell symbols and on the native layout rules, which
  can change in a Windows update. In rare cases such a change could make
  explorer stop responding. If that happens, disable the mod.
- The scale is based on the primary display. If another mod, such as Alt+Tab per
  monitor, shows Alt+Tab on a different display, Windows may shrink some
  thumbnails further.
- Always-on-top windows can make Windows shrink some thumbnails further.
- Browser tabs and windows from other virtual desktops are not considered when
  the scale is selected, so Windows may shrink some thumbnails further when
  Alt+Tab lists them. Snap groups are untested.
- Sticky Notes: Alt+Tab group also changes thumbnail sizes. With both mods
  enabled, notes are not shown to scale.

## Credits

The thumbnail size hook is adapted from
[Sticky Notes: Alt+Tab group](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/sticky-notes-alt-tab-group.wh.cpp)
by Choihyunseok1.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- scalePercent: 0
  $name: Fixed scale (%)
  $name:zh-TW: 固定比例（%）
  $description: >-
    0 selects the scale automatically. 1 to 100 sets a fixed scale. Windows
    still shrinks thumbnails that exceed its own limit.
  $description:zh-TW: 0 為自動。1 至 100 為固定比例，超出原生上限的縮圖仍會被 Windows 縮小。
- minSide: 0
  $name: Minimum side (pixels)
  $name:zh-TW: 縮圖最短邊下限（像素）
  $description: >-
    Enlarges thumbnails whose shorter side is below this value. They are then no
    longer shown to scale. 0 turns this off.
  $description:zh-TW: 放大最短邊小於此數值的縮圖，這些視窗不再按比例顯示。0 為關閉。
*/
// ==/WindhawkModSettings==

/*
MIT License

Copyright (c) 2026 Choihyunseok1
Copyright (c) 2025 L3r0yThingz
Copyright (c) 2025 David Trapp (CherryDT)
Copyright (c) 2026 LUCAS88TSOI

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include <windhawk_utils.h>
#include <dwmapi.h>
#include <shellscalingapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwctype>
#include <string_view>

// Largest common scale at which native Alt+Tab shrinks no thumbnail.
//
// Mirrors the "MinRow" layout of the shell's DynamicFlowPanel in shell build
// 26100, which Windows 11 24H2, 25H2 and 26H2 share.
//
// The shell lays thumbnails out in DIPs, but uses their size in physical pixels
// as if it were in DIPs. So the work area below is divided by the display
// scale, and the window sizes are not.

constexpr WORD kShellBuild = 26100;
constexpr float kPanelShare = 0.84f;    // part of the work area used by Alt+Tab
constexpr float kPanelInset = 90.0f;    // list padding and border, both sides
constexpr float kItemMinWidth = 140.0f;
constexpr int kItemPadX = 24;           // item margins
constexpr int kItemPadY = 64;           // item margins and title
constexpr size_t kMaxLayoutWindows = 256;
constexpr size_t kMaxMonitors = 16;

struct AltTabLayout {
    float panelWidth;  // width available to one row
    double maxAspect;  // widest thumbnail, as width / height
    int minHeight;     // thumbnail height that is always available
    int maxHeight;     // thumbnail height that is never exceeded
    // The same limit as maxAspect on every monitor, 0 for unused elements.
    double monitorAspects[kMaxMonitors];
};

AltTabLayout GetAltTabLayout(float workWidth, float workHeight) {
    workWidth = std::max(workWidth, 320.0f);
    workHeight = std::max(workHeight, 320.0f);

    int height = static_cast<int>(workHeight);
    int minRow = std::min(static_cast<int>(double{0.16f} * height), 180) + 24;
    int maxRow = std::min(static_cast<int>(double{0.30f} * height), 375);
    int minHeight = std::max(minRow - kItemPadY, 1);

    return {
        .panelWidth = workWidth * kPanelShare - kPanelInset,
        .maxAspect = double{workWidth} / workHeight * 1.5,
        .minHeight = minHeight,
        .maxHeight = std::max(maxRow - kItemPadY, minHeight),
    };
}

// Thumbnail height that a window needs at scale 1.
float GetNeededHeight(const AltTabLayout& layout, const SIZE& window) {
    return std::max(static_cast<float>(window.cy),
                    static_cast<float>(window.cx / layout.maxAspect));
}

struct ThumbnailSize {
    float width, height;
};

// The shell truncates the thumbnail height and then derives the width from it.
// Returns whether the full width survives that, whichever monitor shows Alt+Tab.
bool KeepsFullWidth(const AltTabLayout& layout, const ThumbnailSize& size) {
    for (double maxAspect : layout.monitorAspects) {
        if (maxAspect <= 0) {
            break;
        }

        double aspect = std::min(maxAspect, double{size.width} / size.height);
        int height = static_cast<int>(size.width / aspect);
        if (static_cast<int>(aspect * height) < static_cast<int>(size.width)) {
            return false;
        }
    }
    return true;
}

// Scales a window and aligns the result to whole pixels. This is required, not
// cosmetic: if a thumbnail doesn't keep its full width, a row can stop growing
// just before it is full, and the shell's layout loop never ends, which hangs
// explorer. Every size that is reported to Alt+Tab must go through this function.
ThumbnailSize GetThumbnailSize(const AltTabLayout& layout,
                               float width,
                               float height,
                               float scale) {
    width = std::max(1.0f, std::floor(width * scale));
    height = std::max(1.0f, std::floor(height * scale));

    // The fractions keep the shell's own truncation on the same pixel.
    ThumbnailSize size{width + 0.99f, height + 0.0625f};

    // Only windows about as wide as a monitor allows, or wider, need more: they
    // get the widest shape that keeps its width.
    for (; size.width > width * 0.9f; size.width -= 1.0f) {
        if (KeepsFullWidth(layout, size)) {
            return size;
        }
    }

    // Rounding can rule out every such width. A height just within all limits works.
    // Limits below 1 are left out, as they never lose a pixel.
    double narrowest = layout.maxAspect;
    for (double maxAspect : layout.monitorAspects) {
        if (maxAspect >= 1) {
            narrowest = std::min(narrowest, maxAspect);
        }
    }
    size.width = width + 0.99f;
    size.height =
        std::ceil(size.width / static_cast<float>(narrowest)) + 0.0625f;
    return size;
}

struct AltTabItemWidths {
    int minimum;   // in a row of the minimum height
    int initial;   // same, but not higher than the window itself
    int unshrunk;  // with the whole thumbnail shown
};

AltTabItemWidths GetItemWidths(const AltTabLayout& layout,
                               const SIZE& window,
                               float scale) {
    auto [width, height] =
        GetThumbnailSize(layout, static_cast<float>(window.cx),
                         static_cast<float>(window.cy), scale);
    double aspect = std::min(layout.maxAspect, double{width} / height);

    auto widthAt = [&](int thumbnailHeight) {
        float limit = static_cast<float>(
            static_cast<int>(aspect * thumbnailHeight));
        return static_cast<int>(
            std::max(std::min(width, limit), kItemMinWidth) + kItemPadX);
    };

    int ownHeight = static_cast<int>(width / aspect);
    return {widthAt(layout.minHeight),
            widthAt(std::min(layout.minHeight, ownHeight)),
            widthAt(layout.maxHeight)};
}

// Splits the windows into rows like the shell does, at the minimum row height,
// and checks whether every row still fits with unshrunk thumbnails.
bool FitsUnshrunk(const AltTabLayout& layout,
                  const SIZE* windows,
                  size_t count,
                  float scale) {
    AltTabItemWidths items[kMaxLayoutWindows];
    int total = 0;
    int clampedTotal = 0;
    for (size_t i = 0; i < count; i++) {
        items[i] = GetItemWidths(layout, windows[i], scale);
        total += items[i].minimum;
        clampedTotal +=
            std::min(items[i].minimum, static_cast<int>(layout.panelWidth));
    }

    // The shell uses the fewest rows that fit.
    size_t rows = static_cast<size_t>(
        std::max(1.0, std::ceil(clampedTotal / double{layout.panelWidth})));
    for (;; rows++) {
        const int target = total / static_cast<int>(rows);
        size_t row = 0;
        int width = 0, unshrunkWidth = 0;
        int widest = 0, widestUnshrunk = 0;

        for (size_t i = 0; i < count; i++) {
            int item = items[i].initial;
            if (row + 1 < rows && (width + item / 2 > target ||
                                   width + item > layout.panelWidth)) {
                row++;
                width = unshrunkWidth = 0;
            }

            width += item;
            unshrunkWidth += items[i].unshrunk;
            widest = std::max(widest, width);
            widestUnshrunk = std::max(widestUnshrunk, unshrunkWidth);

            if (row + 1 < rows && width >= target) {
                row++;
                width = unshrunkWidth = 0;
            }
        }

        if (rows >= count || widest <= layout.panelWidth) {
            return widestUnshrunk <= layout.panelWidth;
        }
    }
}

// The windows must be in Alt+Tab order. A wrong order or a missing window can
// make the shell shrink the largest thumbnails.
float ComputeUnshrunkScale(const SIZE* windows,
                           size_t count,
                           const AltTabLayout& layout) {
    float needed = 0;
    for (size_t i = 0; i < count; i++) {
        needed = std::max(needed, GetNeededHeight(layout, windows[i]));
    }
    if (needed <= 0) {
        return 1.0f;
    }

    // Whether the windows fit does not change monotonically with the scale, as
    // the split into rows depends on it. So try each height, tallest first.
    if (count <= kMaxLayoutWindows && layout.panelWidth > 0) {
        int height = static_cast<int>(
            std::min(std::ceil(needed), static_cast<float>(layout.maxHeight)));
        for (; height > layout.minHeight; height--) {
            float scale = std::min(1.0f, height / needed);
            if (FitsUnshrunk(layout, windows, count, scale)) {
                return scale;
            }
        }
    }

    // Safe for any number and order of windows.
    return std::min(1.0f, layout.minHeight / needed);
}

struct PreviewSize {
    float width, height;
};

std::atomic<int> g_scalePercent{0};
std::atomic<int> g_minSide{0};
std::atomic<bool> g_altTabOpen{false};
std::atomic<void*> g_altTabHost{nullptr};
std::atomic<float> g_scale{1.0f};
std::atomic<double> g_monitorAspects[kMaxMonitors];

using IsWindowArranged_t = BOOL(WINAPI*)(HWND);
IsWindowArranged_t g_isWindowArranged;

bool IsAltTabWindow(HWND window) {
    if (!IsWindowVisible(window)) {
        return false;
    }

    LONG_PTR ex = GetWindowLongPtrW(window, GWL_EXSTYLE);
    if (ex & WS_EX_TOOLWINDOW) {
        return false;
    }

    if (!(ex & WS_EX_APPWINDOW) &&
        ((ex & WS_EX_NOACTIVATE) || GetWindow(window, GW_OWNER))) {
        return false;
    }

    DWORD cloaked = 0;
    DwmGetWindowAttribute(window, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    return !cloaked;
}

bool GetWorkArea(HMONITOR monitor, RECT* workArea) {
    MONITORINFO info{.cbSize = sizeof(info)};
    if (!GetMonitorInfoW(monitor, &info)) {
        return false;
    }

    *workArea = info.rcWork;
    return true;
}

bool GetRestoredSize(HWND window, SIZE* size) {
    RECT rect{};
    if (IsIconic(window)) {
        WINDOWPLACEMENT placement{.length = sizeof(placement)};
        if (!GetWindowPlacement(window, &placement)) {
            return false;
        }

        rect = placement.rcNormalPosition;
        if (placement.flags & WPF_RESTORETOMAXIMIZED) {
            GetWorkArea(MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST), &rect);
        }
    } else if (FAILED(DwmGetWindowAttribute(window, DWMWA_EXTENDED_FRAME_BOUNDS,
                                            &rect, sizeof(rect)))) {
        return false;
    }

    *size = {rect.right - rect.left, rect.bottom - rect.top};
    return size->cx > 0 && size->cy > 0;
}

bool AreSnapGroupsListed() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
        L"EnableTaskGroups", RRF_RT_REG_DWORD, nullptr, &value, &size);
    return value != 0;
}

struct AltTabWindows {
    SIZE sizes[kMaxLayoutWindows + 1];
    size_t count;
    bool listSnapGroups;
    // Monitor of the last snapped window that isn't part of a group yet.
    HMONITOR snappedMonitor;

    void Add(SIZE size) {
        // One more than the layout supports makes it use the safe scale.
        if (count < ARRAYSIZE(sizes)) {
            sizes[count++] = size;
        } else {
            sizes[count - 1].cx = std::max(sizes[count - 1].cx, size.cx);
            sizes[count - 1].cy = std::max(sizes[count - 1].cy, size.cy);
        }
    }
};

// Windows are enumerated in Z order. That is the Alt+Tab order, except that
// always-on-top windows come first.
BOOL CALLBACK AddAltTabWindow(HWND window, LPARAM param) {
    auto& windows = *reinterpret_cast<AltTabWindows*>(param);
    SIZE size;
    if (!IsAltTabWindow(window) || !GetRestoredSize(window, &size)) {
        return TRUE;
    }

    windows.Add(size);

    if (windows.listSnapGroups && g_isWindowArranged &&
        g_isWindowArranged(window)) {
        // Two snapped windows on a monitor can also be listed as a group, which
        // is as large as the work area.
        HMONITOR monitor = MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST);
        RECT area;
        if (windows.snappedMonitor != monitor) {
            windows.snappedMonitor = monitor;
        } else if (GetWorkArea(monitor, &area)) {
            windows.Add({area.right - area.left, area.bottom - area.top});
            windows.snappedMonitor = nullptr;
        }
    }

    return TRUE;
}

AltTabLayout GetMonitorLayout(HMONITOR monitor) {
    RECT area{0, 0, GetSystemMetrics(SM_CXSCREEN),
              GetSystemMetrics(SM_CYSCREEN)};
    GetWorkArea(monitor, &area);

    UINT dpiX = 96;
    UINT dpiY = 96;
    GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
    float displayScale = std::max(dpiX, 96u) / 96.0f;
    return GetAltTabLayout((area.right - area.left) / displayScale,
                           (area.bottom - area.top) / displayScale);
}

BOOL CALLBACK AddMonitorAspect(HMONITOR monitor, HDC, RECT*, LPARAM param) {
    auto& aspects = reinterpret_cast<AltTabLayout*>(param)->monitorAspects;
    auto unused = std::find(std::begin(aspects), std::end(aspects), 0.0);
    if (unused == std::end(aspects)) {
        return FALSE;
    }

    *unused = GetMonitorLayout(monitor).maxAspect;
    return TRUE;
}

void UpdateScale() {
    // The scale is chosen for the primary monitor, where Windows shows Alt+Tab.
    // Other mods can move it, so sizes are aligned for all monitors.
    AltTabLayout layout =
        GetMonitorLayout(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY));
    layout.monitorAspects[0] = layout.maxAspect;
    EnumDisplayMonitors(nullptr, nullptr, AddMonitorAspect,
                        reinterpret_cast<LPARAM>(&layout));
    std::copy(std::begin(layout.monitorAspects),
              std::end(layout.monitorAspects), g_monitorAspects);

    if (int percent = g_scalePercent; percent > 0) {
        g_scale = std::min(percent, 100) / 100.0f;
        return;
    }

    AltTabWindows windows{.listSnapGroups = AreSnapGroupsListed()};
    EnumWindows(AddAltTabWindow, reinterpret_cast<LPARAM>(&windows));
    g_scale = ComputeUnshrunkScale(windows.sizes, windows.count, layout);
}

void ScaleSize(PreviewSize* size) {
    if (!g_altTabOpen || size->width <= 0 || size->height <= 0) {
        return;
    }

    float scale = g_scale;
    if (int minSide = g_minSide; minSide > 0) {
        float needed = minSide / std::min(size->width, size->height);
        scale = std::min(1.0f, std::max(scale, needed));
    }

    AltTabLayout layout{.maxAspect = g_monitorAspects[0]};
    std::copy(std::begin(g_monitorAspects), std::end(g_monitorAspects),
              layout.monitorAspects);
    ThumbnailSize scaled =
        GetThumbnailSize(layout, size->width, size->height, scale);
    *size = {scaled.width, scaled.height};
}

using InitializeHost_t = HRESULT(WINAPI*)(void* self, void* args);
InitializeHost_t XamlAltTabViewHost_RuntimeClassInitialize_Original;
HRESULT WINAPI XamlAltTabViewHost_RuntimeClassInitialize_Hook(void* self,
                                                              void* args) {
    UpdateScale();
    g_altTabHost = self;
    g_altTabOpen = true;
    Wh_Log(L"Alt+Tab opened, scale %d/1000", static_cast<int>(g_scale * 1000));

    return XamlAltTabViewHost_RuntimeClassInitialize_Original(self, args);
}

// The thumbnail factory is shared with other views, so scaling must stop as
// soon as Alt+Tab closes.
using HostMethod_t = void(WINAPI*)(void* self);
HostMethod_t XamlAltTabViewHost_v_DismissView_Original;
void WINAPI XamlAltTabViewHost_v_DismissView_Hook(void* self) {
    Wh_Log(L"Alt+Tab closed");
    g_altTabOpen = false;
    XamlAltTabViewHost_v_DismissView_Original(self);
}

// After a very quick press, or if creating the view fails, the host is destroyed
// without being dismissed. A dismissed host can be destroyed after the next one
// is created, so other hosts are ignored.
HostMethod_t XamlAltTabViewHost_Destructor_Original;
void WINAPI XamlAltTabViewHost_Destructor_Hook(void* self) {
    if (g_altTabHost == self) {
        g_altTabHost = nullptr;
        g_altTabOpen = false;
    }
    XamlAltTabViewHost_Destructor_Original(self);
}

using CreateViewHost_t = HRESULT(WINAPI*)(void* args, void* iid, void** result);
CreateViewHost_t XamlTaskViewHost_CreateInstance_Original;
HRESULT WINAPI XamlTaskViewHost_CreateInstance_Hook(void* args,
                                                    void* iid,
                                                    void** result) {
    g_altTabOpen = false;
    return XamlTaskViewHost_CreateInstance_Original(args, iid, result);
}

using GetSourceSize_t = HRESULT(WINAPI*)(void* self, PreviewSize* size);
GetSourceSize_t Window_get_SourceSize_Original;
HRESULT WINAPI Window_get_SourceSize_Hook(void* self, PreviewSize* size) {
    HRESULT hr = Window_get_SourceSize_Original(self, size);
    if (SUCCEEDED(hr)) {
        ScaleSize(size);
    }
    return hr;
}

// Snap groups are listed through their own thumbnail factory.
GetSourceSize_t TaskGroup_get_SourceSize_Original;
HRESULT WINAPI TaskGroup_get_SourceSize_Hook(void* self, PreviewSize* size) {
    HRESULT hr = TaskGroup_get_SourceSize_Original(self, size);
    if (SUCCEEDED(hr)) {
        ScaleSize(size);
    }
    return hr;
}

void LoadSettings() {
    g_scalePercent = Wh_GetIntSetting(L"scalePercent");
    g_minSide = Wh_GetIntSetting(L"minSide");
}

// Explorer can run folder windows in separate processes, which don't host the
// switcher.
bool IsFolderWindowsProcess() {
    std::wstring_view commandLine = GetCommandLineW();
    for (std::wstring_view flag : {L"/factory", L"-embedding", L"/separate"}) {
        if (std::search(commandLine.begin(), commandLine.end(), flag.begin(),
                        flag.end(), [](wchar_t a, wchar_t b) {
                            return towlower(a) == towlower(b);
                        }) != commandLine.end()) {
            return true;
        }
    }
    return false;
}

WORD GetModuleBuild(HMODULE module) {
    HRSRC resource = FindResourceW(module, MAKEINTRESOURCEW(VS_VERSION_INFO),
                                   RT_VERSION);
    HGLOBAL data = resource ? LoadResource(module, resource) : nullptr;
    VS_FIXEDFILEINFO* info;
    UINT size;
    if (!data || !VerQueryValueW(LockResource(data), L"\\",
                                 reinterpret_cast<void**>(&info), &size)) {
        return 0;
    }
    return HIWORD(info->dwFileVersionLS);
}

BOOL Wh_ModInit() {
    if (IsFolderWindowsProcess()) {
        return FALSE;
    }

    LoadSettings();

    if (HMODULE user32 = GetModuleHandleW(L"user32.dll")) {
        g_isWindowArranged = reinterpret_cast<IsWindowArranged_t>(
            GetProcAddress(user32, "IsWindowArranged"));
    }

    HMODULE shell = LoadLibraryExW(L"twinui.pcshell.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
    HMODULE model = LoadLibraryExW(L"DesktopSwitcherDataModel.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!shell || !model) {
        Wh_Log(L"Failed to load the switcher modules");
        return FALSE;
    }

    // Sizes that don't match the native layout can hang explorer, so don't run
    // where the layout wasn't checked.
    if (WORD build = GetModuleBuild(shell); build != kShellBuild) {
        Wh_Log(L"Unsupported shell build %d", build);
        return FALSE;
    }

    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK shellHooks[] = {
        {
            {LR"(public: long __cdecl XamlAltTabViewHost::RuntimeClassInitialize(struct XamlViewHostInitializeArgs const &))"},
            &XamlAltTabViewHost_RuntimeClassInitialize_Original,
            XamlAltTabViewHost_RuntimeClassInitialize_Hook,
        },
        {
            {LR"(protected: virtual void __cdecl XamlAltTabViewHost::v_DismissView(void))"},
            &XamlAltTabViewHost_v_DismissView_Original,
            XamlAltTabViewHost_v_DismissView_Hook,
        },
        {
            {LR"(public: virtual __cdecl XamlAltTabViewHost::~XamlAltTabViewHost(void))"},
            &XamlAltTabViewHost_Destructor_Original,
            XamlAltTabViewHost_Destructor_Hook,
        },
        {
            {LR"(long __cdecl XamlTaskViewHost_CreateInstance(struct XamlViewHostInitializeArgs const &,struct _GUID const &,void * *))"},
            &XamlTaskViewHost_CreateInstance_Original,
            XamlTaskViewHost_CreateInstance_Hook,
            true,
        },
    };

    // DesktopSwitcherDataModel.dll
    WindhawkUtils::SYMBOL_HOOK modelHooks[] = {
        {
            {LR"(public: virtual long __cdecl WindowThumbnailFactoryBase::get_SourceSize(struct Windows::Foundation::Size *))"},
            &Window_get_SourceSize_Original,
            Window_get_SourceSize_Hook,
        },
        {
            {LR"(public: virtual long __cdecl TaskGroupThumbnailFactoryImpl::get_SourceSize(struct Windows::Foundation::Size *))"},
            &TaskGroup_get_SourceSize_Original,
            TaskGroup_get_SourceSize_Hook,
            true,
        },
    };

    return WindhawkUtils::HookSymbols(shell, shellHooks,
                                      ARRAYSIZE(shellHooks)) &&
           WindhawkUtils::HookSymbols(model, modelHooks, ARRAYSIZE(modelHooks));
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
