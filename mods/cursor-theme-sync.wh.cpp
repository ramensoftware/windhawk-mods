// ==WindhawkMod==
// @id              cursor-theme-sync
// @name            Cursor Theme Sync
// @description     Switches the system cursors to the dark or the original light set when the Windows app theme changes
// @version         0.7.1
// @author          Anqarium
// @github          https://github.com/Anqarium
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -ladvapi32 -lgdi32 -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Cursor Theme Sync

Changes the system cursors with the Windows app theme:

- Dark: the cursors of the cursor scheme named in the "Dark cursor scheme" setting.
  The default is the built-in "Windows Black" scheme.
- Light: the cursor scheme named in the "Light cursor scheme" setting. If that setting is
  empty (the default), the cursor scheme selected in Windows Mouse settings.

## Choosing your own cursors

Any cursor scheme that is installed in Windows can be used, for dark and for light. Install the cursor set the
usual way (right click on its `.inf` > Install, or add it in Mouse settings > Pointers),
then type the scheme name into the "Dark cursor scheme" or "Light cursor
scheme" setting, for example `Windows 11 Fluent Cursors v3 Dark`. Installed schemes go by
the name shown in the "Scheme" list of the Mouse settings (Control Panel > Mouse > Pointers).
Built-in schemes go by their registry names, not by the names the list shows: type
`Windows Black`, not `Windows Black (system scheme)`, and `Windows Aero` for the Windows
default scheme (shown as "Windows Default (system scheme)"). The registry names are the
value names under `HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\Control Panel\Cursors\Schemes`;
a trailing ` (system scheme)` is ignored. The mod reads the file paths of that scheme
from the registry (`HKCU` first, then `HKLM`, under
`...\Control Panel\Cursors\Schemes`), so the files do not have to be renamed. You do not
have to select the scheme in Mouse settings; the mod loads the files itself.

The mod first reloads the scheme selected in Mouse settings and puts the named scheme on
top of it. If the scheme is not found, or a cursor file of it is missing, that cursor shows
the one of the scheme selected in Mouse settings and the reason is written to the mod log.
The same holds for a scheme entry that is empty (for example the hand cursor of
"Windows Black"). The pin (location select) and person
(person select) cursors are changed too.

## How it works

The theme is read from `HKCU\...\Themes\Personalize\AppsUseLightTheme` and watched
for changes. The Windows color scheme is not changed and nothing is written to the
registry. The cursors are replaced in memory only (`SetSystemCursor`); in light mode, and
when the mod is disabled, they are reloaded from the registry scheme (`SPI_SETCURSORS`).

Anything that reloads the cursors from the registry scheme puts the scheme selected in
Mouse settings back over the mod's cursors: Windows at sign-in, the Mouse settings window,
other mods such as cursor-idle-fade when they show the cursor again, or any program. The
mod applies its cursors again when that happens:

- when the selected scheme in `HKCU\Control Panel\Cursors` changes (Mouse settings, a
  Windows theme with its own cursors); the mod only reads that key;
- when a program announces the reload (`WM_SETTINGCHANGE` with `SPI_SETCURSORS`);
- shortly after the mouse is used (raw mouse input, at most one check every 0.1 s), and
  once more 0.3 s later if another mod had changed the cursor at that moment. The first
  input after a pause of half a second is checked every few milliseconds for the next 0.1 s,
  so a mod that shows the cursor again on that input and reloads the registry scheme a moment
  later (cursor-idle-fade) is noticed at once;
- for about four minutes after every pass (sign-in).

A check compares the pixels of one system cursor with the mod's cursor and with the
cursor of the registry scheme. The mod applies its cursors again only if the system shows
the registry scheme's cursor; a cursor that another mod changed (for example faded or
swapped) is left alone. When the mod's cursors are the registry scheme's anyway (light mode
with an empty "Light cursor scheme"), the mouse is not watched. Animated (`.ani`) cursors
are not compared.

## Notes

- With an empty "Light cursor scheme", keep a light scheme (for example "Windows Default")
  selected in Mouse settings. That scheme is what the mod shows in light mode. If a dark
  scheme is selected there, light mode shows it too.
- After another program reloads the cursors silently, the registry scheme's cursor can show
  until the mouse moves, and for a few milliseconds after that. In the first input after a
  pause the mod's cursor is back within about 2 to 10 ms of the reload (measured with a stand-in
  for cursor-idle-fade); after later inputs it can take up to 0.1 s.
