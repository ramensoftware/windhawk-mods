// ==WindhawkMod==
// @id              quick-launch-dock-plus
// @name            Quick Launch Dock Plus
// @name:zh-CN      快捷收纳栏增强版
// @description     Keep one list of apps, files, folders and websites on any combination of screen edges. Reorder once and every dock follows.
// @description:zh-CN 在屏幕任意一边或多边显示同一组应用、文件、文件夹和网址。在一处排序，其他边同步更新。支持自动隐藏、神灯动效与悬停放大。
// @version         1.0.0
// @author          tuaa-zho
// @github          https://github.com/tuaa-zho
// @include         windhawk.exe
// @compilerOptions -lshell32 -lcomdlg32 -lgdi32 -luser32 -lole32 -loleaut32 -ldwmapi -lcomctl32 -ladvapi32 -lshcore
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Quick Launch Dock Plus

Pin a folder at the top of the screen, open it from the left, then move it to the
first slot from the right. Every enabled edge shows the same shortcuts, in the
same order, with the same custom icons.

**Which dock fits your workflow?** [Quick Launch Dock](https://windhawk.net/mods/quick-launch-dock)
lets each edge hold a different set of shortcuts. Choose Plus when you want to
reach the same launcher from whichever edge is closest. Each icon is decoded
once and shared across views. Moving a shortcut changes its position everywhere.

![Genie opening and hover magnification with sample icons](https://raw.githubusercontent.com/tuaa-zho/windhawk-mods/1e19716b689752040a0ed1f52d629f824861a9b9/quick-launch-dock-plus.gif)

## Get started
1. Move the pointer to the small handle at the top centre of your primary display.
2. Drop a shortcut, file or folder onto the dock. You can also click **+** to pick
   a program, or right-click **+** to add a website or paste a path.
3. Drag an icon within the dock to reorder it. Right-click for more actions.
   **Remove from dock** removes the shortcut from every edge. It leaves the
   original file on disk.
4. Under **Dock position**, pick one edge or choose **Custom edges** and enable
   any combination. If all four are unchecked, the top edge stays available.

## Motion and placement
- The dock wraps into balanced rows at the top and bottom or columns at the
  sides. **Slots per row or column** defaults to 15, including the add button.
  Available space can change the number of slots per line.
- **Icon names** can be hidden, shown on hover or kept visible. Persistent names
  sit below icons on horizontal docks and to the right on side docks.
- In Genie mode, point at the middle 80% of the collapsed dock to open it.
  The ends stay clear to reduce accidental openings.
- The dock opens with the Genie animation. Only the pointed icon grows.
  Turn off **Hover magnification** to keep the opening animation alone, or turn
  off **Animations** for immediate transitions.
- The trigger follows the Windows work area. With a bottom taskbar, the lower
  dock appears just above it. Only the primary monitor is supported. The dock follows changes to its display scale.
- **Hide in full screen** also disables edge triggers for maximized apps by default.
  Choose **Full screen only** under **When to hide** to keep the dock available
  in maximized windows. Restore the window or return to the desktop to use the dock.
- Dragging from an elevated app may be blocked by Windows.
- The dock runs in a dedicated Windhawk process. When using a custom process
  allowlist, allow the Windhawk tool host. A separate copy of the original dock
  can overlap these panels. Disable it first.

## Storage and credits
This fork has its own per-user list. It starts empty and does not import or
modify another mod's shortcuts. URLs use a local globe icon or an image you
choose. Site icons are not fetched. Only the explicit **Paste** action reads
clipboard text.

Based on [Quick Launch Dock 1.1.0](https://windhawk.net/mods/quick-launch-dock)
by [cheliks1123](https://github.com/cheliks1123). This independent fork adds a
shared list, single-edge presets, a centred Genie trigger, fixed-centre icon
sampling, and English and Simplified Chinese controls.

---

# 快捷收纳栏增强版

顶部添加的文件夹，左侧也能打开。在右侧把它拖到第一位，其他方向会一起更新。
四边共用一套快捷方式、排列和自定义图标。

**如何选择？** 原版 Quick Launch Dock 适合按屏幕边缘分组存放快捷方式。
增强版适合从离鼠标最近的一侧打开同一套应用。各边共用解码后的图标，
在任意一边调整顺序，其他边同步更新。

## 第一次使用
1. 把鼠标移到主屏幕顶部中间的小横条上，展开收纳栏。
2. 拖入快捷方式、文件或文件夹。也可以单击 **+** 选择程序，右键单击 **+** 添加网址或粘贴路径。
3. 在同一条收纳栏内拖动图标即可排序。右键选择 **从收纳栏移除** 会同步移除四边的入口，
   磁盘上的原始文件会保留。
4. 在 **收纳栏位置** 选择一个方向，或选 **多边自选** 后勾选任意组合。全部取消时默认保留顶部。

## 动画与位置
- 顶部和底部自动换行，左右两侧自动换列。**每行或每列的格数** 默认为 15，包含加号。收纳栏根据可用空间调整每排数量并均匀分布图标。
- **图标名称** 可选隐藏、悬停显示或始终显示。始终显示时，顶部和底部的名称在图标下方，两侧的名称在图标右侧。
- 神灯模式下，移到收起后短条中间约 80% 的区域即可展开。两端留空，减少误触。
- 默认采用神灯展开。只有鼠标指向的图标会放大，中心位置保持不变。关闭 **悬停放大** 可单独保留展开动画。
  关闭 **动画** 后，状态直接切换。
- 收纳栏沿主显示器的工作区边缘显示。任务栏在底部时，下方收纳栏会出现在任务栏上方。切换主屏或更改显示缩放时，图标和触发范围会自动调整。
- **全屏时隐藏** 默认在前台应用全屏或最大化时禁用边缘触发。还原窗口或回到桌面后恢复。若希望在最大化时使用收纳栏，可将 **隐藏范围** 设为 **仅全屏**。
- Windows 可能阻止从以管理员身份运行的程序拖入文件。
- 模块由 Windhawk 独立进程运行。如果设置了进程白名单，请允许 Windhawk 的工具宿主。
  原版与增强版同时启用时可能重叠，建议先禁用原版。

## 数据和来源
增强版使用独立的本地列表，首次安装为空，不会读取或改动其他模块的快捷方式。
网址默认使用本地图标，也可以手动换图。模块不会下载站点图标，仅在选择粘贴时读取剪贴板文本。

本模块基于 cheliks1123 的 Quick Launch Dock 1.1.0 独立开发，感谢原作者。
*/
// ==/WindhawkModReadme==

/*
MIT License

Copyright (c) 2026 cheliks1123 (Quick Launch Dock 1.1.0)
Copyright (c) 2026 tuaa-zho (Quick Launch Dock Plus modifications)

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

// ==WindhawkModSettings==
/*
- dockPosition: "top"
  $name: "Dock position"
  $name:zh-CN: "收纳栏位置"
  $description: "All edges share one list. Choose Custom edges to use the four switches below."
  $description:zh-CN: "四边共用一套图标。选择“多边自选”后，下方四个开关才会生效。"
  $options:
  - top: "Top"
  - bottom: "Bottom"
  - left: "Left"
  - right: "Right"
  - multi: "Custom edges"
  $options:zh-CN:
  - top: "顶部"
  - bottom: "底部"
  - left: "左侧"
  - right: "右侧"
  - multi: "多边自选"
- panelTop: true
  $name: "Top (custom edges)"
  $name:zh-CN: "多边自选 · 顶部"
- panelBottom: false
  $name: "Bottom (custom edges)"
  $name:zh-CN: "多边自选 · 底部"
- panelLeft: false
  $name: "Left (custom edges)"
  $name:zh-CN: "多边自选 · 左侧"
- panelRight: false
  $name: "Right (custom edges)"
  $name:zh-CN: "多边自选 · 右侧"
- autoHide: true
  $name: "Auto-hide"
  $name:zh-CN: "自动隐藏"
  $description: "Move to the handle at the centre of the selected edge to reopen."
  $description:zh-CN: "将鼠标移近所选边缘中间的短条即可展开。"
- hideInFullscreen: true
  $name: Hide in full screen
  $name:zh-CN: 全屏时隐藏
- fullscreenScope: "includeMaximized"
  $name: When to hide
  $name:zh-CN: 隐藏范围
  $description: Requires the switch above. Restore the window or return to the desktop to use the dock.
  $description:zh-CN: 开启上方开关后生效。还原窗口或回到桌面即可恢复触发。
  $options:
  - includeMaximized: "Full screen and maximized"
  - fullscreenOnly: "Full screen only"
  $options:zh-CN:
  - includeMaximized: "全屏和最大化"
  - fullscreenOnly: "仅全屏"
- showPlus: true
  $name: "Show the + button"
  $name:zh-CN: "显示添加按钮"
  $description: "Always visible when the dock is empty. Right-click to add a website or paste a path."
  $description:zh-CN: "列表为空时始终显示加号。右键单击加号可添加网址或粘贴路径。"
- showRunning: false
  $name: "Show running indicators"
  $name:zh-CN: "标记正在运行的程序"
  $description: "Periodically checks running processes. Leave off to reduce background work."
  $description:zh-CN: "开启后会定期检查运行中的进程。关闭可减少后台开销。"
- useTargetIcon: true
  $name: "Use the shortcut target’s icon"
  $name:zh-CN: "使用快捷方式目标的图标"
- animations: true
  $name: "Animations"
  $name:zh-CN: "动画"
  $description: "Turn off for instant transitions."
  $description:zh-CN: "关闭后直接切换状态。"
- animationStyle: "genie"
  $name: "Opening effect"
  $name:zh-CN: "展开动效"
  $description: "Genie opens over the middle 80% of the collapsed dock."
  $description:zh-CN: "神灯模式下，收起后短条中间约 80% 的区域可触发展开。"
  $options:
  - genie: "Genie"
  - slide: "Slide"
  - jelly: "Jelly"
  - ripple: "Ripple"
  - fade: "Fade"
  - oval: "Oval"
  - drop: "Drop"
  $options:zh-CN:
  - genie: "神灯"
  - slide: "滑动"
  - jelly: "弹性"
  - ripple: "波纹"
  - fade: "淡入淡出"
  - oval: "椭圆"
  - drop: "水滴"
- magnify: true
  $name: "Hover magnification"
  $name:zh-CN: "悬停放大"
  $description: "Enlarge just the icon under the pointer by up to 30% without moving its centre."
  $description:zh-CN: "只有鼠标指向的图标会放大，最多放大 30%，中心位置保持不变。"
- animationSpeed: 100
  $name: "Animation speed (%)"
  $name:zh-CN: "动画速度（%）"
  $description: "20–300. Higher values speed up transitions."
  $description:zh-CN: "范围 20–300。数值越大，动画越快。"
- refreshRate: "auto"
  $name: "Animation frame rate"
  $name:zh-CN: "动画帧率"
  $description: "Auto follows the desktop compositor. High fixed rates may increase CPU use."
  $description:zh-CN: "自动跟随桌面合成器。固定高帧率可能增加 CPU 占用。"
  $options:
  - auto: "Automatic"
  - hz120: "120 FPS"
  - hz144: "144 FPS"
  - hz180: "180 FPS"
  - hz240: "240 FPS"
  - hz360: "360 FPS"
  $options:zh-CN:
  - auto: "自动"
  - hz120: "120 帧/秒"
  - hz144: "144 帧/秒"
  - hz180: "180 帧/秒"
  - hz240: "240 帧/秒"
  - hz360: "360 帧/秒"
- iconNames: "hover"
  $name: "Icon names"
  $name:zh-CN: "图标名称"
  $description: "Persistent names appear below icons on top and bottom docks and to the right on side docks. Hover over a shortened name to read it in full."
  $description:zh-CN: "始终显示时，顶部和底部的名称在图标下方，两侧的名称在图标右侧。悬停可查看被截短的完整名称。"
  $options:
  - hidden: "Hidden"
  - hover: "On hover"
  - always: "Always visible"
  $options:zh-CN:
  - hidden: "隐藏"
  - hover: "悬停显示"
  - always: "始终显示"
- wrapAfter: 15
  $name: "Slots per row or column"
  $name:zh-CN: "每行或每列的格数"
  $description: "1–100, including the add button. Rows and columns are balanced to fit the available space."
  $description:zh-CN: "范围 1–100，包含加号。根据可用空间自动换行或换列，均匀排列图标。"
- iconSize: 36
  $name: "Icon size"
  $name:zh-CN: "图标大小"
  $description: "16–96 logical pixels."
  $description:zh-CN: "范围 16–96 逻辑像素。"
- iconPadding: 8
  $name: "Padding around each icon"
  $name:zh-CN: "图标四周留白"
  $description: "0–40 logical pixels."
  $description:zh-CN: "范围 0–40 逻辑像素。"
- panelPadding: 4
  $name: "Inner dock margin"
  $name:zh-CN: "收纳栏内边距"
  $description: "0–40 logical pixels."
  $description:zh-CN: "范围 0–40 逻辑像素。"
- panelThickness: 0
  $name: "Minimum thickness"
  $name:zh-CN: "最小厚度"
  $description: "0–300 logical pixels. Set to 0 for automatic sizing."
  $description:zh-CN: "范围 0–300 逻辑像素。填 0 自动适配。"
- cornerRadius: 12
  $name: "Corner radius"
  $name:zh-CN: "圆角半径"
  $description: "0–40 logical pixels."
  $description:zh-CN: "范围 0–40 逻辑像素。"
- opacity: 100
  $name: "Opacity (%)"
  $name:zh-CN: "不透明度（%）"
  $description: "10–100. At 100 the dock is opaque."
  $description:zh-CN: "范围 10–100。100 表示完全不透明。"
- glass: false
  $name: "Glass effect"
  $name:zh-CN: "玻璃效果"
- followTheme: false
  $name: "Follow Windows colours"
  $name:zh-CN: "跟随 Windows 配色"
  $description: "Overrides the four colours below."
  $description:zh-CN: "开启后会覆盖下面四项自定义颜色。"
- bgColor: "#202020"
  $name: "Background"
  $name:zh-CN: "背景色"
  $description: "Use #RRGGBB."
  $description:zh-CN: "使用 #RRGGBB 格式。"
- hoverColor: "#424242"
  $name: "Hover highlight"
  $name:zh-CN: "悬停高亮色"
  $description: "Use #RRGGBB. Visible when magnification is off."
  $description:zh-CN: "使用 #RRGGBB 格式。关闭悬停放大时可见。"
- accentColor: "#BEBEBE"
  $name: "Accent"
  $name:zh-CN: "强调色"
  $description: "Use #RRGGBB."
  $description:zh-CN: "使用 #RRGGBB 格式。"
- borderColor: "#464646"
  $name: "Border"
  $name:zh-CN: "边框色"
  $description: "Use #RRGGBB."
  $description:zh-CN: "使用 #RRGGBB 格式。"
*/
// ==/WindhawkModSettings==

#if __has_include(<windhawk_tool_mod.h>)
#include <windhawk_tool_mod.h>
#endif

#include <shellscalingapi.h>
#include <windows.h>

#include <commctrl.h>
#include <commdlg.h>
#include <dwmapi.h>
#include <exdisp.h>
#include <math.h>
#include <sddl.h>
#include <servprov.h>
#include <shellapi.h>
#include <shldisp.h>
#include <shlobj.h>
#include <stddef.h>
#include <tlhelp32.h>
#include <windowsx.h>

#include <algorithm>
#include <atomic>
#include <memory>
#include <string>
#include <vector>

struct GpPointF {
    float x, y;
};

struct GpStartupInput {
    UINT32 version;
    void* debugCallback;
    BOOL suppressBackgroundThread;
    BOOL suppressExternalCodecs;
};

static struct {
    HMODULE mod = nullptr;
    ULONG_PTR token = 0;
    bool ok = false;

    int(WINAPI* Startup)(ULONG_PTR*, const GpStartupInput*, void*);
    void(WINAPI* Shutdown)(ULONG_PTR);
    int(WINAPI* CreateBitmapFromScan0)(int, int, int, int, BYTE*, void**);
    int(WINAPI* GetImageGraphicsContext)(void*, void**);
    int(WINAPI* DeleteGraphics)(void*);
    int(WINAPI* SetSmoothing)(void*, int);
    int(WINAPI* SetInterp)(void*, int);
    int(WINAPI* SetPixOff)(void*, int);
    int(WINAPI* Clear)(void*, UINT32);
    int(WINAPI* CreateFill)(UINT32, void**);
    int(WINAPI* DelBrush)(void*);
    int(WINAPI* CreatePath)(int, void**);
    int(WINAPI* DeletePath)(void*);
    int(WINAPI* AddArc)(void*, float, float, float, float, float, float);
    int(WINAPI* ClosePathFig)(void*);
    int(WINAPI* FillPath)(void*, void*, void*);
    int(WINAPI* DrawPath)(void*, void*, void*);
    int(WINAPI* CreatePen)(UINT32, float, int, void**);
    int(WINAPI* DelPen)(void*);
    int(WINAPI* SetPenStartCap)(void*, int);
    int(WINAPI* SetPenEndCap)(void*, int);
    int(WINAPI* DrawLine)(void*, void*, float, float, float, float);
    int(WINAPI* BitmapFromHICON)(HICON, void**);
    int(WINAPI* DisposeImage)(void*);
    int(WINAPI* DrawImageRect)(void*, void*, float, float, float, float);
    int(WINAPI* GetImageWidth)(void*, UINT*);
    int(WINAPI* GetImageHeight)(void*, UINT*);
    int(WINAPI* SetClipPath)(void*, void*, int);
    int(WINAPI* AddPathLine)(void*, float, float, float, float);
    int(WINAPI* AddPathBezier)(void*,
                               float,
                               float,
                               float,
                               float,
                               float,
                               float,
                               float,
                               float);
    int(WINAPI* AddPathEllipse)(void*, float, float, float, float);
    int(WINAPI* ResetClip)(void*);
    int(WINAPI* TranslateWorld)(void*, float, float, int);
    int(WINAPI* ResetWorld)(void*);
    int(WINAPI* DrawImageRectRect)(void*,
                                   void*,
                                   float,
                                   float,
                                   float,
                                   float,
                                   float,
                                   float,
                                   float,
                                   float,
                                   int,
                                   void*,
                                   void*,
                                   void*);
    int(WINAPI* CreateImageAttributes)(void**);
    int(WINAPI* DisposeImageAttributes)(void*);
    int(WINAPI* SetImageAttrColorMatrix)(void*,
                                         int,
                                         BOOL,
                                         const void*,
                                         const void*,
                                         int);
    int(WINAPI* SetImageAttrWrapMode)(void*, int, UINT32, BOOL);
    int(WINAPI* BitmapFromFile)(PCWSTR, void**);
    int(WINAPI* CreateLineBrush)(const void*,
                                 const void*,
                                 UINT32,
                                 UINT32,
                                 int,
                                 void**);
} Gp;

#define GP_LOAD(field, sym)                          \
    Gp.field = reinterpret_cast<decltype(Gp.field)>( \
        (void*)GetProcAddress(Gp.mod, sym));         \
    if (!Gp.field)                                   \
        return false;

static bool GpInit() {
    Gp.mod =
        LoadLibraryExW(L"gdiplus.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!Gp.mod)
        return false;
    GP_LOAD(Startup, "GdiplusStartup");
    GP_LOAD(Shutdown, "GdiplusShutdown");
    GP_LOAD(CreateBitmapFromScan0, "GdipCreateBitmapFromScan0");
    GP_LOAD(GetImageGraphicsContext, "GdipGetImageGraphicsContext");
    GP_LOAD(DeleteGraphics, "GdipDeleteGraphics");
    GP_LOAD(SetSmoothing, "GdipSetSmoothingMode");
    GP_LOAD(SetInterp, "GdipSetInterpolationMode");
    GP_LOAD(SetPixOff, "GdipSetPixelOffsetMode");
    GP_LOAD(Clear, "GdipGraphicsClear");
    GP_LOAD(CreateFill, "GdipCreateSolidFill");
    GP_LOAD(DelBrush, "GdipDeleteBrush");
    GP_LOAD(CreatePath, "GdipCreatePath");
    GP_LOAD(DeletePath, "GdipDeletePath");
    GP_LOAD(AddArc, "GdipAddPathArc");
    GP_LOAD(ClosePathFig, "GdipClosePathFigure");
    GP_LOAD(FillPath, "GdipFillPath");
    GP_LOAD(DrawPath, "GdipDrawPath");
    GP_LOAD(CreatePen, "GdipCreatePen1");
    GP_LOAD(DelPen, "GdipDeletePen");
    GP_LOAD(SetPenStartCap, "GdipSetPenStartCap");
    GP_LOAD(SetPenEndCap, "GdipSetPenEndCap");
    GP_LOAD(DrawLine, "GdipDrawLine");
    GP_LOAD(BitmapFromHICON, "GdipCreateBitmapFromHICON");
    GP_LOAD(DisposeImage, "GdipDisposeImage");
    GP_LOAD(DrawImageRect, "GdipDrawImageRect");
    GP_LOAD(GetImageWidth, "GdipGetImageWidth");
    GP_LOAD(GetImageHeight, "GdipGetImageHeight");
    GP_LOAD(SetClipPath, "GdipSetClipPath");
    GP_LOAD(AddPathLine, "GdipAddPathLine");
    GP_LOAD(AddPathBezier, "GdipAddPathBezier");
    GP_LOAD(AddPathEllipse, "GdipAddPathEllipse");
    GP_LOAD(ResetClip, "GdipResetClip");
    GP_LOAD(TranslateWorld, "GdipTranslateWorldTransform");
    GP_LOAD(ResetWorld, "GdipResetWorldTransform");
    GP_LOAD(DrawImageRectRect, "GdipDrawImageRectRect");
    GP_LOAD(CreateImageAttributes, "GdipCreateImageAttributes");
    GP_LOAD(DisposeImageAttributes, "GdipDisposeImageAttributes");
    GP_LOAD(SetImageAttrColorMatrix, "GdipSetImageAttributesColorMatrix");
    GP_LOAD(SetImageAttrWrapMode, "GdipSetImageAttributesWrapMode");
    GP_LOAD(BitmapFromFile, "GdipCreateBitmapFromFile");
    GP_LOAD(CreateLineBrush, "GdipCreateLineBrush");

    GpStartupInput in{1, nullptr, FALSE, FALSE};
    if (Gp.Startup(&Gp.token, &in, nullptr) != 0)
        return false;
    Gp.ok = true;
    return true;
}

static UINT32 Argb(COLORREF c, int a) {
    a = std::clamp(a, 0, 255);
    return ((UINT32)a << 24) | ((UINT32)GetRValue(c) << 16) |
           ((UINT32)GetGValue(c) << 8) | (UINT32)GetBValue(c);
}

static COLORREF Mix(COLORREF a, COLORREF b, float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    int r = (int)(GetRValue(a) + (GetRValue(b) - GetRValue(a)) * t);
    int g = (int)(GetGValue(a) + (GetGValue(b) - GetGValue(a)) * t);
    int bl = (int)(GetBValue(a) + (GetBValue(b) - GetBValue(a)) * t);
    return RGB(r, g, bl);
}

static float SmoothStep(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

static float JellySpring(float x) {
    x = std::max(0.0f, x);
    return 1.0f - expf(-5.5f * x) * cosf(15.0f * x);
}

static float LinearT(float p) {
    p = std::clamp(p, 0.0f, 0.9955f);
    return std::clamp(-logf(1.0f - p) / 5.4f, 0.0f, 1.0f);
}

struct NameMask {
    int width = 0, height = 0;
    bool clipped = false;
    std::vector<BYTE> alpha;
};
// Only the UI thread accesses the model. Panels share the decoded images,
// while their position, hover, press and animation state stay independent.
struct IconImages {
    void* img = nullptr;
    void* imgBig = nullptr;
    int sampleSide = 0;
    std::vector<UINT32> sample;
    IconImages() = default;
    IconImages(const IconImages&) = delete;
    IconImages& operator=(const IconImages&) = delete;
    ~IconImages() {
        if (img)
            Gp.DisposeImage(img);
        if (imgBig)
            Gp.DisposeImage(imgBig);
    }
};

struct Shortcut {
    std::wstring path;
    std::wstring name;
    std::wstring iconPath;
    std::wstring exeKey;
    std::wstring exeName;
    std::shared_ptr<const IconImages> images;
};

// Last successfully saved state, also used for rollback and newly enabled
// edges.
[[clang::no_destroy]] static std::vector<Shortcut> g_shortcuts;

struct Item : Shortcut {
    NameMask label;
    float pos = 0;
    float lane = 0;
    float hover = 0;
    float appear = 1;
    bool running = false;
    float runA = 0;
    float wave = 0;
    float pressA = 0;
};

struct PlusAnim {
    float wave = 0;
    float pos = 0;
    float lane = 0;
    float hover = 0;
};

struct Surf {
    HDC dc = nullptr;
    HBITMAP dib = nullptr;
    HGDIOBJ old = nullptr;
    int w = 0, h = 0;
    UINT32* pixels = nullptr;
    void* bmp = nullptr;
    void* gfx = nullptr;
};

struct Panel {
    int edge = 0;
    bool horiz = false;
    bool atMax = true;

    std::vector<Item> items;
    PlusAnim plus;
    HWND hwnd = nullptr;
    HWND tip = nullptr;
    NameMask addLabel;
    int tipIndex = -1, tipPending = -1;
    DWORD tipSince = 0;
    std::wstring tipText;
    int lastCell = 0;

    float intro = 1.0f;
    int across = 1, lanes = 1;

    bool expanded = true;
    bool tracking = false;
    int hover = -1;
    int pressIdx = -1;
    POINT pressPt{0, 0};
    int outsideTicks = 0;
    double easeTarget = -1, easeTime = 0, easeFrom = 0;
    int toolCount = 0;

    double curW = 0, curH = 0, tgtW = 0, tgtH = 0;
    bool animRunning = false;
    double lastT = 0;

    HDC memDc = nullptr;
    HBITMAP dib = nullptr;
    HGDIOBJ oldBmp = nullptr;
    int dibW = 0, dibH = 0;
    UINT32* pixels = nullptr;
    void* surf = nullptr;
    void* gfx = nullptr;
    Surf warp;
};

static HANDLE g_thread = nullptr;
static std::atomic<bool> g_stop = false;
static DWORD g_threadId = 0;
static bool g_modal = false;
static int g_dpi = 96;
static std::atomic<HWND> g_ctrl{nullptr};
static std::vector<Panel*> g_panels;
static Panel* P = nullptr;
static bool g_dragActive = false;
static Panel* g_dragOwner = nullptr;
static int g_dragIdx = -1;
static std::wstring g_userSuffix;

struct PanelScope {
    Panel* saved;
    explicit PanelScope(Panel* p) : saved(P) { P = p; }
    ~PanelScope() { P = saved; }
};

static struct {
    bool single = true;
    bool panels[4] = {true, false, false, false};
    enum { Hidden, Hover, Always } names = Hover;
    int wrapAfter = 15;
    int icon = 36;
    bool autoHide = true;
    bool hideFs = true;
    bool hideMaximized = true;
    bool anim = true;
    int opacity = 100;
    bool glass = false;
    int style = 0;
    bool magnify = false;
    float speed = 0.25f;
    int fps = 0;
    int radius = 12;
    bool followTheme = false;
    bool showRunning = true;
    bool showPlus = true;
    bool useTargetIcon = true;
    int thickness = 0;
    int iconPad = 8;
    int panelPad = 4;
    COLORREF bg = RGB(0x20, 0x20, 0x20);
    COLORREF hover = RGB(0x42, 0x42, 0x42);
    COLORREF accent = RGB(0xBE, 0xBE, 0xBE);
    COLORREF border = RGB(0x46, 0x46, 0x46);
} g_cfg;

static float StyleTau() {
    switch (g_cfg.style) {
        case 3:
            return 0.085f;
        case 4:
            return 0.06f;
        default:
            return 0.055f;
    }
}

static float ExpandTau() {
    switch (g_cfg.style) {
        case 1:
        case 2:
            return 0.2f;
        default:
            return StyleTau();
    }
}

constexpr UINT WM_RELOAD = WM_APP + 1;
constexpr UINT_PTR kTickId = 1;
constexpr wchar_t kClass[] = L"WhQuickLaunchDockPlusWnd";

enum {
    ID_OPEN = 1,
    ID_ADMIN,
    ID_FOLDER,
    ID_REMOVE,
    ID_UP,
    ID_DOWN,
    ID_PICK,
    ID_PASTE,
    ID_ICON,
    ID_ICON_RESET,
    ID_URL
};

static int Sc(int v) {
    return MulDiv(v, g_dpi, 96);
}
static int IconPx() {
    return Sc(g_cfg.icon);
}
static int BigPx() {
    return (int)(IconPx() * (g_cfg.magnify ? 1.4f : 1.15f) + 0.5f);
}
static int Pad() {
    // Reserve space for two neighbours at peak zoom.
    int minPad = g_cfg.magnify ? (IconPx() * 15 + 99) / 100 : 0;
    return std::max(minPad, Sc(g_cfg.iconPad));
}
static int Margin() {
    return Sc(g_cfg.panelPad);
}
static int StripW() {
    return Sc(6);
}
static int SlotSize() {
    return IconPx() + Pad() * 2;
}
static bool InlineNames() {
    return g_cfg.names == decltype(g_cfg)::Always;
}
static bool NamesBelow() {
    return InlineNames() && P->horiz;
}
static int CellWidth() {
    if (NamesBelow())
        return std::max(Sc(90), SlotSize());
    return SlotSize() + (InlineNames() ? Sc(92) : 0);
}
static int CellHeight() {
    return SlotSize() + (NamesBelow() ? Sc(22) : 0);
}
static int AlongStep() {
    return P->horiz ? CellWidth() : CellHeight();
}
static int CrossStep() {
    return P->horiz ? CellHeight() : CellWidth();
}
static PCWSTR AddCaption() {
    return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_CHINESE ? L"添加"
                                                                     : L"Add";
}
static int FullW() {
    return std::max(CrossStep() * P->lanes + Margin() * 2, Sc(g_cfg.thickness));
}
static int CrossOff() {
    return (FullW() - CrossStep() * P->lanes) / 2;
}
static bool PlusVisible() {
    return g_cfg.showPlus || P->items.empty();
}
static int TotalSlots() {
    return (int)P->items.size() + (PlusVisible() ? 1 : 0);
}
static bool Expanded() {
    return !g_cfg.autoHide || P->expanded;
}

static bool IsRu() {
    return (GetUserDefaultUILanguage() & 0x3FF) == LANG_RUSSIAN;
}
static bool IsZh() {
    return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_CHINESE;
}
static PCWSTR Tr(PCWSTR en, PCWSTR ru, PCWSTR zh) {
    return IsZh() ? zh : IsRu() ? ru : en;
}

static HMONITOR PrimaryMon() {
    return MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
}

// The tool runs per-monitor aware. System DPI can stay at the sign-in value
// after the user changes the primary monitor or its scale.
static int PrimaryDpi() {
    UINT x = 0, y = 0;
    if (SUCCEEDED(GetDpiForMonitor(PrimaryMon(), MDT_EFFECTIVE_DPI, &x, &y)) &&
        x)
        return static_cast<int>(x);
    return g_dpi;
}

static bool g_dpiReloadPending = false;

static void OnDisplayChanged() {
    // Keep using the old metrics until the controller can update every view
    // together. WM_DPICHANGED can arrive during a drag or a modal dialog.
    if (!g_dpiReloadPending && PrimaryDpi() != g_dpi) {
        if (HWND ctrl = g_ctrl.load()) {
            g_dpiReloadPending = PostMessageW(ctrl, WM_RELOAD, 0, 0) != FALSE;
        }
    }
}

static RECT WorkArea() {
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(PrimaryMon(), &mi);
    return mi.rcWork;
}

// "Along" follows the screen edge. Lane 0 always touches the outer edge.
static int FitCells(int pixels, int reserve, int step) {
    return std::max(1, (pixels - reserve - 2 * Margin()) / step);
}
static int MaxItems() {
    RECT r = WorkArea();
    // A shared collection must fit either orientation at the current scale.
    auto capacity = [&](int w, int h) {
        return FitCells(r.right - r.left, Sc(40), w) *
               FitCells(r.bottom - r.top, Sc(40), h);
    };
    int slots = capacity(SlotSize(), SlotSize());
    if (InlineNames())
        slots = std::min(
            capacity(std::max(Sc(90), SlotSize()), SlotSize() + Sc(22)),
            capacity(SlotSize() + Sc(92), SlotSize()));
    return std::max(1, slots - (g_cfg.showPlus ? 1 : 0));
}
static int CeilDiv(int n, int d) {
    return (n + d - 1) / d;
}
static void ArrangeGrid() {
    const RECT r = WorkArea();
    const int length = P->horiz ? r.right - r.left : r.bottom - r.top;
    const int depth = P->horiz ? r.bottom - r.top : r.right - r.left;
    const int count = TotalSlots();
    const int cap = FitCells(length, Sc(40), AlongStep());
    const int maxLanes = FitCells(depth, Sc(40), CrossStep());
    const int perLine =
        std::max(std::min(g_cfg.wrapAfter, cap), CeilDiv(count, maxLanes));
    P->lanes = CeilDiv(count, perLine);
    P->across = CeilDiv(count, P->lanes);
}
static int LaneLength(int k) {
    const int n = TotalSlots();
    return n / P->lanes + (k < n % P->lanes);
}
static int LaneStart(int k) {
    const int n = TotalSlots();
    return k * (n / P->lanes) + std::min(k, n % P->lanes);
}
static int LaneFor(int i) {
    const int n = TotalSlots(), more = n % P->lanes, base = n / P->lanes;
    const int cut = (base + 1) * more;
    return i < cut ? i / (base + 1) : more + (i - cut) / std::max(1, base);
}
static int PhysicalLane(int k) {
    return P->atMax ? P->lanes - 1 - k : k;
}
static int LaneInset(int k) {
    return (P->across - LaneLength(k)) * AlongStep() / 2;
}
static float ColumnFor(int i, int k) {
    return float(i - LaneStart(k)) + float(LaneInset(k)) / AlongStep();
}
static RECT SlotRect(int i) {
    int s = AlongStep(), k = LaneFor(i);
    int c = CrossOff() + PhysicalLane(k) * CrossStep();
    int a = Margin() + LaneInset(k) + (i - LaneStart(k)) * s;
    if (P->horiz)
        return RECT{a, c, a + s, c + CrossStep()};
    return RECT{c, a, c + CrossStep(), a + s};
}
static int CellAt(POINT pt, bool drag) {
    const int s = AlongStep(), c = CrossOff();
    int x = P->horiz ? pt.y : pt.x;
    const int y = P->horiz ? pt.x : pt.y;
    if (!drag && (x < 0 || x >= FullW()))
        return -1;
    const int lane =
        PhysicalLane(std::clamp((x - c) / CrossStep(), 0, P->lanes - 1));
    int a = y - Margin() - LaneInset(lane);
    if (!drag && (a < 0 || a >= LaneLength(lane) * s))
        return -1;
    return LaneStart(lane) + std::clamp(a / s, 0, LaneLength(lane) - 1);
}
static int HitTest(POINT pt) {
    if (!Expanded())
        return -1;
    // Anchor the final grid to the outer edge while the window expands.
    if (P->atMax && P->lanes > 1 && P->curW < FullW()) {
        RECT client{};
        if (GetClientRect(P->hwnd, &client)) {
            if (P->horiz)
                pt.y += FullW() - client.bottom;
            else
                pt.x += FullW() - client.right;
        }
    }
    return CellAt(pt, false);
}

static double NowSec() {
    static double freq = 0;
    if (freq == 0) {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        freq = (double)f.QuadPart;
    }
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / freq;
}

static COLORREF ParseColor(PCWSTR s, COLORREF def) {
    if (!s)
        return def;
    if (*s == L'#')
        s++;
    if (wcslen(s) != 6)
        return def;
    wchar_t* end = nullptr;
    unsigned long v = wcstoul(s, &end, 16);
    if (!end || *end)
        return def;
    return RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
}

static COLORREF ColorSetting(PCWSTR name, COLORREF def) {
    PCWSTR s = Wh_GetStringSetting(name);
    COLORREF c = ParseColor(s, def);
    if (s)
        Wh_FreeStringSetting(s);
    return c;
}

static void ApplySystemTheme() {
    DWORD light = 0, sz = sizeof(light);
    bool dark = true;
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Pe"
                     L"rsonalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light,
                     &sz) == ERROR_SUCCESS) {
        dark = light == 0;
    }
    COLORREF neutral;
    if (dark) {
        g_cfg.bg = RGB(0x20, 0x20, 0x20);
        g_cfg.hover = RGB(0x42, 0x42, 0x42);
        g_cfg.border = RGB(0x46, 0x46, 0x46);
        neutral = RGB(0xBE, 0xBE, 0xBE);
    } else {
        g_cfg.bg = RGB(0xF3, 0xF3, 0xF3);
        g_cfg.hover = RGB(0xDA, 0xDA, 0xDA);
        g_cfg.border = RGB(0xC8, 0xC8, 0xC8);
        neutral = RGB(0x5F, 0x5F, 0x5F);
    }
    g_cfg.accent = neutral;
    DWORD col = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&col, &opaque))) {
        COLORREF c = RGB((col >> 16) & 255, (col >> 8) & 255, col & 255);
        auto lum = [](COLORREF x) {
            return (0.2126 * GetRValue(x) + 0.7152 * GetGValue(x) +
                    0.0722 * GetBValue(x)) /
                   255.0;
        };
        if (fabs(lum(c) - lum(g_cfg.bg)) >= 0.25)
            g_cfg.accent = c;
    }
}

static void LoadSettings() {
    g_cfg.panels[0] = Wh_GetIntSetting(L"panelRight") != 0;
    g_cfg.panels[1] = Wh_GetIntSetting(L"panelLeft") != 0;
    g_cfg.panels[2] = Wh_GetIntSetting(L"panelTop") != 0;
    g_cfg.panels[3] = Wh_GetIntSetting(L"panelBottom") != 0;
    PCWSTR position = Wh_GetStringSetting(L"dockPosition");
    const int edge = !position                          ? 2
                     : wcscmp(position, L"multi") == 0  ? -1
                     : wcscmp(position, L"right") == 0  ? 0
                     : wcscmp(position, L"left") == 0   ? 1
                     : wcscmp(position, L"bottom") == 0 ? 3
                                                        : 2;
    if (position)
        Wh_FreeStringSetting(position);
    g_cfg.single = edge >= 0;
    if (g_cfg.single) {
        for (int i = 0; i < 4; ++i)
            g_cfg.panels[i] = i == edge;
    } else if (!g_cfg.panels[0] && !g_cfg.panels[1] && !g_cfg.panels[2] &&
               !g_cfg.panels[3]) {
        g_cfg.panels[2] = true;
    }
    PCWSTR names = Wh_GetStringSetting(L"iconNames");
    g_cfg.names = names && !wcscmp(names, L"always")   ? decltype(g_cfg)::Always
                  : names && !wcscmp(names, L"hidden") ? decltype(g_cfg)::Hidden
                                                       : decltype(g_cfg)::Hover;
    if (names)
        Wh_FreeStringSetting(names);
    int limit = (int)Wh_GetIntSetting(L"wrapAfter");
    g_cfg.wrapAfter = limit > 0 ? std::clamp(limit, 1, 100) : 15;
    g_cfg.icon = std::clamp((int)Wh_GetIntSetting(L"iconSize"), 16, 96);
    g_cfg.autoHide = Wh_GetIntSetting(L"autoHide") != 0;
    // Older settings editors may omit new keys when saving unrelated changes.
    PCWSTR scope = Wh_GetStringSetting(L"fullscreenScope");
    g_cfg.hideMaximized = !scope || wcscmp(scope, L"fullscreenOnly") != 0;
    if (scope)
        Wh_FreeStringSetting(scope);
    g_cfg.hideFs = Wh_GetIntSetting(L"hideInFullscreen") != 0;
    g_cfg.anim = Wh_GetIntSetting(L"animations") != 0;
    g_cfg.opacity = std::clamp((int)Wh_GetIntSetting(L"opacity"), 10, 100);
    g_cfg.glass = Wh_GetIntSetting(L"glass") != 0;
    g_cfg.magnify = Wh_GetIntSetting(L"magnify") != 0;
    g_cfg.speed =
        std::clamp((int)Wh_GetIntSetting(L"animationSpeed"), 20, 300) / 100.0f;
    g_cfg.showPlus = Wh_GetIntSetting(L"showPlus") != 0;
    g_cfg.useTargetIcon = Wh_GetIntSetting(L"useTargetIcon") != 0;
    g_cfg.thickness =
        std::clamp((int)Wh_GetIntSetting(L"panelThickness"), 0, 300);
    g_cfg.iconPad = std::clamp((int)Wh_GetIntSetting(L"iconPadding"), 0, 40);
    g_cfg.panelPad = std::clamp((int)Wh_GetIntSetting(L"panelPadding"), 0, 40);
    g_cfg.style = 0;
    PCWSTR st = Wh_GetStringSetting(L"animationStyle");
    if (st) {
        if (wcscmp(st, L"jelly") == 0)
            g_cfg.style = 1;
        else if (wcscmp(st, L"ripple") == 0)
            g_cfg.style = 2;
        else if (wcscmp(st, L"fade") == 0)
            g_cfg.style = 3;
        else if (wcscmp(st, L"genie") == 0)
            g_cfg.style = 4;
        else if (wcscmp(st, L"oval") == 0)
            g_cfg.style = 5;
        else if (wcscmp(st, L"drop") == 0)
            g_cfg.style = 6;
        Wh_FreeStringSetting(st);
    }
    g_cfg.radius = std::clamp((int)Wh_GetIntSetting(L"cornerRadius"), 0, 40);
    g_cfg.followTheme = Wh_GetIntSetting(L"followTheme") != 0;
    g_cfg.showRunning = Wh_GetIntSetting(L"showRunning") != 0;
    g_cfg.fps = 0;
    PCWSTR fr = Wh_GetStringSetting(L"refreshRate");
    if (fr) {
        if (wcscmp(fr, L"hz120") == 0)
            g_cfg.fps = 120;
        else if (wcscmp(fr, L"hz144") == 0)
            g_cfg.fps = 144;
        else if (wcscmp(fr, L"hz180") == 0)
            g_cfg.fps = 180;
        else if (wcscmp(fr, L"hz240") == 0)
            g_cfg.fps = 240;
        else if (wcscmp(fr, L"hz360") == 0)
            g_cfg.fps = 360;
        Wh_FreeStringSetting(fr);
    }
    g_cfg.bg = ColorSetting(L"bgColor", RGB(0x20, 0x20, 0x20));
    g_cfg.hover = ColorSetting(L"hoverColor", RGB(0x42, 0x42, 0x42));
    g_cfg.accent = ColorSetting(L"accentColor", RGB(0xBE, 0xBE, 0xBE));
    g_cfg.border = ColorSetting(L"borderColor", RGB(0x46, 0x46, 0x46));
    if (g_cfg.followTheme)
        ApplySystemTheme();
}

typedef HRESULT(WINAPI* SHGetImageList_t)(int, REFIID, void**);

static HICON LoadIconFor(const std::wstring& path) {
    SHFILEINFOW sfi{};
    DWORD_PTR r =
        SHGetFileInfoW(path.c_str(), 0, &sfi, sizeof(sfi), SHGFI_SYSICONINDEX);
    if (r) {
        static const GUID kIID_IImageList = {
            0x46EB5926,
            0x582E,
            0x4017,
            {0x9F, 0xDF, 0xE8, 0x99, 0x8D, 0xAA, 0x09, 0x20}};
        static SHGetImageList_t pGet =
            reinterpret_cast<SHGetImageList_t>((void*)GetProcAddress(
                GetModuleHandleW(L"shell32.dll"), "SHGetImageList"));
        int big = BigPx();
        int shil = big <= 40 ? 0 : (big <= 52 ? 2 : 4);
        void* pil = nullptr;
        if (pGet && SUCCEEDED(pGet(shil, kIID_IImageList, &pil)) && pil) {
            HICON h = ImageList_GetIcon((HIMAGELIST)pil, sfi.iIcon, ILD_NORMAL);
            ((IUnknown*)pil)->Release();
            if (h)
                return h;
        }
    }
    SHFILEINFOW sfi2{};
    if (SHGetFileInfoW(path.c_str(), 0, &sfi2, sizeof(sfi2),
                       SHGFI_ICON | SHGFI_LARGEICON) &&
        sfi2.hIcon) {
        return sfi2.hIcon;
    }
    return CopyIcon(LoadIconW(nullptr, IDI_APPLICATION));
}

static void* Resample(void* src, int size) {
    void* bmp = nullptr;
    if (Gp.CreateBitmapFromScan0(size, size, 0, 0x000E200B, nullptr, &bmp) !=
            0 ||
        !bmp) {
        return nullptr;
    }
    void* g = nullptr;
    if (Gp.GetImageGraphicsContext(bmp, &g) != 0 || !g) {
        Gp.DisposeImage(bmp);
        return nullptr;
    }
    Gp.SetInterp(g, 7);
    Gp.SetPixOff(g, 2);
    Gp.Clear(g, 0x00000000);
    Gp.DrawImageRect(g, src, 0.0f, 0.0f, (float)size, (float)size);
    Gp.DeleteGraphics(g);
    return bmp;
}

static void* ScaleTo(void* src, int dst) {
    UINT w = 0;
    Gp.GetImageWidth(src, &w);
    int cur = (int)w;
    void* tmp = nullptr;
    void* from = src;
    while (cur / 2 >= dst) {
        void* nb = Resample(from, cur / 2);
        if (!nb)
            break;
        if (tmp)
            Gp.DisposeImage(tmp);
        tmp = nb;
        from = nb;
        cur /= 2;
    }
    void* res = Resample(from, dst);
    if (tmp)
        Gp.DisposeImage(tmp);
    return res;
}

static void* BitmapFromHicon(HICON h, std::vector<UINT32>& pix) {
    ICONINFO ii{};
    if (!GetIconInfo(h, &ii))
        return nullptr;
    BITMAP bm{};
    int w = 0, hgt = 0;
    if (ii.hbmColor && GetObjectW(ii.hbmColor, sizeof(bm), &bm)) {
        w = bm.bmWidth;
        hgt = bm.bmHeight;
    } else if (ii.hbmMask && GetObjectW(ii.hbmMask, sizeof(bm), &bm)) {
        w = bm.bmWidth;
        hgt = bm.bmHeight / 2;
    }
    if (ii.hbmColor)
        DeleteObject(ii.hbmColor);
    if (ii.hbmMask)
        DeleteObject(ii.hbmMask);
    if (w <= 0 || hgt <= 0 || w > 1024 || hgt > 1024)
        return nullptr;

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -hgt;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    HDC dc = CreateCompatibleDC(nullptr);
    void* bitsB = nullptr;
    void* bitsW = nullptr;
    HBITMAP dibB =
        CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bitsB, nullptr, 0);
    HBITMAP dibW =
        CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bitsW, nullptr, 0);
    void* bmp = nullptr;
    if (dc && dibB && dibW && bitsB && bitsW) {
        size_t n = (size_t)w * (size_t)hgt;
        HGDIOBJ old = SelectObject(dc, dibB);
        memset(bitsB, 0x00, n * 4);
        DrawIconEx(dc, 0, 0, h, w, hgt, 0, nullptr, DI_NORMAL);
        GdiFlush();
        SelectObject(dc, dibW);
        memset(bitsW, 0xFF, n * 4);
        DrawIconEx(dc, 0, 0, h, w, hgt, 0, nullptr, DI_NORMAL);
        GdiFlush();
        SelectObject(dc, old);

        pix.resize(n);
        const BYTE* pb = (const BYTE*)bitsB;
        const BYTE* pw = (const BYTE*)bitsW;
        for (size_t i = 0; i < n; i++) {
            int db = pw[i * 4 + 0] - pb[i * 4 + 0];
            int dg = pw[i * 4 + 1] - pb[i * 4 + 1];
            int dr = pw[i * 4 + 2] - pb[i * 4 + 2];
            int a = std::clamp(255 - (db + dg + dr) / 3, 0, 255);
            int bl = std::min((int)pb[i * 4 + 0], a);
            int gr = std::min((int)pb[i * 4 + 1], a);
            int rd = std::min((int)pb[i * 4 + 2], a);
            pix[i] = ((UINT32)a << 24) | ((UINT32)rd << 16) |
                     ((UINT32)gr << 8) | (UINT32)bl;
        }
        if (Gp.CreateBitmapFromScan0(w, hgt, w * 4, 0x000E200B,
                                     (BYTE*)pix.data(), &bmp) != 0) {
            bmp = nullptr;
        }
    }
    if (dibB)
        DeleteObject(dibB);
    if (dibW)
        DeleteObject(dibW);
    if (dc)
        DeleteDC(dc);
    return bmp;
}

