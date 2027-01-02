// ==WindhawkMod==
// @id              keylens
// @name            KeyLens: A Keyboard Stroke Visualizer
// @description     Shows your keys, shortcuts and mouse clicks on screen in a glass overlay, for tutorials, recordings and screen sharing
// @version         1.0.0
// @author          jaderans
// @github          https://github.com/jaderans
// @include         windhawk.exe
// @compilerOptions -ld2d1 -ld3d11 -ldwmapi -ldwrite -lole32 -loleaut32 -lruntimeobject -lshcore -lshell32 -luser32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# KeyLens: A Keyboard Stroke Visualizer

Shows the keys you press, what each shortcut does, and your mouse clicks, in a
glass overlay that stays out of the way. Made for video tutorials, screen
sharing and teaching.

![Corner keys](https://raw.githubusercontent.com/jaderans/jworks-keylens/main/images/corner-keys.webp)

![Whole keyboard](https://raw.githubusercontent.com/jaderans/jworks-keylens/main/images/whole-keyboard.png)

## Two views

* **Corner keys** show only what you press, in the bottom right of the screen.
* **Whole keyboard** docks a keyboard and mouse at the bottom. It reserves its
  own strip, the way the taskbar does, so windows shrink to fit and nothing is
  covered. Full-screen apps don't leave room for it, so corner keys show there
  instead.

Press **Ctrl+Alt+F10** to switch between them and **Ctrl+Alt+F11** to pause. You can
change both in the settings.

## What it shows

* Shortcuts with their meaning, such as "Copy" under Ctrl + C.
* Tools on a single key, such as "Brush" under B in Photoshop. They have no name
  while you're typing text.
* Repeats, such as Ctrl + Z ×3.
* Typing, or shortcuts only if you prefer.
* Clicks, double-clicks, drags and scrolling, with a ring at the pointer.

## Apps it knows

* **Adobe**: Photoshop, Illustrator, InDesign, Premiere Pro, After Effects,
  Lightroom Classic, Audition, Acrobat
* **Art and design**: Clip Studio Paint, Krita, GIMP, Inkscape, Figma, Blender,
  AutoCAD, Paint
* **Video and audio**: DaVinci Resolve, CapCut, OBS Studio, Audacity, VLC, Spotify
* **Office and chat**: Word, Excel, PowerPoint, Outlook, Teams, Slack, Discord,
  Telegram, Zoom, Notion
* **Code**: Visual Studio Code and editors based on it, Visual Studio, IntelliJ
  IDEA and other JetBrains editors, Notepad++, Windows Terminal
* **Browsers and Windows**: Chrome, Edge, Brave, Firefox, Opera, Vivaldi, File
  Explorer, and the shortcuts of Windows itself

Other apps get the names that nearly all apps share, such as "Save". All names
are for the default shortcuts. If you changed yours, or miss a name, add your own
in the settings.

## Privacy

* Keys are never saved, logged or sent anywhere. KeyLens has no internet code and
  writes no files.
* It only reads keys while it's on screen. A small dot shows that it's
  listening. Pausing stops the reading completely.
* Typing in password boxes is hidden. Not every password box can be recognized,
  a password prompt in a terminal for example, so pause KeyLens before typing
  one of those.
* It never shows in the apps you list in the settings. Common password managers
  are on the list already.
* Keys sent by other programs, such as a password manager filling in a form, are
  ignored unless you turn them on.

## Good to know

* **Share or record the whole screen.** If you share a single window, viewers
  see only that window and not KeyLens.
* A hotkey you choose stops working in other apps while KeyLens runs. If it types
  a character on your keyboard, as many do with Ctrl+Alt (AltGr), KeyLens doesn't
  take it and asks you to choose another.
* To recognize password boxes, KeyLens uses the accessibility features of the app
  in front. Browsers and apps built on one, such as Slack, may use a little more
  memory and processor time for it. Turning off "Hide typing in password boxes"
  avoids that.
* Windows notifications appear in the same corner. Turn on Do not disturb while
  recording, or choose another corner.
* Windows doesn't let KeyLens see keys pressed in apps that run as
  administrator.
* The blur needs Windows 11 with transparency effects turned on. Without it,
  panels are plain and slightly see-through.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- display: corner
  $name: What to show
  $description: You can switch between the two at any time with the hotkey below.
  $options:
  - corner: Only the keys I press, in a corner of the screen
  - keyboard: The whole keyboard, docked at the bottom
- theme: glass
  $name: Theme
  $options:
  - glass: Glass
  - frost: Frost (light glass)
  - midnight: Midnight (dark)
  - paper: Paper (light)
  - neon: Neon
  - contrast: High contrast
- shortcutsOnly: false
  $name: Shortcuts only
  $description: >-
    Hides ordinary typing. Shortcuts, special keys, mouse clicks and tools on a
    single key, such as B for Brush in Photoshop, still show.
- actionNames: true
  $name: Show what shortcuts do
  $description: >-
    For example, shows "Copy" under Ctrl + C. The names fit the app in front.
- repeatCounter: true
  $name: Count repeats
  $description: For example, shows ×3 when you press Ctrl + Z three times.
- mouseClicks: true
  $name: Show mouse clicks and scrolling
- clickRipples: true
  $name: Click ripples
  $description: >-
    Draws a ring at the pointer on each click, in a different color for each
    button.
- monitor: primary
  $name: Monitor
  $options:
  - primary: Main monitor
  - mouse: Follow the mouse
  - first: First from the left
  - second: Second from the left
  - third: Third from the left
- hotkeys:
  - switchDisplay: Ctrl+Alt+F10
    $name: Switch between corner keys and whole keyboard
  - pause: Ctrl+Alt+F11
    $name: Pause and resume
    $description: >-
      While paused, KeyLens doesn't listen to the keyboard or mouse at all.
  $name: Hotkeys
  $description: >-
    Leave one empty to turn it off. A hotkey that types a character on your
    keyboard can't be used.
- corner:
  - position: bottomRight
    $name: Position
    $options:
    - bottomRight: Bottom right
    - bottomCenter: Bottom center
    - bottomLeft: Bottom left
    - topRight: Top right
    - topCenter: Top center
    - topLeft: Top left
  - size: 100
    $name: Size (percent)
    $description: From 50 to 300.
  - hideAfter: 2500
    $name: Hide keys after (milliseconds)
    $description: From 500 to 20000.
  - lines: 3
    $name: Lines on screen
    $description: How many recent shortcuts stay visible at once, from 1 to 6.
  $name: Corner keys
- keyboard:
  - shape: us
    $name: Keyboard shape
    $options:
    - us: US
    - usCompact: US, no number pad
    - eu: European (tall Enter key)
    - euCompact: European, no number pad
  - size: 100
    $name: Size (percent)
    $description: From 60 to 200. It shrinks by itself on narrow monitors.
  $name: Whole keyboard
- colors:
  - accent: ""
    $name: Highlight
  - text: ""
    $name: Text
  - key: ""
    $name: Keys
  - panel: ""
    $name: Panel
  - font: ""
    $name: Font
    $description: The name of an installed font, such as Consolas.
  $name: My own theme
  $description: >-
    Changes the theme chosen above. Use color codes such as #3399FF, or
    #803399FF to make a color see-through. Leave a box empty to keep the theme's
    own value.
- privacy:
  - hidePasswords: true
    $name: Hide typing in password boxes
    $description: >-
      Not every password box can be recognized. Pause KeyLens before typing a
      password in a terminal.
  - hideInApps: [1Password.exe, Bitwarden.exe, Dashlane.exe, KeePass.exe, KeePassXC.exe, LastPass.exe, NordPass.exe, ProtonPass.exe, CredentialUIBroker.exe]
    $name: Never show in these apps
    $description: >-
      KeyLens stops listening while one of these apps is in front.
  - showInjected: false
    $name: Show keys sent by other programs
    $description: >-
      Needed for on-screen keyboards, remote control and AutoHotkey. Password
      managers also type this way, so leave it off if you use one.
  $name: Privacy
- shortcutNames: [""]
  $name: My own shortcut names
  $description: >-
    For example "Ctrl+Shift+B = Build". To name a shortcut in one app only, put
    the app first, as in "Photoshop.exe: Ctrl+Y = Proof colors". For a shortcut
    with two steps, write "Ctrl+K, Ctrl+C = Comment". These replace the built-in
    names.
*/
// ==/WindhawkModSettings==

// KeyLens runs in its own windhawk.exe process. It isn't loaded into other
// programs and doesn't change them.
//
// Rules this code has to keep. tests/check-safety.ps1 in the repository checks
// them:
// * Keys are held in memory only until they leave the screen. Nothing is written
//   to disk, the registry, the clipboard or the log, and nothing goes online.
// * Windows is asked for key presses only while KeyLens is on screen. Pausing it,
//   or bringing an app from the "never show" list to the front, stops that.
// * KeyLens only listens. It can't block, change or send keys.

#include <windows.h>

#include <d2d1_1.h>
#include <d3d11.h>
#include <dispatcherqueue.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <dxgi.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <uiautomationclient.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cwctype>
#include <deque>
#include <functional>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace wuc = winrt::Windows::UI::Composition;
using winrt::com_ptr;

constexpr double kNever = std::numeric_limits<double>::infinity();

////////////////////////////////////////////////////////////////////////////////
// Small helpers
////////////////////////////////////////////////////////////////////////////////

double NowMs() {
    static const double ticksPerMs = [] {
        LARGE_INTEGER frequency;
        QueryPerformanceFrequency(&frequency);
        return frequency.QuadPart / 1000.0;
    }();
    LARGE_INTEGER ticks;
    QueryPerformanceCounter(&ticks);
    return ticks.QuadPart / ticksPerMs;
}

std::wstring Lower(std::wstring_view text) {
    std::wstring result(text);
    CharLowerBuffW(result.data(), static_cast<DWORD>(result.size()));
    return result;
}

std::wstring_view Trim(std::wstring_view text) {
    while (!text.empty() && iswspace(text.front())) {
        text.remove_prefix(1);
    }
    while (!text.empty() && iswspace(text.back())) {
        text.remove_suffix(1);
    }
    return text;
}

HINSTANCE ModInstance() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&ModInstance), &module);
    return module;
}

// Reads #RRGGBB or #AARRGGBB. The # is optional.
std::optional<uint32_t> ParseColor(std::wstring_view text,
                                   uint8_t defaultAlpha = 0xFF) {
    text = Trim(text);
    if (text.starts_with(L'#')) {
        text.remove_prefix(1);
    }
    if (text.size() != 6 && text.size() != 8) {
        return std::nullopt;
    }
    uint32_t value = 0;
    for (wchar_t c : text) {
        uint32_t digit;
        if (c >= L'0' && c <= L'9') {
            digit = c - L'0';
        } else if (c >= L'a' && c <= L'f') {
            digit = c - L'a' + 10;
        } else if (c >= L'A' && c <= L'F') {
            digit = c - L'A' + 10;
        } else {
            return std::nullopt;
        }
        value = value << 4 | digit;
    }
    return text.size() == 6 ? value | uint32_t{defaultAlpha} << 24 : value;
}

////////////////////////////////////////////////////////////////////////////////
// Keys and shortcuts
////////////////////////////////////////////////////////////////////////////////

enum Modifier : uint8_t { kCtrl = 1, kWin = 2, kAlt = 4, kShift = 8 };

// With one of these, a key is a shortcut and not typing.
constexpr uint8_t kCommandMods = kCtrl | kWin | kAlt;

// Mouse input gets codes above the range of Windows key codes, so that a click
// can be part of a shortcut the same way a key can.
enum MouseCode : uint16_t {
    kLeftClick = 0x100,
    kRightClick,
    kMiddleClick,
    kBackClick,
    kForwardClick,
    kDoubleClick,
    kTripleClick,
    kLeftDrag,
    kRightDrag,
    kMiddleDrag,
    kScrollUp,
    kScrollDown,
    kScrollLeft,
    kScrollRight,
};

struct Combo {
    uint8_t mods = 0;
    uint16_t code = 0;  // A key code, a MouseCode, or 0 for modifiers alone.
    bool operator==(const Combo&) const = default;
};

bool IsMouse(uint16_t code) {
    return code >= kLeftClick && code <= kScrollRight;
}

bool IsFunctionKey(uint16_t vk) {
    return vk >= VK_F1 && vk <= VK_F24;
}

uint8_t ModifierOf(uint16_t vk) {
    switch (vk) {
        case VK_LCONTROL:
        case VK_RCONTROL:
            return kCtrl;
        case VK_LWIN:
        case VK_RWIN:
            return kWin;
        case VK_LMENU:
        case VK_RMENU:
            return kAlt;
        case VK_LSHIFT:
        case VK_RSHIFT:
            return kShift;
    }
    return 0;
}

struct NamedCode {
    const wchar_t* name;
    uint16_t code;
};

// How keys are labeled on screen.
constexpr NamedCode kKeyNames[] = {
    {L"Esc", VK_ESCAPE},
    {L"Tab", VK_TAB},
    {L"Enter", VK_RETURN},
    {L"Backspace", VK_BACK},
    {L"Space", VK_SPACE},
    {L"Caps Lock", VK_CAPITAL},
    {L"Ctrl", VK_LCONTROL},
    {L"Ctrl", VK_RCONTROL},
    {L"Win", VK_LWIN},
    {L"Win", VK_RWIN},
    {L"Alt", VK_LMENU},
    {L"Alt", VK_RMENU},
    {L"Shift", VK_LSHIFT},
    {L"Shift", VK_RSHIFT},
    {L"Menu", VK_APPS},
    {L"PrtSc", VK_SNAPSHOT},
    {L"Scroll Lock", VK_SCROLL},
    {L"Pause", VK_PAUSE},
    {L"Break", VK_CANCEL},
    {L"Num Lock", VK_NUMLOCK},
    {L"Ins", VK_INSERT},
    {L"Del", VK_DELETE},
    {L"Home", VK_HOME},
    {L"End", VK_END},
    {L"PgUp", VK_PRIOR},
    {L"PgDn", VK_NEXT},
    {L"\u2190", VK_LEFT},
    {L"\u2191", VK_UP},
    {L"\u2192", VK_RIGHT},
    {L"\u2193", VK_DOWN},
    {L"Num *", VK_MULTIPLY},
    {L"Num +", VK_ADD},
    {L"Num -", VK_SUBTRACT},
    {L"Num .", VK_DECIMAL},
    {L"Num /", VK_DIVIDE},
    {L"Mute", VK_VOLUME_MUTE},
    {L"Volume down", VK_VOLUME_DOWN},
    {L"Volume up", VK_VOLUME_UP},
    {L"Next track", VK_MEDIA_NEXT_TRACK},
    {L"Previous track", VK_MEDIA_PREV_TRACK},
    {L"Stop", VK_MEDIA_STOP},
    {L"Play/Pause", VK_MEDIA_PLAY_PAUSE},
    {L"Browser back", VK_BROWSER_BACK},
    {L"Browser forward", VK_BROWSER_FORWARD},
    {L"Left click", kLeftClick},
    {L"Right click", kRightClick},
    {L"Middle click", kMiddleClick},
    {L"Back button", kBackClick},
    {L"Forward button", kForwardClick},
    {L"Double-click", kDoubleClick},
    {L"Triple-click", kTripleClick},
    {L"Drag", kLeftDrag},
    {L"Right drag", kRightDrag},
    {L"Middle drag", kMiddleDrag},
    {L"Scroll up", kScrollUp},
    {L"Scroll down", kScrollDown},
    {L"Scroll left", kScrollLeft},
    {L"Scroll right", kScrollRight},
};

const wchar_t* FixedName(uint16_t code) {
    for (const NamedCode& key : kKeyNames) {
        if (key.code == code) {
            return key.name;
        }
    }
    return nullptr;
}

// Other spellings that are accepted in the settings and the tables below.
constexpr NamedCode kSpellings[] = {
    {L"escape", VK_ESCAPE},        {L"return", VK_RETURN},
    {L"delete", VK_DELETE},        {L"insert", VK_INSERT},
    {L"pageup", VK_PRIOR},         {L"page up", VK_PRIOR},
    {L"pagedown", VK_NEXT},        {L"page down", VK_NEXT},
    {L"left", VK_LEFT},            {L"up", VK_UP},
    {L"right", VK_RIGHT},          {L"down", VK_DOWN},
    {L"printscreen", VK_SNAPSHOT}, {L"print screen", VK_SNAPSHOT},
    {L"plus", VK_OEM_PLUS},        {L"=", VK_OEM_PLUS},
    {L"minus", VK_OEM_MINUS},      {L"-", VK_OEM_MINUS},
    {L"comma", VK_OEM_COMMA},      {L",", VK_OEM_COMMA},
    {L"period", VK_OEM_PERIOD},    {L".", VK_OEM_PERIOD},
    {L"num plus", VK_ADD},         {L"num minus", VK_SUBTRACT},
    {L"click", kLeftClick},        {L"double click", kDoubleClick},
    {L"triple click", kTripleClick},
};

// The layout matters for signs such as ; and [, which sit on different keys
// around the world.
std::optional<uint16_t> ParseKey(std::wstring_view text, HKL layout) {
    static const auto names = [] {
        std::unordered_map<std::wstring, uint16_t> map;
        for (const NamedCode& key : kKeyNames) {
            if (!ModifierOf(key.code)) {
                map.try_emplace(Lower(key.name), key.code);
            }
        }
        for (const NamedCode& spelling : kSpellings) {
            map.try_emplace(spelling.name, spelling.code);
        }
        for (int i = 0; i < 24; i++) {
            map.try_emplace(L"f" + std::to_wstring(i + 1),
                            static_cast<uint16_t>(VK_F1 + i));
        }
        for (int i = 0; i < 10; i++) {
            map.try_emplace(L"num " + std::to_wstring(i),
                            static_cast<uint16_t>(VK_NUMPAD0 + i));
        }
        return map;
    }();

    const std::wstring name = Lower(Trim(text));
    if (name.size() == 1 && ((name[0] >= L'a' && name[0] <= L'z') ||
                             (name[0] >= L'0' && name[0] <= L'9'))) {
        return static_cast<uint16_t>(towupper(name[0]));
    }
    if (const auto it = names.find(name); it != names.end()) {
        return it->second;
    }
    if (name.size() == 1) {
        const SHORT found = VkKeyScanExW(name[0], layout);
        if (found != -1 && HIBYTE(found) == 0) {
            return static_cast<uint16_t>(LOBYTE(found));
        }
    }
    return std::nullopt;
}

// Reads text such as "Ctrl+Alt+K", "Win+Left" or "Ctrl+Click".
std::optional<Combo> ParseCombo(std::wstring_view text, HKL layout) {
    Combo combo;
    text = Trim(text);
    if (text.ends_with(L'+')) {  // "Ctrl++" is Ctrl and the plus key.
        combo.code = VK_OEM_PLUS;
        text = Trim(text.substr(0, text.size() - 1));
        if (text.ends_with(L'+')) {
            text.remove_suffix(1);
        }
        if (Trim(text).empty()) {
            return combo;
        }
    }
    for (size_t start = 0; start <= text.size();) {
        const size_t end = std::min(text.find(L'+', start), text.size());
        const std::wstring part = Lower(Trim(text.substr(start, end - start)));
        start = end + 1;
        if (part == L"ctrl" || part == L"control") {
            combo.mods |= kCtrl;
        } else if (part == L"win" || part == L"windows") {
            combo.mods |= kWin;
        } else if (part == L"alt") {
            combo.mods |= kAlt;
        } else if (part == L"shift") {
            combo.mods |= kShift;
        } else {
            const std::optional<uint16_t> key = ParseKey(part, layout);
            if (!key || combo.code) {
                return std::nullopt;
            }
            combo.code = *key;
        }
    }
    return combo;
}

////////////////////////////////////////////////////////////////////////////////
// What shortcuts do
////////////////////////////////////////////////////////////////////////////////

// Shortcuts mean different things in different apps, and a wrong name would
// teach the wrong thing. So every app gets only what its maker documents, for
// its default shortcuts on Windows. Keys that change their meaning from one part
// of an app to another are left out.
//
// "Keys = Name" with | in between. " or " separates keys that do the same, and
// ", " the steps of a shortcut such as Ctrl+K, Ctrl+C. An empty name hides a
// name from one of the tables shared by many apps.

constexpr wchar_t kClipboard[] = LR"(
Ctrl+C = Copy | Ctrl+X = Cut | Ctrl+V = Paste | Ctrl+Z = Undo | Ctrl+A = Select all
)";

constexpr wchar_t kFiles[] = LR"(
Ctrl+S = Save | Ctrl+O = Open | Ctrl+N = New | Ctrl+W = Close
)";

constexpr wchar_t kEveryday[] = LR"(
Ctrl+Y or Ctrl+Shift+Z = Redo | Ctrl+Shift+S = Save as | Ctrl+P = Print | Ctrl+F = Find
Ctrl+Tab = Next tab | Ctrl+Shift+Tab = Previous tab
Ctrl+Plus or Ctrl+Shift+Plus or Ctrl+Num Plus or Ctrl+Scroll up = Zoom in
Ctrl+- or Ctrl+Num Minus or Ctrl+Scroll down = Zoom out
)";

constexpr wchar_t kText[] = LR"(
Ctrl+Left = Previous word | Ctrl+Right = Next word
Ctrl+Shift+Left = Select previous word | Ctrl+Shift+Right = Select next word
Ctrl+Backspace = Delete previous word | Ctrl+Del = Delete next word
Ctrl+Home = Go to start | Ctrl+End = Go to end
Shift+Home = Select to line start | Shift+End = Select to line end
Ctrl+Shift+Home = Select to start | Ctrl+Shift+End = Select to end
Ctrl+Ins = Copy | Shift+Ins = Paste
)";

constexpr wchar_t kOffice[] = LR"(
Ctrl+B = Bold | Ctrl+I = Italic | Ctrl+U = Underline | Ctrl+K = Insert link
)";

constexpr wchar_t kWindows[] = LR"(
Win or Ctrl+Esc = Start menu | Win+A = Quick settings | Win+B = Notification area
Win+D = Show desktop | Win+E = File Explorer | Win+G = Game Bar | Win+H = Voice typing
Win+I = Settings | Win+K = Cast | Win+L = Lock | Win+M = Minimize all | Win+N = Notifications
Win+P = Choose a display mode | Win+Q or Win+S = Search | Win+R = Run | Win+T = Taskbar apps
Win+U = Accessibility settings | Win+V = Clipboard history | Win+W = Widgets
Win+X = Quick link menu | Win+Z = Snap layouts | Win+. or Win+; = Emoji panel
Win+, = Peek at desktop | Win+Space = Switch input language | Win+Tab = Task view
Win+Left = Snap left | Win+Right = Snap right | Win+Up = Maximize | Win+Down = Restore or minimize
Win+Home = Minimize other windows | Win+Plus = Magnifier | Win+Esc = Close Magnifier
Win+1 or Win+2 or Win+3 or Win+4 or Win+5 or Win+6 or Win+7 or Win+8 or Win+9 = Open taskbar app
Win+Shift+S = Screenshot | Win+Shift+R = Record screen | Win+Shift+M = Restore windows
Win+Shift+Left or Win+Shift+Right = Move to other monitor | Win+Shift+Up = Stretch to full height
Win+Alt+Up = Snap to top half | Win+Alt+Down = Snap to bottom half
Win+Alt+K = Mute or unmute microphone | Win+Ctrl+V = Sound output | Win+Ctrl+Q = Quick Assist
Win+Ctrl+Enter = Narrator | Win+PrtSc = Save screenshot | PrtSc = Screenshot
Alt+PrtSc = Screenshot of window | Win+Ctrl+D = New desktop | Win+Ctrl+Left = Previous desktop
Win+Ctrl+Right = Next desktop | Win+Ctrl+F4 = Close desktop | Alt+Tab or Alt+Shift+Tab = Switch window
Alt+Esc = Next window | Alt+F4 = Close window | Alt+Space = Window menu
Ctrl+Shift+Esc = Task Manager | Shift+F10 or Menu = Context menu
)";

constexpr wchar_t kPhotoshop[] = LR"(
V = Move | M = Marquee | L = Lasso | W = Quick selection | C = Crop | K = Frame | I = Eyedropper
J = Healing brush | B = Brush | S = Clone stamp | Y = History brush | E = Eraser | G = Gradient
O = Dodge | P = Pen | T = Type | A = Path selection | U = Shapes | H = Hand | R = Rotate view
Z = Zoom | Space = Hand | D = Default colors | X = Swap colors | Q = Quick mask
F = Change screen mode | [ = Smaller brush | ] = Larger brush
Shift+[ = Softer brush | Shift+] = Harder brush
Ctrl+J = Layer via copy | Ctrl+Shift+J = Layer via cut | Ctrl+Shift+N = New layer
Ctrl+G = Group layers | Ctrl+Shift+G = Ungroup layers | Ctrl+Alt+G = Clipping mask
Ctrl+E = Merge layers | Ctrl+Shift+E = Merge visible layers
Ctrl+Alt+Shift+E = Merge visible to new layer
Ctrl+T = Free transform | Ctrl+Shift+T = Transform again | Ctrl+Alt+Shift+C = Content-aware scale
Ctrl+D = Deselect | Ctrl+Shift+D = Reselect | Ctrl+Shift+I or Shift+F7 = Inverse selection
Ctrl+Alt+A = Select all layers | Ctrl+Alt+R = Select and mask
Ctrl+L = Levels | Ctrl+M = Curves | Ctrl+U = Hue/Saturation | Ctrl+B = Color balance
Ctrl+I = Invert | Ctrl+Shift+U = Desaturate | Ctrl+Alt+Shift+B = Black & white
Ctrl+Shift+L = Auto tone | Ctrl+Alt+Shift+L = Auto contrast | Ctrl+Shift+B = Auto color
Ctrl+Shift+A = Camera Raw filter | Ctrl+Shift+X = Liquify | Ctrl+Shift+R = Lens correction
Ctrl+Alt+V = Vanishing point | Ctrl+Alt+F = Last filter | Ctrl+Shift+F = Fade
Ctrl+Alt+I = Image size | Ctrl+Alt+C = Canvas size | Shift+F5 = Fill | Shift+F6 = Feather
Alt+Backspace = Fill with foreground color | Ctrl+Backspace = Fill with background color
Ctrl+Shift+Z = Redo | Ctrl+Alt+Z = Toggle last state | F12 = Revert | Ctrl+Shift+S = Save as
Ctrl+Alt+S = Save a copy | Ctrl+Alt+W = Close all | Ctrl+P = Print | Ctrl+K = Preferences
Ctrl+F = Search | Ctrl+Shift+V = Paste in place | Ctrl+Alt+Shift+V = Paste into
Ctrl+Shift+C = Copy merged | Ctrl+Y = Proof colors | Ctrl+Shift+Y = Gamut warning
Ctrl+H = Extras | Ctrl+R = Rulers | Ctrl+; = Guides | Ctrl+' = Grid | Ctrl+Shift+; = Snap
Ctrl+Plus = Zoom in | Ctrl+- = Zoom out | Ctrl+0 = Fit on screen | Ctrl+1 = 100%
Ctrl+] = Bring forward | Ctrl+[ = Send backward
Ctrl+Shift+] = Bring to front | Ctrl+Shift+[ = Send to back
Ctrl+/ = Lock layers | Ctrl+, = Hide layers | Ctrl+Alt+Shift+W = Export as
Ctrl+Alt+Shift+S = Save for web | Ctrl+Shift+' = Quick export
Ctrl+Alt+Shift+K = Keyboard shortcuts | F5 = Brush panel | F6 = Color panel
F7 = Layers panel | F8 = Info panel | F9 = Actions panel
)";