- Windows doesn't deliver raw mouse input to the mod while a program running as
  administrator has focus, so a reload in that time is noticed when such a program loses
  focus and the mouse moves again.
- Other mods that replace the system cursors (for example mouse-cursor-themes,
  language-cursor or cursor-auto-hide) override each other with this mod when they run
  at the same time.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- darkScheme: Windows Black
  $name: Dark cursor scheme
  $description: Name of an installed cursor scheme (for example "Windows 11 Fluent Cursors v3 Dark"). Built-in schemes go by their registry names, without "(system scheme)" (for example "Windows Black (large)" or "Windows Aero")
- lightScheme: ""
  $name: Light cursor scheme
  $description: Name of an installed cursor scheme for light mode. Built-in schemes go by their registry names, without "(system scheme)" (for example "Windows Aero" for the Windows default). Empty (default) reloads the scheme selected in Mouse settings
- delayMs: 400
  $name: Delay after a theme change (ms)
  $description: Waits before applying, so the change made by the theme itself does not override the cursors
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <shellapi.h>

#include <algorithm>
#include <cstdlib>
#include <initializer_list>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

namespace {

// System cursor ids are the OCR_* values from winuser.h, written as numbers because
// windows.h is already included by windhawk_api.h before this file, so OEMRESOURCE
// cannot be defined here. The order is the order of the paths in a cursor scheme value
// under ...\\Control Panel\\Cursors\\Schemes: Arrow, Help, AppStarting, Wait, Crosshair,
// IBeam, NWPen, No, SizeNS, SizeWE, SizeNWSE, SizeNESW, SizeAll, UpArrow, Hand, Pin,
// Person.
constexpr DWORD kRoleIds[] = {
    32512,  // OCR_NORMAL
    32651,  // OCR_HELP (not in this SDK; IDC_HELP value)
    32650,  // OCR_APPSTARTING
    32514,  // OCR_WAIT
    32515,  // OCR_CROSS
    32513,  // OCR_IBEAM
    32631,  // NWPen (not in this SDK; cursor-auto-hide passes the same id)
    32648,  // OCR_NO
    32645,  // OCR_SIZENS
    32644,  // OCR_SIZEWE
    32642,  // OCR_SIZENWSE
    32643,  // OCR_SIZENESW
    32646,  // OCR_SIZEALL
    32516,  // OCR_UP
    32649,  // OCR_HAND
    32671,  // IDC_PIN (Location Select)
    32672,  // IDC_PERSON (Person Select)
};

constexpr wchar_t kPersonalizeKey[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
constexpr wchar_t kCursorsKey[] = L"Control Panel\\Cursors";
constexpr wchar_t kUserSchemesKey[] = L"Control Panel\\Cursors\\Schemes";
constexpr wchar_t kMachineSchemesKey[] = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Control Panel\\Cursors\\Schemes";
constexpr wchar_t kWindowClass[] = L"CursorThemeSync_" WH_MOD_ID;

struct Settings {
    std::wstring darkScheme = L"Windows Black";
    std::wstring lightScheme;  // Empty: the scheme selected in Mouse settings.
    DWORD delayMs = 400;
};

// The pixels of a cursor (color and mask bitmaps as 32-bit rows), used to compare what
// the mod put on a system cursor with what the system shows later.
using CursorImage = std::vector<BYTE>;

struct ExpectedCursor {
    DWORD systemId;
    CursorImage image;          // The mod's cursor.
    CursorImage registryImage;  // The registry scheme's cursor, which a reload brings back.
};

// What a check finds on the system cursor.
enum class CursorState {
    Applied,   // The mod's cursor, or nothing that can be checked.
    Reloaded,  // The registry scheme's cursor: something reloaded the cursors.
    Other,     // Neither, for example a cursor faded or swapped by another mod.
};

// After a pass the mod checks that its cursors are still there, because something else
// can reload the registry scheme over them: while signing in, Windows loads the registry
// scheme at about the same moment the mod makes its first pass, since no theme change
// follows when the theme did not change. The wait before each check doubles.
constexpr DWORD kVerifyDelaysMs[] = {1000, 2000, 4000, 8000, 16000, 32000, 64000, 128000};
// Mouse input starts a check after this delay; more input in the meantime is covered by it.
constexpr DWORD kInputCheckDelayMs = 100;
// A check that finds another mod's cursor is done once more after this delay. cursor-idle-fade
// shows the cursor again on the same mouse input, so the first check can come before its
// reload.
constexpr DWORD kFollowUpDelayMs = 300;
// The first mouse input after a pause of kIdleGapMs is checked more often: a mod that shows
// the cursor again on that input (cursor-idle-fade) puts its own cursor back and reloads the
// registry scheme a few ms later, and every ms the registry scheme's cursor shows is seen.
// The delays count from the input. A check that finds the mod's cursor does not end the
// series, since the reload can still follow.
constexpr DWORD kIdleGapMs = 500;
constexpr DWORD kBurstDelaysMs[] = {2, 4, 7, 11, 16, 22, 30, 40, 52, 66, 82};

// After a change of the selected cursor scheme the pass waits this long, so the writer can
// finish its values and its own reload first.
constexpr DWORD kSchemeChangeDelayMs = 200;

// Guards g_settings, g_expected, g_applyIncomplete and every cursor change.
std::mutex g_mutex;
Settings g_settings;
// What the last pass put on the system cursors, and whether a cursor could not be set.
std::vector<ExpectedCursor> g_expected;
bool g_applyIncomplete = false;

HANDLE g_stopEvent = nullptr;
HANDLE g_settingsEvent = nullptr;
HANDLE g_watchThread = nullptr;

// Set by the window procedure, read by the watcher thread (the same thread).
bool g_mouseUsed = false;
bool g_reloadAnnounced = false;

// Caller must hold g_mutex.
void ReadSettings() {
    g_settings.darkScheme = WindhawkUtils::StringSetting::make(L"darkScheme").get();
    g_settings.lightScheme = WindhawkUtils::StringSetting::make(L"lightScheme").get();
    g_settings.delayMs = static_cast<DWORD>(std::max(0, Wh_GetIntSetting(L"delayMs")));
}

// Windows treats a missing value as the light theme.
bool IsLightTheme() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER, kPersonalizeKey, L"AppsUseLightTheme",
                     RRF_RT_REG_DWORD, nullptr, &value, &size) != ERROR_SUCCESS) {
        return true;
    }
    return value != 0;
}

