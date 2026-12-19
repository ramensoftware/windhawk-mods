// ==WindhawkMod==
// @id              aero-snap-and-peek
// @name            Aero Snap and Peek
// @description     Windows 7-style Snap outlines and Show desktop hover with aligned glass reflections.
// @version         1.0
// @author          stephenrblake
// @license         MPL-2.0
// @github          https://github.com/stephenrblake
// @include         dwm.exe
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -lwevtapi -lole32 -lwindowscodecs -lshcore -ladvapi32 -ldwmapi -lmsimg32 -ldcomp -ld3d11 -luuid
// ==/WindhawkMod==

// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.
// Snap is adapted from Disable acrylic Snap preview 1.0 by QCQ171-C.
// The Peek worker uses an independent taskbar hit test and compositor.

// ==WindhawkModReadme==
/*
# Aero Snap and Peek

| Aero Snap | Aero Peek |
|:---:|:---:|
| [![Glass outline with diagonal reflections](https://raw.githubusercontent.com/stephenrblake/windows-aero-glass/013ea15999293ba9334104d97de717cbf9290b50/screenshots/aero-snap.png)](https://raw.githubusercontent.com/stephenrblake/windows-aero-glass/013ea15999293ba9334104d97de717cbf9290b50/screenshots/aero-snap.png) | [![Overlapping glass outlines on the desktop](https://raw.githubusercontent.com/stephenrblake/windows-aero-glass/49113d1c2f0b0822376daa95b07fdfed9d0fdce4/screenshots/aero-peek.png)](https://raw.githubusercontent.com/stephenrblake/windows-aero-glass/49113d1c2f0b0822376daa95b07fdfed9d0fdce4/screenshots/aero-peek.png) |

The iconic Aero Snap and Peek have returned to Windows 11!
Faithful to the original with some tasteful edits for the modern era, this mod recreates
the memories of "Your PC, Simplified" but in glorious 1440p and 280 Hz (or more)!

Improvements include:
- a higher fidelity Aero reflection texture
- smoother window frame corners
- customizable hover dwell and fade times

## Compatibility

Disable **Disable acrylic Snap preview** and **Aero Peek on "Show desktop"
button hover** before enabling the corresponding features here. Running
two mods on the same preview or hot corner can cause conflicts.

[QCQ171-C's Snap mod](https://windhawk.net/mods/disable-acrylic-snap-preview)
restores the Windows 10 animation. This mod builds a rounded, reflective
frame inside DWM and shares its reflection settings with desktop Peek.
[m417z's Peek mod](https://windhawk.net/mods/taskbar-show-desktop-button-aero-peek)
enables native Peek on hover. Here Explorer draws the glass outlines and
crossfades the desktop over your windows.

The two effects share a desktop-aligned reflection pattern, monitor sizing
and opacity. Keeping the renderer together makes the glass match when
switching between Snap and Peek. Adding it to both existing mods would
duplicate the renderer and introduce graphics resources and custom
animation paths into mods built around simpler native effects.

The [reflection gradient](https://github.com/ramensoftware/windows-11-taskbar-styling-guide/blob/main/Themes/Windows7/ThemeResources/AeroPeek.png)
is built into the mod. No extra glass software is required.

## Aero Peek notes

Aero Peek uses its own hot corner, even when Windows hides the Show desktop
button. To show the native button as well, right-click
an empty area of the taskbar, select **Taskbar settings**, expand
**Taskbar behaviors**, and check **Select the far corner of the taskbar
to show the desktop**.

With Aero Peek enabled, click anywhere in the far-right hot corner to
toggle the desktop immediately, even before the hover delay expires.
Clicking during Peek keeps the desktop visible while the outlines fade
at the configured Aero Peek fade-out duration.
For a temporary preview, hover without clicking and move away to return.
Disabling Aero Peek leaves clicks to the [Windows taskbar setting](https://support.microsoft.com/en-us/windows/experience/personalization/customize-the-taskbar-in-windows).

The default crossfade uses a snapshot of the wallpaper and desktop icons.
Live wallpapers and widgets may disappear during Peek. For those desktops,
try **Advanced settings > Use native desktop during Aero Peek**. Windows
then handles the desktop transition while the glass outlines still fade.

## Aero Snap notes

**Required for Snap**: In Windhawk, open **Settings > Advanced settings >
More advanced settings > Process inclusion list**. Add `dwm.exe` on its
own line and save. Windhawk excludes Desktop Window Manager by default.
Peek alone does not require this step.

Snap prepares about 48 MB of graphics data in Desktop Window Manager at
startup so the first drag can animate immediately. Peek briefly uses two
32-bit desktop-sized bitmaps during its standard crossfade setup. On two
side-by-side 4K screens that is about 133 MB before GPU allocations.

Snap uses the build profiles from [Disable acrylic Snap preview](https://windhawk.net/mods/disable-acrylic-snap-preview)
for Windows 11 builds 22000, 22621, 22631, 26100, 26200 and 26300.
Only build 26200 has been tested with this renderer. If the build is
unknown or required uDWM symbols are missing, Snap stays inactive.

Open **Settings → System → Multitasking** and expand **Snap windows**.
The Windows option **When I drag a window, let me snap it without dragging
all the way to the screen edge** allows early activation. Turn it off if
you prefer to drag all the way to the edge. Windows controls this setting
and offers no distance slider here. Aero Snap and Peek leaves it unchanged.
The ripple follows the original Windows notification position.

[Microsoft's Snap settings guide](https://support.microsoft.com/en-gb/windows/experience/snap-your-windows)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enableSnap: true
  $name: Enable Aero Snap
  $description: Use Windows 7-style snap outlines
- enablePeek: true
  $name: Enable Aero Peek
  $description: Hover over the Show Desktop button to reveal the desktop and outlines of all open windows
- reflectionOpacity: 25
  $name: Aero reflection opacity (%)
  $description: Peak opacity for Snap and Peek. Set to 0 to hide reflections.
  #! $min: 0
  #! $max: 100
  #! $format: slider
- hoverDelay: 350
  $name: Aero Peek hot corner dwell time (ms)
  $description: How long to hover over Show desktop before Peek starts (50–5000 ms).
- advanced:
  - nativeDesktop: false
    $name: Use native desktop during Aero Peek
    $description: Try this for live wallpapers or desktop widgets. Windows reveals the live desktop while the outlines fade. The custom desktop crossfade is disabled.
  - motionQuality: high
    $name: Aero Snap motion style
    $description: Changes how the outline looks while moving. All styles use the same speed and finish with a sharp frame.
    $options:
    - high: Five-sample motion blur
    - standard: Softened edges
    - basic: Sharp edges
  - streakMode: automatic
    $name: Aero reflection band scaling
    $description: Windows 7 used a fixed-size reflection texture designed for lower resolutions. On modern high-resolution monitors, stretching it to fill the screen can make the bands look too wide. This setting adjusts their width to compensate.
    $options:
    - automatic: Screen size-based
    - adaptive: Screen resolution-based
    - manual: Manual
  - streakWidth: 75
    $name: Manual reflection band width (%)
    $description: Only applies in Manual mode. 100% fits the original pattern to the screen. Range 60–200%.
  - fadeDuration: 260
    $name: Aero Peek fade-in duration (ms)
    $description: How long the desktop and outlines take to appear. Set to 0 for an instant transition.
    #! $min: 0
    #! $max: 500
  - fadeOutDuration: 220
    $name: Aero Peek fade-out duration (ms)
    $description: How long the outlines take to disappear as your windows return. Set to 0 for an instant transition.
    #! $min: 0
    #! $max: 500
  $name: Advanced settings
*/
// ==/WindhawkModSettings==

#include <d3d11.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <shellscalingapi.h>
#include <shldisp.h>
#include <wincodec.h>
#include <windhawk_utils.h>
#include <winevt.h>
#include <wrl/client.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <vector>