constexpr wchar_t kIllustrator[] = LR"(
V = Selection | A = Direct selection | Y = Magic wand | Q = Lasso | P = Pen | Shift+` = Curvature
= = Add anchor point | - = Delete anchor point | Shift+C = Anchor point | T = Type
Shift+T = Touch type | \ = Line segment | M = Rectangle | L = Ellipse | B = Paintbrush
Shift+B = Blob brush | N = Pencil | Shift+N = Shaper | R = Rotate | O = Reflect | S = Scale
Shift+W = Width | Shift+R = Warp | E = Free transform | Shift+M = Shape builder
K = Live paint bucket | Shift+L = Live paint selection | Shift+P = Perspective grid
Shift+V = Perspective selection | U = Mesh | G = Gradient | I = Eyedropper | W = Blend
Shift+S = Symbol sprayer | J = Column graph | Shift+O = Artboard | Shift+K = Slice
Shift+E = Eraser | C = Scissors | H = Hand | Shift+H = Rotate view | Z = Zoom
X = Toggle fill and stroke | Shift+X = Swap fill and stroke | D = Default fill and stroke
, = Color | . = Gradient | / = None | F = Change screen mode | Shift+F = Presentation mode
Shift+D = Drawing mode | [ = Smaller brush | ] = Larger brush | Tab = Show or hide panels
Ctrl+F = Paste in front | Ctrl+B = Paste in back | Ctrl+Shift+V = Paste in place
Ctrl+Alt+Shift+V = Paste on all artboards | Ctrl+Alt+V = Paste without formatting
Ctrl+G = Group | Ctrl+Shift+G = Ungroup | Ctrl+7 = Make clipping mask
Ctrl+Alt+7 = Release clipping mask | Ctrl+8 = Make compound path
Ctrl+Alt+Shift+8 = Release compound path | Ctrl+J = Join | Ctrl+Alt+J = Average
Ctrl+D = Transform again | Ctrl+Shift+M = Move | Ctrl+2 = Lock | Ctrl+Alt+2 = Unlock all
Ctrl+3 = Hide | Ctrl+Alt+3 = Show all | Ctrl+] = Bring forward | Ctrl+[ = Send backward
Ctrl+Shift+] = Bring to front | Ctrl+Shift+[ = Send to back | Ctrl+Shift+O = Create outlines
Ctrl+Shift+P = Place | Ctrl+Y = Outline view | Ctrl+U = Smart guides | Ctrl+; = Guides
Ctrl+5 = Make guides | Ctrl+' = Grid | Ctrl+R = Rulers | Ctrl+H = Edges | Ctrl+Shift+H = Artboards
Ctrl+Shift+B = Bounding box | Ctrl+Shift+D = Transparency grid
Ctrl+Plus = Zoom in | Ctrl+- = Zoom out | Ctrl+0 = Fit artboard in window
Ctrl+Alt+0 = Fit all in window | Ctrl+1 = Actual size
Ctrl+T = Character panel | Ctrl+Alt+T = Paragraph panel | Ctrl+Shift+F9 = Pathfinder panel
Shift+F7 = Align panel | F5 = Brushes panel | F6 = Color panel | F7 = Layers panel
Ctrl+F9 = Gradient panel | Ctrl+F10 = Stroke panel | Ctrl+Shift+F10 = Transparency panel
Shift+F6 = Appearance panel | Shift+F5 = Graphic styles panel | Shift+F8 = Transform panel
Ctrl+K = Preferences | Ctrl+Shift+S = Save as | Ctrl+Alt+S = Save a copy
Ctrl+Alt+Shift+S = Save for web | Ctrl+Alt+E = Export for screens | Ctrl+P = Print
Ctrl+Shift+Z = Redo | Ctrl+Shift+A = Deselect | Ctrl+I = Check spelling
Ctrl+Alt+P = Document setup | Ctrl+Alt+B = Make blend | Ctrl+Shift+E = Apply last effect
)";

constexpr wchar_t kInDesign[] = LR"(
V = Selection | A = Direct selection | Shift+P = Page | U = Gap | T = Type
Shift+T = Type on a path | P = Pen | N = Pencil | \ = Line | F = Rectangle frame | M = Rectangle
L = Ellipse | C = Scissors | E = Free transform | R = Rotate | S = Scale | O = Shear
G = Gradient swatch | Shift+G = Gradient feather | I = Eyedropper | Shift+I = Color theme
K = Measure | H = Hand | Z = Zoom | = = Add anchor point | - = Delete anchor point
Shift+C = Convert direction point | X = Toggle fill and stroke | Shift+X = Swap fill and stroke
D = Default fill and stroke | W = Preview | Shift+W = Presentation mode
Tab = Show or hide panels | Ctrl+D = Place | Ctrl+E = Export | Ctrl+J = Go to page
Ctrl+B = Text frame options | Ctrl+Y = Story editor | Ctrl+L = Lock | Ctrl+Alt+L = Unlock all
Ctrl+3 = Hide | Ctrl+Alt+3 = Show all | Ctrl+G = Group | Ctrl+Shift+G = Ungroup
Ctrl+Alt+Shift+E = Fit content proportionally | Ctrl+Alt+Shift+C = Fill frame proportionally
Ctrl+Alt+C = Fit frame to content | Ctrl+Alt+E = Fit content to frame
Ctrl+Shift+E = Center content | Ctrl+Alt+Shift+V = Paste in place
Ctrl+Shift+V = Paste without formatting | Ctrl+Alt+V = Paste into
Ctrl+Alt+U = Step and repeat | Ctrl+Alt+Shift+D = Duplicate | Ctrl+Alt+4 = Transform again
Ctrl+F = Find/Change | Ctrl+T = Character panel | Ctrl+Alt+T or Ctrl+M = Paragraph panel
Ctrl+Shift+T = Tabs panel | Ctrl+Alt+Shift+T = Insert table | Ctrl+Shift+O = Create outlines
Ctrl+Shift+P = Add page | Ctrl+Alt+P = Document setup | Ctrl+Alt+Shift+P = Package
Ctrl+P = Print | Ctrl+Shift+D = Links panel | Ctrl+Alt+W = Text wrap panel
Ctrl+Alt+M = Drop shadow | Ctrl+K = Preferences | Ctrl+I = Check spelling
Ctrl+Alt+I = Hidden characters | Ctrl+H = Frame edges | Ctrl+R = Rulers | Ctrl+; = Guides
Ctrl+U = Smart guides | Ctrl+' = Document grid | Ctrl+Alt+' = Baseline grid
Ctrl+Plus = Zoom in | Ctrl+- = Zoom out | Ctrl+0 = Fit page in window
Ctrl+Alt+0 = Fit spread in window | Ctrl+1 = Actual size | Ctrl+2 = 200% | Ctrl+4 = 400%
Ctrl+5 = 50% | Ctrl+] = Bring forward | Ctrl+[ = Send backward
Ctrl+Shift+] = Bring to front | Ctrl+Shift+[ = Send to back
Ctrl+Shift+Z = Redo | Ctrl+Shift+S = Save as | Ctrl+Alt+S = Save a copy
Ctrl+Shift+A = Deselect all | Ctrl+Shift+L = Align left | Ctrl+Shift+C = Align center
Ctrl+Shift+R = Align right | Ctrl+Shift+B = Bold | Ctrl+Shift+I = Italic
Ctrl+Shift+U = Underline | F5 = Swatches panel | F6 = Color panel | F7 = Layers panel
F8 = Info panel | F10 = Stroke panel | F11 = Paragraph styles | Shift+F11 = Character styles
F12 = Pages panel | Shift+F7 = Align panel | Shift+F9 = Table panel
Shift+PgUp = Previous page | Shift+PgDn = Next page | Ctrl+Tab = Next document
)";

constexpr wchar_t kPremiere[] = LR"(
V = Selection | A = Track select forward | Shift+A = Track select backward | B = Ripple edit
N = Rolling edit | R = Rate stretch | C = Razor | Y = Slip | U = Slide | P = Pen | H = Hand
Z = Zoom | T = Type | J = Play backward | K = Stop | L = Play forward | Space = Play or stop
Shift+Space = Play around | Ctrl+Shift+Space = Play in to out | I = Mark in | O = Mark out
X = Mark clip | / = Mark selection | Shift+I = Go to in | Shift+O = Go to out
Ctrl+Shift+I = Clear in | Ctrl+Shift+O = Clear out | Ctrl+Shift+X = Clear in and out
M = Add marker | Shift+M = Next marker | Ctrl+Shift+M = Previous marker
Q = Ripple trim previous edit | W = Ripple trim next edit | E = Extend edit to playhead
D = Select clip at playhead | F = Match frame | Shift+R = Reverse match frame | G = Audio gain
S = Snap | , = Insert | . = Overwrite | ; = Lift | ' = Extract | = = Zoom in | - = Zoom out
\ = Zoom to sequence | ` = Maximize panel | Ctrl+` = Full-screen video | Enter = Render in to out
Ctrl+K = Add edit | Ctrl+Shift+K = Add edit to all tracks | Ctrl+D = Apply video transition
Ctrl+Shift+D = Apply audio transition | Shift+D = Apply default transitions
Ctrl+R = Speed/Duration | Ctrl+M = Export media | Ctrl+I = Import | Ctrl+N = New sequence
Ctrl+Alt+N = New project | Ctrl+O = Open project | Ctrl+Shift+W = Close project
Ctrl+L = Link or unlink | Ctrl+G = Group | Ctrl+Shift+G = Ungroup | Ctrl+U = Make subclip
Shift+E = Enable or disable clip | Shift+Del or Alt+Backspace = Ripple delete
Ctrl+Alt+V = Paste attributes | Ctrl+Shift+V = Paste insert | Ctrl+T = New text layer
Ctrl+F = Find | Ctrl+E = Edit original | Ctrl+Shift+/ = Duplicate | Ctrl+Shift+A = Deselect all
Ctrl+Shift+Z = Redo | Ctrl+Shift+S = Save as | Ctrl+Alt+S = Save a copy
Ctrl+Shift+E = Export frame | Ctrl+Alt+K = Keyboard shortcuts | Shift+T = Trim edit
Shift+1 = Project panel | Shift+2 = Source monitor | Shift+3 = Timeline panel
Shift+4 = Program monitor | Shift+5 = Effect controls | Shift+6 = Audio track mixer
Shift+7 = Effects panel | Shift+8 = Media browser | Shift+9 = Audio clip mixer
[ = Lower clip volume | ] = Raise clip volume | Left = Previous frame | Right = Next frame
Shift+Left = Back five frames | Shift+Right = Forward five frames
Up = Previous edit | Down = Next edit | Alt+Left = Nudge clip left | Alt+Right = Nudge clip right
Ctrl+Alt+A = New caption track | Ctrl+Alt+C = Add caption
)";

constexpr wchar_t kAfterEffects[] = LR"(
V = Selection tool | H = Hand tool | Z = Zoom tool | W = Rotation tool | C = Camera tools
Y = Pan behind tool | Q = Shape tools | G = Pen tool | Ctrl+T = Type tool
Ctrl+B = Brush, clone and eraser tools | Ctrl+P = Puppet tools | Alt+W = Roto Brush tool
A = Anchor point | P = Position | S = Scale | R = Rotation | T = Opacity | U = Keyframed properties
E = Effects | M = Mask path | F = Mask feather | L = Audio levels
U, U = Modified properties | E, E = Expressions | M, M = All mask properties | T, T = Mask opacity
L, L = Audio waveform | R, R = Time remap | A, A = Material options
B = Start work area here | N = End work area here | I = Go to layer in point
O = Go to layer out point | J = Previous keyframe | K = Next keyframe
D = Scroll to current time | X = Scroll layer to top | [ = Move layer in point here
] = Move layer out point here | Alt+[ = Trim layer in point | Alt+] = Trim layer out point
. = Zoom in | , = Zoom out | / = Zoom to 100% | Shift+/ = Zoom to fit | = = Zoom in time
- = Zoom out time | ; = Zoom to frames | ' = Safe zones | ` = Maximize panel | Space = Preview
Ctrl+D = Duplicate | Ctrl+Shift+D = Split layer | Ctrl+Shift+C = Precompose
Ctrl+N = New composition | Ctrl+K = Composition settings | Ctrl+Y = New solid
Ctrl+Alt+Y = New adjustment layer | Ctrl+Alt+Shift+Y = New null | Ctrl+Alt+Shift+C = New camera
Ctrl+Alt+Shift+L = New light | Ctrl+Alt+Shift+T = New text layer | Ctrl+Shift+Y = Layer settings
Ctrl+Alt+N = New project | Ctrl+O = Open project | Ctrl+I = Import
Ctrl+Alt+I = Import multiple files | Ctrl+F = Find | Ctrl+/ = Add to composition
Ctrl+Shift+/ = Add to render queue | Ctrl+Alt+/ = Replace layer source | Ctrl+E = Edit original
Ctrl+H = Replace footage | F9 = Easy ease | Shift+F9 = Easy ease in | Ctrl+Shift+F9 = Easy ease out
Shift+F3 = Graph editor | Ctrl+Shift+K = Keyframe velocity | Ctrl+Alt+K = Keyframe interpolation
Ctrl+Alt+H = Toggle hold keyframe | Ctrl+Alt+T = Time remapping | Ctrl+Alt+R = Reverse layer
Ctrl+Alt+F = Fit to composition | Ctrl+Shift+N = New mask | Ctrl+L = Lock layers
Ctrl+Shift+L = Unlock all layers | Ctrl+Shift+E = Remove effects
Ctrl+Shift+X = Trim composition to work area | F2 or Ctrl+Shift+A = Deselect all
F3 = Effect controls | F4 = Switches and modes | Ctrl+R = Rulers | Ctrl+' = Grid | Ctrl+; = Guides
Ctrl+Shift+H = Layer controls | Ctrl+Shift+Z = Redo | Ctrl+Shift+S = Save as
Ctrl+0 = Project panel | Ctrl+Alt+0 = Render queue | Ctrl+5 = Effects & presets panel
Ctrl+6 = Character panel | PgUp = Previous frame | PgDn = Next frame
Shift+PgUp = Back 10 frames | Shift+PgDn = Forward 10 frames
)";

constexpr wchar_t kLightroom[] = LR"(
G = Grid view | E = Loupe view | C = Compare view | N = Survey view | D = Develop | R = Crop
W = White balance | Q = Spot removal | K = Adjustment brush | M = Graduated filter
Shift+M = Radial filter | Shift+W = Masking | Y = Before and after | Shift+R = Reference view
P = Flag as pick | X = Flag as reject | U = Remove flag | 1 = One star | 2 = Two stars
3 = Three stars | 4 = Four stars | 5 = Five stars | 0 = Remove rating | 6 = Red label
7 = Yellow label | 8 = Green label | 9 = Blue label | B = Add to Quick Collection
L = Lights out | F = Change screen mode | I = Info overlay | T = Toolbar | Z = Zoom
V = Black and white | Tab = Show or hide side panels | Shift+Tab = Show or hide all panels
F5 = Module picker | F6 = Filmstrip | F7 = Left panels | F8 = Right panels
Ctrl+Alt+1 = Library | Ctrl+Alt+2 = Develop | Ctrl+Alt+3 = Map | Ctrl+Alt+4 = Book
Ctrl+Alt+5 = Slideshow | Ctrl+Alt+6 = Print module | Ctrl+Alt+7 = Web | Ctrl+Shift+I = Import
Ctrl+Shift+E = Export | Ctrl+Alt+Shift+E = Export with previous settings
Ctrl+E = Edit in Photoshop | Ctrl+' = Create virtual copy
Ctrl+Shift+C = Copy settings | Ctrl+Shift+V = Paste settings | Ctrl+Alt+V = Paste previous settings
Ctrl+Shift+S = Sync settings | Ctrl+Shift+R = Reset settings | Ctrl+U = Auto tone
Ctrl+Shift+U = Auto white balance | Ctrl+M = Panorama merge | Ctrl+H = HDR merge
Ctrl+G = Group into stack | Ctrl+Shift+G = Unstack | Ctrl+] = Rotate right | Ctrl+[ = Rotate left
Ctrl+D = Deselect all | Ctrl+F = Find | Ctrl+L = Filters on or off | Ctrl+K = Add keywords
Ctrl+J = View options | Ctrl+B = Show Quick Collection | Ctrl+Enter = Slide show
Ctrl+Y or Ctrl+Shift+Z = Redo | Ctrl+, = Preferences | Ctrl+Alt+, = Catalog settings
Ctrl+P = Print | Ctrl+O = Open catalog | Ctrl+S = Save metadata to file
Ctrl+Backspace = Delete rejected photos | F2 = Rename photo | F11 = Second window
)";

constexpr wchar_t kClipStudio[] = LR"(
/ = Zoom | H = Hand | R = Rotate | O = Object | D = Select layer | L = Light table and timeline
K = Move layer | M = Selection | W = Auto select | I = Eyedropper | P = Pen and pencil
B = Brush, airbrush and decoration | E = Eraser | J = Blend and liquify | G = Fill and gradient
U = Figure, frame border and ruler | T = Text and balloon | Y = Correct line
Ctrl+Shift+S or Ctrl+Alt+S or Alt+Shift+S = Save as | Ctrl+P = Print | Ctrl+K = Preferences
Ctrl+Alt+Shift+K = Shortcut settings | Ctrl+Alt+Shift+Y = Modifier key settings | Ctrl+Q = Quit
Ctrl+Y or Ctrl+Shift+Z = Redo | F2 = Cut | F3 = Copy | F4 = Paste
Ctrl+Shift+V = Paste to shown position | Del or Backspace = Erase
Shift+Del or Shift+Backspace = Delete outside selection | Alt+Del or Alt+Backspace = Fill
Ctrl+U = Hue/Saturation/Luminosity | Ctrl+I = Reverse gradient | Ctrl+T = Scale/Rotate
Ctrl+Shift+T = Free transform | Ctrl+Shift+N = New raster layer
Ctrl+G = Create folder and insert layer | Ctrl+Shift+G = Ungroup layer folder
Ctrl+Alt+G = Clip to layer below | Ctrl+E = Merge with layer below
Alt+Shift+E = Merge selected layers | Ctrl+Shift+E = Merge visible layers
Alt+] = Layer above | Alt+[ = Layer below | Ctrl+D = Deselect | Ctrl+Shift+D = Reselect
Ctrl+Shift+I or Shift+F7 = Invert selected area | - = Rotate left
Ctrl+Plus or Ctrl+Num Plus = Zoom in | Ctrl+- or Ctrl+Num Minus = Zoom out
Ctrl+Alt+0 = 100% | Ctrl+0 = Fit to screen | Ctrl+R = Ruler | Ctrl+1 = Snap to ruler
Ctrl+2 = Snap to special ruler | Ctrl+3 = Snap to grid | Ctrl+4 = Switch special ruler snapping
Ctrl+Tab = Next canvas | Ctrl+Shift+Tab = Previous canvas | Tab = Show or hide palettes
Shift+Tab = Show or hide title bar | F1 = Training and tutorials
Ctrl+Alt+Drag = Change brush size | Shift+Drag = Straight line
Shift+Scroll up or Shift+Scroll down = Rotate canvas
)";

constexpr wchar_t kAcrobat[] = LR"(
Ctrl+F = Find | F3 or Ctrl+G = Next result | Ctrl+Shift+N = Go to page
Ctrl+Shift+I = Insert files | Ctrl+Shift+T = Insert blank pages | Ctrl+Shift+D = Delete pages
Ctrl+PgUp = Previous page | Ctrl+PgDn = Next page | Ctrl+Tab = Next tab
Ctrl+Shift+Tab = Previous tab | Ctrl+Plus = Zoom in | Ctrl+- = Zoom out | Ctrl+4 = Reflow
Ctrl+Shift+Y = Read out loud | Ctrl+P = Print
)";

constexpr wchar_t kAudition[] = LR"(
Space = Play or stop | M = Add marker | = = Zoom in time | - = Zoom out time
Alt+= = Zoom in amplitude | Alt+- = Zoom out amplitude | Home = Go to start | End = Go to end
Shift+R = Repeat last command | Shift+T = Convert sample type | Shift+P = Capture noise print
)";

constexpr wchar_t kFigma[] = LR"(
V = Move | H = Hand | K = Scale | F or A = Frame | R = Rectangle | O = Ellipse | P = Pen
Shift+P = Pencil | T = Text | C = Comment | S = Sticky note | I = Eyedropper
Shift+A = Auto layout | Shift+D = Dev Mode | Ctrl+Alt+K = Create component | Ctrl+K = Actions
Ctrl+G = Group | Ctrl+Shift+G or Ctrl+Backspace = Ungroup | Ctrl+Alt+G = Frame selection
Ctrl+D = Duplicate | Ctrl+Shift+K = Place image | Ctrl+Alt+C = Copy properties
Ctrl+Alt+V = Paste properties | Ctrl+Shift+R = Paste to replace | Alt+Shift+F = Flatten
Alt+Shift+S = Subtract | Alt+Shift+I = Intersect | Alt+Shift+E = Exclude
Ctrl+\ = Show or hide UI | Shift+1 = Zoom to fit | Shift+2 = Zoom to selection
)";

constexpr wchar_t kBlender[] = LR"(
G = Move | R = Rotate | S = Scale | E = Extrude | X or Del = Delete | Tab = Edit mode
Ctrl+Tab = Mode menu | Shift+A = Add menu | Shift+D = Duplicate | A = Select all
Alt+A = Deselect all | Ctrl+I = Invert selection | B = Box select | C = Circle select | H = Hide
Shift+H = Hide unselected | Alt+H = Show hidden | Ctrl+J = Join objects | Ctrl+A = Apply menu
Ctrl+P = Set parent | Alt+G = Clear location | Ctrl+M = Mirror | Ctrl+R = Loop cut
Ctrl+B = Bevel or render region | I = Inset faces or insert keyframe | K = Knife or keyframe menu
M = Merge or move to collection | Shift+M = Link to collection | J = Connect vertices | Y = Split
V = Rip | Shift+E = Edge crease | Shift+N = Recalculate normals | Ctrl+E = Edge menu
Shift+W = Bend | Alt+Shift+S = To sphere | Ctrl+Alt+Shift+S = Shear
Ctrl+Alt+Shift+C = Set origin | Ctrl+Num Plus = Select more | Ctrl+Num Minus = Select less
Z = Shading menu | Shift+Z = Wireframe | Alt+Z = X-ray | Alt+Shift+Z = Overlays
Shift+S = Snap menu | Shift+Tab = Snapping | O = Proportional editing | . = Pivot point menu
, = Orientation menu | ` = View menu | Shift+` = Walk navigation | N = Sidebar | T = Toolbar
Q = Quick favorites | Space = Play animation | Shift+Space = Tool menu
Ctrl+Shift+Space = Play in reverse | Left = Previous frame | Right = Next frame
Shift+Left = First frame | Shift+Right = Last frame | Up = Next keyframe | Down = Previous keyframe
Num 0 = Camera view | Num 1 = Front view | Num 3 = Right view | Num 7 = Top view
Ctrl+Num 1 = Back view | Ctrl+Num 3 = Left view | Ctrl+Num 7 = Bottom view
Num 5 = Perspective or orthographic | Num 9 = Opposite view
Num 2 or Num 4 or Num 6 or Num 8 = Orbit view | Num . = Zoom to selection
/ or Num / = Local view | Num Plus = Zoom in | Num Minus = Zoom out
Ctrl+Alt+Num 0 = Camera to this view | Home = View all | Shift+C = Center cursor and view all
Shift+B = Zoom to region | Alt+B = Clip region | Ctrl+Space = Maximize area
Ctrl+Alt+Space = Full-screen area | Ctrl+Alt+Q = Quad view | F2 = Rename | Ctrl+F2 = Batch rename
F3 = Search | F4 = File menu | F9 = Adjust last operation | F11 = Show render
F12 = Render image | Ctrl+F12 = Render animation | Ctrl+F11 = Play rendered animation
Shift+R = Repeat last | Ctrl+C = Copy | Ctrl+Z = Undo | Ctrl+Shift+Z = Redo | Ctrl+S = Save
Ctrl+Shift+S = Save as | Ctrl+Alt+S = Save incremental | Ctrl+O = Open | Ctrl+N = New
Ctrl+Shift+O = Open recent | Ctrl+Q = Quit | Ctrl+, = Preferences
Ctrl+PgUp = Previous workspace | Ctrl+PgDn = Next workspace
)";

constexpr wchar_t kResolve[] = LR"(
A = Selection mode | T = Trim mode | B = Blade | W = Dynamic trim mode | N = Snapping
Ctrl+B = Razor | Ctrl+\ = Split clip | Alt+\ = Join clips | D = Enable or disable clip
F9 = Insert | F10 = Overwrite | F11 = Replace | F12 = Place on top | Shift+F11 = Fit to fill
Shift+F12 = Append at end | Y = Select clips forward | Ctrl+Y = Select clips backward
V = Select nearest edit point | U = Edit point type | Shift+V = Select nearest clip
, = Nudge left | . = Nudge right | E = Extend edit | Shift+[ = Trim start | Shift+] = Trim end
Backspace = Delete | Del = Ripple delete | M = Add marker | Shift+M = Edit marker
Alt+M = Delete marker | Ctrl+M = Add and edit marker | Shift+Up = Previous marker
Shift+Down = Next marker | I = Mark in | O = Mark out | Alt+I = Clear in | Alt+O = Clear out
Alt+X = Clear in and out | X = Mark clip | Shift+I = Go to in | Shift+O = Go to out
J = Play backward | K = Stop | L = Play forward | Space = Play or stop
Shift+J = Fast backward | Shift+L = Fast forward | Left = Previous frame | Right = Next frame
Up = Previous edit | Down = Next edit | Home = Go to start | End = Go to end | Ctrl+/ = Loop
/ = Play around | Alt+/ = Play in to out | Ctrl+T = Add transition | Ctrl+R = Retime controls
Ctrl+Alt+R = Reset retime | Alt+V = Paste attributes | Ctrl+[ = Add keyframe
Alt+] = Delete keyframe | [ = Previous keyframe | ] = Next keyframe | Alt+S = Add serial node
Alt+P = Add parallel node | Alt+L = Add layer node | Alt+D = All nodes on or off
Ctrl+Home = Reset all grades and nodes | Shift+D = Bypass grades | Shift+2 = Media page
Shift+3 = Cut page | Shift+4 = Edit page | Shift+6 = Color page | Shift+8 = Deliver page
Q = Source or timeline viewer | Shift+F = Full-screen viewer | Ctrl+F = Cinema viewer
Shift+Z = Zoom to fit | Ctrl+Plus = Zoom in | Ctrl+- = Zoom out | Ctrl+Shift+W = Video scopes
Ctrl+Alt+W = Split screen | Ctrl+S = Save project | Ctrl+Shift+S = Save project as
Ctrl+N = New timeline | Ctrl+Shift+N = New bin | Ctrl+E = Export project | Ctrl+, = Preferences
Shift+9 = Project settings | Ctrl+Q = Quit | Ctrl+Shift+Z = Redo | Ctrl+Shift+A = Deselect all
)";

constexpr wchar_t kCapCut[] = LR"(
Ctrl+B = Split | Ctrl+Shift+B = Split all | Q = Delete left | W = Delete right | A = Select mode
B = Split mode | Ctrl+G = Group | Ctrl+Shift+G = Ungroup | Alt+G = Create compound clip
Shift+Z = Fit timeline | Ctrl+Plus = Zoom in timeline | Ctrl+- = Zoom out timeline
Ctrl+Shift+S = Extract audio | Ctrl+R = Change speed | I = Mark in | O = Mark out
Space = Play or pause | Left = Previous frame | Right = Next frame
)";