static void* MakeSquare(void* src) {
    UINT w = 0, h = 0;
    Gp.GetImageWidth(src, &w);
    Gp.GetImageHeight(src, &h);
    if (w == 0 || h == 0)
        return nullptr;
    int side = (int)std::max(w, h);
    if (w == h && side <= 1024)
        return nullptr;
    int canvas = std::min(side, 1024);
    float sc = (float)canvas / (float)side;
    void* bmp = nullptr;
    if (Gp.CreateBitmapFromScan0(canvas, canvas, 0, 0x000E200B, nullptr,
                                 &bmp) != 0 ||
        !bmp) {
        return nullptr;
    }
    void* g = nullptr;
    if (Gp.GetImageGraphicsContext(bmp, &g) != 0 || !g) {
        Gp.DisposeImage(bmp);
        return nullptr;
    }
    Gp.SetInterp(g, 7);
    Gp.SetPixOff(g, 2);
    Gp.Clear(g, 0x00000000);
    float dw = w * sc, dh = h * sc;
    Gp.DrawImageRect(g, src, (canvas - dw) / 2.0f, (canvas - dh) / 2.0f, dw,
                     dh);
    Gp.DeleteGraphics(g);
    return bmp;
}

static const CLSID kCLSID_ShellLink = {
    0x00021401,
    0x0000,
    0x0000,
    {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const IID kIID_IShellLinkW = {
    0x000214F9,
    0x0000,
    0x0000,
    {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const IID kIID_IPersistFile = {
    0x0000010B,
    0x0000,
    0x0000,
    {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};

static std::wstring ResolveShortcutTarget(const std::wstring& lnk) {
    std::wstring out;
    IShellLinkW* psl = nullptr;
    if (FAILED(CoCreateInstance(kCLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                kIID_IShellLinkW, (void**)&psl)) ||
        !psl) {
        return out;
    }
    IPersistFile* ppf = nullptr;
    if (SUCCEEDED(psl->QueryInterface(kIID_IPersistFile, (void**)&ppf)) &&
        ppf) {
        if (SUCCEEDED(ppf->Load(lnk.c_str(), STGM_READ))) {
            wchar_t raw[MAX_PATH * 2] = L"";
            if (SUCCEEDED(
                    psl->GetPath(raw, ARRAYSIZE(raw), nullptr, SLGP_RAWPATH)) &&
                raw[0]) {
                wchar_t exp[MAX_PATH * 2];
                DWORD n = ExpandEnvironmentStringsW(raw, exp, ARRAYSIZE(exp));
                out = (n && n <= ARRAYSIZE(exp)) ? exp : raw;
            }
        }
        ppf->Release();
    }
    psl->Release();
    return out;
}

static std::wstring IconSourceFor(const std::wstring& path) {
    if (!g_cfg.useTargetIcon || path.size() < 4)
        return path;
    if (_wcsicmp(path.c_str() + path.size() - 4, L".lnk") != 0)
        return path;
    std::wstring target = ResolveShortcutTarget(path);
    if (target.empty() ||
        GetFileAttributesW(target.c_str()) == INVALID_FILE_ATTRIBUTES)
        return path;
    return target;
}

static HICON ExtractIconFromFile(const std::wstring& file, int index) {
    using Fn = UINT(WINAPI*)(LPCWSTR, int, int, int, HICON*, UINT*, UINT, UINT);
    static Fn fn = reinterpret_cast<Fn>((void*)GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "PrivateExtractIconsW"));
    if (!fn)
        return nullptr;
    int big = BigPx();
    int want = big <= 40 ? 32 : (big <= 52 ? 48 : 256);
    HICON h = nullptr;
    UINT id = 0;
    fn(file.c_str(), index, want, want, &h, &id, 1, 0);
    return h;
}

static HICON LoadLinkIcon(const std::wstring& lnk) {
    HICON result = nullptr;
    IShellLinkW* psl = nullptr;
    if (FAILED(CoCreateInstance(kCLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                kIID_IShellLinkW, (void**)&psl)) ||
        !psl) {
        return nullptr;
    }
    IPersistFile* ppf = nullptr;
    if (SUCCEEDED(psl->QueryInterface(kIID_IPersistFile, (void**)&ppf)) &&
        ppf) {
        if (SUCCEEDED(ppf->Load(lnk.c_str(), STGM_READ))) {
            auto expand = [](const wchar_t* raw) {
                wchar_t exp[MAX_PATH * 2];
                DWORD n = ExpandEnvironmentStringsW(raw, exp, ARRAYSIZE(exp));
                return std::wstring((n && n <= ARRAYSIZE(exp)) ? exp : raw);
            };
            wchar_t raw[MAX_PATH * 2] = L"";
            if (SUCCEEDED(
                    psl->GetPath(raw, ARRAYSIZE(raw), nullptr, SLGP_RAWPATH)) &&
                raw[0]) {
                std::wstring target = expand(raw);
                DWORD attr = GetFileAttributesW(target.c_str());
                if (attr != INVALID_FILE_ATTRIBUTES &&
                    !(attr & FILE_ATTRIBUTE_DIRECTORY)) {
                    result = ExtractIconFromFile(target, 0);
                }
            }
            if (!result) {
                wchar_t loc[MAX_PATH * 2] = L"";
                int idx = 0;
                if (SUCCEEDED(
                        psl->GetIconLocation(loc, ARRAYSIZE(loc), &idx)) &&
                    loc[0]) {
                    std::wstring f = expand(loc);
                    if (GetFileAttributesW(f.c_str()) !=
                        INVALID_FILE_ATTRIBUTES) {
                        result = ExtractIconFromFile(f, idx);
                    }
                }
            }
        }
        ppf->Release();
    }
    psl->Release();
    return result;
}

static std::wstring LowerStr(std::wstring s) {
    for (auto& c : s)
        c = (wchar_t)towlower(c);
    return s;
}

static bool IsUrl(const std::wstring& s) {
    return _wcsnicmp(s.c_str(), L"http://", 7) == 0 ||
           _wcsnicmp(s.c_str(), L"https://", 8) == 0;
}

static void ComputeExeKey(Shortcut& it) {
    it.exeKey.clear();
    it.exeName.clear();
    if (IsUrl(it.path))
        return;
    std::wstring target = it.path;
    size_t n = target.size();
    if (n >= 4 && _wcsicmp(target.c_str() + n - 4, L".lnk") == 0)
        target = ResolveShortcutTarget(target);
    n = target.size();
    if (n < 4 || _wcsicmp(target.c_str() + n - 4, L".exe") != 0)
        return;
    std::wstring low = LowerStr(target);
    size_t sl = low.find_last_of(L"\\/");
    std::wstring name = sl == std::wstring::npos ? low : low.substr(sl + 1);
    if (name == L"explorer.exe")
        return;
    it.exeKey = low;
    it.exeName = name;
}

static std::wstring HostOf(const std::wstring& url) {
    size_t p = url.find(L"://");
    if (p == std::wstring::npos)
        return L"";
    size_t b = p + 3;
    size_t e = url.find_first_of(L"/?#", b);
    std::wstring a =
        url.substr(b, e == std::wstring::npos ? std::wstring::npos : e - b);
    size_t at = a.rfind(L'@');
    if (at != std::wstring::npos)
        a = a.substr(at + 1);
    if (!a.empty() && a[0] != L'[') {
        size_t c = a.find(L':');
        if (c != std::wstring::npos)
            a.resize(c);
    }
    for (auto& ch : a)
        ch = (wchar_t)towlower(ch);
    return a;
}

static std::wstring BareHost(const std::wstring& host) {
    if (host.size() > 4 && _wcsnicmp(host.c_str(), L"www.", 4) == 0)
        return host.substr(4);
    return host;
}

static std::wstring TrimUrl(std::wstring s) {
    auto bad = [](wchar_t c) {
        return iswspace(c) || c == L'"' || c == L'<' || c == L'>';
    };
    while (!s.empty() && bad(s.front()))
        s.erase(s.begin());
    while (!s.empty() && bad(s.back()))
        s.pop_back();
    return s;
}

static bool LooksLikeUrl(const std::wstring& raw) {
    std::wstring s = TrimUrl(raw);
    return IsUrl(s) || _wcsnicmp(s.c_str(), L"www.", 4) == 0;
}

static std::wstring NormalizeUrl(const std::wstring& raw) {
    std::wstring s = TrimUrl(raw);
    if (s.empty() || s.size() > 2000)
        return L"";
    for (wchar_t c : s) {
        if (iswspace(c) || c < 0x20)
            return L"";
    }
    bool hadScheme = IsUrl(s);
    if (!hadScheme) {
        if (s.find(L"://") != std::wstring::npos)
            return L"";
        size_t ae = s.find_first_of(L"/?#");
        std::wstring auth = s.substr(0, ae);
        if (auth.find(L'@') != std::wstring::npos)
            return L"";
        size_t colon = auth.rfind(L':');
        if (colon != std::wstring::npos) {
            if (colon + 1 >= auth.size())
                return L"";
            for (size_t i = colon + 1; i < auth.size(); i++) {
                if (auth[i] < L'0' || auth[i] > L'9')
                    return L"";
            }
        }
        s = L"https://" + s;
    }
    std::wstring host = HostOf(s);
    if (host.empty())
        return L"";
    if (!hadScheme && host.find(L'.') == std::wstring::npos &&
        host != L"localhost")
        return L"";
    for (size_t p; (p = s.find(L'|')) != std::wstring::npos;)
        s.replace(p, 1, L"%7C");
    return s;
}

static void* RoundPath(float x, float y, float w, float h, float r);

static const unsigned char kGlobeRuns[] = {
    117, 22,  225, 40,  211, 50,  201, 60,  192, 68,  185, 74,  179, 80,  173,
    86,  167, 92,  161, 98,  156, 102, 152, 106, 148, 110, 144, 114, 140, 118,
    136, 122, 132, 54,  1,   16,  1,   54,  128, 54,  4,   14,  4,   54,  125,
    53,  5,   16,  5,   53,  122, 53,  7,   15,  8,   53,  119, 52,  9,   15,
    10,  52,  116, 53,  10,  15,  11,  53,  113, 52,  12,  15,  13,  52,  110,
    31,  1,   21,  13,  15,  14,  21,  1,   31,  107, 30,  3,   20,  14,  15,
    15,  20,  3,   30,  104, 29,  5,   20,  15,  15,  16,  20,  5,   29,  101,
    28,  6,   20,  16,  15,  17,  20,  6,   28,  99,  27,  7,   20,  17,  15,
    18,  20,  7,   27,  96,  27,  9,   19,  18,  15,  19,  19,  9,   27,  93,
    27,  9,   19,  19,  15,  20,  19,  9,   27,  91,  26,  10,  19,  20,  15,
    21,  19,  10,  26,  89,  25,  12,  18,  21,  15,  22,  18,  12,  25,  87,
    25,  12,  18,  22,  15,  23,  18,  12,  25,  85,  24,  14,  18,  22,  15,
    23,  18,  14,  24,  83,  24,  14,  18,  23,  15,  24,  18,  14,  24,  81,
    23,  15,  18,  24,  15,  25,  18,  15,  23,  79,  23,  16,  17,  25,  15,
    26,  17,  16,  23,  76,  23,  17,  18,  25,  15,  26,  18,  17,  23,  74,
    22,  18,  17,  26,  15,  27,  17,  18,  22,  73,  22,  18,  17,  27,  15,
    28,  17,  18,  22,  71,  22,  19,  17,  27,  15,  28,  17,  19,  22,  69,
    21,  20,  17,  28,  15,  29,  17,  20,  21,  67,  21,  21,  17,  28,  15,
    29,  17,  21,  21,  65,  21,  21,  17,  29,  15,  30,  17,  21,  21,  63,
    21,  22,  16,  30,  15,  31,  16,  22,  21,  61,  21,  22,  17,  30,  15,
    31,  17,  22,  21,  59,  21,  23,  16,  31,  15,  32,  16,  23,  21,  57,
    21,  23,  17,  31,  15,  32,  17,  23,  21,  56,  20,  24,  16,  32,  15,
    33,  16,  24,  20,  55,  20,  24,  17,  32,  15,  33,  17,  24,  20,  53,
    20,  25,  16,  33,  15,  34,  16,  25,  20,  51,  20,  26,  16,  33,  15,
    34,  16,  26,  20,  50,  19,  26,  17,  33,  15,  34,  17,  26,  19,  49,
    19,  27,  16,  34,  15,  35,  16,  27,  19,  47,  19,  27,  17,  34,  15,
    35,  17,  27,  19,  46,  18,  28,  16,  35,  15,  36,  16,  28,  18,  45,
    19,  28,  16,  35,  15,  36,  16,  28,  19,  43,  22,  25,  16,  36,  15,
    37,  16,  28,  19,  42,  26,  21,  16,  36,  15,  37,  16,  24,  23,  41,
    31,  17,  16,  36,  15,  37,  17,  19,  28,  39,  36,  12,  16,  37,  15,
    38,  16,  15,  33,  38,  41,  7,   16,  37,  15,  38,  16,  10,  38,  37,
    47,  1,   16,  38,  15,  39,  16,  3,   45,  35,  65,  38,  15,  39,  65,
    34,  65,  38,  15,  39,  65,  33,  73,  31,  16,  34,  70,  32,  84,  21,
    14,  23,  82,  31,  226, 30,  226, 29,  228, 28,  17,  2,   209, 27,  17,
    7,   185, 4,   17,  26,  17,  11,  178, 7,   17,  25,  17,  15,  170, 13,
    17,  24,  16,  21,  161, 18,  16,  23,  17,  25,  152, 23,  17,  22,  16,
    32,  141, 29,  16,  21,  17,  35,  133, 34,  17,  20,  16,  36,  132, 36,
    16,  19,  17,  36,  132, 36,  17,  18,  16,  37,  15,  10,  84,  8,   15,
    37,  16,  18,  16,  36,  16,  22,  60,  20,  16,  36,  16,  17,  17,  36,
    16,  43,  16,  43,  16,  36,  17,  16,  16,  37,  15,  45,  14,  45,  15,
    37,  16,  16,  16,  37,  15,  44,  16,  44,  15,  37,  16,  15,  16,  38,
    15,  44,  16,  44,  15,  38,  16,  14,  16,  37,  16,  44,  16,  44,  16,
    37,  16,  14,  15,  38,  16,  44,  16,  44,  16,  38,  15,  13,  16,  38,
    15,  45,  16,  45,  15,  38,  16,  12,  16,  38,  15,  45,  16,  45,  15,
    38,  16,  12,  15,  39,  15,  45,  16,  45,  15,  39,  15,  11,  16,  39,
    15,  45,  16,  45,  15,  39,  16,  10,  16,  38,  16,  45,  16,  45,  16,
    38,  16,  10,  15,  39,  15,  46,  16,  46,  15,  39,  15,  9,   16,  39,
    15,  46,  16,  46,  15,  39,  16,  8,   16,  39,  15,  46,  16,  46,  15,
    39,  16,  8,   15,  40,  15,  46,  16,  46,  15,  40,  15,  8,   15,  40,
    15,  46,  16,  46,  15,  40,  15,  7,   16,  40,  15,  46,  16,  46,  15,
    40,  16,  6,   16,  39,  16,  46,  16,  46,  16,  39,  16,  6,   15,  40,
    15,  47,  16,  47,  15,  40,  15,  6,   15,  40,  15,  47,  16,  47,  15,
    40,  15,  6,   15,  40,  15,  47,  16,  47,  15,  40,  15,  5,   16,  40,
    15,  47,  16,  47,  15,  40,  16,  4,   16,  40,  15,  47,  16,  47,  15,
    40,  16,  4,   15,  41,  15,  47,  16,  47,  15,  41,  15,  4,   15,  41,
    15,  47,  16,  47,  15,  41,  15,  4,   15,  41,  15,  47,  16,  47,  15,
    41,  15,  3,   16,  40,  16,  47,  16,  47,  16,  40,  16,  2,   16,  40,
    15,  48,  16,  48,  15,  40,  16,  2,   15,  41,  15,  48,  16,  48,  15,
    41,  15,  2,   15,  41,  15,  48,  16,  48,  15,  41,  15,  2,   15,  41,
    15,  48,  16,  48,  15,  41,  15,  2,   15,  41,  15,  48,  16,  48,  15,
    41,  15,  2,   15,  41,  15,  48,  16,  48,  15,  41,  15,  2,   15,  41,
    15,  48,  16,  48,  15,  41,  15,  2,   15,  41,  15,  48,  16,  48,  15,
    41,  15,  1,   16,  41,  15,  48,  16,  48,  15,  41,  31,  42,  15,  48,
    16,  48,  15,  42,  30,  42,  15,  49,  14,  49,  15,  42,  31,  1,   1,
    36,  1,   1,   63,  1,   16,  1,   63,  1,   38,  1,   255, 0,   255, 0,
    255, 0,   255, 0,   255, 0,   255, 0,   255, 0,   255, 0,   255, 0,   255,
    0,   255, 0,   255, 0,   255, 0,   255, 0,   46,  1,   1,   36,  1,   1,
    63,  1,   16,  1,   63,  1,   38,  1,   31,  42,  15,  49,  14,  49,  15,
    42,  30,  42,  15,  48,  16,  48,  15,  42,  31,  41,  15,  49,  15,  48,
    15,  41,  16,  1,   15,  41,  15,  49,  15,  48,  15,  41,  15,  2,   15,
    41,  15,  49,  15,  48,  15,  41,  15,  2,   15,  41,  15,  49,  15,  48,
    15,  41,  15,  2,   15,  41,  15,  49,  15,  48,  15,  41,  15,  2,   15,
    41,  15,  49,  15,  48,  15,  41,  15,  2,   15,  41,  15,  49,  15,  48,
    15,  41,  15,  2,   15,  41,  15,  49,  15,  48,  15,  41,  15,  2,   16,
    40,  16,  48,  15,  47,  16,  40,  16,  2,   16,  41,  15,  48,  15,  47,
    15,  41,  16,  3,   15,  41,  15,  48,  15,  47,  15,  41,  15,  4,   15,
    41,  15,  48,  15,  47,  15,  41,  15,  4,   15,  41,  15,  48,  15,  47,
    15,  41,  15,  4,   16,  40,  15,  48,  15,  47,  15,  40,  16,  4,   16,
    40,  15,  48,  15,  47,  15,  40,  16,  5,   15,  40,  15,  48,  15,  47,
    15,  40,  15,  6,   15,  40,  15,  48,  15,  47,  15,  40,  15,  6,   15,
    40,  16,  47,  15,  46,  16,  40,  15,  6,   16,  40,  15,  47,  15,  46,
    15,  40,  16,  6,   16,  40,  15,  47,  15,  46,  15,  40,  16,  7,   15,
    40,  15,  47,  15,  46,  15,  40,  15,  8,   15,  40,  15,  47,  15,  46,
    15,  40,  15,  8,   16,  39,  15,  47,  15,  46,  15,  39,  16,  8,   16,
    39,  15,  47,  15,  46,  15,  39,  16,  9,   15,  39,  16,  46,  15,  45,
    16,  39,  15,  10,  16,  39,  15,  46,  15,  45,  15,  39,  16,  10,  16,
    39,  15,  46,  15,  45,  15,  39,  16,  11,  15,  39,  15,  46,  15,  45,
    15,  39,  15,  12,  16,  38,  15,  46,  15,  45,  15,  38,  16,  12,  16,
    38,  15,  46,  15,  45,  15,  38,  16,  13,  16,  37,  16,  45,  15,  44,
    16,  38,  15,  14,  16,  38,  15,  45,  15,  44,  15,  38,  16,  14,  16,
    38,  15,  44,  16,  44,  15,  38,  16,  15,  16,  37,  15,  45,  14,  45,
    15,  37,  16,  16,  16,  37,  16,  43,  16,  43,  16,  37,  16,  16,  17,
    36,  16,  24,  52,  26,  16,  36,  17,  17,  16,  37,  15,  10,  79,  13,
    15,  37,  16,  18,  16,  37,  114, 3,   15,  37,  16,  18,  17,  36,  132,
    36,  17,  19,  16,  36,  132, 36,  16,  20,  17,  30,  139, 33,  17,  21,
    16,  25,  150, 27,  16,  22,  17,  19,  159, 22,  17,  23,  16,  15,  168,
    17,  16,  24,  17,  10,  176, 12,  17,  25,  17,  5,   184, 7,   17,  26,
    17,  1,   191, 4,   17,  27,  228, 28,  228, 29,  226, 30,  86,  19,  16,
    15,  90,  31,  73,  31,  16,  29,  75,  32,  66,  38,  16,  38,  66,  33,
    65,  38,  16,  38,  65,  34,  47,  2,   16,  38,  16,  38,  65,  35,  41,
    8,   16,  37,  16,  37,  16,  6,   43,  37,  34,  14,  16,  37,  16,  37,
    16,  11,  37,  38,  30,  18,  17,  36,  16,  36,  17,  16,  32,  39,  25,
    23,  16,  36,  16,  36,  16,  21,  27,  41,  20,  27,  16,  36,  16,  36,
    16,  25,  22,  42,  19,  29,  16,  35,  16,  35,  17,  28,  19,  43,  19,
    28,  16,  35,  16,  35,  16,  28,  19,  45,  18,  28,  16,  35,  16,  35,
    16,  28,  18,  46,  19,  28,  16,  34,  16,  34,  16,  28,  19,  47,  19,
    27,  16,  34,  16,  34,  16,  27,  19,  49,  19,  26,  17,  33,  16,  33,
    17,  26,  19,  50,  20,  26,  16,  33,  16,  33,  16,  26,  20,  51,  20,
    25,  17,  32,  16,  32,  17,  25,  20,  53,  20,  25,  16,  32,  16,  32,
    16,  25,  20,  55,  20,  24,  17,  31,  16,  31,  17,  24,  20,  56,  21,
    24,  16,  31,  16,  31,  16,  24,  21,  57,  21,  23,  17,  30,  16,  30,
    17,  23,  21,  59,  21,  23,  16,  30,  16,  30,  16,  23,  21,  61,  21,
    22,  17,  29,  16,  29,  17,  22,  21,  63,  21,  22,  17,  28,  16,  28,
    17,  22,  21,  65,  21,  21,  17,  28,  16,  28,  17,  21,  21,  67,  21,
    21,  17,  27,  16,  27,  17,  21,  21,  69,  22,  19,  17,  27,  16,  27,
    17,  19,  22,  71,  22,  19,  17,  26,  16,  26,  17,  19,  22,  73,  22,
    18,  18,  25,  16,  25,  18,  18,  22,  74,  23,  18,  17,  25,  16,  25,
    17,  18,  23,  76,  23,  16,  18,  24,  16,  24,  18,  16,  23,  79,  23,
    16,  18,  23,  16,  23,  18,  16,  23,  81,  24,  14,  19,  22,  16,  22,
    19,  14,  24,  83,  24,  14,  18,  22,  16,  22,  18,  14,  24,  85,  25,
    13,  18,  21,  16,  21,  18,  13,  25,  87,  25,  12,  19,  20,  16,  20,
    19,  12,  25,  89,  26,  11,  19,  19,  16,  19,  19,  11,  26,  91,  27,
    10,  19,  18,  16,  18,  19,  10,  27,  93,  27,  9,   20,  17,  16,  17,
    20,  9,   27,  96,  27,  8,   20,  16,  16,  16,  20,  8,   27,  99,  28,
    7,   20,  15,  16,  15,  20,  7,   28,  101, 29,  5,   21,  14,  16,  14,
    21,  5,   29,  104, 30,  3,   21,  13,  16,  13,  21,  3,   30,  107, 31,
    2,   21,  12,  16,  12,  21,  2,   31,  110, 53,  11,  16,  11,  53,  113,
    54,  9,   16,  9,   54,  116, 53,  8,   16,  8,   53,  119, 54,  6,   16,
    6,   54,  122, 54,  4,   16,  4,   54,  125, 56,  1,   16,  1,   56,  128,
    126, 132, 122, 136, 118, 140, 114, 144, 110, 148, 106, 152, 102, 156, 98,
    161, 92,  167, 86,  173, 80,  179, 74,  185, 68,  192, 60,  201, 50,  211,
    40,  225, 22,  117,
};

static void* MakeGlobeIcon(std::vector<UINT32>& pix) {
    const int S = 256;
    const size_t total = (size_t)S * S;
    pix.assign(total, 0);
    size_t pos = 0;
    bool on = false;
    for (unsigned char run : kGlobeRuns) {
        size_t n = std::min((size_t)run, total - pos);
        if (on) {
            for (size_t i = 0; i < n; i++)
                pix[pos + i] = 0xFF9A9A9A;
        }
        pos += n;
        on = !on;
        if (pos >= total)
            break;
    }
    void* bmp = nullptr;
    if (Gp.CreateBitmapFromScan0(S, S, S * 4, 0x000E200B, (BYTE*)pix.data(),
                                 &bmp) != 0 ||
        !bmp) {
        pix.clear();
        return nullptr;
    }
    return bmp;
}

static void* LoadImageFileSquare(const std::wstring& file) {
    void* src = nullptr;
    if (Gp.BitmapFromFile(file.c_str(), &src) != 0)
        return nullptr;
    if (!src)
        return nullptr;
    void* sq = MakeSquare(src);
    if (sq) {
        Gp.DisposeImage(src);
        src = sq;
    }
    return src;
}

static void PrepareName(NameMask&, PCWSTR);
static void LoadImages(Shortcut& it) {
    auto images = std::make_shared<IconImages>();
    it.images = images;
    ComputeExeKey(it);
    void* src = nullptr;
    HICON h = nullptr;
    std::vector<UINT32> pix;

    const bool isUrl = IsUrl(it.path);
    if (!it.iconPath.empty())
        src = LoadImageFileSquare(it.iconPath);

    if (!src && isUrl) {
        src = MakeGlobeIcon(pix);
    }

    if (!src) {
        if (g_cfg.useTargetIcon && it.path.size() >= 4 &&
            _wcsicmp(it.path.c_str() + it.path.size() - 4, L".lnk") == 0) {
            h = LoadLinkIcon(it.path);
        }
        if (!h)
            h = LoadIconFor(IconSourceFor(it.path));
        if (!h)
            return;
        src = BitmapFromHicon(h, pix);
        if (!src) {
            pix.clear();
            if (Gp.BitmapFromHICON(h, &src) != 0 || !src) {
                DestroyIcon(h);
                return;
            }
        }
    }

    images->img = ScaleTo(src, IconPx());
    images->imgBig = ScaleTo(src, BigPx());
    if (images->imgBig && g_cfg.magnify && g_cfg.style == 4) {
        int n = BigPx();
        images->sample.assign(size_t(n) * n, 0);
        void *bitmap = nullptr, *ctx = nullptr;
        if (Gp.CreateBitmapFromScan0(n, n, n * 4, 0x000E200B,
                                     (BYTE*)images->sample.data(),
                                     &bitmap) == 0 &&
            bitmap) {
            if (Gp.GetImageGraphicsContext(bitmap, &ctx) == 0 && ctx) {
                if (Gp.DrawImageRect(ctx, images->imgBig, 0, 0, (float)n,
                                     (float)n) == 0)
                    images->sampleSide = n;
                Gp.DeleteGraphics(ctx);
            }
            Gp.DisposeImage(bitmap);
        }
    }
    if (!images->img && !images->imgBig && pix.empty()) {
        images->img = src;
    } else {
        Gp.DisposeImage(src);
    }
    if (h)
        DestroyIcon(h);
}

static std::wstring TitleOf(const std::wstring& p) {
    if (IsUrl(p)) {
        std::wstring h = BareHost(HostOf(p));
        if (!h.empty())
            return h;
    }
    SHFILEINFOW sfi{};
    if (SHGetFileInfoW(p.c_str(), 0, &sfi, sizeof(sfi), SHGFI_DISPLAYNAME) &&
        sfi.szDisplayName[0]) {
        return sfi.szDisplayName;
    }
    size_t pos = p.find_last_of(L"\\/");
    return pos == std::wstring::npos ? p : p.substr(pos + 1);
}

static void SyncFromModel() {
    P->items.clear();
    P->items.reserve(g_shortcuts.size());
    for (const auto& shortcut : g_shortcuts) {
        Item item{};
        static_cast<Shortcut&>(item) = shortcut;
        PrepareName(item.label, item.name.c_str());
        item.pos = static_cast<float>(P->items.size());
        P->items.push_back(std::move(item));
    }
    P->plus = {};
    P->plus.pos = static_cast<float>(P->items.size());
    P->hover = P->pressIdx = -1;
    const auto savedAcross = P->across, savedLanes = P->lanes;
    ArrangeGrid();
    for (int i = 0; i < (int)P->items.size(); ++i) {
        int k = LaneFor(i);
        P->items[i].pos = ColumnFor(i, k);
        P->items[i].lane = float(PhysicalLane(k));
    }
    if (PlusVisible()) {
        int n = (int)P->items.size(), k = LaneFor(n);
        P->plus.pos = ColumnFor(n, k);
        P->plus.lane = float(PhysicalLane(k));
    }
    P->across = savedAcross;
    P->lanes = savedLanes;
    P->plus.hover = 0;
}

static std::wstring ItemsKey() {
    return L"items" + g_userSuffix;
}

static std::wstring CurrentUserSid() {
    std::wstring sid;
    HANDLE tok = nullptr;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tok)) {
        DWORD n = 0;
        GetTokenInformation(tok, TokenUser, nullptr, 0, &n);
        if (n) {
            std::vector<BYTE> buf(n);
            if (GetTokenInformation(tok, TokenUser, buf.data(), n, &n)) {
                LPWSTR str = nullptr;
                if (ConvertSidToStringSidW(((TOKEN_USER*)buf.data())->User.Sid,
                                           &str) &&
                    str) {
                    sid = str;
                    LocalFree(str);
                }
            }
        }
        CloseHandle(tok);
    }
    return sid;
}

static void InitUserStorage() {
    std::wstring sid = CurrentUserSid();
    g_userSuffix = sid.empty() ? L"" : L"_" + sid;
}

// A single write keeps the list and its icons together. A vertical bar and
// tab cannot occur in Win32 paths. NormalizeUrl escapes bars and rejects tabs.
constexpr size_t kStorageChars = 32768;
static bool SaveItems() {
    std::wstring data;
    for (const auto& it : P->items) {
        if (!data.empty())
            data += L'|';
        data += it.path;
        if (!it.iconPath.empty()) {
            data += L'\t';
            data += it.iconPath;
        }
        if (data.size() >= kStorageChars)
            return false;
    }
    if (!Wh_SetStringValue(ItemsKey().c_str(), data.c_str()))
        return false;
    // Copy only the Shortcut base, never a panel's temporary animation state.
    g_shortcuts.assign(P->items.begin(), P->items.end());
    return true;
}
static void LoadItems() {
    g_shortcuts.clear();

    std::vector<wchar_t> buf(kStorageChars, 0);
    Wh_GetStringValue(ItemsKey().c_str(), buf.data(), buf.size());
    std::wstring all = buf.data();
    size_t pos = 0;
    while (pos < all.size()) {
        size_t e = all.find(L'|', pos);
        if (e == std::wstring::npos)
            e = all.size();
        std::wstring entry = all.substr(pos, e - pos);
        size_t sep = entry.find(L'\t');
        std::wstring p = entry.substr(0, sep);
        if (!p.empty()) {
            Shortcut it;
            it.path = p;
            it.name = TitleOf(p);
            if (sep != std::wstring::npos)
                it.iconPath = entry.substr(sep + 1);
            LoadImages(it);
            g_shortcuts.push_back(std::move(it));
        }
        pos = e + 1;
    }
}

static void PrepareName(NameMask& label, PCWSTR text) {
    label = {};
    if (!InlineNames() || !text || !*text)
        return;
    const int w =
        NamesBelow() ? CellWidth() - Sc(8) : CellWidth() - SlotSize() - Sc(10);
    const int h = NamesBelow() ? Sc(21) : std::min(Sc(23), SlotSize());
    if (w < 2 || h < 2)
        return;
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc)
        return;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = w;
    info.bmiHeader.biHeight = -h;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap || !bits) {
        if (bitmap)
            DeleteObject(bitmap);
        DeleteDC(dc);
        return;
    }
    HGDIOBJ old = SelectObject(dc, bitmap);
    HFONT font =
        CreateFontW(-Sc(13), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                    ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Microsoft YaHei UI");
    HGDIOBJ prev = font ? SelectObject(dc, font) : nullptr;
    PatBlt(dc, 0, 0, w, h, BLACKNESS);
    SetTextColor(dc, RGB(255, 255, 255));
    SetBkMode(dc, TRANSPARENT);
    SIZE extent{};
    GetTextExtentPoint32W(dc, text, lstrlenW(text), &extent);
    RECT r{0, 0, w, h};
    DrawTextW(dc, text, -1, &r,
              DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS |
                  (NamesBelow() ? DT_CENTER : DT_LEFT));
    GdiFlush();
    label.width = w;
    label.height = h;
    label.clipped = extent.cx > w;
    label.alpha.resize(size_t(w) * h);
    for (size_t j = 0; j < label.alpha.size(); ++j)
        label.alpha[j] = BYTE(static_cast<UINT32*>(bits)[j] >> 8);
    if (prev)
        SelectObject(dc, prev);
    if (font)
        DeleteObject(font);
    SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
}

static void PaintName(const NameMask& mask,
                      float cx,
                      float cy,
                      float opacity,
                      int pw,
                      int ph) {
    if (!P->pixels || mask.alpha.empty() || opacity <= 0)
        return;
    int l = int(floorf(cx + SlotSize() * .5f + Sc(2) + .5f)),
        t = int(floorf(cy - mask.height * .5f + .5f));
    if (NamesBelow()) {
        l = int(floorf(cx - mask.width * .5f + .5f));
        t = int(floorf(cy + SlotSize() * .5f + .5f));
    }
    COLORREF bg = g_cfg.bg;
    unsigned ink =
        (GetRValue(bg) * 299 + GetGValue(bg) * 587 + GetBValue(bg) * 114 >
         147000)
            ? 23
            : 246;
    unsigned strength = unsigned(255 * std::clamp(opacity, 0.f, 1.f) + .5f);
    for (int y = std::max(0, -t); y < std::min(mask.height, ph - t); ++y) {
        for (int x = std::max(0, -l); x < std::min(mask.width, pw - l); ++x) {
            unsigned a =
                (mask.alpha[y * mask.width + x] * strength + 127) / 255;
            if (!a)
                continue;
            UINT32& d = P->pixels[(t + y) * P->dibW + l + x];
            auto over = [&](unsigned shift, unsigned c) {
                return ((c * a + ((d >> shift) & 255) * (255 - a) + 127) / 255)
                       << shift;
            };
            d = over(24, 255) | over(16, ink) | over(8, ink) | over(0, ink);
        }
    }
}

static TTTOOLINFOW TrackingTool() {
    TTTOOLINFOW ti{};
    ti.cbSize = (UINT)offsetof(TTTOOLINFOW, lParam);
    ti.hwnd = P->hwnd;
    ti.uId = 1;
    ti.uFlags = TTF_TRACK | TTF_ABSOLUTE | TTF_TRANSPARENT;
    ti.lpszText = P->tipText.data();
    return ti;
}
static void HideName() {
    if (P->tip && P->tipIndex >= 0) {
        auto ti = TrackingTool();
        SendMessageW(P->tip, TTM_TRACKACTIVATE, FALSE, (LPARAM)&ti);
        SendMessageW(P->tip, TTM_DELTOOLW, 0, (LPARAM)&ti);
    }
    P->tipIndex = P->tipPending = -1;
}
static void UpdateName(int index) {
    if (!P->tip || g_cfg.names == decltype(g_cfg)::Hidden || index < 0 ||
        index >= TotalSlots() || !Expanded() || g_modal || g_dragActive ||
        P->pressIdx >= 0 || P->curW < FullW() - .75 ||
        (InlineNames() &&
         (index >= (int)P->items.size() || !P->items[index].label.clipped))) {
        HideName();
        return;
    }
    if (index == P->tipIndex)
        return;
    if (P->tipPending != index) {
        HideName();
        P->tipPending = index;
        P->tipSince = GetTickCount();
        return;
    }
    if (GetTickCount() - P->tipSince < (InlineNames() ? 360u : 125u))
        return;
    P->tipText =
        index < (int)P->items.size() ? P->items[index].name : AddCaption();
    auto ti = TrackingTool();
    if (!SendMessageW(P->tip, TTM_ADDTOOLW, 0, (LPARAM)&ti))
        return;
    P->tipIndex = index;
    RECT wr{}, wa = WorkArea(), slot = SlotRect(index);
    GetWindowRect(P->hwnd, &wr);
    RECT measure{0, 0, Sc(330), 0};
    if (HDC dc = GetDC(P->tip)) {
        HFONT font = (HFONT)SendMessageW(P->tip, WM_GETFONT, 0, 0);
        auto old = font ? SelectObject(dc, font) : nullptr;
        DrawTextW(dc, P->tipText.c_str(), -1, &measure,
                  DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
        if (old)
            SelectObject(dc, old);
        ReleaseDC(P->tip, dc);
    }
    int w = measure.right - measure.left + Sc(14),
        h = measure.bottom - measure.top + Sc(10);
    if (w < 1 || w > wa.right - wa.left)
        w = Sc(160);
    if (h < 1 || h > wa.bottom - wa.top)
        h = Sc(26);
    auto position = [&](int w, int h) {
        int x = wr.left + slot.left +
                (NamesBelow() ? CellWidth() : SlotSize()) / 2 - w / 2,
            y = wr.top + (slot.top + slot.bottom) / 2 - h / 2;
        if (P->edge == 2) {
            x = wr.left + (slot.left + slot.right) / 2 - w / 2;
            y = wr.top + slot.bottom + Sc(3);
        } else if (P->horiz)
            y = wr.top - h - Sc(6);
        else
            x = P->atMax ? wr.left - w - Sc(6) : wr.right + Sc(6);
        x = std::clamp(x, int(wa.left),
                       std::max(int(wa.left), int(wa.right) - w));
        y = std::clamp(y, int(wa.top),
                       std::max(int(wa.top), int(wa.bottom) - h));
        SendMessageW(P->tip, TTM_TRACKPOSITION, 0, MAKELPARAM(x, y));
    };
    position(w, h);
    SendMessageW(P->tip, TTM_TRACKACTIVATE, TRUE, (LPARAM)&ti);
    RECT actual{};
    if (IsWindowVisible(P->tip) && GetWindowRect(P->tip, &actual))
        position(actual.right - actual.left, actual.bottom - actual.top);
}

static void UpdateTooltips() {
    HideName();
}

constexpr float kGenieTail = 0.64f;
constexpr float kGenieSqueeze = 0.16f;

static void FreeSurf(Surf& s) {
    if (s.gfx) {
        Gp.DeleteGraphics(s.gfx);
        s.gfx = nullptr;
    }
    if (s.bmp) {
        Gp.DisposeImage(s.bmp);
        s.bmp = nullptr;
    }
    if (s.dc && s.old)
        SelectObject(s.dc, s.old);
    if (s.dib)
        DeleteObject(s.dib);
    if (s.dc)
        DeleteDC(s.dc);
    s.dib = nullptr;
    s.dc = nullptr;
    s.old = nullptr;
    s.pixels = nullptr;
    s.w = s.h = 0;
}

static void SurfCaps(int& capW, int& capH) {
    int len = (P->across * AlongStep() + 2 * Margin()) * 9 / 8 + Sc(8);
    int depth = FullW() * 3 / 2 + Sc(8);
    capW = P->horiz ? len : depth;
    capH = P->horiz ? depth : len;
}

static bool EnsureSurf(Surf& s, int w, int h) {
    if (s.dib && s.gfx && w <= s.w && h <= s.h)
        return true;

    int capW, capH;
    SurfCaps(capW, capH);
    int nw = std::max(std::max(w, s.w), capW);
    int nh = std::max(std::max(h, s.h), capH);

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = nw;
    bi.bmiHeader.biHeight = -nh;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP nb =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!nb || !bits) {
        if (nb)
            DeleteObject(nb);
        return false;
    }

    if (s.gfx) {
        Gp.DeleteGraphics(s.gfx);
        s.gfx = nullptr;
    }
    if (s.bmp) {
        Gp.DisposeImage(s.bmp);
        s.bmp = nullptr;
    }
    if (!s.dc)
        s.dc = CreateCompatibleDC(nullptr);
    HGDIOBJ old = SelectObject(s.dc, nb);
    if (!s.old)
        s.old = old;
    if (s.dib)
        DeleteObject(s.dib);
    s.dib = nb;
    s.pixels = static_cast<UINT32*>(bits);
    s.w = nw;
    s.h = nh;

    const int kPixelFormat32bppPARGB = 0x000E200B;
    if (Gp.CreateBitmapFromScan0(nw, nh, nw * 4, kPixelFormat32bppPARGB,
                                 (BYTE*)bits, &s.bmp) != 0 ||
        !s.bmp) {
        return false;
    }
    if (Gp.GetImageGraphicsContext(s.bmp, &s.gfx) != 0 || !s.gfx)
        return false;
    Gp.SetSmoothing(s.gfx, 4);
    Gp.SetInterp(s.gfx, 3);
    Gp.SetPixOff(s.gfx, 2);
    return true;
}

static void FreeSurface() {
    if (P->gfx) {
        Gp.DeleteGraphics(P->gfx);
        P->gfx = nullptr;
    }
    if (P->surf) {
        Gp.DisposeImage(P->surf);
        P->surf = nullptr;
    }
}

static void FreeDib() {
    FreeSurf(P->warp);
    FreeSurface();
    if (P->memDc && P->oldBmp)
        SelectObject(P->memDc, P->oldBmp);
    if (P->dib)
        DeleteObject(P->dib);
    if (P->memDc)
        DeleteDC(P->memDc);
    P->pixels = nullptr;
    P->dib = nullptr;
    P->memDc = nullptr;
    P->oldBmp = nullptr;
    P->dibW = P->dibH = 0;
}

static bool EnsureSurface(int w, int h) {
    if (P->dib && P->gfx && w <= P->dibW && h <= P->dibH)
        return true;

    int capW, capH;
    SurfCaps(capW, capH);
    int nw = std::max(std::max(w, P->dibW), capW);
    int nh = std::max(std::max(h, P->dibH), capH);

    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = nw;
    bi.bmiHeader.biHeight = -nh;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP nb =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!nb || !bits) {
        if (nb)
            DeleteObject(nb);
        return false;
    }

    FreeSurface();
    if (!P->memDc)
        P->memDc = CreateCompatibleDC(nullptr);
    HGDIOBJ old = SelectObject(P->memDc, nb);
    if (!P->oldBmp)
        P->oldBmp = old;
    if (P->dib)
        DeleteObject(P->dib);
    P->dib = nb;
    P->pixels = static_cast<UINT32*>(bits);
    P->dibW = nw;
    P->dibH = nh;

    const int kPixelFormat32bppPARGB = 0x000E200B;
    if (Gp.CreateBitmapFromScan0(nw, nh, nw * 4, kPixelFormat32bppPARGB,
                                 (BYTE*)bits, &P->surf) != 0 ||
        !P->surf) {
        return false;
    }
    if (Gp.GetImageGraphicsContext(P->surf, &P->gfx) != 0 || !P->gfx)
        return false;
    Gp.SetSmoothing(P->gfx, 4);
    Gp.SetInterp(P->gfx, 7);
    Gp.SetPixOff(P->gfx, 2);
    return true;
}

