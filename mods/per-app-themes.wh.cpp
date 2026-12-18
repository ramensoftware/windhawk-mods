// ==WindhawkMod==
// @id              per-app-themes
// @name            Per-App Themes
// @description     Individual look for every app: corner radius, light or dark theme, title bar with its own color, and a matching taskbar while the app is focused
// @version         1.0.0
// @author          TomberWolf
// @github          https://github.com/TomberWolf
// @include         explorer.exe
// @license         MIT
// @architecture    x86-64
// @compilerOptions -luser32 -lgdi32 -ldwmapi -ladvapi32 -lshell32 -lole32 -loleaut32 -lruntimeobject -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Per-App Themes
The look of apps can be customized individually: corner radius, theme of the
app (dark / light), title bar including its own color, and, matching that, the
taskbar as soon as the app is in focus.

All settings are in the mod's own window, with rules for single apps and global
defaults. The window opens by itself the first time. After that, press
Win+Ctrl+Alt+S to open it, a shortcut which can be changed in the settings
here in Windhawk. Win+Ctrl+Alt+R adds the window under the mouse pointer as a
new app, which can be changed in the settings window.

|![App Settings](https://raw.githubusercontent.com/TomberWolf/assets/windhawk-mods/per-app-themes/settings-app.png  "App Settings") | ![Taskbar Change On Click](https://raw.githubusercontent.com/TomberWolf/assets/refs/heads/main/windhawk-mods/per-app-themes/animation-taskbar-change.gif  "Taskbar Change On Click") |
|--|--|

* "Inherit" (apps only) uses the global value. The taskbar theme is set per app
  only.
* "Default" means the mod does not touch this property.
* An app is matched by its executable name or its window class.
* The taskbar theme is a system-wide Windows setting ("Windows mode") and
  follows the focused window, on all monitors. Optionally it only changes while
  the app is maximized or in full screen, for example for video players.
* Apps drawing their own title bar may ignore title bar, color and backdrop.
* The appearance of elevated (administrator) windows can't be changed.
* Window attributes are reset when the mod is disabled.
* The taskbar theme is written to the registry, because Windows offers no other
  way. It is restored when the app loses the focus, when the mod is disabled and
  when you sign out. After a crash it is restored the next time the mod runs.

Requires Windows 11 (22H2 or later for the backdrop effect).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- openShortcut: Win+Ctrl+Alt+S
  $name: Shortcut to open the settings window
  $description: >-
    Everything else is set in the mod's own settings window, which opens by
    itself on the first start. Use this shortcut to open it again. Format: Ctrl,
    Alt, Shift and/or Win plus one key, joined by +, for example Win+Ctrl+Alt+S
    or Ctrl+Shift+F9.
*/
// ==/WindhawkModSettings==

// Inspired by Mica For Everyone (https://github.com/MicaForEveryone/MicaForEveryone).

#undef GetCurrentTime

#include <unknwn.h>
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

#include <windows.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#include <dwmapi.h>
#include <objbase.h>
#include <propsys.h>
#include <sddl.h>
#include <shellapi.h>

#include <algorithm>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

constexpr DWORD kAttrDark = 20;
constexpr DWORD kAttrCorner = 33;
constexpr DWORD kAttrCaption = 35;
constexpr DWORD kAttrText = 36;
constexpr DWORD kAttrBackdrop = 38;
constexpr DWORD kColorDefault = 0xFFFFFFFF;

constexpr PCWSTR kPersonalize =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

enum { kTitleBar, kBackdrop, kCorners, kTaskbar, kFields };
const std::vector<PCWSTR> kOptions[kFields] = {
    {L"Default", L"System", L"Light", L"Dark"},
    {L"Default", L"None", L"Mica", L"Acrylic", L"Mica Alt"},
    {L"Default", L"Square", L"Rounded", L"Rounded small"},
    {L"Default", L"Light", L"Dark"}};

// values: index into kOptions, -1 = inherit. color: "#RRGGBB", "none" or ""
// (inherit).
struct Rule {
    std::wstring match;
    int values[kFields] = {-1, -1, -1, -1};
    std::wstring color;
    int maxOnly = -1;  // Taskbar theme only while maximized: -1 inherit, 0, 1.
};

// All of this state is only used on the worker thread.
Rule g_global = {L"*", {0, 0, 0, 0}, L"none", 0};
std::vector<Rule> g_rules;
int g_taskbarDelay;
DWORD g_hotkey, g_openHotkey;
bool g_shortcutTaken[2];  // Add, open: already used by another app.
std::map<HWND, std::map<DWORD, DWORD>> g_originals;
UINT_PTR g_timer;

HWND g_control;   // Hidden window for the tray icon, hotkey and commands.
HWND g_window;    // Settings window.
int g_page = -1;  // -1 = Global, otherwise a rule index.

HANDLE g_thread;
HANDLE g_ready;

constexpr UINT kReloadMessage = WM_APP + 1;
constexpr UINT kRebuildMessage = WM_APP + 2;
constexpr UINT kReloadMessageNoShow = WM_APP + 3;
constexpr UINT kOpenMessage = WM_APP + 4;
constexpr UINT kRecordedMessage = WM_APP + 5;

////////////////////////////////////////////////////////////////////////////////
// Shortcut recorder

HHOOK g_keyHook;
PCWSTR g_recording;  // Storage name of the shortcut being recorded.
UINT g_recordMods;

// Stored as modifiers in the high word and the key in the low word.
DWORD ReadShortcut(PCWSTR name, DWORD fallback) {
    return Wh_GetIntValue(name, fallback);
}

const DWORD kDefaultAddKey = MAKELONG(L'R', MOD_WIN | MOD_CONTROL | MOD_ALT);

std::wstring ShortcutText(DWORD value, PCWSTR off) {
    if (!LOWORD(value)) return off;
    std::wstring text;
    UINT mods = HIWORD(value);
    if (mods & MOD_WIN) text += L"Win + ";
    if (mods & MOD_CONTROL) text += L"Ctrl + ";
    if (mods & MOD_ALT) text += L"Alt + ";
    if (mods & MOD_SHIFT) text += L"Shift + ";
    UINT key = LOWORD(value);
    LONG scan = MapVirtualKeyW(key, MAPVK_VK_TO_VSC) << 16;
    if (key >= VK_PRIOR && key <= VK_DELETE) scan |= 1 << 24;  // Extended.
    WCHAR name[32] = L"";
    GetKeyNameTextW(scan, name, ARRAYSIZE(name));
    return text + (*name ? std::wstring(name) : std::to_wstring(key));
}

void StopRecording() {
    if (g_keyHook) UnhookWindowsHookEx(g_keyHook);
    g_keyHook = nullptr;
    g_recording = nullptr;
}

// Swallows all keys while recording, so that Windows shortcuts can be recorded
// too. The window stops the recording when it loses the focus.
LRESULT CALLBACK KeyboardProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code != HC_ACTION || !g_recording) {
        return CallNextHookEx(nullptr, code, wParam, lParam);
    }
    DWORD key = ((KBDLLHOOKSTRUCT*)lParam)->vkCode;
    bool down = wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN;
    UINT mod = key == VK_LWIN || key == VK_RWIN               ? MOD_WIN
               : key == VK_LCONTROL || key == VK_RCONTROL     ? MOD_CONTROL
               : key == VK_LMENU || key == VK_RMENU           ? MOD_ALT
               : key == VK_LSHIFT || key == VK_RSHIFT         ? MOD_SHIFT
                                                              : 0;
    if (mod) {
        g_recordMods = down ? g_recordMods | mod : g_recordMods & ~mod;
    } else if (down) {
        // Shift alone isn't enough, it would take over normal typing.
        bool usable = g_recordMods & (MOD_WIN | MOD_CONTROL | MOD_ALT);
        if (key == VK_ESCAPE || key == VK_BACK || usable) {
            // The value is stored by the control window, the hook has to be
            // fast. -1 means that nothing is stored.
            WPARAM value = key == VK_ESCAPE ? (WPARAM)-1
                           : key == VK_BACK ? 0
                                            : MAKELONG(key, g_recordMods);
            PostMessageW(g_control, kRecordedMessage, value,
                         (LPARAM)g_recording);
            g_recording = nullptr;  // Unhooked by the message.
        }
    }
    return 1;
}

////////////////////////////////////////////////////////////////////////////////
// Storage

std::wstring RuleToString(const Rule& r) {
    std::wstring s = r.match;
    for (int v : r.values) s += L'\t' + std::to_wstring(v);
    return s + L'\t' + r.color + L'\t' + std::to_wstring(r.maxOnly);
}

bool RuleFromString(const std::wstring& s, Rule* r) {
    std::vector<std::wstring> parts(1);
    for (wchar_t c : s) {
        if (c == L'\t') parts.emplace_back();
        else parts.back() += c;
    }
    if (parts.size() != kFields + 3 || parts[0].empty()) return false;
    r->match = parts[0];
    for (int i = 0; i < kFields; i++) {
        int v = _wtoi(parts[i + 1].c_str());
        r->values[i] = v >= -1 && v < (int)kOptions[i].size() ? v : -1;
    }
    r->color = parts[kFields + 1];
    r->maxOnly = _wtoi(parts[kFields + 2].c_str());
    if (r->maxOnly < -1 || r->maxOnly > 1) r->maxOnly = -1;
    return true;
}

std::wstring ReadValue(const std::wstring& name) {
    WCHAR buffer[512] = L"";
    Wh_GetStringValue(name.c_str(), buffer, ARRAYSIZE(buffer));
    return buffer;
}

void LoadRules() {
    Rule rule;
    if (RuleFromString(ReadValue(L"global"), &rule)) g_global = rule;
    g_global.values[kTaskbar] = 0;  // Defined by Windows, set per app only.
    g_global.maxOnly = 0;
    int count = Wh_GetIntValue(L"ruleCount", 0);
    for (int i = 0; i < count; i++) {
        if (RuleFromString(ReadValue(L"rule" + std::to_wstring(i)), &rule)) {
            g_rules.push_back(rule);
        }
    }
}

void SaveRules() {
    Wh_SetStringValue(L"global", RuleToString(g_global).c_str());
    int old = Wh_GetIntValue(L"ruleCount", 0);
    int count = (int)g_rules.size();
    for (int i = 0; i < count; i++) {
        Wh_SetStringValue((L"rule" + std::to_wstring(i)).c_str(),
                          RuleToString(g_rules[i]).c_str());
    }
    for (int i = count; i < old; i++) {
        Wh_DeleteValue((L"rule" + std::to_wstring(i)).c_str());
    }
    Wh_SetIntValue(L"ruleCount", count);
}

std::wstring TrimAndLower(const std::wstring& text) {
    size_t begin = text.find_first_not_of(L" \t");
    if (begin == std::wstring::npos)
        return L"";
    size_t end = text.find_last_not_of(L" \t");

    std::wstring result = text.substr(begin, end - begin + 1);
    for (auto& c : result) {
        c = (WCHAR)towlower(c);
    }
    return result;
}

// |name| must already be trimmed and lower-case. Returns 0 if unknown.
UINT VirtualKeyFromName(const std::wstring& name) {
    if (name.size() == 1) {
        WCHAR c = name[0];
        if (c >= L'a' && c <= L'z')
            return (UINT)(c - L'a' + L'A');
        if (c >= L'0' && c <= L'9')
            return (UINT)c;
        return 0;
    }

    if (name[0] == L'f' && name.size() <= 3) {
        int number = 0;
        bool allDigits = true;
        for (size_t i = 1; i < name.size(); i++) {
            if (name[i] < L'0' || name[i] > L'9') {
                allDigits = false;
                break;
            }
            number = number * 10 + (name[i] - L'0');
        }
        if (allDigits && number >= 1 && number <= 24) {
            return VK_F1 + (UINT)(number - 1);
        }
    }

    static const struct {
        const WCHAR* name;
        UINT vk;
    } kNamedKeys[] = {
        // clang-format off
        {L"space", VK_SPACE},
        {L"tab", VK_TAB},
        {L"enter", VK_RETURN},
        {L"return", VK_RETURN},
        {L"backspace", VK_BACK},
        {L"esc", VK_ESCAPE},
        {L"escape", VK_ESCAPE},
        {L"insert", VK_INSERT},
        {L"ins", VK_INSERT},
        {L"delete", VK_DELETE},
        {L"del", VK_DELETE},
        {L"home", VK_HOME},
        {L"end", VK_END},
        {L"pageup", VK_PRIOR},
        {L"pgup", VK_PRIOR},
        {L"pagedown", VK_NEXT},
        {L"pgdn", VK_NEXT},
        {L"up", VK_UP},
        {L"down", VK_DOWN},
        {L"left", VK_LEFT},
        {L"right", VK_RIGHT},
        {L"pause", VK_PAUSE},
        {L"scrolllock", VK_SCROLL},
        {L"printscreen", VK_SNAPSHOT},
        {L"prtsc", VK_SNAPSHOT},
        // clang-format on
    };
    for (const auto& entry : kNamedKeys) {
        if (name == entry.name)
            return entry.vk;
    }

    return 0;
}

// A hotkey without modifiers takes that key away from every other app, so
// it's only allowed for keys that are rarely typed.
bool IsAllowedWithoutModifier(UINT vk) {
    return (vk >= VK_F13 && vk <= VK_F24) || vk == VK_PAUSE || vk == VK_SCROLL;
}

// Parses text such as "Win+Ctrl+Alt+B". Requires exactly one non-modifier key
// and at least one modifier (unless the key is allowed without one).
bool ParseHotkey(const std::wstring& text, UINT& modifiers, UINT& vk) {
    modifiers = 0;
    vk = 0;

    size_t start = 0;
    while (true) {
        size_t plus = text.find(L'+', start);
        std::wstring token = TrimAndLower(
            text.substr(start, plus == std::wstring::npos ? std::wstring::npos
                                                          : plus - start));

        if (token == L"ctrl" || token == L"control") {
            modifiers |= MOD_CONTROL;
        } else if (token == L"alt") {
            modifiers |= MOD_ALT;
        } else if (token == L"shift") {
            modifiers |= MOD_SHIFT;
        } else if (token == L"win" || token == L"windows") {
            modifiers |= MOD_WIN;
        } else {
            UINT key = token.empty() ? 0 : VirtualKeyFromName(token);
            if (!key || vk)
                return false;
            vk = key;
        }

        if (plus == std::wstring::npos)
            break;
        start = plus + 1;
    }

    return vk != 0 && (modifiers != 0 || IsAllowedWithoutModifier(vk));
}

void LoadSettings() {
    // The shortcut which opens the window lives in the Windhawk settings, as a
    // broken one could not be repaired in the window itself.
    PCWSTR text = Wh_GetStringSetting(L"openShortcut");
    UINT modifiers = 0, key = 0;
    if (!ParseHotkey(text, modifiers, key)) {
        Wh_Log(L"Invalid shortcut \"%s\", using Win+Ctrl+Alt+S", text);
        modifiers = MOD_WIN | MOD_CONTROL | MOD_ALT;
        key = L'S';
    }
    Wh_FreeStringSetting(text);
    g_openHotkey = MAKELONG(key, modifiers);
    g_hotkey = ReadShortcut(L"addKey", kDefaultAddKey);
    g_taskbarDelay = Wh_GetIntValue(L"taskbarDelay", 300);
}

////////////////////////////////////////////////////////////////////////////////
// Engine

std::wstring ProcessName(DWORD pid) {
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return L"";
    WCHAR path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    BOOL ok = QueryFullProcessImageNameW(process, 0, path, &size);
    CloseHandle(process);
    if (!ok) return L"";
    PCWSTR slash = wcsrchr(path, L'\\');
    return slash ? slash + 1 : path;
}

// Store apps are hosted by ApplicationFrameHost.exe, find the real process.
std::wstring WindowProcessName(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    std::wstring name = ProcessName(pid);
    if (_wcsicmp(name.c_str(), L"ApplicationFrameHost.exe") == 0) {
        HWND core = FindWindowExW(hwnd, nullptr, L"Windows.UI.Core.CoreWindow",
                                  nullptr);
        DWORD corePid = 0;
        if (core && GetWindowThreadProcessId(core, &corePid)) {
            name = ProcessName(corePid);
        }
    }
    return name;
}

std::wstring ClassName(HWND hwnd) {
    WCHAR name[256] = L"";
    GetClassNameW(hwnd, name, ARRAYSIZE(name));
    return name;
}

Rule EffectiveStyle(HWND hwnd) {
    std::wstring exe = WindowProcessName(hwnd);
    std::wstring cls = ClassName(hwnd);
    for (const Rule& rule : g_rules) {
        PCWSTR m = rule.match.c_str();
        if (_wcsicmp(m, exe.c_str()) != 0 && _wcsicmp(m, cls.c_str()) != 0 &&
            _wcsicmp((rule.match + L".exe").c_str(), exe.c_str()) != 0) {
            continue;
        }
        Rule s = rule;
        for (int i = 0; i < kFields; i++) {
            if (s.values[i] < 0) s.values[i] = g_global.values[i];
        }
        if (s.color.empty()) s.color = g_global.color;
        if (s.maxOnly < 0) s.maxOnly = g_global.maxOnly;
        return s;
    }
    return g_global;
}

DWORD ReadTheme(PCWSTR name) {
    DWORD value = 1;
    DWORD size = sizeof(value);
    RegGetValueW(HKEY_CURRENT_USER, kPersonalize, name, RRF_RT_REG_DWORD,
                 nullptr, &value, &size);
    return value;
}

// Sets an attribute and remembers the previous value. A null value restores it.
void SetAttr(HWND hwnd, DWORD attr, const DWORD* value, DWORD fallback) {
    auto& saved = g_originals[hwnd];
    auto it = saved.find(attr);
    if (!value) {
        if (it != saved.end()) {
            DwmSetWindowAttribute(hwnd, attr, &it->second, sizeof(DWORD));
            saved.erase(it);
        }
        return;
    }
    if (it == saved.end()) {
        DWORD original = fallback;
        if (FAILED(DwmGetWindowAttribute(hwnd, attr, &original,
                                         sizeof(original)))) {
            original = fallback;
        }
        saved[attr] = original;
    }
    HRESULT hr = DwmSetWindowAttribute(hwnd, attr, value, sizeof(DWORD));
    if (FAILED(hr)) {
        Wh_Log(L"Attribute %u failed for %p: 0x%08X", attr, hwnd, hr);
    }
}

bool ParseColor(const std::wstring& text, COLORREF* color) {
    if (text.size() != 7 || text[0] != L'#') return false;
    wchar_t* end = nullptr;
    unsigned long rgb = wcstoul(text.c_str() + 1, &end, 16);
    if (*end) return false;
    *color = RGB((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
    return true;
}

bool IsStylable(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId() || !IsWindowVisible(hwnd) ||
        GetAncestor(hwnd, GA_ROOT) != hwnd) {
        return false;
    }
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((style & WS_CHILD) || (exStyle & WS_EX_TOOLWINDOW)) return false;
    return (style & WS_CAPTION) == WS_CAPTION || (style & WS_THICKFRAME);
}

void ApplyWindow(HWND hwnd) {
    if (!IsStylable(hwnd)) return;
    Rule s = EffectiveStyle(hwnd);

    int t = s.values[kTitleBar];
    DWORD dark = t == 3 || (t == 1 && !ReadTheme(L"AppsUseLightTheme"));
    SetAttr(hwnd, kAttrDark, t ? &dark : nullptr, 0);

    // The option indexes match the DWM values.
    DWORD corner = s.values[kCorners];
    SetAttr(hwnd, kAttrCorner, corner ? &corner : nullptr, 0);
    DWORD backdrop = s.values[kBackdrop];
    SetAttr(hwnd, kAttrBackdrop, backdrop ? &backdrop : nullptr, 0);

    COLORREF color = 0;
    bool hasColor = ParseColor(s.color, &color);
    int luma = (GetRValue(color) * 299 + GetGValue(color) * 587 +
                GetBValue(color) * 114) / 1000;
    COLORREF text = luma > 140 ? RGB(0, 0, 0) : RGB(255, 255, 255);
    SetAttr(hwnd, kAttrCaption, hasColor ? &color : nullptr, kColorDefault);
    SetAttr(hwnd, kAttrText, hasColor ? &text : nullptr, kColorDefault);
}

// The saved values are stored per user, as the storage of a mod is shared by all
// sessions on the machine.
std::wstring StorageName(PCWSTR base) {
    static std::wstring sid;
    if (sid.empty()) {
        HANDLE token = nullptr;
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
            BYTE buffer[256];
            DWORD size = sizeof(buffer);
            PWSTR text = nullptr;
            if (GetTokenInformation(token, TokenUser, buffer, size, &size) &&
                ConvertSidToStringSidW(((TOKEN_USER*)buffer)->User.Sid,
                                       &text)) {
                sid = text;
                LocalFree(text);
            }
            CloseHandle(token);
        }
        if (sid.empty()) sid = L"user";
    }
    return std::wstring(base) + L"_" + sid;
}

enum BroadcastMode { kNoBroadcast, kAsyncBroadcast, kSyncBroadcast };

void Broadcast() {
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
                        (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG, 200,
                        nullptr);
}

DWORD WINAPI BroadcastThread(void*) {
    Broadcast();
    return 0;
}

// Slow windows must not block the settings window, so this runs on a thread.
void WriteTaskbarTheme(DWORD light, BroadcastMode mode) {
    if (ReadTheme(L"SystemUsesLightTheme") == light) return;
    RegSetKeyValueW(HKEY_CURRENT_USER, kPersonalize, L"SystemUsesLightTheme",
                    REG_DWORD, &light, sizeof(light));
    if (mode == kSyncBroadcast) {
        Broadcast();
    } else if (mode == kAsyncBroadcast) {
        if (HANDLE thread = CreateThread(nullptr, 0, BroadcastThread, nullptr, 0,
                                         nullptr)) {
            CloseHandle(thread);
        }
    }
}

// The original value is stored persistently, so that it survives a crash. It is
// only written back if nothing else has changed the value in the meantime.
void RestoreTaskbar(BroadcastMode mode = kAsyncBroadcast) {
    std::wstring original = StorageName(L"originalTheme");
    std::wstring applied = StorageName(L"appliedTheme");
    int value = Wh_GetIntValue(original.c_str(), -1);
    if (value < 0) return;
    int ours = Wh_GetIntValue(applied.c_str(), -1);
    if (ours < 0 || (int)ReadTheme(L"SystemUsesLightTheme") == ours) {
        WriteTaskbarTheme(value, mode);
    }
    Wh_DeleteValue(original.c_str());
    Wh_DeleteValue(applied.c_str());
}

bool IsMaximizedOrFullscreen(HWND hwnd) {
    if (IsZoomed(hwnd)) return true;
    // Borderless full screen windows aren't maximized, they cover the monitor.
    RECT rect;
    MONITORINFO info = {sizeof(info)};
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (!GetWindowRect(hwnd, &rect) || !GetMonitorInfoW(monitor, &info)) {
        return false;
    }
    return rect.left <= info.rcMonitor.left && rect.top <= info.rcMonitor.top &&
           rect.right >= info.rcMonitor.right &&
           rect.bottom >= info.rcMonitor.bottom;
}

HWND g_watchedWindow;  // Focused window whose size decides the taskbar.
bool g_watchedMaximized;
HWINEVENTHOOK g_locationHook;

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject,
                           LONG idChild, DWORD, DWORD);

// Location events are frequent, so they are only listened to for this window.
void WatchWindow(HWND hwnd) {
    if (hwnd == g_watchedWindow && (g_locationHook || !hwnd)) return;
    if (g_locationHook) UnhookWinEvent(g_locationHook);
    g_locationHook = nullptr;
    g_watchedWindow = hwnd;
    if (!hwnd) return;
    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
    g_locationHook =
        SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE,
                        nullptr, WinEventProc, pid, tid, WINEVENT_OUTOFCONTEXT);
}

void UpdateTaskbar() {
    HWND hwnd = GetForegroundWindow();
    if (!hwnd) return;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId()) return;

    // Keep the current theme while the shell's own UI has the focus.
    std::wstring cls = ClassName(hwnd);
    std::wstring exe = WindowProcessName(hwnd);
    for (PCWSTR shell : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
                         L"XamlExplorerHostIslandWindow",
                         L"TopLevelWindowForOverflowXamlIsland",
                         L"ForegroundStaging"}) {
        if (cls == shell) return;
    }
    for (PCWSTR shell : {L"StartMenuExperienceHost.exe", L"SearchHost.exe",
                         L"ShellExperienceHost.exe", L"ShellHost.exe"}) {
        if (_wcsicmp(exe.c_str(), shell) == 0) return;
    }

    Rule style = EffectiveStyle(hwnd);
    int theme = style.values[kTaskbar];
    WatchWindow(theme && style.maxOnly == 1 ? hwnd : nullptr);
    if (g_watchedWindow) {
        g_watchedMaximized = IsMaximizedOrFullscreen(hwnd);
        if (!g_watchedMaximized) theme = 0;
    }
    if (!theme) {
        RestoreTaskbar();
        return;
    }
    std::wstring original = StorageName(L"originalTheme");
    if (Wh_GetIntValue(original.c_str(), -1) < 0) {
        Wh_SetIntValue(original.c_str(), ReadTheme(L"SystemUsesLightTheme"));
    }
    Wh_SetIntValue(StorageName(L"appliedTheme").c_str(), theme == 1);
    WriteTaskbarTheme(theme == 1, kAsyncBroadcast);
}

// A timer callback also works while a menu or dialog runs its own loop.
void CALLBACK TaskbarTimer(HWND, UINT, UINT_PTR id, DWORD) {
    KillTimer(nullptr, id);
    g_timer = 0;
    UpdateTaskbar();
}

void ScheduleTaskbar() {
    if (g_timer) KillTimer(nullptr, g_timer);
    g_timer = SetTimer(nullptr, 0, g_taskbarDelay, TaskbarTimer);
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                           LONG idObject, LONG idChild, DWORD, DWORD) {
    if (!hwnd || idObject != OBJID_WINDOW || idChild != CHILDID_SELF) return;
    if (event == EVENT_OBJECT_LOCATIONCHANGE) {
        if (hwnd == g_watchedWindow &&
            IsMaximizedOrFullscreen(hwnd) != g_watchedMaximized) {
            ScheduleTaskbar();
        }
        return;
    }
    if (event == EVENT_OBJECT_DESTROY) {
        g_originals.erase(hwnd);
        return;
    }
    ApplyWindow(hwnd);
    if (event == EVENT_SYSTEM_FOREGROUND) ScheduleTaskbar();
}

BOOL CALLBACK EnumApplyProc(HWND hwnd, LPARAM) {
    ApplyWindow(hwnd);
    return TRUE;
}

void ApplyAll() {
    EnumWindows(EnumApplyProc, 0);
    ScheduleTaskbar();
}