namespace Aero {

HRESULT (*makeSource)(IWICBitmap*, const void*, void**);
IWICBitmap* atlas{};
HRESULT (*slice)(const void*, const RECT*, const void*, void**);
UINT tw{}, th{}, sw{}, sh{};
void* backing{};
void* center{};  // borrowed from the current CAtlasedRectsVisual
RECT previous{};
int reach{};
void* strips[2]{};
void* corners[4]{};
void* rims[4]{};
int rimLevel[4]{};
constexpr int rimSteps = 12;
constexpr int outer = 9, radius = 10, side = outer + radius + 2;
// The visual owns these optional temporal samples. Only the normal
// component of motion changes the appearance of a straight edge.
constexpr int taps = 5, shutter = rimSteps + 1, wing = shutter + rimSteps;
constexpr int sweepEnd = wing + rimSteps;
constexpr bool UsesSamples(int level) {
    return level >= shutter && level < wing;
}
volatile LONG motionQuality = 2;
LONG rimQuality{};
void* samples[4][taps - 1]{};
int spread[4]{}, rimSize{};
RECT lastDrawn{};
bool haveDrawn{};
int Exposure(LONG from, LONG to, int width) {
    // Keep the faint outer samples close to the centre of the rim.
    double travel = std::abs(double(to) - from);
    return int(std::min(2. * width / side, travel * .10) + .5);
}
int tintIndex[4]{-1, -1, -1, -1};
constexpr int tile = 43, columns = 74, capacity = columns * 44;
double skew{}, phaseStep{};
double density = 1.;
double phaseTable[capacity]{};
int CornerIndex(double x, double y) {
    const double phase = x + skew * (th - 1 - y);
    auto i =
        std::lower_bound(phaseTable, phaseTable + capacity, phase) - phaseTable;
    if (i == 0)
        return 0;
    if (i == capacity)
        return capacity - 1;
    return int(phase - phaseTable[i - 1] <= phaseTable[i] - phase ? i - 1 : i);
}
RECT TileRect(int index, int corner) {
    int x = (index % columns) * tile + (corner % 2) * (tile / 2 + 1);
    int y =
        tile + th + (index / columns) * tile + (corner / 2) * (tile / 2 + 1);
    return {x, y, x + tile / 2, y + tile / 2};
}
// Desktop-aligned gradient measured along the bands of AeroPeek.png.
// https://github.com/ramensoftware/windows-11-taskbar-styling-guide/blob/main/Themes/Windows7/ThemeResources/AeroPeek.png
// Each pair is the added light on black and the shadow on white at 25%.
// Store one filtered cross-section instead of decoding an image in DWM.
constexpr int steps = 32;
constexpr double slope = .553;
DWORD* MakeBands(int peak) {
    struct Band {
        float p, a;
    };
    static constexpr Band smooth[] = {
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {0.0f, 26.0f},
        {3.82903672e-05f, 25.9999237f},
        {0.00106736075f, 25.9975624f},
        {0.00379020697f, 25.9903145f},
        {0.00946718734f, 25.9750576f},
        {0.0205232557f, 25.9450665f},
        {0.0406363308f, 25.8899727f},
        {0.0748151392f, 25.7954121f},
        {0.129070461f, 25.6437435f},
        {0.20952332f, 25.4154701f},
        {0.321173549f, 25.0936832f},
        {0.46707359f, 24.6685276f},
        {0.64508146f, 24.141758f},
        {0.849431813f, 23.5267525f},
        {1.07133305f, 22.8466206f},
        {1.30122459f, 22.126606f},
        {1.53141618f, 21.3914356f},
        {1.75804484f, 20.6560383f},
        {1.98200619f, 19.9235916f},
        {2.20749784f, 19.1877213f},
        {2.43868828f, 18.4383507f},
        {2.67842841f, 17.6662121f},
        {2.92655206f, 16.8673954f},
        {3.18018794f, 16.0449772f},
        {3.43515325f, 15.2079172f},
        {3.68795705f, 14.3694487f},
        {3.93724155f, 13.5458574f},
        {4.18239164f, 12.7543049f},
        {4.42308807f, 12.0090752f},
        {4.65550995f, 11.3190413f},
        {4.87222338f, 10.6912041f},
        {5.06231403f, 10.1247644f},
        {5.21369171f, 9.61161709f},
        {5.31569004f, 9.13816261f},
        {5.36258602f, 8.68747616f},
        {5.35509157f, 8.24173737f},
        {5.30029917f, 7.78572941f},
        {5.21136379f, 7.30833292f},
        {5.10370874f, 6.80668449f},
        {4.99305964f, 6.2848568f},
        {4.8926425f, 5.75349379f},
        {4.81077862f, 5.22434759f},
        {4.74996758f, 4.71180964f},
        {4.7065444f, 4.2280035f},
        {4.67183447f, 3.7801373f},
        {4.63481712f, 3.36964631f},
        {4.58368015f, 2.9946897f},
        {4.50930357f, 2.65179253f},
        {4.40705729f, 2.33845639f},
        {4.27754831f, 2.05494261f},
        {4.12590265f, 1.80326092f},
        {3.9602685f, 1.58624685f},
        {3.7907207f, 1.40620697f},
        {3.6272037f, 1.26235354f},
        {3.47835231f, 1.15095019f},
        {3.34918642f, 1.06303287f},
        {3.24256754f, 0.989285946f},
        {3.15795469f, 0.920148849f},
        {3.09216714f, 0.84724021f},
        {3.03942227f, 0.765409529f},
        {2.99208164f, 0.673073173f},
        {2.94268298f, 0.572230637f},
        {2.88427472f, 0.46809566f},
        {2.81072092f, 0.366529942f},
        {2.71748614f, 0.274222404f},
        {2.60296226f, 0.196287483f},
        {2.46749711f, 0.136094391f},
        {2.31270432f, 0.0951740146f},
        {2.14102459f, 0.073833555f},
        {1.95543981f, 0.0719554648f},
        {1.75892138f, 0.0895578265f},
        {1.55457938f, 0.12684235f},
        {1.34605086f, 0.183702737f},
        {1.13787615f, 0.258798301f},
        {0.935567677f, 0.348469287f},
        {0.745229006f, 0.447583139f},
        {0.572815239f, 0.548270106f},
        {0.423214227f, 0.641828358f},
        {0.299425602f, 0.719795048f},
        {0.202150121f, 0.774963975f},
        {0.129972562f, 0.802248597f},
        {0.0791625902f, 0.799158692f},
        {0.0454707816f, 0.765980959f},
        {0.0244702697f, 0.705756426f},
        {0.0121863671f, 0.624044836f},
        {0.00570357405f, 0.528375924f},
        {0.00237117847f, 0.427316189f},
        {0.000753508415f, 0.329236746f},
        {4.20073848e-05f, 0.241040885f},
        {0.0f, 0.167051151f},
        {0.0f, 0.109492719f},
        {0.0f, 0.06770996f},
        {0.0f, 0.039391499f},
        {0.0f, 0.0214724746f},
        {0.0f, 0.0108867856f},
        {0.0f, 0.00504865777f},
        {0.0f, 0.0020428102f},
        {0.0f, 0.000599557534f},
        {0.0f, 3.46833031e-06f},
        {2.84898601e-06f, 0.0f},
        {0.000175910915f, 0.0f},
        {0.00109020388f, 0.0f},
        {0.00307596708f, 0.0f},
        {0.00707467273f, 0.0f},
        {0.0145980716f, 0.0f},
        {0.0278232098f, 0.0f},
        {0.0495435223f, 0.0f},
        {0.0828707963f, 0.0f},
        {0.13064447f, 0.0f},
        {0.194621027f, 0.0f},
        {0.274656653f, 0.0f},
        {0.368189305f, 0.0f},
        {0.470294654f, 0.0f},
        {0.574412704f, 0.0f},
        {0.673583508f, 0.0f},
        {0.761812508f, 0.0f},
        {0.835127831f, 0.0f},
        {0.892029345f, 0.0f},
        {0.933275998f, 0.0f},
        {0.961200058f, 0.0f},
        {0.978855789f, 0.0f},
        {0.989281297f, 0.0f},
        {0.995030582f, 2.45031697e-06f},
        {0.997991443f, 0.000149022584f},
        {0.999414206f, 0.00100650755f},
        {0.999983191f, 0.00289944746f},
        {1.0f, 0.00672688847f},
        {1.0f, 0.0139579438f},
        {1.0f, 0.0267225131f},
        {1.0f, 0.0477753654f},
        {1.0f, 0.0802172199f},
        {1.0f, 0.127039731f},
        {1.0f, 0.190669104f},
        {1.0f, 0.271415949f},
        {1.0f, 0.367756397f},
        {1.0f, 0.476352364f},
        {1.0f, 0.592824876f},
        {1.0f, 0.712937891f},
        {1.0f, 0.833702028f},
        {1.0f, 0.954283416f},
        {1.0f, 1.07537127f},
        {1.0f, 1.19822705f},
        {1.0f, 1.32395124f},
        {1.0f, 1.45262432f},
        {1.0f, 1.58326614f},
        {0.999909997f, 1.7145083f},
        {0.999163389f, 1.84576476f},
        {0.997456431f, 1.97695351f},
        {0.993969738f, 2.1090467f},
        {0.987315953f, 2.24337626f},
        {0.975454152f, 2.38138032f},
        {0.955699682f, 2.52327323f},
        {0.924966156f, 2.66849279f},
        {0.880300224f, 2.81639075f},
        {0.819660068f, 2.96586132f},
        {0.7427544f, 3.11608911f},
        {0.651643932f, 3.2663672f},
        {0.550814629f, 3.41582155f},
        {0.446579486f, 3.56404161f},
        {0.345921546f, 3.71168637f},
        {0.255144745f, 3.85939288f},
        {0.179171294f, 4.00858021f},
        {0.120344274f, 4.16261387f},
        {0.0792943761f, 4.32552433f},
        {0.0562671125f, 4.50069046f},
        {0.0513675474f, 4.69124222f},
        {0.0664937943f, 4.8978281f},
        {0.106367037f, 5.1165843f},
        {0.179044574f, 5.33756876f},
        {0.294894129f, 5.54430628f},
        {0.466661751f, 5.71304464f},
        {0.708308637f, 5.81618929f},
        {1.03203082f, 5.82516193f},
        {1.44636202f, 5.7173295f},
        {1.95574427f, 5.4807353f},
        {2.55927634f, 5.11760712f},
        {3.25075316f, 4.64486742f},
        {4.02030802f, 4.09158564f},
        {4.8534584f, 3.49413991f},
        {5.73286247f, 2.8910675f},
        {6.6394968f, 2.31688023f},
        {7.55314207f, 1.79833496f},
        {8.45267582f, 1.35324645f},
        {9.31898022f, 0.989014447f},
        {10.1354446f, 0.704829872f},
        {10.8887329f, 0.496318161f},
        {11.5685205f, 0.35693258f},
        {12.1669245f, 0.279650062f},
        {12.6764593f, 0.259520829f},
        {13.090457f, 0.294220537f},
        {13.4037666f, 0.3807742f},
        {13.6153059f, 0.515803695f},
        {13.7316027f, 0.694242418f},
        {13.7685976f, 0.908698261f},
        {13.7514639f, 1.1498692f},
        {13.7102442f, 1.41027129f},
        {13.6750441f, 1.68280137f},
        {13.671093f, 1.96488178f},
        {13.7145548f, 2.25626326f},
        {13.8091516f, 2.55940032f},
        {13.947649f, 2.87809467f},
        {14.1146269f, 3.21782017f},
        {14.2908449f, 3.58168769f},
        {14.458231f, 3.97285318f},
        {14.6017647f, 4.39456606f},
        {14.7111397f, 4.84986496f},
        {14.7811317f, 5.34158278f},
        {14.8103409f, 5.87216806f},
        {14.7999334f, 6.44298792f},
        {14.7524691f, 7.05337858f},
        {14.6708031f, 7.69967079f},
        {14.5563412f, 8.37520695f},
        {14.4108458f, 9.06773186f},
        {14.2344646f, 9.76243973f},
        {14.0255461f, 10.4449148f},
        {13.7814732f, 11.1043205f},
        {13.498498f, 11.7369127f},
        {13.1730413f, 12.3473558f},
        {12.8056507f, 12.9457235f},
        {12.4002714f, 13.5462761f},
        {11.9651566f, 14.163003f},
        {11.5118694f, 14.8092575f},
        {11.0514545f, 15.4925432f},
        {10.5949364f, 16.2141113f},
        {10.1490774f, 16.9719887f},
        {9.71592999f, 17.7620583f},
        {9.29331112f, 18.5795517f},
        {8.87585068f, 19.4234676f},
        {8.45951748f, 20.2916965f},
        {8.04136658f, 21.1822681f},
        {7.62030935f, 22.0914783f},
        {7.19685555f, 23.0114517f},
        {6.7724123f, 23.928791f},
        {6.34687996f, 24.8270283f},
        {5.92163849f, 25.6861095f},
        {5.49900532f, 26.4868851f},
        {5.08158207f, 27.2161465f},
        {4.67051172f, 27.8710594f},
        {4.26689434f, 28.4557381f},
        {3.87055969f, 28.9828091f},
        {3.48141146f, 29.4705219f},
        {3.09860134f, 29.9387226f},
        {2.72485566f, 30.4036579f},
        {2.369133f, 30.874958f},
        {2.05256987f, 31.347065f},
        {1.81016111f, 31.7951107f},
        {1.69174767f, 32.1742439f},
        {1.76165938f, 32.4211845f},
        {2.09201312f, 32.4585876f},
        {2.75992227f, 32.2012825f},
        {3.83729029f, 31.5699329f},
        {5.38120365f, 30.5014381f},
        {7.42165136f, 28.96068f},
        {9.9519062f, 26.9503555f},
        {12.9249592f, 24.5140514f},
        {16.2494774f, 21.7366848f},
        {19.7989082f, 18.7384472f},
        {23.4269943f, 15.6629095f},
        {26.9861946f, 12.6601791f},
        {30.3451271f, 9.86973763f},
        {33.4064293f, 7.40245342f},
        {36.1152039f, 5.3277235f},
        {38.4580307f, 3.67007279f},
        {40.4553108f, 2.41401529f},
        {42.149025f, 1.51196575f},
        {43.5906181f, 0.899224818f},
        {44.8280869f, 0.505604148f},
        {45.9002075f, 0.267228574f},
        {46.8357353f, 0.13121663f},
        {47.6573067f, 0.0586221665f},
        {48.3832436f, 0.023293661f},
        {49.0340462f, 0.00772984885f},
        {49.6337662f, 0.00181383826f},
        {50.2091827f, 4.1182444e-05f},
        {50.7856483f, 0.0f},
        {51.3829384f, 0.0f},
        {52.0102425f, 0.0f},
        {52.6651459f, 0.0f},
        {53.3341293f, 0.0f},
        {53.9957085f, 0.0f},
        {54.6269951f, 0.0f},
        {55.2083244f, 0.0f},
        {55.7275963f, 0.0f},
        {56.1844139f, 0.0f},
        {56.5902214f, 0.0f},
        {56.9657097f, 0.0f},
        {57.3344879f, 0.0f},
        {57.7191277f, 0.0f},
        {58.1357155f, 0.0f},
        {58.590538f, 0.0f},
        {59.0793152f, 0.0f},
        {59.5926781f, 0.0f},
        {60.1167641f, 0.0f},
        {60.6379356f, 0.0f},
        {61.1446152f, 0.0f},
        {61.6289864f, 0.0f},
        {62.0828896f, 0.0f},
        {62.4978447f, 0.0f},
        {62.8652573f, 0.0f},
        {63.1777725f, 0.0f},
        {63.4312515f, 0.0f},
        {63.6260948f, 0.0f},
        {63.7673912f, 0.0f},
        {63.8629837f, 0.0f},
        {63.9215775f, 0.0f},
        {63.9531631f, 0.0f},
        {63.9635429f, 0.0f},
        {63.9548073f, 0.0f},
        {63.9242554f, 0.0f},
        {63.8643494f, 0.0f},
        {63.7652016f, 0.0f},
        {63.6157188f, 0.0f},
        {63.4033852f, 0.000306670496f},
        {63.116436f, 0.00266272179f},
        {62.7482605f, 0.00795762707f},
        {62.295372f, 0.0187442601f},
        {61.7599792f, 0.0396569781f},
        {61.1457367f, 0.0776135698f},
        {60.4586716f, 0.140867665f},
        {59.7030945f, 0.241597906f},
        {58.8816109f, 0.391400784f},
        {57.992897f, 0.601223946f},
        {57.0316048f, 0.878274798f},
        {55.990654f, 1.22563136f},
        {54.8612442f, 1.64152396f},
        {53.6369553f, 2.11989331f},
        {52.3167076f, 2.6524899f},
        {50.9034195f, 3.23097539f},
        {49.405838f, 3.84882879f},
        {47.835556f, 4.50072956f},
        {46.202301f, 5.18231773f},
        {44.5154648f, 5.88667011f},
        {42.7819099f, 6.60724592f},
        {41.0079346f, 7.33566618f},
        {39.1998634f, 8.06495571f},
        {37.3664894f, 8.78899288f},
        {35.5201416f, 9.50467205f},
        {33.6771088f, 10.2086401f},
        {31.8527412f, 10.8973866f},
        {30.0596237f, 11.5683966f},
        {28.308342f, 12.2168293f},
        {26.6031113f, 12.8370275f},
        {24.9485092f, 13.4242868f},
        {23.3450394f, 13.9771147f},
        {21.7944202f, 14.4937305f},
        {20.297657f, 14.9752913f},
        {18.8560448f, 15.4220304f},
        {17.4694805f, 15.8329363f},
        {16.1382618f, 16.2059593f},
        {14.8637686f, 16.5398693f},
        {13.64711f, 16.8361721f},
        {12.4889717f, 17.0999088f},
        {11.3930559f, 17.3355217f},
        {10.3613005f, 17.5478134f},
        {9.39477444f, 17.7385635f},
        {8.49263763f, 17.9049473f},
        {7.6513443f, 18.0421772f},
        {6.86572838f, 18.1434593f},
        {6.13152647f, 18.2041645f},
        {5.44611883f, 18.222887f},
        {4.80776691f, 18.2038441f},
        {4.21737289f, 18.155323f},
        {3.67447972f, 18.0921345f},
        {3.1790247f, 18.030117f},
        {2.72792387f, 17.9873886f},
        {2.31706786f, 17.9842892f},
        {1.94365537f, 18.0380993f},
        {1.60547996f, 18.1613541f},
        {1.30579543f, 18.3604107f},
        {1.05368555f, 18.6347065f},
        {0.865992904f, 18.972744f},
        {0.767175794f, 19.3536663f},
        {0.789822221f, 19.7456074f},
        {0.971873879f, 20.103857f},
        {1.35796273f, 20.3750877f},
        {1.99636531f, 20.4978752f},
        {2.93554258f, 20.4100361f},
        {4.2162509f, 20.0577431f},
        {5.8661809f, 19.4015789f},
        {7.894454f, 18.4271164f},
        {10.2846289f, 17.1478481f},
        {12.9962015f, 15.6049757f},
        {15.9633636f, 13.863019f},
        {19.1031704f, 12.003829f},
        {22.322813f, 10.115613f},
        {25.5324497f, 8.28390121f},
        {28.6523533f, 6.582726f},
        {31.6209488f, 5.06773186f},
        {34.3994293f, 3.77433944f},
        {36.9700584f, 2.71489549f},
        {39.334137f, 1.88179946f},
        {41.5070114f, 1.25453854f},
        {43.5116615f, 0.802783668f},
        {45.3715973f, 0.491455406f},
        {47.1083183f, 0.286417872f},
        {48.739151f, 0.158428907f},
        {50.2752266f, 0.082443662f},
        {51.7239037f, 0.0399358049f},
        {53.0901337f, 0.0181585643f},
        {54.3766937f, 0.00738549698f},
        {55.5855446f, 0.00261269207f},
        {56.71492f, 0.000584816968f},
        {57.7558289f, 0.0f},
        {58.6867676f, 0.0f},
        {59.4661369f, 0.0f},
        {60.0299988f, 0.0f},
        {60.2881088f, 0.0f},
        {60.1299858f, 0.0f},
        {59.4264412f, 0.0f},
        {58.0475349f, 0.0f},
        {55.8790817f, 0.0f},
        {52.8499107f, 0.0f},
        {48.9536934f, 0.0f},
        {44.2668839f, 0.0f},
        {38.9559975f, 0.0f},
        {33.2648849f, 0.0f},
        {27.486557f, 0.0f},
        {21.924284f, 0.0f},
        {16.8479176f, 0.0f},
        {12.4552507f, 0.0f},
        {8.85368538f, 0.0f},
        {6.06007576f, 0.0f},
        {4.01435041f, 0.0f},
        {2.60686898f, 0.0f},
        {1.70580137f, 0.0f},
        {1.17930984f, 0.0f},
        {0.91253233f, 0.0f},
        {0.814392865f, 0.0f},
        {0.81860882f, 0.0f},
        {0.882440627f, 0.0f},
        {0.980762124f, 0.0f},
        {1.10182559f, 0.0f},
        {1.24252141f, 0.0f},
        {1.4056989f, 0.0f},
        {1.59495378f, 0.0f},
        {1.81136739f, 1.42637036e-05f},
        {2.05387902f, 0.000530863355f},
        {2.31835699f, 0.00189046271f},
        {2.59876657f, 0.00490538962f},
        {2.88811255f, 0.0119361626f},
        {3.18135142f, 0.0270649344f},
        {3.47428536f, 0.0571108162f},
        {3.76380444f, 0.112127602f},
        {4.04626179f, 0.207227811f},
        {4.31454372f, 0.362750232f},
        {4.5568614f, 0.604324758f},
        {4.75440788f, 0.963855982f},
        {4.88279724f, 1.47427428f},
        {4.91560316f, 2.1661768f},
        {4.83064461f, 3.06163931f},
        {4.61550856f, 4.16943455f},
        {4.27199697f, 5.48061848f},
        {3.81835675f, 6.96717787f},
        {3.2867744f, 8.58721352f},
        {2.71780252f, 10.2924404f},
        {2.15425134f, 12.0341377f},
        {1.63345623f, 13.772109f},
        {1.18244886f, 15.4770832f},
        {0.815536678f, 17.1301193f},
        {0.534629405f, 18.721508f},
        {0.332483172f, 20.2480431f},
        {0.195219085f, 21.7091465f},
        {0.107715063f, 23.107626f},
        {0.0554688573f, 24.448719f},
        {0.0265471842f, 25.7385635f},
        {0.0112983296f, 26.985836f},
        {0.00413624709f, 28.1994648f},
        {0.00111134141f, 29.388689f},
        {3.80367892e-05f, 30.5589142f},
        {0.0f, 31.7147369f},
        {0.0f, 32.8586845f},
        {0.0f, 33.9891853f},
        {0.0f, 35.1064224f},
        {0.0f, 36.2087669f},
        {0.0f, 37.2948685f},
        {0.0f, 38.3653984f},
        {0.0f, 39.4243813f},
        {0.000313803524f, 40.4783211f},
        {0.00285327132f, 41.5311699f},
        {0.0104746101f, 42.5830002f},
        {0.0294378418f, 43.6229744f},
        {0.0717801675f, 44.6262894f},
        {0.1580147f, 45.5545654f},
        {0.32057488f, 46.3569221f},
        {0.607565343f, 46.971077f},
        {1.08459318f, 47.3242683f},
        {1.83454931f, 47.3384628f},
        {2.95345521f, 46.9309616f},
        {4.54102278f, 46.0200462f},
        {6.6850915f, 44.5356331f},
        {9.44525909f, 42.4293365f},
        {12.8354969f, 39.690506f},
        {16.8112068f, 36.3586082f},
        {21.2647934f, 32.5313301f},
        {26.0320301f, 28.3582211f},
        {30.9092827f, 24.0279636f},
        {35.6787148f, 19.7457047f},
        {40.1364517f, 15.7045012f},
        {44.1178551f, 12.0642815f},
        {47.514782f, 8.93406105f},
        {50.2820473f, 6.36463022f},
        {52.4330673f, 4.35238981f},
        {54.0270119f, 2.85024619f},
        {55.1504478f, 1.78280985f},
        {55.9015884f, 1.06082225f},
        {56.3750305f, 0.598255336f},
        {56.6506271f, 0.318100244f},
        {56.7892838f, 0.158341214f},
        {56.8322716f, 0.0728865862f},
        {56.8034935f, 0.0300759934f},
        {56.7144012f, 0.0107684145f},
        {56.5685158f, 0.00296475366f},
        {56.3656731f, 0.000367292494f},
        {56.1094284f, 0.0f},
        {55.8073807f, 0.0f},
        {55.470108f, 0.0f},
        {55.1094093f, 0.0f},
        {54.7348442f, 0.0f},
        {54.3509483f, 0.0f},
        {53.9565201f, 0.0f},
        {53.5469284f, 0.0f},
        {53.1184387f, 0.0f},
        {52.6721306f, 0.0f},
        {52.2158203f, 0.0f},
        {51.7649498f, 0.000399385055f},
        {51.334919f, 0.00362073421f},
        {50.9373131f, 0.0128912395f},
        {50.5714149f, 0.0343764424f},
        {50.2207642f, 0.0798735097f},
        {49.8501472f, 0.169906333f},
        {49.4058838f, 0.335143477f},
        {48.8206139f, 0.618380129f},
        {48.0158844f, 1.07488346f},
        {46.9088249f, 1.771963f},
        {45.4188042f, 2.78206038f},
        {43.4786758f, 4.17198133f},
        {41.0450554f, 5.99176598f},
        {38.1096497f, 8.26174259f},
        {34.7063255f, 10.9619188f},
        {30.9182072f, 14.0265427f},
        {26.8728294f, 17.3450928f},
        {22.7305183f, 20.7759304f},
        {18.6661434f, 24.1603203f},
        {14.8473368f, 27.3423862f},
        {11.4137592f, 30.1871891f},
        {8.46162415f, 32.5966988f},
        {6.03644609f, 34.5145302f},
        {4.13481331f, 35.9261284f},
        {2.71328616f, 36.8532524f},
        {1.70064187f, 37.3453598f},
        {1.01523662f, 37.4699135f},
        {0.5746032f, 37.3039131f},
        {0.306670994f, 36.9266129f},
        {0.153103262f, 36.4123955f},
        {0.0706109405f, 35.8247452f},
        {0.029530989f, 35.2126083f},
        {0.0107189743f, 34.6091805f},
        {0.00308817322f, 34.0301285f},
        {0.000410084118f, 33.4738617f},
        {0.0f, 32.927803f},
        {0.0f, 32.3746872f},
        {0.0f, 31.7977276f},
        {0.0f, 31.1869106f},
        {0.0f, 30.5410843f},
        {0.0f, 29.871479f},
        {0.0f, 29.1968937f},
        {0.0f, 28.5363121f},
        {0.0f, 27.9057617f},
        {0.0f, 27.3145237f},
        {0.0f, 26.7614307f},
        {0.0f, 26.2335663f},
        {0.0f, 25.7113018f},
        {0.0f, 25.1725101f},
        {0.0f, 24.5997105f},
        {0.0f, 23.9819794f},
        {0.0f, 23.3171597f},
        {0.0f, 22.6115665f},
        {0.0f, 21.8751087f},
        {0.0f, 21.1198406f},
        {0.0f, 20.3586445f},
        {0.0f, 19.6044083f},
        {0.0f, 18.8677177f},
        {0.0f, 18.1616268f},
        {0.0f, 17.5003319f},
        {0.0f, 16.8965206f},
        {0.0f, 16.3586807f},
        {0.0f, 15.8881512f},
        {0.0f, 15.4763508f},
        {0.0f, 15.107461f},
        {0.0f, 14.7595892f},
        {0.0f, 14.4109516f},
        {0.0f, 14.0437593f},
        {0.0f, 13.6470604f},
        {0.0f, 13.2153702f},
        {0.0f, 12.7492638f},
        {0.0f, 12.2533493f},
        {0.0f, 11.7351398f},
        {0.0f, 11.2043924f},
        {0.0f, 10.6730804f},
        {0.0f, 10.1580038f},
        {0.0f, 9.67790794f},
        {0.0f, 9.25066376f},
        {0.0f, 8.88982582f},
        {0.0f, 8.60196018f},
        {0.0f, 8.38578796f},
        {0.0f, 8.23338032f},
        {0.0f, 8.1332531f},
        {0.0f, 8.07141018f},
        {0.0f, 8.03550053f},
        {0.0f, 8.01602173f},
        {0.0f, 8.00615215f},
        {0.0f, 8.00148106f},
        {0.0f, 8.00000954f},
        {0.0f, 8.0f},
        {0.0f, 8.0f},
        {0.0f, 8.0f},
        {0.0f, 8.0f},
        {0.0f, 8.0f},
        {0.0f, 8.0f},
        {0.0f, 8.0f},
        {0.0f, 8.00077915f},
        {0.0f, 8.00449657f},
        {0.0f, 8.01258564f},
        {0.0f, 8.02884579f},
        {0.0f, 8.05946922f},
        {0.0f, 8.11481285f},
        {0.0f, 8.2070179f},
        {0.0f, 8.35060406f},
        {0.0f, 8.56064796f},
        {0.0f, 8.84974384f},
        {6.18097838e-05f, 9.22475338f},
        {0.00122824614f, 9.68344212f},
        {0.00470503606f, 10.2159767f},
        {0.0132810473f, 10.8014612f},
        {0.0323481858f, 11.4116459f},
        {0.0708945319f, 12.0154734f},
        {0.143027991f, 12.5797167f},
        {0.269768208f, 13.0716362f},
        {0.479755342f, 13.4627466f},
        {0.808705568f, 13.7259808f},
        {1.29780221f, 13.8372641f},
        {1.98929286f, 13.7759447f},
        {2.92108965f, 13.5247231f},
        {4.12117529f, 13.0708981f},
        {5.60049677f, 12.4095221f},
        {7.34690523f, 11.5466957f},
        {9.32630157f, 10.5031061f},
        {11.481039f, 9.31680584f},
        {13.7372122f, 8.03864098f},
        {16.0140915f, 6.72906876f},
        {18.2345276f, 5.45061302f},
        {20.3360558f, 4.26202297f},
        {22.2763138f, 3.20917106f},
        {24.0355873f, 2.32092667f},
        {25.616415f, 1.60796833f},
        {27.0337887f, 1.06426287f},
        {28.3102531f, 0.671250224f},
        {29.4709682f, 0.401311547f},
        {30.5395126f, 0.226695225f},
        {31.5387249f, 0.120609351f},
        {32.4889984f, 0.0595839582f},
        {33.4094543f, 0.02694772f},
        {34.3171043f, 0.0111398585f},
        {35.2219048f, 0.00356376986f},
        {36.1291542f, 0.00063473871f},
        {37.0391998f, 0.0f},
        {37.9492989f, 0.0f},
        {38.8586426f, 0.0f},
        {39.7699394f, 0.0f},
        {40.6903496f, 0.0f},
        {41.6302185f, 0.0f},
        {42.5940933f, 0.0f},
        {43.5806961f, 0.0f},
        {44.5808296f, 0.0f},
        {45.5781555f, 0.0f},
        {46.5536995f, 0.0f},
        {47.4920998f, 0.0f},
        {48.3868256f, 0.0f},
        {49.2407188f, 0.0f},
        {50.0628471f, 0.0f},
        {50.8672523f, 0.0f},
        {51.6653366f, 0.0f},
        {52.4591064f, 0.0f},
        {53.2423553f, 0.0f},
        {54.0018425f, 0.0f},
        {54.7240562f, 0.0f},
        {55.3996887f, 0.0f},
        {56.0259552f, 0.0f},
        {56.612278f, 0.0f},
        {57.1740837f, 0.0f},
        {57.7301254f, 0.0f},
        {58.2974319f, 0.0f},
        {58.8847809f, 0.0f},
        {59.4918251f, 0.0f},
        {60.1096573f, 0.0f},
        {60.7225151f, 0.0f},
        {61.3129997f, 0.0f},
        {61.8635788f, 0.0f},
        {62.3577385f, 0.0f},
        {62.7838745f, 0.0f},
        {63.1360664f, 0.0f},
        {63.4134674f, 0.0f},
        {63.6209221f, 0.0f},
        {63.7677422f, 0.0f},
        {63.8657875f, 0.0f},
        {63.9273033f, 0.0f},
        {63.9627075f, 0.0f},
        {63.9823151f, 0.0f},
        {63.9925728f, 0.0f},
        {63.9975891f, 0.0f},
        {63.9997444f, 0.0f},
        {63.9987946f, 0.0f},
        {63.9951782f, 0.0f},
        {63.9875565f, 0.0f},
        {63.9725533f, 0.0f},
        {63.944191f, 0.000795206986f},
        {63.8934631f, 0.00308993808f},
        {63.8090248f, 0.00741772354f},
        {63.6766052f, 0.0170878507f},
        {63.4812813f, 0.0353407152f},
        {63.2063065f, 0.0689139143f},
        {62.8377228f, 0.125534385f},
        {62.362648f, 0.216849804f},
        {61.7727089f, 0.355549395f},
        {61.0621605f, 0.556959927f},
        {60.2295876f, 0.836622298f},
        {59.2771225f, 1.21047652f},
        {58.211792f, 1.69253778f},
        {57.0455627f, 2.29367518f},
        {55.7936401f, 3.02126837f},
        {54.4733162f, 3.87761497f},
        {53.1007996f, 4.86015558f},
        {51.6880875f, 5.96271324f},
        {50.2423096f, 7.17582655f},
        {48.7641716f, 8.4897356f},
        {47.2495575f, 9.89550781f},
        {45.6928215f, 11.3850975f},
        {44.0880394f, 12.9511099f},
        {42.4315453f, 14.5863876f},
        {40.7250557f, 16.2820263f},
        {38.9741096f, 18.0277977f},
        {37.186821f, 19.8132172f},
        {35.3720856f, 21.6279106f},
        {33.5375061f, 23.4624977f},
        {31.6886425f, 25.3113632f},
        {29.8298626f, 27.1701355f},
        {27.9625759f, 29.0374336f},
        {26.0898628f, 30.9101391f},
        {24.2162304f, 32.7837639f},
        {22.3493786f, 34.6506271f},
        {20.5014668f, 36.4985313f},
        {18.6875095f, 38.3124924f},
        {16.9218597f, 40.0781479f},
        {15.2193165f, 41.7806854f},
        {13.593112f, 43.4068909f},
        {12.0522738f, 44.947731f},
        {10.6048155f, 46.3951912f},
        {9.26174545f, 47.7382507f},
        {8.04051208f, 48.9594955f},
        {6.97188234f, 50.0281181f},
        {6.10420609f, 50.8958015f},
        {5.50677109f, 51.4932251f},
        {5.26874685f, 51.7312469f},
        {5.49544001f, 51.5045624f},
        {6.29513645f, 50.7048645f},
        {7.76444387f, 49.2355537f},
        {9.96741295f, 47.032589f},
        {12.9158392f, 44.0841599f},
        {16.5543575f, 40.4456444f},
        {20.7557716f, 36.2442322f},
        {25.3276329f, 31.6723709f},
        {30.0325222f, 26.9674778f},
        {34.6159973f, 22.3840122f},
        {38.8389511f, 18.161047f},
        {42.5075874f, 14.4924116f},
        {45.4899635f, 11.5100374f},
        {47.7254066f, 9.27459717f},
        {49.2179794f, 7.78202868f},
        {50.0197411f, 6.98025894f},
        {50.2144318f, 6.7855711f},
        {49.9001617f, 7.09984064f},
        {49.1728058f, 7.82719755f},
        {48.1170616f, 8.88294506f},
        {46.8031998f, 10.1968021f},
        {45.2864494f, 11.7135525f},
        {43.6092224f, 13.3907785f},
        {41.8041077f, 15.1958866f},
        {39.8979416f, 17.1020546f},
        {37.912674f, 19.0873165f},
        {35.8680153f, 21.1319828f},
        {33.780201f, 23.2198048f},
        {31.6626568f, 25.3373432f},
        {29.5264778f, 27.4735126f},
        {27.3818741f, 29.6181259f},
        {25.2377815f, 31.7622242f},
        {23.1064548f, 33.8935432f},
        {21.0016823f, 35.9983215f},
        {18.9402637f, 38.0597458f},
        {16.9410839f, 40.0589142f},
        {15.0246859f, 41.9753113f},
        {13.2127981f, 43.7872086f},
        {11.5294619f, 45.4705391f},
        {10.0037632f, 46.9962387f},
        {8.6732378f, 48.3267593f},
        {7.58682346f, 49.4131813f},
        {6.80793047f, 50.19207f},
        {6.41435862f, 50.5856476f},
        {6.49555302f, 50.5044479f},
        {7.14515066f, 49.8548508f},
        {8.44796181f, 48.5520363f},
        {10.4642019f, 46.5357971f},
        {13.2128925f, 43.7871056f},
        {16.6569424f, 40.3430557f},
        {20.6957798f, 36.3042259f},
        {25.1684132f, 31.8315887f},
        {29.8685055f, 27.1314964f},
        {34.5680962f, 22.4319057f},
        {39.0463524f, 17.9536514f},
        {43.1167526f, 13.8832426f},
        {46.6473236f, 10.3526812f},
        {49.5693054f, 7.43069363f},
        {51.8767815f, 5.12321758f},
        {53.6144257f, 3.38557196f},
        {54.8610458f, 2.13894486f},
        {55.7118874f, 1.28810334f},
        {56.2634735f, 0.736518979f},
        {56.6022644f, 0.397731215f},
        {56.7986107f, 0.201383546f},
        {56.9053764f, 0.0946164057f},
        {56.9595108f, 0.0404802673f},
        {56.9846039f, 0.0153919766f},
        {56.9952126f, 0.00478027482f},
        {56.9979973f, 0.000887301518f},
        {56.9953918f, 4.14919168e-06f},
        {56.9879951f, 0.0f},
        {56.9733963f, 0.0f},
        {56.9464989f, 0.0f},
        {56.9001427f, 0.0f},
        {56.8255615f, 0.0f},
        {56.7134666f, 0.0f},
        {56.5560608f, 0.0f},
        {56.3495789f, 0.0f},
        {56.0965424f, 0.0f},
        {55.8068352f, 0.0f},
        {55.4960251f, 0.0f},
        {55.1824646f, 0.0f},
        {54.8848953f, 0.0f},
        {54.6157875f, 0.0f},
        {54.378624f, 0.0f},
        {54.1668816f, 0.0f},
        {53.9653664f, 0.0f},
        {53.7538567f, 0.0f},
        {53.5119896f, 0.0f},
        {53.2245369f, 0.0f},
        {52.88554f, 0.0f},
        {52.4993401f, 0.0f},
        {52.0819206f, 0.0f},
        {51.6549454f, 0.000573358091f},
        {51.2384758f, 0.00175229972f},
        {50.8455925f, 0.00555239618f},
        {50.4772644f, 0.0139716752f},
        {50.1188545f, 0.0307212397f},
        {49.7407188f, 0.0633224547f},
        {49.3015976f, 0.12301562f},
        {48.7548637f, 0.225378245f},
        {48.0529747f, 0.39126268f},
        {47.1534462f, 0.647485077f},
        {46.0226059f, 1.02576232f},
        {44.63657f, 1.56075895f},
        {42.9826469f, 2.28776693f},
        {41.0574646f, 3.23736858f},
        {38.8651886f, 4.42998362f},
        {36.4193954f, 5.87119293f},
        {33.7420197f, 7.54977417f},
        {30.8654881f, 9.43288898f},
        {27.8334255f, 11.4707851f},
        {24.701643f, 13.5985966f},
        {21.5369568f, 15.7413788f},
        {18.4138393f, 17.8200016f},
        {15.4092255f, 19.7581768f},
        {12.5965157f, 21.4849987f},
        {10.0374575f, 22.9409389f},
        {7.77952814f, 24.0793839f},
        {5.85106897f, 24.8736935f},
        {4.25953722f, 25.3144722f},
        {2.99336648f, 25.4110489f},
        {2.02477145f, 25.1877785f},
        {1.31430554f, 24.679472f},
        {0.816150129f, 23.9281235f},
        {0.482847184f, 22.9811611f},
        {0.271123946f, 21.8861198f},
        {0.143700391f, 20.6881695f},
        {0.0711647943f, 19.4280682f},
        {0.0325510018f, 18.1412849f},
        {0.013394733f, 16.8539295f},
        {0.00471374253f, 15.5847263f},
        {0.00120908231f, 14.3455982f},
        {7.83859941e-05f, 13.1439705f},
        {0.0f, 11.9847593f},
        {0.0f, 10.8755865f},
        {0.0f, 9.82402706f},
        {0.0f, 8.83898544f},
        {0.0f, 7.9295702f},
        {0.0f, 7.1027422f},
        {0.0f, 6.36107779f},
        {0.0f, 5.70491123f},
        {0.0f, 5.12968683f},
        {0.0f, 4.62763643f},
        {0.0f, 4.18604326f},
        {0.0f, 3.79189897f},
        {0.0f, 3.43306994f},
        {0.0f, 3.09927082f},
        {0.0f, 2.78382015f},
        {0.0f, 2.48500657f},
        {0.0f, 2.20335507f},
        {0.0f, 1.94234085f},
        {0.0f, 1.70547783f},
        {0.0f, 1.49451971f},
        {0.0f, 1.30772221f},
        {0.0f, 1.14189494f},
        {0.0f, 0.991797805f},
        {0.0f, 0.852445483f},
        {0.0f, 0.720698416f},
        {0.0f, 0.595684171f},
        {0.0f, 0.479399055f},
        {0.0f, 0.376093209f},
        {0.0f, 0.292082012f},
        {0.0f, 0.232965618f},
        {0.0f, 0.203720272f},
        {0.0f, 0.208505899f},
        {0.0f, 0.249260738f},
        {0.0f, 0.327104867f},
        {0.0f, 0.441879988f},
        {0.0f, 0.593125641f},
        {0.0f, 0.77955699f},
        {0.0f, 1.00134015f},
        {0.0f, 1.25825119f},
        {0.0f, 1.55151033f},
        {0.000685196021f, 1.88324499f},
        {0.00294522755f, 2.25550652f},
        {0.00828642957f, 2.67301536f},
        {0.0198661517f, 3.13931298f},
        {0.0425697789f, 3.65938902f},
        {0.0844643414f, 4.23782206f},
        {0.157101959f, 4.87450743f},
        {0.2761316f, 5.56526184f},
        {0.460199952f, 6.29710722f},
        {0.731140256f, 7.04862165f},
        {1.11227822f, 7.79074383f},
        {1.62554431f, 8.48716927f},
        {2.29082608f, 9.09973621f},
        {3.12470388f, 9.59138012f},
        {4.13728714f, 9.93200302f},
        {5.33273411f, 10.0983f},
        {6.70632267f, 10.0763149f},
        {8.24196148f, 9.86323357f},
        {9.91187382f, 9.46582222f},
        {11.6737385f, 8.90377712f},
        {13.473506f, 8.20723343f},
        {15.2466173f, 7.41889334f},
        {16.9223614f, 6.59146595f},
        {18.4287186f, 5.78795052f},
        {19.697073f, 5.07674551f},
        {20.6658878f, 4.52841759f},
        {21.2839394f, 4.21107578f},
        {21.5134335f, 4.18201113f},
        {21.3311672f, 4.48657703f},
        {20.7323494f, 5.1461606f},
        {19.7318802f, 6.15631247f},
        {18.3678894f, 7.48382473f},
        {16.699934f, 9.06581211f},
        {14.8085184f, 10.8158302f},
        {12.7900753f, 12.6295052f},
        {10.7482815f, 14.3991823f},
        {8.78862572f, 16.0238914f},
        {7.00460243f, 17.4210987f},
        {5.47372961f, 18.5340958f},
        {4.25039387f, 19.3329468f},
        {3.36328173f, 19.811964f},
        {2.81538486f, 19.9840927f},
        {2.58948469f, 19.8718357f},
        {2.65105176f, 19.5040016f},
        {2.95690846f, 18.9084587f},
        {3.46074581f, 18.1137733f},
        {4.11835527f, 17.1490993f},
        {4.88872719f, 16.0458336f},
        {5.73563671f, 14.8375816f},
        {6.62709618f, 13.5590382f},
        {7.53244209f, 12.2455883f},
        {8.42360878f, 10.9295044f},
        {9.27453136f, 9.63788319f},
        {10.0642948f, 8.39104271f},
        {10.7789106f, 7.20546055f},
        {11.4135971f, 6.09324074f},
        {11.9716482f, 5.0645318f},
        {12.4616327f, 4.12709379f},
        {12.8945465f, 3.28821564f},
        {13.2772799f, 2.55417299f},
        {13.6116743f, 1.92755163f},
        {13.891387f, 1.40905368f},
        {14.1054392f, 0.994088531f},
        {14.2386284f, 0.67426163f},
        {14.2792521f, 0.437778682f},
        {14.2179613f, 0.271396369f},
        {14.0524597f, 0.159712657f},
        {13.7857838f, 0.0889471918f},
        {13.4275551f, 0.0462926514f},
        {12.9915123f, 0.0223620143f},
        {12.493269f, 0.0100606997f},
        {11.9509268f, 0.00406289194f},
        {11.3845606f, 0.00118680974f},
        {10.8138018f, 1.45776312e-05f},
        {10.2591953f, 0.0f},
        {9.74144936f, 0.0f},
        {9.27574921f, 0.0f},
        {8.86990738f, 0.0f},
        {8.52191448f, 0.0f},
        {8.21993828f, 0.0f},
        {7.94532394f, 0.0f},
        {7.67654896f, 0.0f},
        {7.39537811f, 0.0f},
        {7.08874702f, 0.0f},
        {6.75413322f, 0.0f},
        {6.39824915f, 0.0f},
        {6.03433037f, 0.0f},
        {5.67892933f, 0.0f},
        {5.34695625f, 0.0f},
        {5.04870367f, 0.0f},
        {4.79092169f, 0.0f},
        {4.57563925f, 0.0f},
        {4.40068626f, 0.0f},
        {4.26082277f, 0.0f},
        {4.14864159f, 0.0f},
        {4.05487299f, 0.0f},
        {3.97015095f, 0.0f},
        {3.8855319f, 0.0f},
        {3.79406762f, 0.0f},
        {3.69024873f, 0.0f},
        {3.57139397f, 0.0f},
        {3.43772817f, 0.0f},
        {3.29134989f, 0.0f},
        {3.13555813f, 0.0f},
        {2.97354579f, 0.0f},
        {2.80786395f, 0.0f},
        {2.64087248f, 0.0f},
        {2.47435045f, 0.0f},
        {2.30958176f, 0.0f},
        {2.14750099f, 0.0f},
        {1.9889431f, 0.0f},
        {1.83503687f, 0.0f},
        {1.68760467f, 0.0f},
        {1.54933918f, 0.0f},
        {1.42371333f, 0.0f},
        {1.31393409f, 0.0f},
        {1.2222836f, 0.0f},
        {1.14922762f, 0.0f},
        {1.0937345f, 0.0f},
        {1.05286026f, 0.0f},
        {1.02243423f, 0.0f},
        {0.996904075f, 0.0f},
        {0.970643163f, 0.0f},
        {0.938251555f, 0.0f},
        {0.894970953f, 0.0f},
        {0.837342441f, 0.0f},
        {0.76407212f, 0.0f},
        {0.67614156f, 0.0f},
        {0.577134132f, 0.0f},
        {0.473008037f, 0.0f},
        {0.370725751f, 0.0f},
        {0.276880413f, 0.0f},
        {0.196450129f, 0.0f},
        {0.132056341f, 0.0f},
        {0.0838937312f, 0.0f},
        {0.0502393134f, 0.0f},
        {0.0282675233f, 0.0f},
        {0.0148644401f, 0.0f},
        {0.00722457562f, 0.0f},
        {0.0031551437f, 0.0f},
        {0.00112944422f, 0.0f},
        {0.000187045269f, 0.0f},
        {9.9714498e-06f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
        {0.0f, 0.0f},
    };
    constexpr int bins = sizeof(smooth) / sizeof(smooth[0]);
    static_assert(bins == 1140);
    auto ramp = static_cast<DWORD*>(
        HeapAlloc(GetProcessHeap(), 0, bins * steps * sizeof(DWORD)));
    if (!ramp)
        return nullptr;
    float opacity = peak / 64.f;
    for (int k = 0; k < bins * steps; k++) {
        const auto& l = smooth[k / steps];
        const auto& r = smooth[std::min(k / steps + 1, bins - 1)];
        float t = float(k % steps) / steps;
        DWORD p = std::min<DWORD>(
            peak, DWORD((l.p + (r.p - l.p) * t) * opacity + .5f));
        DWORD a = std::min<DWORD>(
            peak, p + DWORD((l.a + (r.a - l.a) * t) * opacity + .5f));
        ramp[k] = (a << 24) | p * 0x010101;
    }
    return ramp;
}

template <class T>
struct Scoped {
    T* p{};
    ~Scoped() {
        if (p)
            p->Release();
    }
    T* operator->() const { return p; }
};
CO_MTA_USAGE_COOKIE bitmapLifetime{};
void FreePixels() {
    phaseStep = 0;
    if (atlas)
        atlas->Release();
    atlas = nullptr;
    if (bitmapLifetime)
        CoDecrementMTAUsage(bitmapLifetime);
    bitmapLifetime = nullptr;
}

// Signed distance from a rounded rectangle. The four corners and four
// edge strips are generated once, never stretched across the desktop.
DWORD Pixel(double x, double y, DWORD tint = 0, bool fillOnly = false) {
    double dx = outer + radius - x, dy = outer + radius - y;
    double d = std::hypot(std::max(dx, 0.), std::max(dy, 0.)) +
               std::min(std::max(dx, dy), 0.) - radius;
    double r = 0, g = 0, b = 0, a = 0;
    auto over = [&](double opacity, double red, double green, double blue) {
        r = r * (1 - opacity) + red * opacity;
        g = g * (1 - opacity) + green * opacity;
        b = b * (1 - opacity) + blue * opacity;
        a = a * (1 - opacity) + opacity;
    };
    auto edge = [d](double t) { return std::clamp(t - d + .5, 0., 1.); };
    double distance = std::max(0., d);
    over(.47 * std::exp(-distance * .44) * (1 - edge(0)), 2, 8, 19);
    // Leave the inside clear. A translucent fill here doubles the tint
    // where the reflection meets the rim.
    over(.79 * (edge(0) - edge(-1)), 15, 28, 46);
    over(.60 * (edge(-1) - edge(-2)), 230, 246, 255);
    // The two rim bands and glass occupy disjoint subpixel coverages.
    // Match the straight strips at the tangencies and stop at the inner arc.
    double coverage = edge(-2);
    if (fillOnly) {
        // The fixed rim is composited over the animated glass.
        coverage = std::min(1., coverage / (1. - a));
        r = g = b = a = 0;
    }
    a += coverage * (tint >> 24) / 255.;
    r += coverage * ((tint >> 16) & 255);
    g += coverage * ((tint >> 8) & 255);
    b += coverage * (tint & 255);
    return (DWORD(a * 255 + .5) << 24) | (DWORD(r + .5) << 16) |
           (DWORD(g + .5) << 8) | DWORD(b + .5);
}
constexpr int snapPeak = 64;  // 25% on the large drag outline
// Relative to the original at 720p, doubling height multiplies the
// on-screen width by 1.5. The common atlas has a 1:1 viewport at 1440p.
inline SIZE Viewport(int w, int h) {
    double scale = std::pow(std::max(h, 1) / 1440., std::log2(1.5));
    return {std::clamp<LONG>(std::lround(w / scale), 1, LONG(tw)),
            std::clamp<LONG>(std::lround(h / scale), 1, LONG(th))};
}
bool Prepare(IWICImagingFactory* f, int peak) {
    constexpr int size = side * 2 + 1;
    static_assert(size == tile);
    sw = 802;
    sh = 604;
    // A centered viewport can contract to 720p without reloading DWM.
    tw = 3200;
    th = 1800;
    const int height = int(th) + size + tile * (capacity / columns);
    if (tw < tile * columns ||
        FAILED(f->CreateBitmap(tw, height, GUID_WICPixelFormat32bppPBGRA,
                               WICBitmapCacheOnLoad, &atlas)))
        return false;
    Scoped<IWICBitmapLock> lock;
    WICRect area{0, 0, int(tw), height};
    UINT stride{}, bytes{};
    BYTE* bits{};
    if (FAILED(atlas->Lock(&area, WICBitmapLockWrite, &lock.p)) ||
        FAILED(lock->GetStride(&stride)) ||
        FAILED(lock->GetDataPointer(&bytes, &bits)) || stride < tw * 4 ||
        bytes < stride * height)
        return false;
    std::memset(bits, 0, bytes);
    for (int y = 0; y < size; y++)
        for (int x = 0; x < size; x++)
            reinterpret_cast<DWORD*>(bits + y * stride)[x] = Pixel(
                std::min(x, size - 1 - x) + .5, std::min(y, size - 1 - y) + .5);
    // Filter the one-pixel highlight along the direction of travel.
    // The spare top row of the atlas holds all four strips for each speed.
    if (tw < (sweepEnd + 1) * size)
        return false;
    for (int level = 1; level <= sweepEnd; level++) {
        for (int axis = 0; axis < 2; axis++)
            for (int i = 0; i < size; i++) {
                auto pixel = [&](int pos) -> DWORD& {
                    int x = axis ? side : pos, y = axis ? pos : side;
                    return reinterpret_cast<DWORD*>(bits + y * stride)[x];
                };
                DWORD value = 0;
                for (int shift = 0; shift < 32; shift += 8) {
                    auto component = [&](int j) {
                        return int(
                            (pixel(std::clamp(j, 0, size - 1)) >> shift) & 255);
                    };
                    if (level > wing) {
                        // One continuous triangular exposure for retargeting.
                        // Interpolate adjacent radii so the rim sharpens
                        // gradually.
                        auto filter = [&](int radius) {
                            double sum = 0;
                            for (int j = 1 - radius; j < radius; j++)
                                sum +=
                                    (radius - std::abs(j)) * component(i + j);
                            return sum / (radius * radius);
                        };
                        double radius = 1. + 8. * (level - wing) / rimSteps;
                        int lo = int(radius);
                        double part = radius - lo;
                        value |= DWORD((1 - part) * filter(lo) +
                                       part * filter(lo + 1) + .5)
                                 << shift;
                        continue;
                    }
                    int sum = 0;
                    int highlight = 0;
                    for (int j = -4; j <= 4; j++) {
                        int weight = 5 - std::abs(j);
                        sum += weight * component(i + j);
                        if (std::min(i + j, size - 1 - i - j) == outer + 2)
                            highlight += weight * component(outer + 1);
                    }
                    int original = (pixel(i) >> shift) & 255;
                    // High retains 80% of the normal softened rim at the
                    // current position. Each of four satellite strips gets 5%.
                    int blend = level == wing      ? rimSteps
                                : level >= shutter ? level - rimSteps
                                                   : level;
                    int normal = ((rimSteps - blend) * 25 * original +
                                  blend * sum + rimSteps * 12) /
                                 (25 * rimSteps);
                    // Extend the initial highlight half a pixel toward the
                    // inside.
                    int channel = level == wing ? (sum + 250) / 500
                                  : UsesSamples(level)
                                      ? (normal * 40 + highlight + 25) / 50
                                      : normal;
                    value |= DWORD(channel) << shift;
                }
                int x = level * size + (axis ? side : i), y = axis ? i : side;
                reinterpret_cast<DWORD*>(bits + y * stride)[x] = value;
            }
    }
    auto ramp = MakeBands(peak);
    if (!ramp)
        return false;
    // Narrow the bands about the virtual desktop center. Continue the
    // filtered profile through its endpoints to avoid a wrap seam.
    const double frequency = 4. / 3. * density;
    const double step = frequency * sw * steps / 2560;
    const double centerBin = 335 + .5 * ((sw - 1) - slope * (sh - 1));
    const int low = int(std::ceil((335 - slope * (sh - 1)) * steps));
    const int high = (335 + int(sw) - 1) * steps;
    // One intercept selects the same diagonal in the body and corner.
    skew = slope * sh * 2560. / (sw * 1440.);
    double span = (tw - 1) + skew * (th - 1);
    phaseStep = span / (capacity - 1);
    auto sample = [&](double phase) {
        int i = int(
            std::floor(centerBin * steps + (phase - span * .5) * step + .5));
        if (i < low)
            i = 2 * low - i;
        if (i > high)
            i = 2 * high - i;
        return ramp[std::clamp(i, low, high)];
    };
    for (UINT y = 0; y < th; y++) {
        auto row = reinterpret_cast<DWORD*>(bits + (size + y) * stride);
        for (UINT x = 0; x < tw; x++)
            row[x] = sample(x + skew * (th - 1 - y));
    }
    // Spend more of the tile budget near steep ramps. Compare both black
    // and white composites over the full diagonal span of a 10 px corner.
    constexpr int slots = 4800;
    auto mass = static_cast<float*>(
        HeapAlloc(GetProcessHeap(), 0, (slots + 1) * sizeof(float)));
    if (!mass) {
        HeapFree(GetProcessHeap(), 0, ramp);
        return false;
    }
    mass[0] = 0;
    for (int k = 1; k <= slots; k++) {
        double p = span * (k - .5) / slots;
        int weight = 1;
        for (int j = -10; j <= 6; j += 2) {
            DWORD a = sample(p + j), b = sample(p + j + 4);
            int l = int(a & 255) - int(b & 255),
                d = l - int(a >> 24) + int(b >> 24);
            weight = std::max({weight, std::abs(l) * 3, std::abs(d) * 3});
        }
        mass[k] = mass[k - 1] + weight;
    }
    for (int k = 0; k < capacity; k++) {
        double target = double(mass[slots]) * k / (capacity - 1);
        int j =
            int(std::lower_bound(mass + 1, mass + slots + 1, target) - mass);
        phaseTable[k] =
            (j - 1 + (target - mass[j - 1]) / (mass[j] - mass[j - 1])) * span /
            slots;
    }
    HeapFree(GetProcessHeap(), 0, mass);
    // Cache the glass only. The first tile supplies the separate rim and
    // shadow.
    constexpr int start = outer + 2, extent = side - start;
    for (int k = 0; k < capacity; k++) {
        for (int j = 0; j < 4; j++) {
            auto part = TileRect(k, j);
            for (int y = 0; y < extent; y++) {
                auto row = reinterpret_cast<DWORD*>(
                    bits + (part.top + (j & 2 ? 0 : start) + y) * stride);
                for (int x = 0; x < extent; x++) {
                    double dx = x - (extent - 1) * .5,
                           dy = y - (extent - 1) * .5;
                    auto tint = sample(phaseTable[k] + dx - skew * dy);
                    row[part.left + (j & 1 ? 0 : start) + x] = Pixel(
                        start + .5 + (j & 1 ? extent - 1 - x : x),
                        start + .5 + (j & 2 ? extent - 1 - y : y), tint, true);
                }
            }
        }
    }
    HeapFree(GetProcessHeap(), 0, ramp);
    return true;
}
bool Load(int peak = snapPeak) {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(hr))
        return false;
    bool ok = false;
    {
        Scoped<IWICImagingFactory> factory;
        if (SUCCEEDED(CoCreateInstance(
                CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                IID_IWICImagingFactory, reinterpret_cast<void**>(&factory.p))))
            ok = Prepare(factory.p, peak);
    }
    // Keep the WIC atlas valid after the initialization thread leaves COM.
    if (ok)
        ok = SUCCEEDED(CoIncrementMTAUsage(&bitmapLifetime));
    if (!ok)
        FreePixels();
    CoUninitialize();
    return ok;
}
}  // namespace Aero
// Read display metadata at initialization or settings changes, never in a
// frame.
namespace Aero {
enum class Mode { Automatic, Adaptive, Manual };
struct Display {
    HMONITOR monitor{};
    WCHAR name[CCHDEVICENAME]{};
    RECT area{};
    double inches{};
    UINT dpi{96};
};
struct Options {
    Mode mode{Mode::Automatic};
    int percent{100};
    int used{};
    Display displays[16]{};
};
double DisplayInches(const wchar_t* device) {
    DISPLAY_DEVICEW monitor{sizeof(monitor)};
    if (!EnumDisplayDevicesW(device, 0, &monitor,
                             EDD_GET_DEVICE_INTERFACE_NAME))
        return 0;
    auto id = monitor.DeviceID;
    if (_wcsnicmp(id, L"\\\\?\\DISPLAY#", 12))
        return 0;
    id += 4;
    auto end = wcsrchr(id, L'#');
    if (!end)
        return 0;
    *end = 0;
    for (auto p = id; *p; p++)
        if (*p == L'#')
            *p = L'\\';
    WCHAR path[300]{};
    if (swprintf(path, 300,
                 L"SYSTEM\\CurrentControlSet\\Enum\\%ls\\Device Parameters",
                 id) < 0)
        return 0;
    BYTE bytes[4096]{};
    DWORD size = sizeof(bytes);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, path, L"EDID", RRF_RT_REG_BINARY,
                     nullptr, bytes, &size) ||
        size < 128 || !bytes[21] || !bytes[22])
        return 0;
    unsigned sum = 0;
    for (int i = 0; i < 128; i++)
        sum += bytes[i];
    if ((sum & 255) || bytes[0] || bytes[1] != 255 || bytes[7])
        return 0;
    double diagonal = std::hypot(double(bytes[21]), double(bytes[22])) / 2.54;
    return diagonal >= 7 && diagonal <= 100 ? diagonal : 0;
}
BOOL CALLBACK CollectDisplay(HMONITOR m, HDC, LPRECT, LPARAM arg) {
    auto& config = *reinterpret_cast<Options*>(arg);
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (config.used >= 16 || !GetMonitorInfoW(m, &info))
        return TRUE;
    auto& d = config.displays[config.used++];
    d.area = info.rcMonitor;
    std::wmemcpy(d.name, info.szDevice, CCHDEVICENAME);
    d.monitor = m;
    UINT dx{}, dy{};
    if (SUCCEEDED(GetDpiForMonitor(m, MDT_EFFECTIVE_DPI, &dx, &dy)) &&
        dx >= 96 && dx <= 480)
        d.dpi = dx;
    return TRUE;
}
double Estimate(int w, int h, UINT dpi) {
    // Approximate common monitor sizes. Scaling is a weak hint only.
    double shortSide = std::min(w, h);
    double inches = shortSide <= 768    ? 13.3
                    : shortSide <= 1080 ? 18.55
                    : shortSide <= 1440 ? 26.5
                                        : 31.5;
    return inches / std::pow(std::max(96u, dpi) / 96., .35);
}
SIZE ScaledViewport(int w,
                    int h,
                    Mode mode,
                    int percent,
                    double inches,
                    UINT dpi) {
    if (mode == Mode::Adaptive)
        return Viewport(w, h);
    // At 100% a band has its original screen-relative width. Automatic
    // multiplies physical width by sqrt(diagonal / reference diagonal).
    const double diagonal = inches > 0 ? inches : Estimate(w, h, dpi);
    double scale =
        mode == Mode::Manual
            ? (w / 1920.) * (std::clamp(percent, 60, 200) / 100.)
            : (std::hypot(double(w), double(h)) / std::hypot(1920., 1080.)) *
                  std::sqrt(15.6 / diagonal);
    scale = std::max({scale, double(w) / tw, double(h) / th});
    return {std::clamp<LONG>(std::lround(w / scale), 1, LONG(tw)),
            std::clamp<LONG>(std::lround(h / scale), 1, LONG(th))};
}
// Compensate for the scale baked into the atlas, including after a live
// mode change. Preserve the aspect ratio when the viewport reaches its limit.
SIZE TextureView(int w,
                 int h,
                 Mode mode,
                 int percent,
                 double inches,
                 UINT dpi) {
    auto v = ScaledViewport(w, h, mode, percent, inches, dpi);
    double d = std::max({density, double(v.cx) / tw, double(v.cy) / th});
    return {std::max(1L, std::lround(v.cx / d)),
            std::max(1L, std::lround(v.cy / d))};
}
SRWLOCK configLock = SRWLOCK_INIT;
Options options{};
// Query display geometry once per drag or hover. Keep EDID reads out of
// frame updates. A concurrent settings change always wins.
Options RefreshDisplays() {
    Options old{}, next{};
    AcquireSRWLockShared(&configLock);
    old = options;
    ReleaseSRWLockShared(&configLock);
    if (!EnumDisplayMonitors(nullptr, nullptr, CollectDisplay, LPARAM(&next)) ||
        !next.used)
        return old;
    for (int i = 0; i < next.used; ++i) {
        auto& d = next.displays[i];
        const auto& prev = old.displays[i];
        bool same = i < old.used && prev.monitor == d.monitor &&
                    !wcscmp(prev.name, d.name) &&
                    EqualRect(&prev.area, &d.area) && prev.dpi == d.dpi;
        d.inches = same ? prev.inches : DisplayInches(d.name);
    }
    AcquireSRWLockExclusive(&configLock);
    next.mode = options.mode;
    next.percent = options.percent;
    options = next;
    ReleaseSRWLockExclusive(&configLock);
    return next;
}
SIZE SelectView(RECT r, int& x, int& y, int& w, int& h) {
    AcquireSRWLockShared(&configLock);
    Mode mode = options.mode;
    int percent = options.percent;
    Display selected{};
    LONGLONG best = -1;
    for (int i = 0; i < options.used; i++) {
        auto& d = options.displays[i];
        RECT overlap{};
        IntersectRect(&overlap, &d.area, &r);
        auto area = LONGLONG(overlap.right - overlap.left) *
                    (overlap.bottom - overlap.top);
        if (area > best) {
            best = area;
            selected = d;
        }
    }
    bool multi = options.used > 1;
    ReleaseSRWLockShared(&configLock);
    if (mode != Mode::Adaptive && multi && best > 0) {
        x = selected.area.left;
        y = selected.area.top;
        w = selected.area.right - x;
        h = selected.area.bottom - y;
    }
    return TextureView(w, h, mode, percent, selected.inches, selected.dpi);
}
}  // namespace Aero

