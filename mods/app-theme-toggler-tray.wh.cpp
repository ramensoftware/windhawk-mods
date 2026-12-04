// ==WindhawkMod==
// @id              app-theme-toggler-tray
// @name            App Theme Toggler Tray
// @description     Toggle the default app mode with a sun/moon tray icon. Windows/taskbar mode stays unchanged.
// @version         0.2.2
// @author          Cole Shaffer
// @github          https://github.com/0xcs
// @homepage        https://github.com/0xcs/app-theme-toggler-tray
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -lshell32 -ladvapi32 -lgdi32 -luser32
// ==/WindhawkMod==

// SPDX-License-Identifier: MIT
// Derived from Husam-Abdulraheem's Theme Toggler Tray 1.2.2, source blob
// 9e532b22cde705e15e710fe2f777c3db618a8051 in ramensoftware/windhawk-mods.
// Local rewrite: 2026-12-03. This fork is not an upstream release.
// Original author: Husam-Abdulraheem (https://github.com/Husam-Abdulraheem).
// The dedicated-process bootstrap at the end is adapted from upstream with
// fail-closed session lookup and hook-installation checks.
/*
MIT License
Copyright (c) Husam-Abdulraheem and contributors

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
# App Theme Toggler Tray

Single-click the sun (current app mode: light) or moon (dark) to toggle
"Choose your default app mode" only. Windows/taskbar mode stays unchanged.
Right-click for explicit Light apps/Dark apps,
one notification refresh, or Windows color settings. Keyboard activation works.
External changes update the icon; custom mixed modes are shown in the tooltip.

Unlike the upstream Theme Toggler Tray 1.2.2, this mod changes only app mode.
Keep Windows Dark and your taskbar appearance while switching apps Light/Dark.
The user reported no multi-monitor issues with app-only switching on their
setup; this is not a universal multi-monitor compatibility guarantee.

Runs only in a dedicated windhawk.exe process using the official Windhawk 1.7.3
tool-mod bootstrap. No elevation request, no game/Explorer injection by this mod, no
Explorer restart, no private theme exports. Windows personalization registry
values and "ImmersiveColorSet" remain compatibility conventions, not a supported
public API for changing the entire Windows theme.

Scheduling is OFF by default. If enabled, local HH:MM boundaries set app mode only.
Enabling/reloading a schedule, resuming, or a clock/time-zone change reconciles
the scheduled mode. Manual changes otherwise last until the next boundary.
No repeating polling timer. A missing/invalid app-mode value refuses a toggle;
select an app mode in Windows Settings to establish a valid value first.

Disable the original Theme Toggler Tray and the older local
theme-toggler-tray-safe build before enabling this mod. In Windhawk,
create a new mod, paste this entire file, compile, and enable. Keep the include
rule restricted to windhawk.exe. Existing host privileges are supported. Enable
Windhawk debug logging to see diagnostics, including write/notification errors.

The icon may start under the hidden-icons arrow. Drag the sun/moon beside the
clock, or use Windows Taskbar settings > Other system tray icons. Because the
host is windhawk.exe, Windows may label the entry Windhawk; identify it by the
sun/moon and the "App Theme Toggler Tray" tooltip. Windows controls visibility.
The icon has a stable GUID so its identity survives tool-process restarts.

**Issue #5893 is NOT confirmed fixed.** Version 0.2.0 preserves Windows mode
instead of switching taskbars. That scope change is not a fix for the upstream
secondary-taskbar theme bug. See the investigation and multi-monitor test plan.

Original: https://github.com/ramensoftware/windhawk-mods/blob/4859d479f73c86feed28cd9e3b9f50d98c8b5a8b/mods/theme-toggler-tray.wh.cpp
Issue: https://github.com/ramensoftware/windhawk-mods/issues/5893
Fork maintainer: Cole Shaffer (https://github.com/0xcs).
MIT license and original-author attribution are retained above.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- schedule_enabled: false
  $name: Enable daily app-mode schedule
- light_at: "07:00"
  $name: Light app mode starts (local HH:MM)
- dark_at: "19:00"
  $name: Dark app mode starts (local HH:MM)
- diagnostic_logging: false
  $name: Log taskbar notification recipients and external changes
  $description: Also enable Windhawk debug logging. Logs no window titles or personal paths.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <windowsx.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwchar>

namespace ThemeTray {
constexpr wchar_t kPersonalize[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
// Watching the ancestor also catches deletion/recreation of Themes/Personalize.
constexpr wchar_t kWatchPath[] = L"Software\\Microsoft\\Windows\\CurrentVersion";
constexpr wchar_t kApps[] = L"AppsUseLightTheme";
constexpr wchar_t kSystem[] = L"SystemUsesLightTheme";
constexpr wchar_t kClass[] = L"ThemeTogglerTraySafe.Owner.v1";
// Stable across versions and process restarts. Do not regenerate at startup.
constexpr GUID kTrayGuid{0xac47f96e, 0x7bb2, 0x4be8,
    {0x97, 0xcf, 0xb6, 0x53, 0x94, 0x2e, 0x5d, 0x10}};
constexpr UINT kTrayMessage = WM_APP + 1;
constexpr UINT kSyncMessage = WM_APP + 2;
constexpr UINT_PTR kRetryTimer = 1;
constexpr unsigned kMaxRetries = 5;
constexpr ULONGLONG kMinute = 600000000ULL;
constexpr ULONGLONG kDay = 1440 * kMinute;

void LogError(PCWSTR operation, DWORD error) {
    Wh_Log(L"%s failed: error=%lu", operation, error);
}

struct RegistryIo {
    decltype(&RegQueryValueExW) query = RegQueryValueExW;
    decltype(&RegSetValueExW) set = RegSetValueExW;
};

struct Theme {
    DWORD apps = 0;
    DWORD system = 0;
    bool systemKnown = false; // Read-only: icon contrast and tooltip context.
};

LSTATUS ReadValue(const RegistryIo& io, HKEY key, PCWSTR name, DWORD& value) {
    DWORD type = 0, size = sizeof(value);
    LSTATUS e = io.query(key, name, nullptr, &type,
                         reinterpret_cast<BYTE*>(&value), &size);
    if (e != ERROR_SUCCESS) return e;
    return type == REG_DWORD && size == sizeof(value) && value <= 1
               ? ERROR_SUCCESS : ERROR_INVALID_DATA;
}

LSTATUS ReadTheme(const RegistryIo& io, HKEY key, Theme& theme) {
    LSTATUS e = ReadValue(io, key, kApps, theme.apps);
    theme.systemKnown = ReadValue(io, key, kSystem, theme.system) == ERROR_SUCCESS;
    // Windows mode is optional context; it must never gate app-only switching.
    return e;
}

struct WriteResult {
    LSTATUS error = ERROR_SUCCESS;
    bool touched = false;
    DWORD target = 0;
};

// The ONLY writable preference is AppsUseLightTheme. Never write or restore
// Windows mode, including on failures and scheduled changes. Readback detects
// observed competing app-mode edits; query+set is not compare-and-swap.
WriteResult WriteAppMode(const RegistryIo& io, HKEY key, int requested) {
    WriteResult r;
    if (requested < -1 || requested > 1) {
        r.error = ERROR_INVALID_PARAMETER;
        return r;
    }
    DWORD before = 0;
    r.error = ReadValue(io, key, kApps, before);
    if (r.error != ERROR_SUCCESS) return r;
    r.target = requested == -1 ? 1 - before : static_cast<DWORD>(requested);
    if (before != r.target) {
        r.error = io.set(key, kApps, 0, REG_DWORD,
                        reinterpret_cast<const BYTE*>(&r.target), sizeof(r.target));
        if (r.error != ERROR_SUCCESS) return r;
        r.touched = true;
    }
    DWORD after = 0;
    r.error = ReadValue(io, key, kApps, after);
    if (r.error == ERROR_SUCCESS && after != r.target) r.error = ERROR_RETRY;
    return r;
}

bool ParseTime(PCWSTR text, int& minute) {
    if (!text || wcslen(text) != 5 || text[2] != L':') return false;
    for (int i : {0, 1, 3, 4}) if (text[i] < L'0' || text[i] > L'9') return false;
    int h = (text[0] - L'0') * 10 + text[1] - L'0';
    int m = (text[3] - L'0') * 10 + text[4] - L'0';
    if (h > 23 || m > 59) return false;
    minute = h * 60 + m;
    return true;
}

ULONGLONG Ticks(const FILETIME& ft) {
    return (static_cast<ULONGLONG>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
}
FILETIME AsFileTime(ULONGLONG n) {
    return {static_cast<DWORD>(n), static_cast<DWORD>(n >> 32)};
}

// Compute actual UTC boundaries for yesterday through two days ahead. This also
// gives a stable current mode during the repeated DST hour. Windows chooses the
// first occurrence of an ambiguous local time. A nonexistent time advances to
// the first valid local minute (up to a 3-hour DST gap).
bool ScheduleAt(const DYNAMIC_TIME_ZONE_INFORMATION& zone, const SYSTEMTIME& utc,
                int light, int dark, DWORD& mode, ULONGLONG& next) {
    SYSTEMTIME local;
    FILETIME nowFt, dateFt;
    if (light < 0 || light >= 1440 || dark < 0 || dark >= 1440 || light == dark ||
        !SystemTimeToTzSpecificLocalTimeEx(&zone, &utc, &local) ||
        !SystemTimeToFileTime(&utc, &nowFt)) return false;
    local.wHour = local.wMinute = local.wSecond = local.wMilliseconds = 0;
    if (!SystemTimeToFileTime(&local, &dateFt)) return false;
    const ULONGLONG now = Ticks(nowFt), date = Ticks(dateFt);
    ULONGLONG previous = 0;
    next = MAXULONGLONG;
    for (int day = -1; day <= 2; ++day) {
        for (int kind = 0; kind != 2; ++kind) {
            const int minute = kind == 0 ? light : dark;
            for (int advance = 0; advance <= 180; ++advance) {
                FILETIME candidate = AsFileTime(date + static_cast<LONGLONG>(day) *
                    static_cast<LONGLONG>(kDay) + (minute + advance) * kMinute);
                SYSTEMTIME wall, converted, back;
                FILETIME convertedFt, backFt;
                if (!FileTimeToSystemTime(&candidate, &wall) ||
                    !TzSpecificLocalTimeToSystemTimeEx(&zone, &wall, &converted) ||
                    !SystemTimeToTzSpecificLocalTimeEx(&zone, &converted, &back) ||
                    !SystemTimeToFileTime(&back, &backFt) ||
                    !SystemTimeToFileTime(&converted, &convertedFt)) return false;
                if (Ticks(candidate) != Ticks(backFt)) continue;
                ULONGLONG at = Ticks(convertedFt);
                if (at <= now && at >= previous) {
                    previous = at;
                    mode = kind == 0 ? 1 : 0;
                }
                if (at > now && at < next) next = at;
                break;
            }
        }
    }
    return previous != 0 && next != MAXULONGLONG;
}

// Original vector-like rasterization: premultiplied BGRA, transparent background.
// No downloaded assets, fonts, stock-icon ownership ambiguity, or GDI+ runtime.
HICON MakeIcon(int size, bool light, COLORREF color) {
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = size;
    info.bmiHeader.biHeight = -size;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap) return nullptr;
    auto* pixels = static_cast<DWORD*>(bits);
    for (int y = 0; y < size; ++y) for (int x = 0; x < size; ++x) {
        unsigned coverage = 0;
        for (int sy = 0; sy < 4; ++sy) for (int sx = 0; sx < 4; ++sx) {
            const double px = (x + (sx + 0.5) / 4.0) * 32 / size - 16;
            const double py = (y + (sy + 0.5) / 4.0) * 32 / size - 16;
            const double radius = std::sqrt(px * px + py * py);
            bool inside;
            if (light) {
                // A larger disk and eight rounded, substantial rays remain
                // legible at 16 px. The half-pixel outer margin avoids clipping.
                const double angle = std::atan2(py, px);
                const double rayAngle = std::round(angle / (3.141592653589793 / 4)) *
                                        (3.141592653589793 / 4);
                const double along = px * std::cos(rayAngle) + py * std::sin(rayAngle);
                const double across = -px * std::sin(rayAngle) + py * std::cos(rayAngle);
                const double endDistance = along - std::clamp(along, 11.0, 13.5);
                inside = radius <= 8.0 ||
                         endDistance * endDistance + across * across <= 2.25;
            } else {
                // Fill more of the slot with a broader crescent, keeping a
                // clear cutout through the center so it differs from the sun.
                inside = radius <= 14.5 &&
                         (px - 6) * (px - 6) + (py + 5) * (py + 5) > 156.25;
            }
            coverage += inside;
        }
        const DWORD alpha = (coverage * 255 + 8) / 16;
        pixels[y * size + x] = (alpha << 24) |
            ((GetRValue(color) * alpha / 255) << 16) |
            ((GetGValue(color) * alpha / 255) << 8) | (GetBValue(color) * alpha / 255);
    }
    // Fully opaque AND mask; alpha determines transparency for 32-bit icons.
    HBITMAP mask = CreateBitmap(size, size, 1, 1, nullptr);
    HICON icon = nullptr;
    if (mask) {
        HDC dc = CreateCompatibleDC(nullptr);
        if (dc) {
            HGDIOBJ old = SelectObject(dc, mask);
            PatBlt(dc, 0, 0, size, size, BLACKNESS);
            SelectObject(dc, old);
            DeleteDC(dc);
            ICONINFO ii{TRUE, 0, 0, mask, bitmap};
            icon = CreateIconIndirect(&ii);
        }
        DeleteObject(mask);
    }
    DeleteObject(bitmap);
    return icon;
}

HANDLE g_stop = nullptr, g_ready = nullptr, g_settings = nullptr, g_thread = nullptr;
std::atomic<HWND> g_ownerWindow{nullptr};
SRWLOCK g_lifecycle = SRWLOCK_INIT;
bool g_initialized = false;  // Published through g_ready; read after waiting.
bool g_hostElevated = false; // Set before starting the window thread.

struct State {
    HWND hwnd = nullptr;
    HINSTANCE instance = nullptr;
    UINT taskbarCreated = 0;
    NOTIFYICONDATAW nid{};
    HICON icon = nullptr;
    bool iconAdded = false, version4 = false, valid = false, highContrast = false;
    bool syncQueued = false, schedule = false;
    bool classRegistered = false;
    bool haveZone = false;
    DYNAMIC_TIME_ZONE_INFORMATION lastZone{};
    int light = 420, dark = 1140;
    unsigned retries = 0;
    Theme theme;
    HKEY watchKey = nullptr;
    HANDLE registryEvent = nullptr, timer = nullptr, notifyEvent = nullptr, notifier = nullptr;
    bool watching = false;
    std::atomic<bool> diagnostic{false};
    // All remaining state belongs exclusively to the window thread.
};

void Sync(State& s);
void ArmSchedule(State& s, bool apply);

struct Broadcast {
    State* state;
    ULONGLONG start;
    unsigned sent = 0, failed = 0;
    bool interrupted = false;
};

BOOL CALLBACK NotifyWindow(HWND window, LPARAM parameter) {
    auto& b = *reinterpret_cast<Broadcast*>(parameter);
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    if (pid == GetCurrentProcessId()) return TRUE; // no self-send/deadlock
    const ULONGLONG elapsed = GetTickCount64() - b.start;
    if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0 || elapsed >= 3000) {
        b.interrupted = true;
        return FALSE;
    }
    wchar_t cls[96]{};
    GetClassNameW(window, cls, ARRAYSIZE(cls));
    const bool taskbar = wcscmp(cls, L"Shell_TrayWnd") == 0 ||
                         wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0;
    DWORD_PTR result = 0;
    SetLastError(ERROR_SUCCESS);
    LRESULT ok = SendMessageTimeoutW(window, WM_SETTINGCHANGE, 0,
        reinterpret_cast<LPARAM>(L"ImmersiveColorSet"),
        SMTO_ABORTIFHUNG | SMTO_BLOCK | SMTO_ERRORONEXIT,
        static_cast<UINT>(std::min<ULONGLONG>(100, 3000 - elapsed)), &result);
    DWORD error = ok ? ERROR_SUCCESS : GetLastError();
    if (ok) ++b.sent; else ++b.failed;
    if (taskbar && b.state->diagnostic.load()) {
        Wh_Log(L"notify #%u %s hwnd=%p pid=%lu result=%lld error=%lu elapsed=%llu ms",
            b.sent + b.failed, cls, window, pid, static_cast<long long>(ok), error,
            GetTickCount64() - b.start);
    }
    return TRUE;
}

DWORD WINAPI Notifier(void* parameter) {
    auto& s = *static_cast<State*>(parameter);
    HANDLE waits[]{g_stop, s.notifyEvent};
    for (;;) {
        DWORD wait = WaitForMultipleObjects(ARRAYSIZE(waits), waits, FALSE, INFINITE);
        if (wait == WAIT_OBJECT_0) break;
        if (wait != WAIT_OBJECT_0 + 1) { LogError(L"Notifier wait", GetLastError()); break; }
        // Per-window timeouts with a TOTAL budget, not timeout * window count.
        // Class names are diagnostic only; delivery order isn't a theme barrier.
        Broadcast b{&s, GetTickCount64()};
        SetLastError(ERROR_SUCCESS);
        BOOL enumerated = EnumWindows(NotifyWindow, reinterpret_cast<LPARAM>(&b));
        if (!enumerated && !b.interrupted) LogError(L"EnumWindows", GetLastError());
        Wh_Log(L"Theme notification: delivered=%u failed/timed-out=%u interrupted=%d elapsed=%llu ms. Rendering unverified.",
               b.sent, b.failed, b.interrupted, GetTickCount64() - b.start);
    }
    return 0;
}

void RequestNotify(State& s) {
    if (!SetEvent(s.notifyEvent)) {
        LogError(L"SetEvent notification", GetLastError());
    }
}

void ShowError(State& s, PCWSTR text) {
    Wh_Log(L"%s", text);
    if (!s.iconAdded) return;
    NOTIFYICONDATAW info = s.nid;
    info.uFlags = NIF_INFO | NIF_GUID;
    info.dwInfoFlags = NIIF_WARNING;
    wcsncpy_s(info.szInfoTitle, L"Theme toggle could not complete", _TRUNCATE);
    wcsncpy_s(info.szInfo, text, _TRUNCATE);
    if (!Shell_NotifyIconW(NIM_MODIFY, &info)) Wh_Log(L"Tray error balloon unavailable");
}

void Apply(State& s, int requested) {
    HIGHCONTRASTW contrast{sizeof(contrast)};
    if (!SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0)) {
        LogError(L"SPI_GETHIGHCONTRAST", GetLastError());
        return;
    }
    if (contrast.dwFlags & HCF_HIGHCONTRASTON) {
        ShowError(s, L"Contrast theme is active. Change it in Windows Settings first.");
        return;
    }
    HKEY key = nullptr;
    LSTATUS e = RegOpenKeyExW(HKEY_CURRENT_USER, kPersonalize, 0,
                            KEY_QUERY_VALUE | KEY_SET_VALUE, &key);
    if (e != ERROR_SUCCESS) {
        LogError(L"RegOpenKeyEx (write)", e);
        ShowError(s, L"Cannot open personalization settings. See Windhawk debug log.");
        return;
    }
    WriteResult r = WriteAppMode({}, key, requested);
    LSTATUS closeError = RegCloseKey(key);
    if (closeError != ERROR_SUCCESS) LogError(L"RegCloseKey (write)", closeError);
    Wh_Log(L"App mode request target=%lu changed=%d status=%ld; Windows mode untouched",
           r.target, r.touched, r.error);
    // Notify after a successful write even if its subsequent readback failed.
    if (r.touched) RequestNotify(s);
    Sync(s); // Read actual registry state; never optimistically claim success.
    if (r.error != ERROR_SUCCESS) {
        ShowError(s, L"App mode could not be verified. Check Windows Settings and the Windhawk log.");
    }
}

bool ArmWatch(State& s) {
    if (s.watching) return true;
    if (!s.watchKey) {
        LSTATUS e = RegOpenKeyExW(HKEY_CURRENT_USER, kWatchPath, 0, KEY_NOTIFY, &s.watchKey);
        if (e != ERROR_SUCCESS) { LogError(L"RegOpenKeyEx (watch)", e); return false; }
    }
    // This auto-reset event was consumed by the wait. Arm BEFORE reading state.
    LSTATUS e = RegNotifyChangeKeyValue(s.watchKey, TRUE,
        REG_NOTIFY_CHANGE_LAST_SET | REG_NOTIFY_CHANGE_NAME | REG_NOTIFY_CHANGE_SECURITY,
        s.registryEvent, TRUE);
    if (e != ERROR_SUCCESS) {
        LogError(L"RegNotifyChangeKeyValue", e);
        RegCloseKey(s.watchKey);
        s.watchKey = nullptr;
        ResetEvent(s.registryEvent); // closing a watched key can signal it
        return false;
    }
    s.watching = true;
    return true;
}

void RetryTray(State& s) {
    if (s.retries >= kMaxRetries) {
        Wh_Log(L"Tray retry budget exhausted; waiting for next shell/display event");
        return;
    }
    UINT delay = 250u << s.retries++;
    if (!SetTimer(s.hwnd, kRetryTimer, delay, nullptr)) LogError(L"SetTimer tray retry", GetLastError());
}

void UpdateTray(State& s) {
    const UINT dpi = GetDpiForSystem();
    const int size = std::clamp(GetSystemMetricsForDpi(SM_CXSMICON, dpi), 16, 64);
    COLORREF color = s.highContrast ? GetSysColor(COLOR_WINDOWTEXT)
        : !s.valid ? RGB(128, 128, 128)
        : s.theme.systemKnown && s.theme.system ? RGB(24, 24, 24) : RGB(255, 255, 255);
    // Shape follows apps; color contrasts with the independently selected shell.
    HICON next = MakeIcon(size, s.valid && s.theme.apps, color);
    if (!next) { LogError(L"MakeIcon", GetLastError()); RetryTray(s); return; }
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = s.hwnd;
    nid.uID = 1;
    nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP | NIF_GUID;
    nid.guidItem = kTrayGuid;
    nid.uCallbackMessage = kTrayMessage;
    nid.hIcon = next;
    if (!s.valid) {
        wcscpy_s(nid.szTip, L"App Theme Toggler Tray\nApp mode unavailable - open Windows color settings");
    } else {
        swprintf_s(nid.szTip, L"App Theme Toggler Tray\nApps: %s; Windows: %s (unchanged)%s. Click for %s apps.",
            s.theme.apps ? L"Light" : L"Dark",
            !s.theme.systemKnown ? L"Unknown" : s.theme.system ? L"Light" : L"Dark",
            s.highContrast ? L" (contrast theme active)" : L"",
            s.theme.apps ? L"Dark" : L"Light");
    }
    bool added = false;
    BOOL ok = s.iconAdded ? Shell_NotifyIconW(NIM_MODIFY, &nid) : FALSE;
    if (!ok) {
        s.iconAdded = false;
        ok = Shell_NotifyIconW(NIM_ADD, &nid);
        added = ok;
        // A transient MODIFY failure or duplicate TaskbarCreated can leave the
        // previous icon alive. Recover it rather than retrying duplicate ADDs.
        if (!ok && Shell_NotifyIconW(NIM_MODIFY, &nid)) {
            ok = TRUE;
            added = true; // negotiate the callback version again after recovery
        }
    }
    if (!ok) {
        // The shell does not document useful GetLastError information here.
        Wh_Log(L"Shell_NotifyIcon add/modify failed");
        DestroyIcon(next);
        RetryTray(s);
        return;
    }
    if (s.icon) DestroyIcon(s.icon);
    s.icon = next;
    s.nid = nid;
    s.iconAdded = true;
    if (added) {
        NOTIFYICONDATAW version = nid;
        version.uVersion = NOTIFYICON_VERSION_4;
        s.version4 = Shell_NotifyIconW(NIM_SETVERSION, &version) != FALSE;
        if (!s.version4) Wh_Log(L"NIM_SETVERSION failed; using legacy mouse callbacks");
    }
    s.retries = 0;
    KillTimer(s.hwnd, kRetryTimer);
}

void Sync(State& s) {
    ArmWatch(s);
    Theme next;
    HKEY key = nullptr;
    LSTATUS e = RegOpenKeyExW(HKEY_CURRENT_USER, kPersonalize, 0, KEY_QUERY_VALUE, &key);
    if (e == ERROR_SUCCESS) {
        e = ReadTheme({}, key, next);
        LSTATUS closeError = RegCloseKey(key);
        if (closeError != ERROR_SUCCESS) LogError(L"RegCloseKey (read)", closeError);
    }
    HIGHCONTRASTW contrast{sizeof(contrast)};
    BOOL contrastRead = SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0);
    bool highContrast = contrastRead && (contrast.dwFlags & HCF_HIGHCONTRASTON);
    bool valid = e == ERROR_SUCCESS;
    bool changed = valid != s.valid || highContrast != s.highContrast ||
                   (valid && (next.apps != s.theme.apps ||
                    next.systemKnown != s.theme.systemKnown ||
                    (next.systemKnown && next.system != s.theme.system)));
    if (!valid && (s.valid || !s.icon)) LogError(L"Read theme values", e);
    s.valid = valid;
    s.highContrast = highContrast;
    if (valid) s.theme = next;
    if (s.diagnostic.load() && changed)
        Wh_Log(L"Observed app mode valid=%d apps=%lu systemKnown=%d system=%lu contrast=%d",
               valid, s.theme.apps, s.theme.systemKnown, s.theme.system, highContrast);
    if (changed || !s.iconAdded) UpdateTray(s);
}

void ArmSchedule(State& s, bool apply) {
    CancelWaitableTimer(s.timer);
    // A canceled synchronization timer can remain signaled: consume it once.
    WaitForSingleObject(s.timer, 0);
    if (!s.schedule) return;
    SYSTEMTIME now;
    GetSystemTime(&now);
    DYNAMIC_TIME_ZONE_INFORMATION zone{};
    if (GetDynamicTimeZoneInformation(&zone) == TIME_ZONE_ID_INVALID) {
        LogError(L"GetDynamicTimeZoneInformation", GetLastError()); return;
    }
    const bool zoneChanged = s.haveZone &&
        (wcscmp(s.lastZone.TimeZoneKeyName, zone.TimeZoneKeyName) != 0 ||
         s.lastZone.Bias != zone.Bias || s.lastZone.StandardBias != zone.StandardBias ||
         s.lastZone.DaylightBias != zone.DaylightBias ||
         s.lastZone.DynamicDaylightTimeDisabled != zone.DynamicDaylightTimeDisabled ||
         memcmp(&s.lastZone.StandardDate, &zone.StandardDate, sizeof(SYSTEMTIME)) != 0 ||
         memcmp(&s.lastZone.DaylightDate, &zone.DaylightDate, sizeof(SYSTEMTIME)) != 0);
    s.lastZone = zone;
    s.haveZone = true;
    DWORD mode = 0;
    ULONGLONG next;
    if (!ScheduleAt(zone, now, s.light, s.dark, mode, next)) {
        Wh_Log(L"Cannot compute schedule; no timer armed"); return;
    }
    LARGE_INTEGER due;
    due.QuadPart = static_cast<LONGLONG>(next);
    if (!SetWaitableTimer(s.timer, &due, 0, nullptr, nullptr, FALSE)) {
        LogError(L"SetWaitableTimer", GetLastError()); return;
    }
    if (s.diagnostic.load()) Wh_Log(L"Schedule armed: UTC FILETIME=%llu target now=%lu", next, mode);
    if ((apply || zoneChanged) && s.valid && !s.highContrast &&
        s.theme.apps != mode) Apply(s, mode);
}

void LoadSettings(State& s) {
    bool enabled = Wh_GetIntSetting(L"schedule_enabled") != 0;
    s.diagnostic.store(Wh_GetIntSetting(L"diagnostic_logging") != 0);
    PCWSTR light = Wh_GetStringSetting(L"light_at");
    PCWSTR dark = Wh_GetStringSetting(L"dark_at");
    bool valid = ParseTime(light, s.light) && ParseTime(dark, s.dark) && s.light != s.dark;
    if (light) Wh_FreeStringSetting(light);
    if (dark) Wh_FreeStringSetting(dark);
    s.schedule = enabled && valid;
    if (enabled && !valid) Wh_Log(L"Invalid schedule; disabled. Use distinct HH:MM times.");
    Wh_Log(L"Settings: schedule=%d diagnostics=%d", s.schedule, s.diagnostic.load());
    Sync(s);
    ArmSchedule(s, true);
}

void ShowMenu(State& s, POINT point) {
    HMENU menu = CreatePopupMenu();
    if (!menu) { LogError(L"CreatePopupMenu", GetLastError()); return; }
    UINT disabled = !s.valid || s.highContrast ? MF_GRAYED : 0;
    AppendMenuW(menu, MF_STRING | disabled, 1, L"Light apps");
    AppendMenuW(menu, MF_STRING | disabled, 2, L"Dark apps");
    AppendMenuW(menu, MF_STRING, 3, L"Refresh theme notification once");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, 4, L"Windows color settings");
    SetForegroundWindow(s.hwnd);
    UINT command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                                 point.x, point.y, 0, s.hwnd, nullptr);
    DestroyMenu(menu);
    // Required by the notification-area context-menu convention.
    PostMessageW(s.hwnd, WM_NULL, 0, 0);
    if (command == 1 || command == 2) Apply(s, command == 1 ? 1 : 0);
    if (command == 3) RequestNotify(s);
    if (command == 4) {
        auto result = reinterpret_cast<INT_PTR>(ShellExecuteW(s.hwnd, L"open",
            L"ms-settings:colors", nullptr, nullptr, SW_SHOWNORMAL));
        if (result <= 32) Wh_Log(L"Opening color settings failed: %lld", static_cast<long long>(result));
    }
    if (s.iconAdded) Shell_NotifyIconW(NIM_SETFOCUS, &s.nid);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wp, LPARAM lp) {
    if (message == WM_NCCREATE) {
        auto* s = static_cast<State*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        s->hwnd = hwnd;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(s));
    }
    auto* s = reinterpret_cast<State*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (!s) return DefWindowProcW(hwnd, message, wp, lp);
    if (s->taskbarCreated && message == s->taskbarCreated) {
        Wh_Log(L"TaskbarCreated: rebuilding notification icon");
        s->iconAdded = false;
        s->version4 = false;
        s->retries = 0;
        UpdateTray(*s);
        return 0;
    }
    switch (message) {
        case kTrayMessage: {
            UINT event = s->version4 ? LOWORD(lp) : static_cast<UINT>(lp);
            if ((s->version4 && (event == NIN_SELECT || event == NIN_KEYSELECT)) ||
                (!s->version4 && event == WM_LBUTTONUP)) Apply(*s, -1);
            // Version 4 may also deliver mouse messages. Do not handle both!
            if (event == WM_CONTEXTMENU || (!s->version4 && event == WM_RBUTTONUP)) {
                POINT point{GET_X_LPARAM(wp), GET_Y_LPARAM(wp)};
                if (!s->version4 || (point.x == -1 && point.y == -1)) GetCursorPos(&point);
                ShowMenu(*s, point);
            }
            return 0;
        }
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED:
        case WM_SYSCOLORCHANGE:
            // Never dereference a foreign lParam. Coalesce and read the registry.
            if (!s->syncQueued) {
                s->syncQueued = PostMessageW(hwnd, kSyncMessage, 0, 0) != FALSE;
                if (!s->syncQueued) LogError(L"PostMessage sync", GetLastError());
            }
            return 0;
        case kSyncMessage:
            s->syncQueued = false;
            Sync(*s);
            // A time-zone change can arrive as WM_SETTINGCHANGE. Re-arm without
            // overriding a manual theme choice on every ordinary setting change.
            ArmSchedule(*s, false);
            return 0;
        case WM_TIMECHANGE:
            Sync(*s);
            ArmSchedule(*s, true);
            return 0;
        case WM_POWERBROADCAST:
            if (wp == PBT_APMRESUMEAUTOMATIC) { Sync(*s); ArmSchedule(*s, true); }
            return TRUE;
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            s->retries = 0;
            UpdateTray(*s);
            return 0;
        case WM_TIMER:
            if (wp == kRetryTimer) {
                KillTimer(hwnd, kRetryTimer); // explicitly one-shot, bounded attempts
                UpdateTray(*s);
            }
            return 0;
        case WM_CLOSE:
            EndMenu(); // Also release a modal context menu during shutdown.
            SetEvent(g_stop);
            return 0;
        case WM_QUERYENDSESSION:
            return TRUE;
        case WM_ENDSESSION:
            if (wp) SetEvent(g_stop);
            return 0;
        case WM_NCDESTROY:
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
            break;
    }
    return DefWindowProcW(hwnd, message, wp, lp);
}

bool Initialize(State& s) {
    // DPI context is thread-local: do not change Windhawk's process-wide policy.
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    s.instance = GetModuleHandleW(nullptr);
    s.taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    if (!s.taskbarCreated) { LogError(L"RegisterWindowMessage", GetLastError()); return false; }
    s.registryEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!s.registryEvent) { LogError(L"Create registry event", GetLastError()); return false; }
    s.notifyEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!s.notifyEvent) { LogError(L"Create notification event", GetLastError()); return false; }
    s.timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    if (!s.timer) { LogError(L"Create schedule timer", GetLastError()); return false; }
    WNDCLASSW wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = s.instance;
    wc.lpszClassName = kClass;
    if (!RegisterClassW(&wc)) { LogError(L"RegisterClass", GetLastError()); return false; }
    s.classRegistered = true;
    // A hidden TOP-LEVEL window, not HWND_MESSAGE: it must receive broadcasts.
    s.hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kClass, L"",
        WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, s.instance, &s);
    if (!s.hwnd) { LogError(L"CreateWindowEx", GetLastError()); return false; }
    g_ownerWindow.store(s.hwnd);
    if (g_hostElevated) {
        // Installed Windhawk 1.7.3 can launch tools from its elevated daemon.
        // Accept only the shell's two pointer-free tray messages on this window,
        // so the desktop user's Explorer can deliver clicks and shell recovery.
        for (UINT message : {s.taskbarCreated, kTrayMessage}) {
            if (!ChangeWindowMessageFilterEx(s.hwnd, message, MSGFLT_ALLOW, nullptr)) {
                LogError(L"ChangeWindowMessageFilterEx (tray)", GetLastError());
                return false;
            }
        }
    }
    if (!ArmWatch(s)) return false;
    s.notifier = CreateThread(nullptr, 0, Notifier, &s, 0, nullptr);
    if (!s.notifier) { LogError(L"CreateThread notifier", GetLastError()); return false; }
    LoadSettings(s);
    return true; // Shell may be absent: TaskbarCreated + bounded retries recover.
}

void Cleanup(State& s) {
    SetEvent(g_stop);
    // Keep the window alive while joining. The notifier skips our entire process.
    if (s.notifier) { WaitForSingleObject(s.notifier, INFINITE); CloseHandle(s.notifier); }
    if (s.timer) { CancelWaitableTimer(s.timer); CloseHandle(s.timer); }
    if (s.hwnd) KillTimer(s.hwnd, kRetryTimer);
    if (s.iconAdded && !Shell_NotifyIconW(NIM_DELETE, &s.nid)) Wh_Log(L"NIM_DELETE failed (shell may have exited)");
    if (s.icon) DestroyIcon(s.icon);
    if (s.watchKey) RegCloseKey(s.watchKey); // cancel registration BEFORE closing event
    if (s.registryEvent) CloseHandle(s.registryEvent);
    if (s.notifyEvent) CloseHandle(s.notifyEvent);
    g_ownerWindow.store(nullptr);
    if (s.hwnd) DestroyWindow(s.hwnd);
    if (s.classRegistered) UnregisterClassW(kClass, s.instance);
    Wh_Log(L"Tray worker stopped; owned resources released");
}

DWORD WINAPI TrayThread(void*) {
    State s;
    g_initialized = Initialize(s);
    SetEvent(g_ready);
    if (g_initialized) {
        HANDLE handles[]{g_stop, g_settings, s.registryEvent, s.timer};
        bool done = false;
        while (!done) {
            DWORD w = MsgWaitForMultipleObjectsEx(ARRAYSIZE(handles), handles,
                INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            switch (w) {
                case WAIT_OBJECT_0: done = true; break;
                case WAIT_OBJECT_0 + 1: LoadSettings(s); break;
                case WAIT_OBJECT_0 + 2:
                    s.watching = false;
                    Sync(s); // re-arm, then read; no self-generated notification broadcast
                    break;
                case WAIT_OBJECT_0 + 3: Sync(s); ArmSchedule(s, true); break;
                case WAIT_OBJECT_0 + 4: {
                    MSG msg;
                    // Bounded batch avoids starving stop/registry events under a flood.
                    for (int i = 0; i != 64 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE); ++i) {
                        if (msg.message == WM_QUIT) { done = true; break; }
                        TranslateMessage(&msg);
                        DispatchMessageW(&msg);
                    }
                    break;
                }
                default: LogError(L"MsgWaitForMultipleObjectsEx", GetLastError()); done = true;
            }
        }
    }
    Cleanup(s);
    return 0;
}

void CloseLifecycleHandles() {
    for (HANDLE* h : {&g_thread, &g_settings, &g_ready, &g_stop}) {
        if (*h) { CloseHandle(*h); *h = nullptr; }
    }
}

void StopWorker() {
    if (g_stop) SetEvent(g_stop);
    // Wake TrackPopupMenu's nested message loop, which doesn't wait on g_stop.
    if (HWND window = g_ownerWindow.load()) {
        PostMessageW(window, WM_CANCELMODE, 0, 0);
        PostMessageW(window, WM_CLOSE, 0, 0);
    }
    if (g_thread) WaitForSingleObject(g_thread, INFINITE);
}
} // namespace ThemeTray

BOOL WhTool_ModInit() {
    using namespace ThemeTray;
    // Inspect inherited privileges for shell-message compatibility. Never request
    // elevation: installed Windhawk may already run its tool launcher elevated.
    HANDLE token = nullptr;
    TOKEN_ELEVATION elevation{};
    DWORD size = 0;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        LogError(L"OpenProcessToken", GetLastError()); return FALSE;
    }
    BOOL queried = GetTokenInformation(token, TokenElevation, &elevation, sizeof(elevation), &size);
    DWORD error = GetLastError();
    CloseHandle(token);
    if (!queried) { LogError(L"GetTokenInformation", error); return FALSE; }
    AcquireSRWLockExclusive(&g_lifecycle);
    if (g_thread) {
        Wh_Log(L"Tray worker already initialized");
        ReleaseSRWLockExclusive(&g_lifecycle);
        return FALSE;
    }
    g_hostElevated = elevation.TokenIsElevated != 0;
    Wh_Log(L"Tool host elevated=%d (inherited; no elevation requested)", g_hostElevated);
    g_initialized = false;
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_stop) g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_ready) g_settings = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_stop && g_ready && g_settings) g_thread = CreateThread(nullptr, 0, TrayThread, nullptr, 0, nullptr);
    if (!g_thread) {
        LogError(L"Create tray worker", GetLastError());
        CloseLifecycleHandles();
        ReleaseSRWLockExclusive(&g_lifecycle);
        return FALSE;
    }
    HANDLE waits[]{g_ready, g_thread};
    DWORD w = WaitForMultipleObjects(ARRAYSIZE(waits), waits, FALSE, 10000);
    BOOL ok = w == WAIT_OBJECT_0 && g_initialized;
    if (!ok) {
        Wh_Log(L"Initialization failed or timed out: wait=%lu", w);
        StopWorker(); // never unload a running callback
        CloseLifecycleHandles();
    }
    ReleaseSRWLockExclusive(&g_lifecycle);
    return ok;
}

void WhTool_ModSettingsChanged() {
    using namespace ThemeTray;
    AcquireSRWLockShared(&g_lifecycle);
    if (g_settings && !SetEvent(g_settings)) LogError(L"Settings event", GetLastError());
    ReleaseSRWLockShared(&g_lifecycle);
}

void WhTool_ModUninit() {
    using namespace ThemeTray;
    AcquireSRWLockExclusive(&g_lifecycle);
    StopWorker();
    CloseLifecycleHandles();
    ReleaseSRWLockExclusive(&g_lifecycle);
}

#ifndef THEME_TRAY_TEST
// Upstream tool-mod bootstrap, with fail-closed checks added below. See
// docs/INVESTIGATION.md for the CreateProcessInternalW compatibility exception.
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
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &sessionId)) {
        Wh_Log(L"ProcessIdToSessionId failed: %lu", GetLastError());
        return FALSE;
    }
    if (sessionId == 0) {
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

        if (!Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr)) {
            Wh_Log(L"Tool process entry-point hook failed");
            WhTool_ModUninit();
            ExitProcess(1);
        }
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

#endif // THEME_TRAY_TEST