static void* RoundPath(float x, float y, float w, float h, float r) {
    void* p = nullptr;
    if (Gp.CreatePath(0, &p) != 0 || !p)
        return nullptr;
    r = std::max(0.5f, std::min(r, std::min(w, h) / 2.0f));
    float d = r * 2;
    Gp.AddArc(p, x, y, d, d, 180, 90);
    Gp.AddArc(p, x + w - d, y, d, d, 270, 90);
    Gp.AddArc(p, x + w - d, y + h - d, d, d, 0, 90);
    Gp.AddArc(p, x, y + h - d, d, d, 90, 90);
    Gp.ClosePathFig(p);
    return p;
}

static void FillRound(void* g,
                      float x,
                      float y,
                      float w,
                      float h,
                      float r,
                      COLORREF c,
                      int a) {
    void* path = RoundPath(x, y, w, h, r);
    if (!path)
        return;
    void* br = nullptr;
    if (Gp.CreateFill(Argb(c, a), &br) == 0 && br) {
        Gp.FillPath(g, br, path);
        Gp.DelBrush(br);
    }
    Gp.DeletePath(path);
}

// Scale around one fixed pixel centre. The destination bounds never round
// the left and right edges of an icon independently. Pixels are premultiplied.
static bool DrawSteadyIcon(const IconImages& item,
                           float cx,
                           float cy,
                           float size) {
    int n = item.sampleSide;
    if (!P->pixels || n < 2 || size < 2 || item.sample.size() != size_t(n) * n)
        return false;
    int l = std::max(0, (int)floorf(cx - size * .5f - 1)),
        r = std::min(P->dibW, (int)ceilf(cx + size * .5f + 1));
    int t = std::max(0, (int)floorf(cy - size * .5f - 1)),
        b = std::min(P->dibH, (int)ceilf(cy + size * .5f + 1));
    if (r <= l || b <= t || r - l > 768)
        return false;
    const float ratio = n / size;
    struct Axis {
        int lo, hi;
        unsigned w;
    };
    auto axis = [&](int j, float centre) -> Axis {
        float x = (j + .5f - centre) * ratio + (n - 1) * .5f;
        int i = (int)floorf(x);
        return {i, i + 1, (unsigned)((x - i) * 256 + .5f)};
    };
    Axis cols[768];
    for (int x = l; x < r; ++x)
        cols[x - l] = axis(x, cx);
    auto get = [&](int x, int y) -> UINT32 {
        return ((unsigned)x < (unsigned)n && (unsigned)y < (unsigned)n)
                   ? item.sample[y * n + x]
                   : 0;
    };
    auto mix = [](UINT32 a, UINT32 b, unsigned w) -> UINT32 {
        constexpr UINT32 m = 0x00ff00ffu;
        auto pair = [&](UINT32 x, UINT32 y) {
            return (((x & m) * (256 - w) + (y & m) * w + 0x00800080u) >> 8) & m;
        };
        return pair(a, b) | (pair(a >> 8, b >> 8) << 8);
    };
    for (int y = t; y < b; ++y) {
        Axis v = axis(y, cy);
        for (int x = l; x < r; ++x) {
            Axis u = cols[x - l];
            UINT32 c = mix(mix(get(u.lo, v.lo), get(u.hi, v.lo), u.w),
                           mix(get(u.lo, v.hi), get(u.hi, v.hi), u.w), v.w);
            unsigned a = c >> 24;
            if (!a)
                continue;
            UINT32& dst = P->pixels[y * P->dibW + x];
            dst = a == 255 ? c : c + mix(dst, 0, a + (a >> 7));
        }
    }
    return true;
}