int ReflectionPeak() {
    int opacity = std::clamp(Wh_GetIntSetting(L"reflectionOpacity"), 0, 100);
    return (255 * opacity + 50) / 100;
}
int loadedSnapPeak{};
void ReadWidth(Aero::Options& next) {
    using Aero::Mode;
    auto setting = WindhawkUtils::StringSetting::make(L"advanced.streakMode");
    if (!wcscmp(setting, L"manual"))
        next.mode = Mode::Manual;
    else if (!wcscmp(setting, L"adaptive"))
        next.mode = Mode::Adaptive;
    next.percent =
        std::clamp(Wh_GetIntSetting(L"advanced.streakWidth"), 60, 200);
}
void ConfigureStreaks(bool initial = false) {
    using namespace Aero;
    Options next{};
    ReadWidth(next);
    auto quality =
        WindhawkUtils::StringSetting::make(L"advanced.motionQuality");
    LONG level = 2;
    if (!wcscmp(quality, L"basic"))
        level = 0;
    else if (!wcscmp(quality, L"standard"))
        level = 1;
    InterlockedExchange(&Aero::motionQuality, level);
    AcquireSRWLockExclusive(&configLock);
    options.mode = next.mode;
    options.percent = next.percent;
    ReleaseSRWLockExclusive(&configLock);
    if (!initial)
        return;
    next = RefreshDisplays();
    auto& d = next.displays[0];
    int w = d.area.right - d.area.left, h = d.area.bottom - d.area.top;
    if (w > 0 && h > 0) {
        if (next.used == 1 && w <= 3200 && h <= 1800 && d.dpi == 96) {
            tw = 3200;
            th = 1800;
            auto v =
                ScaledViewport(w, h, next.mode, next.percent, d.inches, d.dpi);
            density = std::clamp(double(v.cx) / w, .9, 1.1);
        }
    }
}
void SnapSettingsChanged() {
    ConfigureStreaks();
}

