// ==WindhawkMod==
// @id              taskbar-audio-flipper
// @name            Taskbar Audio Flipper
// @description     A taskbar widget that switches between your speakers, headsets and microphones with a click, and turns a webcam on and off
// @version         1.7.0
// @author          Lucidic15
// @github          https://github.com/Lucidic15
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdiplus -lgdi32 -luser32 -lshell32 -lshcore -ldwmapi -ladvapi32 -lole32 -loleaut32 -luuid -lsetupapi -lcfgmgr32 -lversion -lruntimeobject
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Audio Flipper

![The widget on the taskbar, with its Output, Input and Webcam sections](https://raw.githubusercontent.com/Lucidic15/windhawk-mods/images/taskbar-audio-flipper/screenshot-1.3.png)

A taskbar widget, in the style of the Windows weather widget, for switching audio devices. It has
up to three sections, which you can each show or hide:

- **Output**: the active output device's icon, name and volume. Click it to switch to the next
  output (speakers → headset → monitor → …).
- **Input**: the same for your microphone.
- **Webcam**: the chosen webcam's name and whether it's on, with a camera icon. Click it to turn
  the webcam on or off.

On the Output and Input sections:

- **Hover**: a flyout opens above it with the device's name, a volume slider, and the device icon
  as a mute button, like the Windows 11 volume flyout. The output's has a volume mixer too: each
  app using the output, with its icon (click it to mute the app) and volume (scroll over it to
  turn it up or down), and a gear for Windows' volume mixer settings. **More volume settings** at
  the bottom opens Windows' Sound settings. To do without it, turn off **Show volume flyout on
  hover** in the menu.
- **Left-click**: switch to the next device.
- **Scroll**: turn the volume (or microphone level) up or down. To do without it, turn off
  **Change volume by scrolling** in the menu (scrolling over the volume flyout still works).
- **Middle-click**: mute / unmute.

After you change the output volume, the mod plays the Windows "Default Beep" ding at the new level,
like Windows' own volume slider. Turn it off with **Output → Ding when changing volume**.

Anywhere on the widget, **right-click** for the menu. The **Output**, **Input** and **Webcam** submenus each have a **Show on taskbar** switch for
their section, and the settings for it: picking a device directly, which devices are in the click
rotation, whether to switch the communications device too, and links to the Windows settings.

**Icons only**, in the menu, shows just the sections' icons, without the names, volume levels and
bars. Switching the output or input then shows its name in a popup for a moment (**Show popup on
change**, in the Output or Input submenu, turns that off). **Icon size**, also in the menu, makes the
icons smaller or larger.

**Position**, in the menu or the mod's settings (whichever you changed last), puts the widget left
of the notification area, of the Wi-Fi, volume and battery icons, or of the clock, where the
taskbar makes room for it. It can also go at the left end of the taskbar, over it, right of the
Widgets button: that's free when the taskbar's icons are centered.

**Show on**, in the menu or the mod's settings (**Show on display**, whichever you changed last),
puts the widget on another display's taskbar, when Windows shows the taskbar on all displays (**Show
my taskbar on all displays**, in Settings > Personalization > Taskbar > Taskbar behaviors). The menu
lists each display with its number and its monitor's name. The number is Windows' own for the
display, which may not be the one Settings > System > Display shows; a display chosen from the menu
stays with its monitor if Windows numbers the displays anew. While the chosen display has no taskbar
(it isn't connected, say), the widget is on the main display's, and it goes back once there is one.

**Change icons…**, at the end of the menu, picks other glyphs from the Windows icon font for the
widget's icons (each kind of device, muted, and the webcam), and for the icons of Taskbar Snipper
and Taskbar RDP Launcher when they're running. It also lists each active output and input, to give
one an icon of its own: to tell two microphones apart, say. **Default** gives it back its kind's.
**Change device icons…**, in the Output and Input submenus, opens it too. A device with an icon of
its own keeps it while muted, struck through.

Devices are shown with the name they have in the Windows Sound control panel, and a Fluent icon for
their kind (speakers, headphones, headset, monitor or microphone) in the taskbar's color, like the
rest of Windows 11, struck through while muted. To change a device's name, choose **Rename
devices…** in the **Output** or **Input** submenu, right-click a device, and choose **Properties**.

## Webcam on/off

Turn it on under **Webcam → Show on taskbar** and pick the webcam to control in the same menu. The
camera icon has a slash through it while the webcam is off; click it to switch. Windows has no way to
rename a webcam, but **Webcam → Rename…** gives it a name to show on the widget.

Turning the webcam off works like **Disable device** in Device Manager: no app can use it until it's
turned back on. It stays off after a restart, and after the mod is turned off or removed. To turn it
back on without the mod, open Device Manager, find the webcam under **Cameras** (or **Imaging
devices**), right-click it and choose **Enable device**.

Windows only lets administrators turn devices on and off, so each switch runs Microsoft's PnP Utility
(`pnputil.exe`) as administrator, which may show a Windows prompt asking to allow it, depending on
your User Account Control settings.

## Next to the other widgets

![Taskbar Snipper, Taskbar Audio Flipper and Taskbar RDP Launcher side by side on the taskbar](https://raw.githubusercontent.com/Lucidic15/windhawk-mods/images/taskbar-widgets/side-by-side.png)

From the left: [Taskbar Snipper](https://windhawk.net/mods/taskbar-snipper),
[Taskbar Audio Flipper](https://windhawk.net/mods/taskbar-audio-flipper) and
[Taskbar RDP Launcher](https://windhawk.net/mods/taskbar-rdp-launcher). With their mods running
too, widgets in the same position, on the same display, sit side by side, in that order;
right-click one and choose **Move left** or **Move right** to change it.

## Good to know

- The mod needs Windows 11, whose taskbar the widget is part of. The first time it starts,
  Windhawk downloads Microsoft's symbols for the taskbar, to find its way in; that can take a
  moment.
- On a taskbar made shorter (with Taskbar height and icon size, say), the widget shrinks to fit.

## Settings

The sections, the click rotation, the icons and the webcam settings are kept in the mod's storage, which
Windhawk removes along with the mod. The first time it runs, the mod takes on the settings of the
AudioFlipper app, if you have it (from `%APPDATA%\AudioFlipper\settings.txt`, which it doesn't
change). Use the app or the mod, not both: each shows its own widget.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- position: tray
  $name: Position
  $description: Where on the taskbar the widget goes. At the left end, it's over the taskbar, right of the Widgets button, which is free when the taskbar's icons are centered. The widget's right-click menu can change this too; whichever you changed last is used. The Taskbar Snipper and Taskbar RDP Launcher widgets in the same position, on the same display, sit beside it.
  $options:
  - tray: Left of the notification area
  - systemIcons: Left of the Wi-Fi, volume and battery icons
  - clock: Left of the clock
  - left: At the left end of the taskbar
- display: 0
  $name: Show on display
  $description: Which display's taskbar the widget is on, when Windows shows the taskbar on all displays. 0 is the main display; another display goes by Windows' number for it (n of its device name, DISPLAYn), which may not be the one Settings > System > Display shows. The widget's right-click menu lists each display's number under Show on. While that display has no taskbar, the widget is on the main display's. The menu can change this too; whichever you changed last is used.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shellscalingapi.h>
#include <dwmapi.h>
#include <sddl.h>
#include <mmdeviceapi.h>
#include <audiopolicy.h>
#include <endpointvolume.h>
#include <propidl.h>
#include <setupapi.h>
#include <cfgmgr32.h>
#include <dbt.h>
#include <gdiplus.h>

#undef GetCurrentTime  // winbase.h's, which XAML's headers have as a method.

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cwctype>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace {

// Where the widget goes among the Taskbar Snipper, Taskbar Audio Flipper and Taskbar RDP Launcher
// widgets in the same position on the taskbar, from the left, until it's moved from its menu.
constexpr int kWidgetOrder = 1;

}  // namespace

////////////////////////////////////////////////////////////////////////////////
// Shared by the Taskbar Audio Flipper, Taskbar RDP Launcher and Taskbar Snipper mods
// (the same code is in all three, each keeping the parts it uses): the widget in
// the taskbar, popups, menus, the text prompt, the mod's storage and launching
// programs.

namespace gp = Gdiplus;

namespace {

// ---------------------------------------------------------------------------
// Strings and files

std::wstring Trim(const std::wstring& text) {
    size_t start = 0;
    size_t end = text.size();
    while (start < end && iswspace(text[start])) {
        start++;
    }
    while (end > start && iswspace(text[end - 1])) {
        end--;
    }
    return text.substr(start, end - start);
}

bool EqualsIgnoreCase(const std::wstring& a, const std::wstring& b) {
    return _wcsicmp(a.c_str(), b.c_str()) == 0;
}

std::vector<std::wstring> Split(const std::wstring& text, wchar_t separator) {
    std::vector<std::wstring> parts;
    size_t start = 0;
    while (true) {
        size_t end = text.find(separator, start);
        std::wstring part = text.substr(start, end == std::wstring::npos ? std::wstring::npos : end - start);
        if (!part.empty()) {
            parts.push_back(part);
        }
        if (end == std::wstring::npos) {
            return parts;
        }
        start = end + 1;
    }
}

std::wstring Utf8ToWide(const std::string& text) {
    if (text.empty()) {
        return {};
    }
    int length = MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(), nullptr, 0);
    std::wstring wide(length, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), (int)text.size(), wide.data(), length);
    return wide;
}

std::wstring KnownFolder(REFKNOWNFOLDERID folder) {
    PWSTR path = nullptr;
    std::wstring result;
    if (SUCCEEDED(SHGetKnownFolderPath(folder, KF_FLAG_DEFAULT, nullptr, &path))) {
        result = path;
    }
    CoTaskMemFree(path);
    return result;
}

std::wstring WindowsFolder() {
    WCHAR path[MAX_PATH];
    UINT length = GetSystemWindowsDirectoryW(path, MAX_PATH);
    return length > 0 && length < MAX_PATH ? std::wstring(path, length) : L"C:\\Windows";
}

// System32, for starting the programs in it.
std::wstring SystemFolder() {
    return WindowsFolder() + L"\\System32";
}

bool ReadFileBytes(const std::wstring& path, std::string& bytes) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    LARGE_INTEGER size{};
    bool ok = GetFileSizeEx(file, &size) && size.QuadPart < 16 * 1024 * 1024;
    if (ok) {
        bytes.resize((size_t)size.QuadPart);
        DWORD read = 0;
        ok = bytes.empty() || (ReadFile(file, bytes.data(), (DWORD)bytes.size(), &read, nullptr) && read == bytes.size());
    }
    CloseHandle(file);
    return ok;
}

// Lines of a text file in UTF-8 or UTF-16 (with a byte order mark), as .NET reads them: the app's
// settings.txt to import.
bool ReadTextLines(const std::wstring& path, std::vector<std::wstring>& lines) {
    std::string bytes;
    if (!ReadFileBytes(path, bytes)) {
        return false;
    }
    std::wstring text;
    if (bytes.size() >= 2 && (unsigned char)bytes[0] == 0xFF && (unsigned char)bytes[1] == 0xFE) {
        text.assign((const wchar_t*)(bytes.data() + 2), (bytes.size() - 2) / 2);
    } else if (bytes.size() >= 3 && (unsigned char)bytes[0] == 0xEF && (unsigned char)bytes[1] == 0xBB &&
               (unsigned char)bytes[2] == 0xBF) {
        text = Utf8ToWide(bytes.substr(3));
    } else {
        text = Utf8ToWide(bytes);
    }
    lines.clear();
    std::wstring line;
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] == L'\r' || text[i] == L'\n') {
            if (text[i] == L'\r' && i + 1 < text.size() && text[i + 1] == L'\n') {
                i++;
            }
            lines.push_back(line);
            line.clear();
        } else {
            line += text[i];
        }
    }
    if (!line.empty()) {
        lines.push_back(line);
    }
    return true;
}

// "key=value" lines, as in the apps' settings.txt files.
std::vector<std::pair<std::wstring, std::wstring>> ReadSettingsFile(const std::wstring& path) {
    std::vector<std::pair<std::wstring, std::wstring>> entries;
    std::vector<std::wstring> lines;
    if (!ReadTextLines(path, lines)) {
        return entries;
    }
    for (const std::wstring& line : lines) {
        size_t separator = line.find(L'=');
        if (line.empty() || line[0] == L'#' || separator == std::wstring::npos || separator == 0) {
            continue;
        }
        entries.emplace_back(Trim(line.substr(0, separator)), Trim(line.substr(separator + 1)));
    }
    return entries;
}

bool ParseBool(const std::wstring& value, bool fallback) {
    if (EqualsIgnoreCase(value, L"true")) {
        return true;
    }
    if (EqualsIgnoreCase(value, L"false")) {
        return false;
    }
    return fallback;
}

// ---------------------------------------------------------------------------
// The mod's storage. Windhawk keeps one for the whole PC (and removes it with the mod), while the
// mod runs separately for each signed-in Windows user, so each user's values are kept apart under
// their SID.

namespace Storage {

std::wstring ReadUserSid() {
    std::wstring sid;
    HANDLE token = nullptr;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        alignas(TOKEN_USER) BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
        DWORD size = 0;
        PWSTR text = nullptr;
        if (GetTokenInformation(token, TokenUser, buffer, sizeof(buffer), &size) &&
            ConvertSidToStringSidW(((TOKEN_USER*)buffer)->User.Sid, &text)) {
            sid = text;
            LocalFree(text);
        }
        CloseHandle(token);
    }
    return sid.empty() ? L"User" : sid;
}

// The user's SID, which stays the same for as long as the mod runs.
const std::wstring& UserSid() {
    static const std::wstring sid = ReadUserSid();
    return sid;
}

std::wstring ValueName(const wchar_t* name) {
    return UserSid() + L"." + name;
}

int GetInt(const wchar_t* name, int fallback) {
    return Wh_GetIntValue(ValueName(name).c_str(), fallback);
}

bool SetInt(const wchar_t* name, int value) {
    return Wh_SetIntValue(ValueName(name).c_str(), value);
}

std::wstring GetString(const wchar_t* name) {
    std::vector<WCHAR> buffer(8 * 1024);  // A webcam's ID and name, and lists of a few device IDs.
    size_t length = Wh_GetStringValue(ValueName(name).c_str(), buffer.data(), buffer.size());
    return std::wstring(buffer.data(), std::min(length, buffer.size()));
}

bool SetString(const wchar_t* name, const std::wstring& value) {
    return Wh_SetStringValue(ValueName(name).c_str(), value.c_str());
}

void Delete(const wchar_t* name) {
    Wh_DeleteValue(ValueName(name).c_str());
}

}  // namespace Storage

// ---------------------------------------------------------------------------
// Windows settings and processes

bool ReadUserFlag(const wchar_t* key, const wchar_t* valueName, bool fallback) {
    DWORD value = 0;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER, key, valueName, RRF_RT_REG_DWORD, nullptr, &value, &size) != ERROR_SUCCESS) {
        return fallback;
    }
    return value != 0;
}

// The Windows setting the popups follow. It's read once, and again when Windows says a setting
// changed (WM_SETTINGCHANGE), rather than on every paint.
struct ShellSettings {
    bool lightApps = true;  // "Choose your default app mode".

    static ShellSettings Read() {
        const wchar_t* personalize = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
        ShellSettings settings;
        settings.lightApps = ReadUserFlag(personalize, L"AppsUseLightTheme", true);
        return settings;
    }
};

ShellSettings& CurrentShellSettings() {
    static ShellSettings settings = ShellSettings::Read();
    return settings;
}

void RefreshShellSettings() {
    CurrentShellSettings() = ShellSettings::Read();
}

bool AppsUseLightTheme() {
    return CurrentShellSettings().lightApps;
}

// Whether this process runs as administrator (Explorer doesn't; the app can).
bool IsProcessElevated() {
    static int elevated = -1;
    if (elevated < 0) {
        elevated = 0;
        HANDLE token = nullptr;
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
            TOKEN_ELEVATION elevation{};
            DWORD size = 0;
            if (GetTokenInformation(token, TokenElevation, &elevation, sizeof(elevation), &size)) {
                elevated = elevation.TokenIsElevated ? 1 : 0;
            }
            CloseHandle(token);
        }
    }
    return elevated == 1;
}

// Starts a program, hidden if asked. Returns its process handle (to close) in *process when asked for.
bool Launch(const std::wstring& exe, const std::wstring& arguments, bool hidden = false, HANDLE* process = nullptr) {
    std::wstring commandLine = L"\"" + exe + L"\"" + (arguments.empty() ? L"" : L" " + arguments);
    std::vector<wchar_t> commandBuffer(commandLine.begin(), commandLine.end());
    commandBuffer.push_back(L'\0');
    STARTUPINFOW startup{sizeof(startup)};
    if (hidden) {
        startup.dwFlags = STARTF_USESHOWWINDOW;
        startup.wShowWindow = SW_HIDE;
    }
    PROCESS_INFORMATION info{};
    if (!CreateProcessW(exe.c_str(), commandBuffer.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &startup, &info)) {
        return false;
    }
    CloseHandle(info.hThread);
    if (process) {
        *process = info.hProcess;
    } else {
        CloseHandle(info.hProcess);
    }
    return true;
}

// Opens a URI like ms-settings:sound, as Explorer would.
bool OpenWithShell(const std::wstring& target) {
    return (INT_PTR)ShellExecuteW(nullptr, L"open", target.c_str(), nullptr, nullptr, SW_SHOWNORMAL) > 32;
}

// ---------------------------------------------------------------------------
// Displays

UINT DpiForPoint(POINT point) {
    UINT dpiX = 96;
    UINT dpiY = 96;
    if (FAILED(GetDpiForMonitor(MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST), MDT_EFFECTIVE_DPI, &dpiX, &dpiY))) {
        return 96;
    }
    return dpiX;
}

// ---------------------------------------------------------------------------
// Drawing

gp::Color Argb(int a, int r, int g, int b) {
    return gp::Color((BYTE)a, (BYTE)r, (BYTE)g, (BYTE)b);
}

// A rectangle with fully rounded ends.
void FillPill(gp::Graphics& graphics, const gp::Color& color, const gp::RectF& rect) {
    if (rect.Width <= 0 || rect.Height <= 0) {
        return;
    }
    float diameter = std::min(rect.Width, rect.Height);
    gp::GraphicsPath path;
    path.AddArc(rect.X, rect.Y, diameter, diameter, 90, 180);
    path.AddArc(rect.GetRight() - diameter, rect.Y, diameter, diameter, 270, 180);
    path.CloseFigure();
    gp::SolidBrush brush(color);
    graphics.FillPath(&brush, &path);
}

// The Windows icon font: Segoe Fluent Icons on Windows 11, Segoe MDL2 Assets on Windows 10.
const wchar_t* IconFontName() {
    static std::wstring name;
    static bool looked = false;
    if (!looked) {
        looked = true;
        for (const wchar_t* candidate : {L"Segoe Fluent Icons", L"Segoe MDL2 Assets"}) {
            gp::FontFamily family(candidate);
            if (family.IsAvailable()) {
                name = candidate;
                break;
            }
        }
    }
    return name.empty() ? nullptr : name.c_str();
}

const wchar_t* const kGlyphWarning = L"\uE7BA";

// Draws an icon-font glyph scaled to fit and centered in the target.
void DrawGlyph(gp::Graphics& graphics, const wchar_t* glyph, const gp::RectF& target, const gp::Color& color) {
    const wchar_t* fontName = IconFontName();
    gp::FontFamily family(fontName ? fontName : L"Segoe UI Symbol");
    gp::GraphicsPath path;
    path.AddString(fontName ? glyph : L"!", -1, &family, gp::FontStyleRegular, 100.0f, gp::PointF(0, 0),
                   gp::StringFormat::GenericTypographic());
    gp::RectF bounds;
    path.GetBounds(&bounds);
    if (bounds.Width <= 0 || bounds.Height <= 0) {
        return;
    }
    float scale = std::min(target.Width / bounds.Width, target.Height / bounds.Height);
    gp::Matrix transform;
    transform.Translate(target.X + (target.Width - bounds.Width * scale) / 2,
                        target.Y + (target.Height - bounds.Height * scale) / 2);
    transform.Scale(scale, scale);
    transform.Translate(-bounds.X, -bounds.Y);
    path.Transform(&transform);
    gp::SolidBrush brush(color);
    graphics.FillPath(&brush, &path);
}

enum class TextAlign { Left, Center, Right };

// One line of text, vertically centered in the rectangle; cut short with "…" when trim is set,
// otherwise never clipped.
void DrawTextLine(gp::Graphics& graphics, const std::wstring& text, const gp::Font& font, const gp::Color& color,
                  const gp::RectF& rect, TextAlign align = TextAlign::Left, bool trim = true) {
    gp::StringFormat format(trim ? gp::StringFormatFlagsNoWrap : gp::StringFormatFlagsNoWrap | gp::StringFormatFlagsNoClip);
    format.SetTrimming(trim ? gp::StringTrimmingEllipsisCharacter : gp::StringTrimmingNone);
    format.SetLineAlignment(gp::StringAlignmentCenter);
    format.SetAlignment(align == TextAlign::Left ? gp::StringAlignmentNear
                        : align == TextAlign::Center ? gp::StringAlignmentCenter
                                                     : gp::StringAlignmentFar);
    gp::SolidBrush brush(color);
    graphics.DrawString(text.c_str(), (INT)text.size(), &font, rect, &format, &brush);
}

// Text wrapped over as many lines as fit, cut short with "…".
void DrawTextBlock(gp::Graphics& graphics, const std::wstring& text, const gp::Font& font, const gp::Color& color,
                   const gp::RectF& rect) {
    gp::StringFormat format(gp::StringFormatFlagsLineLimit);
    format.SetTrimming(gp::StringTrimmingEllipsisWord);
    gp::SolidBrush brush(color);
    graphics.DrawString(text.c_str(), (INT)text.size(), &font, rect, &format, &brush);
}

std::unique_ptr<gp::Font> MakeFont(const wchar_t* family, float pixels) {
    return std::make_unique<gp::Font>(family, pixels, gp::FontStyleRegular, gp::UnitPixel);
}

// Popup colors for the "default app mode" (light or dark) chosen in Windows.
struct Palette {
    gp::Color background, foreground, secondary, accent, track, border;

    static Palette Current() {
        if (AppsUseLightTheme()) {
            return {Argb(255, 243, 243, 243), Argb(255, 27, 27, 27), Argb(255, 96, 96, 96),
                    Argb(255, 0, 95, 184), Argb(255, 196, 196, 196), Argb(255, 213, 213, 213)};
        }
        return {Argb(255, 32, 32, 32), Argb(255, 255, 255, 255), Argb(255, 197, 197, 197),
                Argb(255, 96, 205, 255), Argb(255, 80, 80, 80), Argb(255, 58, 58, 58)};
    }
};

// ---------------------------------------------------------------------------
// Window classes

// The window procedure of RegisterForwardingClass: forwards messages to the object of type T
// passed as the creation parameter, calling T::HandleMessage.
template <typename T>
LRESULT CALLBACK ForwardingWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_NCCREATE) {
        auto create = (CREATESTRUCTW*)lParam;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)create->lpCreateParams);
        ((T*)create->lpCreateParams)->hwnd_ = hwnd;
    }
    auto self = (T*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    if (self) {
        LRESULT result = 0;
        if (self->HandleMessage(message, wParam, lParam, result)) {
            return result;
        }
    }
    if (message == WM_NCDESTROY) {
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        if (self) {
            self->hwnd_ = nullptr;
        }
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

// The mod's own module (its DLL), which its window classes belong to.
HINSTANCE ModuleInstance() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&ModuleInstance, &module);
    return module;
}

// The window classes registered so far, to unregister when the UI thread ends.
std::vector<std::wstring>& RegisteredClasses() {
    static std::vector<std::wstring> classes;
    return classes;
}

// Registers a window class whose windows forward their messages to an object of type T, passed
// as the creation parameter. Returns its name, or null if it couldn't be registered.
template <typename T>
const wchar_t* RegisterForwardingClass(const wchar_t* name) {
    std::vector<std::wstring>& classes = RegisteredClasses();
    if (std::find(classes.begin(), classes.end(), name) != classes.end()) {
        return name;
    }
    WNDCLASSEXW windowClass{sizeof(windowClass)};
    windowClass.hInstance = ModuleInstance();
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.lpszClassName = name;
    windowClass.lpfnWndProc = ForwardingWindowProc<T>;
    if (!RegisterClassExW(&windowClass)) {
        Wh_Log(L"Couldn't register window class %s: error %u", name, GetLastError());
        return nullptr;
    }
    classes.push_back(name);
    return name;
}

void UnregisterWindowClasses() {
    for (const std::wstring& name : RegisteredClasses()) {
        UnregisterClassW(name.c_str(), ModuleInstance());
    }
    RegisteredClasses().clear();
}

// A hidden window for timers and for results posted back from worker threads.
class MessageWindow {
public:
    std::function<void(UINT message, WPARAM wParam, LPARAM lParam)> onMessage;
    std::function<void(UINT_PTR timer)> onTimer;

    bool Create(const wchar_t* className) {
        if (const wchar_t* registered = RegisterForwardingClass<MessageWindow>(className)) {
            CreateWindowExW(0, registered, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, ModuleInstance(), this);
        }
        return hwnd_ != nullptr;
    }

    ~MessageWindow() {
        if (hwnd_) {
            DestroyWindow(hwnd_);
        }
    }

    HWND Handle() const { return hwnd_; }

    bool HandleMessage(UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result) {
        if (message == WM_TIMER) {
            if (onTimer) {
                onTimer(wParam);
            }
            return true;
        }
        if (message >= WM_APP && message < 0xC000) {
            if (onMessage) {
                onMessage(message, wParam, lParam);
            }
            return true;
        }
        return false;
    }

    HWND hwnd_ = nullptr;
};

// ---------------------------------------------------------------------------
// Popups

// Base for the popups: a borderless, always-on-top window that never takes focus (so it doesn't
// interrupt typing), with Windows 11 rounded corners. Painted double-buffered with GDI+.
class PopupWindow {
public:
    virtual ~PopupWindow() {
        if (hwnd_) {
            DestroyWindow(hwnd_);
        }
    }

    bool Visible() const { return hwnd_ && IsWindowVisible(hwnd_); }

    void Hide() {
        if (Visible()) {
            ShowWindow(hwnd_, SW_HIDE);
        }
    }

    int Px(float value) const { return (int)std::nearbyint(value * scale_); }  // Halves to even, like the apps' Math.Round.

    bool HandleMessage(UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result) {
        switch (message) {
            case WM_MOUSEACTIVATE:
                result = MA_NOACTIVATE;
                return true;
            case WM_ERASEBKGND:
                result = 1;
                return true;
            case WM_PAINT: {
                PAINTSTRUCT paint;
                HDC dc = BeginPaint(hwnd_, &paint);
                RECT client;
                GetClientRect(hwnd_, &client);
                int width = client.right;
                int height = client.bottom;
                if (width > 0 && height > 0) {
                    HDC memory = CreateCompatibleDC(dc);
                    HBITMAP bitmap = CreateCompatibleBitmap(dc, width, height);
                    HGDIOBJ previous = SelectObject(memory, bitmap);
                    {
                        gp::Graphics graphics(memory);
                        graphics.SetSmoothingMode(gp::SmoothingModeAntiAlias);
                        graphics.SetTextRenderingHint(gp::TextRenderingHintClearTypeGridFit);
                        Palette colors = Palette::Current();
                        graphics.Clear(colors.background);
                        Paint(graphics, width, height, colors);
                        if (!roundedByWindows_) {
                            gp::Pen pen(colors.border, 1);
                            graphics.DrawRectangle(&pen, 0, 0, width - 1, height - 1);
                        }
                    }
                    BitBlt(dc, 0, 0, width, height, memory, 0, 0, SRCCOPY);
                    SelectObject(memory, previous);
                    DeleteObject(bitmap);
                    DeleteDC(memory);
                }
                EndPaint(hwnd_, &paint);
                return true;
            }
            case WM_LBUTTONDOWN:
                SetCapture(hwnd_);  // For the button's release.
                return true;
            case WM_LBUTTONUP:
                if (GetCapture() == hwnd_) {
                    ReleaseCapture();
                }
                OnMouseUp({GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});
                return true;
            case WM_TIMER:
                OnTimer(wParam);
                return true;
        }
        return false;
    }

    HWND hwnd_ = nullptr;

protected:
    bool CreatePopup(const wchar_t* className) {
        if (const wchar_t* registered = RegisterForwardingClass<PopupWindow>(className)) {
            CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, registered, L"", WS_POPUP, 0, 0, 1, 1, nullptr,
                            nullptr, ModuleInstance(), this);
        }
        if (!hwnd_) {
            return false;
        }
        // Windows 11 rounded corners; fails harmlessly on Windows 10.
        DWORD preference = DWMWCP_ROUND;
        roundedByWindows_ = SUCCEEDED(DwmSetWindowAttribute(hwnd_, DWMWA_WINDOW_CORNER_PREFERENCE, &preference, sizeof(preference)));
        return true;
    }

    // Sizes the popup in logical pixels for the monitor at the point, and puts it at (x, y).
    void Place(int x, int y, int logicalWidth, int logicalHeight) {
        SetWindowPos(hwnd_, HWND_TOPMOST, x, y, Px((float)logicalWidth), Px((float)logicalHeight), SWP_NOACTIVATE);
    }

    void SetScaleFor(POINT point) {
        float scale = DpiForPoint(point) / 96.0f;
        if (scale != scale_) {
            scale_ = scale;
            OnScaleChanged();
        }
    }

    void ShowNoActivate() {
        if (!IsWindowVisible(hwnd_)) {
            ShowWindow(hwnd_, SW_SHOWNOACTIVATE);
        }
        InvalidateRect(hwnd_, nullptr, FALSE);
    }

    virtual void Paint(gp::Graphics& graphics, int width, int height, const Palette& colors) = 0;
    virtual void OnScaleChanged() {}
    virtual void OnMouseUp(POINT point) {}
    virtual void OnTimer(UINT_PTR timer) {}

    float scale_ = 1;
    bool roundedByWindows_ = false;
};

// The small popup in the bottom corner with a title and a line or two of detail, which hides
// itself after a moment. An icon callback can draw something other than a warning sign, and
// level (0-100) adds a level bar instead of the detail.
class MessagePopup : public PopupWindow {
public:
    struct Content {
        std::wstring title;
        std::wstring detail;
        std::function<void(gp::Graphics&, const gp::RectF&, const gp::Color&)> icon;
        int level = -1;
        bool levelMuted = false;
    };

    bool Create() { return CreatePopup(L"WidgetMessagePopup"); }

    void Show(const Content& content, int visibleMilliseconds = 4000) {
        content_ = content;
        POINT cursor;
        GetCursorPos(&cursor);
        SetScaleFor(cursor);
        // Bottom-right of the screen that was clicked on, just above the taskbar.
        MONITORINFO info{sizeof(info)};
        GetMonitorInfoW(MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST), &info);
        int width = Px(kWidth);
        int height = Px(kHeight);
        Place(info.rcWork.right - width - Px(12), info.rcWork.bottom - height - Px(12), kWidth, kHeight);
        ShowNoActivate();
        SetTimer(hwnd_, 1, visibleMilliseconds, nullptr);
    }

    void ShowMessage(const std::wstring& title, const std::wstring& detail) {
        Content content;
        content.title = title;
        content.detail = detail;
        Show(content);
    }

protected:
    static constexpr int kWidth = 360;
    static constexpr int kHeight = 84;

    void OnScaleChanged() override {
        titleFont_ = MakeFont(L"Segoe UI Semibold", 14.0f * scale_);
        detailFont_ = MakeFont(L"Segoe UI", 12.0f * scale_);
    }

    void OnTimer(UINT_PTR timer) override {
        KillTimer(hwnd_, timer);
        Hide();
    }

    void OnMouseUp(POINT point) override { Hide(); }

    void Paint(gp::Graphics& graphics, int width, int height, const Palette& colors) override {
        if (!titleFont_) {
            OnScaleChanged();
        }
        gp::RectF iconBounds((float)Px(18), (float)Px(26), (float)Px(32), (float)Px(32));
        if (content_.icon) {
            content_.icon(graphics, iconBounds, colors.foreground);
        } else {
            DrawGlyph(graphics, kGlyphWarning, gp::RectF(iconBounds.X, iconBounds.Y + Px(2), (float)Px(28), (float)Px(28)), colors.foreground);
        }
        float textLeft = (float)Px(66);
        float textWidth = width - textLeft - Px(18);
        DrawTextLine(graphics, content_.title, *titleFont_, colors.foreground, gp::RectF(textLeft, (float)Px(12), textWidth, (float)Px(24)));
        if (content_.level >= 0) {
            float labelWidth = (float)Px(48);
            DrawTextLine(graphics, content_.levelMuted ? L"Muted" : std::to_wstring(content_.level) + L"%", *detailFont_,
                         colors.secondary, gp::RectF(width - Px(18) - labelWidth, (float)Px(40), labelWidth, (float)Px(22)), TextAlign::Right);
            gp::RectF bar(textLeft, (float)Px(49), textWidth - labelWidth - Px(10), (float)Px(4));
            FillPill(graphics, colors.track, bar);
            if (!content_.levelMuted) {
                FillPill(graphics, colors.accent, gp::RectF(bar.X, bar.Y, bar.Width * std::min(100, content_.level) / 100.0f, bar.Height));
            }
        } else {
            DrawTextBlock(graphics, content_.detail, *detailFont_, colors.secondary,
                          gp::RectF(textLeft, (float)Px(38), textWidth, (float)Px(36)));
        }
    }

    Content content_;
    std::unique_ptr<gp::Font> titleFont_;
    std::unique_ptr<gp::Font> detailFont_;
};

