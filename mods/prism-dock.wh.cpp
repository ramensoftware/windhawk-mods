// ==WindhawkMod==
// @id              prism-dock
// @name            Prism Dock
// @name:zh-CN      棱镜 Dock
// @description     Prism glass for the Windows 11 taskbar, Start menu and Quick Settings in one Windhawk mod
// @description:zh-CN 一体式棱镜玻璃：任务栏 Dock、开始菜单与快速设置统一由一个 Windhawk 模块控制
// @version         0.6.16
// @author          Hw54188
// @github          https://github.com/Hw54188
// @homepage        https://github.com/Hw54188/PrismDock
// @license         GPL-3.0-only
// @include         explorer.exe
// @include         ShellHost.exe
// @include         StartMenuExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -lole32 -loleaut32 -lruntimeobject -lshcore -lshlwapi -lwindowsapp -luser32 -ladvapi32
// ==/WindhawkMod==

// SPDX-License-Identifier: GPL-3.0-only
// Modified by Hw54188 on 2026-12-25 for Prism Dock 0.6.16.
// Derived from m417z's Windows 11 Taskbar Styler v1.11.2 (GPLv3).
// https://github.com/m417z/my-windhawk-mods
// https://github.com/ramensoftware/windhawk-mods
// Start menu integration also derives from m417z's Windows 11 Start Menu
// Styler v1.8 (GPLv3) and its TranslucentTB brush and window plumbing.
// https://github.com/m417z/my-windhawk-mods
// Dock geometry informed by the Windows 11 Taskbar Styling Guide and
// Taskbar Dock Animation by Ph0en1x-dev. Prism motion and layout are custom.
// ==WindhawkModReadme==
/*
# ✨ Prism Dock · 棱镜 Dock

**Prism glass for the Windows 11 taskbar, Start menu, and Quick Settings.**

**为 Windows 11 的任务栏、开始菜单和快速设置添上棱镜玻璃。**

| 🪟 Platform | ⚙️ Tested with | ⚖️ License |
| :---: | :---: | :---: |
| **Windows 11 x64** · Build 26300 | **Windhawk 1.7.3** | **GPL-3.0-only** |

## ✦ Highlights · 功能亮点

| | English | 简体中文 |
| :---: | :--- | :--- |
| 🎛️ | **One mod, three surfaces.** Toggle Taskbar Dock, Start menu, and Quick Settings independently, with native buttons, menus, and click targets intact. | **一个 Mod，三处界面。** 任务栏 Dock、开始菜单与快速设置可分别开关，保留原生按钮、菜单和点击区域。 |
| 💎 | **Glass you can shape.** Tune tint, blur, corner radius, edge refraction, and dispersion. Dock and Start menu have separate glass settings; Quick Settings shares the Dock glass. | **随心雕琢的玻璃。** 可调底色浓度、模糊、圆角、边缘折射与色散。Dock 与开始菜单各有独立的玻璃参数，快速设置沿用 Dock 的玻璃。 |
| 🧲 | **Hover in motion.** Icons magnify smoothly as the pointer approaches, neighboring icons follow, and a highlight tracks across the Dock. Click areas stay unchanged. | **指尖下的灵动悬停。** 图标随鼠标接近平滑放大，相邻图标联动，高光沿 Dock 跟随；点击范围保持不变。 |
| 🎚️ | **Details, your way.** Hover animation is optional. App-button backgrounds, a time-only clock, and the four-square tray icon can each be configured. | **细节，按你的喜好。** 悬停动画可开关；应用按钮背景、只显示时间的时钟和四格托盘图标均可分别设置。 |
| 🧩 | **Native by design.** Uses Windows' own task buttons, notification area, hidden-icons panel, Show desktop, Start menu, and Quick Settings. | **原生体验。** 沿用 Windows 原生任务按钮、通知区域、隐藏图标面板、显示桌面、开始菜单和快速设置。 |
| 🌐 | **Bilingual settings.** Labels and descriptions follow Windhawk's display language: English or Simplified Chinese. | **双语设置。** 设置项名称和说明跟随 Windhawk 界面语言，支持英文与简体中文。 |

✨ **Tuning tip:** Set **Edge dispersion** to 0 for cleaner edges. To keep only ordinary blur, set **Edge refraction** to 0; this also disables dispersion.

✨ **调参小贴士：** 想让边缘更清晰，可先将**边缘色散**调到 0。想只保留普通模糊，将**边缘折射**调到 0，这会同时关闭色散。

## 🚀 Quick start · 快速上手

| | English | 简体中文 |
| :---: | :--- | :--- |
| 1️⃣ | **Clear the way.** Disable other Windhawk mods that style or animate these surfaces, including the legacy standalone Prism Start Menu 0.1.0. | **先排除冲突。** 停用其他会修改这些界面样式或动画的 Windhawk Mod，包括旧版独立「棱镜开始菜单」0.1.0。 |
| 2️⃣ | **Enable and tune.** Turn on Prism Dock, open its settings, and use the switches at the top to choose your surfaces. | **启用并调节。** 启用「棱镜 Dock」并打开设置，用顶部开关选择要使用的界面区域。 |
| 3️⃣ | **Restore anytime.** Turn off a switch to restore that surface, or disable the whole mod to return to the native Windows layout. | **随时恢复。** 关闭对应开关即可恢复该区域，停用整个 Mod 则恢复 Windows 原生布局。 |

## ⚠️ Compatibility · 兼容性

**English —** Prism Dock only initializes on **Windows 11 x64, OS build 26300** (run `winver` to check). The layout is tuned for a centered horizontal taskbar at the bottom of the screen; multi-monitor setups and other DPI or scaling settings have not been fully tested. High-contrast mode leaves native Windows styling in place.

**简体中文 —** Prism Dock 仅在 **Windows 11 x64 内部版本 26300** 上初始化（可运行 `winver` 查看）。当前布局针对屏幕底部居中的横向任务栏；多显示器、其他 DPI 或缩放设置尚未充分测试。高对比度下由 Windows 接管原生样式。

---

*GPL-3.0-only · Built on m417z's [Windows 11 Taskbar Styler 1.11.2](https://windhawk.net/mods/windows-11-taskbar-styler) and [Windows 11 Start Menu Styler 1.8](https://windhawk.net/mods/windows-11-start-menu-styler). XAML and brush paths also draw on TranslucentTB ExplorerTAP; layout and motion are informed by the Windows 11 Taskbar Styling Guide and Taskbar Dock Animation.*
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Dock: true
  $name: Taskbar Dock
  $name:zh-CN: 任务栏 Dock
  $description: Controls taskbar layout, glass, animations, and the notification area.
  $description:zh-CN: 控制任务栏布局、玻璃、动画和通知区域。
- StartMenu: true
  $name: Start menu
  $name:zh-CN: 开始菜单
  $description: Controls the main panel, search box, and mobile-device sidebar.
  $description:zh-CN: 控制主面板、搜索框和手机侧栏。
- QuickSettings: true
  $name: Quick Settings
  $name:zh-CN: 快速设置
  $description: Uses the Dock glass. If the taskbar buttons cannot be found, it keeps its system position.
  $description:zh-CN: 使用 Dock 玻璃。找不到任务栏按钮时保留系统位置。
- Motion:
  - Animation: true
    $name: Enable hover animation
    $name:zh-CN: 启用悬停动画
    $description: Controls icon scaling, neighboring icon movement, and the pointer-following highlight.
    $description:zh-CN: 控制图标缩放、相邻图标移动和跟随高光。
  - Magnify: 130
    $name: Icon magnification (%)
    $name:zh-CN: 图标放大比例（%）
    $description: 100–150. Set to 100 to keep the highlight without enlarging icons.
    $description:zh-CN: 100–150。设为 100 保留高光，关闭放大。
  - Radius: 96
    $name: Mouse influence radius
    $name:zh-CN: 鼠标影响半径
    $description: 40–220 logical pixels. Higher values include more icons in the animation.
    $description:zh-CN: 40–220 个逻辑像素。数值越大，参与动画的图标越多。
  $name: Dock animation
  $name:zh-CN: Dock 动画
- Layout:
  - AppBackground: false
    $name: Show app-button backgrounds
    $name:zh-CN: 显示应用按钮背景
    $description: When enabled, limits magnification so icons stay inside their background plates.
    $description:zh-CN: 开启后会限制放大幅度，避免图标超出底板。
  - SingleLine: true
    $name: Time-only clock
    $name:zh-CN: 时钟只显示时间
    $description: Turn off to restore the date.
    $description:zh-CN: 关闭后恢复日期。
  - GridIcon: true
    $name: Use four-square tray icon
    $name:zh-CN: 使用四格托盘图标
    $description: Turn off to restore the hidden-icons arrow.
    $description:zh-CN: 关闭后恢复隐藏图标箭头。
  $name: Task buttons and notification area
  $name:zh-CN: 任务按钮与通知区域
- DockGlass:
  - GlassAlpha: 34
    $name: Tint (%)
    $name:zh-CN: 底色浓度（%）
    $description: 0–85. Quick Settings uses at least 59% to keep text readable.
    $description:zh-CN: 0–85。快速设置面板最低使用 59%，保证文字可读。
  - Blur: 8
    $name: Blur radius
    $name:zh-CN: 模糊半径
    $description: 0–30. Higher values blur the background more.
    $description:zh-CN: 0–30。数值越大，背景越模糊。
  - Corner: 16
    $name: Corner radius
    $name:zh-CN: 圆角半径
    $description: 6–24 logical pixels.
    $description:zh-CN: 6–24 个逻辑像素。
  - Refraction: 72
    $name: Edge refraction
    $name:zh-CN: 边缘折射
    $description: 0–100. Setting it to 0 also disables dispersion.
    $description:zh-CN: 0–100。设为 0 同时关闭色散。
  - Dispersion: 35
    $name: Edge dispersion
    $name:zh-CN: 边缘色散
    $description: 0–100. Set to 0 to turn off dispersion without affecting refraction.
    $description:zh-CN: 0–100。设为 0 可单独关闭色散。
  $name: Dock and Quick Settings · Glass
  $name:zh-CN: Dock 与快速设置 · 玻璃
- StartGlass:
  - GlassAlpha: 75
    $name: Tint (%)
    $name:zh-CN: 底色浓度（%）
    $description: 45–85. A higher value can make light text easier to read.
    $description:zh-CN: 45–85。调高可让浅色文字更清楚。
  - Blur: 16
    $name: Blur radius
    $name:zh-CN: 模糊半径
    $description: 0–30. Higher values blur the background more.
    $description:zh-CN: 0–30。数值越大，背景越模糊。
  - Corner: 16
    $name: Corner radius
    $name:zh-CN: 圆角半径
    $description: 6–24 logical pixels.
    $description:zh-CN: 6–24 个逻辑像素。
  - Refraction: 10
    $name: Edge refraction
    $name:zh-CN: 边缘折射
    $description: 0–100. Setting it to 0 also disables dispersion.
    $description:zh-CN: 0–100。设为 0 同时关闭色散。
  - Dispersion: 35
    $name: Edge dispersion
    $name:zh-CN: 边缘色散
    $description: 0–100. Set to 0 to turn off dispersion without affecting refraction.
    $description:zh-CN: 0–100。设为 0 可单独关闭色散。
  $name: Start menu · Glass
  $name:zh-CN: 开始菜单 · 玻璃
- Advanced:
  - Diagnostics: false
    $name: Log taskbar layout
    $name:zh-CN: 记录任务栏布局
    $description: For debugging only. Briefly rescales one icon and records its dimensions.
    $description:zh-CN: 仅供调试。会短暂缩放一个图标并记录尺寸。
  $name: Advanced and diagnostics
  $name:zh-CN: 高级与诊断
- Material:
  - Preset: custom
    $name: Glass finish preset
    $name:zh-CN: 玻璃材质预设
    $description: Custom keeps the 0.5.x appearance. Clear, Balanced and Rich are opt-in Lume-inspired finishes and never replace your stored tint, blur, corner, refraction or dispersion.
    $description:zh-CN: 自定义保留 0.5.x 外观。通透、均衡、丰润是需主动选择的 Lume 风格收尾，不会替换已保存的底色、模糊、圆角、折射或色散数值。
    $options:
    - custom: Custom (0.5.x)
    - clear: Clear
    - balanced: Balanced
    - rich: Rich
  $name: Material finish
  $name:zh-CN: 材质收尾
*/
// ==/WindhawkModSettings==
#include <windows.h>
#include <shcore.h>
#include <commctrl.h>
#include <xamlom.h>

#include <atomic>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.UI.Xaml.h>

namespace prismMaterial {
// Generated by native/material.py; edit the pure policy, not this table.
struct Finish {
    float sheen, bevel, scrim;
    int pointerAlpha; float pointerSpread, pointerBase;
    int floorDock, floorQuick, floorStart;
};
struct PresetSpec { PCWSTR name; Finish finish; };
inline constexpr bool kFinishRuntimeEnabled = true;
inline constexpr PresetSpec kPresetSpecs[] = {
    {L"custom", {0, 0, 0, 39, 0.42f, 96, 0, 59, 45}},
    {L"clear", {0.04f, 0.12f, 0, 28, 0.34f, 84, 0, 59, 45}},
    {L"balanced", {0.08f, 0.22f, 0.04f, 48, 0.46f, 104, 24, 61, 48}},
    {L"rich", {0.12f, 0.3f, 0.08f, 63, 0.54f, 120, 30, 64, 52}},
};
// Runtime half of native/material.py. The preset/finish tables above are
// generated from the pure Python policy; this file only mirrors resolve().
enum class Role : uint8_t { Dock = 0, QuickSettings = 1, StartMain = 2, StartCompanion = 3, Preview = 4 };
enum class Preset : uint8_t { Custom = 0, Clear = 1, Balanced = 2, Rich = 3 };

struct Raw {
    int glassAlpha = 0, blur = 0, corner = 0, refraction = 0, dispersion = 0;
};
struct Recipe {
    Role role = Role::Dock;
    Preset preset = Preset::Custom;
    int alpha = 0, blur = 0, corner = 0, refraction = 0, dispersion = 0;
    bool chromatic = false;
    Finish finish{};
};
struct CurrentRecipe {
    Preset requested = Preset::Custom;
    Recipe recipe{};
};

inline int clampInt(int value, int lo, int hi) noexcept {
    return value < lo ? lo : value > hi ? hi : value;
}
inline PCWSTR PresetName(Preset preset) noexcept {
    const auto index = static_cast<size_t>(preset);
    return index < std::size(kPresetSpecs) ? kPresetSpecs[index].name : L"custom";
}
inline PCWSTR RoleName(Role role) noexcept {
    switch (role) {
        case Role::Dock: return L"dock";
        case Role::QuickSettings: return L"quickSettings";
        case Role::StartMain: return L"startMain";
        case Role::StartCompanion: return L"startCompanion";
        case Role::Preview: return L"preview";
    }
    return L"dock";
}
inline PCWSTR DiagnosticField(Role role) noexcept {
    switch (role) {
        case Role::Dock: return L"MaterialDock";
        case Role::QuickSettings: return L"MaterialQuickSettings";
        case Role::StartMain: return L"MaterialStartMain";
        case Role::StartCompanion: return L"MaterialStartCompanion";
        case Role::Preview: return L"MaterialPreview";
    }
    return L"MaterialDock";
}
inline Preset ParsePreset(PCWSTR raw) noexcept {
    if (!raw || !*raw) return Preset::Custom;
    for (size_t i = 0; i < std::size(kPresetSpecs); ++i) {
        if (_wcsicmp(raw, kPresetSpecs[i].name) == 0) return static_cast<Preset>(i);
    }
    // Old configurations have no key, and unknown values are never a reason
    // to change appearance. Both resolve to the 0.5.x custom finish.
    return Preset::Custom;
}
inline std::wstring ReadPresetName() {
    PCWSTR raw = Wh_GetStringSetting(L"Material.Preset");
    std::wstring value = raw ? raw : L"";
    if (raw) Wh_FreeStringSetting(raw);
    return value;
}
inline Preset ReadRequested() noexcept {
    try { return ParsePreset(ReadPresetName().c_str()); } catch (...) { return Preset::Custom; }
}
// The public opt-in switch is enabled only with the generated Lume finish
// runtime. Before that point non-custom names are accepted but stay inert.
inline Preset Effective(Preset requested) noexcept {
    return kFinishRuntimeEnabled ? requested : Preset::Custom;
}
inline Raw ReadRaw(Role role) noexcept {
    const bool start = role == Role::StartMain || role == Role::StartCompanion;
    Raw raw{};
    if (start) {
        raw.glassAlpha = Wh_GetIntSetting(L"StartGlass.GlassAlpha");
        raw.blur = Wh_GetIntSetting(L"StartGlass.Blur");
        raw.corner = Wh_GetIntSetting(L"StartGlass.Corner");
        raw.refraction = Wh_GetIntSetting(L"StartGlass.Refraction");
        raw.dispersion = Wh_GetIntSetting(L"StartGlass.Dispersion");
    } else {
        raw.glassAlpha = Wh_GetIntSetting(L"DockGlass.GlassAlpha");
        raw.blur = Wh_GetIntSetting(L"DockGlass.Blur");
        raw.corner = Wh_GetIntSetting(L"DockGlass.Corner");
        raw.refraction = Wh_GetIntSetting(L"DockGlass.Refraction");
        raw.dispersion = Wh_GetIntSetting(L"DockGlass.Dispersion");
    }
    return raw;
}
inline Recipe Resolve(Role role, Preset preset, Raw const& raw) noexcept {
    const Finish finish = kPresetSpecs[static_cast<size_t>(preset)].finish;
    Recipe r{};
    r.role = role;
    r.preset = preset;
    r.finish = finish;
    r.alpha = clampInt(raw.glassAlpha, 0, 85);
    if (role == Role::QuickSettings) {
        r.alpha = std::max(r.alpha, finish.floorQuick);
    } else if (role == Role::StartMain || role == Role::StartCompanion) {
        r.alpha = std::max(clampInt(raw.glassAlpha, 45, 85), finish.floorStart);
    } else {
        r.alpha = std::max(r.alpha, finish.floorDock);
    }
    r.blur = clampInt(raw.blur, 0, 30);
    r.corner = clampInt(raw.corner, 6, 24);
    r.refraction = clampInt(raw.refraction, 0, 100);
    const int dispersion = clampInt(raw.dispersion, 0, 100);
    // Refraction controls the lens path. Without it (or without a Start blur)
    // no chromatic separation can physically occur.
    r.chromatic = dispersion > 0 && r.refraction > 0;
    if (role == Role::StartMain || role == Role::StartCompanion) {
        r.chromatic = r.chromatic && r.blur > 0;
    }
    r.dispersion = r.chromatic ? dispersion : 0;
    return r;
}
inline CurrentRecipe ReadRecipe(Role role) noexcept {
    const Preset requested = ReadRequested();
    return CurrentRecipe{requested, Resolve(role, Effective(requested), ReadRaw(role))};
}
inline int TintPercent(Recipe const& recipe) noexcept;
inline void Report(Role role, CurrentRecipe const& current) noexcept {
    if (!Wh_GetIntSetting(L"Advanced.Diagnostics")) return;
    Wh_SetStringValue(L"MaterialRequested", PresetName(current.requested));
    Wh_SetStringValue(L"MaterialPreset", PresetName(current.recipe.preset));
    wchar_t text[300];
    const auto& r = current.recipe;
    swprintf_s(text, L"Role=%s Alpha=%d TintPercent=%d Blur=%d Corner=%d Refraction=%d Dispersion=%d Chromatic=%d PointerAlpha=%d PointerSpread=%.3f PointerBase=%.1f Sheen=%.3f Bevel=%.3f Scrim=%.3f",
        RoleName(role), r.alpha, TintPercent(r), r.blur, r.corner, r.refraction, r.dispersion,
        r.chromatic ? 1 : 0, r.finish.pointerAlpha, r.finish.pointerSpread,
        r.finish.pointerBase, r.finish.sheen, r.finish.bevel, r.finish.scrim);
    Wh_SetStringValue(DiagnosticField(role), text);
}
inline float PointerSpan(int width, Finish const& finish) noexcept {
    if (width <= 0) return 0.f;
    return std::min(finish.pointerSpread, finish.pointerBase / static_cast<float>(width));
}

// Custom uses the base colours. Other finishes adjust their opacity.
inline int TintPercent(Recipe const& recipe) noexcept {
    return std::min(100, recipe.alpha + static_cast<int>(recipe.finish.scrim * 100.f + .5f));
}
inline uint32_t FinishColor(uint32_t argb, Finish const& finish, bool lit) noexcept {
    const float gain = 1.f + finish.bevel * (lit ? 1.15f : .8f) + (lit ? finish.sheen * 1.5f : 0.f);
    const int alpha = static_cast<int>(((argb >> 24) & 0xFF) * gain + .5f);
    return (argb & 0xFFFFFFu) | (static_cast<uint32_t>(std::clamp(alpha, 0, 255)) << 24);
}
inline uint32_t SheenColor(uint32_t argb, Finish const& finish) noexcept {
    const int alpha = static_cast<int>((argb >> 24) & 0xFF) +
        static_cast<int>(finish.sheen * 255.f * 1.6f + .5f);
    return (argb & 0xFFFFFFu) | (static_cast<uint32_t>(std::clamp(alpha, 0, 255)) << 24);
}
inline std::wstring HexArgb(uint32_t argb) {
    wchar_t text[16];
    swprintf_s(text, L"#%08X", static_cast<unsigned>(argb));
    return text;
}
inline std::wstring GlassEdge(Recipe const& recipe, bool dock) {
    // Keep the long Dock edge uniform across changing widths and tray joins.
    struct Stop { uint32_t color; PCWSTR offset; bool lit; };
    static constexpr Stop rim[] = {
        {0x6CFFFFFFu, L"0", true}, {0x46FFFFFFu, L"0.18", true},
        {0x30F5F9FFu, L"0.56", false}, {0x24FFFFFFu, L"0.84", false},
        {0x36FFFFFFu, L"1", false},
    };
    static constexpr Stop panel[] = {
        {0xEDFFFFFFu, L"0", true}, {0x86FFFFFFu, L"0.105", true},
        {0x38DBF3FFu, L"0.52", false}, {0x6499B3CCu, L"0.8", false},
        {0xC7FFFFFFu, L"1", true},
    };
    std::wstring value = dock
        ? L"Rim=<LinearGradientBrush StartPoint=\"0,0\" EndPoint=\"0,1\">"
        : L"Edge=<LinearGradientBrush StartPoint=\"0,0\" EndPoint=\"0.08,1\">";
    for (const auto& stop : (dock ? rim : panel)) {
        value += L"<GradientStop Color=\"" + HexArgb(FinishColor(stop.color, recipe.finish, stop.lit)) +
            L"\" Offset=\"" + stop.offset + L"\"/>";
    }
    return value + L"</LinearGradientBrush>";
}
inline std::wstring HighlightFill(Recipe const& recipe) {
    wchar_t center[16];
    swprintf_s(center, L"#%02XF5FDFF", static_cast<unsigned>(recipe.finish.pointerAlpha));
    return std::wstring(L"Fill:=<LinearGradientBrush Opacity=\"0.65\" StartPoint=\"-2,0\" EndPoint=\"-1,0\">"
        L"<GradientStop Color=\"#00CEEEFF\" Offset=\"0\"/>")
        + L"<GradientStop Color=\"" + center + L"\" Offset=\".5\"/>"
        + L"<GradientStop Color=\"#00CEEEFF\" Offset=\"1\"/></LinearGradientBrush>";
}

}  // namespace prismMaterial
// One grouped Windhawk setting set shared by all three hosts. Each process
// snapshots only the values that can change its own work.
namespace prismConfig {
enum class Host { Explorer, ShellHost, StartMenu };
inline Host host = Host::Explorer;
inline std::atomic<bool> dockActive{false};

inline int Read(PCWSTR key) { return Wh_GetIntSetting(key); }

struct ExplorerScene {
    int dock, quickSettings;
    int animation, magnify, radius;
    int appBackground, singleLine, gridIcon;
    int glassAlpha, blur, corner, refraction, dispersion;
    int material;
    int diagnostics, measureOnly;
    bool operator==(ExplorerScene const&) const = default;
};

struct ShellScene {
    int quickSettings, dock;
    int glassAlpha, blur, corner, refraction, dispersion;
    int material;
    int diagnostics, measureOnly;
    bool operator==(ShellScene const&) const = default;
};

struct StartScene {
    int startMenu;
    int glassAlpha, blur, corner, refraction, dispersion;
    int material;
    int baseline;
    bool operator==(StartScene const&) const = default;
};

inline ExplorerScene explorerScene{};
inline ShellScene shellScene{};
inline StartScene startScene{};

inline ExplorerScene ReadExplorerScene() {
    ExplorerScene s{};
    s.dock = Read(L"Dock");
    s.quickSettings = Read(L"QuickSettings");
    s.animation = Read(L"Motion.Animation");
    s.magnify = Read(L"Motion.Magnify");
    s.radius = Read(L"Motion.Radius");
    s.appBackground = Read(L"Layout.AppBackground");
    s.singleLine = Read(L"Layout.SingleLine");
    s.gridIcon = Read(L"Layout.GridIcon");
    s.glassAlpha = Read(L"DockGlass.GlassAlpha");
    s.blur = Read(L"DockGlass.Blur");
    s.corner = Read(L"DockGlass.Corner");
    s.refraction = Read(L"DockGlass.Refraction");
    s.dispersion = Read(L"DockGlass.Dispersion");
    s.material = static_cast<int>(prismMaterial::ReadRequested());
    s.diagnostics = Read(L"Advanced.Diagnostics");
    s.measureOnly = Read(L"MeasureOnly");
    return s;
}

inline ShellScene ReadShellScene() {
    ShellScene s{};
    s.quickSettings = Read(L"QuickSettings");
    s.dock = Read(L"Dock");
    s.glassAlpha = Read(L"DockGlass.GlassAlpha");
    s.blur = Read(L"DockGlass.Blur");
    s.corner = Read(L"DockGlass.Corner");
    s.refraction = Read(L"DockGlass.Refraction");
    s.dispersion = Read(L"DockGlass.Dispersion");
    s.material = static_cast<int>(prismMaterial::ReadRequested());
    s.diagnostics = Read(L"Advanced.Diagnostics");
    s.measureOnly = Read(L"MeasureOnly");
    return s;
}

inline StartScene ReadStartScene() {
    StartScene s{};
    s.startMenu = Read(L"StartMenu");
    s.glassAlpha = Read(L"StartGlass.GlassAlpha");
    s.blur = Read(L"StartGlass.Blur");
    s.corner = Read(L"StartGlass.Corner");
    s.refraction = Read(L"StartGlass.Refraction");
    s.dispersion = Read(L"StartGlass.Dispersion");
    s.material = static_cast<int>(prismMaterial::ReadRequested());
    s.baseline = Read(L"Baseline");
    return s;
}
}  // namespace prismConfig

namespace prismStart {
void onWindowCreated(HWND h, PCWSTR cls);
}

#include <algorithm>
#include <cstdint>
#include <memory>
#include <unordered_map>

void InitializeForCurrentThread();
void InitializeSettingsAndTap();

namespace quickSettings {

constexpr wchar_t anchorProperty[] = L"PrismDock.QuickSettings.Anchor.v1";
constexpr wchar_t baselineProperty[] = L"PrismDock.QuickSettings.NativeX.v2";
constexpr wchar_t windowClass[] = L"ControlCenterWindow";
bool shellHost = false;
std::atomic<bool> enabled{false};
std::atomic<bool> anchored{false};

bool Enabled() noexcept {
    return enabled.load(std::memory_order_relaxed);
}

bool Positioned() noexcept {
    return Enabled() && anchored.load(std::memory_order_relaxed);
}

void LoadSettings() noexcept {
    enabled = Wh_GetIntSetting(L"QuickSettings") != 0 &&
              Wh_GetIntSetting(L"MeasureOnly") == 0;
    anchored = Wh_GetIntSetting(L"Dock") != 0;
}

bool HasClass(HWND window, PCWSTR expected) noexcept {
    wchar_t name[64];
    return GetClassNameW(window, name, ARRAYSIZE(name)) &&
           wcscmp(name, expected) == 0;
}

bool IsPanel(HWND window) noexcept {
    DWORD pid = 0;
    return GetWindowThreadProcessId(window, &pid) &&
           pid == GetCurrentProcessId() && HasClass(window, windowClass);
}

// Keep the anchor in taskbar client pixels so it stays valid during auto-hide
// animations. Explorer publishes it on its own window, per monitor.
UINT AnchorChangedMessage() noexcept {
    static const UINT message =
        RegisterWindowMessageW(L"PrismDock.QuickSettings.AnchorChanged.v1");
    return message;
}

void ClearAnchor(HWND taskbar) noexcept {
    if (RemovePropW(taskbar, anchorProperty)) {
        PostMessageW(HWND_BROADCAST, AnchorChangedMessage(), 0, 0);
        if (Wh_GetIntSetting(L"Advanced.Diagnostics")) {
            Wh_SetStringValue(L"QuickSettingsAnchor", L"Removed");
        }
    }
}

void PublishAnchor(HWND taskbar, POINT clientPoint) noexcept {
    if (clientPoint.x < 0 || clientPoint.y < 0 ||
        clientPoint.x > UINT16_MAX || clientPoint.y > UINT16_MAX) {
        ClearAnchor(taskbar);
        return;
    }
    ULONG_PTR packed = 1 + static_cast<ULONG_PTR>(
        static_cast<DWORD>(MAKELONG(clientPoint.x, clientPoint.y)));
    auto value = reinterpret_cast<HANDLE>(packed);
    if (GetPropW(taskbar, anchorProperty) != value) {
        if (!SetPropW(taskbar, anchorProperty, value)) {
            return;
        }
        PostMessageW(HWND_BROADCAST, AnchorChangedMessage(), 0, 0);
        if (Wh_GetIntSetting(L"Advanced.Diagnostics")) {
            wchar_t detail[64];
            swprintf_s(detail, L"Client=%ld,%ld", clientPoint.x, clientPoint.y);
            Wh_SetStringValue(L"QuickSettingsAnchor", detail);
        }
    }
}

struct Anchor {
    HMONITOR monitor;
    MONITORINFO info;
    POINT point{};
    bool found = false;
};

BOOL CALLBACK FindAnchor(HWND taskbar, LPARAM parameter) noexcept {
    auto& anchor = *reinterpret_cast<Anchor*>(parameter);
    if ((!HasClass(taskbar, L"Shell_TrayWnd") &&
         !HasClass(taskbar, L"Shell_SecondaryTrayWnd")) ||
        MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST) != anchor.monitor) {
        return TRUE;
    }

    auto value = reinterpret_cast<ULONG_PTR>(GetPropW(taskbar, anchorProperty));
    RECT bounds{};
    if (!value || !GetWindowRect(taskbar, &bounds)) {
        return TRUE;
    }
    const LONG height = bounds.bottom - bounds.top;
    const RECT& monitor = anchor.info.rcMonitor;
    if (height <= 0 || bounds.right - bounds.left <= height ||
        bounds.bottom < monitor.bottom - height / 2) {
        return TRUE;
    }

    POINT point{LOWORD(value - 1), HIWORD(value - 1)};
    if (!ClientToScreen(taskbar, &point) ||
        point.x < monitor.left || point.x >= monitor.right) {
        return TRUE;
    }
    point.y -= std::max(0L, bounds.bottom - monitor.bottom);
    anchor.point = point;
    anchor.found = true;
    return FALSE;
}

struct PanelPosition {
    LONG nativeX = 0;
    bool baselineKnown = false;
    bool moved = false;
    bool positioning = false;
};
thread_local std::unordered_map<HWND, PanelPosition> panels;
decltype(&SetWindowPos) setWindowPosOriginal = nullptr;

HANDLE EncodeBaseline(LONG x) noexcept {
    return reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(
        static_cast<LONG_PTR>(x) + 0x80000000LL));
}
bool ReadBaseline(HWND window, LONG& x) noexcept {
    const auto value = reinterpret_cast<LONG_PTR>(GetPropW(window, baselineProperty));
    if (!value) return false;
    x = static_cast<LONG>(value - 0x80000000LL);
    return true;
}
void RememberBaseline(HWND window, PanelPosition& state, LONG x) noexcept {
    state.nativeX = x;
    state.baselineKnown = true;
    SetPropW(window, baselineProperty, EncodeBaseline(x));
}

void RecordPositionStatus(PCWSTR status) noexcept {
    if (Wh_GetIntSetting(L"Advanced.Diagnostics")) {
        Wh_SetStringValue(L"QuickSettingsPositionStatus", status);
    }
}

bool AdjustPosition(HWND window, WINDOWPOS& pos, PanelPosition& state) noexcept {
    if (!Positioned()) {
        return false;
    }
    if ((pos.flags & SWP_HIDEWINDOW) ||
        ((pos.flags & (SWP_NOMOVE | SWP_NOSIZE)) ==
             (SWP_NOMOVE | SWP_NOSIZE) && !(pos.flags & SWP_SHOWWINDOW))) {
        return false;
    }
    RECT current{};
    if (!GetWindowRect(window, &current)) {
        return false;
    }
    const POINT requested = (pos.flags & SWP_NOMOVE)
        ? POINT{state.moved ? state.nativeX : current.left, current.top}
        : POINT{pos.x, pos.y};
    const int width = (pos.flags & SWP_NOSIZE)
        ? current.right - current.left : pos.cx;
    const int height = (pos.flags & SWP_NOSIZE)
        ? current.bottom - current.top : pos.cy;
    if (width <= 0 || height <= 0) {
        return false;
    }
    const bool inferredFromCurrent = (pos.flags & SWP_NOMOVE) != 0;
    if (!state.baselineKnown) {
        // The first real placement before we moved anything is the native
        // baseline. A module reload restores this value from the window.
        RememberBaseline(window, state, requested.x);
    } else if (!inferredFromCurrent && !state.positioning &&
               requested.x != state.nativeX) {
        // A fresh explicit shell placement supersedes an older baseline.
        // SWP_NOMOVE callbacks only mirror our current position and must not
        // turn an already moved panel into its own "native" value.
        RememberBaseline(window, state, requested.x);
    }

    const RECT native{requested.x, requested.y, requested.x + width,
                      requested.y + height};
    Anchor anchor{MonitorFromRect(&native, MONITOR_DEFAULTTONULL),
                  {sizeof(MONITORINFO)}};
    if (!anchor.monitor || !GetMonitorInfoW(anchor.monitor, &anchor.info)) {
        RecordPositionStatus(L"No monitor for native bounds");
        return false;
    }
    EnumWindows(FindAnchor, reinterpret_cast<LPARAM>(&anchor));
    if (!anchor.found) {
        RecordPositionStatus(L"No taskbar anchor on panel monitor");
        return false;
    }

    const int gap = MulDiv(8, GetDpiForWindow(window), 96);
    const RECT& work = anchor.info.rcWork;
    const LONG left = work.left + gap;
    const LONG right = work.right - width - gap;
    if (left > right) {
        RecordPositionStatus(L"Panel wider than monitor work area");
        return false;
    }

    pos.x = std::clamp(anchor.point.x - width / 2, left, right);
    // The native host is nearly monitor-height. Its XAML panel is bottom
    // aligned inside it. Keep the shell's vertical placement and animation.
    pos.y = requested.y;
    pos.flags &= ~SWP_NOMOVE;

    if (Wh_GetIntSetting(L"Advanced.Diagnostics")) {
        wchar_t detail[192];
        swprintf_s(detail, L"Anchor=%ld,%ld Native=%ld,%ld Panel=%d,%d Size=%d,%d",
                   anchor.point.x, anchor.point.y, requested.x, requested.y,
                   pos.x, pos.y, width, height);
        Wh_SetStringValue(L"QuickSettingsPosition", detail);
    }
    RecordPositionStatus(L"Anchored");
    return true;
}

// SetWindowPos can synchronously reenter the subclass or destroy the panel.
bool FinishPosition(HWND window, LONG targetX, BOOL success, bool anchored) noexcept {
    RECT actual{};
    const bool verified = success && GetWindowRect(window, &actual) &&
        std::abs(actual.left - targetX) <= 1;
    if (auto entry = panels.find(window); entry != panels.end()) {
        entry->second.positioning = false;
        if (verified) entry->second.moved = anchored;
        else if (success) entry->second.moved = true;
    }
    return verified;
}

BOOL WINAPI SetWindowPosHook(HWND window, HWND after, int x, int y, int cx,
                             int cy, UINT flags) {
    WINDOWPOS pos{window, after, x, y, cx, cy, flags};
    auto state = panels.find(window);
    if (state != panels.end() && !state->second.positioning) {
        const bool skipped = (pos.flags & SWP_HIDEWINDOW) ||
            (((pos.flags & (SWP_NOMOVE | SWP_NOSIZE)) ==
                  (SWP_NOMOVE | SWP_NOSIZE)) &&
             !(pos.flags & SWP_SHOWWINDOW));
        if (!skipped) {
            const bool adjusted = Positioned() &&
                AdjustPosition(window, pos, state->second);
            if (!adjusted && state->second.moved) {
                // The anchor is gone or this call failed. Do not leave an
                // already moved panel pinned to an obsolete anchor.
                if (pos.flags & SWP_NOMOVE) {
                    // Neither coordinate supplied with SWP_NOMOVE is valid.
                    // Keep the native vertical animation and retry on failure.
                    RECT current{};
                    if (GetWindowRect(window, &current)) {
                        pos.x = state->second.nativeX;
                        pos.y = current.top;
                        pos.flags &= ~SWP_NOMOVE;
                    }
                }
            }
            if ((adjusted || state->second.moved) && !(pos.flags & SWP_NOMOVE)) {
                state->second.positioning = true;
                const BOOL result = setWindowPosOriginal(window, after, pos.x, pos.y, cx, cy, pos.flags);
                FinishPosition(window, pos.x, result, adjusted);
                return result;
            }
        }
    }
    return setWindowPosOriginal(window, after, pos.x, pos.y, cx, cy, pos.flags);
}

bool RestoreNativePosition(HWND window, PanelPosition& state) noexcept {
    if (!state.moved) {
        return true;
    }
    if (!state.baselineKnown) {
        RecordPositionStatus(L"RestoreFailed: missing native baseline");
        return false;
    }
    const LONG nativeX = state.nativeX;
    RECT before{};
    if (!GetWindowRect(window, &before)) {
        RecordPositionStatus(L"RestoreNativeFailed");
        return false;
    }
    state.positioning = true;
    const BOOL restored = SetWindowPos(window, nullptr, nativeX, before.top, 0, 0,
                                       SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    const bool verified = FinishPosition(window, nativeX, restored, false);
    RecordPositionStatus(verified ? L"RestoredNativeVerified" : L"RestoreNativeFailed");
    return verified;
}

void PositionVisiblePanel(HWND window, PanelPosition& state) noexcept {
    if (!IsWindowVisible(window) || state.positioning) {
        return;
    }
    if (!Positioned()) {
        RestoreNativePosition(window, state);
        return;
    }
    RECT current{};
    if (!GetWindowRect(window, &current)) {
        return;
    }
    // Some show/size paths land here without a user32 SetWindowPos call from
    // ShellHost. Use the same geometry and leave activation and Z order alone.
    WINDOWPOS pos{window, nullptr, 0, 0, 0, 0,
                  SWP_SHOWWINDOW | SWP_NOMOVE | SWP_NOSIZE |
                  SWP_NOZORDER | SWP_NOACTIVATE};
    if (!AdjustPosition(window, pos, state)) {
        RestoreNativePosition(window, state);
        return;
    }
    if (pos.x == current.left && pos.y == current.top) {
        state.moved = current.left != state.nativeX;
        return;
    }
    state.positioning = true;
    const BOOL result = SetWindowPos(window, nullptr, pos.x, pos.y, 0, 0,
                                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    FinishPosition(window, pos.x, result, true);
}

UINT InitializeMessage() noexcept {
    static const UINT message = RegisterWindowMessageW(
        L"PrismDock.QuickSettings.Initialize");
    return message;
}

LRESULT CALLBACK PanelSubclass(HWND window, UINT message, WPARAM wParam,
                               LPARAM lParam, UINT_PTR id, DWORD_PTR) {
    if (message == WM_NCDESTROY) {
        RemoveWindowSubclass(window, PanelSubclass, id);
        panels.erase(window);
    } else if (message == AnchorChangedMessage()) {
        if (Enabled()) {
            if (auto state = panels.find(window); state != panels.end()) {
                PositionVisiblePanel(window, state->second);
            }
        }
        return 0;
    } else if (Enabled()) {
        if (message == InitializeMessage()) {
            if (Wh_GetIntSetting(L"Advanced.Diagnostics")) {
                Wh_SetIntValue(L"QuickSettingsInitialized", 1);
            }
            InitializeForCurrentThread();
            InitializeSettingsAndTap();
            return 0;
        }
        if (message == WM_WINDOWPOSCHANGED || message == WM_SHOWWINDOW) {
            const LRESULT result = DefSubclassProc(window, message, wParam, lParam);
            if (auto state = panels.find(window); state != panels.end()) {
                PositionVisiblePanel(window, state->second);
            }
            return result;
        }
    }
    return DefSubclassProc(window, message, wParam, lParam);
}

bool Attach(HWND window, bool deferXaml) {
    auto [state, added] = panels.try_emplace(window);
    LONG remembered = 0;
    if (added && ReadBaseline(window, remembered)) {
        state->second.nativeX = remembered;
        state->second.baselineKnown = true;
    }
    if (added && !SetWindowSubclass(window, PanelSubclass, 0, 0)) {
        panels.erase(state);
        return false;
    }
    if (Wh_GetIntSetting(L"Advanced.Diagnostics")) {
        Wh_SetIntValue(L"QuickSettingsAttached", added ? 1 : 2);
    }
    if (deferXaml) {
        // XAML for a new ControlCenterWindow isn't ready during CreateWindow.
        PostMessageW(window, InitializeMessage(), 0, 0);
    } else {
        InitializeForCurrentThread();
        if (auto entry = panels.find(window); entry != panels.end()) {
            PositionVisiblePanel(window, entry->second);
        }
    }
    return true;
}

void Detach(HWND window) noexcept {
    auto state = panels.find(window);
    if (state == panels.end() ||
        !RemoveWindowSubclass(window, PanelSubclass, 0)) {
        return;
    }
    RestoreNativePosition(window, state->second);
    panels.erase(window);
    if (Wh_GetIntSetting(L"Advanced.Diagnostics")) {
        Wh_SetIntValue(L"QuickSettingsAttached", 0);
        Wh_SetIntValue(L"QuickSettingsInitialized", 0);
    }
}

void RestoreNativePositions() noexcept {
    std::vector<HWND> windows;
    windows.reserve(panels.size());
    for (auto const& [window, state] : panels) {
        if (state.moved) {
            windows.push_back(window);
        }
    }
    for (HWND window : windows) {
        if (auto state = panels.find(window); state != panels.end()) {
            RestoreNativePosition(window, state->second);
        }
    }
}

void RefreshPositions() noexcept {
    std::vector<HWND> windows;
    windows.reserve(panels.size());
    for (auto const& [window, state] : panels) {
        windows.push_back(window);
    }
    for (HWND window : windows) {
        if (auto state = panels.find(window); state != panels.end()) {
            PositionVisiblePanel(window, state->second);
        }
    }
}

}  // namespace quickSettings


struct ThemeTargetStyles {
    PCWSTR target;
    std::vector<PCWSTR> styles;
};

struct Theme {
    std::vector<ThemeTargetStyles> targetStyles;
    std::vector<PCWSTR> styleConstants;
    std::vector<PCWSTR> themeResourceVariables;
};


// clang-format on

std::atomic<bool> g_initialized;
thread_local bool g_initializedForThread;


// An InstanceHandle is the address of an interface on the element, so it names
// an element only for as long as that element lives: an element allocated over
// a destroyed one is reported under the same handle. Everything the mod records
// is therefore keyed by an id minted per reported element, which is never
// reused, rather than by the handle itself.
enum class ElementId : uint64_t { None = 0 };

ElementId GetOrCreateElementId(
    InstanceHandle handle,
    winrt::Windows::Foundation::IInspectable const& element);
ElementId FindElementId(InstanceHandle handle);
void ForgetElementId(InstanceHandle handle);

void ApplyCustomizations(ElementId elementId,
                         winrt::Windows::UI::Xaml::FrameworkElement element,
                         PCWSTR fallbackClassName);
void CleanupCustomizations(ElementId elementId);
void QueueDiagnosticsRelease(InstanceHandle handle);

void HandleClickThroughIslandRoot(
    winrt::Windows::Foundation::IInspectable const& inspectable);

HMODULE GetCurrentModuleHandle() {
    HMODULE module;
    if (!GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           L"", &module)) {
        return nullptr;
    }

    return module;
}

// The XAML composition diagnostics rebuild a process-wide visual tree walker
// without any locking whenever a DirectComposition visual is added, so any UI
// thread which adds one corrupts the heap while another thread is in the same
// code. Only element mutations are needed here, and those are reported by an
// unrelated code path, so the composition diagnostics are kept from being
// created at all: XamlDiagnostics::CreateCompVisualDiag skips them when the
// HKLM\Software\Microsoft\XAML\Debug\DisableCompositionDiag value is 1.
// Windows.UI.Xaml.dll reads and caches the value once, from within
// AdviseVisualTreeChange, so answering that single read is enough.
thread_local bool g_reportCompositionDiagAsDisabled;

////////////////////////////////////////////////////////////////////////////////
// clang-format off

#pragma region winrt_hpp

#include <Unknwn.h>
#include <weakreference.h>
#include <winrt/base.h>

// forward declare namespaces we alias
namespace winrt {
    namespace Windows {
        namespace Foundation {}
        namespace UI::Xaml {}
    }
}

// alias some long namespaces for convenience
namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;

// A weak reference for the object, or an empty one when the object is null or
// doesn't support weak references: cppwinrt's make_weak dereferences a null
// pointer for an object without that support instead of reporting it. Throws,
// as make_weak does, when the object supports weak references but one can't be
// made.
winrt::weak_ref<wf::IInspectable> TryMakeWeak(wf::IInspectable const& object)
{
    if (!object.try_as<::IWeakReferenceSource>())
    {
        return nullptr;
    }

    return winrt::make_weak(object);
}

#pragma endregion  // winrt_hpp

#pragma region visualtreewatcher_hpp

#include <winrt/Windows.UI.Xaml.h>

// XamlDiagnostics implements this interface too, and xamlom.h does not declare
// it. UnregisterInstance closes the runtime object cached for a handle, the
// only reference the diagnostics keep to an element once it was reported.
static constexpr GUID IID_IXamlDiagnosticsTestHooks =
    {0x735941a2, 0x3ee3, 0x495a, {0x8d, 0xa9, 0x97, 0x26, 0x27, 0x00, 0x30, 0x75}};

struct IXamlDiagnosticsTestHooks : IUnknown
{
    virtual HRESULT STDMETHODCALLTYPE UnregisterInstance(InstanceHandle handle) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryGetDispatcherQueueForObject(InstanceHandle handle, void** dispatcherQueue) = 0;
};

// The handle a mutation callback would report for an element, for elements
// which were reached some other way, e.g. by walking the visual tree. Derived
// the way the diagnostics derive it, by querying IInspectable and taking the
// pointer, and not through GetHandleFromIInspectable: that one creates the
// runtime object when none is cached, so asking it about an element whose
// reference was released would take a new reference and pin it again.
InstanceHandle HandleFromInspectable(wf::IInspectable const& instance)
{
    winrt::com_ptr<::IInspectable> inspectable;
    winrt::check_hresult(reinterpret_cast<::IUnknown*>(winrt::get_abi(instance))->QueryInterface(winrt::guid_of<wf::IInspectable>(), inspectable.put_void()));
    return reinterpret_cast<InstanceHandle>(inspectable.get());
}

class VisualTreeWatcher : public winrt::implements<VisualTreeWatcher, IVisualTreeServiceCallback2, winrt::non_agile>
{
public:
    VisualTreeWatcher(winrt::com_ptr<IUnknown> site);

    VisualTreeWatcher(const VisualTreeWatcher&) = delete;
    VisualTreeWatcher& operator=(const VisualTreeWatcher&) = delete;

    VisualTreeWatcher(VisualTreeWatcher&&) = delete;
    VisualTreeWatcher& operator=(VisualTreeWatcher&&) = delete;

    ~VisualTreeWatcher();

    HRESULT Start();
    void WaitForActivation();
    void Retire() { m_retired = true; }
    void UnadviseVisualTreeChange();

    void ReleaseDiagnosticsReference(InstanceHandle handle);

    bool TakeDiagnosticsReference(wf::IInspectable const& element);

    std::vector<DWORD> GetCallbackThreadIds();

private:
    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation relation, VisualElement element, VisualMutationType mutationType) override;
    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle element, VisualElementState elementState, LPCWSTR context) noexcept override;

    void RecordCallbackThread();
    void Advise() noexcept;
    void ConfirmTaskbar(wux::FrameworkElement const& element) noexcept;
    winrt::handle m_worker;
    std::atomic<bool> m_retired{false};
    std::atomic<bool> m_needsUnadvise{false};
    std::atomic<bool> m_checkTaskbar{false};

    wf::IInspectable FromHandle(InstanceHandle handle)
    {
        wf::IInspectable obj;
        winrt::check_hresult(m_XamlDiagnostics->GetIInspectableFromHandle(handle, reinterpret_cast<::IInspectable**>(winrt::put_abi(obj))));
        return obj;
    }

    winrt::com_ptr<IXamlDiagnostics> m_XamlDiagnostics = nullptr;
    winrt::com_ptr<IXamlDiagnosticsTestHooks> m_XamlDiagnosticsTestHooks = nullptr;

    winrt::slim_mutex m_callbackThreadIdsLock;
    std::vector<DWORD> m_callbackThreadIds;
};

#pragma endregion  // visualtreewatcher_hpp

#pragma region visualtreewatcher_cpp

VisualTreeWatcher::VisualTreeWatcher(winrt::com_ptr<IUnknown> site) :
    m_XamlDiagnostics(site.as<IXamlDiagnostics>())
{
    Wh_Log(L"Constructing VisualTreeWatcher");

    HRESULT hr = m_XamlDiagnostics->QueryInterface(IID_IXamlDiagnosticsTestHooks, m_XamlDiagnosticsTestHooks.put_void());
    if (FAILED(hr)) {
        Wh_Log(L"IXamlDiagnosticsTestHooks is unavailable, elements will be leaked: %08X", hr);
    }
}

VisualTreeWatcher::~VisualTreeWatcher()
{
    Wh_Log(L"Destructing VisualTreeWatcher");
}

void VisualTreeWatcher::UnadviseVisualTreeChange()
{
    if (!m_needsUnadvise.exchange(false)) return;
    Wh_Log(L"UnadviseVisualTreeChange VisualTreeWatcher");
    HRESULT hr = m_XamlDiagnostics.as<IVisualTreeService3>()->UnadviseVisualTreeChange(this);
    if (FAILED(hr)) {
        Wh_Log(L"UnadviseVisualTreeChange failed with error %08X", hr);
    }
}

void VisualTreeWatcher::ReleaseDiagnosticsReference(InstanceHandle handle)
{
    if (!m_XamlDiagnosticsTestHooks) {
        return;
    }

    HRESULT hr = m_XamlDiagnosticsTestHooks->UnregisterInstance(handle);
    if (FAILED(hr)) {
        Wh_Log(L"UnregisterInstance failed with error %08X", hr);
    }
}

// GetHandleFromIInspectable creates the runtime object of an element which has
// none cached, and that object holds the element until its removal is reported.
bool VisualTreeWatcher::TakeDiagnosticsReference(wf::IInspectable const& element)
{
    InstanceHandle handle;
    HRESULT hr = m_XamlDiagnostics->GetHandleFromIInspectable(reinterpret_cast<::IInspectable*>(winrt::get_abi(element)), &handle);
    if (FAILED(hr)) {
        Wh_Log(L"GetHandleFromIInspectable failed with error %08X", hr);
        return false;
    }

    return true;
}

std::vector<DWORD> VisualTreeWatcher::GetCallbackThreadIds()
{
    winrt::slim_lock_guard lock(m_callbackThreadIdsLock);
    return m_callbackThreadIds;
}

void VisualTreeWatcher::RecordCallbackThread()
{
    DWORD threadId = GetCurrentThreadId();

    winrt::slim_lock_guard lock(m_callbackThreadIdsLock);
    if (std::find(m_callbackThreadIds.begin(), m_callbackThreadIds.end(), threadId) == m_callbackThreadIds.end()) {
        m_callbackThreadIds.push_back(threadId);
    }
}

HRESULT VisualTreeWatcher::OnVisualTreeChange(ParentChildRelation relation, VisualElement element, VisualMutationType mutationType) try
{
    if (m_retired.load()) return S_OK;
    const bool checkTaskbar = m_checkTaskbar.load();
    RecordCallbackThread();

    Wh_Log(L"========================================");

    switch (mutationType)
    {
    case Add:
        Wh_Log(L"Mutation type: Add %llu", element.Handle);
        break;

    case Remove:
        Wh_Log(L"Mutation type: Remove %llu", element.Handle);
        break;

    default:
        Wh_Log(L"Mutation type: %d %llu", static_cast<int>(mutationType), element.Handle);
        break;
    }

    Wh_Log(L"Element type: %s", element.Type);

    if (!g_initializedForThread)
    {
        Wh_Log(L"Not initialized for thread %u", GetCurrentThreadId());
        return S_OK;
    }

    // Caught here rather than by the handler below, so that the bookkeeping
    // which hands the element's reference back still runs when the styling work
    // throws. Otherwise a single failed element would be held for good.
    try
    {
        if (mutationType == Add)
        {
            const auto inspectable = FromHandle(element.Handle);
            auto elementId = GetOrCreateElementId(element.Handle, inspectable);
            auto frameworkElement = inspectable.try_as<wux::FrameworkElement>();
            if (frameworkElement)
            {
                Wh_Log(L"FrameworkElement name: %s", frameworkElement.Name().c_str());
                if (elementId == ElementId::None)
                {
                    Wh_Log(L"Skipping element which can't be given an id");
                }
                else
                {
                    ApplyCustomizations(elementId, frameworkElement, element.Type);
                    if (checkTaskbar) ConfirmTaskbar(frameworkElement);
                }
            }
            else
            {
                Wh_Log(L"Skipping non-FrameworkElement");
                HandleClickThroughIslandRoot(inspectable);
            }
        }
        else if (mutationType == Remove)
        {
            CleanupCustomizations(FindElementId(element.Handle));
        }
    }
    catch (...)
    {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }

    if (mutationType == Add)
    {
        QueueDiagnosticsRelease(element.Handle);
        QueueDiagnosticsRelease(relation.Parent);
    }
    else if (mutationType == Remove)
    {
        // Queued rather than released outright: this report arrives from inside
        // the Leave walk which is still visiting the subtree being removed.
        QueueDiagnosticsRelease(element.Handle);
        ForgetElementId(element.Handle);
    }

    return S_OK;
}
catch (...)
{
    HRESULT hr = winrt::to_hresult();
    Wh_Log(L"Error %08X", hr);

    // Returning an error prevents (some?) further messages, always return
    // success.
    // return hr;
    return S_OK;
}

HRESULT VisualTreeWatcher::OnElementStateChanged(InstanceHandle, VisualElementState, LPCWSTR) noexcept
{
    return S_OK;
}

#pragma endregion  // visualtreewatcher_cpp

#pragma region tap_hpp

#include <ocidl.h>

// Read by the UI threads while the thread which injects or uninitializes the TAP
// replaces it.
[[clang::no_destroy]] winrt::com_ptr<VisualTreeWatcher> g_visualTreeWatcher;
SRWLOCK g_visualTreeWatcherLock = SRWLOCK_INIT;

// {C85D8CC7-5463-40E8-A432-F5916B6427E5}
static constexpr CLSID CLSID_WindhawkTAP = { 0xc85d8cc7, 0x5463, 0x40e8, { 0xa4, 0x32, 0xf5, 0x91, 0x6b, 0x64, 0x27, 0xe5 } };

class WindhawkTAP : public winrt::implements<WindhawkTAP, IObjectWithSite, winrt::non_agile>
{
public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown *pUnkSite) override;
    HRESULT STDMETHODCALLTYPE GetSite(REFIID riid, void **ppvSite) noexcept override;

private:
    winrt::com_ptr<IUnknown> site;
};

#pragma endregion  // tap_hpp

#pragma region tap_cpp

winrt::com_ptr<VisualTreeWatcher> GetVisualTreeWatcher()
{
    AcquireSRWLockShared(&g_visualTreeWatcherLock);
    auto watcher = g_visualTreeWatcher;
    ReleaseSRWLockShared(&g_visualTreeWatcherLock);
    return watcher;
}

// Hands the previous watcher back to be unadvised and released outside the
// lock: both can wait on the UI threads, which take it.
winrt::com_ptr<VisualTreeWatcher> ExchangeVisualTreeWatcher(winrt::com_ptr<VisualTreeWatcher> watcher)
{
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    if (g_visualTreeWatcher) g_visualTreeWatcher->Retire();
    std::swap(g_visualTreeWatcher, watcher);
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
    return watcher;
}

HRESULT WindhawkTAP::SetSite(IUnknown *pUnkSite) try
{
    // Only ever 1 VTW at once.
    if (auto previous = ExchangeVisualTreeWatcher(nullptr))
    {
        previous->UnadviseVisualTreeChange();
    }

    site.copy_from(pUnkSite);

    if (site)
    {
        // Decrease refcount increased by InitializeXamlDiagnosticsEx.
        FreeLibrary(GetCurrentModuleHandle());

        auto watcher = winrt::make_self<VisualTreeWatcher>(site);
        ExchangeVisualTreeWatcher(watcher);
        return watcher->Start();
    }

    return S_OK;
}
catch (...)
{
    HRESULT hr = winrt::to_hresult();
    Wh_Log(L"Error %08X", hr);
    return hr;
}

HRESULT WindhawkTAP::GetSite(REFIID riid, void **ppvSite) noexcept
{
    return site.as(riid, ppvSite);
}

#pragma endregion  // tap_cpp

#pragma region simplefactory_hpp

#include <Unknwn.h>

template<class T>
struct SimpleFactory : winrt::implements<SimpleFactory<T>, IClassFactory, winrt::non_agile>
{
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* pUnkOuter, REFIID riid, void** ppvObject) override try
    {
        if (!pUnkOuter)
        {
            *ppvObject = nullptr;
            return winrt::make<T>().as(riid, ppvObject);
        }
        else
        {
            return CLASS_E_NOAGGREGATION;
        }
    }
    catch (...)
    {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
        return hr;
    }

    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override
    {
        return S_OK;
    }
};

#pragma endregion  // simplefactory_hpp

#pragma region module_cpp

#include <combaseapi.h>

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"

__declspec(dllexport)
_Use_decl_annotations_ STDAPI DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) try
{
    if (rclsid == CLSID_WindhawkTAP)
    {
        *ppv = nullptr;
        return winrt::make<SimpleFactory<WindhawkTAP>>().as(riid, ppv);
    }
    else
    {
        return CLASS_E_CLASSNOTAVAILABLE;
    }
}
catch (...)
{
    HRESULT hr = winrt::to_hresult();
    Wh_Log(L"Error %08X", hr);
    return hr;
}

__declspec(dllexport)
_Use_decl_annotations_ STDAPI DllCanUnloadNow()
{
    if (winrt::get_module_lock())
    {
        return S_FALSE;
    }
    else
    {
        return S_OK;
    }
}

#pragma clang diagnostic pop

#pragma endregion  // module_cpp

#pragma region api_cpp

bool g_inInjectWindhawkTAP = false;

using PFN_INITIALIZE_XAML_DIAGNOSTICS_EX = decltype(&InitializeXamlDiagnosticsEx);

HRESULT InjectWindhawkTAP() noexcept
{
    HMODULE module = GetCurrentModuleHandle();
    if (!module)
    {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    WCHAR location[MAX_PATH];
    switch (GetModuleFileName(module, location, ARRAYSIZE(location)))
    {
    case 0:
    case ARRAYSIZE(location):
        return HRESULT_FROM_WIN32(GetLastError());
    }

    const HMODULE wux(LoadLibraryEx(L"Windows.UI.Xaml.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32));
    if (!wux) [[unlikely]]
    {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    const auto ixde = reinterpret_cast<PFN_INITIALIZE_XAML_DIAGNOSTICS_EX>(GetProcAddress(wux, "InitializeXamlDiagnosticsEx"));
    if (!ixde) [[unlikely]]
    {
        return HRESULT_FROM_WIN32(GetLastError());
    }

    // I didn't find a better way than trying many connections until one works.
    // Reference:
    // https://github.com/microsoft/microsoft-ui-xaml/blob/d74a0332cf0d5e58f12eddce1070fa7a79b4c2db/src/dxaml/xcp/dxaml/lib/DXamlCore.cpp#L2782
    g_inInjectWindhawkTAP = true;

    HRESULT hr;
    for (int i = 0; i < 10000; i++)
    {
        WCHAR connectionName[256];
        wsprintf(connectionName, L"VisualDiagConnection%d", i + 1);

        hr = ixde(connectionName, GetCurrentProcessId(), L"", location, CLSID_WindhawkTAP, nullptr);
        if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND))
        {
            break;
        }
    }

    g_inInjectWindhawkTAP = false;

    return hr;
}

#pragma endregion  // api_cpp

// clang-format on
////////////////////////////////////////////////////////////////////////////////

#include <windhawk_utils.h>

#include <algorithm>
#include <charconv>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <filesystem>
#include <limits>
#include <list>
#include <memory>
#include <mutex>
#include <optional>
#include <random>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

using namespace std::string_view_literals;

#include <initguid.h>

#include <commctrl.h>
#include <d2d1_1.h>
#include <roapi.h>
#include <shlwapi.h>
#include <windows.graphics.effects.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#include <winstring.h>

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.Networking.Connectivity.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.System.Power.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>

#define WH_WINRT_WINUI2
#include <winrt/Microsoft.UI.Xaml.Controls.h>

using namespace winrt::Windows::UI::Xaml;

namespace muxc = winrt::Microsoft::UI::Xaml::Controls;
namespace wge = winrt::Windows::Graphics::Effects;
namespace wuc = winrt::Windows::UI::Composition;
namespace wuxh = wux::Hosting;
namespace awge = ABI::Windows::Graphics::Effects;

enum class XamlDiagnosticsHandling {
    kAlert,
    kBlock,
    kAllow,
};

struct {
    bool clickThroughTaskbar;
    XamlDiagnosticsHandling xamlDiagnosticsHandling;
} g_settings;

// https://stackoverflow.com/a/51274008
template <auto fn>
struct deleter_from_fn {
    template <typename T>
    constexpr void operator()(T* arg) const {
        fn(arg);
    }
};
using string_setting_unique_ptr =
    std::unique_ptr<const WCHAR[], deleter_from_fn<Wh_FreeStringSetting>>;

using PropertyKeyValue =
    std::pair<DependencyProperty, winrt::Windows::Foundation::IInspectable>;

using PropertyValuesUnresolved =
    std::vector<std::pair<std::wstring, std::wstring>>;
using PropertyValues = std::vector<PropertyKeyValue>;
// Nullopt once resolving has failed, which no element matches.
using PropertyValuesMaybeUnresolved =
    std::variant<PropertyValuesUnresolved, std::optional<PropertyValues>>;

struct ElementMatcher {
    enum class Kind {
        Element,   // Normal element matcher.
        Wildcard,  // '*': matches zero or more intermediate ancestors.
        Root,      // ':root': asserts the next element has no parent.
    };
    Kind kind = Kind::Element;
    std::wstring type;
    std::wstring name;
    std::optional<std::wstring> visualStateGroupName;
    int oneBasedIndex = 0;
    PropertyValuesMaybeUnresolved propertyValues;
};

// A `Property[@VisualState][:]=value` rule that sets a control property.
// `value` may contain `{{...}}` placeholders, in which case `isDynamic()`
// returns true and the rule is re-resolved on every apply.
struct ValueRule {
    std::wstring propertyName;
    std::wstring visualState;
    std::wstring value;
    bool isXamlValue = false;

    bool isDynamic() const { return value.find(L"{{") != std::wstring::npos; }
};

// A `Property=>VarName` rule that observes a control property and writes its
// current value into the named mod-global style variable.
struct CaptureRule {
    std::wstring propertyName;
    std::wstring varName;
};

// Parsed-but-not-yet-resolved rules for one target. Captures and value-rules
// are intentionally split: they live in different fields of `ResolvedRules`
// post-resolution, and the parser already validates that captures cannot carry
// `:=` or `@VisualState`.
struct UnresolvedRules {
    std::vector<ValueRule> valueRules;
    std::vector<CaptureRule> captureRules;
};

struct XamlBlurBrushParams {
    float blurAmount;
    winrt::Windows::UI::Color tint;
    std::optional<uint8_t> tintOpacity;
    std::wstring tintThemeResourceKey;  // Empty if not from ThemeResource
    std::optional<float> tintLuminosityOpacity;
    std::optional<float> tintSaturation;
    std::optional<float> noiseOpacity;
    std::optional<float> noiseDensity;
    std::optional<winrt::Windows::UI::Color> fallbackColor;
    std::wstring fallbackThemeResourceKey;  // Empty if not from ThemeResource
};

// Holds the raw rule body for a style whose value depends on `{{...}}`
// substitutions. Re-resolved on every apply and on every variable change.
// `propertyName` is kept alongside the value because Windows.UI.Xaml's
// DependencyProperty does not expose its name, and the re-resolution path needs
// to feed the name back to the XAML parser.
struct DynamicStyleTemplate {
    std::wstring propertyName;
    std::wstring rawValue;
    bool isXamlValue = false;
};

// Tagged value for one (property, visualState) cell of PropertyOverrides.
// Possible states:
// - IInspectable        : fully resolved WinRT value (literal or static XAML).
//                         Apply directly via SetValue.
// - XamlBlurBrushParams : parsed `<WindhawkBlur .../>` parameters. The brush
//                         instance is constructed at apply time (needs the live
//                         UIElement).
// - DynamicStyleTemplate: rule body contains `{{...}}` substitutions.
//                         Re-resolved on every apply and on every variable
//                         change. This arm appears only inside
//                         PropertyOverrides cells; it is never stored in
//                         ElementPropertyCustomizationState::customValue (see
//                         notes there).
using PropertyOverrideValue =
    std::variant<winrt::Windows::Foundation::IInspectable,
                 XamlBlurBrushParams,
                 DynamicStyleTemplate>;

// Property -> visual state -> value.
using PropertyOverrides =
    std::unordered_map<DependencyProperty,
                       std::unordered_map<std::wstring, PropertyOverrideValue>>;

// Resolved counterpart to CaptureRule: the property name string has been turned
// into an actual DependencyProperty by the XAML parser, so the apply path can
// call RegisterPropertyChangedCallback / GetValue directly without re-resolving
// on every use.
struct CaptureSpec {
    DependencyProperty property{nullptr};
    std::wstring varName;
};

// Property -> visual state -> setter XAML.
using PropertyOverrideSetters =
    std::unordered_map<DependencyProperty,
                       std::unordered_map<std::wstring, std::wstring>>;

struct ResolvedRules {
    PropertyOverrides propertyOverrides;
    // Setters of the values in propertyOverrides that are objects, other than
    // ones from resources. Each element gets its own instance parsed from them:
    // an element or a geometry can't be shared, and a template animating a
    // shared object, e.g. a brush's color, would change it for every element.
    PropertyOverrideSetters elementInstanceSetters;
    std::vector<CaptureSpec> captures;
    // Whether this target consumes style variables. Lets ApplyCustomizations
    // skip the visual-tree bookkeeping that only variable users need.
    bool hasDynamicValues = false;
};

using PropertyOverridesMaybeUnresolved =
    std::variant<UnresolvedRules, ResolvedRules>;

// A `{{Var}}` reference resolved for one consuming property. The owner lets a
// value change on some other capture of the same name be skipped.
struct StyleVariableDependency {
    std::wstring name;
    ElementId owner = ElementId::None;  // None when the variable was undefined
};

// Interned node of an element's visual-tree spine. Nodes are shared by every
// tracked element under the same ancestor, so the pool holds one node per
// distinct ancestor rather than a full path per element. Once a node exists its
// `parent` and `depth` are final; an element that is later reparented keeps the
// spine it was first seen with, and only the nodes of a spine interned before
// its root object was attached (see GetOrCreateElementTreeNode) are ever
// replaced.
struct ElementTreeNode {
    // A node can outlive the object it describes -- descendant nodes and
    // not-yet-cleaned-up ElementCustomizationState entries keep it alive -- so
    // this is what proves a pool hit isn't a recycled address.
    winrt::weak_ref<DependencyObject> ref;
    std::shared_ptr<ElementTreeNode> parent;
    uint32_t depth = 0;
    // The depth-0 node this spine hangs from, `this` for a root itself. The
    // parent chain keeps it alive, so a raw pointer is enough.
    ElementTreeNode* root = nullptr;
};

// Keyed by the object's IUnknown pointer: COM only guarantees a stable pointer
// for that interface, and the same element is reached both as a
// FrameworkElement and as a VisualTreeHelper::GetParent result.
thread_local std::unordered_map<void*, std::weak_ptr<ElementTreeNode>>
    g_elementTreeNodes;

// Expired pool entries are reaped once the map grows past this, which is then
// set to twice the surviving size, making the sweep amortized O(1).
thread_local size_t g_elementTreeNodesReapThreshold = 64;

void* ElementIdentityKey(DependencyObject const& object) {
    return winrt::get_abi(object.as<winrt::Windows::Foundation::IUnknown>());
}

// A depth-0 node is a placeholder root until proven otherwise: if its object
// has since gained a parent, the spine was interned before that object was
// attached and stops short of the real root. Asked of any node on the spine,
// not just of the root itself, so that a descendant interned through a
// placeholder root is repaired too.
bool IsStaleSpine(ElementTreeNode const& node) {
    auto object = node.root->ref.get();
    return object && Media::VisualTreeHelper::GetParent(object);
}

// Fetch (or build) the spine node for `object`. Uses
// VisualTreeHelper::GetParent rather than Parent(), same reason as in
// FindElementPropertyOverrides. Returns nullptr if a node can't be built,
// leaving callers with no proximity information rather than a wrong answer.
std::shared_ptr<ElementTreeNode> GetOrCreateElementTreeNode(
    DependencyObject object) {
    if (!object) {
        return nullptr;
    }

    std::shared_ptr<ElementTreeNode> node;

    // Ancestors still lacking a node, innermost first. The walk stops at the
    // first ancestor that is already interned, so a new sibling of an
    // already-seen element costs one GetParent call.
    std::vector<DependencyObject> missing;

    try {
        for (auto iter = object; iter;
             iter = Media::VisualTreeHelper::GetParent(iter)) {
            auto key = ElementIdentityKey(iter);

            if (auto it = g_elementTreeNodes.find(key);
                it != g_elementTreeNodes.end()) {
                auto existing = it->second.lock();
                // A weak_ref never resolves to an object other than its own, so
                // a live ref proves this address hasn't been recycled since.
                if (!existing || !existing->ref.get()) {
                    Wh_Log(L"Replacing stale tree node for a reused address");
                    g_elementTreeNodes.erase(it);
                } else if (!IsStaleSpine(*existing)) {
                    node = std::move(existing);
                    break;
                } else {
                    // Drop the node and keep walking: the ancestors above it
                    // are stale for the same reason, up to the placeholder
                    // root, above which the real spine gets built. A stale
                    // shared_ptr already cached elsewhere (see
                    // EnsureElementTreeNode) is refreshed the same way on its
                    // own next use, so no element is stuck unrankable.
                    Wh_Log(L"Rebuilding tree node interned before attachment");
                    g_elementTreeNodes.erase(it);
                }
            }

            missing.push_back(iter);
        }

        for (auto it = missing.rbegin(); it != missing.rend(); ++it) {
            auto fresh = std::make_shared<ElementTreeNode>();
            fresh->ref = *it;
            fresh->depth = node ? node->depth + 1 : 0;
            fresh->root = node ? node->root : fresh.get();
            fresh->parent = std::move(node);
            g_elementTreeNodes[ElementIdentityKey(*it)] = fresh;
            node = std::move(fresh);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return nullptr;
    }

    return node;
}

void ReapElementTreeNodesIfNeeded() {
    if (g_elementTreeNodes.size() < g_elementTreeNodesReapThreshold) {
        return;
    }

    std::erase_if(g_elementTreeNodes,
                  [](const auto& item) { return item.second.expired(); });
    g_elementTreeNodesReapThreshold =
        std::max<size_t>(64, g_elementTreeNodes.size() * 2);
}

// Depth of the lowest common ancestor of two spine nodes, or -1 when they have
// none (separate visual trees, or a node that couldn't be built). A node counts
// as its own ancestor, so an element on the other's parent chain scores its own
// depth -- the deepest score that element can reach.
int ElementTreeLcaDepth(ElementTreeNode const* a, ElementTreeNode const* b) {
    if (!a || !b) {
        return -1;
    }

    while (a->depth > b->depth) {
        a = a->parent.get();
    }
    while (b->depth > a->depth) {
        b = b->parent.get();
    }

    while (a != b) {
        a = a->parent.get();
        b = b->parent.get();
        if (!a || !b) {
            return -1;
        }
    }

    return static_cast<int>(a->depth);
}

struct ElementCustomizationRules {
    ElementMatcher elementMatcher;
    std::vector<ElementMatcher> parentElementMatchers;
    PropertyOverridesMaybeUnresolved propertyOverrides;
};

thread_local std::vector<ElementCustomizationRules>
    g_elementsCustomizationRules;

// A property's pre-style value, and how it was set when that was through a
// binding, which writing the value back would replace for good.
struct OriginalValue {
    winrt::Windows::Foundation::IInspectable value;
    Data::BindingBase binding{nullptr};
    // A TemplateBinding, which reads back as nothing and can't be set again.
    bool templateBound = false;
};

struct ElementPropertyCustomizationState {
    std::optional<OriginalValue> originalValue;
    // The most recently applied value, re-pushed by the per-DP property-
    // changed callback when something external (animation, system Setter)
    // overrides it. Although PropertyOverrideValue's variant declares a
    // DynamicStyleTemplate arm, customValue here is always either IInspectable
    // or XamlBlurBrushParams in practice -- dynamic styles get resolved into
    // one of those before being stored, and the source template lives
    // separately in `dynamicTemplate` below.
    std::optional<PropertyOverrideValue> customValue;
    // The value SetOrClearValue wrote for customValue, or XAML's animation copy
    // of it, which is what a write by something else is told apart from.
    winrt::Windows::Foundation::IInspectable lastAppliedValue{nullptr};
    int64_t propertyChangedToken = 0;
    // Source template for dynamic styles whose value contains `{{...}}`
    // substitutions; re-evaluated whenever a referenced variable changes, with
    // the resolved result written back into `customValue`. Empty for static
    // styles.
    std::optional<DynamicStyleTemplate> dynamicTemplate;
    // Style variables this property's value depends on, each with the capture
    // that supplied it. Populated alongside `dynamicTemplate`; empty for static
    // styles.
    std::vector<StyleVariableDependency> variableDependencies;
    // Makes this property re-resolve on any change to any of its variables:
    // expansion aborts at the first failure, so the names past that point have
    // no recorded owner and a targeted propagation would never reach them.
    bool lastResolveFailed = false;
};

struct CapturePropertyCustomizationState {
    std::wstring varName;
    int64_t propertyChangedToken = 0;
};

struct ElementCustomizationStateForVisualStateGroup {
    std::unordered_map<DependencyProperty, ElementPropertyCustomizationState>
        propertyCustomizationStates;
    winrt::event_token visualStateGroupCurrentStateChangedToken;
};

struct StyleVariableState;

struct ElementCustomizationState {
    // Held for as long as the state is, as is each visual state group below:
    // what is registered on them can only be unregistered through them.
    FrameworkElement element{nullptr};

    // The registry of the XamlRoot the element was matched in, which it can
    // leave before its state is cleaned up.
    std::shared_ptr<StyleVariableState> styleVariableState;

    // Scores how close each capture of a style variable is to this element.
    // Only built for elements that capture or consume a variable.
    std::shared_ptr<ElementTreeNode> treeNode;

    // Capture state lives at the element level: capture rules (`Prop=>Var`) are
    // intentionally not visual-state-aware (the parser rejects `@VisualState`
    // on them), and a single element observed by multiple targets with
    // different VSGs should still only register one
    // RegisterPropertyChangedCallback per DP and one SizeChanged subscription.
    std::unordered_map<DependencyProperty, CapturePropertyCustomizationState>
        captureCustomizationStates;

    // ActualWidth/ActualHeight (and other layout-driven DPs) do not fire
    // RegisterPropertyChangedCallback on UWP, so any element with capture rules
    // also subscribes to `FrameworkElement.SizeChanged` to pick up size
    // changes.
    winrt::event_token captureSizeChangedToken;

    // The group is null for rules without one. The callbacks registered for a
    // group find its state gone if they outlive it, and keep it alive while
    // they run, since applying a value can tear it down.
    std::list<std::pair<
        VisualStateGroup,
        std::shared_ptr<ElementCustomizationStateForVisualStateGroup>>>
        perVisualStateGroup;
};

thread_local std::unordered_map<ElementId, ElementCustomizationState>
    g_elementsCustomizationState;

// Empties a thread local container and frees its storage, which clear() keeps.
// A thread local isn't destroyed when the module is unloaded while its thread
// lives on, so what it still holds then is leaked.
template <typename T>
void ResetThreadLocal(T& container) {
    container = T{};
}

// A handle is an address, so a destroyed element can be replaced by one
// reporting the same handle, and an entry made for that predecessor must not
// name the new one. An entry holds its element until the diagnostics are made
// to release it, which never happens while the mod has state which needs it
// held, and only a weak reference after that. The weak reference isn't relied
// on any sooner: a XAML one stops resolving once the element's reference count
// drops to zero, even if the element survives that, as reported elements were
// seen to do.
struct ElementIdEntry {
    ElementId id = ElementId::None;
    wf::IInspectable element{nullptr};
    winrt::weak_ref<wf::IInspectable> weakElement;
};

thread_local std::unordered_map<InstanceHandle, ElementIdEntry> g_elementIds;
thread_local uint64_t g_lastElementId;

bool ElementIdEntryNames(ElementIdEntry const& entry,
                         wf::IInspectable const& element) {
    return entry.element ? entry.element == element
                         : entry.weakElement.get() == element;
}

ElementId GetOrCreateElementId(InstanceHandle handle,
                               wf::IInspectable const& element) {
    if (!handle || !element) {
        return ElementId::None;
    }

    auto& entry = g_elementIds[handle];
    if (entry.id == ElementId::None || !ElementIdEntryNames(entry, element)) {
        // A predecessor the diagnostics released reported no removal.
        if (entry.id != ElementId::None) {
            CleanupCustomizations(entry.id);
        }

        entry.id = static_cast<ElementId>(++g_lastElementId);

        winrt::weak_ref<wf::IInspectable> weakElement;
        try {
            weakElement = TryMakeWeak(element);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }

        entry.weakElement = std::move(weakElement);
    }

    entry.element = element;
    return entry.id;
}

// By handle alone, for the element which is being reported as removed: it is
// the element the entry was made for, and a stale entry names something already
// destroyed, whose state is due for teardown either way.
ElementId FindElementId(InstanceHandle handle) {
    auto it = g_elementIds.find(handle);
    return it != g_elementIds.end() ? it->second.id : ElementId::None;
}

void ForgetElementId(InstanceHandle handle) {
    g_elementIds.erase(handle);
}

// For an element the diagnostics were just made to release. The entry stays,
// weakly, for as long as the element lives on.
void ReleaseElementIdEntry(InstanceHandle handle) {
    auto it = g_elementIds.find(handle);
    if (it == g_elementIds.end()) {
        return;
    }

    it->second.element = nullptr;
    if (!it->second.weakElement.get()) {
        ElementId elementId = it->second.id;
        g_elementIds.erase(it);
        CleanupCustomizations(elementId);
    }
}

// For an element about to get state that holds it. No removal is reported for
// an element the diagnostics were made to release, so that state would hold it
// for good, and the diagnostics are made to hold it again.
void EnsureElementHeld(wf::IInspectable const& element) {
    InstanceHandle handle;
    try {
        handle = HandleFromInspectable(element);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return;
    }

    auto it = g_elementIds.find(handle);
    if (it == g_elementIds.end() || it->second.element ||
        !ElementIdEntryNames(it->second, element)) {
        return;
    }

    auto visualTreeWatcher = GetVisualTreeWatcher();
    if (!visualTreeWatcher ||
        !visualTreeWatcher->TakeDiagnosticsReference(element)) {
        return;
    }

    Wh_Log(L"Holding released element %llu",
           static_cast<uint64_t>(it->second.id));
    it->second.element = element;
}

// Dead entries are reaped once the map grows past this, which is then set to
// twice the surviving size, making the sweep amortized O(1).
thread_local size_t g_elementIdsReapThreshold = 64;

// An element whose diagnostics reference was handed back is destroyed without a
// removal being reported for it, so what the mod keys by that element has to be
// found rather than told. A released entry whose weak reference no longer
// resolves names such an element, and is torn down the way its removal would
// have.
void ReapDeadElementIdsIfNeeded() {
    if (g_elementIds.size() < g_elementIdsReapThreshold) {
        return;
    }

    // Collected before anything is torn down: CleanupCustomizations runs XAML
    // work which can re-enter ApplyCustomizations and rehash the map.
    std::vector<std::pair<InstanceHandle, ElementId>> dead;
    for (const auto& [handle, entry] : g_elementIds) {
        if (!entry.element && !entry.weakElement.get()) {
            dead.push_back({handle, entry.id});
        }
    }

    if (!dead.empty()) {
        Wh_Log(L"Reaping %zu of %zu element ids", dead.size(),
               g_elementIds.size());
    }

    for (const auto& [handle, elementId] : dead) {
        CleanupCustomizations(elementId);
        g_elementIds.erase(handle);
    }

    g_elementIdsReapThreshold = std::max<size_t>(64, g_elementIds.size() * 2);
}

// The element's spine node. An element can be matched before its subtree is
// attached, in which case the eager build in ApplyCustomizations interns a
// spine that stops at a placeholder root; re-checked on every use so it's
// rebuilt once the subtree is actually in the tree.
ElementTreeNode* EnsureElementTreeNode(
    ElementCustomizationState& elementCustomizationState) {
    if (!elementCustomizationState.treeNode ||
        IsStaleSpine(*elementCustomizationState.treeNode)) {
        elementCustomizationState.treeNode =
            GetOrCreateElementTreeNode(elementCustomizationState.element);
    }

    return elementCustomizationState.treeNode.get();
}

// Mod-global style variable registry. Populated by `Property=>VarName` capture
// rules and consumed by `{{VarName}}` substitutions in other styles. Every
// capturing element gets its own entry, so a name stays defined until its last
// capture goes away, and a consumer reading the name resolves to whichever
// capture is closest to it in the visual tree.
struct StyleVariableValue {
    std::wstring stringForm;        // invariant-formatted text representation
    std::optional<double> numeric;  // only present when source was numeric
    // True for primitive captures whose `stringForm` is meaningful to insert
    // verbatim into a XAML attribute (numeric, boolean, string). False for
    // opaque types -- their stringForm is the captured class name, kept only
    // for diagnostics; bare-identifier substitution skips such variables.
    bool substitutable = false;
};

// One element's capture of a variable. FindElementPropertyOverrides dedupes
// captures by name, so (name, elementId) identifies an entry.
struct StyleVariableCapture {
    ElementId elementId;
    StyleVariableValue value;
};

struct StyleVariableConsumer {
    ElementId elementId;
    DependencyProperty property{nullptr};
    // Each consumer remembers its own fallbackClassName so that propagation can
    // re-resolve dynamic styles using the consumer's match-site context, not
    // the (potentially different) capturer's.
    std::wstring fallbackClassName;
};

// Per-XamlRoot scope for the style variable registry. Multiple taskbars on one
// UI thread each have their own XamlRoot; keying by XamlRoot prevents
// `Property=>Var` captures on one taskbar from being substituted into
// `{{Var}}` on another. An entry is kept for as long as the state of an element
// matched in it, and the callbacks registered on such an element find it gone
// if they outlive it. std::list keeps a walk over the entries valid when a
// re-entrant lookup adds one.
struct StyleVariableState : std::enable_shared_from_this<StyleVariableState> {
    // Weak: the last reference to a XamlRoot can shut down the XAML core, which
    // mustn't happen from TLS destructors, under the loader lock.
    winrt::weak_ref<XamlRoot> xamlRoot;
    std::unordered_map<std::wstring, std::vector<StyleVariableCapture>>
        variables;
    std::unordered_map<std::wstring, std::vector<StyleVariableConsumer>>
        consumers;
    // How many entries the two maps above hold for each element. They're keyed
    // by variable name, so without this, asking whether an element appears in
    // either of them means walking every name.
    std::unordered_map<ElementId, size_t> elementRefs;
    // Elements whose captures are out of `variables` while they sit in a
    // recycled repeater item. See RefreshRecycledItemCaptures.
    std::unordered_set<ElementId> withdrawnCaptureOwners;
};

void AddStyleVariableElementRef(StyleVariableState* state,
                                ElementId elementId) {
    state->elementRefs[elementId]++;
}

void ReleaseStyleVariableElementRefs(StyleVariableState* state,
                                     ElementId elementId,
                                     size_t count) {
    if (!count) {
        return;
    }

    auto it = state->elementRefs.find(elementId);
    if (it == state->elementRefs.end()) {
        return;
    }

    if (it->second > count) {
        it->second -= count;
    } else {
        state->elementRefs.erase(it);
    }
}

thread_local std::list<std::shared_ptr<StyleVariableState>>
    g_styleVariableState;

// Non-zero while a frame is holding a StyleVariableState*. Suppresses reaping,
// which would otherwise free the entry out from under that frame: applying or
// restoring a style runs arbitrary XAML work that can re-enter and reap.
thread_local int g_styleVariableStatePinDepth;

struct StyleVariableStatePin {
    StyleVariableStatePin() { g_styleVariableStatePinDepth++; }
    ~StyleVariableStatePin() { g_styleVariableStatePinDepth--; }
    StyleVariableStatePin(const StyleVariableStatePin&) = delete;
    StyleVariableStatePin& operator=(const StyleVariableStatePin&) = delete;
};

// Non-zero while PropagateStyleVariableChange is running, so nested calls queue
// instead of recursing. Separate from the pin above: a propagation started from
// a pinned but non-propagating frame must run, not queue with nobody to drain
// it.
thread_local int g_styleVariablePropagationDepth;

struct PendingStyleVariablePropagation {
    StyleVariableState* state;
    std::wstring varName;
    std::optional<ElementId> changedOwner;

    bool operator==(const PendingStyleVariablePropagation&) const = default;
};

// Propagations queued while another one is running, drained by the outermost
// PropagateStyleVariableChange frame. Not kept per-StyleVariableState: a nested
// propagation can target a different XamlRoot than the outer frame's, and that
// queue still has to be drained.
thread_local std::vector<PendingStyleVariablePropagation>
    g_pendingStyleVariablePropagations;

// Drops the entries nothing but the list refers to.
void ReapStyleVariableStates() {
    if (g_styleVariableStatePinDepth == 0) {
        g_styleVariableState.remove_if(
            [](std::shared_ptr<StyleVariableState> const& entry) {
                return entry.use_count() == 1;
            });
    }
}

// Look up (or create) the entry for a XamlRoot.
StyleVariableState* GetStyleVariableState(XamlRoot const& xamlRoot) {
    if (!xamlRoot) {
        return nullptr;
    }
    for (auto& entry : g_styleVariableState) {
        if (entry->xamlRoot.get() == xamlRoot) {
            return entry.get();
        }
    }
    auto& fresh = g_styleVariableState.emplace_back(
        std::make_shared<StyleVariableState>());
    fresh->xamlRoot = xamlRoot;
    return fresh.get();
}

// Convenience for entry points that have a FrameworkElement. Returns nullptr
// if the element is detached (no XamlRoot yet).
StyleVariableState* GetStyleVariableState(FrameworkElement const& element) {
    if (!element) {
        return nullptr;
    }
    XamlRoot xamlRoot{nullptr};
    try {
        xamlRoot = element.XamlRoot();
    } catch (...) {
        // Defensive: detached elements may throw on XamlRoot().
    }
    return GetStyleVariableState(xamlRoot);
}

thread_local bool g_elementPropertyModifying;

thread_local std::list<
    std::pair<winrt::weak_ref<DependencyObject>,
              winrt::Windows::Foundation::IAsyncOperation<bool>>>
    g_delayedBackgroundFillSet;

// An image with a remote source fails to load when the process starts before
// the network is up. Such images are tracked so that the load can be retried
// once there's internet access, and are cached in a file in the mod storage
// folder, which is what's loaded when it's there, so that the image shows up at
// once and offline. Only a target which has no image is retried, and only a
// source which isn't showing anything is replaced, so an image that's currently
// displayed can't be blanked out.
struct TrackedImage {
    // An ImageBrush or an Image element. Both hold an image source which can
    // fail to load and both report the outcome, but through unrelated types, so
    // the source is addressed by DependencyProperty and each type gets its own
    // revoker pair.
    winrt::weak_ref<DependencyObject> target;
    DependencyProperty sourceProperty{nullptr};
    // The remote address: the entry's identity and what's downloaded, even
    // while the cached file is what's loaded.
    winrt::Windows::Foundation::Uri uri{nullptr};
    std::wstring url;
    // The cached copy of the image, empty when there's no cache folder.
    std::filesystem::path cachePath;

    // Decode properties of the BitmapImage the style declared, reapplied to the
    // BitmapImage a retry creates.
    int32_t decodePixelWidth = 0;
    int32_t decodePixelHeight = 0;
    Media::Imaging::DecodePixelType decodePixelType =
        Media::Imaging::DecodePixelType::Physical;
    Media::Imaging::BitmapCreateOptions createOptions =
        Media::Imaging::BitmapCreateOptions::None;
    bool autoPlay = true;

    Media::ImageBrush::ImageFailed_revoker brushImageFailedRevoker;
    Media::ImageBrush::ImageOpened_revoker brushImageOpenedRevoker;
    Controls::Image::ImageFailed_revoker elementImageFailedRevoker;
    Controls::Image::ImageOpened_revoker elementImageOpenedRevoker;

    // Whether the target has an image. Retries target the ones which don't.
    bool loaded = false;

    // Whether the target is loading from the cached file rather than from the
    // remote address, which is what a load failure is judged by.
    bool usingCache = false;

    // The BitmapImage the last retry assigned to the target, which is the mod's
    // value just like the one the style declared.
    winrt::weak_ref<Media::Imaging::BitmapImage> retryImage;

    ULONGLONG lastRetryTick = 0;
    int retryCount = 0;
};

struct TrackedImagesForThread {
    // Entries are held by shared_ptr so that event handlers can reference them
    // via a weak_ptr and do nothing once an entry is gone.
    std::list<std::shared_ptr<TrackedImage>> images;
    winrt::Windows::System::DispatcherQueue dispatcher{nullptr};
    winrt::Windows::System::DispatcherQueueTimer retryTimer{nullptr};
    winrt::Windows::System::DispatcherQueueTimer::Tick_revoker
        retryTimerTickRevoker;
    // Tick the scheduled retry round is due at, zero if none is scheduled.
    ULONGLONG retryDueTick = 0;
};

thread_local TrackedImagesForThread g_trackedImagesForThread;

// The remote address of each cached file which has been substituted for one, so
// that a target given an already substituted source is tracked as well.
// Outlives the entries, since the style value it describes is shared by targets
// which come and go. Thread local like that value.
thread_local std::unordered_map<std::wstring, winrt::Windows::Foundation::Uri>
    g_imageCacheUriRemotes;

// A single connectivity transition raises several network status events, and
// the state right after the first one isn't final yet.
constexpr DWORD kNetworkChangeDebounceMs = 2000;

// Minimum delay between the retries of an image, doubling with each attempt up
// to about five minutes. Also keeps a retry from being started while the
// previous one is still loading.
constexpr ULONGLONG kImageRetryBaseDelayMs = 5000;
constexpr int kImageRetryMaxBackoffShift = 6;
constexpr ULONGLONG kImageRetryMaxDelayMs = kImageRetryBaseDelayMs
                                            << kImageRetryMaxBackoffShift;

// Caps the attempts of an image, bounding the series of retries which a failure
// starts. The count starts over once the image has been idle for the maximum
// delay, so connectivity which returns much later can still recover it.
constexpr int kImageRetryMaxCount = 20;

// Guards the globals below it. The network status handler acquires it, so it
// must never be held while adding or removing that handler: the event source
// can wait for an invocation which is already in flight, and registering from a
// UI thread pumps messages, which can re-enter this code on the same thread.
std::mutex g_imageRetryMutex;
bool g_imageRetryActive;
// Set once the mod is being unloaded, so that nothing which runs during the
// uninitialization tracks an image again.
bool g_imageRetryStopping;
// The dispatcher of each UI thread which has tracked images, used to run a
// retry on the thread that owns the image.
std::vector<winrt::weak_ref<winrt::Windows::System::DispatcherQueue>>
    g_imageRetryDispatchers;
winrt::event_token g_networkStatusChangedToken;
// Set while a thread is registering the handler outside the mutex, so that a
// concurrent or re-entrant call doesn't register a second one.
bool g_networkStatusChangedRegistering;
// Callbacks which are on their way into mod code, counted so that the module
// isn't freed out from under them.
size_t g_imageRetryPendingCallbacks;
std::condition_variable g_imageRetryPendingCallbacksCv;

// A cached file is fetched again once it's this old, and its write time is
// stamped whether or not the fetch gets through, so that the write time doubles
// as when the file was last known to be in use.
constexpr ULONGLONG kImageCacheRefreshIntervalMs = 7ULL * 24 * 60 * 60 * 1000;
// A file which nothing stamps ages until it's swept. Long enough for a theme
// which is switched away from and back to keep its images.
constexpr ULONGLONG kImageCacheMaxUnusedMs = 30ULL * 24 * 60 * 60 * 1000;

// Guards the globals below it.
std::mutex g_imageDownloadMutex;
// The URL of each image to fetch, or an empty string for a cache sweep. The
// path a URL is cached at follows from the URL, so it isn't carried along.
std::list<std::wstring> g_imageDownloadQueue;
// The URL of every queued and in flight job, so that one image isn't fetched
// twice at once. A job which failed is dropped: the retries of the image it's
// for are what ask again, and they're already paced and capped.
std::unordered_set<std::wstring> g_imageDownloadUrls;
// The URL of every cached file which failed to load, taking the images it's
// for back to the remote address for the rest of the process. Not per entry,
// since the file is what was rejected and the entries which share the URL
// would otherwise hand it out again. Global for the same reason: the file is
// process wide, not thread wide.
std::unordered_set<std::wstring> g_imageCacheRejectedUrls;
PTP_WORK g_imageDownloadWork;
// Whether a callback is draining the queue; a job added meanwhile joins it.
bool g_imageDownloadRunning;
bool g_imageDownloadStopping;

enum class ResourceVariableTheme {
    None,
    Dark,
    Light,
};

enum class ResourceVariableType {
    String,
    Xaml,
    ThemeResourceReference,
};

struct ResourceVariableEntry {
    std::wstring key;
    std::wstring value;
    ResourceVariableTheme theme;
    ResourceVariableType type;
};

thread_local std::vector<ResourceVariableEntry> g_resourceVariables;

// Track original resource values for restoration (per-thread since
// Application::Current().Resources() is per-thread).
thread_local std::unordered_map<std::wstring,
                                winrt::Windows::Foundation::IInspectable>
    g_originalResourceValues;

// Track our merged theme dictionary for cleanup (per-thread).
thread_local ResourceDictionary g_resourceVariablesThemeDict{nullptr};
thread_local bool g_resourceVariablesThemeDictMerged;

// The application resources that the resource variables were merged into
// (per-thread).
thread_local ResourceDictionary g_resourceVariablesTargetResources{nullptr};

// For listening to theme color changes (per-thread).
thread_local winrt::Windows::UI::ViewManagement::UISettings g_uiSettings{
    nullptr};
thread_local winrt::event_token g_colorValuesChangedToken;

// Per-XamlRoot state for the click-through taskbar option. Each taskbar
// (primary and per secondary monitor) has its own XamlRoot on the shared UI
// thread, and is clipped independently via SetWindowRgn. Identity is tracked
// via weak_ref so a destroyed XamlRoot's slot cannot be confused with a new one
// at the same address. std::list is used so the ClickThroughTaskbarState*
// returned by GetClickThroughState stays valid even if a reentrant XAML call
// adds or reaps entries while the pointer is in use.
struct ClickThroughTaskbarState {
    winrt::weak_ref<XamlRoot> xamlRoot;
    // The XAML island's native window, from IDesktopWindowXamlSourceNative. Its
    // GA_ROOT ancestor is the top-level taskbar window the region is applied
    // to.
    HWND islandHwnd = nullptr;
    winrt::weak_ref<FrameworkElement> taskbarFrame;
    winrt::weak_ref<FrameworkElement> systemTrayFrame;
    FrameworkElement::LayoutUpdated_revoker layoutUpdatedRevoker;
    // Quantized signature of the last applied region, to skip redundant work on
    // the frequent LayoutUpdated event.
    std::vector<long long> lastRegionSignature;
};

thread_local std::list<ClickThroughTaskbarState> g_clickThroughTaskbarState;

// Bounding box of the window region last applied, per top-level taskbar
// window. Tells whether the current region is still ours: Explorer can clear or
// replace it with no XAML layout change, e.g. on an auto-hide toggle, which the
// signature can't see. Keyed by window, which outlives the XamlRoot when the
// island is rebuilt.
thread_local std::unordered_map<HWND, RECT> g_clickThroughAppliedRgnBoxes;

// Look up (or create) the entry for a live XamlRoot. Reaps any entries whose
// XamlRoot has been destroyed before searching, so a recycled address cannot
// collide with a stale entry.
ClickThroughTaskbarState* GetClickThroughState(XamlRoot const& xamlRoot) {
    if (!xamlRoot) {
        return nullptr;
    }
    g_clickThroughTaskbarState.remove_if(
        [](ClickThroughTaskbarState const& entry) {
            return !entry.xamlRoot.get();
        });
    for (auto& entry : g_clickThroughTaskbarState) {
        if (entry.xamlRoot.get() == xamlRoot) {
            return &entry;
        }
    }
    auto& fresh = g_clickThroughTaskbarState.emplace_back();
    fresh.xamlRoot = xamlRoot;
    return &fresh;
}

// Tracks XAML island roots (DesktopWindowXamlSource) seen for click-through, so
// the island's native window can be matched to a taskbar's XamlRoot. Needed
// because a freshly created island (e.g. a secondary taskbar attached after the
// mod loaded) reports its root before the content/XamlRoot is ready, so the
// association has to be resolved lazily once the frames lay out.
struct ClickThroughIslandRoot {
    winrt::weak_ref<wuxh::DesktopWindowXamlSource> source;
    HWND islandHwnd = nullptr;
};

thread_local std::list<ClickThroughIslandRoot> g_clickThroughIslandRoots;

// Top-level taskbar windows subclassed for click-through, tracked so each is
// subclassed once and released on cleanup. The subclass reapplies the clip
// region as soon as the window moves or is shown (e.g. an auto-hidden taskbar
// sliding into view), since Explorer resets the region across auto-hide state
// changes and the XAML LayoutUpdated event can lag well behind that.
thread_local std::unordered_set<HWND> g_clickThroughSubclassedWindows;

thread_local bool g_applyingClickThroughRegion = false;

// Find the island native window whose root content shares the given XamlRoot.
// Reaps entries whose source has been destroyed. Returns nullptr if not found
// yet (the island's content may not be attached at the time of the call).
HWND ResolveClickThroughIslandHwnd(XamlRoot const& xamlRoot) {
    g_clickThroughIslandRoots.remove_if(
        [](ClickThroughIslandRoot const& entry) {
            return !entry.source.get();
        });
    for (auto& entry : g_clickThroughIslandRoots) {
        auto source = entry.source.get();
        if (!source) {
            continue;
        }
        auto content = source.Content();
        if (!content) {
            continue;
        }
        XamlRoot contentXamlRoot = nullptr;
        try {
            contentXamlRoot = content.XamlRoot();
        } catch (...) {
        }
        if (contentXamlRoot && contentXamlRoot == xamlRoot) {
            return entry.islandHwnd;
        }
    }
    return nullptr;
}

// `bound` is set when the value is read through a binding or a TemplateBinding,
// or is an explicit null.
winrt::Windows::Foundation::IInspectable ReadLocalValueWithWorkaround(
    DependencyObject elementDo,
    DependencyProperty property,
    bool* bound = nullptr) {
    if (bound) {
        *bound = false;
    }

    auto value = elementDo.ReadLocalValue(property);
    if (!value || value.try_as<Data::BindingExpressionBase>()) {
        // A TemplateBinding reads as null, or for some properties such as
        // CornerRadius as a BindingExpressionBase, and a Binding reads as a
        // BindingExpression. None of these writes back the bound value, which
        // is the base value. An explicit null has a null base value.
        Wh_Log(L"ReadLocalValue returned %s, using GetAnimationBaseValue",
               value ? winrt::get_class_name(value).c_str() : L"null");
        value = elementDo.GetAnimationBaseValue(property);
        if (bound) {
            *bound = true;
        }
    } else if (value == DependencyProperty::UnsetValue()) {
        // A Grid's definitions, and transitions which markup lists without
        // naming the collection type, are in a collection which isn't a local
        // value, and clearing the property would leave the element without
        // them.
        auto effectiveValue = elementDo.GetValue(property);
        if (effectiveValue.try_as<Controls::ColumnDefinitionCollection>() ||
            effectiveValue.try_as<Controls::RowDefinitionCollection>() ||
            effectiveValue.try_as<Media::Animation::TransitionCollection>()) {
            Wh_Log(L"ReadLocalValue returned unset, using GetValue for %s",
                   winrt::get_class_name(effectiveValue).c_str());
            value = std::move(effectiveValue);
        }
    }

    Wh_Log(L"Read property value %s",
           value ? (value == DependencyProperty::UnsetValue()
                        ? L"(unset)"
                        : winrt::get_class_name(value).c_str())
                 : L"(null)");

    return value;
}

OriginalValue ReadOriginalValue(DependencyObject elementDo,
                                DependencyProperty property) {
    bool bound = false;
    OriginalValue original{
        ReadLocalValueWithWorkaround(elementDo, property, &bound)};
    if (!bound) {
        return original;
    }

    auto element = elementDo.try_as<FrameworkElement>();
    if (auto expression =
            element ? element.GetBindingExpression(property) : nullptr) {
        original.binding = expression.ParentBinding();
    } else {
        // A null is taken to be an explicit one, which a binding mustn't
        // replace.
        original.templateBound = original.value != nullptr;
    }

    return original;
}

// The name each property was given in the rules. XAML doesn't expose a
// DependencyProperty's name. Keyed by pointer, since a property lives for as
// long as XAML does.
std::unordered_map<void*, std::wstring> g_propertyNames;
SRWLOCK g_propertyNamesLock = SRWLOCK_INIT;

void RecordPropertyName(DependencyProperty const& property,
                        std::wstring_view name) {
    // Only names a binding path takes as they are, which an attached
    // property's isn't.
    if (name.empty() || name.find_first_of(L".:(") != name.npos) {
        return;
    }

    AcquireSRWLockExclusive(&g_propertyNamesLock);
    g_propertyNames.try_emplace(winrt::get_abi(property), name);
    ReleaseSRWLockExclusive(&g_propertyNamesLock);
}

std::wstring GetPropertyName(DependencyProperty const& property) {
    std::wstring name;
    AcquireSRWLockShared(&g_propertyNamesLock);
    if (auto it = g_propertyNames.find(winrt::get_abi(property));
        it != g_propertyNames.end()) {
        name = it->second;
    }
    ReleaseSRWLockShared(&g_propertyNamesLock);
    return name;
}

////////////////////////////////////////////////////////////////////////////////
// Noise generation
//
// Generates a tileable noise BMP in memory. Density controls the brightness
// distribution curve via a power function (lower density = sparser bright
// pixels). Opacity is handled downstream by the composition effect graph.

// The last stream generated, cached to avoid regenerating when density hasn't
// changed. The cached stream is never read directly; callers get independent
// clones via CloneStream() so they don't share a seek cursor.
thread_local float g_noiseStreamDensity =
    std::numeric_limits<float>::quiet_NaN();
thread_local winrt::Windows::Storage::Streams::InMemoryRandomAccessStream
    g_noiseStream{nullptr};

winrt::Windows::Storage::Streams::IRandomAccessStream CreateNoiseStream(
    float density) {
    if (density == g_noiseStreamDensity && g_noiseStream) {
        return g_noiseStream.CloneStream();
    }

    // Use 256x256 to minimize visible tiling seams.
    constexpr int kSize = 256;
    constexpr DWORD kBpp = 32;
    constexpr DWORD rowSize = kSize * (kBpp / 8);
    constexpr DWORD dataSize = rowSize * kSize;

    BITMAPFILEHEADER fileHeader{
        .bfType = 0x4D42,  // "BM"
        .bfSize =
            sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + dataSize,
        .bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER),
    };

    BITMAPINFOHEADER infoHeader{
        .biSize = sizeof(BITMAPINFOHEADER),
        .biWidth = kSize,
        .biHeight = kSize,
        .biPlanes = 1,
        .biBitCount = kBpp,
        .biSizeImage = dataSize,
    };

    std::vector<uint8_t> pixels(dataSize);

    // Precompute the density power curve as a lookup table so that
    // std::pow is called 256 times instead of once per pixel (65536).
    float safeDensity = std::clamp(density, 0.001f, 1.0f);
    float exponent = 1.0f / safeDensity;

    uint8_t lut[256];
    for (int i = 0; i < 256; i++) {
        lut[i] = static_cast<uint8_t>(std::pow(i / 255.0f, exponent) * 255.0f);
    }

    std::mt19937 rng(0);
    std::uniform_int_distribution<int> dist(0, 255);

    for (size_t i = 0; i < pixels.size(); i += 4) {
        uint8_t gray = lut[dist(rng)];

        // Fully opaque; opacity is applied downstream by ColorMatrixEffect.
        pixels[i] = gray;
        pixels[i + 1] = gray;
        pixels[i + 2] = gray;
        pixels[i + 3] = 255;
    }

    winrt::Windows::Storage::Streams::InMemoryRandomAccessStream stream;
    winrt::Windows::Storage::Streams::DataWriter writer(stream);
    writer.WriteBytes(winrt::array_view<const uint8_t>(
        reinterpret_cast<const uint8_t*>(&fileHeader), sizeof(fileHeader)));
    writer.WriteBytes(winrt::array_view<const uint8_t>(
        reinterpret_cast<const uint8_t*>(&infoHeader), sizeof(infoHeader)));
    writer.WriteBytes(pixels);
    writer.StoreAsync().get();
    writer.DetachStream();

    g_noiseStream = std::move(stream);
    g_noiseStreamDensity = density;

    return g_noiseStream.CloneStream();
}

// Blur background implementation, copied from TranslucentTB.
////////////////////////////////////////////////////////////////////////////////
// clang-format off
template <> inline constexpr winrt::guid winrt::impl::guid_v<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>{
    winrt::impl::guid_v<winrt::Windows::Foundation::IPropertyValue>
};

typedef enum MY_D2D1_GAUSSIANBLUR_OPTIMIZATION
{
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_SPEED = 0,
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_BALANCED = 1,
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_QUALITY = 2,
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_FORCE_DWORD = 0xffffffff

} MY_D2D1_GAUSSIANBLUR_OPTIMIZATION;

////////////////////////////////////////////////////////////////////////////////
// XamlBlurBrush.h
class XamlBlurBrush : public Media::XamlCompositionBrushBaseT<XamlBlurBrush>
{
public:
    XamlBlurBrush(UIElement element,
                  float blurAmount,
                  winrt::Windows::UI::Color tint,
                  std::optional<uint8_t> tintOpacity,
                  winrt::hstring tintThemeResourceKey,
                  std::optional<float> tintLuminosityOpacity,
                  std::optional<float> tintSaturation,
                  std::optional<float> noiseOpacity,
                  std::optional<float> noiseDensity,
                  std::optional<winrt::Windows::UI::Color> fallbackColor,
                  winrt::hstring fallbackThemeResourceKey);
    ~XamlBlurBrush();

    void OnConnected();
    void OnDisconnected();

private:
    void RefreshThemeTint();
    void RefreshFallbackColor();
    bool ShouldUseFallback() const;
    void RefreshBrush();
    wuc::CompositionBrush CreateEffectBrush();
    wuc::CompositionBrush CreateFallbackBrush();

    bool m_prismMain = false;
    bool m_prismPanel = false;
    bool m_prismPreview = false;
    bool m_companion = false;
    wuc::Compositor m_compositor;
    float m_blurAmount;
    winrt::Windows::UI::Color m_tint;
    std::optional<uint8_t> m_tintOpacity;
    winrt::hstring m_tintThemeResourceKey;
    std::optional<float> m_tintLuminosityOpacity;
    std::optional<float> m_tintSaturation;
    std::optional<float> m_noiseOpacity;
    std::optional<float> m_noiseDensity;
    std::optional<winrt::Windows::UI::Color> m_fallbackColor;
    winrt::hstring m_fallbackThemeResourceKey;
    Media::SolidColorBrush m_proxyBrush{nullptr};
    Media::SolidColorBrush m_fallbackProxyBrush{nullptr};
    winrt::weak_ref<FrameworkElement> m_weakProxyElement;
    winrt::hstring m_proxyKey;
    winrt::hstring m_fallbackProxyKey;
    winrt::Windows::UI::ViewManagement::UISettings m_uiSettings{nullptr};
    winrt::event_token m_advancedEffectsEnabledChangedToken{};
    winrt::event_token m_energySaverStatusChangedToken{};
    winrt::Windows::System::DispatcherQueue m_dispatcher{nullptr};
    HKEY m_powerKey{nullptr};
    HANDLE m_regNotifyEvent{nullptr};
    HANDLE m_regWaitHandle{nullptr};

    static void CALLBACK OnEnergySaverRegistryChanged(PVOID context,
                                                      BOOLEAN timerOrWaitFired);
};

////////////////////////////////////////////////////////////////////////////////
// windows.graphics.effects.interop.h
#ifndef BUILD_WINDOWS
namespace ABI {
#endif
namespace Windows {
namespace Graphics {
namespace Effects {

typedef interface IGraphicsEffectSource                         IGraphicsEffectSource;
typedef interface IGraphicsEffectD2D1Interop                    IGraphicsEffectD2D1Interop;


typedef enum GRAPHICS_EFFECT_PROPERTY_MAPPING
{
    GRAPHICS_EFFECT_PROPERTY_MAPPING_UNKNOWN,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORX,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORY,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORZ,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_VECTORW,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RECT_TO_VECTOR4,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_RADIANS_TO_DEGREES,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLORMATRIX_ALPHA_MODE,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR3,
    GRAPHICS_EFFECT_PROPERTY_MAPPING_COLOR_TO_VECTOR4
} GRAPHICS_EFFECT_PROPERTY_MAPPING;

//+-----------------------------------------------------------------------------
//
//  Interface:
//      IGraphicsEffectD2D1Interop
//
//  Synopsis:
//      An interface providing a Interop counterpart to IGraphicsEffect
//      and allowing for metadata queries.
//
//------------------------------------------------------------------------------

#undef INTERFACE
#define INTERFACE IGraphicsEffectD2D1Interop
DECLARE_INTERFACE_IID_(IGraphicsEffectD2D1Interop, IUnknown, "2FC57384-A068-44D7-A331-30982FCF7177")
{
    STDMETHOD(GetEffectId)(
        _Out_ GUID * id
        ) PURE;

    STDMETHOD(GetNamedPropertyMapping)(
        LPCWSTR name,
        _Out_ UINT * index,
        _Out_ GRAPHICS_EFFECT_PROPERTY_MAPPING * mapping
        ) PURE;

    STDMETHOD(GetPropertyCount)(
        _Out_ UINT * count
        ) PURE;

    STDMETHOD(GetProperty)(
        UINT index,
        _Outptr_ winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue> ** value
        ) PURE;

    STDMETHOD(GetSource)(
        UINT index,
        _Outptr_ IGraphicsEffectSource ** source
        ) PURE;

    STDMETHOD(GetSourceCount)(
        _Out_ UINT * count
        ) PURE;
};


} // namespace Effects
} // namespace Graphics
} // namespace Windows
#ifndef BUILD_WINDOWS
} // namespace ABI
#endif

template <> inline constexpr winrt::guid winrt::impl::guid_v<ABI::Windows::Graphics::Effects::IGraphicsEffectD2D1Interop>{
    0x2FC57384, 0xA068, 0x44D7, { 0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77 }
};


////////////////////////////////////////////////////////////////////////////////
// CompositeEffect.h
struct CompositeEffect : winrt::implements<CompositeEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    std::vector<wge::IGraphicsEffectSource> Sources;
    D2D1_COMPOSITE_MODE Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
    std::optional<D2D1_BLEND_MODE> Blend;
private:
    winrt::hstring m_name = L"CompositeEffect";
};

////////////////////////////////////////////////////////////////////////////////
// CompositeEffect.cpp
HRESULT CompositeEffect::GetEffectId(GUID* id) noexcept
{
    if (id == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *id = Blend ? CLSID_D2D1Blend : CLSID_D2D1Composite;
    return S_OK;
}

HRESULT CompositeEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (index == nullptr || mapping == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"Mode")
    {
        *index = D2D1_COMPOSITE_PROP_MODE;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT CompositeEffect::GetPropertyCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

HRESULT CompositeEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (value == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_COMPOSITE_PROP_MODE:
            *value = wf::PropertyValue::CreateUInt32(Blend ? UINT32(*Blend) : UINT32(Mode)).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT CompositeEffect::GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept try
{
    if (source == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    winrt::copy_to_abi(Sources.at(index), *reinterpret_cast<void**>(source));
    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT CompositeEffect::GetSourceCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = static_cast<UINT>(Sources.size());
    return S_OK;
}

winrt::hstring CompositeEffect::Name()
{
    return m_name;
}

void CompositeEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// FloodEffect.h
struct FloodEffect : winrt::implements<FloodEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    winrt::Windows::UI::Color Color{};
private:
    winrt::hstring m_name = L"FloodEffect";
};

////////////////////////////////////////////////////////////////////////////////
// FloodEffect.cpp
HRESULT FloodEffect::GetEffectId(GUID* id) noexcept
{
    if (id == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1Flood;
    return S_OK;
}

HRESULT FloodEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (index == nullptr || mapping == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"Color")
    {
        *index = D2D1_FLOOD_PROP_COLOR;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT FloodEffect::GetPropertyCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

HRESULT FloodEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (value == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_FLOOD_PROP_COLOR:
            *value = wf::PropertyValue::CreateSingleArray({
                Color.R / 255.0f,
                Color.G / 255.0f,
                Color.B / 255.0f,
                Color.A / 255.0f,
            }).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT FloodEffect::GetSource(UINT, awge::IGraphicsEffectSource** source) noexcept
{
    if (source == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    return E_BOUNDS;
}

HRESULT FloodEffect::GetSourceCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 0;
    return S_OK;
}

winrt::hstring FloodEffect::Name()
{
    return m_name;
}

void FloodEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// BorderEffect.h
struct BorderEffect : winrt::implements<BorderEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    wge::IGraphicsEffectSource Source{nullptr};
    D2D1_BORDER_EDGE_MODE ExtendX = D2D1_BORDER_EDGE_MODE_WRAP;
    D2D1_BORDER_EDGE_MODE ExtendY = D2D1_BORDER_EDGE_MODE_WRAP;
private:
    winrt::hstring m_name = L"BorderEffect";
};

////////////////////////////////////////////////////////////////////////////////
// BorderEffect.cpp
HRESULT BorderEffect::GetEffectId(GUID* id) noexcept
{
    if (!id)
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1Border;
    return S_OK;
}

HRESULT BorderEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (!index || !mapping)
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"ExtendX")
    {
        *index = D2D1_BORDER_PROP_EDGE_MODE_X;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    if (nameView == L"ExtendY")
    {
        *index = D2D1_BORDER_PROP_EDGE_MODE_Y;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT BorderEffect::GetPropertyCount(UINT* count) noexcept
{
    if (!count)
    {
        return E_INVALIDARG;
    }

    *count = 2;
    return S_OK;
}

HRESULT BorderEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (!value)
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_BORDER_PROP_EDGE_MODE_X:
            *value = wf::PropertyValue::CreateUInt32((UINT32)ExtendX).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_BORDER_PROP_EDGE_MODE_Y:
            *value = wf::PropertyValue::CreateUInt32((UINT32)ExtendY).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT BorderEffect::GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept
{
    if (!source)
    {
        return E_INVALIDARG;
    }

    if (index == 0 && Source)
    {
        winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
        return S_OK;
    }

    return E_BOUNDS;
}

HRESULT BorderEffect::GetSourceCount(UINT* count) noexcept
{
    if (!count)
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

winrt::hstring BorderEffect::Name()
{
    return m_name;
}

void BorderEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// GaussianBlurEffect.h
struct GaussianBlurEffect : winrt::implements<GaussianBlurEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    wge::IGraphicsEffectSource Source;

    float BlurAmount = 3.0f;
    MY_D2D1_GAUSSIANBLUR_OPTIMIZATION Optimization = MY_D2D1_GAUSSIANBLUR_OPTIMIZATION_BALANCED;
    D2D1_BORDER_MODE BorderMode = D2D1_BORDER_MODE_SOFT;
private:
    winrt::hstring m_name = L"GaussianBlurEffect";
};

////////////////////////////////////////////////////////////////////////////////
// GaussianBlurEffect.cpp
HRESULT GaussianBlurEffect::GetEffectId(GUID* id) noexcept
{
    if (id == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1GaussianBlur;
    return S_OK;
}

HRESULT GaussianBlurEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (index == nullptr || mapping == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"BlurAmount")
    {
        *index = D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }
    else if (nameView == L"Optimization")
    {
        *index = D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }
    else if (nameView == L"BorderMode")
    {
        *index = D2D1_GAUSSIANBLUR_PROP_BORDER_MODE;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT GaussianBlurEffect::GetPropertyCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 3;
    return S_OK;
}

HRESULT GaussianBlurEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (value == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION:
            *value = wf::PropertyValue::CreateSingle(BlurAmount).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION:
            *value = wf::PropertyValue::CreateUInt32((UINT32)Optimization).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_GAUSSIANBLUR_PROP_BORDER_MODE:
            *value = wf::PropertyValue::CreateUInt32((UINT32)BorderMode).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT GaussianBlurEffect::GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept
{
    if (source == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    if (index == 0)
    {
        winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
        return S_OK;
    }
    else
    {
        return E_BOUNDS;
    }
}

HRESULT GaussianBlurEffect::GetSourceCount(UINT* count) noexcept
{
    if (count == nullptr) [[unlikely]]
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

winrt::hstring GaussianBlurEffect::Name()
{
    return m_name;
}

void GaussianBlurEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// ColorMatrixEffect.h
struct ColorMatrixEffect : winrt::implements<ColorMatrixEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, awge::IGraphicsEffectD2D1Interop>
{
public:
    // IGraphicsEffectD2D1Interop
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override;
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept override;
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override;
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept override;
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override;

    // IGraphicsEffect
    winrt::hstring Name();
    void Name(winrt::hstring name);

    wge::IGraphicsEffectSource Source{nullptr};

    // D2D1_MATRIX_5X4_F: 5 rows x 4 columns (20 floats), initialized to identity.
    float Matrix[20] = {
        1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1,
        0, 0, 0, 0,
    };

    uint32_t AlphaMode = D2D1_COLORMATRIX_ALPHA_MODE_PREMULTIPLIED;
    bool ClampOutput = false;
private:
    winrt::hstring m_name = L"ColorMatrixEffect";
};

////////////////////////////////////////////////////////////////////////////////
// ColorMatrixEffect.cpp
HRESULT ColorMatrixEffect::GetEffectId(GUID* id) noexcept
{
    if (!id)
    {
        return E_INVALIDARG;
    }

    *id = CLSID_D2D1ColorMatrix;
    return S_OK;
}

HRESULT ColorMatrixEffect::GetNamedPropertyMapping(LPCWSTR name, UINT* index, awge::GRAPHICS_EFFECT_PROPERTY_MAPPING* mapping) noexcept
{
    if (!index || !mapping)
    {
        return E_INVALIDARG;
    }

    const std::wstring_view nameView(name);
    if (nameView == L"ColorMatrix")
    {
        *index = D2D1_COLORMATRIX_PROP_COLOR_MATRIX;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    if (nameView == L"AlphaMode")
    {
        *index = D2D1_COLORMATRIX_PROP_ALPHA_MODE;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    if (nameView == L"ClampOutput")
    {
        *index = D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT;
        *mapping = awge::GRAPHICS_EFFECT_PROPERTY_MAPPING_DIRECT;

        return S_OK;
    }

    return E_INVALIDARG;
}

HRESULT ColorMatrixEffect::GetPropertyCount(UINT* count) noexcept
{
    if (!count)
    {
        return E_INVALIDARG;
    }

    *count = 3;
    return S_OK;
}

HRESULT ColorMatrixEffect::GetProperty(UINT index, winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>** value) noexcept try
{
    if (!value)
    {
        return E_INVALIDARG;
    }

    switch (index)
    {
        case D2D1_COLORMATRIX_PROP_COLOR_MATRIX:
            *value = wf::PropertyValue::CreateSingleArray(
                winrt::array_view<const float>(Matrix, Matrix + 20)
            ).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_COLORMATRIX_PROP_ALPHA_MODE:
            *value = wf::PropertyValue::CreateUInt32(AlphaMode).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        case D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT:
            *value = wf::PropertyValue::CreateBoolean(ClampOutput).as<winrt::impl::abi_t<winrt::Windows::Foundation::IPropertyValue>>().detach();
            break;

        default:
            return E_BOUNDS;
    }

    return S_OK;
}
catch (...)
{
    return winrt::to_hresult();
}

HRESULT ColorMatrixEffect::GetSource(UINT index, awge::IGraphicsEffectSource** source) noexcept
{
    if (!source)
    {
        return E_INVALIDARG;
    }

    if (index == 0 && Source)
    {
        winrt::copy_to_abi(Source, *reinterpret_cast<void**>(source));
        return S_OK;
    }

    return E_BOUNDS;
}

HRESULT ColorMatrixEffect::GetSourceCount(UINT* count) noexcept
{
    if (!count)
    {
        return E_INVALIDARG;
    }

    *count = 1;
    return S_OK;
}

winrt::hstring ColorMatrixEffect::Name()
{
    return m_name;
}

void ColorMatrixEffect::Name(winrt::hstring name)
{
    m_name = name;
}

////////////////////////////////////////////////////////////////////////////////
// XamlBlurBrush.cpp
XamlBlurBrush::XamlBlurBrush(UIElement element,
                             float blurAmount,
                             winrt::Windows::UI::Color tint,
                             std::optional<uint8_t> tintOpacity,
                             winrt::hstring tintThemeResourceKey,
                             std::optional<float> tintLuminosityOpacity,
                             std::optional<float> tintSaturation,
                             std::optional<float> noiseOpacity,
                             std::optional<float> noiseDensity,
                             std::optional<winrt::Windows::UI::Color> fallbackColor,
                             winrt::hstring fallbackThemeResourceKey) :
    m_compositor(wuxh::ElementCompositionPreview::GetElementVisual(element)
                     .Compositor()),
    m_blurAmount(blurAmount),
    m_tint(tint),
    m_tintOpacity(tintOpacity),
    m_tintThemeResourceKey(std::move(tintThemeResourceKey)),
    m_tintLuminosityOpacity(tintLuminosityOpacity),
    m_tintSaturation(tintSaturation),
    m_noiseOpacity(noiseOpacity),
    m_noiseDensity(noiseDensity),
    m_fallbackColor(fallbackColor),
    m_fallbackThemeResourceKey(std::move(fallbackThemeResourceKey))
{
    auto fe = element.try_as<FrameworkElement>();

    try {
        auto parent=Media::VisualTreeHelper::GetParent(element);
        auto parentFe=parent ? parent.try_as<FrameworkElement>() : nullptr;
        m_prismMain=parent && winrt::get_class_name(parent)==L"Taskbar.TaskbarBackground";
        m_prismPanel=quickSettings::shellHost && fe && fe.Name()==L"ControlCenterRegion";
        m_companion=parentFe && parentFe.Name()==L"CompanionRoot";
        DependencyObject node=element;
        for(int depth=0;depth<4 && node;++depth){
            auto named=node.try_as<FrameworkElement>();
            if(named && named.Name()==L"HoverFlyoutBackgroundControl"){
                m_prismPreview=true;
                if(Wh_GetIntSetting(L"Advanced.Diagnostics"))Wh_SetIntValue(L"PreviewGlassAttached",1);
                break;
            }
            node=Media::VisualTreeHelper::GetParent(node);
        }
    }catch(...){}
    auto createProxy = [&](winrt::hstring const& themeResourceKey)
        -> Media::SolidColorBrush
    {
        if (!fe)
        {
            return nullptr;
        }
        std::wstring xaml =
            L"<SolidColorBrush"
            L" xmlns=\"http://schemas.microsoft.com/winfx/2006/xaml/"
            L"presentation\""
            L" Color=\"{ThemeResource " +
            std::wstring(themeResourceKey) + L"}\"/>";
        try
        {
            return Markup::XamlReader::Load(winrt::hstring(xaml))
                .try_as<Media::SolidColorBrush>();
        }
        catch (winrt::hresult_error const& ex)
        {
            Wh_Log(L"Failed to create proxy brush: %08X", ex.code());
            return nullptr;
        }
    };

    static std::atomic<uint64_t> s_proxyCounter{0};

    if (!m_tintThemeResourceKey.empty())
    {
        if (auto proxyBrush = createProxy(m_tintThemeResourceKey))
        {
            auto proxyKey = winrt::hstring(
                L"__WhBlurProxy_" +
                std::to_wstring(++s_proxyCounter));
            fe.Resources().Insert(
                winrt::box_value(proxyKey), proxyBrush);
            m_proxyBrush = proxyBrush;
            m_weakProxyElement = winrt::make_weak(fe);
            m_proxyKey = proxyKey;
            Wh_Log(L"Tint proxy brush for %s inserted with key %s",
                   m_tintThemeResourceKey.c_str(),
                   proxyKey.c_str());
        }

        if (m_proxyBrush)
        {
            m_proxyBrush.RegisterPropertyChangedCallback(
                Media::SolidColorBrush::ColorProperty(),
                [weakThis = get_weak()](auto&&, auto&&)
                {
                    if (auto self = weakThis.get())
                    {
                        Wh_Log(L"Tint theme color changed");
                        self->RefreshBrush();
                    }
                });
        }
    }

    if (!m_fallbackThemeResourceKey.empty())
    {
        if (auto proxyBrush = createProxy(m_fallbackThemeResourceKey))
        {
            auto proxyKey = winrt::hstring(
                L"__WhBlurFallbackProxy_" +
                std::to_wstring(++s_proxyCounter));
            fe.Resources().Insert(
                winrt::box_value(proxyKey), proxyBrush);
            m_fallbackProxyBrush = proxyBrush;
            if (!m_weakProxyElement.get())
            {
                m_weakProxyElement = winrt::make_weak(fe);
            }
            m_fallbackProxyKey = proxyKey;
            Wh_Log(L"Fallback proxy brush for %s inserted with key %s",
                   m_fallbackThemeResourceKey.c_str(),
                   proxyKey.c_str());
        }

        if (m_fallbackProxyBrush)
        {
            m_fallbackProxyBrush.RegisterPropertyChangedCallback(
                Media::SolidColorBrush::ColorProperty(),
                [weakThis = get_weak()](auto&&, auto&&)
                {
                    if (auto self = weakThis.get())
                    {
                        Wh_Log(L"Fallback theme color changed");
                        self->RefreshBrush();
                    }
                });
        }
    }

    if (m_fallbackColor || !m_fallbackThemeResourceKey.empty())
    {
        m_dispatcher =
            winrt::Windows::System::DispatcherQueue::GetForCurrentThread();

        try
        {
            m_uiSettings = winrt::Windows::UI::ViewManagement::UISettings();
            auto dispatcher = m_dispatcher;
            m_advancedEffectsEnabledChangedToken =
                m_uiSettings.AdvancedEffectsEnabledChanged(
                    [weakThis = get_weak(), dispatcher](auto&&, auto&&)
                    {
                        dispatcher.TryEnqueue([weakThis]
                        {
                            if (auto self = weakThis.get())
                            {
                                Wh_Log(L"AdvancedEffectsEnabled changed");
                                self->RefreshBrush();
                            }
                        });
                    });
            m_energySaverStatusChangedToken =
                winrt::Windows::System::Power::PowerManager::
                    EnergySaverStatusChanged(
                        [weakThis = get_weak(), dispatcher](auto&&, auto&&)
                        {
                            dispatcher.TryEnqueue([weakThis]
                            {
                                if (auto self = weakThis.get())
                                {
                                    Wh_Log(L"EnergySaverStatus changed");
                                    self->RefreshBrush();
                                }
                            });
                        });
        }
        catch (winrt::hresult_error const& ex)
        {
            Wh_Log(L"Failed to register fallback state listeners: %08X",
                   ex.code());
        }

        // Watch HKLM\SYSTEM\CurrentControlSet\Control\Power for changes to
        // EnergySaverState. On Windows 11 24H2+ neither the WinRT
        // PowerManager.EnergySaverStatus property nor the Win32
        // GetSystemPowerStatus.SystemStatusFlag flag reliably reflects the
        // "Always use energy saver" setting; the registry value is the only
        // signal that updates in that case. The wait callback re-arms the
        // notification and posts a brush refresh on the UI thread.
        LONG regStatus = RegOpenKeyExW(
            HKEY_LOCAL_MACHINE,
            L"SYSTEM\\CurrentControlSet\\Control\\Power", 0, KEY_NOTIFY,
            &m_powerKey);
        if (regStatus == ERROR_SUCCESS)
        {
            m_regNotifyEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
            if (m_regNotifyEvent)
            {
                regStatus = RegNotifyChangeKeyValue(m_powerKey, FALSE,
                                                   REG_NOTIFY_CHANGE_LAST_SET,
                                                   m_regNotifyEvent, TRUE);
                if (regStatus == ERROR_SUCCESS)
                {
                    if (!RegisterWaitForSingleObject(
                            &m_regWaitHandle, m_regNotifyEvent,
                            OnEnergySaverRegistryChanged, this, INFINITE,
                            WT_EXECUTEINWAITTHREAD))
                    {
                        Wh_Log(L"RegisterWaitForSingleObject failed: %lu",
                               GetLastError());
                        m_regWaitHandle = nullptr;
                    }
                }
                else
                {
                    Wh_Log(L"RegNotifyChangeKeyValue failed: %ld", regStatus);
                    CloseHandle(m_regNotifyEvent);
                    m_regNotifyEvent = nullptr;
                    RegCloseKey(m_powerKey);
                    m_powerKey = nullptr;
                }
            }
            else
            {
                Wh_Log(L"CreateEvent failed: %lu", GetLastError());
                RegCloseKey(m_powerKey);
                m_powerKey = nullptr;
            }
        }
        else
        {
            Wh_Log(L"RegOpenKeyEx for Power key failed: %ld", regStatus);
        }
    }
}

void CALLBACK XamlBlurBrush::OnEnergySaverRegistryChanged(PVOID context,
                                                          BOOLEAN)
{
    auto* self = static_cast<XamlBlurBrush*>(context);

    // Re-arm before dispatching so a rapid second change isn't dropped.
    if (self->m_powerKey && self->m_regNotifyEvent)
    {
        RegNotifyChangeKeyValue(self->m_powerKey, FALSE,
                                REG_NOTIFY_CHANGE_LAST_SET,
                                self->m_regNotifyEvent, TRUE);
    }

    if (self->m_dispatcher)
    {
        auto weakThis = self->get_weak();
        self->m_dispatcher.TryEnqueue([weakThis]
        {
            if (auto strongThis = weakThis.get())
            {
                Wh_Log(L"Power registry key changed, refreshing brush");
                strongThis->RefreshBrush();
            }
        });
    }
}

XamlBlurBrush::~XamlBlurBrush()
{
    // Tear down the registry watch first so no more callbacks can fire while
    // we close the underlying handles.
    if (m_regWaitHandle)
    {
        UnregisterWaitEx(m_regWaitHandle, INVALID_HANDLE_VALUE);
        m_regWaitHandle = nullptr;
    }
    if (m_regNotifyEvent)
    {
        CloseHandle(m_regNotifyEvent);
        m_regNotifyEvent = nullptr;
    }
    if (m_powerKey)
    {
        RegCloseKey(m_powerKey);
        m_powerKey = nullptr;
    }

    if (m_uiSettings && m_advancedEffectsEnabledChangedToken.value)
    {
        try
        {
            m_uiSettings.AdvancedEffectsEnabledChanged(
                m_advancedEffectsEnabledChangedToken);
        }
        catch (...)
        {
            Wh_Log(L"Error %08X", winrt::to_hresult());
        }
    }

    if (m_energySaverStatusChangedToken.value)
    {
        try
        {
            winrt::Windows::System::Power::PowerManager::
                EnergySaverStatusChanged(m_energySaverStatusChangedToken);
        }
        catch (...)
        {
            Wh_Log(L"Error %08X", winrt::to_hresult());
        }
    }

    if (auto element = m_weakProxyElement.get())
    {
        try
        {
            if (!m_proxyKey.empty())
            {
                element.Resources().Remove(winrt::box_value(m_proxyKey));
            }
            if (!m_fallbackProxyKey.empty())
            {
                element.Resources().Remove(
                    winrt::box_value(m_fallbackProxyKey));
            }
        }
        catch (...)
        {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }
}

void XamlBlurBrush::OnConnected()
{
    if (!CompositionBrush())
    {
        RefreshThemeTint();
        RefreshFallbackColor();

        try {
            CompositionBrush(ShouldUseFallback() ? CreateFallbackBrush() : CreateEffectBrush());
        } catch(...) {
            CompositionBrush(CreateFallbackBrush());
        }
    }
}

wuc::CompositionBrush XamlBlurBrush::CreateFallbackBrush()
{
    return m_compositor.CreateColorBrush(m_fallbackColor.value_or(m_tint));
}

// The effect operates on the live Composition backdrop in logical pixels, applied
// before the taskbar icons are drawn. No screen capture or wallpaper copy.
namespace prismLens {
using Source=wge::IGraphicsEffectSource;
inline auto over(Source a,Source b,D2D1_COMPOSITE_MODE mode){
    auto c=winrt::make_self<CompositeEffect>();c->Mode=mode;
    c->Sources.push_back(a);c->Sources.push_back(b);return c;
}
inline PCWSTR StatusKey(prismMaterial::Role role) noexcept {
    return role==prismMaterial::Role::QuickSettings?L"QuickSettingsLens":
           role==prismMaterial::Role::Preview?L"PreviewLens":L"Lens";
}
inline PCWSTR RadiusKey(prismMaterial::Role role) noexcept {
    return role==prismMaterial::Role::QuickSettings?L"QuickSettingsLensMaskRadius":
           role==prismMaterial::Role::Preview?L"PreviewLensMaskRadius":L"LensMaskRadius";
}
inline PCWSTR FailureKey(prismMaterial::Role role) noexcept {
    return role==prismMaterial::Role::QuickSettings?L"QuickSettingsLensFailure":
           role==prismMaterial::Role::Preview?L"PreviewLensFailure":L"LensFailure";
}
inline void record(PCWSTR text,prismMaterial::Role role) noexcept {
    if(Wh_GetIntSetting(L"Advanced.Diagnostics")) Wh_SetStringValue(StatusKey(role),text);
}
// Keep recent geometry maps across settings reloads. A live effect retains
// its own brush even when a previous recipe leaves this UI-thread cache.
struct SurfaceCache {
    static constexpr size_t capacity=16;
    using Brush=wuc::CompositionSurfaceBrush;
    std::list<std::pair<std::wstring,Brush>> entries;
    uint64_t hits=0,misses=0;
    Brush lookup(PCWSTR key){
        for(auto it=entries.begin();it!=entries.end();++it){
            if(it->first!=key)continue;
            entries.splice(entries.begin(),entries,it);
            ++hits;
            return it->second;
        }
        return nullptr;
    }
    void remember(PCWSTR key,Brush const& brush){
        entries.emplace_front(key,brush);
        if(entries.size()>capacity)entries.pop_back();
        ++misses;
    }
    void clear() noexcept {
        entries.clear();
        hits=misses=0;
    }
};
thread_local SurfaceCache fieldCache;
inline void resetCache() noexcept {
    fieldCache.clear();
}
inline void reportCache(prismMaterial::Role role) noexcept {
    if(!Wh_GetIntSetting(L"Advanced.Diagnostics"))return;
    wchar_t text[160];
    swprintf_s(text,L"Hits=%llu Misses=%llu Entries=%zu",
        (unsigned long long)fieldCache.hits,(unsigned long long)fieldCache.misses,
        fieldCache.entries.size());
    Wh_SetStringValue(role==prismMaterial::Role::QuickSettings?L"MaterialCacheQuickSettings":
                      role==prismMaterial::Role::Preview?L"MaterialCachePreview":L"MaterialCacheDock",text);
}
// Two geometry maps. One packs coverage (G) and rim light (B). The other
// holds independent RGB sampling weights. XAML scales both with the Dock.
// No pixel in this texture comes from the desktop.
static wuc::CompositionSurfaceBrush field(wuc::Compositor const& compositor,
                                         int w,int h,int refraction,int dispersion,
                                         int corner,bool spectral){
    wchar_t cacheKey[128];
    const auto compositorId=static_cast<unsigned long long>(
        reinterpret_cast<uintptr_t>(winrt::get_abi(compositor)));
    swprintf_s(cacheKey,L"%llx:%d:%d:%d:%d:%d",compositorId,w,h,refraction,
        spectral?dispersion:-1,corner);
    if(auto hit=fieldCache.lookup(cacheKey))return hit;
    const float gain=std::clamp(refraction,1,100)*.01f;
    const float radius=float(corner);
    const float chroma=spectral?float(dispersion)*.01f:-1.f;
    constexpr int head=sizeof(BITMAPFILEHEADER)+sizeof(BITMAPINFOHEADER);
    std::vector<BYTE> bytes(head+w*h*4);
    BITMAPFILEHEADER fh{};fh.bfType=0x4d42;fh.bfSize=bytes.size();fh.bfOffBits=head;
    BITMAPINFOHEADER ih{};ih.biSize=sizeof(ih);ih.biWidth=w;ih.biHeight=h;
    ih.biPlanes=1;ih.biBitCount=32;ih.biSizeImage=w*h*4;
    memcpy(bytes.data(),&fh,sizeof(fh));memcpy(bytes.data()+sizeof(fh),&ih,sizeof(ih));
    auto ramp=[](float t){return std::clamp(t,0.f,1.f);};
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        float dx=radius-.5f-std::min(x,w-1-x),dy=radius-.5f-std::min(y,h-1-y);
        float d=radius-(dx>0&&dy>0?std::sqrt(dx*dx+dy*dy):std::max(dx,dy));
        int i=head+4*(w*y+x);
        if(chroma<0){
            float a=ramp((10.5f-d)/7.f);
            float shine=ramp(1.f-d/6.5f);
            bytes[i]=BYTE((y<h/2?66:48)*shine*shine*ramp(gain*1.25f));
            bytes[i+1]=BYTE(255*a*a*(3-2*a)*ramp(gain*1.36f));
        }else{
            // Model dispersion as slightly different refractive indices.
            // The nonzero floor avoids dividing by zero on a dark rim.
            for(int c=0;c<3;c++){
                float shift=(c-1)*chroma*(1.2f+gain*1.45f);
                float u=ramp((d-4.5f-gain*5.f+shift)/6.5f);
                bytes[i+c]=BYTE(2+253*u*u*u);
            }
        }
        bytes[i+3]=255;
    }
    winrt::com_ptr<IStream> mem;
    mem.attach(SHCreateMemStream(bytes.data(),static_cast<UINT>(bytes.size())));
    if(!mem)throw winrt::hresult_error(E_OUTOFMEMORY);
    winrt::Windows::Storage::Streams::IRandomAccessStream stream{nullptr};
    winrt::check_hresult(CreateRandomAccessStreamOverStream(mem.get(),BSOS_DEFAULT,winrt::guid_of<decltype(stream)>(),winrt::put_abi(stream)));
    auto brush=compositor.CreateSurfaceBrush(Media::LoadedImageSurface::StartLoadFromStream(stream));
    brush.Stretch(wuc::CompositionStretch::Fill);
    fieldCache.remember(cacheKey,brush);
    return brush;
}
wuc::CompositionBrush create(wuc::Compositor const& compositor,wuc::CompositionBackdropBrush const& scene,
                             Source base,Source tint,prismMaterial::Role role) noexcept {
    unsigned stage=0;
    try {
        const auto current=prismMaterial::ReadRecipe(role);
        const auto& recipe=current.recipe;
        if(Wh_GetIntSetting(L"Advanced.Diagnostics")){
            const auto radiusText=std::to_wstring(recipe.corner);
            Wh_SetStringValue(RadiusKey(role),radiusText.c_str());
        }
        const bool quick=role==prismMaterial::Role::QuickSettings;
        const bool preview=role==prismMaterial::Role::Preview;
        const int width=quick?360:preview?512:1000;
        const int height=quick?390:preview?240:44;
        // Apply a spatial bias BEFORE the low-pass filter. The kernel
        // centroid moves away from the nearest edge as the mask rises.
        auto weights=field(compositor,width,height,recipe.refraction,recipe.dispersion,
                           recipe.corner,false);
        auto cover=winrt::make_self<ColorMatrixEffect>();
        cover->Name(L"Coverage");
        cover->Source=wuc::CompositionEffectSourceParameter(L"Rim");
        std::fill_n(cover->Matrix,20,0.f);
        cover->AlphaMode=D2D1_COLORMATRIX_ALPHA_MODE_STRAIGHT;
        cover->Matrix[7]=1.f;
        auto spectrum=field(compositor,width,height,recipe.refraction,recipe.dispersion,
                            recipe.corner,true);
        reportCache(role);
        auto blend=[](Source a, Source b,D2D1_BLEND_MODE mode){
            auto c=over(a,b,D2D1_COMPOSITE_MODE_SOURCE_OVER);
            c->Blend=mode;return c;
        };
        stage=10;
        auto feed=blend(wuc::CompositionEffectSourceParameter(L"backdrop"),wuc::CompositionEffectSourceParameter(L"Spectrum"),D2D1_BLEND_MODE_MULTIPLY);
        feed->Name(L"Field");
        auto bent=winrt::make_self<GaussianBlurEffect>();
        bent->BlurAmount=6.2f;
        bent->Name(L"Deflect");
        bent->BorderMode=D2D1_BORDER_MODE_HARD;
        bent->Source=*feed;
        auto energy=winrt::make_self<GaussianBlurEffect>();
        energy->Name(L"Energy");
        energy->BlurAmount=bent->BlurAmount;
        energy->BorderMode=D2D1_BORDER_MODE_HARD;
        energy->Source=wuc::CompositionEffectSourceParameter(L"Spectrum");
        stage=14;
        auto energyMap=compositor.CreateEffectFactory(*energy).CreateBrush();
        energyMap.SetSourceParameter(L"Spectrum",spectrum);
        // Per channel: G(scene * weight) / G(weight). The Composition
        // division mode uses the second input as the numerator.
        auto normalize=blend(wuc::CompositionEffectSourceParameter(L"Norm"),*bent,D2D1_BLEND_MODE_DIVISION);
        normalize->Name(L"Normalize");
        auto patch=over(*cover,*normalize,D2D1_COMPOSITE_MODE_SOURCE_IN);
        patch->Name(L"RimSample");
        auto mix=over(base,*patch,D2D1_COMPOSITE_MODE_SOURCE_OVER);
        mix->Name(L"Mix");
        auto final=over(*mix,tint,D2D1_COMPOSITE_MODE_SOURCE_OVER);
        auto light=winrt::make_self<ColorMatrixEffect>();
        light->Name(L"Fresnel");
        light->Source=wuc::CompositionEffectSourceParameter(L"Rim");
        std::fill_n(light->Matrix,20,0.f);
        // Soften the reflected band inside the Dock's single outline.
        light->Matrix[11]=role==prismMaterial::Role::Dock ? .45f : 1.f;
        light->Matrix[16]=.90f;light->Matrix[17]=.96f;light->Matrix[18]=1.f;
        final->Sources.push_back(*light);
        stage=21;
        bool glint=true;
        wuc::CompositionEffectFactory factory{nullptr};
        try{factory=compositor.CreateEffectFactory(*final);winrt::check_hresult(factory.ExtendedError());}
        catch(...){
            // Retain the optical path on builds with a tighter graph budget.
            final->Sources.pop_back();glint=false;
            factory=compositor.CreateEffectFactory(*final);
        }
        winrt::check_hresult(factory.ExtendedError());
        stage=22;auto brush=factory.CreateBrush();
        stage=23;brush.SetSourceParameter(L"backdrop",scene);
        stage=26;brush.SetSourceParameter(L"Rim",weights);
        stage=27;
        brush.SetSourceParameter(L"Spectrum",spectrum);
        brush.SetSourceParameter(L"Norm",energyMap);
        if(Wh_GetIntSetting(L"Advanced.Diagnostics"))Wh_SetStringValue(FailureKey(role),L"");
        const bool chromatic=recipe.chromatic;
        record(glint?(chromatic?L"Active=1 Rounded=1 Glint=1 RGB=1":L"Active=1 Rounded=1 Glint=1 RGB=0"):
                     (chromatic?L"Active=1 Rounded=1 Glint=0 RGB=1":L"Active=1 Rounded=1 Glint=0 RGB=0"),role);
        return brush;
    }catch(...){
        auto err=winrt::to_hresult();
        if(Wh_GetIntSetting(L"Advanced.Diagnostics")) Wh_SetStringValue(FailureKey(role),winrt::to_message().c_str());
        wchar_t msg[120];swprintf_s(msg,L"Active=0 Stage=%u Error=%08X",stage,(unsigned)err);record(msg,role);
        Wh_Log(L"Prism optical fallback: %s",msg);
        return nullptr;
    }
}
} // namespace prismLens

// The taskbar uses a separate refracted image over a blurred center. Here the
// same RGB weighting biases the menu's existing blur. Only one blur samples
// the live desktop. The normalization brush only sees a static geometry mask.
namespace startLens {
using Source = wge::IGraphicsEffectSource;
thread_local prismLens::SurfaceCache weightCache;
inline void resetCache() noexcept {
    weightCache.clear();
}
inline void reportCache() noexcept {
    if(!Wh_GetIntSetting(L"Advanced.Diagnostics"))return;
    wchar_t text[160];
    swprintf_s(text,L"Hits=%llu Misses=%llu Entries=%zu",
        (unsigned long long)weightCache.hits,(unsigned long long)weightCache.misses,
        weightCache.entries.size());
    Wh_SetStringValue(L"MaterialCacheStart",text);
}
Source blend(Source a, Source b, D2D1_BLEND_MODE mode, PCWSTR name) {
    auto effect=winrt::make_self<CompositeEffect>();
    effect->Blend=mode;
    effect->Name(name);
    effect->Sources={a,b};
    return *effect;
}
wuc::CompositionSurfaceBrush weights(wuc::Compositor const& compositor,
                                      bool companion, float amount,
                                      prismMaterial::Recipe const& recipe) {
    // Two logical pixels per texel. XAML stretches the map with the panel.
    const int w=companion?139:417, h=432;
    wchar_t cacheKey[128];
    const auto compositorId=static_cast<unsigned long long>(
        reinterpret_cast<uintptr_t>(winrt::get_abi(compositor)));
    swprintf_s(cacheKey,L"%llx:%d:%d:%d:%d",compositorId,w,
        recipe.refraction,recipe.dispersion,recipe.corner);
    if(auto hit=weightCache.lookup(cacheKey))return hit;
    constexpr int head=sizeof(BITMAPFILEHEADER)+sizeof(BITMAPINFOHEADER);
    std::vector<BYTE> data(head+4*w*h,255);
    BITMAPFILEHEADER file{};
    file.bfType=0x4d42; file.bfSize=data.size(); file.bfOffBits=head;
    BITMAPINFOHEADER info{};
    info.biSize=sizeof(info); info.biWidth=w; info.biHeight=h;
    info.biPlanes=1; info.biBitCount=32; info.biSizeImage=w*h*4;
    memcpy(data.data(),&file,sizeof(file));
    memcpy(data.data()+sizeof(file),&info,sizeof(info));
    const float r=float(recipe.corner);
    const float chroma=float(recipe.dispersion)*.01f;
    for(int y=0;y<h;y++){
        float dy=r-1-2*std::min(y,h-1-y);
        for(int x=0;x<w;x++){
            if(dy<0 && x==16) x=w-16;
            float dx=r-1-2*std::min(x,w-1-x);
            float d=r-(dx>0 && dy>0?std::sqrt(dx*dx+dy*dy):std::max(dx,dy));
            for(int c=0;c<3;c++){
                float shift=(c-1)*chroma*(1.2f+amount*1.45f);
                float t=std::clamp((d-3.f-amount*4.f+shift)/8.f,0.f,1.f);
                data[head+4*(y*w+x)+c]=BYTE(255-234*amount*(1-t*t*t));
            }
        }
    }
    winrt::com_ptr<IStream> memory;
    memory.attach(SHCreateMemStream(data.data(),static_cast<UINT>(data.size())));
    if(!memory)throw winrt::hresult_error(E_OUTOFMEMORY);
    winrt::Windows::Storage::Streams::IRandomAccessStream stream{nullptr};
    winrt::check_hresult(CreateRandomAccessStreamOverStream(memory.get(),BSOS_DEFAULT,
                         winrt::guid_of<decltype(stream)>(),winrt::put_abi(stream)));
    auto brush=compositor.CreateSurfaceBrush(Media::LoadedImageSurface::StartLoadFromStream(stream));
    brush.Stretch(wuc::CompositionStretch::Fill);
    weightCache.remember(cacheKey,brush);
    return brush;
}

wuc::CompositionBrush create(wuc::Compositor const& compositor,
                            wuc::CompositionBackdropBrush const& scene,
                            GaussianBlurEffect& blur, ColorMatrixEffect& saturation,
                            CompositeEffect& final, bool companion) noexcept {
    unsigned stage=0;
    const auto current=prismMaterial::ReadRecipe(companion?prismMaterial::Role::StartCompanion:prismMaterial::Role::StartMain);
    const auto& recipe=current.recipe;
    float amount=float(recipe.refraction)*.01f;
    if(amount==0 || blur.BlurAmount==0)return nullptr;
    auto input=blur.Source;
    auto original=saturation.Source;
    auto border=blur.BorderMode;
    try {
        stage=1;
        auto mask=weights(compositor,companion,amount,recipe);
        reportCache();
        stage=2;
        auto weight=wuc::CompositionEffectSourceParameter(L"Weight");
        auto norm=winrt::make_self<GaussianBlurEffect>();
        norm->Source=weight;
        norm->BlurAmount=blur.BlurAmount;
        norm->BorderMode=D2D1_BORDER_MODE_HARD;
        auto energy=compositor.CreateEffectFactory(*norm).CreateBrush();
        energy.SetSourceParameter(L"Weight",mask);
        stage=3;
        blur.Source=blend(input,weight,D2D1_BLEND_MODE_MULTIPLY,L"Field");
        blur.BorderMode=D2D1_BORDER_MODE_HARD;
        saturation.Source=blend(wuc::CompositionEffectSourceParameter(L"Energy"),
                                original,D2D1_BLEND_MODE_DIVISION,L"Normalize");
        stage=4;
        auto factory=compositor.CreateEffectFactory(final);
        winrt::check_hresult(factory.ExtendedError());
        stage=5;
        auto brush=factory.CreateBrush();
        brush.SetSourceParameter(L"backdrop",scene);
        brush.SetSourceParameter(L"Weight",mask);
        brush.SetSourceParameter(L"Energy",energy);
        return brush;
    }catch(...){
        auto hr=winrt::to_hresult();
        blur.Source=input;
        blur.BorderMode=border;
        saturation.Source=original;
        Wh_Log(L"Start glass: regular blur fallback %08X",hr);
        return nullptr;
    }
}
} // namespace startLens


wuc::CompositionBrush XamlBlurBrush::CreateEffectBrush()
{
    auto backdropBrush = m_compositor.CreateBackdropBrush();

    // Rec. 709 luma coefficients, used for saturation and luminosity.
    constexpr float kLumaR = 0.2126f;
    constexpr float kLumaG = 0.7152f;
    constexpr float kLumaB = 0.0722f;

    // 1. Blur
    auto blurEffect = winrt::make_self<GaussianBlurEffect>();
    blurEffect->Source = wuc::CompositionEffectSourceParameter(L"backdrop");
    blurEffect->BlurAmount = m_blurAmount;
    blurEffect->Name(L"BlurEffect");

    wge::IGraphicsEffectSource topOfStack = *blurEffect;

    winrt::com_ptr<ColorMatrixEffect> satMatrix;
    if (m_tintSaturation && *m_tintSaturation != 1.0f)
    {
        float s = std::max(*m_tintSaturation, 0.0f);
        float invS = 1.0f - s;

        satMatrix = winrt::make_self<ColorMatrixEffect>();
        satMatrix->Source = topOfStack;

        // Standard saturation matrix: lerp between luminance and identity.
        auto& m = satMatrix->Matrix;
        m[0]  = invS * kLumaR + s; m[1]  = invS * kLumaR;     m[2]  = invS * kLumaR;     m[3]  = 0.0f;
        m[4]  = invS * kLumaG;     m[5]  = invS * kLumaG + s; m[6]  = invS * kLumaG;     m[7]  = 0.0f;
        m[8]  = invS * kLumaB;     m[9]  = invS * kLumaB;     m[10] = invS * kLumaB + s; m[11] = 0.0f;
        m[12] = 0.0f;              m[13] = 0.0f;              m[14] = 0.0f;              m[15] = 1.0f;

        satMatrix->Name(L"SaturationEffect");
        topOfStack = *satMatrix;
    }

    // 3. Luminosity (optional) - shifts pixel luminance towards the tint's
    // luminance, blended by the opacity factor.
    if (m_tintLuminosityOpacity && *m_tintLuminosityOpacity > 0.0f)
    {
        float op = std::clamp(*m_tintLuminosityOpacity, 0.0f, 1.0f);

        float tintLum = (m_tint.R / 255.0f) * kLumaR +
                        (m_tint.G / 255.0f) * kLumaG +
                        (m_tint.B / 255.0f) * kLumaB;

        auto lumMatrix = winrt::make_self<ColorMatrixEffect>();
        lumMatrix->Source = topOfStack;

        auto& m = lumMatrix->Matrix;
        m[0]  = 1.0f - (kLumaR * op); m[1]  = -(kLumaR * op);       m[2]  = -(kLumaR * op);       m[3]  = 0.0f;
        m[4]  = -(kLumaG * op);       m[5]  = 1.0f - (kLumaG * op); m[6]  = -(kLumaG * op);       m[7]  = 0.0f;
        m[8]  = -(kLumaB * op);       m[9]  = -(kLumaB * op);       m[10] = 1.0f - (kLumaB * op); m[11] = 0.0f;
        m[12] = 0.0f;                 m[13] = 0.0f;                 m[14] = 0.0f;                 m[15] = 1.0f;
        m[16] = tintLum * op;         m[17] = tintLum * op;         m[18] = tintLum * op;         m[19] = 0.0f;

        lumMatrix->Name(L"LuminosityBlend");
        topOfStack = *lumMatrix;
    }

    // 4. Noise overlay (optional) - procedural tiled noise with adjustable
    // density and opacity.
    wuc::CompositionSurfaceBrush noiseBrush{nullptr};
    if (m_noiseOpacity && *m_noiseOpacity > 0.0f)
    {
        float density = m_noiseDensity.value_or(1.0f);

        auto stream = CreateNoiseStream(density);
        auto surface =
            Media::LoadedImageSurface::StartLoadFromStream(stream);
        noiseBrush = m_compositor.CreateSurfaceBrush(surface);
        noiseBrush.Stretch(wuc::CompositionStretch::None);

        // Tile via border effect (wrap mode).
        auto borderEffect = winrt::make_self<BorderEffect>();
        borderEffect->Source =
            wuc::CompositionEffectSourceParameter(L"NoiseSource");

        // Scale all channels by opacity for premultiplied blending.
        float nOp = std::clamp(*m_noiseOpacity, 0.0f, 1.0f);

        auto opacityEffect = winrt::make_self<ColorMatrixEffect>();
        opacityEffect->Source = *borderEffect;
        // Matrix: Scale all channels by opacity (for premultiplied blending).
        opacityEffect->Matrix[0] = nOp;
        opacityEffect->Matrix[5] = nOp;
        opacityEffect->Matrix[10] = nOp;
        opacityEffect->Matrix[15] = nOp;
        opacityEffect->Name(L"NoiseOpacityEffect");

        // Composite noise over the current stack.
        auto noiseComposite = winrt::make_self<CompositeEffect>();
        noiseComposite->Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
        noiseComposite->Sources.push_back(topOfStack);
        noiseComposite->Sources.push_back(*opacityEffect);
        noiseComposite->Name(L"NoiseComposite");
        topOfStack = *noiseComposite;
    }

    // 5. Tint (flood color composited over the stack).
    auto floodEffect = winrt::make_self<FloodEffect>();
    floodEffect->Color = m_tint;
    floodEffect->Name(L"FloodEffect");

    auto compositeEffect = winrt::make_self<CompositeEffect>();
    compositeEffect->Mode = D2D1_COMPOSITE_MODE_SOURCE_OVER;
    compositeEffect->Sources.push_back(topOfStack);
    compositeEffect->Sources.push_back(*floodEffect);

    if(m_prismMain || m_prismPanel || m_prismPreview){
        const auto lensRole=m_prismPanel?prismMaterial::Role::QuickSettings:m_prismPreview?prismMaterial::Role::Preview:prismMaterial::Role::Dock;
        int amount=prismMaterial::ReadRecipe(lensRole).recipe.refraction;
        if(amount>0){
            if(auto lens=prismLens::create(m_compositor,backdropBrush,topOfStack,*floodEffect,lensRole))return lens;
        }else prismLens::record(L"Active=0 Disabled=1",lensRole);
    }
    if(satMatrix && prismConfig::host==prismConfig::Host::StartMenu){
        if(auto glass=startLens::create(m_compositor,backdropBrush,*blurEffect,*satMatrix,*compositeEffect,m_companion))return glass;
    }
    auto factory = m_compositor.CreateEffectFactory(*compositeEffect);
    auto brush = factory.CreateBrush();

    brush.SetSourceParameter(L"backdrop", backdropBrush);

    // Bind the noise brush if we created one.
    if (noiseBrush)
    {
        brush.SetSourceParameter(L"NoiseSource", noiseBrush);
    }

    return brush;
}

void XamlBlurBrush::OnDisconnected()
{
    if (const auto brush = CompositionBrush())
    {
        brush.Close();
        CompositionBrush(nullptr);
    }
}

void XamlBlurBrush::RefreshThemeTint()
{
    if (!m_proxyBrush)
    {
        return;
    }

    m_tint = m_proxyBrush.Color();
    if (m_tintOpacity)
    {
        m_tint.A = *m_tintOpacity;
    }
}

void XamlBlurBrush::RefreshFallbackColor()
{
    if (!m_fallbackProxyBrush)
    {
        return;
    }

    m_fallbackColor = m_fallbackProxyBrush.Color();
}

bool XamlBlurBrush::ShouldUseFallback() const
{
    if (!m_fallbackColor && m_fallbackThemeResourceKey.empty())
    {
        return false;
    }

    // The HKLM\SYSTEM\CurrentControlSet\Control\Power\EnergySaverState value
    // is the only signal that consistently reflects "Always use energy saver"
    // on Windows 11 24H2+; the WinRT and Win32 power-status APIs can stay
    // stuck in the off state on those builds. 1 = enabled, 2 = disabled.
    bool energySaverActive = false;
    HKEY key{};
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                      L"SYSTEM\\CurrentControlSet\\Control\\Power", 0,
                      KEY_QUERY_VALUE, &key) == ERROR_SUCCESS)
    {
        DWORD value = 0;
        DWORD type = 0;
        DWORD size = sizeof(value);
        if (RegQueryValueExW(key, L"EnergySaverState", nullptr, &type,
                             reinterpret_cast<LPBYTE>(&value),
                             &size) == ERROR_SUCCESS &&
            type == REG_DWORD)
        {
            energySaverActive = (value == 1);
        }
        RegCloseKey(key);
    }

    // Backup for older Windows where the registry value above isn't populated.
    if (!energySaverActive)
    {
        SYSTEM_POWER_STATUS powerStatus{};
        if (GetSystemPowerStatus(&powerStatus) &&
            powerStatus.SystemStatusFlag != 0)
        {
            energySaverActive = true;
        }
    }

    bool advancedEffectsOff = false;
    if (m_uiSettings)
    {
        try
        {
            advancedEffectsOff = !m_uiSettings.AdvancedEffectsEnabled();
        }
        catch (...)
        {
            Wh_Log(L"AdvancedEffectsEnabled query failed: %08X",
                   winrt::to_hresult());
        }
    }

    return energySaverActive || advancedEffectsOff;
}

void XamlBlurBrush::RefreshBrush()
{
    if (const auto brush = CompositionBrush())
    {
        brush.Close();
        CompositionBrush(nullptr);
        OnConnected();
    }
}

// clang-format on
////////////////////////////////////////////////////////////////////////////////

// Helper functions for tracking, caching and retrying remote image loads.

// Reports true if the query itself fails, as a retry which turns out to be
// pointless is harmless, while skipping a necessary one leaves images missing.
bool HasInternetAccess() {
    try {
        auto profile = winrt::Windows::Networking::Connectivity::
            NetworkInformation::GetInternetConnectionProfile();
        return profile && profile.GetNetworkConnectivityLevel() ==
                              winrt::Windows::Networking::Connectivity::
                                  NetworkConnectivityLevel::InternetAccess;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return true;
    }
}

// The folder the remote images are cached in, empty if it's not available, in
// which case images are only ever loaded from their remote source.
const std::filesystem::path& GetImageCacheDir() {
    static const std::filesystem::path dir = []() -> std::filesystem::path {
        WCHAR storagePathBuffer[MAX_PATH];
        if (!Wh_GetModStoragePath(storagePathBuffer,
                                  ARRAYSIZE(storagePathBuffer))) {
            Wh_Log(L"Wh_GetModStoragePath failed");
            return std::filesystem::path();
        }

        auto path = std::filesystem::path{storagePathBuffer} / L"images";

        std::error_code ec;
        std::filesystem::create_directories(path, ec);
        if (!std::filesystem::is_directory(path, ec)) {
            Wh_Log(L"Failed to create %s", path.c_str());
            return std::filesystem::path();
        }

        return path;
    }();

    return dir;
}

// The cached copy of a remote image, named uniquely after its URL. Empty when
// there's no cache folder. The extension of the URL is kept so that the folder
// can be looked through.
std::filesystem::path ImageCachePath(std::wstring_view url) {
    const auto& cacheDir = GetImageCacheDir();
    if (cacheDir.empty()) {
        return std::filesystem::path();
    }

    // FNV-1a; one mod's folder, so an unlikely collision is good enough.
    uint64_t hash = 14695981039346656037ULL;
    for (wchar_t c : url) {
        hash ^= (uint16_t)c;
        hash *= 1099511628211ULL;
    }

    WCHAR hashString[17];
    swprintf_s(hashString, L"%016llx", hash);

    std::wstring name = hashString;

    auto urlPath = url.substr(0, url.find_first_of(L"?#"));
    auto extension = std::filesystem::path(urlPath).extension().native();
    if (extension.length() >= 2 && extension.length() <= 5 &&
        std::all_of(extension.begin() + 1, extension.end(), [](wchar_t c) {
            return (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') ||
                   (c >= L'0' && c <= L'9');
        })) {
        name += extension;
    }

    return cacheDir / name;
}

// XAML loads a local image through a file URI.
winrt::Windows::Foundation::Uri ImageCacheFileUri(
    const std::filesystem::path& path) {
    // Room for every character to be escaped, plus the scheme.
    std::wstring uri(path.native().size() * 3 + 16, L'\0');

    DWORD uriLength = (DWORD)uri.size();
    HRESULT hr = UrlCreateFromPath(path.c_str(), uri.data(), &uriLength, 0);
    if (FAILED(hr)) {
        Wh_Log(L"UrlCreateFromPath returned 0x%08X", hr);
        return nullptr;
    }

    uri.resize(uriLength);

    try {
        return winrt::Windows::Foundation::Uri(uri);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return nullptr;
    }
}

// The time since a file was written.
ULONGLONG FileAgeMs(std::filesystem::file_time_type writeTime) {
    auto age = std::filesystem::file_time_type::clock::now() - writeTime;

    // A file stamped in the future, e.g. after a clock change, is brand new.
    if (age.count() <= 0) {
        return 0;
    }

    return std::chrono::duration_cast<std::chrono::milliseconds>(age).count();
}

// The time since a file was written, nullopt if there's no such file.
std::optional<ULONGLONG> FileAgeMs(const std::filesystem::path& path) {
    std::error_code ec;
    auto writeTime = std::filesystem::last_write_time(path, ec);
    if (ec) {
        return std::nullopt;
    }

    return FileAgeMs(writeTime);
}

void TouchFile(const std::filesystem::path& path) {
    std::error_code ec;
    std::filesystem::last_write_time(
        path, std::filesystem::file_time_type::clock::now(), ec);
}

// Removes the files which haven't been stamped for a long time, which is what
// becomes of a theme's images once it's out of use, and of what an interrupted
// download leaves behind.
void SweepImageCache() {
    const auto& cacheDir = GetImageCacheDir();
    if (cacheDir.empty()) {
        return;
    }

    Wh_Log(L"Sweeping the image cache");

    try {
        std::error_code ec;
        for (const auto& entry :
             std::filesystem::directory_iterator(cacheDir, ec)) {
            if (!entry.is_regular_file(ec)) {
                continue;
            }

            auto writeTime = entry.last_write_time(ec);
            if (ec || FileAgeMs(writeTime) < kImageCacheMaxUnusedMs) {
                continue;
            }

            Wh_Log(L"Removing unused cached image: %s",
                   entry.path().filename().c_str());
            std::filesystem::remove(entry.path(), ec);
        }
    } catch (const std::exception& ex) {
        Wh_Log(L"Error sweeping the image cache: %S", ex.what());
    }
}

// Via a temporary file, so that a partial or failed response, which the engine
// writes before the status code is known, never becomes the cached image.
void DownloadImage(const std::wstring& url) {
    auto cachePath = ImageCachePath(url);
    if (cachePath.empty()) {
        return;
    }

    auto tempPath = cachePath;
    tempPath += L".tmp" + std::to_wstring(GetCurrentProcessId());

    bool succeeded = false;

    WH_GET_URL_CONTENT_OPTIONS options{
        .optionsSize = sizeof(options),
        .targetFilePath = tempPath.c_str(),
    };

    if (const WH_URL_CONTENT* urlContent =
            Wh_GetUrlContent(url.c_str(), &options)) {
        if (urlContent->statusCode == 200) {
            succeeded = true;
        } else {
            Wh_Log(L"Wh_GetUrlContent returned %d", urlContent->statusCode);
        }

        Wh_FreeUrlContent(urlContent);
    } else {
        Wh_Log(L"Wh_GetUrlContent failed");
    }

    std::error_code ec;

    if (succeeded) {
        auto size = std::filesystem::file_size(tempPath, ec);
        if (ec || size == 0) {
            Wh_Log(L"No downloaded file to move into place");
            succeeded = false;
        }
    }

    if (succeeded) {
        std::filesystem::rename(tempPath, cachePath, ec);
        if (ec) {
            // Another process can be reading it.
            Wh_Log(L"Failed to move %s into place", tempPath.c_str());
        }
    }

    std::filesystem::remove(tempPath, ec);
}

void ProcessImageDownloads() {
    for (;;) {
        std::wstring url;

        {
            std::lock_guard<std::mutex> lock(g_imageDownloadMutex);

            if (g_imageDownloadStopping || g_imageDownloadQueue.empty()) {
                g_imageDownloadRunning = false;
                return;
            }

            url = std::move(g_imageDownloadQueue.front());
            g_imageDownloadQueue.pop_front();
        }

        if (url.empty()) {
            SweepImageCache();
            continue;
        }

        Wh_Log(L"Downloading image: %s", url.c_str());
        DownloadImage(url);

        std::lock_guard<std::mutex> lock(g_imageDownloadMutex);
        g_imageDownloadUrls.erase(url);
    }
}

// Must be called with g_imageDownloadMutex held, with the job it's for already
// queued.
void SubmitImageDownloadWork() {
    if (g_imageDownloadRunning) {
        return;
    }

    if (!g_imageDownloadWork) {
        g_imageDownloadWork =
            CreateThreadpoolWork([](PTP_CALLBACK_INSTANCE, PVOID,
                                    PTP_WORK) { ProcessImageDownloads(); },
                                 nullptr, nullptr);
        if (!g_imageDownloadWork) {
            Wh_Log(L"Failed to create the image download work item");
            g_imageDownloadQueue.clear();
            g_imageDownloadUrls.clear();
            return;
        }
    }

    g_imageDownloadRunning = true;
    SubmitThreadpoolWork(g_imageDownloadWork);
}

void QueueImageDownload(const std::wstring& url) {
    std::lock_guard<std::mutex> lock(g_imageDownloadMutex);

    if (g_imageDownloadStopping) {
        return;
    }

    if (!g_imageDownloadUrls.insert(url).second) {
        return;
    }

    g_imageDownloadQueue.push_back(url);

    SubmitImageDownloadWork();
}

// Asks the download thread for a sweep, once per process. Not tied to there
// being anything to download, so that a cache which is fully up to date, and
// whose unused files nothing else removes, is swept too.
void QueueImageCacheSweep() {
    static std::once_flag once;
    std::call_once(once, []() {
        std::lock_guard<std::mutex> lock(g_imageDownloadMutex);

        if (g_imageDownloadStopping) {
            return;
        }

        g_imageDownloadQueue.emplace_back();

        SubmitImageDownloadWork();
    });
}

// Whether the cached file of a URL failed to load, which takes the images it's
// for back to the remote address.
bool IsImageCacheRejected(const std::wstring& url) {
    std::lock_guard<std::mutex> lock(g_imageDownloadMutex);

    return g_imageCacheRejectedUrls.contains(url);
}

void RejectImageCache(const std::wstring& url) {
    std::lock_guard<std::mutex> lock(g_imageDownloadMutex);

    g_imageCacheRejectedUrls.insert(url);
}

void StopImageDownloads() {
    PTP_WORK work;

    {
        std::lock_guard<std::mutex> lock(g_imageDownloadMutex);

        g_imageDownloadStopping = true;
        g_imageDownloadQueue.clear();
        g_imageDownloadUrls.clear();
        g_imageCacheRejectedUrls.clear();

        work = g_imageDownloadWork;
        g_imageDownloadWork = nullptr;
    }

    // A request which is in flight can't be cancelled, so a server which is
    // slow to answer holds up the unload for as long as it takes. Accepted as
    // it is: the alternative is letting the callback run on into a module which
    // is going away.
    if (work) {
        WaitForThreadpoolWorkCallbacks(work, TRUE);
        CloseThreadpoolWork(work);
    }
}

// The address an entry should load from: the cached file when there is one, the
// remote address otherwise. Asks for the download the answer implies.
winrt::Windows::Foundation::Uri ImageSourceUri(
    const std::shared_ptr<TrackedImage>& tracked) {
    if (!tracked->cachePath.empty() && !IsImageCacheRejected(tracked->url)) {
        if (auto age = FileAgeMs(tracked->cachePath)) {
            if (*age >= kImageCacheRefreshIntervalMs) {
                // Stamped whether or not the download gets through, so that an
                // offline machine doesn't lose the images it's using.
                TouchFile(tracked->cachePath);
                QueueImageDownload(tracked->url);
            }

            if (auto uri = ImageCacheFileUri(tracked->cachePath)) {
                return uri;
            }
        } else {
            QueueImageDownload(tracked->url);
        }
    }

    return tracked->uri;
}

// Takes the BitmapImage the style declared off a cached file which has been
// rejected, so that reapplying the value doesn't put the file which failed back
// on the target. Nothing is showing from that file, so this is the one case
// where a source is replaced without regard for what the target holds.
void RestoreRejectedImageSource(
    const std::shared_ptr<TrackedImage>& tracked,
    Media::Imaging::BitmapImage const& bitmapImage) {
    try {
        if (bitmapImage.UriSource().Equals(tracked->uri) ||
            !IsImageCacheRejected(tracked->url)) {
            return;
        }

        Wh_Log(L"Loading remote image for: %s", tracked->url.c_str());

        bitmapImage.UriSource(tracked->uri);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

void StartImageRetry(const std::shared_ptr<TrackedImage>& tracked) {
    auto target = tracked->target.get();
    if (!target) {
        return;
    }

    Wh_Log(L"Retrying image load for: %s", tracked->url.c_str());

    tracked->lastRetryTick = GetTickCount64();
    tracked->retryCount++;

    // An Image element's source is a property the mod customizes, and writing
    // to it would otherwise be seen as an external change and reverted to the
    // failed source the style declared.
    bool wasModifying = g_elementPropertyModifying;
    g_elementPropertyModifying = true;

    try {
        // The cached file when a download has landed since the last attempt.
        auto uri = ImageSourceUri(tracked);
        tracked->usingCache = !uri.Equals(tracked->uri);

        Media::Imaging::BitmapImage retryImage;
        // Bypass the XAML image cache: a retry is only needed when what the
        // cache holds for the URI is a failed or missing image.
        retryImage.CreateOptions(
            tracked->createOptions |
            Media::Imaging::BitmapCreateOptions::IgnoreImageCache);
        retryImage.DecodePixelType(tracked->decodePixelType);
        retryImage.DecodePixelWidth(tracked->decodePixelWidth);
        retryImage.DecodePixelHeight(tracked->decodePixelHeight);
        retryImage.AutoPlay(tracked->autoPlay);

        // A BitmapImage is loaded by the framework as part of the tree it's
        // used in, so it has to be assigned to the target for anything to
        // happen. A new object rather than the failed one, since reassigning
        // the same URI to a BitmapImage doesn't reload it. The target's own
        // ImageOpened and ImageFailed report how this attempt went.
        target.SetValue(tracked->sourceProperty, retryImage);
        tracked->retryImage = winrt::make_weak(retryImage);

        // The URI goes last: XAML decodes an image to the size it's displayed
        // at only when the BitmapImage is already connected to the live tree by
        // the time its source is set. Setting the URI first decodes at the
        // image's natural size, which is then scaled at render time and looks
        // poor.
        retryImage.UriSource(uri);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    g_elementPropertyModifying = wasModifying;
}

// The wait before the next attempt of an image which has been retried
// `retryCount` times.
ULONGLONG ImageRetryDelayMs(int retryCount) {
    return kImageRetryBaseDelayMs
           << std::clamp(retryCount - 1, 0, kImageRetryMaxBackoffShift);
}

void ScheduleImageLoadRetryOnCurrentThread(ULONGLONG delayMs, bool reschedule);

// Retries every image which is due, and arms the next round for the earliest
// image which isn't, so that a failed image recovers on its own instead of
// waiting for something external to start a round.
void RetryFailedImageLoadsOnCurrentThread() {
    if (!g_initializedForThread) {
        return;
    }

    Wh_Log(L"Retrying failed image loads on current thread");

    auto& images = g_trackedImagesForThread.images;

    std::erase_if(images,
                  [](const auto& tracked) { return !tracked->target.get(); });

    // Copy the entries before iterating: a retry can raise image events, and
    // their handlers modify the entries.
    std::vector<std::shared_ptr<TrackedImage>> snapshot(images.begin(),
                                                        images.end());

    ULONGLONG tick = GetTickCount64();

    ULONGLONG nextRoundDelay = 0;
    auto armNextRoundIn = [&nextRoundDelay](ULONGLONG delay) {
        if (!nextRoundDelay || delay < nextRoundDelay) {
            nextRoundDelay = delay;
        }
    };

    for (const auto& tracked : snapshot) {
        if (tracked->loaded) {
            continue;
        }

        ULONGLONG remaining = 0;

        if (tracked->lastRetryTick) {
            ULONGLONG sinceLastRetry = tick - tracked->lastRetryTick;
            if (sinceLastRetry >= kImageRetryMaxDelayMs) {
                tracked->retryCount = 0;
            } else {
                ULONGLONG delay = ImageRetryDelayMs(tracked->retryCount);
                if (sinceLastRetry < delay) {
                    remaining = delay - sinceLastRetry;
                }
            }
        }

        // An image which ran out of attempts is left to a network status
        // change, which is what the count starting over is for.
        if (tracked->retryCount >= kImageRetryMaxCount) {
            continue;
        }

        if (remaining) {
            armNextRoundIn(remaining);
            continue;
        }

        StartImageRetry(tracked);

        if (tracked->retryCount < kImageRetryMaxCount) {
            armNextRoundIn(ImageRetryDelayMs(tracked->retryCount));
        }
    }

    if (nextRoundDelay) {
        ScheduleImageLoadRetryOnCurrentThread(nextRoundDelay,
                                              /*reschedule=*/false);
    }
}

// Runs a retry round in `delayMs`. A round which is already scheduled is kept
// if it's due sooner, unless `reschedule` moves it to the new time.
void ScheduleImageLoadRetryOnCurrentThread(ULONGLONG delayMs, bool reschedule) {
    if (!g_initializedForThread) {
        return;
    }

    auto& state = g_trackedImagesForThread;

    ULONGLONG dueTick = GetTickCount64() + delayMs;

    if (!reschedule && state.retryDueTick && state.retryDueTick <= dueTick) {
        return;
    }

    try {
        if (!state.retryTimer) {
            if (!state.dispatcher) {
                return;
            }

            state.retryTimer = state.dispatcher.CreateTimer();
            state.retryTimer.IsRepeating(false);
            state.retryTimerTickRevoker = state.retryTimer.Tick(
                winrt::auto_revoke,
                [](winrt::Windows::System::DispatcherQueueTimer const&,
                   winrt::Windows::Foundation::IInspectable const&) {
                    g_trackedImagesForThread.retryDueTick = 0;
                    RetryFailedImageLoadsOnCurrentThread();
                });
        }

        state.retryTimer.Stop();
        state.retryTimer.Interval(std::chrono::milliseconds{delayMs});
        state.retryTimer.Start();
        state.retryDueTick = dueTick;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

// Counts a callback which is about to be handed to code outside the mod for as
// long as the returned reference is alive, so that StopImageLoadRetries waits
// for it whether it ends up running or being dropped. Null once the retries
// have been stopped, which is the caller's cue not to hand it over at all.
std::shared_ptr<void> TrackImageRetryCallback() {
    {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        if (!g_imageRetryActive) {
            return nullptr;
        }

        g_imageRetryPendingCallbacks++;
    }

    // The pointer is only a non-null tag; the deleter is what the reference is
    // for, and it runs whether the shared_ptr is destroyed or its construction
    // throws.
    return std::shared_ptr<void>(&g_imageRetryPendingCallbacks, [](void*) {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        g_imageRetryPendingCallbacks--;

        // Under the lock, since the module can be freed as soon as the waiter
        // sees the count drop.
        g_imageRetryPendingCallbacksCv.notify_all();
    });
}

void ScheduleImageLoadRetryOnAllUiThreads() {
    // Losing connectivity raises a network status event just like gaining it
    // does, and there's nothing to retry with no internet access.
    if (!HasInternetAccess()) {
        Wh_Log(L"No internet access, not retrying image loads");
        return;
    }

    std::vector<winrt::Windows::System::DispatcherQueue> dispatchers;
    {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        if (!g_imageRetryActive) {
            return;
        }

        for (auto& weakDispatcher : g_imageRetryDispatchers) {
            if (auto dispatcher = weakDispatcher.get()) {
                dispatchers.push_back(dispatcher);
            }
        }

        std::erase_if(g_imageRetryDispatchers, [](const auto& weakDispatcher) {
            return !weakDispatcher.get();
        });
    }

    for (auto& dispatcher : dispatchers) {
        auto callbackRef = TrackImageRetryCallback();
        if (!callbackRef) {
            return;
        }

        try {
            dispatcher.TryEnqueue([callbackRef]() {
                ScheduleImageLoadRetryOnCurrentThread(kNetworkChangeDebounceMs,
                                                      /*reschedule=*/true);
            });
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error dispatching retry to UI thread %08X: %s", ex.code(),
                   ex.message().c_str());
        }
    }
}

void OnNetworkStatusChanged(
    winrt::Windows::Foundation::IInspectable const& sender) {
    Wh_Log(L">");

    // Runs on a Windows Runtime thread pool thread, where the connectivity
    // query is allowed and doesn't hold up a UI thread.
    ScheduleImageLoadRetryOnAllUiThreads();
}

// Must not be called with g_imageRetryMutex held.
winrt::event_token RegisterNetworkStatusChangedHandler() {
    // Removing the handler doesn't wait for an invocation which is already in
    // flight, and the event source releases the handler, which is mod code,
    // only after that invocation. The handler holds the reference so that it
    // covers both.
    auto callbackRef = TrackImageRetryCallback();
    if (!callbackRef) {
        return {};
    }

    try {
        auto token = winrt::Windows::Networking::Connectivity::
            NetworkInformation::NetworkStatusChanged(
                [callbackRef](
                    winrt::Windows::Foundation::IInspectable const& sender) {
                    OnNetworkStatusChanged(sender);
                });
        Wh_Log(L"Registered global network status change handler");
        return token;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error registering network status handler %08X: %s", ex.code(),
               ex.message().c_str());
        return {};
    }
}

// Must not be called with g_imageRetryMutex held.
void UnregisterNetworkStatusChangedHandler(winrt::event_token token) {
    try {
        winrt::Windows::Networking::Connectivity::NetworkInformation::
            NetworkStatusChanged(token);
        Wh_Log(L"Unregistered global network status change handler");
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error unregistering network status handler %08X: %s",
               ex.code(), ex.message().c_str());
    }
}

void StopImageLoadRetries() {
    winrt::event_token token;

    {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        // Makes any handler which acquires the mutex from here on return
        // early, which is what stops the retries. Removing the handler only
        // stops further invocations.
        g_imageRetryActive = false;
        g_imageRetryStopping = true;

        token = g_networkStatusChangedToken;
        g_networkStatusChangedToken = {};

        g_imageRetryDispatchers.clear();
    }

    if (token) {
        UnregisterNetworkStatusChangedHandler(token);
    }

    // The module is freed once the mod is uninitialized, so the callbacks which
    // are already on their way into it are let through first. What they wait on
    // is a connectivity query and a dispatcher pass of a UI thread, and the
    // uninitialization which follows depends on those threads running anyway.
    // A callback still returns through mod code after dropping its reference,
    // which the rest of the uninitialization is left to outlast.
    std::unique_lock<std::mutex> lock(g_imageRetryMutex);
    g_imageRetryPendingCallbacksCv.wait(
        lock, [] { return g_imageRetryPendingCallbacks == 0; });
}

// Drops the calling thread from the dispatcher registry, and stops the retries
// altogether once the last thread is out of it.
void StopImageLoadRetriesForCurrentThread() {
    auto dispatcher = g_trackedImagesForThread.dispatcher;
    if (!dispatcher) {
        return;
    }

    g_trackedImagesForThread.dispatcher = nullptr;

    winrt::event_token token;

    {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        std::erase_if(g_imageRetryDispatchers, [&dispatcher](
                                                   const auto& weakDispatcher) {
            auto registeredDispatcher = weakDispatcher.get();
            return !registeredDispatcher || registeredDispatcher == dispatcher;
        });

        if (!g_imageRetryDispatchers.empty()) {
            return;
        }

        // What StopImageLoadRetries does, kept under the lock which found the
        // registry empty so that a thread which registers in between isn't
        // stopped as well.
        g_imageRetryActive = false;

        token = g_networkStatusChangedToken;
        g_networkStatusChangedToken = {};
    }

    if (token) {
        UnregisterNetworkStatusChangedHandler(token);
    }
}

Media::Imaging::BitmapImage SetupImageTracking(
    DependencyObject const& target,
    DependencyProperty const& sourceProperty,
    Media::Imaging::BitmapImage const& bitmapImage,
    winrt::Windows::Foundation::Uri const& uri) {
    {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        if (g_imageRetryStopping) {
            return nullptr;
        }
    }

    auto& images = g_trackedImagesForThread.images;

    std::erase_if(images,
                  [](const auto& tracked) { return !tracked->target.get(); });

    auto it = std::find_if(images.begin(), images.end(),
                           [&target](const auto& tracked) {
                               if (auto trackedTarget = tracked->target.get()) {
                                   return trackedTarget == target;
                               }
                               return false;
                           });

    if (it != images.end()) {
        // Resolved style values are cached, so the same source object is
        // applied to many targets and reapplied on every visual state change.
        // Keep the retry state which was collected so far unless the source
        // changed.
        if ((*it)->uri.Equals(uri)) {
            RestoreRejectedImageSource(*it, bitmapImage);

            // A declared image which shows nothing has typically failed, and
            // isn't loaded again by being reapplied, so it would blank a retry
            // image which has loaded since, or cut short one which is still
            // loading. The target keeps its retry image instead.
            Media::Imaging::BitmapImage retryImage{nullptr};
            if (bitmapImage.PixelWidth() == 0) {
                retryImage = (*it)->retryImage.get();
            }
            auto const& applied = retryImage ? retryImage : bitmapImage;

            // The image being applied is what a load failure is judged by, and
            // what decides whether the target has an image.
            (*it)->usingCache = !applied.UriSource().Equals(uri);

            bool wasLoaded = (*it)->loaded;
            (*it)->loaded = applied.PixelWidth() != 0;

            // Nothing else starts a round for a target which loses its image
            // this way: the value may have failed already, which raises no
            // further event.
            if (wasLoaded && !(*it)->loaded) {
                ScheduleImageLoadRetryOnCurrentThread(kImageRetryBaseDelayMs,
                                                      /*reschedule=*/false);
            }
            return retryImage;
        }

        images.erase(it);
    }

    Wh_Log(L"Tracking %s with remote image source: %s",
           winrt::get_class_name(target).c_str(), uri.RawUri().c_str());

    auto tracked = std::make_shared<TrackedImage>();
    tracked->target = winrt::make_weak(target);
    tracked->sourceProperty = sourceProperty;
    tracked->uri = uri;
    tracked->url = std::wstring(uri.RawUri());
    tracked->cachePath = ImageCachePath(tracked->url);

    if (!tracked->cachePath.empty()) {
        QueueImageCacheSweep();
    }

    try {
        tracked->decodePixelWidth = bitmapImage.DecodePixelWidth();
        tracked->decodePixelHeight = bitmapImage.DecodePixelHeight();
        tracked->decodePixelType = bitmapImage.DecodePixelType();
        tracked->createOptions = bitmapImage.CreateOptions();
        tracked->autoPlay = bitmapImage.AutoPlay();
        // A load which completed before tracking started raises no further
        // event, so the decoded size is what tells an image that's there from
        // one that isn't. An image which is still loading counts as missing,
        // which at worst costs a redundant download.
        tracked->loaded = bitmapImage.PixelWidth() != 0;

        // The cached file when there is one, and a download asked for when
        // there isn't.
        auto sourceUri = ImageSourceUri(tracked);

        // Assigned to the BitmapImage the style declared rather than to a new
        // object, so that the value the element customization state knows stays
        // the one which is applied and nothing looks like an external change.
        // Only while the image isn't showing anything: swapping a source which
        // is would blank its targets for the length of a load, and the file is
        // there for the next process either way.
        if (!tracked->loaded && !sourceUri.Equals(bitmapImage.UriSource())) {
            bool fromCache = !sourceUri.Equals(uri);
            Wh_Log(L"Loading %s image for: %s",
                   fromCache ? L"cached" : L"remote", tracked->url.c_str());

            // Recorded before the substitution, so that a source which was
            // pointed at a cached file is never one no entry can be recovered
            // from.
            if (fromCache) {
                g_imageCacheUriRemotes.insert_or_assign(
                    std::wstring(sourceUri.RawUri()), uri);
            }

            bitmapImage.UriSource(sourceUri);
        }

        tracked->usingCache = !bitmapImage.UriSource().Equals(uri);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    std::weak_ptr<TrackedImage> trackedWeak = tracked;

    auto onImageFailed = [trackedWeak](
                             winrt::Windows::Foundation::IInspectable const&,
                             ExceptionRoutedEventArgs const& e) {
        auto tracked = trackedWeak.lock();
        if (!tracked) {
            return;
        }

        Wh_Log(L"Image load failed for: %s, error: %s", tracked->url.c_str(),
               e.ErrorMessage().c_str());

        tracked->loaded = false;

        // A cached file which doesn't decode is dropped, taking every image the
        // URL is for back to the remote address and fetching the file once
        // more, in case it was left incomplete, for the next process. The
        // declared source is pointed back at the remote address by the next
        // apply, rather than from here, so that a source isn't swapped from
        // within the event which reports how loading it went.
        if (tracked->usingCache) {
            Wh_Log(L"Dropping the cached image which failed to load");

            tracked->usingCache = false;
            RejectImageCache(tracked->url);

            std::error_code ec;
            std::filesystem::remove(tracked->cachePath, ec);

            QueueImageDownload(tracked->url);
        }

        // Waiting for the base delay coalesces the failures of a batch of
        // images into a single round, and keeps the retries off the burst of
        // requests the failures came from.
        ScheduleImageLoadRetryOnCurrentThread(kImageRetryBaseDelayMs,
                                              /*reschedule=*/false);
    };

    auto onImageOpened = [trackedWeak](
                             winrt::Windows::Foundation::IInspectable const&,
                             RoutedEventArgs const&) {
        auto tracked = trackedWeak.lock();
        if (!tracked) {
            return;
        }

        Wh_Log(L"Image loaded for: %s", tracked->url.c_str());

        tracked->loaded = true;
        tracked->retryCount = 0;
        tracked->lastRetryTick = 0;
    };

    if (auto brush = target.try_as<Media::ImageBrush>()) {
        tracked->brushImageFailedRevoker =
            brush.ImageFailed(winrt::auto_revoke, onImageFailed);
        tracked->brushImageOpenedRevoker =
            brush.ImageOpened(winrt::auto_revoke, onImageOpened);
    } else if (auto image = target.try_as<Controls::Image>()) {
        tracked->elementImageFailedRevoker =
            image.ImageFailed(winrt::auto_revoke, onImageFailed);
        tracked->elementImageOpenedRevoker =
            image.ImageOpened(winrt::auto_revoke, onImageOpened);
    }

    images.push_back(std::move(tracked));

    bool registerHandler = false;

    {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        // Checked again, since StopImageLoadRetries runs on another thread.
        if (g_imageRetryStopping) {
            return nullptr;
        }

        g_imageRetryActive = true;

        if (!g_trackedImagesForThread.dispatcher) {
            try {
                auto dispatcher = winrt::Windows::System::DispatcherQueue::
                    GetForCurrentThread();
                if (dispatcher) {
                    g_trackedImagesForThread.dispatcher = dispatcher;
                    g_imageRetryDispatchers.push_back(
                        winrt::make_weak(dispatcher));
                    Wh_Log(
                        L"Registered UI thread dispatcher for network retry");
                }
            } catch (winrt::hresult_error const& ex) {
                Wh_Log(L"Error getting dispatcher for current thread %08X: %s",
                       ex.code(), ex.message().c_str());
            }
        }

        if (!g_networkStatusChangedToken &&
            !g_networkStatusChangedRegistering) {
            g_networkStatusChangedRegistering = true;
            registerHandler = true;
        }
    }

    if (!registerHandler) {
        return nullptr;
    }

    winrt::event_token token = RegisterNetworkStatusChangedHandler();

    bool stopped;

    {
        std::lock_guard<std::mutex> lock(g_imageRetryMutex);

        g_networkStatusChangedRegistering = false;

        stopped = !g_imageRetryActive;
        if (!stopped) {
            g_networkStatusChangedToken = token;
        }
    }

    // StopImageLoadRetries ran while the handler was being registered, so it
    // found no token to remove.
    if (stopped && token) {
        UnregisterNetworkStatusChangedHandler(token);
    }

    return nullptr;
}

// Tracks the target if the image source is a remote URL, which can fail to
// load and is worth caching. Returns the image to apply in place of
// `imageSource`, null if it's `imageSource` itself.
Media::Imaging::BitmapImage TrackIfRemoteImageSource(
    DependencyObject const& target,
    DependencyProperty const& sourceProperty,
    winrt::Windows::Foundation::IInspectable const& imageSource) {
    auto bitmapImage = imageSource.try_as<Media::Imaging::BitmapImage>();
    if (!bitmapImage) {
        return nullptr;
    }

    auto uri = bitmapImage.UriSource();
    if (!uri) {
        return nullptr;
    }

    auto scheme = uri.SchemeName();
    if (scheme == L"file") {
        // A cached file which was substituted for its remote address, by which
        // the entry is identified. A style value is shared by many targets, so
        // the substitution a previous target's entry made is what the rest of
        // them are given.
        auto it = g_imageCacheUriRemotes.find(std::wstring(uri.RawUri()));
        if (it == g_imageCacheUriRemotes.end()) {
            return nullptr;
        }

        uri = it->second;
    } else if (scheme != L"http" && scheme != L"https") {
        return nullptr;
    }

    return SetupImageTracking(target, sourceProperty, bitmapImage, uri);
}

// Stops tracking the image which the target shows through `sourceProperty`.
void UntrackImageTarget(DependencyObject const& target,
                        DependencyProperty const& sourceProperty) {
    std::erase_if(g_trackedImagesForThread.images, [&](const auto& tracked) {
        return tracked->sourceProperty == sourceProperty &&
               tracked->target.get() == target;
    });
}

// Whether `value` is the image a retry assigned to the target's
// `sourceProperty`.
bool IsImageRetryValue(DependencyObject const& target,
                       DependencyProperty const& sourceProperty,
                       winrt::Windows::Foundation::IInspectable const& value) {
    if (!value) {
        return false;
    }

    const auto& images = g_trackedImagesForThread.images;
    return std::any_of(images.begin(), images.end(), [&](const auto& tracked) {
        return tracked->sourceProperty == sourceProperty &&
               tracked->retryImage.get() == value &&
               tracked->target.get() == target;
    });
}

// Returns the value written, UnsetValue for a clear, so that callers can
// record what they applied. Reading it back is not an option: while a visual
// state has a setter on the property, ReadLocalValue keeps reporting the value
// from before that state rather than the one written.
namespace prism {
void setHighlightOwner(DependencyObject const& element, wf::IInspectable const& value, bool styleValue);
}

winrt::Windows::Foundation::IInspectable SetOrClearValue(
    DependencyObject elementDo,
    DependencyProperty property,
    const PropertyOverrideValue& overrideValue,
    bool initialApply = false,
    bool styleValue = true) {
    winrt::Windows::Foundation::IInspectable value;
    if (auto* inspectable =
            std::get_if<winrt::Windows::Foundation::IInspectable>(
                &overrideValue)) {
        value = *inspectable;
    } else if (auto* blurBrushParams =
                   std::get_if<XamlBlurBrushParams>(&overrideValue)) {
        if (auto uiElement = elementDo.try_as<UIElement>()) {
            value = winrt::make<XamlBlurBrush>(
                uiElement, blurBrushParams->blurAmount, blurBrushParams->tint,
                blurBrushParams->tintOpacity,
                winrt::hstring(blurBrushParams->tintThemeResourceKey),
                blurBrushParams->tintLuminosityOpacity,
                blurBrushParams->tintSaturation, blurBrushParams->noiseOpacity,
                blurBrushParams->noiseDensity, blurBrushParams->fallbackColor,
                winrt::hstring(blurBrushParams->fallbackThemeResourceKey));
        } else {
            Wh_Log(L"Can't get UIElement for blur brush");
            return nullptr;
        }
    } else {
        Wh_Log(L"Unsupported override value");
        return nullptr;
    }

    // If customized before
    // `winrt::Taskbar::implementation::TaskbarBackground::OnApplyTemplate` is
    // executed, it can lead to a crash, or the customization may be overridden.
    // See:
    // https://github.com/ramensoftware/windows-11-taskbar-styling-guide/issues/4
    if (winrt::get_class_name(elementDo) ==
            L"Windows.UI.Xaml.Shapes.Rectangle" &&
        elementDo.as<FrameworkElement>().Name() == L"BackgroundFill" &&
        property == Shapes::Shape::FillProperty()) {
        prism::setHighlightOwner(elementDo, value, styleValue);
        auto it = std::find_if(g_delayedBackgroundFillSet.begin(),
                               g_delayedBackgroundFillSet.end(),
                               [&elementDo](const auto& it) {
                                   if (auto elementDoIter = it.first.get()) {
                                       return elementDoIter == elementDo;
                                   }
                                   return false;
                               });

        if (value != DependencyProperty::UnsetValue() && initialApply &&
            it == g_delayedBackgroundFillSet.end()) {
            Wh_Log(L"Delaying SetValue for BackgroundFill");
            auto asyncOp = elementDo.Dispatcher().TryRunAsync(
                winrt::Windows::UI::Core::CoreDispatcherPriority::High,
                [elementDo, property, value]() {
                    Wh_Log(L"Running delayed SetValue for BackgroundFill");
                    g_elementPropertyModifying = true;
                    try {
                        elementDo.SetValue(property, value);
                    } catch (winrt::hresult_error const& ex) {
                        Wh_Log(L"Error %08X: %s", ex.code(),
                               ex.message().c_str());
                    }
                    g_elementPropertyModifying = false;
                    std::erase_if(g_delayedBackgroundFillSet,
                                  [&elementDo](const auto& it) {
                                      if (auto elementDoIter = it.first.get()) {
                                          return elementDoIter == elementDo;
                                      }
                                      return false;
                                  });
                });
            g_delayedBackgroundFillSet.emplace_back(elementDo,
                                                    std::move(asyncOp));
            return value;
        } else if (it != g_delayedBackgroundFillSet.end()) {
            Wh_Log(L"Canceling delayed SetValue for BackgroundFill");
            it->second.Cancel();
            g_delayedBackgroundFillSet.erase(it);
        }
    }

    if (value == DependencyProperty::UnsetValue()) {
        Wh_Log(L"Clearing property value");
        try {
            elementDo.ClearValue(property);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
        return value;
    }

    Wh_Log(L"Setting property value %s",
           value ? winrt::get_class_name(value).c_str() : L"(null)");

    // Track a remote image source for retry on network reconnection. A style
    // can declare one as the ImageBrush a property is set to (e.g. Background),
    // as the ImageSource of an ImageBrush it targets, or as the Source of an
    // Image element. A value being restored isn't tracked: it's the app's own,
    // and during uninitialization tracking it would register handlers which
    // outlive the mod.
    if (styleValue) {
        if (auto imageBrush = value.try_as<Media::ImageBrush>()) {
            TrackIfRemoteImageSource(imageBrush,
                                     Media::ImageBrush::ImageSourceProperty(),
                                     imageBrush.ImageSource());
        } else if (auto imageBrush = elementDo.try_as<Media::ImageBrush>()) {
            if (property == Media::ImageBrush::ImageSourceProperty()) {
                if (auto retryImage =
                        TrackIfRemoteImageSource(imageBrush, property, value)) {
                    value = retryImage;
                }
            }
        } else if (auto image = elementDo.try_as<Controls::Image>()) {
            if (property == Controls::Image::SourceProperty()) {
                if (auto retryImage =
                        TrackIfRemoteImageSource(image, property, value)) {
                    value = retryImage;
                }
            }
        }
    }

    // This might fail. See `ReadLocalValueWithWorkaround` for an example (which
    // we now handle but there might be other cases).
    try {
        // `setter.Value()` returns font weight as an int. Using it with
        // `SetValue` results in the following error: 0x80004002 (No such
        // interface supported). Box it as `Windows.UI.Text.FontWeight` as a
        // workaround.
        if (property == Controls::TextBlock::FontWeightProperty() ||
            property == Controls::Control::FontWeightProperty() ||
            property == Controls::RichTextBlock::FontWeightProperty() ||
            property == Controls::FontIcon::FontWeightProperty() ||
            property == Controls::FontIconSource::FontWeightProperty() ||
            property == Controls::ContentPresenter::FontWeightProperty()) {
            auto valueInt = value.try_as<int>();
            if (valueInt && *valueInt >= std::numeric_limits<uint16_t>::min() &&
                *valueInt <= std::numeric_limits<uint16_t>::max()) {
                value = winrt::box_value(winrt::Windows::UI::Text::FontWeight{
                    static_cast<uint16_t>(*valueInt)});
            }
        }

        // A Grid treats row and column definitions as its own only while it's
        // their parent, which setting a collection parsed from a style doesn't
        // make it: ActualWidth/ActualHeight read 0, and changing a definition
        // doesn't update the layout. SetValue does take over a collection which
        // another Grid created, so the value is copied into a scratch Grid's
        // collection, kept alive through the SetValue call below.
        // A collection being restored is the Grid's own and goes back as is.
        Controls::Grid definitionsCloneOwner{nullptr};
        if (styleValue) {
            if (auto sourceColumns =
                    value.try_as<Controls::ColumnDefinitionCollection>()) {
                definitionsCloneOwner = Controls::Grid{};
                auto clonedColumns = definitionsCloneOwner.ColumnDefinitions();
                for (auto const& column : sourceColumns) {
                    Controls::ColumnDefinition clonedColumn;
                    clonedColumn.Width(column.Width());
                    clonedColumn.MinWidth(column.MinWidth());
                    clonedColumn.MaxWidth(column.MaxWidth());
                    clonedColumns.Append(clonedColumn);
                }
                value = clonedColumns;
            } else if (auto sourceRows =
                           value.try_as<Controls::RowDefinitionCollection>()) {
                definitionsCloneOwner = Controls::Grid{};
                auto clonedRows = definitionsCloneOwner.RowDefinitions();
                for (auto const& row : sourceRows) {
                    Controls::RowDefinition clonedRow;
                    clonedRow.Height(row.Height());
                    clonedRow.MinHeight(row.MinHeight());
                    clonedRow.MaxHeight(row.MaxHeight());
                    clonedRows.Append(clonedRow);
                }
                value = clonedRows;
            }
        }

        elementDo.SetValue(property, value);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    return value;
}

// https://stackoverflow.com/a/5665377
std::wstring EscapeXmlAttribute(std::wstring_view data) {
    std::wstring buffer;
    buffer.reserve(data.size());
    for (const auto c : data) {
        switch (c) {
            case '&':
                buffer.append(L"&amp;");
                break;
            case '\"':
                buffer.append(L"&quot;");
                break;
            // case '\'':
            //     buffer.append(L"&apos;");
            //     break;
            case '<':
                buffer.append(L"&lt;");
                break;
            case '>':
                buffer.append(L"&gt;");
                break;
            default:
                buffer.push_back(c);
                break;
        }
    }

    return buffer;
}

// https://stackoverflow.com/a/54364173
std::wstring_view TrimStringView(std::wstring_view s) {
    s.remove_prefix(std::min(s.find_first_not_of(L" \t\r\v\n"), s.size()));
    s.remove_suffix(
        std::min(s.size() - s.find_last_not_of(L" \t\r\v\n") - 1, s.size()));
    return s;
}

// https://stackoverflow.com/a/46931770
std::vector<std::wstring_view> SplitStringView(std::wstring_view s,
                                               std::wstring_view delimiter) {
    size_t pos_start = 0, pos_end, delim_len = delimiter.length();
    std::wstring_view token;
    std::vector<std::wstring_view> res;

    while ((pos_end = s.find(delimiter, pos_start)) !=
           std::wstring_view::npos) {
        token = s.substr(pos_start, pos_end - pos_start);
        pos_start = pos_end + delim_len;
        res.push_back(token);
    }

    res.push_back(s.substr(pos_start));
    return res;
}

// Locale-independent std::stof. Skips leading whitespace and a plus sign, and
// ignores trailing characters. Throws if there's no number to parse.
float ParseFloatInvariant(std::wstring_view sv) {
    sv = TrimStringView(sv);
    if (sv.starts_with(L'+')) {
        sv.remove_prefix(1);
    }

    std::string narrow;
    narrow.reserve(sv.size());
    for (auto c : sv) {
        if (c > 127) {
            break;
        }
        narrow.push_back(static_cast<char>(c));
    }

    float result = 0;
    auto [ptr, ec] =
        std::from_chars(narrow.data(), narrow.data() + narrow.size(), result);
    if (ec != std::errc{}) {
        throw std::runtime_error("Invalid float value");
    }
    return result;
}

std::optional<PropertyOverrideValue> ParseNonXamlPropertyOverrideValue(
    std::wstring_view stringValue) {
    // Example:
    // <WindhawkBlur BlurAmount="10" TintColor="#FFFF0000"/>

    auto substr = TrimStringView(stringValue);

    constexpr auto kWindhawkBlurPrefix = L"<WindhawkBlur "sv;
    if (!substr.starts_with(kWindhawkBlurPrefix)) {
        return std::nullopt;
    }
    Wh_Log(L"%.*s", static_cast<int>(substr.length()), substr.data());
    substr = substr.substr(std::size(kWindhawkBlurPrefix));

    constexpr auto kWindhawkBlurSuffix = L"/>"sv;
    if (!substr.ends_with(kWindhawkBlurSuffix)) {
        throw std::runtime_error("WindhawkBlur: Bad suffix");
    }
    substr = substr.substr(0, substr.size() - std::size(kWindhawkBlurSuffix));

    bool pendingTintColorThemeResource = false;
    bool pendingFallbackColorThemeResource = false;
    std::wstring tintThemeResourceKey;
    std::wstring fallbackThemeResourceKey;
    winrt::Windows::UI::Color tint{};
    std::optional<winrt::Windows::UI::Color> fallbackColor;
    float tintOpacity = std::numeric_limits<float>::quiet_NaN();
    float tintLuminosityOpacity = std::numeric_limits<float>::quiet_NaN();
    float tintSaturation = std::numeric_limits<float>::quiet_NaN();
    float noiseOpacity = std::numeric_limits<float>::quiet_NaN();
    float noiseDensity = std::numeric_limits<float>::quiet_NaN();
    float blurAmount = 0;

    constexpr auto kTintColorThemeResourcePrefix =
        L"TintColor=\"{ThemeResource"sv;
    constexpr auto kTintColorThemeResourceSuffix = L"}\""sv;
    constexpr auto kTintColorPrefix = L"TintColor=\"#"sv;
    constexpr auto kTintOpacityPrefix = L"TintOpacity=\""sv;
    constexpr auto kTintLuminosityOpacityPrefix = L"TintLuminosityOpacity=\""sv;
    constexpr auto kTintSaturationPrefix = L"TintSaturation=\""sv;
    constexpr auto kNoiseOpacityPrefix = L"NoiseOpacity=\""sv;
    constexpr auto kNoiseDensityPrefix = L"NoiseDensity=\""sv;
    constexpr auto kBlurAmountPrefix = L"BlurAmount=\""sv;
    constexpr auto kFallbackColorThemeResourcePrefix =
        L"FallbackColor=\"{ThemeResource"sv;
    constexpr auto kFallbackColorThemeResourceSuffix = L"}\""sv;
    constexpr auto kFallbackColorPrefix = L"FallbackColor=\"#"sv;
    for (const auto prop : SplitStringView(substr, L" ")) {
        const auto propSubstr = TrimStringView(prop);
        if (propSubstr.empty()) {
            continue;
        }

        Wh_Log(L"  %.*s", static_cast<int>(propSubstr.length()),
               propSubstr.data());

        if (pendingTintColorThemeResource) {
            if (!propSubstr.ends_with(kTintColorThemeResourceSuffix)) {
                throw std::runtime_error(
                    "WindhawkBlur: Invalid TintColor theme resource syntax");
            }

            pendingTintColorThemeResource = false;

            tintThemeResourceKey = propSubstr.substr(
                0,
                propSubstr.size() - std::size(kTintColorThemeResourceSuffix));

            continue;
        }

        if (pendingFallbackColorThemeResource) {
            if (!propSubstr.ends_with(kFallbackColorThemeResourceSuffix)) {
                throw std::runtime_error(
                    "WindhawkBlur: Invalid FallbackColor theme resource "
                    "syntax");
            }

            pendingFallbackColorThemeResource = false;

            fallbackThemeResourceKey = propSubstr.substr(
                0, propSubstr.size() -
                       std::size(kFallbackColorThemeResourceSuffix));

            continue;
        }

        if (propSubstr == kTintColorThemeResourcePrefix) {
            pendingTintColorThemeResource = true;
            continue;
        }

        if (propSubstr == kFallbackColorThemeResourcePrefix) {
            pendingFallbackColorThemeResource = true;
            continue;
        }

        if (propSubstr.starts_with(kTintColorPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kTintColorPrefix),
                propSubstr.size() - std::size(kTintColorPrefix) - 1);

            bool hasAlpha;
            switch (valStr.size()) {
                case 6:
                    hasAlpha = false;
                    break;
                case 8:
                    hasAlpha = true;
                    break;
                default:
                    throw std::runtime_error(
                        "WindhawkBlur: Unsupported TintColor value");
            }

            auto valNum = std::stoul(std::wstring(valStr), nullptr, 16);
            uint8_t a = hasAlpha ? HIBYTE(HIWORD(valNum)) : 255;
            uint8_t r = LOBYTE(HIWORD(valNum));
            uint8_t g = HIBYTE(LOWORD(valNum));
            uint8_t b = LOBYTE(LOWORD(valNum));
            tint = {a, r, g, b};
            continue;
        }

        if (propSubstr.starts_with(kFallbackColorPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kFallbackColorPrefix),
                propSubstr.size() - std::size(kFallbackColorPrefix) - 1);

            bool hasAlpha;
            switch (valStr.size()) {
                case 6:
                    hasAlpha = false;
                    break;
                case 8:
                    hasAlpha = true;
                    break;
                default:
                    throw std::runtime_error(
                        "WindhawkBlur: Unsupported FallbackColor value");
            }

            auto valNum = std::stoul(std::wstring(valStr), nullptr, 16);
            uint8_t a = hasAlpha ? HIBYTE(HIWORD(valNum)) : 255;
            uint8_t r = LOBYTE(HIWORD(valNum));
            uint8_t g = HIBYTE(LOWORD(valNum));
            uint8_t b = LOBYTE(LOWORD(valNum));
            fallbackColor = winrt::Windows::UI::Color{a, r, g, b};
            continue;
        }

        if (propSubstr.starts_with(kTintOpacityPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kTintOpacityPrefix),
                propSubstr.size() - std::size(kTintOpacityPrefix) - 1);
            tintOpacity = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kTintLuminosityOpacityPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kTintLuminosityOpacityPrefix),
                propSubstr.size() - std::size(kTintLuminosityOpacityPrefix) -
                    1);
            tintLuminosityOpacity = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kTintSaturationPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kTintSaturationPrefix),
                propSubstr.size() - std::size(kTintSaturationPrefix) - 1);
            tintSaturation = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kNoiseOpacityPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kNoiseOpacityPrefix),
                propSubstr.size() - std::size(kNoiseOpacityPrefix) - 1);
            noiseOpacity = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kNoiseDensityPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kNoiseDensityPrefix),
                propSubstr.size() - std::size(kNoiseDensityPrefix) - 1);
            noiseDensity = ParseFloatInvariant(valStr);
            continue;
        }

        if (propSubstr.starts_with(kBlurAmountPrefix) &&
            propSubstr.back() == L'\"') {
            auto valStr = propSubstr.substr(
                std::size(kBlurAmountPrefix),
                propSubstr.size() - std::size(kBlurAmountPrefix) - 1);
            blurAmount = ParseFloatInvariant(valStr);
            continue;
        }

        throw std::runtime_error("WindhawkBlur: Bad property");
    }

    if (pendingTintColorThemeResource) {
        throw std::runtime_error(
            "WindhawkBlur: Unterminated TintColor theme resource");
    }

    if (pendingFallbackColorThemeResource) {
        throw std::runtime_error(
            "WindhawkBlur: Unterminated FallbackColor theme resource");
    }

    if (!std::isnan(tintOpacity)) {
        if (tintOpacity < 0.0f) {
            tintOpacity = 0.0f;
        } else if (tintOpacity > 1.0f) {
            tintOpacity = 1.0f;
        }

        tint.A = static_cast<uint8_t>(tintOpacity * 255.0f);
    }

    return XamlBlurBrushParams{
        .blurAmount = blurAmount,
        .tint = tint,
        .tintOpacity =
            !std::isnan(tintOpacity) ? std::optional(tint.A) : std::nullopt,
        .tintThemeResourceKey = std::move(tintThemeResourceKey),
        .tintLuminosityOpacity = !std::isnan(tintLuminosityOpacity)
                                     ? std::optional(tintLuminosityOpacity)
                                     : std::nullopt,
        .tintSaturation = !std::isnan(tintSaturation)
                              ? std::optional(tintSaturation)
                              : std::nullopt,
        .noiseOpacity = !std::isnan(noiseOpacity) ? std::optional(noiseOpacity)
                                                  : std::nullopt,
        .noiseDensity = !std::isnan(noiseDensity) ? std::optional(noiseDensity)
                                                  : std::nullopt,
        .fallbackColor = fallbackColor,
        .fallbackThemeResourceKey = std::move(fallbackThemeResourceKey),
    };
}

Style GetStyleFromXamlSetters(const std::wstring_view type,
                              const std::wstring_view xamlStyleSetters) {
    std::wstring xaml =
        LR"(<ResourceDictionary
    xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
    xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
    xmlns:d="http://schemas.microsoft.com/expression/blend/2008"
    xmlns:mc="http://schemas.openxmlformats.org/markup-compatibility/2006"
    xmlns:muxc="using:Microsoft.UI.Xaml.Controls")";

    if (auto pos = type.rfind('.'); pos != type.npos) {
        auto typeNamespace = std::wstring_view(type).substr(0, pos);
        auto typeName = std::wstring_view(type).substr(pos + 1);

        xaml += L"\n    xmlns:windhawkstyler=\"using:";
        xaml += EscapeXmlAttribute(typeNamespace);
        xaml +=
            L"\">\n"
            L"    <Style TargetType=\"windhawkstyler:";
        xaml += EscapeXmlAttribute(typeName);
        xaml += L"\">\n";
    } else {
        xaml +=
            L">\n"
            L"    <Style TargetType=\"";
        xaml += EscapeXmlAttribute(type);
        xaml += L"\">\n";
    }

    xaml += xamlStyleSetters;

    xaml +=
        L"    </Style>\n"
        L"</ResourceDictionary>";

    Wh_Log(L"======================================== XAML:");
    std::wstringstream ss(xaml);
    std::wstring line;
    while (std::getline(ss, line, L'\n')) {
        Wh_Log(L"%s", line.c_str());
    }
    Wh_Log(L"========================================");

    auto resourceDictionary =
        Markup::XamlReader::Load(xaml).as<ResourceDictionary>();

    auto [styleKey, styleInspectable] = resourceDictionary.First().Current();
    return styleInspectable.as<Style>();
}

Style GetStyleFromXamlSettersWithFallbackType(
    const std::wstring_view type,
    const std::wstring_view fallbackType,
    const std::wstring_view xamlStyleSetters) {
    try {
        return GetStyleFromXamlSetters(type, xamlStyleSetters);
    } catch (winrt::hresult_error const& ex) {
        constexpr HRESULT kStowedException = 0x802B000A;
        if (ex.code() != kStowedException || fallbackType.empty() ||
            fallbackType == type) {
            throw;
        }

        // For some types such as JumpViewUI.JumpListListViewItem, the following
        // error is returned:
        //
        // Error 802B000A: Failed to create a 'System.Type' from the text
        // 'windhawkstyler:JumpListListViewItem'. [Line: 8 Position: 12]
        //
        // Retry with a fallback type, which will allow to at least use the
        // basic properties.
        Wh_Log(L"Retrying with fallback type type due to error %08X: %s",
               ex.code(), ex.message().c_str());
        return GetStyleFromXamlSetters(fallbackType, xamlStyleSetters);
    }
}

// Picks the setters of `style`, parsed from `xaml`, whose value is an object
// that parsing creates anew. An object from resources, which parsing again
// gives back unchanged, is shared anyway, and styles and templates are sealed
// once in use. A later setter for the same property and visual state replaces
// an earlier one.
PropertyOverrideSetters GetElementInstanceSetters(
    std::wstring_view type,
    std::wstring_view fallbackType,
    std::wstring const& xaml,
    Style const& style,
    std::vector<ValueRule> const& valueRules,
    std::vector<std::wstring> const& valueRuleSetterXamls) {
    PropertyOverrideSetters result;

    auto isObject = [](winrt::Windows::Foundation::IInspectable const& value) {
        return value.try_as<DependencyObject>() && !value.try_as<Style>() &&
               !value.try_as<FrameworkTemplate>();
    };

    try {
        bool hasObjectValues = false;
        for (size_t i = 0; i < valueRules.size() && !hasObjectValues; i++) {
            hasObjectValues =
                isObject(style.Setters().GetAt(i).as<Setter>().Value());
        }

        if (!hasObjectValues) {
            return result;
        }

        auto styleAgain =
            GetStyleFromXamlSettersWithFallbackType(type, fallbackType, xaml);

        for (size_t i = 0; i < valueRules.size(); i++) {
            const auto setter = style.Setters().GetAt(i).as<Setter>();
            const auto value = setter.Value();
            const auto& visualState = valueRules[i].visualState;
            auto& setters = result[setter.Property()];
            if (isObject(value) &&
                styleAgain.Setters().GetAt(i).as<Setter>().Value() != value) {
                setters[visualState] = valueRuleSetterXamls[i];
            } else {
                setters.erase(visualState);
            }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        result.clear();
    }

    std::erase_if(result, [](const auto& item) { return item.second.empty(); });

    return result;
}

const ResolvedRules& GetResolvedPropertyOverrides(
    const std::wstring_view type,
    const std::wstring_view fallbackType,
    PropertyOverridesMaybeUnresolved* propertyOverridesMaybeUnresolved) {
    if (const auto* resolved =
            std::get_if<ResolvedRules>(propertyOverridesMaybeUnresolved)) {
        return *resolved;
    }

    ResolvedRules resolved;

    try {
        const auto& unresolved =
            std::get<UnresolvedRules>(*propertyOverridesMaybeUnresolved);
        const auto& valueRules = unresolved.valueRules;
        const auto& captureRules = unresolved.captureRules;

        if (!valueRules.empty() || !captureRules.empty()) {
            // Build a single XAML <Style> with one <Setter> per rule. Setters
            // for value rules come first, followed by one per capture rule.
            // Dynamic / capture rules emit a placeholder `{x:Null}` value -- we
            // only need the resolved DependencyProperty from those setters; the
            // value is computed elsewhere (per apply for dynamic, never for
            // captures).
            std::wstring xaml;

            std::vector<std::optional<PropertyOverrideValue>>
                propertyOverrideValues;
            propertyOverrideValues.reserve(valueRules.size());

            std::vector<std::wstring> valueRuleSetterXamls;
            valueRuleSetterXamls.reserve(valueRules.size());

            for (const auto& rule : valueRules) {
                const bool isDynamic = rule.isDynamic();
                const size_t setterStart = xaml.size();

                propertyOverrideValues.push_back(
                    !isDynamic && rule.isXamlValue
                        ? ParseNonXamlPropertyOverrideValue(rule.value)
                        : std::nullopt);

                xaml += L"        <Setter Property=\"";
                xaml += EscapeXmlAttribute(rule.propertyName);
                xaml += L"\"";
                if (isDynamic || propertyOverrideValues.back() ||
                    (rule.isXamlValue && rule.value.empty())) {
                    xaml += L" Value=\"{x:Null}\" />\n";
                } else if (!rule.isXamlValue) {
                    xaml += L" Value=\"";
                    xaml += EscapeXmlAttribute(rule.value);
                    xaml += L"\" />\n";
                } else {
                    xaml +=
                        L">\n"
                        L"            <Setter.Value>\n";
                    xaml += rule.value;
                    xaml +=
                        L"\n"
                        L"            </Setter.Value>\n"
                        L"        </Setter>\n";
                }

                valueRuleSetterXamls.push_back(xaml.substr(setterStart));
            }

            for (const auto& rule : captureRules) {
                xaml += L"        <Setter Property=\"";
                xaml += EscapeXmlAttribute(rule.propertyName);
                xaml += L"\" Value=\"{x:Null}\" />\n";
            }

            auto style = GetStyleFromXamlSettersWithFallbackType(
                type, fallbackType, xaml);

            uint32_t setterIndex = 0;
            for (size_t i = 0; i < valueRules.size(); i++, setterIndex++) {
                const auto& rule = valueRules[i];
                const auto setter =
                    style.Setters().GetAt(setterIndex).as<Setter>();
                auto property = setter.Property();
                RecordPropertyName(property, rule.propertyName);
                if (rule.isDynamic()) {
                    resolved.propertyOverrides[property][rule.visualState] =
                        DynamicStyleTemplate{rule.propertyName, rule.value,
                                             rule.isXamlValue};
                    resolved.hasDynamicValues = true;
                } else {
                    resolved.propertyOverrides[property][rule.visualState] =
                        propertyOverrideValues[i].value_or(
                            rule.isXamlValue && rule.value.empty()
                                ? DependencyProperty::UnsetValue()
                                : setter.Value());
                }
            }

            for (const auto& rule : captureRules) {
                const auto setter =
                    style.Setters().GetAt(setterIndex++).as<Setter>();
                resolved.captures.push_back({setter.Property(), rule.varName});
            }

            resolved.elementInstanceSetters =
                GetElementInstanceSetters(type, fallbackType, xaml, style,
                                          valueRules, valueRuleSetterXamls);
        }

        Wh_Log(L"%.*s: %zu override styles, %zu captures",
               static_cast<int>(type.length()), type.data(),
               resolved.propertyOverrides.size(), resolved.captures.size());
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    } catch (std::exception const& ex) {
        Wh_Log(L"Error: %S", ex.what());
    }

    *propertyOverridesMaybeUnresolved = std::move(resolved);
    return std::get<ResolvedRules>(*propertyOverridesMaybeUnresolved);
}

// Resolve a single style rule's expanded textual value into a usable
// PropertyOverrideValue. Built for re-resolving dynamic `{{...}}` styles on
// every variable change; falls back to the same XAML-Setter parse trick used by
// the bulk resolver above. propertyName is the property whose XAML name should
// appear on the synthetic Setter (already known at apply time).
std::optional<PropertyOverrideValue> ResolveExpandedSinglePropertyValue(
    std::wstring_view type,
    std::wstring_view fallbackType,
    std::wstring_view propertyName,
    std::wstring_view expandedValue,
    bool isXamlValue) {
    if (isXamlValue) {
        if (auto blur = ParseNonXamlPropertyOverrideValue(expandedValue)) {
            return *blur;
        }

        if (TrimStringView(expandedValue).empty()) {
            return PropertyOverrideValue{DependencyProperty::UnsetValue()};
        }
    }

    std::wstring xaml = L"        <Setter Property=\"";
    xaml += EscapeXmlAttribute(propertyName);
    xaml += L"\"";
    if (!isXamlValue) {
        xaml += L" Value=\"";
        xaml += EscapeXmlAttribute(expandedValue);
        xaml += L"\" />\n";
    } else {
        xaml +=
            L">\n"
            L"            <Setter.Value>\n";
        xaml += expandedValue;
        xaml +=
            L"\n"
            L"            </Setter.Value>\n"
            L"        </Setter>\n";
    }

    try {
        auto style =
            GetStyleFromXamlSettersWithFallbackType(type, fallbackType, xaml);
        const auto setter = style.Setters().GetAt(0).as<Setter>();
        return PropertyOverrideValue{setter.Value()};
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    } catch (std::exception const& ex) {
        Wh_Log(L"Error: %S", ex.what());
    }

    return std::nullopt;
}

const std::optional<PropertyValues>& GetResolvedPropertyValues(
    const std::wstring_view type,
    const std::wstring_view fallbackType,
    PropertyValuesMaybeUnresolved* propertyValuesMaybeUnresolved) {
    if (const auto* resolved = std::get_if<std::optional<PropertyValues>>(
            propertyValuesMaybeUnresolved)) {
        return *resolved;
    }

    std::optional<PropertyValues> propertyValues{std::in_place};

    try {
        const auto& propertyValuesStr =
            std::get<PropertyValuesUnresolved>(*propertyValuesMaybeUnresolved);
        if (!propertyValuesStr.empty()) {
            std::wstring xaml;

            for (const auto& [property, value] : propertyValuesStr) {
                xaml += L"        <Setter Property=\"";
                xaml += EscapeXmlAttribute(property);
                xaml += L"\" Value=\"";
                xaml += EscapeXmlAttribute(value);
                xaml += L"\" />\n";
            }

            auto style = GetStyleFromXamlSettersWithFallbackType(
                type, fallbackType, xaml);

            for (size_t i = 0; i < propertyValuesStr.size(); i++) {
                const auto setter = style.Setters().GetAt(i).as<Setter>();
                propertyValues->push_back({
                    setter.Property(),
                    setter.Value(),
                });
            }
        }

        Wh_Log(L"%.*s: %zu matcher styles", static_cast<int>(type.length()),
               type.data(), propertyValues->size());
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        propertyValues.reset();
    } catch (std::exception const& ex) {
        Wh_Log(L"Error: %S", ex.what());
        propertyValues.reset();
    }

    *propertyValuesMaybeUnresolved = std::move(propertyValues);
    return std::get<std::optional<PropertyValues>>(
        *propertyValuesMaybeUnresolved);
}

// https://stackoverflow.com/a/12835139
VisualStateGroup GetVisualStateGroup(FrameworkElement element,
                                     std::wstring_view visualStateGroupName) {
    // The TaskListButtonPanel child element of the search box (with "Icon and
    // label" configuration) returns a list of size 1, but accessing the first
    // item leads to a null dereference crash. Skip this element.
    if (winrt::get_class_name(element) == L"Taskbar.TaskListButtonPanel") {
        auto parent = Media::VisualTreeHelper::GetParent(element)
                          .try_as<FrameworkElement>();
        if (parent && winrt::get_class_name(parent) ==
                          L"Taskbar.SearchBoxLaunchListButton") {
            return nullptr;
        }
    }

    // Same as above for an updated element layout (around Jun 2025).
    if (winrt::get_class_name(element) ==
        L"SearchUx.SearchUI.SearchButtonRootGrid") {
        auto parent = Media::VisualTreeHelper::GetParent(element)
                          .try_as<FrameworkElement>();
        if (parent && winrt::get_class_name(parent) ==
                          L"SearchUx.SearchUI.SearchPillButton") {
            return nullptr;
        }
    }

    auto list = VisualStateManager::GetVisualStateGroups(element);

    for (const auto& v : list) {
        if (v.Name() == visualStateGroupName) {
            return v;
        }
    }

    return nullptr;
}

// Locale-independent double formatter. Uses `std::to_chars` shortest round-trip
// representation so XAML always sees `.` as the decimal separator. Non-finite
// values use the spellings the XAML double converter accepts (case-sensitive;
// it rejects "-NaN").
std::wstring FormatDoubleInvariant(double d) {
    if (std::isnan(d)) {
        return L"NaN";
    }
    if (std::isinf(d)) {
        return d < 0 ? L"-Infinity" : L"Infinity";
    }
    char buf[64];
    auto [end, ec] = std::to_chars(buf, buf + std::size(buf), d);
    if (ec != std::errc{}) {
        return L"0";
    }
    return std::wstring(buf, end);
}

// Locale-independent double parser. Accepts an optional leading sign followed
// by a decimal fraction or exponent. Returns std::nullopt on partial / bad
// input.
std::optional<double> ParseDoubleInvariant(std::wstring_view sv) {
    std::string narrow;
    narrow.reserve(sv.size());
    for (auto c : sv) {
        if (c > 127) {
            return std::nullopt;
        }
        narrow.push_back(static_cast<char>(c));
    }
    double result = 0;
    auto* first = narrow.data();
    auto* last = first + narrow.size();
    auto [ptr, ec] = std::from_chars(first, last, result);
    if (ec != std::errc{} || ptr != last) {
        return std::nullopt;
    }
    return result;
}

using UnboxedPropertyValue = std::variant<std::wstring,
                                          bool,
                                          char16_t,
                                          uint8_t,
                                          int16_t,
                                          uint16_t,
                                          int32_t,
                                          uint32_t,
                                          int64_t,
                                          uint64_t,
                                          float,
                                          double>;

// Unwraps a boxed primitive into a typed primitive variant. Dispatches on
// IPropertyValue::Type(). Returns std::nullopt for non-primitive (opaque)
// values such as brushes or thicknesses.
std::optional<UnboxedPropertyValue> TryUnboxPropertyValue(
    winrt::Windows::Foundation::IInspectable const& value) {
    using winrt::Windows::Foundation::IPropertyValue;
    using winrt::Windows::Foundation::PropertyType;

    auto pv = value.try_as<IPropertyValue>();
    if (!pv) {
        return std::nullopt;
    }

    switch (pv.Type()) {
        case PropertyType::String:
            return UnboxedPropertyValue{std::wstring(pv.GetString())};
        case PropertyType::Boolean:
            return UnboxedPropertyValue{pv.GetBoolean()};
        case PropertyType::Char16:
            return UnboxedPropertyValue{pv.GetChar16()};
        case PropertyType::Double:
            return UnboxedPropertyValue{pv.GetDouble()};
        case PropertyType::Single:
            return UnboxedPropertyValue{pv.GetSingle()};
        case PropertyType::UInt8:
            return UnboxedPropertyValue{pv.GetUInt8()};
        case PropertyType::Int16:
            return UnboxedPropertyValue{pv.GetInt16()};
        case PropertyType::UInt16:
            return UnboxedPropertyValue{pv.GetUInt16()};
        case PropertyType::Int32:
            return UnboxedPropertyValue{pv.GetInt32()};
        case PropertyType::UInt32:
            return UnboxedPropertyValue{pv.GetUInt32()};
        case PropertyType::Int64:
            return UnboxedPropertyValue{pv.GetInt64()};
        case PropertyType::UInt64:
            return UnboxedPropertyValue{pv.GetUInt64()};
        case PropertyType::OtherType: {
            // Common for enums.
            if (auto intVal = value.try_as<int32_t>()) {
                return UnboxedPropertyValue{*intVal};
            }
            return std::nullopt;
        }
        default: {
            return std::nullopt;
        }
    }
}

// Invariant-formatted text form, suitable for XAML attribute use or diagnostic
// logs.
std::wstring FormatUnboxedPropertyValue(UnboxedPropertyValue const& v) {
    return std::visit(
        [](auto const& x) -> std::wstring {
            using T = std::decay_t<decltype(x)>;
            if constexpr (std::is_same_v<T, std::wstring>) {
                return x;
            } else if constexpr (std::is_same_v<T, bool>) {
                return x ? L"True" : L"False";
            } else if constexpr (std::is_same_v<T, char16_t>) {
                // Single-character text form so substitution emits the
                // character itself.
                return std::wstring(1, static_cast<wchar_t>(x));
            } else if constexpr (std::is_floating_point_v<T>) {
                return FormatDoubleInvariant(static_cast<double>(x));
            } else {
                return std::to_wstring(x);
            }
        },
        v);
}

// Numeric-as-double form, or std::nullopt if the value isn't numeric (i.e.
// holds a string).
std::optional<double> UnboxedPropertyValueAsNumeric(
    UnboxedPropertyValue const& v) {
    return std::visit(
        [](auto const& x) -> std::optional<double> {
            using T = std::decay_t<decltype(x)>;
            if constexpr (std::is_same_v<T, std::wstring>) {
                return std::nullopt;
            } else {
                return static_cast<double>(x);
            }
        },
        v);
}

bool TestElementMatcher(FrameworkElement element,
                        ElementMatcher& matcher,
                        VisualStateGroup* visualStateGroup,
                        PCWSTR fallbackClassName) {
    if (!matcher.type.empty() &&
        matcher.type != winrt::get_class_name(element) &&
        (!fallbackClassName || matcher.type != fallbackClassName)) {
        return false;
    }

    if (!matcher.name.empty() && matcher.name != element.Name()) {
        return false;
    }

    if (matcher.oneBasedIndex) {
        auto parent = Media::VisualTreeHelper::GetParent(element);
        if (!parent) {
            return false;
        }

        int index = matcher.oneBasedIndex - 1;
        if (index < 0 ||
            index >= Media::VisualTreeHelper::GetChildrenCount(parent) ||
            Media::VisualTreeHelper::GetChild(parent, index) != element) {
            return false;
        }
    }

    auto elementDo = element.as<DependencyObject>();

    const auto& propertyValues = GetResolvedPropertyValues(
        matcher.type,
        fallbackClassName ? fallbackClassName
                          : winrt::name_of<FrameworkElement>(),
        &matcher.propertyValues);
    if (!propertyValues) {
        return false;
    }

    for (const auto& propertyValue : *propertyValues) {
        const auto value =
            ReadLocalValueWithWorkaround(elementDo, propertyValue.first);
        if (!value) {
            Wh_Log(L"Null property value");
            return false;
        } else if (value == DependencyProperty::UnsetValue()) {
            return false;
        }

        auto expectedUnboxed = TryUnboxPropertyValue(propertyValue.second);
        auto valueUnboxed = TryUnboxPropertyValue(value);
        if (!expectedUnboxed || !valueUnboxed) {
            Wh_Log(L"Unsupported property class: %s",
                   winrt::get_class_name(value).c_str());
            return false;
        }

        if (*expectedUnboxed != *valueUnboxed) {
            return false;
        }
    }

    if (matcher.visualStateGroupName && visualStateGroup) {
        *visualStateGroup =
            GetVisualStateGroup(element, *matcher.visualStateGroupName);
    }

    return true;
}

// Aggregated resolved rules for an element. Value-rules are still bucketed by
// visual-state-group (each target's rules live under that target's @VSGName);
// captures are intentionally NOT per-VSG -- they are wired up once at element
// level (see SetUpCapturesForElement).
struct ElementResolvedRules {
    std::unordered_map<VisualStateGroup, PropertyOverrides> overridesPerVSG;
    std::vector<CaptureSpec> captures;
    bool hasDynamicValues = false;
};

ElementResolvedRules FindElementPropertyOverrides(FrameworkElement element,
                                                  PCWSTR fallbackClassName) {
    ElementResolvedRules result;
    std::unordered_set<DependencyProperty> propertiesAdded;
    std::unordered_set<std::wstring> capturesAdded;

    for (auto it = g_elementsCustomizationRules.rbegin();
         it != g_elementsCustomizationRules.rend(); ++it) {
        auto& override = *it;

        VisualStateGroup visualStateGroup = nullptr;

        if (!TestElementMatcher(element, override.elementMatcher,
                                &visualStateGroup, fallbackClassName)) {
            continue;
        }

        // Using iter.Parent() was sometimes returning null, so use
        // VisualTreeHelper::GetParent below instead.
        //
        // Recursive lambda so that '*' can backtrack: when a candidate match
        // for the wildcard's next matcher leads to a failure further up the
        // chain, retry with a farther ancestor.
        auto& parentMatchers = override.parentElementMatchers;
        auto matchParents = [&](auto& self, FrameworkElement iter,
                                size_t mi) -> bool {
            if (mi >= parentMatchers.size()) {
                return true;
            }

            auto& matcher = parentMatchers[mi];

            if (matcher.kind == ElementMatcher::Kind::Root) {
                if (Media::VisualTreeHelper::GetParent(iter)) {
                    return false;
                }

                return self(self, iter, mi + 1);
            }

            if (matcher.kind == ElementMatcher::Kind::Wildcard) {
                // '*' is always followed by an Element matcher (validated at
                // parse time). Walk up parents and try recursing for each
                // ancestor that matches the next matcher.
                auto& nextMatcher = parentMatchers[mi + 1];
                auto cur = iter;
                while (true) {
                    auto parent = Media::VisualTreeHelper::GetParent(cur)
                                      .try_as<FrameworkElement>();
                    if (!parent) {
                        return false;
                    }

                    cur = parent;
                    if (TestElementMatcher(cur, nextMatcher, &visualStateGroup,
                                           nullptr) &&
                        self(self, cur, mi + 2)) {
                        return true;
                    }
                }
            }

            auto parent = Media::VisualTreeHelper::GetParent(iter)
                              .try_as<FrameworkElement>();
            if (!parent) {
                return false;
            }

            if (!TestElementMatcher(parent, matcher, &visualStateGroup,
                                    nullptr)) {
                return false;
            }

            return self(self, parent, mi + 1);
        };

        if (!matchParents(matchParents, element, 0)) {
            continue;
        }

        std::wstring_view fallbackType =
            fallbackClassName ? fallbackClassName
                              : winrt::name_of<FrameworkElement>();
        const auto& resolvedRules = GetResolvedPropertyOverrides(
            override.elementMatcher.type, fallbackType,
            &override.propertyOverrides);

        result.hasDynamicValues |= resolvedRules.hasDynamicValues;

        auto& propertyOverridesForVSG =
            result.overridesPerVSG[visualStateGroup];
        std::wstring elementInstanceXaml;
        std::vector<std::pair<DependencyProperty, std::wstring>>
            elementInstanceCells;
        for (const auto& [property, valuesPerVisualState] :
             resolvedRules.propertyOverrides) {
            bool propertyInserted = propertiesAdded.insert(property).second;
            if (!propertyInserted) {
                continue;
            }

            auto& propertyOverrides = propertyOverridesForVSG[property];
            for (const auto& [visualState, value] : valuesPerVisualState) {
                propertyOverrides.insert({visualState, value});
            }

            if (auto it = resolvedRules.elementInstanceSetters.find(property);
                it != resolvedRules.elementInstanceSetters.end()) {
                for (const auto& [visualState, setterXaml] : it->second) {
                    elementInstanceXaml += setterXaml;
                    elementInstanceCells.push_back({property, visualState});
                }
            }
        }

        // On failure, the element keeps the values shared with other elements.
        if (!elementInstanceCells.empty()) {
            try {
                auto style = GetStyleFromXamlSettersWithFallbackType(
                    override.elementMatcher.type, fallbackType,
                    elementInstanceXaml);
                for (size_t i = 0; i < elementInstanceCells.size(); i++) {
                    const auto& [property, visualState] =
                        elementInstanceCells[i];
                    propertyOverridesForVSG[property][visualState] =
                        style.Setters().GetAt(i).as<Setter>().Value();
                }
            } catch (winrt::hresult_error const& ex) {
                Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
            }
        }

        for (const auto& capture : resolvedRules.captures) {
            if (!capturesAdded.insert(capture.varName).second) {
                continue;
            }

            result.captures.push_back(capture);
        }
    }

    std::erase_if(result.overridesPerVSG,
                  [](const auto& item) { return item.second.empty(); });

    return result;
}

struct StyleVariableResolution {
    // Points into state->variables; only valid until that map is next touched,
    // so read it out before doing anything that could apply a style.
    const StyleVariableValue* value = nullptr;
    ElementId owner = ElementId::None;
};

// How well a capture serves a consumer, as a sort key -- smaller is better.
// Captures are ranked by, in order:
//
//  1. Deepest common ancestor with the consumer.
//  2. Shallowest capture element. On a tie the capture that lies on the
//     consumer's own parent chain *is* the common ancestor, so this is what
//     makes a capture on an ancestor beat one on a cousin below it.
//  3. Registration order, applied by the callers below keeping the last of
//     equal keys. Only a last resort, but latest-wins is the useful direction:
//     a host that rebuilds a subtree often leaves the previous copy in the tree
//     beside the new one, and a consumer above both ties on the keys above.
//     The newer capture is the live one.
//
// The closest capture wins even when its value is opaque, in which case the
// consuming style is skipped rather than falling through to a farther capture
// that happens to be usable.
std::pair<int, int> StyleVariableCaptureRank(
    ElementTreeNode const* consumerNode,
    ElementTreeNode const* captureNode) {
    int lcaDepth = ElementTreeLcaDepth(consumerNode, captureNode);
    int captureDepth = captureNode ? static_cast<int>(captureNode->depth)
                                   : std::numeric_limits<int>::max();
    return {-lcaDepth, captureDepth};
}

// Pick the capture of `varName` that `consumerNode` should read.
StyleVariableResolution FindWinningCapture(
    StyleVariableState* state,
    const std::wstring& varName,
    ElementTreeNode const* consumerNode) {
    StyleVariableResolution result;

    auto it = state->variables.find(varName);
    if (it == state->variables.end() || it->second.empty()) {
        return result;
    }

    const auto& captures = it->second;
    if (captures.size() == 1) {
        // The common case by far: nothing to rank, and the owner's spine node
        // never has to be resolved.
        return {&captures.front().value, captures.front().elementId};
    }

    std::pair<int, int> bestRank;
    for (const auto& capture : captures) {
        ElementTreeNode const* captureNode = nullptr;
        if (auto elementIt =
                g_elementsCustomizationState.find(capture.elementId);
            elementIt != g_elementsCustomizationState.end()) {
            captureNode = EnsureElementTreeNode(elementIt->second);
        }

        auto rank = StyleVariableCaptureRank(consumerNode, captureNode);
        if (!result.value || rank <= bestRank) {
            bestRank = rank;
            result = {&capture.value, capture.elementId};
        }
    }

    return result;
}

// A capture reduced to what ranking needs. The node is held by strong ref so a
// snapshot stays usable even after re-entrant work tears the owning element
// down.
struct StyleVariableCandidate {
    ElementId owner = ElementId::None;
    std::shared_ptr<ElementTreeNode> node;
};

// Resolve every capture's spine node once. A pass that ranks one variable
// against many consumers would otherwise repeat the same lookups per consumer,
// and only the ranking actually varies between them.
std::vector<StyleVariableCandidate> SnapshotStyleVariableCaptures(
    const std::vector<StyleVariableCapture>& captures) {
    std::vector<StyleVariableCandidate> candidates;
    candidates.reserve(captures.size());

    for (const auto& capture : captures) {
        StyleVariableCandidate candidate;
        candidate.owner = capture.elementId;
        if (auto elementIt =
                g_elementsCustomizationState.find(capture.elementId);
            elementIt != g_elementsCustomizationState.end()) {
            auto& elementCustomizationState = elementIt->second;
            EnsureElementTreeNode(elementCustomizationState);
            candidate.node = elementCustomizationState.treeNode;
        }

        candidates.push_back(std::move(candidate));
    }

    return candidates;
}

// The owner FindWinningCapture would pick, ranked from a snapshot. A snapshot
// taken before a re-entrant capture change can go stale, which at worst skips a
// consumer that needed redoing -- the change that invalidated it queues its own
// propagation, and that pass re-snapshots and picks the consumer up.
ElementId PickWinningCaptureOwner(
    const std::vector<StyleVariableCandidate>& candidates,
    ElementTreeNode const* consumerNode) {
    ElementId owner = ElementId::None;
    bool haveBest = false;
    std::pair<int, int> bestRank;

    for (const auto& candidate : candidates) {
        auto rank =
            StyleVariableCaptureRank(consumerNode, candidate.node.get());
        if (!haveBest || rank <= bestRank) {
            haveBest = true;
            bestRank = rank;
            owner = candidate.owner;
        }
    }

    return owner;
}

// What a `{{...}}` expansion needs. `consumerNode` is the consuming element's
// position in the tree, used to pick the closest capture of each name.
struct StyleVariableLookupContext {
    StyleVariableState* state;
    ElementTreeNode const* consumerNode;
    std::vector<StyleVariableDependency>* outDeps;
};

bool IsValidStyleVariableIdentifier(std::wstring_view sv) {
    if (sv.empty()) {
        return false;
    }
    auto isStart = [](wchar_t c) {
        return (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') ||
               c == L'_';
    };
    auto isCont = [&](wchar_t c) {
        return isStart(c) || (c >= L'0' && c <= L'9');
    };
    if (!isStart(sv[0])) {
        return false;
    }
    for (size_t i = 1; i < sv.size(); i++) {
        if (!isCont(sv[i])) {
            return false;
        }
    }
    return true;
}

// Value produced while evaluating a `{{ ... }}` expression: either a number or
// a string. Number literals and numeric variables produce numbers; backtick-
// delimited string literals and string-typed variables produce strings.
struct StyleExpressionValue {
    // Engaged => numeric value; otherwise `text` holds the string value.
    std::optional<double> number;
    std::wstring text;

    static StyleExpressionValue Number(double d) { return {d, std::wstring()}; }
    static StyleExpressionValue String(std::wstring s) {
        return {std::nullopt, std::move(s)};
    }

    bool IsNumber() const { return number.has_value(); }
};

// Thrown by a live skip() call to unwind the evaluator. Not a std::exception,
// so a generic failure handler on the way up does not mistake it for an error.
struct StyleVariableSkipRequested {};

// Recursive-descent evaluator for `{{ ... }}` expressions. Operands: number
// literals, backtick-delimited string literals, style variable references, and
// parenthesized subexpressions. Operators: binary + - * /, unary - / +, the
// comparisons < <= == >= > !=, the conditional operator cond ? a : b, the
// two-arg functions min(a, b) and max(a, b), and skip(), which throws
// StyleVariableSkipRequested so the consuming style is left unapplied.
// Standard math precedence.
// Arithmetic, relational, unary-sign, and min/max operators require numeric
// operands; == and != compare two numbers or two strings; the conditional
// selects one of its (possibly string) branches. Evaluate() formats the result
// to text.
//
// Variable references pushed into outDeps so the dependent style can be
// re-evaluated when those variables change.
class StyleVariableExpressionEvaluator {
   public:
    StyleVariableExpressionEvaluator(std::wstring_view text,
                                     const StyleVariableLookupContext* context)
        : m_text(text), m_context(context) {}

    // Returns the text form of the result: numeric results are formatted with
    // FormatDoubleInvariant, string results are returned verbatim. Throws
    // std::runtime_error on parse / evaluation failure (including when a value
    // is used where the grammar requires a number).
    std::wstring Evaluate() {
        m_pos = 0;
        SkipWhitespace();
        StyleExpressionValue v = ParseExpression();
        SkipWhitespace();
        if (m_pos != m_text.size()) {
            throw std::runtime_error(
                "Unexpected trailing characters in style variable expression");
        }
        if (v.IsNumber()) {
            return FormatDoubleInvariant(*v.number);
        }
        return v.text;
    }

   private:
    void SkipWhitespace() {
        while (m_pos < m_text.size() &&
               (m_text[m_pos] == L' ' || m_text[m_pos] == L'\t' ||
                m_text[m_pos] == L'\r' || m_text[m_pos] == L'\n')) {
            m_pos++;
        }
    }

    bool ConsumeChar(wchar_t c) {
        SkipWhitespace();
        if (m_pos < m_text.size() && m_text[m_pos] == c) {
            m_pos++;
            return true;
        }
        return false;
    }

    // Tries to consume the multi-char operator `op` at the current position
    // (after skipping leading whitespace). The operator must match exactly with
    // no embedded whitespace; advances past it and returns true on success.
    bool ConsumeOperator(std::wstring_view op) {
        SkipWhitespace();
        if (m_text.size() - m_pos >= op.size() &&
            m_text.compare(m_pos, op.size(), op) == 0) {
            m_pos += op.size();
            return true;
        }
        return false;
    }

    // Unwraps a numeric operand. In a dead ternary branch (m_live == false) the
    // value is discarded, so a string operand is tolerated (reported as 0)
    // rather than aborting the whole expression.
    double RequireNumber(const StyleExpressionValue& v) {
        if (v.IsNumber()) {
            return *v.number;
        }
        if (m_live) {
            throw std::runtime_error(
                "Non-numeric value used where a number is required in style "
                "variable expression");
        }
        return 0.0;
    }

    // Equality test for == / !=. Two numbers compare numerically, two strings
    // compare by content. A number/string mismatch is always unequal rather
    // than an error, so `{{var == `` ? default : var}}` can supply a fallback
    // for an undefined variable (which reads as the empty string) without
    // failing when the variable is instead a captured number.
    bool ValuesEqual(const StyleExpressionValue& a,
                     const StyleExpressionValue& b) {
        if (a.IsNumber() && b.IsNumber()) {
            return *a.number == *b.number;
        }
        if (!a.IsNumber() && !b.IsNumber()) {
            return a.text == b.text;
        }
        return false;
    }

    StyleExpressionValue ParseExpression() { return ParseTernary(); }

    // Conditional operator `cond ? thenVal : elseVal`, right-associative.
    // Short-circuit: only the taken branch is evaluated. The untaken branch is
    // still parsed (to advance the position and enforce syntax) with m_live
    // cleared, which suppresses value-level errors (division by zero, a
    // non-numeric / undefined variable, an unknown function), skip(), and
    // dependency capture for that branch.
    StyleExpressionValue ParseTernary() {
        StyleExpressionValue cond = ParseEquality();
        if (!ConsumeChar(L'?')) {
            return cond;
        }
        bool condTrue = RequireNumber(cond) != 0.0;
        bool prevLive = m_live;

        m_live = prevLive && condTrue;
        StyleExpressionValue thenVal = ParseExpression();
        m_live = prevLive;

        if (!ConsumeChar(L':')) {
            throw std::runtime_error(
                "Missing ':' for '?' in style variable expression");
        }

        m_live = prevLive && !condTrue;
        StyleExpressionValue elseVal = ParseTernary();
        m_live = prevLive;

        return condTrue ? thenVal : elseVal;
    }

    StyleExpressionValue ParseEquality() {
        StyleExpressionValue v = ParseRelational();
        while (true) {
            if (ConsumeOperator(L"==")) {
                v = StyleExpressionValue::Number(
                    ValuesEqual(v, ParseRelational()) ? 1.0 : 0.0);
            } else if (ConsumeOperator(L"!=")) {
                v = StyleExpressionValue::Number(
                    ValuesEqual(v, ParseRelational()) ? 0.0 : 1.0);
            } else {
                break;
            }
        }
        return v;
    }

    StyleExpressionValue ParseRelational() {
        StyleExpressionValue v = ParseAdditive();
        while (true) {
            // Match the two-char operators before their single-char prefixes.
            if (ConsumeOperator(L"<=")) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(
                    lhs <= RequireNumber(ParseAdditive()) ? 1.0 : 0.0);
            } else if (ConsumeOperator(L">=")) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(
                    lhs >= RequireNumber(ParseAdditive()) ? 1.0 : 0.0);
            } else if (ConsumeOperator(L"<")) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(
                    lhs < RequireNumber(ParseAdditive()) ? 1.0 : 0.0);
            } else if (ConsumeOperator(L">")) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(
                    lhs > RequireNumber(ParseAdditive()) ? 1.0 : 0.0);
            } else {
                break;
            }
        }
        return v;
    }

    StyleExpressionValue ParseAdditive() {
        StyleExpressionValue v = ParseTerm();
        while (true) {
            SkipWhitespace();
            if (ConsumeChar(L'+')) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(lhs +
                                                 RequireNumber(ParseTerm()));
            } else if (ConsumeChar(L'-')) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(lhs -
                                                 RequireNumber(ParseTerm()));
            } else {
                break;
            }
        }
        return v;
    }

    StyleExpressionValue ParseTerm() {
        StyleExpressionValue v = ParseFactor();
        while (true) {
            SkipWhitespace();
            if (ConsumeChar(L'*')) {
                double lhs = RequireNumber(v);
                v = StyleExpressionValue::Number(lhs *
                                                 RequireNumber(ParseFactor()));
            } else if (ConsumeChar(L'/')) {
                double lhs = RequireNumber(v);
                double rhs = RequireNumber(ParseFactor());
                if (rhs == 0.0) {
                    if (m_live) {
                        throw std::runtime_error(
                            "Division by zero in style variable expression");
                    }
                    // Dead ternary branch: the result is discarded, so skip the
                    // divide instead of throwing or producing inf/nan.
                    v = StyleExpressionValue::Number(lhs);
                } else {
                    v = StyleExpressionValue::Number(lhs / rhs);
                }
            } else {
                break;
            }
        }
        return v;
    }

    StyleExpressionValue ParseFactor() {
        SkipWhitespace();
        if (ConsumeChar(L'+')) {
            return StyleExpressionValue::Number(RequireNumber(ParseFactor()));
        }
        if (ConsumeChar(L'-')) {
            return StyleExpressionValue::Number(-RequireNumber(ParseFactor()));
        }
        return ParsePrimary();
    }

    StyleExpressionValue ParsePrimary() {
        SkipWhitespace();
        if (m_pos >= m_text.size()) {
            throw std::runtime_error(
                "Unexpected end of style variable expression");
        }

        wchar_t c = m_text[m_pos];
        if (c == L'(') {
            m_pos++;
            StyleExpressionValue v = ParseExpression();
            SkipWhitespace();
            if (!ConsumeChar(L')')) {
                throw std::runtime_error(
                    "Missing ')' in style variable expression");
            }
            return v;
        }

        if (c == L'`') {
            return ParseStringLiteral();
        }

        if ((c >= L'0' && c <= L'9') || c == L'.') {
            return StyleExpressionValue::Number(ParseNumberLiteral());
        }

        if ((c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') || c == L'_') {
            return ParseIdentifierOrCall();
        }

        throw std::runtime_error(
            "Unexpected character in style variable expression");
    }

    // Backtick-delimited string literal. A doubled backtick encodes one literal
    // backtick character; every other character is taken verbatim. Backtick is
    // used (rather than a quote) so that literals don't clash with the string
    // quoting of YAML settings or with the double quotes of XAML attributes,
    // inside which these expressions often appear. The literal must be closed
    // before the end of the expression.
    StyleExpressionValue ParseStringLiteral() {
        m_pos++;  // Skip the opening backtick.
        std::wstring out;
        while (m_pos < m_text.size()) {
            wchar_t c = m_text[m_pos];
            if (c == L'`') {
                if (m_pos + 1 < m_text.size() && m_text[m_pos + 1] == L'`') {
                    out.push_back(L'`');
                    m_pos += 2;
                    continue;
                }
                m_pos++;
                return StyleExpressionValue::String(std::move(out));
            }
            out.push_back(c);
            m_pos++;
        }
        throw std::runtime_error(
            "Unterminated string literal in style variable expression");
    }

    double ParseNumberLiteral() {
        size_t start = m_pos;
        bool sawDigit = false;
        bool sawDot = false;
        while (m_pos < m_text.size()) {
            wchar_t c = m_text[m_pos];
            if (c >= L'0' && c <= L'9') {
                sawDigit = true;
                m_pos++;
            } else if (c == L'.' && !sawDot) {
                sawDot = true;
                m_pos++;
            } else {
                break;
            }
        }
        if (m_pos < m_text.size() &&
            (m_text[m_pos] == L'e' || m_text[m_pos] == L'E')) {
            m_pos++;
            if (m_pos < m_text.size() &&
                (m_text[m_pos] == L'+' || m_text[m_pos] == L'-')) {
                m_pos++;
            }
            while (m_pos < m_text.size() && m_text[m_pos] >= L'0' &&
                   m_text[m_pos] <= L'9') {
                m_pos++;
            }
        }
        if (!sawDigit) {
            throw std::runtime_error(
                "Bad number literal in style variable expression");
        }
        auto parsed = ParseDoubleInvariant(m_text.substr(start, m_pos - start));
        if (!parsed) {
            throw std::runtime_error(
                "Bad number literal in style variable expression");
        }
        return *parsed;
    }

    StyleExpressionValue ParseIdentifierOrCall() {
        size_t start = m_pos;
        while (m_pos < m_text.size()) {
            wchar_t c = m_text[m_pos];
            if ((c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') ||
                (c >= L'0' && c <= L'9') || c == L'_') {
                m_pos++;
            } else {
                break;
            }
        }
        std::wstring_view ident = m_text.substr(start, m_pos - start);
        SkipWhitespace();
        if (m_pos < m_text.size() && m_text[m_pos] == L'(') {
            m_pos++;
            if (ident == L"skip") {
                if (!ConsumeChar(L')')) {
                    throw std::runtime_error(
                        "skip() takes no arguments in style variable "
                        "expression");
                }
                if (m_live) {
                    throw StyleVariableSkipRequested{};
                }
                // Dead ternary branch: value discarded.
                return StyleExpressionValue::Number(0.0);
            }
            double a = RequireNumber(ParseExpression());
            if (!ConsumeChar(L',')) {
                throw std::runtime_error(
                    "Expected ',' in min/max style variable call");
            }
            double b = RequireNumber(ParseExpression());
            if (!ConsumeChar(L')')) {
                throw std::runtime_error(
                    "Missing ')' after min/max style variable call");
            }
            if (ident == L"min") {
                return StyleExpressionValue::Number((a < b) ? a : b);
            }
            if (ident == L"max") {
                return StyleExpressionValue::Number((a > b) ? a : b);
            }
            if (m_live) {
                throw std::runtime_error(
                    "Unknown function in style variable expression");
            }
            // Dead ternary branch: value discarded, don't fail on the name.
            return StyleExpressionValue::Number(0.0);
        }
        return LookupVariable(std::wstring(ident));
    }

    StyleExpressionValue LookupVariable(const std::wstring& name) {
        // In a dead ternary branch (m_live == false) the value is discarded, so
        // skip the lookup along with dependency capture and the value-level
        // errors below; the branch must not abort the whole expression, and
        // every operator tolerates a string operand while not live.
        if (!m_live) {
            return StyleExpressionValue::String(L"");
        }

        auto resolution =
            FindWinningCapture(m_context->state, name, m_context->consumerNode);

        if (m_context->outDeps) {
            m_context->outDeps->push_back({name, resolution.owner});
        }
        if (!resolution.value) {
            Wh_Log(L"Style variable '%s' not defined; treating as empty string",
                   name.c_str());
            // Undefined reads as the empty string sentinel, so `{{var == `` ?
            // default : var}}` can detect the undefined state and substitute a
            // fallback. Arithmetic on an undefined variable then fails
            // RequireNumber and skips the style, rather than silently using 0.
            return StyleExpressionValue::String(L"");
        }
        if (resolution.value->numeric) {
            return StyleExpressionValue::Number(*resolution.value->numeric);
        }
        // Non-numeric primitive (e.g. a captured string property): usable as a
        // string operand.
        if (resolution.value->substitutable) {
            return StyleExpressionValue::String(resolution.value->stringForm);
        }
        // Opaque capture (brush, thickness, etc.): no value form usable in an
        // expression.
        throw std::runtime_error(
            "Style variable used in expression is not a primitive value");
    }

    std::wstring_view m_text;
    const StyleVariableLookupContext* m_context;
    size_t m_pos = 0;
    // When false, we're parsing (but discarding) the untaken branch of a
    // ternary; value-level errors and dependency capture are suppressed.
    bool m_live = true;
};

// Evaluate a single expression body (the text between `{{` and `}}`). If the
// body is a bare identifier, returns the variable's `stringForm` directly --
// but only when the captured value is a primitive type flagged `substitutable`
// (numeric, boolean, or string). Missing variables and opaque-type captures
// both cause this function to return std::nullopt, at which point
// ExpandStyleVariables aborts the whole expansion and the consuming style is
// skipped. This matches the arithmetic path's behaviour of failing closed
// rather than substituting a value that won't parse. A live skip() call unwinds
// through here as StyleVariableSkipRequested.
std::optional<std::wstring> EvaluateStyleVariableExpression(
    std::wstring_view exprText,
    const StyleVariableLookupContext* context) {
    auto trimmed = TrimStringView(exprText);
    if (trimmed.empty()) {
        Wh_Log(L"Empty style variable expression");
        return std::nullopt;
    }

    if (IsValidStyleVariableIdentifier(trimmed)) {
        std::wstring name(trimmed);
        auto resolution =
            FindWinningCapture(context->state, name, context->consumerNode);
        if (context->outDeps) {
            context->outDeps->push_back({name, resolution.owner});
        }
        if (!resolution.value) {
            Wh_Log(L"Style variable '%s' not yet defined; skipping style",
                   name.c_str());
            return std::nullopt;
        }
        if (!resolution.value->substitutable) {
            Wh_Log(
                L"Style variable '%s' is not substitutable (captured type "
                L"'%s'); skipping style",
                name.c_str(), resolution.value->stringForm.c_str());
            return std::nullopt;
        }
        return resolution.value->stringForm;
    }

    try {
        StyleVariableExpressionEvaluator eval(trimmed, context);
        return eval.Evaluate();
    } catch (StyleVariableSkipRequested const&) {
        Wh_Log(L"skip() reached in '%.*s'; leaving style unapplied",
               static_cast<int>(trimmed.size()), trimmed.data());
        throw;
    } catch (std::exception const& ex) {
        Wh_Log(L"Style variable expression failed: %S (in '%.*s')", ex.what(),
               static_cast<int>(trimmed.size()), trimmed.data());
        return std::nullopt;
    }
}

// Walks the input text, repeatedly expanding the innermost `{{ ... }}`
// substitution. Returns std::nullopt on parse failure (and logs a warning); a
// StyleVariableSkipRequested from an expression propagates out.
//
// Inner-matching rule: the first `}}` is paired with the *rightmost* `{{` that
// precedes it. So `{{{x}}}` -> `{` + value-of-x + `}` (literal outer braces).
//
// Substituted text is treated as literal (no further `{{...}}` expansion of the
// substituted output) to keep behavior predictable.
std::optional<std::wstring> ExpandStyleVariables(
    std::wstring_view input,
    const StyleVariableLookupContext* context) {
    std::wstring result(input);
    size_t scanFrom = 0;

    while (true) {
        size_t closePos = std::wstring::npos;
        for (size_t i = scanFrom; i + 1 < result.size(); i++) {
            if (result[i] == L'}' && result[i + 1] == L'}') {
                closePos = i;
                break;
            }
        }
        if (closePos == std::wstring::npos) {
            break;
        }

        // Find rightmost `{{` strictly before closePos. Search from closePos -
        // 1 downward; the pair occupies indices (j-1, j).
        size_t openPos = std::wstring::npos;
        if (closePos >= 2) {
            for (size_t j = closePos - 1; j >= 1; j--) {
                if (result[j - 1] == L'{' && result[j] == L'{') {
                    openPos = j - 1;
                    break;
                }
                if (j == 1) {
                    break;
                }
            }
        }

        if (openPos == std::wstring::npos) {
            Wh_Log(L"Unmatched '}}' in style value at offset %zu", closePos);
            return std::nullopt;
        }

        std::wstring_view exprText(result.data() + openPos + 2,
                                   closePos - openPos - 2);
        auto expanded = EvaluateStyleVariableExpression(exprText, context);
        if (!expanded) {
            return std::nullopt;
        }

        size_t spanLen = closePos + 2 - openPos;
        result.replace(openPos, spanLen, *expanded);
        scanFrom = openPos + expanded->size();
    }

    return result;
}

// Read a property's current effective value and convert it to a
// StyleVariableValue suitable for `{{Var}}` substitution. Numeric primitives
// produce both string + numeric forms and are flagged substitutable; boolean
// and string primitives are flagged substitutable but have no numeric form.
// Opaque types (brushes, thicknesses, etc.) record only the captured class name
// as a diagnostic and are NOT flagged substitutable -- the bare- identifier
// substitution path skips them rather than emitting a class name into the XAML
// output.
StyleVariableValue ReadCapturedStyleVariableValue(FrameworkElement element,
                                                  DependencyProperty property) {
    StyleVariableValue out;

    auto elementDo = element.as<DependencyObject>();
    winrt::Windows::Foundation::IInspectable value{nullptr};
    // Get effective value so layout-driven properties like ActualWidth (which
    // never have a local value) still capture.
    try {
        value = elementDo.GetValue(property);
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
    if (!value || value == DependencyProperty::UnsetValue()) {
        out.stringForm = L"";
        return out;
    }

    try {
        if (auto unboxed = TryUnboxPropertyValue(value)) {
            out.stringForm = FormatUnboxedPropertyValue(*unboxed);
            out.numeric = UnboxedPropertyValueAsNumeric(*unboxed);
            out.substitutable = true;
            return out;
        }

        // Opaque value (brush, thickness, etc.). Stored as a diagnostic only;
        // not flagged substitutable, so bare `{{Var}}` skips the consuming
        // style with a clear log message rather than emitting `className` into
        // the XAML.
        out.stringForm = std::wstring(winrt::get_class_name(value));
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        out.stringForm = L"";
    }
    return out;
}

// Remove this (elementId, property) entry from the consumer lists of every
// variable named in oldDeps, then add it for every variable named in newDeps.
// `fallbackClassName` is stored on each newly-added consumer entry so the
// per-consumer context is preserved across propagations; it is irrelevant when
// newDeps is empty (pure-removal calls from the cleanup paths).
void UpdateStyleVariableConsumers(
    StyleVariableState* state,
    ElementId elementId,
    DependencyProperty property,
    PCWSTR fallbackClassName,
    const std::vector<StyleVariableDependency>& oldDeps,
    const std::vector<StyleVariableDependency>& newDeps) {
    if (!state) {
        // Without a registry there is nothing to clean up, and nowhere to
        // route propagations for new registrations (newDeps).
        return;
    }

    for (const auto& dep : oldDeps) {
        auto it = state->consumers.find(dep.name);
        if (it == state->consumers.end()) {
            continue;
        }
        auto& consumers = it->second;
        ReleaseStyleVariableElementRefs(
            state, elementId,
            std::erase_if(consumers, [&](const StyleVariableConsumer& c) {
                return c.elementId == elementId && c.property == property;
            }));
        if (consumers.empty()) {
            state->consumers.erase(it);
        }
    }

    std::wstring fallbackClassNameStr =
        fallbackClassName ? fallbackClassName : L"";
    for (const auto& dep : newDeps) {
        auto& consumers = state->consumers[dep.name];
        bool already = std::any_of(consumers.begin(), consumers.end(),
                                   [&](const StyleVariableConsumer& c) {
                                       return c.elementId == elementId &&
                                              c.property == property;
                                   });
        if (!already) {
            consumers.push_back({elementId, property, fallbackClassNameStr});
            AddStyleVariableElementRef(state, elementId);
        }
    }
}

// Value comparison of `a` and `b` as boxes of the first struct type in
// T, Ts... that `a` is a box of; nullopt when it is none of them.
template <typename T, typename... Ts>
std::optional<bool> SameBoxedStruct(
    winrt::Windows::Foundation::IInspectable const& a,
    winrt::Windows::Foundation::IInspectable const& b) {
    if (auto ra = a.try_as<winrt::Windows::Foundation::IReference<T>>()) {
        auto rb = b.try_as<winrt::Windows::Foundation::IReference<T>>();
        return rb && ra.Value() == rb.Value();
    }
    if constexpr (sizeof...(Ts) > 0) {
        return SameBoxedStruct<Ts...>(a, b);
    } else {
        return std::nullopt;
    }
}

// Whether two values read from a property are the same local value. XAML boxes
// value types anew on every read, so those compare by value: primitives and
// enums through TryUnboxPropertyValue, then the struct types styles commonly
// set. Any other boxed value type is taken as unchanged if
// `unknownBoxedValuesSame` is set: adopting a value that may be the mod's own
// would leave it in place on cleanup, the worse mistake. Reference types,
// UnsetValue included, compare by identity.
bool SameLocalValue(winrt::Windows::Foundation::IInspectable const& a,
                    winrt::Windows::Foundation::IInspectable const& b,
                    bool unknownBoxedValuesSame = true) {
    if (a == b) {
        return true;
    }
    if (!a || !b) {
        return false;
    }

    auto ua = TryUnboxPropertyValue(a);
    auto ub = TryUnboxPropertyValue(b);
    if (ua || ub) {
        return ua && ub &&
               std::visit(
                   [](auto const& x, auto const& y) -> bool {
                       using X = std::decay_t<decltype(x)>;
                       if constexpr (!std::is_same_v<
                                         X, std::decay_t<decltype(y)>>) {
                           return false;
                       } else if constexpr (std::is_floating_point_v<X>) {
                           return x == y || (std::isnan(x) && std::isnan(y));
                       } else {
                           return x == y;
                       }
                   },
                   *ua, *ub);
    }

    if (auto same = SameBoxedStruct<
            Thickness, CornerRadius, GridLength,
            winrt::Windows::Foundation::Point, winrt::Windows::Foundation::Size,
            winrt::Windows::Foundation::Rect, winrt::Windows::UI::Color,
            winrt::Windows::UI::Text::FontWeight>(a, b)) {
        return *same;
    }

    auto isBoxedValue = [](winrt::Windows::Foundation::IInspectable const& v) {
        return v.try_as<winrt::Windows::Foundation::IPropertyValue>() !=
                   nullptr ||
               std::wstring_view(winrt::get_class_name(v))
                   .starts_with(L"Windows.Foundation.IReference`1<");
    };
    return unknownBoxedValuesSame && isBoxedValue(a) && isBoxedValue(b);
}

// Whether templates are known to bind the property, by name, with a
// TemplateBinding to a property of another name, such as a ScrollBar's
// Visibility to ComputedVerticalScrollBarVisibility. Tallied from the control
// templates of the Windows SDK's generic.xaml and of WinUI.
bool IsTemplateBoundToOtherName(FrameworkElement const& element,
                                std::wstring_view name) {
    // Bound to a property of another name in about a quarter of the templates
    // or more.
    static constexpr std::wstring_view kOftenOtherName[] = {
        L"AllowDrop",
        L"CanDragItems",
        L"CanReorderItems",
        L"Child",
        L"Command",
        L"CommandParameter",
        L"Components",
        L"Content",
        L"ContentMargin",
        L"ContentTemplate",
        L"DataContext",
        L"Fill",
        L"Glyph",
        L"HorizontalAlignment",
        L"IsEnabled",
        L"ItemContainerStyle",
        L"ItemContainerStyleSelector",
        L"ItemTemplate",
        L"ItemTemplateSelector",
        L"ItemsSource",
        L"Margin",
        L"Maximum",
        L"MaximumRowsOrColumns",
        L"Opacity",
        L"RequestedTheme",
        L"Shape",
        L"Source",
        L"Stroke",
        L"StrokeThickness",
        L"Style",
        L"Text",
        L"To",
        L"Value",
        L"VerticalAlignment",
        L"ViewportSize",
        L"Visibility",
    };
    if (std::ranges::find(kOftenOtherName, name) != std::end(kOftenOtherName)) {
        return true;
    }

    // Bound to a property of another name only in the templates of these
    // controls, by property.
    static constexpr std::pair<std::wstring_view, std::wstring_view>
        kOtherNameByControl[] = {
            {L"Background", L"CalendarView"},
            {L"Background", L"SplitView"},
            {L"ContentTemplateSelector", L"Expander"},
            {L"FontSize", L"TreeViewItem"},
            {L"Foreground", L"CalendarView"},
            {L"Foreground", L"TreeViewItem"},
            {L"Height", L"Button"},
            {L"Height", L"ProgressBar"},
            {L"Width", L"Button"},
            {L"Width", L"NavigationView"},
            {L"Width", L"TextBox"},
        };
    if (std::ranges::find(
            kOtherNameByControl, name,
            &std::pair<std::wstring_view, std::wstring_view>::first) ==
        std::end(kOtherNameByControl)) {
        return false;
    }

    // The templated parent is taken to be the nearest Control ancestor.
    for (auto parent = Media::VisualTreeHelper::GetParent(element); parent;
         parent = Media::VisualTreeHelper::GetParent(parent)) {
        if (!parent.try_as<Controls::Control>()) {
            continue;
        }

        auto fullClassName = winrt::get_class_name(parent);
        std::wstring_view className = fullClassName;
        className = className.substr(className.rfind(L'.') + 1);
        return std::ranges::find(
                   kOtherNameByControl,
                   std::pair<std::wstring_view, std::wstring_view>{
                       name, className}) != std::end(kOtherNameByControl);
    }

    return false;
}

// A TemplateBinding can't be set again, so a binding to the templated parent's
// property of the same name stands in for one. It's kept only if it gives back
// the value the property had, which also rules out most bindings to a property
// of another name that IsTemplateBoundToOtherName doesn't know of.
bool BindToTemplatedParent(
    FrameworkElement const& element,
    DependencyProperty const& property,
    winrt::Windows::Foundation::IInspectable const& value) {
    auto name = GetPropertyName(property);
    if (name.empty() || IsTemplateBoundToOtherName(element, name)) {
        return false;
    }

    try {
        Data::RelativeSource relativeSource;
        relativeSource.Mode(Data::RelativeSourceMode::TemplatedParent);
        Data::Binding binding;
        binding.RelativeSource(relativeSource);
        binding.Path(PropertyPath(name));
        element.SetBinding(property, binding);
        if (SameLocalValue(element.GetAnimationBaseValue(property), value,
                           /*unknownBoxedValuesSame=*/false)) {
            Wh_Log(L"Bound %s to the templated parent", name.c_str());
            return true;
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    Wh_Log(L"Binding %s to the templated parent didn't give back its value",
           name.c_str());
    return false;
}

// Puts back the value the property had before the style. The target's image
// entry goes with the style's value: a retry would put that image back, and the
// restored image's load events would be taken for it.
void RestoreOriginalValue(DependencyObject elementDo,
                          DependencyProperty property,
                          OriginalValue const& originalValue) {
    UntrackImageTarget(elementDo, property);

    auto element = elementDo.try_as<FrameworkElement>();
    if (element && originalValue.binding) {
        try {
            element.SetBinding(property, originalValue.binding);
            return;
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    if (element && originalValue.templateBound &&
        BindToTemplatedParent(element, property, originalValue.value)) {
        return;
    }

    SetOrClearValue(elementDo, property, originalValue.value,
                    /*initialApply=*/false, /*styleValue=*/false);
}

// Before animating a property of a brush or a transform, such as Fill.Color in
// ProgressBar's paused state, XAML replaces the value with a copy of it, unless
// the value is such a copy itself. Whether `value` is one shows in whether a
// storyboard that targets it through a holder replaces the holder's value.
bool IsXamlAnimationCopy(
    winrt::Windows::Foundation::IInspectable const& value) {
    DependencyObject holder{nullptr};
    DependencyProperty property{nullptr};
    PCWSTR path = nullptr;
    if (value.try_as<Media::SolidColorBrush>() ||
        value.try_as<Media::LinearGradientBrush>()) {
        holder = Controls::Border();
        property = Controls::Border::BackgroundProperty();
        path = L"(Border.Background).(Brush.Opacity)";
    } else if (value.try_as<Media::Transform>()) {
        // A path which doesn't resolve is an error, so it names a property of
        // the transform's own type.
        holder = Media::SolidColorBrush();
        property = Media::Brush::TransformProperty();
        if (value.try_as<Media::TranslateTransform>()) {
            path = L"(Brush.Transform).(TranslateTransform.X)";
        } else if (value.try_as<Media::ScaleTransform>()) {
            path = L"(Brush.Transform).(ScaleTransform.ScaleX)";
        } else if (value.try_as<Media::RotateTransform>()) {
            path = L"(Brush.Transform).(RotateTransform.Angle)";
        } else if (value.try_as<Media::SkewTransform>()) {
            path = L"(Brush.Transform).(SkewTransform.AngleX)";
        } else if (value.try_as<Media::CompositeTransform>()) {
            path = L"(Brush.Transform).(CompositeTransform.Rotation)";
        } else if (value.try_as<Media::MatrixTransform>()) {
            path = L"(Brush.Transform).(MatrixTransform.Matrix)";
        } else if (value.try_as<Media::TransformGroup>()) {
            path = L"(Brush.Transform).(TransformGroup.Children)";
        }
    }

    if (!path) {
        return false;
    }

    try {
        holder.SetValue(property, value);
        // Without key frames, beginning the storyboard only resolves the path.
        Media::Animation::ObjectAnimationUsingKeyFrames animation;
        Media::Animation::Storyboard::SetTarget(animation, holder);
        Media::Animation::Storyboard::SetTargetProperty(animation, path);
        Media::Animation::Storyboard storyboard;
        storyboard.Children().Append(animation);
        storyboard.Begin();
        storyboard.Stop();
        return holder.ReadLocalValue(property) == value;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return false;
    }
}

// Whether `value` is XAML's animation copy of `applied`. XAML copies only the
// property's current value, so a copy of the same type is taken to be one of
// `applied`.
bool IsAnimationCopy(winrt::Windows::Foundation::IInspectable const& value,
                     winrt::Windows::Foundation::IInspectable const& applied) {
    return value && applied && value != applied &&
           winrt::get_class_name(value) == winrt::get_class_name(applied) &&
           IsXamlAnimationCopy(value);
}

// XAML's animation copy of a XamlCompositionBrushBase is an instance of that
// base class itself, which nothing else creates. It lacks the original's
// composition brush, so it renders nothing.
bool IsCompositionBrushCopy(
    winrt::Windows::Foundation::IInspectable const& value) {
    return value && std::wstring_view(winrt::get_class_name(value)) ==
                        winrt::name_of<Media::XamlCompositionBrushBase>();
}

// Let XAML's animation copy of the applied value stand in for it. Applying the
// value again would make the running animation change it in place, for every
// element that shares it. A composition brush's copy renders nothing, so it
// isn't taken.
bool TakeAnimationCopyAsApplied(
    FrameworkElement element,
    DependencyProperty property,
    ElementPropertyCustomizationState* propertyCustomizationState) {
    auto localValue = element.ReadLocalValue(property);
    if (!IsAnimationCopy(localValue,
                         propertyCustomizationState->lastAppliedValue)) {
        return false;
    }

    Wh_Log(L"Taking animation copy of the applied value");
    propertyCustomizationState->lastAppliedValue = localValue;
    return true;
}

// Record a write by something other than the mod as the property's pre-style
// value. A local value still equal to the one the mod applied means nothing
// external happened (animating the property changes only the effective value),
// and adopting the mod's own brush would make it survive cleanup and crash when
// the DLL is unloaded. An image which a retry assigned is the mod's too, and so
// is XAML's animation copy of the applied value.
void AdoptExternalValueAsOriginal(
    FrameworkElement element,
    DependencyProperty property,
    ElementPropertyCustomizationState* propertyCustomizationState) {
    if (!propertyCustomizationState->customValue) {
        return;
    }
    auto original = ReadOriginalValue(element, property);
    auto const& localValue = original.value;
    if (!SameLocalValue(localValue,
                        propertyCustomizationState->lastAppliedValue) &&
        !IsImageRetryValue(element, property, localValue) &&
        !IsCompositionBrushCopy(localValue) &&
        !IsAnimationCopy(localValue,
                         propertyCustomizationState->lastAppliedValue)) {
        propertyCustomizationState->originalValue = std::move(original);
    }
}

// Put the property back to its pre-style value and forget what was applied.
// Leaves the dynamic template alone, so a later variable change can apply the
// style again.
void UnapplyStyleValue(
    FrameworkElement element,
    DependencyProperty property,
    ElementPropertyCustomizationState* propertyCustomizationState) {
    AdoptExternalValueAsOriginal(element, property, propertyCustomizationState);
    if (propertyCustomizationState->originalValue) {
        bool wasModifying = g_elementPropertyModifying;
        g_elementPropertyModifying = true;
        RestoreOriginalValue(element, property,
                             *propertyCustomizationState->originalValue);
        g_elementPropertyModifying = wasModifying;
        propertyCustomizationState->originalValue.reset();
    }
    propertyCustomizationState->lastAppliedValue = nullptr;
    propertyCustomizationState->customValue.reset();
}

// Re-evaluate the dynamic template stored on `propertyCustomizationState` and
// return the resolved IInspectable / XamlBlurBrushParams ready to be applied.
// Updates the (elementId, property) -> state->consumers registry to match the
// freshly computed dependency set so future variable changes route to this
// property. The dependency registry is committed *before* the final XAML
// resolution attempt: ExpandStyleVariables records every variable name it scans
// into newDeps even on partial parse failure, which lets a future change to any
// of those variables re-enter this function and retry. The trade-off is that on
// resolution failure the caller's last-good `customValue` is preserved (we
// return std::nullopt and the caller leaves the property as-is); this
// self-heals on the next variable change.
//
// `fallbackClassName` is the consumer-element's own fallback class name (the
// one that was used when matching the consumer's target rule), which is
// generally NOT the same as the capturer's. It is what
// ResolveExpandedSinglePropertyValue feeds to the synthetic <Style> used to
// re-parse the rule body, and it is also stored on each new
// StyleVariableConsumer entry so subsequent propagations route through this
// same context.
//
// `elementCustomizationState` is the consumer's own entry when the caller
// already has it, saving the lookup needed to rank captures by proximity; pass
// nullptr to have it looked up from `elementId`.
//
// Returns std::nullopt if the state has no template, expansion failed, or XAML
// resolution failed. A skip() in the rule body also yields std::nullopt, after
// putting the property back to its original value.
std::optional<PropertyOverrideValue> ResolveDynamicStyleValue(
    StyleVariableState* state,
    ElementId elementId,
    FrameworkElement element,
    DependencyProperty property,
    PCWSTR fallbackClassName,
    ElementPropertyCustomizationState* propertyCustomizationState,
    ElementCustomizationState* elementCustomizationState) {
    if (!propertyCustomizationState->dynamicTemplate) {
        return std::nullopt;
    }

    const auto& tmpl = *propertyCustomizationState->dynamicTemplate;

    if (!elementCustomizationState) {
        if (auto it = g_elementsCustomizationState.find(elementId);
            it != g_elementsCustomizationState.end()) {
            elementCustomizationState = &it->second;
        }
    }

    ElementTreeNode const* consumerNode =
        elementCustomizationState
            ? EnsureElementTreeNode(*elementCustomizationState)
            : nullptr;

    std::vector<StyleVariableDependency> newDeps;
    StyleVariableLookupContext context{state, consumerNode, &newDeps};
    std::optional<std::wstring> expanded;
    bool skipped = false;
    try {
        expanded = ExpandStyleVariables(tmpl.rawValue, &context);
    } catch (StyleVariableSkipRequested const&) {
        skipped = true;
    }

    UpdateStyleVariableConsumers(
        state, elementId, property, fallbackClassName,
        propertyCustomizationState->variableDependencies, newDeps);
    propertyCustomizationState->variableDependencies = std::move(newDeps);

    if (skipped) {
        // Every variable that decides whether skip() is reached was read
        // before it, so targeted propagation still reaches this property.
        propertyCustomizationState->lastResolveFailed = false;
        UnapplyStyleValue(element, property, propertyCustomizationState);
        return std::nullopt;
    }

    if (!expanded) {
        propertyCustomizationState->lastResolveFailed = true;
        return std::nullopt;
    }

    auto typeName = winrt::get_class_name(element);
    auto resolved = ResolveExpandedSinglePropertyValue(
        std::wstring_view(typeName),
        fallbackClassName ? std::wstring_view(fallbackClassName)
                          : winrt::name_of<FrameworkElement>(),
        tmpl.propertyName, *expanded, tmpl.isXamlValue);
    if (!resolved) {
        Wh_Log(
            L"Dynamic style resolution failed for '%s' on %s; keeping "
            L"previously applied value",
            tmpl.propertyName.c_str(), typeName.c_str());
    }
    propertyCustomizationState->lastResolveFailed = !resolved;
    return resolved;
}

// Whether a change to `varName` can alter this property's resolved value.
// `changedOwner` is set when one capture's value changed: only consumers that
// read from that capture are affected. It is empty when the set of captures
// changed instead, in which case `winningOwner` is the capture the consumer
// would read now, and only a consumer whose recorded owner differs needs
// redoing.
bool StyleVariableChangeAffectsConsumer(
    const ElementPropertyCustomizationState& propertyCustomizationState,
    const std::wstring& varName,
    std::optional<ElementId> changedOwner,
    ElementId winningOwner) {
    if (propertyCustomizationState.lastResolveFailed) {
        return true;
    }

    for (const auto& dep : propertyCustomizationState.variableDependencies) {
        if (dep.name != varName) {
            continue;
        }

        return changedOwner ? dep.owner == *changedOwner
                            : dep.owner != winningOwner;
    }

    return false;
}

// Re-evaluate the dependent styles a change to `varName` can actually reach.
// Each consumer carries its own fallbackClassName (recorded when the consumer
// was registered), so propagation uses the consumer's own match-site context to
// re-parse the rule body, even when the capturer was matched against a
// different type/fallback class.
void PropagateStyleVariableChangeCore(StyleVariableState* state,
                                      const std::wstring& varName,
                                      std::optional<ElementId> changedOwner) {
    auto consumersIt = state->consumers.find(varName);
    if (consumersIt == state->consumers.end()) {
        return;
    }

    // Only the ranking varies per consumer, so the captures' spine nodes are
    // resolved once for the whole pass. Needed only when the set of captures
    // changed; a value change routes by the recorded owner instead.
    std::vector<StyleVariableCandidate> candidates;
    if (!changedOwner) {
        if (auto varIt = state->variables.find(varName);
            varIt != state->variables.end()) {
            candidates = SnapshotStyleVariableCaptures(varIt->second);
        }
    }

    auto consumersCopy = consumersIt->second;
    for (const auto& consumer : consumersCopy) {
        auto stateIt = g_elementsCustomizationState.find(consumer.elementId);
        if (stateIt == g_elementsCustomizationState.end()) {
            continue;
        }
        // A reference rather than the iterator: applying a style below can
        // realize children, which re-enters ApplyCustomizations and may rehash
        // g_elementsCustomizationState. Rehashing invalidates iterators but not
        // references to the mapped values. A re-entrant cleanup or re-apply of
        // this same elementId would invalidate both the reference and the loop
        // below, but the re-entrancy is for the newly realized children.
        auto& elementState = stateIt->second;

        auto element = elementState.element;

        // A handful of pointer comparisons against the snapshot above, far
        // cheaper than the re-parse it avoids.
        ElementId winningOwner =
            changedOwner ? ElementId::None
                         : PickWinningCaptureOwner(
                               candidates, EnsureElementTreeNode(elementState));

        PCWSTR consumerFallbackClassName =
            consumer.fallbackClassName.empty()
                ? nullptr
                : consumer.fallbackClassName.c_str();

        for (auto& [vsg, vsgState] : elementState.perVisualStateGroup) {
            auto propIt =
                vsgState->propertyCustomizationStates.find(consumer.property);
            if (propIt == vsgState->propertyCustomizationStates.end()) {
                continue;
            }
            auto& propState = propIt->second;
            if (!propState.dynamicTemplate) {
                continue;
            }

            if (!StyleVariableChangeAffectsConsumer(
                    propState, varName, changedOwner, winningOwner)) {
                continue;
            }

            auto resolved = ResolveDynamicStyleValue(
                state, consumer.elementId, element, consumer.property,
                consumerFallbackClassName, &propState, &elementState);
            if (!resolved) {
                continue;
            }
            AdoptExternalValueAsOriginal(element, consumer.property,
                                         &propState);
            if (!propState.originalValue) {
                propState.originalValue =
                    ReadOriginalValue(element, consumer.property);
            }
            propState.customValue = *resolved;

            bool wasModifying = g_elementPropertyModifying;
            g_elementPropertyModifying = true;
            propState.lastAppliedValue =
                SetOrClearValue(element, consumer.property, *resolved);
            g_elementPropertyModifying = wasModifying;
        }
    }
}

// Notify the styles that depend on `varName`. `changedOwner` names the capture
// whose value changed, or is empty when captures were added or removed.
//
// Applying a style can realize children (running ApplyCustomizations, which
// adds captures) or write a captured property (running a capture callback,
// which g_elementPropertyModifying deliberately does not suppress), so this
// re-enters. Nested calls queue instead of running, and the outermost frame
// drains the queue, which also coalesces a burst into one pass.
void PropagateStyleVariableChange(StyleVariableState* state,
                                  const std::wstring& varName,
                                  std::optional<ElementId> changedOwner) {
    PendingStyleVariablePropagation propagation{state, varName, changedOwner};

    if (g_styleVariablePropagationDepth > 0) {
        auto& pending = g_pendingStyleVariablePropagations;
        if (std::find(pending.begin(), pending.end(), propagation) ==
            pending.end()) {
            pending.push_back(std::move(propagation));
        }
        return;
    }

    StyleVariableStatePin statePin;

    struct DepthScope {
        DepthScope() { g_styleVariablePropagationDepth++; }
        ~DepthScope() { g_styleVariablePropagationDepth--; }
    } depthScope;

    PropagateStyleVariableChangeCore(state, varName, changedOwner);

    // A style that writes a property some rule captures keeps refilling the
    // queue. The unchanged-value fast path settles most such loops within a
    // round or two; a value that oscillates never settles, so give up loudly
    // instead of hanging the UI thread.
    constexpr int kMaxDrainRounds = 32;

    for (int round = 0; !g_pendingStyleVariablePropagations.empty(); round++) {
        if (round >= kMaxDrainRounds) {
            Wh_Log(
                L"Style variables did not settle after %d rounds; dropping %zu "
                L"queued update(s)",
                kMaxDrainRounds, g_pendingStyleVariablePropagations.size());
            g_pendingStyleVariablePropagations.clear();
            break;
        }

        auto pending = std::move(g_pendingStyleVariablePropagations);
        g_pendingStyleVariablePropagations.clear();
        for (const auto& pendingPropagation : pending) {
            PropagateStyleVariableChangeCore(pendingPropagation.state,
                                             pendingPropagation.varName,
                                             pendingPropagation.changedOwner);
        }
    }
}

// std::optional<double>'s operator== follows IEEE (NaN != NaN), which would
// report a NaN capture such as Height=Auto as changed on every re-read.
bool SameNumericValue(const std::optional<double>& a,
                      const std::optional<double>& b) {
    if (a.has_value() != b.has_value()) {
        return false;
    }
    return !a || *a == *b || (std::isnan(*a) && std::isnan(*b));
}

// Store a capture's freshly read value and notify dependents if it changed.
// The comparison is against this capture's own previous value: comparing
// against whichever capture currently wins would silently drop a second
// capturer's change whenever it happened to match. Used by every path that
// publishes a captured value -- the per-property capture callback and the
// SizeChanged catch-all -- so the no-op fast path applies uniformly.
void SetStyleVariableIfChangedAndPropagate(StyleVariableState* state,
                                           const std::wstring& varName,
                                           ElementId owner,
                                           StyleVariableValue value) {
    auto varIt = state->variables.find(varName);
    if (varIt == state->variables.end()) {
        return;
    }

    auto& captures = varIt->second;
    auto it = std::find_if(captures.begin(), captures.end(),
                           [owner](const StyleVariableCapture& capture) {
                               return capture.elementId == owner;
                           });
    if (it == captures.end()) {
        // The capture was torn down between the notification and here.
        return;
    }

    if (it->value.stringForm == value.stringForm &&
        SameNumericValue(it->value.numeric, value.numeric) &&
        it->value.substitutable == value.substitutable) {
        Wh_Log(L"Style variable '%s' unchanged at '%s'", varName.c_str(),
               value.stringForm.c_str());
        return;
    }

    Wh_Log(L"Style variable '%s' changed: '%s' -> '%s'", varName.c_str(),
           it->value.stringForm.c_str(), value.stringForm.c_str());
    it->value = std::move(value);
    PropagateStyleVariableChange(state, varName, owner);
}

// True for layout-driven DPs whose updates do not fire
// RegisterPropertyChangedCallback on UWP, so capture rules on those DPs need
// `FrameworkElement.SizeChanged` as their notification source instead.
bool IsLayoutDrivenSizeProperty(DependencyProperty property) {
    return property == FrameworkElement::ActualWidthProperty() ||
           property == FrameworkElement::ActualHeightProperty();
}

// Wire up `Property=>VarName` capture rules for an element. Called once per
// matched element (captures are not visual-state-aware). Seeds the variables
// from the current property values, registers per-DP property-changed
// callbacks, and -- because UWP's ActualWidth/ActualHeight don't fire those
// callbacks on layout -- subscribes to FrameworkElement.SizeChanged as a
// catch-all that re-reads every active capture on resize.
//
// Seeding writes the captured values into state->variables in a single batch
// (to avoid intermediate inconsistent states for consumers that depend on
// multiple variables from this element) and only then propagates. Every seeded
// name propagates, even one whose value matches an existing capture's: adding a
// capture changes which captures a consumer chooses between, so the consumers
// have to be re-scored regardless of the value. The function does not need the
// capturer's fallbackClassName: each StyleVariableConsumer entry already
// carries its own consumer-side fallback, so propagation routes through the
// right context per consumer.
void SetUpCapturesForElement(StyleVariableState* state,
                             ElementId elementId,
                             FrameworkElement element,
                             const std::vector<CaptureSpec>& captures,
                             ElementCustomizationState* elementState) {
    if (captures.empty()) {
        return;
    }

    auto elementDo = element.as<DependencyObject>();

    std::weak_ptr<StyleVariableState> weakState = state->weak_from_this();

    // Names seeded below, propagated once the whole batch is in place.
    std::vector<std::wstring> seededVarNames;
    seededVarNames.reserve(captures.size());

    // Captures whose source DP is layout-driven (ActualWidth/ActualHeight) need
    // a SizeChanged subscription as their notification source. Collect them so
    // we only subscribe once and only when needed.
    std::vector<std::pair<DependencyProperty, std::wstring>>
        sizeChangedCaptures;

    for (const auto& capture : captures) {
        const auto [it, inserted] =
            elementState->captureCustomizationStates.insert(
                {capture.property, {}});
        if (!inserted) {
            // Same DP captured twice on this element (different rules with the
            // same property); keep the first and warn so the dropped second is
            // not a silent footgun for users who later try to reference the
            // dropped variable in a `{{...}}` substitution.
            Wh_Log(
                L"Capture for property already registered on %s; "
                L"dropping duplicate variable '%s' (kept: '%s')",
                winrt::get_class_name(element).c_str(), capture.varName.c_str(),
                it->second.varName.c_str());
            continue;
        }
        auto& captureState = it->second;
        captureState.varName = capture.varName;

        auto value = ReadCapturedStyleVariableValue(element, capture.property);

        // No entry for this element can exist yet: the insert above rejects a
        // second capture of the same DP, and FindElementPropertyOverrides
        // rejects a second capture of the same name.
        auto& capturesForVar = state->variables[capture.varName];
        Wh_Log(
            L"Seeding capture variable '%s' from %s with value '%s' "
            L"(%zu other capture(s))",
            capture.varName.c_str(), winrt::get_class_name(element).c_str(),
            value.stringForm.c_str(), capturesForVar.size());
        capturesForVar.push_back({elementId, std::move(value)});
        AddStyleVariableElementRef(state, elementId);

        seededVarNames.push_back(capture.varName);

        if (IsLayoutDrivenSizeProperty(capture.property)) {
            sizeChangedCaptures.push_back({capture.property, capture.varName});
            // No property-changed callback: the DP doesn't fire one for layout
            // updates anyway, and SizeChanged below covers it.
            continue;
        }

        std::wstring varName = capture.varName;
        captureState.propertyChangedToken =
            elementDo.RegisterPropertyChangedCallback(
                capture.property,
                [weakState, varName, elementId](DependencyObject sender,
                                                DependencyProperty property) {
                    auto state = weakState.lock();
                    if (!state) {
                        return;
                    }
                    auto element = sender.try_as<FrameworkElement>();
                    if (!element) {
                        return;
                    }
                    auto value =
                        ReadCapturedStyleVariableValue(element, property);
                    SetStyleVariableIfChangedAndPropagate(
                        state.get(), varName, elementId, std::move(value));
                });
    }

    if (!sizeChangedCaptures.empty()) {
        elementState->captureSizeChangedToken = element.SizeChanged(
            [weakState, elementId,
             sizeChangedCaptures = std::move(sizeChangedCaptures)](
                winrt::Windows::Foundation::IInspectable const& sender,
                SizeChangedEventArgs const& e) {
                auto state = weakState.lock();
                if (!state) {
                    return;
                }
                auto element = sender.try_as<FrameworkElement>();
                if (!element) {
                    return;
                }
                Wh_Log(L"SizeChanged on %s: %.3fx%.3f",
                       winrt::get_class_name(element).c_str(),
                       e.NewSize().Width, e.NewSize().Height);
                for (const auto& [property, varName] : sizeChangedCaptures) {
                    auto value =
                        ReadCapturedStyleVariableValue(element, property);
                    SetStyleVariableIfChangedAndPropagate(
                        state.get(), varName, elementId, std::move(value));
                }
            });
    }

    // The new captures may be closer to consumers registered before this
    // element was matched than whatever they were reading.
    for (const auto& varName : seededVarNames) {
        PropagateStyleVariableChange(state, varName, std::nullopt);
    }
}

// Tear down capture subscriptions for an element. Called from
// CleanupCustomizations and UninitializeSettingsAndTap before the
// ElementCustomizationState entry is erased.
void RestoreCapturesForElement(FrameworkElement element,
                               const ElementCustomizationState& elementState) {
    for (const auto& [property, captureState] :
         elementState.captureCustomizationStates) {
        if (!captureState.propertyChangedToken) {
            continue;
        }
        try {
            element.UnregisterPropertyChangedCallback(
                property, captureState.propertyChangedToken);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    if (elementState.captureSizeChangedToken) {
        try {
            element.SizeChanged(elementState.captureSizeChangedToken);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }
}

// Take an element's captures out of the registry, returning the names they were
// under. Other elements may still capture the same names, so a name only
// becomes undefined once its last capture is gone.
std::vector<std::wstring> WithdrawCapturesForElement(
    StyleVariableState* state,
    ElementId elementId,
    const ElementCustomizationState& elementState) {
    std::vector<std::wstring> varNames;

    for (const auto& [property, captureState] :
         elementState.captureCustomizationStates) {
        if (captureState.varName.empty()) {
            continue;
        }

        auto varIt = state->variables.find(captureState.varName);
        if (varIt == state->variables.end()) {
            continue;
        }

        size_t removed = std::erase_if(
            varIt->second, [elementId](const StyleVariableCapture& capture) {
                return capture.elementId == elementId;
            });
        if (!removed) {
            continue;
        }

        ReleaseStyleVariableElementRefs(state, elementId, removed);

        varNames.push_back(captureState.varName);
        if (varIt->second.empty()) {
            state->variables.erase(varIt);
        }
    }

    return varNames;
}

// Put back the captures WithdrawCapturesForElement took out, returning the
// names they're under. Values are read afresh: the capture callbacks drop
// changes for a capture that isn't in the registry.
std::vector<std::wstring> RepublishCapturesForElement(
    StyleVariableState* state,
    ElementId elementId,
    FrameworkElement element,
    const ElementCustomizationState& elementState) {
    std::vector<std::wstring> varNames;

    for (const auto& [property, captureState] :
         elementState.captureCustomizationStates) {
        if (captureState.varName.empty()) {
            continue;
        }

        auto& captures = state->variables[captureState.varName];
        if (std::any_of(captures.begin(), captures.end(),
                        [elementId](const StyleVariableCapture& capture) {
                            return capture.elementId == elementId;
                        })) {
            continue;
        }

        captures.push_back(
            {elementId, ReadCapturedStyleVariableValue(element, property)});
        AddStyleVariableElementRef(state, elementId);

        varNames.push_back(captureState.varName);
    }

    return varNames;
}

void ApplyCustomizationsForVisualStateGroup(
    StyleVariableState* state,
    ElementId elementId,
    FrameworkElement element,
    VisualStateGroup visualStateGroup,
    PCWSTR fallbackClassName,
    PropertyOverrides propertyOverrides,
    std::shared_ptr<ElementCustomizationStateForVisualStateGroup>
        elementCustomizationStateForVisualStateGroup) {
    auto elementDo = element.as<DependencyObject>();

    VisualState currentVisualState(
        visualStateGroup ? visualStateGroup.CurrentState() : nullptr);

    std::wstring currentVisualStateName(
        currentVisualState ? currentVisualState.Name() : L"");

    for (const auto& [property, valuesPerVisualState] : propertyOverrides) {
        const auto [propertyCustomizationStatesIt, inserted] =
            elementCustomizationStateForVisualStateGroup
                ->propertyCustomizationStates.insert({property, {}});
        if (!inserted) {
            continue;
        }

        auto& propertyCustomizationState =
            propertyCustomizationStatesIt->second;

        auto it = valuesPerVisualState.find(currentVisualStateName);
        if (it == valuesPerVisualState.end() &&
            !currentVisualStateName.empty()) {
            it = valuesPerVisualState.find(L"");
        }

        if (it != valuesPerVisualState.end()) {
            std::optional<PropertyOverrideValue> resolved;
            if (auto* tmpl = std::get_if<DynamicStyleTemplate>(&it->second)) {
                propertyCustomizationState.dynamicTemplate = *tmpl;
                resolved = ResolveDynamicStyleValue(
                    state, elementId, element, property, fallbackClassName,
                    &propertyCustomizationState,
                    /*elementCustomizationState=*/nullptr);
            } else {
                resolved = it->second;
            }

            if (resolved) {
                propertyCustomizationState.originalValue =
                    ReadOriginalValue(element, property);
                propertyCustomizationState.customValue = *resolved;
                propertyCustomizationState.lastAppliedValue = SetOrClearValue(
                    element, property, *resolved, /*initialApply=*/true);
            }
        }

        // Shares ownership of the group, which keeps its entries for as long
        // as it lives.
        std::weak_ptr<ElementPropertyCustomizationState>
            weakPropertyCustomizationState =
                std::shared_ptr<ElementPropertyCustomizationState>(
                    elementCustomizationStateForVisualStateGroup,
                    &propertyCustomizationState);

        propertyCustomizationState.propertyChangedToken =
            elementDo.RegisterPropertyChangedCallback(
                property,
                [weakPropertyCustomizationState](DependencyObject sender,
                                                 DependencyProperty property) {
                    if (g_elementPropertyModifying) {
                        return;
                    }

                    auto propertyCustomizationState =
                        weakPropertyCustomizationState.lock();
                    if (!propertyCustomizationState) {
                        return;
                    }

                    auto element = sender.try_as<FrameworkElement>();
                    if (!element) {
                        return;
                    }

                    if (!propertyCustomizationState->customValue) {
                        return;
                    }

                    if (TakeAnimationCopyAsApplied(
                            element, property,
                            propertyCustomizationState.get())) {
                        return;
                    }

                    AdoptExternalValueAsOriginal(
                        element, property, propertyCustomizationState.get());

                    Wh_Log(L"Re-applying style for %s",
                           winrt::get_class_name(element).c_str());

                    g_elementPropertyModifying = true;
                    propertyCustomizationState->lastAppliedValue =
                        SetOrClearValue(
                            element, property,
                            *propertyCustomizationState->customValue);
                    g_elementPropertyModifying = false;
                });
    }

    if (visualStateGroup) {
        std::wstring fallbackClassNameStr =
            fallbackClassName ? fallbackClassName : L"";
        std::weak_ptr<StyleVariableState> weakState = state->weak_from_this();
        std::weak_ptr<ElementCustomizationStateForVisualStateGroup>
            weakElementCustomizationStateForVisualStateGroup =
                elementCustomizationStateForVisualStateGroup;
        elementCustomizationStateForVisualStateGroup
            ->visualStateGroupCurrentStateChangedToken =
            visualStateGroup.CurrentStateChanged(
                [weakState, propertyOverrides, elementId, fallbackClassNameStr,
                 weakElementCustomizationStateForVisualStateGroup](
                    winrt::Windows::Foundation::IInspectable const& sender,
                    VisualStateChangedEventArgs const& e) {
                    auto state = weakState.lock();
                    auto elementCustomizationStateForVisualStateGroup =
                        weakElementCustomizationStateForVisualStateGroup.lock();
                    if (!state ||
                        !elementCustomizationStateForVisualStateGroup) {
                        return;
                    }

                    auto elementStateIt =
                        g_elementsCustomizationState.find(elementId);
                    if (elementStateIt == g_elementsCustomizationState.end()) {
                        return;
                    }

                    auto element = elementStateIt->second.element;

                    Wh_Log(L"Re-applying all styles for %s",
                           winrt::get_class_name(element).c_str());

                    g_elementPropertyModifying = true;

                    auto& propertyCustomizationStates =
                        elementCustomizationStateForVisualStateGroup
                            ->propertyCustomizationStates;

                    PCWSTR fallbackClassNamePtr =
                        fallbackClassNameStr.empty()
                            ? nullptr
                            : fallbackClassNameStr.c_str();

                    for (const auto& [property, valuesPerVisualState] :
                         propertyOverrides) {
                        auto& propertyCustomizationState =
                            propertyCustomizationStates.at(property);

                        auto newState = e.NewState();
                        auto newStateName =
                            std::wstring{newState ? newState.Name() : L""};
                        auto it = valuesPerVisualState.find(newStateName);
                        if (it == valuesPerVisualState.end()) {
                            it = valuesPerVisualState.find(L"");
                            if (it != valuesPerVisualState.end()) {
                                auto oldState = e.OldState();
                                auto oldStateName = std::wstring{
                                    oldState ? oldState.Name() : L""};
                                if (!valuesPerVisualState.contains(
                                        oldStateName)) {
                                    continue;
                                }
                            }
                        }

                        if (it != valuesPerVisualState.end()) {
                            std::optional<PropertyOverrideValue> resolved;
                            if (auto* tmpl = std::get_if<DynamicStyleTemplate>(
                                    &it->second)) {
                                propertyCustomizationState.dynamicTemplate =
                                    *tmpl;
                                resolved = ResolveDynamicStyleValue(
                                    state.get(), elementId, element, property,
                                    fallbackClassNamePtr,
                                    &propertyCustomizationState,
                                    /*elementCustomizationState=*/nullptr);
                            } else {
                                // Transitioning from dynamic to static for this
                                // visual state: clear template metadata and
                                // unregister consumer entries.
                                if (propertyCustomizationState
                                        .dynamicTemplate) {
                                    UpdateStyleVariableConsumers(
                                        state.get(), elementId, property,
                                        /*fallbackClassName=*/nullptr,
                                        propertyCustomizationState
                                            .variableDependencies,
                                        {});
                                    propertyCustomizationState
                                        .variableDependencies.clear();
                                    propertyCustomizationState.dynamicTemplate
                                        .reset();
                                }

                                resolved = it->second;
                            }

                            if (resolved) {
                                AdoptExternalValueAsOriginal(
                                    element, property,
                                    &propertyCustomizationState);
                                if (!propertyCustomizationState.originalValue) {
                                    propertyCustomizationState.originalValue =
                                        ReadOriginalValue(element, property);
                                }

                                propertyCustomizationState.customValue =
                                    *resolved;
                                propertyCustomizationState.lastAppliedValue =
                                    SetOrClearValue(element, property,
                                                    *resolved);
                            }
                        } else {
                            if (propertyCustomizationState.dynamicTemplate) {
                                UpdateStyleVariableConsumers(
                                    state.get(), elementId, property,
                                    /*fallbackClassName=*/nullptr,
                                    propertyCustomizationState
                                        .variableDependencies,
                                    {});
                                propertyCustomizationState.variableDependencies
                                    .clear();
                                propertyCustomizationState.dynamicTemplate
                                    .reset();
                            }
                            UnapplyStyleValue(element, property,
                                              &propertyCustomizationState);
                        }
                    }

                    g_elementPropertyModifying = false;
                });
    }
}

void RestoreCustomizationsForVisualStateGroup(
    StyleVariableState* state,
    ElementId elementId,
    FrameworkElement element,
    VisualStateGroup visualStateGroup,
    const ElementCustomizationStateForVisualStateGroup&
        elementCustomizationStateForVisualStateGroup) {
    // Before the properties are restored, so that a visual state change which
    // restoring one causes can't apply the style again.
    if (visualStateGroup && elementCustomizationStateForVisualStateGroup
                                .visualStateGroupCurrentStateChangedToken) {
        try {
            visualStateGroup.CurrentStateChanged(
                elementCustomizationStateForVisualStateGroup
                    .visualStateGroupCurrentStateChangedToken);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    for (const auto& [property, propState] :
         elementCustomizationStateForVisualStateGroup
             .propertyCustomizationStates) {
        try {
            element.UnregisterPropertyChangedCallback(
                property, propState.propertyChangedToken);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }

        if (!propState.variableDependencies.empty()) {
            UpdateStyleVariableConsumers(state, elementId, property,
                                         /*fallbackClassName=*/nullptr,
                                         propState.variableDependencies, {});
        }

        if (propState.originalValue) {
            RestoreOriginalValue(element, property, *propState.originalValue);
        }
    }
}

// Quantize a size to the nearest 0.5px so signatures and comparisons aren't
// thrown off by sub-pixel jitter.
long long QuantizeLayoutSize(double value) {
    if (value < 0 || std::isnan(value)) {
        return 0;
    }
    return static_cast<long long>(value * 2 + 0.5);
}

bool IsTaskbarTopLevelWindow(HWND hWnd) {
    WCHAR className[32];
    if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
        return false;
    }

    return _wcsicmp(className, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0;
}

// The repeater item that holds the system tray. On some builds, the tray is an
// item of a repeater inside the taskbar frame. Null when the tray isn't inside
// the frame.
FrameworkElement SystemTrayItemInTaskbarFrame(
    FrameworkElement const& systemTrayFrame,
    FrameworkElement const& taskbarFrame) {
    try {
        FrameworkElement item{nullptr};
        DependencyObject child = systemTrayFrame;
        while (true) {
            auto parent = Media::VisualTreeHelper::GetParent(child);
            if (!parent) {
                return nullptr;
            }

            if (!item && parent.try_as<muxc::ItemsRepeater>()) {
                item = child.try_as<FrameworkElement>();
            }

            if (parent == taskbarFrame) {
                return item;
            }

            child = std::move(parent);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return nullptr;
    }
}

// The element that draws the background of the taskbar frame: the content of
// the root grid's BackgroundControl, which a style can move or resize apart
// from the frame.
FrameworkElement FindTaskbarFrameBackground(
    FrameworkElement const& taskbarFrame) {
    try {
        int count = Media::VisualTreeHelper::GetChildrenCount(taskbarFrame);
        for (int i = 0; i < count; i++) {
            auto rootGrid = Media::VisualTreeHelper::GetChild(taskbarFrame, i);
            int rootGridCount =
                Media::VisualTreeHelper::GetChildrenCount(rootGrid);
            for (int j = 0; j < rootGridCount; j++) {
                auto child = Media::VisualTreeHelper::GetChild(rootGrid, j)
                                 .try_as<FrameworkElement>();
                if (!child ||
                    winrt::get_class_name(child) !=
                        L"Taskbar.TaskbarBackground" ||
                    child.Name() != L"BackgroundControl") {
                    continue;
                }

                if (Media::VisualTreeHelper::GetChildrenCount(child) > 0) {
                    if (auto content = Media::VisualTreeHelper::GetChild(child, 0)
                                           .try_as<FrameworkElement>()) {
                        return content;
                    }
                }

                return child;
            }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    return nullptr;
}

// Click-through taskbar: clip the top-level taskbar window to the TaskbarFrame
// and SystemTrayFrame rects so the empty areas become both invisible and
// click-through. When the tray is an item inside the frame, the frame's
// background and items take the place of the frame's rect, see below.
void UpdateClickThroughRegion(ClickThroughTaskbarState& state) {
    auto taskbarFrame = state.taskbarFrame.get();
    if (!taskbarFrame) {
        Wh_Log(L"No live TaskbarFrame");
        return;
    }

    XamlRoot xamlRoot = nullptr;
    try {
        xamlRoot = taskbarFrame.XamlRoot();
    } catch (...) {
        Wh_Log(L"Error %08X: %s", winrt::to_hresult(),
               winrt::to_message().c_str());
    }
    if (!xamlRoot) {
        Wh_Log(L"No XamlRoot for TaskbarFrame");
        return;
    }

    // Resolve the island native window lazily. A freshly created island reports
    // its root before its content/XamlRoot is ready, so the association can't
    // be made at island-add time; by the time the frames lay out it can.
    if (!state.islandHwnd) {
        state.islandHwnd = ResolveClickThroughIslandHwnd(xamlRoot);
    }
    if (!state.islandHwnd) {
        Wh_Log(L"Island window not resolved yet");
        return;
    }

    // XamlRoot.RasterizationScale reports a scale factor snapped to one of the
    // standard values, so with a custom display scaling level (e.g. 110%) it
    // doesn't match the DIP-to-pixel ratio the island is laid out with, and the
    // region comes out too small. The island window's DPI gives the actual
    // ratio; RasterizationScale is only a fallback.
    double rasterizationScale = xamlRoot.RasterizationScale();
    UINT islandDpi = GetDpiForWindow(state.islandHwnd);
    double scale = islandDpi ? islandDpi / 96.0 : rasterizationScale;
    if (scale <= 0) {
        Wh_Log(L"Invalid scale %f", scale);
        return;
    }

    auto content = xamlRoot.Content();
    if (!content) {
        Wh_Log(L"No XamlRoot content");
        return;
    }

    HWND topLevelWnd = GetAncestor(state.islandHwnd, GA_ROOT);
    if (!topLevelWnd || !IsTaskbarTopLevelWindow(topLevelWnd)) {
        Wh_Log(L"Island %08X is not under a taskbar window",
               (DWORD)(ULONG_PTR)state.islandHwnd);
        return;
    }

    // Bounds of a frame relative to the island root, in DIPs.
    auto frameRect = [&content](FrameworkElement const& frame)
        -> std::optional<winrt::Windows::Foundation::Rect> {
        if (!frame) {
            return std::nullopt;
        }
        auto rect = frame.TransformToVisual(content).TransformBounds(
            {0, 0, static_cast<float>(frame.ActualWidth()),
             static_cast<float>(frame.ActualHeight())});
        if (rect.Width <= 0 || rect.Height <= 0) {
            return std::nullopt;
        }
        return rect;
    };

    auto taskbarFrameRect = frameRect(taskbarFrame);
    if (!taskbarFrameRect) {
        // Without the taskbar frame there's nothing meaningful to keep, and an
        // empty region would hide the whole taskbar. Retry on the next pass.
        Wh_Log(L"TaskbarFrame not laid out yet");
        return;
    }

    auto systemTrayFrame = state.systemTrayFrame.get();
    auto systemTrayFrameRect = frameRect(systemTrayFrame);

    // With the tray inside the frame, the frame stays at the left edge and a
    // style moves a dock by its background and items, so those make up the
    // region. The tray item is left out, since the tray can be moved away from
    // it, and the tray's own rect is added below.
    std::vector<winrt::Windows::Foundation::Rect> contentRects;
    FrameworkElement systemTrayItem{nullptr};
    if (systemTrayFrame) {
        systemTrayItem =
            SystemTrayItemInTaskbarFrame(systemTrayFrame, taskbarFrame);
    }
    if (systemTrayItem) {
        try {
            if (auto rect =
                    frameRect(FindTaskbarFrameBackground(taskbarFrame))) {
                contentRects.push_back(*rect);
            }

            auto repeater = Media::VisualTreeHelper::GetParent(systemTrayItem);
            int count = Media::VisualTreeHelper::GetChildrenCount(repeater);
            for (int i = 0; i < count; i++) {
                auto item = Media::VisualTreeHelper::GetChild(repeater, i)
                                .try_as<FrameworkElement>();
                if (!item || item == systemTrayItem ||
                    item.Visibility() != Visibility::Visible) {
                    continue;
                }

                if (auto rect = frameRect(item)) {
                    contentRects.push_back(*rect);
                }
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
            contentRects.clear();
        }
    }

    // LayoutUpdated is frequent; only re-apply when the result actually
    // changes.
    auto appendRect =
        [](std::vector<long long>& sig,
           std::optional<winrt::Windows::Foundation::Rect> const& rect) {
            if (rect) {
                sig.push_back(QuantizeLayoutSize(rect->X));
                sig.push_back(QuantizeLayoutSize(rect->Y));
                sig.push_back(QuantizeLayoutSize(rect->Width));
                sig.push_back(QuantizeLayoutSize(rect->Height));
            } else {
                sig.push_back(-1);
            }
        };

    std::vector<long long> signature;
    signature.push_back(reinterpret_cast<long long>(topLevelWnd));
    signature.push_back(QuantizeLayoutSize(scale * 100));
    appendRect(signature, taskbarFrameRect);
    appendRect(signature, systemTrayFrameRect);
    for (auto const& rect : contentRects) {
        appendRect(signature, rect);
    }

    RECT tlRect;
    if (!GetWindowRect(topLevelWnd, &tlRect)) {
        Wh_Log(L"GetWindowRect failed for %08X", (DWORD)(ULONG_PTR)topLevelWnd);
        return;
    }

    int tlWidth = tlRect.right - tlRect.left;
    int tlHeight = tlRect.bottom - tlRect.top;

    RECT currentRgnBox;
    bool hasRgn = GetWindowRgnBox(topLevelWnd, &currentRgnBox) != ERROR;
    auto appliedRgnBoxIt = g_clickThroughAppliedRgnBoxes.find(topLevelWnd);
    bool rgnIsOurs = hasRgn &&
                     appliedRgnBoxIt != g_clickThroughAppliedRgnBoxes.end() &&
                     EqualRect(&currentRgnBox, &appliedRgnBoxIt->second);

    // Explorer clips the taskbar window through the very same window region:
    // TaskbarController::UpdateHostWindowClip narrows it to the collapsed
    // extent while the tablet taskbar is folded, and that narrowed window is
    // what keeps the fold from being expanded by a pointer anywhere along the
    // taskbar. Our region can't stand in for it, since the frames stay laid out
    // at the expanded size (the fold is a composition transform), so replacing
    // it would widen the hover area rather than narrow it. Only take the window
    // over when nothing else is clipping it: no region, or the full-window one
    // Explorer sets when it isn't narrowing anything.
    if (hasRgn && !rgnIsOurs) {
        RECT fullRgnBox = {0, 0, tlWidth, tlHeight};
        if (!EqualRect(&currentRgnBox, &fullRgnBox)) {
            Wh_Log(L"Leaving the region of %08X to its owner",
                   (DWORD)(ULONG_PTR)topLevelWnd);
            return;
        }
    }

    // Skip the redundant SetWindowRgn (and the redraw it forces) only when the
    // desired region is unchanged AND the window still carries the region we
    // applied. Toggling auto-hide makes Explorer reset the taskbar window
    // region without any XAML layout change, so a matching signature alone
    // doesn't prove our region is still in effect.
    if (signature == state.lastRegionSignature && rgnIsOurs) {
        return;
    }

    // Convert DIP rects to physical pixels in top-level window coordinates. The
    // island client origin and the window rect are both physical/screen pixels,
    // so multiplying DIPs by the rasterization scale keeps everything
    // DPI-consistent.
    POINT islandOrigin = {0, 0};
    ClientToScreen(state.islandHwnd, &islandOrigin);

    auto toWindowRect =
        [&](winrt::Windows::Foundation::Rect const& dip) -> RECT {
        int left = (islandOrigin.x - tlRect.left) + std::lround(dip.X * scale);
        int top = (islandOrigin.y - tlRect.top) + std::lround(dip.Y * scale);
        int right = left + std::lround(dip.Width * scale);
        int bottom = top + std::lround(dip.Height * scale);
        return RECT{std::clamp(left, 0, tlWidth), std::clamp(top, 0, tlHeight),
                    std::clamp(right, 0, tlWidth),
                    std::clamp(bottom, 0, tlHeight)};
    };

    HRGN rgn = CreateRectRgn(0, 0, 0, 0);
    if (!rgn) {
        Wh_Log(L"CreateRectRgn failed");
        return;
    }

    auto addRect = [&](winrt::Windows::Foundation::Rect const& dip) {
        RECT rect = toWindowRect(dip);
        if (HRGN rectRgn =
                CreateRectRgn(rect.left, rect.top, rect.right, rect.bottom)) {
            CombineRgn(rgn, rgn, rectRgn, RGN_OR);
            DeleteObject(rectRgn);
        }
    };

    if (contentRects.empty()) {
        addRect(*taskbarFrameRect);
    }
    for (auto const& rect : contentRects) {
        addRect(rect);
    }
    if (systemTrayFrameRect) {
        addRect(*systemTrayFrameRect);
    }

    RECT rgnBox;
    if (GetRgnBox(rgn, &rgnBox) == NULLREGION) {
        // An empty region would hide the whole taskbar. Retry on the next pass.
        Wh_Log(L"Empty click-through region");
        DeleteObject(rgn);
        return;
    }

    Wh_Log(L"Applying region to %08X, dpi=%u, rasterization scale=%f",
           (DWORD)(ULONG_PTR)topLevelWnd, islandDpi, rasterizationScale);

    // SetWindowRgn takes ownership of the region on success. Record what was
    // applied only then, so a failed apply is retried on the next pass. The
    // call sends WM_WINDOWPOSCHANGED synchronously; the guard stops the
    // subclass from reentering and reapplying mid-call.
    g_applyingClickThroughRegion = true;
    BOOL applied = SetWindowRgn(topLevelWnd, rgn, TRUE);
    g_applyingClickThroughRegion = false;
    if (applied) {
        state.lastRegionSignature = std::move(signature);
        g_clickThroughAppliedRgnBoxes[topLevelWnd] = rgnBox;
    } else {
        Wh_Log(L"SetWindowRgn failed for %08X", (DWORD)(ULONG_PTR)topLevelWnd);
        DeleteObject(rgn);
    }
}

// Reapply the click-through clip for the taskbar window rooted at topLevelWnd.
// UpdateClickThroughRegion is a no-op when the clip is already correct, so this
// is cheap to call on every window move.
void ReapplyClickThroughForTopLevel(HWND topLevelWnd) {
    for (auto& entry : g_clickThroughTaskbarState) {
        if (entry.islandHwnd &&
            GetAncestor(entry.islandHwnd, GA_ROOT) == topLevelWnd) {
            UpdateClickThroughRegion(entry);
        }
    }
}

LRESULT CALLBACK ClickThroughTaskbarSubclassProc(HWND hWnd,
                                                 UINT uMsg,
                                                 WPARAM wParam,
                                                 LPARAM lParam,
                                                 DWORD_PTR) {
    switch (uMsg) {
        case WM_WINDOWPOSCHANGED: {
            // The taskbar moved or was shown - e.g. an auto-hidden taskbar
            // sliding into view, or auto-hide being toggled. Explorer resets
            // the window region across these transitions, so reapply the clip
            // now rather than waiting for the next XAML layout pass. Ignore the
            // notification our own SetWindowRgn raises, to avoid reentering the
            // region update.
            LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (!g_applyingClickThroughRegion) {
                ReapplyClickThroughForTopLevel(hWnd);
            }
            return result;
        }

        case WM_NCDESTROY:
            g_clickThroughSubclassedWindows.erase(hWnd);
            g_clickThroughAppliedRgnBoxes.erase(hWnd);
            break;
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// Subclass the taskbar's top-level window so the clip is reapplied as soon as
// the window moves or is shown (e.g. an auto-hidden taskbar sliding into view),
// which Explorer accompanies by resetting the window region. Idempotent; the
// top-level window is resolved from the island once it is known.
void EnsureClickThroughSubclass(ClickThroughTaskbarState& state) {
    if (!state.islandHwnd) {
        return;
    }

    HWND topLevelWnd = GetAncestor(state.islandHwnd, GA_ROOT);
    if (!topLevelWnd || !IsTaskbarTopLevelWindow(topLevelWnd)) {
        return;
    }

    if (g_clickThroughSubclassedWindows.contains(topLevelWnd)) {
        return;
    }

    if (WindhawkUtils::SetWindowSubclassFromAnyThread(
            topLevelWnd, ClickThroughTaskbarSubclassProc, 0)) {
        g_clickThroughSubclassedWindows.insert(topLevelWnd);
    }
}

void HandleClickThroughElement(FrameworkElement element) {
    auto className = winrt::get_class_name(element);

    bool isTaskbarFrame = className == L"Taskbar.TaskbarFrame";
    bool isSystemTrayFrame = className == L"SystemTray.SystemTrayFrame";
    if (!isTaskbarFrame && !isSystemTrayFrame) {
        return;
    }

    XamlRoot xamlRoot = nullptr;
    try {
        xamlRoot = element.XamlRoot();
    } catch (...) {
        Wh_Log(L"Error %08X: %s", winrt::to_hresult(),
               winrt::to_message().c_str());
    }
    if (!xamlRoot) {
        Wh_Log(L"No XamlRoot for %s", className.c_str());
        return;
    }

    auto* state = GetClickThroughState(xamlRoot);
    if (!state) {
        Wh_Log(L"No state for %s", className.c_str());
        return;
    }

    if (isTaskbarFrame) {
        state->taskbarFrame = element;
    } else {
        state->systemTrayFrame = element;
    }

    // Hook LayoutUpdated once per XamlRoot, on the taskbar frame (always
    // present; its layout passes also cover system tray changes in the same
    // tree).
    if (isTaskbarFrame && !state->layoutUpdatedRevoker) {
        auto weakXamlRoot = winrt::make_weak(xamlRoot);
        state->layoutUpdatedRevoker = element.LayoutUpdated(
            winrt::auto_revoke,
            [weakXamlRoot](winrt::Windows::Foundation::IInspectable const&,
                           winrt::Windows::Foundation::IInspectable const&) {
                auto strongXamlRoot = weakXamlRoot.get();
                if (!strongXamlRoot) {
                    return;
                }
                if (auto* state = GetClickThroughState(strongXamlRoot)) {
                    UpdateClickThroughRegion(*state);
                    EnsureClickThroughSubclass(*state);
                }
            });
    }

    UpdateClickThroughRegion(*state);
    EnsureClickThroughSubclass(*state);
}

// The XAML island root reports as a DesktopWindowXamlSource (not a
// FrameworkElement), so it bypasses ApplyCustomizations. Track it here so its
// native window can be matched to a taskbar's XamlRoot once the frames lay out
// (see ResolveClickThroughIslandHwnd). Resolving the HWND from the root is how
// UWPSpy handles system XAML islands.
void HandleClickThroughIslandRoot(
    winrt::Windows::Foundation::IInspectable const& inspectable) {
    auto source = inspectable.try_as<wuxh::DesktopWindowXamlSource>();
    if (!source) {
        return;
    }

    HWND islandHwnd = nullptr;
    if (auto native = inspectable.try_as<IDesktopWindowXamlSourceNative>()) {
        native->get_WindowHandle(&islandHwnd);
    }
    if (!islandHwnd) {
        Wh_Log(L"Failed to get window handle for island root");
        return;
    }

    // Reap dead entries and replace any with this same window, then track the
    // island.
    g_clickThroughIslandRoots.remove_if(
        [&](ClickThroughIslandRoot const& entry) {
            return !entry.source.get() || entry.islandHwnd == islandHwnd;
        });
    try {
        auto weakSource = winrt::make_weak(source);
        auto& entry = g_clickThroughIslandRoots.emplace_back();
        entry.source = std::move(weakSource);
        entry.islandHwnd = islandHwnd;
    } catch (...) {
        Wh_Log(L"Error %08X: %s", winrt::to_hresult(),
               winrt::to_message().c_str());
    }
}

// Remove the click-through regions applied by the mod from the taskbar windows
// on the current thread, restoring the normal rectangular windows. A region
// other than the one recorded as applied is Explorer's own clip (see
// UpdateClickThroughRegion) and is left in place.
void ClearClickThroughRegions() {
    for (const auto& [topLevelWnd, appliedRgnBox] :
         g_clickThroughAppliedRgnBoxes) {
        // Stale if the window was destroyed with no subclass attached to drop
        // the record; the handle may have been reused since.
        if (!IsTaskbarTopLevelWindow(topLevelWnd)) {
            continue;
        }

        RECT currentRgnBox;
        if (GetWindowRgnBox(topLevelWnd, &currentRgnBox) == ERROR ||
            !EqualRect(&currentRgnBox, &appliedRgnBox)) {
            continue;
        }

        SetWindowRgn(topLevelWnd, nullptr, TRUE);
    }
    ResetThreadLocal(g_clickThroughAppliedRgnBoxes);
}

// Explorer never erases the taskbar window: Shell_TrayWnd,
// Shell_SecondaryTrayWnd and their legacy children all use a NULL class brush,
// and nothing paints into them, so whatever DWM leaves in the window's
// redirection surface stays there for the window's lifetime. The surface is
// normally all zeros, which composites as fully transparent, but a
// reallocation - a mode or display change, a fullscreen transition - can leave
// opaque white in it. An opaque taskbar background hides that, a see-through
// style doesn't, and it shows as white boxes behind the taskbar.
//
// Filling the window black puts the surface back to zeros: GDI leaves the
// alpha channel at zero, so the fill composites as transparent rather than as
// an opaque black bar. Invalidating instead does nothing, since the NULL brush
// means the erase draws nothing over the leftovers. The DC must come from
// GetDCEx without DCX_CLIPCHILDREN, or the fill is clipped away entirely - the
// XAML island covers the whole window, and the leftovers sit underneath it.
void ResetTaskbarWindowSurface(HWND hWnd) {
    RECT rect;
    if (!GetWindowRect(hWnd, &rect)) {
        return;
    }

    HDC hdc = GetDCEx(hWnd, nullptr, DCX_WINDOW | DCX_CACHE);
    if (!hdc) {
        Wh_Log(L"GetDCEx failed for %08X", (DWORD)(ULONG_PTR)hWnd);
        return;
    }

    RECT fillRect = {0, 0, rect.right - rect.left, rect.bottom - rect.top};
    FillRect(hdc, &fillRect, (HBRUSH)GetStockObject(BLACK_BRUSH));

    ReleaseDC(hWnd, hdc);
}

thread_local std::unordered_set<HWND> g_taskbarSurfaceSubclassedWindows;
namespace prismChevron {
using Tree = Media::VisualTreeHelper;

// The text template has a second ContainerGrid. Only the outer grid owns
// the hover border and the tray drag insertion marker.
Controls::Grid containerFor(FrameworkElement const& glyph) {
    auto parent = Tree::GetParent(glyph);
    for (int depth = 0; parent && depth < 10; ++depth) {
        auto grid = parent.try_as<Controls::Grid>();
        parent = Tree::GetParent(parent);
        if (grid && grid.Name() == L"ContainerGrid" && parent &&
            winrt::get_class_name(parent) == L"SystemTray.ChevronIconView")
            return grid;
    }
    return nullptr;
}

// Observe the shell's checked state, including dismissals by Escape or an
// outside click. Only the private FontIcon owns the rotation. The presenter
// can have its own animated origin, padding and drag translation.
struct Spin {
    Media::RotateTransform rotation;
    Media::Animation::Storyboard story{nullptr};
    VisualStateGroup::CurrentStateChanged_revoker changed{};
    bool open=false;

    static int state(winrt::hstring const& name) {
        if(name==L"Checked" || name==L"CheckedNormal" ||
           name==L"CheckedPointerOver" || name==L"CheckedPressed")return 1;
        if(name==L"Unchecked" || name==L"Normal" ||
           name==L"PointerOver" || name==L"Pressed")return 0;
        return -1;
    }
    void stopRotation() noexcept {
        if(story)try{story.Stop();}catch(...){}
        story=nullptr;
    }
    ~Spin(){changed.revoke();stopRotation();}

    void turn(int next) noexcept {
        if(next<0 || open==(next!=0))return;
        open=next!=0;
        const double to=open?90.:0.;
        try {
            const double from=rotation.Angle();
            stopRotation();
            rotation.Angle(to);
            if(std::abs(from-to)<.01)return;
            using namespace Media::Animation;
            DoubleAnimation angle;
            angle.From(from);
            angle.To(to);
            angle.Duration(DurationHelper::FromTimeSpan(std::chrono::milliseconds(160)));
            CubicEase ease;
            ease.EasingMode(EasingMode::EaseInOut);
            angle.EasingFunction(ease);
            Storyboard::SetTarget(angle,rotation);
            Storyboard::SetTargetProperty(angle,L"Angle");
            story=Storyboard();
            story.Children().Append(angle);
            story.Begin();
        }catch(...){stopRotation();}
    }

    static std::shared_ptr<Spin> attach(Controls::Grid const& grid,Controls::FontIcon const& icon) {
        for(auto const& group:VisualStateManager::GetVisualStateGroups(grid)){
            bool checked=false;
            for(auto const& item:group.States()){
                if(state(item.Name())==1){checked=true;break;}
            }
            if(!checked)continue;
            auto spin=std::make_shared<Spin>();
            auto current=group.CurrentState();
            spin->open=current && state(current.Name())==1;
            spin->rotation.Angle(spin->open?90.:0.);
            icon.RenderTransformOrigin({.5f,.5f});
            icon.RenderTransform(spin->rotation);
            spin->changed=group.CurrentStateChanged(winrt::auto_revoke,
                [weak=std::weak_ptr<Spin>(spin)](auto&&,VisualStateChangedEventArgs const& args) noexcept {
                    try{
                        auto self=weak.lock();
                        auto next=args.NewState();
                        if(self && next)self->turn(state(next.Name()));
                    }catch(...){}
                });
            return spin;
        }
        return {};
    }
};

// The shell can animate the presenter independently of the hover border.
// Draw the four squares inside the border so both use the same transform
// on every compositor frame, even when no LayoutUpdated event is raised.
struct Alignment {
    winrt::weak_ref<Controls::Grid> container;
    winrt::weak_ref<Controls::Border> background;
    Controls::FontIcon icon{nullptr};
    winrt::Windows::Foundation::IInspectable priorOpacity{nullptr};
    bool updating = false;
    bool animate;
    std::shared_ptr<Spin> spin;

    explicit Alignment(Controls::Grid const& grid, bool motion)
        : container(winrt::make_weak(grid)), animate(motion) {}

    void setMotion(bool motion) noexcept {
        animate=motion;
        try {
            if(!animate && spin){
                if(icon && icon.RenderTransform()==spin->rotation)
                    icon.ClearValue(UIElement::RenderTransformProperty());
                spin.reset();
            }else if(animate && icon && !spin){
                if(auto grid=container.get())spin=Spin::attach(grid,icon);
            }
        } catch (...) {}
    }

    void restore(FrameworkElement const& glyph) noexcept {
        if (!icon) return;
        spin.reset();
        auto owned = std::exchange(icon, nullptr);
        try {
            if (glyph && glyph.Opacity() == 0) {
                if (priorOpacity == DependencyProperty::UnsetValue())
                    glyph.ClearValue(UIElement::OpacityProperty());
                else if (priorOpacity)
                    glyph.SetValue(UIElement::OpacityProperty(), priorOpacity);
            }
        } catch (...) {}
        priorOpacity = nullptr;
        try {
            auto border = background.get();
            if (border && border.Child() == owned) border.Child(nullptr);
        } catch (...) {}
        background = {};
    }

    void update(FrameworkElement const& glyph) {
        if (updating) return;
        updating = true;
        struct Guard { bool& flag; ~Guard() { flag = false; } } guard{updating};
        auto grid = container.get();
        auto text = glyph.try_as<Controls::TextBlock>();
        if (!grid || !text || text.Text() != L"\uED14" ||
            text.Visibility() != Visibility::Visible) {
            restore(glyph);
            return;
        }

        auto border = background.get();
        if (icon) {
            if (border && Tree::GetParent(border) == grid && border.Child() == icon &&
                border.Visibility() == Visibility::Visible && border.Opacity() > 0 &&
                text.Opacity() == 0) {
                // CommonStates can arrive after the first layout.
                if(animate && !spin)setMotion(true);
                return;
            }
            restore(glyph);
        }
        for (int i = 0, count = Tree::GetChildrenCount(grid); i < count; ++i) {
            auto child = Tree::GetChild(grid, i).try_as<Controls::Border>();
            if (!child || child.Name() != L"BackgroundBorder") continue;
            // Avoid replacing a native child, a binding or another mod's content.
            if (child.Child() || child.Visibility() != Visibility::Visible ||
                child.Opacity() <= 0 || child.ActualWidth() <= 0 || child.ActualHeight() <= 0)
                return;
            auto opacity = text.ReadLocalValue(UIElement::OpacityProperty());
            if (text.Opacity() <= 0 || !opacity ||
                (opacity != DependencyProperty::UnsetValue() &&
                 !opacity.try_as<winrt::Windows::Foundation::IPropertyValue>())) return;

            Controls::FontIcon centered;
            centered.FontFamily(Media::FontFamily(L"Segoe Fluent Icons"));
            centered.FontSize(14);
            centered.Glyph(L"\uED14");
            centered.HorizontalAlignment(HorizontalAlignment::Center);
            centered.VerticalAlignment(VerticalAlignment::Center);
            centered.IsHitTestVisible(false);
            Data::Binding color;
            color.Source(text);
            color.Path(PropertyPath(L"Foreground"));
            centered.SetBinding(Controls::IconElement::ForegroundProperty(), color);

            background = winrt::make_weak(child);
            priorOpacity = opacity;
            icon = centered;
            try {
                child.Child(centered);
                setMotion(animate);
                // Preserve the native presenter, its measured width and input.
                text.Opacity(0);
                if (text.Opacity() != 0) restore(glyph);
            } catch (...) {
                restore(glyph);
            }
            return;
        }
    }
};
} // namespace prismChevron

#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Media.Media3D.h>
namespace prism {
using F=FrameworkElement;
using V=Media::VisualTreeHelper;
using Rect=wf::Rect;
std::atomic<bool> shuttingDown{false};

bool Allowed() {
    OSVERSIONINFOW version{sizeof(version)};
    using RtlGetVersion = LONG(WINAPI*)(OSVERSIONINFOW*);
    auto query = reinterpret_cast<RtlGetVersion>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion"));
    if (!query || query(&version) != 0 || version.dwBuildNumber != 26300) {
        Wh_Log(L"Unsupported build %lu", version.dwBuildNumber);
        return false;
    }
    HIGHCONTRASTW hc{sizeof(hc)};
    if (SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof(hc),&hc,0) &&
        (hc.dwFlags & HCF_HIGHCONTRASTON)) return false;
    return true;
}
UINT_PTR timerId(){return reinterpret_cast<UINT_PTR>(&g_taskbarSurfaceSubclassedWindows);}
thread_local bool plates=false;
// Closed form of a critically damped spring. Units are seconds and DIPs.
inline void smoothMotion(double& x,double& v,double goal,double dt,double omega,double eps){
    double d=x-goal,k=v+omega*d,decay=std::exp(-omega*dt);
    x=goal+(d+k*dt)*decay;
    v=(v-omega*k*dt)*decay;
    if(std::abs(x-goal)<eps && std::abs(v)<eps*omega){x=goal;v=0;}
}
inline double taskbarX(long screenX,long origin,double dpi){
    return (screenX-origin)/dpi;
}
struct IconTarget {
    static constexpr double clearance=2.; // DIP on each side of the image.
    double scale=1, shift=0, slotWidth=0, slotCenter=0;
    bool following=false;
    static bool canHover(bool exiting,bool trayKnown,bool sameRoot,double x,double trayLeft){
        return !exiting && (!trayKnown || (sameRoot && x<trayLeft));
    }
    static double fade(double distance,double span){
        if(distance<=0)return 0;
        if(distance>=span)return 1;
        const double u=distance/span;
        return u*u*(3-2*u);
    }
    static double wave(double delta,double radius,double trayDistance,double padding){
        const double t=std::abs(delta)/radius;
        if(t>=1 || trayDistance<=0)return 0;
        // Broad shoulders keep the neighbours involved. The value and
        // slope still reach zero at the configured radius.
        const double t2=t*t;
        const double influence=(1-t2)*(1-t2)*(1+.75*t2);
        // Fade the entire wave across the button's outer padding.
        return influence*fade(trayDistance,padding);
    }
    static double pivotY(double height,bool plates,double zoom=1){
        // Lift with the scale itself, without a separate Y animation.
        if(plates)return height*.5;
        return height*(zoom<1?.64:5./6.);
    }
    void hover(double delta,double radius,double trayDistance,double boxWidth,double width,double cap,bool plates){
        // A button left behind by the wave is still following the pointer.
        // Only leaving the app area should start the softer release.
        following=true;
        const double weight=wave(delta,radius,trayDistance,(boxWidth-width)*.5);
        const double growth=std::max(0.,cap-1)*weight;
        scale=1+growth;
        if(plates || !growth)return;
        // Couple the push to the actual enlargement. Ease into the outer
        // limit so the adjacent icons don't snap when the pointer reverses.
        const double d=std::clamp(delta/(1.5*boxWidth),-1.,1.);
        const double push=.75*width*growth*d*(1.5-.5*d*d);
        const double room=std::max(0.,(boxWidth-width*scale)*.5-1);
        shift=-std::clamp(push,-room,room);
    }
    double safeShift(double width,double zoom,double dx) const {
        const double slack=std::max(0.,slotWidth-zoom*width)*.5;
        return std::clamp(dx,slotCenter-slack,slotCenter+slack);
    }
    void fitTarget(double width){
        scale=std::min(scale,slotWidth/width);
        shift=safeShift(width,scale,shift);
    }
    void avoidTray(double right,double trayLeft,double boxWidth,double iconWidth){
        if(right+2*clearance<=trayLeft)return;
        const double overlap=std::max(0.,right-trayLeft);
        // A narrow native button must still settle at 1x with zero offset.
        const double room=std::max(iconWidth,boxWidth-2*clearance)-overlap;
        // Slide the last sliver left instead of snapping back to full size.
        slotWidth=std::max(room,4.);
        slotCenter=(room-slotWidth-overlap)*.5;
        fitTarget(iconWidth);
    }
    // Preserve the smallest displacement required by the tray at 1x.
    double restCenter(double width) const {
        return slotWidth?safeShift(width,1,0):0;
    }
    void limitGrowth(double width,double extra){
        if(slotWidth && slotWidth<=width)return;
        const double half=width*.5+extra;
        const double center=restCenter(width);
        double left=center-half,right=center+half;
        if(slotWidth){
            left=std::max(left,slotCenter-slotWidth*.5);
            right=std::min(right,slotCenter+slotWidth*.5);
        }
        slotWidth=std::max(width,right-left);
        slotCenter=(left+right)*.5;
        fitTarget(width);
    }
    void constrain(double width,double& zoom,double& dx,double& zoomSpeed,double& speed) const {
        if(!slotWidth)return;
        const double available=slotWidth/width;
        if(zoom>available){zoom=available;zoomSpeed=0;}
        const double safe=safeShift(width,zoom,dx);
        if(dx!=safe){dx=safe;speed=0;}
    }
    void step(double width,double& zoom,double& dx,double& zoomSpeed,double& speed,double dt) const {
        // Drive the crest and both flanks at the same rate. Otherwise the
        // trailing icons stay magnified well after the pointer has passed.
        constexpr double follow=92.,release=35.;
        double omega=follow;
        const bool squeezed=scale<1 || zoom<1;
        if(squeezed)omega=scale>zoom?34.:29.;
        else if(!following && scale==1){
            omega=release;
            // A critically damped return stays above rest if
            // v + omega * (zoom - 1) >= 0. Keep the incoming velocity.
            if(zoomSpeed>0)omega=follow;
            else if(zoom>1)omega=std::max(release,-zoomSpeed/(zoom-1));
        }
        const double settle=squeezed?.03:.06;
        smoothMotion(zoom,zoomSpeed,scale,dt,omega,settle/width);
        smoothMotion(dx,speed,shift,dt,omega,settle);
        constrain(width,zoom,dx,zoomSpeed,speed);
    }
};
struct IconSlot {
    void* root;
    void* button;
    double center,width;
    IconTarget goal;
    double sweep=0;
    double scale=1,offset=0;
    static double badgeShift(double desired,double start,double end){
        return std::clamp(desired,-std::max(0.,start-IconTarget::clearance),
                          std::max(0.,end-IconTarget::clearance));
    }
    double spaceNeeded() const {
        return std::max((scale-1)*width*.5+std::abs(offset),
                        (goal.scale-1)*width*.5+std::abs(goal.shift));
    }
};
template<class Icons>
void separateIcons(Icons& icons){
    std::sort(icons.begin(),icons.end(),[](const IconSlot& a,const IconSlot& b){
        if(a.root!=b.root)return std::less<void*>{}(a.root,b.root);
        if(a.center!=b.center)return a.center<b.center;
        return std::less<void*>{}(a.button,b.button);
    });
    // Multiple image layers in one button share the widest footprint.
    size_t previous=0;
    double previousRight=0,previousNeed=0;
    for(size_t first=0;first<icons.size();){
        auto& a=icons[first];
        size_t end=first;
        double left=a.center,right=a.center,need=0;
        while(end<icons.size() && icons[end].root==a.root && icons[end].button==a.button){
            auto& b=icons[end++];
            double center=b.center+b.goal.restCenter(b.width);
            left=std::min(left,center-b.width*.5-b.sweep);
            right=std::max(right,center+b.width*.5);
            need=std::max(need,b.spaceNeeded());
        }
        if(first && icons[previous].root==a.root){
            const double gap=std::max(0.,left-previousRight);
            // Split a contested gap equally, lending unused space to the other side.
            double share=gap*.5;
            if(previousNeed>share && need<share)share=std::min(previousNeed,gap-need);
            else if(need>share && previousNeed<share)share=std::max(previousNeed,gap-need);
            for(size_t i=previous;i<end;++i)
                icons[i].goal.limitGrowth(icons[i].width,i<first?share:gap-share);
        }
        previousRight=right;
        previousNeed=need;
        previous=first;
        first=end;
    }
}
struct Node {
    winrt::weak_ref<F> weak;
    std::wstring kind;
    Media::CompositeTransform transform{nullptr};
    Media::Media3D::CompositeTransform3D glass{nullptr};
    Media::Transform previous{nullptr};
    bool unset=true;
    double scale=1, offset=0;
    double zoomSpeed=0,offsetSpeed=0;
    std::chrono::steady_clock::time_point stamp{};
    bool lit=false;
    double desktopLight=0;
    int desktopTarget=0;
    double writtenScale=1,writtenOffset=0;
    HWND cachedIsland=nullptr;
    winrt::weak_ref<XamlRoot> cachedRoot;
    uint64_t boxRevision=0;
    Rect cachedBox{};
    winrt::weak_ref<F> button;
    bool removed=false,exiting=false;
    bool boxValid=false;
    FrameworkElement::LayoutUpdated_revoker layoutRevoker{};
    FrameworkElement::SizeChanged_revoker sizeRevoker{};
    std::unique_ptr<prismChevron::Alignment> chevron;
    struct Slide {
        using Matrix=wf::Numerics::float4x4;
        wuc::ExpressionAnimation animation{nullptr};
        float width=0,hold=0,home=0,dpi=0;
        static Matrix at(float dx,float span){
            auto m=Matrix::identity();
            m.m11=1-dx/span;
            m.m41=dx;
            return m;
        }
        // The XAML getter retains the base value during composition.
        bool owns(Matrix m) const {return m==at(hold,width);}
    };
    std::unique_ptr<Slide> slide;
    void stopSlide() noexcept {
        auto current=std::move(slide);
        if(!current)return;
        try{
            if(auto e=weak.get();e && current->owns(e.TransformMatrix())){
                if(current->animation)e.StopAnimation(current->animation);
                // StopAnimation can leave the last composed offset on the element.
                if(current->hold && current->owns(e.TransformMatrix()))e.TransformMatrix(Slide::Matrix::identity());
            }
        }catch(...){}
    }
    void release() noexcept {
        stopSlide();
        if(chevron)try{
            layoutRevoker.revoke();
            chevron->restore(weak.get());
            chevron.reset();
        }catch(...){}
        if(glass)try{
            if(auto e=weak.get();e && e.Transform3D()==glass)e.ClearValue(UIElement::Transform3DProperty());
        }catch(...){}
        glass=nullptr;
        if(transform) try {
            if(auto e=weak.get();e && e.RenderTransform()==transform){
                if(unset)e.ClearValue(UIElement::RenderTransformProperty());
                else e.RenderTransform(previous);
            }
        } catch(...) {}
        transform=nullptr;previous=nullptr;scale=1;offset=0;zoomSpeed=offsetSpeed=0;stamp={};
        writtenScale=1;writtenOffset=0;
    }
};
thread_local std::unordered_map<ElementId,std::shared_ptr<Node>> nodes;
bool isDockRoot(XamlRoot const& root) {
    if (!root) return false;
    bool surface = false, tray = false;
    for (const auto& [id, node] : nodes) {
        if (node->kind != L"surface" && node->kind != L"tray") continue;
        auto e = node->weak.get();
        if (!e || e.XamlRoot() != root) continue;
        surface |= node->kind == L"surface";
        tray |= node->kind == L"tray";
        if (surface && tray) return true;
    }
    return false;
}
bool belongsToHost(Node& n,XamlRoot const& root,HWND h){
    if(n.cachedRoot.get()!=root){
        n.boxValid=false;
        if(n.transform || n.glass || n.slide)n.release();
        n.cachedIsland=nullptr;
    }
    if(!n.cachedIsland || !IsWindow(n.cachedIsland)){
        n.boxValid=false;
        n.cachedIsland=ResolveClickThroughIslandHwnd(root);
        n.cachedRoot=winrt::make_weak(root);
    }
    return n.cachedIsland ? GetAncestor(n.cachedIsland,GA_ROOT)==h
                          : g_taskbarSurfaceSubclassedWindows.size()==1;
}
// Explicit highlight ownership: only rectangles registered when our own
// style write applies the moving gradient may be driven, and they carry their
// finish instead of being recognized by a hard-coded alpha in tick().
struct HighlightOwner {
    winrt::weak_ref<Shapes::Rectangle> element;
    prismMaterial::Finish finish{};
};
thread_local std::vector<HighlightOwner> highlightOwners;
thread_local uint64_t highlightSeen=0,highlightRejected=0;
thread_local uint64_t highlightClaims=0,highlightReleases=0;
thread_local uint64_t highlightCalls=0,highlightBadBrush=0,highlightBadAlpha=0;
HighlightOwner* highlightOwnerFor(Shapes::Rectangle const& rect) noexcept {
    for(auto& owner:highlightOwners)try{
        auto element=owner.element.get();
        if(element && element==rect)return &owner;
    }catch(...){}
    return nullptr;
}
size_t liveHighlightOwners() noexcept {
    size_t count=0;
    for(auto& owner:highlightOwners)try{if(owner.element.get())++count;}catch(...){}
    return count;
}
void setHighlightOwner(DependencyObject const& elementDo,wf::IInspectable const& value,bool styleValue){
    try{
        auto rect=elementDo.try_as<Shapes::Rectangle>();
        if(!rect)return;
        ++highlightCalls;
        size_t found=highlightOwners.size();
        for(size_t i=0;i<highlightOwners.size();++i){
            auto element=highlightOwners[i].element.get();
            if(element==rect){found=i;break;}
        }
        const auto current=prismMaterial::ReadRecipe(prismMaterial::Role::Dock);
        const auto& finish=current.recipe.finish;
        auto brush=(styleValue && value && value!=DependencyProperty::UnsetValue())
            ?value.try_as<Media::LinearGradientBrush>():nullptr;
        bool claim=false;
        if(brush && brush.GradientStops().Size()==3 &&
           brush.GradientStops().GetAt(1).Color().A==BYTE(finish.pointerAlpha))claim=true;
        if(claim){
            HighlightOwner owner{winrt::make_weak(rect),finish};
            if(found<highlightOwners.size())highlightOwners[found]=owner;
            else highlightOwners.push_back(owner);
            ++highlightClaims;
            return;
        }
        if(found==highlightOwners.size())return;
        if(!brush || brush.GradientStops().Size()!=3)++highlightBadBrush;
        else ++highlightBadAlpha;
        highlightOwners.erase(highlightOwners.begin()+found);
        ++highlightReleases;
        // Restore the inactive off-surface position immediately; the Styler
        // restores its own original brush value separately.
        if(brush && brush.GradientStops().Size()==3){
            brush.StartPoint({-2,0});brush.EndPoint({-1,0});
        }
        for(auto& [id,n]:nodes)try{
            if(n->kind==L"glare" && n->weak.get()==rect)n->lit=false;
        }catch(...){}
    }catch(...){}
}
thread_local bool debug=false, busy=false, enabled=true;
thread_local int radius=96, peak=130;
thread_local ULONGLONG ready=0, lastReport=0;
struct HostMotion {
    struct StartEdge {
        double displacement=0,sample=0;
        double sampleMs=0,previousStep=0,previousIntervalMs=0;
        ULONGLONG until=0;
        bool waiting=false,repeated=false,retarget=false;
        std::weak_ptr<Node> surface;
        Media::CompositionTarget::Rendering_revoker render{};
        void stop() noexcept {
            render.revoke();
            if(auto n=surface.lock())n->release();
            *this={};
        }
        static bool centered(double before,double after,double available){
            // Exclude the initial full-width shell surface and overflow.
            return before>0 && after>0 && before<available && after<available;
        }
        bool holdGlass() const {return waiting && !retarget;}
        void resize(double before,double after,bool linked=false){
            // Mid-slide expansion already has a live Offset. Holding the last
            // timer sample here would briefly rewind the glass.
            retarget=linked && after>before;
            // Preserve the previous left edge until the native transition starts.
            displacement+=(after-before)*.5;
            sample=displacement;
            sampleMs=previousStep=previousIntervalMs=0;
            repeated=false;
            waiting=true;
        }
        double follow(double delta,bool rendering=false,double dpi=1,double nowMs=0){
            if(waiting && displacement && delta==0)return displacement;
            if(rendering && !waiting && delta==sample){
                if(!sampleMs)sampleMs=nowMs;
                repeated=true;
                return displacement;
            }
            const double elapsed=nowMs-sampleMs;
            const double previous=displacement;
            const double previousLead=previous-sample;
            const double step=delta-sample;
            sample=delta;
            sampleMs=nowMs;
            waiting=false;
            displacement=std::abs(delta)<.05?0:delta;
            constexpr double leadMs=1000./120;
            const bool fastSample=rendering && !repeated && step*delta<0 && elapsed>0 && elapsed<leadMs;
            // At 240 Hz the native sample trails the submitted glass by
            // about two presents. A merged sample spans several presents.
            if(rendering && step*delta<0){
                const bool skipped=step*previousLead>0 && std::abs(step)>std::abs(previousLead)+.5/dpi;
                // RenderingTime can alternate short and long intervals at
                // a steady cadence. Average only consecutive fast samples.
                // An interval twice as long can contain a missed present.
                const bool adjacent=fastSample && elapsed<2*previousIntervalMs && previousIntervalMs<2*elapsed;
                const double period=adjacent?.5*(previousIntervalMs+elapsed):elapsed;
                double lead=period>0?std::clamp(leadMs/period,1.,2.):1.;
                if(repeated)lead=elapsed>leadMs?leadMs/elapsed:1.;
                else if(skipped)lead=1.;
                double move=step*lead;
                // At full cadence two future steps add three increments
                // of velocity. Bound the correction to half a step.
                if(lead>1 && previousStep*step>0){
                    const double limit=.5*std::abs(step);
                    move+=std::clamp(3*(step-previousStep),-limit,limit)*(lead-1);
                }
                if(std::abs(move)<std::abs(displacement))displacement+=move;
                if(previous*delta>0 && std::abs(previous)<std::abs(displacement))
                    displacement=previous;
            }
            previousIntervalMs=fastSample?elapsed:0;
            previousStep=fastSample?step:0;
            repeated=false;
            // Keep native subpixel samples for velocity, but redraw the
            // glass only when its edge moves to another device pixel.
            if(rendering)displacement=std::round(displacement*dpi)/dpi;
            return displacement;
        }
    } edge;
    POINT cursor{-1,-1};
    uint64_t revision=0;
    bool settled=false;
    double trayLeft=0;
    static constexpr ULONGLONG maxTrackMs=1000, initialTrackMs=300;
    ULONGLONG trackUntil=0;
    unsigned stableFrames=0;

    void beginReflow(ULONGLONG now){
        settled=false;
        stableFrames=0;
        trackUntil=now+maxTrackMs;
    }
    void finishFrame(ULONGLONG now,bool moving){
        if(!trackUntil)return;
        // Native transforms can start late and outlast the first 300 ms.
        if(moving || now+(maxTrackMs-initialTrackMs)<trackUntil)stableFrames=0;
        else ++stableFrames;
        if(now>=trackUntil || stableFrames>=4)trackUntil=0;
    }
};
thread_local std::unordered_map<HWND,HostMotion> hostMotion;
std::atomic<unsigned> motionVersion{0};
thread_local unsigned appliedMotionVersion=0;
thread_local bool recorded=false;
thread_local HHOOK mouseWakeHook=nullptr;
thread_local bool mouseWakeTried=false;
thread_local std::unordered_set<HWND> fastTimerHosts;
thread_local uint64_t motionTicks=0,motionFast=0,motionSlow=0,motionKill=0,motionWakes=0,motionButtons=0;
thread_local uint64_t geoReads=0,geoHits=0;
thread_local ULONGLONG motionPerfStart=0;
thread_local uint64_t anchorCalls=0,anchorComputes=0,anchorHits=0;
thread_local ULONGLONG anchorPerfStart=0,lastAnchorPerf=0;
// SetTimer replaces the deadline of an existing timer. Coalesce mouse packets
// until the first frame, including the wake from a slow guard timer.
void requestFrame(HWND h) noexcept {
    if(fastTimerHosts.contains(h))return;
    if(SetTimer(h,timerId(),USER_TIMER_MINIMUM,nullptr)){
        try{fastTimerHosts.insert(h);}catch(...){}
    }
}
LRESULT CALLBACK mouseWakeProc(int code,WPARAM message,LPARAM data){
    if(code>=0 && (message==WM_MOUSEMOVE || message==WM_LBUTTONDOWN ||
       message==WM_LBUTTONUP || message==WM_RBUTTONDOWN || message==WM_RBUTTONUP ||
       message==WM_MBUTTONDOWN || message==WM_MBUTTONUP || message==WM_MOUSEWHEEL)){
        ++motionWakes;
        if(message==WM_LBUTTONDOWN || message==WM_RBUTTONDOWN || message==WM_MBUTTONDOWN ||
           message==WM_LBUTTONUP || message==WM_RBUTTONUP || message==WM_MBUTTONUP){
            ++motionButtons;
            // Native button transforms continue after the click, even if
            // neither LayoutUpdated nor another pointer move is delivered.
            if(enabled && data){
                auto pt=reinterpret_cast<const MOUSEHOOKSTRUCT*>(data)->pt;
                for(auto& [host,state]:hostMotion){
                    RECT r{};
                    if(GetWindowRect(host,&r) && PtInRect(&r,pt))state.beginReflow(GetTickCount64());
                }
            }
        }
        for(auto host:g_taskbarSurfaceSubclassedWindows)requestFrame(host);
    }
    return CallNextHookEx(nullptr,code,message,data);
}
void ensureMouseWakeHook(){
    if(mouseWakeTried)return;
    mouseWakeTried=true;
    mouseWakeHook=SetWindowsHookExW(WH_MOUSE,mouseWakeProc,nullptr,GetCurrentThreadId());
}
bool needsGuard(HWND h) noexcept {
    if(quickSettings::Enabled() || g_taskbarSurfaceSubclassedWindows.size()>1)return true;
    MONITORINFO info{sizeof(info)};
    RECT bar{};
    if(!GetWindowRect(h,&bar) ||
       !GetMonitorInfoW(MonitorFromWindow(h,MONITOR_DEFAULTTONEAREST),&info))return true;
    const RECT& w=info.rcWork;const RECT& m=info.rcMonitor;
    // Auto-hide leaves the work area at the screen edge. An OS reveal can make
    // the taskbar visible without a mouse message delivered to its window.
    if(bar.right-bar.left>bar.bottom-bar.top)
        return bar.top-m.top<m.bottom-bar.bottom ? w.top<=m.top : w.bottom>=m.bottom;
    return bar.left-m.left<m.right-bar.right ? w.left<=m.left : w.right>=m.right;
}
void schedule(HWND h,bool fast,bool retained) noexcept {
    if(fast){
        requestFrame(h);
        ++motionFast;
        return;
    }
    fastTimerHosts.erase(h);
    // The next move may be delivered to a different process after exit.
    if(retained || !mouseWakeHook){SetTimer(h,timerId(),32,nullptr);++motionSlow;}
    else if(debug || needsGuard(h)){SetTimer(h,timerId(),500,nullptr);++motionSlow;}
    else {KillTimer(h,timerId());++motionKill;}
}
struct AnchorCache {
    winrt::weak_ref<F> button;
    FrameworkElement::LayoutUpdated_revoker layoutRevoker{};
    uint64_t revision=0;
    ULONGLONG computedAt=0;
    HWND island=nullptr;
    POINT point{};
    RECT window{};
    UINT dpi=0;
    bool visible=false;
    bool found=false;
};
thread_local std::unordered_map<HWND,AnchorCache> anchorCache;
void forgetHost(HWND h) noexcept {
    KillTimer(h,timerId());
    fastTimerHosts.erase(h);
    anchorCache.erase(h);
    if(auto i=hostMotion.find(h);i!=hostMotion.end()){
        i->second.edge.stop();
        hostMotion.erase(i);
    }
}
thread_local uint64_t anchorRevision=1;
thread_local uint64_t geometryRevision=1;
F buttonFor(F e);
// Diagnostic mode only. A layout transform can be read back reliably only
// after the compositor has processed a frame.
struct Sample {
    std::weak_ptr<Node> tested;
    int phase=0;
    double original=0, scaled=0, localWidth=0;
};
thread_local Sample sample;
struct Probe {
    int glass=0,edge=0,round=0,grid=0,pipe=0,dateHidden=0,images=0,eligible=0,transform=0;
    int light=0;
};
void inspect(F const& e,int depth,Probe& p,bool chevron=false) {
    if(!e || depth>12)return;
    auto name=e.Name();
    if(name==L"InnerTextBlock" && chevron){
        if(auto t=e.try_as<Controls::TextBlock>()){
            auto text=t.Text();
            if(text.size()==1 && text[0]>=0xE000 && text[0]<=0xF8FF)p.grid=int(text[0]);
        }
    }
    if(!chevron){
        if(auto grid=e.try_as<Controls::Grid>()){
            auto b=grid.Background();
            p.glass|=b&&bool(b.try_as<Media::XamlCompositionBrushBase>());
            p.edge|=bool(grid.BorderBrush());
            p.round=std::max(p.round,(int)grid.CornerRadius().TopLeft);
        }
    }
    int size=V::GetChildrenCount(e);
    for(int i=0;i<size && i<32;i++){
        auto child=V::GetChild(e,i);
        if(child)inspect(child.try_as<F>(),depth+1,p,chevron);
    }
}
void tick(HWND h) noexcept;
void forget(ElementId id) noexcept;
void observe(ElementId id, F const& e) noexcept {
    if(prismConfig::host != prismConfig::Host::Explorer) return;
    try {
        if(auto i=nodes.find(id);i!=nodes.end()){
            if(i->second->weak.get()==e)return;
            forget(id);
        }
        auto cls=winrt::get_class_name(e);
        std::wstring kind;
        Controls::Grid chevronGrid{nullptr};
        if(cls==L"Taskbar.TaskListButton"){if(!debug)return;kind=L"button";}
        else if(cls==L"Taskbar.TaskbarFrame"){if(!debug)return;kind=L"frame";}
        // Needed in release too: the hover bound uses the live tray edge to
        // avoid painting a magnified app icon into a transient native overlap.
        else if(cls==L"SystemTray.SystemTrayFrame"){kind=L"tray";}
        else if(cls==L"SystemTray.ChevronIconView"){if(!debug)return;kind=L"chevron";}
        else if(cls==L"SystemTray.OmniButton"){
            if(e.Name()!=L"ControlCenterButton")return;
            kind=L"quickSettings";
        }
        else if(cls==L"Taskbar.TaskbarBackground"){
            auto name=e.Name();
            if(name==L"HoverFlyoutBackgroundControl")kind=L"preview";
            else if(name==L"BackgroundControl")kind=L"surface";
            else return;
        }
        else if(cls==L"SystemTray.Stack"){
            if(!debug||e.Name()!=L"ShowDesktopStack")return;
            kind=L"desktop";
        }
        else if(cls==L"Taskbar.TaskbarExtensionElement"){if(!debug)return;kind=L"extension";}
        else if(cls==L"Taskbar.ExperienceToggleButton"){
            if(e.Name()==L"LaunchListButton" &&
               wux::Automation::AutomationProperties::GetAutomationId(e)==L"StartButton")kind=L"start";
            else if(debug)kind=L"toggle";
            else return;
        }
        else {
            // Names are read once and only for classes which still need them.
            auto name=e.Name();
            if(name==L"InnerTextBlock" && e.try_as<Controls::TextBlock>()){
                chevronGrid=prismChevron::containerFor(e);
                if(!chevronGrid || !Wh_GetIntSetting(L"Layout.GridIcon") ||
                   Wh_GetIntSetting(L"MeasureOnly"))return;
                kind=L"chevronGlyph";
            }else if(name==L"BackgroundFill"){
                if(!e.try_as<Shapes::Rectangle>())return;
                kind=L"glare";
            }else if(name==L"ShowDesktopPipe")kind=L"pipe";
            else if((name==L"BadgeControl" && cls==L"Taskbar.Badge") ||
                    (name==L"OverlayIcon" && e.try_as<Controls::Image>()))kind=L"badge";
            else if(name==L"Icon"){
                if(!e.try_as<Controls::Image>())return;
                kind=L"image";
            }else if(debug){
                if(name==L"TaskbarFrameRepeater")kind=L"repeater";
                else if(name==L"SystemTrayFrameGrid")kind=L"traygrid";
                else if(name==L"TimeInnerTextBlock")kind=L"time";
                else if(name==L"DateInnerTextBlock")kind=L"date";
                else return;
            }else return;
        }
        auto n=std::make_shared<Node>(); n->weak=winrt::make_weak(e); n->kind=std::move(kind);
        if(chevronGrid){
            n->chevron=std::make_unique<prismChevron::Alignment>(chevronGrid,enabled);
            n->layoutRevoker=e.LayoutUpdated(winrt::auto_revoke,
                [weak=std::weak_ptr<Node>(n)](auto&&,auto&&) noexcept {
                    try{
                        auto node=weak.lock();
                        if(node && node->chevron)
                            if(auto glyph=node->weak.get())node->chevron->update(glyph);
                    }catch(...){}
                });
        }
        nodes.emplace(id,n);
        ++geometryRevision;
        if(n->kind==L"quickSettings")++anchorRevision;
        // Native width changes (including IME and tray updates) can occur at idle.
        if(n->kind==L"tray" || n->kind==L"surface"){
            n->sizeRevoker=e.SizeChanged(winrt::auto_revoke,
                [weak=std::weak_ptr<Node>(n)](auto&&,SizeChangedEventArgs const& args) noexcept {
                    try{
                        const auto before=args.PreviousSize().Width,after=args.NewSize().Width;
                        if(before==after || after<=0)return;
                        ++geometryRevision;
                        auto node=weak.lock();
                        auto element=node?node->weak.get():nullptr;
                        auto root=element?element.XamlRoot():nullptr;
                        if(!root)return;
                        for(auto h:g_taskbarSurfaceSubclassedWindows){
                            if(!belongsToHost(*node,root,h))continue;
                            if(enabled && before>0){
                                auto& motion=hostMotion[h];
                                motion.beginReflow(GetTickCount64());
                                if(node->kind==L"surface"){
                                    auto& edge=motion.edge;
                                    if(element.Margin().Left>0 && edge.centered(before,after,root.Size().Width)){
                                        if(edge.surface.lock()!=node)edge.stop();
                                        edge.render.revoke();
                                        edge.surface=node;
                                        edge.until=motion.trackUntil;
                                        edge.resize(before,after,node->slide && node->slide->animation);
                                        node->stopSlide();
                                    }else edge.stop();
                                }
                                // The shell can move a departing button across the tray
                                // before the next WM_TIMER is delivered.
                                tick(h);
                            }
                            requestFrame(h);
                            break;
                        }
                    }catch(...){}
                });
        }
        // LayoutUpdated covers the whole XAML tree, once per surface.
        if(n->kind==L"surface")try{
            n->layoutRevoker=e.LayoutUpdated(winrt::auto_revoke,
                [](auto&&,auto&&){++geometryRevision;});
        }catch(...){}
    }catch(...){}
}
void forget(ElementId id) noexcept {
    auto i=nodes.find(id); if(i==nodes.end())return;
    bool anchor=i->second->kind==L"quickSettings";
    if(debug && i->second->kind==L"preview")Wh_SetStringValue(L"PreviewGeometry",L"Removed");
    auto n=i->second;
    nodes.erase(i);
    n->removed=true;
    n->release();
    ++geometryRevision;
    if(anchor)++anchorRevision;
}
bool animationsEnabled(){
    BOOL animations=TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION,0,&animations,0);
    return animations && Wh_GetIntSetting(L"Motion.Animation")!=0;
}
void refreshMotion(){
    appliedMotionVersion=motionVersion.load();
    const bool next=animationsEnabled();
    const int nextPeak=std::clamp(Wh_GetIntSetting(L"Motion.Magnify"),100,150);
    const int nextRadius=std::clamp(Wh_GetIntSetting(L"Motion.Radius"),40,220);
    if(enabled==next && peak==nextPeak && radius==nextRadius)return;
    // Cancelling reflow also invalidates every intermediate button snapshot.
    ++geometryRevision;
    enabled=next;
    peak=nextPeak;
    radius=nextRadius;
    for(auto& [h,state]:hostMotion){
        state.settled=false;
        if(!enabled){state.edge.stop();state={};}
        requestFrame(h);
    }
    std::vector<std::shared_ptr<Node>> active;
    for(auto& [id,n]:nodes)if(n->chevron || n->transform)active.push_back(n);
    for(auto& n:active){
        if(n->chevron)n->chevron->setMotion(enabled);
        if(!enabled && n->transform)n->release();
    }
    if(debug)lastReport=0;
}
void refreshQuickSettingsAnchors() noexcept {
    ++anchorRevision;
    for(auto h:g_taskbarSurfaceSubclassedWindows){
        if(quickSettings::Enabled())requestFrame(h);
        else quickSettings::ClearAnchor(h);
    }
}
void stop() noexcept {
    if(shuttingDown.load(std::memory_order_relaxed)){
        prismLens::resetCache();
        startLens::resetCache();
    }
    if(mouseWakeHook){UnhookWindowsHookEx(mouseWakeHook);mouseWakeHook=nullptr;}
    mouseWakeTried=false;
    fastTimerHosts.clear();
    motionTicks=motionFast=motionSlow=motionKill=motionWakes=motionButtons=0;motionPerfStart=0;
    geoReads=geoHits=0; ++geometryRevision;
    for(auto h:g_taskbarSurfaceSubclassedWindows){
        KillTimer(h,timerId());
        quickSettings::ClearAnchor(h);
    }
    for(auto& [hwnd,cache]:anchorCache){
        try{if(cache.layoutRevoker)cache.layoutRevoker.revoke();}catch(...){}
    }
    anchorCache.clear();
    ++anchorRevision;
    highlightOwners.clear();highlightSeen=highlightRejected=highlightClaims=highlightReleases=0;
    highlightCalls=highlightBadBrush=highlightBadAlpha=0;
    for(auto& [h,state]:hostMotion)state.edge.stop();
    auto old=std::move(nodes);
    for(auto& [id,n]:old)n->release();
    ResetThreadLocal(nodes);sample={};ready=lastReport=0;
    hostMotion.clear();recorded=false;
    anchorCalls=anchorComputes=anchorHits=0;anchorPerfStart=lastAnchorPerf=0;
}
F parent(F const& e){
    auto p=V::GetParent(e);
    return p?p.try_as<F>():nullptr;
}
F buttonFor(F e){
    for(int i=0;i<6 && e;i++){
        e=parent(e);
        if(e && winrt::get_class_name(e)==L"Taskbar.TaskListButton")return e;
    }
    return nullptr;
}
Rect bounds(F const& e, UIElement const& root) {
    return e.TransformToVisual(root).TransformBounds({0,0,(float)e.ActualWidth(),(float)e.ActualHeight()});
}

void updateQuickSettingsAnchor(HWND taskbar) {
    ++anchorCalls;
    const ULONGLONG now=GetTickCount64();
    auto [it,inserted]=anchorCache.try_emplace(taskbar);
    auto& cache=it->second;
    RECT window{};
    if(!GetWindowRect(taskbar,&window)){
        cache.found=false;
        quickSettings::ClearAnchor(taskbar);
        return;
    }
    const UINT dpi=GetDpiForWindow(taskbar);
    bool visible=false;
    try{
        auto cached=cache.button.get();
        visible=cached && cached.Visibility()==Visibility::Visible;
    }catch(...){}
    constexpr ULONGLONG refreshMs=1000;
    const bool changed=cache.revision!=anchorRevision || cache.dpi!=dpi ||
        cache.visible!=visible || cache.window.left!=window.left ||
        cache.window.top!=window.top || cache.window.right!=window.right ||
        cache.window.bottom!=window.bottom || !cache.computedAt ||
        now-cache.computedAt>=refreshMs;
    if(!changed){
        ++anchorHits;
        return;
    }
    ++anchorComputes;
    try{if(cache.layoutRevoker)cache.layoutRevoker.revoke();}catch(...){}
    cache.layoutRevoker={};
    cache.revision=anchorRevision;
    cache.computedAt=now;
    cache.window=window;
    cache.dpi=dpi;
    cache.visible=false;
    cache.found=false;
    cache.island=nullptr;
    cache.button={};
    cache.point={};
    for (const auto& [id, node] : nodes) {
        if (node->kind != L"quickSettings") continue;
        auto button = node->weak.get();
        if (!button) continue;
        try{
            auto root = button.XamlRoot();
            if (!root || !root.Content()) continue;
            auto island = ResolveClickThroughIslandHwnd(root);
            if (!island || GetAncestor(island, GA_ROOT) != taskbar) continue;
            cache.button=winrt::make_weak(button);
            cache.visible=button.Visibility()==Visibility::Visible;
            if(!cache.visible)continue;
            try{
                cache.layoutRevoker=button.LayoutUpdated(winrt::auto_revoke,
                    [](auto&&,auto&&){++anchorRevision;++geometryRevision;});
            }catch(...){}
            const auto box = bounds(button, root.Content());
            const double scale = island && GetDpiForWindow(island)
                ? GetDpiForWindow(island) / 96.0 : root.RasterizationScale();
            if (!(box.Width > 0 && box.Height > 0 && scale > 0) ||
                !std::isfinite(box.X) || !std::isfinite(box.Y)) continue;
            POINT point{std::lround((box.X + box.Width / 2) * scale),
                        std::lround(box.Y * scale)};
            if(ClientToScreen(island,&point) && ScreenToClient(taskbar,&point)){
                cache.island=island;
                cache.point=point;
                cache.found=true;
                break;
            }
        }catch(...){continue;}
    }
    if(cache.found)quickSettings::PublishAnchor(taskbar,cache.point);
    else quickSettings::ClearAnchor(taskbar);
}
using FrameTime=std::chrono::steady_clock::time_point;
bool ownTransform(Node& n,F const& e,double cx,double cy){
    if(!n.transform){
        // Only take over a default or identity matrix. Do not touch a binding
        // or a transform authored by the shell or another mod.
        auto prop=UIElement::RenderTransformProperty();
        auto local=e.ReadLocalValue(prop);
        n.unset=local==DependencyProperty::UnsetValue();
        auto prev=e.RenderTransform();
        if(!n.unset && local && !local.try_as<Media::Transform>())return false;
        if(prev){
            auto matrix=prev.try_as<Media::MatrixTransform>();
            if(!matrix)return false;
            auto m=matrix.Matrix();
            if(m.M11!=1||m.M22!=1||m.M12||m.M21||m.OffsetX||m.OffsetY)return false;
        }
        Media::CompositeTransform t;
        t.CenterX(cx);t.CenterY(cy);
        n.previous=prev;e.RenderTransform(t);n.transform=t;
    }
    if(e.RenderTransform()!=n.transform){n.release();return false;}
    return true;
}
// Use Start's compositor position in the same frame as the glass. During a
// delayed removal Offset still describes the old layout, so hold the old edge
// until TransformToVisual first observes the native slide.
bool composeSlide(Node& n,F const& e,F const& button,float width,float dx,float dpi,float home,bool hold){
    if(n.slide){
        if(n.button.get()!=button || n.slide->width!=width || !n.slide->owns(e.TransformMatrix()))
            return false;
        if(n.slide->animation)return n.slide->home==home && n.slide->dpi==dpi;
        if(hold)return true;
    }else{
        if(e.TransformMatrix()!=Node::Slide::Matrix::identity())return false;
        n.button=winrt::make_weak(button);
        n.slide=std::make_unique<Node::Slide>();
        n.slide->width=width;
        if(hold){
            n.slide->hold=dx;
            e.TransformMatrix(Node::Slide::at(dx,width));
            return true;
        }
    }
    auto source=wuxh::ElementCompositionPreview::GetElementVisual(button);
    auto animation=source.Compositor().CreateExpressionAnimation(
        L"Matrix4x4(1.0 - Round((src.Offset.X - home) * dpi) / (dpi * span),0,0,0,"
        L"0,1,0,0,0,0,1,0,Round((src.Offset.X - home) * dpi) / dpi,0,0,1)");
    animation.SetReferenceParameter(L"src",source);
    animation.SetScalarParameter(L"home",home);
    animation.SetScalarParameter(L"span",width);
    animation.SetScalarParameter(L"dpi",dpi);
    animation.Target(L"TransformMatrix");
    e.StartAnimation(animation);
    n.slide->home=home;
    n.slide->dpi=dpi;
    n.slide->animation=std::move(animation);
    return true;
}
// Only the glass follows Start. Keep the right edge anchored at the tray.
bool alignStart(HostMotion::StartEdge& edge,Node& n,const Node& start,
                const winrt::Windows::Foundation::IInspectable& args=nullptr) noexcept {
    try{
        auto e=n.weak.get(),button=start.weak.get();
        if(!e || !button || n.removed || start.removed)return false;
        auto root=e.XamlRoot();
        if(!root || root!=button.XamlRoot() || button.Visibility()!=Visibility::Visible)return false;
        auto panel=parent(button);
        if(!panel)return false;
        const double width=e.ActualWidth();
        const double visualX=button.TransformToVisual(panel).TransformPoint({0,0}).X;
        auto frame=args?args.try_as<Media::RenderingEventArgs>():nullptr;
        const double ms=frame?frame.RenderingTime().count()/10000.:0.;
        const auto home=button.ActualOffset().x;
        const auto dpi=root.RasterizationScale();
        const double dx=edge.follow(visualX-home,bool(edge.render),dpi,ms);
        if(!dx || !(std::abs(dx)<width))return false;
        // If another style takes the 2D transform mid-slide, yield the glass.
        if(e.ReadLocalValue(UIElement::RenderTransformProperty())!=DependencyProperty::UnsetValue())return false;
        if(!n.glass){
            if(e.Transform3D() || e.ReadLocalValue(UIElement::Transform3DProperty())!=DependencyProperty::UnsetValue())
                return false;
            if(e.Projection() || e.ReadLocalValue(UIElement::ProjectionProperty())!=DependencyProperty::UnsetValue())
                return false;
            try{
                return composeSlide(n,e,button,float(width),float(dx),dpi,home,edge.holdGlass());
            }catch(...){
                // Keep the Rendering fallback on shells that reject a facade animation.
                n.stopSlide();
                if(e.TransformMatrix()!=Node::Slide::Matrix::identity())return false;
            }
            Media::Media3D::CompositeTransform3D glass;
            glass.CenterX(width);
            e.Transform3D(glass);
            n.glass=glass;
        }
        if(e.Transform3D()!=n.glass)return false;
        const double scale=1-dx/width;
        if(n.glass.CenterX()!=width)n.glass.CenterX(width);
        if(n.writtenScale!=scale){
            n.glass.ScaleX(scale);
            n.writtenScale=scale;
        }
        return true;
    }catch(...){return false;}
}
bool followStart(HWND h,HostMotion::StartEdge& edge,const std::vector<std::shared_ptr<Node>>& frame,ULONGLONG now){
    if(!edge.until)return false;
    if(now>=edge.until){edge.stop();return false;}
    if(edge.render)return true;
    auto surface=edge.surface.lock();
    if(surface && !surface->removed)try{
        auto e=surface->weak.get();
        auto root=e?e.XamlRoot():nullptr;
        if(root && belongsToHost(*surface,root,h))for(auto& start:frame){
            if(start->kind!=L"start" || start->removed)continue;
            auto button=start->weak.get();
            if(!button || button.XamlRoot()!=root)continue;
            if(!alignStart(edge,*surface,*start))break;
            if(edge.waiting || surface->slide)return true;
            // Subscribe only during the actual slide. While waiting for a
            // delayed removal the existing reflow timer is sufficient.
            edge.render=Media::CompositionTarget::Rendering(winrt::auto_revoke,
                [h,surface,start](auto&&,auto&& args) noexcept {
                    auto it=hostMotion.find(h);
                    if(it==hostMotion.end())return;
                    auto& live=it->second.edge;
                    if(live.render && live.surface.lock()==surface &&
                       !alignStart(live,*surface,*start,args))live.stop();
                });
            return true;
        }
    }catch(...){}
    edge.stop();
    return false;
}
bool animate(Node& n,F const& e,const IconTarget& goal,FrameTime now,double width,double height) {
    const double target=goal.scale,shift=goal.shift;
    if(!n.transform && target>=1 && target<=1.001 && std::abs(shift)<.05 &&
       (!goal.slotWidth || goal.safeShift(width,1,0)==0))return false;
    if(!ownTransform(n,e,width/2,IconTarget::pivotY(height,plates)))return false;
    double dt=std::chrono::duration<double>(now-n.stamp).count();
    if(dt>.09)dt=.016;
    n.stamp=now;
    goal.step(width,n.scale,n.offset,n.zoomSpeed,n.offsetSpeed,dt);
    if(n.scale==1 && n.offset==0 && target==1 && shift==0){n.release();return false;}
    if(n.scale!=n.writtenScale){
        // Preserve the original exit path when the tray squeezes an icon.
        if(!plates && (n.scale<1)!=(n.writtenScale<1))
            n.transform.CenterY(IconTarget::pivotY(height,plates,n.scale));
        n.transform.ScaleX(n.scale);n.transform.ScaleY(n.scale);
        n.writtenScale=n.scale;
    }
    if(n.offset!=n.writtenOffset){
        n.transform.TranslateX(n.offset);n.writtenOffset=n.offset;
    }
    return true;
}
// The light shares the native end cap's bounds. Keep the input grid
// unchanged and the separator above it at a fixed width.
Media::LinearGradientBrush endLight(F const& pipe){
    auto grid=parent(pipe);if(!grid)return nullptr;
    int count=V::GetChildrenCount(grid);
    for(int i=0;i<count;i++){
        auto layer=V::GetChild(grid,i).try_as<Controls::Grid>();
        if(!layer || layer.Name()!=L"ContentGrid" || !layer.Background())continue;
        auto brush=layer.Background().try_as<Media::LinearGradientBrush>();
        if(brush && brush.GradientStops().Size()==6)return brush;
    }
    return nullptr;
}
double lightTarget(int state){return state==1?.86:state==2?1.:0.;}
bool paintDesktop(F const& f,double light){
    auto brush=endLight(f);
    if(!brush)return false;
    if(brush.Opacity()!=light)brush.Opacity(light);
    return true;
}
int desktopState(Rect const& r,double x,double y,bool pressed){
    if(x<r.X || x>=r.X+r.Width || y<r.Y || y>=r.Y+r.Height)return 0;
    return pressed?2:1;
}
bool updateDesktop(HWND h,RECT screen,POINT pt,bool inHost,FrameTime now){
    bool pending=false;
    for(auto const& [id,n]:nodes){
        if(n->kind!=L"pipe"||(!inHost && !n->desktopLight))continue;
        auto f=n->weak.get();if(!f)continue;
        auto xr=f.XamlRoot();if(!xr||!xr.Content())continue;
        if(!belongsToHost(*n,xr,h))continue;
        int next=0;
        if(inHost){
            auto grid=parent(f);if(!grid)continue;
            auto box=bounds(grid,xr.Content());
            double dpi=GetDpiForWindow(h)/96.;
            if(dpi<=0)continue;
            next=desktopState(box,taskbarX(pt.x,screen.left,dpi),(pt.y-screen.top)/dpi,false);
            if(next){
                if(GetAncestor(WindowFromPoint(pt),GA_ROOT)!=h)next=0;
                else if(GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON)?VK_RBUTTON:VK_LBUTTON)&0x8000)next=2;
            }
        }
        double target=lightTarget(next),level=n->desktopLight;
        n->desktopTarget=next;
        if(level==0 && !next)continue;
        double elapsed=std::chrono::duration<double>(now-n->stamp).count();
        n->stamp=now;
        if(!enabled || next==2)level=target;
        else{
            double dt=elapsed>.10?.016:elapsed;
            level+=(target-level)*(1-std::exp(-dt*(target>level?31.:20.)));
            if(std::abs(target-level)<.006)level=target;
        }
        if(!paintDesktop(f,level)){n->desktopLight=0;continue;}
        n->desktopLight=level;
        if(level!=target)pending=true;
    }
    return pending;
}
bool hasVisuals(HWND h) noexcept {
    for(auto const& [id,n]:nodes){
        if(!n->lit && !n->transform && !n->glass && !n->slide && n->desktopLight<=0)continue;
        if(!n->cachedIsland || GetAncestor(n->cachedIsland,GA_ROOT)==h)return true;
    }
    return false;
}
void tick(HWND h) noexcept {
    if(!g_initializedForThread||busy||!g_taskbarSurfaceSubclassedWindows.contains(h))return;
    ++motionTicks;
    busy=true;
    struct Guard{~Guard(){busy=false;}} guard;
    try {
        const auto now=GetTickCount64();
        if(debug){
            if(!motionPerfStart)motionPerfStart=now;
            if(now-motionPerfStart>=1000){
                wchar_t perf[180];
                swprintf_s(perf,L"Ticks=%llu Fast=%llu Slow=%llu Kill=%llu MouseWakes=%llu Buttons=%llu Hook=%d",
                    (unsigned long long)motionTicks,(unsigned long long)motionFast,
                    (unsigned long long)motionSlow,(unsigned long long)motionKill,
                    (unsigned long long)motionWakes,(unsigned long long)motionButtons,mouseWakeHook?1:0);
                Wh_SetStringValue(L"MotionPerf",perf);
                motionTicks=motionFast=motionSlow=motionKill=motionWakes=motionButtons=0;motionPerfStart=now;
                swprintf_s(perf,L"GeoReads=%llu GeoHits=%llu Revision=%llu",
                    (unsigned long long)geoReads,(unsigned long long)geoHits,
                    (unsigned long long)geometryRevision);
                Wh_SetStringValue(L"SurfacePerf",perf);
                swprintf_s(perf,L"Owned=%zu Seen=%llu Rejected=%llu Claims=%llu Releases=%llu Calls=%llu BadBrush=%llu BadAlpha=%llu",
                    liveHighlightOwners(),(unsigned long long)highlightSeen,
                    (unsigned long long)highlightRejected,(unsigned long long)highlightClaims,
                    (unsigned long long)highlightReleases,(unsigned long long)highlightCalls,
                    (unsigned long long)highlightBadBrush,(unsigned long long)highlightBadAlpha);
                Wh_SetStringValue(L"HighlightOwnership",perf);
                highlightSeen=highlightRejected=0;
                geoReads=geoHits=0;
            }
        }
        if(appliedMotionVersion!=motionVersion.load())refreshMotion();
        auto& motion=hostMotion[h];
        if(!ready)ready=now+850;
        RECT screen{};POINT pt{};
        if(!GetWindowRect(h,&screen))return;
        if (quickSettings::Enabled()) {
            if(!anchorPerfStart)anchorPerfStart=now;
            updateQuickSettingsAnchor(h);
            if(debug && now-lastAnchorPerf>=1000){
                lastAnchorPerf=now;
                wchar_t perf[180];
                swprintf_s(perf,L"Calls=%llu Compute=%llu Hits=%llu ElapsedMs=%llu CallsPerSec=%.1f ComputePerSec=%.1f Nodes=%zu",
                    (unsigned long long)anchorCalls,(unsigned long long)anchorComputes,(unsigned long long)anchorHits,
                    (unsigned long long)(now-anchorPerfStart),
                    (now-anchorPerfStart)?anchorCalls*1000.0/(now-anchorPerfStart):0.0,
                    (now-anchorPerfStart)?anchorComputes*1000.0/(now-anchorPerfStart):0.0,nodes.size());
                Wh_SetStringValue(L"QuickSettingsPerf",perf);
            }
        }
        const bool inHost=IsWindowVisible(h) &&
            GetCursorPos(&pt) && PtInRect(&screen,pt) &&
            MonitorFromPoint(pt,MONITOR_DEFAULTTONULL)==MonitorFromWindow(h,MONITOR_DEFAULTTONEAREST) &&
            screen.right-screen.left>screen.bottom-screen.top;
        const auto frameTime=std::chrono::steady_clock::now();
        bool desktopPending=updateDesktop(h,screen,pt,inHost,frameTime);
        const bool inside=enabled && inHost;
        bool report=debug && now>=ready && lastReport==0 && (!inside || now-ready>=3000);
        if(debug && sample.phase){
            if(auto n=sample.tested.lock()){
                if(auto e=n->weak.get()){
                    auto xr=e.XamlRoot();
                    if(xr && xr.Content()){
                        auto r=bounds(e,xr.Content());
                        if(sample.phase==1){
                            sample.scaled=r.Width;
                            if(n->transform){
                                sample.localWidth=n->transform.TransformBounds({0,0,(float)e.ActualWidth(),(float)e.ActualHeight()}).Width;
                            }
                            n->release();
                            sample.phase=2;
                            return;
                        }
                        int result=0;
                        if(sample.scaled>sample.original+.5)result=1;
                        if(result && std::abs(sample.original-r.Width)<.03)result=2;
                        wchar_t info[256];
                        swprintf_s(info,L"Before=%.2f During=%.2f Matrix=%.2f After=%.2f Transform=%d",sample.original,sample.scaled,sample.localWidth,(double)r.Width,result);
                        Wh_SetStringValue(L"MotionCheck",info);
                    }
                }
            }
            sample={};
        }
        ensureMouseWakeHook();
        bool tracking=motion.trackUntil!=0;
        if(!inside)motion.settled=false;
        if(!tracking && !inside && !report && !desktopPending && !hasVisuals(h)){
            schedule(h,false,false);
            return;
        }
        if(inside && !report && !tracking && motion.settled &&
           motion.revision==geometryRevision && motion.cursor.x==pt.x && motion.cursor.y==pt.y
        ){
            schedule(h,desktopPending,hasVisuals(h));
            return;
        }
        motion.cursor=pt;
        motion.revision=geometryRevision;
        motion.settled=false;
        thread_local std::vector<std::shared_ptr<Node>> copy;
        struct IconFrame : IconSlot {
            Node* node;
            F image;
            double height;
        };
        thread_local std::vector<IconFrame> icons;
        // tick is non-reentrant. Keep capacity but never retain XAML across frames.
        struct ClearFrame { ~ClearFrame(){icons.clear();copy.clear();} } clearFrame;
        copy.reserve(nodes.size());
        double activeLeft=std::numeric_limits<double>::infinity(),activeRight=-activeLeft;
        for(auto& [id,n]:nodes){
            if(n->transform && n->boxValid){
                activeLeft=std::min(activeLeft,double(n->cachedBox.X));
                activeRight=std::max(activeRight,double(n->cachedBox.X+n->cachedBox.Width));
            }
            copy.push_back(n);
        }
        std::wstring layout;
        int count=0;
        bool iconPending=false;
        Probe probe;
        const double dpi=(double)GetDpiForWindow(h)/96.0;
        const double pointerX=taskbarX(pt.x,screen.left,dpi);
        const double depth=IconTarget::fade((pt.y-screen.top)/dpi,12.);
        double trayLeft=0;bool trayKnown=false;XamlRoot trayRoot{nullptr};
        for(auto const& item:copy)if(item->kind==L"tray")try{
            auto e=item->weak.get();if(!e)continue;
            auto xr=e.XamlRoot();if(!xr||!xr.Content())continue;
            if(!belongsToHost(*item,xr,h) || e.Visibility()!=Visibility::Visible)continue;
            auto box=bounds(e,xr.Content());
            if(box.Width>0&&box.X>0){trayLeft=box.X;trayKnown=true;trayRoot=xr;break;}
        }catch(...){}
        bool geometryMoving=motion.trayLeft!=(trayKnown?trayLeft:0.);
        // Layout can also change without a click (IME, tray icons, app launch).
        if(enabled && geometryMoving && motion.trayLeft && trayKnown && !tracking){
            motion.beginReflow(now);
            tracking=true;
        }
        const double oldTray=motion.trayLeft;
        motion.trayLeft=trayKnown?trayLeft:0.;
        // Even a tray-only resize can start a delayed Start slide. Tray X
        // can also reverse between app changes. Neither ends glass tracking.
        const bool magnify=inside && peak>100 && (!trayKnown || pointerX<trayLeft);
        for(auto const& item:copy)try{
            auto& n=*item;
            const bool image=n.kind==L"image";
            if(!report && !image && n.kind!=L"glare" && !(debug && n.kind==L"preview"))continue;
            // Do the cheap distance checks before resolving the XAML element.
            bool reuseBox=false;
            const bool idleImage=image && !n.transform && !magnify && !tracking && activeLeft>activeRight;
            if(n.removed || (idleImage && !report))continue;
            if(image && n.boxValid && n.boxRevision==geometryRevision){
                const auto& box=n.cachedBox;
                const double center=box.X+box.Width*.5;
                const bool nearPointer=magnify && std::abs(pointerX-center)<radius+box.Width;
                const bool nearTray=trayKnown && box.X+box.Width>=trayLeft-(tracking?box.Width:2*IconTarget::clearance);
                const bool nearSpring=box.X<=activeRight && box.X+box.Width>=activeLeft;
                if(!report && !n.transform && !nearPointer && !nearTray && !nearSpring)continue;
                reuseBox=!tracking && !nearTray;
            }
            auto e=n.weak.get();
            auto xr=e?e.XamlRoot():nullptr;
            auto content=xr?xr.Content():nullptr;
            if(!content){n.boxValid=false;n.release();continue;}
            if(!belongsToHost(n,xr,h))continue;
            if(n.kind==L"preview"){
                if(debug)try{
                    auto r=bounds(e,content);
                    wchar_t info[160];
                    swprintf_s(info,L"W=%.0f H=%.0f Root=%d",(double)r.Width,(double)r.Height,
                        (int)(e.XamlRoot() && e.XamlRoot().Content()==content));
                    Wh_SetStringValue(L"PreviewGeometry",info);
                }catch(...){}
                continue;
            }
            if(n.kind==L"glare"){
                auto rect=e.try_as<Shapes::Rectangle>();
                auto owner=rect?highlightOwnerFor(rect):nullptr;
                if(!owner){++highlightRejected;n.lit=false;continue;}
                ++highlightSeen;
                auto fill=rect.Fill();
                auto brush=fill ? fill.try_as<Media::LinearGradientBrush>() : nullptr;
                if(!brush || brush.GradientStops().Size()!=3)continue;
                Rect r{};
                if(!tracking && n.boxValid && n.boxRevision==geometryRevision){r=n.cachedBox;++geoHits;}
                else{
                    r=bounds(e,content);
                    n.cachedBox=r;n.boxRevision=geometryRevision;n.boxValid=true;++geoReads;
                }
                if(r.Width<10)continue;
                probe.light=1;
                const float u=float((pointerX-r.X)/r.Width);
                const float spread=std::min(owner->finish.pointerSpread,
                                            owner->finish.pointerBase/r.Width);
                if(inside && u>=0 && u<=1){
                    float nextStart=u-spread,nextEnd=u+spread;
                    if(!n.lit || brush.StartPoint().X!=nextStart || brush.EndPoint().X!=nextEnd){
                        brush.StartPoint({nextStart,0});brush.EndPoint({nextEnd,0});
                    }
                    n.lit=true;
                }else if(n.lit){
                    brush.StartPoint({-2,0});brush.EndPoint({-1,0});n.lit=false;
                }
                continue;
            }
            if(report){
                if(n.kind==L"surface")inspect(e,0,probe);
                if(n.kind==L"chevron")inspect(e,0,probe,true);
                if(n.kind==L"pipe")probe.pipe=e.Visibility()==Visibility::Visible && e.Opacity()>.9 && e.ActualWidth()>0;
                if(n.kind==L"date")probe.dateHidden=e.Visibility()==Visibility::Collapsed;
            }
            if(report && layout.size()<1550){
                auto r=bounds(e,content);
                wchar_t line[160];
                swprintf_s(line,L"%s(%.0f,%.0f,%.0f,%.0f) ",n.kind.c_str(),r.X,r.Y,r.Width,r.Height);
                layout+=line;
            }
            if(!image)continue;
            if(report && e.ActualWidth()>8){
                probe.images++;
                if(auto b=buttonFor(e);b && bounds(b,content).X>=0){
                    probe.eligible++;
                    if(enabled && !sample.phase && !n.transform && peak>100 && !inside){
                        auto before=bounds(e,content);
                        if(animate(n,e,{1.25,.5},frameTime,e.ActualWidth(),e.ActualHeight()) && n.transform && n.transform.ScaleX()>1.01){
                            sample.tested=item;
                            sample.phase=1;sample.original=before.Width;
                            probe.transform=1;
                            Wh_SetStringValue(L"MotionCheck",L"Pending=1");
                            continue;
                        }
                    }
                }
            }
            if(idleImage)continue;
            IconTarget goal;
            Rect box{};
            bool haveBox=false;
            const double width=e.ActualWidth(),height=e.ActualHeight();
            double sweep=0;
            F button{nullptr};
            if(enabled && height>8 && width>8 && e.Visibility()==Visibility::Visible){
                auto cached=n.button.get();
                button=n.boxValid && n.boxRevision==geometryRevision && cached?cached:buttonFor(e);
                if(button && cached!=button){
                    n.release();
                    n.boxValid=false;
                    n.button=winrt::make_weak(button);
                }
                if(button && reuseBox && n.boxValid){
                    box=n.cachedBox;haveBox=true;++geoHits;
                }
                else if(button && button.Visibility()==Visibility::Visible && button.XamlRoot()==xr){
                    box=bounds(button,content);
                    if(!n.boxValid || n.boxRevision!=geometryRevision){
                        auto host=V::GetParent(button);
                        auto repeater=host?host.try_as<muxc::ItemsRepeater>():nullptr;
                        bool exiting=repeater && repeater.GetElementIndex(button)<0;
                        if(n.exiting && !exiting)n.release();
                        n.exiting=exiting;
                    }
                    // The old trailing button can move left before its neighbour
                    // follows. Reserve that displacement for the handoff frame.
                    if(n.boxValid && oldTray && trayLeft>oldTray && xr==trayRoot &&
                       n.cachedBox.X+box.Width>=oldTray)
                        sweep=std::max(0.,double(n.cachedBox.X-box.X));
                    if(tracking && (!n.boxValid || std::abs(box.X-n.cachedBox.X)>.01 ||
                                    box.Width!=n.cachedBox.Width))geometryMoving=true;
                    n.cachedBox=box;n.boxRevision=geometryRevision;n.boxValid=true;haveBox=true;++geoReads;
                }
                haveBox=haveBox && box.Width>16 && box.Width<86 && box.Height>12 && std::isfinite(box.X);
                if(haveBox){
                    const bool sameTray=trayKnown && xr==trayRoot;
                    if(magnify && IconTarget::canHover(n.exiting,trayKnown,sameTray,box.X,trayLeft)){
                        double delta=pointerX-(box.X+box.Width/2);
                        double trayDistance=sameTray?trayLeft-pointerX:std::numeric_limits<double>::infinity();
                        double cap=std::min({peak*.01,(box.Height-12.)/height,(box.Width-2.)/width});
                        if(plates)cap=std::min(cap,30./std::max(width,height));
                        goal.hover(delta,radius,trayDistance,box.Width,width,1+(cap-1)*depth,plates);
                    }
                    if(sameTray)goal.avoidTray(box.X+box.Width,trayLeft,box.Width,width);
                }
            }
            if(!haveBox){
                n.boxValid=false;
                if(n.transform)n.release();
                continue;
            }
            icons.push_back({{winrt::get_abi(xr),winrt::get_abi(button),box.X+box.Width*.5,width,goal,sweep,n.scale,n.offset},&n,e,height});
        }catch(...){item->boxValid=false;item->release();}
        separateIcons(icons);
        for(auto& icon:icons)try{
            auto& n=*icon.node;
            if(n.removed)continue;
            const auto& goal=icon.goal;
            if(animate(n,icon.image,goal,frameTime,icon.width,icon.height))count++;
            if(n.transform && (n.scale!=goal.scale || n.offset!=goal.shift))iconPending=true;
        }catch(...){icon.node->release();}
        // Use the rendered icon position, without scaling native badge text.
        for(auto& item:copy)if(item->kind==L"badge" && !item->removed)try{
            auto& badge=*item;
            if(!badge.transform && icons.empty())continue;
            auto e=badge.weak.get();
            auto root=e?e.XamlRoot():nullptr;
            if(!root){badge.release();continue;}
            if(!belongsToHost(badge,root,h))continue;
            bool moved=false;
            if(e.Visibility()==Visibility::Visible && e.ActualWidth()>0){
                auto button=buttonFor(e);
                for(auto& icon:icons){
                    auto& n=*icon.node;
                    if(!button || icon.button!=winrt::get_abi(button) || n.removed ||
                       !n.transform || n.scale<=1 || n.exiting)continue;
                    auto p=e.ActualOffset();
                    auto box=n.cachedBox;
                    double right=box.Width;
                    if(trayKnown && root==trayRoot)right=std::min(right,trayLeft-box.X);
                    double dx=IconSlot::badgeShift(n.offset+(n.scale-1)*icon.width*.5,
                        p.x,right-p.x-e.ActualWidth());
                    double dy=IconSlot::badgeShift(-(n.scale-1)*icon.height*.25,p.y,0);
                    if((dx || dy) && ownTransform(badge,e,0,0)){
                        if(badge.transform.TranslateX()!=dx)badge.transform.TranslateX(dx);
                        if(badge.transform.TranslateY()!=dy)badge.transform.TranslateY(dy);
                        moved=true;
                    }
                    break;
                }
            }
            if(!moved && badge.transform)badge.release();
        }catch(...){item->release();}
        // [PRISM-TRACE] diagnostic-only geometry timeline for the click
        // stretch/overlap investigation. Never compiled into a release.
        if(followStart(h,motion.edge,copy,now))geometryMoving=true;
        motion.finishFrame(now,geometryMoving);
        // Distant cached buttons may still contain intermediate native positions.
        if(tracking && !motion.trackUntil)++geometryRevision;
        motion.settled=inside && !tracking && !iconPending && !sample.phase;
        bool fastNow=sample.phase || desktopPending || iconPending || tracking
            ;
        schedule(h,fastNow,!fastNow && hasVisuals(h));
        if(debug && count && !recorded){recorded=true;Wh_SetIntValue(L"Magnified",count);}
        if(report && !layout.empty()){
            if(!probe.transform)Wh_SetStringValue(L"MotionCheck",inside?L"CursorInside=1":L"NoSample=1");
            lastReport=now;Wh_SetStringValue(L"Layout",layout.c_str());
            wchar_t data[300];
            swprintf_s(data,L"Tick=%u Process=%u Active=%d Glass=%d Edge=%d Radius=%d Chevron=%04X Desktop=%d DateHidden=%d Images=%d Eligible=%d Transform=%d Light=%d",
                (unsigned)GetTickCount(),(unsigned)GetCurrentProcessId(),(int)enabled,probe.glass,probe.edge,probe.round,probe.grid,probe.pipe,probe.dateHidden,probe.images,probe.eligible,probe.transform,probe.light);
            Wh_SetStringValue(L"Probe",data);
        }
    }catch(...) {Wh_Log(L"Skipping a layout pass");}
}
} // namespace prism



// A reallocation invalidates the window, so the fill rides the paint which
// follows it. The fill can't be left to that paint: every DC it hands out is
// clipped to what the child windows leave uncovered, and the XAML island
// leaves nothing.
LRESULT CALLBACK TaskbarSurfaceSubclassProc(HWND hWnd,
                                            UINT uMsg,
                                            WPARAM wParam,
                                            LPARAM lParam,
                                            DWORD_PTR) {
    if (uMsg == WM_TIMER && wParam == prism::timerId()) {
        prism::tick(hWnd);
        return 0;
    }
    if (uMsg == WM_SETTINGCHANGE) {
        ++prism::motionVersion;
        prism::requestFrame(hWnd);
    }
    switch (uMsg) {
        case WM_PAINT:
            ResetTaskbarWindowSurface(hWnd);
            break;

        case WM_NCDESTROY:
            prism::forgetHost(hWnd);
            g_taskbarSurfaceSubclassedWindows.erase(hWnd);
            break;
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// Idempotent, so a window reached both by creation and by the sweep below is
// only subclassed once.
void EnsureTaskbarSurfaceSubclass(HWND hWnd) {
    if (g_taskbarSurfaceSubclassedWindows.contains(hWnd)) {
        return;
    }

    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(
            hWnd, TaskbarSurfaceSubclassProc, 0)) {
        return;
    }

    g_taskbarSurfaceSubclassedWindows.insert(hWnd);
    prism::requestFrame(hWnd);

    // Leftovers already in the surface don't invalidate the window, so no
    // paint would come to fill on.
    ResetTaskbarWindowSurface(hWnd);
}

// Covers the taskbars which already exist when the mod is enabled. Later ones
// are subclassed as they are created.
void EnsureTaskbarSurfaceSubclasses() {
    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM) -> BOOL {
            if (IsTaskbarTopLevelWindow(hWnd)) {
                EnsureTaskbarSurfaceSubclass(hWnd);
            }

            return TRUE;
        },
        0);
}

// Item elements sitting in a recycle pool, consumed by the matching
// ElementPrepared. A freshly created element is prepared without ever having
// been in one, and its Add mutation already applied the styles, so re-matching
// it would restore and re-push every value for nothing.
thread_local std::unordered_set<ElementId> g_recycledElements;

// The item each element was last matched against, which lets a reuse for that
// same item be left alone. A layout can realize elements during measure only to
// ask for their size and recycle them again during arrange, so an element is
// cleared and handed straight back for the same item on every layout pass.
// Re-matching there sets dependency properties from inside the pass, which
// dirties layout and schedules another one, and layout never settles: XAML
// gives up after enough passes and fails the process with a layout cycle.
//
// A boxed value is recorded by value, since a source can box it anew on every
// read. Anything else is recorded by a weak reference, so that a destroyed item
// can't be mistaken for a successor at the same address, which would leave an
// element wearing the styles matched for its predecessor.
using RepeaterItem =
    std::variant<winrt::weak_ref<wf::IInspectable>, UnboxedPropertyValue>;

thread_local std::unordered_map<ElementId, RepeaterItem> g_elementMatchedItems;

struct VirtualizingRepeaterState {
    muxc::ItemsRepeater::ElementClearing_revoker elementClearingRevoker;
    muxc::ItemsRepeater::ElementPrepared_revoker elementPreparedRevoker;
};

thread_local std::unordered_map<ElementId, VirtualizingRepeaterState>
    g_virtualizingRepeaters;

// The id of an element which was reached some other way, e.g. by walking the
// visual tree. None for an element the mutation callbacks never reported, which
// leaves callers to skip it rather than key it by something made up.
ElementId ElementIdFromElement(FrameworkElement const& element) {
    if (!element) {
        return ElementId::None;
    }

    try {
        auto it = g_elementIds.find(HandleFromInspectable(element));
        if (it == g_elementIds.end() ||
            !ElementIdEntryNames(it->second, element)) {
            return ElementId::None;
        }

        return it->second.id;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return ElementId::None;
    }
}

// Tear down and re-match every element of a subtree. The whole subtree is
// revisited rather than only its root, since a rule can match a descendant
// through a condition on an ancestor, and descendants of a reused element get
// no mutation of their own.
void ReapplyCustomizationsForSubtree(FrameworkElement element) {
    // Caught per element, both because these run from a layout pass the caller
    // can't fail, and so that one element's failure doesn't skip the rest of
    // the subtree.
    try {
        if (auto elementId = ElementIdFromElement(element);
            elementId != ElementId::None) {
            CleanupCustomizations(elementId);
            auto className = winrt::get_class_name(element);
            ApplyCustomizations(elementId, element, className.c_str());
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    // Snapshotted because applying a style runs arbitrary XAML work which can
    // change the children collection mid-walk.
    std::vector<FrameworkElement> children;
    try {
        int count = Media::VisualTreeHelper::GetChildrenCount(element);
        for (int i = 0; i < count; i++) {
            if (auto child = Media::VisualTreeHelper::GetChild(element, i)
                                 .try_as<FrameworkElement>()) {
                children.push_back(std::move(child));
            }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return;
    }

    for (const auto& child : children) {
        ReapplyCustomizationsForSubtree(child);
    }
}

// The item a repeater realized an element for, nullopt when there is no such
// item or it is neither a boxed value nor supports a weak reference.
std::optional<RepeaterItem> RepeaterItemAt(muxc::ItemsRepeater const& repeater,
                                           int index) {
    try {
        auto itemsSourceView = repeater.ItemsSourceView();
        if (!itemsSourceView || index < 0 || index >= itemsSourceView.Count()) {
            return std::nullopt;
        }

        auto item = itemsSourceView.GetAt(index);
        if (auto value = TryUnboxPropertyValue(item)) {
            return RepeaterItem{std::move(*value)};
        }

        if (auto weakItem = TryMakeWeak(item)) {
            return RepeaterItem{std::move(weakItem)};
        }

        return std::nullopt;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        return std::nullopt;
    }
}

// Never true for a destroyed item.
bool SameRepeaterItem(RepeaterItem const& a, RepeaterItem const& b) {
    using WeakItem = winrt::weak_ref<wf::IInspectable>;
    if (auto* weakA = std::get_if<WeakItem>(&a)) {
        auto* weakB = std::get_if<WeakItem>(&b);
        auto strongA = weakA->get();
        return weakB && strongA && strongA == weakB->get();
    }

    auto* valueB = std::get_if<UnboxedPropertyValue>(&b);
    return valueB && std::get<UnboxedPropertyValue>(a) == *valueB;
}

// Whether the element is in an item element a repeater holds without having it
// realized, i.e. one sitting in its recycle pool.
bool IsInRecycledRepeaterItem(FrameworkElement element) {
    try {
        DependencyObject child = element;
        while (child) {
            auto parent = Media::VisualTreeHelper::GetParent(child);
            if (auto repeater = parent.try_as<muxc::ItemsRepeater>()) {
                if (repeater.GetElementIndex(child.as<UIElement>()) < 0) {
                    return true;
                }
            }

            child = std::move(parent);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }

    return false;
}

thread_local bool g_recycledItemCapturesRefreshQueued;
thread_local winrt::Windows::System::DispatcherQueueTimer
    g_recycledItemCapturesRefreshTimer{nullptr};
thread_local winrt::Windows::System::DispatcherQueueTimer::Tick_revoker
    g_recycledItemCapturesRefreshTimerTickRevoker;

// The captures of an element in a recycled repeater item are withdrawn, as if
// the item was removed: the recycle pool keeps the item in the tree, out of
// sight, and its captures would keep publishing the values they last saw. This
// runs once layout is done rather than on each clear and prepare, since a
// layout can clear an element and hand it straight back within a pass, and
// flipping the captures there would restyle their consumers on every pass.
void RefreshRecycledItemCaptures() {
    g_recycledItemCapturesRefreshQueued = false;

    // Propagating runs arbitrary XAML work, which can re-enter and reap.
    StyleVariableStatePin statePin;

    for (const auto& entry : g_styleVariableState) {
        auto& state = *entry;
        std::vector<ElementId> owners(state.withdrawnCaptureOwners.begin(),
                                      state.withdrawnCaptureOwners.end());
        for (const auto& [varName, captures] : state.variables) {
            for (const auto& capture : captures) {
                owners.push_back(capture.elementId);
            }
        }

        std::sort(owners.begin(), owners.end());
        owners.erase(std::unique(owners.begin(), owners.end()), owners.end());

        std::vector<std::wstring> changedVarNames;
        for (ElementId owner : owners) {
            auto it = g_elementsCustomizationState.find(owner);
            if (it == g_elementsCustomizationState.end()) {
                continue;
            }

            auto& elementState = it->second;
            auto element = elementState.element;

            bool withdrawn = state.withdrawnCaptureOwners.contains(owner);
            if (IsInRecycledRepeaterItem(element) == withdrawn) {
                continue;
            }

            std::vector<std::wstring> varNames;
            if (withdrawn) {
                Wh_Log(L"Republishing captures of %llu",
                       static_cast<uint64_t>(owner));
                varNames = RepublishCapturesForElement(&state, owner, element,
                                                       elementState);
                state.withdrawnCaptureOwners.erase(owner);
            } else {
                Wh_Log(L"Withdrawing captures of %llu",
                       static_cast<uint64_t>(owner));
                varNames =
                    WithdrawCapturesForElement(&state, owner, elementState);
                state.withdrawnCaptureOwners.insert(owner);
            }

            changedVarNames.insert(changedVarNames.end(), varNames.begin(),
                                   varNames.end());
        }

        std::sort(changedVarNames.begin(), changedVarNames.end());
        changedVarNames.erase(
            std::unique(changedVarNames.begin(), changedVarNames.end()),
            changedVarNames.end());

        for (const auto& varName : changedVarNames) {
            PropagateStyleVariableChange(&state, varName, std::nullopt);
        }
    }
}

// Armed from inside a layout pass, and the timer carries the refresh out of it.
void QueueRecycledItemCapturesRefresh() {
    if (g_recycledItemCapturesRefreshQueued) {
        return;
    }

    if (std::none_of(g_styleVariableState.begin(), g_styleVariableState.end(),
                     [](const std::shared_ptr<StyleVariableState>& state) {
                         return !state->variables.empty() ||
                                !state->withdrawnCaptureOwners.empty();
                     })) {
        return;
    }

    try {
        if (!g_recycledItemCapturesRefreshTimer) {
            auto dispatcherQueue =
                winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!dispatcherQueue) {
                Wh_Log(L"No dispatcher queue, recycled item captures stay");
                return;
            }

            g_recycledItemCapturesRefreshTimer = dispatcherQueue.CreateTimer();
            g_recycledItemCapturesRefreshTimer.IsRepeating(false);
            g_recycledItemCapturesRefreshTimer.Interval(
                std::chrono::milliseconds{1});
            g_recycledItemCapturesRefreshTimerTickRevoker =
                g_recycledItemCapturesRefreshTimer.Tick(
                    winrt::auto_revoke,
                    [](winrt::Windows::System::DispatcherQueueTimer const&,
                       winrt::Windows::Foundation::IInspectable const&) {
                        RefreshRecycledItemCaptures();
                    });
        }

        g_recycledItemCapturesRefreshTimer.Start();
        g_recycledItemCapturesRefreshQueued = true;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

void StopRecycledItemCapturesRefresh() {
    if (g_recycledItemCapturesRefreshTimer) {
        try {
            g_recycledItemCapturesRefreshTimer.Stop();
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    g_recycledItemCapturesRefreshTimerTickRevoker.revoke();
    g_recycledItemCapturesRefreshTimer = nullptr;
    g_recycledItemCapturesRefreshQueued = false;
}

// A virtualizing container recycles its item elements instead of destroying
// them: the recycle pool keeps the element parented, out of sight, so XAML
// diagnostics reports no Remove/Add mutation and the styles matched for the
// previous item would stay on the element once it's reused for another one.
// Treat a cleared element as removed and a prepared one as newly added.
void HandleVirtualizingRepeater(ElementId elementId, FrameworkElement element) {
    auto repeater = element.try_as<muxc::ItemsRepeater>();
    if (!repeater || g_virtualizingRepeaters.contains(elementId)) {
        return;
    }

    Wh_Log(L"Tracking recycling of %s", winrt::get_class_name(element).c_str());

    auto& state = g_virtualizingRepeaters[elementId];

    state.elementClearingRevoker = repeater.ElementClearing(
        winrt::auto_revoke,
        [](muxc::ItemsRepeater const&,
           muxc::ItemsRepeaterElementClearingEventArgs const& args) {
            // Ahead of the early returns: the item's descendants can hold
            // captures even when the item itself has no id.
            QueueRecycledItemCapturesRefresh();

            auto element = args.Element().try_as<FrameworkElement>();
            if (!element) {
                return;
            }

            auto elementId = ElementIdFromElement(element);
            if (elementId == ElementId::None) {
                return;
            }

            Wh_Log(L"Element cleared: %llu", static_cast<uint64_t>(elementId));

            // Nothing is restored here. Whether the styles still apply depends
            // on the item the element is handed back for, which only the
            // matching ElementPrepared knows, and until then they sit on an
            // element the recycle pool keeps out of sight.
            g_recycledElements.insert(elementId);
        });

    state.elementPreparedRevoker = repeater.ElementPrepared(
        winrt::auto_revoke,
        [](muxc::ItemsRepeater const& sender,
           muxc::ItemsRepeaterElementPreparedEventArgs const& args) {
            QueueRecycledItemCapturesRefresh();

            auto element = args.Element().try_as<FrameworkElement>();
            if (!element) {
                return;
            }

            auto elementId = ElementIdFromElement(element);
            if (elementId == ElementId::None) {
                return;
            }

            auto item = RepeaterItemAt(sender, args.Index());

            // Held across the walk below, so that an item which no weak
            // reference can get back, such as one a source wraps anew on every
            // read, is never recorded: such an entry could match nothing.
            wf::IInspectable strongItem;
            if (item) {
                if (auto* weakItem =
                        std::get_if<winrt::weak_ref<wf::IInspectable>>(
                            &*item)) {
                    strongItem = weakItem->get();
                    if (!strongItem) {
                        item.reset();
                    }
                }
            }

            if (!g_recycledElements.erase(elementId)) {
                // Freshly created, so the styles its Add mutation applied are
                // the ones for this item, and only the item is recorded.
                if (item) {
                    g_elementMatchedItems[elementId] = std::move(*item);
                }
                return;
            }

            if (item) {
                auto it = g_elementMatchedItems.find(elementId);
                if (it != g_elementMatchedItems.end() &&
                    SameRepeaterItem(it->second, *item)) {
                    Wh_Log(L"Element reused for the same item: %llu",
                           static_cast<uint64_t>(elementId));
                    return;
                }
            }

            Wh_Log(L"Element reused: %llu", static_cast<uint64_t>(elementId));

            ReapplyCustomizationsForSubtree(element);

            // After the walk, which erases the entry as part of the teardown.
            if (item) {
                g_elementMatchedItems[elementId] = std::move(*item);
            }
        });
}

// An element can be in a recycle pool with no clear ever seen for it, as when
// the diagnostics attach to a live tree, and its next prepare is a reuse all
// the same. A freshly created element isn't taken for one: a repeater gives it
// its index ahead of adding it.
void MarkIfInRecyclePool(ElementId elementId, FrameworkElement element) {
    try {
        auto repeater = Media::VisualTreeHelper::GetParent(element)
                            .try_as<muxc::ItemsRepeater>();
        if (repeater && repeater.GetElementIndex(element) < 0) {
            g_recycledElements.insert(elementId);
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

void MergeResourceVariables();
void EnsureResourceVariablesMerged();

void ApplyCustomizations(ElementId elementId,
                         FrameworkElement element,
                         PCWSTR fallbackClassName) {
    prism::observe(elementId,element);
    // The app's resources can be reset during initialization, even after the
    // first element is added, so the resource variables are merged on the
    // first element add and verified on subsequent ones.
    if (!g_resourceVariablesThemeDict) {
        MergeResourceVariables();
    } else if (!g_resourceVariables.empty()) {
        EnsureResourceVariablesMerged();
    }

    // Handle click-through before the no-customizations early return below,
    // since it must run for the taskbar elements even with no styles
    // configured.
    if (g_settings.clickThroughTaskbar) {
        HandleClickThroughElement(element);
    }

    // Before the early return below: a repeater rarely has styles of its own,
    // but its item elements do, and one that matches nothing for its current
    // item can match for the next.
    HandleVirtualizingRepeater(elementId, element);
    MarkIfInRecyclePool(elementId, element);

    // Everything below holds `state` across calls that run arbitrary XAML work
    // and can re-enter, so keep the entry from being reaped underneath it.
    StyleVariableStatePin statePin;

    auto* state = GetStyleVariableState(element);
    if (!state) {
        Wh_Log(L"No XamlRoot for %s, skipping",
               winrt::get_class_name(element).c_str());
        return;
    }

    auto resolved = FindElementPropertyOverrides(element, fallbackClassName);
    if (resolved.overridesPerVSG.empty() && resolved.captures.empty()) {
        return;
    }

    Wh_Log(L"Applying styles to %s", winrt::get_class_name(element).c_str());

    EnsureElementHeld(element);

    auto& elementCustomizationState = g_elementsCustomizationState[elementId];

    for (const auto& [visualStateGroup, stateIter] :
         elementCustomizationState.perVisualStateGroup) {
        RestoreCustomizationsForVisualStateGroup(
            state, elementId, element, visualStateGroup, *stateIter);
    }

    elementCustomizationState.element = element;
    elementCustomizationState.styleVariableState = state->shared_from_this();
    elementCustomizationState.perVisualStateGroup.clear();

    // Elements that neither capture nor consume a variable pay nothing. The
    // rest get their spine now that the element has been matched; if it isn't
    // attached yet the spine stops at a placeholder root, which
    // EnsureElementTreeNode rebuilds on first use once the element is actually
    // in the tree. Cleared unconditionally so a re-apply that drops all
    // variable use cannot leave a stale node behind.
    elementCustomizationState.treeNode = nullptr;
    if (!resolved.captures.empty() || resolved.hasDynamicValues) {
        elementCustomizationState.treeNode =
            GetOrCreateElementTreeNode(element);
    }

    // Wire up captures first so any variables they define are visible to
    // dynamic value-rules applied below. Note: SetUpCapturesForElement does not
    // need this element's fallbackClassName -- propagation routes through each
    // consumer's own stored fallback.
    SetUpCapturesForElement(state, elementId, element, resolved.captures,
                            &elementCustomizationState);

    // The element may be in an item already sitting in a recycle pool, which
    // no clear will be reported for.
    if (!resolved.captures.empty()) {
        QueueRecycledItemCapturesRefresh();
    }

    for (auto& [visualStateGroup, overridesForVisualStateGroup] :
         resolved.overridesPerVSG) {
        auto elementCustomizationStateForVisualStateGroup =
            std::make_shared<ElementCustomizationStateForVisualStateGroup>();
        elementCustomizationState.perVisualStateGroup.push_back(
            {visualStateGroup, elementCustomizationStateForVisualStateGroup});

        ApplyCustomizationsForVisualStateGroup(
            state, elementId, element, visualStateGroup, fallbackClassName,
            std::move(overridesForVisualStateGroup),
            elementCustomizationStateForVisualStateGroup);
    }
}

// The diagnostics create a runtime object which holds every element they
// report, and drop it only once the element is reported as removed. Removals
// are reported for elements taken out of their parent, which is how a taskbar
// button or a recycled list item is released, but a tree which is discarded
// whole, Task View for example, is never taken apart that way: dropping its
// root would destroy it. Holding every element is what stops that destruction,
// so nothing is ever removed and nothing is ever reported. Elements which don't
// need to be held are handed back from here so the teardown can happen.
//
// Reporting an element recreates the runtime object of its parent, which is why
// each report queues the parent as well, and why the queue is drained only once
// the burst of reports has stopped: releasing mid-burst would just be undone by
// the next child of whatever was released.
thread_local std::vector<InstanceHandle> g_pendingDiagnosticsRelease;
thread_local ULONGLONG g_lastDiagnosticsReleaseQueueTick;
thread_local bool g_diagnosticsReleaseDrainQueued;
thread_local winrt::Windows::System::DispatcherQueueTimer
    g_diagnosticsReleaseDrainTimer{nullptr};
thread_local winrt::Windows::System::DispatcherQueueTimer::Tick_revoker
    g_diagnosticsReleaseDrainTimerTickRevoker;

// Long enough to sit out a tree being built.
constexpr ULONGLONG kDiagnosticsReleaseDelay = 200;

// Releasing an element the mod holds state for would strand that state, since
// no removal is reported for a handle whose runtime object is gone. Such an
// element stays held, and its own removal releases it.
//
// Which leaves a styled element of a tree discarded whole held for good, and
// with it everything below it, since a parent holds its children. Rules that
// match the taskbar match almost nothing of such a tree, so what this retains
// is small, but a rule written against a bare type would retain much more.
//
// Virtualization bookkeeping doesn't count, being weak and torn down once the
// element is gone. A repeater has to be let go of in any case: it holds its
// items source, and the taskbar only rebuilds a group's thumbnails, the one way
// tab changes reach them, once nothing holds the previous list.
bool ElementHasState(ElementId elementId) {
    if (elementId == ElementId::None) {
        return false;
    }

    if (g_elementsCustomizationState.contains(elementId)) {
        return true;
    }

    for (const auto& state : g_styleVariableState) {
        if (state->elementRefs.contains(elementId)) {
            return true;
        }
    }

    for (const auto& propagation : g_pendingStyleVariablePropagations) {
        if (propagation.changedOwner == elementId) {
            return true;
        }
    }

    return false;
}

void FlushDiagnosticsReleases() {
    auto pending = std::move(g_pendingDiagnosticsRelease);
    g_pendingDiagnosticsRelease.clear();

    auto visualTreeWatcher = GetVisualTreeWatcher();
    if (!visualTreeWatcher) {
        return;
    }

    // A handle is queued once per report naming it, so a parent appears once
    // per child, and each repeat would pay for another ElementHasState scan.
    std::sort(pending.begin(), pending.end());
    pending.erase(std::unique(pending.begin(), pending.end()), pending.end());

    for (InstanceHandle handle : pending) {
        if (ElementHasState(FindElementId(handle))) {
            continue;
        }

        // The diagnostics' reference first, so that an element left with no
        // other is destroyed by dropping the entry's, and is seen to be gone.
        visualTreeWatcher->ReleaseDiagnosticsReference(handle);
        ReleaseElementIdEntry(handle);
    }

    // Here rather than anywhere else on the report path: the releases above are
    // what let elements be destroyed unreported, and this runs from the
    // dispatcher, so the teardown of what they were keyed by is outside the
    // walk the reports came from.
    ReapDeadElementIdsIfNeeded();

    // After the teardown above, which can leave entries unreferenced.
    ReapStyleVariableStates();
}

void DrainDiagnosticsReleases();

// Reports arrive from inside XAML's own Enter and Leave walks, and a release
// there re-enters the diagnostics while the tree is being mutated: dropping the
// last reference to an element the walk is still visiting destroys it mid-walk.
// The drain is therefore armed on the thread's dispatcher, which runs it once
// the walk has finished.
//
// It waits on a one-shot timer, which the thread teardown can stop, rather than
// on a dispatcher item, which it cannot: the module is freed once the mod is
// uninitialized, and an item still on the dispatcher would call into it.
void ArmDiagnosticsReleaseDrain(ULONGLONG delay) {
    try {
        if (!g_diagnosticsReleaseDrainTimer) {
            auto dispatcherQueue =
                winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
            if (!dispatcherQueue) {
                // Releasing from here is the one thing that isn't safe, so the
                // elements stay held instead.
                Wh_Log(L"No dispatcher queue, elements will be held");
                return;
            }

            g_diagnosticsReleaseDrainTimer = dispatcherQueue.CreateTimer();
            g_diagnosticsReleaseDrainTimer.IsRepeating(false);
            g_diagnosticsReleaseDrainTimerTickRevoker =
                g_diagnosticsReleaseDrainTimer.Tick(
                    winrt::auto_revoke,
                    [](winrt::Windows::System::DispatcherQueueTimer const&,
                       winrt::Windows::Foundation::IInspectable const&) {
                        DrainDiagnosticsReleases();
                    });
        }

        g_diagnosticsReleaseDrainTimer.Interval(
            std::chrono::milliseconds{delay});
        g_diagnosticsReleaseDrainTimer.Start();
        g_diagnosticsReleaseDrainQueued = true;
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

void DrainDiagnosticsReleases() {
    g_diagnosticsReleaseDrainQueued = false;

    ULONGLONG elapsed = GetTickCount64() - g_lastDiagnosticsReleaseQueueTick;
    if (elapsed < kDiagnosticsReleaseDelay) {
        ArmDiagnosticsReleaseDrain(kDiagnosticsReleaseDelay - elapsed);
        return;
    }

    FlushDiagnosticsReleases();
}

void QueueDiagnosticsRelease(InstanceHandle handle) {
    if (!handle) {
        return;
    }

    g_pendingDiagnosticsRelease.push_back(handle);
    g_lastDiagnosticsReleaseQueueTick = GetTickCount64();

    if (!g_diagnosticsReleaseDrainQueued) {
        ArmDiagnosticsReleaseDrain(kDiagnosticsReleaseDelay);
    }
}

void StopDiagnosticsReleases() {
    ResetThreadLocal(g_pendingDiagnosticsRelease);

    if (g_diagnosticsReleaseDrainTimer) {
        try {
            g_diagnosticsReleaseDrainTimer.Stop();
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }

    g_diagnosticsReleaseDrainTimerTickRevoker.revoke();
    g_diagnosticsReleaseDrainTimer = nullptr;
    g_diagnosticsReleaseDrainQueued = false;
}

void CleanupCustomizations(ElementId elementId) {
    prism::forget(elementId);
    // Unconditional: a repeater, or an item element which matched no rule, has
    // no customization state but can still have virtualization bookkeeping.
    g_virtualizingRepeaters.erase(elementId);
    g_recycledElements.erase(elementId);
    g_elementMatchedItems.erase(elementId);

    auto it = g_elementsCustomizationState.find(elementId);
    if (it == g_elementsCustomizationState.end()) {
        return;
    }

    // A reference rather than the iterator: restoring a style below runs
    // arbitrary XAML work that can re-enter ApplyCustomizations and rehash
    // g_elementsCustomizationState, which invalidates iterators but not
    // references to the mapped values. A re-entrant cleanup or re-apply of this
    // same elementId would invalidate both the reference and the loop below,
    // but the re-entrancy is for other elements, not the one being torn down
    // here.
    auto& elementCustomizationState = it->second;

    // Likewise keeps `state` from being reaped once the erase below lets go of
    // it.
    StyleVariableStatePin statePin;

    auto element = elementCustomizationState.element;
    auto* state = elementCustomizationState.styleVariableState.get();

    RestoreCapturesForElement(element, elementCustomizationState);

    // After RestoreCapturesForElement so the just-unregistered capture
    // callbacks can't re-seed a variable mid-teardown.
    auto removedVarNames =
        WithdrawCapturesForElement(state, elementId, elementCustomizationState);
    state->withdrawnCaptureOwners.erase(elementId);

    for (const auto& [visualStateGroup, stateIter] :
         elementCustomizationState.perVisualStateGroup) {
        RestoreCustomizationsForVisualStateGroup(
            state, elementId, element, visualStateGroup, *stateIter);
    }

    // By elementId, not by `it`: a re-entrant apply above may have rehashed the
    // map since the lookup.
    g_elementsCustomizationState.erase(elementId);

    ReapElementTreeNodesIfNeeded();

    // Deferred until this element is out of g_elementsCustomizationState, both
    // so it can't be scored as a winning capture while being torn down and so
    // the loops above don't walk state that re-entrant style applies could
    // invalidate. Every removal propagates, not just the one that left a name
    // undefined: dropping one of several captures still changes which one wins
    // for the consumers that were closest to it.
    for (const auto& varName : removedVarNames) {
        PropagateStyleVariableChange(state, varName, std::nullopt);
    }
}

using StyleConstant = std::pair<std::wstring, std::wstring>;
using StyleConstants = std::vector<StyleConstant>;

std::wstring ApplyStyleConstants(std::wstring_view style,
                                 const StyleConstants& styleConstants) {
    std::wstring result;

    size_t lastPos = 0;
    size_t findPos;

    while ((findPos = style.find('$', lastPos)) != style.npos) {
        result.append(style, lastPos, findPos - lastPos);

        const StyleConstant* constant = nullptr;
        for (const auto& s : styleConstants) {
            if (s.first == style.substr(findPos + 1, s.first.size())) {
                constant = &s;
                break;
            }
        }

        if (constant) {
            result += constant->second;
            lastPos = findPos + 1 + constant->first.size();
        } else {
            result += '$';
            lastPos = findPos + 1;
        }
    }

    // Care for the rest after last occurrence.
    result += style.substr(lastPos);

    return result;
}

std::optional<StyleConstant> ParseStyleConstant(
    std::wstring_view constant,
    const StyleConstants& styleConstants) {
    // Skip if commented.
    if (constant.starts_with(L"//")) {
        return std::nullopt;
    }

    auto eqPos = constant.find(L'=');
    if (eqPos == constant.npos) {
        Wh_Log(L"Skipping entry with no '=': %.*s",
               static_cast<int>(constant.length()), constant.data());
        return std::nullopt;
    }

    auto key = TrimStringView(constant.substr(0, eqPos));
    auto valueRaw = TrimStringView(constant.substr(eqPos + 1));
    auto value = ApplyStyleConstants(valueRaw, styleConstants);

    return StyleConstant{std::wstring(key), std::move(value)};
}

StyleConstants LoadStyleConstants(
    const std::vector<PCWSTR>& themeStyleConstants) {
    StyleConstants result;

    auto addToResult = [&result](StyleConstant sc) {
        // Keep sorted by name length to replace long names first. Reverse the
        // order to allow overriding definitions with the same name.
        auto insertIndex = std::lower_bound(
            result.begin(), result.end(), sc,
            [](const StyleConstant& a, const StyleConstant& b) {
                return a.first.size() > b.first.size();
            });

        result.insert(insertIndex, std::move(sc));
    };

    for (const auto themeStyleConstant : themeStyleConstants) {
        if (auto parsed = ParseStyleConstant(themeStyleConstant, result)) {
            addToResult(std::move(*parsed));
        }
    }

    for (int i = 0;; i++) {
        string_setting_unique_ptr constantSetting(
            Wh_GetStringSetting(L"styleConstants[%d]", i));
        if (!*constantSetting.get()) {
            break;
        }

        if (auto parsed = ParseStyleConstant(constantSetting.get(), result)) {
            addToResult(std::move(*parsed));
        }
    }

    return result;
}

ElementMatcher ElementMatcherFromString(std::wstring_view str) {
    ElementMatcher result;
    PropertyValuesUnresolved propertyValuesUnresolved;

    auto trimmed = TrimStringView(str);
    if (trimmed == L"*") {
        result.kind = ElementMatcher::Kind::Wildcard;
        return result;
    }
    if (trimmed == L":root") {
        result.kind = ElementMatcher::Kind::Root;
        return result;
    }

    auto i = str.find_first_of(L"#@[");
    result.type = TrimStringView(str.substr(0, i));
    if (result.type.empty()) {
        throw std::runtime_error("Bad target syntax, empty type");
    }

    while (i != str.npos) {
        auto iNext = str.find_first_of(L"#@[", i + 1);
        auto nextPart =
            str.substr(i + 1, iNext == str.npos ? str.npos : iNext - (i + 1));

        switch (str[i]) {
            case L'#':
                if (!result.name.empty()) {
                    throw std::runtime_error(
                        "Bad target syntax, more than one name");
                }

                result.name = TrimStringView(nextPart);
                if (result.name.empty()) {
                    throw std::runtime_error("Bad target syntax, empty name");
                }
                break;

            case L'@':
                if (result.visualStateGroupName) {
                    throw std::runtime_error(
                        "Bad target syntax, more than one visual state group");
                }

                result.visualStateGroupName = TrimStringView(nextPart);
                break;

            case L'[': {
                auto rule = TrimStringView(nextPart);
                if (rule.length() == 0 || rule.back() != L']') {
                    throw std::runtime_error("Bad target syntax, missing ']'");
                }

                rule = TrimStringView(rule.substr(0, rule.length() - 1));
                if (rule.length() == 0) {
                    throw std::runtime_error(
                        "Bad target syntax, empty property");
                }

                if (rule.find_first_not_of(L"0123456789") == rule.npos) {
                    result.oneBasedIndex = std::stoi(std::wstring(rule));
                    break;
                }

                auto ruleEqPos = rule.find(L'=');
                if (ruleEqPos == rule.npos) {
                    throw std::runtime_error(
                        "Bad target syntax, missing '=' in property");
                }

                auto ruleKey = TrimStringView(rule.substr(0, ruleEqPos));
                auto ruleVal = TrimStringView(rule.substr(ruleEqPos + 1));

                if (ruleKey.length() == 0) {
                    throw std::runtime_error(
                        "Bad target syntax, empty property name");
                }

                propertyValuesUnresolved.push_back(
                    {std::wstring(ruleKey), std::wstring(ruleVal)});
                break;
            }

            default:
                throw std::runtime_error("Bad target syntax");
        }

        i = iNext;
    }

    result.propertyValues = std::move(propertyValuesUnresolved);

    return result;
}

// Parses a single `controlStyles[*].styles[*]` entry into either a ValueRule
// (`Property[@VisualState][:]=value`) or a CaptureRule (`Property=>VarName`).
// Throws std::runtime_error on malformed input or disallowed combinations such
// as `:=>` or `@VisualState=>`.
std::variant<ValueRule, CaptureRule> ParseRule(std::wstring_view str) {
    auto eqPos = str.find(L'=');
    if (eqPos == str.npos) {
        throw std::runtime_error("Bad style syntax, '=' is missing");
    }

    auto name = str.substr(0, eqPos);
    auto value = str.substr(eqPos + 1);

    if (!value.empty() && value.front() == L'>') {
        // Capture rule: `Property=>VarName`. The right-hand side (after the
        // leading `>` marker) is the name of a mod-global style variable into
        // which the property's current value is captured.
        value = value.substr(1);

        if (!name.empty() && name.back() == L':') {
            throw std::runtime_error(
                "Bad style syntax, ':=>' is not valid (':=' XAML value "
                "cannot be combined with '=>' capture)");
        }

        if (name.find(L'@') != name.npos) {
            throw std::runtime_error(
                "Bad style syntax, '@VisualState' not allowed on a capture "
                "rule");
        }

        auto trimmedPropertyName = TrimStringView(name);
        if (trimmedPropertyName.empty()) {
            throw std::runtime_error("Bad style syntax, empty name");
        }

        auto trimmedVarName = TrimStringView(value);
        if (trimmedVarName.empty()) {
            throw std::runtime_error(
                "Bad style syntax, empty capture variable name");
        }
        if (!IsValidStyleVariableIdentifier(trimmedVarName)) {
            throw std::runtime_error(
                "Bad style syntax, invalid capture variable name");
        }

        return CaptureRule{std::wstring(trimmedPropertyName),
                           std::wstring(trimmedVarName)};
    }

    ValueRule result;
    result.value = TrimStringView(value);

    if (!name.empty() && name.back() == L':') {
        result.isXamlValue = true;
        name = name.substr(0, name.size() - 1);
    }

    auto atPos = name.find(L'@');
    if (atPos != name.npos) {
        result.visualState = TrimStringView(name.substr(atPos + 1));
        name = name.substr(0, atPos);
    }

    result.propertyName = TrimStringView(name);
    if (result.propertyName.empty()) {
        throw std::runtime_error("Bad style syntax, empty name");
    }

    return result;
}

std::wstring AdjustTypeName(std::wstring_view type) {
    if (type.find_first_of(L".:") == type.npos) {
        if (type == L"Rectangle") {
            return L"Windows.UI.Xaml.Shapes.Rectangle";
        }

        return L"Windows.UI.Xaml.Controls." + std::wstring{type};
    }

    static const std::vector<std::pair<std::wstring_view, std::wstring_view>>
        adjustments = {
            {L"taskbar:", L"Taskbar."},
            {L"systemtray:", L"SystemTray."},
            {L"udk:", L"WindowsUdk.UI.Shell."},
            {L"muxc:", L"Microsoft.UI.Xaml.Controls."},
    };

    for (const auto& adjustment : adjustments) {
        if (type.starts_with(adjustment.first)) {
            auto result = std::wstring{adjustment.second};
            result += type.substr(adjustment.first.size());
            return result;
        }
    }

    return std::wstring{type};
}

// Splits a target string on the commas which separate targets, ignoring commas
// which are part of a `[Property=Value]` clause.
std::vector<std::wstring_view> SplitTargetString(std::wstring_view target) {
    std::vector<std::wstring_view> result;

    size_t partBegin = 0;
    bool inProperty = false;
    for (size_t i = 0; i < target.size(); i++) {
        switch (target[i]) {
            case L'[':
                inProperty = true;
                break;

            case L']':
                inProperty = false;
                break;

            case L',':
                if (!inProperty) {
                    result.push_back(target.substr(partBegin, i - partBegin));
                    partBegin = i + 1;
                }
                break;
        }
    }

    result.push_back(target.substr(partBegin));

    return result;
}

void AddElementCustomizationRulesForSingleTarget(
    std::wstring_view target,
    const std::vector<std::wstring>& styles) {
    ElementCustomizationRules elementCustomizationRules;

    auto targetParts = SplitStringView(target, L" > ");

    bool first = true;
    bool hasVisualStateGroup = false;
    for (auto i = targetParts.rbegin(); i != targetParts.rend(); ++i) {
        const auto& targetPart = *i;
        const bool isLeftmost = (i + 1 == targetParts.rend());

        auto matcher = ElementMatcherFromString(targetPart);

        const auto& prevParents =
            elementCustomizationRules.parentElementMatchers;
        const bool prevIsWildcard =
            !prevParents.empty() &&
            prevParents.back().kind == ElementMatcher::Kind::Wildcard;

        switch (matcher.kind) {
            case ElementMatcher::Kind::Element:
                matcher.type = AdjustTypeName(matcher.type);
                break;

            case ElementMatcher::Kind::Wildcard:
                if (first) {
                    throw std::runtime_error(
                        "Bad target syntax, '*' can't be the matched element");
                }
                if (isLeftmost) {
                    throw std::runtime_error(
                        "Bad target syntax, '*' can't be the leftmost target "
                        "part");
                }
                if (prevIsWildcard) {
                    throw std::runtime_error(
                        "Bad target syntax, '*' can't be adjacent to another "
                        "'*'");
                }
                break;

            case ElementMatcher::Kind::Root:
                if (first) {
                    throw std::runtime_error(
                        "Bad target syntax, ':root' can't be the matched "
                        "element");
                }
                if (!isLeftmost) {
                    throw std::runtime_error(
                        "Bad target syntax, ':root' must be the leftmost "
                        "target part");
                }
                if (prevIsWildcard) {
                    throw std::runtime_error(
                        "Bad target syntax, ':root' must be followed by a "
                        "non-wildcard target part");
                }
                break;
        }

        if (matcher.visualStateGroupName) {
            if (hasVisualStateGroup) {
                throw std::runtime_error(
                    "Element type can't have more than one visual state group");
            }

            hasVisualStateGroup = true;
        }

        if (first) {
            UnresolvedRules unresolvedRules;
            for (const auto& style : styles) {
                auto parsed = ParseRule(style);
                if (auto* valueRule = std::get_if<ValueRule>(&parsed)) {
                    unresolvedRules.valueRules.push_back(std::move(*valueRule));
                } else {
                    unresolvedRules.captureRules.push_back(
                        std::move(std::get<CaptureRule>(parsed)));
                }
            }

            elementCustomizationRules.elementMatcher = std::move(matcher);
            elementCustomizationRules.propertyOverrides =
                std::move(unresolvedRules);
        } else {
            elementCustomizationRules.parentElementMatchers.push_back(
                std::move(matcher));
        }

        first = false;
    }

    g_elementsCustomizationRules.push_back(
        std::move(elementCustomizationRules));
}

void AddElementCustomizationRules(std::wstring_view target,
                                  const std::vector<std::wstring>& styles) {
    auto targets = SplitTargetString(target);

    for (const auto& singleTarget : targets) {
        try {
            AddElementCustomizationRulesForSingleTarget(singleTarget, styles);
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X for target %.*s", ex.code(),
                   static_cast<int>(singleTarget.length()),
                   singleTarget.data());
        } catch (std::exception const& ex) {
            Wh_Log(L"Error for target %.*s: %S",
                   static_cast<int>(singleTarget.length()), singleTarget.data(),
                   ex.what());
        }
    }
}

bool ProcessSingleTargetStylesFromSettings(
    int index,
    const StyleConstants& styleConstants) {
    string_setting_unique_ptr targetStringSetting(
        Wh_GetStringSetting(L"controlStyles[%d].target", index));
    if (!*targetStringSetting.get()) {
        return false;
    }

    // Skip if commented.
    if (targetStringSetting[0] == L'/' && targetStringSetting[1] == L'/') {
        return true;
    }

    Wh_Log(L"Processing styles for %s", targetStringSetting.get());

    std::vector<std::wstring> styles;

    for (int styleIndex = 0;; styleIndex++) {
        string_setting_unique_ptr styleSetting(Wh_GetStringSetting(
            L"controlStyles[%d].styles[%d]", index, styleIndex));
        if (!*styleSetting.get()) {
            break;
        }

        // Skip if commented.
        if (styleSetting[0] == L'/' && styleSetting[1] == L'/') {
            continue;
        }

        styles.push_back(
            ApplyStyleConstants(styleSetting.get(), styleConstants));
    }

    if (styles.size() > 0) {
        AddElementCustomizationRules(targetStringSetting.get(), styles);
    }

    return true;
}

std::optional<ResourceVariableEntry> ParseResourceVariable(
    std::wstring_view entry,
    const StyleConstants& styleConstants) {
    // Skip if commented.
    if (entry.starts_with(L"//")) {
        return std::nullopt;
    }

    // Find the first '=' to split key and value.
    auto eqPos = entry.find(L'=');
    if (eqPos == entry.npos) {
        Wh_Log(L"Skipping entry with no '=': %.*s",
               static_cast<int>(entry.length()), entry.data());
        return std::nullopt;
    }

    auto keyPart = TrimStringView(entry.substr(0, eqPos));
    auto valueRaw = TrimStringView(entry.substr(eqPos + 1));
    auto value = ApplyStyleConstants(valueRaw, styleConstants);

    constexpr std::wstring_view kThemeResourcePrefix = L"{ThemeResource ";

    ResourceVariableType type = ResourceVariableType::String;
    if (keyPart.size() > 0 && keyPart.back() == L':') {
        type = ResourceVariableType::Xaml;
        keyPart = keyPart.substr(0, keyPart.size() - 1);
        keyPart = TrimStringView(keyPart);
    } else if (value.starts_with(kThemeResourcePrefix) &&
               value.ends_with(L"}")) {
        type = ResourceVariableType::ThemeResourceReference;
        value = TrimStringView(
            value.substr(kThemeResourcePrefix.size(),
                         value.size() - kThemeResourcePrefix.size() - 1));
    }

    ResourceVariableTheme theme = ResourceVariableTheme::None;
    std::wstring key;

    // Check for @theme suffix in key part.
    auto atPos = keyPart.find(L'@');
    if (atPos != keyPart.npos) {
        key = TrimStringView(keyPart.substr(0, atPos));
        auto themePart = TrimStringView(keyPart.substr(atPos + 1));
        if (themePart == L"Dark") {
            theme = ResourceVariableTheme::Dark;
        } else if (themePart == L"Light") {
            theme = ResourceVariableTheme::Light;
        } else {
            Wh_Log(L"Unknown theme '%.*s', expected 'Dark' or 'Light'",
                   static_cast<int>(themePart.size()), themePart.data());
            return std::nullopt;
        }
    } else {
        key = std::wstring(keyPart);
    }

    return ResourceVariableEntry{std::move(key), std::move(value), theme, type};
}

winrt::Windows::Foundation::IInspectable ParseXamlValue(
    std::wstring_view xamlValue) {
    std::wstring xaml;
    xaml += L"        <Setter Property=\"Tag\">\n";
    xaml += L"            <Setter.Value>\n";
    xaml += xamlValue;
    xaml += L"\n";
    xaml += L"            </Setter.Value>\n";
    xaml += L"        </Setter>\n";

    auto style = GetStyleFromXamlSetters(L"FrameworkElement", xaml);
    return style.Setters().GetAt(0).as<Setter>().Value();
}

bool ProcessResourceVariable(ResourceDictionary resources,
                             ResourceDictionary darkDict,
                             ResourceDictionary lightDict,
                             const ResourceVariableEntry& entry) {
    auto boxedKey = winrt::box_value(entry.key);

    if (entry.theme != ResourceVariableTheme::None) {
        ResourceDictionary& targetDict =
            entry.theme == ResourceVariableTheme::Dark ? darkDict : lightDict;

        if (targetDict.HasKey(boxedKey)) {
            Wh_Log(
                L"Resource variable key '%s' already exists in theme '%s', "
                L"skipping",
                entry.key.c_str(),
                entry.theme == ResourceVariableTheme::Dark ? L"Dark"
                                                           : L"Light");
            return false;
        }

        winrt::Windows::Foundation::IInspectable value;
        switch (entry.type) {
            case ResourceVariableType::String:
                value = winrt::box_value(entry.value);
                break;
            case ResourceVariableType::Xaml:
                value =
                    entry.value.empty() ? nullptr : ParseXamlValue(entry.value);
                break;
            case ResourceVariableType::ThemeResourceReference:
                value = resources.Lookup(winrt::box_value(entry.value));
                break;
        }

        targetDict.Insert(boxedKey, value);

        return true;
    }

    // key= - convert using existing resource type.
    auto existingResource = resources.TryLookup(boxedKey);
    if (!existingResource) {
        Wh_Log(L"Resource variable key '%s' not found, skipping",
               entry.key.c_str());
        return false;
    }

    auto [it, inserted] =
        g_originalResourceValues.try_emplace(entry.key, existingResource);
    if (!inserted) {
        Wh_Log(L"Resource variable key '%s' already modified, skipping",
               entry.key.c_str());
        return false;
    }

    winrt::Windows::Foundation::IInspectable value;
    switch (entry.type) {
        case ResourceVariableType::String: {
            auto resourceClassName = winrt::get_class_name(existingResource);

            // Unwrap IReference<T> to get inner type name.
            if (resourceClassName.starts_with(
                    L"Windows.Foundation.IReference`1<") &&
                resourceClassName.ends_with(L'>')) {
                size_t prefixSize =
                    sizeof("Windows.Foundation.IReference`1<") - 1;
                resourceClassName =
                    winrt::hstring(resourceClassName.data() + prefixSize,
                                   resourceClassName.size() - prefixSize - 1);
            }

            value = Markup::XamlBindingHelper::ConvertValue(
                Interop::TypeName{resourceClassName},
                winrt::box_value(entry.value));
            break;
        }

        case ResourceVariableType::Xaml:
            value = entry.value.empty() ? nullptr : ParseXamlValue(entry.value);
            break;

        case ResourceVariableType::ThemeResourceReference:
            value = resources.Lookup(winrt::box_value(entry.value));
            break;
    }

    resources.Insert(boxedKey, value);

    return true;
}

void RefreshThemeResourceEntries() {
    if (g_resourceVariables.empty()) {
        return;
    }

    Wh_Log(L"Refreshing theme resource entries");

    auto resources = Application::Current().Resources();

    auto darkDict = g_resourceVariablesThemeDict.ThemeDictionaries()
                        .TryLookup(winrt::box_value(L"Dark"))
                        .try_as<ResourceDictionary>();
    auto lightDict = g_resourceVariablesThemeDict.ThemeDictionaries()
                         .TryLookup(winrt::box_value(L"Light"))
                         .try_as<ResourceDictionary>();

    for (const auto& entry : g_resourceVariables) {
        if (entry.type != ResourceVariableType::ThemeResourceReference) {
            continue;
        }

        try {
            auto boxedKey = winrt::box_value(entry.key);
            auto value = resources.Lookup(winrt::box_value(entry.value));

            if (entry.theme == ResourceVariableTheme::Dark && darkDict) {
                darkDict.Insert(boxedKey, value);
            } else if (entry.theme == ResourceVariableTheme::Light &&
                       lightDict) {
                lightDict.Insert(boxedKey, value);
            } else {
                resources.Insert(boxedKey, value);
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error refreshing '%s': %08X", entry.key.c_str(),
                   ex.code());
        }
    }
}

std::vector<ResourceVariableEntry> ProcessResourceVariablesFromSettings(
    const StyleConstants& styleConstants,
    const std::vector<PCWSTR>& themeResourceVariables) {
    std::vector<ResourceVariableEntry> resourceVariables;

    for (const auto& themeResourceVariable : themeResourceVariables) {
        Wh_Log(L"Processing theme resource variable %s", themeResourceVariable);

        auto parsed =
            ParseResourceVariable(themeResourceVariable, styleConstants);
        if (parsed) {
            resourceVariables.push_back(std::move(*parsed));
        }
    }

    for (int i = 0;; i++) {
        string_setting_unique_ptr setting(
            Wh_GetStringSetting(L"themeResourceVariables[%d]", i));
        if (!*setting.get()) {
            break;
        }

        Wh_Log(L"Processing resource variable %s", setting.get());

        auto parsed = ParseResourceVariable(setting.get(), styleConstants);
        if (parsed) {
            resourceVariables.push_back(std::move(*parsed));
        }
    }

    return resourceVariables;
}

void MergeResourceVariables() {
    auto resources = Application::Current().Resources();

    // Create theme dictionaries for @Dark/@Light resources.
    g_resourceVariablesThemeDict = ResourceDictionary();
    ResourceDictionary darkDict;
    ResourceDictionary lightDict;
    bool hasThemeResources = false;
    bool hasThemeResourceReferences = false;

    for (auto it = g_resourceVariables.rbegin();
         it != g_resourceVariables.rend(); ++it) {
        Wh_Log(L"Processing resource variable %s", it->key.c_str());

        try {
            if (ProcessResourceVariable(resources, darkDict, lightDict, *it)) {
                if (it->theme != ResourceVariableTheme::None) {
                    hasThemeResources = true;
                }

                if (it->type == ResourceVariableType::ThemeResourceReference) {
                    hasThemeResourceReferences = true;
                }
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        } catch (std::exception const& ex) {
            Wh_Log(L"Error: %S", ex.what());
        }
    }

    if (hasThemeResources) {
        g_resourceVariablesThemeDict.ThemeDictionaries().Insert(
            winrt::box_value(L"Dark"), darkDict);
        g_resourceVariablesThemeDict.ThemeDictionaries().Insert(
            winrt::box_value(L"Light"), lightDict);

        resources.MergedDictionaries().Append(g_resourceVariablesThemeDict);
    }

    g_resourceVariablesThemeDictMerged = hasThemeResources;
    g_resourceVariablesTargetResources = resources;

    // Register for color changes to refresh theme resource references.
    if (hasThemeResourceReferences && !g_colorValuesChangedToken) {
        g_uiSettings = winrt::Windows::UI::ViewManagement::UISettings();
        auto dispatcherQueue =
            winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
        g_colorValuesChangedToken =
            g_uiSettings.ColorValuesChanged([dispatcherQueue](auto&&, auto&&) {
                dispatcherQueue.TryEnqueue(RefreshThemeResourceEntries);
            });
    }
}

void EnsureResourceVariablesMerged() {
    try {
        auto resources = Application::Current().Resources();
        if (resources != g_resourceVariablesTargetResources) {
            Wh_Log(
                L"Application resources were replaced, merging resource "
                L"variables again");
            // The original values belong to the replaced resources.
            g_originalResourceValues.clear();
            MergeResourceVariables();
            return;
        }

        if (g_resourceVariablesThemeDictMerged) {
            auto merged = resources.MergedDictionaries();
            uint32_t index;
            if (!merged.IndexOf(g_resourceVariablesThemeDict, index)) {
                Wh_Log(
                    L"Resource variables dictionary was removed, merging "
                    L"it again");
                merged.Append(g_resourceVariablesThemeDict);
            }
        }
    } catch (winrt::hresult_error const& ex) {
        Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
}

std::optional<bool> IsOsFeatureEnabled(UINT32 featureId) {
    enum FEATURE_ENABLED_STATE {
        FEATURE_ENABLED_STATE_DEFAULT = 0,
        FEATURE_ENABLED_STATE_DISABLED = 1,
        FEATURE_ENABLED_STATE_ENABLED = 2,
    };

#pragma pack(push, 1)
    struct RTL_FEATURE_CONFIGURATION {
        unsigned int featureId;
        unsigned __int32 group : 4;
        FEATURE_ENABLED_STATE enabledState : 2;
        unsigned __int32 enabledStateOptions : 1;
        unsigned __int32 unused1 : 1;
        unsigned __int32 variant : 6;
        unsigned __int32 variantPayloadKind : 2;
        unsigned __int32 unused2 : 16;
        unsigned int payload;
    };
#pragma pack(pop)

    using RtlQueryFeatureConfiguration_t =
        int(NTAPI*)(UINT32, int, INT64*, RTL_FEATURE_CONFIGURATION*);
    static RtlQueryFeatureConfiguration_t pRtlQueryFeatureConfiguration = []() {
        HMODULE hNtDll = GetModuleHandle(L"ntdll.dll");
        return hNtDll ? (RtlQueryFeatureConfiguration_t)GetProcAddress(
                            hNtDll, "RtlQueryFeatureConfiguration")
                      : nullptr;
    }();

    if (!pRtlQueryFeatureConfiguration) {
        Wh_Log(L"RtlQueryFeatureConfiguration not found");
        return std::nullopt;
    }

    RTL_FEATURE_CONFIGURATION feature = {0};
    INT64 changeStamp = 0;
    HRESULT hr =
        pRtlQueryFeatureConfiguration(featureId, 1, &changeStamp, &feature);
    if (SUCCEEDED(hr)) {
        Wh_Log(L"RtlQueryFeatureConfiguration result for %u: %d", featureId,
               feature.enabledState);

        switch (feature.enabledState) {
            case FEATURE_ENABLED_STATE_DISABLED:
                return false;
            case FEATURE_ENABLED_STATE_ENABLED:
                return true;
            case FEATURE_ENABLED_STATE_DEFAULT:
                return std::nullopt;
        }
    } else {
        Wh_Log(L"RtlQueryFeatureConfiguration error for %u: %08X", featureId,
               hr);
    }

    return std::nullopt;
}

void ProcessAllStylesFromSettings() {
using namespace prism;
    debug=Wh_GetIntSetting(L"Advanced.Diagnostics")!=0;
    if(!quickSettings::shellHost)refreshMotion();
    plates=Wh_GetIntSetting(L"Layout.AppBackground")!=0;
    // All raw optical values go through the generated Material policy. With
    // the default custom recipe the numbers are exactly the 0.5.x clamps.
    const auto current=prismMaterial::ReadRecipe(
        quickSettings::shellHost?prismMaterial::Role::QuickSettings:prismMaterial::Role::Dock);
    prismMaterial::Report(current.recipe.role,current);
    const auto& recipe=current.recipe;
    auto corner=std::to_wstring(recipe.corner);
    const auto blur=L"<WindhawkBlur BlurAmount=\""+std::to_wstring(recipe.blur)+
        L"\" TintOpacity=\""+std::to_wstring(prismMaterial::TintPercent(recipe)/100.);
    const auto glass=L"Glass="+blur+
        L"\" TintColor=\"#18334B\" TintSaturation=\"1.35\" FallbackColor=\"#FF34495D\" />";
    const auto dockGlass=L"DockGlass="+blur+
        L"\" TintColor=\"{ThemeResource SystemAltHighColor}\" TintSaturation=\"1.08\""
        L" FallbackColor=\"{ThemeResource SystemChromeMediumColor}\" />";
    auto r=L"Round="+corner;
    auto explicitSize=L"RoundJoin="+corner+L",0,0,"+corner;
    auto endSize=L"RoundEnd=0,"+corner+L","+corner+L",0";
    const std::wstring edge=prismMaterial::GlassEdge(recipe, false);
    const std::wstring rim=prismMaterial::GlassEdge(recipe, true);
    const std::wstring highlightFill=prismMaterial::HighlightFill(recipe);

    Theme rules = quickSettings::shellHost ? Theme{{
        {L"ControlCenter.ControlCenterPage", {L"RequestedTheme=Dark"}},
        {L"ControlCenter.ControlCenterPage > Grid#RootGrid > Grid#RootContent > Grid#ControlCenterRegion", {
            L"Background:=$Glass", L"CornerRadius=$Round",
            L"BorderThickness=1", L"BorderBrush:=$Edge"}},
        {L"ControlCenter.ControlCenterView > Grid#RootGrid > Grid#L1Grid > Border", {
            L"Background=Transparent"}},
        {L"ContentPresenter#PageContent, ContentPresenter#PageContent > Grid > Border", {
            L"Background=Transparent"}}
    }, {r.c_str(), glass.c_str(), edge.c_str()}} : Theme{{
    // Two layouts ship on 26H2. A tray hosted in the repeater moves with the
    // same offset as the buttons. A sibling tray uses adjoining grid columns.
        {L"Taskbar.TaskbarFrame > Grid#RootGrid@DockingStates",{
            L"Tag=horizontal",L"Tag@DockedLeft=vertical",L"Tag@DockedRight=vertical",L"Tag=>pdAxis"}},
        {L":root > ScrollViewer > ScrollContentPresenter > Border",{L"ActualWidth=>pdWidth"}},
        {L"Taskbar.TaskbarExtensionElement > ContentPresenter > SystemTray.SystemTrayFrame",{
            L"ActualWidth=>pdTray"}},
        {L":root > ScrollViewer > ScrollContentPresenter > Border > Grid",{
            LR"(ColumnDefinitions:={{$Inline?skip():`<ColumnDefinitionCollection><ColumnDefinition Width="*"/><ColumnDefinition Width="Auto"/><ColumnDefinition Width="Auto"/><ColumnDefinition Width="*"/></ColumnDefinitionCollection>`}})"}},
        // Keep the native context-menu target across both transparent gutters.
        {L"Taskbar.TaskbarFrame",{
            L"Width={{pdAxis==`vertical`?skip():`Auto`}}",
            L"Grid.Column={{$Inline?skip():1}}",
            L"HorizontalAlignment={{$Inline?`Left`:`Right`}}",
            L"MinWidth={{$Inline?pdWidth:skip()}}",
            L"MaxWidth={{pdWidth>0?pdWidth:skip()}}"}},
        {L"Taskbar.TaskbarFrame > Grid#RootGrid",{
            L"Padding={{$Inline?0:`9,0,0,0`}}"}},
        {L"Taskbar.TaskbarFrame > Grid#RootGrid > Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater",{
            L"HorizontalAlignment={{$Inline?`Left`:skip()}}",
            L"MaxWidth={{$Inline?max(10,pdWidth-7):skip()}}",L"ActualWidth=>pdItems"}},
        {L"Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.ExperienceToggleButton, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.TaskListButton, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.AugmentedEntryPointButton, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.TaskbarExtensionElement, Microsoft.UI.Xaml.Controls.ItemsRepeater#TaskbarFrameRepeater > Taskbar.OverflowToggleButton",{
            L"Margin={{$Inline?$Offset+7:skip()}},0,{{$Inline?-($Offset+7):skip()}},0"}},
        {L"Taskbar.TaskbarFrame > Grid#RootGrid > Taskbar.TaskbarBackground",{
            L"Margin={{$Inline?$Offset:-9}},2,{{$Inline?$Offset:0}},2"}},
        {L"Taskbar.TaskbarFrame > Grid#RootGrid > Taskbar.TaskbarBackground > Grid",{
            L"Background:=$DockGlass", L"BorderBrush:=$Rim",
            L"BorderThickness={{$Inline?1:`1,1,0,1`}}",
            L"CornerRadius={{$Inline?$Round:`$RoundJoin`}}"}},
        // The Grid owns the only outline. Its inset child carries pointer light.
        {L"Taskbar.TaskbarFrame > Grid#RootGrid > Taskbar.TaskbarBackground > Grid > Rectangle#BackgroundFill",{
            L"RadiusX=$Round", L"RadiusY=$Round",
            L"StrokeThickness=0",
            highlightFill.c_str()}},
        // Window thumbnail previews are their own TaskbarBackground flyout, not
        // taskbar buttons. Drive only that named background with the same
        // Prism glass recipe; never touch BackgroundElement or thumbnail items.
        {L"Taskbar.TaskbarBackground#HoverFlyoutBackgroundControl > Grid > Rectangle#BackgroundFill",{
            L"Fill:=$Glass", L"RadiusX=$Round", L"RadiusY=$Round",
            L"StrokeThickness=1.2", L"Stroke:=$Edge"}},
        {L"Taskbar.TaskbarFrame > Grid#RootGrid > Taskbar.TaskbarBackground > Grid > Rectangle#BackgroundStroke",{
            L"Visibility=Collapsed"}},
        {L"SystemTray.SystemTrayFrame",{
            L"Grid.Column={{$Inline?skip():2}}",L"Width=Auto",L"HorizontalAlignment=Left"}},
        {L"StackPanel#SystemTrayFrameGrid, Grid#SystemTrayFrameGrid",{
            L"Background:={{$Inline?skip():`$DockGlass`}}",
            L"CornerRadius={{$Inline?skip():`$RoundEnd`}}",
            L"BorderThickness={{$Inline?0:`0,1,1,1`}}",
            L"BorderBrush:={{$Inline?skip():`$Rim`}}",
            L"Margin={{$Inline?0:`0,2,0,2`}}", L"Padding=1,0,0,0"}},
        // Let the real desktop button occupy the full glass end cap.
        {L"SystemTray.Stack#ShowDesktopStack",{
            L"Visibility=Visible",L"MinWidth=32",L"Width=32"}},
        {L"SystemTray.Stack#ShowDesktopStack > * > SystemTray.IconView, SystemTray.Stack#ShowDesktopStack > * > Grid#ContainerGrid",{
            L"MinWidth=32",L"Width=32",L"Background=Transparent"}},
        // A feathered reflection under the separator. Only the outer edge
        // follows the Dock curve, the inward-facing edge is transparent.
        {L"SystemTray.Stack#ShowDesktopStack > * > SystemTray.IconView#SystemTrayIcon > Grid#ContainerGrid > Grid#ContentGrid",{
            L"Margin=0,2,0,2",L"CornerRadius=$RoundEnd",L"Grid.Column=0",L"Grid.ColumnSpan=3",L"Grid.Row=0",L"Grid.RowSpan=3",
            LR"(Background:=<LinearGradientBrush Opacity="0" StartPoint="0,0" EndPoint="1,0"><GradientStop Color="#00E1F3FF" Offset="0"/><GradientStop Color="#0AE6F6FF" Offset=".24"/><GradientStop Color="#23EDFAFF" Offset=".42"/><GradientStop Color="#4DF8FDFF" Offset=".55"/><GradientStop Color="#70F4FBFF" Offset=".82"/><GradientStop Color="#9AFFFFFF" Offset="1"/></LinearGradientBrush>)"}},
        {L"SystemTray.IconView#SystemTrayIcon > Grid#ContainerGrid > Rectangle#ShowDesktopPipe",{
            L"Visibility=Visible",L"Opacity=1",L"IsHitTestVisible=False",
            L"HorizontalAlignment=Center",L"VerticalAlignment=Center",
            L"Grid.Column=0",L"Grid.ColumnSpan=3",L"Grid.Row=0",L"Grid.RowSpan=3",
            L"Width=1",L"Height=22",L"RadiusX=.5",L"RadiusY=.5",L"StrokeThickness=0",
            L"Fill=#48FFFFFF"}},
        // Preserve the shell's hit area, size just the hover layer. Padding on
        // ChevronIconView also feeds BackgroundBorder.Margin via TemplateBinding.
        {L"SystemTray.ChevronIconView", {L"MinWidth=35",L"Padding=0"}},
        {L"SystemTray.ChevronIconView > Grid#ContainerGrid > Border#BackgroundBorder",{
            L"Margin=0",L"Width=30",L"Height=32",L"HorizontalAlignment=Center",
            L"VerticalAlignment=Center",L"CornerRadius=8"}},
        {L"SystemTray.ChevronIconView > Grid#ContainerGrid",{
            L"BorderThickness=1,0,0,0",L"BorderBrush:=$Divider",L"Padding=2,0,0,0"}},
        {L"SystemTray.NotifyIconView > Grid#ContainerGrid > Border#BackgroundBorder, SystemTray.IconView > Grid#ContainerGrid > Border#BackgroundBorder, SystemTray.OmniButton > Grid > Border#BackgroundBorder",{
            L"Height=32",L"VerticalAlignment=Center",L"CornerRadius=8"}},
        {L"Taskbar.ExperienceToggleButton#LaunchListButton[AutomationProperties.AutomationId=StartButton] > Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel",{
            L"BorderThickness=0,0,1,0",L"BorderBrush:=$Divider"}},
        // Keep native indicator colours and visibility, including attention states.
        {L"Grid#IconPanel@RunningIndicatorStates > Rectangle#RunningIndicator, Taskbar.TaskListLabeledButtonPanel@RunningIndicatorStates > Rectangle#RunningIndicator",{
            L"Width@InactiveRunningIndicator=4",L"Width@ActiveRunningIndicator=8",
            L"Height=4",L"RadiusX=2",L"RadiusY=2"}},
        {L"Grid#IconPanel > Border#BackgroundElement, Taskbar.TaskListLabeledButtonPanel > Border#BackgroundElement, Taskbar.TaskListButtonPanel > Grid > Border#BackgroundElement, Taskbar.TaskListButtonPanel > Border#BackgroundElement, Taskbar.AugmentedEntryPointButton > * > Border#BackgroundElement, SearchUx.SearchUI.SearchButtonRootGrid > * > Border#BackgroundElement, SearchUx.SearchUI.SearchButtonRootGrid > Border#BackgroundElement",{
            L"Height=36",L"VerticalAlignment=Center",L"CornerRadius=9",L"Margin=1,0,1,0"}},
        {L"Border#OverflowFlyoutBackgroundBorder",{
            L"CornerRadius=12",L"Background:=$Glass",L"BorderThickness=1",L"BorderBrush:=$Edge"}},
        {L"TextBlock#TimeInnerTextBlock",{
            L"FontSize=12",L"FontWeight=SemiBold",L"VerticalAlignment=Center"}}
    },{
        r.c_str(),explicitSize.c_str(),endSize.c_str(),glass.c_str(),
        edge.c_str(),dockGlass.c_str(),rim.c_str(),
        LR"(Divider=<LinearGradientBrush StartPoint="0,0" EndPoint="0,1"><GradientStop Color="#00FFFFFF" Offset=".21"/><GradientStop Color="#48FFFFFF" Offset=".30"/><GradientStop Color="#48FFFFFF" Offset=".70"/><GradientStop Color="#00FFFFFF" Offset=".79"/></LinearGradientBrush>)",
        L"Inline=(pdTray==``?0:pdAxis!=`vertical`)",
        L"Offset=max((pdWidth-pdItems-7)/2,0)"
    }};
    if (!quickSettings::shellHost) {
    // Keep the native SearchIconButton and its flyouts. Only replace its
    // blank animated visual in icon-only mode. Do not touch a search box.
    rules.targetStyles.push_back({L"Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel@CommonStates > Grid > Border#BackgroundElement, SearchUx.SearchUI.SearchIconButton > SearchUx.SearchUI.SearchButtonRootGrid@CommonStates > Grid > Border#BackgroundElement",{
        L"Background=Transparent",L"BorderBrush=Transparent",
        L"Background@InactivePointerOver=#3DFFFFFF",L"Background@ActivePointerOver=#3DFFFFFF",
        L"Background@InactivePointerOver_SearchIcon=#3DFFFFFF",L"Background@ActivePointerOver_SearchIcon=#3DFFFFFF",
        L"Background@InactivePressed=#560F395C",L"Background@ActivePressed=#560F395C",
        L"Background@InactivePressed_SearchIcon=#560F395C",L"Background@ActivePressed_SearchIcon=#560F395C"}});
    rules.targetStyles.push_back({L"SearchUx.SearchUI.SearchIconButton > SearchUx.SearchUI.SearchButtonRootGrid > Grid > Microsoft.UI.Xaml.Controls.AnimatedVisualPlayer#Icon",{L"Opacity=0"}});
    rules.targetStyles.push_back({L"SearchUx.SearchUI.SearchIconButton > SearchUx.SearchUI.SearchButtonRootGrid > Grid > Border#BackgroundElement",{
        LR"(Child:=<FontIcon FontFamily="Segoe Fluent Icons" Glyph="&#xE721;" FontSize="20" HorizontalAlignment="Center" VerticalAlignment="Center" IsHitTestVisible="False" Foreground="{ThemeResource SystemControlForegroundBaseHighBrush}" />)"}});
    if(!plates)
        rules.targetStyles.push_back({L"Taskbar.TaskListButton > Grid#IconPanel@CommonStates > Border#BackgroundElement, Taskbar.TaskListButton > Taskbar.TaskListLabeledButtonPanel@CommonStates > Border#BackgroundElement",{
            L"Opacity=0",L"Opacity@InactivePressed=0.65",L"Opacity@ActivePressed=0.65",L"Opacity@MultiWindowPressed=0.65"}});
    if(Wh_GetIntSetting(L"Layout.SingleLine"))
        rules.targetStyles.push_back({L"TextBlock#DateInnerTextBlock",{L"Visibility=Collapsed"}});
    if(Wh_GetIntSetting(L"Layout.GridIcon")){
        // Center both siblings in the same space after the divider. A drop
        // can change the presenter's insets independently of the hover border.
        // Leave InsertionMarkerContainer and the native hit area alone.
        rules.targetStyles.push_back({L"SystemTray.ChevronIconView > Grid#ContainerGrid > Border#BackgroundBorder, SystemTray.ChevronIconView > Grid#ContainerGrid > ContentPresenter#ContentPresenter",{
            L"Grid.Column=0",L"Grid.ColumnSpan=3",L"Margin=0",L"HorizontalAlignment=Center"}});
        rules.targetStyles.push_back({L"SystemTray.ChevronIconView > Grid#ContainerGrid > ContentPresenter#ContentPresenter",{
            L"Padding=0",L"HorizontalContentAlignment=Center"}});
        rules.targetStyles.push_back({L"SystemTray.ChevronIconView > Grid#ContainerGrid > ContentPresenter#ContentPresenter > Grid#ContentGrid",{
            L"Margin=0",L"Padding=0",L"HorizontalAlignment=Center"}});
        rules.targetStyles.push_back({L"SystemTray.ChevronIconView > * > TextBlock#InnerTextBlock[Text=\uE971], SystemTray.ChevronIconView > * > TextBlock#InnerTextBlock[Text=\uE972]",{
            L"FontFamily=Segoe Fluent Icons",L"FontSize=14",L"Text=\uED14",
            L"TextAlignment=Center",L"HorizontalAlignment=Center",L"VerticalAlignment=Center",
            L"Margin=0",L"Padding=0"}});
    }
    }
    HIGHCONTRASTW contrast{sizeof(contrast)};
    const bool highContrast = quickSettings::shellHost &&
        SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) &&
        (contrast.dwFlags & HCF_HIGHCONTRASTON);
    const Theme* theme = Wh_GetIntSetting(L"MeasureOnly") || highContrast ? nullptr : &rules;

    StyleConstants styleConstants = LoadStyleConstants(
        theme ? theme->styleConstants : std::vector<PCWSTR>{});

    if (theme) {
        for (const auto& themeTargetStyle : theme->targetStyles) {
            try {
                std::vector<std::wstring> styles;
                styles.reserve(themeTargetStyle.styles.size());
                for (const auto& s : themeTargetStyle.styles) {
                    styles.push_back(ApplyStyleConstants(s, styleConstants));
                }

                AddElementCustomizationRules(themeTargetStyle.target, styles);
            } catch (winrt::hresult_error const& ex) {
                Wh_Log(L"Error %08X", ex.code());
            } catch (std::exception const& ex) {
                Wh_Log(L"Error: %S", ex.what());
            }
        }
    }

    for (int i = 0;; i++) {
        try {
            if (!ProcessSingleTargetStylesFromSettings(i, styleConstants)) {
                break;
            }
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        } catch (std::exception const& ex) {
            Wh_Log(L"Error: %S", ex.what());
        }
    }

    g_resourceVariables = ProcessResourceVariablesFromSettings(
        styleConstants,
        theme ? theme->themeResourceVariables : std::vector<PCWSTR>{});
}

void UninitializeResourceVariables() {
    // Unregister color change handler.
    if (g_colorValuesChangedToken) {
        g_uiSettings.ColorValuesChanged(g_colorValuesChangedToken);
        g_colorValuesChangedToken = {};
    }
    g_uiSettings = nullptr;
    ResetThreadLocal(g_resourceVariables);

    // Restore original resource values.
    auto resources = Application::Current().Resources();
    for (const auto& [key, originalValue] : g_originalResourceValues) {
        try {
            resources.Insert(winrt::box_value(key), originalValue);
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }
    ResetThreadLocal(g_originalResourceValues);

    // Remove our merged theme dictionary.
    if (g_resourceVariablesThemeDict) {
        auto merged = resources.MergedDictionaries();
        uint32_t index;
        if (merged.IndexOf(g_resourceVariablesThemeDict, index)) {
            merged.RemoveAt(index);
        }
        g_resourceVariablesThemeDict = nullptr;
    }
    g_resourceVariablesThemeDictMerged = false;
    g_resourceVariablesTargetResources = nullptr;
}

void UninitializeForCurrentThread() {
    prism::stop();
    // Drop the click-through subclasses before restoring the windows below.
    // ClearClickThroughRegions calls SetWindowRgn, which sends
    // WM_WINDOWPOSCHANGED synchronously, and a still-attached subclass would
    // reapply the very region being cleared.
    for (HWND hWnd : g_clickThroughSubclassedWindows) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            hWnd, ClickThroughTaskbarSubclassProc);
    }
    ResetThreadLocal(g_clickThroughSubclassedWindows);

    for (HWND hWnd : g_taskbarSurfaceSubclassedWindows) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            hWnd, TaskbarSurfaceSubclassProc);
    }
    ResetThreadLocal(g_taskbarSurfaceSubclassedWindows);

    // Restore taskbars clipped for click-through, then drop tracking (revokers
    // auto-unhook LayoutUpdated).
    ClearClickThroughRegions();
    g_clickThroughTaskbarState.clear();
    g_clickThroughIslandRoots.clear();

    // Clear tracked images for this thread (revokers will automatically
    // unregister).
    if (auto& timer = g_trackedImagesForThread.retryTimer) {
        try {
            timer.Stop();
        } catch (winrt::hresult_error const& ex) {
            Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
        }
    }
    g_trackedImagesForThread.retryTimerTickRevoker.revoke();
    g_trackedImagesForThread.retryTimer = nullptr;
    g_trackedImagesForThread.retryDueTick = 0;
    g_trackedImagesForThread.images.clear();
    ResetThreadLocal(g_imageCacheUriRemotes);
    StopImageLoadRetriesForCurrentThread();

    for (const auto& [elementDo, asyncOp] : g_delayedBackgroundFillSet) {
        asyncOp.Cancel();
    }

    g_delayedBackgroundFillSet.clear();

    // Before the teardown below, so that no recycling callback can fire into
    // half-cleared state, and no pending release can consult state which is
    // being cleared.
    StopDiagnosticsReleases();
    StopRecycledItemCapturesRefresh();
    ResetThreadLocal(g_virtualizingRepeaters);
    ResetThreadLocal(g_recycledElements);
    ResetThreadLocal(g_elementMatchedItems);

    // Detached from the global before being walked: restoring a value runs
    // arbitrary XAML work, and whatever it re-enters looks its elements up in
    // g_elementsCustomizationState. Walking a map nothing else can reach keeps
    // a re-entrant insert or erase from invalidating this loop, and leaving the
    // global empty makes those lookups miss, which is what teardown wants.
    auto elementsCustomizationState = std::move(g_elementsCustomizationState);
    g_elementsCustomizationState.clear();

    for (const auto& [elementId, elementCustomizationState] :
         elementsCustomizationState) {
        auto element = elementCustomizationState.element;
        auto* state = elementCustomizationState.styleVariableState.get();

        RestoreCapturesForElement(element, elementCustomizationState);

        for (const auto& [visualStateGroup, stateIter] :
             elementCustomizationState.perVisualStateGroup) {
            RestoreCustomizationsForVisualStateGroup(
                state, elementId, element, visualStateGroup, *stateIter);
        }
    }

    // Before g_elementTreeNodes, since the states hold the last strong refs to
    // the spine nodes.
    elementsCustomizationState.clear();
    ResetThreadLocal(g_elementTreeNodes);
    g_elementTreeNodesReapThreshold = 64;
    ResetThreadLocal(g_pendingStyleVariablePropagations);
    g_styleVariableState.clear();

    // After everything keyed by an id. g_lastElementId keeps counting, since an
    // id must never name two elements.
    ResetThreadLocal(g_elementIds);
    g_elementIdsReapThreshold = 64;

    ResetThreadLocal(g_elementsCustomizationRules);

    UninitializeResourceVariables();

    g_noiseStream = nullptr;

    g_initializedForThread = false;
}

winrt::com_ptr<VisualTreeWatcher> UninitializeSettingsAndTap() {
    auto watcher = ExchangeVisualTreeWatcher(nullptr);
    if (watcher) {
        watcher->WaitForActivation();
        watcher->UnadviseVisualTreeChange();
    }

    g_initialized = false;

    return watcher;
}

// Bounds the wait for a thread which doesn't get to its messages, giving up the
// guarantee for that thread rather than hanging the caller.
constexpr UINT kUnadvisedVisualTreeWatcherWaitTimeout = 5000;

// Any window of the thread. EnumThreadWindows doesn't report message-only
// windows, so those are looked through when it finds none.
HWND FindThreadWindow(DWORD threadId) {
    HWND hWnd = nullptr;
    EnumThreadWindows(
        threadId,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            *reinterpret_cast<HWND*>(lParam) = hWnd;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&hWnd));
    if (hWnd) {
        return hWnd;
    }

    while ((hWnd = FindWindowEx(HWND_MESSAGE, hWnd, nullptr, nullptr))) {
        if (GetWindowThreadProcessId(hWnd, nullptr) == threadId) {
            return hWnd;
        }
    }

    return nullptr;
}

// XAML calls the watcher without holding a reference, so a thread it was called
// on can still be inside a call after the unadvise. A thread which processes a
// message sent after the unadvise is past any such call.
//
// The watcher can hold the last reference to the diagnostics, whose destruction
// stops XAML from reporting mutations to any diagnostics created before it, so
// this has to come before the TAP is injected again.
void ReleaseUnadvisedVisualTreeWatcher(
    winrt::com_ptr<VisualTreeWatcher> watcher) {
    if (!watcher) {
        return;
    }

    for (DWORD threadId : watcher->GetCallbackThreadIds()) {
        HWND hWnd = FindThreadWindow(threadId);

        // The id may have been reused by a thread of another process.
        DWORD processId = 0;
        if (!hWnd || !GetWindowThreadProcessId(hWnd, &processId) ||
            processId != GetCurrentProcessId()) {
            Wh_Log(L"No window to wait on for thread %u", threadId);
            continue;
        }

        SendMessageTimeout(hWnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG,
                           kUnadvisedVisualTreeWatcherWaitTimeout, nullptr);
    }
}

void InitializeForCurrentThread() {
    if (g_initializedForThread) {
        return;
    }

    if (!quickSettings::shellHost) EnsureTaskbarSurfaceSubclasses();

    ProcessAllStylesFromSettings();

    g_initializedForThread = true;
}

// XAML may install the callback and then fail while enumerating other roots.
// Keep that HRESULT separate from the health of the live taskbar subscription.
PCWSTR ActivationErrorKey() {
    return quickSettings::shellHost ? L"QuickSettingsActivationError" : L"ActivationError";
}

HRESULT VisualTreeWatcher::Start() {
    HRESULT hr = E_ABORT;
    AcquireSRWLockShared(&g_visualTreeWatcherLock);
    if (g_visualTreeWatcher.get() == this) {
        // Advise dispatches synchronously to the UI threads, including SetSite's.
        // Keep the DLL mapped even if the UI dispatcher outlasts the teardown timeout.
        HMODULE module = nullptr;
        if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, L"", &module)) {
            AddRef();
            m_worker.attach(CreateThread(nullptr, 0, [](LPVOID param) -> DWORD {
                auto watcher = static_cast<VisualTreeWatcher*>(param);
                watcher->Advise();
                watcher->Release();
                FreeLibraryAndExitThread(GetCurrentModuleHandle(), 0);
            }, this, 0, nullptr));
        }
        if (m_worker) {
            hr = S_OK;
        } else {
            hr = HRESULT_FROM_WIN32(GetLastError());
            if (SUCCEEDED(hr)) hr = E_FAIL;
            Wh_SetIntValue(ActivationErrorKey(), hr);
            g_initialized = false;
            if (module) {
                Release();
                FreeLibrary(module);
            }
        }
    }
    ReleaseSRWLockShared(&g_visualTreeWatcherLock);
    return hr;
}

void VisualTreeWatcher::WaitForActivation() {
    // Only Windhawk teardown waits, never SetSite or a XAML callback.
    if (m_worker && WaitForSingleObject(m_worker.get(), kUnadvisedVisualTreeWatcherWaitTimeout) != WAIT_OBJECT_0)
        Wh_Log(L"XAML activation still pending on teardown");
}

void VisualTreeWatcher::Advise() noexcept {
    if (m_retired.load()) return;
    HRESULT hr;
    try {
        auto service = m_XamlDiagnostics.as<IVisualTreeService3>();
        g_reportCompositionDiagAsDisabled = true;
        hr = service->AdviseVisualTreeChange(this);
        // Never replay a partially delivered tree. Retry an empty enumeration
        // only once, after the service confirms it removed our subscription.
        if (hr == E_UNEXPECTED && !m_retired.load() && GetCallbackThreadIds().empty() &&
            SUCCEEDED(service->UnadviseVisualTreeChange(this))) {
            if (m_retired.load()) {
                g_reportCompositionDiagAsDisabled = false;
                return;
            }
            Wh_Log(L"Retrying empty XAML enumeration");
            hr = service->AdviseVisualTreeChange(this);
        }
        m_needsUnadvise = true;
    } catch (...) {
        hr = winrt::to_hresult();
    }
    g_reportCompositionDiagAsDisabled = false;

    // Arm before writing diagnostics. A concurrent Add publishes its proof last.
    AcquireSRWLockExclusive(&g_visualTreeWatcherLock);
    const bool current = g_visualTreeWatcher.get() == this;
    if (current) {
        const bool shell = quickSettings::shellHost;
        m_checkTaskbar = !shell && hr == E_UNEXPECTED;
        Wh_SetIntValue(shell ? L"QuickSettingsAdviseResult" : L"DockAdviseResult", hr);
        Wh_SetIntValue(ActivationErrorKey(), FAILED(hr) ? hr : S_OK);
        if (FAILED(hr)) Wh_Log(L"AdviseVisualTreeChange returned %08X", hr);
    }
    ReleaseSRWLockExclusive(&g_visualTreeWatcherLock);
    if (!current) UnadviseVisualTreeChange();
}

void VisualTreeWatcher::ConfirmTaskbar(wux::FrameworkElement const& element) noexcept try {
    // Only a new, successfully processed Add on the actual Dock root counts.
    if (!prism::isDockRoot(element.XamlRoot()) || !m_checkTaskbar.exchange(false)) return;
    AcquireSRWLockShared(&g_visualTreeWatcherLock);
    if (g_visualTreeWatcher.get() == this) {
        Wh_Log(L"Live Dock XAML updates confirmed after incomplete enumeration");
        Wh_SetIntValue(L"DockLiveAfterAdvise", 1);
        Wh_SetIntValue(L"ActivationError", S_OK);
    }
    ReleaseSRWLockShared(&g_visualTreeWatcherLock);
} catch (...) {
    Wh_Log(L"Checking taskbar XAML root failed: %08X", winrt::to_hresult());
}


void InitializeSettingsAndTap() {
    if (g_initialized.exchange(true)) {
        return;
    }

    Wh_SetIntValue(ActivationErrorKey(), E_PENDING);
    if (!quickSettings::shellHost) Wh_SetIntValue(L"DockLiveAfterAdvise", 0);
    HRESULT hr = InjectWindhawkTAP();
    if (FAILED(hr)) {
        Wh_SetIntValue(ActivationErrorKey(), hr);
        g_initialized = false;
        Wh_Log(L"Error %08X", hr);
    }
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);

    return true;
}

void OnWindowCreated(HWND hWnd,
                     HWND hWndParent,
                     LPCWSTR lpClassName,
                     PCSTR funcName) {
    if (prismConfig::host == prismConfig::Host::StartMenu) {
        prismStart::onWindowCreated(hWnd, lpClassName);
        return;
    }
    if (prismConfig::host == prismConfig::Host::ShellHost) {
        if (quickSettings::Enabled() && quickSettings::IsPanel(hWnd)) {
            quickSettings::Attach(hWnd, true);
        }
        return;
    }
    if (!prismConfig::dockActive.load(std::memory_order_relaxed)) {
        return;
    }

    BOOL bTextualClassName = ((ULONG_PTR)lpClassName & ~(ULONG_PTR)0xffff) != 0;

    // Only on an initialized thread, since teardown only visits those and a
    // subclass left behind would outlive the mod. A taskbar created before its
    // thread is initialized is picked up by the sweep there.
    if (g_initializedForThread && IsTaskbarTopLevelWindow(hWnd)) {
        EnsureTaskbarSurfaceSubclass(hWnd);
    }

    WCHAR className[64];
    if (hWndParent && GetClassName(hWnd, className, ARRAYSIZE(className)) &&
        _wcsicmp(className,
                 L"Windows.UI.Composition.DesktopWindowContentBridge") == 0 &&
        GetClassName(hWndParent, className, ARRAYSIZE(className)) &&
        _wcsicmp(className, L"Shell_TrayWnd") == 0) {
        Wh_Log(L"Initializing - Created DesktopWindowContentBridge window");
        InitializeForCurrentThread();
        InitializeSettingsAndTap();
        return;
    }

    if (bTextualClassName &&
        (_wcsicmp(lpClassName, L"XamlExplorerHostIslandWindow") == 0 ||
         _wcsicmp(lpClassName, L"Shell_InputSwitchTopLevelWindow") == 0)) {
        Wh_Log(L"Initializing - Created XAML host window: %08X via %S",
               (DWORD)(ULONG_PTR)hWnd, funcName);
        InitializeForCurrentThread();
        InitializeSettingsAndTap();
        return;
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
                                 PVOID lpParam) {
    HWND hWnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                         dwStyle, X, Y, nWidth, nHeight,
                                         hWndParent, hMenu, hInstance, lpParam);
    if (!hWnd) {
        return hWnd;
    }

    OnWindowCreated(hWnd, hWndParent, lpClassName, __FUNCTION__);

    return hWnd;
}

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
                                           PVOID lpParam,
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
                                    PVOID lpParam,
                                    DWORD dwBand) {
    HWND hWnd = CreateWindowInBand_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand);
    if (!hWnd) {
        return hWnd;
    }

    OnWindowCreated(hWnd, hWndParent, lpClassName, __FUNCTION__);

    return hWnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD dwExStyle,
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
                                             PVOID lpParam,
                                             DWORD dwBand,
                                             DWORD dwTypeFlags);
CreateWindowInBandEx_t CreateWindowInBandEx_Original;
HWND WINAPI CreateWindowInBandEx_Hook(DWORD dwExStyle,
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
                                      PVOID lpParam,
                                      DWORD dwBand,
                                      DWORD dwTypeFlags) {
    HWND hWnd = CreateWindowInBandEx_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand, dwTypeFlags);
    if (!hWnd) {
        return hWnd;
    }

    OnWindowCreated(hWnd, hWndParent, lpClassName, __FUNCTION__);

    return hWnd;
}

PFN_INITIALIZE_XAML_DIAGNOSTICS_EX InitializeXamlDiagnosticsEx_Original;
HRESULT WINAPI
InitializeXamlDiagnosticsEx_Hook(_In_ PCWSTR endPointName,
                                 _In_ DWORD pid,
                                 _In_ PCWSTR wszDllXamlDiagnostics,
                                 _In_ PCWSTR wszTAPDllName,
                                 _In_ CLSID tapClsid,
                                 _In_opt_ PCWSTR wszInitializationData) {
    if (g_inInjectWindhawkTAP) {
        return InitializeXamlDiagnosticsEx_Original(
            endPointName, pid, wszDllXamlDiagnostics, wszTAPDllName, tapClsid,
            wszInitializationData);
    }

    bool blockCall = false;

    switch (g_settings.xamlDiagnosticsHandling) {
        case XamlDiagnosticsHandling::kAlert: {
            void* retAddress = __builtin_return_address(0);

            WCHAR modulePath[MAX_PATH];
            PCWSTR modulePathStr = L"<unknown>";
            HMODULE module;
            if (GetModuleHandleEx(
                    GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                    reinterpret_cast<LPCWSTR>(retAddress), &module)) {
                switch (GetModuleFileName(module, modulePath,
                                          ARRAYSIZE(modulePath))) {
                    case 0:
                    case ARRAYSIZE(modulePath):
                        break;

                    default:
                        modulePathStr = modulePath;
                        break;
                }
            }

            WCHAR message[1024];
            _snwprintf_s(
                message, _TRUNCATE,
                L"The following module is trying to use XAML diagnostics:\n\n"
                L"%s\n\n"
                L"There can only be one consumer at a time. Blocking it might "
                L"break that module, but allowing it might break this mod.\n\n"
                L"Do you want to block it?\n\n"
                L"Note: You can change this behavior in the mod settings.",
                modulePathStr);
            int result = MessageBox(nullptr, message,
                                    L"Windows 11 Taskbar Styler - Windhawk",
                                    MB_YESNO | MB_ICONQUESTION | MB_TOPMOST);
            blockCall = (result == IDYES);
            break;
        }

        case XamlDiagnosticsHandling::kBlock:
            blockCall = true;
            break;

        case XamlDiagnosticsHandling::kAllow:
            blockCall = false;
            break;
    }

    if (blockCall) {
        Wh_Log(L"Blocking InitializeXamlDiagnosticsEx call");
        // Return success to avoid exception in the caller.
        return S_OK;
    }

    Wh_Log(L"Allowing InitializeXamlDiagnosticsEx call");
    return InitializeXamlDiagnosticsEx_Original(
        endPointName, pid, wszDllXamlDiagnostics, wszTAPDllName, tapClsid,
        wszInitializationData);
}

bool HookInitializeXamlDiagnosticsExIfNeeded() {
    if (InitializeXamlDiagnosticsEx_Original) {
        return false;  // Already hooked
    }

    const HMODULE wux = GetModuleHandle(L"Windows.UI.Xaml.dll");
    if (!wux) {
        return false;  // DLL not loaded yet
    }

    const auto ixde = reinterpret_cast<PFN_INITIALIZE_XAML_DIAGNOSTICS_EX>(
        GetProcAddress(wux, "InitializeXamlDiagnosticsEx"));
    if (!ixde) {
        return false;
    }

    Wh_Log(L"Hooking InitializeXamlDiagnosticsEx to handle other consumers");
    return WindhawkUtils::SetFunctionHook(
        ixde, InitializeXamlDiagnosticsEx_Hook,
        &InitializeXamlDiagnosticsEx_Original);
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);

    if (module && !InitializeXamlDiagnosticsEx_Original && lpLibFileName) {
        PCWSTR fileName = wcsrchr(lpLibFileName, L'\\');
        fileName = fileName ? fileName + 1 : lpLibFileName;
        if (_wcsicmp(fileName, L"Windows.UI.Xaml.dll") == 0 &&
            HookInitializeXamlDiagnosticsExIfNeeded()) {
            Wh_ApplyHookOperations();
        }
    }

    return module;
}

using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
RegOpenKeyExW_t RegOpenKeyExW_Original;
LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY hKey,
                                  LPCWSTR lpSubKey,
                                  DWORD ulOptions,
                                  REGSAM samDesired,
                                  PHKEY phkResult) {
    LSTATUS result = RegOpenKeyExW_Original(hKey, lpSubKey, ulOptions,
                                            samDesired, phkResult);
    if (result == ERROR_SUCCESS || !g_reportCompositionDiagAsDisabled ||
        hKey != HKEY_LOCAL_MACHINE || !lpSubKey ||
        _wcsicmp(lpSubKey, L"Software\\Microsoft\\XAML\\Debug") != 0) {
        return result;
    }

    // The key usually doesn't exist, and the value isn't queried unless the key
    // could be opened, so hand out a key which does exist.
    Wh_Log(L"Substituting the XAML debug key");
    return RegOpenKeyExW_Original(HKEY_LOCAL_MACHINE, L"Software\\Microsoft",
                                  ulOptions, samDesired, phkResult);
}

using RegQueryValueExW_t = decltype(&RegQueryValueExW);
RegQueryValueExW_t RegQueryValueExW_Original;
LSTATUS WINAPI RegQueryValueExW_Hook(HKEY hKey,
                                     LPCWSTR lpValueName,
                                     LPDWORD lpReserved,
                                     LPDWORD lpType,
                                     LPBYTE lpData,
                                     LPDWORD lpcbData) {
    if (!g_reportCompositionDiagAsDisabled || !lpValueName ||
        _wcsicmp(lpValueName, L"DisableCompositionDiag") != 0) {
        return RegQueryValueExW_Original(hKey, lpValueName, lpReserved, lpType,
                                         lpData, lpcbData);
    }

    Wh_Log(L"Reporting DisableCompositionDiag as set");

    if (lpType) {
        *lpType = REG_DWORD;
    }

    if (lpData && (!lpcbData || *lpcbData < sizeof(DWORD))) {
        if (lpcbData) {
            *lpcbData = sizeof(DWORD);
        }
        return ERROR_MORE_DATA;
    }

    if (lpData) {
        *reinterpret_cast<DWORD*>(lpData) = 1;
    }

    if (lpcbData) {
        *lpcbData = sizeof(DWORD);
    }

    return ERROR_SUCCESS;
}

std::vector<HWND> GetXamlHostWnds() {
    struct ENUM_WINDOWS_PARAM {
        std::vector<HWND>* hWnds;
    };

    std::vector<HWND> hWnds;
    ENUM_WINDOWS_PARAM param = {&hWnds};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            ENUM_WINDOWS_PARAM& param = *(ENUM_WINDOWS_PARAM*)lParam;

            DWORD dwProcessId = 0;
            if (!GetWindowThreadProcessId(hWnd, &dwProcessId) ||
                dwProcessId != GetCurrentProcessId()) {
                return TRUE;
            }

            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }

            if (quickSettings::shellHost) {
                if (quickSettings::IsPanel(hWnd)) param.hWnds->push_back(hWnd);
                return TRUE;
            }

            if (_wcsicmp(szClassName, L"XamlExplorerHostIslandWindow") == 0 ||
                _wcsicmp(szClassName, L"Shell_InputSwitchTopLevelWindow") ==
                    0) {
                param.hWnds->push_back(hWnd);
            }

            return TRUE;
        },
        (LPARAM)&param);

    return hWnds;
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    return hTaskbarWnd;
}

HWND GetTaskbarUiWnd() {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return nullptr;
    }

    return FindWindowEx(hTaskbarWnd, nullptr,
                        L"Windows.UI.Composition.DesktopWindowContentBridge",
                        nullptr);
}

HWND GetCoreWnd() {
    struct ENUM_WINDOWS_PARAM {
        HWND* hWnd;
    };

    HWND hWnd = nullptr;
    ENUM_WINDOWS_PARAM param = {&hWnd};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            ENUM_WINDOWS_PARAM& param = *(ENUM_WINDOWS_PARAM*)lParam;

            DWORD dwProcessId = 0;
            if (!GetWindowThreadProcessId(hWnd, &dwProcessId) ||
                dwProcessId != GetCurrentProcessId()) {
                return TRUE;
            }

            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }

            if (_wcsicmp(szClassName, L"Windows.UI.Core.CoreWindow") == 0) {
                *param.hWnd = hWnd;
                return FALSE;
            }

            return TRUE;
        },
        (LPARAM)&param);

    return hWnd;
}

namespace prismStart {
using Border=Controls::Border;
using Color=winrt::Windows::UI::Color;
using Tree=Media::VisualTreeHelper;
using FE=FrameworkElement;
std::atomic<bool> enabled{false};

struct Original {
    winrt::weak_ref<FE> element;
    DependencyProperty property;
    wf::IInspectable value;
};
struct State {
    std::vector<Original> saved;
    winrt::weak_ref<FE> root, main, side, search;
    winrt::event_token visibility{};
    bool updating=false;
};
thread_local State state;
std::atomic<HWND> window{};
template<class T>
void set(FE const& el,DependencyProperty const& prop,T const& value){
    auto old=el.ReadLocalValue(prop);
    state.saved.push_back({winrt::make_weak(el),prop,old});
    el.SetValue(prop,winrt::box_value(value));
}
void restore() noexcept {
    for(auto i=state.saved.rbegin();i!=state.saved.rend();++i)try {
        if(auto el=i->element.get()){
            if(i->value==DependencyProperty::UnsetValue())el.ClearValue(i->property);
            else if(auto binding=i->value.try_as<Data::BindingExpression>())
                el.SetBinding(i->property,binding.ParentBinding());
            else el.SetValue(i->property,i->value);
        }
    }catch(...){Wh_Log(L"Start restore: %08X",winrt::to_hresult());}
    state.saved.clear();
    state.root={}; state.main={}; state.side={}; state.search={};
}
// Follow only the template branches that draw chrome, never StartFrame,
// the pinned/recent list, virtualized categories or the phone card contents.
FE child(FE const& parent, std::wstring_view name){
    if(parent){
        int n=Tree::GetChildrenCount(parent);
        for(int i=0;i<n;i++){
            auto el=Tree::GetChild(parent,i).try_as<FE>();
            if(el && el.Name()==name)return el;
        }
    }
    return nullptr;
}
Media::LinearGradientBrush gradient(float x,
                 std::initializer_list<std::pair<double,uint32_t>> stops){
    Media::LinearGradientBrush brush;
    brush.StartPoint({0,0}); brush.EndPoint({x,1});
    for(auto [pos,argb]:stops){
        Media::GradientStop stop;
        stop.Offset(pos);
        stop.Color(Color{BYTE(argb>>24),BYTE(argb>>16),BYTE(argb>>8),BYTE(argb)});
        brush.GradientStops().Append(stop);
    }
    return brush;
}
void panel(FE const& grid, FE const& border, FE const& shadow, double r,
           prismMaterial::Role role, prismMaterial::Recipe const& recipe) {
    const auto& finish=recipe.finish;
    auto tint=BYTE((prismMaterial::TintPercent(recipe)*255+50)/100);
    auto glass=winrt::make<XamlBlurBrush>(border,float(recipe.blur),
        Color{tint,0x18,0x33,0x4B},std::nullopt,L"",std::nullopt,1.35f,
        std::nullopt,std::nullopt,Color{255,0x34,0x49,0x5D},L"");
    auto edge=gradient(.08f,{{0,prismMaterial::FinishColor(0xEDFFFFFFu,finish,true)},
                             {.105,prismMaterial::FinishColor(0x86FFFFFFu,finish,true)},
                             {.52,prismMaterial::FinishColor(0x38DBF3FFu,finish,false)},
                             {.8,prismMaterial::FinishColor(0x6499B3CCu,finish,false)},
                             {1,prismMaterial::FinishColor(0xC7FFFFFFu,finish,true)}});
    set(border,Border::CornerRadiusProperty(),CornerRadius{r,r,r,r});
    set(border,Border::BorderBrushProperty(),edge);
    set(border,Border::BorderThicknessProperty(),Thickness{1,1,1,1});
    set(border,Border::BackgroundProperty(),glass);
    if(shadow)set(shadow,Border::CornerRadiusProperty(),CornerRadius{r,r,r,r});
    if(auto overlay=child(child(grid,L"MainContent"),L"AcrylicOverlay")){
        // Retain the native top and bottom bars with a quiet inner highlight.
        set(overlay,Border::BackgroundProperty(),gradient(.02f,
            {{0,prismMaterial::SheenColor(0x12E2F5FFu,finish)},
             {.25,prismMaterial::FinishColor(0x090D2945u,finish,false)},
             {1,prismMaterial::FinishColor(0x1C081D33u,finish,false)}}));
        set(overlay,Border::BorderBrushProperty(),Media::SolidColorBrush(Color{38,223,240,255}));
    }
}
bool highContrast(){
    HIGHCONTRASTW hc{sizeof(hc)};
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof(hc),&hc,0) &&
           (hc.dwFlags&HCF_HIGHCONTRASTON);
}
void apply(Window const& w,bool opening){
    auto content=w.Content();
    if(!content)return;
    // A warm open should only validate the cached template. Theme changes
    // arrive separately via WM_SETTINGCHANGE / WM_THEMECHANGED.
    if(opening && state.root.get()==content && state.search.get()){
        auto valid=[](FE const& el){
            return el && el.IsLoaded() &&
                   el.as<Border>().Background().try_as<Media::XamlCompositionBrushBase>();
        };
        if(valid(state.main.get()) && valid(state.side.get()))return;
    }
    if(highContrast()){restore();return;}
    auto root=content.try_as<FE>();
    auto animation=child(child(root,L"FrameRoot"),L"AnimationRoot");
    auto grid=child(animation,L"MainMenu");
    auto main=child(grid,L"AcrylicBorder");
    if(!main)return;
    auto companion=child(animation,L"RightCompanionContainerGrid");
    auto phone=child(child(companion,L"RightCompanion"),L"CompanionRoot");
    auto side=child(phone,L"AcrylicBorder");
    auto bar=child(child(grid,L"MainContent"),L"");
    auto search=child(child(child(bar,L"SearchBoxToggleButton"),L""),L"BorderElement");
    if(state.root.get()==root && state.main.get()==main &&
       state.side.get()==side && state.search.get()==search &&
       main.as<Border>().Background().try_as<Media::XamlCompositionBrushBase>() &&
       (!side || side.as<Border>().Background().try_as<Media::XamlCompositionBrushBase>()))return;
    restore();
    const auto mainCurrent=prismMaterial::ReadRecipe(prismMaterial::Role::StartMain);
    prismMaterial::Report(prismMaterial::Role::StartMain,mainCurrent);
    const double radius=double(mainCurrent.recipe.corner);
    set(root,FE::RequestedThemeProperty(),ElementTheme::Dark);
    panel(grid,main,child(animation,L"StartDropShadow"),radius,prismMaterial::Role::StartMain,mainCurrent.recipe);
    if(side){
        const auto sideCurrent=prismMaterial::ReadRecipe(prismMaterial::Role::StartCompanion);
        prismMaterial::Report(prismMaterial::Role::StartCompanion,sideCurrent);
        panel(phone,side,child(companion,L"RightCompanionDropShadow"),double(sideCurrent.recipe.corner),
              prismMaterial::Role::StartCompanion,sideCurrent.recipe);
    }
    if(search){
        set(search,Border::CornerRadiusProperty(),CornerRadius{16,16,16,16});
        set(search,Border::BackgroundProperty(),gradient(.06f,{{0,0x500D263D},{1,0x3013314A}}));
        set(search,Border::BorderBrushProperty(),gradient(.06f,
            {{0,0x68E2F4FF},{.52,0x24D6ECFF},{1,0x48FFFFFF}}));
    }
    state.root=winrt::make_weak(root);
    state.main=winrt::make_weak(main);
    if(side)state.side=winrt::make_weak(side);
    if(search)state.search=winrt::make_weak(search);
    // Flush the one-time theme layout while Start is preloaded. Never force
    // synchronous layout during the shell's opening animation.
    if(!opening && !w.Visible() && root.IsLoaded())root.UpdateLayout();
}
void refresh(bool opening=false) noexcept {
    if(state.updating)return;
    state.updating=true;
    try{
        auto w=Window::Current();
        if(w){
            if(!state.visibility){
                state.visibility=w.VisibilityChanged([](auto&&,auto&& args) noexcept {
                    if(args.Visible()){
                        refresh(true);
                    }
                });
            }
            apply(w,opening);
        }
    }catch(...){
        auto hr=winrt::to_hresult();
        Wh_Log(L"Start customization failed: %08X",hr);
        restore();
    }
    state.updating=false;
}
void clear() noexcept {
    state.updating=true;
    try{
        if(state.visibility)Window::Current().VisibilityChanged(state.visibility);
    }catch(...){}
    state.visibility={};
    restore();
    state.updating=false;
}
UINT setupMessage(){
    static UINT msg=RegisterWindowMessageW(L"PrismStart.Ready.v1");
    return msg;
}
LRESULT CALLBACK handle(HWND h,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR){
    if(msg==WM_NCDESTROY){
        RemoveWindowSubclass(h,handle,id);
        window=nullptr;
        clear();
    }else if(msg==setupMessage()){
        refresh();
        return 0;
    }else if(msg==WM_SETTINGCHANGE || msg==WM_THEMECHANGED ||
             (msg==WM_SHOWWINDOW && wp && !state.main.get())){
        PostMessageW(h,setupMessage(),0,0);
    }
    return DefSubclassProc(h,msg,wp,lp);
}
bool attach(HWND h,bool defer){
    HWND expected=nullptr;
    if(!window.compare_exchange_strong(expected,h))return expected==h;
    if(!SetWindowSubclass(h,handle,1,0)){window=nullptr;return false;}
    if(defer)PostMessageW(h,setupMessage(),0,0);
    else refresh();
    return true;
}
void onWindowCreated(HWND h,PCWSTR cls){
    if(!enabled.load(std::memory_order_relaxed) || IS_INTRESOURCE(cls))return;
    if(!_wcsicmp(cls,L"Windows.UI.Core.CoreWindow"))attach(h,true);
}
bool attachExisting(){
    if(!enabled.load(std::memory_order_relaxed))return false;
    auto w=GetCoreWnd();
    if(!w)return false;
    struct Call{HWND window;bool attached=false;};
    Call call{w};
    const bool ran=RunFromWindowThread(w,[](void* arg){
        auto& call=*static_cast<Call*>(arg);
        call.attached=attach(call.window,false);
    },&call);
    return ran && call.attached;
}
void settingsChanged(){
    if(!enabled.load(std::memory_order_relaxed))return;
    if(auto w=window.load())RunFromWindowThread(w,[](void*){
        clear(); refresh();
    },nullptr);
}
void uninitialize(){
    if(auto w=window.exchange(nullptr))RunFromWindowThread(w,[](void* arg){
        RemoveWindowSubclass(static_cast<HWND>(arg),handle,1);
        clear();
        if(prism::shuttingDown.load(std::memory_order_relaxed))startLens::resetCache();
    },w);
}
}  // namespace prismStart

// One Windhawk entry point for the three hosts. Explorer renders the Dock,
// ShellHost renders Quick Settings, and StartMenuExperienceHost only handles
// its own CoreWindow. Each branch installs only what that host needs.
namespace prismMod {
using namespace prismConfig;

ExplorerScene explorerPrevious{};
ShellScene shellPrevious{};
StartScene startPrevious{};
int dockGeneration=0;
int shellGeneration=0;
int startGeneration=0;

bool DiagnosticsOn() {
    return Wh_GetIntSetting(L"Advanced.Diagnostics") != 0;
}
void ReportDock(bool active) {
    if (DiagnosticsOn()) {
        Wh_SetIntValue(L"DockActive", active ? 1 : 0);
        Wh_SetIntValue(L"DockGeneration", dockGeneration);
    }
}
void ReportShell(bool active) {
    if (DiagnosticsOn()) {
        Wh_SetIntValue(L"QuickSettingsActive", active ? 1 : 0);
        Wh_SetIntValue(L"QuickSettingsGeneration", shellGeneration);
    }
}
void ReportStart(bool active) {
    if (DiagnosticsOn()) {
        Wh_SetIntValue(L"StartActive", active ? 1 : 0);
        Wh_SetIntValue(L"StartGeneration", startGeneration);
    }
}

void LoadSettings() {
    g_settings.clickThroughTaskbar = false;
    g_settings.xamlDiagnosticsHandling = XamlDiagnosticsHandling::kAllow;
    quickSettings::LoadSettings();
}

void HookWindowCreation() {
    HMODULE user32Module =
        LoadLibraryExW(L"user32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!user32Module) {
        return;
    }
    auto pCreateWindowInBand = reinterpret_cast<CreateWindowInBand_t>(
        GetProcAddress(user32Module, "CreateWindowInBand"));
    if (pCreateWindowInBand) {
        WindhawkUtils::SetFunctionHook(pCreateWindowInBand,
                                       CreateWindowInBand_Hook,
                                       &CreateWindowInBand_Original);
    }
    auto pCreateWindowInBandEx = reinterpret_cast<CreateWindowInBandEx_t>(
        GetProcAddress(user32Module, "CreateWindowInBandEx"));
    if (pCreateWindowInBandEx) {
        WindhawkUtils::SetFunctionHook(pCreateWindowInBandEx,
                                       CreateWindowInBandEx_Hook,
                                       &CreateWindowInBandEx_Original);
    }
}

void AttachExistingExplorer() {
    bool initialize = false;
    HWND hTaskbarUiWnd = GetTaskbarUiWnd();
    if (hTaskbarUiWnd) {
        Wh_Log(L"Initializing - Found DesktopWindowContentBridge window");
        initialize |= RunFromWindowThread(
            hTaskbarUiWnd, [](PVOID) { InitializeForCurrentThread(); },
            nullptr);
    }
    for (auto hXamlHostWnd : GetXamlHostWnds()) {
        Wh_Log(L"Initializing for %08X", (DWORD)(ULONG_PTR)hXamlHostWnd);
        initialize |= RunFromWindowThread(
            hXamlHostWnd, [](PVOID) { InitializeForCurrentThread(); },
            hXamlHostWnd);
    }
    if (initialize) {
        InitializeSettingsAndTap();
        ++dockGeneration;
        ReportDock(true);
    }
}

void TeardownExplorer() {
    auto unadvisedWatcher = UninitializeSettingsAndTap();
    HWND hTaskbarUiWnd = GetTaskbarUiWnd();
    if (hTaskbarUiWnd) {
        Wh_Log(L"Uninitializing - Found DesktopWindowContentBridge window");
        RunFromWindowThread(
            hTaskbarUiWnd, [](PVOID) { UninitializeForCurrentThread(); },
            nullptr);
    }
    for (auto hXamlHostWnd : GetXamlHostWnds()) {
        Wh_Log(L"Uninitializing for %08X", (DWORD)(ULONG_PTR)hXamlHostWnd);
        RunFromWindowThread(
            hXamlHostWnd, [](PVOID) { UninitializeForCurrentThread(); },
            hXamlHostWnd);
    }
    ReleaseUnadvisedVisualTreeWatcher(std::move(unadvisedWatcher));
}

void RebuildExplorer() {
    auto unadvisedWatcher = UninitializeSettingsAndTap();
    bool initialize = false;
    HWND hTaskbarUiWnd = GetTaskbarUiWnd();
    if (hTaskbarUiWnd) {
        Wh_Log(L"Reinitializing - Found DesktopWindowContentBridge window");
        initialize |= RunFromWindowThread(
            hTaskbarUiWnd,
            [](PVOID) {
                UninitializeForCurrentThread();
                InitializeForCurrentThread();
            },
            nullptr);
    }
    for (auto hXamlHostWnd : GetXamlHostWnds()) {
        Wh_Log(L"Reinitializing for %08X", (DWORD)(ULONG_PTR)hXamlHostWnd);
        initialize |= RunFromWindowThread(
            hXamlHostWnd,
            [](PVOID) {
                UninitializeForCurrentThread();
                InitializeForCurrentThread();
            },
            hXamlHostWnd);
    }
    ReleaseUnadvisedVisualTreeWatcher(std::move(unadvisedWatcher));
    if (initialize) {
        InitializeSettingsAndTap();
        ++dockGeneration;
        ReportDock(true);
    }
}

void RefreshExplorerAnchors() {
    if (auto hTaskbarUiWnd = GetTaskbarUiWnd()) {
        RunFromWindowThread(
            hTaskbarUiWnd, [](PVOID) { prism::refreshQuickSettingsAnchors(); },
            nullptr);
    }
}

bool AttachShellWindow(HWND hPanel) {
    struct Call{HWND window;bool attached=false;};
    Call call{hPanel};
    const bool ran=RunFromWindowThread(hPanel,[](PVOID parameter){
        auto& call=*static_cast<Call*>(parameter);
        call.attached=quickSettings::Attach(call.window,false);
    },&call);
    return ran && call.attached;
}

bool AttachExistingShell() {
    bool initialize = false;
    for (auto hPanel : GetXamlHostWnds()) {
        initialize |= AttachShellWindow(hPanel);
    }
    if (initialize) {
        InitializeSettingsAndTap();
        ++shellGeneration;
        ReportShell(true);
    }
    return initialize;
}

void RebuildShell() {
    auto unadvisedWatcher = UninitializeSettingsAndTap();
    bool initialize = false;
    for (auto hPanel : GetXamlHostWnds()) {
        struct Call{HWND window;bool attached=false;};
        Call call{hPanel};
        const bool ran=RunFromWindowThread(hPanel,[](PVOID parameter){
            auto& call=*static_cast<Call*>(parameter);
            UninitializeForCurrentThread();
            call.attached=quickSettings::Attach(call.window,false);
        },&call);
        initialize |= ran && call.attached;
    }
    ReleaseUnadvisedVisualTreeWatcher(std::move(unadvisedWatcher));
    if (initialize) {
        InitializeSettingsAndTap();
        ++shellGeneration;
        ReportShell(true);
    }
}

void DetachExistingShell() {
    auto unadvisedWatcher = UninitializeSettingsAndTap();
    for (auto hPanel : GetXamlHostWnds()) {
        RunFromWindowThread(
            hPanel,
            [](PVOID parameter) {
                auto window = static_cast<HWND>(parameter);
                quickSettings::Detach(window);
                UninitializeForCurrentThread();
            },
            hPanel);
    }
    ReleaseUnadvisedVisualTreeWatcher(std::move(unadvisedWatcher));
}

void RefreshShellPositions() {
    for (auto hPanel : GetXamlHostWnds()) {
        RunFromWindowThread(
            hPanel,
            [](PVOID parameter) {
                if (quickSettings::Positioned()) {
                    quickSettings::RefreshPositions();
                } else {
                    quickSettings::RestoreNativePositions();
                }
            },
            hPanel);
    }
}

bool ExplorerStyleChanged(ExplorerScene const& a, ExplorerScene const& b) {
    return a.appBackground != b.appBackground ||
           a.singleLine != b.singleLine || a.gridIcon != b.gridIcon ||
           a.glassAlpha != b.glassAlpha || a.blur != b.blur ||
           a.corner != b.corner || a.refraction != b.refraction ||
           a.dispersion != b.dispersion || a.material != b.material ||
           a.diagnostics != b.diagnostics ||
           a.measureOnly != b.measureOnly;
}

bool ShellGlassChanged(ShellScene const& a, ShellScene const& b) {
    return a.glassAlpha != b.glassAlpha || a.blur != b.blur ||
           a.corner != b.corner || a.refraction != b.refraction ||
           a.dispersion != b.dispersion || a.material != b.material;
}
}  // namespace prismMod

BOOL Wh_ModInit() {
    using namespace prismConfig;
    Wh_Log(L">");
    if (!prism::Allowed()) {
        return FALSE;
    }
    prism::shuttingDown.store(false, std::memory_order_relaxed);
    wchar_t processPath[MAX_PATH]{};
    GetModuleFileNameW(nullptr, processPath, ARRAYSIZE(processPath));
    PCWSTR processName = PathFindFileNameW(processPath);
    if (_wcsicmp(processName, L"StartMenuExperienceHost.exe") == 0) {
        host = Host::StartMenu;
    } else if (_wcsicmp(processName, L"ShellHost.exe") == 0) {
        host = Host::ShellHost;
        quickSettings::shellHost = true;
    } else {
        host = Host::Explorer;
    }
    if (host == Host::StartMenu) {
        prismMod::startPrevious = ReadStartScene();
        startScene = prismMod::startPrevious;
        prismStart::enabled = startScene.startMenu != 0;
        prismMod::ReportStart(false);
        prismMod::HookWindowCreation();
        return TRUE;
    }

    prismMod::LoadSettings();
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);
    prismMod::HookWindowCreation();

    if (host == Host::ShellHost) {
        prismMod::shellPrevious = ReadShellScene();
        shellScene = prismMod::shellPrevious;
        prismMod::ReportShell(false);
        WindhawkUtils::SetFunctionHook(SetWindowPos,
                                       quickSettings::SetWindowPosHook,
                                       &quickSettings::setWindowPosOriginal);
        return TRUE;
    }

    prismMod::explorerPrevious = ReadExplorerScene();
    explorerScene = prismMod::explorerPrevious;
    dockActive = explorerScene.dock != 0;
    prismMod::ReportDock(dockActive.load());

    HMODULE kernelBaseModule = GetModuleHandleW(L"kernelbase.dll");
    auto pKernelBaseLoadLibraryExW = reinterpret_cast<decltype(&LoadLibraryExW)>(
        GetProcAddress(kernelBaseModule, "LoadLibraryExW"));
    WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                   LoadLibraryExW_Hook,
                                   &LoadLibraryExW_Original);
    auto pKernelBaseRegOpenKeyExW = reinterpret_cast<RegOpenKeyExW_t>(
        GetProcAddress(kernelBaseModule, "RegOpenKeyExW"));
    WindhawkUtils::SetFunctionHook(pKernelBaseRegOpenKeyExW,
                                   RegOpenKeyExW_Hook, &RegOpenKeyExW_Original);
    auto pKernelBaseRegQueryValueExW = reinterpret_cast<RegQueryValueExW_t>(
        GetProcAddress(kernelBaseModule, "RegQueryValueExW"));
    WindhawkUtils::SetFunctionHook(pKernelBaseRegQueryValueExW,
                                   RegQueryValueExW_Hook,
                                   &RegQueryValueExW_Original);
    HookInitializeXamlDiagnosticsExIfNeeded();
    return TRUE;
}

void Wh_ModAfterInit() {
    using namespace prismConfig;
    Wh_Log(L">");
    if (host == Host::StartMenu) {
        if (prismStart::attachExisting()) {
            ++prismMod::startGeneration;
            prismMod::ReportStart(true);
        } else prismMod::ReportStart(false);
    } else if (host == Host::ShellHost) {
        if (quickSettings::Enabled()) {
            prismMod::AttachExistingShell();
        }
    } else if (dockActive.load()) {
        prismMod::AttachExistingExplorer();
    }
}

void Wh_ModUninit() {
    using namespace prismConfig;
    Wh_Log(L">");
    prism::shuttingDown.store(true, std::memory_order_relaxed);
    if (host == Host::StartMenu) {
        prismStart::enabled = false;
        prismStart::uninitialize();
        prismMod::ReportStart(false);
        return;
    }
    if (host == Host::ShellHost) {
        quickSettings::enabled = false;
        StopImageDownloads();
        StopImageLoadRetries();
        prismMod::DetachExistingShell();
        prismMod::ReportShell(false);
        return;
    }
    quickSettings::enabled = false;
    dockActive = false;
    StopImageDownloads();
    StopImageLoadRetries();
    prismMod::TeardownExplorer();
    prismMod::ReportDock(false);
}

void Wh_ModSettingsChanged() {
    using namespace prismConfig;
    Wh_Log(L">");
    if (host == Host::StartMenu) {
        auto next = ReadStartScene();
        if (next == startScene) {
            return;
        }
        auto previous = startScene;
        startScene = next;
        const bool wasEnabled = previous.startMenu != 0;
        const bool nowEnabled = next.startMenu != 0;
        if (!nowEnabled) {
            if (wasEnabled) {
                prismStart::enabled = false;
                prismStart::uninitialize();
                prismMod::ReportStart(false);
            } else {
                prismMod::ReportStart(false);
            }
            return;
        }
        prismStart::enabled = true;
        if (!wasEnabled) {
            if(prismStart::attachExisting()){
                ++prismMod::startGeneration;
                prismMod::ReportStart(true);
            }else prismMod::ReportStart(false);
        } else {
            prismStart::settingsChanged();
            ++prismMod::startGeneration;
            prismMod::ReportStart(true);
        }
        return;
    }

    if (host == Host::ShellHost) {
        auto next = ReadShellScene();
        if (next == shellScene) {
            return;
        }
        auto previous = shellScene;
        shellScene = next;
        quickSettings::LoadSettings();
        const bool wasEnabled = previous.quickSettings != 0 &&
                                previous.measureOnly == 0;
        const bool nowEnabled = next.quickSettings != 0 &&
                                next.measureOnly == 0;
        if (!nowEnabled) {
            if (wasEnabled) {
                prismMod::DetachExistingShell();
                prismMod::ReportShell(false);
            } else {
                prismMod::ReportShell(false);
            }
            return;
        }
        if (!wasEnabled) {
            prismMod::AttachExistingShell();
            return;
        }
        if (prismMod::ShellGlassChanged(previous, next)) {
            prismMod::RebuildShell();
        } else if (previous.dock != next.dock) {
            prismMod::RefreshShellPositions();
            if (prismMod::DiagnosticsOn()) {
                prismMod::ReportShell(true);
            }
        }
        return;
    }

    auto next = ReadExplorerScene();
    if (next == explorerScene) {
        return;
    }
    auto previous = explorerScene;
    explorerScene = next;
    quickSettings::LoadSettings();
    const bool wasEnabled = previous.dock != 0;
    const bool nowEnabled = next.dock != 0;
    if (wasEnabled && !nowEnabled) {
        dockActive = false;
        prismMod::TeardownExplorer();
        prismMod::ReportDock(false);
        return;
    }
    if (!wasEnabled) {
        if (nowEnabled) {
            dockActive = true;
            prismMod::AttachExistingExplorer();
        }
        return;
    }
    if (prismMod::ExplorerStyleChanged(previous, next)) {
        prismMod::RebuildExplorer();
        return;
    }
    // Motion settings never require rebuilding glass, anchors or native layouts.
    if (previous.animation != next.animation || previous.magnify != next.magnify ||
        previous.radius != next.radius) {
        // A missed wake still picks up this version on the next frame.
        ++prism::motionVersion;
        if (auto taskbar = GetTaskbarUiWnd()) {
            RunFromWindowThread(taskbar, [](PVOID) {
                for (auto h : g_taskbarSurfaceSubclassedWindows) prism::requestFrame(h);
            }, nullptr);
        }
    }
    if (previous.quickSettings != next.quickSettings ||
        previous.measureOnly != next.measureOnly) {
        prismMod::RefreshExplorerAnchors();
    }
}