// from Windows 10 uDWM
constexpr float g_RectDuration = 0.2f;
constexpr float g_LayoutMoveDuration = 0.2f;
constexpr float g_FadeOutDuration = 0.2f;
constexpr float g_DisabledAnimationDuration = 0.000001f;
constexpr double g_RippleDuration = 0.2;
constexpr int g_RippleThemePart = 59;
constexpr unsigned int g_RippleFrameCount = 12;
constexpr unsigned int g_AtlasPartCount = 13;
constexpr int g_AtlasNoOverride = 0x7FFFFFFF;
struct SnapNotification {
    BYTE prefix[8];
    HWND hwnd;
    RECT target;
    POINT origin;
};
static_assert(sizeof(SnapNotification) == 40);
static_assert(offsetof(SnapNotification, hwnd) == 8);
static_assert(offsetof(SnapNotification, target) == 16);
static_assert(offsetof(SnapNotification, origin) == 32);

struct InterpolationParameters {
    std::uint64_t mode;
    std::uint64_t reserved[3];
    double endValue;
};
static_assert(sizeof(InterpolationParameters) == 40);
// 19041 CAnimatedGlassSheet constructs its rectangle CTimeline<float> with
// InterpolationMode 0. The 26100 extended constructor reads this first DWORD
// and forwards it to the same legacy InterpolationMode constructor.
constexpr InterpolationParameters g_Win10LinearInterpolation{0, {}, 1.0};

struct AtlasMargins {
    LONG cxLeftWidth;
    LONG cxRightWidth;
    LONG cyTopHeight;
    LONG cyBottomHeight;
};

using AtlasRecord = std::array<int, 6>;
using AtlasRecords = std::array<AtlasRecord, g_AtlasPartCount>;
using AtlasSizes = std::array<SIZE, g_AtlasPartCount>;
using AtlasSources = std::array<void*, g_AtlasPartCount>;
using RippleFrames = std::array<void*, g_RippleFrameCount>;

using ArrangementHook = HRESULT (*)(void*, const SnapNotification*);
using HResultMethod = HRESULT (*)(void*);
using DestroySheet = void (*)(void*);
using RectAnimation22000 = HRESULT (*)(void*,
                                       const RECT*,
                                       const RECT*,
                                       float,
                                       InterpolationParameters);
using RectAnimationExtended = HRESULT (*)(void*,
                                          const RECT*,
                                          const RECT*,
                                          float,
                                          InterpolationParameters,
                                          float);
using UpdateRectInternal = HRESULT (*)(void*, const RECT*);
using StopAnimations = HRESULT (*)(void*);
using AdjustRect = HRESULT (*)(void*, RECT*);
using AlphaAnimation = HRESULT (*)(void*, float, float, float);
using SetOpacity = void (*)(void*, double);
using IsWindowAnimationEnabled = bool (*)();
using GetTheme = void* (*)(int);
using CreateBitmapsFromAtlasImageStrip =
    HRESULT (*)(void*, int, unsigned int, void*, void**);
using CreateObject = HRESULT (*)(void**);
using AddChild = HRESULT (*)(void*, void*, bool);
using InsertChild = HRESULT (*)(void*, void*, void*);
using InsertRelative = HRESULT (*)(void*, void*, void*, bool, bool);
using SetBitmapSource = void (*)(void*, void*);
using SetBitmapSourceResult = HRESULT (*)(void*, void*);
using SetSize = void (*)(void*, int, int);
using SetSizeResult = HRESULT (*)(void*, const SIZE*);
using SetInset = void (*)(void*, int);
using InsertAtlasImage = HRESULT (*)(void*, void*, unsigned int);
using RemoveAllAtlasImages = void (*)(void*);
using SetAtlasInset = void (*)(void*, const AtlasMargins*);
using SetAtlasSize = void (*)(void*, const SIZE*);
using SetHiddenMargins = void (*)(void*, unsigned int);
using SetDirtyFlags = void (*)(void*, unsigned long, unsigned long);
using SetVisualOffset = void (*)(void*, const POINT*);
using EnableBorder = HRESULT (*)(void*, bool);
using GetWindowFramePart = void* (*)(void*, unsigned int);
using MonitorDpiFromPoint = unsigned int (*)(POINT);
using GetDisplayDpiScale = HRESULT (*)(void*, HMONITOR, float*);
using GetRootVisualForDesktop = void* (*)(void*, std::uint64_t);
using FindWindowDataByHwnd = void* (*)(void*, HWND);
using SetBorderContent = HRESULT (*)(void*, void*);
using ReleaseObject = ULONG (*)(void*);
using GetGlobalTime = double (*)();
using RtlGetVersionFunction = LONG(WINAPI*)(OSVERSIONINFOW*);

enum class RectAnimationAbi {
    Build22000,
    Extended,
};

struct DwmOffsets {
    std::size_t windowDesktopId;  // the same
    std::size_t windowVisual;     // the same
    std::size_t windowRelatedHwnd;
    std::size_t bitmapSize;  // the same
    std::size_t visualChildren;
    std::size_t atlasHiddenMargins;  // the same
};

struct DwmProfile {
    DwmOffsets offsets;
    RectAnimationAbi rectAnimationAbi;
    bool legacyVisualApi;
    bool useRelatedReferenceVisual;
    bool rootInsertRelativeFlag;
    bool childInsertRelativeFlag;
    bool fadeBeforeNativeEnd;
    bool hasHiddenMarginsSetter;
    bool hasRemoveAllAtlasImages;
};

constexpr DwmProfile g_Profile22000{
    .offsets =
        {
            .windowDesktopId = 0x88,
            .windowVisual = 0x1B8,
            .windowRelatedHwnd = 0,
            .bitmapSize = 0x18,
            .visualChildren = 0x20,
            .atlasHiddenMargins = 0x40,
        },
    .rectAnimationAbi = RectAnimationAbi::Build22000,
    .legacyVisualApi = true,
    .useRelatedReferenceVisual = false,
    .rootInsertRelativeFlag = true,
    .childInsertRelativeFlag = true,
    .fadeBeforeNativeEnd = true,
    .hasHiddenMarginsSetter = false,
    .hasRemoveAllAtlasImages = false,
};

constexpr DwmProfile g_Profile2262x{
    .offsets =
        {
            .windowDesktopId = 0x88,
            .windowVisual = 0x1B8,
            .windowRelatedHwnd = 0x298,
            .bitmapSize = 0x18,
            .visualChildren = 0x20,
            .atlasHiddenMargins = 0x40,
        },
    .rectAnimationAbi = RectAnimationAbi::Extended,
    .legacyVisualApi = true,
    .useRelatedReferenceVisual = true,
    .rootInsertRelativeFlag = false,
    .childInsertRelativeFlag = false,
    .fadeBeforeNativeEnd = false,
    .hasHiddenMarginsSetter = false,
    .hasRemoveAllAtlasImages = true,
};

constexpr DwmProfile g_Profile26100{
    .offsets =
        {
            .windowDesktopId = 0x88,
            .windowVisual = 0x1B8,
            .windowRelatedHwnd = 0x298,
            .bitmapSize = 0x18,
            .visualChildren = 0,
            .atlasHiddenMargins = 0x40,
        },
    .rectAnimationAbi = RectAnimationAbi::Extended,
    .legacyVisualApi = false,
    .useRelatedReferenceVisual = true,
    .rootInsertRelativeFlag = false,
    .childInsertRelativeFlag = false,
    .fadeBeforeNativeEnd = false,
    .hasHiddenMarginsSetter = true,
    .hasRemoveAllAtlasImages = true,
};

template <typename T>
T ReadField(const void* object, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const BYTE*>(object) + offset,
                sizeof(value));
    return value;
}

bool IsReadableMemory(const void* address, std::size_t size) {
    if (!address || !size)
        return false;

    MEMORY_BASIC_INFORMATION memory{};
    if (!VirtualQuery(address, &memory, sizeof(memory)) ||
        memory.State != MEM_COMMIT ||
        (memory.Protect & (PAGE_GUARD | PAGE_NOACCESS))) {
        return false;
    }

    switch (memory.Protect & 0xFF) {
        case PAGE_READONLY:
        case PAGE_READWRITE:
        case PAGE_WRITECOPY:
        case PAGE_EXECUTE_READ:
        case PAGE_EXECUTE_READWRITE:
        case PAGE_EXECUTE_WRITECOPY:
            break;
        default:
            return false;
    }

    const auto regionStart =
        reinterpret_cast<std::uintptr_t>(memory.BaseAddress);
    const auto regionEnd = regionStart + memory.RegionSize;
    const auto addressValue = reinterpret_cast<std::uintptr_t>(address);
    return regionEnd >= regionStart && addressValue >= regionStart &&
           addressValue <= regionEnd && size <= regionEnd - addressValue;
}

template <typename T>
bool TryReadField(const void* object, std::size_t offset, T* value) {
    if (!object || !value)
        return false;

    const auto base = reinterpret_cast<std::uintptr_t>(object);
    if (offset > UINTPTR_MAX - base)
        return false;

    const void* address = reinterpret_cast<const void*>(base + offset);
    if (!IsReadableMemory(address, sizeof(T)))
        return false;
    std::memcpy(value, address, sizeof(T));
    return true;
}

template <typename T>
void WriteField(void* object, std::size_t offset, const T& value) {
    std::memcpy(static_cast<BYTE*>(object) + offset, &value, sizeof(value));
}

const DwmProfile* g_Profile{};
HMODULE g_uDwmModule{};

#define DEFINE_FIELD_ACCESSOR(type, name, member)                  \
    type name(const void* object) {                                \
        return ReadField<type>(object, g_Profile->offsets.member); \
    }

DEFINE_FIELD_ACCESSOR(std::uint64_t, WindowDesktopId, windowDesktopId)
DEFINE_FIELD_ACCESSOR(HWND, WindowRelatedHwnd, windowRelatedHwnd)
DEFINE_FIELD_ACCESSOR(SIZE, BitmapSize, bitmapSize)

#undef DEFINE_FIELD_ACCESSOR

bool IsDwmImageAddress(const void* address) {
    MEMORY_BASIC_INFORMATION memory{};
    return g_uDwmModule && IsReadableMemory(address, sizeof(void*)) &&
           VirtualQuery(address, &memory, sizeof(memory)) &&
           memory.Type == MEM_IMAGE && memory.AllocationBase == g_uDwmModule;
}

bool IsDwmObjectPointer(const void* object) {
    void* vtable{};
    if (!TryReadField(object, 0, &vtable))
        return false;
    return IsDwmImageAddress(vtable);
}

bool g_WindowVisualValidationLogged{};

void* WindowVisual(const void* object) {
    void* visual{};
    if (!TryReadField(object, g_Profile->offsets.windowVisual, &visual) ||
        !IsDwmObjectPointer(visual)) {
        if (!g_WindowVisualValidationLogged) {
            Wh_Log(L"Snap reference visual failed validation");
            g_WindowVisualValidationLogged = true;
        }
        return nullptr;
    }

    return visual;
}

struct AtlasState {
    void* fill{};
    void* visual{};
    void* sheet{};
    void* list{};
    void* owner{};
    void* border{};
    AtlasMargins frameInsets{};
    bool attached{};
};
AtlasState g_Atlas;

struct RippleState {
    RippleFrames frames{};
    void* container{};
    void* image{};
    void* sheet{};
    double startTime{};
    int frameIndex{-1};
    bool active{};
    bool loggedUnavailable{};
};
RippleState g_Ripple;

struct Win10AnimationState {
    void* sheet{};
    RECT source{};
    RECT target{};
    RECT displayed{};
    double rectStartTime{};
    double alphaStartTime{};
    float rectDuration{};
    float alphaSource{};
    float alphaTarget{};
    float alphaDuration{};
    bool rectActive{};
    bool alphaActive{};
    bool holdRect{};
};
Win10AnimationState g_Animation;

struct NativeSnapCapture {
    void* sheet{};
    RECT rect{};
    bool rectValid{};
    double opacity{};
    bool opacityValid{};
    bool nativeAnimationActive{};
    bool nativeAnimationStateValid{};
    bool animationEnabled{};
    bool animationEnabledValid{};
};

thread_local NativeSnapCapture g_NativeSnapCapture;
thread_local bool g_CapturingArrangement{};
thread_local void* g_DestroyedSheetDuringUpdate{};
thread_local bool g_InNativeUpdateTransition{};

void* g_SnapList{};
void* g_SnapOwner{};
void* g_SnapSheet{};
RECT g_SnapRect{};
bool g_SnapRectValid{};
double g_SnapOpacity{1.0};
bool g_SnapOpacityValid{};
bool g_SnapActive{};
bool g_SnapNativeAnimationActive{};
bool g_SnapAnimationEnabled{};
bool g_SnapAnimationEnabledValid{};

ArrangementHook g_StartOriginal;
ArrangementHook g_ContinueOriginal;
HResultMethod g_EndOriginal;
HResultMethod g_TransitionDestroyedOriginal;
DestroySheet g_DestroySheetOriginal;
HResultMethod g_UpdateTransitionOriginal;
RectAnimation22000 g_StartRectAnimation22000;
RectAnimationExtended g_StartRectAnimationExtended;
UpdateRectInternal g_UpdateRectInternal;
StopAnimations g_StopAnimationsOriginal;
AdjustRect g_AdjustTargetRect;
AlphaAnimation g_StartAlphaAnimation;
SetOpacity g_SetOpacity;
IsWindowAnimationEnabled g_IsWindowAnimationEnabled;
GetTheme g_GetTheme;
CreateBitmapsFromAtlasImageStrip g_CreateBitmapsFromAtlasImageStrip;
CreateObject g_CreateContainerVisual;
CreateObject g_CreateVisual;
CreateObject g_CreateImage;
AddChild g_AddChild;
InsertChild g_InsertChildBefore;
InsertChild g_InsertChildAfter;
InsertRelative g_InsertRelative;
HResultMethod g_RemoveSelfFromParent;
void* g_SetBitmapSourceAddress{};
SetSize g_SetSize;
SetSizeResult g_SetSizeResult;
SetInset g_SetInsetLeft;
SetInset g_SetInsetTop;
CreateObject g_CreateAtlasVisual;
CreateObject g_CreateAtlasImage;
InsertAtlasImage g_InsertAtlasImage;
RemoveAllAtlasImages g_RemoveAllAtlasImages;
SetBitmapSource g_SetAtlasBitmapSource;
SetAtlasInset g_SetAtlasInset;
SetAtlasSize g_SetAtlasSize;
SetHiddenMargins g_SetHiddenMargins;
SetDirtyFlags g_SetAtlasDirtyFlags;
SetVisualOffset g_SetVisualOffset;
EnableBorder g_EnableBorder;
GetWindowFramePart g_GetWindowFramePart;
MonitorDpiFromPoint g_MonitorDpiFromPoint;
GetDisplayDpiScale g_GetDisplayDpiScale;
GetRootVisualForDesktop g_GetRootVisualForDesktop;
FindWindowDataByHwnd g_FindWindowDataByHwnd;
SetBorderContent g_SetBorderContent;
ReleaseObject g_ReleaseObject;
GetGlobalTime g_GetGlobalTime;
// Windhawk resolves CDesktopManager::s_csDwmInstance as CDwmCS; this code
// treats its storage as CRITICAL_SECTION-compatible, which still needs build
// validation.
CRITICAL_SECTION* g_DwmLock;
void** g_WindowFramesStorage{};
void** g_DesktopManagerStorage{};
void* g_WindowBorderVtable{};
LARGE_INTEGER g_PerformanceFrequency{};
std::atomic<bool> g_Closing{false};
bool g_BorderDisableFailureLogged{};
bool g_AtlasFailureLogged{};
bool g_AnimationUpdateFailureLogged{};

class DwmLockGuard {
   public:
    explicit DwmLockGuard(CRITICAL_SECTION* lock) : m_lock(lock) {
        EnterCriticalSection(m_lock);
    }

    ~DwmLockGuard() { LeaveCriticalSection(m_lock); }

   private:
    CRITICAL_SECTION* m_lock;
};

void LogFailure(bool& logged, const wchar_t* what, HRESULT result) {
    if (!logged && FAILED(result)) {
        Wh_Log(L"%ls: 0x%08X", what, static_cast<unsigned int>(result));
        logged = true;
    }
}

bool UsesLegacyVisualApi() {
    return g_Profile->legacyVisualApi;
}

void* FindUniqueObjectByVtable(const void* owner,
                               std::size_t begin,
                               std::size_t end,
                               void* expectedVtable) {
    if (!owner || !expectedVtable || begin > end)
        return nullptr;

    void* match{};
    for (std::size_t offset = begin; offset + sizeof(void*) <= end;
         offset += alignof(void*)) {
        void* candidate{};
        if (!TryReadField(owner, offset, &candidate) ||
            !IsReadableMemory(candidate, sizeof(void*))) {
            continue;
        }
        void* candidateVtable{};
        if (!TryReadField(candidate, 0, &candidateVtable) ||
            candidateVtable != expectedVtable) {
            continue;
        }
        if (match && match != candidate)
            return nullptr;
        match = candidate;
    }
    return match;
}

void* FindSheetBorder(void* sheet) {
    return FindUniqueObjectByVtable(sheet, 0x80, 0x180, g_WindowBorderVtable);
}

void* VisualChildren(void* visual) {
    return static_cast<BYTE*>(visual) + g_Profile->offsets.visualChildren;
}

double AnimationTime() {
    if (!UsesLegacyVisualApi())
        return g_GetGlobalTime();
    LARGE_INTEGER counter{};
    QueryPerformanceCounter(&counter);
    return static_cast<double>(counter.QuadPart) /
           static_cast<double>(g_PerformanceFrequency.QuadPart);
}

bool WindowAnimationEnabled() {
    if (g_SnapAnimationEnabledValid)
        return g_SnapAnimationEnabled;
    if (!UsesLegacyVisualApi())
        return g_IsWindowAnimationEnabled();
    BOOL enabled = TRUE;
    if (SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0)) {
        return enabled != FALSE;
    }
    return true;
}

float DisplayScale() {
    void* desktopManager =
        g_DesktopManagerStorage ? *g_DesktopManagerStorage : nullptr;
    if (!desktopManager)
        return 1.0f;
    if (!UsesLegacyVisualApi()) {
        float scale = 1.0f;
        if (SUCCEEDED(g_GetDisplayDpiScale(desktopManager, nullptr, &scale)) &&
            scale > 0.0f)
            return scale;
        return 1.0f;
    }
    UINT dpi = GetDpiForSystem();
    return dpi ? static_cast<float>(dpi) / USER_DEFAULT_SCREEN_DPI : 1.0f;
}

double SheetOpacity(const void* sheet) {
    if (sheet == g_SnapSheet && g_SnapOpacityValid)
        return g_SnapOpacity;
    return 1.0;
}

RECT SheetRect(const void* sheet) {
    if (sheet == g_SnapSheet && g_SnapRectValid)
        return g_SnapRect;
    if (sheet == g_Animation.sheet && g_Animation.holdRect)
        return g_Animation.displayed;
    return {};
}

bool SheetRectAnimationActive(const void* sheet) {
    return sheet == g_SnapSheet && g_SnapNativeAnimationActive;
}

void RecordNativeRect(void* sheet, const RECT* rect, float duration) {
    if (!sheet)
        return;
    if (g_CapturingArrangement) {
        g_NativeSnapCapture.sheet = sheet;
        if (rect) {
            g_NativeSnapCapture.rect = *rect;
            g_NativeSnapCapture.rectValid = true;
        }
        g_NativeSnapCapture.nativeAnimationActive =
            duration > g_DisabledAnimationDuration * 10.0f;
        g_NativeSnapCapture.nativeAnimationStateValid = true;
        g_NativeSnapCapture.animationEnabled =
            g_NativeSnapCapture.nativeAnimationActive;
        g_NativeSnapCapture.animationEnabledValid = true;
        return;
    }
    if (sheet == g_SnapSheet) {
        if (rect) {
            g_SnapRect = *rect;
            g_SnapRectValid = true;
        }
        g_SnapNativeAnimationActive =
            duration > g_DisabledAnimationDuration * 10.0f;
    }
}

void RecordNativeRectUpdate(void* sheet, const RECT* rect) {
    if (!sheet || !rect)
        return;
    if (g_CapturingArrangement) {
        g_NativeSnapCapture.sheet = sheet;
        g_NativeSnapCapture.rect = *rect;
        g_NativeSnapCapture.rectValid = true;
    } else if (sheet == g_SnapSheet) {
        g_SnapRect = *rect;
        g_SnapRectValid = true;
    }
}

void RecordNativeOpacity(void* sheet, float opacity) {
    if (!sheet)
        return;
    if (g_CapturingArrangement) {
        g_NativeSnapCapture.sheet = sheet;
        g_NativeSnapCapture.opacity = opacity;
        g_NativeSnapCapture.opacityValid = true;
    } else if (sheet == g_SnapSheet) {
        g_SnapOpacity = opacity;
        g_SnapOpacityValid = true;
    }
}

HRESULT StartRectAnimation22000HookProc(void* sheet,
                                        const RECT* source,
                                        const RECT* target,
                                        float duration,
                                        InterpolationParameters parameters) {
    HRESULT result =
        g_StartRectAnimation22000(sheet, source, target, duration, parameters);
    if (SUCCEEDED(result))
        RecordNativeRect(sheet, source, duration);
    return result;
}

HRESULT StartRectAnimationExtendedHookProc(void* sheet,
                                           const RECT* source,
                                           const RECT* target,
                                           float duration,
                                           InterpolationParameters parameters,
                                           float extra) {
    HRESULT result = g_StartRectAnimationExtended(sheet, source, target,
                                                  duration, parameters, extra);
    if (SUCCEEDED(result))
        RecordNativeRect(sheet, source, duration);
    return result;
}

HRESULT UpdateRectInternalHookProc(void* sheet, const RECT* rect) {
    HRESULT result = g_UpdateRectInternal(sheet, rect);
    if (SUCCEEDED(result))
        RecordNativeRectUpdate(sheet, rect);
    return result;
}

HRESULT StartAlphaAnimationHookProc(void* sheet,
                                    float source,
                                    float target,
                                    float duration) {
    HRESULT result = g_StartAlphaAnimation(sheet, source, target, duration);
    if (SUCCEEDED(result))
        RecordNativeOpacity(sheet, source);
    return result;
}

HRESULT StopAnimationsHookProc(void* sheet) {
    HRESULT result = g_StopAnimationsOriginal(sheet);
    if (g_CapturingArrangement && g_NativeSnapCapture.sheet == sheet) {
        g_NativeSnapCapture.nativeAnimationActive = false;
        g_NativeSnapCapture.nativeAnimationStateValid = true;
    }
    if (sheet == g_SnapSheet)
        g_SnapNativeAnimationActive = false;
    return result;
}

HRESULT CreateContainer(void** container) {
    return UsesLegacyVisualApi() ? g_CreateVisual(container)
                                 : g_CreateContainerVisual(container);
}

HRESULT AddVisualChild(void* parent, void* child) {
    if (!UsesLegacyVisualApi())
        return g_AddChild(parent, child, true);
    return g_InsertRelative(VisualChildren(parent), child, nullptr, false,
                            g_Profile->childInsertRelativeFlag);
}

HRESULT InsertVisualRelative(void* parent,
                             void* child,
                             void* reference,
                             bool after) {
    if (!UsesLegacyVisualApi())
        return after ? g_InsertChildAfter(parent, child, reference)
                     : g_InsertChildBefore(parent, child, reference);
    return g_InsertRelative(VisualChildren(parent), child, reference, after,
                            g_Profile->rootInsertRelativeFlag);
}

HRESULT SetImageBitmapSource(void* image, void* bitmap) {
    if (UsesLegacyVisualApi()) {
        SetBitmapSourceResult setBitmapSource{};
        std::memcpy(&setBitmapSource, &g_SetBitmapSourceAddress,
                    sizeof(setBitmapSource));
        return setBitmapSource(image, bitmap);
    }
    SetBitmapSource setBitmapSource{};
    std::memcpy(&setBitmapSource, &g_SetBitmapSourceAddress,
                sizeof(setBitmapSource));
    setBitmapSource(image, bitmap);
    return S_OK;
}

HRESULT SetVisualSize(void* visual, int width, int height) {
    if (UsesLegacyVisualApi()) {
        SIZE size{width, height};
        return g_SetSizeResult(visual, &size);
    }
    g_SetSize(visual, width, height);
    return S_OK;
}

void SetAtlasHiddenMargins(void* image, unsigned int flags) {
    if (g_Profile->hasHiddenMarginsSetter) {
        g_SetHiddenMargins(image, flags);
        return;
    }
    if (ReadField<unsigned int>(image, g_Profile->offsets.atlasHiddenMargins) ==
        flags)
        return;
    WriteField(image, g_Profile->offsets.atlasHiddenMargins, flags);
    g_SetAtlasDirtyFlags(image, 1, 0x2000);
}
void ReleaseAtlasVisual(void* visual) {
    if (g_Profile->hasRemoveAllAtlasImages && g_RemoveAllAtlasImages)
        g_RemoveAllAtlasImages(visual);
    g_ReleaseObject(visual);
}