// ---------------------------------------------------------------------------
// Dialogs

// An invisible, always-on-top window in the middle of the screen with the mouse, to open dialogs
// over: they then come up in front, where the mouse is, rather than behind other windows.
class DialogOwner {
public:
    DialogOwner() {
        // Like a WinForms dialog, keeps the thread's other windows (its popups) from taking clicks
        // while it's open. The widget, on the taskbar's thread, still takes them: what it asks for
        // is looked up again once the dialog closes.
        EnumThreadWindows(GetCurrentThreadId(), DisableWindow, (LPARAM)&disabled_);
        POINT cursor;
        GetCursorPos(&cursor);
        MONITORINFO info{sizeof(info)};
        GetMonitorInfoW(MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST), &info);
        int x = (info.rcWork.left + info.rcWork.right) / 2;
        int y = (info.rcWork.top + info.rcWork.bottom) / 2;
        hwnd_ = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_LAYERED, L"STATIC", L"", WS_POPUP, x, y, 1, 1,
                                nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (hwnd_) {
            SetLayeredWindowAttributes(hwnd_, 0, 0, LWA_ALPHA);
            ShowWindow(hwnd_, SW_SHOWNOACTIVATE);
            SetForegroundWindow(hwnd_);
        }
    }

    ~DialogOwner() {
        for (HWND window : disabled_) {
            if (IsWindow(window)) {
                EnableWindow(window, TRUE);
            }
        }
        if (hwnd_) {
            DestroyWindow(hwnd_);
        }
    }

    HWND Handle() const { return hwnd_; }

private:
    static BOOL CALLBACK DisableWindow(HWND window, LPARAM data) {
        if (IsWindowEnabled(window)) {
            EnableWindow(window, FALSE);
            ((std::vector<HWND>*)data)->push_back(window);
        }
        return TRUE;
    }

    HWND hwnd_ = nullptr;
    std::vector<HWND> disabled_;
};

enum { kPromptLabelId = 100, kPromptEditId = 101 };

struct PromptState {
    const std::wstring* title;
    const std::wstring* prompt;
    const std::wstring* text;
    bool allowSpaces;
    bool allowEmpty;
    std::wstring result;
};

std::wstring PromptText(HWND dialog) {
    HWND edit = GetDlgItem(dialog, kPromptEditId);
    int length = GetWindowTextLengthW(edit);
    std::wstring text(length, L'\0');
    GetWindowTextW(edit, text.data(), length + 1);
    return Trim(text);
}

// Allows OK only for text that fits (not empty, no spaces, when that's asked for).
void ValidatePrompt(HWND dialog) {
    auto state = (PromptState*)GetWindowLongPtrW(dialog, DWLP_USER);
    std::wstring text = PromptText(dialog);
    bool ok = (state->allowEmpty || !text.empty()) &&
              (state->allowSpaces || std::none_of(text.begin(), text.end(), [](wchar_t c) { return iswspace(c) != 0; }));
    EnableWindow(GetDlgItem(dialog, IDOK), ok);
}

INT_PTR CALLBACK PromptDialogProc(HWND dialog, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_INITDIALOG: {
            auto state = (PromptState*)lParam;
            SetWindowLongPtrW(dialog, DWLP_USER, (LONG_PTR)state);
            SetWindowTextW(dialog, state->title->c_str());
            SetDlgItemTextW(dialog, kPromptLabelId, state->prompt->c_str());
            SetDlgItemTextW(dialog, kPromptEditId, state->text->c_str());
            ValidatePrompt(dialog);
            SetForegroundWindow(dialog);
            HWND edit = GetDlgItem(dialog, kPromptEditId);
            SetFocus(edit);
            SendMessageW(edit, EM_SETSEL, 0, -1);
            return FALSE;
        }
        case WM_COMMAND:
            if (LOWORD(wParam) == kPromptEditId && HIWORD(wParam) == EN_CHANGE) {
                ValidatePrompt(dialog);
            } else if (LOWORD(wParam) == IDOK) {
                ((PromptState*)GetWindowLongPtrW(dialog, DWLP_USER))->result = PromptText(dialog);
                EndDialog(dialog, IDOK);
            } else if (LOWORD(wParam) == IDCANCEL) {
                EndDialog(dialog, IDCANCEL);
            }
            return TRUE;
    }
    return FALSE;
}

// Asks for a line of text in a small dialog. Returns nothing if cancelled.
std::optional<std::wstring> PromptForText(const std::wstring& title, const std::wstring& prompt,
                                          const std::wstring& acceptText, const std::wstring& initialText,
                                          bool allowSpaces, bool allowEmpty) {
    // An in-memory dialog template: a label, an edit box and two buttons, in dialog units.
    std::vector<WORD> buffer;
    auto addWord = [&](WORD word) { buffer.push_back(word); };
    auto addDword = [&](DWORD dword) {
        addWord(LOWORD(dword));
        addWord(HIWORD(dword));
    };
    auto addString = [&](const wchar_t* text) {
        for (; *text; text++) {
            addWord(*text);
        }
        addWord(0);
    };
    auto alignDword = [&]() {
        if (buffer.size() % 2) {
            addWord(0);
        }
    };
    auto addItem = [&](DWORD style, short x, short y, short cx, short cy, WORD id, WORD classAtom, const wchar_t* text) {
        alignDword();
        addDword(style | WS_CHILD | WS_VISIBLE);
        addDword(0);
        addWord(x);
        addWord(y);
        addWord(cx);
        addWord(cy);
        addWord(id);
        addWord(0xFFFF);
        addWord(classAtom);
        addString(text);
        addWord(0);
    };

    addDword(DS_SETFONT | DS_MODALFRAME | DS_CENTER | WS_POPUP | WS_CAPTION | WS_SYSMENU);
    addDword(WS_EX_TOPMOST);
    addWord(4);
    addWord(0);
    addWord(0);
    addWord(280);
    addWord(80);
    addWord(0);  // No menu.
    addWord(0);  // Default class.
    addString(L"");
    addWord(9);
    addString(L"Segoe UI");
    addItem(SS_LEFT, 7, 7, 266, 22, kPromptLabelId, 0x0082, L"");
    addItem(ES_AUTOHSCROLL | WS_BORDER | WS_TABSTOP, 7, 32, 266, 14, kPromptEditId, 0x0081, L"");
    addItem(BS_DEFPUSHBUTTON | WS_TABSTOP, 161, 56, 54, 15, IDOK, 0x0080, acceptText.c_str());
    addItem(BS_PUSHBUTTON | WS_TABSTOP, 219, 56, 54, 15, IDCANCEL, 0x0080, L"Cancel");

    PromptState state{&title, &prompt, &initialText, allowSpaces, allowEmpty, {}};

    DialogOwner owner;
    INT_PTR result = DialogBoxIndirectParamW(GetModuleHandleW(nullptr), (LPCDLGTEMPLATEW)buffer.data(), owner.Handle(),
                                             PromptDialogProc, (LPARAM)&state);
    if (result != IDOK) {
        return std::nullopt;
    }
    return state.result;
}

// ---------------------------------------------------------------------------
// Taskbar

// Explorer's taskbar, if it's this process's.
HWND OwnTaskbar() {
    for (HWND window = FindWindowExW(nullptr, nullptr, L"Shell_TrayWnd", nullptr); window;
         window = FindWindowExW(nullptr, window, L"Shell_TrayWnd", nullptr)) {
        DWORD process = 0;
        GetWindowThreadProcessId(window, &process);
        if (process == GetCurrentProcessId()) {
            return window;
        }
    }
    return nullptr;
}

// The taskbars of the displays other than the main one, when Windows shows the taskbar on all
// displays.
std::vector<HWND> OtherTaskbars() {
    std::vector<HWND> taskbars;
    for (HWND window = FindWindowExW(nullptr, nullptr, L"Shell_SecondaryTrayWnd", nullptr); window;
         window = FindWindowExW(nullptr, window, L"Shell_SecondaryTrayWnd", nullptr)) {
        DWORD process = 0;
        GetWindowThreadProcessId(window, &process);
        if (process == GetCurrentProcessId()) {
            taskbars.push_back(window);
        }
    }
    return taskbars;
}

// The taskbar the widget is in, or going into (the main display's or another's), for the app's
// thread to know; null while it's in none.
std::atomic<HWND> g_widgetTaskbar{nullptr};

// Whether the process is an Explorer.
bool IsExplorerProcess(DWORD processId) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return false;
    }
    WCHAR path[MAX_PATH];
    DWORD length = MAX_PATH;
    bool explorer = false;
    if (QueryFullProcessImageNameW(process, 0, path, &length)) {
        const wchar_t* name = wcsrchr(path, L'\\');
        explorer = _wcsicmp(name ? name + 1 : path, L"explorer.exe") == 0;
    }
    CloseHandle(process);
    return explorer;
}

// Whether this is the Explorer with the taskbar, or (while Explorer is starting) about to have it.
// Windhawk loads the mod into every Explorer process, folder windows' ("Launch folder windows in a
// separate process", started with "/factory,") too, and those never have it. Other apps'
// Shell_TrayWnd windows don't count: taskbar replacements such as RetroBar make one.
bool InTaskbarProcess() {
    std::wstring commandLine = GetCommandLineW();
    std::transform(commandLine.begin(), commandLine.end(), commandLine.begin(), towlower);
    if (commandLine.find(L"/factory,") != std::wstring::npos) {
        return false;
    }
    if (OwnTaskbar()) {
        return true;
    }
    for (HWND window = FindWindowExW(nullptr, nullptr, L"Shell_TrayWnd", nullptr); window;
         window = FindWindowExW(nullptr, window, L"Shell_TrayWnd", nullptr)) {
        DWORD process = 0;
        GetWindowThreadProcessId(window, &process);
        if (IsExplorerProcess(process)) {
            return false;  // Another Explorer has it.
        }
    }
    return true;
}

UINT TaskbarCreatedMessage() {
    static const UINT message = RegisterWindowMessageW(L"TaskbarCreated");
    return message;
}

// ---------------------------------------------------------------------------
// The widget's icons, which can be given other glyphs. Each mod keeps its own in its storage;
// Change icons… in any of the widgets' menus opens one picker for the icons of every widget running
// in Explorer. The widgets find each other by their owner windows, which carry kWindowProperty, and
// ask each other for their icons, and set them, with WM_COPYDATA.

namespace WidgetIcons {

// An icon of the widget's that can be given another glyph.
struct Icon {
    const wchar_t* id;    // Its name in the mod's storage, and between the widgets.
    const wchar_t* name;  // What the picker calls it.
    wchar_t glyph;        // Its own glyph, unless another is chosen.
};

constexpr size_t kMaxIcons = 16;
constexpr const wchar_t* kWindowProperty = L"TaskbarWidgets.Icons";

// What the widgets send each other's owner windows, as WM_COPYDATA's dwData, with UTF-16 text.
constexpr ULONG_PTR kQuery = 0x54574951;  // Asks for the widget's icons, which come back as kList.
constexpr ULONG_PTR kList = 0x5457494C;   // The widget's name and order, then its icons, a line each.
constexpr ULONG_PTR kSet = 0x54574953;    // An icon's ID and its new glyph (0 for its own).

// A glyph of the Windows icon font, whose characters are all in Unicode's private use area.
bool IsGlyph(int glyph) {
    return glyph >= 0xE000 && glyph <= 0xF8FF;
}

const wchar_t* g_widgetName = L"";
int g_widgetOrder = 0;
std::span<const Icon> g_icons;
std::atomic<wchar_t> g_glyphs[kMaxIcons];  // The icons' glyphs now, read on any thread.

std::wstring StorageName(const Icon& icon) {
    return std::wstring(L"Icon.") + icon.id;
}

// Takes on the widget's icons, with the glyphs chosen for them (as the mod starts).
void Load(const wchar_t* widgetName, int widgetOrder, std::span<const Icon> icons) {
    g_widgetName = widgetName;
    g_widgetOrder = widgetOrder;
    g_icons = icons.first(std::min(icons.size(), kMaxIcons));
    for (size_t i = 0; i < g_icons.size(); i++) {
        int glyph = Storage::GetInt(StorageName(g_icons[i]).c_str(), 0);
        g_glyphs[i] = IsGlyph(glyph) ? (wchar_t)glyph : g_icons[i].glyph;
    }
}

// The icon's glyph now, as text for XAML or GDI+.
std::wstring Glyph(size_t icon) {
    return std::wstring(1, icon < g_icons.size() ? g_glyphs[icon].load() : L' ');
}

// Gives the icon another glyph, or its own back (0), and keeps it. False without such an icon.
bool Set(std::wstring_view id, int glyph) {
    for (size_t i = 0; i < g_icons.size(); i++) {
        if (id != g_icons[i].id) {
            continue;
        }
        if (IsGlyph(glyph) && glyph != g_icons[i].glyph) {
            Storage::SetInt(StorageName(g_icons[i]).c_str(), glyph);
            g_glyphs[i] = (wchar_t)glyph;
        } else {
            Storage::Delete(StorageName(g_icons[i]).c_str());
            g_glyphs[i] = g_icons[i].glyph;
        }
        return true;
    }
    return false;
}

// A widget's icons, as the picker shows them.
struct PickerIcon {
    std::wstring id;
    std::wstring name;
    wchar_t glyph = 0;    // Its own.
    wchar_t current = 0;  // The one it has now.
};

struct PickerWidget {
    HWND window = nullptr;  // Its owner window, to set its icons.
    std::wstring name;
    int order = 0;
    std::vector<PickerIcon> icons;
};

// A widget's further icons, which the picker shows in groups of their own, each under its heading
// (Taskbar Audio Flipper's outputs and inputs). Set by the widget, and called on the app's thread:
// g_setMore gives one a glyph, or its own back (0), and is false without such an icon.
struct MoreIcons {
    std::wstring heading;
    std::vector<PickerIcon> icons;
};
std::function<std::vector<MoreIcons>()> g_moreIcons;
std::function<bool(std::wstring_view id, int glyph)> g_setMore;

std::vector<std::wstring_view> SplitText(std::wstring_view text, wchar_t separator) {
    std::vector<std::wstring_view> parts;
    while (true) {
        size_t end = text.find(separator);
        parts.push_back(text.substr(0, end));
        if (end == std::wstring_view::npos) {
            return parts;
        }
        text.remove_prefix(end + 1);
    }
}

// A whole number, or -1 if the text isn't one.
int ParseNumber(std::wstring_view text) {
    if (text.empty() || text.size() > 6) {
        return -1;
    }
    int value = 0;
    for (wchar_t c : text) {
        if (c < L'0' || c > L'9') {
            return -1;
        }
        value = value * 10 + (c - L'0');
    }
    return value;
}

// Whether the window is one of this Explorer's: the widgets only listen to each other.
bool InThisProcess(HWND window) {
    DWORD process = 0;
    return window && GetWindowThreadProcessId(window, &process) && process == GetCurrentProcessId();
}

void Send(HWND to, HWND from, ULONG_PTR kind, const std::wstring& text) {
    COPYDATASTRUCT data{kind, (DWORD)(text.size() * sizeof(wchar_t)), (void*)text.data()};
    DWORD_PTR ignored = 0;
    SendMessageTimeoutW(to, WM_COPYDATA, (WPARAM)from, (LPARAM)&data, SMTO_NORMAL | SMTO_ABORTIFHUNG, 2000, &ignored);
}

std::vector<PickerWidget>* g_collecting = nullptr;  // While asking the widgets for their icons.

// Answers WM_COPYDATA sent to the owner window (self), on the app's thread. changed is set when one
// of the widget's icons was given another glyph.
LRESULT OnCopyData(HWND self, HWND from, const COPYDATASTRUCT& data, bool& changed) {
    if (!InThisProcess(from) || data.cbData % sizeof(wchar_t) != 0 || (data.cbData && !data.lpData)) {
        return FALSE;
    }
    std::wstring_view text((const wchar_t*)data.lpData, data.cbData / sizeof(wchar_t));
    switch (data.dwData) {
        case kQuery: {
            std::wstring list = std::wstring(g_widgetName) + L"\t" + std::to_wstring(g_widgetOrder);
            for (size_t i = 0; i < g_icons.size(); i++) {
                list += std::wstring(L"\n") + g_icons[i].id + L"\t" + g_icons[i].name + L"\t" + std::to_wstring((int)g_icons[i].glyph) +
                        L"\t" + std::to_wstring((int)g_glyphs[i].load());
            }
            Send(from, self, kList, list);
            // The further icons go as more lists, which any widget's picker shows as more groups.
            auto field = [](std::wstring text) {
                std::replace_if(text.begin(), text.end(), [](wchar_t c) { return c == L'\t' || c == L'\n' || c == L'\r'; }, L' ');
                return text;
            };
            for (const MoreIcons& more : g_moreIcons ? g_moreIcons() : std::vector<MoreIcons>()) {
                if (more.icons.empty()) {
                    continue;
                }
                list = field(more.heading) + L"\t" + std::to_wstring(g_widgetOrder);
                for (size_t i = 0; i < more.icons.size() && i < kMaxIcons; i++) {
                    const PickerIcon& icon = more.icons[i];
                    list += L"\n" + field(icon.id) + L"\t" + field(icon.name) + L"\t" + std::to_wstring((int)icon.glyph) + L"\t" +
                            std::to_wstring((int)icon.current);
                }
                Send(from, self, kList, list);
            }
            return TRUE;
        }
        case kList: {
            if (!g_collecting) {
                return FALSE;
            }
            std::vector<std::wstring_view> lines = SplitText(text, L'\n');
            std::vector<std::wstring_view> head = SplitText(lines[0], L'\t');
            if (head.size() != 2) {
                return FALSE;
            }
            PickerWidget widget;
            widget.window = from;
            widget.name = head[0];
            widget.order = ParseNumber(head[1]);
            for (size_t i = 1; i < lines.size() && widget.icons.size() < kMaxIcons; i++) {
                std::vector<std::wstring_view> fields = SplitText(lines[i], L'\t');
                int glyph = fields.size() == 4 ? ParseNumber(fields[2]) : -1;
                int current = fields.size() == 4 ? ParseNumber(fields[3]) : -1;
                if (IsGlyph(glyph) && IsGlyph(current)) {
                    widget.icons.push_back({std::wstring(fields[0]), std::wstring(fields[1]), (wchar_t)glyph, (wchar_t)current});
                }
            }
            if (!widget.icons.empty()) {
                g_collecting->push_back(std::move(widget));
            }
            return TRUE;
        }
        case kSet: {
            std::vector<std::wstring_view> fields = SplitText(text, L'\t');
            int glyph = fields.size() == 2 ? ParseNumber(fields[1]) : -1;
            if (glyph != 0 && !IsGlyph(glyph)) {
                return FALSE;
            }
            changed = Set(fields[0], glyph) || (g_setMore && g_setMore(fields[0], glyph));
            return changed;
        }
    }
    return FALSE;
}

}  // namespace WidgetIcons

// A hidden top-level window of the app's thread: it owns the app's dialogs, and hears when a
// Windows setting or the devices change, which a window for messages only doesn't.
class OwnerWindow {
public:
    std::function<void()> onSettingChange;
    std::function<void(WPARAM event)> onDeviceChange;
    std::function<void()> onTaskbarCreated;  // Explorer made the taskbar (as it started, say).
    std::function<void()> onIconsChanged;    // The icon picker gave one of the widget's icons another glyph.
    // A display, or another display's taskbar, came or went: the widget may belong elsewhere now.
    // Called a few times over the next seconds, as the taskbars settle.
    std::function<void()> onTaskbarsChanged;

    bool Create(const wchar_t* className) {
        if (const wchar_t* registered = RegisterForwardingClass<OwnerWindow>(className)) {
            CreateWindowExW(WS_EX_TOOLWINDOW, registered, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, ModuleInstance(), this);
        }
        if (hwnd_) {
            SetPropW(hwnd_, WidgetIcons::kWindowProperty, (HANDLE)1);  // For the other widgets to find.
            // Windows made or destroyed in Explorer, to see other displays' taskbars come and go
            // (with Show my taskbar on all displays, say), which no message tells. Heard on this
            // thread, later.
            watching_ = this;
            winEventHook_ = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_DESTROY, nullptr, OnWinEvent, GetCurrentProcessId(), 0,
                                            WINEVENT_OUTOFCONTEXT);
        }
        return hwnd_ != nullptr;
    }

    ~OwnerWindow() {
        if (winEventHook_) {
            UnhookWinEvent(winEventHook_);
        }
        if (watching_ == this) {
            watching_ = nullptr;
        }
        if (hwnd_) {
            RemovePropW(hwnd_, WidgetIcons::kWindowProperty);
            DestroyWindow(hwnd_);
        }
    }

    HWND Handle() const { return hwnd_; }

    // Calls onTaskbarsChanged a few times over the next seconds: a display's taskbar is made some
    // time after the display comes, and set in place on it after that.
    void TaskbarsChanged() {
        taskbarChecks_ = 0;
        SetTimer(hwnd_, kTaskbarsTimer, kTaskbarCheckDelays[0], nullptr);
    }

    bool HandleMessage(UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result) {
        if (message == WM_SETTINGCHANGE && onSettingChange) {
            onSettingChange();
        } else if (message == WM_DEVICECHANGE && onDeviceChange) {
            onDeviceChange(wParam);
        } else if (message == TaskbarCreatedMessage() && onTaskbarCreated) {
            onTaskbarCreated();
        } else if (message == WM_DISPLAYCHANGE) {
            TaskbarsChanged();
        } else if (message == WM_TIMER && wParam == kTaskbarsTimer) {
            if (++taskbarChecks_ < (int)std::size(kTaskbarCheckDelays)) {
                SetTimer(hwnd_, kTaskbarsTimer, kTaskbarCheckDelays[taskbarChecks_], nullptr);
            } else {
                KillTimer(hwnd_, kTaskbarsTimer);
            }
            if (onTaskbarsChanged) {
                onTaskbarsChanged();
            }
            return true;
        } else if (message == WM_COPYDATA && lParam) {
            bool changed = false;
            result = WidgetIcons::OnCopyData(hwnd_, (HWND)wParam, *(const COPYDATASTRUCT*)lParam, changed);
            if (changed && onIconsChanged) {
                onIconsChanged();
            }
            return true;
        }
        return false;
    }

    HWND hwnd_ = nullptr;

private:
    static constexpr UINT_PTR kTaskbarsTimer = 0x7442;
    static constexpr UINT kTaskbarCheckDelays[] = {500, 1500, 3000, 5000};  // Between the checks, in ms.

    // Another display's taskbar was made, or the taskbar the widget is in was destroyed.
    static void CALLBACK OnWinEvent(HWINEVENTHOOK, DWORD event, HWND window, LONG object, LONG child, DWORD, DWORD) {
        if (!watching_ || !window || object != OBJID_WINDOW || child != CHILDID_SELF) {
            return;
        }
        if (event == EVENT_OBJECT_DESTROY) {
            if (window == g_widgetTaskbar) {
                watching_->TaskbarsChanged();
            }
            return;
        }
        wchar_t className[32];
        if (GetClassNameW(window, className, (int)std::size(className)) && wcscmp(className, L"Shell_SecondaryTrayWnd") == 0) {
            watching_->TaskbarsChanged();
        }
    }

    static inline OwnerWindow* watching_ = nullptr;
    HWINEVENTHOOK winEventHook_ = nullptr;
    int taskbarChecks_ = 0;
};

// Forgets what the versions that dragged the widget along the taskbar kept: where it was, and its
// link with the other widgets.
void ForgetDraggedWidget() {
    for (const wchar_t* name : {L"TaskbarOffset", L"LinkGroupOrder", L"LinkGroupOffset", L"LinkGroupStamp", L"Link", L"LinkStamp"}) {
        Storage::Delete(name);
    }
}

// ---------------------------------------------------------------------------
// Menus: built on the app's thread, shown by the widget as a XAML menu on the taskbar's thread;
// the chosen item's action then runs back on the app's thread.

struct MenuEntry {
    enum class Kind { Item, Separator, Heading, Submenu };
    Kind kind = Kind::Item;
    std::wstring text;  // A tab, then the item's shortcut, if it has one.
    bool checked = false;
    bool enabled = true;
    int command = 0;                 // An item's: what the widget sends back when it's chosen.
    std::vector<MenuEntry> entries;  // A submenu's.
};

class Menu {
public:
    Menu() : actions_(std::make_shared<std::vector<std::function<void()>>>()) {}

    Menu(const Menu&) = delete;
    Menu& operator=(const Menu&) = delete;

    void Add(const std::wstring& text, std::function<void()> action, bool checked = false, bool enabled = true) {
        actions_->push_back(std::move(action));
        MenuEntry entry;
        entry.text = text;
        entry.checked = checked;
        entry.enabled = enabled;
        entry.command = (int)actions_->size();
        entries_.push_back(entry);
    }

    void AddSeparator() {
        MenuEntry entry;
        entry.kind = MenuEntry::Kind::Separator;
        entries_.push_back(entry);
    }

    // A line of text that can't be chosen, above the items it's about.
    void AddHeading(const std::wstring& text) {
        MenuEntry entry;
        entry.kind = MenuEntry::Kind::Heading;
        entry.text = text;
        entries_.push_back(entry);
    }

    // A submenu; items added to it share this menu's actions.
    Menu& AddSubmenu(const std::wstring& text, bool enabled = true) {
        submenus_.push_back(std::unique_ptr<Menu>(new Menu(actions_)));
        MenuEntry entry;
        entry.kind = MenuEntry::Kind::Submenu;
        entry.text = text;
        entry.enabled = enabled;
        entries_.push_back(entry);
        submenuEntries_.push_back(entries_.size() - 1);
        return *submenus_.back();
    }

    // What the widget shows.
    std::vector<MenuEntry> Entries() const {
        std::vector<MenuEntry> entries = entries_;
        for (size_t i = 0; i < submenus_.size(); i++) {
            entries[submenuEntries_[i]].entries = submenus_[i]->Entries();
        }
        return entries;
    }

    // Runs the action of the item the widget sent back.
    void Run(int command) {
        if (command > 0 && command <= (int)actions_->size() && (*actions_)[command - 1]) {
            auto actions = actions_;  // The action may show a new menu, ending this one.
            (*actions)[command - 1]();
        }
    }

private:
    explicit Menu(std::shared_ptr<std::vector<std::function<void()>>> actions) : actions_(std::move(actions)) {}

    std::shared_ptr<std::vector<std::function<void()>>> actions_;
    std::vector<MenuEntry> entries_;
    std::vector<std::unique_ptr<Menu>> submenus_;
    std::vector<size_t> submenuEntries_;  // Where each submenu is in entries_.
};

// ---------------------------------------------------------------------------
// The widget inside the taskbar (the same code is in the Taskbar Audio Flipper, Taskbar RDP
// Launcher and Taskbar Snipper mods). Windows 11 draws its taskbar with XAML, so the widget is
// XAML too: elements of its own, put into the taskbar's layout, which makes room for them. Getting
// to the taskbar's XAML takes a few of taskbar.dll's functions, which Windhawk finds by name in
// Microsoft's symbols, as other taskbar mods do.
//
// The elements belong to the taskbar's thread and are only touched there. The app works on its
// own thread: it posts changes to the elements (Bridge::Post), and they post clicks back to it
// (PostToApp), so neither ever waits for the other.

namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;

namespace TaskbarXaml {

// ---- taskbar.dll

void* g_taskBandSiteVftable = nullptr;  // CTaskBand's vftable for its ITaskListWndSite part.
using GetTaskbarHost_t = void*(WINAPI*)(void* self, void* result);
GetTaskbarHost_t g_getTaskbarHost = nullptr;
// The same for the other displays' taskbars (CSecondaryTaskBand); without them the widget stays on
// the main display's.
void* g_secondaryTaskBandSiteVftable = nullptr;
GetTaskbarHost_t g_getSecondaryTaskbarHost = nullptr;
using FrameHeight_t = int(WINAPI*)(void* self);
FrameHeight_t g_frameHeight = nullptr;
using Decref_t = void(WINAPI*)(void* self);
Decref_t g_decref = nullptr;
using StartTaskbar_t = void(WINAPI*)(void* self);
StartTaskbar_t g_startTaskbarOriginal = nullptr;

// Called on the taskbar's thread when Explorer has made the taskbar (as it starts, or again).
void (*g_onTaskbarStarted)(HWND taskbar) = nullptr;

void WINAPI StartTaskbarHook(void* self) {
    g_startTaskbarOriginal(self);
    HWND taskbar = OwnTaskbar();
    if (g_onTaskbarStarted && taskbar) {
        g_onTaskbarStarted(taskbar);
    }
}

// Finds taskbar.dll's functions; false where there aren't any (Windows 10's taskbar isn't XAML).
bool HookTaskbarDll() {
    HMODULE module = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"No taskbar.dll: error %u", GetLastError());
        return false;
    }
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &g_taskBandSiteVftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"}, &g_getTaskbarHost},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"}, &g_secondaryTaskBandSiteVftable, nullptr, true},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
         &g_getSecondaryTaskbarHost,
         nullptr,
         true},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, &g_frameHeight},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, &g_decref},
        {{LR"(public: virtual void __cdecl TrayUI::StartTaskbar(void))"}, &g_startTaskbarOriginal, StartTaskbarHook},
    };
    if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks))) {
        return false;
    }
    if (!g_secondaryTaskBandSiteVftable || !g_getSecondaryTaskbarHost) {
        Wh_Log(L"No symbols for the other displays' taskbars: the widget stays on the main display's");
    }
    return true;
}

UINT RunOnWindowThreadMessage() {
    static const UINT message = RegisterWindowMessageW(L"TaskbarWidgets.RunOnWindowThread." WH_MOD_ID);
    return message;
}