constexpr wchar_t kGimp[] = LR"(
P = Paintbrush | N = Pencil | A = Airbrush | Shift+E = Eraser | C = Clone | H = Heal | S = Smudge
K = Ink | Y = MyPaint brush | G = Gradient | Shift+B = Bucket fill | Shift+D = Dodge/Burn
Shift+U = Blur/Sharpen | M = Move | Q = Align | Shift+C = Crop | Shift+R = Rotate
Shift+S = Scale | Shift+H = Shear | Shift+P = Perspective | Shift+T = Unified transform
Shift+L = Handle transform | Shift+W = 3D transform | Shift+F = Flip | Shift+G = Cage transform
W = Warp transform | R = Rectangle select | E = Ellipse select | F = Free select | U = Fuzzy select
Shift+O = Select by color | I = Scissors select | B = Paths | T = Text | O = Color picker
Shift+M = Measure | Z = Zoom | D = Default colors | X = Swap colors | [ = Smaller brush
] = Larger brush | \ = Reset brush size | / = Search commands | 1 = 100% | 2 = 200%
` = Previous zoom | - = Zoom out | Shift+J = Center image | Ctrl+Shift+J = Fit image in window
Ctrl+J = Shrink wrap | Ctrl+Y = Redo | Ctrl+Shift+Z = Strong undo | Ctrl+Shift+Y = Strong redo
Ctrl+Shift+C = Copy visible | Ctrl+Shift+V = Paste as new image | Ctrl+Alt+V = Paste in place
Del = Clear | Ctrl+, = Fill with foreground color | Ctrl+. = Fill with background color
Ctrl+; = Fill with pattern | Ctrl+Alt+O = Open as layers | Ctrl+Shift+W = Close all
Ctrl+Alt+F = Show in file manager | Ctrl+Q = Quit | Ctrl+Shift+S = Save as | Ctrl+E = Export
Ctrl+Shift+E = Export as | Ctrl+Shift+O = Offset | Ctrl+F = Repeat last filter
Ctrl+Shift+F = Reopen last filter | Ctrl+D = Duplicate image | Ctrl+M = Merge visible layers
Alt+Enter = Image properties | Ctrl+Shift+N = New layer | Ctrl+Shift+D = Duplicate layer
Ctrl+H = Anchor layer | Home = Select top layer | End = Select bottom layer
PgUp = Select previous layer | PgDn = Select next layer | Ctrl+Shift+A = Select none
Ctrl+I = Invert selection | Ctrl+Shift+L = Float selection | Ctrl+T = Show selection
Ctrl+Shift+T = Show guides | Ctrl+Shift+R = Rulers | F11 = Full screen | Ctrl+B = Toolbox
Ctrl+L = Layers | Ctrl+Shift+B = Brushes | Ctrl+Shift+P = Patterns | Ctrl+G = Gradients
)";

constexpr wchar_t kKrita[] = LR"(
E = Eraser mode | [ = Smaller brush | ] = Larger brush | D = Default colors | X = Swap colors
L = Lighter color | K = Darker color | O = More opacity | I = Less opacity | / = Previous preset
M = Mirror view | Tab = Canvas only | H = Color history | U = Common colors | \ = Tool options
Shift+W = Wrap-around mode | Shift+L = Instant preview | Shift+S = Snap options | F1 = Handbook
F2 = Rename layer | F3 = Layer properties | F4 = Save incremental backup | F5 = Brush editor
F6 = Brush presets | Ctrl+Enter = Search actions | Ctrl+Shift+Z = Redo | Ctrl+Shift+A = Deselect
Ctrl+Shift+D = Reselect | Ctrl+Shift+I = Invert selection | Shift+F6 = Feather selection
Ctrl+H = Show selection | Shift+Backspace = Fill with foreground color | Ctrl+L = Levels
Ctrl+I = Invert | Ctrl+M = Color adjustment curves | Ctrl+B = Color balance
Ctrl+U = HSV adjustment | Ctrl+Shift+U = Desaturate | Ctrl+F = Apply filter again
PgUp = Next layer | PgDn = Previous layer | Ins = New paint layer | Shift+Ins = New vector layer
Shift+Del = Remove layer | Ctrl+J = Duplicate layer | Ctrl+Shift+J = Cut selection to new layer
Ctrl+Alt+J = Copy selection to new layer | Ctrl+G = Group layers | Ctrl+Alt+G = Ungroup layers
Ctrl+Shift+G = Clipping group | Ctrl+E = Merge with layer below | Ctrl+Shift+E = Flatten image
Ctrl+PgUp = Move layer up | Ctrl+PgDn = Move layer down | Ctrl+Shift+S = Save as
Ctrl+Alt+S = Save incremental version | Ctrl+Shift+W = Close all | Ctrl+Q = Quit
Ctrl+Shift+C = Copy merged | Ctrl+Alt+V = Paste at cursor | Ctrl+Shift+V = Paste into active layer
Ctrl+Shift+N = Paste into new image | Ctrl+Shift+R = Paste as reference image
Ctrl+Shift+F = Full screen | Ctrl+Y = Soft proofing | Ctrl+Shift+Y = Gamut warnings
Ctrl+0 = 100% | Ctrl+Plus = Zoom in | Ctrl+- = Zoom out | Ctrl+] = Rotate canvas right
Ctrl+[ = Rotate canvas left | Ctrl+Shift+' = Grid | Ctrl+Shift+; = Snap to grid
Ctrl+Alt+I = Scale image | Ctrl+Alt+C = Resize canvas
)";

constexpr wchar_t kInkscape[] = LR"(
S or F1 = Selector | Space = Switch to selector | N or F2 = Node tool | X = Shape builder
R or F4 = Rectangle | E or F5 = Ellipse | Shift+8 or Shift+F9 = Star | Shift+F4 = 3D box
I or F9 = Spiral | B or Shift+F6 = Pen | P or F6 = Pencil | C or Ctrl+F6 = Calligraphy
T or F8 = Text | G or Ctrl+F1 = Gradient | D or F7 = Dropper | U or Shift+F7 = Paint bucket
W or Shift+F2 = Tweak | A or Shift+F3 = Spray | Shift+E = Eraser | O or Ctrl+F2 = Connector
M = Measure | Z or F3 = Zoom | Ctrl+Shift+F = Fill and stroke | Ctrl+Shift+W = Swatches
Ctrl+Shift+T = Text and font | Ctrl+Shift+M = Transform | Ctrl+Shift+L = Layers and objects
Ctrl+Shift+Y = Symbols | Ctrl+Shift+A = Align and distribute | Ctrl+Shift+O = Object properties
Ctrl+Shift+H = Undo history | Ctrl+Shift+X = XML editor | Ctrl+Shift+D = Document properties
Ctrl+Shift+P = Preferences | Ctrl+Shift+E = Export | Ctrl+F = Find and replace
Alt+Shift+B = Trace bitmap | F12 = Show or hide dialogs | = = Zoom in | - = Zoom out | 1 = 100%
2 = 50% | 3 = Zoom to selection | 4 = Zoom to drawing | 5 = Zoom to page
6 or Ctrl+E = Zoom to page width | ` = Previous zoom | Ctrl+Shift+R = Resize page to selection
Ctrl+I = Import | Ctrl+P = Print | Ctrl+Shift+S = Save as | Ctrl+Alt+Shift+S = Save a copy
Ctrl+Q = Quit | Ctrl+R = Rulers | Ctrl+B = Scroll bars | F11 = Full screen
Ctrl+Shift+N = New layer | Shift+PgUp = Move to layer above | Shift+PgDn = Move to layer below
Ctrl+Shift+PgUp = Raise layer | Ctrl+Shift+PgDn = Lower layer | Ctrl+Y or Ctrl+Shift+Z = Redo
Ctrl+Alt+V = Paste in place | Ctrl+Shift+V = Paste style | Ctrl+D = Duplicate
Ctrl+Alt+T = Transform again | Alt+D = Clone | Alt+Shift+D = Unlink clone | Alt+B = Bitmap copy
Ctrl+M = Set clip | Alt+M = Release clip | Ctrl+G or Ctrl+Shift+U = Group
Ctrl+U or Ctrl+Shift+G = Ungroup | Home = Raise to top | End = Lower to bottom | PgUp = Raise
PgDn = Lower | Ctrl+Shift+C = Object to path | Ctrl+Alt+C = Stroke to path | Ctrl+Plus = Union
Ctrl+- = Difference | Ctrl+Shift+8 = Intersection | Ctrl+/ = Division | Ctrl+Alt+/ = Cut path
Ctrl+K = Combine | Ctrl+Shift+K = Break apart | Ctrl+L = Simplify | Ctrl+J = Dynamic offset
Ctrl+Shift+9 = Inset | Ctrl+Shift+0 = Outset | Shift+X = Swap fill and stroke
H = Flip horizontally | V = Flip vertically | Ctrl+[ = Rotate left 90° | Ctrl+] = Rotate right 90°
Ctrl+Alt+A = Select all in all layers | Tab = Select next object | . = Scale up | , = Scale down
)";

constexpr wchar_t kObs[] = LR"(
Ctrl+E = Edit transform | Ctrl+R = Reset transform | Ctrl+F = Fit to screen
Ctrl+S = Stretch to screen | Ctrl+D = Center to screen | Ctrl+Up = Move source up
Ctrl+Down = Move source down | Ctrl+Home = Move source to top | Ctrl+End = Move source to bottom
Del = Remove source | Ctrl+C = Copy source | Ctrl+V = Paste source | Ctrl+Z = Undo
Ctrl+Shift+Z = Redo | Ctrl+Q = Quit | Left or Right or Up or Down = Nudge source
)";

constexpr wchar_t kAudacity[] = LR"(
Ctrl+Y = Redo | Ctrl+Q = Exit | Ctrl+Shift+E = Export audio | Ctrl+Shift+I = Import audio
Ctrl+K = Delete | Ctrl+D = Duplicate | Ctrl+P = Preferences | Ctrl+Alt+X = Cut and leave gap
Ctrl+Alt+K = Delete and leave gap | Ctrl+L = Silence audio | Ctrl+T = Trim audio | Ctrl+I = Split
Ctrl+B = Label at selection | Ctrl+M = Label at playback position | Ctrl+1 = Zoom in
Ctrl+2 = Normal zoom | Ctrl+3 = Zoom out | Ctrl+E = Zoom to selection | Shift+Z = Toggle zoom
Ctrl+F = Fit to width | Ctrl+Shift+F = Fit to height | Space = Play or stop
X = Play or stop and set cursor | Shift+Space = Play once | P = Pause | R = Record
Shift+R = Record new track | Shift+T = Timer record | Shift+D = Punch and roll recording
J = Go to track start | K = Go to track end | Home = Go to start | End = Go to end
L = Loop on or off | Ctrl+R = Repeat last effect | F1 = Selection tool | F2 = Envelope tool
F3 = Draw tool | F4 = Zoom tool | F6 = Multi-tool | F11 = Full screen | B = Play to selection
C = Play cut preview | Z = At zero crossings | Ctrl+U = Mute all tracks
Ctrl+Shift+U = Unmute all tracks | Shift+U = Mute track | Shift+S = Solo track
Shift+G = Track gain | Shift+M = Track menu | Ctrl+Shift+K = Select in all tracks
)";

constexpr wchar_t kAutoCad[] = LR"(
F1 = Help | F2 = Text window | F3 = Object snap | F4 = 3D object snap | F5 = Isoplane
F6 = Dynamic UCS | F7 = Grid | F8 = Ortho | F9 = Snap | F10 = Polar tracking
F11 = Object snap tracking | F12 = Dynamic input | Ctrl+D = Coordinate display | Ctrl+G = Grid
Ctrl+E = Isoplane | Ctrl+F = Object snap | Ctrl+H = Pick style | Ctrl+Shift+H = Hide palettes
Ctrl+Shift+I = Infer constraints | Ctrl+0 = Clean screen | Ctrl+1 = Properties
Ctrl+2 = DesignCenter | Ctrl+3 = Tool palettes | Ctrl+4 = Sheet set manager | Ctrl+6 = dbConnect
Ctrl+7 = Markup set manager | Ctrl+8 = QuickCalc | Ctrl+9 = Command line
Ctrl+Shift+C = Copy with base point | Ctrl+Shift+V = Paste as block | Ctrl+Y = Redo
Ctrl+P = Plot | Ctrl+Shift+S = Save as | Ctrl+Tab = Next drawing | Ctrl+PgUp = Previous layout
Ctrl+PgDn = Next layout | Ctrl+Q = Exit
)";

// Visual Studio Code and editors based on it.
constexpr wchar_t kVsCode[] = LR"(
Ctrl+P = Go to file | Ctrl+Shift+P or F1 = Command palette | Ctrl+B = Toggle sidebar
Ctrl+J = Toggle panel | Ctrl+` = Toggle terminal | Ctrl+Shift+` = New terminal
Ctrl+/ = Toggle comment | Ctrl+\ = Split editor | Ctrl+, = Settings | Ctrl+. = Quick fix
Ctrl+Space = Show suggestions | Ctrl+D = Select next match | Ctrl+Shift+K = Delete line
Ctrl+Enter = Insert line below | Ctrl+Shift+Enter = Insert line above | Ctrl+] = Indent line
Ctrl+[ = Outdent line | Alt+Up = Move line up | Alt+Down = Move line down
Alt+Shift+Up = Copy line up | Alt+Shift+Down = Copy line down | Alt+Shift+F = Format document
Ctrl+Alt+Up = Add cursor above | Ctrl+Alt+Down = Add cursor below | Alt+Click = Add cursor
Ctrl+Click or F12 = Go to definition | Alt+F12 = Peek definition | Shift+F12 = Show references
F2 = Rename symbol | F8 = Next problem | Ctrl+G = Go to line | Ctrl+H = Replace
Ctrl+T = Go to symbol in workspace | Ctrl+Shift+O = Go to symbol | Ctrl+Shift+\ = Matching bracket
Ctrl+Shift+F = Search in files | Ctrl+Shift+H = Replace in files | Ctrl+Shift+E = Explorer
Ctrl+Shift+X = Extensions | Ctrl+Shift+G = Source control | Ctrl+Shift+D = Run and debug
Ctrl+Shift+M = Problems | Ctrl+Shift+U = Output | Ctrl+Shift+V = Markdown preview
F5 = Start debugging | Shift+F5 = Stop debugging | F9 = Toggle breakpoint | F10 = Step over
Alt+Z = Word wrap | Ctrl+N = New file | Ctrl+O = Open file | Ctrl+W = Close tab
Ctrl+Shift+T = Reopen closed tab | Ctrl+Shift+N = New window | Ctrl+1 = First editor group
Ctrl+2 = Second editor group | Ctrl+3 = Third editor group
)";

constexpr wchar_t kVsCodeOnly[] = LR"(
Ctrl+L = Select line | Ctrl+Shift+L = Select all matches
Ctrl+K, Ctrl+S = Keyboard shortcuts | Ctrl+K, S = Save all | Ctrl+K, Ctrl+W = Close all
Ctrl+K, Ctrl+C = Add line comment | Ctrl+K, Ctrl+U = Remove line comment
Ctrl+K, Ctrl+0 = Fold all | Ctrl+K, Ctrl+J = Unfold all | Ctrl+K, Ctrl+F = Format selection
Ctrl+K, Ctrl+X = Trim trailing whitespace | Ctrl+K, Ctrl+O = Open folder
Ctrl+K, Ctrl+T = Color theme | Ctrl+K, V = Markdown preview to the side | Ctrl+K, Z = Zen mode
Ctrl+K, P = Copy file path | Ctrl+K, R = Reveal in File Explorer | Ctrl+K, M = Change language
Ctrl+K, F = Close folder | Ctrl+K, Ctrl+I = Show hover
)";

constexpr wchar_t kVisualStudio[] = LR"(
Ctrl+Shift+B = Build solution | Ctrl+F7 = Compile | F5 = Start debugging
Ctrl+F5 = Start without debugging | Shift+F5 = Stop debugging | Ctrl+Shift+F5 = Restart
F9 = Toggle breakpoint | F10 = Step over | F11 = Step into | Shift+F11 = Step out
Ctrl+F10 = Run to cursor | Ctrl+Shift+F9 = Delete all breakpoints | Shift+F9 = QuickWatch
Ctrl+Alt+P = Attach to process | Ctrl+K, Ctrl+C = Comment selection
Ctrl+K, Ctrl+U = Uncomment selection | Ctrl+K, Ctrl+D = Format document
Ctrl+K, Ctrl+F = Format selection | Ctrl+K, Ctrl+X = Insert snippet
Ctrl+K, Ctrl+K = Toggle bookmark | Ctrl+K, Ctrl+M = Generate method
Ctrl+K, Ctrl+P or Ctrl+Shift+Space = Parameter info | Ctrl+M, Ctrl+M = Fold or unfold
Ctrl+M, Ctrl+O = Collapse to definitions | Ctrl+M, Ctrl+L = Toggle all folding
Ctrl+R, Ctrl+R = Rename | Ctrl+R, Ctrl+M = Extract method
Ctrl+R, Ctrl+G = Remove and sort usings | Ctrl+E, Ctrl+W = Word wrap
Ctrl+\, E or Ctrl+\, Ctrl+E = Error list | Ctrl+/ = Toggle comment | Ctrl+F = Find
Ctrl+H = Replace | Ctrl+Shift+F = Find in files | Ctrl+Shift+H = Replace in files
F3 = Find next | Shift+F3 = Find previous | Ctrl+F3 = Find selected text
F12 = Go to definition | Ctrl+F12 = Go to declaration | Shift+F12 = Find all references
Alt+F12 = Peek definition | Ctrl+G = Go to line | Ctrl+T or Ctrl+, = Go to all | F8 = Next error
Shift+F8 = Previous error | Ctrl+- = Navigate back | Ctrl+Shift+- = Navigate forward
Ctrl+. = Quick actions | Ctrl+Space = Complete word | Ctrl+L = Cut line
Ctrl+Shift+L = Delete line | Ctrl+Enter = Insert line above | Ctrl+Shift+Enter = Insert line below
Alt+Up = Move line up | Alt+Down = Move line down | Alt+Shift+. = Add next match
Ctrl+Shift+V = Clipboard history | Ctrl+Shift+A = Add new item | Alt+Shift+A = Add existing item
Ctrl+N = New file | Ctrl+Shift+N = New project | Ctrl+Shift+O = Open project | Ctrl+O = Open file
Ctrl+S = Save | Ctrl+Shift+S = Save all | Ctrl+W or Ctrl+F4 = Close tab
Ctrl+Alt+L = Solution Explorer | Ctrl+Alt+O = Output | Ctrl+Alt+X = Toolbox
Ctrl+Alt+S = Server Explorer | Ctrl+Alt+J = Object browser | F4 = Properties
Ctrl+Shift+C = Class view | Ctrl+Y or Ctrl+Shift+Z = Redo
)";

