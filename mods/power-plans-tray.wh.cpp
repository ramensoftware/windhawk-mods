// ==WindhawkMod==
// @id              power-plans-tray
// @name            Power Plans Tray
// @description     Switch Windows power plans from the system tray.
// @version         1.4.4
// @author          Malice
// @github          https://github.com/malicexp
// @include         windhawk.exe
// @compilerOptions -lpowrprof -lshell32 -luser32 -lgdi32 -ladvapi32 -lole32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Power Plans Tray

Left-click the tray icon to cycle through visible power plans. Right-click
to select a plan, show or hide plans, assign icons, or open power settings.
Hover over the icon to see the active plan, power source, and battery level.

This switches classic power plans, not the separate Windows 11 Power mode
setting. Some PCs only have the Balanced plan. The selected plan remains
active after the mod is disabled or removed.

Unlike [Power Options Button](https://windhawk.net/mods/power-options-button),
this mod lists custom and OEM plans, cycles on left-click without a
system-wide mouse hook, and lets you choose which plans and icons to show.

## Start with Windows

For a regular Windhawk install, enable the mod and leave the Windhawk service
set to Automatic. Check the hidden tray icons if you don't see it.

For portable Windhawk, add a shortcut to `windhawk.exe -tray-only` to
`shell:startup`, unless Windhawk already starts at sign-in.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showClassicPlans: true
  $name: Show power plans
  $description: List visible plans in the tray menu and cycle them on left-click.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <objbase.h>
#include <shellapi.h>
#include <powrprof.h>
#include <algorithm>
#include <atomic>
#include <cwchar>
#include <cwctype>
#include <string>
#include <vector>

// Tray UI state belongs to the UI thread.
static constexpr UINT kTrayMessage = WM_APP + 51;
static constexpr UINT kCloseMessage = WM_APP + 52;
static constexpr UINT kSettingsMessage = WM_APP + 53;
static constexpr UINT kManageProfilesMessage = WM_APP + 54;
static constexpr UINT kAssignIconsMessage = WM_APP + 55;
static constexpr UINT kClassicFirst = 1000;
static constexpr UINT kClassicLimit = 4096;
static constexpr UINT kOpenSettings = 9000;
static constexpr UINT kManageProfiles = 9001;
static constexpr UINT kDone = 9002;
static constexpr UINT kAssignIcons = 9003;
static constexpr UINT kDefaultIcon = 9004;
static constexpr UINT kSpeedIconFirst = 100;
static constexpr UINT kIconId = 1;
static constexpr UINT_PTR kRefreshTimer = 1;
static constexpr UINT_PTR kRetryTimer = 2;
static constexpr UINT kRefreshMs = 30000;
static constexpr UINT kFirstRetryMs = 1000;

static const GUID kTrayIconGuid =
    {0xc4a3c8ec, 0x72bf, 0x4ce8, {0x96, 0x0d, 0x8c, 0x4b, 0x29, 0x1a, 0x62, 0xe1}};
static const GUID kPowerSaverPlan =
    {0xa1841308, 0x3541, 0x4fab, {0xbc, 0x81, 0xf7, 0x15, 0x56, 0xf2, 0x0b, 0x4a}};
static const GUID kBalancedPlan =
    {0x381b4222, 0xf694, 0x41f0, {0x96, 0x85, 0xff, 0x5b, 0xb2, 0x60, 0xdf, 0x2e}};
static const GUID kHighPerformancePlan =
    {0x8c5e7fda, 0xe8bf, 0x4a96, {0x9a, 0x85, 0xa6, 0xe2, 0x3a, 0x8c, 0x63, 0x5c}};
static const GUID kUltimatePerformancePlan =
    {0xe9a42b02, 0xd5df, 0x448d, {0xaa, 0x00, 0x03, 0xf1, 0x47, 0x49, 0xeb, 0x61}};
static const GUID kPowerSourceSetting =
    {0x5d3e9a59, 0xe9d5, 0x4b00, {0xa6, 0xbd, 0xff, 0x34, 0xff, 0x51, 0x65, 0x48}};
static const GUID kBatteryChargeSetting =
    {0xa7ad8041, 0xb45a, 0x4cae, {0x87, 0xa3, 0xee, 0xcb, 0xb4, 0x68, 0xa9, 0xe1}};
static const GUID kActiveSchemeSetting = // GUID_ACTIVE_POWERSCHEME (winnt.h)
    {0x31f9f286, 0x5084, 0x42fe, {0xb7, 0x20, 0x2b, 0x02, 0x64, 0x99, 0x37, 0x63}};

struct ClassicPlan {
    GUID guid;
    std::wstring name;
    bool visible;
};
struct PowerState {
    BYTE source = 255;
    BYTE charge = 255;
    bool havePlan = false;
    GUID plan{};
    std::wstring planName;
    int iconIndex = 0;
};
static PowerState g_power;
static HWND g_window = nullptr;
static std::atomic<HWND> g_publishedWindow{nullptr};
static HANDLE g_uiThread = nullptr;
static HANDLE g_uiStop = nullptr;
static std::atomic<bool> g_showClassic{true};
static UINT g_taskbarCreated = 0;
static HWND g_taskbar = nullptr;
static NOTIFYICONDATAW g_notify{};
static HICON g_icons[3]{};
static int g_iconPixels = 0;
static COLORREF g_iconColor = CLR_INVALID;
static bool g_iconAdded = false;
static bool g_useIconGuid = true;
static bool g_guidEstablished = false;
static bool g_visualsDirty = true;
static UINT g_retryMs = kFirstRetryMs;
static bool g_retryPending = false;
static bool g_interacting = false;
static HPOWERNOTIFY g_sourceNotification = nullptr;
static HPOWERNOTIFY g_chargeNotification = nullptr;
static HPOWERNOTIFY g_schemeNotification = nullptr;

static void ReadSettings() {
    g_showClassic.store(Wh_GetIntSetting(L"showClassicPlans") != 0,
                        std::memory_order_relaxed);
}

static bool ShowClassic() {
    return g_showClassic.load(std::memory_order_relaxed);
}

static std::wstring ProfileStorageKey(const wchar_t* prefix, const GUID& guid) {
    wchar_t key[64];
    swprintf_s(key, L"%s%08lX-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X",
               prefix, guid.Data1, static_cast<unsigned>(guid.Data2),
               static_cast<unsigned>(guid.Data3),
               static_cast<unsigned>(guid.Data4[0]), static_cast<unsigned>(guid.Data4[1]),
               static_cast<unsigned>(guid.Data4[2]), static_cast<unsigned>(guid.Data4[3]),
               static_cast<unsigned>(guid.Data4[4]), static_cast<unsigned>(guid.Data4[5]),
               static_cast<unsigned>(guid.Data4[6]), static_cast<unsigned>(guid.Data4[7]));
    return key;
}

static std::wstring ProfileVisibilityKey(const GUID& guid) {
    return ProfileStorageKey(L"hidden-profile-", guid);
}

static bool ProfileVisible(const GUID& guid) {
    return Wh_GetIntValue(ProfileVisibilityKey(guid).c_str(), 0) == 0;
}

static int DefaultProfileIcon(const GUID& guid, const std::wstring& name) {
    if (IsEqualGUID(guid, kPowerSaverPlan)) return 0;
    if (IsEqualGUID(guid, kBalancedPlan)) return 1;
    if (IsEqualGUID(guid, kHighPerformancePlan) ||
        IsEqualGUID(guid, kUltimatePerformancePlan)) return 2;
    if (_wcsicmp(name.c_str(), L"Mode: Normal") == 0 ||
        _wcsicmp(name.c_str(), L"Normal") == 0) return 1;
    if (_wcsicmp(name.c_str(), L"Mode: Turbo") == 0 ||
        _wcsicmp(name.c_str(), L"Turbo") == 0) return 2;
    if (_wcsicmp(name.c_str(), L"Balanced") == 0) return 1;
    DWORD hash = 2166136261u;
    const auto* bytes = reinterpret_cast<const BYTE*>(&guid);
    for (size_t i = 0; i < sizeof(guid); ++i) hash = (hash ^ bytes[i]) * 16777619u;
    return 1 + (hash & 1);
}

static int SavedProfileIcon(const GUID& guid) {
    int value = Wh_GetIntValue(ProfileStorageKey(L"profile-icon-", guid).c_str(), -1);
    return value >= 0 && value <= 2 ? value : -1;
}

static int ProfileIcon(const GUID& guid, const std::wstring& name) {
    int value = SavedProfileIcon(guid);
    return value >= 0 ? value : DefaultProfileIcon(guid, name);
}

static const wchar_t* SpeedIconName(int index) {
    switch (index) {
        case 0: return L"SpeedOff";
        case 2: return L"SpeedHigh";
        default: return L"SpeedMedium";
    }
}

static COLORREF TrayIconColor() {
    // Use the system theme rather than the app theme.
    DWORD lightTheme = 0;
    DWORD bytes = sizeof(lightTheme);
    LSTATUS rc = RegGetValueW(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &lightTheme, &bytes);
    return rc == ERROR_SUCCESS && lightTheme ? RGB(0, 0, 0) : RGB(255, 255, 255);
}

static std::wstring PlanName(const GUID& scheme) {
    wchar_t buffer[256]{};
    std::vector<wchar_t> overflow;
    wchar_t* text = buffer;
    DWORD capacity = sizeof(buffer) - sizeof(wchar_t);
    DWORD rc = ERROR_SUCCESS;
    DWORD bytes = 0;
    for (int attempt = 0; attempt < 3; ++attempt) {
        bytes = capacity;
        rc = PowerReadFriendlyName(nullptr, &scheme, nullptr, nullptr,
                                   reinterpret_cast<PUCHAR>(text), &bytes);
        if (rc == ERROR_SUCCESS && bytes <= capacity && bytes % sizeof(wchar_t) == 0) {
            text[bytes / sizeof(wchar_t)] = L'\0';
            std::wstring name(text);
            if (std::all_of(name.begin(), name.end(),
                            [](wchar_t c) { return iswspace(c) != 0; })) break;
            return name;
        }
        if (rc != ERROR_MORE_DATA || bytes <= capacity || bytes > 65536 ||
            bytes % sizeof(wchar_t) != 0) {
            if (rc == ERROR_SUCCESS) rc = ERROR_INVALID_DATA;
            break;
        }
        capacity = bytes;
        overflow.resize(capacity / sizeof(wchar_t) + 1);
        text = overflow.data();
    }
    // Fall back to the GUID if the name isn't available.
    auto label = ProfileStorageKey(L"", scheme);
    if (rc != ERROR_SUCCESS)
        Wh_Log(L"PowerReadFriendlyName failed for %s: %lu", label.c_str(), rc);
    return label;
}

static std::vector<ClassicPlan> EnumeratePlans() {
    std::vector<ClassicPlan> plans;
    unsigned missing = 0;
    for (DWORD i = 0; i < kClassicLimit; ++i) {
        GUID guid{};
        DWORD bytes = sizeof(guid);
        DWORD rc = PowerEnumerate(nullptr, nullptr, nullptr, ACCESS_SCHEME,
                                  i, reinterpret_cast<PUCHAR>(&guid), &bytes);
        if (rc == ERROR_NO_MORE_ITEMS) return plans;
        // A plan can disappear during enumeration.
        if ((rc == ERROR_FILE_NOT_FOUND || rc == ERROR_NOT_FOUND) && ++missing < 3)
            continue;
        if (rc != ERROR_SUCCESS || bytes != sizeof(guid)) {
            Wh_Log(L"PowerEnumerate(%lu) failed: %lu (size=%lu)", i, rc, bytes);
            return plans;
        }
        missing = 0;
        if (std::any_of(plans.begin(), plans.end(),
                        [&](const ClassicPlan& plan) { return IsEqualGUID(guid, plan.guid); }))
            continue;
        plans.push_back({guid, PlanName(guid), ProfileVisible(guid)});
    }
    Wh_Log(L"Classic plan enumeration reached the %u-entry limit", kClassicLimit);
    return plans;
}

static std::vector<ClassicPlan> VisiblePlans() {
    if (!ShowClassic()) return {};
    auto plans = EnumeratePlans();
    plans.erase(std::remove_if(plans.begin(), plans.end(),
                               [](const ClassicPlan& plan) { return !plan.visible; }),
                plans.end());
    return plans;
}

static void ReadBatteryStatus() {
    SYSTEM_POWER_STATUS power{};
    g_power.source = 255;
    g_power.charge = 255;
    if (GetSystemPowerStatus(&power)) {
        g_power.source = power.ACLineStatus;
        if (power.BatteryFlag != 255 && !(power.BatteryFlag & 128))
            g_power.charge = power.BatteryLifePercent;
    }
}

static void ReadActivePlan() {
    static DWORD lastError = ERROR_SUCCESS;
    GUID* active = nullptr;
    DWORD rc = PowerGetActiveScheme(nullptr, &active);
    if (rc == ERROR_SUCCESS && !active) rc = ERROR_INVALID_DATA;
    if (rc == ERROR_SUCCESS) {
        std::wstring name = PlanName(*active);
        if (!g_power.havePlan || !IsEqualGUID(g_power.plan, *active) ||
            g_power.planName != name) {
            g_power.havePlan = true;
            g_power.plan = *active;
            g_power.planName = std::move(name);
            g_power.iconIndex = ProfileIcon(g_power.plan, g_power.planName);
        }
    } else {
        if (rc != lastError) Wh_Log(L"PowerGetActiveScheme failed: %lu", rc);
        g_power.havePlan = false;
        g_power.planName.clear();
        g_power.iconIndex = 0;
    }
    lastError = rc;
    if (active) LocalFree(active);
}

static const wchar_t* SourceName(const PowerState& state) {
    if (state.source == 0) return L"on battery";
    if (state.source == 1) return L"plugged in";
    return L"power source unknown";
}

static std::wstring ShortLabel(const std::wstring& text, size_t limit) {
    if (text.size() <= limit) return text;
    size_t count = limit - 1;
    if (count && text[count - 1] >= 0xD800 && text[count - 1] <= 0xDBFF) --count;
    return text.substr(0, count) + L"\u2026";
}

static std::wstring MenuLabel(const std::wstring& text) {
    std::wstring result;
    for (wchar_t c : text) {
        if (c == L'&') result += L'&'; // Escape menu accelerators.
        result += (c == L'\t' || c == L'\r' || c == L'\n') ? L' ' : c;
    }
    return result;
}

static std::wstring Tooltip(const PowerState& state) {
    std::wstring tip = state.planName.empty() ? L"Power profile unavailable" :
                                               ShortLabel(state.planName, 70);
    tip += L" (";
    tip += SourceName(state);
    tip += L")";
    if (state.charge <= 100) tip += L" - " + std::to_wstring(state.charge) + L"%";
    return ShortLabel(tip, ARRAYSIZE(g_notify.szTip) - 1);
}

static int TrayIconPixels(HWND taskbar) {
    // Use the taskbar's DPI.
    UINT dpi = GetDpiForWindow(taskbar);
    if (!dpi) dpi = GetDpiForSystem();
    int pixels = GetSystemMetricsForDpi(SM_CXSMICON, dpi);
    if (pixels <= 0) pixels = MulDiv(16, dpi, 96);
    return (std::clamp)(pixels, 16, 128);
}

static HICON CreateSpeedIcon(int pixels, int index, COLORREF color) {
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = pixels;
    info.bmiHeader.biHeight = -pixels; // Top-down bitmap.
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap) return nullptr;
    auto* data = static_cast<DWORD*>(bits);
    // Align the needle for even and odd icon sizes.
    const int stroke = (std::max)(2, (pixels + 4) / 8);
    const double center = pixels / 2 + (stroke % 2 ? 0.5 : 0.0);
    const double halfStroke = stroke / 2.0;
    const double outer = (std::min)(center, pixels - center) - 0.5;
    const double radius = outer - halfStroke;
    const double inner = radius - halfStroke;
    const double outerSquared = outer * outer;
    const double innerSquared = inner * inner;
    const double capSquared = halfStroke * halfStroke;
    constexpr double diagonal = 0.7071067811865475;
    const double cap = radius * diagonal;
    const double gap = (std::max)(1.5, pixels / 16.0);
    const double length = (std::max)(1.0, inner - halfStroke - gap);
    double tipX = 0.0, tipY = -length;
    if (index == 0) { tipX = -length * diagonal; tipY = length * diagonal; }
    else if (index == 2) { tipX = length * diagonal; tipY = -length * diagonal; }
    const double needleSquared = tipX * tipX + tipY * tipY;
    const double hubRadius = halfStroke + 0.25;
    const double hubSquared = hubRadius * hubRadius;

    // Smooth the edges with 4x4 samples.
    constexpr int samples = 4;
    for (int y = 0; y < pixels; ++y) {
        for (int x = 0; x < pixels; ++x) {
            unsigned covered = 0;
            for (int sy = 0; sy < samples; ++sy) {
                for (int sx = 0; sx < samples; ++sx) {
                    const double dx = x + (sx + 0.5) / samples - center;
                    const double dy = y + (sy + 0.5) / samples - center;
                    const double rSquared = dx * dx + dy * dy;
                    // Leave an opening at the bottom of the dial.
                    const bool arc = rSquared >= innerSquared && rSquared <= outerSquared &&
                                     (dy <= dx || dy <= -dx);
                    const double leftX = dx + cap, rightX = dx - cap, capY = dy - cap;
                    const bool roundCaps = leftX * leftX + capY * capY <= capSquared ||
                                           rightX * rightX + capY * capY <= capSquared;
                    if (arc || roundCaps || rSquared <= hubSquared) {
                        ++covered;
                    } else {
                        const double t = (std::clamp)(
                            (dx * tipX + dy * tipY) / needleSquared, 0.0, 1.0);
                        const double nx = dx - t * tipX, ny = dy - t * tipY;
                        if (nx * nx + ny * ny <= capSquared) ++covered;
                    }
                }
            }
            const DWORD alpha = (covered * 255 + samples * samples / 2) / (samples * samples);
            data[y * pixels + x] = (alpha << 24) |
                                  (GetRValue(color) << 16) |
                                  (GetGValue(color) << 8) |
                                  GetBValue(color);
        }
    }

    const int stride = ((pixels + 15) / 16) * 2;
    std::vector<BYTE> maskBits(stride * pixels, 0);
    for (int y = 0; y < pixels; ++y)
        for (int x = 0; x < pixels; ++x)
            if (!(data[y * pixels + x] >> 24))
                maskBits[y * stride + x / 8] |= 0x80 >> (x % 8);
    HBITMAP mask = CreateBitmap(pixels, pixels, 1, 1, maskBits.data());
    HICON icon = nullptr;
    if (mask) {
        ICONINFO iconInfo{};
        iconInfo.fIcon = TRUE;
        iconInfo.hbmColor = bitmap;
        iconInfo.hbmMask = mask;
        icon = CreateIconIndirect(&iconInfo);
        DeleteObject(mask);
    }
    DeleteObject(bitmap);
    return icon;
}