void RestoreAll() {
    for (const auto& [hwnd, attrs] : g_originals) {
        for (const auto& [attr, value] : attrs) {
            DwmSetWindowAttribute(hwnd, attr, &value, sizeof(value));
        }
    }
    g_originals.clear();
    RestoreTaskbar(kSyncBroadcast);
}

void Commit() {
    SaveRules();
    ApplyAll();
}


// Settings window (XAML Islands). The window layout follows the settings window
// of the Taskbar Fluent Media Player mod by Salyts and GR0UD (MIT).

namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxs = winrt::Windows::UI::Xaml::Shapes;
namespace wuxh = winrt::Windows::UI::Xaml::Hosting;
using winrt::Windows::UI::Color;

// Every text in English, German, French, Spanish and Italian.
enum Str {
    sGlobal, sApps, sAppearance, sShortcuts, sRules, sWindow, sGlobalInfo,
    sAppsInfo, sYourApps, sNoApps, sAddApp, sPick, sPickInfo, sPicking,
    sRunning, sRunningInfo, sManual, sManualInfo, sProgram, sMatch, sMatchInfo,
    sLook, sTitleBar, sTitleBarInfo, sColor, sColorInfo, sBackdrop,
    sBackdropInfo, sCorners, sCornersInfo, sTaskbarHead, sTaskbar, sTaskbarInfo, sMaxOnly, sMaxOnlyInfo,
    sRemove, sInherit, sDefault, sSystem, sLight, sDark, sNone, sSquare,
    sRounded, sSmall, sCustom, sTheme, sMaterial, sSolid, sLanguage,
    sOpenKey, sAddKey, sKeyInfo, sOpenInfo, sOff, sPress, sBehavior, sDelay, sDelayInfo, sAdd, sInUse, sAcrylic, sRecordHelp, sCount
};

struct Tr {
    PCWSTR text[5];
};
constexpr Tr kStrings[sCount] = {
    {L"Global", L"Global", L"Global", L"Global", L"Globale"},
    {L"Apps", L"Apps", L"Applications", L"Aplicaciones", L"App"},
    {L"Appearance", L"Darstellung", L"Apparence", L"Apariencia", L"Aspetto"},
    {L"Shortcuts", L"Tastenkürzel", L"Raccourcis", L"Atajos", L"Scorciatoie"},
    {L"Rules", L"Regeln", L"Règles", L"Reglas", L"Regole"},
    {L"Settings window", L"Konfigurationsfenster", L"Fenêtre de configuration", L"Ventana de configuración", L"Finestra di configurazione"},
    {L"Applies to every app without its own value.", L"Gilt für jede App ohne eigenen Wert.", L"S’applique à toute application sans valeur propre.", L"Se aplica a toda aplicación sin valor propio.", L"Vale per ogni app senza un valore proprio."},
    {L"Apps with their own settings.", L"Apps mit eigenen Einstellungen.", L"Applications avec leurs propres réglages.", L"Aplicaciones con ajustes propios.", L"App con impostazioni proprie."},
    {L"Your apps", L"Deine Apps", L"Vos applications", L"Tus aplicaciones", L"Le tue app"},
    {L"No app added yet.", L"Noch keine App hinzugefügt.", L"Aucune application ajoutée.", L"Aún no hay aplicaciones.", L"Nessuna app aggiunta."},
    {L"Add app", L"App hinzufügen", L"Ajouter une application", L"Añadir aplicación", L"Aggiungi app"},
    {L"Pick a window", L"Fenster auswählen", L"Choisir une fenêtre", L"Elegir una ventana", L"Scegli una finestra"},
    {L"Hold the button, release over the window.", L"Maustaste halten, über dem Fenster loslassen.", L"Maintenez le bouton, relâchez sur la fenêtre.", L"Mantén el botón y suelta sobre la ventana.", L"Tieni premuto e rilascia sulla finestra."},
    {L"Release over the target window …", L"Über dem Zielfenster loslassen …", L"Relâchez sur la fenêtre cible …", L"Suelta sobre la ventana …", L"Rilascia sulla finestra …"},
    {L"Running apps", L"Laufende Apps", L"Applications ouvertes", L"Aplicaciones abiertas", L"App in esecuzione"},
    {L"Choose from the open windows.", L"Aus den offenen Fenstern wählen.", L"Choisir parmi les fenêtres ouvertes.", L"Elegir entre las ventanas abiertas.", L"Scegli tra le finestre aperte."},
    {L"Enter manually", L"Manuell eingeben", L"Saisir manuellement", L"Introducir a mano", L"Inserisci a mano"},
    {L"Executable or window class.", L"Programmdatei oder Fensterklasse.", L"Exécutable ou classe de fenêtre.", L"Ejecutable o clase de ventana.", L"Eseguibile o classe di finestra."},
    {L"Program", L"Programm", L"Programme", L"Programa", L"Programma"},
    {L"Match", L"Zuordnung", L"Correspondance", L"Coincidencia", L"Corrispondenza"},
    {L"Executable name or window class", L"Name der Programmdatei oder Fensterklasse", L"Nom de l’exécutable ou classe de fenêtre", L"Nombre del ejecutable o clase de ventana", L"Nome dell’eseguibile o classe di finestra"},
    {L"Window", L"Fenster", L"Fenêtre", L"Ventana", L"Finestra"},
    {L"Title bar", L"Titelleiste", L"Barre de titre", L"Barra de título", L"Barra del titolo"},
    {L"Display mode of the title bar", L"Anzeigemodus der Titelleiste", L"Mode d’affichage de la barre de titre", L"Modo de visualización de la barra de título", L"Modalità di visualizzazione della barra del titolo"},
    {L"Title bar color", L"Titelleistenfarbe", L"Couleur de la barre de titre", L"Color de la barra de título", L"Colore della barra del titolo"},
    {L"Custom color for the title bar", L"Benutzerdefinierte Farbe für die Titelleiste", L"Couleur personnalisée pour la barre de titre", L"Color personalizado para la barra de título", L"Colore personalizzato per la barra del titolo"},
    {L"Transparency effect", L"Transparenzeffekt", L"Effet de transparence", L"Efecto de transparencia", L"Effetto di trasparenza"},
    {L"Transparency effect of the window surface", L"Transparenzeffekt der Fensterfläche", L"Effet de transparence de la surface de la fenêtre", L"Efecto de transparencia de la superficie de la ventana", L"Effetto di trasparenza della superficie della finestra"},
    {L"Corners", L"Ecken", L"Coins", L"Esquinas", L"Angoli"},
    {L"Appearance of the window corners", L"Erscheinungsbild der Fensterecken", L"Apparence des coins de la fenêtre", L"Aspecto de las esquinas de la ventana", L"Aspetto degli angoli della finestra"},
    {L"Taskbar", L"Taskleiste", L"Barre des tâches", L"Barra de tareas", L"Barra delle applicazioni"},
    {L"Mode", L"Modus", L"Mode", L"Modo", L"Modalità"},
    {L"Follows the focused window", L"Folgt dem Fenster im Fokus", L"Suit la fenêtre active", L"Sigue a la ventana activa", L"Segue la finestra attiva"},
    {L"Only when maximized", L"Nur wenn maximiert", L"Uniquement si agrandie", L"Solo si está maximizada", L"Solo se ingrandita"},
    {L"Maximized and full screen windows", L"Maximierte und Vollbildfenster", L"Fenêtres agrandies et en plein écran", L"Ventanas maximizadas y a pantalla completa", L"Finestre ingrandite e a schermo intero"},
    {L"Remove app", L"App entfernen", L"Supprimer l’application", L"Eliminar aplicación", L"Rimuovi app"},
    {L"Inherit", L"Vererben", L"Hériter", L"Heredar", L"Eredita"},
    {L"Default", L"Standard", L"Par défaut", L"Predeterminado", L"Predefinito"},
    {L"System", L"System", L"Système", L"Sistema", L"Sistema"},
    {L"Light", L"Hell", L"Clair", L"Claro", L"Chiaro"},
    {L"Dark", L"Dunkel", L"Sombre", L"Oscuro", L"Scuro"},
    {L"None", L"Keine", L"Aucun", L"Ninguno", L"Nessuno"},
    {L"Square", L"Eckig", L"Carrés", L"Rectas", L"Squadrati"},
    {L"Rounded", L"Abgerundet", L"Arrondis", L"Redondeadas", L"Arrotondati"},
    {L"Less rounded", L"Weniger abgerundet", L"Moins arrondis", L"Menos redondeadas", L"Meno arrotondati"},
    {L"Custom", L"Benutzerdefiniert", L"Personnalisée", L"Personalizado", L"Personalizzato"},
    {L"Mode", L"Modus", L"Mode", L"Modo", L"Modalità"},
    {L"Transparency effect", L"Transparenzeffekt", L"Effet de transparence", L"Efecto de transparencia", L"Effetto di trasparenza"},
    {L"Solid", L"Einfarbig", L"Uni", L"Sólido", L"Tinta unita"},
    {L"Language", L"Sprache", L"Langue", L"Idioma", L"Lingua"},
    {L"Open the settings window", L"Konfigurationsfenster öffnen", L"Ouvrir la fenêtre de configuration", L"Abrir la ventana de configuración", L"Apri la finestra di configurazione"},
    {L"Add the window under the mouse pointer", L"Fenster unter dem Mauszeiger hinzufügen", L"Ajouter la fenêtre sous le pointeur de la souris", L"Añadir la ventana bajo el puntero del ratón", L"Aggiungi la finestra sotto il puntatore del mouse"},
    {L"Adds the window under the mouse pointer", L"Fügt das Fenster hinzu, das sich unter dem Mauszeiger befindet", L"Ajoute la fenêtre située sous le pointeur de la souris", L"Añade la ventana que está bajo el puntero del ratón", L"Aggiunge la finestra che si trova sotto il puntatore del mouse"},
    {L"Set in the mod settings in Windhawk.", L"Wird in den Mod-Einstellungen in Windhawk festgelegt.", L"Défini dans les paramètres du mod dans Windhawk.", L"Se define en los ajustes del mod en Windhawk.", L"Si imposta nelle impostazioni della mod in Windhawk."},
    {L"Off", L"Aus", L"Désactivé", L"Desactivado", L"Disattivato"},
    {L"Press keys …", L"Tasten drücken …", L"Appuyez …", L"Pulsa las teclas …", L"Premi i tasti …"},
    {L"Behavior", L"Verhalten", L"Comportement", L"Comportamiento", L"Comportamento"},
    {L"Taskbar switch delay", L"Umschaltverzögerung der Taskleiste", L"Délai de changement de la barre", L"Retardo de la barra de tareas", L"Ritardo della barra"},
    {L"Allows a smooth transition when switching windows quickly", L"Ermöglicht sanften Übergang bei schnellem Fensterwechsel", L"Permet une transition fluide lors d’un changement rapide de fenêtre", L"Permite una transición suave al cambiar rápidamente de ventana", L"Consente una transizione fluida durante un rapido cambio di finestra"},
    {L"Add", L"Hinzufügen", L"Ajouter", L"Añadir", L"Aggiungi"},
    {L"Already used by another app", L"Bereits von einer anderen App belegt", L"Déjà utilisé par une autre application", L"Ya lo usa otra aplicación", L"Già usato da un’altra app"},
    {L"Acrylic", L"Acryl", L"Acrylique", L"Acrílico", L"Acrilico"},
    {L"Click, then press the shortcut. Esc cancels, Backspace disables.", L"Anklicken und Kombination drücken. Esc bricht ab, Rücktaste schaltet aus.", L"Cliquez puis appuyez. Échap annule, Retour arrière désactive.", L"Haz clic y pulsa. Esc cancela, Retroceso desactiva.", L"Fai clic e premi. Esc annulla, Backspace disattiva."}};

constexpr int kAppearancePage = -2, kAppsPage = -3, kShortcutsPage = -4;
constexpr UINT_PTR kPickTimer = 7;

wuxh::WindowsXamlManager g_xaml{nullptr};
wuxh::DesktopWindowXamlSource g_source{nullptr};
HWND g_island;
wuxc::TextBox g_matchBox{nullptr};
wuxc::TextBlock g_pageTitle{nullptr};
winrt::Windows::UI::Composition::SpriteVisual g_sprite{nullptr};

int g_uiLang;
bool g_uiDark;

// Read once per build of the window, not for every text and color.
void RefreshUiSettings() {
    int lang = Wh_GetIntValue(L"uiLanguage", 0) - 1;
    if (lang < 0 || lang > 4) {
        WORD id16 = PRIMARYLANGID(GetUserDefaultUILanguage());
        lang = id16 == LANG_GERMAN    ? 1
               : id16 == LANG_FRENCH  ? 2
               : id16 == LANG_SPANISH ? 3
               : id16 == LANG_ITALIAN ? 4
                                      : 0;
    }
    g_uiLang = lang;
    int theme = Wh_GetIntValue(L"uiTheme", 0);
    g_uiDark = theme ? theme == 2 : !ReadTheme(L"AppsUseLightTheme");
}

PCWSTR T(int id) {
    return kStrings[id].text[g_uiLang];
}

bool UiDark() {
    return g_uiDark;
}

wuxm::SolidColorBrush Brush(BYTE a, BYTE r, BYTE g, BYTE b) {
    return wuxm::SolidColorBrush(Color{a, r, g, b});
}

// White on dark, black on light, with the given opacity.
wuxm::SolidColorBrush Shade(BYTE alpha) {
    BYTE v = UiDark() ? 255 : 0;
    return Brush(alpha, v, v, v);
}

wuxm::SolidColorBrush Accent() {
    winrt::Windows::UI::ViewManagement::UISettings settings;
    return wuxm::SolidColorBrush(settings.GetColorValue(
        winrt::Windows::UI::ViewManagement::UIColorType::Accent));
}

wuxc::TextBlock Label(const std::wstring& text, double size = 14) {
    wuxc::TextBlock block;
    block.Text(text);
    block.FontSize(size);
    block.VerticalAlignment(wux::VerticalAlignment::Center);
    block.TextWrapping(wux::TextWrapping::Wrap);
    return block;
}

wuxc::FontIcon Glyph(PCWSTR glyph, double size = 16) {
    wuxc::FontIcon icon;
    icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons, Segoe MDL2 Assets"));
    icon.Glyph(glyph);
    icon.FontSize(size);
    return icon;
}

////////////////////////////////////////////////////////////////////////////////
// Mica effect and control styles are taken from, or closely follow, the settings
// window of Taskbar Fluent Media Player by Salyts and GR0UD.
// Copyright (c) 2026 Salyts, MIT License:
// https://github.com/Salyts/Taskbar-Fluent-Media-Player/blob/main/LICENSE

// Direct2D effect description read by Compositor::CreateEffectFactory: the few members the
// compositor calls. Built and used on the settings window's XAML thread only.
struct IGraphicsEffectD2D1Interop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, int* mapping) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) = 0;
};
__CRT_UUID_DECL(IGraphicsEffectD2D1Interop, 0x2fc57384, 0xa068, 0x44d7, 0xa3, 0x31, 0x30, 0x98,
                0x2f, 0xcf, 0x71, 0x77)

static constexpr GUID kXsClsidD2D1Flood =
    {0x61c23c20, 0xae69, 0x4d8e, {0x94, 0xcf, 0x50, 0x07, 0x8d, 0xf6, 0x38, 0xf2}};
static constexpr GUID kXsClsidD2D1Opacity =
    {0x811d79a4, 0xde28, 0x4454, {0x80, 0x94, 0xc6, 0x46, 0x85, 0xf8, 0xbd, 0x4c}};
static constexpr GUID kXsClsidD2D1GaussianBlur =
    {0x1feb6d69, 0x2fe6, 0x4ac9, {0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5}};
static constexpr GUID kXsClsidD2D1Composite =
    {0x48fc9f51, 0xf6ac, 0x48f1, {0x8b, 0x58, 0x3b, 0x28, 0xac, 0x46, 0xf7, 0x6d}};
static constexpr GUID kXsClsidD2D1Blend =
    {0x81c5b77b, 0x13f8, 0x4cdd, {0xad, 0x20, 0xc8, 0x90, 0x54, 0x7a, 0xc6, 0x5d}};

struct XsMicaEffect
    : winrt::implements<XsMicaEffect, winrt::Windows::Graphics::Effects::IGraphicsEffect,
                        winrt::Windows::Graphics::Effects::IGraphicsEffectSource,
                        IGraphicsEffectD2D1Interop> {
    GUID id{};
    std::vector<winrt::Windows::Foundation::IPropertyValue> properties;
    std::vector<winrt::Windows::Graphics::Effects::IGraphicsEffectSource> sources;
    winrt::hstring name;

    winrt::hstring Name() const { return name; }
    void Name(winrt::hstring const& value) { name = value; }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* out) override {
        if (!out) return E_POINTER;
        *out = id;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR, UINT*, int*) override { return E_INVALIDARG; }
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) override {
        if (!count) return E_POINTER;
        *count = (UINT)properties.size();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) override {
        if (!value) return E_POINTER;
        *value = nullptr;
        if (index >= properties.size()) return E_INVALIDARG;
        winrt::copy_to_abi(properties[index], *value);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) override {
        if (!source) return E_POINTER;
        *source = nullptr;
        if (index >= sources.size()) return E_INVALIDARG;
        winrt::copy_to_abi(sources[index], *source);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) override {
        if (!count) return E_POINTER;
        *count = (UINT)sources.size();
        return S_OK;
    }
};

static winrt::Windows::Graphics::Effects::IGraphicsEffect MakeXsEffect(
    GUID id, std::vector<winrt::Windows::Foundation::IInspectable> const& properties,
    std::vector<winrt::Windows::Graphics::Effects::IGraphicsEffectSource> sources) {
    auto effect = winrt::make_self<XsMicaEffect>();
    effect->id = id;
    for (auto const& property : properties)
        effect->properties.push_back(property.as<winrt::Windows::Foundation::IPropertyValue>());
    effect->sources = std::move(sources);
    return effect.as<winrt::Windows::Graphics::Effects::IGraphicsEffect>();
}

struct XsMicaRecipe { BYTE tintR, tintG, tintB; float tintOpacity; float luminosityOpacity; };

static XsMicaRecipe GetXsMaterialRecipe(int material, bool light) {
    switch (material) {
        case 4:
            return light ? XsMicaRecipe{0xDA, 0xDA, 0xDA, 0.5f, 1.0f} : XsMicaRecipe{0x0A, 0x0A, 0x0A, 0.0f, 1.0f};
        case 3:
            return light ? XsMicaRecipe{0xF3, 0xF3, 0xF3, 0.0f, 0.9f} : XsMicaRecipe{0x20, 0x20, 0x20, 0.5f, 0.96f};
        case 5:
            return light ? XsMicaRecipe{0xD3, 0xD3, 0xD3, 0.0f, 0.44f} : XsMicaRecipe{0x54, 0x54, 0x54, 0.0f, 0.64f};
        default:
            return light ? XsMicaRecipe{0xF3, 0xF3, 0xF3, 0.5f, 1.0f} : XsMicaRecipe{0x20, 0x20, 0x20, 0.8f, 1.0f};
    }
}

// WinUI's MicaController effect graph: a luminosity blend and then a color blend of the tint over
// the system blurred-wallpaper brush, or for Acrylic what's behind the window (so a live wallpaper
// too, which the wallpaper brush can't see). Null if that brush is unavailable.
static winrt::Windows::UI::Composition::CompositionBrush MakeXsMicaBrush(
    winrt::Windows::UI::Composition::Compositor const& compositor, XsMicaRecipe const& recipe, bool behindWindow,
    float extraBlur = 0.f, float alpha = 1.f, winrt::Windows::UI::Color overlay = {0, 0, 0, 0}) {
    using winrt::Windows::Foundation::PropertyValue;
    using winrt::Windows::Graphics::Effects::IGraphicsEffectSource;
    auto backdropBrush = behindWindow ? compositor.CreateHostBackdropBrush() : compositor.TryCreateBlurredWallpaperBackdropBrush();
    if (!backdropBrush) return nullptr;
    // D2D1_BLEND_MODE as MicaController passes them (Composition swaps Color and Luminosity).
    constexpr uint32_t kBlendColor = 22, kBlendLuminosity = 23;
    auto flood = [&] {
        float color[4] = {recipe.tintR / 255.f, recipe.tintG / 255.f, recipe.tintB / 255.f, 1.0f};
        return MakeXsEffect(kXsClsidD2D1Flood, {PropertyValue::CreateSingleArray(color)}, {});
    };
    auto opacity = [](IGraphicsEffectSource const& source, float value) {
        return MakeXsEffect(kXsClsidD2D1Opacity, {PropertyValue::CreateSingle(value)}, {source});
    };
    auto blend = [](uint32_t mode, IGraphicsEffectSource const& background, IGraphicsEffectSource const& foreground) {
        return MakeXsEffect(kXsClsidD2D1Blend, {PropertyValue::CreateUInt32(mode)}, {background, foreground});
    };
    winrt::Windows::UI::Composition::CompositionEffectSourceParameter backdropSource{L"BlurredWallpaperBackdrop"};
    IGraphicsEffectSource backdrop = backdropSource;
    if (extraBlur > 0.f) {
        // Windows' own blur can't be lowered, only added to. Standard deviation, balanced, hard
        // edges (a soft edge would fade to black around the window).
        backdrop = MakeXsEffect(kXsClsidD2D1GaussianBlur,
                                {PropertyValue::CreateSingle(extraBlur), PropertyValue::CreateUInt32(1), PropertyValue::CreateUInt32(1)},
                                {backdropSource}).as<IGraphicsEffectSource>();
    }
    auto luminosity = blend(kBlendColor, backdrop, opacity(flood(), recipe.luminosityOpacity));
    winrt::Windows::Graphics::Effects::IGraphicsEffect result = blend(kBlendLuminosity, luminosity, opacity(flood(), recipe.tintOpacity));
    if (overlay.A) {   // the hover/press shade, over everything
        float shade[4] = {overlay.R / 255.f, overlay.G / 255.f, overlay.B / 255.f, 1.0f};
        auto over = opacity(MakeXsEffect(kXsClsidD2D1Flood, {PropertyValue::CreateSingleArray(shade)}, {}), overlay.A / 255.f);
        result = MakeXsEffect(kXsClsidD2D1Composite, {PropertyValue::CreateUInt32(0)}, {result, over});   // source over
    }
    if (alpha < 1.f) result = opacity(result, std::max(0.f, alpha));
    auto brush = compositor.CreateEffectFactory(result).CreateBrush();
    brush.SetSourceParameter(L"BlurredWallpaperBackdrop", backdropBrush);
    return brush;
}

// Windows 11's control colors, which system XAML (still Windows 10's) lacks.
struct FluentColors {
    Color stroke, strokeEdge, strongStroke, fill, fillHover, fillPressed,
        subtleHover, subtlePressed, inputFocus;
};

const FluentColors& Fluent() {
    static const FluentColors dark{
        {0x12, 255, 255, 255}, {0x18, 255, 255, 255}, {0x8B, 255, 255, 255},
        {0x0F, 255, 255, 255}, {0x15, 255, 255, 255}, {0x08, 255, 255, 255},
        {0x0F, 255, 255, 255}, {0x0A, 255, 255, 255}, {0xFF, 0x1F, 0x1F, 0x1F}};
    static const FluentColors light{
        {0x0F, 0, 0, 0}, {0x29, 0, 0, 0}, {0x72, 0, 0, 0},
        {0xB3, 255, 255, 255}, {0x80, 0xF9, 0xF9, 0xF9},
        {0x4D, 0xF9, 0xF9, 0xF9}, {0x09, 0, 0, 0}, {0x06, 0, 0, 0},
        {0xFF, 255, 255, 255}};
    return UiDark() ? dark : light;
}

std::wstring XamlColor(Color c) {
    wchar_t b[10];
    swprintf_s(b, L"#%02X%02X%02X%02X", c.A, c.R, c.G, c.B);
    return b;
}

// `rest`, with a band of `edge` along the bottom whatever the height.
wuxm::Brush BottomEdgeBrush(Color edge, Color rest, double edgePx) {
    wuxm::LinearGradientBrush b;
    b.MappingMode(wuxm::BrushMappingMode::Absolute);
    b.StartPoint({0.0f, 0.0f});
    b.EndPoint({0.0f, (float)edgePx});
    wuxm::ScaleTransform flip;
    flip.ScaleY(-1.0);
    flip.CenterY(0.5);
    b.RelativeTransform(flip);
    wuxm::GradientStop e, r;
    e.Offset(1.0);
    e.Color(edge);
    r.Offset(1.0);
    r.Color(rest);
    b.GradientStops().Append(e);
    b.GradientStops().Append(r);
    return b;
}

wuxc::ControlTemplate LoadTemplate(std::wstring xaml) {
    xaml.insert(xaml.find(L' '),
                L" xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation'"
                L" xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml'");
    return wux::Markup::XamlReader::Load(winrt::hstring{xaml})
        .as<wuxc::ControlTemplate>();
}

std::wstring ReplaceAll(std::wstring s, const std::wstring& from,
                        const std::wstring& to) {
    for (size_t i = s.find(from); i != std::wstring::npos;
         i = s.find(from, i + to.size())) {
        s.replace(i, from.size(), to);
    }
    return s;
}

// Standard: a filled button with the bottom edge. Subtle: no fill until
// hovered.
void StyleButton(wuxc::Button const& b, bool subtle = false) {
    const FluentColors& f = Fluent();
    std::wstring x =
        LR"(<ControlTemplate TargetType="Button"><Grid Background="Transparent"><VisualStateManager.VisualStateGroups><VisualStateGroup x:Name="CommonStates"><VisualState x:Name="Normal"/><VisualState x:Name="PointerOver"><VisualState.Setters><Setter Target="Bd.Background" Value="HOVER"/></VisualState.Setters></VisualState><VisualState x:Name="Pressed"><VisualState.Setters><Setter Target="Bd.Background" Value="PRESSED"/><Setter Target="Cp.Opacity" Value="0.79"/></VisualState.Setters></VisualState><VisualState x:Name="Disabled"/></VisualStateGroup></VisualStateManager.VisualStateGroups><Border x:Name="Bd" Background="{TemplateBinding Background}" BorderBrush="{TemplateBinding BorderBrush}" BorderThickness="{TemplateBinding BorderThickness}" CornerRadius="{TemplateBinding CornerRadius}"><ContentPresenter x:Name="Cp" Margin="{TemplateBinding Padding}" HorizontalAlignment="{TemplateBinding HorizontalContentAlignment}" VerticalAlignment="{TemplateBinding VerticalContentAlignment}" Foreground="{TemplateBinding Foreground}"/></Border></Grid></ControlTemplate>)";
    x = ReplaceAll(x, L"HOVER", XamlColor(subtle ? f.subtleHover : f.fillHover));
    x = ReplaceAll(x, L"PRESSED",
                   XamlColor(subtle ? f.subtlePressed : f.fillPressed));
    b.Template(LoadTemplate(x));
    b.CornerRadius({4, 4, 4, 4});
    if (subtle) {
        b.Background(Brush(0, 0, 0, 0));
        b.BorderThickness({0, 0, 0, 0});
    } else {
        b.Background(wuxm::SolidColorBrush(f.fill));
        b.BorderBrush(BottomEdgeBrush(f.strokeEdge, f.stroke, 1.0));
        b.BorderThickness({1, 1, 1, 1});
    }
}