// Reads the paths of a cursor scheme: the comma separated value named after the scheme,
// in HKCU first (user installed schemes), then in HKLM (built-in schemes). Environment
// variables in each path are expanded. A trailing " (system scheme)", which Mouse
// settings adds to built-in schemes, is ignored. Returns false if the scheme is not found.
bool ReadSchemePaths(std::wstring name, std::vector<std::wstring>& paths) {
    constexpr wchar_t kSystemSuffix[] = L" (system scheme)";
    const size_t suffixLength = ARRAYSIZE(kSystemSuffix) - 1;
    if (name.size() > suffixLength && name.compare(name.size() - suffixLength, suffixLength, kSystemSuffix) == 0) {
        name.resize(name.size() - suffixLength);
    }

    struct Source {
        HKEY root;
        PCWSTR subKey;
    };
    const Source sources[] = {{HKEY_CURRENT_USER, kUserSchemesKey}, {HKEY_LOCAL_MACHINE, kMachineSchemesKey}};
    for (const Source& source : sources) {
        DWORD bytes = 0;
        if (RegGetValueW(source.root, source.subKey, name.c_str(),
                         RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ, nullptr, nullptr, &bytes) != ERROR_SUCCESS) {
            continue;
        }
        std::wstring data(bytes / sizeof(wchar_t) + 1, L'\0');
        if (RegGetValueW(source.root, source.subKey, name.c_str(),
                         RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ, nullptr, data.data(), &bytes) != ERROR_SUCCESS) {
            continue;
        }
        data.resize(wcslen(data.c_str()));

        paths.clear();
        size_t start = 0;
        while (start <= data.size()) {
            size_t comma = data.find(L',', start);
            if (comma == std::wstring::npos) {
                comma = data.size();
            }
            std::wstring path = data.substr(start, comma - start);
            wchar_t expanded[MAX_PATH * 2];
            DWORD length = ExpandEnvironmentStringsW(path.c_str(), expanded, ARRAYSIZE(expanded));
            if (length > 0 && length <= ARRAYSIZE(expanded)) {
                path = expanded;
            }
            paths.push_back(path);
            start = comma + 1;
        }
        return true;
    }
    return false;
}

