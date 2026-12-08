// ==WindhawkMod==
// @id monochrome-tray-icons
// @name Monochrome Tray Icons
// @description Converts app icons in the Windows notification area to grayscale.
// @author DoubleCrunch
// @github https://github.com/Double-Crunch
// @version 1.0
// @include explorer.exe
// @compilerOptions -lcomctl32 -lgdi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Monochrome Tray Icons

Converts app icons in the Windows notification area and its hidden-icons
flyout to grayscale.

In Settings, adjust the red, green, and blue contributions from 0% to 100%.
Set a channel to 0% to remove it from the grayscale mix. Turn Grayscale off
to use the apps' original icon colors.

Settings apply when apps next update their tray icons. Restart Windows
Explorer from Task Manager to refresh all tray icons at once.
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
#include <cstring>

namespace {

std::atomic<HWND> g_trayWindow{nullptr};
std::atomic<bool> g_stopping{false};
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
static_assert(sizeof(TrayMessage) == 32);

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
        g_trayWindow.compare_exchange_strong(expected, nullptr);
    }

    if (message == WM_COPYDATA && lParam && !g_stopping.load()) {
        const auto settings = g_settings.load();
        if (!settings.enabled) return DefSubclassProc(window, message, wParam, lParam);

        const auto& data = *reinterpret_cast<const COPYDATASTRUCT*>(lParam);
        std::array<BYTE, 4096> buffer;
        if (data.dwData == 1 && data.lpData &&
            data.cbData >= sizeof(TrayMessage) && data.cbData <= buffer.size()) {
            TrayMessage header;
            std::memcpy(&header, data.lpData, sizeof(header));

            if (header.signature == 0x34753423 &&
                (header.operation == NIM_ADD || header.operation == NIM_MODIFY) &&
                (header.flags & NIF_ICON) && header.icon) {
                const auto icon = reinterpret_cast<HICON>(
                    static_cast<ULONG_PTR>(header.icon));

                if (HICON gray = MakeGrayscale(icon, settings)) {
                    std::memcpy(buffer.data(), data.lpData, data.cbData);
                    header.icon = static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(gray));
                    std::memcpy(buffer.data(), &header, sizeof(header));

                    COPYDATASTRUCT replacement = data;
                    replacement.lpData = buffer.data();
                    const LRESULT result = DefSubclassProc(
                        window, message, wParam, reinterpret_cast<LPARAM>(&replacement));
                    DestroyIcon(gray);
                    return result;
                }
            }
        }
    }

    return DefSubclassProc(window, message, wParam, lParam);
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
    return WindhawkUtils::SetFunctionHook(
        CreateWindowExW, CreateWindowHook, &g_createWindowOriginal);
}

void Wh_ModAfterInit() {
    Attach(FindWindowW(L"Shell_TrayWnd", nullptr));
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModBeforeUninit() {
    g_stopping.store(true);
    if (HWND window = g_trayWindow.exchange(nullptr)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, TraySubclass);
    }
}