void ResetAtlasResources() {
    if (g_Atlas.fill) {
        g_RemoveSelfFromParent(g_Atlas.fill);
        ReleaseAtlasVisual(g_Atlas.fill);
    }
    Aero::center = nullptr;
    for (auto& p : Aero::rims)
        p = nullptr;
    for (auto& group : Aero::samples)
        for (auto& p : group)
            p = nullptr;
    for (auto& step : Aero::spread)
        step = 0;
    Aero::haveDrawn = false;
    for (auto& level : Aero::rimLevel)
        level = 0;
    for (auto& p : Aero::strips)
        p = nullptr;
    for (auto& p : Aero::corners)
        p = nullptr;
    for (auto& i : Aero::tintIndex)
        i = -1;
    Aero::previous = {};
    if (Aero::backing)
        g_ReleaseObject(Aero::backing);
    Aero::backing = nullptr;
    if (g_Atlas.visual) {
        g_RemoveSelfFromParent(g_Atlas.visual);
        ReleaseAtlasVisual(g_Atlas.visual);
    }
    g_Atlas = {};
}

AtlasMargins AtlasFrameInsets(const AtlasSizes& sizes) {
    return {sizes[0].cx, sizes[2].cx, sizes[1].cy, sizes[6].cy};
}

AtlasRecords BuildAtlasRecords(const AtlasSizes& sizes) {
    const int inf = g_AtlasNoOverride;
    const AtlasMargins frameInsets = AtlasFrameInsets(sizes);
    const int left = frameInsets.cxLeftWidth;
    const int right = frameInsets.cxRightWidth;
    const int top = frameInsets.cyTopHeight;
    const int bottom = frameInsets.cyBottomHeight;
    const int width = left;
    return {
        AtlasRecord{-left, inf, -top, inf, width, width},
        AtlasRecord{0, 0, -top, inf, inf, width},
        AtlasRecord{inf, -right, -top, inf, width, width},
        AtlasRecord{-left, inf, width - top, width - bottom, width, inf},
        AtlasRecord{inf, -right, width - top, width - bottom, width, inf},
        AtlasRecord{-left, inf, inf, -bottom, width, width},
        AtlasRecord{0, 0, inf, -bottom, inf, width},
        AtlasRecord{inf, -right, inf, -bottom, width, width},
        AtlasRecord{width - left, width - right, width - top, width - bottom,
                    inf, inf},
        AtlasRecord{-(sizes[9].cx + left), inf, -sizes[0].cy, -sizes[5].cy,
                    sizes[9].cx, inf},
        AtlasRecord{inf, -(sizes[10].cx + right), -top, -bottom, sizes[10].cx,
                    inf},
        AtlasRecord{-(sizes[9].cx + left), -(sizes[10].cx + right),
                    -(sizes[11].cy + top), inf, inf, sizes[11].cy},
        AtlasRecord{-(sizes[9].cx + sizes[5].cx), -(sizes[10].cx + sizes[7].cx),
                    inf, -(sizes[12].cy + bottom), inf, sizes[12].cy}};
}

unsigned int AtlasHiddenMargins(const AtlasRecord& record) {
    return (record[3] == g_AtlasNoOverride ? 8u : 0u) |
           (record[0] == g_AtlasNoOverride ? 1u : 0u) |
           (record[2] == g_AtlasNoOverride ? 4u : 0u) |
           (record[1] == g_AtlasNoOverride ? 2u : 0u);
}

void* SnapReferenceVisual(void* list, void* owner) {
    if (g_Profile->useRelatedReferenceVisual) {
        if (void* related =
                g_FindWindowDataByHwnd(list, WindowRelatedHwnd(owner))) {
            if (void* visual = WindowVisual(related))
                return visual;
        }
    }
    return WindowVisual(owner);
}

// Only change the UV crop while the preview moves. No per-frame decoding.
void FollowDesktop(RECT r, bool drawFrame) {
    if (!Aero::center || !Aero::backing || r.right <= r.left ||
        r.bottom <= r.top)
        return;
    using namespace Aero;
    int x = GetSystemMetrics(SM_XVIRTUALSCREEN),
        y = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int w = GetSystemMetrics(SM_CXVIRTUALSCREEN),
        h = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (w <= 0 || h <= 0 || phaseStep <= 0)
        return;
    SIZE viewport = SelectView(r, x, y, w, h);
    int width = viewport.cx, height = viewport.cy;
    auto u = [&](int v) {
        return (int(tw) - width) / 2 +
               std::clamp<LONG>(MulDiv(v - x, width, w), 0, width);
    };
    auto v = [&](int n) {
        return tile + (int(th) - height) / 2 +
               std::clamp<LONG>(MulDiv(n - y, height, h), 0, height);
    };
    RECT uv{u(r.left - reach), v(r.top - reach), u(r.right + reach),
            v(r.bottom + reach)};
    auto apply = [](void* image, RECT crop) {
        if (!image || IsRectEmpty(&crop))
            return false;
        void* source{};
        if (FAILED(Aero::slice(Aero::backing, &crop, nullptr, &source)) ||
            !source)
            return false;
        g_SetAtlasBitmapSource(image, source);
        g_ReleaseObject(source);
        return true;
    };
    // For quadratic ease-out, speed is proportional to the geometric
    // mean of total and remaining travel. Restore sharp strips at rest.
    const RECT& a = g_Animation.source;
    const RECT& b = g_Animation.target;
    const LONG start[]{a.left, a.top, a.right, a.bottom};
    const LONG end[]{b.left, b.top, b.right, b.bottom};
    const LONG pos[]{r.left, r.top, r.right, r.bottom};
    const LONG prev[]{lastDrawn.left, lastDrawn.top, lastDrawn.right,
                      lastDrawn.bottom};
    constexpr RECT edges[]{{0, side, side, side + 1},
                           {side, 0, side + 1, side},
                           {side + 1, side, tile, side + 1},
                           {side, side + 1, side + 1, tile}};
    if (drawFrame)
        for (int i = 0; i < 4; i++) {
            int level = 0;
            int step = 0;
            if (rimQuality && g_Animation.rectActive &&
                g_Animation.rectDuration > 0.001f) {
                double speed = 2 *
                               std::sqrt(std::abs((double(end[i]) - start[i]) *
                                                  (double(end[i]) - pos[i]))) /
                               g_Animation.rectDuration;
                level = int(
                    std::clamp((speed - 400.) / 500., 0., double(rimSteps)) +
                    .5);
                if (rimQuality == 2 && level && !IsRectEmpty(&a)) {
                    level += wing;
                } else if (haveDrawn && samples[i][taps - 2] && level >= 7) {
                    step = Exposure(prev[i], pos[i], rimSize);
                    if (step)
                        level += rimSteps;
                }
            }
            if (level != rimLevel[i]) {
                RECT crop = edges[i];
                crop.left += level * tile;
                crop.right += level * tile;
                void* source{};
                if (FAILED(slice(backing, &crop, nullptr, &source)) || !source)
                    continue;
                if (UsesSamples(level) != UsesSamples(rimLevel[i])) {
                    void* outerSource{};
                    if (step) {
                        RECT halo = edges[i];
                        halo.left += wing * tile;
                        halo.right += wing * tile;
                        if (FAILED(
                                slice(backing, &halo, nullptr, &outerSource)) ||
                            !outerSource) {
                            g_ReleaseObject(source);
                            continue;
                        }
                    }
                    for (auto sample : samples[i])
                        g_SetAtlasBitmapSource(sample, outerSource);
                    if (outerSource)
                        g_ReleaseObject(outerSource);
                }
                g_SetAtlasBitmapSource(rims[i], source);
                g_ReleaseObject(source);
                rimLevel[i] = level;
            }
            if (step && step != spread[i]) {
                // A centred shutter keeps the apparent edge on the animated
                // rectangle. Never accumulate pixels from a previous frame.
                for (int k = 0; k < taps - 1; k++) {
                    int offset = step * (k < 2 ? k - 2 : k - 1);
                    AtlasMargins m{};
                    if (i == 0)
                        m = {-rimSize + offset, g_AtlasNoOverride, 0, 0};
                    if (i == 1)
                        m = {0, 0, -rimSize + offset, g_AtlasNoOverride};
                    if (i == 2)
                        m = {g_AtlasNoOverride, -rimSize - offset, 0, 0};
                    if (i == 3)
                        m = {0, 0, g_AtlasNoOverride, -rimSize - offset};
                    g_SetAtlasInset(samples[i][k], &m);
                }
            }
            spread[i] = step;
        }
    if (drawFrame) {
        lastDrawn = r;
        haveDrawn = true;
    }
    if (IsRectEmpty(&uv) || EqualRect(&uv, &previous))
        return;
    // Use shared boundaries. The middle spans full width, while each
    // horizontal strip stops where the corresponding corner tile starts.
    LONG l = u(r.left), right = u(r.right), top = v(r.top),
         bottom = v(r.bottom);
    if (!apply(center, {uv.left, top, uv.right, bottom}))
        return;
    if (!apply(strips[0], {l, uv.top, right, std::max(top, uv.top + 1)}) ||
        !apply(strips[1],
               {l, std::min(bottom, uv.bottom - 1), right, uv.bottom}))
        return;
    for (int i = 0; i < 4; i++) {
        double sx = ((i & 1) ? right + uv.right : l + uv.left) * .5 - .5;
        double sy =
            ((i & 2) ? bottom + uv.bottom : top + uv.top) * .5 - .5 - tile;
        int idx = CornerIndex(sx, sy);
        if (idx == tintIndex[i])
            continue;
        if (!apply(corners[i], TileRect(idx, i)))
            return;
        tintIndex[i] = idx;
    }
    previous = uv;
}

bool UpdateAtlasGeometry(void* list, void* owner, void* sheet, double opacity) {
    if (!g_Atlas.visual || !sheet)
        return false;
    bool drawFrame = !list;
    if (!list)
        list = g_Atlas.list;
    if (!owner)
        owner = g_Atlas.owner;
    if (!list || !owner)
        return false;
    RECT rect = SheetRect(sheet);
    int width = std::max(0L, rect.right - rect.left);
    int height = std::max(0L, rect.bottom - rect.top);
    POINT offset{rect.left, rect.top};
    FollowDesktop(rect, drawFrame);
    g_SetVisualOffset(g_Atlas.visual, &offset);
    if (FAILED(SetVisualSize(g_Atlas.visual, width, height)))
        return false;
    if (g_Atlas.fill) {
        g_SetVisualOffset(g_Atlas.fill, &offset);
        if (FAILED(SetVisualSize(g_Atlas.fill, width, height)))
            return false;
        g_SetOpacity(g_Atlas.fill, opacity);
        bool leaving = g_Animation.sheet == sheet &&
                       g_Animation.alphaTarget == 0 && !g_SnapActive;
        double rim =
            leaving
                ? std::clamp(
                      opacity / std::max(1e-6, double(g_Animation.alphaSource)),
                      0., 1.)
                : 1.;
        g_SetOpacity(g_Atlas.visual, rim);
    } else
        g_SetOpacity(g_Atlas.visual, opacity);
    void* root = g_GetRootVisualForDesktop(list, WindowDesktopId(owner));
    void* reference = SnapReferenceVisual(list, owner);
    if (!root || !reference)
        return false;
    if (!g_Atlas.attached || g_Atlas.list != list || g_Atlas.owner != owner) {
        g_RemoveSelfFromParent(g_Atlas.visual);
        HRESULT result =
            InsertVisualRelative(root, g_Atlas.visual, reference, false);
        if (g_Atlas.fill) {
            g_RemoveSelfFromParent(g_Atlas.fill);
            if (SUCCEEDED(result)) {
                result = InsertVisualRelative(root, g_Atlas.fill,
                                              g_Atlas.visual, false);
                if (FAILED(result))
                    g_RemoveSelfFromParent(g_Atlas.visual);
            }
        }
        if (FAILED(result)) {
            LogFailure(g_AtlasFailureLogged,
                       L"Positioning the Windows 10 atlas visual failed",
                       result);
            return false;
        }
        g_Atlas.list = list;
        g_Atlas.owner = owner;
        g_Atlas.attached = true;
    }
    return true;
}

bool EnsureAtlas(void* list, void* owner, void* sheet, double opacity) {
    void* border =
        g_Atlas.sheet == sheet ? g_Atlas.border : FindSheetBorder(sheet);
    if (!border)
        return false;
    if (g_Atlas.visual && g_Atlas.sheet == sheet) {
        g_SetBorderContent(border, nullptr);
        g_EnableBorder(border, false);
        UpdateAtlasGeometry(list, owner, sheet, opacity);
        return true;
    }
    if (g_Atlas.visual)
        ResetAtlasResources();

    void* visual{};
    HRESULT result = g_CreateAtlasVisual(&visual);
    if (FAILED(result))
        return false;
    void* frame = g_WindowFramesStorage && *g_WindowFramesStorage
                      ? reinterpret_cast<void**>(*g_WindowFramesStorage)[0]
                      : nullptr;
    AtlasSizes sizes{};
    AtlasSources sources{};
    const double scale = DisplayScale();
    for (unsigned int i = 0; i < g_AtlasPartCount; ++i) {
        sources[i] = frame ? g_GetWindowFramePart(frame, i + 9) : nullptr;
        if (sources[i]) {
            SIZE raw = BitmapSize(sources[i]);
            sizes[i].cx =
                static_cast<LONG>(static_cast<double>(raw.cx) * scale);
            sizes[i].cy =
                static_cast<LONG>(static_cast<double>(raw.cy) * scale);
        }
    }
    void* centerImage{};
    AtlasSources custom{};
    void* parent{};
    const int edge = Aero::side;
    const int side = int(std::round(edge * std::clamp(scale, 1., 4.)));
    bool ready =
        SUCCEEDED(Aero::makeSource(Aero::atlas, nullptr, &parent)) && parent;
    constexpr int cols[]{0, 1, 2, 0, 2, 0, 1, 2, 1},
        rows[]{0, 0, 0, 1, 1, 2, 2, 2, 1};
    const LONG cuts[]{0, edge, edge + 1, edge * 2 + 1};
    for (int i = 0; ready && i < 9; i++) {
        int x = cols[i], y = rows[i];
        RECT crop{cuts[x], cuts[y], cuts[x + 1], cuts[y + 1]};
        ready = SUCCEEDED(Aero::slice(parent, &crop, nullptr, &custom[i])) &&
                custom[i];
    }
    void* fill{};
    if (ready)
        ready = SUCCEEDED(g_CreateAtlasVisual(&fill)) && fill;
    if (ready) {
        sources = custom;
        sizes = {};
        for (int i = 0; i < 9; i++)
            sizes[i] = {side, side};
    }
    auto records = BuildAtlasRecords(sizes);
    void* pieces[15]{};
    constexpr unsigned cornerParts[]{0, 2, 5, 7};
    const int reach = MulDiv(side, Aero::side - Aero::outer - 2, Aero::side);
    if (ready) {
        const int inf = g_AtlasNoOverride;
        records[8] = {-reach, -reach, 0, 0, inf, inf};
        records[9] = {0, 0, -reach, inf, inf, reach};
        records[10] = {0, 0, inf, -reach, inf, reach};
        // Leave the strips empty until the first desktop crop.
        sizes[9] = sizes[10] = {side, reach};
    }
    for (unsigned slot = 0; slot < (ready ? 15u : g_AtlasPartCount); ++slot) {
        unsigned i = ready && slot >= 11 ? cornerParts[slot - 11] : slot;
        void* image{};
        result = g_CreateAtlasImage(&image);
        if (FAILED(result))
            break;
        result = ready && slot >= 8 ? g_InsertAtlasImage(fill, image, slot - 8)
                                    : g_InsertAtlasImage(visual, image, i);
        if (SUCCEEDED(result)) {
            const auto& record = records[i];
            g_SetAtlasBitmapSource(image, (!ready || slot < 11) &&
                                                  sizes[i].cx > 0 &&
                                                  sizes[i].cy > 0
                                              ? sources[i]
                                              : nullptr);
            AtlasMargins margins{record[0], record[1], record[2], record[3]};
            g_SetAtlasInset(image, &margins);
            if (record[4] != g_AtlasNoOverride ||
                record[5] != g_AtlasNoOverride) {
                SIZE imageSize = sizes[i];
                if (record[4] != g_AtlasNoOverride)
                    imageSize.cx = record[4];
                if (record[5] != g_AtlasNoOverride)
                    imageSize.cy = record[5];
                g_SetAtlasSize(image, &imageSize);
            }
            SetAtlasHiddenMargins(image, AtlasHiddenMargins(record));
            if (ready)
                pieces[slot] = image;
            if (ready && i == 8)
                centerImage = image;
        }
        g_ReleaseObject(image);
        if (FAILED(result))
            break;
    }
    for (auto p : custom)
        if (p)
            g_ReleaseObject(p);
    if (parent && (!ready || FAILED(result))) {
        g_ReleaseObject(parent);
        parent = nullptr;
    }
    if (FAILED(result)) {
        if (fill)
            ReleaseAtlasVisual(fill);
        ReleaseAtlasVisual(visual);
        LogFailure(g_AtlasFailureLogged,
                   L"Windows 10 atlas visual creation failed", result);
        return false;
    }
    result = g_SetBorderContent(border, nullptr);
    if (SUCCEEDED(result))
        result = g_EnableBorder(border, false);
    if (FAILED(result)) {
        if (fill)
            ReleaseAtlasVisual(fill);
        ReleaseAtlasVisual(visual);
        if (parent)
            g_ReleaseObject(parent);
        LogFailure(g_BorderDisableFailureLogged,
                   L"Replacing the Win11 snap border failed", result);
        return false;
    }
    g_Atlas.fill = fill;
    g_Atlas.visual = visual;
    g_Atlas.sheet = sheet;
    g_Atlas.list = list;
    g_Atlas.owner = owner;
    g_Atlas.border = border;
    g_Atlas.frameInsets = AtlasFrameInsets(sizes);
    if (ready) {
        Aero::backing = parent;
        Aero::reach = reach;
        Aero::center = centerImage;
        constexpr int rimParts[]{3, 1, 4, 6};
        for (int i = 0; i < 4; i++)
            Aero::rims[i] = pieces[rimParts[i]];
        // Extra images share the same bitmap and visual. An unavailable
        // sample leaves that edge on the original single-strip path.
        Aero::rimSize = side;
        unsigned index = 8;
        Aero::rimQuality =
            InterlockedCompareExchange(&Aero::motionQuality, 0, 0);
        bool available = Aero::rimQuality == 2;
        for (int i = 0; i < 4 && available; i++) {
            const auto& rec = records[rimParts[i]];
            for (auto& sample : Aero::samples[i]) {
                void* image{};
                if (FAILED(g_CreateAtlasImage(&image)) || !image) {
                    available = false;
                    break;
                }
                SIZE dims{side, side};
                g_SetAtlasSize(image, &dims);
                AtlasMargins margins{rec[0], rec[1], rec[2], rec[3]};
                g_SetAtlasInset(image, &margins);
                SetAtlasHiddenMargins(image, AtlasHiddenMargins(rec));
                available =
                    SUCCEEDED(g_InsertAtlasImage(visual, image, index++));
                if (available)
                    sample = image;
                g_ReleaseObject(image);
                if (!available)
                    break;
            }
        }
        Aero::strips[0] = pieces[9];
        Aero::strips[1] = pieces[10];
        for (int i = 0; i < 4; i++)
            Aero::corners[i] = pieces[11 + i];
        const int inset = (side * (Aero::side - Aero::outer) + 8) / Aero::side;
        g_Atlas.frameInsets = {inset, inset, inset, inset};
    }
    g_Atlas.attached = false;
    g_AtlasFailureLogged = false;
    g_BorderDisableFailureLogged = false;
    return UpdateAtlasGeometry(list, owner, sheet, opacity);
}

void ReleaseObjectIfPresent(void*& object) {
    if (!object)
        return;
    g_ReleaseObject(object);
    object = nullptr;
}

void ReleaseFrames(RippleFrames& frames) {
    for (void*& frame : frames)
        ReleaseObjectIfPresent(frame);
}

bool AllFramesPresent(const RippleFrames& frames) {
    return std::all_of(frames.begin(), frames.end(),
                       [](void* frame) { return frame != nullptr; });
}

bool EnsureRippleResources() {
    if (g_Ripple.container && g_Ripple.image &&
        AllFramesPresent(g_Ripple.frames))
        return true;
    RippleFrames frames{};
    void* theme = g_GetTheme(0);
    HRESULT result = theme ? g_CreateBitmapsFromAtlasImageStrip(
                                 theme, g_RippleThemePart, g_RippleFrameCount,
                                 nullptr, frames.data())
                           : E_FAIL;
    if (FAILED(result) || !AllFramesPresent(frames)) {
        ReleaseFrames(frames);
        if (!g_Ripple.loggedUnavailable) {
            if (FAILED(result)) {
                Wh_Log(
                    L"Theme atlas part 59 couldn't be split into 12 ripple "
                    L"frames: 0x%08X",
                    static_cast<unsigned int>(result));
            } else {
                Wh_Log(
                    L"Theme atlas part 59 returned an incomplete 12-frame "
                    L"ripple strip");
            }
            g_Ripple.loggedUnavailable = true;
        }
        return false;
    }
    void* container{};
    void* image{};
    result = CreateContainer(&container);
    if (SUCCEEDED(result))
        result = g_CreateImage(&image);
    if (SUCCEEDED(result))
        result = AddVisualChild(container, image);
    if (FAILED(result)) {
        ReleaseObjectIfPresent(image);
        ReleaseObjectIfPresent(container);
        ReleaseFrames(frames);
        Wh_Log(L"Ripple visual creation failed: 0x%08X",
               static_cast<unsigned int>(result));
        return false;
    }
    g_Ripple.frames = frames;
    g_Ripple.container = container;
    g_Ripple.image = image;
    g_Ripple.loggedUnavailable = false;
    return true;
}

void SetRippleFrame(unsigned int frameIndex) {
    if (!g_Ripple.image || frameIndex >= g_RippleFrameCount ||
        g_Ripple.frameIndex == static_cast<int>(frameIndex))
        return;
    HRESULT result =
        SetImageBitmapSource(g_Ripple.image, g_Ripple.frames[frameIndex]);
    if (FAILED(result))
        return;
    g_Ripple.frameIndex = static_cast<int>(frameIndex);
}

bool StopRipple() {
    g_Ripple.active = false;
    g_Ripple.sheet = nullptr;
    if (g_Ripple.image && g_Ripple.frames[g_RippleFrameCount - 1])
        SetRippleFrame(g_RippleFrameCount - 1);
    if (g_Ripple.container) {
        HRESULT result = g_RemoveSelfFromParent(g_Ripple.container);
        if (FAILED(result)) {
            Wh_Log(L"Removing the ripple visual failed: 0x%08X",
                   static_cast<unsigned int>(result));
            return false;
        }
    }
    return true;
}

bool StartRipple(void* list, void* owner, void* sheet, POINT origin) {
    if (!StopRipple())
        return false;
    if (!EnsureRippleResources())
        return false;
    void* root = g_GetRootVisualForDesktop(list, WindowDesktopId(owner));
    void* reference = SnapReferenceVisual(list, owner);
    if (!root || !reference)
        return false;
    HRESULT result = g_RemoveSelfFromParent(g_Ripple.container);
    if (SUCCEEDED(result))
        result =
            InsertVisualRelative(root, g_Ripple.container, reference, true);
    if (FAILED(result)) {
        Wh_Log(L"Positioning the ripple visual failed: 0x%08X",
               static_cast<unsigned int>(result));
        return false;
    }
    SIZE logicalSize = BitmapSize(g_Ripple.frames[0]);
    unsigned int dpi = g_MonitorDpiFromPoint(origin);
    if (!dpi)
        dpi = USER_DEFAULT_SCREEN_DPI;
    int width = MulDiv(logicalSize.cx, dpi, USER_DEFAULT_SCREEN_DPI);
    int height = MulDiv(logicalSize.cy, dpi, USER_DEFAULT_SCREEN_DPI);
    if (width <= 0 || height <= 0 ||
        FAILED(SetVisualSize(g_Ripple.image, width, height))) {
        g_RemoveSelfFromParent(g_Ripple.container);
        return false;
    }
    g_SetInsetLeft(g_Ripple.image, origin.x - width / 2);
    g_SetInsetTop(g_Ripple.image, origin.y - height / 2);
    g_Ripple.frameIndex = -1;
    SetRippleFrame(0);
    g_Ripple.sheet = sheet;
    g_Ripple.startTime = AnimationTime();
    g_Ripple.active = true;
    return true;
}

void UpdateRipple(void* sheet) {
    if (!g_Ripple.active || g_Ripple.sheet != sheet)
        return;
    double elapsed = AnimationTime() - g_Ripple.startTime;
    double progress = std::clamp(elapsed / g_RippleDuration, 0.0, 1.0);
    unsigned int frameIndex =
        std::min(static_cast<unsigned int>(progress * g_RippleFrameCount),
                 g_RippleFrameCount - 1);
    SetRippleFrame(frameIndex);
    if (progress >= 1.0 || !SheetRectAnimationActive(sheet))
        StopRipple();
}

double AnimationProgress(double now, double startTime, float duration) {
    if (!(duration > 0.0f))
        return 1.0;
    return std::clamp((now - startTime) / static_cast<double>(duration), 0.0,
                      1.0);
}