// Reads the pixels of a cursor. Returns false if they cannot be read.
bool ReadCursorImage(HCURSOR cursor, CursorImage& image) {
    ICONINFO info{};
    if (!GetIconInfo(cursor, &info)) {
        return false;
    }

    bool ok = true;
    image.clear();
    HDC dc = GetDC(nullptr);
    for (HBITMAP bitmap : {info.hbmColor, info.hbmMask}) {
        if (!bitmap) {
            continue;
        }
        BITMAP header{};
        GetObjectW(bitmap, sizeof(header), &header);
        BITMAPINFO bitmapInfo{};
        bitmapInfo.bmiHeader.biSize = sizeof(bitmapInfo.bmiHeader);
        bitmapInfo.bmiHeader.biWidth = header.bmWidth;
        bitmapInfo.bmiHeader.biHeight = -header.bmHeight;  // Top-down rows.
        bitmapInfo.bmiHeader.biPlanes = 1;
        bitmapInfo.bmiHeader.biBitCount = 32;
        bitmapInfo.bmiHeader.biCompression = BI_RGB;
        const size_t offset = image.size();
        image.resize(offset + static_cast<size_t>(header.bmWidth) * header.bmHeight * 4);
        if (!GetDIBits(dc, bitmap, 0, header.bmHeight, image.data() + offset, &bitmapInfo,
                       DIB_RGB_COLORS)) {
            ok = false;
        }
    }
    ReleaseDC(nullptr, dc);

    if (info.hbmColor) {
        DeleteObject(info.hbmColor);
    }
    if (info.hbmMask) {
        DeleteObject(info.hbmMask);
    }
    return ok && !image.empty();
}

// Reads the pixels the system cursor with this id shows now. The system cursor is shared
// by all processes, so this can be read from the tool process.
bool ReadSystemCursorImage(DWORD systemId, CursorImage& image) {
    HCURSOR current = LoadCursorW(nullptr, MAKEINTRESOURCEW(systemId));
    return current && ReadCursorImage(current, image);
}

// Same size, and at most 1% of the bytes differ by more than a few levels.
bool SameImage(const CursorImage& a, const CursorImage& b) {
    if (a.empty() || a.size() != b.size()) {
        return false;
    }
    size_t different = 0;
    for (size_t i = 0; i < a.size(); i++) {
        if (std::abs(static_cast<int>(a[i]) - static_cast<int>(b[i])) > 8) {
            different++;
        }
    }
    return different * 100 <= a.size();
}

bool IsAnimated(const std::wstring& path) {
    return path.size() >= 4 && _wcsicmp(path.c_str() + path.size() - 4, L".ani") == 0;
}

// Loads each cursor of the scheme and puts it on the system cursor. The scheme selected
// in Mouse settings is reloaded first, so a cursor whose path is empty or whose file
// cannot be loaded, and a scheme that is not found, show that scheme and not the cursors
// of the previous pass. The cursors that were set are added to g_expected, together with
// the registry scheme's cursor they replace. Returns false if a cursor failed in a way
// that a later retry can fix. A missing file or scheme is a settings problem and does not
// count. With alreadyReloaded the system has just reloaded the registry scheme itself, so
// the mod does not reload it a second time, which would show the registry scheme's cursors
// for longer. Caller must hold g_mutex.
bool ApplyScheme(const std::wstring& schemeName, bool alreadyReloaded) {
    if (!alreadyReloaded) {
        SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
    }

    std::vector<std::wstring> paths;
    if (!ReadSchemePaths(schemeName, paths)) {
        Wh_Log(L"Cursor scheme \"%s\" not found", schemeName.c_str());
        return true;
    }

    bool allSet = true;
    const int size = GetSystemMetrics(SM_CXCURSOR);
    for (size_t i = 0; i < ARRAYSIZE(kRoleIds) && i < paths.size(); i++) {
        const std::wstring& path = paths[i];
        if (path.empty()) {
            continue;
        }
        HCURSOR cursor = static_cast<HCURSOR>(
            LoadImageW(nullptr, path.c_str(), IMAGE_CURSOR, size, size, LR_LOADFROMFILE));
        if (!cursor) {
            const DWORD error = GetLastError();
            Wh_Log(L"Cannot load %s (error %lu)", path.c_str(), error);
            if (error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND) {
                allSet = false;
            }
            continue;
        }

        // An animated cursor shows another frame at every read, so it cannot be compared.
        // The pixels are read before SetSystemCursor, which destroys the handle. The system
        // cursor still shows the registry scheme here, after the reload above.
        CursorImage image;
        CursorImage registryImage;
        const bool comparable = !IsAnimated(path) && ReadCursorImage(cursor, image);
        if (comparable) {
            ReadSystemCursorImage(kRoleIds[i], registryImage);
        }

        // On success SetSystemCursor takes ownership of the handle. On failure we
        // still own it and must destroy it.
        if (!SetSystemCursor(cursor, kRoleIds[i])) {
            Wh_Log(L"SetSystemCursor failed for %s (error %lu)", path.c_str(), GetLastError());
            DestroyCursor(cursor);
            allSet = false;
            continue;
        }
        if (comparable) {
            g_expected.push_back({kRoleIds[i], std::move(image), std::move(registryImage)});
        }
    }
    return allSet;
}