// A strong line along the bottom, which turns into an accent underline while
// typing.
void StyleTextBox(wuxc::TextBox const& tb) {
    const FluentColors& f = Fluent();
    tb.Template(LoadTemplate(
        LR"(<ControlTemplate TargetType="TextBox"><Border Background="{TemplateBinding Background}" BorderBrush="{TemplateBinding BorderBrush}" BorderThickness="{TemplateBinding BorderThickness}" CornerRadius="4"><ScrollViewer x:Name="ContentElement" Margin="{TemplateBinding Padding}" HorizontalScrollMode="Disabled" VerticalScrollMode="Disabled" HorizontalScrollBarVisibility="Hidden" VerticalScrollBarVisibility="Hidden" ZoomMode="Disabled" IsTabStop="False" VerticalAlignment="Center"/></Border></ControlTemplate>)"));
    tb.MinHeight(32);
    tb.Padding({10, 0, 8, 0});
    tb.Background(wuxm::SolidColorBrush(f.fill));
    tb.BorderBrush(BottomEdgeBrush(f.strongStroke, f.stroke, 1.0));
    tb.BorderThickness({1, 1, 1, 1});
    tb.SelectionHighlightColor(Accent());
    tb.GotFocus([](auto const& s, auto const&) {
        auto t = s.template as<wuxc::TextBox>();
        t.Background(wuxm::SolidColorBrush(Fluent().inputFocus));
        t.BorderBrush(
            BottomEdgeBrush(Accent().Color(), Fluent().stroke, 2.0));
        t.BorderThickness({1, 1, 1, 2});
    });
    tb.LostFocus([](auto const& s, auto const&) {
        auto t = s.template as<wuxc::TextBox>();
        t.Background(wuxm::SolidColorBrush(Fluent().fill));
        t.BorderBrush(BottomEdgeBrush(Fluent().strongStroke, Fluent().stroke, 1.0));
        t.BorderThickness({1, 1, 1, 1});
    });
}

// A flyout with rounded corners for the lists of the dropdowns.
wuxc::Flyout ListFlyout() {
    wuxc::Flyout fly;
    fly.Placement(wuxc::Primitives::FlyoutPlacementMode::BottomEdgeAlignedLeft);
    wux::Style style(winrt::xaml_typename<wuxc::FlyoutPresenter>());
    auto set = [&](wux::DependencyProperty const& property, auto const& value) {
        style.Setters().Append(wux::Setter(property, winrt::box_value(value)));
    };
    set(wuxc::Control::PaddingProperty(), wux::Thickness{4, 4, 4, 4});
    set(wuxc::Control::CornerRadiusProperty(), wux::CornerRadius{8, 8, 8, 8});
    set(wux::FrameworkElement::MinWidthProperty(), 0.0);
    set(wux::FrameworkElement::RequestedThemeProperty(),
        UiDark() ? wux::ElementTheme::Dark : wux::ElementTheme::Light);
    style.Setters().Append(wux::Setter(
        wuxc::Control::BackgroundProperty(),
        UiDark() ? Brush(255, 44, 44, 44) : Brush(255, 249, 249, 249)));
    style.Setters().Append(
        wux::Setter(wuxc::Control::BorderBrushProperty(), Shade(24)));
    fly.FlyoutPresenterStyle(style);
    return fly;
}

// The entries of such a list, the current one with an accent mark.
wuxc::ScrollViewer List(const std::vector<std::wstring>& labels, int current,
                        double width, std::function<void(int)> onPick) {
    wuxc::StackPanel list;
    list.Spacing(2);
    for (int i = 0; i < (int)labels.size(); i++) {
        wuxc::StackPanel line;
        line.Orientation(wuxc::Orientation::Horizontal);
        wuxc::Border pill;
        pill.Width(3);
        pill.Height(16);
        pill.CornerRadius({1.5, 1.5, 1.5, 1.5});
        pill.Margin({0, 0, 10, 0});
        if (i == current) pill.Background(Accent());
        line.Children().Append(pill);
        line.Children().Append(Label(labels[i]));

        wuxc::Button item;
        StyleButton(item, true);
        item.Content(line);
        item.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        item.HorizontalContentAlignment(wux::HorizontalAlignment::Left);
        item.Padding({3, 7, 12, 8});
        if (i == current) item.Background(Shade(12));
        item.Click([onPick, i](auto&&, auto&&) { onPick(i); });
        list.Children().Append(item);
    }
    wuxc::ScrollViewer scroll;
    scroll.Content(list);
    scroll.MaxHeight(360);
    scroll.Width(width);
    return scroll;
}

struct DropdownState {
    std::vector<std::wstring> labels;
    int selected;
    std::function<void(int)> onPick;
    wuxc::TextBlock text{nullptr};
};

wuxc::Button Dropdown(const std::vector<std::wstring>& labels, int selected,
                      std::function<void(int)> onPick) {
    auto state = std::make_shared<DropdownState>();
    state->labels = labels;
    state->selected = selected;
    state->onPick = std::move(onPick);

    wuxc::Grid content;
    wuxc::ColumnDefinition first, second;
    first.Width({1, wux::GridUnitType::Star});
    second.Width({0, wux::GridUnitType::Auto});
    content.ColumnDefinitions().Append(first);
    content.ColumnDefinitions().Append(second);
    state->text = Label(
        selected >= 0 && selected < (int)labels.size() ? labels[selected] : L"");
    content.Children().Append(state->text);
    wuxc::FontIcon chevron = Glyph(L"\uE972", 10);
    chevron.Opacity(0.7);
    wuxc::Grid::SetColumn(chevron, 1);
    content.Children().Append(chevron);

    wuxc::Button button;
    StyleButton(button);
    button.Content(content);
    button.Width(190);
    button.Padding({11, 5, 10, 6});
    button.HorizontalContentAlignment(wux::HorizontalAlignment::Stretch);

    wuxc::Flyout fly = ListFlyout();
    winrt::weak_ref<wuxc::Flyout> weak = fly;
    button.Click([state, fly, weak](auto&& sender, auto&&) {
        auto anchor = sender.template as<wuxc::Button>();
        fly.Content(List(state->labels, state->selected,
                         anchor.ActualWidth() - 8, [state, weak](int i) {
                             if (auto f = weak.get()) f.Hide();
                             if (i == state->selected) return;
                             state->selected = i;
                             state->text.Text(state->labels[i]);
                             state->onPick(i);
                         }));
        fly.ShowAt(anchor);
    });
    return button;
}

// A stroked or filled path, for the icons which Segoe Fluent Icons doesn't have.
wuxs::Path PathShape(const std::wstring& data, bool fill) {
    std::wstring xaml =
        L"<Path xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' "
        L"Data='" + data + L"' StrokeThickness='1.3' StrokeStartLineCap='Round' "
        L"StrokeEndLineCap='Round' StrokeLineJoin='Round'/>";
    auto path = wux::Markup::XamlReader::Load(winrt::hstring{xaml})
                    .as<wuxs::Path>();
    wuxm::SolidColorBrush ink = Shade(228);
    if (fill) path.Fill(ink);
    path.Stroke(ink);
    return path;
}

// Paint Brush and Cursor Click of the Fluent UI System Icons (20 px, regular),
// Copyright (c) 2020 Microsoft Corporation, MIT License:
// https://github.com/microsoft/fluentui-system-icons/blob/main/LICENSE
constexpr PCWSTR kPaintBrushIcon = L"M5.5 1.99902C5.22386 1.99902 5 2.22288 5 2.49902L5.00002 11.0034C5.00002 12.1079 5.89545 13.0034 7.00002 13.0034H8.00411V16.0007C8.00411 17.1053 8.89954 18.0007 10.0041 18.0007C11.1087 18.0007 12.0041 17.1053 12.0041 16.0007V13.0034H13C14.1046 13.0034 15 12.1079 15 11.0034V9.50339L15 9.49897V2.49902C15 2.22288 14.7761 1.99902 14.5 1.99902H5.5ZM6.00002 10.0034H14V11.0034C14 11.5557 13.5523 12.0034 13 12.0034H11.5041C11.228 12.0034 11.0041 12.2272 11.0041 12.5034V16.0007C11.0041 16.553 10.5564 17.0007 10.0041 17.0007C9.45183 17.0007 9.00411 16.553 9.00411 16.0007V12.5034C9.00411 12.2272 8.78026 12.0034 8.50411 12.0034H7.00002C6.44773 12.0034 6.00002 11.5557 6.00002 11.0034V10.0034ZM14 9.00339H6V2.99902H10V4.49902C10 4.77517 10.2239 4.99902 10.5 4.99902C10.7761 4.99902 11 4.77517 11 4.49902V2.99902H12V5.50122C12 5.77736 12.2239 6.00122 12.5 6.00122C12.7761 6.00122 13 5.77736 13 5.50122V2.99902H14V9.00339Z";
constexpr PCWSTR kCursorHoverIcon = L"M 2 7.75 A 2.75 2.75 0 0 1 4.75 5 L 23.25 5 A 2.75 2.75 0 0 1 26 7.75 L 26 19.25 A 2.75 2.75 0 0 1 23.25 22 L 23.177 22 A 1.75 1.75 0 0 0 22.937 20.5 L 23.25 20.5 C 23.94 20.5 24.5 19.94 24.5 19.25 L 24.5 7.75 C 24.5 7.06 23.94 6.5 23.25 6.5 L 4.75 6.5 C 4.06 6.5 3.5 7.06 3.5 7.75 L 3.5 19.25 C 3.5 19.94 4.06 20.5 4.75 20.5 L 10.75 20.5 L 10.75 22 L 4.75 22 A 2.75 2.75 0 0 1 2 19.25 Z M 13.03 11.97 A 0.75 0.75 0 0 0 11.75 12.5 L 11.75 25.25 A 0.75 0.75 0 0 0 13.076 25.73 L 16.469 21.659 A 0.25 0.25 0 0 1 16.696 21.571 L 21.394 22.242 A 0.75 0.75 0 0 0 22.03 20.97 Z M 13.25 23.178 L 13.25 14.311 L 19.379 20.439 L 16.909 20.087 A 1.75 1.75 0 0 0 15.317 20.698 Z";  // 28 px grid

// The filled shape of such an icon, scaled from its grid (20 px, or 28 px for
// larger icons) to 18 px.
wux::FrameworkElement FluentPath(PCWSTR data, double grid = 20) {
    std::wstring xaml =
        L"<Path xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' "
        L"Data='F1 " + std::wstring(data) + L"'/>";
    auto path = wux::Markup::XamlReader::Load(winrt::hstring{xaml})
                    .as<wuxs::Path>();
    path.Fill(Shade(228));
    wuxc::Canvas canvas;
    canvas.Width(grid);
    canvas.Height(grid);
    canvas.Children().Append(path);
    wuxc::Viewbox box;
    box.Width(18);
    box.Height(18);
    box.Child(canvas);
    return box;
}

// "corner": the outline of a rounded corner.
wux::FrameworkElement MakeIcon(PCWSTR glyph, double size) {
    if (wcscmp(glyph, L"corner") == 0) {
        wuxs::Path corner = PathShape(L"M 3,16 L 3,9 A 6,6 0 0 1 9,3 L 16,3", false);
        corner.Width(18);
        corner.Height(18);
        return corner;
    }
    if (wcscmp(glyph, L"pick") == 0) return FluentPath(kCursorHoverIcon, 28);
    if (wcscmp(glyph, L"brush") == 0) return FluentPath(kPaintBrushIcon);
    return Glyph(glyph, size);
}

// Class names have no extension, show them with a different icon.
PCWSTR RuleGlyph(const std::wstring& match) {
    return match.find(L'.') == std::wstring::npos ? L"\uE737" : L"\uECAA";
}

void PostRebuild() {
    PostMessageW(g_control, kRebuildMessage, 0, 0);
}

Rule& CurrentRule() {
    return g_page < 0 ? g_global : g_rules[g_page];
}

void CommitMatch() {
    if (!g_matchBox || g_page < 0 || g_page >= (int)g_rules.size()) return;
    std::wstring match{g_matchBox.Text()};
    for (wchar_t& c : match) {
        if (c == L'\t') c = L' ';
    }
    if (match.empty() || match == g_rules[g_page].match) return;
    g_rules[g_page].match = match;
    // No rebuild here: it would swallow a click that moved the focus away.
    if (g_pageTitle) g_pageTitle.Text(match);
    Commit();
}

void SelectPage(int page) {
    CommitMatch();
    g_matchBox = nullptr;  // The old box must not write into the new rule.
    g_page = page < (int)g_rules.size() ? page : -1;
    PostRebuild();
}

void AddRule(const std::wstring& match) {
    if (match.empty()) {
        MessageBeep(MB_ICONWARNING);
        return;
    }
    for (int i = 0; i < (int)g_rules.size(); i++) {
        if (_wcsicmp(g_rules[i].match.c_str(), match.c_str()) == 0) {
            SelectPage(i);
            return;
        }
    }
    CommitMatch();
    g_rules.push_back({match});
    Commit();
    SelectPage((int)g_rules.size() - 1);
}

std::wstring NameUnderCursor() {
    POINT pt;
    GetCursorPos(&pt);
    HWND hwnd = GetAncestor(WindowFromPoint(pt), GA_ROOT);
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid == GetCurrentProcessId() ? L"" : WindowProcessName(hwnd);
}

BOOL CALLBACK EnumNamesProc(HWND hwnd, LPARAM param) {
    if (IsStylable(hwnd)) {
        std::wstring name = WindowProcessName(hwnd);
        if (!name.empty()) ((std::set<std::wstring>*)param)->insert(name);
    }
    return TRUE;
}


void ShowRunningApps(wuxc::Button const& anchor) {
    std::set<std::wstring> names;
    EnumWindows(EnumNamesProc, (LPARAM)&names);
    std::vector<std::wstring> items(names.begin(), names.end());
    wuxc::Flyout fly = ListFlyout();
    winrt::weak_ref<wuxc::Flyout> weak = fly;
    fly.Content(List(items, -1, 260, [items, weak](int i) {
        if (auto f = weak.get()) f.Hide();
        AddRule(items[i]);
    }));
    fly.ShowAt(anchor);
}

// Icon, title with optional description, and a control on the right.
wuxc::Grid RowContent(PCWSTR glyph, const std::wstring& title,
                      const std::wstring& info,
                      wux::FrameworkElement const& control) {
    wuxc::Grid grid;
    for (int i = 0; i < 3; i++) {
        wuxc::ColumnDefinition column;
        column.Width(i == 1 ? wux::GridLength{1, wux::GridUnitType::Star}
                            : wux::GridLength{0, wux::GridUnitType::Auto});
        grid.ColumnDefinitions().Append(column);
    }
    grid.MinHeight(48);

    wux::FrameworkElement icon = MakeIcon(glyph, 18);
    icon.Margin({0, 0, 16, 0});
    icon.VerticalAlignment(wux::VerticalAlignment::Center);
    grid.Children().Append(icon);

    wuxc::StackPanel text;
    text.VerticalAlignment(wux::VerticalAlignment::Center);
    text.Margin({0, 0, 12, 0});
    text.Children().Append(Label(title));
    if (!info.empty()) {
        wuxc::TextBlock small = Label(info, 12);
        small.Opacity(0.6);
        text.Children().Append(small);
    }
    wuxc::Grid::SetColumn(text, 1);
    grid.Children().Append(text);

    if (control) {
        control.VerticalAlignment(wux::VerticalAlignment::Center);
        wuxc::Grid::SetColumn(control, 2);
        grid.Children().Append(control);
    }
    return grid;
}

// A section heading followed by one card which holds all its rows.
wuxc::StackPanel Section(wuxc::StackPanel const& page, const std::wstring& title) {
    wuxc::TextBlock head = Label(title);
    head.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
    head.Margin({2, 20, 0, 8});
    page.Children().Append(head);

    wuxc::StackPanel rows;
    wuxc::Border card;
    card.Child(rows);
    card.CornerRadius({8, 8, 8, 8});
    card.BorderThickness({1, 1, 1, 1});
    card.BorderBrush(Shade(15));
    card.Background(UiDark() ? Brush(13, 255, 255, 255)
                             : Brush(180, 255, 255, 255));
    page.Children().Append(card);
    return rows;
}

void AddToCard(wuxc::StackPanel const& card, wux::UIElement const& content) {
    wuxc::Border line;
    line.Child(content);
    line.BorderBrush(Shade(20));
    line.BorderThickness({0, card.Children().Size() ? 1.0 : 0.0, 0, 0});
    card.Children().Append(line);
}

void Row(wuxc::StackPanel const& card, PCWSTR glyph, const std::wstring& title,
         const std::wstring& info, wux::FrameworkElement const& control) {
    wuxc::Grid grid = RowContent(glyph, title, info, control);
    grid.Padding({16, 8, 16, 8});
    AddToCard(card, grid);
}

// A row which is clickable as a whole.
wuxc::Button ClickRow(wuxc::StackPanel const& card, PCWSTR glyph,
                      const std::wstring& title, const std::wstring& info) {
    wuxc::Button button;
    button.Content(
        RowContent(glyph, title, info, Glyph(L"\uE76C", 12)));
    button.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    button.HorizontalContentAlignment(wux::HorizontalAlignment::Stretch);
    StyleButton(button, true);
    button.CornerRadius({7, 7, 7, 7});
    button.Padding({16, 8, 16, 8});
    AddToCard(card, button);
    return button;
}

wuxc::Button Combo(const std::vector<std::wstring>& items, int selected,
                   std::function<void(int)> onChange) {
    return Dropdown(items, selected, std::move(onChange));
}

// The color picker's own text fields have the old look, so it gets ours. Values
// apply while typing, because closing the flyout doesn't wait for the field.
wux::UIElement PickerPanel(wuxc::ColorPicker const& picker) {
    picker.IsHexInputVisible(false);
    picker.IsColorChannelTextInputVisible(false);

    wuxc::StackPanel fields;
    fields.Orientation(wuxc::Orientation::Horizontal);
    fields.Spacing(8);
    fields.Margin({0, 12, 0, 0});
    std::vector<wuxc::TextBox> boxes;
    for (PCWSTR name : {L"Hex", L"R", L"G", L"B"}) {
        wuxc::StackPanel field;
        field.Spacing(4);
        field.Children().Append(Label(name, 12));
        wuxc::TextBox box;
        StyleTextBox(box);
        box.Width(boxes.empty() ? 108 : 60);
        box.MaxLength(boxes.empty() ? 7 : 3);
        field.Children().Append(box);
        fields.Children().Append(field);
        boxes.push_back(box);
    }

    auto show = [](std::vector<wuxc::TextBox> const& list, Color c) {
        WCHAR hex[8];
        swprintf_s(hex, L"#%02X%02X%02X", c.R, c.G, c.B);
        const std::wstring values[] = {hex, std::to_wstring(c.R),
                                       std::to_wstring(c.G),
                                       std::to_wstring(c.B)};
        for (int i = 0; i < 4; i++) {
            // Don't overwrite what is being typed.
            if (list[i].FocusState() == wux::FocusState::Unfocused) {
                list[i].Text(values[i]);
            }
        }
    };
    show(boxes, picker.Color());
    picker.ColorChanged([boxes, show](auto&&, auto const& args) {
        show(boxes, args.NewColor());
    });

    winrt::weak_ref<wuxc::ColorPicker> weak = picker;
    for (int i = 0; i < 4; i++) {
        boxes[i].TextChanged([weak, i](auto const& sender, auto&&) {
            auto box = sender.template as<wuxc::TextBox>();
            auto target = weak.get();
            if (!target || box.FocusState() == wux::FocusState::Unfocused) {
                return;
            }
            std::wstring text{box.Text()};
            Color c = target.Color();
            if (i == 0) {
                if (!text.empty() && text[0] != L'#') text = L"#" + text;
                COLORREF rgb;
                if (!ParseColor(text, &rgb)) return;
                c = {255, GetRValue(rgb), GetGValue(rgb), GetBValue(rgb)};
            } else {
                wchar_t* end = nullptr;
                unsigned long value = wcstoul(text.c_str(), &end, 10);
                if (text.empty() || *end || value > 255) return;
                (i == 1 ? c.R : i == 2 ? c.G : c.B) = (uint8_t)value;
            }
            target.Color(c);
        });
    }

    wuxc::StackPanel panel;
    panel.Padding({8, 8, 8, 8});
    panel.Children().Append(picker);
    panel.Children().Append(fields);
    return panel;
}

wux::FrameworkElement ColorControl() {
    bool isRule = g_page >= 0;
    std::wstring color = CurrentRule().color;
    COLORREF rgb = RGB(0, 120, 212);
    bool custom = ParseColor(color, &rgb);

    std::vector<std::wstring> items = {T(sNone), T(sCustom)};
    if (isRule) items.insert(items.begin(), T(sInherit));
    int selected = (custom ? 1 : 0) + isRule;
    if (color.empty()) selected = 0;

    wuxc::StackPanel row;
    row.Orientation(wuxc::Orientation::Horizontal);
    if (custom) {
        Color current{255, GetRValue(rgb), GetGValue(rgb), GetBValue(rgb)};
        wuxc::Border swatch;
        swatch.Width(28);
        swatch.Height(20);
        swatch.CornerRadius({4, 4, 4, 4});
        swatch.Background(wuxm::SolidColorBrush(current));

        wuxc::ColorPicker picker;
        picker.IsAlphaEnabled(false);
        picker.Color(current);
        wuxc::Flyout flyout = ListFlyout();
        flyout.Content(PickerPanel(picker));
        flyout.Closed([picker, color](auto&&, auto&&) {
            Color c = picker.Color();
            WCHAR hex[8];
            swprintf_s(hex, L"#%02X%02X%02X", c.R, c.G, c.B);
            if (color == hex) return;
            CurrentRule().color = hex;
            Commit();
            PostRebuild();
        });

        wuxc::Button button;
        button.Content(swatch);
        button.Flyout(flyout);
        button.Margin({0, 0, 8, 0});
        StyleButton(button);
        button.Padding({6, 5, 6, 6});
        row.Children().Append(button);
    }
    row.Children().Append(Combo(items, selected, [isRule](int index) {
        int choice = index - isRule;
        CurrentRule().color = choice < 0    ? L""
                              : choice == 0 ? L"none"
                                            : L"#0078D4";
        Commit();
        PostRebuild();
    }));
    return row;
}

// Windows 11's switch as the Taskbar Fluent Media Player draws it: 40x20 with a
// 12px knob, which grows under the pointer.
wuxc::Grid MaxOnlySwitch() {
    bool dark = UiDark();
    wuxc::Grid sw;
    sw.Width(40);
    sw.Height(20);
    sw.VerticalAlignment(wux::VerticalAlignment::Center);
    sw.HorizontalAlignment(wux::HorizontalAlignment::Right);
    sw.Background(Brush(0, 0, 0, 0));

    wuxc::Border track;
    track.CornerRadius({10, 10, 10, 10});
    track.BorderThickness({1, 1, 1, 1});

    wuxs::Ellipse knob;
    knob.Width(12);
    knob.Height(12);
    knob.HorizontalAlignment(wux::HorizontalAlignment::Left);
    knob.VerticalAlignment(wux::VerticalAlignment::Center);
    knob.Margin({4, 0, 0, 0});
    wuxm::CompositeTransform knobX;
    knobX.CenterX(6.0);
    knobX.CenterY(6.0);
    knob.RenderTransform(knobX);
    sw.Children().Append(track);
    sw.Children().Append(knob);

    auto state = std::make_shared<bool>(CurrentRule().maxOnly == 1);
    auto paint = [=](bool on) {
        knobX.TranslateX(on ? 20.0 : 0.0);
        if (on) {
            wuxm::SolidColorBrush accent = Accent();
            Color c = accent.Color();
            bool light = (c.R * 299 + c.G * 587 + c.B * 114) / 1000 > 160;
            track.Background(accent);
            track.BorderBrush(accent);
            knob.Fill(light ? Brush(255, 0, 0, 0) : Brush(255, 255, 255, 255));
        } else {
            track.Background(Brush(0, 0, 0, 0));
            track.BorderBrush(dark ? Brush(160, 255, 255, 255)
                                   : Brush(140, 0, 0, 0));
            knob.Fill(dark ? Brush(220, 255, 255, 255) : Brush(210, 0, 0, 0));
        }
    };
    paint(*state);
    auto size = [knobX](double x, double y) {
        knobX.ScaleX(x);
        knobX.ScaleY(y);
    };
    sw.Tapped([state, paint](auto&&, auto const& e) {
        e.Handled(true);
        *state = !*state;
        paint(*state);
        CurrentRule().maxOnly = *state;
        Commit();
    });
    sw.PointerEntered([=](auto&&, auto&&) {
        if (!*state) track.Background(dark ? Brush(18, 255, 255, 255) : Brush(14, 0, 0, 0));
        size(14.0 / 12.0, 14.0 / 12.0);
    });
    sw.PointerExited([=](auto&&, auto&&) {
        if (!*state) track.Background(Brush(0, 0, 0, 0));
        size(1.0, 1.0);
    });
    sw.PointerPressed([size](auto&&, auto&&) { size(17.0 / 12.0, 14.0 / 12.0); });
    sw.PointerReleased([size](auto&&, auto&&) { size(14.0 / 12.0, 14.0 / 12.0); });
    sw.PointerCaptureLost([size](auto&&, auto&&) { size(1.0, 1.0); });
    return sw;
}

wuxc::Button FieldCombo(int field) {
    // The taskbar theme has no global value, so there is nothing to inherit.
    bool isRule = g_page >= 0;
    int inherit = isRule && field != kTaskbar;
    const std::vector<std::wstring> options[kFields] = {
        {T(sDefault), T(sSystem), T(sLight), T(sDark)},
        {T(sDefault), T(sNone), L"Mica", T(sAcrylic), L"Mica Alt"},
        {T(sDefault), T(sSquare), T(sRounded), T(sSmall)},
        {T(sDefault), T(sLight), T(sDark)}};
    // Shown order of the stored values, which map to DWM's own numbers.
    const std::vector<int> order[kFields] = {
        {0, 1, 2, 3}, {0, 2, 4, 3, 1}, {0, 2, 3, 1}, {0, 1, 2}};
    std::vector<std::wstring> items;
    if (inherit) items.push_back(T(sInherit));
    for (int value : order[field]) items.push_back(options[field][value]);

    int value = CurrentRule().values[field];
    int selected = 0;
    if (value >= 0 || !inherit) {
        auto it = std::find(order[field].begin(), order[field].end(),
                            std::max(value, 0));
        selected = (int)(it - order[field].begin()) + inherit;
    }
    std::vector<int> shown = order[field];
    return Combo(items, selected, [field, inherit, shown](int index) {
        CurrentRule().values[field] = index < inherit ? -1 : shown[index - inherit];
        Commit();
    });
}