LRESULT CALLBACK RunOnWindowThreadHook(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        auto call = (const CWPSTRUCT*)lParam;
        if (call->message == RunOnWindowThreadMessage()) {
            (*(const std::function<void()>*)call->lParam)();
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// Runs the function on the window's thread, and waits for it.
bool RunOnWindowThread(HWND window, const std::function<void()>& run) {
    DWORD thread = GetWindowThreadProcessId(window, nullptr);
    if (!thread) {
        return false;
    }
    if (thread == GetCurrentThreadId()) {
        run();
        return true;
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunOnWindowThreadHook, nullptr, thread);
    if (!hook) {
        return false;
    }
    SendMessageW(window, RunOnWindowThreadMessage(), 0, (LPARAM)&run);
    UnhookWindowsHookEx(hook);
    return true;
}

bool IsReadable(const void* address, size_t size) {
    MEMORY_BASIC_INFORMATION memory;
    if (!VirtualQuery(address, &memory, sizeof(memory)) || memory.State != MEM_COMMIT || (memory.Protect & (PAGE_GUARD | PAGE_NOACCESS))) {
        return false;
    }
    return (const BYTE*)address + size <= (const BYTE*)memory.BaseAddress + memory.RegionSize;
}

// Where TaskbarHost keeps the taskbar's XAML element, from the start of TaskbarHost::FrameHeight,
// which reads it; 0 if its code isn't as expected.
size_t ElementOffset() {
#if defined(__x86_64__)
    // sub rsp, imm8; add rcx, imm8
    const BYTE* code = (const BYTE*)g_frameHeight;
    if (IsReadable(code, 8) && code[0] == 0x48 && code[1] == 0x83 && code[2] == 0xEC && code[4] == 0x48 && code[5] == 0x83 &&
        code[6] == 0xC1 && code[7] <= 0x7F) {
        return code[7];
    }
#elif defined(__aarch64__)
    // pacibsp; stp fp, lr, [sp, #...]!; mov fp, sp; ldr x0, [x0, #imm]!
    const DWORD* code = (const DWORD*)g_frameHeight;
    if (IsReadable(code, sizeof(DWORD) * 4) && code[0] == 0xD503237F && (code[1] & 0xFFC07FFF) == 0xA9807BFD && code[2] == 0x910003FD &&
        (code[3] & 0xFFF00FE0) == 0xF8400C00) {
        return (code[3] >> 12) & 0xFF;
    }
#endif
    return 0;
}

// Whether the window is another display's taskbar, rather than the main display's.
bool IsSecondaryTaskbar(HWND taskbar) {
    wchar_t className[32];
    return GetClassNameW(taskbar, className, (int)std::size(className)) && wcscmp(className, L"Shell_SecondaryTrayWnd") == 0;
}

// The taskbar's XAML (on its thread): the task band behind the taskbar window has the
// TaskbarHost, which has the taskbar's XAML element. Another display's taskbar has a task band of
// its own (a CSecondaryTaskBand), behind its WorkerW window.
wux::XamlRoot GetXamlRoot(HWND taskbar) {
    bool secondary = IsSecondaryTaskbar(taskbar);
    void* siteVftable = secondary ? g_secondaryTaskBandSiteVftable : g_taskBandSiteVftable;
    GetTaskbarHost_t getTaskbarHost = secondary ? g_getSecondaryTaskbarHost : g_getTaskbarHost;
    HWND taskSwitcher = secondary ? FindWindowExW(taskbar, nullptr, L"WorkerW", nullptr) : (HWND)GetPropW(taskbar, L"TaskbandHWND");
    void* taskBand = taskSwitcher ? (void*)GetWindowLongPtrW(taskSwitcher, 0) : nullptr;
    if (!taskBand || !siteVftable || !getTaskbarHost || !g_frameHeight || !g_decref) {
        return nullptr;
    }
    // Its ITaskListWndSite part: the first slot with that vftable.
    void** site = (void**)taskBand;
    for (int i = 0;; i++, site++) {
        if (i > 20 || !IsReadable(site, sizeof(void*))) {
            return nullptr;
        }
        if (*site == siteVftable) {
            break;
        }
    }
    void* host[2] = {};  // A std::shared_ptr<TaskbarHost>: the object, and its reference count.
    getTaskbarHost(site, host);
    wux::XamlRoot root{nullptr};
    size_t offset = ElementOffset();
    if (host[0] && offset && IsReadable((BYTE*)host[0] + offset, sizeof(IUnknown*))) {
        if (auto element = *(IUnknown**)((BYTE*)host[0] + offset)) {
            wux::FrameworkElement frameworkElement{nullptr};
            if (SUCCEEDED(element->QueryInterface(winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(frameworkElement))) &&
                frameworkElement) {
                root = frameworkElement.XamlRoot();
            }
        }
    }
    if (host[1]) {
        g_decref(host[1]);
    }
    return root;
}

wux::FrameworkElement FindByName(wux::DependencyObject const& parent, std::wstring_view name, int depth = 64) {
    int count = parent && depth > 0 ? wuxm::VisualTreeHelper::GetChildrenCount(parent) : 0;
    for (int i = 0; i < count; i++) {
        auto child = wuxm::VisualTreeHelper::GetChild(parent, i);
        if (auto element = child.try_as<wux::FrameworkElement>(); element && std::wstring_view(element.Name()) == name) {
            return element;
        }
        if (auto found = FindByName(child, name, depth - 1)) {
            return found;
        }
    }
    return nullptr;
}

// The child of the panel that is, or holds, the element.
wux::FrameworkElement ChildHolding(wuxc::Panel const& panel, wux::FrameworkElement element) {
    while (element) {
        auto parent = wuxm::VisualTreeHelper::GetParent(element);
        if (parent == panel) {
            return element;
        }
        element = parent.try_as<wux::FrameworkElement>();
    }
    return nullptr;
}

// ---- Where the widget goes: a slot in the taskbar's layout. Each slot is one horizontal panel,
// shared by the widgets put there, in order of their places (StoredPlace).

enum class Slot {
    Tray,         // Left of the notification area.
    SystemIcons,  // Left of the Wi-Fi, volume and battery icons.
    Clock,        // Left of the clock.
    Left,         // The left end of the taskbar, over it, right of the Widgets button (free when its icons are centered).
};

// The slots, as the Position setting and the widget's menu name them.
struct SlotChoice {
    Slot slot;
    const wchar_t* setting;
    const wchar_t* label;
};

constexpr SlotChoice kSlotChoices[] = {
    {Slot::Tray, L"tray", L"Left of the notification area"},
    {Slot::SystemIcons, L"systemIcons", L"Left of the Wi-Fi, volume and battery icons"},
    {Slot::Clock, L"clock", L"Left of the clock"},
    {Slot::Left, L"left", L"At the left end of the taskbar"},
};

// The slot chosen from the widget's menu, until the Position setting is changed; then the setting's.
Slot ReadSlot() {
    std::wstring setting = WindhawkUtils::StringSetting::make(L"position").get();
    int chosen = Storage::GetInt(L"Position", -1);
    if (chosen >= 0 && chosen <= (int)Slot::Left && Storage::GetString(L"PositionSetting") == setting) {
        return (Slot)chosen;
    }
    if (chosen != -1) {
        // The setting was changed after the slot was chosen: the setting wins.
        Storage::Delete(L"Position");
        Storage::Delete(L"PositionSetting");
    }
    for (const SlotChoice& choice : kSlotChoices) {
        if (setting == choice.setting) {
            return choice.slot;
        }
    }
    return Slot::Tray;
}

// Keeps the slot chosen from the widget's menu, with the setting it was chosen over.
void ChooseSlot(Slot slot) {
    Storage::SetInt(L"Position", (int)slot);
    Storage::SetString(L"PositionSetting", WindhawkUtils::StringSetting::make(L"position").get());
}

// ---- Which display's taskbar the widget is on: the main display's, or another's when Windows shows
// the taskbar on all displays. Displays go by their number, n of their device name \\.\DISPLAYn (0
// is the main display, whichever that is).

int DisplaySetting() {
    return std::max(0, Wh_GetIntSetting(L"display"));
}

// The display's number, from its device name (\\.\DISPLAYn); 0 if it hasn't one.
int DeviceNumber(std::wstring_view device) {
    std::wstring_view prefix = L"\\\\.\\DISPLAY";
    if (device.substr(0, prefix.size()) != prefix) {
        return 0;
    }
    return std::max(0, _wtoi(std::wstring(device.substr(prefix.size())).c_str()));
}

int DisplayNumber(HMONITOR monitor) {
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    return monitor && GetMonitorInfoW(monitor, &info) ? DeviceNumber(info.szDevice) : 0;
}

int TaskbarDisplay(HWND taskbar) {
    return DisplayNumber(MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST));
}

// The monitors' names (like "DELL U2720Q"), by their displays' device names (\\.\DISPLAYn). And in
// devices, if given, the displays' device names by their monitors' device paths, which stay the
// same when Windows numbers the displays anew.
std::map<std::wstring, std::wstring> MonitorNames(std::map<std::wstring, std::wstring>* devices = nullptr) {
    std::map<std::wstring, std::wstring> names;
    std::vector<DISPLAYCONFIG_PATH_INFO> paths;
    std::vector<DISPLAYCONFIG_MODE_INFO> modes;
    LONG result = ERROR_INSUFFICIENT_BUFFER;
    for (int attempt = 0; attempt < 3 && result == ERROR_INSUFFICIENT_BUFFER; attempt++) {  // The displays can change in between.
        UINT32 pathCount = 0, modeCount = 0;
        if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &pathCount, &modeCount) != ERROR_SUCCESS) {
            return names;
        }
        paths.resize(pathCount);
        modes.resize(modeCount);
        result = QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &pathCount, paths.data(), &modeCount, modes.data(), nullptr);
        paths.resize(pathCount);
    }
    if (result != ERROR_SUCCESS) {
        return names;
    }
    for (const DISPLAYCONFIG_PATH_INFO& path : paths) {
        DISPLAYCONFIG_SOURCE_DEVICE_NAME source{};
        source.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
        source.header.size = sizeof(source);
        source.header.adapterId = path.sourceInfo.adapterId;
        source.header.id = path.sourceInfo.id;
        DISPLAYCONFIG_TARGET_DEVICE_NAME target{};
        target.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_NAME;
        target.header.size = sizeof(target);
        target.header.adapterId = path.targetInfo.adapterId;
        target.header.id = path.targetInfo.id;
        if (DisplayConfigGetDeviceInfo(&source.header) != ERROR_SUCCESS || DisplayConfigGetDeviceInfo(&target.header) != ERROR_SUCCESS) {
            continue;
        }
        std::wstring name = Trim(target.monitorFriendlyDeviceName);
        if (name.empty() && (target.outputTechnology == DISPLAYCONFIG_OUTPUT_TECHNOLOGY_INTERNAL ||
                             target.outputTechnology == DISPLAYCONFIG_OUTPUT_TECHNOLOGY_DISPLAYPORT_EMBEDDED ||
                             target.outputTechnology == DISPLAYCONFIG_OUTPUT_TECHNOLOGY_UDI_EMBEDDED ||
                             target.outputTechnology == DISPLAYCONFIG_OUTPUT_TECHNOLOGY_LVDS)) {
            name = L"Built-in display";
        }
        if (!name.empty()) {
            names.emplace(source.viewGdiDeviceName, name);
        }
        if (devices && target.monitorDevicePath[0]) {
            devices->emplace(target.monitorDevicePath, source.viewGdiDeviceName);
        }
    }
    return names;
}

// The display chosen from the widget's menu, until the Show on display setting is changed; then the
// setting's. One chosen from the menu goes with its monitor, as Windows can number the displays anew
// (as one is plugged in again, say): while that monitor isn't there and another display has its
// number, the main display.
int ReadDisplay() {
    int setting = DisplaySetting();
    int chosen = Storage::GetInt(L"Display", -1);
    if (chosen >= 0 && Storage::GetInt(L"DisplaySetting", -1) == setting) {
        std::wstring monitor = chosen > 0 ? Storage::GetString(L"DisplayMonitor") : std::wstring();
        if (monitor.empty()) {
            return chosen;
        }
        std::map<std::wstring, std::wstring> devices;
        MonitorNames(&devices);
        if (auto found = devices.find(monitor); found != devices.end()) {
            int now = DeviceNumber(found->second);
            if (now > 0 && now != chosen) {
                Storage::SetInt(L"Display", now);
            }
            return now > 0 ? now : chosen;
        }
        for (auto const& [path, device] : devices) {
            if (DeviceNumber(device) == chosen) {
                return 0;
            }
        }
        return chosen;
    }
    if (chosen != -1) {
        // The setting was changed after the display was chosen: the setting wins.
        Storage::Delete(L"Display");
        Storage::Delete(L"DisplaySetting");
        Storage::Delete(L"DisplayMonitor");
    }
    return setting;
}

// Keeps the display chosen from the widget's menu, with its monitor and the setting it was chosen
// over.
void ChooseDisplay(int display) {
    Storage::SetInt(L"Display", display);
    Storage::SetInt(L"DisplaySetting", DisplaySetting());
    std::wstring monitor;
    if (display > 0) {
        std::map<std::wstring, std::wstring> devices;
        MonitorNames(&devices);
        for (auto const& [path, device] : devices) {
            if (DeviceNumber(device) == display) {
                monitor = path;
                break;
            }
        }
    }
    if (monitor.empty()) {
        Storage::Delete(L"DisplayMonitor");
    } else {
        Storage::SetString(L"DisplayMonitor", monitor);
    }
}

// The taskbar on the display (by its number; 0 for the main display): one of the other displays',
// on the main taskbar's thread (where the widget's XAML lives), or else the main display's. Not
// skip, a taskbar whose layout never came.
HWND ChosenTaskbar(HWND main, int display, HWND skip) {
    if (display <= 0 || !main || !g_secondaryTaskBandSiteVftable || !g_getSecondaryTaskbarHost || TaskbarDisplay(main) == display) {
        return main;
    }
    DWORD thread = GetWindowThreadProcessId(main, nullptr);
    for (HWND taskbar : OtherTaskbars()) {
        if (taskbar != skip && GetWindowThreadProcessId(taskbar, nullptr) == thread && TaskbarDisplay(taskbar) == display) {
            return taskbar;
        }
    }
    return main;
}

// A display the widget can be on, for the widget's menu: one with a taskbar.
struct DisplayChoice {
    int display;  // Its number, 0 for the main display.
    std::wstring label;
    bool enabled = true;
};

// The displays with a taskbar: the main display first, then the others by number, each with its
// monitor's name and where it is from the main one. And the chosen display, if it has no taskbar
// now (unplugged, say), to show why the widget isn't there; not when the other displays' taskbars
// can't be reached (their symbols weren't found), where only the main display is listed.
std::vector<DisplayChoice> DisplayChoices(HWND main, int chosen) {
    std::vector<DisplayChoice> choices;
    if (!main) {
        return choices;
    }
    std::map<std::wstring, std::wstring> names = MonitorNames();
    auto nameOf = [&](HMONITOR monitor) {
        MONITORINFOEXW info{};
        info.cbSize = sizeof(info);
        auto found = GetMonitorInfoW(monitor, &info) ? names.find(info.szDevice) : names.end();
        return found != names.end() ? found->second : std::wstring();
    };
    HMONITOR mainMonitor = MonitorFromWindow(main, MONITOR_DEFAULTTONEAREST);
    std::wstring mainName = nameOf(mainMonitor);
    choices.push_back({0, mainName.empty() ? L"Main display" : L"Main display: " + mainName});
    MONITORINFO mainInfo{sizeof(mainInfo)};
    GetMonitorInfoW(mainMonitor, &mainInfo);
    int mainDisplay = DisplayNumber(mainMonitor);
    std::map<int, std::wstring> others;
    bool reachable = g_secondaryTaskBandSiteVftable && g_getSecondaryTaskbarHost;
    if (reachable) {
        DWORD thread = GetWindowThreadProcessId(main, nullptr);
        for (HWND taskbar : OtherTaskbars()) {
            HMONITOR monitor = MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST);
            int display = DisplayNumber(monitor);
            MONITORINFO info{sizeof(info)};
            if (display <= 0 || display == mainDisplay || GetWindowThreadProcessId(taskbar, nullptr) != thread || !GetMonitorInfoW(monitor, &info)) {
                continue;
            }
            // Which way it is from the main display, to tell apart two of the same monitor.
            double dx = (info.rcMonitor.left + info.rcMonitor.right - mainInfo.rcMonitor.left - mainInfo.rcMonitor.right) / 2.0;
            double dy = (info.rcMonitor.top + info.rcMonitor.bottom - mainInfo.rcMonitor.top - mainInfo.rcMonitor.bottom) / 2.0;
            const wchar_t* side = std::abs(dx) >= std::abs(dy) ? (dx < 0 ? L"left" : L"right") : (dy < 0 ? L"above" : L"below");
            std::wstring name = nameOf(monitor);
            others[display] = L"Display " + std::to_wstring(display) + (name.empty() ? L"" : L": " + name) + L" (" + side + L")";
        }
    }
    for (auto const& [display, label] : others) {
        choices.push_back({display, label});
    }
    if (reachable && chosen > 0 && chosen != mainDisplay && !others.count(chosen)) {
        choices.push_back({chosen, L"Display " + std::to_wstring(chosen) + L" (no taskbar there now)", false});
    }
    return choices;
}

std::wstring PanelName(Slot slot) {
    return L"TaskbarWidgets.Panel." + std::to_wstring((int)slot);
}

wuxc::StackPanel NewPanel(Slot slot) {
    wuxc::StackPanel panel;
    panel.Name(PanelName(slot));
    panel.Orientation(wuxc::Orientation::Horizontal);
    panel.VerticalAlignment(wux::VerticalAlignment::Stretch);
    return panel;
}

// Where the notification area's element is: its column in a grid, or its place in the row.
int TrayPosition(wuxc::Panel const& tray, wux::FrameworkElement const& child) {
    if (tray.try_as<wuxc::Grid>()) {
        return wuxc::Grid::GetColumn(child);
    }
    uint32_t index = 0;
    return tray.Children().IndexOf(child, index) ? (int)index : -1;
}

// What the slot's panel goes before in the notification area: the element holding the system icons
// or the clock (null for the notification area's start). On another display's taskbar, the system
// icons are mostly hidden, and some builds draw the clock in SecondaryClockStack: both slots go left
// of that, or the system icons slot left of the icons when they're shown before it. Once
// another display's taskbar has had a while to make its layout (lenient), a slot whose element
// never came goes left of the other's, or at the start.
wux::FrameworkElement SlotAnchor(wuxc::Panel const& tray, Slot slot, bool secondary, bool lenient, bool& found) {
    found = true;
    if (slot == Slot::Tray) {
        return nullptr;
    }
    if (secondary) {
        auto clock = ChildHolding(tray, FindByName(tray, L"SecondaryClockStack"));
        if (clock && clock.Visibility() == wux::Visibility::Visible) {
            auto button = slot == Slot::SystemIcons ? FindByName(tray, L"ControlCenterButton") : nullptr;
            auto icons = ChildHolding(tray, button);
            if (icons && button.Visibility() == wux::Visibility::Visible && icons.Visibility() == wux::Visibility::Visible &&
                TrayPosition(tray, icons) < TrayPosition(tray, clock)) {
                return icons;
            }
            return clock;
        }
    }
    const wchar_t* name = slot == Slot::Clock ? L"NotificationCenterButton" : L"ControlCenterButton";
    if (auto anchor = ChildHolding(tray, FindByName(tray, name))) {
        return anchor;
    }
    if (lenient) {
        const wchar_t* other = slot == Slot::Clock ? L"ControlCenterButton" : L"NotificationCenterButton";
        return ChildHolding(tray, FindByName(tray, other));  // Or the start.
    }
    found = false;
    return nullptr;
}

// The slot's panel, made if it isn't there yet: among the notification area's elements, which
// make room for it. They're in a row (a StackPanel) in recent builds of Windows 11, and in the
// columns of a Grid in earlier ones. Null while the taskbar's layout isn't ready.
wuxc::StackPanel PanelFor(wux::FrameworkElement const& root, Slot slot, bool secondary, bool lenient) {
    std::wstring name = PanelName(slot);
    auto tray = FindByName(root, L"SystemTrayFrameGrid").try_as<wuxc::Panel>();
    if (slot == Slot::Left) {
        // The taskbar's frame is one of the root's children.
        wux::FrameworkElement frame{nullptr};
        int count = wuxm::VisualTreeHelper::GetChildrenCount(root);
        for (int i = 0; i < count && !frame; i++) {
            auto child = wuxm::VisualTreeHelper::GetChild(root, i).try_as<wux::FrameworkElement>();
            if (child && winrt::get_class_name(child) == L"Taskbar.TaskbarFrame") {
                frame = child;
            }
        }
        auto rootGrid = frame ? FindByName(frame, L"RootGrid").try_as<wuxc::Grid>() : nullptr;
        if (!tray || !rootGrid) {
            return nullptr;
        }
        if (auto panel = FindByName(rootGrid, name, 1).try_as<wuxc::StackPanel>()) {
            return panel;
        }
        wuxc::StackPanel panel = NewPanel(slot);
        panel.HorizontalAlignment(wux::HorizontalAlignment::Left);
        wuxc::Grid::SetColumnSpan(panel, std::max(1, (int)rootGrid.ColumnDefinitions().Size()));
        wuxc::Grid::SetRowSpan(panel, std::max(1, (int)rootGrid.RowDefinitions().Size()));
        wuxc::Canvas::SetZIndex(panel, 1000);
        rootGrid.Children().Append(panel);
        return panel;
    }
    if (!tray) {
        return nullptr;
    }
    if (auto panel = FindByName(tray, name, 1).try_as<wuxc::StackPanel>()) {
        return panel;
    }
    bool found = false;
    wux::FrameworkElement anchor = SlotAnchor(tray, slot, secondary, lenient, found);
    if (!found) {
        return nullptr;
    }
    wuxc::StackPanel panel = NewPanel(slot);
    auto grid = tray.try_as<wuxc::Grid>();
    if (!grid) {
        uint32_t index = 0;
        if (anchor) {
            tray.Children().IndexOf(anchor, index);
        }
        tray.Children().InsertAt(index, panel);
        return panel;
    }
    int column = anchor ? wuxc::Grid::GetColumn(anchor) : 0;
    wuxc::ColumnDefinition definition;
    definition.Width(wux::GridLengthHelper::Auto());
    grid.ColumnDefinitions().InsertAt(column, definition);
    for (auto const& child : grid.Children()) {
        if (auto element = child.try_as<wux::FrameworkElement>(); element && wuxc::Grid::GetColumn(element) >= column) {
            wuxc::Grid::SetColumn(element, wuxc::Grid::GetColumn(element) + 1);
        }
    }
    wuxc::Grid::SetColumn(panel, column);
    wuxc::Grid::SetRowSpan(panel, std::max(1, (int)grid.RowDefinitions().Size()));
    grid.Children().Append(panel);
    return panel;
}

// Takes the panel out (and its column, in a grid) once the last widget in it has gone.
void RemovePanelIfEmpty(wuxc::StackPanel const& panel) {
    if (panel.Children().Size() > 0) {
        return;
    }
    auto parent = wuxm::VisualTreeHelper::GetParent(panel).try_as<wuxc::Panel>();
    uint32_t index = 0;
    if (!parent || !parent.Children().IndexOf(panel, index)) {
        return;
    }
    parent.Children().RemoveAt(index);
    auto grid = parent.try_as<wuxc::Grid>();
    if (!grid || grid.Name() != L"SystemTrayFrameGrid") {
        return;  // The taskbar's own grid (Slot::Left) has no column of the panel's.
    }
    int column = wuxc::Grid::GetColumn(panel);
    if (column >= (int)grid.ColumnDefinitions().Size()) {
        return;
    }
    grid.ColumnDefinitions().RemoveAt(column);
    for (auto const& child : grid.Children()) {
        if (auto element = child.try_as<wux::FrameworkElement>(); element && wuxc::Grid::GetColumn(element) > column) {
            wuxc::Grid::SetColumn(element, wuxc::Grid::GetColumn(element) - 1);
        }
    }
}

// ---- Between the app's thread and the taskbar's

// The app's window for the widget's messages; null while the app isn't running.
std::atomic<HWND> g_appWindow{nullptr};

// Messages from the widget to the app's window.
constexpr UINT kAttachedMessage = WM_APP + 0x300;     // The widget is in the taskbar (again): send it everything.
constexpr UINT kClickMessage = WM_APP + 0x301;        // wParam: the part. lParam: the MouseButton.
constexpr UINT kWheelMessage = WM_APP + 0x302;        // wParam: the part. lParam: notches (up is positive).
constexpr UINT kMenuCommandMessage = WM_APP + 0x304;  // wParam: the command chosen in the menu.
constexpr UINT kChangeIconsMessage = WM_APP + 0x305;  // Change icons… was chosen in the menu.
constexpr UINT kChooseIconMessage = WM_APP + 0x306;   // wParam: the widget and icon in the picker. lParam: the glyph (0 for its own).

enum class MouseButton { Left, Middle, Right };

void PostToApp(UINT message, WPARAM wParam, LPARAM lParam) {
    if (HWND window = g_appWindow) {
        PostMessageW(window, message, wParam, lParam);
    }
}

// Runs changes to the widget on the taskbar's thread, posted from the app's (through the XAML
// dispatcher, without waiting for them). None run once the mod is turning off.
class Bridge {
public:
    void SetDispatcher(winrt::Windows::UI::Core::CoreDispatcher const& dispatcher, HWND taskbar) {
        AcquireSRWLockExclusive(&lock_);
        dispatcher_ = dispatcher;
        taskbar_ = taskbar;
        ReleaseSRWLockExclusive(&lock_);
    }

    // Changes posted before the widget is in the taskbar are dropped: the app sends everything
    // once it is (kAttachedMessage).
    void Post(std::function<void()> change) {
        AcquireSRWLockShared(&lock_);
        auto dispatcher = dispatcher_;
        ReleaseSRWLockShared(&lock_);
        if (!dispatcher || stopping_) {
            return;
        }
        try {
            dispatcher.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, [this, change = std::move(change)]() {
                if (!stopping_) {
                    try {
                        change();
                    } catch (...) {
                        Wh_Log(L"Couldn't change the widget");
                    }
                }
            });
        } catch (...) {
        }
    }

    // As the mod turns off: no more changes, and waits for those posted already to have run (as
    // nothing), since they're the mod's code, which Windhawk unloads next. Not on the taskbar's
    // thread.
    void Drain() {
        stopping_ = true;
        AcquireSRWLockShared(&lock_);
        auto dispatcher = dispatcher_;
        HWND taskbar = taskbar_;
        ReleaseSRWLockShared(&lock_);
        if (!dispatcher || !IsWindow(taskbar)) {
            return;
        }
        HANDLE ran = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        try {
            // At a lower priority than the changes, so it runs after all of them.
            dispatcher.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Low, [ran]() { SetEvent(ran); });
            WaitForSingleObject(ran, INFINITE);
        } catch (...) {
        }
        CloseHandle(ran);
    }

private:
    SRWLOCK lock_ = SRWLOCK_INIT;
    winrt::Windows::UI::Core::CoreDispatcher dispatcher_{nullptr};
    HWND taskbar_ = nullptr;
    std::atomic<bool> stopping_{false};
};

// The widget's state on the taskbar's thread is in globals that are never destroyed by
// themselves: Wh_ModUninit lets go of them on the taskbar's thread, as XAML needs. When Explorer
// exits without turning the mod off, the taskbar's thread has gone already, and destructors run
// then would let go of XAML on another thread, after XAML itself may have gone.
[[clang::no_destroy]] std::optional<Bridge> g_bridge{std::in_place};

// ---- The widget's elements (on the taskbar's thread)

// What a mod's widget shows: it builds its elements, and lets go of them once they're out of the
// taskbar.
class View {
public:
    virtual ~View() = default;
    virtual wux::FrameworkElement Build() = 0;
    virtual void Forget() = 0;
};

// The widget's place among the widgets in its slot, from the left: a number kept in the mod's
// storage, and on the widget's element (as its Tag) for the others to see. Moving a widget gives it
// a number between its new neighbors', so theirs stay as they are.
constexpr int kPlaceUnit = 1 << 16;

int StoredPlace() {
    return Storage::GetInt(L"WidgetPlace", kWidgetOrder * kPlaceUnit);
}

int PlaceOf(wux::FrameworkElement const& element) {
    return winrt::unbox_value_or<int>(element.Tag(), 0);
}

[[clang::no_destroy]] wuxc::MenuFlyout g_menu{nullptr};  // The widget's menu while it's open.
winrt::event_token g_menuClosed{};
// Its items' Click handlers, the mod's code, which come off as it closes (or the mod turns off).
[[clang::no_destroy]] std::optional<std::vector<wuxc::MenuFlyoutItem::Click_revoker>> g_menuClicks{std::in_place};
// Where the widget was last right-clicked, to open its menu there.
[[clang::no_destroy]] wux::FrameworkElement g_menuTarget{nullptr};
winrt::Windows::Foundation::Point g_menuPoint{};

// Lets go of the menu, hiding it first if asked, with the mod's handlers taken off it: none of them
// runs once the mod's code has gone. Tells the app nothing (it may be gone).
void ForgetMenu(bool hide) {
    if (g_menu) {
        try {
            g_menu.Closed(g_menuClosed);
            if (hide) {
                g_menu.Hide();
            }
        } catch (...) {
        }
        g_menu = nullptr;
    }
    g_menuClicks->clear();
}

void ForgetIconPicker(bool hide);  // Below.

class WidgetHost {
public:
    // Puts the view's elements into the slot, on the chosen display's taskbar, or on the main
    // display's (main) while that has none (once the taskbar's layout is ready, trying again for a
    // while while it isn't), and tells the app.
    void Attach(HWND main, Slot slot, View* view) {
        Detach();
        wanted_ = true;
        main_ = main;
        display_ = ReadDisplay();
        if (display_ != failedDisplay_) {
            failed_ = nullptr;  // Another display is chosen now: the next time, that one gets another try.
        }
        taskbar_ = ChosenTaskbar(main, display_, failed_);
        g_widgetTaskbar = taskbar_;
        slot_ = slot;
        view_ = view;
        attempts_ = 0;
        TryAttach();
    }

    // Takes the elements out (and the slot's panel, if they were the last in it).
    void Detach() {
        wanted_ = false;
        StopRetrying();
        ForgetMenu(true);
        ForgetIconPicker(true);
        TakeOut();
        Forget();
    }

    // Lets go of the elements without taking them out: the taskbar they were in has gone (Explorer
    // makes the main display's again, and the widget goes back in it).
    void Forget() {
        StopRetrying();
        ForgetMenu(false);
        ForgetIconPicker(false);
        StopFollowingWidgetsButton();
        g_menuTarget = nullptr;
        g_widgetTaskbar = nullptr;
        element_ = nullptr;
        if (view_) {
            view_->Forget();
        }
    }

    wux::FrameworkElement Element() const { return element_; }

    Slot CurrentSlot() const { return slot_; }

    HWND MainTaskbar() const { return main_; }

    // The taskbar the widget is in, or going into.
    HWND Taskbar() const { return taskbar_; }

    // Whether the widget is on the main display's taskbar as the chosen display's layout never came.
    bool CouldntShowOn(int display) const {
        return failed_ && display > 0 && display == failedDisplay_ && taskbar_ == main_ && IsWindow(failed_);
    }

    // Moves the widget to another slot, chosen from its menu, to stay there.
    void MoveTo(Slot slot) {
        if (slot != slot_ && main_) {
            ChooseSlot(slot);
            Attach(main_, slot, view_);
        }
    }

    // Moves the widget to another display's taskbar (by the display's number; 0 for the main
    // display), chosen from its menu, to stay there.
    void MoveToDisplay(int display) {
        if (!main_ || !view_) {
            return;
        }
        ChooseDisplay(display);
        if (element_ && ChosenTaskbar(main_, display, nullptr) == taskbar_) {
            display_ = ReadDisplay();
            return;  // It's there already.
        }
        failed_ = nullptr;  // Chosen again: another try.
        Attach(main_, slot_, view_);
    }

    // As displays and their taskbars come and go: moves the widget onto the chosen display's
    // taskbar once there is one, back onto the main display's when it has gone, and into a new
    // one when the taskbar it was in has gone.
    void FollowDisplays(HWND main) {
        if (!wanted_ || !view_ || !main) {
            return;
        }
        if (taskbar_ && !IsWindow(taskbar_)) {
            Forget();  // The elements went with it.
            taskbar_ = nullptr;
        }
        int display = ReadDisplay();
        if (failed_ && (!IsWindow(failed_) || display != failedDisplay_)) {
            failed_ = nullptr;
        }
        if (main != main_ || display != display_ || ChosenTaskbar(main, display, failed_) != taskbar_) {
            Attach(main, slot_, view_);
        }
    }

    // Whether there's another widget on the left (direction -1) or right (1) in the slot.
    bool CanMove(int direction) {
        uint32_t index = 0;
        auto panel = SlotPanel(index);
        return panel && (int)index + direction >= 0 && (int)index + direction < (int)panel.Children().Size();
    }

    // Moves the widget past its neighbor on the left (direction -1) or right (1), to stay there.
    void Move(int direction) {
        uint32_t index = 0;
        auto panel = SlotPanel(index);
        int count = panel ? (int)panel.Children().Size() : 0;
        int target = (int)index + direction;
        if (target < 0 || target >= count) {
            return;
        }
        auto placeAt = [&](int i) { return PlaceOf(panel.Children().GetAt(i).as<wux::FrameworkElement>()); };
        // Halfway between the neighbor and the one beyond it (or a step past the neighbor, at the end).
        int neighbor = placeAt(target);
        int beyond = target + direction >= 0 && target + direction < count ? placeAt(target + direction) : neighbor + direction * 2 * kPlaceUnit;
        int place = neighbor + (beyond - neighbor) / 2;
        Storage::SetInt(L"WidgetPlace", place);
        element_.Tag(winrt::box_value(place));
        panel.Children().RemoveAt(index);
        panel.Children().InsertAt(target, element_);
    }

private:
    void TakeOut() {
        StopFollowingWidgetsButton();
        try {
            if (element_) {
                if (auto panel = wuxm::VisualTreeHelper::GetParent(element_).try_as<wuxc::StackPanel>()) {
                    uint32_t index = 0;
                    if (panel.Children().IndexOf(element_, index)) {
                        panel.Children().RemoveAt(index);
                    }
                    if (slot_ == Slot::Left && panel.Children().Size() > 0) {
                        // Back to the left end for the widgets left in it; those that follow the
                        // Widgets button place it past the button again.
                        wux::Thickness margin = panel.Margin();
                        margin.Left = 0;
                        panel.Margin(margin);
                    }
                    RemovePanelIfEmpty(panel);
                }
            }
        } catch (...) {
            Wh_Log(L"Couldn't take the widget out of the taskbar");
        }
    }

    wuxc::StackPanel SlotPanel(uint32_t& index) {
        auto panel = element_ ? wuxm::VisualTreeHelper::GetParent(element_).try_as<wuxc::StackPanel>() : nullptr;
        return panel && panel.Children().IndexOf(element_, index) ? panel : nullptr;
    }

    void TryAttach() {
        try {
            auto root = GetXamlRoot(taskbar_);
            auto content = root ? root.Content().try_as<wux::FrameworkElement>() : nullptr;
            bool secondary = IsSecondaryTaskbar(taskbar_);
            auto panel = content ? PanelFor(content, slot_, secondary, secondary && attempts_ >= kLenientAttempts) : nullptr;
            if (!panel) {
                RetrySoon();
                return;
            }
            element_ = view_->Build();
            int place = StoredPlace();
            element_.Tag(winrt::box_value(place));
            // In order among the widgets in the slot.
            uint32_t index = 0;
            for (; index < panel.Children().Size(); index++) {
                auto other = panel.Children().GetAt(index).try_as<wux::FrameworkElement>();
                if (other && PlaceOf(other) > place) {
                    break;
                }
            }
            panel.Children().InsertAt(index, element_);
            if (slot_ == Slot::Left) {
                FollowWidgetsButton();
            }
            // With the main display's taskbar, which lasts as long as the thread (another display's
            // can go first).
            g_bridge->SetDispatcher(element_.Dispatcher(), main_);
            PostToApp(kAttachedMessage, 0, 0);
        } catch (...) {
            // The taskbar may still be setting up, as Explorer starts: try again.
            Wh_Log(L"Couldn't put the widget in the taskbar yet");
            TakeOut();
            element_ = nullptr;
            if (view_) {
                view_->Forget();
            }
            RetrySoon();
        }
    }

    // Tries again a moment later, for up to a minute: as Explorer starts, the taskbar's XAML comes
    // some time after its window. With a timer of the thread's, as XAML's own need XAML there.
    // Another display's taskbar gets 20 seconds, and then the widget goes on the main display's.
    void RetrySoon() {
        if (taskbar_ != main_ && attempts_ + 1 > kSecondaryAttempts) {
            Wh_Log(L"Couldn't find the layout of the chosen display's taskbar: on the main display's instead");
            failed_ = taskbar_;
            failedDisplay_ = display_;
            Attach(main_, slot_, view_);
            return;
        }
        if (++attempts_ > 240) {
            Wh_Log(L"Couldn't find the taskbar's layout");
            return;
        }
        if (!retryTimer_) {
            retrying_ = this;
            retryTimer_ = SetTimer(nullptr, 0, 250, RetryTimerProc);
        }
    }

