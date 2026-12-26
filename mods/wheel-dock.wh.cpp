// ==WindhawkMod==
// @id              wheel-dock
// @name            Wheel Dock
// @description     Split the Windows 11 taskbar into fixed, pinned and running apps with independent wheel scrolling
// @version         1.0
// @author          Hhwtbhacker
// @github          https://github.com/Hhwtbhacker
// @license         GPL-3.0-only
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// Copyright (c) 2026 Hhwtbhacker. GPL-3.0-only.
// Original Wheel Dock layout developed with ChatGPT assistance.
// The layout discovery and running-state ABI techniques are adapted from:
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-labels.wh.cpp
// (Michael Maltsev, GPL-3.0) and
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-split.wh.cpp
// (Arkadiusz, GPL-3.0). Taskbar host discovery follows Taskbar Split, which
// credits Taskbar multi-tray (EDM115) and Island Media Controls (usho).
// The native jump-list positioning hook follows Michael Maltsev's
// taskbar-jump-list-on-cursor-pos (GPL-3.0).
// The optional style preset in the README uses Taskbar Styler syntax;
// no Taskbar Styler engine code is included.
// See https://www.gnu.org/licenses/gpl-3.0.html.
// MIT notice for the host discovery portions adapted via Taskbar Split:
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.

// ==WindhawkModReadme==
/*
# Wheel Dock

Organizes the centered Windows 11 taskbar into three sections:

- Fixed positions, including system buttons, retain their order.
- The middle section contains the remaining closed pinned apps.
- Running apps move to the right in opening order; up to five normal slots
  are visible there. Closing the last window returns a pinned app to the middle.

Scroll an overflowing section independently with the wheel. Drag horizontally
in the running section to pan it. Hover zoom is optional. Windows still controls
which apps are realized by its native overflow menu.

## Appearance

Wheel Dock only changes layout and input. For the optional blurred dock
appearance, install [Windows 11 Taskbar Styler](https://windhawk.net/mods/windows-11-taskbar-styler)
and apply the control styles below in its settings. The default dock width is
960 DIPs; match the BackgroundFill width if you change it. Keep click-through
off unless you have verified your separate Styler configuration.

Add the following targets and their style lines to the Styler's Control styles setting:

**Target:** `Taskbar.TaskbarBackground#BackgroundControl > Grid > Rectangle#BackgroundFill`

    Visibility=Visible
    HorizontalAlignment=Center
    VerticalAlignment=Center
    Height=44
    Width=960
    Fill:=<WindhawkBlur BlurAmount="5" TintColor="#39101010" TintSaturation="1.5"/>
    RadiusX=22
    RadiusY=22
    StrokeThickness=1
    Stroke:=<LinearGradientBrush StartPoint="0,0" EndPoint="0,1"><GradientStop Color="#80D3D3D3" Offset="0"/><GradientStop Color="#40404040" Offset="0.5"/><GradientStop Color="#70C1C1C1" Offset="1"/></LinearGradientBrush>

**Target:** `Rectangle#BackgroundStroke`

    Visibility=Collapsed

**Target:** `StackPanel#SystemTrayFrameGrid`

    Margin=0,0,10,0
    Height=42
    Padding=9,0,9,0
    Background:=<WindhawkBlur BlurAmount="5" TintColor="#39101010" TintSaturation="1.5"/>
    CornerRadius=21
    BorderThickness=1
    BorderBrush:=<LinearGradientBrush StartPoint="0,0" EndPoint="0,1"><GradientStop Color="#80D3D3D3" Offset="0"/><GradientStop Color="#40404040" Offset="0.5"/><GradientStop Color="#70C1C1C1" Offset="1"/></LinearGradientBrush>

**Target:** `Grid#SystemTrayFrameGrid`

    Margin=0,0,10,0
    Height=42
    Padding=9,0,9,0
    Background:=<WindhawkBlur BlurAmount="5" TintColor="#39101010" TintSaturation="1.5"/>
    CornerRadius=21
    BorderThickness=1
    BorderBrush:=<LinearGradientBrush StartPoint="0,0" EndPoint="0,1"><GradientStop Color="#80D3D3D3" Offset="0"/><GradientStop Color="#40404040" Offset="0.5"/><GradientStop Color="#70C1C1C1" Offset="1"/></LinearGradientBrush>

**Target:** `Taskbar.AugmentedEntryPointButton#AugmentedEntryPointButton > Taskbar.TaskListButtonPanel#ExperienceToggleButtonRootPanel`

    Margin=10,0,0,0
    Height=42
    MinWidth=96
    MaxWidth=170
    Padding=10,0,10,0
    Background:=<WindhawkBlur BlurAmount="5" TintColor="#39101010" TintSaturation="1.5"/>
    CornerRadius=21
    BorderThickness=1
    BorderBrush:=<LinearGradientBrush StartPoint="0,0" EndPoint="0,1"><GradientStop Color="#80D3D3D3" Offset="0"/><GradientStop Color="#40404040" Offset="0.5"/><GradientStop Color="#70C1C1C1" Offset="1"/></LinearGradientBrush>

**Target:** `Grid#AugmentedEntryPointContentGrid`

    HorizontalAlignment=Left
    Margin=26,0,0,0

**Target:** `Taskbar.AugmentedEntryPointButton#AugmentedEntryPointButton`

    Visibility=Visible

See the [taskbar styling guide](https://github.com/ramensoftware/windows-11-taskbar-styling-guide)
for details. Wheel Dock itself does not use XAML Diagnostics, download images,
or make network requests. The optional Styler configuration runs separately.

## Compatibility

Designed for a centered, horizontal Windows 11 x64 taskbar with combined
buttons and hidden labels. The dock shrinks to available space and leaves the
native layout intact when the fixed positions cannot fit. Right-to-left
layouts are not supported. Secondary monitors and auto-hide need runtime
validation. If a taskbar cannot be discovered at enable time, its next native
layout pass can initialize the dock.

Unlike Taskbar Split, Wheel Dock keeps a fixed launcher section, caps the
running viewport and provides independent scrolling and panning. Do not
combine it with Taskbar Split or other button-positioning mods. Disable hover
zoom here if using Taskbar Dock Animation (including Plus) or another icon
zoom mod. Win+number and keyboard traversal still follow native button order;
hidden buttons may be reached by keyboard. Native jump list anchoring is
adjusted when the original native slot and taskbar window can be identified.

Disable Wheel Dock to restore native positions and keep any separately applied
Styler appearance.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- fixedCount: 5
  $name: Fixed button count
  $description: First 0 to 18 taskbar positions, including system buttons.
- dockWidth: 960
  $name: Preferred dock width (DIPs)
  $description: Maximum dock width, from 320 to 1920. Shrinks on narrow taskbars.
- hoverZoom: true
  $name: Enlarge icons on hover
  $description: Disable to avoid conflicts with other hover animation mods.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <commctrl.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <list>
#include <limits>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Devices.Input.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#define WH_WINRT_WINUI2
#include <winrt/Microsoft.UI.Xaml.Controls.h>

using namespace winrt::Windows::UI::Xaml;
namespace foundation = winrt::Windows::Foundation;
namespace numerics = foundation::Numerics;
namespace composition = winrt::Windows::UI::Composition;
namespace hosting = winrt::Windows::UI::Xaml::Hosting;
namespace mux = winrt::Microsoft::UI::Xaml::Controls;

namespace {

constexpr double kGap = 16;
constexpr double kBackgroundInset = 23.5;
constexpr double kDefaultSlot = 44;
constexpr int kMaxRunningSlots = 5;
constexpr double kDragThreshold = 3;
constexpr float kHoverScale = 1.32f;
constexpr auto kFrameInterval = std::chrono::milliseconds(16);
constexpr double kTransitionDuration = 260;
constexpr int kMaxTreeDepth = 12;

std::atomic<bool> g_stopping{false};
std::atomic<bool> g_viewHooksInstalled{false};
std::atomic<int> g_fixedCount{5};
std::atomic<int> g_dockWidth{960};
std::atomic<bool> g_hoverZoom{true};

void LoadSettings() {
    g_fixedCount = std::clamp(Wh_GetIntSetting(L"fixedCount"), 0, 18);
    g_dockWidth = std::clamp(Wh_GetIntSetting(L"dockWidth"), 320, 1920);
    g_hoverZoom = Wh_GetIntSetting(L"hoverZoom") != 0;
}

bool IsTaskbarWindow(HWND window) {
    wchar_t name[64]{};
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    return process == GetCurrentProcessId() &&
           GetClassNameW(window, name, ARRAYSIZE(name)) &&
           (!wcscmp(name, L"Shell_TrayWnd") ||
            !wcscmp(name, L"Shell_SecondaryTrayWnd"));
}

std::vector<HWND> TaskbarWindows() {
    std::vector<HWND> windows;
    EnumWindows([](HWND window, LPARAM data) -> BOOL {
        if (IsTaskbarWindow(window)) {
            reinterpret_cast<std::vector<HWND>*>(data)->push_back(window);
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&windows));
    return windows;
}

// Execute teardown and settings changes synchronously on the owning UI
// thread. No WinRT UI objects cross into Windhawk's worker thread.
using WindowThreadCallback = void (*)(void*);
struct WindowThreadCall {
    WindowThreadCallback callback;
    void* parameter;
};
std::atomic<WindowThreadCall*> g_activeThreadCall{nullptr};
UINT ThreadMessage() {
    static const UINT message = RegisterWindowMessageW(L"Windhawk_WheelDock_RunOnThread");
    return message;
}
bool RunOnWindowThread(HWND window, WindowThreadCallback callback,
                       void* parameter) {
    DWORD thread = GetWindowThreadProcessId(window, nullptr);
    if (!thread) return false;
    if (thread == GetCurrentThreadId()) {
        callback(parameter);
        return true;
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC,
        [](int code, WPARAM wp, LPARAM lp) -> LRESULT {
            if (code == HC_ACTION) {
                auto message = reinterpret_cast<CWPSTRUCT*>(lp);
                if (message->message == ThreadMessage()) {
                    auto call = reinterpret_cast<WindowThreadCall*>(message->lParam);
                    if (call && call == g_activeThreadCall.load()) {
                        call->callback(call->parameter);
                    }
                }
            }
            return CallNextHookEx(nullptr, code, wp, lp);
        }, nullptr, thread);
    if (!hook) return false;
    WindowThreadCall call{callback, parameter};
    g_activeThreadCall = &call;
    SendMessageW(window, ThreadMessage(), 0, reinterpret_cast<LPARAM>(&call));
    g_activeThreadCall = nullptr;
    UnhookWindowsHookEx(hook);
    return true;
}

FrameworkElement FindChild(DependencyObject const& node, wchar_t const* name,
                           int depth = kMaxTreeDepth) {
    if (!node || depth < 0) return nullptr;
    if (auto element = node.try_as<FrameworkElement>();
        element && element.Name() == name) {
        return element;
    }
    int count = Media::VisualTreeHelper::GetChildrenCount(node);
    for (int index = 0; index < count; ++index) {
        if (auto found = FindChild(Media::VisualTreeHelper::GetChild(node, index),
                                   name, depth - 1)) {
            return found;
        }
    }
    return nullptr;
}

bool IsTaskButton(FrameworkElement const& element) {
    return winrt::get_class_name(element) == L"Taskbar.TaskListButton";
}

bool IsDockButton(FrameworkElement const& element) {
    auto name = winrt::get_class_name(element);
    return name == L"Taskbar.TaskListButton" ||
           name == L"Taskbar.ExperienceToggleButton" ||
           name == L"Taskbar.SearchBoxButton" ||
           name == L"Taskbar.TaskbarExtensionElement" ||
           name == L"Taskbar.OverflowButton";
}

// TaskListButton's default ABI interface provides the real running state,
// rather than depending on a theme's visual-state group names.
using IsRunning_t = HRESULT(WINAPI*)(void*, bool*);
IsRunning_t IsRunning_Original = nullptr;

bool ButtonIsRunning(FrameworkElement const& element, bool& running) {
    running = false;
    if (!IsTaskButton(element)) return true;
    return IsRunning_Original &&
           SUCCEEDED(IsRunning_Original(
               winrt::get_abi(element.as<foundation::IUnknown>()), &running));
}

// Host lookup is used only for an already existing taskbar and for mapping
// its island to the native jump-list anchor. New repeaters are discovered
// directly in the ArrangeOverride hook, with no diagnostic connection.
void* g_taskBandSiteVtable = nullptr;
using GetTaskbarHost_t = void*(WINAPI*)(void*, void**);
GetTaskbarHost_t GetTaskbarHost_Original = nullptr;
void* g_frameHeight = nullptr;
using Decref_t = void(WINAPI*)(void*);
Decref_t Decref_Original = nullptr;

XamlRoot TaskbarRoot(HWND window) {
    if (!g_taskBandSiteVtable || !GetTaskbarHost_Original || !g_frameHeight ||
        !Decref_Original ||
        GetWindowThreadProcessId(window, nullptr) != GetCurrentThreadId()) {
        return nullptr;
    }
    HWND taskband = reinterpret_cast<HWND>(GetPropW(window, L"TaskbandHWND"));
    if (!taskband) return nullptr;
    auto taskBand = reinterpret_cast<void**>(GetWindowLongPtrW(taskband, 0));
    if (!taskBand) return nullptr;

    // Guard the version-specific host accessor before using the object.
    auto code = static_cast<BYTE const*>(g_frameHeight);
    if (code[0] != 0x48 || code[1] != 0x83 || code[2] != 0xEC ||
        code[4] != 0x48 || code[5] != 0x83 || code[6] != 0xC1 ||
        code[7] > 0x7F) {
        return nullptr;
    }
    void** site = nullptr;
    for (int slot = 0; slot < 20; ++slot) {
        if (taskBand[slot] == g_taskBandSiteVtable) {
            site = taskBand + slot;
            break;
        }
    }
    if (!site) return nullptr;
    void* host[2]{};
    GetTaskbarHost_Original(site, host);
    struct HostGuard {
        void* controlBlock;
        ~HostGuard() {
            if (controlBlock) Decref_Original(controlBlock);
        }
    } guard{host[1]};
    if (!host[0]) return nullptr;
    auto unknown = *reinterpret_cast<::IUnknown**>(
        static_cast<BYTE*>(host[0]) + code[7]);
    FrameworkElement element{nullptr};
    if (unknown) {
        unknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                winrt::put_abi(element));
    }
    return element ? element.XamlRoot() : nullptr;
}

HWND WindowForRoot(XamlRoot const& root) {
    HWND uniqueMatch = nullptr;
    int matches = 0;
    auto size = root.Size();
    auto scale = root.RasterizationScale();
    for (auto window : TaskbarWindows()) {
        if (GetWindowThreadProcessId(window, nullptr) != GetCurrentThreadId()) continue;
        if (TaskbarRoot(window) == root) return window;
        RECT rect{};
        if (GetClientRect(window, &rect) &&
            std::abs((rect.right - rect.left) - size.Width * scale) <= 3 &&
            std::abs((rect.bottom - rect.top) - size.Height * scale) <= 3) {
            uniqueMatch = window;
            ++matches;
        }
    }
    return matches == 1 ? uniqueMatch : nullptr;
}

// Pure viewport calculation, kept separate from XAML state.
struct Viewports {
    double left = 0, right = 0;
    double middleLeft = 0, middleRight = 0, runningLeft = 0;
    double middleLimit = 0, runningLimit = 0;
    bool valid = false;
};

Viewports CalculateViewports(double left, double right, double fixedWidth,
                             double middleWidth, double runningWidth,
                             double slotWidth) {
    Viewports result;
    result.left = left;
    result.right = right;
    double remaining = right - left - fixedWidth;
    double fixedGap = fixedWidth > 0 && (middleWidth > 0 || runningWidth > 0)
                          ? kGap : 0;
    double groupGap = middleWidth > 0 && runningWidth > 0 ? kGap : 0;
    double capacity = remaining - fixedGap - groupGap;
    if (remaining < 0 || capacity < 0 ||
        (middleWidth > 0 && capacity < std::min(middleWidth, slotWidth)) ||
        (runningWidth > 0 && capacity <
             std::min(runningWidth, slotWidth) + (middleWidth > 0 ?
                 std::min(middleWidth, slotWidth) : 0))) {
        return result;
    }
    double reservedMiddle = middleWidth > 0 ? std::min(middleWidth, slotWidth) : 0;
    double runningSpan = std::min({runningWidth, kMaxRunningSlots * slotWidth,
                                  std::max(0.0, capacity - reservedMiddle)});
    result.middleLeft = left + fixedWidth + fixedGap;
    result.runningLeft = right - runningSpan;
    result.middleRight = result.runningLeft - groupGap;
    result.middleLimit = std::max(0.0, middleWidth -
                                (result.middleRight - result.middleLeft));
    result.runningLimit = std::max(0.0, runningWidth - runningSpan);
    result.valid = true;
    return result;
}

struct Item {
    FrameworkElement element{nullptr};
    std::wstring appId;
    uint64_t opened = 0;
    bool live = false;
    double nativeX = 0;
    double width = 0;
    double drawnX = 0, fromX = 0;
    double visibleLeft = 0, visibleRight = 0;
    int column = -1;
    bool translated = false;
    numerics::float3 baseTranslation{}, lastTranslation{};
    composition::Visual visual{nullptr};
    composition::InsetClip clip{nullptr};
    composition::Visual glyph{nullptr};
    numerics::float3 glyphScale{}, glyphCenter{};
    winrt::event_token entered{}, exited{};

    void RestoreGlyph() noexcept {
        if (!glyph) return;
        try {
            glyph.StopAnimation(L"Scale");
            glyph.Scale(glyphScale);
            glyph.CenterPoint(glyphCenter);
        } catch (...) {}
        glyph = nullptr;
    }

    void Hover(bool over) noexcept {
        if (g_stopping || !g_hoverZoom) over = false;
        try {
            if (!over) {
                RestoreGlyph();
                return;
            }
            if (glyph || visibleRight <= visibleLeft) return;
            auto icon = FindChild(element, L"Icon", 5);
            if (!icon || !icon.ActualWidth() || !icon.ActualHeight()) return;
            glyph = hosting::ElementCompositionPreview::GetElementVisual(icon);
            glyphScale = glyph.Scale();
            glyphCenter = glyph.CenterPoint();
            glyph.CenterPoint({float(icon.ActualWidth() / 2),
                               float(icon.ActualHeight() / 2), 0});
            auto scale = glyphScale;
            scale.x *= kHoverScale;
            scale.y *= kHoverScale;
            BOOL motion = TRUE;
            SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &motion, 0);
            if (motion) {
                auto animation = glyph.Compositor().CreateVector3KeyFrameAnimation();
                animation.Duration(std::chrono::milliseconds(155));
                animation.InsertKeyFrame(1.0f, scale);
                glyph.StartAnimation(L"Scale", animation);
            } else {
                glyph.Scale(scale);
            }
        } catch (...) { RestoreGlyph(); }
    }

    void Attach(FrameworkElement const& button) {
        element = button;
        entered = element.PointerEntered([this](auto&&, auto&&) { Hover(true); });
        exited = element.PointerExited([this](auto&&, auto&&) { Hover(false); });
    }

    void RestoreClip() noexcept {
        try {
            if (visual && clip && visual.Clip() == clip) visual.Clip(nullptr);
        } catch (...) {}
        clip = nullptr;
        visual = nullptr;
    }

    void RestorePosition() noexcept {
        RestoreClip();
        RestoreGlyph();
        try {
            if (element && translated && element.Translation() == lastTranslation)
                element.Translation(baseTranslation);
        } catch (...) {}
        translated = false;
        column = -1;
        visibleLeft = visibleRight = 0;
    }

    void Place(double target, double left, double right, double rootWidth) {
        drawnX = target;
        double clipLeft = std::clamp(left - target, 0.0, width);
        double clipRight = std::max(clipLeft, std::clamp(right - target, 0.0, width));
        bool hidden = clipLeft >= clipRight;
        if (!hidden && (clipLeft > 0 || clipRight < width)) {
            auto handoff = hosting::ElementCompositionPreview::GetElementVisual(element);
            if (visual && visual != handoff) RestoreClip();
            visual = handoff;
            // Never replace a clip owned by Explorer or another mod. If there
            // is one, suppress the partial button rather than showing overlap.
            if (auto existing = visual.Clip(); existing && existing != clip) {
                RestoreClip();
                hidden = true;
            } else {
                if (!clip) {
                    clip = visual.Compositor().CreateInsetClip();
                    clip.TopInset(-64);
                    clip.BottomInset(-64);
                }
                clip.LeftInset(static_cast<float>(clipLeft));
                clip.RightInset(static_cast<float>(width - clipRight));
                if (visual.Clip() != clip) visual.Clip(clip);
            }
        } else {
            RestoreClip();
        }
        if (hidden) {
            target = -rootWidth - width;
            clipLeft = clipRight = 0;
            RestoreGlyph();
        }
        auto current = element.Translation();
        if (!translated || current != lastTranslation) baseTranslation = current;
        auto translation = baseTranslation;
        translation.x += static_cast<float>(target - nativeX);
        lastTranslation = translation;
        translated = true;
        if (current != translation) element.Translation(translation);
        visibleLeft = target + clipLeft;
        visibleRight = target + clipRight;
    }

    ~Item() {
        try { if (entered.value) element.PointerEntered(entered); } catch (...) {}
        try { if (exited.value) element.PointerExited(exited); } catch (...) {}
        RestorePosition();
    }
};

struct Dock {
    mux::ItemsRepeater repeater{nullptr};
    UIElement root{nullptr};
    HWND window = nullptr;
    bool closed = false, closing = false, closeRequested = false;
    bool attaching = false;
    bool dirty = true, busy = false;
    bool motion = true;
    std::unordered_map<void*, Item> items;
    std::vector<Item*> fixed, middle, running;
    std::unordered_set<void*> recycled;
    uint64_t nextSerial = 0;
    double slotWidth = kDefaultSlot;
    Viewports viewports{};
    double middleOffset = 0, runningOffset = 0;
    double rootWidth = 0;
    int priorRunningCount = -1;
    uint64_t transitionStart = 0;
    double progress = 1, fromRunningLeft = 0, drawnRunningLeft = 0;
    DispatcherTimer timer;
    winrt::event_token tick{}, prepared{}, clearing{}, sizeChanged{}, unloaded{};
    foundation::IInspectable pressHandler{nullptr}, moveHandler{nullptr},
        releaseHandler{nullptr}, lostHandler{nullptr}, wheelHandler{nullptr};
    Input::Pointer contact{nullptr};
    winrt::weak_ref<UIElement> pressSource;
    double downX = 0, dragOrigin = 0;
    bool dragging = false, changingCapture = false;
    Controls::Canvas dividerLayer{nullptr};
    Controls::Border fixedDivider{nullptr}, runningDivider{nullptr};

    void Invalidate() noexcept {
        if (closed || closing || closeRequested || g_stopping) return;
        dirty = true;
        try { if (!timer.IsEnabled()) timer.Start(); } catch (...) {}
    }

    void Forget(UIElement const& element) noexcept {
        // Clearing precedes reuse. Defer erasure if a paint is in progress
        // so that pointers held by Refresh/Paint remain valid.
        try {
            auto button = element.try_as<FrameworkElement>();
            if (button) {
                auto key = winrt::get_abi(button);
                if (busy) {
                    recycled.insert(key);
                } else {
                    fixed.clear();
                    middle.clear();
                    running.clear();
                    items.erase(key);
                }
            }
        } catch (...) {}
        Invalidate();
    }

    void FinishDrag(bool snap) noexcept {
        auto pointer = contact;
        contact = nullptr;
        pressSource = nullptr;
        bool wasDragging = dragging;
        dragging = false;
        try {
            if (pointer && root && wasDragging) root.ReleasePointerCapture(pointer);
            if (snap && wasDragging) {
                runningOffset = std::round(runningOffset / slotWidth) * slotWidth;
                runningOffset = std::clamp(runningOffset, 0.0, viewports.runningLimit);
                Invalidate();
            }
        } catch (...) {}
    }

    bool SameContact(Input::PointerRoutedEventArgs const& args) const {
        return contact && args.Pointer().PointerId() == contact.PointerId();
    }

    void SetupInput() {
        auto boxHandler = [](auto callback) {
            return winrt::box_value(Input::PointerEventHandler(callback));
        };
        pressHandler = boxHandler([this](auto&&, Input::PointerRoutedEventArgs const& args) {
            try {
                if (closed || closing || g_stopping || contact || viewports.runningLimit <= 0) return;
                auto point = args.GetCurrentPoint(root);
                double x = point.Position().X;
                using winrt::Windows::Devices::Input::PointerDeviceType;
                bool primary = args.Pointer().PointerDeviceType() == PointerDeviceType::Mouse
                    ? point.Properties().IsLeftButtonPressed()
                    : point.IsInContact() && !point.Properties().IsRightButtonPressed();
                if (!primary || x < drawnRunningLeft || x >= viewports.right) return;
                auto source = args.OriginalSource().try_as<UIElement>();
                if (!source) return;
                contact = args.Pointer();
                pressSource = winrt::make_weak(source);
                downX = x;
                dragOrigin = runningOffset;
            } catch (...) {}
        });
        moveHandler = boxHandler([this](auto&&, Input::PointerRoutedEventArgs const& args) {
            try {
                if (closed || closing || g_stopping || !SameContact(args)) return;
                double delta = downX - args.GetCurrentPoint(root).Position().X;
                if (!dragging) {
                    if (std::abs(delta) < kDragThreshold) return;
                    changingCapture = true;
                    // Only cancel the native press once horizontal panning
                    // begins. The capture-lost handler ignores this transfer.
                    auto source = pressSource.get();
                    while (source && source != root) {
                        if (auto caps = source.PointerCaptures(); caps && caps.Size())
                            source.ReleasePointerCapture(contact);
                        auto parent = Media::VisualTreeHelper::GetParent(source);
                        source = parent ? parent.try_as<UIElement>() : nullptr;
                    }
                    dragging = root.CapturePointer(contact);
                    changingCapture = false;
                    if (!dragging) { FinishDrag(false); return; }
                    progress = 1;
                }
                runningOffset = std::clamp(dragOrigin + delta, 0.0, viewports.runningLimit);
                Invalidate();
                args.Handled(true);
            } catch (...) {
                changingCapture = false;
                FinishDrag(false);
            }
        });
        releaseHandler = boxHandler([this](auto&&, Input::PointerRoutedEventArgs const& args) {
            try {
                if (!SameContact(args)) return;
                if (dragging) args.Handled(true);
                FinishDrag(true);
            } catch (...) { FinishDrag(false); }
        });
        lostHandler = boxHandler([this](auto&&, Input::PointerRoutedEventArgs const& args) {
            try {
                if (!changingCapture && SameContact(args)) FinishDrag(false);
            } catch (...) { FinishDrag(false); }
        });
        wheelHandler = boxHandler([this](auto&&, Input::PointerRoutedEventArgs const& args) {
            try {
                if (closed || closing || g_stopping || dragging || !viewports.valid) return;
                auto point = args.GetCurrentPoint(root);
                auto properties = point.Properties();
                auto delta = properties.MouseWheelDelta();
                double x = point.Position().X;
                if (!delta || x < viewports.middleLeft || x >= viewports.right) return;
                bool right = x >= drawnRunningLeft;
                double limit = right ? viewports.runningLimit : viewports.middleLimit;
                if (limit <= 0 || (!right && x >= viewports.middleRight)) return;
                progress = 1;
                auto& offset = right ? runningOffset : middleOffset;
                offset = std::clamp(offset +
                    (properties.IsHorizontalMouseWheel() ? 1 : -1) *
                    delta * slotWidth / 120.0, 0.0, limit);
                Invalidate();
                args.Handled(true);
            } catch (...) {}
        });
        root.AddHandler(UIElement::PointerPressedEvent(), pressHandler, true);
        root.AddHandler(UIElement::PointerMovedEvent(), moveHandler, true);
        root.AddHandler(UIElement::PointerReleasedEvent(), releaseHandler, true);
        root.AddHandler(UIElement::PointerCaptureLostEvent(), lostHandler, true);
        root.AddHandler(UIElement::PointerCanceledEvent(), lostHandler, true);
        root.AddHandler(UIElement::PointerWheelChangedEvent(), wheelHandler, true);
    }

    void AddDividers() {
        if (dividerLayer) return;
        auto parent = Media::VisualTreeHelper::GetParent(repeater).try_as<Controls::Panel>();
        if (!parent) return;
        dividerLayer = Controls::Canvas();
        dividerLayer.Height(24);
        dividerLayer.VerticalAlignment(VerticalAlignment::Center);
        dividerLayer.IsHitTestVisible(false);
        Controls::Canvas::SetZIndex(dividerLayer, 100);
        auto makeLine = [&]() {
            Controls::Border line;
            line.Width(1); line.Height(24);
            line.Background(Media::SolidColorBrush(winrt::Windows::UI::Color{115, 255, 255, 255}));
            line.Visibility(Visibility::Collapsed);
            dividerLayer.Children().Append(line);
            return line;
        };
        fixedDivider = makeLine();
        runningDivider = makeLine();
        parent.Children().Append(dividerLayer);
    }

    void HideDividers() noexcept {
        try {
            if (fixedDivider) fixedDivider.Visibility(Visibility::Collapsed);
            if (runningDivider) runningDivider.Visibility(Visibility::Collapsed);
        } catch (...) {}
    }

    void PaintDividers() {
        if (!dividerLayer) return;
        double base = dividerLayer.TransformToVisual(root).TransformPoint({0, 0}).X;
        auto place = [&](Controls::Border const& line, bool show, double x) {
            if (!line) return;
            double position = std::round(x - base - 0.5);
            if (Controls::Canvas::GetLeft(line) != position)
                Controls::Canvas::SetLeft(line, position);
            auto visibility = show ? Visibility::Visible : Visibility::Collapsed;
            if (line.Visibility() != visibility) line.Visibility(visibility);
        };
        place(fixedDivider, !fixed.empty() && (!middle.empty() || !running.empty()),
              viewports.middleLeft - kGap / 2);
        place(runningDivider, !middle.empty() && !running.empty(),
              drawnRunningLeft - kGap / 2);
    }

    void ResetLayout() noexcept {
        FinishDrag(false);
        for (auto& [key, item] : items) item.RestorePosition();
        fixed.clear(); middle.clear(); running.clear();
        viewports = {};
        middleOffset = runningOffset = 0;
        progress = 1;
        priorRunningCount = -1;
        HideDividers();
    }

    static double Width(std::vector<Item*> const& list) {
        double total = 0;
        for (auto item : list) total += item->width;
        return total;
    }

    void ReserveObstacle(wchar_t const* name, double center,
                         double& left, double& right) {
        auto element = FindChild(root, name);
        if (!element || element.Visibility() != Visibility::Visible ||
            element.ActualWidth() <= 0 || element.ActualWidth() >= rootWidth / 2)
            return;
        auto x = element.TransformToVisual(root).TransformPoint({0, 0}).X;
        double edge = x + element.ActualWidth();
        if (x + element.ActualWidth() / 2 < center) left = std::max(left, edge + kGap);
        else right = std::min(right, x - kGap);
    }

    void Refresh() {
        if (!repeater || !repeater.XamlRoot() || !repeater.IsLoaded() ||
            repeater.FlowDirection() == FlowDirection::RightToLeft) {
            ResetLayout();
            return;
        }
        fixed.clear(); middle.clear(); running.clear();
        auto pending = std::move(recycled);
        recycled.clear();
        for (auto key : pending) items.erase(key);
        std::vector<Item*> order;
        rootWidth = repeater.XamlRoot().Size().Width;
        double listX = repeater.TransformToVisual(root).TransformPoint({0, 0}).X;
        for (auto& [key, item] : items) item.live = false;
        auto source = repeater.ItemsSourceView();
        int count = source ? source.Count() : 0;
        std::vector<double> taskWidths;
        for (int index = 0; index < count; ++index) {
            auto child = repeater.TryGetElement(index);
            auto button = child ? child.try_as<FrameworkElement>() : nullptr;
            if (!button || !IsDockButton(button) ||
                button.Visibility() != Visibility::Visible) continue;
            double width = button.ActualWidth();
            auto slot = Controls::Primitives::LayoutInformation::GetLayoutSlot(button);
            if (!std::isfinite(slot.X) || width < 1 || slot.Width <= 0) continue;
            auto [entry, inserted] = items.try_emplace(winrt::get_abi(button));
            auto& item = entry->second;
            if (inserted) item.Attach(button);
            auto id = Automation::AutomationProperties::GetAutomationId(button);
            std::wstring identity(id.c_str(), id.size());
            if (identity != item.appId) {
                item.opened = 0;
                item.column = -1;
                item.appId = std::move(identity);
                item.RestoreGlyph();
            }
            item.live = true;
            item.nativeX = listX + slot.X;
            item.width = width;
            if (IsTaskButton(button)) taskWidths.push_back(width);
            order.push_back(&item);
        }
        std::erase_if(items, [](auto const& entry) { return !entry.second.live; });
        if (order.empty() || !std::isfinite(rootWidth) || rootWidth <= 0) {
            ResetLayout();
            return;
        }
        slotWidth = kDefaultSlot;
        if (!taskWidths.empty()) {
            std::sort(taskWidths.begin(), taskWidths.end());
            slotWidth = taskWidths[taskWidths.size() / 2];
        }
        std::sort(order.begin(), order.end(), [](Item* a, Item* b) {
            return a->nativeX < b->nativeX;
        });
        bool added = false;
        size_t fixedCount = std::min(order.size(), static_cast<size_t>(g_fixedCount.load()));
        for (size_t index = 0; index < order.size(); ++index) {
            auto item = order[index];
            if (index < fixedCount) {
                item->opened = 0;
                fixed.push_back(item);
                continue;
            }
            bool isRunning = false;
            if (!ButtonIsRunning(item->element, isRunning)) {
                ResetLayout();
                return;
            }
            if (isRunning) {
                if (!item->opened) {
                    item->opened = ++nextSerial;
                    added = true;
                }
                running.push_back(item);
            } else {
                item->opened = 0;
                middle.push_back(item);
            }
        }
        std::sort(running.begin(), running.end(), [](Item* a, Item* b) {
            return a->opened < b->opened;
        });

        double center = rootWidth / 2;
        double half = std::min(center, g_dockWidth.load() / 2.0) - kBackgroundInset;
        double left = center - half, right = center + half;
        ReserveObstacle(L"SystemTrayFrame", center, left, right);
        ReserveObstacle(L"SystemTrayFrameGrid", center, left, right);
        ReserveObstacle(L"AugmentedEntryPointButton", center, left, right);
        auto next = CalculateViewports(left, right, Width(fixed), Width(middle),
                                       Width(running), slotWidth);
        if (!next.valid) { ResetLayout(); return; }
        bool changed = priorRunningCount != static_cast<int>(running.size()) || added;
        bool animate = motion && changed && viewports.valid && !contact &&
                       viewports.left == next.left && viewports.right == next.right;
        if (animate) {
            progress = 0;
            transitionStart = GetTickCount64();
            fromRunningLeft = drawnRunningLeft;
            for (auto item : order) item->fromX = item->drawnX;
        } else if (changed || viewports.left != next.left || viewports.right != next.right) {
            progress = 1;
        }
        viewports = next;
        priorRunningCount = static_cast<int>(running.size());
        if (added && !contact) runningOffset = viewports.runningLimit;
        middleOffset = std::clamp(middleOffset, 0.0, viewports.middleLimit);
        runningOffset = std::clamp(runningOffset, 0.0, viewports.runningLimit);
        if (contact && viewports.runningLimit <= 0) FinishDrag(false);
        Paint(animate);
    }

    void Paint(bool retarget) {
        if (!viewports.valid || closed || closing || g_stopping) return;
        auto mix = [&](double from, double to) {
            return progress >= 1 ? to : from + (to - from) * progress;
        };
        drawnRunningLeft = mix(fromRunningLeft, viewports.runningLeft);
        double movingMiddleRight = drawnRunningLeft -
            (!middle.empty() && !running.empty() ? kGap : 0);
        auto place = [&](std::vector<Item*> const& list, double start,
                         double clipStart, double clipEnd, int column) {
            double x = start;
            for (auto item : list) {
                if (item->column != column) {
                    item->column = column;
                    item->fromX = x;
                } else if (retarget) {
                    item->fromX = item->drawnX;
                }
                item->Place(column == 0 ? x : mix(item->fromX, x),
                            clipStart, clipEnd, rootWidth);
                x += item->width;
            }
        };
        place(fixed, viewports.left, viewports.left,
              viewports.left + Width(fixed), 0);
        place(middle, viewports.middleLeft - middleOffset, viewports.middleLeft,
              movingMiddleRight, 1);
        place(running, viewports.runningLeft - runningOffset, drawnRunningLeft,
              viewports.right, 2);
        PaintDividers();
    }

    void Update() noexcept {
        if (closed || closing || g_stopping || busy) return;
        busy = true;
        try {
            if (dirty) {
                dirty = false;
                Refresh();
            } else if (progress < 1) {
                double t = std::min(1.0, (GetTickCount64() - transitionStart) / kTransitionDuration);
                progress = t * t * (3 - 2 * t);
                Paint(false);
            }
        } catch (...) {
            ResetLayout();
        }
        busy = false;
        if (closeRequested) { Close(); return; }
        try { if (!dirty && progress >= 1) timer.Stop(); } catch (...) {}
    }

    void Attach(mux::ItemsRepeater const& value, HWND taskbar) {
        repeater = value;
        root = repeater.XamlRoot().Content();
        window = taskbar;
        BOOL animations = TRUE;
        if (SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0))
            motion = animations;
        timer.Interval(kFrameInterval);
        tick = timer.Tick([this](auto&&, auto&&) { Update(); });
        prepared = repeater.ElementPrepared([this](auto&&, auto&&) { Invalidate(); });
        clearing = repeater.ElementClearing([this](auto&&, auto&& args) {
            Forget(args.Element());
        });
        sizeChanged = repeater.SizeChanged([this](auto&&, auto&&) { Invalidate(); });
        unloaded = repeater.Unloaded([this](auto&&, auto&&) { Close(); });
        SetupInput();
        AddDividers();
        if (!repeater.IsLoaded()) {
            Close();
            return;
        }
        Invalidate();
    }

    void Close() noexcept {
        if (closed || closing) return;
        if (busy) { closeRequested = true; return; }
        closing = true;
        FinishDrag(false);
        try { timer.Stop(); if (tick.value) timer.Tick(tick); } catch (...) {}
        if (root) {
            try { if (pressHandler) root.RemoveHandler(UIElement::PointerPressedEvent(), pressHandler); } catch (...) {}
            try { if (moveHandler) root.RemoveHandler(UIElement::PointerMovedEvent(), moveHandler); } catch (...) {}
            try { if (releaseHandler) root.RemoveHandler(UIElement::PointerReleasedEvent(), releaseHandler); } catch (...) {}
            try { if (lostHandler) root.RemoveHandler(UIElement::PointerCaptureLostEvent(), lostHandler); } catch (...) {}
            try { if (lostHandler) root.RemoveHandler(UIElement::PointerCanceledEvent(), lostHandler); } catch (...) {}
            try { if (wheelHandler) root.RemoveHandler(UIElement::PointerWheelChangedEvent(), wheelHandler); } catch (...) {}
        }
        if (repeater) {
            try { if (prepared.value) repeater.ElementPrepared(prepared); } catch (...) {}
            try { if (clearing.value) repeater.ElementClearing(clearing); } catch (...) {}
            try { if (sizeChanged.value) repeater.SizeChanged(sizeChanged); } catch (...) {}
            try { if (unloaded.value) repeater.Unloaded(unloaded); } catch (...) {}
        }
        fixed.clear(); middle.clear(); running.clear();
        items.clear();
        try {
            if (dividerLayer) {
                auto parent = Media::VisualTreeHelper::GetParent(dividerLayer).try_as<Controls::Panel>();
                uint32_t index = 0;
                if (parent && parent.Children().IndexOf(dividerLayer, index))
                    parent.Children().RemoveAt(index);
            }
        } catch (...) {}
        dividerLayer = nullptr;
        fixedDivider = nullptr;
        runningDivider = nullptr;
        repeater = nullptr;
        root = nullptr;
        pressHandler = moveHandler = releaseHandler = lostHandler = wheelHandler = nullptr;
        timer = nullptr;
        recycled.clear();
        closed = true;
        closing = false;
    }
    ~Dock() { Close(); }
};

thread_local std::list<Dock> g_docks;

void Watch(FrameworkElement const& element, HWND window = nullptr) {
    if (g_stopping || !element || element.Name() != L"TaskbarFrameRepeater" ||
        !element.IsLoaded() || !element.XamlRoot() || !element.XamlRoot().Content()) return;
    auto value = element.try_as<mux::ItemsRepeater>();
    if (!value) return;
    g_docks.remove_if([](Dock const& dock) { return dock.closed && !dock.attaching; });
    for (auto& dock : g_docks) {
        if (dock.repeater == value) {
            if (dock.closing || dock.closeRequested) return;
            if (window) dock.window = window;
            dock.Invalidate();
            return;
        }
    }
    if (!window) window = WindowForRoot(element.XamlRoot());
    // Only attach on an actual taskbar UI thread. A secondary island may not
    // expose TaskbandHWND; its layout still works without jump correction.
    if (!window) {
        bool taskbarThread = false;
        for (auto candidate : TaskbarWindows())
            taskbarThread |= GetWindowThreadProcessId(candidate, nullptr) == GetCurrentThreadId();
        if (!taskbarThread) return;
    }
    auto& dock = g_docks.emplace_back();
    dock.attaching = true;
    try { dock.Attach(value, window); }
    catch (...) { dock.Close(); }
    dock.attaching = false;
}

using Arrange_t = HRESULT(WINAPI*)(void*, void*, foundation::Size, foundation::Size*);
Arrange_t Arrange_Original = nullptr;

HRESULT WINAPI Arrange_Hook(void* self, void* context, foundation::Size size,
                            foundation::Size* resultSize) {
    HRESULT result = Arrange_Original(self, context, size, resultSize);
    if (FAILED(result) || g_stopping || !context) return result;
    try {
        mux::VirtualizingLayoutContext layout{nullptr};
        winrt::copy_from_abi(layout, context);
        if (layout.ItemCount() > 0) {
            auto child = layout.GetOrCreateElementAt(0);
            if (child) {
                auto parent = Media::VisualTreeHelper::GetParent(child);
                if (parent) Watch(parent.try_as<FrameworkElement>());
            }
        }
    } catch (...) {}
    return result;
}

// Observe native visual-state changes using the implementation-to-ABI adjustment
// used by Taskbar Split and taskbar-labels on x64.
using UpdateVisualStates_t = void(WINAPI*)(void*);
UpdateVisualStates_t UpdateVisualStates_Original = nullptr;
void WINAPI UpdateVisualStates_Hook(void* self) {
    UpdateVisualStates_Original(self);
    if (g_stopping || !self || g_docks.empty()) return;
    try {
        foundation::IUnknown unknown{nullptr};
        winrt::copy_from_abi(unknown, static_cast<void**>(self) + 3);
        auto element = unknown.try_as<FrameworkElement>();
        if (!element || !IsTaskButton(element)) return;
        auto parentObject = Media::VisualTreeHelper::GetParent(element);
        auto parent = parentObject ? parentObject.try_as<mux::ItemsRepeater>() : nullptr;
        for (auto& dock : g_docks) {
            if (dock.closed || dock.closing || dock.repeater != parent) continue;
            auto item = dock.items.find(winrt::get_abi(element));
            bool running = false;
            if (ButtonIsRunning(element, running) &&
                (item == dock.items.end() ||
                 (item->second.column != 0 && (item->second.opened != 0) != running))) {
                dock.Invalidate();
            }
        }
    } catch (...) {}
}

// Explorer computes JumpView's screen-space anchor. Adjust that anchor
// before the popup is shown; do not poll or move another process's window.
using JumpPosition_t = HRESULT(WINAPI*)(void*, void*, int, foundation::Point*,
                                        HorizontalAlignment*, VerticalAlignment*);
JumpPosition_t JumpPosition_Original = nullptr;

bool RootScreenOrigin(Dock const& dock, POINT& origin, double& scale) {
    if (!dock.window || !IsTaskbarWindow(dock.window) || !dock.repeater) return false;
    auto xamlRoot = dock.repeater.XamlRoot();
    if (!xamlRoot) return false;
    scale = xamlRoot.RasterizationScale();
    auto size = xamlRoot.Size();
    // Convert only when the XAML island dimensions match a native client
    // area. Ambiguous roots preserve the original jump-list position.
    auto matches = [&](HWND candidate) {
        RECT rect{};
        return GetClientRect(candidate, &rect) &&
               std::abs((rect.right - rect.left) - size.Width * scale) <= 3 &&
               std::abs((rect.bottom - rect.top) - size.Height * scale) <= 3;
    };
    HWND island = dock.window;
    if (!matches(island)) {
        struct Search {
            double width, height;
            HWND result = nullptr;
            int count = 0;
        } search{size.Width * scale, size.Height * scale};
        EnumChildWindows(dock.window, [](HWND child, LPARAM data) -> BOOL {
            auto& search = *reinterpret_cast<Search*>(data);
            wchar_t name[128]{};
            RECT rect{};
            if (GetClassNameW(child, name, ARRAYSIZE(name)) &&
                !wcscmp(name, L"Windows.UI.Composition.DesktopWindowContentBridge") &&
                GetClientRect(child, &rect) &&
                std::abs((rect.right - rect.left) - search.width) <= 3 &&
                std::abs((rect.bottom - rect.top) - search.height) <= 3) {
                search.result = child;
                ++search.count;
            }
            return TRUE;
        }, reinterpret_cast<LPARAM>(&search));
        if (search.count != 1) return false;
        island = search.result;
    }
    origin = {};
    return scale > 0 && ClientToScreen(island, &origin);
}

HRESULT WINAPI JumpPosition_Hook(void* self, void* group, int index,
                                foundation::Point* point,
                                HorizontalAlignment* horizontal,
                                VerticalAlignment* vertical) {
    HRESULT result = JumpPosition_Original(self, group, index, point, horizontal, vertical);
    if (FAILED(result) || g_stopping || !point) return result;
    try {
        Item* match = nullptr;
        double screenX = 0;
        for (auto& dock : g_docks) {
            if (dock.closed || !dock.viewports.valid) continue;
            POINT origin{};
            double scale = 0;
            if (!RootScreenOrigin(dock, origin, scale)) continue;
            RECT taskbarRect{};
            if (!GetWindowRect(dock.window, &taskbarRect) ||
                point->Y < taskbarRect.top - 96 * scale ||
                point->Y > taskbarRect.bottom + 96 * scale) continue;
            double nativeX = (point->X - origin.x) / scale;
            if (nativeX < 0 || nativeX >= dock.rootWidth) continue;
            for (auto& [key, item] : dock.items) {
                if (!item.live || !IsTaskButton(item.element) ||
                    item.visibleLeft >= item.visibleRight ||
                    nativeX < item.nativeX || nativeX >= item.nativeX + item.width) continue;
                if (match) return result;  // Ambiguous native slot.
                match = &item;
                screenX = origin.x + (item.visibleLeft + item.visibleRight) / 2 * scale;
            }
        }
        if (match) point->X = static_cast<float>(screenX);
    } catch (...) {}
    return result;
}

bool HookTaskbar() {
    HMODULE module = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) return false;
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &g_taskBandSiteVtable, nullptr, true},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"}, &GetTaskbarHost_Original, nullptr, true},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, &g_frameHeight, nullptr, true},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, &Decref_Original, nullptr, true},
        {{LR"(protected: long __cdecl CTaskListWnd::_ComputeJumpViewPosition(struct ITaskBtnGroup *,int,struct Windows::Foundation::Point &,enum Windows::UI::Xaml::HorizontalAlignment &,enum Windows::UI::Xaml::VerticalAlignment &)const )"},
         &JumpPosition_Original, JumpPosition_Hook, true},
    };
    bool hooked = WindhawkUtils::HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
    if (!JumpPosition_Original)
        Wh_Log(L"Wheel Dock: jump-list anchor symbol unavailable; using native anchor");
    if (!g_taskBandSiteVtable || !GetTaskbarHost_Original || !g_frameHeight || !Decref_Original)
        Wh_Log(L"Wheel Dock: immediate host lookup unavailable; waiting for native layout");
    return hooked;
}

bool HookView(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayout,struct winrt::Microsoft::UI::Xaml::Controls::IVirtualizingLayoutOverrides>::ArrangeOverride(void *,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
         &Arrange_Original, Arrange_Hook},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskListButton>::get_IsRunning(bool *))"},
         &IsRunning_Original},
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
         &UpdateVisualStates_Original, UpdateVisualStates_Hook},
    };
    return WindhawkUtils::HookSymbols(module, taskbarViewHooks, ARRAYSIZE(taskbarViewHooks));
}

HMODULE ViewModule() {
    if (auto module = GetModuleHandleW(L"Taskbar.View.dll")) return module;
    return GetModuleHandleW(L"ExplorerExtensions.dll");
}

void TryHookView(HMODULE module) {
    if (module && module == ViewModule() && !g_stopping &&
        !g_viewHooksInstalled.exchange(true)) {
        if (HookView(module)) Wh_ApplyHookOperations();
        else Wh_Log(L"Wheel Dock: unsupported taskbar view symbols");
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(name, file, flags);
    if (module) TryHookView(module);
    return module;
}

void RefreshTaskbars() {
    for (auto window : TaskbarWindows()) {
        RunOnWindowThread(window, [](void* parameter) {
            try {
                for (auto& dock : g_docks) {
                    if (!g_hoverZoom)
                        for (auto& [key, item] : dock.items) item.RestoreGlyph();
                    dock.Invalidate();
                }
                if (!IsRunning_Original || g_stopping) return;
                HWND window = static_cast<HWND>(parameter);
                if (auto root = TaskbarRoot(window)) {
                    Watch(FindChild(root.Content(), L"TaskbarFrameRepeater"), window);
                }
            } catch (...) {}
        }, window);
    }
}

}  // namespace

BOOL Wh_ModInit() {
    g_stopping = false;
    LoadSettings();
    if (!HookTaskbar()) return FALSE;
    if (HMODULE module = ViewModule()) {
        g_viewHooksInstalled = true;
        return HookView(module);
    }
    HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
    auto loadLibrary = kernelBase ? reinterpret_cast<LoadLibraryExW_t>(
        GetProcAddress(kernelBase, "LoadLibraryExW")) : nullptr;
    return loadLibrary && WindhawkUtils::SetFunctionHook(
        loadLibrary, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
}

void Wh_ModAfterInit() {
    TryHookView(ViewModule());
    RefreshTaskbars();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    RefreshTaskbars();
}

void Wh_ModBeforeUninit() {
    g_stopping = true;
    for (auto window : TaskbarWindows()) {
        if (!RunOnWindowThread(window, [](void*) {
                g_docks.clear();
            }, nullptr)) {
            Wh_Log(L"Wheel Dock: failed to marshal taskbar cleanup");
        }
    }
}

void Wh_ModUninit() {}