LONG InterpolateWin10Value(LONG source, LONG target, float progress) {
    if (source == target)
        return target;
    float value = (1.0f - progress) * static_cast<float>(source) +
                  progress * static_cast<float>(target);
    LONG integer = static_cast<LONG>(value);
    return std::clamp(integer, std::min(source, target),
                      std::max(source, target));
}

void BeginRectState(void* sheet,
                    const RECT& source,
                    const RECT& target,
                    float duration) {
    g_Animation.sheet = sheet;
    g_Animation.source = source;
    g_Animation.target = target;
    g_Animation.displayed = source;
    g_Animation.rectStartTime = AnimationTime();
    g_Animation.rectDuration = duration;
    g_Animation.rectActive = true;
    g_Animation.holdRect = true;
}

void BeginAlphaState(void* sheet, float source, float target, float duration) {
    g_Animation.sheet = sheet;
    g_Animation.alphaSource = source;
    g_Animation.alphaTarget = target;
    g_Animation.alphaStartTime =
        target == 1.0f ? g_Animation.rectStartTime : AnimationTime();
    g_Animation.alphaDuration = duration;
    g_Animation.alphaActive = true;
}

float EffectiveDuration(bool animationEnabled, float duration) {
    return animationEnabled ? duration : g_DisabledAnimationDuration;
}

bool StartOpacityAnimation(void* sheet,
                           bool fadeIn,
                           float duration,
                           float sourceOverride = -1.0f) {
    float source =
        sourceOverride >= 0.0f
            ? sourceOverride
            : static_cast<float>(std::clamp(SheetOpacity(sheet), 0.0, 1.0));
    source = std::clamp(source, 0.0f, 1.0f);
    float target = fadeIn ? 1.0f : 0.0f;
    HRESULT result = g_StartAlphaAnimation(sheet, source, target, duration);
    if (FAILED(result)) {
        if (fadeIn)
            Wh_Log(L"Snap sheet fade-in failed: 0x%08X",
                   static_cast<unsigned int>(result));
        else
            Wh_Log(L"Snap sheet fade-out failed: 0x%08X",
                   static_cast<unsigned int>(result));
        return false;
    }
    RecordNativeOpacity(sheet, source);
    BeginAlphaState(sheet, source, target, duration);
    return true;
}

constexpr double SnapExpansion(double t) {
    return t * (2.0 - t);
}

double ApplyWin10Animation(void* sheet) {
    double opacity = std::clamp(SheetOpacity(sheet), 0.0, 1.0);
    if (g_Animation.sheet != sheet)
        return opacity;
    double now = AnimationTime();
    if (g_Animation.alphaActive) {
        double progress = AnimationProgress(now, g_Animation.alphaStartTime,
                                            g_Animation.alphaDuration);
        if (g_Animation.alphaTarget == 1.0f) {
            // Front-load the glass reveal while the fast rim is softened.
            double remaining = 1.0 - progress;
            double squared = remaining * remaining;
            progress = 1.0 - squared * squared;
        }
        opacity = std::clamp((1.0 - progress) * g_Animation.alphaSource +
                                 progress * g_Animation.alphaTarget,
                             0.0, 1.0);
        g_SetOpacity(sheet, opacity);
        g_SnapOpacity = opacity;
        g_SnapOpacityValid = true;
        if (progress >= 1.0)
            g_Animation.alphaActive = false;
    }
    if (g_Animation.rectActive) {
        double progress = AnimationProgress(now, g_Animation.rectStartTime,
                                            g_Animation.rectDuration);
        if (!SheetRectAnimationActive(sheet))
            progress = 1.0;
        float eased = static_cast<float>(SnapExpansion(progress));
        g_Animation.displayed = {
            InterpolateWin10Value(g_Animation.source.left,
                                  g_Animation.target.left, eased),
            InterpolateWin10Value(g_Animation.source.top,
                                  g_Animation.target.top, eased),
            InterpolateWin10Value(g_Animation.source.right,
                                  g_Animation.target.right, eased),
            InterpolateWin10Value(g_Animation.source.bottom,
                                  g_Animation.target.bottom, eased)};
        if (progress >= 1.0)
            g_Animation.rectActive = false;
    }
    if (g_Animation.holdRect) {
        HRESULT result = g_UpdateRectInternal(sheet, &g_Animation.displayed);
        if (SUCCEEDED(result)) {
            g_SnapRect = g_Animation.displayed;
            g_SnapRectValid = true;
        } else
            LogFailure(g_AnimationUpdateFailureLogged,
                       L"Applying the Windows 10 snap rectangle failed",
                       result);
    }
    return opacity;
}

HRESULT StartSheetRectAnimation(void* sheet,
                                const RECT* source,
                                const RECT* target,
                                float duration) {
    HRESULT result;
    if (g_Profile->rectAnimationAbi == RectAnimationAbi::Build22000) {
        result = g_StartRectAnimation22000(sheet, source, target, duration,
                                           g_Win10LinearInterpolation);
    } else {
        result = g_StartRectAnimationExtended(sheet, source, target, duration,
                                              g_Win10LinearInterpolation, 0.0f);
    }
    if (SUCCEEDED(result))
        RecordNativeRect(sheet, source, duration);
    return result;
}

void CommitNativeSnapCapture(void* list, void* owner, bool initial) {
    if (initial) {
        g_SnapRectValid = false;
        g_SnapOpacity = 0.0;
        g_SnapOpacityValid = false;
        g_SnapNativeAnimationActive = false;
        g_SnapAnimationEnabledValid = false;
    }

    void* sheet = g_NativeSnapCapture.sheet;
    if (!sheet && !initial && list == g_SnapList)
        sheet = g_SnapSheet;
    g_SnapList = list;
    g_SnapOwner = owner;
    g_SnapSheet = sheet;
    g_SnapActive = owner && sheet;
    if (!sheet || g_NativeSnapCapture.sheet != sheet)
        return;
    if (g_NativeSnapCapture.rectValid) {
        g_SnapRect = g_NativeSnapCapture.rect;
        g_SnapRectValid = true;
    }
    if (g_NativeSnapCapture.opacityValid) {
        g_SnapOpacity = g_NativeSnapCapture.opacity;
        g_SnapOpacityValid = true;
    }
    if (g_NativeSnapCapture.nativeAnimationStateValid) {
        g_SnapNativeAnimationActive = g_NativeSnapCapture.nativeAnimationActive;
    }
    if (g_NativeSnapCapture.animationEnabledValid) {
        g_SnapAnimationEnabled = g_NativeSnapCapture.animationEnabled;
        g_SnapAnimationEnabledValid = true;
    }
}

void AnimateSheet(void* list,
                  const SnapNotification* notification,
                  bool initial) {
    if (!notification || !g_DwmLock || g_Closing.load())
        return;
    DwmLockGuard lock(g_DwmLock);
    if (!g_SnapActive || g_SnapList != list)
        return;

    void* owner = g_SnapOwner;
    void* sheet = g_SnapSheet;
    if (!SnapReferenceVisual(list, owner)) {
        g_Animation = {};
        return;
    }
    bool animationEnabled = WindowAnimationEnabled();
    float rectDuration = EffectiveDuration(
        animationEnabled, initial ? g_RectDuration : g_LayoutMoveDuration);
    if (!animationEnabled)
        StopRipple();
    double opacity = std::clamp(SheetOpacity(sheet), 0.0, 1.0);
    // A native continuation can report the next rectangle before
    // this visual has finished drawing the previous transition.
    if (!initial && g_Animation.sheet == sheet && g_Animation.holdRect) {
        g_SnapRect = g_Animation.displayed;
        g_SnapRectValid = true;
    }
    bool atlasReady = EnsureAtlas(list, owner, sheet, opacity);

    if (initial)
        g_Animation = {};
    RECT target = notification->target;
    HRESULT result = g_AdjustTargetRect(sheet, &target);
    if (SUCCEEDED(result) && atlasReady) {
        target.left += g_Atlas.frameInsets.cxLeftWidth;
        target.right -= g_Atlas.frameInsets.cxRightWidth;
        target.top += g_Atlas.frameInsets.cyTopHeight;
        target.bottom -= g_Atlas.frameInsets.cyBottomHeight;
    }
    bool preserveRectState = !initial && g_Animation.sheet == sheet &&
                             EqualRect(&g_Animation.target, &target);
    RECT source{};
    float nativeDuration = rectDuration;
    if (SUCCEEDED(result)) {
        if (initial) {
            source = {notification->origin.x, notification->origin.y,
                      notification->origin.x, notification->origin.y};
        } else if (g_SnapRectValid) {
            source = g_SnapRect;
        } else {
            result = E_UNEXPECTED;
        }
        if (SUCCEEDED(result) && preserveRectState) {
            double elapsed = AnimationTime() - g_Animation.rectStartTime;
            nativeDuration = g_Animation.rectActive
                                 ? std::max(g_DisabledAnimationDuration,
                                            g_Animation.rectDuration -
                                                static_cast<float>(elapsed))
                                 : g_DisabledAnimationDuration;
        }
        if (SUCCEEDED(result))
            result = StartSheetRectAnimation(sheet, &source, &target,
                                             nativeDuration);
    }
    if (FAILED(result)) {
        Wh_Log(L"Snap sheet rectangle animation failed: 0x%08X",
               static_cast<unsigned int>(result));
        return;
    }
    if (!preserveRectState)
        BeginRectState(sheet, source, target, rectDuration);
    if (initial && StartOpacityAnimation(sheet, true, rectDuration, 0.0f) &&
        animationEnabled) {
        // Windows can hand us an already opaque preview on first show.
        if (atlasReady && g_Atlas.visual && g_Atlas.sheet == sheet)
            g_SetOpacity(g_Atlas.fill ? g_Atlas.fill : g_Atlas.visual, 0.0);
        StartRipple(list, owner, sheet, notification->origin);
    }
}

void AnimateSheetEnd(void* list, float sourceOpacity) {
    if (!g_DwmLock || g_Closing.load() || list != g_SnapList)
        return;
    DwmLockGuard lock(g_DwmLock);
    bool animationEnabled = WindowAnimationEnabled();
    if (!animationEnabled)
        StopRipple();
    void* sheet = g_SnapSheet;
    if (sheet) {
        if (g_Animation.sheet != sheet) {
            g_Animation = {};
            g_Animation.sheet = sheet;
            g_Animation.displayed = SheetRect(sheet);
            g_Animation.target = g_Animation.displayed;
            g_Animation.holdRect = true;
        }
        StartOpacityAnimation(
            sheet, false,
            EffectiveDuration(animationEnabled, g_FadeOutDuration),
            sourceOpacity);
    }
}

void ResetSnapSessionState() {
    ResetAtlasResources();
    StopRipple();
    g_Animation = {};
    g_SnapList = nullptr;
    g_SnapOwner = nullptr;
    g_SnapSheet = nullptr;
    g_SnapRectValid = false;
    g_SnapOpacityValid = false;
    g_SnapActive = false;
    g_SnapNativeAnimationActive = false;
    g_SnapAnimationEnabledValid = false;
}

void ResetSheetState(void* sheet) {
    if (g_Atlas.sheet == sheet)
        ResetAtlasResources();
    if (g_Ripple.sheet == sheet)
        StopRipple();
    if (g_Animation.sheet == sheet)
        g_Animation = {};
    if (g_SnapSheet == sheet) {
        g_SnapSheet = nullptr;
        g_SnapRectValid = false;
        g_SnapOpacityValid = false;
        g_SnapActive = false;
    }
}

HRESULT ArrangementHookProc(ArrangementHook original,
                            void* list,
                            const SnapNotification* notification,
                            bool initial) {
    g_NativeSnapCapture = {};
    void* owner = nullptr;
    bool wasCapturing = g_CapturingArrangement;
    g_CapturingArrangement = true;
    HRESULT result = original(list, notification);
    g_CapturingArrangement = wasCapturing;
    if (SUCCEEDED(result)) {
        if (notification)
            owner = g_FindWindowDataByHwnd(list, notification->hwnd);
        CommitNativeSnapCapture(list, owner, initial);
        AnimateSheet(list, notification, initial);
    }
    return result;
}

HRESULT StartHook(void* list, const SnapNotification* notification) {
    if (!g_Closing.load())
        Aero::RefreshDisplays();
    return ArrangementHookProc(g_StartOriginal, list, notification, true);
}

HRESULT ContinueHook(void* list, const SnapNotification* notification) {
    return ArrangementHookProc(g_ContinueOriginal, list, notification, false);
}

HRESULT EndHook(void* list) {
    bool wasActive = g_SnapActive && g_SnapList == list && g_SnapSheet;
    float sourceOpacity = 1.0f;
    if (wasActive && !g_Closing.load() && g_DwmLock) {
        DwmLockGuard lock(g_DwmLock);
        sourceOpacity =
            static_cast<float>(std::clamp(SheetOpacity(g_SnapSheet), 0.0, 1.0));
    }
    if (wasActive && g_Profile->fadeBeforeNativeEnd)
        AnimateSheetEnd(list, sourceOpacity);
    HRESULT result = g_EndOriginal(list);
    if (SUCCEEDED(result) && wasActive && !g_Profile->fadeBeforeNativeEnd)
        AnimateSheetEnd(list, sourceOpacity);
    if (SUCCEEDED(result) && g_SnapList == list)
        g_SnapActive = false;
    return result;
}

HRESULT TransitionDestroyedHookProc(void* transition) {
    HRESULT result = g_TransitionDestroyedOriginal(transition);
    if (!g_Closing.load() && g_DwmLock) {
        DwmLockGuard lock(g_DwmLock);
        ResetSnapSessionState();
    }
    return result;
}

void AcrylicSheetDestructorHookProc(void* sheet) {
    if (g_InNativeUpdateTransition)
        g_DestroyedSheetDuringUpdate = sheet;
    if (!g_Closing.load() && g_DwmLock &&
        (g_SnapSheet == sheet || g_Atlas.sheet == sheet ||
         g_Ripple.sheet == sheet)) {
        DwmLockGuard lock(g_DwmLock);
        ResetSheetState(sheet);
    }
    g_DestroySheetOriginal(sheet);
}

HRESULT UpdateTransitionHookProc(void* sheet) {
    g_DestroyedSheetDuringUpdate = nullptr;
    g_InNativeUpdateTransition = true;
    HRESULT result = g_UpdateTransitionOriginal(sheet);
    g_InNativeUpdateTransition = false;
    if (g_DestroyedSheetDuringUpdate == sheet)
        return result;
    if (!g_Closing.load() && g_DwmLock) {
        DwmLockGuard lock(g_DwmLock);
        bool sheetOwned =
            !g_Atlas.list || g_Atlas.sheet == sheet || g_SnapSheet == sheet;
        if (sheetOwned) {
            void* list = sheet == g_SnapSheet ? g_SnapList : g_Atlas.list;
            void* owner = sheet == g_SnapSheet ? g_SnapOwner : g_Atlas.owner;
            if (list && owner && !SnapReferenceVisual(list, owner)) {
                g_Animation = {};
            } else {
                double opacity = ApplyWin10Animation(sheet);
                if (g_Atlas.visual && g_Atlas.sheet == sheet)
                    EnsureAtlas(nullptr, nullptr, sheet, opacity);

                UpdateRipple(sheet);
            }
        } else
            ResetSheetState(sheet);
    }
    return result;
}

void ReleaseRippleResources() {
    if (!g_Ripple.container)
        return;
    if (!StopRipple()) {
        Wh_Log(
            L"Ripple visual is still attached; retaining all ripple resources "
            L"during unload");
        return;
    }
    if (g_Ripple.image)
        SetImageBitmapSource(g_Ripple.image, nullptr);
    ReleaseObjectIfPresent(g_Ripple.container);
    ReleaseObjectIfPresent(g_Ripple.image);
    ReleaseFrames(g_Ripple.frames);
    g_Ripple = {};
}

bool ProfileSymbolsResolved() {
    if (!Aero::makeSource || !Aero::slice)
        return false;
    if (g_Profile->rectAnimationAbi == RectAnimationAbi::Build22000
            ? !g_StartRectAnimation22000
            : !g_StartRectAnimationExtended) {
        return false;
    }
    if (g_Profile->legacyVisualApi) {
        if (!g_CreateVisual || !g_InsertRelative || !g_SetSizeResult ||
            !g_SetAtlasDirtyFlags) {
            return false;
        }
    } else if (!g_GetGlobalTime || !g_IsWindowAnimationEnabled ||
               !g_GetDisplayDpiScale || !g_CreateContainerVisual ||
               !g_AddChild || !g_InsertChildBefore || !g_InsertChildAfter ||
               !g_SetSize) {
        return false;
    }
    if (g_Profile->useRelatedReferenceVisual && !g_FindWindowDataByHwnd)
        return false;
    return !g_Profile->hasHiddenMarginsSetter || g_SetHiddenMargins;
}

// uDWM.dll
static const WindhawkUtils::SYMBOL_HOOK uDWMhooks[]{
    {{L"public: static long __cdecl CBitmapSource::Create(class CBitmapSource "
      L"const *,struct tagRECT const &,struct _MARGINS const *,class "
      L"CBitmapSource * *)"},
     &Aero::slice},
    {{L"public: static long __cdecl CBitmapSource::Create(struct IWICBitmap "
      L"*,struct _MARGINS const *,class CBitmapSource * *)"},
     &Aero::makeSource},
    {{L"private: long __cdecl CWindowList::OnWindowArrangementStart(struct "
      L"MILCMD_DWM_WINDOWARRANGEMENTNOTIFICATION const *)"},
     &g_StartOriginal,
     StartHook},
    {{L"private: long __cdecl CWindowList::OnWindowArrangementContinue(struct "
      L"MILCMD_DWM_WINDOWARRANGEMENTNOTIFICATION const *)"},
     &g_ContinueOriginal,
     ContinueHook},
    {{L"private: long __cdecl CWindowList::OnWindowArrangementEnd(void)"},
     &g_EndOriginal,
     EndHook},
    {{L"private: long __cdecl CAcrylicSheet::UpdateTransition(void)"},
     &g_UpdateTransitionOriginal,
     UpdateTransitionHookProc},
    {{L"private: virtual __cdecl CAcrylicSheet::~CAcrylicSheet(void)"},
     &g_DestroySheetOriginal,
     AcrylicSheetDestructorHookProc},
    // 226X1 doesn't have this
    {{L"public: long __cdecl "
      L"CWindowArrangementTransition::OnWindowDestroyed(void)"},
     &g_TransitionDestroyedOriginal,
     TransitionDestroyedHookProc,
     true},
    // 22000 has one less parameter
    {{L"public: long __cdecl CAcrylicSheet::StartRectAnimation(struct tagRECT "
      L"const *,struct tagRECT const *,float,struct "
      L"InterpolationParameters,float)"},
     &g_StartRectAnimationExtended,
     StartRectAnimationExtendedHookProc,
     true},
    {{L"public: long __cdecl CAcrylicSheet::StartRectAnimation(struct tagRECT "
      L"const *,struct tagRECT const *,float,struct InterpolationParameters)"},
     &g_StartRectAnimation22000,
     StartRectAnimation22000HookProc,
     true},
    {{L"private: long __cdecl CAcrylicSheet::UpdateRectInternal(struct tagRECT "
      L"const &)"},
     &g_UpdateRectInternal,
     UpdateRectInternalHookProc},
    {{L"public: long __cdecl CAcrylicSheet::StopAnimations(void)"},
     &g_StopAnimationsOriginal,
     StopAnimationsHookProc},
    {{L"public: long __cdecl CAcrylicSheet::AdjustTargetRect(struct tagRECT *)",
      L"public: virtual long __cdecl CAcrylicSheet::AdjustTargetRect(struct "
      L"tagRECT *)"},
     &g_AdjustTargetRect},
    {{L"public: long __cdecl "
      L"CAcrylicSheet::StartAlphaAnimation(float,float,float)"},
     &g_StartAlphaAnimation,
     StartAlphaAnimationHookProc},
    {{L"public: virtual void __cdecl CVisual::SetOpacity(double)"},
     &g_SetOpacity},
    {{L"public: static void * __cdecl CDesktopManager::GetTheme(enum "
      L"CDesktopManager::ThemeClassName)"},
     &g_GetTheme},
    {{L"public: static long __cdecl "
      L"CTopLevelWindow::CreateBitmapsFromAtlasImageStrip(void * "
      L"const,int,unsigned int,struct _MARGINS *,class CBitmapSource * *)"},
     &g_CreateBitmapsFromAtlasImageStrip},
    {{L"public: static long __cdecl CImage::Create(class CImage * *)"},
     &g_CreateImage},
    {{L"public: long __cdecl CVisual::RemoveSelfFromParent(void)"},
     &g_RemoveSelfFromParent},
    {{L"public: void __cdecl CVisual::SetInsetFromParentLeft(int)"},
     &g_SetInsetLeft},
    {{L"public: void __cdecl CVisual::SetInsetFromParentTop(int)"},
     &g_SetInsetTop},
    {{L"public: static long __cdecl CAtlasedRectsVisual::Create(class "
      L"CAtlasedRectsVisual * *)"},
     &g_CreateAtlasVisual},
    {{L"public: static long __cdecl CAtlasedImage::Create(class CAtlasedImage "
      L"* *)"},
     &g_CreateAtlasImage},
    {{L"public: long __cdecl "
      L"CAtlasedRectsVisual::InsertAtlasImageAtIndex(class CAtlasedImage "
      L"*,unsigned int)"},
     &g_InsertAtlasImage},
    // 22000 doesn't have this
    {{L"public: void __cdecl CAtlasedRectsVisual::RemoveAllAtlasImages(void)"},
     &g_RemoveAllAtlasImages,
     nullptr,
     true},
    {{L"public: void __cdecl CAtlasedImage::SetBitmapSource(class "
      L"CBitmapSource *)"},
     &g_SetAtlasBitmapSource},
    {{L"public: void __cdecl CAtlasedImage::SetInsetFromParent(struct _MARGINS "
      L"const &)"},
     &g_SetAtlasInset},
    {{L"public: void __cdecl CAtlasedImage::SetSize(struct tagSIZE const &)"},
     &g_SetAtlasSize},
    {{L"public: void __cdecl CVisual::SetOffset(struct tagPOINT const *)"},
     &g_SetVisualOffset},
    {{L"public: long __cdecl CWindowBorder::EnableBorder(bool)"},
     &g_EnableBorder},
    {{L"private: static class CBitmapSource * __cdecl "
      L"CTopLevelWindow::GetWindowFramePart(struct "
      L"CTopLevelWindow::WindowFrame *,unsigned int)"},
     &g_GetWindowFramePart},
    {{L"public: static unsigned int __cdecl "
      L"CDesktopManager::MonitorDpiFromPoint(struct tagPOINT)"},
     &g_MonitorDpiFromPoint},
    {{L"public: class CRenderDataVisual * __cdecl "
      L"CWindowList::GetRootVisualForDesktop(unsigned __int64)"},
     &g_GetRootVisualForDesktop},
    {{L"public: class CWindowData * __cdecl "
      L"CWindowList::FindWindowDataByHwnd(struct HWND__ *)"},
     &g_FindWindowDataByHwnd,
     nullptr},
    {{L"public: long __cdecl CWindowBorder::SetContent(class CVisual *)"},
     &g_SetBorderContent},
    {{L"public: unsigned long __cdecl CBaseObject::Release(void)"},
     &g_ReleaseObject},
    {{L"public: static class CDwmCS CDesktopManager::s_csDwmInstance"},
     &g_DwmLock},
    {{L"private: static class DynArray<struct CTopLevelWindow::WindowFrame "
      L"*,0> CTopLevelWindow::s_rgpwfWindowFrames"},
     &g_WindowFramesStorage},
    {{L"private: static class CDesktopManager * "
      L"CDesktopManager::s_pDesktopManagerInstance"},
     &g_DesktopManagerStorage},
    {{L"const CWindowBorder::`vftable'"}, &g_WindowBorderVtable},
    // 26XXX+ has this
    {{L"public: static bool __cdecl "
      L"CDesktopManager::IsWindowAnimationEnabled(void)"},
     &g_IsWindowAnimationEnabled,
     nullptr,
     true},
    {{L"public: static long __cdecl CVisual::Create(class CVisual * *)"},
     &g_CreateVisual,
     nullptr,
     true},
    {{L"public: long __cdecl VisualCollection::InsertRelative(class CVisual "
      L"*,class CVisual *,bool,bool)"},
     &g_InsertRelative,
     nullptr,
     true},
    {{L"public: long __cdecl CImage::SetBitmapSource(class CBitmapSource *)",
      L"public: void __cdecl CImage::SetBitmapSource(class CBitmapSource *)"},
     &g_SetBitmapSourceAddress},
    {{L"public: virtual long __cdecl CVisual::SetSize(struct tagSIZE const *)",
      L"public: virtual void __cdecl CVisual::SetSize(struct tagSIZE const *)"},
     &g_SetSizeResult,
     nullptr,
     true},
    // Only 26XXX+ has CContainerVisual::
    {{L"public: static long __cdecl CContainerVisual::Create(class "
      L"CContainerVisual * *)"},
     &g_CreateContainerVisual,
     nullptr,
     true},
    {{L"public: long __cdecl CContainerVisual::AddChild(class CVisual *,bool)"},
     &g_AddChild,
     nullptr,
     true},
    {{L"public: long __cdecl CContainerVisual::InsertChildBefore(class CVisual "
      L"*,class CVisual *)"},
     &g_InsertChildBefore,
     nullptr,
     true},
    {{L"public: long __cdecl CContainerVisual::InsertChildAfter(class CVisual "
      L"*,class CVisual *)"},
     &g_InsertChildAfter,
     nullptr,
     true},
    // 26XXX+ has it, differ from "public: virtual long __cdecl
    // CVisual::SetSize(struct tagSIZE const *)"
    {{L"public: void __cdecl CVisual::SetSize(int,int)"},
     &g_SetSize,
     nullptr,
     true},
    {{L"protected: void __cdecl CAtlasedImage::SetDirtyFlags(unsigned "
      L"long,unsigned long)"},
     &g_SetAtlasDirtyFlags,
     nullptr,
     true},
    // 26XXX+ has it
    {{L"public: void __cdecl CAtlasedImage::SetHiddenMargins(struct "
      L"TMILFlagsEnum<enum AtlasHiddenMargins::FlagsEnum>)"},
     &g_SetHiddenMargins,
     nullptr,
     true},
    // 26XXX+ has it
    {{L"public: long __cdecl CDesktopManager::GetDisplayDPIScale(struct "
      L"HMONITOR__ *,float *)"},
     &g_GetDisplayDpiScale,
     nullptr,
     true},
    // 26XXX+ has it
    {{L"public: static double __cdecl CDesktopManager::GetGlobalTime(void)"},
     &g_GetGlobalTime,
     nullptr,
     true},
};