    static void CALLBACK RetryTimerProc(HWND, UINT, UINT_PTR timer, DWORD) {
        if (retrying_ && timer == retrying_->retryTimer_) {
            retrying_->StopRetrying();
            retrying_->TryAttach();
        } else {
            KillTimer(nullptr, timer);
        }
    }

    void StopRetrying() {
        if (retryTimer_) {
            KillTimer(nullptr, retryTimer_);
            retryTimer_ = 0;
        }
    }

    // At the left end, the slot's panel goes right of the Widgets button (the weather), which is
    // there while the taskbar's icons are centered and Widgets is on. It's placed again after each
    // layout of the taskbar, as the button comes and goes, and its width changes with the weather.
    // The other widgets in the panel place it too, at the same place.
    void FollowWidgetsButton() {
        layoutRevoker_ = element_.LayoutUpdated(winrt::auto_revoke, [this](auto const&, auto const&) { PlacePastWidgetsButton(); });
        PlacePastWidgetsButton();
    }

    void StopFollowingWidgetsButton() {
        layoutRevoker_.revoke();
        widgetsButton_ = nullptr;
    }

    void PlacePastWidgetsButton() {
        try {
            auto panel = element_ ? wuxm::VisualTreeHelper::GetParent(element_).try_as<wuxc::StackPanel>() : nullptr;
            auto grid = panel ? wuxm::VisualTreeHelper::GetParent(panel).try_as<wuxc::Grid>() : nullptr;
            if (!grid) {
                return;
            }
            double left = widgetsButton_ ? WidgetsButtonEnd(widgetsButton_, grid) : 0;
            if (left <= 0) {
                widgetsButton_ = FindWidgetsButton(grid, grid, 3);
                left = widgetsButton_ ? WidgetsButtonEnd(widgetsButton_, grid) : 0;
            }
            wux::Thickness margin = panel.Margin();
            if (std::abs(margin.Left - left) >= 0.5) {
                margin.Left = left;
                panel.Margin(margin);
            }
        } catch (...) {
        }
    }

    // Where the Widgets button ends in the grid, when it's shown at the left end; otherwise 0. With the
    // taskbar's icons on the left, it's elsewhere, and one the taskbar has put aside is far off to
    // the left.
    static double WidgetsButtonEnd(wux::FrameworkElement const& button, wuxc::Grid const& grid) {
        try {
            if (button.Visibility() != wux::Visibility::Visible || button.ActualWidth() <= 0) {
                return 0;
            }
            double start = button.TransformToVisual(grid).TransformPoint(winrt::Windows::Foundation::Point{0, 0}).X;
            return start >= 0 && start < grid.ActualWidth() / 2 ? start + button.ActualWidth() : 0;
        } catch (...) {
            return 0;  // Out of the taskbar's layout.
        }
    }

    // The Widgets button shown at the left end, among the elements of its name.
    static wux::FrameworkElement FindWidgetsButton(wux::DependencyObject const& parent, wuxc::Grid const& grid, int depth) {
        int count = depth > 0 ? wuxm::VisualTreeHelper::GetChildrenCount(parent) : 0;
        for (int i = 0; i < count; i++) {
            auto child = wuxm::VisualTreeHelper::GetChild(parent, i);
            if (auto element = child.try_as<wux::FrameworkElement>();
                element && element.Name() == L"AugmentedEntryPointButton" && WidgetsButtonEnd(element, grid) > 0) {
                return element;
            }
            if (auto found = FindWidgetsButton(child, grid, depth - 1)) {
                return found;
            }
        }
        return nullptr;
    }

    static constexpr int kLenientAttempts = 20;    // 5 seconds: then a slot's missing element doesn't hold up another display's taskbar.
    static constexpr int kSecondaryAttempts = 80;  // 20 seconds.

    HWND main_ = nullptr;     // The main display's taskbar.
    HWND taskbar_ = nullptr;  // The one the widget is in, or going into.
    int display_ = 0;         // The display chosen, as Attach last read it.
    HWND failed_ = nullptr;   // Another display's taskbar whose layout never came,
    int failedDisplay_ = -1;  // while this display was chosen.
    bool wanted_ = false;     // The widget belongs in a taskbar (until Detach).
    Slot slot_ = Slot::Tray;
    View* view_ = nullptr;
    wux::FrameworkElement element_{nullptr};
    wux::FrameworkElement::LayoutUpdated_revoker layoutRevoker_;
    wux::FrameworkElement widgetsButton_{nullptr};  // The Widgets button, once found, at the left end.
    UINT_PTR retryTimer_ = 0;
    static inline WidgetHost* retrying_ = nullptr;
    int attempts_ = 0;
};

[[clang::no_destroy]] std::optional<WidgetHost> g_host{std::in_place};  // Not destroyed: see g_bridge.

// From the app's thread, as displays and their taskbars come and go: the widget follows its display
// (WidgetHost::FollowDisplays).
void FollowChosenDisplay() {
    if (HWND main = OwnTaskbar()) {
        RunOnWindowThread(main, [main]() { g_host->FollowDisplays(main); });
    }
}

// The colors of the widget's highlights, as the taskbar's buttons have them. Its text and icons
// follow the taskbar's light or dark theme by themselves.
struct Highlights {
    winrt::Windows::UI::Color hover;
    winrt::Windows::UI::Color pressed;
};

Highlights HighlightsFor(wux::FrameworkElement const& element) {
    if (element.ActualTheme() == wux::ElementTheme::Light) {
        return {{0x12, 0x1C, 0x1C, 0x1C}, {0x0B, 0x1C, 0x1C, 0x1C}};
    }
    return {{0x18, 0xFF, 0xFF, 0xFF}, {0x10, 0xFF, 0xFF, 0xFF}};
}

// A part of the widget to click, scroll or hover, highlighted like the taskbar's buttons. What's
// done to it goes to the app, as messages with the part's number.
class Part {
public:
    // For the widget's own flyouts, on the taskbar's thread.
    std::function<void(bool entered)> onHover;
    std::function<void()> onPress;
    std::function<void()> onClick;  // Left-clicked, after the app is told.

    // plainOnClick: drops the highlight on a click, as the click shows something that copies the
    // screen.
    wuxc::Border Make(int part, wux::UIElement const& content, const wchar_t* name, bool plainOnClick = false) {
        Forget();
        part_ = part;
        plainOnClick_ = plainOnClick;
        hovered_ = pressed_ = false;
        wheelRemainder_ = 0;
        border_ = wuxc::Border();
        border_.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(4));
        border_.Margin(wux::ThicknessHelper::FromLengths(2, 4, 2, 4));
        border_.Background(wuxm::SolidColorBrush(winrt::Windows::UI::Color{}));  // Clear, but it takes the mouse.
        border_.Child(content);
        wux::Automation::AutomationProperties::SetName(border_, name);
        enteredRevoker_ = border_.PointerEntered(winrt::auto_revoke, [this](auto const&, auto const&) {
            hovered_ = true;
            Paint();
            if (onHover) {
                onHover(true);
            }
        });
        exitedRevoker_ = border_.PointerExited(winrt::auto_revoke, [this](auto const&, auto const&) {
            hovered_ = pressed_ = false;
            Paint();
            if (onHover) {
                onHover(false);
            }
        });
        captureLostRevoker_ = border_.PointerCaptureLost(winrt::auto_revoke, [this](auto const&, auto const&) {
            pressed_ = false;
            Paint();
        });
        pressedRevoker_ = border_.PointerPressed(winrt::auto_revoke, [this](auto const&, wux::Input::PointerRoutedEventArgs const& args) {
            pressed_ = true;
            Paint();
            border_.CapturePointer(args.Pointer());
            args.Handled(true);
            if (onPress) {
                onPress();
            }
        });
        releasedRevoker_ = border_.PointerReleased(winrt::auto_revoke, [this](auto const&, wux::Input::PointerRoutedEventArgs const& args) { OnReleased(args); });
        // So the taskbar doesn't open its own menu too.
        rightTappedRevoker_ = border_.RightTapped(winrt::auto_revoke, [](auto const&, wux::Input::RightTappedRoutedEventArgs const& args) { args.Handled(true); });
        wheelRevoker_ = border_.PointerWheelChanged(winrt::auto_revoke, [this](auto const&, wux::Input::PointerRoutedEventArgs const& args) {
            if (part_ < 0) {
                return;  // Not one of the widget's parts (an app's icon in a list, say): what holds it gets the wheel.
            }
            auto properties = args.GetCurrentPoint(border_).Properties();
            if (properties.IsHorizontalMouseWheel()) {
                args.Handled(true);  // Sideways (a tilted wheel, or a touchpad swiped sideways): taken, and left alone.
                return;
            }
            // Precision touchpads scroll by fractions of a notch; they're added up.
            wheelRemainder_ += properties.MouseWheelDelta();
            int notches = wheelRemainder_ / WHEEL_DELTA;
            wheelRemainder_ -= notches * WHEEL_DELTA;
            if (notches != 0) {
                PostToApp(kWheelMessage, part_, notches);
            }
            args.Handled(true);
        });
        themeRevoker_ = border_.ActualThemeChanged(winrt::auto_revoke, [this](auto const&, auto const&) { Paint(); });
        return border_;
    }

    wuxc::Border Border() const { return border_; }

    // Lets go of its element, taking its handlers off it first: the element may outlive this.
    void Forget() {
        enteredRevoker_.revoke();
        exitedRevoker_.revoke();
        captureLostRevoker_.revoke();
        pressedRevoker_.revoke();
        releasedRevoker_.revoke();
        rightTappedRevoker_.revoke();
        wheelRevoker_.revoke();
        themeRevoker_.revoke();
        border_ = nullptr;
    }

    ~Part() { Forget(); }

private:
    void OnReleased(wux::Input::PointerRoutedEventArgs const& args) {
        auto point = args.GetCurrentPoint(border_);
        bool wasPressed = pressed_;
        pressed_ = false;
        border_.ReleasePointerCapture(args.Pointer());
        args.Handled(true);
        auto position = point.Position();
        // Pressing and sliding off it before letting go doesn't click it.
        bool click = wasPressed && position.X >= 0 && position.Y >= 0 && position.X < border_.ActualWidth() &&
                     position.Y < border_.ActualHeight();
        using winrt::Windows::UI::Input::PointerUpdateKind;
        PointerUpdateKind kind = point.Properties().PointerUpdateKind();
        if (click && kind == PointerUpdateKind::LeftButtonReleased && plainOnClick_) {
            hovered_ = false;
        }
        Paint();
        if (!click) {
            return;
        }
        switch (kind) {
            case PointerUpdateKind::LeftButtonReleased:
                PostToApp(kClickMessage, part_, (LPARAM)MouseButton::Left);
                if (onClick) {
                    onClick();
                }
                break;
            case PointerUpdateKind::MiddleButtonReleased:
                PostToApp(kClickMessage, part_, (LPARAM)MouseButton::Middle);
                break;
            case PointerUpdateKind::RightButtonReleased:
                g_menuTarget = border_;
                g_menuPoint = position;
                PostToApp(kClickMessage, part_, (LPARAM)MouseButton::Right);
                break;
            default:
                break;
        }
    }

    void Paint() {
        if (!border_) {
            return;
        }
        Highlights highlights = HighlightsFor(border_);
        border_.Background().as<wuxm::SolidColorBrush>().Color(pressed_   ? highlights.pressed
                                                                : hovered_ ? highlights.hover
                                                                           : winrt::Windows::UI::Color{});
    }

    int part_ = 0;
    bool plainOnClick_ = false;
    wuxc::Border border_{nullptr};
    wux::UIElement::PointerEntered_revoker enteredRevoker_;
    wux::UIElement::PointerExited_revoker exitedRevoker_;
    wux::UIElement::PointerCaptureLost_revoker captureLostRevoker_;
    wux::UIElement::PointerPressed_revoker pressedRevoker_;
    wux::UIElement::PointerReleased_revoker releasedRevoker_;
    wux::UIElement::RightTapped_revoker rightTappedRevoker_;
    wux::UIElement::PointerWheelChanged_revoker wheelRevoker_;
    wux::FrameworkElement::ActualThemeChanged_revoker themeRevoker_;
    bool hovered_ = false;
    bool pressed_ = false;
    int wheelRemainder_ = 0;
};

// Closes a flyout opened by hovering a part of the widget once the mouse is off both the flyout and
// the part for a moment (it may be crossing the gap between them), but not while a mouse button is
// held (dragging a slider, say). The flyout's own dismissal can't see the mouse leave for the
// desktop, only for the rest of the taskbar.
class HoverCloser {
public:
    // Watches the flyout, just opened from its part, which the mouse is on; close closes it.
    void Start(wuxc::Primitives::FlyoutBase const& flyout, wux::FrameworkElement const& content, std::function<void()> close) {
        Stop();
        close_ = std::move(close);
        partHovered_ = true;
        flyoutHovered_ = false;
        awayTicks_ = 0;
        openedRevoker_ = flyout.Opened(winrt::auto_revoke, [this, content](auto const&, auto const&) { WatchPresenter(content); });
        if (!timer_) {
            timer_ = wux::DispatcherTimer();
            timer_.Interval(std::chrono::milliseconds(100));
            tickRevoker_ = timer_.Tick(winrt::auto_revoke, [this](auto const&, auto const&) { Tick(); });
        }
        timer_.Start();
    }

    // The mouse came onto the flyout's part, or left it.
    void PartHovered(bool hovered) { partHovered_ = hovered; }

    void Stop() {
        if (timer_) {
            timer_.Stop();
        }
        openedRevoker_.revoke();
        enteredRevoker_.revoke();
        exitedRevoker_.revoke();
        close_ = nullptr;
    }

    // Lets go of its timer too, as the widget goes.
    void Forget() {
        Stop();
        tickRevoker_.revoke();
        timer_ = nullptr;
    }

private:
    // Hears the mouse on the flyout's presenter, around the content with its padding.
    void WatchPresenter(wux::FrameworkElement const& content) {
        wux::DependencyObject element = content;
        while (element && !element.try_as<wuxc::FlyoutPresenter>()) {
            element = wuxm::VisualTreeHelper::GetParent(element);
        }
        wux::UIElement target = element ? element.as<wux::UIElement>() : content.as<wux::UIElement>();
        enteredRevoker_ = target.PointerEntered(winrt::auto_revoke, [this](auto const&, auto const&) { flyoutHovered_ = true; });
        exitedRevoker_ = target.PointerExited(winrt::auto_revoke, [this](auto const&, auto const&) { flyoutHovered_ = false; });
    }

    void Tick() {
        bool held = GetAsyncKeyState(VK_LBUTTON) < 0 || GetAsyncKeyState(VK_RBUTTON) < 0 || GetAsyncKeyState(VK_MBUTTON) < 0;
        if (partHovered_ || flyoutHovered_ || held) {
            awayTicks_ = 0;
            return;
        }
        if (++awayTicks_ >= 3 && close_) {
            timer_.Stop();
            auto close = close_;  // Closing stops this, letting go of close_.
            close();
        }
    }

    std::function<void()> close_;
    wux::DispatcherTimer timer_{nullptr};
    wux::DispatcherTimer::Tick_revoker tickRevoker_;
    wuxc::Primitives::FlyoutBase::Opened_revoker openedRevoker_;
    wux::UIElement::PointerEntered_revoker enteredRevoker_;
    wux::UIElement::PointerExited_revoker exitedRevoker_;
    bool partHovered_ = false;
    bool flyoutHovered_ = false;
    int awayTicks_ = 0;
};

wuxc::FontIcon MakeGlyph(const wchar_t* glyph, double size) {
    wuxc::FontIcon icon;
    icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    icon.Glyph(glyph);
    icon.FontSize(size);
    return icon;
}

void AddMenuEntries(winrt::Windows::Foundation::Collections::IVector<wuxc::MenuFlyoutItemBase> const& items,
                    const std::vector<MenuEntry>& entries, std::shared_ptr<int> chosen) {
    for (const MenuEntry& entry : entries) {
        size_t tab = entry.text.find(L'\t');
        winrt::hstring text(entry.text.substr(0, tab));
        switch (entry.kind) {
            case MenuEntry::Kind::Separator:
                items.Append(wuxc::MenuFlyoutSeparator());
                break;
            case MenuEntry::Kind::Heading: {
                wuxc::MenuFlyoutItem item;
                item.Text(text);
                item.IsEnabled(false);
                items.Append(item);
                break;
            }
            case MenuEntry::Kind::Submenu: {
                wuxc::MenuFlyoutSubItem submenu;
                submenu.Text(text);
                submenu.IsEnabled(entry.enabled);
                AddMenuEntries(submenu.Items(), entry.entries, chosen);
                items.Append(submenu);
                break;
            }
            case MenuEntry::Kind::Item: {
                wuxc::MenuFlyoutItem item{nullptr};
                if (entry.checked) {
                    wuxc::ToggleMenuFlyoutItem toggle;
                    toggle.IsChecked(true);
                    item = toggle;
                } else {
                    item = wuxc::MenuFlyoutItem();
                }
                item.Text(text);
                if (tab != std::wstring::npos) {
                    item.KeyboardAcceleratorTextOverride(entry.text.substr(tab + 1));
                }
                item.IsEnabled(entry.enabled);
                g_menuClicks->push_back(
                    item.Click(winrt::auto_revoke, [chosen, command = entry.command](auto const&, auto const&) { *chosen = command; }));
                items.Append(item);
                break;
            }
        }
    }
}

// Commands of the widget's own: moving it among the others in its slot, the widgets' icons,
// putting it in another slot (down from kFirstSlotCommand, one for each of kSlotChoices), and on
// another display's taskbar (down from kFirstDisplayCommand, one for each of DisplayChoices).
constexpr int kMoveLeftCommand = -1;
constexpr int kMoveRightCommand = -2;
constexpr int kChangeIconsCommand = -3;
constexpr int kFirstSlotCommand = -10;
constexpr int kFirstDisplayCommand = -100;

// A submenu item with a check if it's the one chosen; command goes in chosen when it's clicked.
wuxc::MenuFlyoutItem ChoiceItem(const std::wstring& text, bool checked, int command, std::shared_ptr<int> const& chosen) {
    wuxc::MenuFlyoutItem item{nullptr};
    if (checked) {
        wuxc::ToggleMenuFlyoutItem toggle;
        toggle.IsChecked(true);
        item = toggle;
    } else {
        item = wuxc::MenuFlyoutItem();
    }
    item.Text(text);
    g_menuClicks->push_back(item.Click(winrt::auto_revoke, [chosen, command](auto const&, auto const&) { *chosen = command; }));
    return item;
}

// Opens the menu where the widget was last right-clicked, with Position, Show on (with more than
// one display's taskbar), Move left and Move right when other widgets share its slot, and Change
// icons…. The chosen item goes to the app once the menu has closed, so what it does (a screenshot,
// say) doesn't have the menu in it.
void ShowMenu(const std::vector<MenuEntry>& entries) {
    auto target = g_menuTarget && g_menuTarget.XamlRoot() ? g_menuTarget : g_host->Element();
    if (!target || !target.XamlRoot()) {
        return;
    }
    ForgetMenu(true);
    auto chosen = std::make_shared<int>(0);
    wuxc::MenuFlyout menu;
    AddMenuEntries(menu.Items(), entries, chosen);
    menu.Items().Append(wuxc::MenuFlyoutSeparator());
    wuxc::MenuFlyoutSubItem position;
    position.Text(L"Position");
    for (size_t i = 0; i < std::size(kSlotChoices); i++) {
        position.Items().Append(ChoiceItem(kSlotChoices[i].label, kSlotChoices[i].slot == g_host->CurrentSlot(), kFirstSlotCommand - (int)i, chosen));
    }
    menu.Items().Append(position);
    int display = ReadDisplay();
    auto displays = std::make_shared<std::vector<DisplayChoice>>(DisplayChoices(g_host->MainTaskbar(), display));
    if (displays->size() > 1) {
        // The main display is the one chosen by its number too.
        if (display == TaskbarDisplay(g_host->MainTaskbar())) {
            display = 0;
        }
        wuxc::MenuFlyoutSubItem showOn;
        showOn.Text(L"Show on");
        for (size_t i = 0; i < displays->size(); i++) {
            bool checked = (*displays)[i].display == display;
            std::wstring label = (*displays)[i].label;
            if (checked && g_host->CouldntShowOn(display)) {
                label += L" (couldn't show it there: click to try again)";
            }
            auto item = ChoiceItem(label, checked, kFirstDisplayCommand - (int)i, chosen);
            item.IsEnabled((*displays)[i].enabled);
            showOn.Items().Append(item);
        }
        menu.Items().Append(showOn);
    }
    if (g_host->CanMove(-1) || g_host->CanMove(1)) {
        for (int command : {kMoveLeftCommand, kMoveRightCommand}) {
            wuxc::MenuFlyoutItem item;
            item.Text(command == kMoveLeftCommand ? L"Move left" : L"Move right");
            item.IsEnabled(g_host->CanMove(command == kMoveLeftCommand ? -1 : 1));
            g_menuClicks->push_back(item.Click(winrt::auto_revoke, [chosen, command](auto const&, auto const&) { *chosen = command; }));
            menu.Items().Append(item);
        }
    }
    wuxc::MenuFlyoutItem icons;
    icons.Text(L"Change icons…");
    g_menuClicks->push_back(icons.Click(winrt::auto_revoke, [chosen](auto const&, auto const&) { *chosen = kChangeIconsCommand; }));
    menu.Items().Append(icons);
    g_menuClosed = menu.Closed([chosen, displays](auto const& sender, auto const&) {
        if (g_menu == sender) {
            ForgetMenu(false);  // This handler too, which runs to its end.
        }
        if (*chosen == kMoveLeftCommand || *chosen == kMoveRightCommand) {
            g_host->Move(*chosen == kMoveLeftCommand ? -1 : 1);
        } else if (*chosen == kChangeIconsCommand) {
            PostToApp(kChangeIconsMessage, 0, 0);
        } else if (*chosen <= kFirstSlotCommand && kFirstSlotCommand - *chosen < (int)std::size(kSlotChoices)) {
            g_host->MoveTo(kSlotChoices[kFirstSlotCommand - *chosen].slot);
        } else if (*chosen <= kFirstDisplayCommand && kFirstDisplayCommand - *chosen < (int)displays->size()) {
            g_host->MoveToDisplay((*displays)[kFirstDisplayCommand - *chosen].display);
        } else if (*chosen > 0) {
            PostToApp(kMenuCommandMessage, *chosen, 0);
        }
    });
    menu.ShouldConstrainToRootBounds(false);  // Above the taskbar, outside its XAML.
    wuxc::Primitives::FlyoutShowOptions options;
    options.Position(g_menuPoint);
    options.Placement(wuxc::Primitives::FlyoutPlacementMode::TopEdgeAlignedLeft);
    g_menu = menu;
    menu.ShowAt(target, options);
}

// ---- The icon picker: the icons of every widget running, and the icon font's glyphs to give them

// The Windows icon font's glyphs, from its own list of its characters (read once).
const std::vector<wchar_t>& FontGlyphs() {
    static const std::vector<wchar_t> glyphs = [] {
        std::vector<wchar_t> found;
        HDC dc = CreateCompatibleDC(nullptr);
        HFONT font = CreateFontW(-32, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                 DEFAULT_QUALITY, DEFAULT_PITCH, L"Segoe Fluent Icons");
        if (dc && font) {
            HGDIOBJ previous = SelectObject(dc, font);
            if (DWORD size = GetFontUnicodeRanges(dc, nullptr)) {
                std::vector<BYTE> buffer(size);
                auto set = (GLYPHSET*)buffer.data();
                if (GetFontUnicodeRanges(dc, set)) {
                    for (DWORD i = 0; i < set->cRanges; i++) {
                        int low = set->ranges[i].wcLow;
                        for (int c = low; c < low + set->ranges[i].cGlyphs; c++) {
                            if (WidgetIcons::IsGlyph(c)) {
                                found.push_back((wchar_t)c);
                            }
                        }
                    }
                }
            }
            SelectObject(dc, previous);
        }
        if (font) {
            DeleteObject(font);
        }
        if (dc) {
            DeleteDC(dc);
        }
        return found;
    }();
    return glyphs;
}

// A flyout over the widget with every running widget's icons: choose one, then a glyph for it from
// the font's, or type its code. Each choice goes to the app at once, which passes it to the icon's
// widget.
class IconPicker {
public:
    void Show(std::vector<WidgetIcons::PickerWidget> widgets, wux::FrameworkElement const& target) {
        Forget(true);
        widgets_ = std::move(widgets);
        if (widgets_.empty()) {
            return;
        }
        wuxc::StackPanel panel;
        panel.Width(420);
        auto title = Text(L"Icons", 14);
        title.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
        panel.Children().Append(title);
        auto hint = Text(L"Choose an icon, then a glyph for it.", 12);
        hint.Opacity(0.75);
        hint.Margin(wux::ThicknessHelper::FromLengths(0, 2, 0, 0));
        panel.Children().Append(hint);
        // The icons scroll on their own once there are too many to fit (Taskbar Audio Flipper lists
        // its devices too), so the glyphs below stay in view in a flyout as tall as it can be.
        wuxc::StackPanel groups;
        for (size_t w = 0; w < widgets_.size(); w++) {
            auto name = Text(widgets_[w].name, 12);
            name.Opacity(0.75);
            name.Margin(wux::ThicknessHelper::FromLengths(0, 12, 0, 4));
            groups.Children().Append(name);
            wuxc::VariableSizedWrapGrid tiles;
            tiles.Orientation(wuxc::Orientation::Horizontal);
            tiles.ItemWidth(70);
            tiles.ItemHeight(62);
            for (size_t i = 0; i < widgets_[w].icons.size(); i++) {
                tiles.Children().Append(MakeTile(w, i));
            }
            groups.Children().Append(tiles);
        }
        // As tall as fits above the taskbar the widget is in with the rest of the flyout: its title
        // and hint (37), the Code row (50), the glyphs (180), and the flyout's padding (25), in at
        // most the 758 a flyout can have. The room is its display's work area's, or less up to the
        // taskbar's top, when the work area takes it in (it hides itself).
        double groupsHeight = 460;
        HWND tray = g_host->Taskbar() ? g_host->Taskbar() : OwnTaskbar();
        RECT bar{};
        MONITORINFO monitor{sizeof(monitor)};
        if (tray && target.XamlRoot() && GetWindowRect(tray, &bar) && GetMonitorInfoW(MonitorFromWindow(tray, MONITOR_DEFAULTTONEAREST), &monitor)) {
            double room = monitor.rcWork.bottom - monitor.rcWork.top;
            if (bar.top > monitor.rcMonitor.top) {
                room = std::min(room, (double)(bar.top - monitor.rcMonitor.top));
            }
            double above = room / target.XamlRoot().RasterizationScale();
            groupsHeight = std::clamp(std::min(758.0, above - 8) - 25 - 37 - 50 - 180, 62.0, 460.0);
        }
        wuxc::ScrollViewer scroller;
        scroller.MaxHeight(groupsHeight);
        scroller.VerticalScrollBarVisibility(wuxc::ScrollBarVisibility::Auto);
        scroller.Content(groups);
        panel.Children().Append(scroller);

        // The chosen icon, its glyph's code, and its own glyph back.
        wuxc::Grid row;
        row.Margin(wux::ThicknessHelper::FromLengths(0, 12, 0, 6));
        for (auto width : {wux::GridLengthHelper::FromValueAndType(1, wux::GridUnitType::Star), wux::GridLengthHelper::Auto(),
                           wux::GridLengthHelper::Auto()}) {
            wuxc::ColumnDefinition column;
            column.Width(width);
            row.ColumnDefinitions().Append(column);
        }
        selected_ = Text(L"", 12);
        selected_.VerticalAlignment(wux::VerticalAlignment::Center);
        selected_.TextTrimming(wux::TextTrimming::CharacterEllipsis);
        row.Children().Append(selected_);
        code_ = wuxc::TextBox();
        code_.Width(84);
        code_.MaxLength(6);
        code_.PlaceholderText(L"Code");
        code_.Margin(wux::ThicknessHelper::FromLengths(8, 0, 0, 0));
        wux::Automation::AutomationProperties::SetName(code_, L"Glyph code");
        wuxc::Grid::SetColumn(code_, 1);
        codeKey_ = code_.KeyDown(winrt::auto_revoke, [this](auto const&, wux::Input::KeyRoutedEventArgs const& args) {
            if (args.Key() == winrt::Windows::System::VirtualKey::Enter) {
                args.Handled(true);
                ChooseCode();
            }
        });
        row.Children().Append(code_);
        wuxc::Button reset;
        reset.Content(winrt::box_value(L"Default"));
        reset.Margin(wux::ThicknessHelper::FromLengths(8, 0, 0, 0));
        wuxc::Grid::SetColumn(reset, 2);
        resetClick_ = reset.Click(winrt::auto_revoke, [this](auto const&, auto const&) {
            if (auto icon = Selected()) {
                Choose(icon->glyph);
            }
        });
        row.Children().Append(reset);
        panel.Children().Append(row);

        // The font's glyphs. Its own collection holds them, so nothing of the mod's stays in XAML.
        grid_ = wuxc::GridView();
        grid_.Height(180);
        grid_.SelectionMode(wuxc::ListViewSelectionMode::Single);
        grid_.IsItemClickEnabled(true);
        grid_.ItemTemplate(wux::Markup::XamlReader::Load(L"<DataTemplate xmlns=\"http://schemas.microsoft.com/winfx/2006/xaml/presentation\">"
                                                         L"<FontIcon Glyph=\"{Binding}\" FontFamily=\"Segoe Fluent Icons\" FontSize=\"20\" "
                                                         L"Width=\"32\" Height=\"32\"/></DataTemplate>")
                               .as<wux::DataTemplate>());
        for (wchar_t glyph : FontGlyphs()) {
            grid_.Items().Append(winrt::box_value(winrt::hstring(&glyph, 1)));
        }
        itemClick_ = grid_.ItemClick(winrt::auto_revoke, [this](auto const&, wuxc::ItemClickEventArgs const& args) {
            winrt::hstring glyph = winrt::unbox_value_or<winrt::hstring>(args.ClickedItem(), L"");
            if (glyph.size() == 1) {
                Choose(glyph[0]);
            }
        });
        panel.Children().Append(grid_);

        flyout_ = wuxc::Flyout();
        flyout_.ShouldConstrainToRootBounds(false);  // Above the taskbar, outside its XAML.
        flyout_.Content(panel);
        closed_ = flyout_.Closed(winrt::auto_revoke, [this](auto const&, auto const&) { Forget(false); });
        // Again once it's open: the glyphs can only be scrolled to the chosen icon's then.
        opened_ = flyout_.Opened(winrt::auto_revoke, [this](auto const&, auto const&) { ShowSelected(); });
        Select(0, 0);
        wuxc::Primitives::FlyoutShowOptions options;
        options.Placement(wuxc::Primitives::FlyoutPlacementMode::Top);
        flyout_.ShowAt(target, options);
    }

    // Lets go of it, hiding it first if asked, with the mod's handlers taken off: as it closes, or
    // the widget goes.
    void Forget(bool hide) {
        closed_.revoke();
        opened_.revoke();
        if (hide && flyout_) {
            try {
                flyout_.Hide();
            } catch (...) {
            }
        }
        codeKey_.revoke();
        resetClick_.revoke();
        itemClick_.revoke();
        tiles_.clear();
        flyout_ = nullptr;
        grid_ = nullptr;
        code_ = nullptr;
        selected_ = nullptr;
        widgets_.clear();
    }

private:
    struct Tile {
        size_t widget = 0;
        size_t icon = 0;
        wuxc::Primitives::ToggleButton button{nullptr};
        wuxc::FontIcon glyph{nullptr};
        wuxc::Primitives::ButtonBase::Click_revoker click;
    };

    static wuxc::TextBlock Text(const std::wstring& text, double size) {
        wuxc::TextBlock block;
        block.Text(text);
        block.FontSize(size);
        return block;
    }

    static std::wstring HexCode(wchar_t glyph) {
        std::wstring code;
        for (int shift = 12; shift >= 0; shift -= 4) {
            code += L"0123456789ABCDEF"[(glyph >> shift) & 0xF];
        }
        return code;
    }

    wuxc::Primitives::ToggleButton MakeTile(size_t widget, size_t icon) {
        const WidgetIcons::PickerIcon& item = widgets_[widget].icons[icon];
        wuxc::StackPanel content;
        auto glyph = MakeGlyph(std::wstring(1, item.current).c_str(), 20);
        glyph.HorizontalAlignment(wux::HorizontalAlignment::Center);
        content.Children().Append(glyph);
        auto name = Text(item.name, 11);
        name.HorizontalAlignment(wux::HorizontalAlignment::Center);
        name.TextTrimming(wux::TextTrimming::CharacterEllipsis);
        name.MaxWidth(60);
        name.Margin(wux::ThicknessHelper::FromLengths(0, 4, 0, 0));
        content.Children().Append(name);
        wuxc::Primitives::ToggleButton button;
        button.Width(66);
        button.Height(58);
        button.Padding(wux::ThicknessHelper::FromLengths(3, 4, 3, 4));
        button.Content(content);
        wuxc::ToolTipService::SetToolTip(button, winrt::box_value(winrt::hstring(item.name)));
        wux::Automation::AutomationProperties::SetName(button, item.name);
        Tile tile;
        tile.widget = widget;
        tile.icon = icon;
        tile.button = button;
        tile.glyph = glyph;
        tile.click = button.Click(winrt::auto_revoke, [this, widget, icon](auto const&, auto const&) { Select(widget, icon); });
        tiles_.push_back(std::move(tile));
        return button;
    }

