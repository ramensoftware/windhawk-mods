// ==WindhawkMod==
// @id              taskbar-live-skins
// @name            Taskbar Live Skins
// @name:zh-CN      任务栏动态皮肤
// @description     Animated scenes behind the taskbar icons: northern lights, waves, a beach at dusk, a koi pond and fireflies. Drawn live, they spill over the edge of the taskbar. Switch with a double click or with left Alt and the mouse wheel.
// @description:zh-CN 任务栏图标后面的动态画面：极光、海浪、黄昏小沙滩、锦鲤池和萤火虫。画面是实时画出来的，会漫出任务栏边缘，双击空白处或按住左 Alt 滚滚轮就能换。
// @version         1.0
// @author          SDFJIJ
// @github          https://github.com/SDFJIJ
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lgdi32 -ldwmapi -lpowrprof -lshell32 -ld2d1 -ldwrite
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Live Skins

Live pictures behind the icons of the Windows 11 taskbar. None of them is a
video: they are drawn while you watch, so no two minutes are the same.

**Five skins:** northern lights, waves, a beach at dusk, a koi pond and
fireflies.

The pictures are drawn by the code of the mod; the desktop and the icons around
them are placeholders.

![Northern lights with the taskbar at the top](https://raw.githubusercontent.com/SDFJIJ/windhawk-mods/b22e5b06ada39f8d7bcf143370bd8cce51cb28d5/aurora-top.webp)

![Waves with the taskbar at the top](https://raw.githubusercontent.com/SDFJIJ/windhawk-mods/b22e5b06ada39f8d7bcf143370bd8cce51cb28d5/waves-top.webp)

![Beach at dusk](https://raw.githubusercontent.com/SDFJIJ/windhawk-mods/b22e5b06ada39f8d7bcf143370bd8cce51cb28d5/beach-top.webp)

![Koi pond](https://raw.githubusercontent.com/SDFJIJ/windhawk-mods/b22e5b06ada39f8d7bcf143370bd8cce51cb28d5/koi-top.webp)

![Fireflies](https://raw.githubusercontent.com/SDFJIJ/windhawk-mods/b22e5b06ada39f8d7bcf143370bd8cce51cb28d5/fireflies-top.webp)

With the taskbar at the bottom:

![Northern lights with the taskbar at the bottom](https://raw.githubusercontent.com/SDFJIJ/windhawk-mods/b22e5b06ada39f8d7bcf143370bd8cce51cb28d5/aurora.webp)

![Waves with the taskbar at the bottom](https://raw.githubusercontent.com/SDFJIJ/windhawk-mods/b22e5b06ada39f8d7bcf143370bd8cce51cb28d5/waves.webp)

The drawer for choosing a skin:

![The drawer with all skins](https://raw.githubusercontent.com/SDFJIJ/windhawk-mods/b22e5b06ada39f8d7bcf143370bd8cce51cb28d5/drawer-top.png)

## Changing the skin

* **Double-click** an empty place of the taskbar for a drawer with all skins.
  Pointing at one shows it at once, a click keeps it.
* Hold the **left Alt** key and turn the **mouse wheel** over the taskbar for the
  next one.
* Or let it change by itself: after some minutes, or one skin for the day and
  one for the night.

What you pick there stays after a restart. With automatic change it stays until
the next change. The settings page keeps showing its own choice; to go back to
that skin, use the drawer or the wheel.

## Good to know

* The pictures run over the edge of the taskbar onto the windows next to it.
  Clicks go through to those windows. How far they go, or whether at all, is a
  setting. In the koi pond only the ripples do this.
* The taskbar may be at the bottom or at the top of the screen. The northern
  lights are at their best at the top, where the curtains hang down from it. At
  the bottom they grow up out of the taskbar.
* A taskbar at the left or right edge stays as it is, and one that hides itself
  keeps the picture inside.
* In the light Windows mode the taskbar gets light text while a dark skin is
  shown. With the waves everything stays light. Icons that are
  ready-made dark images, such as those of some input methods, stay dark and are
  hard to see on a dark skin.
* Drawing needs processor time while the taskbar is visible: between a tenth and
  a fifth of one core on a PC with two displays, a third with lively waves. It
  stops while a fullscreen app covers the taskbar and while the display is off,
  and while the PC is locked or in battery saver (energy saver in newer versions
  of Windows) the picture stands still; the waves disappear instead. On battery
  it draws fewer frames.
* Mods that change the look of the taskbar can stay on. The exception is Top
  Taskbar Bleed in the light Windows mode: both set the color of the text, which
  then flickers. Use only one of the two.
* If another mod also reacts to clicks or the wheel on the empty taskbar, both
  will react; turn one of them off.
* Windows 11, version 22H2 or newer, on x64. ARM64 should work but has not been
  tested. The classic taskbar of ExplorerPatcher or StartAllBack is not
  supported.

## Similar mods

[Skyglass](https://windhawk.net/mods/skyglass-live-weather) shows the real sky
outside, using data from the internet; its northern lights appear only when they
could really be seen where you are. Here you choose the scene yourself, and the
mod needs no network.
[Taskbar Smoke](https://windhawk.net/mods/taskbar-smoke) draws smoke around the
taskbar from its own process; here the picture lies below the icons and the
text.

## 中文说明

任务栏图标后面的动态画面，全部实时画出来，不是循环播放的视频。

* **五款皮肤**：极光、海浪、黄昏小沙滩、锦鲤池、萤火虫。
* **换皮肤**：双击任务栏空白处打开皮肤抽屉，指着哪款就先看哪款，点一下就用它；或按住
  左 Alt 滚滚轮。也可以设成定时轮换，或白天、晚上各用一款。
* 在任务栏上选的皮肤重启后还在；设成自动更换时，保留到下一次更换。设置页里显示的仍是
  设置里的那一款，想换回它，用抽屉或滚轮。
* 画面会漫出任务栏，盖到旁边的窗口上，不挡鼠标；漫多远、要不要漫都可以设置。
  锦鲤池只有涟漪会漫出来。
* 任务栏在屏幕底部或顶部都可以。极光最适合放在顶部，光幕会从任务栏垂下来；在底部则从
  任务栏往上长。放在左右两侧的任务栏不会改变；自动隐藏的任务栏只在自身范围内显示。
* 浅色 Windows 模式下，用深色皮肤时任务栏文字会自动变成浅色；用海浪时保持原样。有些
  图标是现成的深色图片，比如部分输入法的“中”，不会跟着变，在深色皮肤上看不清。
* 任务栏看得见时才绘制，两个显示器时占一个核心的十分之一到五分之一，海浪设成“热闹”时约
  三分之一。被全屏程序盖住或息屏时停止；锁屏和节电模式（新版
  Windows 叫节能模式）下画面静止，海浪则会消失；用电池时降低帧率。
* 可以和其他美化任务栏的 mod 一起用。例外：浅色 Windows 模式下不要和 Top Taskbar
  Bleed 同时使用，两边都会改文字颜色，文字会闪烁。
* 如果别的 mod 也响应任务栏空白处的点击或滚轮，
  两边都会动，关掉其中一个即可。
* 需要 Windows 11 22H2 或更新版本（x64；ARM64 理论上可用，没有实测）。不支持
  ExplorerPatcher、StartAllBack 的经典任务栏。
* 和 Skyglass、Taskbar Smoke 的区别：那两个分别显示真实天气和烟雾；这个是几款可以
  随时切换的场景，不联网，画面在图标和文字下面。

## Credits

The code that finds the taskbar's content is adapted from the taskbar mods by
[m417z](https://github.com/m417z).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- skin: aurora
  $name: Skin
  $name:zh-CN: 皮肤
  $description: >-
    Can also be changed right at the taskbar: double-click an empty place, or
    hold the left Alt key and turn the wheel.
  $description:zh-CN: 也可以直接在任务栏上换：双击空白处，或按住左 Alt 滚滚轮。
  $options:
  - aurora: Northern lights
  - waves: Waves
  - beach: Beach at dusk
  - koi: Koi pond
  - firefly: Fireflies
  $options:zh-CN:
  - aurora: 极光
  - waves: 海浪
  - beach: 黄昏小沙滩
  - koi: 锦鲤池
  - firefly: 萤火虫
- change:
  - mode: manual
    $name: Change the skin automatically
    $name:zh-CN: 自动换皮肤
    $options:
    - manual: No
    - timer: The next one after some minutes
    - dayNight: One for the day and one for the night
    $options:zh-CN:
    - manual: 不自动换
    - timer: 每隔一段时间换下一款
    - dayNight: 白天一款，晚上一款
  - minutes: 30
    $name: "Timer: minutes until the next skin"
    $name:zh-CN: 定时：每隔几分钟换
    $description: 1 to 1440.
    $description:zh-CN: 1 到 1440。
  - daySkin: beach
    $name: "Day and night: skin for the day"
    $name:zh-CN: 白天和晚上：白天的皮肤
    $options:
    - aurora: Northern lights
    - waves: Waves
    - beach: Beach at dusk
    - koi: Koi pond
    - firefly: Fireflies
    $options:zh-CN:
    - aurora: 极光
    - waves: 海浪
    - beach: 黄昏小沙滩
    - koi: 锦鲤池
    - firefly: 萤火虫
  - nightSkin: aurora
    $name: "Day and night: skin for the night"
    $name:zh-CN: 白天和晚上：晚上的皮肤
    $options:
    - aurora: Northern lights
    - waves: Waves
    - beach: Beach at dusk
    - koi: Koi pond
    - firefly: Fireflies
    $options:zh-CN:
    - aurora: 极光
    - waves: 海浪
    - beach: 黄昏小沙滩
    - koi: 锦鲤池
    - firefly: 萤火虫
  - dayStart: 7
    $name: "Day and night: hour the day begins"
    $name:zh-CN: 白天和晚上：白天从几点开始
    $description: 0 to 23.
    $description:zh-CN: 0 到 23。
  - nightStart: 19
    $name: "Day and night: hour the night begins"
    $name:zh-CN: 白天和晚上：晚上从几点开始
    $description: 0 to 23.
    $description:zh-CN: 0 到 23。
  $name: Automatic change
  $name:zh-CN: 自动更换
- pace: normal
  $name: Activity
  $name:zh-CN: 热闹程度
  $description: How often waves, curtains of light and visitors come.
  $description:zh-CN: 大浪、光幕、小动物多久来一次。
  $options:
  - quiet: Quiet
  - normal: Normal
  - lively: Lively
  $options:zh-CN:
  - quiet: 安静
  - normal: 适中
  - lively: 热闹
- spill: much
  $name: How far it runs over the edge of the taskbar
  $name:zh-CN: 漫出任务栏多远
  $description: Onto the windows next to the taskbar. Clicks still reach them.
  $description:zh-CN: 会盖到旁边的窗口上，不挡鼠标。
  $options:
  - none: Not at all
  - little: A little
  - much: Far
  $options:zh-CN:
  - none: 不漫出
  - little: 一点
  - much: 很远
- strength: 100
  $name: Opacity
  $name:zh-CN: 不透明度
  $description: >-
    10 to 100 percent. In the light Windows mode the text of the taskbar turns
    light from 60 on.
  $description:zh-CN: 百分比，10 到 100。浅色模式下，60 及以上时任务栏文字才会变成浅色。
- hideBackground: false
  $name: Hide the taskbar's own background
  $name:zh-CN: 隐藏任务栏自带的底色
  $description: >-
    Matters for the waves, and for all skins when the opacity is below 100: the
    wallpaper then shows through.
  $description:zh-CN: 对海浪有用；不透明度低于 100 时对所有皮肤有用：会直接露出壁纸。
- displays: all
  $name: Displays
  $name:zh-CN: 显示器
  $options:
  - all: All displays
  - primary: Main display only
  $options:zh-CN:
  - all: 所有显示器
  - primary: 只在主显示器
- eco: battery
  $name: Draw fewer frames
  $name:zh-CN: 降低帧率省电
  $options:
  - battery: On battery
  - always: Always
  - never: Never
  $options:zh-CN:
  - battery: 用电池时
  - always: 总是
  - never: 从不
- doubleClick: true
  $name: Double click opens the drawer
  $name:zh-CN: 双击空白处打开皮肤抽屉
- wheel: true
  $name: Left Alt and the wheel change the skin
  $name:zh-CN: 左 Alt + 滚轮换皮肤
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#undef GetCurrentTime

#include <initguid.h>

#include <windows.h>

#include <d2d1_1.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <powrprof.h>
#include <shellapi.h>
#include <wincodec.h>

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/base.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
#include <list>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

using namespace winrt::Windows::UI::Xaml;
namespace Controls = winrt::Windows::UI::Xaml::Controls;
namespace Core = winrt::Windows::UI::Core;
namespace Media = winrt::Windows::UI::Xaml::Media;
namespace Shapes = winrt::Windows::UI::Xaml::Shapes;

// The sea seen from above: waves run down from the top edge of the screen, over
// the taskbar and flow back. Lengths are in units of 1/60 of the taskbar
// height, times in seconds since the wave has started.
typedef float Float8 __attribute__((ext_vector_type(8)));
typedef int Int8 __attribute__((ext_vector_type(8)));
#define SURF_INLINE inline __attribute__((always_inline))

// The busiest loops exist once more for processors with AVX2. On ARM64 there is
// only the plain one.
#if defined(_M_X64)
#define SURF_FAST __attribute__((target("avx2,fma")))
inline bool SurfHasFast() {
    return __builtin_cpu_supports("avx2") && __builtin_cpu_supports("fma");
}
#else
#define SURF_FAST
inline bool SurfHasFast() {
    return false;
}
#endif

constexpr float kSurfWidth = 2560;
constexpr float kSurfHeight = 60;
constexpr int kSurfTileWidth = 1920;
constexpr int kSurfTileHeight = 240;
constexpr float kSurfTop = 16;      // the wave starts this far above
constexpr float kSurfHold = 0.35f;  // rest at the lowest point
constexpr float kSurfDry = 2.6f;    // until the wet strip is gone

struct SurfRandom {
    UINT32 state;
    explicit SurfRandom(UINT32 seed) : state(seed * 2654435761u + 0x9E3779B9u) {}
    float operator()() {
        state += 0x9E3779B9u;
        UINT32 z = state;
        z = (z ^ (z >> 16)) * 0x85EBCA6Bu;
        z = (z ^ (z >> 13)) * 0xC2B2AE35u;
        return ((z ^ (z >> 16)) >> 8) / 16777216.0f;
    }
    float operator()(float from, float to) {
        return from + (to - from) * (*this)();
    }
};

inline float SurfClamp(float value) {
    return value < 0 ? 0 : value > 1 ? 1 : value;
}

inline float SurfStep(float from, float to, float value) {
#pragma clang fp reciprocal(on)
    const float t = SurfClamp((value - from) / (to - from));
    return t * t * (3 - 2 * t);
}

inline int SurfWrap(int value, int size) {
    value %= size;
    return value < 0 ? value + size : value;
}

// Smooth noise from 0 to 1 which repeats after the given number of cells.
struct SurfNoise {
    int columns;
    int rows;
    std::vector<float> grid;
    SurfNoise(int columns, int rows, UINT32 seed)
        : columns(columns), rows(rows), grid(columns * rows) {
        SurfRandom random(seed);
        for (auto& value : grid) {
            value = random();
        }
    }
    float At(float x, float y) const {
        const float left = std::floor(x);
        const float top = std::floor(y);
        float u = x - left;
        float v = y - top;
        u = u * u * (3 - 2 * u);
        v = v * v * (3 - 2 * v);
        const int i0 = SurfWrap(static_cast<int>(left), columns);
        const int j0 = SurfWrap(static_cast<int>(top), rows);
        const int i1 = i0 + 1 == columns ? 0 : i0 + 1;
        const int j1 = j0 + 1 == rows ? 0 : j0 + 1;
        const float a = grid[j0 * columns + i0] * (1 - u) +
                        grid[j0 * columns + i1] * u;
        const float b = grid[j1 * columns + i0] * (1 - u) +
                        grid[j1 * columns + i1] * u;
        return a * (1 - v) + b * v;
    }
};

// Distance to the nearest of randomly placed points, one per cell.
struct SurfCells {
    int columns;
    int rows;
    std::vector<float> points;
    SurfCells(int columns, int rows, UINT32 seed)
        : columns(columns), rows(rows), points(columns * rows * 2) {
        SurfRandom random(seed);
        for (auto& value : points) {
            value = random();
        }
    }
    float At(float x, float y) const {
        const int i0 = static_cast<int>(std::floor(x));
        const int j0 = static_cast<int>(std::floor(y));
        float best = 9;
        for (int j = j0 - 1; j <= j0 + 1; j++) {
            for (int i = i0 - 1; i <= i0 + 1; i++) {
                const float* point =
                    &points[(SurfWrap(j, rows) * columns +
                             SurfWrap(i, columns)) * 2];
                const float dx = i + point[0] - x;
                const float dy = j + point[1] - y;
                best = std::min(best, dx * dx + dy * dy);
            }
        }
        return std::sqrt(best);
    }
};

// What the drawing needs for one size of the taskbar. Rows are padded to a
// multiple of eight columns.
struct SurfStage {
    int width = 0;
    int height = 0;    // rows of the taskbar and those below it
    int bar = 0;       // rows of the taskbar
    int stride = 0;
    float unit = 1;    // pixels per unit
    float origin = 0;  // units to the left end of the leftmost taskbar
    int tileWidth = 0;
    int tileHeight = 0;
    // Big holes, small holes, bubbles and density of the foam in one value.
    std::vector<UINT32> tile;
    // Bends the straight rows and columns of the tile, in pixels.
    std::vector<short> bendX;
    std::vector<short> bendY;

    SurfStage(int width, int bar, int below, float origin)
        : width(width),
          height(bar + below),
          bar(bar),
          stride((width + 7) & ~7),
          unit(bar / kSurfHeight),
          origin(origin) {
        tileWidth = std::max(static_cast<int>(kSurfTileWidth * unit), 256);
        tileHeight = std::max(static_cast<int>(kSurfTileHeight * unit), 64);
        tile.resize(static_cast<size_t>(tileWidth) * tileHeight);
        const SurfCells big(120, 15, 2);
        const SurfCells small(240, 30, 12);
        const SurfCells bubbles(480, 60, 3);
        const SurfNoise wide(48, 6, 4);
        const SurfNoise fine(120, 15, 5);
        for (int y = 0; y < tileHeight; y++) {
            const float v = (y + 0.5f) / tileHeight;
            for (int x = 0; x < tileWidth; x++) {
                const float u = (x + 0.5f) / tileWidth;
                auto pack = [](float value) {
                    return static_cast<UINT32>(SurfClamp(value) * 255 + 0.5f);
                };
                tile[static_cast<size_t>(y) * tileWidth + x] =
                    pack(big.At(u * 120, v * 15) / 1.25f) |
                    pack(small.At(u * 240, v * 30) / 1.25f) << 8 |
                    pack(bubbles.At(u * 480, v * 60) / 1.25f) << 16 |
                    pack(0.6f * wide.At(u * 48, v * 6) +
                         0.4f * fine.At(u * 120, v * 15))
                        << 24;
            }
        }
        const SurfNoise bendWide(97, 7, 21);
        const SurfNoise bendFine(211, 17, 22);
        const SurfNoise bendDown(89, 7, 23);
        bendX.resize(static_cast<size_t>(stride) * height);
        bendY.resize(bendX.size());
        for (int y = 0; y < height; y++) {
            const float v = (y + 0.5f) / unit;
            for (int x = 0; x < stride; x++) {
                const float u = (x + 0.5f) / unit + origin;
                const size_t i = static_cast<size_t>(y) * stride + x;
                bendX[i] = static_cast<short>(std::lround(
                    unit * (22 * (bendWide.At(u / 40, v * 1.5f / 40) - 0.5f) +
                            10 * (bendFine.At(u / 16, v / 8) - 0.5f))));
                bendY[i] = static_cast<short>(std::lround(
                    unit * 18 * (bendDown.At(u / 40, v * 1.5f / 40) - 0.5f)));
            }
        }
    }
};

struct SurfKind {
    float low;
    float high;
    float sharpness;
    float tongues;
    float raggedness;
    float sweep;  // seconds from the left to the right edge
    float up;
    float down;
    float lace;
    float band;
    float body;
    float dryShare;  // of the width, for waves that reach only some places
    bool big;
};
// The big ones, by how far they run over the lower edge of the taskbar.
constexpr SurfKind kSurfBig[3] = {
    {60, 80, 0.55f, 8, 0.45f, 2.3f, 1.25f, 3.2f, 34, 8.5f, 0.52f, 0, true},
    {84, 108, 0.9f, 8, 0.45f, 2.3f, 1.4f, 3.4f, 40, 10, 0.52f, 0, true},
    {140, 190, 0.9f, 8, 0.45f, 2.3f, 1.7f, 3.9f, 40, 10, 0.52f, 0, true}};
// Between the big ones.
constexpr SurfKind kSurfSmall = {22,   40,   1.1f, 10,   1.1f,  1.3f, 1.2f,
                                 2.6f, 20,   5.0f, 0.46f, 0.36f, false};
constexpr SurfKind kSurfTiny = {14,   27,   1.1f, 11,   1.0f,  1.0f, 1.1f,
                                2.3f, 14,   3.8f, 0.42f, 0.50f, false};

// Rows below the taskbar a big wave needs.
inline int GetSurfBelow(int spill, int bar) {
    return spill <= 0 ? 0
                      : static_cast<int>(std::ceil(
                            (kSurfBig[std::min(spill, 2)].high + 8 -
                             kSurfHeight) *
                            bar / kSurfHeight));
}

struct SurfWave {
    // How a place looks at some time after the wave has come there.
    struct Moment {
        float run;
        float back;
        float gone;
        float wet;
        float trace;
        float density;
    };
    static constexpr float kMoments = 256;  // per second
    struct Drop {
        float x;
        float launch;
        float speed;
        float radius;
    };

    const SurfKind* kind;
    std::vector<Moment> moments;
    int tileX = 0;
    int tileY = 0;
    // For each column, the same during the whole wave.
    std::vector<float> reach;
    std::vector<float> delay;
    std::vector<float> wobble;
    std::vector<float> marking;
    // For each column at the time of a frame.
    std::vector<float> front;    // edge of the water
    std::vector<float> mark;     // farthest point it has reached
    std::vector<float> wet;
    std::vector<float> trace;
    std::vector<float> density;
    std::vector<float> lace;     // 1 / length of the fade behind the edge
    std::vector<float> band;
    std::vector<float> down;     // first row of the tile
    std::vector<float> glintDown;
    std::vector<int> across;     // column of the tile
    std::vector<int> glintAcross;
    std::vector<float> quiet;    // text needs a quiet background here
    std::vector<Drop> drops;
    float begin = 0;
    float end = 0;

    // The same seed gives matching waves on all displays.
    SurfWave(const SurfStage& stage,
             UINT32 seed,
             const SurfKind& kind,
             const std::vector<float>& calm)
        : kind(&kind) {
        const int width = stage.stride;
        const float left = stage.origin;
        const float right = left + stage.width / stage.unit;
        // A big one runs on from display to display, the others come to all of
        // them at the same time.
        const float from = kind.big ? 0 : left;

        const float total = kind.up + kSurfHold + kind.down + kSurfDry;
        moments.resize(static_cast<size_t>(total * kMoments) + 2);
        for (size_t i = 0; i < moments.size(); i++) {
            const float t = i / kMoments;
            const float back =
                SurfClamp((t - kind.up - kSurfHold) / kind.down);
            const float gone =
                SurfClamp((t - kind.up - kSurfHold) / (kind.down + 2.2f));
            moments[i] = {
                Run(t) * (1 - std::pow(back, 1.7f)), back, gone,
                // Comes slowly, or its start would show as an upright line.
                0.2f * std::pow(1 - gone, 1.2f) *
                    SurfStep(kind.up * 0.8f, kind.up + kSurfHold + 0.4f, t),
                0.5f * SurfClamp(back * 6) * std::pow(1 - gone, 0.8f),
                (back > 0 ? 0.95f * std::pow(1 - back, 0.9f) : 1) *
                    (0.35f + 0.65f * SurfClamp(t / 0.5f))};
        }

        for (auto* column : {&reach, &delay, &wobble, &marking, &front, &mark,
                             &wet, &trace, &density, &lace, &band, &down,
                             &glintDown, &quiet}) {
            column->assign(width, 0);
        }
        across.assign(width, 0);
        glintAcross.assign(width, 0);
        for (int x = 0; x < width; x++) {
            quiet[x] = x < static_cast<int>(calm.size()) ? 0.52f * calm[x] : 0;
        }

        SurfRandom place(seed * 7 + 1);
        tileX = static_cast<int>(place() * stage.tileWidth);
        tileY = static_cast<int>(place() * stage.tileHeight);
        // Tongues of water that overlap, with cusps between them.
        std::fill(reach.begin(), reach.end(), -99.0f);
        const float step = kSurfWidth / kind.tongues;
        const int first = static_cast<int>(std::floor(left / step)) - 2;
        const int last = static_cast<int>(std::ceil(right / step)) + 2;
        const float drop = kind.sharpness * (kind.high - kind.low + 14);
        for (int n = first; n <= last; n++) {
            SurfRandom random((seed * 31 + 1) * 131 + n + 1000);
            const float center = (n + random(0.15f, 0.85f)) * step;
            const float size = step * random(0.75f, 1.25f);
            const float top = random(kind.low, kind.high);
            for (int x = 0; x < width; x++) {
                const float away =
                    std::abs((x + 0.5f) / stage.unit + left - center) / size;
                if (away < 3) {
                    reach[x] =
                        std::max(reach[x], top - drop * std::pow(away, 2.1f));
                }
            }
        }
        const SurfNoise part(37, 1, seed * 29 + 3);
        const SurfNoise late(64, 1, seed * 13 + 1);
        const SurfNoise ripple(512, 1, seed * 17 + 1);
        const SurfNoise worn(256, 1, seed * 19 + 1);
        for (int x = 0; x < width; x++) {
            const float u = (x + 0.5f) / stage.unit + left;
            if (kind.dryShare > 0) {
                // Some stretches stay dry, others get more water.
                reach[x] = -kSurfTop - 4 +
                           (reach[x] + kSurfTop + 4) *
                               SurfStep(kind.dryShare - 0.14f,
                                        kind.dryShare + 0.22f,
                                        part.At(u / 430, 0));
            }
            delay[x] = (u - from) / kSurfWidth * kind.sweep +
                       late.At(u / 284, 0) * kind.raggedness;
            wobble[x] = 2.2f * (ripple.At(u / 16, 0) - 0.5f);
            marking[x] =
                0.6f * worn.At(u / 107, 0) + 0.4f * ripple.At(u / 40, 0);
        }
        if (kind.big) {
            SurfRandom random(seed * 23 + 5);
            const int count =
                static_cast<int>((right - left) / kSurfWidth * 300);
            for (int i = 0; i < count; i++) {
                drops.push_back(
                    {random(0, static_cast<float>(stage.width - 1)),
                     random(0.15f, 0.7f), random(0.5f, 1.3f),
                     random(0.6f, 1.5f)});
            }
        }
        begin = (left - from) / kSurfWidth * kind.sweep;
        end = (right - from) / kSurfWidth * kind.sweep + kind.raggedness +
              total;
    }

    // Quick on the way down, slow on the way back.
    float Run(float t) const {
        return 1 - std::pow(1 - SurfClamp(t / kind->up), 2.4f);
    }
};

// Premultiplied BGRA. Only the first rows contain something.
struct SurfFrame {
    std::vector<UINT32> pixels;
    int rows = 0;
};

SURF_INLINE Float8 SurfLoad(const float* from) {
    Float8 value;
    __builtin_memcpy(&value, from, sizeof(value));
    return value;
}

SURF_INLINE Float8 SurfMin(Float8 a, Float8 b) {
    return a < b ? a : b;
}

SURF_INLINE Float8 SurfMax(Float8 a, Float8 b) {
    return a > b ? a : b;
}

SURF_INLINE Float8 SurfClamp8(Float8 value) {
    return SurfMin(SurfMax(value, 0.0f), 1.0f);
}

// scale is 1 / (to - from).
SURF_INLINE Float8 SurfStep8(Float8 from, Float8 scale, Float8 value) {
    const Float8 t = SurfClamp8((value - from) * scale);
    return t * t * (3.0f - 2.0f * t);
}

// exp(value) for values up to 0.
SURF_INLINE Float8 SurfExp8(Float8 value) {
    const Float8 z = SurfMax(value * 1.44269504f, -40.0f) + 64.0f;
    const Int8 whole = __builtin_convertvector(z, Int8);
    const Float8 f = z - __builtin_convertvector(whole, Float8);
    const Float8 part =
        1.0f + f * (0.69606566f + f * (0.22449434f + f * 0.07944024f));
    const Int8 power = (whole - 64 + 127) << 23;
    Float8 scale;
    __builtin_memcpy(&scale, &power, sizeof(scale));
    return part * scale;
}

SURF_INLINE bool SurfAny(Int8 mask) {
    return __builtin_reduce_or(mask) != 0;
}

SURF_INLINE Int8 SurfFetch(const UINT32* tile, Int8 index) {
    int at[8];
    __builtin_memcpy(at, &index, sizeof(at));
    const int texels[8] = {
        static_cast<int>(tile[at[0]]), static_cast<int>(tile[at[1]]),
        static_cast<int>(tile[at[2]]), static_cast<int>(tile[at[3]]),
        static_cast<int>(tile[at[4]]), static_cast<int>(tile[at[5]]),
        static_cast<int>(tile[at[6]]), static_cast<int>(tile[at[7]])};
    Int8 value;
    __builtin_memcpy(&value, texels, sizeof(value));
    return value;
}

// For values from -size to 3 * size.
SURF_INLINE Int8 SurfWrap8(Int8 value, int size) {
    value = value < 0 ? value + size : value;
    value = value >= size ? value - size : value;
    return value >= size ? value - size : value;
}

SURF_INLINE void DrawSurfRows(const SurfStage& stage,
                              const SurfWave& wave,
                              int rows,
                              UINT32* pixels) {
    struct Paint {
        Float8 b = 0.0f;
        Float8 g = 0.0f;
        Float8 r = 0.0f;
        Float8 a = 0.0f;
        SURF_INLINE void Over(Float8 cb, Float8 cg, Float8 cr, Float8 alpha) {
            b += (cb - b) * alpha;
            g += (cg - g) * alpha;
            r += (cr - r) * alpha;
            a += (1.0f - a) * alpha;
        }
        SURF_INLINE void Foam(Float8 alpha) {
            Over(1.0f, 0.985f, 0.965f, alpha);
        }
        SURF_INLINE void Wet(Float8 alpha) { Over(0.12f, 0.06f, 0.02f, alpha); }
    };

    const float unit = stage.unit;
    const float perPixel = 1 / unit;
    const float body = wave.kind->body;
    const UINT32* tile = stage.tile.data();
    const int tileWidth = stage.tileWidth;
    const int tileHeight = stage.tileHeight;
    for (int y = 0; y < rows; y++) {
        const float v = (y + 0.5f) * perPixel;
        // Below the taskbar there is no text to keep readable.
        const float quietRow =
            1 - SurfStep(kSurfHeight, kSurfHeight + 14, v);
        UINT32* line = pixels + static_cast<size_t>(y) * stage.width;
        const short* bendX =
            stage.bendX.data() + static_cast<size_t>(y) * stage.stride;
        const short* bendY =
            stage.bendY.data() + static_cast<size_t>(y) * stage.stride;
        for (int x = 0; x < stage.width; x += 8) {
            const Float8 d = SurfLoad(&wave.front[x]) - v;
            const Float8 past = SurfLoad(&wave.mark[x]) - v;
            if (!SurfAny((d > -9.0f) | (past > -3.0f))) {
                continue;
            }
            Paint paint;
            paint.Wet(SurfLoad(&wave.wet[x]) * SurfClamp8(past * unit + 0.5f));
            {
                // Nearly exp(-edge * edge).
                const Float8 edge = (past - 1.0f) * (1 / 1.1f);
                Float8 line = SurfMax(1.0f - edge * edge * 0.25f, 0.0f);
                line *= line;
                line *= line;
                paint.Foam(SurfLoad(&wave.trace[x]) * line);
            }
            const Float8 density = SurfLoad(&wave.density[x]);
            const Int8 water = d > -0.5f * perPixel;
            // Soft shadow of the foam.
            paint.Wet(water ? Float8(0.0f)
                            : 0.16f * SurfExp8(SurfMin(d, 0.0f) * (1 / 2.2f)) *
                                  SurfMin(density, 1.0f));
            if (SurfAny(water)) {
                typedef short Short8 __attribute__((ext_vector_type(8)));
                Short8 bend;
                __builtin_memcpy(&bend, bendX + x, sizeof(bend));
                const Int8 bx = __builtin_convertvector(bend, Int8);
                __builtin_memcpy(&bend, bendY + x, sizeof(bend));
                const Int8 by = __builtin_convertvector(bend, Int8);

                const Float8 inside = SurfClamp8(d * unit + 0.5f);
                const Float8 depth = SurfStep8(0.0f, 1 / 46.0f, d);
                paint.Over(0.76f - 0.26f * depth, 0.66f - 0.34f * depth,
                           0.36f - 0.26f * depth,
                           body * (0.42f + 0.75f * depth) * inside);
                if (SurfAny(d > 3.0f)) {
                    // Light on the water.
                    Int8 gx;
                    __builtin_memcpy(&gx, &wave.glintAcross[x], sizeof(gx));
                    gx += __builtin_convertvector(
                        __builtin_convertvector(bx, Float8) * 0.62f, Int8);
                    const Int8 gy = __builtin_convertvector(
                        (y * 1.5f + __builtin_convertvector(by, Float8)) *
                                0.62f +
                            SurfLoad(&wave.glintDown[x]),
                        Int8);
                    const Int8 texel = SurfFetch(
                        tile, SurfWrap8(gy, tileHeight) * tileWidth +
                                  SurfWrap8(gx, tileWidth));
                    paint.Foam(
                        0.13f *
                        SurfStep8(0.5f, 2.0f,
                                  __builtin_convertvector(texel & 0xFF,
                                                          Float8) *
                                      (1.25f / 255)) *
                        SurfStep8(3.0f, 1 / 19.0f, d));
                }

                Int8 tx;
                __builtin_memcpy(&tx, &wave.across[x], sizeof(tx));
                const Int8 ty = __builtin_convertvector(
                                    y * 1.15f + SurfLoad(&wave.down[x]), Int8) +
                                by;
                const Int8 texel =
                    SurfFetch(tile, SurfWrap8(ty, tileHeight) * tileWidth +
                                        SurfWrap8(tx + bx, tileWidth));
                const Float8 patch =
                    __builtin_convertvector((texel >> 24) & 0xFF, Float8) *
                    (1 / 255.0f);
                const Float8 fade = -SurfMax(d, 0.0f) * SurfLoad(&wave.lace[x]);
                // Big holes open behind the edge, small ones pierce the rest.
                const Float8 amount =
                    SurfExp8(fade) * (0.55f + 0.9f * patch) * density;
                const Float8 big =
                    __builtin_convertvector(texel & 0xFF, Float8) *
                    (1.25f / 255);
                const Float8 small =
                    __builtin_convertvector((texel >> 8) & 0xFF, Float8) *
                    (1.25f / 255);
                const Float8 bubbles =
                    __builtin_convertvector((texel >> 16) & 0xFF, Float8) *
                    (1.25f / 255);
                const Float8 net =
                    SurfStep8(0.82f - 0.80f * amount, 5.0f, big) *
                    (0.35f + 0.65f * SurfStep8(0.70f - 0.74f * amount,
                                               1 / 0.32f, small)) *
                    SurfStep8(0.04f, 1 / 0.26f, amount) *
                    (0.86f + 0.14f * SurfStep8(0.2f, 2.5f, bubbles)) *
                    (0.40f + 0.60f * SurfExp8(fade * 0.6f));
                const Float8 band =
                    SurfLoad(&wave.band[x]) * (0.45f + 1.1f * patch);
                const Float8 edge =
                    (1.0f - SurfStep8(band * 0.5f, 1.0f / (band * 0.65f), d)) *
                    (0.80f + 0.20f * SurfStep8(0.62f, -1 / 0.37f, bubbles)) *
                    SurfMin(density * 1.25f, 1.0f);
                paint.Foam(SurfClamp8(SurfMax(net, edge)) * inside * 0.95f *
                           (1.0f - SurfLoad(&wave.quiet[x]) * quietRow));
            }
            const Int8 b = __builtin_convertvector(paint.b * 255 + 0.5f, Int8);
            const Int8 g = __builtin_convertvector(paint.g * 255 + 0.5f, Int8);
            const Int8 r = __builtin_convertvector(paint.r * 255 + 0.5f, Int8);
            const Int8 a = __builtin_convertvector(paint.a * 255 + 0.5f, Int8);
            const Int8 out = b | g << 8 | r << 16 | a << 24;
            __builtin_memcpy(line + x, &out,
                             std::min(stage.width - x, 8) * sizeof(UINT32));
        }
    }
}

SURF_FAST void DrawSurfRowsFast(
    const SurfStage& stage, const SurfWave& wave, int rows, UINT32* pixels) {
    DrawSurfRows(stage, wave, rows, pixels);
}

void DrawSurfRowsAnywhere(const SurfStage& stage,
                          const SurfWave& wave,
                          int rows,
                          UINT32* pixels) {
    DrawSurfRows(stage, wave, rows, pixels);
}

// Draws the wave at a time. Returns false when nothing is visible.
bool DrawSurf(const SurfStage& stage,
              SurfWave& wave,
              float time,
              SurfFrame& frame) {
    const float unit = stage.unit;
    const float perPixel = 1 / unit;
    const auto& kind = *wave.kind;
    const size_t size = static_cast<size_t>(stage.width) * stage.height;
    if (frame.pixels.size() != size) {
        frame.pixels.assign(size, 0);
    } else {
        std::fill_n(frame.pixels.begin(),
                    static_cast<size_t>(stage.width) * frame.rows, 0);
    }
    frame.rows = 0;

    const float glint = 14 * std::sin(time * 0.52f) * unit;
    float bottom = 0;
    for (int x = 0; x < stage.stride; x++) {
        const float t = time - wave.delay[x];
        const int index = static_cast<int>(t * SurfWave::kMoments);
        if (t <= 0 || index >= static_cast<int>(wave.moments.size())) {
            wave.front[x] = wave.mark[x] = -999;
            wave.wet[x] = wave.trace[x] = 0;
            wave.lace[x] = wave.band[x] = 1;
            wave.density[x] = 0;
            wave.down[x] = wave.glintDown[x] = 0;
            continue;
        }
        const auto& moment = wave.moments[index];
        const float ripple =
            wave.wobble[x] +
            1.6f * std::sin((x * perPixel + stage.origin) / 37 + t * 1.3f + 1);
        const float front = -kSurfTop +
                            (wave.reach[x] + kSurfTop) * moment.run +
                            ripple * SurfClamp(moment.run * 2);
        wave.front[x] = front;
        wave.mark[x] = t > kind.up * 0.8f ? wave.reach[x] + ripple : -999;
        wave.wet[x] = moment.wet;
        wave.trace[x] =
            moment.trace > 0
                ? moment.trace * SurfStep(0.10f + 0.75f * moment.gone,
                                          0.55f + 0.75f * moment.gone,
                                          wave.marking[x])
                : 0;
        wave.density[x] = moment.density;
        wave.lace[x] = 1 / (kind.lace * (1 + 0.7f * moment.back));
        wave.band[x] = kind.band * (1 - 0.62f * moment.back);
        // Kept above 0 so that the conversion to whole numbers rounds down.
        auto wrap = [&](float value) {
            return value - std::floor(value / stage.tileHeight) *
                               stage.tileHeight;
        };
        wave.down[x] = wrap(wave.tileY - front * (0.85f * 1.15f) * unit);
        wave.glintDown[x] = wrap(100 - front * (0.5f * 0.62f) * unit);
        wave.across[x] = (x + wave.tileX) % stage.tileWidth;
        wave.glintAcross[x] =
            static_cast<int>((x + glint) * 0.62f + 500) % stage.tileWidth;
        if (front > -0.5f) {
            bottom = std::max(bottom, front + 9);
        }
        if (moment.wet + wave.trace[x] > 0.003f) {
            bottom = std::max(bottom, wave.mark[x] + 3);
        }
    }

    // Spray thrown ahead of the edge.
    struct Spray {
        float x;
        float y;
        float radius;
        float alpha;
    };
    static constexpr float kFlight = 0.75f;
    std::vector<Spray> spray;
    for (const auto& drop : wave.drops) {
        const int column = static_cast<int>(drop.x);
        const float t = time - wave.delay[column] - drop.launch;
        if (t <= 0 || t >= kFlight) {
            continue;
        }
        const float y = -kSurfTop +
                        (wave.reach[column] + kSurfTop) * wave.Run(drop.launch) +
                        drop.speed * t * 46;
        spray.push_back({drop.x + t * 30 * unit, y * unit, drop.radius * unit,
                         (1 - t / kFlight) * 0.9f *
                             (y < kSurfHeight ? 1 - wave.quiet[column] : 1)});
        bottom = std::max(bottom, y + drop.radius + 1);
    }

    frame.rows = std::clamp(static_cast<int>(bottom * unit) + 1, 0, stage.height);
    if (bottom <= 0) {
        frame.rows = 0;
        return false;
    }
    static const bool fast = SurfHasFast();
    (fast ? DrawSurfRowsFast : DrawSurfRowsAnywhere)(stage, wave, frame.rows,
                                                     frame.pixels.data());

    for (const auto& drop : spray) {
        const int x0 = std::max(static_cast<int>(drop.x - drop.radius - 1), 0);
        const int x1 =
            std::min(static_cast<int>(drop.x + drop.radius + 2), stage.width);
        const int y0 = std::max(static_cast<int>(drop.y - drop.radius - 1), 0);
        const int y1 =
            std::min(static_cast<int>(drop.y + drop.radius + 2), frame.rows);
        for (int y = y0; y < y1; y++) {
            for (int x = x0; x < x1; x++) {
                const float dx = x + 0.5f - drop.x;
                const float dy = y + 0.5f - drop.y;
                const float alpha =
                    SurfClamp(drop.radius - std::sqrt(dx * dx + dy * dy) +
                              0.5f) *
                    drop.alpha;
                if (alpha <= 0) {
                    continue;
                }
                UINT32& pixel =
                    frame.pixels[static_cast<size_t>(y) * stage.width + x];
                auto mix = [&](int shift, float color) {
                    const float value =
                        ((pixel >> shift) & 0xFF) * (1 - alpha) +
                        color * 255 * alpha + 0.5f;
                    return static_cast<UINT32>(value) << shift;
                };
                pixel = mix(0, 1.0f) | mix(8, 0.985f) | mix(16, 0.965f) |
                        mix(24, 1.0f);
            }
        }
    }
    return true;
}

// A picture that fills the taskbar all the time, below the icons and the text.
// The parts below belong to one display and are only used by the wave thread.

// How the taskbar looks now, in pixels. Width, height and below stay the same
// as long as a skin lives; the rest may change from one frame to the next.
struct SkinView {
    int width = 0;
    int height = 0;  // rows of the taskbar
    int below = 0;   // rows below it a skin may use as well, often 0
    std::vector<float> calm;  // per column, 1 where text sits
    // The taskbar is at the lower edge of the screen and the rows "below" it are
    // above it. Row 0 is the one at the edge of the screen then, too: the host
    // turns the finished picture upside down. Things seen from above need not
    // care, everything with an upright has to be drawn the other way round.
    bool up = false;
    // How often something happens, not how fast it moves: 1 is the usual, 0.6
    // quiet and 1.6 lively. Stays the same as long as a skin lives.
    float pace = 1;
};

class Skin {
public:
    virtual ~Skin() = default;
    virtual int FramesPerSecond() const { return 30; }
    // time: seconds this skin has been running, starts at 0 and stands still
    // while nobody can see it, so it never jumps. Fills frame.pixels, width *
    // (height + below) of them, and sets frame.rows to at least height; rows
    // from there on are not shown. The frame still holds one of the last frames.
    virtual void Draw(double time, const SkinView& view, SurfFrame& frame) = 0;
};

// Northern lights that hang from the top edge of the screen. A curtain is a
// folded ribbon: points along it carry light, which is dropped at its hem and
// then smeared upwards column by column with three lengths of decay. That gives
// the mint hem, the green body and the violet top. Lengths are in units of 1/60
// of the taskbar height unless they are called pixels, times in seconds.
//
// Below the taskbar the lights shine on the window there. Now and then some
// curtains hang down over it as a clear veil, and more rarely the whole sky
// comes down with them.
//
// With the taskbar at the lower edge of the screen the window is above. There
// the hems stay low, the rays grow up out of the taskbar instead, and the night
// rises behind them.
constexpr float kAuroraTau = 6.2831853f;
constexpr float kAuroraEdge = 60;    // lower edge of the taskbar
constexpr float kAuroraDeep = 9;     // the hems reach this far below it
constexpr float kAuroraDrop = 76;    // and this far when they hang down
constexpr float kAuroraLit = 56;     // the light on the window ends there
constexpr float kAuroraFoot = 30;    // rays are stored where they cross this
constexpr float kAuroraLean = 0.25f; // most a ray leans, sideways per down
constexpr float kAuroraStep = 0.35f; // pixels from point to point
constexpr int kAuroraTable = 8192;   // entries of the smooth noise
constexpr int kAuroraCell = 16;      // entries per cell of it
constexpr int kAuroraRays = 16384;   // entries of the rays, two per unit
constexpr int kAuroraGrain = 8192;   // pixels of the fine rays
constexpr int kAuroraDither = 64;
constexpr int kAuroraPulses = 4;     // waves of light one curtain can carry
constexpr int kAuroraEdgeCells = 8;  // coarse cells beside the wide rows

struct AuroraColor {
    float b;
    float g;
    float r;
};
constexpr AuroraColor kAuroraMint = {0.80f, 1.0f, 0.62f};
constexpr AuroraColor kAuroraGreen = {0.50f, 0.86f, 0.06f};
constexpr AuroraColor kAuroraTeal = {0.66f, 0.55f, 0.03f};
constexpr AuroraColor kAuroraViolet = {0.86f, 0.22f, 0.40f};
constexpr AuroraColor kAuroraTip = {0.86f, 0.34f, 0.36f};
constexpr AuroraColor kAuroraPink = {0.62f, 0.26f, 1.0f};
constexpr AuroraColor kAuroraNight = {0.10f, 0.045f, 0.02f};
// How much of the wallpaper it hides. With less a light one makes it grey.
constexpr float kAuroraDark = 0.95f;
// Where the sky ends over a window. Black would look like dirt on a white one.
constexpr AuroraColor kAuroraRim = {0.33f, 0.42f, 0.03f};
// The same for a sky that rises, where the rays are faint already: dusk.
constexpr AuroraColor kAuroraDusk = {0.80f, 0.36f, 0.16f};

// A number from 0 to 1 for each place of an endless table.
inline float AuroraHash(UINT32 row, long long column) {
    UINT32 z = row * 0x9E3779B9u + static_cast<UINT32>(column) * 0x85EBCA6Bu +
               static_cast<UINT32>(column >> 32) * 0xC2B2AE35u + 0x3C6EF372u;
    z = (z ^ (z >> 16)) * 0x7FEB352Du;
    z = (z ^ (z >> 15)) * 0x846CA68Bu;
    return ((z ^ (z >> 16)) >> 8) / 16777216.0f;
}

// Smooth noise from 0 to 1 that never repeats.
inline float AuroraNoise(UINT32 row, double at) {
    const double whole = std::floor(at);
    const auto column = static_cast<long long>(whole);
    const float f = static_cast<float>(at - whole);
    const float from = AuroraHash(row, column);
    return from +
           (AuroraHash(row, column + 1) - from) * (f * f * (3 - 2 * f));
}

inline float AuroraMix(float from, float to, float part) {
    return from + (to - from) * part;
}

// The light of a point. Taller rows gather that of the hem from more rows.
inline float AuroraEven(float unit) {
    return 1.769f * (1 - std::exp(-1 / (1.2f * unit)));
}

// One fold of a curtain at the time of a frame.
struct AuroraBend {
    float turn;    // radians per unit
    float phase;
    float wide;    // moves the points along the strip
    float high;    // and up and down
    float offset;  // in the noise that makes it stronger and weaker
};

// A wave of light that runs through a curtain.
struct AuroraPulse {
    float center;
    float narrow;  // 1 / width
    float power;
};

// All that the painting needs to know about a curtain. The offsets are places
// in the tables, high enough to stay above 0 everywhere.
struct AuroraRibbon {
    float edge[4];  // left end, full, still full, right end
    float shift;
    float base;
    float power;
    AuroraBend bend[3];
    float warp;
    float sway;
    float slow;
    float breath;
    float rays[2];
    float patches[2];
    float weight[2];
    float contrast;
    int pulses;
    AuroraPulse pulse[kAuroraPulses];
};

// A pattern that is the mix of two others. Each gets a new place in its table
// while the other one is seen alone, so it changes for ever and never jumps.
struct AuroraBlend {
    double turn = 0;
    float life = 11;
    float weight[2] = {};
    double at[2] = {};
    double patch[2] = {};
};

// Curtains that hang down over the window for a while, or rise over it, one
// place after the other.
struct AuroraDrop {
    bool on = false;
    bool sky = false;   // with the night behind them
    float age = 0;
    float rest = 0;     // seconds until its end
    float from = 0;
    float pace = 0;     // seconds per unit, below 0 to the left
    float hold = 3;
    float lift = 0;     // how much of the way the hems rise, if they do
    float left = 0;
    float right = 0;
    float shallow = 0;
    float deep = 0;
    float at[2] = {};   // in the noise that makes it uneven
};
constexpr float kAuroraSink = 2.6f;  // seconds to come down
constexpr float kAuroraLift = 3.6f;  // and to go back
constexpr float kAuroraSide = 110;   // units a veil needs to begin

struct AuroraScene {
    int width = 0;
    int height = 0;
    int below = 0;
    float unit = 1;
    // All rows are counted from the top of the picture as it is seen. With the
    // taskbar at the lower edge of the screen the window comes first.
    bool up = false;
    int top = 0;  // first row of the taskbar

    // Light is gathered at the foot of its ray, in rows that are wider than
    // the taskbar on both sides.
    int pad = 0;
    int stride = 0;
    int sourceRows = 0;
    std::vector<float> source;
    std::vector<float> flare;   // the same light for the rays below the hem
    std::vector<float> shine;   // those rays, all rows
    int flareFrom = 0;
    int flareTo = 0;
    int first = 0;              // first and last row with a hem
    int lowest = -1;
    int touched = 0;            // rows of the light that are not empty
    int untouched = 0;          // and the empty ones before them

    std::vector<float> smooth;  // tables
    std::vector<float> rays;
    std::vector<float> grain;
    std::vector<float> dither;

    std::vector<AuroraRibbon> ribbons;
    float grainWeight[2] = {};
    float grainAt[2] = {};
    float quickWeight[2] = {};
    float quickAt[2] = {};
    float violet = 1;
    float teal = 0;
    float violetAt = 0;
    float leanAt = 0;

    std::vector<float> dim;     // per column of the taskbar
    std::vector<float> lean;    // for each block of eight columns
    std::vector<float> texture; // the rest per column of the wide rows
    std::vector<float> purple;
    std::vector<float> decay;
    std::vector<float> gather;
    std::vector<float> blush;
    std::vector<float> falling;
    std::vector<float> ending;  // the row where a ray has faded, per column
    std::vector<float> state;   // eight rows of columns
    std::vector<float> nodes;   // six values for each eighth point
    int nodeRoom = 0;

    // The wide glow is worked out in coarse cells.
    int cell = 8;
    int coarseColumns = 0;
    int coarseStride = 0;
    int coarseRows = 0;
    std::vector<float> coarse;       // the light once more
    std::vector<float> coarseState;
    std::vector<float> glow;         // curtains, then rays
    std::vector<float> glowWide;     // stretched to all columns
    std::vector<float> ramp;
    bool flaring = false;
    float least = 0;            // light below this is not shown down there

    AuroraDrop drop;
    float room = kAuroraDeep;   // how far below the edge a hem may be
    std::vector<float> hang;    // how far the curtains hang down, per column
                                // of the wide rows
    std::vector<float> sky;     // two sums per coarse cell and what they give
    std::vector<float> skyPart; // per column, how much of the sky is there
    std::vector<float> skyEnd;  // and the pixel row where it ends
    std::vector<float> hem;     // light near the lower edge, three colours
    std::vector<float> cells;
    std::vector<float> under;   // what of it shines on the window

    // Only for rays that grow up over a window, per column of the wide rows.
    std::vector<float> middle;    // how much of the light is left a row higher
    std::vector<float> remote;
    std::vector<float> rayFull;   // units above the edge where they get fainter
    std::vector<float> rayFade;   // 1 / units until they are gone
};
constexpr int kAuroraSkyCells = 4;  // beside the taskbar

// The row of the picture as it is seen in the frame. The host turns that upside
// down if the taskbar is at the lower edge.
SURF_INLINE int AuroraRow(const AuroraScene& scene, int y) {
    return scene.up ? scene.height + scene.below - 1 - y : y;
}

SURF_INLINE Float8 AuroraSteps() {
    return {0, 1, 2, 3, 4, 5, 6, 7};
}

SURF_INLINE void AuroraSave(float* to, Float8 value) {
    __builtin_memcpy(to, &value, sizeof(value));
}

SURF_INLINE Float8 AuroraFloor(Float8 value) {
    return __builtin_elementwise_floor(value);
}

SURF_INLINE Float8 AuroraAbs(Float8 value) {
    return SurfMax(value, -value);
}

SURF_INLINE Float8 AuroraSin(Float8 value) {
    const Float8 turns = AuroraFloor(value * 0.318309886f + 0.5f);
    const Float8 r = value - turns * 3.14159265f;
    const Float8 z = r * r;
    const Float8 sine =
        r * (1.0f + z * (-0.16666654f +
                         z * (0.0083321608f + z * -0.00019515296f)));
    return (__builtin_convertvector(turns, Int8) & 1) == 0 ? sine : -sine;
}

SURF_INLINE float AuroraSum(Float8 value) {
    float part[8];
    __builtin_memcpy(part, &value, sizeof(part));
    return part[0] + part[1] + part[2] + part[3] + part[4] + part[5] +
           part[6] + part[7];
}

// Between the entries of a table that ends with its first entry again. The
// places are above 0, entries has one bit set.
SURF_INLINE Float8 AuroraLook(const float* table, int entries, Float8 at) {
    const Int8 whole = __builtin_convertvector(at, Int8);
    const Float8 part = at - __builtin_convertvector(whole, Float8);
    const Int8 index = whole & (entries - 1);
    int from[8];
    __builtin_memcpy(from, &index, sizeof(from));
    const float left[8] = {table[from[0]], table[from[1]], table[from[2]],
                           table[from[3]], table[from[4]], table[from[5]],
                           table[from[6]], table[from[7]]};
    const float right[8] = {
        table[from[0] + 1], table[from[1] + 1], table[from[2] + 1],
        table[from[3] + 1], table[from[4] + 1], table[from[5] + 1],
        table[from[6] + 1], table[from[7] + 1]};
    const Float8 a = SurfLoad(left);
    return a + (SurfLoad(right) - a) * part;
}

SURF_INLINE Float8 AuroraSmooth(const AuroraScene& scene, Float8 at) {
    return AuroraLook(scene.smooth.data(), kAuroraTable, at);
}

// The mix of two places of the fine rays for all columns, 0 to 1.
SURF_INLINE void SpreadAuroraGrain(const AuroraScene& scene,
                                   const float* weight,
                                   const float* at,
                                   int from,
                                   int to,
                                   float* out) {
    const float* const table = scene.grain.data();
    int whole[2];
    float part[2];
    for (int j = 0; j < 2; j++) {
        whole[j] = static_cast<int>(at[j]);
        part[j] = at[j] - whole[j];
    }
    for (int x = from; x < to; x += 8) {
        Float8 sum = 0.0f;
        for (int j = 0; j < 2; j++) {
            const float* const place =
                table + ((whole[j] + x) & (kAuroraGrain - 1));
            const Float8 a = SurfLoad(place);
            sum += weight[j] * (a + (SurfLoad(place + 1) - a) * part[j]);
        }
        AuroraSave(out + x, sum);
    }
}

// How many units the curtains hang down at x.
SURF_INLINE Float8 AuroraHang(const AuroraScene& scene, Float8 x) {
    const AuroraDrop& drop = scene.drop;
    const float cells = kAuroraCell;
    const Float8 age =
        drop.age - SurfMax((x - drop.from) * drop.pace, 0.0f);
    const Float8 down =
        SurfStep8(0.0f, 1 / kAuroraSink, age) *
        (1.0f - SurfStep8(kAuroraSink + drop.hold, 1 / kAuroraLift, age));
    const Float8 inside =
        SurfStep8(drop.left, 1 / kAuroraSide, x) *
        (1.0f - SurfStep8(drop.right - kAuroraSide, 1 / kAuroraSide, x));
    const Float8 uneven =
        0.62f * AuroraSmooth(scene, x * (cells / 230) + drop.at[0]) +
        0.38f * AuroraSmooth(scene, x * (cells / 125) + drop.at[1]);
    return down * inside *
           (drop.shallow + drop.deep * SurfStep8(0.18f, 1 / 0.64f, uneven));
}

// Drops the light of one curtain at its hem.
SURF_INLINE void HangAurora(AuroraScene& scene, const AuroraRibbon& ribbon) {
    const float unit = scene.unit;
    const float perPixel = 1 / unit;
    const float from = ribbon.edge[0];
    // Six values for each eighth point, straight lines between them.
    const float apart = 8 * kAuroraStep * perPixel;
    const int count = std::min(
        static_cast<int>((ribbon.edge[3] - from) / apart) + 2,
        scene.nodeRoom - 8);
    float* const nodeX = scene.nodes.data();
    float* const nodeY = nodeX + scene.nodeRoom;
    float* const nodeA = nodeY + scene.nodeRoom;
    float* const nodeB = nodeA + scene.nodeRoom;
    float* const nodeP = nodeB + scene.nodeRoom;
    const float cells = kAuroraCell;
    // At the lower edge of the screen they stay in sight.
    const float slack = scene.up ? 19 : 6;
    const float top = static_cast<float>(scene.top);
    const Float8 riseLeft =
        1 / std::max(ribbon.edge[1] - ribbon.edge[0], 1.0f);
    const Float8 riseRight =
        1 / std::max(ribbon.edge[3] - ribbon.edge[2], 1.0f);
    for (int i = 0; i < count; i += 8) {
        const Float8 s = from + (static_cast<float>(i) + AuroraSteps()) * apart;
        const Float8 bent =
            s + 80 * (AuroraSmooth(scene, s * (cells / 330) + ribbon.warp) -
                      0.5f);
        Float8 x = s + ribbon.shift;
        Float8 y =
            ribbon.base +
            9 * (AuroraSmooth(scene, s * (cells / 280) + ribbon.sway) - 0.5f);
        for (const auto& bend : ribbon.bend) {
            const Float8 angle = bent * bend.turn + bend.phase;
            const Float8 strong =
                0.45f + 1.0f * AuroraSmooth(scene, s * (cells / 230) +
                                                       bend.offset);
            x += bend.wide * strong * AuroraSin(angle);
            y += bend.high * strong * AuroraSin(angle + (0.5f + 1.5707963f));
        }
        // A hem that would sink too far slows down.
        const Float8 deep = SurfMax(y - (kAuroraEdge - slack), 0.0f);
        y += deep / (1.0f + deep * (1 / 14.0f)) - deep;
        // The first point of light must not be above the first row.
        y = SurfMax(y, std::max(1.0f, 0.5f * perPixel));
        Float8 bright = 1.0f;
        if (scene.drop.on) {
            const Float8 down = AuroraHang(scene, x);
            if (scene.up) {
                y -= down * scene.drop.lift;
            } else {
                // The lowest ones slow down, a hem cut off would be a straight
                // line.
                const float most = kAuroraEdge + scene.room;
                y += down;
                const Float8 over = SurfMax(y - (most - 16), 0.0f);
                y += over / (1.0f + over * (1 / 16.0f)) - over;
            }
            bright += down * (0.7f / kAuroraDrop);
        }

        const Float8 slow =
            AuroraSmooth(scene, s * (cells / 190) + ribbon.slow);
        const Float8 light =
            bright * ribbon.power *
            SurfStep8(ribbon.edge[0], riseLeft, s) *
            (1.0f - SurfStep8(ribbon.edge[2], riseRight, s)) *
            (0.72f + 0.28f * AuroraSin(ribbon.breath + 7.0f * slow));
        const Float8 patchA =
            0.35f + 1.1f * AuroraSmooth(scene, s * (cells / 70) +
                                                   ribbon.patches[0]);
        const Float8 patchB =
            0.35f + 1.1f * AuroraSmooth(scene, s * (cells / 70) +
                                                   ribbon.patches[1]);
        Float8 pulse = 0.0f;
        for (int k = 0; k < ribbon.pulses; k++) {
            const Float8 away =
                (x - ribbon.pulse[k].center) * ribbon.pulse[k].narrow;
            pulse += ribbon.pulse[k].power * SurfExp8(-away * away);
        }
        AuroraSave(nodeX + i, x * unit);
        AuroraSave(nodeY + i, y * unit + top);
        AuroraSave(nodeA + i, light * patchA * ribbon.weight[0]);
        AuroraSave(nodeB + i, light * patchB * ribbon.weight[1]);
        AuroraSave(nodeP + i, SurfMin(pulse, 1.3f));
    }

    // A fold seen edge on gathers many points. It shall be brighter than the
    // rest, but only a little.
    float slope = 0;
    for (int i = 0; i + 1 < count; i++) {
        const float next = (nodeX[i + 1] - nodeX[i]) * (1 / (8 * kAuroraStep));
        const float both = i == 0 ? next : (slope + next) * 0.5f;
        slope = next;
        const float fold =
            std::sqrt(std::min(std::abs(both) + 0.15f, 1.25f)) *
            (1 + 1.5f * nodeP[i]) * kAuroraStep;
        nodeA[i] *= fold;
        nodeB[i] *= fold;
    }
    if (scene.drop.on && scene.drop.sky) {
        // The sky ends where the light does. The lowest hem counts most, if it
        // hangs down.
        const int columns = static_cast<int>(scene.sky.size() / 4);
        float* const sum = scene.sky.data();
        for (int i = 0; i + 1 < count; i++) {
            const float at = nodeX[i] / scene.cell + kAuroraSkyCells;
            if (!(at >= 0 && at < columns)) {
                continue;
            }
            const float light = nodeA[i] + nodeB[i];
            const int column = static_cast<int>(at);
            if (scene.up) {
                sum[column] += light;
                continue;
            }
            const float share =
                light *
                std::exp((nodeY[i] * perPixel - kAuroraEdge) * (1 / 10.0f));
            sum[column] += share;
            sum[columns + column] += share * nodeY[i];
        }
    }

    const int stride = scene.stride;
    const float pad = static_cast<float>(scene.pad) - 0.5f;
    const float first = 9;
    const float last = static_cast<float>(stride - 11);
    const float deepest = static_cast<float>(scene.sourceRows) - 1.6f;
    const float foot = kAuroraFoot * unit + top;
    const float perCell = 1.0f / scene.cell;
    const Float8 mean = 0.55f * (1 - ribbon.contrast);
    float* const source = scene.source.data();
    float* const flare = scene.flare.data();
    float* const coarse = scene.coarse.data();
    float upper = static_cast<float>(scene.first);
    float bottom = 0;
    for (int i = 0; i + 2 < count; i++) {
        if (nodeA[i] + nodeB[i] + nodeA[i + 1] + nodeB[i + 1] < 1e-4f) {
            continue;
        }
        const float x0 = nodeX[i];
        const float x1 = nodeX[i + 1];
        if (std::max(x0, x1) < -pad + first ||
            std::min(x0, x1) > last - pad) {
            continue;
        }
        const float s0 = from + i * apart;
        const int block =
            std::clamp(static_cast<int>(x0) / 8, 0, scene.width / 8);
        const float lean = scene.lean[block] +
                           (scene.lean[block + 1] - scene.lean[block]) *
                               SurfClamp(x0 * 0.125f - block);
        upper = std::min(upper, std::min(nodeY[i], nodeY[i + 1]) - 1);
        bottom = std::max(bottom, std::max(nodeY[i], nodeY[i + 1]));
        // Where a fold stretches the curtain it takes more points, or the hem
        // would fall apart into beads.
        const int pieces = std::clamp(
            static_cast<int>(std::abs(x1 - x0) * (1 / 5.6f)) + 1, 1, 8);
        for (int piece = 0; piece < pieces; piece++) {
            const Float8 part =
                (static_cast<float>(piece) + AuroraSteps() * 0.125f) /
                static_cast<float>(pieces);
            const Float8 s = s0 + part * apart;
            const Float8 rayA = AuroraLook(scene.rays.data(), kAuroraRays,
                                           s * 2.0f + ribbon.rays[0]);
            const Float8 rayB = AuroraLook(scene.rays.data(), kAuroraRays,
                                           s * 2.0f + ribbon.rays[1]);
            Float8 light =
                (nodeA[i] + (nodeA[i + 1] - nodeA[i]) * part) *
                    (mean + rayA * ribbon.contrast) +
                (nodeB[i] + (nodeB[i + 1] - nodeB[i]) * part) *
                    (mean + rayB * ribbon.contrast);
            light /= static_cast<float>(pieces);
            const Float8 y = SurfMin(
                nodeY[i] + (nodeY[i + 1] - nodeY[i]) * part - 0.5f, deepest);
            const Float8 x = SurfMin(
                SurfMax(x0 + (x1 - x0) * part - lean * (y - foot) + pad, first),
                last);
            const Int8 column = __builtin_convertvector(x, Int8);
            const Int8 row = __builtin_convertvector(y, Int8);
            const Float8 right =
                light * (x - __builtin_convertvector(column, Float8));
            const Float8 left = light - right;
            const Float8 low = y - __builtin_convertvector(row, Float8);
            float leftLow[8], leftHigh[8], rightLow[8], rightHigh[8];
            int place[8];
            const Float8 a = left * low;
            const Float8 b = right * low;
            AuroraSave(leftLow, a);
            AuroraSave(leftHigh, left - a);
            AuroraSave(rightLow, b);
            AuroraSave(rightHigh, right - b);
            const Int8 at = row * stride + column;
            __builtin_memcpy(place, &at, sizeof(place));
            for (int k = 0; k < 8; k++) {
                float* const cell = source + place[k];
                cell[0] += leftHigh[k];
                cell[1] += rightHigh[k];
                cell[stride] += leftLow[k];
                cell[stride + 1] += rightLow[k];
            }

            // Eight points are so close that one place is enough for the glow.
            const float sum = AuroraSum(light);
            const float across =
                (x0 + (x1 - x0) * (piece + 0.5f) / pieces -
                 lean * (nodeY[i] - foot) + pad) *
                    perCell -
                0.5f + kAuroraEdgeCells;
            const float inside = std::clamp(
                across, 0.0f, static_cast<float>(scene.coarseColumns - 2));
            const int slot = static_cast<int>(inside);
            float* const cell =
                coarse +
                static_cast<size_t>(std::clamp(static_cast<int>(nodeY[i]),
                                               0, scene.sourceRows - 1)) *
                    scene.coarseStride +
                slot;
            cell[0] += sum * (1 - (inside - slot));
            cell[1] += sum * (inside - slot);

            const float pulse = (nodeP[i] + nodeP[i + 1]) * 0.5f;
            if (scene.flaring && pulse > 0.002f) {
                for (int k = 0; k < 8; k++) {
                    float* const cell = flare + place[k];
                    cell[0] += leftHigh[k] * pulse;
                    cell[1] += rightHigh[k] * pulse;
                    cell[stride] += leftLow[k] * pulse;
                    cell[stride + 1] += rightLow[k] * pulse;
                }
                const int close =
                    std::min(place[0] % stride, place[7] % stride);
                const int remote =
                    std::max(place[0] % stride, place[7] % stride);
                scene.flareFrom = std::min(scene.flareFrom, close - 8);
                scene.flareTo = std::max(scene.flareTo, remote + 10);
            }
        }
    }
    scene.first = std::max(static_cast<int>(upper), 0);
    scene.lowest =
        std::max(scene.lowest,
                 std::min(static_cast<int>(bottom) + 1, scene.sourceRows - 1));
}

// What the painting has to know about a wave that sends rays below the hem.
struct AuroraReach {
    float center;
    float narrow;
    float power;
    float grow;
    float pink;
};

SURF_INLINE void PrepareAurora(AuroraScene& scene) {
    const float perPixel = 1 / scene.unit;
    const float cells = kAuroraCell;
    // Rays are never quite upright and lean a little differently everywhere.
    for (int i = 0; i < static_cast<int>(scene.lean.size()); i += 8) {
        const Float8 x =
            (static_cast<float>(i) + AuroraSteps()) * (8 * perPixel);
        AuroraSave(&scene.lean[i],
                   (2 * kAuroraLean) *
                       (AuroraSmooth(scene, x * (cells / 560) + scene.leanAt) -
                        0.5f));
    }
    SpreadAuroraGrain(scene, scene.grainWeight, scene.grainAt, 0, scene.stride,
                      scene.texture.data());
    for (int x = 0; x < scene.stride; x += 8) {
        const Float8 place = static_cast<float>(x) + AuroraSteps();
        AuroraSave(&scene.texture[x],
                   0.64f + 0.72f * SurfLoad(&scene.texture[x]));
        AuroraSave(&scene.purple[x],
                   scene.violet *
                       (0.5f + 1.0f * AuroraSmooth(
                                          scene, place * (cells / 640 *
                                                          perPixel) +
                                                     scene.violetAt)));
    }
}

// Rows a ray needs to fade out over the window.
inline float AuroraRoom(const AuroraScene& scene) {
    return std::max(std::min(62 * scene.unit, scene.below * 0.7f), 1.0f);
}

// Rays that shoot from the hem over the window where a wave of light passes,
// each column with its own length.
SURF_INLINE void ShootAurora(AuroraScene& scene,
                             const std::vector<AuroraReach>& reaches,
                             int rows) {
    const float unit = scene.unit;
    const int stride = scene.stride;
    const int from = std::max(scene.flareFrom, 8) & ~7;
    const int to = std::min((scene.flareTo + 7) & ~7, stride - 8);
    scene.flareFrom = from;
    scene.flareTo = std::max(to, from);
    if (from >= to) {
        return;
    }
    const int last = scene.lowest;
    float* const gather = scene.gather.data();
    std::memset(gather + from, 0, (to - from) * sizeof(float));
    for (int y = 0; y <= last; y++) {
        const float* const line =
            &scene.flare[static_cast<size_t>(y) * stride];
        for (int x = from; x < to; x += 8) {
            AuroraSave(gather + x, SurfLoad(gather + x) + SurfLoad(line + x));
        }
    }
    // Not all of them end at the same height.
    const float room = AuroraRoom(scene);
    const Float8 perRoom = (scene.up ? 1 : -1) / room;
    // From the hem it is a longer way to a window above than to one below.
    const float least = scene.up ? 16 : 5;
    float* const quick = scene.decay.data();
    SpreadAuroraGrain(scene, scene.quickWeight, scene.quickAt, from, to, quick);
    for (int x = from; x < to; x += 8) {
        const Float8 place =
            (static_cast<float>(x - scene.pad) + AuroraSteps()) / unit;
        // Where waves meet each counts as much as it gives light, so that
        // nothing jumps when one of them ends.
        Float8 reached = 0.0f;
        Float8 pink = 0.0f;
        Float8 sum = 1e-6f;
        for (const auto& reach : reaches) {
            const Float8 away = (place - reach.center) * reach.narrow;
            const Float8 close = SurfExp8(-away * away);
            const Float8 share = reach.power * close + 1e-7f * reach.power;
            reached +=
                share * reach.grow * (0.4f + 0.6f * reach.power * close);
            pink += share * reach.pink * close;
            sum += share;
        }
        reached /= sum;
        pink /= sum;
        const Float8 ray = SurfLoad(quick + x);
        const Float8 length =
            (least +
             (12.0f + 62.0f * SurfStep8(0.25f, 1 / 0.55f, ray)) * reached) *
            unit;
        const Float8 even = 1.6f / (1.2f + SurfLoad(gather + x));
        AuroraSave(quick + x, SurfExp8(-1.0f / length));
        AuroraSave(gather + x,
                   even * 1.5f * SurfStep8(0.18f, 1 / 0.67f, ray));
        AuroraSave(&scene.blush[x], even * 2.2f * SurfMin(pink, 1.0f));
        AuroraSave(&scene.falling[x], 0.0f);
        const Float8 longer = SurfStep8(0.3f, 1 / 0.45f, ray);
        AuroraSave(&scene.ending[x],
                   scene.up ? 1.0f + room * 0.32f * (1.0f - longer)
                            : rows - 1.0f - room * 0.32f * (1.0f - longer));
    }

    for (int i = 0; i < rows; i++) {
        const int y = scene.up ? rows - 1 - i : i;
        float* const line = &scene.shine[static_cast<size_t>(y) * stride];
        const float* const light =
            y < scene.sourceRows
                ? &scene.flare[static_cast<size_t>(y) * stride]
                : nullptr;
        const bool window = scene.up ? y < scene.top : y >= scene.height;
        for (int x = from; x < to; x += 8) {
            Float8 ray = SurfLoad(&scene.falling[x]) * SurfLoad(quick + x);
            if (light) {
                ray += SurfLoad(light + x) * SurfLoad(gather + x);
            }
            AuroraSave(&scene.falling[x], ray);
            if (window) {
                ray *= SurfStep8(SurfLoad(&scene.ending[x]), perRoom,
                                 y + 0.5f);
            }
            AuroraSave(line + x, ray);
        }
        // What an earlier frame has left beside them.
        line[from - 1] = line[to] = 0;
    }
    // The pink edge takes the place of the light it comes from. It lies below
    // the hem, wherever the rays go.
    const Float8 fading = std::exp(-1 / (4.2f * unit));
    for (int y = 0; y < std::min(rows, scene.sourceRows); y++) {
        float* const light = &scene.flare[static_cast<size_t>(y) * stride];
        for (int x = from; x < to; x += 8) {
            Float8 blush = SurfLoad(light + x) * SurfLoad(&scene.blush[x]);
            if (y > 0) {
                blush += SurfLoad(light - stride + x) * fading;
            }
            AuroraSave(light + x, blush);
        }
    }
}

// The wide glow around everything bright, in coarse cells.
SURF_INLINE void GlowAurora(AuroraScene& scene, int last, int rows) {
    const float unit = scene.unit;
    const int cell = scene.cell;
    const int stride = scene.coarseStride;
    const int columns = scene.coarseColumns;
    const size_t size = static_cast<size_t>(stride) * scene.coarseRows;
    float* const glow = scene.glow.data();
    std::memset(glow, 0, 2 * size * sizeof(float));
    float* const state = scene.coarseState.data();
    std::memset(state, 0, 3 * stride * sizeof(float));
    const Float8 close = std::exp(-1 / (3.2f * unit));
    const Float8 middle = std::exp(-1 / (12 * unit));
    const Float8 remote = std::exp(-1 / (34 * unit));
    // The light just below the hem, which is not smeared here, counts too.
    const float share = 1 / (1 - std::exp(-1 / (1.2f * unit))) / (cell * cell);
    for (int y = last; y >= 0; y--) {
        const float* const line =
            &scene.coarse[static_cast<size_t>(y) * stride];
        float* const out = glow + static_cast<size_t>(y / cell) * stride;
        for (int x = 0; x < columns; x += 8) {
            const Float8 light = SurfLoad(line + x) * share;
            const Float8 a = SurfLoad(state + x) * close + light;
            const Float8 b = SurfLoad(state + stride + x) * middle + light;
            const Float8 c = SurfLoad(state + 2 * stride + x) * remote + light;
            AuroraSave(state + x, a);
            AuroraSave(state + stride + x, b);
            AuroraSave(state + 2 * stride + x, c);
            const Float8 teal = SurfMax(c - 0.7f * b, 0.0f);
            const Float8 violet = SurfMax(c - 1.9f * b, 0.0f);
            const Float8 green = 0.2f * a + 0.241f * b + 0.0605f * teal +
                                 0.048f * violet;
            const Float8 blue = 0.16f * a + 0.14f * b + 0.0726f * teal +
                                0.189f * violet;
            AuroraSave(out + x, SurfLoad(out + x) + SurfMax(green, blue));
        }
    }
    const int planes = scene.flaring ? 2 : 1;
    if (scene.flaring) {
        for (int j = 0; j < scene.coarseRows; j++) {
            const int y = j * cell + cell / 2;
            if (y >= rows) {
                break;
            }
            const float* const line =
                &scene.shine[static_cast<size_t>(y) * scene.stride];
            const float part = 1.0f / cell;
            float* const out = glow + size + static_cast<size_t>(j) * stride +
                               kAuroraEdgeCells;
            for (int c = scene.flareFrom / cell;
                 c * cell < scene.flareTo; c++) {
                float sum = 0;
                for (int x = std::max(c * cell, scene.flareFrom);
                     x < std::min((c + 1) * cell, scene.flareTo); x++) {
                    sum += line[x];
                }
                out[c] = sum * part;
            }
        }
    }

    float weight[6];
    float all = 0;
    for (int k = 0; k < 6; k++) {
        weight[k] = std::exp(-(k / 2.2f) * (k / 2.2f) * 0.5f);
        all += k == 0 ? weight[k] : 2 * weight[k];
    }
    for (float& value : weight) {
        value /= all;
    }
    for (int plane = 0; plane < planes; plane++) {
        float* const map = glow + plane * size;
        // Down the columns into a second map, then along the rows.
        float* const other = scene.coarseState.data() + 3 * stride;
        for (int j = 0; j < scene.coarseRows; j++) {
            for (int x = 0; x < columns; x += 8) {
                Float8 sum = SurfLoad(map + j * stride + x) * weight[0];
                for (int k = 1; k < 6; k++) {
                    sum += weight[k] *
                           (SurfLoad(map + std::max(j - k, 0) * stride + x) +
                            SurfLoad(map +
                                     std::min(j + k, scene.coarseRows - 1) *
                                         stride +
                                     x));
                }
                AuroraSave(other + j * stride + x, sum);
            }
        }
        for (int j = 0; j < scene.coarseRows; j++) {
            const float* const line = other + j * stride;
            float* const wide = &scene.glowWide[
                (static_cast<size_t>(plane) * scene.coarseRows + j) *
                scene.stride];
            float* const out = map + j * stride;
            for (int x = kAuroraEdgeCells; x < columns; x += 8) {
                Float8 sum = SurfLoad(line + x) * weight[0];
                for (int k = 1; k < 6; k++) {
                    sum += weight[k] * (SurfLoad(line + x - k) +
                                        SurfLoad(line + x + k));
                }
                AuroraSave(out + x, sum);
            }
            const int half = cell / 2;
            for (int c = kAuroraEdgeCells; c + 1 < columns; c++) {
                const float a = out[c];
                const float step = out[c + 1] - a;
                float* const to =
                    wide + (c - kAuroraEdgeCells) * cell + half;
                if (cell == 8) {
                    AuroraSave(to, a + step * SurfLoad(scene.ramp.data()));
                    continue;
                }
                for (int k = 0; k < cell; k++) {
                    to[k] = a + step * scene.ramp[k];
                }
            }
        }
    }
}

// Evens out values with three passes over their neighbours. Both have room for
// size of them.
SURF_INLINE void SmoothAurora(float* values, float* other, int size, int reach) {
    for (int pass = 0; pass < 3; pass++) {
        for (int i = 0; i < size; i++) {
            float sum = 0;
            for (int k = -reach; k <= reach; k++) {
                sum += values[std::clamp(i + k, 0, size - 1)];
            }
            other[i] = sum / (2 * reach + 1);
        }
        std::copy_n(other, size, values);
    }
}

// Where the sky that rises over a window is, for each column. It is higher
// where there is light, and the rays go on above it.
SURF_INLINE void RaiseAuroraSky(AuroraScene& scene) {
    const int columns = static_cast<int>(scene.sky.size() / 4);
    float* const sum = scene.sky.data();
    SmoothAurora(sum, sum + columns, columns, 4);
    // A curtain has a point for each eighth step.
    const float usual = AuroraEven(scene.unit) * scene.cell / 8;
    for (int x = 0; x < scene.width; x++) {
        const float at =
            (x + 0.5f) / scene.cell + (kAuroraSkyCells - 0.5f);
        const int c = std::min(static_cast<int>(at), columns - 2);
        const float light = AuroraMix(sum[c], sum[c + 1], at - c);
        const float rise = scene.hang[x + scene.pad];
        scene.skyPart[x] = SurfStep(0, 11, rise);
        scene.skyEnd[x] =
            scene.top - rise * scene.unit *
                            (0.38f + 0.52f * light / (light + 0.5f * usual));
    }
}

// Where the sky that hangs down is, for each column.
SURF_INLINE void SpreadAuroraSky(AuroraScene& scene) {
    const float unit = scene.unit;
    const int columns = static_cast<int>(scene.sky.size() / 4);
    float* const sum = scene.sky.data();
    // Between the curtains it comes down as well, or there would be holes.
    // Points of a curtain lie eight steps apart.
    const float even = 0.05f * scene.cell / (8 * kAuroraStep);
    for (int c = 0; c < columns; c++) {
        const int x = std::clamp((c - kAuroraSkyCells) * scene.cell, 0,
                                 scene.width - 1);
        const float y = kAuroraEdge - 15 + scene.hang[x + scene.pad];
        const float share =
            even * std::exp((y - kAuroraEdge) * (1 / 10.0f));
        sum[c] += share;
        sum[columns + c] += share * y * unit;
    }
    float* const part = sum + 2 * columns;
    float* const end = part + columns;
    for (int k = 0; k < 2; k++) {
        SmoothAurora(sum + k * columns, part, columns, 1);
    }
    for (int c = 0; c < columns; c++) {
        end[c] = sum[columns + c] / std::max(sum[c], 1e-9f);
        part[c] = SurfStep(kAuroraEdge - 5, kAuroraEdge + 6, end[c] / unit);
    }
    for (int x = 0; x < scene.width; x++) {
        const float at =
            (x + 0.5f) / scene.cell + (kAuroraSkyCells - 0.5f);
        const int c = std::min(static_cast<int>(at), columns - 2);
        const float low = at - c;
        scene.skyPart[x] = AuroraMix(part[c], part[c + 1], low);
        scene.skyEnd[x] = AuroraMix(end[c], end[c + 1], low);
    }
}

// Lets the rays of a row lean and turns light into a colour with alpha.
// Returns the highest alpha of a row over the window, 0 to 1.
template <int kTaps>
SURF_INLINE float WriteAurora(AuroraScene& scene,
                              int y,
                              int rows,
                              int from,
                              int to,
                              float share,
                              UINT32* line) {
    const int stride = scene.stride;
    const float unit = scene.unit;
    const float* const light = &scene.state[3 * stride];
    const float away = y - scene.top + 0.5f - kAuroraFoot * unit;
    const bool over = scene.up ? y >= scene.top : y < scene.height;
    const float night = over ? kAuroraDark : 0;
    float* const hem = scene.hem.data();
    const int apart = scene.width + 8;
    const bool sky = !over && scene.drop.on && scene.drop.sky;
    const float skySoft =
        scene.up ? std::min(40 * unit, 0.45f * scene.below) : 27 * unit;
    const AuroraColor& outer = scene.up ? kAuroraDusk : kAuroraRim;
    // Nothing of it may be left at the last row.
    const float skyLast =
        scene.up ? SurfStep(1, 1 + 0.6f * skySoft, y + 0.5f)
                 : SurfStep(rows - 1.0f, rows - 1.0f - 20 * unit, y + 0.5f);
    const float* const dither =
        &scene.dither[static_cast<size_t>(y % kAuroraDither) * kAuroraDither];
    Float8 most = 0.0f;
    for (int x = from & ~7; x < to; x += 8) {
        const float lean0 = -scene.lean[x / 8] * away;
        const float lean1 = -scene.lean[x / 8 + 1] * away;
        const float whole = std::floor(std::min(lean0, lean1));
        const Float8 part =
            lean0 - whole + (lean1 - lean0) * 0.125f * AuroraSteps();
        const float* const place =
            light + x + scene.pad + static_cast<int>(whole);
        Float8 b = 0.0f;
        Float8 g = 0.0f;
        Float8 r = 0.0f;
        for (int k = 0; k < kTaps; k++) {
            const Float8 weight =
                SurfMax(1.0f - AuroraAbs(part - static_cast<float>(k)), 0.0f);
            b += weight * SurfLoad(place + k);
            g += weight * SurfLoad(place + stride + k);
            r += weight * SurfLoad(place + 2 * stride + k);
        }
        const Float8 dim = SurfLoad(&scene.dim[x]);
        b *= dim;
        g *= dim;
        r *= dim;
        Float8 dark = 0.0f;
        if (!over) {
            // Ends at nothing, so that no row is shown without need.
            const Float8 all = SurfMax(SurfMax(b, g), r);
            Int8 seen = all > scene.least;
            if (sky) {
                const Float8 end = SurfLoad(&scene.skyEnd[x]);
                dark = skyLast * SurfLoad(&scene.skyPart[x]) *
                       (scene.up ? SurfStep8(end - 0.4f * skySoft, 1 / skySoft,
                                             y + 0.5f)
                                 : 1.0f - SurfStep8(end - 0.6f * skySoft,
                                                    1 / skySoft, y + 0.5f));
                seen |= dark > 0.004f;
            }
            if (!SurfAny(seen)) {
                std::memset(line + x, 0,
                            std::min(scene.width - x, 8) * sizeof(UINT32));
                continue;
            }
            const Float8 there =
                SurfStep8(scene.least, 1 / (scene.least * 3.5f), all);
            b *= there;
            g *= there;
            r *= there;
        }
        b = 1.0f - SurfExp8(b * -1.6f);
        g = 1.0f - SurfExp8(g * -1.6f);
        r = 1.0f - SurfExp8(r * -1.6f);
        Float8 a = SurfMax(SurfMax(b, g), r);
        if (over) {
            if (share > 0) {
                AuroraSave(hem + x, SurfLoad(hem + x) + share * b);
                AuroraSave(hem + apart + x,
                           SurfLoad(hem + apart + x) + share * g);
                AuroraSave(hem + 2 * apart + x,
                           SurfLoad(hem + 2 * apart + x) + share * r);
            }
            const Float8 rest = night * (1.0f - a);
            b += rest * kAuroraNight.b;
            g += rest * kAuroraNight.g;
            r += rest * kAuroraNight.r;
            a += rest;
        } else {
            // The window there may be white, where light alone would vanish:
            // cover it with the same colour, but deeper.
            const Float8 veil = 1.0f - SurfExp8(a * -3.8f);
            const Float8 tone = 0.6f / SurfMax(a, 0.001f);
            const Float8 veilB = veil * (b * tone + 0.02f);
            const Float8 veilG = veil * (g * tone + 0.02f);
            const Float8 veilR = veil * (r * tone + 0.02f);
            if (sky) {
                // Hides a little more than the strip does, whose wallpaper is
                // often darker than a window: no line shall be seen between.
                const Float8 rest =
                    (kAuroraDark + 0.03f * dark) * dark * (1.0f - a);
                Float8 rim = 1.0f - dark;
                rim *= 1.6f - 0.6f * rim;
                const Float8 skyB =
                    b + rest * (kAuroraNight.b +
                                (outer.b - kAuroraNight.b) * rim);
                const Float8 skyG =
                    g + rest * (kAuroraNight.g +
                                (outer.g - kAuroraNight.g) * rim);
                const Float8 skyR =
                    r + rest * (kAuroraNight.r +
                                (outer.r - kAuroraNight.r) * rim);
                b = veilB + (skyB - veilB) * dark;
                g = veilG + (skyG - veilG) * dark;
                r = veilR + (skyR - veilR) * dark;
                a = veil + (a + rest - veil) * dark;
            } else {
                b = veilB;
                g = veilG;
                r = veilR;
                a = veil;
            }
            most = SurfMax(most, a);
        }
        const Float8 grain = SurfLoad(dither + (x & (kAuroraDither - 1)));
        const Int8 out =
            __builtin_convertvector(b * 255.0f + grain, Int8) |
            __builtin_convertvector(g * 255.0f + grain, Int8) << 8 |
            __builtin_convertvector(r * 255.0f + grain, Int8) << 16 |
            __builtin_convertvector(a * 255.0f + grain, Int8) << 24;
        __builtin_memcpy(line + x, &out,
                         std::min(scene.width - x, 8) * sizeof(UINT32));
    }
    return __builtin_reduce_max(most);
}

// The lights shine on the window next to the taskbar. Adds that behind what is
// there already. Returns how many rows are to be shown.
SURF_INLINE int ShineAurora(AuroraScene& scene, int used, UINT32* pixels) {
    const float unit = scene.unit;
    const int width = scene.width;
    const int cell = scene.cell;
    const int size = width / cell + 1;
    const int apart = width + 8;
    const int lit =
        std::min(static_cast<int>(kAuroraLit * unit) + 1, scene.below);
    if (lit < 1) {
        return used;
    }
    // Close to the edge every hem has its own light, farther down they mix.
    float* const close = scene.cells.data();
    float* const wide = close + size;
    float* const other = wide + size;
    float most = 0;
    for (int k = 0; k < 3; k++) {
        const float* const hem = &scene.hem[static_cast<size_t>(k) * apart];
        for (int c = 0; c < size; c++) {
            const int from = std::min(c * cell, width - 1);
            const int to = std::min(from + cell, width);
            float sum = 0;
            for (int x = from; x < to; x++) {
                sum += hem[x];
            }
            wide[c] = sum / (to - from);
            most = std::max(most, wide[c]);
        }
        for (int c = 0; c < size; c++) {
            close[c] = 0.5f * wide[c] + 0.25f * (wide[std::max(c - 1, 0)] +
                                                 wide[std::min(c + 1, size - 1)]);
        }
        SmoothAurora(wide, other, size, 4);
        float* const nearby = &scene.under[static_cast<size_t>(2 * k) * apart];
        float* const remote = nearby + apart;
        for (int x = 0; x < width; x++) {
            const float at = std::max((x + 0.5f) / cell - 0.5f, 0.0f);
            const int c = std::min(static_cast<int>(at), size - 1);
            const int next = std::min(c + 1, size - 1);
            const float low = std::min(at - c, 1.0f);
            nearby[x] = AuroraMix(close[c], close[next], low);
            remote[x] = AuroraMix(wide[c], wide[next], low);
        }
    }
    if (most < 0.004f) {
        return used;
    }
    const float* const under = scene.under.data();
    for (int row = 0; row < lit; row++) {
        const int y = scene.up ? scene.top - 1 - row : scene.height + row;
        const float v = (row + 0.5f) / unit;
        const float fade =
            SurfStep(kAuroraLit, kAuroraLit / 2, v) *
            SurfStep(scene.below - 0.5f,
                     scene.below - 0.5f -
                         std::max(std::min(14 * unit, scene.below * 0.5f),
                                  0.5f),
                     row + 0.5f) *
            (scene.up ? 0.65f : 1.0f);  // the rays are there as well
        const Float8 near1 = fade * (1.5f * std::exp(-v / 7) +
                                     1.6f * std::exp(-v * v / 1.7f));
        const Float8 far1 = fade * 1.5f * std::exp(-v / 19);
        const float* const dither =
            &scene.dither[static_cast<size_t>(y % kAuroraDither) *
                          kAuroraDither];
        UINT32* const line =
            pixels + static_cast<size_t>(scene.height + row) * width;
        Float8 high = 0.0f;
        for (int x = 0; x < width; x += 8) {
            const Float8 b = SurfLoad(under + x) * near1 +
                             SurfLoad(under + apart + x) * far1;
            const Float8 g = SurfLoad(under + 2 * apart + x) * near1 +
                             SurfLoad(under + 3 * apart + x) * far1;
            const Float8 r = SurfLoad(under + 4 * apart + x) * near1 +
                             SurfLoad(under + 5 * apart + x) * far1;
            const Float8 top = SurfMax(SurfMax(b, g), r);
            const size_t bytes = std::min(width - x, 8) * sizeof(UINT32);
            Int8 there = 0;
            __builtin_memcpy(&there, line + x, bytes);
            const Float8 free =
                255.0f - __builtin_convertvector(there >> 24 & 255, Float8);
            const Float8 alpha = free * (1.0f - SurfExp8(top * -2.3f));
            const Float8 tone = 0.8f / SurfMax(top, 0.0001f);
            const Float8 grain = SurfLoad(dither + (x & (kAuroraDither - 1)));
            // No colour gets more than alpha, so nothing runs over.
            there += __builtin_convertvector(
                         alpha * (b * tone + 0.04f) + grain, Int8) |
                     __builtin_convertvector(
                         alpha * (g * tone + 0.04f) + grain, Int8) << 8 |
                     __builtin_convertvector(
                         alpha * (r * tone + 0.04f) + grain, Int8) << 16 |
                     __builtin_convertvector(alpha + grain, Int8) << 24;
            __builtin_memcpy(line + x, &there, bytes);
            high = SurfMax(high, alpha);
        }
        if (__builtin_reduce_max(high) > 1.2f) {
            used = std::max(used, scene.height + row + 1);
        }
    }
    return used;
}

// How far the rays reach up over the window, for each column. They grow where
// curtains hang down otherwise. Returns the highest, in units above the edge.
SURF_INLINE float RaiseAuroraRays(AuroraScene& scene) {
    const float unit = scene.unit;
    // Nothing may be left at the last row.
    const float most =
        std::clamp((scene.below - 1) / unit, 0.0f, kAuroraDrop + 14);
    const float slowing = 0.5f * most;
    Float8 highest = 0.0f;
    for (int x = 0; x < scene.stride; x += 8) {
        const Float8 rise = scene.drop.on ? SurfLoad(&scene.hang[x]) : 0.0f;
        const Float8 tall = 1.0f + rise * (1.5f / kAuroraDrop);
        AuroraSave(&scene.middle[x], SurfExp8(-1 / (12 * unit) / tall));
        AuroraSave(&scene.remote[x], SurfExp8(-1 / (34 * unit) / tall));
        // Not all of them end at the same height.
        const Float8 uneven = (SurfLoad(&scene.texture[x]) - 0.64f) / 0.72f;
        Float8 end = (22.0f + 1.9f * rise) * (0.25f + 1.2f * uneven) + 6.0f;
        const Float8 over = SurfMax(end - (most - slowing), 0.0f);
        end += over / (1.0f + over / std::max(slowing, 0.01f)) - over;
        end = SurfMax(end, 0.01f);
        AuroraSave(&scene.rayFull[x], 0.1f * end);
        AuroraSave(&scene.rayFade[x], 1 / 0.9f / end);
        // Farther up less than a hundredth of the light is left.
        highest = SurfMax(highest, 0.87f * end);
    }
    return __builtin_reduce_max(highest);
}

// What is left of the rays this far above the edge. They end like a breath, not
// with round tips.
SURF_INLINE Float8 AuroraFade(const AuroraScene& scene, int x, float above) {
    const Float8 left = 1.0f - SurfStep8(SurfLoad(&scene.rayFull[x]),
                                         SurfLoad(&scene.rayFade[x]), above);
    return left * left;
}

// Returns how many rows are to be shown.
SURF_INLINE int PaintAurora(AuroraScene& scene,
                            const std::vector<AuroraReach>& reaches,
                            UINT32* pixels) {
    const float unit = scene.unit;
    const int width = scene.width;
    const int stride = scene.stride;
    const int rows = scene.height + scene.below;
    const auto old = static_cast<size_t>(scene.touched - scene.untouched);
    std::memset(&scene.source[static_cast<size_t>(scene.untouched) * stride], 0,
                old * stride * sizeof(float));
    std::memset(&scene.coarse[static_cast<size_t>(scene.untouched) *
                              scene.coarseStride],
                0, old * scene.coarseStride * sizeof(float));
    std::memset(scene.hem.data(), 0, scene.hem.size() * sizeof(float));
    const bool hanging = scene.drop.on;
    if (hanging) {
        for (int x = 0; x < stride; x += 8) {
            AuroraSave(&scene.hang[x],
                       AuroraHang(scene, (static_cast<float>(x - scene.pad) +
                                          AuroraSteps()) /
                                             unit));
        }
        if (scene.drop.sky) {
            std::memset(scene.sky.data(), 0, scene.sky.size() * sizeof(float));
        }
    }
    if (scene.flareFrom < scene.flareTo) {
        for (int y = 0; y < scene.sourceRows; y++) {
            std::memset(&scene.flare[static_cast<size_t>(y) * stride +
                                     scene.flareFrom],
                        0, (scene.flareTo - scene.flareFrom) * sizeof(float));
        }
    }
    scene.flareFrom = stride;
    scene.flareTo = 0;
    scene.first = scene.sourceRows - 1;
    scene.lowest = 0;
    scene.flaring = !reaches.empty();
    // A curtain close to the edge should not need the rows below it all the
    // time, but where a wave shoots down its rays may end in the finest haze.
    float power = 0;
    for (const auto& reach : reaches) {
        power = std::max(power, reach.power);
    }
    if (hanging) {
        power = std::max(
            power, 0.2f * std::min(scene.drop.age, scene.drop.rest));
    }
    scene.least = AuroraMix(0.022f, 0.003f, SurfClamp(power * 4));
    PrepareAurora(scene);
    for (const auto& ribbon : scene.ribbons) {
        HangAurora(scene, ribbon);
    }
    if (scene.flaring) {
        ShootAurora(scene, reaches, rows);
        scene.flaring = scene.flareFrom < scene.flareTo;
    }
    if (hanging && scene.drop.sky) {
        if (scene.up) {
            RaiseAuroraSky(scene);
        } else {
            SpreadAuroraSky(scene);
        }
    }
    float highest = scene.up ? RaiseAuroraRays(scene) : 0;
    if (scene.up && hanging && scene.drop.sky) {
        // The night behind the rays may reach farther than they do.
        const float soft = 0.4f * std::min(40 * unit, 0.45f * scene.below);
        const float end = *std::min_element(
            scene.skyEnd.begin(), scene.skyEnd.begin() + scene.width);
        highest = std::max(highest, (scene.top - end + soft) / unit);
    }
    const int hem = scene.lowest;
    const int last = std::min(hem + static_cast<int>(6 * unit) + 1,
                              scene.sourceRows - 1);
    GlowAurora(scene, hem, rows);

    scene.touched = std::min(std::max(last, hem + 1) + 1, scene.sourceRows);
    scene.untouched = std::min(scene.first, scene.touched);

    const Float8 drop = std::exp(-1 / (1.2f * unit));
    for (int y = std::max(scene.first, 1); y <= last; y++) {
        float* const line = &scene.source[static_cast<size_t>(y) * stride];
        for (int x = 0; x < stride; x += 8) {
            AuroraSave(line + x, SurfLoad(line + x) +
                                     SurfLoad(line - stride + x) * drop);
        }
    }

    float* const state = scene.state.data();
    std::memset(state, 0, 3 * stride * sizeof(float));
    float* const rowB = state + 3 * stride;
    float* const rowG = rowB + stride;
    float* const rowR = rowG + stride;
    const Float8 close = std::exp(-1 / (3.2f * unit));
    const Float8 middle = std::exp(-1 / (12 * unit));
    const Float8 remote = std::exp(-1 / (34 * unit));
    const float body = SurfClamp(scene.teal) * 0.95f;
    const float bodyB = 0.28f * AuroraMix(kAuroraGreen.b, 0.76f, body);
    const float bodyG = 0.28f * AuroraMix(kAuroraGreen.g, 0.78f, body);
    const float bodyR = 0.28f * AuroraMix(kAuroraGreen.r, 0.05f, body);
    const float tealness = 0.11f * (1 + 0.8f * scene.teal);
    const float perCell = 1.0f / scene.cell;
    // Rows where light from the hems and the glow may still be seen.
    const int spill =
        scene.up
            ? std::max(scene.top - static_cast<int>(highest * unit) - 1, 0)
            : std::min(scene.height + static_cast<int>(
                                          (hanging ? 34 + scene.room : 34) *
                                          unit),
                       rows);
    // The light in the taskbar that shines on the window. Above, the hems are
    // farther away from it.
    const float reach = (scene.up ? 22 : 9) * unit;
    const int shining =
        scene.up ? scene.height : scene.height - scene.height / 2;
    float shares = 0;
    for (int row = shining - 1; row >= 0; row--) {
        shares += std::exp(-(row + 0.5f) / reach);
    }
    // How far those of a wave get sideways: by their lean and their glow.
    const int around = static_cast<int>(88 * unit) + 16;
    const int beside = static_cast<int>(40 * unit) + 16;
    int used = scene.height;
    for (int y = std::max(rows - 1, last); y >= 0; y--) {
        int from = 8;
        int to = stride - 8;
        const bool shown = y < rows;
        const bool outside = scene.up ? y < spill : y >= spill;
        const bool rare = outside && (scene.up || y > last);
        if (rare) {
            // Only the rays of a wave come here.
            from = std::max(scene.flareFrom - around - beside, 8) & ~7;
            to = std::min(scene.flareTo + around + beside, stride - 8);
        }
        UINT32* const out =
            shown ? pixels + static_cast<size_t>(AuroraRow(scene, y)) * width
                  : nullptr;
        if (shown && outside) {
            std::memset(out, 0, width * sizeof(UINT32));
        }
        if (from >= to || (rare && !scene.flaring)) {
            continue;
        }
        const float v = (y - scene.top + 0.5f) / unit;
        // Nothing may be left at the last row.
        const float soft =
            std::max(std::min(14 * unit, scene.below * 0.5f), 0.5f);
        const float edge =
            scene.below <= 0 ? 1
            : scene.up
                ? SurfStep(0.5f, 0.5f + soft, y + 0.5f)
                : SurfStep(rows - 0.5f, rows - 0.5f - soft, y + 0.5f);
        const Float8 fallen =
            std::exp(-std::max(v - kAuroraEdge, 0.0f) / 7) * edge;
        const bool window = scene.up ? v < 0 : y >= scene.height;
        const bool lower = hanging && window && !scene.up;
        const bool upper = window && scene.up;
        const float deep =
            scene.up ? SurfStep(20, -62, v)
                     : SurfStep(kAuroraEdge - 5, kAuroraEdge + 62, v);
        const float rayB = AuroraMix(kAuroraGreen.b, kAuroraTip.b, deep);
        const float rayG = AuroraMix(kAuroraGreen.g, kAuroraTip.g, deep);
        const float rayR = AuroraMix(kAuroraGreen.r, kAuroraTip.r, deep);
        const float place = std::max((y + 0.5f) * perCell - 0.5f, 0.0f);
        const int above =
            std::min(static_cast<int>(place), scene.coarseRows - 2);
        const float low = std::min(place - above, 1.0f);
        const float* const glow =
            &scene.glowWide[static_cast<size_t>(above) * stride];
        const float* const rayGlow =
            glow + static_cast<size_t>(scene.coarseRows) * stride;
        const float* const line =
            y <= last && !rare ? &scene.source[static_cast<size_t>(y) * stride]
                               : nullptr;
        const float* const shine =
            scene.flaring && shown
                ? &scene.shine[static_cast<size_t>(y) * stride]
                : nullptr;
        const float* const blush =
            shine && y < scene.sourceRows
                ? &scene.flare[static_cast<size_t>(y) * stride]
                : nullptr;
        Float8 high = 0.0f;
        for (int x = from; x < to; x += 8) {
            Float8 b = 0.0f;
            Float8 g = 0.0f;
            Float8 r = 0.0f;
            const Float8 fall =
                lower   ? edge * SurfExp8(SurfMin(kAuroraEdge - v +
                                                      SurfLoad(&scene.hang[x]),
                                                  0.0f) *
                                          (1 / 7.0f))
                : upper ? AuroraFade(scene, x, -v)
                        : fallen;
            if (line) {
                const float* const at = line + x;
                const Float8 hem0 = SurfLoad(at);
                const Float8 side1 = SurfLoad(at - 1) + SurfLoad(at + 1);
                const Float8 side2 = SurfLoad(at - 2) + SurfLoad(at + 2);
                const Float8 side3 = SurfLoad(at - 3) + SurfLoad(at + 3);
                const Float8 a1 = SurfLoad(state + x) * close + hem0;
                const Float8 a2 =
                    SurfLoad(state + stride + x) *
                        (scene.up ? SurfLoad(&scene.middle[x]) : middle) +
                    0.5f * hem0 + 0.25f * side1;
                const Float8 a3 =
                    SurfLoad(state + 2 * stride + x) *
                        (scene.up ? SurfLoad(&scene.remote[x]) : remote) +
                    (20.0f * hem0 + 15.0f * side1 + 6.0f * side2 + side3) *
                        (1 / 64.0f);
                AuroraSave(state + x, a1);
                AuroraSave(state + stride + x, a2);
                AuroraSave(state + 2 * stride + x, a3);
                const Float8 texture = SurfLoad(&scene.texture[x]);
                const Float8 green = a2 * texture;
                const Float8 wide = a3 * texture;
                const Float8 teal =
                    tealness * SurfMax(wide - 0.7f * green, 0.0f);
                const Float8 violet = 0.22f * SurfLoad(&scene.purple[x]) *
                                      SurfMax(wide - 1.9f * green, 0.0f);
                b = (0.2f * kAuroraMint.b) * a1 + bodyB * green +
                    kAuroraTeal.b * teal + kAuroraViolet.b * violet;
                g = (0.2f * kAuroraMint.g) * a1 + bodyG * green +
                    kAuroraTeal.g * teal + kAuroraViolet.g * violet;
                r = (0.2f * kAuroraMint.r) * a1 + bodyR * green +
                    kAuroraTeal.r * teal + kAuroraViolet.r * violet;
            }
            const Float8 hazeUpper = SurfLoad(glow + x);
            const Float8 haze =
                hazeUpper + (SurfLoad(glow + stride + x) - hazeUpper) * low;
            b = (b + haze * 0.348f) * fall;
            g = (g + haze * 0.423f) * fall;
            r = (r + haze * 0.027f) * fall;
            if (shine) {
                const Float8 rayUpper = SurfLoad(rayGlow + x);
                Float8 ray =
                    0.5f * (rayUpper +
                            (SurfLoad(rayGlow + stride + x) - rayUpper) * low);
                ray *= 0.62f * edge;
                if (x >= scene.flareFrom && x < scene.flareTo) {
                    ray += 0.31f * SurfLoad(shine + x) +
                           0.155f * (SurfLoad(shine + x - 1) +
                                     SurfLoad(shine + x + 1));
                    if (blush) {
                        const Float8 pink =
                            fall * (0.5f * SurfLoad(blush + x) +
                                    0.25f * (SurfLoad(blush + x - 1) +
                                             SurfLoad(blush + x + 1)));
                        // Green would turn it into white.
                        const Float8 less =
                            1.0f - 0.6f * SurfMin(pink * 1.6f, 1.0f);
                        b = b * less + kAuroraPink.b * pink;
                        g = g * less + kAuroraPink.g * pink;
                        r += kAuroraPink.r * pink;
                        ray *= less;
                    }
                }
                b += rayB * ray;
                g += rayG * ray;
                r += rayR * ray;
            }
            AuroraSave(rowB + x, b);
            AuroraSave(rowG + x, g);
            AuroraSave(rowR + x, r);
            high = SurfMax(high, SurfMax(SurfMax(b, g), r));
        }
        if (!shown) {
            continue;
        }
        if (!window) {
            const int row = scene.up ? y - scene.top : scene.height - 1 - y;
            const float share =
                row < shining && scene.below > 0
                    ? std::exp(-(row + 0.5f) / reach) / shares
                    : 0;
            WriteAurora<3>(scene, y, rows, 0, width, share, out);
            continue;
        }
        if (__builtin_reduce_max(high) <= scene.least &&
            !(hanging && scene.drop.sky)) {
            std::memset(out, 0, width * sizeof(UINT32));
            continue;
        }
        const int left =
            !rare
                ? 0
                : std::clamp(scene.flareFrom - scene.pad - around, 0, width) &
                      ~7;
        const int right =
            !rare
                ? width
                : std::clamp(scene.flareTo - scene.pad + around, left, width);
        const float most = WriteAurora<4>(scene, y, rows, left, right, 0, out);
        if (most > 1 / 255.0f) {
            used = std::max(used, AuroraRow(scene, y) + 1);
        }
    }
    return ShineAurora(scene, used, pixels);
}

SURF_FAST int PaintAuroraFast(
    AuroraScene& scene,
    const std::vector<AuroraReach>& reaches,
    UINT32* pixels) {
    return PaintAurora(scene, reaches, pixels);
}

int PaintAuroraAnywhere(AuroraScene& scene,
                        const std::vector<AuroraReach>& reaches,
                        UINT32* pixels) {
    return PaintAurora(scene, reaches, pixels);
}

// What the lights are like for a while. The skin glides from one to the next.
struct AuroraMood {
    float tempo;
    float fold;      // how much the curtains swing out
    float power;
    float contrast;  // of the rays
    float sink;      // units the hems hang lower
    float violet;
    float teal;
};
constexpr AuroraMood kAuroraArc = {0.50f, 0.38f, 1.05f, 0.70f, 5.0f, 1.0f, 0};
constexpr AuroraMood kAuroraFolds = {0.85f, 1.0f, 1.0f, 1.0f, 0, 1.0f, 0};
constexpr AuroraMood kAuroraLively = {1.35f, 1.12f, 1.2f, 1.1f, -1, 1.25f, 0};

// A curtain with its own life.
struct AuroraCurtain {
    UINT32 family;    // both halves of a curtain that split share it
    float edge[4];    // where its light begins and ends, along it
    float edgeGoal[4];
    float shift = 0;
    float drift = 0;  // units per second
    float driftGoal = 0;
    float base = 40;
    float baseGoal = 40;
    float power = 1;
    float fold = 1;
    float speed = 1;
    float speedGoal = 1;
    double born = 0;
    double end = 0;
    float rise = 10;  // seconds to come and to go
    float fall = 12;
    struct Fold {
        float length;
        float wide;
        float high;
        float rock;  // radians per second to and fro
        float turn;  // and onwards
        double phase;
        float offset;
    } folds[3];
    float warp;
    float sway;
    float slow;
    double breath;
    AuroraBlend rays;
};

struct AuroraWave {
    UINT32 family;  // 0 runs through all of them
    double start;
    float life;
    float from;
    float to;
    float width;
    float power;
    float pink;
};

// A small star that stays in the sky, unlike the shooting one.
struct AuroraStar {
    float x;  // moves on with all the others
    float y;
    float size;
    float power;
    float turn[2];  // when it twinkles
    float pace[2];
    AuroraColor color;
};
constexpr float kAuroraStarRoom = 4;  // they come and go outside the edges
constexpr double kAuroraStarDrift = 0.02;

class AuroraSkin final : public Skin {
public:
    AuroraSkin(const SkinView& view, UINT32 seed)
        : random(seed), rows(seed * 7919u + 17) {
        fast = SurfHasFast();
        scene.width = std::max(view.width, 1);
        scene.height = std::max(view.height, 1);
        scene.below = std::max(view.below, 0);
        scene.up = view.up;
        scene.top = view.up ? scene.below : 0;
        pace = std::clamp(view.pace, 0.1f, 10.0f);
        scene.unit = scene.height / kAuroraEdge;
        span = scene.width / scene.unit;
        MakeRoom();
        MakeTables(seed);
        ReadView(view);
        quiet = quietSoon = quietGoal;
        ApplyQuiet();

        mood = goal = kAuroraFolds;
        moodEnd = random(45, 90);
        nextLively = random(50, 120) / pace;
        nextColor = random(60, 150) / pace;
        nextSplit = random(15, 40);
        nextStar = random(60, 260) / pace;
        for (float& place : wander) {
            place = random(0, kAuroraTable);
        }
        for (auto* blend : {&grain, &quick}) {
            blend->turn = random();
            blend->life = blend == &grain ? 13 : 9;
            for (double& at : blend->at) {
                at = random() * kAuroraGrain;
            }
        }
        // As many as there will be, in the middle of their lives.
        for (float there = 0; (curtains.empty() ||
                               there + 300 < WantedLength(0)) &&
                              curtains.size() < size_t(MostCurtains());) {
            AddCurtain(0, true);
            there += InSight(curtains.back());
        }
        AddWave(-1.6, 1);
        nextWave = random(14, 24) / pace;
        nextDrop = random(4, 7) / pace;
        nextSky = random(24, 38) / pace;
        MakeStars();
    }

    // Quiet lights move so slowly that fewer pictures are enough.
    int FramesPerSecond() const override {
        return !waves.empty() || starOn || nextStar < last + 1.5 ||
                       scene.drop.on || (mayDrop && nextDrop < last + 1.5) ||
                       mood.tempo > 0.68f
                   ? 30
                   : 20;
    }

    void Draw(double time, const SkinView& view, SurfFrame& frame) override {
        const double step = std::clamp(time - last, 0.0, 10.0);
        last = time;
        Ease(view, static_cast<float>(step));
        Feel(time, static_cast<float>(step));
        Live(time, static_cast<float>(step));
        Drop(time);
        Turn(grain, step, 1.5f, kAuroraGrain, 0);
        Turn(quick, step, 8.0f * scene.unit, kAuroraGrain, 0);
        Describe(time);

        const size_t size = static_cast<size_t>(scene.width) *
                            (scene.height + scene.below);
        if (frame.pixels.size() != size) {
            frame.pixels.assign(size, 0);
        }
        frame.rows = (fast ? PaintAuroraFast : PaintAuroraAnywhere)(
            scene, reaches, frame.pixels.data());
        DrawStars(time, frame);
        DrawStar(time, frame);
    }

private:
    void MakeRoom() {
        const float unit = scene.unit;
        // Wide enough for the lean of a ray in the last row.
        const float aside =
            std::max(40 * unit,
                     kAuroraLean * (kAuroraEdge * unit + scene.below));
        scene.pad = (static_cast<int>(aside) + 31) & ~7;
        scene.stride = (scene.width + 2 * scene.pad + 15) & ~7;
        // They only hang down where there is room to see it.
        const float deep =
            std::min(scene.below / unit - (scene.up ? 8 : 14), kAuroraDrop);
        mayDrop = deep > 27;
        scene.room = mayDrop ? deep : kAuroraDeep;
        const int rows = scene.height + scene.below;
        scene.sourceRows =
            scene.up ? rows + 3
                     : scene.height +
                           static_cast<int>((scene.room + 3) * unit) + 3;
        scene.touched = scene.sourceRows;
        const auto stride = static_cast<size_t>(scene.stride);
        scene.source.assign(stride * scene.sourceRows, 0);
        scene.flare.assign(stride * scene.sourceRows, 0);
        scene.shine.assign(stride * rows, 0);
        for (auto* column : {&scene.texture, &scene.purple, &scene.decay,
                             &scene.gather, &scene.blush, &scene.falling,
                             &scene.ending, &scene.middle, &scene.remote,
                             &scene.rayFull, &scene.rayFade}) {
            column->assign(stride + 8, 0);
        }
        scene.state.assign(stride * 6 + 8, 0);
        scene.dim.assign(scene.width + 8, 1);
        scene.lean.assign((scene.width / 8 + 2 + 7) & ~7, 0);

        scene.cell = std::max(static_cast<int>(std::lround(8 * unit)), 4);
        scene.coarseColumns = scene.stride / scene.cell + kAuroraEdgeCells;
        scene.coarseStride = (scene.coarseColumns + 23) & ~7;
        scene.coarseRows =
            std::max(rows, scene.sourceRows) / scene.cell + 2;
        const auto coarse = static_cast<size_t>(scene.coarseStride);
        scene.coarse.assign(coarse * scene.sourceRows, 0);
        scene.coarseState.assign(coarse * (3 + scene.coarseRows), 0);
        scene.glow.assign(coarse * scene.coarseRows * 2, 0);
        scene.glowWide.assign(stride * scene.coarseRows * 2, 0);
        scene.hang.assign(stride + 8, 0);
        scene.sky.assign(
            static_cast<size_t>(scene.width / scene.cell + 2 +
                                2 * kAuroraSkyCells) *
                4,
            0);
        const auto columns = static_cast<size_t>(scene.width) + 8;
        scene.skyPart.assign(columns, 0);
        scene.skyEnd.assign(columns, 0);
        scene.hem.assign(columns * 3, 0);
        scene.under.assign(columns * 6, 0);
        scene.cells.assign(
            static_cast<size_t>(scene.width / scene.cell + 1) * 3, 0);
        scene.ramp.assign(std::max(scene.cell, 8), 0);
        for (int k = 0; k < scene.cell; k++) {
            scene.ramp[k] = (k + 0.5f) / scene.cell;
        }
        scene.nodeRoom =
            (static_cast<int>(kLongest * unit / (8 * kAuroraStep)) + 31) & ~7;
        scene.nodes.assign(static_cast<size_t>(scene.nodeRoom) * 5, 0);
        quietGoal.assign(scene.width, 0);
    }

    void MakeTables(UINT32 seed) {
        SurfRandom values(seed * 31 + 5);
        scene.smooth.resize(kAuroraTable + 8);
        const SurfNoise even(kAuroraTable / kAuroraCell, 1, seed * 31 + 6);
        for (int i = 0; i < kAuroraTable; i++) {
            scene.smooth[i] =
                even.At(static_cast<float>(i) / kAuroraCell, 0);
        }
        // Rays along a curtain: fine ones and broader ones, few of them bright.
        const int thin = kAuroraRays / 10;
        const int broad = kAuroraRays / 26;
        const SurfNoise fine(thin, 1, seed * 31 + 7);
        const SurfNoise middle(broad, 1, seed * 31 + 8);
        scene.rays.resize(kAuroraRays + 8);
        for (int i = 0; i < kAuroraRays; i++) {
            const float at = static_cast<float>(i) / kAuroraRays;
            scene.rays[i] =
                0.16f + 1.5f * std::pow(0.5f * fine.At(at * thin, 0) +
                                            0.5f * middle.At(at * broad, 0),
                                        2.2f);
        }
        // And some that stand still while the curtain moves.
        const float pixels = kAuroraGrain / scene.unit;
        const int narrow = std::max(static_cast<int>(pixels / 7), 2);
        const int wide = std::max(static_cast<int>(pixels / 11), 2);
        const SurfNoise first(narrow, 1, seed * 31 + 9);
        const SurfNoise second(wide, 1, seed * 31 + 10);
        scene.grain.resize(kAuroraGrain + 24);
        for (int i = 0; i < kAuroraGrain; i++) {
            const float at = static_cast<float>(i) / kAuroraGrain;
            scene.grain[i] = 0.5f * first.At(at * narrow, 0) +
                             0.5f * second.At(at * wide, 0);
        }
        for (auto* table : {&scene.smooth, &scene.rays, &scene.grain}) {
            const size_t size =
                table == &scene.smooth ? kAuroraTable
                : table == &scene.rays ? static_cast<size_t>(kAuroraRays)
                                       : static_cast<size_t>(kAuroraGrain);
            for (size_t i = size; i < table->size(); i++) {
                (*table)[i] = (*table)[i - size];
            }
        }
        // An even spread of fractions, so that slow gradients show no steps.
        scene.dither.resize(kAuroraDither * kAuroraDither);
        for (int y = 0; y < kAuroraDither; y++) {
            for (int x = 0; x < kAuroraDither; x++) {
                const float value =
                    52.9829189f * std::fmod(0.06711056f * x + 0.00583715f * y,
                                            1.0f);
                scene.dither[static_cast<size_t>(y) * kAuroraDither + x] =
                    (value - std::floor(value)) * 0.98f + 0.01f;
            }
        }
    }

    void ReadView(const SkinView& view) {
        const size_t known = std::min(view.calm.size(), quietGoal.size());
        float value = 0;
        for (size_t x = 0; x < quietGoal.size(); x++) {
            if (x < known) {
                value = view.calm[x] > 0 ? std::min(view.calm[x], 1.0f) : 0;
            }
            quietMoves |= quietGoal[x] != value;
            quietGoal[x] = value;
        }
    }

    // Follows the taskbar over about a second. Two filters in a row, so that
    // the change also begins softly.
    void Ease(const SkinView& view, float step) {
        ReadView(view);
        if (!quietMoves) {
            return;
        }
        const float part = 1 - std::exp(-step / 0.2f);
        float rest = 0;
        for (size_t x = 0; x < quiet.size(); x++) {
            quietSoon[x] += (quietGoal[x] - quietSoon[x]) * part;
            quiet[x] += (quietSoon[x] - quiet[x]) * part;
            rest = std::max(rest, std::abs(quietGoal[x] - quiet[x]));
        }
        if (rest < 0.002f) {
            quiet = quietSoon = quietGoal;
            quietMoves = false;
        }
        ApplyQuiet();
    }

    void ApplyQuiet() {
        for (size_t x = 0; x < quiet.size(); x++) {
            scene.dim[x] = 1 - 0.66f * quiet[x];
        }
    }

    // How much text there is, from 0 to 1.
    float QuietAt(float from, float to) const {
        float sum = 0;
        for (int k = 0; k < 8; k++) {
            const float x = AuroraMix(from, to, (k + 0.5f) / 8) * scene.unit;
            sum += quietGoal[std::clamp(static_cast<int>(x), 0,
                                        scene.width - 1)];
        }
        return sum / 8;
    }

    // How many units of curtain there should be, together. They lie one behind
    // the other here and there, and leave gaps.
    float WantedLength(double time) const {
        const float dense =
            AuroraMix(1.15f, 1.48f, SurfClamp((goal.tempo - 0.4f) / 0.5f)) *
            (0.85f + 0.3f * AuroraNoise(rows + 1, time / 90));
        return span * dense + 250;
    }

    // What of a curtain is in sight, where it will be when it has opened.
    float InSight(const AuroraCurtain& curtain) const {
        return std::max(
            std::min(curtain.edgeGoal[3] + curtain.shift, span) -
                std::max(curtain.edgeGoal[0] + curtain.shift, 0.0f),
            0.0f);
    }

    int MostCurtains() const { return static_cast<int>(span / 200) + 6; }

    void Feel(double time, float step) {
        if (time >= moodEnd) {
            const bool arc = goal.tempo < kAuroraFolds.tempo - 0.1f;
            // Now and then the same mood goes on, a little different.
            const bool other = random() < 0.8f;
            const auto& next =
                arc == other ? kAuroraFolds : kAuroraArc;
            const float violet = goal.violet;
            const float teal = goal.teal;
            goal = next;
            goal.violet = violet;
            goal.teal = teal;
            goal.tempo *= random(0.88f, 1.15f);
            goal.fold *= random(0.85f, 1.12f);
            goal.power *= random(0.92f, 1.08f);
            goal.contrast *= random(0.85f, 1.1f);
            moodEnd = time + (arc ? random(60, 150) : random(45, 110));
        }
        if (time >= nextColor) {
            const float pick = random();
            goal.violet = pick < 0.5f ? 1 : pick < 0.8f ? random(1.7f, 2.6f)
                                                        : 0.8f;
            goal.teal = pick < 0.8f ? 0 : random(0.6f, 1);
            nextColor = time + random(120, 260) / pace;
        }
        if (time >= nextLively) {
            livelyEnd = time + random(24, 36);
            nextLively = livelyEnd + random(60, 180) / pace;
            nextWave = std::min(nextWave, time + random(2, 4));
            livelyPink = random() < 0.7f ? random(0.5f, 1) : 0;
        }
        const bool lively = time < livelyEnd;
        const float slowly = 1 - std::exp(-step / 7);
        const float part = lively ? 1 - std::exp(-step / 4) : slowly;
        const AuroraMood& now = lively ? kAuroraLively : goal;
        mood.tempo += (now.tempo - mood.tempo) * part;
        mood.fold += (now.fold - mood.fold) * slowly;
        mood.power += (now.power - mood.power) * part;
        mood.contrast += (now.contrast - mood.contrast) * part;
        mood.sink += (now.sink - mood.sink) * slowly;
        const float color = 1 - std::exp(-step / 14);
        mood.violet +=
            (goal.violet * (lively ? 1.2f : 1) - mood.violet) * color;
        mood.teal += (goal.teal - mood.teal) * color;

        if (time >= nextWave) {
            AddWave(time, lively ? 1 : random(0.3f, 0.62f));
            nextWave =
                time + (lively ? random(4.5f, 8) : random(20, 45)) / pace;
        }
        std::erase_if(waves, [&](const AuroraWave& wave) {
            return time >= wave.start + wave.life;
        });
    }

    // Moves the parts of a pattern and renews the one that is not seen.
    void Turn(AuroraBlend& blend,
              double step,
              float speed,
              int entries,
              int patches) {
        const double before = blend.turn;
        blend.turn += std::min(step / blend.life, 0.9);
        for (int k = 0; k < 2; k++) {
            blend.at[k] = std::fmod(blend.at[k] + speed * step + entries,
                                    static_cast<double>(entries));
            const double half = 0.5 * k;
            if (std::floor(blend.turn + half) > std::floor(before + half)) {
                blend.at[k] = random() * entries;
                if (patches > 0) {
                    blend.patch[k] = random() * patches;
                }
            }
        }
        blend.turn = std::fmod(blend.turn, 1.0);
        const auto sine = static_cast<float>(
            std::sin(blend.turn * (kAuroraTau / 2)));
        blend.weight[0] = sine * sine;
        blend.weight[1] = 1 - blend.weight[0];
    }

    float Life(const AuroraCurtain& curtain, double time) const {
        return SurfStep(0, curtain.rise,
                        static_cast<float>(time - curtain.born)) *
               SurfStep(0, curtain.fall,
                        static_cast<float>(curtain.end - time));
    }

    void AddCurtain(double time, bool atOnce) {
        const bool arc = mood.fold < 0.7f;
        const float length =
            std::min(arc ? random(700, 1150) : random(470, 860),
                     kLongest - 200);
        // Where the fewest others are.
        float center = span / 2;
        float best = -1e9f;
        for (int tries = 0; tries < 14; tries++) {
            const float place = random(-0.18f * length, span + 0.18f * length);
            float score = random(0, 0.35f) -
                          0.2f * QuietAt(place - length * 0.25f,
                                         place + length * 0.25f);
            for (const auto& other : curtains) {
                if (other.end - time < other.fall) {
                    continue;
                }
                const float left = other.edgeGoal[0] + other.shift;
                const float right = other.edgeGoal[3] + other.shift;
                const float shared = std::min(right, place + length / 2) -
                                     std::max(left, place - length / 2);
                score -= 1.6f * other.power * std::max(shared, 0.0f) / length;
            }
            if (score > best) {
                best = score;
                center = place;
            }
        }
        AuroraCurtain curtain = {};
        curtain.family = ++families;
        const float left = center - length / 2;
        curtain.edgeGoal[0] = left;
        curtain.edgeGoal[1] = left + length * random(0.16f, 0.3f);
        curtain.edgeGoal[2] = left + length * random(0.68f, 0.82f);
        curtain.edgeGoal[3] = left + length;
        // Opens from the middle.
        const float open = atOnce ? 1 : random(0.35f, 0.6f);
        for (int k = 0; k < 4; k++) {
            curtain.edge[k] = AuroraMix(center, curtain.edgeGoal[k], open);
        }
        // A bright one hangs low, the ones above it are fainter.
        const bool low = curtains.empty() || random() < 0.62f;
        curtain.base = curtain.baseGoal =
            low ? random(37, 47) : random(20, 32);
        curtain.power = low ? random(0.85f, 1.28f) : random(0.55f, 0.85f);
        curtain.fold = random(0.8f, 1.15f);
        curtain.speed = curtain.speedGoal = random(0.8f, 1.2f);
        curtain.driftGoal = curtain.drift = random(-1.2f, 1.2f);
        curtain.rise = random(8, 14);
        curtain.fall = random(10, 18);
        curtain.born = atOnce ? time - 60 : time;
        curtain.end =
            time + (atOnce ? random(24, 170) : random(70, 210));
        const float side = random() < 0.5f ? -1.0f : 1.0f;
        curtain.folds[0] = {random(330, 530), random(52, 80), random(6, 9.5f),
                            random(0.32f, 0.46f), 0, 0, 0};
        curtain.folds[1] = {random(138, 192), random(20, 30), random(3, 6),
                            random(0.15f, 0.3f), side * random(0.35f, 0.6f),
                            0, 0};
        curtain.folds[2] = {random(64, 86), random(4.5f, 7.5f),
                            random(1.2f, 1.7f), random(0.1f, 0.22f),
                            -side * random(0.3f, 0.6f), 0, 0};
        for (auto& fold : curtain.folds) {
            fold.phase = random(0, kAuroraTau);
            fold.offset = random(0, kAuroraTable);
        }
        curtain.warp = random(0, kAuroraTable);
        curtain.sway = random(0, kAuroraTable);
        curtain.slow = random(0, kAuroraTable);
        curtain.breath = random(0, kAuroraTau);
        curtain.rays.life = random(9, 14);
        curtain.rays.turn = random();
        for (int k = 0; k < 2; k++) {
            curtain.rays.at[k] = random() * kAuroraRays;
            curtain.rays.patch[k] = random() * kAuroraTable;
        }
        curtains.push_back(curtain);
    }

    // Both halves are the same curtain at first and light different parts of
    // it, so nobody sees the moment it is cut. Then they part.
    void Split(double time) {
        std::vector<size_t> able;
        for (size_t i = 0; i < curtains.size(); i++) {
            const auto& one = curtains[i];
            if (one.edge[2] - one.edge[1] > 220 && Life(one, time) >= 1 &&
                one.end - time > 40) {
                able.push_back(i);
            }
        }
        if (able.empty()) {
            return;
        }
        const size_t index = std::min(
            static_cast<size_t>(random() * able.size()), able.size() - 1);
        AuroraCurtain& left = curtains[able[index]];
        const float half = random(45, 75);
        const float at =
            random(left.edge[1] + half + 10, left.edge[2] - half - 10);
        AuroraCurtain right = left;
        left.edge[2] = right.edge[0] = at - half;
        left.edge[3] = right.edge[1] = at + half;
        const float gap = random(20, 60);
        left.edgeGoal[2] = at - half - gap;
        left.edgeGoal[3] = at + half - gap;
        right.edgeGoal[0] = at - half + gap;
        right.edgeGoal[1] = at + half + gap;
        left.driftGoal -= random(1, 3);
        right.driftGoal += random(1, 3);
        left.speedGoal = random(0.6f, 1.3f);
        right.speedGoal = random(0.6f, 1.3f);
        left.baseGoal = std::clamp(left.base + random(-9, 6), 18.0f, 47.0f);
        right.baseGoal = std::clamp(right.base + random(-9, 6), 18.0f, 47.0f);
        right.end = std::max(time + 30, right.end + random(-30, 60));
        curtains.push_back(right);
    }

    void Live(double time, float step) {
        std::erase_if(curtains, [&](const AuroraCurtain& curtain) {
            return time >= curtain.end;
        });
        float there = 0;
        AuroraCurtain* oldest = nullptr;
        for (auto& curtain : curtains) {
            if (curtain.end - time > curtain.fall) {
                there += InSight(curtain);
                if (!oldest || curtain.end < oldest->end) {
                    oldest = &curtain;
                }
            }
        }
        if (time >= nextChange) {
            const float wanted = WantedLength(time);
            nextChange = time + random(1.5f, 6) * std::min(2560 / span, 2.0f);
            if (!oldest || there + 300 < wanted) {
                if (static_cast<int>(curtains.size()) < MostCurtains()) {
                    AddCurtain(time, false);
                }
            } else if (oldest && there - InSight(*oldest) > wanted) {
                oldest->end = time + oldest->fall;
            }
        }
        if (time >= nextSplit) {
            nextSplit = time + random(25, 70) * std::min(2560 / span, 2.0f);
            if (static_cast<int>(curtains.size()) < MostCurtains()) {
                Split(time);
            }
        }

        const float slowly = 1 - std::exp(-step / 13);
        const float softly = 1 - std::exp(-step / 6);
        for (auto& curtain : curtains) {
            for (int k = 0; k < 4; k++) {
                curtain.edge[k] +=
                    (curtain.edgeGoal[k] - curtain.edge[k]) * slowly;
            }
            curtain.base += (curtain.baseGoal - curtain.base) * slowly;
            curtain.speed += (curtain.speedGoal - curtain.speed) * softly;
            curtain.drift += (curtain.driftGoal - curtain.drift) * softly;
            curtain.shift += curtain.drift * mood.tempo * step;
            const double pace = mood.tempo * curtain.speed * step;
            for (int k = 0; k < 3; k++) {
                auto& fold = curtain.folds[k];
                const float rock =
                    3.4f * (AuroraNoise(rows + curtain.family * 8 + k,
                                        time / 7.5) -
                            0.5f);
                fold.phase = std::fmod(
                    fold.phase + (fold.rock * rock + fold.turn) * pace,
                    static_cast<double>(kAuroraTau));
                fold.offset = std::fmod(
                    fold.offset + 0.35f * mood.tempo * step,
                    static_cast<float>(kAuroraTable));
            }
            curtain.breath = std::fmod(curtain.breath + 0.5 * pace,
                                       static_cast<double>(kAuroraTau));
            const float run =
                2 * (5 * (AuroraNoise(rows + curtain.family * 8 + 5,
                                      time / 9) *
                              2 -
                          1) +
                     2);
            Turn(curtain.rays, step, run * mood.tempo * curtain.speed,
                 kAuroraRays, kAuroraTable);
        }
        wander[0] = std::fmod(wander[0] + step * kAuroraCell / 70,
                              static_cast<float>(kAuroraTable));
        wander[1] = std::fmod(wander[1] + step * kAuroraCell / 45,
                              static_cast<float>(kAuroraTable));
    }

    // Curtains hang down now and then, the whole sky more rarely. Never two at
    // once, and there is always a pause between them.
    void Drop(double time) {
        auto& drop = scene.drop;
        if (!mayDrop) {
            return;
        }
        if (drop.on && time >= dropEnd) {
            drop.on = false;
            nextDrop = time + random(14, 30) / pace;
            if (drop.sky) {
                nextSky = time + random(60, 110) / pace;
            }
        }
        if (!drop.on && time >= nextDrop) {
            drop.on = true;
            drop.sky = time >= nextSky;
            dropStart = time;
            // It passes the whole strip in a few seconds, also a very long one.
            const float speed = std::max(random(900, 1300), span / 3);
            const bool back = random() < 0.5f;
            const float much = scene.room / kAuroraDrop;
            // A night behind them carries hems over the window. Without it they
            // stay in the taskbar and only their rays grow.
            drop.lift = drop.sky ? 0.55f : 0.2f;
            float way = span;
            if (drop.sky) {
                drop.left = -2 * kAuroraSide - 200;
                drop.right = span + 2 * kAuroraSide + 200;
                drop.from = back ? span : 0;
                drop.hold = random(2.4f, 4);
                drop.shallow = random(22, 30) * much;
                drop.deep = random(44, 52) * much;
                if (scene.up && random() < 0.35f) {
                    // One may fall through all of that sky.
                    nextStar = std::min(nextStar, time + span / speed +
                                                      kAuroraSink +
                                                      random(0, 2));
                }
            } else {
                way = random(420, 900);
                float best = 9;
                for (int tries = 0; tries < 16; tries++) {
                    const float at = random(-0.2f * way, span - 0.8f * way);
                    // Where there are bright curtains and little text.
                    float light = 0;
                    for (const auto& curtain : curtains) {
                        const float shared =
                            std::min(curtain.edge[2] + curtain.shift,
                                     at + way * 0.8f) -
                            std::max(curtain.edge[1] + curtain.shift,
                                     at + way * 0.2f);
                        light += curtain.power * Life(curtain, time + 4) *
                                 std::max(shared, 0.0f);
                    }
                    const float score = random(0, 0.3f) +
                                        1.2f * QuietAt(at + way * 0.2f,
                                                       at + way * 0.8f) -
                                        light / way;
                    if (score < best) {
                        best = score;
                        drop.left = at;
                        drop.right = at + way;
                    }
                }
                drop.from = back ? drop.right : drop.left;
                drop.hold = random(1.2f, 3.2f);
                drop.shallow = random(12, 22) * much;
                drop.deep = random(36, 52) * much;
            }
            drop.pace = (back ? -1 : 1) / speed;
            for (float& at : dropAt) {
                at = random(kAuroraTable, 2 * kAuroraTable);
            }
            dropEnd = time + way / speed + kAuroraSink + drop.hold +
                      kAuroraLift;
        }
        if (drop.on) {
            drop.age = static_cast<float>(time - dropStart);
            // Its dips wander, or the edge of the sky would look cut out.
            const float gone = std::min(drop.age, 60.0f);
            drop.at[0] = dropAt[0] + gone * (kAuroraCell * 22.0f / 230);
            drop.at[1] = dropAt[1] - gone * (kAuroraCell * 16.0f / 125);
            drop.rest = static_cast<float>(dropEnd - time);
        }
    }

    // A wave of light on one of the curtains, where there is no text.
    void AddWave(double time, float power) {
        if (static_cast<int>(waves.size()) >= kAuroraPulses) {
            return;
        }
        AuroraWave wave = {};
        wave.start = time;
        const bool remote = random() < 0.35f && time > 0;
        wave.life = remote ? random(7, 10) : random(6, 8);
        wave.width = remote ? random(80, 120) : random(95, 140);
        wave.power = power * random(0.9f, 1.1f);
        wave.pink = time < livelyEnd ? livelyPink * random(0.6f, 1) : 0;
        float best = -1e9f;
        for (const auto& curtain : curtains) {
            const float left =
                AuroraMix(curtain.edge[0], curtain.edge[1], 0.6f);
            const float right =
                AuroraMix(curtain.edge[3], curtain.edge[2], 0.6f);
            for (int tries = 0; tries < 4; tries++) {
                const float way =
                    std::min(remote ? random(420, 760) : random(130, 260),
                             std::max(right - left, 60.0f));
                const float at =
                    random(left, std::max(right - way, left + 1)) +
                    curtain.shift;
                const float middle = at + way / 2;
                // On what other place it is hidden depends on the time: most
                // of the light is there in the middle of its life.
                float score = random(0, 0.5f) - 1.1f * QuietAt(at, at + way) +
                              0.5f * curtain.power * Life(curtain, time + 3) -
                              0.02f * std::abs(curtain.base - 40);
                if (middle < 40 || middle > span - 40) {
                    score -= 3;
                }
                for (const auto& other : waves) {
                    score -= std::abs((other.from + other.to) / 2 - middle) <
                                     250
                                 ? 0.8f
                                 : 0.0f;
                }
                if (score > best) {
                    best = score;
                    const bool back = random() < 0.5f;
                    wave.from = back ? at + way : at;
                    wave.to = back ? at : at + way;
                    wave.family = curtain.family;
                }
            }
        }
        if (remote) {
            wave.family = 0;
        }
        waves.push_back(wave);
    }

    // Everything the painting needs for this time.
    void Describe(double time) {
        struct Light {
            float center;
            float power;
        } light[kAuroraPulses] = {};
        reaches.clear();
        for (size_t k = 0; k < waves.size() && k < kAuroraPulses; k++) {
            const auto& wave = waves[k];
            const float part =
                static_cast<float>(time - wave.start) / wave.life;
            light[k].center =
                AuroraMix(wave.from, wave.to, SurfStep(0, 1, part));
            light[k].power = wave.power * SurfStep(0, 0.36f, part) *
                             SurfStep(1, 0.42f, part);
            if (light[k].power <= 0) {
                continue;
            }
            reaches.push_back({light[k].center, 1 / wave.width, light[k].power,
                               SurfStep(0, 0.5f, part) *
                                   std::min(wave.power, 1.0f),
                               wave.pink});
        }

        const float even = AuroraEven(scene.unit);
        const float left = -45;
        const float right = span + 45;
        scene.ribbons.clear();
        for (const auto& curtain : curtains) {
            float reach = 0;
            for (const auto& fold : curtain.folds) {
                reach += 1.45f * fold.wide;
            }
            const float life = Life(curtain, time);
            if (life <= 0 || curtain.edge[3] + curtain.shift + reach < left ||
                curtain.edge[0] + curtain.shift - reach > right) {
                continue;
            }
            const UINT32 row = rows + curtain.family * 8 + 3;
            AuroraRibbon ribbon = {};
            std::copy_n(curtain.edge, 4, ribbon.edge);
            ribbon.shift = curtain.shift;
            ribbon.base = curtain.base + mood.sink +
                          7 * (AuroraNoise(row, time / 26) - 0.5f);
            ribbon.power = curtain.power * mood.power * life * even;
            const float swing =
                mood.fold * curtain.fold *
                (0.62f + 0.76f * AuroraNoise(row + 1, time / 19));
            for (int k = 0; k < 3; k++) {
                const auto& fold = curtain.folds[k];
                ribbon.bend[k] = {kAuroraTau / fold.length,
                                  static_cast<float>(fold.phase),
                                  fold.wide * swing,
                                  fold.high * AuroraMix(0.5f, 1, swing),
                                  fold.offset + kAuroraTable};
            }
            ribbon.warp = curtain.warp + kAuroraTable;
            ribbon.sway = curtain.sway + kAuroraTable;
            ribbon.slow = curtain.slow + kAuroraTable;
            ribbon.breath = static_cast<float>(curtain.breath);
            for (int k = 0; k < 2; k++) {
                ribbon.rays[k] =
                    static_cast<float>(curtain.rays.at[k]) + kAuroraRays;
                ribbon.patches[k] =
                    static_cast<float>(curtain.rays.patch[k]) + kAuroraTable;
                ribbon.weight[k] = curtain.rays.weight[k];
            }
            ribbon.contrast = std::min(mood.contrast, 1.12f);
            for (size_t k = 0; k < waves.size() && k < kAuroraPulses; k++) {
                if (light[k].power > 0 && (waves[k].family == 0 ||
                                           waves[k].family == curtain.family)) {
                    ribbon.pulse[ribbon.pulses++] = {
                        light[k].center, 1 / waves[k].width, light[k].power};
                }
            }
            scene.ribbons.push_back(ribbon);
        }
        for (int k = 0; k < 2; k++) {
            scene.grainWeight[k] = grain.weight[k];
            scene.grainAt[k] = static_cast<float>(grain.at[k]);
            scene.quickWeight[k] = quick.weight[k];
            scene.quickAt[k] = static_cast<float>(quick.at[k]);
        }
        scene.violet = mood.violet;
        scene.teal = mood.teal;
        scene.violetAt = wander[0] + kAuroraTable;
        scene.leanAt = wander[1] + kAuroraTable;
    }

    void MakeStars() {
        const float room = span + 2 * kAuroraStarRoom;
        const int inside = std::clamp(static_cast<int>(room / 17), 1, 1500);
        // More of them for the night that rises over the window.
        const float high = scene.up ? scene.below / scene.unit : 0;
        stars.resize(inside + std::min(static_cast<int>(room / 17 * high / 60),
                                       3000));
        for (auto& star : stars) {
            // Few bright ones among many faint ones.
            const float bright = std::pow(random(), 5.0f);
            const float tint = random();
            star.x = random(0, room);
            star.y = &star - stars.data() < inside ? random(1, 48)
                                                   : random(-high, 0);
            star.size = 0.45f + 0.4f * bright;
            star.power = 0.21f + 0.75f * bright;
            for (int k = 0; k < 2; k++) {
                star.turn[k] = random();
                star.pace[k] = 1 / random(2.2f, 9);
            }
            star.color = tint < 0.3f   ? AuroraColor{0.82f, 0.93f, 1.0f}
                         : tint < 0.7f ? AuroraColor{1.0f, 0.93f, 0.86f}
                                       : AuroraColor{1.0f, 1.0f, 1.0f};
        }
    }

    // Stars where neither the lights nor text are, turning with the sky.
    void DrawStars(double time, SurfFrame& frame) {
        const float unit = scene.unit;
        const float room = span + 2 * kAuroraStarRoom;
        const auto moved =
            static_cast<float>(std::fmod(time * kAuroraStarDrift, room));
        const bool rising = scene.drop.on && scene.drop.sky;
        for (const auto& star : stars) {
            const bool above = star.y < 0;
            if (above && !rising) {
                break;
            }
            const float x =
                (std::fmod(star.x + moved, room) - kAuroraStarRoom) * unit;
            const float y = star.y * unit + scene.top;
            float light = star.power;
            for (int k = 0; k < 2; k++) {
                const auto turn = static_cast<float>(
                    std::fmod(time * star.pace[k], 1.0) + star.turn[k]);
                light *= 0.83f + 0.17f * std::sin(turn * kAuroraTau);
            }
            // Below that it would only flicker from pixel to pixel.
            const float size = std::max(star.size * unit, 0.45f);
            const float reach = 3 * size;
            const int x0 = std::max(static_cast<int>(x - reach), 0);
            const int x1 =
                std::min(static_cast<int>(x + reach) + 1, scene.width);
            const int y0 =
                std::max(static_cast<int>(y - reach), above ? 0 : scene.top);
            const int y1 = std::min(static_cast<int>(y + reach) + 1,
                                    above ? scene.top
                                          : scene.top + scene.height);
            for (int row = y0; row < y1; row++) {
                UINT32* const line =
                    &frame.pixels[static_cast<size_t>(AuroraRow(scene, row)) *
                                  scene.width];
                for (int at = x0; at < x1; at++) {
                    const UINT32 under = line[at];
                    const UINT32 most =
                        std::max({under & 0xFF, under >> 8 & 0xFF,
                                  under >> 16 & 0xFF});
                    const float dark =
                        1 - SurfStep(kAuroraNight.b, 0.42f, most / 255.0f);
                    const float dx = at + 0.5f - x;
                    const float dy = row + 0.5f - y;
                    float glow =
                        light * dark * dark * (1 - quiet[at]) *
                        std::exp((dx * dx + dy * dy) / (-2 * size * size));
                    if (above) {
                        glow *= SurfStep(0.8f, 0.96f, (under >> 24) / 255.0f);
                    }
                    if (!(glow > 0.004f)) {
                        continue;
                    }
                    auto add = [&](int shift, float color) {
                        return std::min(
                            static_cast<UINT32>((under >> shift & 0xFF) +
                                                glow * color * 255 + 0.5f),
                            255u);
                    };
                    const UINT32 b = add(0, star.color.b);
                    const UINT32 g = add(8, star.color.g);
                    const UINT32 r = add(16, star.color.r);
                    const UINT32 a = std::max({under >> 24, b, g, r});
                    line[at] = b | g << 8 | r << 16 | a << 24;
                }
            }
        }
    }

    // Rarely a shooting star, where the sky is free.
    void DrawStar(double time, SurfFrame& frame) {
        if (!starOn && time >= nextStar) {
            starOn = true;
            starBegin = time;
            starLife = random(0.65f, 0.95f);
            const float side = random() < 0.5f ? -1.0f : 1.0f;
            const float angle = random(0.12f, 0.34f);
            const float speed = random(230, 340);
            starSpeedX = side * speed * std::cos(angle);
            starSpeedY = speed * std::sin(angle);
            starY = random(2, 16);
            starPower = random(0.55f, 0.9f);
            const float way = starSpeedX * starLife;
            float best = 9;
            for (int tries = 0; tries < 12; tries++) {
                const float at = random(0, std::max(span, 1.0f));
                const float text = QuietAt(at, at + way) +
                                   (at + way < 0 || at + way > span ? 1 : 0);
                if (text < best) {
                    best = text;
                    starX = at;
                }
            }
            if (scene.up && scene.drop.on && scene.drop.sky) {
                // It comes from the upper end of the sky.
                const int x = std::clamp(static_cast<int>(starX * scene.unit),
                                         0, scene.width - 1);
                starY += (scene.skyEnd[x] - scene.top) / scene.unit;
                starSpeedY *= 1.4f;
            }
        }
        if (!starOn) {
            return;
        }
        const float age = static_cast<float>(time - starBegin);
        if (age > starLife + 0.25f) {
            starOn = false;
            nextStar = time + random(200, 620) / pace;
            return;
        }
        const float unit = scene.unit;
        const float speed =
            std::sqrt(starSpeedX * starSpeedX + starSpeedY * starSpeedY);
        const float dirX = starSpeedX / speed;
        const float dirY = starSpeedY / speed;
        const float gone = std::min(age, starLife);
        const float headX = (starX + starSpeedX * gone) * unit;
        const float headY = (starY + starSpeedY * gone) * unit + scene.top;
        const float tail =
            std::min(speed * gone, 62.0f) * unit + 2 * unit;
        const float power = starPower * SurfStep(0, 0.14f, age) *
                            SurfStep(starLife + 0.25f, starLife * 0.6f, age);
        const float endX = headX - dirX * tail;
        const float endY = headY - dirY * tail;
        const float thick = 0.62f * std::max(unit, 0.8f);
        const float room = 3 * thick + 1;
        const int x0 = std::max(
            static_cast<int>(std::min(headX, endX) - room), 0);
        const int x1 = std::min(
            static_cast<int>(std::max(headX, endX) + room), scene.width);
        const int y0 = std::max(
            static_cast<int>(std::min(headY, endY) - room), 0);
        const int y1 =
            std::min(static_cast<int>(std::max(headY, endY) + room),
                     scene.top + scene.height);
        for (int y = y0; y < y1; y++) {
            UINT32* const line =
                &frame.pixels[static_cast<size_t>(AuroraRow(scene, y)) *
                              scene.width];
            for (int x = x0; x < x1; x++) {
                const float dx = x + 0.5f - headX;
                const float dy = y + 0.5f - headY;
                const float along = -(dx * dirX + dy * dirY);
                const float across = dx * dirY - dy * dirX;
                const float part = SurfClamp(1 - along / tail);
                const float width = thick * (0.45f + 0.55f * part);
                const float front =
                    along < 0 ? std::exp(-along * along / (thick * thick)) : 1;
                float alpha = power * front * part * part *
                              std::exp(-across * across / (width * width)) *
                              scene.dim[x];
                if (y < scene.top) {
                    // Only where there is a sky behind it.
                    alpha *= SurfStep(0.8f, 0.96f, (line[x] >> 24) / 255.0f);
                }
                if (alpha < 0.004f) {
                    continue;
                }
                auto mix = [&](int shift, float color) {
                    const float value =
                        ((line[x] >> shift) & 0xFF) * (1 - alpha) +
                        color * 255 * alpha + 0.5f;
                    return static_cast<UINT32>(value) << shift;
                };
                line[x] = mix(0, 1.0f) | mix(8, 0.97f) | mix(16, 0.88f) |
                          mix(24, 1.0f);
            }
        }
    }

    static constexpr float kLongest = 1500;  // units of one curtain

    SurfRandom random;
    UINT32 rows;
    bool fast = false;
    float span = 0;  // units from the left to the right end
    float pace = 1;  // how often something happens
    double last = 0;
    AuroraScene scene;

    std::vector<float> quietGoal;
    std::vector<float> quietSoon;
    std::vector<float> quiet;
    bool quietMoves = false;

    AuroraMood goal = kAuroraFolds;
    AuroraMood mood = kAuroraFolds;
    double moodEnd = 0;
    double nextColor = 0;
    double nextLively = 0;
    double livelyEnd = -1;
    float livelyPink = 0;

    UINT32 families = 0;
    std::vector<AuroraCurtain> curtains;
    double nextChange = 3;
    double nextSplit = 0;
    AuroraBlend grain;
    AuroraBlend quick;
    float wander[2] = {};

    std::vector<AuroraWave> waves;
    std::vector<AuroraReach> reaches;
    double nextWave = 0;

    bool mayDrop = false;
    double nextDrop = 0;
    double nextSky = 0;
    double dropStart = 0;
    double dropEnd = 0;
    float dropAt[2] = {};

    std::vector<AuroraStar> stars;
    bool starOn = false;
    double nextStar = 0;
    double starBegin = 0;
    float starLife = 1;
    float starX = 0;
    float starY = 0;
    float starSpeedX = 0;
    float starSpeedY = 0;
    float starPower = 0;
};

std::unique_ptr<Skin> CreateAuroraSkin(const SkinView& view, UINT32 seed) {
    return std::make_unique<AuroraSkin>(view, seed);
}

// A beach at dusk seen from above; the sea is beyond the top edge. The waves
// are those of the wave picture and run over drawn sand, which stays wet for a
// while and dries. Between them small things happen: shells and starfish come
// and go with the water, a crab, tracks in the sand, the shadow of a gull. From
// bottom to top: sand, wetness and foam, tracks, things, shadows, water.
// Lengths are in units of 1/60 of the taskbar height, y grows away from the
// sea, times are in seconds.
typedef float BeachFloat4 __attribute__((ext_vector_type(4)));
typedef unsigned char BeachByte4 __attribute__((ext_vector_type(4)));
typedef unsigned short BeachShort8 __attribute__((ext_vector_type(8)));

constexpr float kBeachTau = 6.28318531f;
constexpr float kBeachBar = 60;
constexpr float kBeachTile = 1500;    // width of the patterns of foam and film
constexpr float kBeachDry = 17;       // nothing stays wet for longer
constexpr float kBeachSlow = 1.4f;    // the sand dries slower than its film
constexpr float kBeachEdge = 1.2f;    // sand gets wet this far beyond the water
constexpr float kBeachBorder = 8;     // its rim is already dry for this long
constexpr float kBeachNowhere = -999;
constexpr double kBeachNever = 1e15;

inline float BeachMix(float from, float to, float part) {
    return from + (to - from) * part;
}

// A number from 0 to 1 for each place of an endless table.
inline float BeachHash(UINT32 row, long long column) {
    UINT32 z = static_cast<UINT32>(column) * 0x9E3779B9u +
               static_cast<UINT32>(column >> 32) * 0x7FEB352Du +
               row * 0x85EBCA6Bu;
    z = (z ^ (z >> 16)) * 0x85EBCA6Bu;
    z = (z ^ (z >> 13)) * 0xC2B2AE35u;
    return ((z ^ (z >> 16)) >> 8) / 16777216.0f;
}

// Smooth noise from 0 to 1 that never repeats.
inline float BeachDrift(UINT32 row, double at) {
    const double cell = std::floor(at);
    const float t = static_cast<float>(at - cell);
    const long long column = static_cast<long long>(cell);
    return BeachMix(BeachHash(row, column), BeachHash(row, column + 1),
                    t * t * (3 - 2 * t));
}

// Where a turn of this many seconds is now, as an angle.
inline float BeachPhase(double time, double seconds, double start) {
    return static_cast<float>(std::fmod(time / seconds + start, 1.0) *
                              kBeachTau);
}

// Near enough for patterns, and the compiler can do several at once.
inline float BeachSin(float angle) {
    float t = angle * (1 / kBeachTau);
    t -= static_cast<float>(static_cast<int>(t));
    t += t < 0 ? 0.5f : -0.5f;
    const float y = t * (16 * std::abs(t) - 8);
    return y * (0.775f + 0.225f * std::abs(y));
}

inline float BeachTanh(float x) {
    x = std::clamp(x, -3.0f, 3.0f);
    return x * (27 + x * x) / (27 + 9 * x * x);
}

// Smooth noise around 0 with deviation 1. along and across: size of its
// features; degrees: how much their long side runs up to the right. It repeats
// after the given width.
struct BeachNoise {
    float perX = 1;
    float perY = 1;
    float lean = 0;  // how far each unit of height moves the pattern
    int columns = 4;
    int rows = 4;
    std::vector<float> grid;

    BeachNoise(float along,
               float across,
               float degrees,
               float width,
               SurfRandom& random) {
        // Any tilted pattern is an upright one with its rows moved.
        const float c = std::cos(degrees * (kBeachTau / 360));
        const float s = -std::sin(degrees * (kBeachTau / 360));
        const float down =
            std::sqrt(along * along * s * s + across * across * c * c);
        lean = (along * along - across * across) * c * s / (down * down);
        // The splines below spread each value by 0.577 cells.
        perY = 0.577f / down;
        columns = std::max(
            static_cast<int>(std::lround(width * 0.577f * down /
                                         (along * across))),
            4);
        perX = columns / width;
        rows = static_cast<int>(70 * perY) + 5;
        grid.resize(static_cast<size_t>(columns) * rows);
        Change(0, random);
    }

    // Keeps a part of what it is now.
    void Change(float keep, SurfRandom& random) {
        const float gain = std::sqrt(1 - keep * keep) * 7.23f;
        for (auto& value : grid) {
            value = value * keep + (random() - 0.5f) * gain;
        }
    }

    // Adds a row of samples, the first one at left.
    void Add(float left,
             float y,
             float step,
             int count,
             float gain,
             std::vector<float>& work,
             float* out) const {
        const float v = std::max((y + 5) * perY, 0.0f);
        const int top = std::min(static_cast<int>(v), rows - 4);
        const float f = std::min(v - top, 1.0f);
        const float g = 1 - f;
        const float down[4] = {
            gain * g * g * g / 6, gain * (4 + f * f * (3 * f - 6)) / 6,
            gain * (1 + 3 * f + 3 * f * f - 3 * f * f * f) / 6,
            gain * f * f * f / 6};
        // One row of values, then a curve for each cell between them.
        work.resize(static_cast<size_t>(columns) * 5 + 3);
        float* line = work.data() + static_cast<size_t>(columns) * 4;
        const float* from = &grid[static_cast<size_t>(top) * columns];
        for (int i = 0; i < columns; i++) {
            line[i] = down[0] * from[i] + down[1] * from[i + columns] +
                      down[2] * from[i + 2 * columns] +
                      down[3] * from[i + 3 * columns];
        }
        for (int i = 0; i < 3; i++) {
            line[columns + i] = line[i];
        }
        for (int i = 0; i < columns; i++) {
            const float* p = line + i;
            float* curve = &work[static_cast<size_t>(i) * 4];
            curve[0] = (p[0] + 4 * p[1] + p[2]) / 6;
            curve[1] = (p[2] - p[0]) / 2;
            curve[2] = (p[0] - 2 * p[1] + p[2]) / 2;
            curve[3] = (p[3] - p[0] + 3 * (p[1] - p[2])) / 6;
        }
        const float move = step * perX;
        float u = (left + 0.5f * step - lean * y) * perX / columns;
        u = (u - std::floor(u)) * columns;
        int cell = std::min(static_cast<int>(u), columns - 1);
        float t = u - cell;
        for (int x = 0; x < count; x++) {
            const float* curve = &work[static_cast<size_t>(cell) * 4];
            out[x] += curve[0] + t * (curve[1] + t * (curve[2] + t * curve[3]));
            t += move;
            if (t >= 1) {
                const int cells = static_cast<int>(t);
                t -= cells;
                cell = (cell + cells) % columns;
            }
        }
    }
};

inline UINT32 BeachPackByte(float value) {
    return static_cast<UINT32>(SurfClamp(value) * 255 + 0.5f);
}

// Dunes, wind ripples and stones without any light or water. Each big wave
// changes it a little. One pixel holds four values: the soft light and shade,
// the ripples, the marks of the backwash and the grains.
struct BeachGround {
    struct Speck {
        float x;
        float y;
        float radius;
        float light;
    };
    float width;
    BeachNoise dune, swell, streak, bend, twist, strength, left, right, patch;
    std::vector<Speck> specks;
    std::vector<float> work;
    std::vector<float> values;
    UINT32 grain = 1;

    BeachGround(float width, SurfRandom& random)
        : width(width + 40),
          dune(170, 34, 9, this->width, random),
          swell(64, 16, 12, this->width, random),
          streak(30, 7, 10, this->width, random),
          bend(95, 40, 0, this->width, random),
          twist(30, 16, 0, this->width, random),
          strength(130, 30, 8, this->width, random),
          left(40, 30, 0, this->width, random),
          right(40, 30, 0, this->width, random),
          patch(80, 24, 0, this->width, random),
          specks(static_cast<size_t>(width / 13) + 1) {
        for (size_t i = 0; i < specks.size(); i++) {
            Place(i, random);
        }
    }

    void Change(SurfRandom& random) {
        dune.Change(0.90f, random);
        swell.Change(0.80f, random);
        streak.Change(0.50f, random);
        bend.Change(0.94f, random);
        twist.Change(0.85f, random);
        strength.Change(0.80f, random);
        left.Change(0.60f, random);
        right.Change(0.60f, random);
        patch.Change(0.60f, random);
        for (size_t i = 0; i < specks.size(); i++) {
            if (random() < 0.6f) {
                Place(i, random);
            }
        }
        grain++;
    }

    void Place(size_t i, SurfRandom& random) {
        // Mostly dark grains and bits of shells, now and then a small stone.
        const bool stone = i % 14 == 0;
        specks[i] = {
            random(0, width - 40), random(3, kBeachBar - 3),
            stone ? random(0.8f, 1.6f) : random(0.45f, 0.70f),
            (random() < 0.45f ? 1 : -1) *
                (stone ? random(0.05f, 0.13f) : random(0.08f, 0.16f))};
    }

    // One row of the taskbar.
    void Paint(int row, float unit, int count, UINT32* out) {
        const float step = 1 / unit;
        const float y = (row + 0.5f) * step;
        const int side = static_cast<int>(9 * unit) + 1;
        const size_t size = static_cast<size_t>(count) + 2 * side;
        values.assign(size * 11, 0);
        float* rows[11];
        for (int i = 0; i < 11; i++) {
            rows[i] = values.data() + size * i;
        }
        auto [height, above, below, fine, turn, power, first, second, wash,
              stones, rough] = rows;
        const float from = -side * step;
        dune.Add(from, y, step, static_cast<int>(size), 1, work, height);
        swell.Add(from, y, step, static_cast<int>(size), 0.4f, work, height);
        for (int k = -1; k <= 1; k += 2) {
            float* to = k < 0 ? above : below;
            dune.Add(0, y + k, step, count, 1, work, to);
            swell.Add(0, y + k, step, count, 0.4f, work, to);
        }
        streak.Add(0, y, step, count, 1, work, fine);
        bend.Add(0, y, step, count, 3.4f, work, turn);
        twist.Add(0, y, step, count, 1.1f, work, turn);
        strength.Add(0, y, step, count, 1, work, power);
        left.Add(0, y, step, count, 1.5f, work, first);
        right.Add(0, y, step, count, 1.5f, work, second);
        patch.Add(0, y, step, count, 1, work, wash);
        for (const auto& speck : specks) {
            AddSpeck(speck, y, unit, count, stones);
        }
        SurfRandom random(grain * 4099 + row);
        float last = 0;
        for (int x = 0; x < count; x++) {
            const float value = (random() + random() - 1) * 2.45f;
            rough[x] = 0.0085f * (value - 0.5f * last);
            last = value;
        }
        for (int x = 0; x < count; x++) {
            const float u = (x + 0.5f) * step;
            const float slope = height[x + 2 * side] - height[x] -
                                1.2f * (below[x] - above[x]);
            const float soft = 0.070f * BeachTanh(slope * 1.9f) +
                               0.035f * height[x + side] + 0.022f * fine[x];
            // Long bending lines, here strong and there gone.
            const float phase =
                (u * 0.34f + y * 0.94f) * (kBeachTau / 8.4f) + turn[x] + 60;
            const float t = SurfClamp((power[x] + 0.9f) / 1.7f);
            const float ripple = BeachSin(phase + 0.6f * BeachSin(phase)) *
                                 (0.32f + 0.68f * t * t * (3 - 2 * t));
            const float one = BeachSin(
                (u * 0.62f + y * 0.30f) * (kBeachTau / 11) + first[x] + 60);
            const float two = BeachSin(
                (u * 0.62f - y * 0.30f) * (kBeachTau / 11) + second[x] + 60);
            const float w = SurfClamp((wash[x] + 0.5f) / 1.4f);
            const float marks =
                (std::max(one, two) - 0.45f) * w * w * (3 - 2 * w);
            out[x] = BeachPackByte(soft * 2 + 0.5f) |
                     BeachPackByte(ripple * 0.5f + 0.5f) << 8 |
                     BeachPackByte((marks + 1.5f) / 2.1f) << 16 |
                     BeachPackByte((rough[x] + stones[x]) * 2 + 0.5f) << 24;
        }
    }

    static void AddSpeck(const Speck& speck,
                         float y,
                         float unit,
                         int count,
                         float* out) {
        const float radius = speck.radius;
        const float reach = 2.2f * radius + 1 / unit;
        if (std::abs(y - speck.y) > reach) {
            return;
        }
        const int x0 = std::max(static_cast<int>((speck.x - reach) * unit), 0);
        const int x1 =
            std::min(static_cast<int>((speck.x + reach) * unit) + 1, count);
        const bool stone = radius > 0.75f;
        for (int x = x0; x < x1; x++) {
            const float dx = (x + 0.5f) / unit - speck.x;
            const float dy = y - speck.y;
            const float inside = radius - std::sqrt(dx * dx + dy * dy);
            const float over = SurfClamp(inside * unit + 0.5f);
            // Its shadow falls to the lower right.
            const float sx = dx - radius * 0.9f;
            const float sy = dy - radius * 0.6f;
            const float below = radius - std::sqrt(sx * sx + sy * sy);
            const float shade =
                SurfClamp(below * unit * 0.7f + 0.5f) * (1 - over);
            float light = speck.light;
            if (stone) {
                light -= 0.09f * (dx * 0.8f + dy * 0.6f) / radius;
            }
            out[x] += light * over -
                      (stone ? 0.10f : 0.5f * std::abs(speck.light)) * shade;
        }
    }
};

struct BeachColour {
    float r;
    float g;
    float b;
};

inline BeachColour BeachMix(BeachColour from, BeachColour to, float part) {
    return {BeachMix(from.r, to.r, part), BeachMix(from.g, to.g, part),
            BeachMix(from.b, to.b, part)};
}

// A small premultiplied picture.
struct BeachSprite {
    int width = 0;
    int height = 0;
    std::vector<UINT32> pixels;
};

// Builds small things out of balls and rods with a height, lit by the low sun
// at the upper left, with several samples per pixel.
class BeachModel {
public:
    explicit BeachModel(float unit)
        : unit_(unit),
          fine_(unit < 1.4f ? 3 : unit < 2.6f ? 2 : 1),
          scale_(unit * fine_) {}

    // width and height in units; 0, 0 is the middle, moved by some pixels.
    void Begin(float width,
               float height,
               float angle,
               float size = 1,
               float moveX = 0,
               float moveY = 0) {
        wide_ = std::max(static_cast<int>(std::ceil(width * unit_)), 1);
        high_ = std::max(static_cast<int>(std::ceil(height * unit_)), 1);
        columns_ = wide_ * fine_;
        rows_ = high_ * fine_;
        middleX_ = (wide_ * 0.5f + moveX) * fine_;
        middleY_ = (high_ * 0.5f + moveY) * fine_;
        const size_t count = static_cast<size_t>(columns_) * rows_;
        tall_.assign(count, -1);
        cover_.assign(count, 0);
        for (auto* channel : {&red_, &green_, &blue_}) {
            channel->assign(count, 0);
        }
        c_ = std::cos(angle) * size;
        s_ = std::sin(angle) * size;
        size_ = size;
    }

    // A rod with round ends, or a ball when both ends are the same.
    void Rod(float x0,
             float y0,
             float x1,
             float y1,
             float r0,
             float r1,
             BeachColour colour,
             float base = 0,
             float flat = 1) {
        const float ax = middleX_ + (x0 * c_ - y0 * s_) * scale_;
        const float ay = middleY_ + (x0 * s_ + y0 * c_) * scale_;
        const float bx = middleX_ + (x1 * c_ - y1 * s_) * scale_;
        const float by = middleY_ + (x1 * s_ + y1 * c_) * scale_;
        const float ra = r0 * size_ * scale_;
        const float rb = r1 * size_ * scale_;
        const float reach = std::max(ra, rb) + 1;
        const Box box =
            Clip(std::min(ax, bx) - reach, std::min(ay, by) - reach,
                 std::max(ax, bx) + reach, std::max(ay, by) + reach);
        const float dx = bx - ax;
        const float dy = by - ay;
        const float per = 1 / std::max(dx * dx + dy * dy, 1e-6f);
        const float units = flat / scale_;
        base *= size_;
        for (int y = box.top; y < box.bottom; y++) {
            for (int x = box.left; x < box.right; x++) {
                const float px = x + 0.5f - ax;
                const float py = y + 0.5f - ay;
                const float q = SurfClamp((px * dx + py * dy) * per);
                const float ex = px - dx * q;
                const float ey = py - dy * q;
                const float square = ex * ex + ey * ey;
                const float r = ra + (rb - ra) * q;
                if (square >= (r + 0.5f) * (r + 0.5f)) {
                    continue;
                }
                Put(x, y,
                    base + std::sqrt(std::max(r * r - square, 0.0f)) * units,
                    SurfClamp(r - std::sqrt(square) + 0.5f), colour);
            }
        }
    }

    void Ball(float x, float y, float r, BeachColour colour, float base = 0) {
        Rod(x, y, x, y, r, r, colour, base);
    }

    struct Point {
        float tall;    // units
        float inside;  // distance to the edge in units
        BeachColour colour;
    };

    // Any other form. look gives the point at a place, not farther than reach
    // from x, y.
    template <typename Look>
    void Shape(float x, float y, float reach, Look look) {
        const float ax = middleX_ + (x * c_ - y * s_) * scale_;
        const float ay = middleY_ + (x * s_ + y * c_) * scale_;
        const float distance = reach * size_ * scale_ + 1;
        const Box box = Clip(ax - distance, ay - distance, ax + distance,
                             ay + distance);
        const float per = 1 / (scale_ * size_ * size_);
        for (int j = box.top; j < box.bottom; j++) {
            for (int i = box.left; i < box.right; i++) {
                const float px = (i + 0.5f - middleX_) * per;
                const float py = (j + 0.5f - middleY_) * per;
                const Point point =
                    look(px * c_ + py * s_, py * c_ - px * s_);
                const float cover =
                    SurfClamp(point.inside * size_ * scale_ + 0.5f);
                if (cover > 0) {
                    Put(i, j, point.tall * size_, cover, point.colour);
                }
            }
        }
    }

    // Something that stands on the sand. What is lower than cut is still below
    // it.
    void Finish(BeachSprite& out,
                float shadow,
                float dark,
                float gloss,
                float cut = -1) {
        const size_t count = tall_.size();
        for (size_t i = 0; i < count; i++) {
            if (cut >= 0) {
                cover_[i] *= SurfStep(cut, cut + 0.5f, tall_[i]);
            }
            tall_[i] = std::max(tall_[i], 0.0f);
        }
        Blur(tall_, columns_, rows_, 0.267f * scale_);
        out.width = wide_;
        out.height = high_;
        out.pixels.assign(static_cast<size_t>(wide_) * high_, 0);
        sums_.assign(out.pixels.size(), BeachFloat4{0, 0, 0, 0});
        const float share = 1.0f / (fine_ * fine_);
        const float slope = 0.5f * scale_;
        for (int y = 1; y + 1 < rows_; y++) {
            const size_t row = static_cast<size_t>(y) * columns_;
            const size_t to = static_cast<size_t>(y / fine_) * wide_;
            for (int x = 1; x + 1 < columns_; x++) {
                const size_t i = row + x;
                const float cover = cover_[i];
                if (cover <= 0) {
                    continue;
                }
                const float gx = (tall_[i + 1] - tall_[i - 1]) * slope;
                const float gy =
                    (tall_[i + columns_] - tall_[i - columns_]) * slope;
                const float lit = SurfClamp(
                    (0.72f * gx + 0.46f * gy + 0.52f) /
                    std::sqrt(gx * gx + gy * gy + 1));
                const float two = lit * lit;
                const float four = two * two;
                const float light = 0.42f + 0.86f * lit;
                const float shine = gloss * four * four * four * two;
                const float part = cover * share;
                sums_[to + x / fine_] += BeachFloat4{
                    std::min(blue_[i] * light + shine, 1.0f) * part,
                    std::min(green_[i] * light + shine, 1.0f) * part,
                    std::min(red_[i] * light + shine, 1.0f) * part, part};
            }
        }
        // A long soft shadow to the lower right.
        const float fade = shadow > 0 ? 0.80f / (shadow * unit_) : 1;
        shade_.assign(out.pixels.size(), 0);
        for (int y = 0; y < high_; y++) {
            float last = 0;
            for (int x = 0; x < wide_; x++) {
                const size_t i = static_cast<size_t>(y) * wide_ + x;
                const float above = y > 0 && x > 0 ? shade_[i - wide_ - 1] : 0;
                last = std::max(sums_[i][3],
                                last * 0.45f + above * 0.55f - fade);
                shade_[i] = last;
            }
        }
        Blur(shade_, wide_, high_, 0.75f * unit_);
        for (size_t i = 0; i < sums_.size(); i++) {
            const float shade =
                std::max(shade_[i], 0.0f) * dark * (1 - sums_[i][3]);
            out.pixels[i] =
                Pack(sums_[i] + BeachFloat4{0.13f, 0.11f, 0.20f, 1} * shade);
        }
    }

    // The same forms pressed into the sand: the wall near the sun is in the
    // shade, the far one lit, with a low rim around.
    struct Press {
        float depth;
        float soft;
        float rim;
        float dark;
        float light;
        float floor;
    };
    void Finish(BeachSprite& out, const Press& press) {
        rim_ = cover_;
        Blur(cover_, columns_, rows_, press.soft * scale_);
        Blur(rim_, columns_, rows_, 1.1f * size_ * scale_);
        for (size_t i = 0; i < cover_.size(); i++) {
            tall_[i] =
                rim_[i] * press.rim - cover_[i] * press.depth * 1.6f;
        }
        out.width = wide_;
        out.height = high_;
        sums_.assign(static_cast<size_t>(wide_) * high_,
                     BeachFloat4{0, 0, 0, 0});
        out.pixels.assign(sums_.size(), 0);
        const float share = 1.0f / (fine_ * fine_);
        const float slope = 0.5f * scale_;
        for (int y = 1; y + 1 < rows_; y++) {
            const size_t row = static_cast<size_t>(y) * columns_;
            const size_t to = static_cast<size_t>(y / fine_) * wide_;
            for (int x = 1; x + 1 < columns_; x++) {
                const size_t i = row + x;
                const float lit =
                    0.72f * slope * (tall_[i + 1] - tall_[i - 1]) +
                    0.46f * slope * (tall_[i + columns_] - tall_[i - columns_]);
                const float dark =
                    std::min(SurfClamp(-lit) * press.dark +
                                 cover_[i] * press.floor * press.depth,
                             0.8f);
                const float light =
                    std::min(SurfClamp(lit) * press.light, 0.7f) * (1 - dark);
                sums_[to + x / fine_] +=
                    (BeachFloat4{0.17f, 0.165f, 0.27f, 1} * dark +
                     BeachFloat4{0.62f, 0.84f, 1.0f, 1} * light) *
                    share;
            }
        }
        for (size_t i = 0; i < sums_.size(); i++) {
            out.pixels[i] = Pack(sums_[i]);
        }
    }

private:
    struct Box {
        int left;
        int top;
        int right;
        int bottom;
    };
    Box Clip(float left, float top, float right, float bottom) const {
        return {std::clamp(static_cast<int>(left), 0, columns_),
                std::clamp(static_cast<int>(top), 0, rows_),
                std::clamp(static_cast<int>(right) + 1, 0, columns_),
                std::clamp(static_cast<int>(bottom) + 1, 0, rows_)};
    }

    void Put(int x, int y, float tall, float cover, BeachColour colour) {
        const size_t i = static_cast<size_t>(y) * columns_ + x;
        if (tall > tall_[i]) {
            const float part = cover_[i] > 0 ? cover : 1;
            tall_[i] = BeachMix(std::max(tall_[i], 0.0f), tall, part);
            red_[i] += (colour.r - red_[i]) * part;
            green_[i] += (colour.g - green_[i]) * part;
            blue_[i] += (colour.b - blue_[i]) * part;
        }
        cover_[i] = std::max(cover_[i], cover);
    }

    static UINT32 Pack(BeachFloat4 value) {
        const float alpha = SurfClamp(value[3]);
        UINT32 pixel = BeachPackByte(alpha) << 24;
        for (int i = 0; i < 3; i++) {
            pixel |= BeachPackByte(std::min(value[i], alpha)) << (8 * i);
        }
        return pixel;
    }

    // Three passes are close to a bell curve.
    void Blur(std::vector<float>& values, int width, int height, float sigma) {
        const float square = sigma * sigma;
        if (square <= 2) {
            const int passes = static_cast<int>(square / 0.66f) + 1;
            const float side = square / passes / 2;
            for (int pass = 0; pass < passes; pass++) {
                Soften(values, width, height, side);
            }
            return;
        }
        const int half =
            static_cast<int>(std::lround((std::sqrt(4 * square + 1) - 1) / 2));
        for (int pass = 0; pass < 3; pass++) {
            Spread(values.data(), width, height, 1, width, half);
            Spread(values.data(), height, width, width, 1, half);
        }
    }

    void Soften(std::vector<float>& values, int width, int height, float side) {
        const float middle = 1 - 2 * side;
        line_.assign(width, 0);
        for (int y = 0; y < height; y++) {
            float* row = &values[static_cast<size_t>(y) * width];
            float last = row[0];
            for (int x = 0; x < width; x++) {
                const float now = row[x];
                const float next = x + 1 < width ? row[x + 1] : now;
                row[x] = (last + next) * side + now * middle;
                last = now;
            }
        }
        // line_ holds the row above as it was before.
        std::copy_n(values.begin(), width, line_.begin());
        for (int y = 0; y < height; y++) {
            float* row = &values[static_cast<size_t>(y) * width];
            const float* next = y + 1 < height ? row + width : row;
            for (int x = 0; x < width; x++) {
                const float now = row[x];
                row[x] = (line_[x] + next[x]) * side + now * middle;
                line_[x] = now;
            }
        }
    }

    // Average over half values to both sides; outside there is nothing.
    void Spread(float* values,
                int count,
                int lines,
                int step,
                int lineStep,
                int half) {
        line_.assign(static_cast<size_t>(count) + 2 * half + 1, 0);
        const float share = 1.0f / (2 * half + 1);
        for (int k = 0; k < lines; k++) {
            float* line = values + static_cast<size_t>(k) * lineStep;
            for (int i = 0; i < count; i++) {
                line_[i + half + 1] = line[static_cast<size_t>(i) * step];
            }
            float sum = 0;
            for (int i = 0; i < half; i++) {
                sum += line_[i + half + 1];
            }
            for (int i = 0; i < count; i++) {
                // Where the tail of line_ is, values are 0 all the time.
                sum += (i + half < count ? line_[i + 2 * half + 1] : 0) -
                       line_[i];
                line[static_cast<size_t>(i) * step] = sum * share;
            }
        }
    }

    float unit_;
    int fine_;
    float scale_;  // samples per unit
    int wide_ = 0;
    int high_ = 0;
    int columns_ = 0;
    int rows_ = 0;
    float middleX_ = 0;
    float middleY_ = 0;
    float c_ = 1;
    float s_ = 0;
    float size_ = 1;
    std::vector<float> tall_;
    std::vector<float> cover_;
    std::vector<float> red_;
    std::vector<float> green_;
    std::vector<float> blue_;
    std::vector<float> rim_;
    std::vector<float> shade_;
    std::vector<float> line_;
    std::vector<BeachFloat4> sums_;
};

enum BeachKind {
    kBeachStar,
    kBeachFan,
    kBeachCockle,
    kBeachWhelk,
    kBeachSnail,
    kBeachDollar,
    kBeachGlass,
    kBeachWeed,
    kBeachTwig,
    kBeachKinds
};

// How far a thing reaches from its middle, in units.
constexpr float kBeachRadius[kBeachKinds] = {8, 9, 7, 8, 5, 6.5f, 4, 21, 14};

inline void BeachPaintStar(BeachModel& model, SurfRandom& random) {
    static constexpr BeachColour kSkin[4] = {{.86f, .41f, .235f},
                                             {.84f, .32f, .26f},
                                             {.88f, .58f, .27f},
                                             {.60f, .31f, .38f}};
    static constexpr BeachColour kDots[4] = {{1, .74f, .50f},
                                             {1, .70f, .58f},
                                             {1, .86f, .58f},
                                             {.95f, .68f, .62f}};
    const float pick = random();
    const int look = pick < .45f ? 0 : pick < .70f ? 1 : pick < .87f ? 2 : 3;
    const float thick = random(0.90f, 1.12f);
    for (int arm = 0; arm < 5; arm++) {
        const float angle = arm * kBeachTau / 5 + random(-.10f, .10f);
        const float length = 7.6f + random(-.7f, .5f);
        const float bend = random(-.28f, .28f);
        float x = 0;
        float y = 0;
        for (int j = 0; j < 7; j++) {
            const float q = (j + 1) / 7.0f;
            const float nx = length * q * std::cos(angle + bend * q);
            const float ny = length * q * std::sin(angle + bend * q);
            model.Rod(x, y, nx, ny,
                      thick * (2.75f - 1.75f * std::pow(j / 7.0f, .8f)),
                      thick * (2.75f - 1.75f * std::pow(q, .8f)), kSkin[look]);
            x = nx;
            y = ny;
        }
        for (int j = 1; j < 6; j++) {
            const float q = j / 6.2f;
            model.Ball(length * q * std::cos(angle + bend * q),
                       length * q * std::sin(angle + bend * q), .42f,
                       kDots[look], thick * 2.5f - 1.6f * q);
        }
    }
    model.Ball(0, 0, .6f, kDots[look], thick * 2.5f);
}

inline void BeachPaintFan(BeachModel& model, SurfRandom& random) {
    // Light rim, dark rim.
    static constexpr BeachColour kRim[4] = {{.97f, .72f, .62f},
                                            {.97f, .62f, .46f},
                                            {.86f, .66f, .70f},
                                            {.95f, .76f, .52f}};
    const BeachColour rim = kRim[std::min(static_cast<int>(random() * 4), 3)];
    const float ribs = std::floor(random(13, 18));
    const float wide = random(0.96f, 1.08f);
    // The fan opens to +y from its hinge.
    model.Shape(0, 0.5f, 10, [&](float x, float y) {
        const float u = x;
        const float v = y + 4.2f;
        const float r = std::sqrt(u * u + v * v);
        const float a = std::atan2(u, v) / wide;
        const float wave = std::cos(a * ribs);
        const float edge =
            9.4f * (1 - .10f * (a / 1.05f) * (a / 1.05f)) * (1 + .022f * wave);
        const float inside =
            std::min(edge - r, (1.02f - std::abs(a)) * wide * r);
        if (inside < -1) {
            return BeachModel::Point{0, -1, {}};
        }
        const float q = SurfClamp(r / edge);
        const float rib = .5f + .5f * wave;
        const float band = .5f + .5f * std::cos(q * 15);
        const float bow = std::sin(q * kBeachTau / 2);
        const float part = (.35f + .65f * band) * q;
        BeachColour colour =
            BeachMix({.98f, .86f, .78f}, rim, SurfClamp(part));
        colour.g += .06f * rib;
        colour.b += .06f * rib;
        return BeachModel::Point{
            .3f + 2.6f * std::pow(std::max(bow, 0.0f), .7f) *
                      std::cos(std::clamp(a, -1.3f, 1.3f)) +
                .34f * rib * q,
            inside, colour};
    });
    model.Rod(-1.7f, -4.0f, 1.7f, -4.0f, 1, 1, {.93f, .72f, .60f}, .4f);
}

inline void BeachPaintCockle(BeachModel& model, SurfRandom& random) {
    static constexpr BeachColour kTone[3] = {{.90f, .74f, .54f},
                                             {.78f, .66f, .62f},
                                             {.94f, .82f, .68f}};
    static constexpr BeachColour kRing[3] = {{.62f, .38f, .26f},
                                             {.46f, .36f, .40f},
                                             {.80f, .54f, .40f}};
    const int look = std::min(static_cast<int>(random() * 3), 2);
    const float rate = random(1.9f, 2.6f);
    const float lean = random(-.8f, .8f);
    model.Shape(0, 0, 7, [&](float x, float y) {
        // Round below, narrower at the top.
        const float half = 6.1f - .22f * (y < 0 ? -y * 1.6f : 0);
        const float e = std::hypot(x / half, y / 4.9f);
        const float ux = x - lean;
        const float uy = y + 4.4f;
        const float distance = std::sqrt(ux * ux + uy * uy);
        const float ring = .5f + .5f * std::cos(distance * rate + 1);
        const float rib = std::cos(std::atan2(ux, uy) * 24);
        const float q = SurfClamp(e);
        return BeachModel::Point{
            .3f + 2.7f * std::sqrt(1 - q * q * .97f) + .10f * rib * q +
                .12f * ring,
            (1 - e) * 4.9f,
            BeachMix(kTone[look], kRing[look],
                     ring * ring * SurfClamp(distance / 7) * .75f)};
    });
    model.Rod(lean - .9f, -4.4f, lean + .9f, -4.4f, .9f, .8f, kTone[look], 1);
}

inline void BeachPaintWhelk(BeachModel& model, SurfRandom& random) {
    static constexpr BeachColour kTone[3] = {{.96f, .82f, .64f},
                                             {.92f, .72f, .58f},
                                             {.94f, .88f, .80f}};
    static constexpr BeachColour kBand[3] = {{.72f, .46f, .30f},
                                             {.62f, .36f, .32f},
                                             {.76f, .60f, .48f}};
    const int look = std::min(static_cast<int>(random() * 3), 2);
    const float thick = random(.88f, 1.12f);
    // The end where the animal looks out, slim and a little bent.
    model.Rod(2.2f, .2f, 6.8f, 1.1f, 2.6f * thick, .65f, kTone[look], .3f);
    for (int i = 0; i < 9; i++) {
        const float q = i / 8.0f;
        const float x = -7.2f + 9.2f * std::pow(q, .85f);
        const float r = (.50f + 2.75f * std::pow(q, 1.15f)) * thick;
        // Each turn stands a little askew.
        model.Rod(x - .16f * r, -.40f * r, x + .16f * r, .40f * r, r * .62f,
                  r * .62f, BeachMix(kTone[look], kBand[look], (i % 2) * .75f),
                  r * .40f);
    }
    model.Rod(2.9f, 1.5f, 5.4f, 1.5f, .85f, .40f, {.45f, .26f, .21f}, 2.1f);
}

inline void BeachPaintSnail(BeachModel& model, SurfRandom& random) {
    static constexpr BeachColour kTone[3] = {{.90f, .74f, .60f},
                                             {.74f, .62f, .66f},
                                             {.94f, .84f, .70f}};
    const int look = std::min(static_cast<int>(random() * 3), 2);
    const BeachColour dark = {.52f, .36f, .34f};
    float x = 0;
    float y = 0;
    for (int i = 0; i < 22; i++) {
        const float a = i * .5f;
        const float d = .30f * std::exp(.105f * i);
        const float r = .30f * std::exp(.105f * i);
        const float nx = d * std::cos(a) * 1.05f;
        const float ny = d * std::sin(a) * .95f;
        if (i > 0) {
            // The middle of the spiral is the highest part.
            model.Rod(x, y, nx, ny, r * .9f, r,
                      BeachMix(dark, kTone[look], SurfClamp(i / 9.0f)),
                      1.9f * (1 - i / 22.0f));
        }
        x = nx;
        y = ny;
    }
}

inline void BeachPaintDollar(BeachModel& model, SurfRandom& random) {
    const float notch = random(.0f, .25f);
    model.Shape(0, 0, 7, [&](float x, float y) {
        const float r = std::sqrt(x * x + y * y);
        const float a = std::atan2(y, x);
        const float petal = std::abs(std::cos(2.5f * a));
        const float edge = 6.3f + .12f * std::cos(5 * a);
        const float line = (r - 4.1f * std::pow(petal, .8f)) / .55f;
        const float mark = std::exp(-line * line) * SurfStep(.4f, 1.6f, r) +
                           std::exp(-r * r / .3f);
        const float q = SurfClamp(r / edge);
        return BeachModel::Point{
            .25f + 1.3f * std::sqrt(1 - q * q * .98f) - .18f * mark -
                notch * SurfStep(5.4f, 6.2f, r) * petal,
            edge - r,
            BeachMix({.93f, .86f, .77f}, {.62f, .48f, .42f},
                     SurfClamp(mark) * .75f)};
    });
}

inline void BeachPaintGlass(BeachModel& model, SurfRandom& random) {
    static constexpr BeachColour kTone[3] = {{.48f, .68f, .56f},
                                             {.52f, .66f, .68f},
                                             {.78f, .74f, .56f}};
    const int look = std::min(static_cast<int>(random() * 3), 2);
    const float x = random(1.0f, 1.9f);
    model.Rod(-x, random(-.4f, .4f), x, random(-.4f, .4f), random(1.5f, 2.0f),
              random(1.0f, 1.9f), kTone[look], 0, .6f);
    model.Rod(-x * .3f, -.9f, x * .5f, .7f, 1.4f, 1.2f, kTone[look], .1f, .6f);
}

// One leaf of seaweed: broad in the middle, bent towards its stem, here and
// there with a small bladder at the end.
inline void BeachPaintLeaf(BeachModel& model,
                           SurfRandom& random,
                           float side,
                           float x,
                           float y,
                           float angle,
                           float turn,
                           float length,
                           BeachColour colour,
                           float base) {
    const int count = 6;
    const float wide = random(.75f, 1.15f);
    float at = angle + turn * random(.60f, .90f);
    for (int i = 0; i < count; i++) {
        at -= turn * random(.06f, .18f);
        const float nx = x + length / count * std::cos(at);
        const float ny = y + length / count * std::sin(at);
        const float r = wide * (.45f + .75f * std::sin((i + 1) * .47f));
        model.Rod(side * x, y, side * nx, ny, r, r, colour, base, .34f);
        x = nx;
        y = ny;
    }
    if (random() < .30f) {
        model.Ball(side * x, y, .85f, {.74f, .58f, .28f}, base + .3f);
    }
}

inline void BeachPaintWeed(BeachModel& model, SurfRandom& random) {
    const BeachColour old =
        BeachMix({.43f, .39f, .20f}, {.54f, .36f, .24f}, random());
    const BeachColour young = {old.r * 1.38f, old.g * 1.34f, old.b * 1.20f};
    // A few stems from one root, combed out by the water, with side leaves
    // that turn the same way.
    const int stems = 2 + static_cast<int>(random() * 1.6f);
    const float side = random() < .5f ? -1 : 1;
    const float flow = random(0, kBeachTau);
    const float swing = random(.30f, .55f);
    for (int k = 0; k < stems; k++) {
        const int count = static_cast<int>(random(20, 26) - 3 * k);
        const float start = flow + random(-.5f, .5f);
        const float rate = random(.19f, .27f);
        const float open = (k - (stems - 1) * .5f) * random(.22f, .34f);
        float x = -16;
        float y = open * 3;
        float leaf = random(2, 5);
        float turn = random() < .5f ? -1 : 1;
        for (int i = 0; i < count; i++) {
            const float q = static_cast<float>(i) / count;
            const float angle = open + swing * std::sin(start + rate * i);
            const float nx = x + 1.4f * std::cos(angle);
            const float ny = y + 1.4f * std::sin(angle);
            const float r = .95f - .45f * q;
            model.Rod(side * x, y, side * nx, ny, r, r, BeachMix(old, young, q),
                      .30f + .20f * k, .38f);
            if (i >= leaf) {
                leaf += random(2.2f, 4.0f);
                BeachPaintLeaf(model, random, side, nx, ny, angle, turn,
                               random(4, 7.5f) * (1.1f - .5f * q),
                               BeachMix(old, young, .3f + .6f * random()),
                               .15f + .20f * k);
                turn = -turn;
            }
            x = nx;
            y = ny;
        }
    }
}

inline void BeachPaintTwig(BeachModel& model, SurfRandom& random) {
    const BeachColour bark =
        BeachMix({.56f, .42f, .33f}, {.72f, .60f, .50f}, random());
    const float length = random(20, 27);
    const float bend = random(-2.5f, 2.5f);
    float x = -length / 2;
    float y = 0;
    for (int i = 1; i <= 8; i++) {
        const float q = i / 8.0f;
        const float nx = length * (q - .5f);
        const float ny =
            bend * std::sin(q * kBeachTau / 2) + random(-.35f, .35f);
        model.Rod(x, y, nx, ny, 1.15f - .6f * q, 1.10f - .6f * q, bark, .2f);
        if (i == 3 || i == 5) {
            const float side = i == 3 ? 1 : -1;
            const float reach = random(3, 5.5f);
            model.Rod(nx, ny, nx + reach * .8f, ny + side * reach * .7f, .5f,
                      .25f, bark, .3f);
        }
        x = nx;
        y = ny;
    }
}

inline void BeachPaintFind(BeachModel& model,
                           int kind,
                           UINT32 seed,
                           float size,
                           float angle,
                           BeachSprite& out) {
    const float reach = kBeachRadius[kind] * size;
    // Long ones lie across, so they need less height.
    float high = 2 * reach;
    if (kind == kBeachWeed || kind == kBeachTwig) {
        high = high * (std::abs(std::sin(angle)) + .1f) + 14 * size;
    }
    model.Begin(2 * reach + 14, high + 11, angle, size);
    SurfRandom random(seed);
    switch (kind) {
        case kBeachStar:
            BeachPaintStar(model, random);
            model.Finish(out, 4.5f, .50f, .18f);
            break;
        case kBeachFan:
            BeachPaintFan(model, random);
            model.Finish(out, 4, .50f, .18f);
            break;
        case kBeachCockle:
            BeachPaintCockle(model, random);
            model.Finish(out, 4, .50f, .16f);
            break;
        case kBeachWhelk:
            BeachPaintWhelk(model, random);
            model.Finish(out, 4.5f, .50f, .22f);
            break;
        case kBeachSnail:
            BeachPaintSnail(model, random);
            model.Finish(out, 4, .50f, .30f);
            break;
        case kBeachDollar:
            BeachPaintDollar(model, random);
            model.Finish(out, 2, .45f, .06f);
            break;
        case kBeachGlass:
            BeachPaintGlass(model, random);
            model.Finish(out, 2.5f, .38f, .75f);
            break;
        case kBeachWeed:
            BeachPaintWeed(model, random);
            model.Finish(out, 1.6f, .36f, .12f);
            break;
        default:
            BeachPaintTwig(model, random);
            model.Finish(out, 2.6f, .45f, .05f);
            break;
    }
}

// How one crab looks and stands. Seen from above, it looks up to the sea.
struct BeachCrabLook {
    BeachColour leg;
    BeachColour shell;
    BeachColour claw;
    float size;
    float left;  // size of each claw
    float right;
};

struct BeachCrabPose {
    float walk = 0;   // steps, only the fraction matters
    float hurry = 0;  // 1 when it runs
    float left = 0;   // how high each claw is held
    float right = 0;
    float tilt = 0;
    float sunk = -1;  // what is lower than this is in the sand
};

inline void BeachPaintCrab(BeachModel& model,
                           const BeachCrabLook& look,
                           const BeachCrabPose& pose,
                           float moveX,
                           float moveY,
                           BeachSprite& out) {
    model.Begin(34 * look.size, 30 * look.size, pose.tilt, look.size, moveX,
                moveY);
    for (int side = -1; side <= 1; side += 2) {
        static constexpr float kAngles[4] = {-.42f, -.08f, .30f, .72f};
        for (int j = 0; j < 4; j++) {
            const float a = kAngles[j];
            const float p =
                kBeachTau * (pose.walk + j * .5f + (side > 0 ? .25f : 0));
            const float x = side * 3.6f;
            const float y = -1.5f + 1.25f * j;
            const float go = pose.hurry * 1.35f * std::sin(p);
            const float up = std::max(std::cos(p), 0.0f) * pose.hurry;
            const float kx = x + side * 3.0f * std::cos(a) + go * .5f;
            const float ky = y + 3.0f * std::sin(a) - .5f;
            model.Rod(x, y, kx, ky, .72f, .62f, look.leg, .5f + .5f * up);
            model.Rod(kx, ky, x + side * 5.6f * std::cos(a * 1.15f) + go,
                      y + 5.6f * std::sin(a * 1.15f) + .5f, .58f, .30f,
                      look.leg, .4f + .5f * up);
        }
        const float c = side < 0 ? pose.left : pose.right;
        const float big = side < 0 ? look.left : look.right;
        const float ex = side * (5.3f + .5f * c);
        const float ey = -3.7f - .7f * c;
        const float px = side * (3.5f + 1.6f * c);
        const float py = -5.7f - 1.5f * c;
        model.Rod(side * 3.4f, -2.0f, ex, ey, .85f, .85f, look.leg, 1);
        model.Rod(ex, ey, px, py, .95f * big, 1.45f * big, look.claw, 1.3f);
        model.Rod(px, py, px - side * 1.2f * big, py - 1.5f * big, 1.1f * big,
                  .35f * big, look.claw, 1.3f);
        model.Rod(px + side * .55f * big, py - .2f, px + side * .35f * big,
                  py - 2.0f * big, .75f * big, .3f * big, look.claw, 1.3f);
    }
    model.Shape(0, 0, 5.8f, [&](float x, float y) {
        // Between an oval and a box.
        const float u = std::abs(x / (4.75f - .20f * y));
        const float v = std::abs(y / 3.55f);
        const float q =
            u * u * std::sqrt(u) + v * v * std::sqrt(std::sqrt(v));
        if (q > 1.6f) {
            return BeachModel::Point{0, -1, {}};
        }
        const float dx = std::abs(x) - 1.5f;
        const float dy = y - .6f;
        const float my = (y - 1.9f) / .45f;
        const float mark =
            std::exp(-(dx * dx + dy * dy) / .5f) +
            .6f * std::exp(-(x * x / (2.4f * 2.4f) + my * my));
        const float dark = 1 - .30f * SurfClamp(mark);
        const float front = SurfStep(0, 1, -y / 3.5f);
        return BeachModel::Point{
            1.2f + 2.3f * std::sqrt(std::max(1 - q, 0.0f)), (1 - q) * 1.6f,
            {look.shell.r * dark + .06f * front,
             look.shell.g * dark + .05f * front,
             look.shell.b * dark + .04f * front}};
    });
    for (int side = -1; side <= 1; side += 2) {
        model.Rod(side * 1.35f, -3.0f, side * 1.5f, -4.3f, .5f, .5f, look.leg,
                  3.2f);
        model.Ball(side * 1.5f, -4.5f, .82f, {.10f, .07f, .08f}, 3.6f);
        model.Ball(side * 1.5f - .28f, -4.8f, .26f, {1.6f, 1.5f, 1.4f}, 4.4f);
    }
    model.Finish(out, 5, .46f, .12f, pose.sunk);
}

enum BeachPrint : UINT8 { kBeachFoot, kBeachShoe, kBeachPaw, kBeachBird };

// Points along the first axis. side is -1 for a left one.
inline void BeachPaintPrint(BeachModel& model,
                            BeachPrint kind,
                            float angle,
                            float side,
                            float size,
                            BeachSprite& out) {
    const float reach = kind <= kBeachShoe ? 26 : kind == kBeachPaw ? 14 : 13;
    model.Begin(reach * size, reach * size, angle, size);
    auto oval = [&](float x, float y, float rx, float ry) {
        model.Shape(x, y, std::max(rx, ry), [=](float u, float v) {
            const float ex = (u - x) / rx;
            const float ey = (v - y) / ry;
            return BeachModel::Point{
                1, (1 - std::sqrt(ex * ex + ey * ey)) * std::min(rx, ry), {}};
        });
    };
    if (kind == kBeachFoot) {
        oval(-5.2f, .15f * side, 2.75f, 2.15f);
        oval(1.6f, 0, 3.7f, 3.0f);
        model.Rod(-5.2f, .75f * side, 1.6f, .75f * side, 1.35f, 2.05f, {});
        static constexpr float kToes[4][3] = {{7.2f, -1.8f, 1.3f},
                                              {7.35f, .5f, .84f},
                                              {6.3f, 2.35f, .78f},
                                              {4.7f, 3.8f, .68f}};
        for (const auto& toe : kToes) {
            model.Ball(toe[0], toe[1] * side, toe[2], {});
        }
        model.Finish(out, {.9f, .32f, .45f, .46f, .42f, .36f});
    } else if (kind == kBeachShoe) {
        // Bars across, as below a beach sandal.
        auto sole = [&](float x, float y, float rx, float ry) {
            model.Shape(x, y, std::max(rx, ry), [=](float u, float v) {
                const float ex = (u - x) / rx;
                const float ey = (v - y) / ry;
                const float bar = .5f + .5f * std::cos(u * 3.1f + v * .5f);
                return BeachModel::Point{
                    1,
                    (1 - std::sqrt(ex * ex + ey * ey)) * std::min(rx, ry) -
                        .75f * bar * bar,
                    {}};
            });
        };
        sole(-5.0f, 0, 3.4f, 2.6f);
        sole(2.6f, .25f * side, 5.6f, 3.3f);
        model.Finish(out, {.8f, .32f, .5f, .50f, .40f, .30f});
    } else if (kind == kBeachPaw) {
        oval(-1.1f, 0, 1.5f, 1.85f);
        for (int i = -1; i <= 1; i += 2) {
            oval(1.0f, i * 2.0f, 1.05f, .72f);
            oval(2.2f, i * .72f, 1.10f, .70f);
            model.Ball(3.75f, i * .75f, .24f, {});
        }
        model.Finish(out, {.9f, .24f, .35f, .55f, .42f, .30f});
    } else {
        for (int i = -1; i <= 1; i++) {
            const float a = i * .66f;
            const float length = i == 0 ? 4.6f : 3.9f;
            model.Rod(0, 0, length * std::cos(a), length * std::sin(a), .48f,
                      .30f, {});
        }
        model.Rod(0, 0, -1.2f, .2f * side, .42f, .25f, {});
        model.Finish(out, {.9f, .20f, .3f, .60f, .40f, .30f});
    }
}

// A rod with a soft edge that takes light away, in pixels.
struct BeachBlade {
    float x;
    float y;
    float c;
    float s;
    float length;
    float radius;
    float strength;
    // Grows from the start and fades to the end, but never below least.
    float rise;
    float fall;
    float least;
    bool joined;  // one body with the others of its kind
};

struct BeachSpan {
    int from;
    int to;
};

// Everything the work on whole rows needs. Rows are padded so that eight
// columns at a time never pass their end.
struct BeachScene {
    int width = 0;
    int height = 0;
    int stride = 0;
    float unit = 1;
    int tile = 0;        // columns of the two patterns, which have eight more
    float now = 0;       // the clock of left
    float step = 0;      // seconds since the last frame

    std::vector<UINT32> ground;  // see BeachGround
    std::vector<UINT32> next;    // after the next big wave
    std::vector<UINT32> dry;     // the same in colour
    std::vector<UINT32> wet;
    std::vector<UINT32> prints;  // tracks and holes, premultiplied
    std::vector<UINT32> still;   // all this together
    std::vector<UINT8> due;      // rows of it that must be painted now
    int turn = 0;                // counts the frames
    std::vector<float> left;     // when the water has left a place
    std::vector<UINT16> foam;    // on the sand: strength, life in 1/40 s
    std::vector<float> clear;    // light that passes the shadows
    // Film of water, threads in it, colour of the mirrored sky, how long a
    // place stays wet.
    std::vector<UINT32> damp;
    // Bubbles, walls between large bubbles, patches, life.
    std::vector<UINT32> froth;
    std::vector<int> dampAt;  // column of the pattern for each eight columns
    int frothAt = 0;

    // For each column.
    std::vector<float> tone;
    std::vector<float> softly;
    std::vector<float> rippled;
    std::vector<float> grainy;
    std::vector<float> calm;
    std::vector<float> kept;     // strength of the prints
    std::vector<float> mix;      // how far the ground has changed
    std::vector<float> front;    // edge of the water now and before
    std::vector<float> before;
    std::vector<float> soak;     // 1 / width of the edge that gets wet
    std::vector<float> peak;     // 1 where the wave is at its farthest
    std::vector<float> rim;      // that farthest place
    std::vector<float> band;     // width of the line of foam it leaves
    std::vector<float> trail;    // 1 / how far foam may be ahead of the water
    std::vector<float> lightTop;
    std::vector<float> lightBottom;

    bool mixing = false;
    int coverRows = 0;
    float wipe = 1;
    float line = 0;    // strength of the line of foam
    float flakes = 0;  // and of the loose ones
    BeachSpan columns = {0, 0};

    std::vector<BeachBlade> blades;
    std::vector<BeachSpan> shaded;

    UINT32* pixels = nullptr;
    const UINT32* sea = nullptr;
    int seaRows = 0;
    int rows = 0;
};

enum class BeachTask {
    colour,  // ground to dry and wet for some columns
    commit,  // the next ground becomes the ground
    cover,   // what the water does to the sand
    sand,
    shade,
    finish,  // shadows and water over the picture
};

SURF_INLINE Float8 BeachByte(Int8 pixel, int shift) {
    return __builtin_convertvector((pixel >> shift) & 0xFF, Float8);
}

SURF_INLINE Int8 BeachLoad(const UINT32* from) {
    Int8 value;
    __builtin_memcpy(&value, from, sizeof(value));
    return value;
}

SURF_INLINE Int8 BeachLoad(const UINT32* from, int count) {
    if (count >= 8) {
        return BeachLoad(from);
    }
    Int8 value = 0;
    __builtin_memcpy(&value, from, count * sizeof(UINT32));
    return value;
}

SURF_INLINE void BeachSave(UINT32* to, Int8 value, int count) {
    if (count >= 8) {
        __builtin_memcpy(to, &value, sizeof(value));
    } else {
        __builtin_memcpy(to, &value, count * sizeof(UINT32));
    }
}

SURF_INLINE void BeachSave(float* to, Float8 value) {
    __builtin_memcpy(to, &value, sizeof(value));
}

struct BeachInk {
    Float8 b;
    Float8 g;
    Float8 r;
};

SURF_INLINE Int8 BeachWhole(Float8 value) {
    return __builtin_convertvector(SurfMin(SurfMax(value, 0.0f), 255.0f) + 0.5f,
                                   Int8);
}

// Values from 0 to 255.
SURF_INLINE Int8 BeachPack(const BeachInk& ink, Int8 alpha) {
    return BeachWhole(ink.b) | BeachWhole(ink.g) << 8 |
           BeachWhole(ink.r) << 16 | alpha << 24;
}

// From rosy shade to golden light, 0 to 255.
SURF_INLINE BeachInk BeachDusk(Float8 tone) {
    const Float8 at = SurfClamp8(tone) * 4.0f;
    BeachInk ink = {Float8(71.4f), Float8(65.8f), Float8(85.4f)};
    const Float8 one = SurfMin(at, 1.0f);
    const Float8 two = SurfClamp8(at - 1.0f);
    const Float8 three = SurfClamp8(at - 2.0f);
    const Float8 four = SurfMax(at - 3.0f, 0.0f);
    ink.b += one * 15.3f + two * 15.8f + three * 16.8f + four * 33.7f;
    ink.g += one * 31.6f + two * 35.7f + three * 35.7f + four * 40.3f;
    ink.r += one * 42.1f + two * 43.9f + three * 41.6f + four * 34.4f;
    return ink;
}

// How much of the next ground is there already at a row. Only what the water
// covers well may change.
SURF_INLINE Float8 BeachChanged(const BeachScene& s, int x, float v) {
    return SurfLoad(&s.mix[x]) *
           SurfClamp8((SurfLoad(&s.rim[x]) - v - 5.0f) * (1 / 12.0f));
}

SURF_INLINE void BeachColourSand(BeachScene& s) {
    const float perPixel = 1 / s.unit;
    const float per = 1 / 255.0f;
    for (int y = 0; y < s.height; y++) {
        const float v = (y + 0.5f) * perPixel;
        const size_t row = static_cast<size_t>(y) * s.stride;
        for (int x = s.columns.from & ~7; x < s.columns.to; x += 8) {
            const Int8 ground = BeachLoad(&s.ground[row + x]);
            Float8 soft = BeachByte(ground, 0);
            Float8 ripple = BeachByte(ground, 8);
            Float8 marks = BeachByte(ground, 16);
            Float8 grain = BeachByte(ground, 24);
            if (s.mixing) {
                const Int8 next = BeachLoad(&s.next[row + x]);
                const Float8 part = BeachChanged(s, x, v);
                soft += (BeachByte(next, 0) - soft) * part;
                ripple += (BeachByte(next, 8) - ripple) * part;
                marks += (BeachByte(next, 16) - marks) * part;
                grain += (BeachByte(next, 24) - grain) * part;
            }
            const Float8 rippled = SurfLoad(&s.rippled[x]);
            const Float8 tone = SurfLoad(&s.tone[x]) +
                                (soft * per - 0.5f) * 0.5f *
                                    SurfLoad(&s.softly[x]);
            const Float8 waves = (ripple * per - 0.5f) * 2.0f * rippled;
            const Float8 grains =
                (grain * per - 0.5f) * 0.5f * SurfLoad(&s.grainy[x]);
            BeachInk ink = BeachDusk(tone + 0.057f * waves + grains);
            BeachSave(&s.dry[row + x], BeachPack(ink, 255), 8);
            // The ripples are washed flat.
            ink = BeachDusk(0.43f + (tone - 0.43f) * 0.85f + 0.012f * waves +
                            0.024f * (marks * (2.1f * per) - 1.5f) * rippled +
                            grains * 0.55f);
            ink.b = ink.b * 0.68f + 9.2f;
            ink.g = ink.g * 0.70f + 5.1f;
            ink.r = ink.r * 0.755f + 3.1f;
            BeachSave(&s.wet[row + x], BeachPack(ink, 255), 8);
        }
    }
}

SURF_INLINE void BeachCommit(BeachScene& s) {
    const float perPixel = 1 / s.unit;
    for (int y = 0; y < s.height; y++) {
        const float v = (y + 0.5f) * perPixel;
        const size_t row = static_cast<size_t>(y) * s.stride;
        for (int x = 0; x + 8 <= s.stride; x += 8) {
            const Int8 old = BeachLoad(&s.ground[row + x]);
            const Int8 next = BeachLoad(&s.next[row + x]);
            const Float8 part = BeachChanged(s, x, v);
            Int8 out = 0;
            for (int shift = 0; shift < 32; shift += 8) {
                const Float8 from = BeachByte(old, shift);
                out |= __builtin_convertvector(
                           from + (BeachByte(next, shift) - from) * part + 0.5f,
                           Int8)
                       << shift;
            }
            BeachSave(&s.ground[row + x], out, 8);
        }
    }
}

SURF_INLINE void BeachCoverSand(BeachScene& s) {
    const float perPixel = 1 / s.unit;
    const float per = 1 / 255.0f;
    for (int y = 0; y < s.coverRows; y++) {
        const float v = (y + 0.5f) * perPixel;
        const size_t row = static_cast<size_t>(y) * s.stride;
        const UINT32* froth =
            &s.froth[static_cast<size_t>(y) * (s.tile + 8)];
        for (int x = 0; x + 8 <= s.stride; x += 8) {
            const Float8 depth = SurfLoad(&s.front[x]) - v;
            const Float8 before = SurfLoad(&s.before[x]) - v;
            const Float8 peak = SurfLoad(&s.peak[x]);
            const Int8 covered = depth > -kBeachEdge;
            const Int8 left = (before > -kBeachEdge) & ~covered;
            if (!SurfAny(covered | left | (peak > 0.0f))) {
                continue;
            }
            const Int8 cell = BeachLoad(&froth[(x + s.frothAt) % s.tile]);
            const Float8 life = (BeachByte(cell, 24) * per - 0.5f) * 6.0f;
            // Under water, dry sand first gets wet behind the edge.
            const Float8 old = SurfLoad(&s.left[row + x]);
            const Int8 soaked =
                covered &
                ((depth + kBeachEdge) * SurfLoad(&s.soak[x]) >= 1.0f);
            // The border of the wet sand is soft and uneven: there it is like
            // sand that has dried for some time.
            const Float8 beyond = SurfLoad(&s.rim[x]) - v;
            const Float8 outside =
                1.0f - SurfClamp8((beyond + 4.2f + life * 0.9f) * (1 / 8.5f));
            const Float8 square = outside * outside;
            // Farther out it must stay as dry as it is, or sand that the water
            // does not reach would turn dark.
            const Float8 ahead =
                (outside + 0.75f * square * square * square * square) *
                kBeachBorder;
            Float8 when = soaked ? s.now - ahead : old;
            when = peak > 0.0f ? SurfMax(when, s.now - ahead -
                                                   (1.0f - peak) * kBeachBorder)
                               : when;
            // The time between two frames when the water has left.
            const Float8 since = SurfClamp8(
                (-kBeachEdge - depth) / SurfMax(before - depth, 1e-3f));
            when = left ? s.now - ahead - since * s.step : when;
            BeachSave(&s.left[row + x], SurfMax(when, old));
            if (SurfAny(left)) {
                const Float8 bubbles = BeachByte(cell, 0) * per;
                const Float8 walls = BeachByte(cell, 8) * per;
                const Float8 patch = (BeachByte(cell, 16) * per - 0.5f) * 6.0f;
                const Float8 line =
                    SurfStep8(-0.9f, 1 / 1.2f, beyond) *
                    SurfStep8(-2.6f, 1 / 2.6f, SurfLoad(&s.band[x]) - beyond) *
                    (0.10f + 0.90f * bubbles);
                const Float8 loose =
                    SurfStep8(0.6f, 1 / 0.9f, patch) *
                    SurfClamp8(beyond * 0.25f) *
                    SurfClamp8((19.0f - beyond) * (1 / 6.0f)) *
                    SurfMax(walls * 0.7f, bubbles * 0.75f);
                const Float8 many = SurfStep8(1.1f, 1 / 0.85f, patch);
                const Float8 flakes =
                    many * SurfMax(walls * 0.6f, bubbles * 0.8f) * 0.85f;
                const Float8 strong =
                    SurfClamp8(SurfMax(SurfMax(line, loose) * s.line,
                                       flakes * s.flakes));
                // Its age counts from when the sand began to dry.
                const Float8 lives =
                    ahead * 20.0f + s.line * (44.0f + 22.0f * life) +
                    (1.0f - s.line) * (24.0f + 14.0f * life + 16.0f * many);
                const Int8 out =
                    __builtin_convertvector(strong * 255 + 0.5f, Int8) |
                    __builtin_convertvector(
                        SurfMin(SurfMax(lives * 2.0f, 10.0f), 255.0f), Int8)
                        << 8;
                BeachShort8 cells;
                __builtin_memcpy(&cells, &s.foam[row + x], sizeof(cells));
                const Int8 kept = __builtin_convertvector(cells, Int8);
                cells = __builtin_convertvector(left ? out : kept, BeachShort8);
                __builtin_memcpy(&s.foam[row + x], &cells, sizeof(cells));
            }
            const Int8 print = BeachLoad(&s.prints[row + x]);
            if (SurfAny(print)) {
                const Float8 keep =
                    depth > 0.0f ? Float8(s.wipe) : Float8(1.0f);
                Int8 out = 0;
                for (int shift = 0; shift < 32; shift += 8) {
                    out |= __builtin_convertvector(
                               BeachByte(print, shift) * keep, Int8)
                           << shift;
                }
                BeachSave(&s.prints[row + x], out, 8);
            }
        }
    }
}

// Bubbles that thin out and pop. age in 1/20 s.
SURF_INLINE Float8 BeachFroth(const UINT16* from, Float8 age) {
    BeachShort8 cells;
    __builtin_memcpy(&cells, from, sizeof(cells));
    const Int8 cell = __builtin_convertvector(cells, Int8);
    const Float8 q =
        SurfClamp8((BeachByte(cell, 8) * 0.5f - age) * (1 / 22.0f));
    return SurfStep8(0.12f + 0.60f * (1.0f - q), 1 / 0.80f,
                     BeachByte(cell, 0) * (1 / 255.0f)) *
           SurfMin(q * 2.5f, 1.0f) * 0.80f;
}

// Eight pixels of the sand with its wetness, foam and prints.
SURF_INLINE Int8 BeachLook(const BeachScene& s,
                           size_t at,
                           int x,
                           const UINT32* damp,
                           bool below,
                           float v,
                           Float8 age,
                           Float8 depth) {
    const float per = 1 / 255.0f;
    const float slow = 41 + 46 * (1 - v * (1 / kBeachBar));
    const Int8 dry = BeachLoad(&s.dry[at]);
    BeachInk ink = {BeachByte(dry, 0), BeachByte(dry, 8), BeachByte(dry, 16)};
    if (SurfAny((age < kBeachDry) | (depth > 0.0f))) {
        const Float8 quiet = SurfLoad(&s.calm[x]);
        const Int8 film = BeachLoad(&damp[s.dampAt[x >> 3]]);
        Float8 ripple = BeachByte(BeachLoad(&s.ground[at]), 8);
        if (s.mixing) {
            ripple += (BeachByte(BeachLoad(&s.next[at]), 8) - ripple) *
                      BeachChanged(s, x, v);
        }
        ripple = (ripple * per - 0.5f) * 2.0f * SurfLoad(&s.rippled[x]);
        // The crests of the ripples dry first.
        const Float8 lasts = SurfMin(
            SurfMax(slow + (BeachByte(film, 24) * per - 0.5f) * 78.0f -
                        11.0f * ripple,
                    16.0f),
            120.0f);
        const Float8 a = SurfMax(age, 0.0f) * 20.0f;
        const Float8 slower = a * (1 / kBeachSlow);
        Float8 wet =
            0.60f * SurfStep8(-0.5f, 1.0f, (lasts - slower) * (1 / 56.0f)) +
            0.40f *
                SurfStep8(0.0f, 1 / 90.0f, lasts * 1.25f + 40.0f - slower);
        wet = SurfMax(wet, SurfStep8(0.0f, SurfLoad(&s.soak[x]), depth));
        const Int8 soaked = BeachLoad(&s.wet[at]);
        ink.b += (BeachByte(soaked, 0) - ink.b) * wet;
        ink.g += (BeachByte(soaked, 8) - ink.g) * wet;
        ink.r += (BeachByte(soaked, 16) - ink.r) * wet;

        // The last film of water mirrors the sky and runs back in silky
        // threads.
        const Float8 bare = SurfClamp8(depth * -0.7f);
        const Float8 threads = (BeachByte(film, 8) * per - 0.5f) * 6.0f *
                               (1.0f - 0.6f * quiet);
        const Float8 thin =
            SurfMin(a * 0.2f, 1.0f) * SurfExp8(a * (-1 / 26.0f)) * bare;
        const Float8 sheet = BeachByte(film, 0) * per * (1.0f - 0.45f * quiet) *
                             bare *
                             (0.30f * SurfExp8(a * (-1 / 7.0f)) +
                              0.27f * SurfExp8(a * (-1 / 46.0f)));
        const Float8 mirror =
            SurfClamp8(sheet * (1.0f + 0.09f * threads) +
                       SurfMax(threads, 0.0f) * thin * 0.045f);
        const Float8 warm = BeachByte(film, 16) * per;
        const Float8 glow = threads * thin * (0.016f * 255);
        ink.b += (229.5f - 51.0f * warm - ink.b) * mirror + glow;
        ink.g += (206.6f + 7.6f * warm - ink.g) * mirror + glow;
        ink.r += (188.7f + 66.3f * warm - ink.r) * mirror + glow;

        BeachShort8 cells;
        __builtin_memcpy(&cells, &s.foam[at], sizeof(cells));
        const Int8 any = __builtin_convertvector(cells, Int8);
        if (SurfAny((any != 0) & (a < 128.0f))) {
            const Float8 faint = (1.0f - 0.55f * quiet) * bare;
            if (below && x > 0) {
                // A thin shadow below it.
                const Float8 shadow =
                    0.22f * BeachFroth(&s.foam[at - s.stride - 1], a) * faint;
                ink.b *= 1.0f - shadow;
                ink.g *= 1.0f - shadow;
                ink.r *= 1.0f - shadow;
            }
            const Float8 foam = BeachFroth(&s.foam[at], a) * faint;
            ink.b += (225.7f - ink.b) * foam;
            ink.g += (243.5f - ink.g) * foam;
            ink.r += (255.0f - ink.r) * foam;
        }
    }
    const Int8 print = BeachLoad(&s.prints[at]);
    if (SurfAny(print)) {
        const Float8 kept = SurfLoad(&s.kept[x]);
        const Float8 rest = 1.0f - BeachByte(print, 24) * per * kept;
        ink.b = ink.b * rest + BeachByte(print, 0) * kept;
        ink.g = ink.g * rest + BeachByte(print, 8) * kept;
        ink.r = ink.r * rest + BeachByte(print, 16) * kept;
    }
    return BeachPack(ink, 255);
}

// Most of the sand changes so slowly that a row is painted anew only in every
// fourth frame. What the water has just left changes all the time.
SURF_INLINE void BeachDrawSand(BeachScene& s) {
    const float perPixel = 1 / s.unit;
    for (int y = 0; y < s.height; y++) {
        const float v = (y + 0.5f) * perPixel;
        const float part = (y + 0.5f) / s.height;
        const size_t row = static_cast<size_t>(y) * s.stride;
        const UINT32* damp = &s.damp[static_cast<size_t>(y) * (s.tile + 8)];
        UINT32* line = s.pixels + static_cast<size_t>(y) * s.width;
        const bool due = s.due[y] || (y + s.turn) % 4 == 0;
        s.due[y] = 0;
        for (int x = 0; x < s.width; x += 8) {
            const Float8 age = s.now - SurfLoad(&s.left[row + x]);
            const Float8 depth = SurfLoad(&s.front[x]) - v + kBeachEdge;
            bool fresh = due;
            if (!fresh) {
                BeachShort8 cells;
                __builtin_memcpy(&cells, &s.foam[row + x], sizeof(cells));
                const Int8 cell = __builtin_convertvector(cells, Int8);
                fresh = SurfAny(
                    ((depth <= 0.0f) &
                     ((age < 1.6f) |
                      (((cell & 0xFF) > 24) &
                       (BeachByte(cell, 8) > age * 40.0f)))) |
                    ((depth > 0.0f) &
                     (depth * SurfLoad(&s.soak[x]) < 1.4f)));
            }
            if (fresh) {
                BeachSave(&s.still[row + x],
                          BeachLook(s, row + x, x, damp, y > 0, v, age,
                                    depth),
                          8);
            }
            const Int8 still = BeachLoad(&s.still[row + x]);
            const Float8 top = SurfLoad(&s.lightTop[x]);
            const Float8 light =
                top + (SurfLoad(&s.lightBottom[x]) - top) * part;
            const BeachInk ink = {
                BeachByte(still, 0) * (1.0f + 0.07f * light),
                BeachByte(still, 8) * (1.0f + 0.135f * light),
                BeachByte(still, 16) * (1.0f + 0.18f * light)};
            BeachSave(line + x, BeachPack(ink, 255), s.width - x);
        }
    }
}

SURF_INLINE void BeachCastShade(BeachScene& s) {
    const Float8 steps = {0.5f, 1.5f, 2.5f, 3.5f, 4.5f, 5.5f, 6.5f, 7.5f};
    for (const auto& b : s.blades) {
        const float ex = b.x + b.length * b.c;
        const float ey = b.y + b.length * b.s;
        const int top =
            std::max(static_cast<int>(std::min(b.y, ey) - b.radius), 0);
        const int bottom =
            std::min(static_cast<int>(std::max(b.y, ey) + b.radius) + 1,
                     s.height);
        const float low = std::max(std::min(b.x, ex) - b.radius, 0.0f);
        const float high = std::min(std::max(b.x, ex) + b.radius,
                                    static_cast<float>(s.width));
        const bool steep = std::abs(b.s) > 0.12f;
        const float slope = steep ? b.c / b.s : 0;
        const float half = steep ? b.radius / std::abs(b.s) : 0;
        const float perLength = 1 / b.length;
        const float perSquare = 1 / (b.radius * b.radius);
        for (int y = top; y < bottom; y++) {
            const float dy = y + 0.5f - b.y;
            float from = low;
            float to = high;
            if (steep) {
                from = std::max(from, b.x + dy * slope - half);
                to = std::min(to, b.x + dy * slope + half);
            }
            float* line = &s.clear[static_cast<size_t>(y) * s.stride];
            // One block may stand over the end, there is room for it.
            for (int x = static_cast<int>(from); x < to; x += 8) {
                const Float8 dx = x + steps - b.x;
                const Float8 along = dx * b.c + dy * b.s;
                const Float8 across = dy * b.c - dx * b.s;
                const Float8 over =
                    along - SurfMin(SurfMax(along, 0.0f), b.length);
                const Float8 q = along * perLength;
                const Float8 form = SurfMax(
                    SurfClamp8(SurfMin(q * b.rise, (1.0f - q) * b.fall)),
                    b.least);
                const Float8 e = SurfMax(
                    1.0f - (across * across + over * over) * perSquare, 0.0f);
                const Float8 light = 1.0f - b.strength * form * e * e;
                const Float8 old = SurfLoad(line + x);
                BeachSave(line + x,
                          b.joined ? SurfMin(old, light) : old * light);
            }
        }
    }
}

SURF_INLINE void BeachFinishRows(BeachScene& s) {
    const float perPixel = 1 / s.unit;
    const float per = 1 / 255.0f;
    const BeachSpan all = {0, s.width};
    for (int y = 0; y < s.rows; y++) {
        const bool bar = y < s.height;
        const bool water = y < s.seaRows;
        const float v = (y + 0.5f) * perPixel;
        const size_t row = static_cast<size_t>(y) * s.width;
        if (!bar && !water) {
            __builtin_memset(s.pixels + row, 0, s.width * sizeof(UINT32));
            continue;
        }
        // Nothing may reach the last row.
        const float end = SurfClamp((s.seaRows - y) * perPixel * (1 / 7.0f));
        const float beyond = 0.8f * SurfStep(0, 1, (kBeachBar - v) / 45);
        const BeachSpan* spans = water ? &all : s.shaded.data();
        const size_t count = water ? 1 : s.shaded.size();
        for (size_t k = 0; k < count; k++) {
            const int to = std::min(spans[k].to, s.width);
            for (int x = spans[k].from; x < to; x += 8) {
                const int columns = s.width - x;
                const Int8 sea =
                    water ? BeachLoad(s.sea + row + x, columns) : Int8(0);
                Float8 shade = 0.0f;
                if (bar) {
                    shade = 1.0f - SurfLoad(&s.clear[static_cast<size_t>(y) *
                                                         s.stride +
                                                     x]);
                    if (!SurfAny((sea != 0) | (shade > 0.004f))) {
                        continue;
                    }
                }
                const Float8 quiet = SurfLoad(&s.calm[x]);
                shade *= 1.0f - 0.40f * quiet;
                BeachInk ink = {Float8(0.0f), Float8(0.0f), Float8(0.0f)};
                if (bar) {
                    const Int8 sand = BeachLoad(s.pixels + row + x, columns);
                    ink.b = BeachByte(sand, 0) * (1.0f - 0.290f * shade);
                    ink.g = BeachByte(sand, 8) * (1.0f - 0.345f * shade);
                    ink.r = BeachByte(sand, 16) * (1.0f - 0.300f * shade);
                }
                Int8 alpha = bar ? Int8(255) : Int8(0);
                if (SurfAny(sea)) {
                    Float8 b = BeachByte(sea, 0) * per;
                    Float8 g = BeachByte(sea, 8) * per;
                    Float8 r = BeachByte(sea, 16) * per;
                    Float8 a = BeachByte(sea, 24) * per;
                    // Without the dark film of the wave picture, this sand gets
                    // wet by itself. Its line at the highest place is weak.
                    const Float8 front = SurfLoad(&s.front[x]) + 1.0f - v;
                    Float8 keep = SurfClamp8((b - 0.02f) * 14.0f);
                    keep *= SurfMax(SurfClamp8(1.3f + front * SurfLoad(
                                                              &s.trail[x])),
                                    bar ? 0.12f : 0.0f) *
                            (bar ? 1.0f : end);
                    // A little richer and warmer.
                    const Float8 grey = (b + g + r) * 0.1f;
                    b = (b * 1.3f - grey) * 0.955f * keep;
                    g = (g * 1.3f - grey) * keep;
                    r = (r * 1.3f - grey) * 1.05f * keep;
                    a *= keep;
                    if (bar) {
                        const Float8 dim =
                            1.0f - 0.34f * quiet * SurfClamp8(r * 2.0f - 0.5f);
                        const Float8 cast = beyond * shade;
                        // Sand under water loses its red.
                        const Float8 deep = SurfClamp8(a - r * dim);
                        const Float8 rest = 1.0f - a;
                        ink.b = ink.b * (1.0f - 0.06f * deep) * rest +
                                b * dim * (1.0f - 0.290f * cast) * 255;
                        ink.g = ink.g * (1.0f - 0.25f * deep) * rest +
                                g * dim * (1.0f - 0.345f * cast) * 255;
                        ink.r = ink.r * (1.0f - 0.70f * deep) * rest +
                                r * dim * (1.0f - 0.300f * cast) * 255;
                    } else {
                        ink.b = SurfMin(b, a) * 255;
                        ink.g = SurfMin(g, a) * 255;
                        ink.r = SurfMin(r, a) * 255;
                        alpha = __builtin_convertvector(a * 255 + 0.5f, Int8);
                    }
                }
                BeachSave(s.pixels + row + x, BeachPack(ink, alpha), columns);
            }
        }
    }
}

SURF_INLINE void BeachWork(BeachScene& scene, BeachTask task) {
    switch (task) {
        case BeachTask::colour:
            BeachColourSand(scene);
            break;
        case BeachTask::commit:
            BeachCommit(scene);
            break;
        case BeachTask::cover:
            BeachCoverSand(scene);
            break;
        case BeachTask::sand:
            BeachDrawSand(scene);
            break;
        case BeachTask::shade:
            BeachCastShade(scene);
            break;
        case BeachTask::finish:
            BeachFinishRows(scene);
            break;
    }
}

SURF_FAST void BeachWorkFast(BeachScene& scene,
                                                       BeachTask task) {
    BeachWork(scene, task);
}

void BeachWorkAnywhere(BeachScene& scene, BeachTask task) {
    BeachWork(scene, task);
}

// Distance to the nearest point of a SurfCells for one row of the wave table,
// eight columns at a time. Writes up to seven values more than count.
SURF_INLINE void BeachNearest(const SurfCells& cells,
                              float y,
                              int count,
                              float* out) {
    const float step = static_cast<float>(cells.columns) / count;
    const int middle = static_cast<int>(std::floor(y));
    const float* rows[3];
    for (int j = 0; j < 3; j++) {
        rows[j] = &cells.points[static_cast<size_t>(
                                    SurfWrap(middle + j - 1, cells.rows)) *
                                cells.columns * 2];
    }
    const Float8 steps = {0.5f, 1.5f, 2.5f, 3.5f, 4.5f, 5.5f, 6.5f, 7.5f};
    for (int cell = 0, x = 0; x < count; cell++) {
        // The columns whose middle lies in this cell.
        const int to =
            cell + 1 < cells.columns
                ? std::clamp(static_cast<int>(
                                 std::ceil((cell + 1) / step - 0.5f)),
                             x, count)
                : count;
        for (; x < to; x += 8) {
            const Float8 u = (x + steps) * step;
            Float8 best = 81.0f;
            for (int j = 0; j < 3; j++) {
                for (int i = cell - 1; i <= cell + 1; i++) {
                    const float* point =
                        rows[j] + SurfWrap(i, cells.columns) * 2;
                    const Float8 dx = i + point[0] - u;
                    const float dy = middle + j - 1 + point[1] - y;
                    best = SurfMin(best, dx * dx + dy * dy);
                }
            }
            BeachSave(out + x, __builtin_elementwise_sqrt(best));
        }
        x = to;
    }
}

SURF_FAST void BeachNearestFast(
    const SurfCells& cells, float y, int count, float* out) {
    BeachNearest(cells, y, count, out);
}

void BeachNearestAnywhere(const SurfCells& cells,
                          float y,
                          int count,
                          float* out) {
    BeachNearest(cells, y, count, out);
}

// The tables of SurfStage, the same as it makes them but in a small part of the
// time: whole rows at once instead of each place on its own.
struct BeachStage : SurfStage {
    BeachStage(int width, int bar, int below) : SurfStage(8, 1, 0, 0) {
        this->width = width;
        this->bar = bar;
        height = bar + below;
        stride = (width + 7) & ~7;
        unit = bar / kSurfHeight;
        tileWidth = std::max(static_cast<int>(kSurfTileWidth * unit), 256);
        tileHeight = std::max(static_cast<int>(kSurfTileHeight * unit), 64);
        MakeTile();
        MakeBends();
    }

private:
    // Rows of a SurfNoise. at and part: where each column lies between them.
    struct Rows {
        SurfNoise noise;
        std::vector<int> at;
        std::vector<float> part;
        std::vector<float> line;

        Rows(int columns, int rows, UINT32 seed, int count, float step)
            : noise(columns, rows, seed),
              at(count),
              part(count),
              line(static_cast<size_t>(columns) + 1) {
            for (int x = 0; x < count; x++) {
                const float u = (x + 0.5f) * step;
                const float left = std::floor(u);
                const float t = u - left;
                at[x] = SurfWrap(static_cast<int>(left), columns);
                part[x] = t * t * (3 - 2 * t);
            }
        }

        void Add(float y, float gain, std::vector<float>& out) {
            const float top = std::floor(y);
            const float t = y - top;
            const float v = t * t * (3 - 2 * t);
            const int row = SurfWrap(static_cast<int>(top), noise.rows);
            const int columns = noise.columns;
            const float* a = &noise.grid[static_cast<size_t>(row) * columns];
            const float* b = &noise.grid[static_cast<size_t>(
                                             (row + 1) % noise.rows) *
                                         columns];
            for (int i = 0; i < columns; i++) {
                line[i] = gain * (a[i] * (1 - v) + b[i] * v);
            }
            line[columns] = line[0];
            for (size_t x = 0; x < at.size(); x++) {
                const float* from = &line[at[x]];
                out[x] += from[0] + (from[1] - from[0]) * part[x];
            }
        }
    };

    void MakeTile() {
        static const bool fast = SurfHasFast();
        const auto nearest = fast ? BeachNearestFast : BeachNearestAnywhere;
        tile.resize(static_cast<size_t>(tileWidth) * tileHeight);
        const SurfCells big(120, 15, 2);
        const SurfCells small(240, 30, 12);
        const SurfCells bubbles(480, 60, 3);
        Rows wide(48, 6, 4, tileWidth, 48.0f / tileWidth);
        Rows fine(120, 15, 5, tileWidth, 120.0f / tileWidth);
        std::vector<float> values[3];
        for (auto& row : values) {
            row.resize(static_cast<size_t>(tileWidth) + 8);
        }
        std::vector<float> density;
        for (int y = 0; y < tileHeight; y++) {
            const float v = (y + 0.5f) / tileHeight;
            nearest(big, v * 15, tileWidth, values[0].data());
            nearest(small, v * 30, tileWidth, values[1].data());
            nearest(bubbles, v * 60, tileWidth, values[2].data());
            density.assign(tileWidth, 0);
            wide.Add(v * 6, 0.6f, density);
            fine.Add(v * 15, 0.4f, density);
            UINT32* out = &tile[static_cast<size_t>(y) * tileWidth];
            for (int x = 0; x < tileWidth; x++) {
                out[x] = BeachPackByte(values[0][x] / 1.25f) |
                         BeachPackByte(values[1][x] / 1.25f) << 8 |
                         BeachPackByte(values[2][x] / 1.25f) << 16 |
                         BeachPackByte(density[x]) << 24;
            }
        }
    }

    void MakeBends() {
        const float step = 1 / unit;
        Rows wide(97, 7, 21, stride, step / 40);
        Rows fine(211, 17, 22, stride, step / 16);
        Rows down(89, 7, 23, stride, step / 40);
        bendX.resize(static_cast<size_t>(stride) * height);
        bendY.resize(bendX.size());
        std::vector<float> across;
        std::vector<float> along;
        // Kept above 0 so that the conversion to whole numbers rounds down.
        constexpr int kUp = 256;
        for (int y = 0; y < height; y++) {
            const float v = (y + 0.5f) / unit;
            across.assign(stride, kUp + 0.5f - 16 * unit);
            along.assign(stride, kUp + 0.5f - 9 * unit);
            wide.Add(v * 1.5f / 40, 22 * unit, across);
            fine.Add(v / 8, 10 * unit, across);
            down.Add(v * 1.5f / 40, 18 * unit, along);
            short* outX = &bendX[static_cast<size_t>(y) * stride];
            short* outY = &bendY[static_cast<size_t>(y) * stride];
            for (int x = 0; x < stride; x++) {
                outX[x] = static_cast<short>(static_cast<int>(across[x]) - kUp);
                outY[x] = static_cast<short>(static_cast<int>(along[x]) - kUp);
            }
        }
    }
};

class BeachSkin final : public Skin {
public:
    BeachSkin(const SkinView& view, UINT32 seed)
        : unit_(view.height / kBeachBar),
          span_(view.width / unit_),
          spill_(PickSpill(view)),
          pace_(std::clamp(view.pace, 0.25f, 4.0f)),
          random_(seed),
          ground_(span_, random_),
          stage_(view.width, view.height, GetSurfBelow(spill_, view.height)),
          model_(unit_) {
        PrepareRows(view);
        PreparePatterns();
        for (int y = 0; y < scene_.height; y++) {
            const size_t row = static_cast<size_t>(y) * scene_.stride;
            ground_.Paint(y, unit_, scene_.stride, &scene_.ground[row]);
        }
        ground_.Change(random_);
        calm_.resize(view.width);
        for (int x = 0; x < view.width; x++) {
            calm_[x] = CalmOf(view, x);
        }
        ApplyLayout(view);
        PreparePieces();
        PlacePalms();
        Begin();
    }

    int FramesPerSecond() const override {
        if (sea_.wave && sea_.big && last_ > sea_.start + sea_.first - 1.6 &&
            last_ < sea_.start + sea_.gone) {
            return 60;
        }
        return quick_ - last_ < 1.6 ? 30 : 20;
    }

    void Draw(double time, const SkinView& view, SurfFrame& frame) override {
        BeachScene& s = scene_;
        const int below = std::max(view.below, 0);
        const size_t size = static_cast<size_t>(s.width) * (s.height + below);
        if (frame.pixels.size() != size) {
            frame.pixels.assign(size, 0);
        }
        const double before = last_;
        last_ = time > last_ ? time : last_;
        const float step = static_cast<float>(std::min(last_ - before, 10.0));
        SetClock(step);
        quick_ = kBeachNever;

        EaseLayout(step, view);
        RunSea();
        PaintNextGround();
        RunWalks();
        for (auto& crab : crabs_) {
            RunCrab(crab, step);
        }
        RunFinds();
        CastLight();
        CastShadows();

        s.pixels = frame.pixels.data();
        s.turn = (s.turn + 1) % 4;
        Work(BeachTask::sand);
        DrawPrints(frame);
        DrawHoles(frame);
        for (const auto& find : finds_) {
            const float alpha = find.alpha * Fade(find.nowX);
            Stamp(frame, find.sprite, find.nowX, find.nowY, alpha);
        }
        for (const auto& crab : crabs_) {
            if (crab.state != Crab::away) {
                // The picture has been painted for this part of a pixel.
                Stamp(frame, crab.sprite, std::floor(crab.x * unit_) / unit_,
                      std::floor(crab.nowY * unit_) / unit_,
                      crab.alpha * Fade(crab.x));
            }
        }
        frame.rows = std::clamp(s.seaRows, s.height, s.height + below);
        s.rows = frame.rows;
        Work(BeachTask::finish);
    }

private:
    static constexpr float kFoot = 24.5f;  // length of a step
    static constexpr float kPress = 0.18f;

    // A wave and when it comes. Its times count from start.
    struct Sea {
        std::unique_ptr<SurfWave> wave;
        SurfKind kind = kSurfSmall;
        bool big = false;
        double start = 0;
        float first = 0;  // the first water is seen
        float gone = 0;   // the last one
        float end = 0;
    };

    struct Leaf {
        float size;
        float turn;
    };
    struct Frond {
        float angle;
        float length;
        float bend;
        float starts[4];
        std::vector<Leaf> leaves;
    };
    struct Palm {
        float x;
        float y;
        float size;
        UINT32 row;
        std::vector<Frond> fronds;
    };

    // Something the water has left on the sand.
    struct Find {
        enum State { resting, coming, leaving };
        State state = resting;
        int kind = 0;
        UINT32 seed = 0;
        float size = 1;
        float radius = 8;
        float x = 0;
        float y = 0;
        float angle = 0;
        float drift = 0;
        float spin = 0;
        // In this frame.
        float nowX = 0;
        float nowY = 0;
        float nowAngle = 0;
        float alpha = 1;
        float painted = 99;
        BeachSprite sprite;
    };

    struct Crab {
        enum State { away, rising, out, digging };
        enum Mood { still, eating, waving, looking };
        State state = away;
        Mood mood = still;
        BeachCrabLook look{};
        double since = 0;
        double until = 0;  // of what it does now
        double escape = kBeachNever;
        float x = 0;
        float y = 0;
        float fromX = 0;
        float fromY = 0;
        float toX = 0;
        float toY = 0;
        double runFrom = 0;
        double runTo = 0;
        float walked = 0;
        float pinned = 0;
        float claw = 1;  // which one it waves with
        float lead = 2;  // seconds before the water that it reacts
        float moodStart = 0;
        int balls = 0;
        int seenSea = -1;
        // In this frame.
        BeachCrabPose pose;
        float nowY = 0;
        float alpha = 1;
        BeachCrabPose painted{-9};
        float paintedX = -9;
        float paintedY = -9;
        BeachSprite sprite;
    };

    struct Step {
        double at;
        float x;
        float y;
        float angle;
        float size;
        BeachPrint kind;
        signed char side;
    };
    struct Fresh {
        BeachSprite sprite;
        double at;
        float x;
        float y;
    };
    struct Halo {
        double at;
        float x;
        float y;
        float power;
    };
    struct Hole {
        float x;
        float y;
        double at;
        float lasts;
        float radius;
        bool pressed;
    };
    struct Gull {
        double start = kBeachNever;
        double end = 0;
        float x = 0;
        float y = 0;
        float moveX = 0;
        float moveY = 0;
        float size = 1;
        float beat = 0;
        UINT32 row = 0;
    };

    // --- Small helpers ---

    static int PickSpill(const SkinView& view) {
        for (int spill = 2; spill > 0; spill--) {
            if (GetSurfBelow(spill, view.height) <= view.below) {
                return spill;
            }
        }
        return 0;
    }

    // Also 0 for what is not a number, or it would stay in the eased values.
    static float CalmOf(const SkinView& view, int x) {
        return x < static_cast<int>(view.calm.size()) && view.calm[x] > 0
                   ? std::min(view.calm[x], 1.0f)
                   : 0;
    }

    void Work(BeachTask task) {
        static const bool fast = SurfHasFast();
        (fast ? BeachWorkFast : BeachWorkAnywhere)(scene_, task);
    }

    UINT32 NewSeed() {
        return static_cast<UINT32>(random_() * 16777216.0f) + 1;
    }

    bool Chance(float part) { return random_() < part; }

    float Sign() { return Chance(0.5f) ? 1.0f : -1.0f; }

    int Column(float x) const {
        return static_cast<int>(
            std::clamp(x * unit_, 0.0f, scene_.width - 1.0f));
    }

    // 0 where text is, now.
    float Fade(float x) const { return fade_[Column(x)]; }

    // No text and no end of the taskbar around a place, now and soon.
    bool Open(float x, float margin) const {
        if (x - margin < 0 || x + margin > span_) {
            return false;
        }
        const int to = Column(x + margin);
        for (int i = Column(x - margin); i <= to; i++) {
            if (shut_[i] > 0.05f) {
                return false;
            }
        }
        return true;
    }

    // left holds floats, so they must stay small.
    void SetClock(float step) {
        BeachScene& s = scene_;
        if (last_ - base_ > 600) {
            const float shift = static_cast<float>(last_ - base_);
            for (auto& value : s.left) {
                value = std::max(value - shift, -1000.0f);
            }
            base_ = last_;
        }
        s.now = static_cast<float>(last_ - base_);
        s.step = step;
    }

    // --- Preparation ---

    void PrepareRows(const SkinView& view) {
        BeachScene& s = scene_;
        s.width = view.width;
        s.height = view.height;
        s.stride = ((view.width + 7) & ~7) + 8;
        s.unit = unit_;
        const size_t size = static_cast<size_t>(s.stride) * s.height;
        for (auto* layer : {&s.ground, &s.next, &s.dry, &s.wet, &s.prints,
                            &s.still}) {
            layer->assign(size, 0);
        }
        s.due.assign(s.height, 1);
        s.left.assign(size, -1000);
        s.foam.assign(size, 0);
        s.clear.assign(size, 1);
        for (auto* row :
             {&s.tone, &s.softly, &s.rippled, &s.grainy, &s.calm, &s.kept,
              &s.mix, &s.front, &s.before, &s.soak, &s.peak, &s.rim, &s.band,
              &s.trail, &s.lightTop, &s.lightBottom, &shut_, &fade_,
              &sunny_}) {
            row->assign(s.stride, 0);
        }
        s.front.assign(s.stride, kBeachNowhere);
        s.before.assign(s.stride, kBeachNowhere);
    }

    // The patterns are chosen anew for each wave by moving them along.
    void PreparePatterns() {
        BeachScene& s = scene_;
        s.tile = std::clamp(static_cast<int>(kBeachTile * unit_), 256, 4096);
        const float width = s.tile / unit_;
        const float step = 1 / unit_;
        const int line = s.tile + 8;
        SurfRandom random(NewSeed());
        s.damp.resize(static_cast<size_t>(line) * s.height);
        s.froth.resize(s.damp.size());
        s.dampAt.resize(s.stride / 8);
        MoveDamp(0, s.stride / 8, static_cast<int>(random() * s.tile));

        auto noise = [&](float along, float across, float degrees) {
            return BeachNoise(along, across, degrees, width, random);
        };
        const BeachNoise sheetWide = noise(90, 7, 5);
        const BeachNoise sheetFine = noise(18, 3, 6);
        const BeachNoise sky = noise(140, 20, 6);
        const BeachNoise lastWide = noise(130, 8, 6);
        const BeachNoise lastFine = noise(30, 5, 12);
        const BeachNoise lastGrain = noise(1.6f, 1.3f, 0);
        const BeachNoise lastDots = noise(6, 2.5f, 15);
        // Threads open like fans: they lean to the left here, to the right
        // there.
        const BeachNoise fan = noise(70, 60, 0);
        const BeachNoise some = noise(50, 20, 0);
        std::vector<BeachNoise> thin;
        std::vector<BeachNoise> thick;
        static constexpr float kLeans[5] = {46, 60, 75, 108, 126};
        for (float lean : kLeans) {
            thin.push_back(noise(11, 1.5f, lean));
            thick.push_back(noise(16, 3.2f, lean));
        }
        const BeachNoise fizz = noise(1.05f, 0.95f, 0);
        const BeachNoise clots = noise(3.5f, 1.6f, 0);
        const BeachNoise patch = noise(17, 3.3f, -3);
        const BeachNoise crumbs = noise(6, 2.5f, 0);
        const BeachNoise lifeWide = noise(7, 3, 0);
        const BeachNoise lifeFine = noise(1.8f, 1.6f, 0);

        std::vector<float> work;
        std::vector<float> rows;
        const int count = s.tile;
        for (int y = 0; y < s.height; y++) {
            const float v = (y + 0.5f) * step;
            rows.assign(static_cast<size_t>(count) * 11, 0);
            float* at[11];
            for (int i = 0; i < 11; i++) {
                at[i] = rows.data() + static_cast<size_t>(count) * i;
            }
            auto add = [&](int row, const BeachNoise& from, float gain) {
                from.Add(0, v, step, count, gain, work, at[row]);
            };
            add(0, sheetWide, .30f);
            add(0, sheetFine, .14f);
            add(1, sky, .32f);
            add(2, lastWide, 11);
            add(2, lastFine, 5);
            add(2, lastGrain, 4.5f);
            add(2, lastDots, 1.5f);
            add(3, fan, 1);
            add(4, some, 1);
            for (int i = 0; i < 5; i++) {
                add(5 + i, thin[i], .75f);
                add(5 + i, thick[i], .6f);
            }
            UINT32* damp = &s.damp[static_cast<size_t>(y) * line];
            for (int x = 0; x < count; x++) {
                float thread = 0;
                for (int i = 0; i < 5; i++) {
                    const float away = std::abs(at[3][x] - (i - 2) * .75f);
                    thread += std::max(1 - away / .75f, 0.0f) * at[5 + i][x];
                }
                thread *= 1.5f * SurfStep(-.7f, .9f, at[4][x]);
                damp[x] = BeachPackByte(SurfStep(0, 1, .60f + at[0][x])) |
                          BeachPackByte(thread / 6 + .5f) << 8 |
                          BeachPackByte(SurfStep(0, 1, .74f + at[1][x])) << 16 |
                          BeachPackByte(at[2][x] / 78 + .5f) << 24;
            }

            rows.assign(rows.size(), 0);
            add(0, fizz, 1.3f);
            add(0, clots, .5f);
            add(1, patch, .94f);
            add(1, crumbs, .34f);
            add(2, lifeWide, .73f);
            add(2, lifeFine, .68f);
            for (int k = 0; k < 3; k++) {
                AddWalls(k == 0 ? 7.5f : k == 1 ? 4.6f : 2.9f, 71 + k, v, step,
                         count, at[3 + k]);
            }
            UINT32* froth = &s.froth[static_cast<size_t>(y) * line];
            for (int x = 0; x < count; x++) {
                const float fine = .5f + .5f * BeachTanh(at[0][x]);
                froth[x] = BeachPackByte(.72f * fine + .32f * at[4][x] +
                                         .30f * at[5][x]) |
                           BeachPackByte(at[3][x]) << 8 |
                           BeachPackByte(at[1][x] / 6 + .5f) << 16 |
                           BeachPackByte(at[2][x] / 6 + .5f) << 24;
            }
            for (int x = 0; x < 8; x++) {
                damp[count + x] = damp[x];
                froth[count + x] = froth[x];
            }
        }
        SoftenFroth(line);
    }

    // Bubbles without hard corners.
    void SoftenFroth(int line) {
        std::vector<UINT32>& froth = scene_.froth;
        const std::vector<UINT32> from = froth;
        const int height = scene_.height;
        const float side = std::clamp(0.17f * unit_, 0.05f, 0.24f);
        const float weights[3] = {side, 1 - 2 * side, side};
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < line; x++) {
                float bubbles = 0;
                float walls = 0;
                for (int j = 0; j < 3; j++) {
                    const size_t row =
                        std::clamp(y + j - 1, 0, height - 1) *
                        static_cast<size_t>(line);
                    for (int i = 0; i < 3; i++) {
                        const UINT32 cell =
                            from[row + std::clamp(x + i - 1, 0, line - 1)];
                        const float weight = weights[i] * weights[j];
                        bubbles += weight * (cell & 0xFF);
                        walls += weight * (cell >> 8 & 0xFF);
                    }
                }
                UINT32& cell = froth[static_cast<size_t>(y) * line + x];
                cell = (cell & 0xFFFF0000) |
                       static_cast<UINT32>(walls + 0.5f) << 8 |
                       static_cast<UINT32>(bubbles + 0.5f);
            }
        }
    }

    // The walls between bubbles of about this size, 0 to 1.
    static void AddWalls(float size,
                         UINT32 row,
                         float y,
                         float step,
                         int count,
                         float* out) {
        const int columns =
            std::max(static_cast<int>(std::lround(count * step / size)), 3);
        const float cell = count * step / columns;
        const int line = static_cast<int>(y / size);
        // Three rows of bubbles are near enough.
        std::array<std::vector<std::pair<float, float>>, 3> points;
        for (int j = 0; j < 3; j++) {
            points[j].resize(static_cast<size_t>(columns) + 2);
            for (int i = 0; i < columns + 2; i++) {
                const int wrapped = SurfWrap(i - 1, columns);
                const long long place = (line + j) * 100000LL + wrapped;
                points[j][i] = {
                    (i - 1 + BeachHash(row, place)) * cell,
                    (line + j - 1 + BeachHash(row + 100, place)) * size};
                const float dy = points[j][i].second - y;
                points[j][i].second = dy * dy;
            }
        }
        for (int x = 0; x < count; x++) {
            const float u = (x + 0.5f) * step;
            const int at = std::min(static_cast<int>(u / cell), columns - 1);
            float first = 1e9f;
            float second = 1e9f;
            for (const auto& points3 : points) {
                for (int i = 0; i < 3; i++) {
                    const auto [px, dy] = points3[at + i];
                    const float square = (px - u) * (px - u) + dy;
                    if (square < first) {
                        second = first;
                        first = square;
                    } else {
                        second = std::min(second, square);
                    }
                }
            }
            out[x] = std::max(
                1 - (std::sqrt(second) - std::sqrt(first)) / 1.5f, 0.0f);
        }
    }

    void MoveDamp(int from, int to, int shift) {
        BeachScene& s = scene_;
        for (int i = from; i < to; i++) {
            s.dampAt[i] = (i * 8 + shift) % s.tile;
        }
    }

    // Small pieces that are used again and again.
    void PreparePieces() {
        auto dent = [&](float size, auto shape, BeachModel::Press press) {
            BeachSprite sprite;
            model_.Begin(size, size, 0);
            shape();
            model_.Finish(sprite, press);
            return sprite;
        };
        for (auto& pin : pins_) {
            const float x = random_(-.3f, .3f);
            const float y = random_(-.3f, .3f);
            pin = dent(5, [&] { model_.Ball(x, y, .62f, {}); },
                       {.6f, .25f, .25f, .5f, .32f, .15f});
        }
        pore_ = dent(7, [&] { model_.Ball(0, 0, .85f, {}); },
                     {1.2f, .25f, .3f, .62f, .42f, .20f});
        burrow_ = dent(13,
                       [&] {
                           model_.Ball(0, 0, 1.9f, {});
                           model_.Ball(.7f, .3f, 1.7f, {});
                       },
                       {1.1f, .25f, .3f, .62f, .42f, .20f});
        hollow_ = dent(20,
                       [&] {
                           model_.Ball(0, 0, 4.2f, {});
                       },
                       {.45f, .25f, .3f, .62f, .42f, .20f});
        for (auto& ball : balls_) {
            model_.Begin(8, 8, 0);
            model_.Ball(0, 0, random_(.75f, 1.15f), {.98f, .78f, .56f});
            model_.Finish(ball, 2, .36f, .05f);
        }
    }

    // --- The changing layout ---

    void EaseLayout(float step, const SkinView& view) {
        bool changed = false;
        const float part = 1 - std::exp(-step / 0.35f);
        for (int x = 0; x < scene_.width; x++) {
            const float goal = CalmOf(view, x);
            const float away = goal - calm_[x];
            if (away != 0) {
                calm_[x] = std::abs(away) < 0.004f ? goal
                                                   : calm_[x] + away * part;
                changed = true;
            }
        }
        if (changed) {
            ApplyLayout(view);
        }
    }

    // The low sun falls on the empty stretches, the text lies in long soft
    // shade.
    void ApplyLayout(const SkinView& view) {
        BeachScene& s = scene_;
        std::vector<float>& wide = work_;
        wide.resize(s.width);
        for (int x = 0; x < s.width; x++) {
            const float calm = calm_[x];
            s.calm[x] = calm;
            s.softly[x] = 1 - 0.50f * calm;
            s.rippled[x] = 1 - 0.80f * calm;
            s.grainy[x] = 1 - 0.55f * calm;
            s.kept[x] = 1 - 0.62f * calm;
            shut_[x] = std::max(calm, CalmOf(view, x));
            fade_[x] = 1 - SurfStep(0.02f, 0.5f, calm);
            wide[x] = calm;
        }
        for (int pass = 0; pass < 3; pass++) {
            Widen(wide.data());
        }
        for (int x = 0; x < s.width; x++) {
            const float calm = wide[x];
            const float place = x / unit_;
            const float pool = SurfStep(0, 1, 1 - 2 * calm) *
                               (0.80f + 0.26f * BeachDrift(3, place / 290 + 7));
            s.tone[x] =
                0.478f + 0.225f * pool - 0.105f * SurfStep(0.45f, 1, calm);
            sunny_[x] =
                1 - 0.72f * std::max(s.calm[x], SurfStep(0, 0.6f, calm));
        }
        for (int x = s.width; x < s.stride; x++) {
            for (auto* row : {&s.tone, &s.softly, &s.rippled, &s.grainy,
                              &s.calm, &s.kept, &sunny_}) {
                (*row)[x] = (*row)[s.width - 1];
            }
        }
        s.columns = {0, s.stride};
        Work(BeachTask::colour);
        std::fill(s.due.begin(), s.due.end(), 1);
    }

    // Average over some 55 units to both sides, the ends go on outside.
    void Widen(float* values) {
        const int count = scene_.width;
        const int half = std::max(static_cast<int>(55 * unit_), 1);
        line_.assign(values, values + count);
        auto at = [&](int x) { return line_[std::clamp(x, 0, count - 1)]; };
        double sum = 0;
        for (int x = -half; x <= half; x++) {
            sum += at(x);
        }
        for (int x = 0; x < count; x++) {
            values[x] = SurfClamp(static_cast<float>(sum / (2 * half + 1)));
            sum += at(x + half + 1) - at(x - half);
        }
    }

    // --- Water ---

    // Seconds after a wave has come to a column until its edge is at y, on the
    // way down and on the way back. reach must be more than y.
    float Rise(float reach, float y) const {
        const float run = SurfClamp((y + kSurfTop) / (reach + kSurfTop));
        return sea_.kind.up * (1 - std::pow(1 - run, 1 / 2.4f));
    }
    float Fall(float reach, float y) const {
        const float run = SurfClamp((y + kSurfTop) / (reach + kSurfTop));
        return sea_.kind.up + kSurfHold +
               sea_.kind.down * std::pow(1 - run, 1 / 1.7f);
    }

    // When the next water comes to a place.
    double Arrival(float x, float y) const {
        if (!sea_.wave) {
            return kBeachNever;
        }
        const int column = Column(x);
        const float reach = sea_.wave->reach[column] + 1.5f;
        const double from = sea_.start + sea_.wave->delay[column];
        if (reach <= y || last_ > from + Fall(reach, y)) {
            return kBeachNever;
        }
        return from + Rise(reach, y);
    }

    bool WaterVisible() const {
        return sea_.wave && last_ > sea_.start + sea_.first - 0.2 &&
               last_ < sea_.start + sea_.gone;
    }

    void PrepareSea(float pause = -1) {
        BeachScene& s = scene_;
        const float pick = random_();
        const double untilBig = nextBig_ - last_;
        sea_.big = false;
        if (pause < 0) {
            pause = (pick < 0.13f   ? random_(0.5f, 1.5f)
                     : pick < 0.23f ? random_(20, 32)
                                    : random_(3, 10)) /
                    pace_;
            // The big one waits until a small one would be gone.
            if (pause + 8 > untilBig) {
                sea_.big = true;
                pause = std::max(static_cast<float>(untilBig), random_(3, 6));
                nextBig_ = last_ + pause + random_(38, 70) / pace_;
            }
        }
        SurfKind& kind = sea_.kind;
        if (sea_.big) {
            kind = kSurfBig[spill_];
            kind.low *= random_(0.93f, 1);
            kind.high *= random_(0.95f, 1);
            kind.tongues = random_(6.5f, 9.5f);
            kind.sweep = random_(1.9f, 2.7f);
        } else {
            kind = Chance(0.35f) ? kSurfTiny : kSurfSmall;
            kind.low *= random_(0.85f, 1.25f);
            kind.high *= random_(0.95f, 1.20f);
            kind.tongues *= random_(0.8f, 1.2f);
            kind.dryShare += random_(-0.08f, 0.05f);
            kind.sweep *= random_(0.8f, 1.3f);
        }
        sea_.wave =
            std::make_unique<SurfWave>(stage_, NewSeed(), kind, calm_);
        SurfWave& wave = *sea_.wave;
        for (size_t i = 0; i < wave.moments.size(); i++) {
            // The dark film goes with the water, the line of foam early:
            // both stay on this sand in another way.
            auto& moment = wave.moments[i];
            moment.wet *= 1 - SurfStep(0.60f, 0.85f, moment.back);
            moment.trace *= 1 - SurfStep(0.55f, 0.90f, moment.back);
        }
        sea_.first = 1e6f;
        sea_.gone = -1e6f;
        for (int x = 0; x < s.width; x += 4) {
            const float reach = wave.reach[x];
            if (reach > 0) {
                sea_.first =
                    std::min(sea_.first, wave.delay[x] + Rise(reach, -1));
                sea_.gone =
                    std::max(sea_.gone, wave.delay[x] + Fall(reach, -4));
            }
        }
        if (sea_.gone < sea_.first) {
            sea_.first = 0;
            sea_.gone = 0.1f;
        }
        sea_.end = sea_.gone + 0.4f;
        sea_.start = last_ + pause - sea_.first;
        seaCount_++;

        const UINT32 row = NewSeed();
        for (int x = 0; x < s.width; x++) {
            // Its width differs from place to place.
            s.band[x] = wave.reach[x] > 4
                            ? 1 + 3.2f * BeachDrift(row, x / (30.0 * unit_))
                            : -9;
        }
        s.line = sea_.big ? 0 : 1;
        s.flakes = sea_.big ? 1 : 0;
        s.frothAt = static_cast<int>(random_() * s.tile);
        dampMove_ = static_cast<int>(random_() * s.tile);
        PlanFinds();
        PlanHoles();
    }

    void RunSea() {
        BeachScene& s = scene_;
        s.seaRows = 0;
        bool showing = false;
        bool over = false;
        float time = 0;
        if (!sea_.wave) {
            PrepareSea();
        } else {
            time = static_cast<float>(last_ - sea_.start);
            over = time >= sea_.end;
            if (!over && time > sea_.wave->begin) {
                for (int x = 0; x < s.width; x++) {
                    sea_.wave->quiet[x] = 0.52f * calm_[x];
                }
                showing = DrawSurf(stage_, *sea_.wave, time, water_);
            }
        }
        if (showing || shown_ || over) {
            FillColumns(showing, time);
            s.wipe = std::exp(-s.step / 0.30f);
            Work(BeachTask::cover);
        }
        shown_ = showing;
        if (over) {
            if (s.mixing) {
                std::fill(s.mix.begin(), s.mix.end(), 1.0f);
                Work(BeachTask::commit);
                MoveDamp(0, s.stride / 8, dampMove_);
                std::fill(s.mix.begin(), s.mix.end(), 0.0f);
                s.mixing = false;
                nextRow_ = -1;
            }
            EndFinds();
            sea_.wave = nullptr;
        }
        if (sea_.wave && last_ < sea_.start + sea_.gone) {
            quick_ = std::min(quick_, sea_.start + sea_.first);
        }
    }

    // What the edge of the water does in each column.
    void FillColumns(bool showing, float time) {
        BeachScene& s = scene_;
        const SurfWave& wave = *sea_.wave;
        const float up = sea_.kind.up;
        const int count = std::min(stage_.stride, s.stride);
        float lowest = 0;
        float farthest = kBeachNowhere;
        BeachSpan changed = {s.stride, 0};
        const bool mixing = sea_.big && nextRow_ >= s.height && showing;
        s.mixing = s.mixing || mixing;
        for (int x = 0; x < count; x++) {
            const float local = time - wave.delay[x];
            s.before[x] = s.front[x];
            s.front[x] = showing ? wave.front[x] : kBeachNowhere;
            const float q = 1 - SurfClamp(local / up);
            s.soak[x] = 1 / (0.4f + 7 * q * std::sqrt(q));
            s.peak[x] = showing && local > 0.7f * up && local < up + kSurfHold
                            ? SurfStep(0.7f * up, up + 0.2f, local)
                            : 0;
            s.rim[x] = showing && wave.mark[x] > kBeachNowhere
                           ? wave.mark[x]
                           : wave.reach[x] + wave.wobble[x];
            // Spray flies ahead, but the line at the highest place is weak.
            s.trail[x] =
                1 / BeachMix(20, 6, SurfStep(up, up + kSurfHold, local));
            farthest = std::max(farthest, s.front[x]);
            lowest = std::max({lowest, s.front[x], s.before[x],
                               s.peak[x] > 0 ? s.rim[x] + 3 : 0});
            if (mixing) {
                const float mix =
                    SurfStep(0.75f * up, 0.75f * up + 1.1f, local);
                if (mix != s.mix[x]) {
                    s.mix[x] = mix;
                    changed = {std::min(changed.from, x), x + 1};
                }
                // All of them change, or there would be a seam. No sand that
                // is still wet lies beyond the reach of a big wave.
                if (x % 8 == 0 && mix > 0.5f) {
                    MoveDamp(x / 8, x / 8 + 1, dampMove_);
                }
            }
        }
        s.coverRows = std::clamp(static_cast<int>((lowest + 4) * unit_) + 1, 0,
                                 s.height);
        if (showing) {
            const int reached =
                static_cast<int>(std::max(farthest + 27, 0.0f) * unit_) + 1;
            s.sea = water_.pixels.data();
            s.seaRows = std::min(water_.rows, std::max(reached, s.height));
        }
        if (changed.from < changed.to) {
            s.columns = changed;
            Work(BeachTask::colour);
        }
    }

    // The sand after the next big wave is painted long before, a row at a time.
    void PaintNextGround() {
        BeachScene& s = scene_;
        if (nextRow_ < 0) {
            ground_.Change(random_);
            nextRow_ = 0;
        } else if (nextRow_ < s.height && !shown_) {
            ground_.Paint(nextRow_, unit_, s.stride,
                          &s.next[static_cast<size_t>(nextRow_) * s.stride]);
            nextRow_++;
        }
    }

    // --- What the waves leave and take ---

    static float HalfHeight(const Find& find) {
        return find.kind == kBeachWeed   ? 11 * find.size
               : find.kind == kBeachTwig ? 6 * find.size
                                         : find.radius;
    }

    // Tries to find a place and a look for something new.
    bool PlaceFind(Find& find, bool anywhere) {
        static constexpr float kLittle[kBeachKinds] = {.04f, .22f, .20f,
                                                       .17f, .11f, .03f,
                                                       .08f, .11f, .04f};
        static constexpr float kMuch[kBeachKinds] = {.50f, .10f, .05f,
                                                     .08f, .03f, .10f,
                                                     .00f, .09f, .05f};
        const float* chances = sea_.big || anywhere ? kMuch : kLittle;
        float pick = random_();
        find.kind = 0;
        while (find.kind < kBeachKinds - 1 && pick >= chances[find.kind]) {
            pick -= chances[find.kind++];
        }
        for (const auto& other : finds_) {
            if (other.kind == find.kind) {
                return false;
            }
        }
        find.seed = NewSeed();
        find.size = random_(0.88f, 1.15f);
        find.radius = kBeachRadius[find.kind] * find.size;
        find.spin = Sign() * random_(0.4f, 1.1f);
        find.drift = Sign() * random_(4, 12);
        find.angle = find.kind == kBeachStar   ? random_(0, kBeachTau)
                     : find.kind >= kBeachWeed ? random_(-.35f, .35f)
                     : find.kind == kBeachFan  ? random_(-1.1f, 1.1f)
                                               : random_(-2.6f, 2.6f);
        const float half = HalfHeight(find);
        for (int i = 0; i < 24; i++) {
            find.x = random_(0, span_);
            if (!Open(find.x, find.radius + 8)) {
                continue;
            }
            const float reach = sea_.wave->reach[Column(find.x)];
            if (anywhere || sea_.big) {
                find.y = random_(half + 5, kBeachBar - half - 5);
                // A big wave without rows below may turn back before it.
                if (!anywhere && reach < find.y + half + 7) {
                    continue;
                }
            } else {
                // Not far from where the water turns back.
                find.y = std::min(reach - half - random_(6, 15),
                                  kBeachBar - half - 5);
                if (find.y < half + 2) {
                    continue;
                }
            }
            bool alone = true;
            for (const auto& other : finds_) {
                alone = alone &&
                        std::abs(other.x - find.x) >
                            45 + other.radius + find.radius;
            }
            for (const auto& crab : crabs_) {
                alone = alone && (crab.state == Crab::away ||
                                  std::abs(crab.x - find.x) > 36);
            }
            if (alone) {
                return true;
            }
        }
        return false;
    }

    void PlanFinds() {
        int staying = 0;
        for (auto& find : finds_) {
            const float reach = sea_.wave->reach[Column(find.x)];
            if (reach > find.y + HalfHeight(find) + 7 &&
                Chance(sea_.big ? 0.85f : 0.65f)) {
                find.state = Find::leaving;
            } else {
                staying++;
            }
        }
        const float pick = random_();
        const float crowd = std::max(span_ / 2560, 0.4f);
        const int wanted = std::min(
            static_cast<int>(std::lround(
                crowd * (pick < 0.2f ? 1 : pick < 0.7f ? 2 : 3))),
            16);
        int more = wanted - staying;
        if (!sea_.big) {
            more = std::min(more, Chance(0.75f) ? 1 : 0);
        }
        for (int i = 0; i < 2 * more && more > 0; i++) {
            Find find;
            if (PlaceFind(find, false)) {
                find.state = Find::coming;
                find.alpha = 0;
                finds_.push_back(std::move(find));
                more--;
            }
        }
    }

    void EndFinds() {
        std::erase_if(finds_, [](const Find& find) {
            return find.state == Find::leaving;
        });
        for (auto& find : finds_) {
            find.state = Find::resting;
        }
    }

    void RunFinds() {
        for (auto& find : finds_) {
            find.nowX = find.x;
            find.nowY = find.y;
            find.nowAngle = find.angle;
            find.alpha = 1;
            if (find.state != Find::resting && sea_.wave) {
                CarryFind(find);
            }
            // Deep water hides most of it.
            const float depth = scene_.front[Column(find.nowX)] - find.nowY;
            find.alpha *= 1 - 0.65f * SurfStep(3, 24, depth);
            if (find.alpha > 0 &&
                std::abs(find.nowAngle - find.painted) > 0.008f) {
                BeachPaintFind(model_, find.kind, find.seed, find.size,
                               find.nowAngle, find.sprite);
                find.painted = find.nowAngle;
            }
        }
    }

    // Things move only with the water over them.
    void CarryFind(Find& find) {
        const int column = Column(find.x);
        const float reach = sea_.wave->reach[column];
        const float local = static_cast<float>(last_ - sea_.start) -
                            sea_.wave->delay[column];
        const float half = HalfHeight(find);
        // The place where the foam at the edge still hides it.
        const float hidden = scene_.front[column] - half - 3;
        const float turn = sea_.kind.up + kSurfHold;
        if (find.state == Find::coming) {
            const float dry = Fall(reach, find.y);
            const float aside = find.spin > 0 ? 0.16f : -0.16f;
            if (sea_.big) {
                find.alpha = local > sea_.kind.up
                                 ? SurfStep(dry - 1.7f, dry - 1.0f, local)
                                 : 0;
                const float q = 1 - SurfStep(dry - 1.4f, dry + 0.25f, local);
                find.nowX += 0.6f * find.drift * q;
                find.nowY += 6 * q;
                find.nowAngle += 2 * aside * q;
                return;
            }
            const float target = find.y + 2.5f;
            if (local < turn) {
                // Thrown up by the wave.
                find.nowY = local > 0 ? std::min(target, hidden) : -99;
                const float k = 1 - SurfClamp((find.nowY + 14) / (target + 14));
                find.nowX += find.drift * k;
                find.nowAngle += aside + find.spin * k;
                find.alpha = find.nowY > -half - 9 ? 1 : 0;
                return;
            }
            const float q = 1 - SurfStep(dry - 0.8f, dry + 0.3f, local);
            find.nowY += 2.5f * q;
            find.nowAngle += aside * q;
            return;
        }
        if (sea_.big) {
            // Swept away below the foam.
            const float g = local - Rise(reach, find.y + 0.6f * half);
            if (g > 0) {
                find.nowX += 4 * find.drift * g;
                find.nowY += 30 * g + 150 * g * g;
                find.nowAngle += 1.6f * find.spin * g;
                find.alpha = 1 - SurfStep(0.12f, 0.45f, g);
            }
            return;
        }
        // Pushed a little, then drawn back into the sea.
        const float push =
            SurfStep(0, 0.6f, local - Rise(reach, find.y - 0.5f * half));
        find.nowX += 0.5f * find.drift * push;
        find.nowY += 5 * push;
        find.nowAngle += 0.35f * find.spin * push;
        if (local > turn && find.nowY > hidden) {
            const float moved = std::min(find.nowY - hidden, 80.0f);
            find.nowY -= moved;
            find.nowX -= 0.03f * moved * find.drift;
            find.nowAngle -= 0.022f * moved * find.spin;
            find.alpha = find.nowY > -half - 9 ? 1 : 0;
        }
    }

    // Small holes in the wet sand that let out some bubbles.
    void PlanHoles() {
        const int count = std::min(
            static_cast<int>(span_ / 2560 * random_(3, 9)) + 1, 24);
        for (int i = 0; i < count && holes_.size() < 64; i++) {
            const float x = random_(0, span_);
            const float y = random_(7, 54);
            const int column = Column(x);
            const float reach = sea_.wave->reach[column];
            if (!Open(x, 6) || reach < y + 5) {
                continue;
            }
            const double dry =
                sea_.start + sea_.wave->delay[column] + Fall(reach, y);
            const float first = random_(0.4f, 1.6f);
            holes_.push_back({x, y, dry + first, random_(0.7f, 1.2f),
                              random_(1.4f, 2.6f), false});
            holes_.push_back({x, y, dry + first + random_(1.5f, 2.4f),
                              random_(0.4f, 0.8f), random_(0.8f, 1.7f), true});
        }
    }

    void DrawHoles(SurfFrame& frame) {
        std::erase_if(holes_, [&](const Hole& hole) {
            return last_ > hole.at + hole.lasts + 0.2;
        });
        for (auto& hole : holes_) {
            const float age = static_cast<float>(last_ - hole.at);
            if (age < 0) {
                continue;
            }
            if (!hole.pressed) {
                hole.pressed = true;
                Bake(pore_, hole.x, hole.y, 1);
            }
            const float q = age / hole.lasts;
            DrawBubble(frame, hole.x, hole.y,
                       hole.radius * std::pow(std::min(q, 1.0f), 0.6f) +
                           (q > 1 ? 0.5f : 0.25f),
                       (q > 1 ? 0.35f * (1 - (age - hole.lasts) / 0.2f) : 1) *
                           Fade(hole.x));
        }
    }

    // A glassy ball with a light rim.
    void DrawBubble(SurfFrame& frame, float x, float y, float r, float alpha) {
        const float cx = x * unit_;
        const float cy = y * unit_;
        const float reach = (r + 1.5f) * unit_ + 1;
        const int x0 = std::max(static_cast<int>(cx - reach), 0);
        const int x1 =
            std::min(static_cast<int>(cx + reach) + 1, scene_.width);
        const int y0 = std::max(static_cast<int>(cy - reach), 0);
        const int y1 =
            std::min(static_cast<int>(cy + reach) + 1, scene_.height);
        for (int j = y0; j < y1; j++) {
            for (int i = x0; i < x1; i++) {
                const float u = (i + 0.5f - cx) / unit_;
                const float v = (j + 0.5f - cy) / unit_;
                const float d = std::sqrt(u * u + v * v);
                const float in = SurfClamp((r - d) * unit_ + 0.5f);
                const float rim =
                    SurfClamp(1 - std::abs(d - r + 0.35f) / 0.65f);
                const float gx = u + r * 0.38f;
                const float gy = v + r * 0.42f;
                const float glint =
                    std::exp(-(gx * gx + gy * gy) / (0.16f * r * r + 0.15f));
                const float low = in * SurfClamp((u + v) / (2.2f * r));
                const float white = SurfClamp(rim * 0.48f + glint * 0.85f * in +
                                              in * 0.10f + low * 0.22f) *
                                    alpha;
                const float su = u - 0.7f;
                const float sv = v - 0.6f;
                const float dark =
                    SurfClamp((r + 0.3f - std::sqrt(su * su + sv * sv)) *
                                  unit_ +
                              0.5f) *
                    (1 - in) * 0.34f * (1 - white) * alpha;
                if (white + dark <= 0.004f) {
                    continue;
                }
                UINT32& pixel =
                    frame.pixels[static_cast<size_t>(j) * scene_.width + i];
                const BeachFloat4 colour =
                    BeachFloat4{0.88f, 0.95f, 1, 1} * (white * 255) +
                    BeachFloat4{0.12f, 0.12f, 0.20f, 1} * (dark * 255);
                pixel = Join(Split(pixel) * (1 - white - dark) + colour);
            }
        }
    }

    // --- The crab ---

    void ChooseLook(BeachCrabLook& look) {
        static constexpr BeachColour kLegs[4] = {{.80f, .40f, .24f},
                                                 {.76f, .29f, .19f},
                                                 {.78f, .60f, .42f},
                                                 {.72f, .42f, .36f}};
        static constexpr BeachColour kShells[4] = {{.88f, .47f, .28f},
                                                   {.82f, .32f, .21f},
                                                   {.82f, .66f, .46f},
                                                   {.52f, .32f, .37f}};
        static constexpr BeachColour kClaws[4] = {{.97f, .66f, .44f},
                                                  {.96f, .58f, .42f},
                                                  {.94f, .80f, .62f},
                                                  {.96f, .64f, .48f}};
        const float pick = random_();
        const int kind = pick < .45f   ? 0
                         : pick < .70f ? 1
                         : pick < .85f ? 2
                                       : 3;
        look.leg = kLegs[kind];
        look.shell = kShells[kind];
        look.claw = kClaws[kind];
        look.size = random_(0.88f, 1.10f);
        look.left = random_(0.88f, 1.15f);
        look.right = random_(0.88f, 1.15f);
        if (Chance(0.25f)) {
            // One claw is much larger than the other.
            (Chance(0.5f) ? look.left : look.right) = 1.45f;
        }
    }

    // The dry stretch around a crab in which it may run.
    BeachSpan Stretch(const Crab& crab) const {
        const float step = 6;
        float from = crab.x;
        float to = crab.x;
        while (crab.x - from < 260 && Open(from - step, 14)) {
            from -= step;
        }
        while (to - crab.x < 260 && Open(to + step, 14)) {
            to += step;
        }
        return {static_cast<int>(from), static_cast<int>(to)};
    }

    bool WayClear(const Crab& crab, float x, float y) const {
        const float dx = x - crab.x;
        const float dy = y - crab.y;
        const float per = 1 / std::max(dx * dx + dy * dy, 1.0f);
        auto distance = [&](float ox, float oy, float radius) {
            const float q =
                SurfClamp(((ox - crab.x) * dx + (oy - crab.y) * dy) * per);
            const float ex = ox - crab.x - dx * q;
            const float ey = oy - crab.y - dy * q;
            return ex * ex + ey * ey > radius * radius;
        };
        for (const auto& find : finds_) {
            if (!distance(find.x, find.y, find.radius + 11)) {
                return false;
            }
        }
        for (const auto& other : crabs_) {
            if (&other != &crab && other.state != Crab::away &&
                !distance(other.x, other.y, 30)) {
                return false;
            }
        }
        // Nobody steps on it.
        for (size_t i = stepAt_; i < steps_.size(); i++) {
            if (steps_[i].at < last_ + 3 &&
                !distance(steps_[i].x, steps_[i].y, 24)) {
                return false;
            }
        }
        return true;
    }

    double ArrivalAtCrab(float x, float y) const {
        double at = kBeachNever;
        for (int k = -1; k <= 1; k++) {
            at = std::min(at, Arrival(x + 9 * k, y - 10));
        }
        return at;
    }

    // A place where the next wave does not come, near the crab.
    bool FindRefuge(const Crab& crab, float& x, float& y) {
        const BeachSpan span = Stretch(crab);
        float best = 1e9f;
        for (int i = 0; i < 24; i++) {
            const float tx = random_(static_cast<float>(span.from),
                                     static_cast<float>(span.to));
            const float ty = std::clamp(crab.y + random_(-4, 14), 24.0f, 49.0f);
            const float distance = std::abs(tx - crab.x);
            if (distance < 14 || distance > best || !WayClear(crab, tx, ty) ||
                ArrivalAtCrab(tx, ty) < kBeachNever) {
                continue;
            }
            best = distance;
            x = tx;
            y = ty;
        }
        return best < 1e9f;
    }

    void StartRun(Crab& crab, float x, float y, double at) {
        crab.fromX = crab.x;
        crab.fromY = crab.y;
        crab.toX = x;
        crab.toY = y;
        crab.runFrom = at;
        crab.runTo =
            at + 0.12 + std::hypot(x - crab.x, y - crab.y) / random_(130, 180);
        crab.until = crab.runTo + random_(0.15f, 0.8f);
        crab.mood = Crab::still;
    }

    void Settle(Crab& crab, double time, float x, float y) {
        crab.x = x;
        crab.y = y;
        crab.since = time;
        crab.state = Crab::rising;
        crab.balls = 0;
        crab.runFrom = crab.runTo = time - 100;
        crab.lead = random_(1.6f, 2.8f);
        crab.claw = Sign();
        crab.pose.tilt = random_(-.12f, .12f);
        crab.pinned = crab.walked = 0;
        ChooseLook(crab.look);
        crab.painted.walk = -9;
    }

    void Dig(Crab& crab) {
        crab.state = Crab::digging;
        crab.since = last_;
        crab.balls = 0;
        crab.mood = Crab::still;
    }

    // Heaps of small balls of sand around the place where it digs.
    void DropBalls(Crab& crab, float part, int count) {
        for (; crab.balls < count && crab.balls < part * count; crab.balls++) {
            const float angle = random_(0, kBeachTau);
            const float distance = random_(5.5f, 11);
            Bake(balls_[crab.balls % balls_.size()],
                 crab.x + distance * std::cos(angle),
                 crab.y + 1 + distance * 0.8f * std::sin(angle), 1);
        }
    }

    void RunCrab(Crab& crab, float step) {
        BeachCrabPose& pose = crab.pose;
        const float since = static_cast<float>(
            std::min(last_ - crab.since, 1000.0));
        crab.nowY = crab.y;
        crab.alpha = 1;
        pose.hurry = 0;
        pose.left = pose.right = 0;
        pose.sunk = -1;
        switch (crab.state) {
            case Crab::away:
                if (last_ >= crab.until) {
                    crab.until = last_ + 1;
                    AppearSomewhere(crab);
                    // It still has its old picture.
                    crab.alpha = 0;
                }
                quick_ = std::min(quick_, crab.until);
                return;
            case Crab::rising: {
                quick_ = last_;
                if (since > 0 && crab.balls == 0) {
                    Bake(burrow_, crab.x, crab.y + 1, 1);
                }
                DropBalls(crab, since / 0.5f, 9);
                const float q = SurfClamp((since - 0.4f) / 0.8f);
                pose.sunk = q < 1 ? 3.75f * (1 - q * q * (3 - 2 * q)) : -1;
                pose.walk = since * 2.6f;
                pose.hurry = 0.4f * (1 - q);
                crab.alpha = std::min(q * 6, 1.0f);
                if (since > 1.2f) {
                    crab.state = Crab::out;
                    crab.until = last_ + random_(0.6f, 2);
                    crab.mood = Crab::still;
                }
                break;
            }
            case Crab::out:
                Wander(crab, step);
                break;
            case Crab::digging: {
                quick_ = last_;
                const float q = SurfClamp(since / 0.8f);
                DropBalls(crab, since / 0.7f, 11);
                pose.sunk = 0.5f + 3.4f * q * q * (3 - 2 * q);
                pose.walk = since * 2.8f;
                pose.hurry = 0.5f;
                crab.alpha = 1 - SurfStep(0.80f, 0.95f, since);
                if (since > 0.95f) {
                    Bake(hollow_, crab.x, crab.y, 0.8f);
                    Bake(pore_, crab.x, crab.y, 1);
                    crab.state = Crab::away;
                    const double water =
                        sea_.wave && last_ < sea_.start + sea_.gone
                            ? sea_.start + sea_.gone
                            : last_;
                    crab.until = water + random_(1.5f, 7) / pace_;
                    return;
                }
                break;
            }
        }
        PaintCrab(crab);
    }

    void AppearSomewhere(Crab& crab) {
        for (int i = 0; i < 12; i++) {
            const float x = random_(20, span_ - 20);
            const float y = random_(26, 46);
            if (!Open(x, 26) || scene_.front[Column(x)] > -10) {
                continue;
            }
            // Long enough before the next water.
            const double water = ArrivalAtCrab(x, y);
            if (water < last_ + 5 || (sea_.big && water < last_ + 8)) {
                continue;
            }
            Crab there = crab;
            there.x = x;
            there.y = y;
            if (WayClear(there, x, y)) {
                Settle(crab, last_, x, y);
                return;
            }
        }
    }

    void Wander(Crab& crab, float step) {
        if (Fade(crab.x) < 0.6f) {
            // Text has come to where it is.
            Dig(crab);
            return;
        }
        // The water: away from a small wave, into the sand before a big one.
        const double water = ArrivalAtCrab(crab.x, crab.y);
        if (water < last_ + crab.lead && last_ >= crab.runTo &&
            crab.seenSea != seaCount_) {
            crab.seenSea = seaCount_;
            float x = 0;
            float y = 0;
            if (!sea_.big && water > last_ + 0.3 && FindRefuge(crab, x, y)) {
                StartRun(crab, x, y,
                         std::max(last_, water - random_(0.8f, 1.3f)));
            } else {
                Dig(crab);
                return;
            }
        }
        if (water < last_ + 6) {
            quick_ = std::min(quick_, water - crab.lead);
        }
        BeachCrabPose& pose = crab.pose;
        if (last_ >= crab.runFrom && last_ < crab.runTo + step) {
            quick_ = last_;
            const float q = SurfClamp(static_cast<float>(
                (last_ - crab.runFrom) / (crab.runTo - crab.runFrom)));
            const float way = q * q * (3 - 2 * q) * .6f + q * .4f;
            const float x = BeachMix(crab.fromX, crab.toX, way);
            const float y = BeachMix(crab.fromY, crab.toY, way);
            crab.walked += std::hypot(x - crab.x, y - crab.y);
            crab.x = x;
            crab.y = y;
            LeavePins(crab);
            if (q < 1) {
                pose.walk = std::fmod(crab.walked / 7.5f, 1.0f);
                pose.hurry = 1;
                pose.left = pose.right = 0.15f;
                crab.nowY =
                    y - .5f * std::abs(std::sin(pose.walk * kBeachTau));
            } else {
                crab.nowY = y;
            }
            return;
        }
        quick_ = std::min(quick_, std::max(crab.runFrom, crab.until));
        if (crab.runFrom > last_) {
            return;
        }
        if (last_ >= crab.until) {
            ChooseMood(crab);
        }
        const float t = static_cast<float>(last_ - crab.since);
        const float left = static_cast<float>(crab.until - last_);
        const float show =
            SurfStep(0, 0.18f, t) * SurfStep(0, 0.18f, left);
        if (crab.mood == Crab::eating) {
            quick_ = last_;
            pose.left = (.5f + .5f * std::sin(t * 15)) * show;
            pose.right = (.5f - .5f * std::sin(t * 15)) * show;
        } else if (crab.mood == Crab::waving) {
            quick_ = last_;
            const float up = show * (.75f + .25f * std::sin(t * 12));
            pose.left = crab.claw < 0 ? up : up * .15f;
            pose.right = crab.claw < 0 ? up * .15f : up;
        } else if (crab.mood == Crab::looking) {
            quick_ = last_;
            pose.tilt = crab.moodStart + .10f * crab.claw * show;
        }
    }

    void ChooseMood(Crab& crab) {
        crab.pose.tilt = std::clamp(crab.pose.tilt, -.16f, .16f);
        crab.moodStart = crab.pose.tilt;
        crab.since = last_;
        const float pick = random_();
        // Where it is quiet it often just sits there.
        const bool rest = pace_ < 1 && Chance(1 - pace_);
        if (pick < 0.40f && !rest) {
            const BeachSpan span = Stretch(crab);
            for (int i = 0; i < 8; i++) {
                const float distance =
                    Chance(0.5f) ? random_(14, 45) : random_(45, 170);
                const float x = crab.x + Sign() * distance;
                const float y =
                    std::clamp(crab.y + random_(-.16f, .16f) * distance, 24.0f,
                               49.0f);
                if (x > span.from && x < span.to && WayClear(crab, x, y) &&
                    ArrivalAtCrab(x, y) > last_ + 3) {
                    // A little later, so that the frames can come faster.
                    StartRun(crab, x, y, last_ + 1.0);
                    crab.pose.tilt = (x > crab.x ? .06f : -.06f) *
                                     random_(-.4f, 1.6f);
                    return;
                }
            }
        }
        crab.mood = rest           ? Crab::still
                    : pick < 0.57f ? Crab::eating
                    : pick < 0.67f ? Crab::waving
                    : pick < 0.76f ? Crab::looking
                                   : Crab::still;
        crab.until = last_ + (crab.mood == Crab::still
                                  ? random_(2, 6) / pace_
                                  : random_(1.0f, 2.6f));
        if (Chance(0.4f)) {
            crab.claw = -crab.claw;
        }
    }

    // Two rows of small pricks beside its way.
    void LeavePins(Crab& crab) {
        const float distance = std::min(crab.walked - crab.pinned, 200.0f);
        const int count = static_cast<int>(distance / 3.6f);
        const float length = std::max(std::hypot(crab.toX - crab.fromX,
                                                 crab.toY - crab.fromY),
                                      1.0f);
        const float dx = (crab.toX - crab.fromX) / length;
        const float dy = (crab.toY - crab.fromY) / length;
        for (int i = 0; i < count; i++) {
            const float back = distance - 3.6f * (i + 1);
            for (int side = -1; side <= 1; side += 2) {
                Bake(pins_[static_cast<size_t>(random_() * pins_.size()) %
                           pins_.size()],
                     crab.x - dx * back + random_(-1, 1),
                     crab.y - dy * back + 1.5f +
                         side * (3.6f + random_(-.7f, .7f)),
                     .75f);
            }
        }
        crab.pinned = count > 0 ? crab.walked - (distance - 3.6f * count)
                                : crab.pinned;
    }

    void PaintCrab(Crab& crab) {
        // The same picture is good for all nearly equal poses.
        BeachCrabPose pose = crab.pose;
        pose.walk = pose.hurry > 0 ? std::round(pose.walk * 40) / 40 : 0;
        pose.left = std::round(pose.left * 16) / 16;
        pose.right = std::round(pose.right * 16) / 16;
        pose.tilt = std::round(pose.tilt * 100) / 100;
        const float px = crab.x * unit_;
        const float py = crab.nowY * unit_;
        const float moveX = std::round((px - std::floor(px)) * 8) / 8;
        const float moveY = std::round((py - std::floor(py)) * 8) / 8;
        const BeachCrabPose& old = crab.painted;
        if (pose.walk == old.walk && pose.hurry == old.hurry &&
            pose.left == old.left && pose.right == old.right &&
            pose.tilt == old.tilt && pose.sunk == old.sunk &&
            moveX == crab.paintedX && moveY == crab.paintedY) {
            return;
        }
        BeachPaintCrab(model_, crab.look, pose, moveX, moveY, crab.sprite);
        crab.painted = pose;
        crab.paintedX = moveX;
        crab.paintedY = moveY;
    }

    // --- Walkers nobody sees ---

    void RunWalks() {
        if (stepAt_ >= steps_.size()) {
            steps_.clear();
            stepAt_ = 0;
            if (last_ >= nextWalk_) {
                nextWalk_ = last_ + random_(1, 3) / pace_;
                const double water =
                    sea_.wave ? sea_.start + sea_.first - last_ : 9;
                // Not into a wave that is about to come.
                if (!WaterVisible() && water > (sea_.big ? 6 : 2.5)) {
                    PlanWalk(last_ + 1.2);
                    if (!steps_.empty()) {
                        nextWalk_ = steps_.back().at + random_(9, 34) / pace_;
                    }
                }
            }
        }
        for (; stepAt_ < steps_.size() && steps_[stepAt_].at <= last_;
             stepAt_++) {
            Press(steps_[stepAt_]);
        }
        if (stepAt_ < steps_.size()) {
            quick_ = std::min(quick_, steps_[stepAt_].at);
        }
        std::erase_if(fresh_, [&](const Fresh& print) {
            if (last_ - print.at < kPress) {
                return false;
            }
            Bake(print.sprite, print.x, print.y, 1);
            return true;
        });
        std::erase_if(halos_,
                      [&](const Halo& halo) { return last_ - halo.at > 1.5; });
    }

    void Press(const Step& step) {
        // The sea takes what it stands on, and nobody steps on the finds.
        const int column = Column(step.x);
        if (step.x < -20 || step.x > span_ + 20 || step.y < -12 ||
            step.y > kBeachBar + 12 || scene_.front[column] > step.y - 2) {
            return;
        }
        for (const auto& find : finds_) {
            if (std::hypot(find.x - step.x, find.y - step.y) <
                find.radius + 6) {
                return;
            }
        }
        BeachSprite sprite;
        BeachPaintPrint(model_, step.kind, step.angle, step.side, step.size,
                        sprite);
        if (last_ - step.at > kPress || fresh_.size() > 12) {
            Bake(sprite, step.x, step.y, 1);
            return;
        }
        fresh_.push_back({std::move(sprite), step.at, step.x, step.y});
        if (step.kind <= kBeachShoe && step.y > 0 && step.y < kBeachBar) {
            // A step presses the water out of wet sand for a moment.
            const int row = std::min(static_cast<int>(step.y * unit_),
                                     scene_.height - 1);
            const float age =
                scene_.now -
                scene_.left[static_cast<size_t>(row) * scene_.stride + column];
            const float power = 1 - SurfStep(2.5f, 6, age);
            if (power > 0) {
                halos_.push_back({step.at, step.x, step.y, power});
            }
        }
    }

    bool WalkClear() const {
        for (const auto& step : steps_) {
            for (const auto& find : finds_) {
                if (std::hypot(find.x - step.x, find.y - step.y) <
                    find.radius + (step.kind <= kBeachShoe ? 14 : 8)) {
                    return false;
                }
            }
            for (const auto& crab : crabs_) {
                if (crab.state != Crab::away &&
                    std::abs(crab.x - step.x) < 40) {
                    return false;
                }
            }
        }
        return true;
    }

    void PlanWalk(double time) {
        for (int i = 0; i < 24; i++) {
            const float x = random_(20, span_ - 20);
            if (!Open(x, 24)) {
                continue;
            }
            steps_.clear();
            const float pick = random_();
            if (pick < 0.62f) {
                WalkPeople(time, x, pick < 0.24f);
            } else {
                WalkBird(time, x);
            }
            if (WalkClear()) {
                std::sort(steps_.begin(), steps_.end(),
                          [](const Step& a, const Step& b) {
                              return a.at < b.at;
                          });
                return;
            }
        }
        steps_.clear();
    }

    // Across the beach, mostly down to the sea. x is where they are halfway.
    void WalkPeople(double time, float x, bool dog) {
        const BeachPrint kind = Chance(0.65f) ? kBeachFoot : kBeachShoe;
        const float size = random_(0.80f, 1.04f);
        const float slope = random_(0.27f, 0.60f);
        const float side = Sign();
        const float down = Chance(0.70f) ? -1.0f : 1.0f;
        const float stride = kFoot * size * random_(0.95f, 1.10f);
        const float seconds = random_(0.36f, 0.46f);
        const float bend = random_(-0.012f, 0.012f);
        // From one long edge to the other.
        const float length = 76 / std::sin(slope);
        const float cx = side * std::cos(slope);
        const float cy = down * std::sin(slope);
        const float sx = x - cx * length / 2;
        const float sy = kBeachBar / 2 - cy * length / 2;
        const int count = std::min(static_cast<int>(length / stride) + 1, 40);
        for (int i = 0; i < count; i++) {
            const float s = i * stride;
            const float off = bend * (s - length / 2) * (s - length / 2) / 60;
            const signed char foot = i % 2 ? 1 : -1;
            const float turn = std::atan2(cy, cx) + random_(-.05f, .05f) +
                               foot * .06f;
            const float aside = foot * 3.6f * size + off;
            steps_.push_back({time + i * seconds, sx + cx * s - cy * aside,
                              sy + cy * s + cx * aside, turn, size, kind,
                              foot});
        }
        if (!dog) {
            return;
        }
        const float beside = Sign() * random_(15, 23);
        const float paw = random_(0.95f, 1.25f);
        const float start = random_(0, kBeachTau);
        const float speed = stride / seconds;
        const float gait = 10.5f * paw;
        const int paws = std::min(static_cast<int>(length / gait) + 1, 60);
        for (int i = 0; i < paws; i++) {
            const float s = i * gait;
            const signed char foot = i % 2 ? 1 : -1;
            const float sway = 5 * std::sin(s / 24 + start);
            const float aside = beside + sway + foot * 2.0f * paw;
            const float turn = std::atan2(cy, cx) +
                               std::atan(5 / 24.0f * std::cos(s / 24 + start)) +
                               random_(-.08f, .08f);
            steps_.push_back({time + 0.3 + s / speed, sx + cx * s - cy * aside,
                              sy + cy * s + cx * aside, turn, paw, kBeachPaw,
                              foot});
        }
    }

    // It lands, runs about, looks for something here and there and flies off.
    void WalkBird(double time, float x) {
        const float size = random_(0.90f, 1.30f);
        const int count = static_cast<int>(random_(13, 34));
        const float side = Sign();
        const float middle = random_(24, 38);
        float px = x;
        float py = random_(14, 48);
        float heading = random_(-.5f, .5f);
        double at = time;
        for (int i = 0; i < count; i++) {
            heading += random_(-.22f, .22f) + (middle - py) * .012f;
            heading = std::clamp(heading, -1.0f, 1.0f);
            const signed char foot = i % 2 ? 1 : -1;
            const float cx = side * std::cos(heading);
            const float cy = std::sin(heading);
            px += cx * 7.5f * size;
            py += cy * 7.5f * size;
            if (!Open(px, 8)) {
                return;
            }
            steps_.push_back({at, px - cy * foot * .9f, py + cx * foot * .9f,
                              std::atan2(cy, cx) + foot * -.10f, size,
                              kBeachBird, foot});
            at += random_(0.15f, 0.21f);
            if (Chance(0.12f)) {
                at += random_(0.5f, 1.4f);
            }
        }
    }

    void DrawPrints(SurfFrame& frame) {
        for (const auto& halo : halos_) {
            const float age = static_cast<float>(last_ - halo.at);
            DrawHalo(frame, halo.x, halo.y,
                     0.26f * halo.power * SurfStep(0, 0.12f, age) *
                         (1 - SurfStep(0.25f, 1.5f, age)) * Kept(halo.x));
        }
        for (const auto& print : fresh_) {
            Stamp(frame, print.sprite, print.x, print.y,
                  SurfStep(0, kPress, static_cast<float>(last_ - print.at)) *
                      Kept(print.x));
        }
    }

    float Kept(float x) const { return scene_.kept[Column(x)]; }

    void DrawHalo(SurfFrame& frame, float x, float y, float alpha) {
        const int x0 = std::max(static_cast<int>((x - 13) * unit_), 0);
        const int x1 =
            std::min(static_cast<int>((x + 13) * unit_) + 1, scene_.width);
        const int y0 = std::max(static_cast<int>((y - 10) * unit_), 0);
        const int y1 =
            std::min(static_cast<int>((y + 10) * unit_) + 1, scene_.height);
        for (int j = y0; j < y1; j++) {
            for (int i = x0; i < x1; i++) {
                const float u = ((i + 0.5f) / unit_ - x) / 13;
                const float v = ((j + 0.5f) / unit_ - y) / 10;
                const float a =
                    SurfStep(0, 0.55f, 1 - std::sqrt(u * u + v * v)) * alpha;
                if (a > 0.002f) {
                    UINT32& pixel =
                        frame.pixels[static_cast<size_t>(j) * scene_.width + i];
                    pixel = Join(Split(pixel) * (1 - a) +
                                 BeachFloat4{140, 189, 237, 255} * a);
                }
            }
        }
    }

    // --- Light and shadows ---

    // Light that wanders slowly over the sand.
    void CastLight() {
        BeachScene& s = scene_;
        const int every = 32;
        const float turn = BeachPhase(last_, 15.3, 0);
        const double place = every / unit_;
        const int knots = s.stride / every + 2;
        work_.resize(static_cast<size_t>(knots) * 2);
        for (int k = 0; k < knots; k++) {
            const double u = k * place;
            const float phase =
                static_cast<float>(u) * (kBeachTau / 430) +
                3.6f * BeachDrift(21, u / 340 + last_ / 97) - turn;
            const float power =
                0.12f + 0.88f * BeachDrift(22, u / 330 - last_ / 61);
            work_[k * 2] = power * std::cos(phase - 0.35f);
            work_[k * 2 + 1] = power * std::cos(phase + 0.35f);
        }
        for (int x = 0; x < s.stride; x++) {
            const int k = x / every;
            const float part = (x - k * every) * (1.0f / every);
            const float keep = sunny_[x];
            const float* at = &work_[static_cast<size_t>(k) * 2];
            s.lightTop[x] = keep * BeachMix(at[0], at[2], part);
            s.lightBottom[x] = keep * BeachMix(at[1], at[3], part);
        }
    }

    // Palms outside of the picture, where a sunny stretch ends.
    void PlacePalms() {
        std::vector<float> places;
        const float step = 8;
        float from = -1;
        for (float x = 4; x < span_ + step; x += step) {
            const bool open = x < span_ && shut_[Column(x)] < 0.3f;
            if (open && from < 0) {
                from = x;
            }
            if (!open && from >= 0) {
                if (x - from > 180) {
                    places.push_back(x + random_(20, 60));
                    for (float more = x - random_(800, 1100); more > from + 250;
                         more -= random_(800, 1100)) {
                        places.push_back(more);
                    }
                }
                from = -1;
            }
        }
        if (places.empty()) {
            places.push_back(random_(0.3f, 0.7f) * span_);
        }
        for (float x : places) {
            if (palms_.size() < 24) {
                AddPalm(x);
            }
        }
    }

    void AddPalm(float x) {
        static constexpr float kFronds[5][2] = {
            {-165, 158}, {-141, 134}, {-113, 121}, {-53, 123}, {-25, 145}};
        Palm palm{x, random_(103, 109), random_(0.95f, 1.06f), NewSeed(), {}};
        const bool mirror = Chance(0.4f);
        for (const auto& [degrees, length] : kFronds) {
            Frond frond;
            const float angle = degrees + random_(-5, 5);
            frond.angle = (mirror ? -180 - angle : angle) * (kBeachTau / 360);
            frond.length = length * random_(0.93f, 1.07f);
            frond.bend = random_(-.35f, .35f);
            for (auto& start : frond.starts) {
                start = random_();
            }
            const int count = static_cast<int>(frond.length / 4.6f);
            for (int j = 1; j <= count; j++) {
                const float q = static_cast<float>(j) / count;
                const float size =
                    40 * std::pow(std::sin(kBeachTau / 2 * (.10f + .84f * q)),
                                  .8f);
                for (int side = -1; side <= 1; side += 2) {
                    frond.leaves.push_back(
                        {size * random_(.86f, 1.1f),
                         side * (1.02f - .55f * q) + random_(-.06f, .06f)});
                }
            }
            palm.fronds.push_back(std::move(frond));
        }
        palms_.push_back(std::move(palm));
    }

    void AddBlade(BeachSpan& span,
                  float x,
                  float y,
                  float angle,
                  float length,
                  float radius,
                  float strength,
                  float rise,
                  float fall,
                  float least,
                  bool joined = false) {
        const float c = std::cos(angle);
        const float s = std::sin(angle);
        const float ex = x + length * c;
        const float ey = y + length * s;
        if (std::min(y, ey) - radius > kBeachBar ||
            std::max(y, ey) + radius < 0 || std::max(x, ex) + radius < 0 ||
            std::min(x, ex) - radius > span_) {
            return;
        }
        scene_.blades.push_back({x * unit_, y * unit_, c, s, length * unit_,
                                 radius * unit_, strength, rise, fall, least,
                                 joined});
        span.from = std::min(
            span.from,
            static_cast<int>((std::min(x, ex) - radius) * unit_) - 1);
        span.to = std::max(
            span.to, static_cast<int>((std::max(x, ex) + radius) * unit_) + 9);
    }

    void CastShadows() {
        BeachScene& s = scene_;
        // The palms move so slowly that every other frame is enough.
        const bool gull = last_ >= gull_.start && last_ <= gull_.end;
        if (s.turn % 2 && !gull && !gullSeen_ && !s.shaded.empty()) {
            FlyGull();
            return;
        }
        gullSeen_ = gull;
        for (const auto& span : s.shaded) {
            for (int y = 0; y < s.height; y++) {
                float* line = &s.clear[static_cast<size_t>(y) * s.stride];
                std::fill(line + span.from, line + span.to, 1.0f);
            }
        }
        s.shaded.clear();
        s.blades.clear();
        FlyGull();
        for (const auto& palm : palms_) {
            BeachSpan span = {s.width, 0};
            SwayPalm(palm, span);
            KeepSpan(span);
        }
        // Where two of them meet, the shadow must not count twice.
        std::sort(s.shaded.begin(), s.shaded.end(),
                  [](BeachSpan a, BeachSpan b) { return a.from < b.from; });
        size_t count = 0;
        for (const auto& span : s.shaded) {
            if (count > 0 && span.from <= s.shaded[count - 1].to) {
                int& to = s.shaded[count - 1].to;
                to = std::max(to, span.to);
            } else {
                s.shaded[count++] = span;
            }
        }
        s.shaded.resize(count);
        Work(BeachTask::shade);
    }

    // In whole blocks of eight columns, with all that is touched.
    void KeepSpan(BeachSpan span) {
        span.from = std::max(span.from, 0) & ~7;
        span.to = std::min((span.to + 15) & ~7, scene_.stride);
        if (span.from < span.to) {
            scene_.shaded.push_back(span);
        }
    }

    void SwayPalm(const Palm& palm, BeachSpan& span) {
        // The wind comes and goes. The sun moves the shadow a little.
        const float wind = 0.55f + 1.0f * BeachDrift(palm.row, last_ / 17);
        const float x = palm.x + 44 * (BeachDrift(palm.row + 1, last_ / 210) -
                                       0.5f);
        for (const auto& frond : palm.fronds) {
            const float sway =
                wind *
                (.032f * std::sin(BeachPhase(last_, 14.6, frond.starts[0])) +
                 .018f * std::sin(BeachPhase(last_, 7.9, frond.starts[1])) +
                 .010f * std::sin(BeachPhase(last_, 5.3, frond.starts[2])));
            const float flutter = BeachPhase(last_, 5.1, frond.starts[3]);
            const int count = static_cast<int>(frond.leaves.size() / 2);
            const float part = 4.6f * palm.size;
            float px = x;
            float py = palm.y;
            float stemX = px;
            float stemY = py;
            for (int j = 1; j <= count; j++) {
                const float q = static_cast<float>(j) / count;
                const float angle =
                    frond.angle + sway * (1 + .8f * q) + frond.bend * q;
                px += part * std::cos(angle);
                py += part * std::sin(angle);
                if (j % 3 == 0 || j == count) {
                    // The rib, in short straight pieces.
                    const float dx = px - stemX;
                    const float dy = py - stemY;
                    AddBlade(span, stemX, stemY, std::atan2(dy, dx),
                             std::sqrt(dx * dx + dy * dy) + 0.01f, 3.1f,
                             .42f - .26f * q, 1, 1, 1);
                    stemX = px;
                    stemY = py;
                }
                if (py > kBeachBar + 44 * palm.size || py < -48) {
                    continue;
                }
                const float tremble =
                    .05f * wind * std::sin(flutter + j * .55f);
                for (int side = 0; side < 2; side++) {
                    const Leaf& leaf = frond.leaves[(j - 1) * 2 + side];
                    AddBlade(span, px, py, angle + leaf.turn + tremble,
                             leaf.size * palm.size, 3.3f, .62f, 2.8f, 1.8f, 0);
                }
            }
        }
    }

    // Now and then the soft shadow of a gull glides over the beach.
    void FlyGull() {
        if (last_ > gull_.end) {
            // Also the first time.
            const bool first = gull_.end == 0;
            gull_.size = random_(0.85f, 1.2f);
            const float speed = random_(170, 260);
            const float slope = random_(0.16f, 0.55f);
            gull_.moveX = Sign() * speed * std::cos(slope);
            gull_.moveY = Sign() * speed * std::sin(slope);
            gull_.row = NewSeed();
            gull_.beat = Chance(0.5f) ? 1.0f : 0.0f;
            const float half =
                0.5f * (kBeachBar + 110) / std::abs(gull_.moveY);
            gull_.start =
                last_ + (first ? random_(12, 40) : random_(35, 130)) / pace_;
            gull_.end = gull_.start + 2 * half;
            // Where it is in the middle of its way.
            const float x = random_(0.05f, 0.95f) * span_;
            gull_.x = x - gull_.moveX * half;
            gull_.y = kBeachBar / 2 - gull_.moveY * half;
        }
        if (last_ < gull_.start) {
            quick_ = std::min(quick_, gull_.start);
            return;
        }
        quick_ = last_;
        const float t = static_cast<float>(last_ - gull_.start);
        const float size = gull_.size;
        const float turn =
            0.10f * std::sin(t * 0.9f + static_cast<float>(gull_.row % 7));
        const float heading = std::atan2(gull_.moveY, gull_.moveX) + turn;
        const float c = std::cos(heading);
        const float s = std::sin(heading);
        const float x = gull_.x + gull_.moveX * t;
        const float y = gull_.y + gull_.moveY * t;
        // A few beats of its wings, then it glides again.
        const float beats =
            gull_.beat *
            SurfStep(0.55f, 0.75f, BeachDrift(gull_.row, t * .9f));
        const float fold = 1 - 0.30f * beats * (.5f + .5f * std::sin(t * 17));
        BeachSpan span = {scene_.width, 0};
        auto part = [&](float u0, float v0, float u1, float v1, float radius) {
            const float ax = x + (u0 * c - v0 * s) * size;
            const float ay = y + (u0 * s + v0 * c) * size;
            const float bx = x + (u1 * c - v1 * s) * size;
            const float by = y + (u1 * s + v1 * c) * size;
            AddBlade(span, ax, ay, std::atan2(by - ay, bx - ax),
                     std::hypot(bx - ax, by - ay) + 0.01f, radius * size, .42f,
                     1, 1, 1, true);
        };
        part(-10, 0, 9, 0, 13);
        part(-21, 0, -8, 0, 10);
        part(9, 0, 15, 0, 9);
        for (int side = -1; side <= 1; side += 2) {
            // Forward to the wrist, then back to the tip.
            part(1, side * 2, 5, side * 15 * fold, 14);
            part(5, side * 15 * fold, 1, side * 28 * fold, 11.5f);
            part(1, side * 28 * fold, -10, side * 41 * fold, 8.5f);
        }
        KeepSpan(span);
    }

    // --- Small pictures ---

    static BeachFloat4 Split(UINT32 pixel) {
        BeachByte4 bytes;
        std::memcpy(&bytes, &pixel, sizeof(bytes));
        return __builtin_convertvector(bytes, BeachFloat4);
    }

    // Colours stay below alpha because all four are treated the same way.
    static UINT32 Join(BeachFloat4 value) {
        const BeachFloat4 top = {255, 255, 255, 255};
        const BeachFloat4 bottom = {0, 0, 0, 0};
        value = value < bottom ? bottom : value;
        value = value > top ? top : value;
        const BeachByte4 bytes =
            __builtin_convertvector(value + 0.5f, BeachByte4);
        UINT32 pixel;
        std::memcpy(&pixel, &bytes, sizeof(pixel));
        return pixel;
    }

    void Stamp(SurfFrame& frame,
               const BeachSprite& sprite,
               float x,
               float y,
               float alpha) {
        Put(frame.pixels.data(), scene_.width, sprite, x, y, alpha);
    }

    void Bake(const BeachSprite& sprite, float x, float y, float alpha) {
        Put(scene_.prints.data(), scene_.stride, sprite, x, y, alpha);
        const float middle = y * unit_;
        const float half = sprite.height * 0.5f + 1;
        const int to = static_cast<int>(
            std::clamp(middle + half, 0.0f, scene_.height - 1.0f));
        for (int row = static_cast<int>(std::max(middle - half, 0.0f));
             row <= to; row++) {
            scene_.due[row] = 1;
        }
    }

    // Puts the middle of a picture at a place, also between two pixels.
    void Put(UINT32* pixels,
             int stride,
             const BeachSprite& sprite,
             float x,
             float y,
             float alpha) {
        if (alpha <= 0.004f || sprite.pixels.empty()) {
            return;
        }
        const float left = x * unit_ - sprite.width * 0.5f;
        const float top = y * unit_ - sprite.height * 0.5f;
        if (!(std::abs(left) < 1e6f && std::abs(top) < 1e6f)) {
            return;
        }
        const int x0 = static_cast<int>(std::floor(left));
        const int y0 = static_cast<int>(std::floor(top));
        const float fx = left - x0;
        const float fy = top - y0;
        const float weights[4] = {(1 - fx) * (1 - fy) * alpha,
                                  fx * (1 - fy) * alpha, (1 - fx) * fy * alpha,
                                  fx * fy * alpha};
        auto at = [&](int i, int j) -> UINT32 {
            if (i < 0 || i >= sprite.width || j < 0 || j >= sprite.height) {
                return 0;
            }
            return sprite.pixels[static_cast<size_t>(j) * sprite.width + i];
        };
        const int endY = std::min(y0 + sprite.height + 1, scene_.height);
        const int endX = std::min(x0 + sprite.width + 1, scene_.width);
        for (int j = std::max(y0, 0); j < endY; j++) {
            UINT32* line = pixels + static_cast<size_t>(j) * stride;
            for (int i = std::max(x0, 0); i < endX; i++) {
                const int u = i - x0;
                const int v = j - y0;
                const UINT32 a = at(u, v);
                const UINT32 b = at(u - 1, v);
                const UINT32 c = at(u, v - 1);
                const UINT32 d = at(u - 1, v - 1);
                if ((a | b | c | d) == 0) {
                    continue;
                }
                const BeachFloat4 colour =
                    Split(a) * weights[0] + Split(b) * weights[1] +
                    Split(c) * weights[2] + Split(d) * weights[3];
                line[i] =
                    Join(Split(line[i]) * (1 - colour[3] * (1 / 255.0f)) +
                         colour);
            }
        }
    }

    // --- The first picture ---

    // As if it had been like this for a while: a wave has just left.
    void Begin() {
        BeachScene& s = scene_;
        PrepareSea(0);
        FillColumns(false, 0);
        for (int x = 0; x < s.stride; x++) {
            s.before[x] = s.rim[x];
            s.front[x] = -20;
            s.peak[x] = 0.65f;
        }
        s.now = -0.4f;
        s.step = 1.7f;
        s.coverRows = s.height;
        Work(BeachTask::cover);
        std::fill(s.before.begin(), s.before.end(), kBeachNowhere);
        std::fill(s.front.begin(), s.front.end(), kBeachNowhere);
        std::fill(s.peak.begin(), s.peak.end(), 0.0f);
        finds_.clear();
        holes_.clear();

        nextBig_ = random_(16, 32) / pace_;
        PrepareSea(0.35f);
        // Where it is lively there is rather one more.
        crabs_.resize(std::clamp(
            static_cast<int>(std::lround(span_ / 2600 + (pace_ - 1))), 1, 4));
        for (auto& crab : crabs_) {
            for (int i = 0; i < 8 && crab.state == Crab::away; i++) {
                AppearSomewhere(crab);
            }
            if (crab.state == Crab::rising) {
                crab.state = Crab::out;
                crab.since = 0;
                crab.until = random_(0.5f, 1.5f);
            }
        }
        const float crowd = std::max(span_ / 2560, 0.4f);
        const int count = std::min(
            static_cast<int>(std::lround(crowd * random_(1.6f, 2.6f))), 16);
        for (int i = 0; i < 6 * count &&
                        finds_.size() < static_cast<size_t>(count);
             i++) {
            Find find;
            if (PlaceFind(find, true)) {
                finds_.push_back(std::move(find));
            }
        }
        // Somebody is just walking down to the sea.
        PlanWalk(-1.6);
        nextWalk_ =
            (steps_.empty() ? 0 : steps_.back().at) + random_(8, 20) / pace_;
    }

    float unit_;  // pixels
    float span_;  // width in units
    int spill_;
    float pace_;  // how often something happens, see SkinView
    SurfRandom random_;
    BeachGround ground_;
    BeachStage stage_;
    BeachModel model_;
    BeachScene scene_;
    double last_ = 0;
    double base_ = 0;
    double quick_ = 0;  // when something quick comes next

    std::vector<float> calm_;  // eased, for each column
    std::vector<float> shut_;  // text, now or soon
    std::vector<float> fade_;
    std::vector<float> sunny_;  // how much the wandering light shows
    std::vector<float> work_;
    std::vector<float> line_;

    Sea sea_;
    SurfFrame water_;
    bool shown_ = false;
    int seaCount_ = 0;
    int dampMove_ = 0;
    int nextRow_ = 0;  // of the next ground
    double nextBig_ = kBeachNever;

    std::vector<Find> finds_;
    std::vector<Hole> holes_;
    std::vector<Crab> crabs_;
    std::vector<Step> steps_;
    size_t stepAt_ = 0;
    double nextWalk_ = 0;
    std::vector<Fresh> fresh_;
    std::vector<Halo> halos_;
    std::vector<Palm> palms_;
    Gull gull_;
    bool gullSeen_ = false;
    std::array<BeachSprite, 4> pins_;
    std::array<BeachSprite, 3> balls_;
    BeachSprite pore_;
    BeachSprite burrow_;
    BeachSprite hollow_;
};

std::unique_ptr<Skin> CreateBeachSkin(const SkinView& view, UINT32 seed) {
    return std::make_unique<BeachSkin>(view, seed);
}

// A dark clear pond seen from above. From bottom to top: the water with its
// uneven depth, a net of light on the ground, the shadows of the fish, the koi,
// duckweed and petals, and now and then a ring of ripples that bends the
// finished picture. Lengths are in units of 1/60 of the taskbar height, times
// in seconds. Places on a fish are in fish lengths: 0 is the nose, the body
// ends at 1 and the tail fin at 1.3.
typedef float KoiFloat4 __attribute__((ext_vector_type(4)));
typedef unsigned char KoiByte8 __attribute__((ext_vector_type(8)));

constexpr float kKoiTau = 6.28318531f;
constexpr float kKoiBar = 60;
constexpr float kKoiSpill = 40;      // the ripples reach this far below
constexpr float kKoiFrom = -0.07f;   // the part of a fish its picture holds
constexpr float kKoiTo = 1.42f;
constexpr float kKoiAcross = 0.30f;  // to both sides
constexpr float kKoiRange = 0.7f;    // colours may be brighter than 1
constexpr float kKoiGone = 1e6f;

inline float KoiMix(float from, float to, float part) {
    return from + (to - from) * part;
}

// Moves towards a goal, the same way for every number of frames per second.
inline void KoiEase(float& value, float goal, float seconds, float time) {
    value += (goal - value) * (1 - std::exp(-seconds / time));
}

inline float KoiBell(float value, float width) {
    const float t = value / width;
    return std::exp(-t * t);
}

struct KoiSpan {
    int from = 0;
    int to = 0;
};

struct KoiPoint {
    float x;
    float y;
};

struct KoiColour {
    float r;
    float g;
    float b;
};

inline KoiColour KoiMix(KoiColour from, KoiColour to, float part) {
    return {KoiMix(from.r, to.r, part), KoiMix(from.g, to.g, part),
            KoiMix(from.b, to.b, part)};
}

inline KoiColour operator*(KoiColour colour, float light) {
    return {colour.r * light, colour.g * light, colour.b * light};
}

// Half the width of the body for every place on it.
struct KoiShape {
    static constexpr int kSize = 1501;  // from -0.1 to 1.4
    std::vector<float> half;

    KoiShape() : half(kSize) {
        static constexpr float kAt[] = {0,    .004f, .014f, .035f, .07f, .12f,
                                        .18f, .25f,  .34f,  .43f,  .52f, .62f,
                                        .72f, .82f,  .90f,  .97f,  1.04f, 1.1f};
        static constexpr float kHalf[] = {
            0,     .020f, .036f, .051f, .066f, .080f, .092f, .102f, .108f,
            .107f, .099f, .084f, .066f, .048f, .037f, .032f, .020f, 0};
        std::vector<float> raw(kSize);
        for (int i = 0; i < kSize; i++) {
            const float at = i * 0.001f - 0.1f;
            for (size_t k = 1; k < std::size(kAt); k++) {
                if (at >= kAt[k - 1] && at < kAt[k]) {
                    raw[i] = KoiMix(kHalf[k - 1], kHalf[k],
                                    (at - kAt[k - 1]) / (kAt[k] - kAt[k - 1]));
                }
            }
        }
        // Round everywhere but at the nose.
        for (int i = 0; i < kSize; i++) {
            float sum = 0;
            for (int k = -30; k <= 30; k++) {
                if (i + k >= 0 && i + k < kSize) {
                    sum += raw[i + k] * (0.5f + 0.5f * std::cos(k * kKoiTau / 60));
                }
            }
            const float at = i * 0.001f - 0.1f;
            half[i] = KoiMix(raw[i], sum / 30, SurfStep(0.03f, 0.09f, at));
        }
    }

    float At(float place) const {
        const float at = (place + 0.1f) * 1000;
        if (at <= 0 || at >= kSize - 1) {
            return 0;
        }
        const int i = static_cast<int>(at);
        return KoiMix(half[i], half[i + 1], at - i);
    }
};

// A fan shaped fin with its root at 0,0 that points along the first axis.
inline float KoiFan(float along,
                    float across,
                    float size,
                    float spread,
                    float rays,
                    float pixels) {
    const float distance = std::sqrt(along * along + across * across);
    if (distance > size * 1.15f) {
        return 0;
    }
    const float turn = std::atan2(across, along) / spread;
    const float side = std::min(std::abs(turn), 1.2f);
    // The rays in front are longer.
    const float edge =
        size * (1 - 0.30f * side * side - 0.16f * std::pow(side, 6.0f) +
                0.10f * turn);
    const float alpha =
        SurfClamp((edge - distance) * pixels * 0.8f + 0.5f) *
        SurfClamp((1 - side) * distance * spread * pixels * 0.8f + 0.5f);
    if (alpha <= 0) {
        return 0;
    }
    const float ray = 0.5f + 0.5f * std::cos(turn * kKoiTau / 2 * rays);
    const float out = distance / size;
    return alpha *
           (0.80f - 0.42f * out + 0.16f * ray * out +
            0.20f * SurfStep(0.6f, 1, -turn)) *
           SurfStep(0, 0.12f, out);
}

enum KoiKind {
    kKoiKohaku,
    kKoiGold,
    kKoiAsagi,
    kKoiUtsuri,
    kKoiTancho,
    kKoiKinds
};

// One individual, laid out straight. All pictures have an empty border, so a
// place outside of them can be pulled to the border.
struct KoiBody {
    KoiKind kind = kKoiKohaku;
    float length = 0;  // units
    float scale = 0;   // texels per fish length
    int width = 0;
    int height = 0;
    std::vector<UINT32> skin;  // premultiplied
    int shadeWidth = 0;
    int shadeHeight = 0;
    std::vector<float> shade;  // soft and with a quarter of the texels
    int finWidth = 0;
    int finHeight = 0;
    float finAcross = 0;
    std::vector<UINT8> fin;  // a breast fin
    KoiColour finColour{};
};

// Paints a new individual, a few rows per frame because it takes some
// milliseconds.
class KoiPainter {
public:
    static constexpr int kFine = 2;  // samples per texel in both directions
    static constexpr int kShade = 4;

    explicit KoiPainter(const KoiShape& shape) : shape_(shape) {}

    bool Idle() const { return !body_; }
    bool Done() const { return body_ && row_ > body_->height; }
    std::unique_ptr<KoiBody> Take() { return std::move(body_); }

    // perUnit and perPixel: texels for one unit and for one pixel.
    void Begin(std::unique_ptr<KoiBody> body,
               KoiKind kind,
               float length,
               float perUnit,
               float perPixel,
               UINT32 seed) {
        body_ = std::move(body);
        row_ = 0;
        KoiBody& b = *body_;
        b.kind = kind;
        b.length = length;
        b.scale = length * perUnit;
        b.width = static_cast<int>((kKoiTo - kKoiFrom) * b.scale) + 1;
        b.height = static_cast<int>(2 * kKoiAcross * b.scale) + 1;
        b.skin.assign(static_cast<size_t>(b.width) * b.height, 0);
        b.shadeWidth = b.width / kShade + 2;
        b.shadeHeight = b.height / kShade + 2;
        b.shade.assign(static_cast<size_t>(b.shadeWidth) * b.shadeHeight, 0);
        fine_ = b.scale * kFine;
        // The picture has more texels than the screen has pixels. A little blur
        // makes one sample per pixel enough.
        blur_ = 0.25f * SurfClamp(perPixel - 1);
        for (auto& row : rows_) {
            row.assign(static_cast<size_t>(b.width) * 4, 0);
        }
        SurfRandom random(seed);
        wide_ = std::make_unique<SurfNoise>(26, 10, seed + 1);
        small_ = std::make_unique<SurfNoise>(74, 30, seed + 2);
        ChooseLook(random);
        PrepareColumns();
        PaintFin(random);
    }

    // The work of one row differs a lot, so empty rows count as a quarter.
    void Work(float rows) {
        while (rows > 0 && row_ <= body_->height) {
            const bool full =
                std::abs(row_ - body_->height / 2) < body_->height * 0.22f;
            PaintRow();
            rows -= full ? 1 : 0.25f;
        }
    }

private:
    struct Spot {
        float at;
        float across;
        float perLength;
        float perBreadth;
    };
    struct Column {
        float at;
        float half;
        float perHalf;
        float reach;  // nothing is farther from the middle
        float head;
        float scales;
        float scalesLight;
        float ridge;
        float gloss;
        float cheek;
        float blade;
        float bladeMiddle;
        float bladeAlpha;
        float tail;
        float tailHalf;
        float tailAlpha;
        float finTint;
        float flank;
    };

    static float Jitter(SurfRandom& random, float amount) {
        return 1 + random(-amount, amount);
    }

    void AddSpot(float at, float across, float length, float breadth) {
        if (spotCount_ < static_cast<int>(spots_.size())) {
            spots_[spotCount_++] = {at, across, 1 / length, 1 / breadth};
        }
    }

    void ChooseLook(SurfRandom& random) {
        KoiBody& b = *body_;
        spotCount_ = 0;
        soft_ = 0.045f;
        net_ = 0.17f;
        tinted_ = true;
        tint_ = {.93f, .55f, .36f};
        b.finColour = {.90f, .92f, .92f};
        float side = random() < 0.5f ? -1 : 1;
        if (b.kind == kKoiKohaku) {
            base_ = {.93f, .92f, .88f};
            spot_ = {.84f * Jitter(random, .05f), .20f * Jitter(random, .22f),
                     .075f * Jitter(random, .2f)};
            if (random() < 0.86f) {
                AddSpot(random(.095f, .130f), side * random(0, .12f),
                        random(.055f, .082f), random(.50f, .72f));
            }
            for (float at = random(.27f, .37f); at < .80f;) {
                const float length = random(.055f, .115f);
                AddSpot(at, side * random(.05f, .48f), length,
                        random(.62f, 1.25f));
                if (random() < 0.75f) {
                    side = -side;
                }
                at += length + random(.055f, .15f);
            }
            if (random() < 0.6f) {
                AddSpot(random(.87f, .93f), side * random(0, .4f),
                        random(.030f, .045f), random(.8f, 1.1f));
            }
        } else if (b.kind == kKoiGold) {
            const float deep = random();
            base_ = KoiMix({1.03f, .74f, .22f}, {1.00f, .62f, .13f}, deep);
            headColour_ = {1.05f, .86f, .46f};
            headAlpha_ = random(.35f, .65f);
            b.finColour = {.98f, .80f, .42f};
            net_ = random(.24f, .36f);
            tinted_ = false;
        } else if (b.kind == kKoiUtsuri) {
            base_ = {.105f, .12f, .16f};
            spot_ = {.93f, .37f * Jitter(random, .09f),
                     .085f * Jitter(random, .2f)};
            b.finColour = {.50f, .48f, .50f};
            tint_ = {.80f, .40f, .18f};
            // Some have a dark head.
            for (float at = random() < .25f ? random(.20f, .25f)
                                            : random(.055f, .085f);
                 at < .92f;) {
                const float length = random(.062f, .098f);
                AddSpot(at, side * random(at < .1f ? .22f : .08f, .45f), length,
                        random(.55f, at < .1f ? .80f : 1.15f));
                if (random() < 0.85f) {
                    side = -side;
                }
                at += length + random(.085f, .135f);
            }
        } else if (b.kind == kKoiTancho) {
            base_ = {.94f, .94f, .92f};
            spot_ = {.82f, .13f * Jitter(random, .3f), .08f};
            soft_ = 0.03f;
            tinted_ = false;
            AddSpot(random(.108f, .124f), random(-.05f, .05f),
                    random(.046f, .060f), random(.42f, .56f));
        } else {
            base_ = {.36f * Jitter(random, .05f), .49f * Jitter(random, .05f),
                     .60f * Jitter(random, .05f)};
            headColour_ = {.80f, .85f, .86f};
            headAlpha_ = 1;
            flankColour_ = {.90f, .42f * Jitter(random, .15f), .16f};
            flankFrom_ = random(.62f, .76f);
            b.finColour = {.86f, .72f, .60f};
            net_ = 0.52f;
        }
    }

    void PrepareColumns() {
        const KoiBody& b = *body_;
        columns_.resize(static_cast<size_t>(b.width) * kFine);
        for (size_t i = 0; i < columns_.size(); i++) {
            Column& c = columns_[i];
            const float at = c.at = (i + 0.5f) / fine_ + kKoiFrom;
            c.half = shape_.At(at);
            c.perHalf = 1 / std::max(c.half, 1e-4f);
            c.head = b.kind == kKoiAsagi ? 0 : SurfStep(.24f, .10f, at);
            const float collar = SurfStep(.235f, .28f, at);
            c.scales = collar * SurfStep(1, .90f, at);
            c.scalesLight = collar;
            c.ridge = .16f * SurfStep(.02f, .16f, at) * SurfStep(1, .6f, at);
            c.gloss = SurfStep(1.05f, .5f, at) * .20f;
            c.cheek = .13f * KoiBell(at - .055f, .028f);
            c.blade = SurfStep(.335f, .42f, at) * SurfStep(.78f, .50f, at);
            c.bladeMiddle = .010f * std::sin((at - .36f) * 7);
            c.bladeAlpha = .42f + .16f * std::cos(at * 260);
            c.finTint = tinted_ ? SurfStep(1.12f, .97f, at) * .65f : 0;
            c.flank = SurfStep(.10f, .18f, at) * .9f;
            const float u = std::clamp((at - .955f) / .34f, 0.0f, 1.2f);
            c.tail = u;
            c.tailHalf =
                .024f + .092f * std::pow(u, .9f) - .022f * u * u * u * u;
            c.tailAlpha = SurfStep(.955f, .985f, at);
            const float edge = 1.5f / fine_;
            c.reach = at < -edge ? -1 : c.half + edge;
            if (at > .5f && at < .68f) {
                c.reach = std::max(c.reach, .215f);
            } else if (at > .78f && at < .955f) {
                c.reach = std::max(c.reach, .085f);
            } else if (at >= .955f) {
                c.reach = c.tailHalf + 2 * edge;
            }
        }
    }

    void PaintFin(SurfRandom& random) {
        KoiBody& b = *body_;
        const float size = random(.182f, .214f);
        b.finAcross = size * 0.75f;
        b.finWidth = static_cast<int>(size * 1.2f * b.scale) + 4;
        b.finHeight = static_cast<int>(2 * b.finAcross * b.scale) + 2;
        // Samples read four bytes at once.
        b.fin.assign(static_cast<size_t>(b.finWidth) * b.finHeight + 4, 0);
        for (int y = 1; y < b.finHeight - 1; y++) {
            for (int x = 1; x < b.finWidth - 2; x++) {
                b.fin[static_cast<size_t>(y) * b.finWidth + x] =
                    static_cast<UINT8>(
                        KoiFan((x + 0.5f) / b.scale,
                               (y + 0.5f) / b.scale - b.finAcross, size, .62f, 7,
                               b.scale / (1 + 2 * blur_)) *
                            (.92f * 255) +
                        0.5f);
            }
        }
    }

    KoiColour BodyColour(const Column& c, float y, float wide, float fine) {
        const KoiKind kind = body_->kind;
        const float q = y * c.perHalf;
        const float inside = std::clamp(q, -1.0f, 1.0f);
        const float round = std::sqrt(1 - inside * inside);
        const float wobble = (wide - .5f) * .13f + (fine - .5f) * .05f;
        KoiColour colour = base_;
        if (spotCount_ > 0) {
            float cover = 0;
            for (int i = 0; i < spotCount_; i++) {
                const Spot& spot = spots_[i];
                const float dx = (c.at - spot.at) * spot.perLength;
                const float dy = (q * .8f - spot.across) * spot.perBreadth;
                if (dx * dx + dy * dy < 2.5f) {
                    cover = std::max(
                        cover, SurfStep(1 + soft_ * 2, 1 - soft_ * 2,
                                        std::sqrt(dx * dx + dy * dy) +
                                            wobble * 3.2f));
                }
            }
            colour = KoiMix(colour, spot_, cover);
            if (kind == kKoiKohaku) {
                const float more = cover * .125f * (fine - .5f);
                colour.r += more;
                colour.g += more * .8f;
                colour.b += more * .3f;
            }
        } else if (kind == kKoiGold) {
            colour = KoiMix(colour, headColour_, c.head * headAlpha_);
            const float light = KoiBell(q + .1f, .34f) * c.gloss;
            colour.r += light;
            colour.g += light * .85f;
            colour.b += light * .5f;
        } else if (kind == kKoiAsagi) {
            colour = KoiMix(colour, headColour_,
                            SurfStep(.23f, .17f, c.at + wobble * .3f));
            colour = KoiMix(
                colour, flankColour_,
                SurfStep(flankFrom_, flankFrom_ + .22f, std::abs(q) + wobble) *
                    c.flank);
        }

        // A net of small scales, only a breath of it.
        if (c.scalesLight > 0) {
            const float row = q * 5.2f;
            const float whole = std::floor(row);
            const float part = row - whole - .5f;
            const float odd = static_cast<int>(whole) & 1 ? .5f : 0;
            float u = c.at / .0265f + odd + 1.8f * part * part;
            u -= std::floor(u);
            const float line = SurfStep(.62f, .98f, u) * c.scales *
                               (.5f + .5f * round);
            const float light =
                SurfStep(.45f, .1f, u) * c.scalesLight * round * .35f;
            colour = colour * ((1 - net_ * line) * (1 + net_ * light));
        }

        // Roundness, gill covers, nose and eyes.
        const float ridge =
            c.ridge > 0 ? KoiBell(q, .30f) * c.ridge : 0;
        float light = .44f + .60f * std::pow(round, .9f) + ridge;
        const float gill = c.at - (.205f - .055f * q * q);
        if (std::abs(gill) < .02f) {
            light *= 1 - .42f * KoiBell(gill, .0055f) *
                             SurfStep(.12f, .40f, std::abs(q));
        }
        if (c.cheek > .001f) {
            light *= 1 - c.cheek * KoiBell(std::abs(q) - .42f, .16f);
        }
        colour = colour * light;
        if (c.at < .11f) {
            const float across = std::abs(y);
            const float eye = std::hypot((c.at - .078f) / 1.25f, across - .0575f);
            colour = KoiMix(colour, {.55f, .50f, .40f},
                            SurfClamp((.0125f - eye) * fine_ + .5f) * .55f);
            colour = KoiMix(colour, {.03f, .035f, .05f},
                            SurfClamp((.0090f - eye) * fine_ + .5f));
            const float nose = std::hypot(c.at - .032f, across - .016f);
            colour = KoiMix(colour, {.10f, .08f, .08f},
                            SurfClamp((.0045f - nose) * fine_ + .5f) * .5f);
        }
        return colour;
    }

    // Tail and belly fins, seen through.
    float FinAlpha(const Column& c, float y) const {
        const float across = std::abs(y);
        float alpha = 0;
        if (c.at > .955f) {
            const float end = 1.165f + .095f * SurfStep(0, .070f, across) -
                              .075f * SurfStep(.066f, .112f, across);
            alpha = SurfClamp((c.tailHalf - across) * fine_ * .5f + .5f) *
                    SurfStep(end + .012f, end - .012f, c.at) * c.tailAlpha;
            if (alpha > 0) {
                const float turn = std::atan2(y, c.at - .80f);
                alpha *= .88f - .50f * c.tail +
                         .13f * std::cos(turn * 62) * c.tail;
            }
        } else if (c.at > .5f && c.at < .69f) {
            constexpr float kCos = 0.81387f;  // of 0.62
            constexpr float kSin = 0.58104f;
            const float dx = c.at - .53f;
            const float dy = across - .080f;
            alpha = KoiFan(dx * kCos + dy * kSin, dy * kCos - dx * kSin, .125f,
                           .55f, 5, fine_) *
                    .9f;
        } else if (c.at > .78f) {
            alpha = KoiFan(c.at - .80f, across - .025f, .085f, .5f, 4, fine_) *
                    .6f;
        }
        return alpha;
    }

    // Adds one sample to a texel.
    void Sample(const Column& c, float y, float v, size_t column, float* out) {
        const float across = std::abs(y);
        // Fades with its width, or a thin line would run on behind the tail.
        const float body =
            c.at > 0 ? SurfClamp((c.half - across) * fine_ * .8f + .5f) *
                           SurfClamp(c.half * fine_ * 1.6f)
                     : 0;
        KoiColour colour{};
        float alpha = 0;
        if (body < 1) {
            alpha = FinAlpha(c, y);
            if (alpha > 0) {
                const float light =
                    alpha * (.80f + .20f * SurfStep(.2f, .8f, alpha));
                colour = KoiMix(body_->finColour, tint_, c.finTint) * light;
            }
        }
        if (body > 0) {
            const float u = (column + 0.5f) / columns_.size();
            const KoiColour skin = BodyColour(c, y, wide_->At(u * 26, v * 10),
                                              small_->At(u * 74, v * 30));
            colour = KoiMix(colour, skin, body);
            alpha += (1 - alpha) * body;
            if (c.blade > 0) {
                // The back fin, a thin leaning blade.
                const float tall = .0135f * c.blade;
                const float e = y - c.bladeMiddle;
                colour = colour *
                         (1 - .38f * KoiBell(e + .004f, .006f) * c.blade);
                const float cover =
                    tall > .001f
                        ? SurfClamp((tall - std::abs(e - tall * .55f)) * fine_ *
                                        .7f +
                                    .5f) *
                              c.bladeAlpha
                        : 0;
                const KoiColour& fin = body_->finColour;
                colour = KoiMix(colour,
                                {fin.r * .34f + skin.r * .78f,
                                 fin.g * .34f + skin.g * .78f,
                                 fin.b * .34f + skin.b * .78f},
                                cover);
            }
        }
        out[0] += colour.b;
        out[1] += colour.g;
        out[2] += colour.r;
        out[3] += alpha;
    }

    // Paints one row and finishes the one before.
    void PaintRow() {
        KoiBody& b = *body_;
        std::vector<float>& row = rows_[row_ % 3];
        std::fill(row.begin(), row.end(), 0.0f);
        if (row_ > 1 && row_ < b.height - 2) {
            for (int k = 0; k < kFine; k++) {
                const float fine = row_ + (k + 0.5f) / kFine;
                const float y = fine / b.scale - kKoiAcross;
                const float across = std::abs(y);
                for (int x = 2 * kFine; x < (b.width - 2) * kFine; x++) {
                    const Column& c = columns_[x];
                    if (across < c.reach) {
                        Sample(c, y, fine / b.height, x, &row[x / kFine * 4]);
                    }
                }
            }
            float before[4] = {};
            for (int x = 0; x < b.width; x++) {
                for (int k = 0; k < 4; k++) {
                    float& value = row[static_cast<size_t>(x) * 4 + k];
                    const float here = value * (1.0f / (kFine * kFine));
                    const float next =
                        x + 1 < b.width ? row[static_cast<size_t>(x) * 4 + 4 + k] *
                                              (1.0f / (kFine * kFine))
                                        : 0;
                    value = here + (before[k] + next - 2 * here) * blur_;
                    before[k] = here;
                }
            }
        }
        if (row_ > 0) {
            Finish(row_ - 1);
        }
        if (++row_ > b.height) {
            SoftenShade();
        }
    }

    void Finish(int y) {
        KoiBody& b = *body_;
        const float* above = rows_[(y + 2) % 3].data();
        const float* here = rows_[y % 3].data();
        const float* under = rows_[(y + 1) % 3].data();
        UINT32* line = &b.skin[static_cast<size_t>(y) * b.width];
        float* shade =
            &b.shade[static_cast<size_t>(y / kShade) * b.shadeWidth];
        for (int x = 0; x < b.width; x++) {
            float value[4];
            for (int k = 0; k < 4; k++) {
                const int i = x * 4 + k;
                value[k] =
                    here[i] + (above[i] + under[i] - 2 * here[i]) * blur_;
            }
            if (value[3] <= 0) {
                continue;
            }
            auto pack = [](float v) {
                return static_cast<UINT32>(SurfClamp(v) * 255 + 0.5f);
            };
            line[x] = pack(value[0] * kKoiRange) |
                      pack(value[1] * kKoiRange) << 8 |
                      pack(value[2] * kKoiRange) << 16 | pack(value[3]) << 24;
            shade[x / kShade] += value[3] * (1.0f / (kShade * kShade));
        }
    }

    void SoftenShade() {
        KoiBody& b = *body_;
        const float width = .042f * b.scale / kShade;
        const int reach = static_cast<int>(width * 3) + 1;
        std::vector<float> weights(reach + 1);
        float sum = 0;
        for (int k = 0; k <= reach; k++) {
            weights[k] = std::exp(-0.5f * k * k / (width * width));
            sum += k ? 2 * weights[k] : weights[k];
        }
        std::vector<float> middle(b.shade.size());
        auto blur = [&](const std::vector<float>& from, std::vector<float>& to,
                        int count, int lines, int step, int lineStep) {
            for (int j = 0; j < lines; j++) {
                for (int i = 0; i < count; i++) {
                    float value = 0;
                    const int first = std::max(-reach, -i);
                    const int last = std::min(reach, count - 1 - i);
                    for (int k = first; k <= last; k++) {
                        value += from[static_cast<size_t>(j) * lineStep +
                                      static_cast<size_t>(i + k) * step] *
                                 weights[std::abs(k)];
                    }
                    to[static_cast<size_t>(j) * lineStep +
                       static_cast<size_t>(i) * step] = value / sum;
                }
            }
        };
        const int w = b.shadeWidth;
        const int h = b.shadeHeight;
        blur(b.shade, middle, w, h, 1, w);
        blur(middle, b.shade, h, w, w, 1);
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                if (x == 0 || y == 0 || x == w - 1 || y == h - 1) {
                    b.shade[static_cast<size_t>(y) * w + x] = 0;
                }
            }
        }
    }

    const KoiShape& shape_;
    std::unique_ptr<KoiBody> body_;
    int row_ = 0;
    float fine_ = 1;
    float blur_ = 0;
    std::array<std::vector<float>, 3> rows_;
    std::vector<Column> columns_;
    std::unique_ptr<SurfNoise> wide_;
    std::unique_ptr<SurfNoise> small_;
    std::array<Spot, 12> spots_;
    int spotCount_ = 0;
    KoiColour base_{};
    KoiColour spot_{};
    KoiColour headColour_{};
    KoiColour flankColour_{};
    KoiColour tint_{};
    float headAlpha_ = 0;
    float flankFrom_ = 0;
    float soft_ = 0;
    float net_ = 0;
    bool tinted_ = false;
};

// The way of a fish: a smooth curve through some points, straight on at both
// ends.
struct KoiPath {
    static constexpr float kStep = 4;
    struct Place {
        float x;
        float y;
        float dx;
        float dy;
    };
    std::vector<Place> places;

    float Length() const { return (places.size() - 1) * kStep; }

    Place At(float distance) const {
        const float at = distance / kStep;
        const int last = static_cast<int>(places.size()) - 1;
        const int i = std::clamp(static_cast<int>(at), 0, last - 1);
        const Place& a = places[i];
        const Place& b = places[i + 1];
        if (at <= 0) {
            return {a.x + a.dx * distance, a.y + a.dy * distance, a.dx, a.dy};
        }
        if (at >= last) {
            const float more = distance - last * kStep;
            return {b.x + b.dx * more, b.y + b.dy * more, b.dx, b.dy};
        }
        const float part = at - i;
        return {KoiMix(a.x, b.x, part), KoiMix(a.y, b.y, part),
                KoiMix(a.dx, b.dx, part), KoiMix(a.dy, b.dy, part)};
    }

    void Build(const std::vector<KoiPoint>& way) {
        constexpr int kParts = 16;
        constexpr int kReach = 7;
        const int count = static_cast<int>(way.size());
        std::vector<KoiPoint> raw;
        auto point = [&](int i) {
            const int k = std::clamp(i, 0, count - 1);
            if (i == k) {
                return way[k];
            }
            const KoiPoint& close = way[k ? count - 2 : 1];
            return KoiPoint{2 * way[k].x - close.x, 2 * way[k].y - close.y};
        };
        for (int i = 0; i + 1 < count; i++) {
            const KoiPoint a = point(i - 1);
            const KoiPoint b = point(i);
            const KoiPoint c = point(i + 1);
            const KoiPoint d = point(i + 2);
            auto curve = [](float a, float b, float c, float d, float u) {
                return 0.5f * (2 * b + (c - a) * u +
                               (2 * a - 5 * b + 4 * c - d) * u * u +
                               (3 * b - a - 3 * c + d) * u * u * u);
            };
            for (int k = 0; k < kParts; k++) {
                const float u = static_cast<float>(k) / kParts;
                raw.push_back(
                    {curve(a.x, b.x, c.x, d.x, u), curve(a.y, b.y, c.y, d.y, u)});
            }
        }
        raw.push_back(way.back());

        // Softens the bends, and measures the curve in equal steps.
        const int size = static_cast<int>(raw.size());
        auto beyond = [&](int i) {
            if (i < 0) {
                return KoiPoint{raw[0].x + (raw[1].x - raw[0].x) * i,
                                raw[0].y + (raw[1].y - raw[0].y) * i};
            }
            if (i >= size) {
                const KoiPoint& a = raw[size - 2];
                const KoiPoint& b = raw[size - 1];
                const int more = i - size + 1;
                return KoiPoint{b.x + (b.x - a.x) * more,
                                b.y + (b.y - a.y) * more};
            }
            return raw[i];
        };
        places.clear();
        KoiPoint before{};
        float done = 0;
        float next = 0;
        for (int i = 0; i < size; i++) {
            KoiPoint now{};
            for (int k = -kReach; k <= kReach; k++) {
                const float weight =
                    (0.5f + 0.5f * std::cos(k * (kKoiTau / 2) / (kReach + 1))) /
                    (kReach + 1);
                const KoiPoint p = beyond(i + k);
                now.x += p.x * weight;
                now.y += p.y * weight;
            }
            if (i == 0) {
                places.push_back({now.x, now.y, 1, 0});
                next = kStep;
            } else {
                const float step = std::hypot(now.x - before.x, now.y - before.y);
                while (step > 0 && next <= done + step) {
                    const float part = (next - done) / step;
                    places.push_back({KoiMix(before.x, now.x, part),
                                      KoiMix(before.y, now.y, part), 1, 0});
                    next += kStep;
                }
                done += step;
            }
            before = now;
        }
        while (places.size() < 3) {
            Place more = places.back();
            more.x += kStep;
            places.push_back(more);
        }
        const int last = static_cast<int>(places.size()) - 1;
        for (int i = 0; i <= last; i++) {
            const Place& a = places[std::max(i - 1, 0)];
            const Place& b = places[std::min(i + 1, last)];
            const float dx = b.x - a.x;
            const float dy = b.y - a.y;
            const float perLength = 1 / std::max(std::hypot(dx, dy), 1e-3f);
            places[i].dx = dx * perLength;
            places[i].dy = dy * perLength;
        }
    }
};

// How a fish lies on the screen in one frame, in pixels. Its spine is given by
// the distance from a straight line that runs from the head to the tail.
struct KoiPose {
    static constexpr int kKnots = 80;
    static constexpr int kBends = 160;
    struct Bend {
        float offset;
        float slope;
        float place;
        float perHalf;
    };
    float x = 0;
    float y = 0;
    float dx = 1;
    float dy = 0;
    float left = 0;
    float right = 0;
    float top = 0;
    float bottom = 0;
    float first = 0;
    float perStep = 1;
    float perLength = 1;
    std::array<Bend, kBends + 1> bends;
};

struct KoiFish {
    std::unique_ptr<KoiBody> body;
    KoiPath path;
    float depth = 0;
    float speed = 0;  // units per second
    float beat = 0;   // of the tail
    int direction = 1;
    float distance = 0;
    float phase = 0;
    // Strokes and gliding.
    float burst = 0;
    float burstPhase = 0;
    float burstTime = 4;
    float push = 0;  // the speed follows the strokes a little later
    // Now and then it dawdles or hurries.
    float mood = 1;
    float moodGoal = 1;
    float moodLeft = 0;
    float pace = 1;  // keeps the distance to the one in front
    float finPhase = 0;
    float finShift = 0;
    float finRate = 1;
    float touch = kKoiGone;  // seconds until the nose touches the surface
    float lift = 0;
    KoiPose pose;
};

// Duckweed or a petal. One picture that turns as a whole.
struct KoiFloat {
    static constexpr float kReach = 13;
    bool weed = false;
    float x = 0;
    float y = 0;
    float vx = 0;
    float vy = 0;
    float pushX = 0;
    float pushY = 0;
    float turn = 0;
    float turning = 0;
    std::array<float, 6> phases{};
    std::array<float, 6> rates{};
    int size = 0;
    float perUnit = 1;
    std::vector<UINT32> skin;
    std::vector<UINT8> shade;
    // On the screen, in pixels.
    float px = 0;
    float py = 0;
    float cos = 1;
    float sin = 0;
    float light = 1;
};

struct KoiRipples {
    float x = 0;
    float y = 0;
    float age = kKoiGone;
    static constexpr float kEnd = 6.4f;
    static constexpr float kPerUnit = 4;
    std::vector<float> slopes;  // by distance

    bool Active() const { return age < kEnd; }

    // Slope of the surface: small groups of waves that run out and spread.
    static float Slope(float distance, float age) {
        static constexpr float kGroups[3][3] = {
            {0, 1, 40}, {.62f, .62f, 37}, {1.35f, .30f, 34}};
        float slope = 0;
        for (const auto& group : kGroups) {
            const float t = age - group[0];
            if (t <= 0 || t >= 5) {
                continue;
            }
            const float front = 5 + group[2] * t;
            const float width = 6 + 4.2f * t;
            const float away = distance - front;
            if (std::abs(away + 3) > 3.5f * width) {
                continue;
            }
            slope += group[1] * SurfStep(0, .25f, t) *
                     KoiBell(away + 3, width) *
                     std::sin(kKoiTau * away / (9 + 2.2f * t)) /
                     (1 + .55f * t) * SurfStep(5, 2.6f, t);
        }
        return slope * SurfStep(0, 7, distance);
    }
};

// Light bent by the waves of the surface: rays that are moved by the slope of
// some slow waves and counted where they reach the ground. A new net is traced
// every few frames, a part of it in each; the frames between mix two of them.
struct KoiNet {
    static constexpr int kWaves = 6;
    static constexpr int kEdge = 8;  // samples around the cells
    static constexpr double kEvery = 1.0 / 6;
    int columns = 0;  // cells
    int rows = 0;
    int stride = 0;   // of a finished net, with one cell around it
    int across = 0;   // samples, two per cell
    int down = 0;
    int pad = 0;      // rays start this many cells outside
    int rayColumns = 0;
    int rayRows = 0;
    float unitsPerCell = 1;
    std::vector<float> waves;  // cos and sin along a row, eight rays each
    std::array<float, kWaves> perCellY;
    std::array<float, kWaves> reachX;
    std::array<float, kWaves> reachY;
    std::array<double, kWaves> rates;
    std::array<double, kWaves> starts;
    std::vector<UINT16> counts;
    std::vector<float> sums;
    std::array<std::vector<float>, 3> cells;  // now, next and being traced
    std::vector<float> patches;  // where the light is strong, one per 8 cells
    int patchColumns = 0;
    int patchRows = 0;
    // For the net being traced.
    std::array<float, kWaves> phases;
    std::array<float, kWaves> strengths;
    long long key = -1;  // number of the net in cells[0]
    int traced = 0;
};

// What one row of the picture is made of.
struct KoiRow {
    std::vector<float> b;
    std::vector<float> g;
    std::vector<float> r;
    std::vector<float> a;
    std::vector<float> light;
    std::vector<float> shade;
    std::vector<float> low;
};

// All that the fast part of the drawing reads. Columns are padded.
struct KoiScene {
    int width = 0;
    int height = 0;
    int stride = 0;
    int cell = 2;  // pixels per cell of the light net
    float unit = 1;
    std::vector<UINT8> depth;  // of the water
    std::vector<UINT8> grain;
    std::vector<float> calmLight;  // factors for text
    std::vector<float> calmFish;
    std::vector<float> dither;
    KoiNet net;
    float netPart = 0;
    std::vector<float> shade;  // of the fish, same cells as the net
    std::vector<KoiSpan> shadeSpans;
    std::vector<std::unique_ptr<KoiFish>> fish;  // the deepest first
    std::vector<KoiFloat> floats;
    KoiRow row;
    KoiRipples ripples;
    float spill = 0;  // units below the taskbar for the ripples
    std::vector<UINT32> copy;
    UINT32* pixels = nullptr;
};

constexpr int kKoiDither = 64;

SURF_INLINE Float8 KoiRamp() {
    return Float8{0, 1, 2, 3, 4, 5, 6, 7};
}

SURF_INLINE void KoiStore(float* to, Float8 value) {
    __builtin_memcpy(to, &value, sizeof(value));
}

SURF_INLINE Float8 KoiLoadBytes(const UINT8* from) {
    KoiByte8 value;
    __builtin_memcpy(&value, from, sizeof(value));
    return __builtin_convertvector(value, Float8);
}

SURF_INLINE Float8 KoiFloor(Int8 value) {
    return __builtin_convertvector(value, Float8);
}

// The four neighbours of a place in a picture and how much each counts, in
// 1/256.
struct KoiTaps {
    Int8 at;
    Int8 w00;
    Int8 w10;
    Int8 w01;
    Int8 w11;
};

SURF_INLINE KoiTaps KoiTap(Float8 x, Float8 y, int stride) {
    const Int8 i = __builtin_convertvector(x, Int8);
    const Int8 j = __builtin_convertvector(y, Int8);
    const Float8 u = (x - KoiFloor(i)) * 256.0f;
    const Float8 v = y - KoiFloor(j);
    KoiTaps taps;
    taps.at = j * stride + i;
    taps.w11 = __builtin_convertvector(u * v, Int8);
    taps.w10 = __builtin_convertvector(u, Int8) - taps.w11;
    const Int8 down = __builtin_convertvector(v * 256.0f, Int8);
    taps.w01 = down - taps.w11;
    taps.w00 = 256 - down - taps.w10;
    return taps;
}

// Four channels from 0 to 65280.
struct KoiTexel {
    Int8 rb;
    Int8 ag;
};

SURF_INLINE KoiTexel KoiFetch(const UINT32* picture,
                              const KoiTaps& taps,
                              int stride) {
    const Int8 t00 = SurfFetch(picture, taps.at);
    const Int8 t10 = SurfFetch(picture + 1, taps.at);
    const Int8 t01 = SurfFetch(picture + stride, taps.at);
    const Int8 t11 = SurfFetch(picture + stride + 1, taps.at);
    constexpr int kMask = 0xFF00FF;
    KoiTexel texel;
    texel.rb = (t00 & kMask) * taps.w00 + (t10 & kMask) * taps.w10 +
               (t01 & kMask) * taps.w01 + (t11 & kMask) * taps.w11;
    texel.ag = ((t00 >> 8) & kMask) * taps.w00 +
               ((t10 >> 8) & kMask) * taps.w10 +
               ((t01 >> 8) & kMask) * taps.w01 +
               ((t11 >> 8) & kMask) * taps.w11;
    return texel;
}

SURF_INLINE Float8 KoiLow(Int8 value) {
    return __builtin_convertvector(value & 0xFFFF, Float8);
}

SURF_INLINE Float8 KoiHigh(Int8 value) {
    return __builtin_convertvector((value >> 16) & 0xFFFF, Float8);
}

SURF_INLINE Int8 KoiPairs(const UINT8* bytes, Int8 index) {
    int at[8];
    __builtin_memcpy(at, &index, sizeof(at));
    UINT16 pairs[8];
    for (int k = 0; k < 8; k++) {
        __builtin_memcpy(&pairs[k], bytes + at[k], sizeof(UINT16));
    }
    const int values[8] = {pairs[0], pairs[1], pairs[2], pairs[3],
                           pairs[4], pairs[5], pairs[6], pairs[7]};
    Int8 value;
    __builtin_memcpy(&value, values, sizeof(value));
    return value;
}

// One channel from 0 to 1.
SURF_INLINE Float8 KoiFetchByte(const UINT8* bytes,
                                const KoiTaps& taps,
                                int stride) {
    const Int8 above = KoiPairs(bytes, taps.at);
    const Int8 under = KoiPairs(bytes + stride, taps.at);
    return __builtin_convertvector(
               (above & 0xFF) * taps.w00 + (above >> 8) * taps.w10 +
                   (under & 0xFF) * taps.w01 + (under >> 8) * taps.w11,
               Float8) *
           (1 / 65280.0f);
}

SURF_INLINE Float8 KoiPick(const float* values, Int8 index) {
    int at[8];
    __builtin_memcpy(at, &index, sizeof(at));
    return Float8{values[at[0]], values[at[1]], values[at[2]], values[at[3]],
                  values[at[4]], values[at[5]], values[at[6]], values[at[7]]};
}

SURF_INLINE Float8 KoiFetchFloat(const float* values,
                                 const KoiTaps& taps,
                                 int stride) {
    return (KoiPick(values, taps.at) * KoiFloor(taps.w00) +
            KoiPick(values + 1, taps.at) * KoiFloor(taps.w10) +
            KoiPick(values + stride, taps.at) * KoiFloor(taps.w01) +
            KoiPick(values + stride + 1, taps.at) * KoiFloor(taps.w11)) *
           (1 / 256.0f);
}

SURF_INLINE void KoiTraceRays(KoiNet& net, int from, int to) {
    for (int j = from; j < to; j++) {
        const float y = (j + 0.5f) * 0.5f - net.pad;
        std::array<float, KoiNet::kWaves> xc, xs, yc, ys;
        for (int w = 0; w < KoiNet::kWaves; w++) {
            const float angle = net.perCellY[w] * y + net.phases[w];
            const float c = std::cos(angle) * net.strengths[w] * 2;
            const float s = std::sin(angle) * net.strengths[w] * 2;
            xc[w] = net.reachX[w] * c;
            xs[w] = -net.reachX[w] * s;
            yc[w] = net.reachY[w] * c;
            ys[w] = -net.reachY[w] * s;
        }
        // Rays that leave are counted in the outermost samples.
        const Float8 right = static_cast<float>(net.across - 1);
        const Float8 bottom = static_cast<float>(net.down - 1);
        const Float8 startY = 2 * y + KoiNet::kEdge;
        const float* wave = net.waves.data();
        UINT16* counts = net.counts.data();
        for (int i = 0; i < net.rayColumns; i += 8) {
            Float8 px = i + KoiRamp() + (0.5f - 2 * net.pad + KoiNet::kEdge);
            Float8 py = startY;
            for (int w = 0; w < KoiNet::kWaves; w++, wave += 16) {
                const Float8 c = SurfLoad(wave);
                const Float8 s = SurfLoad(wave + 8);
                px += c * xc[w];
                px += s * xs[w];
                py += c * yc[w];
                py += s * ys[w];
            }
            px = SurfMin(SurfMax(px, 0.0f), right);
            py = SurfMin(SurfMax(py, 0.0f), bottom);
            const Int8 index =
                __builtin_convertvector(py, Int8) * net.across +
                __builtin_convertvector(px, Int8);
            int at[8];
            __builtin_memcpy(at, &index, sizeof(at));
            for (int k = 0; k < 8; k++) {
                counts[at[k]]++;
            }
        }
    }
}

// Turns the counted rays into light: a soft blur, a curve that leaves only the
// bright lines, and the places where the light is strong.
SURF_INLINE void KoiFinishNet(KoiNet& net) {
    constexpr int kEdgeCells = KoiNet::kEdge / 2;
    const int width = net.columns + 2;
    float* sums = net.sums.data();
    // Row j of the result needs the rows j - 2 to j + 2 of the cells.
    for (int j = -3; j < net.rows + 3; j++) {
        const UINT16* a =
            &net.counts[static_cast<size_t>(j + kEdgeCells) * 2 * net.across];
        const UINT16* b = a + net.across;
        // Cells from -3 on.
        float* cells = sums + 6 * static_cast<size_t>(net.stride);
        const int count = net.columns + 6;
        for (int i = 0; i < count; i++) {
            const int k = (i + kEdgeCells - 3) * 2;
            cells[i] = static_cast<float>(a[k] + a[k + 1] + b[k] + b[k + 1]);
        }
        float* line = sums + static_cast<size_t>((j + 3) % 5) * net.stride;
        for (int i = 0; i < width; i++) {
            line[i] = cells[i] + cells[i + 4] +
                      4 * (cells[i + 1] + cells[i + 3]) + 6 * cells[i + 2];
        }
        const int row = j - 2;
        if (row < -1) {
            continue;
        }
        const float* lines[5];
        for (int k = 0; k < 5; k++) {
            lines[k] =
                sums + static_cast<size_t>((row - 2 + k + 3) % 5) * net.stride;
        }
        const float down =
            std::clamp((row + 0.5f) / 6, 0.0f, net.patchRows - 1.001f);
        const int patchRow = static_cast<int>(down);
        const float* patch =
            &net.patches[static_cast<size_t>(patchRow) * net.patchColumns];
        float* out =
            &net.cells[2][static_cast<size_t>(row + 1) * net.stride];
        const Float8 part = down - patchRow;
        for (int i = 0; i < width; i += 8, patch++) {
            const Float8 sum =
                SurfLoad(lines[0] + i) + SurfLoad(lines[4] + i) +
                4.0f * (SurfLoad(lines[1] + i) + SurfLoad(lines[3] + i)) +
                6.0f * SurfLoad(lines[2] + i);
            const Float8 rays = sum * (1 / 1024.0f);
            const float left = patch[0], right = patch[1];
            const float leftUnder = patch[net.patchColumns];
            const float rightUnder = patch[net.patchColumns + 1];
            const Float8 ramp = KoiRamp() * 0.125f;
            const Float8 above = left + (right - left) * ramp;
            const Float8 under = leftUnder + (rightUnder - leftUnder) * ramp;
            const Float8 light = SurfMin(SurfMax(rays - 0.55f, 0.0f), 4.0f) /
                                 (1.0f + 0.30f * rays);
            KoiStore(out + i, light * (above + (under - above) * part));
        }
    }
}

// From cells to pixels, for one row. low starts one cell further left.
SURF_INLINE void KoiStretch(const float* low,
                            int cell,
                            int from,
                            int to,
                            float* out) {
    if (cell == 2) {
        for (int x = from & ~15; x < to; x += 16) {
            const float* at = low + x / 2;
            const Float8 before = SurfLoad(at);
            const Float8 here = SurfLoad(at + 1);
            const Float8 next = SurfLoad(at + 2);
            const Float8 even = 0.25f * before + 0.75f * here;
            const Float8 odd = 0.75f * here + 0.25f * next;
            KoiStore(out + x, __builtin_shufflevector(even, odd, 0, 8, 1, 9, 2,
                                                      10, 3, 11));
            KoiStore(out + x + 8,
                     __builtin_shufflevector(even, odd, 4, 12, 5, 13, 6, 14, 7,
                                             15));
        }
        return;
    }
    const float perCell = 1.0f / cell;
    for (int x = from; x < to; x++) {
        const float at = (x + 0.5f) * perCell + 0.5f;
        const int i = static_cast<int>(at);
        out[x] = low[i] + (low[i + 1] - low[i]) * (at - i);
    }
}

SURF_INLINE KoiFloat4 KoiBendAt(const KoiPose& pose, float along) {
    float at = (along - pose.first) * pose.perStep;
    at = at < 0 ? 0 : at > KoiPose::kBends - 0.01f ? KoiPose::kBends - 0.01f : at;
    const int i = static_cast<int>(at);
    KoiFloat4 a, b;
    __builtin_memcpy(&a, &pose.bends[0].offset + i * 4, sizeof(a));
    __builtin_memcpy(&b, &pose.bends[0].offset + i * 4 + 4, sizeof(b));
    return a + (b - a) * (at - i);
}

// Places on the straight fish for eight pixels in a row.
struct KoiPlaces {
    Float8 along;
    Float8 across;
    Float8 perHalf;
};

// The spine is read at every eighth pixel, it is smooth enough for that.
SURF_INLINE KoiPlaces KoiFind(const KoiPose& pose,
                              KoiFloat4 left,
                              KoiFloat4 right,
                              Float8 across) {
    const Float8 ramp = KoiRamp() * 0.125f;
    const KoiFloat4 more = right - left;
    const Float8 offset = left[0] + more[0] * ramp;
    const Float8 slope = left[1] + more[1] * ramp;
    const Float8 flat = 1.0f / (1.0f + slope * slope);
    KoiPlaces places;
    places.across = (across - offset) * pose.perLength *
                    __builtin_elementwise_sqrt(flat);
    places.along =
        left[2] + more[2] * ramp + places.across * slope * flat;
    places.perHalf = left[3] + more[3] * ramp;
    return places;
}

SURF_INLINE void KoiPaintFish(const KoiScene& scene,
                              const KoiFish& fish,
                              int y,
                              KoiRow& row) {
    const KoiPose& pose = fish.pose;
    const KoiBody& body = *fish.body;
    const int from = std::max(static_cast<int>(pose.left), 0) & ~7;
    const int to = std::min(static_cast<int>(pose.right) + 1, scene.width);
    const float down = y + 0.5f - pose.y;
    const float depth = fish.depth * (1 - .9f * fish.lift);
    const float water = .10f + .42f * depth;
    const float clear = (1 - water) / (65280 * kKoiRange);
    const float base = .82f + .12f * fish.lift;
    // Light from the upper left.
    const float side = .22f * (pose.dy * .55f - pose.dx * .83f);
    const float rest = 1.02f - .34f * fish.burst;
    float finCos[2], finSin[2];
    for (int k = 0; k < 2; k++) {
        const float turn =
            rest + .20f * std::sin(fish.finPhase + fish.finShift +
                                   (k ? .7f : -.7f));
        finCos[k] = std::cos(turn);
        finSin[k] = std::sin(turn);
    }
    const Float8 lastX = body.width - 1.01f;
    const Float8 lastY = body.height - 1.01f;
    const Float8 lastFinX = body.finWidth - 1.01f;
    const Float8 lastFinY = body.finHeight - 1.01f;

    const float start = from + 0.5f - pose.x;
    float along = start * pose.dx + down * pose.dy;
    KoiFloat4 left = KoiBendAt(pose, along);
    for (int x = from; x < to; x += 8) {
        along += 8 * pose.dx;
        const KoiFloat4 right = KoiBendAt(pose, along);
        const Float8 across =
            down * pose.dx - (x + 0.5f - pose.x + KoiRamp()) * pose.dy;
        const KoiPlaces at = KoiFind(pose, left, right, across);
        left = right;
        const Float8 aside = SurfMax(at.across, -at.across);
        if (!SurfAny((aside < .285f) & (at.along > -.02f) & (at.along < 1.29f))) {
            continue;
        }
        const Float8 tx = SurfMin(
            SurfMax((at.along - kKoiFrom) * body.scale - 0.5f, 0.0f), lastX);
        const Float8 ty = SurfMin(
            SurfMax((at.across + kKoiAcross) * body.scale - 0.5f, 0.0f), lastY);
        const KoiTexel texel = KoiFetch(
            body.skin.data(), KoiTap(tx, ty, body.width), body.width);
        Float8 b = KoiLow(texel.rb) * clear;
        Float8 g = KoiLow(texel.ag) * clear;
        Float8 r = KoiHigh(texel.rb) * clear;
        Float8 a = KoiHigh(texel.ag) * (1 / 65280.0f);

        // The breast fins row slowly and spread while the fish glides.
        const Int8 fins = (at.along > .13f) & (at.along < .46f) & (aside < .30f);
        if (SurfAny(fins)) {
            const Int8 lower = at.across > 0.0f;
            const Float8 c = lower ? Float8(finCos[1]) : Float8(finCos[0]);
            const Float8 s = lower ? Float8(finSin[1]) : Float8(finSin[0]);
            const Float8 dx = at.along - .195f;
            const Float8 dy = aside - .070f;
            const Float8 fx = (dx * c + dy * s) * body.scale - 0.5f;
            const Float8 fy =
                (dx * s - dy * c + body.finAcross) * body.scale - 0.5f;
            const Float8 fin =
                KoiFetchByte(body.fin.data(),
                             KoiTap(SurfMin(SurfMax(fx, 0.0f), lastFinX),
                                    SurfMin(SurfMax(fy, 0.0f), lastFinY),
                                    body.finWidth),
                             body.finWidth);
            const Float8 under = (fins ? fin : Float8(0.0f)) * (1.0f - a);
            const Float8 light = under * (.92f * (1 - water));
            b += light * body.finColour.b;
            g += light * body.finColour.g;
            r += light * body.finColour.r;
            a += under;
        }
        if (!SurfAny(a > 0.002f)) {
            continue;
        }

        const Float8 turned = SurfClamp8(at.across * at.perHalf * 0.5f + 0.5f);
        const Float8 light =
            (1.0f + side * (2.0f * turned - 1.0f)) *
            (base + .50f * SurfMin(SurfLoad(&row.light[x]), .9f));
        const Float8 dim = SurfLoad(&scene.calmFish[x]) * .97f;
        const Float8 tint = a * water;
        const Float8 keep = 1.0f - a * .97f;
        const Float8 toB = SurfLoad(&row.b[x]) * keep;
        const Float8 toG = SurfLoad(&row.g[x]) * keep;
        const Float8 toR = SurfLoad(&row.r[x]) * keep;
        const Float8 toA = SurfLoad(&row.a[x]) * keep;
        KoiStore(&row.b[x], toB + (b * light * 1.02f + tint * .150f) * dim);
        KoiStore(&row.g[x], toG + (g * light + tint * .115f) * dim);
        KoiStore(&row.r[x], toR + (r * light * .90f + tint * .030f) * dim);
        KoiStore(&row.a[x], toA + a * .97f);
    }
}

SURF_INLINE void KoiPaintFloat(const KoiScene& scene,
                               const KoiFloat& thing,
                               int y,
                               KoiRow& row) {
    const float reach = (KoiFloat::kReach + 4) * scene.unit;
    const float down = y + 0.5f - thing.py;
    const int from = std::max(static_cast<int>(thing.px - reach), 0) & ~7;
    const int to =
        std::min(static_cast<int>(thing.px + reach) + 1, scene.width);
    const float scale = thing.perUnit / scene.unit;
    const float middle = thing.size * 0.5f - 0.5f;
    const Float8 last = thing.size - 1.01f;
    for (int x = from; x < to; x += 8) {
        const Float8 across = x + 0.5f - thing.px + KoiRamp();
        const Float8 c = thing.cos * scale;
        const Float8 s = thing.sin * scale;
        // The shadow lies a little lower and further right.
        const Float8 sx = across - 2.2f * scene.unit;
        const float sy = down - 3.4f * scene.unit;
        const Float8 shade = KoiFetchByte(
            thing.shade.data(),
            KoiTap(SurfMin(SurfMax(sx * c + sy * s + middle, 0.0f), last),
                   SurfMin(SurfMax(sy * c - sx * s + middle, 0.0f), last),
                   thing.size),
            thing.size);
        const KoiTexel texel = KoiFetch(
            thing.skin.data(),
            KoiTap(SurfMin(SurfMax(across * c + down * s + middle, 0.0f), last),
                   SurfMin(SurfMax(down * c - across * s + middle, 0.0f), last),
                   thing.size),
            thing.size);
        const Float8 a = KoiHigh(texel.ag) * (1 / 65280.0f);
        if (!SurfAny((a > 0.0f) | (shade > 0.0f))) {
            continue;
        }
        const Float8 keep = 1.0f - a;
        const Float8 dark = (1.0f - .45f * shade) * keep;
        const float light = thing.light * (.80f / 65280);
        KoiStore(&row.b[x],
                 SurfLoad(&row.b[x]) * dark + KoiLow(texel.rb) * light);
        KoiStore(&row.g[x],
                 SurfLoad(&row.g[x]) * dark + KoiLow(texel.ag) * light);
        KoiStore(&row.r[x],
                 SurfLoad(&row.r[x]) * dark + KoiHigh(texel.rb) * light);
        KoiStore(&row.a[x], SurfLoad(&row.a[x]) * keep + a);
    }
}

// The shadow of a fish on the ground, in cells of the light net.
SURF_INLINE void KoiPaintShade(KoiScene& scene, const KoiFish& fish) {
    const KoiPose& pose = fish.pose;
    const KoiBody& body = *fish.body;
    const float cell = static_cast<float>(scene.cell);
    const float depth = fish.depth * (1 - .9f * fish.lift);
    // Deeper water below it, further away.
    const float x0 =
        pose.x + (5 + 5 * (1 - depth) + 5 * fish.lift) * scene.unit;
    const float y0 =
        pose.y + (8 + 6 * (1 - depth) + 7 * fish.lift) * scene.unit;
    // Cell 0 of the grid is the one left of the picture.
    const int from =
        std::max(static_cast<int>((pose.left + x0 - pose.x) / cell), 0) & ~7;
    const int to =
        std::min(static_cast<int>((pose.right + x0 - pose.x) / cell) + 2,
                 scene.net.columns + 2);
    const int top =
        std::max(static_cast<int>((pose.top + y0 - pose.y) / cell), 0);
    const int bottom =
        std::min(static_cast<int>((pose.bottom + y0 - pose.y) / cell) + 2,
                 scene.net.rows + 2);
    if (from >= to || top >= bottom) {
        return;
    }
    const float perUnit = body.scale / KoiPainter::kShade;
    const Float8 lastX = body.shadeWidth - 1.01f;
    const Float8 lastY = body.shadeHeight - 1.01f;
    for (int j = top; j < bottom; j++) {
        const float down = (j - 0.5f) * cell - y0;
        float along = ((from - 0.5f) * cell - x0) * pose.dx + down * pose.dy;
        KoiFloat4 left = KoiBendAt(pose, along);
        float* line =
            &scene.shade[static_cast<size_t>(j) * scene.net.stride];
        for (int i = from; i < to; i += 8) {
            along += 8 * cell * pose.dx;
            const KoiFloat4 right = KoiBendAt(pose, along);
            const Float8 across =
                down * pose.dx -
                ((i - 0.5f + KoiRamp()) * cell - x0) * pose.dy;
            const KoiPlaces at = KoiFind(pose, left, right, across);
            left = right;
            const Float8 aside = SurfMax(at.across, -at.across);
            if (!SurfAny(aside < .29f)) {
                continue;
            }
            const Float8 tx =
                SurfMin(SurfMax((at.along - kKoiFrom) * perUnit - 0.5f, 0.0f),
                        lastX);
            const Float8 ty =
                SurfMin(SurfMax((at.across + kKoiAcross) * perUnit - 0.5f, 0.0f),
                        lastY);
            const Float8 shade =
                KoiFetchFloat(body.shade.data(), KoiTap(tx, ty, body.shadeWidth),
                              body.shadeWidth);
            KoiStore(line + i, SurfLoad(line + i) * (1.0f - .70f * shade));
        }
        KoiSpan& span = scene.shadeSpans[j];
        span.from = std::min(span.from, from);
        span.to = std::max(span.to, from + ((to - from + 7) & ~7));
    }
}

SURF_INLINE void KoiPaintRows(KoiScene& scene) {
    const KoiNet& net = scene.net;
    KoiRow& row = scene.row;
    const int stride = scene.stride;
    for (auto& fish : scene.fish) {
        KoiPaintShade(scene, *fish);
    }
    for (int y = 0; y < scene.height; y++) {
        // The light net.
        const float at = (y + 0.5f) / scene.cell + 0.5f;
        const int j = static_cast<int>(at);
        const float part = at - j;
        const float now = 1 - scene.netPart;
        const float weights[4] = {(1 - part) * now, part * now,
                                  (1 - part) * scene.netPart,
                                  part * scene.netPart};
        const float* a = &net.cells[0][static_cast<size_t>(j) * net.stride];
        const float* b = &net.cells[1][static_cast<size_t>(j) * net.stride];
        for (int i = 0; i < net.columns + 2; i += 8) {
            KoiStore(&row.low[i], SurfLoad(a + i) * weights[0] +
                                      SurfLoad(a + net.stride + i) * weights[1] +
                                      SurfLoad(b + i) * weights[2] +
                                      SurfLoad(b + net.stride + i) * weights[3]);
        }
        KoiStretch(row.low.data(), scene.cell, 0, scene.width,
                   row.light.data());

        // The shadows.
        const KoiSpan& above = scene.shadeSpans[j];
        const KoiSpan& under = scene.shadeSpans[j + 1];
        const int first = std::min(above.from, under.from);
        const int last = std::max(above.to, under.to);
        int shadeFrom = 0;
        int shadeTo = 0;
        if (first < last) {
            const float* s =
                &scene.shade[static_cast<size_t>(j) * net.stride];
            for (int i = std::max(first - 20, 0) & ~7; i < last + 4; i += 8) {
                KoiStore(&row.low[i],
                         SurfLoad(s + i) * (1 - part) +
                             SurfLoad(s + net.stride + i) * part);
            }
            // A little wider, where the shade is 1.
            shadeFrom = std::max((first - 2) * scene.cell, 0) & ~15;
            shadeTo = std::min((last + 1) * scene.cell, scene.width);
            KoiStretch(row.low.data(), scene.cell, shadeFrom, shadeTo,
                       row.shade.data());
            for (int x = shadeTo; x < ((shadeTo + 7) & ~7); x++) {
                row.shade[x] = row.shade[shadeTo - 1];
            }
        }

        // The water.
        const float v = (y + 0.5f) / scene.height;
        const float edge = (1 - .22f * SurfStep(.35f, 0, v) -
                            .12f * SurfStep(.75f, 1, v)) *
                           .92f;
        const UINT8* depth =
            &scene.depth[static_cast<size_t>(y) * stride];
        const UINT8* grain =
            &scene.grain[static_cast<size_t>(y) * stride];
        for (int x = 0; x < scene.width; x += 8) {
            const Float8 k = KoiLoadBytes(depth + x) * (1 / 255.0f);
            const Float8 f =
                (KoiLoadBytes(grain + x) * (.5f / 255) + .75f) * edge;
            const Float8 light =
                SurfLoad(&row.light[x]) * SurfLoad(&scene.calmLight[x]);
            KoiStore(&row.light[x], light);
            Float8 cb = (.125f + .070f * k) * f + light * .225f;
            Float8 cg = (.078f + .070f * k) * f + light * .205f;
            Float8 cr = (.020f + .018f * k) * f + light * .085f;
            if (x >= shadeFrom && x < shadeTo) {
                const Float8 shade = SurfLoad(&row.shade[x]);
                cb *= shade;
                cg *= shade;
                cr *= shade;
            }
            KoiStore(&row.b[x], cb);
            KoiStore(&row.g[x], cg);
            KoiStore(&row.r[x], cr);
            KoiStore(&row.a[x], Float8(.80f));
        }

        for (const auto& fish : scene.fish) {
            if (y + 1 > fish->pose.top && y < fish->pose.bottom &&
                fish->pose.right > 0 && fish->pose.left < scene.width) {
                KoiPaintFish(scene, *fish, y, row);
            }
        }
        const float reach = (KoiFloat::kReach + 4) * scene.unit;
        for (const auto& thing : scene.floats) {
            if (std::abs(y + 0.5f - thing.py) < reach &&
                thing.px > -reach && thing.px < scene.width + reach) {
                KoiPaintFloat(scene, thing, y, row);
            }
        }

        // The water is dark, so without some noise its shades show as steps.
        const float* dither =
            &scene.dither[static_cast<size_t>(y % kKoiDither) * kKoiDither];
        UINT32* line = scene.pixels + static_cast<size_t>(y) * scene.width;
        for (int x = 0; x < scene.width; x += 8) {
            const Float8 noise = SurfLoad(dither + x % kKoiDither);
            const Int8 ca =
                __builtin_convertvector(SurfLoad(&row.a[x]) * 255 + 0.5f, Int8);
            const Int8 cb = __builtin_convertvector(
                SurfLoad(&row.b[x]) * 255 + noise, Int8);
            const Int8 cg = __builtin_convertvector(
                SurfLoad(&row.g[x]) * 255 + noise, Int8);
            const Int8 cr = __builtin_convertvector(
                SurfLoad(&row.r[x]) * 255 + noise, Int8);
            const Int8 out = (cb < ca ? cb : ca) | (cg < ca ? cg : ca) << 8 |
                             (cr < ca ? cr : ca) << 16 | ca << 24;
            __builtin_memcpy(line + x, &out,
                             std::min(scene.width - x, 8) * sizeof(UINT32));
        }
    }
}

SURF_INLINE Int8 KoiPack(Float8 b, Float8 g, Float8 r, Float8 a) {
    const Int8 ca = __builtin_convertvector(a + 0.5f, Int8);
    const Int8 cb = __builtin_convertvector(b + 0.5f, Int8);
    const Int8 cg = __builtin_convertvector(g + 0.5f, Int8);
    const Int8 cr = __builtin_convertvector(r + 0.5f, Int8);
    return (cb < ca ? cb : ca) | (cg < ca ? cg : ca) << 8 |
           (cr < ca ? cr : ca) << 16 | ca << 24;
}

// Bends the finished picture and puts light on it. Rows below the taskbar get
// a faint trace only. radius in units, rows is the end of what is painted.
SURF_INLINE void KoiPaintRipples(KoiScene& scene, float radius, int rows) {
    const KoiRipples& ripples = scene.ripples;
    const float unit = scene.unit;
    const float px = ripples.x * unit;
    const float py = ripples.y * unit;
    const int from = std::max(static_cast<int>(px - radius * unit), 0) & ~7;
    const int to =
        std::min(static_cast<int>(px + radius * unit) + 1, scene.width);
    if (from >= to) {
        return;
    }
    // A copy with some pixels around it to read from.
    const int margin = static_cast<int>(5 * unit) + 2;
    const int copyFrom = std::max(from - margin, 0);
    const int copyTo = std::min(((to + 7) & ~7) + margin, scene.width);
    const int stride = copyTo - copyFrom;
    const int bar = std::min(rows, scene.height);
    for (int y = 0; y < scene.height; y++) {
        __builtin_memcpy(
            &scene.copy[static_cast<size_t>(y) * stride],
            scene.pixels + static_cast<size_t>(y) * scene.width + copyFrom,
            stride * sizeof(UINT32));
    }
    const float bend =
        (1.2f + 3.4f * SurfStep(.3f, 1.8f, ripples.age)) * unit;
    const Float8 lastX = std::max(stride - 1.01f, 0.0f);
    const Float8 lastY = std::max(scene.height - 1.01f, 0.0f);
    const Float8 lastSlope = ripples.slopes.size() - 1.01f;
    const float perStep = KoiRipples::kPerUnit / unit;
    for (int y = 0; y < rows; y++) {
        const float down = y + 0.5f - py;
        const float fade =
            y < bar ? 1
                    : SurfStep(scene.spill, scene.spill * .35f,
                               (y + 0.5f - bar) / unit);
        UINT32* line = scene.pixels + static_cast<size_t>(y) * scene.width;
        for (int x = from; x < to; x += 8) {
            const Float8 across = x + 0.5f - px + KoiRamp();
            const Float8 distance = __builtin_elementwise_sqrt(
                across * across + down * down + 1e-4f);
            const Float8 step = SurfMin(distance * perStep, lastSlope);
            const Int8 index = __builtin_convertvector(step, Int8);
            const Float8 lower = KoiPick(ripples.slopes.data(), index);
            const Float8 upper = KoiPick(ripples.slopes.data() + 1, index);
            const Float8 slope =
                lower + (upper - lower) * (step - KoiFloor(index));
            if (!SurfAny((slope > .001f) | (slope < -.001f))) {
                continue;
            }
            const Float8 gx = slope * across / distance;
            const Float8 gy = slope * down / distance;
            const Float8 lit = -(gx * .50f + gy * .85f);
            const Float8 low = SurfMax(-lit, 0.0f);
            // Nearly low to the power of 1.2 and high to the power of 1.4.
            const Float8 dark =
                low *
                (.2f + .8f * __builtin_elementwise_sqrt(
                                 __builtin_elementwise_sqrt(low)));
            Int8 out;
            if (y < bar) {
                const Float8 high = SurfMax(lit, 0.0f);
                const Float8 root = __builtin_elementwise_sqrt(high);
                const Float8 bright =
                    high *
                    (.4f * __builtin_elementwise_sqrt(root) + .6f * root);
                const Float8 tx = SurfMin(
                    SurfMax(x - copyFrom + KoiRamp() + gx * bend, 0.0f), lastX);
                const Float8 ty =
                    SurfMin(SurfMax(y + gy * bend, 0.0f), lastY);
                const KoiTexel texel = KoiFetch(
                    scene.copy.data(), KoiTap(tx, ty, stride), stride);
                const Float8 shine =
                    SurfMin(SurfMax(bright * .62f, 0.0f), .6f);
                const Float8 keep = (1.0f - shine) * (1 / 256.0f);
                const Float8 shade = keep * (1.0f - .42f * dark);
                const Float8 glow = shine * 255;
                out = KoiPack(KoiLow(texel.rb) * shade + glow * .90f,
                              KoiLow(texel.ag) * shade + glow * .82f,
                              KoiHigh(texel.rb) * shade + glow * .62f,
                              KoiHigh(texel.ag) * keep + glow);
            } else {
                const Float8 size = SurfMax(slope, -slope);
                const Float8 alpha =
                    SurfMin(size * .10f + dark * .34f, .5f) * fade * 255;
                out = KoiPack(alpha * .36f, alpha * .27f, alpha * .10f, alpha);
            }
            __builtin_memcpy(line + x, &out,
                             std::min(scene.width - x, 8) * sizeof(UINT32));
        }
    }
}

enum class KoiTask { kRays, kNet, kRows, kRipples };

SURF_INLINE void KoiWork(KoiScene& scene,
                         KoiTask task,
                         int from,
                         int to,
                         float size) {
    switch (task) {
        case KoiTask::kRays:
            KoiTraceRays(scene.net, from, to);
            break;
        case KoiTask::kNet:
            KoiFinishNet(scene.net);
            break;
        case KoiTask::kRows:
            KoiPaintRows(scene);
            break;
        case KoiTask::kRipples:
            KoiPaintRipples(scene, size, to);
            break;
    }
}

SURF_FAST void KoiWorkFast(KoiScene& scene,
                                                     KoiTask task,
                                                     int from,
                                                     int to,
                                                     float size) {
    KoiWork(scene, task, from, to, size);
}

void KoiWorkAnywhere(KoiScene& scene,
                     KoiTask task,
                     int from,
                     int to,
                     float size) {
    KoiWork(scene, task, from, to, size);
}

class KoiPond : public Skin {
public:
    KoiPond(const SkinView& view, UINT32 seed)
        : random_(seed),
          seed_(seed),
          pace_(std::clamp(view.pace, 0.25f, 4.0f)),
          painter_(shape_) {
        KoiScene& s = scene_;
        s.width = view.width;
        s.height = view.height;
        s.stride = (view.width + 15) & ~7;
        s.unit = view.height / kKoiBar;
        span_ = s.width / s.unit;
        // Two texels per pixel; less on very high taskbars to save memory.
        texels_ = std::clamp(2.6f / s.unit, 1.0f, 2.0f);
        // Fewer fish and petals where it is quiet, but not by as much as things
        // happen less often: an empty pond is dull.
        const float many = std::sqrt(pace_);
        crowdScale_ = std::clamp(span_ / 2560, 0.25f, 8.0f) * many;
        PrepareWater();
        PrepareNet();
        for (auto* row : {&s.row.b, &s.row.g, &s.row.r, &s.row.a, &s.row.light,
                          &s.row.shade, &s.row.low}) {
            row->assign(static_cast<size_t>(s.stride) + 32, 0);
        }
        s.shade.assign(static_cast<size_t>(s.net.stride) * (s.net.rows + 2), 1);
        s.shadeSpans.resize(s.net.rows + 2);
        const int widest = static_cast<int>(2 * (kRippleReach + 8) * s.unit) + 32;
        s.copy.resize(static_cast<size_t>(std::min(widest, s.width + 16)) *
                      s.height);
        s.ripples.slopes.resize(
            static_cast<size_t>(kRippleReach * KoiRipples::kPerUnit) + 8);
        calm_.assign(s.width, 0);
        for (int x = 0; x < s.width; x++) {
            calm_[x] = CalmOf(view, x);
        }
        s.calmLight.assign(s.stride, 1);
        s.calmFish.assign(s.stride, 1);
        ApplyCalm();
        const int floats =
            std::min(static_cast<int>(span_ / 140 * many) + 1, 120);
        for (int i = 0; i < floats; i++) {
            s.floats.emplace_back();
            PlaceFloat(s.floats.back(), view, true);
        }
        nextTouch_ = random_(9, 25) / pace_;
        crowd_ = PickCrowd(3);
        crowdLeft_ = random_(20, 50) / pace_;
        // The pond has some fish from the start.
        for (int i = 0; i < std::max(crowd_, 1); i++) {
            BeginBody();
            painter_.Work(kKoiGone);
            ready_.push_back(painter_.Take());
            Enter(view, true);
        }
    }

    void Draw(double time, const SkinView& view, SurfFrame& frame) override {
        KoiScene& s = scene_;
        const int below = std::max(view.below, 0);
        const size_t size = static_cast<size_t>(s.width) * (s.height + below);
        if (frame.pixels.size() != size) {
            frame.pixels.assign(size, 0);
        }
        // Small steps, so that a slow frame moves nothing by a jump.
        double passed = std::clamp(time - last_, 0.0, 6.0);
        last_ = std::max(time, last_);
        const int steps = static_cast<int>(passed / 0.05) + 1;
        for (int i = 0; i < steps && passed > 0; i++) {
            Live(static_cast<float>(passed / steps), view);
        }

        AdvanceNet(static_cast<float>(passed));
        for (auto& fish : s.fish) {
            Pose(*fish);
        }
        SortFish();
        for (auto& thing : s.floats) {
            PoseFloat(thing);
        }
        if (calmChanged_) {
            ApplyCalm();
        }
        std::fill(s.shade.begin(), s.shade.end(), 1.0f);
        std::fill(s.shadeSpans.begin(), s.shadeSpans.end(),
                  KoiSpan{s.net.stride, 0});
        s.pixels = frame.pixels.data();
        Run(KoiTask::kRows);
        frame.rows = s.height;
        if (s.ripples.Active()) {
            DrawRipples(below, frame);
        }
    }

private:
    static constexpr float kRippleReach = 230;

    void Run(KoiTask task, int from = 0, int to = 0, float size = 0) {
        static const bool fast = SurfHasFast();
        (fast ? KoiWorkFast : KoiWorkAnywhere)(scene_, task, from, to, size);
    }

    UINT32 NewSeed() {
        const UINT32 high = static_cast<UINT32>(random_() * 65536);
        return high << 16 | static_cast<UINT32>(random_() * 65536);
    }

    static float CalmOf(const SkinView& view, int x) {
        return x < static_cast<int>(view.calm.size()) ? SurfClamp(view.calm[x])
                                                      : 0;
    }

    // --- The pond itself ---

    void PrepareWater() {
        KoiScene& s = scene_;
        const size_t size = static_cast<size_t>(s.stride) * s.height;
        s.depth.resize(size);
        s.grain.resize(size);
        auto noise = [&](float cell, int rows, UINT32 seed) {
            return SurfNoise(static_cast<int>(span_ / cell) + 2, rows,
                             seed_ * 31 + seed);
        };
        const SurfNoise wide = noise(150.6f, 2, 5);
        const SurfNoise fine = noise(55.7f, 3, 6);
        const SurfNoise ground = noise(11.1f, 7, 7);
        const SurfNoise grain = noise(5.45f, 13, 8);
        for (int y = 0; y < s.height; y++) {
            const float v = (y + 0.5f) / s.height;
            for (int x = 0; x < s.stride; x++) {
                const float u = (x + 0.5f) / s.unit;
                const float k = SurfStep(
                    .25f, .75f,
                    wide.At(u / 150.6f, v * 2) * .6f +
                        fine.At(u / 55.7f, v * 3) * .4f);
                const float light =
                    1 + .34f *
                            (ground.At(u / 11.1f, v * 7) * .6f +
                             grain.At(u / 5.45f, v * 13) * .4f - .5f) *
                            (.4f + k);
                const size_t i = static_cast<size_t>(y) * s.stride + x;
                s.depth[i] = static_cast<UINT8>(k * 255 + 0.5f);
                s.grain[i] = static_cast<UINT8>(
                    SurfClamp((light - .75f) * 2) * 255 + 0.5f);
            }
        }
        SurfRandom random(77);
        s.dither.resize(kKoiDither * kKoiDither);
        for (auto& value : s.dither) {
            value = random(0.02f, 0.98f);
        }
    }

    void PrepareNet() {
        KoiScene& s = scene_;
        KoiNet& net = s.net;
        s.cell = std::max(static_cast<int>(std::lround(2 * s.unit)), 1);
        net.unitsPerCell = s.cell / s.unit;
        net.columns = (s.width + s.cell - 1) / s.cell;
        net.rows = (s.height + s.cell - 1) / s.cell;
        net.stride = ((net.columns + 13) & ~7) + 16;
        net.across = net.columns * 2 + 2 * KoiNet::kEdge;
        net.down = net.rows * 2 + 2 * KoiNet::kEdge;
        net.pad = std::max(static_cast<int>(24 / net.unitsPerCell + .5f), 5);
        net.rayColumns = (2 * (net.columns + 2 * net.pad) + 7) & ~7;
        net.rayRows = 2 * (net.rows + 2 * net.pad);
        net.counts.assign(static_cast<size_t>(net.across) * net.down, 0);
        net.sums.assign(static_cast<size_t>(net.stride) * 7, 0);
        for (auto& cells : net.cells) {
            cells.assign(static_cast<size_t>(net.stride) * (net.rows + 2), 0);
        }
        net.patchColumns = net.stride / 8 + 2;
        net.patchRows = net.rows / 6 + 3;
        net.patches.assign(
            static_cast<size_t>(net.patchColumns) * net.patchRows, 0);
        net.waves.resize(static_cast<size_t>(net.rayColumns) * 2 *
                         KoiNet::kWaves);

        static constexpr float kWaves[KoiNet::kWaves][3] = {
            {148, 1, 1},     {116, -1, .95f}, {94, 1, .9f},
            {78, -1, .8f},   {62, 2, .60f},   {54, -1, .48f}};
        const float start = random_(0, kKoiTau);
        for (int w = 0; w < KoiNet::kWaves; w++) {
            const auto [length, rate, height] = kWaves[w];
            const float turn = w * 2.399f + start;
            const float perCell = kKoiTau / length * net.unitsPerCell;
            const float reach = height * 6.6f * length / 74 / net.unitsPerCell;
            net.perCellY[w] = perCell * std::sin(turn);
            net.reachX[w] = reach * std::cos(turn);
            net.reachY[w] = reach * std::sin(turn);
            // No two waves keep the same time, so the net never returns.
            net.rates[w] = kKoiTau / 13.0 * rate * random_(.84f, 1.16f);
            net.starts[w] = random_(0, kKoiTau);
            for (int i = 0; i < net.rayColumns; i++) {
                const float angle = perCell * std::cos(turn) *
                                    ((i + 0.5f) * 0.5f - net.pad);
                float* at = &net.waves[static_cast<size_t>(i / 8) * 16 *
                                           KoiNet::kWaves +
                                       static_cast<size_t>(w) * 16 + i % 8];
                at[0] = std::cos(angle);
                at[8] = std::sin(angle);
            }
        }
        for (int k = 0; k < 4; k++) {
            patchLayers_.push_back(NewPatchLayer());
        }
        BeginNet(0);
        FinishNet();
        std::swap(net.cells[0], net.cells[2]);
        BeginNet(1);
        FinishNet();
        std::swap(net.cells[1], net.cells[2]);
        net.key = 0;
        BeginNet(2);
    }

    void BeginNet(long long key) {
        KoiNet& net = scene_.net;
        const double time = key * KoiNet::kEvery;
        for (int w = 0; w < KoiNet::kWaves; w++) {
            net.phases[w] = static_cast<float>(
                std::fmod(net.starts[w] + net.rates[w] * time, kKoiTau));
            net.strengths[w] =
                1 + .13f * static_cast<float>(std::sin(std::fmod(
                               net.starts[w] * 3 + time / (17 + 7.3 * w),
                               static_cast<double>(kKoiTau))));
        }
        std::fill(net.counts.begin(), net.counts.end(), UINT16{0});
        net.traced = 0;
        netKey_ = key;
    }

    void FinishNet() {
        KoiNet& net = scene_.net;
        if (net.traced < net.rayRows) {
            Run(KoiTask::kRays, net.traced, net.rayRows);
            net.traced = net.rayRows;
        }
        PreparePatches(netKey_ * KoiNet::kEvery);
        Run(KoiTask::kNet);
        netKey_ = -1;
    }

    SurfNoise NewPatchLayer() { return SurfNoise(48, 4, NewSeed()); }

    // The places where the light is strong wander and change within a minute.
    void PreparePatches(double time) {
        KoiNet& net = scene_.net;
        float parts[2];
        for (int k = 0; k < 2; k++) {
            const double at = time / (k ? 71 : 43);
            const long long layer = static_cast<long long>(at);
            if (layer != patchTimes_[k]) {
                patchLayers_[k * 2] = layer == patchTimes_[k] + 1
                                          ? std::move(patchLayers_[k * 2 + 1])
                                          : NewPatchLayer();
                patchLayers_[k * 2 + 1] = NewPatchLayer();
                patchTimes_[k] = layer;
            }
            parts[k] = SurfStep(0, 1, static_cast<float>(at - layer));
        }
        const float wander = static_cast<float>(std::fmod(time * .5, 48 * 122.0));
        for (int j = 0; j < net.patchRows; j++) {
            const float y = j * 6 * net.unitsPerCell;
            for (int i = 0; i < net.patchColumns; i++) {
                const float x = (i * 8 - .5f) * net.unitsPerCell;
                auto value = [&](int k, float x, float y) {
                    return KoiMix(patchLayers_[k * 2].At(x, y),
                                  patchLayers_[k * 2 + 1].At(x, y), parts[k]);
                };
                const float noise =
                    value(0, (x + wander) / 122, y / 30) * .65f +
                    value(1, x / 284, .5f) * .35f;
                net.patches[static_cast<size_t>(j) * net.patchColumns + i] =
                    .08f + .96f * SurfStep(.38f, .70f, noise);
            }
        }
    }

    // Keeps the two nets around the current time and traces the one after.
    void AdvanceNet(float step) {
        KoiNet& net = scene_.net;
        const double at = last_ / KoiNet::kEvery;
        const long long key = static_cast<long long>(at);
        if (key > net.key + 1) {
            BeginNet(key);
            FinishNet();
            std::swap(net.cells[1], net.cells[2]);
            net.key = key - 1;
            BeginNet(key + 1);
        }
        if (key == net.key + 1) {
            FinishNet();
            std::swap(net.cells[0], net.cells[1]);
            std::swap(net.cells[1], net.cells[2]);
            net.key = key;
            BeginNet(key + 2);
        }
        scene_.netPart = static_cast<float>(at - key);
        const double ahead = at - key + step / KoiNet::kEvery;
        const int goal = std::min(
            static_cast<int>(ahead * net.rayRows * 1.02) + 1, net.rayRows);
        if (goal > net.traced) {
            Run(KoiTask::kRays, net.traced, goal);
            net.traced = goal;
        }
    }

    void EaseCalm(float step, const SkinView& view) {
        bool changed = false;
        const float part = 1 - std::exp(-step / 0.35f);
        for (int x = 0; x < scene_.width; x++) {
            const float away = CalmOf(view, x) - calm_[x];
            if (away > .002f || away < -.002f) {
                calm_[x] += away * part;
                changed = true;
            }
        }
        calmChanged_ |= changed;
    }

    void ApplyCalm() {
        for (int x = 0; x < scene_.width; x++) {
            const float keep = 1 - .55f * calm_[x];
            scene_.calmLight[x] = keep * keep;
            // Behind text a fish swims in the dark.
            scene_.calmFish[x] = std::pow(keep, .9f);
        }
        calmChanged_ = false;
    }

    // --- Fish ---

    void BeginBody() {
        std::unique_ptr<KoiBody> body;
        if (!spare_.empty()) {
            body = std::move(spare_.back());
            spare_.pop_back();
        } else {
            body = std::make_unique<KoiBody>();
        }
        // Rather one that is not here already.
        std::array<float, kKoiKinds> chances;
        chances.fill(1);
        chances[lastKind_] = 0;
        for (const auto& fish : scene_.fish) {
            chances[fish->body->kind] *= .3f;
        }
        for (const auto& other : ready_) {
            chances[other->kind] *= .2f;
        }
        float pick = 0;
        for (float chance : chances) {
            pick += chance;
        }
        pick *= random_();
        int kind = 0;
        while (kind < kKoiKinds - 1 &&
               (pick >= chances[kind] || chances[kind] == 0)) {
            pick -= chances[kind++];
        }
        lastKind_ = kind;
        // Mostly middle sizes. The gold and the white ones are smaller.
        float length = 88 + 52 * (random_() + random_()) * 0.5f;
        if (kind == kKoiGold || kind == kKoiTancho) {
            length -= 9;
        }
        painter_.Begin(std::move(body), static_cast<KoiKind>(kind), length,
                       texels_ * scene_.unit, texels_, NewSeed());
    }

    int PickCrowd(int least = 0) {
        const float pick = random_();
        const float fish = pick < .05f   ? 0
                           : pick < .12f ? 1
                           : pick < .28f ? 2
                           : pick < .53f ? 3
                           : pick < .80f ? 4
                           : pick < .96f ? 5
                                         : 6;
        return static_cast<int>(std::max<float>(fish, least) * crowdScale_ +
                                (fish > 0 ? random_() : 0));
    }

    // Free means no text, x in units.
    bool Free(const SkinView& view, float x, float margin) const {
        const float unit = scene_.unit;
        const float from = (x - margin) * unit;
        const float to = (x + margin) * unit;
        if (from < 0 || to >= scene_.width) {
            return false;
        }
        const int step = std::max(static_cast<int>(8 * unit), 1);
        for (int i = static_cast<int>(from); i <= to; i += step) {
            if (std::max(CalmOf(view, i), calm_[i]) > .05f) {
                return false;
            }
        }
        return true;
    }

    std::vector<KoiPoint> NewWay(float length) {
        const bool back = random_() < 0.5f;
        const float outside = 34 + .32f * length;
        std::vector<KoiPoint> way;
        float at = random_(-.24f, .84f) * span_;
        const float run = random_(700, 1900);
        float y = random_(20, 41);
        if (at < 0) {
            at = -outside;
            way.push_back({at, y});
        } else {
            const bool top = random_() < 0.5f;
            auto put = [&](float x, float y) {
                way.push_back({x, top ? y : kKoiBar - y});
            };
            put(at, -outside);
            at += random_(56, 86);
            put(at, -random_(4, 14));
        }
        const float end = way[0].x + run;
        const bool through = end > span_ - 90;
        const float stop = through ? span_ + outside : end;
        while (at + 230 < stop) {
            at += random_(88, 138);
            // Now and then a turn that shows only a part of the fish.
            y = random_() < .12f
                    ? random_(6, 54)
                    : std::clamp(y + random_(-15, 15), 19.0f, 42.0f);
            way.push_back({at, y});
        }
        if (through) {
            way.push_back({std::max(at + 60, stop), y});
        } else {
            const bool top = random_() < 0.5f;
            auto put = [&](float x, float y) {
                way.push_back({x, top ? y : kKoiBar - y});
            };
            at += random_(84, 116);
            put(at, random_(2, 14));
            at += random_(56, 86);
            put(at, -outside);
        }
        if (back) {
            for (auto& point : way) {
                point.x = span_ - point.x;
            }
        }
        return way;
    }

    // How long a fish on this way would lie over others, in half seconds.
    float Crowding(const KoiPath& path,
                   float length,
                   float speed,
                   float distance) const {
        float sum = 0;
        for (float t = 0; t < 28; t += .5f) {
            const float at = distance + speed * t - .5f * length;
            if (at > path.Length()) {
                break;
            }
            const auto a = path.At(at);
            if (a.y < -30 || a.y > 90 || a.x < -60 || a.x > span_ + 60) {
                continue;
            }
            for (const auto& other : scene_.fish) {
                const auto b =
                    other->path.At(other->distance + other->speed * t -
                                   .5f * other->body->length);
                const float both = length + other->body->length;
                if (std::abs(a.x - b.x) < .62f * both &&
                    std::abs(a.y - b.y) < .24f * both) {
                    sum += 1;
                }
            }
        }
        return sum;
    }

    bool Passes(const SkinView& view, const KoiPath& path, float from) const {
        for (float at = from; at < path.Length(); at += 20) {
            const auto place = path.At(at);
            if (place.y > 17 && place.y < 44 && Free(view, place.x, 45)) {
                return true;
            }
        }
        return false;
    }

    // The part of the way that is not hidden by text.
    float Shown(const SkinView& view, const KoiPath& path, float from) const {
        int all = 1;
        int free = 0;
        for (float at = from; at < path.Length(); at += 40) {
            const auto place = path.At(at);
            if (place.y > 0 && place.y < kKoiBar) {
                all++;
                free += Free(view, place.x, 0);
            }
        }
        return static_cast<float>(free) / all;
    }

    // Sends the next fish on its way. False when there is no room now.
    bool Enter(const SkinView& view, bool atOnce) {
        KoiBody& body = *ready_.front();
        const float speed = (106 - .10f * body.length) * random_(.80f, 1.14f);
        const bool needed = !atOnce && nextTouch_ < 6;
        KoiPath best;
        float bestScore = kKoiGone;
        float start = 0;
        for (int i = 0; i < 7; i++) {
            KoiPath path;
            path.Build(NewWay(body.length));
            float from = 0;
            if (atOnce) {
                from = path.Length() * random_(.12f, .75f);
            }
            float score = Crowding(path, body.length, speed, from);
            if (needed && !Passes(view, path, 3 * speed)) {
                score += 5;
            }
            score += 4 * (1 - Shown(view, path, from)) + random_(0, 1.4f);
            if (score < bestScore) {
                bestScore = score;
                best = std::move(path);
                start = from;
            }
        }
        if (bestScore > 9 && !atOnce && crowdedFor_ < 6) {
            return false;
        }
        crowdedFor_ = 0;
        AddFish(std::move(best), speed, start);
        // Sometimes a second one follows on nearly the same way.
        if (!atOnce && !ready_.empty() && random_() < .22f) {
            const KoiFish& first = *newest_;
            KoiPath path = first.path;
            const float shift = random_(5, 11) * (random_() < .5f ? -1 : 1);
            const float aside = random_(-12, 12);
            for (auto& place : path.places) {
                place.x += aside;
                place.y += shift;
            }
            const float gap = random_(16, 60);
            const float behind = 1.3f * first.body->length + gap;
            AddFish(std::move(path), speed * random_(.97f, 1.03f), -behind);
        }
        return true;
    }

    void AddFish(KoiPath path, float speed, float distance) {
        auto fish = std::make_unique<KoiFish>();
        KoiFish& f = *fish;
        f.body = std::move(ready_.front());
        ready_.erase(ready_.begin());
        f.path = std::move(path);
        f.direction =
            f.path.places.back().x > f.path.places.front().x ? 1 : -1;
        f.speed = speed;
        f.distance = distance;
        f.depth = random_(.28f, .50f);
        f.beat = (1.30f - .003f * f.body->length) * random_(.94f, 1.06f);
        f.phase = random_();
        f.burstPhase = random_(0, kKoiTau);
        f.burstTime = random_(3, 5);
        f.burst = f.push = Stroke(f.burstPhase);
        f.moodLeft = random_(3, 12);
        f.finPhase = random_(0, kKoiTau);
        f.finRate = kKoiTau / random_(1.9f, 2.8f);
        newest_ = &f;
        // It is outside of the picture, so it can go to any depth.
        auto& all = scene_.fish;
        const auto at = std::find_if(all.begin(), all.end(), [&](auto& other) {
            return other->depth < f.depth;
        });
        all.insert(at, std::move(fish));
    }

    static float Stroke(float phase) {
        return SurfStep(.15f, .85f, .5f + .5f * std::sin(phase));
    }

    void Swim(KoiFish& f, float step) {
        f.burstPhase += step * kKoiTau / f.burstTime;
        if (f.burstPhase > kKoiTau) {
            f.burstPhase -= kKoiTau;
            f.burstTime = random_(2.7f, 5.4f);
        }
        f.burst = Stroke(f.burstPhase);
        KoiEase(f.push, f.burst, step, .35f);
        const bool touching = std::abs(f.touch) < 5;
        f.moodLeft -= step;
        if (touching) {
            f.moodGoal = 1;
            f.moodLeft = std::max(f.moodLeft, 1.0f);
        } else if (f.moodLeft < 0) {
            // First it dawdles, then it catches up.
            if (f.moodGoal == 1) {
                f.moodGoal = random_(.42f, .70f);
                f.moodLeft = random_(1.6f, 3.6f);
            } else if (f.moodGoal < 1) {
                f.moodGoal = random_(1.15f, 1.45f);
                f.moodLeft = random_(.8f, 1.6f);
            } else {
                f.moodGoal = 1;
                f.moodLeft = random_(5, 15);
            }
        }
        KoiEase(f.mood, f.moodGoal, step, .7f);
        const float close =
            touching ? 1 - .62f * KoiBell(f.touch, .95f) : 1;
        f.distance += step * f.speed * (.84f + .34f * f.push) * f.mood *
                      f.pace * close;
        f.phase += step * f.beat * (.62f + .55f * f.burst) *
                   (.45f + .55f * f.mood);
        f.phase -= std::floor(f.phase);
        f.finPhase += step * f.finRate;
        if (f.finPhase > kKoiTau) {
            f.finPhase -= kKoiTau;
        }
        if (f.touch < kKoiGone) {
            f.touch -= step;
            if (f.touch < -5) {
                f.touch = kKoiGone;
            }
        }
        f.lift = f.touch > 0 ? SurfStep(2.2f, .2f, f.touch)
                             : SurfStep(-3.1f, -.5f, f.touch);
    }

    // Who comes too near to the one in front gets slower, and the one in front
    // a little faster.
    void KeepDistance(float step) {
        auto& all = scene_.fish;
        for (auto& fish : all) {
            float goal = 1;
            const auto head = fish->path.At(fish->distance);
            for (const auto& other : all) {
                if (other == fish || other->direction != fish->direction) {
                    continue;
                }
                const auto there = other->path.At(other->distance);
                if (std::abs(there.y - head.y) > 90) {
                    continue;
                }
                const float ahead = (there.x - head.x) * fish->direction;
                const float gap = ahead - 1.25f * other->body->length;
                if (ahead > 0 && gap < 50) {
                    goal = std::min(goal, .55f + .45f * SurfStep(-30, 50, gap));
                } else if (ahead <= 0 &&
                           -ahead < 1.1f * fish->body->length) {
                    goal = std::min(goal * 1.16f, 1.16f);
                }
            }
            KoiEase(fish->pace, goal, step, .8f);
        }
    }

    // Looks for a fish that will soon come through a free place.
    bool PlanTouch(const SkinView& view) {
        KoiFish* found = nullptr;
        float when = 0;
        int count = 0;
        for (auto& fish : scene_.fish) {
            // One that has just been up there sinks first, or it would jump.
            if (fish->touch < kKoiGone) {
                continue;
            }
            for (float t = 2.6f; t < 5.6f; t += .5f) {
                // It slows down on the last part.
                const float at = fish->distance + fish->speed * (t - .5f);
                const auto place = fish->path.At(at);
                if (at < fish->path.Length() - 80 && at > 60 &&
                    place.y > 18 && place.y < 43 && Free(view, place.x, 60) &&
                    random_() * ++count < 1) {
                    found = fish.get();
                    when = t;
                }
            }
        }
        if (found) {
            found->touch = when;
            touching_ = found;
        }
        return found;
    }

    void Touch(float step, const SkinView& view) {
        KoiRipples& ripples = scene_.ripples;
        if (ripples.age < kKoiGone) {
            ripples.age += step;
        }
        nextTouch_ -= step;
        if (touching_ && touching_->touch <= 0) {
            const auto nose = touching_->path.At(touching_->distance + 1);
            // The view may have changed meanwhile.
            if (nose.y > 10 && nose.y < 50 && Free(view, nose.x, 25)) {
                ripples.x = nose.x;
                ripples.y = nose.y;
                ripples.age = 0;
                nextTouch_ = random_(25, 70) / pace_;
            } else {
                nextTouch_ = 4;
            }
            touching_ = nullptr;
        }
        // The fish needs some seconds until it gets there.
        if (!touching_ && nextTouch_ < 4 && !ripples.Active()) {
            planIn_ -= step;
            if (planIn_ < 0) {
                planIn_ = .5f;
                PlanTouch(view);
            }
        }
    }

    void Live(float step, const SkinView& view) {
        EaseCalm(step, view);
        auto& all = scene_.fish;
        KeepDistance(step);
        for (auto& fish : all) {
            Swim(*fish, step);
        }
        Touch(step, view);
        for (size_t i = all.size(); i-- > 0;) {
            KoiFish& f = *all[i];
            // The last point is outside, and the whole fish has to follow.
            if (f.distance > f.path.Length() + 1.45f * f.body->length) {
                if (touching_ == &f) {
                    touching_ = nullptr;
                }
                spare_.push_back(std::move(f.body));
                all.erase(all.begin() + i);
            }
        }

        // Those that leave already do not count.
        const int count = static_cast<int>(
            std::count_if(all.begin(), all.end(), [](const auto& fish) {
                return fish->distance < fish->path.Length() - 40;
            }));
        if (count <= crowd_) {
            crowdLeft_ -= step;
        }
        if (crowdLeft_ < 0) {
            crowd_ = PickCrowd();
            crowdLeft_ = (crowd_ ? random_(18, 50) : random_(3, 9)) / pace_;
        }
        if (count < crowd_) {
            crowdedFor_ += step;
            enterIn_ -= step;
            if (enterIn_ < 0 && !ready_.empty()) {
                enterIn_ =
                    Enter(view, false) ? random_(.6f, 4.5f) / pace_ : .6f;
            }
        }

        if (painter_.Idle() &&
            static_cast<float>(ready_.size()) < 1 + crowdScale_) {
            BeginBody();
        }
        if (!painter_.Idle()) {
            painter_.Work(step * kPaintRows * scene_.unit * crowdScale_ + 1);
            if (painter_.Done()) {
                ready_.push_back(painter_.Take());
            }
        }

        for (auto& thing : scene_.floats) {
            Drift(thing, step, view);
        }
    }

    void Pose(KoiFish& f) {
        KoiPose& pose = f.pose;
        const float unit = scene_.unit;
        const float length = f.body->length;
        constexpr int kKnots = KoiPose::kKnots;
        constexpr float kFirst = -.12f;
        constexpr float kStep = 1.58f / (kKnots - 1);
        float x[kKnots], y[kKnots], place[kKnots];
        const bool touching = std::abs(f.touch) < 5;
        const float swing = (.55f + .55f * f.burst) * (.62f + .38f * f.mood) *
                            (touching ? 1 - .35f * KoiBell(f.touch, 1) : 1) *
                            length;
        float left = kKoiGone, right = -kKoiGone, top = kKoiGone,
              bottom = -kKoiGone;
        for (int i = 0; i < kKnots; i++) {
            const float u = place[i] = kFirst + kStep * i;
            const auto at = f.path.At(f.distance - u * length);
            const float back = std::max(u, 0.0f);
            // A wave that grows towards the tail.
            const float wave =
                swing *
                (.016f + .012f * u + .095f * std::pow(back, 2.1f)) *
                std::sin(kKoiTau * (u / 1.12f - f.phase));
            const float perLength =
                1 / std::max(std::hypot(at.dx, at.dy), 1e-3f);
            x[i] = (at.x - at.dy * perLength * wave) * unit;
            y[i] = (at.y + at.dx * perLength * wave) * unit;
            left = std::min(left, x[i]);
            right = std::max(right, x[i]);
            top = std::min(top, y[i]);
            bottom = std::max(bottom, y[i]);
        }
        const float margin = .27f * length * unit;
        pose.left = left - margin;
        pose.right = right + margin;
        pose.top = top - margin;
        pose.bottom = bottom + margin;

        constexpr int kNear = 22;
        constexpr int kFar = 62;
        const float dx = x[kFar] - x[kNear];
        const float dy = y[kFar] - y[kNear];
        const float perLength = 1 / std::max(std::hypot(dx, dy), 1e-3f);
        pose.x = x[kNear];
        pose.y = y[kNear];
        pose.dx = dx * perLength;
        pose.dy = dy * perLength;
        pose.perLength = 1 / (length * unit);
        float along[kKnots], across[kKnots], slope[kKnots];
        for (int i = 0; i < kKnots; i++) {
            const float ox = x[i] - pose.x;
            const float oy = y[i] - pose.y;
            along[i] = ox * pose.dx + oy * pose.dy;
            across[i] = oy * pose.dx - ox * pose.dy;
            if (i > 0) {
                // Must grow, also in a very tight bend.
                along[i] = std::max(along[i], along[i - 1] + .1f * kStep *
                                                  length * unit);
            }
        }
        for (int i = 0; i < kKnots; i++) {
            const int a = std::max(i - 1, 0);
            const int b = std::min(i + 1, kKnots - 1);
            slope[i] = (across[b] - across[a]) / (along[b] - along[a]);
        }
        pose.first = along[0];
        const float step = (along[kKnots - 1] - along[0]) / KoiPose::kBends;
        pose.perStep = 1 / step;
        for (int i = 0, k = 0; i <= KoiPose::kBends; i++) {
            const float at = along[0] + i * step;
            while (k < kKnots - 2 && along[k + 1] < at) {
                k++;
            }
            const float part =
                SurfClamp((at - along[k]) / (along[k + 1] - along[k]));
            auto& bend = pose.bends[i];
            bend.offset = KoiMix(across[k], across[k + 1], part);
            bend.slope = KoiMix(slope[k], slope[k + 1], part);
            bend.place = KoiMix(place[k], place[k + 1], part);
            bend.perHalf = 1 / std::max(shape_.At(bend.place), .02f);
        }
    }

    // The fish near the surface come last. Two of them change places only
    // while they are apart, or one would jump in front of the other.
    void SortFish() {
        auto& all = scene_.fish;
        for (size_t i = 1; i < all.size(); i++) {
            const KoiFish& a = *all[i - 1];
            const KoiFish& b = *all[i];
            const float depthA = a.depth * (1 - .9f * a.lift);
            const float depthB = b.depth * (1 - .9f * b.lift);
            const float apart = 24 * scene_.unit;
            if (depthA < depthB &&
                (a.pose.left > b.pose.right + apart ||
                 b.pose.left > a.pose.right + apart ||
                 a.pose.top > b.pose.bottom + apart ||
                 b.pose.top > a.pose.bottom + apart)) {
                std::swap(all[i - 1], all[i]);
            }
        }
    }

    // --- Duckweed, petals, ripples ---

    void PlaceFloat(KoiFloat& f, const SkinView& view, bool atOnce) {
        f.weed = random_() < .5f;
        // Better where no text covers it.
        float best = 9;
        for (int i = 0; i < 4; i++) {
            const float x = random_(0, span_);
            const int column = std::clamp(static_cast<int>(x * scene_.unit), 0,
                                          scene_.width - 1);
            float score = CalmOf(view, column) + random_(0, .8f);
            for (const auto& other : scene_.floats) {
                if (&other != &f && std::abs(other.x - x) < 60) {
                    score += .7f;
                }
            }
            if (score < best) {
                best = score;
                f.x = x;
            }
        }
        const bool top = random_() < .5f;
        f.y = atOnce ? random_(-6, 66) : top ? -kFloatEdge : kKoiBar + kFloatEdge;
        f.vy = random_(.10f, .26f) * (top ? 1 : -1);
        f.vx = random_(-.45f, .45f);
        f.pushX = f.pushY = 0;
        f.turn = random_(0, kKoiTau);
        f.turning = random_(-.02f, .02f);
        for (int i = 0; i < 6; i++) {
            f.phases[i] = random_(0, kKoiTau);
            f.rates[i] =
                kKoiTau / (i % 2 ? random_(5.2f, 7.9f) : random_(10.5f, 17));
        }
        PaintFloat(f);
    }

    struct Leaf {
        float x;
        float y;
        float cos;
        float sin;
        float radius;
    };

    void PaintFloat(KoiFloat& f) {
        f.perUnit = texels_ * scene_.unit;
        f.size = static_cast<int>(2 * KoiFloat::kReach * f.perUnit) + 2;
        const int size = f.size;
        f.skin.assign(static_cast<size_t>(size) * size, 0);
        f.shade.assign(f.skin.size(), 0);
        std::array<Leaf, 4> leaves;
        int count = 1;
        const float tone = random_(.92f, 1.06f);
        KoiColour colour = {.50f * random_(.9f, 1.12f), .68f, .33f};
        float white = 0;
        if (f.weed) {
            // A small group that hangs together.
            const float pick = random_();
            count = pick < .22f ? 1 : pick < .62f ? 2 : pick < .92f ? 3 : 4;
            const float start = random_(0, kKoiTau);
            for (int i = 0; i < count; i++) {
                const float turn = start + i * 1.9f;
                const float away = i ? random_(6.4f, 7.3f) : 0;
                leaves[i] = {away * std::cos(turn), away * std::sin(turn),
                             std::cos(turn * 1.7f), std::sin(turn * 1.7f),
                             std::max(4.7f - .8f * i + random_(-.3f, .4f), 2.4f)};
            }
        } else {
            leaves[0] = {0, 0, 1, 0, random_(5.4f, 6.5f)};
            white = random_() < .3f ? random_(.3f, .8f) : random_(0, .15f);
        }
        constexpr int kFine = 3;
        const float per = 1 / f.perUnit;
        for (int y = 1; y < size - 1; y++) {
            for (int x = 1; x < size - 1; x++) {
                float b = 0, g = 0, r = 0, a = 0, shade = 0;
                for (int k = 0; k < kFine * kFine; k++) {
                    // Wider than the texel, so that one sample per pixel is
                    // enough later.
                    const float spread = 1.4f / kFine;
                    const float u =
                        (x + .5f + (k % kFine - 1) * spread - size * .5f) * per;
                    const float v =
                        (y + .5f + (k / kFine - 1) * spread - size * .5f) * per;
                    KoiColour paint{};
                    float alpha = 0;
                    for (int i = 0; i < count; i++) {
                        const Leaf& leaf = leaves[i];
                        const float dx = u - leaf.x;
                        const float dy = v - leaf.y;
                        const float distance = std::hypot(dx, dy);
                        if (distance > leaf.radius + 2.5f) {
                            continue;
                        }
                        if (k == kFine * kFine / 2) {
                            shade = std::max(
                                shade, SurfStep(leaf.radius + 2.2f,
                                                leaf.radius - 2.2f, distance));
                        }
                        const float p = dx * leaf.cos + dy * leaf.sin;
                        const float q = dy * leaf.cos - dx * leaf.sin;
                        KoiColour c;
                        const float cover =
                            f.weed ? WeedLeaf(p, q, leaf.radius, colour, c)
                                   : Petal(p, q, leaf.radius, white, c);
                        paint = KoiMix(paint, c, cover);
                        alpha += (1 - alpha) * cover;
                    }
                    b += paint.b;
                    g += paint.g;
                    r += paint.r;
                    a += alpha;
                }
                const size_t at = static_cast<size_t>(y) * size + x;
                auto pack = [](float value) {
                    return static_cast<UINT32>(
                        SurfClamp(value / (kFine * kFine)) * 255 + 0.5f);
                };
                f.skin[at] = pack(b * tone) | pack(g * tone) << 8 |
                             pack(r * tone) << 16 | pack(a) << 24;
                f.shade[at] = static_cast<UINT8>(shade * 255 + 0.5f);
            }
        }
    }

    static float WeedLeaf(float u,
                          float v,
                          float radius,
                          KoiColour colour,
                          KoiColour& out) {
        const float distance = std::hypot(u, v * 1.12f);
        float light = .74f + .34f * SurfStep(radius, 0,
                                             std::hypot(u + radius * .3f,
                                                        v + radius * .35f));
        if (u > -radius * .5f) {
            light -= .14f * KoiBell(v, .7f);
        }
        light += .16f * SurfStep(radius - 1.3f, radius - .4f, distance);
        out = colour * light;
        return SurfClamp(radius - distance + .5f);
    }

    static float Petal(float u,
                       float v,
                       float radius,
                       float white,
                       KoiColour& out) {
        const float x = u / radius;
        const float y = std::abs(v) / radius;
        const float width = .62f * std::sqrt(std::max(1 - x * x, 0.0f)) *
                            (1 + .22f * x);
        const float notch = SurfClamp((x - .72f) * 2.2f) - y * 1.4f;
        const float crease = .10f * KoiBell(v, 1.3f);
        const float light = .82f + .16f * x + (v < 0 ? -crease : crease);
        out = KoiMix({.97f, .80f + .06f * x, .83f + .03f * x},
                     {.98f, .93f, .93f}, white) *
              light;
        return SurfClamp((width - y) * radius + .5f) *
               SurfClamp((.97f - std::abs(x)) * radius + .5f) *
               SurfClamp(.5f - notch * 7);
    }

    void Drift(KoiFloat& f, float step, const SkinView& view) {
        // A fish that passes below pushes a little water aside.
        for (const auto& fish : scene_.fish) {
            const auto at =
                fish->path.At(fish->distance - .3f * fish->body->length);
            const float dx = f.x - at.x;
            const float dy = f.y - at.y;
            const float distance = std::hypot(dx, dy);
            if (distance < 40) {
                const float push = 5 * (1 - distance / 40) * step;
                f.pushX += (at.dx * .7f + dx / 40) * push;
                f.pushY += dy / 40 * push;
            }
        }
        for (const auto& other : scene_.floats) {
            const float dx = f.x - other.x;
            const float dy = f.y - other.y;
            const float distance = dx * dx + dy * dy;
            if (&other != &f && distance < 32 * 32) {
                f.pushX += dx * .02f * step;
                f.pushY += dy * .008f * step;
            }
        }
        const float slow = std::exp(-step / 1.8f);
        f.pushX *= slow;
        f.pushY *= slow;
        f.x += (f.vx + f.pushX) * step;
        f.y += (f.vy + f.pushY) * step;
        f.turn += (f.turning + f.pushX * .02f) * step;
        for (int i = 0; i < 6; i++) {
            f.phases[i] += f.rates[i] * step;
            if (f.phases[i] > kKoiTau) {
                f.phases[i] -= kKoiTau;
            }
        }
        if (f.y < -kFloatEdge - 2 || f.y > kKoiBar + kFloatEdge + 2 ||
            f.x < -40 || f.x > span_ + 40) {
            PlaceFloat(f, view, false);
        }
    }

    void PoseFloat(KoiFloat& f) {
        const auto wave = [&](int i) { return std::sin(f.phases[i]); };
        float x = f.x + 7 * wave(0) + 2 * wave(1);
        float y = f.y + 1.8f * wave(2) + .8f * wave(3);
        const KoiRipples& ripples = scene_.ripples;
        if (ripples.Active()) {
            const float dx = x - ripples.x;
            const float dy = y - ripples.y;
            const float distance = std::hypot(dx, dy) + 1e-3f;
            const float slope =
                KoiRipples::Slope(distance, ripples.age) * 2.6f / distance;
            x += dx * slope;
            y += dy * slope;
        }
        const float turn = f.turn + .30f * wave(4) + .10f * wave(5);
        f.cos = std::cos(turn);
        f.sin = std::sin(turn);
        f.px = x * scene_.unit;
        f.py = y * scene_.unit;
        const float at =
            std::clamp(f.px, 0.0f, static_cast<float>(scene_.width - 1));
        const int i = static_cast<int>(at);
        f.light = 1 - .55f * KoiMix(calm_[i],
                                    calm_[std::min(i + 1, scene_.width - 1)],
                                    at - i);
    }

    void DrawRipples(int below, SurfFrame& frame) {
        KoiScene& s = scene_;
        KoiRipples& ripples = s.ripples;
        const float unit = s.unit;
        float peak = 0;
        for (size_t i = 0; i < ripples.slopes.size(); i++) {
            ripples.slopes[i] =
                KoiRipples::Slope(i / KoiRipples::kPerUnit, ripples.age);
            peak = std::max(peak, std::abs(ripples.slopes[i]));
        }
        if (peak < .002f) {
            return;
        }
        s.spill = std::min(kKoiSpill, below / unit);
        const float front = ripples.y + 5 + 40 * ripples.age +
                            2 * (6 + 4.2f * ripples.age) - kKoiBar;
        int rows = s.height;
        // Less than half a step of one colour is not worth a row.
        if (front > 0 && s.spill > 0 && peak * .44f * 255 > .5f) {
            rows += std::min(
                {static_cast<int>(front * unit) + 1,
                 static_cast<int>(std::ceil(s.spill * unit)), below});
            std::fill(frame.pixels.begin() +
                          static_cast<size_t>(s.width) * s.height,
                      frame.pixels.begin() + static_cast<size_t>(s.width) * rows,
                      0);
        }
        Run(KoiTask::kRipples, 0, rows,
            std::min(30 + 46 * ripples.age, kRippleReach));
        frame.rows = rows;
    }

    static constexpr float kFloatEdge = 20;

    SurfRandom random_;
    UINT32 seed_;
    float pace_;  // how often something happens, see SkinView
    KoiShape shape_;
    KoiPainter painter_;
    KoiScene scene_;
    float span_ = 0;     // units from the left to the right end
    float texels_ = 2;   // per pixel
    double last_ = 0;    // time of the last frame
    std::vector<float> calm_;
    bool calmChanged_ = false;
    std::vector<SurfNoise> patchLayers_;
    std::array<long long, 2> patchTimes_{};
    long long netKey_ = -1;

    float crowdScale_ = 1;  // more fish on wider taskbars and when it is lively
    int crowd_ = 0;         // this many fish are wanted now
    float crowdLeft_ = 0;
    float crowdedFor_ = 0;
    float enterIn_ = 1;
    std::vector<std::unique_ptr<KoiBody>> ready_;
    std::vector<std::unique_ptr<KoiBody>> spare_;
    int lastKind_ = 0;
    KoiFish* newest_ = nullptr;

    KoiFish* touching_ = nullptr;
    float nextTouch_ = 0;
    float planIn_ = 0;

    // Rows per second for one individual in about two seconds.
    static constexpr float kPaintRows = 60;
};

std::unique_ptr<Skin> CreateKoiSkin(const SkinView& view, UINT32 seed) {
    return std::make_unique<KoiPond>(view, seed);
}

// A meadow on a summer night: tufts of grass and seed heads stand along the
// lower edge of the taskbar and bend in the gusts, fireflies glow between them
// and light them up. The grass is painted some times per second and blended in
// between. Lengths are in units of 1/60 of the taskbar height unless they are
// called pixels, times in seconds, angles are measured from upright. Heights
// count downwards from the upper edge of the taskbar: the windows begin at 60
// if it is at the top of the screen, and above 0 if it is at the bottom.
constexpr float kFireflyTau = 6.2831853f;
constexpr float kFireflyEdge = 60;    // lower edge of the taskbar
constexpr float kFireflyRoot = 61;    // the grass grows from here
constexpr float kFireflyNode = 20;    // units from one value of the wind to
                                      // the next
constexpr float kFireflyLight = 26;   // reach of a lamp on the grass
constexpr float kFireflyHalo = 15;
constexpr float kFireflyInner = 4.6f;
constexpr float kFireflyCore = 1.75f;
constexpr float kFireflyTrace = 2.1f;
constexpr int kFireflyTraces = 6;     // spots of the trail
constexpr float kFireflyTraceStep = 0.07f;
constexpr int kFireflyDither = 64;
constexpr int kFireflyBell = 1024;    // entries of a bell curve

struct FireflyColor {
    float b;
    float g;
    float r;
};
// The sky is a little lighter above the meadow, or the grass would be lost.
constexpr FireflyColor kFireflySky = {0.075f, 0.034f, 0.017f};
constexpr FireflyColor kFireflyLow = {0.235f, 0.150f, 0.060f};
// How much of the wallpaper it hides. With less a light one makes it grey.
constexpr float kFireflyDark = 0.95f;
constexpr FireflyColor kFireflyMist = {0.07f, 0.055f, 0.02f};
constexpr FireflyColor kFireflyBack = {0.160f, 0.130f, 0.068f};
constexpr FireflyColor kFireflyFront = {0.040f, 0.030f, 0.012f};
constexpr FireflyColor kFireflyTip = {1.0f, 0.85f, 0.55f};
constexpr FireflyColor kFireflyLit = {0.25f, 0.80f, 0.95f};
constexpr FireflyColor kFireflyLamp = {0.66f, 0.96f, 1.0f};
constexpr FireflyColor kFireflyWarm = {0.20f, 0.74f, 1.0f};
constexpr FireflyColor kFireflyHaze = {0.13f, 0.58f, 0.80f};
// The same over a bright window, where white would be lost.
constexpr FireflyColor kFireflyLampDay = {0.22f, 0.80f, 1.0f};
constexpr FireflyColor kFireflyWarmDay = {0.04f, 0.64f, 1.0f};
constexpr FireflyColor kFireflyHazeDay = {0.16f, 0.70f, 1.0f};

// A number from 0 to 1 for each place of an endless table.
inline float FireflyHash(UINT32 row, long long column) {
    UINT32 z = row * 0x9E3779B9u + static_cast<UINT32>(column) * 0x85EBCA6Bu +
               static_cast<UINT32>(column >> 32) * 0xC2B2AE35u + 0x3C6EF372u;
    z = (z ^ (z >> 16)) * 0x7FEB352Du;
    z = (z ^ (z >> 15)) * 0x846CA68Bu;
    return ((z ^ (z >> 16)) >> 8) / 16777216.0f;
}

// Smooth noise from 0 to 1 that never repeats.
inline float FireflyNoise(UINT32 row, double at) {
    const double whole = std::floor(at);
    const auto column = static_cast<long long>(whole);
    const float f = static_cast<float>(at - whole);
    const float from = FireflyHash(row, column);
    return from +
           (FireflyHash(row, column + 1) - from) * (f * f * (3 - 2 * f));
}

inline float FireflyMix(float from, float to, float part) {
    return from + (to - from) * part;
}

inline FireflyColor FireflyMix(const FireflyColor& from,
                               const FireflyColor& to,
                               float part) {
    return {FireflyMix(from.b, to.b, part), FireflyMix(from.g, to.g, part),
            FireflyMix(from.r, to.r, part)};
}

struct FireflyPoint {
    float x;
    float y;
};

// A blade of grass, or the stem of a seed head.
struct FireflyBlade {
    float x;
    float height;
    float lean;
    float bend;
    float width;
    float phase;    // of its own trembling, 0 to 1
    float thin;     // 0 to 1, the low ones make room for text
    int tuft;
    bool front;
    BYTE tone;
    float tall = 0; // height it has now
};

struct FireflyHead {
    int kind;  // 0 foxtail, 1 wild oat, 2 umbel
    FireflyBlade stem;
    float size = 1;
    float soft = 1.15f;  // how much it gives way to the wind
    float full = 0;      // how much of it can be seen, 0 to 1
    float rough[60];
};

// A soft round spot of light: a bell curve across times one down.
struct FireflyDab {
    int plane;
    int from;    // first column, in steps of eight
    int count;
    int offset;  // of its columns in the pool
    float y;     // in pixels
    float narrow;
    float power;
    float spill; // what of it may leave the taskbar
    int top;
    int bottom;
};
enum FireflyPlane {
    kFireflyOnGrass,
    kFireflyAround,
    kFireflyWarmBack,
    kFireflyWarmFront,
    kFireflyLampBack,
    kFireflyLampFront,
    kFireflyPlanes
};

// Turns outlines into exact cover, 0 to 1 per pixel. Each edge leaves behind
// what it changes, a sum along the row gives the cover.
struct FireflyMask {
    int stride = 0;
    int rows = 0;
    int left = 0;  // column of the taskbar where it begins
    int first = 0;
    int last = -1;
    std::vector<float> cells;
    std::vector<int> low;
    std::vector<int> high;
};

struct FireflyScene {
    int width = 0;
    int height = 0;
    int below = 0;
    int stride = 0;
    float unit = 1;

    // At the lower edge of the screen the frame begins with the lowest row, so
    // everything is turned over on its way into it.
    bool up = false;
    int crest = 0;  // rows above the taskbar where grass may stand as well
    int rows = 0;   // of the grass in all, the highest comes first
    int shown = 0;  // rows of the frame that are needed in any case

    // From a row of the grass to the one of the frame, or back.
    int Turn(int row) const { return up ? rows - 1 - row : row; }
    // How far a height is from the edge of the screen, or back. The windows
    // begin at kFireflyEdge, and the rows of the frame are in this order.
    float Far(float y) const { return up ? kFireflyEdge - y : y; }

    // Pictures of the grass at three moments: cover and brightness of the
    // blades in the back, then of those in front, a byte each.
    std::vector<UINT32> grass[3];
    std::vector<BYTE> tall[3];  // blocks of eight columns that reach the crest
    int older = 0;
    int newer = 1;
    int next = 2;
    int blend = 0;  // 0 to 256 from the older to the newer

    // What the grass looks like at the moment that is being painted.
    std::vector<float> wind;   // for each node
    float tremble = 0;         // phases of the small motion, 0 to 1
    float quiver = 0;
    std::vector<FireflyBlade> blades;  // the deepest first
    std::vector<FireflyHead> heads;
    float share[9];  // of the bend at the points along a blade
    float taper[9];  // of the width
    FireflyMask mask;

    std::vector<float> calm;   // per column, 0 to 1
    std::vector<float> mist;
    std::vector<float> dither;
    std::vector<float> bell;

    std::vector<FireflyDab> dabs;
    std::vector<float> pool;
    std::vector<float> planes;
    std::vector<BYTE> touched;  // for each block of eight columns
};

SURF_INLINE Float8 FireflySteps() {
    return {0, 1, 2, 3, 4, 5, 6, 7};
}

SURF_INLINE void FireflySave(float* to, Float8 value) {
    __builtin_memcpy(to, &value, sizeof(value));
}

// For angles, which are never large.
SURF_INLINE void FireflyTurn(Float8 angle, Float8& sine, Float8& cosine) {
    const Float8 r = SurfMin(SurfMax(angle, -3.1f), 3.1f) * 0.25f;
    const Float8 z = r * r;
    // For a quarter of the angle, then doubled twice.
    const Float8 s =
        r * (1.0f + z * (-0.16666667f + z * (0.0083333f - z * 0.000195f)));
    const Float8 c =
        1.0f + z * (-0.5f + z * (0.04166665f - z * 0.0013888f));
    const Float8 s2 = 2.0f * s * c;
    const Float8 c2 = 1.0f - 2.0f * s * s;
    sine = 2.0f * s2 * c2;
    cosine = 1.0f - 2.0f * s2 * s2;
}

// Starts a shape whose points all lie right of a column.
SURF_INLINE void OpenFireflyMask(FireflyMask& mask, float left) {
    mask.left = static_cast<int>(std::floor(left)) - 1;
    mask.first = mask.rows;
    mask.last = -1;
}

SURF_INLINE void AddFireflyEdge(FireflyMask& mask,
                                FireflyPoint a,
                                FireflyPoint b) {
    if (a.y == b.y) {
        return;
    }
    const float turn = a.y < b.y ? 1.0f : -1.0f;
    const FireflyPoint up = a.y < b.y ? a : b;
    const FireflyPoint down = a.y < b.y ? b : a;
    if (down.y <= 0 || up.y >= static_cast<float>(mask.rows)) {
        return;
    }
    const float slope = (down.x - up.x) / (down.y - up.y);
    // Eight cells at a time are read from there on.
    const float limit = static_cast<float>(mask.stride - 11);
    float x = up.x - mask.left;
    float y = up.y;
    if (y < 0) {
        x -= y * slope;
        y = 0;
    }
    int row = static_cast<int>(y);
    const int end =
        std::min(static_cast<int>(std::ceil(down.y)), mask.rows);
    mask.first = std::min(mask.first, row);
    mask.last = std::max(mask.last, end - 1);
    for (; row < end; row++) {
        const float stop = std::min(row + 1.0f, down.y);
        const float part = stop - y;
        const float next = x + slope * part;
        const float change = part * turn;
        const float from = std::clamp(std::min(x, next), 0.0f, limit);
        const float to = std::clamp(std::max(x, next), 0.0f, limit);
        float* const cells =
            &mask.cells[static_cast<size_t>(row) * mask.stride];
        const int first = static_cast<int>(from);
        const int last = static_cast<int>(to);
        mask.low[row] = std::min(mask.low[row], first);
        mask.high[row] = std::max(mask.high[row], last + 1);
        if (last == first) {
            const float right = (from + to) * 0.5f - first;
            cells[first] += change * (1 - right);
            cells[first + 1] += change * right;
        } else {
            // The edge crosses several pixels of this row.
            const float each = 1 / (to - from);
            float before = 0;
            for (int column = first; column <= last; column++) {
                const float in = std::max(from, static_cast<float>(column));
                const float out = std::min(to, column + 1.0f);
                // What lies left of the edge up to the end of this pixel.
                const float wide = (out - in) * each;
                const float cover =
                    before + wide * (1 - ((in + out) * 0.5f - column));
                cells[column] += change * (cover - before);
                cells[column + 1] += change * (before + wide - cover);
                before += wide;
            }
        }
        x = next;
        y = stop;
    }
}

// A line with a width, or a blunt one.
SURF_INLINE void AddFireflyLine(FireflyMask& mask,
                                FireflyPoint a,
                                FireflyPoint b,
                                float half,
                                float halfEnd) {
    const float dx = b.x - a.x;
    const float dy = b.y - a.y;
    const float length = std::sqrt(dx * dx + dy * dy);
    if (length < 1e-3f) {
        return;
    }
    const float nx = -dy / length;
    const float ny = dx / length;
    const FireflyPoint p = {a.x + nx * half, a.y + ny * half};
    const FireflyPoint q = {b.x + nx * halfEnd, b.y + ny * halfEnd};
    const FireflyPoint r = {b.x - nx * halfEnd, b.y - ny * halfEnd};
    const FireflyPoint s = {a.x - nx * half, a.y - ny * half};
    AddFireflyEdge(mask, p, q);
    AddFireflyEdge(mask, q, r);
    AddFireflyEdge(mask, r, s);
    AddFireflyEdge(mask, s, p);
}

// Calls paint(row, column, cover) and leaves the mask empty.
template <class Paint>
SURF_INLINE void CloseFireflyMask(FireflyMask& mask, int width, Paint paint) {
    for (int row = mask.first; row <= mask.last; row++) {
        float* const cells =
            &mask.cells[static_cast<size_t>(row) * mask.stride];
        float sum = 0;
        for (int i = mask.low[row]; i <= mask.high[row]; i++) {
            sum += cells[i];
            cells[i] = 0;
            const int column = mask.left + i;
            const float cover = std::abs(sum);
            if (cover > 0.004f && column >= 0 && column < width) {
                paint(row, column, std::min(cover, 1.0f));
            }
        }
        mask.low[row] = 32767;
        mask.high[row] = -1;
    }
}

// Paints the shape over the grass that is there already.
SURF_INLINE void StampFirefly(FireflyScene& scene, bool front, int tone) {
    FireflyMask& mask = scene.mask;
    for (int row = mask.first; row < std::min(scene.crest, mask.last + 1);
         row++) {
        const int from = std::max(mask.left + mask.low[row], 0);
        const int to = std::min(mask.left + mask.high[row], scene.width - 1);
        for (int block = from / 8; block * 8 <= to; block++) {
            scene.tall[scene.next][block] = 1;
        }
    }
    const int shift = front ? 16 : 0;
    const int keep = front ? 0xFFFF : static_cast<int>(0xFFFF0000);
    for (int row = mask.first; row <= mask.last; row++) {
        float* const cells =
            &mask.cells[static_cast<size_t>(row) * mask.stride];
        UINT32* const line =
            &scene.grass[scene.next][static_cast<size_t>(row) * scene.stride];
        float before = 0;
        int i = mask.low[row];
        const int last = mask.high[row];
        mask.low[row] = 32767;
        mask.high[row] = -1;
        for (; i <= last && mask.left + i < 0; i++) {
            before += cells[i];
            cells[i] = 0;
        }
        for (; i <= last; i += 8) {
            const Float8 zero = 0.0f;
            Float8 sum = SurfLoad(cells + i);
            FireflySave(cells + i, zero);
            const int column = mask.left + i;
            if (column >= scene.width) {
                continue;
            }
            sum += __builtin_shufflevector(sum, zero, 8, 0, 1, 2, 3, 4, 5, 6);
            sum += __builtin_shufflevector(sum, zero, 8, 8, 0, 1, 2, 3, 4, 5);
            sum += __builtin_shufflevector(sum, zero, 8, 8, 8, 8, 0, 1, 2, 3);
            sum += before;
            before = sum[7];
            const Int8 part = __builtin_convertvector(
                SurfMin(SurfMax(sum, -sum), 1.0f) * 256.0f + 0.5f, Int8);
            Int8 pixel;
            __builtin_memcpy(&pixel, line + column, sizeof(pixel));
            Int8 cover = (pixel >> shift) & 0xFF;
            Int8 bright = (pixel >> (shift + 8)) & 0xFF;
            cover += ((255 - cover) * part + 128) >> 8;
            bright += ((tone - bright) * part + 128) >> 8;
            pixel = (pixel & keep) | (cover << shift) | (bright << (shift + 8));
            __builtin_memcpy(line + column, &pixel, sizeof(pixel));
        }
    }
}

// The bend of a blade in the wind. Tremble and quiver are phases from 0 to 1.
SURF_INLINE float FireflySway(const FireflyBlade& blade,
                              float soft,
                              float wind,
                              float tremble,
                              float quiver) {
    // A triangle wave with round corners is as good as a sine here.
    auto wave = [](float phase) __attribute__((always_inline)) {
        const float t = std::abs(phase - std::floor(phase) - 0.5f) * 4 - 1;
        return t * (1.5f - 0.5f * t * t);
    };
    const float strong = std::abs(wind);
    return blade.bend +
           soft * (wind +
                   0.055f * wave(tremble + blade.phase) *
                       (0.35f + 1.3f * strong) +
                   0.05f * wave(quiver + blade.phase * 7) * strong);
}

SURF_INLINE float FireflyBend(const FireflyScene& scene,
                              const FireflyBlade& blade,
                              float soft) {
    const float at = std::clamp(blade.x / kFireflyNode + 3, 0.0f,
                                static_cast<float>(scene.wind.size() - 2));
    const int node = static_cast<int>(at);
    return FireflySway(blade, soft,
                       FireflyMix(scene.wind[node], scene.wind[node + 1],
                                  at - node),
                       scene.tremble, scene.quiver);
}

// The points along the middle of a blade, in pixels of the picture, and its
// direction there.
SURF_INLINE void FireflySpine(const FireflyScene& scene,
                              const FireflyBlade& blade,
                              float bend,
                              FireflyPoint* point,
                              float* sines,
                              float* cosines) {
    const Float8 before = SurfLoad(scene.share);
    const Float8 after = SurfLoad(scene.share + 1);
    Float8 sine;
    Float8 cosine;
    FireflyTurn(blade.lean + bend * (before + after) * 0.5f, sine, cosine);
    float across[8];
    float up[8];
    FireflySave(across, sine);
    FireflySave(up, cosine);
    const float step = blade.tall * scene.unit * 0.125f;
    point[0] = {blade.x * scene.unit,
                kFireflyRoot * scene.unit + scene.crest};
    for (int k = 0; k < 8; k++) {
        point[k + 1] = {point[k].x + across[k] * step,
                        point[k].y - up[k] * step};
    }
    FireflyTurn(blade.lean + bend * after, sine, cosine);
    FireflySave(sines + 1, sine);
    FireflySave(cosines + 1, cosine);
    sines[0] = blade.lean;
    cosines[0] = 1 - 0.5f * blade.lean * blade.lean;
}

SURF_INLINE void PaintFireflyBlade(FireflyScene& scene,
                                   const FireflyBlade& blade) {
    if (blade.tall < 1.5f) {
        return;
    }
    FireflyPoint middle[9];
    float sines[9];
    float cosines[9];
    const float bend = FireflyBend(scene, blade, 0.5f + blade.tall / 45);
    FireflySpine(scene, blade, bend, middle, sines, cosines);
    FireflyPoint one[9];
    FireflyPoint other[9];
    // Low and straight ones look the same with fewer points.
    const float size = blade.tall * scene.unit;
    const int skip = size < 8                         ? 4
                     : size * std::abs(bend) < 18     ? 2
                                                      : 1;
    const float width =
        blade.width * scene.unit * std::min(blade.tall / 9, 1.0f);
    float left = 1e9f;
    for (int k = 0; k < 9; k += skip) {
        const float half = width * scene.taper[k];
        const float nx = cosines[k] * half;
        const float ny = sines[k] * half;
        one[k] = {middle[k].x - nx, middle[k].y - ny};
        other[k] = {middle[k].x + nx, middle[k].y + ny};
        left = std::min(left, std::min(one[k].x, other[k].x));
    }
    if (left > static_cast<float>(scene.width)) {
        return;
    }
    OpenFireflyMask(scene.mask, left);
    for (int k = 0; k < 8; k += skip) {
        AddFireflyEdge(scene.mask, one[k], one[k + skip]);
        AddFireflyEdge(scene.mask, other[k + skip], other[k]);
    }
    AddFireflyEdge(scene.mask, one[8], other[8]);
    AddFireflyEdge(scene.mask, other[0], one[0]);
    StampFirefly(scene, blade.front, blade.tone);
}

SURF_INLINE void PaintFireflyHead(FireflyScene& scene,
                                  const FireflyHead& head) {
    if (head.full < 0.05f || head.stem.tall < 4) {
        return;
    }
    FireflyPoint middle[9];
    float sines[9];
    float cosines[9];
    FireflySpine(scene, head.stem, FireflyBend(scene, head.stem, head.soft),
                 middle, sines, cosines);
    const float unit = scene.unit;
    const float size = unit * head.size * head.full;
    const float* const rough = head.rough;
    auto at = [&](float place, FireflyPoint& point, float& sine,
                  float& cosine) __attribute__((always_inline)) {
        const float on = std::min(place * 8, 7.999f);
        const int k = static_cast<int>(on);
        const float part = on - k;
        point = {FireflyMix(middle[k].x, middle[k + 1].x, part),
                 FireflyMix(middle[k].y, middle[k + 1].y, part)};
        sine = FireflyMix(sines[k], sines[k + 1], part);
        cosine = FireflyMix(cosines[k], cosines[k + 1], part);
    };
    float left = middle[0].x;
    for (const auto& point : middle) {
        left = std::min(left, point.x);
    }
    left -= 14 * unit;
    if (left > static_cast<float>(scene.width)) {
        return;
    }
    const float hair = std::max(0.125f * unit, 0.1f);
    FireflyPoint p;
    float sine;
    float cosine;
    OpenFireflyMask(scene.mask, left);
    for (int k = 0; k < 8; k++) {
        AddFireflyLine(scene.mask, middle[k], middle[k + 1], 0.36f * unit,
                       0.36f * unit);
    }
    StampFirefly(scene, true, 170);
    if (head.kind == 0) {
        // Foxtail: a spindle with fine bristles in three shades.
        auto thick = [](int k) __attribute__((always_inline)) {
            const float round =
                std::sin(3.1415927f * std::min(1.0f, (k + 3) / 50.0f));
            return std::sqrt(round) * (0.8f + 0.2f * round);
        };
        OpenFireflyMask(scene.mask, left);
        FireflyPoint before[2];
        for (int k = 0; k <= 45; k += 5) {
            at(0.62f + 0.38f * k / 45, p, sine, cosine);
            const float half = 1.25f * thick(k) * size;
            const FireflyPoint now[2] = {
                {p.x - cosine * half, p.y - sine * half},
                {p.x + cosine * half, p.y + sine * half}};
            if (k == 0) {
                AddFireflyEdge(scene.mask, now[1], now[0]);
            } else {
                AddFireflyEdge(scene.mask, before[0], now[0]);
                AddFireflyEdge(scene.mask, now[1], before[1]);
            }
            before[0] = now[0];
            before[1] = now[1];
        }
        AddFireflyEdge(scene.mask, before[0], before[1]);
        StampFirefly(scene, true, 185);
        for (int shade = 0; shade < 3; shade++) {
            OpenFireflyMask(scene.mask, left);
            for (int k = shade; k < 46; k += 3) {
                at(0.62f + 0.38f * k / 45, p, sine, cosine);
                const float length = (2.2f + 3.4f * rough[k]) * size *
                                     (0.5f + 0.5f * thick(k));
                const float spread = 0.55f + 0.35f * rough[k + 10];
                const float c = 1 - spread * spread * 0.46f;
                const float s = spread * (1 - spread * spread * 0.158f);
                for (int side = -1; side < 2; side += 2) {
                    AddFireflyLine(
                        scene.mask, p,
                        {p.x + (sine * c + side * cosine * s) * length,
                         p.y - (cosine * c - side * sine * s) * length},
                        hair, hair * 0.6f);
                }
            }
            StampFirefly(scene, true, 130 + 48 * shade);
        }
    } else if (head.kind == 1) {
        // Wild oat: spikelets hang on branches as thin as a hair.
        OpenFireflyMask(scene.mask, left);
        FireflyPoint ends[9];
        for (int k = 0; k < 9; k++) {
            at(0.52f + 0.48f * k / 8, p, sine, cosine);
            const float side = k % 2 ? 1.0f : -1.0f;
            const float length = (7.5f - 4.5f * k / 8) * size;
            const float s = sine * 0.6216f + side * cosine * 0.7833f;
            const float c = cosine * 0.6216f - side * sine * 0.7833f;
            ends[k] = {p.x + s * length, p.y - c * length * 0.55f};
            AddFireflyLine(scene.mask, p, ends[k], hair, hair);
        }
        StampFirefly(scene, true, 150);
        for (int shade = 0; shade < 2; shade++) {
            OpenFireflyMask(scene.mask, left);
            for (int k = shade; k < 9; k += 2) {
                const float side = k % 2 ? 1.0f : -1.0f;
                const FireflyPoint e = ends[k];
                const FireflyPoint tip = {
                    e.x + (side * 0.6f + 1.6f * sines[8]) * size,
                    e.y + 3.6f * size};
                const FireflyPoint a = {e.x + 0.95f * size,
                                        e.y + 1.7f * size};
                const FireflyPoint b = {e.x - 0.75f * size,
                                        e.y + 1.7f * size};
                AddFireflyEdge(scene.mask, e, b);
                AddFireflyEdge(scene.mask, b, tip);
                AddFireflyEdge(scene.mask, tip, a);
                AddFireflyEdge(scene.mask, a, e);
            }
            StampFirefly(scene, true, 175 + 50 * shade);
        }
    } else {
        // Umbel, like a wild carrot.
        OpenFireflyMask(scene.mask, left);
        const FireflyPoint top = middle[8];
        FireflyPoint ends[9];
        for (int k = 0; k < 9; k++) {
            const float turn = (k - 4) / 4.0f * 1.12f;
            const float s = std::sin(turn);
            const float c = std::cos(turn);
            const float outS = sines[8] * c + cosines[8] * s;
            const float outC = cosines[8] * c - sines[8] * s;
            const float length = (10.5f + 1.6f * rough[k]) * size *
                                 (1 - 0.12f * std::abs(k - 4) / 4);
            ends[k] = {top.x + outS * length, top.y - outC * length * 0.74f};
            const FireflyPoint half = {
                (top.x + ends[k].x) * 0.5f + outS * 0.5f * size,
                (top.y + ends[k].y) * 0.5f + 0.5f * size};
            AddFireflyLine(scene.mask, top, half, hair, hair);
            AddFireflyLine(scene.mask, half, ends[k], hair, hair);
        }
        StampFirefly(scene, true, 150);
        OpenFireflyMask(scene.mask, left);
        for (int k = 0; k < 9; k++) {
            for (int m = 0; m < 4; m++) {
                const float x = ends[k].x + (m - 1.5f) * 0.85f * size;
                const float y =
                    ends[k].y +
                    (rough[(k * 7 + m * 5) % 60] - 0.5f) * 1.1f * size +
                    std::abs(m - 1.5f) * 0.25f * size;
                AddFireflyLine(scene.mask, {x - 0.45f * size, y},
                               {x + 0.45f * size, y}, 0.45f * size,
                               0.45f * size);
            }
        }
        StampFirefly(scene, true, 215);
    }
}

// Seed heads stand between the blades, so they are painted after so many of
// them: the picture of the front begins with its last blade in the back.
SURF_INLINE void PaintFireflyGrass(FireflyScene& scene, int from, int to) {
    const int blades = static_cast<int>(scene.blades.size());
    for (int i = from; i < std::min(to, blades); i++) {
        PaintFireflyBlade(scene, scene.blades[i]);
    }
    for (int i = std::max(from - blades, 0); i < to - blades; i++) {
        PaintFireflyHead(scene, scene.heads[i]);
    }
}

// Colors from 0 to 1, not yet packed.
struct FireflyInk {
    Float8 b;
    Float8 g;
    Float8 r;
    Float8 a;
};

struct FireflyGlow {
    FireflyColor lamp;
    FireflyColor warm;
    FireflyColor haze;
    float over;   // 0 in the taskbar, 1 over the windows
    float gain;
};

// Light should be added to what is there. Over a bright window it is painted
// with more cover instead.
SURF_INLINE void AddFireflyGlow(FireflyInk& ink,
                                const FireflyGlow& glow,
                                Float8 lamp,
                                Float8 warm,
                                Float8 around) {
    const Float8 c = 1.0f - SurfExp8(lamp * (-1.6f * glow.gain));
    const Float8 i = 1.0f - SurfExp8(warm * (-1.2f * glow.gain));
    const Float8 h = 1.0f - SurfExp8(-around);
    auto mix = [&](float hazeColor, float warmColor, float lampColor)
        __attribute__((always_inline)) {
        Float8 value = h * hazeColor;
        value += i * warmColor * (1.0f - value);
        return value * (1.0f - c) + lampColor * c;
    };
    const Float8 b = mix(glow.haze.b, glow.warm.b, glow.lamp.b);
    const Float8 g = mix(glow.haze.g, glow.warm.g, glow.lamp.g);
    const Float8 r = mix(glow.haze.r, glow.warm.r, glow.lamp.r);
    const Float8 all = 1.0f - (1.0f - h) * (1.0f - i) * (1.0f - c);
    const Float8 a =
        SurfMin(SurfMax(all * glow.over, SurfMax(SurfMax(b, g), r)), 1.0f);
    const Float8 rest = 1.0f - a;
    ink.b = ink.b * rest + b;
    ink.g = ink.g * rest + g;
    ink.r = ink.r * rest + r;
    ink.a = ink.a * rest + a;
}

SURF_INLINE Int8 PackFirefly(const FireflyInk& ink, Float8 grain) {
    const Float8 a = SurfMin(ink.a, 1.0f);
    const Float8 b = SurfMin(ink.b, a);
    const Float8 g = SurfMin(ink.g, a);
    const Float8 r = SurfMin(ink.r, a);
    return __builtin_convertvector(b * 255.0f + grain, Int8) |
           __builtin_convertvector(g * 255.0f + grain, Int8) << 8 |
           __builtin_convertvector(r * 255.0f + grain, Int8) << 16 |
           __builtin_convertvector(a * 255.0f + grain, Int8) << 24;
}

SURF_INLINE Float8 FireflyByte(Int8 pixel, int shift) {
    return __builtin_convertvector((pixel >> shift) & 0xFF, Float8);
}

// The grass at eight pixels, between two of its pictures.
SURF_INLINE Int8 MixFireflyGrass(Int8 from, Int8 to, int blend) {
    // Two bytes at a time, with room for the product.
    const Int8 even =
        ((from & 0xFF00FF) * (256 - blend) + (to & 0xFF00FF) * blend) >> 8;
    const Int8 odd = ((from >> 8) & 0xFF00FF) * (256 - blend) +
                     ((to >> 8) & 0xFF00FF) * blend;
    return (even & 0xFF00FF) | (odd & static_cast<int>(0xFF00FF00));
}

// Puts its back or its front over what is there. Less is how much of it can be
// seen, light what falls on it, tip the pale shine of the night.
SURF_INLINE void AddFireflyGrass(FireflyInk& ink,
                                 Int8 mixed,
                                 bool front,
                                 Float8 less,
                                 Float8 light,
                                 float tip) {
    const int shift = front ? 16 : 0;
    const float full = front ? 0.95f : 0.80f;
    const float shine = front ? 0.62f : 0.34f;
    const FireflyColor& color = front ? kFireflyFront : kFireflyBack;
    const Float8 a = FireflyByte(mixed, shift) * less * (full / 255);
    const Float8 bright = FireflyByte(mixed, shift + 8) * less * full;
    const Float8 lit = bright * light * (shine / 255);
    const Float8 edge = bright * tip;
    const Float8 rest = 1.0f - a;
    ink.b = ink.b * rest + a * color.b + edge * kFireflyTip.b +
            lit * kFireflyLit.b;
    ink.g = ink.g * rest + a * color.g + edge * kFireflyTip.g +
            lit * kFireflyLit.g;
    ink.r = ink.r * rest + a * color.r + edge * kFireflyTip.r +
            lit * kFireflyLit.r;
    ink.a = ink.a * rest + a;
}

// Whatever comes over the windows has faded out before the last row there.
inline float FireflyFade(const FireflyScene& scene, int row) {
    if (scene.below <= 0) {
        return 1;
    }
    const float end = scene.height + scene.below - 0.5f;
    const float soft =
        std::max(std::min(12 * scene.unit, scene.below * 0.6f), 0.5f);
    return SurfStep(end, end - soft, row + 0.5f);
}

// Returns how many rows are to be shown.
SURF_INLINE int PaintFirefly(FireflyScene& scene, UINT32* pixels) {
    const float unit = scene.unit;
    const int width = scene.width;
    const int height = scene.height;
    const int stride = scene.stride;
    const int total = height + scene.below;
    int end = scene.shown;
    for (const auto& dab : scene.dabs) {
        if (dab.spill > 0 && dab.plane != kFireflyOnGrass) {
            end = std::max(end, std::min(dab.bottom, total));
        }
    }
    const int blocks = (width + 7) / 8;
    const BYTE* const tallOlder = scene.tall[scene.older].data();
    const BYTE* const tallNewer = scene.tall[scene.newer].data();
    if (std::memchr(tallOlder, 1, blocks) ||
        std::memchr(tallNewer, 1, blocks)) {
        end = std::max(end, scene.rows);
    }
    int used = scene.shown;
    float* const planes = scene.planes.data();
    BYTE* const touched = scene.touched.data();
    for (int y = 0; y < end; y++) {
        const float level = (y + 0.5f) / unit;
        const float v = scene.Far(level);
        const bool over = y < height;
        for (const auto& dab : scene.dabs) {
            if (y < dab.top || y >= dab.bottom) {
                continue;
            }
            const float away = (y + 0.5f - dab.y) * dab.narrow;
            const int entry =
                static_cast<int>(away * away * (kFireflyBell / 9.0f));
            if (entry >= kFireflyBell) {
                continue;
            }
            const float power =
                dab.power * scene.bell[entry] * (over ? 1 : dab.spill);
            const float* const line = &scene.pool[dab.offset];
            float* const plane = planes + dab.plane * stride + dab.from;
            const BYTE mark = dab.plane == kFireflyOnGrass ? 1
                              : dab.plane == kFireflyWarmBack ||
                                      dab.plane == kFireflyLampBack
                                  ? 2
                                  : 4;
            for (int x = 0; x < dab.count; x += 8) {
                FireflySave(plane + x,
                            SurfLoad(plane + x) + SurfLoad(line + x) * power);
                touched[(dab.from + x) / 8] |= mark;
            }
        }

        const float paper = SurfStep(kFireflyEdge - 5, kFireflyEdge + 5, level);
        const FireflyGlow glow = {
            FireflyMix(kFireflyLamp, kFireflyLampDay, paper),
            FireflyMix(kFireflyWarm, kFireflyWarmDay, paper),
            FireflyMix(kFireflyHaze, kFireflyHazeDay, paper), paper,
            1 + 0.7f * paper};
        const float fade = FireflyFade(scene, y);
        const float sky = kFireflyDark;
        const FireflyColor air =
            FireflyMix(kFireflySky, kFireflyLow, SurfStep(2, 54, v));
        const float damp = 0.8f * SurfStep(26, 62, v);
        const float tip = 0.045f * SurfStep(60, 12, v) / 255;
        UINT32* const line = pixels + static_cast<size_t>(y) * width;
        const float* const dither =
            &scene.dither[static_cast<size_t>(y % kFireflyDither) *
                          kFireflyDither];
        const float* const onGrass = planes;
        const bool grown = y < scene.rows;
        const size_t at =
            grown ? static_cast<size_t>(scene.Turn(y)) * stride : 0;
        const UINT32* const older = &scene.grass[scene.older][at];
        const UINT32* const newer = &scene.grass[scene.newer][at];
        const int blend = scene.blend;
        if (!over) {
            std::memset(line, 0, width * sizeof(UINT32));
            Int8 seen = 0;
            for (int block = 0; block < blocks; block++) {
                const int x = block * 8;
                const bool grass =
                    grown && (tallOlder[block] | tallNewer[block]);
                if (grass || touched[block] & 6) {
                    FireflyInk ink = {0.0f, 0.0f, 0.0f, 0.0f};
                    Int8 mixed = 0;
                    Float8 light = 0.0f;
                    Float8 less = 0.0f;
                    if (grass) {
                        Int8 from;
                        Int8 to;
                        __builtin_memcpy(&from, older + x, sizeof(from));
                        __builtin_memcpy(&to, newer + x, sizeof(to));
                        mixed = MixFireflyGrass(from, to, blend);
                        light = SurfLoad(onGrass + x);
                        less = (1.0f - 0.45f * SurfLoad(&scene.calm[x])) * fade;
                        AddFireflyGrass(ink, mixed, false, less, light, tip);
                    }
                    if (touched[block] & 2) {
                        AddFireflyGlow(
                            ink, glow,
                            SurfLoad(planes + kFireflyLampBack * stride + x) *
                                fade,
                            SurfLoad(planes + kFireflyWarmBack * stride + x) *
                                fade,
                            0.0f);
                    }
                    if (grass) {
                        AddFireflyGrass(ink, mixed, true, less, light, tip);
                    }
                    if (touched[block] & 4) {
                        AddFireflyGlow(
                            ink, glow,
                            SurfLoad(planes + kFireflyLampFront * stride + x) *
                                fade,
                            SurfLoad(planes + kFireflyWarmFront * stride + x) *
                                fade,
                            SurfLoad(planes + kFireflyAround * stride + x) *
                                fade);
                    }
                    const Int8 out = PackFirefly(ink, 0.5f);
                    // Less than this nobody can see.
                    seen |= (out >> 24 & 255) > 3;
                    __builtin_memcpy(line + x, &out,
                                     std::min(width - x, 8) * sizeof(UINT32));
                }
            }
            if (SurfAny(seen)) {
                used = std::max(used, y + 1);
            }
        } else {
            const float skyB = air.b * sky;
            const float skyG = air.g * sky;
            const float skyR = air.r * sky;
            for (int block = 0; block < blocks; block++) {
                const int x = block * 8;
                FireflyInk ink;
                const Float8 mist = SurfLoad(&scene.mist[x]) * damp;
                ink.b = skyB + (kFireflyMist.b - skyB) * mist;
                ink.g = skyG + (kFireflyMist.g - skyG) * mist;
                ink.r = skyR + (kFireflyMist.r - skyR) * mist;
                ink.a = sky + (1.0f - sky) * mist;

                Int8 from;
                Int8 to;
                __builtin_memcpy(&from, older + x, sizeof(from));
                __builtin_memcpy(&to, newer + x, sizeof(to));
                const bool grass = SurfAny(from | to);
                Int8 mixed = 0;
                Float8 light = 0.0f;
                Float8 less = 0.0f;
                if (grass) {
                    mixed = MixFireflyGrass(from, to, blend);
                    light = SurfLoad(onGrass + x);
                    less = 1.0f - 0.45f * SurfLoad(&scene.calm[x]);
                }
                if (grass && SurfAny(mixed & 0xFF)) {
                    AddFireflyGrass(ink, mixed, false, less, light, tip);
                }
                if (touched[block] & 2) {
                    AddFireflyGlow(
                        ink, glow,
                        SurfLoad(planes + kFireflyLampBack * stride + x),
                        SurfLoad(planes + kFireflyWarmBack * stride + x),
                        0.0f);
                }
                if (grass && SurfAny(mixed & 0xFF0000)) {
                    AddFireflyGrass(ink, mixed, true, less, light, tip);
                }
                if (touched[block] & 4) {
                    AddFireflyGlow(
                        ink, glow,
                        SurfLoad(planes + kFireflyLampFront * stride + x),
                        SurfLoad(planes + kFireflyWarmFront * stride + x),
                        SurfLoad(planes + kFireflyAround * stride + x));
                }
                const Int8 out = PackFirefly(
                    ink, SurfLoad(dither + (x & (kFireflyDither - 1))));
                __builtin_memcpy(line + x, &out,
                                 std::min(width - x, 8) * sizeof(UINT32));
            }
        }

        for (const auto& dab : scene.dabs) {
            if (y >= dab.top && y < dab.bottom) {
                std::memset(planes + dab.plane * stride + dab.from, 0,
                            dab.count * sizeof(float));
                std::memset(touched + dab.from / 8, 0, dab.count / 8);
            }
        }
    }
    return used;
}

// Works out the columns of all spots of light.
SURF_INLINE void SpreadFirefly(FireflyScene& scene) {
    for (const auto& dab : scene.dabs) {
        // The middle is kept in the first column until here.
        const float middle = scene.pool[dab.offset];
        for (int x = 0; x < dab.count; x += 8) {
            const Float8 away =
                (static_cast<float>(dab.from + x) + 0.5f + FireflySteps() -
                 middle) *
                dab.narrow;
            FireflySave(&scene.pool[dab.offset + x],
                        SurfExp8(-away * away));
        }
    }
}

struct FireflyWork {
    int from = 0;    // blades to paint into the next picture
    int to = 0;
    bool frame = false;
};

SURF_INLINE int RunFirefly(FireflyScene& scene,
                           const FireflyWork& work,
                           UINT32* pixels) {
    if (work.from < work.to) {
        PaintFireflyGrass(scene, work.from, work.to);
    }
    if (!work.frame) {
        return 0;
    }
    SpreadFirefly(scene);
    return PaintFirefly(scene, pixels);
}

SURF_FAST int RunFireflyFast(
    FireflyScene& scene, const FireflyWork& work, UINT32* pixels) {
    return RunFirefly(scene, work, pixels);
}

int RunFireflyAnywhere(FireflyScene& scene,
                       const FireflyWork& work,
                       UINT32* pixels) {
    return RunFirefly(scene, work, pixels);
}

struct FireflyGust {
    double start;  // when it comes to the edge of the screen
    float side;    // -1 from the right
    float strength;
    float speed;
    float rise;
    float hold;
    float fall;
    float phase;
    float swell;   // how quickly it comes and goes within
};

struct FireflyFly {
    enum Way { wander, perch, follow, dive };
    UINT32 row;    // of the noise, and its name
    float x;
    float y;
    float speedX = 0;
    float speedY = 0;
    float homeX;
    float homeY;
    float size;
    float front = 1;      // 0 behind the grass, 1 before it
    float frontGoal = 1;
    Way way = wander;
    double until = 0;     // then it does something else
    // One breath of light is a turn of this, then it may rest in the dark.
    float phase = 0;
    float pace = 0.3f;    // breaths per second
    float rise = 0.28f;   // part of the breath until it is bright
    float rest = 0;
    float shown = 0;
    bool leaving = false;
    float steady = 0;     // glows on without breathing
    float bright = 0;
    bool out = false;     // goes out where it is, over the windows
    int blade = -1;       // where it sits, the seed heads follow the blades
    float place = 1;      // how high on it
    bool settled = false;
    FireflyPoint slip = {};  // still so far away from there
    UINT32 leader = 0;
    float behind = 0.8f;  // seconds after the leader
    FireflyPoint path[8];
    int points = 0;
    int next = 0;
    float headX = 1;      // where it looks
    float headY = 0;
    // Where it was before.
    static constexpr int kPast = 40;
    FireflyPoint past[kPast];
    double pastTime[kPast];
    int newest = 0;
};

// Whatever else passes by now and then.
struct FireflyGuest {
    enum Kind { moth, seed, bat, star };
    Kind kind;
    UINT32 row;
    double start;
    float life;
    float x;
    float y;
    float speedX;
    float speedY;
    float height;     // around which it flies
    float size;
    float power;
    float beat = 0;   // turns of the wings
    float tilt = 0;
};

SURF_INLINE void BlendFirefly(UINT32& pixel,
                              const FireflyColor& color,
                              float alpha) {
    auto mix = [&](int shift, float value) {
        return static_cast<UINT32>(((pixel >> shift) & 0xFF) * (1 - alpha) +
                                   value * 255 * alpha + 0.5f)
               << shift;
    };
    pixel = mix(0, color.b) | mix(8, color.g) | mix(16, color.r) |
            mix(24, 1.0f);
}

class FireflySkin final : public Skin {
public:
    FireflySkin(const SkinView& view, UINT32 seed)
        : random(seed), rows(seed * 7919u + 17) {
        fast = SurfHasFast();
        scene.width = std::max(view.width, 1);
        scene.height = std::max(view.height, 1);
        scene.below = std::max(view.below, 0);
        scene.unit = scene.height / kFireflyEdge;
        scene.up = view.up;
        if (scene.up) {
            scene.crest = std::min(static_cast<int>(30 * scene.unit),
                                   scene.below * 3 / 5);
        }
        scene.rows = scene.height + scene.crest;
        often = std::clamp(view.pace, 0.2f, 5.0f);
        span = scene.width / scene.unit;
        MakeRoom();
        ReadView(view);
        scene.calm = quietSoon = quietGoal;
        grassCalm = grassSoon = grassGoal;
        MakeMeadow();
        Grow(0);

        prevailing = random() < 0.6f ? 1.0f : -1.0f;
        nextTurn = random(120, 300);
        windy = 0.9f;
        nextWindy = random(50, 120) / often;
        // One gust has already come to the middle of the meadow.
        AddGust(-random(2, 3.5f) - 0.5 * span / 420);
        gusts.back().strength = random(0.7f, 0.95f);
        gusts.back().hold += 3;
        nextGust = random(2, 5) / often;
        StartGrass(0);

        crowd = random(15, 19);
        nextCrowd = random(60, 130) / often;
        const int count = Wanted();
        for (int i = 0; i < count; i++) {
            AddFly(0, true);
        }
        nextDive = random(1.2f, 2.2f) / often;
        nextRhythm = random(25, 60) / often;
        nextMoth = random(40, 150) / often;
        nextSeed = random(14, 60) / often;
        nextBat = random(150, 420) / often;
        nextStar = random(120, 500) / often;
    }

    int FramesPerSecond() const override {
        // Slow lights and still grass need fewer pictures.
        bool quick =
            grassPause < 0.04 || nextStar < last + 1.5 || quietMoves;
        for (const auto& guest : guests) {
            quick |= guest.kind != FireflyGuest::seed;
        }
        for (const auto& fly : flies) {
            quick |= fly.bright > 0.15f && fly.speedX * fly.speedX +
                                                   fly.speedY * fly.speedY >
                                               1400;
        }
        return quick ? 30 : 20;
    }

    void Draw(double time, const SkinView& view, SurfFrame& frame) override {
        const float step =
            static_cast<float>(std::clamp(time - last, 0.0, 0.1));
        last = time;
        if (step > 0) {
            pause += (step - pause) * 0.2f;
        }
        Ease(view, step);
        Weather(time);
        PaintGrass(time);
        Live(time, step);
        Shine(time);

        const size_t size = static_cast<size_t>(scene.width) *
                            (scene.height + scene.below);
        if (frame.pixels.size() != size) {
            frame.pixels.assign(size, 0);
        }
        frame.rows = Run({0, 0, true}, frame.pixels.data());
        for (const auto& fly : flies) {
            DrawBeetle(fly, time, frame);
        }
        for (const auto& guest : guests) {
            DrawGuest(guest, time, frame);
        }
    }

private:
    int Run(const FireflyWork& work, UINT32* pixels) {
        return (fast ? RunFireflyFast : RunFireflyAnywhere)(scene, work,
                                                            pixels);
    }

    void MakeRoom() {
        const float unit = scene.unit;
        scene.stride = (scene.width + 23) & ~7;
        const auto stride = static_cast<size_t>(scene.stride);
        for (auto& picture : scene.grass) {
            picture.assign(stride * scene.rows, 0);
        }
        for (auto& blocks : scene.tall) {
            blocks.assign(stride / 8, 0);
        }
        scene.wind.assign(static_cast<size_t>(span / kFireflyNode) + 9, 0);
        scene.mask.rows = scene.rows;
        scene.mask.stride = static_cast<int>(170 * unit) + 32;
        scene.mask.cells.assign(
            static_cast<size_t>(scene.mask.stride) * scene.rows, 0);
        scene.mask.low.assign(scene.rows, 32767);
        scene.mask.high.assign(scene.rows, -1);
        scene.planes.assign(stride * kFireflyPlanes, 0);
        scene.touched.assign(stride / 8 + 1, 0);
        for (auto* column : {&scene.calm, &scene.mist, &quietGoal, &quietSoon,
                             &grassGoal, &grassSoon, &grassCalm}) {
            column->assign(stride, 0);
        }
        for (int k = 0; k < 9; k++) {
            const float u = k / 8.0f;
            scene.share[k] = std::pow(u, 1.3f);
            scene.taper[k] =
                std::max((1 - std::pow(u, 1.6f)) * 0.5f *
                             (0.72f + 0.5f * std::min(u * 3, 1.0f)),
                         0.05f);
        }
        scene.bell.resize(kFireflyBell);
        const float end = std::exp(-9.0f);
        for (int i = 0; i < kFireflyBell; i++) {
            scene.bell[i] =
                (std::exp(-9.0f * i / kFireflyBell) - end) / (1 - end);
        }
        // An even spread of fractions, so that slow gradients show no steps.
        scene.dither.resize(kFireflyDither * kFireflyDither);
        for (int y = 0; y < kFireflyDither; y++) {
            for (int x = 0; x < kFireflyDither; x++) {
                const float value =
                    52.9829189f * std::fmod(0.06711056f * x + 0.00583715f * y,
                                            1.0f);
                scene.dither[static_cast<size_t>(y) * kFireflyDither + x] =
                    (value - std::floor(value)) * 0.98f + 0.01f;
            }
        }
    }

    // --- The taskbar ---

    void ReadView(const SkinView& view) {
        const int known = std::min<int>(static_cast<int>(view.calm.size()),
                                        scene.width);
        bool changed = false;
        float value = 0;
        for (int x = 0; x < scene.stride; x++) {
            if (x < known) {
                value = view.calm[x] > 0 ? std::min(view.calm[x], 1.0f) : 0;
            }
            changed |= quietGoal[x] != value;
            quietGoal[x] = value;
        }
        if (!changed && !places.empty()) {
            return;
        }
        quietMoves = true;
        grassGoal = quietGoal;
        FindPlaces();
    }

    // Follows the taskbar over about a second, the grass more slowly. Two
    // filters in a row, so that the change also begins softly.
    void Ease(const SkinView& view, float step) {
        ReadView(view);
        if (!quietMoves) {
            return;
        }
        const float part = 1 - std::exp(-step / 0.2f);
        const float slowly = 1 - std::exp(-step / 0.55f);
        float rest = 0;
        for (size_t x = 0; x < quietGoal.size(); x++) {
            quietSoon[x] += (quietGoal[x] - quietSoon[x]) * part;
            scene.calm[x] += (quietSoon[x] - scene.calm[x]) * part;
            grassSoon[x] += (grassGoal[x] - grassSoon[x]) * slowly;
            grassCalm[x] += (grassSoon[x] - grassCalm[x]) * slowly;
            rest = std::max(rest, std::max(std::abs(quietGoal[x] -
                                                    scene.calm[x]),
                                           std::abs(grassGoal[x] -
                                                    grassCalm[x])));
        }
        if (rest < 0.002f) {
            scene.calm = quietSoon = quietGoal;
            grassCalm = grassSoon = grassGoal;
            quietMoves = false;
        }
        grown = -1;
    }

    static float At(const std::vector<float>& column, float x, float unit) {
        return column[std::clamp(static_cast<int>(x * unit), 0,
                                 static_cast<int>(column.size()) - 1)];
    }

    // The fireflies live where there is no text, and only a few behind it.
    void FindPlaces() {
        places.clear();
        movePlaces = true;
        const float unit = scene.unit;
        auto add = [&](float from, float to, float weight) {
            if (to - from > 36) {
                places.push_back({from, to, weight});
            }
        };
        float begin = 0;
        bool open = quietGoal[0] < 0.3f;
        for (int x = 1; x <= scene.width; x++) {
            const bool now = quietGoal[x] < 0.3f;
            if (now != open || x == scene.width) {
                const float end = x / unit;
                add(begin, end, open ? 1 : 0.12f);
                begin = end;
                open = now;
            }
        }
        if (places.empty()) {
            places.push_back({0, span, 1});
        }
    }

    // --- The meadow ---

    void AddTuft(float center, float half, int count, float height) {
        const int tuft = tufts++;
        for (int i = 0; i < count; i++) {
            // Two numbers that are together close to a normal distribution.
            const float away =
                (random() + random() + random() + random() - 2) * 0.87f;
            const float beside = away;
            const float hump = std::exp(-beside * beside * 0.9f);
            const float k = random();
            AddBlade(center + half * away,
                     height * (0.35f + 0.65f * hump) * (0.45f + 0.62f * k),
                     beside * 0.32f + Spread(0.12f),
                     Spread(0.5f) + (away > 0 ? 0.15f : -0.15f),
                     random(1.0f, 2.3f) * (0.75f + 0.3f * k), tuft);
        }
    }

    float Spread(float size) {
        return (random() + random() + random() + random() - 2) * 1.73f * size;
    }

    void AddBlade(float x,
                  float height,
                  float lean,
                  float bend,
                  float width,
                  int tuft,
                  float least = 0) {
        FireflyBlade blade = {};
        blade.x = x;
        blade.height = height;
        blade.lean = lean;
        blade.bend = bend;
        blade.width = width;
        blade.tuft = tuft;
        const float depth = std::max(random(), least);
        blade.front = depth >= 0.45f;
        if (!blade.front) {
            blade.height *= 1.12f;
            blade.width *= 0.75f;
        }
        blade.phase = random();
        blade.thin = random();
        blade.tone = static_cast<BYTE>(90 + 165 * random());
        order.push_back(depth + 0.15f * random());
        scene.blades.push_back(blade);
    }

    void AddHead(float x, float height, int tuft) {
        FireflyHead head = {};
        do {
            const float pick = random();
            head.kind = pick < 0.44f ? 0 : pick < 0.76f ? 1 : 2;
        } while (head.kind == lastHead && random() < 0.7f);
        lastHead = head.kind;
        const float side = random() < 0.62f ? 1.0f : -1.0f;
        head.stem.x = x;
        head.stem.height = height;
        head.stem.lean = Spread(0.13f);
        head.stem.bend = side * (head.kind == 2 ? random(0.3f, 0.55f)
                                                : random(0.45f, 0.85f));
        head.stem.phase = random();
        head.stem.thin = 0;
        head.stem.tuft = tuft;
        head.stem.front = true;
        for (float& value : head.rough) {
            value = random();
        }
        scene.heads.push_back(head);
    }

    // An umbel that looks over the upper edge of the taskbar.
    void AddCrest(float x, int tuft) {
        // Two that cover each other cannot be told apart, so they stand apart
        // and bend to the same side.
        if (std::abs(x - lastCrest) < 36) {
            x = lastCrest + (x < lastCrest ? -36.0f : 36.0f);
        }
        lastCrest = x;
        const float room = scene.crest / scene.unit;
        AddHead(x, kFireflyRoot + room * random(0.45f, 0.68f), tuft);
        FireflyHead& head = scene.heads.back();
        head.stem.lean *= 0.6f;
        head.stem.bend = 0.5f * std::abs(head.stem.bend);
        head.kind = 2;
        head.size = random(0.75f, 1.1f);
        // As its top is farther away, or it would move faster than the rest.
        head.soft = 0.7f;
    }

    void MakeMeadow() {
        // Thick groups with lower grass at their sides, far fewer between.
        // On very wide strips they stand farther apart.
        const float wide = std::max(span / 12000, 1.0f);
        // An edge that is not the one of the screen shall not cut the heads.
        const float highest = scene.up ? 46.0f : 60.0f;
        std::vector<float> dense(static_cast<size_t>(span / 43) + 5, 0);
        float x = random(-40, 60);
        while (x < span + 30) {
            // The middle of a group rather stands where there is no text.
            float center = x + random(60, 170);
            float best = 9;
            for (int tries = 0; tries < 8; tries++) {
                const float place = x + random(40, 230);
                const float text = At(grassGoal, place, scene.unit) +
                                   0.3f * random();
                if (text < best) {
                    best = text;
                    center = place;
                }
            }
            const float height = random(37, 48);
            AddTuft(center, random(27, 42),
                    static_cast<int>(random(44, 64)), height);
            const int main = tufts - 1;
            const int heads = static_cast<int>(random(1.3f, 3.9f));
            for (int i = 0; i < heads; i++) {
                const float at = center + random(-24, 32);
                const float high = height * random(0.86f, 1.12f);
                if (scene.crest > 18 * scene.unit && random() < 0.5f) {
                    AddCrest(at, main);
                } else {
                    AddHead(at, std::min(high, highest), main);
                }
            }
            if (scene.up) {
                // Some long blades. They end below the edge as well, their
                // thin tips would seem to be scratches on a window.
                const int blades = static_cast<int>(random(1, 4));
                for (int i = 0; i < blades; i++) {
                    const float side = random() < 0.5f ? -1.0f : 1.0f;
                    AddBlade(center + side * random(2, 26), random(47, 55),
                             side * random(0.02f, 0.12f),
                             side * random(0.4f, 0.8f), random(2.6f, 3.6f),
                             main, 0.45f);
                }
            }
            for (float side : {-1.0f, 1.0f}) {
                const float pick = random();
                if (pick < 0.85f) {
                    AddTuft(center + side * random(52, 76), random(28, 46),
                            static_cast<int>(random(26, 46)),
                            random(20, 36));
                }
                if (pick < 0.3f) {
                    AddHead(center + side * random(56, 80), random(30, 38),
                            tufts - 1);
                }
            }
            const float next = center + random(210, 390) * wide;
            for (float low = center + random(110, 150); low < next - 90;
                 low += random(80, 140)) {
                AddTuft(low, random(26, 60), static_cast<int>(random(14, 26)),
                        random(12, 24));
                if (random() < 0.16f) {
                    AddHead(low, random(26, 36), tufts - 1);
                }
            }
            x = next - 130;
        }
        const int lawn = static_cast<int>(span / 15 / wide);
        for (int i = 0; i < lawn; i++) {
            AddBlade(random(-10, span + 10), random(5, 12), Spread(0.25f),
                     Spread(0.5f), random(0.9f, 1.7f), -1);
        }

        std::vector<int> place(scene.blades.size());
        for (size_t i = 0; i < place.size(); i++) {
            place[i] = static_cast<int>(i);
        }
        std::sort(place.begin(), place.end(), [&](int a, int b) {
            return order[a] < order[b];
        });
        std::vector<FireflyBlade> sorted;
        sorted.reserve(place.size());
        for (int i : place) {
            sorted.push_back(scene.blades[i]);
        }
        scene.blades = std::move(sorted);
        order = {};

        // The air is damp where much grass stands.
        for (const auto& blade : scene.blades) {
            const float at = std::clamp(blade.x / 43 + 0.5f, 0.0f,
                                        static_cast<float>(dense.size() - 2));
            const int cell = static_cast<int>(at);
            dense[cell] += 1 - (at - cell);
            dense[cell + 1] += at - cell;
        }
        for (int column = 0; column < scene.stride; column++) {
            const float at = std::clamp(
                (column + 0.5f) / scene.unit / 43 + 0.5f, 1.0f,
                static_cast<float>(dense.size() - 2) - 0.001f);
            const int cell = static_cast<int>(at);
            const float part = at - cell;
            auto even = [&](int k) {
                const int most = static_cast<int>(dense.size()) - 1;
                return 0.25f * dense[std::clamp(k - 1, 0, most)] +
                       0.5f * dense[std::clamp(k, 0, most)] +
                       0.25f * dense[std::clamp(k + 1, 0, most)];
            };
            const float smooth = part * part * (3 - 2 * part);
            scene.mist[column] =
                0.35f + 0.4f * std::min(FireflyMix(even(cell), even(cell + 1),
                                                   smooth) /
                                            60,
                                        1.0f);
        }
    }

    // How high everything stands now. It grows and droops a little over many
    // minutes and makes room where text comes.
    void Grow(double time) {
        grown = time;
        const float most = kFireflyRoot - 11 + scene.crest / scene.unit;
        auto height = [&](FireflyBlade& blade) {
            const float calm = At(grassCalm, blade.x, scene.unit);
            const float life =
                0.88f + 0.22f * FireflyNoise(rows + 1000 + blade.tuft,
                                             time / 280);
            const float full = blade.height * life;
            blade.tall = FireflyMix(full, std::min(full, 26.0f) * 0.7f, calm);
            if (scene.up) {
                // Room for an umbel, or it would be cut off there.
                blade.tall = std::min(blade.tall, most);
            }
            return calm;
        };
        for (auto& blade : scene.blades) {
            const float calm = height(blade);
            if (blade.thin < 0.4f) {
                blade.tall *= 1 - SurfStep(0.42f, 0.85f, calm);
            }
        }
        for (auto& head : scene.heads) {
            const float calm = height(head.stem);
            head.full = 1 - SurfStep(0.35f, 0.75f, calm);
            head.stem.tall *= FireflyMix(0.6f, 1, head.full);
        }
    }

    // --- The wind ---

    void AddGust(double start) {
        FireflyGust gust = {};
        gust.start = start;
        gust.side = random() < 0.8f ? prevailing : -prevailing;
        gust.strength =
            windy * (random() < 0.35f ? random(0.8f, 1.15f)
                                      : random(0.45f, 0.8f));
        gust.speed = random(320, 620);
        gust.rise = random(1.1f, 2.2f);
        gust.hold = random(0.6f, 6);
        gust.fall = random(2.4f, 4.5f);
        gust.phase = random(0, kFireflyTau);
        gust.swell = random(1.2f, 2.0f);
        gusts.push_back(gust);
    }

    void Weather(double time) {
        std::erase_if(gusts, [&](const FireflyGust& gust) {
            return time > gust.start + 1 + (span + 120) / gust.speed +
                              gust.rise + gust.hold + gust.fall;
        });
        // Always some seconds ahead, because the grass is painted ahead.
        if (time >= nextGust && gusts.size() < 12) {
            AddGust(time + 1);
            // Several may follow each other, or none for a while.
            const float pick = random();
            nextGust = time + (pick < 0.45f   ? random(3, 6)
                               : pick < 0.85f ? random(7, 15)
                                              : random(18, 40)) /
                                  often;
        }
        if (time >= nextWindy) {
            windy = random() < 0.25f ? random(0.3f, 0.5f) : random(0.65f, 1);
            nextWindy = time + random(60, 200) / often;
        }
        if (time >= nextTurn) {
            prevailing = -prevailing;
            nextTurn = time + random(150, 500);
        }
    }

    float WindAt(float x, double time) const {
        float wind = 0.11f * (FireflyNoise(rows + 1, time / 3.4 - x / 620.0) *
                                  2 -
                              1);
        for (const auto& gust : gusts) {
            const float way = gust.side > 0 ? x + 60 : span + 60 - x;
            const float age =
                static_cast<float>(time - gust.start) - way / gust.speed;
            const float all = gust.rise + gust.hold + gust.fall;
            if (age <= 0 || age >= all) {
                continue;
            }
            // Swells run through the meadow as long as it blows.
            const float swell =
                0.6f +
                0.4f * std::sin(age * gust.swell + gust.phase +
                                0.8f * std::sin(x * 0.007f + gust.phase));
            const float small =
                0.86f + 0.14f * std::sin(age * 3.7f + x * 0.021f +
                                         2 * gust.phase);
            wind += gust.side * gust.strength *
                    SurfStep(0, gust.rise, age) *
                    SurfStep(all, gust.rise + gust.hold, age) * swell * small;
        }
        // Strong ones together do not lay the grass flat.
        return wind / (1 + 0.35f * std::abs(wind));
    }

    static float Tremble(double time) {
        return static_cast<float>(std::fmod(time * 0.364, 1.0));
    }

    static float Quiver(double time) {
        return static_cast<float>(std::fmod(time * 1.13, 1.0));
    }

    // Prepares the wind of a moment. Returns the fastest change since the
    // moment before, in units per second at the top of high grass.
    float Blow(double time, double before) {
        const auto between =
            static_cast<float>(std::max(time - before, 0.01));
        float most = 0;
        float strong = 0;
        for (size_t k = 0; k < scene.wind.size(); k++) {
            const float wind =
                WindAt((static_cast<float>(k) - 3) * kFireflyNode, time);
            most = std::max(most, std::abs(wind - scene.wind[k]));
            strong = std::max(strong, std::abs(wind));
            scene.wind[k] = wind;
        }
        scene.tremble = Tremble(time);
        scene.quiver = Quiver(time);
        return 26 * most / between + 2.4f + 11 * strong;
    }

    int GrassWork() const {
        return static_cast<int>(scene.blades.size() + scene.heads.size());
    }

    void ClearNext() {
        auto& picture = scene.grass[scene.next];
        std::fill(picture.begin(), picture.end(), 0);
        auto& tall = scene.tall[scene.next];
        std::fill(tall.begin(), tall.end(), 0);
    }

    void PaintWhole(int picture, double time) {
        scene.next = picture;
        ClearNext();
        Blow(time, time - 1);
        Run({0, GrassWork(), false}, nullptr);
    }

    void StartGrass(double time) {
        olderTime = time;
        newerTime = time + 0.04;
        scene.older = 0;
        scene.newer = 1;
        PaintWhole(0, olderTime);
        PaintWhole(1, newerTime);
        scene.next = 2;
        BeginNext(0.04);
    }

    void BeginNext(double pause) {
        ClearNext();
        nextTime = newerTime + pause;
        const float speed = Blow(nextTime, newerTime) * scene.unit;
        // The next one comes before anything has moved a whole pixel.
        grassPause = std::clamp(0.75 / std::max(speed, 0.1f), 1 / 30.0, 0.15);
        painted = 0;
    }

    void PaintGrass(double time) {
        if (quietMoves || time > grown + 5 || time < grown) {
            Grow(time);
        }
        const int work = GrassWork();
        if (time > nextTime + 0.2 || time < olderTime) {
            StartGrass(time);
        } else if (time >= newerTime) {
            Run({painted, work, false}, nullptr);
            const int free = scene.older;
            scene.older = scene.newer;
            scene.newer = scene.next;
            scene.next = free;
            olderTime = newerTime;
            newerTime = nextTime;
            // A frame that comes late shows the newer one as it is.
            BeginNext(grassPause + std::max(time - newerTime, 0.0));
        }
        // Each frame does its part of the next picture.
        const double part = (time + pause - olderTime) /
                            std::max(newerTime - olderTime, 1e-3);
        const int to = static_cast<int>(work * std::clamp(part, 0.0, 1.0));
        if (to > painted) {
            Run({painted, to, false}, nullptr);
            painted = to;
        }
        scene.blend = static_cast<int>(
            256 * std::clamp((time - olderTime) /
                                 std::max(newerTime - olderTime, 1e-3),
                             0.0, 1.0));
    }

    const FireflyBlade& Blade(int index) const {
        const int blades = static_cast<int>(scene.blades.size());
        return index < blades ? scene.blades[index]
                              : scene.heads[index - blades].stem;
    }

    // Where a blade is at some height of it, 0 to 1.
    FireflyPoint OnBlade(int index, float place, double time) const {
        const FireflyBlade& blade = Blade(index);
        const int blades = static_cast<int>(scene.blades.size());
        const float soft = index < blades ? 0.5f + blade.tall / 45
                                          : scene.heads[index - blades].soft;
        const float bend = FireflySway(blade, soft, WindAt(blade.x, time),
                                       Tremble(time), Quiver(time));
        FireflyPoint point = {blade.x, kFireflyRoot};
        const float step = blade.tall * place / 6;
        for (int k = 0; k < 6; k++) {
            const float u = (k + 0.5f) / 6 * place;
            const float angle = blade.lean + bend * std::pow(u, 1.3f);
            point.x += std::sin(angle) * step;
            point.y -= std::cos(angle) * step;
        }
        return point;
    }

    // --- The fireflies ---

    // As many as the mood asks for, more where there is more room.
    int Wanted() const {
        float room = 0;
        for (const auto& place : places) {
            room += (place.to - place.from) * place.weight;
        }
        const float part = std::pow(std::min(room, 9000.0f) / 1000, 0.8f);
        return std::clamp(
            static_cast<int>(crowd * std::sqrt(often) * part + 0.5f), 1, 64);
    }

    // A place to live, far from the others if possible.
    FireflyPoint FindHome(float around, float reach) {
        FireflyPoint best = {span * 0.5f, 34};
        float bestValue = -1e9f;
        float all = 0;
        for (const auto& place : places) {
            all += (place.to - place.from) * place.weight;
        }
        for (int tries = 0; tries < 14; tries++) {
            float at = random() * all;
            FireflyPlace chosen = places.back();
            for (const auto& place : places) {
                at -= (place.to - place.from) * place.weight;
                if (at <= 0) {
                    chosen = place;
                    break;
                }
            }
            const float edge =
                std::min((chosen.to - chosen.from) * 0.2f, 24.0f);
            const FireflyPoint home = {
                random(chosen.from + edge, chosen.to - edge), random(16, 43)};
            float value = random(0, 40);
            for (const auto& fly : flies) {
                value -= 60 * std::max(1 - std::abs(fly.homeX - home.x) / 130,
                                       0.0f);
            }
            value -= std::max(std::abs(home.x - around) - reach, 0.0f) * 0.4f;
            if (value > bestValue) {
                bestValue = value;
                best = home;
            }
        }
        return best;
    }

    void NewBreath(FireflyFly& fly) {
        fly.pace = random(0.25f, 0.38f);
        fly.rise = random(0.24f, 0.36f);
        fly.rest = random() < 0.25f ? random(0.4f, 3) : 0;
    }

    void AddFly(double time, bool atOnce) {
        FireflyFly fly = {};
        fly.row = rows + 100000 + 8 * ++born;
        const FireflyPoint home = FindHome(0, 1e9f);
        fly.homeX = home.x;
        fly.homeY = home.y;
        fly.x = home.x + random(-30, 30);
        fly.y = std::clamp(home.y + random(-8, 8), 12.0f, 50.0f);
        fly.frontGoal = fly.front = random() < 0.55f ? 1.0f : 0.0f;
        fly.size = random(0.55f, 0.75f) + 0.25f * fly.front;
        NewBreath(fly);
        fly.until = time + random(4, 18);
        fly.phase = atOnce ? random() : 0;
        fly.shown = atOnce ? 1.0f : 0.0f;
        if (atOnce) {
            fly.rest = 0;
            fly.speedX = random(-14, 14);
            fly.speedY = random(-6, 6);
            if (random() < 0.2f && FindBlade(fly)) {
                Sit(fly, time);
                const FireflyPoint at = OnBlade(fly.blade, fly.place, time);
                fly.x = at.x;
                fly.y = at.y;
                fly.slip = {};
                fly.front = 1;
            }
        }
        for (int i = 0; i < FireflyFly::kPast; i++) {
            fly.past[i] = {fly.x, fly.y};
            fly.pastTime[i] = time - 0.04 * (FireflyFly::kPast - 1 - i);
        }
        fly.newest = FireflyFly::kPast - 1;
        flies.push_back(fly);
    }

    static FireflyPoint Past(const FireflyFly& fly, double time) {
        int at = fly.newest;
        FireflyPoint later = fly.past[at];
        double laterTime = fly.pastTime[at];
        for (int k = 1; k < FireflyFly::kPast && time < laterTime; k++) {
            at = at == 0 ? FireflyFly::kPast - 1 : at - 1;
            const FireflyPoint point = fly.past[at];
            if (fly.pastTime[at] <= time) {
                const auto part = static_cast<float>(
                    (time - fly.pastTime[at]) /
                    std::max(laterTime - fly.pastTime[at], 1e-6));
                return {FireflyMix(point.x, later.x, part),
                        FireflyMix(point.y, later.y, part)};
            }
            later = point;
            laterTime = fly.pastTime[at];
        }
        return later;
    }

    // --- What a firefly does ---

    // A high blade or a seed head close by, where nobody sits.
    bool FindBlade(FireflyFly& fly) {
        const int blades = static_cast<int>(scene.blades.size());
        const int heads = static_cast<int>(scene.heads.size());
        for (int tries = 0; tries < 80; tries++) {
            const bool head = heads > 0 && random() < 0.25f;
            const int index =
                head ? blades + std::min(static_cast<int>(random() * heads),
                                         heads - 1)
                     : std::min(static_cast<int>(random() * blades),
                                blades - 1);
            if (index < 0) {
                return false;
            }
            const FireflyBlade& blade = Blade(index);
            if (!blade.front || blade.tall < 17 ||
                std::abs(blade.x - fly.x) > 190 || blade.x < 6 ||
                blade.x > span - 6 ||
                At(grassGoal, blade.x, scene.unit) > 0.45f) {
                continue;
            }
            bool taken = false;
            for (const auto& other : flies) {
                taken |= other.way == FireflyFly::perch &&
                         std::abs(Blade(other.blade).x - blade.x) < 14;
            }
            if (taken) {
                continue;
            }
            fly.blade = index;
            fly.place = head ? random(0.86f, 1.0f) : random(0.6f, 0.92f);
            return true;
        }
        return false;
    }

    void Sit(FireflyFly& fly, double time) {
        fly.way = FireflyFly::perch;
        fly.settled = true;
        fly.frontGoal = 1;
        fly.until = time + random(6, 22);
    }

    void Wander(FireflyFly& fly, double time) {
        fly.way = FireflyFly::wander;
        fly.settled = false;
        // Mostly not far, sometimes to another part of the meadow.
        const FireflyPoint home =
            FindHome(fly.x, random() < 0.75f ? 130.0f : 1500.0f);
        fly.homeX = home.x;
        fly.homeY = home.y;
        fly.until = time + random(7, 24);
        if (random() < 0.4f) {
            fly.frontGoal = random() < 0.5f ? 1.0f : 0.0f;
        }
    }

    FireflyFly* Find(UINT32 row) {
        for (auto& fly : flies) {
            if (fly.row == row) {
                return &fly;
            }
        }
        return nullptr;
    }

    void Decide(FireflyFly& fly, double time) {
        if (fly.settled) {
            // Off it goes.
            fly.speedY -= 16;
            fly.speedX += random(-12, 12);
            Wander(fly, time);
            return;
        }
        const float pick = random();
        if (fly.way == FireflyFly::wander && pick < 0.3f && FindBlade(fly)) {
            fly.way = FireflyFly::perch;
            fly.frontGoal = 1;
            fly.until = time + 14;
            return;
        }
        if (fly.way == FireflyFly::wander && pick > 0.86f) {
            for (const auto& other : flies) {
                if (other.row != fly.row && !other.leaving &&
                    other.way == FireflyFly::wander &&
                    std::abs(other.x - fly.x) < 170) {
                    fly.way = FireflyFly::follow;
                    fly.leader = other.row;
                    fly.behind = random(0.6f, 1.0f);
                    fly.until = time + random(7, 16);
                    return;
                }
            }
        }
        Wander(fly, time);
    }

    // One of them leaves the taskbar for some seconds.
    void Dive(double time) {
        const float deep = scene.below / scene.unit - 15;
        FireflyFly* best = nullptr;
        float bestValue = 0.05f;
        for (auto& fly : flies) {
            if (fly.way == FireflyFly::wander && !fly.leaving &&
                fly.shown > 0.9f) {
                const float value =
                    (1.2f - At(scene.calm, fly.x, scene.unit)) *
                    (0.4f + fly.size) * random(0.6f, 1.0f);
                if (value > bestValue) {
                    bestValue = value;
                    best = &fly;
                }
            }
        }
        if (!best || deep < 9) {
            nextDive = time + random(4, 12) / often;
            return;
        }
        FireflyFly& fly = *best;
        fly.way = FireflyFly::dive;
        fly.next = 0;
        fly.frontGoal = 1;
        const float side = fly.x < 160          ? 1.0f
                           : fly.x > span - 160 ? -1.0f
                           : random() < 0.5f    ? 1.0f
                                                : -1.0f;
        if (scene.up) {
            Rise(fly, side, std::min(deep, random(22, 62)));
            fly.until = time + 50;
            nextDive = time + (random() < 0.3f ? random(3, 8)
                                               : random(12, 36)) /
                                  often;
            return;
        }
        fly.points = 6;
        fly.until = time + 26;
        const float depth = 60 + std::min(deep, random(13, 29));
        const float wide = random(0.8f, 1.35f);
        const float back = random(-0.3f, 1.3f);
        fly.path[0] = {fly.x + side * 26 * wide, 38 + random(-6, 4)};
        fly.path[1] = {fly.x + side * 58 * wide, 60 + (depth - 60) * 0.5f};
        fly.path[2] = {fly.x + side * 88 * wide, depth};
        fly.path[3] = {fly.x + side * (88 + 20 * back) * wide,
                       60 + (depth - 60) * random(0.5f, 0.9f)};
        fly.path[4] = {fly.x + side * (70 + 60 * back) * wide, 52};
        fly.path[5] = {fly.x + side * (52 + 90 * back) * wide, random(20, 32)};
        nextDive = time + (random() < 0.3f ? random(9, 16)
                                           : random(16, 48)) /
                              often;
    }

    // Up is their natural way: it looks around over the windows for a while,
    // then it comes home or goes out there.
    void Rise(FireflyFly& fly, float side, float high) {
        fly.points = 0;
        float x = fly.x;
        auto add = [&](float along, float y) {
            x = std::clamp(x + side * along, 20.0f, std::max(span - 20, 20.0f));
            fly.path[fly.points++] = {x, y};
        };
        add(random(8, 26), 12);
        add(random(4, 30), -0.5f * high);
        const int turns = static_cast<int>(random(2, 4.99f));
        for (int i = 0; i < turns; i++) {
            add(random(-16, 48), -high * random(0.45f, 1));
        }
        fly.out = random() < 0.4f;
        if (fly.out) {
            add(80, -high * random(0.6f, 1));
        } else {
            add(random(10, 40), 4);
            add(random(8, 40), random(20, 34));
        }
    }

    void Move(FireflyFly& fly, double time, float step) {
        if (time >= fly.until && !(fly.leaving && fly.settled)) {
            Decide(fly, time);
        }
        const float wind = WindAt(fly.x, time);
        const float beforeX = fly.x;
        const float beforeY = fly.y;
        // It never flies straight.
        const float swingX = FireflyNoise(fly.row, time / 1.7) * 2 - 1;
        const float swingY = FireflyNoise(fly.row + 1, time / 1.3) * 2 - 1;
        float goalX = 40 * swingX + 13 * wind;
        float goalY = 25 * swingY;
        float quick = 0.38f;  // seconds to turn
        if (fly.way == FireflyFly::perch) {
            const FireflyPoint at = OnBlade(fly.blade, fly.place, time);
            if (fly.settled) {
                const float left = std::exp(-step / 0.35f);
                fly.slip.x *= left;
                fly.slip.y *= left;
                fly.x = at.x + fly.slip.x;
                fly.y = at.y + fly.slip.y;
                if (step > 0) {
                    fly.speedX = std::clamp((fly.x - beforeX) / step, -20.0f,
                                            20.0f);
                    fly.speedY = std::clamp((fly.y - beforeY) / step, -20.0f,
                                            20.0f);
                }
                if (Blade(fly.blade).tall < 12) {
                    fly.until = std::min(fly.until, time);
                }
                return;
            }
            const float dx = at.x - fly.x;
            const float dy = at.y - fly.y;
            const float away = std::sqrt(dx * dx + dy * dy);
            if (away < 1.6f) {
                Sit(fly, time);
                fly.slip = {-dx, -dy};
                return;
            }
            const float speed = std::min(away * 1.5f + 4, 32.0f) / away;
            const float free = SurfStep(6, 60, away);
            goalX = goalX * free + dx * speed;
            goalY = goalY * free * 0.7f + dy * speed;
            quick = 0.16f + 0.2f * free;
        } else if (fly.way == FireflyFly::follow) {
            const FireflyFly* leader = Find(fly.leader);
            if (!leader || leader->leaving ||
                leader->way != FireflyFly::wander) {
                Wander(fly, time);
            } else {
                const FireflyPoint at = Past(*leader, time - fly.behind);
                goalX = goalX * 0.2f +
                        std::clamp((at.x - fly.x) * 1.7f, -40.0f, 40.0f);
                goalY = goalY * 0.2f +
                        std::clamp((at.y - fly.y) * 1.7f, -30.0f, 30.0f);
                quick = 0.25f;
            }
        } else if (fly.way == FireflyFly::dive) {
            const FireflyPoint at = fly.path[fly.next];
            const float dx = at.x - fly.x;
            const float dy = at.y - fly.y;
            const float away = std::max(std::sqrt(dx * dx + dy * dy), 1.0f);
            // Over the windows above it takes its time.
            const float speed =
                (scene.up && fly.y < 0 ? 17 + 7 * swingX : 24 + 5 * swingX) /
                away;
            goalX = goalX * 0.25f + dx * speed;
            goalY = goalY * 0.35f + dy * speed;
            quick = 0.42f;
            if (away < 11) {
                fly.next++;
                fly.leaving |= fly.out && fly.next == fly.points - 1;
                if (fly.next == fly.points) {
                    Wander(fly, time);
                }
            }
        } else {
            goalX += std::clamp((fly.homeX - fly.x) * 0.4f, -30.0f, 30.0f);
            goalY += std::clamp((fly.homeY - fly.y) * 0.9f, -18.0f, 18.0f);
        }
        if (fly.way != FireflyFly::dive) {
            goalY += 2.5f * std::max(9 - fly.y, 0.0f) -
                     2.5f * std::max(fly.y - 49, 0.0f);
        }
        const float slow =
            40 / std::max(std::sqrt(goalX * goalX + goalY * goalY), 40.0f);
        goalX *= slow;
        goalY *= slow;
        const float part = 1 - std::exp(-step / quick);
        fly.speedX += (goalX - fly.speedX) * part;
        fly.speedY += (goalY - fly.speedY) * part;
        fly.x = std::clamp(fly.x + fly.speedX * step, -60.0f, span + 60);
        fly.y += fly.speedY * step;
    }

    // Only while it is dark a breath may be another one than before.
    void Breathe(FireflyFly& fly, double time, float step) {
        float rate = fly.pace;
        const float with =
            time < rhythmEnd
                ? SurfStep(rhythmReach, rhythmReach * 0.7f,
                           std::abs(fly.x - rhythmX)) *
                      static_cast<float>(
                          std::clamp((time - rhythmStart) / 3, 0.0, 1.0))
                : 0;
        if (with > 0) {
            // It listens to the others until all are in step.
            const float late = (static_cast<float>(fly.row / 8 % 9) - 4) / 80;
            float ahead = rhythmPhase - rhythmRun * (fly.x - rhythmX) - late -
                          fly.phase;
            ahead -= std::floor(ahead + 0.5f);
            rate = FireflyMix(rate, rhythmPace, with) +
                   with * 0.3f * std::sin(kFireflyTau * ahead);
            rate = std::max(rate, 0.06f);
        }
        if (fly.rest > 0) {
            fly.rest -= step * (1 + 8 * with);
        } else {
            fly.phase += rate * step;
            if (fly.phase >= 1) {
                fly.phase = 0;
                NewBreath(fly);
                fly.rest *= 1 - with;
            }
        }
        fly.shown = std::clamp(fly.shown + (fly.leaving ? -step : step) / 2.5f,
                               0.0f, 1.0f);
        const float steady = fly.way != FireflyFly::dive ? 0.0f
                             : scene.up                  ? 0.7f
                                                         : 1.0f;
        fly.steady += (steady - fly.steady) *
                      (1 - std::exp(-step / 0.7f));
        fly.front += (fly.frontGoal - fly.front) * (1 - std::exp(-step / 0.5f));

        const float breath = SurfStep(0, fly.rise, fly.phase) *
                             SurfStep(0.86f, fly.rise + 0.02f, fly.phase);
        const float slow = static_cast<float>(std::fmod(time / 1.5, 1.0));
        const float lamp =
            std::max(0.1f + 0.9f * breath,
                     fly.steady * (0.88f + 0.12f * std::sin(kFireflyTau * slow +
                                                            fly.row % 7)));
        const float text = At(scene.calm, fly.x, scene.unit) *
                           SurfStep(66, 56, scene.Far(fly.y));
        fly.bright = lamp * SurfStep(0, 1, fly.shown) * (1 - 0.6f * text);

        const float speed =
            std::sqrt(fly.speedX * fly.speedX + fly.speedY * fly.speedY);
        const float turn = 1 - std::exp(-step / 0.15f);
        if (fly.settled && scene.up) {
            // Over the windows it is seen how it sits: head up on the stem.
            fly.headX -= fly.headX * turn;
            fly.headY += (-1 - fly.headY) * turn;
        } else if (speed > 2 && !fly.settled) {
            fly.headX += (fly.speedX / speed - fly.headX) * turn;
            fly.headY += (fly.speedY / speed - fly.headY) * turn;
        }
        if (time > fly.pastTime[fly.newest]) {
            fly.newest = (fly.newest + 1) % FireflyFly::kPast;
            fly.pastTime[fly.newest] = time;
        }
        fly.past[fly.newest] = {fly.x, fly.y};
    }

    void Live(double time, float step) {
        if (time >= nextCrowd) {
            const float pick = random();
            crowd = pick < 0.2f    ? random(2, 3.4f)
                    : pick < 0.7f ? random(10, 18)
                                  : random(19, 29);
            nextCrowd =
                time + (crowd < 4 ? random(35, 80) : random(70, 200)) / often;
        }
        if (time >= nextJoin) {
            // They come and go one by one.
            nextJoin = time + random(0.5f, 2.4f);
            const int wanted = Wanted();
            int here = 0;
            for (const auto& fly : flies) {
                here += !fly.leaving;
            }
            if (here < wanted && flies.size() < 80) {
                AddFly(time, false);
            } else if (here > wanted) {
                auto& fly = flies[std::min(
                    static_cast<size_t>(random() * flies.size()),
                    flies.size() - 1)];
                fly.leaving |= fly.way != FireflyFly::dive;
            }
        }
        if (time >= nextDive) {
            Dive(time);
        }
        if (time >= nextRhythm && !flies.empty()) {
            const auto& fly = flies[std::min(
                static_cast<size_t>(random() * flies.size()),
                flies.size() - 1)];
            rhythmX = fly.x;
            rhythmReach =
                random() < 0.6f ? random(160, 330) : random(500, 1400);
            rhythmRun = random() < 0.45f ? random(-1, 1) / 420 : 0;
            rhythmPace = random(0.3f, 0.42f);
            rhythmPhase = fly.phase;
            rhythmStart = time;
            rhythmEnd = time + random(16, 38);
            nextRhythm = rhythmEnd + random(35, 170) / often;
        }
        rhythmPhase += rhythmPace * step;
        rhythmPhase -= std::floor(rhythmPhase);
        if (movePlaces) {
            // Where text has come they do not stay.
            movePlaces = false;
            for (auto& fly : flies) {
                const float home = fly.way == FireflyFly::perch
                                       ? Blade(fly.blade).x
                                       : fly.homeX;
                if (At(quietGoal, home, scene.unit) > 0.5f) {
                    fly.until = std::min<double>(fly.until,
                                                 time + random(0.2f, 3));
                }
            }
        }
        for (auto& fly : flies) {
            Move(fly, time, step);
            Breathe(fly, time, step);
        }
        std::erase_if(flies, [](const FireflyFly& fly) {
            return fly.leaving && fly.shown <= 0;
        });
        Invite(time);
        MoveGuests(time, step);
    }

    // --- Their light ---

    void AddDab(FireflyPlane plane,
                float x,
                float y,
                float radius,
                float power,
                float spill) {
        const float unit = scene.unit;
        const float middle = scene.Far(y) * unit;
        const float reach = std::max(3 * radius * unit, 1.5f);
        const int total = scene.height + scene.below;
        FireflyDab dab = {};
        const int from = std::max(
            static_cast<int>(std::floor(x * unit - reach)), 0) & ~7;
        const int to = std::min(static_cast<int>(std::ceil(x * unit + reach)),
                                scene.width);
        dab.top = std::max(static_cast<int>(std::floor(middle - reach)), 0);
        dab.bottom = std::min(static_cast<int>(std::ceil(middle + reach)),
                              plane == kFireflyOnGrass ? scene.rows
                              : spill > 0              ? total
                                                       : scene.height);
        if (power < 0.002f || to <= from || dab.bottom <= dab.top) {
            return;
        }
        dab.plane = plane;
        dab.from = from;
        dab.count = (to - from + 7) & ~7;
        dab.offset = static_cast<int>(scene.pool.size());
        dab.y = middle;
        dab.narrow = 3 / reach;
        dab.power = power;
        dab.spill = spill;
        scene.pool.resize(scene.pool.size() + dab.count);
        scene.pool[dab.offset] = x * unit;
        scene.dabs.push_back(dab);
    }

    float Spill(float y) const {
        return SurfStep(48, 59, scene.Far(y));
    }

    void Shine(double time) {
        scene.dabs.clear();
        scene.pool.clear();
        scene.shown = scene.height;
        if (scene.up) {
            for (const auto& guest : guests) {
                const int to = static_cast<int>(
                    std::ceil(scene.Far(guest.y - 9) * scene.unit));
                scene.shown =
                    std::max(scene.shown, std::min(to, scene.rows));
            }
        }
        for (const auto& fly : flies) {
            const float b = fly.bright;
            const float size = fly.size;
            // A light close to the edge also falls on the windows there.
            const float spill = Spill(fly.y);
            AddDab(kFireflyOnGrass, fly.x, fly.y,
                   kFireflyLight * (0.7f + 0.3f * size), b * size, 1);
            AddDab(kFireflyAround, fly.x, fly.y,
                   kFireflyHalo * (0.6f + 0.4f * size), 0.34f * b * size,
                   spill);
            for (int side = 0; side < 2; side++) {
                const float part = side ? fly.front : 1 - fly.front;
                if (part < 0.01f) {
                    continue;
                }
                const FireflyPlane warm =
                    side ? kFireflyWarmFront : kFireflyWarmBack;
                AddDab(warm, fly.x, fly.y,
                       kFireflyInner * (0.6f + 0.4f * size), 0.62f * b * part,
                       spill);
                AddDab(side ? kFireflyLampFront : kFireflyLampBack, fly.x,
                       fly.y, kFireflyCore * (0.55f + 0.45f * size),
                       1.25f * std::pow(b, 0.7f) * part, spill);
                for (int j = 1; j <= kFireflyTraces; j++) {
                    const FireflyPoint at =
                        Past(fly, time - kFireflyTraceStep * j);
                    AddDab(warm, at.x, at.y, kFireflyTrace,
                           0.16f * b * part *
                               (1 - j / (kFireflyTraces + 1.0f)),
                           Spill(at.y));
                }
            }
        }
    }

    // The small dark body before its lamp, to be seen over a bright window.
    void DrawBeetle(const FireflyFly& fly, double time, SurfFrame& frame) {
        const float level = scene.Far(fly.y);
        const float shown = SurfStep(54, 66, level) * fly.front *
                            SurfClamp(fly.bright * 1.6f);
        if (shown <= 0.01f) {
            return;
        }
        const float unit = scene.unit;
        const float length = std::max(
            std::sqrt(fly.headX * fly.headX + fly.headY * fly.headY), 0.05f);
        const float ca = fly.headX / length;
        const float sa = (scene.up ? -fly.headY : fly.headY) / length;
        const float beat = static_cast<float>(std::fmod(time * 5, 1.0));
        const float wide = 2.6f + 0.5f * std::sin(kFireflyTau * beat);
        const int x0 = std::max(static_cast<int>((fly.x - 9) * unit), 0);
        const int x1 =
            std::min(static_cast<int>((fly.x + 9) * unit) + 1, scene.width);
        const int y0 = std::max(static_cast<int>((level - 9) * unit), 0);
        const int y1 =
            std::min(static_cast<int>((level + 9) * unit) + 1, frame.rows);
        for (int y = y0; y < y1; y++) {
            // As its light, or it would be cut off where the rows end.
            const float seen = shown * FireflyFade(scene, y);
            for (int x = x0; x < x1; x++) {
                const float dx = (x + 0.5f) / unit - fly.x;
                const float dy = (y + 0.5f) / unit - level;
                const float u = dx * ca + dy * sa;
                const float w = dy * ca - dx * sa;
                auto wing = [&](float side) {
                    const float a = (u - 2.2f + 0.5f * w * side) / 1.3f;
                    const float b = (w - 2.4f * side) / wide;
                    return std::sqrt(a * a + b * b);
                };
                const float alongside =
                    std::max(std::abs(u - 4) - 1.5f, 0.0f);
                const float body =
                    std::sqrt(alongside * alongside + w * w) -
                    (1.15f - 0.12f * std::max(u - 4, 0.0f));
                UINT32& pixel =
                    frame.pixels[static_cast<size_t>(y) * scene.width + x];
                const float thin =
                    SurfStep(1.15f, 0.6f, std::min(wing(1), wing(-1)));
                if (thin > 0) {
                    BlendFirefly(pixel, {0.38f, 0.52f, 0.62f},
                                 0.22f * thin * seen);
                }
                const float solid = SurfClamp(0.5f - body * unit);
                if (solid > 0) {
                    BlendFirefly(pixel, {0.08f, 0.15f, 0.24f},
                                 0.8f * solid * seen);
                }
            }
        }
    }

    // --- The guests ---

    void Invite(double time) {
        if (guests.size() > 8) {
            return;
        }
        if (time >= nextMoth) {
            nextMoth = time + random(70, 260) / often;
            FireflyGuest moth = NewGuest(FireflyGuest::moth, time);
            const FireflyPoint home = FindHome(0, 1e9f);
            const float side = random() < 0.5f ? 1.0f : -1.0f;
            moth.life = random(9, 17);
            moth.x = home.x - side * 100;
            moth.height = random(15, 30);
            moth.y = moth.height + 12;
            moth.speedX = side * random(13, 26);
            moth.size = random(1.05f, 1.35f);
            moth.power = 0.62f;
            guests.push_back(moth);
        }
        if (time >= nextSeed) {
            // The wind takes some of them along.
            const int count =
                random() < 0.55f ? 1 : static_cast<int>(random(2, 4.9f));
            nextSeed = time + random(35, 150) / often;
            int index = -1;
            for (int tries = 0; tries < 12 && !scene.heads.empty(); tries++) {
                const auto pick =
                    static_cast<int>(random() * scene.heads.size());
                if (pick < static_cast<int>(scene.heads.size()) &&
                    scene.heads[pick].full > 0.8f) {
                    index = pick + static_cast<int>(scene.blades.size());
                    break;
                }
            }
            for (int i = 0; i < count; i++) {
                FireflyGuest seed = NewGuest(FireflyGuest::seed, time);
                const FireflyPoint from =
                    index >= 0 ? OnBlade(index, 1, time)
                               : FireflyPoint{random(0, span), 30};
                seed.start = time + i * random(0.4f, 1.4f);
                seed.life = random(11, 22);
                seed.x = from.x + random(-3, 3);
                seed.y = from.y + random(-3, 3);
                // Over the windows above, too, if there is room.
                seed.height = random(12 - scene.crest / scene.unit, 34);
                seed.size = random(0.85f, 1.2f);
                seed.power = 0.6f;
                guests.push_back(seed);
            }
        }
        if (time >= nextBat) {
            nextBat = time + random(200, 560) / often;
            FireflyGuest bat = NewGuest(FireflyGuest::bat, time);
            const float side = random() < 0.5f ? 1.0f : -1.0f;
            bat.life = 1e9f;
            bat.x = side > 0 ? -20 : span + 20;
            bat.height = random(12, 20);
            bat.y = bat.height;
            bat.speedX = side * random(150, 220);
            bat.size = random(0.85f, 1.2f);
            bat.power = 0.85f;
            guests.push_back(bat);
        }
        if (time >= nextStar) {
            nextStar = time + random(200, 620) / often;
            FireflyGuest star = NewGuest(FireflyGuest::star, time);
            const float side = random() < 0.5f ? -1.0f : 1.0f;
            const float angle = random(0.1f, 0.24f);
            const float speed = random(230, 340);
            star.life = random(0.65f, 0.95f);
            star.speedX = side * speed * std::cos(angle);
            star.speedY = speed * std::sin(angle);
            star.y = random(2, 10);
            star.power = random(0.55f, 0.9f);
            const float way = star.speedX * star.life;
            float best = 9;
            for (int tries = 0; tries < 12; tries++) {
                const float at = random(0, span);
                const float text =
                    At(scene.calm, at, scene.unit) +
                    At(scene.calm, at + way * 0.5f, scene.unit) +
                    At(scene.calm, at + way, scene.unit) +
                    (at + way < 0 || at + way > span ? 1 : 0);
                if (text < best) {
                    best = text;
                    star.x = at;
                }
            }
            guests.push_back(star);
        }
    }

    FireflyGuest NewGuest(FireflyGuest::Kind kind, double time) {
        FireflyGuest guest = {};
        guest.kind = kind;
        guest.row = rows + 100000 + 8 * ++born;
        guest.start = time;
        guest.beat = random();
        return guest;
    }

    void MoveGuests(double time, float step) {
        for (auto& guest : guests) {
            if (time < guest.start || guest.kind == FireflyGuest::star) {
                continue;
            }
            const float one = FireflyNoise(guest.row, time / 0.9) * 2 - 1;
            const float two = FireflyNoise(guest.row + 1, time / 0.55) * 2 - 1;
            if (guest.kind == FireflyGuest::moth) {
                guest.beat += step * 6.4f;
                guest.x += (guest.speedX * (1 + 0.8f * one) + 30 * two) * step;
                const float goal =
                    48 * two + 30 * one + (guest.height - guest.y) * 1.2f;
                guest.speedY += (goal - guest.speedY) *
                                (1 - std::exp(-step / 0.12f));
                guest.y =
                    std::clamp(guest.y + guest.speedY * step, 4.0f, 54.0f);
                guest.tilt = 0.5f * one;
            } else if (guest.kind == FireflyGuest::seed) {
                const float wind = WindAt(guest.x, time);
                const float part = 1 - std::exp(-step / 0.8f);
                guest.speedX += (75 * wind + 6 * one - guest.speedX) * part;
                const float goal = 5 * two + (guest.height - guest.y) * 0.25f;
                guest.speedY += (goal - guest.speedY) * part;
                guest.x += guest.speedX * step;
                guest.y += guest.speedY * step;
                guest.tilt += (guest.speedX * 0.022f + 0.2f * one -
                               guest.tilt) *
                              part;
            } else {
                // It beats its wings for a while, then glides a little.
                const float beating = SurfStep(
                    0.28f, 0.42f, FireflyNoise(guest.row + 2, time / 0.6));
                guest.beat += step * (1.2f + 4.6f * beating);
                guest.x += guest.speedX * (1 + 0.3f * one) * step;
                const float goal = 50 * two + (guest.height - guest.y) * 2.4f;
                guest.speedY += (goal - guest.speedY) *
                                (1 - std::exp(-step / 0.16f));
                guest.y =
                    std::clamp(guest.y + guest.speedY * step, 5.0f, 40.0f);
                guest.tilt = std::clamp(guest.speedY * 0.006f, -0.4f, 0.4f);
            }
            guest.beat -= std::floor(guest.beat);
        }
        std::erase_if(guests, [&](const FireflyGuest& guest) {
            const bool gone = guest.x < -30 || guest.x > span + 30;
            return time > guest.start + guest.life + 0.3 ||
                   (gone && guest.kind != FireflyGuest::star);
        });
    }

    // What the grass leaves free of the sky at a pixel.
    float Open(int row, int column) const {
        const size_t at = static_cast<size_t>(row) * scene.stride + column;
        const UINT32 grass =
            scene.grass[scene.blend < 128 ? scene.older : scene.newer][at];
        return (1 - 0.8f * (grass & 0xFF) / 255) *
               (1 - 0.95f * ((grass >> 16) & 0xFF) / 255);
    }

    void Stamp(SurfFrame& frame,
               const FireflyColor& color,
               float alpha,
               bool behind) {
        CloseFireflyMask(
            scene.mask, scene.width, [&](int row, int column, float cover) {
                const float part =
                    cover * alpha * (behind ? Open(row, column) : 1);
                BlendFirefly(
                    frame.pixels[static_cast<size_t>(scene.Turn(row)) *
                                     scene.width +
                                 column],
                    color, part);
            });
    }

    // Draws a closed shape given in units around the guest.
    void Shape(const FireflyGuest& guest,
               const FireflyPoint* point,
               int count) {
        const float s = std::sin(guest.tilt);
        const float c = std::cos(guest.tilt);
        auto at = [&](int k) {
            const float x = point[k].x * guest.size;
            const float y = point[k].y * guest.size;
            return FireflyPoint{(guest.x + x * c - y * s) * scene.unit,
                                (guest.y + x * s + y * c) * scene.unit +
                                    scene.crest};
        };
        for (int k = 0; k < count; k++) {
            AddFireflyEdge(scene.mask, at(k), at(k + 1 == count ? 0 : k + 1));
        }
    }

    void DrawGuest(const FireflyGuest& guest, double time, SurfFrame& frame) {
        const float age = static_cast<float>(time - guest.start);
        if (age < 0) {
            return;
        }
        if (guest.kind == FireflyGuest::star) {
            DrawStar(guest, age, frame);
            return;
        }
        const float unit = scene.unit;
        const float text = At(scene.calm, guest.x, unit);
        const float left = (guest.x - 14 * guest.size) * unit;
        if (left > static_cast<float>(scene.width)) {
            return;
        }
        float power = guest.power;
        if (guest.kind != FireflyGuest::bat) {
            power *= SurfStep(0, 1.6f, age) *
                     SurfStep(guest.life, guest.life - 2, age) *
                     (1 - 0.65f * text);
        }
        if (power < 0.01f) {
            return;
        }
        if (guest.kind == FireflyGuest::moth) {
            DrawMoth(guest, power, left, frame);
        } else if (guest.kind == FireflyGuest::seed) {
            DrawSeed(guest, power, left, frame);
        } else {
            DrawBat(guest, power, left, frame);
        }
    }

    // How much light of the fireflies falls on a place.
    float LightAt(float x, float y) const {
        float light = 0;
        for (const auto& fly : flies) {
            const float dx = (fly.x - x) / 24;
            const float dy = (fly.y - y) / 24;
            const float away = dx * dx + dy * dy;
            if (away < 6) {
                light += fly.bright * std::exp(-away);
            }
        }
        return std::min(light, 1.0f);
    }

    void DrawMoth(const FireflyGuest& guest,
                  float power,
                  float left,
                  SurfFrame& frame) {
        // Seen from the side the wings are open and closed in turn.
        const float open =
            0.18f + 0.82f * std::abs(std::sin(kFireflyTau * 0.5f * guest.beat));
        const float lift = std::cos(kFireflyTau * guest.beat);
        const FireflyColor color =
            FireflyMix(FireflyColor{0.52f, 0.56f, 0.58f},
                       FireflyColor{0.36f, 0.78f, 0.95f},
                       LightAt(guest.x, guest.y));
        OpenFireflyMask(scene.mask, left);
        for (float side : {-1.0f, 1.0f}) {
            const float w = side * open;
            const FireflyPoint upper[] = {{0, -0.6f},
                                          {1.9f * w, -2.9f - 0.5f * lift},
                                          {3.7f * w, -2.3f - 0.8f * lift},
                                          {2.9f * w, -0.2f},
                                          {0, 0.5f}};
            const FireflyPoint lower[] = {{0, 0.1f},
                                          {2.5f * w, 0.0f},
                                          {2.3f * w, 1.7f + 0.3f * lift},
                                          {0.9f * w, 2.0f},
                                          {0, 1.0f}};
            // Both sides go round the same way, or they would cancel.
            if (side > 0) {
                Shape(guest, upper, 5);
                Shape(guest, lower, 5);
            } else {
                Turned(guest, upper, 5);
                Turned(guest, lower, 5);
            }
        }
        Stamp(frame, color, power, false);
        OpenFireflyMask(scene.mask, left);
        const FireflyPoint body[] = {
            {-0.35f, -1.3f}, {0.35f, -1.3f}, {0.42f, 1.5f}, {-0.42f, 1.5f}};
        Shape(guest, body, 4);
        Stamp(frame, {0.24f, 0.28f, 0.32f}, power, false);
    }

    void Turned(const FireflyGuest& guest,
                const FireflyPoint* point,
                int count) {
        FireflyPoint other[12];
        for (int k = 0; k < count; k++) {
            other[k] = point[count - 1 - k];
        }
        Shape(guest, other, count);
    }

    void DrawSeed(const FireflyGuest& guest,
                  float power,
                  float left,
                  SurfFrame& frame) {
        const FireflyColor color =
            FireflyMix(FireflyColor{0.80f, 0.80f, 0.76f},
                       FireflyColor{0.45f, 0.86f, 0.98f},
                       LightAt(guest.x, guest.y));
        const float unit = scene.unit * guest.size;
        const float s = std::sin(guest.tilt);
        const float c = std::cos(guest.tilt);
        const FireflyPoint top = {guest.x * scene.unit,
                                  guest.y * scene.unit + scene.crest};
        // It hangs below its umbrella, and trails behind it.
        const FireflyPoint end = {top.x - s * 4.6f * unit,
                                  top.y + c * 4.6f * unit};
        const float hair = std::max(0.13f * unit, 0.12f);
        OpenFireflyMask(scene.mask, left);
        AddFireflyLine(scene.mask, top, end, hair, hair);
        Stamp(frame, color, power * 0.6f, false);
        OpenFireflyMask(scene.mask, left);
        for (int k = 0; k < 9; k++) {
            const float angle = (k - 4) * 0.33f + guest.tilt;
            const float length = (2.9f - 0.06f * (k - 4) * (k - 4)) * unit;
            AddFireflyLine(scene.mask, top,
                           {top.x + std::sin(angle) * length,
                            top.y - std::cos(angle) * length},
                           hair, hair);
        }
        Stamp(frame, color, power, false);
        OpenFireflyMask(scene.mask, left);
        AddFireflyLine(scene.mask, end,
                       {end.x - s * 1.3f * unit, end.y + c * 1.3f * unit},
                       0.36f * unit, 0.2f * unit);
        Stamp(frame, {0.30f, 0.40f, 0.46f}, power, false);
    }

    void DrawBat(const FireflyGuest& guest,
                 float power,
                 float left,
                 SurfFrame& frame) {
        const float up = std::sin(kFireflyTau * guest.beat);
        const float late = std::sin(kFireflyTau * guest.beat - 0.9f);
        const float wide = 0.82f + 0.18f * std::cos(kFireflyTau * guest.beat);
        const float ahead = guest.speedX > 0 ? 1.0f : -1.0f;
        OpenFireflyMask(scene.mask, left);
        for (float side : {-1.0f, 1.0f}) {
            const float w = side * wide;
            const float lead = ahead * 0.5f;
            const FireflyPoint wing[] = {{0, -0.9f},
                                         {2.2f * w + lead, -1.5f - 1.4f * up},
                                         {4.3f * w + lead, -1.7f - 2.6f * up},
                                         {8.6f * w, -0.2f - 4.6f * late},
                                         {6.4f * w, 0.4f - 2.6f * late},
                                         {5.6f * w, 1.7f - 2.2f * late},
                                         {4.1f * w, 0.8f - 1.4f * up},
                                         {2.7f * w, 2.0f - 1.0f * up},
                                         {1.3f * w, 0.9f},
                                         {0, 1.6f}};
            if (side > 0) {
                Shape(guest, wing, 10);
            } else {
                Turned(guest, wing, 10);
            }
        }
        const FireflyPoint body[] = {
            {-0.95f, -0.9f},          {-0.75f, -2.4f}, {-0.2f, -1.6f},
            {0.2f, -1.6f},            {0.75f, -2.4f},  {0.95f, -0.9f},
            {0.8f, 1.2f},             {0, 2.4f},       {-0.8f, 1.2f}};
        Shape(guest, body, 9);
        Stamp(frame, {0.020f, 0.014f, 0.011f}, power, true);
    }

    void DrawStar(const FireflyGuest& star, float age, SurfFrame& frame) {
        if (age > star.life + 0.25f) {
            return;
        }
        const float unit = scene.unit;
        const float speed = std::sqrt(star.speedX * star.speedX +
                                      star.speedY * star.speedY);
        const float dirX = star.speedX / speed;
        const float dirY = star.speedY / speed;
        const float gone = std::min(age, star.life);
        const float headX = (star.x + star.speedX * gone) * unit;
        const float headY = (star.y + star.speedY * gone) * unit + scene.crest;
        const float tail = std::min(speed * gone, 62.0f) * unit + 2 * unit;
        const float power = star.power * SurfStep(0, 0.14f, age) *
                            SurfStep(star.life + 0.25f, star.life * 0.6f, age);
        const float endX = headX - dirX * tail;
        const float endY = headY - dirY * tail;
        const float thick = 0.62f * std::max(unit, 0.8f);
        const float room = 3 * thick + 1;
        const int x0 =
            std::max(static_cast<int>(std::min(headX, endX) - room), 0);
        const int x1 = std::min(
            static_cast<int>(std::max(headX, endX) + room), scene.width);
        const int y0 = std::max(
            static_cast<int>(std::min(headY, endY) - room), scene.crest);
        const int y1 = std::min(
            static_cast<int>(std::max(headY, endY) + room), scene.rows);
        for (int y = y0; y < y1; y++) {
            for (int x = x0; x < x1; x++) {
                const float dx = x + 0.5f - headX;
                const float dy = y + 0.5f - headY;
                const float along = -(dx * dirX + dy * dirY);
                const float across = dx * dirY - dy * dirX;
                const float part = SurfClamp(1 - along / tail);
                const float width = thick * (0.45f + 0.55f * part);
                const float front =
                    along < 0 ? std::exp(-along * along / (thick * thick)) : 1;
                const float alpha =
                    power * front * part * part *
                    std::exp(-across * across / (width * width)) *
                    (1 - 0.6f * scene.calm[x]);
                if (alpha > 0.004f) {
                    BlendFirefly(
                        frame.pixels[static_cast<size_t>(scene.Turn(y)) *
                                         scene.width +
                                     x],
                        {1.0f, 0.97f, 0.88f}, alpha * Open(y, x));
                }
            }
        }
    }

    struct FireflyPlace {
        float from;
        float to;
        float weight;
    };

    SurfRandom random;
    UINT32 rows;
    bool fast = false;
    float often = 1;  // how much more happens than usual
    float span = 0;   // units from the left to the right end
    double last = 0;
    float pause = 1 / 30.0f;  // between two frames
    FireflyScene scene;

    // How much text there is per column: now, and where it eases to.
    std::vector<float> quietGoal;
    std::vector<float> quietSoon;
    std::vector<float> grassGoal;
    std::vector<float> grassSoon;
    std::vector<float> grassCalm;
    bool quietMoves = false;
    std::vector<FireflyPlace> places;
    bool movePlaces = false;

    int tufts = 0;
    int lastHead = -1;
    float lastCrest = -1000;
    std::vector<float> order;  // of the blades, by depth
    double grown = 0;

    std::vector<FireflyGust> gusts;
    float prevailing = 1;
    float windy = 0.7f;
    double nextTurn = 0;
    double nextWindy = 0;
    double nextGust = 0;

    // The pictures of the grass.
    double olderTime = 0;
    double newerTime = 0;
    double nextTime = 0;
    double grassPause = 0.05;
    int painted = 0;

    std::vector<FireflyFly> flies;
    UINT32 born = 0;
    float crowd = 14;
    double nextCrowd = 0;
    double nextJoin = 2;
    double nextDive = 0;

    // Neighbours that glow in step for a while.
    double nextRhythm = 0;
    double rhythmStart = 0;
    double rhythmEnd = -1;
    float rhythmX = 0;
    float rhythmReach = 1;
    float rhythmRun = 0;   // turns per unit, for a light that runs along
    float rhythmPace = 0.3f;
    float rhythmPhase = 0;

    std::vector<FireflyGuest> guests;
    double nextMoth = 0;
    double nextSeed = 0;
    double nextBat = 0;
    double nextStar = 0;
};

std::unique_ptr<Skin> CreateFireflySkin(const SkinView& view, UINT32 seed) {
    return std::make_unique<FireflySkin>(view, seed);
}

// The skins in the drawer, as JPEG pictures in Base64.

constexpr char kThumbAurora[] =
    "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";

constexpr char kThumbWaves[] =
    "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";

constexpr char kThumbBeach[] =
    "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";

constexpr char kThumbKoi[] =
    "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";

constexpr char kThumbFirefly[] =
    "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"
    "kLGsJ6t2/7shLnJ2NhHR//2Q==";

// ------------------------------------------------- settings and the list of skins

std::atomic<bool> g_unloading = false;
// Callbacks on their way to the taskbar thread. They point into this module, so
// each one holds a ticket until it is gone, whether it has run or not.
std::atomic<int> g_pendingFrames = 0;
struct FrameTicket {
    FrameTicket() { g_pendingFrames++; }
    FrameTicket(const FrameTicket&) { g_pendingFrames++; }
    ~FrameTicket() { g_pendingFrames--; }
};
// Fewer frames, for the battery.
std::atomic<bool> g_eco = false;

bool IsChinese() {
    static const bool chinese =
        PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_CHINESE;
    return chinese;
}

bool IsTaskbarClass(PCWSTR name) {
    return _wcsicmp(name, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(name, L"Shell_SecondaryTrayWnd") == 0;
}

bool IsMainTaskbar(HWND window) {
    WCHAR name[64]{};
    return GetClassNameW(window, name, ARRAYSIZE(name)) &&
           _wcsicmp(name, L"Shell_TrayWnd") == 0;
}

// What is drawn over the taskbar.
enum class SurfPicture { aurora, waves, beach, koi, firefly };

struct SkinInfo {
    SurfPicture picture;
    PCWSTR id;
    PCWSTR name;
    PCWSTR chinese;
    std::string_view thumb;
};
// In the order of the drawer and of the wheel.
constexpr SkinInfo kSkinList[] = {
    {SurfPicture::aurora, L"aurora", L"Northern lights", L"极光", kThumbAurora},
    {SurfPicture::waves, L"waves", L"Waves", L"海浪", kThumbWaves},
    {SurfPicture::beach, L"beach", L"Beach at dusk", L"黄昏小沙滩", kThumbBeach},
    {SurfPicture::koi, L"koi", L"Koi pond", L"锦鲤池", kThumbKoi},
    {SurfPicture::firefly, L"firefly", L"Fireflies", L"萤火虫", kThumbFirefly},
};
constexpr int kSkinCount = ARRAYSIZE(kSkinList);

PCWSTR GetSkinName(int index) {
    return IsChinese() ? kSkinList[index].chinese : kSkinList[index].name;
}

enum class Pace { quiet, normal, lively };
enum class SkinChange { manual, timer, dayNight };
enum class Eco { never, battery, always };

struct Settings {
    int skin = 0;
    std::wstring skinId;
    SkinChange change = SkinChange::manual;
    int minutes = 30;
    int daySkin = 0;
    int nightSkin = 0;
    int dayStart = 7;
    int nightStart = 19;
    Pace pace = Pace::normal;
    int spill = 2;
    int strength = 100;
    bool allDisplays = true;
    bool hideBackground = false;
    Eco eco = Eco::battery;
    bool doubleClick = true;
    bool wheel = true;
};

std::mutex g_settingsMutex;
Settings g_settings;

Settings GetSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

void LoadSettings() {
    auto text = [](PCWSTR name) {
        return std::wstring(WindhawkUtils::StringSetting::make(name).get());
    };
    auto number = [](PCWSTR name, int from, int to) {
        return std::clamp(Wh_GetIntSetting(name), from, to);
    };
    auto skin = [&](PCWSTR name) {
        const auto id = text(name);
        for (int i = 0; i < kSkinCount; i++) {
            if (id == kSkinList[i].id) {
                return i;
            }
        }
        return 0;
    };
    Settings settings;
    settings.skin = skin(L"skin");
    settings.skinId = kSkinList[settings.skin].id;
    const auto change = text(L"change.mode");
    settings.change = change == L"timer"      ? SkinChange::timer
                      : change == L"dayNight" ? SkinChange::dayNight
                                              : SkinChange::manual;
    settings.minutes = number(L"change.minutes", 1, 1440);
    settings.daySkin = skin(L"change.daySkin");
    settings.nightSkin = skin(L"change.nightSkin");
    settings.dayStart = number(L"change.dayStart", 0, 23);
    settings.nightStart = number(L"change.nightStart", 0, 23);
    const auto pace = text(L"pace");
    settings.pace = pace == L"quiet"    ? Pace::quiet
                    : pace == L"lively" ? Pace::lively
                                        : Pace::normal;
    const auto spill = text(L"spill");
    settings.spill = spill == L"none" ? 0 : spill == L"little" ? 1 : 2;
    settings.strength = number(L"strength", 10, 100);
    settings.allDisplays = text(L"displays") != L"primary";
    settings.hideBackground = Wh_GetIntSetting(L"hideBackground") != 0;
    const auto eco = text(L"eco");
    settings.eco = eco == L"always"  ? Eco::always
                   : eco == L"never" ? Eco::never
                                     : Eco::battery;
    settings.doubleClick = Wh_GetIntSetting(L"doubleClick") != 0;
    settings.wheel = Wh_GetIntSetting(L"wheel") != 0;

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = std::move(settings);
}

std::atomic<int> g_skinChosen = 0;
std::atomic<int> g_skinPreview = -1;  // under the mouse in the drawer
std::atomic<int> g_skinSaved = -1;
// Which way the next picture rolls in: 1 from above, -1 from below, 0 fades.
std::atomic<int> g_skinRoll = 0;
std::atomic<ULONGLONG> g_skinChosenTime = 0;
// The part of the day the skin was last changed for, and to which; 0 for none.
std::atomic<int> g_partOfDay = 0;

int GetChosenSkin() {
    return g_skinChosen;
}

SurfPicture GetSurfPicture() {
    const int preview = g_skinPreview;
    return kSkinList[preview >= 0 ? preview : g_skinChosen.load()].picture;
}

// The drawer and the wheel need no admin rights, unlike the settings of
// Windhawk, so their choice is kept apart. It counts until somebody picks
// another skin in the settings.
void LoadSkinChoice() {
    const auto settings = GetSettings();
    WCHAR seen[32]{};
    WCHAR choice[32]{};
    Wh_GetStringValue(L"skinSetting", seen, ARRAYSIZE(seen));
    Wh_GetStringValue(L"skinChoice", choice, ARRAYSIZE(choice));
    if (settings.skinId != seen) {
        Wh_SetStringValue(L"skinSetting", settings.skinId.c_str());
        Wh_SetStringValue(L"skinChoice", L"");
        choice[0] = 0;
    }
    int found = settings.skin;
    for (int i = 0; i < kSkinCount; i++) {
        if (wcscmp(choice, kSkinList[i].id) == 0) {
            found = i;
        }
    }
    if (settings.change != SkinChange::dayNight) {
        Wh_SetIntValue(L"partOfDay", 0);
    }
    g_partOfDay = Wh_GetIntValue(L"partOfDay", 0);
    g_skinChosen = g_skinSaved = found;
    g_skinChosenTime = GetTickCount64();
}

void SaveSkinChoice() {
    const int chosen = g_skinChosen;
    if (g_skinSaved.exchange(chosen) != chosen) {
        Wh_SetStringValue(L"skinChoice", kSkinList[chosen].id);
    }
}

void WakeSurfThread();

// Both only wake the wave thread for another picture; it would take anything
// else for a new taskbar and wait before it starts the waves.
void ChooseSkin(int index, int roll) {
    const auto before = GetSurfPicture();
    g_skinRoll = kSkinList[index].picture != before ? roll : 0;
    g_skinChosen = index;
    g_skinChosenTime = GetTickCount64();
    g_skinPreview = -1;
    if (GetSurfPicture() != before) {
        WakeSurfThread();
    }
}

// -1: back to the chosen one.
void PreviewSkin(int index) {
    const auto before = GetSurfPicture();
    g_skinPreview = index;
    if (GetSurfPicture() != before) {
        WakeSurfThread();
    }
}

// The skin it is time for by the settings, or -1. Only for the process with the
// taskbar: others would take the change away from it.
int GetDueSkin() {
    const auto settings = GetSettings();
    if (settings.change == SkinChange::timer) {
        const bool due = GetTickCount64() - g_skinChosenTime >=
                         static_cast<ULONGLONG>(settings.minutes) * 60000;
        return due ? (GetChosenSkin() + 1) % kSkinCount : -1;
    }
    if (settings.change == SkinChange::dayNight) {
        SYSTEMTIME now;
        GetLocalTime(&now);
        const int from = settings.dayStart;
        const int to = settings.nightStart;
        const bool day = from <= to ? now.wHour >= from && now.wHour < to
                                    : now.wHour >= from || now.wHour < to;
        const int skin = day ? settings.daySkin : settings.nightSkin;
        // Only once for every part of the day: a skin picked by hand stays until
        // the next one begins, also when Explorer restarts.
        const int part = 1 + 2 * skin + day;
        if (g_partOfDay.exchange(part) != part) {
            Wh_SetIntValue(L"partOfDay", part);
            return skin;
        }
    }
    return -1;
}

struct SurfTarget;

// What the mod has put into one taskbar. Only used on the taskbar thread.
struct Bar {
    HWND window = nullptr;
    // Not weak: such references may expire while the element is still in the
    // tree. They go when Explorer unloads the taskbar.
    Controls::Grid grid{nullptr};
    Controls::Border host{nullptr};
    Controls::Image image{nullptr};
    Media::Imaging::WriteableBitmap bitmap{nullptr};
    std::shared_ptr<SurfTarget> target;
    DispatcherTimer timer{nullptr};
    winrt::event_token tick{};
    winrt::event_token unloaded{};
    // The background of Windows, where the settings hide it.
    struct Hidden {
        Shapes::Rectangle element{nullptr};
        winrt::Windows::Foundation::IInspectable opacity{nullptr};
    };
    std::vector<Hidden> hidden;
    // What gives the taskbar the colors of the dark mode in the light one.
    struct Theme {
        FrameworkElement element{nullptr};
        winrt::Windows::Foundation::IInspectable before{nullptr};
    };
    Theme content;     // everything, dark while a dark skin is shown
    Theme background;  // stays light meanwhile
    std::vector<Controls::TextBlock> texts;
    int textWait = 0;  // seconds until they are looked up again

    // Listens for the double click and the wheel.
    UIElement inputRoot{nullptr};
    winrt::Windows::Foundation::IInspectable pressed{nullptr};
    winrt::Windows::Foundation::IInspectable released{nullptr};
    winrt::Windows::Foundation::IInspectable wheel{nullptr};
};

// Empty again before the mod unloads. If the process just ends, nothing may
// touch the elements any more.
[[clang::no_destroy]] std::list<Bar> g_bars;

// Whether anybody can see the taskbar: nothing moves while it is covered, the
// PC is locked or saves its battery.
enum class SurfRest { no, still, covered };

// One taskbar the picture is on. The taskbar thread describes it, the wave
// thread fills frame; both under the lock.
struct SurfTarget {
    std::mutex lock;
    Core::CoreDispatcher dispatcher{nullptr};
    std::atomic<int> left = 0;
    std::atomic<int> top = 0;
    int width = 0;
    int height = 0;  // of the taskbar
    int spill = 0;   // how far big waves run over it
    int below = 0;   // rows of the window below it
    int waveBelow = 0;  // how many of them the waves need
    int skinBelow = 0;  // and most other pictures
    bool up = false;    // at the lower edge of the screen, so all is upside down
    HWND taskbar = nullptr;
    HWND window = nullptr;  // shows what runs over the taskbar's edge
    SkinView view;
    bool viewChanged = true;
    SurfRest rest = SurfRest::no;
    bool removed = false;
    SurfFrame frame;            // no rows when there is nothing to see
    bool queued = false;        // a callback for the frame is on its way

    // Only used by the wave thread.
    std::unique_ptr<SurfStage> stage;
    std::unique_ptr<SurfWave> wave;
    std::unique_ptr<Skin> skin;
    SkinView skinView;
    double skinTime = 0;
    SurfFrame back;
    bool shown = false;
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ previous = nullptr;
    UINT32* bits = nullptr;
    int windowRows = 0;
    bool windowShown = false;
    bool windowFailed = false;
    bool windowStale = true;    // it may show something else
    bool taskbarOnTop = false;  // has been above all other windows
    std::chrono::steady_clock::time_point notOnTopSince{};
    int waveLeft = 0;
    // The way from one picture to the next.
    struct Change {
        bool on = false;
        bool started = false;
        int roll = 0;
        std::chrono::steady_clock::time_point start{};
        SurfFrame from;  // the last frame of the one before
        SurfFrame to;
    } change;

    ~SurfTarget() {
        if (dc) {
            SelectObject(dc, previous);
            DeleteDC(dc);
        }
        if (bitmap) {
            DeleteObject(bitmap);
        }
    }
};

// Windows of this mod below the taskbars.
std::atomic<HWND> g_surfWindows[8];

bool IsSurfWindow(HWND hwnd) {
    for (const auto& window : g_surfWindows) {
        if (hwnd && window == hwnd) {
            return true;
        }
    }
    return false;
}

void RememberSurfWindow(HWND hwnd) {
    for (auto& window : g_surfWindows) {
        HWND empty = nullptr;
        if (hwnd && window.compare_exchange_strong(empty, hwnd)) {
            break;
        }
    }
}

void ForgetSurfWindow(HWND hwnd) {
    for (auto& window : g_surfWindows) {
        HWND expected = hwnd;
        if (hwnd) {
            window.compare_exchange_strong(expected, nullptr);
        }
    }
}

constexpr WCHAR kSurfClass[] = L"WindhawkTaskbarSkinEdge";

// The class has no code of this module, only that of Windows.
void RegisterSurfClass(HMODULE module) {
    WNDCLASSEXW info{.cbSize = sizeof(info)};
    info.lpfnWndProc = reinterpret_cast<WNDPROC>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "DefWindowProcW"));
    info.hInstance = module;
    info.lpszClassName = kSurfClass;
    RegisterClassExW(&info);
}

HMODULE GetThisModule() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&g_surfWindows), &module);
    return module;
}

// Clicks go through it, and each of its pixels has an alpha of its own: that is
// what Windows makes of an empty region to blur. It is painted like any other
// window. UpdateLayeredWindow would tell all programs that care about windows
// with every single frame that this one has moved.
HWND CreateSurfWindow(const RECT& rect, BYTE strength) {
    const HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_NOACTIVATE |
            WS_EX_TOOLWINDOW,
        kSurfClass, L"WindhawkTaskbarSkin", WS_POPUP, rect.left, rect.top,
        rect.right - rect.left, rect.bottom - rect.top, nullptr, nullptr,
        GetThisModule(), nullptr);
    if (!hwnd) {
        return nullptr;
    }
    const HRGN region = CreateRectRgn(0, 0, -1, -1);
    const DWM_BLURBEHIND blur{DWM_BB_ENABLE | DWM_BB_BLURREGION, TRUE, region,
                              FALSE};
    const bool clear = SUCCEEDED(DwmEnableBlurBehindWindow(hwnd, &blur)) &&
                       SetLayeredWindowAttributes(hwnd, 0, strength, LWA_ALPHA);
    DeleteObject(region);
    if (!clear) {
        // It would be a black bar.
        DestroyWindow(hwnd);
        return nullptr;
    }
    RememberSurfWindow(hwnd);
    return hwnd;
}

// On the thread which has created it.
void DestroySurfWindow(HWND hwnd) {
    if (!hwnd) {
        return;
    }
    DestroyWindow(hwnd);
    ForgetSurfWindow(hwnd);
}

// Shows the rows of the frame beyond the taskbar. On the wave thread; the window
// belongs to the taskbar thread, which never has to answer here.
void HideSurfBelow(SurfTarget& target);

void ShowSurfBelow(SurfTarget& target, const SurfFrame& frame) {
    if (!target.window || target.windowFailed) {
        return;
    }
    const bool onTop =
        (GetWindowLongW(target.taskbar, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    if (onTop) {
        if (target.windowShown && !target.taskbarOnTop) {
            SetWindowPos(target.window, target.taskbar, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                             SWP_ASYNCWINDOWPOS);
        }
        target.taskbarOnTop = true;
        target.notOnTopSince = {};
    } else if (target.taskbarOnTop && frame.rows > 0) {
        // An app has just gone fullscreen above the taskbar. If nothing covers
        // the taskbar for some seconds, this is just how it is now.
        const auto now = std::chrono::steady_clock::now();
        if (target.notOnTopSince.time_since_epoch().count() == 0) {
            target.notOnTopSince = now;
        }
        if (now - target.notOnTopSince < std::chrono::seconds(4)) {
            HideSurfBelow(target);
            return;
        }
        target.taskbarOnTop = false;
    }
    const int width = target.width;
    const int below = target.below;
    const int rows = std::clamp(frame.rows - target.height, 0, below);
    const int dirty = std::max(rows, target.windowRows);
    if (dirty == 0) {
        return;
    }
    if (!target.bits) {
        target.dc = CreateCompatibleDC(nullptr);
        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), width, -below, 1, 32,
                          BI_RGB};
        void* bits = nullptr;
        target.bitmap = CreateDIBSection(target.dc, &info, DIB_RGB_COLORS,
                                         &bits, nullptr, 0);
        if (!target.dc || !target.bitmap) {
            if (target.bitmap) {
                DeleteObject(target.bitmap);
                target.bitmap = nullptr;
            }
            if (target.dc) {
                DeleteDC(target.dc);
                target.dc = nullptr;
            }
            target.windowFailed = true;
            return;
        }
        target.previous = SelectObject(target.dc, target.bitmap);
        target.bits = static_cast<UINT32*>(bits);
    }
    const size_t stride = width;
    // Rows count from the taskbar on, whichever side of it they are on.
    auto line = [&](int y) {
        return target.bits + stride * (target.up ? below - 1 - y : y);
    };
    if (rows > 0) {
        const UINT32* pixels = frame.pixels.data() + stride * target.height;
        // The glow of the aurora can look the same for a while.
        bool same = target.windowShown && !target.windowStale &&
                    rows == target.windowRows;
        for (int y = 0; same && y < rows; y++) {
            same = memcmp(line(y), pixels + stride * y,
                          stride * sizeof(UINT32)) == 0;
        }
        if (same) {
            return;
        }
        for (int y = 0; y < rows; y++) {
            memcpy(line(y), pixels + stride * y, stride * sizeof(UINT32));
        }
    }
    for (int y = rows; y < dirty; y++) {
        memset(line(y), 0, stride * sizeof(UINT32));
    }
    target.windowRows = rows;

    if (rows > 0 && !target.windowShown) {
        // Right behind the taskbar, so that menus and flyouts stay above. The
        // one of a second display may not be among the topmost windows. Then
        // the place this one got when it was made is good: the drawer and
        // flyouts have come later and stay above it.
        const bool inPlace =
            !onTop &&
            (GetWindowLongW(target.window, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
        target.windowShown = true;
        target.windowStale = true;
        SetWindowPos(target.window, onTop ? target.taskbar : HWND_TOPMOST, 0, 0,
                     0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                         SWP_SHOWWINDOW | SWP_ASYNCWINDOWPOS |
                         (inPlace ? SWP_NOZORDER : 0));
        // Nothing can be painted before. There may be no other frame for long.
        for (int i = 0; i < 20 && !IsWindowVisible(target.window); i++) {
            Sleep(2);
        }
    }
    // All of it when there may be something old.
    const int count = target.windowStale ? below : dirty;
    const int first = target.up ? below - count : 0;
    target.windowStale = true;
    if (IsWindowVisible(target.window)) {
        if (const HDC screen = GetDC(target.window)) {
            target.windowStale = !BitBlt(screen, 0, first, width, count,
                                         target.dc, 0, first, SRCCOPY);
            ReleaseDC(target.window, screen);
        }
    }
}

void HideSurfBelow(SurfTarget& target) {
    if (target.windowShown) {
        ShowSurfBelow(target, SurfFrame{});
        target.windowShown = false;
        ShowWindowAsync(target.window, SW_HIDE);
    }
}

std::mutex g_surfMutex;
[[clang::no_destroy]] std::vector<std::shared_ptr<SurfTarget>> g_surfTargets;
std::thread* g_surfThread = nullptr;
HANDLE g_surfStop = nullptr;
HANDLE g_surfWake = nullptr;

void ShowSurfFrame(const std::shared_ptr<SurfTarget>& target) {
    std::lock_guard<std::mutex> lock(target->lock);
    target->queued = false;
    if (target->removed) {
        return;
    }
    for (auto& bar : g_bars) {
        if (bar.target != target) {
            continue;
        }
        auto image = bar.image;
        if (target->frame.rows == 0) {
            image.Visibility(Visibility::Collapsed);
            return;
        }
        auto bitmap = bar.bitmap;
        auto buffer = bitmap.PixelBuffer();
        const size_t row = static_cast<size_t>(target->width) * sizeof(UINT32);
        if (buffer.Length() != row * target->height) {
            return;
        }
        const auto* pixels =
            reinterpret_cast<const BYTE*>(target->frame.pixels.data());
        for (int y = 0; y < target->height; y++) {
            BYTE* out = buffer.data() +
                        row * (target->up ? target->height - 1 - y : y);
            if (y < target->frame.rows) {
                memcpy(out, pixels + row * y, row);
            } else {
                memset(out, 0, row);
            }
        }
        bitmap.Invalidate();
        if (image.Visibility() != Visibility::Visible) {
            image.Visibility(Visibility::Visible);
        }
        return;
    }
}

// Hands a frame to the taskbar thread. If that one is busy, the waiting
// callback shows the newest frame.
void PostSurfFrame(const std::shared_ptr<SurfTarget>& target, bool visible) {
    Core::CoreDispatcher dispatcher{nullptr};
    if (!visible) {
        // A wave can end before it has flowed back. Without this its water
        // would show up in the next one.
        auto& back = target->back;
        std::fill_n(back.pixels.begin(),
                    std::min(back.pixels.size(),
                             static_cast<size_t>(target->width) * back.rows),
                    0);
        back.rows = 0;
    }
    {
        std::lock_guard<std::mutex> lock(target->lock);
        if (target->removed) {
            return;
        }
        std::swap(target->frame, target->back);
        if (target->queued) {
            return;
        }
        target->queued = true;
        dispatcher = target->dispatcher;
    }
    try {
        // The ticket comes first, so that it goes last.
        dispatcher.RunAsync(Core::CoreDispatcherPriority::Normal,
                            [ticket = FrameTicket(), target] {
                                try {
                                    ShowSurfFrame(target);
                                } catch (...) {
                                }
                            });
    } catch (...) {
        std::lock_guard<std::mutex> lock(target->lock);
        target->queued = false;
    }
}

// One picture on its way to another, both premultiplied. A part of 0 shows only
// from, 1 only to.
void MixSurfFrames(const SurfFrame& from,
                   const SurfFrame& to,
                   int width,
                   int height,
                   int total,
                   float part,
                   int roll,
                   SurfFrame& out) {
    const size_t stride = width;
    const size_t size = stride * total;
    if (out.pixels.size() != size) {
        out.pixels.assign(size, 0);
    }
    auto rowsOf = [&](const SurfFrame& frame) {
        return std::clamp(
            std::min(frame.rows, static_cast<int>(frame.pixels.size() / stride)),
            0, total);
    };
    const int fromRows = rowsOf(from);
    const int toRows = rowsOf(to);
    part = std::clamp(part, 0.0f, 1.0f);
    const UINT32 share = static_cast<UINT32>(std::lround(part * 256));
    const int moved = static_cast<int>(std::lround(part * height));
    out.rows = std::max(std::max(fromRows, toRows), roll ? height : 0);
    auto copy = [&](UINT32* row, const SurfFrame& frame, int rows, int y) {
        if (y < rows) {
            memcpy(row, frame.pixels.data() + y * stride, stride * sizeof(UINT32));
        } else {
            memset(row, 0, stride * sizeof(UINT32));
        }
    };
    for (int y = 0; y < out.rows; y++) {
        UINT32* row = out.pixels.data() + y * stride;
        if (roll && y < height) {
            // Like a blind with both pictures on it.
            const int place = roll > 0 ? y - moved : y + moved;
            if (place >= 0 && place < height) {
                copy(row, from, fromRows, place);
            } else {
                copy(row, to, toRows, place < 0 ? place + height : place - height);
            }
            continue;
        }
        const UINT32* a = y < fromRows ? from.pixels.data() + y * stride : nullptr;
        const UINT32* b = y < toRows ? to.pixels.data() + y * stride : nullptr;
        for (size_t x = 0; x < stride; x++) {
            const UINT32 p = a ? a[x] : 0;
            const UINT32 q = b ? b[x] : 0;
            const UINT32 low = ((p & 0xFF00FF) * (256 - share) +
                                (q & 0xFF00FF) * share) >> 8 & 0xFF00FF;
            const UINT32 high = (p >> 8 & 0xFF00FF) * (256 - share) +
                                (q >> 8 & 0xFF00FF) * share;
            row[x] = low | (high & 0xFF00FF00);
        }
    }
}

// How far the change has come, 1 at its end.
float SurfChangePart(SurfTarget::Change& change) {
    const auto now = std::chrono::steady_clock::now();
    if (!change.started) {
        change.started = true;
        change.start = now;
    }
    const float time =
        std::chrono::duration<float>(now - change.start).count() /
        (change.roll ? 0.3f : 0.2f);
    const float left = 1 - std::clamp(time, 0.0f, 1.0f);
    return time >= 1 ? 1.0f : 1 - left * left * left;
}

// Another picture is wanted. Keeps what is on the taskbars now, so that the
// next one can come out of it.
void BeginSurfChange() {
    const int roll = g_skinRoll.exchange(0);
    std::lock_guard<std::mutex> lock(g_surfMutex);
    for (const auto& target : g_surfTargets) {
        auto& change = target->change;
        std::lock_guard<std::mutex> targetLock(target->lock);
        change.from.pixels = target->frame.pixels;
        change.from.rows = target->frame.rows;
        change.roll = target->up ? -roll : roll;
        change.on = true;
        change.started = false;
    }
}

// The picture before goes and nothing comes in its place yet, as before a wave.
// Returns false when the mod unloads.
bool FadeSurf(HANDLE timer) {
    std::vector<std::shared_ptr<SurfTarget>> targets;
    {
        std::lock_guard<std::mutex> lock(g_surfMutex);
        targets = g_surfTargets;
    }
    std::erase_if(targets, [](const auto& target) {
        if (target->change.on && target->change.from.rows > 0) {
            return false;
        }
        target->change = {};
        return true;
    });
    const HANDLE handles[] = {g_surfStop, timer};
    LARGE_INTEGER due{.QuadPart = -10000};
    SetWaitableTimer(timer, &due, 16, nullptr, nullptr, FALSE);
    bool stopped = false;
    while (!targets.empty()) {
        if (WaitForMultipleObjects(2, handles, FALSE, 1000) == WAIT_OBJECT_0) {
            stopped = true;
            break;
        }
        std::erase_if(targets, [](const auto& target) {
            auto& change = target->change;
            SurfRest rest;
            {
                std::lock_guard<std::mutex> lock(target->lock);
                rest = target->rest;
            }
            const float part = rest == SurfRest::no ? SurfChangePart(change) : 1;
            if (part >= 1) {
                HideSurfBelow(*target);
                PostSurfFrame(target, false);
                target->shown = false;
                change = {};
                return true;
            }
            change.to.rows = 0;
            MixSurfFrames(change.from, change.to, target->width, target->height,
                          target->height + target->below, part, change.roll,
                          target->back);
            if (target->back.rows > target->height) {
                ShowSurfBelow(*target, target->back);
            } else {
                HideSurfBelow(*target);
            }
            PostSurfFrame(target, true);
            return false;
        });
    }
    CancelWaitableTimer(timer);
    return !stopped;
}

// Runs one wave over all displays. Returns false when the mod unloads.
enum class SurfSize { big, small, tiny };

// Sets replaced when another picture is wanted before its end. The last frame
// then stays for the change to that one.
bool RunSurf(HANDLE timer, UINT32 seed, SurfSize size, bool& replaced) {
    std::vector<std::shared_ptr<SurfTarget>> targets;
    {
        std::lock_guard<std::mutex> lock(g_surfMutex);
        targets = g_surfTargets;
    }
    // Where each taskbar starts, in units. Displays may have different scaling,
    // so every one adds its own length for those to the right of it.
    struct Place {
        int left;
        int right;
        float origin;
        float length;
    };
    std::vector<Place> places;
    for (const auto& target : targets) {
        target->waveLeft = target->left;
    }
    std::sort(targets.begin(), targets.end(), [](const auto& a, const auto& b) {
        return a->waveLeft < b->waveLeft;
    });
    float begin = 1e9f;
    float end = 0;
    std::erase_if(targets, [&](const std::shared_ptr<SurfTarget>& target) {
        const int width = target->width;
        const int height = target->height;
        float origin = 0;
        std::vector<float> calm;
        for (const auto& place : places) {
            if (place.right <= target->waveLeft + 8) {
                origin = std::max(origin, place.origin + place.length);
            }
        }
        {
            std::lock_guard<std::mutex> lock(target->lock);
            if (target->removed) {
                return true;
            }
            places.push_back({target->waveLeft, target->waveLeft + width,
                              origin, width * kSurfHeight / height});
            if (target->rest != SurfRest::no) {
                return true;
            }
            calm = target->view.calm;
        }
        if (!target->stage || target->stage->origin != origin) {
            target->stage = std::make_unique<SurfStage>(
                width, height, target->waveBelow, origin);
        }
        const auto& kind = size == SurfSize::small  ? kSurfSmall
                           : size == SurfSize::tiny ? kSurfTiny
                                                    : kSurfBig[target->spill];
        target->wave =
            std::make_unique<SurfWave>(*target->stage, seed, kind, calm);
        target->windowFailed = false;
        begin = std::min(begin, target->wave->begin);
        end = std::max(end, target->wave->end);
        return false;
    });
    if (targets.empty()) {
        return true;
    }

    const auto start = std::chrono::steady_clock::now();
    const HANDLE handles[] = {g_surfStop, timer};
    LARGE_INTEGER due{.QuadPart = -10000};
    // The small ones are slower and come all the time.
    const int frames = size == SurfSize::big ? (g_eco ? 30 : 60)
                                             : (g_eco ? 20 : 30);
    SetWaitableTimer(timer, &due, 1000 / frames, nullptr, nullptr, FALSE);
    bool stopped = false;
    // Also after an exception, so that no half wave stays on the taskbar.
    struct Finish {
        HANDLE timer;
        const std::vector<std::shared_ptr<SurfTarget>>& targets;
        const bool& stopped;
        const bool& replaced;
        ~Finish() {
            CancelWaitableTimer(timer);
            for (const auto& target : targets) {
                if (!stopped && !replaced && target->shown) {
                    HideSurfBelow(*target);
                    PostSurfFrame(target, false);
                }
                target->shown = false;
                target->wave = nullptr;
            }
        }
    } finish{timer, targets, stopped, replaced};
    int skip = 0;
    while (true) {
        if (WaitForMultipleObjects(2, handles, FALSE, 1000) == WAIT_OBJECT_0) {
            stopped = true;
            break;
        }
        if (GetSurfPicture() != SurfPicture::waves) {
            // The next picture comes out of what the wave looks like now.
            replaced = true;
            break;
        }
        if (skip > 0) {
            skip--;
            continue;
        }
        const auto now = std::chrono::steady_clock::now();
        const float time =
            begin + std::chrono::duration<float>(now - start).count();
        if (time >= end) {
            break;
        }
        bool gone = true;
        for (const auto& target : targets) {
            bool hidden;
            {
                std::lock_guard<std::mutex> lock(target->lock);
                hidden = target->removed || target->rest != SurfRest::no;
                gone = gone && target->removed;
            }
            const bool visible =
                !hidden && time < target->wave->end &&
                DrawSurf(*target->stage, *target->wave, time, target->back);
            if (visible || target->shown) {
                target->shown = visible;
                if (visible) {
                    ShowSurfBelow(*target, target->back);
                } else {
                    HideSurfBelow(*target);
                }
                PostSurfFrame(target, visible);
            }
        }
        if (gone) {
            break;
        }
        // Leave room between the frames where they take long, on large displays.
        const float cost = std::chrono::duration<float>(
                               std::chrono::steady_clock::now() - now)
                               .count();
        skip = static_cast<int>(std::min(cost * frames, 30.0f));
    }
    return !stopped;
}

std::unique_ptr<Skin> CreateSkin(SurfPicture picture,
                                 const SkinView& view,
                                 UINT32 seed) {
    switch (picture) {
        case SurfPicture::beach:
            return CreateBeachSkin(view, seed);
        case SurfPicture::aurora:
            return CreateAuroraSkin(view, seed);
        case SurfPicture::firefly:
            return CreateFireflySkin(view, seed);
        case SurfPicture::koi:
            return CreateKoiSkin(view, seed);
        default:
            return nullptr;
    }
}

// Runs a skin which is there all the time on all displays. Returns when the mod
// unloads, no taskbar is left, no skin could be made or the settings ask for
// another picture.
enum class SkinEnd { unload, empty, failed, other };

// The view for one picture. The waves on the beach need as many rows below the
// taskbar as those without it.
SkinView GetSkinView(const SurfTarget& target, SurfPicture picture) {
    SkinView view = target.view;
    if (picture == SurfPicture::beach) {
        view.below = target.waveBelow;
    }
    return view;
}

SkinEnd RunSkin(HANDLE timer, SurfPicture picture, SurfRandom& random) {
    using Clock = std::chrono::steady_clock;
    std::vector<std::shared_ptr<SurfTarget>> targets;
    // Also after an exception. The last picture stays until the taskbar thread
    // removes or replaces it, only the window below must not be left over.
    struct Finish {
        HANDLE timer;
        const std::vector<std::shared_ptr<SurfTarget>>& targets;
        bool unload = false;
        bool replaced = false;
        ~Finish() {
            CancelWaitableTimer(timer);
            for (const auto& target : targets) {
                target->skin = nullptr;
                target->shown = false;
                if (!unload && !replaced) {
                    HideSurfBelow(*target);
                }
            }
        }
    } finish{timer, targets};

    const HANDLE handles[] = {g_surfStop, g_surfWake, timer};
    bool refresh = true;
    int usual = 0;
    int frames = 0;
    int skip = 0;
    bool idle = false;
    bool ticking = false;
    auto last = Clock::now();
    auto lastRefresh = last;
    while (true) {
        if (refresh) {
            refresh = false;
            lastRefresh = Clock::now();
            if (GetSurfPicture() != picture) {
                finish.replaced = true;
                return SkinEnd::other;
            }
            {
                // The old ones go outside the lock.
                std::vector<std::shared_ptr<SurfTarget>> now;
                {
                    std::lock_guard<std::mutex> lock(g_surfMutex);
                    now = g_surfTargets;
                }
                targets.swap(now);
            }
            if (targets.empty()) {
                return SkinEnd::empty;
            }
            int wanted = 0;
            for (const auto& target : targets) {
                if (!target->skin) {
                    {
                        std::lock_guard<std::mutex> lock(target->lock);
                        target->skinView = GetSkinView(*target, picture);
                        target->viewChanged = false;
                    }
                    target->skinTime = 0;
                    target->skin =
                        CreateSkin(picture, target->skinView,
                                   static_cast<UINT32>(random() * 1000000) + 1);
                }
                if (target->skin) {
                    wanted =
                        std::max(wanted, target->skin->FramesPerSecond());
                }
                // Try again, the fullscreen window may be gone.
                target->windowFailed = false;
            }
            if (wanted == 0) {
                Wh_Log(L"No skin could be made");
                return SkinEnd::failed;
            }
            usual = g_eco ? std::max(wanted * 2 / 3, 1) : wanted;
        }
        // The short way from one picture to the next needs more of them.
        const bool changing =
            std::any_of(targets.begin(), targets.end(), [](const auto& target) {
                return target->skin && target->change.on;
            });
        if (const int wanted = changing ? 60 : usual; wanted != frames) {
            frames = wanted;
            ticking = false;
        }
        if (!idle && !ticking) {
            LARGE_INTEGER due{.QuadPart = -10000};
            SetWaitableTimer(timer, &due, 1000 / frames, nullptr, nullptr,
                             FALSE);
            ticking = true;
        } else if (idle) {
            CancelWaitableTimer(timer);
            ticking = false;
        }

        // While nothing moves, wait until the taskbar thread says otherwise.
        const DWORD result =
            idle ? WaitForMultipleObjects(2, handles, FALSE, INFINITE)
                 : WaitForMultipleObjects(3, handles, FALSE, 1000);
        if (result == WAIT_OBJECT_0) {
            finish.unload = true;
            return SkinEnd::unload;
        }
        if (result == WAIT_OBJECT_0 + 1) {
            refresh = true;
            idle = false;
            continue;
        }
        if (result == WAIT_FAILED) {
            return SkinEnd::empty;
        }
        const auto now = Clock::now();
        refresh = now - lastRefresh > std::chrono::seconds(1);
        if (skip > 0) {
            skip--;
            continue;
        }
        // After a rest or a hitch the picture goes on where it was.
        const double step =
            std::min(std::chrono::duration<double>(now - last).count(), 0.1);
        last = now;
        idle = true;
        for (const auto& target : targets) {
            if (!target->skin) {
                continue;
            }
            SurfRest rest;
            {
                std::lock_guard<std::mutex> lock(target->lock);
                if (target->removed) {
                    refresh = true;
                    continue;
                }
                rest = target->rest;
                if (target->viewChanged) {
                    target->skinView = GetSkinView(*target, picture);
                    target->viewChanged = false;
                }
            }
            if (rest == SurfRest::covered) {
                HideSurfBelow(*target);
                target->notOnTopSince = {};
                if (target->change.on) {
                    // Nobody sees the way there, only what is there when the
                    // taskbar comes back.
                    target->change = {};
                    target->skin->Draw(target->skinTime, target->skinView,
                                       target->back);
                    PostSurfFrame(target, true);
                }
                // One frame afterwards, even if it then stands still.
                target->shown = false;
                continue;
            }
            // Not half way to another picture.
            if (rest == SurfRest::still && target->shown && !target->change.on) {
                continue;
            }
            idle = false;
            if (target->shown) {
                target->skinTime += step;
            }
            auto& change = target->change;
            const float part =
                !change.on                ? 1
                : rest == SurfRest::still ? 1  // there is only this one frame
                                          : SurfChangePart(change);
            if (part < 1) {
                target->skin->Draw(target->skinTime, target->skinView, change.to);
                MixSurfFrames(change.from, change.to, target->width,
                              target->height, target->height + target->below,
                              part, change.roll, target->back);
            } else {
                if (change.on) {
                    change = {};
                }
                target->skin->Draw(target->skinTime, target->skinView,
                                   target->back);
            }
            target->shown = true;
            if (target->back.rows > target->height) {
                ShowSurfBelow(*target, target->back);
            } else {
                HideSurfBelow(*target);
            }
            PostSurfFrame(target, true);
        }
        const float cost =
            std::chrono::duration<float>(Clock::now() - now).count();
        skip = static_cast<int>(std::min(cost * frames, 30.0f));
    }
}

// The display may be off without the PC being locked.
std::atomic<bool> g_surfDisplayOff = false;
HPOWERNOTIFY g_surfDisplayNotify = nullptr;

ULONG CALLBACK OnSurfDisplayChange(PVOID, ULONG type, PVOID data) {
    const auto* change = static_cast<const POWERBROADCAST_SETTING*>(data);
    if (type == PBT_POWERSETTINGCHANGE && change &&
        change->DataLength >= sizeof(DWORD)) {
        DWORD state;
        memcpy(&state, change->Data, sizeof(state));
        g_surfDisplayOff = state == 0;
    }
    return 0;
}

void WatchSurfDisplay() {
    // DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS, which the headers here do not have.
    struct {
        ULONG(CALLBACK* callback)(PVOID, ULONG, PVOID);
        PVOID context;
    } receiver{OnSurfDisplayChange, nullptr};
    constexpr DWORD kCallback = 2;
    // GUID_CONSOLE_DISPLAY_STATE
    static const GUID kDisplayState = {
        0x6fe69556, 0x704a, 0x47a0, {0x8f, 0x24, 0xc2, 0x8d, 0x93, 0x6f, 0xda, 0x47}};
    if (PowerSettingRegisterNotification(&kDisplayState, kCallback, &receiver,
                                         &g_surfDisplayNotify) != ERROR_SUCCESS) {
        g_surfDisplayNotify = nullptr;
    }
}

void UnwatchSurfDisplay() {
    if (g_surfDisplayNotify) {
        PowerSettingUnregisterNotification(g_surfDisplayNotify);
        g_surfDisplayNotify = nullptr;
    }
}

void SurfThreadProc() {
    bool apartment = false;
    try {
        winrt::init_apartment();
        apartment = true;
    } catch (...) {
    }
    HANDLE timer =
        CreateWaitableTimerExW(nullptr, nullptr,
                               CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                               TIMER_ALL_ACCESS);
    if (!timer) {
        timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    }
    WatchSurfDisplay();
    LARGE_INTEGER counter{};
    QueryPerformanceCounter(&counter);
    SurfRandom random(static_cast<UINT32>(counter.QuadPart));
    const HANDLE handles[] = {g_surfStop, g_surfWake};
    using Clock = std::chrono::steady_clock;
    auto nextBig = Clock::now();
    auto next = SurfSize::big;
    DWORD wait = INFINITE;
    auto picture = SurfPicture::waves;
    // Both return false when the mod unloads.
    auto fade = [&] {
        try {
            return FadeSurf(timer);
        } catch (...) {
            return true;
        }
    };
    auto change = [&] {
        // This looks at everything that is wanted up to now.
        ResetEvent(g_surfWake);
        picture = GetSurfPicture();
        // A small one comes to all displays at once, so there is something to
        // see soon. The big one follows it.
        nextBig = Clock::now();
        next = SurfSize::small;
        wait = 0;
        try {
            BeginSurfChange();
        } catch (...) {
            // No memory for the old picture: do without.
        }
        if (picture != SurfPicture::waves) {
            return true;
        }
        wait = 50;
        return fade();
    };
    while (timer) {
        const DWORD result = WaitForMultipleObjects(2, handles, FALSE, wait);
        if (result == WAIT_OBJECT_0 + 1) {
            if (GetSurfPicture() != picture) {
                if (!change()) {
                    break;
                }
                continue;
            }
            // A new taskbar or new settings: show a wave soon.
            next = SurfSize::big;
            wait = picture == SurfPicture::waves ? 3000 : 50;
            continue;
        }
        if (result != WAIT_TIMEOUT) {
            break;
        }
        if (picture != SurfPicture::waves) {
            auto end = SkinEnd::failed;
            try {
                end = RunSkin(timer, picture, random);
            } catch (...) {
                Wh_Log(L"Skin failed: %08X",
                       static_cast<UINT>(winrt::to_hresult()));
            }
            if (end == SkinEnd::unload) {
                break;
            }
            if (end == SkinEnd::other) {
                if (!change()) {
                    break;
                }
            } else {
                // Instead of the picture before, which stands still.
                if (end == SkinEnd::failed && !fade()) {
                    break;
                }
                wait = end == SkinEnd::failed ? 30000 : INFINITE;
            }
            continue;
        }
        bool replaced = false;
        try {
            if (!RunSurf(timer, static_cast<UINT32>(random() * 1000000) + 1,
                         next, replaced)) {
                break;
            }
        } catch (...) {
            Wh_Log(L"Wave failed: %08X",
                   static_cast<UINT>(winrt::to_hresult()));
        }
        if (replaced) {
            // Even if the waves are wanted again by now.
            if (!change()) {
                break;
            }
            continue;
        }
        const auto now = Clock::now();
        if (next == SurfSize::big) {
            const auto pace = GetSettings().pace;
            const float interval = pace == Pace::quiet    ? 75.0f
                                   : pace == Pace::lively ? 22.0f
                                                          : 40.0f;
            nextBig = now + std::chrono::milliseconds(static_cast<int>(
                                interval * random(0.75f, 1.25f) * 1000));
        }
        const float left = std::max(
            std::chrono::duration<float>(nextBig - now).count(), 1.0f);
        const bool often = GetSettings().pace != Pace::quiet;
        const float pause = often ? random(0.2f, 1.5f) : random(9, 17);
        // The big one waits until the small one is gone.
        if (pause + 3 < left) {
            next = often ? SurfSize::small : SurfSize::tiny;
            wait = static_cast<DWORD>(pause * 1000);
        } else {
            next = SurfSize::big;
            wait = static_cast<DWORD>(left * 1000);
        }
    }
    UnwatchSurfDisplay();
    if (timer) {
        CloseHandle(timer);
    }
    if (apartment) {
        winrt::uninit_apartment();
    }
}

void StartSurfThread() {
    std::lock_guard<std::mutex> lock(g_surfMutex);
    if (g_unloading) {
        return;
    }
    if (!g_surfThread) {
        if (!g_surfStop) {
            g_surfStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        }
        if (!g_surfWake) {
            g_surfWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        }
        if (!g_surfStop || !g_surfWake) {
            return;
        }
        g_surfThread = new std::thread(SurfThreadProc);
    }
    SetEvent(g_surfWake);
}

// The caller has set g_unloading, so the thread does not start again.
void StopSurfThread() {
    std::thread* thread;
    {
        std::lock_guard<std::mutex> lock(g_surfMutex);
        thread = std::exchange(g_surfThread, nullptr);
    }
    if (thread) {
        SetEvent(g_surfStop);
        thread->join();
        delete thread;
    }
    for (HANDLE* handle : {&g_surfStop, &g_surfWake}) {
        if (*handle) {
            CloseHandle(*handle);
            *handle = nullptr;
        }
    }
}

// Tells the wave thread that there is another taskbar.
void WakeSurfThread() {
    std::lock_guard<std::mutex> lock(g_surfMutex);
    if (g_surfThread && g_surfWake) {
        SetEvent(g_surfWake);
    }
}

// Only for the taskbar thread, which looks whether anybody can see the picture.
void SetSurfRest(SurfTarget& target, SurfRest rest) {
    {
        std::lock_guard<std::mutex> lock(target.lock);
        if (target.rest == rest) {
            return;
        }
        target.rest = rest;
    }
    // The waves look themselves before each one, and would take this for a new
    // taskbar.
    if (GetSurfPicture() != SurfPicture::waves) {
        WakeSurfThread();
    }
}

SurfRest GetSurfRest(HWND taskbar, bool& locked) {
    SYSTEM_POWER_STATUS power{};
    const bool saver =
        GetSystemPowerStatus(&power) && power.SystemStatusFlag == 1;
    if (HDESK desktop = OpenInputDesktop(0, FALSE, DESKTOP_READOBJECTS)) {
        CloseDesktop(desktop);
        locked = false;
    } else {
        locked = true;
        return SurfRest::still;
    }
    RECT rect{};
    if (!GetWindowRect(taskbar, &rect)) {
        return SurfRest::covered;
    }
    for (int i = 1; i < 10; i += 2) {
        const POINT point{rect.left + (rect.right - rect.left) * i / 10,
                          (rect.top + rect.bottom) / 2};
        // One that hides itself waits beyond the edge of the screen.
        if (!MonitorFromPoint(point, MONITOR_DEFAULTTONULL)) {
            continue;
        }
        const HWND hit = WindowFromPoint(point);
        if (hit && GetAncestor(hit, GA_ROOT) == taskbar) {
            return saver ? SurfRest::still : SurfRest::no;
        }
    }
    return SurfRest::covered;
}

// Two quick ways to another skin: a drawer with all of them, which a double
// click on an empty place of the taskbar opens, and the wheel together with the
// left Alt key. Both live on a thread of their own. They only say which skin is
// wanted, the wave thread does the rest. The same thread looks for new taskbars
// and changes the skin when it is time to.

// Set by the taskbar thread and read by the other two.
std::atomic<HWND> g_switchWindow = nullptr;
// The window that was in front before the taskbar got the click.
std::atomic<HWND> g_lastForeground = nullptr;

constexpr UINT kSwitchOpen = WM_APP + 1;   // taskbar, x on the screen
constexpr UINT kSwitchTurn = WM_APP + 2;   // taskbar, x in it and +1 or -1
constexpr UINT kSwitchBars = WM_APP + 4;  // look for taskbars now
constexpr WCHAR kSwitchClass[] = L"WindhawkSkinSwitcher";

struct BarCount {
    int attached = 0;  // taskbars of this process with a picture
    int missing = 0;   // and without
};
BarCount AttachNewBars();

std::vector<BYTE> DecodeSwitchThumb(std::string_view text) {
    std::vector<BYTE> bytes;
    bytes.reserve(text.size() * 3 / 4);
    UINT32 bits = 0;
    int count = 0;
    for (const char c : text) {
        const int value = c >= 'A' && c <= 'Z'   ? c - 'A'
                          : c >= 'a' && c <= 'z' ? c - 'a' + 26
                          : c >= '0' && c <= '9' ? c - '0' + 52
                          : c == '+'             ? 62
                          : c == '/'             ? 63
                                                 : -1;
        if (value < 0) {
            break;
        }
        bits = bits << 6 | static_cast<UINT32>(value);
        count += 6;
        if (count >= 8) {
            count -= 8;
            bytes.push_back(static_cast<BYTE>(bits >> count));
        }
    }
    return bytes;
}

// The factories all windows of the switcher share. Made when first needed.
struct SwitchTools {
    winrt::com_ptr<IWICImagingFactory> imaging;
    winrt::com_ptr<ID2D1Factory> drawing;
    winrt::com_ptr<IDWriteFactory> writing;

    bool Prepare() {
        if (!imaging) {
            CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                             CLSCTX_INPROC_SERVER, __uuidof(IWICImagingFactory),
                             imaging.put_void());
        }
        if (!drawing) {
            D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                              __uuidof(ID2D1Factory), nullptr,
                              drawing.put_void());
        }
        if (!writing) {
            DWriteCreateFactory(
                DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                reinterpret_cast<IUnknown**>(writing.put_void()));
        }
        return imaging && drawing && writing;
    }

    winrt::com_ptr<IDWriteTextFormat> Font(float size, bool bold) {
        winrt::com_ptr<IDWriteTextFormat> font;
        writing->CreateTextFormat(
            IsChinese() ? L"Microsoft YaHei UI" : L"Segoe UI", nullptr,
            bold ? DWRITE_FONT_WEIGHT_BOLD : DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size,
            IsChinese() ? L"zh-CN" : L"en-US", font.put());
        if (font) {
            font->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            font->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        return font;
    }
};

D2D1_COLOR_F SwitchColor(UINT32 rgb, float alpha = 1) {
    return {(rgb >> 16 & 255) / 255.0f, (rgb >> 8 & 255) / 255.0f,
            (rgb & 255) / 255.0f, alpha};
}
constexpr UINT32 kSwitchPanel = 0x1B1E25;
constexpr UINT32 kSwitchMint = 0x57D9A3;

// A dark panel with round corners and a soft shadow in a window of its own.
// Everything is measured in pixels.
class SwitchSurface {
public:
    int width = 0;   // with the shadow around it
    int height = 0;
    int margin = 0;  // room for the shadow
    winrt::com_ptr<ID2D1RenderTarget> target;
    winrt::com_ptr<ID2D1SolidColorBrush> brush;

    ~SwitchSurface() {
        if (dc_) {
            SelectObject(dc_, previous_);
            DeleteDC(dc_);
        }
        if (bitmap_) {
            DeleteObject(bitmap_);
        }
    }

    bool Create(SwitchTools& tools,
                float panelWidth,
                float panelHeight,
                float radius,
                float scale) {
        radius_ = radius;
        margin = static_cast<int>(std::ceil(26 * scale));
        width = static_cast<int>(std::ceil(panelWidth)) + 2 * margin;
        height = static_cast<int>(std::ceil(panelHeight)) + 2 * margin;
        panel = {static_cast<float>(margin), static_cast<float>(margin),
                 margin + panelWidth, margin + panelHeight};
        line_ = std::max(1.0f, std::floor(scale));

        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), width, -height, 1, 32,
                          BI_RGB};
        void* bits = nullptr;
        dc_ = CreateCompatibleDC(nullptr);
        bitmap_ =
            CreateDIBSection(dc_, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!dc_ || !bitmap_) {
            return false;
        }
        previous_ = SelectObject(dc_, bitmap_);
        bits_ = static_cast<UINT32*>(bits);

        if (FAILED(tools.imaging->CreateBitmap(
                width, height, GUID_WICPixelFormat32bppPBGRA,
                WICBitmapCacheOnLoad, image_.put()))) {
            return false;
        }
        // Without the graphics card: small pictures, and nothing to lose when
        // the display changes.
        const D2D1_RENDER_TARGET_PROPERTIES properties{
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            {DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED},
            96,
            96,
            D2D1_RENDER_TARGET_USAGE_NONE,
            D2D1_FEATURE_LEVEL_DEFAULT};
        if (FAILED(tools.drawing->CreateWicBitmapRenderTarget(
                image_.get(), properties, target.put())) ||
            FAILED(target->CreateSolidColorBrush(SwitchColor(0), brush.put()))) {
            return false;
        }
        target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);

        // What a blurred panel looks like some pixels below the real one.
        shade_.resize(static_cast<size_t>(width) * height);
        const float blur = 8 * scale;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                const float dx =
                    std::abs(x + 0.5f - width / 2.0f) - (panelWidth / 2 - radius);
                const float dy = std::abs(y + 0.5f - height / 2.0f - 4 * scale) -
                                 (panelHeight / 2 - radius);
                const float outside =
                    std::hypot(std::max(dx, 0.0f), std::max(dy, 0.0f)) +
                    std::min(std::max(dx, dy), 0.0f) - radius;
                // Nothing is left at the edge of the window.
                const float edge = std::min(
                    std::min(x + 0.5f, width - x - 0.5f),
                    std::min(y + 0.5f, height - y - 0.5f)) / (6 * scale);
                shade_[static_cast<size_t>(y) * width + x] = static_cast<BYTE>(
                    255 * 0.42f * 0.5f * std::erfc(outside / (1.414f * blur)) *
                    std::clamp(edge, 0.0f, 1.0f));
            }
        }
        return true;
    }

    // Draws the panel and, with draw, what is on it.
    template <typename F>
    bool Paint(F&& draw) {
        target->BeginDraw();
        target->SetTransform(D2D1::Matrix3x2F::Identity());
        target->Clear(SwitchColor(0, 0));
        const D2D1_ROUNDED_RECT shape{panel, radius_, radius_};
        brush->SetColor(SwitchColor(kSwitchPanel));
        target->FillRoundedRectangle(shape, brush.get());
        const float half = line_ / 2;
        const D2D1_ROUNDED_RECT rim{{panel.left + half, panel.top + half,
                                     panel.right - half, panel.bottom - half},
                                    radius_ - half,
                                    radius_ - half};
        brush->SetColor(SwitchColor(0xFFFFFF, 0.13f));
        target->DrawRoundedRectangle(rim, brush.get(), line_, nullptr);
        draw();
        if (FAILED(target->EndDraw())) {
            return false;
        }
        std::vector<UINT32> row(width);
        for (int y = 0; y < height; y++) {
            const WICRect part{0, y, width, 1};
            if (FAILED(image_->CopyPixels(&part, width * 4, width * 4,
                                          reinterpret_cast<BYTE*>(row.data())))) {
                return false;
            }
            const BYTE* shade = shade_.data() + static_cast<size_t>(y) * width;
            UINT32* out = bits_ + static_cast<size_t>(y) * width;
            for (int x = 0; x < width; x++) {
                const UINT32 alpha = row[x] >> 24;
                const UINT32 dark = shade[x] * (255 - alpha) / 255;
                out[x] = row[x] + (dark << 24);
            }
        }
        return true;
    }

    // Puts the picture on the screen. x and y: of the panel.
    bool Show(HWND hwnd, int x, int y, float opacity) const {
        POINT place{x - margin, y - margin};
        SIZE size{width, height};
        POINT source{};
        BLENDFUNCTION blend{
            AC_SRC_OVER, 0,
            static_cast<BYTE>(std::lround(std::clamp(opacity, 0.0f, 1.0f) * 255)),
            AC_SRC_ALPHA};
        return UpdateLayeredWindow(hwnd, nullptr, &place, &size, dc_, &source, 0,
                                   &blend, ULW_ALPHA);
    }


    D2D1_RECT_F panel{};

private:
    float radius_ = 0;
    float line_ = 1;
    HDC dc_ = nullptr;
    HBITMAP bitmap_ = nullptr;
    HGDIOBJ previous_ = nullptr;
    UINT32* bits_ = nullptr;
    winrt::com_ptr<IWICBitmap> image_;
    std::vector<BYTE> shade_;
};

float SwitchEase(float part) {
    part = 1 - std::clamp(part, 0.0f, 1.0f);
    return 1 - part * part * part;
}

// All skins side by side.
struct SwitchDrawer {
    HWND hwnd = nullptr;
    SwitchSurface surface;
    winrt::com_ptr<IDWriteTextFormat> font;
    winrt::com_ptr<IDWriteTextFormat> bold;
    std::vector<winrt::com_ptr<ID2D1Bitmap>> thumbs;
    float scale = 1;
    int columns = 2;
    float cellWidth = 0;
    float cellHeight = 0;
    float stepX = 0;
    float stepY = 0;
    float pad = 0;
    int x = 0;
    int y = 0;
    bool above = false;  // of a taskbar at the bottom
    int hot = -1;
    int pressed = -1;
    bool tracking = false;
    UINT key = 0;  // held down
    ULONGLONG opened = 0;
    ULONGLONG closing = 0;

    bool Create(SwitchTools& tools, float dpiScale) {
        scale = dpiScale;
        columns = kSkinCount <= 6 ? 2 : 3;
        const int rows = (kSkinCount + columns - 1) / columns;
        cellWidth = std::round((columns == 2 ? 216 : 174) * scale);
        cellHeight = std::round(cellWidth / 6);
        pad = std::round(13 * scale);
        stepX = cellWidth + std::round(11 * scale);
        stepY = cellHeight + std::round(32 * scale);
        if (!surface.Create(tools,
                            pad * 2 + stepX * (columns - 1) + cellWidth,
                            pad * 2 + stepY * rows - std::round(11 * scale),
                            std::round(12 * scale), scale)) {
            return false;
        }
        font = tools.Font(12 * scale, false);
        bold = tools.Font(12 * scale, true);
        if (!font || !bold) {
            return false;
        }
        for (int i = 0; i < kSkinCount; i++) {
            thumbs.push_back(Load(tools, kSkinList[i].thumb));
        }
        return true;
    }

    winrt::com_ptr<ID2D1Bitmap> Load(SwitchTools& tools, std::string_view text) {
        auto bytes = DecodeSwitchThumb(text);
        winrt::com_ptr<IWICStream> stream;
        winrt::com_ptr<IWICBitmapDecoder> decoder;
        winrt::com_ptr<IWICBitmapFrameDecode> frame;
        winrt::com_ptr<IWICFormatConverter> converter;
        winrt::com_ptr<ID2D1Bitmap> bitmap;
        // The bitmap has its own copy of the pixels afterwards.
        if (SUCCEEDED(tools.imaging->CreateStream(stream.put())) &&
            SUCCEEDED(stream->InitializeFromMemory(
                bytes.data(), static_cast<DWORD>(bytes.size()))) &&
            SUCCEEDED(tools.imaging->CreateDecoderFromStream(
                stream.get(), nullptr, WICDecodeMetadataCacheOnDemand,
                decoder.put())) &&
            SUCCEEDED(decoder->GetFrame(0, frame.put())) &&
            SUCCEEDED(tools.imaging->CreateFormatConverter(converter.put())) &&
            SUCCEEDED(converter->Initialize(
                frame.get(), GUID_WICPixelFormat32bppPBGRA,
                WICBitmapDitherTypeNone, nullptr, 0,
                WICBitmapPaletteTypeCustom))) {
            surface.target->CreateBitmapFromWicBitmap(converter.get(), nullptr,
                                                      bitmap.put());
        }
        return bitmap;
    }

    D2D1_RECT_F Cell(int index) const {
        const float left = surface.panel.left + pad + stepX * (index % columns);
        const float top = surface.panel.top + pad + stepY * (index / columns);
        return {left, top, left + cellWidth, top + cellHeight};
    }

    // Which skin is at a place in the window; the name belongs to it.
    int Find(int px, int py) const {
        for (int i = 0; i < kSkinCount; i++) {
            const auto cell = Cell(i);
            if (px >= cell.left - 4 * scale && px < cell.right + 4 * scale &&
                py >= cell.top - 4 * scale && py < cell.bottom + 22 * scale) {
                return i;
            }
        }
        return -1;
    }

    bool Paint(int current) {
        return surface.Paint([&] {
            auto* target = surface.target.get();
            auto* brush = surface.brush.get();
            const float radius = 7 * scale;
            for (int i = 0; i < kSkinCount; i++) {
                const auto cell = Cell(i);
                const D2D1_ROUNDED_RECT shape{cell, radius, radius};
                winrt::com_ptr<ID2D1BitmapBrush> picture;
                if (thumbs[i]) {
                    target->CreateBitmapBrush(thumbs[i].get(), picture.put());
                }
                if (picture) {
                    const auto size = thumbs[i]->GetSize();
                    picture->SetInterpolationMode(
                        D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                    picture->SetTransform(
                        D2D1::Matrix3x2F::Scale(cellWidth / size.width,
                                                cellHeight / size.height) *
                        D2D1::Matrix3x2F::Translation(cell.left, cell.top));
                    target->FillRoundedRectangle(shape, picture.get());
                } else {
                    brush->SetColor(SwitchColor(0xFFFFFF, 0.08f));
                    target->FillRoundedRectangle(shape, brush);
                }
                const bool marked = i == hot || i == current;
                const float gap = marked ? 3 * scale : 0;
                const float line = marked ? 2 * scale : std::max(scale, 1.0f);
                const auto color = i == current ? SwitchColor(kSwitchMint)
                                   : i == hot   ? SwitchColor(0xFFFFFF, 0.95f)
                                                : SwitchColor(0xFFFFFF, 0.12f);
                const float out = gap - line / 2;
                brush->SetColor(color);
                target->DrawRoundedRectangle(
                    {{cell.left - out, cell.top - out, cell.right + out,
                      cell.bottom + out},
                     radius + out,
                     radius + out},
                    brush, line, nullptr);
                brush->SetColor(i == current ? color
                                             : SwitchColor(0xFFFFFF,
                                                           i == hot ? 1 : 0.76f));
                const auto* name = GetSkinName(i);
                target->DrawText(
                    name, static_cast<UINT32>(wcslen(name)),
                    marked ? bold.get() : font.get(),
                    {cell.left + 2 * scale, cell.bottom + 4 * scale, cell.right,
                     cell.bottom + 22 * scale},
                    brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        });
    }
};

// The names passing by while the wheel turns.
struct SwitchLabel {
    HWND hwnd = nullptr;
    SwitchSurface surface;
    winrt::com_ptr<IDWriteTextFormat> font;
    winrt::com_ptr<IDWriteTextFormat> bold;
    HWND taskbar = nullptr;
    float scale = 1;
    int x = 0;
    int y = 0;
    // Counts on without end, so that the names go round.
    float from = 0;
    float to = 0;
    float painted = -1e9f;
    ULONGLONG shown = 0;
    ULONGLONG turned = 0;
    ULONGLONG released = 0;
    ULONGLONG closing = 0;

    bool Create(SwitchTools& tools, float dpiScale) {
        scale = dpiScale;
        const float height = std::round(34 * scale);
        if (!surface.Create(tools, std::round(306 * scale), height, height / 2,
                            scale)) {
            return false;
        }
        font = tools.Font(12.5f * scale, false);
        bold = tools.Font(12.5f * scale, true);
        for (const auto& item : {font, bold}) {
            if (!item) {
                return false;
            }
            item->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        }
        return true;
    }

    float Position(ULONGLONG now) const {
        return from + (to - from) * SwitchEase((now - turned) / 300.0f);
    }

    bool Paint(float position) {
        painted = position;
        return surface.Paint([&] {
            auto* target = surface.target.get();
            auto* brush = surface.brush.get();
            const auto& panel = surface.panel;
            const float middle = (panel.left + panel.right) / 2;
            const float step = 96 * scale;
            const int first = static_cast<int>(std::floor(position)) - 1;
            for (int i = first; i <= first + 3; i++) {
                const float away = std::abs(i - position);
                const float share = std::max(1 - away, 0.0f);
                const float fade = std::clamp((1.5f - away) / 0.4f, 0.0f, 1.0f);
                if (fade <= 0) {
                    continue;
                }
                const auto* name =
                    GetSkinName((i % kSkinCount + kSkinCount) % kSkinCount);
                const float x = middle + (i - position) * step;
                const float y = (panel.top + panel.bottom) / 2 - 0.5f * scale;
                const float size = 1 + 0.1f * share;
                target->SetTransform(
                    D2D1::Matrix3x2F::Scale(size, size, D2D1::Point2F(x, y)));
                brush->SetColor(
                    SwitchColor(0xFFFFFF, (0.45f + 0.55f * share) * fade));
                target->DrawText(name, static_cast<UINT32>(wcslen(name)),
                                 share > 0.5f ? bold.get() : font.get(),
                                 {x - step / 2, panel.top, x + step / 2,
                                  y * 2 - panel.top},
                                 brush);
            }
            target->SetTransform(D2D1::Matrix3x2F::Identity());
            brush->SetColor(SwitchColor(kSwitchMint));
            target->FillRoundedRectangle(
                {{middle - 11 * scale, panel.bottom - 4.5f * scale,
                  middle + 11 * scale, panel.bottom - 2.5f * scale},
                 scale,
                 scale},
                brush);
        });
    }
};

class SkinSwitcher {
public:
    // Until stop is set.
    void Run(HANDLE stop) {
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        // Not a single-threaded one: this could be the first of the process,
        // which others rely on.
        const bool apartment =
            SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&g_switchWindow), &module_);
        WNDCLASSEXW info{.cbSize = sizeof(info)};
        info.lpfnWndProc = WindowProc;
        info.hInstance = module_;
        info.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        info.lpszClassName = kSwitchClass;
        if (RegisterClassExW(&info)) {
            hwnd_ = CreateWindowExW(0, kSwitchClass, kSwitchClass, 0, 0, 0, 0, 0,
                                    HWND_MESSAGE, nullptr, module_, this);
            g_switchWindow = hwnd_;
            const HWINEVENTHOOK front = SetWinEventHook(
                EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                OnForeground, 0, 0, WINEVENT_OUTOFCONTEXT);
            if (hwnd_) {
                LookForBars();
            }
            while (hwnd_ && MsgWaitForMultipleObjectsEx(
                                1, &stop, INFINITE, QS_ALLINPUT,
                                MWMO_INPUTAVAILABLE) == WAIT_OBJECT_0 + 1) {
                MSG message;
                while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                    TranslateMessage(&message);
                    DispatchMessageW(&message);
                }
            }
            g_switchWindow = nullptr;
            if (front) {
                UnhookWinEvent(front);
            }
            DestroyDrawer();
            DestroyLabel();
            if (hwnd_) {
                DestroyWindow(hwnd_);
            }
            // No window may be left whose code is about to go away.
            UnregisterClassW(kSwitchClass, module_);
        }
        tools_ = {};
        if (apartment) {
            CoUninitialize();
        }
    }

private:
    enum Timer : UINT_PTR { kFrame = 1, kPreview, kLeave, kWatch, kBars };

    static void CALLBACK OnForeground(HWINEVENTHOOK,
                                      DWORD,
                                      HWND hwnd,
                                      LONG,
                                      LONG,
                                      DWORD,
                                      DWORD) {
        // The drawer gives the front back to this one.
        WCHAR name[64]{};
        if (hwnd && !IsSurfWindow(hwnd) &&
            GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
            wcscmp(name, kSwitchClass) != 0 && !IsTaskbarClass(name)) {
            g_lastForeground = hwnd;
        }
    }

    // Explorer makes a taskbar for every display and may restart them. Often at
    // first, while it is starting, then only now and then.
    void LookForBars() {
        const auto found = AttachNewBars();
        if (found.attached > 0) {
            ChangeWhenDue();
        }
        // Processes with nothing but folder windows never get a taskbar.
        const bool waiting = found.missing > 0 || found.attached == 0;
        tries_ = waiting ? tries_ + 1 : 0;
        SetTimer(hwnd_, kBars,
                 !waiting               ? 2500
                 : tries_ < 60          ? 500
                 : found.missing > 0    ? 5000
                                        : 60000,
                 nullptr);
    }

    // The next skin after some minutes, or one for the day and one for the night.
    void ChangeWhenDue() {
        if (drawer_ || label_) {
            return;
        }
        const int next = GetDueSkin();
        if (next >= 0) {
            ChooseSkin(next, 0);
            SaveSkinChoice();
        }
    }

    static LRESULT CALLBACK WindowProc(HWND hwnd,
                                       UINT message,
                                       WPARAM wParam,
                                       LPARAM lParam) {
        if (message == WM_NCCREATE) {
            SetWindowLongPtrW(
                hwnd, GWLP_USERDATA,
                reinterpret_cast<LONG_PTR>(
                    reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams));
        }
        auto* self = reinterpret_cast<SkinSwitcher*>(
            GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        if (self) {
            try {
                if (self->Handle(hwnd, message, wParam, lParam)) {
                    return 0;
                }
            } catch (...) {
                // Out of memory: do without.
                self->failed_ = true;
            }
        }
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }

    bool Handle(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
        if (hwnd == hwnd_) {
            const HWND taskbar = reinterpret_cast<HWND>(wParam);
            if (message == kSwitchOpen) {
                Open(taskbar, static_cast<int>(lParam));
                return true;
            }
            if (message == kSwitchTurn) {
                Turn(taskbar, static_cast<short>(LOWORD(lParam)),
                     static_cast<short>(HIWORD(lParam)));
                return true;
            }
            if (message == kSwitchBars || (message == WM_TIMER && wParam == kBars)) {
                LookForBars();
                return true;
            }
            return false;
        }
        if (drawer_ && hwnd == drawer_->hwnd) {
            return HandleDrawer(message, wParam, lParam);
        }
        if (label_ && hwnd == label_->hwnd && message == WM_TIMER) {
            StepLabel();
            return true;
        }
        return false;
    }

    // Right where it will be: moving to a display with another scale later would
    // bring WM_DPICHANGED.
    HWND CreatePanel(DWORD style, const SwitchSurface& surface, POINT place) {
        const HWND hwnd = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | style,
            kSwitchClass, L"WindhawkTaskbarSkin", WS_POPUP,
            place.x - surface.margin, place.y - surface.margin, surface.width,
            surface.height, nullptr, nullptr, module_, this);
        RememberSurfWindow(hwnd);
        return hwnd;
    }

    static float ScaleOf(HWND taskbar) {
        const UINT dpi = GetDpiForWindow(taskbar);
        return std::clamp((dpi ? dpi : 96) / 96.0f, 1.0f, 4.0f);
    }

    // Next to the taskbar, with the middle near x but on the display.
    static bool Place(HWND taskbar,
                      int x,
                      const SwitchSurface& surface,
                      float scale,
                      POINT* place,
                      bool* above) {
        RECT bar{};
        MONITORINFO monitor{.cbSize = sizeof(monitor)};
        if (!GetWindowRect(taskbar, &bar) ||
            !GetMonitorInfoW(MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST),
                             &monitor)) {
            return false;
        }
        const auto& screen = monitor.rcMonitor;
        const int width = surface.width - 2 * surface.margin;
        const int height = surface.height - 2 * surface.margin;
        const int gap = static_cast<int>(std::lround(8 * scale));
        place->x = std::max(
            std::min(x - width / 2, static_cast<int>(screen.right) - gap - width),
            static_cast<int>(screen.left) + gap);
        *above = bar.top + bar.bottom > screen.top + screen.bottom;
        place->y = *above ? bar.top - gap - height : bar.bottom + gap;
        return true;
    }

    // --- The drawer ---

    void Open(HWND taskbar, int x) {
        const ULONGLONG now = GetTickCount64();
        if (drawer_) {
            Close(false);
            return;
        }
        // The first click of the pair has just closed it.
        if (now - leftDrawer_ < GetDoubleClickTime() + 150 || failed_ ||
            !IsWindow(taskbar) || !tools_.Prepare()) {
            return;
        }
        DestroyLabel();
        auto drawer = std::make_unique<SwitchDrawer>();
        POINT place;
        if (!drawer->Create(tools_, ScaleOf(taskbar)) ||
            !Place(taskbar, x, drawer->surface, drawer->scale, &place,
                   &drawer->above) ||
            !drawer->Paint(GetChosenSkin())) {
            return;
        }
        drawer->x = place.x;
        drawer->y = place.y;
        drawer->opened = now;
        drawer->hwnd = CreatePanel(0, drawer->surface, place);
        if (!drawer->hwnd) {
            return;
        }
        drawer_ = std::move(drawer);
        StepDrawer();
        SetWindowPos(drawer_->hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        // Esc and a click elsewhere then reach it. The user has just clicked on
        // the taskbar, so Explorer may do this.
        SetForegroundWindow(drawer_->hwnd);
        SetTimer(drawer_->hwnd, kFrame, USER_TIMER_MINIMUM, nullptr);
        for (const int button : {VK_LBUTTON, VK_RBUTTON, VK_MBUTTON}) {
            GetAsyncKeyState(button);  // forgets the double click
        }
        SetTimer(drawer_->hwnd, kWatch, 60, nullptr);
    }

    void DestroyDrawer() {
        if (!drawer_) {
            return;
        }
        PreviewSkin(-1);
        const HWND hwnd = drawer_->hwnd;
        // Before the window: its last messages find nothing anymore.
        drawer_ = nullptr;
        ForgetSurfWindow(hwnd);
        DestroyWindow(hwnd);
    }

    void Close(bool giveBack) {
        if (!drawer_ || drawer_->closing) {
            return;
        }
        drawer_->closing = GetTickCount64();
        PreviewSkin(-1);
        for (const auto timer : {kPreview, kLeave, kWatch}) {
            KillTimer(drawer_->hwnd, timer);
        }
        SetTimer(drawer_->hwnd, kFrame, USER_TIMER_MINIMUM, nullptr);
        const HWND last = g_lastForeground;
        if (giveBack && GetForegroundWindow() == drawer_->hwnd &&
            IsWindow(last) && IsWindowVisible(last) && !IsIconic(last)) {
            SetForegroundWindow(last);
        }
    }

    void StepDrawer() {
        auto& drawer = *drawer_;
        const ULONGLONG now = GetTickCount64();
        float open = SwitchEase((now - drawer.opened) / 170.0f);
        float opacity = open;
        if (drawer.closing) {
            opacity = open * (1 - (now - drawer.closing) / 120.0f);
            if (opacity <= 0) {
                DestroyDrawer();
                return;
            }
        }
        const int slide =
            static_cast<int>(std::lround(8 * drawer.scale * (1 - open)));
        drawer.surface.Show(drawer.hwnd, drawer.x,
                            drawer.y + (drawer.above ? slide : -slide), opacity);
        if (open >= 1 && !drawer.closing) {
            KillTimer(drawer.hwnd, kFrame);
        }
    }

    void SetHot(int index, UINT wait) {
        auto& drawer = *drawer_;
        if (drawer.closing || index == drawer.hot) {
            return;
        }
        drawer.hot = index;
        drawer.Paint(GetChosenSkin());
        StepDrawer();
        if (drawer_) {
            // Not for those the mouse only crosses.
            SetTimer(drawer_->hwnd, kPreview, wait, nullptr);
        }
    }

    void Take(int index) {
        if (index < 0 || index >= kSkinCount || drawer_->closing) {
            return;
        }
        ChooseSkin(index, 0);
        SaveSkinChoice();
        drawer_->hot = -1;
        drawer_->Paint(index);
        Close(true);
    }

    bool HandleDrawer(UINT message, WPARAM wParam, LPARAM lParam) {
        auto& drawer = *drawer_;
        const HWND hwnd = drawer.hwnd;
        const int found = drawer.Find(static_cast<short>(LOWORD(lParam)),
                                      static_cast<short>(HIWORD(lParam)));
        switch (message) {
            case WM_TIMER:
                if (wParam == kFrame) {
                    StepDrawer();
                } else if (wParam == kPreview) {
                    KillTimer(hwnd, kPreview);
                    if (!drawer.closing) {
                        PreviewSkin(drawer.hot);
                    }
                } else if (wParam == kLeave) {
                    KillTimer(hwnd, kLeave);
                    SetHot(-1, USER_TIMER_MINIMUM);
                } else if (wParam == kWatch) {
                    Watch();
                }
                return true;
            case WM_MOUSEMOVE:
                if (!drawer.tracking) {
                    TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd, 0};
                    drawer.tracking = TrackMouseEvent(&track);
                }
                KillTimer(hwnd, kLeave);
                // Between two of them the last one stays.
                if (found >= 0) {
                    SetHot(found, 70);
                }
                return true;
            case WM_MOUSELEAVE:
                drawer.tracking = false;
                SetTimer(hwnd, kLeave, 150, nullptr);
                return true;
            case WM_LBUTTONDOWN: {
                const auto& panel = drawer.surface.panel;
                const int px = static_cast<short>(LOWORD(lParam));
                const int py = static_cast<short>(HIWORD(lParam));
                if (px < panel.left || px >= panel.right || py < panel.top ||
                    py >= panel.bottom) {
                    // Only the shadow.
                    leftDrawer_ = GetTickCount64();
                    Close(true);
                    return true;
                }
                drawer.pressed = found;
                return true;
            }
            case WM_LBUTTONUP:
                if (found >= 0 && found == drawer.pressed) {
                    Take(found);
                }
                drawer.pressed = -1;
                return true;
            case WM_KEYDOWN:
                drawer.key = static_cast<UINT>(wParam);
                Move(drawer.key);
                return true;
            case WM_KEYUP:
                // Those that close it only now, or the app that comes to the
                // front would get the rest of the key press.
                if (std::exchange(drawer.key, 0) == wParam) {
                    if (wParam == VK_ESCAPE) {
                        Close(true);
                    } else if (wParam == VK_RETURN || wParam == VK_SPACE) {
                        Take(drawer.hot >= 0 ? drawer.hot : GetChosenSkin());
                    }
                }
                return true;
            case WM_ACTIVATE:
                if (LOWORD(wParam) == WA_INACTIVE && !drawer.closing) {
                    leftDrawer_ = GetTickCount64();
                    Close(false);
                }
                return true;
            case WM_DISPLAYCHANGE:
                Close(false);
                return true;
            case WM_DPICHANGED:
                if (std::abs(LOWORD(wParam) / 96.0f - drawer.scale) > 0.01f) {
                    Close(false);
                }
                return true;
            case WM_CLOSE:
                Close(true);
                return true;
        }
        return false;
    }

    void Move(UINT key) {
        const auto& drawer = *drawer_;
        const int hot = drawer.hot >= 0 ? drawer.hot : GetChosenSkin();
        const int step = key == VK_LEFT    ? -1
                         : key == VK_RIGHT ? 1
                         : key == VK_UP    ? -drawer.columns
                         : key == VK_DOWN  ? drawer.columns
                                           : 0;
        if (step && hot + step >= 0 && hot + step < kSkinCount) {
            SetHot(hot + step, 70);
        }
    }

    // For clicks that take the front from nobody, and in case Windows has not
    // let the drawer have it.
    void Watch() {
        const auto& drawer = *drawer_;
        const RECT rect{drawer.x, drawer.y,
                        drawer.x + drawer.surface.width - 2 * drawer.surface.margin,
                        drawer.y + drawer.surface.height - 2 * drawer.surface.margin};
        POINT point;
        bool clicked = false;
        for (const int button : {VK_LBUTTON, VK_RBUTTON, VK_MBUTTON}) {
            // Now or since the last look.
            clicked = GetAsyncKeyState(button) != 0 || clicked;
        }
        if (clicked && GetCursorPos(&point) && !PtInRect(&rect, point)) {
            leftDrawer_ = GetTickCount64();
            Close(false);
        }
    }

    // --- The wheel ---

    void Turn(HWND taskbar, int x, int direction) {
        if (drawer_ || !direction || !IsWindow(taskbar)) {
            return;
        }
        direction = direction > 0 ? 1 : -1;
        const ULONGLONG now = GetTickCount64();
        const int before = GetChosenSkin();
        ChooseSkin((before + direction + kSkinCount) % kSkinCount, direction);
        if (label_ && label_->taskbar != taskbar) {
            DestroyLabel();
        }
        if (GetAsyncKeyState(VK_MENU) < 0 && !masked_) {
            // Otherwise the app in front takes the release of Alt for a wish to
            // see its menu. The key does not exist. Once for every press.
            masked_ = true;
            INPUT inputs[2]{};
            for (auto& input : inputs) {
                input.type = INPUT_KEYBOARD;
                input.ki.wVk = 0xE8;
            }
            inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
            SendInput(2, inputs, sizeof(INPUT));
        }
        if (!label_ && !ShowLabel(taskbar, x, before)) {
            masked_ = false;
            SaveSkinChoice();
            return;
        }
        auto& label = *label_;
        label.from = label.Position(now);
        label.to += direction;
        label.turned = label.released = now;
        label.closing = 0;
    }

    bool ShowLabel(HWND taskbar, int x, int position) {
        RECT bar{};
        if (failed_ || !tools_.Prepare() || !GetWindowRect(taskbar, &bar)) {
            return false;
        }
        auto label = std::make_unique<SwitchLabel>();
        POINT place;
        bool above;
        if (!label->Create(tools_, ScaleOf(taskbar)) ||
            !Place(taskbar, bar.left + x, label->surface, label->scale, &place,
                   &above)) {
            return false;
        }
        label->taskbar = taskbar;
        label->x = place.x;
        label->y = place.y;
        label->from = label->to = static_cast<float>(position);
        label->shown = GetTickCount64();
        label->hwnd = CreatePanel(WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                                  label->surface, place);
        if (!label->hwnd) {
            return false;
        }
        label_ = std::move(label);
        SetTimer(label_->hwnd, kFrame, USER_TIMER_MINIMUM, nullptr);
        SetWindowPos(label_->hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        return true;
    }

    void StepLabel() {
        auto& label = *label_;
        const ULONGLONG now = GetTickCount64();
        if (GetAsyncKeyState(VK_LMENU) >= 0) {
            masked_ = false;
        } else if (now - label.turned < 4000) {
            label.released = now;
        }
        if (!label.closing && now - label.released > 450) {
            label.closing = now;
            SaveSkinChoice();
        }
        float opacity = std::min((now - label.shown) / 120.0f, 1.0f);
        if (label.closing) {
            opacity *= 1 - (now - label.closing) / 220.0f;
            if (opacity <= 0) {
                DestroyLabel();
                return;
            }
        }
        const float position = label.Position(now);
        const bool moved = position != label.painted;
        if (moved) {
            label.Paint(position);
        }
        if (moved || opacity != opacity_) {
            opacity_ = opacity;
            label.surface.Show(label.hwnd, label.x, label.y, opacity);
        }
    }

    void DestroyLabel() {
        if (!label_) {
            return;
        }
        SaveSkinChoice();
        const HWND hwnd = label_->hwnd;
        label_ = nullptr;
        opacity_ = -1;
        masked_ = false;
        ForgetSurfWindow(hwnd);
        DestroyWindow(hwnd);
    }

    HMODULE module_ = nullptr;
    HWND hwnd_ = nullptr;
    SwitchTools tools_;
    std::unique_ptr<SwitchDrawer> drawer_;
    std::unique_ptr<SwitchLabel> label_;
    float opacity_ = -1;
    bool masked_ = false;
    ULONGLONG leftDrawer_ = 0;
    int tries_ = 0;
    bool failed_ = false;
};

// Mapping between taskbar windows and their XAML content, adapted from the
// taskbar mods by m417z (GPL-3.0).
void* CTaskBand_ITaskListWndSite_vftable;

void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis,
                                                           void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr[0]) {
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;

#if defined(_M_X64)
    {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
        if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
            if (taskbarHostSharedPtr[1]) {
                std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
            }
            return nullptr;
        }
    }
#elif defined(_M_ARM64)
    {
        // pacibsp
        // stp fp, lr, [sp, #-0x10]!
        // mov fp, sp
        // ldr x8, [x0, #XX]!
        const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
        if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
            if (taskbarHostSharedPtr[1]) {
                std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
            }
            return nullptr;
        }
    }
#else
#error "Unsupported architecture"
#endif

    auto* taskbarElementIUnknown =
        *(IUnknown**)((BYTE*)taskbarHostSharedPtr[0] +
                      taskbarElementIUnknownOffset);

    // Not set yet while Explorer is starting.
    if (!taskbarElementIUnknown) {
        if (taskbarHostSharedPtr[1]) {
            std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
        }
        return nullptr;
    }

    FrameworkElement taskbarElement = nullptr;
    taskbarElementIUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(taskbarElement));

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    if (taskbarHostSharedPtr[1]) {
        std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
    }

    return result;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSwWnd = (HWND)GetProp(hTaskbarWnd, L"TaskbandHWND");
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    if (!taskBand) {
        return nullptr;
    }

    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                      taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd) {
    HWND hTaskSwWnd =
        (HWND)FindWindowEx(hSecondaryTaskbarWnd, nullptr, L"WorkerW", nullptr);
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    if (!taskBand) {
        return nullptr;
    }

    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CSecondaryTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CSecondaryTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                               taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        void* procParam;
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

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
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
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
    };

    return HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}
XamlRoot GetXamlRootForTaskbar(HWND hwnd) {
    WCHAR className[64]{};
    GetClassNameW(hwnd, className, ARRAYSIZE(className));
    return _wcsicmp(className, L"Shell_TrayWnd") == 0
               ? GetTaskbarXamlRoot(hwnd)
               : GetSecondaryTaskbarXamlRoot(hwnd);
}

// ------------------------------------------------------------------ the taskbar
// Everything from here on runs on the thread of the taskbar if not said
// otherwise.

// Depth first, without what this mod has added.
template <typename F>
bool WalkElements(const FrameworkElement& element, int depth, F&& visit) {
    if (!element || depth <= 0) {
        return false;
    }
    if (visit(element)) {
        return true;
    }
    const int count = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        if (WalkElements(Media::VisualTreeHelper::GetChild(element, i)
                             .try_as<FrameworkElement>(),
                         depth - 1, visit)) {
            return true;
        }
    }
    return false;
}

constexpr WCHAR kHostName[] = L"WindhawkTaskbarSkinHost";

// The grid with the background of the taskbar. What is added to it lies below
// the buttons, the clock and the tray.
Controls::Grid FindBackgroundGrid(HWND taskbar) {
    const auto root = GetXamlRootForTaskbar(taskbar);
    const auto content =
        root ? root.Content().try_as<FrameworkElement>() : nullptr;
    Controls::Grid grid{nullptr};
    WalkElements(content, 32, [&](const FrameworkElement& element) {
        if (element.Name() != L"BackgroundFill" ||
            !element.try_as<Shapes::Rectangle>()) {
            return false;
        }
        const auto parent = Media::VisualTreeHelper::GetParent(element);
        for (DependencyObject current = parent; current;
             current = Media::VisualTreeHelper::GetParent(current)) {
            if (winrt::get_class_name(current) == L"Taskbar.TaskbarBackground") {
                grid = parent.try_as<Controls::Grid>();
                break;
            }
        }
        return grid != nullptr;
    });
    return grid;
}

// All text with its icons: the clock, the tray, labels of buttons, widgets.
void FindTexts(Bar& bar) {
    bar.texts.clear();
    const auto root = bar.grid.XamlRoot();
    const auto content =
        root ? root.Content().try_as<FrameworkElement>() : nullptr;
    std::function<void(const FrameworkElement&, int)> walk =
        [&](const FrameworkElement& element, int depth) {
            if (!element || depth <= 0 || element == bar.host ||
                element.Visibility() != Visibility::Visible) {
                return;
            }
            if (auto text = element.try_as<Controls::TextBlock>()) {
                if (bar.texts.size() < 400 && !text.Text().empty()) {
                    bar.texts.push_back(text);
                }
                return;
            }
            const int count = Media::VisualTreeHelper::GetChildrenCount(element);
            for (int i = 0; i < count; i++) {
                walk(Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>(),
                     depth - 1);
            }
        };
    walk(content, 32);
}

// Where there is text, per column: there the pictures stay quiet and dark. Also
// below the windows other programs have put into the taskbar.
std::vector<float> FindCalm(Bar& bar, int width, double scale) {
    std::vector<float> calm(width);
    const float unit = static_cast<float>(scale * 48 / kSurfHeight);
    auto add = [&](double left, double right) {
        const float from = static_cast<float>(left);
        const float to = static_cast<float>(right);
        for (int x = std::max(static_cast<int>(from - 40 * unit), 0);
             x < std::min(static_cast<int>(to + 40 * unit), width); x++) {
            calm[x] = std::max(
                calm[x], SurfStep(from - 40 * unit, from + 6 * unit, x) *
                             SurfStep(to + 40 * unit, to - 6 * unit, x));
        }
    };
    if (--bar.textWait <= 0) {
        bar.textWait = 5;
        FindTexts(bar);
    }
    for (const auto& text : bar.texts) {
        try {
            if (text.IsLoaded() && text.ActualWidth() >= 4) {
                const double x =
                    text.TransformToVisual(bar.grid).TransformPoint({0, 0}).X;
                // Something out of sight may be anywhere.
                if (x > -100 && x < width / scale + 100) {
                    add(x * scale, (x + text.ActualWidth()) * scale);
                }
            }
        } catch (...) {
            // Explorer is just replacing this part.
        }
    }
    struct Context {
        RECT taskbar;
        std::vector<RECT> rects;
    } context;
    if (GetWindowRect(bar.window, &context.taskbar)) {
        EnumChildWindows(
            bar.window,
            [](HWND hwnd, LPARAM param) -> BOOL {
                auto& context = *reinterpret_cast<Context*>(param);
                DWORD process = 0;
                GetWindowThreadProcessId(hwnd, &process);
                RECT rect{};
                if (process != GetCurrentProcessId() && IsWindowVisible(hwnd) &&
                    GetWindowRect(hwnd, &rect) && rect.right - rect.left > 4) {
                    try {
                        context.rects.push_back(rect);
                    } catch (...) {
                        return FALSE;
                    }
                }
                return TRUE;
            },
            reinterpret_cast<LPARAM>(&context));
        for (const auto& rect : context.rects) {
            add(rect.left - context.taskbar.left,
                rect.right - context.taskbar.left);
        }
    }
    return calm;
}

// Windows other programs have put into the taskbar, such as lyrics, end up
// below its content when Explorer restarts. There the water would cover them
// and they get no clicks. Not on the thread of the taskbar: there this waits for
// those programs.
void RaiseTaskbarGuests(HWND taskbar) {
    HWND hwnd = FindWindowExW(
        taskbar, nullptr,
        L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr);
    std::vector<HWND> guests;
    while (hwnd && guests.size() < 16 &&
           (hwnd = GetWindow(hwnd, GW_HWNDNEXT))) {
        DWORD process = 0;
        GetWindowThreadProcessId(hwnd, &process);
        if (process && process != GetCurrentProcessId() &&
            IsWindowVisible(hwnd)) {
            guests.push_back(hwnd);
        }
    }
    for (HWND guest : guests) {
        SetWindowPos(guest, HWND_TOP, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                         SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
    }
}

// Whether there is nothing but the taskbar itself: no button, no clock.
bool IsEmptyTaskbarPlace(DependencyObject current) {
    while (current) {
        const auto name = winrt::get_class_name(current);
        if (name == L"Taskbar.TaskbarFrame") {
            return true;
        }
        if (!std::wstring_view(name).starts_with(L"Taskbar.TaskbarBackground") &&
            current.try_as<Controls::Control>()) {
            return false;
        }
        current = Media::VisualTreeHelper::GetParent(current);
    }
    return false;
}

void HideBackground(Bar& bar) {
    if (bar.hidden.empty()) {
        for (const auto& child : bar.grid.Children()) {
            const auto shape = child.try_as<Shapes::Rectangle>();
            if (shape && (shape.Name() == L"BackgroundFill" ||
                          shape.Name() == L"BackgroundStroke")) {
                bar.hidden.push_back({shape});
            }
        }
    }
    for (auto& [shape, opacity] : bar.hidden) {
        // Explorer or another mod may have set it again.
        if (shape.Opacity() != 0) {
            opacity = shape.ReadLocalValue(UIElement::OpacityProperty());
            shape.Opacity(0);
        }
    }
}

void ShowBackground(Bar& bar) {
    for (const auto& [shape, opacity] : bar.hidden) {
        try {
            // Nothing to put back if it was hidden before.
            if (!opacity || shape.Opacity() != 0) {
                continue;
            }
            if (opacity == DependencyProperty::UnsetValue()) {
                shape.ClearValue(UIElement::OpacityProperty());
            } else {
                shape.SetValue(UIElement::OpacityProperty(), opacity);
            }
        } catch (...) {
        }
    }
    bar.hidden.clear();
}

bool IsLightMode() {
    DWORD light = 0;
    DWORD size = sizeof(light);
    RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size);
    return light != 0;
}

void SetTheme(Bar::Theme& theme,
              const FrameworkElement& element,
              ElementTheme wanted) {
    if (element.RequestedTheme() == wanted) {
        return;
    }
    theme.before =
        element.ReadLocalValue(FrameworkElement::RequestedThemeProperty());
    theme.element = element;
    element.RequestedTheme(wanted);
}

void ResetTheme(Bar::Theme& theme) {
    const auto element = std::exchange(theme.element, nullptr);
    const auto before = std::exchange(theme.before, nullptr);
    if (!element) {
        return;
    }
    try {
        if (before == DependencyProperty::UnsetValue()) {
            element.ClearValue(FrameworkElement::RequestedThemeProperty());
        } else if (winrt::unbox_value_or(before, ElementTheme::Default) ==
                   ElementTheme::Default) {
            element.RequestedTheme(ElementTheme::Default);
        } else {
            // Explorer sets the one of Windows, and that may have changed.
            element.RequestedTheme(IsLightMode() ? ElementTheme::Light
                                                 : ElementTheme::Dark);
        }
    } catch (...) {
    }
}

// In the light Windows mode the text of the taskbar is black. While a dark skin
// lies behind it, this taskbar gets the colors of the dark mode, except for its
// background, which Explorer would otherwise mix from the wrong ones.
void ShowLightText(Bar& bar, bool wanted) {
    if (!wanted) {
        ResetTheme(bar.content);
        ResetTheme(bar.background);
        return;
    }
    const auto root = bar.host.XamlRoot();
    const auto content =
        root ? root.Content().try_as<FrameworkElement>() : nullptr;
    if (!content) {
        return;
    }
    for (DependencyObject current = bar.grid; current;
         current = Media::VisualTreeHelper::GetParent(current)) {
        const auto element = current.try_as<FrameworkElement>();
        if (element &&
            winrt::get_class_name(current) == L"Taskbar.TaskbarBackground") {
            // Not if another mod has given it a theme of its own.
            if (bar.background.element ||
                element.RequestedTheme() == ElementTheme::Default) {
                SetTheme(bar.background, element, ElementTheme::Light);
            }
            break;
        }
    }
    SetTheme(bar.content, content, ElementTheme::Dark);
}

void RemoveTarget(Bar& bar) {
    if (auto target = std::exchange(bar.target, nullptr)) {
        {
            std::lock_guard<std::mutex> lock(target->lock);
            target->removed = true;
        }
        {
            std::lock_guard<std::mutex> lock(g_surfMutex);
            std::erase(g_surfTargets, target);
        }
        DestroySurfWindow(target->window);
        if (GetSurfPicture() != SurfPicture::waves) {
            WakeSurfThread();  // so that it lets go of it, too
        }
    }
}

// Whether the taskbars hide themselves.
std::atomic<bool> g_autoHide = false;

// Once a second: size, place, text and whether anybody can see the picture.
void UpdateBar(Bar& bar) {
    const auto settings = GetSettings();
    const auto root = bar.host.XamlRoot();
    const double scale = root ? root.RasterizationScale() : 0;
    const int width =
        static_cast<int>(std::lround(bar.host.ActualWidth() * scale));
    const int height =
        static_cast<int>(std::lround(bar.host.ActualHeight() * scale));
    RECT rect{};
    MONITORINFO monitor{.cbSize = sizeof(monitor)};
    if (width < 100 || height < 10 || width > 16384 || height > 200 ||
        !GetWindowRect(bar.window, &rect) ||
        !GetMonitorInfoW(MonitorFromWindow(bar.window, MONITOR_DEFAULTTONEAREST),
                         &monitor)) {
        RemoveTarget(bar);
        bar.image.Visibility(Visibility::Collapsed);
        ShowBackground(bar);
        ShowLightText(bar, false);
        return;
    }
    // Nobody is waiting for the picture while the display is off.
    const winrt::Windows::Foundation::TimeSpan pause =
        std::chrono::seconds(g_surfDisplayOff ? 3 : 1);
    if (bar.timer.Interval() != pause) {
        bar.timer.Interval(pause);
    }
    // Below that opacity more of the light taskbar is seen than of the skin.
    ShowLightText(bar, settings.strength >= 60 &&
                           GetSurfPicture() != SurfPicture::waves &&
                           IsLightMode());
    if (settings.hideBackground) {
        HideBackground(bar);
    }

    bool locked = false;
    auto rest = GetSurfRest(bar.window, locked);
    if (rest == SurfRest::no && g_surfDisplayOff) {
        rest = SurfRest::still;
    }
    const bool sameSize = bar.target && bar.target->width == width &&
                          bar.target->height == height;
    if (sameSize &&
        (rest == SurfRest::covered || locked || g_surfDisplayOff)) {
        // Nothing else matters until somebody sees it again. While it is hidden,
        // a taskbar may even lie on another display.
        SetSurfRest(*bar.target, rest);
        return;
    }

    SYSTEM_POWER_STATUS power{};
    g_eco = settings.eco == Eco::always ||
            (settings.eco == Eco::battery && GetSystemPowerStatus(&power) &&
             power.ACLineStatus == 0);

    SkinView view;
    view.width = width;
    view.height = height;
    view.calm = FindCalm(bar, width, scale);
    view.up = rect.top > monitor.rcMonitor.top + 2;
    view.pace = settings.pace == Pace::quiet    ? 0.6f
                : settings.pace == Pace::lively ? 1.6f
                                                : 1.0f;
    // One that hides itself would leave behind what it shows beyond its edge.
    const int spill = g_autoHide ? 0 : settings.spill;

    auto place = [&](const SurfTarget& target) {
        return POINT{rect.left, target.up ? rect.bottom - height - target.below
                                          : rect.top + height};
    };
    if (auto target = bar.target;
        sameSize && target->up == view.up && target->spill == spill) {
        if (target->left != rect.left || target->top != rect.top) {
            target->left = rect.left;
            target->top = rect.top;
            if (target->window) {
                const POINT to = place(*target);
                SetWindowPos(target->window, nullptr, to.x, to.y, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
        }
        {
            std::lock_guard<std::mutex> lock(target->lock);
            view.below = target->skinBelow;
            target->view = std::move(view);
            target->viewChanged = true;
        }
        SetSurfRest(*target, rest);
        return;
    }

    RemoveTarget(bar);
    bar.image.Visibility(Visibility::Collapsed);
    bar.bitmap = Media::Imaging::WriteableBitmap(width, height);
    bar.image.Source(bar.bitmap);
    bar.image.Width(width / scale);
    bar.image.Height(height / scale);
    auto target = std::make_shared<SurfTarget>();
    target->dispatcher = bar.host.Dispatcher();
    target->left = rect.left;
    target->top = rect.top;
    target->width = width;
    target->height = height;
    target->up = view.up;
    target->rest = rest;
    target->taskbar = bar.window;
    target->spill = spill;
    if (spill > 0) {
        target->waveBelow = GetSurfBelow(spill, height);
        target->skinBelow = spill == 1 ? height * 3 / 4 : height * 3 / 2;
        target->below = std::max(target->waveBelow, target->skinBelow);
    }
    view.below = target->skinBelow;
    target->view = std::move(view);
    StartSurfThread();
    {
        // So that nothing can fail once there is a window.
        std::lock_guard<std::mutex> lock(g_surfMutex);
        g_surfTargets.reserve(g_surfTargets.size() + 1);
    }
    if (target->below > 0) {
        const POINT at = place(*target);
        target->window = CreateSurfWindow(
            {at.x, at.y, at.x + width, at.y + target->below},
            static_cast<BYTE>(settings.strength * 255 / 100));
    }
    {
        std::lock_guard<std::mutex> lock(g_surfMutex);
        g_surfTargets.push_back(target);
    }
    // Last, so that a failure above is tried again a second later.
    bar.target = target;
    WakeSurfThread();
    Wh_Log(L"Skin on %dx%d at %d,%d%s", width, height, rect.left, rect.top,
           target->up ? L", upwards" : L"");
}

struct SwitchClicks {
    HWND taskbar = nullptr;
    ULONGLONG time = 0;
    double x = 0;
    double y = 0;
    bool second = false;
};
SwitchClicks g_switchClicks;
int g_switchWheel = 0;
ULONGLONG g_switchWheelTime = 0;

// Where the pointer is in the taskbar, in pixels.
bool FindSwitchPlace(const winrt::Windows::Foundation::IInspectable& sender,
                     const Input::PointerRoutedEventArgs& args,
                     HWND* taskbar,
                     POINT* place) {
    const auto root = sender.try_as<UIElement>();
    for (auto& bar : g_bars) {
        // Without a picture, as at the left or right edge, there is nothing to
        // change here.
        if (!root || bar.inputRoot != root || !bar.target) {
            continue;
        }
        const auto xamlRoot = root.XamlRoot();
        const double scale = xamlRoot ? xamlRoot.RasterizationScale() : 1;
        const auto point = args.GetCurrentPoint(root).Position();
        *taskbar = bar.window;
        *place = {static_cast<LONG>(std::lround(point.X * scale)),
                  static_cast<LONG>(std::lround(point.Y * scale))};
        return true;
    }
    return false;
}

void OnSwitchPressed(const winrt::Windows::Foundation::IInspectable& sender,
                     const Input::PointerRoutedEventArgs& args) {
    const auto before = std::exchange(g_switchClicks, {});
    HWND taskbar;
    POINT place;
    if (!args.GetCurrentPoint(nullptr).Properties().IsLeftButtonPressed() ||
        !FindSwitchPlace(sender, args, &taskbar, &place) ||
        !IsEmptyTaskbarPlace(
            args.OriginalSource().try_as<DependencyObject>())) {
        return;
    }
    const ULONGLONG now = GetTickCount64();
    const int reach = std::max(GetSystemMetrics(SM_CXDOUBLECLK), 8);
    g_switchClicks = {taskbar, now, static_cast<double>(place.x),
                      static_cast<double>(place.y)};
    g_switchClicks.second = !before.second && before.taskbar == taskbar &&
                            now - before.time <= GetDoubleClickTime() &&
                            std::abs(place.x - before.x) <= reach &&
                            std::abs(place.y - before.y) <= reach;
}

// With the second release, so that it does not go to the drawer.
void OnSwitchReleased() {
    if (std::exchange(g_switchClicks.second, false)) {
        const auto clicks = std::exchange(g_switchClicks, {});
        RECT rect{};
        const HWND window = g_switchWindow;
        if (window && GetWindowRect(clicks.taskbar, &rect)) {
            PostMessageW(window, kSwitchOpen,
                         reinterpret_cast<WPARAM>(clicks.taskbar),
                         rect.left + static_cast<int>(clicks.x));
        }
    }
}

// Only the left Alt key: on many keyboards the right one types characters.
void OnSwitchWheel(const winrt::Windows::Foundation::IInspectable& sender,
                   const Input::PointerRoutedEventArgs& args) {
    if (GetAsyncKeyState(VK_LMENU) >= 0) {
        g_switchWheel = 0;
        return;
    }
    HWND taskbar;
    POINT place;
    const HWND window = g_switchWindow;
    if (!window || !FindSwitchPlace(sender, args, &taskbar, &place)) {
        return;
    }
    args.Handled(true);
    const int delta =
        args.GetCurrentPoint(nullptr).Properties().MouseWheelDelta();
    const ULONGLONG now = GetTickCount64();
    if (now - g_switchWheelTime > 400 || (delta > 0) != (g_switchWheel > 0)) {
        g_switchWheel = 0;
    }
    g_switchWheelTime = now;
    // Touchpads send many small steps.
    g_switchWheel += delta;
    const int turns = std::clamp(g_switchWheel / WHEEL_DELTA, -1, 1);
    if (turns) {
        g_switchWheel = 0;
        PostMessageW(window, kSwitchTurn, reinterpret_cast<WPARAM>(taskbar),
                     MAKELPARAM(place.x, -turns));
    }
}

void StopInput(Bar& bar) {
    try {
        if (bar.inputRoot) {
            if (bar.pressed) {
                bar.inputRoot.RemoveHandler(UIElement::PointerPressedEvent(),
                                            bar.pressed);
            }
            if (bar.released) {
                bar.inputRoot.RemoveHandler(UIElement::PointerReleasedEvent(),
                                            bar.released);
            }
            if (bar.wheel) {
                bar.inputRoot.RemoveHandler(UIElement::PointerWheelChangedEvent(),
                                            bar.wheel);
            }
        }
    } catch (...) {
    }
    bar.inputRoot = nullptr;
    bar.pressed = bar.released = bar.wheel = nullptr;
}

template <typename F>
winrt::Windows::Foundation::IInspectable MakePointerHandler(F handle) {
    return winrt::box_value(Input::PointerEventHandler(
        [handle](const auto& sender, const auto& args) {
            try {
                handle(sender, args);
            } catch (...) {
            }
        }));
}

void StartInput(Bar& bar) try {
    const auto settings = GetSettings();
    // The top of the tree also gets what the clock and the tray icons get.
    UIElement root = bar.grid;
    for (DependencyObject current = root; current;
         current = Media::VisualTreeHelper::GetParent(current)) {
        if (auto element = current.try_as<UIElement>()) {
            root = element;
        }
    }
    bar.inputRoot = root;
    // Even if somebody has handled them already.
    if (settings.doubleClick) {
        bar.pressed = MakePointerHandler(OnSwitchPressed);
        root.AddHandler(UIElement::PointerPressedEvent(), bar.pressed, true);
        bar.released = MakePointerHandler(
            [](const auto&, const auto&) { OnSwitchReleased(); });
        root.AddHandler(UIElement::PointerReleasedEvent(), bar.released, true);
    }
    if (settings.wheel) {
        bar.wheel = MakePointerHandler(OnSwitchWheel);
        root.AddHandler(UIElement::PointerWheelChangedEvent(), bar.wheel, true);
    }
} catch (...) {
    StopInput(bar);
}

// While this is not 0, something on the taskbar thread works with a Bar. Should
// Windows let a call of RunFromWindowThread in meanwhile, it has to come again.
int g_inside = 0;
struct Inside {
    Inside() { g_inside++; }
    ~Inside() { g_inside--; }
    Inside(const Inside&) = delete;
};

// The taskbars with a picture, for the thread that looks for new ones.
std::mutex g_attachedMutex;
std::vector<HWND> g_attached;

// Removes everything of this mod from the grid. By name, since there may be
// something left of an instance that has crashed.
void RemoveHosts(const Controls::Grid& grid) {
    const auto children = grid.Children();
    for (uint32_t i = children.Size(); i-- > 0;) {
        const auto border = children.GetAt(i).try_as<Controls::Border>();
        if (border && border.Name() == kHostName) {
            children.RemoveAt(i);
            border.Child(nullptr);
        }
    }
}

// Every step on its own, so that one that fails does not keep the others.
void CleanBar(Bar& bar) {
    auto attempt = [](auto&& step) {
        try {
            step();
        } catch (...) {
        }
    };
    StopInput(bar);
    attempt([&] {
        if (bar.timer) {
            bar.timer.Stop();
            bar.timer.Tick(bar.tick);
        }
    });
    RemoveTarget(bar);
    ShowBackground(bar);
    attempt([&] { ShowLightText(bar, false); });
    attempt([&] {
        if (bar.image) {
            bar.image.Source(nullptr);
        }
    });
    attempt([&] {
        if (bar.unloaded) {
            bar.grid.Unloaded(bar.unloaded);
        }
    });
    attempt([&] { RemoveHosts(bar.grid); });
    std::lock_guard<std::mutex> lock(g_attachedMutex);
    std::erase(g_attached, bar.window);
}

// Out of the list first: nothing that comes meanwhile finds it half removed.
void RemoveBar(HWND window) {
    auto& bars = g_bars;
    std::list<Bar> gone;
    for (auto it = bars.begin(); it != bars.end();) {
        const auto next = std::next(it);
        if (!window || it->window == window) {
            gone.splice(gone.end(), bars, it);
        }
        it = next;
    }
    for (auto& bar : gone) {
        CleanBar(bar);
    }
}

void AttachBar(HWND window) {
    if (g_unloading || g_inside > 0) {
        return;
    }
    const Inside inside;
    const auto grid = FindBackgroundGrid(window);
    if (!grid || !grid.IsLoaded()) {
        return;  // Explorer is still starting
    }
    RemoveBar(window);
    RemoveHosts(grid);

    const auto settings = GetSettings();
    Bar bar;
    bar.window = window;
    bar.grid = grid;
    bar.host = Controls::Border();
    bar.host.Name(kHostName);
    bar.host.IsHitTestVisible(false);
    bar.host.HorizontalAlignment(HorizontalAlignment::Stretch);
    bar.host.VerticalAlignment(VerticalAlignment::Stretch);
    bar.image = Controls::Image();
    bar.image.IsHitTestVisible(false);
    bar.image.HorizontalAlignment(HorizontalAlignment::Left);
    bar.image.VerticalAlignment(VerticalAlignment::Top);
    bar.image.Stretch(Media::Stretch::Fill);
    bar.image.Opacity(settings.strength / 100.0);
    bar.image.Visibility(Visibility::Collapsed);
    bar.host.Child(bar.image);
    bar.timer = DispatcherTimer();
    bar.timer.Interval(std::chrono::seconds(1));
    bar.tick = bar.timer.Tick([window](auto&&, auto&&) {
        const Inside inside;
        try {
            for (auto& bar : g_bars) {
                if (bar.window == window) {
                    if (IsWindow(window) && bar.grid.IsLoaded()) {
                        UpdateBar(bar);
                    } else {
                        RemoveBar(window);
                    }
                    break;
                }
            }
        } catch (...) {
        }
    });

    // Right above the background, below what other mods have added.
    const auto children = grid.Children();
    uint32_t place = 0;
    for (uint32_t i = 0; i < children.Size(); i++) {
        if (const auto shape = children.GetAt(i).try_as<Shapes::Rectangle>();
            shape && std::wstring_view(shape.Name()).starts_with(L"Background")) {
            place = i + 1;
        }
    }
    children.InsertAt(place, bar.host);
    g_bars.push_back(std::move(bar));
    auto& added = g_bars.back();
    added.unloaded = grid.Unloaded([window](auto&&, auto&&) {
        // Otherwise the timer does it.
        if (g_inside == 0) {
            const Inside inside;
            try {
                RemoveBar(window);
            } catch (...) {
            }
        }
    });
    {
        std::lock_guard<std::mutex> lock(g_attachedMutex);
        g_attached.push_back(window);
    }
    StartInput(added);
    added.timer.Start();
    UpdateBar(added);
}

bool IsAttached(HWND window) {
    std::lock_guard<std::mutex> lock(g_attachedMutex);
    return std::find(g_attached.begin(), g_attached.end(), window) !=
           g_attached.end();
}

// The taskbars of this process, the main one first. Other programs may have
// windows of the same class, even in front of the real one.
std::vector<HWND> FindTaskbars() {
    struct Context {
        std::vector<HWND> main;
        std::vector<HWND> others;
    } context;
    EnumWindows(
        [](HWND hwnd, LPARAM param) -> BOOL {
            auto& context = *reinterpret_cast<Context*>(param);
            DWORD process = 0;
            GetWindowThreadProcessId(hwnd, &process);
            WCHAR name[64]{};
            if (process != GetCurrentProcessId() ||
                !GetClassNameW(hwnd, name, ARRAYSIZE(name)) ||
                !IsTaskbarClass(name)) {
                return TRUE;
            }
            try {
                (_wcsicmp(name, L"Shell_TrayWnd") == 0 ? context.main
                                                       : context.others)
                    .push_back(hwnd);
            } catch (...) {
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&context));
    context.main.insert(context.main.end(), context.others.begin(),
                        context.others.end());
    return context.main;
}

// On the thread of the drawer.
// Whether the taskbars are set to hide themselves.
bool HidesItself(HWND taskbar) {
    // Windows asks the first window of this class and waits for the answer. That
    // may be one of another program, which may hang.
    DWORD process = 0;
    GetWindowThreadProcessId(FindWindowW(L"Shell_TrayWnd", nullptr), &process);
    if (process == GetCurrentProcessId()) {
        APPBARDATA data{.cbSize = sizeof(data), .hWnd = taskbar};
        return (SHAppBarMessage(ABM_GETSTATE, &data) & ABS_AUTOHIDE) != 0;
    }
    // Other windows get no room of one that hides itself.
    RECT rect{};
    RECT common;
    MONITORINFO monitor{.cbSize = sizeof(monitor)};
    return GetWindowRect(taskbar, &rect) &&
           GetMonitorInfoW(MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST),
                           &monitor) &&
           IntersectRect(&common, &rect, &monitor.rcWork);
}

BarCount AttachNewBars() {
    const bool all = GetSettings().allDisplays;
    const auto windows = FindTaskbars();
    BarCount count;
    if (windows.empty()) {
        return count;
    }
    // Not on the thread of the taskbar, since RaiseTaskbarGuests may wait for
    // other programs.
    g_autoHide = HidesItself(windows[0]);
    for (const HWND window : windows) {
        if (!all && !IsMainTaskbar(window)) {
            continue;
        }
        if (!IsAttached(window)) {
            RunFromWindowThread(
                window,
                [](void* param) {
                    try {
                        AttachBar(static_cast<HWND>(param));
                    } catch (...) {
                        Wh_Log(L"No skin on this taskbar: %08X",
                               static_cast<UINT>(winrt::to_hresult()));
                    }
                },
                window);
        }
        if (IsAttached(window)) {
            count.attached++;
            RaiseTaskbarGuests(window);
        } else {
            count.missing++;
        }
    }
    return count;
}

// Runs something on the taskbar thread while nothing there is under way. Comes
// back only when that is done or the taskbar is gone.
void RunOnTaskbarThread(void (*work)()) {
    struct Call {
        void (*work)();
        bool done = false;
    } call{work};
    for (int tries = 1;; tries++) {
        if (tries == 100) {
            Wh_Log(L"Still waiting for the taskbar thread");
        }
        const auto windows = FindTaskbars();
        if (windows.empty()) {
            bool left = false;
            {
                std::lock_guard<std::mutex> lock(g_attachedMutex);
                left = std::any_of(g_attached.begin(), g_attached.end(),
                                   [](HWND window) { return IsWindow(window); });
            }
            if (!left) {
                return;
            }
            Sleep(10);
            continue;
        }
        RunFromWindowThread(
            windows[0],
            [](void* param) {
                auto& call = *static_cast<Call*>(param);
                if (g_inside == 0 && !call.done) {
                    call.done = true;
                    try {
                        call.work();
                    } catch (...) {
                    }
                }
            },
            &call);
        if (call.done) {
            return;
        }
        Sleep(10);
    }
}

void RemoveAllBars() {
    RunOnTaskbarThread([] { RemoveBar(nullptr); });
}

std::thread* g_switchThread = nullptr;
HANDLE g_switchStop = nullptr;

void StartSwitcher() {
    g_switchStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_switchStop) {
        g_switchThread = new std::thread([] {
            try {
                SkinSwitcher().Run(g_switchStop);
            } catch (...) {
            }
        });
    }
}

void StopSwitcher() {
    if (g_switchThread) {
        SetEvent(g_switchStop);
        g_switchThread->join();
        delete g_switchThread;
        g_switchThread = nullptr;
    }
    if (g_switchStop) {
        CloseHandle(g_switchStop);
        g_switchStop = nullptr;
    }
}

BOOL Wh_ModInit() {
    Wh_Log(L">");
    // Explorer may have processes of its own for folder windows.
    std::wstring commandLine = GetCommandLineW();
    std::transform(commandLine.begin(), commandLine.end(), commandLine.begin(),
                   towlower);
    if (commandLine.find(L"/factory,") != std::wstring::npos) {
        return FALSE;
    }
    g_unloading = false;
    LoadSettings();
    LoadSkinChoice();
    g_lastForeground = GetForegroundWindow();
    // Without these there is no way to the taskbar's content.
    if (!HookTaskbarDllSymbols()) {
        return FALSE;
    }
    RegisterSurfClass(GetThisModule());
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    StartSwitcher();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    LoadSettings();
    LoadSkinChoice();
    RemoveAllBars();
    if (const HWND window = g_switchWindow) {
        PostMessageW(window, kSwitchBars, 0, 0);
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
    g_unloading = true;
    // First the thread that adds taskbars, then what it has added, then the one
    // that draws for them.
    StopSwitcher();
    RemoveAllBars();
    StopSurfThread();
    g_surfTargets.shrink_to_fit();
    while (g_pendingFrames > 0) {
        Sleep(10);
    }
    // The last of them has only been left for good once the thread gets here.
    RunOnTaskbarThread([] {});
    UnregisterClassW(kSurfClass, GetThisModule());
}