// Returns true if at least two Dwminit warnings (Level=3) were logged in the
// Application event log within the last 60 seconds. DWM logs warnings here when
// it crashes and is restarted by the session manager, so repeated warnings are
// a strong signal that something in the desktop pipeline is unstable.
bool HasMultipleDwminitWarningsInLastMinute() {
    const WCHAR* queryPath = L"Application";
    const WCHAR* query =
        L"*[System[Provider[@Name='Dwminit'] and (Level=3) and "
        L"TimeCreated[timediff(@SystemTime) <= 60000]]]";

    EVT_HANDLE queryHandle = EvtQuery(nullptr,    // Local machine
                                      queryPath,  // Application log
                                      query, EvtQueryChannelPath);
    if (!queryHandle) {
        Wh_Log(L"EvtQuery failed with error: %u", GetLastError());
        return false;
    }

    EVT_HANDLE events[2] = {};
    DWORD returned = 0;
    constexpr DWORD kTimeout = 1000;
    BOOL ok =
        EvtNext(queryHandle, ARRAYSIZE(events), events, kTimeout, 0, &returned);
    if (!ok && GetLastError() != ERROR_NO_MORE_ITEMS) {
        Wh_Log(L"EvtNext failed with error: %u", GetLastError());
    }
    for (DWORD i = 0; i < returned; i++) {
        EvtClose(events[i]);
    }

    EvtClose(queryHandle);
    return ok && returned >= ARRAYSIZE(events);
}

BOOL SnapInit() {
    // Skip the event log query unless the previous init is recent.
    FILETIME nowFt;
    GetSystemTimeAsFileTime(&nowFt);
    ULONGLONG now =
        ((ULONGLONG)nowFt.dwHighDateTime << 32) | nowFt.dwLowDateTime;
    ULONGLONG lastInitTime = 0;
    Wh_GetBinaryValue(L"lastInitTime", &lastInitTime, sizeof(lastInitTime));
    Wh_SetBinaryValue(L"lastInitTime", &now, sizeof(now));

    constexpr ULONGLONG kOneMinute = 60 * 10000000ULL;
    if (now - lastInitTime <= kOneMinute &&
        HasMultipleDwminitWarningsInLastMinute()) {
        Wh_Log(L"Refusing to load: multiple recent Dwminit warnings");
        return FALSE;
    }

    OSVERSIONINFOW version{};
    version.dwOSVersionInfoSize = sizeof(version);
    auto rtlGetVersion = RtlGetVersionFunction(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion"));
    if (!rtlGetVersion || rtlGetVersion(&version) != 0) {
        Wh_Log(L"RtlGetVersion failed");
        return FALSE;
    }
    if (version.dwBuildNumber == 22000) {
        g_Profile = &g_Profile22000;
    } else if (version.dwBuildNumber == 22621 ||
               version.dwBuildNumber == 22631) {
        g_Profile = &g_Profile2262x;
    } else if (version.dwBuildNumber == 26100 ||
               version.dwBuildNumber == 26200 ||
               version.dwBuildNumber == 26300) {
        g_Profile = &g_Profile26100;
    } else {
        Wh_Log(L"Unsupported Windows build: %u", version.dwBuildNumber);
        return FALSE;
    }

    if (UsesLegacyVisualApi() &&
        (!QueryPerformanceFrequency(&g_PerformanceFrequency) ||
         g_PerformanceFrequency.QuadPart <= 0)) {
        Wh_Log(L"QueryPerformanceFrequency failed");
        return FALSE;
    }

    HMODULE uDWM = GetModuleHandleW(L"uDWM.dll");
    if (!uDWM)
        return FALSE;
    g_uDwmModule = uDWM;
    if (!WindhawkUtils::HookSymbols(uDWM, uDWMhooks, ARRAYSIZE(uDWMhooks))) {
        Wh_Log(L"Required uDWM symbols are unavailable for build %u",
               version.dwBuildNumber);
        return FALSE;
    }

    if (!ProfileSymbolsResolved()) {
        Wh_Log(L"Required uDWM symbols for build %u are missing",
               version.dwBuildNumber);
        return FALSE;
    }

    ConfigureStreaks(true);
    loadedSnapPeak = ReflectionPeak();
    if (!Aero::Load(loadedSnapPeak))
        return FALSE;
    Wh_Log(L"Init");
    return true;
}

void SnapBeforeUninit() {
    g_Closing.store(true);
}

void SnapUninit() {
    if (!g_DwmLock || !g_ReleaseObject)
        return;
    // Runs on Windhawk's unload thread. Safety depends on DWM holding this lock
    // while traversing and rendering visuals; that has not been verified here.
    DwmLockGuard lock(g_DwmLock);

    ResetAtlasResources();
    ReleaseRippleResources();
    Aero::FreePixels();
}

struct {
    std::atomic<int> hoverDelay, peak, fade, fadeOut;
    std::atomic<bool> nativeDesktop;
} g_settings;
using PreviewFn = HRESULT(WINAPI*)(BOOL, HWND, HWND, UINT, void*);
PreviewFn pDwmpActivateLivePreview{};
namespace Aero {
DWORD* ramp{};
}  // namespace Aero
// Desktop Peek. All windows and GDI objects below belong to one worker.
namespace Peek {
HANDLE changed{}, worker{};
std::atomic<bool> quitting{};
struct Sheet {
    RECT rect;
    double scale{1};
};
struct Scene {
    RECT bounds{};
    std::vector<Sheet> sheets;
    Aero::Options monitors{};
};
BOOL CALLBACK Collect(HWND w, LPARAM context) {
    auto& scene = *reinterpret_cast<Scene*>(context);
    if (!IsWindowVisible(w) || IsIconic(w) || w == GetShellWindow() ||
        (GetWindowLongPtrW(w, GWL_EXSTYLE) &
         (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)))
        return TRUE;
    wchar_t name[96]{};
    GetClassNameW(w, name, 96);
    for (auto cls :
         {L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
          L"Windows.UI.Core.CoreWindow", L"#32768", L"tooltips_class32"})
        if (!wcscmp(name, cls))
            return TRUE;
    DWORD flag{};
    for (auto attr : {DWMWA_CLOAKED, DWMWA_EXCLUDED_FROM_PEEK})
        if (SUCCEEDED(DwmGetWindowAttribute(w, attr, &flag, sizeof(flag))) &&
            flag)
            return TRUE;
    RECT r{}, clip{};
    if (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &r,
                                     sizeof(r))) ||
        !IntersectRect(&clip, &r, &scene.bounds))
        return TRUE;
    double scale = 1.;
    auto monitor = MonitorFromRect(&r, MONITOR_DEFAULTTONEAREST);
    for (int i = 0; i < scene.monitors.used; ++i)
        if (scene.monitors.displays[i].monitor == monitor)
            scale = scene.monitors.displays[i].dpi / 96.;
    if (r.right - r.left < 48 * scale || r.bottom - r.top < 48 * scale)
        return TRUE;
    scene.sheets.push_back({r, scale});
    return scene.sheets.size() < 128;
}
DWORD Over(DWORD front, DWORD back) {
    unsigned inv = 255 - (front >> 24);
    DWORD v = 0;
    for (int i = 0; i < 32; i += 8)
        v |= ((((back >> i) & 255) * inv + 127) / 255) << i;
    return front + v;
}
// Merge the horizontal spans of the rounded windows on each scanline.
// All reflections sample the same desktop coordinates, so a covered pixel
// is identical regardless of which window supplied it.
struct Span {
    int left, right;
};
void Paint(Scene& scene,
           DWORD* pixels,
           int width,
           int peak,
           const Aero::Options& monitors) {
    for (int m = 0; m < monitors.used; m++) {
        auto& d = monitors.displays[m];
        RECT a{};
        if (!IntersectRect(&a, &scene.bounds, &d.area))
            continue;
        int w = d.area.right - d.area.left, h = d.area.bottom - d.area.top;
        double inches = d.inches > 0 ? d.inches : Aero::Estimate(w, h, d.dpi);
        double scale = std::hypot(w, h) / std::hypot(1920., 1080.) *
                       std::sqrt(15.6 / inches);
        if (monitors.mode == Aero::Mode::Manual)
            scale = (w / 1920.) * (monitors.percent / 100.);
        else if (monitors.mode == Aero::Mode::Adaptive)
            scale = std::pow(std::max(h, 1) / 1440., std::log2(1.5));
        double step = 802. / (1920 * scale);
        if (peak && Aero::ramp) {
            std::array<Span, 128> spans;
            for (int y = a.top; y < a.bottom; ++y) {
                size_t n = 0;
                for (const auto& sheet : scene.sheets) {
                    const auto& r = sheet.rect;
                    if (y < r.top || y >= r.bottom)
                        continue;
                    double radius = Aero::radius * sheet.scale;
                    double dy = std::min(y - r.top, r.bottom - 1 - y) + .5;
                    int inset = 0;
                    if (dy < radius) {
                        double edge =
                            radius - std::sqrt(dy * (2 * radius - dy));
                        inset = int(std::ceil(edge - .5));
                    }
                    int left = std::max(a.left, r.left + inset),
                        right = std::min(a.right, r.right - inset);
                    if (left < right)
                        spans[n++] = {left, right};
                }
                if (!n)
                    continue;
                std::sort(spans.begin(), spans.begin() + n,
                          [](Span x, Span z) { return x.left < z.left; });
                auto row = pixels + (y - scene.bounds.top) * width;
                for (size_t i = 0; i < n;) {
                    int x = spans[i].left, end = spans[i++].right;
                    while (i < n && spans[i].left <= end) {
                        end = std::max(end, spans[i].right);
                        ++i;
                    }
                    double k =
                        568.77 + step * ((x - d.area.left - w * .5) -
                                         .7404 * (y - d.area.top - h * .5));
                    for (; x < end; ++x, k += step)
                        row[x - scene.bounds.left] = Aero::ramp[std::clamp(
                            int(k * 32 + .5), 64, 1136 * 32)];
                }
            }
        }
        // Cache the corner and its straight-edge samples at each window DPI.
        // Pixel() is constant along an edge beyond the corner radius.
        constexpr int stride = 5 * (Aero::outer + Aero::radius + 1) + 1;
        std::array<DWORD, stride * stride> rimPixels;
        double cachedScale = 0;
        // Rims remain in their original back-to-front order.
        for (auto it = scene.sheets.rbegin(); it != scene.sheets.rend(); ++it) {
            RECT r = it->rect, c{};
            const double scale = std::clamp(it->scale, 1., 5.);
            const int pad = int(std::ceil(Aero::outer * scale));
            const int corner = pad + int(std::ceil((Aero::radius + 1) * scale));
            const int edge = pad + int(std::ceil(2 * scale));
            InflateRect(&r, pad, pad);
            if (!IntersectRect(&c, &r, &a))
                continue;
            if (cachedScale != scale) {
                cachedScale = scale;
                for (int y = 0; y <= corner; ++y)
                    for (int x = 0; x <= corner; ++x)
                        rimPixels[y * stride + x] =
                            Aero::Pixel(Aero::outer + (x - pad + .5) / scale,
                                        Aero::outer + (y - pad + .5) / scale);
            }
            for (int y = c.top; y < c.bottom; ++y) {
                int dy = std::min(y - r.top, r.bottom - 1 - y);
                auto row = pixels + (y - scene.bounds.top) * width;
                for (int x = c.left; x < c.right; ++x) {
                    if (dy >= corner && x >= r.left + corner &&
                        x < r.right - corner) {
                        x = r.right - corner - 1;
                        continue;
                    }
                    int dx = std::min(x - r.left, r.right - 1 - x);
                    if (dx >= edge && dy >= edge &&
                        (dx >= corner || dy >= corner))
                        continue;
                    auto rim = rimPixels[std::min(dy, corner) * stride +
                                         std::min(dx, corner)];
                    auto& dst = row[x - scene.bounds.left];
                    if (rim)
                        dst = Over(rim, dst);
                }
            }
        }
    }
}
struct Surface {
    HDC dc{};
    HBITMAP bitmap{};
    HGDIOBJ old{};
    void Reset() {
        if (dc) {
            SelectObject(dc, old);
            DeleteObject(bitmap);
            DeleteDC(dc);
            dc = nullptr;
        }
    }
    bool SetAlpha(HWND win, BYTE opacity) {
        POINT src{};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, opacity, AC_SRC_ALPHA};
        // The bitmap is immutable. Only the global blend factor changes.
        RECT dirty{0, 0, 1, 1};
        UPDATELAYEREDWINDOWINFO update{
            sizeof(update), nullptr, nullptr, nullptr,   dc,
            &src,           0,       &blend,  ULW_ALPHA, &dirty};
        if (UpdateLayeredWindowIndirect(win, &update))
            return true;
        return UpdateLayeredWindow(win, nullptr, nullptr, nullptr, dc, &src, 0,
                                   &blend, ULW_ALPHA);
    }
    ~Surface() { Reset(); }
};
// GDI text can clear the alpha byte while leaving the final ClearType RGB.
// Valid premultiplied pixels with zero alpha have zero RGB. Keep those
// transparent and preserve all partial coverage on icons and shadows.
void RestoreLabelAlpha(DWORD* pixels, size_t count) {
    for (size_t i = 0; i < count; i++) {
        DWORD p = pixels[i];
        if (p && !(p >> 24))
            pixels[i] = p | 0xff000000u;
    }
}
// Blend the desktop view once per hover, without capturing other windows.
struct Crossfade {
    HWND paper{};
    POINT origin{};
    Surface background;
    HBITMAP image{};
    void Clear() {
        if (paper) {
            auto copy =
                (HBITMAP)SendMessageW(paper, STM_SETIMAGE, IMAGE_BITMAP, 0);
            if (copy && copy != image)
                DeleteObject(copy);
            DestroyWindow(paper);
            paper = nullptr;
        }
        if (image) {
            DeleteObject(image);
            image = nullptr;
        }
        background.Reset();
    }
    ~Crossfade() { Clear(); }
    void Update(BYTE opacity) {
        if (paper)
            SetLayeredWindowAttributes(paper, 0, opacity, LWA_ALPHA);
    }
    bool Present() {
        if (!paper)
            return true;
        if (!SetWindowPos(
                paper, HWND_TOPMOST, 0, 0, 0, 0,
                SWP_NOACTIVATE | SWP_NOSIZE | SWP_NOMOVE | SWP_SHOWWINDOW))
            return false;
        UpdateWindow(paper);
        DwmFlush();
        return true;
    }
    void Begin(POINT pos, SIZE size, HDC scratch, void* pixels) {
        origin = pos;
        BITMAPINFO info{};
        info.bmiHeader = {
            sizeof(BITMAPINFOHEADER), size.cx, -size.cy, 1, 32, BI_RGB};
        void* bits{};
        HDC dc = CreateCompatibleDC(nullptr);
        if (!dc)
            return;
        auto bmp =
            CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!bmp) {
            DeleteDC(dc);
            return;
        }
        background.dc = dc;
        background.bitmap = bmp;
        background.old = SelectObject(dc, bmp);
        memset(bits, 0, size_t(size.cx) * size.cy * 4);

        // PaintDesktop uses screen coordinates. The icon view instead paints
        // from its own client origin, already at the virtual desktop's top
        // left.
        int saved = SaveDC(dc);
        if (!saved || !SetViewportOrgEx(dc, -pos.x, -pos.y, nullptr) ||
            !PaintDesktop(dc) || !RestoreDC(dc, saved)) {
            background.Reset();
            return;
        }
        HWND view = FindWindowExW(GetShellWindow(), nullptr,
                                  L"SHELLDLL_DefView", nullptr);
        for (HWND host = nullptr; !view;) {
            host = FindWindowExW(nullptr, host, L"WorkerW", nullptr);
            if (!host)
                break;
            DWORD owner{};
            GetWindowThreadProcessId(host, &owner);
            if (owner == GetCurrentProcessId())
                view =
                    FindWindowExW(host, nullptr, L"SHELLDLL_DefView", nullptr);
        }
        HWND icons =
            view ? FindWindowExW(view, nullptr, L"SysListView32", nullptr)
                 : nullptr;
        if (!icons) {
            background.Reset();
            return;
        }
        if (IsWindowVisible(icons)) {
            RECT r{};
            POINT anchor{};
            if (!GetClientRect(icons, &r) || r.right != size.cx ||
                r.bottom != size.cy || !ClientToScreen(icons, &anchor) ||
                anchor.x != pos.x || anchor.y != pos.y ||
                !PrintWindow(icons, scratch, PW_CLIENTONLY)) {
                background.Reset();
                return;
            }
            GdiFlush();
            auto source = static_cast<DWORD*>(pixels);
            RestoreLabelAlpha(source, size_t(size.cx) * size.cy);
            BLENDFUNCTION iconBlend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
            if (!AlphaBlend(dc, 0, 0, size.cx, size.cy, scratch, 0, 0, size.cx,
                            size.cy, iconBlend)) {
                background.Reset();
                return;
            }
        }
        GdiFlush();
        SelectClipRgn(dc, nullptr);
    }
    void PrepareFallback() {
        // The GDI fallback has only one work-area window. On an extended
        // desktop let native Peek handle all displays if GPU setup failed.
        if (GetSystemMetrics(SM_CMONITORS) != 1 || origin.x || origin.y)
            return;
        RECT work{};
        if (!background.dc ||
            !SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0))
            return;
        HDC dc = background.dc;
        // Use an opaque bitmap confined to the work area. The static
        // control paints once and DWM owns the whole-window fade.
        int w = work.right - work.left, h = work.bottom - work.top;
        HDC screen = GetDC(nullptr);
        if (!screen) {
            background.Reset();
            return;
        }
        image = CreateCompatibleBitmap(screen, w, h);
        ReleaseDC(nullptr, screen);
        HDC target = CreateCompatibleDC(nullptr);
        if (!target || !image) {
            if (target)
                DeleteDC(target);
            Clear();
            return;
        }
        auto old = SelectObject(target, image);
        BOOL copied =
            BitBlt(target, 0, 0, w, h, dc, work.left, work.top, SRCCOPY);
        SelectObject(target, old);
        DeleteDC(target);
        if (!copied) {
            Clear();
            return;
        }
        paper = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_NOACTIVATE |
                WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW,
            L"STATIC", L"", WS_POPUP | SS_BITMAP | SS_CENTERIMAGE, work.left,
            work.top, w, h, nullptr, nullptr, nullptr, nullptr);
        BOOL yes = TRUE;
        if (!paper ||
            FAILED(DwmSetWindowAttribute(paper, DWMWA_EXCLUDED_FROM_PEEK, &yes,
                                         sizeof(yes))) ||
            !SetLayeredWindowAttributes(paper, 0, 0, LWA_ALPHA)) {
            Clear();
            return;
        }
        SendMessageW(paper, STM_SETIMAGE, IMAGE_BITMAP, LPARAM(image));
        if (!SendMessageW(paper, STM_GETIMAGE, IMAGE_BITMAP, 0))
            Clear();
    }
};
bool Build(int peak, Surface& surface, Crossfade& contents) {
    int w = GetSystemMetrics(SM_CXVIRTUALSCREEN),
        h = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (w < 1 || h < 1 || 1LL * w * h > 33554432)
        return false;
    POINT pos{GetSystemMetrics(SM_XVIRTUALSCREEN),
              GetSystemMetrics(SM_YVIRTUALSCREEN)};
    Scene scene{{pos.x, pos.y, pos.x + w, pos.y + h}, {}};
    scene.monitors = Aero::RefreshDisplays();
    scene.sheets.reserve(128);
    EnumWindows(Collect, LPARAM(&scene));
    if (scene.sheets.empty())
        return false;
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    void* bits{};
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc)
        return false;
    HBITMAP bmp =
        CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);

    if (bmp) {
        auto old = SelectObject(dc, bmp);
        if (!g_settings.nativeDesktop &&
            (g_settings.fade || g_settings.fadeOut)) {
            contents.Begin(pos, SIZE{w, h}, dc, bits);
            GdiFlush();
        }
        memset(bits, 0, size_t(w) * h * 4);
        Paint(scene, static_cast<DWORD*>(bits), w, peak, scene.monitors);
        surface.dc = dc;
        surface.bitmap = bmp;
        surface.old = old;
        return true;
    }
    DeleteDC(dc);
    return false;
}
HWND FallbackFrame(Surface& surface) {
    int w = GetSystemMetrics(SM_CXVIRTUALSCREEN),
        h = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    POINT pos{GetSystemMetrics(SM_XVIRTUALSCREEN),
              GetSystemMetrics(SM_YVIRTUALSCREEN)};
    HDC dc = surface.dc;
    HWND win =
        CreateWindowExW(WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_NOACTIVATE |
                            WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW,
                        L"STATIC", L"", WS_POPUP, pos.x, pos.y, w, h, nullptr,
                        nullptr, nullptr, nullptr);
    if (win) {
        BOOL yes = TRUE;
        POINT src{};
        SIZE size{w, h};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 0, AC_SRC_ALPHA};
        if (FAILED(DwmSetWindowAttribute(win, DWMWA_EXCLUDED_FROM_PEEK, &yes,
                                         sizeof(yes))) ||
            !UpdateLayeredWindow(win, nullptr, &pos, &size, dc, &src, 0, &blend,
                                 ULW_ALPHA)) {
            DestroyWindow(win);
            win = nullptr;
        }
    }
    return win;
}

bool InCorner(HWND tray, POINT pt) {
    RECT r{};
    return tray && GetWindowRect(tray, &r) && PtInRect(&r, pt) &&
           pt.x >= r.right - MulDiv(14, GetDpiForWindow(tray), 96);
}
// Only the Explorer taskbar thread receives this hook. Leave pointer
// movement, context menus, drags from elsewhere and other windows alone.
std::atomic<unsigned> clicks{};
bool pressed{};
std::atomic<bool> takeClicks{};
bool TaskbarCorner(const MOUSEHOOKSTRUCT& m) {
    HWND tray = GetAncestor(m.hwnd, GA_ROOT);
    wchar_t cls[64]{};
    return InCorner(tray, m.pt) && GetClassNameW(tray, cls, 64) &&
           (!wcscmp(cls, L"Shell_TrayWnd") ||
            !wcscmp(cls, L"Shell_SecondaryTrayWnd"));
}
LRESULT CALLBACK CornerMouse(int code, WPARAM msg, LPARAM data) {
    if (code == HC_ACTION && !quitting) {
        if (msg == WM_MOUSEMOVE || msg == WM_NCMOUSEMOVE) {
            if (TaskbarCorner(*reinterpret_cast<MOUSEHOOKSTRUCT*>(data)))
                SetEvent(changed);
        }
        if (msg == WM_LBUTTONUP && pressed) {
            pressed = false;
            return 1;
        }
        if (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK) {
            pressed = false;
            auto& m = *reinterpret_cast<MOUSEHOOKSTRUCT*>(data);
            if (takeClicks && TaskbarCorner(m)) {
                pressed = true;
                ++clicks;
                SetEvent(changed);
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr, code, msg, data);
}
bool OnButton(bool requireTaskbar) {
    POINT pt{};
    if (!GetCursorPos(&pt))
        return false;
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTONULL), &mi) ||
        pt.x < mi.rcMonitor.right - 128)
        return false;
    // Secondary taskbars may precede the primary in Z order.
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr), secondary = nullptr;
    for (;;) {
        if (InCorner(tray, pt)) {
            if (!requireTaskbar)
                return true;
            return GetAncestor(WindowFromPoint(pt), GA_ROOT) == tray;
        }
        secondary = FindWindowExW(nullptr, secondary, L"Shell_SecondaryTrayWnd",
                                  nullptr);
        if (!secondary)
            return false;
        tray = secondary;
    }
}
bool Interrupted() {
    return (GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON) |
            GetAsyncKeyState(VK_ESCAPE)) &
           0x8000;
}
double Ease(double t) {
    return .5 * (t + t * t * (3 - 2 * t));
}
struct Fade {
    double start{}, target{}, duration{};