// Caller must hold g_mutex.
void ApplyCurrentThemeLocked(bool alreadyReloaded = false) {
    g_expected.clear();
    g_applyIncomplete = false;

    if (IsLightTheme()) {
        if (g_settings.lightScheme.empty()) {
            // The scheme the user selected in Mouse settings.
            SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
        } else {
            g_applyIncomplete = !ApplyScheme(g_settings.lightScheme, alreadyReloaded);
        }
    } else {
        g_applyIncomplete = !ApplyScheme(g_settings.darkScheme, alreadyReloaded);
    }

    // Keep only the cursors the system shows as they were set. One that already looks
    // different, for example because the system scaled it, could not be checked.
    g_expected.erase(std::remove_if(g_expected.begin(), g_expected.end(),
                                    [](const ExpectedCursor& expected) {
                                        CursorImage actual;
                                        const bool matches =
                                            ReadSystemCursorImage(expected.systemId, actual) &&
                                            SameImage(expected.image, actual);
                                        if (!matches) {
                                            Wh_Log(L"Cursor %lu cannot be verified", expected.systemId);
                                        }
                                        return !matches;
                                    }),
                     g_expected.end());
}

void ApplyCurrentTheme() {
    std::lock_guard<std::mutex> lock(g_mutex);
    ApplyCurrentThemeLocked();
}

// The first cursor of the last pass that differs from the registry scheme's cursor, or
// nullptr if there is none: then a reload changes nothing and there is nothing to check.
// One cursor is enough, since a reload puts back all of them. Caller must hold g_mutex.
const ExpectedCursor* CursorToCheck() {
    for (const ExpectedCursor& expected : g_expected) {
        if (!expected.registryImage.empty() && !SameImage(expected.image, expected.registryImage)) {
            return &expected;
        }
    }
    return nullptr;
}

bool MouseWatchNeeded() {
    std::lock_guard<std::mutex> lock(g_mutex);
    return CursorToCheck() != nullptr;
}

// Caller must hold g_mutex.
CursorState CheckCursors() {
    const ExpectedCursor* expected = CursorToCheck();
    if (!expected) {
        return CursorState::Applied;
    }
    CursorImage actual;
    if (!ReadSystemCursorImage(expected->systemId, actual)) {
        return CursorState::Other;
    }
    if (SameImage(expected->image, actual)) {
        return CursorState::Applied;
    }
    if (SameImage(expected->registryImage, actual)) {
        return CursorState::Reloaded;
    }
    return CursorState::Other;
}

// Applies the theme again if the registry scheme was reloaded over the cursors of the
// last pass, or, with retryIncomplete, if the last pass could not set every cursor.
// Returns what the check found; Reloaded means the theme was applied again.
CursorState RepairIfReloaded(bool retryIncomplete) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (retryIncomplete && g_applyIncomplete) {
        Wh_Log(L"The last pass was incomplete; applying again");
        ApplyCurrentThemeLocked();
        return CursorState::Reloaded;
    }
    const CursorState state = CheckCursors();
    if (state == CursorState::Reloaded) {
        Wh_Log(L"The cursors were reloaded from the registry scheme; applying again");
        ApplyCurrentThemeLocked(true);
    }
    return state;
}

DWORD CurrentDelayMs() {
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_settings.delayMs;
}

// Arms the one-shot change notification on the Personalize key.
bool ArmNotification(HKEY key, HANDLE event) {
    if (RegNotifyChangeKeyValue(key, FALSE, REG_NOTIFY_CHANGE_LAST_SET, event, TRUE) !=
        ERROR_SUCCESS) {
        Wh_Log(L"RegNotifyChangeKeyValue failed");
        return false;
    }
    return true;
}

// Opens an HKCU key for change notifications and arms the first one. Returns false, with
// nothing left open, if the key cannot be watched.
bool OpenWatchedKey(PCWSTR subKey, HKEY& key, HANDLE& event) {
    if (RegOpenKeyExW(HKEY_CURRENT_USER, subKey, 0, KEY_NOTIFY | KEY_QUERY_VALUE, &key) !=
        ERROR_SUCCESS) {
        Wh_Log(L"Cannot open %s", subKey);
        key = nullptr;
        return false;
    }
    event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!event || !ArmNotification(key, event)) {
        Wh_Log(L"Cannot watch %s", subKey);
        if (event) {
            CloseHandle(event);
            event = nullptr;
        }
        RegCloseKey(key);
        key = nullptr;
        return false;
    }
    return true;
}