// The global page and the page of a single app.
void RulePage(wuxc::StackPanel const& page) {
    bool isRule = g_page >= 0;
    if (isRule) {
        g_matchBox = wuxc::TextBox();
        g_matchBox.Width(260);
        g_matchBox.MaxLength(260);
        StyleTextBox(g_matchBox);
        g_matchBox.Text(CurrentRule().match);
        g_matchBox.LostFocus([](auto&&, auto&&) { CommitMatch(); });
        g_matchBox.KeyDown([](auto&&, auto const& args) {
            if (args.Key() == winrt::Windows::System::VirtualKey::Enter) {
                CommitMatch();
            }
        });
        Row(Section(page, T(sMatch)), RuleGlyph(CurrentRule().match),
            T(sProgram), T(sMatchInfo), g_matchBox);
    }

    wuxc::StackPanel look = Section(page, T(sLook));
    Row(look, L"\uE790", T(sTitleBar), T(sTitleBarInfo), FieldCombo(kTitleBar));
    Row(look, L"\uE66A", T(sColor), T(sColorInfo), ColorControl());
    Row(look, L"\uF5EF", T(sBackdrop), T(sBackdropInfo), FieldCombo(kBackdrop));
    Row(look, L"corner", T(sCorners), T(sCornersInfo), FieldCombo(kCorners));
    if (isRule) {
        wuxc::StackPanel taskbar = Section(page, T(sTaskbarHead));
        Row(taskbar, L"brush", T(sTaskbar), T(sTaskbarInfo),
            FieldCombo(kTaskbar));
        Row(taskbar, L"\uE740", T(sMaxOnly), T(sMaxOnlyInfo),
            MaxOnlySwitch());
    }

    if (isRule) {
        wuxc::Button remove = ClickRow(Section(page, L""), L"\uE74D",
                                       T(sRemove), L"");
        remove.Click([](auto&&, auto&&) {
            g_matchBox = nullptr;
            g_rules.erase(g_rules.begin() + g_page);
            Commit();
            SelectPage(kAppsPage);
        });
    }
}

// Asks for the name first, so that no half-finished rule is ever created.
void ShowManualEntry(wuxc::Button const& anchor) {
    wuxc::Flyout fly = ListFlyout();
    winrt::weak_ref<wuxc::Flyout> weak = fly;

    wuxc::StackPanel panel;
    panel.Width(300);
    panel.Spacing(8);
    panel.Padding({8, 8, 8, 8});
    wuxc::TextBlock hint = Label(T(sMatchInfo), 12);
    hint.Opacity(0.7);
    panel.Children().Append(hint);

    wuxc::TextBox box;
    StyleTextBox(box);
    box.MaxLength(260);
    panel.Children().Append(box);

    wuxc::Button add;
    StyleButton(add);
    add.Content(winrt::box_value(winrt::hstring(T(sAdd))));
    add.HorizontalAlignment(wux::HorizontalAlignment::Right);
    add.MinWidth(96);
    add.IsEnabled(false);
    add.Opacity(0.4);
    panel.Children().Append(add);

    auto entered = [](wuxc::TextBox const& field) {
        std::wstring text{field.Text()};
        size_t first = text.find_first_not_of(L" \t");
        size_t last = text.find_last_not_of(L" \t");
        return first == std::wstring::npos ? std::wstring()
                                           : text.substr(first, last - first + 1);
    };
    auto confirm = [box, weak, entered]() {
        std::wstring name = entered(box);
        if (name.empty()) return;
        if (auto f = weak.get()) f.Hide();
        AddRule(name);
    };
    box.TextChanged([add, box, entered](auto&&, auto&&) {
        bool valid = !entered(box).empty();
        add.IsEnabled(valid);
        add.Opacity(valid ? 1.0 : 0.4);
    });
    box.KeyDown([confirm](auto&&, auto const& args) {
        if (args.Key() == winrt::Windows::System::VirtualKey::Enter) confirm();
    });
    add.Click([confirm](auto&&, auto&&) { confirm(); });
    fly.Opened([box](auto&&, auto&&) {
        box.Focus(wux::FocusState::Programmatic);
    });
    fly.Content(panel);
    fly.ShowAt(anchor);
}

void AppsPage(wuxc::StackPanel const& page) {
    wuxc::StackPanel list = Section(page, T(sYourApps));
    for (int i = 0; i < (int)g_rules.size(); i++) {
        ClickRow(list, RuleGlyph(g_rules[i].match), g_rules[i].match, L"")
            .Click([i](auto&&, auto&&) { SelectPage(i); });
    }
    if (g_rules.empty()) Row(list, L"\uE946", T(sNoApps), L"", nullptr);

    wuxc::StackPanel add = Section(page, T(sAddApp));
    wuxc::Button pick = ClickRow(add, L"pick", T(sPick), T(sPickInfo));
    pick.ClickMode(wuxc::ClickMode::Press);
    pick.Click([](auto&& sender, auto&&) {
        sender.template as<wuxc::Button>().Content(
            RowContent(L"pick", T(sPicking), L"", nullptr));
        SetTimer(g_window, kPickTimer, 30, nullptr);
    });
    ClickRow(add, L"\uE71D", T(sRunning), T(sRunningInfo))
        .Click([](auto&& sender, auto&&) {
            ShowRunningApps(sender.template as<wuxc::Button>());
        });
    ClickRow(add, L"\uE70F", T(sManual), T(sManualInfo))
        .Click([](auto&& sender, auto&&) {
            ShowManualEntry(sender.template as<wuxc::Button>());
        });
}

void StoredCombo(wuxc::StackPanel const& card, PCWSTR glyph, int title,
                 PCWSTR key, const std::vector<std::wstring>& items) {
    Row(card, glyph, T(title), L"",
        Combo(items, Wh_GetIntValue(key, 0), [key](int index) {
            Wh_SetIntValue(key, index);
            PostRebuild();
        }));
}

void AppearancePage(wuxc::StackPanel const& page) {
    wuxc::StackPanel card = Section(page, T(sWindow));
    StoredCombo(card, L"brush", sTheme, L"uiTheme",
                {T(sSystem), T(sLight), T(sDark)});
    StoredCombo(card, L"\uF5EF", sMaterial, L"uiMaterial",
                {L"Mica", T(sAcrylic), T(sSolid)});
    StoredCombo(card, L"\uF2B7", sLanguage, L"uiLanguage",
                {T(sSystem), L"English", L"Deutsch", L"Français", L"Español",
                 L"Italiano"});
}

wuxc::Button KeyButton(PCWSTR key, DWORD fallback) {
    wuxc::Button button;
    StyleButton(button);
    button.MinWidth(190);
    button.Padding({11, 5, 11, 6});
    button.Content(winrt::box_value(winrt::hstring(
        ShortcutText(ReadShortcut(key, fallback), T(sOff)))));
    wuxc::ToolTipService::SetToolTip(
        button, winrt::box_value(winrt::hstring(T(sRecordHelp))));
    button.Click([key](auto&& sender, auto&&) {
        StopRecording();
        // Registered shortcuts would fire instead of being recorded.
        UnregisterHotKey(g_control, 1);
        UnregisterHotKey(g_control, 2);
        g_recording = key;
        g_recordMods = 0;
        g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc,
                                      GetModuleHandleW(nullptr), 0);
        sender.template as<wuxc::Button>().Content(
            winrt::box_value(winrt::hstring(T(sPress))));
    });
    return button;
}

void ShortcutsPage(wuxc::StackPanel const& page) {
    wuxc::StackPanel keys = Section(page, T(sShortcuts));
    wuxc::TextBlock current = Label(ShortcutText(g_openHotkey, T(sOff)));
    current.Opacity(0.7);
    Row(keys, L"\uE765", T(sOpenKey),
        T(g_shortcutTaken[1] ? sInUse : sOpenInfo), current);
    Row(keys, L"pick", T(sAddKey), T(g_shortcutTaken[0] ? sInUse : sKeyInfo),
        KeyButton(L"addKey", kDefaultAddKey));

    const std::vector<int> delays = {0, 100, 300, 500, 1000};
    std::vector<std::wstring> items;
    int selected = 2;
    for (int i = 0; i < (int)delays.size(); i++) {
        items.push_back(std::to_wstring(delays[i]) + L" ms");
        if (delays[i] == g_taskbarDelay) selected = i;
    }
    Row(Section(page, T(sBehavior)), L"\uE916", T(sDelay), T(sDelayInfo),
        Combo(items, selected, [delays](int index) {
            g_taskbarDelay = delays[index];
            Wh_SetIntValue(L"taskbarDelay", g_taskbarDelay);
        }));
}

void NavItem(wuxc::StackPanel const& list, PCWSTR glyph, int title, int page,
             bool selected) {
    wuxc::StackPanel content;
    content.Orientation(wuxc::Orientation::Horizontal);
    wuxc::Border pill;
    pill.Width(3);
    pill.Height(16);
    pill.CornerRadius({2, 2, 2, 2});
    pill.Margin({0, 0, 10, 0});
    if (selected) pill.Background(Accent());
    content.Children().Append(pill);
    wuxc::FontIcon icon = Glyph(glyph);
    icon.Margin({0, 0, 14, 0});
    content.Children().Append(icon);
    content.Children().Append(Label(T(title)));

    wuxc::Button button;
    button.Content(content);
    button.Height(36);
    button.Margin({8, 2, 8, 2});
    button.Padding({2, 0, 8, 0});
    StyleButton(button, true);
    button.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    button.HorizontalContentAlignment(wux::HorizontalAlignment::Left);
    button.Background(Shade(selected ? 10 : 0));
    button.Click([page](auto&&, auto&&) { SelectPage(page); });
    list.Children().Append(button);
}

void NavHeading(wuxc::StackPanel const& list, int title) {
    wuxc::TextBlock head = Label(T(title), 12);
    head.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
    head.Opacity(0.6);
    head.Margin({22, 14, 0, 6});
    list.Children().Append(head);
}

wux::UIElement BuildSidebar() {
    wuxc::StackPanel list;
    NavHeading(list, sRules);
    NavItem(list, L"\uE70C", sGlobal, -1, g_page == -1);
    NavItem(list, L"\uE71D", sApps, kAppsPage,
            g_page == kAppsPage || g_page >= 0);
    NavHeading(list, sWindow);
    NavItem(list, L"\uE790", sAppearance, kAppearancePage,
            g_page == kAppearancePage);
    NavItem(list, L"\uE765", sShortcuts, kShortcutsPage,
            g_page == kShortcutsPage);
    return list;
}

// The same effect Windows uses for Mica and Acrylic, over the solid color which
// Windows shows while a window is inactive. So it matches the title bar.
wux::UIElement BuildBackground() {
    bool dark = UiDark();
    int material = Wh_GetIntValue(L"uiMaterial", 0);
    BYTE base = dark ? 32 : 243;
    wuxc::Grid back;
    back.Background(Brush(255, base, base, base));
    g_sprite = nullptr;
    if (material == 2) return back;
    try {
        wuxc::Border host;
        auto compositor =
            wuxh::ElementCompositionPreview::GetElementVisual(host)
                .Compositor();
        auto brush = MakeXsMicaBrush(
            compositor, GetXsMaterialRecipe(material == 0 ? 2 : 3, !dark),
            material == 1);
        if (brush) {
            g_sprite = compositor.CreateSpriteVisual();
            g_sprite.RelativeSizeAdjustment({1.0f, 1.0f});
            g_sprite.Brush(brush);
            g_sprite.Opacity(GetForegroundWindow() == g_window ? 1.0f : 0.0f);
            wuxh::ElementCompositionPreview::SetElementChildVisual(host,
                                                                   g_sprite);
            back.Children().Append(host);
        }
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"Backdrop effect not available: %s", error.message().c_str());
    }
    return back;
}

// The title bar shows the title but no icon, the taskbar keeps the icon.
void HideTitleBarIcon(HWND hwnd) {
    using SetAttributeFn = HRESULT(WINAPI*)(HWND, int, void*, DWORD);
    HMODULE theme = LoadLibraryExW(L"uxtheme.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto set = theme ? (SetAttributeFn)GetProcAddress(theme,
                                                      "SetWindowThemeAttribute")
                     : nullptr;
    if (!set) return;
    struct { DWORD flags, mask; } options{2, 3};  // WTNCA_NODRAWICON
    set(hwnd, 1 /*WTA_NONCLIENT*/, &options, sizeof(options));
}

void Rebuild() {
    if (!g_source) return;
    RefreshUiSettings();
    try {
        BOOL dark = UiDark();
        DwmSetWindowAttribute(g_window, kAttrDark, &dark, sizeof(dark));
        int material = Wh_GetIntValue(L"uiMaterial", 0);
        DWORD type = material == 0 ? 2 : material == 1 ? 3 : 1;
        DwmSetWindowAttribute(g_window, kAttrBackdrop, &type, sizeof(type));
        // No separate title bar color, so that the material continues there.
        COLORREF caption = material != 2 ? 0xFFFFFFFE
                           : dark        ? RGB(32, 32, 32)
                                         : RGB(243, 243, 243);
        DwmSetWindowAttribute(g_window, kAttrCaption, &caption,
                              sizeof(caption));

        g_matchBox = nullptr;

        wuxc::Grid root;
        root.RequestedTheme(dark ? wux::ElementTheme::Dark
                                 : wux::ElementTheme::Light);
        wuxc::ColumnDefinition left, right;
        left.Width({220, wux::GridUnitType::Pixel});
        right.Width({1, wux::GridUnitType::Star});
        root.ColumnDefinitions().Append(left);
        root.ColumnDefinitions().Append(right);

        wux::UIElement back = BuildBackground();
        wuxc::Grid::SetColumnSpan(back.as<wux::FrameworkElement>(), 2);
        root.Children().Append(back);
        root.Children().Append(BuildSidebar());

        wuxc::StackPanel page;
        page.Margin({24, 8, 24, 24});
        page.MaxWidth(760);

        if (g_page >= 0) {
            wuxc::Button crumb;
            crumb.Content(winrt::box_value(
                winrt::hstring(std::wstring(L"‹  ") + T(sApps))));
            StyleButton(crumb, true);
            crumb.Padding({6, 4, 8, 4});
            crumb.Click([](auto&&, auto&&) { SelectPage(kAppsPage); });
            page.Children().Append(crumb);
        }
        std::wstring title = g_page >= 0 ? g_rules[g_page].match
                             : g_page == kAppsPage       ? T(sApps)
                             : g_page == kAppearancePage ? T(sAppearance)
                             : g_page == kShortcutsPage  ? T(sShortcuts)
                                                         : T(sGlobal);
        g_pageTitle = Label(title, 28);
        g_pageTitle.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
        page.Children().Append(g_pageTitle);
        if (g_page == -1 || g_page == kAppsPage) {
            wuxc::TextBlock info =
                Label(T(g_page == -1 ? sGlobalInfo : sAppsInfo), 12);
            info.Opacity(0.6);
            page.Children().Append(info);
        }

        if (g_page == kAppsPage) {
            AppsPage(page);
        } else if (g_page == kAppearancePage) {
            AppearancePage(page);
        } else if (g_page == kShortcutsPage) {
            ShortcutsPage(page);
        } else {
            RulePage(page);
        }
        wuxc::ScrollViewer scroll;
        scroll.Content(page);
        wuxc::Grid::SetColumn(scroll, 1);
        root.Children().Append(scroll);

        g_source.Content(root);
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"Building the window failed: 0x%08X %s", error.code().value,
               error.message().c_str());
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_SIZE:
            if (g_island) {
                MoveWindow(g_island, 0, 0, LOWORD(lParam), HIWORD(lParam),
                           TRUE);
            }
            return 0;
        case WM_ACTIVATE:
            if (g_sprite) {
                g_sprite.Opacity(LOWORD(wParam) == WA_INACTIVE ? 0.0f : 1.0f);
            }
            if (LOWORD(wParam) == WA_INACTIVE && g_keyHook) {
                PostMessageW(g_control, kReloadMessageNoShow, 0, 0);
            }
            break;
        case WM_SETFOCUS:
            if (g_island) SetFocus(g_island);
            return 0;
        case WM_TIMER:
            if (wParam == kPickTimer) {
                int button =
                    GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
                if (GetAsyncKeyState(VK_ESCAPE) < 0) {
                    KillTimer(hwnd, kPickTimer);
                    PostRebuild();
                } else if (GetAsyncKeyState(button) >= 0) {
                    KillTimer(hwnd, kPickTimer);
                    AddRule(NameUnderCursor());
                    PostRebuild();
                } else {
                    SetCursor(LoadCursorW(nullptr, IDC_CROSS));
                }
            }
            return 0;
        case WM_GETMINMAXINFO: {
            int dpi = GetDpiForWindow(hwnd);
            ((MINMAXINFO*)lParam)->ptMinTrackSize = {MulDiv(760, dpi, 96),
                                                     MulDiv(520, dpi, 96)};
            return 0;
        }
        case WM_DPICHANGED: {
            RECT* r = (RECT*)lParam;
            SetWindowPos(hwnd, nullptr, r->left, r->top, r->right - r->left,
                         r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
            return 0;
        }
        case WM_DESTROY:
            StopRecording();
            CommitMatch();
            g_matchBox = nullptr;
            g_pageTitle = nullptr;
            g_sprite = nullptr;
            if (g_source) g_source.Close();
            g_source = nullptr;
            g_island = nullptr;
            g_window = nullptr;
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// The mod's icon is drawn at runtime: a window on a blue tile, with a light and
// a dark half.
HICON CreateAppIcon(int size) {
    BITMAPINFO info = {};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), size, -size, 1, 32, BI_RGB};
    DWORD* pixels = nullptr;
    HBITMAP color = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS,
                                     (void**)&pixels, nullptr, 0);
    if (!color) return LoadIconW(nullptr, IDI_APPLICATION);

    int radius = size / 5;
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            // Distance to the nearest corner circle center, for round corners.
            int dx = x < radius ? radius - x
                                : (x >= size - radius ? x - (size - radius - 1)
                                                      : 0);
            int dy = y < radius ? radius - y
                                : (y >= size - radius ? y - (size - radius - 1)
                                                      : 0);
            if (dx * dx + dy * dy > radius * radius) continue;
            DWORD argb = 0xFF0067C0;
            if (x >= size / 6 && x < size - size / 6 && y >= size / 5 &&
                y < size - size / 5) {
                if (y < size * 2 / 5) argb = 0xFF9FD0F5;
                else argb = x < size / 2 ? 0xFFFFFFFF : 0xFF202020;
            }
            pixels[y * size + x] = argb;
        }
    }

    HBITMAP mask = CreateBitmap(size, size, 1, 1, nullptr);
    ICONINFO icon = {TRUE, 0, 0, mask, color};
    HICON result = CreateIconIndirect(&icon);
    DeleteObject(mask);
    DeleteObject(color);
    return result;
}

HICON g_iconBig, g_iconSmall;

// A separate app ID gives the window its own taskbar button instead of being
// grouped with Windhawk.
void SetWindowIdentity(HWND hwnd) {
    constexpr PROPERTYKEY kAppId = {
        {0x9F4C2855, 0x9F79, 0x4B39,
         {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}},
        5};
    IPropertyStore* store = nullptr;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&store)))) {
        WCHAR id[] = L"TomberWolf.PerAppThemes";
        PROPVARIANT value = {};
        value.vt = VT_LPWSTR;
        value.pwszVal = id;
        store->SetValue(kAppId, value);
        store->Release();
    }
    SendMessageW(hwnd, WM_SETICON, ICON_BIG, (LPARAM)g_iconBig);
    SendMessageW(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)g_iconSmall);
}

void OpenWindow() {
    if (g_window) {
        ShowWindow(g_window, SW_RESTORE);
        SetForegroundWindow(g_window);
        return;
    }
    RefreshUiSettings();
    try {
        if (!g_xaml) {
            g_xaml = wuxh::WindowsXamlManager::InitializeForCurrentThread();
        }
        g_window = CreateWindowExW(
            0, L"PerAppThemes.Window", L"Per-App Themes",
            WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 100, 100,
            nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (!g_window) return;
        SetWindowIdentity(g_window);
        HideTitleBarIcon(g_window);
        g_source = wuxh::DesktopWindowXamlSource();
        auto native = g_source.as<IDesktopWindowXamlSourceNative>();
        winrt::check_hresult(native->AttachToWindow(g_window));
        winrt::check_hresult(native->get_WindowHandle(&g_island));
        int dpi = GetDpiForWindow(g_window);
        SetWindowPos(g_window, nullptr, 0, 0, MulDiv(940, dpi, 96),
                     MulDiv(756, dpi, 96), SWP_NOMOVE | SWP_NOZORDER);
        RECT rc;
        GetClientRect(g_window, &rc);
        SetWindowPos(g_island, nullptr, 0, 0, rc.right, rc.bottom,
                     SWP_SHOWWINDOW | SWP_NOZORDER);
        g_page = -1;
        Rebuild();
        ShowWindow(g_window, SW_SHOWNORMAL);
        SetForegroundWindow(g_window);
    } catch (winrt::hresult_error const& error) {
        if (g_window) DestroyWindow(g_window);
        WCHAR code[16];
        swprintf_s(code, L"0x%08X", (unsigned)error.code().value);
        std::wstring text = L"Opening the window failed: ";
        text += code;
        text += L" ";
        text += error.message().c_str();
        MessageBoxW(nullptr, text.c_str(), L"Per-App Themes",
                    MB_ICONWARNING | MB_SETFOREGROUND);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Tray icon, hotkey and worker thread

void RegisterModHotkeys() {
    StopRecording();
    const DWORD keys[] = {g_hotkey, g_openHotkey};
    for (int id = 1; id <= 2; id++) {
        UnregisterHotKey(g_control, id);
        DWORD value = keys[id - 1];
        g_shortcutTaken[id - 1] =
            LOWORD(value) &&
            !RegisterHotKey(g_control, id, HIWORD(value) | MOD_NOREPEAT,
                            LOWORD(value));
        if (g_shortcutTaken[id - 1]) {
            Wh_Log(L"Shortcut %s is in use", ShortcutText(value, L"").c_str());
        }
    }
}

LRESULT CALLBACK ControlProc(HWND hwnd, UINT msg, WPARAM wParam,
                             LPARAM lParam) {
    if (msg == kOpenMessage) {
        OpenWindow();
    } else if (msg == kRecordedMessage) {
        if (wParam != (WPARAM)-1) {
            Wh_SetIntValue((PCWSTR)lParam, (int)wParam);
        }
        LoadSettings();
        RegisterModHotkeys();
        ApplyAll();
        Rebuild();
    } else if (msg == WM_HOTKEY && wParam == 2) {
        OpenWindow();
    } else if (msg == WM_HOTKEY) {
        std::wstring name = NameUnderCursor();
        OpenWindow();
        if (g_window) AddRule(name);
    } else if (msg == kReloadMessage) {
        LoadSettings();
        RegisterModHotkeys();
        ApplyAll();
    } else if (msg == kReloadMessageNoShow) {
        RegisterModHotkeys();  // Also ends the recording.
        Rebuild();
    } else if (msg == kRebuildMessage) {
        Rebuild();
    } else if (msg == WM_ENDSESSION && wParam) {
        RestoreTaskbar(kNoBroadcast);  // The value would stay until next time.
    } else if (msg == WM_CLOSE) {
        EndMenu();
        if (g_window) DestroyWindow(g_window);
        DestroyWindow(hwnd);
        PostQuitMessage(0);
    } else {
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    return 0;
}

DWORD WINAPI WorkerThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    g_iconBig = CreateAppIcon(GetSystemMetrics(SM_CXICON));
    g_iconSmall = CreateAppIcon(GetSystemMetrics(SM_CXSMICON));

    WNDCLASSW wc = {};
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpfnWndProc = ControlProc;
    wc.lpszClassName = L"PerAppThemes.Control";
    RegisterClassW(&wc);
    wc.lpfnWndProc = WindowProc;
    wc.lpszClassName = L"PerAppThemes.Window";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = g_iconBig;
    RegisterClassW(&wc);
    g_control = CreateWindowExW(0, L"PerAppThemes.Control", L"", WS_POPUP,
                                0, 0, 0, 0, nullptr, nullptr, wc.hInstance,
                                nullptr);
    SetEvent(g_ready);
    if (!g_control) return 1;

    RestoreTaskbar(kSyncBroadcast);  // Left over if the process was killed.
    LoadSettings();
    LoadRules();
    RegisterModHotkeys();

    constexpr DWORD flags = WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS;
    HWINEVENTHOOK hooks[] = {
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                        nullptr, WinEventProc, 0, 0, flags),
        SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_SHOW, nullptr,
                        WinEventProc, 0, 0, flags),
    };
    ApplyAll();
    if (!Wh_GetIntValue(L"opened", 0)) {  // First start.
        Wh_SetIntValue(L"opened", 1);
        PostMessageW(g_control, kOpenMessage, 0, 0);
    }

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        // Needed for keyboard navigation and text input inside the island.
        BOOL handled = FALSE;
        if (g_source) {
            if (auto native = g_source.try_as<IDesktopWindowXamlSourceNative2>()) {
                native->PreTranslateMessage(&msg, &handled);
            }
        }
        if (handled) continue;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    for (HWINEVENTHOOK hook : hooks) {
        if (hook) UnhookWinEvent(hook);
    }
    if (g_locationHook) UnhookWinEvent(g_locationHook);
    if (g_timer) KillTimer(nullptr, g_timer);
    RestoreAll();
    DestroyIcon(g_iconBig);
    DestroyIcon(g_iconSmall);
    if (g_xaml) g_xaml.Close();
    g_xaml = nullptr;
    CoUninitialize();
    return 0;
}

// The window attributes and XAML Islands in the shell need Windows 11.
bool IsWindows11() {
    using RtlGetVersionFn = LONG(WINAPI*)(OSVERSIONINFOW*);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    auto getVersion =
        ntdll ? (RtlGetVersionFn)GetProcAddress(ntdll, "RtlGetVersion") : nullptr;
    OSVERSIONINFOW info = {sizeof(info)};
    return getVersion && getVersion(&info) == 0 && info.dwBuildNumber >= 22000;
}

BOOL WhTool_ModInit() {
    if (!IsWindows11()) {
        Wh_Log(L"This mod requires Windows 11");
        return FALSE;
    }
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_ready) return FALSE;
    g_thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    if (g_thread) WaitForSingleObject(g_ready, INFINITE);
    CloseHandle(g_ready);
    return g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    PostMessageW(g_control, kReloadMessage, 0, 0);
}

