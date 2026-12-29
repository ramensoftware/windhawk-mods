// ==WindhawkMod==
// @id monochrome-tray-icons
// @name Monochrome Tray Icons
// @description Converts app icons in the Windows notification area to grayscale.
// @author DoubleCrunch
// @github https://github.com/Double-Crunch
// @version 1.0
// @include explorer.exe
// @compilerOptions -lcomctl32 -lgdi32 -lshell32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Monochrome Tray Icons

Converts app icons in the Windows notification area and its hidden-icons
flyout to grayscale.

![Notification area with grayscale app icons](https://i.imgur.com/bUkSRHe.png)

After enabling the mod, restart Windows Explorer from Task Manager to refresh
icons that were already in the tray. An app can also refresh its own icon.

In Settings, adjust the red, green, and blue contributions from 0% to 100%.
Set a channel to 0% to remove it from the grayscale mix. The weights add
together. A total of 100% keeps neutral shades at their original brightness.
Lower totals darken them, higher totals can clip bright areas to white, and
three zeros make the icon artwork black.

Settings changes refresh the icons the mod has seen. Turning Grayscale off
or disabling the mod restores their original colors.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enabled: true
  $name: Grayscale
  $description: Turn off to use the apps' original tray icon colors.
- red: 21
  $name: Red contribution (0–100%)
  $description: Set to 0 to ignore red when calculating gray.
- green: 72
  $name: Green contribution (0–100%)
  $description: Set to 0 to ignore green when calculating gray.
- blue: 7
  $name: Blue contribution (0–100%)
  $description: Set to 0 to ignore blue when calculating gray.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cstddef>
#include <cstring>
#include <memory>
#include <mutex>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

std::atomic<HWND> g_trayWindow{nullptr};
std::atomic<bool> g_stopping{false};
UINT g_refreshMessage;
decltype(&CreateWindowExW) g_createWindowOriginal;

struct GrayscaleSettings {
    bool enabled;
    BYTE red;
    BYTE green;
    BYTE blue;
};

std::atomic<GrayscaleSettings> g_settings{GrayscaleSettings{true, 21, 72, 7}};

void LoadSettings() {
    g_settings.store({
        Wh_GetIntSetting(L"enabled") != 0,
        static_cast<BYTE>(std::clamp(Wh_GetIntSetting(L"red"), 0, 100)),
        static_cast<BYTE>(std::clamp(Wh_GetIntSetting(L"green"), 0, 100)),
        static_cast<BYTE>(std::clamp(Wh_GetIntSetting(L"blue"), 0, 100)),
    });
}

constexpr BYTE GrayLevel(BYTE red, BYTE green, BYTE blue,
                         const GrayscaleSettings& settings) {
    const int mix = red * settings.red + green * settings.green + blue * settings.blue;
    return static_cast<BYTE>(std::min(255, (mix + 50) / 100));
}

// Shell_NotifyIcon uses a 32-bit wire layout even for 64-bit senders.
#pragma pack(push, 1)
struct TrayMessage {
    DWORD signature;
    DWORD operation;
    DWORD size;
    DWORD window;
    DWORD id;
    DWORD flags;
    DWORD callback;
    DWORD icon;
};

struct TrayMessageWithGuid {
    TrayMessage header;
    WCHAR tip[128];
    DWORD state;
    DWORD stateMask;
    WCHAR info[256];
    UINT versionOrTimeout;
    WCHAR infoTitle[64];
    DWORD infoFlags;
    GUID guidItem;
};
#pragma pack(pop)

static_assert(sizeof(TrayMessage) == 32);

constexpr size_t kGuidOffset = offsetof(TrayMessageWithGuid, guidItem);
constexpr size_t kGuidEnd = kGuidOffset + sizeof(GUID);
// cbSize starts at the notification data rather than the signature.
constexpr size_t kGuidDataSize = kGuidEnd - offsetof(TrayMessage, size);

template <typename Handle>
Handle FromHandle32(DWORD handle) {
    return reinterpret_cast<Handle>(static_cast<LONG_PTR>(static_cast<LONG>(handle)));
}

struct TrayIdentity {
    HWND window;
    UINT id;
    bool byGuid;
    GUID guid{};
};

using OriginalIcon = std::shared_ptr<std::remove_pointer_t<HICON>>;

struct TrayIcon {
    TrayIdentity identity;
    OriginalIcon original;
};

std::mutex g_iconsMutex;
std::vector<TrayIcon> g_icons;
thread_local HICON g_refreshIcon = nullptr;

// Callers hold g_iconsMutex. Apps that exit abruptly can skip NIM_DELETE.
void PruneExitedIcons() {
    std::erase_if(g_icons, [](const TrayIcon& icon) {
        return !IsWindow(icon.identity.window);
    });
}

// Callers hold g_iconsMutex.
auto FindTrackedIcon(const TrayIdentity& identity) {
    return std::find_if(g_icons.begin(), g_icons.end(), [&](const TrayIcon& icon) {
        const auto& tracked = icon.identity;
        if (identity.byGuid != tracked.byGuid) return false;
        if (identity.byGuid) return IsEqualGUID(identity.guid, tracked.guid) != FALSE;
        return identity.window == tracked.window && identity.id == tracked.id;
    });
}

void UpdateTrackedIcon(const TrayIdentity& identity, DWORD operation,
                       bool hasImage, OriginalIcon original) {
    std::lock_guard lock(g_iconsMutex);
    if (hasImage) PruneExitedIcons();
    auto tracked = FindTrackedIcon(identity);

    if (operation == NIM_DELETE || (hasImage && (!original || !IsWindow(identity.window)))) {
        if (tracked != g_icons.end()) g_icons.erase(tracked);
    } else if (hasImage) {
        if (tracked == g_icons.end()) {
            g_icons.push_back({identity, std::move(original)});
        } else {
            *tracked = {identity, std::move(original)};
        }
    } else if (tracked != g_icons.end()) {
        // An icon identified by GUID can move to a different owner window.
        tracked->identity = identity;
    }
}

// Run on the tray thread so replays are ordered with app updates and deletes.
void RefreshTrackedIcons() {
    std::vector<TrayIcon> snapshot;
    {
        std::lock_guard lock(g_iconsMutex);
        PruneExitedIcons();
        snapshot = g_icons;
    }

    for (const auto& saved : snapshot) {
        NOTIFYICONDATAW data{};
        {
            std::lock_guard lock(g_iconsMutex);
            auto current = FindTrackedIcon(saved.identity);
            if (current == g_icons.end() || current->original != saved.original) continue;

            const auto& identity = current->identity;
            data.cbSize = sizeof(data);
            data.hWnd = identity.window;
            data.uID = identity.id;
            data.uFlags = NIF_ICON;
            data.hIcon = saved.original.get();
            if (identity.byGuid) {
                data.uFlags |= NIF_GUID;
                data.guidItem = identity.guid;
            }
        }

        if (!IsWindow(data.hWnd)) continue;

        // Shell_NotifyIconW reenters the subclass. The snapshot keeps the
        // original alive, so the call can run without holding g_iconsMutex.
        g_refreshIcon = data.hIcon;
        const BOOL refreshed = Shell_NotifyIconW(NIM_MODIFY, &data);
        g_refreshIcon = nullptr;
        if (!refreshed) Wh_Log(L"Tray icon refresh failed for %p, ID %u", data.hWnd, data.uID);
    }
}

struct IconBitmaps {
    ICONINFO info{};

    ~IconBitmaps() {
        if (info.hbmColor) DeleteObject(info.hbmColor);
        if (info.hbmMask) DeleteObject(info.hbmMask);
    }
};

HICON MakeGrayscale(HICON icon, const GrayscaleSettings& settings) {
    IconBitmaps source;
    if (!GetIconInfo(icon, &source.info) || !source.info.hbmColor) {
        return nullptr;  // A mask-only icon is already monochrome.
    }

    BITMAP dimensions{};
    if (!GetObjectW(source.info.hbmColor, sizeof(dimensions), &dimensions) ||
        dimensions.bmWidth <= 0 || dimensions.bmHeight <= 0 ||
        dimensions.bmWidth > 1024 || dimensions.bmHeight > 1024) {
        return nullptr;
    }

    BITMAPINFO format{};
    format.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    format.bmiHeader.biWidth = dimensions.bmWidth;
    format.bmiHeader.biHeight = -dimensions.bmHeight;
    format.bmiHeader.biPlanes = 1;
    format.bmiHeader.biBitCount = 32;
    format.bmiHeader.biCompression = BI_RGB;

    // An explicit alpha mask preserves the source's antialiased edges.
    BITMAPV5HEADER outputFormat{};
    std::memcpy(&outputFormat, &format.bmiHeader, sizeof(BITMAPINFOHEADER));
    outputFormat.bV5Size = sizeof(outputFormat);
    outputFormat.bV5Compression = BI_BITFIELDS;
    outputFormat.bV5RedMask   = 0x00FF0000;
    outputFormat.bV5GreenMask = 0x0000FF00;
    outputFormat.bV5BlueMask  = 0x000000FF;
    outputFormat.bV5AlphaMask = 0xFF000000;

    HDC dc = GetDC(nullptr);
    if (!dc) return nullptr;

    void* bits = nullptr;
    HBITMAP color = CreateDIBSection(
        dc, reinterpret_cast<const BITMAPINFO*>(&outputFormat),
        DIB_RGB_COLORS, &bits, nullptr, 0);
    const LONG height = dimensions.bmHeight;
    const int rows = (color && bits)
        ? GetDIBits(dc, source.info.hbmColor, 0, height, bits, &format, DIB_RGB_COLORS)
        : 0;
    ReleaseDC(nullptr, dc);

    HICON result = nullptr;
    if (rows == height) {
        auto* pixels = static_cast<BYTE*>(bits);
        const size_t bytes = static_cast<size_t>(dimensions.bmWidth) * height * 4;
        bool changed = false;
        for (size_t i = 0; i < bytes; i += 4) {
            const BYTE blue = pixels[i];
            const BYTE green = pixels[i + 1];
            const BYTE red = pixels[i + 2];
            const BYTE gray = GrayLevel(red, green, blue, settings);
            changed |= blue != gray || green != gray || red != gray;
            pixels[i] = pixels[i + 1] = pixels[i + 2] = gray;
        }

        if (changed) {
            ICONINFO output = source.info;
            output.hbmColor = color;
            result = CreateIconIndirect(&output);
        }
    }

    if (color) DeleteObject(color);
    return result;
}

LRESULT CALLBACK TraySubclass(HWND window, UINT message, WPARAM wParam,
                              LPARAM lParam, DWORD_PTR) {
    if (message == WM_NCDESTROY) {
        HWND expected = window;
        if (g_trayWindow.compare_exchange_strong(expected, nullptr)) {
            std::lock_guard lock(g_iconsMutex);
            g_icons.clear();
        }
    }

    if (message == g_refreshMessage && wParam == reinterpret_cast<WPARAM>(&g_refreshMessage)) {
        if (!g_refreshIcon) RefreshTrackedIcons();
        return 0;
    }

    if (message != WM_COPYDATA || !lParam) {
        return DefSubclassProc(window, message, wParam, lParam);
    }

    const auto& data = *reinterpret_cast<const COPYDATASTRUCT*>(lParam);
    std::array<BYTE, 4096> buffer;
    if (data.dwData != 1 || !data.lpData ||
        data.cbData < sizeof(TrayMessage) || data.cbData > buffer.size()) {
        return DefSubclassProc(window, message, wParam, lParam);
    }

    TrayMessage header;
    std::memcpy(&header, data.lpData, sizeof(header));
    if (header.signature != 0x34753423 ||
        (header.operation != NIM_ADD && header.operation != NIM_MODIFY &&
         header.operation != NIM_DELETE)) {
        return DefSubclassProc(window, message, wParam, lParam);
    }

    TrayIdentity identity{FromHandle32<HWND>(header.window), header.id,
                          (header.flags & NIF_GUID) != 0};
    if (identity.byGuid) {
        if (data.cbData < kGuidEnd || header.size < kGuidDataSize) {
            return DefSubclassProc(window, message, wParam, lParam);
        }
        std::memcpy(&identity.guid, static_cast<const BYTE*>(data.lpData) + kGuidOffset,
                    sizeof(identity.guid));
    }

    const bool hasImage = header.operation != NIM_DELETE && (header.flags & NIF_ICON);
    const HICON icon = hasImage ? FromHandle32<HICON>(header.icon) : nullptr;
    const bool ownRefresh = icon && icon == g_refreshIcon && header.operation == NIM_MODIFY;
    OriginalIcon original;
    if (icon && !ownRefresh) {
        if (HICON copy = CopyIcon(icon)) {
            original = OriginalIcon(copy, DestroyIcon);
        }
    }

    HICON gray = nullptr;
    const auto settings = g_settings.load();
    if (settings.enabled && !g_stopping.load() && (original || ownRefresh)) {
        gray = MakeGrayscale(icon, settings);
    }

    COPYDATASTRUCT replacement = data;
    if (gray) {
        header.icon = static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(gray));
        std::memcpy(buffer.data(), data.lpData, data.cbData);
        std::memcpy(buffer.data(), &header, sizeof(header));
        replacement.lpData = buffer.data();
        lParam = reinterpret_cast<LPARAM>(&replacement);
    }

    const LRESULT result = DefSubclassProc(window, message, wParam, lParam);
    if (gray) DestroyIcon(gray);
    if (result && !ownRefresh) {
        UpdateTrackedIcon(identity, header.operation, hasImage, std::move(original));
    }
    return result;
}