    double At(double elapsed) const {
        if (elapsed >= duration)
            return target;
        return start +
               (target - start) * Ease(std::max(0., elapsed) / duration);
    }
};
struct Polynomial {
    double a, b, c;
};
Polynomial Coefficients(const Fade& f) {
    double d = f.duration * .001, v = f.target - f.start;
    if (d <= 0)
        return {};
    return {.5 * v / d, 1.5 * v / (d * d), -v / (d * d * d)};
}
// One animation for both surfaces. The worker only monitors pointer exit
// and the lifetime of the visual tree. No frame-by-frame bitmap uploads.
using Microsoft::WRL::ComPtr;
struct ComposedFade {
    ComPtr<ID3D11Device> gpu;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<IDCompositionDevice> device;
    ComPtr<IDCompositionEffectGroup> opacity;
    struct Panel {
        HWND window{}, strip{}, tray{};
        ComPtr<IDCompositionTarget> target, stripTarget;
        ComPtr<IDCompositionVisual> root, rimLayer;
    };
    Panel panels[16]{};
    int count{};
    bool Active() const { return count != 0; }
    void Clear() {
        while (count) {
            auto& p = panels[--count];
            if (p.strip)
                DestroyWindow(p.strip);
            if (p.window)
                DestroyWindow(p.window);
            p = Panel{};
        }
        opacity.Reset();
        if (device)
            device->Commit();
    }
    void ReleaseDevice() {
        device.Reset();
        context.Reset();
        gpu.Reset();
    }
    ~ComposedFade() { Clear(); }
    HRESULT Init() {
        if (device && SUCCEEDED(gpu->GetDeviceRemovedReason()))
            return S_OK;
        device.Reset();
        context.Reset();
        gpu.Reset();
        HRESULT hr =
            D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                              D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                              D3D11_SDK_VERSION, &gpu, nullptr, &context);
        if (FAILED(hr))
            return hr;
        ComPtr<IDXGIDevice> dx;
        if (FAILED(hr = gpu.As(&dx)))
            return hr;
        return DCompositionCreateDevice(dx.Get(), IID_PPV_ARGS(&device));
    }
    HRESULT Layer(Panel& p,
                  IDCompositionVisual* root,
                  Surface& src,
                  RECT work,
                  POINT origin,
                  bool opaque) {
        OffsetRect(&work, -origin.x, -origin.y);
        DIBSECTION dib{};
        if (IsRectEmpty(&work) ||
            GetObjectW(src.bitmap, sizeof(dib), &dib) != sizeof(dib) ||
            !dib.dsBm.bmBits || work.left < 0 || work.top < 0 ||
            work.right > dib.dsBm.bmWidth || work.bottom > dib.dsBm.bmHeight)
            return E_INVALIDARG;
        UINT w = work.right - work.left, h = work.bottom - work.top,
             pitch = dib.dsBm.bmWidthBytes;
        auto pixels = (BYTE*)dib.dsBm.bmBits + work.top * pitch + work.left * 4;
        if (opaque)
            for (UINT y = 0; y < h; y++) {
                auto row = reinterpret_cast<DWORD*>(pixels + y * pitch);
                for (UINT x = 0; x < w; x++)
                    row[x] |= 0xff000000;
            }
        ComPtr<IDCompositionSurface> surface;
        HRESULT hr =
            device->CreateSurface(w, h, DXGI_FORMAT_B8G8R8A8_UNORM,
                                  DXGI_ALPHA_MODE_PREMULTIPLIED, &surface);
        if (FAILED(hr))
            return hr;
        POINT offset{};
        ComPtr<IDXGISurface> dx;
        if (FAILED(hr =
                       surface->BeginDraw(nullptr, IID_PPV_ARGS(&dx), &offset)))
            return hr;
        ComPtr<ID3D11Texture2D> texture;
        hr = dx.As(&texture);
        if (SUCCEEDED(hr)) {
            UINT x = offset.x, y = offset.y;
            D3D11_BOX box{x, y, 0, x + w, y + h, 1};
            context->UpdateSubresource(texture.Get(), 0, &box, pixels, pitch,
                                       0);
        }
        dx.Reset();
        texture.Reset();
        HRESULT end = surface->EndDraw();
        if (FAILED(hr))
            return hr;
        if (FAILED(end))
            return end;
        ComPtr<IDCompositionVisual> layer;
        if (FAILED(hr = device->CreateVisual(&layer)) ||
            FAILED(hr = layer->SetContent(surface.Get())) ||
            FAILED(hr = layer->SetEffect(opacity.Get())))
            return hr;
        // With a null reference, FALSE puts the new visual in front.
        if (!opaque)
            p.rimLayer = layer;
        return root->AddVisual(layer.Get(), FALSE, nullptr);
    }
    HRESULT AddPanel(Surface& paper,
                     Surface& rim,
                     POINT origin,
                     RECT work,
                     HWND tray,
                     RECT bar) {
        if (count >= int(ARRAYSIZE(panels)) || IsRectEmpty(&work))
            return E_INVALIDARG;
        HRESULT hr;
        auto& panel = panels[count++];
        panel.tray = tray;
        auto& window = panel.window;
        auto& target = panel.target;
        auto& root = panel.root;
        window = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_NOREDIRECTIONBITMAP |
                WS_EX_NOACTIVATE | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW,
            L"STATIC", L"", WS_POPUP, work.left, work.top,
            work.right - work.left, work.bottom - work.top, nullptr, nullptr,
            nullptr, nullptr);
        if (!window || !SetLayeredWindowAttributes(window, 0, 255, LWA_ALPHA))
            return E_FAIL;
        if (FAILED(hr = device->CreateTargetForHwnd(window, TRUE, &target)) ||
            FAILED(hr = device->CreateVisual(&root)) ||
            FAILED(hr = Layer(panel, root.Get(), paper, work, origin, true)) ||
            FAILED(hr = Layer(panel, root.Get(), rim, work, origin, false)) ||
            FAILED(hr = target->SetRoot(root.Get())))
            return hr;
        if (tray && !IsRectEmpty(&bar)) {
            auto& strip = panel.strip;
            auto& stripTarget = panel.stripTarget;
            // Put only the strip underneath the real translucent taskbar.
            strip = CreateWindowExW(WS_EX_LAYERED | WS_EX_NOREDIRECTIONBITMAP |
                                        WS_EX_NOACTIVATE | WS_EX_TRANSPARENT |
                                        WS_EX_TOOLWINDOW,
                                    L"STATIC", L"", WS_POPUP, bar.left, bar.top,
                                    bar.right - bar.left, bar.bottom - bar.top,
                                    nullptr, nullptr, nullptr, nullptr);
            ComPtr<IDCompositionVisual> base;
            if (!strip ||
                !SetLayeredWindowAttributes(strip, 0, 255, LWA_ALPHA) ||
                FAILED(
                    device->CreateTargetForHwnd(strip, TRUE, &stripTarget)) ||
                FAILED(device->CreateVisual(&base)) ||
                FAILED(Layer(panel, base.Get(), paper, bar, origin, true)) ||
                FAILED(stripTarget->SetRoot(base.Get())))
                return E_FAIL;
        }
        return S_OK;
    }
    HRESULT BeginPanels() {
        HRESULT hr = Init();
        if (FAILED(hr) || FAILED(hr = device->CreateEffectGroup(&opacity)))
            return hr;
        GdiFlush();
        return opacity->SetOpacity(0.f);
    }
    HRESULT Prepare(Surface& paper, Surface& rim, POINT origin) {
        HRESULT hr = BeginPanels();
        if (FAILED(hr))
            return hr;
        struct Layout {
            ComposedFade* self;
            Surface& paper;
            Surface& rim;
            POINT origin;
        };
        Layout layout{this, paper, rim, origin};
        auto add = [](HMONITOR monitor, HDC, LPRECT, LPARAM arg) -> BOOL {
            auto& l = *reinterpret_cast<Layout*>(arg);
            MONITORINFO info{sizeof(info)};
            if (!GetMonitorInfoW(monitor, &info))
                return FALSE;
            HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr),
                 secondary = nullptr;
            RECT bar{};
            for (;;) {
                RECT bounds{};
                if (tray && IsWindowVisible(tray) &&
                    GetWindowRect(tray, &bounds) &&
                    MonitorFromWindow(tray, MONITOR_DEFAULTTONULL) == monitor &&
                    IntersectRect(&bar, &bounds, &info.rcMonitor))
                    break;
                secondary = FindWindowExW(nullptr, secondary,
                                          L"Shell_SecondaryTrayWnd", nullptr);
                tray = secondary;
                if (!tray)
                    break;
            }
            return SUCCEEDED(l.self->AddPanel(l.paper, l.rim, l.origin,
                                              info.rcWork, tray, bar));
        };
        if (!EnumDisplayMonitors(nullptr, nullptr, add, LPARAM(&layout)) ||
            count != GetSystemMetrics(SM_CMONITORS) || !count)
            return E_FAIL;
        return device->Commit();
    }
    void RevealDesktop(const Fade& fade) {
        // Commit the opaque desktop and independently fading glass together.
        // The visual retains its effect until the root is released.
        ComPtr<IDCompositionEffectGroup> glass;
        opacity->SetOpacity(1.f);
        if (fade.duration > 0 && SUCCEEDED(device->CreateEffectGroup(&glass))) {
            int i = 0;
            for (; i < count; i++)
                if (FAILED(panels[i].rimLayer->SetEffect(glass.Get())))
                    break;
            if (i == count && SUCCEEDED(Play(fade, glass.Get())))
                return;
        }
        for (int i = 0; i < count; i++)
            panels[i].root->RemoveVisual(panels[i].rimLayer.Get());
        device->Commit();
    }
    HRESULT Show(const Fade& f) {
        UINT opts = SWP_NOACTIVATE | SWP_NOSIZE | SWP_NOMOVE | SWP_SHOWWINDOW |
                    SWP_NOOWNERZORDER;
        for (int i = 0; i < count; i++) {
            auto& p = panels[i];
            if (p.strip && !SetWindowPos(p.strip, p.tray, 0, 0, 0, 0, opts))
                return E_FAIL;
            if (!SetWindowPos(p.window, HWND_TOPMOST, 0, 0, 0, 0, opts))
                return E_FAIL;
        }
        return Play(f);
    }
    HRESULT Play(const Fade& f, IDCompositionEffectGroup* effect = nullptr) {
        if (!effect)
            effect = opacity.Get();
        HRESULT hr;
        if (f.duration <= 0) {
            if (FAILED(hr = effect->SetOpacity(float(f.target))))
                return hr;
        } else {
            ComPtr<IDCompositionAnimation> anim;
            double seconds = f.duration * .001;
            auto c = Coefficients(f);
            if (FAILED(hr = device->CreateAnimation(&anim)) ||
                FAILED(hr = anim->AddCubic(0, float(f.start), float(c.a),
                                           float(c.b), float(c.c))) ||
                FAILED(hr = anim->End(seconds, float(f.target))) ||
                FAILED(hr = effect->SetOpacity(anim.Get())))
                return hr;
        }

        return device->Commit();
    }
};
}  // namespace Peek

namespace Peek {
DWORD WINAPI Run(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IShellDispatch4* shell{};
    HHOOK mouse{};
    ULONGLONG retry{}, handoff{}, releaseAt{};
    if (SUCCEEDED(com))
        CoCreateInstance(CLSID_Shell, nullptr, CLSCTX_INPROC_SERVER,
                         IID_PPV_ARGS(&shell));
    takeClicks = shell != nullptr;
    int loaded = -1;
    HWND overlay{};
    bool showing = false;
    Surface surface;
    Crossfade contents;
    ComposedFade anim;
    LARGE_INTEGER freq{}, last{};
    QueryPerformanceFrequency(&freq);
    double alpha = 0;
    Fade fade{};
    bool entering = false, peeking = false;
    ULONGLONG entered{};
    bool blocked = false;
    while (!quitting) {
        if (!mouse && GetTickCount64() >= retry) {
            DWORD owner{};
            HWND desktop = GetShellWindow();
            if (desktop && GetWindowThreadProcessId(desktop, &owner) &&
                owner != GetCurrentProcessId())
                break;
            DWORD thread = GetWindowThreadProcessId(
                FindWindowW(L"Shell_TrayWnd", nullptr), &owner);
            if (desktop && thread && owner == GetCurrentProcessId())
                mouse =
                    SetWindowsHookExW(WH_MOUSE, CornerMouse, nullptr, thread);
            retry = GetTickCount64() + 2000;
        }
        const bool fading =
            handoff ? overlay != nullptr : showing && (!entering || alpha < 1);
        // Occluded Explorer threads can receive coarse timer wakeups. Pace
        // only active transitions from the compositor and sleep when settled.
        if (fading && !anim.Active() && FAILED(DwmFlush()))
            Sleep(4);
        // Release the cached device after a burst of hovers. With a working
        // hook the idle worker otherwise sleeps until entry or shutdown.
        DWORD timeout = mouse ? INFINITE : 2000;
        if (fading)
            timeout = anim.Active() ? 4 : 0;
        else if (showing || entered || blocked || handoff)
            timeout = 16;
        else if (anim.gpu) {
            auto now = GetTickCount64();
            if (!releaseAt)
                releaseAt = now + 10000;
            if (now >= releaseAt) {
                anim.ReleaseDevice();
                releaseAt = 0;
            } else
                timeout = std::min<DWORD>(timeout, DWORD(releaseAt - now));
        }
        DWORD wait =
            MsgWaitForMultipleObjects(1, &changed, FALSE, timeout, QS_ALLINPUT);
        if (wait == WAIT_OBJECT_0 + 1) {
            MSG msg{};
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
                DispatchMessageW(&msg);
            continue;
        }
        if (quitting || wait == WAIT_FAILED)
            break;
        bool inside = OnButton(!showing);
        auto pending = clicks.exchange(0);
        if (pending && shell) {
            if (peeking) {
                pDwmpActivateLivePreview(false, nullptr, nullptr, 3, nullptr);
                peeking = false;
            }
            // Keep the desktop fully visible while only the outlines fade.
            // A second click cancels this handoff immediately.
            if (showing && !handoff && pending == 1) {
                LARGE_INTEGER now{};
                QueryPerformanceCounter(&now);
                if (anim.Active())
                    alpha = fade.At(1000. * (now.QuadPart - last.QuadPart) /
                                    freq.QuadPart);
                fade = {alpha, 0.,
                        g_settings.fadeOut.load() * std::sqrt(alpha)};
                last = now;
                if (anim.Active())
                    anim.RevealDesktop(fade);
                contents.Update(255);
                handoff =
                    GetTickCount64() +
                    std::max(240,
                             static_cast<int>(std::ceil(fade.duration)) + 16);
            } else if (showing)
                handoff = 1;
            while (pending--)
                if (FAILED(shell->ToggleDesktop()))
                    handoff = 1;
            entered = 0;
            blocked = inside;
        }
        if (handoff) {
            if (!inside)
                blocked = false;
            if (GetTickCount64() < handoff) {
                if (overlay) {
                    LARGE_INTEGER now{};
                    QueryPerformanceCounter(&now);
                    alpha = fade.At(1000. * (now.QuadPart - last.QuadPart) /
                                    freq.QuadPart);
                    if (alpha > 0)
                        surface.SetAlpha(overlay, BYTE(255 * alpha + .5));
                    else {
                        DestroyWindow(overlay);
                        overlay = nullptr;
                        surface.Reset();
                    }
                }
                continue;
            }
            handoff = 0;
            showing = false;
            alpha = 0;
            anim.Clear();
            contents.Clear();
            if (overlay)
                DestroyWindow(overlay);
            overlay = nullptr;
            surface.Reset();
            continue;
        }
        if (!inside) {
            entered = 0;
            blocked = false;
        } else if (Interrupted() &&
                   !(mouse && shell && (GetAsyncKeyState(VK_LBUTTON) & 0x8000)))
            blocked = true;
        if (showing) {
            if (entering && (!inside || blocked)) {
                if (peeking) {
                    pDwmpActivateLivePreview(false, nullptr, nullptr, 3,
                                             nullptr);
                    peeking = false;
                }
                if (anim.Active()) {
                    LARGE_INTEGER now{};
                    QueryPerformanceCounter(&now);
                    alpha = fade.At(1000. * (now.QuadPart - last.QuadPart) /
                                    freq.QuadPart);
                }
                if (Interrupted()) {
                    contents.Clear();
                    alpha = 0;
                }

                entering = false;
                // Reverse from the last displayed opacity even on early exit.
                fade = {alpha, 0.,
                        g_settings.fadeOut.load() * std::sqrt(alpha)};
                if (anim.Active() && FAILED(anim.Play(fade)))
                    fade.duration = 0;
                QueryPerformanceCounter(&last);
                continue;
            }
            if (entering && alpha >= 1)
                continue;
            LARGE_INTEGER now{};
            QueryPerformanceCounter(&now);
            double ms = 1000. * (now.QuadPart - last.QuadPart) / freq.QuadPart;

            alpha = fade.At(ms);
            if (!entering && alpha <= 0) {
                showing = false;
                anim.Clear();
                contents.Clear();
                if (overlay)
                    DestroyWindow(overlay);
                overlay = nullptr;
                surface.Reset();

            } else {
                if (anim.Active())
                    continue;
                BYTE opacity = BYTE(255 * alpha + .5);
                contents.Update(opacity);
                surface.SetAlpha(overlay, opacity);
                // Leave apps fully composed behind the desktop on both fades.

                continue;
            }
        }
        if (!inside || blocked)
            continue;
        if (!entered)
            entered = GetTickCount64();
        if (GetTickCount64() - entered < DWORD(g_settings.hoverDelay))
            continue;
        blocked = true;
        int peak = g_settings.peak;
        if (peak && peak != loaded) {
            if (Aero::ramp)
                HeapFree(GetProcessHeap(), 0, Aero::ramp);
            Aero::ramp = Aero::MakeBands(peak);
            loaded = Aero::ramp ? peak : -1;
        }
        if (quitting || !OnButton(true) || Interrupted())
            continue;
        DWORD shellOwner{};
        if (!GetWindowThreadProcessId(GetShellWindow(), &shellOwner) ||
            shellOwner != GetCurrentProcessId())
            continue;
        releaseAt = 0;
        if (!Build(peak, surface, contents)) {
            contents.Clear();
            continue;
        }
        fade = {0., 1., double(g_settings.fade.load())};
        HRESULT result =
            contents.background.dc
                ? anim.Prepare(contents.background, surface, contents.origin)
                : E_NOTIMPL;
        if (SUCCEEDED(result) && !quitting && OnButton(true) && !Interrupted())
            result = anim.Show(fade);
        else if (SUCCEEDED(result))
            result = E_ABORT;
        if (FAILED(result)) {
            anim.Clear();
            if (result == E_ABORT) {
                contents.Clear();
                surface.Reset();
                continue;
            }
        }
        if (anim.Active()) {
            // The GPU owns both layers now. Discard the CPU copies immediately.
            surface.Reset();
            contents.Clear();
        } else {
            contents.PrepareFallback();
            HWND sheet = FallbackFrame(surface);
            if (!sheet) {
                contents.Clear();
                surface.Reset();
                continue;
            }
            // Map a transparent sheet before switching the desktop. All
            // subsequent frames reuse the same premultiplied bitmap, including
            // interrupted exits.
            if (quitting || !OnButton(true) || Interrupted() ||
                !contents.Present() || !OnButton(true) || Interrupted() ||
                !SetWindowPos(sheet, HWND_TOPMOST, 0, 0, 0, 0,
                              SWP_NOACTIVATE | SWP_NOSIZE | SWP_NOMOVE |
                                  SWP_SHOWWINDOW) ||
                (!contents.paper && FAILED(pDwmpActivateLivePreview(
                                        true, nullptr, nullptr, 3, nullptr)))) {
                contents.Clear();
                DestroyWindow(sheet);
                surface.Reset();
                continue;
            }
            if (contents.paper) {
                // A no-activate show may leave the first layer behind the
                // foreground window. Anchor it to the visible topmost rim.
                SetWindowPos(contents.paper, sheet, 0, 0, 0, 0,
                             SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_NOSIZE |
                                 SWP_NOMOVE);
            }
            overlay = sheet;
        }
        // A failed start stays blocked until the pointer leaves. A successful
        // start must accept a continued hover on the next worker tick.
        blocked = false;
        showing = true;
        entering = true;
        peeking = !anim.Active() && !contents.paper;
        QueryPerformanceCounter(&last);
    }
    takeClicks = false;
    if (mouse)
        UnhookWindowsHookEx(mouse);
    if (shell)
        shell->Release();
    anim.Clear();
    if (showing) {
        contents.Clear();
        if (overlay)
            DestroyWindow(overlay);
        if (peeking)
            pDwmpActivateLivePreview(false, nullptr, nullptr, 3, nullptr);
    }
    anim.ReleaseDevice();
    if (Aero::ramp)
        HeapFree(GetProcessHeap(), 0, Aero::ramp);
    Aero::ramp = nullptr;
    if (SUCCEEDED(com))
        CoUninitialize();
    return 0;
}
}  // namespace Peek
BOOL StartPeekWorker() {
    Peek::quitting = false;
    Peek::changed = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!Peek::changed)
        return FALSE;
    Peek::worker = CreateThread(nullptr, 0, Peek::Run, nullptr, 0, nullptr);
    if (!Peek::worker) {
        CloseHandle(Peek::changed);
        Peek::changed = nullptr;
        return FALSE;
    }

    return TRUE;
}
void StopPeekWorker() {
    Peek::quitting = true;
    SetEvent(Peek::changed);
    WaitForSingleObject(Peek::worker, INFINITE);
    CloseHandle(Peek::worker);
    CloseHandle(Peek::changed);
    Peek::worker = Peek::changed = nullptr;
}

void LoadSettings() {
    Aero::Options next{};
    ReadWidth(next);
    AcquireSRWLockExclusive(&Aero::configLock);
    Aero::options.mode = next.mode;
    Aero::options.percent = next.percent;
    ReleaseSRWLockExclusive(&Aero::configLock);
    g_settings.fade =
        std::clamp(Wh_GetIntSetting(L"advanced.fadeDuration"), 0, 500);
    g_settings.fadeOut =
        std::clamp(Wh_GetIntSetting(L"advanced.fadeOutDuration"), 0, 500);
    g_settings.nativeDesktop = Wh_GetIntSetting(L"advanced.nativeDesktop") != 0;
    g_settings.hoverDelay =
        std::clamp(Wh_GetIntSetting(L"hoverDelay"), 50, 5000);
    g_settings.peak = ReflectionPeak();
}
BOOL PeekInit() {
    LoadSettings();
    // DwmGetWindowAttribute is linked directly, so no extra module reference.
    HMODULE dwm = GetModuleHandleW(L"dwmapi.dll");
    if (!dwm)
        return FALSE;
    pDwmpActivateLivePreview =
        reinterpret_cast<PreviewFn>(GetProcAddress(dwm, MAKEINTRESOURCEA(113)));
    return pDwmpActivateLivePreview && StartPeekWorker();
}
// Peek only runs in the Explorer instance that owns the shell desktop.
// Snap only runs in the DWM build accepted by SnapInit.
namespace Bundle {
enum class Host { Other, Snap, Peek };
Host host = Host::Other;
bool running{};
bool Enabled() {
    return Wh_GetIntSetting(host == Host::Snap ? L"enableSnap"
                                               : L"enablePeek") != 0;
}
}  // namespace Bundle
BOOL Wh_ModInit() {
    using namespace Bundle;
    wchar_t exe[MAX_PATH]{};
    DWORD n = GetModuleFileNameW(nullptr, exe, MAX_PATH);
    if (!n || n >= MAX_PATH)
        return FALSE;
    auto name = wcsrchr(exe, L'\\');
    if (!name)
        return FALSE;
    if (!_wcsicmp(name + 1, L"dwm.exe"))
        host = Host::Snap;
    else if (!_wcsicmp(name + 1, L"explorer.exe")) {
        DWORD owner{};
        HWND shell = GetShellWindow();
        if (shell && GetWindowThreadProcessId(shell, &owner) &&
            owner != GetCurrentProcessId())
            return FALSE;
        host = Host::Peek;
    } else
        return FALSE;
    // Stay available for settings changes when disabled, without a hook,
    // worker, texture allocation or graphics device.
    if (Enabled()) {
        running = host == Host::Snap ? SnapInit() : PeekInit();
        if (!running)
            return FALSE;
    }
    return TRUE;
}
BOOL Wh_ModSettingsChanged(BOOL* reload) {
    using namespace Bundle;
    *reload = FALSE;
    if (host == Host::Other)
        return TRUE;
    if (running != Enabled()) {
        // Windhawk handles hook removal and worker teardown on this host only.
        *reload = TRUE;
    } else if (running) {
        if (host == Host::Peek)
            LoadSettings();
        // Opacity is baked into the atlas. Never replace it under a draw.
        else if (loadedSnapPeak != ReflectionPeak())
            *reload = TRUE;
        else
            SnapSettingsChanged();
    }
    return TRUE;
}
void Wh_ModBeforeUninit() {
    using namespace Bundle;
    if (!running)
        return;
    if (host == Host::Snap)
        SnapBeforeUninit();
    else {
        Peek::quitting = true;
        SetEvent(Peek::changed);
    }
}
void Wh_ModUninit() {
    using namespace Bundle;
    if (!running)
        return;
    if (host == Host::Snap)
        SnapUninit();
    else
        StopPeekWorker();
    running = false;
}