static void ShowWin32Error(const wchar_t* action, DWORD error) {
    Wh_Log(L"%s failed: %lu", action, error);
    if (!g_window || WaitForSingleObject(g_uiStop, 0) == WAIT_OBJECT_0) return;
    wchar_t text[320];
    swprintf_s(text, L"%s failed (Windows error %lu).", action, error);
    MessageBoxW(g_window, text, L"Power Plans Tray", MB_OK | MB_ICONERROR);
}

static void ClearRenderedIcons() {
    for (auto& icon : g_icons) {
        if (icon) DestroyIcon(icon);
        icon = nullptr;
    }
    g_notify.hIcon = nullptr;
}

static bool PublishTray() {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (taskbar != g_taskbar) {
        g_taskbar = taskbar;
        g_iconAdded = false;
        g_visualsDirty = true;
    }
    if (!taskbar) return false;

    if (g_visualsDirty) {
        int pixels = TrayIconPixels(taskbar);
        COLORREF color = TrayIconColor();
        if (pixels != g_iconPixels || color != g_iconColor) {
            ClearRenderedIcons();
            g_iconPixels = pixels;
            g_iconColor = color;
        }
        g_visualsDirty = false;
    }

    HICON& icon = g_icons[g_power.iconIndex];
    if (!icon) icon = CreateSpeedIcon(g_iconPixels, g_power.iconIndex, g_iconColor);
    if (!icon) {
        Wh_Log(L"Cannot render speedometer tray icon");
        return false;
    }

    std::wstring tip = Tooltip(g_power);
    if (g_iconAdded && g_notify.hIcon == icon && tip == g_notify.szTip) return true;

    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = g_window;
    data.uID = kIconId;
    if (g_useIconGuid) data.guidItem = kTrayIconGuid;
    data.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
    if (g_useIconGuid) data.uFlags |= NIF_GUID;
    data.uCallbackMessage = kTrayMessage;
    data.hIcon = icon;
    wcscpy_s(data.szTip, tip.c_str());

    if (g_iconAdded && !Shell_NotifyIconW(NIM_MODIFY, &data)) g_iconAdded = false;
    if (!g_iconAdded) {
        // A DPI change can broadcast TaskbarCreated without removing the icon.
        bool registered = Shell_NotifyIconW(NIM_ADD, &data) ||
                          Shell_NotifyIconW(NIM_MODIFY, &data);
        // A GUID can be tied to a different windhawk.exe path.
        if (!registered && g_useIconGuid && !g_guidEstablished) {
            data.uFlags &= ~NIF_GUID;
            data.guidItem = {};
            registered = Shell_NotifyIconW(NIM_ADD, &data) ||
                         Shell_NotifyIconW(NIM_MODIFY, &data);
            if (registered) {
                g_useIconGuid = false;
                Wh_Log(L"Tray icon registered without a GUID");
            }
        }
        if (!registered)
            return false;
        if (g_useIconGuid) g_guidEstablished = true;
        g_iconAdded = true;
        data.uVersion = NOTIFYICON_VERSION_4;
        if (!Shell_NotifyIconW(NIM_SETVERSION, &data))
            Wh_Log(L"Tray icon version 4 unavailable; accepting legacy notifications");
    }
    g_notify = data;
    return true;
}

