// ==WindhawkMod==
// @id              better-volume-control
// @name            Better Volume Control
// @description     Adds custom volume step, mute, and device-cycling hotkeys.
// @version         1.0.0
// @author          Dmitry Kuzin
// @github          https://github.com/Dimass145
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -luuid -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Better Volume Control

Enhances the native Windows 11 volume flyout and adds global hotkeys for volume control and switching playback devices.

## Features
- **Custom volume step & mute hotkeys**: Assign hotkeys to increase volume, decrease volume (supports holding down the key), or toggle mute on the active output device with a configurable step.

- **Output device cycling**: Switch to the next or previous active playback device via hotkey.
    > **Note:** Filters match case-insensitive keywords anywhere in the full Windows device name. For example, I have a virtual channel named `Gaming` and headphones named `G435 (G435 Wireless Gaming Headset)` — when I entered `Gaming` in **Included devices**, both `Gaming` and `G435` appeared in the cycle list. Using a more specific keyword or adding unwanted devices to **Excluded devices** solves this.

- **Active output device label**: Displays the active playback device name centered above the native Windows 11 volume slider, with optional custom display aliases (`deviceAliases`).

    ![](https://i.imgur.com/lsZDEIh.png)

## Hotkey Format
Combine optional modifiers (`Ctrl`, `Alt`, `Shift`, `Win`) with a key name separated by `+` (for example, `Ctrl+Up`, `Ctrl+Alt+F9`, `Ctrl+M`).

Supported keys include:
- **Letters**: `A`-`Z`
- **Digits**: `0`-`9`
- **Function keys**: `F1`-`F24`
- **Arrows**: `Up`, `Down`, `Left`, `Right`
- **Navigation & editing**: `Backspace`, `Tab`, `Enter`, `Return`, `Pause`, `CapsLock`, `Escape`, `Esc`, `Space`, `Spacebar`, `PageUp`, `PageDown`, `End`, `Home`, `PrintScreen`, `PrtSc`, `Insert`, `Ins`, `Delete`, `Del`, `Help`, `Sleep`, `Apps`, `Menu`
- **Numpad & locks**: `Numpad0`-`Numpad9`, `Num0`-`Num9`, `Multiply`, `Add`, `Subtract`, `Decimal`, `Divide`, `NumLock`, `ScrollLock`
- **Media**: `VolumeMute`, `VolumeDown`, `VolumeUp`, `MediaNext`, `MediaPrev`, `MediaStop`, `MediaPlayPause`
- **Browser**: `BrowserBack`, `BrowserForward`, `BrowserRefresh`, `BrowserStop`, `BrowserSearch`, `BrowserFavorites`, `BrowserHome`
- **Modifiers as key names**: `LWin`, `RWin`, `LShift`, `RShift`, `LCtrl`, `RCtrl`, `LAlt`, `RAlt`
- **Mouse & system `VK_*` names**: `VK_LBUTTON`, `VK_RBUTTON`, `VK_CANCEL`, `VK_MBUTTON`, `VK_XBUTTON1`, `VK_XBUTTON2`, `VK_CLEAR`, `VK_SHIFT`, `VK_CONTROL`, `VK_MENU`, `VK_KANA`, `VK_HANGUL`, `VK_IME_ON`, `VK_JUNJA`, `VK_FINAL`, `VK_HANJA`, `VK_KANJI`, `VK_IME_OFF`, `VK_CONVERT`, `VK_NONCONVERT`, `VK_ACCEPT`, `VK_MODECHANGE`, `VK_SELECT`, `VK_PRINT`, `VK_EXECUTE`, `VK_SEPARATOR`
- **Launch & OEM `VK_*` names**: `VK_LAUNCH_MAIL`, `VK_LAUNCH_MEDIA_SELECT`, `VK_LAUNCH_APP1`, `VK_LAUNCH_APP2`, `VK_OEM_1`, `VK_OEM_PLUS`, `VK_OEM_COMMA`, `VK_OEM_MINUS`, `VK_OEM_PERIOD`, `VK_OEM_2`, `VK_OEM_3`, `VK_OEM_4`, `VK_OEM_5`, `VK_OEM_6`, `VK_OEM_7`, `VK_OEM_8`, `VK_OEM_102`, `VK_PROCESSKEY`, `VK_PACKET`, `VK_ATTN`, `VK_CRSEL`, `VK_EXSEL`, `VK_EREOF`, `VK_PLAY`, `VK_ZOOM`, `VK_NONAME`, `VK_PA1`, `VK_OEM_CLEAR`

Some key combinations may not trigger if reserved by Windows or keyboard software. And binding actions to the left and right mouse buttons (`VK_LBUTTON`, `VK_RBUTTON`) without a modifier is disabled for your safety.

> **Note:** Restart `explorer.exe` to apply **Show device name on audio flyout**.

## Related Mods
**Better Volume Control** is primarily designed around multi-device workflows—cycling playback devices via global hotkeys and showing the active device directly on the native Windows 11 volume flyout. Custom volume step, mute, and hold-repeat volume hotkeys are included as convenient extras so users can handle all basic audio controls in one mod without installing other mods or utilities.

- **Volume Key Step** covers only the custom media key step. In this mod, it is included as a supporting option for completeness.
- **Volume Hotkeys & Audio Router** is a comprehensive tool mod built around per-application audio routing outside `explorer.exe`. **Better Volume Control** provides convenient multi-device control integrated directly into `explorer.exe`.
- Switchers (**AudioSwap**, **Audio Output Device Switcher**, **Taskbar audio device switcher**, **Taskbar Audio Flipper**) do not support global hotkeys for cycling the active output device.

This mod combines global output-device cycling with include/exclude filters, an inline device label on the native Windows 11 volume flyout, and keyboard/mouse-button volume hotkeys.

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- volumeUpHotkey: ""
  $name: Volume up
  $description: Hotkey for volume up. For example "Ctrl+Up". Some key combinations may not trigger if reserved by Windows or keyboard software.
- volumeDownHotkey: ""
  $name: Volume down
  $description: Hotkey for volume down. For example "Ctrl+Down". Some key combinations may not trigger if reserved by Windows or keyboard software.
- volumeMuteHotkey: ""
  $name: Mute toggle
  $description: Hotkey for mute. For example "Ctrl+M". Some key combinations may not trigger if reserved by Windows or keyboard software.
- volumeStep: 2
  $name: Volume step
  $description: Percentage step for volume changes (1-50).
- overrideMediaVolumeKeys: false
  $name: Apply custom step volume for standard keys
  $description: Intercepts VK_VOLUME_UP, VK_VOLUME_DOWN, and VK_VOLUME_MUTE (keyboard volume wheel, laptop Fn keys) and applies the configured volume step.
- showDeviceLabel: true
  $name: Show device name on audio flyout
  $description: Shows active device name on Windows 11 audio flyout.
- cycleNextHotkey: ""
  $name: Next output device hotkey
  $description: Switches to the next active output device. Some key combinations may not trigger if reserved by Windows or keyboard software.
- cyclePrevHotkey: ""
  $name: Previous output device hotkey
  $description: Switches to the previous active output device. Some key combinations may not trigger if reserved by Windows or keyboard software.
- selectedDevices: ""
  $name: Included devices
  $description: Whitelist of devices to cycle through (matched by keywords in full device name). Leave empty to include all devices. Separate entries with ;
- excludedDevices: ""
  $name: Excluded devices
  $description: Blacklist of devices to skip when cycling (matched by keywords in full device name). Separate entries with ;
- deviceAliases:
  - - match: ""
      $name: Device name substring
      $description: Substring of the full device name (e.g. "Realtek" or "Bluetooth").
    - displayName: ""
      $name: Display name in flyout
      $description: Custom label shown on the volume flyout for matching devices.
  $name: Custom device display names
  $description: Optional custom names shown on the audio flyout when multiple devices share the same short name.

*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <functiondiscoverykeys_devpkey.h>
#include <propsys.h>
#include <wrl/client.h>
#include <servprov.h>
#include <windhawk_utils.h>

#ifdef GetCurrentTime
#undef GetCurrentTime
#endif

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <atomic>
#include <cwchar>
#include <cwctype>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>
#include <cmath>


namespace {
    using Microsoft::WRL::ComPtr;
    namespace wux = winrt::Windows::UI::Xaml;
    namespace wuxc = winrt::Windows::UI::Xaml::Controls;
    namespace wuxmedia = winrt::Windows::UI::Xaml::Media;

    constexpr wchar_t kInjectedLabelName[] = L"WhActiveDeviceLabel";
    constexpr double kDeviceLabelFontSize = 15.0;

    std::mutex g_deviceMutex;
    std::wstring g_deviceName = L"Audio Output";
                         
    std::mutex g_labelMutex;
    [[clang::no_destroy]] wuxc::TextBlock g_injectedLabel{nullptr};
    [[clang::no_destroy]] wuxc::Panel g_injectedHost{nullptr};
    [[clang::no_destroy]] winrt::Windows::UI::Core::CoreDispatcher g_labelDispatcher{nullptr};


    std::atomic<bool> g_showDeviceLabel{true};
    std::atomic<bool> g_stopping{false};
    std::atomic<bool> g_deviceRefreshNeeded{true};

    std::atomic<int> g_volumeStep{2};
    std::atomic<bool> g_overrideMediaVolumeKeys{false};
    
    std::atomic<DWORD> g_hotkeyThreadId{0};
    std::atomic<DWORD> g_actionThreadId{0};
    std::atomic<UINT> g_heldMouseVolVk{0};

    [[clang::no_destroy]] std::optional<std::thread> g_tapThread;
    [[clang::no_destroy]] std::optional<std::thread> g_hotkeyThread;
    [[clang::no_destroy]] std::optional<std::thread> g_actionThread;

    HHOOK g_kbHook = nullptr;
    HHOOK g_mouseHook = nullptr;
    HANDLE g_hotkeyThreadReady = nullptr;
    HANDLE g_actionThreadReady = nullptr;

    std::mutex g_filtersMutex;
    std::vector<std::wstring> g_cachedFilters;
    std::vector<std::wstring> g_cachedExcludes;

    static constexpr CLSID CLSID_ImmersiveShell = {
        0xC2F03A33, 0x21F5, 0x47FA,
        {0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39}};
    static constexpr GUID kAudioFlyout = {
        0x41F9D2FB, 0x7834, 0x4AB6,
        {0x8B, 0x1B, 0x73, 0xE7, 0x40, 0x64, 0xB4, 0x65}};

    static constexpr CLSID kClsidPolicyConfigClient = {
        0x870AF99C, 0x171D, 0x4F9E,
        {0xAF, 0x0D, 0xE6, 0x3D, 0xF4, 0x0C, 0x2B, 0xC9}};
    static constexpr IID kIidPolicyConfig = {
        0xF8679F50, 0x850A, 0x41CF,
        {0x9C, 0x72, 0x43, 0x0F, 0x29, 0x02, 0x90, 0xC8}};

    constexpr int kCycleNextHotkeyId = 0x5748;
    constexpr int kCyclePrevHotkeyId = 0x5749;
    constexpr int kVolumeUpHotkeyId = 0x574A;
    constexpr int kVolumeDownHotkeyId = 0x574B;
    constexpr int kVolumeMuteHotkeyId = 0x574C;

    constexpr UINT kMsgReloadHotkey = WM_APP + 1;
    constexpr UINT kMsgMouseRepeatStart = WM_APP + 2;
    constexpr UINT kMsgMouseRepeatStop = WM_APP + 3;

    void LoadSettings() {
        int step = Wh_GetIntSetting(L"volumeStep");
        g_volumeStep = (step >= 1 && step <= 50) ? step : 2;
        g_overrideMediaVolumeKeys = Wh_GetIntSetting(L"overrideMediaVolumeKeys") != 0;
        g_showDeviceLabel = Wh_GetIntSetting(L"showDeviceLabel") != 0;
    }

    bool ContainsIgnoreCase(const wchar_t* text, const wchar_t* needle) {
        if (!text || !needle || !*needle) {
            return false;
        }
        std::wstring hay(text);
        std::wstring sub(needle);
        for (auto& ch : hay) {
            ch = static_cast<wchar_t>(towlower(ch));
        }
        for (auto& ch : sub) {
            ch = static_cast<wchar_t>(towlower(ch));
        }
        return hay.find(sub) != std::wstring::npos;
    }

    std::wstring GetCurrentDeviceName() {
        std::lock_guard<std::mutex> lock(g_deviceMutex);
        return g_deviceName;
    }

    std::wstring TrimWide(const std::wstring& s) {
        size_t start = s.find_first_not_of(L" \t\r\n");
        if (start == std::wstring::npos) {
            return L"";
        }
        size_t end = s.find_last_not_of(L" \t\r\n");
        return s.substr(start, end - start + 1);
    }

    bool ParseHotkey(const std::wstring& spec, UINT& outMods, UINT& outVk) {
        static const std::unordered_map<std::wstring_view, UINT> vkMap = {
            // Letters A-Z
            {L"A", 0x41}, {L"B", 0x42}, {L"C", 0x43}, {L"D", 0x44},
            {L"E", 0x45}, {L"F", 0x46}, {L"G", 0x47}, {L"H", 0x48},
            {L"I", 0x49}, {L"J", 0x4A}, {L"K", 0x4B}, {L"L", 0x4C},
            {L"M", 0x4D}, {L"N", 0x4E}, {L"O", 0x4F}, {L"P", 0x50},
            {L"Q", 0x51}, {L"R", 0x52}, {L"S", 0x53}, {L"T", 0x54},
            {L"U", 0x55}, {L"V", 0x56}, {L"W", 0x57}, {L"X", 0x58},
            {L"Y", 0x59}, {L"Z", 0x5A},
            // Numbers 0-9
            {L"0", 0x30}, {L"1", 0x31}, {L"2", 0x32}, {L"3", 0x33},
            {L"4", 0x34}, {L"5", 0x35}, {L"6", 0x36}, {L"7", 0x37},
            {L"8", 0x38}, {L"9", 0x39},
            // Function keys F1-F24
            {L"F1", 0x70},  {L"F2", 0x71},  {L"F3", 0x72},  {L"F4", 0x73},
            {L"F5", 0x74},  {L"F6", 0x75},  {L"F7", 0x76},  {L"F8", 0x77},
            {L"F9", 0x78},  {L"F10", 0x79}, {L"F11", 0x7A}, {L"F12", 0x7B},
            {L"F13", 0x7C}, {L"F14", 0x7D}, {L"F15", 0x7E}, {L"F16", 0x7F},
            {L"F17", 0x80}, {L"F18", 0x81}, {L"F19", 0x82}, {L"F20", 0x83},
            {L"F21", 0x84}, {L"F22", 0x85}, {L"F23", 0x86}, {L"F24", 0x87},
            // Common keys
            {L"BACKSPACE", 0x08}, {L"TAB", 0x09}, {L"ENTER", 0x0D},
            {L"RETURN", 0x0D}, {L"PAUSE", 0x13}, {L"CAPSLOCK", 0x14},
            {L"ESCAPE", 0x1B}, {L"ESC", 0x1B}, {L"SPACE", 0x20},
            {L"SPACEBAR", 0x20}, {L"PAGEUP", 0x21}, {L"PAGEDOWN", 0x22},
            {L"END", 0x23}, {L"HOME", 0x24}, {L"LEFT", 0x25},
            {L"UP", 0x26}, {L"RIGHT", 0x27}, {L"DOWN", 0x28},
            {L"PRINTSCREEN", 0x2C}, {L"PRTSC", 0x2C}, {L"INSERT", 0x2D},
            {L"INS", 0x2D}, {L"DELETE", 0x2E}, {L"DEL", 0x2E},
            {L"HELP", 0x2F}, {L"SLEEP", 0x5F}, {L"APPS", 0x5D},
            {L"MENU", 0x5D},
            // Numpad keys
            {L"NUMPAD0", 0x60}, {L"NUMPAD1", 0x61}, {L"NUMPAD2", 0x62},
            {L"NUMPAD3", 0x63}, {L"NUMPAD4", 0x64}, {L"NUMPAD5", 0x65},
            {L"NUMPAD6", 0x66}, {L"NUMPAD7", 0x67}, {L"NUMPAD8", 0x68},
            {L"NUMPAD9", 0x69}, {L"NUM0", 0x60}, {L"NUM1", 0x61},
            {L"NUM2", 0x62}, {L"NUM3", 0x63}, {L"NUM4", 0x64},
            {L"NUM5", 0x65}, {L"NUM6", 0x66}, {L"NUM7", 0x67},
            {L"NUM8", 0x68}, {L"NUM9", 0x69}, {L"MULTIPLY", 0x6A},
            {L"ADD", 0x6B}, {L"SUBTRACT", 0x6D}, {L"DECIMAL", 0x6E},
            {L"DIVIDE", 0x6F}, {L"NUMLOCK", 0x90}, {L"SCROLLLOCK", 0x91},
            // Media keys
            {L"VOLUMEMUTE", 0xAD}, {L"VOLUMEDOWN", 0xAE},
            {L"VOLUMEUP", 0xAF}, {L"MEDIANEXT", 0xB0},
            {L"MEDIAPREV", 0xB1}, {L"MEDIASTOP", 0xB2},
            {L"MEDIAPLAYPAUSE", 0xB3},
            // Browser keys
            {L"BROWSERBACK", 0xA6}, {L"BROWSERFORWARD", 0xA7},
            {L"BROWSERREFRESH", 0xA8}, {L"BROWSERSTOP", 0xA9},
            {L"BROWSERSEARCH", 0xAA}, {L"BROWSERFAVORITES", 0xAB},
            {L"BROWSERHOME", 0xAC},
            // Modifier keys
            {L"LWIN", 0x5B}, {L"RWIN", 0x5C}, {L"LSHIFT", 0xA0},
            {L"RSHIFT", 0xA1}, {L"LCTRL", 0xA2}, {L"RCTRL", 0xA3},
            {L"LALT", 0xA4}, {L"RALT", 0xA5},
            // VK_ prefixed versions
            {L"VK_LBUTTON", 0x01}, {L"VK_RBUTTON", 0x02},
            {L"VK_CANCEL", 0x03}, {L"VK_MBUTTON", 0x04},
            {L"VK_XBUTTON1", 0x05}, {L"VK_XBUTTON2", 0x06},
            {L"VK_CLEAR", 0x0C}, {L"VK_SHIFT", 0x10},
            {L"VK_CONTROL", 0x11}, {L"VK_MENU", 0x12},
            {L"VK_KANA", 0x15}, {L"VK_HANGUL", 0x15},
            {L"VK_IME_ON", 0x16}, {L"VK_JUNJA", 0x17},
            {L"VK_FINAL", 0x18}, {L"VK_HANJA", 0x19},
            {L"VK_KANJI", 0x19}, {L"VK_IME_OFF", 0x1A},
            {L"VK_CONVERT", 0x1C}, {L"VK_NONCONVERT", 0x1D},
            {L"VK_ACCEPT", 0x1E}, {L"VK_MODECHANGE", 0x1F},
            {L"VK_SELECT", 0x29}, {L"VK_PRINT", 0x2A},
            {L"VK_EXECUTE", 0x2B}, {L"VK_SEPARATOR", 0x6C},
            {L"VK_LAUNCH_MAIL", 0xB4}, {L"VK_LAUNCH_MEDIA_SELECT", 0xB5},
            {L"VK_LAUNCH_APP1", 0xB6}, {L"VK_LAUNCH_APP2", 0xB7},
            {L"VK_OEM_1", 0xBA}, {L"VK_OEM_PLUS", 0xBB},
            {L"VK_OEM_COMMA", 0xBC}, {L"VK_OEM_MINUS", 0xBD},
            {L"VK_OEM_PERIOD", 0xBE}, {L"VK_OEM_2", 0xBF},
            {L"VK_OEM_3", 0xC0}, {L"VK_OEM_4", 0xDB},
            {L"VK_OEM_5", 0xDC}, {L"VK_OEM_6", 0xDD},
            {L"VK_OEM_7", 0xDE}, {L"VK_OEM_8", 0xDF},
            {L"VK_OEM_102", 0xE2}, {L"VK_PROCESSKEY", 0xE5},
            {L"VK_PACKET", 0xE7}, {L"VK_ATTN", 0xF6},
            {L"VK_CRSEL", 0xF7}, {L"VK_EXSEL", 0xF8},
            {L"VK_EREOF", 0xF9}, {L"VK_PLAY", 0xFA},
            {L"VK_ZOOM", 0xFB}, {L"VK_NONAME", 0xFC},
            {L"VK_PA1", 0xFD}, {L"VK_OEM_CLEAR", 0xFE},
        };

        outMods = 0;
        outVk = 0;

        size_t pos = 0;
        while (pos <= spec.size()) {
            size_t next = spec.find(L'+', pos);
            std::wstring tok = TrimWide(
                next == std::wstring::npos
                    ? spec.substr(pos)
                    : spec.substr(pos, next - pos));
            for (auto& ch : tok) {
                ch = static_cast<wchar_t>(towupper(ch));
            }

            if (tok == L"CTRL" || tok == L"CONTROL") {
                outMods |= MOD_CONTROL;
            } else if (tok == L"ALT") {
                outMods |= MOD_ALT;
            } else if (tok == L"SHIFT") {
                outMods |= MOD_SHIFT;
            } else if (tok == L"WIN" || tok == L"LWIN" || tok == L"RWIN") {
                outMods |= MOD_WIN;
            } else if (auto it = vkMap.find(tok); it != vkMap.end()) {
                outVk = it->second;
            }

            if (next == std::wstring::npos) {
                break;
            }
            pos = next + 1;
        }
        return outVk != 0;
    }
    void UpdateInjectedLabelOnUiThread() {
        if (!g_showDeviceLabel.load()) {
            return;
        }

        wuxc::TextBlock label{nullptr};
        {
            std::lock_guard<std::mutex> lock(g_labelMutex);
            label = g_injectedLabel;
        }
        if (!label) {
            return;
        }

        auto name = GetCurrentDeviceName();

        try {
            if (auto dispatcher = label.Dispatcher()) {
                dispatcher.RunAsync(
                    winrt::Windows::UI::Core::CoreDispatcherPriority::Normal,
                    [label, name]() {
                        try {
                            label.Text(name);
                            label.FontSize(kDeviceLabelFontSize);
                            label.Margin(wux::Thickness{-8.0, 0.0, -8.0, 0.0});
                        } catch (...) {}
                    });
            }
        } catch (...) {}
    }

    wuxc::TextBlock FindExistingLabel(const wuxc::Panel& panel) {
        if (!panel) {
            return nullptr;
        }
        try {
            for (auto const& child : panel.Children()) {
                if (auto fe = child.try_as<wux::FrameworkElement>()) {
                    if (fe.Name() == kInjectedLabelName) {
                        return fe.try_as<wuxc::TextBlock>();
                    }
                }
            }
        } catch (...) {}
        return nullptr;
    }

    void AttachLabelToNativeOsd(const wux::DependencyObject& matchedNode) {
        if (!g_showDeviceLabel.load()) {
            return;
        }

        try {
            wuxc::Panel hostPanel{nullptr};
            wuxmedia::Brush textBrush{nullptr};

            wux::DependencyObject cur = matchedNode;
            for (int depth = 0; depth < 5 && cur; ++depth) {
                if (!textBrush) {
                    if (auto tb = cur.try_as<wuxc::TextBlock>()) {
                        textBrush = tb.Foreground();
                    }
                }
                if (auto panel = cur.try_as<wuxc::Panel>()) {
                    hostPanel = panel;
                    if (panel.Children().Size() >= 2) {
                        break;
                    }
                }
                cur = wuxmedia::VisualTreeHelper::GetParent(cur);
            }

            if (!hostPanel) {
                return;
            }

            int sliderCol = -1;
            double sliderWidth = 0.0;
            for (auto const& child : hostPanel.Children()) {
                if (auto fe = child.try_as<wux::FrameworkElement>()) {
                    if (_wcsicmp(fe.Name().c_str(), L"volumeSlider") == 0) {
                        wuxmedia::TranslateTransform shift;
                        shift.Y(6.0);
                        fe.RenderTransform(shift);
                        sliderCol = wuxc::Grid::GetColumn(fe);
                        sliderWidth = fe.ActualWidth() > 0.0 ? fe.ActualWidth() : fe.Width();
                    }
                    if (!textBrush) {
                        if (auto tb = fe.try_as<wuxc::TextBlock>()) {
                            if (auto fg = tb.Foreground()) {
                                textBrush = fg;
                            }
                        }
                    }
                }
            }
            const double maxLabelWidth = ((sliderWidth > 20.0) ? sliderWidth : 150.0) + 16.0;


            auto applyGridPlacement = [&](const wuxc::TextBlock& target) {
                if (auto grid = hostPanel.try_as<wuxc::Grid>()) {
                    int cols = grid.ColumnDefinitions().Size();
                    if (sliderCol >= 0 && sliderCol < cols) {
                        wuxc::Grid::SetColumn(target, sliderCol);
                        wuxc::Grid::SetColumnSpan(target, 1);
                    } else if (cols > 1) {
                        wuxc::Grid::SetColumnSpan(target, cols);
                    }
                    int rows = grid.RowDefinitions().Size();
                    if (rows > 1) {
                        wuxc::Grid::SetRowSpan(target, rows);
                    }
                }
            };

            const auto devName = GetCurrentDeviceName();

            if (auto existing = FindExistingLabel(hostPanel)) {
                existing.IsTextScaleFactorEnabled(false);
                existing.Text(devName);
                existing.FontSize(kDeviceLabelFontSize);
                existing.Margin(wux::Thickness{-8.0, 0.0, -8.0, 0.0});
                existing.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
                existing.TextAlignment(wux::TextAlignment::Center);
                existing.TextTrimming(wux::TextTrimming::CharacterEllipsis);
                existing.TextWrapping(wux::TextWrapping::NoWrap);
                existing.MaxWidth(maxLabelWidth);
                existing.RenderTransform(nullptr);
                applyGridPlacement(existing);
                existing.InvalidateMeasure();

                std::lock_guard<std::mutex> lock(g_labelMutex);
                g_injectedLabel = existing;
                g_injectedHost = hostPanel;
                return;
            }

            wuxc::TextBlock label;
            label.Name(kInjectedLabelName);
            label.IsTextScaleFactorEnabled(false);
            label.Text(devName);
            label.FontSize(kDeviceLabelFontSize);
            label.Margin(wux::Thickness{-8.0, 0.0, -8.0, 0.0});
            label.RenderTransform(nullptr);
            label.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
            label.VerticalAlignment(wux::VerticalAlignment::Top);
            label.TextAlignment(wux::TextAlignment::Center);
            label.TextTrimming(wux::TextTrimming::CharacterEllipsis);
            label.TextWrapping(wux::TextWrapping::NoWrap);
            label.MaxWidth(maxLabelWidth);
            label.IsHitTestVisible(false);
            if (textBrush) {
                label.Foreground(textBrush);
            }

            applyGridPlacement(label);

            hostPanel.Children().Append(label);

            std::lock_guard<std::mutex> lock(g_labelMutex);
            g_injectedLabel = label;
            g_injectedHost = hostPanel;
        } catch (...) {
        }
    }



    void RemoveInjectedLabel(bool wait) {
        winrt::Windows::UI::Core::CoreDispatcher dispatcher{nullptr};
        {
            std::lock_guard<std::mutex> lock(g_labelMutex);
            dispatcher = g_labelDispatcher;
        }
        if (!dispatcher) {
            return;
        }

        try {
            auto op = dispatcher.RunAsync(
                winrt::Windows::UI::Core::CoreDispatcherPriority::Low,
                []() {
                    wuxc::TextBlock label{nullptr};
                    wuxc::Panel host{nullptr};
                    {
                        std::lock_guard<std::mutex> lock(g_labelMutex);
                        label = std::exchange(g_injectedLabel, nullptr);
                        host = std::exchange(g_injectedHost, nullptr);
                    }
                    if (!label || !host) {
                        return;
                    }
                    try {
                        for (auto const& child : host.Children()) {
                            if (auto fe = child.try_as<wux::FrameworkElement>()) {
                                if (_wcsicmp(fe.Name().c_str(), L"volumeSlider") == 0) {
                                    fe.RenderTransform(nullptr);
                                }
                            }
                        }
                        uint32_t idx = 0;
                        if (host.Children().IndexOf(label, idx)) {
                            host.Children().RemoveAt(idx);
                        }
                    } catch (...) {}
            });
            if (wait) {
                op.get();
                std::lock_guard<std::mutex> lock(g_labelMutex);
                g_labelDispatcher = nullptr;
            }

        } catch (...) {}
    }

    struct DeviceAlias {
        std::wstring match;
        std::wstring displayName;
    };
    std::mutex g_aliasesMutex;
    std::vector<DeviceAlias> g_cachedAliases;

    void ReloadDeviceAliasesCache() {
        std::vector<DeviceAlias> fresh;
        for (int i = 0;; ++i) {
            PCWSTR rawMatch = Wh_GetStringSetting(L"deviceAliases[%d].match", i);
            PCWSTR rawDisplay = Wh_GetStringSetting(L"deviceAliases[%d].displayName", i);
            std::wstring match = rawMatch ? TrimWide(rawMatch) : L"";
            std::wstring display = rawDisplay ? TrimWide(rawDisplay) : L"";
            if (rawMatch) Wh_FreeStringSetting(rawMatch);
            if (rawDisplay) Wh_FreeStringSetting(rawDisplay);

            if (match.empty() && display.empty()) {
                PCWSTR probeMatch = Wh_GetStringSetting(L"deviceAliases[%d].match", i + 1);
                PCWSTR probeDisplay = Wh_GetStringSetting(L"deviceAliases[%d].displayName", i + 1);
                bool hasNext = (probeMatch && *probeMatch) || (probeDisplay && *probeDisplay);
                if (probeMatch) Wh_FreeStringSetting(probeMatch);
                if (probeDisplay) Wh_FreeStringSetting(probeDisplay);
                if (!hasNext) {
                    break;
                }
                continue;
            }

            if (!match.empty() && !display.empty()) {
                fresh.push_back({std::move(match), std::move(display)});
            }
        }

        std::lock_guard<std::mutex> lock(g_aliasesMutex);
        g_cachedAliases = std::move(fresh);
    }

    std::wstring ReadDeviceFriendlyName(IMMDevice* device) {
        if (!device) {
            return L"Audio Output";
        }

        IPropertyStore* store = nullptr;
        if (FAILED(device->OpenPropertyStore(STGM_READ, &store)) || !store) {
            return L"Audio Output";
        }

        PROPVARIANT varName;
        PropVariantInit(&varName);
        std::wstring result = L"Audio Output";

        if (SUCCEEDED(store->GetValue(PKEY_Device_FriendlyName, &varName))) {
            if (varName.vt == VT_LPWSTR && varName.pwszVal && varName.pwszVal[0] != L'\0') {
                result = varName.pwszVal;
            }
        }

        PropVariantClear(&varName);
        store->Release();

        {
            std::lock_guard<std::mutex> lock(g_aliasesMutex);
            for (const auto& alias : g_cachedAliases) {
                if (ContainsIgnoreCase(result.c_str(), alias.match.c_str())) {
                    return alias.displayName;
                }
            }
        }

        size_t parenPos = result.find(L" (");
        if (parenPos != std::wstring::npos && parenPos > 0) {
            result.resize(parenPos);
        }
        return result;
    }


    class DeviceWatcher final : public IMMNotificationClient {
    public:
        ULONG STDMETHODCALLTYPE AddRef() override {
            return static_cast<ULONG>(InterlockedIncrement(&m_ref));
        }
        ULONG STDMETHODCALLTYPE Release() override {
            ULONG c = static_cast<ULONG>(InterlockedDecrement(&m_ref));
            if (c == 0) delete this;
            return c;
        }
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
            if (!ppv) return E_POINTER;
            if (riid == __uuidof(IUnknown) || riid == __uuidof(IMMNotificationClient)) {
                *ppv = static_cast<IMMNotificationClient*>(this);
                AddRef();
                return S_OK;
            }
            *ppv = nullptr;
            return E_NOINTERFACE;
        }

        bool Start() {
            if (FAILED(CoCreateInstance(
                    __uuidof(MMDeviceEnumerator),
                    nullptr,
                    CLSCTX_ALL,
                    __uuidof(IMMDeviceEnumerator),
                    reinterpret_cast<void**>(&m_enum))) ||
                !m_enum) {
                return false;
            }
            RefreshDefaultDevice();
            m_enum->RegisterEndpointNotificationCallback(this);
            return true;
        }

        void Stop() {
            if (m_enum) {
                m_enum->UnregisterEndpointNotificationCallback(this);
                m_enum->Release();
                m_enum = nullptr;
            }
        }

        void RefreshDefaultDevice() {
            if (!m_enum) return;
            IMMDevice* dev = nullptr;
            if (SUCCEEDED(m_enum->GetDefaultAudioEndpoint(eRender, eConsole, &dev)) && dev) {
                std::wstring name = ReadDeviceFriendlyName(dev);
                dev->Release();
                {
                    std::lock_guard<std::mutex> lock(g_deviceMutex);
                    g_deviceName = std::move(name);
                }
                UpdateInjectedLabelOnUiThread();
            }
        }

        HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(
            EDataFlow flow,
            ERole role,
            LPCWSTR) override {
            if (flow == eRender && role == eConsole && !g_stopping.load()) {
                g_deviceRefreshNeeded = true;
            }
            return S_OK;
        }

        HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { return S_OK; }
        HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }
        HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return S_OK; }
        HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override {
            return S_OK;
        }

    private:
        LONG m_ref = 1;
        IMMDeviceEnumerator* m_enum = nullptr;
    };

    using Slider_OnApplyTemplate_t = HRESULT(WINAPI*)(void* pThis);
    Slider_OnApplyTemplate_t Slider_OnApplyTemplate_Orig = nullptr;

    HRESULT WINAPI Slider_OnApplyTemplate_Hook(void* pThis) {
        HRESULT hr = Slider_OnApplyTemplate_Orig(pThis);
        if (SUCCEEDED(hr) && pThis && g_showDeviceLabel.load() && !g_stopping.load()) {
            try {
                ComPtr<IInspectable> insp;
                if (SUCCEEDED(reinterpret_cast<IUnknown*>(pThis)->QueryInterface(
                        IID_PPV_ARGS(&insp))) &&
                    insp) {
                    winrt::Windows::Foundation::IInspectable obj;
                    winrt::attach_abi(obj, insp.Detach());
                    if (auto fe = obj.try_as<wux::FrameworkElement>()) {
                        if (_wcsicmp(fe.Name().c_str(), L"volumeSlider") == 0) {
                            if (auto dispatcher = fe.Dispatcher()) {
                                {
                                    std::lock_guard<std::mutex> lock(g_labelMutex);
                                    g_labelDispatcher = dispatcher;
                                }
                                dispatcher.RunAsync(
                                    winrt::Windows::UI::Core::CoreDispatcherPriority::Low,
                                    [fe]() {
                                        if (!g_stopping.load()) {
                                            AttachLabelToNativeOsd(fe);
                                        }
                                    });
                            }
                        }
                    }
                }
            } catch (...) {}
        }
        return hr;
    }

    std::atomic<bool> g_xamlHooked{false};

    bool HookXamlSymbols(HMODULE module) {
        // Windows.UI.Xaml.dll
        WindhawkUtils::SYMBOL_HOOK hooks[] = {
            {
                {
                    LR"(public: virtual long __cdecl DirectUI::Slider::OnApplyTemplate(void))",
                    LR"(protected: virtual long __cdecl DirectUI::Slider::OnApplyTemplate(void))",
                },
                &Slider_OnApplyTemplate_Orig,
                Slider_OnApplyTemplate_Hook,
                false,
            },
        };
        if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
            Wh_Log(L"HookSymbols failed for Slider::OnApplyTemplate");
            return false;
        }
        return true;
    }

    using LoadLibraryExW_t = decltype(&LoadLibraryExW);
    LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

    HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
        HMODULE module = LoadLibraryExW_Original(name, file, flags);
        if (module && !g_xamlHooked.load() && !g_stopping.load() &&
            module == GetModuleHandleW(L"Windows.UI.Xaml.dll") &&
            !g_xamlHooked.exchange(true)) {
            if (HookXamlSymbols(module)) {
                Wh_ApplyHookOperations();
            }
        }
        return module;
    }

    void TapWorkerMain() {
        HRESULT hrCom = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

        auto* watcher = new DeviceWatcher();
        watcher->Start();

        while (!g_stopping.load()) {
            if (g_deviceRefreshNeeded.exchange(false)) {
                watcher->RefreshDefaultDevice();
            }
            Sleep(150);
        }

        watcher->Stop();
        watcher->Release();

        RemoveInjectedLabel(true);

        if (SUCCEEDED(hrCom)) {
            CoUninitialize();
        }
    }


    HRESULT ShowNativeVolumeFlyout() {
        ComPtr<IServiceProvider> shell;
        HRESULT hr = CoCreateInstance(
            CLSID_ImmersiveShell,
            nullptr,
            CLSCTX_LOCAL_SERVER | CLSCTX_ENABLE_CLOAKING,
            IID_PPV_ARGS(&shell));
        if (FAILED(hr) || !shell) {
            return FAILED(hr) ? hr : E_NOINTERFACE;
        }

        ComPtr<IUnknown> controller;
        hr = shell->QueryService(
            kAudioFlyout,
            kAudioFlyout,
            reinterpret_cast<void**>(controller.GetAddressOf()));
        if (FAILED(hr) || !controller) {
            return FAILED(hr) ? hr : E_NOINTERFACE;
        }

        using ShowFn = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, int, unsigned long);
        void** vtable = *reinterpret_cast<void***>(controller.Get());
        auto show = reinterpret_cast<ShowFn>(vtable[3]);
        return show(controller.Get(), 0, 10);
    }

    void ChangeOutputVolume(int deltaPercent, bool toggleMute) {
        ComPtr<IMMDeviceEnumerator> enumerator;
        HRESULT hr = CoCreateInstance(
            __uuidof(MMDeviceEnumerator),
            nullptr,
            CLSCTX_ALL,
            IID_PPV_ARGS(&enumerator));
        if (FAILED(hr) || !enumerator) {
            return;
        }

        ComPtr<IMMDevice> device;
        hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
        if (FAILED(hr) || !device) {
            return;
        }

        ComPtr<IAudioEndpointVolume> endpointVolume;
        hr = device->Activate(
            __uuidof(IAudioEndpointVolume),
            CLSCTX_ALL,
            nullptr,
            reinterpret_cast<void**>(endpointVolume.GetAddressOf()));
        if (FAILED(hr) || !endpointVolume) {
            return;
        }

        if (toggleMute) {
            BOOL muted = FALSE;
            hr = endpointVolume->GetMute(&muted);
            if (SUCCEEDED(hr)) {
                endpointVolume->SetMute(!muted, nullptr);
            }
        } else {
            float current = 0.0f;
            hr = endpointVolume->GetMasterVolumeLevelScalar(&current);
            if (SUCCEEDED(hr)) {
                float next = std::round((current * 100.0f) + static_cast<float>(deltaPercent)) / 100.0f;
                if (next < 0.0f) next = 0.0f;
                if (next > 1.0f) next = 1.0f;
                endpointVolume->SetMasterVolumeLevelScalar(next, nullptr);
                if (deltaPercent > 0 && next > 0.0f) {
                    endpointVolume->SetMute(FALSE, nullptr);
                }
            }
        }

        ShowNativeVolumeFlyout();
    }

    struct IPolicyConfigMinimal : public IUnknown {
        virtual HRESULT STDMETHODCALLTYPE GetMixFormat(LPCWSTR, void**) = 0;
        virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(LPCWSTR, INT, void**) = 0;
        virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(LPCWSTR) = 0;
        virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(LPCWSTR, void*, void*) = 0;
        virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(LPCWSTR, INT, PINT64, PINT64) = 0;
        virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(LPCWSTR, PINT64) = 0;
        virtual HRESULT STDMETHODCALLTYPE GetShareMode(LPCWSTR, void*) = 0;
        virtual HRESULT STDMETHODCALLTYPE SetShareMode(LPCWSTR, void*) = 0;
        virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(LPCWSTR, BOOL, const PROPERTYKEY&, PROPVARIANT*) = 0;
        virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(LPCWSTR, BOOL, const PROPERTYKEY&, PROPVARIANT*) = 0;
        virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(LPCWSTR wszDeviceId, ERole role) = 0;
        virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(LPCWSTR, INT) = 0;
    };
    std::vector<std::wstring> SplitFilterList(PCWSTR settingName) {
        std::vector<std::wstring> out;
        PCWSTR raw = Wh_GetStringSetting(settingName);
        std::wstring all = raw ? raw : L"";
        if (raw) {
            Wh_FreeStringSetting(raw);
        }

        size_t pos = 0;
        while (pos <= all.size()) {
            size_t next = all.find_first_of(L"\r\n;", pos);
            std::wstring item = TrimWide(
                next == std::wstring::npos
                    ? all.substr(pos)
                    : all.substr(pos, next - pos));
            if (!item.empty()) {
                out.push_back(std::move(item));
            }
            if (next == std::wstring::npos) {
                break;
            }
            pos = next + 1;
        }
        return out;
    }

    void ReloadDeviceFiltersCache() {
        std::vector<std::wstring> freshFilters = SplitFilterList(L"selectedDevices");
        std::vector<std::wstring> freshExcludes = SplitFilterList(L"excludedDevices");

        std::lock_guard<std::mutex> lock(g_filtersMutex);
        g_cachedFilters = std::move(freshFilters);
        g_cachedExcludes = std::move(freshExcludes);
    }

    std::wstring ReadRawDeviceName(IMMDevice* device) {
        IPropertyStore* store = nullptr;
        if (FAILED(device->OpenPropertyStore(STGM_READ, &store)) || !store) {
            return L"";
        }
        PROPVARIANT var;
        PropVariantInit(&var);
        std::wstring name;
        if (SUCCEEDED(store->GetValue(PKEY_Device_FriendlyName, &var)) &&
            var.vt == VT_LPWSTR && var.pwszVal) {
            name = var.pwszVal;
        }
        PropVariantClear(&var);
        store->Release();
        return name;
    }

    void CycleOutputDevice(int step) {
        std::vector<std::wstring> filters;
        std::vector<std::wstring> excludes;
        {
            std::lock_guard<std::mutex> lock(g_filtersMutex);
            filters = g_cachedFilters;
            excludes = g_cachedExcludes;
        }

        ComPtr<IMMDeviceEnumerator> enumerator;
        if (FAILED(CoCreateInstance(
                __uuidof(MMDeviceEnumerator),
                nullptr,
                CLSCTX_ALL,
                IID_PPV_ARGS(&enumerator))) ||
            !enumerator) {
            return;
        }

        std::wstring currentId;
        ComPtr<IMMDevice> currentDev;
        if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &currentDev)) &&
            currentDev) {
            LPWSTR rawId = nullptr;
            if (SUCCEEDED(currentDev->GetId(&rawId)) && rawId) {
                currentId = rawId;
                CoTaskMemFree(rawId);
            }
        }

        ComPtr<IMMDeviceCollection> collection;
        if (FAILED(enumerator->EnumAudioEndpoints(
                eRender, DEVICE_STATE_ACTIVE, &collection)) ||
            !collection) {
            return;
        }

        UINT count = 0;
        collection->GetCount(&count);

        struct EndpointEntry {
            std::wstring id;
            std::wstring name;
        };
        std::vector<EndpointEntry> targets;

        for (UINT i = 0; i < count; ++i) {
            ComPtr<IMMDevice> dev;
            if (FAILED(collection->Item(i, &dev)) || !dev) {
                continue;
            }
            LPWSTR rawId = nullptr;
            if (FAILED(dev->GetId(&rawId)) || !rawId) {
                continue;
            }
            std::wstring id(rawId);
            CoTaskMemFree(rawId);
            std::wstring fullName = ReadRawDeviceName(dev.Get());

            bool excluded = false;
            for (const auto& ex : excludes) {
                if (ContainsIgnoreCase(fullName.c_str(), ex.c_str()) ||
                    ContainsIgnoreCase(id.c_str(), ex.c_str())) {
                    excluded = true;
                    break;
                }
            }
            if (excluded) {
                continue;
            }

            bool allowed = filters.empty();
            if (!allowed) {
                for (const auto& f : filters) {
                    if (ContainsIgnoreCase(fullName.c_str(), f.c_str())) {
                        allowed = true;
                        break;
                    }
                }
            }
            if (allowed) {
                targets.push_back({std::move(id), std::move(fullName)});
            }
        }

        if (targets.size() < 2) {
            return;
        }

        size_t currentIdx = 0;
        bool foundCurrent = false;
        for (size_t i = 0; i < targets.size(); ++i) {
            if (targets[i].id == currentId) {
                currentIdx = i;
                foundCurrent = true;
                break;
            }
        }

        size_t countTargets = targets.size();
        size_t nextIdx = foundCurrent
                             ? ((step >= 0)
                                    ? (currentIdx + 1) % countTargets
                                    : (currentIdx + countTargets - 1) % countTargets)
                             : ((step >= 0) ? 0 : (countTargets - 1));

        ComPtr<IPolicyConfigMinimal> policy;
        if (FAILED(CoCreateInstance(
                kClsidPolicyConfigClient,
                nullptr,
                CLSCTX_ALL,
                kIidPolicyConfig,
                reinterpret_cast<void**>(policy.GetAddressOf()))) ||
            !policy) {
            return;
        }

        const wchar_t* targetId = targets[nextIdx].id.c_str();
        if (FAILED(policy->SetDefaultEndpoint(targetId, eConsole)) ||
            FAILED(policy->SetDefaultEndpoint(targetId, eMultimedia)) ||
            FAILED(policy->SetDefaultEndpoint(targetId, eCommunications))) {
            return;
        }

        Sleep(200);
        ShowNativeVolumeFlyout();
    }
    struct Hotkey {
        UINT mods = 0;
        UINT vk = 0;
    };

    Hotkey g_nextHk, g_prevHk, g_volUpHk, g_volDownHk, g_volMuteHk;

    Hotkey ReadHotkey(LPCWSTR name) {
        Hotkey hk;
        if (PCWSTR raw = Wh_GetStringSetting(name)) {
            std::wstring spec = TrimWide(raw);
            Wh_FreeStringSetting(raw);
            if (!spec.empty()) {
                ParseHotkey(spec, hk.mods, hk.vk);
                if ((hk.vk == VK_LBUTTON || hk.vk == VK_RBUTTON) && hk.mods == 0) {
                    hk = {};
                }
            }
        }
        return hk;
    }

    bool IsPressed(const Hotkey& hk, UINT vk, UINT mods) {
        return hk.vk != 0 && hk.vk == vk && hk.mods == mods;
    }

    bool IsMouseVk(UINT vk) {
        return vk == VK_LBUTTON || vk == VK_RBUTTON || vk == VK_MBUTTON ||
               vk == VK_XBUTTON1 || vk == VK_XBUTTON2;
    }

    bool HandleInputEvent(UINT vk, bool isDown, bool allowMediaOverride) {
        static UINT heldOnceVk = 0;

        if (!isDown) {
            if (vk == heldOnceVk) {
                heldOnceVk = 0;
            }
            UINT heldMouse = g_heldMouseVolVk.load();
            if (heldMouse != 0 &&
                (vk == heldMouse || vk == VK_LCONTROL || vk == VK_RCONTROL ||
                 vk == VK_CONTROL || vk == VK_LMENU || vk == VK_RMENU ||
                 vk == VK_MENU || vk == VK_LSHIFT || vk == VK_RSHIFT ||
                 vk == VK_SHIFT || vk == VK_LWIN || vk == VK_RWIN)) {
                g_heldMouseVolVk = 0;
                if (DWORD tid = g_hotkeyThreadId.load()) {
                    PostThreadMessageW(tid, kMsgMouseRepeatStop, 0, 0);
                }
            }
            return false;
        }

        UINT mods = 0;
        if (GetAsyncKeyState(VK_CONTROL) & 0x8000) mods |= MOD_CONTROL;
        if (GetAsyncKeyState(VK_MENU) & 0x8000) mods |= MOD_ALT;
        if (GetAsyncKeyState(VK_SHIFT) & 0x8000) mods |= MOD_SHIFT;
        if ((GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN)) & 0x8000) mods |= MOD_WIN;

        DWORD tid = g_hotkeyThreadId.load();
        int action = 0;
        bool allowRepeat = false;

        if (IsPressed(g_nextHk, vk, mods)) {
            action = kCycleNextHotkeyId;
        } else if (IsPressed(g_prevHk, vk, mods)) {
            action = kCyclePrevHotkeyId;
        } else if (IsPressed(g_volUpHk, vk, mods)) {
            action = kVolumeUpHotkeyId;
            allowRepeat = true;
        } else if (IsPressed(g_volDownHk, vk, mods)) {
            action = kVolumeDownHotkeyId;
            allowRepeat = true;
        } else if (IsPressed(g_volMuteHk, vk, mods)) {
            action = kVolumeMuteHotkeyId;
        } else if (allowMediaOverride && g_overrideMediaVolumeKeys.load()) {
            if (vk == VK_VOLUME_UP) {
                action = kVolumeUpHotkeyId;
                allowRepeat = true;
            } else if (vk == VK_VOLUME_DOWN) {
                action = kVolumeDownHotkeyId;
                allowRepeat = true;
            } else if (vk == VK_VOLUME_MUTE) {
                action = kVolumeMuteHotkeyId;
            }
        }

        if (action == 0 || tid == 0) {
            return false;
        }

        if (!allowRepeat) {
            if (heldOnceVk == vk) {
                return true;
            }
            heldOnceVk = vk;
        }

        PostThreadMessageW(tid, WM_HOTKEY, action, 0);

        if (allowRepeat && IsMouseVk(vk)) {
            g_heldMouseVolVk = vk;
            PostThreadMessageW(
                tid,
                kMsgMouseRepeatStart,
                static_cast<WPARAM>(action),
                static_cast<LPARAM>(vk));
        }
        return true;
    }

    void GetWindowsRepeatTiming(UINT& outDelayMs, UINT& outIntervalMs) {
        int delay = 1;
        DWORD speed = 31;
        SystemParametersInfoW(SPI_GETKEYBOARDDELAY, 0, &delay, 0);
        SystemParametersInfoW(SPI_GETKEYBOARDSPEED, 0, &speed, 0);

        if (delay < 0) delay = 0;
        if (delay > 3) delay = 3;
        if (speed > 31) speed = 31;

        outDelayMs = static_cast<UINT>((delay + 1) * 250);
        const double cps = 2.5 + (static_cast<double>(speed) / 31.0) * (30.0 - 2.5);
        outIntervalMs = static_cast<UINT>(1000.0 / cps);
    }

    LRESULT CALLBACK InputHook(int nCode, WPARAM wParam, LPARAM lParam) {
        if (nCode == HC_ACTION) {
            if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN ||
                wParam == WM_KEYUP || wParam == WM_SYSKEYUP) {
                UINT vk = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam)->vkCode;
                bool isDown = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
                if (HandleInputEvent(vk, isDown, true)) {
                    return 1;
                }
                return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
            }

            const auto* ms = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
            UINT vk = 0;
            bool isDown = false;
            switch (wParam) {
                case WM_LBUTTONDOWN: vk = VK_LBUTTON; isDown = true; break;
                case WM_LBUTTONUP:   vk = VK_LBUTTON; break;
                case WM_RBUTTONDOWN: vk = VK_RBUTTON; isDown = true; break;
                case WM_RBUTTONUP:   vk = VK_RBUTTON; break;
                case WM_MBUTTONDOWN: vk = VK_MBUTTON; isDown = true; break;
                case WM_MBUTTONUP:   vk = VK_MBUTTON; break;
                case WM_XBUTTONDOWN:
                case WM_XBUTTONUP: {
                    WORD xbtn = HIWORD(ms->mouseData);
                    if (xbtn == XBUTTON1) vk = VK_XBUTTON1;
                    else if (xbtn == XBUTTON2) vk = VK_XBUTTON2;
                    isDown = (wParam == WM_XBUTTONDOWN);
                    break;
                }
                default:
                    break;
            }

            if (vk != 0) {
                if (HandleInputEvent(vk, isDown, false)) {
                    return 1;
                }
                return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
            }
        }
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }
    bool NeedsKeyboardHook() {
        return g_overrideMediaVolumeKeys.load() ||
               (g_nextHk.vk != 0 && !IsMouseVk(g_nextHk.vk)) ||
               (g_prevHk.vk !=0 && !IsMouseVk(g_prevHk.vk)) ||
               (g_volUpHk.vk != 0 && !IsMouseVk(g_volUpHk.vk)) ||
               (g_volDownHk.vk != 0 && !IsMouseVk(g_volDownHk.vk)) ||
               (g_volMuteHk.vk != 0 && !IsMouseVk(g_volMuteHk.vk));
    }
    bool NeedsMouseHook() {
        return IsMouseVk(g_nextHk.vk) ||
               IsMouseVk(g_prevHk.vk) ||
               IsMouseVk(g_volUpHk.vk) ||
               IsMouseVk(g_volDownHk.vk) ||
               IsMouseVk(g_volMuteHk.vk);
    }

    void ActionWorkerMain() {
        HRESULT hrCom = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        MSG msg{};
        PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
        g_actionThreadId = GetCurrentThreadId();
        if (g_actionThreadReady) {
            SetEvent(g_actionThreadReady);
        }

        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            if (msg.message == WM_HOTKEY) {
                if (msg.wParam == kVolumeUpHotkeyId ||
                    msg.wParam == kVolumeDownHotkeyId) {
                    MSG dup{};
                    while (PeekMessageW(&dup, nullptr, WM_HOTKEY, WM_HOTKEY, PM_REMOVE)) {
                        if (dup.wParam != msg.wParam) {
                            PostThreadMessageW(GetCurrentThreadId(), WM_HOTKEY, dup.wParam, dup.lParam);
                            break;
                        }
                    }
                }

                if (msg.wParam == kCycleNextHotkeyId) {
                    CycleOutputDevice(+1);
                } else if (msg.wParam == kCyclePrevHotkeyId) {
                    CycleOutputDevice(-1);
                } else if (msg.wParam == kVolumeUpHotkeyId) {
                    ChangeOutputVolume(+g_volumeStep.load(), false);
                } else if (msg.wParam == kVolumeDownHotkeyId) {
                    ChangeOutputVolume(-g_volumeStep.load(), false);
                } else if (msg.wParam == kVolumeMuteHotkeyId) {
                    ChangeOutputVolume(0, true);
                }
            }
        }


        g_actionThreadId = 0;
        if (SUCCEEDED(hrCom)) {
            CoUninitialize();
        }
    }

    void HotkeyWorkerMain() {
        MSG msg{};
        PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
        g_hotkeyThreadId = GetCurrentThreadId();
        if (g_hotkeyThreadReady) {
            SetEvent(g_hotkeyThreadReady);
        }

        UINT_PTR mouseTimerId = 0;
        int mouseRepeatAction = 0;
        UINT repeatDelayMs = 500;
        UINT repeatIntervalMs = 33;

        auto stopMouseRepeat = [&]() {
            if (mouseTimerId != 0) {
                KillTimer(nullptr, mouseTimerId);
                mouseTimerId = 0;
            }
            mouseRepeatAction = 0;
            g_heldMouseVolVk = 0;
        };

        auto syncHooks = [&]() {
            if (NeedsKeyboardHook()) {
                if (!g_kbHook) {
                    g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, InputHook, nullptr, 0);
                }
            } else if (g_kbHook) {
                UnhookWindowsHookEx(g_kbHook);
                g_kbHook = nullptr;
            }

            if (NeedsMouseHook()) {
                if (!g_mouseHook) {
                    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, InputHook, nullptr, 0);
                }
            } else if (g_mouseHook) {
                UnhookWindowsHookEx(g_mouseHook);
                g_mouseHook = nullptr;
            }
        };

        auto loadAll = [&]() {
            stopMouseRepeat();
            g_nextHk = ReadHotkey(L"cycleNextHotkey");
            g_prevHk = ReadHotkey(L"cyclePrevHotkey");
            g_volUpHk = ReadHotkey(L"volumeUpHotkey");
            g_volDownHk = ReadHotkey(L"volumeDownHotkey");
            g_volMuteHk = ReadHotkey(L"volumeMuteHotkey");
            syncHooks();
        };
        loadAll();

        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            if (msg.message == WM_HOTKEY) {
                if (DWORD actionTid = g_actionThreadId.load()) {
                    PostThreadMessageW(actionTid, WM_HOTKEY, msg.wParam, 0);
                }
            } else if (msg.message == kMsgMouseRepeatStart) {
                stopMouseRepeat();
                g_heldMouseVolVk = static_cast<UINT>(msg.lParam);
                GetWindowsRepeatTiming(repeatDelayMs, repeatIntervalMs);
                mouseRepeatAction = static_cast<int>(msg.wParam);
                mouseTimerId = SetTimer(nullptr, 0, repeatDelayMs, nullptr);
            } else if (msg.message == kMsgMouseRepeatStop) {
                stopMouseRepeat();
            } else if (msg.message == WM_TIMER && mouseTimerId != 0 &&
                       msg.wParam == mouseTimerId) {
                KillTimer(nullptr, mouseTimerId);
                mouseTimerId = SetTimer(nullptr, 0, repeatIntervalMs, nullptr);
                if (DWORD actionTid = g_actionThreadId.load()) {
                    if (mouseRepeatAction == kVolumeUpHotkeyId ||
                        mouseRepeatAction == kVolumeDownHotkeyId) {
                        PostThreadMessageW(
                            actionTid,
                            WM_HOTKEY,
                            static_cast<WPARAM>(mouseRepeatAction),
                            0);
                    }
                }
            } else if (msg.message == kMsgReloadHotkey) {
                loadAll();
            }
        }

        stopMouseRepeat();
        if (g_mouseHook) {
            UnhookWindowsHookEx(g_mouseHook);
            g_mouseHook = nullptr;
        }
        if (g_kbHook) {
            UnhookWindowsHookEx(g_kbHook);
            g_kbHook = nullptr;
        }
        g_hotkeyThreadId = 0;
    }
}  // namespace