    WidgetIcons::PickerIcon* Selected() {
        if (selectedWidget_ >= widgets_.size() || selectedIcon_ >= widgets_[selectedWidget_].icons.size()) {
            return nullptr;
        }
        return &widgets_[selectedWidget_].icons[selectedIcon_];
    }

    void Select(size_t widget, size_t icon) {
        selectedWidget_ = widget;
        selectedIcon_ = icon;
        for (Tile& tile : tiles_) {
            tile.button.IsChecked(tile.widget == widget && tile.icon == icon);
        }
        ShowSelected();
    }

    // The chosen icon's name and glyph, picked out among the font's.
    void ShowSelected() {
        WidgetIcons::PickerIcon* icon = Selected();
        if (!icon) {
            return;
        }
        selected_.Text(icon->name + L" (" + widgets_[selectedWidget_].name + L")");
        code_.Text(HexCode(icon->current));
        const std::vector<wchar_t>& glyphs = FontGlyphs();
        auto found = std::find(glyphs.begin(), glyphs.end(), icon->current);
        if (found == glyphs.end()) {
            grid_.SelectedIndex(-1);
            return;
        }
        int index = (int)(found - glyphs.begin());
        grid_.SelectedIndex(index);
        grid_.ScrollIntoView(grid_.Items().GetAt(index));
    }

    // Gives the chosen icon the glyph, and tells the app, which passes it to the icon's widget.
    void Choose(wchar_t glyph) {
        WidgetIcons::PickerIcon* icon = Selected();
        if (!icon || !WidgetIcons::IsGlyph(glyph)) {
            return;
        }
        icon->current = glyph;
        for (Tile& tile : tiles_) {
            if (tile.widget == selectedWidget_ && tile.icon == selectedIcon_) {
                tile.glyph.Glyph(std::wstring(1, glyph));
            }
        }
        ShowSelected();
        PostToApp(kChooseIconMessage, (selectedWidget_ << 8) | selectedIcon_, glyph == icon->glyph ? 0 : glyph);
    }

    // The glyph whose code was typed: "E7C8", "U+E7C8" or "0xE7C8".
    void ChooseCode() {
        std::wstring text(code_.Text());
        for (const wchar_t* prefix : {L"U+", L"u+", L"0x", L"0X"}) {
            if (text.starts_with(prefix)) {
                text.erase(0, 2);
            }
        }
        wchar_t* end = nullptr;
        unsigned long code = text.empty() ? 0 : wcstoul(text.c_str(), &end, 16);
        if (end && *end == 0 && WidgetIcons::IsGlyph((int)code)) {
            Choose((wchar_t)code);
        } else {
            ShowSelected();  // Back to the glyph it has.
        }
    }

    std::vector<WidgetIcons::PickerWidget> widgets_;
    size_t selectedWidget_ = 0;
    size_t selectedIcon_ = 0;
    std::vector<Tile> tiles_;
    wuxc::Flyout flyout_{nullptr};
    wuxc::GridView grid_{nullptr};
    wuxc::TextBox code_{nullptr};
    wuxc::TextBlock selected_{nullptr};
    wuxc::Primitives::FlyoutBase::Closed_revoker closed_;
    wuxc::Primitives::FlyoutBase::Opened_revoker opened_;
    wux::UIElement::KeyDown_revoker codeKey_;
    wuxc::Primitives::ButtonBase::Click_revoker resetClick_;
    wuxc::ListViewBase::ItemClick_revoker itemClick_;
};

[[clang::no_destroy]] std::optional<IconPicker> g_iconPicker{std::in_place};  // Not destroyed: see g_bridge.

void ForgetIconPicker(bool hide) {
    if (g_iconPicker) {
        g_iconPicker->Forget(hide);
    }
}

// Opens the icon picker where the widget was last right-clicked, with the icons the app gathered.
void ShowIconPicker(std::vector<WidgetIcons::PickerWidget> widgets) {
    auto target = g_menuTarget && g_menuTarget.XamlRoot() ? g_menuTarget : g_host->Element();
    if (target && target.XamlRoot() && g_iconPicker) {
        g_iconPicker->Show(std::move(widgets), target);
    }
}

}  // namespace TaskbarXaml

namespace WidgetIcons {

std::vector<PickerWidget> g_pickerWidgets;  // The widgets in the picker last opened (on the app's thread).

BOOL CALLBACK FindWidget(HWND window, LPARAM found) {
    if (GetPropW(window, kWindowProperty) && InThisProcess(window)) {
        ((std::vector<HWND>*)found)->push_back(window);
    }
    return TRUE;
}

// Asks every widget running in this Explorer for its icons, this one's too, and opens the picker
// with them. On the app's thread: owner is the app's owner window, where the answers come.
void OpenPicker(HWND owner) {
    std::vector<HWND> windows;
    EnumWindows(FindWidget, (LPARAM)&windows);
    std::vector<PickerWidget> widgets;
    g_collecting = &widgets;
    for (HWND window : windows) {
        Send(window, owner, kQuery, L"");
    }
    g_collecting = nullptr;
    std::stable_sort(widgets.begin(), widgets.end(), [](const PickerWidget& a, const PickerWidget& b) { return a.order < b.order; });
    g_pickerWidgets = widgets;
    TaskbarXaml::g_bridge->Post([widgets]() { TaskbarXaml::ShowIconPicker(widgets); });
}

// Passes a glyph chosen in the picker (0 for the icon's own) to the icon's widget.
void Choose(HWND owner, WPARAM which, LPARAM glyph) {
    size_t widget = which >> 8;
    size_t icon = which & 0xFF;
    if (widget < g_pickerWidgets.size() && icon < g_pickerWidgets[widget].icons.size()) {
        Send(g_pickerWidgets[widget].window, owner, kSet, g_pickerWidgets[widget].icons[icon].id + L"\t" + std::to_wstring((int)glyph));
    }
}

}  // namespace WidgetIcons

// Worker threads (switching the webcam) whose results come back to the UI thread as messages.
// Finished ones are closed as new ones start.
class WorkerThreads {
public:
    bool Start(LPTHREAD_START_ROUTINE run, void* parameter) {
        threads_.erase(std::remove_if(threads_.begin(), threads_.end(),
                                      [](HANDLE thread) {
                                          bool finished = WaitForSingleObject(thread, 0) == WAIT_OBJECT_0;
                                          if (finished) {
                                              CloseHandle(thread);
                                          }
                                          return finished;
                                      }),
                       threads_.end());
        HANDLE thread = CreateThread(nullptr, 0, run, parameter, 0, nullptr);
        if (!thread) {
            return false;
        }
        threads_.push_back(thread);
        return true;
    }

    // Waits for any still running, however long that takes: the mod's code mustn't be running when
    // Windhawk unloads it from Explorer. Tell them to stop first.
    void WaitAll() {
        for (HANDLE thread : threads_) {
            WaitForSingleObject(thread, INFINITE);
            CloseHandle(thread);
        }
        threads_.clear();
    }

    ~WorkerThreads() { WaitAll(); }

private:
    std::vector<HANDLE> threads_;
};

// Runs the UI on its own thread with a message loop, for Wh_ModInit/Wh_ModUninit.
class UiThread {
public:
    // run is called on the new thread (with COM and GDI+ set up) and returns an object that lives
    // until the mod is unloaded, or null if it couldn't start (the thread then ends). Returns once
    // the thread is running, without waiting for that: Wh_ModInit can run on Explorer's main
    // thread while Explorer starts.
    bool Start(std::function<std::shared_ptr<void>()> run) {
        run_ = std::move(run);
        ready_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        thread_ = CreateThread(nullptr, 0, ThreadProc, this, 0, &threadId_);
        if (!thread_) {
            CloseHandle(ready_);
            ready_ = nullptr;
            return false;
        }
        WaitForSingleObject(ready_, INFINITE);  // Its message queue is there from then on, for Stop.
        return true;
    }

    // Ends the thread, waiting for it however long that takes: Windhawk unloads the mod from
    // Explorer as soon as Wh_ModUninit returns, and the mod's code still running then would crash
    // Explorer.
    void Stop() {
        if (!thread_) {
            return;
        }
        PostThreadMessageW(threadId_, WM_QUIT, 0, 0);
        WaitForSingleObject(thread_, INFINITE);
        CloseHandle(thread_);
        thread_ = nullptr;
        CloseHandle(ready_);
        ready_ = nullptr;
    }

private:
    static DWORD WINAPI ThreadProc(void* parameter) {
        auto self = (UiThread*)parameter;
        MSG message;
        PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // Creates the message queue.
        SetEvent(self->ready_);
        HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        ULONG_PTR gdiplusToken = 0;
        gp::GdiplusStartupInput startup;
        gp::GdiplusStartup(&gdiplusToken, &startup, nullptr);
        {
            std::shared_ptr<void> app = self->run_();
            while (app && GetMessageW(&message, nullptr, 0, 0) > 0) {
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
        }
        UnregisterWindowClasses();
        gp::GdiplusShutdown(gdiplusToken);
        if (SUCCEEDED(com)) {
            CoUninitialize();
        }
        return 0;
    }

    std::function<std::shared_ptr<void>()> run_;
    HANDLE thread_ = nullptr;
    HANDLE ready_ = nullptr;
    DWORD threadId_ = 0;
};

}  // namespace

////////////////////////////////////////////////////////////////////////////////
// AudioFlipper: audio devices, their icons, webcams and settings.

namespace {

// ---------------------------------------------------------------------------
// Audio devices, with the Windows Core Audio API.

const CLSID kClsidMMDeviceEnumerator = {0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
const IID kIidMMDeviceEnumerator = {0xA95664D2, 0x9614, 0x4F35, {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
const IID kIidAudioEndpointVolume = {0x5CDF2C82, 0x841E, 0x4546, {0x97, 0x22, 0x0C, 0xF7, 0x40, 0x78, 0x22, 0x9A}};
const IID kIidAudioSessionManager2 = {0x77AA99A0, 0x1BD6, 0x484F, {0x8B, 0xC7, 0x2C, 0x65, 0x4C, 0x9A, 0x9B, 0x6F}};
const IID kIidAudioSessionControl2 = {0xBFB7FF88, 0x7239, 0x4FC9, {0x8F, 0xA2, 0x07, 0xC9, 0x50, 0xBE, 0x9C, 0x6D}};
const IID kIidSimpleAudioVolume = {0x87CE5498, 0x68D6, 0x44E5, {0x92, 0x15, 0x6D, 0xA4, 0x7E, 0xF8, 0x83, 0xD8}};

// PKEY_Device_FriendlyName: the name plus the audio hardware ("Headset (4- USB Audio Device)").
const PROPERTYKEY kKeyFriendlyName = {{0xA45C254E, 0xDF1C, 0x4EFD, {0x80, 0x20, 0x67, 0xD1, 0x46, 0xA8, 0x50, 0xE0}}, 14};
// PKEY_Device_DeviceDesc: for an endpoint, its own name ("Headset").
const PROPERTYKEY kKeyEndpointName = {{0xA45C254E, 0xDF1C, 0x4EFD, {0x80, 0x20, 0x67, 0xD1, 0x46, 0xA8, 0x50, 0xE0}}, 2};
// PKEY_DeviceInterface_FriendlyName: the audio hardware ("4- USB Audio Device").
const PROPERTYKEY kKeyInterfaceName = {{0x026E516E, 0xB814, 0x414B, {0x83, 0xCD, 0x85, 0x6D, 0x6F, 0xEF, 0x48, 0x22}}, 2};
// PKEY_AudioEndpoint_FormFactor.
const PROPERTYKEY kKeyFormFactor = {{0x1DA5D803, 0xD492, 0x4EDD, {0x8C, 0x23, 0xE0, 0xC0, 0xFF, 0xEE, 0x7F, 0x0E}}, 0};

// Windows has no public API for changing the default audio device. IPolicyConfig is the
// undocumented interface the Sound control panel uses; it has been stable since Windows 7 and is
// what other device switchers (EarTrumpet, SoundSwitch) rely on.
const CLSID kClsidPolicyConfig = {0x870AF99C, 0x171D, 0x4F9E, {0xAF, 0x0D, 0xE6, 0x3D, 0xF4, 0x0C, 0x2B, 0xC9}};
const IID kIidPolicyConfig = {0xF8679F50, 0x850A, 0x41CF, {0x9C, 0x72, 0x43, 0x0F, 0x29, 0x02, 0x90, 0xC8}};

struct IPolicyConfig : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(PCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, INT, PINT64, PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR deviceId, ERole role) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};

// Releases a COM pointer when it goes out of scope.
template <typename T>
class ComPtr {
public:
    ComPtr() = default;
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    ~ComPtr() { Reset(); }
    T* operator->() const { return pointer_; }
    T* Get() const { return pointer_; }
    T** Put() {
        Reset();
        return &pointer_;
    }
    void Reset() {
        if (pointer_) {
            pointer_->Release();
            pointer_ = nullptr;
        }
    }
    explicit operator bool() const { return pointer_ != nullptr; }

private:
    T* pointer_ = nullptr;
};

const IID kIidMMNotificationClient = {0x7991EEC9, 0x7E89, 0x4D85, {0x83, 0x90, 0x6C, 0x70, 0x3C, 0xEC, 0x60, 0xC0}};
const IID kIidAudioEndpointVolumeCallback = {0x657804FA, 0xD6AD, 0x4496, {0x8A, 0x60, 0x35, 0x27, 0x52, 0xAF, 0x4F, 0x89}};

// Tells the UI thread, by posting a message to a window, when something the widget shows has
// changed: the default devices, a device's name or icon, or the default devices' volume or mute.
// Windows calls it on its own threads. While a message waits to be handled, no more are posted;
// Handled lets them through again.
class AudioChangeListener final : public IMMNotificationClient, public IAudioEndpointVolumeCallback {
public:
    AudioChangeListener(HWND window, UINT message) : window_(window), message_(message) {}

    void Handled() { pending_ = false; }

    ULONG STDMETHODCALLTYPE AddRef() override { return ++references_; }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG references = --references_;
        if (references == 0) {
            delete this;
        }
        return references;
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override {
        if (iid == IID_IUnknown || iid == kIidMMNotificationClient) {
            *object = static_cast<IMMNotificationClient*>(this);
        } else if (iid == kIidAudioEndpointVolumeCallback) {
            *object = static_cast<IAudioEndpointVolumeCallback*>(this);
        } else {
            *object = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { return Changed(); }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return Changed(); }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return Changed(); }

    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow, ERole role, LPCWSTR) override {
        return role == eConsole ? Changed() : S_OK;
    }

    // Only for the names and kind; Windows reports many other properties changing as well.
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY key) override {
        for (const PROPERTYKEY& shown : {kKeyFriendlyName, kKeyEndpointName, kKeyInterfaceName, kKeyFormFactor}) {
            if (key.fmtid == shown.fmtid && key.pid == shown.pid) {
                return Changed();
            }
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA) override { return Changed(); }

private:
    HRESULT Changed() {
        if (!pending_.exchange(true)) {
            PostMessageW(window_, message_, 0, 0);
        }
        return S_OK;
    }

    HWND window_;
    UINT message_;
    std::atomic<ULONG> references_{1};
    std::atomic<bool> pending_{false};
};

enum class DeviceKind { Speakers, Headphones, Headset, Display, Microphone };

struct AudioDevice {
    std::wstring id;
    std::wstring name;         // The device's own name, which can be changed in the Sound control panel ("Headset").
    std::wstring description;  // The audio hardware ("4- USB Advanced Audio Device").
    std::wstring fullName;     // Name plus the audio hardware ("Headset (4- USB Advanced Audio Device)").
    DeviceKind kind = DeviceKind::Speakers;
};

struct AudioStatus {
    AudioDevice device;
    float level = 0;  // Volume from 0 to 1.
    bool muted = false;
    wchar_t glyph = 0;  // The glyph chosen for the device in the icon picker, or 0 for its kind's.

    int Percent() const { return (int)std::lround(level * 100); }

    bool operator==(const AudioStatus& other) const {
        return device.id == other.device.id && device.name == other.device.name && device.description == other.device.description &&
               device.fullName == other.device.fullName && device.kind == other.device.kind && level == other.level &&
               muted == other.muted && glyph == other.glyph;
    }
};

std::wstring ReadStringProperty(IPropertyStore* store, const PROPERTYKEY& key) {
    PROPVARIANT value;
    PropVariantInit(&value);
    std::wstring text;
    if (SUCCEEDED(store->GetValue(key, &value)) && value.vt == VT_LPWSTR && value.pwszVal) {
        text = value.pwszVal;
    }
    PropVariantClear(&value);
    return text;
}

// Values of the EndpointFormFactor enum (mmdeviceapi.h).
DeviceKind ReadKind(IPropertyStore* store) {
    PROPVARIANT value;
    PropVariantInit(&value);
    DeviceKind kind = DeviceKind::Speakers;
    if (SUCCEEDED(store->GetValue(kKeyFormFactor, &value)) && value.vt == VT_UI4) {
        switch (value.ulVal) {
            case 3:  // Headphones
                kind = DeviceKind::Headphones;
                break;
            case 4:  // Microphone
                kind = DeviceKind::Microphone;
                break;
            case 5:  // Headset
            case 6:  // Handset
                kind = DeviceKind::Headset;
                break;
            case 9:  // DigitalAudioDisplayDevice (HDMI / DisplayPort monitor)
                kind = DeviceKind::Display;
                break;
        }
    }
    PropVariantClear(&value);
    return kind;
}

bool ReadDevice(IMMDevice* device, AudioDevice& info) {
    PWSTR id = nullptr;
    if (FAILED(device->GetId(&id))) {
        return false;
    }
    info.id = id;
    CoTaskMemFree(id);
    ComPtr<IPropertyStore> store;
    if (FAILED(device->OpenPropertyStore(STGM_READ, store.Put()))) {
        return false;
    }
    info.fullName = ReadStringProperty(store.Get(), kKeyFriendlyName);
    info.name = ReadStringProperty(store.Get(), kKeyEndpointName);
    if (Trim(info.name).empty()) {
        info.name = info.fullName.empty() ? L"Unknown device" : info.fullName;
    }
    if (info.fullName.empty()) {
        info.fullName = info.name;
    }
    info.description = ReadStringProperty(store.Get(), kKeyInterfaceName);
    info.kind = ReadKind(store.Get());
    return true;
}

int CompareNames(const std::wstring& a, const std::wstring& b) {
    return CompareStringEx(LOCALE_NAME_USER_DEFAULT, NORM_IGNORECASE, a.c_str(), -1, b.c_str(), -1, nullptr, nullptr, 0) - 2;
}

// An icon, as the volume mixer shows it.
struct IconImage {
    int size = 0;
    std::vector<uint8_t> pixels;  // Premultiplied BGRA, top row first.
};

// An app using the default output, as the volume mixer shows it: its sessions there, together.
struct AppVolume {
    DWORD processId = 0;  // 0 for Windows' system sounds.
    std::wstring name;
    std::shared_ptr<const IconImage> icon;  // None for the system sounds, or a program without one.
    float level = 0;
    bool muted = false;

    bool operator==(const AppVolume& other) const = default;
};

// The program a process runs, or nothing when it can't be read.
std::wstring ProgramOf(DWORD processId) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return {};
    }
    WCHAR path[MAX_PATH];
    DWORD length = MAX_PATH;
    std::wstring program = QueryFullProcessImageNameW(process, 0, path, &length) ? path : L"";
    CloseHandle(process);
    return program;
}

// A program's name as Windows shows it: its description ("Google Chrome"), or its file name.
std::wstring ProgramName(const std::wstring& path) {
    DWORD handle = 0;
    DWORD size = GetFileVersionInfoSizeW(path.c_str(), &handle);
    std::vector<BYTE> info(size);
    struct Translation {
        WORD language;
        WORD codePage;
    }* translations = nullptr;
    UINT length = 0;
    if (size && GetFileVersionInfoW(path.c_str(), 0, size, info.data()) &&
        VerQueryValueW(info.data(), L"\\VarFileInfo\\Translation", (void**)&translations, &length) && length >= sizeof(Translation)) {
        wchar_t key[64];
        swprintf(key, 64, L"\\StringFileInfo\\%04x%04x\\FileDescription", translations[0].language, translations[0].codePage);
        wchar_t* description = nullptr;
        if (VerQueryValueW(info.data(), key, (void**)&description, &length) && length > 1 && !Trim(description).empty()) {
            return Trim(description);
        }
    }
    std::wstring name = path.substr(path.find_last_of(L'\\') + 1);
    size_t dot = name.find_last_of(L'.');
    return dot == std::wstring::npos ? name : name.substr(0, dot);
}

// A program's icon, at 32 pixels.
std::shared_ptr<const IconImage> ProgramIcon(const std::wstring& path) {
    SHFILEINFOW file{};
    if (!SHGetFileInfoW(path.c_str(), 0, &file, sizeof(file), SHGFI_ICON | SHGFI_LARGEICON) || !file.hIcon) {
        return nullptr;
    }
    ICONINFO info{};
    std::shared_ptr<IconImage> image;
    if (GetIconInfo(file.hIcon, &info) && info.hbmColor) {
        BITMAP bitmap{};
        GetObjectW(info.hbmColor, sizeof(bitmap), &bitmap);
        int size = bitmap.bmWidth;
        if (size > 0 && size <= 256 && bitmap.bmHeight == size) {
            BITMAPINFO format{};
            format.bmiHeader = {sizeof(BITMAPINFOHEADER), size, -size, 1, 32, BI_RGB};
            image = std::make_shared<IconImage>();
            image->size = size;
            image->pixels.resize((size_t)size * size * 4);
            HDC screen = GetDC(nullptr);
            bool read = GetDIBits(screen, info.hbmColor, 0, size, image->pixels.data(), &format, DIB_RGB_COLORS) == size;
            // Icons without an alpha channel take their transparency from the mask.
            bool hasAlpha = false;
            for (size_t i = 3; i < image->pixels.size(); i += 4) {
                hasAlpha = hasAlpha || image->pixels[i] != 0;
            }
            if (read && !hasAlpha && info.hbmMask) {
                std::vector<uint8_t> mask(image->pixels.size());
                if (GetDIBits(screen, info.hbmMask, 0, size, mask.data(), &format, DIB_RGB_COLORS) == size) {
                    for (size_t i = 0; i < mask.size(); i += 4) {
                        image->pixels[i + 3] = mask[i] ? 0 : 255;
                    }
                }
            }
            ReleaseDC(nullptr, screen);
            // Premultiplied, as XAML takes it.
            for (size_t i = 0; i < image->pixels.size(); i += 4) {
                uint8_t alpha = image->pixels[i + 3];
                for (int c = 0; c < 3; c++) {
                    image->pixels[i + c] = (uint8_t)(image->pixels[i + c] * alpha / 255);
                }
            }
            if (!read) {
                image = nullptr;
            }
        }
    }
    if (info.hbmColor) {
        DeleteObject(info.hbmColor);
    }
    if (info.hbmMask) {
        DeleteObject(info.hbmMask);
    }
    DestroyIcon(file.hIcon);
    return image;
}

// Lists output (eRender) and input (eCapture) devices, reads the default device's volume and
// changes the default device. Used on the UI thread.
class AudioDevices {
public:
    AudioDevices() {
        CoCreateInstance(kClsidMMDeviceEnumerator, nullptr, CLSCTX_ALL, kIidMMDeviceEnumerator, (void**)enumerator_.Put());
    }

    ~AudioDevices() {
        for (CachedVolume& cache : volumes_) {
            ForgetVolume(cache);
        }
        if (listener_) {
            if (enumerator_) {
                enumerator_->UnregisterEndpointNotificationCallback(listener_);
            }
            listener_->Release();
        }
    }

    AudioDevices(const AudioDevices&) = delete;
    AudioDevices& operator=(const AudioDevices&) = delete;

    // Posts the message to the window when the default devices, their names, icons, volume or mute
    // change, or devices come and go. ChangeHandled lets the next one through.
    void Listen(HWND window, UINT message) {
        listener_ = new AudioChangeListener(window, message);
        if (enumerator_) {
            enumerator_->RegisterEndpointNotificationCallback(listener_);
        }
    }

    void ChangeHandled() {
        if (listener_) {
            listener_->Handled();
        }
    }

    // Enabled, connected devices in that direction, sorted by name.
    std::vector<AudioDevice> ActiveDevices(EDataFlow flow) {
        std::vector<AudioDevice> devices;
        ComPtr<IMMDeviceCollection> collection;
        if (!enumerator_ || FAILED(enumerator_->EnumAudioEndpoints(flow, DEVICE_STATE_ACTIVE, collection.Put()))) {
            return devices;
        }
        UINT count = 0;
        collection->GetCount(&count);
        for (UINT i = 0; i < count; i++) {
            ComPtr<IMMDevice> device;
            AudioDevice info;
            if (SUCCEEDED(collection->Item(i, device.Put())) && ReadDevice(device.Get(), info)) {
                devices.push_back(info);
            }
        }
        std::sort(devices.begin(), devices.end(), [](const AudioDevice& a, const AudioDevice& b) {
            int byName = CompareNames(a.name, b.name);
            return byName != 0 ? byName < 0 : CompareNames(a.fullName, b.fullName) < 0;
        });
        return devices;
    }

    // ID of the default device in that direction, or empty if there's none.
    std::wstring DefaultDeviceId(EDataFlow flow) {
        ComPtr<IMMDevice> device;
        PWSTR id = nullptr;
        if (!enumerator_ || FAILED(enumerator_->GetDefaultAudioEndpoint(flow, eConsole, device.Put())) || FAILED(device->GetId(&id))) {
            return {};
        }
        std::wstring result = id;
        CoTaskMemFree(id);
        return result;
    }

    // The default device in that direction with its volume, or nothing if there's none. When it
    // can't be read (usually the device was unplugged between calls), sets failed so the caller can
    // keep what it had; the next change starts over.
    std::optional<AudioStatus> DefaultStatus(EDataFlow flow, bool* failed = nullptr) {
        CachedVolume& cache = volumes_[flow == eCapture ? 1 : 0];
        ComPtr<IMMDevice> device;
        AudioStatus status;
        auto fail = [&]() -> std::optional<AudioStatus> {
            ForgetVolume(cache);
            if (failed) {
                *failed = true;
            }
            return std::nullopt;
        };
        if (!enumerator_ || FAILED(enumerator_->GetDefaultAudioEndpoint(flow, eConsole, device.Put()))) {
            ForgetVolume(cache);
            return std::nullopt;
        }
        // The name and icon are read every time so renames in Windows show up straight away.
        if (!ReadDevice(device.Get(), status.device)) {
            return fail();
        }
        if (!cache.control || cache.deviceId != status.device.id) {
            // A new default device: listen to its volume instead of the last one's.
            ForgetVolume(cache);
            if (FAILED(device->Activate(kIidAudioEndpointVolume, CLSCTX_ALL, nullptr, (void**)cache.control.Put()))) {
                return fail();
            }
            cache.deviceId = status.device.id;
            if (listener_) {
                cache.control->RegisterControlChangeNotify(listener_);
            }
        }
        BOOL muted = FALSE;
        if (FAILED(cache.control->GetMasterVolumeLevelScalar(&status.level)) || FAILED(cache.control->GetMute(&muted))) {
            return fail();
        }
        status.muted = muted != FALSE;
        return status;
    }

    // Makes the device the default for its direction (and for calls, if asked).
    HRESULT SetDefaultDevice(const std::wstring& id, bool includeCommunications) {
        ComPtr<IPolicyConfig> policy;
        HRESULT result = CoCreateInstance(kClsidPolicyConfig, nullptr, CLSCTX_ALL, kIidPolicyConfig, (void**)policy.Put());
        if (FAILED(result)) {
            return result;
        }
        for (ERole role : {eConsole, eMultimedia, eCommunications}) {
            if (role == eCommunications && !includeCommunications) {
                continue;
            }
            result = policy->SetDefaultEndpoint(id.c_str(), role);
            if (FAILED(result)) {
                return result;
            }
        }
        return S_OK;
    }

    void ToggleDefaultMute(EDataFlow flow) {
        if (!DefaultStatus(flow)) {
            return;
        }
        IAudioEndpointVolume* volume = volumes_[flow == eCapture ? 1 : 0].control.Get();
        BOOL muted = FALSE;
        if (SUCCEEDED(volume->GetMute(&muted))) {
            volume->SetMute(!muted, nullptr);
        }
    }

    // Changes the default device's volume by whole percentage points, unmuting when turning it up.
    void ChangeDefaultVolume(EDataFlow flow, int points) {
        if (std::optional<AudioStatus> status = DefaultStatus(flow)) {
            SetVolume(volumes_[flow == eCapture ? 1 : 0].control.Get(), (status->Percent() + points) / 100.0f, points > 0);
        }
    }

    // The apps using the default output, as the volume mixer shows them: in Windows' order, with
    // the system sounds last.
    std::vector<AppVolume> AppVolumes() {
        std::vector<AppVolume> apps;
        ForEachSession([&](DWORD processId, ISimpleAudioVolume* volume) {
            if (std::any_of(apps.begin(), apps.end(), [&](const AppVolume& app) { return app.processId == processId; })) {
                return;  // Its first session speaks for the app.
            }
            AppVolume app;
            app.processId = processId;
            BOOL muted = FALSE;
            if (FAILED(volume->GetMasterVolume(&app.level)) || FAILED(volume->GetMute(&muted))) {
                return;
            }
            app.muted = muted != FALSE;
            if (processId == 0) {
                app.name = L"System sounds";
            } else {
                std::wstring program = ProgramOf(processId);
                if (program.empty()) {
                    return;  // Gone, or not ours to read.
                }
                auto known = programs_.find(program);
                if (known == programs_.end()) {
                    known = programs_.emplace(program, std::make_pair(ProgramName(program), ProgramIcon(program))).first;
                }
                app.name = known->second.first;
                app.icon = known->second.second;
            }
            apps.push_back(app);
        });
        std::stable_partition(apps.begin(), apps.end(), [](const AppVolume& app) { return app.processId != 0; });
        return apps;
    }

    // Sets an app's volume (0 to 1) on the default output, and unmutes it if asked. Returns whether
    // it was muted and isn't now.
    bool SetAppVolume(DWORD processId, float level, bool unmute) {
        bool unmuted = false;
        ForEachSession([&](DWORD sessionProcess, ISimpleAudioVolume* volume) {
            if (sessionProcess == processId) {
                volume->SetMasterVolume(std::max(0.0f, std::min(1.0f, level)), nullptr);
                BOOL muted = FALSE;
                if (unmute && SUCCEEDED(volume->GetMute(&muted)) && muted && SUCCEEDED(volume->SetMute(FALSE, nullptr))) {
                    unmuted = true;
                }
            }
        });
        return unmuted;
    }

    // Mutes an app on the default output, or unmutes it when it's muted.
    void ToggleAppMute(DWORD processId) {
        bool anyPlaying = false;
        ForEachSession([&](DWORD sessionProcess, ISimpleAudioVolume* volume) {
            BOOL muted = FALSE;
            if (sessionProcess == processId && SUCCEEDED(volume->GetMute(&muted)) && !muted) {
                anyPlaying = true;
            }
        });
        ForEachSession([&](DWORD sessionProcess, ISimpleAudioVolume* volume) {
            if (sessionProcess == processId) {
                volume->SetMute(anyPlaying, nullptr);
            }
        });
    }

    // Sets the default device's volume (0 to 1), unmuting it like the Windows volume slider does.
    // Called for every slider movement, so it reuses the default device's volume control, which is
    // swapped for the new one's as soon as Windows says the default device changed.
    void SetDefaultVolume(EDataFlow flow, float level) {
        CachedVolume& cache = volumes_[flow == eCapture ? 1 : 0];
        if (!cache.control && !DefaultStatus(flow)) {
            return;
        }
        if (!SetVolume(cache.control.Get(), level, level > 0)) {
            ForgetVolume(cache);  // The device went away; the next change picks up the new default.
        }
    }

private:
    struct CachedVolume {
        std::wstring deviceId;
        ComPtr<IAudioEndpointVolume> control;
    };

    // Calls visit with each live sound session on the default output: its process (0 for the
    // system sounds) and its volume.
    template <typename Visit>
    void ForEachSession(Visit&& visit) {
        ComPtr<IMMDevice> device;
        ComPtr<IAudioSessionManager2> manager;
        ComPtr<IAudioSessionEnumerator> sessions;
        if (!enumerator_ || FAILED(enumerator_->GetDefaultAudioEndpoint(eRender, eConsole, device.Put())) ||
            FAILED(device->Activate(kIidAudioSessionManager2, CLSCTX_ALL, nullptr, (void**)manager.Put())) ||
            FAILED(manager->GetSessionEnumerator(sessions.Put()))) {
            return;
        }
        int count = 0;
        sessions->GetCount(&count);
        for (int i = 0; i < count; i++) {
            ComPtr<IAudioSessionControl> control;
            ComPtr<IAudioSessionControl2> control2;
            ComPtr<ISimpleAudioVolume> volume;
            AudioSessionState state = AudioSessionStateExpired;
            if (FAILED(sessions->GetSession(i, control.Put())) || FAILED(control->GetState(&state)) || state == AudioSessionStateExpired ||
                FAILED(control->QueryInterface(kIidAudioSessionControl2, (void**)control2.Put())) ||
                FAILED(control->QueryInterface(kIidSimpleAudioVolume, (void**)volume.Put()))) {
                continue;
            }
            DWORD processId = 0;
            bool system = control2->IsSystemSoundsSession() == S_OK;
            if (!system && (FAILED(control2->GetProcessId(&processId)) || processId == 0)) {
                continue;
            }
            visit(system ? 0 : processId, volume.Get());
        }
    }