static void RefreshTray() {
    if (!g_window) return;
    if (PublishTray()) {
        if (g_retryPending) KillTimer(g_window, kRetryTimer);
        if (g_retryMs != kFirstRetryMs) Wh_Log(L"Tray icon available");
        g_retryPending = false;
        g_retryMs = kFirstRetryMs;
    } else if (!g_retryPending) {
        if (g_retryMs == kFirstRetryMs)
            Wh_Log(L"Tray icon not available yet; will retry");
        if (SetTimer(g_window, kRetryTimer, g_retryMs, nullptr)) {
            g_retryPending = true;
            g_retryMs = (std::min)(g_retryMs * 2, kRefreshMs);
        } else {
            Wh_Log(L"SetTimer for tray retry failed: %lu", GetLastError());
        }
    }
}

static size_t NextProfile(const PowerState& state,
                          const std::vector<ClassicPlan>& plans) {
    for (size_t i = 0; state.havePlan && i < plans.size(); ++i)
        if (IsEqualGUID(plans[i].guid, state.plan)) return (i + 1) % plans.size();
    return 0;
}

static void ApplyProfile(const GUID& guid) {
    if (!ShowClassic() || !ProfileVisible(guid)) return;
    if (!g_power.havePlan || !IsEqualGUID(g_power.plan, guid)) {
        DWORD rc = PowerSetActiveScheme(nullptr, &guid);
        if (rc != ERROR_SUCCESS) ShowWin32Error(L"Set power profile", rc);
        ReadActivePlan();
    }
    RefreshTray();
}