// IntelliJ IDEA, PyCharm, WebStorm and others with the same keymap.
constexpr wchar_t kJetBrains[] = LR"(
Shift, Shift = Search everywhere | Ctrl, Ctrl = Run anything | Ctrl+Shift+A = Find action
Alt+Enter = Quick actions | Ctrl+E = Recent files | Ctrl+Shift+N = Go to file
Ctrl+Alt+Shift+N = Go to symbol | Ctrl+F12 = File structure | Ctrl+G = Go to line
Ctrl+B = Go to declaration | Ctrl+Alt+B = Go to implementation
Ctrl+Shift+B = Go to type declaration | Ctrl+U = Go to super method | Ctrl+Shift+T = Go to test
Alt+F7 = Find usages | Ctrl+Alt+F7 = Show usages | Ctrl+Shift+F7 = Highlight usages
Ctrl+F = Find | Ctrl+R = Replace | Ctrl+Shift+F = Find in files | Ctrl+Shift+R = Replace in files
F3 = Find next | Shift+F3 = Find previous | Ctrl+Alt+L = Reformat code | Ctrl+/ = Line comment
Ctrl+Shift+/ = Block comment | Ctrl+D = Duplicate line | Ctrl+Y = Delete line
Ctrl+Shift+J = Join lines | Ctrl+Shift+U = Toggle case | Shift+Enter = New line below
Ctrl+Alt+Enter = New line above | Ctrl+Shift+Enter = Complete statement
Ctrl+Space = Code completion | Ctrl+Shift+Space = Smart completion | Ctrl+P = Parameter info
Ctrl+Q = Quick documentation | Ctrl+W = Extend selection | Ctrl+Shift+W = Shrink selection
Alt+J = Select next occurrence | Alt+Shift+J = Deselect occurrence
Ctrl+Alt+Shift+J = Select all occurrences | Alt+Shift+Up = Move line up
Alt+Shift+Down = Move line down | Ctrl+Shift+Up = Move statement up
Ctrl+Shift+Down = Move statement down | Ctrl+Alt+Left = Back | Ctrl+Alt+Right = Forward
Alt+Left = Previous tab | Alt+Right = Next tab | Alt+Up = Previous method | Alt+Down = Next method
Ctrl+Shift+Backspace = Last edit location | Alt+Ins = Generate code
Ctrl+Alt+T = Surround with | Ctrl+Alt+Shift+T = Refactor this | Shift+F6 = Rename
Ctrl+F6 = Change signature | F6 = Move | Ctrl+Alt+M = Extract method
Ctrl+Alt+V = Extract variable | Ctrl+Alt+F = Extract field | Ctrl+Alt+P = Extract parameter
Ctrl+Alt+N = Inline | Alt+Del = Safe delete | Shift+F10 = Run | Shift+F9 = Debug
Ctrl+F9 = Build project | Ctrl+F2 = Stop | F7 = Step into | F8 = Step over | Shift+F8 = Step out
F9 = Resume | Alt+F9 = Run to cursor | Alt+F8 = Evaluate expression | Ctrl+F8 = Toggle breakpoint
Ctrl+Shift+F8 = View breakpoints | Ctrl+K = Commit | Ctrl+Shift+K = Push
Ctrl+T = Update project | Ctrl+Alt+Z = Roll back changes | Alt+` = VCS menu | Alt+1 = Project
Alt+2 = Bookmarks | Alt+3 = Find window | Alt+4 = Run window | Alt+5 = Debug window
Alt+6 = Problems | Alt+7 = Structure | Alt+8 = Services | Alt+9 = Version control
Alt+0 = Commit window | Alt+F12 = Terminal | Ctrl+Shift+F12 = Hide all tool windows
Shift+Esc = Hide tool window | Ctrl+Alt+S = Settings | Ctrl+Tab = Switcher
Ctrl+Shift+V = Paste from history | Ctrl+Alt+Shift+V = Paste as plain text
Ctrl+Shift+C = Copy path | F2 = Next error | Shift+F2 = Previous error | F11 = Toggle bookmark
Shift+F11 = Show bookmarks | Ctrl+S = Save all | Ctrl+Shift+Z = Redo
)";

constexpr wchar_t kNotepadPlusPlus[] = LR"(
Ctrl+R = Reload file | Ctrl+Alt+S = Save as | Ctrl+Shift+S = Save all | Ctrl+Shift+W = Close all
Ctrl+Shift+T = Reopen closed file | Ctrl+P = Print | Ctrl+Y or Ctrl+Shift+Z = Redo
Ctrl+Shift+U = Uppercase | Ctrl+U = Lowercase | Ctrl+I = Split lines | Ctrl+J = Join lines
Ctrl+Shift+Up = Move line up | Ctrl+Shift+Down = Move line down
Ctrl+Alt+Enter = Insert blank line above | Ctrl+Alt+Shift+Enter = Insert blank line below
Ctrl+Q = Toggle comment | Ctrl+K = Add comment | Ctrl+Shift+K = Remove comment
Ctrl+Shift+Q = Block comment | Ctrl+Space = Autocomplete | Ctrl+Enter = Word completion
Ctrl+Shift+Space = Parameter hint | Alt+C = Column editor | Ctrl+F = Find
Ctrl+Shift+F = Find in files | F3 = Find next | Shift+F3 = Find previous
Ctrl+F3 = Select and find next | Ctrl+H = Replace | Ctrl+Alt+I = Incremental search
F7 = Search results | F4 = Next result | Shift+F4 = Previous result | Ctrl+G = Go to line
Ctrl+B = Go to matching brace | Ctrl+Alt+B = Select between braces | Ctrl+M = Mark
Ctrl+F2 = Toggle bookmark | F2 = Next bookmark | Shift+F2 = Previous bookmark
F11 = Full screen | F12 = Post-it mode | F8 = Switch to other view
Ctrl+Tab or Ctrl+PgDn = Next tab | Ctrl+Shift+Tab or Ctrl+PgUp = Previous tab
Alt+0 = Fold all | Alt+Shift+0 = Unfold all | Ctrl+Alt+F = Fold here
Ctrl+Shift+R = Record macro | Ctrl+Shift+P = Play macro | F5 = Run | Ctrl+D = Duplicate line
Ctrl+L = Cut line | Ctrl+Shift+L = Delete line | Ctrl+Shift+X = Copy line
Ctrl+T = Swap with line above | Ctrl+Num Plus = Zoom in | Ctrl+Num Minus = Zoom out
)";

constexpr wchar_t kSlack[] = LR"(
Ctrl+N = New message | Ctrl+K = Search or jump | Ctrl+G = Search | Ctrl+T = Jump to a conversation
Ctrl+F = Search conversation | Ctrl+Shift+Y = Set status | Ctrl+, = Preferences
Ctrl+. = Right sidebar | Ctrl+Shift+N = New canvas | Ctrl+O = Upload file
Ctrl+Shift+J = Downloads | Ctrl+Shift+Enter = New snippet | Ctrl+Shift+\ = Emoji reaction
Ctrl+Shift+H = Start or leave huddle | Ctrl+Shift+Space = Mute huddle | F11 = Full screen
Ctrl+W = Close window | Ctrl+Shift+E = People | Ctrl+Q = Quit | Ctrl+J = Latest unread message
Alt+Up = Previous channel | Alt+Down = Next channel | Alt+Shift+Up = Previous unread channel
Alt+Shift+Down = Next unread channel | Alt+Left = Back | Alt+Right = Forward
Ctrl+Shift+M = Activity | Ctrl+Shift+T = Threads | Ctrl+Shift+L = Browse channels
Ctrl+Shift+I = Conversation details | Ctrl+Shift+A = All unreads | Ctrl+Shift+S = Workspaces
Shift+Esc = Mark all as read | Ctrl+Tab = Next workspace | Ctrl+Shift+Tab = Previous workspace
Ctrl+B = Bold | Ctrl+I = Italic | Ctrl+Shift+X = Strikethrough | Ctrl+Shift+U = Add link
Ctrl+Shift+9 = Quote | Ctrl+Shift+C = Code | Ctrl+Shift+8 = Bulleted list
Ctrl+Shift+7 = Numbered list | Ctrl+Alt+Shift+C = Code block | Shift+Enter = New line
)";

constexpr wchar_t kTeams[] = LR"(
Ctrl+. = Keyboard shortcuts | Ctrl+E = Search | Ctrl+Shift+F = Filter | Ctrl+N = New chat
Ctrl+Shift+N = New chat window | Ctrl+, = Settings | F1 = Help | Ctrl+Plus = Zoom in
Ctrl+- = Zoom out | Ctrl+0 = Reset zoom | Ctrl+G = Go to chat or channel
Ctrl+O = Open chat in new window | Ctrl+R = Write a message | Ctrl+F = Find in chat
Alt+Left = Back | Alt+Right = Forward | Ctrl+Shift+X = Expand compose box | Ctrl+Enter = Send
Shift+Enter = New line | Ctrl+B = Bold | Ctrl+I = Italic | Ctrl+U = Underline
Ctrl+K = Insert link | Ctrl+Shift+A = Accept video call | Ctrl+Shift+S = Accept audio call
Ctrl+Shift+D = Decline call | Ctrl+Shift+H = End call | Ctrl+Shift+M = Mute or unmute
Ctrl+Shift+K = Raise or lower hand | Ctrl+Shift+O = Camera on or off | Ctrl+Shift+E = Share screen
Alt+Shift+A = Start audio call | Alt+Shift+V = Start video call | F11 = Full screen
)";

constexpr wchar_t kDiscord[] = LR"(
Ctrl+Alt+Up = Previous server | Ctrl+Alt+Down = Next server | Alt+Up = Previous channel
Alt+Down = Next channel | Alt+Shift+Up = Previous unread channel
Alt+Shift+Down = Next unread channel | Ctrl+Alt+Shift+Up = Previous unread mention
Ctrl+Alt+Shift+Down = Next unread mention | Shift+Esc = Mark server as read
Ctrl+/ = Keyboard shortcuts | Ctrl+P = Pinned messages | Ctrl+E = Emoji picker
Ctrl+Alt+A = Active voice channel | Ctrl+Shift+N = Create or join a server
Ctrl+Enter = Answer call | Ctrl+K = Find a conversation | Ctrl+Shift+T = Create group
Ctrl+[ = Start call | Ctrl+Shift+M = Mute | Ctrl+Shift+D = Deafen | Ctrl+Shift+H = Help
Ctrl+Shift+U = Upload file
)";

constexpr wchar_t kNotion[] = LR"(
Ctrl+P = Search | Ctrl+F = Find | Ctrl+L = Copy page link | Ctrl+[ = Back | Ctrl+] = Forward
Ctrl+Shift+L = Dark mode | Ctrl+N = New page | Ctrl+Shift+N = New window | Ctrl+T = New tab
Ctrl+Shift+T = Reopen closed tab | Ctrl+Shift+M = Comment | Ctrl+B = Bold | Ctrl+I = Italic
Ctrl+U = Underline | Ctrl+Shift+S = Strikethrough | Ctrl+E = Inline code | Ctrl+Shift+0 = Text
Ctrl+Shift+1 = Heading 1 | Ctrl+Shift+2 = Heading 2 | Ctrl+Shift+3 = Heading 3
Ctrl+Shift+4 = To-do list | Ctrl+Shift+5 = Bulleted list | Ctrl+Shift+6 = Numbered list
Ctrl+Shift+7 = Toggle list | Ctrl+Shift+8 = Code block | Ctrl+Shift+9 = Page
Ctrl+Plus = Zoom in | Ctrl+- = Zoom out | Ctrl+Shift+U = Up one level | Ctrl+D = Duplicate
Ctrl+/ = Edit block | Ctrl+Shift+Up = Move block up | Ctrl+Shift+Down = Move block down
Ctrl+Alt+T = Open or close all toggles | Ctrl+Shift+H = Last used color | Shift+Enter = Line break
)";

constexpr wchar_t kTelegram[] = LR"(
Ctrl+PgDn or Alt+Down = Next chat | Ctrl+PgUp or Alt+Up = Previous chat | Ctrl+F = Search chat
Ctrl+J = Contacts | Ctrl+0 = Saved messages | Ctrl+9 = Archive | Ctrl+L = Lock | Ctrl+M = Minimize
Ctrl+Q = Quit | Ctrl+W = Close window | Ctrl+O = Attach file | Ctrl+B = Bold | Ctrl+I = Italic
Ctrl+U = Underline | Ctrl+K = Add link | Ctrl+Shift+M = Monospace | Ctrl+Shift+N = Plain text
Ctrl+Shift+P = Spoiler | Ctrl+Shift+X = Strikethrough | Ctrl+Shift+. = Quote
Ctrl+Up = Reply to previous message | Ctrl+Down = Reply to next message
Ctrl+Shift+Up = Previous folder | Ctrl+Shift+Down = Next folder
Ctrl+Shift+V = Paste as plain text | Ctrl+Tab = Switch chat
)";

constexpr wchar_t kSpotify[] = LR"(
Space = Play or pause | M = Mute | Ctrl+K or Ctrl+L = Search | Ctrl+/ = Keyboard shortcuts
Ctrl+F = Filter | Ctrl+S = Shuffle | Ctrl+R = Repeat | Ctrl+, = Preferences | Ctrl+A = Select all
Alt+Shift+B = Like | Alt+Shift+H = Home | Alt+Shift+0 = Library | Alt+Shift+1 = Playlists
Alt+Shift+2 = Podcasts | Alt+Shift+3 = Artists | Alt+Shift+4 = Albums | Alt+Shift+J = Now playing
Alt+Shift+S = Liked songs | Alt+Shift+Q = Queue | Alt+Shift+R = Now playing view
Alt+Shift+L = Library sidebar
)";

constexpr wchar_t kVlc[] = LR"(
Space = Play or pause | F = Full screen | S = Stop | N = Next | P = Previous | Shift+= = Faster
- = Slower | = = Normal speed | ] = Slightly faster | [ = Slightly slower
Shift+Left = Back a few seconds | Shift+Right = Forward a few seconds
Alt+Left = Back 10 seconds | Alt+Right = Forward 10 seconds
Ctrl+Left = Back 1 minute | Ctrl+Right = Forward 1 minute
Ctrl+Alt+Left = Back 5 minutes | Ctrl+Alt+Right = Forward 5 minutes | E = Next frame | M = Mute
Ctrl+Up = Volume up | Ctrl+Down = Volume down | V = Subtitle track | B = Audio track
G or H = Subtitle delay | J or K = Audio delay | A = Aspect ratio | C = Crop | Z = Zoom
D = Deinterlace | T = Show time | L = Loop | R = Random | Shift+S = Snapshot | Shift+R = Record
Shift+N = Next chapter | Shift+P = Previous chapter | Ctrl+O = Open file | Ctrl+F = Open folder
Ctrl+D = Open disc | Ctrl+N = Open network stream | Ctrl+P = Preferences | Ctrl+L = Playlist
Ctrl+H = Minimal view | Ctrl+E = Effects and filters | Ctrl+I = Media information
Ctrl+J = Codec information | Ctrl+T = Jump to time | Ctrl+R = Convert | Ctrl+Q = Quit
)";

constexpr wchar_t kZoom[] = LR"(
Alt+A = Mute or unmute | Alt+V = Start or stop video | Alt+S = Share screen | Alt+H = Chat
Alt+Y = Raise or lower hand
)";

constexpr wchar_t kTerminal[] = LR"(
Ctrl+C = Cancel or copy | Ctrl+V or Shift+Ins = Paste | Ctrl+Ins = Copy
)";

constexpr wchar_t kWindowsTerminal[] = LR"(
Ctrl+Shift+C = Copy | Ctrl+Shift+V = Paste | Ctrl+Shift+T = New tab
Ctrl+Shift+D = Duplicate tab | Ctrl+Shift+W = Close pane | Ctrl+Shift+N = New window
Ctrl+Shift+F = Find | Ctrl+Shift+A = Select all | Ctrl+Shift+M = Mark mode
Ctrl+Shift+Space = New tab menu | Ctrl+Tab = Next tab | Ctrl+Shift+Tab = Previous tab
Alt+Shift+D = Split pane | Alt+Shift+Plus = Split pane right | Alt+Shift+- = Split pane down
Alt+Left or Alt+Right or Alt+Up or Alt+Down = Move to pane
Alt+Shift+Left or Alt+Shift+Right or Alt+Shift+Up or Alt+Shift+Down = Resize pane
Ctrl+, = Settings | F11 or Alt+Enter = Full screen | Ctrl+Plus = Larger text
Ctrl+- = Smaller text | Ctrl+0 = Reset text size | Ctrl+Shift+Up = Scroll up
Ctrl+Shift+Down = Scroll down | Ctrl+Shift+PgUp = Scroll up one page
Ctrl+Shift+PgDn = Scroll down one page | Ctrl+Shift+Home = Scroll to top
Ctrl+Shift+End = Scroll to bottom
)";

constexpr wchar_t kUnixTerminal[] = LR"(
Ctrl+C = Cancel
)";

constexpr wchar_t kWord[] = LR"(
Ctrl+Y = Redo | Ctrl+P = Print | Ctrl+F = Find | Ctrl+H = Replace | Ctrl+G or F5 = Go to
F12 = Save as | F7 = Check spelling | Shift+F7 = Thesaurus | F4 = Repeat
Shift+F5 = Go to previous edit | Ctrl+Shift+V = Paste text only | Ctrl+Alt+C = Copy formatting
Ctrl+Alt+V = Paste formatting | Ctrl+E = Center | Ctrl+L = Align left | Ctrl+R = Align right
Ctrl+J = Justify | Ctrl+M = Indent | Ctrl+Shift+M = Remove indent | Ctrl+T = Hanging indent
Ctrl+Shift+T = Remove hanging indent | Ctrl+Q = Remove paragraph formatting
Ctrl+Space = Clear character formatting | Ctrl+1 = Single spacing | Ctrl+2 = Double spacing
Ctrl+5 = 1.5 line spacing | Ctrl+Shift+N = Normal style | Ctrl+Alt+1 = Heading 1
Ctrl+Alt+2 = Heading 2 | Ctrl+Alt+3 = Heading 3 | Ctrl+Shift+S = Apply styles
Ctrl+Alt+Shift+S = Styles pane | Ctrl+D or Ctrl+Shift+F = Font | Ctrl+Shift+. = Larger text
Ctrl+Shift+, = Smaller text | Ctrl+] = Larger text by 1 point | Ctrl+[ = Smaller text by 1 point
Shift+F3 = Change case | Ctrl+Shift+A = All caps | Ctrl+Shift+K = Small caps
Ctrl+Shift+H = Hidden text | Ctrl+Shift+L = Bulleted list | Ctrl+Shift+W = Underline words
Ctrl+Shift+D = Double underline | Ctrl+Shift+Plus = Superscript | Ctrl+Shift+Q = Symbol font
Ctrl+Shift+8 = Formatting marks | Ctrl+Shift+E = Track changes
Ctrl+Shift+Space = Nonbreaking space | Ctrl+Shift+Enter = Column break
Shift+F1 = Reveal formatting | Shift+Enter = Line break | Ctrl+Enter = Page break
Ctrl+Alt+M = Comment | Ctrl+Alt+F = Footnote | Ctrl+Alt+D = Endnote | Ctrl+Alt+S = Split window
F8 = Extend selection | Ctrl+Up = Previous paragraph | Ctrl+Down = Next paragraph
Ctrl+F1 = Show or hide ribbon | Ctrl+Scroll up = Zoom in | Ctrl+Scroll down = Zoom out
)";

constexpr wchar_t kExcel[] = LR"(
Ctrl+Y = Redo | Ctrl+P = Print | Ctrl+F = Find | Ctrl+H = Replace | F12 = Save as
F5 or Ctrl+G = Go to | F7 = Check spelling
Ctrl+Left or Ctrl+Right or Ctrl+Up or Ctrl+Down = Jump to edge of data
Ctrl+Shift+Left or Ctrl+Shift+Right or Ctrl+Shift+Up or Ctrl+Shift+Down = Select to edge of data
Ctrl+Home = Go to first cell | Ctrl+End = Go to last cell | Ctrl+PgUp = Previous sheet
Ctrl+PgDn = Next sheet | Shift+F11 = New sheet | F2 = Edit cell | Alt+Enter = New line in cell
Ctrl+Enter = Fill selected cells | F4 = Repeat or lock reference | Alt+= = AutoSum
Ctrl+E = Flash fill | Ctrl+D = Fill down | Ctrl+R = Fill right | Ctrl+L or Ctrl+T = Create table
Ctrl+Shift+L = Filter on or off | Ctrl+Q = Quick analysis | Ctrl+1 = Format cells
Ctrl+5 = Strikethrough | Ctrl+6 = Show or hide objects | Ctrl+8 = Outline symbols
Ctrl+9 = Hide rows | Ctrl+0 = Hide columns | Ctrl+; = Insert today's date
Ctrl+Shift+; = Insert current time | Ctrl+` = Show formulas | Ctrl+' = Copy formula from above
Ctrl+Shift+' = Copy value from above | Ctrl+Alt+V = Paste special
Ctrl+Shift+Plus = Insert cells | Ctrl+- = Delete cells | Ctrl+Alt+= = Zoom in
Ctrl+Alt+- = Zoom out | Ctrl+Shift+` = General format | Ctrl+Shift+1 = Number format
Ctrl+Shift+2 = Time format | Ctrl+Shift+3 = Date format | Ctrl+Shift+4 = Currency format
Ctrl+Shift+5 = Percentage format | Ctrl+Shift+6 = Scientific format
Ctrl+Shift+7 = Outline border | Ctrl+Shift+- = Remove borders | Ctrl+Shift+8 = Select region
Ctrl+Space = Select column | Shift+Space = Select row | F8 = Extend selection
Shift+F8 = Add to selection | Shift+F2 = Note | Ctrl+Shift+F2 = Comment
Shift+F3 = Insert function | F9 = Calculate all | Shift+F9 = Calculate sheet | Alt+F1 = Chart
F11 = Chart sheet | Alt+F8 = Macros | Alt+F11 = Visual Basic editor | Alt+F12 = Power Query editor
Ctrl+Alt+F5 = Refresh all | Ctrl+Shift+U = Expand formula bar | Alt+Down = Drop-down list
Ctrl+Scroll up = Zoom in | Ctrl+Scroll down = Zoom out
)";

constexpr wchar_t kPowerPoint[] = LR"(
F5 = Start slide show | Shift+F5 = Start from this slide | Alt+F5 = Presenter view
Ctrl+M = New slide | Ctrl+D = Duplicate | Ctrl+Shift+D = Duplicate slide | Ctrl+Y = Redo
Ctrl+P = Print | Ctrl+F = Find | Ctrl+H = Replace | Ctrl+Shift+S = Save as
Ctrl+Q = Close PowerPoint | Ctrl+T or Ctrl+Shift+F = Font | Ctrl+E = Center | Ctrl+J = Justify
Ctrl+L = Align left | Ctrl+R = Align right | Ctrl+Shift+. = Larger text
Ctrl+Shift+, = Smaller text | Shift+F3 = Change case | Ctrl+Space = Clear formatting
Ctrl+Shift+Plus = Superscript | Ctrl+Shift+C = Copy formatting | Ctrl+Shift+V = Paste formatting
Ctrl+Alt+V = Paste special | Ctrl+G = Group | Ctrl+Shift+G = Ungroup | Ctrl+Shift+J = Regroup
Ctrl+Shift+] = Bring to front | Ctrl+Shift+[ = Send to back | Alt+Right = Rotate right
Alt+Left = Rotate left | Ctrl+Alt+M = Comment | Alt+= = Equation
Alt+Shift+Up = Move paragraph up | Alt+Shift+Down = Move paragraph down
Alt+Shift+Left = Promote paragraph | Alt+Shift+Right = Demote paragraph | Alt+F9 = Guides
Shift+F9 = Grid | Alt+F10 = Selection pane | Ctrl+Alt+O = Zoom to fit
)";

constexpr wchar_t kOutlook[] = LR"(
Ctrl+N = New | Ctrl+R = Reply | Ctrl+Shift+R = Reply all | Ctrl+F = Forward
Ctrl+Enter or Alt+S = Send | Ctrl+E or F3 = Search | Ctrl+1 = Mail | Ctrl+2 = Calendar
Ctrl+Q = Mark as read | Ctrl+M or F9 = Check for messages | Ctrl+Shift+M = New message
Ctrl+Shift+A = New appointment | Ctrl+Shift+C = New contact | Ctrl+Shift+Q = New meeting
Ctrl+Shift+K = New task | Ctrl+Shift+E = New folder | Ctrl+Shift+B = Address book
Ctrl+. = Next message | Ctrl+, = Previous message | Shift+Del = Delete permanently
Ctrl+P = Print | Ctrl+S = Save | Ctrl+B = Bold | Ctrl+I = Italic | Ctrl+K = Insert link
)";

constexpr wchar_t kBrowser[] = LR"(
Ctrl+T = New tab | Ctrl+N = New window | Ctrl+W or Ctrl+F4 = Close tab
Ctrl+Shift+W = Close window | Ctrl+Shift+T = Reopen closed tab | Ctrl+Tab or Ctrl+PgDn = Next tab
Ctrl+Shift+Tab or Ctrl+PgUp = Previous tab | Ctrl+9 = Last tab | Ctrl+L or Alt+D = Address bar
Ctrl+R or F5 = Reload | Ctrl+Shift+R or Ctrl+F5 = Hard reload | Ctrl+D = Bookmark page
Ctrl+Shift+D = Bookmark all tabs | Ctrl+H = History | Ctrl+J = Downloads | Ctrl+S = Save page
Ctrl+O = Open file | Ctrl+U = View source | Ctrl+P = Print | Ctrl+F or F3 = Find
Ctrl+G = Next match | Ctrl+Shift+G or Shift+F3 = Previous match
F12 or Ctrl+Shift+I = Developer tools | Ctrl+Shift+C = Inspect element | F11 = Full screen
F7 = Caret browsing | Ctrl+Shift+Del = Clear browsing data | Ctrl+Shift+B = Bookmarks bar
Ctrl+0 = Reset zoom | Ctrl+Plus or Ctrl+Shift+Plus or Ctrl+Num Plus or Ctrl+Scroll up = Zoom in
Ctrl+- or Ctrl+Num Minus or Ctrl+Scroll down = Zoom out | Alt+Left = Back | Alt+Right = Forward
Alt+Home = Home page | Ctrl+Click = Open in new tab | Shift+Click = Open in new window
Ctrl+Y or Ctrl+Shift+Z = Redo | Ctrl+Shift+V = Paste as plain text
)";

constexpr wchar_t kChromium[] = LR"(
Ctrl+Shift+N = Private window | Shift+Esc = Browser task manager | Shift+F5 = Hard reload
Ctrl+Shift+O = Bookmark manager | Ctrl+Shift+J = Console
)";

constexpr wchar_t kFirefox[] = LR"(
Ctrl+Shift+P = Private window | Ctrl+Shift+O = Bookmark manager | Ctrl+B = Bookmarks sidebar
Ctrl+K or Ctrl+E = Search the web | Ctrl+I = Page info | Ctrl+M = Mute tab | Ctrl+Shift+H = All history
Ctrl+Shift+S = Take a screenshot | Ctrl+Shift+A = Add-ons | Shift+Esc = Process manager
Ctrl+Shift+K = Web console | F9 = Reader view | Ctrl+Shift+] = Picture-in-picture
)";

constexpr wchar_t kExplorer[] = LR"(
F2 = Rename | F3 or Ctrl+E or Ctrl+F = Search | F4 = Address bar list | F5 = Refresh
F11 = Full screen | Del or Ctrl+D = Delete | Shift+Del = Delete permanently
Ctrl+Shift+N = New folder | Alt+Enter = Properties | Alt+Up = Up one folder | Alt+Left = Back
Alt+Right = Forward | Ctrl+L or Alt+D = Address bar | Ctrl+T = New tab | Ctrl+W = Close tab
Ctrl+N = New window | Ctrl+Tab = Next tab | Ctrl+Shift+Tab = Previous tab | Alt+P = Preview pane
Alt+Shift+P = Details pane | Ctrl+Shift+E = Expand folders | Ctrl+Y = Redo
Ctrl+Scroll up or Ctrl+Scroll down = Change icon size
)";

constexpr wchar_t kPaint[] = LR"(
Ctrl+W = Resize and skew | Ctrl+E = Image properties
)";

// The tables many apps have in common. Unknown apps get all but Office.
enum SharedTables : uint8_t {
    kUsesClipboard = 1,
    kUsesFiles = 2,
    kUsesEveryday = 4,
    kUsesText = 8,
    kUsesOffice = 16,
    kUnknownApp = kUsesClipboard | kUsesFiles | kUsesEveryday | kUsesText,
};

struct AppNames {
    // The ends of program paths, with | in between. A * stands for anything.
    std::wstring_view programs;
    uint8_t shared;
    std::array<const wchar_t*, 2> tables;
};

constexpr AppNames kApps[] = {
    {L"photoshop.exe", kUsesClipboard | kUsesFiles, {kPhotoshop}},
    {L"illustrator.exe", kUsesClipboard | kUsesFiles, {kIllustrator}},
    {L"indesign.exe", kUsesClipboard | kUsesFiles, {kInDesign}},
    {L"adobe premiere pro.exe|adobe premiere pro (beta).exe|adobe premiere.exe",
     kUsesClipboard | kUsesFiles, {kPremiere}},
    {L"afterfx.exe|afterfx (beta).exe", kUsesClipboard | kUsesFiles, {kAfterEffects}},
    {L"adobe lightroom classic\\lightroom.exe", kUsesClipboard, {kLightroom}},
    {L"acrobat.exe|acrord32.exe", kUsesClipboard | kUsesFiles, {kAcrobat}},
    {L"adobe audition.exe|adobe audition cc.exe", kUsesClipboard | kUsesFiles, {kAudition}},
    {L"clipstudiopaint.exe", kUsesClipboard | kUsesFiles, {kClipStudio}},
    {L"figma.exe", kUsesClipboard, {kFigma}},
    {L"blender.exe", 0, {kBlender}},
    {L"resolve.exe", kUsesClipboard, {kResolve}},
    {L"capcut.exe", kUsesClipboard, {kCapCut}},
    {L"gimp.exe|gimp-*.exe", kUsesClipboard | kUsesFiles, {kGimp}},
    {L"krita.exe", kUsesClipboard | kUsesFiles, {kKrita}},
    {L"inkscape.exe", kUsesClipboard | kUsesFiles, {kInkscape}},
    {L"obs64.exe|obs32.exe", 0, {kObs}},
    {L"audacity.exe", kUsesClipboard | kUsesFiles, {kAudacity}},
    {L"acad.exe|acadlt.exe", kUsesClipboard | kUsesFiles, {kAutoCad}},
    {L"mspaint.exe", kUnknownApp, {kPaint}},
    {L"code.exe|code - insiders.exe|vscodium.exe", kUnknownApp, {kVsCode, kVsCodeOnly}},
    {L"cursor.exe|windsurf.exe|antigravity.exe", kUnknownApp, {kVsCode}},
    {L"devenv.exe", kUsesClipboard | kUsesText, {kVisualStudio}},
    {L"idea64.exe|pycharm64.exe|webstorm64.exe|phpstorm64.exe|clion64.exe|"
     L"rubymine64.exe|goland64.exe|datagrip64.exe|rustrover64.exe|studio64.exe",
     kUsesClipboard | kUsesText, {kJetBrains}},
    {L"notepad++.exe", kUsesClipboard | kUsesFiles | kUsesText, {kNotepadPlusPlus}},
    {L"slack.exe", kUsesClipboard | kUsesText, {kSlack}},
    {L"ms-teams.exe|teams.exe", kUsesClipboard | kUsesText, {kTeams}},
    {L"discord.exe|discordptb.exe|discordcanary.exe", kUsesClipboard | kUsesText, {kDiscord}},
    {L"notion.exe", kUsesClipboard | kUsesText, {kNotion}},
    {L"telegram.exe", kUsesClipboard | kUsesText, {kTelegram}},
    {L"spotify.exe", 0, {kSpotify}},
    {L"vlc.exe", 0, {kVlc}},
    {L"zoom.exe", kUsesClipboard, {kZoom}},
    {L"windowsterminal.exe", 0, {kTerminal, kWindowsTerminal}},
    {L"cmd.exe|powershell.exe|pwsh.exe|conhost.exe", 0, {kTerminal}},
    {L"mintty.exe|alacritty.exe|wezterm-gui.exe|putty.exe", 0, {kUnixTerminal}},
    {L"winword.exe", kUsesOffice | kUsesClipboard | kUsesFiles | kUsesText, {kWord}},
    {L"excel.exe", kUsesOffice | kUsesClipboard | kUsesFiles, {kExcel}},
    {L"powerpnt.exe", kUsesOffice | kUsesClipboard | kUsesFiles | kUsesText, {kPowerPoint}},
    {L"outlook.exe|olk.exe", kUsesClipboard | kUsesText, {kOutlook}},
    {L"chrome.exe|msedge.exe|brave.exe|chromium.exe", kUsesClipboard | kUsesText,
     {kBrowser, kChromium}},
    {L"firefox.exe|zen.exe|librewolf.exe", kUsesClipboard | kUsesText, {kFirefox, kBrowser}},
    {L"opera.exe|vivaldi.exe", kUsesClipboard | kUsesText, {kBrowser}},
    {L"arc.exe", kUsesClipboard | kUsesText, {}},
    {L"explorer.exe", kUsesClipboard, {kExplorer}},
};

// Calls `use` with each part of a text.
template <typename Use>
void Split(std::wstring_view text, std::wstring_view separator, Use use) {
    for (size_t start = 0; start <= text.size();) {
        const size_t end = std::min(text.find(separator, start), text.size());
        use(text.substr(start, end - start));
        start = end + separator.size();
    }
}

// Whether a lower case path ends with one of the programs.
bool IsProgram(std::wstring_view path, std::wstring_view programs) {
    bool found = false;
    Split(programs, L"|", [&](std::wstring_view program) {
        const size_t star = program.find(L'*');
        if (star != program.npos) {
            const std::wstring_view file = path.substr(path.rfind(L'\\') + 1);
            found |= file.size() + 1 >= program.size() &&
                     file.starts_with(program.substr(0, star)) &&
                     file.ends_with(program.substr(star + 1));
        } else if (path.ends_with(program)) {
            const size_t rest = path.size() - program.size();
            found |= rest == 0 || path[rest - 1] == L'\\';
        }
    });
    return found;
}

// The names that apply in the app in front.
class ShortcutNames {
  public:
    // `path` is the program's full path in lower case. `ownNames` come from the
    // settings and look like "Ctrl+Shift+B = Build", or like
    // "Photoshop.exe: Ctrl+Y = Proof colors" for a single app.
    void Choose(const std::wstring& path,
                const std::vector<std::wstring>& ownNames,
                HKL layout) {
        Clear();
        // The first name for a shortcut wins.
        for (const bool forOneApp : {true, false}) {
            for (const std::wstring& own : ownNames) {
                const size_t exe = Lower(own).find(L".exe:");
                if ((exe != own.npos) != forOneApp) {
                    continue;
                }
                if (!forOneApp) {
                    Add(own, true, layout);
                } else if (IsProgram(path, Lower(Trim(own.substr(0, exe + 4))))) {
                    Add(std::wstring_view(own).substr(exe + 5), true, layout);
                }
            }
        }
        uint8_t shared = kUnknownApp;
        for (const AppNames& app : kApps) {
            if (IsProgram(path, app.programs)) {
                shared = app.shared;
                for (const wchar_t* table : app.tables) {
                    AddTable(table, true, layout);
                }
                break;
            }
        }
        constexpr std::pair<uint8_t, const wchar_t*> kShared[] = {
            {kUsesOffice, kOffice},     {kUsesClipboard, kClipboard},
            {kUsesFiles, kFiles},       {kUsesEveryday, kEveryday},
            {kUsesText, kText}};
        for (const auto& [flag, table] : kShared) {
            if (shared & flag) {
                AddTable(table, false, layout);
            }
        }
        AddTable(kWindows, false, layout);
    }

    void Clear() {
        names_.clear();
        firstSteps_.clear();
        hasTools_ = false;
    }

    // `first` is the first step of a shortcut that has two. While `typing`, keys
    // that are tools the rest of the time have no name.
    std::wstring Find(Combo combo, Combo first = {}, bool typing = false) const {
        const auto it = names_.find(Key(first, combo));
        if (it == names_.end() || (typing && hasTools_ && it->second.fromApp &&
                                   !(combo.mods & kCommandMods))) {
            return {};
        }
        return it->second.name;
    }

    bool Has(Combo combo, Combo first) const {
        return names_.contains(Key(first, combo));
    }

    bool StartsPair(Combo combo) const {
        return firstSteps_.contains(Key({}, combo));
    }

    // Whether a key that usually types a character does something else in this
    // app, such as B for Brush.
    bool IsTool(Combo combo) const {
        const auto it = names_.find(Key({}, combo));
        return it != names_.end() && it->second.fromApp &&
               !it->second.name.empty() && !(combo.mods & kCommandMods);
    }

  private:
    struct Name {
        std::wstring name;
        bool fromApp;  // Not from one of the shared tables.
    };

    static uint64_t Key(Combo first, Combo combo) {
        return uint64_t{first.mods} << 48 | uint64_t{first.code} << 32 |
               uint64_t{combo.mods} << 16 | combo.code;
    }

    static bool TypesCharacter(uint16_t code) {
        return (code >= 'A' && code <= 'Z') || (code >= '0' && code <= '9') ||
               code == VK_SPACE || (code >= VK_OEM_1 && code <= VK_OEM_102);
    }

    void AddTable(const wchar_t* table, bool fromApp, HKL layout) {
        if (!table) {
            return;
        }
        Split(table, L"\n", [&](std::wstring_view line) {
            Split(line, L" | ",
                  [&](std::wstring_view entry) { Add(entry, fromApp, layout); });
        });
    }

    void Add(std::wstring_view entry, bool fromApp, HKL layout) {
        size_t equals = entry.find(L" = ");
        size_t length = 3;
        if (equals == entry.npos) {  // "Ctrl+P =" or "Ctrl+B=Build".
            equals = entry.rfind(L'=');
            length = 1;
            if (equals == entry.npos) {
                return;
            }
        }
        const std::wstring name(Trim(entry.substr(equals + length)).substr(0, 60));
        Split(entry.substr(0, equals), L" or ", [&](std::wstring_view keys) {
            std::optional<Combo> first = Combo{};
            if (const size_t comma = keys.find(L", "); comma != keys.npos) {
                first = ParseCombo(keys.substr(0, comma), layout);
                keys = keys.substr(comma + 2);
            }
            const std::optional<Combo> combo = ParseCombo(keys, layout);
            if (!first || !combo) {
                return;
            }
            if (*first != Combo{}) {
                firstSteps_.insert(Key({}, *first));
            } else if (fromApp && !(combo->mods & kCommandMods) &&
                       TypesCharacter(combo->code)) {
                hasTools_ = true;
            }
            names_.try_emplace(Key(*first, *combo), Name{name, fromApp});
        });
    }

    std::unordered_map<uint64_t, Name> names_;
    std::unordered_set<uint64_t> firstSteps_;
    bool hasTools_ = false;
};

////////////////////////////////////////////////////////////////////////////////
// From raw keyboard input to named keys
////////////////////////////////////////////////////////////////////////////////

struct PhysicalKey {
    uint16_t vk = 0;    // Key code, with left and right modifiers told apart.
    uint16_t scan = 0;  // Scan code without its prefix.
    uint16_t slot = 0;  // Position on the keyboard: scan code plus prefix.
};

constexpr uint16_t kExtended = 0x100;
constexpr uint16_t kPauseSlot = 0x21D;

std::optional<PhysicalKey> TranslateKey(const RAWKEYBOARD& raw) {
    // 0xFF marks the extra events that some keys send along.
    if (raw.VKey == 0 || raw.VKey >= 0xFF) {
        return std::nullopt;
    }
    PhysicalKey key;
    key.vk = raw.VKey;
    key.scan = raw.MakeCode & 0x7F;
    bool extended = raw.Flags & RI_KEY_E0;
    if (!key.scan) {  // Programs that send keys may leave this out.
        const UINT full = MapVirtualKeyW(raw.VKey, MAPVK_VK_TO_VSC_EX);
        key.scan = full & 0x7F;
        extended = (full >> 8) == 0xE0;
    }
    switch (key.vk) {
        case VK_SHIFT:
            key.vk = key.scan == 0x36 ? VK_RSHIFT : VK_LSHIFT;
            break;
        case VK_CONTROL:
            key.vk = extended ? VK_RCONTROL : VK_LCONTROL;
            break;
        case VK_MENU:
            key.vk = extended ? VK_RMENU : VK_LMENU;
            break;
    }
    key.slot = key.vk == VK_PAUSE ? kPauseSlot
                                  : key.scan | (extended ? kExtended : 0);
    return key;
}

// The character a key types with these modifiers, or nothing.
std::wstring TypedText(const PhysicalKey& key,
                       bool shift,
                       bool altGr,
                       bool capsLock,
                       HKL layout) {
    BYTE state[256]{};
    if (shift) {
        state[VK_SHIFT] = 0x80;
    }
    if (altGr) {
        state[VK_CONTROL] = 0x80;
        state[VK_MENU] = 0x80;
    }
    if (capsLock) {
        state[VK_CAPITAL] = 1;
    }
    wchar_t text[8]{};
    constexpr UINT kKeepKeyboardState = 1 << 2;
    int length = ToUnicodeEx(key.vk, key.scan, state, text, ARRAYSIZE(text),
                             kKeepKeyboardState, layout);
    if (length < 0) {
        length = 1;  // An accent that waits for the next letter.
    }
    if (length == 0 || iswcntrl(text[0])) {
        return {};
    }
    return std::wstring(text, length);
}

// Many keyboards type extra characters with AltGr, such as ł with AltGr + K, and
// AltGr is the same as Ctrl + Alt to Windows. A hotkey would take the character
// away, whichever of the user's keyboard layouts is in use at the time.
bool TakesCharacter(Combo combo) {
    if ((combo.mods & kCommandMods) != (kCtrl | kAlt)) {
        return false;
    }
    HKL layouts[32];
    const int count = GetKeyboardLayoutList(ARRAYSIZE(layouts), layouts);
    return std::any_of(layouts, layouts + count, [&](HKL layout) {
        PhysicalKey key;
        key.vk = combo.code;
        key.scan = static_cast<uint16_t>(
            MapVirtualKeyExW(combo.code, MAPVK_VK_TO_VSC, layout));
        return !TypedText(key, combo.mods & kShift, true, false, layout).empty();
    });
}

std::wstring KeyLabel(const PhysicalKey& key, HKL layout) {
    // Shortcuts are written with these letters whatever the layout is.
    if ((key.vk >= 'A' && key.vk <= 'Z') || (key.vk >= '0' && key.vk <= '9')) {
        return std::wstring(1, static_cast<wchar_t>(key.vk));
    }
    if (key.vk >= VK_F1 && key.vk <= VK_F24) {
        return L"F" + std::to_wstring(key.vk - VK_F1 + 1);
    }
    if (key.vk >= VK_NUMPAD0 && key.vk <= VK_NUMPAD9) {
        return L"Num " + std::to_wstring(key.vk - VK_NUMPAD0);
    }
    if (const wchar_t* name = FixedName(key.vk)) {
        return name;
    }
    std::wstring text = TypedText(key, false, false, false, layout);
    if (text.empty()) {
        wchar_t name[32];
        const LONG code = key.scan << 16 | (key.slot & kExtended ? 1 << 24 : 0);
        return std::wstring(name,
                            GetKeyNameTextW(code, name, ARRAYSIZE(name)));
    }
    CharUpperBuffW(text.data(), static_cast<DWORD>(text.size()));
    return text;
}

////////////////////////////////////////////////////////////////////////////////
// What's on screen: recent shortcuts, typing, clicks and lit keys
////////////////////////////////////////////////////////////////////////////////

enum class CapKind : uint8_t { Key, Mouse, Lock, Label };

struct Cap {
    CapKind kind = CapKind::Key;
    std::wstring text;
    uint16_t mouse = 0;  // For CapKind::Mouse, the button to light up.
    bool newStep = false;  // Starts the second step of a shortcut.
};

enum class RowKind : uint8_t { Shortcut, Typing, Hidden, Message };

struct Row {
    uint32_t id = 0;
    RowKind kind = RowKind::Shortcut;
    std::vector<Cap> caps;
    std::wstring caption;
    Combo combo;
    Combo first;  // The first step, for a shortcut such as Ctrl+K, Ctrl+C.
    int count = 1;
    bool held = false;  // The keys are still down, so the row stays.
    double pressedAt = -kNever;
    double expiresAt = 0;
};

// Lights for mouse buttons are kept with the keys, above their range.
constexpr uint16_t kMouseSlot = 0x1000;

class KeyFeed {
  public:
    struct Options {
        bool shortcutsOnly = false;
        bool countRepeats = true;
        size_t maxRows = 3;
        double lingerMs = 2500;
    };

    static constexpr double kHoldMs = 400;
    static constexpr double kQuickMs = 400;   // For double presses and words.
    static constexpr double kTypingMs = 1500;  // How long a pause ends typing.
    static constexpr double kStepMs = 4000;   // For the second step of a shortcut.
    static constexpr double kMinLightMs = 110;
    static constexpr double kLightFadeMs = 260;
    static constexpr double kPulseMs = 320;
    static constexpr size_t kMaxTyped = 14;
    static constexpr int kDragPixels = 16;

    explicit KeyFeed(const ShortcutNames& names) : names_(names) {}

    Options options;

    const std::vector<Row>& rows() const { return rows_; }
    uint32_t revision() const { return revision_; }

    // `typed` is the character that the key types, and empty for shortcuts and
    // special keys.
    void KeyDown(uint16_t vk,
                 uint16_t slot,
                 const std::wstring& label,
                 const std::wstring& typed,
                 bool inTextBox,
                 bool repeat,
                 double now) {
        if (ModifierOf(vk)) {
            if (repeat) {
                return;
            }
            if (mods_.empty()) {
                gestureUsed_ = false;
                gestureStart_ = now;
            }
            mods_.push_back(vk);
            Press(slot, now);
            if (Row* row = Find(holdRow_)) {
                Fill(*row, {Mods(), 0}, {}, now);
                row->held = true;
            }
            return;
        }
        gestureUsed_ = true;
        const Combo combo{Mods(), vk};
        if (!typed.empty() && !repeat) {
            AddCharacter(combo, slot, label, typed, inTextBox, now);
            return;
        }
        if (!typed.empty() || (repeat && names_.StartsPair(combo))) {
            // Holding the key down adds nothing new.
            if (!rows_.empty() && (rows_.back().kind == RowKind::Typing ||
                                   rows_.back().combo == combo)) {
                rows_.back().expiresAt = now + options.lingerMs;
            }
            return;
        }
        if (!repeat) {
            Press(slot, now);
        }
        maybe_ = {};
        const bool command = combo.mods & kCommandMods;
        const bool typing =
            !command && !IsFunctionKey(vk) && IsTyping(inTextBox, now);
        if (vk == VK_ESCAPE || (command && vk == VK_RETURN)) {
            lastTypedAt_ = -kNever;  // These finish a text.
        } else if (typing) {
            lastTypedAt_ = now;
        }
        AddShortcut(combo, label, true, now, typing);
    }

    void KeyUp(uint16_t vk, uint16_t slot, double now) {
        Release(slot, now);
        const auto it = std::find(mods_.begin(), mods_.end(), vk);
        if (it == mods_.end()) {
            return;
        }
        const uint8_t before = Mods();
        mods_.erase(it);
        if (Row* row = Find(holdRow_)) {
            row->held = false;
            row->expiresAt = now + options.lingerMs;
            holdRow_ = 0;
            gestureUsed_ = true;
        } else if (!gestureUsed_) {  // Pressed and let go on its own.
            AddShortcut({before, 0}, {}, true, now);
        }
    }

    void MouseDown(uint16_t click, POINT point, double now) {
        Press(kMouseSlot | click, now);
        maybe_ = {};
        lastTypedAt_ = -kNever;
        const bool again =
            click == lastClick_ && now - lastClickAt_ <= GetDoubleClickTime() &&
            std::abs(point.x - lastPoint_.x) <= GetSystemMetrics(SM_CXDOUBLECLK) &&
            std::abs(point.y - lastPoint_.y) <= GetSystemMetrics(SM_CYDOUBLECLK);
        streak_ = again && streak_ < 3 ? streak_ + 1 : 1;
        lastClick_ = click;
        lastClickAt_ = now;
        lastPoint_ = point;

        // The earlier clicks are already on screen. Turn them into one
        // double-click or triple-click.
        if (click == kLeftClick && streak_ > 1 && !rows_.empty()) {
            const uint16_t shown = streak_ == 2 ? kLeftClick : kDoubleClick;
            const uint16_t next = streak_ == 2 ? kDoubleClick : kTripleClick;
            Row& last = rows_.back();
            if (last.combo == Combo{Mods(), shown} && last.count == 1) {
                Fill(last, {Mods(), next}, {}, now);
                gestureUsed_ = true;
                return;
            }
        }
        AddShortcut({Mods(), click}, {}, true, now);
    }

    void MouseUp(uint16_t click, POINT point, double now) {
        Release(kMouseSlot | click, now);
        if (click != lastClick_ ||
            std::hypot(point.x - lastPoint_.x, point.y - lastPoint_.y) <
                kDragPixels) {
            return;
        }
        lastClick_ = 0;  // A drag can't start a double-click.
        const uint16_t drag = click == kLeftClick     ? kLeftDrag
                              : click == kRightClick  ? kRightDrag
                              : click == kMiddleClick ? kMiddleDrag
                                                      : 0;
        if (drag && !rows_.empty() && rows_.back().combo.code == click &&
            rows_.back().count == 1) {
            Fill(rows_.back(), {rows_.back().combo.mods, drag}, {}, now);
        }
    }

    void Scroll(uint16_t direction, double now) {
        Press(kMouseSlot | direction, now);
        Release(kMouseSlot | direction, now);
        AddShortcut({Mods(), direction}, {}, false, now);
    }

    // For keys that must not show: a modifier held along with them isn't a key
    // press of its own.
    void Withhold() {
        gestureUsed_ = true;
        if (Row* row = Find(holdRow_)) {
            rows_.erase(rows_.begin() + (row - rows_.data()));
            holdRow_ = 0;
            revision_++;
        }
    }

    // For a modifier that must not show, but that may still become part of a
    // shortcut such as Shift+Tab.
    void HoldQuietly(uint16_t vk) {
        mods_.push_back(vk);
        Withhold();
    }

    void HideTyping(double now) {
        Withhold();
        if (options.shortcutsOnly) {
            return;  // Typing doesn't show anyway.
        }
        if (!rows_.empty() && rows_.back().kind == RowKind::Hidden) {
            // Nothing may change on screen here. It would give away how many
            // keys were pressed.
            rows_.back().expiresAt = now + options.lingerMs;
            return;
        }
        Row row;
        row.kind = RowKind::Hidden;
        row.caps = {{CapKind::Lock, L"Typing hidden"}};
        row.expiresAt = now + options.lingerMs;
        Push(std::move(row));
    }

    void Say(std::wstring text, std::wstring caption, double forMs, double now) {
        Row row;
        row.kind = RowKind::Message;
        row.caps = {{CapKind::Label, std::move(text)}};
        row.caption = std::move(caption);
        row.expiresAt = now + forMs;
        Push(std::move(row));
    }

    void Clear() {
        rows_.clear();
        lights_.clear();
        mods_.clear();
        gestureUsed_ = false;
        holdRow_ = 0;
        lastClick_ = 0;
        maybe_ = {};
        lastTypedAt_ = -kNever;
        revision_++;
    }

    void Tick(double now) {
        if (HoldPending() && now - gestureStart_ >= kHoldMs) {
            Row row;
            Fill(row, {Mods(), 0}, {}, now);
            row.held = true;
            holdRow_ = Push(std::move(row));
        }
        const size_t expired = std::erase_if(rows_, [&](const Row& row) {
            return !row.held && now >= row.expiresAt;
        });
        const size_t dark = std::erase_if(lights_, [&](const auto& light) {
            return light.second.upAt && now >= light.second.upAt + kLightFadeMs;
        });
        if (expired || dark) {
            revision_++;
        }
    }

    double NextChange() const {
        double next = HoldPending() ? gestureStart_ + kHoldMs : kNever;
        for (const Row& row : rows_) {
            if (!row.held) {
                next = std::min(next, row.expiresAt);
            }
        }
        for (const auto& [slot, light] : lights_) {
            if (light.upAt) {
                next = std::min(next, light.upAt + kLightFadeMs);
            }
        }
        return next;
    }

    bool Animating(double now) const {
        return std::any_of(rows_.begin(), rows_.end(),
                           [&](const Row& row) {
                               return now - row.pressedAt < kPulseMs;
                           }) ||
               std::any_of(lights_.begin(), lights_.end(),
                           [](const auto& light) { return light.second.upAt; });
    }

    // How brightly a key or button is lit, from 0 to 1.
    float Glow(uint16_t slot, double now) const {
        const auto it = lights_.find(slot);
        if (it == lights_.end()) {
            return 0;
        }
        const double upAt = it->second.upAt;
        if (!upAt || now < upAt) {
            return 1;
        }
        return std::max(0.f, 1 - static_cast<float>((now - upAt) / kLightFadeMs));
    }

  private:
    struct Light {
        double upAt = 0;  // When it starts to fade. 0 while the key is down.
        double downAt = 0;
    };

    // A key that's a tool in the app in front, such as H for Hand, but that
    // could turn out to be the first letter of a word.
    struct Maybe {
        uint32_t row = 0;  // 0 when there's no such key.
        Combo combo;
        double at = 0;
        std::vector<std::wstring> typed;
        std::optional<Row> before;  // The row, if it was there already.
    };

    bool IsTyping(bool inTextBox, double now) const {
        return inTextBox || now - lastTypedAt_ < kTypingMs;
    }

    uint8_t Mods() const {
        uint8_t mods = 0;
        for (uint16_t vk : mods_) {
            mods |= ModifierOf(vk);
        }
        return mods;
    }

    bool HoldPending() const {
        return !mods_.empty() && !gestureUsed_ && !holdRow_ && Mods() != kShift;
    }

    Row* Find(uint32_t id) {
        for (Row& row : rows_) {
            if (id && row.id == id) {
                return &row;
            }
        }
        return nullptr;
    }

    uint32_t Push(Row row) {
        row.id = ++lastId_;
        rows_.push_back(std::move(row));
        while (rows_.size() > options.maxRows) {
            rows_.erase(rows_.begin());
        }
        revision_++;
        return lastId_;
    }

    void Fill(Row& row,
              Combo combo,
              const std::wstring& label,
              double now,
              bool typing = false) {
        row.kind = RowKind::Shortcut;
        row.combo = combo;
        row.first = {};
        row.count = 1;
        row.held = false;
        row.pressedAt = now;
        row.expiresAt = now + options.lingerMs;
        row.caption = names_.Find(combo, {}, typing);
        row.caps.clear();
        constexpr std::pair<uint8_t, const wchar_t*> kOrder[] = {
            {kCtrl, L"Ctrl"}, {kWin, L"Win"}, {kAlt, L"Alt"}, {kShift, L"Shift"}};
        for (const auto& [mod, name] : kOrder) {
            if (combo.mods & mod) {
                row.caps.push_back({CapKind::Key, name});
            }
        }
        if (IsMouse(combo.code)) {
            row.caps.push_back(
                {CapKind::Mouse, FixedName(combo.code), combo.code});
        } else if (combo.code) {
            row.caps.push_back({CapKind::Key, label});
        }
        revision_++;
    }

    // Whether a key press finishes the shortcut that a row shows. After one such
    // as Ctrl+K in Visual Studio Code, the next key always does. For a double
    // press, such as Shift, Shift, the app has to know it.
    bool TakesStep(const Row& row, Combo combo, double now) const {
        if (row.kind != RowKind::Shortcut || row.first != Combo{} ||
            IsMouse(combo.code)) {
            return false;
        }
        const double since = now - row.pressedAt;
        const bool known = names_.Has(combo, row.combo);
        if (!row.combo.code || !(row.combo.mods & kCommandMods)) {
            return known && row.count == 1 && since < kQuickMs;
        }
        return combo.code && since < kStepMs && names_.StartsPair(row.combo) &&
               (known || combo != row.combo);
    }

    void AddStep(Row& row, Combo combo, const std::wstring& label, double now) {
        const Combo first = row.combo;
        const std::vector<Cap> caps = std::move(row.caps);
        Fill(row, combo, label, now);
        row.first = first;
        row.caption = names_.Find(combo, first);
        row.caps.front().newStep = true;
        row.caps.insert(row.caps.begin(), caps.begin(), caps.end());
    }

    // Returns the id of the row that shows the shortcut.
    uint32_t AddShortcut(Combo combo,
                         const std::wstring& label,
                         bool countable,
                         double now,
                         bool typing = false) {
        gestureUsed_ = true;
        // Held modifiers that are on screen turn into the shortcut, unless it
        // belongs to the row before them.
        Row* held = Find(holdRow_);
        holdRow_ = 0;
        Row* last = nullptr;
        if (held) {
            last = held == rows_.data() ? nullptr : held - 1;
        } else if (!rows_.empty()) {
            last = &rows_.back();
        }
        const bool step = last && TakesStep(*last, combo, now);
        const bool again = last && last->kind == RowKind::Shortcut &&
                           last->combo == combo && last->first == Combo{} &&
                           last->caption == names_.Find(combo, {}, typing);
        if (held) {
            if (!step && !again) {
                Fill(*held, combo, label, now, typing);
                return held->id;
            }
            rows_.erase(rows_.begin() + (held - rows_.data()));
        }
        if (step) {
            AddStep(*last, combo, label, now);
            return last->id;
        }
        if (again) {
            if (countable && options.countRepeats) {
                last->count++;
            }
            last->pressedAt = now;
            last->expiresAt = now + options.lingerMs;
            revision_++;
            return last->id;
        }
        Row row;
        Fill(row, combo, label, now, typing);
        return Push(std::move(row));
    }

    // A key that types a character: the second step of a shortcut, a tool in the
    // app in front, or just typing.
    void AddCharacter(Combo combo,
                      uint16_t slot,
                      const std::wstring& label,
                      const std::wstring& typed,
                      bool inTextBox,
                      double now) {
        const Row* last = rows_.empty() ? nullptr : &rows_.back();
        if (last && last->combo.mods & kCommandMods &&
            TakesStep(*last, combo, now)) {
            maybe_ = {};
            Press(slot, now);
            AddShortcut(combo, label, true, now);
            return;
        }
        const bool quick = maybe_.row && now - maybe_.at < kQuickMs;
        if (quick && combo != maybe_.combo) {
            Demote(now);  // Two different letters in a row are a word.
        }
        if (IsTyping(inTextBox, now) || !names_.IsTool(combo)) {
            maybe_ = {};
            lastTypedAt_ = now;
            Withhold();
            if (!options.shortcutsOnly) {
                Press(slot, now);
                AddTyped(typed, now);
            }
            return;
        }
        if (!quick) {
            maybe_ = {};
            maybe_.combo = combo;
            if (last && last->kind == RowKind::Shortcut &&
                last->combo == combo && last->first == Combo{}) {
                maybe_.before = *last;
            }
        }
        maybe_.at = now;
        maybe_.typed.push_back(typed);
        Press(slot, now);
        maybe_.row = AddShortcut(combo, label, true, now);
    }

    // The last key looked like a tool, but it was the start of a word.
    void Demote(double now) {
        const Maybe maybe = std::exchange(maybe_, {});
        lastTypedAt_ = now;
        Row* row = Find(maybe.row);
        if (!row) {
            return;
        }
        revision_++;
        if (maybe.before) {
            *row = *maybe.before;
        } else if (options.shortcutsOnly) {
            rows_.erase(rows_.begin() + (row - rows_.data()));
        } else {
            row->kind = RowKind::Typing;
            row->combo = row->first = {};
            row->count = 1;
            row->caption.clear();
            row->caps.clear();
        }
        if (!options.shortcutsOnly) {
            for (const std::wstring& typed : maybe.typed) {
                AddTyped(typed, now);
            }
        }
    }

    void AddTyped(const std::wstring& typed, double now) {
        Cap cap{CapKind::Key, typed == L" " ? L"\u2423" : typed};
        if (rows_.empty() || rows_.back().kind != RowKind::Typing) {
            Row row;
            row.kind = RowKind::Typing;
            Push(std::move(row));
        }
        Row& row = rows_.back();
        row.caps.push_back(std::move(cap));
        if (row.caps.size() > kMaxTyped) {
            row.caps.erase(row.caps.begin());
        }
        row.pressedAt = now;
        row.expiresAt = now + options.lingerMs;
        revision_++;
    }

    void Press(uint16_t slot, double now) {
        lights_[slot] = {0, now};
        revision_++;
    }

    void Release(uint16_t slot, double now) {
        const auto it = lights_.find(slot);
        if (it != lights_.end() && !it->second.upAt) {
            // Quick taps stay lit long enough to be seen.
            it->second.upAt = std::max(now, it->second.downAt + kMinLightMs);
            revision_++;
        }
    }

    const ShortcutNames& names_;
    std::vector<Row> rows_;  // Oldest first.
    std::unordered_map<uint16_t, Light> lights_;
    std::vector<uint16_t> mods_;  // Modifiers that are down.
    bool gestureUsed_ = false;    // They were used with another key or a click.
    double gestureStart_ = 0;
    uint32_t holdRow_ = 0;  // The row that shows modifiers being held.
    uint16_t lastClick_ = 0;
    double lastClickAt_ = 0;
    POINT lastPoint_{};
    int streak_ = 1;
    Maybe maybe_;
    double lastTypedAt_ = -kNever;
    uint32_t lastId_ = 0;
    uint32_t revision_ = 1;
};

////////////////////////////////////////////////////////////////////////////////
// Holding back keys that could be part of a password
////////////////////////////////////////////////////////////////////////////////

struct InputEvent {
    enum class Type : uint8_t {
        KeyDown,
        KeyUp,
        MouseDown,
        MouseUp,
        Scroll,
        Withhold
    };
    Type type = Type::KeyDown;
    uint16_t code = 0;  // Key code or MouseCode.
    uint16_t slot = 0;
    bool repeat = false;
    std::wstring label;
    std::wstring typed;
    POINT point{};
};

// Where the keyboard focus is.
enum class Focus : uint8_t { Elsewhere, TextBox, Password };

// Every key that could belong to a password waits here until the password check
// has looked at where the keyboard focus is. The check runs after the key press,
// so there's no moment in which a new password box is still treated as an
// ordinary one. Everything else waits its turn behind those keys.
class InputGate {
  public:
    // With no answer after this long, a key counts as part of a password.
    static constexpr double kPatienceMs = 550;

    // How long an app may take to move the focus after a click or a key such as
    // Tab. A check before that could still find the box that was left.
    static constexpr double kSettleMs = 150;

    // Starts a check that must not look before the given time. Its result comes
    // back through Answer with this number.
    std::function<void(uint32_t, double)> startCheck;

    void Push(InputEvent event, bool couldBeSecret, double now) {
        const bool check = couldBeSecret && startCheck;
        waiting_.push_back(
            {std::move(event), check,
             check ? std::nullopt : std::optional(Focus::Elsewhere), ++sequence_,
             place_, now});
        if (check) {
            startCheck(sequence_, movedAt_ + kSettleMs);
        }
    }

    // The focus may be somewhere else from now on. A check that hasn't answered
    // yet might look at the new place, so its answer no longer counts.
    void FocusMoved(double now) {
        place_++;
        movedAt_ = now;
    }

    void Answer(uint32_t upTo, Focus focus) {
        for (Waiting& waiting : waiting_) {
            if (!waiting.focus && waiting.sequence <= upTo) {
                waiting.focus = focus;
            }
        }
    }

    void Flush(KeyFeed& feed, double now) {
        while (!waiting_.empty()) {
            Waiting& next = waiting_.front();
            if (!next.focus) {
                if (now - next.at < kPatienceMs) {
                    return;
                }
                next.focus = Focus::Password;
            }
            Pass(next, feed, now);
            waiting_.pop_front();
        }
    }

    double NextChange() const {
        return waiting_.empty() ? kNever : waiting_.front().at + kPatienceMs;
    }

    void Clear() {
        waiting_.clear();
        shown_.clear();
        place_++;
    }

  private:
    struct Waiting {
        InputEvent event;
        bool checked;
        std::optional<Focus> focus;  // Empty until the check has answered.
        uint32_t sequence;
        uint32_t place;
        double at;
    };

    void Pass(const Waiting& waiting, KeyFeed& feed, double now) {
        const InputEvent& event = waiting.event;
        switch (event.type) {
            case InputEvent::Type::KeyDown:
                if (waiting.focus == Focus::Password ||
                    (waiting.checked && waiting.place != place_)) {
                    if (ModifierOf(event.code)) {
                        feed.HoldQuietly(event.code);
                    } else if (waiting.focus == Focus::Password &&
                               !event.typed.empty()) {
                        feed.HideTyping(now);
                    } else {
                        feed.Withhold();
                    }
                    return;
                }
                // Repeats of a key show only if its first press did.
                if (event.repeat && !shown_.contains(event.slot)) {
                    return;
                }
                shown_.insert(event.slot);
                feed.KeyDown(event.code, event.slot, event.label, event.typed,
                             waiting.focus == Focus::TextBox, event.repeat, now);
                break;
            case InputEvent::Type::KeyUp:
                shown_.erase(event.slot);
                feed.KeyUp(event.code, event.slot, now);
                break;
            case InputEvent::Type::MouseDown:
                feed.MouseDown(event.code, event.point, now);
                break;
            case InputEvent::Type::MouseUp:
                feed.MouseUp(event.code, event.point, now);
                break;
            case InputEvent::Type::Scroll:
                feed.Scroll(event.code, now);
                break;
            case InputEvent::Type::Withhold:
                feed.Withhold();
                break;
        }
    }

    std::deque<Waiting> waiting_;
    std::unordered_set<uint16_t> shown_;
    uint32_t sequence_ = 0;
    uint32_t place_ = 0;  // Goes up whenever the focus may have moved.
    double movedAt_ = -kNever;
};

// Whether a key press could give away part of a password. Shortcuts can't, and
// neither can the keys that leave a password box.
bool CouldBeSecret(uint16_t vk, const std::wstring& typed, uint8_t mods) {
    if (!typed.empty()) {
        return true;
    }
    if (mods & (kCtrl | kAlt | kWin)) {
        return false;
    }
    switch (vk) {
        case VK_LCONTROL:
        case VK_RCONTROL:
        case VK_LMENU:
        case VK_LWIN:
        case VK_RWIN:
        case VK_TAB:
        case VK_RETURN:
        case VK_ESCAPE:
        case VK_SNAPSHOT:
            return false;
    }
    return vk < VK_F1 || vk > VK_F24;
}

// Whether a key press can move the keyboard focus somewhere else.
bool CouldMoveFocus(uint16_t vk, const std::wstring& typed, uint8_t mods) {
    if (!typed.empty() || ModifierOf(vk)) {
        return false;
    }
    if (mods & (kCtrl | kAlt | kWin)) {
        return true;
    }
    return vk == VK_TAB || vk == VK_RETURN || vk == VK_ESCAPE ||
           (vk >= VK_F1 && vk <= VK_F24);
}

// Looks at where the keyboard focus is, on a thread of its own because the app
// in front has to answer and may be slow.
class PasswordCheck {
  public:
    PasswordCheck(HWND window, UINT message)
        : window_(window), message_(message) {
        wake_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        thread_ = CreateThread(
            nullptr, 0,
            [](void* self) WINAPI -> DWORD {
                static_cast<PasswordCheck*>(self)->Run();
                return 0;
            },
            this, 0, nullptr);
    }

    // Returns false if the thread is stuck in another app, in which case this
    // object has to stay alive.
    bool Stop() {
        stop_ = true;
        SetEvent(wake_);
        if (thread_ && WaitForSingleObject(thread_, 1500) != WAIT_OBJECT_0) {
            return false;
        }
        CloseHandle(thread_);
        CloseHandle(wake_);
        return true;
    }

    void Start(uint32_t sequence, double notBefore) {
        notBefore_ = notBefore;
        asked_ = sequence;
        SetEvent(wake_);
    }

    // A text box of Windows itself can be checked without asking the app.
    static std::optional<Focus> ClassicBox(HWND focus) {
        wchar_t name[64];
        const int length = GetClassNameW(focus, name, ARRAYSIZE(name));
        const std::wstring lower = Lower({name, static_cast<size_t>(length)});
        if (lower.find(L"edit") == lower.npos) {
            return std::nullopt;
        }
        if (GetWindowLongW(focus, GWL_STYLE) & ES_PASSWORD) {
            return Focus::Password;
        }
        return lower == L"edit" ? std::optional(Focus::TextBox) : std::nullopt;
    }

  private:
    void Run() {
        const HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        {
            com_ptr<IUIAutomation> automation;
            com_ptr<IUIAutomationCacheRequest> request;
            Connect(automation, request);
            while (WaitForSingleObject(wake_, INFINITE) == WAIT_OBJECT_0 &&
                   !stop_) {
                // Read the number first: the answer covers every key pressed
                // before the check starts. A newer key may need a longer wait.
                uint32_t sequence = asked_;
                for (double wait; (wait = notBefore_ - NowMs()) > 0 && !stop_;
                     sequence = asked_) {
                    Sleep(static_cast<DWORD>(std::ceil(wait)));
                }
                const Focus focus = FindFocus(automation.get(), request.get());
                PostMessageW(window_, message_, sequence,
                             static_cast<LPARAM>(focus));
            }
        }
        if (SUCCEEDED(hr)) {
            CoUninitialize();
        }
    }

    static void Connect(com_ptr<IUIAutomation>& automation,
                        com_ptr<IUIAutomationCacheRequest>& request) {
        constexpr CLSID kAutomation8 = {
            0xE22AD333, 0xB25F, 0x460C, {0x83, 0xD0, 0x05, 0x81, 0x10, 0x73, 0x95, 0xC9}};
        if (FAILED(CoCreateInstance(kAutomation8, nullptr, CLSCTX_INPROC_SERVER,
                                    __uuidof(IUIAutomation),
                                    automation.put_void()))) {
            return;
        }
        if (const auto limits = automation.try_as<IUIAutomation2>()) {
            limits->put_ConnectionTimeout(500);
            limits->put_TransactionTimeout(500);
        }
        if (SUCCEEDED(automation->CreateCacheRequest(request.put()))) {
            request->AddProperty(UIA_IsPasswordPropertyId);
            request->AddProperty(UIA_ControlTypePropertyId);
            request->put_AutomationElementMode(AutomationElementMode_None);
        }
    }

    // When in doubt, it's a password box.
    Focus FindFocus(IUIAutomation* automation,
                    IUIAutomationCacheRequest* request) {
        const HWND front = GetForegroundWindow();
        GUITHREADINFO info{sizeof(info)};
        if (front && GetGUIThreadInfo(GetWindowThreadProcessId(front, nullptr),
                                      &info)) {
            if (const std::optional<Focus> box = ClassicBox(info.hwndFocus)) {
                return *box;
            }
        }
        if (!automation || !request) {
            return Focus::Password;
        }
        com_ptr<IUIAutomationElement> element;
        for (int attempt = 0; attempt < 2 && !element; attempt++) {
            if (attempt) {
                Sleep(20);
            }
            automation->GetFocusedElementBuildCache(request, element.put());
        }
        BOOL password = TRUE;
        CONTROLTYPEID type = 0;
        if (!element || FAILED(element->get_CachedIsPassword(&password)) ||
            FAILED(element->get_CachedControlType(&type)) || password) {
            return Focus::Password;
        }
        if (type == UIA_EditControlTypeId || type == UIA_ComboBoxControlTypeId) {
            return Focus::TextBox;
        }
        return BrowserIsWarmingUp(front) ? Focus::Password : Focus::Elsewhere;
    }

    // Browsers, and apps built on one, start describing their pages to other
    // programs only after the first question, and need a moment for it. Until
    // then a password box can look like a plain page.
    bool BrowserIsWarmingUp(HWND front) {
        wchar_t name[64];
        const int length = GetClassNameW(front, name, ARRAYSIZE(name));
        const std::wstring_view view(name, length);
        if (!view.starts_with(L"Chrome_WidgetWin") &&
            !view.starts_with(L"Mozilla")) {
            return false;
        }
        constexpr double kWarmUpMs = 1500;
        const double now = NowMs();
        const auto [it, first] = firstAsked_.try_emplace(front, now);
        return first || now - it->second < kWarmUpMs;
    }

    HWND window_;
    UINT message_;
    HANDLE wake_ = nullptr;
    HANDLE thread_ = nullptr;
    std::atomic<uint32_t> asked_ = 0;
    std::atomic<double> notBefore_ = 0;  // Set before asked_.
    std::atomic<bool> stop_ = false;
    std::unordered_map<HWND, double> firstAsked_;
};

////////////////////////////////////////////////////////////////////////////////
// Settings
////////////////////////////////////////////////////////////////////////////////

struct Settings {
    bool wholeKeyboard = false;
    std::wstring theme;
    bool shortcutsOnly = false;
    bool actionNames = true;
    bool repeatCounter = true;
    bool mouseClicks = true;
    bool clickRipples = true;
    std::wstring monitor;
    std::wstring switchHotkey;
    std::wstring pauseHotkey;
    std::wstring position;
    int cornerSize = 100;
    int hideAfter = 2500;
    int lines = 3;
    std::wstring shape;
    int keyboardSize = 100;
    std::wstring accentColor;
    std::wstring textColor;
    std::wstring keyColor;
    std::wstring panelColor;
    std::wstring font;
    bool hidePasswords = true;
    std::vector<std::wstring> hiddenApps;  // Lower case exe names.
    bool showInjected = false;
    std::vector<std::wstring> ownNames;
};

std::wstring ReadText(PCWSTR name, int index = 0) {
    PCWSTR raw = Wh_GetStringSetting(name, index);
    std::wstring text(Trim(raw));
    Wh_FreeStringSetting(raw);
    return text;
}

std::vector<std::wstring> ReadList(PCWSTR name) {
    std::vector<std::wstring> list;
    constexpr int kMaxItems = 200;
    for (int i = 0; i < kMaxItems; i++) {
        std::wstring item = ReadText(name, i);
        if (item.empty()) {
            break;
        }
        list.push_back(std::move(item));
    }
    return list;
}

std::wstring NormalizeExe(std::wstring_view name) {
    std::wstring exe = Lower(Trim(name));
    if (!exe.empty() && !exe.ends_with(L".exe")) {
        exe += L".exe";
    }
    return exe;
}

Settings LoadSettings() {
    Settings s;
    s.wholeKeyboard = ReadText(L"display") == L"keyboard";
    s.theme = ReadText(L"theme");
    s.shortcutsOnly = Wh_GetIntSetting(L"shortcutsOnly");
    s.actionNames = Wh_GetIntSetting(L"actionNames");
    s.repeatCounter = Wh_GetIntSetting(L"repeatCounter");
    s.mouseClicks = Wh_GetIntSetting(L"mouseClicks");
    s.clickRipples = Wh_GetIntSetting(L"clickRipples");
    s.monitor = ReadText(L"monitor");
    s.switchHotkey = ReadText(L"hotkeys.switchDisplay");
    s.pauseHotkey = ReadText(L"hotkeys.pause");
    s.position = ReadText(L"corner.position");
    s.cornerSize = std::clamp(Wh_GetIntSetting(L"corner.size"), 50, 300);
    s.hideAfter = std::clamp(Wh_GetIntSetting(L"corner.hideAfter"), 500, 20000);
    s.lines = std::clamp(Wh_GetIntSetting(L"corner.lines"), 1, 6);
    s.shape = ReadText(L"keyboard.shape");
    s.keyboardSize = std::clamp(Wh_GetIntSetting(L"keyboard.size"), 60, 200);
    s.accentColor = ReadText(L"colors.accent");
    s.textColor = ReadText(L"colors.text");
    s.keyColor = ReadText(L"colors.key");
    s.panelColor = ReadText(L"colors.panel");
    s.font = ReadText(L"colors.font");
    s.hidePasswords = Wh_GetIntSetting(L"privacy.hidePasswords");
    for (const std::wstring& app : ReadList(L"privacy.hideInApps[%d]")) {
        s.hiddenApps.push_back(NormalizeExe(app));
    }
    s.showInjected = Wh_GetIntSetting(L"privacy.showInjected");
    s.ownNames = ReadList(L"shortcutNames[%d]");
    return s;
}

////////////////////////////////////////////////////////////////////////////////
// Themes. Colors are 0xAARRGGBB.
////////////////////////////////////////////////////////////////////////////////

struct Theme {
    const wchar_t* id;
    bool blur;         // Blurs what's behind the panel.
    uint32_t tint;     // Panel color over the blur.
    uint32_t solid;    // Panel color when there's no blur.
    uint32_t edge;     // Panel outline at the top and at the bottom.
    uint32_t edgeLow;
    uint32_t key;
    uint32_t keyEdge;
    uint32_t text;
    uint32_t caption;
    uint32_t accent;    // Keys that are being pressed.
    uint32_t onAccent;  // Text on those keys.
};

constexpr Theme kThemes[] = {
    {L"glass", true, 0x9910131A, 0xE6161A22, 0x73FFFFFF, 0x1FFFFFFF, 0x66000000,
     0x40FFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFF4CC2FF, 0xFF00131F},
    {L"frost", true, 0xA6F2F5FA, 0xF2F2F5FA, 0xE6FFFFFF, 0x66FFFFFF, 0xB3FFFFFF,
     0x2E000000, 0xFF10141B, 0xFF10141B, 0xFF005FB8, 0xFFFFFFFF},
    {L"midnight", false, 0xF20F1117, 0xF20F1117, 0x2EFFFFFF, 0x14FFFFFF,
     0xFF232733, 0xFF3A4050, 0xFFF2F4F8, 0xFFC3CAD8, 0xFF8AA8FF, 0xFF0A0F24},
    {L"paper", false, 0xFAFFFFFF, 0xFAFFFFFF, 0x1F000000, 0x33000000,
     0xFFF0F2F6, 0xFFCDD3DD, 0xFF1A1E26, 0xFF434A58, 0xFFC2410C, 0xFFFFFFFF},
    {L"neon", false, 0xEB0A0618, 0xEB0A0618, 0xFFFF2BD6, 0xFF22E6FF, 0xFF1B1036,
     0xFF7A45FF, 0xFFA6F7FF, 0xFFFFA8EE, 0xFFFF4FDC, 0xFF1A0016},
    {L"contrast", false, 0xFF000000, 0xFF000000, 0xFFFFFFFF, 0xFFFFFFFF,
     0xFF000000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFF00, 0xFFFFFF00, 0xFF000000},
};

float Luminance(uint32_t color) {
    const auto channel = [&](int shift) {
        const float value = (color >> shift & 0xFF) / 255.f;
        return value <= 0.03928f ? value / 12.92f
                                 : std::pow((value + 0.055f) / 1.055f, 2.4f);
    };
    return 0.2126f * channel(16) + 0.7152f * channel(8) + 0.0722f * channel(0);
}

Theme MakeTheme(const Settings& settings) {
    Theme theme = kThemes[0];
    for (const Theme& candidate : kThemes) {
        if (settings.theme == candidate.id) {
            theme = candidate;
        }
    }
    if (const auto color = ParseColor(settings.accentColor)) {
        theme.accent = *color;
        theme.onAccent = Luminance(*color) > 0.18f ? 0xFF000000 : 0xFFFFFFFF;
    }
    if (const auto color = ParseColor(settings.textColor)) {
        theme.text = *color;
        theme.caption = *color;
    }
    if (const auto color = ParseColor(settings.keyColor, theme.key >> 24)) {
        theme.key = *color;
    }
    if (const auto color = ParseColor(settings.panelColor, theme.tint >> 24)) {
        theme.tint = *color;
    }
    if (const auto color = ParseColor(settings.panelColor, theme.solid >> 24)) {
        theme.solid = *color;
    }
    return theme;
}

////////////////////////////////////////////////////////////////////////////////
// Drawing
////////////////////////////////////////////////////////////////////////////////

// A rounded area with glass behind it.
struct Pane {
    D2D1_RECT_F rect;
    float radius;
    float alpha;
};

D2D1_RECT_F Grow(const D2D1_RECT_F& rect, float by) {
    return {rect.left - by, rect.top - by, rect.right + by, rect.bottom + by};
}

class Painter {
  public:
    Painter(com_ptr<IDWriteFactory> dwrite,
            const Theme& theme,
            const std::wstring& font,
            bool blur)
        : theme_(theme), blur_(blur), dwrite_(std::move(dwrite)) {
        com_ptr<IDWriteFontCollection> fonts;
        winrt::check_hresult(
            dwrite_->GetSystemFontCollection(fonts.put(), FALSE));
        for (const std::wstring& name :
             {font, std::wstring(L"Segoe UI Variable Text"),
              std::wstring(L"Segoe UI")}) {
            UINT32 index;
            BOOL exists = FALSE;
            if (!name.empty() &&
                SUCCEEDED(fonts->FindFamilyName(name.c_str(), &index, &exists)) &&
                exists) {
                font_ = name;
                break;
            }
        }
    }

    const Theme& theme() const { return theme_; }

    // Call this first in every frame.
    void Begin(ID2D1DeviceContext* dc) {
        dc_ = dc;
        brush_ = nullptr;
        winrt::check_hresult(
            dc->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0), brush_.put()));
        dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    }

    float TextWidth(const std::wstring& text, float size, bool bold = true) {
        com_ptr<IDWriteTextLayout> layout;
        winrt::check_hresult(dwrite_->CreateTextLayout(
            text.c_str(), static_cast<UINT32>(text.size()),
            Format(size, bold), 10000, 1000, layout.put()));
        DWRITE_TEXT_METRICS metrics;
        winrt::check_hresult(layout->GetMetrics(&metrics));
        return std::ceil(metrics.widthIncludingTrailingWhitespace);
    }

    // Draws text in the middle of an area.
    void Text(const std::wstring& text,
              const D2D1_RECT_F& rect,
              float size,
              uint32_t color,
              float alpha,
              bool bold = true) {
        dc_->DrawText(text.c_str(), static_cast<UINT32>(text.size()),
                      Format(size, bold), rect, Brush(color, alpha));
    }

    void Panel(const Pane& pane) {
        const float hair = std::max(1.f, pane.radius / 14);
        // A soft shadow around it, so that it stands out on any background.
        for (int i = 1; i <= 6; i++) {
            const float grow = (i - 0.5f) * hair * 1.4f;
            dc_->DrawRoundedRectangle(
                Round(Grow(pane.rect, grow), pane.radius + grow),
                Brush(0xFF000000, pane.alpha * 0.075f * (7 - i) / 6),
                hair * 1.4f);
        }
        const D2D1_ROUNDED_RECT shape = Round(pane.rect, pane.radius);
        dc_->FillRoundedRectangle(
            shape, Brush(blur_ ? theme_.tint : theme_.solid, pane.alpha));
        if (theme_.blur) {
            const float middle = (pane.rect.top + pane.rect.bottom) / 2;
            const auto sheen = Gradient(0x17FFFFFF, 0x00FFFFFF, pane.rect.top,
                                        middle, pane.alpha);
            dc_->FillRoundedRectangle(shape, sheen.get());
        }
        const auto edge = Gradient(theme_.edge, theme_.edgeLow, pane.rect.top,
                                   pane.rect.bottom, pane.alpha);
        dc_->DrawRoundedRectangle(
            Round(Grow(pane.rect, -hair / 2), pane.radius - hair / 2),
            edge.get(), hair);
    }

    // `lit` goes from 0 for a resting key to 1 for a pressed one.
    void KeyCap(const D2D1_RECT_F& rect,
                const std::wstring& text,
                float size,
                float lit,
                float alpha) {
        const float side =
            std::min(rect.right - rect.left, rect.bottom - rect.top);
        const float hair = std::max(1.f, side / 32);
        const float radius = side * 0.22f;
        if (lit < 1) {
            dc_->FillRoundedRectangle(Round(rect, radius),
                                      Brush(theme_.key, alpha * (1 - lit)));
            dc_->DrawRoundedRectangle(
                Round(Grow(rect, -hair / 2), radius - hair / 2),
                Brush(theme_.keyEdge, alpha * (1 - lit)), hair);
        }
        if (lit > 0) {
            dc_->FillRoundedRectangle(Round(rect, radius),
                                      Brush(theme_.accent, alpha * lit));
        }
        const uint32_t color = Mix(theme_.text, theme_.onAccent, lit);
        if (text != L"Win") {
            Text(text, rect, size, color, alpha);
            return;
        }
        // The Windows key gets its logo, with the name if there's room.
        const float logo = size * 0.92f;
        const float gap = size * 0.45f;
        const float label = TextWidth(text, size);
        const bool named =
            rect.right - rect.left >= logo + gap + label + size * 0.8f;
        const float width = named ? logo + gap + label : logo;
        const float left = (rect.left + rect.right - width) / 2;
        const float top = (rect.top + rect.bottom - logo) / 2;
        const float pane = logo * 0.46f;
        for (int i = 0; i < 4; i++) {
            const float x = left + (i % 2 ? logo - pane : 0);
            const float y = top + (i / 2 ? logo - pane : 0);
            dc_->FillRectangle(D2D1::RectF(x, y, x + pane, y + pane),
                               Brush(color, alpha));
        }
        if (named) {
            Text(text,
                 D2D1::RectF(left + logo + gap, rect.top,
                             left + logo + gap + label, rect.bottom),
                 size, color, alpha);
        }
    }

    // `glow` tells how brightly a button is lit.
    template <typename Glow>
    void Mouse(const D2D1_RECT_F& rect, const Glow& glow, float alpha) {
        const float width = rect.right - rect.left;
        const float height = rect.bottom - rect.top;
        const float line = std::max(1.f, width * 0.055f);
        const float middle = (rect.left + rect.right) / 2;
        const float split = rect.top + height * 0.42f;
        const D2D1_ROUNDED_RECT body = Round(rect, width * 0.46f);

        const auto side = [&](float at, uint16_t button) {
            const D2D1_RECT_F bump =
                D2D1::RectF(rect.left - line * 1.6f, rect.top + height * at,
                            rect.left + line, rect.top + height * (at + 0.13f));
            dc_->FillRoundedRectangle(Round(bump, line),
                                      Brush(theme_.text, alpha * 0.55f));
            dc_->FillRoundedRectangle(Round(bump, line),
                                      Brush(theme_.accent, alpha * glow(button)));
        };
        side(0.46f, kForwardClick);
        side(0.63f, kBackClick);

        dc_->FillRoundedRectangle(body, Brush(theme_.key, alpha));
        const auto half = [&](float left, float right, float lit) {
            if (lit <= 0) {
                return;
            }
            dc_->PushAxisAlignedClip(
                D2D1::RectF(left, rect.top - 1, right, split),
                D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            dc_->FillRoundedRectangle(body, Brush(theme_.accent, alpha * lit));
            dc_->PopAxisAlignedClip();
        };
        half(rect.left - 1, middle, glow(kLeftClick));
        half(middle, rect.right + 1, glow(kRightClick));

        ID2D1SolidColorBrush* outline = Brush(theme_.text, alpha * 0.8f);
        dc_->DrawRoundedRectangle(body, outline, line);
        dc_->DrawLine({rect.left, split}, {rect.right, split}, outline, line);
        dc_->DrawLine({middle, rect.top}, {middle, split}, outline, line);

        const float up = glow(kScrollUp);
        const float down = glow(kScrollDown);
        const float wheel = std::max({glow(kMiddleClick), up, down});
        const D2D1_RECT_F wheelRect = D2D1::RectF(
            middle - width * 0.1f, rect.top + height * 0.12f,
            middle + width * 0.1f, rect.top + height * 0.31f);
        dc_->FillRoundedRectangle(
            Round(Grow(wheelRect, line), width * 0.1f + line),
            Brush(theme_.solid | 0xFF000000, alpha));
        dc_->FillRoundedRectangle(
            Round(wheelRect, width * 0.1f),
            Brush(Mix(theme_.text, theme_.accent, wheel), alpha));

        if (up > 0 || down > 0) {
            const D2D1_RECT_F palm =
                D2D1::RectF(rect.left, split, rect.right, rect.bottom);
            Text(up >= down ? L"\u2191" : L"\u2193", palm, height * 0.24f,
                 theme_.text, alpha * std::max(up, down));
        }
    }

    void Lock(const D2D1_RECT_F& rect, float alpha) {
        const float width = rect.right - rect.left;
        const float height = rect.bottom - rect.top;
        const float line = std::max(1.f, width * 0.13f);
        const float top = rect.top + height * 0.44f;
        dc_->PushAxisAlignedClip(
            D2D1::RectF(rect.left, rect.top - 1, rect.right, top),
            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        dc_->DrawRoundedRectangle(
            Round(D2D1::RectF(rect.left + width * 0.22f, rect.top + line / 2,
                              rect.right - width * 0.22f, rect.bottom),
                  width * 0.28f),
            Brush(theme_.text, alpha), line);
        dc_->PopAxisAlignedClip();
        dc_->FillRoundedRectangle(
            Round(D2D1::RectF(rect.left, top, rect.right, rect.bottom),
                  width * 0.14f),
            Brush(theme_.text, alpha));
    }

    void Dot(D2D1_POINT_2F center, float radius, float alpha) {
        dc_->FillEllipse(D2D1::Ellipse(center, radius, radius),
                         Brush(theme_.accent, alpha));
    }

    static uint32_t Mix(uint32_t from, uint32_t to, float amount) {
        uint32_t result = 0;
        for (int shift = 0; shift < 32; shift += 8) {
            const float a = static_cast<float>(from >> shift & 0xFF);
            const float b = static_cast<float>(to >> shift & 0xFF);
            result |= static_cast<uint32_t>(std::lround(a + (b - a) * amount))
                      << shift;
        }
        return result;
    }

  private:
    static D2D1_ROUNDED_RECT Round(const D2D1_RECT_F& rect, float radius) {
        return D2D1::RoundedRect(rect, radius, radius);
    }

    static D2D1_COLOR_F Color(uint32_t argb) {
        return D2D1::ColorF(argb & 0xFFFFFF, (argb >> 24) / 255.f);
    }

    ID2D1SolidColorBrush* Brush(uint32_t color, float alpha) {
        brush_->SetColor(Color(color));
        brush_->SetOpacity(std::clamp(alpha, 0.f, 1.f));
        return brush_.get();
    }

    com_ptr<ID2D1LinearGradientBrush> Gradient(uint32_t from,
                                               uint32_t to,
                                               float top,
                                               float bottom,
                                               float alpha) {
        const D2D1_GRADIENT_STOP stops[] = {{0, Color(from)}, {1, Color(to)}};
        com_ptr<ID2D1GradientStopCollection> collection;
        winrt::check_hresult(dc_->CreateGradientStopCollection(
            stops, ARRAYSIZE(stops), D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP,
            collection.put()));
        com_ptr<ID2D1LinearGradientBrush> brush;
        winrt::check_hresult(dc_->CreateLinearGradientBrush(
            D2D1::LinearGradientBrushProperties({0, top}, {0, bottom}),
            D2D1::BrushProperties(alpha), collection.get(), brush.put()));
        return brush;
    }

    IDWriteTextFormat* Format(float size, bool bold) {
        for (const auto& [key, format] : formats_) {
            if (key.first == size && key.second == bold) {
                return format.get();
            }
        }
        com_ptr<IDWriteTextFormat> format;
        winrt::check_hresult(dwrite_->CreateTextFormat(
            font_.c_str(), nullptr,
            bold ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size, L"",
            format.put()));
        format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        formats_.push_back({{size, bold}, format});
        return formats_.back().second.get();
    }

    Theme theme_;
    bool blur_;
    std::wstring font_ = L"Segoe UI";
    com_ptr<IDWriteFactory> dwrite_;
    ID2D1DeviceContext* dc_ = nullptr;
    com_ptr<ID2D1SolidColorBrush> brush_;
    std::vector<std::pair<std::pair<float, bool>, com_ptr<IDWriteTextFormat>>>
        formats_;
};

// The keys of one row, side by side. All sizes follow from the key height.
class RowPainter {
  public:
    RowPainter(Painter& painter, const Row& row, float height)
        : painter_(painter), row_(row), height_(height) {
        for (const Cap& cap : row.caps) {
            widths_.push_back(CapWidth(cap));
            width_ += widths_.back();
        }
        gap_ = height * (row.kind == RowKind::Typing ? 0.12f : 0.58f);
        if (!row.caps.empty()) {
            width_ += gap_ * (row.caps.size() - 1);
        }
        if (row.count > 1) {
            count_ = L"\u00D7" + std::to_wstring(row.count);
            countWidth_ = painter.TextWidth(count_, height * 0.48f);
            width_ += height * 0.28f + countWidth_;
        }
    }

    float width() const { return width_; }

    void Draw(float x, float y, float alpha, double now) const {
        const float pulse = std::clamp(
            1 - static_cast<float>((now - row_.pressedAt) / KeyFeed::kPulseMs),
            0.f, 1.f);
        const uint32_t text = painter_.theme().text;
        for (size_t i = 0; i < row_.caps.size(); i++) {
            if (i && row_.kind == RowKind::Shortcut) {
                painter_.Text(row_.caps[i].newStep ? L"," : L"+",
                              D2D1::RectF(x, y, x + gap_, y + height_),
                              height_ * 0.44f, painter_.theme().caption, alpha,
                              false);
            }
            x += i ? gap_ : 0;
            const Cap& cap = row_.caps[i];
            const float right = x + widths_[i];
            switch (cap.kind) {
                case CapKind::Key:
                    painter_.KeyCap(D2D1::RectF(x, y, right, y + height_),
                                    cap.text, height_ * 0.44f,
                                    i + 1 == row_.caps.size() ? pulse : 0,
                                    alpha);
                    break;
                case CapKind::Mouse: {
                    const float icon = height_ * 0.66f;
                    const float left = x + height_ * 0.08f;
                    painter_.Mouse(
                        D2D1::RectF(left, y + height_ * 0.02f, left + icon,
                                    y + height_ * 0.98f),
                        [&](uint16_t button) {
                            return button == LitButton(cap.mouse) ? 1.f : 0.f;
                        },
                        alpha);
                    painter_.Text(cap.text,
                                  D2D1::RectF(left + icon + height_ * 0.2f, y,
                                              right, y + height_),
                                  height_ * 0.44f, text, alpha);
                    break;
                }
                case CapKind::Lock: {
                    const float icon = height_ * 0.4f;
                    const float left = x + height_ * 0.1f;
                    painter_.Lock(D2D1::RectF(left, y + height_ * 0.24f,
                                              left + icon, y + height_ * 0.74f),
                                  alpha);
                    painter_.Text(cap.text,
                                  D2D1::RectF(left + icon + height_ * 0.24f, y,
                                              right, y + height_),
                                  height_ * 0.42f, text, alpha);
                    break;
                }
                case CapKind::Label:
                    painter_.Text(cap.text,
                                  D2D1::RectF(x, y, right, y + height_),
                                  height_ * 0.44f, text, alpha);
                    break;
            }
            x = right;
        }
        if (row_.count > 1) {
            const float left = x + height_ * 0.28f;
            painter_.Text(
                count_, D2D1::RectF(left, y, left + countWidth_, y + height_),
                height_ * 0.48f, painter_.theme().caption, alpha);
        }
    }

  private:
    static uint16_t LitButton(uint16_t mouse) {
        switch (mouse) {
            case kDoubleClick:
            case kTripleClick:
            case kLeftDrag:
                return kLeftClick;
            case kRightDrag:
                return kRightClick;
            case kMiddleDrag:
            case kScrollLeft:
            case kScrollRight:
                return kMiddleClick;
        }
        return mouse;
    }

    float CapWidth(const Cap& cap) const {
        switch (cap.kind) {
            case CapKind::Key: {
                const float logo = cap.text == L"Win" ? height_ * 0.61f : 0;
                return std::max(height_,
                                painter_.TextWidth(cap.text, height_ * 0.44f) +
                                    logo + height_ * 0.62f);
            }
            case CapKind::Mouse:
                return height_ * 1.04f +
                       painter_.TextWidth(cap.text, height_ * 0.44f);
            case CapKind::Lock:
                return height_ * 0.84f +
                       painter_.TextWidth(cap.text, height_ * 0.42f);
            case CapKind::Label:
                return height_ * 0.2f +
                       painter_.TextWidth(cap.text, height_ * 0.44f);
        }
        return 0;
    }

    Painter& painter_;
    const Row& row_;
    float height_;
    float gap_ = 0;
    float width_ = 0;
    std::vector<float> widths_;
    std::wstring count_;
    float countWidth_ = 0;
};

// Corner keys: a stack of glass panels, with the newest nearest to the edge.
class CornerView {
  public:
    struct Style {
        bool top = false;
        int align = 1;  // -1 left, 0 center, 1 right.
        float scale = 1;
        bool animate = true;
        bool dot = true;
    };

    // Sizes in units of 1/96 inch, before scaling.
    static constexpr float kKeyHeight = 34;
    static constexpr float kPadding = 9;
    static constexpr float kCaption = 21;
    static constexpr float kGap = 8;
    static constexpr float kMargin = 14;  // Room for shadows.
    static constexpr float kDotSize = 14;
    static constexpr float kWidth = 760;

    static float HeightFor(size_t rows) {
        return rows * (kKeyHeight + 2 * kPadding + kCaption + kGap) + kDotSize +
               2 * kMargin;
    }

    // Draws a frame and lists the panels that need glass behind them. Returns
    // true while something is still moving.
    bool Draw(Painter& painter,
              const KeyFeed& feed,
              const Style& style,
              D2D1_SIZE_F size,
              double now,
              std::vector<Pane>& panes) {
        Sync(feed);
        const float elapsed =
            static_cast<float>(std::clamp(now - lastFrame_, 0.0, 50.0));
        lastFrame_ = now;
        const float s = style.scale;
        bool moving = false;

        if (style.dot) {
            const float radius = kDotSize * s / 2;
            const float x = Align(style, size.width, 2 * radius) + radius;
            const float y = kMargin * s + radius;
            const D2D1_POINT_2F center = {x, style.top ? y : size.height - y};
            const Pane pane = {{center.x - radius, center.y - radius,
                                center.x + radius, center.y + radius},
                               radius,
                               1};
            painter.Panel(pane);
            painter.Dot(center, radius * 0.45f, 1);
            panes.push_back(pane);
        }

        float target = (kMargin + kDotSize + kGap) * s;
        for (auto it = shown_.rbegin(); it != shown_.rend(); ++it) {
            Shown& shown = *it;
            const RowPainter keys(painter, shown.row, kKeyHeight * s);
            const bool captioned = !shown.row.caption.empty();
            const float captionWidth =
                captioned ? painter.TextWidth(shown.row.caption, 14 * s, false)
                          : 0;
            const float width =
                std::max(keys.width(), captionWidth) + 2 * kPadding * s;
            const float height =
                (kKeyHeight + 2 * kPadding + (captioned ? kCaption : 0)) * s;

            if (!shown.placed || !style.animate) {
                shown.offset = target;
                shown.placed = true;
            }
            const float distance = target - shown.offset;
            if (!shown.leaving) {
                shown.offset = std::abs(distance) < 0.5f
                                   ? target
                                   : target - distance *
                                                  std::exp(-elapsed / 45);
                moving |= shown.offset != target;
                target += height + kGap * s;
            }
            const float goal = shown.leaving ? 0 : 1;
            if (shown.alpha != goal) {
                const float step = style.animate
                                       ? elapsed / (shown.leaving ? 200 : 110)
                                       : 1;
                shown.alpha = shown.leaving
                                  ? std::max(0.f, shown.alpha - step)
                                  : std::min(1.f, shown.alpha + step);
                moving = true;
            }
            if (shown.alpha <= 0) {
                continue;
            }

            const float left = Align(style, size.width, width);
            const float top = style.top ? shown.offset
                                        : size.height - shown.offset - height;
            const Pane pane = {
                {left, top, left + width, top + height}, 14 * s, shown.alpha};
            painter.Panel(pane);
            panes.push_back(pane);
            keys.Draw(left + (width - keys.width()) / 2, top + kPadding * s,
                      shown.alpha, now);
            if (captioned) {
                const float y = top + (kPadding + kKeyHeight + 3) * s;
                painter.Text(shown.row.caption,
                             D2D1::RectF(left, y, left + width,
                                         y + (kCaption - 1) * s),
                             14 * s, painter.theme().caption, shown.alpha,
                             false);
            }
        }
        std::erase_if(shown_, [](const Shown& shown) {
            return shown.leaving && shown.alpha <= 0;
        });
        return moving;
    }

  private:
    struct Shown {
        Row row;
        float offset = 0;  // Distance from the screen edge.
        float alpha = 0;
        bool placed = false;
        bool leaving = false;
    };

    static float Align(const Style& style, float total, float width) {
        const float margin = kMargin * style.scale;
        return style.align < 0    ? margin
               : style.align == 0 ? (total - width) / 2
                                  : total - margin - width;
    }

    void Sync(const KeyFeed& feed) {
        for (Shown& shown : shown_) {
            shown.leaving = true;
        }
        for (const Row& row : feed.rows()) {
            const auto it =
                std::find_if(shown_.begin(), shown_.end(),
                             [&](const Shown& s) { return s.row.id == row.id; });
            if (it == shown_.end()) {
                shown_.push_back({row});
            } else {
                it->row = row;
                it->leaving = false;
            }
        }
    }

    std::vector<Shown> shown_;
    double lastFrame_ = 0;
};

////////////////////////////////////////////////////////////////////////////////
// The whole keyboard
////////////////////////////////////////////////////////////////////////////////

struct KeyShape {
    float x, y, width, height;  // In key widths.
    uint16_t slot;
    const wchar_t* label;  // Null for keys that depend on the keyboard layout.
};

std::vector<KeyShape> BuildKeyboard(bool european, bool numberPad) {
    struct Item {
        uint16_t slot;  // 0 for a gap.
        float width = 1;
        const wchar_t* label = nullptr;
    };
    constexpr float kFirstRow = 0.85f;  // The top row has flatter keys.
    constexpr float kRows[] = {0, 1.05f, 2.05f, 3.05f, 4.05f, 5.05f};
    constexpr float kArrows = 15.25f;
    constexpr float kNumbers = 18.5f;
    constexpr uint16_t E = kExtended;

    std::vector<KeyShape> keys;
    const auto add = [&](float x, int row, std::initializer_list<Item> items,
                         float height = 1) {
        for (const Item& item : items) {
            if (item.slot) {
                keys.push_back({x, kRows[row], item.width,
                                row ? height : kFirstRow, item.slot,
                                item.label});
            }
            x += item.width;
        }
    };

    add(0, 0, {{0x01, 1, L"Esc"}, {0},
               {0x3B, 1, L"F1"}, {0x3C, 1, L"F2"}, {0x3D, 1, L"F3"}, {0x3E, 1, L"F4"}, {0, 0.5f},
               {0x3F, 1, L"F5"}, {0x40, 1, L"F6"}, {0x41, 1, L"F7"}, {0x42, 1, L"F8"}, {0, 0.5f},
               {0x43, 1, L"F9"}, {0x44, 1, L"F10"}, {0x57, 1, L"F11"}, {0x58, 1, L"F12"}});
    add(0, 1, {{0x29}, {0x02}, {0x03}, {0x04}, {0x05}, {0x06}, {0x07}, {0x08},
               {0x09}, {0x0A}, {0x0B}, {0x0C}, {0x0D}, {0x0E, 2, L"Backspace"}});
    add(0, 2, {{0x0F, 1.5f, L"Tab"}, {0x10}, {0x11}, {0x12}, {0x13}, {0x14},
               {0x15}, {0x16}, {0x17}, {0x18}, {0x19}, {0x1A}, {0x1B}});
    add(0, 3, {{0x3A, 1.75f, L"Caps"}, {0x1E}, {0x1F}, {0x20}, {0x21}, {0x22},
               {0x23}, {0x24}, {0x25}, {0x26}, {0x27}, {0x28}});
    if (european) {
        add(12.75f, 3, {{0x2B}});
        add(13.75f, 2, {{0x1C, 1.25f, L"Enter"}}, 2);
        add(0, 4, {{0x2A, 1.25f, L"Shift"}, {0x56}});
    } else {
        add(13.5f, 2, {{0x2B, 1.5f}});
        add(12.75f, 3, {{0x1C, 2.25f, L"Enter"}});
        add(0, 4, {{0x2A, 2.25f, L"Shift"}});
    }
    add(2.25f, 4, {{0x2C}, {0x2D}, {0x2E}, {0x2F}, {0x30}, {0x31}, {0x32},
                   {0x33}, {0x34}, {0x35}, {0x36, 2.75f, L"Shift"}});
    add(0, 5, {{0x1D, 1.25f, L"Ctrl"}, {E | 0x5B, 1.25f, L"Win"}, {0x38, 1.25f, L"Alt"},
               {0x39, 6.25f, L""}, {E | 0x38, 1.25f, L"Alt"}, {E | 0x5C, 1.25f, L"Win"},
               {E | 0x5D, 1.25f, L"Menu"}, {E | 0x1D, 1.25f, L"Ctrl"}});

    add(kArrows, 0, {{E | 0x37, 1, L"PrtSc"}, {0x46, 1, L"ScrLk"}, {kPauseSlot, 1, L"Pause"}});
    add(kArrows, 1, {{E | 0x52, 1, L"Ins"}, {E | 0x47, 1, L"Home"}, {E | 0x49, 1, L"PgUp"}});
    add(kArrows, 2, {{E | 0x53, 1, L"Del"}, {E | 0x4F, 1, L"End"}, {E | 0x51, 1, L"PgDn"}});
    add(kArrows + 1, 4, {{E | 0x48, 1, L"\u2191"}});
    add(kArrows, 5, {{E | 0x4B, 1, L"\u2190"}, {E | 0x50, 1, L"\u2193"}, {E | 0x4D, 1, L"\u2192"}});

    if (numberPad) {
        add(kNumbers, 1, {{0x45, 1, L"Num"}, {E | 0x35, 1, L"/"}, {0x37, 1, L"*"}, {0x4A, 1, L"-"}});
        add(kNumbers, 2, {{0x47, 1, L"7"}, {0x48, 1, L"8"}, {0x49, 1, L"9"}});
        add(kNumbers + 3, 2, {{0x4E, 1, L"+"}}, 2);
        add(kNumbers, 3, {{0x4B, 1, L"4"}, {0x4C, 1, L"5"}, {0x4D, 1, L"6"}});
        add(kNumbers, 4, {{0x4F, 1, L"1"}, {0x50, 1, L"2"}, {0x51, 1, L"3"}});
        add(kNumbers + 3, 4, {{E | 0x1C, 1, L"Enter"}}, 2);
        add(kNumbers, 5, {{0x52, 2, L"0"}, {0x53, 1, L"."}});
    }
    return keys;
}

class KeyboardView {
  public:
    // Sizes in units of 1/96 inch, before scaling.
    static constexpr float kUnit = 28;
    static constexpr float kKeyGap = 3;
    static constexpr float kPadding = 11;
    static constexpr float kSide = 196;  // Room for the last shortcut and mouse.
    static constexpr float kSideGap = 14;
    static constexpr float kMargin = 9;  // Between the panel and the strip.
    static constexpr float kRowsHeight = 6.05f;

    void SetShape(bool european, bool numberPad) {
        keys_ = BuildKeyboard(european, numberPad);
        columns_ = numberPad ? 22.5f : 18.25f;
        layout_ = nullptr;
    }

    // Labels the keys for a keyboard layout. Returns true if that changed them.
    bool SetLayout(HKL layout) {
        if (layout == layout_ && labels_.size() == keys_.size()) {
            return false;
        }
        layout_ = layout;
        labels_.clear();
        for (const KeyShape& shape : keys_) {
            if (shape.label) {
                labels_.push_back(shape.label);
                continue;
            }
            PhysicalKey key;
            key.scan = key.slot = shape.slot;
            key.vk = static_cast<uint16_t>(
                MapVirtualKeyExW(shape.slot, MAPVK_VSC_TO_VK_EX, layout));
            std::wstring text = TypedText(key, false, false, false, layout);
            CharUpperBuffW(text.data(), static_cast<DWORD>(text.size()));
            labels_.push_back(std::move(text));
        }
        return true;
    }

    D2D1_SIZE_F Size(float scale) const {
        return {(columns_ * kUnit + kSideGap + kSide + 2 * kPadding) * scale,
                (kRowsHeight * kUnit + 2 * kPadding) * scale};
    }

    void Draw(Painter& painter,
              const KeyFeed& feed,
              D2D1_POINT_2F origin,
              float scale,
              double now,
              std::vector<Pane>& panes) const {
        const D2D1_SIZE_F size = Size(scale);
        const Pane pane = {{origin.x, origin.y, origin.x + size.width,
                            origin.y + size.height},
                           13 * scale,
                           1};
        painter.Panel(pane);
        panes.push_back(pane);

        const float unit = kUnit * scale;
        const float gap = kKeyGap * scale;
        const float left = origin.x + kPadding * scale;
        const float top = origin.y + kPadding * scale;
        for (size_t i = 0; i < keys_.size(); i++) {
            const KeyShape& key = keys_[i];
            const D2D1_RECT_F rect = D2D1::RectF(
                left + key.x * unit + gap / 2, top + key.y * unit + gap / 2,
                left + (key.x + key.width) * unit - gap / 2,
                top + (key.y + key.height) * unit - gap / 2);
            const std::wstring& label = labels_[i];
            const float textSize = (label.size() <= 1  ? 12.5f
                                    : label.size() < 4 ? 9.5f
                                    : key.width > 1    ? 9.5f
                                    : label.size() < 5 ? 8.4f
                                                       : 7.8f) *
                                   scale;
            painter.KeyCap(rect, label, textSize, feed.Glow(key.slot, now), 1);
        }

        const float sideLeft = left + columns_ * unit + kSideGap * scale;
        DrawSide(painter, feed,
                 D2D1::RectF(sideLeft, top, sideLeft + kSide * scale,
                             origin.y + size.height - kPadding * scale),
                 scale, now);
    }

  private:
    void DrawSide(Painter& painter,
                  const KeyFeed& feed,
                  const D2D1_RECT_F& rect,
                  float scale,
                  double now) const {
        const float middle = (rect.left + rect.right) / 2;

        // The last shortcut. Typing shows on the keys themselves.
        const auto row = std::find_if(
            feed.rows().rbegin(), feed.rows().rend(),
            [](const Row& r) { return r.kind != RowKind::Typing; });
        if (row != feed.rows().rend()) {
            float height = 29 * scale;
            const float wanted = RowPainter(painter, *row, height).width();
            const float room = rect.right - rect.left;
            if (wanted > room) {
                height *= room / wanted;
            }
            const RowPainter keys(painter, *row, height);
            keys.Draw(middle - keys.width() / 2,
                      rect.top + 2 * scale + (29 * scale - height) / 2, 1, now);
            if (!row->caption.empty()) {
                painter.Text(row->caption,
                             D2D1::RectF(rect.left, rect.top + 34 * scale,
                                         rect.right, rect.top + 54 * scale),
                             13 * scale, painter.theme().caption, 1, false);
            }
        }

        const float height = 96 * scale;
        const float width = height * 0.62f;
        painter.Mouse(
            D2D1::RectF(middle - width / 2, rect.bottom - height - 2 * scale,
                        middle + width / 2, rect.bottom - 2 * scale),
            [&](uint16_t button) { return feed.Glow(kMouseSlot | button, now); },
            1);
        // The sign that KeyLens is listening.
        painter.Dot({rect.right - 4 * scale, rect.bottom - 4 * scale},
                    3.2f * scale, 1);
    }

    std::vector<KeyShape> keys_;
    std::vector<std::wstring> labels_;
    float columns_ = 22.5f;
    HKL layout_ = nullptr;
};

////////////////////////////////////////////////////////////////////////////////
// Windows with glass, drawn by the Windows compositor
////////////////////////////////////////////////////////////////////////////////

// These come from the Windows SDK. The compiler that ships with Windhawk doesn't
// have all of them.
constexpr GUID kDesktopInteropId = {
    0x29E691FA, 0x4567, 0x4DCA, {0xB3, 0x19, 0xD0, 0xF2, 0x07, 0xEB, 0x68, 0x07}};
struct DesktopInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateDesktopWindowTarget(
        HWND window, BOOL topmost, void** result) = 0;
    virtual HRESULT STDMETHODCALLTYPE EnsureOnThread(DWORD threadId) = 0;
};

constexpr GUID kCompositorInteropId = {
    0x25297D5C, 0x3AD4, 0x4C9C, {0xB5, 0xCF, 0xE3, 0x6A, 0x38, 0x51, 0x23, 0x30}};
struct CompositorInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateCompositionSurfaceForHandle(
        HANDLE swapChain, void** result) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateCompositionSurfaceForSwapChain(
        IUnknown* swapChain, void** result) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateGraphicsDevice(
        IUnknown* renderingDevice, void** result) = 0;
};

constexpr GUID kSurfaceInteropId = {
    0xFD04E6E3, 0xFE0C, 0x4C3C, {0xAB, 0x19, 0xA0, 0x76, 0x01, 0xA5, 0x76, 0xEE}};
struct SurfaceInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE BeginDraw(const RECT* updateRect,
                                                REFIID iid,
                                                void** updateObject,
                                                POINT* updateOffset) = 0;
    virtual HRESULT STDMETHODCALLTYPE EndDraw() = 0;
    virtual HRESULT STDMETHODCALLTYPE Resize(SIZE size) = 0;
    virtual HRESULT STDMETHODCALLTYPE Scroll(const RECT* scrollRect,
                                             const RECT* clipRect,
                                             int offsetX,
                                             int offsetY) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResumeDraw() = 0;
    virtual HRESULT STDMETHODCALLTYPE SuspendDraw() = 0;
};

template <typename Interface>
com_ptr<Interface> QueryInterop(const winrt::Windows::Foundation::IUnknown& from,
                                const GUID& id) {
    com_ptr<Interface> result;
    winrt::check_hresult(
        winrt::get_unknown(from)->QueryInterface(id, result.put_void()));
    return result;
}

struct Graphics {
    com_ptr<ID2D1Device> d2d;
    com_ptr<IDWriteFactory> dwrite;
    wuc::Compositor compositor{nullptr};
    wuc::CompositionGraphicsDevice device{nullptr};

    Graphics() {
        com_ptr<ID3D11Device> d3d;
        for (D3D_DRIVER_TYPE type :
             {D3D_DRIVER_TYPE_HARDWARE, D3D_DRIVER_TYPE_WARP}) {
            d3d = nullptr;
            if (SUCCEEDED(D3D11CreateDevice(
                    nullptr, type, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                    nullptr, 0, D3D11_SDK_VERSION, d3d.put(), nullptr,
                    nullptr))) {
                break;
            }
        }
        if (!d3d) {
            winrt::throw_hresult(E_FAIL);
        }
        com_ptr<ID2D1Factory1> factory;
        winrt::check_hresult(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                                               __uuidof(ID2D1Factory1), nullptr,
                                               factory.put_void()));
        winrt::check_hresult(
            factory->CreateDevice(d3d.as<IDXGIDevice>().get(), d2d.put()));
        winrt::check_hresult(DWriteCreateFactory(
            DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(dwrite.put())));

        compositor = wuc::Compositor();
        winrt::check_hresult(
            QueryInterop<CompositorInterop>(compositor, kCompositorInteropId)
                ->CreateGraphicsDevice(d2d.get(), winrt::put_abi(device)));
    }

    wuc::Desktop::DesktopWindowTarget CreateTarget(HWND window) const {
        wuc::Desktop::DesktopWindowTarget target{nullptr};
        winrt::check_hresult(
            QueryInterop<DesktopInterop>(compositor, kDesktopInteropId)
                ->CreateDesktopWindowTarget(window, TRUE,
                                            winrt::put_abi(target)));
        return target;
    }
};

constexpr wchar_t kOverlayClass[] = L"KeyLensOverlay";

// Clicks go through these windows, and they never take the keyboard focus.
HWND CreateOverlayWindow() {
    const HWND window = CreateWindowExW(
        WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TRANSPARENT |
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        kOverlayClass, L"KeyLens", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
        ModInstance(), nullptr);
    if (!window) {
        winrt::throw_last_error();
    }
    return window;
}

class Overlay {
  public:
    explicit Overlay(const Graphics& graphics)
        : graphics_(graphics), window_(CreateOverlayWindow()) {
        // Fails before Windows 11, where panels are drawn without the blur.
        const BOOL on = TRUE;
        canBlur_ = SUCCEEDED(DwmSetWindowAttribute(
            window_, DWMWA_USE_HOSTBACKDROPBRUSH, &on, sizeof(on)));
        target_ = graphics.CreateTarget(window_);
        const wuc::ContainerVisual root =
            graphics.compositor.CreateContainerVisual();
        glass_ = graphics.compositor.CreateContainerVisual();
        content_ = graphics.compositor.CreateSpriteVisual();
        root.Children().InsertAtTop(glass_);
        root.Children().InsertAtTop(content_);
        target_.Root(root);
    }

    ~Overlay() {
        target_.Close();
        DestroyWindow(window_);
    }

    Overlay(const Overlay&) = delete;
    Overlay& operator=(const Overlay&) = delete;

    HWND window() const { return window_; }
    bool canBlur() const { return canBlur_; }
    D2D1_SIZE_F size() const {
        return {static_cast<float>(size_.cx), static_cast<float>(size_.cy)};
    }

    void Place(const RECT& rect, HWND insertAfter) {
        const SIZE size = {std::max(1L, rect.right - rect.left),
                           std::max(1L, rect.bottom - rect.top)};
        SetWindowPos(window_, insertAfter, rect.left, rect.top, size.cx, size.cy,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER);
        if (surface_ && size.cx == size_.cx && size.cy == size_.cy) {
            return;
        }
        size_ = size;
        namespace dx = winrt::Windows::Graphics::DirectX;
        surface_ = graphics_.device.CreateDrawingSurface(
            {static_cast<float>(size.cx), static_cast<float>(size.cy)},
            dx::DirectXPixelFormat::B8G8R8A8UIntNormalized,
            dx::DirectXAlphaMode::Premultiplied);
        content_.Brush(graphics_.compositor.CreateSurfaceBrush(surface_));
        content_.Size({static_cast<float>(size.cx), static_cast<float>(size.cy)});
    }

    void Show(bool visible) {
        if (visible != visible_) {
            visible_ = visible;
            ShowWindow(window_, visible ? SW_SHOWNOACTIVATE : SW_HIDE);
        }
    }

    template <typename Draw>
    void Paint(Draw&& draw) {
        const auto surface =
            QueryInterop<SurfaceInterop>(surface_, kSurfaceInteropId);
        com_ptr<ID2D1DeviceContext> dc;
        POINT offset{};
        winrt::check_hresult(surface->BeginDraw(
            nullptr, __uuidof(ID2D1DeviceContext), dc.put_void(), &offset));
        try {
            dc->SetUnitMode(D2D1_UNIT_MODE_PIXELS);
            dc->SetTransform(D2D1::Matrix3x2F::Translation(
                static_cast<float>(offset.x), static_cast<float>(offset.y)));
            dc->Clear(D2D1::ColorF(0, 0, 0, 0));
            draw(dc.get());
        } catch (...) {
            surface->EndDraw();
            throw;
        }
        winrt::check_hresult(surface->EndDraw());
    }

    // Puts blurred glass behind these panels.
    void SetGlass(const std::vector<Pane>& panes, bool blur) {
        const size_t count = blur && canBlur_ ? panes.size() : 0;
        while (glassPanes_.size() < count) {
            GlassPane pane;
            pane.visual = graphics_.compositor.CreateSpriteVisual();
            pane.visual.Brush(graphics_.compositor.CreateHostBackdropBrush());
            pane.shape = graphics_.compositor.CreateRoundedRectangleGeometry();
            pane.visual.Clip(
                graphics_.compositor.CreateGeometricClip(pane.shape));
            glass_.Children().InsertAtTop(pane.visual);
            glassPanes_.push_back(std::move(pane));
        }
        for (size_t i = 0; i < glassPanes_.size(); i++) {
            const GlassPane& pane = glassPanes_[i];
            pane.visual.IsVisible(i < count);
            if (i >= count) {
                continue;
            }
            const D2D1_RECT_F& rect = panes[i].rect;
            const winrt::Windows::Foundation::Numerics::float2 size = {
                rect.right - rect.left, rect.bottom - rect.top};
            pane.visual.Offset({rect.left, rect.top, 0});
            pane.visual.Size(size);
            pane.visual.Opacity(panes[i].alpha);
            pane.shape.Size(size);
            pane.shape.CornerRadius({panes[i].radius, panes[i].radius});
        }
    }

  private:
    struct GlassPane {
        wuc::SpriteVisual visual{nullptr};
        wuc::CompositionRoundedRectangleGeometry shape{nullptr};
    };

    const Graphics& graphics_;
    HWND window_;
    bool canBlur_ = false;
    bool visible_ = false;
    SIZE size_{};
    wuc::Desktop::DesktopWindowTarget target_{nullptr};
    wuc::ContainerVisual glass_{nullptr};
    wuc::SpriteVisual content_{nullptr};
    wuc::CompositionDrawingSurface surface_{nullptr};
    std::vector<GlassPane> glassPanes_;
};

// Rings at the pointer. Windows animates them by itself.
class Ripples {
  public:
    static constexpr double kDurationMs = 420;

    explicit Ripples(const Graphics& graphics) : graphics_(graphics) {
        const wuc::Compositor& compositor = graphics.compositor;
        for (Ring& ring : rings_) {
            ring.window = CreateOverlayWindow();
            ring.target = graphics.CreateTarget(ring.window);
            ring.visual = compositor.CreateShapeVisual();
            ring.circle = compositor.CreateEllipseGeometry();
            ring.stroke = compositor.CreateColorBrush();
            ring.fill = compositor.CreateColorBrush();
            ring.shape = compositor.CreateSpriteShape(ring.circle);
            ring.shape.StrokeBrush(ring.stroke);
            ring.shape.FillBrush(ring.fill);
            ring.visual.Shapes().Append(ring.shape);
            ring.target.Root(ring.visual);
        }
    }

    ~Ripples() {
        for (Ring& ring : rings_) {
            if (ring.target) {
                ring.target.Close();
            }
            if (ring.window) {
                DestroyWindow(ring.window);
            }
        }
    }

    Ripples(const Ripples&) = delete;
    Ripples& operator=(const Ripples&) = delete;

    void Show(POINT point, uint32_t color, bool animate, double now) {
        Ring& ring = rings_[next_++ % rings_.size()];
        UINT dpi = 96;
        UINT unused;
        GetDpiForMonitor(MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST),
                         MDT_EFFECTIVE_DPI, &dpi, &unused);
        const float scale = dpi / 96.f;
        const int half = static_cast<int>(36 * scale);
        const float center = static_cast<float>(half);
        const float small = 9 * scale;
        const float large = 32 * scale;

        ring.visual.Size({2 * center, 2 * center});
        ring.circle.Center({center, center});
        ring.shape.StrokeThickness(3 * scale);
        const auto r = static_cast<uint8_t>(color >> 16);
        const auto g = static_cast<uint8_t>(color >> 8);
        const auto b = static_cast<uint8_t>(color);
        ring.stroke.Color({0xF0, r, g, b});
        ring.fill.Color({0x38, r, g, b});
        SetWindowPos(ring.window, HWND_TOPMOST, point.x - half, point.y - half,
                     2 * half, 2 * half, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        ring.hideAt = now + kDurationMs;

        if (!animate) {
            ring.circle.Radius({large * 0.6f, large * 0.6f});
            return;
        }
        const wuc::Compositor& compositor = graphics_.compositor;
        const std::chrono::milliseconds duration(static_cast<int>(kDurationMs));
        const auto grow = compositor.CreateVector2KeyFrameAnimation();
        grow.InsertKeyFrame(0, {small, small});
        grow.InsertKeyFrame(1, {large, large},
                            compositor.CreateCubicBezierEasingFunction(
                                {0.1f, 0.7f}, {0.3f, 1.f}));
        grow.Duration(duration);
        ring.circle.StartAnimation(L"Radius", grow);
        const auto fade = compositor.CreateScalarKeyFrameAnimation();
        fade.InsertKeyFrame(0, 1);
        fade.InsertKeyFrame(1, 0);
        fade.Duration(duration);
        ring.visual.StartAnimation(L"Opacity", fade);
    }

    void Tick(double now) {
        for (Ring& ring : rings_) {
            if (now >= ring.hideAt) {
                ShowWindow(ring.window, SW_HIDE);
                ring.hideAt = kNever;
            }
        }
    }

    double NextChange() const {
        double next = kNever;
        for (const Ring& ring : rings_) {
            next = std::min(next, ring.hideAt);
        }
        return next;
    }

  private:
    struct Ring {
        HWND window = nullptr;
        wuc::Desktop::DesktopWindowTarget target{nullptr};
        wuc::ShapeVisual visual{nullptr};
        wuc::CompositionEllipseGeometry circle{nullptr};
        wuc::CompositionSpriteShape shape{nullptr};
        wuc::CompositionColorBrush stroke{nullptr};
        wuc::CompositionColorBrush fill{nullptr};
        double hideAt = kNever;
    };

    const Graphics& graphics_;
    std::array<Ring, 4> rings_;
    size_t next_ = 0;
};

// A strip at the bottom of the screen that other windows leave free, the same
// way they leave room for the taskbar.
class DockedStrip {
  public:
    ~DockedStrip() { Release(); }

    const RECT& rect() const { return rect_; }

    void Reserve(HWND window, UINT message, const RECT& monitor, int height) {
        APPBARDATA data{};
        data.cbSize = sizeof(data);
        data.hWnd = window;
        data.uCallbackMessage = message;
        data.uEdge = ABE_BOTTOM;
        if (!window_ && SHAppBarMessage(ABM_NEW, &data)) {
            window_ = window;
        }
        data.rc = monitor;
        data.rc.top = monitor.bottom - height;
        if (window_) {
            SHAppBarMessage(ABM_QUERYPOS, &data);
            data.rc.top = data.rc.bottom - height;
            if (!EqualRect(&data.rc, &rect_)) {
                SHAppBarMessage(ABM_SETPOS, &data);
            }
        }
        rect_ = data.rc;
    }

    void Release() {
        if (window_) {
            APPBARDATA data{};
            data.cbSize = sizeof(data);
            data.hWnd = window_;
            SHAppBarMessage(ABM_REMOVE, &data);
        }
        Forget();
    }

    // For when Explorer has restarted and no longer knows about the strip.
    void Forget() {
        window_ = nullptr;
        rect_ = {};
    }

  private:
    HWND window_ = nullptr;
    RECT rect_{};
};

////////////////////////////////////////////////////////////////////////////////
// Which app is in front
////////////////////////////////////////////////////////////////////////////////

// In lower case.
std::wstring PathOfProcess(DWORD processId) {
    winrt::handle process(
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId));
    if (!process) {
        return {};
    }
    wchar_t path[1024];
    DWORD length = ARRAYSIZE(path);
    if (!QueryFullProcessImageNameW(process.get(), 0, path, &length)) {
        return {};
    }
    return Lower({path, length});
}

std::wstring PathOfWindow(HWND window) {
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    if (!processId) {
        return {};
    }
    const std::wstring path = PathOfProcess(processId);
    if (!path.ends_with(L"\\applicationframehost.exe")) {
        return path;
    }
    // Store apps sit inside a frame that belongs to another process.
    std::pair<DWORD, DWORD> found{processId, 0};
    EnumChildWindows(
        window,
        [](HWND child, LPARAM parameter) WINAPI -> BOOL {
            auto& found = *reinterpret_cast<std::pair<DWORD, DWORD>*>(parameter);
            DWORD childProcess = 0;
            GetWindowThreadProcessId(child, &childProcess);
            if (childProcess && childProcess != found.first) {
                found.second = childProcess;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&found));
    return found.second ? PathOfProcess(found.second) : path;
}

////////////////////////////////////////////////////////////////////////////////
// The app itself. Everything here runs on one thread.
////////////////////////////////////////////////////////////////////////////////

std::atomic<bool> g_stop = false;
std::mutex g_settingsMutex;
std::unique_ptr<Settings> g_newSettings;  // Guarded by g_settingsMutex.

constexpr wchar_t kMainClass[] = L"KeyLensMain";

enum : UINT {
    kMsgSettings = WM_APP + 1,  // There may be something in g_newSettings.
    kMsgChecked,                // From PasswordCheck.
    kMsgStrip,                  // From Explorer, about the docked strip.
    kMsgStop,
};

enum : int { kHotkeySwitch = 1, kHotkeyPause = 2 };

class App {
  public:
    explicit App(std::unique_ptr<Settings> settings)
        : settings_(std::move(settings)) {}

    ~App() {
        if (foregroundHook_) {
            UnhookWinEvent(foregroundHook_);
        }
        Listen(false);
        strip_.Release();
        DropGraphics();
        if (check_ && !check_->Stop()) {
            check_.release();  // Its thread still uses it.
        }
        if (window_) {
            DestroyWindow(window_);
        }
        current_ = nullptr;
    }

    App(const App&) = delete;
    App& operator=(const App&) = delete;

    HWND window() const { return window_; }

    void Start() {
        current_ = this;
        WNDCLASSW main{};
        main.lpfnWndProc = MainProc;
        main.hInstance = ModInstance();
        main.lpszClassName = kMainClass;
        RegisterClassW(&main);
        WNDCLASSW overlay{};
        overlay.lpfnWndProc = OverlayProc;
        overlay.hInstance = ModInstance();
        overlay.lpszClassName = kOverlayClass;
        RegisterClassW(&overlay);

        // Never shown. It isn't a message-only window because those don't hear
        // about monitor and settings changes.
        window_ = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kMainClass,
                                  L"KeyLens", WS_POPUP, 0, 0, 0, 0, nullptr,
                                  nullptr, ModInstance(), nullptr);
        if (!window_) {
            winrt::throw_last_error();
        }
        explorerStarted_ = RegisterWindowMessageW(L"TaskbarCreated");

        const HMODULE messaging = LoadLibraryExW(
            L"CoreMessaging.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        const auto createQueue =
            reinterpret_cast<HRESULT(WINAPI*)(DispatcherQueueOptions, void**)>(
                GetProcAddress(messaging, "CreateDispatcherQueueController"));
        if (!createQueue) {
            winrt::throw_last_error();
        }
        winrt::check_hresult(createQueue(
            {sizeof(DispatcherQueueOptions), DQTYPE_THREAD_CURRENT,
             DQTAT_COM_NONE},
            winrt::put_abi(queue_)));

        foregroundHook_ = SetWinEventHook(
            EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
            [](HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) WINAPI {
                if (current_) {
                    current_->FrontChanged(GetForegroundWindow());
                }
            },
            0, 0, WINEVENT_OUTOFCONTEXT);

        ReadEffects();
        ApplySettings(true);
        if (!Greet()) {
            feed_.Say(L"KeyLens is on",
                      pauseHotkey_ ? HotkeyText(*pauseHotkey_) + L" pauses it"
                                   : std::wstring(),
                      4000, NowMs());
        }
    }

    void Run(const std::atomic<bool>& stop) {
        while (!stop) {
            MSG message;
            while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                if (message.message == WM_QUIT) {
                    return;
                }
                DispatchMessageW(&message);
            }
            const double now = NowMs();
            Update(now);
            if (NeedsFrame(now)) {
                DrawFrame(now);
                WaitForNextFrame();
                continue;
            }
            MsgWaitForMultipleObjectsEx(0, nullptr, SleepTime(now), QS_ALLINPUT,
                                        MWMO_INPUTAVAILABLE);
        }
    }

  private:
    static inline App* current_ = nullptr;

    static LRESULT CALLBACK MainProc(HWND window,
                                     UINT message,
                                     WPARAM wParam,
                                     LPARAM lParam) {
        if (current_ && window == current_->window_) {
            // Exceptions can't pass through the code in Windows that calls this.
            try {
                current_->OnMessage(message, wParam, lParam);
            } catch (const winrt::hresult_error& error) {
                current_->GraphicsFailed(error.code(), NowMs());
            }
        }
        return DefWindowProcW(window, message, wParam, lParam);
    }

    static LRESULT CALLBACK OverlayProc(HWND window,
                                        UINT message,
                                        WPARAM wParam,
                                        LPARAM lParam) {
        switch (message) {
            case WM_NCHITTEST:
                return HTTRANSPARENT;
            case WM_MOUSEACTIVATE:
                return MA_NOACTIVATE;
        }
        return DefWindowProcW(window, message, wParam, lParam);
    }

    void OnMessage(UINT message, WPARAM wParam, LPARAM lParam) {
        switch (message) {
            case WM_INPUT:
                OnInput(reinterpret_cast<HRAWINPUT>(lParam));
                break;
            case WM_HOTKEY:
                // Windows doesn't report the last key of a hotkey, so without
                // this its modifiers would look like a shortcut of their own.
                ReadPendingInput();
                gate_.Push({.type = InputEvent::Type::Withhold}, false, NowMs());
                if (wParam == kHotkeySwitch) {
                    SwitchDisplay();
                } else if (wParam == kHotkeyPause) {
                    TogglePause();
                }
                break;
            case kMsgChecked:
                // Keys that are waiting to be read may have moved the focus
                // since. Read them before trusting the answer.
                ReadPendingInput();
                gate_.Answer(static_cast<uint32_t>(wParam),
                             static_cast<Focus>(lParam));
                break;
            case kMsgSettings: {
                std::unique_ptr<Settings> settings;
                {
                    const std::lock_guard lock(g_settingsMutex);
                    settings = std::move(g_newSettings);
                }
                if (settings) {
                    settings_ = std::move(settings);
                    ApplySettings(false);
                    Greet();
                }
                break;
            }
            case kMsgStrip:
                if (wParam == ABN_FULLSCREENAPP) {
                    fullScreen_ = lParam != 0;
                }
                arrange_ = true;
                break;
            case kMsgStop:
                if (g_stop) {  // Any program can send this message.
                    PostQuitMessage(0);
                }
                break;
            case WM_DISPLAYCHANGE:
                arrange_ = true;
                break;
            case WM_SETTINGCHANGE:
            case WM_POWERBROADCAST:
                arrange_ = true;
                effectsChanged_ = true;
                break;
            default:
                if (message == explorerStarted_ && explorerStarted_) {
                    strip_.Forget();
                    arrange_ = true;
                }
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    // Settings and hotkeys

    void ApplySettings(bool first) {
        const Settings& s = *settings_;
        if (first || s.wholeKeyboard != startsWhole_) {
            startsWhole_ = wholeKeyboard_ = s.wholeKeyboard;
        }
        feed_.options.shortcutsOnly = s.shortcutsOnly;
        feed_.options.countRepeats = s.repeatCounter;
        feed_.options.maxRows = s.lines;
        feed_.options.lingerMs = s.hideAfter;
        keyboardView_.SetShape(s.shape.starts_with(L"eu"),
                               !s.shape.ends_with(L"Compact"));
        followed_ = nullptr;

        if (s.hidePasswords) {
            if (!check_) {
                check_ = std::make_unique<PasswordCheck>(window_, kMsgChecked);
            }
            gate_.startCheck = [this](uint32_t sequence, double notBefore) {
                check_->Start(sequence, notBefore);
            };
        } else {
            gate_.startCheck = nullptr;
        }

        switchHotkey_ = SetHotkey(kHotkeySwitch, s.switchHotkey);
        pauseHotkey_ = SetHotkey(kHotkeyPause, s.pauseHotkey);

        // Stop and start again, because the list of apps and the need for mouse
        // input may have changed.
        Listen(false);
        FrontChanged(GetForegroundWindow());
        MakePainter();
        arrange_ = true;
    }

    std::optional<Combo> SetHotkey(int id, const std::wstring& text) {
        UnregisterHotKey(window_, id);
        const std::optional<Combo> combo = ParseCombo(text, GetKeyboardLayout(0));
        // Without Ctrl, Alt or Win, a hotkey would take over a key that's needed
        // for typing.
        if (!combo || !combo->code || IsMouse(combo->code) ||
            !(combo->mods & kCommandMods) || TakesCharacter(*combo)) {
            return std::nullopt;
        }
        const UINT mods = (combo->mods & kCtrl ? MOD_CONTROL : 0) |
                          (combo->mods & kAlt ? MOD_ALT : 0) |
                          (combo->mods & kShift ? MOD_SHIFT : 0) |
                          (combo->mods & kWin ? MOD_WIN : 0) | MOD_NOREPEAT;
        if (!RegisterHotKey(window_, id, mods, combo->code)) {
            return std::nullopt;
        }
        return combo;
    }

    // Points out hotkeys that don't work. Returns false if they all do.
    bool Greet() {
        const std::pair<const std::wstring&, bool> hotkeys[] = {
            {settings_->switchHotkey, switchHotkey_.has_value()},
            {settings_->pauseHotkey, pauseHotkey_.has_value()}};
        for (const auto& [text, works] : hotkeys) {
            if (!text.empty() && !works) {
                feed_.Say(text + L" can't be used",
                          L"Choose another hotkey in the KeyLens settings", 7000,
                          NowMs());
                return true;
            }
        }
        return false;
    }

    std::wstring HotkeyText(Combo combo) const {
        std::wstring text;
        for (const auto& [mod, name] :
             {std::pair{kCtrl, L"Ctrl + "}, std::pair{kWin, L"Win + "},
              std::pair{kAlt, L"Alt + "}, std::pair{kShift, L"Shift + "}}) {
            if (combo.mods & mod) {
                text += name;
            }
        }
        PhysicalKey key;
        key.vk = combo.code;
        key.scan = MapVirtualKeyW(combo.code, MAPVK_VK_TO_VSC);
        return text + KeyLabel(key, GetKeyboardLayout(0));
    }

    void SwitchDisplay() {
        if (paused_) {
            return;
        }
        wholeKeyboard_ = !wholeKeyboard_;
        fullScreen_ = false;
        arrange_ = true;
    }

    void TogglePause() {
        const double now = NowMs();
        paused_ = !paused_;
        UpdateListening();
        const std::wstring hotkey =
            pauseHotkey_ ? HotkeyText(*pauseHotkey_) : std::wstring();
        if (paused_) {
            feed_.Say(L"KeyLens paused", hotkey + L" turns it back on", 1800, now);
            noticeUntil_ = now + 2100;
        } else {
            feed_.Say(L"KeyLens is on", hotkey + L" pauses it", 2200, now);
            noticeUntil_ = 0;
        }
        arrange_ = true;
    }

    ////////////////////////////////////////////////////////////////////////////
    // Listening

    // This is the only place that asks Windows for key presses and clicks.
    void Listen(bool on) {
        const bool mouse = settings_->mouseClicks || settings_->clickRipples ||
                           settings_->monitor == L"mouse";
        const DWORD flags = on ? RIDEV_INPUTSINK : RIDEV_REMOVE;
        const HWND target = on ? window_ : nullptr;
        const RAWINPUTDEVICE keyboardDevice{0x01, 0x06, flags, target};
        const RAWINPUTDEVICE mouseDevice{0x01, 0x02, flags, target};
        RegisterRawInputDevices(&keyboardDevice, 1, sizeof(keyboardDevice));
        if (mouse || !on) {
            RegisterRawInputDevices(&mouseDevice, 1, sizeof(mouseDevice));
        }
        listening_ = on;
        held_.clear();
        gate_.Clear();
        feed_.Clear();
    }

    void UpdateListening() {
        const bool wanted = !paused_ && !hiddenApp_;
        if (wanted != listening_) {
            Listen(wanted);
            capsLock_ = GetKeyState(VK_CAPITAL) & 1;
            arrange_ = true;
        }
        if (listening_) {
            UpdateLayout();
            ChooseNames();
        }
    }

    void FrontChanged(HWND front) {
        front_ = front;
        frontPath_ = PathOfWindow(front);
        gate_.FocusMoved(NowMs());
        const std::wstring exe = frontPath_.substr(frontPath_.rfind(L'\\') + 1);
        const auto& hidden = settings_->hiddenApps;
        hiddenApp_ = std::find(hidden.begin(), hidden.end(), exe) != hidden.end();
        UpdateListening();
        if (listening_ && gate_.startCheck) {
            check_->Start(0, 0);  // Gives a browser time to prepare its answers.
        }
    }

    void UpdateLayout() {
        const HKL layout =
            GetKeyboardLayout(GetWindowThreadProcessId(front_, nullptr));
        if (std::exchange(layout_, layout) != layout) {
            ChooseNames();
        }
        if (keyboardView_.SetLayout(layout_)) {
            dirty_ = true;
        }
    }

    void ChooseNames() {
        if (settings_->actionNames) {
            names_.Choose(frontPath_, settings_->ownNames, layout_);
        } else {
            names_.Clear();
        }
    }

    void ReadPendingInput() {
        MSG input;
        while (PeekMessageW(&input, window_, WM_INPUT, WM_INPUT, PM_REMOVE)) {
            DispatchMessageW(&input);
        }
    }

    void OnInput(HRAWINPUT handle) {
        RAWINPUT input;
        UINT size = sizeof(input);
        if (!listening_ ||
            GetRawInputData(handle, RID_INPUT, &input, &size,
                            sizeof(RAWINPUTHEADER)) == static_cast<UINT>(-1)) {
            return;
        }
        if (input.header.dwType == RIM_TYPEKEYBOARD) {
            // Windows gives no device for keys that a program has sent.
            if (input.header.hDevice || settings_->showInjected) {
                OnKeyboard(input.data.keyboard, NowMs());
            }
        } else if (input.header.dwType == RIM_TYPEMOUSE) {
            OnMouse(input.data.mouse, NowMs());
        }
    }

    bool Held(uint16_t vk) const {
        return std::any_of(held_.begin(), held_.end(),
                           [&](const auto& key) { return key.second == vk; });
    }

    void OnKeyboard(const RAWKEYBOARD& raw, double now) {
        const std::optional<PhysicalKey> key = TranslateKey(raw);
        if (!key) {
            return;
        }
        // Windows may tell about a new app in front only after its first key.
        if (const HWND front = GetForegroundWindow(); front != front_) {
            FrontChanged(front);
            if (!listening_) {
                return;
            }
        }
        InputEvent event;
        event.code = key->vk;
        event.slot = key->slot;
        if (raw.Flags & RI_KEY_BREAK) {
            held_.erase(key->slot);
            event.type = InputEvent::Type::KeyUp;
            gate_.Push(std::move(event), false, now);
            return;
        }
        event.repeat = !held_.try_emplace(key->slot, key->vk).second;
        if (key->vk == VK_CAPITAL && !event.repeat) {
            capsLock_ = !capsLock_;
        }
        UpdateLayout();

        uint8_t mods = 0;
        for (const auto& [slot, vk] : held_) {
            mods |= ModifierOf(vk);
        }
        const Combo combo{mods, key->vk};
        if (combo == switchHotkey_ || combo == pauseHotkey_) {
            event.type = InputEvent::Type::Withhold;
            gate_.FocusMoved(now);
            gate_.Push(std::move(event), false, now);
            return;
        }
        // Right Alt types extra characters on many keyboard layouts.
        if (!ModifierOf(key->vk) && !(mods & (kCtrl | kWin)) &&
            !Held(VK_LMENU)) {
            event.typed = TypedText(*key, mods & kShift, Held(VK_RMENU),
                                    capsLock_, layout_);
        }
        event.label = KeyLabel(*key, layout_);
        if (CouldMoveFocus(key->vk, event.typed, mods)) {
            gate_.FocusMoved(now);
        }
        const bool check =
            !event.repeat && CouldBeSecret(key->vk, event.typed, mods);
        gate_.Push(std::move(event), check, now);
    }

    void OnMouse(const RAWMOUSE& raw, double now) {
        pointerMoved_ = true;
        const USHORT flags = raw.usButtonFlags;
        if (!flags) {
            return;
        }
        POINT point;
        GetCursorPos(&point);
        const bool swapped = GetSystemMetrics(SM_SWAPBUTTON);
        const uint16_t left = swapped ? kRightClick : kLeftClick;
        const uint16_t right = swapped ? kLeftClick : kRightClick;
        const auto button = [&](USHORT down, USHORT up, uint16_t click,
                                uint32_t color) {
            if (flags & down) {
                gate_.FocusMoved(now);
                if (settings_->clickRipples && ripples_) {
                    ripples_->Show(point, color, animations_, now);
                }
                PushMouse(InputEvent::Type::MouseDown, click, point, now);
            }
            if (flags & up) {
                PushMouse(InputEvent::Type::MouseUp, click, point, now);
            }
        };
        constexpr uint32_t kOrange = 0xFFFF9F43;
        constexpr uint32_t kGreen = 0xFF2ED573;
        constexpr uint32_t kPurple = 0xFFB07CFF;
        const uint32_t accent = MakeTheme(*settings_).accent;
        button(RI_MOUSE_LEFT_BUTTON_DOWN, RI_MOUSE_LEFT_BUTTON_UP, left,
               swapped ? kOrange : accent);
        button(RI_MOUSE_RIGHT_BUTTON_DOWN, RI_MOUSE_RIGHT_BUTTON_UP, right,
               swapped ? accent : kOrange);
        button(RI_MOUSE_MIDDLE_BUTTON_DOWN, RI_MOUSE_MIDDLE_BUTTON_UP,
               kMiddleClick, kGreen);
        button(RI_MOUSE_BUTTON_4_DOWN, RI_MOUSE_BUTTON_4_UP, kBackClick, kPurple);
        button(RI_MOUSE_BUTTON_5_DOWN, RI_MOUSE_BUTTON_5_UP, kForwardClick,
               kPurple);
        const auto amount = static_cast<SHORT>(raw.usButtonData);
        if (flags & RI_MOUSE_WHEEL && amount) {
            PushMouse(InputEvent::Type::Scroll,
                      amount > 0 ? kScrollUp : kScrollDown, point, now);
        }
        if (flags & RI_MOUSE_HWHEEL && amount) {
            PushMouse(InputEvent::Type::Scroll,
                      amount > 0 ? kScrollRight : kScrollLeft, point, now);
        }
    }

    void PushMouse(InputEvent::Type type, uint16_t code, POINT point, double now) {
        if (!settings_->mouseClicks) {
            return;
        }
        InputEvent event;
        event.type = type;
        event.code = code;
        event.point = point;
        gate_.Push(std::move(event), false, now);
    }

    // Windows doesn't report a key being let go while, say, the lock screen is
    // up. Without this, the key would look pressed forever.
    void ReleaseStuckKeys(double now) {
        if (held_.empty() || now < nextHeldCheck_) {
            return;
        }
        nextHeldCheck_ = now + 500;
        std::erase_if(held_, [&](const auto& key) {
            if (GetAsyncKeyState(key.second) & 0x8000) {
                return false;
            }
            InputEvent event;
            event.type = InputEvent::Type::KeyUp;
            event.slot = key.first;
            event.code = key.second;
            gate_.Push(std::move(event), false, now);
            return true;
        });
    }

    ////////////////////////////////////////////////////////////////////////////
    // Where things go

    HMONITOR ChooseMonitor() {
        if (settings_->monitor == L"mouse") {
            if (!followed_) {
                POINT point;
                GetCursorPos(&point);
                followed_ = MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST);
            }
            return followed_;
        }
        const size_t index = settings_->monitor == L"first"    ? 0
                             : settings_->monitor == L"second" ? 1
                             : settings_->monitor == L"third"  ? 2
                                                               : SIZE_MAX;
        std::vector<std::pair<RECT, HMONITOR>> monitors;
        EnumDisplayMonitors(
            nullptr, nullptr,
            [](HMONITOR monitor, HDC, RECT* rect, LPARAM list) WINAPI -> BOOL {
                reinterpret_cast<std::vector<std::pair<RECT, HMONITOR>>*>(list)
                    ->push_back({*rect, monitor});
                return TRUE;
            },
            reinterpret_cast<LPARAM>(&monitors));
        std::sort(monitors.begin(), monitors.end(),
                  [](const auto& a, const auto& b) {
                      return std::pair(a.first.left, a.first.top) <
                             std::pair(b.first.left, b.first.top);
                  });
        return index < monitors.size()
                   ? monitors[index].second
                   : MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    }

    void FollowPointer(double now) {
        if (settings_->monitor != L"mouse" || !pointerMoved_ ||
            now < nextFollow_) {
            return;
        }
        pointerMoved_ = false;
        nextFollow_ = now + 150;
        POINT point;
        GetCursorPos(&point);
        const HMONITOR under = MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST);
        if (under == followed_) {
            elsewhereSince_ = 0;
            return;
        }
        if (wholeKeyboard_) {
            // Moving the strip resizes windows, so wait until the pointer has
            // settled on the other monitor.
            if (!elsewhereSince_) {
                elsewhereSince_ = now;
            }
            if (now - elsewhereSince_ < 1500) {
                pointerMoved_ = true;
                return;
            }
        }
        elsewhereSince_ = 0;
        followed_ = under;
        arrange_ = true;
    }

    // An auto-hiding taskbar has to slide out over the strip, not under it.
    static HWND BehindTaskbar(HMONITOR monitor) {
        for (const wchar_t* name : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
            HWND bar = nullptr;
            while ((bar = FindWindowExW(nullptr, bar, name, nullptr))) {
                if (MonitorFromWindow(bar, MONITOR_DEFAULTTONULL) == monitor &&
                    GetWindowLongW(bar, GWL_EXSTYLE) & WS_EX_TOPMOST) {
                    return bar;
                }
            }
        }
        return HWND_TOPMOST;
    }

    void Arrange(double now) {
        arrange_ = false;
        dirty_ = true;
        const HMONITOR monitor = ChooseMonitor();
        MONITORINFO info{};
        info.cbSize = sizeof(info);
        if (!GetMonitorInfoW(monitor, &info)) {
            followed_ = nullptr;  // It was unplugged. Look again soon.
            return;
        }
        UINT dpi = 96;
        UINT unused;
        GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpi, &unused);
        const float dpiScale = dpi / 96.f;

        // The strip stays while an app from the "never show" list is in front.
        // Otherwise all windows would jump on every switch.
        if (!paused_ && wholeKeyboard_) {
            keyboardScale_ = dpiScale * settings_->keyboardSize / 100;
            const float room = info.rcMonitor.right - info.rcMonitor.left -
                               2 * KeyboardView::kMargin * dpiScale;
            const float wanted = keyboardView_.Size(keyboardScale_).width;
            if (wanted > room) {
                keyboardScale_ *= room / wanted;
            }
            strip_.Reserve(
                window_, kMsgStrip, info.rcMonitor,
                std::lround(keyboardView_.Size(keyboardScale_).height +
                            2 * KeyboardView::kMargin * keyboardScale_));
            GetMonitorInfoW(monitor, &info);
        } else {
            strip_.Release();
            fullScreen_ = false;
        }

        showKeyboard_ = listening_ && wholeKeyboard_ && !fullScreen_;
        showCorner_ = (listening_ && !showKeyboard_) || now < noticeUntil_;
        if (showKeyboard_) {
            keyboard_->Place(strip_.rect(), BehindTaskbar(monitor));
        }
        if (showCorner_) {
            const RECT& area = fullScreen_ ? info.rcMonitor : info.rcWork;
            const std::wstring& position = settings_->position;
            style_.scale = dpiScale * settings_->cornerSize / 100;
            style_.top = position.starts_with(L"top");
            style_.align = position.ends_with(L"Left")     ? -1
                           : position.ends_with(L"Center") ? 0
                                                           : 1;
            const LONG margin = std::lround(10 * dpiScale);
            const LONG width =
                std::min(std::lround(CornerView::kWidth * style_.scale),
                         area.right - area.left - 2 * margin);
            const LONG height = std::min(
                std::lround(CornerView::HeightFor(settings_->lines) *
                            style_.scale),
                area.bottom - area.top - 2 * margin);
            const LONG x = style_.align < 0 ? area.left + margin
                           : style_.align > 0
                               ? area.right - margin - width
                               : (area.left + area.right - width) / 2;
            const LONG y = style_.top ? area.top + margin
                                      : area.bottom - margin - height;
            corner_->Place({x, y, x + width, y + height}, HWND_TOPMOST);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    // Drawing

    void ReadEffects() {
        effectsChanged_ = false;
        try {
            const winrt::Windows::UI::ViewManagement::UISettings ui;
            transparency_ = ui.AdvancedEffectsEnabled();
            animations_ = ui.AnimationsEnabled();
        } catch (const winrt::hresult_error&) {
            transparency_ = animations_ = true;
        }
    }

    void MakePainter() {
        if (!graphics_) {
            return;
        }
        const Theme theme = MakeTheme(*settings_);
        blur_ = theme.blur && transparency_ && corner_->canBlur();
        painter_ = std::make_unique<Painter>(graphics_->dwrite, theme,
                                             settings_->font, blur_);
        dirty_ = true;
    }

    void DropGraphics() {
        painter_.reset();
        ripples_.reset();
        keyboard_.reset();
        corner_.reset();
        graphics_.reset();
    }

    // The graphics driver can restart at any time. Then everything has to be
    // created again.
    void GraphicsFailed(HRESULT hr, double now) {
        Wh_Log(L"Graphics not available, trying again: %08X", hr);
        DropGraphics();
        retryAt_ = now + 2000;
    }

    void Update(double now) {
        gate_.Flush(feed_, now);
        feed_.Tick(now);
        ReleaseStuckKeys(now);
        FollowPointer(now);
        if (noticeUntil_ && now >= noticeUntil_) {
            noticeUntil_ = 0;
            arrange_ = true;
        }
        if (effectsChanged_) {
            ReadEffects();
            MakePainter();
        }
        try {
            if (!graphics_ && now >= retryAt_) {
                graphics_ = std::make_unique<Graphics>();
                corner_ = std::make_unique<Overlay>(*graphics_);
                keyboard_ = std::make_unique<Overlay>(*graphics_);
                ripples_ = std::make_unique<Ripples>(*graphics_);
                MakePainter();
                arrange_ = true;
            }
            if (graphics_) {
                ripples_->Tick(now);
                if (arrange_) {
                    Arrange(now);
                }
            }
        } catch (const winrt::hresult_error& error) {
            GraphicsFailed(error.code(), now);
        }
    }

    bool NeedsFrame(double now) const {
        return graphics_ && (dirty_ || moving_ || feed_.Animating(now) ||
                             feed_.revision() != drawnRevision_);
    }

    void DrawFrame(double now) {
        dirty_ = false;
        drawnRevision_ = feed_.revision();
        moving_ = false;
        try {
            if (showCorner_) {
                style_.animate = animations_;
                style_.dot = listening_;
                std::vector<Pane> panes;
                corner_->Paint([&](ID2D1DeviceContext* dc) {
                    painter_->Begin(dc);
                    moving_ = cornerView_.Draw(*painter_, feed_, style_,
                                               corner_->size(), now, panes);
                });
                corner_->SetGlass(panes, blur_);
            }
            if (showKeyboard_) {
                const D2D1_SIZE_F room = keyboard_->size();
                const D2D1_SIZE_F panel = keyboardView_.Size(keyboardScale_);
                std::vector<Pane> panes;
                keyboard_->Paint([&](ID2D1DeviceContext* dc) {
                    painter_->Begin(dc);
                    keyboardView_.Draw(
                        *painter_, feed_,
                        {std::floor((room.width - panel.width) / 2),
                         std::floor((room.height - panel.height) / 2)},
                        keyboardScale_, now, panes);
                });
                keyboard_->SetGlass(panes, blur_);
            }
            corner_->Show(showCorner_);
            keyboard_->Show(showKeyboard_);
        } catch (const winrt::hresult_error& error) {
            GraphicsFailed(error.code(), now);
        }
    }

    void WaitForNextFrame() {
        constexpr double kFrameMs = 12;  // Enough for 60 frames per second.
        do {
            const double before = NowMs();
            if (FAILED(DwmFlush()) || NowMs() - before < 1) {
                Sleep(8);
            }
        } while (NowMs() - lastFrame_ < kFrameMs);
        lastFrame_ = NowMs();
    }

    DWORD SleepTime(double now) const {
        double next = std::min(feed_.NextChange(), gate_.NextChange());
        if (!held_.empty()) {
            next = std::min(next, nextHeldCheck_);
        }
        if (noticeUntil_) {
            next = std::min(next, noticeUntil_);
        }
        if (pointerMoved_ && settings_->monitor == L"mouse") {
            next = std::min(next, nextFollow_);
        }
        next = std::min(next, graphics_ ? ripples_->NextChange() : retryAt_);
        if (next == kNever) {
            return INFINITE;
        }
        return static_cast<DWORD>(std::clamp(std::ceil(next - now), 1.0, 60000.0));
    }

    std::unique_ptr<Settings> settings_;
    HWND window_ = nullptr;
    UINT explorerStarted_ = 0;
    HWINEVENTHOOK foregroundHook_ = nullptr;
    winrt::Windows::System::DispatcherQueueController queue_{nullptr};
    std::optional<Combo> switchHotkey_;
    std::optional<Combo> pauseHotkey_;

    ShortcutNames names_;
    KeyFeed feed_{names_};
    InputGate gate_;
    std::unique_ptr<PasswordCheck> check_;
    std::unordered_map<uint16_t, uint16_t> held_;  // Slot to key code.
    double nextHeldCheck_ = 0;
    bool capsLock_ = false;
    HKL layout_ = nullptr;
    HWND front_ = nullptr;
    std::wstring frontPath_;  // Of the app in front, in lower case.

    bool startsWhole_ = false;
    bool wholeKeyboard_ = false;
    bool paused_ = false;
    bool hiddenApp_ = false;
    bool listening_ = false;
    bool fullScreen_ = false;
    double noticeUntil_ = 0;

    HMONITOR followed_ = nullptr;
    bool pointerMoved_ = false;
    double nextFollow_ = 0;
    double elsewhereSince_ = 0;

    std::unique_ptr<Graphics> graphics_;
    std::unique_ptr<Overlay> corner_;
    std::unique_ptr<Overlay> keyboard_;
    std::unique_ptr<Ripples> ripples_;
    std::unique_ptr<Painter> painter_;
    CornerView cornerView_;
    CornerView::Style style_;
    KeyboardView keyboardView_;
    float keyboardScale_ = 1;
    DockedStrip strip_;
    bool transparency_ = true;
    bool animations_ = true;
    bool effectsChanged_ = false;
    bool blur_ = false;
    bool arrange_ = true;
    bool showCorner_ = false;
    bool showKeyboard_ = false;
    bool dirty_ = true;
    bool moving_ = false;
    uint32_t drawnRevision_ = 0;
    double lastFrame_ = 0;
    double retryAt_ = 0;
};

////////////////////////////////////////////////////////////////////////////////
// Windhawk callbacks
////////////////////////////////////////////////////////////////////////////////

std::atomic<HWND> g_window = nullptr;
HANDLE g_thread = nullptr;

DWORD WINAPI AppThread(void* parameter) {
    std::unique_ptr<Settings> settings(static_cast<Settings*>(parameter));
    try {
        winrt::init_apartment(winrt::apartment_type::single_threaded);
        App app(std::move(settings));
        app.Start();
        g_window = app.window();
        // For settings that were changed in the meantime.
        PostMessageW(g_window, kMsgSettings, 0, 0);
        app.Run(g_stop);
        g_window = nullptr;
    } catch (const winrt::hresult_error& error) {
        g_window = nullptr;
        const HRESULT hr = error.code();
        Wh_Log(L"KeyLens can't run: %08X", hr);
    }
    return 0;
}

BOOL WhTool_ModInit() {
    Wh_Log(L">");
    auto settings = std::make_unique<Settings>(LoadSettings());
    g_thread = CreateThread(nullptr, 0, AppThread, settings.get(), 0, nullptr);
    if (!g_thread) {
        return FALSE;
    }
    settings.release();  // The thread owns it now.
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L">");
    auto settings = std::make_unique<Settings>(LoadSettings());
    {
        const std::lock_guard lock(g_settingsMutex);
        g_newSettings = std::move(settings);
    }
    if (const HWND window = g_window) {
        PostMessageW(window, kMsgSettings, 0, 0);
    }
}

void WhTool_ModUninit() {
    Wh_Log(L">");
    g_stop = true;
    if (const HWND window = g_window) {
        PostMessageW(window, kMsgStop, 0, 0);
    }
    if (g_thread) {
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}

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