void WhTool_ModUninit() {
    PostMessageW(g_control, WM_CLOSE, 0, 0);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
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
}// ==WindhawkMod==
// @id              per-app-themes
// @name            Per-App Themes
// @description     Individual look for every app: corner radius, light or dark theme, title bar with its own color, and a matching taskbar while the app is focused
// @version         1.0.0
// @author          TomberWolf
// @github          https://github.com/TomberWolf
// @include         explorer.exe
// @license         MIT
// @architecture    x86-64
// @compilerOptions -luser32 -lgdi32 -ldwmapi -ladvapi32 -lshell32 -lole32 -loleaut32 -lruntimeobject -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Per-App Themes
The look of apps can be customized individually: corner radius, theme of the
app (dark / light), title bar including its own color, and, matching that, the
taskbar as soon as the app is in focus.

All settings are in the mod's own window, with rules for single apps and global
defaults. The window opens by itself the first time. After that, press
Win+Ctrl+Alt+S to open it, a shortcut which can be changed in the settings
here in Windhawk. Win+Ctrl+Alt+R adds the window under the mouse pointer as a
new app, which can be changed in the settings window.

|![Image](https://raw.githubusercontent.com/TomberWolf/assets/refs/heads/main/windhawk-mods/per-app-themes/settings-app.png  "App Settings") | ![Image](https://raw.githubusercontent.com/TomberWolf/assets/refs/heads/main/windhawk-mods/per-app-themes/animation-taskbar-change.gif  "Taskbar Change On Click") |
|--|--|

* "Inherit" (apps only) uses the global value. The taskbar theme is set per app
  only.
* "Default" means the mod does not touch this property.
* An app is matched by its executable name or its window class.
* The taskbar theme is a system-wide Windows setting ("Windows mode") and
  follows the focused window, on all monitors. Optionally it only changes while
  the app is maximized or in full screen, for example for video players.
* Apps drawing their own title bar may ignore title bar, color and backdrop.
* The appearance of elevated (administrator) windows can't be changed.
* Window attributes are reset when the mod is disabled.
* The taskbar theme is written to the registry, because Windows offers no other
  way. It is restored when the app loses the focus, when the mod is disabled and
  when you sign out. After a crash it is restored the next time the mod runs.

Requires Windows 11 (22H2 or later for the backdrop effect).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- openShortcut: Win+Ctrl+Alt+S
  $name: Shortcut to open the settings window
  $description: >-
    Everything else is set in the mod's own settings window, which opens by
    itself on the first start. Use this shortcut to open it again. Format: Ctrl,
    Alt, Shift and/or Win plus one key, joined by +, for example Win+Ctrl+Alt+S
    or Ctrl+Shift+F9.
*/
// ==/WindhawkModSettings==

// Inspired by Mica For Everyone (https://github.com/MicaForEveryone/MicaForEveryone).

#undef GetCurrentTime

#include <unknwn.h>
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>

#include <windows.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#include <dwmapi.h>
#include <objbase.h>
#include <propsys.h>
#include <sddl.h>
#include <shellapi.h>

#include <algorithm>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

constexpr DWORD kAttrDark = 20;
constexpr DWORD kAttrCorner = 33;
constexpr DWORD kAttrCaption = 35;
constexpr DWORD kAttrText = 36;
constexpr DWORD kAttrBackdrop = 38;
constexpr DWORD kColorDefault = 0xFFFFFFFF;

constexpr PCWSTR kPersonalize =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

enum { kTitleBar, kBackdrop, kCorners, kTaskbar, kFields };
const std::vector<PCWSTR> kOptions[kFields] = {
    {L"Default", L"System", L"Light", L"Dark"},
    {L"Default", L"None", L"Mica", L"Acrylic", L"Mica Alt"},
    {L"Default", L"Square", L"Rounded", L"Rounded small"},
    {L"Default", L"Light", L"Dark"}};

// values: index into kOptions, -1 = inherit. color: "#RRGGBB", "none" or ""
// (inherit).
struct Rule {
    std::wstring match;
    int values[kFields] = {-1, -1, -1, -1};
    std::wstring color;
    int maxOnly = -1;  // Taskbar theme only while maximized: -1 inherit, 0, 1.
};

// All of this state is only used on the worker thread.
Rule g_global = {L"*", {0, 0, 0, 0}, L"none", 0};
std::vector<Rule> g_rules;
int g_taskbarDelay;
DWORD g_hotkey, g_openHotkey;
bool g_shortcutTaken[2];  // Add, open: already used by another app.
std::map<HWND, std::map<DWORD, DWORD>> g_originals;
UINT_PTR g_timer;

HWND g_control;   // Hidden window for the tray icon, hotkey and commands.
HWND g_window;    // Settings window.
int g_page = -1;  // -1 = Global, otherwise a rule index.

HANDLE g_thread;
HANDLE g_ready;

constexpr UINT kReloadMessage = WM_APP + 1;
constexpr UINT kRebuildMessage = WM_APP + 2;
constexpr UINT kReloadMessageNoShow = WM_APP + 3;
constexpr UINT kOpenMessage = WM_APP + 4;
constexpr UINT kRecordedMessage = WM_APP + 5;

////////////////////////////////////////////////////////////////////////////////
// Shortcut recorder

HHOOK g_keyHook;
PCWSTR g_recording;  // Storage name of the shortcut being recorded.
UINT g_recordMods;

// Stored as modifiers in the high word and the key in the low word.
DWORD ReadShortcut(PCWSTR name, DWORD fallback) {
    return Wh_GetIntValue(name, fallback);
}

const DWORD kDefaultAddKey = MAKELONG(L'R', MOD_WIN | MOD_CONTROL | MOD_ALT);

std::wstring ShortcutText(DWORD value, PCWSTR off) {
    if (!LOWORD(value)) return off;
    std::wstring text;
    UINT mods = HIWORD(value);
    if (mods & MOD_WIN) text += L"Win + ";
    if (mods & MOD_CONTROL) text += L"Ctrl + ";
    if (mods & MOD_ALT) text += L"Alt + ";
    if (mods & MOD_SHIFT) text += L"Shift + ";
    UINT key = LOWORD(value);
    LONG scan = MapVirtualKeyW(key, MAPVK_VK_TO_VSC) << 16;
    if (key >= VK_PRIOR && key <= VK_DELETE) scan |= 1 << 24;  // Extended.
    WCHAR name[32] = L"";
    GetKeyNameTextW(scan, name, ARRAYSIZE(name));
    return text + (*name ? std::wstring(name) : std::to_wstring(key));
}

void StopRecording() {
    if (g_keyHook) UnhookWindowsHookEx(g_keyHook);
    g_keyHook = nullptr;
    g_recording = nullptr;
}

// Swallows all keys while recording, so that Windows shortcuts can be recorded
// too. The window stops the recording when it loses the focus.
LRESULT CALLBACK KeyboardProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code != HC_ACTION || !g_recording) {
        return CallNextHookEx(nullptr, code, wParam, lParam);
    }
    DWORD key = ((KBDLLHOOKSTRUCT*)lParam)->vkCode;
    bool down = wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN;
    UINT mod = key == VK_LWIN || key == VK_RWIN               ? MOD_WIN
               : key == VK_LCONTROL || key == VK_RCONTROL     ? MOD_CONTROL
               : key == VK_LMENU || key == VK_RMENU           ? MOD_ALT
               : key == VK_LSHIFT || key == VK_RSHIFT         ? MOD_SHIFT
                                                              : 0;
    if (mod) {
        g_recordMods = down ? g_recordMods | mod : g_recordMods & ~mod;
    } else if (down) {
        // Shift alone isn't enough, it would take over normal typing.
        bool usable = g_recordMods & (MOD_WIN | MOD_CONTROL | MOD_ALT);
        if (key == VK_ESCAPE || key == VK_BACK || usable) {
            // The value is stored by the control window, the hook has to be
            // fast. -1 means that nothing is stored.
            WPARAM value = key == VK_ESCAPE ? (WPARAM)-1
                           : key == VK_BACK ? 0
                                            : MAKELONG(key, g_recordMods);
            PostMessageW(g_control, kRecordedMessage, value,
                         (LPARAM)g_recording);
            g_recording = nullptr;  // Unhooked by the message.
        }
    }
    return 1;
}

////////////////////////////////////////////////////////////////////////////////
// Storage

std::wstring RuleToString(const Rule& r) {
    std::wstring s = r.match;
    for (int v : r.values) s += L'\t' + std::to_wstring(v);
    return s + L'\t' + r.color + L'\t' + std::to_wstring(r.maxOnly);
}

bool RuleFromString(const std::wstring& s, Rule* r) {
    std::vector<std::wstring> parts(1);
    for (wchar_t c : s) {
        if (c == L'\t') parts.emplace_back();
        else parts.back() += c;
    }
    if (parts.size() != kFields + 3 || parts[0].empty()) return false;
    r->match = parts[0];
    for (int i = 0; i < kFields; i++) {
        int v = _wtoi(parts[i + 1].c_str());
        r->values[i] = v >= -1 && v < (int)kOptions[i].size() ? v : -1;
    }
    r->color = parts[kFields + 1];
    r->maxOnly = _wtoi(parts[kFields + 2].c_str());
    if (r->maxOnly < -1 || r->maxOnly > 1) r->maxOnly = -1;
    return true;
}

std::wstring ReadValue(const std::wstring& name) {
    WCHAR buffer[512] = L"";
    Wh_GetStringValue(name.c_str(), buffer, ARRAYSIZE(buffer));
    return buffer;
}

void LoadRules() {
    Rule rule;
    if (RuleFromString(ReadValue(L"global"), &rule)) g_global = rule;
    g_global.values[kTaskbar] = 0;  // Defined by Windows, set per app only.
    g_global.maxOnly = 0;
    int count = Wh_GetIntValue(L"ruleCount", 0);
    for (int i = 0; i < count; i++) {
        if (RuleFromString(ReadValue(L"rule" + std::to_wstring(i)), &rule)) {
            g_rules.push_back(rule);
        }
    }
}

void SaveRules() {
    Wh_SetStringValue(L"global", RuleToString(g_global).c_str());
    int old = Wh_GetIntValue(L"ruleCount", 0);
    int count = (int)g_rules.size();
    for (int i = 0; i < count; i++) {
        Wh_SetStringValue((L"rule" + std::to_wstring(i)).c_str(),
                          RuleToString(g_rules[i]).c_str());
    }
    for (int i = count; i < old; i++) {
        Wh_DeleteValue((L"rule" + std::to_wstring(i)).c_str());
    }
    Wh_SetIntValue(L"ruleCount", count);
}

std::wstring TrimAndLower(const std::wstring& text) {
    size_t begin = text.find_first_not_of(L" \t");
    if (begin == std::wstring::npos)
        return L"";
    size_t end = text.find_last_not_of(L" \t");

    std::wstring result = text.substr(begin, end - begin + 1);
    for (auto& c : result) {
        c = (WCHAR)towlower(c);
    }
    return result;
}

// |name| must already be trimmed and lower-case. Returns 0 if unknown.
UINT VirtualKeyFromName(const std::wstring& name) {
    if (name.size() == 1) {
        WCHAR c = name[0];
        if (c >= L'a' && c <= L'z')
            return (UINT)(c - L'a' + L'A');
        if (c >= L'0' && c <= L'9')
            return (UINT)c;
        return 0;
    }

    if (name[0] == L'f' && name.size() <= 3) {
        int number = 0;
        bool allDigits = true;
        for (size_t i = 1; i < name.size(); i++) {
            if (name[i] < L'0' || name[i] > L'9') {
                allDigits = false;
                break;
            }
            number = number * 10 + (name[i] - L'0');
        }
        if (allDigits && number >= 1 && number <= 24) {
            return VK_F1 + (UINT)(number - 1);
        }
    }

    static const struct {
        const WCHAR* name;
        UINT vk;
    } kNamedKeys[] = {
        // clang-format off
        {L"space", VK_SPACE},
        {L"tab", VK_TAB},
        {L"enter", VK_RETURN},
        {L"return", VK_RETURN},
        {L"backspace", VK_BACK},
        {L"esc", VK_ESCAPE},
        {L"escape", VK_ESCAPE},
        {L"insert", VK_INSERT},
        {L"ins", VK_INSERT},
        {L"delete", VK_DELETE},
        {L"del", VK_DELETE},
        {L"home", VK_HOME},
        {L"end", VK_END},
        {L"pageup", VK_PRIOR},
        {L"pgup", VK_PRIOR},
        {L"pagedown", VK_NEXT},
        {L"pgdn", VK_NEXT},
        {L"up", VK_UP},
        {L"down", VK_DOWN},
        {L"left", VK_LEFT},
        {L"right", VK_RIGHT},
        {L"pause", VK_PAUSE},
        {L"scrolllock", VK_SCROLL},
        {L"printscreen", VK_SNAPSHOT},
        {L"prtsc", VK_SNAPSHOT},
        // clang-format on
    };
    for (const auto& entry : kNamedKeys) {
        if (name == entry.name)
            return entry.vk;
    }

    return 0;
}

// A hotkey without modifiers takes that key away from every other app, so
// it's only allowed for keys that are rarely typed.
bool IsAllowedWithoutModifier(UINT vk) {
    return (vk >= VK_F13 && vk <= VK_F24) || vk == VK_PAUSE || vk == VK_SCROLL;
}

// Parses text such as "Win+Ctrl+Alt+B". Requires exactly one non-modifier key
// and at least one modifier (unless the key is allowed without one).
bool ParseHotkey(const std::wstring& text, UINT& modifiers, UINT& vk) {
    modifiers = 0;
    vk = 0;

    size_t start = 0;
    while (true) {
        size_t plus = text.find(L'+', start);
        std::wstring token = TrimAndLower(
            text.substr(start, plus == std::wstring::npos ? std::wstring::npos
                                                          : plus - start));

        if (token == L"ctrl" || token == L"control") {
            modifiers |= MOD_CONTROL;
        } else if (token == L"alt") {
            modifiers |= MOD_ALT;
        } else if (token == L"shift") {
            modifiers |= MOD_SHIFT;
        } else if (token == L"win" || token == L"windows") {
            modifiers |= MOD_WIN;
        } else {
            UINT key = token.empty() ? 0 : VirtualKeyFromName(token);
            if (!key || vk)
                return false;
            vk = key;
        }

        if (plus == std::wstring::npos)
            break;
        start = plus + 1;
    }

    return vk != 0 && (modifiers != 0 || IsAllowedWithoutModifier(vk));
}

void LoadSettings() {
    // The shortcut which opens the window lives in the Windhawk settings, as a
    // broken one could not be repaired in the window itself.
    PCWSTR text = Wh_GetStringSetting(L"openShortcut");
    UINT modifiers = 0, key = 0;
    if (!ParseHotkey(text, modifiers, key)) {
        Wh_Log(L"Invalid shortcut \"%s\", using Win+Ctrl+Alt+S", text);
        modifiers = MOD_WIN | MOD_CONTROL | MOD_ALT;
        key = L'S';
    }
    Wh_FreeStringSetting(text);
    g_openHotkey = MAKELONG(key, modifiers);
    g_hotkey = ReadShortcut(L"addKey", kDefaultAddKey);
    g_taskbarDelay = Wh_GetIntValue(L"taskbarDelay", 300);
}

////////////////////////////////////////////////////////////////////////////////
// Engine

std::wstring ProcessName(DWORD pid) {
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return L"";
    WCHAR path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    BOOL ok = QueryFullProcessImageNameW(process, 0, path, &size);
    CloseHandle(process);
    if (!ok) return L"";
    PCWSTR slash = wcsrchr(path, L'\\');
    return slash ? slash + 1 : path;
}

// Store apps are hosted by ApplicationFrameHost.exe, find the real process.
std::wstring WindowProcessName(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    std::wstring name = ProcessName(pid);
    if (_wcsicmp(name.c_str(), L"ApplicationFrameHost.exe") == 0) {
        HWND core = FindWindowExW(hwnd, nullptr, L"Windows.UI.Core.CoreWindow",
                                  nullptr);
        DWORD corePid = 0;
        if (core && GetWindowThreadProcessId(core, &corePid)) {
            name = ProcessName(corePid);
        }
    }
    return name;
}

std::wstring ClassName(HWND hwnd) {
    WCHAR name[256] = L"";
    GetClassNameW(hwnd, name, ARRAYSIZE(name));
    return name;
}

Rule EffectiveStyle(HWND hwnd) {
    std::wstring exe = WindowProcessName(hwnd);
    std::wstring cls = ClassName(hwnd);
    for (const Rule& rule : g_rules) {
        PCWSTR m = rule.match.c_str();
        if (_wcsicmp(m, exe.c_str()) != 0 && _wcsicmp(m, cls.c_str()) != 0 &&
            _wcsicmp((rule.match + L".exe").c_str(), exe.c_str()) != 0) {
            continue;
        }
        Rule s = rule;
        for (int i = 0; i < kFields; i++) {
            if (s.values[i] < 0) s.values[i] = g_global.values[i];
        }
        if (s.color.empty()) s.color = g_global.color;
        if (s.maxOnly < 0) s.maxOnly = g_global.maxOnly;
        return s;
    }
    return g_global;
}

DWORD ReadTheme(PCWSTR name) {
    DWORD value = 1;
    DWORD size = sizeof(value);
    RegGetValueW(HKEY_CURRENT_USER, kPersonalize, name, RRF_RT_REG_DWORD,
                 nullptr, &value, &size);
    return value;
}

// Sets an attribute and remembers the previous value. A null value restores it.
void SetAttr(HWND hwnd, DWORD attr, const DWORD* value, DWORD fallback) {
    auto& saved = g_originals[hwnd];
    auto it = saved.find(attr);
    if (!value) {
        if (it != saved.end()) {
            DwmSetWindowAttribute(hwnd, attr, &it->second, sizeof(DWORD));
            saved.erase(it);
        }
        return;
    }
    if (it == saved.end()) {
        DWORD original = fallback;
        if (FAILED(DwmGetWindowAttribute(hwnd, attr, &original,
                                         sizeof(original)))) {
            original = fallback;
        }
        saved[attr] = original;
    }
    HRESULT hr = DwmSetWindowAttribute(hwnd, attr, value, sizeof(DWORD));
    if (FAILED(hr)) {
        Wh_Log(L"Attribute %u failed for %p: 0x%08X", attr, hwnd, hr);
    }
}

bool ParseColor(const std::wstring& text, COLORREF* color) {
    if (text.size() != 7 || text[0] != L'#') return false;
    wchar_t* end = nullptr;
    unsigned long rgb = wcstoul(text.c_str() + 1, &end, 16);
    if (*end) return false;
    *color = RGB((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
    return true;
}

bool IsStylable(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId() || !IsWindowVisible(hwnd) ||
        GetAncestor(hwnd, GA_ROOT) != hwnd) {
        return false;
    }
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((style & WS_CHILD) || (exStyle & WS_EX_TOOLWINDOW)) return false;
    return (style & WS_CAPTION) == WS_CAPTION || (style & WS_THICKFRAME);
}

void ApplyWindow(HWND hwnd) {
    if (!IsStylable(hwnd)) return;
    Rule s = EffectiveStyle(hwnd);

    int t = s.values[kTitleBar];
    DWORD dark = t == 3 || (t == 1 && !ReadTheme(L"AppsUseLightTheme"));
    SetAttr(hwnd, kAttrDark, t ? &dark : nullptr, 0);

    // The option indexes match the DWM values.
    DWORD corner = s.values[kCorners];
    SetAttr(hwnd, kAttrCorner, corner ? &corner : nullptr, 0);
    DWORD backdrop = s.values[kBackdrop];
    SetAttr(hwnd, kAttrBackdrop, backdrop ? &backdrop : nullptr, 0);

    COLORREF color = 0;
    bool hasColor = ParseColor(s.color, &color);
    int luma = (GetRValue(color) * 299 + GetGValue(color) * 587 +
                GetBValue(color) * 114) / 1000;
    COLORREF text = luma > 140 ? RGB(0, 0, 0) : RGB(255, 255, 255);
    SetAttr(hwnd, kAttrCaption, hasColor ? &color : nullptr, kColorDefault);
    SetAttr(hwnd, kAttrText, hasColor ? &text : nullptr, kColorDefault);
}

// The saved values are stored per user, as the storage of a mod is shared by all
// sessions on the machine.
std::wstring StorageName(PCWSTR base) {
    static std::wstring sid;
    if (sid.empty()) {
        HANDLE token = nullptr;
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
            BYTE buffer[256];
            DWORD size = sizeof(buffer);
            PWSTR text = nullptr;
            if (GetTokenInformation(token, TokenUser, buffer, size, &size) &&
                ConvertSidToStringSidW(((TOKEN_USER*)buffer)->User.Sid,
                                       &text)) {
                sid = text;
                LocalFree(text);
            }
            CloseHandle(token);
        }
        if (sid.empty()) sid = L"user";
    }
    return std::wstring(base) + L"_" + sid;
}

enum BroadcastMode { kNoBroadcast, kAsyncBroadcast, kSyncBroadcast };

void Broadcast() {
    SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
                        (LPARAM)L"ImmersiveColorSet", SMTO_ABORTIFHUNG, 200,
                        nullptr);
}

DWORD WINAPI BroadcastThread(void*) {
    Broadcast();
    return 0;
}

// Slow windows must not block the settings window, so this runs on a thread.
void WriteTaskbarTheme(DWORD light, BroadcastMode mode) {
    if (ReadTheme(L"SystemUsesLightTheme") == light) return;
    RegSetKeyValueW(HKEY_CURRENT_USER, kPersonalize, L"SystemUsesLightTheme",
                    REG_DWORD, &light, sizeof(light));
    if (mode == kSyncBroadcast) {
        Broadcast();
    } else if (mode == kAsyncBroadcast) {
        if (HANDLE thread = CreateThread(nullptr, 0, BroadcastThread, nullptr, 0,
                                         nullptr)) {
            CloseHandle(thread);
        }
    }
}

// The original value is stored persistently, so that it survives a crash. It is
// only written back if nothing else has changed the value in the meantime.
void RestoreTaskbar(BroadcastMode mode = kAsyncBroadcast) {
    std::wstring original = StorageName(L"originalTheme");
    std::wstring applied = StorageName(L"appliedTheme");
    int value = Wh_GetIntValue(original.c_str(), -1);
    if (value < 0) return;
    int ours = Wh_GetIntValue(applied.c_str(), -1);
    if (ours < 0 || (int)ReadTheme(L"SystemUsesLightTheme") == ours) {
        WriteTaskbarTheme(value, mode);
    }
    Wh_DeleteValue(original.c_str());
    Wh_DeleteValue(applied.c_str());
}

bool IsMaximizedOrFullscreen(HWND hwnd) {
    if (IsZoomed(hwnd)) return true;
    // Borderless full screen windows aren't maximized, they cover the monitor.
    RECT rect;
    MONITORINFO info = {sizeof(info)};
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    if (!GetWindowRect(hwnd, &rect) || !GetMonitorInfoW(monitor, &info)) {
        return false;
    }
    return rect.left <= info.rcMonitor.left && rect.top <= info.rcMonitor.top &&
           rect.right >= info.rcMonitor.right &&
           rect.bottom >= info.rcMonitor.bottom;
}

HWND g_watchedWindow;  // Focused window whose size decides the taskbar.
bool g_watchedMaximized;
HWINEVENTHOOK g_locationHook;

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject,
                           LONG idChild, DWORD, DWORD);

// Location events are frequent, so they are only listened to for this window.
void WatchWindow(HWND hwnd) {
    if (hwnd == g_watchedWindow && (g_locationHook || !hwnd)) return;
    if (g_locationHook) UnhookWinEvent(g_locationHook);
    g_locationHook = nullptr;
    g_watchedWindow = hwnd;
    if (!hwnd) return;
    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(hwnd, &pid);
    g_locationHook =
        SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE,
                        nullptr, WinEventProc, pid, tid, WINEVENT_OUTOFCONTEXT);
}

void UpdateTaskbar() {
    HWND hwnd = GetForegroundWindow();
    if (!hwnd) return;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId()) return;

    // Keep the current theme while the shell's own UI has the focus.
    std::wstring cls = ClassName(hwnd);
    std::wstring exe = WindowProcessName(hwnd);
    for (PCWSTR shell : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
                         L"XamlExplorerHostIslandWindow",
                         L"TopLevelWindowForOverflowXamlIsland",
                         L"ForegroundStaging"}) {
        if (cls == shell) return;
    }
    for (PCWSTR shell : {L"StartMenuExperienceHost.exe", L"SearchHost.exe",
                         L"ShellExperienceHost.exe", L"ShellHost.exe"}) {
        if (_wcsicmp(exe.c_str(), shell) == 0) return;
    }

    Rule style = EffectiveStyle(hwnd);
    int theme = style.values[kTaskbar];
    WatchWindow(theme && style.maxOnly == 1 ? hwnd : nullptr);
    if (g_watchedWindow) {
        g_watchedMaximized = IsMaximizedOrFullscreen(hwnd);
        if (!g_watchedMaximized) theme = 0;
    }
    if (!theme) {
        RestoreTaskbar();
        return;
    }
    std::wstring original = StorageName(L"originalTheme");
    if (Wh_GetIntValue(original.c_str(), -1) < 0) {
        Wh_SetIntValue(original.c_str(), ReadTheme(L"SystemUsesLightTheme"));
    }
    Wh_SetIntValue(StorageName(L"appliedTheme").c_str(), theme == 1);
    WriteTaskbarTheme(theme == 1, kAsyncBroadcast);
}

// A timer callback also works while a menu or dialog runs its own loop.
void CALLBACK TaskbarTimer(HWND, UINT, UINT_PTR id, DWORD) {
    KillTimer(nullptr, id);
    g_timer = 0;
    UpdateTaskbar();
}

void ScheduleTaskbar() {
    if (g_timer) KillTimer(nullptr, g_timer);
    g_timer = SetTimer(nullptr, 0, g_taskbarDelay, TaskbarTimer);
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd,
                           LONG idObject, LONG idChild, DWORD, DWORD) {
    if (!hwnd || idObject != OBJID_WINDOW || idChild != CHILDID_SELF) return;
    if (event == EVENT_OBJECT_LOCATIONCHANGE) {
        if (hwnd == g_watchedWindow &&
            IsMaximizedOrFullscreen(hwnd) != g_watchedMaximized) {
            ScheduleTaskbar();
        }
        return;
    }
    if (event == EVENT_OBJECT_DESTROY) {
        g_originals.erase(hwnd);
        return;
    }
    ApplyWindow(hwnd);
    if (event == EVENT_SYSTEM_FOREGROUND) ScheduleTaskbar();
}

BOOL CALLBACK EnumApplyProc(HWND hwnd, LPARAM) {
    ApplyWindow(hwnd);
    return TRUE;
}

void ApplyAll() {
    EnumWindows(EnumApplyProc, 0);
    ScheduleTaskbar();
}

void RestoreAll() {
    for (const auto& [hwnd, attrs] : g_originals) {
        for (const auto& [attr, value] : attrs) {
            DwmSetWindowAttribute(hwnd, attr, &value, sizeof(value));
        }
    }
    g_originals.clear();
    RestoreTaskbar(kSyncBroadcast);
}