BOOL Wh_ModInit() {
    g_stopping = false;
    g_xamlHooked = false;
    g_deviceRefreshNeeded = true;
    LoadSettings();
    ReloadDeviceFiltersCache();
    ReloadDeviceAliasesCache();

    if (HMODULE xaml = GetModuleHandleW(L"Windows.UI.Xaml.dll")) {
        g_xamlHooked = true;
        HookXamlSymbols(xaml);
    } else if (HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll")) {
        auto pLoadLibraryExW = reinterpret_cast<LoadLibraryExW_t>(
            GetProcAddress(kernelBase, "LoadLibraryExW"));
        if (pLoadLibraryExW) {
            WindhawkUtils::SetFunctionHook(
                reinterpret_cast<void*>(pLoadLibraryExW),
                reinterpret_cast<void*>(LoadLibraryExW_Hook),
                reinterpret_cast<void**>(&LoadLibraryExW_Original));
        }
    }

    g_actionThreadReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_hotkeyThreadReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);

    g_tapThread.emplace(TapWorkerMain);
    g_actionThread.emplace(ActionWorkerMain);
    g_hotkeyThread.emplace(HotkeyWorkerMain);

    if (g_actionThreadReady) {
        WaitForSingleObject(g_actionThreadReady, INFINITE);
        CloseHandle(g_actionThreadReady);
        g_actionThreadReady = nullptr;
    }
    if (g_hotkeyThreadReady) {
        WaitForSingleObject(g_hotkeyThreadReady, INFINITE);
        CloseHandle(g_hotkeyThreadReady);
        g_hotkeyThreadReady = nullptr;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_xamlHooked.load()) {
        if (HMODULE xaml = GetModuleHandleW(L"Windows.UI.Xaml.dll")) {
            if (!g_xamlHooked.exchange(true)) {
                if (HookXamlSymbols(xaml)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }
}


void Wh_ModUninit() {
    g_stopping = true;
    if (DWORD tid = g_hotkeyThreadId.load()) {
        PostThreadMessageW(tid, WM_QUIT, 0, 0);
    }
    if (g_hotkeyThread && g_hotkeyThread->joinable()) {
        g_hotkeyThread->join();
    }
    g_hotkeyThread.reset();

    if (DWORD actionTid = g_actionThreadId.load()) {
        PostThreadMessageW(actionTid, WM_QUIT, 0, 0);
    }
    if (g_actionThread && g_actionThread->joinable()) {
        g_actionThread->join();
    }
    g_actionThread.reset();

    if (g_tapThread && g_tapThread->joinable()) {
        g_tapThread->join();
    }
    g_tapThread.reset();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    ReloadDeviceFiltersCache();
    ReloadDeviceAliasesCache();
    g_deviceRefreshNeeded = true;

    if (DWORD tid = g_hotkeyThreadId.load()) {
        PostThreadMessageW(tid, kMsgReloadHotkey, 0, 0);
    }
    if (g_showDeviceLabel.load()) {
        UpdateInjectedLabelOnUiThread();
    } else {
        RemoveInjectedLabel(false);
    }
}