static float ExpandFactor() {
    if (!g_cfg.autoHide)
        return 1.0f;
    double full = FullW(), strip = StripW();
    return std::clamp((float)((P->curW - strip) / (full - strip)), 0.0f, 1.0f);
}

static void DrawHandle(void* g, int pw, int ph, float hf, bool horiz) {
    if (hf >= 0.98f)
        return;
    void* pen = nullptr;
    if (Gp.CreatePen(Argb(g_cfg.accent, (int)(150 * (1.0f - hf))),
                     (float)std::max(2, Sc(2)), 2, &pen) == 0 &&
        pen) {
        Gp.SetPenStartCap(pen, 2);
        Gp.SetPenEndCap(pen, 2);
        float cx = pw / 2.0f, cy = ph / 2.0f, half = (float)Sc(18);
        if (horiz) {
            Gp.DrawLine(g, pen, cx - half, cy, cx + half, cy);
        } else {
            Gp.DrawLine(g, pen, cx, cy - half, cx, cy + half);
        }
        Gp.DelPen(pen);
    }
}

static bool WarpTo(int wOut, int h, float p, float eReal) {
    const bool horiz = P->horiz;
    int pw = horiz ? h : wOut;
    int ph = horiz ? wOut : h;
    if (!EnsureSurf(P->warp, pw, ph))
        return false;
    Surf& dest = P->warp;
    const int full = FullW();
    if (!P->pixels || !dest.pixels || full < 2 || h < 2 ||
        (horiz ? (full > P->dibH || h > P->dibW)
               : (full > P->dibW || h > P->dibH)))
        return false;

    // Write every visible pixel once. GDI+ scaling a one-pixel vertical strip
    // repeatedly resamples the tall source for every column on side docks.
    const int inset = h / 10;
    const UINT32 strip = g_cfg.autoHide ? 0x08000000u : 0;
    const unsigned opacity = unsigned(SmoothStep(p / .35f) * 256.f + .5f);
    const int srcCross = horiz ? P->dibW : 1;
    const int dstCross = horiz ? dest.w : 1;
    const int srcAlong = horiz ? 1 : P->dibW;
    const int dstAlong = horiz ? 1 : dest.w;
    const float ratio = float(full) / wOut;
    auto mix = [](UINT32 a, UINT32 b, unsigned f) -> UINT32 {
        constexpr UINT32 mask = 0x00ff00ffu;
        auto pair = [&](UINT32 x, UINT32 y) {
            return (((x & mask) * (256 - f) + (y & mask) * f + 0x00800080u) >>
                    8) &
                   mask;
        };
        return pair(a, b) | (pair(a >> 8, b >> 8) << 8);
    };
    for (int c = 0; c < wOut; ++c) {
        UINT32* out = dest.pixels + c * dstCross;
        const float t = (c + .5f) / wOut;
        const float u = P->atMax ? 1.f - t : t;
        const float q = std::clamp(
            p * (1.f + kGenieTail) - (1.f - u) * kGenieTail, 0.f, 1.f);
        const float scale =
            kGenieSqueeze + (1.f - kGenieSqueeze) * q * q * (3.f - 2.f * q);
        const float off = (1.f - scale) * h * .5f;
        const int from =
            opacity ? std::clamp(int(ceilf(off - .5f)), 0, h / 2) : h;
        const int to = opacity ? h - from : h;
        for (int j = 0; j < from; ++j)
            out[j * dstAlong] =
                (!opacity && (j < inset || j >= h - inset)) ? 0 : strip;
        for (int j = to; j < h; ++j)
            out[j * dstAlong] = strip;
        const float x =
            std::clamp((c + .5f) * ratio - .5f, 0.f, float(full - 1));
        const int col = int(x);
        const unsigned fx = unsigned((x - col) * 256 + .5f);
        const UINT32* a = P->pixels + col * srcCross;
        const UINT32* b = P->pixels + std::min(col + 1, full - 1) * srcCross;
        const long long step = int(65536.f / scale + .5f);
        long long pos = static_cast<long long>(
            ((from + .5f - off) / scale - .5f) * 65536.f);
        for (int j = from; j < to; ++j, pos += step) {
            const auto y = std::clamp(pos, 0LL, (h - 1) * 65536LL);
            const int row = y >> 16;
            const int lo = row * srcAlong,
                      hi = std::min(row + 1, h - 1) * srcAlong;
            const unsigned fy = (y >> 8) & 255;
            UINT32 color =
                mix(mix(a[lo], b[lo], fx), mix(a[hi], b[hi], fx), fy);
            if (opacity < 256)
                color = mix(0, color, opacity);
            out[j * dstAlong] = std::max(color, strip);
        }
    }
    DrawHandle(dest.gfx, pw, ph, eReal, horiz);
    return true;
}