static void CyclePowerOption() {
    if (g_interacting || !g_window || !ShowClassic()) return;
    g_interacting = true;
    ReadActivePlan();
    RefreshTray();
    const auto plans = VisiblePlans();
    if (!plans.empty()) ApplyProfile(plans[NextProfile(g_power, plans)].guid);
    g_interacting = false;
}

// Takes ownership of the menu.
static UINT TrackTrayMenu(HMENU menu) {
    POINT point{};
    GetCursorPos(&point);
    // Anchor the menu to the tray icon.
    NOTIFYICONIDENTIFIER identifier{};
    identifier.cbSize = sizeof(identifier);
    identifier.hWnd = g_window;
    identifier.uID = kIconId;
    if (g_useIconGuid) identifier.guidItem = kTrayIconGuid;
    RECT iconRect{};
    if (SUCCEEDED(Shell_NotifyIconGetRect(&identifier, &iconRect))) {
        point.x = (iconRect.left + iconRect.right) / 2;
        point.y = iconRect.top;
    }
    SetForegroundWindow(g_window);
    UINT selection = TrackPopupMenu(menu,
        TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON | TPM_LEFTALIGN,
        point.x, point.y, 0, g_window, nullptr);
    DestroyMenu(menu);
    // The window can close while the menu is open.
    if (g_window) {
        PostMessageW(g_window, WM_NULL, 0, 0);
        if (g_iconAdded) Shell_NotifyIconW(NIM_SETFOCUS, &g_notify);
    }
    return g_window ? selection : 0;
}