void Commit() {
    SaveRules();
    ApplyAll();
}


// Settings window (XAML Islands). The window layout follows the settings window
// of the Taskbar Fluent Media Player mod by Salyts and GR0UD (MIT).

namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxs = winrt::Windows::UI::Xaml::Shapes;
namespace wuxh = winrt::Windows::UI::Xaml::Hosting;
using winrt::Windows::UI::Color;

// Every text in English, German, French, Spanish and Italian.
enum Str {
    sGlobal, sApps, sAppearance, sShortcuts, sRules, sWindow, sGlobalInfo,
    sAppsInfo, sYourApps, sNoApps, sAddApp, sPick, sPickInfo, sPicking,
    sRunning, sRunningInfo, sManual, sManualInfo, sProgram, sMatch, sMatchInfo,
    sLook, sTitleBar, sTitleBarInfo, sColor, sColorInfo, sBackdrop,
    sBackdropInfo, sCorners, sCornersInfo, sTaskbarHead, sTaskbar, sTaskbarInfo, sMaxOnly, sMaxOnlyInfo,
    sRemove, sInherit, sDefault, sSystem, sLight, sDark, sNone, sSquare,
    sRounded, sSmall, sCustom, sTheme, sMaterial, sSolid, sLanguage,
    sOpenKey, sAddKey, sKeyInfo, sOpenInfo, sOff, sPress, sBehavior, sDelay, sDelayInfo, sAdd, sInUse, sAcrylic, sRecordHelp, sCount
};

struct Tr {
    PCWSTR text[5];
};
constexpr Tr kStrings[sCount] = {
    {L"Global", L"Global", L"Global", L"Global", L"Globale"},
    {L"Apps", L"Apps", L"Applications", L"Aplicaciones", L"App"},
    {L"Appearance", L"Darstellung", L"Apparence", L"Apariencia", L"Aspetto"},
    {L"Shortcuts", L"Tastenkürzel", L"Raccourcis", L"Atajos", L"Scorciatoie"},
    {L"Rules", L"Regeln", L"Règles", L"Reglas", L"Regole"},
    {L"Settings window", L"Konfigurationsfenster", L"Fenêtre de configuration", L"Ventana de configuración", L"Finestra di configurazione"},
    {L"Applies to every app without its own value.", L"Gilt für jede App ohne eigenen Wert.", L"S’applique à toute application sans valeur propre.", L"Se aplica a toda aplicación sin valor propio.", L"Vale per ogni app senza un valore proprio."},
    {L"Apps with their own settings.", L"Apps mit eigenen Einstellungen.", L"Applications avec leurs propres réglages.", L"Aplicaciones con ajustes propios.", L"App con impostazioni proprie."},
    {L"Your apps", L"Deine Apps", L"Vos applications", L"Tus aplicaciones", L"Le tue app"},
    {L"No app added yet.", L"Noch keine App hinzugefügt.", L"Aucune application ajoutée.", L"Aún no hay aplicaciones.", L"Nessuna app aggiunta."},
    {L"Add app", L"App hinzufügen", L"Ajouter une application", L"Añadir aplicación", L"Aggiungi app"},
    {L"Pick a window", L"Fenster auswählen", L"Choisir une fenêtre", L"Elegir una ventana", L"Scegli una finestra"},
    {L"Hold the button, release over the window.", L"Maustaste halten, über dem Fenster loslassen.", L"Maintenez le bouton, relâchez sur la fenêtre.", L"Mantén el botón y suelta sobre la ventana.", L"Tieni premuto e rilascia sulla finestra."},
    {L"Release over the target window …", L"Über dem Zielfenster loslassen …", L"Relâchez sur la fenêtre cible …", L"Suelta sobre la ventana …", L"Rilascia sulla finestra …"},
    {L"Running apps", L"Laufende Apps", L"Applications ouvertes", L"Aplicaciones abiertas", L"App in esecuzione"},
    {L"Choose from the open windows.", L"Aus den offenen Fenstern wählen.", L"Choisir parmi les fenêtres ouvertes.", L"Elegir entre las ventanas abiertas.", L"Scegli tra le finestre aperte."},
    {L"Enter manually", L"Manuell eingeben", L"Saisir manuellement", L"Introducir a mano", L"Inserisci a mano"},
    {L"Executable or window class.", L"Programmdatei oder Fensterklasse.", L"Exécutable ou classe de fenêtre.", L"Ejecutable o clase de ventana.", L"Eseguibile o classe di finestra."},
    {L"Program", L"Programm", L"Programme", L"Programa", L"Programma"},
    {L"Match", L"Zuordnung", L"Correspondance", L"Coincidencia", L"Corrispondenza"},
    {L"Executable name or window class", L"Name der Programmdatei oder Fensterklasse", L"Nom de l’exécutable ou classe de fenêtre", L"Nombre del ejecutable o clase de ventana", L"Nome dell’eseguibile o classe di finestra"},
    {L"Window", L"Fenster", L"Fenêtre", L"Ventana", L"Finestra"},
    {L"Title bar", L"Titelleiste", L"Barre de titre", L"Barra de título", L"Barra del titolo"},
    {L"Display mode of the title bar", L"Anzeigemodus der Titelleiste", L"Mode d’affichage de la barre de titre", L"Modo de visualización de la barra de título", L"Modalità di visualizzazione della barra del titolo"},
    {L"Title bar color", L"Titelleistenfarbe", L"Couleur de la barre de titre", L"Color de la barra de título", L"Colore della barra del titolo"},
    {L"Custom color for the title bar", L"Benutzerdefinierte Farbe für die Titelleiste", L"Couleur personnalisée pour la barre de titre", L"Color personalizado para la barra de título", L"Colore personalizzato per la barra del titolo"},
    {L"Transparency effect", L"Transparenzeffekt", L"Effet de transparence", L"Efecto de transparencia", L"Effetto di trasparenza"},
    {L"Transparency effect of the window surface", L"Transparenzeffekt der Fensterfläche", L"Effet de transparence de la surface de la fenêtre", L"Efecto de transparencia de la superficie de la ventana", L"Effetto di trasparenza della superficie della finestra"},
    {L"Corners", L"Ecken", L"Coins", L"Esquinas", L"Angoli"},
    {L"Appearance of the window corners", L"Erscheinungsbild der Fensterecken", L"Apparence des coins de la fenêtre", L"Aspecto de las esquinas de la ventana", L"Aspetto degli angoli della finestra"},
    {L"Taskbar", L"Taskleiste", L"Barre des tâches", L"Barra de tareas", L"Barra delle applicazioni"},
    {L"Mode", L"Modus", L"Mode", L"Modo", L"Modalità"},
    {L"Follows the focused window", L"Folgt dem Fenster im Fokus", L"Suit la fenêtre active", L"Sigue a la ventana activa", L"Segue la finestra attiva"},
    {L"Only when maximized", L"Nur wenn maximiert", L"Uniquement si agrandie", L"Solo si está maximizada", L"Solo se ingrandita"},
    {L"Maximized and full screen windows", L"Maximierte und Vollbildfenster", L"Fenêtres agrandies et en plein écran", L"Ventanas maximizadas y a pantalla completa", L"Finestre ingrandite e a schermo intero"},
    {L"Remove app", L"App entfernen", L"Supprimer l’application", L"Eliminar aplicación", L"Rimuovi app"},
    {L"Inherit", L"Vererben", L"Hériter", L"Heredar", L"Eredita"},
    {L"Default", L"Standard", L"Par défaut", L"Predeterminado", L"Predefinito"},
    {L"System", L"System", L"Système", L"Sistema", L"Sistema"},
    {L"Light", L"Hell", L"Clair", L"Claro", L"Chiaro"},
    {L"Dark", L"Dunkel", L"Sombre", L"Oscuro", L"Scuro"},
    {L"None", L"Keine", L"Aucun", L"Ninguno", L"Nessuno"},
    {L"Square", L"Eckig", L"Carrés", L"Rectas", L"Squadrati"},
    {L"Rounded", L"Abgerundet", L"Arrondis", L"Redondeadas", L"Arrotondati"},
    {L"Less rounded", L"Weniger abgerundet", L"Moins arrondis", L"Menos redondeadas", L"Meno arrotondati"},
    {L"Custom", L"Benutzerdefiniert", L"Personnalisée", L"Personalizado", L"Personalizzato"},
    {L"Mode", L"Modus", L"Mode", L"Modo", L"Modalità"},
    {L"Transparency effect", L"Transparenzeffekt", L"Effet de transparence", L"Efecto de transparencia", L"Effetto di trasparenza"},
    {L"Solid", L"Einfarbig", L"Uni", L"Sólido", L"Tinta unita"},
    {L"Language", L"Sprache", L"Langue", L"Idioma", L"Lingua"},
    {L"Open the settings window", L"Konfigurationsfenster öffnen", L"Ouvrir la fenêtre de configuration", L"Abrir la ventana de configuración", L"Apri la finestra di configurazione"},
    {L"Add the window under the mouse pointer", L"Fenster unter dem Mauszeiger hinzufügen", L"Ajouter la fenêtre sous le pointeur de la souris", L"Añadir la ventana bajo el puntero del ratón", L"Aggiungi la finestra sotto il puntatore del mouse"},
    {L"Adds the window under the mouse pointer", L"Fügt das Fenster hinzu, das sich unter dem Mauszeiger befindet", L"Ajoute la fenêtre située sous le pointeur de la souris", L"Añade la ventana que está bajo el puntero del ratón", L"Aggiunge la finestra che si trova sotto il puntatore del mouse"},
    {L"Set in the mod settings in Windhawk.", L"Wird in den Mod-Einstellungen in Windhawk festgelegt.", L"Défini dans les paramètres du mod dans Windhawk.", L"Se define en los ajustes del mod en Windhawk.", L"Si imposta nelle impostazioni della mod in Windhawk."},
    {L"Off", L"Aus", L"Désactivé", L"Desactivado", L"Disattivato"},
    {L"Press keys …", L"Tasten drücken …", L"Appuyez …", L"Pulsa las teclas …", L"Premi i tasti …"},
    {L"Behavior", L"Verhalten", L"Comportement", L"Comportamiento", L"Comportamento"},
    {L"Taskbar switch delay", L"Umschaltverzögerung der Taskleiste", L"Délai de changement de la barre", L"Retardo de la barra de tareas", L"Ritardo della barra"},
    {L"Allows a smooth transition when switching windows quickly", L"Ermöglicht sanften Übergang bei schnellem Fensterwechsel", L"Permet une transition fluide lors d’un changement rapide de fenêtre", L"Permite una transición suave al cambiar rápidamente de ventana", L"Consente una transizione fluida durante un rapido cambio di finestra"},
    {L"Add", L"Hinzufügen", L"Ajouter", L"Añadir", L"Aggiungi"},
    {L"Already used by another app", L"Bereits von einer anderen App belegt", L"Déjà utilisé par une autre application", L"Ya lo usa otra aplicación", L"Già usato da un’altra app"},
    {L"Acrylic", L"Acryl", L"Acrylique", L"Acrílico", L"Acrilico"},
    {L"Click, then press the shortcut. Esc cancels, Backspace disables.", L"Anklicken und Kombination drücken. Esc bricht ab, Rücktaste schaltet aus.", L"Cliquez puis appuyez. Échap annule, Retour arrière désactive.", L"Haz clic y pulsa. Esc cancela, Retroceso desactiva.", L"Fai clic e premi. Esc annulla, Backspace disattiva."}};

constexpr int kAppearancePage = -2, kAppsPage = -3, kShortcutsPage = -4;
constexpr UINT_PTR kPickTimer = 7;

wuxh::WindowsXamlManager g_xaml{nullptr};
wuxh::DesktopWindowXamlSource g_source{nullptr};
HWND g_island;
wuxc::TextBox g_matchBox{nullptr};
wuxc::TextBlock g_pageTitle{nullptr};
winrt::Windows::UI::Composition::SpriteVisual g_sprite{nullptr};

int g_uiLang;
bool g_uiDark;

// Read once per build of the window, not for every text and color.
void RefreshUiSettings() {
    int lang = Wh_GetIntValue(L"uiLanguage", 0) - 1;
    if (lang < 0 || lang > 4) {
        WORD id16 = PRIMARYLANGID(GetUserDefaultUILanguage());
        lang = id16 == LANG_GERMAN    ? 1
               : id16 == LANG_FRENCH  ? 2
               : id16 == LANG_SPANISH ? 3
               : id16 == LANG_ITALIAN ? 4
                                      : 0;
    }
    g_uiLang = lang;
    int theme = Wh_GetIntValue(L"uiTheme", 0);
    g_uiDark = theme ? theme == 2 : !ReadTheme(L"AppsUseLightTheme");
}

PCWSTR T(int id) {
    return kStrings[id].text[g_uiLang];
}

bool UiDark() {
    return g_uiDark;
}

wuxm::SolidColorBrush Brush(BYTE a, BYTE r, BYTE g, BYTE b) {
    return wuxm::SolidColorBrush(Color{a, r, g, b});
}

// White on dark, black on light, with the given opacity.
wuxm::SolidColorBrush Shade(BYTE alpha) {
    BYTE v = UiDark() ? 255 : 0;
    return Brush(alpha, v, v, v);
}

wuxm::SolidColorBrush Accent() {
    winrt::Windows::UI::ViewManagement::UISettings settings;
    return wuxm::SolidColorBrush(settings.GetColorValue(
        winrt::Windows::UI::ViewManagement::UIColorType::Accent));
}

wuxc::TextBlock Label(const std::wstring& text, double size = 14) {
    wuxc::TextBlock block;
    block.Text(text);
    block.FontSize(size);
    block.VerticalAlignment(wux::VerticalAlignment::Center);
    block.TextWrapping(wux::TextWrapping::Wrap);
    return block;
}

wuxc::FontIcon Glyph(PCWSTR glyph, double size = 16) {
    wuxc::FontIcon icon;
    icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons, Segoe MDL2 Assets"));
    icon.Glyph(glyph);
    icon.FontSize(size);
    return icon;
}

////////////////////////////////////////////////////////////////////////////////
// Mica effect and control styles are taken from, or closely follow, the settings
// window of Taskbar Fluent Media Player by Salyts and GR0UD.
// Copyright (c) 2026 Salyts, MIT License:
// https://github.com/Salyts/Taskbar-Fluent-Media-Player/blob/main/LICENSE

// Direct2D effect description read by Compositor::CreateEffectFactory: the few members the
// compositor calls. Built and used on the settings window's XAML thread only.
struct IGraphicsEffectD2D1Interop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, int* mapping) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) = 0;
};
__CRT_UUID_DECL(IGraphicsEffectD2D1Interop, 0x2fc57384, 0xa068, 0x44d7, 0xa3, 0x31, 0x30, 0x98,
                0x2f, 0xcf, 0x71, 0x77)

static constexpr GUID kXsClsidD2D1Flood =
    {0x61c23c20, 0xae69, 0x4d8e, {0x94, 0xcf, 0x50, 0x07, 0x8d, 0xf6, 0x38, 0xf2}};
static constexpr GUID kXsClsidD2D1Opacity =
    {0x811d79a4, 0xde28, 0x4454, {0x80, 0x94, 0xc6, 0x46, 0x85, 0xf8, 0xbd, 0x4c}};
static constexpr GUID kXsClsidD2D1GaussianBlur =
    {0x1feb6d69, 0x2fe6, 0x4ac9, {0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5}};
static constexpr GUID kXsClsidD2D1Composite =
    {0x48fc9f51, 0xf6ac, 0x48f1, {0x8b, 0x58, 0x3b, 0x28, 0xac, 0x46, 0xf7, 0x6d}};
static constexpr GUID kXsClsidD2D1Blend =
    {0x81c5b77b, 0x13f8, 0x4cdd, {0xad, 0x20, 0xc8, 0x90, 0x54, 0x7a, 0xc6, 0x5d}};

struct XsMicaEffect
    : winrt::implements<XsMicaEffect, winrt::Windows::Graphics::Effects::IGraphicsEffect,
                        winrt::Windows::Graphics::Effects::IGraphicsEffectSource,
                        IGraphicsEffectD2D1Interop> {
    GUID id{};
    std::vector<winrt::Windows::Foundation::IPropertyValue> properties;
    std::vector<winrt::Windows::Graphics::Effects::IGraphicsEffectSource> sources;
    winrt::hstring name;

    winrt::hstring Name() const { return name; }
    void Name(winrt::hstring const& value) { name = value; }

    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* out) override {
        if (!out) return E_POINTER;
        *out = id;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR, UINT*, int*) override { return E_INVALIDARG; }
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) override {
        if (!count) return E_POINTER;
        *count = (UINT)properties.size();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) override {
        if (!value) return E_POINTER;
        *value = nullptr;
        if (index >= properties.size()) return E_INVALIDARG;
        winrt::copy_to_abi(properties[index], *value);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) override {
        if (!source) return E_POINTER;
        *source = nullptr;
        if (index >= sources.size()) return E_INVALIDARG;
        winrt::copy_to_abi(sources[index], *source);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) override {
        if (!count) return E_POINTER;
        *count = (UINT)sources.size();
        return S_OK;
    }
};

static winrt::Windows::Graphics::Effects::IGraphicsEffect MakeXsEffect(
    GUID id, std::vector<winrt::Windows::Foundation::IInspectable> const& properties,
    std::vector<winrt::Windows::Graphics::Effects::IGraphicsEffectSource> sources) {
    auto effect = winrt::make_self<XsMicaEffect>();
    effect->id = id;
    for (auto const& property : properties)
        effect->properties.push_back(property.as<winrt::Windows::Foundation::IPropertyValue>());
    effect->sources = std::move(sources);
    return effect.as<winrt::Windows::Graphics::Effects::IGraphicsEffect>();
}

struct XsMicaRecipe { BYTE tintR, tintG, tintB; float tintOpacity; float luminosityOpacity; };

static XsMicaRecipe GetXsMaterialRecipe(int material, bool light) {
    switch (material) {
        case 4:
            return light ? XsMicaRecipe{0xDA, 0xDA, 0xDA, 0.5f, 1.0f} : XsMicaRecipe{0x0A, 0x0A, 0x0A, 0.0f, 1.0f};
        case 3:
            return light ? XsMicaRecipe{0xF3, 0xF3, 0xF3, 0.0f, 0.9f} : XsMicaRecipe{0x20, 0x20, 0x20, 0.5f, 0.96f};
        case 5:
            return light ? XsMicaRecipe{0xD3, 0xD3, 0xD3, 0.0f, 0.44f} : XsMicaRecipe{0x54, 0x54, 0x54, 0.0f, 0.64f};
        default:
            return light ? XsMicaRecipe{0xF3, 0xF3, 0xF3, 0.5f, 1.0f} : XsMicaRecipe{0x20, 0x20, 0x20, 0.8f, 1.0f};
    }
}

// WinUI's MicaController effect graph: a luminosity blend and then a color blend of the tint over
// the system blurred-wallpaper brush, or for Acrylic what's behind the window (so a live wallpaper
// too, which the wallpaper brush can't see). Null if that brush is unavailable.
static winrt::Windows::UI::Composition::CompositionBrush MakeXsMicaBrush(
    winrt::Windows::UI::Composition::Compositor const& compositor, XsMicaRecipe const& recipe, bool behindWindow,
    float extraBlur = 0.f, float alpha = 1.f, winrt::Windows::UI::Color overlay = {0, 0, 0, 0}) {
    using winrt::Windows::Foundation::PropertyValue;
    using winrt::Windows::Graphics::Effects::IGraphicsEffectSource;
    auto backdropBrush = behindWindow ? compositor.CreateHostBackdropBrush() : compositor.TryCreateBlurredWallpaperBackdropBrush();
    if (!backdropBrush) return nullptr;
    // D2D1_BLEND_MODE as MicaController passes them (Composition swaps Color and Luminosity).
    constexpr uint32_t kBlendColor = 22, kBlendLuminosity = 23;
    auto flood = [&] {
        float color[4] = {recipe.tintR / 255.f, recipe.tintG / 255.f, recipe.tintB / 255.f, 1.0f};
        return MakeXsEffect(kXsClsidD2D1Flood, {PropertyValue::CreateSingleArray(color)}, {});
    };
    auto opacity = [](IGraphicsEffectSource const& source, float value) {
        return MakeXsEffect(kXsClsidD2D1Opacity, {PropertyValue::CreateSingle(value)}, {source});
    };
    auto blend = [](uint32_t mode, IGraphicsEffectSource const& background, IGraphicsEffectSource const& foreground) {
        return MakeXsEffect(kXsClsidD2D1Blend, {PropertyValue::CreateUInt32(mode)}, {background, foreground});
    };
    winrt::Windows::UI::Composition::CompositionEffectSourceParameter backdropSource{L"BlurredWallpaperBackdrop"};
    IGraphicsEffectSource backdrop = backdropSource;
    if (extraBlur > 0.f) {
        // Windows' own blur can't be lowered, only added to. Standard deviation, balanced, hard
        // edges (a soft edge would fade to black around the window).
        backdrop = MakeXsEffect(kXsClsidD2D1GaussianBlur,
                                {PropertyValue::CreateSingle(extraBlur), PropertyValue::CreateUInt32(1), PropertyValue::CreateUInt32(1)},
                                {backdropSource}).as<IGraphicsEffectSource>();
    }
    auto luminosity = blend(kBlendColor, backdrop, opacity(flood(), recipe.luminosityOpacity));
    winrt::Windows::Graphics::Effects::IGraphicsEffect result = blend(kBlendLuminosity, luminosity, opacity(flood(), recipe.tintOpacity));
    if (overlay.A) {   // the hover/press shade, over everything
        float shade[4] = {overlay.R / 255.f, overlay.G / 255.f, overlay.B / 255.f, 1.0f};
        auto over = opacity(MakeXsEffect(kXsClsidD2D1Flood, {PropertyValue::CreateSingleArray(shade)}, {}), overlay.A / 255.f);
        result = MakeXsEffect(kXsClsidD2D1Composite, {PropertyValue::CreateUInt32(0)}, {result, over});   // source over
    }
    if (alpha < 1.f) result = opacity(result, std::max(0.f, alpha));
    auto brush = compositor.CreateEffectFactory(result).CreateBrush();
    brush.SetSourceParameter(L"BlurredWallpaperBackdrop", backdropBrush);
    return brush;
}

// Windows 11's control colors, which system XAML (still Windows 10's) lacks.
struct FluentColors {
    Color stroke, strokeEdge, strongStroke, fill, fillHover, fillPressed,
        subtleHover, subtlePressed, inputFocus;
};

const FluentColors& Fluent() {
    static const FluentColors dark{
        {0x12, 255, 255, 255}, {0x18, 255, 255, 255}, {0x8B, 255, 255, 255},
        {0x0F, 255, 255, 255}, {0x15, 255, 255, 255}, {0x08, 255, 255, 255},
        {0x0F, 255, 255, 255}, {0x0A, 255, 255, 255}, {0xFF, 0x1F, 0x1F, 0x1F}};
    static const FluentColors light{
        {0x0F, 0, 0, 0}, {0x29, 0, 0, 0}, {0x72, 0, 0, 0},
        {0xB3, 255, 255, 255}, {0x80, 0xF9, 0xF9, 0xF9},
        {0x4D, 0xF9, 0xF9, 0xF9}, {0x09, 0, 0, 0}, {0x06, 0, 0, 0},
        {0xFF, 255, 255, 255}};
    return UiDark() ? dark : light;
}

std::wstring XamlColor(Color c) {
    wchar_t b[10];
    swprintf_s(b, L"#%02X%02X%02X%02X", c.A, c.R, c.G, c.B);
    return b;
}

// `rest`, with a band of `edge` along the bottom whatever the height.
wuxm::Brush BottomEdgeBrush(Color edge, Color rest, double edgePx) {
    wuxm::LinearGradientBrush b;
    b.MappingMode(wuxm::BrushMappingMode::Absolute);
    b.StartPoint({0.0f, 0.0f});
    b.EndPoint({0.0f, (float)edgePx});
    wuxm::ScaleTransform flip;
    flip.ScaleY(-1.0);
    flip.CenterY(0.5);
    b.RelativeTransform(flip);
    wuxm::GradientStop e, r;
    e.Offset(1.0);
    e.Color(edge);
    r.Offset(1.0);
    r.Color(rest);
    b.GradientStops().Append(e);
    b.GradientStops().Append(r);
    return b;
}

wuxc::ControlTemplate LoadTemplate(std::wstring xaml) {
    xaml.insert(xaml.find(L' '),
                L" xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation'"
                L" xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml'");
    return wux::Markup::XamlReader::Load(winrt::hstring{xaml})
        .as<wuxc::ControlTemplate>();
}

std::wstring ReplaceAll(std::wstring s, const std::wstring& from,
                        const std::wstring& to) {
    for (size_t i = s.find(from); i != std::wstring::npos;
         i = s.find(from, i + to.size())) {
        s.replace(i, from.size(), to);
    }
    return s;
}

// Standard: a filled button with the bottom edge. Subtle: no fill until
// hovered.
void StyleButton(wuxc::Button const& b, bool subtle = false) {
    const FluentColors& f = Fluent();
    std::wstring x =
        LR"(<ControlTemplate TargetType="Button"><Grid Background="Transparent"><VisualStateManager.VisualStateGroups><VisualStateGroup x:Name="CommonStates"><VisualState x:Name="Normal"/><VisualState x:Name="PointerOver"><VisualState.Setters><Setter Target="Bd.Background" Value="HOVER"/></VisualState.Setters></VisualState><VisualState x:Name="Pressed"><VisualState.Setters><Setter Target="Bd.Background" Value="PRESSED"/><Setter Target="Cp.Opacity" Value="0.79"/></VisualState.Setters></VisualState><VisualState x:Name="Disabled"/></VisualStateGroup></VisualStateManager.VisualStateGroups><Border x:Name="Bd" Background="{TemplateBinding Background}" BorderBrush="{TemplateBinding BorderBrush}" BorderThickness="{TemplateBinding BorderThickness}" CornerRadius="{TemplateBinding CornerRadius}"><ContentPresenter x:Name="Cp" Margin="{TemplateBinding Padding}" HorizontalAlignment="{TemplateBinding HorizontalContentAlignment}" VerticalAlignment="{TemplateBinding VerticalContentAlignment}" Foreground="{TemplateBinding Foreground}"/></Border></Grid></ControlTemplate>)";
    x = ReplaceAll(x, L"HOVER", XamlColor(subtle ? f.subtleHover : f.fillHover));
    x = ReplaceAll(x, L"PRESSED",
                   XamlColor(subtle ? f.subtlePressed : f.fillPressed));
    b.Template(LoadTemplate(x));
    b.CornerRadius({4, 4, 4, 4});
    if (subtle) {
        b.Background(Brush(0, 0, 0, 0));
        b.BorderThickness({0, 0, 0, 0});
    } else {
        b.Background(wuxm::SolidColorBrush(f.fill));
        b.BorderBrush(BottomEdgeBrush(f.strokeEdge, f.stroke, 1.0));
        b.BorderThickness({1, 1, 1, 1});
    }
}