static void Render() {
    if (!P->hwnd || !Gp.ok || P->curW <= 0)
        return;

    const bool horiz = P->horiz;
    const bool atMax = P->atMax;
    const int style = ((g_cfg.style == 1 || g_cfg.style == 2) && !Expanded())
                          ? 0
                          : g_cfg.style;
    const bool jelly = style == 1;
    const bool ripple = style == 2;
    const bool genie = style == 4;
    const bool oval = style == 5;
    const bool drop = style == 6;

    int hFull = (int)(P->curH + 0.5);
    float eReal = ExpandFactor();
    float introK = std::clamp(P->intro, 0.0f, 1.0f);
    float p = std::min(eReal, introK);

    int w = (int)(P->curW + 0.5), h = hFull;
    float ovalR = 0.0f;
    float shapeX = 0.0f, shapeY = 0.0f, shapeW = 0.0f, shapeH = 0.0f;
    bool dropNeck = false;
    float dropXa = 0.0f, dropXb = 0.0f, dropRa = 0.0f, dropRb = 0.0f,
          dropHn = 0.0f, dropCy = 0.0f, dropCx = 0.0f;
    float jT = 0.0f, jSp = 1.0f, jHs = 1.0f, rFy = 0.0f, rF = 0.0f;
    if (jelly || ripple)
        jT = LinearT(p);
    if (jelly) {
        jSp = jT >= 0.999f ? 1.0f : JellySpring(jT / 0.9f);
        float jig = jSp - 1.0f;
        float sw = (float)StripW() + (float)(FullW() - StripW()) * jSp;
        w = std::max(2, (int)(std::max(sw, 0.0f) + 0.5f));
        jHs = std::clamp(1.0f - jig * 0.5f, 0.6f, 1.12f);
        h = std::max(2, (int)((float)hFull * jHs + 0.5f));
    } else if (ripple) {
        float pe = 1.0f - powf(1.0f - std::clamp(jT / 0.3f, 0.0f, 1.0f), 3.0f);
        float sw = (float)StripW() + (float)(FullW() - StripW()) * pe;
        w = std::max(2, (int)(sw + 0.5f));
        rF = std::clamp((jT - 0.1f) / 0.75f, 0.0f, 1.0f);
        rFy = -(float)Sc(40) + ((float)hFull + (float)Sc(170)) * rF;
    } else if (genie) {
        w = FullW();
    } else if (oval) {
        float u1 = SmoothStep(p / 0.45f);
        float u2 = SmoothStep((p - 0.35f) / 0.65f);
        float sw = (float)StripW() + ((float)Sc(28) - (float)StripW()) * u1;
        float sh = (float)Sc(40) + ((float)Sc(48) - (float)Sc(40)) * u1;
        sw += ((float)FullW() - sw) * u2;
        sh += ((float)hFull - sh) * u2;
        w = std::max(2, (int)(sw + 0.5f));
        h = std::max(2, (int)(sh + 0.5f));
        ovalR = (std::min(sw, sh) / 2.0f) * (1.0f - u2) +
                (float)Sc(g_cfg.radius) * u2;
    } else if (drop) {
        float q1 = SmoothStep(p / 0.5f);
        float q2 = SmoothStep((p - 0.45f) / 0.55f);
        float fullW = (float)FullW();
        float rB = (float)Sc(10) + (float)Sc(4) * q1;
        float dB = (float)Sc(6) + q1 * (fullW * 0.62f + (float)Sc(4));
        float dr = (dB - rB) * (1.0f - q2);
        float dl = (dB + rB) + (fullW - (dB + rB)) * q2;
        float hh = rB + ((float)hFull / 2.0f - rB) * q2;
        float ra = (float)Sc(9);
        w = std::max(2, (int)(dl + 0.5f) + 1);
        h = std::max(2, (int)(std::max(hh, ra) * 2.0f + 0.5f) + 2);
        auto X = [&](float d) { return atMax ? (float)w - d : d; };
        float x1 = X(dr), x2 = X(dl);
        shapeX = std::min(x1, x2);
        shapeW = fabsf(x1 - x2);
        dropCy = h / 2.0f;
        shapeY = dropCy - hh;
        shapeH = hh * 2.0f;
        ovalR = rB + ((float)Sc(g_cfg.radius) - rB) * q2;
        dropNeck = q2 < 0.25f && q1 < 0.98f;
        dropXa = X(-1.0f);
        dropXb = X(dB);
        dropRa = ra;
        dropRb = rB;
        dropHn = std::max(0.6f, (1.0f - q1) * (float)Sc(6));
        dropCx = (x1 + x2) / 2.0f;
    }
    if (!drop) {
        shapeX = 0.0f;
        shapeY = 0.0f;
        shapeW = (float)w;
        shapeH = (float)h;
    }
    if (w < 2 || h < 2)
        return;

    int pw = horiz ? h : w;
    int ph = horiz ? w : h;
    if (!EnsureSurface(pw, ph))
        return;

    float qx = horiz ? shapeY : shapeX;
    float qy = horiz ? shapeX : shapeY;
    float qw = horiz ? shapeH : shapeW;
    float qh = horiz ? shapeW : shapeH;

    void* g = P->gfx;
    Gp.Clear(g, 0x00000000);

    int bgA = std::clamp(g_cfg.opacity, 10, 100) * 255 / 100;
    int borderA = std::max(bgA, 90);

    const float baseR = (float)Sc(g_cfg.radius);
    float R = std::min(baseR, std::min(w, h) / 2.0f);
    if (oval || drop)
        R = ovalR;
    if (jelly) {
        R = std::min(std::clamp(baseR + (jSp - 1.0f) * (float)Sc(22),
                                std::min((float)Sc(4), baseR),
                                std::max((float)Sc(40), baseR)),
                     std::min(w, h) / 2.0f);
    }

    auto Pt = [&](float lx, float ly) {
        return horiz ? GpPointF{ly, lx} : GpPointF{lx, ly};
    };

    if (drop && dropNeck) {
        void* nb = nullptr;
        if (Gp.CreateFill(Argb(g_cfg.bg, bgA), &nb) == 0 && nb) {
            float cy = dropCy, xm = (dropXa + dropXb) / 2.0f;
            auto quad = [&](void* path, float x0, float y0, float qx2,
                            float qy2, float x1, float y1) {
                GpPointF a = Pt(x0, y0);
                GpPointF b = Pt(x0 + 2.0f / 3.0f * (qx2 - x0),
                                y0 + 2.0f / 3.0f * (qy2 - y0));
                GpPointF c = Pt(x1 + 2.0f / 3.0f * (qx2 - x1),
                                y1 + 2.0f / 3.0f * (qy2 - y1));
                GpPointF d = Pt(x1, y1);
                Gp.AddPathBezier(path, a.x, a.y, b.x, b.y, c.x, c.y, d.x, d.y);
            };
            void* np = nullptr;
            if (Gp.CreatePath(0, &np) == 0 && np) {
                quad(np, dropXa, cy - dropRa * 0.8f, xm, cy - dropHn, dropXb,
                     cy - dropRb * 0.8f);
                GpPointF l1 = Pt(dropXb, cy - dropRb * 0.8f),
                         l2 = Pt(dropXb, cy + dropRb * 0.8f);
                Gp.AddPathLine(np, l1.x, l1.y, l2.x, l2.y);
                quad(np, dropXb, cy + dropRb * 0.8f, xm, cy + dropHn, dropXa,
                     cy + dropRa * 0.8f);
                Gp.ClosePathFig(np);
                Gp.FillPath(g, nb, np);
                Gp.DeletePath(np);
            }
            void* ep = nullptr;
            if (Gp.CreatePath(0, &ep) == 0 && ep) {
                GpPointF ec = Pt(dropXa, cy);
                Gp.AddPathEllipse(ep, ec.x - dropRa, ec.y - dropRa,
                                  dropRa * 2.0f, dropRa * 2.0f);
                Gp.FillPath(g, nb, ep);
                Gp.DeletePath(ep);
            }
            Gp.DelBrush(nb);
        }
    }

    if (ripple) {
        float cl = std::max(rFy, 1.0f);
        void* rc = RoundPath(0.0f, 0.0f, horiz ? cl : (float)pw,
                             horiz ? (float)ph : cl, 0.5f);
        if (rc) {
            Gp.SetClipPath(g, rc, 0);
            Gp.DeletePath(rc);
        }
    }

    void* bgPath = RoundPath(qx + 0.5f, qy + 0.5f, qw - 1.0f, qh - 1.0f, R);
    if (bgPath) {
        void* br = nullptr;
        if (g_cfg.glass) {
            GpPointF p1{0.0f, qy}, p2{0.0f, qy + qh};
            Gp.CreateLineBrush(
                &p1, &p2, Argb(Mix(g_cfg.bg, RGB(255, 255, 255), 0.14f), bgA),
                Argb(g_cfg.bg, bgA), 0, &br);
        } else {
            Gp.CreateFill(Argb(g_cfg.bg, bgA), &br);
        }
        if (br) {
            Gp.FillPath(g, br, bgPath);
            Gp.DelBrush(br);
        }
        Gp.DeletePath(bgPath);
    }

    if (g_cfg.glass) {
        float sheenH = qh * 0.5f;
        void* sheen = RoundPath(qx + 1.0f, qy + 1.0f, qw - 2.0f, sheenH, R);
        if (sheen) {
            GpPointF p1{0.0f, qy}, p2{0.0f, qy + sheenH};
            void* sb = nullptr;
            if (Gp.CreateLineBrush(&p1, &p2, Argb(RGB(255, 255, 255), 46),
                                   Argb(RGB(255, 255, 255), 0), 0, &sb) == 0 &&
                sb) {
                Gp.FillPath(g, sb, sheen);
                Gp.DelBrush(sb);
            }
            Gp.DeletePath(sheen);
        }
    }

    void* borderPath = RoundPath(qx + 0.5f, qy + 0.5f, qw - 1.0f, qh - 1.0f, R);
    if (borderPath) {
        void* pen = nullptr;
        UINT32 bc = g_cfg.glass ? Argb(RGB(255, 255, 255), 70)
                                : Argb(g_cfg.border, borderA);
        if (Gp.CreatePen(bc, 1.0f, 2, &pen) == 0 && pen) {
            Gp.DrawPath(g, pen, borderPath);
            Gp.DelPen(pen);
        }
        Gp.DeletePath(borderPath);
    }

    if (ripple) {
        Gp.ResetClip(g);
        float la = (1.0f - rF) * std::clamp(jT * 6.0f, 0.0f, 1.0f);
        if (la > 0.02f && rFy > 0.0f && rFy < (float)hFull + (float)Sc(10)) {
            void* lp = nullptr;
            if (Gp.CreatePen(Argb(g_cfg.accent, (int)(190.0f * la)),
                             (float)std::max(2, Sc(2)), 2, &lp) == 0 &&
                lp) {
                Gp.SetPenStartCap(lp, 2);
                Gp.SetPenEndCap(lp, 2);
                GpPointF a = horiz ? GpPointF{rFy, (float)Sc(4)}
                                   : GpPointF{(float)Sc(4), rFy};
                GpPointF b = horiz ? GpPointF{rFy, (float)w - Sc(4)}
                                   : GpPointF{(float)w - Sc(4), rFy};
                Gp.DrawLine(g, lp, a.x, a.y, b.x, b.y);
                Gp.DelPen(lp);
            }
        }
    }

    float e = (genie || oval || drop) ? 1.0f : eReal;

    if (!genie && !drop) {
        DrawHandle(g, pw, ph, oval ? std::clamp(p * 3.0f, 0.0f, 1.0f) : eReal,
                   horiz);
    }

    if (oval || drop) {
        void* clip = RoundPath(qx + 1.0f, qy + 1.0f, qw - 2.0f, qh - 2.0f,
                               std::max(0.5f, R - 1.0f));
        if (clip) {
            Gp.SetClipPath(g, clip, 0);
            Gp.DeletePath(clip);
        }
        float tx = drop ? dropCx - FullW() / 2.0f : (w - FullW()) / 2.0f;
        float ty = (h - hFull) / 2.0f;
        if (horiz) {
            Gp.TranslateWorld(g, ty, tx, 0);
        } else {
            Gp.TranslateWorld(g, tx, ty, 0);
        }
    }

    if (e > 0.02f && (!(oval || drop) || p > (oval ? 0.3f : 0.55f))) {
        float s = (float)SlotSize(), m = (float)Margin(), px = (float)IconPx();

        float offX = (atMax || oval || drop) ? 0.0f : (float)(w - FullW());
        if (ripple)
            offX = atMax ? (float)(w - FullW()) : 0.0f;
        float first = jelly ? ((float)w - CrossStep() * P->lanes) / 2.f
                            : (float)CrossOff() + offX;
        int nItems = (int)P->items.size();

        for (int i = 0; i < TotalSlots(); i++) {
            bool isPlus = i == nItems;
            float pos = isPlus ? P->plus.pos : P->items[i].pos;
            float lane = isPlus ? P->plus.lane : P->items[i].lane;
            float left = first + CrossStep() * lane;
            float hov = isPlus ? P->plus.hover : P->items[i].hover;
            float app = isPlus ? 1.0f : P->items[i].appear;

            float top = (m + pos * AlongStep()) * jHs;
            float sA = s * jHs;
            float cx = left + s / 2.0f,
                  cy = top + (NamesBelow() ? AlongStep() * jHs : sA) / 2.0f;

            if (hov > 0.01f && !g_cfg.magnify) {
                if (horiz) {
                    FillRound(g, top + 1, left + 1, AlongStep() * jHs - 2,
                              CrossStep() - 2,
                              std::min((float)Sc(10), (float)Sc(g_cfg.radius)),
                              g_cfg.hover, (int)(hov * 255));
                } else {
                    FillRound(g, left + 1, top + 1, CrossStep() - 2, sA - 2,
                              std::min((float)Sc(10), (float)Sc(g_cfg.radius)),
                              g_cfg.hover, (int)(hov * 255));
                }
            }

            float aspX = 1.0f, aspY = 1.0f;
            float prog = e;
            float delay = std::min(i, 6) * 0.06f;
            float pop = std::clamp((prog - delay) / (1.0f - delay), 0.0f, 1.0f);

            float wave = isPlus ? P->plus.wave : P->items[i].wave;
            float zoom =
                1.0f + (g_cfg.magnify ? 0.30f * SmoothStep(wave) * SmoothStep(p)
                                      : 0.f);
            float scale;
            if (jelly) {
                float u = (jT - (float)std::min(i, 6) * 0.05f) / 0.9f;
                float s2 = jT >= 0.999f ? 1.0f : JellySpring(u);
                float j = s2 - 1.0f;
                scale = zoom * app * std::clamp(s2, 0.0f, 1.4f);
                aspX = std::max(0.3f, 1.0f + j * 0.35f);
                aspY = std::max(0.3f, 1.0f - j * 0.35f);
            } else if (ripple) {
                float d = (rFy - cy) / (float)Sc(60);
                float ap = std::clamp((d + 0.3f) / 0.8f, 0.0f, 1.0f);
                float bump = (jT >= 0.999f || d <= -0.3f)
                                 ? 0.0f
                                 : expf(-powf((d - 0.5f) / 0.55f, 2.0f));
                scale = zoom * app * SmoothStep(ap) * (1.0f + 0.4f * bump);
                float dx = (float)Sc(12) * bump;
                cx += atMax ? -dx : dx;
            } else if (style == 3) {
                scale = zoom * app;
            } else if (oval || drop) {
                float from = oval ? 0.3f : 0.55f;
                float po = std::clamp(
                    ((p - from) / (1.0f - from) - delay) / (1.0f - delay), 0.0f,
                    1.0f);
                scale = zoom * app * (1.0f - (1.0f - po) * (1.0f - po));
            } else {
                scale = zoom * app * (1.0f - (1.0f - pop) * (1.0f - pop));
            }

            if (!isPlus && i < nItems) {
                float pa = P->items[i].pressA;
                if (pa > 0.001f) {
                    scale *= 1.0f - 0.12f * pa;
                }
            }

            float pcx = horiz ? cy : cx;
            float pcy = horiz ? cx : cy;

            if (isPlus) {
                float arm = px * 0.25f * scale;
                void* pen = nullptr;
                if (Gp.CreatePen(Argb(g_cfg.accent, 255),
                                 (float)std::max(2, Sc(2)), 2, &pen) == 0 &&
                    pen) {
                    Gp.SetPenStartCap(pen, 2);
                    Gp.SetPenEndCap(pen, 2);
                    Gp.DrawLine(g, pen, pcx - arm, pcy, pcx + arm, pcy);
                    Gp.DrawLine(g, pen, pcx, pcy - arm, pcx, pcy + arm);
                    Gp.DelPen(pen);
                }
            } else {
                float sz = px * scale;

                const auto& images = *P->items[i].images;
                void* im = (g_cfg.magnify && images.imgBig) ? images.imgBig
                                                            : images.img;
                if (!im)
                    im = images.imgBig;
                float szA = sz * aspX, szB = sz * aspY;
                float dw = horiz ? szB : szA, dh = horiz ? szA : szB;
                if (std::min(dw, dh) >= 2.0f && im) {
                    if (!genie || !g_cfg.magnify ||
                        !DrawSteadyIcon(images, pcx, pcy, dw))
                        Gp.DrawImageRect(g, im, pcx - dw / 2, pcy - dh / 2, dw,
                                         dh);
                }
                float ra = P->items[i].runA * std::clamp(scale, 0.0f, 1.0f);
                if (g_cfg.showRunning && ra > 0.02f) {
                    float dr = std::max(1.5f, (float)Sc(2));
                    float edgeCross = atMax ? left + CrossStep() - (float)Sc(4)
                                            : left + (float)Sc(4);
                    float dcx = horiz ? cy : edgeCross;
                    float dcy = horiz ? edgeCross : cy;
                    void* dpath = nullptr;
                    void* dbr = nullptr;
                    if (Gp.CreatePath(0, &dpath) == 0 && dpath &&
                        Gp.CreateFill(Argb(g_cfg.accent, (int)(230.0f * ra)),
                                      &dbr) == 0 &&
                        dbr) {
                        Gp.AddArc(dpath, dcx - dr, dcy - dr, dr * 2.0f,
                                  dr * 2.0f, 0.0f, 359.9f);
                        Gp.FillPath(g, dbr, dpath);
                    }
                    if (dbr)
                        Gp.DelBrush(dbr);
                    if (dpath)
                        Gp.DeletePath(dpath);
                }
            }
            if (InlineNames()) {
                float x = pcx, y = pcy;
                if (oval || drop) {
                    x += horiz ? (h - hFull) * .5f
                               : (drop ? dropCx - FullW() * .5f
                                       : (w - FullW()) * .5f);
                    y += horiz ? (drop ? dropCx - FullW() * .5f
                                       : (w - FullW()) * .5f)
                               : (h - hFull) * .5f;
                }
                PaintName(isPlus ? P->addLabel : P->items[i].label, x, y,
                          (genie ? 1.f : SmoothStep((p - .65f) / .35f)) * app,
                          pw, ph);
            }
        }
    }

    if (oval || drop) {
        Gp.ResetWorld(g);
        Gp.ResetClip(g);
    }

    GdiFlush();

    HDC srcDc = P->memDc;
    int outW = w;
    // Stop scanline resampling once the warp is within one pixel.
    if (genie && p < 0.999f && (1.0f - p) * (FullW() - StripW()) > 0.7f) {
        int wOut = std::max(
            2, (int)((float)StripW() + (float)(FullW() - StripW()) * p + 0.5f));
        if (WarpTo(wOut, h, p, eReal)) {
            srcDc = P->warp.dc;
            outW = wOut;
        }
    }

    RECT wa = WorkArea();
    float introAlpha = introK;
    int slideOff = 0;
    if (style == 0) {
        slideOff = (int)((1.0f - introK) * (float)Sc(26));
    } else if (jelly || ripple) {
        introAlpha = std::clamp(introK * 3.0f, 0.0f, 1.0f);
    } else if (genie) {
        introAlpha = 1.0f;
    } else if (oval || drop) {
        introAlpha = std::clamp(introK * 3.0f, 0.0f, 1.0f);
    }

    int physW = horiz ? h : outW;
    int physH = horiz ? outW : h;
    POINT dst;
    if (!horiz) {
        dst.x = atMax ? wa.right - physW + slideOff : wa.left - slideOff;
        dst.y = wa.top + ((wa.bottom - wa.top) - physH) / 2;
    } else {
        dst.x = wa.left + ((wa.right - wa.left) - physW) / 2;
        dst.y = atMax ? wa.bottom - physH + slideOff : wa.top - slideOff;
    }
    SIZE sz{physW, physH};
    POINT src{0, 0};
    BYTE introA = (BYTE)(255.0f * introAlpha + 0.5f);
    BLENDFUNCTION bf{AC_SRC_OVER, 0, introA, AC_SRC_ALPHA};
    UpdateLayeredWindow(P->hwnd, nullptr, &dst, &sz, srcDc, &src, 0, &bf,
                        ULW_ALPHA);
}