static void ShowProfileChecklist() {
    if (g_interacting || !g_window) return;
    g_interacting = true;
    auto plans = EnumeratePlans();
    while (g_window) {
        HMENU menu = CreatePopupMenu();
        if (!menu) break;
        AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, L"Checked profiles are shown");
        if (!ShowClassic())
            AppendMenuW(menu, MF_STRING | MF_GRAYED, 0,
                        L"Profile list disabled in mod settings");
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        for (size_t i = 0; i < plans.size(); ++i) {
            std::wstring label = MenuLabel(plans[i].name);
            AppendMenuW(menu, MF_STRING | (plans[i].visible ? MF_CHECKED : 0),
                        kClassicFirst + i, label.c_str());
        }
        if (plans.empty())
            AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, L"No power profiles found");
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(menu, MF_STRING, kDone, L"Done");
        UINT selection = TrackTrayMenu(menu);
        if (!g_window || selection < kClassicFirst ||
            selection >= kClassicFirst + plans.size()) break;
        auto& plan = plans[selection - kClassicFirst];
        if (!Wh_SetIntValue(ProfileVisibilityKey(plan.guid).c_str(), plan.visible ? 1 : 0)) {
            ShowWin32Error(L"Save profile visibility", ERROR_WRITE_FAULT);
            break;
        }
        plan.visible = !plan.visible;
    }
    g_interacting = false;
}