    void ForgetVolume(CachedVolume& cache) {
        if (cache.control && listener_) {
            cache.control->UnregisterControlChangeNotify(listener_);
        }
        cache.control.Reset();
        cache.deviceId.clear();
    }

    static bool SetVolume(IAudioEndpointVolume* volume, float level, bool unmute) {
        if (FAILED(volume->SetMasterVolumeLevelScalar(std::max(0.0f, std::min(1.0f, level)), nullptr))) {
            return false;
        }
        BOOL muted = FALSE;
        if (unmute && SUCCEEDED(volume->GetMute(&muted)) && muted) {
            volume->SetMute(FALSE, nullptr);
        }
        return true;
    }

    ComPtr<IMMDeviceEnumerator> enumerator_;
    AudioChangeListener* listener_ = nullptr;
    // The default device's volume control, per direction, kept between refreshes and only
    // reactivated when the default device changes.
    CachedVolume volumes_[2];
    // The programs' names and icons, read once each.
    std::map<std::wstring, std::pair<std::wstring, std::shared_ptr<const IconImage>>> programs_;
};

// ---------------------------------------------------------------------------
// Icons: glyphs from the Windows icon font, in the taskbar's color, like its own icons.

const wchar_t* const kGlyphMute = L"\uE74F";
const wchar_t* const kGlyphMicOff = L"\uEC54";
const wchar_t* const kGlyphSpeakers = L"\uE7F5";
const wchar_t* const kGlyphHeadphone = L"\uE7F6";
const wchar_t* const kGlyphHeadset = L"\uE95B";
const wchar_t* const kGlyphTvMonitor = L"\uE7F4";
const wchar_t* const kGlyphMicrophone = L"\uE720";
const wchar_t* const kGlyphVideo = L"\uE714";

// The widget's icons in kIcons, whose glyphs can be changed.
constexpr size_t kSpeakersIcon = 0;
constexpr size_t kHeadphonesIcon = 1;
constexpr size_t kHeadsetIcon = 2;
constexpr size_t kDisplayIcon = 3;
constexpr size_t kMicrophoneIcon = 4;
constexpr size_t kMutedOutputIcon = 5;
constexpr size_t kMutedInputIcon = 6;
constexpr size_t kWebcamIcon = 7;

// The sizes the sections' icons can have, in pixels, and what the menu's Icon size calls them.
constexpr int kIconSizes[] = {16, 18, 22, 26};
constexpr const wchar_t* kIconSizeNames[] = {L"Small", L"Default", L"Large", L"Extra large"};
constexpr int kDefaultIconSize = 18;

// The glyph for a muted (or missing) output or input: a struck-through speaker or microphone.
std::wstring MutedGlyph(EDataFlow flow) {
    return WidgetIcons::Glyph(flow == eCapture ? kMutedInputIcon : kMutedOutputIcon);
}

// The glyph chosen for the output or input, else its kind's, or the muted one when there's no
// device. Inputs of other kinds (line in, S/PDIF, Remote Audio) are microphones, and outputs of
// other kinds speakers.
std::wstring GlyphFor(EDataFlow flow, const std::optional<AudioStatus>& status) {
    if (!status) {
        return MutedGlyph(flow);
    }
    if (WidgetIcons::IsGlyph(status->glyph)) {
        return std::wstring(1, status->glyph);
    }
    switch (status->device.kind) {
        case DeviceKind::Headphones:
            return WidgetIcons::Glyph(kHeadphonesIcon);
        case DeviceKind::Headset:
            return WidgetIcons::Glyph(kHeadsetIcon);
        case DeviceKind::Display:
            return WidgetIcons::Glyph(kDisplayIcon);
        case DeviceKind::Microphone:
            return WidgetIcons::Glyph(kMicrophoneIcon);
        default:
            return WidgetIcons::Glyph(flow == eCapture ? kMicrophoneIcon : kSpeakersIcon);
    }
}

// The glyph the output or input is shown with, and whether to strike it through: the muted glyph
// while it's muted, but a device given an icon of its own keeps it, struck through, so two muted
// microphones still look different.
std::wstring ShownGlyph(EDataFlow flow, const std::optional<AudioStatus>& status, bool& slashed) {
    bool muted = status && status->muted;
    slashed = muted && WidgetIcons::IsGlyph(status->glyph);
    return muted && !slashed ? MutedGlyph(flow) : GlyphFor(flow, status);
}

// Draws an icon-font glyph at one font size, centered in the box by its ink, the way the taskbar
// draws its own glyphs: unlike DrawGlyph, it doesn't stretch each glyph to fill the box, so they all
// keep the same size and weight. Returns where the ink went.
gp::RectF DrawGlyphAtSize(gp::Graphics& graphics, const wchar_t* glyph, float emSize, const gp::RectF& box, const gp::Color& color) {
    const wchar_t* fontName = IconFontName();
    if (!fontName) {
        DrawGlyph(graphics, glyph, box, color);  // Draws a placeholder.
        return box;
    }
    gp::FontFamily family(fontName);
    gp::GraphicsPath path;
    path.AddString(glyph, -1, &family, gp::FontStyleRegular, emSize, gp::PointF(0, 0), gp::StringFormat::GenericTypographic());
    gp::RectF ink;
    path.GetBounds(&ink);
    if (ink.Width <= 0 || ink.Height <= 0) {
        return box;
    }
    gp::RectF placed(box.X + (box.Width - ink.Width) / 2, box.Y + (box.Height - ink.Height) / 2, ink.Width, ink.Height);
    gp::Matrix transform;
    transform.Translate(placed.X - ink.X, placed.Y - ink.Y);
    path.Transform(&transform);
    gp::SolidBrush brush(color);
    graphics.FillPath(&brush, &path);
    return placed;
}

// Draws the icon of the output or input device: a glyph at three quarters of the box's height, about
// the size of the taskbar's own icons, struck through when the device is muted.
void DrawDeviceIcon(gp::Graphics& graphics, EDataFlow flow, const std::optional<AudioStatus>& status, const gp::RectF& bounds,
                    const gp::Color& color) {
    bool slashed = false;
    DrawGlyphAtSize(graphics, ShownGlyph(flow, status, slashed).c_str(), bounds.Height * 0.75f, bounds, color);
    if (slashed) {
        gp::Pen pen(color, std::max(1.5f, bounds.Height / 16));
        pen.SetStartCap(gp::LineCapRound);
        pen.SetEndCap(gp::LineCapRound);
        // Corner to corner of the square in the middle of the box, a sixth of it in from each.
        float side = std::min(bounds.Width, bounds.Height);
        float x = bounds.X + (bounds.Width - side) / 2;
        float y = bounds.Y + (bounds.Height - side) / 2;
        graphics.DrawLine(&pen, x + side / 6, y + side / 6, x + side * 5 / 6, y + side * 5 / 6);
    }
}

// ---------------------------------------------------------------------------
// Webcams: found with SetupAPI, and turned on or off the way Device Manager's Enable/Disable device
// does, with Windows' PnP Utility (pnputil.exe), which needs administrator rights.

struct Webcam {
    std::wstring instanceId;  // "USB\VID_046D&PID_085E&MI_00\7&1A2B3C&0&0000"
    std::wstring name;
    bool enabled = true;  // False when disabled (as with Disable device in Device Manager).
};

bool DevNodeEnabled(DEVINST devInst) {
    ULONG status = 0;
    ULONG problem = 0;
    if (CM_Get_DevNode_Status(&status, &problem, devInst, 0) != CR_SUCCESS) {
        return true;
    }
    return !((status & DN_HAS_PROBLEM) && problem == CM_PROB_DISABLED);
}

// Whether the device can capture video. Webcams can; scanners, which share the "Imaging devices"
// setup class with older webcams, can't. Turned-off webcams count too.
bool CapturesVideo(const std::wstring& instanceId) {
    // KSCATEGORY_VIDEO_CAMERA, and KSCATEGORY_CAPTURE for drivers from before Windows 10 had it.
    const GUID categories[] = {{0xE5323777, 0xF976, 0x4F5B, {0x9B, 0x55, 0xB9, 0x46, 0x99, 0xC4, 0x6E, 0x44}},
                               {0x65E8773D, 0x8F56, 0x11D0, {0xA3, 0xB9, 0x00, 0xA0, 0xC9, 0x22, 0x31, 0x96}}};
    for (const GUID& category : categories) {
        ULONG size = 0;
        if (CM_Get_Device_Interface_List_SizeW(&size, (LPGUID)&category, (DEVINSTID_W)instanceId.c_str(),
                                               CM_GET_DEVICE_INTERFACE_LIST_ALL_DEVICES) == CR_SUCCESS &&
            size > 1) {
            return true;
        }
    }
    return false;
}

// Connected webcams, including turned-off ones, sorted by name.
std::vector<Webcam> GetWebcams() {
    // Device setup classes webcams install under: "Cameras", and "Imaging devices" for older drivers.
    const GUID cameraClass = {0xCA3E7AB9, 0xB4C3, 0x4AE6, {0x82, 0x51, 0x57, 0x9E, 0xF9, 0x33, 0x89, 0x0F}};
    const GUID imagingClass = {0x6BDD1FC6, 0x810F, 0x11D0, {0xBE, 0xC7, 0x08, 0x00, 0x2B, 0xE2, 0x09, 0x2F}};
    std::vector<Webcam> webcams;
    for (const GUID& classGuid : {cameraClass, imagingClass}) {
        HDEVINFO set = SetupDiGetClassDevsW(&classGuid, nullptr, nullptr, DIGCF_PRESENT);
        if (set == INVALID_HANDLE_VALUE) {
            continue;
        }
        SP_DEVINFO_DATA device{sizeof(device)};
        for (DWORD index = 0; SetupDiEnumDeviceInfo(set, index, &device); index++) {
            WCHAR id[512] = {};
            if (!SetupDiGetDeviceInstanceIdW(set, &device, id, ARRAYSIZE(id), nullptr) ||
                std::any_of(webcams.begin(), webcams.end(), [&](const Webcam& w) { return w.instanceId == id; }) ||
                (!IsEqualGUID(classGuid, cameraClass) && !CapturesVideo(id))) {
                continue;
            }
            Webcam webcam;
            webcam.instanceId = id;
            for (DWORD property : {(DWORD)SPDRP_FRIENDLYNAME, (DWORD)SPDRP_DEVICEDESC}) {
                WCHAR name[512] = {};
                if (webcam.name.empty() &&
                    SetupDiGetDeviceRegistryPropertyW(set, &device, property, nullptr, (BYTE*)name, sizeof(name) - sizeof(WCHAR), nullptr)) {
                    webcam.name = Trim(name);
                }
            }
            if (webcam.name.empty()) {
                webcam.name = webcam.instanceId;
            }
            webcam.enabled = DevNodeEnabled(device.DevInst);
            webcams.push_back(webcam);
        }
        SetupDiDestroyDeviceInfoList(set);
    }
    std::sort(webcams.begin(), webcams.end(), [](const Webcam& a, const Webcam& b) { return CompareNames(a.name, b.name) < 0; });
    return webcams;
}

// Whether the webcam is turned on, or nothing when it isn't connected. Cheap enough to check on
// every device change.
std::optional<bool> WebcamEnabled(const std::wstring& instanceId) {
    DEVINST devInst = 0;
    if (instanceId.empty() || CM_Locate_DevNodeW(&devInst, (DEVINSTID_W)instanceId.c_str(), CM_LOCATE_DEVNODE_NORMAL) != CR_SUCCESS) {
        return std::nullopt;
    }
    return DevNodeEnabled(devInst);
}

enum class WebcamChange { Done, RestartNeeded, Cancelled, Failed };

const DWORD kErrorSuccessRebootRequired = 3010;

// Waits for a process and returns its exit code; or, if stop is set first, leaves it running and
// returns a failure.
DWORD WaitForExitCode(HANDLE process, HANDLE stop) {
    HANDLE handles[] = {process, stop};
    DWORD exitCode = 1;
    if (WaitForMultipleObjects(2, handles, FALSE, INFINITE) == WAIT_OBJECT_0) {
        GetExitCodeProcess(process, &exitCode);
    }
    CloseHandle(process);
    return exitCode;
}

// Turns the webcam on or off. Runs on a worker thread (with COM): it may wait for a UAC prompt,
// which comes up over the owner window.
WebcamChange SetWebcamEnabled(const std::wstring& instanceId, bool enable, HWND owner, HANDLE stop) {
    // Only ever hand pnputil the ID of a webcam that's actually connected, never anything else read
    // from the mod's storage, since it runs with administrator rights.
    std::vector<Webcam> webcams = GetWebcams();
    if (instanceId.empty() || instanceId.find(L'"') != std::wstring::npos ||
        std::none_of(webcams.begin(), webcams.end(), [&](const Webcam& w) { return w.instanceId == instanceId; })) {
        return WebcamChange::Failed;
    }

    std::wstring arguments = (enable ? L"/enable-device \"" : L"/disable-device \"") + instanceId + L"\"";
    DWORD exitCode = 1;
    if (IsProcessElevated()) {
        // Running as administrator already (as the app can be), so no prompt is needed.
        HANDLE process = nullptr;
        if (!Launch(SystemFolder() + L"\\pnputil.exe", arguments, true, &process)) {
            return WebcamChange::Failed;
        }
        exitCode = WaitForExitCode(process, stop);
    } else {
        std::wstring pnputil = SystemFolder() + L"\\pnputil.exe";
        SHELLEXECUTEINFOW execute{sizeof(execute)};
        execute.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC;
        execute.hwnd = owner;
        execute.lpVerb = L"runas";
        execute.lpFile = pnputil.c_str();
        execute.lpParameters = arguments.c_str();
        execute.nShow = SW_HIDE;
        if (!ShellExecuteExW(&execute) || !execute.hProcess) {
            return GetLastError() == ERROR_CANCELLED ? WebcamChange::Cancelled : WebcamChange::Failed;  // "No" on the UAC prompt.
        }
        exitCode = WaitForExitCode(execute.hProcess, stop);
    }
    // Trust the device's actual state over pnputil's exit code.
    if (exitCode == kErrorSuccessRebootRequired) {
        return WebcamChange::RestartNeeded;
    }
    return WebcamEnabled(instanceId) == enable ? WebcamChange::Done : WebcamChange::Failed;
}

// ---------------------------------------------------------------------------
// Settings, kept in the mod's storage. The first time the mod runs for a user, it takes on
// AudioFlipper.exe's settings from %APPDATA%\AudioFlipper\settings.txt, which it only reads.

struct Settings {
    bool switchCommunications = true;       // Also make the new output the default communications device.
    bool switchInputCommunications = true;  // Also make the new input the default communications device.
    bool showPopup = true;                  // Show a popup when the output (or input) changes, while the widget isn't showing its name.
    bool volumeDing = true;                 // Play the Windows "Default Beep" after changing the output volume.
    bool iconsOnly = false;                 // The sections show their icons, without names and volumes.
    bool hoverFlyout = true;                // Hovering the output or input opens its volume flyout.
    bool scrollVolume = true;               // Scrolling over the output or input changes its volume.
    int iconSize = kDefaultIconSize;        // The sections' icons, in pixels (one of kIconSizes).
    bool showOutput = true;
    bool showInput = false;
    bool showWebcam = false;
    std::wstring webcamId;
    std::wstring webcamName;
    std::vector<std::wstring> excluded;
    // Names given to webcams (Windows has no way to rename one), by device instance ID, in the
    // order they were given.
    std::vector<std::pair<std::wstring, std::wstring>> webcamNicknames;
    // Glyphs chosen for single outputs and inputs in the icon picker, by endpoint ID, in the order
    // they were chosen. The others have their kind's.
    std::vector<std::pair<std::wstring, wchar_t>> deviceGlyphs;

    bool SwitchesCommunications(EDataFlow flow) const { return flow == eCapture ? switchInputCommunications : switchCommunications; }

    // The glyph chosen for the device, or 0 for its kind's.
    wchar_t DeviceGlyph(const std::wstring& id) const {
        for (const auto& [deviceId, glyph] : deviceGlyphs) {
            if (EqualsIgnoreCase(deviceId, id)) {
                return glyph;
            }
        }
        return 0;
    }

    // Gives the device a glyph of its own, or its kind's back (0).
    void SetDeviceGlyph(const std::wstring& id, int glyph) {
        auto found = std::find_if(deviceGlyphs.begin(), deviceGlyphs.end(), [&](const auto& entry) { return EqualsIgnoreCase(entry.first, id); });
        if (!WidgetIcons::IsGlyph(glyph)) {
            if (found != deviceGlyphs.end()) {
                deviceGlyphs.erase(found);
            }
        } else if (found != deviceGlyphs.end()) {
            found->second = (wchar_t)glyph;
        } else {
            deviceGlyphs.emplace_back(id, (wchar_t)glyph);
        }
    }

    bool IsExcluded(const std::wstring& id) const {
        return std::any_of(excluded.begin(), excluded.end(), [&](const std::wstring& e) { return EqualsIgnoreCase(e, id); });
    }

    void SetExcluded(const std::wstring& id, bool exclude) {
        excluded.erase(std::remove_if(excluded.begin(), excluded.end(), [&](const std::wstring& e) { return EqualsIgnoreCase(e, id); }),
                       excluded.end());
        if (exclude) {
            excluded.push_back(id);
        }
    }

    // The name given to a webcam, or nothing to use the device's own name.
    std::optional<std::wstring> WebcamNickname(const std::wstring& instanceId) const {
        for (const auto& [id, nickname] : webcamNicknames) {
            if (EqualsIgnoreCase(id, instanceId)) {
                return nickname;
            }
        }
        return std::nullopt;
    }

    // Names a webcam; an empty name goes back to the device's own name.
    void SetWebcamNickname(const std::wstring& instanceId, std::wstring nickname) {
        // Each name is a stored value of its own, so keep it to a single line.
        for (wchar_t& c : nickname) {
            if (c == L'\r' || c == L'\n' || c == L'\t') {
                c = L' ';
            }
        }
        nickname = Trim(nickname);
        auto found = std::find_if(webcamNicknames.begin(), webcamNicknames.end(),
                                  [&](const auto& entry) { return EqualsIgnoreCase(entry.first, instanceId); });
        if (nickname.empty()) {
            if (found != webcamNicknames.end()) {
                webcamNicknames.erase(found);
            }
        } else if (found != webcamNicknames.end()) {
            found->second = nickname;
        } else {
            webcamNicknames.emplace_back(instanceId, nickname);
        }
    }

    void Load() {
        if (!Storage::GetInt(L"Imported", 0)) {
            Import();
            Save();
            Storage::SetInt(L"Imported", 1);
            return;
        }
        switchCommunications = Storage::GetInt(L"SwitchCommunications", switchCommunications) != 0;
        switchInputCommunications = Storage::GetInt(L"SwitchInputCommunications", switchInputCommunications) != 0;
        showPopup = Storage::GetInt(L"ShowPopup", showPopup) != 0;
        volumeDing = Storage::GetInt(L"VolumeDing", volumeDing) != 0;
        iconsOnly = Storage::GetInt(L"IconsOnly", iconsOnly) != 0;
        hoverFlyout = Storage::GetInt(L"HoverFlyout", hoverFlyout) != 0;
        scrollVolume = Storage::GetInt(L"ScrollVolume", scrollVolume) != 0;
        iconSize = Storage::GetInt(L"IconSize", iconSize);
        if (std::find(std::begin(kIconSizes), std::end(kIconSizes), iconSize) == std::end(kIconSizes)) {
            iconSize = kDefaultIconSize;
        }
        showOutput = Storage::GetInt(L"ShowOutput", showOutput) != 0;
        showInput = Storage::GetInt(L"ShowInput", showInput) != 0;
        showWebcam = Storage::GetInt(L"ShowWebcam", showWebcam) != 0;
        webcamId = Storage::GetString(L"WebcamId");
        webcamName = Storage::GetString(L"WebcamName");
        int excludedCount = Storage::GetInt(L"ExcludedCount", -1);
        if (excludedCount < 0) {
            // Saved before 1.5.0, each list in one value. Once they're saved in the new form, the
            // old values go; if saving fails, the count goes, so they're read again next time.
            LoadOldLists();
            if (Save()) {
                Storage::Delete(L"Excluded");
                Storage::Delete(L"WebcamNicknames");
            } else {
                Storage::Delete(L"ExcludedCount");
            }
            return;
        }
        for (int i = 0; i < excludedCount; i++) {
            std::wstring id = Storage::GetString(EntryName(L"Excluded", i).c_str());
            if (!id.empty()) {
                SetExcluded(id, true);
            }
        }
        int nicknameCount = Storage::GetInt(L"WebcamNicknameCount", 0);
        for (int i = 0; i < nicknameCount; i++) {
            std::wstring id = Storage::GetString(EntryName(L"WebcamNickname", i, L"Id").c_str());
            if (!id.empty()) {
                SetWebcamNickname(id, Storage::GetString(EntryName(L"WebcamNickname", i, L"Name").c_str()));
            }
        }
        int deviceIconCount = Storage::GetInt(L"DeviceIconCount", 0);
        for (int i = 0; i < deviceIconCount; i++) {
            std::wstring id = Storage::GetString(EntryName(L"DeviceIcon", i, L"Id").c_str());
            if (!id.empty()) {
                SetDeviceGlyph(id, Storage::GetInt(EntryName(L"DeviceIcon", i, L"Glyph").c_str(), 0));
            }
        }
    }

    bool Save() const {
        bool saved = Storage::SetInt(L"SwitchCommunications", switchCommunications);
        saved = Storage::SetInt(L"SwitchInputCommunications", switchInputCommunications) && saved;
        saved = Storage::SetInt(L"ShowPopup", showPopup) && saved;
        saved = Storage::SetInt(L"VolumeDing", volumeDing) && saved;
        saved = Storage::SetInt(L"IconsOnly", iconsOnly) && saved;
        saved = Storage::SetInt(L"HoverFlyout", hoverFlyout) && saved;
        saved = Storage::SetInt(L"ScrollVolume", scrollVolume) && saved;
        saved = Storage::SetInt(L"IconSize", iconSize) && saved;
        saved = Storage::SetInt(L"ShowOutput", showOutput) && saved;
        saved = Storage::SetInt(L"ShowInput", showInput) && saved;
        saved = Storage::SetInt(L"ShowWebcam", showWebcam) && saved;
        saved = Storage::SetString(L"WebcamId", webcamId) && saved;
        saved = Storage::SetString(L"WebcamName", webcamName) && saved;
        for (int i = 0; i < (int)excluded.size(); i++) {
            saved = Storage::SetString(EntryName(L"Excluded", i).c_str(), excluded[i]) && saved;
        }
        saved = SaveCount(L"Excluded", (int)excluded.size(), {L""}) && saved;
        for (int i = 0; i < (int)webcamNicknames.size(); i++) {
            saved = Storage::SetString(EntryName(L"WebcamNickname", i, L"Id").c_str(), webcamNicknames[i].first) && saved;
            saved = Storage::SetString(EntryName(L"WebcamNickname", i, L"Name").c_str(), webcamNicknames[i].second) && saved;
        }
        saved = SaveCount(L"WebcamNickname", (int)webcamNicknames.size(), {L"Id", L"Name"}) && saved;
        for (int i = 0; i < (int)deviceGlyphs.size(); i++) {
            saved = Storage::SetString(EntryName(L"DeviceIcon", i, L"Id").c_str(), deviceGlyphs[i].first) && saved;
            saved = Storage::SetInt(EntryName(L"DeviceIcon", i, L"Glyph").c_str(), deviceGlyphs[i].second) && saved;
        }
        return SaveCount(L"DeviceIcon", (int)deviceGlyphs.size(), {L"Id", L"Glyph"}) && saved;
    }

private:
    // The lists are kept one value per entry, numbered from 0, with a count: a stored value can't
    // hold line breaks in portable Windhawk, which keeps the mod's storage in an INI file.
    static std::wstring EntryName(const wchar_t* list, int index, const wchar_t* field = L"") {
        return list + std::to_wstring(index) + field;
    }

    // Saves a list's count, then deletes the entries a longer list left past it.
    static bool SaveCount(const wchar_t* list, int count, std::initializer_list<const wchar_t*> fields) {
        std::wstring countName = std::wstring(list) + L"Count";
        int previous = Storage::GetInt(countName.c_str(), 0);
        bool saved = Storage::SetInt(countName.c_str(), count);
        for (int i = count; i < previous; i++) {
            for (const wchar_t* field : fields) {
                Storage::Delete(EntryName(list, i, field).c_str());
            }
        }
        return saved;
    }

    // Before 1.5.0 each list was one value, its entries on separate lines. Portable Windhawk 1.7
    // saved those line breaks as spaces (1.6 and earlier kept only the first line), so a space
    // separates entries too: neither endpoint IDs nor device instance IDs contain one, and a
    // webcam's ID starts after the last space or line break before the tab that ends it
    // ("<instance ID><tab><name>" for each webcam).
    void LoadOldLists() {
        std::wstring excludedIds = Storage::GetString(L"Excluded");
        std::replace(excludedIds.begin(), excludedIds.end(), L' ', L'\n');
        for (const std::wstring& id : Split(excludedIds, L'\n')) {
            SetExcluded(id, true);
        }
        std::wstring nicknames = Storage::GetString(L"WebcamNicknames");
        std::wstring id;
        size_t start = 0;
        while (true) {
            size_t tab = nicknames.find(L'\t', start);
            std::wstring part = nicknames.substr(start, tab == std::wstring::npos ? std::wstring::npos : tab - start);
            if (tab == std::wstring::npos) {
                if (!id.empty()) {
                    SetWebcamNickname(id, part);
                }
                return;
            }
            // The part before a tab is the previous webcam's name (if any) and this webcam's ID.
            size_t cut = part.find_last_of(L" \n");
            if (!id.empty() && cut != std::wstring::npos) {
                SetWebcamNickname(id, part.substr(0, cut));
            }
            id = cut == std::wstring::npos ? part : part.substr(cut + 1);
            start = tab + 1;
        }
    }

    // AudioFlipper.exe's settings.txt has "key=value" lines.
    void Import() {
        std::wstring path = KnownFolder(FOLDERID_RoamingAppData) + L"\\AudioFlipper\\settings.txt";
        for (const auto& [key, value] : ReadSettingsFile(path)) {
            if (key == L"SwitchCommunications") {
                switchCommunications = ParseBool(value, switchCommunications);
            } else if (key == L"ShowPopup") {
                showPopup = ParseBool(value, showPopup);
            } else if (key == L"ShowOutput" || key == L"ShowOnTaskbar") {  // Before 1.1 there was one switch for the whole widget.
                showOutput = ParseBool(value, showOutput);
            } else if (key == L"VolumeDing") {
                volumeDing = ParseBool(value, volumeDing);
            } else if (key == L"ShowInput") {
                showInput = ParseBool(value, showInput);
            } else if (key == L"SwitchInputCommunications") {
                switchInputCommunications = ParseBool(value, switchInputCommunications);
            } else if (key == L"ShowWebcam") {
                showWebcam = ParseBool(value, showWebcam);
            } else if (key == L"WebcamId") {
                webcamId = value;
            } else if (key == L"WebcamName") {
                webcamName = value;
            } else if (key == L"WebcamNickname") {
                AddNicknameLine(value);
            } else if (key == L"Exclude") {
                SetExcluded(value, true);
            }
        }
    }

    // "<instance ID><tab><name>"; device instance IDs never contain tabs.
    void AddNicknameLine(const std::wstring& line) {
        size_t tab = line.find(L'\t');
        if (tab != std::wstring::npos && tab > 0 && tab < line.size() - 1) {
            SetWebcamNickname(line.substr(0, tab), line.substr(tab + 1));
        }
    }
};

}  // namespace

////////////////////////////////////////////////////////////////////////////////
// AudioFlipper: the widget, its volume flyout and the app.

namespace {

// ---------------------------------------------------------------------------
// The widget, with up to three sections:
// - Output: the active output's icon, name and volume. Click to switch output, scroll to change
//   volume, middle-click to mute, hover for a volume slider.
// - Input: the same for the active microphone.
// - Webcam: a camera icon (struck through while off) with the chosen webcam's name over "On" or
//   "Off"; click to switch it.
// Right-click anywhere for the menu.

struct WebcamStatus {
    std::wstring name;  // The webcam's name, or the name it was given in AudioFlipper.
    bool enabled = true;
    bool busy = false;  // Being turned on or off (waiting on the UAC prompt or Windows).

    bool operator==(const WebcamStatus& other) const = default;
};

// What the widget shows; the app sends it.
struct WidgetContent {
    bool showOutput = false;
    bool showInput = false;
    bool iconsOnly = false;    // The sections' icons, without their names and volumes.
    bool hoverFlyout = true;   // Hovering the output or input opens its volume flyout.
    int iconSize = kDefaultIconSize;  // The sections' icons, in pixels.
    std::optional<AudioStatus> output;
    std::optional<AudioStatus> input;
    std::optional<WebcamStatus> webcam;  // Nothing hides the webcam section.
    std::vector<AppVolume> apps;         // While the output's flyout is open, for its volume mixer.
};

// The widget's parts: the sections, then the volume flyout's mute buttons and settings links.
constexpr int kOutputPart = 0;
constexpr int kInputPart = 1;
constexpr int kWebcamPart = 2;
constexpr int kOutputMutePart = 3;
constexpr int kInputMutePart = 4;
constexpr int kSoundSettingsPart = 5;  // "More volume settings" (or sound settings, for the input).
constexpr int kMixerSettingsPart = 6;  // The volume mixer's gear.
// From the volume flyout to the app. wParam: the section's part (output or input).
constexpr UINT kVolumeMessage = WM_APP + 0x310;      // lParam: the slider's level, 0 to 1000.
constexpr UINT kVolumeDoneMessage = WM_APP + 0x311;  // The slider was let go.
// From the volume mixer to the app.
constexpr UINT kMixerMessage = WM_APP + 0x312;      // wParam: 1 when it opened, 0 when it closed.
constexpr UINT kAppVolumeMessage = WM_APP + 0x313;  // wParam: the app's process. lParam: its level, 0 to 1000.
constexpr UINT kAppMuteMessage = WM_APP + 0x314;    // wParam: the app's process.
// From the volume flyout: scrolling over its device, which turns the volume even while scrolling over
// the sections doesn't. wParam: the section's part. lParam: notches (up is positive).
constexpr UINT kFlyoutWheelMessage = WM_APP + 0x315;
// From the volume mixer: scrolling over an app's volume. wParam: the app's process. lParam: its new
// level, 0 to 1000, with kUnmuteFlag when it was turned up.
constexpr UINT kAppWheelMessage = WM_APP + 0x316;
constexpr LPARAM kUnmuteFlag = 0x10000;
// A notch of scrolling turns a volume this much, as in the Windows volume flyout.
constexpr int kVolumeStepPercent = 2;

const wchar_t* const kGlyphSettings = L"\uE713";
const wchar_t* const kGlyphApp = L"\uECAA";  // For an app without an icon.

std::optional<EDataFlow> FlowOfPart(int part) {
    if (part == kOutputPart || part == kOutputMutePart) {
        return eRender;
    }
    if (part == kInputPart || part == kInputMutePart) {
        return eCapture;
    }
    return std::nullopt;
}

using winrt::Windows::UI::Color;

wuxm::SolidColorBrush Brush(Color color) {
    return wuxm::SolidColorBrush(color);
}

// Windows' accent color for the taskbar's light or dark theme, read once on the taskbar's thread
// and kept, rather than each time the widget is drawn. Read again once Windows' settings change
// (ForgetAccentColors).
struct AccentColors {
    Color light{255, 0, 95, 184};
    Color dark{255, 96, 205, 255};
    bool read = false;
};

AccentColors g_accentColors;

Color AccentColor(bool light) {
    if (!g_accentColors.read) {
        g_accentColors = {};
        g_accentColors.read = true;
        try {
            using winrt::Windows::UI::ViewManagement::UIColorType;
            winrt::Windows::UI::ViewManagement::UISettings settings;
            g_accentColors.light = settings.GetColorValue(UIColorType::AccentDark1);
            g_accentColors.dark = settings.GetColorValue(UIColorType::AccentLight2);
        } catch (...) {
        }
    }
    return light ? g_accentColors.light : g_accentColors.dark;
}

void ForgetAccentColors() {
    g_accentColors.read = false;
}

// The colors for the taskbar's light or dark theme, with Windows' accent color.
struct ThemeColors {
    Color foreground, accent, track, muted;
};

ThemeColors ThemeColorsFor(bool light) {
    ThemeColors colors;
    colors.foreground = light ? Color{255, 28, 28, 28} : Color{255, 255, 255, 255};
    colors.accent = AccentColor(light);
    colors.track = light ? Color{60, 28, 28, 28} : Color{80, 255, 255, 255};
    colors.muted = light ? Color{255, 96, 96, 96} : Color{255, 197, 197, 197};
    return colors;
}

wuxc::TextBlock MakeText(double size, bool semibold) {
    wuxc::TextBlock text;
    text.FontSize(size);
    if (semibold) {
        text.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
    }
    text.TextTrimming(wux::TextTrimming::CharacterEllipsis);
    return text;
}

// Content for a widget part: the icon, then the rest of the part's width for the text, so it fills
// the part (and is cut short with "…" when the part is as wide as it gets).
wuxc::Grid MakeIconAndText(wux::UIElement const& icon, wux::FrameworkElement const& text) {
    wuxc::Grid grid;
    wuxc::ColumnDefinition iconColumn;
    iconColumn.Width(wux::GridLengthHelper::Auto());
    grid.ColumnDefinitions().Append(iconColumn);
    grid.ColumnDefinitions().Append(wuxc::ColumnDefinition());
    grid.Children().Append(icon);
    wuxc::Grid::SetColumn(text, 1);
    grid.Children().Append(text);
    return grid;
}


std::wstring DeviceName(EDataFlow flow, const std::optional<AudioStatus>& status) {
    if (status) {
        return status->device.name;
    }
    return flow == eCapture ? L"No input device" : L"No output device";
}

// On the taskbar's thread.
class AfView : public TaskbarXaml::View {
public:
    wux::FrameworkElement Build() override {
        row_ = wuxc::StackPanel();
        row_.Orientation(wuxc::Orientation::Horizontal);
        themeRevoker_ = row_.ActualThemeChanged(winrt::auto_revoke, [this](auto const&, auto const&) { Show(content_); });
        row_.Children().Append(BuildAudio(output_, kOutputPart));
        row_.Children().Append(BuildAudio(input_, kInputPart));
        row_.Children().Append(BuildWebcam());
        Show(content_);
        fit_ = wuxc::Viewbox();
        fit_.StretchDirection(wuxc::StretchDirection::DownOnly);
        fit_.Child(row_);
        loadedRevoker_ = fit_.Loaded(winrt::auto_revoke, [this](auto const&, auto const&) { FollowFrame(); });
        unloadedRevoker_ = fit_.Unloaded(winrt::auto_revoke, [this](auto const&, auto const&) {
            // Only once it's out of the taskbar: moving it beside another widget (Move left or
            // right) can raise Loaded before Unloaded.
            if (fit_ && !wuxm::VisualTreeHelper::GetParent(fit_)) {
                frameSizeRevoker_.revoke();
            }
        });
        return fit_;
    }