// Raw mouse input from all programs (RIDEV_INPUTSINK), only while there is something to
// check, so in light mode with an empty "Light cursor scheme" the mod does not wake up on
// mouse input.
void WatchMouse(HWND window, bool watch, bool& watching) {
    if (watch == watching) {
        return;
    }
    RAWINPUTDEVICE device{};
    device.usUsagePage = 0x01;  // Generic desktop controls.
    device.usUsage = 0x02;      // Mouse.
    device.dwFlags = watch ? RIDEV_INPUTSINK : RIDEV_REMOVE;
    device.hwndTarget = watch ? window : nullptr;
    if (!RegisterRawInputDevices(&device, 1, sizeof(device))) {
        Wh_Log(L"RegisterRawInputDevices failed (error %lu)", GetLastError());
        return;
    }
    watching = watch;
}

LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_INPUT:
            g_mouseUsed = true;
            break;  // DefWindowProc frees the input data.
        case WM_SETTINGCHANGE:
            if (wParam == SPI_SETCURSORS) {
                g_reloadAnnounced = true;
            }
            break;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

// Milliseconds on a clock that is exact to the millisecond (GetTickCount64 advances only
// every 15.6 ms, too coarse for the series of checks).
ULONGLONG NowMs() {
    static const LONGLONG frequency = [] {
        LARGE_INTEGER value;
        QueryPerformanceFrequency(&value);
        return value.QuadPart;
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return static_cast<ULONGLONG>(counter.QuadPart * 1000 / frequency);
}

// Earliest of the deadlines that are set (0 means not set), as a wait timeout.
DWORD TimeoutUntil(ULONGLONG now, std::initializer_list<ULONGLONG> deadlines) {
    ULONGLONG next = 0;
    for (ULONGLONG deadline : deadlines) {
        if (deadline && (!next || deadline < next)) {
            next = deadline;
        }
    }
    if (!next) {
        return INFINITE;
    }
    return next > now ? static_cast<DWORD>(std::min<ULONGLONG>(next - now, INFINITE - 1)) : 0;
}

DWORD WINAPI WatchThreadProc(LPVOID) {
    // A hidden top-level window: a message-only window does not get the WM_SETTINGCHANGE
    // broadcast. It also receives the raw mouse input.
    HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = kWindowClass;
    const bool classRegistered = RegisterClassW(&windowClass) != 0;
    HWND window = classRegistered
                      ? CreateWindowExW(WS_EX_TOOLWINDOW, kWindowClass, L"", WS_POPUP, 0, 0, 0, 0,
                                        nullptr, nullptr, instance, nullptr)
                      : nullptr;
    if (!window) {
        Wh_Log(L"Cannot create the window (error %lu); reloads are noticed only at the checks after a pass",
               GetLastError());
    }

    // Change notifications are one-shot. Each is always armed BEFORE the value is read,
    // so a change that lands while a pass is running leaves the event signaled and
    // causes one more pass. Arming after the read would lose that change and leave
    // the cursors on the old theme until the next switch. PowerToys Light Switch
    // writes SystemUsesLightTheme and AppsUseLightTheme one after the other, with
    // broadcasts of up to 5 s in between, so such a late write is common at boot.
    HKEY themeKey = nullptr;
    HANDLE themeChanged = nullptr;
    const bool watchTheme = OpenWatchedKey(kPersonalizeKey, themeKey, themeChanged);
    if (!watchTheme) {
        Wh_Log(L"The theme is not watched");
    }
    // The selected cursor scheme (only read): when it changes outside a pass, for example
    // in Mouse settings or by a Windows theme with its own cursors, the registry cursors
    // the checks compare with are out of date, so the mod applies again on top of them.
    HKEY cursorsKey = nullptr;
    HANDLE cursorsChanged = nullptr;
    const bool watchCursors = OpenWatchedKey(kCursorsKey, cursorsKey, cursorsChanged);

    bool watchingMouse = false;
    bool mouseWanted = false;    // The last pass left a cursor that a reload would change.
    size_t verifyStep = 0;
    ULONGLONG applyAt = 0;       // Pass after a theme, settings or scheme change.
    ULONGLONG verifyAt = 0;      // Next check of the schedule after a pass.
    ULONGLONG inputCheckAt = 0;  // Check after mouse input.
    ULONGLONG followUpAt = 0;    // Second check after one that found another mod's cursor.
    // The series of checks after the first input after a pause: the next step (-1: none),
    // the time of that input, and the time of the last input the thread saw.
    int burstStep = -1;
    ULONGLONG burstStart = 0;
    ULONGLONG lastInputAt = 0;

    // A timer with 1 ms resolution: the timeout of the wait below is rounded up to the
    // system tick (up to 15.6 ms), too coarse for the series of checks. Without it (before
    // Windows 10 1803) the checks still work, only later.
    HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                          TIMER_ALL_ACCESS);

    // A later request moves the pass, so a burst of changes leads to one pass.
    auto scheduleApply = [&](DWORD delayMs) {
        applyAt = std::max(applyAt, NowMs() + delayMs);
    };

    // The checks start again after every pass of a theme, settings or scheme change.
    auto afterPass = [&](bool restartSchedule) {
        if (restartSchedule) {
            verifyStep = 0;
            verifyAt = NowMs() + kVerifyDelaysMs[0];
        }
        inputCheckAt = 0;
        followUpAt = 0;
        burstStep = -1;
        g_mouseUsed = false;
        mouseWanted = window && MouseWatchNeeded();
    };

    // First pass, after arming: the initial theme and any change during it are covered.
    ApplyCurrentTheme();
    afterPass(true);

    // The stop event comes first, so it wins over everything else.
    HANDLE handles[5];
    DWORD handleCount = 0;
    handles[handleCount++] = g_stopEvent;
    handles[handleCount++] = g_settingsEvent;
    const DWORD themeIndex = handleCount;
    if (watchTheme) {
        handles[handleCount++] = themeChanged;
    }
    const DWORD cursorsIndex = handleCount;
    if (watchCursors) {
        handles[handleCount++] = cursorsChanged;
    }
    const DWORD timerIndex = handleCount;
    if (timer) {
        handles[handleCount++] = timer;
    }

    while (true) {
        // Mouse input only matters while no pass or check is pending: one input is enough to
        // schedule a check, so the thread is not woken by every report of the mouse.
        if (window) {
            WatchMouse(window, mouseWanted && !applyAt && !inputCheckAt && !followUpAt,
                       watchingMouse);
        }

        // The window's thread waits only here, where it also handles its messages, so a
        // broadcast sender (the theme change itself) is never kept waiting. While a pass is
        // pending, the checks wait for it (the pass resets them), so only its time counts.
        const ULONGLONG waitStart = NowMs();
        const DWORD timeout =
            applyAt ? TimeoutUntil(waitStart, {applyAt})
                    : TimeoutUntil(waitStart, {verifyAt, inputCheckAt, followUpAt});
        DWORD waitTimeout = timeout;
        if (timer) {
            if (timeout == INFINITE) {
                CancelWaitableTimer(timer);
            } else {
                LARGE_INTEGER due;
                due.QuadPart = -static_cast<LONGLONG>(timeout) * 10000 - 1;  // Relative, in 100 ns.
                if (SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE)) {
                    waitTimeout = INFINITE;
                }
            }
        }
        const DWORD result = MsgWaitForMultipleObjectsEx(handleCount, handles, waitTimeout,
                                                         QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (result == WAIT_OBJECT_0) {
            break;  // Stop requested.
        }
        if (result == WAIT_OBJECT_0 + 1) {
            scheduleApply(0);  // Settings changed.
        } else if (watchTheme && result == WAIT_OBJECT_0 + themeIndex) {
            // Re-arm first; the theme is read at the pass. Wait so the cursor changes made
            // by the theme itself finish first.
            if (!ArmNotification(themeKey, themeChanged)) {
                break;
            }
            scheduleApply(CurrentDelayMs());
        } else if (watchCursors && result == WAIT_OBJECT_0 + cursorsIndex) {
            if (!ArmNotification(cursorsKey, cursorsChanged)) {
                break;
            }
            // Mouse settings writes the values one by one, then reloads the cursors.
            scheduleApply(kSchemeChangeDelayMs);
        } else if (timer && result == WAIT_OBJECT_0 + timerIndex) {
            // A deadline is due; they are handled below.
        } else if (result == WAIT_OBJECT_0 + handleCount) {
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                DispatchMessageW(&msg);
            }
        } else if (result != WAIT_TIMEOUT) {
            Wh_Log(L"MsgWaitForMultipleObjectsEx failed (error %lu)", GetLastError());
            break;
        }

        if (g_reloadAnnounced) {
            // A reload was announced, maybe with a newly selected scheme: apply on top of
            // it, which also takes the new registry cursors.
            g_reloadAnnounced = false;
            Wh_Log(L"Cursor reload announced; applying again");
            scheduleApply(0);
        }

        const ULONGLONG now = NowMs();
        if (applyAt) {
            // A pass is due anyway: no checks until then.
            if (now >= applyAt) {
                applyAt = 0;
                ApplyCurrentTheme();
                afterPass(true);
            }
            continue;
        }
        if (g_mouseUsed) {
            g_mouseUsed = false;
            if (!inputCheckAt) {
                if (!lastInputAt || now - lastInputAt >= kIdleGapMs) {
                    burstStep = 0;
                    burstStart = now;
                    inputCheckAt = now + kBurstDelaysMs[0];
                } else {
                    inputCheckAt = now + kInputCheckDelayMs;
                }
            }
            lastInputAt = now;
        }
        if (inputCheckAt && now >= inputCheckAt) {
            inputCheckAt = 0;
            const CursorState state = RepairIfReloaded(false);
            if (state == CursorState::Reloaded) {
                afterPass(false);
                continue;
            }
            if (burstStep >= 0 && ++burstStep < static_cast<int>(ARRAYSIZE(kBurstDelaysMs))) {
                inputCheckAt = burstStart + kBurstDelaysMs[burstStep];
            } else {
                burstStep = -1;
                if (state == CursorState::Other && !followUpAt) {
                    followUpAt = now + kFollowUpDelayMs;
                }
            }
        }
        if (followUpAt && now >= followUpAt) {
            followUpAt = 0;
            if (RepairIfReloaded(false) == CursorState::Reloaded) {
                afterPass(false);
                continue;
            }
        }
        if (verifyAt && now >= verifyAt) {
            verifyStep++;
            verifyAt = verifyStep < ARRAYSIZE(kVerifyDelaysMs) ? now + kVerifyDelaysMs[verifyStep] : 0;
            if (RepairIfReloaded(true) == CursorState::Reloaded) {
                afterPass(false);
            }
        }
    }

    if (window) {
        WatchMouse(window, false, watchingMouse);
        DestroyWindow(window);
    }
    if (classRegistered) {
        UnregisterClassW(kWindowClass, instance);
    }
    for (HANDLE event : {themeChanged, cursorsChanged, timer}) {
        if (event) {
            CloseHandle(event);
        }
    }
    for (HKEY key : {themeKey, cursorsKey}) {
        if (key) {
            RegCloseKey(key);
        }
    }
    return 0;
}

}  // namespace