static void ShowProfileIcons() {
    if (g_interacting || !g_window) return;
    g_interacting = true;
    const auto plans = EnumeratePlans();
    while (g_window) {
        HMENU menu = CreatePopupMenu();
        if (!menu) break;
        AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, L"Choose a profile to assign its icon");
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        for (size_t i = 0; i < plans.size(); ++i) {
            std::wstring label = MenuLabel(plans[i].name) + L"\t" +
                                 SpeedIconName(ProfileIcon(plans[i].guid, plans[i].name));
            AppendMenuW(menu, MF_STRING, kClassicFirst + i, label.c_str());
        }
        if (plans.empty())
            AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, L"No power profiles found");
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(menu, MF_STRING, kDone, L"Done");
        UINT selection = TrackTrayMenu(menu);
        if (!g_window || selection < kClassicFirst ||
            selection >= kClassicFirst + plans.size()) break;

        const auto& plan = plans[selection - kClassicFirst];
        int savedIcon = SavedProfileIcon(plan.guid);
        menu = CreatePopupMenu();
        if (!menu) break;
        std::wstring label = MenuLabel(plan.name);
        AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, label.c_str());
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        for (int i = 0; i < 3; ++i)
            AppendMenuW(menu, MF_STRING | (savedIcon == i ? MF_CHECKED : 0),
                        kSpeedIconFirst + i, SpeedIconName(i));
        AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        label = std::wstring(L"Use default (") +
                SpeedIconName(DefaultProfileIcon(plan.guid, plan.name)) + L")";
        AppendMenuW(menu, MF_STRING | (savedIcon < 0 ? MF_CHECKED : 0),
                    kDefaultIcon, label.c_str());
        AppendMenuW(menu, MF_STRING, kDone, L"Back");
        selection = TrackTrayMenu(menu);
        if (!g_window || !selection) break;
        if (selection == kDone) continue;
        int value;
        if (selection == kDefaultIcon) value = -1;
        else if (selection >= kSpeedIconFirst && selection < kSpeedIconFirst + 3)
            value = selection - kSpeedIconFirst;
        else break;
        if (!Wh_SetIntValue(ProfileStorageKey(L"profile-icon-", plan.guid).c_str(), value)) {
            ShowWin32Error(L"Save profile icon", ERROR_WRITE_FAULT);
            break;
        }
        if (g_power.havePlan && IsEqualGUID(g_power.plan, plan.guid)) {
            g_power.iconIndex = value >= 0 ? value : DefaultProfileIcon(plan.guid, g_power.planName);
            RefreshTray();
        }
    }
    g_interacting = false;
}