static float Approach(float cur, float tgt, float k) {
    if (k >= 0.999f)
        return tgt;
    float d = tgt - cur;
    if (fabsf(d) < 0.003f)
        return tgt;
    return cur + d * k;
}

static void AnimStep() {
    double now = NowSec();
    float dt = (float)std::min(now - P->lastT, 0.05);
    P->lastT = now;
    float k = g_cfg.anim ? 1.0f - expf(-dt * g_cfg.speed / StyleTau()) : 1.0f;
    bool busy = false;

    auto stepF = [&](float& v, float t) {
        v = Approach(v, t, k);
        if (v != t)
            busy = true;
    };
    auto stepD = [&](double& v, double t, float kk) {
        double d = t - v;
        if (kk >= 0.999f || fabs(d) < 0.25) {
            v = t;
        } else {
            v += d * kk;
            busy = true;
        }
    };

    float kE = k;
    if ((g_cfg.style == 1 || g_cfg.style == 2) && g_cfg.anim &&
        P->tgtW >= P->curW) {
        kE = 1.0f - expf(-dt * g_cfg.speed / ExpandTau());
    }

    if (g_cfg.style == 4 && g_cfg.anim && P->curW != P->tgtW) {
        if (P->easeTarget != P->tgtW) {
            P->easeFrom = P->curW;
            P->easeTarget = P->tgtW;
            P->easeTime = 0;
        }
        P->easeTime += dt * g_cfg.speed;
        double u =
            std::clamp(P->easeTime / (P->expanded ? 0.305 : 0.235), 0.0, 1.0);
        // Continuous velocity, with a longer settling section.
        double t = u * (1.35 - 0.35 * u);
        double ease = t * t * (3.0 - 2.0 * t);
        P->curW =
            u >= 1.0 ? P->tgtW : P->easeFrom + (P->tgtW - P->easeFrom) * ease;
        if (u < 1.0)
            busy = true;
    } else {
        P->easeTarget = -1;
        stepD(P->curW, P->tgtW, kE);
    }
    stepD(P->curH, P->tgtH, k);

    int n = (int)P->items.size();
    for (int i = 0; i < n; i++) {
        if (!(g_dragActive && P == g_dragOwner && i == g_dragIdx)) {
            int ln = LaneFor(i);
            stepF(P->items[i].pos, ColumnFor(i, ln));
            stepF(P->items[i].lane, float(PhysicalLane(ln)));
        }
        if (!g_cfg.magnify)
            stepF(P->items[i].hover, P->hover == i ? 1.0f : 0.0f);
        stepF(P->items[i].appear, 1.0f);
        stepF(P->items[i].runA,
              (g_cfg.showRunning && P->items[i].running) ? 1.0f : 0.0f);
        {
            float target = (P->pressIdx == i && !g_dragActive) ? 1.0f : 0.0f;
            float kp = g_cfg.anim ? 1.0f - expf(-dt * 12.0f) : 1.0f;
            P->items[i].pressA = Approach(P->items[i].pressA, target, kp);
            if (P->items[i].pressA != target)
                busy = true;
        }
    }
    if (PlusVisible()) {
        int ln = LaneFor(n);
        stepF(P->plus.pos, ColumnFor(n, ln));
        stepF(P->plus.lane, float(PhysicalLane(ln)));
    }
    if (g_dragActive)
        busy = true;
    if (!g_cfg.magnify)
        stepF(P->plus.hover, P->hover == n ? 1.0f : 0.0f);
    P->intro = Approach(P->intro, 1.0f, kE);
    if (P->intro != 1.0f)
        busy = true;
    if (g_cfg.magnify) {
        // Only one cell can grow. A previously focused cell only settles
        // back to rest, independent of the pointer's direction or distance.
        const int focus = Expanded() && !g_dragActive ? P->hover : -1;
        const float grow = g_cfg.anim ? dt * g_cfg.speed / .115f : 1.f;
        const float shrink = g_cfg.anim ? dt * g_cfg.speed / .085f : 1.f;
        for (int i = 0; i < TotalSlots(); ++i) {
            float& wave = i < n ? P->items[i].wave : P->plus.wave;
            if (i == focus) {
                wave = std::min(1.f, wave + grow);
                if (wave < 1.f)
                    busy = true;
            } else if (wave > 0.f) {
                wave = std::max(0.f, wave - shrink);
                if (wave > 0.f)
                    busy = true;
            }
        }
    }

    Render();

    if (!busy)
        P->animRunning = false;
}

static void StartAnim() {
    if (!P->hwnd || P->animRunning)
        return;
    // Don't advance the initial frame by a full extra 16 ms on fast displays.
    P->lastT = NowSec() - 0.002;
    P->animRunning = true;
}

static void Relayout() {
    if (!P->hwnd)
        return;
    const int oldAcross = P->across, oldLanes = P->lanes;
    ArrangeGrid();
    bool reflow = P->lastCell != CellWidth() || oldAcross != P->across ||
                  oldLanes != P->lanes || P->curW <= 0;
    if (reflow)
        PrepareName(P->addLabel, AddCaption());
    P->lastCell = CellWidth();
    P->tgtW = Expanded() ? FullW() : StripW();
    P->tgtH = P->across * AlongStep() + Margin() * 2;
    if (reflow) {
        // Never animate indices across a line break.
        for (int i = 0; i < TotalSlots(); ++i) {
            const int ln = LaneFor(i);
            auto place = [&](auto& item) {
                item.pos = ColumnFor(i, ln);
                item.lane = float(PhysicalLane(ln));
                item.wave = 0;
                item.hover = 0;
            };
            if (i < (int)P->items.size())
                place(P->items[i]);
            else
                place(P->plus);
        }
        P->hover = -1;
        P->easeTarget = -1;
    }
    if (P->curW <= 0 || reflow) {
        bool initial = P->curW <= 0;
        P->curW = P->tgtW;
        P->curH = P->tgtH;
        P->intro = initial && g_cfg.anim ? 0.0f : 1.0f;
        Render();
    }
    UpdateTooltips();
    StartAnim();
}

static void Msg(const std::wstring& text) {
    bool prev = g_modal;
    g_modal = true;
    MessageBoxW(P->hwnd, text.c_str(), L"Quick Launch Dock Plus",
                MB_OK | MB_ICONINFORMATION | MB_TOPMOST);
    g_modal = prev;
}