    void Forget() override {
        CloseFlyout();
        closer_.Forget();
        StopHoverTimer();
        hoverTimer_ = nullptr;
        themeRevoker_.revoke();
        loadedRevoker_.revoke();
        unloadedRevoker_.revoke();
        frameSizeRevoker_.revoke();
        fit_ = nullptr;
        for (AudioSection* section : {&output_, &input_}) {
            section->part.Forget();
            section->iconBox = nullptr;
            section->slash = nullptr;
            section->icon = nullptr;
            section->lines = nullptr;
            section->name = nullptr;
            section->level = nullptr;
            section->bar = nullptr;
            section->fill = nullptr;
            section->track = nullptr;
        }
        webcam_.part.Forget();
        webcam_.icon = nullptr;
        webcam_.glyph = nullptr;
        webcam_.slash = nullptr;
        webcam_.lines = nullptr;
        webcam_.name = nullptr;
        webcam_.state = nullptr;
        row_ = nullptr;
    }

    void Show(const WidgetContent& content) {
        content_ = content;
        if (!row_) {
            return;
        }
        ThemeColors colors = ThemeColorsFor(row_.ActualTheme() == wux::ElementTheme::Light);
        ShowAudio(output_, eRender, content_.showOutput, content_.output, colors);
        ShowAudio(input_, eCapture, content_.showInput, content_.input, colors);
        ShowWebcam(colors);
        if (flyout_) {
            // It goes with its section, or once it's turned off.
            bool shown = content_.hoverFlyout && (flyoutPart_ == kOutputPart ? content_.showOutput : content_.showInput);
            if (shown) {
                ShowFlyoutStatus();
            } else {
                CloseFlyout();
            }
        }
    }

private:
    // ---- The widget's height. Another mod (Taskbar height and icon size) can make the taskbar shorter
    // than the height it measures the widget with, so the widget follows the height of the taskbar
    // part it's in (the notification area's frame, or the taskbar's own at the left end): a taller
    // widget would make the notification area's row taller than the taskbar, and move its icons
    // down. The sections fill that height, as the taskbar's buttons do; on a short taskbar they give
    // up the room above and below them first, and under kContentHeight the widget is scaled down.

    static constexpr double kContentHeight = 32;  // The two lines of text, or the largest icon's box.
    static constexpr double kRoom = 4;            // Above and below the sections, on a taskbar of 40 or more.

    void FollowFrame() {
        frameSizeRevoker_.revoke();
        wux::FrameworkElement frame{nullptr};
        wux::FrameworkElement sized{nullptr};  // The nearest with a taskbar's height set, as the frames have.
        for (auto parent = wuxm::VisualTreeHelper::GetParent(fit_); parent && !frame; parent = wuxm::VisualTreeHelper::GetParent(parent)) {
            auto element = parent.try_as<wux::FrameworkElement>();
            winrt::hstring name = winrt::get_class_name(parent);
            if (name == L"SystemTray.SystemTrayFrame" || name == L"Taskbar.TaskbarFrame") {
                frame = element;
            } else if (!sized && element && element.Height() >= 16 && element.Height() <= 160) {
                sized = element;
            }
        }
        bool fixed = true;  // The widget takes the frame's height, rather than just filling its row.
        if (!frame) {
            frame = sized;
        }
        if (!frame) {
            // Elsewhere, the slot's row: as tall as the widget makes it, so it fills that at least.
            fixed = false;
            frame = fit_ ? wuxm::VisualTreeHelper::GetParent(fit_).try_as<wux::FrameworkElement>() : nullptr;
            frame = frame ? wuxm::VisualTreeHelper::GetParent(frame).try_as<wux::FrameworkElement>() : nullptr;
            Wh_Log(L"The taskbar's frame wasn't found; the widget fills its row");
        }
        if (!frame) {
            return;
        }
        frameSizeRevoker_ = frame.SizeChanged(winrt::auto_revoke, [this, fixed](auto const&, wux::SizeChangedEventArgs const& args) {
            FitTo(args.NewSize().Height, fixed);
        });
        FitTo(frame.ActualHeight(), fixed);
    }

    void FitTo(double height, bool fixed) {
        if (!fit_ || !row_ || !(height > 0) || std::isinf(height)) {
            return;
        }
        double room = std::clamp((height - kContentHeight) / 2, 0.0, kRoom);
        for (TaskbarXaml::Part* part : {&output_.part, &input_.part, &webcam_.part}) {
            if (auto border = part->Border()) {
                border.Margin(wux::ThicknessHelper::FromLengths(2, room, 2, room));
            }
        }
        // The frame's height itself, not just a maximum: the frame can measure the widget with another
        // height than it gives it (Taskbar height and icon size measures it with the stock 48, on a
        // shorter or a taller taskbar), and the Viewbox would scale to that.
        // In the slot's row (no frame found), the widget's own height is part of the row's, so it
        // keeps its size there: a MinHeight from the row could only ever grow.
        if (!fixed) {
            return;
        }
        if (std::isnan(fit_.Height()) || std::abs(fit_.Height() - height) >= 0.5) {
            fit_.Height(height);
        }
        if (std::abs(row_.MinHeight() - height) >= 0.5) {
            row_.MinHeight(height);
        }
    }

    struct AudioSection {
        TaskbarXaml::Part part;
        wuxc::Grid iconBox{nullptr};         // The icon, and the slash through a device's own icon while muted.
        wux::Shapes::Line slash{nullptr};
        wuxc::FontIcon icon{nullptr};
        wuxc::StackPanel lines{nullptr};  // The name, level and bar, beside the icon.
        wuxc::TextBlock name{nullptr};
        wuxc::TextBlock level{nullptr};
        wuxc::Grid bar{nullptr};
        wuxc::Border fill{nullptr};
        wuxc::Border track{nullptr};
    };

    struct WebcamSection {
        TaskbarXaml::Part part;
        wuxc::Grid icon{nullptr};
        wuxc::FontIcon glyph{nullptr};
        wux::Shapes::Line slash{nullptr};
        wuxc::StackPanel lines{nullptr};  // The name and state, beside the icon.
        wuxc::TextBlock name{nullptr};
        wuxc::TextBlock state{nullptr};
    };

    // The device's icon, then its name over "45%" and a level bar, like the weather widget's two
    // lines.
    wuxc::Border BuildAudio(AudioSection& section, int part) {
        section.icon = TaskbarXaml::MakeGlyph(kGlyphSpeakers, 18);
        section.iconBox = MakeIconBox(section.icon, section.slash);
        wuxc::StackPanel lines;
        lines.VerticalAlignment(wux::VerticalAlignment::Center);
        lines.Margin(wux::ThicknessHelper::FromLengths(10, 0, 12, 0));
        section.name = MakeText(12, true);
        lines.Children().Append(section.name);
        wuxc::Grid second;
        wuxc::ColumnDefinition labelColumn;
        labelColumn.Width(wux::GridLengthHelper::Auto());
        second.ColumnDefinitions().Append(labelColumn);
        second.ColumnDefinitions().Append(wuxc::ColumnDefinition());
        section.level = MakeText(12, false);
        section.level.Opacity(0.75);
        section.level.MinWidth(36);  // As wide for "5%" as for "100%", so the widget keeps its width.
        second.Children().Append(section.level);
        // The bar, as long as the name above it or a little more: the fill takes the volume's share
        // of the width, in the first of two columns.
        section.bar = wuxc::Grid();
        section.bar.Height(3);
        section.bar.MinWidth(28);
        section.bar.VerticalAlignment(wux::VerticalAlignment::Center);
        section.bar.Margin(wux::ThicknessHelper::FromLengths(4, 2, 0, 0));
        section.bar.ColumnDefinitions().Append(wuxc::ColumnDefinition());
        section.bar.ColumnDefinitions().Append(wuxc::ColumnDefinition());
        section.track = wuxc::Border();
        section.track.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(1.5));
        wuxc::Grid::SetColumnSpan(section.track, 2);
        section.fill = wuxc::Border();
        section.fill.CornerRadius(wux::CornerRadiusHelper::FromUniformRadius(1.5));
        section.bar.Children().Append(section.track);
        section.bar.Children().Append(section.fill);
        wuxc::Grid::SetColumn(section.bar, 1);
        second.Children().Append(section.bar);
        lines.Children().Append(second);
        section.lines = lines;
        auto border = section.part.Make(part, MakeIconAndText(section.iconBox, lines), part == kOutputPart ? L"Output" : L"Input");
        // Sized to fit the device's name, like the weather widget sizes itself to its text.
        border.MaxWidth(256);
        section.part.onHover = [this, part](bool entered) { OnSectionHover(part, entered); };
        section.part.onPress = [this]() {
            StopHoverTimer();
            CloseFlyout();
        };
        return border;
    }

    // Icons only: the icon alone, with room on either side, as the taskbar's buttons have.
    void ShowIconOnly(wux::FrameworkElement const& icon, wux::UIElement const& lines) {
        bool iconsOnly = content_.iconsOnly;
        lines.Visibility(iconsOnly ? wux::Visibility::Collapsed : wux::Visibility::Visible);
        icon.Margin(wux::ThicknessHelper::FromLengths(8, 0, iconsOnly ? 8 : 0, 0));
    }

    // An icon's box: the glyph, and a slash over it (hidden for now) for when it's off or muted.
    static wuxc::Grid MakeIconBox(wuxc::FontIcon const& glyph, wux::Shapes::Line& slash) {
        wuxc::Grid box;
        box.Margin(wux::ThicknessHelper::FromLengths(8, 0, 0, 0));
        box.VerticalAlignment(wux::VerticalAlignment::Center);
        box.Children().Append(glyph);
        slash = wux::Shapes::Line();
        slash.StrokeThickness(1.5);
        slash.StrokeStartLineCap(wuxm::PenLineCap::Round);
        slash.StrokeEndLineCap(wuxm::PenLineCap::Round);
        slash.Visibility(wux::Visibility::Collapsed);
        box.Children().Append(slash);
        return box;
    }

    // Sizes an icon's box for the icon size: the glyph with a little room (24 at the default size),
    // and the slash corner to corner, a sixth of the box in from each.
    void SizeIconBox(wuxc::Grid const& box, wuxc::FontIcon const& glyph, wux::Shapes::Line const& slash) {
        double side = content_.iconSize + 6;
        box.Width(side);
        box.Height(side);
        glyph.FontSize(content_.iconSize);
        slash.X1(side / 6);
        slash.Y1(side / 6);
        slash.X2(side - side / 6);
        slash.Y2(side - side / 6);
    }