static void ShowTrayMenu() {
    if (g_interacting || !g_window) return;
    g_interacting = true;
    ReadActivePlan();
    RefreshTray();
    const auto plans = VisiblePlans();
    HMENU menu = CreatePopupMenu();
    if (!menu) {
        g_interacting = false;
        return;
    }
    for (size_t i = 0; i < plans.size(); ++i) {
        UINT flags = MF_STRING;
        if (g_power.havePlan && IsEqualGUID(g_power.plan, plans[i].guid)) flags |= MF_CHECKED;
        std::wstring label = MenuLabel(plans[i].name);
        AppendMenuW(menu, flags, kClassicFirst + i, label.c_str());
    }
    if (plans.empty())
        AppendMenuW(menu, MF_STRING | MF_GRAYED, 0,
                    ShowClassic() ? L"No profiles shown" : L"Profile list disabled in mod settings");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    if (ShowClassic())
        AppendMenuW(menu, MF_STRING, kManageProfiles, L"Show/hide profiles...");
    AppendMenuW(menu, MF_STRING, kAssignIcons, L"Assign profile icons...");
    AppendMenuW(menu, MF_STRING, kOpenSettings, L"Open Windows power settings...");
    UINT selection = TrackTrayMenu(menu);
    if (g_window) {
        if (selection >= kClassicFirst && selection < kClassicFirst + plans.size()) {
            ReadActivePlan();
            ApplyProfile(plans[selection - kClassicFirst].guid);
        } else if (selection == kManageProfiles) {
            PostMessageW(g_window, kManageProfilesMessage, 0, 0);
        } else if (selection == kAssignIcons) {
            PostMessageW(g_window, kAssignIconsMessage, 0, 0);
        } else if (selection == kOpenSettings) {
            HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
            SHELLEXECUTEINFOW settings{};
            settings.cbSize = sizeof(settings);
            settings.fMask = SEE_MASK_FLAG_NO_UI;
            settings.hwnd = g_window;
            settings.lpVerb = L"open";
            settings.lpFile = L"ms-settings:powersleep";
            settings.nShow = SW_SHOWNORMAL;
            BOOL opened = ShellExecuteExW(&settings);
            DWORD error = opened ? ERROR_SUCCESS : GetLastError();
            if (SUCCEEDED(com)) CoUninitialize();
            else Wh_Log(L"COM initialization for Windows power settings failed: 0x%08lX",
                        static_cast<unsigned long>(com));
            if (!opened) ShowWin32Error(L"Open Windows power settings", error);
        }
    }
    g_interacting = false;
}