// A strong line along the bottom, which turns into an accent underline while
// typing.
void StyleTextBox(wuxc::TextBox const& tb) {
    const FluentColors& f = Fluent();
    tb.Template(LoadTemplate(
        LR"(<ControlTemplate TargetType="TextBox"><Border Background="{TemplateBinding Background}" BorderBrush="{TemplateBinding BorderBrush}" BorderThickness="{TemplateBinding BorderThickness}" CornerRadius="4"><ScrollViewer x:Name="ContentElement" Margin="{TemplateBinding Padding}" HorizontalScrollMode="Disabled" VerticalScrollMode="Disabled" HorizontalScrollBarVisibility="Hidden" VerticalScrollBarVisibility="Hidden" ZoomMode="Disabled" IsTabStop="False" VerticalAlignment="Center"/></Border></ControlTemplate>)"));
    tb.MinHeight(32);
    tb.Padding({10, 0, 8, 0});
    tb.Background(wuxm::SolidColorBrush(f.fill));
    tb.BorderBrush(BottomEdgeBrush(f.strongStroke, f.stroke, 1.0));
    tb.BorderThickness({1, 1, 1, 1});
    tb.SelectionHighlightColor(Accent());
    tb.GotFocus([](auto const& s, auto const&) {
        auto t = s.template as<wuxc::TextBox>();
        t.Background(wuxm::SolidColorBrush(Fluent().inputFocus));
        t.BorderBrush(
            BottomEdgeBrush(Accent().Color(), Fluent().stroke, 2.0));
        t.BorderThickness({1, 1, 1, 2});
    });
    tb.LostFocus([](auto const& s, auto const&) {
        auto t = s.template as<wuxc::TextBox>();
        t.Background(wuxm::SolidColorBrush(Fluent().fill));
        t.BorderBrush(BottomEdgeBrush(Fluent().strongStroke, Fluent().stroke, 1.0));
        t.BorderThickness({1, 1, 1, 1});
    });
}

// A flyout with rounded corners for the lists of the dropdowns.
wuxc::Flyout ListFlyout() {
    wuxc::Flyout fly;
    fly.Placement(wuxc::Primitives::FlyoutPlacementMode::BottomEdgeAlignedLeft);
    wux::Style style(winrt::xaml_typename<wuxc::FlyoutPresenter>());
    auto set = [&](wux::DependencyProperty const& property, auto const& value) {
        style.Setters().Append(wux::Setter(property, winrt::box_value(value)));
    };
    set(wuxc::Control::PaddingProperty(), wux::Thickness{4, 4, 4, 4});
    set(wuxc::Control::CornerRadiusProperty(), wux::CornerRadius{8, 8, 8, 8});
    set(wux::FrameworkElement::MinWidthProperty(), 0.0);
    set(wux::FrameworkElement::RequestedThemeProperty(),
        UiDark() ? wux::ElementTheme::Dark : wux::ElementTheme::Light);
    style.Setters().Append(wux::Setter(
        wuxc::Control::BackgroundProperty(),
        UiDark() ? Brush(255, 44, 44, 44) : Brush(255, 249, 249, 249)));
    style.Setters().Append(
        wux::Setter(wuxc::Control::BorderBrushProperty(), Shade(24)));
    fly.FlyoutPresenterStyle(style);
    return fly;
}

// The entries of such a list, the current one with an accent mark.
wuxc::ScrollViewer List(const std::vector<std::wstring>& labels, int current,
                        double width, std::function<void(int)> onPick) {
    wuxc::StackPanel list;
    list.Spacing(2);
    for (int i = 0; i < (int)labels.size(); i++) {
        wuxc::StackPanel line;
        line.Orientation(wuxc::Orientation::Horizontal);
        wuxc::Border pill;
        pill.Width(3);
        pill.Height(16);
        pill.CornerRadius({1.5, 1.5, 1.5, 1.5});
        pill.Margin({0, 0, 10, 0});
        if (i == current) pill.Background(Accent());
        line.Children().Append(pill);
        line.Children().Append(Label(labels[i]));

        wuxc::Button item;
        StyleButton(item, true);
        item.Content(line);
        item.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        item.HorizontalContentAlignment(wux::HorizontalAlignment::Left);
        item.Padding({3, 7, 12, 8});
        if (i == current) item.Background(Shade(12));
        item.Click([onPick, i](auto&&, auto&&) { onPick(i); });
        list.Children().Append(item);
    }
    wuxc::ScrollViewer scroll;
    scroll.Content(list);
    scroll.MaxHeight(360);
    scroll.Width(width);
    return scroll;
}

struct DropdownState {
    std::vector<std::wstring> labels;
    int selected;
    std::function<void(int)> onPick;
    wuxc::TextBlock text{nullptr};
};

wuxc::Button Dropdown(const std::vector<std::wstring>& labels, int selected,
                      std::function<void(int)> onPick) {
    auto state = std::make_shared<DropdownState>();
    state->labels = labels;
    state->selected = selected;
    state->onPick = std::move(onPick);

    wuxc::Grid content;
    wuxc::ColumnDefinition first, second;
    first.Width({1, wux::GridUnitType::Star});
    second.Width({0, wux::GridUnitType::Auto});
    content.ColumnDefinitions().Append(first);
    content.ColumnDefinitions().Append(second);
    state->text = Label(
        selected >= 0 && selected < (int)labels.size() ? labels[selected] : L"");
    content.Children().Append(state->text);
    wuxc::FontIcon chevron = Glyph(L"\uE972", 10);
    chevron.Opacity(0.7);
    wuxc::Grid::SetColumn(chevron, 1);
    content.Children().Append(chevron);

    wuxc::Button button;
    StyleButton(button);
    button.Content(content);
    button.Width(190);
    button.Padding({11, 5, 10, 6});
    button.HorizontalContentAlignment(wux::HorizontalAlignment::Stretch);

    wuxc::Flyout fly = ListFlyout();
    winrt::weak_ref<wuxc::Flyout> weak = fly;
    button.Click([state, fly, weak](auto&& sender, auto&&) {
        auto anchor = sender.template as<wuxc::Button>();
        fly.Content(List(state->labels, state->selected,
                         anchor.ActualWidth() - 8, [state, weak](int i) {
                             if (auto f = weak.get()) f.Hide();
                             if (i == state->selected) return;
                             state->selected = i;
                             state->text.Text(state->labels[i]);
                             state->onPick(i);
                         }));
        fly.ShowAt(anchor);
    });
    return button;
}

// A stroked or filled path, for the icons which Segoe Fluent Icons doesn't have.
wuxs::Path PathShape(const std::wstring& data, bool fill) {
    std::wstring xaml =
        L"<Path xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' "
        L"Data='" + data + L"' StrokeThickness='1.3' StrokeStartLineCap='Round' "
        L"StrokeEndLineCap='Round' StrokeLineJoin='Round'/>";
    auto path = wux::Markup::XamlReader::Load(winrt::hstring{xaml})
                    .as<wuxs::Path>();
    wuxm::SolidColorBrush ink = Shade(228);
    if (fill) path.Fill(ink);
    path.Stroke(ink);
    return path;
}

// Paint Brush and Cursor Click of the Fluent UI System Icons (20 px, regular),
// Copyright (c) 2020 Microsoft Corporation, MIT License:
// https://github.com/microsoft/fluentui-system-icons/blob/main/LICENSE
constexpr PCWSTR kPaintBrushIcon = L"M5.5 1.99902C5.22386 1.99902 5 2.22288 5 2.49902L5.00002 11.0034C5.00002 12.1079 5.89545 13.0034 7.00002 13.0034H8.00411V16.0007C8.00411 17.1053 8.89954 18.0007 10.0041 18.0007C11.1087 18.0007 12.0041 17.1053 12.0041 16.0007V13.0034H13C14.1046 13.0034 15 12.1079 15 11.0034V9.50339L15 9.49897V2.49902C15 2.22288 14.7761 1.99902 14.5 1.99902H5.5ZM6.00002 10.0034H14V11.0034C14 11.5557 13.5523 12.0034 13 12.0034H11.5041C11.228 12.0034 11.0041 12.2272 11.0041 12.5034V16.0007C11.0041 16.553 10.5564 17.0007 10.0041 17.0007C9.45183 17.0007 9.00411 16.553 9.00411 16.0007V12.5034C9.00411 12.2272 8.78026 12.0034 8.50411 12.0034H7.00002C6.44773 12.0034 6.00002 11.5557 6.00002 11.0034V10.0034ZM14 9.00339H6V2.99902H10V4.49902C10 4.77517 10.2239 4.99902 10.5 4.99902C10.7761 4.99902 11 4.77517 11 4.49902V2.99902H12V5.50122C12 5.77736 12.2239 6.00122 12.5 6.00122C12.7761 6.00122 13 5.77736 13 5.50122V2.99902H14V9.00339Z";
constexpr PCWSTR kCursorHoverIcon = L"M 2 7.75 A 2.75 2.75 0 0 1 4.75 5 L 23.25 5 A 2.75 2.75 0 0 1 26 7.75 L 26 19.25 A 2.75 2.75 0 0 1 23.25 22 L 23.177 22 A 1.75 1.75 0 0 0 22.937 20.5 L 23.25 20.5 C 23.94 20.5 24.5 19.94 24.5 19.25 L 24.5 7.75 C 24.5 7.06 23.94 6.5 23.25 6.5 L 4.75 6.5 C 4.06 6.5 3.5 7.06 3.5 7.75 L 3.5 19.25 C 3.5 19.94 4.06 20.5 4.75 20.5 L 10.75 20.5 L 10.75 22 L 4.75 22 A 2.75 2.75 0 0 1 2 19.25 Z M 13.03 11.97 A 0.75 0.75 0 0 0 11.75 12.5 L 11.75 25.25 A 0.75 0.75 0 0 0 13.076 25.73 L 16.469 21.659 A 0.25 0.25 0 0 1 16.696 21.571 L 21.394 22.242 A 0.75 0.75 0 0 0 22.03 20.97 Z M 13.25 23.178 L 13.25 14.311 L 19.379 20.439 L 16.909 20.087 A 1.75 1.75 0 0 0 15.317 20.698 Z";  // 28 px grid

// The filled shape of such an icon, scaled from its grid (20 px, or 28 px for
// larger icons) to 18 px.
wux::FrameworkElement FluentPath(PCWSTR data, double grid = 20) {
    std::wstring xaml =
        L"<Path xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' "
        L"Data='F1 " + std::wstring(data) + L"'/>";
    auto path = wux::Markup::XamlReader::Load(winrt::hstring{xaml})
                    .as<wuxs::Path>();
    path.Fill(Shade(228));
    wuxc::Canvas canvas;
    canvas.Width(grid);
    canvas.Height(grid);
    canvas.Children().Append(path);
    wuxc::Viewbox box;
    box.Width(18);
    box.Height(18);
    box.Child(canvas);
    return box;
}

// "corner": the outline of a rounded corner.
wux::FrameworkElement MakeIcon(PCWSTR glyph, double size) {
    if (wcscmp(glyph, L"corner") == 0) {
        wuxs::Path corner = PathShape(L"M 3,16 L 3,9 A 6,6 0 0 1 9,3 L 16,3", false);
        corner.Width(18);
        corner.Height(18);
        return corner;
    }
    if (wcscmp(glyph, L"pick") == 0) return FluentPath(kCursorHoverIcon, 28);
    if (wcscmp(glyph, L"brush") == 0) return FluentPath(kPaintBrushIcon);
    return Glyph(glyph, size);
}

// Class names have no extension, show them with a different icon.
PCWSTR RuleGlyph(const std::wstring& match) {
    return match.find(L'.') == std::wstring::npos ? L"\uE737" : L"\uECAA";
}

void PostRebuild() {
    PostMessageW(g_control, kRebuildMessage, 0, 0);
}

Rule& CurrentRule() {
    return g_page < 0 ? g_global : g_rules[g_page];
}

void CommitMatch() {
    if (!g_matchBox || g_page < 0 || g_page >= (int)g_rules.size()) return;
    std::wstring match{g_matchBox.Text()};
    for (wchar_t& c : match) {
        if (c == L'\t') c = L' ';
    }
    if (match.empty() || match == g_rules[g_page].match) return;
    g_rules[g_page].match = match;
    // No rebuild here: it would swallow a click that moved the focus away.
    if (g_pageTitle) g_pageTitle.Text(match);
    Commit();
}

void SelectPage(int page) {
    CommitMatch();
    g_matchBox = nullptr;  // The old box must not write into the new rule.
    g_page = page < (int)g_rules.size() ? page : -1;
    PostRebuild();
}

void AddRule(const std::wstring& match) {
    if (match.empty()) {
        MessageBeep(MB_ICONWARNING);
        return;
    }
    for (int i = 0; i < (int)g_rules.size(); i++) {
        if (_wcsicmp(g_rules[i].match.c_str(), match.c_str()) == 0) {
            SelectPage(i);
            return;
        }
    }
    CommitMatch();
    g_rules.push_back({match});
    Commit();
    SelectPage((int)g_rules.size() - 1);
}

std::wstring NameUnderCursor() {
    POINT pt;
    GetCursorPos(&pt);
    HWND hwnd = GetAncestor(WindowFromPoint(pt), GA_ROOT);
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid == GetCurrentProcessId() ? L"" : WindowProcessName(hwnd);
}

BOOL CALLBACK EnumNamesProc(HWND hwnd, LPARAM param) {
    if (IsStylable(hwnd)) {
        std::wstring name = WindowProcessName(hwnd);
        if (!name.empty()) ((std::set<std::wstring>*)param)->insert(name);
    }
    return TRUE;
}


void ShowRunningApps(wuxc::Button const& anchor) {
    std::set<std::wstring> names;
    EnumWindows(EnumNamesProc, (LPARAM)&names);
    std::vector<std::wstring> items(names.begin(), names.end());
    wuxc::Flyout fly = ListFlyout();
    winrt::weak_ref<wuxc::Flyout> weak = fly;
    fly.Content(List(items, -1, 260, [items, weak](int i) {
        if (auto f = weak.get()) f.Hide();
        AddRule(items[i]);
    }));
    fly.ShowAt(anchor);
}

// Icon, title with optional description, and a control on the right.
wuxc::Grid RowContent(PCWSTR glyph, const std::wstring& title,
                      const std::wstring& info,
                      wux::FrameworkElement const& control) {
    wuxc::Grid grid;
    for (int i = 0; i < 3; i++) {
        wuxc::ColumnDefinition column;
        column.Width(i == 1 ? wux::GridLength{1, wux::GridUnitType::Star}
                            : wux::GridLength{0, wux::GridUnitType::Auto});
        grid.ColumnDefinitions().Append(column);
    }
    grid.MinHeight(48);

    wux::FrameworkElement icon = MakeIcon(glyph, 18);
    icon.Margin({0, 0, 16, 0});
    icon.VerticalAlignment(wux::VerticalAlignment::Center);
    grid.Children().Append(icon);

    wuxc::StackPanel text;
    text.VerticalAlignment(wux::VerticalAlignment::Center);
    text.Margin({0, 0, 12, 0});
    text.Children().Append(Label(title));
    if (!info.empty()) {
        wuxc::TextBlock small = Label(info, 12);
        small.Opacity(0.6);
        text.Children().Append(small);
    }
    wuxc::Grid::SetColumn(text, 1);
    grid.Children().Append(text);

    if (control) {
        control.VerticalAlignment(wux::VerticalAlignment::Center);
        wuxc::Grid::SetColumn(control, 2);
        grid.Children().Append(control);
    }
    return grid;
}

// A section heading followed by one card which holds all its rows.
wuxc::StackPanel Section(wuxc::StackPanel const& page, const std::wstring& title) {
    wuxc::TextBlock head = Label(title);
    head.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
    head.Margin({2, 20, 0, 8});
    page.Children().Append(head);

    wuxc::StackPanel rows;
    wuxc::Border card;
    card.Child(rows);
    card.CornerRadius({8, 8, 8, 8});
    card.BorderThickness({1, 1, 1, 1});
    card.BorderBrush(Shade(15));
    card.Background(UiDark() ? Brush(13, 255, 255, 255)
                             : Brush(180, 255, 255, 255));
    page.Children().Append(card);
    return rows;
}

void AddToCard(wuxc::StackPanel const& card, wux::UIElement const& content) {
    wuxc::Border line;
    line.Child(content);
    line.BorderBrush(Shade(20));
    line.BorderThickness({0, card.Children().Size() ? 1.0 : 0.0, 0, 0});
    card.Children().Append(line);
}

void Row(wuxc::StackPanel const& card, PCWSTR glyph, const std::wstring& title,
         const std::wstring& info, wux::FrameworkElement const& control) {
    wuxc::Grid grid = RowContent(glyph, title, info, control);
    grid.Padding({16, 8, 16, 8});
    AddToCard(card, grid);
}

// A row which is clickable as a whole.
wuxc::Button ClickRow(wuxc::StackPanel const& card, PCWSTR glyph,
                      const std::wstring& title, const std::wstring& info) {
    wuxc::Button button;
    button.Content(
        RowContent(glyph, title, info, Glyph(L"\uE76C", 12)));
    button.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    button.HorizontalContentAlignment(wux::HorizontalAlignment::Stretch);
    StyleButton(button, true);
    button.CornerRadius({7, 7, 7, 7});
    button.Padding({16, 8, 16, 8});
    AddToCard(card, button);
    return button;
}

wuxc::Button Combo(const std::vector<std::wstring>& items, int selected,
                   std::function<void(int)> onChange) {
    return Dropdown(items, selected, std::move(onChange));
}

// The color picker's own text fields have the old look, so it gets ours. Values
// apply while typing, because closing the flyout doesn't wait for the field.
wux::UIElement PickerPanel(wuxc::ColorPicker const& picker) {
    picker.IsHexInputVisible(false);
    picker.IsColorChannelTextInputVisible(false);

    wuxc::StackPanel fields;
    fields.Orientation(wuxc::Orientation::Horizontal);
    fields.Spacing(8);
    fields.Margin({0, 12, 0, 0});
    std::vector<wuxc::TextBox> boxes;
    for (PCWSTR name : {L"Hex", L"R", L"G", L"B"}) {
        wuxc::StackPanel field;
        field.Spacing(4);
        field.Children().Append(Label(name, 12));
        wuxc::TextBox box;
        StyleTextBox(box);
        box.Width(boxes.empty() ? 108 : 60);
        box.MaxLength(boxes.empty() ? 7 : 3);
        field.Children().Append(box);
        fields.Children().Append(field);
        boxes.push_back(box);
    }

    auto show = [](std::vector<wuxc::TextBox> const& list, Color c) {
        WCHAR hex[8];
        swprintf_s(hex, L"#%02X%02X%02X", c.R, c.G, c.B);
        const std::wstring values[] = {hex, std::to_wstring(c.R),
                                       std::to_wstring(c.G),
                                       std::to_wstring(c.B)};
        for (int i = 0; i < 4; i++) {
            // Don't overwrite what is being typed.
            if (list[i].FocusState() == wux::FocusState::Unfocused) {
                list[i].Text(values[i]);
            }
        }
    };
    show(boxes, picker.Color());
    picker.ColorChanged([boxes, show](auto&&, auto const& args) {
        show(boxes, args.NewColor());
    });

    winrt::weak_ref<wuxc::ColorPicker> weak = picker;
    for (int i = 0; i < 4; i++) {
        boxes[i].TextChanged([weak, i](auto const& sender, auto&&) {
            auto box = sender.template as<wuxc::TextBox>();
            auto target = weak.get();
            if (!target || box.FocusState() == wux::FocusState::Unfocused) {
                return;
            }
            std::wstring text{box.Text()};
            Color c = target.Color();
            if (i == 0) {
                if (!text.empty() && text[0] != L'#') text = L"#" + text;
                COLORREF rgb;
                if (!ParseColor(text, &rgb)) return;
                c = {255, GetRValue(rgb), GetGValue(rgb), GetBValue(rgb)};
            } else {
                wchar_t* end = nullptr;
                unsigned long value = wcstoul(text.c_str(), &end, 10);
                if (text.empty() || *end || value > 255) return;
                (i == 1 ? c.R : i == 2 ? c.G : c.B) = (uint8_t)value;
            }
            target.Color(c);
        });
    }

    wuxc::StackPanel panel;
    panel.Padding({8, 8, 8, 8});
    panel.Children().Append(picker);
    panel.Children().Append(fields);
    return panel;
}

wux::FrameworkElement ColorControl() {
    bool isRule = g_page >= 0;
    std::wstring color = CurrentRule().color;
    COLORREF rgb = RGB(0, 120, 212);
    bool custom = ParseColor(color, &rgb);

    std::vector<std::wstring> items = {T(sNone), T(sCustom)};
    if (isRule) items.insert(items.begin(), T(sInherit));
    int selected = (custom ? 1 : 0) + isRule;
    if (color.empty()) selected = 0;

    wuxc::StackPanel row;
    row.Orientation(wuxc::Orientation::Horizontal);
    if (custom) {
        Color current{255, GetRValue(rgb), GetGValue(rgb), GetBValue(rgb)};
        wuxc::Border swatch;
        swatch.Width(28);
        swatch.Height(20);
        swatch.CornerRadius({4, 4, 4, 4});
        swatch.Background(wuxm::SolidColorBrush(current));

        wuxc::ColorPicker picker;
        picker.IsAlphaEnabled(false);
        picker.Color(current);
        wuxc::Flyout flyout = ListFlyout();
        flyout.Content(PickerPanel(picker));
        flyout.Closed([picker, color](auto&&, auto&&) {
            Color c = picker.Color();
            WCHAR hex[8];
            swprintf_s(hex, L"#%02X%02X%02X", c.R, c.G, c.B);
            if (color == hex) return;
            CurrentRule().color = hex;
            Commit();
            PostRebuild();
        });

        wuxc::Button button;
        button.Content(swatch);
        button.Flyout(flyout);
        button.Margin({0, 0, 8, 0});
        StyleButton(button);
        button.Padding({6, 5, 6, 6});
        row.Children().Append(button);
    }
    row.Children().Append(Combo(items, selected, [isRule](int index) {
        int choice = index - isRule;
        CurrentRule().color = choice < 0    ? L""
                              : choice == 0 ? L"none"
                                            : L"#0078D4";
        Commit();
        PostRebuild();
    }));
    return row;
}

// Windows 11's switch as the Taskbar Fluent Media Player draws it: 40x20 with a
// 12px knob, which grows under the pointer.
wuxc::Grid MaxOnlySwitch() {
    bool dark = UiDark();
    wuxc::Grid sw;
    sw.Width(40);
    sw.Height(20);
    sw.VerticalAlignment(wux::VerticalAlignment::Center);
    sw.HorizontalAlignment(wux::HorizontalAlignment::Right);
    sw.Background(Brush(0, 0, 0, 0));

    wuxc::Border track;
    track.CornerRadius({10, 10, 10, 10});
    track.BorderThickness({1, 1, 1, 1});

    wuxs::Ellipse knob;
    knob.Width(12);
    knob.Height(12);
    knob.HorizontalAlignment(wux::HorizontalAlignment::Left);
    knob.VerticalAlignment(wux::VerticalAlignment::Center);
    knob.Margin({4, 0, 0, 0});
    wuxm::CompositeTransform knobX;
    knobX.CenterX(6.0);
    knobX.CenterY(6.0);
    knob.RenderTransform(knobX);
    sw.Children().Append(track);
    sw.Children().Append(knob);

    auto state = std::make_shared<bool>(CurrentRule().maxOnly == 1);
    auto paint = [=](bool on) {
        knobX.TranslateX(on ? 20.0 : 0.0);
        if (on) {
            wuxm::SolidColorBrush accent = Accent();
            Color c = accent.Color();
            bool light = (c.R * 299 + c.G * 587 + c.B * 114) / 1000 > 160;
            track.Background(accent);
            track.BorderBrush(accent);
            knob.Fill(light ? Brush(255, 0, 0, 0) : Brush(255, 255, 255, 255));
        } else {
            track.Background(Brush(0, 0, 0, 0));
            track.BorderBrush(dark ? Brush(160, 255, 255, 255)
                                   : Brush(140, 0, 0, 0));
            knob.Fill(dark ? Brush(220, 255, 255, 255) : Brush(210, 0, 0, 0));
        }
    };
    paint(*state);
    auto size = [knobX](double x, double y) {
        knobX.ScaleX(x);
        knobX.ScaleY(y);
    };
    sw.Tapped([state, paint](auto&&, auto const& e) {
        e.Handled(true);
        *state = !*state;
        paint(*state);
        CurrentRule().maxOnly = *state;
        Commit();
    });
    sw.PointerEntered([=](auto&&, auto&&) {
        if (!*state) track.Background(dark ? Brush(18, 255, 255, 255) : Brush(14, 0, 0, 0));
        size(14.0 / 12.0, 14.0 / 12.0);
    });
    sw.PointerExited([=](auto&&, auto&&) {
        if (!*state) track.Background(Brush(0, 0, 0, 0));
        size(1.0, 1.0);
    });
    sw.PointerPressed([size](auto&&, auto&&) { size(17.0 / 12.0, 14.0 / 12.0); });
    sw.PointerReleased([size](auto&&, auto&&) { size(14.0 / 12.0, 14.0 / 12.0); });
    sw.PointerCaptureLost([size](auto&&, auto&&) { size(1.0, 1.0); });
    return sw;
}

wuxc::Button FieldCombo(int field) {
    // The taskbar theme has no global value, so there is nothing to inherit.
    bool isRule = g_page >= 0;
    int inherit = isRule && field != kTaskbar;
    const std::vector<std::wstring> options[kFields] = {
        {T(sDefault), T(sSystem), T(sLight), T(sDark)},
        {T(sDefault), T(sNone), L"Mica", T(sAcrylic), L"Mica Alt"},
        {T(sDefault), T(sSquare), T(sRounded), T(sSmall)},
        {T(sDefault), T(sLight), T(sDark)}};
    // Shown order of the stored values, which map to DWM's own numbers.
    const std::vector<int> order[kFields] = {
        {0, 1, 2, 3}, {0, 2, 4, 3, 1}, {0, 2, 3, 1}, {0, 1, 2}};
    std::vector<std::wstring> items;
    if (inherit) items.push_back(T(sInherit));
    for (int value : order[field]) items.push_back(options[field][value]);

    int value = CurrentRule().values[field];
    int selected = 0;
    if (value >= 0 || !inherit) {
        auto it = std::find(order[field].begin(), order[field].end(),
                            std::max(value, 0));
        selected = (int)(it - order[field].begin()) + inherit;
    }
    std::vector<int> shown = order[field];
    return Combo(items, selected, [field, inherit, shown](int index) {
        CurrentRule().values[field] = index < inherit ? -1 : shown[index - inherit];
        Commit();
    });
}