    void ShowAudio(AudioSection& section, EDataFlow flow, bool shown, const std::optional<AudioStatus>& status, const ThemeColors& colors) {
        section.part.Border().Visibility(shown ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        ShowIconOnly(section.iconBox, section.lines);
        SizeIconBox(section.iconBox, section.icon, section.slash);
        bool slashed = false;
        section.icon.Glyph(ShownGlyph(flow, status, slashed));
        section.slash.Stroke(Brush(colors.foreground));
        section.slash.Visibility(slashed ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        section.name.Text(DeviceName(flow, status));
        bool hasLevel = status.has_value();
        section.level.Visibility(hasLevel ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        section.bar.Visibility(hasLevel ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        if (!status) {
            return;
        }
        section.level.Text(status->muted ? L"Muted" : std::to_wstring(status->Percent()) + L"%");
        int percent = status->muted ? 0 : std::clamp(status->Percent(), 0, 100);
        section.bar.ColumnDefinitions().GetAt(0).Width(wux::GridLengthHelper::FromValueAndType(percent, wux::GridUnitType::Star));
        section.bar.ColumnDefinitions().GetAt(1).Width(wux::GridLengthHelper::FromValueAndType(100 - percent, wux::GridUnitType::Star));
        section.fill.Visibility(percent > 0 ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        section.track.Background(Brush(colors.track));
        section.fill.Background(Brush(colors.accent));
    }

    // The camera icon (struck through while off), then the webcam's name over "On" or "Off".
    wuxc::Border BuildWebcam() {
        webcam_.glyph = TaskbarXaml::MakeGlyph(WidgetIcons::Glyph(kWebcamIcon).c_str(), 18);
        webcam_.icon = MakeIconBox(webcam_.glyph, webcam_.slash);
        wuxc::StackPanel lines;
        lines.VerticalAlignment(wux::VerticalAlignment::Center);
        lines.Margin(wux::ThicknessHelper::FromLengths(6, 0, 12, 0));
        webcam_.name = MakeText(12, true);
        webcam_.state = MakeText(12, false);
        webcam_.state.Opacity(0.75);
        lines.Children().Append(webcam_.name);
        lines.Children().Append(webcam_.state);
        webcam_.lines = lines;
        auto border = webcam_.part.Make(kWebcamPart, MakeIconAndText(webcam_.icon, lines), L"Webcam");
        border.MaxWidth(216);  // Longer names are cut short.
        webcam_.part.onHover = [this](bool) { StopHoverTimer(); };
        webcam_.part.onPress = [this]() { CloseFlyout(); };
        return border;
    }

    void ShowWebcam(const ThemeColors& colors) {
        const std::optional<WebcamStatus>& webcam = content_.webcam;
        webcam_.part.Border().Visibility(webcam ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        if (!webcam) {
            return;
        }
        ShowIconOnly(webcam_.icon, webcam_.lines);
        SizeIconBox(webcam_.icon, webcam_.glyph, webcam_.slash);
        webcam_.glyph.Glyph(WidgetIcons::Glyph(kWebcamIcon));
        webcam_.icon.Opacity(webcam->busy ? 0.43 : 1.0);
        webcam_.slash.Stroke(Brush(colors.foreground));
        webcam_.slash.Visibility(webcam->enabled ? wux::Visibility::Collapsed : wux::Visibility::Visible);
        webcam_.name.Text(webcam->name);
        webcam_.state.Text(webcam->busy ? (webcam->enabled ? L"Turning off…" : L"Turning on…") : (webcam->enabled ? L"On" : L"Off"));
    }

    // ---- The volume flyout, shown above the output or input section while hovering it, like the
    // Windows 11 volume flyout: the device's name, a volume slider, and the device icon as a mute
    // button. It opens after a moment of hovering (unless it's turned off), and closes once the
    // mouse moves away from it.

    void OnSectionHover(int part, bool entered) {
        if (flyout_ && part == flyoutPart_) {
            closer_.PartHovered(entered);
        }
        StopHoverTimer();
        hoveredPart_ = entered ? part : -1;
        if (!entered || !content_.hoverFlyout || (flyout_ && flyoutPart_ == part)) {
            return;
        }
        if (!hoverTimer_) {
            hoverTimer_ = wux::DispatcherTimer();
            hoverTimer_.Interval(std::chrono::milliseconds(400));
            hoverTimer_.Tick([this](auto const&, auto const&) {
                StopHoverTimer();
                if (hoveredPart_ == kOutputPart || hoveredPart_ == kInputPart) {
                    OpenFlyout(hoveredPart_);
                }
            });
        }
        hoverTimer_.Start();
    }

    void StopHoverTimer() {
        if (hoverTimer_) {
            hoverTimer_.Stop();
        }
    }

    void OpenFlyout(int part) {
        CloseFlyout();
        flyoutPart_ = part;
        bool output = part == kOutputPart;
        wuxc::StackPanel panel;
        panel.Width(288);

        // The device and its volume.
        wuxc::StackPanel master;
        flyoutTitle_ = MakeText(14, true);
        flyoutDetail_ = MakeText(12, false);
        flyoutDetail_.Opacity(0.75);
        flyoutDetail_.Margin(wux::ThicknessHelper::FromLengths(0, 2, 0, 0));
        master.Children().Append(flyoutTitle_);
        master.Children().Append(flyoutDetail_);
        wuxc::Grid controls;
        controls.Margin(wux::ThicknessHelper::FromLengths(-4, 8, 0, 0));
        wuxc::ColumnDefinition iconColumn;
        iconColumn.Width(wux::GridLengthHelper::Auto());
        wuxc::ColumnDefinition valueColumn;
        valueColumn.Width(wux::GridLengthHelper::FromPixels(40));
        controls.ColumnDefinitions().Append(iconColumn);
        controls.ColumnDefinitions().Append(wuxc::ColumnDefinition());
        controls.ColumnDefinitions().Append(valueColumn);
        // The device icon, which doubles as the mute button.
        flyoutIcon_ = TaskbarXaml::MakeGlyph(kGlyphSpeakers, 18);
        auto iconBox = MakeIconBox(flyoutIcon_, flyoutSlash_);
        iconBox.Margin(wux::ThicknessHelper::FromUniformLength(0));
        iconBox.Width(24);
        iconBox.Height(24);
        flyoutSlash_.X1(4);
        flyoutSlash_.Y1(4);
        flyoutSlash_.X2(20);
        flyoutSlash_.Y2(20);
        auto mute = muteButton_.Make(output ? kOutputMutePart : kInputMutePart, iconBox, L"Mute");
        mute.Width(36);
        mute.Height(36);
        controls.Children().Append(mute);
        slider_ = MakeVolumeSlider();
        wuxc::Grid::SetColumn(slider_, 1);
        sliderChanged_ = slider_.ValueChanged(winrt::auto_revoke, [this](auto const&, wuxc::Primitives::RangeBaseValueChangedEventArgs const& args) {
            flyoutValue_.Text(std::to_wstring((int)std::lround(args.NewValue())));
            if (!settingSlider_) {
                sliderMovedAt_ = GetTickCount();
                TaskbarXaml::PostToApp(kVolumeMessage, flyoutPart_, (LPARAM)std::lround(args.NewValue() * 10));
            }
        });
        // The slider handles the mouse itself; this hears it being let go anyway.
        releasedHandler_ = winrt::box_value(wux::Input::PointerEventHandler([this](auto const&, auto const&) {
            TaskbarXaml::PostToApp(kVolumeDoneMessage, flyoutPart_, 0);
        }));
        slider_.AddHandler(wux::UIElement::PointerReleasedEvent(), releasedHandler_, true);
        controls.Children().Append(slider_);
        flyoutValue_ = MakeText(14, false);
        flyoutValue_.HorizontalAlignment(wux::HorizontalAlignment::Right);
        flyoutValue_.VerticalAlignment(wux::VerticalAlignment::Center);
        wuxc::Grid::SetColumn(flyoutValue_, 2);
        controls.Children().Append(flyoutValue_);
        master.Children().Append(controls);
        // Scrolling over the device turns its volume, as over the section.
        wheelHandler_ = winrt::box_value(wux::Input::PointerEventHandler([this](auto const&, wux::Input::PointerRoutedEventArgs const& args) {
            auto properties = args.GetCurrentPoint(nullptr).Properties();
            if (properties.IsHorizontalMouseWheel()) {
                args.Handled(true);  // Sideways: taken, and left alone, as over the sections.
                return;
            }
            wheelRemainder_ += properties.MouseWheelDelta();
            int notches = wheelRemainder_ / WHEEL_DELTA;
            wheelRemainder_ -= notches * WHEEL_DELTA;
            if (notches != 0) {
                TaskbarXaml::PostToApp(kFlyoutWheelMessage, flyoutPart_, notches);
            }
            args.Handled(true);
        }));
        master.AddHandler(wux::UIElement::PointerWheelChangedEvent(), wheelHandler_, true);
        flyoutMaster_ = master;
        panel.Children().Append(master);

        // The output's volume mixer, like Windows': each app's icon, which mutes it, and its volume,
        // with the gear for the Volume mixer settings.
        if (output) {
            panel.Children().Append(MakeSeparator());
            wuxc::Grid header;
            auto heading = MakeText(14, true);
            heading.Text(L"Volume mixer");
            heading.VerticalAlignment(wux::VerticalAlignment::Center);
            header.Children().Append(heading);
            auto gear = mixerSettings_.Make(kMixerSettingsPart, TaskbarXaml::MakeGlyph(kGlyphSettings, 16), L"Volume mixer settings");
            gear.Width(32);
            gear.Height(32);
            gear.HorizontalAlignment(wux::HorizontalAlignment::Right);
            mixerSettings_.onClick = [this]() { CloseFlyoutSoon(); };
            header.Children().Append(gear);
            panel.Children().Append(header);
            appsPanel_ = wuxc::StackPanel();
            wuxc::ScrollViewer scroller;
            scroller.MaxHeight(240);
            scroller.VerticalScrollBarVisibility(wuxc::ScrollBarVisibility::Auto);
            scroller.Content(appsPanel_);
            panel.Children().Append(scroller);
            noApps_ = MakeText(12, false);
            noApps_.Opacity(0.75);
            noApps_.Text(L"No apps are using sound.");
            noApps_.Margin(wux::ThicknessHelper::FromLengths(0, 4, 0, 4));
            panel.Children().Append(noApps_);
        }

        panel.Children().Append(MakeSeparator());
        auto moreText = MakeText(14, false);
        moreText.Text(output ? L"More volume settings" : L"More sound settings");
        moreText.Margin(wux::ThicknessHelper::FromLengths(4, 6, 8, 6));
        auto more = moreSettings_.Make(kSoundSettingsPart, moreText, output ? L"More volume settings" : L"More sound settings");
        more.HorizontalAlignment(wux::HorizontalAlignment::Left);
        more.Margin(wux::ThicknessHelper::FromLengths(-6, 2, 0, -6));
        moreSettings_.onClick = [this]() { CloseFlyoutSoon(); };
        panel.Children().Append(more);

        flyout_ = wuxc::Flyout();
        flyout_.ShouldConstrainToRootBounds(false);  // Above the taskbar, outside its XAML.
        flyout_.Content(panel);
        flyoutClosed_ = flyout_.Closed(winrt::auto_revoke, [this](auto const&, auto const&) { ForgetFlyout(); });
        ShowFlyoutStatus();
        wuxc::Primitives::FlyoutShowOptions options;
        options.Placement(wuxc::Primitives::FlyoutPlacementMode::Top);
        options.ShowMode(wuxc::Primitives::FlyoutShowMode::TransientWithDismissOnPointerMoveAway);
        AudioSection& section = output ? output_ : input_;
        closer_.Start(flyout_, panel, [this]() { CloseFlyout(); });
        flyout_.ShowAt(section.part.Border(), options);
        if (output) {
            TaskbarXaml::PostToApp(kMixerMessage, 1, 0);  // The app sends the apps while it's open.
        }
    }

    static wuxc::Slider MakeVolumeSlider() {
        wuxc::Slider slider;
        slider.Minimum(0);
        slider.Maximum(100);
        slider.StepFrequency(1);
        slider.IsThumbToolTipEnabled(false);
        slider.VerticalAlignment(wux::VerticalAlignment::Center);
        slider.Margin(wux::ThicknessHelper::FromLengths(8, 0, 8, 0));
        return slider;
    }

    static wuxc::Border MakeSeparator() {
        wuxc::Border line;
        line.Height(1);
        line.Margin(wux::ThicknessHelper::FromLengths(-12, 10, -12, 6));
        line.Background(Brush(Color{0x30, 0x80, 0x80, 0x80}));
        return line;
    }

    // A settings link was pressed: the flyout goes as Settings opens.
    void CloseFlyoutSoon() {
        closer_.Stop();
        if (flyout_) {
            try {
                flyout_.Hide();  // Its Closed lets go of it, once the click is over.
            } catch (...) {
            }
        }
    }

    // While muted, a slider's fill is grey.
    void ShowMuted(wuxc::Slider const& slider, bool muted) {
        if (muted) {
            slider.Foreground(Brush(ThemeColorsFor(row_.ActualTheme() == wux::ElementTheme::Light).muted));
        } else {
            slider.ClearValue(wuxc::Control::ForegroundProperty());
        }
    }

    void ShowFlyoutStatus() {
        EDataFlow flow = *FlowOfPart(flyoutPart_);
        const std::optional<AudioStatus>& status = flow == eRender ? content_.output : content_.input;
        flyoutTitle_.Text(status ? status->device.name : L"No device");
        // Name and hardware, as on the Sound control panel's Playback tab.
        std::wstring description = status ? status->device.description : L"";
        flyoutDetail_.Text(description);
        flyoutDetail_.Visibility(description.empty() ? wux::Visibility::Collapsed : wux::Visibility::Visible);
        bool slashed = false;
        flyoutIcon_.Glyph(ShownGlyph(flow, status, slashed));
        // In the flyout's theme: the taskbar's when it opened (the icon's own color isn't known before
        // then), and the one it keeps while it's open.
        wux::ElementTheme theme = flyoutIcon_.XamlRoot() ? flyoutIcon_.ActualTheme() : row_ ? row_.ActualTheme() : wux::ElementTheme::Dark;
        flyoutSlash_.Stroke(Brush(ThemeColorsFor(theme == wux::ElementTheme::Light).foreground));
        flyoutSlash_.Visibility(slashed ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        muteButton_.Border().IsHitTestVisible(status.has_value());
        slider_.IsEnabled(status.has_value());
        ShowMuted(slider_, status && status->muted);
        // While the slider is being moved, it shows where it's moved to, not the volume Windows has
        // caught up with.
        if (status && GetTickCount() - sliderMovedAt_ > 500) {
            settingSlider_ = true;
            slider_.Value(status->Percent());
            settingSlider_ = false;
        }
        flyoutValue_.Text(std::to_wstring((int)std::lround(slider_.Value())));
        ShowMixer();
    }

    // ---- The volume mixer's rows

    struct AppRow {
        DWORD processId = 0;
        std::wstring name;
        wuxc::Grid grid{nullptr};
        TaskbarXaml::Part button;
        wuxc::Slider slider{nullptr};
        wuxc::Primitives::RangeBase::ValueChanged_revoker changed;
        winrt::Windows::Foundation::IInspectable wheelHandler{nullptr};  // Added with AddHandler, to take off again.
        int wheelRemainder = 0;
        bool setting = false;
        DWORD movedAt = 0;

        AppRow() = default;
        AppRow(const AppRow&) = delete;
        AppRow& operator=(const AppRow&) = delete;
        ~AppRow() {
            try {
                if (slider && wheelHandler) {
                    slider.RemoveHandler(wux::UIElement::PointerWheelChangedEvent(), wheelHandler);
                }
            } catch (...) {
            }
        }
    };

    // The app's icon (a button that mutes it), then its volume.
    std::unique_ptr<AppRow> MakeAppRow(const AppVolume& app) {
        auto row = std::make_unique<AppRow>();
        row->processId = app.processId;
        row->name = app.name;
        wux::UIElement icon{nullptr};
        if (app.icon) {
            wuxm::Imaging::WriteableBitmap bitmap(app.icon->size, app.icon->size);
            auto buffer = bitmap.PixelBuffer();
            memcpy(buffer.data(), app.icon->pixels.data(), std::min<size_t>(buffer.Capacity(), app.icon->pixels.size()));
            bitmap.Invalidate();
            wuxc::Image image;
            image.Source(bitmap);
            image.Width(20);
            image.Height(20);
            icon = image;
        } else {
            icon = TaskbarXaml::MakeGlyph(app.processId == 0 ? kGlyphSpeakers : kGlyphApp, 18);
        }
        auto button = row->button.Make(-1, icon, app.name.c_str());
        button.Width(36);
        button.Height(36);
        wuxc::ToolTipService::SetToolTip(button, winrt::box_value(winrt::hstring(app.name)));
        DWORD processId = app.processId;
        row->button.onClick = [processId]() { TaskbarXaml::PostToApp(kAppMuteMessage, processId, 0); };
        row->slider = MakeVolumeSlider();
        wuxc::Grid::SetColumn(row->slider, 1);
        AppRow* raw = row.get();
        row->changed = row->slider.ValueChanged(winrt::auto_revoke, [raw](auto const&, wuxc::Primitives::RangeBaseValueChangedEventArgs const& args) {
            if (!raw->setting) {
                raw->movedAt = GetTickCount();
                TaskbarXaml::PostToApp(kAppVolumeMessage, raw->processId, (LPARAM)std::lround(args.NewValue() * 10));
            }
        });
        // Scrolling over the slider turns the app's volume, as over the device's: unmuting it only
        // when turning it up. The slider moves at once, and the app gets its level, as when it's
        // dragged. Over the apps' icons (and the scroll bar), the list scrolls, when it's too long.
        row->wheelHandler = winrt::box_value(wux::Input::PointerEventHandler([raw](auto const&, wux::Input::PointerRoutedEventArgs const& args) {
            auto properties = args.GetCurrentPoint(nullptr).Properties();
            if (properties.IsHorizontalMouseWheel()) {
                args.Handled(true);  // Sideways: taken, and left alone, as over the sections.
                return;
            }
            raw->wheelRemainder += properties.MouseWheelDelta();
            int notches = raw->wheelRemainder / WHEEL_DELTA;
            raw->wheelRemainder -= notches * WHEEL_DELTA;
            if (notches != 0) {
                double value = std::clamp(std::round(raw->slider.Value()) + notches * kVolumeStepPercent, 0.0, 100.0);
                raw->setting = true;
                raw->slider.Value(value);
                raw->setting = false;
                raw->movedAt = GetTickCount();
                TaskbarXaml::PostToApp(kAppWheelMessage, raw->processId, (LPARAM)std::lround(value * 10) | (notches > 0 ? kUnmuteFlag : 0));
            }
            args.Handled(true);
        }));
        row->slider.AddHandler(wux::UIElement::PointerWheelChangedEvent(), row->wheelHandler, true);
        row->grid = wuxc::Grid();
        row->grid.Margin(wux::ThicknessHelper::FromLengths(-4, 0, 40, 0));  // Its slider lines up with the device's.
        wuxc::ColumnDefinition iconColumn;
        iconColumn.Width(wux::GridLengthHelper::Auto());
        row->grid.ColumnDefinitions().Append(iconColumn);
        row->grid.ColumnDefinitions().Append(wuxc::ColumnDefinition());
        row->grid.Children().Append(button);
        row->grid.Children().Append(row->slider);
        return row;
    }

    // The rows are made again only when the apps change, so a slider being moved stays.
    void ShowMixer() {
        if (!appsPanel_) {
            return;
        }
        const std::vector<AppVolume>& apps = content_.apps;
        bool same = rows_.size() == apps.size();
        for (size_t i = 0; same && i < apps.size(); i++) {
            same = rows_[i]->processId == apps[i].processId && rows_[i]->name == apps[i].name;
        }
        if (!same) {
            appsPanel_.Children().Clear();
            rows_.clear();
            for (const AppVolume& app : apps) {
                rows_.push_back(MakeAppRow(app));
                appsPanel_.Children().Append(rows_.back()->grid);
            }
        }
        noApps_.Visibility(apps.empty() ? wux::Visibility::Visible : wux::Visibility::Collapsed);
        for (size_t i = 0; i < apps.size(); i++) {
            AppRow& row = *rows_[i];
            row.button.Border().Opacity(apps[i].muted ? 0.5 : 1.0);
            ShowMuted(row.slider, apps[i].muted);
            if (GetTickCount() - row.movedAt > 500) {
                row.setting = true;
                row.slider.Value(std::lround(apps[i].level * 100));
                row.setting = false;
            }
        }
    }

    void CloseFlyout() {
        if (!flyout_) {
            return;
        }
        auto flyout = flyout_;
        ForgetFlyout();
        try {
            flyout.Hide();
        } catch (...) {
        }
    }

    void ForgetFlyout() {
        if (flyoutPart_ == kOutputPart) {
            TaskbarXaml::PostToApp(kMixerMessage, 0, 0);
        }
        closer_.Stop();
        flyoutClosed_.revoke();
        sliderChanged_.revoke();
        if (slider_ && releasedHandler_) {
            slider_.RemoveHandler(wux::UIElement::PointerReleasedEvent(), releasedHandler_);
        }
        if (flyoutMaster_ && wheelHandler_) {
            flyoutMaster_.RemoveHandler(wux::UIElement::PointerWheelChangedEvent(), wheelHandler_);
        }
        releasedHandler_ = nullptr;
        wheelHandler_ = nullptr;
        muteButton_.Forget();
        mixerSettings_.Forget();
        moreSettings_.Forget();
        if (appsPanel_) {
            appsPanel_.Children().Clear();
        }
        rows_.clear();
        appsPanel_ = nullptr;
        noApps_ = nullptr;
        flyout_ = nullptr;
        flyoutMaster_ = nullptr;
        flyoutTitle_ = nullptr;
        flyoutDetail_ = nullptr;
        flyoutIcon_ = nullptr;
        flyoutSlash_ = nullptr;
        slider_ = nullptr;
        flyoutValue_ = nullptr;
        flyoutPart_ = -1;
        wheelRemainder_ = 0;
        sliderMovedAt_ = 0;
    }

    WidgetContent content_;
    wuxc::StackPanel row_{nullptr};
    wuxc::Viewbox fit_{nullptr};  // Holds row_, scaling it down on a taskbar too short for it.
    wux::FrameworkElement::ActualThemeChanged_revoker themeRevoker_;
    wux::FrameworkElement::Loaded_revoker loadedRevoker_;
    wux::FrameworkElement::Unloaded_revoker unloadedRevoker_;
    wux::FrameworkElement::SizeChanged_revoker frameSizeRevoker_;
    AudioSection output_;
    AudioSection input_;
    WebcamSection webcam_;
    wux::DispatcherTimer hoverTimer_{nullptr};
    int hoveredPart_ = -1;
    // The volume flyout, while it's open.
    wuxc::Flyout flyout_{nullptr};
    wuxc::Primitives::FlyoutBase::Closed_revoker flyoutClosed_;
    int flyoutPart_ = -1;
    wuxc::StackPanel flyoutMaster_{nullptr};
    wuxc::TextBlock flyoutTitle_{nullptr};
    wuxc::TextBlock flyoutDetail_{nullptr};
    wuxc::FontIcon flyoutIcon_{nullptr};
    wux::Shapes::Line flyoutSlash_{nullptr};
    TaskbarXaml::Part muteButton_;
    TaskbarXaml::Part mixerSettings_;
    TaskbarXaml::Part moreSettings_;
    TaskbarXaml::HoverCloser closer_;
    wuxc::Slider slider_{nullptr};
    wuxc::Primitives::RangeBase::ValueChanged_revoker sliderChanged_;
    // Handlers added with AddHandler, as added, to take off again.
    winrt::Windows::Foundation::IInspectable releasedHandler_{nullptr};
    winrt::Windows::Foundation::IInspectable wheelHandler_{nullptr};
    wuxc::TextBlock flyoutValue_{nullptr};
    bool settingSlider_ = false;
    DWORD sliderMovedAt_ = 0;
    int wheelRemainder_ = 0;
    wuxc::StackPanel appsPanel_{nullptr};
    wuxc::TextBlock noApps_{nullptr};
    std::vector<std::unique_ptr<AppRow>> rows_;
};

[[clang::no_destroy]] std::optional<AfView> g_view{std::in_place};  // Not destroyed: see TaskbarXaml::g_bridge.

// Puts the widget in the taskbar where the settings say (on the taskbar's thread).
void AttachWidget(HWND taskbar) {
    TaskbarXaml::g_host->Attach(taskbar, TaskbarXaml::ReadSlot(), &*g_view);
}

// Puts the widget in the taskbar if it isn't there (from the app's thread): Explorer said it made
// the taskbar, which the widget may have missed as Explorer started.
void AttachIfMissing() {
    if (HWND taskbar = OwnTaskbar()) {
        TaskbarXaml::RunOnWindowThread(taskbar, [taskbar]() {
            if (!TaskbarXaml::g_host->Element()) {
                AttachWidget(taskbar);
            }
        });
    }
}

// ---------------------------------------------------------------------------
// The app: follows the default devices and the webcam, updates the widget and runs the menu.

class AfApp {
public:
    bool Start() {
        LoadSettings();
        if (!messages_.Create(L"AudioFlipper.Mod.Messages")) {
            return false;
        }
        messages_.onTimer = [this](UINT_PTR timer) { OnTimer(timer); };
        messages_.onMessage = [this](UINT message, WPARAM wParam, LPARAM lParam) { OnMessage(message, wParam, lParam); };
        audio_.Listen(messages_.Handle(), kAudioChangedMessage);
        return StartWidget();
    }

    ~AfApp() {
        TaskbarXaml::g_appWindow = nullptr;
        WidgetIcons::g_moreIcons = nullptr;
        WidgetIcons::g_setMore = nullptr;
        // A webcam switch in progress stops waiting for pnputil. (One at a UAC prompt waits for the
        // answer: the prompt can't be cancelled.)
        SetEvent(stop_);
        workers_.WaitAll();
        CloseHandle(stop_);
    }

private:
    static constexpr UINT_PTR kVolumeRefreshTimer = 2;
    static constexpr UINT_PTR kDingTimer = 3;
    static constexpr UINT_PTR kMixerTimer = 4;  // Reads the apps again while the volume mixer is open.
    static constexpr UINT kWebcamChangedMessage = WM_APP + 1;
    static constexpr UINT kAudioChangedMessage = WM_APP + 2;

    struct WebcamRequest {
        HWND replyTo;
        HWND owner;  // For the UAC prompt.
        HANDLE stop;  // Set when the mod is turned off.
        std::wstring instanceId;
        std::wstring name;
        bool enable;
        WebcamChange result = WebcamChange::Failed;
    };

    bool StartWidget() {
        if (!owner_.Create(L"AudioFlipper.Mod.Owner") || !popup_.Create()) {
            return false;
        }
        ForgetDraggedWidget();
        owner_.onSettingChange = [this]() {
            RefreshShellSettings();
            // Windows' accent color may have changed.
            TaskbarXaml::g_bridge->Post([]() { ForgetAccentColors(); });
            SendContent();
        };
        owner_.onTaskbarCreated = []() { AttachIfMissing(); };
        owner_.onTaskbarsChanged = []() { TaskbarXaml::FollowChosenDisplay(); };
        owner_.TaskbarsChanged();  // For another display's taskbar made before the owner was there to hear of it.
        owner_.onIconsChanged = [this]() {
            RefreshStatus(false);  // A device's own glyph goes with its status.
            SendContent();
        };
        WidgetIcons::g_moreIcons = [this]() { return DeviceIcons(); };
        WidgetIcons::g_setMore = [this](std::wstring_view id, int glyph) { return SetDeviceIcon(id, glyph); };
        owner_.onDeviceChange = [this](WPARAM event) {
            // Windows tells every top-level window when a device is added or removed, or turned on
            // or off (as Device Manager does).
            if (event == DBT_DEVNODES_CHANGED) {
                RefreshWebcam();
            }
        };
        content_.showOutput = settings_.showOutput;
        content_.showInput = settings_.showInput;
        content_.iconsOnly = settings_.iconsOnly;
        content_.hoverFlyout = settings_.hoverFlyout;
        content_.iconSize = settings_.iconSize;
        RefreshStatus(false);
        RefreshWebcam();
        // The widget may be in the taskbar already, or will say when it is.
        TaskbarXaml::g_appWindow = messages_.Handle();
        SendContent();
        return true;
    }

    // Tells the widget what to show.
    void SendContent() {
        TaskbarXaml::g_bridge->Post([content = content_]() { g_view->Show(content); });
    }

    void SetSections(bool showOutput, bool showInput) {
        content_.showOutput = showOutput;
        content_.showInput = showInput;
        SendContent();
    }

    void OnWidgetClick(int part, TaskbarXaml::MouseButton button) {
        std::optional<EDataFlow> flow = FlowOfPart(part);
        if (part < kOutputPart || part > kMixerSettingsPart) {
            return;  // The volume mixer's apps, which say so themselves.
        }
        if (part == kSoundSettingsPart || part == kMixerSettingsPart) {
            if (button == TaskbarXaml::MouseButton::Left) {
                OpenWithShell(part == kMixerSettingsPart ? L"ms-settings:apps-volume" : L"ms-settings:sound");
            }
        } else if (button == TaskbarXaml::MouseButton::Right) {
            ShowMenu();
        } else if (button == TaskbarXaml::MouseButton::Middle || part == kOutputMutePart || part == kInputMutePart) {
            if (flow) {
                audio_.ToggleDefaultMute(*flow);
                RefreshStatus(false);
            }
        } else if (part == kWebcamPart) {
            ToggleWebcam();
        } else if (flow) {
            SwitchToNext(*flow);
        }
    }

    void OnTimer(UINT_PTR timer) {
        switch (timer) {
            case kVolumeRefreshTimer:
                KillTimer(messages_.Handle(), kVolumeRefreshTimer);
                volumeRefreshPending_ = false;
                RefreshStatus(false);
                break;
            case kDingTimer:
                Ding();
                break;
            case kMixerTimer:
                RefreshApps();
                break;
        }
    }

    // Sends the volume mixer the apps, when they or their volumes have changed.
    void RefreshApps() {
        std::vector<AppVolume> apps = audio_.AppVolumes();
        if (apps != content_.apps) {
            content_.apps = apps;
            SendContent();
        }
    }

    void LoadSettings() {
        settings_ = Settings();
        settings_.Load();
        // The app (imported from) can turn off both the output and input sections, since it has its
        // tray icon; the widget is the mod's only way in, so one stays shown.
        if (!settings_.showOutput && !settings_.showInput) {
            settings_.showOutput = true;
        }
    }

    void Save() {
        if (!settings_.Save()) {
            popup_.ShowMessage(L"Couldn't save settings", L"Windhawk couldn't store the mod's settings.");
        }
    }

    // Reads the default output and input with their volumes, updating the widget when anything
    // changed. A popup says which device is in use once it has changed, from the widget (switched,
    // with the flow switched) or elsewhere, while the widget isn't showing its name: the output's
    // while its section is hidden or shows just its icon, the input's while its section shows just
    // its icon.
    void RefreshStatus(bool switched, EDataFlow switchedFlow = eRender) {
        // A device that can't be read just now keeps its last status.
        bool outputFailed = false;
        bool inputFailed = false;
        std::optional<AudioStatus> output = audio_.DefaultStatus(eRender, &outputFailed);
        std::optional<AudioStatus> input = settings_.showInput ? audio_.DefaultStatus(eCapture, &inputFailed) : std::nullopt;
        if (outputFailed) {
            output = lastOutput_;
        }
        if (inputFailed) {
            input = lastInput_;
        }
        for (std::optional<AudioStatus>* status : {&output, &input}) {
            if (*status) {
                (*status)->glyph = settings_.DeviceGlyph((*status)->device.id);
            }
        }
        bool outputChanged = hasRefreshed_ && (output ? output->device.id : L"") != (lastOutput_ ? lastOutput_->device.id : L"");
        bool inputChanged = hasRefreshed_ && lastInput_ && (input ? input->device.id : L"") != lastInput_->device.id;
        if (!hasRefreshed_ || output != lastOutput_ || input != lastInput_) {
            content_.output = output;
            content_.input = input;
            SendContent();
        }
        lastOutput_ = output;
        lastInput_ = input;
        hasRefreshed_ = true;
        if (!settings_.showPopup) {
            return;
        }
        if (((switched && switchedFlow == eRender) || outputChanged) && (!settings_.showOutput || settings_.iconsOnly)) {
            ShowStatusPopup(eRender, output);
        } else if (((switched && switchedFlow == eCapture) || inputChanged) && settings_.showInput && settings_.iconsOnly) {
            ShowStatusPopup(eCapture, input);
        }
    }

    void ShowStatusPopup(EDataFlow flow, const std::optional<AudioStatus>& device) {
        if (!device) {
            popup_.ShowMessage(flow == eRender ? L"No output device" : L"No input device",
                               flow == eRender ? L"Enable an output in Windows Sound settings." : L"Enable a microphone in Windows Sound settings.");
            return;
        }
        MessagePopup::Content content;
        content.title = device->device.name;
        content.level = device->Percent();
        content.levelMuted = device->muted;
        AudioStatus status = *device;
        content.icon = [flow, status](gp::Graphics& graphics, const gp::RectF& bounds, const gp::Color& color) {
            DrawDeviceIcon(graphics, flow, status, bounds, color);
        };
        popup_.Show(content, 1800);
    }

    // Slider drags and fast scrolling change the volume dozens of times a second, and Windows reports
    // each change; refresh the widget at a steady rate instead of after every one.
    void RefreshSoon() {
        if (!volumeRefreshPending_) {
            volumeRefreshPending_ = true;
            SetTimer(messages_.Handle(), kVolumeRefreshTimer, 30, nullptr);
        }
    }

    // The Windows "Default Beep" (the ding Windows' own volume slider makes), on the default output,
    // so the new volume can be heard.
    void Ding() {
        KillTimer(messages_.Handle(), kDingTimer);
        if (settings_.volumeDing) {
            MessageBeep(MB_OK);
        }
    }

    void ChangeVolume(EDataFlow flow, int points) {
        audio_.ChangeDefaultVolume(flow, points);
        RefreshSoon();
        if (flow == eRender && settings_.volumeDing) {
            SetTimer(messages_.Handle(), kDingTimer, 250, nullptr);  // Ding once scrolling pauses, not on every notch.
        }
    }

    // Makes the device after the current default (in name order, skipping devices left out of the
    // rotation) the default.
    void SwitchToNext(EDataFlow flow) {
        std::vector<AudioDevice> devices = audio_.ActiveDevices(flow);
        std::vector<AudioDevice> rotation;
        for (const AudioDevice& device : devices) {
            if (!settings_.IsExcluded(device.id)) {
                rotation.push_back(device);
            }
        }
        if (rotation.empty()) {
            rotation = devices;  // Everything is left out: rotate through all of them instead.
        }
        if (rotation.empty()) {
            popup_.ShowMessage(flow == eRender ? L"No output devices" : L"No input devices",
                               flow == eRender ? L"Enable an output in Windows Sound settings." : L"Enable a microphone in Windows Sound settings.");
            return;
        }
        std::wstring currentId = audio_.DefaultDeviceId(flow);
        size_t index = 0;
        for (size_t i = 0; i < rotation.size(); i++) {
            if (rotation[i].id == currentId) {
                index = i + 1;
            }
        }
        const AudioDevice& next = rotation[index % rotation.size()];
        if (next.id != currentId) {
            SwitchTo(next.id, flow);
        }
    }

    void SwitchTo(const std::wstring& id, EDataFlow flow) {
        if (FAILED(audio_.SetDefaultDevice(id, settings_.SwitchesCommunications(flow)))) {
            popup_.ShowMessage(flow == eRender ? L"Couldn't switch output" : L"Couldn't switch input", L"Windows didn't allow it.");
            return;
        }
        RefreshStatus(true, flow);
    }

    // The chosen webcam's name: the one given in AudioFlipper, or its own.
    std::wstring WebcamDisplayName() const {
        if (std::optional<std::wstring> nickname = settings_.WebcamNickname(settings_.webcamId)) {
            return *nickname;
        }
        return settings_.webcamName.empty() ? L"Webcam" : settings_.webcamName;
    }

    // Names the webcam in AudioFlipper. Windows has no way to rename a webcam, so this is
    // AudioFlipper's own name for it, shown on the widget and in the menu.
    void RenameWebcam(const Webcam& webcam) {
        std::optional<std::wstring> name = PromptForText(
            L"Rename webcam",
            L"Name to show for this webcam in AudioFlipper. Leave it empty to use its own name, \"" + webcam.name + L"\".",
            L"Rename", settings_.WebcamNickname(webcam.instanceId).value_or(webcam.name), true, true);
        if (!name) {
            return;
        }
        settings_.SetWebcamNickname(webcam.instanceId, *name == webcam.name ? L"" : *name);
        Save();
        RefreshWebcam();
    }

    // Shows the chosen webcam's state on the widget, or hides the webcam section.
    void RefreshWebcam() {
        std::optional<WebcamStatus> status;
        if (settings_.showWebcam && !settings_.webcamId.empty()) {
            if (std::optional<bool> enabled = WebcamEnabled(settings_.webcamId)) {
                status = WebcamStatus{WebcamDisplayName(), *enabled, webcamBusy_};
            }
        }
        if (status != content_.webcam) {
            content_.webcam = status;
            SendContent();
        }
    }

    static DWORD WINAPI WebcamThread(void* parameter) {
        auto request = (WebcamRequest*)parameter;
        HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
        request->result = SetWebcamEnabled(request->instanceId, request->enable, request->owner, request->stop);
        if (SUCCEEDED(com)) {
            CoUninitialize();
        }
        if (!PostMessageW(request->replyTo, kWebcamChangedMessage, 0, (LPARAM)request)) {
            delete request;
        }
        return 0;
    }

    void ToggleWebcam() {
        if (webcamBusy_ || settings_.webcamId.empty()) {
            return;
        }
        std::wstring name = WebcamDisplayName();
        std::optional<bool> enabled = WebcamEnabled(settings_.webcamId);
        if (!enabled) {
            popup_.ShowMessage(L"Webcam not found", name + L" isn't connected.");
            return;
        }
        webcamBusy_ = true;
        RefreshWebcam();
        // Windows only shows a UAC prompt up front for the foreground app (otherwise it just flashes
        // on the taskbar), and the widget never takes focus by itself.
        SetForegroundWindow(owner_.Handle());
        auto request = new WebcamRequest{messages_.Handle(), owner_.Handle(), stop_, settings_.webcamId, name, !*enabled};
        if (!workers_.Start(WebcamThread, request)) {
            delete request;
            webcamBusy_ = false;
            RefreshWebcam();
        }
    }

    void OnMessage(UINT message, WPARAM wParam, LPARAM lParam) {
        switch (message) {
            case TaskbarXaml::kAttachedMessage:
                SendContent();
                return;
            case TaskbarXaml::kClickMessage:
                OnWidgetClick((int)wParam, (TaskbarXaml::MouseButton)lParam);
                return;
            case TaskbarXaml::kWheelMessage:
                // Only over the sections: over the flyout's mute button, its own handler covers it.
                if (!settings_.scrollVolume || ((int)wParam != kOutputPart && (int)wParam != kInputPart)) {
                    return;
                }
                [[fallthrough]];
            case kFlyoutWheelMessage:
                if (std::optional<EDataFlow> flow = FlowOfPart((int)wParam)) {
                    ChangeVolume(*flow, (int)lParam * kVolumeStepPercent);
                }
                return;
            case TaskbarXaml::kMenuCommandMessage:
                if (auto menu = std::move(menu_)) {
                    menu->Run((int)wParam);
                }
                return;
            case TaskbarXaml::kChangeIconsMessage:
                WidgetIcons::OpenPicker(owner_.Handle());
                return;
            case TaskbarXaml::kChooseIconMessage:
                WidgetIcons::Choose(owner_.Handle(), wParam, lParam);
                return;
            case kVolumeMessage:
                if (std::optional<EDataFlow> flow = FlowOfPart((int)wParam)) {
                    audio_.SetDefaultVolume(*flow, std::clamp((float)lParam / 1000.0f, 0.0f, 1.0f));
                    RefreshSoon();
                }
                return;
            case kMixerMessage:
                if (wParam) {
                    RefreshApps();
                    SetTimer(messages_.Handle(), kMixerTimer, 500, nullptr);
                } else {
                    KillTimer(messages_.Handle(), kMixerTimer);
                }
                return;
            case kAppVolumeMessage:
            case kAppWheelMessage: {
                // Moving the slider unmutes the app once it's above 0; the wheel only when turning it
                // up, as for the device.
                int level = (int)(lParam & 0xFFFF);
                bool unmute = message == kAppVolumeMessage ? level > 0 : (lParam & kUnmuteFlag) != 0;
                if (audio_.SetAppVolume((DWORD)wParam, std::clamp(level / 1000.0f, 0.0f, 1.0f), unmute)) {
                    RefreshApps();  // To show it unmuted.
                }
                return;
            }
            case kAppMuteMessage:
                audio_.ToggleAppMute((DWORD)wParam);
                RefreshApps();
                return;
            case kVolumeDoneMessage:
                if (FlowOfPart((int)wParam) == eRender) {
                    Ding();
                }
                return;
        }
        if (message == kAudioChangedMessage) {
            audio_.ChangeHandled();
            RefreshSoon();
            return;
        }
        if (message != kWebcamChangedMessage) {
            return;
        }
        std::unique_ptr<WebcamRequest> request((WebcamRequest*)lParam);
        webcamBusy_ = false;
        RefreshWebcam();
        std::wstring change = (request->enable ? L"on " : L"off ") + request->name;
        if (request->result == WebcamChange::RestartNeeded) {
            popup_.ShowMessage(L"Restart to finish", L"Windows will finish turning " + change + L" after a restart.");
        } else if (request->result == WebcamChange::Failed) {
            popup_.ShowMessage(L"Couldn't turn " + change, L"Try it from Camera settings in the Webcam menu.");
        }
    }

    // The Output or Input submenu: showing it on the widget, the devices and their settings.
    void AddAudioMenu(Menu& menu, EDataFlow flow) {
        bool isOutput = flow == eRender;
        Menu& submenu = menu.AddSubmenu(isOutput ? L"Output" : L"Input");
        bool shown = isOutput ? settings_.showOutput : settings_.showInput;
        bool otherShown = isOutput ? settings_.showInput : settings_.showOutput;
        // The widget is the mod's only way in, so one of the two stays shown.
        submenu.Add(L"Show on taskbar", [this, isOutput, shown]() {
            (isOutput ? settings_.showOutput : settings_.showInput) = !shown;
            Save();
            RefreshStatus(false);  // Read the devices first so a newly shown section appears with its device straight away.
            SetSections(settings_.showOutput, settings_.showInput);
        }, shown, !shown || otherShown);
        submenu.AddSeparator();

        std::vector<AudioDevice> devices = audio_.ActiveDevices(flow);
        std::wstring currentId = audio_.DefaultDeviceId(flow);
        submenu.AddHeading(isOutput ? L"Output device" : L"Input device");
        if (devices.empty()) {
            submenu.AddHeading(isOutput ? L"No active outputs" : L"No active inputs");
        }
        for (const AudioDevice& device : devices) {
            std::wstring id = device.id;
            std::wstring label = settings_.IsExcluded(id) ? device.fullName + L"  (not in rotation)" : device.fullName;
            submenu.Add(label, [this, id, flow]() { SwitchTo(id, flow); }, id == currentId);
        }

        submenu.AddSeparator();
        Menu& rotation = submenu.AddSubmenu(L"Include in click rotation", !devices.empty());
        for (const AudioDevice& device : devices) {
            std::wstring id = device.id;
            bool included = !settings_.IsExcluded(id);
            rotation.Add(device.fullName, [this, id, included]() {
                settings_.SetExcluded(id, included);
                Save();
            }, included);
        }
        bool communications = settings_.SwitchesCommunications(flow);
        submenu.Add(L"Also switch communications device", [this, isOutput, communications]() {
            (isOutput ? settings_.switchCommunications : settings_.switchInputCommunications) = !communications;
            Save();
        }, communications);
        if (isOutput) {
            submenu.Add(L"Ding when changing volume", [this]() {
                settings_.volumeDing = !settings_.volumeDing;
                Save();
            }, settings_.volumeDing);
        }
        // One switch for both: the input's popup is for Icons only.
        submenu.Add(L"Show popup on change", [this]() {
            settings_.showPopup = !settings_.showPopup;
            Save();
        }, settings_.showPopup);

        submenu.AddSeparator();
        // The classic Sound control panel (Playback or Recording tab), where a device can be renamed via
        // right-click > Properties.
        submenu.Add(L"Rename devices…", [isOutput]() {
            Launch(SystemFolder() + L"\\control.exe", isOutput ? L"mmsys.cpl,,0" : L"mmsys.cpl,,1");
        });
        // The icon picker, which lists each device too.
        submenu.Add(L"Change device icons…", [this]() { WidgetIcons::OpenPicker(owner_.Handle()); });
        submenu.Add(L"Sound settings…", []() { OpenWithShell(L"ms-settings:sound"); });
    }

    void AddWebcamMenu(Menu& menu) {
        std::vector<Webcam> webcams = GetWebcams();
        Menu& submenu = menu.AddSubmenu(L"Webcam");
        submenu.Add(L"Show on taskbar", [this, webcams]() {
            settings_.showWebcam = !settings_.showWebcam;
            if (settings_.showWebcam && settings_.webcamId.empty() && !webcams.empty()) {
                settings_.webcamId = webcams[0].instanceId;
                settings_.webcamName = webcams[0].name;
            }
            Save();
            RefreshWebcam();
        }, settings_.showWebcam);
        submenu.AddSeparator();
        submenu.AddHeading(L"Webcam to control");
        if (webcams.empty()) {
            submenu.AddHeading(L"No webcams found");
        }
        for (const Webcam& webcam : webcams) {
            Webcam choice = webcam;
            std::optional<std::wstring> nickname = settings_.WebcamNickname(webcam.instanceId);
            std::wstring label = nickname ? *nickname + L" (" + webcam.name + L")" : webcam.name;
            submenu.Add(webcam.enabled ? label : label + L"  (off)", [this, choice]() {
                settings_.webcamId = choice.instanceId;
                settings_.webcamName = choice.name;
                settings_.showWebcam = true;
                Save();
                RefreshWebcam();
            }, webcam.instanceId == settings_.webcamId);
        }
        submenu.AddSeparator();
        for (const Webcam& webcam : webcams) {
            if (webcam.instanceId == settings_.webcamId) {
                Webcam selected = webcam;
                submenu.Add((webcam.enabled ? L"Turn off " : L"Turn on ") + WebcamDisplayName(), [this]() { ToggleWebcam(); }, false,
                            !webcamBusy_);
                submenu.Add(L"Rename…", [this, selected]() { RenameWebcam(selected); });
            }
        }
        submenu.Add(L"Camera settings…", []() { OpenWithShell(L"ms-settings:camera"); });
    }

    void ShowMenu() {
        menu_ = std::make_unique<Menu>();
        Menu& menu = *menu_;
        AddAudioMenu(menu, eRender);
        AddAudioMenu(menu, eCapture);
        AddWebcamMenu(menu);
        menu.AddSeparator();
        menu.Add(L"Icons only", [this]() {
            settings_.iconsOnly = !settings_.iconsOnly;
            Save();
            content_.iconsOnly = settings_.iconsOnly;
            SendContent();
        }, settings_.iconsOnly);
        Menu& sizes = menu.AddSubmenu(L"Icon size");
        for (size_t i = 0; i < std::size(kIconSizes); i++) {
            int size = kIconSizes[i];
            sizes.Add(kIconSizeNames[i], [this, size]() {
                settings_.iconSize = size;
                Save();
                content_.iconSize = size;
                SendContent();
            }, settings_.iconSize == size);
        }
        menu.Add(L"Show volume flyout on hover", [this]() {
            settings_.hoverFlyout = !settings_.hoverFlyout;
            Save();
            content_.hoverFlyout = settings_.hoverFlyout;
            SendContent();
        }, settings_.hoverFlyout);
        menu.Add(L"Change volume by scrolling", [this]() {
            settings_.scrollVolume = !settings_.scrollVolume;
            Save();
        }, settings_.scrollVolume);
        TaskbarXaml::g_bridge->Post([entries = menu.Entries()]() { TaskbarXaml::ShowMenu(entries); });
    }

    static constexpr std::wstring_view kDeviceIconPrefix = L"Device:";

    // The active outputs and inputs, which the icon picker shows in two groups of their own, so one
    // can have a glyph of its own instead of its kind's: two microphones, say.
    std::vector<WidgetIcons::MoreIcons> DeviceIcons() {
        std::vector<WidgetIcons::MoreIcons> groups;
        for (EDataFlow flow : {eRender, eCapture}) {
            WidgetIcons::MoreIcons& group = groups.emplace_back();
            group.heading = flow == eRender ? L"Taskbar Audio Flipper outputs" : L"Taskbar Audio Flipper inputs";
            std::vector<AudioDevice> devices = audio_.ActiveDevices(flow);
            for (const AudioDevice& device : devices) {
                AudioStatus kind;
                kind.device = device;
                wchar_t own = GlyphFor(flow, kind)[0];
                wchar_t chosen = settings_.DeviceGlyph(device.id);
                group.icons.push_back({std::wstring(kDeviceIconPrefix) + device.id, PickerName(device, devices), own, chosen ? chosen : own});
            }
            if (group.icons.size() > WidgetIcons::kMaxIcons) {
                Wh_Log(L"The icon picker shows %d of the %d %s", (int)WidgetIcons::kMaxIcons, (int)group.icons.size(),
                       flow == eRender ? L"outputs" : L"inputs");
            }
        }
        return groups;
    }

    // A device's name in the picker, whose tiles only have room for its first few letters: what tells
    // it apart first. That's its full name, which starts with its own ("Headset (USB Audio)"), unless
    // another device of the same direction has that name too ("Microphone"); then the audio
    // hardware's goes first ("Blue Yeti (Microphone)").
    static std::wstring PickerName(const AudioDevice& device, const std::vector<AudioDevice>& devices) {
        bool shared = std::count_if(devices.begin(), devices.end(), [&](const AudioDevice& other) { return EqualsIgnoreCase(other.name, device.name); }) > 1;
        return shared && !device.description.empty() ? device.description + L" (" + device.name + L")" : device.fullName;
    }

    // A glyph chosen in the icon picker for a single device, or its kind's back (0).
    bool SetDeviceIcon(std::wstring_view id, int glyph) {
        if (!id.starts_with(kDeviceIconPrefix)) {
            return false;
        }
        settings_.SetDeviceGlyph(std::wstring(id.substr(kDeviceIconPrefix.size())), glyph);
        Save();
        return true;
    }

    Settings settings_;
    AudioDevices audio_;
    MessageWindow messages_;
    OwnerWindow owner_;
    MessagePopup popup_;
    std::unique_ptr<Menu> menu_;  // The widget's menu, while it may be open.
    WidgetContent content_;       // What the widget shows.
    WorkerThreads workers_;
    HANDLE stop_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);  // Set when the mod is turned off.
    std::optional<AudioStatus> lastOutput_;
    std::optional<AudioStatus> lastInput_;
    bool hasRefreshed_ = false;
    bool volumeRefreshPending_ = false;
    bool webcamBusy_ = false;
};

UiThread g_uiThread;
std::atomic<bool> g_unloading{false};

// Explorer has made the taskbar again (after it crashed, say): the widget goes in the new one.
void OnTaskbarStarted(HWND taskbar) {
    if (!g_unloading) {
        TaskbarXaml::g_host->Forget();
        AttachWidget(taskbar);
    }
}

// The widget's icons that can be given other glyphs: kSpeakersIcon and the others.
const WidgetIcons::Icon kIcons[] = {
    {L"Speakers", L"Speakers", kGlyphSpeakers[0]},
    {L"Headphones", L"Headphones", kGlyphHeadphone[0]},
    {L"Headset", L"Headset", kGlyphHeadset[0]},
    {L"Display", L"Display", kGlyphTvMonitor[0]},
    {L"Microphone", L"Microphone", kGlyphMicrophone[0]},
    {L"MutedOutput", L"Muted output", kGlyphMute[0]},
    {L"MutedInput", L"Muted input", kGlyphMicOff[0]},
    {L"Webcam", L"Webcam", kGlyphVideo[0]},
};

void AttachToTaskbar() {
    if (HWND taskbar = OwnTaskbar()) {
        TaskbarXaml::RunOnWindowThread(taskbar, [taskbar]() { AttachWidget(taskbar); });
    }
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L">");
    if (!InTaskbarProcess()) {
        return FALSE;
    }
    // Windows 10's taskbar isn't XAML, and hasn't these.
    if (!TaskbarXaml::HookTaskbarDll()) {
        Wh_Log(L"Couldn't find the taskbar's functions");
        return FALSE;
    }
    TaskbarXaml::g_onTaskbarStarted = OnTaskbarStarted;
    WidgetIcons::Load(L"Taskbar Audio Flipper", kWidgetOrder, kIcons);
    return g_uiThread.Start([]() -> std::shared_ptr<void> {
        auto app = std::make_shared<AfApp>();
        if (!app->Start()) {
            Wh_Log(L"Couldn't start");
            return nullptr;
        }
        return app;
    });
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    AttachToTaskbar();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    AttachToTaskbar();  // In the position chosen.
}

void Wh_ModUninit() {
    Wh_Log(L">");
    g_unloading = true;
    g_uiThread.Stop();
    TaskbarXaml::g_bridge->Drain();
    if (HWND taskbar = OwnTaskbar()) {
        // Lets go of the widget's XAML on the taskbar's thread. Without a taskbar it's kept, as it
        // can't be let go of anywhere else (see TaskbarXaml::g_bridge).
        TaskbarXaml::RunOnWindowThread(taskbar, []() {
            TaskbarXaml::g_host->Detach();
            TaskbarXaml::g_menuClicks.reset();
            TaskbarXaml::g_iconPicker.reset();
            TaskbarXaml::g_host.reset();
            g_view.reset();
            TaskbarXaml::g_bridge.reset();
        });
    }
}