BOOL WhTool_ModInit() {
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        ReadSettings();
    }

    // 0.5.1 wrote these for diagnosis; they are not used any more.
    Wh_DeleteValue(L"lastStart");
    Wh_DeleteValue(L"lastRepair");
    Wh_DeleteValue(L"repairCount");

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_settingsEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_settingsEvent) {
        Wh_Log(L"CreateEventW failed (error %lu)", GetLastError());
        if (g_stopEvent) {
            CloseHandle(g_stopEvent);
            g_stopEvent = nullptr;
        }
        if (g_settingsEvent) {
            CloseHandle(g_settingsEvent);
            g_settingsEvent = nullptr;
        }
        return FALSE;
    }

    // The initial theme is applied by the watcher thread, after the change
    // notification is armed, so a change during the first pass is not lost.
    g_watchThread = CreateThread(nullptr, 0, WatchThreadProc, nullptr, 0, nullptr);
    if (!g_watchThread) {
        Wh_Log(L"CreateThread failed (error %lu)", GetLastError());
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        CloseHandle(g_settingsEvent);
        g_settingsEvent = nullptr;
        SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        ReadSettings();
    }
    // The watcher thread applies, since it owns the window that watches the mouse.
    if (g_settingsEvent) {
        SetEvent(g_settingsEvent);
    }
}

void WhTool_ModUninit() {
    // The watcher must end before the DLL unloads, otherwise the tool process crashes.
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_watchThread) {
        WaitForSingleObject(g_watchThread, INFINITE);
        CloseHandle(g_watchThread);
        g_watchThread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_settingsEvent) {
        CloseHandle(g_settingsEvent);
        g_settingsEvent = nullptr;
    }

    // Reload the cursors from the registry scheme, which is the user's own choice.
    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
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