void RefreshTray() {
    if (HWND window = g_trayWindow.load()) {
        SendMessageW(window, g_refreshMessage, reinterpret_cast<WPARAM>(&g_refreshMessage), 0);
    }
}

void Attach(HWND window) {
    if (!window || g_stopping.load() || g_trayWindow.load() == window) return;

    DWORD owner = 0;
    GetWindowThreadProcessId(window, &owner);
    wchar_t className[32];
    if (owner == GetCurrentProcessId() &&
        GetClassNameW(window, className, ARRAYSIZE(className)) &&
        lstrcmpW(className, L"Shell_TrayWnd") == 0 &&
        WindhawkUtils::SetWindowSubclassFromAnyThread(window, TraySubclass, 0)) {
        g_trayWindow.store(window);
    }
}

HWND WINAPI CreateWindowHook(DWORD exStyle, LPCWSTR className, LPCWSTR title,
                             DWORD style, int x, int y, int width, int height,
                             HWND parent, HMENU menu, HINSTANCE instance, LPVOID param) {
    HWND window = g_createWindowOriginal(exStyle, className, title, style,
                                         x, y, width, height, parent, menu, instance, param);
    if (!parent) Attach(window);
    return window;
}

}  // namespace

BOOL Wh_ModInit() {
    LoadSettings();
    g_refreshMessage = RegisterWindowMessageW(L"Windhawk.MonochromeTrayIcons.Refresh");
    if (!g_refreshMessage) return FALSE;

    return WindhawkUtils::SetFunctionHook(
        CreateWindowExW, CreateWindowHook, &g_createWindowOriginal);
}

void Wh_ModAfterInit() {
    Attach(FindWindowW(L"Shell_TrayWnd", nullptr));
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    RefreshTray();
}

void Wh_ModBeforeUninit() {
    g_stopping.store(true);
    RefreshTray();
    if (HWND window = g_trayWindow.exchange(nullptr)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, TraySubclass);
    }
}

void Wh_ModUninit() {
    std::lock_guard lock(g_iconsMutex);
    g_icons.clear();
}