// The global page and the page of a single app.
void RulePage(wuxc::StackPanel const& page) {
    bool isRule = g_page >= 0;
    if (isRule) {
        g_matchBox = wuxc::TextBox();
        g_matchBox.Width(260);
        g_matchBox.MaxLength(260);
        StyleTextBox(g_matchBox);
        g_matchBox.Text(CurrentRule().match);
        g_matchBox.LostFocus([](auto&&, auto&&) { CommitMatch(); });
        g_matchBox.KeyDown([](auto&&, auto const& args) {
            if (args.Key() == winrt::Windows::System::VirtualKey::Enter) {
                CommitMatch();
            }
        });
        Row(Section(page, T(sMatch)), RuleGlyph(CurrentRule().match),
            T(sProgram), T(sMatchInfo), g_matchBox);
    }

    wuxc::StackPanel look = Section(page, T(sLook));
    Row(look, L"\uE790", T(sTitleBar), T(sTitleBarInfo), FieldCombo(kTitleBar));
    Row(look, L"\uE66A", T(sColor), T(sColorInfo), ColorControl());
    Row(look, L"\uF5EF", T(sBackdrop), T(sBackdropInfo), FieldCombo(kBackdrop));
    Row(look, L"corner", T(sCorners), T(sCornersInfo), FieldCombo(kCorners));
    if (isRule) {
        wuxc::StackPanel taskbar = Section(page, T(sTaskbarHead));
        Row(taskbar, L"brush", T(sTaskbar), T(sTaskbarInfo),
            FieldCombo(kTaskbar));
        Row(taskbar, L"\uE740", T(sMaxOnly), T(sMaxOnlyInfo),
            MaxOnlySwitch());
    }

    if (isRule) {
        wuxc::Button remove = ClickRow(Section(page, L""), L"\uE74D",
                                       T(sRemove), L"");
        remove.Click([](auto&&, auto&&) {
            g_matchBox = nullptr;
            g_rules.erase(g_rules.begin() + g_page);
            Commit();
            SelectPage(kAppsPage);
        });
    }
}

// Asks for the name first, so that no half-finished rule is ever created.
void ShowManualEntry(wuxc::Button const& anchor) {
    wuxc::Flyout fly = ListFlyout();
    winrt::weak_ref<wuxc::Flyout> weak = fly;

    wuxc::StackPanel panel;
    panel.Width(300);
    panel.Spacing(8);
    panel.Padding({8, 8, 8, 8});
    wuxc::TextBlock hint = Label(T(sMatchInfo), 12);
    hint.Opacity(0.7);
    panel.Children().Append(hint);

    wuxc::TextBox box;
    StyleTextBox(box);
    box.MaxLength(260);
    panel.Children().Append(box);

    wuxc::Button add;
    StyleButton(add);
    add.Content(winrt::box_value(winrt::hstring(T(sAdd))));
    add.HorizontalAlignment(wux::HorizontalAlignment::Right);
    add.MinWidth(96);
    add.IsEnabled(false);
    add.Opacity(0.4);
    panel.Children().Append(add);

    auto entered = [](wuxc::TextBox const& field) {
        std::wstring text{field.Text()};
        size_t first = text.find_first_not_of(L" \t");
        size_t last = text.find_last_not_of(L" \t");
        return first == std::wstring::npos ? std::wstring()
                                           : text.substr(first, last - first + 1);
    };
    auto confirm = [box, weak, entered]() {
        std::wstring name = entered(box);
        if (name.empty()) return;
        if (auto f = weak.get()) f.Hide();
        AddRule(name);
    };
    box.TextChanged([add, box, entered](auto&&, auto&&) {
        bool valid = !entered(box).empty();
        add.IsEnabled(valid);
        add.Opacity(valid ? 1.0 : 0.4);
    });
    box.KeyDown([confirm](auto&&, auto const& args) {
        if (args.Key() == winrt::Windows::System::VirtualKey::Enter) confirm();
    });
    add.Click([confirm](auto&&, auto&&) { confirm(); });
    fly.Opened([box](auto&&, auto&&) {
        box.Focus(wux::FocusState::Programmatic);
    });
    fly.Content(panel);
    fly.ShowAt(anchor);
}

void AppsPage(wuxc::StackPanel const& page) {
    wuxc::StackPanel list = Section(page, T(sYourApps));
    for (int i = 0; i < (int)g_rules.size(); i++) {
        ClickRow(list, RuleGlyph(g_rules[i].match), g_rules[i].match, L"")
            .Click([i](auto&&, auto&&) { SelectPage(i); });
    }
    if (g_rules.empty()) Row(list, L"\uE946", T(sNoApps), L"", nullptr);

    wuxc::StackPanel add = Section(page, T(sAddApp));
    wuxc::Button pick = ClickRow(add, L"pick", T(sPick), T(sPickInfo));
    pick.ClickMode(wuxc::ClickMode::Press);
    pick.Click([](auto&& sender, auto&&) {
        sender.template as<wuxc::Button>().Content(
            RowContent(L"pick", T(sPicking), L"", nullptr));
        SetTimer(g_window, kPickTimer, 30, nullptr);
    });
    ClickRow(add, L"\uE71D", T(sRunning), T(sRunningInfo))
        .Click([](auto&& sender, auto&&) {
            ShowRunningApps(sender.template as<wuxc::Button>());
        });
    ClickRow(add, L"\uE70F", T(sManual), T(sManualInfo))
        .Click([](auto&& sender, auto&&) {
            ShowManualEntry(sender.template as<wuxc::Button>());
        });
}

void StoredCombo(wuxc::StackPanel const& card, PCWSTR glyph, int title,
                 PCWSTR key, const std::vector<std::wstring>& items) {
    Row(card, glyph, T(title), L"",
        Combo(items, Wh_GetIntValue(key, 0), [key](int index) {
            Wh_SetIntValue(key, index);
            PostRebuild();
        }));
}

void AppearancePage(wuxc::StackPanel const& page) {
    wuxc::StackPanel card = Section(page, T(sWindow));
    StoredCombo(card, L"brush", sTheme, L"uiTheme",
                {T(sSystem), T(sLight), T(sDark)});
    StoredCombo(card, L"\uF5EF", sMaterial, L"uiMaterial",
                {L"Mica", T(sAcrylic), T(sSolid)});
    StoredCombo(card, L"\uF2B7", sLanguage, L"uiLanguage",
                {T(sSystem), L"English", L"Deutsch", L"Français", L"Español",
                 L"Italiano"});
}

wuxc::Button KeyButton(PCWSTR key, DWORD fallback) {
    wuxc::Button button;
    StyleButton(button);
    button.MinWidth(190);
    button.Padding({11, 5, 11, 6});
    button.Content(winrt::box_value(winrt::hstring(
        ShortcutText(ReadShortcut(key, fallback), T(sOff)))));
    wuxc::ToolTipService::SetToolTip(
        button, winrt::box_value(winrt::hstring(T(sRecordHelp))));
    button.Click([key](auto&& sender, auto&&) {
        StopRecording();
        // Registered shortcuts would fire instead of being recorded.
        UnregisterHotKey(g_control, 1);
        UnregisterHotKey(g_control, 2);
        g_recording = key;
        g_recordMods = 0;
        g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc,
                                      GetModuleHandleW(nullptr), 0);
        sender.template as<wuxc::Button>().Content(
            winrt::box_value(winrt::hstring(T(sPress))));
    });
    return button;
}

void ShortcutsPage(wuxc::StackPanel const& page) {
    wuxc::StackPanel keys = Section(page, T(sShortcuts));
    wuxc::TextBlock current = Label(ShortcutText(g_openHotkey, T(sOff)));
    current.Opacity(0.7);
    Row(keys, L"\uE765", T(sOpenKey),
        T(g_shortcutTaken[1] ? sInUse : sOpenInfo), current);
    Row(keys, L"pick", T(sAddKey), T(g_shortcutTaken[0] ? sInUse : sKeyInfo),
        KeyButton(L"addKey", kDefaultAddKey));

    const std::vector<int> delays = {0, 100, 300, 500, 1000};
    std::vector<std::wstring> items;
    int selected = 2;
    for (int i = 0; i < (int)delays.size(); i++) {
        items.push_back(std::to_wstring(delays[i]) + L" ms");
        if (delays[i] == g_taskbarDelay) selected = i;
    }
    Row(Section(page, T(sBehavior)), L"\uE916", T(sDelay), T(sDelayInfo),
        Combo(items, selected, [delays](int index) {
            g_taskbarDelay = delays[index];
            Wh_SetIntValue(L"taskbarDelay", g_taskbarDelay);
        }));
}

void NavItem(wuxc::StackPanel const& list, PCWSTR glyph, int title, int page,
             bool selected) {
    wuxc::StackPanel content;
    content.Orientation(wuxc::Orientation::Horizontal);
    wuxc::Border pill;
    pill.Width(3);
    pill.Height(16);
    pill.CornerRadius({2, 2, 2, 2});
    pill.Margin({0, 0, 10, 0});
    if (selected) pill.Background(Accent());
    content.Children().Append(pill);
    wuxc::FontIcon icon = Glyph(glyph);
    icon.Margin({0, 0, 14, 0});
    content.Children().Append(icon);
    content.Children().Append(Label(T(title)));

    wuxc::Button button;
    button.Content(content);
    button.Height(36);
    button.Margin({8, 2, 8, 2});
    button.Padding({2, 0, 8, 0});
    StyleButton(button, true);
    button.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
    button.HorizontalContentAlignment(wux::HorizontalAlignment::Left);
    button.Background(Shade(selected ? 10 : 0));
    button.Click([page](auto&&, auto&&) { SelectPage(page); });
    list.Children().Append(button);
}

void NavHeading(wuxc::StackPanel const& list, int title) {
    wuxc::TextBlock head = Label(T(title), 12);
    head.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
    head.Opacity(0.6);
    head.Margin({22, 14, 0, 6});
    list.Children().Append(head);
}

wux::UIElement BuildSidebar() {
    wuxc::StackPanel list;
    NavHeading(list, sRules);
    NavItem(list, L"\uE70C", sGlobal, -1, g_page == -1);
    NavItem(list, L"\uE71D", sApps, kAppsPage,
            g_page == kAppsPage || g_page >= 0);
    NavHeading(list, sWindow);
    NavItem(list, L"\uE790", sAppearance, kAppearancePage,
            g_page == kAppearancePage);
    NavItem(list, L"\uE765", sShortcuts, kShortcutsPage,
            g_page == kShortcutsPage);
    return list;
}

// The same effect Windows uses for Mica and Acrylic, over the solid color which
// Windows shows while a window is inactive. So it matches the title bar.
wux::UIElement BuildBackground() {
    bool dark = UiDark();
    int material = Wh_GetIntValue(L"uiMaterial", 0);
    BYTE base = dark ? 32 : 243;
    wuxc::Grid back;
    back.Background(Brush(255, base, base, base));
    g_sprite = nullptr;
    if (material == 2) return back;
    try {
        wuxc::Border host;
        auto compositor =
            wuxh::ElementCompositionPreview::GetElementVisual(host)
                .Compositor();
        auto brush = MakeXsMicaBrush(
            compositor, GetXsMaterialRecipe(material == 0 ? 2 : 3, !dark),
            material == 1);
        if (brush) {
            g_sprite = compositor.CreateSpriteVisual();
            g_sprite.RelativeSizeAdjustment({1.0f, 1.0f});
            g_sprite.Brush(brush);
            g_sprite.Opacity(GetForegroundWindow() == g_window ? 1.0f : 0.0f);
            wuxh::ElementCompositionPreview::SetElementChildVisual(host,
                                                                   g_sprite);
            back.Children().Append(host);
        }
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"Backdrop effect not available: %s", error.message().c_str());
    }
    return back;
}

// The title bar shows the title but no icon, the taskbar keeps the icon.
void HideTitleBarIcon(HWND hwnd) {
    using SetAttributeFn = HRESULT(WINAPI*)(HWND, int, void*, DWORD);
    HMODULE theme = LoadLibraryExW(L"uxtheme.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto set = theme ? (SetAttributeFn)GetProcAddress(theme,
                                                      "SetWindowThemeAttribute")
                     : nullptr;
    if (!set) return;
    struct { DWORD flags, mask; } options{2, 3};  // WTNCA_NODRAWICON
    set(hwnd, 1 /*WTA_NONCLIENT*/, &options, sizeof(options));
}

void Rebuild() {
    if (!g_source) return;
    RefreshUiSettings();
    try {
        BOOL dark = UiDark();
        DwmSetWindowAttribute(g_window, kAttrDark, &dark, sizeof(dark));
        int material = Wh_GetIntValue(L"uiMaterial", 0);
        DWORD type = material == 0 ? 2 : material == 1 ? 3 : 1;
        DwmSetWindowAttribute(g_window, kAttrBackdrop, &type, sizeof(type));
        // No separate title bar color, so that the material continues there.
        COLORREF caption = material != 2 ? 0xFFFFFFFE
                           : dark        ? RGB(32, 32, 32)
                                         : RGB(243, 243, 243);
        DwmSetWindowAttribute(g_window, kAttrCaption, &caption,
                              sizeof(caption));

        g_matchBox = nullptr;

        wuxc::Grid root;
        root.RequestedTheme(dark ? wux::ElementTheme::Dark
                                 : wux::ElementTheme::Light);
        wuxc::ColumnDefinition left, right;
        left.Width({220, wux::GridUnitType::Pixel});
        right.Width({1, wux::GridUnitType::Star});
        root.ColumnDefinitions().Append(left);
        root.ColumnDefinitions().Append(right);

        wux::UIElement back = BuildBackground();
        wuxc::Grid::SetColumnSpan(back.as<wux::FrameworkElement>(), 2);
        root.Children().Append(back);
        root.Children().Append(BuildSidebar());

        wuxc::StackPanel page;
        page.Margin({24, 8, 24, 24});
        page.MaxWidth(760);

        if (g_page >= 0) {
            wuxc::Button crumb;
            crumb.Content(winrt::box_value(
                winrt::hstring(std::wstring(L"‹  ") + T(sApps))));
            StyleButton(crumb, true);
            crumb.Padding({6, 4, 8, 4});
            crumb.Click([](auto&&, auto&&) { SelectPage(kAppsPage); });
            page.Children().Append(crumb);
        }
        std::wstring title = g_page >= 0 ? g_rules[g_page].match
                             : g_page == kAppsPage       ? T(sApps)
                             : g_page == kAppearancePage ? T(sAppearance)
                             : g_page == kShortcutsPage  ? T(sShortcuts)
                                                         : T(sGlobal);
        g_pageTitle = Label(title, 28);
        g_pageTitle.FontWeight(winrt::Windows::UI::Text::FontWeight{600});
        page.Children().Append(g_pageTitle);
        if (g_page == -1 || g_page == kAppsPage) {
            wuxc::TextBlock info =
                Label(T(g_page == -1 ? sGlobalInfo : sAppsInfo), 12);
            info.Opacity(0.6);
            page.Children().Append(info);
        }

        if (g_page == kAppsPage) {
            AppsPage(page);
        } else if (g_page == kAppearancePage) {
            AppearancePage(page);
        } else if (g_page == kShortcutsPage) {
            ShortcutsPage(page);
        } else {
            RulePage(page);
        }
        wuxc::ScrollViewer scroll;
        scroll.Content(page);
        wuxc::Grid::SetColumn(scroll, 1);
        root.Children().Append(scroll);

        g_source.Content(root);
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"Building the window failed: 0x%08X %s", error.code().value,
               error.message().c_str());
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_SIZE:
            if (g_island) {
                MoveWindow(g_island, 0, 0, LOWORD(lParam), HIWORD(lParam),
                           TRUE);
            }
            return 0;
        case WM_ACTIVATE:
            if (g_sprite) {
                g_sprite.Opacity(LOWORD(wParam) == WA_INACTIVE ? 0.0f : 1.0f);
            }
            if (LOWORD(wParam) == WA_INACTIVE && g_keyHook) {
                PostMessageW(g_control, kReloadMessageNoShow, 0, 0);
            }
            break;
        case WM_SETFOCUS:
            if (g_island) SetFocus(g_island);
            return 0;
        case WM_TIMER:
            if (wParam == kPickTimer) {
                int button =
                    GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
                if (GetAsyncKeyState(VK_ESCAPE) < 0) {
                    KillTimer(hwnd, kPickTimer);
                    PostRebuild();
                } else if (GetAsyncKeyState(button) >= 0) {
                    KillTimer(hwnd, kPickTimer);
                    AddRule(NameUnderCursor());
                    PostRebuild();
                } else {
                    SetCursor(LoadCursorW(nullptr, IDC_CROSS));
                }
            }
            return 0;
        case WM_GETMINMAXINFO: {
            int dpi = GetDpiForWindow(hwnd);
            ((MINMAXINFO*)lParam)->ptMinTrackSize = {MulDiv(760, dpi, 96),
                                                     MulDiv(520, dpi, 96)};
            return 0;
        }
        case WM_DPICHANGED: {
            RECT* r = (RECT*)lParam;
            SetWindowPos(hwnd, nullptr, r->left, r->top, r->right - r->left,
                         r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
            return 0;
        }
        case WM_DESTROY:
            StopRecording();
            CommitMatch();
            g_matchBox = nullptr;
            g_pageTitle = nullptr;
            g_sprite = nullptr;
            if (g_source) g_source.Close();
            g_source = nullptr;
            g_island = nullptr;
            g_window = nullptr;
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// The mod's icon is drawn at runtime: a window on a blue tile, with a light and
// a dark half.
HICON CreateAppIcon(int size) {
    BITMAPINFO info = {};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), size, -size, 1, 32, BI_RGB};
    DWORD* pixels = nullptr;
    HBITMAP color = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS,
                                     (void**)&pixels, nullptr, 0);
    if (!color) return LoadIconW(nullptr, IDI_APPLICATION);

    int radius = size / 5;
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            // Distance to the nearest corner circle center, for round corners.
            int dx = x < radius ? radius - x
                                : (x >= size - radius ? x - (size - radius - 1)
                                                      : 0);
            int dy = y < radius ? radius - y
                                : (y >= size - radius ? y - (size - radius - 1)
                                                      : 0);
            if (dx * dx + dy * dy > radius * radius) continue;
            DWORD argb = 0xFF0067C0;
            if (x >= size / 6 && x < size - size / 6 && y >= size / 5 &&
                y < size - size / 5) {
                if (y < size * 2 / 5) argb = 0xFF9FD0F5;
                else argb = x < size / 2 ? 0xFFFFFFFF : 0xFF202020;
            }
            pixels[y * size + x] = argb;
        }
    }

    HBITMAP mask = CreateBitmap(size, size, 1, 1, nullptr);
    ICONINFO icon = {TRUE, 0, 0, mask, color};
    HICON result = CreateIconIndirect(&icon);
    DeleteObject(mask);
    DeleteObject(color);
    return result;
}

HICON g_iconBig, g_iconSmall;

// A separate app ID gives the window its own taskbar button instead of being
// grouped with Windhawk.
void SetWindowIdentity(HWND hwnd) {
    constexpr PROPERTYKEY kAppId = {
        {0x9F4C2855, 0x9F79, 0x4B39,
         {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}},
        5};
    IPropertyStore* store = nullptr;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&store)))) {
        WCHAR id[] = L"TomberWolf.PerAppThemes";
        PROPVARIANT value = {};
        value.vt = VT_LPWSTR;
        value.pwszVal = id;
        store->SetValue(kAppId, value);
        store->Release();
    }
    SendMessageW(hwnd, WM_SETICON, ICON_BIG, (LPARAM)g_iconBig);
    SendMessageW(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)g_iconSmall);
}

void OpenWindow() {
    if (g_window) {
        ShowWindow(g_window, SW_RESTORE);
        SetForegroundWindow(g_window);
        return;
    }
    RefreshUiSettings();
    try {
        if (!g_xaml) {
            g_xaml = wuxh::WindowsXamlManager::InitializeForCurrentThread();
        }
        g_window = CreateWindowExW(
            0, L"PerAppThemes.Window", L"Per-App Themes",
            WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 100, 100,
            nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (!g_window) return;
        SetWindowIdentity(g_window);
        HideTitleBarIcon(g_window);
        g_source = wuxh::DesktopWindowXamlSource();
        auto native = g_source.as<IDesktopWindowXamlSourceNative>();
        winrt::check_hresult(native->AttachToWindow(g_window));
        winrt::check_hresult(native->get_WindowHandle(&g_island));
        int dpi = GetDpiForWindow(g_window);
        SetWindowPos(g_window, nullptr, 0, 0, MulDiv(940, dpi, 96),
                     MulDiv(756, dpi, 96), SWP_NOMOVE | SWP_NOZORDER);
        RECT rc;
        GetClientRect(g_window, &rc);
        SetWindowPos(g_island, nullptr, 0, 0, rc.right, rc.bottom,
                     SWP_SHOWWINDOW | SWP_NOZORDER);
        g_page = -1;
        Rebuild();
        ShowWindow(g_window, SW_SHOWNORMAL);
        SetForegroundWindow(g_window);
    } catch (winrt::hresult_error const& error) {
        if (g_window) DestroyWindow(g_window);
        WCHAR code[16];
        swprintf_s(code, L"0x%08X", (unsigned)error.code().value);
        std::wstring text = L"Opening the window failed: ";
        text += code;
        text += L" ";
        text += error.message().c_str();
        MessageBoxW(nullptr, text.c_str(), L"Per-App Themes",
                    MB_ICONWARNING | MB_SETFOREGROUND);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Tray icon, hotkey and worker thread

void RegisterModHotkeys() {
    StopRecording();
    const DWORD keys[] = {g_hotkey, g_openHotkey};
    for (int id = 1; id <= 2; id++) {
        UnregisterHotKey(g_control, id);
        DWORD value = keys[id - 1];
        g_shortcutTaken[id - 1] =
            LOWORD(value) &&
            !RegisterHotKey(g_control, id, HIWORD(value) | MOD_NOREPEAT,
                            LOWORD(value));
        if (g_shortcutTaken[id - 1]) {
            Wh_Log(L"Shortcut %s is in use", ShortcutText(value, L"").c_str());
        }
    }
}

LRESULT CALLBACK ControlProc(HWND hwnd, UINT msg, WPARAM wParam,
                             LPARAM lParam) {
    if (msg == kOpenMessage) {
        OpenWindow();
    } else if (msg == kRecordedMessage) {
        if (wParam != (WPARAM)-1) {
            Wh_SetIntValue((PCWSTR)lParam, (int)wParam);
        }
        LoadSettings();
        RegisterModHotkeys();
        ApplyAll();
        Rebuild();
    } else if (msg == WM_HOTKEY && wParam == 2) {
        OpenWindow();
    } else if (msg == WM_HOTKEY) {
        std::wstring name = NameUnderCursor();
        OpenWindow();
        if (g_window) AddRule(name);
    } else if (msg == kReloadMessage) {
        LoadSettings();
        RegisterModHotkeys();
        ApplyAll();
    } else if (msg == kReloadMessageNoShow) {
        RegisterModHotkeys();  // Also ends the recording.
        Rebuild();
    } else if (msg == kRebuildMessage) {
        Rebuild();
    } else if (msg == WM_ENDSESSION && wParam) {
        RestoreTaskbar(kNoBroadcast);  // The value would stay until next time.
    } else if (msg == WM_CLOSE) {
        EndMenu();
        if (g_window) DestroyWindow(g_window);
        DestroyWindow(hwnd);
        PostQuitMessage(0);
    } else {
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    return 0;
}

DWORD WINAPI WorkerThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    g_iconBig = CreateAppIcon(GetSystemMetrics(SM_CXICON));
    g_iconSmall = CreateAppIcon(GetSystemMetrics(SM_CXSMICON));

    WNDCLASSW wc = {};
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpfnWndProc = ControlProc;
    wc.lpszClassName = L"PerAppThemes.Control";
    RegisterClassW(&wc);
    wc.lpfnWndProc = WindowProc;
    wc.lpszClassName = L"PerAppThemes.Window";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = g_iconBig;
    RegisterClassW(&wc);
    g_control = CreateWindowExW(0, L"PerAppThemes.Control", L"", WS_POPUP,
                                0, 0, 0, 0, nullptr, nullptr, wc.hInstance,
                                nullptr);
    SetEvent(g_ready);
    if (!g_control) return 1;

    RestoreTaskbar(kSyncBroadcast);  // Left over if the process was killed.
    LoadSettings();
    LoadRules();
    RegisterModHotkeys();

    constexpr DWORD flags = WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS;
    HWINEVENTHOOK hooks[] = {
        SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                        nullptr, WinEventProc, 0, 0, flags),
        SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_SHOW, nullptr,
                        WinEventProc, 0, 0, flags),
    };
    ApplyAll();
    if (!Wh_GetIntValue(L"opened", 0)) {  // First start.
        Wh_SetIntValue(L"opened", 1);
        PostMessageW(g_control, kOpenMessage, 0, 0);
    }

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        // Needed for keyboard navigation and text input inside the island.
        BOOL handled = FALSE;
        if (g_source) {
            if (auto native = g_source.try_as<IDesktopWindowXamlSourceNative2>()) {
                native->PreTranslateMessage(&msg, &handled);
            }
        }
        if (handled) continue;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    for (HWINEVENTHOOK hook : hooks) {
        if (hook) UnhookWinEvent(hook);
    }
    if (g_locationHook) UnhookWinEvent(g_locationHook);
    if (g_timer) KillTimer(nullptr, g_timer);
    RestoreAll();
    DestroyIcon(g_iconBig);
    DestroyIcon(g_iconSmall);
    if (g_xaml) g_xaml.Close();
    g_xaml = nullptr;
    CoUninitialize();
    return 0;
}

// The window attributes and XAML Islands in the shell need Windows 11.
bool IsWindows11() {
    using RtlGetVersionFn = LONG(WINAPI*)(OSVERSIONINFOW*);
    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    auto getVersion =
        ntdll ? (RtlGetVersionFn)GetProcAddress(ntdll, "RtlGetVersion") : nullptr;
    OSVERSIONINFOW info = {sizeof(info)};
    return getVersion && getVersion(&info) == 0 && info.dwBuildNumber >= 22000;
}

BOOL WhTool_ModInit() {
    if (!IsWindows11()) {
        Wh_Log(L"This mod requires Windows 11");
        return FALSE;
    }
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_ready) return FALSE;
    g_thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    if (g_thread) WaitForSingleObject(g_ready, INFINITE);
    CloseHandle(g_ready);
    return g_thread != nullptr;
}

void WhTool_ModSettingsChanged() {
    PostMessageW(g_control, kReloadMessage, 0, 0);
}

void WhTool_ModUninit() {
    PostMessageW(g_control, WM_CLOSE, 0, 0);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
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