static bool AddPath(std::wstring p) {
    while (!p.empty() && (p.front() == L'"' || iswspace(p.front())))
        p.erase(p.begin());
    while (!p.empty() && (p.back() == L'"' || iswspace(p.back())))
        p.pop_back();
    if (p.empty())
        return false;

    wchar_t exp[MAX_PATH * 2];
    DWORD n = ExpandEnvironmentStringsW(p.c_str(), exp, ARRAYSIZE(exp));
    if (n && n <= ARRAYSIZE(exp))
        p = exp;

    if (GetFileAttributesW(p.c_str()) == INVALID_FILE_ATTRIBUTES) {
        Msg(std::wstring(
                Tr(L"Path not found:", L"Путь не найден:", L"找不到路径：")) +
            L"\n" + p);
        return false;
    }
    if ((int)P->items.size() >= MaxItems()) {
        Msg(Tr(L"There is no more room on the dock.",
               L"На панели больше нет места.",
               L"收纳栏已满。可尝试减小图标或间距。"));
        return false;
    }
    for (auto& it : P->items)
        if (_wcsicmp(it.path.c_str(), p.c_str()) == 0)
            return false;

    Item it;
    it.path = p;
    it.name = TitleOf(p);
    LoadImages(it);
    PrepareName(it.label, it.name.c_str());
    it.pos = P->plus.pos;
    it.lane = P->plus.lane;
    it.appear = g_cfg.anim ? 0.0f : 1.0f;
    P->items.push_back(std::move(it));
    return true;
}

static bool AddUrl(const std::wstring& raw) {
    std::wstring u = NormalizeUrl(raw);
    if (u.empty()) {
        Msg(Tr(L"This does not look like a web address.",
               L"Это не похоже на адрес сайта.", L"请输入有效的网址。"));
        return false;
    }
    if ((int)P->items.size() >= MaxItems()) {
        Msg(Tr(L"There is no more room on the dock.",
               L"На панели больше нет места.",
               L"收纳栏已满。可尝试减小图标或间距。"));
        return false;
    }
    for (auto& it : P->items)
        if (_wcsicmp(it.path.c_str(), u.c_str()) == 0)
            return false;

    Item it;
    it.path = u;
    it.name = TitleOf(u);
    LoadImages(it);
    PrepareName(it.label, it.name.c_str());
    it.pos = P->plus.pos;
    it.lane = P->plus.lane;
    it.appear = g_cfg.anim ? 0.0f : 1.0f;
    P->items.push_back(std::move(it));
    return true;
}

static void Commit() {
    if (!SaveItems()) {
        SyncFromModel();
        Relayout();
        Msg(Tr(L"Could not save the dock. Check storage or try shorter paths.",
               L"Не удалось сохранить панель. Проверьте хранилище или "
               L"сократите пути.",
               L"收纳栏保存失败。请检查存储空间或缩短路径。"));
        return;
    }
    Relayout();
    // Reordering does not re-read storage or decode any icons.
    Panel* source = P;
    for (Panel* peer : g_panels) {
        if (peer == source || !peer->hwnd)
            continue;
        PanelScope scope(peer);
        SyncFromModel();
        Relayout();
    }
}

static void DragStart() {
    HideName();
    g_dragActive = true;
    g_dragOwner = P;
    g_dragIdx = P->pressIdx;
    // All panels mirror the same list. Reorder within the source panel only.
}

static bool PanelAlive(Panel* pn) {
    return pn &&
           std::find(g_panels.begin(), g_panels.end(), pn) != g_panels.end();
}

static void DragUpdate(POINT sp) {
    Panel* owner = g_dragOwner;
    if (!PanelAlive(owner) || g_dragIdx < 0 ||
        g_dragIdx >= (int)owner->items.size())
        return;

    RECT bounds{};
    if (!GetWindowRect(owner->hwnd, &bounds) || !PtInRect(&bounds, sp))
        return;
    {
        PanelScope sc(owner);
        POINT cp = sp;
        ScreenToClient(owner->hwnd, &cp);
        float along = owner->horiz ? (float)cp.x : (float)cp.y;
        int n = (int)owner->items.size();
        float s = (float)AlongStep(), m = (float)Margin();
        int idx = std::clamp(CellAt(cp, true), 0, n - 1);
        if (idx != g_dragIdx) {
            Item moved = owner->items[g_dragIdx];
            owner->items.erase(owner->items.begin() + g_dragIdx);
            owner->items.insert(owner->items.begin() + idx, moved);
            g_dragIdx = idx;
        }
        const int lane = LaneFor(g_dragIdx);
        const float first = float(LaneInset(lane)) / s;
        owner->items[g_dragIdx].pos = std::clamp((along - m) / s - .5f, first,
                                                 first + LaneLength(lane) - 1);
        owner->items[g_dragIdx].lane = float(PhysicalLane(lane));
        owner->hover = g_dragIdx;

        StartAnim();
    }
    for (Panel* pn : std::vector<Panel*>(g_panels)) {
        if (pn == owner)
            continue;
        if (pn->hover != -1) {
            PanelScope so(pn);
            pn->hover = -1;

            StartAnim();
        }
    }
}

static void DragEnd() {
    Panel* owner = g_dragOwner;
    g_dragActive = false;
    g_dragOwner = nullptr;
    g_dragIdx = -1;
    for (Panel* pn : std::vector<Panel*>(g_panels)) {
        PanelScope sc(pn);
        pn->hover = -1;

        pn->outsideTicks = 0;
        StartAnim();
    }
    if (PanelAlive(owner)) {
        PanelScope so(owner);
        Commit();
    }
}

constexpr int IDC_URL_LABEL = 1101;
constexpr int IDC_URL_EDIT = 1102;

