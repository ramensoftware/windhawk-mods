// ==WindhawkMod==
// @id              taskbar-system-info
// @name            Taskbar System Info
// @name:uk-UA      Системний монітор панелі завдань
// @description     CPU, GPU, RAM and VRAM on the Windows 11 taskbar, with temperatures, history graphs, adaptive layouts and live dragging.
// @description:uk-UA CPU, GPU, RAM і VRAM на панелі завдань Windows 11: температури, графіки історії, адаптивні макети та перетягування живого віджета.
// @version         1.12.1
// @author          Yevhenii Starychenko
// @github          https://github.com/starychenko
// @homepage        https://github.com/starychenko/windhawk-taskbar-system-info
// @license         GPL-3.0
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lpdh -ldxgi -lcomctl32 -lgdi32 -lgdiplus -liphlpapi -lws2_32 -ldwmapi -lversion -DWIN32_LEAN_AND_MEAN
// ==/WindhawkMod==

// Taskbar XAML discovery and window-thread marshaling are based on techniques
// from "Multirow taskbar for Windows 11" by Michael Maltsev (m417z):
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-multirow.wh.cpp
// Native GPU temperature collection via D3DKMT follows Taskbar Clock
// Customization by Michael Maltsev (m417z):
// https://github.com/m417z/my-windhawk-mods/commit/861920df6380f4c13abec5d9226362c4725e8362
// Secondary-taskbar discovery is adapted from Taskbar Fluent Media Player by
// Salyts:
// https://github.com/Salyts/Taskbar-Fluent-Media-Player
// The first two projects are GPL-3.0; Taskbar Fluent Media Player is MIT.
//
// LibreHardwareMonitor and Core Temp support was proposed and first written by
// Cristian Figueiredo dos Santos (eusouocristian):
// https://github.com/eusouocristian

/*
Taskbar Fluent Media Player MIT notice:

Copyright (c) 2026 Salyts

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

// ==WindhawkModReadme==
/*
# Taskbar System Info

CPU, GPU, RAM and VRAM on the Windows 11 taskbar. Usage, temperatures and
history graphs stay in one widget. It adapts to the free space and taskbar
height, and you can drag it to another position or monitor. An optional panel
shows which apps load the PC.

![Dark theme with sample CPU, GPU, RAM and VRAM readings](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-dark.png)

The images on this page use the mod's actual XAML widget and native move renderer.
The readings match a workstation snapshot: Ryzen 9 5900X, 64 GB RAM and Radeon
RX 7900 XTX with 24 GB VRAM. Graph history is illustrative, and so are the apps
and loads in the details panel. These are isolated renders, not screenshots of a
live Explorer session.

The widget shows CPU and GPU usage, their temperatures, and a history graph for
each. RAM and VRAM show the percentage, used/total capacity and a thin usage bar.
Values stay in fixed columns as the readings change. CPU/GPU fields are compact,
with six logical pixels of padding on each side of the widget.

Choose **Preferred layout** for a full view, no graphs, or compact readings in
one or two rows. When space is limited, the widget fits a more compact layout
and restores your choice when space returns. See [Adaptive layouts](#adaptive-layouts).

Normal readings use the taskbar text color. Temperature and memory alerts add
color when a threshold is reached. Light, dark and Windows high-contrast themes
are supported. You can also set the fonts, colors, opacity and alert thresholds.

In normal use, clicks pass through to the taskbar. With the optional
[details panel](#details-panel), a click on the widget shows what loads the PC:

![Recording: a click on the widget opens the details panel, an app opens into its parts, then the memory, disk and GPU pages](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/details-panel-ready.gif)

To move the widget, set **Move widget hotkey** to an unused combination and press
it, or choose **Move** in the details panel. The widget stays live, gets a hand
cursor and a translucent background only while dragging, and snaps to a usable
place. A red frame means the position cannot be saved. **Enter** saves it,
**Esc** cancels it.

## Quick start

1. Install and enable the mod. CPU, GPU, RAM and VRAM usually work without
   additional software. See [Install](#install) for the current source.
2. Leave **Temperature source** on **Automatic**. If a temperature stays at
   `--°C`, set up [HWiNFO](#setting-up-hwinfo-temperatures),
   [LibreHardwareMonitor](#setting-up-librehardwaremonitor-temperatures) or
   [Core Temp](#setting-up-core-temp-temperatures).
3. Set **Move widget hotkey** to an unused combination, press it, drag the widget
   along the taskbar, then press **Enter**.
   You can drag onto another monitor's taskbar too. **Esc** keeps the old position.
4. To see which apps load the PC, enable **Open the details panel by clicking
   the widget** and click the widget. See [Details panel](#details-panel).
5. If you want space before Start, enable **Reserve space before the Start button**.
   The mod only shifts the button group when the measured controls still fit.
6. Set **Taskbar monitor** and **Left offset** if you prefer to use settings.
   Monitor 1 is the primary display. Changing the monitor setting overrides the
   display selected by dragging.

## Screenshots

These examples use the same readings in each layout: CPU 4% at 47°C, GPU 0%
at 37°C, RAM about 23.3/64 GiB and VRAM about 2.3/24 GiB. The larger text
example uses font size 13 and a 200% move-preview scale. Windows contrast colors
are simulated in the high-contrast example.

| Light theme | Full layout at the minimum configured width, 330 logical pixels |
| --- | --- |
| ![Light theme](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-light.png) | ![Full widget at 330 logical pixels, with graphs and memory capacities](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-compact.png) |

| Moving the live widget | No readable space at the chosen position |
| --- | --- |
| ![Live readings during dragging](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-move.png) | ![Red frame for an invalid position](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-move-invalid.png) |

| Larger text at 200% scale | Windows high-contrast colors |
| --- | --- |
| ![Large text at 200 percent scale](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-large-text.png) | ![High-contrast move frame](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-high-contrast.png) |

The [details panel](#details-panel) with made-up apps and loads:

| An app opened into its parts | A CPU that is too hot, light theme |
| --- | --- |
| ![Processor page: Terminal uses 32 percent, most of it in the C++ compiler it started](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/panel-cpu.png) | ![Light theme: a red Hot 88 °C mark and the time spent above the limit](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/panel-hot-light.png) |

| Memory | Disks |
| --- | --- |
| ![Memory page: apps by memory, then Windows and shared memory](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/panel-memory.png) | ![Disk page: free space and activity of every disk, and its temperature if the disk reports one](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/panel-disk.png) |

Unavailable readings stay visible as `--`. A graph leaves a gap when there is
no valid sample.
If collection stops, readings become unavailable after five seconds or three
configured update intervals, whichever is longer. History continues to age out;
the next fresh sample restores the readings, including in move mode.

![Unavailable readings](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-unavailable.png)

Enable **Show network speed** for download/upload rates, and **Show on all
monitors** for a copy on each available taskbar. Copies share the readings and
use their own taskbar's theme and available space. These isolated renders show
the same sample on dark and light taskbars; network rates are illustrative.

| Main widget with network rates | Copy on another taskbar |
| --- | --- |
| ![Main widget with download and upload rates](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/feature/upstream-6253-review-fixes/assets/widget-network-primary.png) | ![Secondary widget with the same readings and its own light theme](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/feature/upstream-6253-review-fixes/assets/widget-network-secondary.png) |

## Adaptive layouts

**Preferred layout** sets the starting view for the main widget and every copy.
The default is **Full, two rows**, preserving the existing automatic behavior.
**Without graphs, two rows** retains memory capacities and bars. Both compact
choices retain percentages and enabled temperatures, without memory details.
A compact one-row preference can fall back to two rows when width is limited;
a two-row preference can use one row when the taskbar is too low.

**Show CPU graph** and **Show GPU graph** independently control history in the
Full layout. Percentages remain visible. CPU and GPU share a column in two-row
layouts, so hiding only one graph may not reduce the outer width. Hiding both
removes the graph area and its gap. Setting **Temperature source** to **Disabled**
removes both temperature fields and releases their width, including reserved
space before Start. A temporarily missing enabled sensor still shows `--°C`.

Automatic fitting never restores details that your settings hide. Each taskbar
adapts independently, and dragging uses these same preferences at the destination.
The mod measures the free gaps
between visible controls, the taskbar height and text in the configured font.
Opening more apps, changing Search or Widgets, changing the font, or moving to a
taskbar with different dimensions can change the result. Screen resolution alone
does not determine the layout.

| Layout | What stays visible | When it is used |
| --- | --- | --- |
| **Full, two rows** | CPU/GPU usage, temperatures and graphs; RAM/VRAM percentages, capacities and bars. | The full view fits, including readable shrinking or tighter row spacing. |
| **Without graphs, two rows** | All numeric readings and memory bars. | The full view cannot fit, but removing graphs leaves enough room for the numeric details. |
| **Compact, two rows** | CPU/GPU usage and temperatures; RAM/VRAM percentages. | Removing memory capacities and bars makes two rows fit. |
| **Compact, one row** | The same essential readings, ordered CPU, GPU, RAM, VRAM. | The panel is too low for readable two-row layouts and a wider single row fits. |

| Full, two rows | Without graphs, two rows |
| --- | --- |
| ![Full adaptive layout with graphs, memory capacities and bars](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-adaptive-full.png) | ![Adaptive two-row layout without graphs, retaining memory capacities and bars](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-adaptive-no-graphs.png) |

| Compact, two rows | Compact, one row |
| --- | --- |
| ![Compact two-row layout with CPU and GPU temperatures and RAM and VRAM percentages](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-adaptive-two-rows.png) | ![Compact single-row layout on a low taskbar](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-one-row.png) |

| Compact two rows in the light theme | Compact one row in the light theme |
| --- | --- |
| ![Light-theme compact two-row layout](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-adaptive-two-rows-light.png) | ![Light-theme compact single-row layout](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-one-row-light.png) |

The compact examples above use 30- and 20-logical-pixel taskbar heights. These
are example dimensions, not fixed switching thresholds. The single row needs
more horizontal space than the compact two-row layout. A narrow gap on a normal
height taskbar can therefore use two rows, while a low panel with a wider gap
can use one.

With the default preference, the normal full layout is tried first. It can
shrink to 85% of its size while
keeping the main font at least 9 logical pixels. If it cannot fit or its cells
are too small for the configured font, the mod tries a measured full layout,
then no graphs, compact two rows and compact one row at the configured font size.
Other preferences start at their selected layout and only try layouts with
the same or fewer details. Two-row layouts reduce vertical gaps before reducing
row height. If needed,
compact layouts can also shrink, keeping the main font at least 9 logical pixels.
If no readable layout fits, the normal widget hides. In move mode, the frame
turns red and the position cannot be saved.

Hidden details still update. Graphs keep collecting history while hidden and
return with its actual age. When room becomes available again, the mod restores
the selected view and preferred position. Adaptation does not overwrite **Widget
width**, **Left offset** or positions saved by dragging. **Widget width** is a
preference for the full view with all fields enabled. Disabled temperature
fields reduce that width; graph-free and compact layouts use their measured
content width, which can be below 330 logical pixels. This setting does not cap
the measured width of a layout that fits at the configured font size.

While dragging between taskbars, the preview uses the destination's free space,
height and DPI. It can change layout during the drag while keeping the grabbed
point under the cursor. **Enter** checks the current layout again before saving.

With the default font and the sample readings above, the isolated widget
measures 410 logical pixels in Full view, 370 with temperatures disabled,
219 without graphs, and 188 without either. Compact two-row readings without
temperatures measure 142. Actual widths depend on the font, capacities, network
column and available space; these are examples, not fixed thresholds.

| Temperatures disabled, graphs enabled | Temperatures and both graphs disabled |
| --- | --- |
| ![Full widget without temperature fields](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-no-temperatures.png) | ![Numeric readings and memory capacities without temperatures or graphs](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-numbers-only.png) |

Compact two-row readings with temperatures disabled:

![Compact CPU, GPU, RAM and VRAM percentages](https://raw.githubusercontent.com/starychenko/windhawk-taskbar-system-info/main/assets/widget-compact-numbers.png)

## Moving and saved positions

Move mode is disabled by default. Set **Move widget hotkey** to an unused
combination in settings, then press it to enter move mode. **Move** in the
[details panel](#details-panel) needs no hotkey. Grab the widget with
the hand cursor and drag it where you need it. The readings and graphs keep
updating while you move.
The original widget is hidden during editing and returns when you cancel.
The normal widget has no glass background. Glass appears only while you hold the
mouse button and drag. After release, the background clears and a thin outline
marks the pending position until Enter or Esc. Hover alone does not add glass.

The frame snaps to a place that can fit the widget. Full size and readable text
take priority over distance. If there is no usable place, it turns red. Releasing
the mouse keeps the preview there, so you can check the position before saving it.

| Key | What it does |
| --- | --- |
| **Enter** | Checks the current taskbar layout again and saves a valid position. A red position cannot be applied. |
| **Esc** | Cancels editing and keeps the previous position. |
| **Home** | Prepares a return to **Taskbar monitor** and **Left offset**. Press Enter to confirm or Esc to cancel. |

Clicking another application, changing settings, changing the display setup or
work area, or unloading the mod also cancels editing. The widget and reserved button space
move only after confirmation. A failed move or storage write keeps the previous
saved position.

Choose a **Move widget hotkey** that does not conflict with other applications
or AltGr typing. It accepts Ctrl, Alt, Shift or Win with one letter, digit or
F1-F24. Leave it empty to disable the shortcut. An invalid
or already registered shortcut is not registered; the Windhawk log gives the
reason.

Positions are saved separately for each display in Windhawk's local mod storage.
The display is identified by its device path, so its Windows display number can
change without replacing the saved target. The horizontal position is stored
as a fraction of the current layout's available travel width.

Before the first confirmed drag, **Taskbar monitor** and **Left offset** choose
the target. Changing **Taskbar monitor** restores the display choice from settings.
Changing **Left offset** clears the dragged position for the current display.
Other settings keep the saved positions. **Home**, then **Enter**, clears all
positions saved by dragging and returns control to the monitor/offset settings.

If the selected display disconnects, the widget temporarily uses the primary
taskbar. Its saved profile stays intact. When the display returns, the widget
returns to it too.

## Details panel

Turn on **Open the details panel by clicking the widget** to see what loads the
PC. It is off by default. Click the widget to open the panel above it; click
again, click elsewhere or press **Esc** to close it. A right click still belongs
to the taskbar. With **Show on all monitors**, the panel opens at the copy you
clicked, and only one panel is open at a time.

On the left are the processor, memory, disk and GPU with their temperatures and
last minute. Choose one to see its graph and what uses it:

- **CPU** and **Memory** list the apps. An app includes the helper programs it
  started; a different program with its own window or tray icon usually has its
  own row. Click an app to see its parts. The row below the list holds the
  remaining apps. On the memory page **Windows and shared memory** holds what
  belongs to no single app. So the rows of both pages add up to the total.
- **GPU** lists the apps that use the graphics card. Their rows can exceed the
  total: it is the busiest part of the GPU, and apps may use different parts.
- **Disk** lists the drives with their free space, temperature and activity.

The order changes every five seconds and stays still while you point at the list
or have an app open. **Task Manager** opens the Windows tool, **Move** starts
move mode. Up, Down and Tab move through the panel, Enter opens an app.

While the setting is on, the CPU number in the widget changes its meaning too:
it is the share of time the processor is busy, because only then do the apps add
up to it. The usual number also counts turbo speed, so it is often higher. While
the panel is open, CPU and GPU loads are the mean of the last three readings,
usually three seconds, in the widget as well.

The apps are read all the time, so the list is complete right after a click and
the graph shows what loaded the PC during the last minute, before you opened the
panel. On a PC with a Ryzen 9 5900X and 460 processes this takes about 12 ms of
processor time per second, 0.05% of the processor. **Update interval** sets how
often it happens; where one reading takes long, it is every two seconds at most.
The list stays in memory and is never saved. Temperature, activity and free
space of drives other than the system drive are read only while the panel is
open, so they can sleep. The name of an app is read from its file once, when the
app is first seen. The command line is read only for web browsers, to recognize
one that another program runs without a window; nothing of it is kept.

Turn off **Keep the details panel ready** to read the apps only while the panel
is open. The names and the memory still appear at once, the loads after about a
second, and the app's part of the graph grows from the right edge.

What the panel cannot know:

- Windows shows the exact disk speed of each app only to an administrator. The
  panel names an app only when the disk is busy and one app clearly leads.
- Only NVMe drives tell their temperature without an administrator. Other disks
  show **none**.
- A missing reading is shown as `-`, **none** or **Sensor not found**, never as
  zero. The temperature of a disk comes from the drive itself, the others from
  the sources described below.

The panel only shows information. It cannot end a process and shows no file
paths. It follows the light, dark and high-contrast themes and speaks Ukrainian
when Windows does, English otherwise.

## Placement and spacing

Placement uses the visible hit areas of Start, Search, Task View, Widgets/weather,
app buttons, overflow, the tray and clock. An empty or stretched background
container does not count as occupied space. Other bounded XAML buttons can also
be included in the map.

The widget keeps at least six logical pixels clear of mapped controls and the
taskbar edges. It also has six logical pixels of inner side padding. These gaps
scale with the display, so the widget does not sit against the next button.

The nearest place for the full width is preferred. When shrinking is necessary,
the widest usable gap is preferred before distance. The widget chooses a readable
layout for that gap and the taskbar height; see [Adaptive layouts](#adaptive-layouts).
Compact cells reserve room for maximum readings and unavailable placeholders, so
changing values do not move the columns.

**Reserve space before the Start button** adds a placement option before the
Start/app group. Existing margins are kept. If the arranged buttons would
collide with another mapped element, the reservation is undone and the mod uses
a free gap. **Reserved space gap** defaults to 8 logical pixels, with an effective
minimum of 6. The mod does not reorder individual app buttons.

On an automatically sized dock, reservation can first grow the button group's
container. The widget appears only after the arranged controls confirm that it
fits; a rejected expansion restores the original margin. Root padding and
borders are excluded from the usable area. Taskbar Styler themes can target
`Grid#WindhawkTaskbarSystemInfo`; adaptive scaling uses an inner `Viewbox`.

When a theme assigns that Grid to a column, narrows its column span or changes
its alignment, the theme controls placement. The mod sizes the inner content
within that slot and keeps the theme's `Auto` dimensions, margin and padding.
Space reservation and the move editor do not override that placement. Removing
those styles restores automatic placement and saved position preferences.
Square borders using WindhawkBlur use a clipped native Border while keeping
the theme's brush, border thickness and zero corner radius.

Left and centered taskbar alignment use the same placement map. Separately drawn
items or windows from another taskbar mod may need manual positioning or a
compatibility fix. A particular Taskbar Styler preset still needs a live check.

## Metrics and alerts

- CPU usage comes from Windows Processor Utility when available, with
  `GetSystemTimes` as the fallback. With the [details panel](#details-panel) on,
  it is the share of time the processor is busy.
- GPU usage and memory usage come from Windows performance counters. Adapter
  identity and memory capacity come from D3DKMT, with DXGI as the fallback.
- RAM usage and capacity come from Windows memory status.
- Temperatures come from HWiNFO, LibreHardwareMonitor, Core Temp or the
  Windows/driver interfaces listed below.

CPU and GPU graphs use a fixed 0-100% scale. History defaults to 60 seconds and
can be set from 15 to 180 seconds. Readings default to a one-second interval;
the supported range is 1-10 seconds. Missing samples leave gaps instead of
joining unknown readings. Memory capacities use GiB, shown as `G` in the widget.
Used memory has one decimal place. A total gets one only when it differs
noticeably from a whole number. **Memory decimals** decides which totals do:

| Memory decimals | 12.4 of 31.8 GiB RAM | 2.3 of 15.67 GiB VRAM |
| --- | --- | --- |
| **Exact VRAM total, rounded RAM total** (default) | `12.4/32G` | `2.3/15.7G` |
| **Exact RAM and VRAM totals** | `12.4/31.8G` | `2.3/15.7G` |
| **Whole numbers only** | `12/32G` | `2/16G` |

Sizes under 4 GiB keep their decimals in every mode, because `0.4/0.5G` would
otherwise read as `0/1G`.

| Reading | Warning | Critical |
| --- | ---: | ---: |
| CPU temperature | 75°C | 85°C |
| GPU temperature | 80°C | 90°C |
| RAM and VRAM | 80% | 90% |

A small release margin stops alerts flickering around a threshold. CPU and GPU
usage stays in the normal text color, including short 100% spikes.

The GPU with the most dedicated VRAM is selected by default. Use **GPU adapter
filter** for another card. Usage, memory and native GPU temperature are matched
to the selected live adapter.

**GPU memory type** normally stays on **Automatic**. Integrated GPUs use the
Windows shared-memory limit; discrete GPUs use dedicated VRAM. Shared memory is
backed by system RAM and is not a fixed VRAM chip capacity. If a driver or an
older low-memory card is detected incorrectly, set the memory type explicitly.

The mod reads system information. It does not control clocks, fans, power limits
or GPU settings. Network rates come from local Windows interface counters,
summed over connected physical adapters; no traffic is inspected. Disk activity
and running apps are read only for the details panel when you turn it on. The mod
does not send telemetry or make internet requests.

LibreHardwareMonitor publishes its readings through a web server on your
computer. When the mod uses it, it asks `127.0.0.1` for the sensor list. That
request stays on the computer, carries no user name or password and never follows
a redirect. With **Automatic**, the mod sends it only while a temperature is
missing from the sources that come first. Without HWiNFO that is so on almost
every PC, also when LibreHardwareMonitor is not installed: the mod then asks
again every 30 seconds. To stop these requests, set **Temperature source** to
anything other than **Automatic** and **LibreHardwareMonitor**.

## Temperature providers

**Automatic** fills CPU and GPU temperatures separately and takes each one from
the first source that has it:

| Order | CPU temperature | GPU temperature |
| ---: | --- | --- |
| 1 | HWiNFO Shared Memory | HWiNFO Shared Memory |
| 2 | HWiNFO Gadget Registry | HWiNFO Gadget Registry |
| 3 | LibreHardwareMonitor | Windows display driver (D3DKMT) |
| 4 | Core Temp | LibreHardwareMonitor |
| 5 | Windows ACPI thermal zones | |

Every other choice reads only the source it names:

| Temperature source | What it reads |
| --- | --- |
| **Automatic** | The order above. |
| **HWiNFO automatic** | Shared Memory, then Gadget Registry. |
| **HWiNFO Shared Memory** | `Global\HWiNFO_SENS_SM2` only. The shared-memory interface targets HWiNFO 7.0 or newer. |
| **HWiNFO Gadget Registry** | `HKCU\Software\HWiNFO64\VSB` only. HWiNFO and Explorer must use the same Windows user. |
| **LibreHardwareMonitor** | CPU and GPU temperatures from its web server on this computer. |
| **Core Temp** | CPU temperature from its shared memory. Core Temp has no GPU temperature, so that field shows `--°C`. |
| **Windows native** | GPU temperature from the selected display driver through D3DKMT; CPU fallback from Windows ACPI thermal zones through PDH. |
| **Disabled** | Skips temperature collection and removes both temperature fields and their width. Usage, memory and enabled graphs keep working. |

Windows thermal zones can describe a motherboard, chassis, skin or
processor-related sensor. They are not always the CPU package temperature.
**Windows thermal zone filter** selects matching zone names. **Windows thermal
zone aggregation** uses their average by default, or the hottest zone if selected.
The Windows CPU fallback stays unavailable if the system exposes no thermal zones.

HWiNFO, LibreHardwareMonitor and Core Temp are optional and are not bundled with
the mod. Automatic CPU matching prefers `CPU (Tctl/Tdie)`, `CPU Die (average)` or
`CPU Package`. If LibreHardwareMonitor lists no package temperature, `Core Max`
is next. Some older Ryzen and Threadripper processors list `Tctl` and `Tdie`
separately, with `Tctl` 10-27°C higher; the mod then uses `Tdie`. GPU matching
prefers `GPU Temperature` for the selected adapter. On a multi-GPU system, use
the adapter and temperature filters if automatic matching picks the wrong
sensor. The temperature filters apply to HWiNFO and
LibreHardwareMonitor. If Windows has never supplied an adapter identity and no
adapter filter is set, HWiNFO uses its generic GPU-temperature match, and
LibreHardwareMonitor is used only if it lists a single graphics card.

An unavailable reading shows `--°C`. An old temperature is not kept as a current
reading. One missing provider does not stop the other metrics.
Shared Memory readings expire when HWiNFO's poll timestamp stops advancing or is
already too old. The limit allows three HWiNFO polling periods plus two seconds
of slack, with a five-second minimum. Automatic then tries the remaining sources.
Gadget Registry readings expire after 60 seconds without a key write. Registry
has no polling heartbeat, and HWiNFO skips writes when exported values do not
change, so an unchanged key may also expire while HWiNFO is running. Automatic
then tries the remaining sources; missing temperatures in HWiNFO-only modes
show `--°C`.
Use Shared Memory when constant temperatures must remain available. A new
Registry write restores readings, even if the selected temperature is unchanged.
LibreHardwareMonitor readings expire after five seconds or three update
intervals, whichever is longer. Core Temp publishes no timestamp, so the mod
stops using its data after a minute without any change in it.

## Setting up HWiNFO temperatures

Use HWiNFO when Windows cannot supply the temperature you want, or when you want
its CPU package sensor. Keep HWiNFO running. **Sensors-only** mode is enough.

### Shared Memory

1. Open HWiNFO **Settings**.
2. Under **General / User Interface**, enable **Shared Memory Support**.
3. Start or reopen the Sensors window.
4. Keep the mod on **Automatic**, or select **HWiNFO Shared Memory** to use only
   that interface.

The non-Pro HWiNFO64/ARM64 edition disables Shared Memory after 12 hours of
continuous use. Re-enable it manually, use Gadget Registry, allow the Windows
fallback, or use Pro. This limit belongs to HWiNFO; the mod does not bypass it.
See [HWiNFO's license comparison](https://www.hwinfo.com/licenses/).

### Gadget Registry

1. Open the Sensors window and **Sensor Settings**.
2. Open the **HWiNFO Gadget** tab and enable gadget reporting.
3. Mark the CPU and GPU temperature readings for **Report to Gadget** reporting
   (the sensor checkbox may be labelled **Report value in Gadget**).
4. Run HWiNFO and Explorer under the same Windows user.
5. Keep the mod on **Automatic**, or select **HWiNFO Gadget Registry**.

The [HWiNFO author's setup note](https://www.hwinfo.com/forum/threads/hwinfomonitor-version-confusion.9300/)
explains the Gadget tab and the registry location. If the wrong sensor is chosen,
set **CPU temperature sensor filter** or **GPU temperature sensor filter** to a
distinctive part of its HWiNFO name. Otherwise, leave the filters empty.

## Setting up LibreHardwareMonitor temperatures

[LibreHardwareMonitor](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor)
is an open-source alternative without a 12-hour session limit. The mod reads it
through its web server, which is off until you turn it on. Use version 0.9.5 or
newer. Versions 0.9.3 and 0.9.4 also work, but they read CPU temperatures through
the WinRing0 driver, which
[Microsoft Defender reports as vulnerable](https://support.microsoft.com/windows/security/threat-malware-protection/microsoft-defender-antivirus-alert-vulnerabledriver-winnt-winring0)
and can block.

1. Run LibreHardwareMonitor. If it offers to install the PawnIO driver, accept:
   CPU temperatures need it.
2. Turn on **Options > Remote Web Server > Run**.
3. Keep the mod on **Automatic**, or select **LibreHardwareMonitor** to use only
   that program.
4. To start it with Windows, turn on **Run On Windows Startup**, **Start
   Minimized** and **Minimize To Tray** under **Options**.

To check the server, open `http://127.0.0.1:8085/data.json` in a browser on the
same computer. You should see text with the names of your sensors. If you don't:

- If you changed the port in LibreHardwareMonitor, enter the same number in
  **LibreHardwareMonitor port**.
- If the page says **Bad Request - Invalid Hostname**, the server is bound to an
  address of your local network. Open **Options > Remote Web Server > Interface /
  Port** and choose `127.0.0.1` if it is listed, otherwise `0.0.0.0`, which means
  every address of this computer and is the default. Version 0.9.4 lists neither
  of them, so update it.
- After changing the port or address, turn **Run** off and on again.
- Leave authentication off. The mod does not send a user name or password.

The mod matches a graphics card by its name. If LibreHardwareMonitor lists two
identical cards, their names do not tell which one Windows uses, so the mod shows
neither. Set **GPU temperature sensor filter** to the identifier of one of them,
for example `gpu-nvidia/1`. Identifiers are the `SensorId` values on the page
above.

## Setting up Core Temp temperatures

[Core Temp](https://www.alcpu.com/CoreTemp/) reads only the CPU. The mod shows its
hottest core.

1. Run Core Temp 1.21 or newer and keep it open. Earlier versions are affected
   by CVE-2026-109836.
2. Keep the mod on **Automatic**, or select **Core Temp** to use only that
   program.

The mod reads Core Temp's standard shared memory. It does not use the separate
**Enable global shared memory (SNMP)** option.

## Settings guide

### Layout and sampling

| Setting | What to change |
| --- | --- |
| **Widget width** | Preferred full-layout width with all fields enabled, including side padding. Range: 330-800 logical pixels; default: 410. Hidden temperatures reduce it; graph-free and compact layouts use measured content width. |
| **Preferred layout** | Full (default), Without graphs, Compact two rows, or Compact one row. Automatically fits a more compact view when needed and restores your choice when space returns. |
| **Show CPU graph** | On by default. Controls CPU history in Full layout; CPU percentage remains visible. |
| **Show GPU graph** | On by default. Controls GPU history in Full layout; GPU percentage remains visible. Disabling both graphs releases their shared column space. |
| **Left offset** | Preferred horizontal position before dragging. Nonnegative logical pixels; default: 10. |
| **Taskbar monitor** | Initial display, range 1-32. Monitor 1 is primary; the rest follow their position in the virtual desktop and may differ from Windows numbering. |
| **Show on all monitors** | Off by default. Adds a read-only copy of the widget to every other monitor's taskbar. Each copy uses its own taskbar theme and responds to layout changes independently of metric sampling, including on other UI threads. Copies use that monitor's saved position or Left offset and never reserve space before Start. |
| **Move widget hotkey** | Disabled by default. Set an unused combination to enter move mode. **Move** in the details panel works without it. |
| **Open the details panel by clicking the widget** | Off by default. A click shows which apps load the PC. While it is on, CPU usage is the share of time the processor is busy. |
| **Keep the details panel ready** | On by default. Reads the running apps all the time, so the panel is complete right after a click and shows the last minute. Off: the apps are read only while the panel is open. Has no effect without the details panel. |
| **Reserve space before the Start button** | Allows the button group to shift when a safe reservation fits. Off by default. |
| **Reserved space gap** | Gap after a reservation. Range: 0-100 logical pixels; default: 8; effective minimum: 6. |
| **Update interval** | Collection interval, 1-10 seconds; default: 1. |
| **Graph history** | CPU/GPU history, 15-180 seconds; default: 60. |
| **Show network speed** | Off by default. Adds download and upload rates after RAM/VRAM. The widget grows by this column's measured width, in addition to Widget width. |
| **Network speed unit** | Bytes per second (1024-based KB/s, MB/s, GB/s; default) or bits per second (1000-based Kbps, Mbps, Gbps). |

### Appearance

| Setting | What to change |
| --- | --- |
| **Font size** | Range: 9-13 logical pixels; default: 11. |
| **Font family** | Default: Segoe UI Variable Text. Keep a compact font or increase the widget width. |
| **Adapt colors to the taskbar theme** | On by default. Follows light, dark and Windows high-contrast colors. |
| **Text color** | Manual text color when adaptive colors are off. Empty uses the system color. |
| **Graph and bar color** | Manual color for CPU/GPU graphs and RAM/VRAM bars. |
| **Warning color** | Manual color for warning readings. |
| **Critical color** | Manual color for critical readings. |
| **Text opacity** | Default: 96%. Labels are slightly dimmer; high contrast keeps important content fully visible. |

### Alerts and sensors

| Setting | What to change |
| --- | --- |
| **CPU temperature warning** | Default: 75°C. |
| **CPU critical temperature** | Default: 85°C. |
| **GPU temperature warning** | Default: 80°C. |
| **GPU critical temperature** | Default: 90°C. |
| **Memory usage warning** | RAM/VRAM warning; default: 80%. |
| **Critical memory usage** | RAM/VRAM critical level; default: 90%. |
| **GPU adapter filter** | Partial Windows adapter name. Empty selects the GPU with the most dedicated VRAM. |
| **GPU memory type** | Automatic, Dedicated VRAM or Shared GPU memory. |
| **Memory decimals** | How RAM and VRAM sizes are rounded. By default VRAM totals are exact and RAM totals show the installed size. See Metrics and alerts. |
| **Temperature source** | The provider modes listed above; default: Automatic. |
| **LibreHardwareMonitor port** | Port of its web server, 1-65535; default: 8085. An invalid number means the default. |
| **Windows thermal zone filter** | Partial zone name for the Windows CPU fallback. |
| **Windows thermal zone aggregation** | Average or Hottest; default: Average. |
| **CPU temperature sensor filter** | Partial HWiNFO or LibreHardwareMonitor CPU sensor name. |
| **GPU temperature sensor filter** | Partial HWiNFO or LibreHardwareMonitor GPU sensor name, or a LibreHardwareMonitor identifier such as `gpu-nvidia/1`. |

Manual text, graph and alert colors apply when adaptive colors are off. A critical
threshold is kept above its warning threshold. Alerts only change the display.

## Troubleshooting

| What you see | What to check |
| --- | --- |
| Temperature stays at `--°C` | Windows may not expose that sensor. Set up HWiNFO, LibreHardwareMonitor or Core Temp and confirm it is running. Leave Automatic mode on. |
| LibreHardwareMonitor is running, but its temperatures are missing | Turn on Options > Remote Web Server > Run and open `http://127.0.0.1:8085/data.json`. Check the port and network address, and turn authentication off. If only the CPU temperature is missing, restart the program and accept the PawnIO driver. The Windhawk log names the reason. |
| HWiNFO stops after about 12 hours | Re-enable Shared Memory, use Gadget Registry, switch to LibreHardwareMonitor or Core Temp, or let Automatic use Windows readings. |
| GPU temperature belongs to another card | Set GPU adapter filter, then GPU temperature sensor filter if needed. |
| GPU or VRAM stays at `--` after a driver update | Allow up to one minute for adapter refresh or a fresh-counter probe, plus a few samples to establish a baseline. Check the Windhawk log; reload the mod if Windows still supplies no valid readings. |
| Integrated-GPU memory looks too large | Automatic shows the Windows shared-memory limit. Select Dedicated VRAM only if you want the reserved carve-out. |
| An old 512 MB discrete card is shown as shared | Set GPU memory type to Dedicated VRAM. Automatic detection can mistake an old low-memory card for an integrated GPU. |
| Graphs or memory capacities disappeared | Check Preferred layout and the graph switches. Otherwise the widget selected an adaptive layout; enabled details return when space allows. See Adaptive layouts. |
| The widget changed row count | Preferred layout sets the starting shape. A low taskbar can require one row; limited width can require two. Your preferred shape returns when it fits. |
| The widget is hidden | The available gap must fit the readability limits and side clearance. Check width, font and the Windhawk log. Try another position or Reserve space. |
| The widget is on the wrong display | Check Taskbar monitor or drag it to the required taskbar. Home, then Enter, clears positions saved by dragging. |
| The hotkey does nothing | Check Move widget hotkey and the log. Choose another combination if it is invalid or already registered. |
| The move frame turns red | The target has no ready taskbar or no readable space. Move to a usable area before pressing Enter. |
| Another taskbar mod overlaps it | Only discoverable XAML bounds are mapped. Custom drawing or separate windows may need a different position or a compatibility fix. |

The Windhawk log records provider changes, adapter selection, counter recovery,
placement errors, sensor mismatches and why LibreHardwareMonitor cannot be read.
It does not print every sample.

## Compatibility

The mod is built with Windhawk **1.7.3** for Windows 11, including build 26300
(26H2). The widget targets horizontal primary and secondary taskbars. x64 and
ARM64 builds pass; ARM64 hardware has not been checked.

Placement and editing pass isolated XAML and native preview tests. Physical
secondary displays and mixed-DPI transfers have not been checked in Explorer.

LibreHardwareMonitor and Core Temp support is covered by isolated tests with
sample data. It has not been checked with the running programs.

The normal widget uses native taskbar XAML. Move mode uses a temporary Win32
window. It does not use XAML Diagnostics. Display changes recheck the target even
when the number of monitors stays the same. Wider fonts need more free space and
can select a compact layout or hide the widget if no readable layout fits.

## Install

Search for **Taskbar System Info** in Windhawk and select **Install**.
## Credits and license

Taskbar discovery and thread dispatch follow
[Multirow taskbar for Windows 11](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-multirow.wh.cpp)
by Michael Maltsev (`m417z`). Native GPU temperature collection follows his
[Taskbar Clock Customization implementation](https://github.com/m417z/my-windhawk-mods/commit/861920df6380f4c13abec5d9226362c4725e8362).
Secondary-taskbar discovery is adapted from
[Taskbar Fluent Media Player](https://github.com/Salyts/Taskbar-Fluent-Media-Player)
by Salyts.

[Cristian Figueiredo dos Santos](https://github.com/eusouocristian)
(`eusouocristian`) proposed LibreHardwareMonitor and Core Temp support and wrote
its first version.

Released under [GPL-3.0](https://github.com/starychenko/windhawk-taskbar-system-info/blob/main/LICENSE).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- width: 410
  $name: Widget width
  $name:uk-UA: Ширина блока
  $description: "Full-layout width with all fields enabled: 330-800 logical pixels. Hidden temperatures reduce it; graph-free and compact layouts use measured content width."
  $description:uk-UA: "Ширина повного вигляду з усіма полями: 330-800 логічних пікселів. Приховані температури зменшують її; варіанти без графіків і компактні займають ширину видимого вмісту."

- preferredLayout: full
  $name: Preferred layout
  $name:uk-UA: Бажаний вигляд
  $description: "Starts with this layout and fits a more compact one if needed. Restores your choice when space returns. Compact layouts keep percentages but hide memory capacities and bars. One row can switch to two rows when horizontal space is limited."
  $description:uk-UA: "Використовує обраний вигляд, а за браку місця переходить до компактнішого. Повертає ваш вибір, коли місце з'являється. Компактні варіанти залишають відсотки без обсягу та смуг пам'яті. Один рядок може перейти у два за браку ширини."
  $options:
  - full: Full, two rows
  - noGraphs: Without graphs, two rows
  - compactTwoRows: Compact, two rows
  - compactOneRow: Compact, one row
  $options:uk-UA:
  - full: Повний, два рядки
  - noGraphs: Без графіків, два рядки
  - compactTwoRows: Компактний, два рядки
  - compactOneRow: Компактний, один рядок

- showCpuGraph: true
  $name: Show CPU graph
  $name:uk-UA: Показувати графік CPU
  $description: "Show CPU history in the Full layout when it fits. CPU usage stays visible. Disabling both graphs reduces the shared CPU/GPU column width."
  $description:uk-UA: "Показувати історію CPU у повному вигляді, якщо вона вміщається. Навантаження CPU залишається. Вимкнення обох графіків зменшує ширину спільної колонки CPU/GPU."

- showGpuGraph: true
  $name: Show GPU graph
  $name:uk-UA: Показувати графік GPU
  $description: "Show GPU history in the Full layout when it fits. GPU usage stays visible. Disabling both graphs reduces the shared CPU/GPU column width."
  $description:uk-UA: "Показувати історію GPU у повному вигляді, якщо вона вміщається. Навантаження GPU залишається. Вимкнення обох графіків зменшує ширину спільної колонки CPU/GPU."

- leftOffset: 10
  $name: Left offset
  $name:uk-UA: Відступ зліва
  $description: "Initial preferred distance from the left taskbar edge in logical pixels. Nonnegative; the nearest readable gap is selected automatically. Changing this setting clears the current display's dragged position."
  $description:uk-UA: "Початковий бажаний відступ зліва в логічних пікселях. Невід'ємний; автоматично вибирається найближче місце для читабельного блока. Зміна скидає позицію перетягування поточного дисплея."

- monitor: 1
  $name: Taskbar monitor
  $name:uk-UA: Монітор панелі завдань
  $description: "Initial target, range 1-32; 1 is primary. Others follow virtual desktop order, which can differ from Windows numbering. Dragging overrides this target; changing this setting restores manual selection. Missing displays temporarily use the primary taskbar."
  $description:uk-UA: "Початковий монітор, діапазон 1-32; 1 - основний. Інші йдуть за розташуванням у віртуальному робочому столі, номери можуть відрізнятися від Windows. Перетягування змінює ціль; зміна налаштування повертає ручний вибір. Недоступний дисплей тимчасово замінює основна панель."

- allMonitors: false
  $name: Show on all monitors
  $name:uk-UA: Показувати на всіх моніторах
  $description: "Also shows a copy of the widget on every other monitor's taskbar. Taskbar monitor and dragging still select the main widget; copies use each monitor's saved position or Left offset and never reserve space before Start."
  $description:uk-UA: "Додатково показує копію віджета на панелі завдань кожного іншого монітора. Монітор панелі завдань і перетягування й далі визначають основний віджет; копії використовують збережену позицію свого монітора або Відступ зліва і не резервують місце перед кнопкою Пуск."

- moveHotkey: ""
  $name: Move widget hotkey
  $name:uk-UA: Клавіша переміщення віджета
  $description: "Move the live widget with a hand cursor; red indicates no space. Drag between taskbars, Enter to save, Esc to cancel, Home to reset. Disabled by default. Set Ctrl/Alt/Shift/Win plus A-Z, 0-9 or F1-F24; empty disables it. Avoid combinations used by other apps or AltGr."
  $description:uk-UA: "Переміщення живого віджета з курсором руки; червоне підсвічування означає брак місця. Перетягуйте між панелями; Enter зберігає, Esc скасовує, Home готує скидання. Типово вимкнено. Ctrl/Alt/Shift/Win та A-Z, 0-9 або F1-F24; порожнє значення вимикає. Уникайте комбінацій інших програм та AltGr."

- detailsPanel: false
  $name: Open the details panel by clicking the widget
  $name:uk-UA: Відкривати панель подробиць клацанням по віджету
  $description: "A click on the widget shows which apps load this PC. While this is on, the CPU percentage is the share of time the processor is busy, in the widget and in the panel, because only then do the apps add up to it. The usual number also counts turbo speed, so it is often higher. When this is off, the widget does not react to clicks."
  $description:uk-UA: "Клацання по віджету показує, які програми навантажують цей ПК. Поки це увімкнено, відсоток CPU у віджеті й на панелі означає частку часу, коли процесор зайнятий, бо лише тоді програми в сумі дають це число. Звичайне число враховує ще й турбочастоту, тому часто більше. Коли вимкнено, віджет не реагує на клацання."

- panelBackground: true
  $name: Keep the details panel ready
  $name:uk-UA: Тримати панель подробиць готовою
  $description: "Reads the running apps all the time, not only while the details panel is open. The panel then shows all apps right after a click, and its graph shows what loaded this PC during the last minute. It takes a few milliseconds of processor time per reading. When this is off, the first loads appear about a second after a click. Has no effect while the details panel is off."
  $description:uk-UA: "Читає запущені програми постійно, а не лише поки панель подробиць відкрита. Тоді панель показує всі програми одразу після клацання, а її графік - що навантажувало цей ПК протягом останньої хвилини. Одне читання займає кілька мілісекунд процесорного часу. Коли вимкнено, перші навантаження зʼявляються приблизно за секунду після клацання. Не діє, коли панель подробиць вимкнена."

- reserveSpace: false
  $name: Reserve space before the Start button
  $name:uk-UA: Резервувати місце перед кнопкою Пуск
  $description: "Allows placement before Start by shifting the button group only if mapped controls still fit. Existing margins are preserved. If arranged controls collide, reservation is rolled back and a free gap is used."
  $description:uk-UA: "Дозволяє місце перед Пуском зі зміщенням групи кнопок, якщо враховані елементи вміщаються. Зовнішні відступи зберігаються. За перетину після розміщення резервування скасовується та вибирається вільне місце."

- reserveGap: 8
  $name: Reserved space gap
  $name:uk-UA: Проміжок після блока
  $description: "Gap after the reserved widget area, from 0 to 100 logical pixels. The effective minimum is 6 logical pixels."
  $description:uk-UA: "Проміжок після зарезервованої області, від 0 до 100 логічних пікселів. Фактичний мінімум - 6 логічних пікселів."

- updateInterval: 1
  $name: Update interval
  $name:uk-UA: Інтервал оновлення
  $description: "Metric refresh interval, from 1 to 10 seconds. One second is recommended for quick monitoring; a longer interval reduces wakeups."
  $description:uk-UA: "Інтервал від 1 до 10 секунд. Для оперативного моніторингу рекомендована 1 секунда; більший інтервал зменшує кількість оновлень."

- historySeconds: 60
  $name: Graph history
  $name:uk-UA: Історія графіків
  $description: "CPU and GPU graph window, from 15 to 180 seconds. It is sampled at the configured update interval."
  $description:uk-UA: "Проміжок історії графіків CPU і GPU від 15 до 180 секунд. Дані додаються із заданим інтервалом оновлення."

- showNetwork: false
  $name: Show network speed
  $name:uk-UA: Показувати швидкість мережі
  $description: "Adds download and upload rates after RAM/VRAM. The widget grows by the measured width of this column, in addition to Widget width."
  $description:uk-UA: "Додає швидкість завантаження та вивантаження після RAM/VRAM. Віджет розширюється на виміряну ширину цієї колонки понад Ширину блока."

- networkUnit: bytes
  $name: Network speed unit
  $name:uk-UA: Одиниця швидкості мережі
  $description: "Bytes use 1024-based KB/s, MB/s and GB/s. Bits use 1000-based Kbps, Mbps and Gbps."
  $description:uk-UA: "Байти використовують KB/s, MB/s і GB/s з основою 1024. Біти використовують Kbps, Mbps і Gbps з основою 1000."
  $options:
  - bytes: Bytes per second (MB/s)
  - bits: Bits per second (Mbps)
  $options:uk-UA:
  - bytes: Байти за секунду (MB/s)
  - bits: Біти за секунду (Mbps)

- fontSize: 11
  $name: Font size
  $name:uk-UA: Розмір тексту
  $description: "From 9 to 13 pixels."
  $description:uk-UA: "Від 9 до 13 пікселів."

- fontFamily: "Segoe UI Variable Text"
  $name: Font family
  $name:uk-UA: Шрифт
  $description: "Installed Windows font-family name. The default is tuned for the compact taskbar layout."
  $description:uk-UA: "Назва встановленого у Windows шрифту. Стандартний шрифт підібраний для компактного блока на панелі."

- textColor: ""
  $name: Text color
  $name:uk-UA: Колір тексту
  $description: "#RRGGBB or #AARRGGBB. Leave empty to use the system color. Used when adaptive colors are disabled."
  $description:uk-UA: "#RRGGBB або #AARRGGBB. Порожнє значення використовує системний колір. Застосовується, коли адаптивні кольори вимкнені."

- adaptiveColors: true
  $name: Adapt colors to the taskbar theme
  $name:uk-UA: Адаптувати кольори до теми панелі
  $description: "Automatically uses contrasting light, dark or Windows high-contrast colors for text, graphs and alerts. Disable to use the manual colors below exactly."
  $description:uk-UA: "Автоматично добирає контрастні кольори тексту, графіків і попереджень для світлої, темної або висококонтрастної теми Windows. Вимкніть, щоб точно використовувати ручні кольори нижче."

- graphColor: "#78A8FF"
  $name: Graph and bar color
  $name:uk-UA: Колір графіків і смуг
  $description: "#RRGGBB or #AARRGGBB accent for CPU/GPU history and memory capacity bars. Used when adaptive colors are disabled. Invalid values use the default color."
  $description:uk-UA: "Акцент #RRGGBB або #AARRGGBB для історії CPU/GPU та смуг памяті. Застосовується, коли адаптивні кольори вимкнені. Для некоректного значення використовується стандартний колір."

- warningColor: "#FFFFB900"
  $name: Warning color
  $name:uk-UA: Колір попередження
  $description: "#RRGGBB or #AARRGGBB. Used when adaptive colors are disabled. Invalid values use the default color."
  $description:uk-UA: "#RRGGBB або #AARRGGBB. Застосовується, коли адаптивні кольори вимкнені. Для некоректного значення використовується стандартний колір."

- criticalColor: "#FFFF6B6B"
  $name: Critical color
  $name:uk-UA: Критичний колір
  $description: "#RRGGBB or #AARRGGBB. Used when adaptive colors are disabled. Invalid values use the default color."
  $description:uk-UA: "#RRGGBB або #AARRGGBB. Застосовується, коли адаптивні кольори вимкнені. Для некоректного значення використовується стандартний колір."

- textOpacity: 96
  $name: Text opacity
  $name:uk-UA: Прозорість тексту
  $description: "From 0 to 100 percent. Metric labels are intentionally slightly dimmer; Windows high-contrast mode keeps important content fully visible."
  $description:uk-UA: "Від 0 до 100 відсотків. Підписи показуються трохи тьмяніше; у висококонтрастному режимі важливі значення залишаються повністю видимими."

- cpuWarningTemp: 75
  $name: CPU temperature warning
  $name:uk-UA: Попередження температури CPU
  $description: "From 40 to 95 degrees Celsius."
  $description:uk-UA: "Від 40 до 95 градусів Цельсія."

- cpuCriticalTemp: 85
  $name: CPU critical temperature
  $name:uk-UA: Критична температура CPU
  $description: "From one degree above the warning threshold to 105 degrees Celsius."
  $description:uk-UA: "Від одного градуса вище порога попередження до 105 градусів Цельсія."

- gpuWarningTemp: 80
  $name: GPU temperature warning
  $name:uk-UA: Попередження температури GPU
  $description: "From 40 to 105 degrees Celsius."
  $description:uk-UA: "Від 40 до 105 градусів Цельсія."

- gpuCriticalTemp: 90
  $name: GPU critical temperature
  $name:uk-UA: Критична температура GPU
  $description: "From one degree above the warning threshold to 115 degrees Celsius."
  $description:uk-UA: "Від одного градуса вище порога попередження до 115 градусів Цельсія."

- memoryWarningPercent: 80
  $name: Memory usage warning
  $name:uk-UA: Попередження заповнення памяті
  $description: "From 50 to 98 percent."
  $description:uk-UA: "Від 50 до 98 відсотків."

- memoryCriticalPercent: 90
  $name: Critical memory usage
  $name:uk-UA: Критичне заповнення памяті
  $description: "From one percent above the warning threshold to 100 percent."
  $description:uk-UA: "Від одного відсотка вище порога попередження до 100 відсотків."

- gpuAdapter: ""
  $name: GPU adapter filter
  $name:uk-UA: Відеокарта
  $description: "Optional partial Windows adapter name for multi-GPU systems. Empty selects the adapter with the most dedicated VRAM. GPU usage, VRAM and the automatic choice of a temperature sensor follow this adapter."
  $description:uk-UA: "Необов'язкова частина назви адаптера Windows для систем із кількома GPU. Порожнє значення вибирає адаптер з найбільшим обсягом VRAM. Навантаження, VRAM і автоматичний вибір датчика температури прив'язані до цього адаптера."

- gpuMemoryMode: auto
  $name: GPU memory type
  $name:uk-UA: Тип пам'яті GPU
  $description: "Automatic uses shared GPU memory for an integrated adapter and dedicated VRAM for a discrete adapter. The explicit modes override automatic detection."
  $description:uk-UA: "Автоматичний режим використовує спільну GPU-пам'ять для інтегрованого адаптера і виділену VRAM для дискретного. Явний режим перевизначає автоматичне визначення."
  $options:
  - auto: Automatic
  - dedicated: Dedicated VRAM
  - shared: Shared GPU memory
  $options:uk-UA:
  - auto: Автоматично
  - dedicated: Виділена VRAM
  - shared: Спільна GPU-пам'ять

- memoryDecimals: vram
  $name: Memory decimals
  $name:uk-UA: Десяткові знаки пам'яті
  $description: "How used and total memory are written. Windows does not count the part of RAM reserved for hardware, so a computer with 32 GB can report 31.8. Sizes under 4 GiB keep their decimals in every mode."
  $description:uk-UA: "Як показувати зайняту й загальну пам'ять. Windows не враховує частину RAM, зарезервовану для обладнання, тому комп'ютер із 32 ГБ може повідомляти 31.8. Обсяги до 4 ГіБ зберігають десяткові знаки в кожному режимі."
  $options:
  - vram: Exact VRAM total, rounded RAM total (12.4/32G, 2.3/15.7G)
  - both: Exact RAM and VRAM totals (12.4/31.8G, 2.3/15.7G)
  - none: Whole numbers only (12/32G, 2/16G)
  $options:uk-UA:
  - vram: Точний обсяг VRAM, округлений обсяг RAM (12.4/32G, 2.3/15.7G)
  - both: Точні обсяги RAM і VRAM (12.4/31.8G, 2.3/15.7G)
  - none: Лише цілі числа (12/32G, 2/16G)

- temperatureSource: auto
  $name: Temperature source
  $name:uk-UA: Джерело температури
  $description: "Automatic is recommended. It reads HWiNFO first. A missing GPU temperature then comes from Windows or LibreHardwareMonitor, a missing CPU temperature from LibreHardwareMonitor, Core Temp or Windows thermal zones. Every other choice reads only the source it names. Core Temp has no GPU temperature, so that field shows --°C. Disabled hides both temperature fields and frees their space. The Details page explains how to set up each program."
  $description:uk-UA: "Рекомендовано Автоматично. Спочатку мод читає HWiNFO. Якщо немає температури GPU, він бере її з Windows або LibreHardwareMonitor, а температуру CPU - з LibreHardwareMonitor, Core Temp або термозон Windows. Кожен інший варіант читає лише вказане джерело. Core Temp не має температури GPU, тому в її полі буде --°C. Вимкнено приховує обидва поля температури та звільняє їхнє місце. Як налаштувати кожну програму, описано на сторінці Деталі."
  $options:
  - auto: Automatic
  - hwinfoAuto: HWiNFO automatic
  - sharedMemory: HWiNFO Shared Memory
  - gadgetRegistry: HWiNFO Gadget Registry
  - libreHardwareMonitor: LibreHardwareMonitor
  - coreTemp: Core Temp (CPU only)
  - windowsNative: Windows native (ACPI CPU + D3DKMT GPU)
  - disabled: Disabled
  $options:uk-UA:
  - auto: Автоматично
  - hwinfoAuto: HWiNFO автоматично
  - sharedMemory: HWiNFO Shared Memory
  - gadgetRegistry: HWiNFO Gadget Registry
  - libreHardwareMonitor: LibreHardwareMonitor
  - coreTemp: Core Temp (лише CPU)
  - windowsNative: Системні датчики Windows (ACPI CPU + D3DKMT GPU)
  - disabled: Вимкнено

- libreHardwareMonitorPort: 8085
  $name: LibreHardwareMonitor port
  $name:uk-UA: Порт LibreHardwareMonitor
  $description: "Port of the web server in LibreHardwareMonitor, from 1 to 65535. Change it only if you changed it there. The mod connects only to this computer. An invalid number means 8085."
  $description:uk-UA: "Порт вебсервера LibreHardwareMonitor, від 1 до 65535. Змінюйте його, лише якщо змінили порт у самій програмі. Мод підключається тільки до цього комп'ютера. Якщо число некоректне, використовується 8085."

- windowsThermalZoneFilter: ""
  $name: Windows thermal zone filter
  $name:uk-UA: Фільтр системної термозони Windows
  $description: "Optional partial PDH instance name. Empty uses every valid ACPI thermal zone. Applies to the CPU part of Windows native temperature collection."
  $description:uk-UA: "Необов'язкова частина назви екземпляра PDH. Порожнє значення використовує всі коректні термозони ACPI. Застосовується до CPU у системному режимі Windows."

- windowsThermalZoneAggregation: average
  $name: Windows thermal zone aggregation
  $name:uk-UA: Об'єднання системних термозон Windows
  $description: "Average matches Taskbar Clock Customization. Hottest is safer for alert-oriented monitoring."
  $description:uk-UA: "Середня відповідає Taskbar Clock Customization. Найгарячіша краще підходить для моніторингу попереджень."
  $options:
  - average: Average
  - hottest: Hottest
  $options:uk-UA:
  - average: Середня
  - hottest: Найгарячіша

- cpuTempSensor: ""
  $name: CPU temperature sensor filter
  $name:uk-UA: Датчик температури CPU
  $description: "Optional partial HWiNFO or LibreHardwareMonitor sensor name. Empty automatically selects CPU (Tctl/Tdie), CPU Die, or CPU Package. Set this only when automatic selection chooses the wrong sensor. The filter is not used for Core Temp and Windows."
  $description:uk-UA: "Необов'язкова частина назви датчика HWiNFO або LibreHardwareMonitor. Порожнє значення автоматично вибирає CPU (Tctl/Tdie), CPU Die або CPU Package. Заповнюйте лише коли автоматично вибрано не той датчик. Для Core Temp і Windows фільтр не використовується."

- gpuTempSensor: ""
  $name: GPU temperature sensor filter
  $name:uk-UA: Датчик температури GPU
  $description: "Optional partial HWiNFO or LibreHardwareMonitor sensor name. Empty automatically selects the GPU temperature of the selected Windows adapter. Set this only when automatic selection chooses the wrong sensor or two identical cards have to be told apart: LibreHardwareMonitor also accepts an identifier such as gpu-nvidia/1."
  $description:uk-UA: "Необов'язкова частина назви датчика HWiNFO або LibreHardwareMonitor. Порожнє значення автоматично вибирає температуру GPU вибраного адаптера Windows. Заповнюйте, лише коли автоматично вибрано не той датчик або треба розрізнити дві однакові відеокарти: для LibreHardwareMonitor підходить і ідентифікатор, наприклад gpu-nvidia/1."
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <dxgi.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <windows.h>
#include <appmodel.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <objidl.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <shlobj.h>
#include <winioctl.h>
#include <winternl.h>
// Keep Winsock definitions before IP Helper; the Windhawk headers depend on it.
#include <winsock2.h>
#include <ws2ipdef.h>
#include <iphlpapi.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <charconv>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <deque>
#include <exception>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <limits>
#include <list>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>

using namespace winrt;
using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::UI;
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Media;
using XamlPath = winrt::Windows::UI::Xaml::Shapes::Path;
using XamlRectangle = winrt::Windows::UI::Xaml::Shapes::Rectangle;

namespace {

constexpr wchar_t kWidgetName[] = L"WindhawkTaskbarSystemInfo";
constexpr double kWidgetHeight = 38.0;
constexpr double kRowHeight = 18.0;
constexpr double kRowGap = 2.0;
constexpr double kColumnGap = 14.0;
constexpr double kWidgetSidePadding = 6.0;
constexpr double kTaskbarClearance = 6.0;
constexpr double kMetricLabelWidth = 28.0;
constexpr double kMetricUsageWidth = 34.0;
constexpr double kMetricTempWidth = 40.0;
constexpr double kGraphLeftGap = 6.0;
constexpr double kMemoryLabelWidth = 43.0;
constexpr double kMemoryPercentWidth = 38.0;
constexpr double kGraphHeight = 12.0;
constexpr double kGiB = 1024.0 * 1024.0 * 1024.0;
constexpr auto kGadgetRegistryRescanInterval = std::chrono::seconds(30);
constexpr auto kSharedMemoryRescanInterval = std::chrono::seconds(60);
constexpr auto kHwInfoUnavailableRetryInterval = std::chrono::seconds(5);
constexpr wchar_t kDefaultGraphColor[] = L"#78A8FF";
constexpr wchar_t kDefaultWarningColor[] = L"#FFFFB900";
constexpr wchar_t kDefaultCriticalColor[] = L"#FFFF6B6B";
constexpr wchar_t kLightGraphColor[] = L"#FF005FB8";
constexpr wchar_t kLightWarningColor[] = L"#FF8A4B00";
constexpr wchar_t kLightCriticalColor[] = L"#FFC42B1C";
// The size of an answer grows with the number of sensors; a large workstation
// stays well below one megabyte.
constexpr size_t kLhmMaximumResponseBytes = 4 * 1024 * 1024;
constexpr size_t kLhmMaximumHeadBytes = 16 * 1024;
constexpr size_t kLhmMaximumNodes = 32768;
constexpr size_t kLhmMaximumTemperatures = 1024;
constexpr size_t kLhmMaximumTextBytes = 512;  // Of one name, value or key.
constexpr unsigned kLhmMaximumJsonDepth = 64;
constexpr int kDefaultLhmPort = 8085;
// A reading is requested this long before the sample that shows it.
constexpr auto kLhmRequestLead = std::chrono::milliseconds(500);
constexpr auto kLhmRequestTimeout = std::chrono::seconds(3);
constexpr uint32_t kHwInfoSignature = 0x53695748;  // "HWiS"
constexpr uint32_t kHwInfoTemperatureType = 1;

enum class TemperatureSource {
    Auto,
    HwInfoAuto,
    SharedMemory,
    GadgetRegistry,
    LibreHardwareMonitor,
    CoreTemp,
    WindowsNative,
    Disabled,
};

enum class ThermalZoneAggregation {
    Average,
    Hottest,
};

// Which memory totals keep a fraction; None also rounds the used amount.
enum class MemoryDecimals {
    Vram,
    Both,
    None,
};

enum class GpuMemoryMode {
    Auto,
    Dedicated,
    Shared,
};

enum class TemperatureProvider {
    None,
    HwInfoSharedMemory,
    HwInfoGadgetRegistry,
    CoreTempSharedMemory,
    LibreHardwareMonitor,
    WindowsD3dkmt,
    WindowsThermalZones,
};

enum class WidgetLayoutMode { Full, NoGraphs, CompactTwoRows, CompactOneRow };

struct ModSettings {
    std::wstring moveHotkey;
    std::wstring fontFamily;
    std::wstring textColor;
    std::wstring graphColor;
    std::wstring warningColor;
    std::wstring criticalColor;
    std::wstring gpuAdapter;
    std::wstring cpuTempSensor;
    std::wstring gpuTempSensor;
    std::wstring windowsThermalZoneFilter;
    TemperatureSource temperatureSource = TemperatureSource::Auto;
    ThermalZoneAggregation windowsThermalZoneAggregation =
        ThermalZoneAggregation::Average;
    GpuMemoryMode gpuMemoryMode = GpuMemoryMode::Auto;
    MemoryDecimals memoryDecimals = MemoryDecimals::Vram;
    int width = 410;
    int leftOffset = 10;
    int monitor = 1;
    int lhmPort = kDefaultLhmPort;
    bool adaptiveColors = true;
    bool reserveSpace = false;
    bool showNetwork = false;
    bool allMonitors = false;
    bool networkBits = false;
    bool detailsPanel = false;
    bool panelBackground = true;
    WidgetLayoutMode preferredLayout = WidgetLayoutMode::Full;
    bool showCpuGraph = true, showGpuGraph = true;
    int reserveGap = 8;
    int updateInterval = 1;
    int historySeconds = 60;
    int fontSize = 11;
    int textOpacity = 96;
    int cpuWarningTemp = 75;
    int cpuCriticalTemp = 85;
    int gpuWarningTemp = 80;
    int gpuCriticalTemp = 90;
    int memoryWarningPercent = 80;
    int memoryCriticalPercent = 90;
};

std::shared_ptr<const ModSettings> g_settings{
    std::make_shared<ModSettings>()};
std::mutex g_settingsMutex;
std::atomic<bool> g_unloading;
std::atomic<bool> g_uiTornDown;
std::atomic<bool> g_taskbarViewDllLoaded;
std::atomic<bool> g_taskbarViewHookAttempted;
std::atomic<HWND> g_taskbarWindow{nullptr};
std::atomic<DWORD> g_taskbarThreadId{0};
std::atomic<bool> g_placementApplyPending{false};
std::atomic<bool> g_taskbarUiResourcesRegistered{false};
std::atomic<HWND> g_notificationWindow{nullptr};
std::atomic<UINT> g_taskbarRefreshMessage{0};
bool g_refreshInProgress = false;
std::mutex g_placementRetryWorkerMutex;
std::atomic<bool> g_stopPlacementRetryWorker{false};
std::atomic<bool> g_placementRetryWorkerRunning{false};
// Seconds the worker waits after a failed attempt; 0 while it is not running.
std::atomic<uint32_t> g_placementRetryWorkerSeconds{0};
HANDLE g_placementRetryWakeEvent = nullptr;
[[clang::no_destroy]] std::optional<std::thread> g_placementRetryWorker;

[[clang::no_destroy]] Grid g_widget{nullptr};
[[clang::no_destroy]] Grid g_widgetHost{nullptr};
event_token g_rootSizeChangedToken{};
event_token g_rootLayoutUpdatedToken{};
[[clang::no_destroy]] Grid g_rootGrid{nullptr};
[[clang::no_destroy]] FrameworkElement g_taskItemsRepeater{nullptr};
bool g_applyingTaskbarPlacement = false;
HWND g_placementControlWindow = nullptr;
bool g_geometryQueued = false;
bool g_reservationRejected = false;
bool g_rejectionNeedsBaseline = false;
std::atomic<double> g_previousPlacementLeft{0.0};
uint64_t g_layoutRevision = 0;
uint64_t g_reservationRevision = 0;
bool g_reservationAwaitingLayout = false;
void QueueTaskbarPlacement();
void EnsurePlacementControl(const ModSettings& settings);
void RemovePlacementControl();
void CancelMoveEditor();
void InvalidateMonitorKeys();
std::wstring MonitorKey(HWND window);
struct WidgetPanel;
WidgetPanel* g_widgetPanel = nullptr;  // The main widget's; its UI thread only.
bool SyncPanel(WidgetPanel*& panel,
               HWND window,
               Grid host,
               const ModSettings& settings);
bool DetachPanel(WidgetPanel*& panel, bool xamlIsGone = false);
void AbandonPanel(WidgetPanel*& panel);
void CloseOpenPanel();
std::optional<HWND> DraggedTaskbarWindow();
double PreferredTaskbarLeft(HWND window, double width, const ModSettings& settings);
std::optional<double> SavedTaskbarFraction(HWND window);
double g_reservedMargin = 0.0;
std::optional<double> g_lastAppliedRepeaterMarginLeft;
double g_memoryBarWidth = 120.0;
[[clang::no_destroy]] DispatcherTimer g_timer{nullptr};
event_token g_timerToken{};
event_token g_actualThemeChangedToken{};
HWND g_lastFailedPlacementTarget = nullptr;
bool g_hasFailedPlacementTarget = false;
std::chrono::steady_clock::time_point g_nextPlacementRetry{};
uint32_t g_placementFailures = 0;
bool g_placementIsFallback = false;
bool g_placementLocationUnknown = false;
// A frame can wait to load on one thread while a taskbar goes on another.
struct LoadedRevoker {
    FrameworkElement::Loaded_revoker revoker;
    DWORD threadId = GetCurrentThreadId();
};
std::mutex g_loadedRevokersMutex;
[[clang::no_destroy]]
std::optional<std::list<LoadedRevoker>> g_loadedRevokers{std::in_place};

[[clang::no_destroy]] TextBlock g_cpuLabel{nullptr};
[[clang::no_destroy]] TextBlock g_cpuUsageText{nullptr};
[[clang::no_destroy]] TextBlock g_cpuTempText{nullptr};
[[clang::no_destroy]] TextBlock g_gpuLabel{nullptr};
[[clang::no_destroy]] TextBlock g_gpuUsageText{nullptr};
[[clang::no_destroy]] TextBlock g_gpuTempText{nullptr};
[[clang::no_destroy]] TextBlock g_ramLabel{nullptr};
[[clang::no_destroy]] TextBlock g_ramPercentText{nullptr};
[[clang::no_destroy]] TextBlock g_ramCapacityText{nullptr};
[[clang::no_destroy]] TextBlock g_vramLabel{nullptr};
[[clang::no_destroy]] TextBlock g_vramPercentText{nullptr};
[[clang::no_destroy]] TextBlock g_vramCapacityText{nullptr};
[[clang::no_destroy]] TextBlock g_netDownLabel{nullptr};
[[clang::no_destroy]] TextBlock g_netDownText{nullptr};
[[clang::no_destroy]] TextBlock g_netUpLabel{nullptr};
[[clang::no_destroy]] TextBlock g_netUpText{nullptr};
[[clang::no_destroy]] XamlPath g_cpuGraph{nullptr};
[[clang::no_destroy]] XamlPath g_gpuGraph{nullptr};
[[clang::no_destroy]] XamlRectangle g_ramTrack{nullptr};
[[clang::no_destroy]] XamlRectangle g_ramFill{nullptr};
[[clang::no_destroy]] XamlRectangle g_vramTrack{nullptr};
[[clang::no_destroy]] XamlRectangle g_vramFill{nullptr};
// All four rows keep their controls when the layout changes.
[[clang::no_destroy]] std::array<Grid, 4> g_metricRows{nullptr, nullptr, nullptr, nullptr};
[[clang::no_destroy]] std::array<Grid, 2> g_netRows{nullptr,
                                                    nullptr};  // Down, up.
[[clang::no_destroy]] SolidColorBrush g_textBrush{nullptr};
[[clang::no_destroy]] SolidColorBrush g_graphBrush{nullptr};
[[clang::no_destroy]] SolidColorBrush g_warningBrush{nullptr};
[[clang::no_destroy]] SolidColorBrush g_criticalBrush{nullptr};
ElementTheme g_cachedWidgetTheme = ElementTheme::Default;
bool g_themeBrushesInitialized = false;
bool g_cachedHighContrast = false;
COLORREF g_cachedHighlightColor = CLR_INVALID;
COLORREF g_cachedHotlightColor = CLR_INVALID;
COLORREF g_cachedWindowTextColor = CLR_INVALID;

using SampleTime = std::chrono::steady_clock::time_point;

struct HistorySample {
    SampleTime time;
    std::optional<double> value;
};

std::deque<HistorySample> g_cpuHistory;
std::deque<HistorySample> g_gpuHistory;
int g_historyInterval = 0;
int g_historyWindow = 0;

PDH_HQUERY g_pdhQuery = nullptr;  // GPU-only: recovery must not reset CPU counters.
PDH_HQUERY g_cpuPdhQuery = nullptr;
std::chrono::steady_clock::time_point g_nextCpuPdhCounterRetry{};
PDH_HCOUNTER g_cpuUtilityCounter = nullptr;
PDH_HCOUNTER g_cpuPerformanceCounter = nullptr;  // For the details panel.
PDH_HCOUNTER g_gpuCounter = nullptr;
PDH_HCOUNTER g_vramCounter = nullptr;
PDH_HCOUNTER g_sharedVramCounter = nullptr;
PDH_HCOUNTER g_processVramCounter = nullptr;  // While a details panel is open.
PDH_HCOUNTER g_thermalZoneCounter = nullptr;
std::chrono::steady_clock::time_point g_nextPdhCounterRetry{};
std::chrono::steady_clock::time_point g_nextPdhRecovery{};
uint32_t g_consecutivePdhReadFailures = 0;
uint32_t g_consecutiveInvalidGpuSamples = 0;
struct GpuEngineRecoveryProbe {
    PDH_HQUERY query = nullptr;
    PDH_HCOUNTER counter = nullptr;
    LUID adapterLuid{};
    std::chrono::steady_clock::time_point nextSample{};
};
GpuEngineRecoveryProbe g_gpuEngineRecoveryProbe;
bool g_hwInfoInvalidUnitLogged = false;
bool g_hwInfoLayoutRejectedLogged = false;
std::atomic<bool> g_hwInfoGpuAdapterMismatchLogged{false};

struct HwInfoGadgetReadingIdentity {
    std::wstring sensor;
    std::wstring label;
    bool operator==(const HwInfoGadgetReadingIdentity&) const = default;
};

struct HwInfoGadgetRegistryCache {
    std::optional<int> cpuIndex;
    std::optional<int> gpuIndex;
    std::optional<HwInfoGadgetReadingIdentity> cpuIdentity;
    std::optional<HwInfoGadgetReadingIdentity> gpuIdentity;
    unsigned fastRescans = 0;
    std::chrono::steady_clock::time_point nextFullScan{};
    std::wstring cpuFilter;
    std::wstring gpuFilter;
    std::wstring gpuAdapter;
    uint64_t lastWriteTime = 0;
    SampleTime lastWriteChange{};
};

HwInfoGadgetRegistryCache g_hwInfoGadgetRegistryCache;

struct MetricsSnapshot {
    SampleTime capturedAt{};
    double cpu = 0.0;
    bool cpuAvailable = false;
    double ram = 0.0;
    double ramUsedGb = 0.0;
    double ramTotalGb = 0.0;
    bool ramAvailable = false;
    double gpu = 0.0;
    bool gpuAvailable = false;
    double vram = 0.0;
    double vramUsedGb = 0.0;
    double vramTotalGb = 0.0;
    bool vramAvailable = false;
    double netDownBytes = 0.0;  // Per second.
    double netUpBytes = 0.0;
    bool netAvailable = false;
    std::optional<double> cpuTemp;
    std::optional<double> gpuTemp;
    double gpuFanRpm = 0.0;  // 0 while unknown.
    TemperatureProvider cpuTempProvider = TemperatureProvider::None;
    TemperatureProvider gpuTempProvider = TemperatureProvider::None;
};

std::mutex g_metricsMutex;
struct PublishedMetricsSnapshot {
    uint64_t sequence = 0;
    MetricsSnapshot snapshot;
};
std::deque<PublishedMetricsSnapshot> g_publishedMetrics;
uint64_t g_latestMetricsSequence = 0;
uint64_t g_lastRenderedMetricsSequence = 0;
uint64_t g_widgetVisualRevision = 0;
constexpr size_t kMaximumPublishedMetrics = 256;

std::mutex g_metricsWorkerMutex;
std::atomic<bool> g_stopMetricsWorker{false};
HANDLE g_metricsWorkerWakeEvent = nullptr;
[[clang::no_destroy]] std::optional<std::thread> g_metricsWorker;

// The details panel's data, described where it is collected.
std::atomic<bool> g_panelOpen{false};
// The apps are read while no panel is open, too.
std::atomic<bool> g_panelKept{false};
// Seconds between two readings while it is open: 2 where they take long.
std::atomic<int> g_panelPeriod{1};
void KeepPanelSampler(bool keep);
void WakePanelSampler();
void RecordPanelSample(MetricsSnapshot& snapshot, const ModSettings& settings);
void PreparePanelSources();
void ClosePanelSources();

std::wstring GetStringSetting(PCWSTR name) {
    return WindhawkUtils::StringSetting::make(name).get();
}

std::optional<Color> ParseColor(const std::wstring& value);

WidgetLayoutMode ParsePreferredLayout(const std::wstring& value) {
    if (value == L"noGraphs") return WidgetLayoutMode::NoGraphs;
    if (value == L"compactTwoRows") return WidgetLayoutMode::CompactTwoRows;
    if (value == L"compactOneRow") return WidgetLayoutMode::CompactOneRow;
    return WidgetLayoutMode::Full;
}

TemperatureSource ParseTemperatureSource(const std::wstring& value) {
    if (value == L"hwinfoAuto") {
        return TemperatureSource::HwInfoAuto;
    }
    if (value == L"sharedMemory") {
        return TemperatureSource::SharedMemory;
    }
    if (value == L"gadgetRegistry") {
        return TemperatureSource::GadgetRegistry;
    }
    if (value == L"libreHardwareMonitor") {
        return TemperatureSource::LibreHardwareMonitor;
    }
    if (value == L"coreTemp") {
        return TemperatureSource::CoreTemp;
    }
    if (value == L"windowsNative") {
        return TemperatureSource::WindowsNative;
    }
    if (value == L"disabled") {
        return TemperatureSource::Disabled;
    }
    return TemperatureSource::Auto;
}

int ParseLhmPort(int value) {
    return value >= 1 && value <= 65535 ? value : kDefaultLhmPort;
}

ThermalZoneAggregation ParseThermalZoneAggregation(
    const std::wstring& value) {
    return value == L"hottest" ? ThermalZoneAggregation::Hottest
                                : ThermalZoneAggregation::Average;
}

MemoryDecimals ParseMemoryDecimals(const std::wstring& value) {
    if (value == L"both") {
        return MemoryDecimals::Both;
    }
    if (value == L"none") {
        return MemoryDecimals::None;
    }
    return MemoryDecimals::Vram;
}

GpuMemoryMode ParseGpuMemoryMode(const std::wstring& value) {
    if (value == L"dedicated") {
        return GpuMemoryMode::Dedicated;
    }
    if (value == L"shared") {
        return GpuMemoryMode::Shared;
    }
    return GpuMemoryMode::Auto;
}

void LoadSettings() {
    ModSettings settings;
    settings.moveHotkey = GetStringSetting(L"moveHotkey");
    settings.fontFamily = GetStringSetting(L"fontFamily");
    settings.textColor = GetStringSetting(L"textColor");
    settings.graphColor = GetStringSetting(L"graphColor");
    settings.warningColor = GetStringSetting(L"warningColor");
    settings.criticalColor = GetStringSetting(L"criticalColor");
    settings.gpuAdapter = GetStringSetting(L"gpuAdapter");
    settings.gpuMemoryMode =
        ParseGpuMemoryMode(GetStringSetting(L"gpuMemoryMode"));
    settings.memoryDecimals =
        ParseMemoryDecimals(GetStringSetting(L"memoryDecimals"));
    settings.temperatureSource =
        ParseTemperatureSource(GetStringSetting(L"temperatureSource"));
    settings.lhmPort =
        ParseLhmPort(Wh_GetIntSetting(L"libreHardwareMonitorPort"));
    settings.cpuTempSensor = GetStringSetting(L"cpuTempSensor");
    settings.gpuTempSensor = GetStringSetting(L"gpuTempSensor");
    settings.windowsThermalZoneFilter =
        GetStringSetting(L"windowsThermalZoneFilter");
    settings.windowsThermalZoneAggregation = ParseThermalZoneAggregation(
        GetStringSetting(L"windowsThermalZoneAggregation"));
    settings.width = std::clamp(Wh_GetIntSetting(L"width"), 330, 800);
    settings.preferredLayout =
        ParsePreferredLayout(GetStringSetting(L"preferredLayout"));
    settings.showCpuGraph = Wh_GetIntSetting(L"showCpuGraph") != 0;
    settings.showGpuGraph = Wh_GetIntSetting(L"showGpuGraph") != 0;
    settings.leftOffset = std::max(Wh_GetIntSetting(L"leftOffset"), 0);
    settings.monitor = std::clamp(Wh_GetIntSetting(L"monitor"), 1, 32);
    settings.adaptiveColors = Wh_GetIntSetting(L"adaptiveColors") != 0;
    settings.reserveSpace = Wh_GetIntSetting(L"reserveSpace") != 0;
    settings.reserveGap = std::clamp(Wh_GetIntSetting(L"reserveGap"), 0, 100);
    settings.showNetwork = Wh_GetIntSetting(L"showNetwork") != 0;
    settings.allMonitors = Wh_GetIntSetting(L"allMonitors") != 0;
    settings.networkBits = GetStringSetting(L"networkUnit") == L"bits";
    settings.detailsPanel = Wh_GetIntSetting(L"detailsPanel") != 0;
    settings.panelBackground = Wh_GetIntSetting(L"panelBackground") != 0;
    settings.updateInterval =
        std::clamp(Wh_GetIntSetting(L"updateInterval"), 1, 10);
    settings.historySeconds =
        std::clamp(Wh_GetIntSetting(L"historySeconds"), 15, 180);
    settings.fontSize = std::clamp(Wh_GetIntSetting(L"fontSize"), 9, 13);
    settings.textOpacity =
        std::clamp(Wh_GetIntSetting(L"textOpacity"), 0, 100);
    settings.cpuWarningTemp =
        std::clamp(Wh_GetIntSetting(L"cpuWarningTemp"), 40, 95);
    settings.cpuCriticalTemp = std::clamp(
        Wh_GetIntSetting(L"cpuCriticalTemp"), settings.cpuWarningTemp + 1, 105);
    settings.gpuWarningTemp =
        std::clamp(Wh_GetIntSetting(L"gpuWarningTemp"), 40, 105);
    settings.gpuCriticalTemp = std::clamp(
        Wh_GetIntSetting(L"gpuCriticalTemp"), settings.gpuWarningTemp + 1, 115);
    settings.memoryWarningPercent =
        std::clamp(Wh_GetIntSetting(L"memoryWarningPercent"), 50, 98);
    settings.memoryCriticalPercent =
        std::clamp(Wh_GetIntSetting(L"memoryCriticalPercent"),
                   settings.memoryWarningPercent + 1, 100);

    if (settings.fontFamily.empty()) {
        settings.fontFamily = L"Segoe UI Variable Text";
    }
    if (!settings.textColor.empty() && !ParseColor(settings.textColor)) {
        Wh_Log(L"Invalid text color; using the system color");
        settings.textColor.clear();
    }
    if (!ParseColor(settings.graphColor)) {
        Wh_Log(L"Invalid graph color; using the default");
        settings.graphColor = kDefaultGraphColor;
    }
    if (!ParseColor(settings.warningColor)) {
        Wh_Log(L"Invalid warning color; using the default");
        settings.warningColor = kDefaultWarningColor;
    }
    if (!ParseColor(settings.criticalColor)) {
        Wh_Log(L"Invalid critical color; using the default");
        settings.criticalColor = kDefaultCriticalColor;
    }

    std::lock_guard lock(g_settingsMutex);
    g_settings = std::make_shared<ModSettings>(std::move(settings));
    g_hwInfoGpuAdapterMismatchLogged = false;
}

std::shared_ptr<const ModSettings> CurrentSettings() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings;
}

std::wstring ToLower(std::wstring value) {
    std::transform(value.begin(), value.end(), value.begin(), [](wchar_t ch) {
        return static_cast<wchar_t>(std::towlower(ch));
    });
    return value;
}

bool Contains(const std::wstring& text, const std::wstring& needle) {
    return needle.empty() || text.find(needle) != std::wstring::npos;
}

std::optional<std::wstring> ResolveGpuTemperatureAdapterName(
    const ModSettings& settings);

std::wstring FixedAnsiToWide(const char* value, size_t capacity) {
    size_t length = 0;
    while (length < capacity && value[length]) {
        length++;
    }
    if (!length) {
        return {};
    }

    int wideLength = MultiByteToWideChar(CP_ACP, 0, value,
                                         static_cast<int>(length), nullptr, 0);
    if (wideLength <= 0) {
        return {};
    }

    std::wstring result(wideLength, L'\0');
    MultiByteToWideChar(CP_ACP, 0, value, static_cast<int>(length),
                        result.data(), wideLength);
    return result;
}

int CpuTemperatureScore(const std::wstring& sensorName,
                        const std::wstring& label,
                        const std::wstring& preferred) {
    std::wstring sensor = ToLower(sensorName);
    std::wstring reading = ToLower(label);
    std::wstring combined = sensor + L" " + reading;
    std::wstring preferredLower = ToLower(preferred);

    if (!preferredLower.empty()) {
        return Contains(combined, preferredLower) ? 10000 : -1;
    }

    bool gpuSensor = Contains(sensor, L"gpu") || Contains(sensor, L"nvidia") ||
                     Contains(sensor, L"radeon");
    bool platformSensor = Contains(sensor, L"pch") ||
                          Contains(sensor, L"chipset");
    bool cpuSensor =
        Contains(sensor, L"cpu") || Contains(sensor, L"processor") ||
        Contains(sensor, L"ryzen") || Contains(sensor, L"threadripper") ||
        Contains(sensor, L"epyc") || Contains(sensor, L"xeon") ||
        (Contains(sensor, L"intel") && Contains(sensor, L"core") &&
         !gpuSensor);
    if (!cpuSensor || platformSensor) {
        return -1;
    }

    if (Contains(reading, L"vrm") || Contains(reading, L"ccd") ||
        Contains(reading, L"iod") || Contains(reading, L"soc") ||
        Contains(reading, L"l3 cache")) {
        return -1;
    }

    if (Contains(reading, L"tctl/tdie")) {
        return 1000;
    }
    if (Contains(reading, L"cpu die (average)")) {
        return 950;
    }
    if (Contains(reading, L"cpu package")) {
        return 900;
    }
    if (Contains(reading, L"package temperature")) {
        return 850;
    }
    if (Contains(reading, L"cpu temperature")) {
        return 800;
    }
    if (Contains(reading, L"core temperatures")) {
        return 700;
    }
    if (Contains(reading, L"temperature")) {
        return 400;
    }
    if (Contains(reading, L"tdie")) {
        // Older Ryzen and Threadripper models list Tdie next to Tctl, which
        // some of them raise by 10-27 °C. Prefer the real temperature.
        return 150;
    }

    // Gadget labels follow the selected HWiNFO UI language. A temperature
    // unit check is applied by the registry reader, so a reading that belongs
    // to a recognized CPU sensor remains a safe low-priority fallback even if
    // words such as "temperature" or "package" are localized.
    return 100;
}

std::wstring NormalizeAdapterIdentity(std::wstring value) {
    value = ToLower(std::move(value));
    for (wchar_t& character : value) {
        if (!std::iswalnum(character)) {
            character = L' ';
        }
    }
    std::wstring normalized;
    bool previousSpace = true;
    for (wchar_t character : value) {
        bool space = std::iswspace(character) != 0;
        if (space) {
            if (!previousSpace) {
                normalized.push_back(L' ');
            }
        } else {
            normalized.push_back(character);
        }
        previousSpace = space;
    }
    if (!normalized.empty() && normalized.back() == L' ') {
        normalized.pop_back();
    }

    // Windows adapter names often include trademark markers that HWiNFO omits
    // (for example "Intel(R)" or "Radeon(TM)"). Remove only these standalone
    // tokens so otherwise identical adapter names still match.
    std::wstring filtered;
    size_t start = 0;
    while (start < normalized.size()) {
        size_t end = normalized.find(L' ', start);
        if (end == std::wstring::npos) {
            end = normalized.size();
        }
        std::wstring_view token(normalized.data() + start, end - start);
        if (token != L"r" && token != L"tm") {
            if (!filtered.empty()) {
                filtered.push_back(L' ');
            }
            filtered.append(token);
        }
        start = end + 1;
    }
    return filtered;
}

std::vector<std::wstring> IdentityTokens(const std::wstring& value) {
    std::vector<std::wstring> tokens;
    size_t start = 0;
    while (start < value.size()) {
        size_t end = value.find(L' ', start);
        if (end == std::wstring::npos) {
            end = value.size();
        }
        if (end > start) {
            tokens.emplace_back(value.substr(start, end - start));
        }
        start = end + 1;
    }
    return tokens;
}

bool HasDigit(const std::wstring& value) {
    return std::any_of(value.begin(), value.end(), [](wchar_t character) {
        return std::iswdigit(character) != 0;
    });
}

int GpuAdapterIdentityScore(const std::wstring& sensorName,
                            const std::wstring& adapterName) {
    if (adapterName.empty()) {
        return 0;
    }
    std::wstring sensor = NormalizeAdapterIdentity(sensorName);
    std::wstring adapter = NormalizeAdapterIdentity(adapterName);
    if (adapter.empty()) {
        return 0;
    }
    if (Contains(sensor, adapter)) {
        return 5000;
    }

    auto sensorTokens = IdentityTokens(sensor);
    auto adapterTokens = IdentityTokens(adapter);
    int numericMatches = 0;
    int distinctiveMatches = 0;
    for (const std::wstring& token : adapterTokens) {
        bool matched = std::find(sensorTokens.begin(), sensorTokens.end(),
                                 token) != sensorTokens.end();
        if (!matched) {
            continue;
        }
        if (HasDigit(token)) {
            numericMatches++;
        } else if (token.size() >= 4 && token != L"graphics" &&
                   token != L"radeon" && token != L"geforce" &&
                   token != L"nvidia" && token != L"intel") {
            distinctiveMatches++;
        }
    }
    if (numericMatches) {
        return 4000 + numericMatches * 100 + distinctiveMatches * 10;
    }
    if (distinctiveMatches >= 2) {
        return 3000 + distinctiveMatches * 10;
    }
    return -1;
}

int GpuTemperatureScore(const std::wstring& sensorName,
                        const std::wstring& label,
                        const std::wstring& preferred,
                        const std::optional<std::wstring>& adapterName) {
    std::wstring sensor = ToLower(sensorName);
    std::wstring reading = ToLower(label);
    std::wstring combined = sensor + L" " + reading;
    std::wstring preferredLower = ToLower(preferred);

    if (!preferredLower.empty()) {
        return Contains(combined, preferredLower) ? 10000 : -1;
    }

    if (!adapterName) {
        return -1;
    }

    int adapterScore = GpuAdapterIdentityScore(sensorName, *adapterName);
    if (adapterScore < 0) {
        return -1;
    }

    if (!Contains(sensor, L"gpu") && !Contains(sensor, L"nvidia") &&
        !Contains(sensor, L"radeon")) {
        return -1;
    }

    if (Contains(reading, L"hot spot") || Contains(reading, L"hotspot") ||
        Contains(reading, L"memory") || Contains(reading, L"vram")) {
        return -1;
    }

    if (reading == L"gpu temperature") {
        return adapterScore + 1000;
    }
    if (Contains(reading, L"gpu temperature")) {
        return adapterScore + 950;
    }
    if (Contains(reading, L"gpu core")) {
        return adapterScore + 900;
    }
    if (Contains(reading, L"temperature")) {
        return adapterScore + 500;
    }

    // Prefer the shortest localized label containing the stable GPU acronym.
    // This normally selects labels such as "GPU Temperature" over longer
    // hotspot, junction, or memory-temperature labels.
    if (Contains(reading, L"gpu")) {
        return adapterScore + 400 -
               static_cast<int>(std::min<size_t>(reading.size(), 200));
    }

    // As with CPU readings, the registry path validates the temperature unit
    // before this locale-independent fallback can be selected.
    return adapterScore + 100;
}

struct HwInfoTemperatureDiagnostics {
    bool gpuTemperatureReadingFound = false;
    bool gpuAdapterMatched = false;
};

bool IsGpuTemperatureReadingCandidate(const std::wstring& sensorName,
                                      const std::wstring& label) {
    std::wstring sensor = ToLower(sensorName);
    std::wstring reading = ToLower(label);
    if (!Contains(sensor, L"gpu") && !Contains(sensor, L"nvidia") &&
        !Contains(sensor, L"radeon")) {
        return false;
    }
    return !Contains(reading, L"hot spot") &&
           !Contains(reading, L"hotspot") &&
           !Contains(reading, L"memory") && !Contains(reading, L"vram");
}

void RecordGpuTemperatureDiagnostic(
    HwInfoTemperatureDiagnostics& diagnostics,
    const std::wstring& sensorName,
    const std::wstring& label,
    const std::optional<std::wstring>& adapterName) {
    if (!IsGpuTemperatureReadingCandidate(sensorName, label)) {
        return;
    }
    diagnostics.gpuTemperatureReadingFound = true;
    if (adapterName &&
        GpuAdapterIdentityScore(sensorName, *adapterName) >= 0) {
        diagnostics.gpuAdapterMatched = true;
    }
}

// HWiNFO's published shared-memory layout explicitly uses one-byte packing.
#pragma pack(push, 1)
struct HwInfoHeader {
    uint32_t signature;
    uint32_t version;
    uint32_t revision;
    int64_t pollTime;
    uint32_t sensorOffset;
    uint32_t sensorStride;
    uint32_t sensorCount;
    uint32_t readingOffset;
    uint32_t readingStride;
    uint32_t readingCount;
    uint32_t pollingPeriod;
};

struct HwInfoSensorPrefix {
    uint32_t sensorId;
    uint32_t sensorInstance;
    char originalName[128];
    char userName[128];
};

struct HwInfoReadingPrefix {
    uint32_t readingType;
    uint32_t sensorIndex;
    uint32_t readingId;
    char originalLabel[128];
    char userLabel[128];
    char unit[16];
    double value;
};
#pragma pack(pop)

static_assert(sizeof(HwInfoHeader) == 48);
static_assert(offsetof(HwInfoHeader, pollTime) == 12);
static_assert(offsetof(HwInfoHeader, sensorOffset) == 20);
static_assert(sizeof(HwInfoSensorPrefix) == 264);
static_assert(offsetof(HwInfoReadingPrefix, value) == 284);
static_assert(sizeof(HwInfoReadingPrefix) == 292);

struct HwInfoReadingIdentity {
    uint32_t sensorId;
    uint32_t sensorInstance;
    uint32_t readingId;
    bool operator==(const HwInfoReadingIdentity&) const = default;
};

struct HwInfoSharedMemoryCache {
    std::optional<uint32_t> cpuReadingIndex;
    std::optional<uint32_t> gpuReadingIndex;
    std::optional<HwInfoReadingIdentity> cpuIdentity;
    std::optional<HwInfoReadingIdentity> gpuIdentity;
    unsigned fastRescans = 0;
    std::chrono::steady_clock::time_point nextFullScan{};
    std::wstring cpuFilter;
    std::wstring gpuFilter;
    std::wstring gpuAdapter;
    int64_t lastPollTime = 0;
    SampleTime lastPollChange{};
};

bool HwInfoPublicationIsFresh(const HwInfoHeader& header,
                              HwInfoSharedMemoryCache& cache,
                              int64_t unixSeconds,
                              SampleTime now) {
    // pollTime is a Unix timestamp in whole seconds; pollingPeriod is in ms.
    // Older revisions lack pollingPeriod. Allow three polls plus rounding and
    // scheduling slack, without mistaking an unchanged temperature for a stall.
    auto period = header.revision >= 1 && header.pollingPeriod
                      ? header.pollingPeriod : 2000u;
    auto grace = std::chrono::milliseconds(
        std::max<int64_t>(5000, int64_t{period} * 3 + 2000));
    int64_t graceSeconds = (grace.count() + 999) / 1000;
    if (header.pollTime <= 0 || header.pollTime > unixSeconds + 2 ||
        header.pollTime < unixSeconds - graceSeconds) {
        return false;
    }
    if (cache.lastPollTime != header.pollTime) {
        cache.lastPollTime = header.pollTime;
        cache.lastPollChange = now;
    }
    // The monotonic limit still expires a frozen publication after a clock
    // adjustment makes its wall-clock timestamp appear recent again.
    return now >= cache.lastPollChange && now - cache.lastPollChange <= grace;
}

struct HwInfoRawTemperatureReading {
    uint32_t index = 0;
    HwInfoSensorPrefix sensor{};
    HwInfoReadingPrefix reading{};
};

HwInfoSharedMemoryCache g_hwInfoSharedMemoryCache;

// A short discovery window, not a permanent five-second full-table scan.
std::chrono::seconds HwInfoRescanDelay(bool complete,
                                       unsigned& fastRescans,
                                       std::chrono::seconds regularInterval) {
    if (complete) {
        fastRescans = 0;
        return regularInterval;
    }
    if (fastRescans < 4) {
        ++fastRescans;
        return kHwInfoUnavailableRetryInterval;
    }
    return regularInterval;
}

HwInfoReadingIdentity ReadingIdentity(const HwInfoSensorPrefix& sensor,
                                       const HwInfoReadingPrefix& reading) {
    return {sensor.sensorId, sensor.sensorInstance, reading.readingId};
}

bool IsRangeValid(size_t totalSize,
                  uint32_t offset,
                  uint32_t stride,
                  uint32_t count,
                  size_t minimumStride) {
    if (stride < minimumStride || offset > totalSize) {
        return false;
    }
    size_t remaining = totalSize - offset;
    return count <= remaining / stride;
}

std::optional<double> NormalizeTemperature(double value,
                                           std::wstring unitOrFormattedValue) {
    if (!std::isfinite(value)) {
        return std::nullopt;
    }

    std::wstring unit = ToLower(unitOrFormattedValue);
    unit.erase(std::remove_if(unit.begin(), unit.end(), [](wchar_t character) {
                   return std::iswspace(character) != 0;
               }),
               unit.end());

    bool celsius = Contains(unit, L"\u00B0c") || Contains(unit, L"\u2103") ||
                   unit == L"c" || unit == L"celsius";
    bool fahrenheit =
        Contains(unit, L"\u00B0f") || Contains(unit, L"\u2109") ||
        unit == L"f" || unit == L"fahrenheit";
    if (celsius == fahrenheit) {
        return std::nullopt;
    }

    double celsiusValue =
        fahrenheit ? (value - 32.0) * 5.0 / 9.0 : value;
    if (!std::isfinite(celsiusValue) || celsiusValue < -50.0 ||
        celsiusValue > 200.0) {
        return std::nullopt;
    }
    return celsiusValue;
}

constexpr char HwInfoTemperatureUnit(const char* unit, size_t capacity) {
    char result = 0;
    for (size_t i = 0; i < capacity && unit[i]; i++) {
        char candidate = 0;
        if (unit[i] == 'C' || unit[i] == 'c') {
            candidate = 'C';
        } else if (unit[i] == 'F' || unit[i] == 'f') {
            candidate = 'F';
        }
        if (candidate) {
            if (result && result != candidate) {
                return 0;
            }
            result = candidate;
        }
    }
    return result;
}

constexpr char kHwInfoRawCelsiusUnit[] = {
    static_cast<char>(0xB0), 'C', 0};
constexpr char kHwInfoRawFahrenheitUnit[] = {
    static_cast<char>(0xB0), 'F', 0};
static_assert(HwInfoTemperatureUnit(kHwInfoRawCelsiusUnit,
                                    std::size(kHwInfoRawCelsiusUnit)) == 'C');
static_assert(HwInfoTemperatureUnit(kHwInfoRawFahrenheitUnit,
                                    std::size(kHwInfoRawFahrenheitUnit)) ==
              'F');

std::optional<double> NormalizeHwInfoTemperature(double value,
                                                 const char* unit,
                                                 size_t capacity) {
    // HWiNFO stores a raw single-byte degree sign followed by an ASCII unit
    // letter. Decoding the buffer through CP_ACP corrupts that sequence on
    // DBCS locales, so classify the ASCII letter directly from the bytes.
    char unitLetter = HwInfoTemperatureUnit(unit, capacity);
    if (!unitLetter) {
        return std::nullopt;
    }
    return NormalizeTemperature(value, unitLetter == 'F' ? L"F" : L"C");
}

void ReadHwInfoSharedMemory(MetricsSnapshot& snapshot,
                            const ModSettings& settings,
                            const std::optional<std::wstring>& gpuAdapterName,
                            HwInfoTemperatureDiagnostics& diagnostics) {
    std::wstring gpuAdapter = gpuAdapterName.value_or(L"");
    if (g_hwInfoSharedMemoryCache.cpuFilter != settings.cpuTempSensor ||
        g_hwInfoSharedMemoryCache.gpuFilter != settings.gpuTempSensor ||
        g_hwInfoSharedMemoryCache.gpuAdapter != gpuAdapter) {
        g_hwInfoSharedMemoryCache = {};
        g_hwInfoSharedMemoryCache.cpuFilter = settings.cpuTempSensor;
        g_hwInfoSharedMemoryCache.gpuFilter = settings.gpuTempSensor;
        g_hwInfoSharedMemoryCache.gpuAdapter = std::move(gpuAdapter);
    }

    // HWiNFO waits for this mutex, so it must also be released when copying the
    // tables throws.
    struct Access {
        HANDLE mapping = nullptr;
        HANDLE mutex = nullptr;
        bool mutexOwned = false;
        void* view = nullptr;
        ~Access() { Close(); }
        void Close() {
            if (view) {
                UnmapViewOfFile(view);
            }
            if (mutexOwned) {
                ReleaseMutex(mutex);
            }
            if (mutex) {
                CloseHandle(mutex);
            }
            if (mapping) {
                CloseHandle(mapping);
            }
            mapping = mutex = nullptr;
            mutexOwned = false;
            view = nullptr;
        }
    } access;
    access.mapping = OpenFileMappingW(FILE_MAP_READ, FALSE,
                                      L"Global\\HWiNFO_SENS_SM2");
    if (!access.mapping) {
        return;
    }

    access.mutex = OpenMutexW(SYNCHRONIZE | MUTEX_MODIFY_STATE, FALSE,
                              L"Global\\HWiNFO_SM2_MUTEX");
    if (access.mutex) {
        DWORD waitResult = WaitForSingleObject(access.mutex, 50);
        if (waitResult != WAIT_OBJECT_0 && waitResult != WAIT_ABANDONED) {
            return;
        }
        access.mutexOwned = true;
    }

    access.view = MapViewOfFile(access.mapping, FILE_MAP_READ, 0, 0, 0);
    if (!access.view) {
        return;
    }
    const void* view = access.view;

    std::vector<HwInfoSensorPrefix> sensors;
    std::vector<HwInfoReadingPrefix> readings;
    std::optional<HwInfoRawTemperatureReading> cachedCpuReading;
    std::optional<HwInfoRawTemperatureReading> cachedGpuReading;
    bool fullScanCopied = false;
    std::optional<HwInfoHeader> publicationHeader;
    auto now = std::chrono::steady_clock::now();
    auto unixSeconds = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    MEMORY_BASIC_INFORMATION memoryInfo{};
    if (VirtualQuery(view, &memoryInfo, sizeof(memoryInfo))) {
        size_t viewOffset = static_cast<const uint8_t*>(view) -
                            static_cast<const uint8_t*>(memoryInfo.BaseAddress);
        size_t mappedSize = viewOffset <= memoryInfo.RegionSize
                                ? memoryInfo.RegionSize - viewOffset
                                : 0;
        if (mappedSize >= sizeof(HwInfoHeader)) {
            HwInfoHeader header{};
            std::memcpy(&header, view, sizeof(header));
            bool validLayout = header.signature == kHwInfoSignature &&
                IsRangeValid(mappedSize, header.sensorOffset,
                             header.sensorStride, header.sensorCount,
                             sizeof(HwInfoSensorPrefix)) &&
                IsRangeValid(mappedSize, header.readingOffset,
                             header.readingStride, header.readingCount,
                             sizeof(HwInfoReadingPrefix));
            if (validLayout) g_hwInfoLayoutRejectedLogged = false;
            if (validLayout &&
                HwInfoPublicationIsFresh(header, g_hwInfoSharedMemoryCache,
                                          unixSeconds, now)) {
                const auto* bytes = static_cast<const uint8_t*>(view);
                bool performFullScan =
                    g_hwInfoSharedMemoryCache.nextFullScan ==
                        std::chrono::steady_clock::time_point{} ||
                    now >= g_hwInfoSharedMemoryCache.nextFullScan;

                auto copyCachedReading =
                    [&](std::optional<uint32_t>& cachedIndex,
                        const std::optional<HwInfoReadingIdentity>& identity,
                        std::optional<HwInfoRawTemperatureReading>& output) {
                        if (!cachedIndex || performFullScan) {
                            return;
                        }
                        if (*cachedIndex >= header.readingCount) {
                            cachedIndex.reset();
                            g_hwInfoSharedMemoryCache.nextFullScan = {};
                            performFullScan = true;
                            return;
                        }

                        HwInfoRawTemperatureReading raw{};
                        raw.index = *cachedIndex;
                        const uint8_t* readingAddress =
                            bytes + header.readingOffset +
                            static_cast<size_t>(raw.index) *
                                header.readingStride;
                        std::memcpy(&raw.reading, readingAddress,
                                    sizeof(raw.reading));
                        if (raw.reading.readingType !=
                                kHwInfoTemperatureType ||
                            raw.reading.sensorIndex >= header.sensorCount) {
                            cachedIndex.reset();
                            g_hwInfoSharedMemoryCache.nextFullScan = {};
                            performFullScan = true;
                            return;
                        }
                        const uint8_t* sensorAddress =
                            bytes + header.sensorOffset +
                            static_cast<size_t>(raw.reading.sensorIndex) *
                                header.sensorStride;
                        std::memcpy(&raw.sensor, sensorAddress,
                                    sizeof(raw.sensor));
                        if (!identity ||
                            ReadingIdentity(raw.sensor, raw.reading) != *identity) {
                            cachedIndex.reset();
                            performFullScan = true;
                            return;
                        }
                        output = raw;
                    };

                copyCachedReading(
                    g_hwInfoSharedMemoryCache.cpuReadingIndex,
                    g_hwInfoSharedMemoryCache.cpuIdentity, cachedCpuReading);
                copyCachedReading(
                    g_hwInfoSharedMemoryCache.gpuReadingIndex,
                    g_hwInfoSharedMemoryCache.gpuIdentity, cachedGpuReading);

                if (performFullScan) {
                    cachedCpuReading.reset();
                    cachedGpuReading.reset();
                    sensors.resize(header.sensorCount);
                    readings.resize(header.readingCount);
                    for (uint32_t i = 0; i < header.sensorCount; i++) {
                        const uint8_t* address =
                            bytes + header.sensorOffset +
                            static_cast<size_t>(i) * header.sensorStride;
                        std::memcpy(&sensors[i], address, sizeof(sensors[i]));
                    }
                    for (uint32_t i = 0; i < header.readingCount; i++) {
                        const uint8_t* address =
                            bytes + header.readingOffset +
                            static_cast<size_t>(i) * header.readingStride;
                        std::memcpy(&readings[i], address,
                                    sizeof(readings[i]));
                    }
                    fullScanCopied = true;
                }

                if (!access.mutexOwned) {
                    HwInfoHeader verificationHeader{};
                    std::memcpy(&verificationHeader, view,
                                sizeof(verificationHeader));
                    if (std::memcmp(&header, &verificationHeader,
                                    sizeof(header)) != 0) {
                        sensors.clear();
                        readings.clear();
                        cachedCpuReading.reset();
                        cachedGpuReading.reset();
                        fullScanCopied = false;
                    } else {
                        publicationHeader = header;
                    }
                } else {
                    publicationHeader = header;
                }
            } else if (!validLayout && !g_hwInfoLayoutRejectedLogged) {
                Wh_Log(L"HWiNFO layout rejected: version=%u revision=%u "
                       L"sensors=%u@%u/%u readings=%u@%u/%u",
                       header.version, header.revision, header.sensorCount,
                       header.sensorOffset, header.sensorStride,
                       header.readingCount, header.readingOffset,
                       header.readingStride);
                g_hwInfoLayoutRejectedLogged = true;
            }
        } else if (!g_hwInfoLayoutRejectedLogged) {
            Wh_Log(L"HWiNFO layout rejected: mapping too small (%llu bytes)",
                   static_cast<unsigned long long>(mappedSize));
            g_hwInfoLayoutRejectedLogged = true;
        }
    }

    access.Close();

    unixSeconds = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    if (!publicationHeader ||
        !HwInfoPublicationIsFresh(*publicationHeader, g_hwInfoSharedMemoryCache,
                                  unixSeconds, SampleTime::clock::now())) {
        return;
    }

    bool sawTemperatureReading = false;
    bool sawSupportedTemperatureUnit = false;
    if (fullScanCopied) {
        // The full table is copied only for discovery or periodic refresh.
        // Normal samples below validate and read the two cached records.
        int bestCpuScore = -1;
        int bestGpuScore = -1;
        std::optional<uint32_t> bestCpuIndex;
        std::optional<uint32_t> bestGpuIndex;
        for (uint32_t i = 0; i < readings.size(); i++) {
            const HwInfoReadingPrefix& reading = readings[i];
            if (reading.readingType != kHwInfoTemperatureType ||
                reading.sensorIndex >= sensors.size()) {
                continue;
            }
            sawTemperatureReading = true;

            auto value = NormalizeHwInfoTemperature(
                reading.value, reading.unit, std::size(reading.unit));
            if (!value) {
                continue;
            }
            sawSupportedTemperatureUnit = true;

            const HwInfoSensorPrefix& sensor = sensors[reading.sensorIndex];
            std::wstring sensorName = FixedAnsiToWide(
                sensor.originalName, std::size(sensor.originalName));
            std::wstring label = FixedAnsiToWide(
                reading.originalLabel, std::size(reading.originalLabel));
            RecordGpuTemperatureDiagnostic(diagnostics, sensorName, label,
                                           gpuAdapterName);

            int cpuScore = CpuTemperatureScore(
                sensorName, label, settings.cpuTempSensor);
            if (cpuScore > bestCpuScore) {
                bestCpuScore = cpuScore;
                bestCpuIndex = i;
                snapshot.cpuTemp = *value;
                snapshot.cpuTempProvider =
                    TemperatureProvider::HwInfoSharedMemory;
            }

            int gpuScore = GpuTemperatureScore(
                sensorName, label, settings.gpuTempSensor, gpuAdapterName);
            if (gpuScore > bestGpuScore) {
                bestGpuScore = gpuScore;
                bestGpuIndex = i;
                snapshot.gpuTemp = *value;
                snapshot.gpuTempProvider =
                    TemperatureProvider::HwInfoSharedMemory;
            }
        }

        g_hwInfoSharedMemoryCache.cpuReadingIndex = bestCpuIndex;
        g_hwInfoSharedMemoryCache.gpuReadingIndex = bestGpuIndex;
        auto identityAt = [&](std::optional<uint32_t> index)
            -> std::optional<HwInfoReadingIdentity> {
            if (!index) {
                return std::nullopt;
            }
            const auto& reading = readings[*index];
            return ReadingIdentity(sensors[reading.sensorIndex], reading);
        };
        g_hwInfoSharedMemoryCache.cpuIdentity = identityAt(bestCpuIndex);
        g_hwInfoSharedMemoryCache.gpuIdentity = identityAt(bestGpuIndex);
        g_hwInfoSharedMemoryCache.nextFullScan =
            now + HwInfoRescanDelay(bestCpuIndex && bestGpuIndex,
                                   g_hwInfoSharedMemoryCache.fastRescans,
                                   kSharedMemoryRescanInterval);
    } else {
        auto applyCachedReading =
            [&](const std::optional<HwInfoRawTemperatureReading>& raw,
                std::optional<uint32_t>& cachedIndex, bool cpu) {
                if (!raw) {
                    return;
                }
                sawTemperatureReading = true;

                const HwInfoReadingPrefix& reading = raw->reading;
                std::wstring sensorName = FixedAnsiToWide(
                    raw->sensor.originalName,
                    std::size(raw->sensor.originalName));
                std::wstring label = FixedAnsiToWide(
                    reading.originalLabel,
                    std::size(reading.originalLabel));
                RecordGpuTemperatureDiagnostic(diagnostics, sensorName, label,
                                               gpuAdapterName);
                int score = cpu
                                ? CpuTemperatureScore(
                                      sensorName, label,
                                      settings.cpuTempSensor)
                                : GpuTemperatureScore(
                                      sensorName, label,
                                      settings.gpuTempSensor,
                                      gpuAdapterName);
                if (score < 0) {
                    cachedIndex.reset();
                    g_hwInfoSharedMemoryCache.nextFullScan = {};
                    return;
                }

                auto value = NormalizeHwInfoTemperature(
                    reading.value, reading.unit, std::size(reading.unit));
                if (!value) {
                    cachedIndex.reset();
                    g_hwInfoSharedMemoryCache.nextFullScan = {};
                    return;
                }
                sawSupportedTemperatureUnit = true;

                if (cpu) {
                    snapshot.cpuTemp = *value;
                    snapshot.cpuTempProvider =
                        TemperatureProvider::HwInfoSharedMemory;
                } else {
                    snapshot.gpuTemp = *value;
                    snapshot.gpuTempProvider =
                        TemperatureProvider::HwInfoSharedMemory;
                }
            };

        applyCachedReading(cachedCpuReading,
                           g_hwInfoSharedMemoryCache.cpuReadingIndex,
                           true);
        applyCachedReading(cachedGpuReading,
                           g_hwInfoSharedMemoryCache.gpuReadingIndex,
                           false);
    }

    if (sawTemperatureReading && !sawSupportedTemperatureUnit &&
        !g_hwInfoInvalidUnitLogged) {
        Wh_Log(L"HWiNFO temperature readings use an unsupported unit");
        g_hwInfoInvalidUnitLogged = true;
    }
}

std::optional<std::wstring> ReadRegistryString(HKEY key,
                                                const std::wstring& name) {
    DWORD type = 0;
    DWORD bytes = 0;
    LONG status = RegQueryValueExW(key, name.c_str(), nullptr, &type, nullptr,
                                   &bytes);
    if (status != ERROR_SUCCESS ||
        (type != REG_SZ && type != REG_EXPAND_SZ) || bytes < sizeof(wchar_t)) {
        return std::nullopt;
    }

    std::vector<wchar_t> buffer(bytes / sizeof(wchar_t) + 1, L'\0');
    status = RegQueryValueExW(key, name.c_str(), nullptr, &type,
                              reinterpret_cast<BYTE*>(buffer.data()), &bytes);
    if (status != ERROR_SUCCESS) {
        return std::nullopt;
    }
    return std::wstring(buffer.data());
}

std::optional<double> ParseLocalizedDouble(std::wstring value) {
    std::replace(value.begin(), value.end(), L',', L'.');
    size_t start = value.find_first_not_of(L" \t\r\n");
    if (start == std::wstring::npos) {
        return std::nullopt;
    }
    if (value[start] == L'+') {
        ++start;
    }
    std::string ascii;
    for (size_t i = start; i < value.size() && value[i] <= 127; ++i) {
        ascii.push_back(static_cast<char>(value[i]));
    }
    double result = 0;
    auto parsed = std::from_chars(ascii.data(), ascii.data() + ascii.size(),
                                  result);
    if (parsed.ec != std::errc{} || !std::isfinite(result)) {
        return std::nullopt;
    }
    return result;
}

std::optional<double> NormalizeRegistryTemperature(
    const std::wstring& rawValue,
    const std::wstring& formattedValue) {
    auto value = ParseLocalizedDouble(rawValue);
    if (!value) {
        return std::nullopt;
    }

    return NormalizeTemperature(*value, formattedValue);
}

struct HwInfoGadgetReading {
    std::wstring sensor;
    std::wstring label;
    double value = 0.0;
};

std::vector<int> HwInfoRegistryIndices(HKEY key) {
    std::vector<int> indices;
    // Enumerate existing values instead of stopping at an arbitrary hole in
    // SensorN numbering. This scan only runs on discovery/identity invalidation.
    for (DWORD valueIndex = 0;; ++valueIndex) {
        wchar_t name[64];
        DWORD length = static_cast<DWORD>(std::size(name));
        LSTATUS status = RegEnumValueW(key, valueIndex, name, &length, nullptr,
                                       nullptr, nullptr, nullptr);
        if (status == ERROR_NO_MORE_ITEMS) {
            break;
        }
        if (status == ERROR_MORE_DATA) {
            continue;  // A name this long can't be Sensor + an int index.
        }
        if (status != ERROR_SUCCESS) {
            break;
        }
        std::wstring_view valueName(name, length);
        if (!valueName.starts_with(L"Sensor") || length <= 6) {
            continue;
        }
        std::string digits;
        for (DWORD i = 6; i < length && name[i] >= L'0' && name[i] <= L'9'; ++i) {
            digits.push_back(static_cast<char>(name[i]));
        }
        int index = 0;
        auto parsed = std::from_chars(digits.data(), digits.data() + digits.size(), index);
        if (digits.size() == length - 6 && parsed.ec == std::errc{}) {
            indices.push_back(index);
        }
    }
    std::sort(indices.begin(), indices.end());
    indices.erase(std::unique(indices.begin(), indices.end()), indices.end());
    return indices;
}

std::optional<HwInfoGadgetReading> ReadHwInfoGadgetReading(HKEY key,
                                                           int index) {
    std::wstring suffix = std::to_wstring(index);
    auto sensor = ReadRegistryString(key, L"Sensor" + suffix);
    auto label = ReadRegistryString(key, L"Label" + suffix);
    auto rawValue = ReadRegistryString(key, L"ValueRaw" + suffix);
    auto formattedValue = ReadRegistryString(key, L"Value" + suffix);
    if (!sensor || !label || !rawValue || !formattedValue) {
        return std::nullopt;
    }

    auto value = NormalizeRegistryTemperature(*rawValue, *formattedValue);
    if (!value) {
        return std::nullopt;
    }
    return HwInfoGadgetReading{std::move(*sensor), std::move(*label), *value};
}

uint64_t FileTimeValue(const FILETIME& value);

std::optional<uint64_t> ReadRegistryWriteTime(HKEY key) {
    FILETIME lastWrite{};
    if (RegQueryInfoKeyW(key, nullptr, nullptr, nullptr, nullptr, nullptr,
                        nullptr, nullptr, nullptr, nullptr, nullptr,
                        &lastWrite) != ERROR_SUCCESS) {
        return std::nullopt;
    }
    return FileTimeValue(lastWrite);
}

constexpr auto kGadgetRegistryFreshnessLimit = std::chrono::seconds(60);

bool HwInfoRegistryPublicationIsFresh(uint64_t lastWrite,
                                      uint64_t wallNow,
                                      SampleTime now,
                                      HwInfoGadgetRegistryCache& cache) {
    constexpr uint64_t ticksPerSecond = 10000000;
    constexpr auto maximumAge = kGadgetRegistryFreshnessLimit.count() * ticksPerSecond;
    if (!lastWrite ||
        (lastWrite > wallNow && lastWrite - wallNow > 2 * ticksPerSecond) ||
        (lastWrite <= wallNow && wallNow - lastWrite > maximumAge)) {
        return false;
    }
    if (cache.lastWriteTime != lastWrite) {
        cache.lastWriteTime = lastWrite;
        cache.lastWriteChange = now;
    }
    return now >= cache.lastWriteChange &&
           now - cache.lastWriteChange <= kGadgetRegistryFreshnessLimit;
}

void ReadHwInfoGadgetRegistryValues(HKEY key,
                                    MetricsSnapshot& snapshot,
                                    const ModSettings& settings,
                                    const std::optional<std::wstring>& gpuAdapterName,
                                    HwInfoTemperatureDiagnostics& diagnostics,
                                    SampleTime now) {
    bool needsCpu = !snapshot.cpuTemp;
    bool needsGpu = !snapshot.gpuTemp;
    bool performFullScan =
        g_hwInfoGadgetRegistryCache.nextFullScan ==
            std::chrono::steady_clock::time_point{} ||
        now >= g_hwInfoGadgetRegistryCache.nextFullScan;

    auto readCached =
        [&](std::optional<int>& cachedIndex,
            const std::optional<HwInfoGadgetReadingIdentity>& identity,
            bool cpu, bool needed) {
        if (!needed || !cachedIndex || performFullScan) {
            return;
        }
        auto reading = ReadHwInfoGadgetReading(key, *cachedIndex);
        if (!reading || !identity ||
            HwInfoGadgetReadingIdentity{reading->sensor, reading->label} !=
                *identity) {
            cachedIndex.reset();
            performFullScan = true;
            return;
        }

        RecordGpuTemperatureDiagnostic(diagnostics, reading->sensor,
                                       reading->label, gpuAdapterName);
        int score = cpu ? CpuTemperatureScore(reading->sensor, reading->label,
                                              settings.cpuTempSensor)
                        : GpuTemperatureScore(reading->sensor, reading->label,
                                              settings.gpuTempSensor,
                                              gpuAdapterName);
        if (score < 0) {
            cachedIndex.reset();
            performFullScan = true;
            return;
        }

        if (cpu && !snapshot.cpuTemp) {
            snapshot.cpuTemp = reading->value;
            snapshot.cpuTempProvider =
                TemperatureProvider::HwInfoGadgetRegistry;
        } else if (!cpu && !snapshot.gpuTemp) {
            snapshot.gpuTemp = reading->value;
            snapshot.gpuTempProvider =
                TemperatureProvider::HwInfoGadgetRegistry;
        }
    };

    readCached(g_hwInfoGadgetRegistryCache.cpuIndex,
               g_hwInfoGadgetRegistryCache.cpuIdentity, true, needsCpu);
    readCached(g_hwInfoGadgetRegistryCache.gpuIndex,
               g_hwInfoGadgetRegistryCache.gpuIdentity, false, needsGpu);
    if (!performFullScan) {
        return;
    }

    int bestCpuScore = -1;
    int bestGpuScore = -1;
    std::optional<int> bestCpuIndex;
    std::optional<int> bestGpuIndex;
    std::optional<double> bestCpuValue;
    std::optional<double> bestGpuValue;
    std::optional<HwInfoGadgetReadingIdentity> bestCpuIdentity;
    std::optional<HwInfoGadgetReadingIdentity> bestGpuIdentity;
    for (int i : HwInfoRegistryIndices(key)) {
        std::wstring suffix = std::to_wstring(i);
        auto sensor = ReadRegistryString(key, L"Sensor" + suffix);
        if (!sensor) {
            continue;
        }
        auto label = ReadRegistryString(key, L"Label" + suffix);
        auto rawValue = ReadRegistryString(key, L"ValueRaw" + suffix);
        auto formattedValue = ReadRegistryString(key, L"Value" + suffix);
        if (!label || !rawValue || !formattedValue) {
            continue;
        }
        auto value =
            NormalizeRegistryTemperature(*rawValue, *formattedValue);
        if (!value) {
            continue;
        }
        RecordGpuTemperatureDiagnostic(diagnostics, *sensor, *label,
                                       gpuAdapterName);

        int cpuScore =
            CpuTemperatureScore(*sensor, *label, settings.cpuTempSensor);
        if (cpuScore > bestCpuScore) {
            bestCpuScore = cpuScore;
            bestCpuIndex = i;
            bestCpuValue = *value;
            bestCpuIdentity = HwInfoGadgetReadingIdentity{*sensor, *label};
        }

        int gpuScore =
            GpuTemperatureScore(*sensor, *label, settings.gpuTempSensor,
                                gpuAdapterName);
        if (gpuScore > bestGpuScore) {
            bestGpuScore = gpuScore;
            bestGpuIndex = i;
            bestGpuValue = *value;
            bestGpuIdentity = HwInfoGadgetReadingIdentity{*sensor, *label};
        }
    }

    g_hwInfoGadgetRegistryCache.cpuIndex = bestCpuIndex;
    g_hwInfoGadgetRegistryCache.gpuIndex = bestGpuIndex;
    g_hwInfoGadgetRegistryCache.cpuIdentity = std::move(bestCpuIdentity);
    g_hwInfoGadgetRegistryCache.gpuIdentity = std::move(bestGpuIdentity);
    g_hwInfoGadgetRegistryCache.nextFullScan =
        now + HwInfoRescanDelay((!needsCpu || bestCpuIndex) &&
                                   (!needsGpu || bestGpuIndex),
                               g_hwInfoGadgetRegistryCache.fastRescans,
                               kGadgetRegistryRescanInterval);

    if (!snapshot.cpuTemp && bestCpuValue) {
        snapshot.cpuTemp = *bestCpuValue;
        snapshot.cpuTempProvider = TemperatureProvider::HwInfoGadgetRegistry;
    }
    if (!snapshot.gpuTemp && bestGpuValue) {
        snapshot.gpuTemp = *bestGpuValue;
        snapshot.gpuTempProvider = TemperatureProvider::HwInfoGadgetRegistry;
    }
}

void ReadHwInfoGadgetRegistry(MetricsSnapshot& snapshot,
                              const ModSettings& settings,
                              const std::optional<std::wstring>& gpuAdapterName,
                              HwInfoTemperatureDiagnostics& diagnostics) {
    std::wstring gpuAdapter = gpuAdapterName.value_or(L"");
    if (g_hwInfoGadgetRegistryCache.cpuFilter != settings.cpuTempSensor ||
        g_hwInfoGadgetRegistryCache.gpuFilter != settings.gpuTempSensor ||
        g_hwInfoGadgetRegistryCache.gpuAdapter != gpuAdapter) {
        g_hwInfoGadgetRegistryCache = {};
        g_hwInfoGadgetRegistryCache.cpuFilter = settings.cpuTempSensor;
        g_hwInfoGadgetRegistryCache.gpuFilter = settings.gpuTempSensor;
        g_hwInfoGadgetRegistryCache.gpuAdapter = std::move(gpuAdapter);
    }
    auto now = SampleTime::clock::now();
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\HWiNFO64\\VSB", 0,
                      KEY_QUERY_VALUE, &key) != ERROR_SUCCESS) {
        g_hwInfoGadgetRegistryCache.cpuIndex.reset();
        g_hwInfoGadgetRegistryCache.gpuIndex.reset();
        g_hwInfoGadgetRegistryCache.nextFullScan = now + kHwInfoUnavailableRetryInterval;
        return;
    }
    // Close the key even if building one of the strings throws.
    std::unique_ptr<std::remove_pointer_t<HKEY>, decltype(&RegCloseKey)> owner(
        key, RegCloseKey);
    // Registry has no polling heartbeat: unchanged values may not be rewritten.
    // Bound the last key write's age so retained values cannot stay live forever.
    auto written = ReadRegistryWriteTime(key);
    FILETIME wallNow{};
    GetSystemTimeAsFileTime(&wallNow);
    if (!written || !HwInfoRegistryPublicationIsFresh(
            *written, FileTimeValue(wallNow), now, g_hwInfoGadgetRegistryCache)) {
        return;
    }
    MetricsSnapshot candidate = snapshot;
    auto candidateDiagnostics = diagnostics;
    ReadHwInfoGadgetRegistryValues(key, candidate, settings, gpuAdapterName,
                                    candidateDiagnostics, now);
    auto verifiedWrite = ReadRegistryWriteTime(key);
    owner.reset();
    GetSystemTimeAsFileTime(&wallNow);
    // A concurrent writer can reorder Sensor/Label/Value entries while we read.
    // Discard that attempt and leave any previously supplied SM values intact.
    if (verifiedWrite != written || !HwInfoRegistryPublicationIsFresh(
            *written, FileTimeValue(wallNow), SampleTime::clock::now(),
            g_hwInfoGadgetRegistryCache)) {
        return;
    }
    snapshot = candidate;
    diagnostics = candidateDiagnostics;
}

void ReadWindowsThermalZones(MetricsSnapshot& snapshot,
                             const ModSettings& settings);
void ReadWindowsGpuTemperature(MetricsSnapshot& snapshot,
                               const ModSettings& settings);

// Beginning of the shared memory block described in Core Temp's developer
// documentation. The older and the current mapping share this part.
#pragma pack(push, 1)
struct CoreTempSharedData {
    uint32_t uiLoad[256];
    uint32_t uiTjMax[128];
    uint32_t uiCoreCnt;  // Cores in each processor.
    uint32_t uiCPUCnt;
    float fTemp[256];
    float fVID;
    float fCPUSpeed;
    float fFSBSpeed;
    float fMultiplier;
    char sCPUName[100];
    uint8_t ucFahrenheit;
    uint8_t ucDeltaToTjMax;
};
#pragma pack(pop)
static_assert(sizeof(CoreTempSharedData) == 2686);

struct CoreTempPublication {
    CoreTempSharedData data{};
    SampleTime lastChange{};
};
std::optional<CoreTempPublication> g_coreTempPublication;
constexpr auto kCoreTempPublicationLifetime = std::chrono::seconds(60);

std::optional<double> CoreTempCpuTemperature(const CoreTempSharedData& data) {
    uint64_t coreCount = uint64_t{data.uiCoreCnt} * data.uiCPUCnt;
    if (coreCount == 0 || coreCount > std::size(data.fTemp) ||
        data.uiCPUCnt > std::size(data.uiTjMax) || data.ucFahrenheit > 1 ||
        data.ucDeltaToTjMax > 1) {
        return std::nullopt;
    }

    std::optional<double> hottest;
    bool anyReading = false;
    for (size_t i = 0; i < coreCount; ++i) {
        double value = data.fTemp[i];
        if (!std::isfinite(value) || value < 0.0) {
            continue;
        }
        anyReading |= value > 0.0;
        std::optional<double> celsius;
        if (data.ucDeltaToTjMax) {
            // The value is the distance to TjMax. Without a limit it says
            // nothing about the temperature itself.
            double tjMax = data.uiTjMax[i / data.uiCoreCnt];
            if (tjMax <= 0.0) {
                continue;
            }
            if (data.ucFahrenheit) {
                // Versions before 1.20.1 left TjMax in Celsius. The two ranges
                // do not overlap: 60-125 °C is 140-257 °F.
                if (tjMax > 130.0) {
                    tjMax = (tjMax - 32.0) * 5.0 / 9.0;
                }
                value *= 5.0 / 9.0;
            }
            celsius = NormalizeTemperature(tjMax - value, L"C");
        } else {
            celsius = NormalizeTemperature(value,
                                           data.ucFahrenheit ? L"F" : L"C");
        }
        if (celsius && *celsius > 0.0) {
            hottest = std::max(hottest.value_or(0.0), *celsius);
        }
    }
    // A single zero distance is a core at its limit, but a block with nothing
    // except zeros has not been filled yet.
    return anyReading ? hottest : std::nullopt;
}

std::optional<CoreTempSharedData> CopyCoreTempSharedData(PCWSTR name) {
    HANDLE mapping = OpenFileMappingW(FILE_MAP_READ, FALSE, name);
    if (!mapping) {
        return std::nullopt;
    }
    std::optional<CoreTempSharedData> result;
    if (const void* view = MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0)) {
        MEMORY_BASIC_INFORMATION memoryInfo{};
        if (VirtualQuery(view, &memoryInfo, sizeof(memoryInfo)) &&
            memoryInfo.BaseAddress == view &&
            memoryInfo.RegionSize >= sizeof(CoreTempSharedData)) {
            std::memcpy(&result.emplace(), view, sizeof(CoreTempSharedData));
        }
        UnmapViewOfFile(view);
    }
    CloseHandle(mapping);
    return result;
}

void ReadCoreTempSharedMemory(MetricsSnapshot& snapshot,
                              SampleTime now = SampleTime::clock::now()) {
    // The documented names, current block first. Core Temp creates them in the
    // session of the signed-in user, which is also Explorer's.
    for (PCWSTR name : {L"CoreTempMappingObjectEx", L"CoreTempMappingObject"}) {
        auto data = CopyCoreTempSharedData(name);
        if (!data) {
            continue;
        }
        auto temperature = CoreTempCpuTemperature(*data);
        if (!temperature) {
            continue;
        }
        // The block has no timestamp and stays readable after Core Temp exits
        // while another program holds it. Core loads and clocks keep changing
        // on a live system, so a block that never does is abandoned.
        if (!g_coreTempPublication ||
            std::memcmp(&g_coreTempPublication->data, &*data, sizeof(*data)) !=
                0) {
            g_coreTempPublication = {*data, now};
        }
        if (now - g_coreTempPublication->lastChange <=
            kCoreTempPublicationLifetime) {
            snapshot.cpuTemp = *temperature;
            snapshot.cpuTempProvider =
                TemperatureProvider::CoreTempSharedMemory;
        }
        return;
    }
}

// LibreHardwareMonitor publishes its sensor tree as JSON through a web server
// that the user turns on. The client below runs on its own thread: it talks to
// 127.0.0.1 only, sends one plain GET without credentials, never follows a
// redirect, and gives up on the whole exchange after a fixed time. The metrics
// thread only copies the last good reading.

struct LhmNode {
    std::wstring text;
    std::wstring value;
    std::wstring rawText;
    std::optional<double> rawNumber;
    std::wstring sensorId;
    std::wstring hardwareId;
    std::wstring type;
    std::vector<LhmNode> children;
};

std::wstring Utf8ToWide(std::string_view value) {
    int size = static_cast<int>(value.size());
    int length = MultiByteToWideChar(CP_UTF8, 0, value.data(), size, nullptr, 0);
    std::wstring result(static_cast<size_t>(std::max(length, 0)), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, value.data(), size, result.data(), length);
    return result;
}

// Strict JSON with limits on depth, node count and text length. Only the fields
// of LhmNode are kept; everything else is checked and skipped.
class LhmJsonParser {
  public:
    explicit LhmJsonParser(std::string_view text) : text_(text) {}

    std::optional<LhmNode> Parse() {
        LhmNode root;
        SkipSpace();
        if (!ParseNode(root, 1)) {
            return std::nullopt;
        }
        SkipSpace();
        if (position_ != text_.size()) {
            return std::nullopt;
        }
        return root;
    }

  private:
    char Peek() const {
        return position_ < text_.size() ? text_[position_] : '\0';
    }
    bool Take(char expected) {
        if (position_ >= text_.size() || text_[position_] != expected) {
            return false;
        }
        ++position_;
        return true;
    }
    bool TakeWord(std::string_view word) {
        if (!text_.substr(position_).starts_with(word)) {
            return false;
        }
        position_ += word.size();
        return true;
    }
    void SkipSpace() {
        while (Peek() == ' ' || Peek() == '\t' || Peek() == '\r' ||
               Peek() == '\n') {
            ++position_;
        }
    }

    // Calls item() for each element between the brackets.
    template <typename Item>
    bool ParseSequence(char open, char close, unsigned depth, Item item) {
        if (depth > kLhmMaximumJsonDepth || !Take(open)) {
            return false;
        }
        SkipSpace();
        if (Take(close)) {
            return true;
        }
        for (;;) {
            SkipSpace();
            if (!item()) {
                return false;
            }
            SkipSpace();
            if (Take(close)) {
                return true;
            }
            if (!Take(',')) {
                return false;
            }
        }
    }

    template <typename Member>
    bool ParseObject(unsigned depth, Member member) {
        return ParseSequence('{', '}', depth, [&] {
            std::string key;
            if (!ParseString(&key)) {
                return false;
            }
            SkipSpace();
            if (!Take(':')) {
                return false;
            }
            SkipSpace();
            return member(key);
        });
    }

    bool ParseNode(LhmNode& node, unsigned depth) {
        if (++nodes_ > kLhmMaximumNodes) {
            return false;
        }
        return ParseObject(depth, [&](const std::string& key) {
            if (key == "Children" && Peek() == '[') {
                node.children.clear();
                return ParseSequence('[', ']', depth + 1, [&] {
                    return ParseNode(node.children.emplace_back(), depth + 2);
                });
            }
            if (key == "RawValue" && Peek() != '"') {
                return ParseValue(depth + 1, &node.rawNumber);
            }
            std::wstring* field = key == "Text"         ? &node.text
                                  : key == "Value"      ? &node.value
                                  : key == "RawValue"   ? &node.rawText
                                  : key == "SensorId"   ? &node.sensorId
                                  : key == "HardwareId" ? &node.hardwareId
                                  : key == "Type"       ? &node.type
                                                        : nullptr;
            if (!field || Peek() != '"') {
                return ParseValue(depth + 1);
            }
            std::string value;
            if (!ParseString(&value)) {
                return false;
            }
            *field = Utf8ToWide(value);
            return true;
        });
    }

    // Any value. A number is stored when the caller asks for it.
    bool ParseValue(unsigned depth, std::optional<double>* number = nullptr) {
        switch (Peek()) {
            case '{':
                return ParseObject(depth, [&](const std::string&) {
                    return ParseValue(depth + 1);
                });
            case '[':
                return ParseSequence('[', ']', depth,
                                     [&] { return ParseValue(depth + 1); });
            case '"':
                return ParseString(nullptr);
            case 't':
                return TakeWord("true");
            case 'f':
                return TakeWord("false");
            case 'n':
                return TakeWord("null");
            default:
                return ParseNumber(number);
        }
    }

    bool TakeDigits() {
        size_t start = position_;
        while (Peek() >= '0' && Peek() <= '9') {
            ++position_;
        }
        return position_ > start;
    }

    bool ParseNumber(std::optional<double>* number) {
        size_t start = position_;
        Take('-');
        if (!Take('0') && !TakeDigits()) {
            return false;
        }
        if (Take('.') && !TakeDigits()) {
            return false;
        }
        if (Take('e') || Take('E')) {
            if (!Take('+')) {
                Take('-');
            }
            if (!TakeDigits()) {
                return false;
            }
        }
        if (number) {
            double value = 0;
            auto result = std::from_chars(text_.data() + start,
                                          text_.data() + position_, value);
            if (result.ec == std::errc{}) {
                *number = value;
            }
        }
        return true;
    }

    std::optional<uint32_t> ParseHex4() {
        if (text_.size() - position_ < 4) {
            return std::nullopt;
        }
        uint32_t value = 0;
        const char* start = text_.data() + position_;
        auto result = std::from_chars(start, start + 4, value, 16);
        if (result.ec != std::errc{} || result.ptr != start + 4) {
            return std::nullopt;
        }
        position_ += 4;
        return value;
    }

    // The digits after "\u". Half of a surrogate pair and U+0000 become the
    // replacement character, so a name stays printable text.
    bool ParseUnicodeEscape(std::string* output) {
        auto code = ParseHex4();
        if (!code) {
            return false;
        }
        uint32_t value = *code;
        if (value >= 0xD800 && value < 0xDC00 &&
            text_.substr(position_).starts_with("\\u")) {
            size_t second = position_;
            position_ += 2;
            auto low = ParseHex4();
            if (!low) {
                return false;
            }
            if (*low >= 0xDC00 && *low < 0xE000) {
                value = 0x10000 + ((value - 0xD800) << 10) + (*low - 0xDC00);
            } else {
                position_ = second;
            }
        }
        if (value == 0 || (value >= 0xD800 && value < 0xE000)) {
            value = 0xFFFD;
        }
        if (!output) {
            return true;
        }
        if (value < 0x80) {
            output->push_back(static_cast<char>(value));
            return true;
        }
        int following = value < 0x800 ? 1 : value < 0x10000 ? 2 : 3;
        constexpr uint8_t kLeadingBits[] = {0, 0xC0, 0xE0, 0xF0};
        output->push_back(static_cast<char>(kLeadingBits[following] |
                                            (value >> (6 * following))));
        while (following-- > 0) {
            output->push_back(
                static_cast<char>(0x80 | ((value >> (6 * following)) & 0x3F)));
        }
        return true;
    }

    // Text beyond the limit is checked but not kept.
    bool ParseString(std::string* text) {
        if (!Take('"')) {
            return false;
        }
        while (position_ < text_.size()) {
            std::string* output =
                text && text->size() < kLhmMaximumTextBytes ? text : nullptr;
            char character = text_[position_++];
            if (character == '"') {
                return true;
            }
            if (static_cast<uint8_t>(character) < 0x20) {
                return false;
            }
            if (character == '\\') {
                constexpr std::string_view kEscapes = "\"\\/bfnrt";
                constexpr std::string_view kMeanings = "\"\\/\b\f\n\r\t";
                char escape = Peek();
                ++position_;
                if (escape == 'u') {
                    if (!ParseUnicodeEscape(output)) {
                        return false;
                    }
                    continue;
                }
                size_t index = kEscapes.find(escape);
                if (index == std::string_view::npos) {
                    return false;
                }
                character = kMeanings[index];
            }
            if (output) {
                output->push_back(character);
            }
        }
        return false;
    }

    std::string_view text_;
    size_t position_ = 0;
    size_t nodes_ = 0;
};

struct LhmTemperatureSensor {
    std::wstring label;
    std::wstring id;
    std::optional<double> celsius;
};

struct LhmHardware {
    std::wstring name;
    std::wstring id;
    std::vector<LhmTemperatureSensor> sensors;
};

std::optional<double> LhmTemperature(const LhmNode& sensor) {
    // Raw values are Celsius regardless of the unit shown in the program:
    // numbers in new versions, formatted text before that. The oldest versions
    // have only the shown text, with the unit and the decimal separator of the
    // user's choice.
    std::optional<double> value;
    if (sensor.rawNumber) {
        value = NormalizeTemperature(*sensor.rawNumber, L"C");
    } else {
        value = NormalizeRegistryTemperature(sensor.rawText, sensor.rawText);
        if (!value) {
            value = NormalizeRegistryTemperature(sensor.value, sensor.value);
        }
    }
    // Zero is what LibreHardwareMonitor shows for a sensor it could not read.
    return value && *value > 0.0 ? value : std::nullopt;
}

// False when there are more temperatures than any computer has.
bool CollectLhmTemperatures(const LhmNode& node,
                            const LhmNode* parent,
                            const LhmNode* grandparent,
                            const LhmNode* hardware,
                            std::vector<LhmHardware>& result,
                            size_t& count) {
    if (!node.hardwareId.empty()) {
        hardware = &node;
    }
    if (node.type == L"Temperature" && !node.sensorId.empty()) {
        if (++count > kLhmMaximumTemperatures) {
            return false;
        }
        // "/amdcpu/0/temperature/2" belongs to the hardware "/amdcpu/0". Versions
        // before 0.9.5 don't mark the hardware node itself: it holds the group
        // of temperatures, so it is two levels above the sensor.
        size_t end = node.sensorId.rfind(L'/');
        if (end != std::wstring::npos && end > 0) {
            end = node.sensorId.rfind(L'/', end - 1);
        }
        const LhmNode* owner = hardware ? hardware
                               : grandparent ? grandparent
                                             : parent;
        std::wstring_view name =
            owner ? std::wstring_view(owner->text) : std::wstring_view();
        std::wstring_view id = std::wstring_view(node.sensorId).substr(0, end);
        if (result.empty() || result.back().name != name ||
            result.back().id != id) {
            result.push_back({std::wstring(name), std::wstring(id), {}});
        }
        result.back().sensors.push_back(
            {node.text, node.sensorId, LhmTemperature(node)});
    }
    for (const LhmNode& child : node.children) {
        if (!CollectLhmTemperatures(child, &node, parent, hardware, result,
                                    count)) {
            return false;
        }
    }
    return true;
}

std::optional<std::vector<LhmHardware>> ParseLhmTemperatures(
    std::string_view json) {
    auto root = LhmJsonParser(json).Parse();
    if (!root) {
        return std::nullopt;
    }
    std::vector<LhmHardware> result;
    size_t count = 0;
    if (!CollectLhmTemperatures(*root, nullptr, nullptr, nullptr, result,
                                count)) {
        return std::nullopt;
    }
    return result;
}

struct LhmRequest {
    int port = kDefaultLhmPort;
    std::wstring cpuFilter;
    std::wstring gpuFilter;
    std::optional<std::wstring> gpuAdapter;
    bool operator==(const LhmRequest&) const = default;
};

struct LhmSelection {
    std::optional<double> cpu;
    std::optional<double> gpu;
    bool gpuAmbiguous = false;
};

bool MatchesLhmFilter(const LhmHardware& hardware,
                      const LhmTemperatureSensor& sensor,
                      const std::wstring& filterLower) {
    // The identifier is the only difference between two identical cards.
    return Contains(
        ToLower(hardware.name + L" " + sensor.label + L" " + sensor.id),
        filterLower);
}

int LhmCpuScore(const LhmTemperatureSensor& sensor) {
    // Names can be edited in the program and a motherboard chip may well call a
    // reading "CPU", so the identifier decides what is a processor.
    if (!sensor.id.starts_with(L"/amdcpu/") &&
        !sensor.id.starts_with(L"/intelcpu/") &&
        !sensor.id.starts_with(L"/genericcpu/")) {
        return -1;
    }
    std::wstring label = ToLower(sensor.label);
    if (Contains(label, L"limit") || Contains(label, L"distance") ||
        Contains(label, L"tjmax")) {
        return -1;
    }
    // Processors without "CPU Package". These names rank here only, so that the
    // choice between HWiNFO sensors stays as it is.
    if (label == L"core max") {
        return 880;
    }
    if (label == L"core average") {
        return 750;
    }
    return CpuTemperatureScore(L"CPU", label, L"");
}

int LhmGpuIdentityScore(const std::wstring& hardwareName,
                        const std::wstring& adapterName) {
    // "RTX 4070" is also a part of "RTX 4070 Ti", so an equal name goes first.
    if (!adapterName.empty() &&
        NormalizeAdapterIdentity(hardwareName) ==
            NormalizeAdapterIdentity(adapterName)) {
        return 10000;
    }
    return GpuAdapterIdentityScore(hardwareName, adapterName);
}

int LhmGpuScore(const LhmTemperatureSensor& sensor) {
    std::wstring label = ToLower(sensor.label);
    for (PCWSTR part : {L" vr ", L"liquid", L"plx", L"power supply", L"board"}) {
        if (Contains(label, part)) {
            return -1;
        }
    }
    return GpuTemperatureScore(L"GPU", sensor.label, L"", std::wstring());
}

LhmSelection SelectLhmTemperatures(
    const std::vector<LhmHardware>& hardware,
    const LhmRequest& request) {
    LhmSelection result;
    std::wstring cpuFilter = ToLower(request.cpuFilter);
    int bestCpuScore = -1;
    for (const auto& item : hardware) {
        for (const auto& sensor : item.sensors) {
            if (!sensor.celsius) {
                continue;
            }
            if (!cpuFilter.empty()) {
                if (!result.cpu && MatchesLhmFilter(item, sensor, cpuFilter)) {
                    result.cpu = sensor.celsius;
                }
                continue;
            }
            // Equally good sensors are cores or processors: show the hottest.
            int score = LhmCpuScore(sensor);
            if (score > bestCpuScore ||
                (score >= 0 && score == bestCpuScore &&
                 *sensor.celsius > *result.cpu)) {
                bestCpuScore = score;
                result.cpu = sensor.celsius;
            }
        }
    }

    if (!request.gpuFilter.empty()) {
        std::wstring gpuFilter = ToLower(request.gpuFilter);
        int bestScore = -1;
        for (const auto& item : hardware) {
            // A filter that names a card means its main temperature, and
            // nothing else while that sensor has no reading. Hot spot and
            // memory have to be named by their own label.
            bool card = item.id.starts_with(L"/gpu-");
            bool cardNamed =
                card && Contains(ToLower(item.name + L" " + item.id), gpuFilter);
            for (const auto& sensor : item.sensors) {
                int score = -1;
                if (cardNamed) {
                    score = LhmGpuScore(sensor);
                } else if (sensor.celsius &&
                           MatchesLhmFilter(item, sensor, gpuFilter)) {
                    score = card ? std::max(LhmGpuScore(sensor), 0) : 0;
                }
                if (score > bestScore) {
                    bestScore = score;
                    result.gpu = sensor.celsius;
                }
            }
        }
        return result;
    }
    if (!request.gpuAdapter) {
        return result;
    }

    // Choose the card first, whether or not it has a reading right now. If
    // several cards fit equally well, a temperature could belong to any of them.
    int bestIdentity = -1;
    std::wstring_view card;
    for (const auto& item : hardware) {
        if (!item.id.starts_with(L"/gpu-")) {
            continue;
        }
        int identity = LhmGpuIdentityScore(item.name, *request.gpuAdapter);
        if (identity > bestIdentity) {
            bestIdentity = identity;
            card = item.id;
            result.gpuAmbiguous = false;
        } else if (identity >= 0 && identity == bestIdentity &&
                   card != item.id) {
            result.gpuAmbiguous = true;
        }
    }
    if (result.gpuAmbiguous) {
        return result;
    }
    int bestGpuScore = -1;
    for (const auto& item : hardware) {
        if (card.empty() || item.id != card) {
            continue;
        }
        for (const auto& sensor : item.sensors) {
            int score = sensor.celsius ? LhmGpuScore(sensor) : -1;
            if (score > bestGpuScore) {
                bestGpuScore = score;
                result.gpu = sensor.celsius;
            }
        }
    }
    return result;
}

// The answer to one HTTP/1.1 request, fed in pieces of any size.
class LhmHttpDecoder {
  public:
    // False when the answer is malformed or exceeds a limit.
    bool Feed(std::string_view bytes) {
        received_ += bytes.size();
        if (received_ > kLhmMaximumResponseBytes) {
            return false;
        }
        pending_.append(bytes);
        for (;;) {
            switch (state_) {
                case State::Head: {
                    size_t end = pending_.find("\r\n\r\n");
                    if (end == std::string::npos) {
                        return pending_.size() <= kLhmMaximumHeadBytes;
                    }
                    if (!ParseHead(std::string_view(pending_).substr(0, end))) {
                        return false;
                    }
                    pending_.erase(0, end + 4);
                    break;
                }
                case State::Body:
                case State::Chunk: {
                    size_t size = std::min(remaining_, pending_.size());
                    body_.append(pending_, 0, size);
                    pending_.erase(0, size);
                    remaining_ -= size;
                    if (remaining_) {
                        return true;
                    }
                    state_ = state_ == State::Body ? State::Complete
                                                   : State::ChunkEnd;
                    break;
                }
                case State::BodyUntilClose:
                    body_ += pending_;
                    pending_.clear();
                    return true;
                case State::ChunkEnd:
                    if (pending_.size() < 2) {
                        return true;
                    }
                    if (!pending_.starts_with("\r\n")) {
                        return false;
                    }
                    pending_.erase(0, 2);
                    state_ = State::ChunkSize;
                    break;
                case State::ChunkSize:
                case State::Trailer: {
                    size_t end = pending_.find("\r\n");
                    if (end == std::string::npos) {
                        return pending_.size() <= kLhmMaximumHeadBytes;
                    }
                    if (state_ == State::Trailer) {
                        state_ = end ? State::Trailer : State::Complete;
                    } else if (!ParseChunkSize(
                                   std::string_view(pending_).substr(0, end))) {
                        return false;
                    }
                    pending_.erase(0, end + 2);
                    break;
                }
                case State::Complete:
                    return true;
            }
        }
    }

    // The server closed the connection. False when something is missing.
    bool Close() {
        if (state_ == State::BodyUntilClose) {
            state_ = State::Complete;
        }
        return Complete();
    }

    bool Complete() const { return state_ == State::Complete; }
    int Status() const { return status_; }
    std::string& Body() { return body_; }

  private:
    enum class State {
        Head,
        Body,
        BodyUntilClose,
        ChunkSize,
        Chunk,
        ChunkEnd,
        Trailer,
        Complete,
    };

    static std::optional<size_t> ParseSize(std::string_view text, int base) {
        size_t value = 0;
        auto result = std::from_chars(text.data(), text.data() + text.size(),
                                      value, base);
        if (result.ec != std::errc{} ||
            result.ptr != text.data() + text.size() ||
            value > kLhmMaximumResponseBytes) {
            return std::nullopt;
        }
        return value;
    }

    static std::string_view Trim(std::string_view text) {
        size_t start = text.find_first_not_of(" \t");
        if (start == std::string_view::npos) {
            return {};
        }
        return text.substr(start, text.find_last_not_of(" \t") - start + 1);
    }

    static std::string LowerAscii(std::string_view text) {
        std::string result(text);
        for (char& character : result) {
            if (character >= 'A' && character <= 'Z') {
                character += 'a' - 'A';
            }
        }
        return result;
    }

    bool ParseChunkSize(std::string_view line) {
        auto size = ParseSize(Trim(line.substr(0, line.find(';'))), 16);
        if (!size) {
            return false;
        }
        remaining_ = *size;
        state_ = remaining_ ? State::Chunk : State::Trailer;
        return true;
    }

    bool ParseHead(std::string_view head) {
        size_t lineEnd = head.find("\r\n");
        std::string_view line = head.substr(0, lineEnd);
        if (!line.starts_with("HTTP/1.") || line.size() < 12 ||
            line[8] != ' ' || (line.size() > 12 && line[12] != ' ')) {
            return false;
        }
        auto status = ParseSize(line.substr(9, 3), 10);
        if (!status) {
            return false;
        }
        status_ = static_cast<int>(*status);
        if (status_ != 200) {
            // Nothing in the body of another status is of any use here.
            state_ = State::Complete;
            return true;
        }

        bool chunked = false;
        std::optional<size_t> length;
        while (lineEnd != std::string_view::npos) {
            head.remove_prefix(lineEnd + 2);
            lineEnd = head.find("\r\n");
            line = head.substr(0, lineEnd);
            size_t colon = line.find(':');
            if (colon == std::string_view::npos) {
                return false;
            }
            std::string name = LowerAscii(line.substr(0, colon));
            std::string value = LowerAscii(Trim(line.substr(colon + 1)));
            if (name == "content-length") {
                auto size = ParseSize(value, 10);
                if (!size || (length && length != size)) {
                    return false;
                }
                length = size;
            } else if (name == "transfer-encoding") {
                if (value != "chunked") {
                    return false;
                }
                chunked = true;
            } else if (name == "content-encoding" && value != "identity") {
                return false;
            }
        }
        remaining_ = length.value_or(0);
        state_ = chunked  ? State::ChunkSize
                 : length ? State::Body
                          : State::BodyUntilClose;
        return true;
    }

    State state_ = State::Head;
    int status_ = 0;
    size_t received_ = 0;
    size_t remaining_ = 0;
    std::string pending_;
    std::string body_;
};

enum class LhmStatus {
    Connected,
    Cancelled,
    WorkerFailed,
    RequestFailed,
    Unreachable,
    TimedOut,
    AuthenticationRequired,
    UnexpectedStatus,
    InvalidResponse,
};

struct LhmResponse {
    LhmStatus status = LhmStatus::Unreachable;
    int httpStatus = 0;
    std::string body{};
};

// Runs one request. Every wait also watches cancelEvent and the same deadline,
// so neither a silent nor a slowly dripping server can hold the thread.
LhmResponse FetchLhmData(int port,
                         std::chrono::milliseconds timeout,
                         HANDLE cancelEvent) {
    const SampleTime deadline = SampleTime::clock::now() + timeout;
    struct Connection {
        WSAEVENT event = WSACreateEvent();
        SOCKET socket =
            WSASocketW(AF_INET, SOCK_STREAM, IPPROTO_TCP, nullptr, 0,
                       WSA_FLAG_OVERLAPPED | WSA_FLAG_NO_HANDLE_INHERIT);
        ~Connection() {
            if (socket != INVALID_SOCKET) {
                closesocket(socket);
            }
            if (event != WSA_INVALID_EVENT) {
                WSACloseEvent(event);
            }
        }
    } connection;
    // Selecting events also makes the socket non-blocking.
    if (connection.event == WSA_INVALID_EVENT ||
        connection.socket == INVALID_SOCKET ||
        WSAEventSelect(connection.socket, connection.event,
                       FD_CONNECT | FD_READ | FD_WRITE | FD_CLOSE) != 0) {
        return {LhmStatus::Unreachable};
    }

    WSANETWORKEVENTS events{};
    // Connected stands for "something happened on the socket".
    auto wait = [&] {
        auto remaining = std::chrono::ceil<std::chrono::milliseconds>(
            deadline - SampleTime::clock::now());
        HANDLE handles[] = {cancelEvent, connection.event};
        DWORD result = WaitForMultipleObjects(
            2, handles, FALSE,
            static_cast<DWORD>(std::max<int64_t>(remaining.count(), 0)));
        if (result == WAIT_OBJECT_0) {
            return LhmStatus::Cancelled;
        }
        if (result == WAIT_TIMEOUT) {
            return LhmStatus::TimedOut;
        }
        return result == WAIT_OBJECT_0 + 1 &&
                       WSAEnumNetworkEvents(connection.socket, connection.event,
                                            &events) == 0
                   ? LhmStatus::Connected
                   : LhmStatus::Unreachable;
    };

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(static_cast<u_short>(port));
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (connect(connection.socket, reinterpret_cast<const sockaddr*>(&address),
                sizeof(address)) != 0 &&
        WSAGetLastError() != WSAEWOULDBLOCK) {
        return {LhmStatus::Unreachable};
    }
    do {
        LhmStatus status = wait();
        if (status == LhmStatus::Cancelled) {
            return {status};
        }
        if (status != LhmStatus::Connected) {
            return {LhmStatus::Unreachable};
        }
    } while (!(events.lNetworkEvents & FD_CONNECT));
    if (events.iErrorCode[FD_CONNECT_BIT] != 0) {
        return {LhmStatus::Unreachable};
    }

    std::string request = "GET /data.json HTTP/1.1\r\nHost: 127.0.0.1:" +
                          std::to_string(port) +
                          "\r\nAccept: application/json\r\n"
                          "Connection: close\r\n\r\n";
    for (size_t sent = 0; sent < request.size();) {
        int count = send(connection.socket, request.data() + sent,
                         static_cast<int>(request.size() - sent), 0);
        if (count > 0) {
            sent += static_cast<size_t>(count);
        } else if (WSAGetLastError() != WSAEWOULDBLOCK) {
            return {LhmStatus::InvalidResponse};
        } else if (LhmStatus status = wait(); status != LhmStatus::Connected) {
            return {status};
        }
    }

    LhmHttpDecoder decoder;
    std::array<char, 16 * 1024> buffer;
    while (!decoder.Complete()) {
        int count = recv(connection.socket, buffer.data(),
                         static_cast<int>(buffer.size()), 0);
        if (count > 0) {
            if (!decoder.Feed({buffer.data(), static_cast<size_t>(count)})) {
                return {LhmStatus::InvalidResponse};
            }
            // A server that always has more must not outrun the limits.
            if (WaitForSingleObject(cancelEvent, 0) == WAIT_OBJECT_0) {
                return {LhmStatus::Cancelled};
            }
            if (SampleTime::clock::now() >= deadline) {
                return {LhmStatus::TimedOut};
            }
        } else if (count == 0) {
            if (!decoder.Close()) {
                return {LhmStatus::InvalidResponse};
            }
        } else if (WSAGetLastError() != WSAEWOULDBLOCK) {
            return {LhmStatus::InvalidResponse};
        } else if (LhmStatus status = wait(); status != LhmStatus::Connected) {
            return {status};
        }
    }
    int httpStatus = decoder.Status();
    return {httpStatus == 200   ? LhmStatus::Connected
            : httpStatus == 401 ? LhmStatus::AuthenticationRequired
                                : LhmStatus::UnexpectedStatus,
            httpStatus, std::move(decoder.Body())};
}

struct LhmReading {
    std::optional<double> cpu;
    std::optional<double> gpu;
    SampleTime capturedAt{};
};

struct LhmLogState {
    LhmStatus status = LhmStatus::Connected;
    int httpStatus = 0;
    // Only for temperatures that no earlier provider supplies.
    bool cpuMissing = false;
    bool gpuMissing = false;
    bool gpuAmbiguous = false;
    bool operator==(const LhmLogState&) const = default;
};

// The thread exists only while LibreHardwareMonitor is needed. The metrics
// thread starts it and removes it; the mutex covers the remaining fields and is
// never held during a wait. No destructor may run at process exit.
struct LhmWorker {
    std::optional<std::thread> thread;
    HANDLE wakeEvent = nullptr;
    std::mutex mutex;
    bool stop = false;
    LhmRequest request;
    uint64_t revision = 0;
    std::chrono::seconds interval{1};
    SampleTime lastDemand{};
    bool cpuNeeded = false;
    bool gpuNeeded = false;
    std::optional<LhmReading> reading;
    std::optional<LhmLogState> logged;
};
[[clang::no_destroy]] LhmWorker g_lhm;

// How long a reading is shown, and how long the thread outlives its last use.
std::chrono::seconds LhmReadingLifetime(std::chrono::seconds interval) {
    return std::max(std::chrono::seconds(5), interval * 3);
}

std::chrono::seconds LhmRetryDelay(unsigned failures) {
    return std::min(std::chrono::seconds(1u << std::min(failures, 5u)),
                    std::chrono::seconds(30));
}

// One line for each change of state.
void LogLhmState(const LhmLogState& state, const LhmRequest& request) {
    {
        std::lock_guard lock(g_lhm.mutex);
        if (g_lhm.logged == state) {
            return;
        }
        g_lhm.logged = state;
    }
    const int port = request.port;
    switch (state.status) {
        case LhmStatus::Connected:
            Wh_Log(L"LibreHardwareMonitor answers on port %d%s%s%s%s%s", port,
                   state.cpuMissing
                       ? L"; no CPU temperature, check the CPU temperature "
                         L"sensor filter and that the PawnIO driver is "
                         L"installed"
                       : L"",
                   state.gpuMissing ? L"; no GPU temperature for " : L"",
                   !state.gpuMissing ? L""
                   : request.gpuAdapter && !request.gpuAdapter->empty()
                       ? request.gpuAdapter->c_str()
                       : L"the selected adapter",
                   state.gpuMissing
                       ? L", check the GPU adapter and GPU temperature sensor "
                         L"filters"
                       : L"",
                   state.gpuAmbiguous
                       ? L"; several graphics cards match, set the GPU "
                         L"temperature sensor filter to one of them, for "
                         L"example gpu-nvidia/0"
                       : L"");
            break;
        case LhmStatus::WorkerFailed:
            Wh_Log(L"LibreHardwareMonitor: the thread that reads it could not "
                   L"run");
            break;
        case LhmStatus::RequestFailed:
            Wh_Log(L"LibreHardwareMonitor: a request failed inside the mod, "
                   L"for example for lack of memory");
            break;
        case LhmStatus::Unreachable:
            Wh_Log(L"LibreHardwareMonitor: nothing answers on 127.0.0.1:%d; "
                   L"its web server may be off or use another port",
                   port);
            break;
        case LhmStatus::TimedOut:
            Wh_Log(L"LibreHardwareMonitor: no complete answer on port %d in "
                   L"time",
                   port);
            break;
        case LhmStatus::AuthenticationRequired:
            Wh_Log(L"LibreHardwareMonitor: the web server on port %d has "
                   L"authentication turned on, which this mod does not support",
                   port);
            break;
        case LhmStatus::UnexpectedStatus:
            // The Windows HTTP server refuses the name 127.0.0.1 with status
            // 400 if the program registered another address.
            Wh_Log(L"LibreHardwareMonitor: HTTP status %d on port %d%s",
                   state.httpStatus, port,
                   state.httpStatus == 400
                       ? L"; its web server may be bound to another network "
                         L"address, choose 0.0.0.0 in Options > Remote Web "
                         L"Server > Interface / Port and turn Run off and on"
                       : L"");
            break;
        case LhmStatus::InvalidResponse:
            Wh_Log(L"LibreHardwareMonitor: the answer on port %d is not its "
                   L"sensor data",
                   port);
            break;
        case LhmStatus::Cancelled:
            break;
    }
}

struct LhmAttempt {
    LhmStatus status = LhmStatus::RequestFailed;
    int httpStatus = 0;
    LhmSelection selection{};
};

bool LhmStopRequested() {
    std::lock_guard lock(g_lhm.mutex);
    return g_lhm.stop;
}

LhmAttempt RequestLhmTemperatures(const LhmRequest& request) {
    auto response =
        FetchLhmData(request.port, kLhmRequestTimeout, g_lhm.wakeEvent);
    LhmAttempt attempt{response.status, response.httpStatus};
    if (response.status != LhmStatus::Connected) {
        return attempt;
    }
    if (LhmStopRequested()) {
        return {LhmStatus::Cancelled};
    }
    auto hardware = ParseLhmTemperatures(response.body);
    if (!hardware) {
        attempt.status = LhmStatus::InvalidResponse;
        return attempt;
    }
    if (LhmStopRequested()) {
        return {LhmStatus::Cancelled};
    }
    attempt.selection = SelectLhmTemperatures(*hardware, request);
    return attempt;
}

SampleTime AdvanceSampleDeadline(SampleTime previous,
                                  SampleTime now,
                                  std::chrono::seconds interval);

void RunLhmWorker() {
    struct Winsock {
        WSADATA data{};
        bool ready = WSAStartup(MAKEWORD(2, 2), &data) == 0;
        ~Winsock() {
            if (ready) {
                WSACleanup();
            }
        }
    } winsock;

    std::optional<uint64_t> revision;
    unsigned failures = 0;
    SampleTime nextRequest{};
    // Set after a success: the next request follows the metrics samples.
    std::optional<SampleTime> answeredAt;
    for (;;) {
        SampleTime idleAt;
        auto now = SampleTime::clock::now();
        {
            std::lock_guard lock(g_lhm.mutex);
            idleAt = g_lhm.lastDemand + LhmReadingLifetime(g_lhm.interval);
            if (g_lhm.stop || now >= idleAt) {
                return;
            }
            if (revision != g_lhm.revision) {
                revision = g_lhm.revision;
                failures = 0;
                nextRequest = {};
                answeredAt.reset();
            }
            if (answeredAt) {
                nextRequest = std::min(
                    AdvanceSampleDeadline(
                        g_lhm.lastDemand + g_lhm.interval - kLhmRequestLead,
                        *answeredAt, g_lhm.interval),
                    *answeredAt + g_lhm.interval);
            }
        }
        if (now < nextRequest) {
            auto pause = std::chrono::ceil<std::chrono::milliseconds>(
                std::min(nextRequest, idleAt) - now);
            WaitForSingleObject(g_lhm.wakeEvent,
                                static_cast<DWORD>(pause.count()));
            continue;
        }

        // Only this block allocates memory. Running out of it is one more
        // failed attempt, with the same pause and a single log line.
        LhmAttempt attempt;
        LhmRequest request;
        try {
            {
                std::lock_guard lock(g_lhm.mutex);
                request = g_lhm.request;
            }
            if (winsock.ready) {
                attempt = RequestLhmTemperatures(request);
            }
        } catch (...) {
            attempt = {};
        }
        if (attempt.status == LhmStatus::Cancelled) {
            continue;
        }
        const LhmSelection& selection = attempt.selection;
        bool useful = selection.cpu || selection.gpu;
        LhmLogState state{attempt.status, attempt.httpStatus};
        {
            std::lock_guard lock(g_lhm.mutex);
            if (g_lhm.stop || revision != g_lhm.revision) {
                continue;
            }
            if (useful) {
                g_lhm.reading = {selection.cpu, selection.gpu,
                                 SampleTime::clock::now()};
            }
            if (attempt.status == LhmStatus::Connected) {
                state.cpuMissing = g_lhm.cpuNeeded && !selection.cpu;
                state.gpuAmbiguous =
                    g_lhm.gpuNeeded && selection.gpuAmbiguous;
                state.gpuMissing = g_lhm.gpuNeeded && !selection.gpu &&
                                   !selection.gpuAmbiguous;
            }
        }
        LogLhmState(state, request);
        if (useful) {
            failures = 0;
            answeredAt = SampleTime::clock::now();
        } else {
            answeredAt.reset();
            nextRequest = now + LhmRetryDelay(++failures);
        }
    }
}

void LhmWorkerProc() {
    try {
        RunLhmWorker();
    } catch (...) {
        // The next sample starts a new thread if it is still needed.
        LogLhmState({LhmStatus::WorkerFailed}, {});
    }
}

// Metrics thread only, like StopLhmWorker. False when no thread can run now.
bool EnsureLhmWorker() {
    if (g_lhm.thread) {
        // The thread leaves when it is not needed. One that was told to stop
        // does so at once, because every wait in it watches the event.
        bool retired;
        {
            std::lock_guard lock(g_lhm.mutex);
            retired = g_lhm.stop;
        }
        HANDLE handle = g_lhm.thread->native_handle();
        if (!retired && WaitForSingleObject(handle, 0) != WAIT_OBJECT_0) {
            return true;
        }
        g_lhm.thread->join();
        g_lhm.thread.reset();
    }
    if (!g_lhm.wakeEvent) {
        g_lhm.wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (!g_lhm.wakeEvent) {
            return false;
        }
    }
    // A signal meant for the previous thread must not cancel the first request.
    ResetEvent(g_lhm.wakeEvent);
    {
        std::lock_guard lock(g_lhm.mutex);
        g_lhm.stop = false;
    }
    try {
        g_lhm.thread.emplace(LhmWorkerProc);
    } catch (...) {
        return false;
    }
    return true;
}

// Asks the thread to leave without waiting for it. The next demand starts a new
// one without the pause after earlier failures; the last reading stays.
void RetireLhmWorker() {
    std::lock_guard lock(g_lhm.mutex);
    g_lhm.stop = true;
    g_lhm.logged.reset();
    if (g_lhm.wakeEvent) {
        SetEvent(g_lhm.wakeEvent);
    }
}

void StopLhmWorker() {
    RetireLhmWorker();
    if (g_lhm.thread) {
        g_lhm.thread->join();
        g_lhm.thread.reset();
    }
    if (g_lhm.wakeEvent) {
        CloseHandle(g_lhm.wakeEvent);
        g_lhm.wakeEvent = nullptr;
    }
    std::lock_guard lock(g_lhm.mutex);
    g_lhm.request = {};
    g_lhm.reading.reset();
    g_lhm.lastDemand = {};
}

void ReadLibreHardwareMonitor(
    MetricsSnapshot& snapshot,
    const ModSettings& settings,
    const std::optional<std::wstring>& gpuAdapterName) {
    LhmRequest request{settings.lhmPort, settings.cpuTempSensor,
                       settings.gpuTempSensor, gpuAdapterName};
    auto now = SampleTime::clock::now();
    std::chrono::seconds interval(settings.updateInterval);
    std::optional<LhmReading> reading;
    {
        std::lock_guard lock(g_lhm.mutex);
        g_lhm.lastDemand = now;
        g_lhm.interval = interval;
        g_lhm.cpuNeeded = !snapshot.cpuTemp;
        g_lhm.gpuNeeded = !snapshot.gpuTemp;
        if (g_lhm.request != request) {
            // Keep the half of the reading that the change does not concern.
            if (g_lhm.reading &&
                (g_lhm.request.port != request.port ||
                 g_lhm.request.cpuFilter != request.cpuFilter)) {
                g_lhm.reading->cpu.reset();
            }
            if (g_lhm.reading &&
                (g_lhm.request.port != request.port ||
                 g_lhm.request.gpuFilter != request.gpuFilter ||
                 g_lhm.request.gpuAdapter != request.gpuAdapter)) {
                g_lhm.reading->gpu.reset();
            }
            g_lhm.request = std::move(request);
            ++g_lhm.revision;
            if (g_lhm.wakeEvent) {
                SetEvent(g_lhm.wakeEvent);
            }
        }
        if (g_lhm.reading && now - g_lhm.reading->capturedAt <=
                                 LhmReadingLifetime(interval)) {
            reading = g_lhm.reading;
        }
    }
    if (!EnsureLhmWorker()) {
        LogLhmState({LhmStatus::WorkerFailed}, {});
    }
    if (!reading) {
        return;
    }
    if (!snapshot.cpuTemp && reading->cpu) {
        snapshot.cpuTemp = reading->cpu;
        snapshot.cpuTempProvider = TemperatureProvider::LibreHardwareMonitor;
    }
    if (!snapshot.gpuTemp && reading->gpu) {
        snapshot.gpuTemp = reading->gpu;
        snapshot.gpuTempProvider = TemperatureProvider::LibreHardwareMonitor;
    }
}

void ReadHwInfoTemperatures(MetricsSnapshot& snapshot,
                            const ModSettings& settings,
                            const std::optional<std::wstring>& gpuAdapterName,
                            HwInfoTemperatureDiagnostics& diagnostics) {
    ReadHwInfoSharedMemory(snapshot, settings, gpuAdapterName, diagnostics);
    if (!snapshot.cpuTemp || !snapshot.gpuTemp) {
        ReadHwInfoGadgetRegistry(snapshot, settings, gpuAdapterName,
                                 diagnostics);
    }
}

void LogHwInfoGpuTemperatureMismatch(
    const MetricsSnapshot& snapshot,
    const ModSettings& settings,
    const std::optional<std::wstring>& gpuAdapterName,
    const HwInfoTemperatureDiagnostics& diagnostics) {
    if (snapshot.gpuTemp || !settings.gpuTempSensor.empty() ||
        !diagnostics.gpuTemperatureReadingFound ||
        diagnostics.gpuAdapterMatched ||
        g_hwInfoGpuAdapterMismatchLogged.exchange(true)) {
        return;
    }

    if (gpuAdapterName) {
        Wh_Log(L"HWiNFO GPU temperature readings found, but none matched "
               L"adapter '%s'; set the GPU temperature sensor filter to "
               L"select one explicitly",
               gpuAdapterName->c_str());
    } else {
        Wh_Log(L"HWiNFO GPU temperature readings found, but the selected "
               L"Windows GPU adapter could not be identified; set the GPU "
               L"temperature sensor filter to select one explicitly");
    }
}

void ReadTemperatures(MetricsSnapshot& snapshot,
                      const ModSettings& settings) {
    std::optional<std::wstring> gpuAdapterName;
    HwInfoTemperatureDiagnostics hwInfoDiagnostics;
    bool usedHwInfo = false;
    if (settings.temperatureSource != TemperatureSource::CoreTemp &&
        settings.temperatureSource != TemperatureSource::WindowsNative &&
        settings.temperatureSource != TemperatureSource::Disabled) {
        gpuAdapterName = ResolveGpuTemperatureAdapterName(settings);
    }
    switch (settings.temperatureSource) {
        case TemperatureSource::SharedMemory:
            usedHwInfo = true;
            ReadHwInfoSharedMemory(snapshot, settings, gpuAdapterName,
                                   hwInfoDiagnostics);
            break;

        case TemperatureSource::GadgetRegistry:
            usedHwInfo = true;
            ReadHwInfoGadgetRegistry(snapshot, settings, gpuAdapterName,
                                     hwInfoDiagnostics);
            break;

        case TemperatureSource::LibreHardwareMonitor:
            ReadLibreHardwareMonitor(snapshot, settings, gpuAdapterName);
            break;

        case TemperatureSource::CoreTemp:
            ReadCoreTempSharedMemory(snapshot);
            break;

        case TemperatureSource::WindowsNative:
            ReadWindowsGpuTemperature(snapshot, settings);
            ReadWindowsThermalZones(snapshot, settings);
            break;

        case TemperatureSource::Disabled:
            break;

        case TemperatureSource::HwInfoAuto:
            usedHwInfo = true;
            ReadHwInfoTemperatures(snapshot, settings, gpuAdapterName,
                                   hwInfoDiagnostics);
            break;

        case TemperatureSource::Auto:
        default:
            usedHwInfo = true;
            ReadHwInfoTemperatures(snapshot, settings, gpuAdapterName,
                                   hwInfoDiagnostics);
            if (!snapshot.gpuTemp) {
                ReadWindowsGpuTemperature(snapshot, settings);
            }
            if (!snapshot.cpuTemp || !snapshot.gpuTemp) {
                ReadLibreHardwareMonitor(snapshot, settings, gpuAdapterName);
            }
            if (!snapshot.cpuTemp) {
                ReadCoreTempSharedMemory(snapshot);
            }
            if (!snapshot.cpuTemp) {
                ReadWindowsThermalZones(snapshot, settings);
            }
            break;
    }
    if (usedHwInfo) {
        LogHwInfoGpuTemperatureMismatch(snapshot, settings, gpuAdapterName,
                                        hwInfoDiagnostics);
    }
}

uint64_t FileTimeValue(const FILETIME& value) {
    ULARGE_INTEGER result{};
    result.LowPart = value.dwLowDateTime;
    result.HighPart = value.dwHighDateTime;
    return result.QuadPart;
}

std::optional<double> ReadCpuUsage() {
    static bool initialized = false;
    static uint64_t previousIdle = 0;
    static uint64_t previousKernel = 0;
    static uint64_t previousUser = 0;

    FILETIME idleTime{};
    FILETIME kernelTime{};
    FILETIME userTime{};
    if (!GetSystemTimes(&idleTime, &kernelTime, &userTime)) {
        return std::nullopt;
    }

    uint64_t idle = FileTimeValue(idleTime);
    uint64_t kernel = FileTimeValue(kernelTime);
    uint64_t user = FileTimeValue(userTime);
    if (!initialized) {
        initialized = true;
        previousIdle = idle;
        previousKernel = kernel;
        previousUser = user;
        return std::nullopt;
    }

    uint64_t idleDelta = idle - previousIdle;
    uint64_t kernelDelta = kernel - previousKernel;
    uint64_t userDelta = user - previousUser;
    previousIdle = idle;
    previousKernel = kernel;
    previousUser = user;

    uint64_t total = kernelDelta + userDelta;
    if (!total || idleDelta > total) {
        return std::nullopt;
    }
    return std::clamp(100.0 * static_cast<double>(total - idleDelta) /
                          static_cast<double>(total),
                      0.0, 100.0);
}

void ReadMemory(MetricsSnapshot& snapshot) {
    MEMORYSTATUSEX memory{};
    memory.dwLength = sizeof(memory);
    if (!GlobalMemoryStatusEx(&memory)) {
        return;
    }

    snapshot.ram = static_cast<double>(memory.dwMemoryLoad);
    snapshot.ramTotalGb = static_cast<double>(memory.ullTotalPhys) / kGiB;
    snapshot.ramUsedGb =
        static_cast<double>(memory.ullTotalPhys - memory.ullAvailPhys) / kGiB;
    snapshot.ramAvailable = true;
}

// D3DKMT exposes display-adapter performance data, including temperature,
// without requiring a third-party monitoring application. The declarations are
// kept local so the mod can build in Windhawk environments without d3dkmthk.h.
using D3DKMT_HANDLE = UINT32;

struct D3DKMT_OPENADAPTERFROMLUID {
    LUID AdapterLuid;
    D3DKMT_HANDLE hAdapter;
};

struct D3DKMT_CLOSEADAPTER {
    D3DKMT_HANDLE hAdapter;
};

struct D3DKMT_QUERYADAPTERINFO {
    D3DKMT_HANDLE hAdapter;
    UINT Type;
    void* pPrivateDriverData;
    UINT PrivateDriverDataSize;
};

struct D3DKMT_ADAPTER_PERFDATA {
    UINT PhysicalAdapterIndex;
    ULONGLONG MemoryFrequency;
    ULONGLONG MaxMemoryFrequency;
    ULONGLONG MaxMemoryFrequencyOC;
    ULONGLONG MemoryBandwidth;
    ULONGLONG PCIEBandwidth;
    ULONG FanRPM;
    ULONG Power;
    ULONG Temperature;
    UCHAR PowerStateOverride;
};

struct D3DKMT_ADAPTERINFO {
    D3DKMT_HANDLE hAdapter;
    LUID AdapterLuid;
    ULONG NumOfSources;
    BOOL bPresentMoveRegionsPreferred;
};

struct D3DKMT_ENUMADAPTERS2 {
    ULONG NumAdapters;
    D3DKMT_ADAPTERINFO* pAdapters;
};

struct D3DKMT_ADAPTERREGISTRYINFO {
    WCHAR AdapterString[MAX_PATH];
    WCHAR BiosString[MAX_PATH];
    WCHAR DacType[MAX_PATH];
    WCHAR ChipType[MAX_PATH];
};

struct D3DKMT_SEGMENTSIZEINFO {
    ULONGLONG DedicatedVideoMemorySize;
    ULONGLONG DedicatedSystemMemorySize;
    ULONGLONG SharedSystemMemorySize;
};

struct D3DKMT_ADAPTERTYPE {
    UINT Value;
};

constexpr UINT kAdapterRegistryInfoQueryType = 8;
constexpr UINT kAdapterSegmentSizeQueryType = 3;
constexpr UINT kAdapterTypeQueryType = 15;
constexpr UINT kAdapterPerfDataQueryType = 62;  // KMTQAITYPE_ADAPTERPERFDATA
constexpr ULONG kMaxD3dkmtAdapters = 16;
constexpr UINT kHybridIntegratedAdapterFlag = 1u << 5;
constexpr LONG kStatusNotImplemented = static_cast<LONG>(0xC0000002u);
constexpr LONG kStatusNotSupported = static_cast<LONG>(0xC00000BBu);
constexpr LONG kStatusInvalidHandle = static_cast<LONG>(0xC0000008u);

using D3DKMTEnumAdapters2_t = LONG(WINAPI*)(D3DKMT_ENUMADAPTERS2*);
using D3DKMTOpenAdapterFromLuid_t =
    LONG(WINAPI*)(D3DKMT_OPENADAPTERFROMLUID*);
using D3DKMTQueryAdapterInfo_t =
    LONG(WINAPI*)(D3DKMT_QUERYADAPTERINFO*);
using D3DKMTCloseAdapter_t =
    LONG(WINAPI*)(const D3DKMT_CLOSEADAPTER*);

D3DKMTEnumAdapters2_t g_d3dkmtEnumAdapters2 = nullptr;
D3DKMTOpenAdapterFromLuid_t g_d3dkmtOpenAdapterFromLuid = nullptr;
D3DKMTQueryAdapterInfo_t g_d3dkmtQueryAdapterInfo = nullptr;
D3DKMTCloseAdapter_t g_d3dkmtCloseAdapter = nullptr;

struct GpuAdapterInfo {
    std::wstring description;
    std::wstring luid;
    LUID luidValue{};
    uint64_t dedicatedVideoMemory = 0;
    uint64_t sharedSystemMemory = 0;
    bool integrated = false;
};

std::optional<std::wstring> g_cachedGpuAdapterFilter;
std::optional<GpuAdapterInfo> g_cachedGpuAdapterInfo;
bool g_cachedGpuAdapterResolved = false;
std::chrono::steady_clock::time_point g_nextGpuAdapterResolve{};
std::optional<std::wstring> g_lastResolvedGpuAdapterFilter;
std::optional<LUID> g_lastResolvedGpuAdapterLuid;
bool g_gpuAdapterIdentityChanged = false;
bool g_hasResolvedGpuAdapterIdentity = false;
D3DKMT_HANDLE g_cachedD3dkmtAdapterHandle = 0;
LUID g_cachedD3dkmtAdapterLuid{};

struct GpuTemperatureRetryState {
    std::optional<LUID> adapterLuid;
    unsigned failures = 0;
    SampleTime nextAttempt{};
};
GpuTemperatureRetryState g_gpuTemperatureRetry;

bool SameLuid(const LUID& left, const LUID& right) {
    return left.HighPart == right.HighPart && left.LowPart == right.LowPart;
}

void CloseCachedD3dkmtAdapterHandle() {
    if (g_cachedD3dkmtAdapterHandle && g_d3dkmtCloseAdapter) {
        D3DKMT_CLOSEADAPTER closeAdapter{g_cachedD3dkmtAdapterHandle};
        g_d3dkmtCloseAdapter(&closeAdapter);
    }
    g_cachedD3dkmtAdapterHandle = 0;
    g_cachedD3dkmtAdapterLuid = {};
}

void InvalidateGpuAdapterCache() {
    CloseCachedD3dkmtAdapterHandle();
    g_cachedGpuAdapterFilter.reset();
    g_cachedGpuAdapterInfo.reset();
    g_cachedGpuAdapterResolved = false;
    g_nextGpuAdapterResolve = {};
}

std::wstring FormatAdapterLuid(const LUID& luid) {
    wchar_t buffer[32];
    swprintf(buffer, std::size(buffer), L"0x%08X_0x%08X",
             static_cast<DWORD>(luid.HighPart), luid.LowPart);
    return ToLower(buffer);
}

std::wstring FixedWideToString(const wchar_t* value, size_t capacity) {
    size_t length = 0;
    while (length < capacity && value[length]) {
        length++;
    }
    return std::wstring(value, length);
}

std::optional<GpuAdapterInfo> GetLiveD3dkmtAdapterInfo(
    const std::wstring& filterLower) {
    if (!g_d3dkmtEnumAdapters2 || !g_d3dkmtQueryAdapterInfo ||
        !g_d3dkmtCloseAdapter) {
        return std::nullopt;
    }

    D3DKMT_ADAPTERINFO adapters[kMaxD3dkmtAdapters]{};
    D3DKMT_ENUMADAPTERS2 enumeration{};
    enumeration.NumAdapters = std::size(adapters);
    enumeration.pAdapters = adapters;
    if (g_d3dkmtEnumAdapters2(&enumeration) != 0) {
        return std::nullopt;
    }

    ULONG adapterCount = std::min<ULONG>(enumeration.NumAdapters,
                                         std::size(adapters));
    // Close the adapters even if building a description throws.
    struct AdapterGuard {
        const D3DKMT_ADAPTERINFO* adapters;
        ULONG count;
        ~AdapterGuard() {
            for (ULONG index = 0; index < count; index++) {
                if (adapters[index].hAdapter) {
                    D3DKMT_CLOSEADAPTER closeAdapter{adapters[index].hAdapter};
                    g_d3dkmtCloseAdapter(&closeAdapter);
                }
            }
        }
    } guard{adapters, adapterCount};

    std::optional<GpuAdapterInfo> selected;
    for (ULONG index = 0; index < adapterCount; index++) {
        const auto& adapter = adapters[index];

        D3DKMT_ADAPTERREGISTRYINFO registryInfo{};
        D3DKMT_QUERYADAPTERINFO registryQuery{};
        registryQuery.hAdapter = adapter.hAdapter;
        registryQuery.Type = kAdapterRegistryInfoQueryType;
        registryQuery.pPrivateDriverData = &registryInfo;
        registryQuery.PrivateDriverDataSize = sizeof(registryInfo);
        bool registryAvailable =
            g_d3dkmtQueryAdapterInfo(&registryQuery) == 0;

        D3DKMT_SEGMENTSIZEINFO segmentInfo{};
        D3DKMT_QUERYADAPTERINFO segmentQuery{};
        segmentQuery.hAdapter = adapter.hAdapter;
        segmentQuery.Type = kAdapterSegmentSizeQueryType;
        segmentQuery.pPrivateDriverData = &segmentInfo;
        segmentQuery.PrivateDriverDataSize = sizeof(segmentInfo);
        bool segmentsAvailable =
            g_d3dkmtQueryAdapterInfo(&segmentQuery) == 0;

        D3DKMT_ADAPTERTYPE adapterType{};
        D3DKMT_QUERYADAPTERINFO adapterTypeQuery{};
        adapterTypeQuery.hAdapter = adapter.hAdapter;
        adapterTypeQuery.Type = kAdapterTypeQueryType;
        adapterTypeQuery.pPrivateDriverData = &adapterType;
        adapterTypeQuery.PrivateDriverDataSize = sizeof(adapterType);
        bool adapterTypeAvailable =
            g_d3dkmtQueryAdapterInfo(&adapterTypeQuery) == 0;

        std::wstring description =
            registryAvailable
                ? FixedWideToString(registryInfo.AdapterString,
                                    std::size(registryInfo.AdapterString))
                : L"";
        GpuAdapterInfo candidate{
            description,
            FormatAdapterLuid(adapter.AdapterLuid),
            adapter.AdapterLuid,
            segmentsAvailable ? segmentInfo.DedicatedVideoMemorySize : 0,
            segmentsAvailable ? segmentInfo.SharedSystemMemorySize : 0,
            adapterTypeAvailable &&
                (adapterType.Value & kHybridIntegratedAdapterFlag) != 0,
        };

        bool matchesFilter =
            filterLower.empty() ||
            Contains(ToLower(candidate.description), filterLower);
        bool betterCandidate =
            !selected || candidate.dedicatedVideoMemory >
                             selected->dedicatedVideoMemory ||
            (candidate.dedicatedVideoMemory ==
                 selected->dedicatedVideoMemory &&
             !candidate.description.empty() &&
             selected->description.empty()) ||
            (candidate.dedicatedVideoMemory ==
                 selected->dedicatedVideoMemory &&
             candidate.description.empty() == selected->description.empty() &&
             candidate.sharedSystemMemory > selected->sharedSystemMemory);
        if (matchesFilter && betterCandidate) {
            selected = std::move(candidate);
        }
    }

    // Stale D3DKMT duplicates can retain the full memory sizes while losing
    // their registry identity. Prefer the DXGI compatibility path instead of
    // caching such an ambiguous adapter.
    return selected && !selected->description.empty() ? selected
                                                       : std::nullopt;
}

std::optional<GpuAdapterInfo> GetDxgiAdapterInfo(
    const std::wstring& filterLower) {
    com_ptr<IDXGIFactory> factory;
    if (FAILED(CreateDXGIFactory(IID_PPV_ARGS(factory.put())))) {
        return std::nullopt;
    }

    DXGI_ADAPTER_DESC selected{};
    bool found = false;
    for (UINT index = 0;; index++) {
        com_ptr<IDXGIAdapter> adapter;
        HRESULT result = factory->EnumAdapters(index, adapter.put());
        if (result == DXGI_ERROR_NOT_FOUND) {
            break;
        }
        if (FAILED(result)) {
            continue;
        }

        DXGI_ADAPTER_DESC description{};
        if (FAILED(adapter->GetDesc(&description))) {
            continue;
        }

        if (!filterLower.empty()) {
            if (Contains(ToLower(description.Description), filterLower)) {
                selected = description;
                found = true;
                break;
            }
        } else if (!found || description.DedicatedVideoMemory >
                                      selected.DedicatedVideoMemory) {
            selected = description;
            found = true;
        }
    }

    if (!found) {
        return std::nullopt;
    }

    return GpuAdapterInfo{
        selected.Description, FormatAdapterLuid(selected.AdapterLuid),
        selected.AdapterLuid,
        selected.DedicatedVideoMemory, selected.SharedSystemMemory, false};
}

std::optional<GpuAdapterInfo> ResolveCurrentGpuAdapterInfo(
    const std::wstring& filterLower,
    PCWSTR* provider = nullptr) {
    auto adapter = GetLiveD3dkmtAdapterInfo(filterLower);
    PCWSTR resolvedProvider = L"D3DKMT";
    if (!adapter) {
        adapter = GetDxgiAdapterInfo(filterLower);
        resolvedProvider = L"DXGI fallback";
    }
    if (provider) {
        *provider = resolvedProvider;
    }
    return adapter;
}

std::optional<GpuAdapterInfo> GetGpuAdapterInfo(
    const std::wstring& adapterFilter) {
    std::wstring filterLower = ToLower(adapterFilter);
    auto now = std::chrono::steady_clock::now();
    if (g_cachedGpuAdapterResolved &&
        g_cachedGpuAdapterFilter == filterLower &&
        now < g_nextGpuAdapterResolve) {
        return g_cachedGpuAdapterInfo;
    }

    std::optional<GpuAdapterInfo> previousAdapter;
    if (g_cachedGpuAdapterFilter &&
        *g_cachedGpuAdapterFilter != filterLower) {
        CloseCachedD3dkmtAdapterHandle();
    } else {
        previousAdapter = g_cachedGpuAdapterInfo;
    }

    g_cachedGpuAdapterFilter = filterLower;
    PCWSTR provider = nullptr;
    auto resolvedAdapter = ResolveCurrentGpuAdapterInfo(filterLower, &provider);
    g_cachedGpuAdapterResolved = true;

    if (!resolvedAdapter) {
        CloseCachedD3dkmtAdapterHandle();
        g_cachedGpuAdapterInfo.reset();
        g_nextGpuAdapterResolve = now + std::chrono::seconds(5);
        if (!previousAdapter) {
            if (filterLower.empty()) {
                Wh_Log(L"No GPU adapter found; retrying automatically");
            } else {
                Wh_Log(L"No GPU adapter matched: %s; retrying automatically",
                       filterLower.c_str());
            }
        }
        return std::nullopt;
    }

    bool adapterChanged =
        !previousAdapter || previousAdapter->luid != resolvedAdapter->luid ||
        previousAdapter->dedicatedVideoMemory !=
            resolvedAdapter->dedicatedVideoMemory ||
        previousAdapter->sharedSystemMemory !=
            resolvedAdapter->sharedSystemMemory ||
        previousAdapter->integrated != resolvedAdapter->integrated;
    if (previousAdapter &&
        !SameLuid(previousAdapter->luidValue, resolvedAdapter->luidValue)) {
        CloseCachedD3dkmtAdapterHandle();
    }
    if (g_lastResolvedGpuAdapterLuid && g_lastResolvedGpuAdapterFilter &&
        *g_lastResolvedGpuAdapterFilter == filterLower &&
        !SameLuid(*g_lastResolvedGpuAdapterLuid,
                  resolvedAdapter->luidValue)) {
        // A driver restart can preserve the adapter name while assigning a new
        // LUID. Existing PDH wildcard counters may keep the old instances, so
        // request one rebuild when the normal adapter refresh confirms it.
        g_gpuAdapterIdentityChanged = true;
    }
    g_lastResolvedGpuAdapterFilter = filterLower;
    g_lastResolvedGpuAdapterLuid = resolvedAdapter->luidValue;
    g_hasResolvedGpuAdapterIdentity = true;
    g_cachedGpuAdapterInfo = std::move(resolvedAdapter);
    g_nextGpuAdapterResolve = now + std::chrono::seconds(60);

    if (!adapterChanged) {
        return g_cachedGpuAdapterInfo;
    }
    Wh_Log(L"Selected GPU (%s): %s, LUID %s, dedicated %.1f GiB, shared %.1f "
           L"GiB, integrated=%d",
           provider, g_cachedGpuAdapterInfo->description.c_str(),
           g_cachedGpuAdapterInfo->luid.c_str(),
           static_cast<double>(g_cachedGpuAdapterInfo->dedicatedVideoMemory) /
               kGiB,
           static_cast<double>(g_cachedGpuAdapterInfo->sharedSystemMemory) /
               kGiB,
           g_cachedGpuAdapterInfo->integrated);
    return g_cachedGpuAdapterInfo;
}

std::optional<std::wstring> ResolveGpuTemperatureAdapterName(
    const ModSettings& settings) {
    auto adapter = GetGpuAdapterInfo(settings.gpuAdapter);
    if (adapter) {
        return adapter->description;
    }
    if (settings.gpuAdapter.empty() && !g_hasResolvedGpuAdapterIdentity) {
        // Preserve HWiNFO-only operation when Windows adapter enumeration has
        // never been available. Once an adapter was resolved, a later failure
        // is treated as transient to avoid selecting another GPU.
        return std::wstring{};
    }
    // Without a resolved Windows adapter identity, generic HWiNFO matching can
    // select another GPU on multi-adapter systems. Leave the temperature
    // unavailable until the short adapter retry succeeds instead.
    return std::nullopt;
}

void DeferGpuTemperatureRetry(LONG status) {
    // This provider is optional: an unsupported perf-data query must not
    // invalidate the adapter identity or the independent GPU/VRAM counters.
    // Reprobe unavailable sensors once a minute, including after a driver
    // replacement that preserves the LUID. Transient failures start at 5 s.
    unsigned exponent = std::min(g_gpuTemperatureRetry.failures, 4u);
    g_gpuTemperatureRetry.failures = exponent + 1;
    bool unsupported = status == kStatusNotImplemented ||
                       status == kStatusNotSupported;
    unsigned delaySeconds = status == 0 || unsupported
                                ? 60u
                                : std::min(5u << exponent, 60u);
    g_gpuTemperatureRetry.nextAttempt =
        std::chrono::steady_clock::now() + std::chrono::seconds(delaySeconds);
    CloseCachedD3dkmtAdapterHandle();
}

std::optional<D3DKMT_HANDLE> GetD3dkmtAdapterHandle(
    const GpuAdapterInfo& adapter) {
    if (g_cachedD3dkmtAdapterHandle &&
        SameLuid(g_cachedD3dkmtAdapterLuid, adapter.luidValue)) {
        return g_cachedD3dkmtAdapterHandle;
    }

    CloseCachedD3dkmtAdapterHandle();
    D3DKMT_OPENADAPTERFROMLUID openAdapter{};
    openAdapter.AdapterLuid = adapter.luidValue;
    LONG status = g_d3dkmtOpenAdapterFromLuid(&openAdapter);
    if (status != 0 || !openAdapter.hAdapter) {
        DeferGpuTemperatureRetry(status != 0 ? status : kStatusInvalidHandle);
        return std::nullopt;
    }
    g_cachedD3dkmtAdapterHandle = openAdapter.hAdapter;
    g_cachedD3dkmtAdapterLuid = adapter.luidValue;
    return g_cachedD3dkmtAdapterHandle;
}

std::optional<D3DKMT_ADAPTER_PERFDATA> ReadGpuPerfData(
    const ModSettings& settings) {
    if (!g_d3dkmtOpenAdapterFromLuid || !g_d3dkmtQueryAdapterInfo ||
        !g_d3dkmtCloseAdapter) {
        return std::nullopt;
    }

    auto adapter = GetGpuAdapterInfo(settings.gpuAdapter);
    if (!adapter) {
        return std::nullopt;
    }

    if (!g_gpuTemperatureRetry.adapterLuid ||
        !SameLuid(*g_gpuTemperatureRetry.adapterLuid, adapter->luidValue)) {
        CloseCachedD3dkmtAdapterHandle();
        g_gpuTemperatureRetry = {};
        g_gpuTemperatureRetry.adapterLuid = adapter->luidValue;
    }
    if (std::chrono::steady_clock::now() <
        g_gpuTemperatureRetry.nextAttempt) {
        return std::nullopt;
    }

    auto adapterHandle = GetD3dkmtAdapterHandle(*adapter);
    if (!adapterHandle) {
        return std::nullopt;
    }

    D3DKMT_ADAPTER_PERFDATA perfData{};
    D3DKMT_QUERYADAPTERINFO queryInfo{};
    queryInfo.hAdapter = *adapterHandle;
    queryInfo.Type = kAdapterPerfDataQueryType;
    queryInfo.pPrivateDriverData = &perfData;
    queryInfo.PrivateDriverDataSize = sizeof(perfData);

    LONG status = g_d3dkmtQueryAdapterInfo(&queryInfo);
    // The driver reports tenths of a degree Celsius. Zero means unavailable;
    // reject values above 200 C as invalid driver data.
    if (status != 0 || perfData.Temperature == 0 ||
        perfData.Temperature > 2000) {
        DeferGpuTemperatureRetry(status);
        return std::nullopt;
    }

    g_gpuTemperatureRetry.failures = 0;
    g_gpuTemperatureRetry.nextAttempt = {};
    return perfData;
}

void ReadWindowsGpuTemperature(MetricsSnapshot& snapshot,
                               const ModSettings& settings) {
    if (snapshot.gpuTemp) {
        return;
    }
    if (auto perfData = ReadGpuPerfData(settings)) {
        snapshot.gpuTemp = perfData->Temperature / 10.0;
        snapshot.gpuTempProvider = TemperatureProvider::WindowsD3dkmt;
        snapshot.gpuFanRpm = perfData->FanRPM;
    }
}

bool MatchesGpuAdapter(const std::wstring& instance,
                       const std::optional<GpuAdapterInfo>& adapter) {
    return !adapter || Contains(ToLower(instance), adapter->luid);
}

// Lets LibreHardwareMonitor's thread, if these settings need it, start before
// the next sample instead of during it.
void PrepareTemperatures(const ModSettings& settings) {
    if (settings.temperatureSource == TemperatureSource::Auto ||
        settings.temperatureSource == TemperatureSource::LibreHardwareMonitor) {
        MetricsSnapshot unused;
        ReadTemperatures(unused, settings);
    }
}

void CloseMetricSources();

constexpr auto kPdhCounterRetryInterval = std::chrono::seconds(30);
constexpr auto kPdhRecoveryRetryDelay = std::chrono::seconds(1);
constexpr auto kPdhRecoveryCooldown = std::chrono::seconds(60);
constexpr uint32_t kPdhReadFailureThreshold = 3;

void CloseGpuEngineRecoveryProbe() {
    if (g_gpuEngineRecoveryProbe.query) {
        PdhCloseQuery(g_gpuEngineRecoveryProbe.query);
    }
    g_gpuEngineRecoveryProbe = {};
}

void ClosePdhQuery() {
    CloseGpuEngineRecoveryProbe();
    g_consecutiveInvalidGpuSamples = 0;
    if (g_pdhQuery) {
        PdhCloseQuery(g_pdhQuery);
        g_pdhQuery = nullptr;
    }
    g_gpuCounter = nullptr;
    g_vramCounter = nullptr;
    g_sharedVramCounter = nullptr;
    g_processVramCounter = nullptr;
}

void CloseCpuPdhQuery() {
    if (g_cpuPdhQuery) {
        PdhCloseQuery(g_cpuPdhQuery);
        g_cpuPdhQuery = nullptr;
    }
    g_cpuUtilityCounter = nullptr;
    g_cpuPerformanceCounter = nullptr;
    g_thermalZoneCounter = nullptr;
}

void RecreatePdhSources(PCWSTR reason,
                        PDH_STATUS status,
                        std::chrono::steady_clock::time_point now) {
    if (status == ERROR_SUCCESS) {
        Wh_Log(L"Recreating GPU performance counters after %s", reason);
    } else {
        Wh_Log(L"Recreating GPU performance counters after %s: %08X",
               reason, status);
    }

    ClosePdhQuery();
    InvalidateGpuAdapterCache();
    g_consecutivePdhReadFailures = 0;
    g_nextPdhCounterRetry = now + kPdhRecoveryRetryDelay;
    g_nextPdhRecovery = now + kPdhRecoveryCooldown;
}

void RecordPdhReadFailure(PCWSTR reason,
                          PDH_STATUS status = ERROR_SUCCESS) {
    g_consecutivePdhReadFailures =
        std::min(g_consecutivePdhReadFailures + 1,
                 kPdhReadFailureThreshold);

    auto now = std::chrono::steady_clock::now();
    if (g_consecutivePdhReadFailures < kPdhReadFailureThreshold ||
        now < g_nextPdhRecovery) {
        return;
    }

    RecreatePdhSources(reason, status, now);
}

void RecordPdhReadSuccess() {
    g_consecutivePdhReadFailures = 0;
}

bool AddPdhCounter(PDH_HQUERY query,
                   PDH_HCOUNTER& counter,
                   PCWSTR path,
                   PCWSTR description) {
    if (counter) {
        return false;
    }

    PDH_HCOUNTER newCounter = nullptr;
    PDH_STATUS status =
        PdhAddEnglishCounterW(query, path, 0, &newCounter);
    if (status != ERROR_SUCCESS) {
        Wh_Log(L"Adding the %s counter failed: %08X", description, status);
        return false;
    }

    counter = newCounter;
    return true;
}

bool NeedsWindowsThermalZones(const ModSettings& settings) {
    return settings.temperatureSource == TemperatureSource::Auto ||
           settings.temperatureSource == TemperatureSource::WindowsNative;
}

bool EnsureCpuPdhQuery(const ModSettings& settings) {
    auto now = std::chrono::steady_clock::now();
    bool needsThermal = NeedsWindowsThermalZones(settings);
    if (!needsThermal && g_thermalZoneCounter) {
        PdhRemoveCounter(g_thermalZoneCounter);
        g_thermalZoneCounter = nullptr;
    }
    if (!settings.detailsPanel && g_cpuPerformanceCounter) {
        PdhRemoveCounter(g_cpuPerformanceCounter);
        g_cpuPerformanceCounter = nullptr;
    }
    if (g_cpuPdhQuery && g_cpuUtilityCounter &&
        (!needsThermal || g_thermalZoneCounter) &&
        (!settings.detailsPanel || g_cpuPerformanceCounter)) {
        return false;
    }
    if (now < g_nextCpuPdhCounterRetry) {
        return false;
    }
    g_nextCpuPdhCounterRetry = now + kPdhCounterRetryInterval;
    bool created = false;
    if (!g_cpuPdhQuery) {
        if (PdhOpenQueryW(nullptr, 0, &g_cpuPdhQuery) != ERROR_SUCCESS) {
            g_cpuPdhQuery = nullptr;
            return false;
        }
        created = true;
    }
    bool added = AddPdhCounter(
        g_cpuPdhQuery, g_cpuUtilityCounter,
        L"\\Processor Information(_Total)\\% Processor Utility", L"CPU utility");
    if (needsThermal) {
        added |= AddPdhCounter(
            g_cpuPdhQuery, g_thermalZoneCounter,
            L"\\Thermal Zone Information(*)\\Temperature", L"Windows thermal-zone");
    }
    if (settings.detailsPanel) {
        added |= AddPdhCounter(
            g_cpuPdhQuery, g_cpuPerformanceCounter,
            L"\\Processor Information(_Total)\\% Processor Performance",
            L"CPU speed");
    }
    if (!g_cpuUtilityCounter && !g_thermalZoneCounter &&
        !g_cpuPerformanceCounter) {
        CloseCpuPdhQuery();
        return false;
    }
    if (created || added) {
        PdhCollectQueryData(g_cpuPdhQuery);
    }
    return created || added;
}

bool EnsurePdhQuery() {
    auto now = std::chrono::steady_clock::now();
    if (g_pdhQuery && g_gpuCounter && g_vramCounter && g_sharedVramCounter) {
        return false;
    }
    if (now < g_nextPdhCounterRetry) {
        return false;
    }
    g_nextPdhCounterRetry = now + kPdhCounterRetryInterval;
    bool created = false;
    if (!g_pdhQuery) {
        if (PdhOpenQueryW(nullptr, 0, &g_pdhQuery) != ERROR_SUCCESS) {
            g_pdhQuery = nullptr;
            return false;
        }
        created = true;
    }
    bool added = AddPdhCounter(
        g_pdhQuery, g_gpuCounter,
        L"\\GPU Engine(*)\\Utilization Percentage", L"GPU usage");
    added |= AddPdhCounter(
        g_pdhQuery, g_vramCounter,
        L"\\GPU Adapter Memory(*)\\Dedicated Usage", L"VRAM usage");
    added |= AddPdhCounter(
        g_pdhQuery, g_sharedVramCounter,
        L"\\GPU Adapter Memory(*)\\Shared Usage", L"shared GPU-memory usage");
    if (!g_gpuCounter && !g_vramCounter && !g_sharedVramCounter) {
        ClosePdhQuery();
        return false;
    }
    if (created || added) {
        PdhCollectQueryData(g_pdhQuery);
    }
    return created || added;
}

PDH_STATUS ReadPdhArray(PDH_HCOUNTER counter,
                        std::vector<uint8_t>& buffer,
                        DWORD& itemCount) {
    if (!counter) {
        return PDH_CSTATUS_NO_COUNTER;
    }
    // GPU wildcard instances can appear or disappear between the sizing call
    // and the data call. PDH_MORE_DATA on a later call is a normal resize race,
    // not evidence that the provider or display driver is broken.
    constexpr int kMaxArrayReadAttempts = 4;
    DWORD bufferSize = 0;
    PDH_STATUS status = static_cast<PDH_STATUS>(PDH_MORE_DATA);
    for (int attempt = 0; attempt < kMaxArrayReadAttempts; attempt++) {
        itemCount = 0;
        auto* items = bufferSize
                          ? reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(
                                buffer.data())
                          : nullptr;
        status = PdhGetFormattedCounterArrayW(
            counter, PDH_FMT_DOUBLE, &bufferSize, &itemCount, items);
        if (status == ERROR_SUCCESS) {
            if (!bufferSize) {
                buffer.clear();
                itemCount = 0;
            }
            return ERROR_SUCCESS;
        }
        if (status != static_cast<PDH_STATUS>(PDH_MORE_DATA) || !bufferSize) {
            return status;
        }
        buffer.resize(bufferSize);
    }
    return status;
}

bool IsHardPdhArrayFailure(PDH_STATUS status) {
    // A wildcard list can keep growing through all bounded buffer retries.
    // Skip that sample; it is not evidence that the query itself is broken.
    return status != ERROR_SUCCESS &&
           status != static_cast<PDH_STATUS>(PDH_NO_DATA) &&
           status != static_cast<PDH_STATUS>(PDH_CSTATUS_NO_INSTANCE) &&
           status != static_cast<PDH_STATUS>(PDH_MORE_DATA);
}

void ReadWindowsThermalZones(MetricsSnapshot& snapshot,
                             const ModSettings& settings) {
    if (snapshot.cpuTemp || !g_thermalZoneCounter) {
        return;
    }

    std::vector<uint8_t> buffer;
    DWORD itemCount = 0;
    if (ReadPdhArray(g_thermalZoneCounter, buffer, itemCount) !=
        ERROR_SUCCESS) {
        return;
    }

    std::wstring filter = ToLower(settings.windowsThermalZoneFilter);
    auto* items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buffer.data());
    double aggregate = 0.0;
    size_t validCount = 0;

    for (DWORD i = 0; i < itemCount; i++) {
        const auto& item = items[i];
        const auto& value = item.FmtValue;
        if (value.CStatus != PDH_CSTATUS_VALID_DATA &&
            value.CStatus != PDH_CSTATUS_NEW_DATA) {
            continue;
        }

        std::wstring instance = item.szName ? ToLower(item.szName) : L"";
        if (!filter.empty() && !Contains(instance, filter)) {
            continue;
        }

        // This counter is reported in Kelvin. Match Taskbar Clock
        // Customization by rejecting dead zones below 200 K, and reject values
        // above the module's supported 200 °C ceiling as corrupt data.
        double kelvin = value.doubleValue;
        if (!std::isfinite(kelvin) || kelvin < 200.0 || kelvin > 473.15) {
            continue;
        }

        double celsius = kelvin - 273.15;
        if (settings.windowsThermalZoneAggregation ==
            ThermalZoneAggregation::Hottest) {
            aggregate = validCount ? std::max(aggregate, celsius) : celsius;
        } else {
            aggregate += celsius;
        }
        validCount++;
    }

    if (!validCount) {
        return;
    }

    if (settings.windowsThermalZoneAggregation ==
        ThermalZoneAggregation::Average) {
        aggregate /= validCount;
    }
    snapshot.cpuTemp = aggregate;
    snapshot.cpuTempProvider = TemperatureProvider::WindowsThermalZones;
}

std::optional<double> ReadGpuUsage(
    PDH_HCOUNTER counter,
    const std::optional<GpuAdapterInfo>& adapter,
    PDH_STATUS& readStatus,
    bool& adapterInstanceFound) {
    adapterInstanceFound = false;
    std::vector<uint8_t> buffer;
    DWORD itemCount = 0;
    readStatus = ReadPdhArray(counter, buffer, itemCount);
    if (readStatus == static_cast<PDH_STATUS>(PDH_NO_DATA) ||
        readStatus == static_cast<PDH_STATUS>(PDH_CSTATUS_NO_INSTANCE)) {
        return std::nullopt;
    }
    if (readStatus != ERROR_SUCCESS) {
        return std::nullopt;
    }

    auto* items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buffer.data());
    std::unordered_map<std::wstring, double> engineTotals;
    bool found = false;
    for (DWORD i = 0; i < itemCount; i++) {
        std::wstring instance = items[i].szName ? items[i].szName : L"";
        if (!MatchesGpuAdapter(instance, adapter)) {
            continue;
        }
        adapterInstanceFound = true;
        const auto& value = items[i].FmtValue;
        if ((value.CStatus != PDH_CSTATUS_VALID_DATA &&
             value.CStatus != PDH_CSTATUS_NEW_DATA) ||
            !std::isfinite(value.doubleValue) || value.doubleValue < 0.0) {
            continue;
        }
        size_t luidPosition = instance.find(L"luid_");
        std::wstring engineKey =
            luidPosition == std::wstring::npos ? instance
                                                : instance.substr(luidPosition);
        engineTotals[engineKey] += value.doubleValue;
        found = true;
    }

    double busiestEngine = 0.0;
    for (const auto& [engine, usage] : engineTotals) {
        busiestEngine = std::max(busiestEngine, usage);
    }
    if (found) {
        return std::clamp(busiestEngine, 0.0, 100.0);
    }
    // Absence alone cannot distinguish a parked adapter from a stale query.
    // The caller may report idle only when this adapter's memory counter works.
    return std::nullopt;
}

std::optional<double> ReadCpuUtility() {
    if (!g_cpuUtilityCounter) {
        return std::nullopt;
    }
    PDH_FMT_COUNTERVALUE value{};
    PDH_STATUS status = PdhGetFormattedCounterValue(
        g_cpuUtilityCounter, PDH_FMT_DOUBLE, nullptr, &value);
    if (status != ERROR_SUCCESS ||
        (value.CStatus != PDH_CSTATUS_VALID_DATA &&
         value.CStatus != PDH_CSTATUS_NEW_DATA) ||
        !std::isfinite(value.doubleValue) || value.doubleValue < 0.0) {
        return std::nullopt;
    }
    return std::clamp(value.doubleValue, 0.0, 100.0);
}

std::optional<double> ReadVramUsedBytes(
    PDH_HCOUNTER counter,
    const std::optional<GpuAdapterInfo>& adapter,
    PDH_STATUS& readStatus) {
    std::vector<uint8_t> buffer;
    DWORD itemCount = 0;
    readStatus = ReadPdhArray(counter, buffer, itemCount);
    if (readStatus != ERROR_SUCCESS) {
        return std::nullopt;
    }

    auto* items = reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buffer.data());
    double total = 0.0;
    bool found = false;
    for (DWORD i = 0; i < itemCount; i++) {
        const auto& value = items[i].FmtValue;
        if ((value.CStatus != PDH_CSTATUS_VALID_DATA &&
             value.CStatus != PDH_CSTATUS_NEW_DATA) ||
            !std::isfinite(value.doubleValue) || value.doubleValue < 0.0) {
            continue;
        }
        std::wstring instance = items[i].szName ? items[i].szName : L"";
        if (!MatchesGpuAdapter(instance, adapter)) {
            continue;
        }
        total += value.doubleValue;
        found = true;
    }
    return found ? std::optional<double>(total) : std::nullopt;
}

// Confirm a stale query with an independent, instantaneous memory counter.
// An absent/parked GPU in both queries is NOT a reason to tear down the query.
void RecoverFromMissingGpuSample(const GpuAdapterInfo& adapter,
                                  bool sharedMemory) {
    auto now = std::chrono::steady_clock::now();
    if (now < g_nextPdhRecovery) {
        return;
    }
    g_nextPdhRecovery = now + kPdhRecoveryCooldown;

    PDH_HQUERY probe = nullptr;
    if (PdhOpenQueryW(nullptr, 0, &probe) != ERROR_SUCCESS) {
        return;
    }
    struct QueryGuard {
        PDH_HQUERY query;
        ~QueryGuard() { PdhCloseQuery(query); }
    } guard{probe};
    PDH_HCOUNTER counter = nullptr;
    PCWSTR path = sharedMemory ? L"\\GPU Adapter Memory(*)\\Shared Usage"
                               : L"\\GPU Adapter Memory(*)\\Dedicated Usage";
    if (PdhAddEnglishCounterW(probe, path, 0, &counter) != ERROR_SUCCESS ||
        PdhCollectQueryData(probe) != ERROR_SUCCESS) {
        return;
    }
    PDH_STATUS status = ERROR_SUCCESS;
    if (ReadVramUsedBytes(counter, adapter, status)) {
        RecreatePdhSources(L"fresh query confirmed stale GPU counters",
                           ERROR_SUCCESS, now);
    }
}

// A successful array read can still contain only invalid CStatus values.
// Confirm that a fresh engine query works before discarding the old query.
// Rate counters need a baseline and a later worker tick, not two instant collects.
void RecoverFromInvalidGpuSample(const GpuAdapterInfo& adapter,
                                 const ModSettings& settings) {
    g_consecutiveInvalidGpuSamples = std::min(
        g_consecutiveInvalidGpuSamples + 1, kPdhReadFailureThreshold);
    auto now = std::chrono::steady_clock::now();
    auto& probe = g_gpuEngineRecoveryProbe;
    if (probe.query) {
        if (!SameLuid(probe.adapterLuid, adapter.luidValue)) {
            CloseGpuEngineRecoveryProbe();
            return;
        }
        if (now < probe.nextSample) return;
        PDH_STATUS status = PdhCollectQueryData(probe.query);
        bool instanceFound = false;
        bool fresh = status == ERROR_SUCCESS &&
                     ReadGpuUsage(probe.counter, adapter, status, instanceFound).has_value();
        CloseGpuEngineRecoveryProbe();
        if (fresh) {
            RecreatePdhSources(L"fresh query confirmed invalid GPU engine samples",
                               ERROR_SUCCESS, now);
        }
        return;
    }
    if (g_consecutiveInvalidGpuSamples < kPdhReadFailureThreshold || now < g_nextPdhRecovery) return;
    g_nextPdhRecovery = now + kPdhRecoveryCooldown;
    if (PdhOpenQueryW(nullptr, 0, &probe.query) != ERROR_SUCCESS) {
        CloseGpuEngineRecoveryProbe();
        return;
    }
    if (PdhAddEnglishCounterW(probe.query, L"\\GPU Engine(*)\\Utilization Percentage", 0,
                             &probe.counter) != ERROR_SUCCESS ||
        PdhCollectQueryData(probe.query) != ERROR_SUCCESS) {
        CloseGpuEngineRecoveryProbe();
        return;
    }
    probe.adapterLuid = adapter.luidValue;
    probe.nextSample = now + std::chrono::seconds(settings.updateInterval);
}

bool LooksLikeIntegratedGpu(const GpuAdapterInfo& adapter) {
    if (adapter.integrated || adapter.dedicatedVideoMemory == 0) {
        return true;
    }

    // Some WDDM drivers don't set HybridIntegrated. A small hardware carve-out
    // plus a larger shared pool is the stable signal; the explicit setting is
    // available for unusual adapters instead of maintaining a GPU name list.
    constexpr uint64_t kMaximumIntegratedCarveout = 512ull * 1024 * 1024;
    return adapter.dedicatedVideoMemory <= kMaximumIntegratedCarveout &&
           adapter.sharedSystemMemory > adapter.dedicatedVideoMemory;
}

bool UseSharedGpuMemory(const GpuAdapterInfo& adapter,
                        const ModSettings& settings) {
    switch (settings.gpuMemoryMode) {
        case GpuMemoryMode::Dedicated:
            return false;
        case GpuMemoryMode::Shared:
            return true;
        case GpuMemoryMode::Auto:
        default:
            return adapter.sharedSystemMemory > 0 &&
                   LooksLikeIntegratedGpu(adapter);
    }
}

bool IsSoftPdhArrayAbsence(PDH_STATUS status) {
    return status == ERROR_SUCCESS ||
           status == static_cast<PDH_STATUS>(PDH_NO_DATA) ||
           status == static_cast<PDH_STATUS>(PDH_CSTATUS_NO_INSTANCE);
}

void ReadPdhMetrics(MetricsSnapshot& snapshot, const ModSettings& settings) {
    bool cpuPrimed = EnsureCpuPdhQuery(settings);
    if (g_cpuPdhQuery && !cpuPrimed) {
        if (PdhCollectQueryData(g_cpuPdhQuery) == ERROR_SUCCESS) {
            // The apps of the details panel add up to the time-based number.
            auto cpuUtility = settings.detailsPanel ? std::optional<double>{}
                                                    : ReadCpuUtility();
            if (cpuUtility) {
                snapshot.cpu = *cpuUtility;
                snapshot.cpuAvailable = true;
            }
        } else {
            CloseCpuPdhQuery();
            g_nextCpuPdhCounterRetry =
                std::chrono::steady_clock::now() + kPdhCounterRetryInterval;
        }
    }
    // Never publish a rate value from two collects in the same tick. CPU/RAM
    // remain available while the independent GPU query establishes a baseline.
    if (EnsurePdhQuery()) {
        return;
    }
    if (!g_pdhQuery) {
        return;
    }

    PDH_STATUS collectStatus = PdhCollectQueryData(g_pdhQuery);
    if (collectStatus != ERROR_SUCCESS) {
        CloseGpuEngineRecoveryProbe();
        g_consecutiveInvalidGpuSamples = 0;
        RecordPdhReadFailure(L"collection", collectStatus);
        return;
    }

    auto adapter = GetGpuAdapterInfo(settings.gpuAdapter);
    if (std::exchange(g_gpuAdapterIdentityChanged, false)) {
        RecreatePdhSources(L"confirmed GPU adapter LUID change", ERROR_SUCCESS,
                           std::chrono::steady_clock::now());
        return;
    }
    PDH_STATUS gpuReadStatus = ERROR_SUCCESS;
    bool gpuAdapterInstanceFound = false;
    auto gpuUsage = adapter
                        ? ReadGpuUsage(g_gpuCounter, adapter, gpuReadStatus,
                                       gpuAdapterInstanceFound)
                        : std::optional<double>{};
    uint64_t vramTotalBytes = 0;
    PDH_HCOUNTER vramCounter = nullptr;
    if (adapter) {
        if (UseSharedGpuMemory(*adapter, settings)) {
            vramTotalBytes = adapter->sharedSystemMemory;
            vramCounter = g_sharedVramCounter;
        } else {
            vramTotalBytes = adapter->dedicatedVideoMemory;
            vramCounter = g_vramCounter;
        }
    }
    PDH_STATUS vramReadStatus = ERROR_SUCCESS;
    auto vramUsedBytes = ReadVramUsedBytes(vramCounter, adapter,
                                           vramReadStatus);
    bool vramAvailable = vramTotalBytes > 0 && vramUsedBytes.has_value();
    if (vramAvailable) {
        snapshot.vramUsedGb = *vramUsedBytes / kGiB;
        snapshot.vramTotalGb = static_cast<double>(vramTotalBytes) / kGiB;
        snapshot.vram = std::clamp(
            snapshot.vramUsedGb / snapshot.vramTotalGb * 100.0, 0.0, 100.0);
        snapshot.vramAvailable = true;
    }

    if (gpuUsage) {
        snapshot.gpu = *gpuUsage;
        snapshot.gpuAvailable = true;
    } else if (vramAvailable && g_gpuCounter && !gpuAdapterInstanceFound &&
               IsSoftPdhArrayAbsence(gpuReadStatus)) {
        // A working memory counter identifies a healthy idle/parked adapter.
        snapshot.gpu = 0.0;
        snapshot.gpuAvailable = true;
    }

    bool hardReadFailure =
        (g_gpuCounter && IsHardPdhArrayFailure(gpuReadStatus)) ||
        (vramCounter && IsHardPdhArrayFailure(vramReadStatus));
    bool adapterSampleMissing = adapter &&
                                 vramCounter && vramTotalBytes > 0 &&
                                 !vramAvailable &&
                                 IsSoftPdhArrayAbsence(vramReadStatus);
    if (hardReadFailure) {
        CloseGpuEngineRecoveryProbe();
        g_consecutiveInvalidGpuSamples = 0;
        RecordPdhReadFailure(L"counter read");
    } else {
        RecordPdhReadSuccess();
        bool invalidEngineSample = adapter && g_gpuCounter &&
                                   gpuAdapterInstanceFound && !gpuUsage &&
                                   IsSoftPdhArrayAbsence(gpuReadStatus);
        if (invalidEngineSample && vramAvailable) {
            RecoverFromInvalidGpuSample(*adapter, settings);
        } else {
            CloseGpuEngineRecoveryProbe();
            g_consecutiveInvalidGpuSamples = 0;
        }
        if (adapterSampleMissing) {
            RecoverFromMissingGpuSample(*adapter,
                                        UseSharedGpuMemory(*adapter, settings));
        }
    }
}

// Accessed only on the metrics worker thread.
struct NetworkCounterState {
    std::unordered_map<uint64_t, std::pair<uint64_t, uint64_t>> previous;
    SampleTime time{};
};
NetworkCounterState g_networkCounters;

void AccumulateNetworkSample(MetricsSnapshot& snapshot,
                             NetworkCounterState& state,
                             const MIB_IF_ROW2* rows,
                             size_t count,
                             SampleTime now) {
    snapshot.netAvailable = false;
    snapshot.netDownBytes = snapshot.netUpBytes = 0;
    decltype(state.previous) current;
    double received = 0, sent = 0;
    bool comparable = false;
    for (size_t i = 0; i < count; ++i) {
        const auto& row = rows[i];
        if (!row.InterfaceAndOperStatusFlags.HardwareInterface ||
            row.InterfaceAndOperStatusFlags.FilterInterface ||
            row.OperStatus != IfOperStatusUp ||
            row.Type == IF_TYPE_SOFTWARE_LOOPBACK) {
            continue;
        }
        current[row.InterfaceLuid.Value] = {row.InOctets, row.OutOctets};
        auto it = state.previous.find(row.InterfaceLuid.Value);
        // Missing/reset adapters establish a baseline, never a false zero.
        if (it != state.previous.end() && row.InOctets >= it->second.first &&
            row.OutOctets >= it->second.second) {
            comparable = true;
            received += static_cast<double>(row.InOctets - it->second.first);
            sent += static_cast<double>(row.OutOctets - it->second.second);
        }
    }
    double seconds = std::chrono::duration<double>(now - state.time).count();
    if (comparable && state.time != SampleTime{} && seconds >= 0.2) {
        snapshot.netDownBytes = received / seconds;
        snapshot.netUpBytes = sent / seconds;
        snapshot.netAvailable = true;
    }
    state.previous = std::move(current);
    state.time = now;
}

void ReadNetwork(MetricsSnapshot& snapshot) {
    MIB_IF_TABLE2* table = nullptr;
    if (GetIfTable2(&table) != NO_ERROR || !table) {
        g_networkCounters = {};
        snapshot.netAvailable = false;
        snapshot.netDownBytes = snapshot.netUpBytes = 0;
        return;
    }
    // Release the API allocation even if building the baseline throws.
    std::unique_ptr<MIB_IF_TABLE2, decltype(&FreeMibTable)> owner(table,
                                                                  FreeMibTable);
    AccumulateNetworkSample(snapshot, g_networkCounters, table->Table,
                            table->NumEntries, SampleTime::clock::now());
}

MetricsSnapshot CollectMetrics(const ModSettings& settings) {
    MetricsSnapshot snapshot;
    snapshot.capturedAt = std::chrono::steady_clock::now();
    if (auto cpu = ReadCpuUsage()) {
        snapshot.cpu = *cpu;
        snapshot.cpuAvailable = true;
    }
    ReadMemory(snapshot);
    if (settings.showNetwork) {
        ReadNetwork(snapshot);
    } else {
        g_networkCounters = {};
    }
    ReadPdhMetrics(snapshot, settings);
    ReadTemperatures(snapshot, settings);
    return snapshot;
}

PCWSTR TemperatureProviderName(TemperatureProvider provider) {
    switch (provider) {
        case TemperatureProvider::HwInfoSharedMemory:
            return L"HWiNFO Shared Memory";
        case TemperatureProvider::HwInfoGadgetRegistry:
            return L"HWiNFO Gadget Registry";
        case TemperatureProvider::CoreTempSharedMemory:
            return L"Core Temp Shared Memory";
        case TemperatureProvider::LibreHardwareMonitor:
            return L"LibreHardwareMonitor";
        case TemperatureProvider::WindowsD3dkmt:
            return L"Windows D3DKMT";
        case TemperatureProvider::WindowsThermalZones:
            return L"Windows thermal zones";
        case TemperatureProvider::None:
        default:
            return L"unavailable";
    }
}

void PostTaskbarRefresh(bool refreshSystemState = false) {
    HWND window = g_notificationWindow.load();
    UINT message = g_taskbarRefreshMessage.load();
    if (window && message && !g_unloading) {
        // No pointers or module delegates outlive this numeric message.
        PostMessageW(window, message, refreshSystemState ? 1 : 0, 0);
    }
}

void PublishMetrics(MetricsSnapshot snapshot) {
    {
        std::lock_guard lock(g_metricsMutex);
        g_latestMetricsSequence++;
        g_publishedMetrics.push_back(
            {g_latestMetricsSequence, std::move(snapshot)});
        while (g_publishedMetrics.size() > kMaximumPublishedMetrics) {
            g_publishedMetrics.pop_front();
        }
    }
    PostTaskbarRefresh();
}

bool GetMetricsSince(uint64_t afterSequence,
                     MetricsSnapshot& latestSnapshot,
                     uint64_t& latestSequence,
                     std::vector<MetricsSnapshot>& newSnapshots) {
    std::lock_guard lock(g_metricsMutex);
    if (g_publishedMetrics.empty()) {
        return false;
    }
    latestSnapshot = g_publishedMetrics.back().snapshot;
    latestSequence = g_publishedMetrics.back().sequence;
    for (const PublishedMetricsSnapshot& published : g_publishedMetrics) {
        if (published.sequence > afterSequence) {
            newSnapshots.push_back(published.snapshot);
        }
    }
    return true;
}

SampleTime AdvanceSampleDeadline(SampleTime previous,
                                  SampleTime now,
                                  std::chrono::seconds interval) {
    // Skip missed deadlines instead of collecting catch-up bursts. Timestamps
    // preserve the resulting gap in the graph, without stretching its axis.
    if (previous > now) {
        return previous;
    }
    return previous + interval * ((now - previous) / interval + 1);
}

// While a details panel is open, totals and apps describe the same seconds.
std::chrono::seconds MetricsInterval(const ModSettings& settings) {
    return std::chrono::seconds(g_panelOpen ? g_panelPeriod.load()
                                            : settings.updateInterval);
}

void MetricsWorkerProc() {
    // An exception that left this thread would end Explorer. The interrupted
    // step is skipped and the next one starts from the usual state.
    bool failureLogged = false;
    auto guarded = [&failureLogged](auto step) {
        try {
            step();
        } catch (...) {
            if (!failureLogged) {
                Wh_Log(L"Metrics sample skipped on an error, for example for "
                       L"lack of memory");
                failureLogged = true;
            }
        }
    };
    auto appliedSettings = CurrentSettings();
    guarded([&] {
        ReadCpuUsage();
        EnsureCpuPdhQuery(*appliedSettings);
        EnsurePdhQuery();
        PrepareTemperatures(*appliedSettings);
    });

    auto nextSample = std::chrono::steady_clock::now() +
                      std::chrono::milliseconds(250);
    bool waitFailureLogged = false;
    bool providersLogged = false;
    TemperatureProvider lastCpuProvider = TemperatureProvider::None;
    TemperatureProvider lastGpuProvider = TemperatureProvider::None;
    while (!g_stopMetricsWorker) {
        auto settings = CurrentSettings();
        auto remaining = std::chrono::ceil<std::chrono::milliseconds>(
            nextSample - std::chrono::steady_clock::now());
        DWORD waitMilliseconds = static_cast<DWORD>(
            std::clamp<int64_t>(remaining.count(), 0, 10000));
        DWORD waitResult =
            WaitForSingleObject(g_metricsWorkerWakeEvent, waitMilliseconds);
        if (g_stopMetricsWorker) {
            break;
        }
        if (waitResult == WAIT_FAILED) {
            if (!waitFailureLogged) {
                Wh_Log(L"Metrics worker wait failed: %u", GetLastError());
                waitFailureLogged = true;
            }
            std::this_thread::sleep_for(std::chrono::seconds(1));
        } else if (waitResult == WAIT_OBJECT_0) {
            settings = CurrentSettings();
            if (settings == appliedSettings) {
                // A details panel has opened; the settings are the same.
                guarded(PreparePanelSources);
                nextSample = std::min(nextSample,
                                      std::chrono::steady_clock::now() +
                                          MetricsInterval(*settings));
                continue;
            }
            appliedSettings = settings;
            guarded([&] {
                KeepPanelSampler(settings->detailsPanel &&
                                 settings->panelBackground);
                WakePanelSampler();
                ReadCpuUsage();
                InvalidateGpuAdapterCache();
                g_gpuTemperatureRetry = {};
                g_nextCpuPdhCounterRetry = {};
                RetireLhmWorker();
                EnsureCpuPdhQuery(*settings);
                EnsurePdhQuery();
                PrepareTemperatures(*settings);
            });
            // No near-zero settings-change sample. The next measurement gets
            // a complete interval, while the UI may re-render the last sample.
            nextSample =
                std::chrono::steady_clock::now() + MetricsInterval(*settings);
            continue;
        } else {
            waitFailureLogged = false;
        }

        settings = CurrentSettings();
        guarded([&] {
            auto snapshot = CollectMetrics(*settings);
            if (!providersLogged ||
                snapshot.cpuTempProvider != lastCpuProvider ||
                snapshot.gpuTempProvider != lastGpuProvider) {
                Wh_Log(L"Temperature providers: CPU=%s, GPU=%s",
                       TemperatureProviderName(snapshot.cpuTempProvider),
                       TemperatureProviderName(snapshot.gpuTempProvider));
                lastCpuProvider = snapshot.cpuTempProvider;
                lastGpuProvider = snapshot.gpuTempProvider;
                providersLogged = true;
            }
            RecordPanelSample(snapshot, *settings);
            PublishMetrics(std::move(snapshot));
            failureLogged = false;
        });
        nextSample = AdvanceSampleDeadline(
            nextSample, std::chrono::steady_clock::now(),
            MetricsInterval(*settings));
    }
    CloseMetricSources();
}

bool StartMetricsWorker() {
    std::lock_guard lock(g_metricsWorkerMutex);
    if (g_metricsWorker) {
        return true;
    }
    if (g_unloading) {
        return false;
    }

    g_metricsWorkerWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_metricsWorkerWakeEvent) {
        Wh_Log(L"Creating metrics worker event failed: %u", GetLastError());
        return false;
    }

    {
        std::lock_guard metricsLock(g_metricsMutex);
        g_publishedMetrics.clear();
        g_latestMetricsSequence = 0;
    }
    g_stopMetricsWorker = false;
    try {
        g_metricsWorker.emplace(MetricsWorkerProc);
    } catch (...) {
        CloseHandle(g_metricsWorkerWakeEvent);
        g_metricsWorkerWakeEvent = nullptr;
        Wh_Log(L"Starting metrics worker failed");
        return false;
    }
    return true;
}

void WakeMetricsWorker() {
    std::lock_guard lock(g_metricsWorkerMutex);
    if (g_metricsWorkerWakeEvent) {
        SetEvent(g_metricsWorkerWakeEvent);
    }
}

void StopMetricsWorker() {
    std::lock_guard lock(g_metricsWorkerMutex);
    g_stopMetricsWorker = true;
    if (g_metricsWorkerWakeEvent) {
        SetEvent(g_metricsWorkerWakeEvent);
    }
    if (g_metricsWorker) {
        if (g_metricsWorker->joinable()) {
            g_metricsWorker->join();
        }
        g_metricsWorker.reset();
    }
    if (g_metricsWorkerWakeEvent) {
        CloseHandle(g_metricsWorkerWakeEvent);
        g_metricsWorkerWakeEvent = nullptr;
    }

    std::lock_guard metricsLock(g_metricsMutex);
    g_publishedMetrics.clear();
    g_latestMetricsSequence = 0;
}

// ===========================================================================
// Details panel: the data. The panel reads PanelTotalsHistory() and
// LatestPanelData() and nothing else from here. The metrics worker keeps the
// totals, the drives and the GPU use of each process. A second thread reads the
// process list and groups it into apps. It exists while a panel is open and, if
// the settings say so, all the time.
// ===========================================================================

struct PanelTotals {  // One metrics sample. An empty value is unknown.
    SampleTime at;
    std::optional<double> cpu, ram, gpu, disk, cpuTemp, gpuTemp, diskTemp;
};

struct PanelAppPart {
    std::wstring name;
    uint32_t processes = 0;  // 0: all of them have finished in the last seconds.
    double cpu = 0, memoryMb = 0;
};

struct PanelApp {
    std::wstring key;   // Stable while the apps are being read.
    std::wstring name;  // Rows of Windows itself have fixed keys: "win:...".
    std::wstring iconSource;  // Path of a program or empty; never shown.
    uint32_t processes = 0, programs = 0;
    // CPU and GPU, here and in the parts, are means of the last three refreshes.
    double cpu = 0, memoryMb = 0, gpu = 0;
    std::optional<double> vramMb;
    bool isWindows = false;
    std::vector<PanelAppPart> parts;  // By CPU; they add up to the app.
    // Not averaged, up to 60 s. Not a number: it didn't run.
    std::vector<std::pair<SampleTime, float>> cpuHistory;
};

struct PanelDisk {
    std::wstring volumes;  // "C:, D:"
    std::wstring model;
    std::optional<bool> ssd;
    bool system = false;
    double freeGb = 0, totalGb = 0;
    std::optional<double> active;    // While it is unknown,
    double readMb = 0, writeMb = 0;  // so are the speeds.
    std::optional<double> temp;
};

struct PanelData {  // Never changes once it is published.
    SampleTime at;
    bool appsReady = false;  // The first loads need two refreshes.
    std::vector<PanelApp> apps;
    // Measured together with the apps: cpu is exactly the sum of the apps,
    // finishedCpu and interruptsCpu, and no app uses more than gpu.
    double cpu = 0, gpu = 0, finishedCpu = 0, interruptsCpu = 0;
    double systemMemoryMb = 0;  // Used memory that belongs to no app.
    std::wstring diskLeader;    // Name of an app; empty when in doubt.
    std::vector<PanelDisk> disks;
    std::wstring cpuName, gpuName;
    double cpuGhz = 0;  // 0 while unknown.
    std::optional<double> gpuFanRpm;
};

constexpr auto kPanelHistory = std::chrono::seconds(60);
constexpr size_t kPanelMeanTicks = 3;
constexpr size_t kPanelMostFiles = 2000;

// ---- Grouping rules. They work on a plain process table without system calls.

enum class PanelOwner { Program, Windows, Linux, Tools };

struct PanelProcess {
    uint32_t pid = 0;
    int64_t created = 0;  // As in the process list.
    // Facts that never change while the process runs.
    std::wstring path, file;  // file: lower case, without the folder.
    std::wstring description, product, company, package, appName, service;
    bool console = false, headless = false, updatesWindows = false;
    // Filled by ClassifyPanelProcess. name starts as the name of the file.
    std::wstring name, key, folder, vendor;
    bool windowsPart = false, shell = false, embedded = false, linux = false;
    // Seen at least once, which counts for as long as the process runs.
    bool showedWindow = false, hadHiddenWindow = false;
    bool finished = false;  // Exited after the previous refresh.
    SampleTime finishedAt{};
    double cpu = 0, memoryMb = 0;
    // The decision. A finished starter keeps it for what it left behind, so a
    // row does not fall apart when the starter exits.
    std::shared_ptr<PanelProcess> starter;
    std::shared_ptr<PanelProcess> root;  // Null: the process itself.
    PanelOwner owner = PanelOwner::Program;
    // Used only by the thread that reads the process list.
    winrt::handle handle;
    int64_t cpuTime = 0;
    uint64_t transferred = 0, transferredNow = 0;
    std::optional<uint64_t> diskWork;
    double diskWorkNow = 0;
};

struct PanelTable {
    // A starter always comes before the programs it started.
    std::vector<std::shared_ptr<PanelProcess>> processes;
    std::unordered_map<uint32_t, std::shared_ptr<PanelProcess>> byPid;

    // An id can belong to a younger process by now; that one started nothing.
    std::shared_ptr<PanelProcess> Find(uint32_t pid, int64_t noLaterThan) const {
        auto it = byPid.find(pid);
        return it != byPid.end() && it->second->created <= noLaterThan
                   ? it->second
                   : nullptr;
    }
};

struct PanelFolders {
    std::wstring windows;             // Lower case with a trailing backslash,
    std::vector<std::wstring> roots;  // like these; the longest first.
};

bool PanelNameIsOneOf(const std::wstring& name,
                      std::initializer_list<std::wstring_view> names) {
    return std::find(names.begin(), names.end(), name) != names.end();
}

// Without trademark signs and the like.
std::wstring CleanPanelName(std::wstring name) {
    for (std::wstring_view mark : {L"\u00AE", L"\u2122", L"(R)", L"(TM)",
                                   L" (x64)", L" (64 bit)", L" (64-bit)",
                                   L" (32 bit)", L" (32-bit)"}) {
        for (size_t at; (at = name.find(mark)) != std::wstring::npos;) {
            name.erase(at, mark.size());
        }
    }
    while (!name.empty() && std::iswspace(name.back())) {
        name.pop_back();
    }
    name.erase(0, std::min(name.find_first_not_of(L" \t"), name.size()));
    return name;
}

// The first folder below the usual roots that is not a shelf for many programs,
// or the one inside it when it bears the name of the company. Outside of those
// roots the first folder of a drive is always a shelf: C:\tools, D:\Soft. Empty
// when the program has no folder of its own.
std::wstring PanelInstallFolder(const std::wstring& path,
                                const std::wstring& company,
                                const std::wstring& vendor,
                                const std::vector<std::wstring>& roots) {
    constexpr std::wstring_view kSteam = L"\\steamapps\\common\\";
    if (path.size() < 3 || path[1] != L':') {
        return {};  // On a network.
    }
    size_t start = 3;
    bool shelf = true;
    if (size_t steam = path.find(kSteam); steam != std::wstring::npos) {
        start = steam + kSteam.size();
        shelf = false;
    } else {
        for (const auto& root : roots) {
            if (path.starts_with(root)) {
                start = root.size();
                shelf = false;
                break;
            }
        }
    }
    for (size_t end; (end = path.find(L'\\', start)) != std::wstring::npos;
         start = end + 1, shelf = false) {
        std::wstring name = path.substr(start, end - start);
        if (shelf ||
            PanelNameIsOneOf(name, {L"common files", L"microsoft", L"games",
                                    L"program files", L"programs", L"apps",
                                    L"scoop", L"temp", L"downloads", L"desktop",
                                    L"documents"})) {
            continue;
        }
        if (name.size() >= vendor.size() && company.starts_with(name)) {
            end = std::min(path.find(L'\\', end + 1), path.rfind(L'\\'));
        }
        return path.substr(0, end);
    }
    return {};
}

void ClassifyPanelProcess(PanelProcess& process, const PanelFolders& folders) {
    const std::wstring& file = process.file;
    std::wstring path = ToLower(process.path);
    std::wstring company = ToLower(process.company);
    process.vendor = company.substr(0, company.find_first_of(L" ,."));

    bool inWindows = path.starts_with(folders.windows);
    bool systemPackage = process.package.ends_with(L"_cw5n1h2txyewy");
    process.linux = file.starts_with(L"vmmem") ||
                    (Contains(path, L"\\wsl\\") && file != L"wsl.exe");
    process.windowsPart =
        systemPackage ||
        (process.package.empty() &&
         (path.find(L'\\') == std::wstring::npos ||
          (inWindows && (company.empty() || Contains(company, L"microsoft"))) ||
          Contains(path, L"\\windows defender")));
    process.shell =
        PanelNameIsOneOf(
            file, {L"cmd.exe", L"bash.exe", L"sh.exe", L"dash.exe", L"zsh.exe",
                   L"pwsh.exe", L"powershell.exe", L"conhost.exe",
                   L"openconsole.exe", L"timeout.exe", L"wscript.exe",
                   L"cscript.exe", L"env.exe", L"winpty-agent.exe", L"wsl.exe",
                   L"rundll32.exe", L"find.exe", L"findstr.exe", L"where.exe",
                   L"tasklist.exe", L"reg.exe", L"chcp.com", L"more.com"}) ||
        Contains(path, L"\\git\\usr\\bin\\") ||
        Contains(path, L"\\git\\mingw64\\bin\\") ||
        Contains(path, L"\\git\\bin\\");
    process.embedded = file == L"msedgewebview2.exe" ||
                       file == L"conhost.exe" ||
                       file.starts_with(L"crashpad_handler");
    if (!inWindows && !process.windowsPart) {
        process.folder = PanelInstallFolder(path, company, process.vendor,
                                            folders.roots);
    }
    process.key = process.package.empty() || process.windowsPart
                      ? L"app:" + path
                      : L"pkg:" + process.package;

    // The shorter of the two names in the file, unless one of them is empty,
    // the name of the file again or the name of a whole suite.
    // Some build systems put a checksum there.
    std::wstring description = CleanPanelName(process.description);
    std::wstring product = CleanPanelName(process.product);
    if (Contains(product, L"Windows") || Contains(product, L"SHA1:") ||
        Contains(product, L"Microsoft Office")) {
        product.clear();
    }
    if (ToLower(description) == file || Contains(description, L"SHA1:") ||
        (description.size() <= 3 && !product.empty())) {
        description.clear();
    }
    if (!description.empty() &&
        (product.empty() || description.size() <= product.size())) {
        process.name = std::move(description);
    } else if (!product.empty()) {
        process.name = std::move(product);
    }
}

// consoleHost returns the id of the window host that serves a console program.
template <typename F>
void AddPanelProcess(PanelTable& table,
                     std::shared_ptr<PanelProcess> process,
                     uint32_t starterPid,
                     F consoleHost) {
    process->starter = table.Find(starterPid, process->created);
    if (!process->starter && process->file != L"conhost.exe" &&
        (process->console || process->shell)) {
        // The starter is gone, but the program that opened this console is
        // often still there: shell pipelines and compilers.
        auto host = table.Find(consoleHost(), process->created);
        process->starter = host ? host->starter : nullptr;
    }
    table.byPid[process->pid] = process;
    table.processes.push_back(std::move(process));
}

void DropFinishedPanelProcesses(PanelTable& table) {
    std::erase_if(table.processes, [&table](const auto& process) {
        if (!process->finished) {
            return false;
        }
        // What it left behind can still find the next one that runs.
        while (process->starter && process->starter->finished) {
            process->starter = process->starter->starter;
        }
        process->handle.close();
        auto it = table.byPid.find(process->pid);
        if (it != table.byPid.end() && it->second == process) {
            table.byPid.erase(it);
        }
        return true;
    });
}

// A row outlives the program that it is named after only for a while. An
// installer that ended long ago must not stand for what it left behind. A program
// that it started and that still runs keeps its own helpers.
void ForgetOldPanelStarters(PanelTable& table, SampleTime now) {
    for (const auto& process : table.processes) {
        auto starter = process->starter;
        if (!starter) {
            continue;
        }
        auto root = starter->root ? starter->root : starter;
        if (!root->finished || now - root->finishedAt <= kPanelHistory) {
            continue;
        }
        while (starter && starter->finished) {
            starter = starter == root ? nullptr : starter->starter;
        }
        process->starter = std::move(starter);
    }
}

// Decides whether a program is a row of its own or belongs to its starter,
// about which the same is already decided.
void DecidePanelOwner(PanelProcess& process) {
    const PanelProcess* starter = process.starter.get();
    // Windows starts programs for everybody, so it owns none of them. Its
    // command line tools don't count as Windows here.
    bool byWindows = starter && starter->windowsPart && !starter->shell;
    auto own = [&process](PanelOwner owner) {
        process.owner = owner;
        process.root = nullptr;
    };
    auto join = [&process, starter] {
        process.owner = starter->owner;
        process.root = starter->root ? starter->root : process.starter;
    };

    if (process.linux) {
        own(PanelOwner::Linux);
    } else if (process.headless) {
        // A browser without windows works for the script that started it.
        starter && !byWindows ? join() : own(PanelOwner::Tools);
    } else if (process.embedded && starter) {
        join();
    } else if (process.key.starts_with(L"pkg:")) {
        own(PanelOwner::Program);
    } else if (!starter || byWindows) {
        bool openedByUser = byWindows && (process.showedWindow ||
                                          starter->file == L"explorer.exe");
        own(process.shell && !openedByUser          ? PanelOwner::Tools
            : process.windowsPart && !process.shell ? PanelOwner::Windows
                                                    : PanelOwner::Program);
    } else if (starter->owner == PanelOwner::Tools) {
        // The real starter is gone, so the program goes by its own name, except
        // for the other processes of a browser without windows.
        bool same = process.windowsPart || process.key == starter->key;
        process.shell || (same && !process.showedWindow)
            ? join()
            : own(PanelOwner::Program);
    } else if (process.showedWindow && process.key != starter->key &&
               !process.shell) {
        own(PanelOwner::Program);
    } else {
        bool helper = process.windowsPart || process.shell || process.console ||
                      !process.hadHiddenWindow ||
                      (!process.folder.empty() &&
                       process.folder == starter->folder) ||
                      (!process.vendor.empty() &&
                       process.vendor == starter->vendor);
        // What is left has only hidden windows: a tray program.
        helper ? join() : own(PanelOwner::Program);
    }
}

struct PanelGroup {
    std::wstring key, name, icon;
    PanelOwner owner = PanelOwner::Program;
    const PanelProcess* root = nullptr;
    bool app = false;  // Has shown a window.
    std::vector<const PanelProcess*> members;
};

// Key and name of a row, before NamePanelGroup finds a better name.
std::pair<std::wstring, std::wstring> PanelRow(const PanelProcess& root,
                                               PanelOwner owner) {
    const std::wstring& file = root.file;
    switch (owner) {
        case PanelOwner::Linux:
            return {L"wsl", L"Linux (WSL)"};
        case PanelOwner::Tools:
            return {L"tools", L"Command line tools"};
        case PanelOwner::Program:
            return {root.key, root.name};
        case PanelOwner::Windows:
            break;
    }
    if (file == L"explorer.exe") {
        return {L"win:explorer", L"Windows Explorer"};
    }
    if (file == L"dwm.exe") {
        return {L"win:dwm", L"Desktop Window Manager"};
    }
    if (Contains(root.key, L"\\windows defender") ||
        Contains(file, L"defender") ||
        PanelNameIsOneOf(file, {L"msmpeng.exe", L"smartscreen.exe",
                                L"securityhealthservice.exe"})) {
        return {L"win:defender", L"Microsoft Defender"};
    }
    if (file.starts_with(L"search")) {
        return {L"win:search", L"Windows Search"};
    }
    if (root.updatesWindows ||
        PanelNameIsOneOf(file, {L"tiworker.exe", L"trustedinstaller.exe",
                                L"mousocoreworker.exe", L"usoclient.exe",
                                L"wuaucltcore.exe"})) {
        return {L"win:update", L"Windows Update"};
    }
    return {L"win:system", L"Windows"};
}

// Neither the name nor the icon may depend on values that change every second.
void NamePanelGroup(PanelGroup& group) {
    const PanelProcess& root = *group.root;
    group.icon = root.path;
    if (group.owner != PanelOwner::Program) {
        return;
    }
    const PanelProcess* best = nullptr;
    auto rank = [&root](const PanelProcess& process) {
        return std::tuple(!process.folder.empty(), process.showedWindow,
                          !process.console,
                          process.key == root.key, -process.created);
    };
    const PanelProcess* named = nullptr;
    std::wstring common;
    std::vector<std::wstring> names;
    for (const PanelProcess* member : group.members) {
        // A package can hold several apps; the one with a window comes first.
        if (member->package == root.package && !member->appName.empty() &&
            (!named || (member->showedWindow && !named->showedWindow))) {
            named = member;
        }
        if (member->package != root.package ||
            (root.package.empty() && member->folder != root.folder) ||
            member->shell || member->embedded || member->windowsPart) {
            continue;
        }
        if (!best || rank(*member) > rank(*best)) {
            best = member;
        }
        if (std::find(names.begin(), names.end(), member->name) ==
            names.end()) {
            names.push_back(member->name);
        }
    }
    if (best) {
        group.icon = best->path;
    }
    if (!root.package.empty()) {
        // "Vendor.AppName_hash", as long as no process has the name from Start.
        std::wstring id = root.package.substr(0, root.package.find(L'_'));
        group.name = named ? named->appName : id.substr(id.rfind(L'.') + 1);
        return;
    }
    if (!best) {
        return;
    }
    // One name for several programs of one product: the words they share.
    common = names[0].substr(0, names[0].find(L':'));
    for (const std::wstring& name : names) {
        size_t length = 0;
        while (length < common.size() && length < name.size() &&
               common[length] == name[length]) {
            length++;
        }
        bool wordEnds = (length == common.size() || common[length] == L' ') &&
                        (length == name.size() || name[length] == L' ' ||
                         name[length] == L':');
        if (!wordEnds) {
            size_t space = length ? common.rfind(L' ', length - 1)
                                  : std::wstring::npos;
            length = space == std::wstring::npos ? 0 : space;
        }
        common.resize(length);
    }
    common = CleanPanelName(std::move(common));
    if (std::find(names.begin(), names.end(), common) != names.end()) {
        group.name = common;
    } else if (best->showedWindow) {
        group.name = best->name;
    } else if (Contains(common, L" ")) {
        group.name = common;
    }
}

std::vector<PanelGroup> GroupPanelProcesses(const PanelTable& table) {
    std::map<std::wstring, PanelGroup> groups;
    for (const auto& process : table.processes) {
        DecidePanelOwner(*process);
        const PanelProcess* root =
            process->root ? process->root.get() : process.get();
        auto [key, name] = PanelRow(*root, process->owner);
        auto [it, added] = groups.try_emplace(key);
        PanelGroup& group = it->second;
        if (added) {
            group.key = std::move(key);
            group.name = std::move(name);
            group.owner = process->owner;
            group.root = root;
        }
        group.app |= process->showedWindow;
        group.members.push_back(process.get());
    }

    // Background parts and services join the running app of the same company
    // from the same folder, or each other when there is no such app.
    auto homeOf = [](const PanelGroup& group) {
        const PanelProcess& root = *group.root;
        return group.owner != PanelOwner::Program || root.folder.empty() ||
                       root.vendor.empty()
                   ? std::wstring()
                   : root.folder + L'\n' + root.vendor;
    };
    std::unordered_map<std::wstring, PanelGroup*> homes;
    for (auto& [key, group] : groups) {
        PanelGroup*& first = homes[homeOf(group)];
        if (!first || (group.app && !first->app)) {
            first = &group;
        }
    }
    for (auto it = groups.begin(); it != groups.end();) {
        PanelGroup& group = it->second;
        std::wstring home = homeOf(group);
        PanelGroup* target = homes[home];
        if (home.empty() || group.app || target == &group) {
            ++it;
            continue;
        }
        target->members.insert(target->members.end(), group.members.begin(),
                               group.members.end());
        it = groups.erase(it);
    }

    std::vector<PanelGroup> result;
    for (auto& [key, group] : groups) {
        NamePanelGroup(group);
        result.push_back(std::move(group));
    }
    return result;
}

// ---- Loads. Also without system calls.

struct PanelGpuUse {
    uint32_t pid = 0;
    uint32_t engine = 0;
    double percent = 0;
};

struct PanelGpuSample {
    std::vector<PanelGpuUse> engines;
    // Empty when Windows has not reported it.
    std::optional<std::unordered_map<uint32_t, double>> memoryMb;
};

struct PanelLoad {
    double cpu = 0, gpu = 0, diskWork = 0, transferred = 0;
    std::map<std::wstring, double> parts;  // CPU by name.
};

struct PanelTick {  // The loads of one refresh.
    double cpu = 0, gpu = 0, interrupts = 0;
    double unreadable = 0;  // Transferred by programs whose disk work is hidden.
    std::unordered_map<std::wstring, PanelLoad> apps;
};

// Returns the rows without their loads and puts those into the tick.
std::vector<PanelApp> BuildPanelApps(const PanelTable& table,
                                     const PanelGpuSample& gpu,
                                     PanelTick& tick) {
    std::vector<PanelApp> apps;
    auto groups = GroupPanelProcesses(table);
    std::unordered_map<uint32_t, PanelLoad*> loadByPid;
    for (const PanelGroup& group : groups) {
        PanelApp app;
        app.key = group.key;
        app.name = group.name;
        app.iconSource = group.icon;
        app.isWindows = group.owner == PanelOwner::Windows;
        PanelLoad& load = tick.apps[group.key];
        std::map<std::wstring, PanelAppPart> parts;
        double vram = 0;
        for (const PanelProcess* member : group.members) {
            const std::wstring& name =
                member->service.empty() ? member->name : member->service;
            load.cpu += member->cpu;
            load.parts[name] += member->cpu;
            load.diskWork += member->diskWorkNow;
            load.transferred += static_cast<double>(member->transferredNow);
            if (!member->diskWork) {
                tick.unreadable += static_cast<double>(member->transferredNow);
            }
            if (member->finished) {
                continue;
            }
            loadByPid[member->pid] = &load;
            app.processes++;
            app.memoryMb += member->memoryMb;
            PanelAppPart& part = parts[name];
            part.processes++;
            part.memoryMb += member->memoryMb;
            if (gpu.memoryMb) {
                auto it = gpu.memoryMb->find(member->pid);
                vram += it == gpu.memoryMb->end() ? 0 : it->second;
            }
        }
        if (!app.processes) {
            continue;
        }
        // Windows counts the surfaces of every program for this one too.
        if (gpu.memoryMb && group.key != L"win:dwm") {
            app.vramMb = vram;
        }
        app.programs = static_cast<uint32_t>(parts.size());
        for (auto& [name, part] : parts) {
            part.name = name;
            app.parts.push_back(std::move(part));
        }
        apps.push_back(std::move(app));
    }

    // Like Task Manager: the busiest engine, each summed over the processes.
    std::map<std::pair<PanelLoad*, uint32_t>, double> engines;
    for (const PanelGpuUse& use : gpu.engines) {
        if (auto it = loadByPid.find(use.pid); it != loadByPid.end()) {
            double& percent = engines[{it->second, use.engine}];
            percent += use.percent;
            it->second->gpu =
                std::max(it->second->gpu, std::min(percent, 100.0));
        }
    }
    return apps;
}

// Fills the loads with the mean of the ticks. What belongs to no row is the
// work of programs that have finished.
void AveragePanelLoads(PanelData& data, const std::deque<PanelTick>& ticks) {
    double share = ticks.empty() ? 0.0 : 1.0 / static_cast<double>(ticks.size());
    double inApps = 0;
    for (const PanelTick& tick : ticks) {
        data.cpu += tick.cpu * share;
        data.gpu += tick.gpu * share;
        data.interruptsCpu += tick.interrupts * share;
    }
    for (PanelApp& app : data.apps) {
        std::map<std::wstring, double> parts;
        for (const PanelTick& tick : ticks) {
            auto it = tick.apps.find(app.key);
            if (it == tick.apps.end()) {
                continue;
            }
            app.cpu += it->second.cpu * share;
            app.gpu += it->second.gpu * share;
            for (const auto& [name, cpu] : it->second.parts) {
                parts[name] += cpu * share;
            }
        }
        inApps += app.cpu;
        for (PanelAppPart& part : app.parts) {
            part.cpu = parts[part.name];
            parts.erase(part.name);
        }
        for (const auto& [name, cpu] : parts) {
            if (cpu > 0) {
                app.parts.push_back({name, 0, cpu, 0});
            }
        }
        std::sort(app.parts.begin(), app.parts.end(),
                  [](const PanelAppPart& a, const PanelAppPart& b) {
                      return std::tuple(-a.cpu, -a.memoryMb, a.name) <
                             std::tuple(-b.cpu, -b.memoryMb, b.name);
                  });
    }
    data.finishedCpu = std::max(0.0, data.cpu - data.interruptsCpu - inApps);
    // The two sources are read a moment apart, so the apps can be ahead.
    data.cpu = inApps + data.finishedCpu + data.interruptsCpu;
    std::sort(data.apps.begin(), data.apps.end(),
              [](const PanelApp& a, const PanelApp& b) {
                  return std::tuple(-a.cpu, -a.memoryMb, a.key) <
                         std::tuple(-b.cpu, -b.memoryMb, b.key);
              });
}

// Windows shows real disk speed of a program only to an administrator. Its
// "disk energy" is good for the order alone, and only when one app is far ahead
// and has moved more data than all the programs that cannot be read.
std::wstring PickPanelDiskLeader(const PanelData& data,
                                 const std::deque<PanelTick>& ticks) {
    double all = 0, most = 0, transferred = 0, unreadable = 0;
    std::wstring leader;
    for (const PanelTick& tick : ticks) {
        unreadable += tick.unreadable;
    }
    for (const PanelApp& app : data.apps) {
        double work = 0, moved = 0;
        for (const PanelTick& tick : ticks) {
            if (auto it = tick.apps.find(app.key); it != tick.apps.end()) {
                work += it->second.diskWork;
                moved += it->second.transferred;
            }
        }
        all += work;
        if (work > most) {
            most = work;
            transferred = moved;
            leader = app.name;
        }
    }
    return most > all * 2 / 3 && transferred > unreadable ? leader : L"";
}

// "AMD Ryzen 5 3600" out of "AMD Ryzen 5 3600 6-Core Processor".
std::wstring PanelProcessorName(std::wstring name) {
    name = CleanPanelName(std::move(name));
    name.resize(std::min({name.find(L" @"), name.find(L" w/ "),
                          name.find(L" with "), name.size()}));
    if (size_t word = name.find(L" CPU"); word != std::wstring::npos) {
        name.erase(word, 4);  // The model can follow it.
    }
    name.erase(std::unique(name.begin(), name.end(),
                           [](wchar_t a, wchar_t b) {
                               return a == L' ' && b == L' ';
                           }),
               name.end());
    if (size_t cores = name.find(L"-Core Processor");
        cores != std::wstring::npos) {
        name.resize(std::min(name.rfind(L' ', cores), cores));
    }
    return CleanPanelName(std::move(name));
}

// A browser without windows by its command line. An address can hold the same
// word, so only a separate switch counts.
bool PanelSwitchIsHeadless(std::wstring_view command) {
    bool quoted = false;
    for (size_t start = 0, end = 0; start < command.size(); start = ++end) {
        for (; end < command.size() && (quoted || command[end] != L' '); end++) {
            quoted ^= command[end] == L'"';
        }
        std::wstring_view argument = command.substr(start, end - start);
        if (argument == L"--" || argument == L"--single-argument") {
            return false;  // Only addresses follow.
        }
        size_t name = argument.find_first_not_of(L'-');
        if (name == 1 || name == 2) {
            argument.remove_prefix(name);
            if (argument.substr(0, argument.find(L'=')) == L"headless") {
                return true;
            }
        }
    }
    return false;
}

using PanelHistories =
    std::unordered_map<std::wstring, std::vector<std::pair<SampleTime, float>>>;

// An app that doesn't run now gets one empty sample, so that its graph has a gap
// if it comes back.
void ExtendPanelHistories(PanelHistories& histories,
                          const std::vector<PanelApp>& apps,
                          const PanelTick& tick,
                          SampleTime at) {
    for (const PanelApp& app : apps) {
        histories[app.key].push_back(
            {at, static_cast<float>(tick.apps.at(app.key).cpu)});
    }
    std::erase_if(histories, [at](auto& item) {
        auto& [key, samples] = item;
        if (samples.back().first != at && std::isfinite(samples.back().second)) {
            samples.push_back({at, std::numeric_limits<float>::quiet_NaN()});
        }
        std::erase_if(samples, [at](const auto& sample) {
            return at - sample.first > kPanelHistory;
        });
        return samples.empty();
    });
}

// ---- What the metrics worker contributes.

struct PanelSources {
    std::deque<PanelTotals> history;
    // The rest is kept only while the apps are read.
    size_t samples = 0;  // How many of the totals were taken since then.
    PanelGpuSample gpu;
    std::vector<PanelDisk> disks;
    std::wstring gpuName;
    std::optional<double> gpuFanRpm;
    double cpuPerformance = 0;  // Percent of the nominal frequency.
};

std::mutex g_panelMutex;  // Guards the next two; never held during a wait.
PanelSources g_panelSources;
std::shared_ptr<const PanelData> g_panelData;

struct PanelDrive {
    DWORD number = 0;
    PanelDisk disk;
    DISK_PERFORMANCE counters{};
};

// A driver that does not answer can keep a request for as long as it likes, so
// each round of questions gets a thread of its own. The samples never wait for
// it; only ClosePanelSources does, because the thread runs code of this module.
struct PanelDriveProbe {
    bool everything = false;  // Otherwise only the system drive.
    std::atomic<bool> stop{false};
    std::vector<PanelDrive> drives;
};

struct PanelDriveReader {  // Metrics thread only.
    winrt::handle thread;
    std::shared_ptr<PanelDriveProbe> probe;
    SampleTime nextProbe{};
    SampleTime answeredAt{};
    bool everything = false;  // What was asked for last.
    std::vector<PanelDrive> drives;
};
PanelDriveReader g_panelDrives;

constexpr auto kPanelDriveInterval = std::chrono::seconds(10);
constexpr auto kPanelDriveLifetime = std::chrono::seconds(30);

// No access rights: enough for these questions and possible without an
// administrator. The handle never outlives one round, so that a drive can
// always be removed safely.
winrt::file_handle OpenPanelDevice(const std::wstring& name) {
    return winrt::file_handle(CreateFileW(name.c_str(), 0,
                                          FILE_SHARE_READ | FILE_SHARE_WRITE,
                                          nullptr, OPEN_EXISTING, 0, nullptr));
}

bool AskPanelDevice(HANDLE device, DWORD code, void* input, DWORD inputSize,
                    void* output, DWORD outputSize) {
    DWORD returned = 0;
    return DeviceIoControl(device, code, input, inputSize, output, outputSize,
                           &returned, nullptr) != FALSE;
}

std::optional<DISK_PERFORMANCE> ReadPanelDriveCounters(HANDLE device) {
    DISK_PERFORMANCE counters{};
    return AskPanelDevice(device, IOCTL_DISK_PERFORMANCE, nullptr, 0, &counters,
                          sizeof(counters))
               ? std::optional(counters)
               : std::nullopt;
}

// NVMe health information. Other drives give theirs only to an administrator.
std::optional<double> ReadPanelDriveTemperature(HANDLE device) {
    struct {
        STORAGE_PROPERTY_ID property = StorageDeviceProtocolSpecificProperty;
        STORAGE_QUERY_TYPE type = PropertyStandardQuery;
        STORAGE_PROTOCOL_SPECIFIC_DATA protocol{};
        BYTE log[512]{};
    } query;
    query.protocol.ProtocolType = ProtocolTypeNvme;
    query.protocol.DataType = NVMeDataTypeLogPage;
    query.protocol.ProtocolDataRequestValue = 2;
    query.protocol.ProtocolDataOffset = sizeof(query.protocol);
    query.protocol.ProtocolDataLength = sizeof(query.log);
    if (!AskPanelDevice(device, IOCTL_STORAGE_QUERY_PROPERTY, &query,
                        sizeof(query), &query, sizeof(query))) {
        return std::nullopt;
    }
    int celsius = (query.log[1] | query.log[2] << 8) - 273;
    return celsius > -40 && celsius < 150 ? std::optional<double>(celsius)
                                          : std::nullopt;
}

// Every request can be the canceled one, so `stop` is read before the next.
void ReadPanelDrive(PanelDrive& drive, const std::atomic<bool>& stop) {
    auto device = OpenPanelDevice(L"\\\\.\\PhysicalDrive" +
                                  std::to_wstring(drive.number));
    if (!device || stop) {
        return;
    }
    if (auto counters = ReadPanelDriveCounters(device.get())) {
        drive.counters = *counters;
    }
    if (stop) {
        return;
    }
    STORAGE_PROPERTY_QUERY query{};
    query.PropertyId = StorageDeviceProperty;
    alignas(STORAGE_DEVICE_DESCRIPTOR) char buffer[1024]{};
    if (AskPanelDevice(device.get(), IOCTL_STORAGE_QUERY_PROPERTY, &query,
                       sizeof(query), buffer, sizeof(buffer) - 1)) {
        auto* descriptor =
            reinterpret_cast<const STORAGE_DEVICE_DESCRIPTOR*>(buffer);
        DWORD model = descriptor->ProductIdOffset;
        if (model && model < sizeof(buffer)) {
            drive.disk.model = CleanPanelName(
                FixedAnsiToWide(buffer + model, sizeof(buffer) - model));
        }
        if (descriptor->BusType == BusTypeNvme && !stop) {
            drive.disk.temp = ReadPanelDriveTemperature(device.get());
        }
    }
    if (stop) {
        return;
    }
    query.PropertyId = StorageDeviceSeekPenaltyProperty;
    DEVICE_SEEK_PENALTY_DESCRIPTOR penalty{};
    if (AskPanelDevice(device.get(), IOCTL_STORAGE_QUERY_PROPERTY, &query,
                       sizeof(query), &penalty, sizeof(penalty))) {
        drive.disk.ssd = !penalty.IncursSeekPenalty;
    }
}

std::vector<PanelDrive> ReadPanelDrives(bool everything,
                                        const std::atomic<bool>& stop) {
    wchar_t windows[MAX_PATH]{};
    GetWindowsDirectoryW(windows, MAX_PATH);
    std::vector<PanelDrive> drives;
    DWORD letters = GetLogicalDrives();
    for (wchar_t letter = L'A'; letter <= L'Z' && !stop; letter++) {
        bool system = letter == std::towupper(windows[0]);
        std::wstring volume{letter, L':'};
        if (!(letters >> (letter - L'A') & 1) ||
            (!system && (!everything || GetDriveTypeW((volume + L"\\").c_str()) !=
                                            DRIVE_FIXED))) {
            continue;
        }
        // A volume on several drives counts for the first of them.
        VOLUME_DISK_EXTENTS extents{};
        auto device = OpenPanelDevice(L"\\\\.\\" + volume);
        if (!device || stop ||
            (!AskPanelDevice(device.get(), IOCTL_VOLUME_GET_VOLUME_DISK_EXTENTS,
                             nullptr, 0, &extents, sizeof(extents)) &&
             GetLastError() != ERROR_MORE_DATA) ||
            !extents.NumberOfDiskExtents) {
            continue;
        }
        DWORD number = extents.Extents[0].DiskNumber;
        auto drive = std::find_if(
            drives.begin(), drives.end(),
            [number](const PanelDrive& item) { return item.number == number; });
        if (drive == drives.end()) {
            drive = drives.emplace(drives.end());
            drive->number = number;
        }
        PanelDisk& disk = drive->disk;
        disk.volumes += (disk.volumes.empty() ? L"" : L", ") + volume;
        disk.system |= system;
        ULARGE_INTEGER total{}, free{};
        if (everything && !stop &&
            GetDiskFreeSpaceExW((volume + L"\\").c_str(), nullptr, &total,
                                &free)) {
            disk.totalGb += static_cast<double>(total.QuadPart) / kGiB;
            disk.freeGb += static_cast<double>(free.QuadPart) / kGiB;
        }
    }
    for (PanelDrive& drive : drives) {
        if (stop) {
            break;
        }
        ReadPanelDrive(drive, stop);
    }
    return drives;
}

DWORD WINAPI PanelDriveProbeProc(void* parameter) {
    std::unique_ptr<std::shared_ptr<PanelDriveProbe>> argument(
        static_cast<std::shared_ptr<PanelDriveProbe>*>(parameter));
    auto& probe = **argument;
    try {
        probe.drives = ReadPanelDrives(probe.everything, probe.stop);
    } catch (...) {
        probe.drives.clear();
    }
    return 0;
}

void StartPanelDriveProbe(bool everything) {
    auto probe = std::make_shared<PanelDriveProbe>();
    probe->everything = everything;
    auto argument = std::make_unique<std::shared_ptr<PanelDriveProbe>>(probe);
    g_panelDrives.thread.attach(CreateThread(
        nullptr, 0, PanelDriveProbeProc, argument.get(), 0, nullptr));
    if (g_panelDrives.thread) {
        argument.release();
        g_panelDrives.probe = std::move(probe);
    }
}

void MeasurePanelDrive(PanelDrive& drive, const DISK_PERFORMANCE& now) {
    const DISK_PERFORMANCE& before = drive.counters;
    // 100 ns units.
    double elapsed =
        static_cast<double>(now.QueryTime.QuadPart - before.QueryTime.QuadPart);
    bool known = before.QueryTime.QuadPart != 0;
    if (known && elapsed >= 2e6) {
        auto megabytes = [elapsed](LARGE_INTEGER to, LARGE_INTEGER from) {
            return std::max(0.0, static_cast<double>(to.QuadPart - from.QuadPart)) /
                   (1024.0 * 1024.0) / (elapsed / 1e7);
        };
        double idle =
            static_cast<double>(now.IdleTime.QuadPart - before.IdleTime.QuadPart);
        drive.disk.active = std::clamp(100.0 * (1.0 - idle / elapsed), 0.0, 100.0);
        drive.disk.readMb = megabytes(now.BytesRead, before.BytesRead);
        drive.disk.writeMb = megabytes(now.BytesWritten, before.BytesWritten);
    }
    if (!known || elapsed >= 2e6 || elapsed < 0) {
        drive.counters = now;
    }
}

void UpdatePanelDrives(SampleTime now) {
    PanelDriveReader& reader = g_panelDrives;
    bool everything = g_panelOpen;
    if (reader.thread &&
        WaitForSingleObject(reader.thread.get(), 0) == WAIT_OBJECT_0) {
        reader.thread.close();
        auto probe = std::move(reader.probe);
        for (PanelDrive& drive : probe->drives) {
            for (const PanelDrive& known : reader.drives) {
                if (known.number == drive.number && known.disk.active) {
                    // Keep measuring from the previous sample.
                    drive.counters = known.counters;
                    drive.disk.active = known.disk.active;
                    drive.disk.readMb = known.disk.readMb;
                    drive.disk.writeMb = known.disk.writeMb;
                }
            }
        }
        if (!probe->drives.empty()) {
            reader.drives = std::move(probe->drives);
            reader.answeredAt = now;
        }
    }
    if (everything != reader.everything) {
        reader.everything = everything;
        if (everything) {
            reader.nextProbe = now;
        } else {
            std::erase_if(reader.drives, [](const PanelDrive& drive) {
                return !drive.disk.system;
            });
        }
    }
    bool stuck = reader.thread && now >= reader.nextProbe + kPanelDriveInterval;
    if (!reader.thread && now >= reader.nextProbe) {
        reader.nextProbe = now + kPanelDriveInterval;
        StartPanelDriveProbe(everything);
    }
    if (stuck) {
        // Some driver has not answered for 20 seconds. Leave them all alone.
        reader.drives.clear();
    }
    for (PanelDrive& drive : reader.drives) {
        // Answered by Windows itself, without the drive.
        auto device = OpenPanelDevice(L"\\\\.\\PhysicalDrive" +
                                      std::to_wstring(drive.number));
        auto counters = device ? ReadPanelDriveCounters(device.get())
                               : std::nullopt;
        if (counters) {
            MeasurePanelDrive(drive, *counters);
        }
        if (now - reader.answeredAt > kPanelDriveLifetime) {
            drive.disk.temp.reset();
        }
    }
}

// From the counters that the metrics sample has just collected.
PanelGpuSample ReadPanelGpu(const GpuAdapterInfo& adapter, bool sharedMemory) {
    PanelGpuSample sample;
    auto forEach = [](PDH_HCOUNTER counter, auto use) {
        std::vector<uint8_t> buffer;
        DWORD count = 0;
        if (ReadPdhArray(counter, buffer, count) != ERROR_SUCCESS) {
            return false;
        }
        auto* items =
            reinterpret_cast<PDH_FMT_COUNTERVALUE_ITEM_W*>(buffer.data());
        for (DWORD i = 0; i < count; i++) {
            const auto& value = items[i].FmtValue;
            std::wstring_view name = items[i].szName ? items[i].szName : L"";
            size_t luid = name.find(L"_luid_");
            // Most of the values are zero.
            if ((value.CStatus == PDH_CSTATUS_VALID_DATA ||
                 value.CStatus == PDH_CSTATUS_NEW_DATA) &&
                std::isfinite(value.doubleValue) && value.doubleValue > 0 &&
                name.starts_with(L"pid_") && luid != name.npos) {
                use(static_cast<uint32_t>(
                        wcstoul(name.data() + 4, nullptr, 10)),
                    name.substr(luid + 1), value.doubleValue);
            }
        }
        return true;
    };

    std::vector<std::wstring> engineNames;
    std::optional<GpuAdapterInfo> selected = adapter;
    forEach(g_gpuCounter, [&](uint32_t pid, std::wstring_view engine,
                              double percent) {
        auto known = std::find(engineNames.begin(), engineNames.end(), engine);
        uint32_t index = static_cast<uint32_t>(known - engineNames.begin());
        if (known == engineNames.end()) {
            engineNames.emplace_back(engine);
        }
        if (MatchesGpuAdapter(engineNames[index], selected)) {
            sample.engines.push_back({pid, index, percent});
        }
    });

    static bool counterIsShared = false;
    if (g_processVramCounter && counterIsShared != sharedMemory) {
        PdhRemoveCounter(g_processVramCounter);
        g_processVramCounter = nullptr;
    }
    if (!g_processVramCounter) {
        static SampleTime nextAttempt{};
        auto now = SampleTime::clock::now();
        if (g_pdhQuery && now >= nextAttempt) {
            // The first value comes with the next sample.
            nextAttempt = now + std::chrono::seconds(1);
            counterIsShared = sharedMemory;
            if (!AddPdhCounter(g_pdhQuery, g_processVramCounter,
                               sharedMemory
                                   ? L"\\GPU Process Memory(*)\\Shared Usage"
                                   : L"\\GPU Process Memory(*)\\Dedicated Usage",
                               L"GPU memory of processes")) {
                nextAttempt = now + kPdhCounterRetryInterval;
            }
        }
        return sample;
    }
    std::unordered_map<uint32_t, double> memory;
    if (forEach(g_processVramCounter, [&](uint32_t pid, std::wstring_view name,
                                          double bytes) {
            if (MatchesGpuAdapter(std::wstring(name), selected)) {
                memory[pid] += bytes / (1024.0 * 1024.0);
            }
        })) {
        sample.memoryMb = std::move(memory);
    }
    return sample;
}

std::optional<double> ReadPanelCpuPerformance() {
    PDH_FMT_COUNTERVALUE value{};
    if (!g_cpuPerformanceCounter ||
        PdhGetFormattedCounterValue(g_cpuPerformanceCounter,
                                    PDH_FMT_DOUBLE | PDH_FMT_NOCAP100, nullptr,
                                    &value) != ERROR_SUCCESS ||
        (value.CStatus != PDH_CSTATUS_VALID_DATA &&
         value.CStatus != PDH_CSTATUS_NEW_DATA) ||
        !std::isfinite(value.doubleValue) || value.doubleValue <= 0) {
        return std::nullopt;
    }
    return value.doubleValue;
}

// The loads of the apps are means of the last refreshes. While they are shown,
// the totals in the widget and the panel are means of the same seconds.
void AveragePanelTotal(double& load, std::optional<double> PanelTotals::*total) {
    const auto& history = g_panelSources.history;
    // After a sleep the history is shorter.
    size_t count = std::min(
        {g_panelSources.samples, kPanelMeanTicks, history.size()});
    double sum = 0;
    for (size_t i = history.size() - count; i < history.size(); i++) {
        if (!(history[i].*total)) {
            return;
        }
        sum += *(history[i].*total);
    }
    if (count) {
        load = sum / static_cast<double>(count);
    }
}

// Metrics thread only, right after a sample was collected.
void CollectPanelSample(MetricsSnapshot& snapshot, const ModSettings& settings) {
    bool open = g_panelOpen;
    bool reading = open || g_panelKept;
    UpdatePanelDrives(snapshot.capturedAt);
    PanelTotals totals;
    totals.at = snapshot.capturedAt;
    totals.cpuTemp = snapshot.cpuTemp;
    totals.gpuTemp = snapshot.gpuTemp;
    if (snapshot.cpuAvailable) {
        totals.cpu = snapshot.cpu;
    }
    if (snapshot.ramAvailable) {
        totals.ram = snapshot.ram;
    }
    if (snapshot.gpuAvailable) {
        totals.gpu = snapshot.gpu;
    }
    PanelSources sources;
    for (const PanelDrive& drive : g_panelDrives.drives) {
        if (drive.disk.system) {
            totals.diskTemp = drive.disk.temp;
            totals.disk = drive.disk.active;
        }
        if (open) {
            sources.disks.push_back(drive.disk);
        }
    }
    if (reading) {
        if (auto adapter = GetGpuAdapterInfo(settings.gpuAdapter)) {
            sources.gpuName = CleanPanelName(adapter->description);
            sources.gpu =
                ReadPanelGpu(*adapter, UseSharedGpuMemory(*adapter, settings));
        }
        if (open && !snapshot.gpuFanRpm) {
            if (auto perfData = ReadGpuPerfData(settings)) {
                snapshot.gpuFanRpm = perfData->FanRPM;
            }
        }
        // A stopped fan and a card that doesn't report it look the same.
        if (snapshot.gpuFanRpm) {
            sources.gpuFanRpm = snapshot.gpuFanRpm;
        }
        sources.cpuPerformance = ReadPanelCpuPerformance().value_or(0);
    } else if (g_processVramCounter) {
        PdhRemoveCounter(g_processVramCounter);
        g_processVramCounter = nullptr;
    }

    std::lock_guard lock(g_panelMutex);
    sources.history = std::move(g_panelSources.history);
    sources.samples = reading ? g_panelSources.samples + 1 : 0;
    g_panelSources = std::move(sources);
    auto& history = g_panelSources.history;
    history.push_back(totals);
    while (totals.at - history.front().at > kPanelHistory) {
        history.pop_front();
    }
    if (open) {
        AveragePanelTotal(snapshot.cpu, &PanelTotals::cpu);
        AveragePanelTotal(snapshot.gpu, &PanelTotals::gpu);
    }
}

void RecordPanelSample(MetricsSnapshot& snapshot, const ModSettings& settings) {
    KeepPanelSampler(settings.detailsPanel && settings.panelBackground);
    // Only this thread changes the history.
    if (!settings.detailsPanel) {
        if (!g_panelSources.history.empty()) {
            ClosePanelSources();
        }
        return;
    }
    try {
        CollectPanelSample(snapshot, settings);
    } catch (...) {
        // The widget still gets its sample; the panel shows a gap.
    }
}

// Metrics thread only: a panel has just opened.
void PreparePanelSources() {
    if (CurrentSettings()->detailsPanel) {
        UpdatePanelDrives(SampleTime::clock::now());
    }
}

void ClosePanelSources() {
    KeepPanelSampler(false);
    if (HANDLE thread = g_panelDrives.thread.get()) {
        // CancelSynchronousIo can get stuck itself if the thread starts another
        // request right after the canceled one.
        g_panelDrives.probe->stop = true;
        while (WaitForSingleObject(thread, 100) == WAIT_TIMEOUT) {
            CancelSynchronousIo(thread);
        }
    }
    g_panelDrives = {};
    if (g_processVramCounter) {
        PdhRemoveCounter(g_processVramCounter);
        g_processVramCounter = nullptr;
    }
    std::lock_guard lock(g_panelMutex);
    g_panelSources = {};
}

// ---- The thread behind an open panel.

// Undocumented, and used only to guess which app works with the disk most. The
// structure must have the size that is known from Windows 11, and the numbers
// of this process must make sense.
struct PanelEnergyValues {
    uint64_t cycles[8];
    uint64_t diskEnergy;
    uint64_t rest[45];
};
static_assert(sizeof(PanelEnergyValues) == 432);

struct PanelProcessorTimes {
    double total = 0, idle = 0, interrupts = 0;
};

// What the app reader works for: an opening, or a time without one while the
// apps are read all the time. 0 while nobody needs them.
std::atomic<uint32_t> g_panelRun{0};

class PanelSampler {
  public:
    explicit PanelSampler(uint32_t run = 0);
    PanelData Describe() const;
    // Null when a stop was requested or Windows refused the process list.
    std::optional<PanelData> Refresh(SampleTime at);

  private:
    struct FileFacts {
        std::wstring description, product, company;
        bool console = false;
    };
    struct Service {
        std::wstring name;
        bool updatesWindows = false;
    };

    const SYSTEM_PROCESS_INFORMATION* ReadProcessList();
    std::optional<PanelProcessorTimes> ReadProcessorTimes();
    std::optional<uint64_t> ReadDiskWork(HANDLE process) const;
    void ReadFolders();
    void ReadServices();
    void NameService(PanelProcess& process) const;
    std::wstring DosPath(std::wstring path);
    std::wstring ReadImagePath(uint32_t pid);
    const FileFacts& ReadFileFacts(const std::wstring& path);
    std::wstring ReadAppName(HANDLE process);
    bool IsHeadlessBrowser(const PanelProcess& process);
    std::shared_ptr<PanelProcess> DescribeProcess(
        const SYSTEM_PROCESS_INFORMATION& row);
    uint32_t ReadConsoleHost(HANDLE process) const;
    bool UpdateTable(const SYSTEM_PROCESS_INFORMATION* rows, SampleTime at);
    void MeasureDiskWork(bool busy);
    void MarkWindows();

    const uint32_t run_;
    // The classes are numbers because the headers don't know all of them.
    NTSTATUS(NTAPI* querySystem_)(ULONG, void*, ULONG, ULONG*) = nullptr;
    NTSTATUS(NTAPI* querySystemEx_)(ULONG, void*, ULONG, void*, ULONG,
                                    ULONG*) = nullptr;
    NTSTATUS(NTAPI* queryProcess_)(HANDLE, ULONG, void*, ULONG, ULONG*) =
        nullptr;
    bool diskWorkKnown_ = false;
    std::wstring cpuName_;
    double cpuGhz_ = 0;
    PanelFolders folders_;
    std::vector<std::pair<std::wstring, std::wstring>> drives_;
    std::vector<uint8_t> buffer_;
    std::unordered_map<std::wstring, FileFacts> files_;
    std::unordered_map<std::wstring, std::wstring> appNames_;
    std::unordered_map<uint32_t, Service> services_;
    bool serviceStarted_ = false;  // Before the previous refresh.
    PanelTable table_;
    std::optional<PanelProcessorTimes> processors_;
    std::deque<PanelTick> ticks_;
    PanelHistories histories_;
};

std::mutex g_panelSamplerMutex;  // Guards the next four.
HANDLE g_panelSamplerWakeEvent = nullptr;
[[clang::no_destroy]] std::optional<std::thread> g_panelSampler;
bool g_panelSamplerDone = false;  // The thread is on its way out.
uint32_t g_lastPanelRun = 0;

PanelSampler::PanelSampler(uint32_t run) : run_(run) {
    if (HMODULE ntdll = GetModuleHandleW(L"ntdll.dll")) {
        querySystem_ = reinterpret_cast<decltype(querySystem_)>(
            GetProcAddress(ntdll, "NtQuerySystemInformation"));
        querySystemEx_ = reinterpret_cast<decltype(querySystemEx_)>(
            GetProcAddress(ntdll, "NtQuerySystemInformationEx"));
        queryProcess_ = reinterpret_cast<decltype(queryProcess_)>(
            GetProcAddress(ntdll, "NtQueryInformationProcess"));
    }
    diskWorkKnown_ = ReadDiskWork(GetCurrentProcess()).has_value();
    ReadFolders();

    constexpr PCWSTR kProcessorKey =
        L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0";
    wchar_t name[128]{};
    DWORD size = sizeof(name);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, kProcessorKey, L"ProcessorNameString",
                     RRF_RT_REG_SZ, nullptr, name, &size) == ERROR_SUCCESS) {
        cpuName_ = PanelProcessorName(name);
    }
    DWORD megahertz = 0;
    size = sizeof(megahertz);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, kProcessorKey, L"~MHz",
                     RRF_RT_REG_DWORD, nullptr, &megahertz, &size) ==
        ERROR_SUCCESS) {
        cpuGhz_ = megahertz / 1000.0;
    }
}

// Everything that is known without the process list.
PanelData PanelSampler::Describe() const {
    PanelData data;
    data.at = SampleTime::clock::now();
    data.cpuName = cpuName_;
    std::lock_guard lock(g_panelMutex);
    data.gpuName = g_panelSources.gpuName;
    data.gpuFanRpm = g_panelSources.gpuFanRpm;
    data.disks = g_panelSources.disks;
    data.cpuGhz = cpuGhz_ * g_panelSources.cpuPerformance / 100.0;
    return data;
}

const SYSTEM_PROCESS_INFORMATION* PanelSampler::ReadProcessList() {
    constexpr NTSTATUS kLengthMismatch = static_cast<NTSTATUS>(0xC0000004);
    for (int attempt = 0; querySystem_ && attempt < 5; attempt++) {
        ULONG needed = 0;
        NTSTATUS status = querySystem_(SystemProcessInformation, buffer_.data(),
                                       static_cast<ULONG>(buffer_.size()),
                                       &needed);
        if (status >= 0) {
            return reinterpret_cast<const SYSTEM_PROCESS_INFORMATION*>(
                buffer_.data());
        }
        if (status != kLengthMismatch) {
            break;
        }
        // Processes can start between the two calls.
        buffer_.resize(needed + 256 * 1024);
    }
    return nullptr;
}

// More than 64 processors come in groups, and each group is asked for by itself.
std::optional<PanelProcessorTimes> PanelSampler::ReadProcessorTimes() {
    PanelProcessorTimes times;
    std::vector<SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION> processors;
    WORD groups = GetActiveProcessorGroupCount();
    for (WORD group = 0; group < groups; group++) {
        processors.resize(GetActiveProcessorCount(group));
        ULONG size = 0;
        if (!querySystemEx_ ||
            querySystemEx_(SystemProcessorPerformanceInformation, &group,
                           sizeof(group), processors.data(),
                           static_cast<ULONG>(processors.size() *
                                              sizeof(processors[0])),
                           &size) < 0) {
            return std::nullopt;
        }
        processors.resize(
            std::min(processors.size(), size / sizeof(processors[0])));
        for (const auto& item : processors) {
            times.total += static_cast<double>(item.KernelTime.QuadPart +
                                               item.UserTime.QuadPart);
            times.idle += static_cast<double>(item.IdleTime.QuadPart);
            times.interrupts += static_cast<double>(item.Reserved1[0].QuadPart +
                                                    item.Reserved1[1].QuadPart);
        }
    }
    return times.total > 0 ? std::optional(times) : std::nullopt;
}

std::optional<uint64_t> PanelSampler::ReadDiskWork(HANDLE process) const {
    constexpr ULONG kProcessEnergyValues = 76;
    PanelEnergyValues values{};
    ULONG size = 0;
    if (!queryProcess_ || !process ||
        queryProcess_(process, kProcessEnergyValues, &values, sizeof(values),
                      &size) < 0 ||
        size != sizeof(values) ||
        std::all_of(std::begin(values.cycles), std::end(values.cycles),
                    [](uint64_t cycles) { return cycles == 0; })) {
        return std::nullopt;
    }
    return values.diskEnergy;
}

void PanelSampler::ReadFolders() {
    wchar_t buffer[MAX_PATH]{};
    GetWindowsDirectoryW(buffer, MAX_PATH);
    folders_.windows = ToLower(buffer) + L"\\";
    auto add = [&](PCWSTR variable,
                   std::initializer_list<std::wstring_view> below) {
        DWORD length = GetEnvironmentVariableW(variable, buffer, MAX_PATH);
        if (length && length < MAX_PATH) {
            std::wstring root = ToLower(buffer) + L"\\";
            for (std::wstring_view folder : below) {
                folders_.roots.push_back(root + std::wstring(folder));
            }
        }
    };
    add(L"ProgramFiles", {L"", L"windowsapps\\"});
    add(L"ProgramFiles(x86)", {L""});
    add(L"ProgramData", {L""});
    add(L"LOCALAPPDATA", {L"", L"programs\\", L"microsoft\\"});
    add(L"APPDATA", {L""});
    add(L"USERPROFILE", {L""});
    std::sort(folders_.roots.begin(), folders_.roots.end(),
              [](const std::wstring& a, const std::wstring& b) {
                  return a.size() > b.size();
              });
}

void PanelSampler::ReadServices() {
    std::unique_ptr<std::remove_pointer_t<SC_HANDLE>,
                    decltype(&CloseServiceHandle)>
        manager(OpenSCManagerW(nullptr, nullptr, SC_MANAGER_ENUMERATE_SERVICE),
                CloseServiceHandle);
    if (!manager) {
        return;
    }
    services_.clear();
    std::vector<uint8_t> buffer(256 * 1024);
    DWORD resume = 0;
    for (int page = 0; page < 16; page++) {
        DWORD needed = 0, count = 0;
        BOOL complete = EnumServicesStatusExW(
            manager.get(), SC_ENUM_PROCESS_INFO, SERVICE_WIN32, SERVICE_ACTIVE,
            buffer.data(), static_cast<DWORD>(buffer.size()), &needed, &count,
            &resume, nullptr);
        if (!complete && GetLastError() != ERROR_MORE_DATA) {
            return;
        }
        auto* items =
            reinterpret_cast<const ENUM_SERVICE_STATUS_PROCESSW*>(buffer.data());
        for (DWORD i = 0; i < count; i++) {
            Service& service =
                services_[items[i].ServiceStatusProcess.dwProcessId];
            if (service.name.empty()) {
                service.name = items[i].lpDisplayName;
            } else if (!service.name.ends_with(L" +")) {
                service.name += L" +";
            }
            service.updatesWindows |=
                _wcsicmp(items[i].lpServiceName, L"wuauserv") == 0;
        }
        if (complete) {
            return;
        }
    }
}

void PanelSampler::NameService(PanelProcess& process) const {
    if (auto it = services_.find(process.pid); it != services_.end()) {
        process.updatesWindows = it->second.updatesWindows;
        if (process.file == L"svchost.exe") {
            process.service = it->second.name;
        }
    }
}

// Windows names an image by its device; programs know it by a letter. A path
// that stays as it was is on a network or a drive without a letter.
std::wstring PanelSampler::DosPath(std::wstring path) {
    for (int attempt = 0; attempt < 2; attempt++) {
        for (const auto& [device, letter] : drives_) {
            if (path.size() > device.size() &&
                _wcsnicmp(path.c_str(), device.c_str(), device.size()) == 0) {
                return letter + path.substr(device.size());
            }
        }
        if (attempt || !path.starts_with(L"\\Device\\HarddiskVolume")) {
            break;
        }
        drives_.clear();
        for (wchar_t letter = L'A'; letter <= L'Z'; letter++) {
            wchar_t device[512]{};
            const wchar_t name[] = {letter, L':', 0};
            if (QueryDosDeviceW(name, device, std::size(device))) {
                drives_.push_back({std::wstring(device) + L"\\",
                                   std::wstring(name) + L"\\"});
            }
        }
    }
    return path;
}

// Works for processes that cannot be opened, unlike the documented functions.
std::wstring PanelSampler::ReadImagePath(uint32_t pid) {
    constexpr ULONG kProcessIdInformation = 88;
    wchar_t buffer[1024];
    struct {
        HANDLE process;
        UNICODE_STRING name;
    } query{reinterpret_cast<HANDLE>(static_cast<uintptr_t>(pid)),
            {0, sizeof(buffer), buffer}};
    if (querySystem_(kProcessIdInformation, &query, sizeof(query), nullptr) < 0) {
        return {};
    }
    return DosPath(
        std::wstring(buffer, query.name.Length / sizeof(wchar_t)));
}

const PanelSampler::FileFacts& PanelSampler::ReadFileFacts(
    const std::wstring& path) {
    auto [entry, added] = files_.try_emplace(path);
    FileFacts& facts = entry->second;
    // A lost network share would hold up the panel for half a minute.
    if (!added || path.size() < 3 || path[1] != L':') {
        return facts;
    }
    constexpr DWORD kFlags = FILE_VER_GET_LOCALISED | FILE_VER_GET_NEUTRAL;
    DWORD ignored = 0;
    std::vector<uint8_t> version(
        GetFileVersionInfoSizeExW(kFlags, path.c_str(), &ignored));
    if (!version.empty() &&
        GetFileVersionInfoExW(kFlags, path.c_str(), 0,
                              static_cast<DWORD>(version.size()),
                              version.data())) {
        std::vector<std::pair<WORD, WORD>> languages;
        void* value = nullptr;
        UINT length = 0;
        if (VerQueryValueW(version.data(), L"\\VarFileInfo\\Translation", &value,
                           &length)) {
            auto* words = static_cast<const WORD*>(value);
            for (UINT i = 0; i + 1 < length / sizeof(WORD); i += 2) {
                languages.push_back({words[i], words[i + 1]});
            }
        }
        languages.insert(languages.end(),
                         {{0x409, 1200}, {0x409, 1252}, {0, 1200}});
        auto read = [&](PCWSTR key) -> std::wstring {
            for (auto [language, codePage] : languages) {
                wchar_t name[64];
                swprintf(name, std::size(name),
                         L"\\StringFileInfo\\%04x%04x\\%ls", language, codePage,
                         key);
                if (VerQueryValueW(version.data(), name, &value, &length) &&
                    length > 1) {
                    auto text = CleanPanelName(FixedWideToString(
                        static_cast<const wchar_t*>(value), length));
                    if (!text.empty()) {
                        return text;
                    }
                }
            }
            return {};
        };
        facts.description = read(L"FileDescription");
        facts.product = read(L"ProductName");
        facts.company = read(L"CompanyName");
    }
    if (g_panelRun != run_) {
        return facts;  // Nobody needs it; the drive may still have to wake up.
    }

    winrt::file_handle file(CreateFileW(
        path.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, 0, nullptr));
    uint8_t header[4096];
    DWORD read = 0;
    if (file && ReadFile(file.get(), header, sizeof(header), &read, nullptr) &&
        read >= sizeof(IMAGE_DOS_HEADER)) {
        IMAGE_DOS_HEADER dos;
        std::memcpy(&dos, header, sizeof(dos));
        size_t offset = static_cast<size_t>(dos.e_lfanew) +
                        offsetof(IMAGE_NT_HEADERS, OptionalHeader) +
                        offsetof(IMAGE_OPTIONAL_HEADER, Subsystem);
        WORD subsystem = 0;
        if (dos.e_magic == IMAGE_DOS_SIGNATURE && dos.e_lfanew > 0 &&
            offset + sizeof(subsystem) <= read) {
            std::memcpy(&subsystem, header + offset, sizeof(subsystem));
        }
        facts.console = subsystem == IMAGE_SUBSYSTEM_WINDOWS_CUI;
    }
    return facts;
}

// The name of a packaged app as Start shows it.
std::wstring PanelSampler::ReadAppName(HANDLE process) {
    wchar_t id[256];
    UINT32 length = std::size(id);
    if (GetApplicationUserModelId(process, &length, id) != ERROR_SUCCESS) {
        return {};
    }
    auto [entry, added] = appNames_.try_emplace(id);
    if (added) {
        try {
            using namespace winrt::Windows::ApplicationModel;
            // By name, because the other form keeps the object, which is no
            // longer valid when this thread leaves its apartment.
            entry->second =
                winrt::get_activation_factory<IAppInfoStatics>(
                    winrt::name_of<AppInfo>())
                    .GetFromAppUserModelId(id)
                    .DisplayInfo()
                    .DisplayName();
        } catch (const winrt::hresult_error&) {
            // The name of the package will do.
        }
    }
    return entry->second;
}

// The command line is searched for one switch and never kept.
bool PanelSampler::IsHeadlessBrowser(const PanelProcess& process) {
    constexpr ULONG kProcessCommandLine = 60;
    if (!process.handle || !queryProcess_ ||
        !PanelNameIsOneOf(process.file,
                          {L"chrome.exe", L"msedge.exe", L"chromium.exe",
                           L"brave.exe", L"firefox.exe", L"vivaldi.exe",
                           L"opera.exe"})) {
        return false;
    }
    std::vector<uint8_t> buffer(64 * 1024 + sizeof(UNICODE_STRING));
    ULONG size = 0;
    if (queryProcess_(process.handle.get(), kProcessCommandLine, buffer.data(),
                      static_cast<ULONG>(buffer.size()), &size) < 0) {
        return false;
    }
    auto* text = reinterpret_cast<const UNICODE_STRING*>(buffer.data());
    bool headless = PanelSwitchIsHeadless(
        {text->Buffer, text->Length / sizeof(wchar_t)});
    SecureZeroMemory(buffer.data(), buffer.size());
    return headless;
}

std::shared_ptr<PanelProcess> PanelSampler::DescribeProcess(
    const SYSTEM_PROCESS_INFORMATION& row) {
    auto process = std::make_shared<PanelProcess>();
    process->pid = static_cast<uint32_t>(
        reinterpret_cast<uintptr_t>(row.UniqueProcessId));
    process->created = row.CreateTime.QuadPart;
    process->name.assign(row.ImageName.Buffer ? row.ImageName.Buffer : L"",
                         row.ImageName.Length / sizeof(wchar_t));
    process->file = ToLower(process->name);
    if (process->file.ends_with(L".exe")) {
        process->name.resize(process->name.size() - 4);
    }
    process->path = ReadImagePath(process->pid);
    // Kept open: what a program did between its last sample and its end can be
    // read only through a handle.
    process->handle.attach(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                                       process->pid));
    if (process->handle) {
        wchar_t package[256];
        UINT32 length = std::size(package);
        if (GetPackageFamilyName(process->handle.get(), &length, package) ==
            ERROR_SUCCESS) {
            process->package = package;
            process->appName = ReadAppName(process->handle.get());
        }
    }
    const FileFacts& facts = ReadFileFacts(process->path);
    process->description = facts.description;
    process->product = facts.product;
    process->company = facts.company;
    process->console = facts.console;
    process->headless = Contains(process->file, L"headless") ||
                        IsHeadlessBrowser(*process);
    NameService(*process);
    ClassifyPanelProcess(*process, folders_);
    return process;
}

uint32_t PanelSampler::ReadConsoleHost(HANDLE process) const {
    ULONG_PTR host = 0;
    ULONG size = 0;
    return process && queryProcess_ &&
                   queryProcess_(process, ProcessConsoleHostProcess, &host,
                                 sizeof(host), &size) >= 0
               ? static_cast<uint32_t>(host & ~ULONG_PTR{3})
               : 0;
}

// False when nobody needs the apps any more.
bool PanelSampler::UpdateTable(const SYSTEM_PROCESS_INFORMATION* rows,
                               SampleTime at) {
    std::unordered_map<uint32_t, const SYSTEM_PROCESS_INFORMATION*> byPid;
    std::vector<const SYSTEM_PROCESS_INFORMATION*> fresh;
    auto pidOf = [](HANDLE id) {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(id));
    };
    bool servicesChanged = services_.empty();
    for (auto* row = rows;;) {
        uint32_t pid = pidOf(row->UniqueProcessId);
        if (pid) {  // Not the idle time.
            byPid[pid] = row;
            auto known = table_.byPid.find(pid);
            if (known == table_.byPid.end() ||
                known->second->created != row->CreateTime.QuadPart) {
                fresh.push_back(row);
                auto starter =
                    table_.byPid.find(pidOf(row->InheritedFromUniqueProcessId));
                servicesChanged |= starter != table_.byPid.end() &&
                                   starter->second->file == L"services.exe";
            }
        }
        if (!row->NextEntryOffset) {
            break;
        }
        row = reinterpret_cast<const SYSTEM_PROCESS_INFORMATION*>(
            reinterpret_cast<const uint8_t*>(row) + row->NextEntryOffset);
    }

    // cpu holds 100 ns units until Refresh knows the length of the interval.
    auto measure = [](PanelProcess& process, int64_t cpuTime,
                      uint64_t transferred) {
        process.cpu =
            static_cast<double>(std::max<int64_t>(0, cpuTime - process.cpuTime));
        process.transferredNow = transferred > process.transferred
                                     ? transferred - process.transferred
                                     : 0;
        process.cpuTime = cpuTime;
        process.transferred = transferred;
    };
    auto read = [&measure](PanelProcess& process,
                           const SYSTEM_PROCESS_INFORMATION& row) {
        measure(process, row.UserTime.QuadPart + row.KernelTime.QuadPart,
                row.IoCounters.ReadTransferCount +
                    row.IoCounters.WriteTransferCount);
        // The first reserved field is the private working set. Compressed
        // memory belongs to other programs.
        process.memoryMb =
            process.file == L"memory compression"
                ? 0
                : static_cast<double>(row.Reserved[0].QuadPart) / (1024 * 1024);
    };
    for (const auto& process : table_.processes) {
        auto it = byPid.find(process->pid);
        if (it != byPid.end() &&
            it->second->CreateTime.QuadPart == process->created) {
            read(*process, *it->second);
            continue;
        }
        process->finished = true;
        process->finishedAt = at;
        process->memoryMb = 0;
        services_.erase(process->pid);  // Another program can get the number.
        FILETIME created, exited, kernel, user;
        int64_t cpuTime = process->cpuTime;
        if (process->handle && GetProcessTimes(process->handle.get(), &created,
                                               &exited, &kernel, &user)) {
            cpuTime = static_cast<int64_t>(FileTimeValue(kernel) +
                                           FileTimeValue(user));
        }
        measure(*process, cpuTime, process->transferred);
    }

    // A host that has just started may not have its service yet.
    bool again = std::exchange(serviceStarted_, servicesChanged);
    if (servicesChanged || again) {
        ReadServices();
    }
    if (again) {
        for (const auto& process : table_.processes) {
            if (process->service.empty()) {
                NameService(*process);
            }
        }
    }
    std::sort(fresh.begin(), fresh.end(), [](auto* a, auto* b) {
        return a->CreateTime.QuadPart < b->CreateTime.QuadPart;
    });
    for (const auto* row : fresh) {
        if (g_panelRun != run_) {
            return false;
        }
        auto process = DescribeProcess(*row);
        read(*process, *row);
        HANDLE handle = process->handle.get();
        AddPanelProcess(table_, std::move(process),
                        pidOf(row->InheritedFromUniqueProcessId),
                        [&] { return ReadConsoleHost(handle); });
    }
    return true;
}

void PanelSampler::MeasureDiskWork(bool busy) {
    for (const auto& process : table_.processes) {
        auto before = process->diskWork;
        process->diskWork = busy && diskWorkKnown_
                                ? ReadDiskWork(process->handle.get())
                                : std::nullopt;
        process->diskWorkNow =
            before && process->diskWork && *process->diskWork > *before
                ? static_cast<double>(*process->diskWork - *before)
                : 0;
    }
}

void PanelSampler::MarkWindows() {
    // Nothing in the callback can throw into Windows.
    EnumWindows(
        [](HWND window, LPARAM parameter) -> BOOL {
            auto& byPid = reinterpret_cast<PanelTable*>(parameter)->byPid;
            DWORD pid = 0;
            GetWindowThreadProcessId(window, &pid);
            auto it = byPid.find(pid);
            if (it == byPid.end() || it->second->showedWindow) {
                return TRUE;
            }
            DWORD cloaked = 0;
            RECT rect{};
            if (IsWindowVisible(window) && !GetWindow(window, GW_OWNER) &&
                !(GetWindowLongPtrW(window, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) &&
                (IsIconic(window) ||
                 (GetWindowRect(window, &rect) && rect.right - rect.left > 1 &&
                  rect.bottom - rect.top > 1))) {
                // A window on another virtual desktop is cloaked by the shell.
                DwmGetWindowAttribute(window, DWMWA_CLOAKED, &cloaked,
                                      sizeof(cloaked));
                it->second->showedWindow =
                    !cloaked || cloaked == DWM_CLOAKED_SHELL;
            }
            it->second->hadHiddenWindow = true;
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&table_));
}

std::optional<PanelData> PanelSampler::Refresh(SampleTime at) {
    auto processors = ReadProcessorTimes();
    auto* rows = ReadProcessList();
    if (!processors || !rows || !UpdateTable(rows, at)) {
        return std::nullopt;
    }
    if (!g_panelOpen) {
        // An open panel keeps its rows.
        ForgetOldPanelStarters(table_, at);
    }
    MarkWindows();

    PanelData data = Describe();
    data.at = at;
    MeasureDiskWork(std::any_of(
        data.disks.begin(), data.disks.end(),
        [](const PanelDisk& disk) { return disk.active.value_or(0) >= 20; }));

    double total = processors_ ? processors->total - processors_->total : 0;
    double perUnit = total > 0 ? 100.0 / total : 0;
    for (const auto& process : table_.processes) {
        process->cpu *= perUnit;
    }
    PanelTick tick;
    PanelGpuSample gpu;
    {
        std::lock_guard lock(g_panelMutex);
        gpu = g_panelSources.gpu;
        const auto& history = g_panelSources.history;
        tick.gpu = history.empty() ? 0 : history.back().gpu.value_or(0);
    }
    data.apps = BuildPanelApps(table_, gpu, tick);
    if (total > 0) {
        tick.cpu = std::clamp(
            100.0 - (processors->idle - processors_->idle) * perUnit, 0.0, 100.0);
        tick.interrupts = std::clamp(
            (processors->interrupts - processors_->interrupts) * perUnit, 0.0,
            tick.cpu);
        ExtendPanelHistories(histories_, data.apps, tick, at);
        ticks_.push_back(std::move(tick));
        if (ticks_.size() > kPanelMeanTicks) {
            ticks_.pop_front();
        }
        data.appsReady = true;
    }
    processors_ = processors;

    double appMemory = 0;
    for (PanelApp& app : data.apps) {
        appMemory += app.memoryMb;
        if (auto it = histories_.find(app.key); it != histories_.end()) {
            app.cpuHistory = it->second;
        }
    }
    AveragePanelLoads(data, ticks_);
    data.diskLeader = PickPanelDiskLeader(data, ticks_);
    MetricsSnapshot memory;
    ReadMemory(memory);
    data.systemMemoryMb = std::max(0.0, memory.ramUsedGb * 1024 - appMemory);
    DropFinishedPanelProcesses(table_);
    if (files_.size() > kPanelMostFiles) {
        files_.clear();  // Compilers and installers start ever new programs.
    }
    return data;
}

void PublishPanelData(uint32_t run, PanelData data) {
    auto published = std::make_shared<const PanelData>(std::move(data));
    std::lock_guard lock(g_panelMutex);
    if (g_panelRun == run) {
        g_panelData = std::move(published);
    }
}

// Without a panel the apps are read as often as the widget changes.
std::chrono::seconds PanelInterval(const ModSettings& settings) {
    int period = g_panelPeriod;
    return std::chrono::seconds(
        g_panelOpen ? period : std::max(period, settings.updateInterval));
}

// Just after a metrics sample, so that both describe the same second.
SampleTime NextPanelRefresh(SampleTime started,
                            SampleTime now,
                            std::chrono::seconds period) {
    SampleTime beat = started;
    {
        std::lock_guard lock(g_panelMutex);
        const auto& history = g_panelSources.history;
        if (!history.empty() &&
            now - history.back().at < std::chrono::seconds(3)) {
            beat = history.back().at + std::chrono::milliseconds(40);
        }
    }
    return AdvanceSampleDeadline(
        beat, std::max(now, started + period - std::chrono::milliseconds(500)),
        std::chrono::seconds(1));
}

void RunPanelSampler(uint32_t run) {
    struct Apartment {
        bool ready = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
        ~Apartment() {
            if (ready) {
                CoUninitialize();
            }
        }
    } apartment;
    auto sampler = std::make_unique<PanelSampler>(run);
    PublishPanelData(run, sampler->Describe());
    // The first refresh reads the names of all programs and doesn't count.
    // After it, slow refreshes in a row count up and quick ones down.
    std::optional<int> pace;
    while (true) {
        auto started = SampleTime::clock::now();
        if (auto data = sampler->Refresh(started)) {
            PublishPanelData(run, std::move(*data));
        }
        if (g_panelRun != run) {
            return;
        }
        bool slow = SampleTime::clock::now() - started >
                    std::chrono::milliseconds(30);
        pace = !pace ? 0
               : slow ? std::max(*pace, 0) + 1
                      : std::max(std::min(*pace, 0) - 1, -61);
        if (*pace == 3) {
            g_panelPeriod = 2;
        } else if (*pace == -60) {
            g_panelPeriod = 1;
        }
        for (DWORD result = WAIT_OBJECT_0; result == WAIT_OBJECT_0;) {
            auto now = SampleTime::clock::now();
            auto wait = std::chrono::ceil<std::chrono::milliseconds>(
                NextPanelRefresh(started, now,
                                 PanelInterval(*CurrentSettings())) -
                now);
            result = WaitForSingleObject(g_panelSamplerWakeEvent,
                                         static_cast<DWORD>(wait.count()));
            if (result == WAIT_FAILED) {
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }
            // A panel that opens ends a longer wait.
            ResetEvent(g_panelSamplerWakeEvent);
            if (g_panelRun != run) {
                return;
            }
        }
    }
}

// Ends soon after nobody needs the apps. If it is still busy when a panel opens
// again, it carries on with that one.
void PanelSamplerProc() {
    while (true) {
        try {
            uint32_t run = g_panelRun;
            ResetEvent(g_panelSamplerWakeEvent);
            if (run != g_panelRun) {
                continue;
            }
            if (run) {
                RunPanelSampler(run);
                continue;
            }
            std::lock_guard lock(g_panelSamplerMutex);
            if (!g_panelRun) {
                g_panelSamplerDone = true;
                return;
            }
        } catch (...) {
            // Everything it had is gone; start again with an empty table.
            Wh_Log(L"Reading the apps failed, for example for lack of memory");
            WaitForSingleObject(g_panelSamplerWakeEvent, 2000);
        }
    }
}

// The next two need g_panelSamplerMutex and don't wait for anything.
bool BeginPanelRun() {
    if (g_unloading) {
        return false;
    }
    if (g_panelSampler && g_panelSamplerDone) {
        g_panelSampler->join();
        g_panelSampler.reset();
    }
    if (!g_panelSamplerWakeEvent) {
        g_panelSamplerWakeEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!g_panelSamplerWakeEvent) {
            Wh_Log(L"Creating the panel event failed: %u", GetLastError());
            return false;
        }
    }
    if (!g_panelRun) {
        g_panelPeriod = 1;
        g_panelRun = ++g_lastPanelRun;
    }
    if (!g_panelSampler) {
        g_panelSamplerDone = false;
        try {
            g_panelSampler.emplace(PanelSamplerProc);
        } catch (...) {
            g_panelRun = 0;
            Wh_Log(L"Starting the panel thread failed");
            return false;
        }
    }
    return true;
}

// The thread can be reading a file on a drive that has to wake up.
void EndPanelRun() {
    g_panelRun = 0;
    if (g_panelSamplerWakeEvent) {
        SetEvent(g_panelSamplerWakeEvent);
    }
    std::lock_guard dataLock(g_panelMutex);
    g_panelData.reset();
}

// Called when a panel opens, on the thread of the taskbar.
bool StartPanelSampler() {
    {
        std::lock_guard lock(g_panelSamplerMutex);
        if (!BeginPanelRun()) {
            return false;
        }
        g_panelOpen = true;
        SetEvent(g_panelSamplerWakeEvent);
    }
    WakeMetricsWorker();
    return true;
}

// Called when the panel closes, on the thread of the taskbar.
void StopPanelSampler() {
    std::lock_guard lock(g_panelSamplerMutex);
    g_panelOpen = false;
    if (!g_panelKept) {
        EndPanelRun();
    }
}

// Metrics thread only, with new settings and every sample: whether the apps are
// read while no panel is open. It must not wake that thread, which can be on its
// way out.
void KeepPanelSampler(bool keep) {
    if (!keep && !g_panelKept) {
        return;
    }
    std::lock_guard lock(g_panelSamplerMutex);
    g_panelKept = keep && BeginPanelRun();
    if (!g_panelKept && !g_panelOpen) {
        EndPanelRun();
    }
}

// The reader works out its next turn again, for example for a new interval.
void WakePanelSampler() {
    std::lock_guard lock(g_panelSamplerMutex);
    if (g_panelSamplerWakeEvent) {
        SetEvent(g_panelSamplerWakeEvent);
    }
}

// Not on the thread of the taskbar.
void JoinPanelThread(std::thread& thread) {
    while (WaitForSingleObject(thread.native_handle(), 100) == WAIT_TIMEOUT) {
        CancelSynchronousIo(thread.native_handle());
    }
    thread.join();
}

// Called before the mod is unloaded, when nothing can start the thread again.
void JoinPanelSampler() {
    std::optional<std::thread> thread;
    {
        std::lock_guard lock(g_panelSamplerMutex);
        g_panelOpen = g_panelKept = false;
        EndPanelRun();
        thread.swap(g_panelSampler);
    }
    if (thread) {
        JoinPanelThread(*thread);
    }
    std::lock_guard lock(g_panelSamplerMutex);
    if (g_panelSamplerWakeEvent) {
        CloseHandle(g_panelSamplerWakeEvent);
        g_panelSamplerWakeEvent = nullptr;
    }
}

std::shared_ptr<const PanelData> LatestPanelData() {
    std::lock_guard lock(g_panelMutex);
    return g_panelData;
}

std::vector<PanelTotals> PanelTotalsHistory() {
    std::lock_guard lock(g_panelMutex);
    const auto& history = g_panelSources.history;
    return {history.begin(), history.end()};
}

// ===== End of the details panel's data. ====================================

std::wstring FormatFixed(double value, int decimals) {
    // Fixed-point integer formatting is independent of Explorer's CRT locale.
    long long scaled = std::llround(std::abs(value) * (decimals ? 10.0 : 1.0));
    std::wstring text = value < 0 && scaled ? L"-" : L"";
    text += std::to_wstring(decimals ? scaled / 10 : scaled);
    if (decimals) {
        text += L"." + std::to_wstring(scaled % 10);
    }
    return text;
}

std::wstring FormatPercent(double value) {
    wchar_t buffer[64];
    swprintf(buffer, std::size(buffer), L"%.0f%%",
             std::clamp(value, 0.0, 100.0));
    return buffer;
}

std::wstring FormatTemperature(const std::optional<double>& value) {
    return value ? FormatFixed(*value, 0) + L"°C" : L"--°C";
}

std::wstring FormatCapacity(double usedGb,
                            double totalGb,
                            bool available,
                            bool vram,
                            MemoryDecimals decimals) {
    if (!available || !std::isfinite(usedGb) || !std::isfinite(totalGb) ||
        totalGb <= 0.0) {
        return L"--/--G";
    }
    // Whole numbers would turn 0.4/0.5 GiB into 0/1G, so small capacities keep
    // their decimals whatever the setting says.
    bool small = totalGb < 4.0;
    // A 16 GiB card that reports 15.67 GiB shows 15.7G, so used/total does not
    // overstate free memory. The usual small firmware reservation still reads
    // as the installed size: 23.94 GiB is 24G. Windows reports RAM without the
    // part reserved for hardware, often an integrated GPU, so larger RAM totals
    // are rounded unless Both is chosen: 31.8 GiB is 32G.
    double roundingError = std::abs(totalGb - std::round(totalGb));
    bool keepsFraction = small || decimals == MemoryDecimals::Both ||
                         (vram && decimals == MemoryDecimals::Vram);
    int totalDecimals =
        totalGb < 1.0 || (keepsFraction &&
                          roundingError >= (totalGb < 4.0 ? 0.05 : 0.15))
            ? 1
            : 0;
    int usedDecimals = small || decimals != MemoryDecimals::None ? 1 : 0;
    return FormatFixed(usedGb, usedDecimals) + L"/" +
           FormatFixed(totalGb, totalDecimals) + L"G";
}

constexpr PCWSTR kNetworkByteUnits[] = {L" KB/s", L" MB/s", L" GB/s"};
constexpr PCWSTR kNetworkBitUnits[] = {L" Kbps", L" Mbps", L" Gbps"};

std::wstring FormatNetworkRate(double bytesPerSecond,
                               bool available,
                               bool bits) {
    if (!available || !std::isfinite(bytesPerSecond) || bytesPerSecond < 0) {
        return L"--";
    }
    double step = bits ? 1000.0 : 1024.0;
    double value = (bits ? bytesPerSecond * 8 : bytesPerSecond) / step;
    size_t unit = 0;
    while (value >= 999.5 && unit < 2) {
        value /= step;
        ++unit;
    }
    // At most three digits, so the column width stays fixed.
    value = std::min(value, 999.0);
    return FormatFixed(value, value < 9.95 ? 1 : 0) +
           (bits ? kNetworkBitUnits : kNetworkByteUnits)[unit];
}

enum class AlertLevel { Normal, Warning, Critical };

AlertLevel g_cpuTemperatureAlert = AlertLevel::Normal;
AlertLevel g_gpuTemperatureAlert = AlertLevel::Normal;
AlertLevel g_ramAlert = AlertLevel::Normal;
AlertLevel g_vramAlert = AlertLevel::Normal;

AlertLevel EvaluateAlert(double value,
                         double warning,
                         double critical,
                         AlertLevel previous,
                         double releaseMargin) {
    if (!std::isfinite(value)) {
        return AlertLevel::Normal;
    }
    if (value >= critical ||
        (previous == AlertLevel::Critical &&
         value >= critical - releaseMargin)) {
        return AlertLevel::Critical;
    }
    if (value >= warning ||
        (previous != AlertLevel::Normal && value >= warning - releaseMargin)) {
        return AlertLevel::Warning;
    }
    return AlertLevel::Normal;
}

std::optional<Color> ParseColor(const std::wstring& value) {
    std::wstring hex = value;
    if (!hex.empty() && hex.front() == L'#') {
        hex.erase(hex.begin());
    }
    if (hex.size() != 6 && hex.size() != 8) {
        return std::nullopt;
    }
    if (!std::all_of(hex.begin(), hex.end(), [](wchar_t character) {
            return std::iswxdigit(character) != 0;
        })) {
        return std::nullopt;
    }

    wchar_t* end = nullptr;
    unsigned long parsed = std::wcstoul(hex.c_str(), &end, 16);
    if (!end || *end) {
        return std::nullopt;
    }

    Color color{};
    if (hex.size() == 8) {
        color.A = static_cast<uint8_t>((parsed >> 24) & 0xFF);
    } else {
        color.A = 0xFF;
    }
    color.R = static_cast<uint8_t>((parsed >> 16) & 0xFF);
    color.G = static_cast<uint8_t>((parsed >> 8) & 0xFF);
    color.B = static_cast<uint8_t>(parsed & 0xFF);
    return color;
}

Color MakeColor(uint8_t alpha, uint8_t red, uint8_t green, uint8_t blue) {
    Color color{};
    color.A = alpha;
    color.R = red;
    color.G = green;
    color.B = blue;
    return color;
}

SolidColorBrush BrushFromSetting(const std::wstring& value, Color fallback) {
    return SolidColorBrush(ParseColor(value).value_or(fallback));
}

ElementTheme ResolveWidgetTheme() {
    if (g_widget) {
        ElementTheme theme = g_widget.ActualTheme();
        if (theme != ElementTheme::Default) {
            return theme;
        }
    }
    Application application = Application::Current();
    return application && application.RequestedTheme() == ApplicationTheme::Light
               ? ElementTheme::Light
               : ElementTheme::Dark;
}

bool SystemColorsChanged() {
    HIGHCONTRASTW highContrast{};
    highContrast.cbSize = sizeof(highContrast);
    bool highContrastEnabled =
        SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(highContrast),
                              &highContrast, 0) &&
        (highContrast.dwFlags & HCF_HIGHCONTRASTON) != 0;
    return !g_themeBrushesInitialized ||
           highContrastEnabled != g_cachedHighContrast ||
           (highContrastEnabled &&
             (GetSysColor(COLOR_HIGHLIGHT) != g_cachedHighlightColor ||
              GetSysColor(COLOR_HOTLIGHT) != g_cachedHotlightColor ||
              GetSysColor(COLOR_WINDOWTEXT) != g_cachedWindowTextColor));
}

Color ColorFromColorRef(COLORREF value) {
    return MakeColor(0xFF, GetRValue(value), GetGValue(value),
                     GetBValue(value));
}

void ApplyCachedBrushesToVisuals() {
    for (XamlPath graph : {g_cpuGraph, g_gpuGraph}) {
        if (graph) {
            graph.Stroke(g_graphBrush);
        }
    }
    for (XamlRectangle track : {g_ramTrack, g_vramTrack}) {
        if (track) {
            track.Fill(g_graphBrush);
        }
    }
    for (XamlRectangle fill : {g_ramFill, g_vramFill}) {
        if (fill) {
            fill.Fill(g_graphBrush);
        }
    }
}

struct ThemeOpacityValues {
    double label;
    double value;
    double graph;
    double track;
    double fill;
};

constexpr ThemeOpacityValues ResolveThemeOpacities(bool highContrast,
                                                    int textOpacityPercent) {
    double textOpacity =
        static_cast<double>(textOpacityPercent) / 100.0;
    return highContrast
               ? ThemeOpacityValues{1.0, 1.0, 1.0, 0.45, 1.0}
               : ThemeOpacityValues{textOpacity * 0.62, textOpacity, 0.78,
                                    0.18, 0.76};
}

void ApplyThemeOpacities(const ModSettings& settings) {
    bool highContrast = settings.adaptiveColors && g_cachedHighContrast;
    ThemeOpacityValues opacities =
        ResolveThemeOpacities(highContrast, settings.textOpacity);
    for (TextBlock label : {g_cpuLabel, g_gpuLabel, g_ramLabel, g_vramLabel,
                            g_netDownLabel, g_netUpLabel}) {
        if (label) {
            label.Opacity(opacities.label);
        }
    }
    for (TextBlock value :
         {g_cpuUsageText, g_cpuTempText, g_gpuUsageText, g_gpuTempText,
          g_ramPercentText, g_ramCapacityText, g_vramPercentText,
          g_vramCapacityText, g_netDownText, g_netUpText}) {
        if (value) {
            value.Opacity(opacities.value);
        }
    }
    for (XamlPath graph : {g_cpuGraph, g_gpuGraph}) {
        if (graph) {
            graph.Opacity(opacities.graph);
        }
    }
    for (XamlRectangle track : {g_ramTrack, g_vramTrack}) {
        if (track) {
            track.Opacity(opacities.track);
        }
    }
    for (XamlRectangle fill : {g_ramFill, g_vramFill}) {
        if (fill) {
            fill.Opacity(opacities.fill);
        }
    }
}

void RefreshThemeBrushes(const ModSettings& settings) {
    ElementTheme theme = ResolveWidgetTheme();
    g_cachedWidgetTheme = theme;
    g_themeBrushesInitialized = true;
    HIGHCONTRASTW highContrast{};
    highContrast.cbSize = sizeof(highContrast);
    g_cachedHighContrast =
        SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(highContrast),
                              &highContrast, 0) &&
        (highContrast.dwFlags & HCF_HIGHCONTRASTON) != 0;
    g_cachedHighlightColor = GetSysColor(COLOR_HIGHLIGHT);
    g_cachedHotlightColor = GetSysColor(COLOR_HOTLIGHT);
    g_cachedWindowTextColor = GetSysColor(COLOR_WINDOWTEXT);
    if (settings.adaptiveColors) {
        bool light = theme == ElementTheme::Light;
        g_textBrush = nullptr;
        if (g_cachedHighContrast) {
            g_graphBrush =
                SolidColorBrush(ColorFromColorRef(g_cachedWindowTextColor));
            g_warningBrush =
                SolidColorBrush(ColorFromColorRef(g_cachedHotlightColor));
            g_criticalBrush =
                SolidColorBrush(ColorFromColorRef(g_cachedHighlightColor));
        } else {
            g_graphBrush = BrushFromSetting(
                light ? kLightGraphColor : kDefaultGraphColor,
                MakeColor(0xFF, 0x78, 0xA8, 0xFF));
            g_warningBrush = BrushFromSetting(
                light ? kLightWarningColor : kDefaultWarningColor,
                MakeColor(0xFF, 0xFF, 0xB9, 0x00));
            g_criticalBrush = BrushFromSetting(
                light ? kLightCriticalColor : kDefaultCriticalColor,
                MakeColor(0xFF, 0xFF, 0x6B, 0x6B));
        }
    } else {
        auto textColor = ParseColor(settings.textColor);
        g_textBrush = textColor ? SolidColorBrush(*textColor) : nullptr;
        g_graphBrush = BrushFromSetting(settings.graphColor,
                                        MakeColor(0xFF, 0x78, 0xA8, 0xFF));
        g_warningBrush = BrushFromSetting(settings.warningColor,
                                          MakeColor(0xFF, 0xFF, 0xB9, 0x00));
        g_criticalBrush = BrushFromSetting(
            settings.criticalColor, MakeColor(0xFF, 0xFF, 0x6B, 0x6B));
    }
    ApplyCachedBrushesToVisuals();
    ApplyThemeOpacities(settings);
}

void SetTextIfChanged(TextBlock text, const std::wstring& value) {
    if (!text) {
        return;
    }
    hstring current = text.Text();
    if (current.size() != value.size() ||
        !std::equal(value.begin(), value.end(), current.begin())) {
        text.Text(value);
    }
}

void PruneHistory(std::deque<HistorySample>& history,
                  SampleTime end,
                  int historySeconds) {
    auto cutoff = end - std::chrono::seconds(historySeconds);
    while (!history.empty() && history.front().time < cutoff) {
        history.pop_front();
    }
}

void ApplyHistorySample(std::deque<HistorySample>& history,
                        bool available,
                        double value,
                        SampleTime time,
                        int historySeconds) {
    history.push_back({time, available && std::isfinite(value)
                                 ? std::optional(std::clamp(value, 0.0, 100.0))
                                 : std::nullopt});
    PruneHistory(history, time, historySeconds);
}

struct SparklinePoint {
    float x;
    float y;
};
using SparklineRuns = std::vector<std::vector<SparklinePoint>>;

SparklineRuns BuildSparklineRuns(const std::deque<HistorySample>& history,
                                 int historySeconds,
                                 int updateInterval,
                                 double width,
                                 double height,
                                 SampleTime end = {}) {
    SparklineRuns runs;
    if (history.empty() || historySeconds <= 0 || width <= 1 || height <= 2) {
        return runs;
    }
    if (end == SampleTime{}) end = history.back().time;
    auto cutoff = end - std::chrono::seconds(historySeconds);
    bool connected = false;
    SampleTime previous{};
    for (const auto& sample : history) {
        if (sample.time < cutoff || !sample.value) {
            connected = false;
            continue;
        }
        double secondsSincePrevious =
            std::chrono::duration<double>(sample.time - previous).count();
        if (!connected || secondsSincePrevious > updateInterval * 1.5) {
            runs.emplace_back();
        }
        double age = std::chrono::duration<double>(end - sample.time).count();
        runs.back().push_back({
            static_cast<float>(width * (1.0 - age / historySeconds)),
            static_cast<float>(1.0 + (100.0 - *sample.value) / 100.0 *
                                        (height - 2.0))});
        previous = sample.time;
        connected = true;
    }
    // A single reading has no duration; don't connect it across a missing sample.
    std::erase_if(runs, [](const auto& run) { return run.size() < 2; });
    return runs;
}

void UpdateSparkline(XamlPath graph,
                     const std::deque<HistorySample>& history,
                     const ModSettings& settings,
                     SampleTime end,
                     double width,
                     bool visible) {
    if (!graph) {
        return;
    }
    auto runs =
        BuildSparklineRuns(history, settings.historySeconds,
                           settings.updateInterval, width, kGraphHeight, end);
    graph.Visibility(runs.empty() || !visible ? Visibility::Collapsed
                                              : Visibility::Visible);
    auto geometry = graph.Data().try_as<PathGeometry>();
    if (!geometry) {
        geometry = PathGeometry();
        graph.Data(geometry);
    }
    auto figures = geometry.Figures();
    while (figures.Size() > runs.size()) {
        figures.RemoveAtEnd();
    }
    for (size_t i = 0; i < runs.size(); ++i) {
        if (i == figures.Size()) {
            PathFigure figure;
            figure.IsClosed(false);
            figure.IsFilled(false);
            figures.Append(figure);
        }
        auto figure = figures.GetAt(static_cast<uint32_t>(i));
        const auto& run = runs[i];
        figure.StartPoint(Point{run.front().x, run.front().y});
        auto segments = figure.Segments();
        while (segments.Size() + 1 > run.size()) {
            segments.RemoveAtEnd();
        }
        for (size_t j = 1; j < run.size(); ++j) {
            if (j > segments.Size()) {
                segments.Append(LineSegment());
            }
            auto segment = segments.GetAt(static_cast<uint32_t>(j - 1))
                               .as<LineSegment>();
            Point point{run[j].x, run[j].y};
            Point previous = segment.Point();
            if (point.X != previous.X || point.Y != previous.Y) {
                segment.Point(point);
            }
        }
    }
}

// Collection and visibility checks share one limit: a control that is found but
// cannot be walked back to the root would silently stop being an obstacle.
constexpr int kTaskbarTreeDepth = 64;

template <typename F>
FrameworkElement FindChildRecursive(FrameworkElement element,
                                    F callback,
                                    int depth = 32) {
    if (!element || depth <= 0) {
        return nullptr;
    }
    int count = VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            continue;
        }
        if (callback(child)) {
            return child;
        }
        if (auto nested = FindChildRecursive(child, callback, depth - 1)) {
            return nested;
        }
    }
    return nullptr;
}

FrameworkElement FindDirectChildByName(FrameworkElement parent, PCWSTR name) {
    if (!parent) {
        return nullptr;
    }
    int count = VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(parent, i)
                         .try_as<FrameworkElement>();
        if (child && child.Name() == name) {
            return child;
        }
    }
    return nullptr;
}

double WidgetHeightForTaskbar(double availableHeight) {
    return std::isfinite(availableHeight) && availableHeight > 0.0
               ? std::min(kWidgetHeight, availableHeight)
               : kWidgetHeight;
}

struct WidgetColumnWidths {
    double left, right, graph;
};
WidgetColumnWidths ResolveWidgetColumns(double width) {
    width -= 2 * kWidgetSidePadding;
    double right = std::clamp(width * 0.38, 145.0, 170.0);
    double left = width - kColumnGap - right;
    return {left, right,
            std::max(24.0, left - kMetricLabelWidth - kMetricUsageWidth -
                               kMetricTempWidth - kGraphLeftGap)};
}
// Keep GDI+ alive across cached font measurements and editor reopenings.
// MinGW's GenericTypographic wrapper retains a native handle between calls.
ULONG_PTR g_fontGraphicsToken = 0;
bool EnsureFontGraphics() {
    if (g_fontGraphicsToken) {
        return true;
    }
    Gdiplus::GdiplusStartupInput input;
    return Gdiplus::GdiplusStartup(&g_fontGraphicsToken, &input, nullptr) ==
           Gdiplus::Ok;
}
void StopFontGraphics() {
    if (g_fontGraphicsToken) {
        Gdiplus::GdiplusShutdown(g_fontGraphicsToken);
        g_fontGraphicsToken = 0;
    }
}
std::unique_ptr<Gdiplus::Font> CreateWidgetPreviewFont(std::wstring name,
                                                       double size,
                                                       int weight) {
    int style =
        weight >= 600 ? Gdiplus::FontStyleBold : Gdiplus::FontStyleRegular;
    if (name == L"Segoe UI" && weight == 600) {
        name = L"Segoe UI Semibold";
        style = Gdiplus::FontStyleRegular;
    }
    auto font = std::make_unique<Gdiplus::Font>(
        name.c_str(), static_cast<float>(size), style, Gdiplus::UnitPixel);
    if (font->GetLastStatus() != Gdiplus::Ok) {
        font = std::make_unique<Gdiplus::Font>(
            L"Segoe UI", static_cast<float>(size), style, Gdiplus::UnitPixel);
    }
    return font;
}
struct WidgetFontMetrics {
    std::array<double, 12> widths{28, 34, 40, 43, 38, 48,
                                  28, 34, 40, 43, 38, 48};
    double textHeight = 15;
    double netLabel = 12, netValue = 52;
};
struct WidgetLayout {
    WidgetLayoutMode mode = WidgetLayoutMode::Full;
    double width = 410, height = kWidgetHeight, scale = 1;
    double rowHeight = kRowHeight, rowGap = kRowGap;
    std::array<double, 4> groups{};  // CPU, GPU, RAM, VRAM.
    std::array<Rect, 12> cells{};    // CPU, RAM, GPU, VRAM, three fields each.
    std::array<Rect, 2> graphs{}, bars{};
    double net = 0;                  // Network group width; 0 when hidden.
    std::array<Rect, 4> netCells{};  // Down label/value, up label/value.
    bool legacy = true, showGraphs = true, showMemoryDetails = true;
    bool showTemperatures = true;
    std::array<bool, 2> graphVisible{true, true};
};
std::optional<WidgetLayout> g_widgetLayout;
std::wstring g_measuredFontFamily;
int g_measuredFontSize = 0;
bool g_measuredNetworkBits = false;
std::array<std::wstring, 2> g_capacityBudgets{L"--/--G", L"--/--G"};
uint64_t g_capacityBudgetRevision = 0, g_measuredCapacityRevision = 0;
WidgetFontMetrics g_widgetFontMetrics;

// This cache is accessed only on the owning widget UI thread. Preview receives
// a value copy; no TextBlock or other XAML object crosses a taskbar thread.
WidgetFontMetrics MeasureWidgetFont(const ModSettings& settings) {
    if (g_measuredFontFamily == settings.fontFamily &&
        g_measuredFontSize == settings.fontSize &&
        g_measuredNetworkBits == settings.networkBits &&
        g_measuredCapacityRevision == g_capacityBudgetRevision) {
        return g_widgetFontMetrics;
    }
    // XAML and GDI+ can have different line metrics for the same family.
    // Reserve the larger measured bounds so destination previews cannot clip.
    if (!EnsureFontGraphics()) {
        throw hresult_error(E_FAIL, L"Cannot measure the native preview font");
    }
    Gdiplus::Bitmap bitmap(1, 1, PixelFormat32bppPARGB);
    Gdiplus::Graphics graphics(&bitmap);
    auto labelFont =
        CreateWidgetPreviewFont(settings.fontFamily, settings.fontSize, 600);
    auto valueFont =
        CreateWidgetPreviewFont(settings.fontFamily, settings.fontSize, 400);
    Gdiplus::StringFormat format(Gdiplus::StringFormat::GenericTypographic());
    format.SetFormatFlags(format.GetFormatFlags() |
                          Gdiplus::StringFormatFlagsNoWrap);
    WidgetFontMetrics result;
    result.widths.fill(0);
    result.textHeight = 0;
    TextBlock probe;
    probe.FontFamily(Media::FontFamily(settings.fontFamily));
    probe.FontSize(settings.fontSize);
    probe.TextWrapping(TextWrapping::NoWrap);
    auto measure = [&](PCWSTR value, bool label) {
        probe.FontWeight(label ? Text::FontWeights::SemiBold()
                               : Text::FontWeights::Normal());
        probe.Text(value);
        probe.Measure(Size{4096, 4096});
        auto size = probe.DesiredSize();
        Gdiplus::RectF native;
        auto status =
            graphics.MeasureString(value, static_cast<int>(wcslen(value)),
                                   label ? labelFont.get() : valueFont.get(),
                                   Gdiplus::PointF(0, 0), &format, &native);
        if (status != Gdiplus::Ok) {
            throw hresult_error(E_FAIL,
                                L"Cannot measure the native preview text");
        }
        result.textHeight = std::max(
            {result.textHeight, std::ceil(static_cast<double>(size.Height)),
             std::ceil(static_cast<double>(native.Height))});
        return std::ceil(std::max(static_cast<double>(size.Width),
                                  static_cast<double>(native.Width))) +
               2;
    };
    for (auto [index, label] :
         {std::pair{0, L"CPU"}, {6, L"GPU"}, {3, L"RAM"}, {9, L"VRAM"}}) {
        result.widths[index] = measure(label, true);
    }
    double percent = measure(L"--%", false),
           temperature = measure(L"--°C", false);
    for (int value = 0; value <= 100; ++value) {
        auto text = FormatPercent(value);
        percent = std::max(percent, measure(text.c_str(), false));
    }
    // Covers rounded Shared Memory/Registry and native thermal-zone values.
    for (int value = -74; value <= 200; ++value) {
        auto text = FormatTemperature(static_cast<double>(value));
        temperature = std::max(temperature, measure(text.c_str(), false));
    }
    for (int index : {1, 4, 7, 10}) {
        result.widths[index] = percent;
    }
    for (int index : {2, 8}) {
        result.widths[index] = temperature;
    }
    for (size_t memory = 0; memory < g_capacityBudgets.size(); ++memory) {
        double width = measure(L"--/--G", false);
        // Use the known total's digit count, reserving every possible digit
        // width so changing usage cannot resize the capacity column.
        for (wchar_t digit = L'0'; digit <= L'9'; ++digit) {
            auto text = g_capacityBudgets[memory];
            for (auto& ch : text) {
                if (ch >= L'0' && ch <= L'9') {
                    ch = digit;
                }
            }
            width = std::max(width, measure(text.c_str(), false));
        }
        result.widths[memory == 0 ? 5 : 11] = width;
    }
    result.netLabel =
        std::max(measure(L"\u2193", true), measure(L"\u2191", true));
    result.netValue = measure(L"--", false);
    for (PCWSTR unit :
         settings.networkBits ? kNetworkBitUnits : kNetworkByteUnits) {
        for (wchar_t digit = L'0'; digit <= L'9'; ++digit) {
            for (auto text :
                 {std::wstring(3, digit), std::wstring{digit, L'.', digit}}) {
                text += unit;
                result.netValue =
                    std::max(result.netValue, measure(text.c_str(), false));
            }
        }
    }
    // Separates the arrow from the widest value.
    result.netValue += 4;
    if (!std::isfinite(result.textHeight) || result.textHeight <= 0) {
        throw hresult_error(E_FAIL, L"Cannot measure the widget font");
    }
    g_measuredFontFamily = settings.fontFamily;
    g_measuredFontSize = settings.fontSize;
    g_measuredNetworkBits = settings.networkBits;
    g_measuredCapacityRevision = g_capacityBudgetRevision;
    return g_widgetFontMetrics = result;
}

bool UpdateCapacityBudgets(const MetricsSnapshot& snapshot,
                           MemoryDecimals decimals) {
    bool changed = false;
    const double used[] = {snapshot.ramUsedGb, snapshot.vramUsedGb};
    const double total[] = {snapshot.ramTotalGb, snapshot.vramTotalGb};
    const bool available[] = {snapshot.ramAvailable, snapshot.vramAvailable};
    for (size_t i = 0; i < g_capacityBudgets.size(); ++i) {
        if (!available[i] || !std::isfinite(used[i]) ||
            !std::isfinite(total[i]) || total[i] <= 0) {
            continue;
        }
        auto budget =
            FormatCapacity(std::max(used[i], total[i]), total[i], true, i == 1,
                           decimals);
        if (budget != g_capacityBudgets[i]) {
            g_capacityBudgets[i] = std::move(budget);
            changed = true;
        }
    }
    if (changed) {
        ++g_capacityBudgetRevision;
    }
    return changed;
}

WidgetLayout BuildWidgetLayout(const ModSettings& settings,
                               const WidgetFontMetrics& font,
                               WidgetLayoutMode mode,
                               double availableHeight,
                               bool legacy = false) {
    WidgetLayout layout;
    layout.mode = mode;
    layout.legacy = legacy;
    layout.graphVisible = {mode == WidgetLayoutMode::Full && settings.showCpuGraph,
                           mode == WidgetLayoutMode::Full && settings.showGpuGraph};
    layout.showGraphs = layout.graphVisible[0] || layout.graphVisible[1];
    layout.showTemperatures = settings.temperatureSource != TemperatureSource::Disabled;
    layout.showMemoryDetails =
        mode == WidgetLayoutMode::Full || mode == WidgetLayoutMode::NoGraphs;
    bool single = mode == WidgetLayoutMode::CompactOneRow;
    auto widths = font.widths;
    // Identical field widths across stacked rows keep changing values aligned.
    // One row stacks nothing, so each label keeps its own measured width there;
    // otherwise RAM would reserve the width of the longer VRAM label.
    if (!single) {
        for (auto [a, b] :
             {std::pair{0, 6}, {1, 7}, {2, 8}, {3, 9}, {4, 10}, {5, 11}}) {
            widths[a] = widths[b] = std::max(widths[a], widths[b]);
        }
    }
    if (legacy) {
        widths = {28, 34, 40, 43, 38, 0, 28, 34, 40, 43, 38, 0};
    }
    double temperatureWidth = widths[2];
    if (!layout.showTemperatures) {
        widths[2] = widths[8] = 0;
    }
    if (!layout.showMemoryDetails) {
        widths[5] = widths[11] = 0;
    }
    double compute = widths[0] + widths[1] + widths[2];
    double memory = widths[3] + widths[4] + widths[5];
    // Used by one row only; stacked groups share the compute/memory columns.
    double gpu = widths[6] + widths[7] + widths[8];
    double vram = widths[9] + widths[10] + widths[11];
    // The network group is added after the configured width, so enabling it
    // never squeezes the graphs or memory columns.
    double net = settings.showNetwork ? font.netLabel + font.netValue : 0;
    layout.net = net;
    if (legacy) {
        auto columns = ResolveWidgetColumns(settings.width);
        compute = columns.left;
        memory = columns.right;
        if (!layout.showTemperatures) compute -= temperatureWidth;
        if (!layout.showGraphs) compute -= columns.graph + kGraphLeftGap;
        layout.width = 2 * kWidgetSidePadding + kColumnGap + compute + memory +
                       (net > 0 ? net + kColumnGap : 0);
        widths[5] = widths[11] = memory - widths[3] - widths[4];
    } else {
        if (layout.showGraphs) {
            compute += kGraphLeftGap + 24;
            double minimum =
                2 * kWidgetSidePadding + kColumnGap + compute + memory;
            // Hidden temperature cells must release space, not lengthen graphs.
            double preferredWidth = settings.width -
                (layout.showTemperatures ? 0 : temperatureWidth);
            compute += std::max(0.0, preferredWidth - minimum);
        }
        layout.width =
            2 * kWidgetSidePadding +
            (single ? compute + gpu + memory + vram + 3 * kColumnGap
                    : compute + memory + kColumnGap);
        if (net > 0) {
            layout.width += (single ? 2 : 1) * (net + kColumnGap);
        }
        double minimumRow =
            font.textHeight + (layout.showMemoryDetails ? 2.25 : 0);
        if (layout.showGraphs) {
            minimumRow = std::max(minimumRow, kGraphHeight + 1.25);
        }
        double nominalRow = std::max(kRowHeight, minimumRow);
        availableHeight = std::isfinite(availableHeight) && availableHeight > 0
                              ? availableHeight
                              : WidgetHeightForTaskbar(0);
        if (single) {
            layout.rowGap = 0;
            layout.rowHeight =
                std::max(minimumRow, std::min(nominalRow, availableHeight));
            layout.height = layout.rowHeight;
        } else {
            layout.rowGap =
                std::clamp(availableHeight - 2 * nominalRow, 0.0, kRowGap);
            layout.rowHeight = std::max(
                minimumRow,
                std::min(nominalRow, (availableHeight - layout.rowGap) / 2));
            layout.height = 2 * layout.rowHeight + layout.rowGap;
        }
    }
    layout.groups = {compute, single ? gpu : compute, memory,
                     single ? vram : memory};
    const int starts[] = {0, 6, 3, 9};
    double nextX = kWidgetSidePadding;
    for (int group = 0; group < 4; ++group) {
        int first = starts[group];
        double x = single ? nextX
                          : kWidgetSidePadding +
                                (group >= 2 ? compute + kColumnGap : 0);
        double y =
            single ? 0 : (group % 2) * (layout.rowHeight + layout.rowGap);
        double textHeight =
            layout.rowHeight -
            (!legacy && layout.showMemoryDetails && group >= 2 ? 2.25 : 0);
        double cellX = x;
        for (int field = 0; field < 3; ++field) {
            layout.cells[first + field] = {
                static_cast<float>(cellX), static_cast<float>(y),
                static_cast<float>(widths[first + field]),
                static_cast<float>(textHeight)};
            cellX += widths[first + field];
        }
        if (group < 2 && layout.graphVisible[group]) {
            layout.graphs[group] = {
                static_cast<float>(cellX + kGraphLeftGap),
                static_cast<float>(y + (layout.rowHeight - kGraphHeight) / 2),
                static_cast<float>(compute - (cellX - x) - kGraphLeftGap),
                static_cast<float>(kGraphHeight)};
        }
        if (group >= 2 && layout.showMemoryDetails) {
            layout.bars[group - 2] = {
                static_cast<float>(x),
                static_cast<float>(y + layout.rowHeight - 1.25),
                static_cast<float>(memory), 1.25f};
        }
        nextX += layout.groups[group] + kColumnGap;
    }
    for (int row = 0; net > 0 && row < 2; ++row) {
        double x = single
                       ? nextX + row * (net + kColumnGap)
                       : kWidgetSidePadding + compute + memory + 2 * kColumnGap;
        double y = single ? 0 : row * (layout.rowHeight + layout.rowGap);
        layout.netCells[2 * row] = {static_cast<float>(x),
                                    static_cast<float>(y),
                                    static_cast<float>(font.netLabel),
                                    static_cast<float>(layout.rowHeight)};
        layout.netCells[2 * row + 1] = {static_cast<float>(x + font.netLabel),
                                        static_cast<float>(y),
                                        static_cast<float>(font.netValue),
                                        static_cast<float>(layout.rowHeight)};
    }
    return layout;
}

bool SameWidgetLayout(const WidgetLayout& a, const WidgetLayout& b) {
    if (a.mode != b.mode || a.legacy != b.legacy || a.width != b.width ||
        a.height != b.height || a.rowHeight != b.rowHeight ||
        a.rowGap != b.rowGap || a.graphVisible != b.graphVisible ||
        a.showTemperatures != b.showTemperatures ||
        a.showMemoryDetails != b.showMemoryDetails) {
        return false;
    }
    for (size_t i = 0; i < a.cells.size(); ++i) {
        const auto& x = a.cells[i];
        const auto& y = b.cells[i];
        if (x.X != y.X || x.Y != y.Y || x.Width != y.Width ||
            x.Height != y.Height) {
            return false;
        }
    }
    for (size_t i = 0; i < a.netCells.size(); ++i) {
        const auto& x = a.netCells[i];
        const auto& y = b.netCells[i];
        if (x.X != y.X || x.Y != y.Y || x.Width != y.Width ||
            x.Height != y.Height) {
            return false;
        }
    }
    return a.groups == b.groups && a.net == b.net;
}

// Handles never leave the owning taskbar thread. Both primary and secondary
// widgets use this same tree, geometry and value renderer.
struct WidgetElements {
    Grid widget{nullptr}, host{nullptr};
    std::array<TextBlock, 16> texts{
        nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
    std::array<XamlPath, 2> graphs{nullptr, nullptr};
    std::array<XamlRectangle, 4> bars{nullptr, nullptr, nullptr, nullptr};
    std::array<Grid, 4> rows{nullptr, nullptr, nullptr, nullptr};
    std::array<Grid, 2> netRows{nullptr, nullptr};
};
WidgetElements PrimaryElements() {
    return {g_widget,
            g_widgetHost,
            {g_cpuLabel, g_cpuUsageText, g_cpuTempText, g_ramLabel,
             g_ramPercentText, g_ramCapacityText, g_gpuLabel, g_gpuUsageText,
             g_gpuTempText, g_vramLabel, g_vramPercentText, g_vramCapacityText,
             g_netDownLabel, g_netDownText, g_netUpLabel, g_netUpText},
            {g_cpuGraph, g_gpuGraph},
            {g_ramTrack, g_ramFill, g_vramTrack, g_vramFill},
            g_metricRows,
            g_netRows};
}

// XAML draws a named variable-font instance such as the default "Segoe UI
// Variable Text", but cannot resolve its line metrics and assumes a 0.9 em
// baseline in a 1.2 em line. A single row then ends up about one pixel above
// the native taskbar labels next to it. A second family supplies only the
// missing metrics; glyphs and widths stay the same. Stacked rows have no such
// neighbor and keep their spacing.
void ApplyElementFontFamily(const WidgetElements& view,
                            const ModSettings& settings,
                            bool single) {
    Media::FontFamily family(single ? settings.fontFamily + L", Segoe UI"
                                    : settings.fontFamily);
    for (auto text : view.texts) {
        if (text) {
            text.FontFamily(family);
        }
    }
}

void StyleWidgetElements(const WidgetElements& view,
                         const ModSettings& settings,
                         const std::array<SolidColorBrush, 3>& palette,
                         SolidColorBrush textBrush,
                         bool highContrast,
                         bool single = false) {
    auto opacity = ResolveThemeOpacities(highContrast, settings.textOpacity);
    ApplyElementFontFamily(view, settings, single);
    for (size_t i = 0; i < view.texts.size(); ++i) {
        auto text = view.texts[i];
        bool label = i == 0 || i == 3 || i == 6 || i == 9 || i == 12 || i == 14;
        text.FontSize(settings.fontSize);
        text.FontWeight(label ? Text::FontWeights::SemiBold()
                              : Text::FontWeights::Normal());
        text.Opacity(label ? opacity.label : opacity.value);
        text.TextWrapping(TextWrapping::NoWrap);
        text.TextTrimming(TextTrimming::CharacterEllipsis);
        if (textBrush)
            text.Foreground(textBrush);
        else
            text.ClearValue(TextBlock::ForegroundProperty());
    }
    for (auto graph : view.graphs) {
        graph.Stroke(palette[0]);
        graph.StrokeThickness(1.25);
        graph.StrokeStartLineCap(PenLineCap::Round);
        graph.StrokeEndLineCap(PenLineCap::Round);
        graph.StrokeLineJoin(PenLineJoin::Round);
        graph.Opacity(opacity.graph);
    }
    for (size_t i = 0; i < view.bars.size(); ++i) {
        view.bars[i].Fill(palette[0]);
        view.bars[i].Opacity(i % 2 ? opacity.fill : opacity.track);
    }
}

void ApplyElementGeometry(const WidgetElements& view,
                          const WidgetLayout& layout) {
    double oldWidth = view.bars[0].Width();
    double ramRatio = oldWidth > 0 ? view.bars[1].Width() / oldWidth : 0;
    double vramRatio = oldWidth > 0 ? view.bars[3].Width() / oldWidth : 0;
    view.widget.Width(layout.width);
    view.widget.Height(layout.height);
    view.widget.Padding(
        Thickness{kWidgetSidePadding, 0, kWidgetSidePadding, 0});
    bool single = layout.mode == WidgetLayoutMode::CompactOneRow;
    auto columns = view.widget.ColumnDefinitions();
    for (uint32_t i = 0; i < columns.Size(); ++i) {
        double width = 0;
        if (single) {
            if (i < 7) {
                width = i % 2 ? kColumnGap : layout.groups[i / 2];
            } else if (layout.net > 0) {
                width = i % 2 ? kColumnGap : layout.net;
            }
        } else if (i <= 2) {
            width = i == 1 ? kColumnGap : layout.groups[i == 0 ? 0 : 2];
        } else if (i <= 4 && layout.net > 0) {
            width = i == 3 ? kColumnGap : layout.net;
        }
        columns.GetAt(i).Width(GridLength{width, GridUnitType::Pixel});
    }
    auto rows = view.widget.RowDefinitions();
    rows.GetAt(0).Height(GridLength{layout.rowHeight, GridUnitType::Pixel});
    rows.GetAt(1).Height(
        GridLength{single ? 0 : layout.rowGap, GridUnitType::Pixel});
    rows.GetAt(2).Height(
        GridLength{single ? 0 : layout.rowHeight, GridUnitType::Pixel});
    const int starts[] = {0, 6, 3, 9};
    for (int group = 0; group < 4; ++group) {
        auto row = view.rows[group];
        if (!row) {
            continue;
        }
        Grid::SetColumn(row, single ? 2 * group : group < 2 ? 0 : 2);
        Grid::SetRow(row, single ? 0 : 2 * (group % 2));
        row.Height(layout.rowHeight);
        auto fields = row.ColumnDefinitions();
        for (int field = 0; field < 3; ++field) {
            fields.GetAt(field).Width(
                GridLength{layout.cells[starts[group] + field].Width,
                           GridUnitType::Pixel});
        }
        if (group < 2) {
            fields.GetAt(3).Width(GridLength{
                layout.graphVisible[group] ? layout.graphs[group].Width + kGraphLeftGap
                                  : 0,
                GridUnitType::Pixel});
        }
    }
    for (int index = 0; index < 2; ++index) {
        auto row = view.netRows[index];
        if (!row) {
            continue;
        }
        row.Visibility(layout.net > 0 ? Visibility::Visible
                                      : Visibility::Collapsed);
        Grid::SetColumn(row, single ? 8 + 2 * index : 4);
        Grid::SetRow(row, single ? 0 : 2 * index);
        row.Height(layout.rowHeight);
        auto fields = row.ColumnDefinitions();
        for (int field = 0; field < 2; ++field) {
            fields.GetAt(field).Width(GridLength{
                layout.netCells[2 * index + field].Width, GridUnitType::Pixel});
        }
    }
    for (TextBlock text : {view.texts[5], view.texts[11]}) {
        if (text) {
            text.Visibility(layout.showMemoryDetails ? Visibility::Visible
                                                     : Visibility::Collapsed);
        }
    }
    for (TextBlock text : {view.texts[2], view.texts[8]}) {
        if (text) {
            text.Visibility(layout.showTemperatures ? Visibility::Visible
                                                    : Visibility::Collapsed);
        }
    }
    for (TextBlock text : {view.texts[3], view.texts[4], view.texts[5],
                           view.texts[9], view.texts[10], view.texts[11]}) {
        if (text) {
            text.Margin(Thickness{
                0, 0, 0,
                !layout.legacy && layout.showMemoryDetails ? 2.25 : 0});
        }
    }
    for (size_t i = 0; i < view.graphs.size(); ++i) {
        auto graph = view.graphs[i];
        if (!graph) {
            continue;
        }
        graph.Width(layout.graphs[i].Width);
        graph.Height(kGraphHeight);
        if (!layout.graphVisible[i]) graph.Visibility(Visibility::Collapsed);
    }
    for (XamlRectangle bar :
         {view.bars[0], view.bars[2], view.bars[1], view.bars[3]}) {
        if (!bar) {
            continue;
        }
        bar.Visibility(layout.showMemoryDetails ? Visibility::Visible
                                                : Visibility::Collapsed);
    }
    view.bars[0].Width(layout.groups[2]);
    view.bars[2].Width(layout.groups[2]);
    view.bars[1].Width(layout.groups[2] * ramRatio);
    view.bars[3].Width(layout.groups[2] * vramRatio);
}

void UpdatePrimarySparklines(const ModSettings& settings, SampleTime now) {
    const auto* layout = g_widgetLayout ? &*g_widgetLayout : nullptr;
    UpdateSparkline(g_cpuGraph, g_cpuHistory, settings, now,
                    layout ? layout->graphs[0].Width : 0,
                    layout && layout->graphVisible[0]);
    UpdateSparkline(g_gpuGraph, g_gpuHistory, settings, now,
                    layout ? layout->graphs[1].Width : 0,
                    layout && layout->graphVisible[1]);
}

void ApplyWidgetGeometry(const ModSettings& settings,
                         const WidgetLayout& layout) {
    if (!g_widget) {
        return;
    }
    if (g_widgetLayout && SameWidgetLayout(*g_widgetLayout, layout)) {
        g_widgetLayout->scale = layout.scale;
        return;
    }
    ++g_widgetVisualRevision;
    g_widgetLayout = layout;
    g_memoryBarWidth = layout.groups[2];
    ApplyElementGeometry(PrimaryElements(), layout);
    ApplyElementFontFamily(PrimaryElements(), settings,
                           layout.mode == WidgetLayoutMode::CompactOneRow);
    auto now = SampleTime::clock::now();
    UpdatePrimarySparklines(settings, now);
}

// Geometry is a value snapshot: no XAML references cross a taskbar thread.
struct OccupiedInterval {
    double left = 0.0;
    double right = 0.0;
    bool movable = false;
    bool operator==(const OccupiedInterval&) const = default;
};
struct TaskbarGeometry {
    double width = 0.0;
    double height = 0.0;
    std::vector<OccupiedInterval> occupied;
    bool ready = false;
    bool operator==(const TaskbarGeometry&) const = default;
};
struct WidgetPointerAnchor {
    double x = 0;  // Logical cursor position in the destination taskbar.
    double fraction =
        0.5;  // Relative grab point, including the Viewbox's side margins.
};
struct PreferredPosition {
    double left = 0.0;
    double previousLeft = 0.0;
    std::optional<double> fraction =
        std::nullopt;  // Saved anchor uses the candidate's actual travel width.
    std::optional<WidgetPointerAnchor> pointer = std::nullopt;
};
struct TaskbarPlacement {
    double left = 0.0;
    double width = 0.0;
    double reserved = 0.0;
};
std::optional<TaskbarPlacement> g_dockReservationTrial;
bool g_dockReservationActive = false;
constexpr double kPlacementTolerance = 0.25;

bool Intersects(double left, double right, const OccupiedInterval& item) {
    return left < item.right - kPlacementTolerance &&
           right > item.left + kPlacementTolerance;
}
std::vector<OccupiedInterval> FreeTaskbarIntervals(
    double width,
    std::vector<OccupiedInterval> occupied) {
    std::vector<OccupiedInterval> free;
    std::erase_if(occupied, [](const auto& item) {
        return !std::isfinite(item.left) || !std::isfinite(item.right) ||
               item.right <= item.left;
    });
    std::sort(occupied.begin(), occupied.end(),
              [](const auto& a, const auto& b) { return a.left < b.left; });
    double end = 0.0;
    for (const auto& item : occupied) {
        double left = std::clamp(item.left, 0.0, width);
        double right = std::clamp(item.right, 0.0, width);
        if (left > end) {
            free.push_back({end, left});
        }
        end = std::max(end, right);
    }
    if (end < width) {
        free.push_back({end, width});
    }
    return free;
}
std::vector<OccupiedInterval> FreeWidgetIntervals(
    double width,
    std::vector<OccupiedInterval> occupied) {
    for (auto& item : occupied) {
        item.left -= kTaskbarClearance;
        item.right += kTaskbarClearance;
    }
    auto free = FreeTaskbarIntervals(width, std::move(occupied));
    for (auto& slot : free) {
        slot.left = std::max(slot.left, kTaskbarClearance);
        slot.right = std::min(slot.right, width - kTaskbarClearance);
    }
    std::erase_if(free,
                  [](const auto& slot) { return slot.right <= slot.left; });
    return free;
}
bool PlacementFits(const TaskbarGeometry& geometry,
                   const TaskbarPlacement& placement) {
    if (!std::isfinite(placement.width) || !std::isfinite(placement.left) ||
        placement.width <= 0 ||
        placement.left < kTaskbarClearance - kPlacementTolerance ||
        placement.left + placement.width >
            geometry.width - kTaskbarClearance + kPlacementTolerance) {
        return false;
    }
    for (const auto& item : geometry.occupied) {
        OccupiedInterval shifted = item;
        if (item.movable) {
            shifted.left += placement.reserved;
            shifted.right += placement.reserved;
            if (placement.reserved > 0 &&
                shifted.right > geometry.width + kPlacementTolerance) {
                return false;
            }
            for (const auto& fixed : geometry.occupied) {
                if (placement.reserved > 0 && !fixed.movable &&
                    Intersects(shifted.left, shifted.right, fixed)) {
                    return false;
                }
            }
        }
        shifted.left -= kTaskbarClearance;
        shifted.right += kTaskbarClearance;
        if (Intersects(placement.left, placement.left + placement.width,
                       shifted)) {
            return false;
        }
    }
    return true;
}
bool ReservedControlsFit(const TaskbarGeometry& arranged) {
    for (const auto& button : arranged.occupied) {
        if (!button.movable) {
            continue;
        }
        if (button.left < -kPlacementTolerance ||
            button.right > arranged.width + kPlacementTolerance) {
            return false;
        }
        for (const auto& fixed : arranged.occupied) {
            if (!fixed.movable &&
                Intersects(button.left, button.right, fixed)) {
                return false;
            }
        }
    }
    return true;
}

double PreferredLeftForWidget(const PreferredPosition& preferred,
                              const TaskbarGeometry& geometry,
                              double width,
                              double intrinsicWidth,
                              double intrinsicHeight) {
    if (preferred.pointer) {
        double scale = std::min(
            {1.0, width / intrinsicWidth,
             geometry.height > 0 ? geometry.height / intrinsicHeight : 1.0});
        double contentWidth = intrinsicWidth * scale;
        // Viewbox centers content when height limits its scale. Hold the same
        // relative point in that content, including on a different-sized
        // layout.
        double offset = (width - contentWidth) / 2 +
                        preferred.pointer->fraction * contentWidth;
        return preferred.pointer->x - std::clamp(offset, 0.0, width);
    }
    return preferred.fraction
               ? *preferred.fraction * std::max(0.0, geometry.width - width)
               : preferred.left;
}

TaskbarPlacement ResolvePlacementForSize(const ModSettings& settings,
                                         const TaskbarGeometry& geometry,
                                         PreferredPosition preferred,
                                         double desiredWidth,
                                         double minimumScale,
                                         double contentHeight,
                                         bool allowReservation = true,
                                         bool reservationOnly = false) {
    if (!geometry.ready || !std::isfinite(geometry.width) ||
        geometry.width <= 0) {
        return {};
    }
    if (!std::isfinite(geometry.height) || !std::isfinite(desiredWidth) ||
        desiredWidth <= 0 ||
        (geometry.height > 0 &&
         geometry.height / contentHeight + 1e-6 < minimumScale)) {
        return {};
    }
    double minimumWidth = desiredWidth * minimumScale;
    // The full layout already incorporates the configured preferred width.
    // Adaptive layouts need their measured size, bounded by actual free gaps.
    double maximumWidth = desiredWidth;
    double reservationGap =
        std::max<double>(kTaskbarClearance, settings.reserveGap);
    std::vector<OccupiedInterval> fixed;
    double firstButton = geometry.width;
    double maximumShift = geometry.width;
    bool hasButtons = false;
    for (const auto& item : geometry.occupied) {
        if (!item.movable) {
            fixed.push_back(item);
        } else {
            hasButtons = true;
            firstButton = std::min(firstButton, item.left);
            maximumShift = std::min(maximumShift, geometry.width - item.right);
            for (const auto& obstacle : geometry.occupied) {
                if (!obstacle.movable &&
                    obstacle.left >= item.right - kPlacementTolerance) {
                    maximumShift =
                        std::min(maximumShift, obstacle.left - item.right);
                }
            }
        }
    }
    // Prefer the largest readable size before distance. Otherwise saving the
    // snapped anchor can select a wider slot and a different adaptive layout.
    // Equal-distance choices stay near the preceding placement.
    for (bool shrink : {false, true}) {
        TaskbarPlacement best{};
        double bestDistance = HUGE_VAL, bestPrevious = HUGE_VAL;
        auto consider = [&](OccupiedInterval slot, bool reserve) {
            double width =
                shrink ? std::min<double>(maximumWidth, slot.right - slot.left)
                       : maximumWidth;
            if (width + 1e-6 < minimumWidth ||
                slot.right - slot.left + 1e-6 < width) {
                return;
            }
            double wanted = PreferredLeftForWidget(preferred, geometry, width,
                                                   desiredWidth, contentHeight);
            double left = std::clamp(wanted, slot.left,
                                     std::max(slot.left, slot.right - width));
            double shift =
                reserve
                    ? std::max(0.0, left + width + reservationGap - firstButton)
                    : 0.0;
            TaskbarPlacement candidate{left, width, shift};
            if (!PlacementFits(geometry, candidate)) {
                return;
            }
            double distance = std::abs(left - wanted);
            double previous = std::abs(left - preferred.previousLeft);
            bool larger = width > best.width + 1e-6;
            bool sameSize = std::abs(width - best.width) <= 1e-6;
            if (larger ||
                (sameSize &&
                 (distance < bestDistance - kPlacementTolerance ||
                  (std::abs(distance - bestDistance) <= kPlacementTolerance &&
                   (previous < bestPrevious - kPlacementTolerance ||
                    (std::abs(previous - bestPrevious) <= kPlacementTolerance &&
                     candidate.reserved < best.reserved)))))) {
                best = candidate;
                bestDistance = distance;
                bestPrevious = previous;
            }
        };
        if (!reservationOnly) {
            for (auto slot :
                 FreeWidgetIntervals(geometry.width, geometry.occupied)) {
                consider(slot, false);
            }
        }
        if (settings.reserveSpace && allowReservation && hasButtons &&
            maximumShift > 0) {
            for (auto slot : FreeWidgetIntervals(geometry.width, fixed)) {
                slot.right = std::min(
                    slot.right, firstButton + maximumShift - reservationGap);
                if (slot.right > slot.left) {
                    consider(slot, true);
                }
            }
        }
        if (best.width > 0) {
            return best;
        }
    }
    return {};
}

// The legacy solver remains independently testable; adaptive callers share
// the same obstacle/reservation algorithm with different measured size limits.

struct WidgetPlacement {
    TaskbarPlacement placement;
    WidgetLayout layout;
};
struct WidgetHostLayoutState {
    bool themed = false;
    std::optional<double> width, height;
    std::optional<Thickness> margin;
};
WidgetHostLayoutState g_hostLayoutState;

// Square XAML borders use a hollow CompositionNineGridBrush. A backdrop
// effect used as its source can disappear even though assignment succeeds.
// Use the native rounded-border path, expanded one DIP outside the host and
// clipped back to its square bounds. The corner curves stay outside the clip;
// deflating by thickness + 1 preserves the exact square inner border too.
// Keep the public Grid properties intact so Styler can update/remove them.
void UpdateWidgetCompositionBorder(Grid host) {
    if (host.Children().Size() < 2)
        return;
    auto layer = host.Children().GetAt(1).as<Canvas>();
    auto border = layer.Children().GetAt(0).as<Border>();
    auto brush = host.BorderBrush();
    auto radius = host.CornerRadius();
    auto thickness = host.BorderThickness();
    bool square = radius.TopLeft == 0 && radius.TopRight == 0 &&
                  radius.BottomLeft == 0 && radius.BottomRight == 0;
    bool effect = false;
    if (square && brush &&
        thickness.Left + thickness.Top + thickness.Right + thickness.Bottom >
            0) {
        if (auto composition =
                brush.try_as<Media::IXamlCompositionBrushBaseProtected>()) {
            auto nativeBrush = composition.CompositionBrush();
            if (auto nativeEffect =
                    nativeBrush.try_as<
                        Windows::UI::Composition::CompositionEffectBrush>()) {
                // WindhawkBlur's backdrop source is the affected case. Other
                // effects and native solid/surface borders keep native drawing.
                try {
                    effect =
                        nativeEffect.GetSourceParameter(L"backdrop")
                            .try_as<Windows::UI::Composition::
                                        CompositionBackdropBrush>() != nullptr;
                } catch (const winrt::hresult_error&) {
                }
            }
        }
    }
    if (!effect || host.ActualWidth() <= 0 || host.ActualHeight() <= 0) {
        if (layer.Visibility() != Visibility::Collapsed)
            layer.Visibility(Visibility::Collapsed);
        if (border.BorderBrush())
            border.BorderBrush(nullptr);
        return;
    }
    double width = host.ActualWidth(), height = host.ActualHeight();
    if (!(std::abs(border.Width() - width - 2) < .01))
        border.Width(width + 2);
    if (!(std::abs(border.Height() - height - 2) < .01))
        border.Height(height + 2);
    Thickness expanded{thickness.Left + 1, thickness.Top + 1,
                       thickness.Right + 1, thickness.Bottom + 1};
    if (border.BorderThickness() != expanded)
        border.BorderThickness(expanded);
    auto clip = border.Clip().as<RectangleGeometry>();
    Rect bounds{1, 1, static_cast<float>(width), static_cast<float>(height)};
    if (clip.Rect() != bounds)
        clip.Rect(bounds);
    auto padding = host.Padding();
    double left = -padding.Left - thickness.Left - 1;
    double top = -padding.Top - thickness.Top - 1;
    if (!(std::abs(Canvas::GetLeft(border) - left) < .01))
        Canvas::SetLeft(border, left);
    if (!(std::abs(Canvas::GetTop(border) - top) < .01))
        Canvas::SetTop(border, top);
    if (border.BorderBrush() != brush)
        border.BorderBrush(brush);
    if (layer.Visibility() != Visibility::Visible)
        layer.Visibility(Visibility::Visible);
}

struct WidgetBorderSubscriptions {
    std::optional<int64_t> brush, radius;
};
WidgetBorderSubscriptions g_borderSubscriptions;

bool UnregisterWidgetBorderCallbacks(Grid host,
                                     WidgetBorderSubscriptions& tokens) {
    bool removed = true;
    auto revoke = [&](DependencyProperty property,
                      std::optional<int64_t>& token) {
        if (!token)
            return;
        try {
            host.UnregisterPropertyChangedCallback(property, *token);
            token.reset();
        } catch (...) {
            Wh_Log(L"Removing widget border callback failed: %08X",
                   static_cast<unsigned>(winrt::to_hresult()));
            removed = false;
        }
    };
    revoke(Grid::BorderBrushProperty(), tokens.brush);
    revoke(Grid::CornerRadiusProperty(), tokens.radius);
    return removed;
}

void RegisterWidgetBorderCallbacks(Grid host,
                                   WidgetBorderSubscriptions& tokens) {
    // These properties invalidate rendering, not layout. The dependency
    // property callback already runs on the host's UI thread. It updates only
    // our child layer, without capturing the host or its owning controller.
    auto changed = [](DependencyObject const& sender,
                      DependencyProperty const&) {
        if (g_unloading)
            return;
        try {
            UpdateWidgetCompositionBorder(sender.as<Grid>());
        } catch (...) {
            Wh_Log(L"Updating widget border failed: %08X",
                   static_cast<unsigned>(winrt::to_hresult()));
        }
    };
    try {
        tokens.brush = host.RegisterPropertyChangedCallback(
            Grid::BorderBrushProperty(), changed);
        tokens.radius = host.RegisterPropertyChangedCallback(
            Grid::CornerRadiusProperty(), changed);
    } catch (...) {
        UnregisterWidgetBorderCallbacks(host, tokens);
        throw;
    }
}
WidgetPlacement ResolveWidgetPlacement(const ModSettings& settings,
                                       const TaskbarGeometry& geometry,
                                       PreferredPosition preferred,
                                       const WidgetFontMetrics& font,
                                       bool allowReservation = true,
                                       bool reservationOnly = false) {
    auto legacy = BuildWidgetLayout(settings, font, WidgetLayoutMode::Full,
                                    kWidgetHeight, true);
    auto evaluate = [&](WidgetLayout layout, double minimumScale) {
        auto placement = ResolvePlacementForSize(
            settings, geometry, preferred, layout.width, minimumScale,
            layout.height, allowReservation, reservationOnly);
        layout.scale = placement.width > 0
                           ? std::min({1.0, placement.width / layout.width,
                                       geometry.height > 0
                                           ? geometry.height / layout.height
                                           : 1.0})
                           : 0;
        return WidgetPlacement{placement, layout};
    };
    auto result = evaluate(legacy, std::max(0.85, 9.0 / settings.fontSize));
    // Preserve the existing normal-taskbar layout, including its accepted
    // shrinking.
    bool readableCells = font.textHeight <= kRowHeight;
    for (int index = 0; index < 12; ++index) {
        // Existing fixed cells need the measured glyph width; the extra two
        // DIP are an overhang allowance used when allocating adaptive cells.
        if ((index == 2 || index == 8) && !legacy.showTemperatures) continue;
        readableCells = readableCells &&
                        font.widths[index] - 2 <= legacy.cells[index].Width;
    }
    if (settings.preferredLayout == WidgetLayoutMode::Full && legacy.showGraphs &&
        result.placement.width > 0 && readableCells) {
        return result;
    }
    std::array modes{WidgetLayoutMode::Full, WidgetLayoutMode::NoGraphs,
                     WidgetLayoutMode::CompactTwoRows, WidgetLayoutMode::CompactOneRow};
    size_t first = static_cast<size_t>(settings.preferredLayout);
    if (settings.preferredLayout == WidgetLayoutMode::CompactOneRow) {
        // Same information, alternate shape: two rows need less horizontal room.
        std::swap(modes[2], modes[3]);
        first = 2;
    }
    for (size_t i = first; i < modes.size(); ++i) {
        result = evaluate(
            BuildWidgetLayout(settings, font, modes[i], geometry.height), 1);
        if (result.placement.width > 0) {
            return result;
        }
    }
    WidgetPlacement best{{}, legacy};
    best.layout.scale = 0;
    for (auto mode : {modes[2], modes[3]}) {
        result =
            evaluate(BuildWidgetLayout(settings, font, mode, geometry.height),
                     9.0 / settings.fontSize);
        if (result.placement.width > 0 &&
            result.layout.scale > best.layout.scale + 1e-6) {
            best = result;
        }
    }
    return best;
}

bool IsTaskbarObstacle(FrameworkElement element) {
    auto name = element.Name();
    auto type = winrt::get_class_name(element);
    std::wstring_view typeView(type);

    // The explicit names below cover known Windows 11 builds. Accept other
    // Taskbar buttons too, so a control added or renamed by a Windows update
    // still counts as occupied space.
    bool buttonLikeClass =
        typeView.starts_with(L"Taskbar.") &&
        typeView.find(L"Button") != std::wstring_view::npos;

    return name == L"SystemTrayFrame" ||
           type == L"SystemTray.SystemTrayFrame" ||
           type == L"Taskbar.StartButton" ||
           type == L"Taskbar.SearchBoxButton" ||
           type == L"Taskbar.SearchBoxLaunchListButton" ||
           type == L"Taskbar.TaskViewButton" ||
           type == L"Taskbar.TaskListButton" ||
           type == L"Taskbar.ExperienceToggleButton" ||
           type == L"Taskbar.OverflowToggleButton" ||
           type == L"Taskbar.AugmentedEntryPointButton" ||
           type == L"SystemTray.CopilotIcon" ||
           buttonLikeClass ||
           element.try_as<Controls::Primitives::ButtonBase>() != nullptr;
}
struct CachedTaskbarElement {
    FrameworkElement element{nullptr};
    DependencyObject parent{nullptr};
    int childCount = 0;
    bool obstacle = false;
    bool movable = false;
};
struct TaskbarGeometryCache {
    FrameworkElement root{nullptr};
    FrameworkElement searchRoot{nullptr};
    FrameworkElement repeater{nullptr};
    std::vector<CachedTaskbarElement> elements;
    bool complete = false;
};
[[clang::no_destroy]] std::optional<TaskbarGeometryCache> g_geometryCache;
TaskbarGeometryCache* CurrentGeometryCache() {
    if (!g_geometryCache) {
        g_geometryCache.emplace();
    }
    return &*g_geometryCache;
}
void CollectTaskbarObstacles(FrameworkElement element,
                             FrameworkElement repeater,
                             bool movable,
                             TaskbarGeometryCache& cache,
                             int depth = kTaskbarTreeDepth) {
    if (depth <= 0) {
        cache.complete = false;
        return;
    }
    if (!element || element.Name() == kWidgetName) {
        return;
    }
    movable = movable || (repeater && element == repeater);
    bool obstacle = IsTaskbarObstacle(element);
    int count = obstacle ? 0 : VisualTreeHelper::GetChildrenCount(element);
    cache.elements.push_back({element, VisualTreeHelper::GetParent(element),
                              count, obstacle, movable});
    if (obstacle) {
        return;  // Children are part of this button's hit area.
    }
    for (int i = 0; i < count; ++i) {
        CollectTaskbarObstacles(
            VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>(),
            repeater, movable, cache, depth - 1);
    }
}
bool GeometryCacheMatches(const TaskbarGeometryCache& cache,
                          FrameworkElement root,
                          FrameworkElement searchRoot,
                          FrameworkElement repeater) {
    if (cache.root != root || cache.searchRoot != searchRoot ||
        cache.repeater != repeater || !cache.complete) {
        return false;
    }
    for (const auto& item : cache.elements) {
        if (VisualTreeHelper::GetParent(item.element) != item.parent ||
            (!item.obstacle && VisualTreeHelper::GetChildrenCount(
                                   item.element) != item.childCount)) {
            return false;
        }
    }
    return true;
}
bool VisibleInTaskbar(FrameworkElement element, FrameworkElement searchRoot) {
    for (int depth = 0; element && depth <= kTaskbarTreeDepth; ++depth) {
        if (element.Visibility() != Visibility::Visible ||
            element.Opacity() <= 0) {
            return false;
        }
        if (element == searchRoot) {
            return true;
        }
        element =
            VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    }
    return false;
}
Thickness TaskbarContentInsets(FrameworkElement root) {
    if (auto grid = root.try_as<Grid>()) {
        auto padding = grid.Padding();
        auto border = grid.BorderThickness();
        return {padding.Left + border.Left, padding.Top + border.Top,
                padding.Right + border.Right, padding.Bottom + border.Bottom};
    }
    if (auto control = root.try_as<Control>()) {
        auto padding = control.Padding();
        auto border = control.BorderThickness();
        return {padding.Left + border.Left, padding.Top + border.Top,
                padding.Right + border.Right, padding.Bottom + border.Bottom};
    }
    return {};
}
TaskbarGeometry MeasureTaskbarGeometry(
    FrameworkElement root,
    FrameworkElement repeater,
    double ownReservation = 0.0,
    TaskbarGeometryCache* existingCache = nullptr) {
    TaskbarGeometry result;
    if (!root) {
        return result;
    }
    // Children are arranged inside the Grid's padding and border. Use that
    // same origin for obstacles, placement margins and the move projection.
    auto insets = TaskbarContentInsets(root);
    result.width = root.ActualWidth() - insets.Left - insets.Right;
    result.height = root.ActualHeight() - insets.Top - insets.Bottom;
    result.ready = std::isfinite(result.width) && result.width > 0 &&
                   std::isfinite(result.height) && result.height > 0;
    auto searchRoot = root;
    if (auto xaml = root.XamlRoot()) {
        if (auto content = xaml.Content().try_as<FrameworkElement>()) {
            searchRoot = content;
        }
    }
    TaskbarGeometryCache temporary;
    auto& cache = existingCache ? *existingCache : temporary;
    if (!GeometryCacheMatches(cache, root, searchRoot, repeater)) {
        cache.root = root;
        cache.searchRoot = searchRoot;
        cache.repeater = repeater;
        cache.elements.clear();
        cache.complete = true;
        // Cache hidden controls too: visibility changes need no rediscovery.
        CollectTaskbarObstacles(searchRoot, repeater, false, cache);
    }
    result.ready = result.ready && cache.complete;
    for (const auto& item : cache.elements) {
        auto element = item.element;
        if (!item.obstacle || !VisibleInTaskbar(element, searchRoot) ||
            element.ActualWidth() <= 0 || element.ActualHeight() <= 0) {
            continue;
        }
        try {
            auto rect = element.TransformToVisual(root).TransformBounds(
                Rect{0, 0, static_cast<float>(element.ActualWidth()),
                     static_cast<float>(element.ActualHeight())});
            rect.X -= static_cast<float>(insets.Left);
            rect.Y -= static_cast<float>(insets.Top);
            if (!std::isfinite(rect.X) || !std::isfinite(rect.Width) ||
                !std::isfinite(rect.Y) || !std::isfinite(rect.Height)) {
                result.ready = false;
                continue;
            }
            if (rect.Y < result.height && rect.Y + rect.Height > 0) {
                double left = rect.X - (item.movable ? ownReservation : 0.0);
                result.occupied.push_back(
                    {left, left + rect.Width, item.movable});
            }
        } catch (...) {
            result.ready =
                false;  // Never guess that an unmeasurable button is free.
        }
    }
    return result;
}
std::vector<OccupiedInterval> g_lastBaselineObstacles;
double g_lastGeometryWidth = 0.0;
double g_lastGeometryHeight = 0.0;
double g_lastDockAvailableWidth = 0.0;
struct PlacementInputs {
    TaskbarGeometry geometry;
    int width, leftOffset, fontSize, reserveGap;
    bool reserveSpace, reservationRejected, dockReservationActive;
    bool showNetwork, networkBits;
    WidgetLayoutMode preferredLayout;
    bool showTemperatures, showCpuGraph, showGpuGraph;
    std::wstring fontFamily;
    std::optional<double> savedFraction;
    double baselineMargin;
    uint64_t capacityRevision;
    double dockAvailableWidth;
    bool operator==(const PlacementInputs&) const = default;
};
std::optional<PlacementInputs> g_lastPlacementInputs;
struct ReservationInputs {
    int width, leftOffset, fontSize, reserveGap;
    bool reserveSpace;
    bool showNetwork, networkBits;
    WidgetLayoutMode preferredLayout;
    bool showTemperatures, showCpuGraph, showGpuGraph;
    std::wstring fontFamily;
    std::optional<double> savedFraction;
    uint64_t capacityRevision;
    bool operator==(const ReservationInputs&) const = default;
};
std::optional<ReservationInputs> g_lastReservationInputs;

// A content-sized dock has no free gap until reserving space grows its frame.
// Only propose a bounded trial here; the next arranged XAML pass must prove it
// fits before the widget becomes visible. Never change the theme's own widths.
double AutoSizedDockAvailableWidthFor(Grid root,
                                      FrameworkElement repeater,
                                      bool themePlaced = false) {
    auto frame = VisualTreeHelper::GetParent(root).try_as<FrameworkElement>();
    auto xaml = root.XamlRoot();
    if (!frame || !xaml || !repeater || !std::isnan(root.Width()) ||
        !std::isnan(frame.Width()) ||
        (!themePlaced &&
         root.HorizontalAlignment() == HorizontalAlignment::Stretch &&
         frame.HorizontalAlignment() == HorizontalAlignment::Stretch)) {
        return 0;
    }
    auto rootMargin = root.Margin();
    auto frameMargin = frame.Margin();
    auto insets = TaskbarContentInsets(root);
    double available = xaml.Size().Width;
    if (auto parent = VisualTreeHelper::GetParent(frame).try_as<FrameworkElement>()) {
        auto parentInsets = TaskbarContentInsets(parent);
        available = std::min(available, parent.ActualWidth() - parentInsets.Left - parentInsets.Right);
    }
    auto frameInsets = TaskbarContentInsets(frame);
    double rootInsetsWidth = insets.Left + insets.Right;
    double frameToContent = frameInsets.Left + frameInsets.Right +
                            std::max(0.0, rootMargin.Left) +
                            std::max(0.0, rootMargin.Right) + rootInsetsWidth;
    // Each maximum constrains a different box. Convert all three to root
    // content coordinates before selecting the tightest available width.
    double limit = std::min(
        {available - std::max(0.0, frameMargin.Left) -
             std::max(0.0, frameMargin.Right) - frameToContent,
         root.MaxWidth() - rootInsetsWidth, frame.MaxWidth() - frameToContent});
    return std::isfinite(limit) ? std::max(0.0, limit) : 0;
}
double AutoSizedDockAvailableWidth() {
    return AutoSizedDockAvailableWidthFor(g_rootGrid, g_taskItemsRepeater);
}

bool ThemePlacesWidget(Grid root, Grid host) {
    return Grid::GetColumn(host) != 0 ||
           Grid::GetColumnSpan(host) <
               std::max(1, static_cast<int>(root.ColumnDefinitions().Size())) ||
           host.HorizontalAlignment() != HorizontalAlignment::Left ||
           host.VerticalAlignment() != VerticalAlignment::Center;
}

// A theme's Grid.Column/ColumnSpan is a real layout slot, not an offset in the
// taskbar-wide overlay coordinate system. Let that slot own the outer Grid;
// only size its inner Viewbox. In particular, Auto remains Auto in Styler.
void SetWidgetLayoutOwner(Grid host,
                          WidgetHostLayoutState& state,
                          bool themed) {
    if (state.themed == themed)
        return;
    state.themed = themed;
    auto scaler = host.Children().GetAt(0).as<Viewbox>();
    if (themed) {
        if (state.width && std::abs(host.Width() - *state.width) < .01)
            host.ClearValue(FrameworkElement::WidthProperty());
        if (state.height && std::abs(host.Height() - *state.height) < .01)
            host.ClearValue(FrameworkElement::HeightProperty());
        if (state.margin && host.Margin() == *state.margin)
            host.ClearValue(FrameworkElement::MarginProperty());
    } else {
        scaler.ClearValue(FrameworkElement::WidthProperty());
        scaler.ClearValue(FrameworkElement::HeightProperty());
    }
    state.width.reset();
    state.height.reset();
    state.margin.reset();
}

std::vector<double> MeasureThemedColumns(Grid root, Grid host) {
    auto columns = root.ColumnDefinitions();
    int count = static_cast<int>(columns.Size());
    std::vector<double> widths(count);
    if (!count)
        return widths;
    int first = std::min(Grid::GetColumn(host), count - 1);
    int end = first + std::min(Grid::GetColumnSpan(host), count - first);
    for (int i = 0; i < count; ++i) {
        auto column = columns.GetAt(i);
        auto length = column.Width();
        widths[i] = std::max(column.MinWidth(),
                             length.GridUnitType == GridUnitType::Pixel
                                 ? std::min(length.Value, column.MaxWidth())
                             : length.GridUnitType == GridUnitType::Auto
                                 ? column.ActualWidth()
                                 : 0);
    }
    // In Explorer, Styler can replace ColumnDefinitions while their public
    // ActualWidth values remain zero even after the children are arranged.
    // Account for real siblings too. Overlays in the same column contribute
    // only their maximum width; spanning children contribute only the deficit.
    struct Demand {
        int first, end;
        double width;
    };
    std::vector<Demand> demands;
    for (auto child : root.Children()) {
        auto element = child.try_as<FrameworkElement>();
        if (!element || element == host ||
            element.Visibility() == Visibility::Collapsed)
            continue;
        int childFirst = std::min(Grid::GetColumn(element), count - 1);
        int childEnd = childFirst + std::min(Grid::GetColumnSpan(element),
                                             count - childFirst);
        if (childFirst < end && childEnd > first)
            continue;
        auto margin = element.Margin();
        double required = element.ActualWidth() + std::max(0.0, margin.Left) +
                          std::max(0.0, margin.Right);
        if (std::isfinite(required) && required > 0)
            demands.push_back({childFirst, childEnd, required});
    }
    std::sort(demands.begin(), demands.end(), [](const auto& a, const auto& b) {
        return a.end - a.first < b.end - b.first;
    });
    for (const auto& demand : demands) {
        double accounted = 0;
        for (int i = demand.first; i < demand.end; ++i)
            accounted += widths[i];
        widths[demand.first] += std::max(0.0, demand.width - accounted);
    }
    return widths;
}

void AllocateThemedStarColumns(Grid root,
                               double available,
                               std::vector<double>& widths) {
    auto columns = root.ColumnDefinitions();
    double arranged = 0;
    for (auto column : columns)
        arranged += column.ActualWidth();
    // Use the native allocation when it accounts for the whole bounded Grid.
    // A growing Auto dock or replaced (zero-width) definitions need a fallback.
    if (available > 0 && std::abs(arranged - available) < .25) {
        for (uint32_t i = 0; i < columns.Size(); ++i)
            widths[i] = columns.GetAt(i).ActualWidth();
        return;
    }
    struct Star {
        size_t index;
        double weight, minimum, maximum;
    };
    std::vector<Star> stars;
    double maxWeight = 0, minimum = 0, maximum = 0;
    for (uint32_t i = 0; i < columns.Size(); ++i) {
        auto column = columns.GetAt(i);
        auto length = column.Width();
        if (length.GridUnitType != GridUnitType::Star) {
            available -= widths[i];
            continue;
        }
        double low = column.MinWidth(), high = std::max(low, column.MaxWidth());
        // A zero-weight Star only contributes its minimum.
        if (length.Value == 0)
            high = low;
        stars.push_back({i, length.Value, low, high});
        maxWeight = std::max(maxWeight, length.Value);
        minimum += low;
        maximum += high;
    }
    available = std::clamp(available, minimum, maximum);
    for (auto& star : stars)
        star.weight = maxWeight > 0 ? star.weight / maxWeight : 0;
    auto used = [&](double unit) {
        double sum = 0;
        for (auto const& star : stars)
            sum += std::clamp(unit * star.weight, star.minimum, star.maximum);
        return sum;
    };
    double low = 0, high = std::max(1.0, available);
    while (used(high) < available &&
           high < std::numeric_limits<double>::max() / 2)
        high *= 2;
    for (int pass = 0; pass < 56; ++pass) {
        double mid = low + (high - low) / 2;
        if (used(mid) < available)
            low = mid;
        else
            high = mid;
    }
    for (auto const& star : stars)
        widths[star.index] =
            std::clamp(high * star.weight, star.minimum, star.maximum);
}

WidgetPlacement ResolveThemedWidget(Grid root,
                                    FrameworkElement repeater,
                                    Grid host,
                                    const ModSettings& settings,
                                    const WidgetFontMetrics& font) {
    auto rootInsets = TaskbarContentInsets(root);
    double width = root.ActualWidth() - rootInsets.Left - rootInsets.Right;
    // A theme can put a stretched frame in an ancestor's Auto column. Its
    // current width then includes our content and cannot be the growth limit.
    if (double capacity = AutoSizedDockAvailableWidthFor(root, repeater, true);
        capacity > 0)
        width = capacity;
    width =
        std::min(width, root.MaxWidth() - rootInsets.Left - rootInsets.Right);
    auto columns = root.ColumnDefinitions();
    if (columns.Size()) {
        auto columnWidths = MeasureThemedColumns(root, host);
        int first = std::min(Grid::GetColumn(host),
                             static_cast<int>(columns.Size()) - 1);
        int end = std::min(first + Grid::GetColumnSpan(host),
                           static_cast<int>(columns.Size()));
        bool starSlot = false;
        for (int i = first; i < end; ++i)
            starSlot |=
                columns.GetAt(i).Width().GridUnitType == GridUnitType::Star;
        if (starSlot)
            AllocateThemedStarColumns(root, std::max(0.0, width), columnWidths);
        double fixedSlot = 0;
        bool flexibleSlot = false;
        for (int i = 0; i < static_cast<int>(columns.Size()); ++i) {
            auto column = columns.GetAt(i);
            auto length = column.Width();
            if (i >= first && i < end) {
                fixedSlot += columnWidths[i];
                flexibleSlot |= length.GridUnitType != GridUnitType::Pixel;
            } else {
                // Empty star space can be reused; actual sibling content
                // cannot.
                width -= columnWidths[i];
            }
        }
        if (!flexibleSlot || starSlot)
            width = std::min(width, fixedSlot);
    }
    auto margin = host.Margin();
    width -= std::max(0.0, margin.Left) + std::max(0.0, margin.Right);
    double height = root.ActualHeight() - rootInsets.Top - rootInsets.Bottom -
                    std::max(0.0, margin.Top) - std::max(0.0, margin.Bottom);
    if (std::isfinite(host.Width()))
        width = std::min(width, host.Width());
    if (std::isfinite(host.Height()))
        height = std::min(height, host.Height());
    width = std::min(width, host.MaxWidth());
    height = std::min(height, host.MaxHeight());
    auto insets = TaskbarContentInsets(host);
    width -= insets.Left + insets.Right;
    height -= insets.Top + insets.Bottom;
    // Clearance outside this content box belongs to the theme's margin and
    // padding. Keep the existing adaptive solver without adding it twice.
    TaskbarGeometry available{std::max(0.0, width) + 2 * kTaskbarClearance,
                              std::max(0.0, height),
                              {},
                              width > 0 && height > 0};
    return ResolveWidgetPlacement(settings, available, {}, font, false);
}

void SizeThemedWidget(Grid host, const WidgetPlacement& resolved) {
    auto scaler = host.Children().GetAt(0).as<Viewbox>();
    double width = resolved.placement.width;
    double height = resolved.layout.height * resolved.layout.scale;
    if (!(std::abs(scaler.Width() - width) < .01))
        scaler.Width(width);
    if (!(std::abs(scaler.Height() - height) < .01))
        scaler.Height(height);
    auto visibility = width > 0 ? Visibility::Visible : Visibility::Collapsed;
    if (host.Visibility() != visibility)
        host.Visibility(visibility);
}
std::optional<TaskbarPlacement> AutoSizedDockReservation(
    const ModSettings& settings, const TaskbarGeometry& geometry,
    PreferredPosition preferred, double limit) {
    if (!geometry.ready) return std::nullopt;
    auto expanded = geometry;
    expanded.width = limit;
    if (!std::isfinite(expanded.width) || expanded.width <= geometry.width + kPlacementTolerance) {
        return std::nullopt;
    }
    // Adaptive layouts can exceed the configured full-layout preference.
    // Try measured layouts against the real limit, considering only slots
    // created by reservation: a synthetic free slot alone cannot grow a dock.
    auto candidate = ResolveWidgetPlacement(settings, expanded, preferred,
                                            MeasureWidgetFont(settings), true, true).placement;
    return candidate.width > 0 && candidate.reserved > 0
               ? std::optional{candidate} : std::nullopt;
}

void ApplyTaskbarPlacement(const ModSettings& settings) {
    if (!g_widgetHost || !g_rootGrid || g_applyingTaskbarPlacement) {
        return;
    }
    if (g_reservationAwaitingLayout &&
        g_layoutRevision <= g_reservationRevision) {
        return;
    }
    g_reservationAwaitingLayout = false;
    g_applyingTaskbarPlacement = true;
    struct Guard {
        ~Guard() { g_applyingTaskbarPlacement = false; }
    } guard;
    UpdateWidgetCompositionBorder(g_widgetHost);
    bool themed = ThemePlacesWidget(g_rootGrid, g_widgetHost);
    bool ownerChanged = themed != g_hostLayoutState.themed;
    SetWidgetLayoutOwner(g_widgetHost, g_hostLayoutState, themed);
    if (ownerChanged && !themed) {
        // The themed Auto-sized host may itself have grown the dock. Remove
        // that contribution and measure a fresh baseline before reserving;
        // its old column offset is not space created by our button margin.
        g_widgetHost.Visibility(Visibility::Collapsed);
        g_reservationRejected = false;
        g_lastPlacementInputs.reset();
        g_lastReservationInputs.reset();
        g_reservationAwaitingLayout = true;
        g_reservationRevision = g_layoutRevision;
        return;
    }
    Thickness margin{};
    bool ownMargin = false;
    if (g_taskItemsRepeater) {
        margin = g_taskItemsRepeater.Margin();
        ownMargin =
            g_lastAppliedRepeaterMarginLeft &&
            std::abs(margin.Left - *g_lastAppliedRepeaterMarginLeft) < 0.01;
        if (ownMargin) {
            margin.Left -= g_reservedMargin;
        } else if (g_reservedMargin != 0) {
            g_reservedMargin = 0;
        }
    }
    if (themed) {
        if (ownMargin && g_reservedMargin != 0)
            g_taskItemsRepeater.Margin(margin);
        g_reservedMargin = 0;
        g_lastAppliedRepeaterMarginLeft.reset();
        g_dockReservationTrial.reset();
        g_dockReservationActive = false;
        g_reservationRejected = false;
        g_lastPlacementInputs.reset();
        auto resolved =
            ResolveThemedWidget(g_rootGrid, g_taskItemsRepeater, g_widgetHost,
                                settings, MeasureWidgetFont(settings));
        ApplyWidgetGeometry(settings, resolved.layout);
        SizeThemedWidget(g_widgetHost, resolved);
        return;
    }
    auto geometry = MeasureTaskbarGeometry(g_rootGrid, g_taskItemsRepeater,
                                           ownMargin ? g_reservedMargin : 0.0,
                                           CurrentGeometryCache());
    double dockAvailableWidth = AutoSizedDockAvailableWidth();
    if (!ownMargin || g_reservedMargin <= 0 || dockAvailableWidth <= 0) {
        g_dockReservationActive = false;
    }
    auto savedFraction = SavedTaskbarFraction(g_taskbarWindow.load());
    ReservationInputs reservationInputs{
        settings.width,          settings.leftOffset,   settings.fontSize,
        settings.reserveGap,     settings.reserveSpace, settings.showNetwork,
        settings.networkBits,    settings.preferredLayout,
        settings.temperatureSource != TemperatureSource::Disabled,
        settings.showCpuGraph, settings.showGpuGraph,
        settings.fontFamily,   savedFraction,
        g_capacityBudgetRevision};
    bool reservationInputsChanged = !g_lastReservationInputs ||
                                    *g_lastReservationInputs != reservationInputs;
    g_lastReservationInputs = std::move(reservationInputs);
    bool changed = geometry.occupied.size() != g_lastBaselineObstacles.size() ||
                   std::abs(geometry.width - g_lastGeometryWidth) > 0.5 ||
                   std::abs(geometry.height - g_lastGeometryHeight) > 0.5 ||
                   std::abs(dockAvailableWidth - g_lastDockAvailableWidth) > 0.5;
    if (!changed) {
        for (size_t i = 0; i < geometry.occupied.size(); ++i) {
            const auto& a = geometry.occupied[i];
            const auto& b = g_lastBaselineObstacles[i];
            if (a.movable != b.movable || std::abs(a.left - b.left) > 0.5 ||
                std::abs(a.right - b.right) > 0.5) {
                changed = true;
                break;
            }
        }
    }
    if (reservationInputsChanged) {
        g_reservationRejected = false;
        g_rejectionNeedsBaseline = false;
    } else if (g_rejectionNeedsBaseline) {
        g_rejectionNeedsBaseline = false;
    } else if (changed) {
        g_reservationRejected = false;
    }
    g_lastBaselineObstacles = geometry.occupied;
    g_lastGeometryWidth = geometry.width;
    g_lastGeometryHeight = geometry.height;
    g_lastDockAvailableWidth = dockAvailableWidth;
    if (g_dockReservationTrial) {
        auto trial = *g_dockReservationTrial;
        g_dockReservationTrial.reset();
        auto arranged = MeasureTaskbarGeometry(g_rootGrid, g_taskItemsRepeater,
                                               0, CurrentGeometryCache());
        if (reservationInputsChanged || !settings.reserveSpace || !ownMargin || !arranged.ready ||
            !PlacementFits(arranged, {trial.left, trial.width, 0}) ||
            !ReservedControlsFit(arranged)) {
            bool restoreMargin = ownMargin && g_reservedMargin != 0;
            g_reservationRejected = !reservationInputsChanged;
            g_rejectionNeedsBaseline = restoreMargin;
            if (restoreMargin) {
                g_taskItemsRepeater.Margin(margin);
            }
            g_reservedMargin = 0;
            g_dockReservationActive = false;
            g_lastAppliedRepeaterMarginLeft.reset();
            g_lastPlacementInputs.reset();
            // An external override already removed our margin. Writing that
            // same value does not schedule layout, so waiting would deadlock
            // future settings-only retries behind an event that never arrives.
            g_reservationAwaitingLayout = restoreMargin;
            g_reservationRevision = g_layoutRevision;
            return;
        }
        // The theme can stop being a dock while a trial awaits arrangement.
        g_dockReservationActive = dockAvailableWidth > 0;
    }
    // Validate the arranged result against its unshifted measurement. A styler
    // or layout manager need not move every button by the requested margin.
    if (ownMargin && g_reservedMargin > 0 &&
        g_widgetHost.Visibility() == Visibility::Visible) {
        auto arranged = MeasureTaskbarGeometry(g_rootGrid, g_taskItemsRepeater,
                                               0, CurrentGeometryCache());
        if (!PlacementFits(arranged, {g_widgetHost.Margin().Left,
                                      g_widgetHost.Width(), 0}) ||
            !ReservedControlsFit(arranged)) {
            g_reservationRejected = true;
            g_rejectionNeedsBaseline = true;
            // Wait for the restored base layout. Subtracting a requested margin
            // cannot reconstruct it when a centered/styled group moved less.
            g_taskItemsRepeater.Margin(margin);
            g_reservedMargin = 0;
            g_dockReservationActive = false;
            g_lastAppliedRepeaterMarginLeft.reset();
            g_widgetHost.Visibility(Visibility::Collapsed);
            g_reservationAwaitingLayout = true;
            g_reservationRevision = g_layoutRevision;
            return;
        }
    }
    PlacementInputs inputs{geometry,
                           settings.width,
                           settings.leftOffset,
                           settings.fontSize,
                           settings.reserveGap,
                           settings.reserveSpace,
                           g_reservationRejected,
                           g_dockReservationActive,
                           settings.showNetwork,
                           settings.networkBits,
                           settings.preferredLayout,
                           settings.temperatureSource != TemperatureSource::Disabled,
                           settings.showCpuGraph,
                           settings.showGpuGraph,
                           settings.fontFamily,
                           savedFraction,
                           margin.Left,
                           g_capacityBudgetRevision,
                           dockAvailableWidth};
    // Metric/clock text layout passes still validate the map, but do not rerun
    // the placement solver or touch XAML geometry when its inputs are
    // unchanged.
    if (g_lastPlacementInputs && *g_lastPlacementInputs == inputs &&
        g_widgetLayout) {
        return;
    }
    PreferredPosition preferred{static_cast<double>(settings.leftOffset),
                                g_previousPlacementLeft.load(), savedFraction};
    auto resolved = ResolveWidgetPlacement(settings, geometry, preferred,
                                           MeasureWidgetFont(settings),
                                           !g_reservationRejected,
                                           g_dockReservationActive);
    if (resolved.placement.width == 0 && settings.reserveSpace &&
        !g_reservationRejected && g_reservedMargin == 0) {
        if (auto trial = AutoSizedDockReservation(settings, geometry, preferred, dockAvailableWidth)) {
            g_widgetHost.Visibility(Visibility::Collapsed);
            margin.Left += trial->reserved;
            g_taskItemsRepeater.Margin(margin);
            g_reservedMargin = trial->reserved;
            g_lastAppliedRepeaterMarginLeft = margin.Left;
            g_dockReservationTrial = trial;
            g_reservationAwaitingLayout = true;
            g_reservationRevision = g_layoutRevision;
            g_lastPlacementInputs.reset();
            return;
        }
    }
    auto placement = resolved.placement;
    ApplyWidgetGeometry(settings, resolved.layout);
    auto visibility =
        placement.width > 0 ? Visibility::Visible : Visibility::Collapsed;
    if (g_widgetHost.Visibility() != visibility) {
        g_widgetHost.Visibility(visibility);
    }
    if (!std::isfinite(g_widgetHost.Width()) ||
        std::abs(g_widgetHost.Width() - placement.width) > 0.01) {
        g_widgetHost.Width(placement.width);
    }
    // Styler may restore the exact numeric value captured before its theme.
    // Ownership still matters even when no dependency-property write is needed.
    g_hostLayoutState.width = g_widgetHost.Width();
    double height = std::isfinite(geometry.height) && geometry.height > 0
                        ? std::min(resolved.layout.height, geometry.height)
                        : resolved.layout.height;
    if (!std::isfinite(g_widgetHost.Height()) ||
        std::abs(g_widgetHost.Height() - height) > 0.01) {
        g_widgetHost.Height(height);
    }
    g_hostLayoutState.height = g_widgetHost.Height();
    if (std::abs(g_widgetHost.Margin().Left - placement.left) > 0.01) {
        g_widgetHost.Margin(Thickness{placement.left, 0, 0, 0});
    }
    if (g_widgetHost.Margin() == Thickness{placement.left, 0, 0, 0})
        g_hostLayoutState.margin = g_widgetHost.Margin();
    g_previousPlacementLeft = placement.left;
    if (g_taskItemsRepeater) {
        double base = margin.Left;
        margin.Left += placement.reserved;
        if (std::abs(g_taskItemsRepeater.Margin().Left - margin.Left) > 0.01) {
            g_reservationAwaitingLayout = true;
            g_reservationRevision = g_layoutRevision;
            g_taskItemsRepeater.Margin(margin);
        }
        g_reservedMargin = g_taskItemsRepeater.Margin().Left - base;
        // A theme can become a dock while the visible widget still supplies
        // enough width for the normal solver to reserve without a cold trial.
        g_dockReservationActive = g_reservedMargin > 0 && dockAvailableWidth > 0;
        g_lastAppliedRepeaterMarginLeft =
            g_reservedMargin != 0
                ? std::optional<double>{g_taskItemsRepeater.Margin().Left}
                : std::nullopt;
    }
    // Commit the snapshot only after XAML application succeeds. A failed
    // update must be retried even if its input geometry stays unchanged.
    g_lastPlacementInputs = std::move(inputs);
}
void RefreshTaskbarPlacement() {
    if (g_unloading) {
        return;
    }
    try {
        ApplyTaskbarPlacement(*CurrentSettings());
    } catch (...) {
        Wh_Log(L"Taskbar geometry update failed: %08X",
               static_cast<unsigned>(winrt::to_hresult()));
    }
}

void UpdateTimerInterval();

void ApplyWidgetSettings() {
    if (!g_widget) {
        return;
    }
    auto settingsSnapshot = CurrentSettings();
    const ModSettings& settings = *settingsSnapshot;
    EnsurePlacementControl(settings);
    RefreshThemeBrushes(settings);
    if (g_historyInterval != settings.updateInterval ||
        g_historyWindow != settings.historySeconds) {
        g_cpuHistory.clear();
        g_gpuHistory.clear();
        g_historyInterval = settings.updateInterval;
        g_historyWindow = settings.historySeconds;
    }
    g_widget.Margin(Thickness{});
    g_widget.HorizontalAlignment(HorizontalAlignment::Left);
    g_widget.VerticalAlignment(VerticalAlignment::Center);
    g_widget.IsHitTestVisible(false);

    StyleWidgetElements(PrimaryElements(), settings,
                        {g_graphBrush, g_warningBrush, g_criticalBrush},
                        g_textBrush,
                        settings.adaptiveColors && g_cachedHighContrast,
                        g_widgetLayout && g_widgetLayout->mode ==
                                              WidgetLayoutMode::CompactOneRow);

    SyncPanel(g_widgetPanel, nullptr, g_widgetHost, settings);

    ++g_widgetVisualRevision;
    ApplyTaskbarPlacement(settings);
    auto now = SampleTime::clock::now();
    UpdatePrimarySparklines(settings, now);

    UpdateTimerInterval();
}

bool MetricsSnapshotIsFresh(const MetricsSnapshot& snapshot,
                             const ModSettings& settings,
                             SampleTime now) {
    return snapshot.capturedAt != SampleTime{} && now >= snapshot.capturedAt &&
           now - snapshot.capturedAt <=
               std::chrono::seconds(std::max(5, settings.updateInterval * 3));
}

struct WidgetPresentation {
    MetricsSnapshot metrics;
    std::array<AlertLevel, 4> alerts;
    std::array<std::deque<HistorySample>, 2> histories;
    WidgetFontMetrics font;
};
std::mutex g_presentationMutex;
std::shared_ptr<const WidgetPresentation> g_presentation;

void RenderWidgetValues(const WidgetElements& view,
                        const MetricsSnapshot& snapshot,
                        const ModSettings& settings,
                        const std::array<AlertLevel, 4>& alerts,
                        const std::array<SolidColorBrush, 3>& palette,
                        SolidColorBrush normalText) {
    auto foreground = [&](TextBlock text, AlertLevel level) {
        auto brush = level == AlertLevel::Normal
                         ? normalText
                         : palette[level == AlertLevel::Warning ? 1 : 2];
        if (brush) {
            if (text.Foreground() != brush)
                text.Foreground(brush);
        } else
            text.ClearValue(TextBlock::ForegroundProperty());
    };
    SetTextIfChanged(view.texts[1], snapshot.cpuAvailable
                                        ? FormatPercent(snapshot.cpu)
                                        : L"--%");
    if (view.texts[2]) {
        SetTextIfChanged(view.texts[2], FormatTemperature(snapshot.cpuTemp));
        foreground(view.texts[2], alerts[0]);
    }
    SetTextIfChanged(view.texts[7], snapshot.gpuAvailable
                                        ? FormatPercent(snapshot.gpu)
                                        : L"--%");
    if (view.texts[8]) {
        SetTextIfChanged(view.texts[8], FormatTemperature(snapshot.gpuTemp));
        foreground(view.texts[8], alerts[1]);
    }
    if (view.texts[4]) {
        SetTextIfChanged(view.texts[4], snapshot.ramAvailable
                                            ? FormatPercent(snapshot.ram)
                                            : L"--%");
        foreground(view.texts[4], alerts[2]);
    }
    SetTextIfChanged(view.texts[5],
                     FormatCapacity(snapshot.ramUsedGb, snapshot.ramTotalGb,
                                    snapshot.ramAvailable, false,
                                    settings.memoryDecimals));
    if (view.texts[10]) {
        SetTextIfChanged(view.texts[10], snapshot.vramAvailable
                                             ? FormatPercent(snapshot.vram)
                                             : L"--%");
        foreground(view.texts[10], alerts[3]);
    }
    SetTextIfChanged(view.texts[11],
                     FormatCapacity(snapshot.vramUsedGb, snapshot.vramTotalGb,
                                    snapshot.vramAvailable, true,
                                    settings.memoryDecimals));
    SetTextIfChanged(view.texts[13], FormatNetworkRate(snapshot.netDownBytes,
                                                       snapshot.netAvailable,
                                                       settings.networkBits));
    SetTextIfChanged(view.texts[15], FormatNetworkRate(snapshot.netUpBytes,
                                                       snapshot.netAvailable,
                                                       settings.networkBits));

    for (size_t i = 0; i < 2; ++i) {
        bool available =
            i == 0 ? snapshot.ramAvailable : snapshot.vramAvailable;
        double percent = i == 0 ? snapshot.ram : snapshot.vram;
        auto fill = view.bars[2 * i + 1];
        fill.Width(available ? view.bars[2 * i].Width() *
                                   std::clamp(percent, 0.0, 100.0) / 100.0
                             : 0);
        auto level = alerts[i + 2];
        fill.Fill(palette[level == AlertLevel::Normal    ? 0
                          : level == AlertLevel::Warning ? 1
                                                         : 2]);
    }
}

void RequestWidgetCopySync();

void UpdateWidgetText(bool force = false) {
    if (!g_widget || g_unloading) {
        return;
    }
    MetricsSnapshot snapshot;
    uint64_t metricsSequence = 0;
    std::vector<MetricsSnapshot> newSnapshots;
    if (!GetMetricsSince(g_lastRenderedMetricsSequence, snapshot,
                         metricsSequence, newSnapshots)) {
        return;
    }
    bool hasNewSample = !newSnapshots.empty();
    auto settingsSnapshot = CurrentSettings();
    const ModSettings& settings = *settingsSnapshot;
    auto now = SampleTime::clock::now();
    bool fresh = MetricsSnapshotIsFresh(snapshot, settings, now);
    bool capacityChanged =
        fresh && UpdateCapacityBudgets(snapshot, settings.memoryDecimals);
    if (!force && !hasNewSample && fresh) {
        return;
    }
    if (!fresh) snapshot = {};

    g_cpuTemperatureAlert = snapshot.cpuTemp
                                ? EvaluateAlert(*snapshot.cpuTemp,
                                                settings.cpuWarningTemp,
                                                settings.cpuCriticalTemp,
                                                g_cpuTemperatureAlert, 3.0)
                                : AlertLevel::Normal;
    g_gpuTemperatureAlert = snapshot.gpuTemp
                                ? EvaluateAlert(*snapshot.gpuTemp,
                                                settings.gpuWarningTemp,
                                                settings.gpuCriticalTemp,
                                                g_gpuTemperatureAlert, 3.0)
                                : AlertLevel::Normal;
    g_ramAlert = snapshot.ramAvailable
                     ? EvaluateAlert(snapshot.ram,
                                     settings.memoryWarningPercent,
                                     settings.memoryCriticalPercent, g_ramAlert,
                                     3.0)
                     : AlertLevel::Normal;
    g_vramAlert =
        snapshot.vramAvailable
            ? EvaluateAlert(snapshot.vram, settings.memoryWarningPercent,
                            settings.memoryCriticalPercent, g_vramAlert, 3.0)
            : AlertLevel::Normal;

    RenderWidgetValues(
        PrimaryElements(), snapshot, settings,
        {g_cpuTemperatureAlert, g_gpuTemperatureAlert, g_ramAlert, g_vramAlert},
        {g_graphBrush, g_warningBrush, g_criticalBrush}, g_textBrush);

    if (hasNewSample) {
        for (const MetricsSnapshot& newSnapshot : newSnapshots) {
            ApplyHistorySample(g_cpuHistory, newSnapshot.cpuAvailable,
                               newSnapshot.cpu, newSnapshot.capturedAt,
                               settings.historySeconds);
            ApplyHistorySample(g_gpuHistory, newSnapshot.gpuAvailable,
                               newSnapshot.gpu, newSnapshot.capturedAt,
                               settings.historySeconds);
        }
        g_lastRenderedMetricsSequence = metricsSequence;
        UpdateTimerInterval();
    }
    if (!fresh) {
        PruneHistory(g_cpuHistory, now, settings.historySeconds);
        PruneHistory(g_gpuHistory, now, settings.historySeconds);
    }
    if (hasNewSample || !fresh) {
        UpdatePrimarySparklines(settings, now);
    }
    if (capacityChanged)
        ApplyTaskbarPlacement(settings);
    if (settings.allMonitors) {
        auto presentation = std::make_shared<WidgetPresentation>(
            WidgetPresentation{snapshot,
                               {g_cpuTemperatureAlert, g_gpuTemperatureAlert,
                                g_ramAlert, g_vramAlert},
                               {g_cpuHistory, g_gpuHistory},
                               MeasureWidgetFont(settings)});
        bool firstPresentation;
        {
            std::lock_guard lock(g_presentationMutex);
            firstPresentation = !g_presentation;
            g_presentation = std::move(presentation);
        }
        if (firstPresentation) {
            RequestWidgetCopySync();
        }
    }

    ++g_widgetVisualRevision;
}

void EnsureConfiguredTaskbarPlacement();
void ResetPlacementRetryState();
HWND FindPrimaryTaskbarWindow();
bool IsCurrentProcessTaskbarWindow(HWND window, bool* secondary);
void StartPlacementRetryWorker();
void LeaveDestroyedTaskbar();

bool SyncWidgetCopies();
void RefreshWidgetCopies();
std::atomic<uint64_t> g_copySyncRevision{1};
void RequestWidgetCopySync() {
    if (!g_unloading) {
        ++g_copySyncRevision;
        PostTaskbarRefresh();
    }
}
bool RemoveWidgetCopy(HWND window);
bool RemoveWidgetCopyFromRoot(Grid root);
bool RemoveAllWidgetCopies();

void RefreshTaskbarUi(bool refreshSystemState = true) {
    if (g_unloading || g_refreshInProgress) {
        return;
    }
    // Placement can synchronously dispatch to a taskbar window. Don't reenter
    // a move or consume the same snapshot from a nested window message.
    g_refreshInProgress = true;
    try {
        bool force = refreshSystemState && g_widget && SystemColorsChanged();
        if (force) {
            RefreshThemeBrushes(*CurrentSettings());
        }
        if (refreshSystemState || g_placementApplyPending) {
            EnsureConfiguredTaskbarPlacement();
        }
        UpdateWidgetText(force);
    } catch (...) {
        Wh_Log(L"Taskbar update failed: %08X",
               static_cast<unsigned>(winrt::to_hresult()));
    }
    try {
        RefreshWidgetCopies();
    } catch (...) {
        Wh_Log(L"Synchronizing taskbar instances failed: %08X",
               static_cast<unsigned>(winrt::to_hresult()));
    }
    g_refreshInProgress = false;
}

// The end of a thread takes its windows without a message. Any other end of
// the taskbar window reaches TaskbarNotificationsProc.
bool TaskbarThreadEnded() {
    HWND window = g_notificationWindow.load();
    return window && !IsWindow(window);
}
// Windows closes XAML from a message of its own, before or after it destroys
// the taskbar window. From then on a call on an element can read freed memory,
// which no catch stops. Only its dispatcher may still be asked for, and that is
// null by then. So whatever a message can start has to check this first.
bool XamlIsGone(const Grid& element) {
    try {
        return element && !element.Dispatcher();
    } catch (...) {
        return true;
    }
}
bool WidgetXamlIsGone() {
    return TaskbarThreadEnded() || XamlIsGone(g_widgetHost);
}

LRESULT CALLBACK TaskbarNotificationsProc(HWND window, UINT message,
                                         WPARAM wParam, LPARAM lParam,
                                         UINT_PTR subclassId, DWORD_PTR) {
    if (message == WM_NCDESTROY) {
        RemoveWindowSubclass(window, TaskbarNotificationsProc, subclassId);
        HWND expected = window;
        g_notificationWindow.compare_exchange_strong(expected, nullptr);
        LeaveDestroyedTaskbar();
        RequestWidgetCopySync();
    } else if (!g_unloading && !WidgetXamlIsGone()) {
        if (message == g_taskbarRefreshMessage.load()) {
            RefreshTaskbarUi(wParam != 0);
            return 0;
        }
        if (message == WM_DISPLAYCHANGE ||
            (message == WM_SETTINGCHANGE && wParam == SPI_SETWORKAREA)) {
            CancelMoveEditor();
            CloseOpenPanel();
            InvalidateMonitorKeys();
            RequestWidgetCopySync();
            g_placementApplyPending = true;
            ResetPlacementRetryState();
            PostTaskbarRefresh(true);
        } else if (message == WM_THEMECHANGED || message == WM_SYSCOLORCHANGE ||
                   message == WM_SETTINGCHANGE) {
            PostTaskbarRefresh(true);
        }
    }
    return DefSubclassProc(window, message, wParam, lParam);
}

bool RemoveTaskbarNotifications() {
    HWND window = g_notificationWindow.load();
    if (!window) {
        return true;
    }
    if (GetWindowThreadProcessId(window, nullptr) != GetCurrentThreadId() ||
        !RemoveWindowSubclass(window, TaskbarNotificationsProc, 1)) {
        Wh_Log(L"Removing taskbar notification handler failed");
        return false;
    }
    g_notificationWindow = nullptr;
    return true;
}

void EnsureTaskbarNotifications() {
    if (g_notificationWindow || g_unloading) {
        return;
    }
    HWND window = FindPrimaryTaskbarWindow();
    if (!window ||
        GetWindowThreadProcessId(window, nullptr) != GetCurrentThreadId()) {
        window = nullptr;
        EnumThreadWindows(
            GetCurrentThreadId(),
            [](HWND candidate, LPARAM context) -> BOOL {
                if (IsCurrentProcessTaskbarWindow(candidate, nullptr)) {
                    *reinterpret_cast<HWND*>(context) = candidate;
                    return FALSE;
                }
                return TRUE;
            },
            reinterpret_cast<LPARAM>(&window));
    }
    if (!window) {
        return;
    }
    if (!g_taskbarRefreshMessage) {
        g_taskbarRefreshMessage = RegisterWindowMessageW(
            L"Windhawk_TaskbarSystemInfo_Refresh_" WH_MOD_ID);
    }
    if (g_taskbarRefreshMessage &&
        SetWindowSubclass(window, TaskbarNotificationsProc, 1, 0)) {
        g_notificationWindow = window;
        g_taskbarUiResourcesRegistered = true;
    }
}

std::chrono::milliseconds UiTimerInterval(bool hasWidget, bool hasSample,
                                          int updateInterval) {
    if (!hasWidget) {
        return std::chrono::milliseconds(1000);
    }
    return hasSample ? std::chrono::milliseconds(updateInterval * 1000)
                     : std::chrono::milliseconds(250);
}

void UpdateTimerInterval() {
    if (!g_timer) {
        return;
    }
    auto interval = UiTimerInterval(static_cast<bool>(g_widget),
                                    g_lastRenderedMetricsSequence != 0,
                                    CurrentSettings()->updateInterval);
    if (g_timer.Interval() != interval) {
        g_timer.Interval(interval);
    }
}

void EnsureTimer() {
    EnsureTaskbarNotifications();
    if (g_timer) {
        UpdateTimerInterval();
        return;
    }
    // All delegates and the subclass must be revoked on this same UI thread.
    if (!g_taskbarThreadId.load()) {
        g_taskbarThreadId = GetCurrentThreadId();
    }
    g_timer = DispatcherTimer();
    g_taskbarUiResourcesRegistered = true;
    UpdateTimerInterval();
    g_timerToken = g_timer.Tick([](IInspectable const&, IInspectable const&) {
        // Watchdog for failed posts/temporarily absent taskbar windows. New
        // samples and theme/display changes normally render via notifications.
        EnsureTaskbarNotifications();
        RefreshTaskbarUi();
    });
    g_timer.Start();
}

bool StopTimer() {
    if (g_timer) {
        try {
            g_timer.Stop();
        } catch (...) {
            Wh_Log(L"Stopping taskbar timer failed: %08X",
                   static_cast<unsigned>(winrt::to_hresult()));
            return false;
        }
        try {
            g_timer.Tick(g_timerToken);
        } catch (...) {
            Wh_Log(L"Removing taskbar timer handler failed: %08X",
                   static_cast<unsigned>(winrt::to_hresult()));
            return false;
        }
        g_timer = nullptr;
        g_timerToken = {};
    }
    return true;
}

ColumnDefinition PixelColumn(double width) {
    ColumnDefinition column;
    column.Width(GridLength{width, GridUnitType::Pixel});
    return column;
}

RowDefinition PixelRow(double height) {
    RowDefinition row;
    row.Height(GridLength{height, GridUnitType::Pixel});
    return row;
}

TextBlock CreateCellText(PCWSTR name, TextAlignment alignment) {
    TextBlock text;
    text.Name(name);
    text.HorizontalAlignment(HorizontalAlignment::Stretch);
    text.VerticalAlignment(VerticalAlignment::Center);
    text.TextAlignment(alignment);
    text.TextWrapping(TextWrapping::NoWrap);
    text.TextTrimming(TextTrimming::CharacterEllipsis);
    text.IsHitTestVisible(false);
    return text;
}

Grid CreateComputeRow(PCWSTR label,
                      PCWSTR prefix,
                      TextBlock& labelText,
                      TextBlock& usageText,
                      TextBlock& temperatureText,
                      XamlPath& graph) {
    Grid row;
    row.Height(kRowHeight);
    row.IsHitTestVisible(false);

    row.ColumnDefinitions().Append(PixelColumn(kMetricLabelWidth));
    row.ColumnDefinitions().Append(PixelColumn(kMetricUsageWidth));
    row.ColumnDefinitions().Append(PixelColumn(kMetricTempWidth));
    ColumnDefinition graphColumn;
    graphColumn.Width(GridLength{1, GridUnitType::Star});
    row.ColumnDefinitions().Append(graphColumn);

    std::wstring labelName = std::wstring(prefix) + L"Label";
    labelText = CreateCellText(labelName.c_str(), TextAlignment::Left);
    labelText.Text(label);

    std::wstring usageName = std::wstring(prefix) + L"Usage";
    usageText = CreateCellText(usageName.c_str(), TextAlignment::Right);
    usageText.Text(L"--%");

    std::wstring temperatureName = std::wstring(prefix) + L"Temperature";
    temperatureText =
        CreateCellText(temperatureName.c_str(), TextAlignment::Right);
    temperatureText.Text(L"--°C");

    graph = XamlPath();
    graph.Name((std::wstring(prefix) + L"History").c_str());
    graph.HorizontalAlignment(HorizontalAlignment::Left);
    graph.VerticalAlignment(VerticalAlignment::Center);
    graph.Margin(Thickness{kGraphLeftGap, 0, 0, 0});
    graph.Stretch(Stretch::None);
    graph.IsHitTestVisible(false);

    Grid::SetColumn(labelText, 0);
    Grid::SetColumn(usageText, 1);
    Grid::SetColumn(temperatureText, 2);
    Grid::SetColumn(graph, 3);
    row.Children().Append(labelText);
    row.Children().Append(usageText);
    row.Children().Append(temperatureText);
    row.Children().Append(graph);
    return row;
}

Grid CreateMemoryRow(PCWSTR label,
                     PCWSTR prefix,
                     TextBlock& labelText,
                     TextBlock& percentText,
                     TextBlock& capacityText,
                     XamlRectangle& track,
                     XamlRectangle& fill) {
    Grid row;
    row.Height(kRowHeight);
    row.IsHitTestVisible(false);

    row.ColumnDefinitions().Append(PixelColumn(kMemoryLabelWidth));
    row.ColumnDefinitions().Append(PixelColumn(kMemoryPercentWidth));
    ColumnDefinition capacityColumn;
    capacityColumn.Width(GridLength{1, GridUnitType::Star});
    row.ColumnDefinitions().Append(capacityColumn);

    track = XamlRectangle();
    track.Name((std::wstring(prefix) + L"Track").c_str());
    track.Height(1.25);
    track.HorizontalAlignment(HorizontalAlignment::Left);
    track.VerticalAlignment(VerticalAlignment::Bottom);
    track.RadiusX(0.625);
    track.RadiusY(0.625);
    track.IsHitTestVisible(false);

    fill = XamlRectangle();
    fill.Name((std::wstring(prefix) + L"Fill").c_str());
    fill.Height(1.25);
    fill.HorizontalAlignment(HorizontalAlignment::Left);
    fill.VerticalAlignment(VerticalAlignment::Bottom);
    fill.RadiusX(0.625);
    fill.RadiusY(0.625);
    fill.IsHitTestVisible(false);

    std::wstring labelName = std::wstring(prefix) + L"Label";
    labelText = CreateCellText(labelName.c_str(), TextAlignment::Left);
    labelText.Text(label);

    std::wstring percentName = std::wstring(prefix) + L"Percent";
    percentText = CreateCellText(percentName.c_str(), TextAlignment::Right);
    percentText.Text(L"--%");

    std::wstring capacityName = std::wstring(prefix) + L"Capacity";
    capacityText = CreateCellText(capacityName.c_str(), TextAlignment::Right);
    capacityText.Text(L"--/--G");

    Grid::SetColumnSpan(track, 3);
    Grid::SetColumnSpan(fill, 3);
    Grid::SetColumn(labelText, 0);
    Grid::SetColumn(percentText, 1);
    Grid::SetColumn(capacityText, 2);
    row.Children().Append(track);
    row.Children().Append(fill);
    row.Children().Append(labelText);
    row.Children().Append(percentText);
    row.Children().Append(capacityText);
    return row;
}

Grid CreateNetworkRow(PCWSTR label,
                      PCWSTR prefix,
                      TextBlock& labelText,
                      TextBlock& valueText) {
    Grid row;
    row.Height(kRowHeight);
    row.IsHitTestVisible(false);
    row.ColumnDefinitions().Append(PixelColumn(12));
    row.ColumnDefinitions().Append(PixelColumn(52));

    labelText = CreateCellText((std::wstring(prefix) + L"Label").c_str(),
                               TextAlignment::Left);
    labelText.Text(label);
    valueText = CreateCellText((std::wstring(prefix) + L"Rate").c_str(),
                               TextAlignment::Right);
    valueText.Text(L"--");

    Grid::SetColumn(labelText, 0);
    Grid::SetColumn(valueText, 1);
    row.Children().Append(labelText);
    row.Children().Append(valueText);
    return row;
}

// The XAML objects of the main widget, without its timer and panel.
template <typename Action>
void ForEachWidgetObject(Action action) {
    action(g_widget);
    action(g_widgetHost);
    action(g_rootGrid);
    action(g_taskItemsRepeater);
    for (auto& row : g_metricRows) action(row);
    for (auto& row : g_netRows) action(row);
    for (auto* text :
         {&g_cpuLabel, &g_cpuUsageText, &g_cpuTempText, &g_gpuLabel,
          &g_gpuUsageText, &g_gpuTempText, &g_ramLabel, &g_ramPercentText,
          &g_ramCapacityText, &g_vramLabel, &g_vramPercentText,
          &g_vramCapacityText, &g_netDownLabel, &g_netDownText, &g_netUpLabel,
          &g_netUpText})
        action(*text);
    for (auto* graph : {&g_cpuGraph, &g_gpuGraph}) action(*graph);
    for (auto* bar : {&g_ramTrack, &g_ramFill, &g_vramTrack, &g_vramFill})
        action(*bar);
    for (auto* brush :
         {&g_textBrush, &g_graphBrush, &g_warningBrush, &g_criticalBrush})
        action(*brush);
}

// The thread of the taskbar has ended. Only that thread could release its
// objects: the last release runs the destructor of an element. So they stay in
// memory, and the mod forgets them.
void AbandonWidgetObjects() {
    AbandonPanel(g_widgetPanel);
    if (g_geometryCache)
        (void)new TaskbarGeometryCache(std::move(*g_geometryCache));
    ForEachWidgetObject([](auto& object) { winrt::detach_abi(object); });
    winrt::detach_abi(g_timer);
}

bool RemoveWidget() {
    bool ended = TaskbarThreadEnded();
    bool gone = ended || XamlIsGone(g_widgetHost);
    if (!gone && g_widgetHost && !g_widgetHost.Dispatcher().HasThreadAccess())
        return false;  // Only its own thread can remove it.
    RemovePlacementControl();
    if (ended)
        AbandonWidgetObjects();
    if (gone) {
        // XAML has dropped the handlers. Without these references nothing below
        // calls it; the timer cannot tick any more.
        DetachPanel(g_widgetPanel, true);
        g_borderSubscriptions = {};
        g_actualThemeChangedToken = {};
        g_rootSizeChangedToken = {};
        g_rootLayoutUpdatedToken = {};
        g_widget = nullptr;
        g_widgetHost = nullptr;
        g_rootGrid = nullptr;
        g_taskItemsRepeater = nullptr;
        g_timer = nullptr;
        g_timerToken = {};
    }
    if (!DetachPanel(g_widgetPanel))
        return false;
    if (g_widgetHost &&
        !UnregisterWidgetBorderCallbacks(g_widgetHost, g_borderSubscriptions))
        return false;
    if (g_widget && g_actualThemeChangedToken.value) {
        try {
            g_widget.ActualThemeChanged(g_actualThemeChangedToken);
        } catch (...) {
            HRESULT error = winrt::to_hresult();
            Wh_Log(L"Removing taskbar theme handler failed: %08X",
                   static_cast<unsigned>(error));
            return false;
        }
    }
    g_actualThemeChangedToken = {};
    if (g_rootGrid && g_rootSizeChangedToken.value) {
        try {
            g_rootGrid.SizeChanged(g_rootSizeChangedToken);
        } catch (...) {
            Wh_Log(L"Removing taskbar size handler failed: %08X",
                   static_cast<unsigned>(winrt::to_hresult()));
            return false;
        }
    }
    g_rootSizeChangedToken = {};
    if (g_rootGrid && g_rootLayoutUpdatedToken.value) {
        try {
            g_rootGrid.LayoutUpdated(g_rootLayoutUpdatedToken);
        } catch (...) {
            Wh_Log(L"Removing taskbar layout handler failed: %08X",
                   static_cast<unsigned>(winrt::to_hresult()));
            return false;
        }
    }
    g_rootLayoutUpdatedToken = {};

    if (g_taskItemsRepeater && g_reservedMargin != 0.0) {
        Thickness margin = g_taskItemsRepeater.Margin();
        if (g_lastAppliedRepeaterMarginLeft &&
            std::abs(margin.Left - *g_lastAppliedRepeaterMarginLeft) < 0.01) {
            margin.Left -= g_reservedMargin;
            g_taskItemsRepeater.Margin(margin);
        } else {
            Wh_Log(L"Taskbar repeater margin changed externally; leaving the "
                   L"external value intact");
        }
    }
    g_reservedMargin = 0.0;
    g_lastAppliedRepeaterMarginLeft.reset();
    g_reservationAwaitingLayout = false;
    g_reservationRejected = false;
    g_dockReservationTrial.reset();
    g_dockReservationActive = false;
    g_rejectionNeedsBaseline = false;
    g_lastBaselineObstacles.clear();
    g_lastPlacementInputs.reset();
    g_lastReservationInputs.reset();
    g_geometryCache.reset(); // Release cached XAML references and storage on their owning thread.

    if (g_rootGrid && g_widgetHost) {
        uint32_t index = 0;
        if (g_rootGrid.Children().IndexOf(g_widgetHost, index)) {
            g_rootGrid.Children().RemoveAt(index);
        }
    }

    ForEachWidgetObject([](auto& object) { object = nullptr; });
    // Font bounds and capacity budgets are plain values. Retain them across
    // taskbar transfers; a changed font or total invalidates the cache normally.
    g_widgetLayout.reset();
    g_hostLayoutState = {};
    g_cachedWidgetTheme = ElementTheme::Default;
    g_themeBrushesInitialized = false;
    g_cachedHighContrast = false;
    g_cachedHighlightColor = CLR_INVALID;
    g_cachedHotlightColor = CLR_INVALID;
    g_cachedWindowTextColor = CLR_INVALID;
    g_cpuHistory.clear();
    g_gpuHistory.clear();
    g_lastRenderedMetricsSequence = 0;
    g_cpuTemperatureAlert = AlertLevel::Normal;
    g_gpuTemperatureAlert = AlertLevel::Normal;
    g_ramAlert = AlertLevel::Normal;
    g_vramAlert = AlertLevel::Normal;
    UpdateTimerInterval();
    return true;
}

WidgetElements CreateWidgetElements(Grid root) {
    WidgetElements view;
    Grid widget;
    view.widget = widget;
    widget.IsHitTestVisible(false);
    // Keep the public Grid selector used by Taskbar Styler themes. Scaling is
    // an internal detail, so adaptive layouts don't break existing islands.
    Grid host;
    view.host = host;
    host.Name(kWidgetName);
    host.IsHitTestVisible(false);
    host.HorizontalAlignment(HorizontalAlignment::Left);
    host.VerticalAlignment(VerticalAlignment::Center);
    Viewbox scaler;
    scaler.Stretch(Stretch::Uniform);
    scaler.StretchDirection(StretchDirection::DownOnly);
    scaler.Child(widget);
    host.Children().Append(scaler);
    Canvas borderLayer;
    borderLayer.IsHitTestVisible(false);
    borderLayer.Visibility(Visibility::Collapsed);
    Canvas::SetZIndex(borderLayer, 1);
    Border border;
    border.IsHitTestVisible(false);
    border.CornerRadius({1, 1, 1, 1});
    border.Clip(RectangleGeometry{});
    borderLayer.Children().Append(border);
    host.Children().Append(borderLayer);
    Canvas::SetZIndex(host, 10000);
    Grid::SetColumn(host, 0);
    Grid::SetColumnSpan(
        host, std::max(1, static_cast<int>(root.ColumnDefinitions().Size())));
    // Extra columns collapse to zero in the original two-row layout.
    for (int i = 0; i < 11; ++i) {
        widget.ColumnDefinitions().Append(PixelColumn(0));
    }
    widget.RowDefinitions().Append(PixelRow(kRowHeight));
    widget.RowDefinitions().Append(PixelRow(kRowGap));
    widget.RowDefinitions().Append(PixelRow(kRowHeight));

    Grid cpuRow = CreateComputeRow(L"CPU", L"Cpu", view.texts[0], view.texts[1],
                                   view.texts[2], view.graphs[0]);
    Grid gpuRow = CreateComputeRow(L"GPU", L"Gpu", view.texts[6], view.texts[7],
                                   view.texts[8], view.graphs[1]);
    Grid::SetRow(cpuRow, 0);
    Grid::SetRow(gpuRow, 2);

    Grid ramRow = CreateMemoryRow(L"RAM", L"Ram", view.texts[3], view.texts[4],
                                  view.texts[5], view.bars[0], view.bars[1]);
    Grid vramRow =
        CreateMemoryRow(L"VRAM", L"Vram", view.texts[9], view.texts[10],
                        view.texts[11], view.bars[2], view.bars[3]);
    Grid::SetRow(ramRow, 0);
    Grid::SetRow(vramRow, 2);
    view.rows = {cpuRow, gpuRow, ramRow, vramRow};
    Grid::SetColumn(ramRow, 2);
    Grid::SetColumn(vramRow, 2);
    for (auto row : view.rows)
        widget.Children().Append(row);
    view.netRows = {
        CreateNetworkRow(L"\u2193", L"NetDown", view.texts[12], view.texts[13]),
        CreateNetworkRow(L"\u2191", L"NetUp", view.texts[14], view.texts[15])};
    for (int index = 0; index < 2; ++index) {
        Grid::SetRow(view.netRows[index], 2 * index);
        Grid::SetColumn(view.netRows[index], 4);
        widget.Children().Append(view.netRows[index]);
    }
    root.Children().Append(host);
    return view;
}

bool InjectWidget(FrameworkElement taskbarFrame) {
    if (!taskbarFrame || g_unloading) {
        return false;
    }

    auto root = FindDirectChildByName(taskbarFrame, L"RootGrid").try_as<Grid>();
    if (!root) {
        Wh_Log(L"Taskbar RootGrid not found");
        return false;
    }

    if (!RemoveWidgetCopyFromRoot(root))
        return false;
    auto children = root.Children();
    for (uint32_t index = 0; index < children.Size();) {
        auto element = children.GetAt(index).try_as<FrameworkElement>();
        if (!element || element.Name() != kWidgetName) {
            index++;
            continue;
        }

        uint32_t currentWidgetIndex = 0;
        if (g_widgetHost && children.IndexOf(g_widgetHost, currentWidgetIndex) &&
            currentWidgetIndex == index) {
            ApplyWidgetSettings();
            if (!StartMetricsWorker()) {
                Wh_Log(L"Metrics worker unavailable");
            }
            EnsureTimer();
            UpdateWidgetText(true);
            return true;
        }

        Wh_Log(L"Removing stale Taskbar System Info widget");
        children.RemoveAt(index);
    }

    // A retry-only timer can exist before the first successful injection. Keep
    // it alive so an injection started by its Tick callback doesn't tear down
    // and recreate the very timer that's currently dispatching the callback.
    if (g_widget || g_rootGrid || g_taskItemsRepeater) {
        if (!RemoveWidget()) {
            Wh_Log(L"Removing the previous widget before reinjection failed");
            return false;
        }
    }

    auto view = CreateWidgetElements(root);
    Grid widget = view.widget, host = view.host;
    g_cpuLabel = view.texts[0];
    g_cpuUsageText = view.texts[1];
    g_cpuTempText = view.texts[2];
    g_ramLabel = view.texts[3];
    g_ramPercentText = view.texts[4];
    g_ramCapacityText = view.texts[5];
    g_gpuLabel = view.texts[6];
    g_gpuUsageText = view.texts[7];
    g_gpuTempText = view.texts[8];
    g_vramLabel = view.texts[9];
    g_vramPercentText = view.texts[10];
    g_vramCapacityText = view.texts[11];
    g_netDownLabel = view.texts[12];
    g_netDownText = view.texts[13];
    g_netUpLabel = view.texts[14];
    g_netUpText = view.texts[15];
    g_cpuGraph = view.graphs[0];
    g_gpuGraph = view.graphs[1];
    g_ramTrack = view.bars[0];
    g_ramFill = view.bars[1];
    g_vramTrack = view.bars[2];
    g_vramFill = view.bars[3];
    g_metricRows = view.rows;
    g_netRows = view.netRows;
    g_taskbarUiResourcesRegistered = true;

    g_rootGrid = root;
    g_widget = widget;
    g_widgetHost = host;
    RegisterWidgetBorderCallbacks(host, g_borderSubscriptions);
    g_taskItemsRepeater =
        FindDirectChildByName(root, L"TaskbarFrameRepeater");
    auto sizeChanged = [](auto const&, auto const&) { QueueTaskbarPlacement(); };
    g_rootSizeChangedToken = root.SizeChanged(sizeChanged);
    // SizeChanged can run before sibling positions have finished arranging.
    // LayoutUpdated also covers a tray moved without a size change by a styler.
    // Placement writes only changed properties, so the extra pass settles.
    g_rootLayoutUpdatedToken = root.LayoutUpdated([](auto const&, auto const&) {
        ++g_layoutRevision;
        QueueTaskbarPlacement();
    });
    EnsurePlacementControl(*CurrentSettings());
    g_actualThemeChangedToken = g_widget.ActualThemeChanged(
        [](auto const&, auto const&) {
            try {
                if (!g_widget || g_unloading) {
                    return;
                }
                RefreshThemeBrushes(*CurrentSettings());
                UpdateWidgetText(true);
            } catch (...) {
                HRESULT error = winrt::to_hresult();
                Wh_Log(L"Taskbar theme update failed: %08X",
                       static_cast<unsigned>(error));
            }
        });
    g_reservedMargin = 0.0;
    g_lastAppliedRepeaterMarginLeft.reset();

    ApplyWidgetSettings();
    if (!StartMetricsWorker()) {
        Wh_Log(L"Metrics worker unavailable");
    }
    EnsureTimer();
    UpdateWidgetText();
    Wh_Log(L"Taskbar System Info injected");
    return true;
}

using RunFromWindowThreadProc = void (*)(void*);

struct WindowThreadCallbackContext {
    RunFromWindowThreadProc callback;
    void* context;
    std::atomic<bool> invoked{false};
};

std::mutex g_windowThreadCallbackRegistryMutex;
[[clang::no_destroy]]
std::optional<
    std::unordered_map<ULONG_PTR, WindowThreadCallbackContext*>>
    g_windowThreadCallbackRegistry{std::in_place};
std::atomic<ULONG_PTR> g_nextWindowThreadCallbackToken{1};

bool RunFromWindowThread(HWND window,
                         RunFromWindowThreadProc callback,
                         void* context) {
    static const UINT message =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    DWORD threadId = GetWindowThreadProcessId(window, nullptr);
    if (!threadId) {
        return false;
    }
    if (threadId == GetCurrentThreadId()) {
        callback(context);
        return true;
    }

    WindowThreadCallbackContext callbackContext{callback, context};
    ULONG_PTR callbackToken = 0;
    try {
        std::lock_guard lock(g_windowThreadCallbackRegistryMutex);
        if (!g_windowThreadCallbackRegistry) {
            return false;
        }
        do {
            callbackToken = g_nextWindowThreadCallbackToken.fetch_add(
                1, std::memory_order_relaxed);
        } while (!callbackToken ||
                 g_windowThreadCallbackRegistry->contains(callbackToken));
        g_windowThreadCallbackRegistry->emplace(callbackToken,
                                                 &callbackContext);
    } catch (...) {
        Wh_Log(L"Preparing taskbar thread dispatch failed: %08X",
               static_cast<unsigned>(winrt::to_hresult()));
        return false;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION) {
                const auto* messageData =
                    reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (messageData->message == message) {
                    WindowThreadCallbackContext* callbackContext = nullptr;
                    {
                        std::lock_guard lock(
                            g_windowThreadCallbackRegistryMutex);
                        if (g_windowThreadCallbackRegistry) {
                            auto entry = g_windowThreadCallbackRegistry->find(
                                static_cast<ULONG_PTR>(messageData->lParam));
                            if (entry !=
                                g_windowThreadCallbackRegistry->end()) {
                                callbackContext = entry->second;
                                g_windowThreadCallbackRegistry->erase(entry);
                            }
                        }
                    }
                    if (callbackContext) {
                        callbackContext->callback(callbackContext->context);
                        callbackContext->invoked.store(true,
                                                       std::memory_order_release);
                    }
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook) {
        std::lock_guard lock(g_windowThreadCallbackRegistryMutex);
        if (g_windowThreadCallbackRegistry) {
            g_windowThreadCallbackRegistry->erase(callbackToken);
        }
        Wh_Log(L"SetWindowsHookEx failed for taskbar thread %u: %u", threadId,
               GetLastError());
        return false;
    }

    SendMessageW(window, message, 0, static_cast<LPARAM>(callbackToken));
    bool unhooked = false;
    DWORD unhookError = ERROR_SUCCESS;
    for (int attempt = 0; attempt < 3; attempt++) {
        if (UnhookWindowsHookEx(hook)) {
            unhooked = true;
            break;
        }
        unhookError = GetLastError();
        if (unhookError == ERROR_INVALID_HOOK_HANDLE) {
            unhooked = true;
            break;
        }
        if (attempt < 2) {
            Sleep(10);
        }
    }
    {
        std::lock_guard lock(g_windowThreadCallbackRegistryMutex);
        if (g_windowThreadCallbackRegistry) {
            g_windowThreadCallbackRegistry->erase(callbackToken);
        }
    }
    if (!unhooked) {
        Wh_Log(L"UnhookWindowsHookEx failed for taskbar thread %u: %u",
               threadId, unhookError);
    }
    bool invoked = callbackContext.invoked.load(std::memory_order_acquire);
    if (!invoked) {
        Wh_Log(L"Taskbar thread dispatch failed for thread %u", threadId);
    }
    return invoked && unhooked;
}

bool IsTaskbarWindowClass(HWND window, bool* secondary = nullptr) {
    WCHAR className[64];
    if (!window ||
        !GetClassNameW(window, className, std::size(className))) {
        return false;
    }

    bool isPrimary = _wcsicmp(className, L"Shell_TrayWnd") == 0;
    bool isSecondary =
        _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0;
    if (secondary) {
        *secondary = isSecondary;
    }
    return isPrimary || isSecondary;
}

bool IsCurrentProcessTaskbarWindow(HWND window, bool* secondary = nullptr) {
    DWORD processId = 0;
    return window && GetWindowThreadProcessId(window, &processId) != 0 &&
           processId == GetCurrentProcessId() &&
           IsTaskbarWindowClass(window, secondary);
}

struct DisplayMonitor {
    HMONITOR handle = nullptr;
    RECT bounds{};
    bool primary = false;
};

std::vector<DisplayMonitor> EnumerateDisplayMonitors() {
    struct EnumerationContext {
        std::vector<DisplayMonitor> monitors;
        std::exception_ptr error;
    } context;
    BOOL success = EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR monitor, HDC, LPRECT, LPARAM value) -> BOOL {
            auto& context = *reinterpret_cast<EnumerationContext*>(value);
            try {
                MONITORINFO info{};
                info.cbSize = sizeof(info);
                if (GetMonitorInfoW(monitor, &info)) {
                    context.monitors.push_back(
                        {monitor, info.rcMonitor,
                         (info.dwFlags & MONITORINFOF_PRIMARY) != 0});
                }
                return TRUE;
            } catch (...) {
                // Never unwind a C++ exception through the user32 callback.
                // Rethrow after enumeration, inside the caller's C++ boundary.
                context.error = std::current_exception();
                return FALSE;
            }
        },
        reinterpret_cast<LPARAM>(&context));
    if (context.error) {
        std::rethrow_exception(context.error);
    }
    if (!success) {
        Wh_Log(L"Enumerating displays failed: Win32 error %u", GetLastError());
        return {};
    }
    auto& monitors = context.monitors;

    std::stable_sort(
        monitors.begin(), monitors.end(),
        [](const DisplayMonitor& left, const DisplayMonitor& right) {
            if (left.primary != right.primary) {
                return left.primary;
            }
            if (left.bounds.left != right.bounds.left) {
                return left.bounds.left < right.bounds.left;
            }
            if (left.bounds.top != right.bounds.top) {
                return left.bounds.top < right.bounds.top;
            }
            if (left.bounds.right != right.bounds.right) {
                return left.bounds.right < right.bounds.right;
            }
            if (left.bounds.bottom != right.bounds.bottom) {
                return left.bounds.bottom < right.bounds.bottom;
            }
            return reinterpret_cast<uintptr_t>(left.handle) <
                   reinterpret_cast<uintptr_t>(right.handle);
        });
    return std::move(monitors);
}

HWND FindTaskbarWindowForMonitor(HMONITOR monitor) {
    struct SearchContext {
        HMONITOR monitor;
        HWND result;
    } context{monitor, nullptr};

    EnumWindows(
        [](HWND window, LPARAM contextValue) -> BOOL {
            auto* context = reinterpret_cast<SearchContext*>(contextValue);
            if (IsCurrentProcessTaskbarWindow(window) &&
                MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST) ==
                    context->monitor) {
                context->result = window;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&context));
    return context.result;
}

HWND FindPrimaryTaskbarWindow() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND window, LPARAM context) -> BOOL {
            bool secondary = false;
            if (IsCurrentProcessTaskbarWindow(window, &secondary) &&
                !secondary) {
                *reinterpret_cast<HWND*>(context) = window;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

HWND FindOnlyTaskbarWindow() {
    struct SearchContext {
        HWND window = nullptr;
        uint32_t count = 0;
    } context;
    EnumWindows(
        [](HWND window, LPARAM contextValue) -> BOOL {
            auto* context = reinterpret_cast<SearchContext*>(contextValue);
            if (!IsCurrentProcessTaskbarWindow(window)) {
                return TRUE;
            }
            context->window = window;
            context->count++;
            return context->count < 2;
        },
        reinterpret_cast<LPARAM>(&context));
    return context.count == 1 ? context.window : nullptr;
}

HWND FindConfiguredTaskbarWindow(
    const std::vector<DisplayMonitor>& monitors,
    bool logFallback = true) {
    if (auto dragged = DraggedTaskbarWindow()) return *dragged ? *dragged : FindPrimaryTaskbarWindow();
    int monitorNumber = CurrentSettings()->monitor;
    if (monitorNumber <= static_cast<int>(monitors.size())) {
        if (HWND window =
                FindTaskbarWindowForMonitor(monitors[monitorNumber - 1].handle)) {
            return window;
        }
        if (logFallback) {
            Wh_Log(L"Monitor %d has no taskbar; using the primary taskbar",
                   monitorNumber);
        }
    } else {
        if (logFallback) {
            Wh_Log(L"Monitor %d is unavailable; using the primary taskbar",
                   monitorNumber);
        }
    }
    return FindPrimaryTaskbarWindow();
}

HWND FindConfiguredTaskbarWindow(bool logFallback = true) {
    return FindConfiguredTaskbarWindow(EnumerateDisplayMonitors(), logFallback);
}

void RememberTaskbarWindow(HWND window) {
    if (!IsCurrentProcessTaskbarWindow(window)) {
        return;
    }
    DWORD threadId = GetWindowThreadProcessId(window, nullptr);
    if (threadId) {
        g_taskbarWindow = window;
        g_taskbarThreadId = threadId;
        g_placementLocationUnknown = false;
    }
}

HWND FindRememberedTaskbarWindow() {
    HWND rememberedWindow = g_taskbarWindow.load();
    if (IsCurrentProcessTaskbarWindow(rememberedWindow)) {
        return rememberedWindow;
    }

    DWORD rememberedThreadId = g_taskbarThreadId.load();
    if (rememberedThreadId) {
        HWND threadWindow = nullptr;
        EnumThreadWindows(
            rememberedThreadId,
            [](HWND window, LPARAM context) -> BOOL {
                if (IsCurrentProcessTaskbarWindow(window)) {
                    *reinterpret_cast<HWND*>(context) = window;
                    return FALSE;
                }
                return TRUE;
            },
            reinterpret_cast<LPARAM>(&threadWindow));
        if (IsCurrentProcessTaskbarWindow(threadWindow)) {
            RememberTaskbarWindow(threadWindow);
            return threadWindow;
        }
    }
    return nullptr;
}

HWND FindAnyWindowOnTaskbarThread(HWND excludedWindow) {
    DWORD threadId = g_taskbarThreadId.load();
    if (!threadId) {
        return nullptr;
    }

    struct SearchContext {
        HWND excludedWindow;
        HWND result;
    } context{excludedWindow, nullptr};
    EnumThreadWindows(
        threadId,
        [](HWND window, LPARAM contextValue) -> BOOL {
            auto* context = reinterpret_cast<SearchContext*>(contextValue);
            DWORD processId = 0;
            if (window != context->excludedWindow &&
                GetWindowThreadProcessId(window, &processId) != 0 &&
                processId == GetCurrentProcessId()) {
                context->result = window;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&context));
    return context.result;
}

using CTaskBand_GetTaskbarHost_t =
    void*(WINAPI*)(void* pThis, void* taskbarHostSharedPtr);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;

using CSecondaryTaskBand_GetTaskbarHost_t =
    void*(WINAPI*)(void* pThis, void* taskbarHostSharedPtr);
CSecondaryTaskBand_GetTaskbarHost_t
    CSecondaryTaskBand_GetTaskbarHost_Original = nullptr;

using TaskbarHost_FrameHeight_t = int(WINAPI*)(void* pThis);
TaskbarHost_FrameHeight_t TaskbarHost_FrameHeight_Original = nullptr;

using RefCountBase_Decref_t = void(WINAPI*)(void* pThis);
RefCountBase_Decref_t RefCountBase_Decref_Original = nullptr;

void* CTaskBand_ITaskListWndSite_vftable = nullptr;
void* CSecondaryTaskBand_ITaskListWndSite_vftable = nullptr;

XamlRoot GetTaskbarXamlRoot(HWND taskbarWindow) {
    bool isSecondary = false;
    if (!IsCurrentProcessTaskbarWindow(taskbarWindow) ||
        !IsTaskbarWindowClass(taskbarWindow, &isSecondary) ||
        !TaskbarHost_FrameHeight_Original || !RefCountBase_Decref_Original) {
        return nullptr;
    }

    auto getTaskbarHost = isSecondary
                              ? CSecondaryTaskBand_GetTaskbarHost_Original
                              : CTaskBand_GetTaskbarHost_Original;
    void* expectedVftable =
        isSecondary ? CSecondaryTaskBand_ITaskListWndSite_vftable
                    : CTaskBand_ITaskListWndSite_vftable;
    if (!getTaskbarHost || !expectedVftable) {
        Wh_Log(L"%s taskbar symbols unavailable",
               isSecondary ? L"Secondary" : L"Primary");
        return nullptr;
    }

    HWND taskBandWindow = isSecondary
                              ? FindWindowExW(taskbarWindow, nullptr, L"WorkerW",
                                              nullptr)
                              : reinterpret_cast<HWND>(GetPropW(
                                    taskbarWindow, L"TaskbandHWND"));
    if (!taskBandWindow) {
        Wh_Log(L"%s taskband host window not found",
               isSecondary ? L"Secondary" : L"Primary");
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(
        GetWindowLongPtrW(taskBandWindow, 0));
    if (!taskBand) {
        return nullptr;
    }

    void* taskBandForSite = taskBand;
    for (int i = 0;; i++) {
        if (*reinterpret_cast<void**>(taskBandForSite) == expectedVftable) {
            break;
        }
        if (i == 20) {
            Wh_Log(L"Taskband site vftable not found");
            return nullptr;
        }
        taskBandForSite = reinterpret_cast<void**>(taskBandForSite) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    getTaskbarHost(taskBandForSite, taskbarHostSharedPtr);
    struct TaskbarHostReferenceGuard {
        void* reference;
        ~TaskbarHostReferenceGuard() {
            if (reference) {
                RefCountBase_Decref_Original(reference);
            }
        }
    } referenceGuard{taskbarHostSharedPtr[1]};
    if (!taskbarHostSharedPtr[0] || !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    size_t elementOffset = 0;
#if defined(_M_X64)
    const BYTE* code =
        reinterpret_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
    if (code[0] == 0x48 && code[1] == 0x83 && code[2] == 0xEC &&
        code[4] == 0x48 && code[5] == 0x83 && code[6] == 0xC1 &&
        code[7] <= 0x7F) {
        elementOffset = code[7];
    } else {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight pattern");
        return nullptr;
    }
#elif defined(_M_ARM64)
    const DWORD* code =
        reinterpret_cast<const DWORD*>(TaskbarHost_FrameHeight_Original);
    if (code[0] == 0xD503237F &&
        (code[1] & 0xFFC07FFF) == 0xA9807BFD &&
        code[2] == 0x910003FD &&
        (code[3] & 0xFFF00FE0) == 0xF8400C00) {
        elementOffset = (code[3] >> 12) & 0xFF;
    } else {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight pattern");
        return nullptr;
    }
#else
#error "Unsupported architecture"
#endif

    auto* elementAddress =
        static_cast<BYTE*>(taskbarHostSharedPtr[0]) + elementOffset;
    auto* elementUnknown =
        *reinterpret_cast<::IUnknown**>(elementAddress);
    if (!elementUnknown) {
        return nullptr;
    }

    FrameworkElement taskbarElement = nullptr;
    elementUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                   winrt::put_abi(taskbarElement));
    return taskbarElement ? taskbarElement.XamlRoot() : nullptr;
}

FrameworkElement FindTaskbarFrameIn(FrameworkElement content) {
    if (!content) {
        return nullptr;
    }
    auto isTaskbarFrame = [](FrameworkElement child) {
        return winrt::get_class_name(child) == L"Taskbar.TaskbarFrame";
    };
    // Later updates of build 26300 (seen since 26300.10075) return the
    // TaskbarFrame itself as the XamlRoot content. Earlier ones wrap it.
    if (isTaskbarFrame(content)) {
        return content;
    }
    return FindChildRecursive(content, isTaskbarFrame);
}

FrameworkElement FindTaskbarFrame(HWND taskbarWindow) {
    XamlRoot xamlRoot = GetTaskbarXamlRoot(taskbarWindow);
    return xamlRoot ? FindTaskbarFrameIn(
                          xamlRoot.Content().try_as<FrameworkElement>())
                    : nullptr;
}

// Each controller is stored on its native window and used only by that window's
// UI thread. Registry pointers are opaque ownership metadata; XAML access and
// destruction are dispatched to the controller's original owner thread.
struct SecondaryWidget {
    HWND window = nullptr;
    Grid root{nullptr};
    FrameworkElement repeater{nullptr};
    WidgetElements view;
    TaskbarGeometryCache geometryCache;
    std::optional<WidgetLayout> layout;
    WidgetHostLayoutState hostLayout;
    WidgetBorderSubscriptions borderSubscriptions;
    std::shared_ptr<const WidgetPresentation> model;
    std::shared_ptr<const ModSettings> settings;
    std::array<SolidColorBrush, 3> palette{nullptr, nullptr, nullptr};
    SolidColorBrush textBrush{nullptr};
    event_token layoutToken{}, themeToken{}, unloadedToken{};
    bool timerRegistered = false, subclassRegistered = false;
    ElementTheme theme = ElementTheme::Default;
    bool queued = false, updating = false, styled = false, highContrast = false;
    bool cleanupPending = false;
    double previousLeft = 0;
    WidgetPanel* panel = nullptr;
};
struct PendingCopyCleanup {
    DWORD threadId;
    SecondaryWidget* copy;
};
std::unordered_map<HWND, PendingCopyCleanup> g_copyOwners;
std::mutex g_copyWindowsMutex;
std::vector<HWND> g_copyWindows;
constexpr UINT_PTR kCopySubclass = 0x57545349;
UINT CopyUpdateMessage() {
    static UINT message =
        RegisterWindowMessageW(L"Windhawk_SystemInfo_Copy_" WH_MOD_ID);
    return message;
}
LRESULT CALLBACK
    CopyWindowProc(HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);
constexpr PCWSTR kCopyProperty = L"Windhawk.SystemInfo.Copy." WH_MOD_ID;
SecondaryWidget* FindWidgetCopy(HWND window) {
    return reinterpret_cast<SecondaryWidget*>(GetPropW(window, kCopyProperty));
}

std::vector<HWND> CopyWindows() {
    std::lock_guard lock(g_copyWindowsMutex);
    return g_copyWindows;
}
void QueueCopyUpdate(HWND window) {
    auto* copy = FindWidgetCopy(window);
    if (copy && !copy->cleanupPending && !copy->updating && !copy->queued &&
        !g_unloading) {
        copy->queued = PostMessageW(window, CopyUpdateMessage(), 0, 0) != FALSE;
    }
}
void UpdateSecondaryWidget(SecondaryWidget& copy, bool refreshValues) {
    if (copy.cleanupPending || copy.updating || !copy.model ||
        !copy.settings || XamlIsGone(copy.view.host))
        return;
    // A root can be replaced before its Loaded/Unloaded events fire. Detect
    // that lifecycle change using only cached elements, without rediscovery.
    if (!VisualTreeHelper::GetParent(copy.root) ||
        VisualTreeHelper::GetParent(copy.view.host) != copy.root) {
        RequestWidgetCopySync();
        return;
    }
    copy.updating = true;
    struct Guard {
        bool& flag;
        ~Guard() { flag = false; }
    } guard{copy.updating};
    const auto& settings = *copy.settings;
    UpdateWidgetCompositionBorder(copy.view.host);
    bool themed = ThemePlacesWidget(copy.root, copy.view.host);
    SetWidgetLayoutOwner(copy.view.host, copy.hostLayout, themed);
    auto geometry = MeasureTaskbarGeometry(copy.root, copy.repeater, 0,
                                           &copy.geometryCache);
    auto resolved =
        themed ? ResolveThemedWidget(copy.root, copy.repeater, copy.view.host,
                                     settings, copy.model->font)
               : ResolveWidgetPlacement(
                     settings, geometry,
                     {static_cast<double>(settings.leftOffset),
                      copy.previousLeft, SavedTaskbarFraction(copy.window)},
                     copy.model->font, false);
    const auto& layout = resolved.layout;
    const auto& placement = resolved.placement;
    auto visibility =
        placement.width > 0 ? Visibility::Visible : Visibility::Collapsed;
    if (copy.view.host.Visibility() != visibility)
        copy.view.host.Visibility(visibility);
    if (placement.width <= 0)
        return;
    bool relayout = !copy.layout || !SameWidgetLayout(*copy.layout, layout);
    if (relayout) {
        ApplyElementGeometry(copy.view, layout);
        ApplyElementFontFamily(copy.view, settings,
                               layout.mode == WidgetLayoutMode::CompactOneRow);
        copy.layout = layout;
    }
    auto host = copy.view.host;
    if (themed) {
        SizeThemedWidget(host, resolved);
    } else {
        if (!(std::abs(host.Width() - placement.width) < .01)) {
            host.Width(placement.width);
        }
        copy.hostLayout.width = host.Width();
        double height = std::min(layout.height, geometry.height);
        if (!(std::abs(host.Height() - height) < .01)) {
            host.Height(height);
        }
        copy.hostLayout.height = host.Height();
        if (std::abs(host.Margin().Left - placement.left) > .01) {
            host.Margin(Thickness{placement.left, 0, 0, 0});
        }
        if (host.Margin() == Thickness{placement.left, 0, 0, 0})
            copy.hostLayout.margin = host.Margin();
    }
    copy.previousLeft = placement.left;
    auto theme = copy.view.widget.ActualTheme();
    HIGHCONTRASTW contrast{};
    contrast.cbSize = sizeof(contrast);
    bool highContrast = settings.adaptiveColors &&
                        SystemParametersInfoW(SPI_GETHIGHCONTRAST,
                                              sizeof(contrast), &contrast, 0) &&
                        (contrast.dwFlags & HCF_HIGHCONTRASTON);
    bool restyle = !copy.styled || copy.theme != theme ||
                   copy.highContrast != highContrast;
    if (restyle) {
        copy.theme = theme;
        copy.highContrast = highContrast;
        bool light = theme == ElementTheme::Light;
        auto customText = ParseColor(settings.textColor);
        copy.textBrush = !settings.adaptiveColors && customText
                             ? SolidColorBrush(*customText)
                             : nullptr;
        if (highContrast) {
            copy.palette = {
                SolidColorBrush(
                    ColorFromColorRef(GetSysColor(COLOR_WINDOWTEXT))),
                SolidColorBrush(ColorFromColorRef(GetSysColor(COLOR_HOTLIGHT))),
                SolidColorBrush(
                    ColorFromColorRef(GetSysColor(COLOR_HIGHLIGHT)))};
        } else {
            copy.palette = {
                BrushFromSetting(
                    settings.adaptiveColors
                        ? (light ? kLightGraphColor : kDefaultGraphColor)
                        : settings.graphColor,
                    MakeColor(255, 120, 168, 255)),
                BrushFromSetting(
                    settings.adaptiveColors
                        ? (light ? kLightWarningColor : kDefaultWarningColor)
                        : settings.warningColor,
                    MakeColor(255, 255, 185, 0)),
                BrushFromSetting(
                    settings.adaptiveColors
                        ? (light ? kLightCriticalColor : kDefaultCriticalColor)
                        : settings.criticalColor,
                    MakeColor(255, 255, 107, 107))};
        }
        StyleWidgetElements(copy.view, settings, copy.palette, copy.textBrush,
                            highContrast,
                            layout.mode == WidgetLayoutMode::CompactOneRow);
        copy.styled = true;
    }
    if (refreshValues || relayout || restyle) {
        auto now = SampleTime::clock::now();
        bool fresh = MetricsSnapshotIsFresh(copy.model->metrics, settings, now);
        RenderWidgetValues(
            copy.view, fresh ? copy.model->metrics : MetricsSnapshot{},
            settings, fresh ? copy.model->alerts : std::array<AlertLevel, 4>{},
            copy.palette, copy.textBrush);
        for (size_t i = 0; i < 2; ++i) {
            UpdateSparkline(
                copy.view.graphs[i],
                fresh ? copy.model->histories[i] : std::deque<HistorySample>{},
                settings, now, layout.graphs[i].Width, layout.graphVisible[i]);
        }
    }
}
bool DetachSecondaryWidget(SecondaryWidget& copy) {
    copy.cleanupPending = true;
    // Keep the controller and outstanding tokens if revocation fails, so an
    // owner-thread retry can finish before removal or promotion is accepted.
    bool removed = UnregisterWidgetBorderCallbacks(copy.view.host,
                                                   copy.borderSubscriptions);
    auto revoke = [&](event_token& token, auto&& action) {
        if (!token.value)
            return;
        try {
            action(token);
            token = {};
        } catch (...) {
            removed = false;
            Wh_Log(
                L"Secondary event revocation failed; retaining token for "
                L"retry");
        }
    };
    removed = DetachPanel(copy.panel) && removed;
    revoke(copy.layoutToken,
           [&](event_token token) { copy.root.LayoutUpdated(token); });
    revoke(copy.unloadedToken,
           [&](event_token token) { copy.view.host.Unloaded(token); });
    revoke(copy.themeToken, [&](event_token token) {
        copy.view.widget.ActualThemeChanged(token);
    });
    if (!removed)
        return false;
    try {
        uint32_t index = 0;
        if (copy.root.Children().IndexOf(copy.view.host, index))
            copy.root.Children().RemoveAt(index);
    } catch (...) {
        Wh_Log(L"Secondary island disconnected during removal");
    }
    return true;
}

void ForgetCopyWindow(HWND window) {
    std::lock_guard lock(g_copyWindowsMutex);
    std::erase(g_copyWindows, window);
    g_copyOwners.erase(window);
}

// A destroyed HWND cannot be used for a cleanup retry. Keep its controller
// separately and dispatch outstanding XAML revocations to the owning thread.
std::vector<PendingCopyCleanup> g_pendingCopyCleanup;
void RetireDeadCopyWindow(HWND window) {
    std::lock_guard lock(g_copyWindowsMutex);
    auto owner = g_copyOwners.find(window);
    if (owner != g_copyOwners.end()) {
        g_pendingCopyCleanup.push_back(owner->second);
        g_copyOwners.erase(owner);
    }
    std::erase(g_copyWindows, window);
}

bool RemoveWidgetCopy(HWND window) {
    auto* copy = FindWidgetCopy(window);
    if (!copy) {
        RetireDeadCopyWindow(window);
        return true;
    }
    // Stop native callbacks even when a XAML revocation needs a later retry.
    // All callers marshal to the owning native window first.
    copy->cleanupPending = true;
    bool nativeRemoved = true;
    if (copy->timerRegistered) {
        if (KillTimer(window, kCopySubclass))
            copy->timerRegistered = false;
        else
            nativeRemoved = false;
    }
    if (copy->subclassRegistered) {
        if (RemoveWindowSubclass(window, CopyWindowProc, kCopySubclass))
            copy->subclassRegistered = false;
        else
            nativeRemoved = false;
    }
    bool xamlRemoved = DetachSecondaryWidget(*copy);
    if (!nativeRemoved || !xamlRemoved)
        return false;
    // Remove the registry owner before exposing a propertyless HWND to unload.
    // Otherwise the engine thread can retire the controller just before delete.
    ForgetCopyWindow(window);
    RemovePropW(window, kCopyProperty);
    delete copy;
    return true;
}
bool RemoveWidgetCopyFromRoot(Grid root) {
    bool removed = true;
    for (HWND window : CopyWindows()) {
        if (GetWindowThreadProcessId(window, nullptr) != GetCurrentThreadId())
            continue;
        auto* copy = FindWidgetCopy(window);
        if (copy && copy->root == root && !RemoveWidgetCopy(window))
            removed = false;
    }
    return removed;
}
LRESULT CALLBACK CopyWindowProc(HWND window,
                                UINT message,
                                WPARAM wParam,
                                LPARAM lParam,
                                UINT_PTR,
                                DWORD_PTR data) {
    auto* copy = reinterpret_cast<SecondaryWidget*>(data);
    try {
        if (message == WM_NCDESTROY) {
            // The HWND is still usable here. Make one bounded owner-thread
            // retry before its properties and dispatch route disappear.
            if (!RemoveWidgetCopy(window) && !RemoveWidgetCopy(window)) {
                // Native destruction removes its timer/subclass automatically.
                copy->timerRegistered = copy->subclassRegistered = false;
                // Transfer ownership once, before the property disappears.
                RetireDeadCopyWindow(window);
                RemovePropW(window, kCopyProperty);
                Wh_Log(L"Secondary XAML cleanup deferred to its owner thread");
            }
            RequestWidgetCopySync();
        } else if (message == WM_TIMER && wParam == kCopySubclass) {
            if (!g_unloading && !copy->cleanupPending) {
                {
                    std::lock_guard lock(g_presentationMutex);
                    copy->model = g_presentation;
                }
                UpdateSecondaryWidget(*copy, true);
            }
            return 0;
        } else if (message == CopyUpdateMessage()) {
            copy->queued = false;
            if (!g_unloading)
                UpdateSecondaryWidget(*copy, false);
        } else if (message == WM_DISPLAYCHANGE ||
                   (message == WM_SETTINGCHANGE && wParam == SPI_SETWORKAREA)) {
            RequestWidgetCopySync();
        } else if (message == WM_THEMECHANGED || message == WM_SYSCOLORCHANGE ||
                   message == WM_SETTINGCHANGE) {
            copy->styled = false;
            QueueCopyUpdate(window);
        }
    } catch (...) {
        Wh_Log(L"Secondary taskbar update failed: %08X",
               static_cast<unsigned>(winrt::to_hresult()));
    }
    return DefSubclassProc(window, message, wParam, lParam);
}
std::unique_ptr<SecondaryWidget> CreateSecondaryWidget(HWND window, Grid root) {
    auto copy = std::make_unique<SecondaryWidget>();
    copy->window = window;
    copy->root = root;
    copy->repeater = FindDirectChildByName(root, L"TaskbarFrameRepeater");
    copy->view = CreateWidgetElements(root);
    copy->view.host.Visibility(Visibility::Collapsed);
    return copy;
}
SecondaryWidget* AttachSecondaryWidget(HWND window, Grid root) {
    // Inspect only this owner thread's tree. A fallback primary can already
    // occupy this root before its native taskbar window has been identified.
    if (FindDirectChildByName(root, kWidgetName))
        return nullptr;
    auto created = CreateSecondaryWidget(window, root);
    if (!SetPropW(window, kCopyProperty, created.get())) {
        DetachSecondaryWidget(*created);
        return nullptr;
    }
    if (!SetWindowSubclass(window, CopyWindowProc, kCopySubclass,
                           reinterpret_cast<DWORD_PTR>(created.get()))) {
        RemovePropW(window, kCopyProperty);
        DetachSecondaryWidget(*created);
        return nullptr;
    }
    auto* copy = created.release();
    copy->subclassRegistered = true;
    try {
        {
            std::lock_guard lock(g_copyWindowsMutex);
            g_copyOwners.emplace(
                window, PendingCopyCleanup{GetCurrentThreadId(), copy});
            g_copyWindows.push_back(window);
        }
        RegisterWidgetBorderCallbacks(copy->view.host,
                                      copy->borderSubscriptions);
        copy->layoutToken = root.LayoutUpdated(
            [window](auto const&, auto const&) { QueueCopyUpdate(window); });
        copy->themeToken = copy->view.widget.ActualThemeChanged(
            [window](auto const&, auto const&) { QueueCopyUpdate(window); });
        copy->unloadedToken = copy->view.host.Unloaded(
            [](auto const&, auto const&) { RequestWidgetCopySync(); });
        // Consume shared samples and expire stale values without rediscovery.
        if (!SetTimer(window, kCopySubclass, 1000, nullptr))
            throw hresult_error(E_FAIL);
        copy->timerRegistered = true;
    } catch (...) {
        RemoveWidgetCopy(window);
        throw;
    }
    return copy;
}

struct SyncCopyContext {
    HWND window;
    std::shared_ptr<const ModSettings> settings;
    std::shared_ptr<const WidgetPresentation> model;
    bool remove = false;
    bool succeeded = false;
};
void SyncCopyOnOwner(void* value) {
    auto& context = *static_cast<SyncCopyContext*>(value);
    try {
        if (context.remove || g_unloading || !context.settings->allMonitors) {
            context.succeeded = RemoveWidgetCopy(context.window);
            return;
        }
        auto frame = FindTaskbarFrame(context.window);
        auto root =
            frame ? FindDirectChildByName(frame, L"RootGrid").try_as<Grid>()
                  : nullptr;
        auto* copy = FindWidgetCopy(context.window);
        uint32_t index = 0;
        if (copy && (copy->cleanupPending || copy->root != root || !root ||
                     !root.Children().IndexOf(copy->view.host, index))) {
            if (!RemoveWidgetCopy(context.window))
                return;
            copy = nullptr;
        }
        if (!root)
            return;
        if (!copy) {
            copy = AttachSecondaryWidget(context.window, root);
            if (!copy)
                return;
        }
        if (copy->settings != context.settings)
            copy->styled = false;
        copy->settings = context.settings;
        copy->model = context.model;
        UpdateSecondaryWidget(*copy, true);
        context.succeeded = SyncPanel(copy->panel, context.window,
                                      copy->view.host, *copy->settings);
    } catch (...) {
        Wh_Log(L"Secondary taskbar reconciliation failed: %08X",
               static_cast<unsigned>(winrt::to_hresult()));
    }
}
// WM_NCDESTROY clears the flag. Without it the window ended with its thread,
// where nothing is left to revoke.
bool CopyThreadEnded(const SecondaryWidget& copy) {
    return copy.subclassRegistered && !IsWindow(copy.window);
}
bool RetryPendingCopyCleanup() {
    std::vector<PendingCopyCleanup> pending;
    {
        std::lock_guard lock(g_copyWindowsMutex);
        pending = g_pendingCopyCleanup;
    }
    bool result = true;
    for (const auto& entry : pending) {
        struct Context {
            SecondaryWidget* copy;
            bool succeeded = false;
        } context{entry.copy};
        auto remove = [](void* value) {
            auto& context = *static_cast<Context*>(value);
            if (CopyThreadEnded(*context.copy)) {
                // The copy stays in memory with its elements.
                AbandonPanel(context.copy->panel);
                context.succeeded = true;
                return;
            }
            context.copy->timerRegistered = false;
            context.copy->subclassRegistered = false;
            if (DetachSecondaryWidget(*context.copy)) {
                delete context.copy;
                context.succeeded = true;
            }
        };
        if (entry.threadId == GetCurrentThreadId()) {
            remove(&context);
        } else {
            HWND ownerWindow = nullptr;
            EnumThreadWindows(
                entry.threadId,
                [](HWND window, LPARAM data) -> BOOL {
                    *reinterpret_cast<HWND*>(data) = window;
                    return FALSE;
                },
                reinterpret_cast<LPARAM>(&ownerWindow));
            if (ownerWindow)
                RunFromWindowThread(ownerWindow, remove, &context);
            else if (CopyThreadEnded(*entry.copy))
                remove(&context);
        }
        if (context.succeeded) {
            std::lock_guard lock(g_copyWindowsMutex);
            std::erase_if(g_pendingCopyCleanup, [&](const auto& item) {
                return item.copy == entry.copy;
            });
        } else {
            result = false;
        }
    }
    return result;
}

bool RemoveAllWidgetCopies() {
    bool result = RetryPendingCopyCleanup();
    for (HWND window : CopyWindows()) {
        if (!IsWindow(window) || !FindWidgetCopy(window)) {
            RetireDeadCopyWindow(window);
            continue;
        }
        SyncCopyContext context{window, {}, {}, true};
        if (!RunFromWindowThread(window, SyncCopyOnOwner, &context) ||
            !context.succeeded)
            result = false;
    }
    return RetryPendingCopyCleanup() && result;
}
bool SyncWidgetCopies() {
    auto settings = CurrentSettings();
    if (!settings->allMonitors || g_unloading)
        return RemoveAllWidgetCopies();
    // Loaded-frame fallback attaches the primary before its HWND is known.
    // Reconcile only after placement resolves it, including during retry
    // backoff.
    HWND primary = g_taskbarWindow.load();
    if (!primary) {
        RemoveAllWidgetCopies();
        return false;
    }
    std::shared_ptr<const WidgetPresentation> model;
    {
        std::lock_guard lock(g_presentationMutex);
        model = g_presentation;
    }
    if (!model)
        return false;
    bool result = RetryPendingCopyCleanup();
    std::vector<HWND> windows;
    if (!EnumWindows(
            [](HWND window, LPARAM data) -> BOOL {
                try {
                    if (IsCurrentProcessTaskbarWindow(window))
                        reinterpret_cast<std::vector<HWND>*>(data)->push_back(
                            window);
                    return TRUE;
                } catch (...) {
                    return FALSE;
                }
            },
            reinterpret_cast<LPARAM>(&windows)))
        return false;
    for (HWND window : CopyWindows()) {
        if (!IsWindow(window) || !FindWidgetCopy(window)) {
            RetireDeadCopyWindow(window);
            continue;
        }
        if (window == primary || std::find(windows.begin(), windows.end(),
                                           window) == windows.end()) {
            SyncCopyContext context{window, {}, {}, true};
            if (!RunFromWindowThread(window, SyncCopyOnOwner, &context) ||
                !context.succeeded)
                result = false;
        }
    }
    for (HWND window : windows) {
        if (window == primary)
            continue;
        SyncCopyContext context{window, settings, model};
        if (!RunFromWindowThread(window, SyncCopyOnOwner, &context) ||
            !context.succeeded) {
            Wh_Log(L"Secondary taskbar not ready: %p", window);
            result = false;
        }
    }
    return RetryPendingCopyCleanup() && result;
}

struct CopySyncState {
    uint64_t revision = 0;
    unsigned attempts = 0;
    SampleTime nextAttempt{};
};
CopySyncState g_copySyncState;
constexpr unsigned kMaximumCopySyncAttempts = 6;

void RefreshWidgetCopies() {
    auto revision = g_copySyncRevision.load();
    if (revision != g_copySyncState.revision) {
        g_copySyncState = {revision};
    }
    auto now = SampleTime::clock::now();
    if (g_copySyncState.attempts >= kMaximumCopySyncAttempts ||
        now < g_copySyncState.nextAttempt)
        return;
    ++g_copySyncState.attempts;
    if (SyncWidgetCopies()) {
        g_copySyncState.attempts = kMaximumCopySyncAttempts;
    } else {
        g_copySyncState.nextAttempt =
            now +
            std::chrono::milliseconds(250u << (g_copySyncState.attempts - 1));
    }
}

struct ApplyWidgetContext {
    HWND taskbarWindow = nullptr;
    FrameworkElement taskbarFrame{nullptr};
    bool succeeded = false;
};

void ApplyToTaskbarWindow(void* contextValue) {
    auto* context = reinterpret_cast<ApplyWidgetContext*>(contextValue);
    HWND taskbarWindow = context->taskbarWindow;
    if (!IsCurrentProcessTaskbarWindow(taskbarWindow)) {
        return;
    }

    try {
        FrameworkElement taskbarFrame = context->taskbarFrame;
        if (!taskbarFrame) {
            taskbarFrame = FindTaskbarFrame(taskbarWindow);
            if (!taskbarFrame) {
                Wh_Log(L"TaskbarFrame not found");
                return;
            }
        }
        if (!RemoveWidgetCopy(taskbarWindow))
            return;
        if (taskbarFrame && InjectWidget(taskbarFrame)) {
            RememberTaskbarWindow(taskbarWindow);
            RequestWidgetCopySync();
            context->succeeded = true;
        }
    } catch (...) {
        HRESULT error = winrt::to_hresult();
        Wh_Log(L"Applying widget failed: %08X",
               static_cast<unsigned>(error));
    }
}

bool ApplyWidgetToTaskbarWindow(
    HWND taskbarWindow,
    FrameworkElement taskbarFrame = nullptr) {
    ApplyWidgetContext context{taskbarWindow, taskbarFrame, false};
    return RunFromWindowThread(taskbarWindow, ApplyToTaskbarWindow,
                               &context) &&
           context.succeeded;
}

struct TaskbarProbeContext {
    HWND window = nullptr;
    bool ready = false;
};
void ProbeTaskbarWindow(void* value) {
    auto& context = *static_cast<TaskbarProbeContext*>(value);
    try {
        auto frame = FindTaskbarFrame(context.window);
        context.ready = frame && FindDirectChildByName(frame, L"RootGrid") != nullptr;
    } catch (...) {
        Wh_Log(L"Probing taskbar XAML failed: %08X", static_cast<unsigned>(winrt::to_hresult()));
    }
}
bool IsReadyTaskbarFrame(HWND window) {
    TaskbarProbeContext context{window};
    return RunFromWindowThread(window, ProbeTaskbarWindow, &context) && context.ready;
}

struct RemoveWidgetForMoveContext {
    bool succeeded = false;
};

void RemoveWidgetForMove(void* contextValue) {
    auto* context =
        reinterpret_cast<RemoveWidgetForMoveContext*>(contextValue);
    try {
        auto cpuHistory = g_cpuHistory;
        auto gpuHistory = g_gpuHistory;
        auto renderedSequence = g_lastRenderedMetricsSequence;
        context->succeeded = RemoveWidget();
        g_cpuHistory = std::move(cpuHistory);
        g_gpuHistory = std::move(gpuHistory);
        g_lastRenderedMetricsSequence = renderedSequence; // Do not replay the published queue.
    } catch (...) {
        HRESULT error = winrt::to_hresult();
        Wh_Log(L"Removing widget before monitor switch failed: %08X",
               static_cast<unsigned>(error));
    }
}

// Only its own thread can revoke a handler. While the mod is unloading, the
// ones that are left are dropped, too.
void DropLoadedRevokers() {
    std::lock_guard lock(g_loadedRevokersMutex);
    if (g_unloading) {
        g_loadedRevokers.reset();
    } else if (g_loadedRevokers) {
        g_loadedRevokers->remove_if([](const LoadedRevoker& loaded) {
            return loaded.threadId == GetCurrentThreadId();
        });
    }
}

struct RemoveTaskbarUiContext {
    bool succeeded = false;
};

void RemoveFromCurrentTaskbar(void* contextValue) {
    auto* context = reinterpret_cast<RemoveTaskbarUiContext*>(contextValue);
    bool succeeded = true;
    try {
        succeeded = RemoveWidget() && succeeded;
    } catch (...) {
        HRESULT error = winrt::to_hresult();
        Wh_Log(L"Removing widget failed: %08X",
               static_cast<unsigned>(error));
        succeeded = false;
    }
    succeeded = StopTimer() && succeeded;
    succeeded = RemoveTaskbarNotifications() && succeeded;
    try {
        DropLoadedRevokers();
    } catch (...) {
        HRESULT error = winrt::to_hresult();
        Wh_Log(L"Removing taskbar Loaded handlers failed: %08X",
               static_cast<unsigned>(error));
        succeeded = false;
    }
    if (succeeded) {
        g_taskbarWindow = nullptr;
        g_taskbarThreadId = 0;
        g_lastFailedPlacementTarget = nullptr;
        g_hasFailedPlacementTarget = false;
        g_nextPlacementRetry = {};
        g_placementFailures = 0;
        g_placementIsFallback = false;
        g_placementLocationUnknown = false;
        g_placementApplyPending = false;
        g_taskbarUiResourcesRegistered = false;
    }
    if (context) {
        context->succeeded = succeeded;
    }
}

// The thread of the last taskbar ended before anything could be removed there.
// Nothing runs on it any more, so any thread may forget what it left.
bool ForgetEndedTaskbarThread() {
    if (!TaskbarThreadEnded()) {
        return false;
    }
    RemoveWidget();
    g_notificationWindow = nullptr;
    g_taskbarWindow = nullptr;
    // A new taskbar can have stored its own thread already.
    if (!FindAnyWindowOnTaskbarThread(nullptr)) {
        g_taskbarThreadId = 0;
    }
    return true;
}

void ResetPlacementRetryState() {
    g_lastFailedPlacementTarget = nullptr;
    g_hasFailedPlacementTarget = false;
    g_nextPlacementRetry = {};
    g_placementFailures = 0;
}

uint32_t SchedulePlacementRetry(HWND targetWindow) {
    if (!g_hasFailedPlacementTarget ||
        targetWindow != g_lastFailedPlacementTarget) {
        g_lastFailedPlacementTarget = targetWindow;
        g_hasFailedPlacementTarget = true;
        g_placementFailures = 0;
    }

    if (g_placementFailures < 7) {
        g_placementFailures++;
    }
    uint32_t exponent = std::min(g_placementFailures - 1, 6u);
    uint32_t retrySeconds = std::min(1u << exponent, 60u);
    g_nextPlacementRetry =
        std::chrono::steady_clock::now() + std::chrono::seconds(retrySeconds);
    return retrySeconds;
}

void RecordPlacementFailure(HWND targetWindow) {
    uint32_t retrySeconds = SchedulePlacementRetry(targetWindow);
    // The backoff applies to the UI timer. The startup worker keeps its own
    // interval, so announce whichever attempt comes first.
    if (uint32_t workerSeconds = g_placementRetryWorkerSeconds) {
        retrySeconds = std::min(retrySeconds, workerSeconds);
    }
    Wh_Log(L"Taskbar placement failed; retrying in %u seconds", retrySeconds);
}

void RecordPlacementFallback(HWND targetWindow) {
    uint32_t retrySeconds = SchedulePlacementRetry(targetWindow);
    Wh_Log(L"Taskbar placement fell back; re-checking in %u seconds",
           retrySeconds);
}

void MarkPlacementForRetry(HWND requestedWindow) {
    g_placementIsFallback = true;
    RecordPlacementFailure(requestedWindow);
}

void CompletePlacement(HWND requestedWindow, HWND actualWindow) {
    g_placementApplyPending = false;
    g_placementLocationUnknown = false;
    if (requestedWindow == actualWindow) {
        g_placementIsFallback = false;
        ResetPlacementRetryState();
    } else {
        g_placementIsFallback = true;
        RecordPlacementFallback(requestedWindow);
    }
}

bool RefreshExistingWidget() {
    if (!g_widget) {
        return false;
    }

    ApplyWidgetSettings();
    if (!StartMetricsWorker()) {
        Wh_Log(L"Metrics worker unavailable");
    }
    EnsureTimer();
    UpdateWidgetText(true);
    RequestWidgetCopySync();
    RefreshWidgetCopies();
    return true;
}

bool ApplyLoadedFrameFallback(FrameworkElement fallbackFrame,
                              HWND logicalWindow) {
    if (!fallbackFrame) {
        return false;
    }

    Wh_Log(L"Taskbar XAML lookup unavailable; using the loaded frame directly");
    if (!InjectWidget(fallbackFrame)) {
        return false;
    }

    // On a multi-taskbar system the private XAML-root lookup is the only way to
    // map this frame to an HWND. Don't claim a monitor we couldn't identify;
    // keep the widget visible, mark its location unknown and retry with backoff.
    g_taskbarWindow = nullptr;
    RequestWidgetCopySync();
    g_taskbarThreadId = GetCurrentThreadId();
    g_placementLocationUnknown = true;
    Wh_Log(L"Monitor selection is unavailable for the direct-frame fallback");
    MarkPlacementForRetry(logicalWindow);
    return true;
}

struct ApplyOnTaskbarThreadContext {
    FrameworkElement fallbackFrame{nullptr};
    HWND requestedWindow = nullptr;
    bool refreshExistingWidget = true;
    bool succeeded = false;
};

void ApplyOnTaskbarUiThreadImpl(void* contextValue) {
    auto* context =
        reinterpret_cast<ApplyOnTaskbarThreadContext*>(contextValue);
    if (g_unloading) {
        return;
    }
    ForgetEndedTaskbarThread();
    if (WidgetXamlIsGone()) {
        return;  // This taskbar is closing.
    }
    // Keep a retry timer even before the first successful injection. All state
    // below is intentionally owned by Explorer's taskbar/XAML UI thread. A
    // thread without a taskbar gets no timer, because unloading could not reach
    // it there; the worker retries instead.
    EnsureTaskbarNotifications();
    if (g_notificationWindow) {
        EnsureTimer();
    } else if (!g_placementRetryWorkerRunning) {
        StartPlacementRetryWorker();
    }

    HWND requestedWindow = context->requestedWindow;
    if (!IsCurrentProcessTaskbarWindow(requestedWindow)) {
        requestedWindow = FindConfiguredTaskbarWindow();
    }
    if (!requestedWindow) {
        Wh_Log(L"Taskbar window not found");
        MarkPlacementForRetry(nullptr);
        return;
    }

    HWND currentWindow = g_taskbarWindow.load();
    if (g_placementLocationUnknown ||
        !IsCurrentProcessTaskbarWindow(currentWindow)) {
        currentWindow = nullptr;
    }
    if (currentWindow == requestedWindow && g_widget) {
        if (context->refreshExistingWidget) {
            RefreshExistingWidget();
        }
        CompletePlacement(requestedWindow, currentWindow);
        context->succeeded = true;
        return;
    }

    HWND targetWindow = requestedWindow;
    bool targetReady = IsReadyTaskbarFrame(targetWindow);
    if (!targetReady) {
        HWND primaryWindow = FindPrimaryTaskbarWindow();
        if (primaryWindow && primaryWindow != targetWindow) {
            bool primaryReady = IsReadyTaskbarFrame(primaryWindow);
            if (primaryReady) {
                Wh_Log(
                    L"Selected taskbar is not ready; using the primary taskbar");
                targetWindow = primaryWindow;
                targetReady = true;
            }
        }
    }

    if (!targetReady) {
        Wh_Log(L"No taskbar exposes a ready XAML root");
        if (ApplyLoadedFrameFallback(context->fallbackFrame, targetWindow)) {
            context->succeeded = true;
            return;
        }
        if (g_widget) {
            Wh_Log(L"Keeping the existing widget until taskbar placement recovers");
        }
        MarkPlacementForRetry(requestedWindow);
        return;
    }

    if (currentWindow == targetWindow && g_widget) {
        if (context->refreshExistingWidget) {
            RefreshExistingWidget();
        }
        CompletePlacement(requestedWindow, targetWindow);
        context->succeeded = true;
        return;
    }

    HWND removalWindow = currentWindow;
    if (!removalWindow && g_widget && g_taskbarThreadId.load()) {
        removalWindow = FindAnyWindowOnTaskbarThread(nullptr);
    }
    bool widgetRemovedForMove = false;
    if (removalWindow && g_widget && currentWindow != targetWindow) {
        RemoveWidgetForMoveContext removeContext;
        if (!RunFromWindowThread(removalWindow, RemoveWidgetForMove,
                                 &removeContext) ||
            !removeContext.succeeded) {
            Wh_Log(L"Removing widget from the previous monitor failed");
            MarkPlacementForRetry(requestedWindow);
            return;
        }
        widgetRemovedForMove = true;
    }

    if (ApplyWidgetToTaskbarWindow(targetWindow)) {
        CompletePlacement(requestedWindow, targetWindow);
        context->succeeded = true;
        return;
    }

    Wh_Log(L"Applying widget on taskbar thread failed");
    if (ApplyLoadedFrameFallback(context->fallbackFrame, requestedWindow)) {
        context->succeeded = true;
        return;
    }

    if (widgetRemovedForMove &&
        IsCurrentProcessTaskbarWindow(currentWindow)) {
        Wh_Log(L"Restoring widget on the previous taskbar");
        if (!ApplyWidgetToTaskbarWindow(currentWindow)) {
            Wh_Log(L"Restoring widget on the previous taskbar failed");
        }
    }
    MarkPlacementForRetry(requestedWindow);
}

void ApplyOnTaskbarUiThread(void* contextValue) {
    auto* context =
        reinterpret_cast<ApplyOnTaskbarThreadContext*>(contextValue);
    try {
        ApplyOnTaskbarUiThreadImpl(contextValue);
        if (context->succeeded) {
            g_placementApplyPending = false;
        }
    } catch (...) {
        HRESULT error = winrt::to_hresult();
        Wh_Log(L"Taskbar placement update failed: %08X",
               static_cast<unsigned>(error));
        MarkPlacementForRetry(nullptr);
    }
}

bool ApplyOnTaskbarThread(FrameworkElement fallbackFrame = nullptr,
                          bool refreshExistingWidget = true,
                          HWND requestedWindow = nullptr) {
    if (g_unloading) {
        return false;
    }

    g_placementApplyPending = true;
    constexpr int kMaximumDispatchAttempts = 3;
    for (int attempt = 0; attempt < kMaximumDispatchAttempts; attempt++) {
        DWORD attemptedThreadIds[3]{};
        size_t attemptedThreadCount = 0;
        HWND rememberedWindow = g_taskbarWindow.load();
        if (!IsCurrentProcessTaskbarWindow(rememberedWindow)) {
            rememberedWindow = nullptr;
        }
        HWND primaryWindow = FindPrimaryTaskbarWindow();
        HWND candidates[] = {
            primaryWindow, rememberedWindow,
            FindAnyWindowOnTaskbarThread(primaryWindow ? primaryWindow
                                                       : rememberedWindow)};
        for (size_t i = 0; i < std::size(candidates); i++) {
            HWND dispatchWindow = candidates[i];
            if (!dispatchWindow ||
                std::find(candidates, candidates + i, dispatchWindow) !=
                    candidates + i) {
                continue;
            }
            DWORD dispatchThreadId =
                GetWindowThreadProcessId(dispatchWindow, nullptr);
            if (!dispatchThreadId ||
                std::find(attemptedThreadIds,
                          attemptedThreadIds + attemptedThreadCount,
                          dispatchThreadId) !=
                    attemptedThreadIds + attemptedThreadCount) {
                continue;
            }
            attemptedThreadIds[attemptedThreadCount++] = dispatchThreadId;

            ApplyOnTaskbarThreadContext context{
                dispatchThreadId == GetCurrentThreadId() ? fallbackFrame : nullptr,
                requestedWindow, refreshExistingWidget, false};
            if (RunFromWindowThread(dispatchWindow, ApplyOnTaskbarUiThread,
                                    &context)) {
                return context.succeeded;
            }
        }
        if (attempt + 1 < kMaximumDispatchAttempts) {
            Sleep(25);
        }
    }
    Wh_Log(L"Taskbar UI thread is unavailable; placement remains pending");
    return false;
}

// The editor and its native windows are owned by one UI thread. Its geometry
// probes return plain data, never FrameworkElement references from another UI.
struct MoveHotkey {
    UINT modifiers = 0;
    UINT key = 0;
};
std::optional<MoveHotkey> ParseMoveHotkey(std::wstring text,
                                          std::wstring* reason = nullptr) {
    MoveHotkey result;
    if (text.empty()) {
        return result;
    }
    auto invalid = [&](const wchar_t* message) -> std::optional<MoveHotkey> {
        if (reason) {
            *reason = message;
        }
        return std::nullopt;
    };
    size_t begin = 0;
    while (begin <= text.size()) {
        size_t end = text.find(L'+', begin);
        auto part =
            text.substr(begin, end == std::wstring::npos ? end : end - begin);
        size_t first = part.find_first_not_of(L" \t"),
               last = part.find_last_not_of(L" \t");
        if (first == std::wstring::npos) {
            return invalid(L"Empty component in the combination");
        }
        part = ToLower(part.substr(first, last - first + 1));
        UINT modifier = part == L"ctrl"    ? MOD_CONTROL
                        : part == L"alt"   ? MOD_ALT
                        : part == L"shift" ? MOD_SHIFT
                        : part == L"win"   ? MOD_WIN
                                           : 0;
        if (modifier) {
            if (result.modifiers & modifier) {
                return invalid(L"Duplicate modifier");
            }
            result.modifiers |= modifier;
        } else {
            if (result.key) {
                return invalid(
                    L"Only one letter, digit or function key is allowed");
            }
            if (part.size() == 1 && ((part[0] >= L'a' && part[0] <= L'z') ||
                                     (part[0] >= L'0' && part[0] <= L'9'))) {
                result.key = static_cast<UINT>(std::towupper(part[0]));
            } else if (part.size() >= 2 && part[0] == L'f') {
                if (part.size() > 3 || part[1] < L'1' || part[1] > L'9' ||
                    (part.size() == 3 && (part[2] < L'0' || part[2] > L'9'))) {
                    return invalid(L"Function key must be F1-F24");
                }
                int number = part[1] - L'0';
                if (part.size() == 3) {
                    number = number * 10 + part[2] - L'0';
                }
                if (number > 24) {
                    return invalid(L"Function key must be F1-F24");
                }
                result.key = VK_F1 + number - 1;
            } else {
                return invalid(
                    L"Unsupported key or modifier; use Ctrl/Alt/Shift/Win and "
                    L"A-Z, 0-9 or F1-F24");
            }
        }
        if (end == std::wstring::npos) {
            break;
        }
        begin = end + 1;
    }
    return result.key ? std::optional<MoveHotkey>{result}
                      : invalid(L"The combination has no key");
}
struct PlacementProfiles {
    int monitor = 1;
    int offset = 10;
    std::wstring target;
    std::unordered_map<std::wstring, double> positions;
};
PlacementProfiles g_profiles;
std::mutex g_profilesMutex;
std::mutex g_monitorKeysMutex;
std::unordered_map<std::wstring, std::wstring> g_monitorKeys;
void InvalidateMonitorKeys() {
    std::lock_guard lock(g_monitorKeysMutex);
    g_monitorKeys.clear();
}
std::wstring SerializeProfiles(const PlacementProfiles& profiles) {
    // Portable Windhawk keeps this value in an INI file, which cannot hold a
    // line break. '|' does not occur in monitor device paths.
    std::wstring result = L"2|" + std::to_wstring(profiles.monitor) + L" " +
                          std::to_wstring(profiles.offset) + L"|" +
                          profiles.target + L"|";
    // Sorted output makes saves and corruption diagnostics reproducible.
    std::vector<std::pair<std::wstring, double>> ordered(
        profiles.positions.begin(), profiles.positions.end());
    std::sort(ordered.begin(), ordered.end());
    for (const auto& [key, fraction] : ordered) {
        char value[64];
        auto converted = std::to_chars(value, value + sizeof(value), fraction);
        if (converted.ec != std::errc{}) {
            continue;
        }
        result += key + L"\t" + std::wstring(value, converted.ptr) + L"|";
    }
    return result;
}
std::optional<PlacementProfiles> ParseProfiles(const std::wstring& text) {
    // Versions up to 1.9.1 wrote the same records with line breaks.
    const wchar_t recordEnd = text.starts_with(L"1\n") ? L'\n' : L'|';
    if (text.size() > 32767 ||
        (recordEnd == L'|' && !text.starts_with(L"2|"))) {
        return std::nullopt;
    }
    PlacementProfiles result;
    size_t second = text.find(recordEnd, 2),
           third = text.find(recordEnd, second + 1);
    if (second == std::wstring::npos || third == std::wstring::npos) {
        return std::nullopt;
    }
    auto wideBase = text.substr(2, second - 2);
    if (!std::all_of(wideBase.begin(), wideBase.end(),
                     [](wchar_t c) { return c < 128; })) {
        return std::nullopt;
    }
    std::string base(wideBase.begin(), wideBase.end());
    auto separator = base.find(' ');
    if (separator == std::string::npos) {
        return std::nullopt;
    }
    auto monitor =
        std::from_chars(base.data(), base.data() + separator, result.monitor);
    auto offset = std::from_chars(base.data() + separator + 1,
                                  base.data() + base.size(), result.offset);
    if (monitor.ec != std::errc{} || monitor.ptr != base.data() + separator ||
        offset.ec != std::errc{} || offset.ptr != base.data() + base.size() ||
        result.monitor < 1 || result.monitor > 32 || result.offset < 0) {
        return std::nullopt;
    }
    result.target = text.substr(second + 1, third - second - 1);
    if (result.target.size() > 1024 ||
        result.target.find(L'\t') != std::wstring::npos) {
        return std::nullopt;
    }
    for (size_t start = third + 1; start < text.size();) {
        size_t stop = text.find(recordEnd, start),
               tab = text.find(L'\t', start);
        if (stop == std::wstring::npos || tab == std::wstring::npos ||
            tab >= stop || tab == start) {
            return std::nullopt;
        }
        auto key = text.substr(start, tab - start);
        auto wide = text.substr(tab + 1, stop - tab - 1);
        if (key.size() > 1024 || wide.empty() || wide.size() > 64) {
            return std::nullopt;
        }
        if (!std::all_of(wide.begin(), wide.end(),
                         [](wchar_t c) { return c < 128; })) {
            return std::nullopt;
        }
        std::string narrow(wide.begin(), wide.end());
        double value = 0;
        auto parsed = std::from_chars(narrow.data(),
                                      narrow.data() + narrow.size(), value);
        if (parsed.ec != std::errc{} ||
            parsed.ptr != narrow.data() + narrow.size() ||
            !std::isfinite(value) || value < 0 || value > 1 ||
            result.positions.contains(key)) {
            return std::nullopt;
        }
        result.positions[key] = value;
        if (result.positions.size() > 32) {
            return std::nullopt;
        }
        start = stop + 1;
    }
    // A selected display can use Left offset after its dragged position is
    // cleared. Keep that target and the saved positions on other displays.
    return result;
}
PlacementProfiles PlacementProfilesSnapshot() {
    std::lock_guard lock(g_profilesMutex);
    return g_profiles;
}
void SetPlacementProfiles(PlacementProfiles profiles) {
    std::lock_guard lock(g_profilesMutex);
    g_profiles = std::move(profiles);
}
bool SavePlacementProfiles(const PlacementProfiles& profiles) {
    auto text = SerializeProfiles(profiles);
    if (text.size() > 32767) {
        Wh_Log(L"Saved widget positions exceed the local storage size limit");
        return false;
    }
    if (!Wh_SetStringValue(L"placement.v2", text.c_str())) {
        Wh_Log(L"Saving widget position to local storage failed");
        return false;
    }
    return true;
}
void LoadPlacementProfiles() {
    auto settings = CurrentSettings();
    PlacementProfiles profiles;
    profiles.monitor = settings->monitor;
    profiles.offset = settings->leftOffset;
    std::vector<wchar_t> buffer(32768);
    size_t length =
        Wh_GetStringValue(L"placement.v2", buffer.data(), buffer.size());
    if (length == 0) {
        // Nothing saved since the update from 1.9.1 or earlier. The old value
        // is never changed, so an older version still finds its positions.
        length =
            Wh_GetStringValue(L"placement.v1", buffer.data(), buffer.size());
    }
    if (length > 0 && length < buffer.size()) {
        if (auto parsed = ParseProfiles(buffer.data())) {
            profiles = std::move(*parsed);
        } else {
            Wh_Log(L"Ignoring invalid saved widget positions");
        }
    }
    SetPlacementProfiles(std::move(profiles));
}
std::wstring MonitorKey(HWND window) {
    if (!window) {
        return {};
    }
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(MonitorFromWindow(window, MONITOR_DEFAULTTONULL),
                         &info)) {
        return {};
    }
    {
        std::lock_guard lock(g_monitorKeysMutex);
        if (auto it = g_monitorKeys.find(info.szDevice);
            it != g_monitorKeys.end()) {
            return it->second;
        }
    }
    std::wstring key;
    // Device paths survive display renumbering; an HMONITOR or DISPLAY1 does
    // not.
    for (int attempt = 0; attempt < 3; ++attempt) {
        UINT32 pathsCount = 0, modesCount = 0;
        if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &pathsCount,
                                        &modesCount) != ERROR_SUCCESS) {
            break;
        }
        std::vector<DISPLAYCONFIG_PATH_INFO> paths(pathsCount);
        std::vector<DISPLAYCONFIG_MODE_INFO> modes(modesCount);
        LONG status =
            QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &pathsCount, paths.data(),
                               &modesCount, modes.data(), nullptr);
        if (status == ERROR_INSUFFICIENT_BUFFER) {
            continue;
        }
        if (status != ERROR_SUCCESS) {
            break;
        }
        for (UINT32 i = 0; i < pathsCount; ++i) {
            DISPLAYCONFIG_SOURCE_DEVICE_NAME source{};
            source.header = {DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME,
                             sizeof(source), paths[i].sourceInfo.adapterId,
                             paths[i].sourceInfo.id};
            if (DisplayConfigGetDeviceInfo(&source.header) != ERROR_SUCCESS ||
                _wcsicmp(source.viewGdiDeviceName, info.szDevice) != 0) {
                continue;
            }
            DISPLAYCONFIG_TARGET_DEVICE_NAME target{};
            target.header = {DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_NAME,
                             sizeof(target), paths[i].targetInfo.adapterId,
                             paths[i].targetInfo.id};
            if (DisplayConfigGetDeviceInfo(&target.header) == ERROR_SUCCESS) {
                auto candidate = ToLower(target.monitorDevicePath);
                if (!candidate.empty() && (key.empty() || candidate < key)) {
                    key = std::move(candidate);
                }
            }
        }
        break;
    }
    if (!key.empty()) {
        std::lock_guard lock(g_monitorKeysMutex);
        g_monitorKeys[info.szDevice] = key;
    }
    return key;
}
std::optional<HWND> DraggedTaskbarWindow() {
    auto profiles = PlacementProfilesSnapshot();
    if (profiles.target.empty()) {
        return std::nullopt;
    }
    for (const auto& monitor : EnumerateDisplayMonitors()) {
        if (HWND window = FindTaskbarWindowForMonitor(monitor.handle)) {
            if (MonitorKey(window) == profiles.target) {
                return window;
            }
        }
    }
    return std::optional<HWND>{nullptr};
}
std::optional<double> SavedTaskbarFraction(HWND window) {
    auto profiles = PlacementProfilesSnapshot();
    auto key = MonitorKey(window);
    if (auto it = profiles.positions.find(key);
        !key.empty() && it != profiles.positions.end()) {
        return it->second;
    }
    return std::nullopt;
}
double PreferredTaskbarLeft(HWND window,
                            double width,
                            const ModSettings& settings) {
    if (auto fraction = SavedTaskbarFraction(window)) {
        return *fraction * std::max(0.0, width - settings.width);
    }
    return settings.leftOffset;
}
bool ReconcileProfiles(PlacementProfiles& profiles,
                       const ModSettings& settings,
                       const std::wstring& currentKey) {
    bool changed = false;
    if (profiles.monitor != settings.monitor) {
        profiles.target.clear();
        profiles.monitor = settings.monitor;
        changed = true;
    }
    if (profiles.offset != settings.leftOffset) {
        if (!currentKey.empty()) {
            profiles.positions.erase(currentKey);
        }
        profiles.offset = settings.leftOffset;
        changed = true;
    }
    return changed;
}
void ReconcilePlacementSettings() {
    auto settings = CurrentSettings();
    auto profiles = PlacementProfilesSnapshot();
    std::wstring currentKey;
    if (profiles.offset != settings->leftOffset) {
        auto prospective = profiles;
        if (profiles.monitor != settings->monitor) {
            prospective.target.clear();
        }
        SetPlacementProfiles(std::move(prospective));
        currentKey = MonitorKey(FindConfiguredTaskbarWindow());
    }
    bool changed = ReconcileProfiles(profiles, *settings, currentKey);
    SetPlacementProfiles(profiles);
    if (changed) {
        SavePlacementProfiles(profiles);
    }
}

std::optional<PlacementProfiles> ConfirmPlacementPreference(
    PlacementProfiles next,
    const ModSettings& settings,
    const std::wstring& key,
    double left,
    double panelWidth,
    bool reset,
    double widgetWidth = 0) {
    if (reset) {
        next.target.clear();
        next.positions.clear();
    } else {
        if (key.empty() || !std::isfinite(left) || !std::isfinite(panelWidth) ||
            (!next.positions.contains(key) && next.positions.size() >= 32)) {
            return std::nullopt;
        }
        next.target = key;
        if (widgetWidth != 0 &&
            (!std::isfinite(widgetWidth) || widgetWidth <= 0 ||
             widgetWidth > panelWidth)) {
            return std::nullopt;
        }
        double span = std::max(
            0.0, panelWidth - (widgetWidth > 0 ? widgetWidth : settings.width));
        next.positions[key] = span > 0 ? std::clamp(left / span, 0.0, 1.0) : 0;
    }
    next.monitor = settings.monitor;
    next.offset = settings.leftOffset;
    return next;
}

struct TaskbarProjection {
    HWND window = nullptr;
    TaskbarGeometry geometry;
    POINT origin{};
    RECT panel{};
    double scale = 1.0;
    std::wstring key;
    bool reservationOnly = false;
    bool themePlaced = false;
};
struct ScopedPhysicalDpi {
    DPI_AWARENESS_CONTEXT previous = SetThreadDpiAwarenessContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    ~ScopedPhysicalDpi() {
        if (previous) {
            SetThreadDpiAwarenessContext(previous);
        }
    }
};
double ScreenPointToTaskbarX(const TaskbarProjection& projection, POINT point) {
    return (point.x - projection.origin.x) / projection.scale;
}
void ProbeTaskbarFrameGeometry(TaskbarProjection& probe,
                               FrameworkElement frame) {
    probe.geometry.ready = false;
    probe.reservationOnly = false;
    probe.themePlaced = false;
    if (!frame) {
        return;
    }
    auto root = FindDirectChildByName(frame, L"RootGrid");
    if (!root) {
        return;
    }
    auto repeater = FindDirectChildByName(root, L"TaskbarFrameRepeater");
    if (auto host = FindDirectChildByName(root, kWidgetName).try_as<Grid>()) {
        probe.themePlaced = ThemePlacesWidget(root.as<Grid>(), host);
    }
    bool current = probe.window == g_taskbarWindow.load();
    // Capture this on the taskbar's UI thread along with the geometry. The
    // editor thread must not read XAML or mutable reservation state directly.
    bool ownMargin = current && repeater && g_lastAppliedRepeaterMarginLeft &&
        std::abs(repeater.Margin().Left - *g_lastAppliedRepeaterMarginLeft) < .01;
    probe.reservationOnly = ownMargin && g_reservedMargin > 0 &&
                           g_dockReservationActive;
    probe.geometry =
        MeasureTaskbarGeometry(root, repeater, ownMargin ? g_reservedMargin : 0,
                               current ? CurrentGeometryCache() : nullptr);
    auto xaml = root.XamlRoot();
    if (!xaml || !probe.geometry.ready) {
        probe.geometry.ready = false;
        return;
    }
    probe.scale = xaml.RasterizationScale();
    if (!std::isfinite(probe.scale) || probe.scale <= 0) {
        probe.geometry.ready = false;
        return;
    }
    probe.origin = {0, 0};
    if (!ClientToScreen(probe.window, &probe.origin)) {
        probe.geometry.ready = false;
        return;
    }
    if (auto content = xaml.Content().try_as<UIElement>()) {
        auto point = root.TransformToVisual(content).TransformPoint({0, 0});
        auto insets = TaskbarContentInsets(root);
        point.X += static_cast<float>(insets.Left);
        point.Y += static_cast<float>(insets.Top);
        probe.origin.x += static_cast<LONG>(std::lround(point.X * probe.scale));
        probe.origin.y += static_cast<LONG>(std::lround(point.Y * probe.scale));
    }
    if (!GetWindowRect(probe.window, &probe.panel)) {
        probe.geometry.ready = false;
    }
}
void ProbeTaskbarGeometry(void* value) {
    auto& probe = *static_cast<TaskbarProjection*>(value);
    try {
        ScopedPhysicalDpi physicalCoordinates;
        ProbeTaskbarFrameGeometry(probe, FindTaskbarFrame(probe.window));
    } catch (...) {
        probe.geometry.ready = false;
    }
}
std::atomic<uint64_t> g_moveEpoch{0};
struct DragProjectionCache {
    TaskbarProjection projection;
    SampleTime measuredAt;
    uint64_t epoch;
};
std::optional<DragProjectionCache> g_dragProjectionCache;
TaskbarProjection ProjectTaskbar(HWND window, bool dragging = false) {
    auto now = SampleTime::clock::now();
    if (dragging && g_dragProjectionCache &&
        g_dragProjectionCache->projection.window == window &&
        g_dragProjectionCache->epoch == g_moveEpoch.load() &&
        now - g_dragProjectionCache->measuredAt <
            std::chrono::milliseconds(100)) {
        return g_dragProjectionCache->projection;
    }
    TaskbarProjection result;
    result.window = window;
    if (IsCurrentProcessTaskbarWindow(window) &&
        RunFromWindowThread(window, ProbeTaskbarGeometry, &result)) {
        result.key = MonitorKey(window);
    }
    // Cache value snapshots only; cross-taskbar XAML objects remain on their
    // owning thread. Timer/Enter paths always request a fresh projection.
    if (dragging && result.geometry.ready) {
        g_dragProjectionCache =
            DragProjectionCache{result, now, g_moveEpoch.load()};
    }
    return result;
}
struct PreviewText {
    std::wstring text, font;
    Rect bounds{};
    Color color{};
    double fontSize = 11;
    int weight = 400;
    bool right = false;
};
struct PreviewBar {
    Rect bounds{};
    Color color{};
    double fraction = 1;
};
struct PreviewGraph {
    Rect bounds{};
    Color color{};
    SparklineRuns runs;
};
struct WidgetPreviewFrame {
    uint64_t sequence = 0;
    bool ready = false, light = false, highContrast = false;
    double width = 410, height = kWidgetHeight;
    std::wstring configuredFont;
    int configuredFontSize = 0, configuredWidth = 0;
    WidgetFontMetrics fontMetrics;
    std::array<std::deque<HistorySample>, 2> histories;
    std::vector<PreviewText> texts;
    std::vector<PreviewBar> bars;
    std::vector<PreviewGraph> graphs;
};
Color PreviewBrushColor(Brush brush, double opacity, Color fallback) {
    if (auto solid = brush.try_as<SolidColorBrush>()) {
        fallback = solid.Color();
        opacity *= solid.Opacity();
    }
    fallback.A = static_cast<uint8_t>(
        std::lround(fallback.A * std::clamp(opacity, 0.0, 1.0)));
    return fallback;
}
struct CaptureWidgetPreviewContext {
    WidgetPreviewFrame frame;
    bool changed = false;
};
void CaptureWidgetPreview(void* value) {
    auto& context = *static_cast<CaptureWidgetPreviewContext*>(value);
    if (!g_widget) {
        return;
    }
    bool light = g_cachedWidgetTheme == ElementTheme::Light;
    auto settings = CurrentSettings();
    if (context.frame.ready &&
        context.frame.sequence == g_widgetVisualRevision &&
        context.frame.light == light &&
        context.frame.highContrast == g_cachedHighContrast &&
        context.frame.configuredFont == settings->fontFamily &&
        context.frame.configuredFontSize == settings->fontSize &&
        context.frame.configuredWidth == settings->width) {
        return;
    }
    WidgetPreviewFrame frame;
    frame.ready = true;
    frame.sequence = g_widgetVisualRevision;
    frame.light = light;
    frame.highContrast = g_cachedHighContrast;
    frame.configuredFont = settings->fontFamily;
    frame.configuredFontSize = settings->fontSize;
    frame.configuredWidth = settings->width;
    frame.fontMetrics = MeasureWidgetFont(*settings);
    frame.histories = {g_cpuHistory, g_gpuHistory};
    Color fallback = light ? Color{255, 25, 25, 25} : Color{255, 238, 238, 238};
    if (frame.highContrast) {
        fallback = ColorFromColorRef(GetSysColor(COLOR_WINDOWTEXT));
    }
    // Snapshot every logical field, even when the source layout hides it.
    // Destination geometry, not source coordinates, determines its bounds.
    for (TextBlock text :
         {g_cpuLabel, g_cpuUsageText, g_cpuTempText, g_ramLabel,
          g_ramPercentText, g_ramCapacityText, g_gpuLabel, g_gpuUsageText,
          g_gpuTempText, g_vramLabel, g_vramPercentText, g_vramCapacityText,
          g_netDownLabel, g_netDownText, g_netUpLabel, g_netUpText}) {
        auto label = text.Text();
        frame.texts.push_back(
            {std::wstring(label.begin(), label.end()),
             settings->fontFamily,
             {},
             PreviewBrushColor(text.Foreground(), text.Opacity(), fallback),
             static_cast<double>(settings->fontSize),
             text.FontWeight().Weight,
             text.TextAlignment() == TextAlignment::Right});
    }
    for (auto graph : {g_cpuGraph, g_gpuGraph}) {
        frame.graphs.push_back(
            {{},
             PreviewBrushColor(graph.Stroke(), graph.Opacity(),
                               Color{255, 120, 168, 255}),
             {}});
    }
    for (auto bar : {g_ramTrack, g_ramFill, g_vramTrack, g_vramFill}) {
        frame.bars.push_back(
            {{},
             PreviewBrushColor(bar.Fill(), bar.Opacity(),
                               Color{255, 120, 168, 255}),
             g_memoryBarWidth > 0
                 ? std::clamp(bar.Width() / g_memoryBarWidth, 0.0, 1.0)
                 : 0});
    }
    context.frame = std::move(frame);
    context.changed = true;
}
void ArrangeWidgetPreview(WidgetPreviewFrame& frame,
                          const WidgetLayout& layout,
                          const ModSettings& settings) {
    frame.width = layout.width;
    frame.height = layout.height;
    for (size_t i = 0; i < frame.texts.size(); ++i) {
        frame.texts[i].bounds = i < layout.cells.size()
                                    ? layout.cells[i]
                                    : layout.netCells[i - layout.cells.size()];
    }
    auto now = SampleTime::clock::now();
    for (size_t i = 0; i < frame.graphs.size(); ++i) {
        auto& graph = frame.graphs[i];
        graph.bounds = layout.graphs[i];
        graph.runs = layout.graphVisible[i]
                         ? BuildSparklineRuns(
                               frame.histories[i], settings.historySeconds,
                               settings.updateInterval, graph.bounds.Width,
                               graph.bounds.Height, now)
                         : SparklineRuns{};
    }
    for (size_t i = 0; i < frame.bars.size(); ++i) {
        auto& bar = frame.bars[i];
        bar.bounds = layout.bars[i / 2];
        bar.bounds.Width *= static_cast<float>(bar.fraction);
    }
}
bool OnPreviewSourceThread(HWND source,
                           RunFromWindowThreadProc callback,
                           void* context) {
    if (GetCurrentThreadId() == g_taskbarThreadId.load()) {
        callback(context);
        return true;
    }
    return source && RunFromWindowThread(source, callback, context);
}
struct SourceWidgetOpacityContext {
    HWND source;
    bool hide;
    double original = 1;
    bool changed = false;
};
void SetSourceWidgetOpacity(void* value) {
    auto& context = *static_cast<SourceWidgetOpacityContext*>(value);
    if (!g_widgetHost || WidgetXamlIsGone() ||
        g_taskbarWindow.load() != context.source) {
        return;
    }
    if (context.hide) {
        context.original = g_widgetHost.Opacity();
        g_widgetHost.Opacity(0);
        context.changed = true;
    } else if (g_widgetHost.Opacity() == 0) {
        g_widgetHost.Opacity(context.original);
    }
}
struct PreviewSurface {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ previous = nullptr;
    uint32_t* pixels = nullptr;
    int width = 0, height = 0;
    ~PreviewSurface() {
        if (dc && previous) {
            SelectObject(dc, previous);
        }
        if (bitmap) {
            DeleteObject(bitmap);
        }
        if (dc) {
            DeleteDC(dc);
        }
    }
    bool Resize(int w, int h) {
        if (w == width && h == height && bitmap) {
            return true;
        }
        if (!dc) {
            dc = CreateCompatibleDC(nullptr);
        }
        if (!dc) {
            return false;
        }
        if (previous) {
            SelectObject(dc, previous);
            previous = nullptr;
        }
        if (bitmap) {
            DeleteObject(bitmap);
            bitmap = nullptr;
        }
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = w;
        info.bmiHeader.biHeight = -h;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        void* data = nullptr;
        bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &data, nullptr, 0);
        if (!bitmap) {
            return false;
        }
        pixels = static_cast<uint32_t*>(data);
        previous = SelectObject(dc, bitmap);
        width = w;
        height = h;
        return true;
    }
};
ULONG_PTR g_previewGraphicsToken = 0;
bool EnsurePreviewGraphics() {
    if (g_previewGraphicsToken) {
        return true;
    }
    Gdiplus::GdiplusStartupInput input;
    return Gdiplus::GdiplusStartup(&g_previewGraphicsToken, &input, nullptr) ==
           Gdiplus::Ok;
}
void StopPreviewGraphics() {
    if (g_previewGraphicsToken) {
        Gdiplus::GdiplusShutdown(g_previewGraphicsToken);
        g_previewGraphicsToken = 0;
    }
}
struct MoveEditorState {
    HWND window = nullptr;
    HWND previousForeground = nullptr;
    bool dragging = false;
    bool reset = false;
    bool pointerOutside = false;
    bool hovered = false, sourceHidden = false, dirty = true, closing = false;
    HWND source = nullptr;
    double sourceOpacity = 1;
    WidgetPreviewFrame visual;
    std::shared_ptr<PreviewSurface> surface;
    RECT renderedBody{}, renderedContent{};
    double renderedDpi = 0;
    std::optional<WidgetLayout> renderedLayout;
    double grabFraction = 0.5;
    double preferredLeft = 0;
    TaskbarProjection target;
    TaskbarPlacement candidate;
    std::chrono::steady_clock::time_point lastProbe{};
};
// WM_DESTROY releases GDI resources explicitly on the editor thread. Avoid a
// implicit GDI teardown under the loader lock when Explorer exits with a
// preview open.
[[clang::no_destroy]] std::shared_ptr<MoveEditorState> g_moveEditor;
std::atomic<HWND> g_moveEditorWindow{nullptr};
std::atomic<bool> g_moveCommitting{false};
constexpr wchar_t kMoveWindowClass[] =
    L"WindhawkTaskbarSystemInfoMove_" WH_MOD_ID;
constexpr wchar_t kPlacementWindowClass[] =
    L"WindhawkTaskbarSystemInfoPlacement_" WH_MOD_ID;
constexpr UINT kGeometryMessage = WM_APP + 190;
constexpr int kMoveHotkeyId = 190;
HMODULE PlacementModule() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<PCWSTR>(&PlacementModule), &module);
    return module;
}
struct MovePreviewLayout {
    RECT bounds{}, body{}, content{};
    double contentScale = 1;
    WidgetLayout widget;
};
MovePreviewLayout ResolveMovePreviewLayout(const MoveEditorState& editor,
                                           RECT display) {
    const auto& target = editor.target;
    double width = editor.candidate.width > 0 ? editor.candidate.width
                                              : CurrentSettings()->width;
    double left = editor.candidate.width > 0 ? editor.candidate.left
                                             : editor.preferredLeft;
    if (!editor.candidate.width) {
        left =
            std::clamp(left, 0.0, std::max(0.0, target.geometry.width - width));
    }
    LONG x =
        target.origin.x + static_cast<LONG>(std::lround(left * target.scale));
    LONG w = static_cast<LONG>(std::lround(width * target.scale));
    auto settings = CurrentSettings();
    double heightLimit =
        target.geometry.height > 0 ? target.geometry.height : kWidgetHeight;
    // Candidate placement already accounts for controls and reservation.
    // Resolve its exact available span through the shared layout policy.
    TaskbarGeometry span{width + 2 * kTaskbarClearance, heightLimit, {}, true};
    auto resolved = ResolveWidgetPlacement(
        *settings, span, {kTaskbarClearance, kTaskbarClearance},
        editor.visual.fontMetrics, false);
    auto shape =
        resolved.placement.width > 0
            ? resolved.layout
            : BuildWidgetLayout(*settings, editor.visual.fontMetrics,
                                settings->preferredLayout, kWidgetHeight);
    double sourceWidth = shape.width;
    double downScale =
        std::min({1.0, width / sourceWidth, heightLimit / shape.height});
    LONG h = std::max<LONG>(1, static_cast<LONG>(std::lround(
                                   shape.height * downScale * target.scale)));
    LONG y = target.origin.y +
             std::max<LONG>(0, static_cast<LONG>(std::lround(
                                   target.geometry.height * target.scale)) -
                                   h) /
                 2;
    LONG padding =
        std::max<LONG>(1, static_cast<LONG>(std::lround(3 * target.scale)));
    LONG bodyLeft = std::max(display.left, x),
         bodyRight = std::min(display.right, x + w);
    LONG bodyTop = std::max(display.top, y - padding),
         bodyBottom = std::min(display.bottom, y + h + padding);
    LONG contentWidth =
        static_cast<LONG>(std::lround(sourceWidth * downScale * target.scale));
    MovePreviewLayout layout;
    layout.bounds = {bodyLeft, bodyTop, bodyRight, bodyBottom};
    layout.body = {0, 0, bodyRight - bodyLeft, bodyBottom - bodyTop};
    layout.content = {x - bodyLeft + (w - contentWidth) / 2, y - bodyTop,
                      x - bodyLeft + (w + contentWidth) / 2, y + h - bodyTop};
    layout.contentScale = downScale * target.scale;
    shape.scale = downScale;
    layout.widget = shape;
    return layout;
}
MovePreviewLayout CurrentMovePreviewLayout(const MoveEditorState& editor) {
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    GetMonitorInfoW(
        MonitorFromPoint(editor.target.origin, MONITOR_DEFAULTTONEAREST),
        &info);
    return ResolveMovePreviewLayout(editor, info.rcMonitor);
}
Gdiplus::Color NativePreviewColor(Color color) {
    return {color.A, color.R, color.G, color.B};
}
std::unique_ptr<Gdiplus::Font> MovePreviewFont(const PreviewText& text) {
    return CreateWidgetPreviewFont(text.font, text.fontSize, text.weight);
}
void RoundedPreviewPath(Gdiplus::GraphicsPath& path, RECT rect, float radius) {
    float x = rect.left + .5f, y = rect.top + .5f;
    float w = rect.right - rect.left - 1.f, h = rect.bottom - rect.top - 1.f;
    float d = std::min({radius * 2, w, h});
    path.AddArc(x, y, d, d, 180, 90);
    path.AddArc(x + w - d, y, d, d, 270, 90);
    path.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    path.AddArc(x, y + h - d, d, d, 90, 90);
    path.CloseFigure();
}
bool PaintMovePreviewSurface(MoveEditorState& editor,
                             const MovePreviewLayout& layout) {
    if (!EnsurePreviewGraphics()) {
        return false;
    }
    if (!editor.surface) {
        editor.surface = std::make_shared<PreviewSurface>();
    }
    auto& surface = *editor.surface;
    int width = layout.bounds.right - layout.bounds.left,
        height = layout.bounds.bottom - layout.bounds.top;
    if (surface.width != width || surface.height != height) {
        editor.dirty = true;
    }
    if (!EqualRect(&editor.renderedBody, &layout.body) ||
        !EqualRect(&editor.renderedContent, &layout.content) ||
        editor.renderedDpi != editor.target.scale) {
        editor.dirty = true;
    }
    if (!editor.renderedLayout ||
        !SameWidgetLayout(*editor.renderedLayout, layout.widget)) {
        editor.dirty = true;
    }
    if (!surface.Resize(width, height)) {
        return false;
    }
    if (!editor.dirty) {
        return true;
    }
    ArrangeWidgetPreview(editor.visual, layout.widget, *CurrentSettings());
    Gdiplus::Bitmap bitmap(width, height, width * 4, PixelFormat32bppPARGB,
                           reinterpret_cast<BYTE*>(surface.pixels));
    Gdiplus::Graphics graphics(&bitmap);
    graphics.Clear(Gdiplus::Color(0, 0, 0, 0));
    graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
    bool light = editor.visual.light, contrast = editor.visual.highContrast;
    bool valid = editor.candidate.width > 0;
    float dpi = static_cast<float>(editor.target.scale);
    Gdiplus::GraphicsPath body;
    RoundedPreviewPath(body, layout.body, 7 * dpi);
    if (editor.dragging && contrast) {
        Gdiplus::SolidBrush background(
            NativePreviewColor(ColorFromColorRef(GetSysColor(COLOR_WINDOW))));
        graphics.FillPath(&background, &body);
    } else if (editor.dragging) {
        int emphasis = 24;
        Gdiplus::LinearGradientBrush background(
            Gdiplus::Point(layout.body.left, layout.body.top),
            Gdiplus::Point(layout.body.left, layout.body.bottom),
            !valid  ? Gdiplus::Color(210, light ? 255 : 78, light ? 233 : 34,
                                     light ? 233 : 43)
            : light ? Gdiplus::Color(218 + emphasis, 253, 254, 255)
                    : Gdiplus::Color(166 + emphasis, 52, 62, 82),
            !valid  ? Gdiplus::Color(225, light ? 247 : 56, light ? 211 : 23,
                                     light ? 214 : 31)
            : light ? Gdiplus::Color(230 + emphasis, 230, 236, 245)
                    : Gdiplus::Color(190 + emphasis, 25, 31, 44));
        graphics.FillPath(&background, &body);
    } else {
        // A zero-alpha layered pixel lets clicks through before WM_NCHITTEST.
        // Keep the whole edit surface grabbable without a visible glass fill.
        Gdiplus::SolidBrush hitArea(Gdiplus::Color(1, 0, 0, 0));
        graphics.FillPath(&hitArea, &body);
    }
    auto border =
        !valid     ? Gdiplus::Color(255, 225, 83, 88)
        : contrast ? NativePreviewColor(
                         ColorFromColorRef(GetSysColor(COLOR_WINDOWTEXT)))
        : light    ? Gdiplus::Color(65, 82, 103, 139)
                   : Gdiplus::Color(editor.dragging ? 110 : 65, 220, 232, 255);
    Gdiplus::Pen edge(border, dpi);
    graphics.DrawPath(&edge, &body);
    auto saved = graphics.Save();
    graphics.TranslateTransform(static_cast<float>(layout.content.left),
                                static_cast<float>(layout.content.top));
    graphics.ScaleTransform(static_cast<float>(layout.contentScale),
                            static_cast<float>(layout.contentScale));
    graphics.SetClip(Gdiplus::RectF(0, 0,
                                    static_cast<float>(editor.visual.width),
                                    static_cast<float>(editor.visual.height)));
    for (const auto& bar : editor.visual.bars) {
        if (bar.bounds.Width <= 0 || bar.bounds.Height <= 0) {
            continue;
        }
        Gdiplus::SolidBrush brush(NativePreviewColor(bar.color));
        graphics.FillRectangle(&brush, bar.bounds.X, bar.bounds.Y,
                               bar.bounds.Width, bar.bounds.Height);
    }
    for (const auto& graph : editor.visual.graphs) {
        Gdiplus::Pen pen(NativePreviewColor(graph.color), 1.25f);
        pen.SetStartCap(Gdiplus::LineCapRound);
        pen.SetEndCap(Gdiplus::LineCapRound);
        for (const auto& run : graph.runs) {
            std::vector<Gdiplus::PointF> points;
            for (const auto& point : run) {
                points.emplace_back(graph.bounds.X + point.x,
                                    graph.bounds.Y + point.y);
            }
            if (points.size() > 1) {
                graphics.DrawLines(&pen, points.data(),
                                   static_cast<int>(points.size()));
            }
        }
    }
    for (const auto& text : editor.visual.texts) {
        if (text.bounds.Width <= 0 || text.bounds.Height <= 0) {
            continue;
        }
        auto font = MovePreviewFont(text);
        Gdiplus::SolidBrush brush(NativePreviewColor(text.color));
        Gdiplus::StringFormat format(
            Gdiplus::StringFormat::GenericTypographic());
        format.SetFormatFlags(format.GetFormatFlags() |
                              Gdiplus::StringFormatFlagsNoWrap);
        format.SetAlignment(text.right ? Gdiplus::StringAlignmentFar
                                       : Gdiplus::StringAlignmentNear);
        format.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        format.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        Gdiplus::RectF bounds(text.bounds.X, text.bounds.Y, text.bounds.Width,
                              text.bounds.Height);
        graphics.DrawString(text.text.c_str(),
                            static_cast<int>(text.text.size()), font.get(),
                            bounds, &format, &brush);
    }
    graphics.Restore(saved);
    editor.renderedBody = layout.body;
    editor.renderedContent = layout.content;
    editor.renderedDpi = editor.target.scale;
    editor.renderedLayout = layout.widget;
    editor.dirty = false;
    return true;
}
void RefreshMovePreviewVisual() {
    auto session = g_moveEditor;
    if (!session || g_moveCommitting) {
        return;
    }
    CaptureWidgetPreviewContext capture{session->visual};
    if (OnPreviewSourceThread(session->source, CaptureWidgetPreview,
                              &capture) &&
        session == g_moveEditor && capture.changed) {
        session->visual = std::move(capture.frame);
        session->dirty = true;
    }
}
bool UploadMovePreviewSurface(HWND window,
                              const MovePreviewLayout& layout,
                              const PreviewSurface& surface) {
    POINT destination{layout.bounds.left, layout.bounds.top}, origin{};
    SIZE size{layout.bounds.right - layout.bounds.left,
              layout.bounds.bottom - layout.bounds.top};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    return UpdateLayeredWindow(window, nullptr, &destination, &size, surface.dc,
                               &origin, 0, &blend, ULW_ALPHA) != FALSE;
}
void RenderMovePreview() {
    auto session = g_moveEditor;
    if (!session || session->closing) {
        return;
    }
    auto layout = CurrentMovePreviewLayout(*session);
    if (!PaintMovePreviewSurface(*session, layout)) {
        Wh_Log(L"Cannot render the live move preview");
        CancelMoveEditor();
        return;
    }
    if (!UploadMovePreviewSurface(session->window, layout, *session->surface)) {
        Wh_Log(L"Updating live move preview failed: Win32 error %u",
               GetLastError());
        CancelMoveEditor();
        return;
    }
    ShowWindow(session->window, SW_SHOWNOACTIVATE);
}
void UpdateMoveCandidate(
    TaskbarProjection target,
    double left,
    std::optional<WidgetPointerAnchor> pointer = std::nullopt) {
    if (!g_moveEditor) {
        return;
    }
    auto settings = CurrentSettings();
    PreferredPosition preferred{left, g_moveEditor->candidate.left,
                                std::nullopt, pointer};
    auto resolved =
        target.key.empty() || target.themePlaced
            ? WidgetPlacement{}
            : ResolveWidgetPlacement(*settings, target.geometry, preferred,
                                     g_moveEditor->visual.fontMetrics, true,
                                     target.reservationOnly);
    auto candidate = resolved.placement;
    if (pointer && candidate.width > 0) {
        left = PreferredLeftForWidget(preferred, target.geometry,
                                      candidate.width, resolved.layout.width,
                                      resolved.layout.height);
    }
    if ((candidate.width > 0) != (g_moveEditor->candidate.width > 0)) {
        g_moveEditor->dirty = true;
    }
    g_moveEditor->target = std::move(target);
    g_moveEditor->preferredLeft = left;
    g_moveEditor->candidate = candidate;
    RenderMovePreview();
}
void UpdateMoveCandidate(HWND window, double left) {
    auto session = g_moveEditor;
    auto target = ProjectTaskbar(window);
    if (session && g_moveEditor == session) {
        UpdateMoveCandidate(std::move(target), left);
    }
}
void VerifyMovedWidget(void* value) {
    auto& fits = *static_cast<bool*>(value);
    if (!g_rootGrid || !g_widgetHost) {
        return;
    }
    for (int i = 0; i < 3; ++i) {
        g_rootGrid.UpdateLayout();
        ++g_layoutRevision;
        RefreshTaskbarPlacement();
    }
    g_rootGrid.UpdateLayout();
    auto geometry = MeasureTaskbarGeometry(g_rootGrid, g_taskItemsRepeater, 0,
                                           CurrentGeometryCache());
    fits = geometry.ready &&
           PlacementFits(geometry, {g_widgetHost.Margin().Left,
                                    g_widgetHost.Width(), 0}) &&
           (g_reservedMargin == 0 || ReservedControlsFit(geometry));
    if (fits) {
        auto settings = CurrentSettings();
        auto now = SampleTime::clock::now();
        UpdatePrimarySparklines(*settings, now);
    }
}
struct PreviewPlacementVerification {
    TaskbarPlacement expected;
    WidgetLayout layout;
    bool fits = false;
};
void VerifyPreviewedWidget(void* value) {
    auto& context = *static_cast<PreviewPlacementVerification*>(value);
    VerifyMovedWidget(&context.fits);
    context.fits =
        context.fits && g_widgetLayout &&
        SameWidgetLayout(*g_widgetLayout, context.layout) &&
        std::abs(g_widgetHost.Margin().Left - context.expected.left) <=
            kPlacementTolerance &&
        std::abs(g_widgetHost.Width() - context.expected.width) <=
            kPlacementTolerance &&
        std::abs(g_widgetLayout->scale - context.layout.scale) < 1e-6;
}

template <class Apply, class Verify, class Rollback>
bool CompleteMoveTransaction(const PlacementProfiles& before,
                             const PlacementProfiles& next,
                             uint64_t epoch,
                             Apply apply,
                             Verify verify,
                             Rollback rollback) {
    g_moveCommitting = true;
    struct Guard {
        ~Guard() { g_moveCommitting = false; }
    } guard;
    bool saved = false;
    try {
        SetPlacementProfiles(next);
        if (apply() && verify() && epoch == g_moveEpoch.load()) {
            saved = SavePlacementProfiles(next);
            if (saved && epoch == g_moveEpoch.load()) {
                return true;
            }
        }
    } catch (...) {
        Wh_Log(L"Move transaction failed: %08X",
               static_cast<unsigned>(winrt::to_hresult()));
    }
    SetPlacementProfiles(before);
    if (!rollback()) {
        Wh_Log(
            L"Previous widget could not be restored immediately; placement "
            L"retry is pending");
    }
    if (saved) {
        SavePlacementProfiles(PlacementProfilesSnapshot());
    }
    return false;
}
bool CommitMoveEditor() {
    if (!g_moveEditor || !g_moveEditor->candidate.width) {
        return false;
    }
    auto epoch = g_moveEpoch.load();
    auto editor = *g_moveEditor;
    UpdateMoveCandidate(editor.target.window, editor.preferredLeft);
    if (!g_moveEditor || !g_moveEditor->candidate.width) {
        return false;
    }
    editor = *g_moveEditor;
    auto before = PlacementProfilesSnapshot();
    auto settings = CurrentSettings();
    auto confirmed = ConfirmPlacementPreference(
        before, *settings, editor.target.key, editor.candidate.left,
        editor.target.geometry.width, editor.reset, editor.candidate.width);
    if (!confirmed) {
        Wh_Log(
            L"Cannot save this display position (missing identity or "
            L"32-profile limit); reset with Home first");
        return false;
    }
    auto next = std::move(*confirmed);
    HWND previousWindow = g_taskbarWindow.load();
    bool succeeded = CompleteMoveTransaction(
        before, next, epoch,
        [&] {
            return ApplyOnTaskbarThread(nullptr, true, editor.target.window);
        },
        [&] {
            PreviewPlacementVerification verification{
                editor.candidate,
                ResolveMovePreviewLayout(editor, editor.target.panel).widget};
            if (g_taskbarWindow.load() == editor.target.window) {
                RunFromWindowThread(editor.target.window, VerifyPreviewedWidget,
                                    &verification);
            }
            return verification.fits;
        },
        [&] {
            ReconcilePlacementSettings();
            return ApplyOnTaskbarThread(nullptr, true,
                                        epoch == g_moveEpoch.load()
                                            ? previousWindow
                                            : FindConfiguredTaskbarWindow());
        });
    if (!succeeded) {
        Wh_Log(
            L"Move could not be applied; restored the preceding position "
            L"preference");
        if (epoch != g_moveEpoch.load()) {
            CancelMoveEditor();
        } else if (g_moveEditor && g_moveEditor->sourceHidden) {
            SourceWidgetOpacityContext opacity{g_moveEditor->source, true};
            OnPreviewSourceThread(opacity.source, SetSourceWidgetOpacity,
                                  &opacity);
        }
    }
    return succeeded;
}
void CancelMoveEditor() {
    ++g_moveEpoch;
    if (g_moveCommitting) {
        return;
    }
    if (HWND window = g_moveEditorWindow.load()) {
        SendMessageW(window, WM_CLOSE, 0, 0);
    }
}
void UpdateDraggedCandidate(bool finalPoint = false) {
    auto session = g_moveEditor;
    if (!session || !session->dragging) {
        return;
    }
    auto now = std::chrono::steady_clock::now();
    if (!finalPoint &&
        now - session->lastProbe < std::chrono::milliseconds(16)) {
        return;
    }
    session->lastProbe = now;
    POINT point;
    if (!GetPhysicalCursorPos(&point)) {
        return;
    }
    HWND target = FindTaskbarWindowForMonitor(
        MonitorFromPoint(point, MONITOR_DEFAULTTONULL));
    RECT bounds{};
    if (!target || !GetWindowRect(target, &bounds) ||
        !PtInRect(&bounds, point)) {
        session->pointerOutside = true;
        session->candidate = {};
        session->dirty = true;
        RenderMovePreview();
        return;
    }
    session->pointerOutside = false;
    auto projection = ProjectTaskbar(target, true);
    if (g_moveEditor != session) {
        return;
    }
    WidgetPointerAnchor pointer{ScreenPointToTaskbarX(projection, point),
                                session->grabFraction};
    UpdateMoveCandidate(std::move(projection), session->preferredLeft, pointer);
}
LRESULT CALLBACK MoveEditorProc(HWND window,
                                UINT message,
                                WPARAM wParam,
                                LPARAM lParam) {
    try {
        ScopedPhysicalDpi physicalCoordinates;
        if (message == WM_CLOSE) {
            DestroyWindow(window);
            return 0;
        }
        if (message == WM_DESTROY) {
            auto closing = g_moveEditor;
            if (closing) {
                closing->closing = true;
            }
            HWND previous =
                g_moveEditor ? g_moveEditor->previousForeground : nullptr;
            bool restoreFocus = GetForegroundWindow() == window;
            if (GetCapture() == window) {
                ReleaseCapture();
            }
            KillTimer(window, 1);
            g_moveEditorWindow = nullptr;
            if (closing && closing->sourceHidden) {
                SourceWidgetOpacityContext opacity{closing->source, false,
                                                   closing->sourceOpacity};
                OnPreviewSourceThread(opacity.source, SetSourceWidgetOpacity,
                                      &opacity);
            }
            g_moveEditor.reset();
            // Cancellation may be requested from another thread. Release the
            // value cache here, on the editor's owning thread.
            g_dragProjectionCache.reset();
            StopPreviewGraphics();
            if (restoreFocus && IsWindow(previous)) {
                SetForegroundWindow(previous);
            }
            return 0;
        }
        if (!g_moveEditor) {
            return DefWindowProcW(window, message, wParam, lParam);
        }
        if (WidgetXamlIsGone()) {
            // Destroying the window sends it more messages.
            if (std::exchange(g_moveEditor->closing, true)) {
                return DefWindowProcW(window, message, wParam, lParam);
            }
            DestroyWindow(window);
            return 0;
        }
        auto editorOwner = g_moveEditor;
        auto& editor = *editorOwner;
        if (message == WM_ERASEBKGND) {
            return 1;
        }
        if (message == WM_SETCURSOR && LOWORD(lParam) == HTCLIENT) {
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            return TRUE;
        }
        if (message == WM_NCHITTEST) {
            POINT point{static_cast<short>(LOWORD(lParam)),
                        static_cast<short>(HIWORD(lParam))};
            ScreenToClient(window, &point);
            auto layout = CurrentMovePreviewLayout(editor);
            return PtInRect(&layout.body, point) ? HTCLIENT : HTTRANSPARENT;
        }
        if (message == WM_LBUTTONDOWN) {
            auto layout = CurrentMovePreviewLayout(editor);
            // Preserve clicks in the Viewbox's centered side margins too.
            // Placement bounds the held offset if the destination has no
            // margin.
            editor.grabFraction =
                static_cast<double>(static_cast<short>(LOWORD(lParam)) -
                                    layout.content.left) /
                std::max<LONG>(1, layout.content.right - layout.content.left);
            editor.dragging = true;
            editor.reset = false;
            editor.dirty = true;
            SetCapture(window);
            RenderMovePreview();
            return 0;
        }
        if (message == WM_LBUTTONUP || message == WM_CAPTURECHANGED) {
            if (message == WM_LBUTTONUP) {
                UpdateDraggedCandidate(true);
            }
            editor.dragging = false;
            editor.dirty = true;
            if (GetCapture() == window) {
                ReleaseCapture();
            }
            RenderMovePreview();
            return 0;
        }
        if (message == WM_MOUSEMOVE) {
            if (!editor.hovered) {
                editor.hovered = true;
                editor.dirty = true;
                TRACKMOUSEEVENT tracking{sizeof(tracking), TME_LEAVE, window,
                                         0};
                TrackMouseEvent(&tracking);
                RenderMovePreview();
            }
            if (editor.dragging) {
                UpdateDraggedCandidate();
            }
            return 0;
        }
        if (message == WM_MOUSELEAVE) {
            editor.hovered = false;
            editor.dirty = true;
            RenderMovePreview();
            return 0;
        }
        if (message == WM_TIMER && wParam == 1) {
            RefreshMovePreviewVisual();
            if (g_moveEditor != editorOwner) {
                return 0;
            }
            if (!editor.dragging && !editor.pointerOutside) {
                UpdateMoveCandidate(editor.target.window, editor.preferredLeft);
            } else if (editor.dirty) {
                RenderMovePreview();
            }
            return 0;
        }
        if (message == WM_KEYDOWN) {
            if (wParam == VK_ESCAPE) {
                DestroyWindow(window);
                return 0;
            }
            if (wParam == VK_RETURN) {
                if (CommitMoveEditor()) {
                    DestroyWindow(window);
                }
                return 0;
            }
            if (wParam == VK_HOME) {
                auto settings = CurrentSettings();
                auto monitors = EnumerateDisplayMonitors();
                HWND target =
                    settings->monitor <= static_cast<int>(monitors.size())
                        ? FindTaskbarWindowForMonitor(
                              monitors[settings->monitor - 1].handle)
                        : nullptr;
                if (!target) {
                    target = FindPrimaryTaskbarWindow();
                }
                editor.reset = true;
                editor.pointerOutside = false;
                editor.dirty = true;
                UpdateMoveCandidate(target, settings->leftOffset);
                return 0;
            }
        }
        if (message == WM_ACTIVATE && LOWORD(wParam) == WA_INACTIVE &&
            !g_moveCommitting) {
            DestroyWindow(window);
            return 0;
        }

    } catch (...) {
        Wh_Log(L"Move editor failed: %08X",
               static_cast<unsigned>(winrt::to_hresult()));
        DestroyWindow(window);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}
bool g_moveClassRegistered = false;
bool g_placementClassRegistered = false;
bool EnsurePlacementClass(const WNDCLASSW& cls, bool& registered) {
    if (registered) {
        return true;
    }
    if (!RegisterClassW(&cls)) {
        Wh_Log(L"Cannot register window class '%s': Win32 error %u",
               cls.lpszClassName, GetLastError());
        return false;  // An existing class may point into an unloaded mod
                       // image.
    }
    registered = true;
    return true;
}
void ReleasePlacementClass(PCWSTR name, bool& registered) {
    if (!registered) {
        return;
    }
    if (UnregisterClassW(name, PlacementModule())) {
        registered = false;
    } else {
        Wh_Log(L"Cannot unregister window class '%s': Win32 error %u", name,
               GetLastError());
    }
}
void BeginMoveEditor() {
    ScopedPhysicalDpi physicalCoordinates;
    if (g_moveEditorWindow) {
        CancelMoveEditor();
        return;
    }
    CloseOpenPanel();
    HWND target = g_taskbarWindow.load();
    if (!IsCurrentProcessTaskbarWindow(target)) {
        target = FindConfiguredTaskbarWindow();
    }
    auto projection = ProjectTaskbar(target);
    if (projection.themePlaced) {
        Wh_Log(L"Move editor unavailable: the theme controls widget placement");
        return;
    }
    if (!projection.geometry.ready || projection.key.empty()) {
        Wh_Log(
            L"Move editor unavailable: taskbar geometry or stable display "
            L"identity missing");
        return;
    }
    WNDCLASSW cls{};
    cls.hInstance = PlacementModule();
    cls.lpfnWndProc = MoveEditorProc;
    cls.lpszClassName = kMoveWindowClass;
    cls.hCursor = LoadCursorW(nullptr, IDC_HAND);
    if (!EnsurePlacementClass(cls, g_moveClassRegistered)) {
        return;
    }
    auto settings = CurrentSettings();
    MoveEditorState editor;
    editor.previousForeground = GetForegroundWindow();
    editor.source = target;
    editor.target = projection;
    editor.preferredLeft =
        PreferredTaskbarLeft(target, projection.geometry.width, *settings);
    g_moveEditor = std::make_shared<MoveEditorState>(std::move(editor));
    HWND window = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED, kMoveWindowClass,
        L"Taskbar System Info - Move", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
        cls.hInstance, nullptr);
    if (!window) {
        g_moveEditor.reset();
        return;
    }
    g_moveEditor->window = window;
    g_moveEditorWindow = window;
    RefreshMovePreviewVisual();
    auto initial = ResolveWidgetPlacement(
        *settings, projection.geometry,
        {g_moveEditor->preferredLeft, g_previousPlacementLeft.load(),
         SavedTaskbarFraction(target)},
        g_moveEditor->visual.fontMetrics, true, projection.reservationOnly);
    g_moveEditor->candidate = initial.placement;
    if (initial.placement.width > 0) {
        g_moveEditor->preferredLeft = initial.placement.left;
    }
    RenderMovePreview();
    if (!g_moveEditor) {
        return;
    }
    SourceWidgetOpacityContext opacity{target, true};
    if (OnPreviewSourceThread(target, SetSourceWidgetOpacity, &opacity) &&
        opacity.changed) {
        g_moveEditor->sourceHidden = true;
        g_moveEditor->sourceOpacity = opacity.original;
    }
    SetForegroundWindow(window);
    SetFocus(window);
    SetTimer(window, 1, 150, nullptr);
}
std::wstring g_registeredMoveHotkey;
bool g_hotkeyRegistered = false;
std::atomic<bool> g_hotkeyRefreshPending{false};
LRESULT CALLBACK PlacementControlProc(HWND window,
                                      UINT message,
                                      WPARAM wParam,
                                      LPARAM lParam) {
    if (WidgetXamlIsGone()) {
        return DefWindowProcW(window, message, wParam, lParam);
    }
    try {
        if (message == kGeometryMessage) {
            g_geometryQueued = false;
            if (!g_unloading && window == g_placementControlWindow) {
                RefreshTaskbarPlacement();
            }
            return 0;
        }
        if (message == WM_HOTKEY && wParam == kMoveHotkeyId && !g_unloading) {
            BeginMoveEditor();
            return 0;
        }
    } catch (...) {
        Wh_Log(L"Placement control failed: %08X",
               static_cast<unsigned>(winrt::to_hresult()));
        CancelMoveEditor();
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}
void QueueTaskbarPlacement() {
    if (!g_unloading && !g_geometryQueued && g_placementControlWindow) {
        g_geometryQueued = PostMessageW(g_placementControlWindow,
                                        kGeometryMessage, 0, 0) != FALSE;
    }
}
void EnsurePlacementControl(const ModSettings& settings) {
    if (!g_placementControlWindow) {
        WNDCLASSW cls{};
        cls.hInstance = PlacementModule();
        cls.lpfnWndProc = PlacementControlProc;
        cls.lpszClassName = kPlacementWindowClass;
        if (!EnsurePlacementClass(cls, g_placementClassRegistered)) {
            return;
        }
        g_placementControlWindow =
            CreateWindowExW(0, cls.lpszClassName, L"", 0, 0, 0, 0, 0,
                            HWND_MESSAGE, nullptr, cls.hInstance, nullptr);
        g_registeredMoveHotkey = L"\n";
    }
    if (!g_placementControlWindow) {
        return;
    }
    bool retryRegistration = g_hotkeyRefreshPending.exchange(false);
    if (!retryRegistration && g_registeredMoveHotkey == settings.moveHotkey) {
        return;
    }
    if (g_hotkeyRegistered) {
        UnregisterHotKey(g_placementControlWindow, kMoveHotkeyId);
    }
    g_hotkeyRegistered = false;
    g_registeredMoveHotkey = settings.moveHotkey;
    std::wstring reason;
    auto hotkey = ParseMoveHotkey(settings.moveHotkey, &reason);
    if (!hotkey) {
        Wh_Log(L"Invalid moveHotkey '%s': %s", settings.moveHotkey.c_str(),
               reason.c_str());
        return;
    }
    if (!hotkey->key) {
        return;
    }
    g_hotkeyRegistered =
        RegisterHotKey(g_placementControlWindow, kMoveHotkeyId,
                       hotkey->modifiers | MOD_NOREPEAT, hotkey->key) != FALSE;
    if (!g_hotkeyRegistered) {
        DWORD error = GetLastError();
        Wh_Log(L"Cannot register moveHotkey '%s': %s (Win32 error %u)",
               settings.moveHotkey.c_str(),
               error == ERROR_HOTKEY_ALREADY_REGISTERED
                   ? L"Combination is already registered"
                   : L"RegisterHotKey failed",
               error);
    }
}
void RemovePlacementControl() {
    if (!g_moveCommitting) {
        CancelMoveEditor();
    }
    if (g_moveEditorWindow && !IsWindow(g_moveEditorWindow)) {
        // The editor ended with its thread, without WM_DESTROY.
        g_moveEditorWindow = nullptr;
        g_moveEditor.reset();
        g_dragProjectionCache.reset();
    }
    if (g_placementControlWindow) {
        if (g_hotkeyRegistered) {
            UnregisterHotKey(g_placementControlWindow, kMoveHotkeyId);
        }
        DestroyWindow(g_placementControlWindow);
        g_placementControlWindow = nullptr;
    }
    g_hotkeyRegistered = false;
    g_geometryQueued = false;
    g_registeredMoveHotkey.clear();
    if (!g_moveEditorWindow) {
        StopPreviewGraphics();
    }
    ReleasePlacementClass(kPlacementWindowClass, g_placementClassRegistered);
    if (!g_moveEditorWindow) {
        ReleasePlacementClass(kMoveWindowClass, g_moveClassRegistered);
    }
}

// ===================== Details panel =====================
// A view-only flyout opened by a click on the widget. Each widget owns one
// WidgetPanel on its taskbar's UI thread; only one of them is open at a time.

// ----- Panel text ------------------------------------------------------------
struct PanelString {
    PCWSTR en, uk;
};
struct PanelPlural {
    PCWSTR one, many, ukOne, ukFew, ukMany;
};
constexpr PanelString kPanelTitle{L"System details", L"Докладно про систему"};
constexpr PanelString kPanelResources{L"Resources", L"Ресурси"};
constexpr PanelString kPanelApps{L"Apps", L"Програми"};
constexpr PanelString kPanelCpu{L"CPU", L"Процесор"};
constexpr PanelString kPanelMemory{L"Memory", L"Пам'ять"};
constexpr PanelString kPanelDisk{L"Disk", L"Диск"};
constexpr PanelString kPanelGpu{L"GPU", L"Відеокарта"};
constexpr PanelString kPanelVram{L"GPU memory", L"Відеопам'ять"};
constexpr PanelString kPanelNetwork{L"Network", L"Мережа"};
constexpr PanelString kPanelTaskManager{L"Task Manager", L"Диспетчер задач"};
constexpr PanelString kPanelMove{L"Move", L"Перемістити"};
constexpr PanelString kPanelDegrees{L"%1 °C", L"%1 °C"};
constexpr PanelString kPanelWarm{L"Warm %1 °C", L"Тепло %1 °C"};
constexpr PanelString kPanelHot{L"Hot %1 °C", L"Гаряче %1 °C"};
constexpr PanelString kPanelHigh{L"High %1", L"Багато %1"};
constexpr PanelString kPanelFull{L"Almost full", L"Майже повна"};
constexpr PanelString kPanelNoSensor{L"Sensor not found",
                                     L"Датчик не знайдено"};
constexpr PanelString kPanelTopLoad{L"Busiest app: %1",
                                    L"Найбільше навантажує %1"};
constexpr PanelString kPanelTopMemory{L"Most memory: %1",
                                      L"Найбільше пам'яті займає %1"};
constexpr PanelString kPanelShare{L"%1 of the %2 load",
                                  L"%1 із %2 навантаження"};
// Apps can use different parts of the graphics card, so this is not a share.
constexpr PanelString kPanelGpuShare{L"%1, GPU in total %2",
                                     L"%1, відеокарта загалом %2"};
constexpr PanelString kPanelMemoryShare{L"%1 of %2 in use",
                                        L"%1 із %2 зайнятих"};
constexpr PanelString kPanelCpuIdle{L"The CPU is almost idle",
                                    L"Процесор майже вільний"};
constexpr PanelString kPanelGpuIdle{L"The GPU is almost idle",
                                    L"Відеокарта майже не зайнята"};
constexpr PanelString kPanelNoLeader{L"No single app stands out",
                                     L"Жодна програма не виділяється"};
constexpr PanelString kPanelInUse{L"%1 in use", L"Зайнято %1"};
constexpr PanelString kPanelVramUse{L"GPU memory: %1 of %2 GB",
                                    L"Відеопам'ять: %1 з %2 ГБ"};
constexpr PanelString kPanelFamily{L"%1 and all it started",
                                   L"%1 і все, що він запустив"};
constexpr PanelString kPanelAcross{L"%1 CPU, %2 memory, %3 GPU",
                                   L"%1 процесора, %2 пам'яті, %3 відеокарти"};
constexpr PanelString kPanelOfGb{L"%1 of %2 GB", L"%1 з %2 ГБ"};
constexpr PanelString kPanelMemoryTotal{L"%1 GB total, %2 GB free",
                                        L"Усього %1 ГБ, вільно %2 ГБ"};
constexpr PanelString kPanelPeak{L"Peak in a minute: %1",
                                 L"Пік за хвилину: %1"};
constexpr PanelString kPanelShortPeak{L"Peak: %1", L"Пік: %1"};
constexpr PanelString kPanelPeakPair{L"%1 and %2 °C", L"%1 і %2 °C"};
constexpr PanelString kPanelAbove{L"Above %1 °C for %2 s",
                                  L"Понад %1 °C уже %2 с"};
constexpr PanelString kPanelAboveLong{L"Above %1 °C for over a minute",
                                      L"Понад %1 °C довше хвилини"};
constexpr PanelString kPanelClock{L"%1, %2 GHz", L"%1, %2 ГГц"};
constexpr PanelString kPanelFan{L"%1, fan %2 rpm", L"%1, вентилятор %2 об/хв"};
constexpr PanelString kPanelTotal{L"Total, %", L"Усього, %"};
constexpr PanelString kPanelTemperatureLine{L"Temperature, °C",
                                            L"Температура, °C"};
constexpr PanelString kPanelMemoryLine{L"Memory in use, %",
                                       L"Зайнята пам'ять, %"};
constexpr PanelString kPanelDiskLine{L"Activity of disk %1, %",
                                     L"Активність диска %1, %"};
constexpr PanelString kPanelApp{L"App", L"Програма"};
constexpr PanelString kPanelTemperature{L"Temperature", L"Температура"};
constexpr PanelString kPanelActivity{L"Activity", L"Активність"};
constexpr PanelString kPanelAndSystem{L"%1 and the system", L"%1 і система"};
constexpr PanelString kPanelSystem{L"System", L"Система"};
constexpr PanelString kPanelFinished{L"Finished apps", L"Завершені програми"};
constexpr PanelString kPanelInterrupts{L"Device handling",
                                       L"Обслуговування пристроїв"};
constexpr PanelString kPanelShared{L"Windows and shared memory",
                                   L"Windows і спільна пам'ять"};
constexpr PanelString kPanelDiskSpeed{L"Write %1 MB/s, read %2 MB/s",
                                      L"Запис %1 МБ/с, читання %2 МБ/с"};
constexpr PanelString kPanelDiskBusy{L"Disk %1 is busy %2 of the time",
                                     L"Диск %1 зайнятий роботою %2 часу"};
constexpr PanelString kPanelFree{L"%1 of %2 GB free", L"вільно %1 із %2 ГБ"};
constexpr PanelString kPanelNone{L"none", L"немає"};
constexpr PanelString kPanelDiskLeader{
    L"Looks like %1 uses the disk most. ",
    L"Схоже, найбільше з диском працює %1. "};
constexpr PanelString kPanelDiskNote{
    L"Windows shows the exact speed of each app only to an administrator.",
    L"Точну швидкість по програмах Windows показує лише адміністратору."};
constexpr PanelString kPanelNoApps{L"The list of apps could not be read.",
                                   L"Не вдалося прочитати список програм."};
constexpr PanelString kPanelNoDrives{L"The drives could not be read.",
                                     L"Не вдалося прочитати диски."};
constexpr PanelString kPanelChosen{L"selected", L"вибрано"};
constexpr PanelString kPanelExpanded{L"expanded", L"розгорнуто"};
constexpr PanelString kPanelCollapsed{L"collapsed", L"згорнуто"};
constexpr PanelString kPanelMb{L"%1 MB", L"%1 МБ"};
constexpr PanelString kPanelGb{L"%1 GB", L"%1 ГБ"};
constexpr PanelString kPanelNetUnits[2][2] = {
    {{L"KB/s", L"КБ/с"}, {L"MB/s", L"МБ/с"}},
    {{L"Kbps", L"Кбіт/с"}, {L"Mbps", L"Мбіт/с"}}};
constexpr PanelPlural kPanelProcesses{L"%1 process", L"%1 processes",
                                      L"%1 процес", L"%1 процеси",
                                      L"%1 процесів"};
constexpr PanelPlural kPanelMoreApps{L"%1 more app", L"%1 more apps",
                                     L"Ще %1 програма", L"Ще %1 програми",
                                     L"Ще %1 програм"};

bool PanelInUkrainian() {
    return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_UKRAINIAN;
}
std::wstring PanelDecimalSeparator() {
    wchar_t text[8]{};
    return GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SDECIMAL, text,
                           static_cast<int>(std::size(text))) > 1
               ? text
               : L".";
}

// The language and number format of one panel.
struct PanelFormat {
    bool ukrainian = false;
    std::wstring decimal = L".";

    std::wstring operator()(PanelString text,
                            std::initializer_list<std::wstring> values = {})
        const {
        std::wstring result;
        for (PCWSTR c = ukrainian ? text.uk : text.en; *c; ++c) {
            size_t index = c[0] == L'%' ? static_cast<size_t>(c[1] - L'1') : 9;
            if (index < values.size()) {
                result += values.begin()[index];
                ++c;
            } else {
                result += *c;
            }
        }
        return result;
    }
    std::wstring Count(PanelPlural text, size_t count) const {
        size_t tens = count % 100, ones = count % 10;
        PCWSTR uk = ones == 1 && tens != 11                 ? text.ukOne
                    : ones >= 2 && ones <= 4 &&
                              (tens < 12 || tens > 14)      ? text.ukFew
                                                            : text.ukMany;
        return (*this)({count == 1 ? text.one : text.many, uk},
                       {std::to_wstring(count)});
    }
    std::wstring Number(double value, int decimals) const {
        auto text = FormatFixed(value, decimals);
        if (auto dot = text.find(L'.'); dot != std::wstring::npos)
            text.replace(dot, 1, decimal);
        return text;
    }
    std::wstring Percent(double value) const {
        return Number(value, std::llround(value * 10) == 0 ? 0 : 1) + L"%";
    }
    std::wstring Memory(double mb) const {
        return mb >= 1000 ? (*this)(kPanelGb, {Number(mb / 1024, 1)})
                          : (*this)(kPanelMb, {mb > 0 && mb < .5
                                                   ? L"<1"
                                                   : Number(mb, 0)});
    }
};

// ----- Panel tree ------------------------------------------------------------
// Every brush is a named resource: a theme change recolors it in place. The
// objects come from the XAML parser, so none of them carries code of this mod.
constexpr PCWSTR kPanelXaml = LR"(<Grid
xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation'
xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml' Width='598'>
<Grid.Resources>
<AcrylicBrush x:Key='Material' BackgroundSource='Backdrop' TintOpacity='0.94' TintLuminosityOpacity='0.94'/>
<SolidColorBrush x:Key='Edge'/><SolidColorBrush x:Key='Layer'/><SolidColorBrush x:Key='Divider'/>
<SolidColorBrush x:Key='Text1'/><SolidColorBrush x:Key='Text2'/>
<SolidColorBrush x:Key='Hover'/><SolidColorBrush x:Key='HoverEdge'/><SolidColorBrush x:Key='Selected'/>
<SolidColorBrush x:Key='Accent'/><SolidColorBrush x:Key='AppFill'/><SolidColorBrush x:Key='TotalFill'/>
<SolidColorBrush x:Key='Lines'/><SolidColorBrush x:Key='Thumb'/>
<SolidColorBrush x:Key='Warm'/><SolidColorBrush x:Key='Critical'/><SolidColorBrush x:Key='OnCritical'/>
<Style x:Key='Presenter' TargetType='FlyoutPresenter'>
<Setter Property='Background' Value='{StaticResource Material}'/>
<Setter Property='BorderBrush' Value='{StaticResource Edge}'/>
<Setter Property='BorderThickness' Value='1'/><Setter Property='CornerRadius' Value='8'/>
<Setter Property='Padding' Value='0'/><Setter Property='MinWidth' Value='0'/><Setter Property='MinHeight' Value='0'/>
<Setter Property='MaxWidth' Value='600'/><Setter Property='MaxHeight' Value='540'/>
<Setter Property='IsTabStop' Value='False'/>
<Setter Property='ScrollViewer.VerticalScrollMode' Value='Disabled'/>
<Setter Property='ScrollViewer.VerticalScrollBarVisibility' Value='Disabled'/>
<Setter Property='ScrollViewer.HorizontalScrollMode' Value='Disabled'/>
<Setter Property='ScrollViewer.HorizontalScrollBarVisibility' Value='Disabled'/>
</Style>
<Style x:Key='Small' TargetType='TextBlock'>
<Setter Property='FontFamily' Value='Segoe UI Variable Text, Segoe UI'/>
<Setter Property='FontSize' Value='12'/><Setter Property='LineHeight' Value='16'/>
<Setter Property='LineStackingStrategy' Value='BlockLineHeight'/>
<Setter Property='Foreground' Value='{StaticResource Text2}'/>
<Setter Property='TextWrapping' Value='NoWrap'/><Setter Property='TextTrimming' Value='CharacterEllipsis'/>
<Setter Property='VerticalAlignment' Value='Center'/>
<Setter Property='IsTextScaleFactorEnabled' Value='False'/>
<Setter Property='Typography.NumeralAlignment' Value='Tabular'/>
</Style>
<Style x:Key='Body' TargetType='TextBlock' BasedOn='{StaticResource Small}'>
<Setter Property='FontSize' Value='14'/><Setter Property='LineHeight' Value='20'/>
<Setter Property='Foreground' Value='{StaticResource Text1}'/>
</Style>
<Style x:Key='Title' TargetType='TextBlock' BasedOn='{StaticResource Body}'>
<Setter Property='FontFamily' Value='Segoe UI Variable Display, Segoe UI'/>
<Setter Property='FontSize' Value='20'/><Setter Property='LineHeight' Value='28'/>
<Setter Property='FontWeight' Value='SemiBold'/>
</Style>
<Style x:Key='Glyph' TargetType='TextBlock' BasedOn='{StaticResource Small}'>
<Setter Property='FontFamily' Value='Segoe Fluent Icons, Segoe MDL2 Assets'/>
<Setter Property='AutomationProperties.AccessibilityView' Value='Raw'/>
</Style>
<ControlTemplate x:Key='Flat' TargetType='ButtonBase'>
<Grid Background='{TemplateBinding Background}' CornerRadius='4'>
<VisualStateManager.VisualStateGroups>
<VisualStateGroup x:Name='CommonStates'>
<VisualState x:Name='Normal'/>
<VisualState x:Name='PointerOver'><VisualState.Setters><Setter Target='Fill.Opacity' Value='1'/></VisualState.Setters></VisualState>
<VisualState x:Name='Pressed'><VisualState.Setters><Setter Target='Fill.Opacity' Value='1'/></VisualState.Setters></VisualState>
<VisualState x:Name='Disabled'/>
</VisualStateGroup>
<VisualStateGroup x:Name='CheckStates'>
<VisualState x:Name='Checked'><VisualState.Setters><Setter Target='Chosen.Opacity' Value='1'/></VisualState.Setters></VisualState>
<VisualState x:Name='Unchecked'/><VisualState x:Name='Indeterminate'/>
</VisualStateGroup>
</VisualStateManager.VisualStateGroups>
<Border BorderBrush='{TemplateBinding BorderBrush}' BorderThickness='1' CornerRadius='4'/>
<Border x:Name='Fill' Background='{StaticResource Hover}' BorderBrush='{StaticResource HoverEdge}' BorderThickness='1' CornerRadius='4' Opacity='0'/>
<Border x:Name='Chosen' Background='{StaticResource Selected}' CornerRadius='4' Opacity='0'>
<Rectangle Width='3' Height='16' RadiusX='1.5' RadiusY='1.5' Fill='{StaticResource Accent}' HorizontalAlignment='Left' VerticalAlignment='Center'/>
</Border>
<ContentPresenter Margin='{TemplateBinding Padding}' HorizontalAlignment='{TemplateBinding HorizontalContentAlignment}' VerticalAlignment='{TemplateBinding VerticalContentAlignment}'/>
</Grid>
</ControlTemplate>
<Style x:Key='FlatButton' TargetType='ButtonBase'>
<Setter Property='Template' Value='{StaticResource Flat}'/>
<Setter Property='Background' Value='Transparent'/><Setter Property='BorderBrush' Value='Transparent'/>
<Setter Property='MinWidth' Value='0'/><Setter Property='MinHeight' Value='0'/>
<Setter Property='HorizontalAlignment' Value='Stretch'/>
<Setter Property='HorizontalContentAlignment' Value='Stretch'/>
<Setter Property='VerticalContentAlignment' Value='Center'/>
<Setter Property='UseSystemFocusVisuals' Value='True'/>
<Setter Property='FocusVisualMargin' Value='0'/>
</Style>
<DataTemplate x:Key='Alarm'>
<Border Background='{StaticResource Critical}' CornerRadius='9' Padding='8,1,8,1' HorizontalAlignment='Right' VerticalAlignment='Center' Visibility='Collapsed'>
<TextBlock Style='{StaticResource Small}' FontWeight='SemiBold' Foreground='{StaticResource OnCritical}'/>
</Border>
</DataTemplate>
<DataTemplate x:Key='Resource'>
<RadioButton Style='{StaticResource FlatButton}' GroupName='TaskbarSystemInfoPanel' Height='90' Padding='14,10,12,6' VerticalContentAlignment='Top'>
<StackPanel>
<TextBlock x:Name='Label' Style='{StaticResource Small}' Foreground='{StaticResource Text1}' Height='16'/>
<Grid x:Name='Reading' Height='28'>
<TextBlock x:Name='Value' Style='{StaticResource Title}'/>
<TextBlock x:Name='Side' Style='{StaticResource Small}' HorizontalAlignment='Right' Margin='0,1,0,-1' MaxWidth='94' LineHeight='14' TextWrapping='Wrap' TextAlignment='Right'/>
</Grid>
<Canvas x:Name='Mini' Width='142' Height='22' Margin='0,4,0,0' HorizontalAlignment='Left'>
<Path x:Name='Area' Fill='{StaticResource TotalFill}'/>
<Rectangle Canvas.Top='21' Width='142' Height='1' Fill='{StaticResource Lines}'/>
<Path x:Name='Line' Stroke='{StaticResource Accent}' StrokeThickness='1.5' StrokeLineJoin='Round'/>
</Canvas>
</StackPanel>
</RadioButton>
</DataTemplate>
<DataTemplate x:Key='Row'>
<Button Style='{StaticResource FlatButton}' Height='32' Padding='8,0,8,0' AllowFocusOnInteraction='False'>
<Grid>
<Grid.ColumnDefinitions><ColumnDefinition Width='Auto'/><ColumnDefinition/><ColumnDefinition Width='Auto'/><ColumnDefinition Width='84'/><ColumnDefinition Width='27'/></Grid.ColumnDefinitions>
<Grid x:Name='IconBox' Width='26' Height='16'>
<Image x:Name='Icon' Width='16' Height='16' HorizontalAlignment='Left'/>
<Path x:Name='Outline' Stroke='{StaticResource Text2}' HorizontalAlignment='Left' Data='M3.5,2.5H12.5A2,2,0,0,1,14.5,4.5V11.5A2,2,0,0,1,12.5,13.5H3.5A2,2,0,0,1,1.5,11.5V4.5A2,2,0,0,1,3.5,2.5ZM1.5,6H14.5'/>
<TextBlock x:Name='Gear' Style='{StaticResource Glyph}' FontSize='16' Text='&#xE713;' HorizontalAlignment='Left' Visibility='Collapsed'/>
</Grid>
<TextBlock x:Name='Caption' Grid.Column='1' Style='{StaticResource Body}'><Run x:Name='Label'/><Run x:Name='Note' FontSize='12' Foreground='{StaticResource Text2}'/></TextBlock>
<TextBlock x:Name='Second' Grid.Column='2' Style='{StaticResource Small}' Margin='8,0,0,0'/>
<TextBlock x:Name='Main' Grid.Column='3' Style='{StaticResource Body}' HorizontalAlignment='Right'/>
<TextBlock x:Name='Chevron' Margin='0,-2,0,2' Grid.Column='4' Style='{StaticResource Glyph}' FontSize='10' HorizontalAlignment='Center'/>
</Grid>
</Button>
</DataTemplate>
<DataTemplate x:Key='Part'>
<Grid Height='24' Padding='34,0,8,0'>
<Grid.ColumnDefinitions><ColumnDefinition/><ColumnDefinition Width='Auto'/><ColumnDefinition Width='84'/><ColumnDefinition Width='27'/></Grid.ColumnDefinitions>
<TextBlock x:Name='Caption' Style='{StaticResource Small}' Foreground='{StaticResource Text1}'><Run x:Name='Label'/><Run x:Name='Note' Foreground='{StaticResource Text2}'/></TextBlock>
<TextBlock x:Name='Second' Grid.Column='1' Style='{StaticResource Small}' Margin='8,0,0,0'/>
<TextBlock x:Name='Main' Grid.Column='2' Style='{StaticResource Small}' Foreground='{StaticResource Text1}' HorizontalAlignment='Right'/>
</Grid>
</DataTemplate>
<DataTemplate x:Key='Drive'>
<Grid Height='52' Margin='8,0,8,0' BorderBrush='{StaticResource Divider}'>
<Grid.ColumnDefinitions><ColumnDefinition/><ColumnDefinition Width='76'/><ColumnDefinition Width='84'/><ColumnDefinition Width='27'/></Grid.ColumnDefinitions>
<StackPanel VerticalAlignment='Center'>
<Grid HorizontalAlignment='Left'>
<Grid.ColumnDefinitions><ColumnDefinition/><ColumnDefinition Width='Auto'/></Grid.ColumnDefinitions>
<TextBlock x:Name='Caption' Style='{StaticResource Body}'><Run x:Name='Label'/></TextBlock>
<TextBlock Grid.Column='1' Style='{StaticResource Small}' Margin='0,2,0,0'><Run x:Name='Note'/></TextBlock>
</Grid>
<Border Width='150' Height='4' CornerRadius='2' Margin='0,3,0,0' HorizontalAlignment='Left' Background='{StaticResource Lines}'>
<Border x:Name='Used' CornerRadius='2' HorizontalAlignment='Left' Background='{StaticResource Accent}'/>
</Border>
</StackPanel>
<TextBlock x:Name='Second' Grid.Column='1' Style='{StaticResource Small}' HorizontalAlignment='Right'/>
<TextBlock x:Name='Main' Grid.Column='2' Style='{StaticResource Body}' FontWeight='SemiBold' HorizontalAlignment='Right'/>
</Grid>
</DataTemplate>
</Grid.Resources>
<Grid.ColumnDefinitions><ColumnDefinition Width='184'/><ColumnDefinition/></Grid.ColumnDefinitions>
<Grid Padding='8'>
<Grid.RowDefinitions><RowDefinition/><RowDefinition Height='Auto'/></Grid.RowDefinitions>
<ScrollViewer IsTabStop='False' VerticalScrollBarVisibility='Auto'>
<StackPanel x:Name='Rail' Spacing='4' TabFocusNavigation='Once'>
<Grid x:Name='VramRow' Height='24' Padding='14,0,12,0'>
<TextBlock x:Name='VramLabel' Style='{StaticResource Small}'/>
<TextBlock x:Name='Vram' Style='{StaticResource Small}' HorizontalAlignment='Right'/>
</Grid>
<Grid x:Name='NetworkRow' Height='24' Padding='14,0,12,0'>
<TextBlock x:Name='NetworkLabel' Style='{StaticResource Small}'/>
<TextBlock x:Name='Network' Style='{StaticResource Small}' HorizontalAlignment='Right'/>
</Grid>
</StackPanel>
</ScrollViewer>
<StackPanel Grid.Row='1' Spacing='4' Margin='0,4,0,0'>
<Button x:Name='TaskManager' Style='{StaticResource FlatButton}' Height='32' Padding='14,0,12,0'>
<StackPanel Orientation='Horizontal' Spacing='10'><TextBlock Style='{StaticResource Glyph}' FontSize='16' Text='&#xE9D9;'/><TextBlock x:Name='TaskManagerLabel' Style='{StaticResource Small}'/></StackPanel>
</Button>
<Button x:Name='Move' Style='{StaticResource FlatButton}' Height='32' Padding='14,0,12,0'>
<StackPanel Orientation='Horizontal' Spacing='10'><TextBlock Style='{StaticResource Glyph}' FontSize='16' Text='&#xE7C2;'/><TextBlock x:Name='MoveLabel' Style='{StaticResource Small}'/></StackPanel>
</Button>
</StackPanel>
</Grid>
<Border Grid.Column='1' Background='{StaticResource Layer}' BorderBrush='{StaticResource Divider}' BorderThickness='1,0,0,0' CornerRadius='0,7,7,0' Padding='16,14,16,8'>
<StackPanel>
<TextBlock x:Name='Heading' Style='{StaticResource Title}' Height='28' AutomationProperties.HeadingLevel='Level1'/>
<TextBlock x:Name='Summary' Style='{StaticResource Body}' Foreground='{StaticResource Text2}' Height='20'/>
<Grid Width='354' Height='16' Margin='0,12,0,0' ColumnSpacing='12' HorizontalAlignment='Left'>
<Grid.ColumnDefinitions><ColumnDefinition/><ColumnDefinition Width='Auto'/></Grid.ColumnDefinitions>
<TextBlock x:Name='Hardware' Style='{StaticResource Small}'/>
<TextBlock x:Name='Peak' Grid.Column='1' Style='{StaticResource Small}'/>
</Grid>
<Canvas x:Name='Graph' Width='354' Height='112' Margin='0,6,0,0' HorizontalAlignment='Left'>
<Rectangle Canvas.Top='1' Width='354' Height='1' Fill='{StaticResource Lines}'/>
<Rectangle Canvas.Top='56' Width='354' Height='1' Fill='{StaticResource Lines}'/>
<Rectangle Canvas.Top='111' Width='354' Height='1' Fill='{StaticResource Lines}'/>
<Path x:Name='TotalArea' Fill='{StaticResource TotalFill}'/>
<Path x:Name='AppArea' Fill='{StaticResource AppFill}'/>
<Path x:Name='AppLine' Stroke='{StaticResource Accent}' StrokeThickness='1' StrokeLineJoin='Round'/>
<Path x:Name='TotalLine' Stroke='{StaticResource Accent}' StrokeThickness='1.5' StrokeLineJoin='Round'/>
<Path x:Name='TemperatureLine' Stroke='{StaticResource Text2}' StrokeThickness='1.25' StrokeDashArray='2.4,2.4'/>
<Path x:Name='HotLine' Stroke='{StaticResource Critical}' StrokeThickness='2' StrokeDashArray='1.5,1.5'/>
<TextBlock x:Name='Axis100' Canvas.Left='362' Canvas.Top='-7' Style='{StaticResource Small}' Text='100'/>
<TextBlock x:Name='Axis50' Canvas.Left='362' Canvas.Top='48' Style='{StaticResource Small}' Text='50'/>
<TextBlock Canvas.Left='362' Canvas.Top='103' Style='{StaticResource Small}' Text='0'/>
<Rectangle x:Name='LimitMark' Canvas.Left='352' Width='8' Height='1.5' Fill='{StaticResource Critical}'/>
<TextBlock x:Name='LimitLabel' Canvas.Left='362' Style='{StaticResource Small}' Foreground='{StaticResource Critical}'/>
</Canvas>
<StackPanel x:Name='Legend' Orientation='Horizontal' Spacing='16' Height='16' Margin='0,6,0,0'>
<StackPanel x:Name='TotalLegendBox' Orientation='Horizontal' Spacing='6'><Rectangle Width='14' Height='2' Fill='{StaticResource Accent}'/><TextBlock x:Name='TotalLegend' Style='{StaticResource Small}'/></StackPanel>
<StackPanel x:Name='AppLegendBox' Orientation='Horizontal' Spacing='6'><Border Width='10' Height='10' CornerRadius='2' Background='{StaticResource AppFill}' BorderBrush='{StaticResource Accent}' BorderThickness='1'/><TextBlock x:Name='AppLegend' Style='{StaticResource Small}' MaxWidth='136'/></StackPanel>
<StackPanel x:Name='TemperatureLegendBox' Orientation='Horizontal' Spacing='6'><Line X2='15' Y1='1' Y2='1' VerticalAlignment='Center' Stroke='{StaticResource Text2}' StrokeThickness='2' StrokeDashArray='2,1'/><TextBlock x:Name='TemperatureLegend' Style='{StaticResource Small}'/></StackPanel>
</StackPanel>
<Grid Height='28' Margin='0,8,0,0'>
<Grid.ColumnDefinitions><ColumnDefinition/><ColumnDefinition Width='76'/><ColumnDefinition Width='84'/><ColumnDefinition Width='27'/></Grid.ColumnDefinitions>
<TextBlock x:Name='NameColumn' Style='{StaticResource Small}'/>
<TextBlock x:Name='SecondColumn' Grid.Column='1' Style='{StaticResource Small}' HorizontalAlignment='Right'/>
<TextBlock x:Name='MainColumn' Grid.Column='2' Style='{StaticResource Small}' FontWeight='SemiBold' Foreground='{StaticResource Text1}' HorizontalAlignment='Right'/>
</Grid>
<Grid x:Name='ListArea' Margin='-8,0,-14,0' Background='Transparent'>
<ScrollViewer x:Name='List' IsTabStop='False' VerticalScrollBarVisibility='Hidden'>
<StackPanel x:Name='Rows' Margin='0,0,6,0' TabFocusNavigation='Once'/>
</ScrollViewer>
<Path x:Name='Loading' Fill='{StaticResource Selected}' Data='M8,8h16v16h-16zM34,12h130v8h-130zM8,40h16v16h-16zM34,44h104v8h-104zM8,72h16v16h-16zM34,76h120v8h-120zM8,104h16v16h-16zM34,108h92v8h-92z'/>
<TextBlock x:Name='NoApps' Style='{StaticResource Small}' Margin='8,8,0,0' VerticalAlignment='Top'/>
<Rectangle x:Name='Thumb' Width='2' RadiusX='1' RadiusY='1' HorizontalAlignment='Right' VerticalAlignment='Top' Fill='{StaticResource Thumb}' IsHitTestVisible='False'/>
</Grid>
<Border x:Name='RestBox' Margin='-8,0,-8,0' Padding='0,3,0,0' BorderBrush='{StaticResource Divider}' BorderThickness='0,1,0,0'>
<StackPanel x:Name='Rest'/>
</Border>
<TextBlock x:Name='DiskNote' Style='{StaticResource Small}' Width='354' Margin='0,12,0,0' HorizontalAlignment='Left' TextWrapping='Wrap'/>
</StackPanel>
</Border>
</Grid>)";

enum class PanelPage { Cpu, Memory, Disk, Gpu };
constexpr double kPanelWidth = 600.0;
constexpr double kPanelHeight = 540.0;
constexpr double kPanelGap = 12.0;  // To the taskbar and the screen edges.
constexpr double kPanelTopHeight = 266.0;  // Everything above the list.
constexpr double kPanelGraphWidth = 354;
constexpr double kPanelGraphHeight = 140.0;  // With its legend.
constexpr double kPanelLowHeight = 400.0;    // The list needs that room more.
constexpr double kPanelRailText = 142.0;
constexpr double kPanelRowHeight = 32.0;
constexpr double kPanelPartHeight = 24.0;
constexpr double kPanelDriveHeight = 52.0;
constexpr size_t kPanelParts = 5;
// In percent. The second number of a pair keeps small steps from changing the
// heading every second.
constexpr double kPanelLeaderLoad = 3.0, kPanelLeaderEnd = 2.0;
constexpr double kPanelIdleLoad = 10.0, kPanelIdleEnd = 15.0;
constexpr auto kPanelOrderInterval = std::chrono::seconds(5);
constexpr PCWSTR kPanelRestKey = L"\1rest";

// Rows of all kinds; a kind without some of the parts leaves them empty.
struct PanelRowView {
    std::wstring key;
    std::wstring narrator;
    FrameworkElement root{nullptr}, iconBox{nullptr}, used{nullptr};
    Image icon{nullptr};
    XamlPath outline{nullptr};
    Documents::Run label{nullptr}, note{nullptr};
    TextBlock caption{nullptr}, second{nullptr}, main{nullptr};
    TextBlock chevron{nullptr}, gear{nullptr};
};
struct PanelRowText {
    std::wstring label{}, note{}, second{}, main{};
    PCWSTR chevron = L"";
    bool strong = true, muted = false, selected = false, enabled = true;
    bool windows = false;
    const std::wstring* icon = nullptr;
    std::wstring narrator{};
};
struct PanelResource {
    RadioButton button{nullptr};
    TextBlock label{nullptr}, value{nullptr}, side{nullptr};
    Border alarm{nullptr};
    Canvas mini{nullptr};
    XamlPath area{nullptr}, line{nullptr};
    std::wstring narrator;
};
// Icons are read by one short-lived thread. Closing the panel only tells it to
// stop, because a file can be on a drive that has to wake up; it is joined once
// it is done or before the mod is unloaded.
struct PanelIconJob {
    std::vector<std::wstring> paths;
    int size = 16;
    std::vector<std::vector<uint32_t>> pixels;  // Premultiplied; empty = none.
    std::atomic<bool> stop{false}, done{false};
    std::thread thread;
    std::unique_ptr<PanelIconJob> next;
};
std::mutex g_oldPanelIconsMutex;
// Unfinished jobs of panels that are gone.
[[clang::no_destroy]] std::unique_ptr<PanelIconJob> g_oldPanelIcons;

struct WidgetPanel {
    HWND window = nullptr;  // Null for the main widget: its taskbar can change.
    Grid host{nullptr};
    Button button{nullptr};
    Flyout flyout{nullptr};
    Grid content{nullptr};
    DispatcherTimer timer{nullptr};
    std::vector<std::function<void()>> revokers;  // Every handler we added.
    PanelFormat text;
    std::array<PanelResource, 4> resources;
    Border vramAlarm{nullptr};
    std::vector<std::unique_ptr<PanelRowView>> rows, parts, drives;
    std::unique_ptr<PanelRowView> restRow, sharedRow;
    StackPanel partList{nullptr};
    std::vector<UIElement> shown;  // The children of the list, in order.
    double listHeight = 0, contentHeight = 0;
    double height = 0;
    std::wstring hardware;  // The two captions above the graph, as fitted.

    bool open = false;
    uint32_t epoch = 0;
    SampleTime openedAt{}, closedAt{}, renderedAt{};
    std::shared_ptr<const PanelData> renderedData;
    PanelPage page = PanelPage::Cpu;
    std::wstring selected;  // The app that is open.
    bool all = false;       // The rest of the apps is open.
    bool pointerOver = false;
    std::vector<std::wstring> order;
    size_t mainCount = 0;
    SampleTime orderAt{}, leaderAt{};
    PanelPage orderPage = PanelPage::Cpu, leaderPage = PanelPage::Cpu;
    bool orderReady = false;  // Sorted with known loads.
    std::wstring leader;
    bool idle = false, networkLabel = true;
    AlertLevel vramLevel = AlertLevel::Normal;

    std::shared_ptr<const ModSettings> paletteSettings;
    bool light = false, contrast = false;
    std::unordered_map<std::wstring, ImageSource> icons;
    std::unique_ptr<PanelIconJob> iconJob;
    double iconScale = 0;
};
// Closing requests from other places and threads: a panel opened under an
// older epoch closes itself.
std::atomic<uint32_t> g_panelEpoch{0};
std::mutex g_openPanelMutex;
WidgetPanel* g_openPanel = nullptr;  // Owner of the sampler; never followed.

template <typename Action>
void PanelGuard(PCWSTR what, Action&& action) noexcept {
    try {
        action();
    } catch (...) {
        Wh_Log(L"Details panel: %s failed: %08X", what,
               static_cast<unsigned>(winrt::to_hresult()));
    }
}
template <typename T = TextBlock>
T PanelPart(const WidgetPanel& p, PCWSTR name) {
    return p.content.FindName(name).as<T>();
}
SolidColorBrush PanelBrush(const WidgetPanel& p, PCWSTR name) {
    return p.content.Resources().Lookup(box_value(name)).as<SolidColorBrush>();
}
FrameworkElement LoadPanelTemplate(const WidgetPanel& p, PCWSTR name) {
    return p.content.Resources()
        .Lookup(box_value(name))
        .as<DataTemplate>()
        .LoadContent()
        .as<FrameworkElement>();
}
void ShowPanelPart(UIElement element, bool visible) {
    auto value = visible ? Visibility::Visible : Visibility::Collapsed;
    if (element.Visibility() != value)
        element.Visibility(value);
}
void SetPanelRun(Documents::Run run, const std::wstring& text) {
    if (run.Text() != text)
        run.Text(text);
}
// The full text of a name that was cut in the last layout.
void SetPanelToolTip(TextBlock text, const std::wstring& full) {
    std::wstring wanted = text.IsTextTrimmed() ? full : L"";
    if (unbox_value_or<hstring>(ToolTipService::GetToolTip(text), L"") != wanted)
        ToolTipService::SetToolTip(
            text, wanted.empty() ? nullptr : box_value(wanted));
}
void SetPanelNarrator(UIElement element,
                      std::wstring& current,
                      std::wstring text) {
    if (current != text) {
        Automation::AutomationProperties::SetName(element, text);
        current = std::move(text);
    }
}

// ----- Panel colors ----------------------------------------------------------
void UpdatePanelPalette(WidgetPanel& p,
                        const std::shared_ptr<const ModSettings>& settings) {
    HIGHCONTRASTW contrast{};
    contrast.cbSize = sizeof(contrast);
    bool high = SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast),
                                      &contrast, 0) &&
                (contrast.dwFlags & HCF_HIGHCONTRASTON);
    bool light = p.button.ActualTheme() == ElementTheme::Light;
    if (p.paletteSettings == settings && p.light == light &&
        p.contrast == high && !high)
        return;
    p.paletteSettings = settings;
    p.light = light;
    p.contrast = high;
    p.content.RequestedTheme(light ? ElementTheme::Light : ElementTheme::Dark);

    struct Entry {
        PCWSTR name;
        uint32_t dark, light;
        int system;
    };
    static constexpr Entry kColors[] = {
        {L"Edge", 0x59000000, 0x17000000, COLOR_WINDOWTEXT},
        {L"Layer", 0x0BFFFFFF, 0x9EFFFFFF, COLOR_WINDOW},
        {L"Divider", 0x15FFFFFF, 0x13000000, COLOR_WINDOWTEXT},
        {L"Text1", 0xFFFFFFFF, 0xE4000000, COLOR_WINDOWTEXT},
        {L"Text2", 0xC5FFFFFF, 0x9E000000, COLOR_WINDOWTEXT},
        {L"Hover", 0x0BFFFFFF, 0x08000000, COLOR_WINDOW},
        {L"HoverEdge", 0, 0, COLOR_HIGHLIGHT},
        {L"Selected", 0x16FFFFFF, 0x0D000000, COLOR_WINDOW},
        {L"Accent", 0xFF60CDFF, 0xFF005FB8, COLOR_HIGHLIGHT},
        {L"AppFill", 0x6B60CDFF, 0x5C005FB8, COLOR_HIGHLIGHT},
        {L"TotalFill", 0x2160CDFF, 0x1C005FB8, COLOR_WINDOW},
        {L"Lines", 0x1AFFFFFF, 0x17000000, COLOR_WINDOWTEXT},
        {L"Thumb", 0x8BFFFFFF, 0x72000000, COLOR_WINDOWTEXT},
        {L"Warm", 0xFFFFB900, 0xFF8A4B00, COLOR_HOTLIGHT},
        {L"Critical", 0xFFFF99A4, 0xFFC42B1C, COLOR_HIGHLIGHT},
        {L"OnCritical", 0xE4000000, 0xFFFFFFFF, COLOR_HIGHLIGHTTEXT},
    };
    auto unpack = [](uint32_t c) {
        return MakeColor(static_cast<uint8_t>(c >> 24),
                         static_cast<uint8_t>(c >> 16),
                         static_cast<uint8_t>(c >> 8), static_cast<uint8_t>(c));
    };
    for (const auto& entry : kColors) {
        PanelBrush(p, entry.name)
            .Color(high ? ColorFromColorRef(GetSysColor(entry.system))
                        : unpack(light ? entry.light : entry.dark));
    }
    auto material = p.content.Resources()
                        .Lookup(box_value(L"Material"))
                        .as<AcrylicBrush>();
    auto back = high ? ColorFromColorRef(GetSysColor(COLOR_WINDOW))
                     : unpack(light ? 0xFFF3F3F3 : 0xFF272729);
    material.TintColor(back);
    material.FallbackColor(back);
    material.AlwaysUseFallback(high);
    if (high || settings->adaptiveColors)
        return;
    // The user's own graph and alert colors apply here too.
    auto custom = [&](PCWSTR name, const std::wstring& value) {
        auto brush = PanelBrush(p, name);
        if (auto color = ParseColor(value))
            brush.Color(*color);
        return brush.Color();
    };
    auto accent = custom(L"Accent", settings->graphColor);
    for (PCWSTR name : {L"AppFill", L"TotalFill"}) {
        auto brush = PanelBrush(p, name);
        brush.Color(
            MakeColor(brush.Color().A, accent.R, accent.G, accent.B));
    }
    custom(L"Warm", settings->warningColor);
    auto critical = custom(L"Critical", settings->criticalColor);
    bool bright =
        critical.R * 299 + critical.G * 587 + critical.B * 114 > 140000;
    PanelBrush(p, L"OnCritical")
        .Color(unpack(bright ? 0xE4000000 : 0xFFFFFFFF));
}

// ----- Panel icons -----------------------------------------------------------
std::vector<uint32_t> ReadPanelIcon(const std::wstring& path, int size) {
    // Local files only: a sleeping network drive must not delay closing.
    if (path.size() < 3 || path[1] != L':' ||
        GetDriveTypeW(path.substr(0, 3).c_str()) == DRIVE_REMOTE)
        return {};
    struct Resources {
        HICON icon = nullptr;
        HDC dc = nullptr;
        HBITMAP bitmap = nullptr;
        HGDIOBJ previous = nullptr;
        ~Resources() {
            if (previous)
                SelectObject(dc, previous);
            if (bitmap)
                DeleteObject(bitmap);
            if (dc)
                DeleteDC(dc);
            if (icon)
                DestroyIcon(icon);
        }
    } gdi;
    if (SHDefExtractIconW(path.c_str(), 0, 0, &gdi.icon, nullptr,
                          static_cast<UINT>(size)) != S_OK ||
        !gdi.icon)
        return {};
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = size;
    info.bmiHeader.biHeight = -size;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    gdi.dc = CreateCompatibleDC(nullptr);
    gdi.bitmap =
        CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!gdi.dc || !gdi.bitmap || !bits)
        return {};
    gdi.previous = SelectObject(gdi.dc, gdi.bitmap);
    auto* pixels = static_cast<uint32_t*>(bits);
    size_t count = static_cast<size_t>(size) * size;
    auto draw = [&](UINT flags) {
        std::fill_n(pixels, count, 0);
        bool drawn = DrawIconEx(gdi.dc, 0, 0, gdi.icon, size, size, 0, nullptr,
                                flags);
        GdiFlush();
        return drawn;
    };
    if (!draw(DI_NORMAL))
        return {};
    std::vector<uint32_t> result(pixels, pixels + count);
    if (std::none_of(result.begin(), result.end(),
                     [](uint32_t c) { return c >> 24; })) {
        // An old icon without an alpha channel: black in its mask is opaque.
        if (!draw(DI_MASK))
            return {};
        for (size_t i = 0; i < count; ++i)
            result[i] =
                pixels[i] & 0xFFFFFF ? 0 : (result[i] | 0xFF000000);
    }
    return result;
}
// The panel is about to go. Older jobs that are done by now go, too.
void LeavePanelIcons(WidgetPanel& p) {
    std::lock_guard lock(g_oldPanelIconsMutex);
    if (p.iconJob) {
        p.iconJob->next = std::move(g_oldPanelIcons);
        g_oldPanelIcons = std::move(p.iconJob);
    }
    for (auto* job = &g_oldPanelIcons; *job;) {
        if ((*job)->done) {
            (*job)->thread.join();
            *job = std::move((*job)->next);
        } else {
            job = &(*job)->next;
        }
    }
}
// Called while the mod is unloaded, not on the thread of the taskbar.
void JoinPanelIcons() {
    std::unique_ptr<PanelIconJob> job;
    {
        std::lock_guard lock(g_oldPanelIconsMutex);
        job = std::move(g_oldPanelIcons);
    }
    for (; job; job = std::move(job->next))
        JoinPanelThread(job->thread);
}
void UpdatePanelIcons(WidgetPanel& p) {
    int size = static_cast<int>(std::lround(16 * p.iconScale));
    if (p.iconJob && p.iconJob->done) {
        auto job = std::move(p.iconJob);
        job->thread.join();
        // One that a closed panel left can have another size.
        for (size_t i = 0; job->size == size && i < job->pixels.size(); ++i) {
            ImageSource source{nullptr};
            if (!job->pixels[i].empty()) {
                Imaging::WriteableBitmap bitmap(size, size);
                std::memcpy(bitmap.PixelBuffer().data(), job->pixels[i].data(),
                            job->pixels[i].size() * sizeof(uint32_t));
                bitmap.Invalidate();
                source = bitmap;
            }
            p.icons.insert_or_assign(job->paths[i], source);
        }
        p.renderedAt = {};  // Show them on the next tick.
    }
    if (p.iconJob)
        return;
    std::vector<std::wstring> missing;
    if (p.renderedData && p.page != PanelPage::Disk) {
        for (const auto& app : p.renderedData->apps) {
            bool visible = std::any_of(
                p.rows.begin(), p.rows.end(),
                [&](const auto& row) { return row->key == app.key; });
            if (visible && !app.iconSource.empty() &&
                !p.icons.contains(app.iconSource) &&
                std::find(missing.begin(), missing.end(), app.iconSource) ==
                    missing.end())
                missing.push_back(app.iconSource);
        }
    }
    if (missing.empty())
        return;
    auto job = std::make_unique<PanelIconJob>();
    job->paths = std::move(missing);
    job->size = size;
    job->thread = std::thread([job = job.get()] {
        PanelGuard(L"reading icons", [&] {
            for (const auto& path : job->paths) {
                if (job->stop)
                    break;
                job->pixels.push_back(ReadPanelIcon(path, job->size));
            }
        });
        job->done = true;
    });
    p.iconJob = std::move(job);
}

// ----- Panel graphs ----------------------------------------------------------
using PanelSeries = std::vector<std::pair<SampleTime, std::optional<double>>>;

// The last minute on a fixed 0-100 scale. A missing sample stays a gap.
PathGeometry PanelGraph(const PanelSeries& series,
                        SampleTime end,
                        SampleTime::duration gap,
                        double width,
                        double height,
                        std::optional<double> fillTo = {}) {
    PathGeometry geometry;
    PathFigure figure{nullptr};
    PointCollection points{nullptr};
    SampleTime previous{};
    float x = 0;
    auto finish = [&] {
        if (figure && fillTo)
            points.Append({x, static_cast<float>(*fillTo)});
        figure = nullptr;
    };
    for (const auto& [at, value] : series) {
        double age = std::chrono::duration<double>(end - at).count();
        if (!value || !std::isfinite(*value) || age > 60 ||
            at - previous > gap)
            finish();
        if (!value || !std::isfinite(*value) || age > 60)
            continue;
        previous = at;
        x = static_cast<float>(std::min(1 - age / 60, 1.0) * width);
        Point point{x, static_cast<float>(height - 1 -
                                          std::clamp(*value, 0.0, 100.0) /
                                              100 * (height - 2))};
        if (!figure) {
            PolyLineSegment segment;
            points = segment.Points();
            figure = PathFigure();
            figure.IsClosed(fillTo.has_value());
            figure.StartPoint(
                fillTo ? Point{x, static_cast<float>(*fillTo)} : point);
            figure.Segments().Append(segment);
            geometry.Figures().Append(figure);
        }
        points.Append(point);
    }
    finish();
    return geometry;
}
PanelSeries PanelTotalSeries(const std::vector<PanelTotals>& totals,
                             std::optional<double> PanelTotals::*field) {
    PanelSeries series;
    series.reserve(totals.size());
    for (const auto& sample : totals)
        series.emplace_back(sample.at, sample.*field);
    return series;
}

// ----- Panel content ---------------------------------------------------------
struct PanelInput {
    std::shared_ptr<const ModSettings> settings;
    MetricsSnapshot now;  // The sample the widget shows.
    std::vector<PanelTotals> totals;
    std::shared_ptr<const PanelData> data;
    SampleTime time, end;
    SampleTime::duration gap;
    AlertLevel cpu, gpu, ram;
};

// Replays the last minute, so the release margin holds as in the widget.
AlertLevel PanelAlert(const std::vector<PanelTotals>& totals,
                      std::optional<double> PanelTotals::*field,
                      std::optional<double> value,
                      double warning,
                      double critical) {
    auto level = AlertLevel::Normal;
    for (const auto& sample : totals)
        level = sample.*field ? EvaluateAlert(*(sample.*field), warning,
                                              critical, level, 3.0)
                              : AlertLevel::Normal;
    return value ? EvaluateAlert(*value, warning, critical, level, 3.0)
                 : AlertLevel::Normal;
}

PanelInput ReadPanelInput(const WidgetPanel& p) {
    PanelInput in;
    in.settings = CurrentSettings();
    in.time = SampleTime::clock::now();
    {
        std::lock_guard lock(g_metricsMutex);
        if (!g_publishedMetrics.empty())
            in.now = g_publishedMetrics.back().snapshot;
    }
    if (!MetricsSnapshotIsFresh(in.now, *in.settings, in.time))
        in.now = {};
    in.totals = PanelTotalsHistory();
    in.data = LatestPanelData();
    in.end = in.totals.empty() ? in.time : in.totals.back().at;
    if (in.data && in.data->appsReady && in.end < p.openedAt) {
        // The apps are means of seconds, and so are the totals of an open
        // panel. Its first sample is still to come.
        in.now.cpu = in.data->cpu;
        in.now.gpu = in.data->gpu;
    }
    in.gap =
        std::chrono::seconds(std::max(5, in.settings->updateInterval * 3));
    const auto& s = *in.settings;
    in.cpu = PanelAlert(in.totals, &PanelTotals::cpuTemp, in.now.cpuTemp,
                        s.cpuWarningTemp, s.cpuCriticalTemp);
    in.gpu = PanelAlert(in.totals, &PanelTotals::gpuTemp, in.now.gpuTemp,
                        s.gpuWarningTemp, s.gpuCriticalTemp);
    in.ram = PanelAlert(in.totals, &PanelTotals::ram,
                        in.now.ramAvailable ? std::optional(in.now.ram)
                                            : std::nullopt,
                        s.memoryWarningPercent, s.memoryCriticalPercent);
    return in;
}

// A normal reading is quiet text, a warm one amber text, a hot one a pill.
void SetPanelReading(const WidgetPanel& p,
                     TextBlock text,
                     Border alarm,
                     AlertLevel level,
                     const std::wstring& value) {
    bool hot = level == AlertLevel::Critical;
    ShowPanelPart(text, !hot);
    ShowPanelPart(alarm, hot);
    SetTextIfChanged(hot ? alarm.Child().as<TextBlock>() : text, value);
    if (!hot) {
        auto brush =
            PanelBrush(p, level == AlertLevel::Warning ? L"Warm" : L"Text2");
        if (text.Foreground() != brush)
            text.Foreground(brush);
    }
}

std::wstring PanelNetwork(const PanelFormat& t,
                          const MetricsSnapshot& now,
                          bool bits) {
    if (!now.netAvailable)
        return L"-";
    double step = bits ? 1000.0 : 1024.0;
    double down = now.netDownBytes * (bits ? 8 : 1) / step;
    double up = now.netUpBytes * (bits ? 8 : 1) / step;
    bool mega = std::max(down, up) >= 999.5;  // One unit for both numbers.
    auto number = [&](double value) {
        value = mega ? value / step : value;
        return t.Number(value, mega && value < 9.95 ? 1 : 0);
    };
    return L"\u2193" + number(down) + L" \u2191" + number(up) + L" " +
           t(kPanelNetUnits[bits][mega]);
}

void UpdatePanelRail(WidgetPanel& p, const PanelInput& in) {
    const auto& t = p.text;
    const auto& now = in.now;
    auto last = in.totals.empty() ? PanelTotals{} : in.totals.back();
    auto percent = [](bool known, double value) {
        return known ? FormatPercent(value) : std::wstring(L"-");
    };
    auto temperature = [&](std::optional<double> value, AlertLevel level) {
        if (!value)
            return in.settings->temperatureSource == TemperatureSource::Disabled
                       ? std::wstring()
                       : t(kPanelNoSensor);
        return t(level == AlertLevel::Critical  ? kPanelHot
                 : level == AlertLevel::Warning ? kPanelWarm
                                                : kPanelDegrees,
                 {FormatFixed(*value, 0)});
    };
    auto memory = [&](double value, AlertLevel level, std::wstring normal) {
        return level == AlertLevel::Critical  ? t(kPanelFull)
               : level == AlertLevel::Warning ? t(kPanelHigh,
                                                  {FormatPercent(value)})
                                              : normal;
    };
    struct Reading {
        std::wstring value, side;
        AlertLevel level;
        std::optional<double> PanelTotals::*history;
    } readings[] = {
        {percent(now.cpuAvailable, now.cpu), temperature(now.cpuTemp, in.cpu),
         in.cpu, &PanelTotals::cpu},
        {percent(now.ramAvailable, now.ram),
         now.ramAvailable
             ? memory(now.ram, in.ram,
                      t(kPanelOfGb, {t.Number(now.ramUsedGb, 1),
                                     t.Number(now.ramTotalGb, 1)}))
             : L"",
         in.ram, &PanelTotals::ram},
        {percent(last.disk.has_value(), last.disk.value_or(0)),
         last.diskTemp ? temperature(last.diskTemp, AlertLevel::Normal) : L"-",
         AlertLevel::Normal, &PanelTotals::disk},
        {percent(now.gpuAvailable, now.gpu), temperature(now.gpuTemp, in.gpu),
         in.gpu, &PanelTotals::gpu}};
    for (size_t i = 0; i < p.resources.size(); ++i) {
        auto& view = p.resources[i];
        auto& reading = readings[i];
        SetTextIfChanged(view.value, reading.value);
        SetPanelReading(p, view.side, view.alarm, reading.level, reading.side);
        auto series = PanelTotalSeries(in.totals, reading.history);
        view.area.Data(PanelGraph(series, in.end, in.gap, 142, 22, 22.0));
        view.line.Data(PanelGraph(series, in.end, in.gap, 142, 22));
        SetPanelNarrator(view.button, view.narrator,
                         std::wstring(view.label.Text()) + L", " +
                             reading.value + L", " + reading.side);
    }

    p.vramLevel = now.vramAvailable
                      ? EvaluateAlert(now.vram,
                                      in.settings->memoryWarningPercent,
                                      in.settings->memoryCriticalPercent,
                                      p.vramLevel, 3.0)
                      : AlertLevel::Normal;
    // The row is too narrow for the words of a full memory next to its name.
    SetPanelReading(p, PanelPart(p, L"Vram"), p.vramAlarm, p.vramLevel,
                    !now.vramAvailable ? L"-"
                    : p.vramLevel == AlertLevel::Critical
                        ? FormatPercent(now.vram)
                        : memory(now.vram, p.vramLevel,
                                 t(kPanelGb, {t.Number(now.vramUsedGb, 1)})));
    ShowPanelPart(PanelPart<Grid>(p, L"NetworkRow"), in.settings->showNetwork);
    if (!in.settings->showNetwork)
        return;
    auto network = PanelPart(p, L"Network"), label = PanelPart(p, L"NetworkLabel");
    SetTextIfChanged(network, PanelNetwork(t, now, in.settings->networkBits));
    if (p.networkLabel) {
        // High rates need the room of the name; the arrows say enough. It stays
        // away until the panel opens again, so it doesn't come and go.
        ShowPanelPart(label, true);
        constexpr Size kAny{1000, 100};
        label.Measure(kAny);
        network.Measure(kAny);
        p.networkLabel = label.DesiredSize().Width +
                             network.DesiredSize().Width + 6 <= kPanelRailText;
        ShowPanelPart(label, p.networkLabel);
    }
}

std::unique_ptr<PanelRowView> MakePanelRow(WidgetPanel& p, PCWSTR name);
void ClickPanelRow(WidgetPanel& p, std::wstring key);

void FillPanelRow(const WidgetPanel& p, PanelRowView& row, PanelRowText text) {
    SetPanelRun(row.label, text.label);
    SetPanelRun(row.note, text.note.empty() ? L"" : L"\u2002" + text.note);
    SetTextIfChanged(row.second, text.second);
    SetTextIfChanged(row.main, text.main);
    SetPanelToolTip(row.caption, text.label);
    auto button = row.root.try_as<Button>();
    if (!button)
        return;
    SetTextIfChanged(row.chevron, text.chevron);
    auto brush = PanelBrush(p, text.muted ? L"Text2" : L"Text1");
    if (row.main.Foreground() != brush)
        row.main.Foreground(brush);
    using Windows::UI::Text::FontWeights;
    auto weight = text.strong && !text.muted ? FontWeights::SemiBold()
                                             : FontWeights::Normal();
    if (row.main.FontWeight().Weight != weight.Weight)
        row.main.FontWeight(weight);
    Brush back = text.selected ? PanelBrush(p, L"Selected") : nullptr;
    if (button.Background() != back) {
        button.Background(back);
        // In high contrast the background alone doesn't show.
        button.BorderBrush(back ? PanelBrush(p, L"HoverEdge") : nullptr);
    }
    if (button.IsEnabled() != text.enabled)
        button.IsEnabled(text.enabled);
    ShowPanelPart(row.iconBox, text.icon != nullptr);
    if (text.icon) {
        auto found = p.icons.find(*text.icon);
        ImageSource source =
            found == p.icons.end() ? nullptr : found->second;
        if (row.icon.Source() != source)
            row.icon.Source(source);
        ShowPanelPart(row.outline, !source && !text.windows);
        ShowPanelPart(row.gear, !source && text.windows);
    }
    SetPanelNarrator(button, row.narrator, std::move(text.narrator));
}

// Reuses rows by app, so an update never rebuilds what is on screen.
PanelRowView& PanelRowFor(WidgetPanel& p, const std::wstring& key) {
    PanelRowView* spare = nullptr;
    for (auto& row : p.rows) {
        if (row->key == key)
            return *row;
        if (row->key.empty())
            spare = row.get();
    }
    if (!spare) {
        p.rows.push_back(MakePanelRow(p, L"Row"));
        spare = p.rows.back().get();
    }
    spare->key = key;
    return *spare;
}

void ShowPanelList(WidgetPanel& p, const std::vector<UIElement>& wanted) {
    auto children = PanelPart<StackPanel>(p, L"Rows").Children();
    auto& shown = p.shown;
    try {
        for (size_t i = shown.size(); i-- > 0;) {
            if (std::find(wanted.begin(), wanted.end(), shown[i]) ==
                wanted.end()) {
                children.RemoveAt(static_cast<uint32_t>(i));
                shown.erase(shown.begin() + i);
            }
        }
        shown.reserve(wanted.size());  // Nothing fails between the two lists.
        for (size_t i = 0; i < wanted.size(); ++i) {
            if (i < shown.size() && shown[i] == wanted[i])
                continue;
            auto found = std::find(shown.begin() + i, shown.end(), wanted[i]);
            if (found == shown.end()) {
                children.InsertAt(static_cast<uint32_t>(i), wanted[i]);
                shown.insert(shown.begin() + i, wanted[i]);
            } else {
                children.Move(static_cast<uint32_t>(found - shown.begin()),
                              static_cast<uint32_t>(i));
                std::rotate(shown.begin() + i, found, found + 1);
            }
        }
    } catch (...) {
        // The next update starts with an empty list.
        children.Clear();
        shown.clear();
        throw;
    }
    // Rows that left the list are free for the next app.
    for (auto& row : p.rows) {
        if (std::find(shown.begin(), shown.end(), UIElement(row->root)) ==
            shown.end())
            row->key.clear();
    }
}
void UpdatePanelThumb(const WidgetPanel& p) {
    auto thumb = PanelPart<XamlRectangle>(p, L"Thumb");
    bool needed = p.contentHeight > p.listHeight + 1;
    ShowPanelPart(thumb, needed);
    if (!needed)
        return;
    double offset = PanelPart<ScrollViewer>(p, L"List").VerticalOffset();
    thumb.Height(std::max(
        24.0, p.listHeight * p.listHeight / p.contentHeight - 4));
    double range = p.listHeight - thumb.Height() - 4;
    thumb.Margin({0,
                  2 + range * std::clamp(offset / (p.contentHeight -
                                                   p.listHeight),
                                         0.0, 1.0),
                  1, 0});
}

// Sorting and grouping by the resource of the page.
double PanelAppLoad(const PanelApp& app, PanelPage page) {
    return page == PanelPage::Memory ? app.memoryMb
           : page == PanelPage::Gpu  ? std::round(app.gpu * 10) / 10
                                     : std::round(app.cpu * 10) / 10;
}
double PanelSecondLoad(const PanelApp& app, PanelPage page) {
    return page == PanelPage::Memory ? app.cpu
           : page == PanelPage::Gpu  ? app.vramMb.value_or(0)
                                     : app.memoryMb;
}
bool PanelHeavier(const PanelApp& a, const PanelApp& b, PanelPage page) {
    double first = PanelAppLoad(a, page), second = PanelAppLoad(b, page);
    return first != second
               ? first > second
               : PanelSecondLoad(a, page) > PanelSecondLoad(b, page);
}
bool PanelNotable(const PanelApp& app, PanelPage page) {
    return page == PanelPage::Memory ? app.memoryMb >= 100
           : page == PanelPage::Gpu
               ? app.gpu >= .05 || app.vramMb.value_or(0) >= 50
               : app.cpu >= .05;
}
const PanelApp* FindPanelApp(const PanelData& data, const std::wstring& key) {
    auto found = std::find_if(data.apps.begin(), data.apps.end(),
                              [&](const auto& app) { return app.key == key; });
    return found == data.apps.end() ? nullptr : &*found;
}
bool PanelListFocused(const WidgetPanel& p) {
    auto root = p.content.XamlRoot();
    auto focused =
        root ? Xaml::Input::FocusManager::GetFocusedElement(root)
                   .try_as<UIElement>()
             : nullptr;
    return focused && std::find(p.shown.begin(), p.shown.end(), focused) !=
                          p.shown.end();
}
void UpdatePanelOrder(WidgetPanel& p, const PanelInput& in) {
    bool ready = in.data->appsReady;
    auto by = ready ? p.page : PanelPage::Memory;
    std::vector<const PanelApp*> apps;
    for (const auto& app : in.data->apps) {
        if (p.page != PanelPage::Gpu || app.gpu > 0 ||
            app.vramMb.value_or(0) > 0)
            apps.push_back(&app);
    }
    std::stable_sort(apps.begin(), apps.end(), [&](auto* a, auto* b) {
        bool first = PanelNotable(*a, by);
        bool second = PanelNotable(*b, by);
        return first != second ? first : PanelHeavier(*a, *b, by);
    });
    bool frozen =
        p.pointerOver || !p.selected.empty() || PanelListFocused(p);
    if (p.order.empty() || p.orderPage != p.page || p.orderReady != ready ||
        (!frozen && in.time - p.orderAt >= kPanelOrderInterval)) {
        p.order.clear();
        for (auto* app : apps)
            p.order.push_back(app->key);
        p.mainCount = static_cast<size_t>(
            std::count_if(apps.begin(), apps.end(), [&](auto* app) {
                return PanelNotable(*app, by);
            }));
        p.orderAt = in.time;
        p.orderPage = p.page;
        p.orderReady = ready;
        return;
    }
    // Between two sorts closed apps leave and new ones join at the end.
    for (size_t i = p.order.size(); i-- > 0;) {
        if (std::none_of(apps.begin(), apps.end(), [&](auto* app) {
                return app->key == p.order[i];
            })) {
            p.order.erase(p.order.begin() + i);
            p.mainCount -= i < p.mainCount;
        }
    }
    for (auto* app : apps) {
        if (std::find(p.order.begin(), p.order.end(), app->key) ==
            p.order.end())
            p.order.push_back(app->key);
    }
}
const PanelApp* PanelLeader(WidgetPanel& p, const PanelInput& in) {
    bool memory = p.page == PanelPage::Memory;
    auto reaches = [&](const PanelApp* app, double load) {
        return app && PanelAppLoad(*app, p.page) >= (memory ? 1 : load);
    };
    const PanelApp* leader =
        p.leaderPage == p.page ? FindPanelApp(*in.data, p.leader) : nullptr;
    bool named = reaches(leader, kPanelLeaderEnd);
    if (named && in.time - p.leaderAt < kPanelOrderInterval)
        return leader;
    const auto& apps = in.data->apps;
    auto found = std::min_element(
        apps.begin(), apps.end(), [&](const auto& a, const auto& b) {
            return PanelHeavier(a, b, p.page);
        });
    leader = found == apps.end() ? nullptr : &*found;
    if (!reaches(leader, named ? kPanelLeaderEnd : kPanelLeaderLoad))
        leader = nullptr;
    p.leader = leader ? leader->key : L"";
    p.leaderAt = in.time;
    p.leaderPage = p.page;
    return leader;
}

// Heading, graph and legend of the chosen resource.
struct PanelTop {
    std::wstring heading, summary, peak, line, app;
    std::wstring hardware, shortHardware;
    bool alert = false;
    std::optional<double> PanelTotals::*history = &PanelTotals::cpu;
    std::optional<double> PanelTotals::*temperature = nullptr;
    int limit = 0;  // Shown only while it is exceeded.
    PanelSeries appHistory;
};
void ShowPanelTop(WidgetPanel& p,
                  const PanelInput& in,
                  const PanelTop& top) {
    auto heading = PanelPart(p, L"Heading");
    SetTextIfChanged(heading, top.heading);
    SetPanelToolTip(heading, top.heading);
    SetTextIfChanged(PanelPart(p, L"Summary"), top.summary);
    auto hardware = PanelPart(p, L"Hardware"), peak = PanelPart(p, L"Peak");
    SetTextIfChanged(peak, top.peak);
    if (auto both = top.hardware + L"\1" + top.peak; p.hardware != both) {
        p.hardware = both;
        SetTextIfChanged(hardware, top.hardware);
        // The clock or the fan gives way to a long name.
        constexpr Size kAny{1000, 100};
        hardware.Measure(kAny);
        peak.Measure(kAny);
        if (!top.shortHardware.empty() &&
            hardware.DesiredSize().Width + peak.DesiredSize().Width + 12 >
                kPanelGraphWidth)
            SetTextIfChanged(hardware, top.shortHardware);
    }
    SetPanelToolTip(hardware, top.hardware);
    auto brush = PanelBrush(p, top.alert ? L"Critical" : L"Text2");
    if (peak.Foreground() != brush)
        peak.Foreground(brush);

    auto graph = [&](PCWSTR name, const PanelSeries& series,
                     std::optional<double> fill = {}) {
        PanelPart<XamlPath>(p, name).Data(
            PanelGraph(series, in.end, in.gap, kPanelGraphWidth, 112, fill));
    };
    auto total = PanelTotalSeries(in.totals, top.history);
    graph(L"TotalArea", total, 111.0);
    graph(L"TotalLine", total);
    graph(L"AppArea", top.appHistory, 111.0);
    graph(L"AppLine", top.appHistory);
    PanelSeries normal, hot;
    if (top.temperature)
        normal = PanelTotalSeries(in.totals, top.temperature);
    if (top.limit) {
        // Only the part above the limit changes its color; both parts share
        // the sample where the limit was crossed.
        hot = normal;
        auto above = [&](size_t i) {
            return i < hot.size() && hot[i].second &&
                   *hot[i].second >= top.limit;
        };
        for (size_t i = 0; i < hot.size(); ++i) {
            if (above(i) && above(i + 1) && (!i || above(i - 1)))
                normal[i].second.reset();
        }
        for (size_t i = hot.size(); i-- > 0;) {
            if (!above(i))
                hot[i].second.reset();
        }
    }
    graph(L"TemperatureLine", normal);
    graph(L"HotLine", hot);
    // The graph ends at 100, a limit can be higher.
    double limitTop = 111 - std::min(top.limit / 100.0, 1.0) * 110;
    auto mark = PanelPart<XamlRectangle>(p, L"LimitMark");
    auto label = PanelPart(p, L"LimitLabel");
    ShowPanelPart(mark, top.limit);
    ShowPanelPart(label, top.limit);
    Canvas::SetTop(mark, limitTop - .75);
    Canvas::SetTop(label, limitTop - 8);
    SetTextIfChanged(label, std::to_wstring(top.limit) + L"°");
    ShowPanelPart(PanelPart(p, L"Axis100"), limitTop > 16);
    ShowPanelPart(PanelPart(p, L"Axis50"),
                  !top.limit || std::abs(limitTop - 56) > 15);

    SetTextIfChanged(PanelPart(p, L"TotalLegend"), top.line);
    auto app = PanelPart(p, L"AppLegend");
    SetTextIfChanged(app, top.app);
    SetPanelToolTip(app, top.app);
    ShowPanelPart(PanelPart<StackPanel>(p, L"TotalLegendBox"),
                  !top.line.empty());
    ShowPanelPart(PanelPart<StackPanel>(p, L"AppLegendBox"), !top.app.empty());
    ShowPanelPart(PanelPart<StackPanel>(p, L"TemperatureLegendBox"),
                  std::any_of(normal.begin(), normal.end(),
                              [](const auto& s) { return s.second; }));
}

// The rows of Windows itself have fixed keys, so their names can be translated.
std::wstring PanelAppName(const PanelFormat& t, const PanelApp& app) {
    constexpr std::pair<PCWSTR, PanelString> kNames[] = {
        {L"win:system", {L"Windows and services", L"Windows і служби"}},
        {L"win:explorer", {L"Windows Explorer", L"Провідник Windows"}},
        {L"win:dwm", {L"Desktop Window Manager", L"Диспетчер вікон Windows"}},
        {L"win:search", {L"Windows Search", L"Пошук Windows"}},
        {L"win:update", {L"Windows Update", L"Оновлення Windows"}},
        {L"tools", {L"Command line tools", L"Консольні програми"}}};
    for (const auto& [key, name] : kNames) {
        if (app.key == key)
            return t(name);
    }
    return app.name;
}

// Loads are unknown until the second reading of the apps.
std::wstring PanelLoadText(const PanelFormat& t,
                           const PanelData& data,
                           double load) {
    return data.appsReady ? t.Percent(load) : L"-";
}

void UpdatePanelParts(WidgetPanel& p,
                      const PanelData& data,
                      const PanelApp& app) {
    const auto& t = p.text;
    bool memory = p.page == PanelPage::Memory;
    std::vector<const PanelAppPart*> parts;
    for (const auto& part : app.parts)
        parts.push_back(&part);
    std::stable_sort(parts.begin(), parts.end(), [&](auto* a, auto* b) {
        return memory ? a->memoryMb > b->memoryMb
               : std::round(a->cpu * 10) != std::round(b->cpu * 10)
                   ? a->cpu > b->cpu
                   : a->memoryMb > b->memoryMb;
    });
    size_t named = std::min(parts.size(), kPanelParts);
    double cpu = app.cpu, mb = app.memoryMb;
    auto fill = [&](size_t index, std::wstring label, std::wstring note,
                    double partCpu, double partMb) {
        auto first = PanelLoadText(t, data, partCpu), second = t.Memory(partMb);
        FillPanelRow(p, *p.parts[index],
                     {.label = std::move(label),
                      .note = std::move(note),
                      .second = memory ? first : second,
                      .main = memory ? second : first});
        ShowPanelPart(p.parts[index]->root, true);
    };
    for (size_t i = 0; i < named; ++i) {
        const auto& part = *parts[i];
        fill(i, part.name,
             part.processes > 1 ? t.Count(kPanelProcesses, part.processes)
                                : L"",
             part.cpu, part.memoryMb);
        cpu -= part.cpu;
        mb -= part.memoryMb;
    }
    // The last line holds the remainder, so the parts add up to the app.
    bool more = parts.size() > named;
    if (more)
        fill(named, t.Count(kPanelMoreApps, parts.size() - named), L"",
             std::max(cpu, 0.0), std::max(mb, 0.0));
    for (size_t i = named + more; i < p.parts.size(); ++i)
        ShowPanelPart(p.parts[i]->root, false);
    p.contentHeight += (named + more) * kPanelPartHeight;
}

void UpdatePanelTable(WidgetPanel& p, const PanelInput& in) {
    const auto& t = p.text;
    const auto& data = *in.data;
    auto page = p.page;
    auto label = [&](PCWSTR name) {
        return std::wstring(PanelPart(p, name).Text());
    };
    auto secondName = label(L"SecondColumn"), mainName = label(L"MainColumn");
    auto columns = [&](double cpu, double mb, double gpu,
                       std::optional<double> vram) {
        auto memory = t.Memory(mb);
        auto video = vram ? t.Memory(*vram) : std::wstring(L"-");
        auto load = PanelLoadText(t, data, cpu);
        return page == PanelPage::Memory
                   ? std::pair(load, memory)
               : page == PanelPage::Gpu
                   ? std::pair(video, in.now.gpuAvailable ? t.Percent(gpu)
                                                          : std::wstring(L"-"))
                   : std::pair(memory, load);
    };
    std::vector<UIElement> wanted;
    double restCpu = 0, restMb = 0, restGpu = 0;
    std::optional<double> restVram;
    size_t shown = p.all ? p.order.size() : p.mainCount;
    for (size_t i = 0; i < p.order.size(); ++i) {
        const auto* app = FindPanelApp(data, p.order[i]);
        if (!app)
            continue;
        if (i >= p.mainCount) {
            restCpu += app->cpu;
            restMb += app->memoryMb;
            restGpu += app->gpu;
            if (app->vramMb)
                restVram = restVram.value_or(0) + *app->vramMb;
        }
        if (i >= shown)
            continue;
        bool selected = p.selected == app->key;
        bool family = app->programs > 1 && page != PanelPage::Gpu;
        bool expanded = selected && family;
        auto [second, main] =
            columns(app->cpu, app->memoryMb, app->gpu, app->vramMb);
        auto name = PanelAppName(t, *app);
        auto processes = t.Count(kPanelProcesses, app->processes);
        auto& row = PanelRowFor(p, app->key);
        FillPanelRow(
            p, row,
            {.label = name,
             // The long name of Windows leaves no room for it.
             .note = expanded && !app->isWindows ? processes : L"",
             .second = second,
             .main = main,
             .chevron = !family    ? L""
                        : expanded ? L"\uE70E"
                                   : L"\uE70D",
             .muted = data.appsReady && PanelAppLoad(*app, page) <= 0,
             .selected = selected,
             .windows = app->isWindows,
             .icon = &app->iconSource,
             .narrator = name + L", " + mainName + L" " + main + L", " +
                         secondName + L" " + second +
                         (family     ? L", " + t(expanded ? kPanelExpanded
                                                          : kPanelCollapsed)
                          : selected ? L", " + t(kPanelChosen)
                                     : L"")});
        wanted.push_back(row.root);
        p.contentHeight += kPanelRowHeight;
        if (expanded) {
            UpdatePanelParts(p, data, *app);
            wanted.push_back(p.partList);
        }
    }
    double ownCpu = data.finishedCpu + data.interruptsCpu;
    if (page == PanelPage::Cpu && p.all) {
        for (auto [key, name, value] :
             {std::tuple(L"\1finished", kPanelFinished, data.finishedCpu),
              std::tuple(L"\1interrupts", kPanelInterrupts,
                         data.interruptsCpu)}) {
            auto& row = PanelRowFor(p, key);
            auto load = PanelLoadText(t, data, value);
            FillPanelRow(p, row,
                         {.label = t(name),
                          .main = load,
                          .muted = std::llround(value * 10) == 0,
                          .enabled = false,
                          .narrator = t(name) + L", " + load});
            wanted.push_back(row.root);
            p.contentHeight += kPanelRowHeight;
        }
    }
    ShowPanelList(p, wanted);

    // The pinned rows make the list add up to the total.
    size_t rest = p.order.size() - p.mainCount;
    bool cpu = page == PanelPage::Cpu;
    auto [second, main] =
        columns(restCpu + ownCpu, restMb, restGpu, restVram);
    auto name = rest ? t.Count(kPanelMoreApps, rest) : t(kPanelSystem);
    if (cpu && rest)
        name = t(kPanelAndSystem, {name});
    FillPanelRow(p, *p.restRow,
                 {.label = name,
                  .second = second,
                  .main = main,
                  .chevron = p.all ? L"\uE70E" : L"\uE70D",
                  .strong = false,
                  .narrator = name + L", " + mainName + L" " + main + L", " +
                              secondName + L" " + second + L", " +
                              t(p.all ? kPanelExpanded : kPanelCollapsed)});
    ShowPanelPart(p.restRow->root, cpu || rest);
    if (page == PanelPage::Memory) {
        auto shared = t.Memory(data.systemMemoryMb);
        FillPanelRow(p, *p.sharedRow,
                     {.label = t(kPanelShared),
                      .main = shared,
                      .strong = false,
                      .enabled = false,
                      .narrator = t(kPanelShared) + L", " + shared});
    }
}

void ShowPanelDrives(WidgetPanel& p, const PanelInput& in) {
    const auto& t = p.text;
    std::vector<const PanelDisk*> disks;
    if (in.data) {
        for (const auto& disk : in.data->disks)
            disks.push_back(&disk);
    }
    std::stable_sort(disks.begin(), disks.end(), [](auto* a, auto* b) {
        return a->volumes.empty() != b->volumes.empty()
                   ? b->volumes.empty()
                   : a->volumes < b->volumes;
    });
    std::vector<UIElement> wanted;
    for (size_t i = 0; i < disks.size(); ++i) {
        const auto& disk = *disks[i];
        if (i == p.drives.size())
            p.drives.push_back(MakePanelRow(p, L"Drive"));
        auto& row = *p.drives[i];
        row.root.as<Grid>().BorderThickness({0, i ? 1.0 : 0.0, 0, 0});
        FillPanelRow(
            p, row,
            {.label = (disk.volumes.empty() ? disk.model : disk.volumes) +
                      (!disk.ssd   ? L""
                       : *disk.ssd ? L" SSD"
                                   : L" HDD"),
             .note = disk.totalGb > 0
                         ? t(kPanelFree, {t.Number(disk.freeGb, 0),
                                          t.Number(disk.totalGb, 0)})
                         : L"",
             .second = disk.temp ? t(kPanelDegrees,
                                     {FormatFixed(*disk.temp, 0)})
                                 : t(kPanelNone),
             .main = disk.active ? FormatPercent(*disk.active) : L"-"});
        row.used.Width(disk.totalGb > 0
                           ? 150 * std::clamp(1 - disk.freeGb / disk.totalGb,
                                              0.0, 1.0)
                           : 0);
        wanted.push_back(row.root);
        p.contentHeight += kPanelDriveHeight;
    }
    ShowPanelList(p, wanted);
}

// The names and the memory of the apps are known a second before their loads.
bool PanelListReady(const WidgetPanel& p, const PanelInput& in) {
    return in.data && (in.data->appsReady || (!in.data->apps.empty() &&
                                              p.page != PanelPage::Gpu));
}

PanelTop DescribePanelTop(WidgetPanel& p, const PanelInput& in) {
    const auto& t = p.text;
    const auto& now = in.now;
    const auto* data = in.data.get();
    PanelTop top;
    auto peak = [&](std::optional<double> PanelTotals::*field) {
        std::optional<double> result;
        for (const auto& sample : in.totals) {
            if (sample.*field)
                result = std::max(result.value_or(0), *(sample.*field));
        }
        return result;
    };
    auto peakText = [&](PanelString pattern) {
        auto load = peak(top.history);
        if (!load)
            return std::wstring();
        auto value = FormatPercent(*load);
        if (auto heat = top.temperature ? peak(top.temperature) : std::nullopt)
            value = t(kPanelPeakPair, {value, FormatFixed(*heat, 0)});
        return t(pattern, {value});
    };
    // How long the temperature has stayed above its limit until now.
    auto heat = [&](AlertLevel level, int limit) {
        if (level != AlertLevel::Critical)
            return;
        top.limit = limit;
        SampleTime since = in.end;
        bool above = false, whole = true;
        for (size_t i = in.totals.size(); i-- > 0;) {
            auto value = in.totals[i].*top.temperature;
            if (!value || *value < limit) {
                whole = false;
                break;
            }
            above = true;
            since = in.totals[i].at;
        }
        auto seconds =
            std::chrono::round<std::chrono::seconds>(in.end - since).count();
        if (!above)
            return;
        top.alert = true;
        top.peak = whole && seconds >= 58
                       ? t(kPanelAboveLong, {std::to_wstring(limit)})
                       : t(kPanelAbove, {std::to_wstring(limit),
                                         std::to_wstring(seconds)});
    };
    const PanelApp* selected =
        data && !p.selected.empty() ? FindPanelApp(*data, p.selected) : nullptr;
    bool ready = data && data->appsReady;
    const PanelApp* app = selected ? selected
                          : (ready && p.page != PanelPage::Disk) ||
                                  (p.page == PanelPage::Memory &&
                                   PanelListReady(p, in))
                              ? PanelLeader(p, in)
                              : nullptr;
    auto across = [&] {
        auto name = PanelAppName(t, *selected);
        // These two rows hold programs that nobody started together.
        bool family = selected->programs > 1 && !selected->isWindows &&
                      selected->key != L"tools" && selected->key != L"wsl";
        top.heading = family ? t(kPanelFamily, {name}) : name;
        top.summary = t(kPanelAcross,
                        {PanelLoadText(t, *data, selected->cpu),
                         t.Memory(selected->memoryMb),
                         now.gpuAvailable
                             ? PanelLoadText(t, *data, selected->gpu)
                             : L"-"});
    };
    // Without a leading app the total decides: it can consist of many small
    // loads, finished programs or the work of a driver.
    auto load = [&](PanelString name, PanelString idle, std::wstring usage,
                    PanelString pattern, double share,
                    std::optional<double> total) {
        p.idle = total && *total < (p.idle ? kPanelIdleEnd : kPanelIdleLoad);
        if (app && total) {
            top.heading = t(kPanelTopLoad, {PanelAppName(t, *app)});
            top.summary =
                t(pattern, {FormatPercent(share), FormatPercent(*total)});
        } else {
            top.heading = t(!total   ? name
                            : p.idle ? idle
                                     : kPanelNoLeader);
            top.summary = std::move(usage);
        }
    };
    if (p.page == PanelPage::Cpu) {
        top.temperature = &PanelTotals::cpuTemp;
        // The apps add up to the engine's total, a mean of the last seconds.
        double total = ready ? data->cpu : now.cpu;
        auto busy = ready || now.cpuAvailable
                        ? t(kPanelInUse, {FormatPercent(total)})
                        : std::wstring(L"-");
        if (selected)
            across();
        else
            load(kPanelCpu, kPanelCpuIdle, busy, kPanelShare,
                 app ? app->cpu : 0,
                 ready ? std::optional(total) : std::nullopt);
        if (data) {
            top.shortHardware = data->cpuName;
            top.hardware = data->cpuGhz > 0
                               ? t(kPanelClock, {data->cpuName,
                                                 t.Number(data->cpuGhz, 1)})
                               : data->cpuName;
        }
        top.peak = peakText(kPanelPeak);
        heat(in.cpu, in.settings->cpuCriticalTemp);
        top.line = t(kPanelTotal);
        if (app) {
            top.app = PanelAppName(t, *app);
            for (const auto& [at, value] : app->cpuHistory)
                top.appHistory.emplace_back(at, value);
        }
    } else if (p.page == PanelPage::Memory) {
        top.history = &PanelTotals::ram;
        auto used = t.Number(now.ramUsedGb, 1);
        if (selected) {
            across();
        } else if (app) {
            top.heading = t(kPanelTopMemory, {PanelAppName(t, *app)});
            auto memory = t.Memory(app->memoryMb);
            top.summary = now.ramAvailable
                              ? t(kPanelMemoryShare, {memory, used})
                              : memory;
        } else {
            top.heading = t(kPanelMemory);
            top.summary =
                now.ramAvailable
                    ? t(kPanelInUse, {t(kPanelGb, {used})})
                    : L"-";
        }
        if (now.ramAvailable)
            top.hardware = t(
                kPanelMemoryTotal,
                {t.Number(now.ramTotalGb, 1),
                 t.Number(std::max(now.ramTotalGb - now.ramUsedGb, 0.0), 1)});
        top.peak = peakText(kPanelPeak);
        top.line = t(kPanelMemoryLine);
    } else if (p.page == PanelPage::Gpu) {
        top.history = &PanelTotals::gpu;
        top.temperature = &PanelTotals::gpuTemp;
        if (selected)
            across();
        else
            load(kPanelGpu, kPanelGpuIdle,
                 now.vramAvailable
                     ? t(kPanelVramUse, {t.Number(now.vramUsedGb, 1),
                                         t.Number(now.vramTotalGb, 1)})
                     : L"-",
                 kPanelGpuShare, app ? app->gpu : 0,
                 ready && now.gpuAvailable ? std::optional(data->gpu)
                                           : std::nullopt);
        if (data) {
            top.shortHardware = data->gpuName;
            top.hardware =
                data->gpuFanRpm
                    ? t(kPanelFan, {data->gpuName,
                                    FormatFixed(*data->gpuFanRpm, 0)})
                    : data->gpuName;
        }
        top.peak = peakText(kPanelShortPeak);
        heat(in.gpu, in.settings->gpuCriticalTemp);
        top.line = t(kPanelTotal);
    } else {
        top.history = &PanelTotals::disk;
        const PanelDisk* main = nullptr;
        if (data) {
            for (const auto& disk : data->disks) {
                if (!main || disk.system)
                    main = &disk;
            }
        }
        top.heading = t(kPanelDisk);
        top.summary = L"-";
        if (main) {
            auto name = main->volumes.empty() ? main->model : main->volumes;
            if (main->active) {
                top.heading = t(kPanelDiskSpeed, {t.Number(main->writeMb, 0),
                                                  t.Number(main->readMb, 0)});
                top.summary =
                    t(kPanelDiskBusy, {name, FormatPercent(*main->active)});
            }
            top.hardware = main->model;
            top.line = t(kPanelDiskLine, {name});
        }
        top.peak = peakText(kPanelPeak);
    }
    return top;
}

bool PanelHasGraph(const WidgetPanel& p) {
    return p.height >= kPanelLowHeight;
}
void UpdatePanelPage(WidgetPanel& p, const PanelInput& in) {
    const auto& t = p.text;
    bool disk = p.page == PanelPage::Disk;
    bool ready = PanelListReady(p, in);
    if (ready && !disk) {
        UpdatePanelOrder(p, in);
        // The heading must not stay with an app that is not in the list.
        auto end = p.order.begin() + (p.all ? p.order.size() : p.mainCount);
        if (std::find(p.order.begin(), end, p.selected) == end)
            p.selected.clear();
    }
    ShowPanelTop(p, in, DescribePanelTop(p, in));

    auto [name, second, main] =
        disk ? std::tuple(kPanelDisk, kPanelTemperature, kPanelActivity)
        : p.page == PanelPage::Memory
            ? std::tuple(kPanelApp, kPanelCpu, kPanelMemory)
        : p.page == PanelPage::Gpu
            ? std::tuple(kPanelApp, kPanelVram, kPanelGpu)
            : std::tuple(kPanelApp, kPanelMemory, kPanelCpu);
    SetTextIfChanged(PanelPart(p, L"NameColumn"), t(name));
    SetTextIfChanged(PanelPart(p, L"SecondColumn"), t(second));
    SetTextIfChanged(PanelPart(p, L"MainColumn"), t(main));

    p.contentHeight = 0;
    if (disk) {
        ShowPanelDrives(p, in);
    } else if (ready) {
        UpdatePanelTable(p, in);
    } else {
        ShowPanelList(p, {});
    }
    // A slow first reading shows empty rows; a missing one is told in words.
    bool missing = disk ? !in.data || in.data->disks.empty() : !ready;
    bool failed = missing && in.time - p.openedAt > std::chrono::seconds(10);
    ShowPanelPart(PanelPart<XamlPath>(p, L"Loading"),
                  !disk && missing && !failed);
    auto message = PanelPart(p, L"NoApps");
    SetTextIfChanged(message, t(disk ? kPanelNoDrives : kPanelNoApps));
    ShowPanelPart(message, failed);
    bool memory = p.page == PanelPage::Memory;
    bool rest = memory || p.page == PanelPage::Cpu ||
                p.order.size() > p.mainCount;
    ShowPanelPart(PanelPart<Border>(p, L"RestBox"), !disk && ready && rest);
    ShowPanelPart(p.sharedRow->root, memory);

    double space = p.height - 2 - kPanelTopHeight - 8 +
                   (PanelHasGraph(p) ? 0 : kPanelGraphHeight);
    double pinned = 0;
    auto note = PanelPart(p, L"DiskNote");
    ShowPanelPart(note, disk && in.data);
    if (disk && in.data) {
        auto leader = in.data->diskLeader;
        for (const auto& app : in.data->apps) {
            if (app.name == leader)
                leader = PanelAppName(t, app);
        }
        if (!leader.empty())
            leader = t(kPanelDiskLeader, {leader});
        SetTextIfChanged(note, leader + t(kPanelDiskNote));
        pinned = 12 + 3 * 16;
    } else if (!disk) {
        pinned = 4 + kPanelRowHeight * (memory ? 2 : 1);
    }
    double rows = disk ? kPanelDriveHeight : kPanelRowHeight;
    double list = std::max(space - pinned, rows);
    // Full height fits whole rows; a drive list only takes what it needs.
    list = std::min(list, disk ? std::max(p.contentHeight, rows)
                               : 7 * kPanelRowHeight);
    if (!disk && p.height >= kPanelHeight)
        list = std::floor(list / rows) * rows;
    if (p.listHeight != list) {
        p.listHeight = list;
        PanelPart<Grid>(p, L"ListArea").Height(list);
    }
    UpdatePanelThumb(p);
}

void UpdatePanel(WidgetPanel& p) {
    auto in = ReadPanelInput(p);
    UpdatePanelPalette(p, in.settings);
    UpdatePanelRail(p, in);
    UpdatePanelPage(p, in);
    p.renderedData = in.data;
    p.renderedAt = in.time;
}

// ----- Panel lifetime --------------------------------------------------------
std::unique_ptr<PanelRowView> MakePanelRow(WidgetPanel& p, PCWSTR name) {
    auto row = std::make_unique<PanelRowView>();
    auto root = LoadPanelTemplate(p, name);
    auto part = [&](PCWSTR part) { return root.FindName(part); };
    row->root = root;
    row->label = part(L"Label").as<Documents::Run>();
    row->note = part(L"Note").as<Documents::Run>();
    row->caption = part(L"Caption").as<TextBlock>();
    row->second = part(L"Second").as<TextBlock>();
    row->main = part(L"Main").as<TextBlock>();
    row->iconBox = part(L"IconBox").try_as<FrameworkElement>();
    row->used = part(L"Used").try_as<FrameworkElement>();
    row->icon = part(L"Icon").try_as<Image>();
    row->outline = part(L"Outline").try_as<XamlPath>();
    row->chevron = part(L"Chevron").try_as<TextBlock>();
    row->gear = part(L"Gear").try_as<TextBlock>();
    if (auto button = root.try_as<Button>()) {
        auto token = button.Click([&p, row = row.get()](auto&&, auto&&) {
            PanelGuard(L"opening a row", [&] { ClickPanelRow(p, row->key); });
        });
        p.revokers.push_back([button, token] { button.Click(token); });
    }
    return row;
}

// Stops everything that runs only while the panel is open. Waits for nothing,
// because the taskbar would wait too. Safe to repeat.
// False if the panel was closed already. Uses no XAML.
bool MarkPanelClosed(WidgetPanel& p) {
    if (!p.open)
        return false;
    p.open = false;
    p.pointerOver = false;
    p.closedAt = SampleTime::clock::now();
    if (p.iconJob)
        p.iconJob->stop = true;
    {
        std::lock_guard lock(g_openPanelMutex);
        if (g_openPanel == &p) {
            g_openPanel = nullptr;
            StopPanelSampler();
        }
    }
    p.renderedData = nullptr;
    return true;
}
void EndPanel(WidgetPanel& p) {
    if (MarkPanelClosed(p))
        PanelGuard(L"stopping its timer", [&] { p.timer.Stop(); });
}
void HidePanel(WidgetPanel& p) {
    EndPanel(p);
    PanelGuard(L"closing", [&] { p.flyout.Hide(); });
}
void CloseOpenPanel() {
    ++g_panelEpoch;  // A panel on another taskbar thread sees this in its tick.
    if (g_widgetPanel && g_widgetPanel->open)
        HidePanel(*g_widgetPanel);
}

void TickPanel(WidgetPanel& p) {
    if (!p.open)
        return;
    auto now = SampleTime::clock::now();
    if (g_unloading || p.epoch != g_panelEpoch || !p.button.XamlRoot() ||
        p.host.Visibility() != Visibility::Visible ||
        (!p.flyout.IsOpen() && now - p.openedAt > std::chrono::seconds(1))) {
        HidePanel(p);
        return;
    }
    // Look often and draw once a second, right after a sample arrives.
    UpdatePanelIcons(p);
    if (now - p.renderedAt >= std::chrono::seconds(1) ||
        LatestPanelData() != p.renderedData)
        UpdatePanel(p);
}

void ScrollPanelList(const WidgetPanel& p, double offset) {
    auto list = PanelPart<ScrollViewer>(p, L"List");
    list.UpdateLayout();
    list.ChangeView(nullptr, offset, nullptr, true);
}
void SelectPanelPage(WidgetPanel& p, PanelPage page) {
    if (p.page == page)
        return;
    p.page = page;
    p.all = p.idle = false;
    if (p.open) {
        UpdatePanel(p);
        ScrollPanelList(p, 0);
    }
}
void ClickPanelRow(WidgetPanel& p, std::wstring key) {
    if (!p.open)
        return;
    bool rest = key == kPanelRestKey;
    if (rest)
        p.all = !p.all;
    else
        p.selected = p.selected == key ? L"" : key;
    UpdatePanel(p);
    if (rest)
        ScrollPanelList(p, p.all ? p.mainCount * kPanelRowHeight -
                                       p.listHeight / 2
                                 : 0);
    else if (!p.selected.empty() &&
             std::find(p.shown.begin(), p.shown.end(),
                       UIElement(p.partList)) != p.shown.end())
        p.partList.StartBringIntoView();
}

// Up, Down, Home and End inside a group; Tab moves between the groups.
void MovePanelFocus(const std::vector<Control>& items,
                    Xaml::Input::KeyRoutedEventArgs const& args) {
    using Windows::System::VirtualKey;
    auto key = args.Key();
    if (items.empty() ||
        (key != VirtualKey::Up && key != VirtualKey::Down &&
         key != VirtualKey::Home && key != VirtualKey::End))
        return;
    args.Handled(true);
    auto focused =
        Xaml::Input::FocusManager::GetFocusedElement(items[0].XamlRoot())
            .try_as<Control>();
    size_t last = items.size() - 1;
    size_t index = std::find(items.begin(), items.end(), focused) -
                   items.begin();
    index = key == VirtualKey::Home || index > last ? 0
            : key == VirtualKey::End                ? last
            : key == VirtualKey::Down ? std::min(index + 1, last)
                                      : index - (index > 0);
    items[index].Focus(FocusState::Keyboard);
    if (auto radio = items[index].try_as<RadioButton>())
        radio.IsChecked(true);
}

void BuildPanel(WidgetPanel& p) {
    p.text = {PanelInUkrainian(), PanelDecimalSeparator()};
    const auto& t = p.text;
    p.content = Markup::XamlReader::Load(kPanelXaml).as<Grid>();
    Automation::AutomationProperties::SetName(p.content, t(kPanelTitle));

    auto alarm = [&](Grid parent) {
        auto element = LoadPanelTemplate(p, L"Alarm").as<Border>();
        parent.Children().Append(element);
        return element;
    };
    auto rail = PanelPart<StackPanel>(p, L"Rail");
    Automation::AutomationProperties::SetName(rail, t(kPanelResources));
    constexpr PanelString kNames[] = {kPanelCpu, kPanelMemory, kPanelDisk,
                                      kPanelGpu};
    for (uint32_t i = 0; i < p.resources.size(); ++i) {
        auto& view = p.resources[i];
        auto button = LoadPanelTemplate(p, L"Resource").as<RadioButton>();
        view.button = button;
        view.label = button.FindName(L"Label").as<TextBlock>();
        view.value = button.FindName(L"Value").as<TextBlock>();
        view.side = button.FindName(L"Side").as<TextBlock>();
        view.mini = button.FindName(L"Mini").as<Canvas>();
        view.area = button.FindName(L"Area").as<XamlPath>();
        view.line = button.FindName(L"Line").as<XamlPath>();
        view.alarm = alarm(button.FindName(L"Reading").as<Grid>());
        view.label.Text(t(kNames[i]));
        auto token = button.Checked([&p, i](auto&&, auto&&) {
            PanelGuard(L"choosing a resource",
                       [&] { SelectPanelPage(p, static_cast<PanelPage>(i)); });
        });
        p.revokers.push_back([button, token] { button.Checked(token); });
        rail.Children().InsertAt(i, button);
    }
    p.vramAlarm = alarm(PanelPart<Grid>(p, L"VramRow"));
    for (auto [name, text] :
         {std::pair(L"VramLabel", kPanelVram),
          std::pair(L"NetworkLabel", kPanelNetwork),
          std::pair(L"TaskManagerLabel", kPanelTaskManager),
          std::pair(L"MoveLabel", kPanelMove),
          std::pair(L"TemperatureLegend", kPanelTemperatureLine)})
        PanelPart(p, name).Text(t(text));

    auto list = PanelPart<StackPanel>(p, L"Rows");
    auto rest = PanelPart<StackPanel>(p, L"Rest");
    Automation::AutomationProperties::SetName(list, t(kPanelApps));
    p.restRow = MakePanelRow(p, L"Row");
    p.restRow->key = kPanelRestKey;
    p.sharedRow = MakePanelRow(p, L"Row");
    p.partList = StackPanel();
    for (size_t i = 0; i <= kPanelParts; ++i) {
        p.parts.push_back(MakePanelRow(p, L"Part"));
        p.partList.Children().Append(p.parts.back()->root);
    }
    rest.Children().Append(p.restRow->root);
    rest.Children().Append(p.sharedRow->root);

    auto command = [&](PCWSTR name, PanelString text, void (*action)()) {
        auto button = PanelPart<Button>(p, name);
        Automation::AutomationProperties::SetName(button, t(text));
        auto token = button.Click([&p, action](auto&&, auto&&) {
            HidePanel(p);
            PanelGuard(L"a command", action);
        });
        p.revokers.push_back([button, token] { button.Click(token); });
    };
    command(L"TaskManager", kPanelTaskManager, [] {
        wchar_t path[MAX_PATH + 16]{};
        UINT length = GetSystemDirectoryW(path, MAX_PATH);
        if (!length || length >= MAX_PATH)
            return;
        wcscat_s(path, L"\\taskmgr.exe");
        // The shell's own thread waits for a possible elevation prompt.
        SHELLEXECUTEINFOW info{};
        info.cbSize = sizeof(info);
        info.fMask = SEE_MASK_ASYNCOK | SEE_MASK_FLAG_NO_UI;
        info.lpFile = path;
        info.nShow = SW_SHOWNORMAL;
        if (!ShellExecuteExW(&info))
            Wh_Log(L"Cannot start Task Manager: Win32 error %u",
                   GetLastError());
    });
    // The same path as the hotkey: the editor runs on the main taskbar thread.
    command(L"Move", kPanelMove, [] {
        if (HWND window = g_placementControlWindow)
            PostMessageW(window, WM_HOTKEY, kMoveHotkeyId, 0);
    });

    auto keys = [&](UIElement element, auto&& items) {
        // A radio button keeps the arrows for itself, so look before it does.
        auto token = element.PreviewKeyDown(
            [items](auto&&, Xaml::Input::KeyRoutedEventArgs const& args) {
                PanelGuard(L"moving the focus",
                           [&] { MovePanelFocus(items(), args); });
            });
        p.revokers.push_back(
            [element, token] { element.PreviewKeyDown(token); });
    };
    keys(rail, [&p] {
        std::vector<Control> items;
        for (const auto& view : p.resources)
            items.push_back(view.button);
        return items;
    });
    auto rows = [&p] {
        std::vector<Control> items;
        for (const auto& element : p.shown) {
            if (auto button = element.try_as<Button>();
                button && button.IsEnabled())
                items.push_back(button);
        }
        if (p.restRow->root.Visibility() == Visibility::Visible)
            items.push_back(p.restRow->root.as<Button>());
        return items;
    };
    keys(list, rows);
    keys(rest, rows);

    auto area = PanelPart<Grid>(p, L"ListArea");
    auto entered = area.PointerEntered(
        [&p](auto&&, auto&&) { p.pointerOver = true; });
    p.revokers.push_back([area, entered] { area.PointerEntered(entered); });
    auto exited = area.PointerExited(
        [&p](auto&&, auto&&) { p.pointerOver = false; });
    p.revokers.push_back([area, exited] { area.PointerExited(exited); });
    auto scroller = PanelPart<ScrollViewer>(p, L"List");
    auto scrolled = scroller.ViewChanged([&p](auto&&, auto&&) {
        PanelGuard(L"scrolling", [&] { UpdatePanelThumb(p); });
    });
    p.revokers.push_back(
        [scroller, scrolled] { scroller.ViewChanged(scrolled); });

    p.timer = DispatcherTimer();
    p.timer.Interval(std::chrono::milliseconds(250));
    auto tick = p.timer.Tick([&p](auto&&, auto&&) {
        PanelGuard(L"an update", [&] { TickPanel(p); });
    });
    p.revokers.push_back([timer = p.timer, tick] { timer.Tick(tick); });

    p.flyout = Flyout();
    p.flyout.ShouldConstrainToRootBounds(false);
    p.flyout.FlyoutPresenterStyle(
        p.content.Resources().Lookup(box_value(L"Presenter")).as<Style>());
    p.flyout.Content(p.content);
    auto opened = p.flyout.Opened([&p](auto&&, auto&&) {
        PanelGuard(L"focusing", [&] {
            p.resources[static_cast<size_t>(p.page)].button.Focus(
                p.button.FocusState() == FocusState::Keyboard
                    ? FocusState::Keyboard
                    : FocusState::Programmatic);
        });
    });
    p.revokers.push_back(
        [flyout = p.flyout, opened] { flyout.Opened(opened); });
    auto closed = p.flyout.Closed([&p](auto&&, auto&&) {
        // The event of the previous closing can arrive after a quick reopening.
        PanelGuard(L"closing", [&] {
            if (!p.flyout.IsOpen())
                EndPanel(p);
        });
    });
    p.revokers.push_back(
        [flyout = p.flyout, closed] { flyout.Closed(closed); });
}

// A low screen gets a shorter list and a rail without the small graphs, a very
// low one also loses the large graph.
void SizePanel(const WidgetPanel& p) {
    p.content.Height(p.height - 2);
    bool graphs = p.height >= kPanelHeight - 14;
    for (const auto& view : p.resources) {
        ShowPanelPart(view.mini, graphs);
        view.button.Height(graphs ? 90 : 64);
    }
    ShowPanelPart(PanelPart<Canvas>(p, L"Graph"), PanelHasGraph(p));
    ShowPanelPart(PanelPart<StackPanel>(p, L"Legend"), PanelHasGraph(p));
}

// Centers the panel on the widget, between the screen edges.
Primitives::FlyoutShowOptions PlacePanel(WidgetPanel& p) {
    auto bounds = p.button.TransformToVisual(nullptr).TransformBounds(
        {0, 0, static_cast<float>(p.button.ActualWidth()),
         static_cast<float>(p.button.ActualHeight())});
    double x = bounds.Width / 2, y = -bounds.Y - kPanelGap;
    auto placement = Primitives::FlyoutPlacementMode::Top;
    p.height = kPanelHeight;
    ScopedPhysicalDpi physicalCoordinates;
    HWND window = p.window ? p.window : g_taskbarWindow.load();
    RECT bar{};
    POINT origin{};
    MONITORINFO monitor{};
    monitor.cbSize = sizeof(monitor);
    double scale = p.button.XamlRoot().RasterizationScale();
    if (window && scale > 0 && GetClientRect(window, &bar) &&
        ClientToScreen(window, &origin) &&
        GetMonitorInfoW(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST),
                        &monitor)) {
        const RECT& work = monitor.rcWork;
        double center = origin.x / scale + bounds.X + bounds.Width / 2;
        double first = work.left / scale + kPanelGap + kPanelWidth / 2;
        double last = work.right / scale - kPanelGap - kPanelWidth / 2;
        x += std::clamp(center, first, std::max(first, last)) - center;
        double top = origin.y / scale, bottom = top + bar.bottom / scale;
        double above = top - monitor.rcMonitor.top / scale;
        double below = monitor.rcMonitor.bottom / scale - bottom;
        if (below > above) {  // A taskbar moved to the top edge.
            placement = Primitives::FlyoutPlacementMode::Bottom;
            y = bar.bottom / scale - bounds.Y + kPanelGap;
        }
        p.height = std::clamp(std::max(above, below) - 2 * kPanelGap, 320.0,
                              kPanelHeight);
    }
    Primitives::FlyoutShowOptions options;
    options.Placement(placement);
    options.Position(Point{static_cast<float>(x), static_cast<float>(y)});
    return options;
}

// Handlers above the first `kept` ones. False if one of them stays.
bool RemovePanelHandlers(WidgetPanel& p, size_t kept) {
    while (p.revokers.size() > kept) {
        try {
            p.revokers.back()();
        } catch (...) {
            Wh_Log(L"Removing a details panel handler failed: %08X",
                   static_cast<unsigned>(winrt::to_hresult()));
            return false;
        }
        p.revokers.pop_back();
    }
    return true;
}

void TogglePanel(WidgetPanel& p) {
    if (p.open) {
        HidePanel(p);
        return;
    }
    auto now = SampleTime::clock::now();
    // The press that dismissed the panel can also reach the button.
    if (g_unloading || now - p.closedAt < std::chrono::milliseconds(250))
        return;
    CancelMoveEditor();
    if (!p.flyout) {
        try {
            BuildPanel(p);
        } catch (...) {
            // Only the button and its handler stay; the next click starts anew.
            RemovePanelHandlers(p, 1);
            WidgetPanel empty;
            empty.window = p.window;
            empty.host = p.host;
            empty.button = p.button;
            empty.revokers = std::move(p.revokers);
            p = std::move(empty);
            throw;
        }
    }
    auto options = PlacePanel(p);
    SizePanel(p);
    double scale = p.button.XamlRoot().RasterizationScale();
    if (p.iconScale != scale)
        p.icons.clear();
    p.iconScale = scale;
    // A theme that places the widget itself leaves nothing to move.
    auto root = VisualTreeHelper::GetParent(p.host).try_as<Grid>();
    ShowPanelPart(PanelPart<Button>(p, L"Move"),
                  !root || !ThemePlacesWidget(root, p.host));

    p.open = true;
    p.openedAt = now;
    p.epoch = ++g_panelEpoch;  // Closes a panel on another taskbar.
    p.selected.clear();
    p.order.clear();
    p.leader.clear();
    p.all = p.pointerOver = p.idle = false;
    p.networkLabel = true;
    try {
        {
            std::lock_guard lock(g_openPanelMutex);
            g_openPanel = &p;
            if (!StartPanelSampler())
                Wh_Log(L"Details panel: apps are unavailable");
        }
        auto in = ReadPanelInput(p);
        p.page = in.cpu == AlertLevel::Critical   ? PanelPage::Cpu
                 : in.ram == AlertLevel::Critical ? PanelPage::Memory
                 : in.gpu == AlertLevel::Critical ? PanelPage::Gpu
                                                  : PanelPage::Cpu;
        p.resources[static_cast<size_t>(p.page)].button.IsChecked(true);
        UpdatePanel(p);
        p.flyout.ShowAt(p.button, options);
        ScrollPanelList(p, 0);
        p.timer.Start();
    } catch (...) {
        HidePanel(p);
        throw;
    }
}

bool DetachPanel(WidgetPanel*& panel, bool xamlIsGone) {
    if (!panel)
        return true;
    auto& p = *panel;
    EndPanel(p);
    LeavePanelIcons(p);
    if (xamlIsGone) {
        delete panel;
        panel = nullptr;
        return true;
    }
    // Keep the panel and the remaining handlers if one cannot be removed, so
    // its owner can retry before the module goes away.
    if (!RemovePanelHandlers(p, 0))
        return false;
    PanelGuard(L"removing it", [&] {
        if (p.flyout) {
            p.flyout.Hide();
            p.flyout.Content(nullptr);
        }
    });
    PanelGuard(L"removing its button", [&] {
        p.host.IsHitTestVisible(false);
        uint32_t index = 0;
        if (p.host.Children().IndexOf(p.button, index))
            p.host.Children().RemoveAt(index);
    });
    delete panel;
    panel = nullptr;
    return true;
}

// The thread of its taskbar has ended. The panel stays in memory, because only
// that thread could release its elements.
void AbandonPanel(WidgetPanel*& panel) {
    if (auto* left = std::exchange(panel, nullptr)) {
        MarkPanelClosed(*left);
        LeavePanelIcons(*left);
    }
}

// The button lies under the readings, so they look the same. It is the only
// part of the widget that takes the mouse, and only with the setting on.
constexpr PCWSTR kPanelButtonXaml = LR"(<Button
xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation'
xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml'
x:Name='TaskbarSystemInfoButton' Canvas.ZIndex='-1' MinWidth='0' MinHeight='0'
HorizontalAlignment='Stretch' VerticalAlignment='Stretch' UseSystemFocusVisuals='True'>
<Button.Template><ControlTemplate TargetType='Button'>
<Grid Background='Transparent'>
<VisualStateManager.VisualStateGroups><VisualStateGroup x:Name='CommonStates'>
<VisualState x:Name='Normal'/>
<VisualState x:Name='PointerOver'><VisualState.Setters><Setter Target='Fill.Opacity' Value='0.07'/></VisualState.Setters></VisualState>
<VisualState x:Name='Pressed'><VisualState.Setters><Setter Target='Fill.Opacity' Value='0.04'/></VisualState.Setters></VisualState>
<VisualState x:Name='Disabled'/>
</VisualStateGroup></VisualStateManager.VisualStateGroups>
<Border x:Name='Fill' CornerRadius='4' Opacity='0' Background='{ThemeResource SystemControlForegroundBaseHighBrush}'/>
</Grid></ControlTemplate></Button.Template></Button>)";

bool SyncPanel(WidgetPanel*& panel,
               HWND window,
               Grid host,
               const ModSettings& settings) {
    if (!settings.detailsPanel || g_unloading)
        return DetachPanel(panel);
    if (panel || !host)
        return true;
    auto created = std::make_unique<WidgetPanel>();
    try {
        created->window = window;
        created->host = host;
        auto button =
            Markup::XamlReader::Load(kPanelButtonXaml).as<Button>();
        created->button = button;
        Automation::AutomationProperties::SetName(
            button, PanelInUkrainian() ? kPanelTitle.uk : kPanelTitle.en);
        auto token = button.Click([p = created.get()](auto&&, auto&&) {
            PanelGuard(L"opening", [&] { TogglePanel(*p); });
        });
        created->revokers.push_back([button, token] { button.Click(token); });
        panel = created.release();
        host.Children().Append(button);
        host.IsHitTestVisible(true);
    } catch (...) {
        // The widget works without its panel.
        Wh_Log(L"Adding the details panel button failed: %08X",
               static_cast<unsigned>(winrt::to_hresult()));
        return DetachPanel(panel);
    }
    return true;
}
// =================== End of details panel ===================

void StartPlacementRetryWorker() {
    std::lock_guard lock(g_placementRetryWorkerMutex);
    if (g_unloading) {
        return;
    }
    if (g_placementRetryWorker && g_placementRetryWorker->joinable()) {
        if (g_placementRetryWorkerRunning) {
            if (g_placementRetryWakeEvent) {
                SetEvent(g_placementRetryWakeEvent);
            }
            return;
        }
        g_placementRetryWorker->join();
        g_placementRetryWorker.reset();
    }

    if (!g_placementRetryWakeEvent) {
        g_placementRetryWakeEvent =
            CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (!g_placementRetryWakeEvent) {
            Wh_Log(L"Creating taskbar placement retry event failed: %u",
                   GetLastError());
            return;
        }
    }

    g_stopPlacementRetryWorker = false;
    g_placementRetryWorkerRunning = true;
    HANDLE retryWakeEvent = g_placementRetryWakeEvent;
    try {
        g_placementRetryWorker.emplace([retryWakeEvent] {
            constexpr int kMaximumFastStartupRetryAttempts = 30;
            int fastAttempts = 0;
            bool slowBackoffLogged = false;
            while (true) {
                if (g_stopPlacementRetryWorker || g_unloading ||
                    !g_placementApplyPending) {
                    break;
                }
                bool slowBackoff =
                    fastAttempts >= kMaximumFastStartupRetryAttempts;
                g_placementRetryWorkerSeconds = slowBackoff ? 30 : 1;
                if (ApplyOnTaskbarThread()) {
                    break;
                }
                if (slowBackoff && !slowBackoffLogged) {
                    Wh_Log(L"Taskbar placement is still unavailable; retrying "
                           L"every 30 seconds");
                    slowBackoffLogged = true;
                }
                DWORD waitResult = WaitForSingleObject(
                    retryWakeEvent, slowBackoff ? 30000 : 1000);
                if (waitResult == WAIT_FAILED) {
                    Wh_Log(L"Taskbar placement retry wait failed: %u",
                           GetLastError());
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                } else if (waitResult == WAIT_OBJECT_0) {
                    fastAttempts = 0;
                    slowBackoffLogged = false;
                } else if (!slowBackoff) {
                    fastAttempts++;
                }
            }
            g_placementRetryWorkerSeconds = 0;
            g_placementRetryWorkerRunning = false;
        });
    } catch (...) {
        g_placementRetryWorkerRunning = false;
        Wh_Log(L"Starting taskbar placement retry worker failed: %08X",
               static_cast<unsigned>(winrt::to_hresult()));
    }
}

// Called while a taskbar window is being destroyed, usually the last moment when
// XAML is still open. If it was the last one of its thread, nothing of ours may
// stay there, because unloading the mod could not reach it. This includes the
// timer and a frame that waits to load: the worker looks for the next taskbar.
// While another taskbar stays, so does the widget; if need be, it moves there.
void LeaveDestroyedTaskbar() {
    EnsureTaskbarNotifications();
    if (GetWindowThreadProcessId(g_notificationWindow, nullptr) !=
        GetCurrentThreadId()) {
        RemoveTaskbarUiContext context;
        RemoveFromCurrentTaskbar(&context);
        if (!context.succeeded) {
            RemoveFromCurrentTaskbar(&context);
        }
    }
    if (g_unloading) {
        return;
    }
    ResetPlacementRetryState();
    g_placementApplyPending = true;
    StartPlacementRetryWorker();
}

void StopPlacementRetryWorker() {
    std::optional<std::thread> worker;
    HANDLE wakeEvent = nullptr;
    {
        std::lock_guard lock(g_placementRetryWorkerMutex);
        g_stopPlacementRetryWorker = true;
        if (g_placementRetryWakeEvent) {
            SetEvent(g_placementRetryWakeEvent);
        }
        if (g_placementRetryWorker && g_placementRetryWorker->joinable()) {
            worker.emplace(std::move(*g_placementRetryWorker));
        }
        g_placementRetryWorker.reset();
        wakeEvent = g_placementRetryWakeEvent;
        g_placementRetryWakeEvent = nullptr;
    }
    if (worker && worker->joinable()) {
        worker->join();
    }
    if (wakeEvent) {
        CloseHandle(wakeEvent);
    }
    g_placementRetryWorkerRunning = false;
}

void EnsureConfiguredTaskbarPlacement() {
    if (g_unloading) {
        return;
    }

    HWND rememberedWindow = g_taskbarWindow.load();
    bool placementApplyPending = g_placementApplyPending.load();
    if (!placementApplyPending && !g_placementIsFallback &&
        g_placementFailures == 0 && g_widget &&
        IsCurrentProcessTaskbarWindow(rememberedWindow)) {
        return;
    }

    auto now = std::chrono::steady_clock::now();
    if (g_placementFailures != 0 && now < g_nextPlacementRetry) {
        return;
    }

    auto monitors = EnumerateDisplayMonitors();
    HWND targetWindow = FindConfiguredTaskbarWindow(monitors, false);
    if (!targetWindow) {
        MarkPlacementForRetry(nullptr);
        return;
    }
    if (!placementApplyPending && g_widget &&
        IsCurrentProcessTaskbarWindow(rememberedWindow) &&
        rememberedWindow == targetWindow && !g_placementIsFallback) {
        ResetPlacementRetryState();
        return;
    }

    Wh_Log(L"Retrying taskbar placement");
    ApplyOnTaskbarThread(nullptr, false, targetWindow);
}

void ApplyLoadedTaskbarFrame(FrameworkElement taskbarFrame) {
    if (g_unloading) {
        return;
    }
    ForgetEndedTaskbarThread();
    RequestWidgetCopySync();
    ResetPlacementRetryState();
    if (!taskbarFrame) {
        ApplyOnTaskbarThread();
        return;
    }

    // The constructor hook already gives us the stable XAML element. Use it
    // directly whenever its taskbar is unambiguous, and keep the symbol-based
    // XAML-root lookup only for choosing between multiple monitor taskbars.
    HWND directWindow = FindOnlyTaskbarWindow();
    if (!directWindow && g_widget) {
        XamlRoot loadedRoot = taskbarFrame.XamlRoot();
        XamlRoot widgetRoot = g_widget.XamlRoot();
        HWND rememberedWindow = g_taskbarWindow.load();
        if (loadedRoot && widgetRoot && loadedRoot == widgetRoot &&
            IsCurrentProcessTaskbarWindow(rememberedWindow)) {
            directWindow = rememberedWindow;
        }
    }

    if (directWindow && InjectWidget(taskbarFrame)) {
        RememberTaskbarWindow(directWindow);
        CompletePlacement(directWindow, directWindow);
        return;
    }
    ApplyOnTaskbarThread(taskbarFrame);
}

using TaskbarFrame_Constructor_t = void*(WINAPI*)(void* pThis);
TaskbarFrame_Constructor_t TaskbarFrame_Constructor_Original = nullptr;

void* WINAPI TaskbarFrame_Constructor_Hook(void* pThis) {
    void* result = TaskbarFrame_Constructor_Original(pThis);
    g_taskbarThreadId = GetCurrentThreadId();
    if (g_unloading) {
        return result;
    }

    try {
        FrameworkElement taskbarFrame = nullptr;
        reinterpret_cast<::IUnknown**>(pThis)[1]->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(taskbarFrame));
        std::lock_guard lock(g_loadedRevokersMutex);
        if (!taskbarFrame || !g_loadedRevokers) {
            return result;
        }

        g_loadedRevokers->emplace_back();
        auto revoker = std::prev(g_loadedRevokers->end());
        try {
            revoker->revoker = taskbarFrame.Loaded(
                winrt::auto_revoke_t{},
                [revoker](IInspectable const& sender,
                          RoutedEventArgs const&) {
                    FrameworkElement loadedFrame =
                        sender.try_as<FrameworkElement>();
                    {
                        std::lock_guard lock(g_loadedRevokersMutex);
                        if (!g_loadedRevokers) {
                            return;
                        }
                        g_loadedRevokers->erase(revoker);
                    }
                    if (g_unloading) {
                        return;
                    }
                    try {
                        ApplyLoadedTaskbarFrame(loadedFrame);
                    } catch (...) {
                        HRESULT error = winrt::to_hresult();
                        Wh_Log(L"Loaded injection failed: %08X",
                               static_cast<unsigned>(error));
                    }
                });
            g_taskbarUiResourcesRegistered = true;
        } catch (...) {
            g_loadedRevokers->erase(revoker);
            throw;
        }
    } catch (...) {
        HRESULT error = winrt::to_hresult();
        Wh_Log(L"Registering taskbar Loaded handler failed: %08X",
               static_cast<unsigned>(error));
    }
    return result;
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &CSecondaryTaskBand_ITaskListWndSite_vftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &CTaskBand_GetTaskbarHost_Original},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
         &CSecondaryTaskBand_GetTaskbarHost_Original},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
         &TaskbarHost_FrameHeight_Original},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
         &RefCountBase_Decref_Original},
    };
    return WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                      std::size(taskbarDllHooks));
}

bool HookTaskbarViewSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {{
        {LR"(public: __cdecl winrt::Taskbar::implementation::TaskbarFrame::TaskbarFrame(void))"},
        &TaskbarFrame_Constructor_Original,
        TaskbarFrame_Constructor_Hook,
    }};
    return WindhawkUtils::HookSymbols(module, hooks, std::size(hooks));
}

HMODULE GetTaskbarViewModule() {
    HMODULE module = GetModuleHandleW(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandleW(L"ExplorerExtensions.dll");
    }
    return module;
}

bool HandleLoadedModuleIfTaskbarView(HMODULE module,
                                     LPCWSTR fileName,
                                     bool applyImmediately) {
    if (!module || GetTaskbarViewModule() != module) {
        return false;
    }
    if (g_taskbarViewHookAttempted.exchange(true)) {
        return static_cast<bool>(g_taskbarViewDllLoaded);
    }

    Wh_Log(L"Taskbar view module loaded: %s",
           fileName ? fileName : L"<already loaded>");
    if (!HookTaskbarViewSymbols(module)) {
        Wh_Log(L"Taskbar.View symbol hook failed");
        return false;
    }
    g_taskbarViewDllLoaded = true;
    if (applyImmediately) {
        Wh_ApplyHookOperations();
    }
    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR fileName,
                                   HANDLE file,
                                   DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(fileName, file, flags);
    DWORD lastError = GetLastError();
    if (module && !g_taskbarViewHookAttempted) {
        HandleLoadedModuleIfTaskbarView(module, fileName, true);
    }
    SetLastError(lastError);
    return module;
}

void CloseMetricSources() {
    ClosePdhQuery();
    CloseCpuPdhQuery();
    g_nextCpuPdhCounterRetry = {};
    ClosePanelSources();
    StopLhmWorker();
    InvalidateGpuAdapterCache();
    g_gpuTemperatureRetry = {};
    g_hwInfoSharedMemoryCache = {};
    g_hwInfoGadgetRegistryCache = {};
    g_coreTempPublication.reset();
    g_networkCounters = {};
    g_nextPdhCounterRetry = {};
    g_nextPdhRecovery = {};
    g_consecutivePdhReadFailures = 0;
    g_lastResolvedGpuAdapterFilter.reset();
    g_lastResolvedGpuAdapterLuid.reset();
    g_gpuAdapterIdentityChanged = false;
    g_hasResolvedGpuAdapterIdentity = false;
    g_hwInfoInvalidUnitLogged = false;
    g_hwInfoLayoutRejectedLogged = false;
    g_hwInfoGpuAdapterMismatchLogged = false;
}

bool TearDownTaskbarUi() {
    bool threadEnded = ForgetEndedTaskbarThread();
    if (!g_taskbarUiResourcesRegistered) {
        DropLoadedRevokers();
        g_taskbarWindow = nullptr;
        g_taskbarThreadId = 0;
        return true;
    }
    DWORD attemptedThreadIds[3]{};
    size_t attemptedThreadCount = 0;
    HWND rememberedWindow = FindRememberedTaskbarWindow();
    HWND candidates[] = {rememberedWindow,
                         FindAnyWindowOnTaskbarThread(rememberedWindow),
                         FindPrimaryTaskbarWindow()};
    for (size_t i = 0; i < std::size(candidates); i++) {
        HWND window = candidates[i];
        if (!window || std::find(candidates, candidates + i, window) !=
                           candidates + i) {
            continue;
        }
        DWORD threadId = GetWindowThreadProcessId(window, nullptr);
        if (!threadId ||
            std::find(attemptedThreadIds,
                      attemptedThreadIds + attemptedThreadCount,
                      threadId) != attemptedThreadIds + attemptedThreadCount) {
            continue;
        }
        attemptedThreadIds[attemptedThreadCount++] = threadId;
        RemoveTaskbarUiContext context;
        if (RunFromWindowThread(window, RemoveFromCurrentTaskbar, &context)) {
            return context.succeeded;
        }
    }
    if (threadEnded && !attemptedThreadCount) {
        DropLoadedRevokers();
        g_taskbarUiResourcesRegistered = false;
        return true;
    }
    return false;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L">");
    g_unloading = false;
    g_taskbarUiResourcesRegistered = false;
    g_uiTornDown = false;
    g_loadedRevokers.emplace();
    {
        std::lock_guard lock(g_windowThreadCallbackRegistryMutex);
        g_windowThreadCallbackRegistry.emplace();
    }
    if (HMODULE gdi32 = GetModuleHandleW(L"gdi32.dll")) {
        g_d3dkmtEnumAdapters2 = reinterpret_cast<D3DKMTEnumAdapters2_t>(
            GetProcAddress(gdi32, "D3DKMTEnumAdapters2"));
        g_d3dkmtOpenAdapterFromLuid =
            reinterpret_cast<D3DKMTOpenAdapterFromLuid_t>(
                GetProcAddress(gdi32, "D3DKMTOpenAdapterFromLuid"));
        g_d3dkmtQueryAdapterInfo =
            reinterpret_cast<D3DKMTQueryAdapterInfo_t>(
                GetProcAddress(gdi32, "D3DKMTQueryAdapterInfo"));
        g_d3dkmtCloseAdapter = reinterpret_cast<D3DKMTCloseAdapter_t>(
            GetProcAddress(gdi32, "D3DKMTCloseAdapter"));
    }

    LoadSettings();
    LoadPlacementProfiles();
    ReconcilePlacementSettings();

    if (!HookTaskbarDllSymbols()) {
        Wh_Log(L"taskbar.dll symbols unavailable");
        return FALSE;
    }

    if (HMODULE module = GetTaskbarViewModule()) {
        if (!HandleLoadedModuleIfTaskbarView(module, nullptr, false)) {
            Wh_Log(L"Taskbar.View symbols unavailable");
            return FALSE;
        }
    } else {
        HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        if (!kernelBase) {
            kernelBase = GetModuleHandleW(L"kernel32.dll");
        }
        auto loadLibraryEx = kernelBase
                                 ? reinterpret_cast<LoadLibraryExW_t>(
                                       GetProcAddress(kernelBase,
                                                      "LoadLibraryExW"))
                                 : nullptr;
        if (!loadLibraryEx ||
            !WindhawkUtils::SetFunctionHook(loadLibraryEx, LoadLibraryExW_Hook,
                                            &LoadLibraryExW_Original)) {
            return FALSE;
        }
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    if (!g_taskbarViewHookAttempted) {
        if (HMODULE module = GetTaskbarViewModule()) {
            HandleLoadedModuleIfTaskbarView(module, nullptr, true);
        }
    }
    if (!ApplyOnTaskbarThread()) {
        StartPlacementRetryWorker();
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    CancelMoveEditor();
    LoadSettings();
    RequestWidgetCopySync();
    g_hotkeyRefreshPending = true;
    ReconcilePlacementSettings();
    WakeMetricsWorker();
    if (!ApplyOnTaskbarThread(nullptr, true)) {
        StartPlacementRetryWorker();
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    g_unloading = true;
    CancelMoveEditor();
    StopPlacementRetryWorker();
    JoinPanelSampler();
    StopMetricsWorker();

    bool primaryRemoved = TearDownTaskbarUi();
    bool copiesRemoved = RemoveAllWidgetCopies();
    JoinPanelIcons();
    g_uiTornDown = primaryRemoved && copiesRemoved;
    if (g_uiTornDown) StopFontGraphics();
    if (!g_uiTornDown) {
        Wh_Log(L"Initial taskbar UI teardown failed; will retry");
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
    StopPlacementRetryWorker();
    if (!g_uiTornDown) {
        bool primaryRemoved = TearDownTaskbarUi();
        bool copiesRemoved = RemoveAllWidgetCopies();
        JoinPanelIcons();
        g_uiTornDown = primaryRemoved && copiesRemoved;
        if (!g_uiTornDown) {
            Wh_Log(L"Taskbar UI teardown retry failed");
        }
    }
    if (g_uiTornDown) StopFontGraphics();
    // Both workers were joined in BeforeUninit; the metrics worker owns and
    // closes all provider handles before returning.
    {
        std::lock_guard lock(g_windowThreadCallbackRegistryMutex);
        g_windowThreadCallbackRegistry.reset();
    }
}