static LRESULT CALLBACK TrayWindowProc(HWND hwnd, UINT message,
                                       WPARAM wParam, LPARAM lParam) {
    if (g_taskbarCreated && message == g_taskbarCreated) {
        g_iconAdded = false;
        g_visualsDirty = true;
        RefreshTray();
        return 0;
    }
    switch (message) {
        case kTrayMessage: {
            if (!g_iconAdded) return 0;
            bool version4 = HIWORD(lParam) == kIconId;
            if (version4) {
                // Ignore raw mouse events to avoid duplicate actions.
                UINT event = LOWORD(lParam);
                if (event == WM_CONTEXTMENU || event == NIN_KEYSELECT) ShowTrayMenu();
                else if (event == NIN_SELECT) CyclePowerOption();
            } else if (wParam == kIconId) {
                UINT event = static_cast<UINT>(lParam);
                if (event == WM_RBUTTONUP || event == NIN_KEYSELECT) ShowTrayMenu();
                else if (event == WM_LBUTTONUP) CyclePowerOption();
            }
            return 0;
        }
        case kSettingsMessage:
            EndMenu();
            return 0;
        case kManageProfilesMessage:
            ShowProfileChecklist();
            return 0;
        case kAssignIconsMessage:
            ShowProfileIcons();
            return 0;
        case WM_TIMER:
            if (wParam == kRefreshTimer) {
                // Catch missed notifications and external plan edits.
                ReadActivePlan();
                ReadBatteryStatus();
                g_visualsDirty = true;
                RefreshTray();
            } else if (wParam == kRetryTimer && g_retryPending) {
                KillTimer(hwnd, kRetryTimer);
                g_retryPending = false;
                RefreshTray();
            }
            return 0;
        case WM_POWERBROADCAST:
            if (wParam == PBT_POWERSETTINGCHANGE && lParam) {
                const auto* change = reinterpret_cast<const POWERBROADCAST_SETTING*>(lParam);
                if (IsEqualGUID(change->PowerSetting, kActiveSchemeSetting)) ReadActivePlan();
                else if (IsEqualGUID(change->PowerSetting, kPowerSourceSetting) ||
                         IsEqualGUID(change->PowerSetting, kBatteryChargeSetting))
                    ReadBatteryStatus();
                else
                    return TRUE;
                RefreshTray();
            } else if (wParam == PBT_APMPOWERSTATUSCHANGE ||
                       wParam == PBT_APMRESUMEAUTOMATIC || wParam == PBT_APMRESUMESUSPEND) {
                ReadBatteryStatus();
                if (wParam != PBT_APMPOWERSTATUSCHANGE) ReadActivePlan();
                RefreshTray();
            }
            return TRUE;
        case WM_DPICHANGED:
        case WM_DISPLAYCHANGE:
        case WM_SETTINGCHANGE:
        case WM_THEMECHANGED:
            g_visualsDirty = true;
            RefreshTray();
            return 0;
        case WM_CLOSE:
        case kCloseMessage:
            EndMenu();
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            g_publishedWindow.store(nullptr);
            KillTimer(hwnd, kRefreshTimer);
            KillTimer(hwnd, kRetryTimer);
            g_retryPending = false;
            if (g_sourceNotification) UnregisterPowerSettingNotification(g_sourceNotification);
            if (g_chargeNotification) UnregisterPowerSettingNotification(g_chargeNotification);
            if (g_schemeNotification) UnregisterPowerSettingNotification(g_schemeNotification);
            g_sourceNotification = g_chargeNotification = g_schemeNotification = nullptr;
            if (g_iconAdded) Shell_NotifyIconW(NIM_DELETE, &g_notify);
            g_iconAdded = false;
            ClearRenderedIcons();
            g_window = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

static HPOWERNOTIFY RegisterTrayPowerSetting(const GUID& guid) {
    HPOWERNOTIFY notification = RegisterPowerSettingNotification(
        g_window, &guid, DEVICE_NOTIFY_WINDOW_HANDLE);
    if (!notification) {
        DWORD error = GetLastError();
        Wh_Log(L"Cannot register power setting %s: %lu",
               ProfileStorageKey(L"", guid).c_str(), error);
    }
    return notification;
}

static bool RunTrayMessageLoop() {
    for (;;) {
        DWORD wait = MsgWaitForMultipleObjectsEx(
            1, &g_uiStop, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (wait == WAIT_OBJECT_0) return true;
        if (wait != WAIT_OBJECT_0 + 1) {
            Wh_Log(L"Tray message wait failed (%lu): %lu", wait, GetLastError());
            return false;
        }
        MSG message{};
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == WM_QUIT) return true;
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
}

static DWORD WINAPI TrayThreadProc(void*) {
    if (WaitForSingleObject(g_uiStop, 0) == WAIT_OBJECT_0) return 0;

    if (!SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2))
        Wh_Log(L"SetThreadDpiAwarenessContext failed: %lu", GetLastError());
    g_taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    if (!g_taskbarCreated) Wh_Log(L"Cannot register TaskbarCreated: %lu", GetLastError());
    const wchar_t* className = L"WindhawkPowerPlansTray";
    HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = TrayWindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = className;
    if (!RegisterClassW(&wc)) {
        Wh_Log(L"Cannot register tray window class: %lu", GetLastError());
        ExitProcess(1); // Dedicated tool process only.
    }
    // TaskbarCreated is broadcast to top-level windows.
    g_window = CreateWindowExW(0, className, L"Windhawk Power Plans Tray",
                               WS_OVERLAPPED, 0, 0, 0, 0,
                               nullptr, nullptr, instance, nullptr);
    if (!g_window) {
        Wh_Log(L"Cannot create tray window: %lu", GetLastError());
        UnregisterClassW(className, instance);
        ExitProcess(1);
    }
    g_publishedWindow.store(g_window);
    bool ok = true;
    if (WaitForSingleObject(g_uiStop, 0) != WAIT_OBJECT_0) {
        g_sourceNotification = RegisterTrayPowerSetting(kPowerSourceSetting);
        g_chargeNotification = RegisterTrayPowerSetting(kBatteryChargeSetting);
        g_schemeNotification = RegisterTrayPowerSetting(kActiveSchemeSetting);
        if (!SetCoalescableTimer(g_window, kRefreshTimer, kRefreshMs, nullptr, 2000)) {
            Wh_Log(L"SetCoalescableTimer failed: %lu; trying SetTimer", GetLastError());
            if (!SetTimer(g_window, kRefreshTimer, kRefreshMs, nullptr))
                Wh_Log(L"SetTimer for tray refresh failed: %lu", GetLastError());
        }
        ReadActivePlan();
        ReadBatteryStatus();
        RefreshTray(); // Retry if Explorer isn't ready yet.
        ok = RunTrayMessageLoop();
    }
    if (g_window) DestroyWindow(g_window);
    UnregisterClassW(className, instance);
    if (!ok) ExitProcess(1);
    return 0;
}

BOOL WhTool_ModInit() {
    Wh_Log(L"Starting isolated power plans tray helper (pid=%lu)", GetCurrentProcessId());
    ReadSettings();
    g_uiStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_uiStop) {
        Wh_Log(L"Cannot create tray shutdown event: %lu", GetLastError());
        return FALSE;
    }
    g_uiThread = CreateThread(nullptr, 0, TrayThreadProc, nullptr, 0, nullptr);
    if (!g_uiThread) {
        Wh_Log(L"Cannot start tray thread: %lu", GetLastError());
        CloseHandle(g_uiStop);
        g_uiStop = nullptr;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    ReadSettings();
    if (HWND window = g_publishedWindow.load())
        PostMessageW(window, kSettingsMessage, 0, 0);
}

void WhTool_ModUninit() {
    if (!g_uiThread) return;
    SetEvent(g_uiStop);
    // Unblock an open menu's nested message loop.
    if (HWND window = g_publishedWindow.load())
        PostMessageW(window, kCloseMessage, 0, 0);
    WaitForSingleObject(g_uiThread, INFINITE);
    CloseHandle(g_uiThread);
    CloseHandle(g_uiStop);
    g_uiThread = nullptr;
    g_uiStop = nullptr;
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