static INT_PTR CALLBACK UrlDlgProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_INITDIALOG: {
            SetWindowLongPtrW(dlg, GWLP_USERDATA, lp);
            auto* text = (std::wstring*)lp;
            SetWindowTextW(dlg,
                           Tr(L"Add a website", L"Добавить сайт", L"添加网站"));
            SetDlgItemTextW(
                dlg, IDC_URL_LABEL,
                Tr(L"Web address (for example https://example.com):",
                   L"Адрес сайта (например, https://example.com):",
                   L"网址（例如 https://example.com）"));
            SetDlgItemTextW(dlg, IDOK, Tr(L"Add", L"Добавить", L"添加"));
            SetDlgItemTextW(dlg, IDCANCEL, Tr(L"Cancel", L"Отмена", L"取消"));
            HWND ed = GetDlgItem(dlg, IDC_URL_EDIT);
            SendMessageW(ed, EM_SETLIMITTEXT, 2000, 0);
            SetWindowTextW(ed, text->c_str());
            SetForegroundWindow(dlg);
            SetFocus(ed);
            SendMessageW(ed, EM_SETSEL, 0, -1);
            return FALSE;
        }
        case WM_COMMAND:
            if (LOWORD(wp) == IDOK) {
                auto* text =
                    (std::wstring*)GetWindowLongPtrW(dlg, GWLP_USERDATA);
                wchar_t buf[2100] = L"";
                GetDlgItemTextW(dlg, IDC_URL_EDIT, buf, ARRAYSIZE(buf));
                if (text)
                    *text = buf;
                EndDialog(dlg, 1);
                return TRUE;
            }
            if (LOWORD(wp) == IDCANCEL) {
                EndDialog(dlg, 0);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

static std::wstring ClipboardText() {
    std::wstring t;
    if (OpenClipboard(P->hwnd)) {
        HANDLE h = GetClipboardData(CF_UNICODETEXT);
        if (h) {
            auto p = (const wchar_t*)GlobalLock(h);
            if (p) {
                size_t limit = std::min<size_t>(GlobalSize(h) / sizeof(wchar_t),
                                                kStorageChars);
                size_t count = 0;
                while (count < limit && p[count])
                    ++count;
                if (count < limit)
                    t.assign(p, count);
                GlobalUnlock(h);
            }
        }
        CloseClipboard();
    }
    size_t nl = t.find_first_of(L"\r\n");
    if (nl != std::wstring::npos)
        t.resize(nl);
    return t;
}

static void AddSite() {
    std::wstring text;

    std::vector<WORD> t;
    auto putStr = [&](PCWSTR s) {
        do {
            t.push_back((WORD)*s);
        } while (*s++);
    };
    auto putD = [&](DWORD d) {
        t.push_back(LOWORD(d));
        t.push_back(HIWORD(d));
    };
    auto align = [&]() {
        if (t.size() & 1)
            t.push_back(0);
    };
    putD((DWORD)(DS_MODALFRAME | DS_CENTER | DS_SETFONT | DS_SETFOREGROUND |
                 WS_POPUP | WS_CAPTION | WS_SYSMENU));
    putD((DWORD)WS_EX_TOPMOST);
    t.push_back(4);
    t.push_back(0);
    t.push_back(0);
    t.push_back(270);
    t.push_back(62);
    t.push_back(0);
    t.push_back(0);
    putStr(L"");
    t.push_back(9);
    putStr(L"Segoe UI");
    auto item = [&](DWORD style, int x, int y, int cx, int cy, WORD id,
                    WORD cls) {
        align();
        putD(style | WS_CHILD | WS_VISIBLE);
        putD(0);
        t.push_back((WORD)x);
        t.push_back((WORD)y);
        t.push_back((WORD)cx);
        t.push_back((WORD)cy);
        t.push_back(id);
        t.push_back(0xFFFF);
        t.push_back(cls);
        putStr(L"");
        t.push_back(0);
    };
    item(SS_LEFT, 10, 8, 250, 10, IDC_URL_LABEL, 0x0082);
    item(ES_AUTOHSCROLL | WS_BORDER | WS_TABSTOP, 10, 20, 250, 14, IDC_URL_EDIT,
         0x0081);
    item(BS_DEFPUSHBUTTON | WS_TABSTOP, 148, 41, 56, 14, IDOK, 0x0080);
    item(BS_PUSHBUTTON | WS_TABSTOP, 208, 41, 52, 14, IDCANCEL, 0x0080);

    g_modal = true;
    INT_PTR r = DialogBoxIndirectParamW(GetModuleHandleW(nullptr),
                                        (LPCDLGTEMPLATEW)t.data(), P->hwnd,
                                        UrlDlgProc, (LPARAM)&text);
    g_modal = false;
    if (r == 1 && !TrimUrl(text).empty() && AddUrl(text))
        Commit();
}

static void PickAndAdd() {
    wchar_t file[MAX_PATH * 2] = L"";
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = P->hwnd;
    ofn.lpstrFilter =
        IsZh()
            ? L"程序和快捷方式\0*.exe;*.lnk;*.bat;*.cmd;*.url\0所有文件\0*.*\0"
        : IsRu()
            ? L"Программы и ярлыки\0*.exe;*.lnk;*.bat;*.cmd;*.url\0Все "
              L"файлы\0*.*\0"
            : L"Programs and shortcuts\0*.exe;*.lnk;*.bat;*.cmd;*.url\0All "
              L"files\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = ARRAYSIZE(file);
    ofn.lpstrTitle =
        Tr(L"Choose a program", L"Выберите программу", L"选择程序");
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR |
                OFN_DONTADDTORECENT | OFN_NODEREFERENCELINKS;
    g_modal = true;
    BOOL ok = GetOpenFileNameW(&ofn);
    g_modal = false;
    if (ok && AddPath(file))
        Commit();
}

static void ChangeIcon(int idx) {
    if (idx < 0 || idx >= (int)P->items.size())
        return;
    wchar_t file[MAX_PATH * 2] = L"";
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = P->hwnd;
    ofn.lpstrFilter =
        IsZh() ? L"图片\0*.png;*.jpg;*.jpeg;*.bmp;*.gif;*.ico\0所有文件\0*.*\0"
        : IsRu()
            ? L"Изображения\0*.png;*.jpg;*.jpeg;*.bmp;*.gif;*.ico\0Все "
              L"файлы\0*.*\0"
            : L"Images\0*.png;*.jpg;*.jpeg;*.bmp;*.gif;*.ico\0All files\0*.*\0";
    ofn.lpstrFile = file;
    ofn.nMaxFile = ARRAYSIZE(file);
    ofn.lpstrTitle = Tr(L"Choose an icon image",
                        L"Выберите картинку для иконки", L"选择图标图片");
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR |
                OFN_DONTADDTORECENT;
    g_modal = true;
    BOOL ok = GetOpenFileNameW(&ofn);
    g_modal = false;
    if (!ok)
        return;

    void* test = nullptr;
    if (Gp.BitmapFromFile(file, &test) != 0 || !test) {
        Msg(Tr(L"Could not load this image.",
               L"Не удалось загрузить это изображение.", L"无法加载此图片。"));
        return;
    }
    Gp.DisposeImage(test);

    P->items[idx].iconPath = file;
    LoadImages(P->items[idx]);
    Commit();
}

static void PastePath() {
    std::wstring t = ClipboardText();
    if (t.empty()) {
        Msg(Tr(L"The clipboard does not contain a path or link.",
               L"В буфере обмена нет пути или ссылки.",
               L"剪贴板中没有路径或链接。"));
        return;
    }
    if (LooksLikeUrl(t)) {
        if (AddUrl(t))
            Commit();
        return;
    }
    if (AddPath(t))
        Commit();
}

static const CLSID kCLSID_ShellWindows = {
    0x9BA05972,
    0xF6A8,
    0x11CF,
    {0xA4, 0x42, 0x00, 0xA0, 0xC9, 0x0A, 0x8F, 0x39}};
static const GUID kSID_STopLevelBrowser = {
    0x4C96BE40,
    0x915C,
    0x11CF,
    {0x99, 0xD3, 0x00, 0xAA, 0x00, 0x4A, 0xE8, 0x37}};

static bool LaunchViaExplorer(const std::wstring& file,
                              const std::wstring& args,
                              const std::wstring& dir,
                              PCWSTR verb) {
    IShellWindows* psw = nullptr;
    if (FAILED(CoCreateInstance(kCLSID_ShellWindows, nullptr,
                                CLSCTX_LOCAL_SERVER, __uuidof(IShellWindows),
                                (void**)&psw)) ||
        !psw) {
        return false;
    }

    VARIANT vtLoc, vtEmpty;
    VariantInit(&vtLoc);
    VariantInit(&vtEmpty);
    vtLoc.vt = VT_I4;
    vtLoc.lVal = CSIDL_DESKTOP;
    long hwnd = 0;
    IDispatch* pdisp = nullptr;
    HRESULT hr = psw->FindWindowSW(&vtLoc, &vtEmpty, SWC_DESKTOP, &hwnd,
                                   SWFO_NEEDDISPATCH, &pdisp);
    psw->Release();
    if (hr != S_OK || !pdisp)
        return false;

    IServiceProvider* psp = nullptr;
    hr = pdisp->QueryInterface(__uuidof(IServiceProvider), (void**)&psp);
    pdisp->Release();
    if (FAILED(hr) || !psp)
        return false;

    IShellBrowser* psb = nullptr;
    hr = psp->QueryService(kSID_STopLevelBrowser, __uuidof(IShellBrowser),
                           (void**)&psb);
    psp->Release();
    if (FAILED(hr) || !psb)
        return false;

    IShellView* psv = nullptr;
    hr = psb->QueryActiveShellView(&psv);
    psb->Release();
    if (FAILED(hr) || !psv)
        return false;

    IDispatch* pbg = nullptr;
    hr =
        psv->GetItemObject(SVGIO_BACKGROUND, __uuidof(IDispatch), (void**)&pbg);
    psv->Release();
    if (FAILED(hr) || !pbg)
        return false;

    IShellFolderViewDual* pfvd = nullptr;
    hr = pbg->QueryInterface(__uuidof(IShellFolderViewDual), (void**)&pfvd);
    pbg->Release();
    if (FAILED(hr) || !pfvd)
        return false;

    IDispatch* papp = nullptr;
    hr = pfvd->get_Application(&papp);
    pfvd->Release();
    if (FAILED(hr) || !papp)
        return false;

    IShellDispatch2* psd = nullptr;
    hr = papp->QueryInterface(__uuidof(IShellDispatch2), (void**)&psd);
    papp->Release();
    if (FAILED(hr) || !psd)
        return false;

    BSTR bFile = SysAllocString(file.c_str());
    VARIANT vArgs, vDir, vVerb, vShow;
    VariantInit(&vArgs);
    VariantInit(&vDir);
    VariantInit(&vVerb);
    VariantInit(&vShow);
    if (!args.empty()) {
        vArgs.vt = VT_BSTR;
        vArgs.bstrVal = SysAllocString(args.c_str());
    }
    if (!dir.empty()) {
        vDir.vt = VT_BSTR;
        vDir.bstrVal = SysAllocString(dir.c_str());
    }
    vVerb.vt = VT_BSTR;
    vVerb.bstrVal = SysAllocString(verb);
    vShow.vt = VT_I4;
    vShow.lVal = SW_SHOWNORMAL;

    hr = psd->ShellExecute(bFile, vArgs, vDir, vVerb, vShow);

    SysFreeString(bFile);
    VariantClear(&vArgs);
    VariantClear(&vDir);
    VariantClear(&vVerb);
    psd->Release();
    return SUCCEEDED(hr);
}

static void RunShell(const std::wstring& file,
                     const std::wstring& args,
                     const std::wstring& dir,
                     PCWSTR verb) {
    AllowSetForegroundWindow(ASFW_ANY);
    if (LaunchViaExplorer(file, args, dir, verb))
        return;
    ShellExecuteW(P->hwnd, verb, file.c_str(),
                  args.empty() ? nullptr : args.c_str(),
                  dir.empty() ? nullptr : dir.c_str(), SW_SHOWNORMAL);
}

static void Launch(const std::wstring& path, bool admin) {
    if (IsUrl(path)) {
        RunShell(path, L"", L"", L"open");
        return;
    }
    std::wstring dir;
    size_t pos = path.find_last_of(L"\\/");
    if (pos != std::wstring::npos)
        dir = path.substr(0, pos);
    RunShell(path, L"", dir, admin ? L"runas" : L"open");
}

static void ShowMenu(POINT sp, int idx) {
    HMENU m = CreatePopupMenu();
    bool isItem = idx < (int)P->items.size();
    bool isUrl = isItem && IsUrl(P->items[idx].path);
    if (isItem) {
        AppendMenuW(m, MF_STRING, ID_OPEN, Tr(L"Open", L"Открыть", L"打开"));
        if (!isUrl) {
            AppendMenuW(
                m, MF_STRING, ID_ADMIN,
                Tr(L"Run as administrator", L"Запуск от имени администратора",
                   L"以管理员身份运行"));
            AppendMenuW(
                m, MF_STRING, ID_FOLDER,
                Tr(L"Show in folder", L"Показать в папке", L"打开所在文件夹"));
        }
        AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(m, MF_STRING, ID_ICON,
                    Tr(L"Change icon...", L"Сменить иконку…", L"更换图标…"));
        AppendMenuW(
            m, MF_STRING | (P->items[idx].iconPath.empty() ? MF_GRAYED : 0),
            ID_ICON_RESET,
            Tr(L"Reset icon", L"Сбросить иконку", L"恢复默认图标"));
        AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(m, MF_STRING | (idx == 0 ? MF_GRAYED : 0), ID_UP,
                    Tr(L"Move earlier", L"Переместить выше", L"向前移动"));
        AppendMenuW(
            m, MF_STRING | (idx + 1 >= (int)P->items.size() ? MF_GRAYED : 0),
            ID_DOWN, Tr(L"Move later", L"Переместить ниже", L"向后移动"));
        AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
        HMENU add = CreatePopupMenu();
        AppendMenuW(
            add, MF_STRING, ID_PICK,
            Tr(L"Choose a program...", L"Выбрать программу…", L"选择程序…"));
        AppendMenuW(add, MF_STRING, ID_URL,
                    Tr(L"Add a website...", L"Добавить сайт…", L"添加网站…"));
        AppendMenuW(add, MF_STRING, ID_PASTE,
                    Tr(L"Paste a path or link from the clipboard",
                       L"Вставить путь или ссылку из буфера обмена",
                       L"粘贴路径或链接"));
        AppendMenuW(
            m, MF_POPUP, (UINT_PTR)add,
            Tr(L"Add to the dock", L"Добавить на панель", L"添加到收纳栏"));
        AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(
            m, MF_STRING, ID_REMOVE,
            Tr(L"Remove from dock", L"Удалить с панели", L"从收纳栏移除"));
    } else {
        AppendMenuW(
            m, MF_STRING, ID_PICK,
            Tr(L"Choose a program...", L"Выбрать программу…", L"选择程序…"));
        AppendMenuW(m, MF_STRING, ID_URL,
                    Tr(L"Add a website...", L"Добавить сайт…", L"添加网站…"));
        AppendMenuW(m, MF_STRING, ID_PASTE,
                    Tr(L"Paste a path or link from the clipboard",
                       L"Вставить путь или ссылку из буфера обмена",
                       L"粘贴路径或链接"));
    }

    g_modal = true;
    SetForegroundWindow(P->hwnd);
    int cmd = TrackPopupMenu(
        m,
        TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON |
            (P->horiz ? (P->atMax ? TPM_BOTTOMALIGN : TPM_TOPALIGN)
                      : (P->atMax ? TPM_RIGHTALIGN : TPM_LEFTALIGN)),
        sp.x, sp.y, 0, P->hwnd, nullptr);
    PostMessageW(P->hwnd, WM_NULL, 0, 0);
    DestroyMenu(m);
    g_modal = false;
    P->outsideTicks = 0;

    switch (cmd) {
        case ID_OPEN:
            Launch(P->items[idx].path, false);
            break;
        case ID_ADMIN:
            Launch(P->items[idx].path, true);
            break;
        case ID_FOLDER: {
            std::wstring args = L"/select,\"" + P->items[idx].path + L"\"";
            RunShell(L"explorer.exe", args, L"", L"open");
            break;
        }
        case ID_ICON:
            ChangeIcon(idx);
            break;
        case ID_ICON_RESET:
            P->items[idx].iconPath.clear();
            LoadImages(P->items[idx]);
            Commit();
            break;
        case ID_REMOVE:

            P->items.erase(P->items.begin() + idx);
            P->hover = -1;
            Commit();
            break;
        case ID_UP:
            if (idx > 0)
                std::swap(P->items[idx], P->items[idx - 1]);
            Commit();
            break;
        case ID_DOWN:
            if (idx + 1 < (int)P->items.size())
                std::swap(P->items[idx], P->items[idx + 1]);
            Commit();
            break;
        case ID_URL:
            AddSite();
            break;
        case ID_PICK:
            PickAndAdd();
            break;
        case ID_PASTE:
            PastePath();
            break;
    }
}

static DWORD g_lastRunScan = 0;

static void RefreshRunning() {
    if (!g_cfg.showRunning)
        return;
    bool anyOpen = false;
    for (Panel* pn : g_panels) {
        if (pn->hwnd && pn->curW > StripW() + 1)
            anyOpen = true;
    }
    if (!anyOpen)
        return;
    DWORD now = GetTickCount();
    if (g_lastRunScan && now - g_lastRunScan < 1000)
        return;
    g_lastRunScan = now;

    std::vector<std::wstring> paths, names;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE)
        return;
    PROCESSENTRY32W pe{};
    pe.dwSize = sizeof(pe);
    if (Process32FirstW(snap, &pe)) {
        do {
            wchar_t buf[MAX_PATH * 2];
            DWORD n = ARRAYSIZE(buf);
            bool got = false;
            HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                                   pe.th32ProcessID);
            if (h) {
                got = QueryFullProcessImageNameW(h, 0, buf, &n) != 0;
                CloseHandle(h);
            }
            if (got) {
                paths.push_back(LowerStr(buf));
            } else {
                names.push_back(LowerStr(pe.szExeFile));
            }
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    std::sort(paths.begin(), paths.end());
    std::sort(names.begin(), names.end());

    for (Panel* pn : std::vector<Panel*>(g_panels)) {
        PanelScope sc(pn);
        bool changed = false;
        for (auto& it : P->items) {
            bool r =
                !it.exeKey.empty() &&
                (std::binary_search(paths.begin(), paths.end(), it.exeKey) ||
                 std::binary_search(names.begin(), names.end(), it.exeName));
            if (r != it.running) {
                it.running = r;
                changed = true;
            }
        }
        if (changed)
            StartAnim();
    }
}

static bool EdgeTrigger(RECT r, POINT pt) {
    int depth = Sc(14);
    if (P->horiz) {
        int inset = (r.right - r.left) / 10;
        r.left += inset;
        r.right -= inset;
        if (P->atMax)
            r.top = r.bottom - depth;
        else
            r.bottom = r.top + depth;
    } else {
        int inset = (r.bottom - r.top) / 10;
        r.top += inset;
        r.bottom -= inset;
        if (P->atMax)
            r.left = r.right - depth;
        else
            r.right = r.left + depth;
    }
    return PtInRect(&r, pt);
}
static void ExpandOnEntry() {
    P->outsideTicks = 0;
    if (P->expanded || !g_cfg.autoHide || g_modal)
        return;
    P->expanded = true;
    Relayout();
    RefreshRunning();
}

static bool HideForForeground() {
    bool hide = false;
    if (g_cfg.hideFs) {
        HWND fg = GetForegroundWindow();
        if (fg && fg != P->hwnd) {
            wchar_t cls[64] = {};
            GetClassNameW(fg, cls, ARRAYSIZE(cls));
            if (wcscmp(cls, L"Progman") && wcscmp(cls, L"WorkerW") &&
                wcscmp(cls, L"Shell_TrayWnd") &&
                wcscmp(cls, L"Shell_SecondaryTrayWnd")) {
                HMONITOR mon = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
                if (mon == PrimaryMon()) {
                    RECT r{};
                    MONITORINFO mi{};
                    mi.cbSize = sizeof(mi);
                    if (!GetWindowRect(fg, &r) || !GetMonitorInfoW(mon, &mi))
                        return !IsWindowVisible(P->hwnd);
                    auto covers = [&](const RECT& area) {
                        return r.left <= area.left + 1 &&
                               r.top <= area.top + 1 &&
                               r.right >= area.right - 1 &&
                               r.bottom >= area.bottom - 1;
                    };
                    hide = !IsIconic(fg) &&
                           (covers(mi.rcMonitor) ||
                            (g_cfg.hideMaximized &&
                             (IsZoomed(fg) || covers(mi.rcWork))));
                }
            }
        }
    }

    return hide;
}

static void OnTick() {
    if (g_modal || !P->hwnd)
        return;

    bool hide = HideForForeground();
    bool vis = IsWindowVisible(P->hwnd);
    if (hide && vis)
        ShowWindow(P->hwnd, SW_HIDE);
    if (!hide && !vis) {
        P->intro = g_cfg.anim ? 0.0f : 1.0f;
        Render();
        ShowWindow(P->hwnd, SW_SHOWNOACTIVATE);
        StartAnim();
    }
    if (hide)
        HideName();
    if (hide)
        return;

    POINT pt{};
    RECT wr{};
    if (!GetCursorPos(&pt) || !GetWindowRect(P->hwnd, &wr))
        return;
    if (P->hover >= 0 || P->tipIndex >= 0 || P->tipPending >= 0) {
        POINT cursor{};
        int hover = -1;
        if (GetCursorPos(&cursor) && ScreenToClient(P->hwnd, &cursor))
            hover = HitTest(cursor);
        UpdateName(hover);
    }
    if (!g_dragActive && !PtInRect(&wr, pt) && P->hover >= 0) {
        P->hover = -1;
        StartAnim();
    }
    if (!g_cfg.autoHide)
        return;
    if (g_cfg.style == 5 || g_cfg.style == 6) {
        RECT wa = WorkArea();
        int zl = (int)(P->curH + 0.5), zw = Sc(10);
        RECT edge;
        if (!P->horiz) {
            int zy = wa.top + ((wa.bottom - wa.top) - zl) / 2;
            edge = P->atMax ? RECT{wa.right - zw, zy, wa.right, zy + zl}
                            : RECT{wa.left, zy, wa.left + zw, zy + zl};
        } else {
            int zx = wa.left + ((wa.right - wa.left) - zl) / 2;
            edge = P->atMax ? RECT{zx, wa.bottom - zw, zx + zl, wa.bottom}
                            : RECT{zx, wa.top, zx + zl, wa.top + zw};
        }
        UnionRect(&wr, &wr, &edge);
    }
    if (g_cfg.style == 4) {
        if (!P->expanded) {
            if (EdgeTrigger(wr, pt))
                ExpandOnEntry();
            return;
        }
        InflateRect(&wr, Sc(8), Sc(5));
    }
    if (PtInRect(&wr, pt) || P->pressIdx >= 0 || g_dragActive) {
        ExpandOnEntry();
    } else if (P->expanded && ++P->outsideTicks >= 14) {
        P->expanded = false;
        P->hover = -1;
        Relayout();
    }
}

static LRESULT PanelProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_CREATE: {
            P->hwnd = hwnd;
            P->tip = CreateWindowExW(
                WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr,
                WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX, CW_USEDEFAULT,
                CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, hwnd, nullptr,
                GetModuleHandleW(nullptr), nullptr);
            if (P->tip)
                SendMessageW(P->tip, TTM_SETMAXTIPWIDTH, 0, Sc(330));
            SetTimer(hwnd, kTickId, 32, nullptr);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_LBUTTONDOWN: {
            HideName();
            POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            int hit = HitTest(pt);
            if (hit >= 0 && hit < (int)P->items.size()) {
                P->pressIdx = hit;
                P->pressPt = pt;
                SetCapture(hwnd);
                StartAnim();
            }
            return 0;
        }
        case WM_CAPTURECHANGED: {
            if ((HWND)lp != hwnd) {
                if (g_dragActive)
                    DragEnd();
                P->pressIdx = -1;
                StartAnim();
            }
            return 0;
        }
        case WM_MOUSEMOVE: {
            // Trigger on the pointer event. Keep a fallback timer for
            // fullscreen detection, leave grace period and fallback only.
            POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            if (g_cfg.autoHide && !g_modal) {
                if (!P->expanded && g_cfg.style == 4) {
                    RECT client{};
                    if (!GetClientRect(hwnd, &client) ||
                        !EdgeTrigger(client, pt))
                        return 0;
                }
                ExpandOnEntry();
            }
            if (P->pressIdx >= 0 && (wp & MK_LBUTTON)) {
                if (!g_dragActive && P->pressIdx < (int)P->items.size()) {
                    int dx = pt.x - P->pressPt.x, dy = pt.y - P->pressPt.y;
                    int th = Sc(6);
                    if (dx * dx + dy * dy >= th * th)
                        DragStart();
                }
                if (g_dragActive) {
                    POINT sp = pt;
                    ClientToScreen(hwnd, &sp);
                    DragUpdate(sp);
                    return 0;
                }
            }
            int hit = HitTest(pt);

            if (hit != P->hover) {
                HideName();
                P->hover = hit;
                StartAnim();
            }
            if (!P->tracking) {
                TRACKMOUSEEVENT t{sizeof(t), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&t);
                P->tracking = true;
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            P->tracking = false;
            if (g_dragActive)
                return 0;
            // Ignore transient loss to the tooltip while still inside the
            // panel.
            POINT cursor;
            RECT bounds;
            if (GetCursorPos(&cursor) && GetWindowRect(hwnd, &bounds) &&
                PtInRect(&bounds, cursor))
                return 0;
            HideName();
            P->hover = -1;

            StartAnim();
            return 0;
        case WM_LBUTTONUP: {
            POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            if (P->pressIdx >= 0) {
                bool wasDrag = g_dragActive;
                int idx = P->pressIdx;
                P->pressIdx = -1;
                StartAnim();
                if (wasDrag)
                    DragEnd();
                if (GetCapture() == hwnd)
                    ReleaseCapture();
                if (!wasDrag && idx < (int)P->items.size() &&
                    HitTest(pt) == idx) {
                    Launch(P->items[idx].path, false);
                }
                return 0;
            }
            int hit = HitTest(pt);
            if (hit >= 0) {
                if (hit < (int)P->items.size())
                    Launch(P->items[hit].path, false);
                else
                    PickAndAdd();
            }
            return 0;
        }
        case WM_RBUTTONUP: {
            if (g_dragActive || P->pressIdx >= 0 || g_modal)
                return 0;
            HideName();
            POINT pt{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            int hit = HitTest(pt);
            if (hit < 0 && !PlusVisible() && Expanded())
                hit = (int)P->items.size();
            if (hit >= 0) {
                ClientToScreen(hwnd, &pt);
                ShowMenu(pt, hit);
            }
            return 0;
        }
        case WM_DROPFILES: {
            HDROP hd = (HDROP)wp;
            UINT n = DragQueryFileW(hd, 0xFFFFFFFF, nullptr, 0);
            bool changed = false;
            for (UINT i = 0; i < n; i++) {
                wchar_t buf[MAX_PATH * 2];
                if (DragQueryFileW(hd, i, nullptr, 0) >= ARRAYSIZE(buf)) {
                    Msg(Tr(L"The dropped path is too long.",
                           L"Слишком длинный путь.", L"拖入的路径太长。"));
                    continue;
                }
                if (DragQueryFileW(hd, i, buf, ARRAYSIZE(buf)))
                    changed |= AddPath(buf);
            }
            DragFinish(hd);
            if (changed)
                Commit();
            return 0;
        }
        case WM_TIMER:
            if (wp == kTickId)
                OnTick();
            return 0;
        case 0x0320:
            if (g_cfg.followTheme) {
                HWND c = g_ctrl.load();
                if (c)
                    PostMessageW(c, WM_RELOAD, 0, 0);
            }
            return 0;
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            OnDisplayChanged();
            Relayout();
            return 0;
        case WM_SETTINGCHANGE:
            if (g_cfg.followTheme && lp &&
                wcscmp((LPCWSTR)lp, L"ImmersiveColorSet") == 0) {
                HWND c = g_ctrl.load();
                if (c)
                    PostMessageW(c, WM_RELOAD, 0, 0);
            }
            Relayout();
            return 0;
        case WM_DESTROY:
            HideName();
            KillTimer(hwnd, kTickId);
            P->animRunning = false;
            P->tip = nullptr;
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCCREATE) {
        auto* cs = (CREATESTRUCTW*)lp;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)cs->lpCreateParams);
    }
    Panel* me = (Panel*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    if (!me)
        return DefWindowProcW(hwnd, msg, wp, lp);
    PanelScope scope(me);
    return PanelProc(hwnd, msg, wp, lp);
}

static Panel* CreatePanel(int edge) {
    Panel* pn = new Panel();
    pn->edge = edge;
    pn->horiz = edge >= 2;
    pn->atMax = edge == 0 || edge == 3;

    PanelScope scope(pn);
    SyncFromModel();
    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_ACCEPTFILES,
        kClass, L"QuickLaunchDockPlus", WS_POPUP, 0, 0, 10, 10, nullptr,
        nullptr, GetModuleHandleW(nullptr), pn);
    if (!hwnd) {
        delete pn;
        return nullptr;
    }
    pn->hwnd = hwnd;
    g_panels.push_back(pn);
    Relayout();
    if (!HideForForeground())
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    return pn;
}

static void DestroyPanel(Panel* pn) {
    if (g_dragOwner == pn) {
        g_dragActive = false;
        g_dragOwner = nullptr;
        g_dragIdx = -1;
    }
    {
        PanelScope scope(pn);
        if (pn->hwnd)
            DestroyWindow(pn->hwnd);
        pn->hwnd = nullptr;

        pn->items.clear();
        FreeDib();
    }
    g_panels.erase(std::remove(g_panels.begin(), g_panels.end(), pn),
                   g_panels.end());
    delete pn;
}

static void SyncPanels() {
    for (int edge = 0; edge < 4; edge++) {
        Panel* existing = nullptr;
        for (Panel* pn : g_panels) {
            if (pn->edge == edge)
                existing = pn;
        }
        if (g_cfg.panels[edge] && !existing) {
            CreatePanel(edge);
        } else if (!g_cfg.panels[edge] && existing) {
            DestroyPanel(existing);
        }
    }
}

static void ReloadPanels() {
    for (auto& shortcut : g_shortcuts)
        LoadImages(shortcut);
    for (Panel* pn : std::vector<Panel*>(g_panels)) {
        PanelScope scope(pn);
        SyncFromModel();
        if (!g_cfg.autoHide)
            P->expanded = true;
        FreeDib();
        Relayout();
    }
}

constexpr wchar_t kCtlClass[] = L"WhQuickLaunchDockPlusCtl";
constexpr UINT_PTR kCtlRetryTimer = 1;
constexpr UINT_PTR kCtlRunTimer = 2;

static LRESULT CALLBACK CtrlProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_RELOAD) {
        if (g_modal || g_dragActive ||
            std::any_of(g_panels.begin(), g_panels.end(),
                        [](Panel* p) { return p->pressIdx >= 0; })) {
            SetTimer(hwnd, kCtlRetryTimer, 300, nullptr);
            return 0;
        }
        g_dpiReloadPending = false;
        int dpi = PrimaryDpi();
        bool dpiChanged = dpi != g_dpi;
        g_dpi = dpi;
        bool previousSingle = g_cfg.single;
        LoadSettings();
        if (g_cfg.showRunning)
            SetTimer(hwnd, kCtlRunTimer, 3000, nullptr);
        else
            KillTimer(hwnd, kCtlRunTimer);
        if (previousSingle != g_cfg.single)
            for (Panel* pn : std::vector<Panel*>(g_panels))
                DestroyPanel(pn);
        if (dpiChanged) {
            // Never interpolate between dimensions measured at different DPIs.
            for (Panel* pn : g_panels) {
                pn->curW = pn->curH = 0;
                pn->easeTarget = -1;
            }
        }
        ReloadPanels();
        SyncPanels();
        return 0;
    }
    if (msg == WM_TIMER && wp == kCtlRunTimer) {
        RefreshRunning();
        return 0;
    }
    if (msg == WM_TIMER && wp == kCtlRetryTimer) {
        KillTimer(hwnd, kCtlRetryTimer);
        PostMessageW(hwnd, WM_RELOAD, 0, 0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static HANDLE g_frameTimer = nullptr;
static LONGLONG g_qpcFreq = 0;
static LONGLONG g_nextFrame = 0;

static void PaceFrame(int fps) {
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    LONGLONG period = g_qpcFreq / fps;
    if (g_nextFrame == 0 || t.QuadPart - g_nextFrame > period * 4)
        g_nextFrame = t.QuadPart;
    g_nextFrame += period;
    for (;;) {
        QueryPerformanceCounter(&t);
        LONGLONG left = g_nextFrame - t.QuadPart;
        if (left <= 0)
            break;
        double ms = (double)left * 1000.0 / (double)g_qpcFreq;
        if (g_frameTimer && ms > 0.5) {
            LARGE_INTEGER due;
            due.QuadPart = -(LONGLONG)(ms * 10000.0);
            if (SetWaitableTimer(g_frameTimer, &due, 0, nullptr, nullptr,
                                 FALSE)) {
                WaitForSingleObject(g_frameTimer, 50);
                continue;
            }
        }
        if (ms > 3.0) {
            Sleep(1);
        } else {
            YieldProcessor();
        }
    }
}

static DWORD WINAPI UiThread(LPVOID) {
    MSG queueInit;
    PeekMessageW(&queueInit, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    if (g_stop)
        return 0;

    using SetDpiCtx_t = HANDLE(WINAPI*)(HANDLE);
    auto setDpiCtx = reinterpret_cast<SetDpiCtx_t>((void*)GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext"));
    if (setDpiCtx)
        setDpiCtx((HANDLE)(INT_PTR)-4);

    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (!GpInit()) {
        Wh_Log(L"Quick Launch Dock Plus: GDI+ init failed");
        CoUninitialize();
        return 0;
    }

    INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_WIN95_CLASSES};
    InitCommonControlsEx(&icc);

    g_dpi = PrimaryDpi();

    HINSTANCE hInst = GetModuleHandleW(nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kClass;
    RegisterClassW(&wc);

    WNDCLASSW cc{};
    cc.lpfnWndProc = CtrlProc;
    cc.hInstance = hInst;
    cc.lpszClassName = kCtlClass;
    RegisterClassW(&cc);

    LoadSettings();
    InitUserStorage();
    LoadItems();
    g_ctrl = CreateWindowExW(0, kCtlClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE,
                             nullptr, hInst, nullptr);
    SyncPanels();
    if (g_ctrl && g_cfg.showRunning)
        SetTimer(g_ctrl, kCtlRunTimer, 3000, nullptr);
    RefreshRunning();

    LARGE_INTEGER qf;
    QueryPerformanceFrequency(&qf);
    g_qpcFreq = qf.QuadPart;
    g_frameTimer =
        CreateWaitableTimerExW(nullptr, nullptr, 0x00000002, TIMER_ALL_ACCESS);

    MSG msg;
    bool quit = false;
    while (!quit) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (quit)
            break;

        bool any = false;
        for (Panel* pn : g_panels) {
            if (pn->animRunning)
                any = true;
        }
        if (any) {
            if (g_cfg.fps > 0) {
                PaceFrame(g_cfg.fps);
            } else if (FAILED(DwmFlush())) {
                Sleep(8);
            }
            for (Panel* pn : std::vector<Panel*>(g_panels)) {
                if (!pn->animRunning)
                    continue;
                PanelScope scope(pn);
                AnimStep();
            }
        } else {
            g_nextFrame = 0;
            WaitMessage();
        }
    }
    if (g_frameTimer) {
        CloseHandle(g_frameTimer);
        g_frameTimer = nullptr;
    }

    for (Panel* pn : std::vector<Panel*>(g_panels))
        DestroyPanel(pn);
    std::vector<Shortcut>().swap(g_shortcuts);
    HWND ctrl = g_ctrl.exchange(nullptr);
    if (ctrl)
        DestroyWindow(ctrl);
    UnregisterClassW(kClass, hInst);
    UnregisterClassW(kCtlClass, hInst);
    if (Gp.ok && Gp.Shutdown)
        Gp.Shutdown(Gp.token);
    Gp.ok = false;
    CoUninitialize();
    return 0;
}

BOOL WhTool_ModInit() {
    g_stop = false;
    g_thread = CreateThread(nullptr, 0, UiThread, nullptr, 0, &g_threadId);
    return g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    HWND h = g_ctrl.load();
    if (h)
        PostMessageW(h, WM_RELOAD, 0, 0);
}

void WhTool_ModUninit() {
    g_stop = true;
    if (g_thread) {
        PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}

#if !__has_include(<windhawk_tool_mod.h>)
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
#endif
