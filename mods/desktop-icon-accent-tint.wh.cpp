// ==WindhawkMod==
// @id              desktop-icon-accent-tint
// @name            Desktop Icon Accent Tint
// @description     Tints desktop icons with the Windows accent or a custom color
// @version         0.3.1
// @author          emocry
// @github          https://github.com/despoyledporcelain
// @include         explorer.exe
// @compilerOptions -lcomctl32 -lgdi32 -lmsimg32 -ladvapi32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Icon Accent Tint

![Desktop Icon Accent Tint preview](https://i.imgur.com/0CerzkD.png)

Tint your desktop icons with the Windows accent color or a custom shade.
The tint preserves the icons' shading and transparency.

- **Follow Windows accent** updates the tint when the accent changes.
  If Windows is set to pick an accent from your wallpaper, the tint follows it.
- **Fixed color** sets a custom hex color, such as lilac (`#A97FD3`).
- **Tint strength** controls how strongly the tint replaces the original colors (0 = original, 100 = fully tinted).
- **Icon opacity** ranges from invisible (0%) to normal opacity (100%). Invisible icons remain clickable.
- **Hide icon labels** hides the text beneath icons. The names remain available when renaming items.

This mod applies to the icons on the desktop.

[Desktop Icons Transparency](https://windhawk.net/mods/desktop-icons-transparency)
provides opacity control. [Hide Desktop Icon Text and Shortcut Arrows](https://windhawk.net/mods/hide-desktop-icon-text)
provides label and arrow controls. [Flashlight Desktop Icons](https://windhawk.net/mods/flashlight-desktop-icons)
provides a spotlight effect and optional label hiding. This mod focuses on a
consistent accent tint. Its opacity and label options let you adjust the same
desktop appearance without stacking multiple mods that affect icon painting.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- followAccent: true
  $name: Follow Windows accent
- tint: "A97FD3"
  $name: Fixed color (hex RGB)
  $description: Used when automatic accent is off or unavailable.
- strength: 100
  $name: Tint strength (0–100)
- opacity: 100
  $name: Icon opacity (0–100)
- hideLabels: false
  $name: Hide icon labels
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <commoncontrols.h>
#include <shellapi.h>
#include <windhawk_utils.h>
#include <algorithm>
#include <atomic>
#include <cwchar>
#include <utility>

namespace {

using DrawImageList = decltype(&ImageList_DrawIndirect);
DrawImageList originalDraw;
using DrawComImageList = HRESULT (STDMETHODCALLTYPE*)(IImageList*, IMAGELISTDRAWPARAMS*);
DrawComImageList originalComDraw;
decltype(&CreateWindowExW) originalCreateWindowEx;
UINT timerMessage;

thread_local bool renderingTint;
std::atomic<bool> reportedDraw{};
std::atomic<COLORREF> fixedTint{RGB(169, 127, 211)};
std::atomic<bool> followAccent{true};
std::atomic<int> strength{100};
std::atomic<int> opacity{100};
std::atomic<bool> hideLabels{false};

decltype(&DrawShadowText) originalDrawShadowText;
decltype(&DrawTextW) originalDrawText;
decltype(&DrawTextExW) originalDrawTextEx;
std::atomic<HWND> desktopList{};
thread_local bool desktopPaint;
thread_local COLORREF paintTint;

COLORREF CurrentTint() {
    DWORD accent = 0;
    DWORD size = sizeof(accent);
    // Explorer stores its current accent as AABBGGRR.
    if (followAccent && RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
            L"AccentColorMenu", RRF_RT_REG_DWORD, nullptr, &accent, &size
        ) == ERROR_SUCCESS) {
        return accent & 0x00FFFFFF;
    }
    return fixedTint;
}

struct Surface {
    HDC dc{};
    HBITMAP bitmap{};
    HGDIOBJ previous{};
    DWORD* pixels{};

    Surface(HDC reference, int width, int height) {
        dc = CreateCompatibleDC(reference);
        if (!dc) return;
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = width;
        info.bmiHeader.biHeight = -height;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!bitmap) return;
        previous = SelectObject(dc, bitmap);
        if (previous && previous != HGDI_ERROR) {
            pixels = static_cast<DWORD*>(bits);
        }
    }

    ~Surface() {
        if (pixels) SelectObject(dc, previous);
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
    }
};

int Channel(DWORD pixel, unsigned shift) {
    return (pixel >> shift) & 255;
}

int TintChannel(int luminance, int accent) {
    // Map black through the accent midpoint to white.
    if (luminance <= 128) return luminance * accent / 128;
    return accent + (luminance - 128) * (255 - accent) / 127;
}

template <typename Draw>
bool DrawTinted(IMAGELISTDRAWPARAMS* args, const Draw& drawOriginal) {
    const int amount = strength;
    const int visible = opacity;
    if (!desktopPaint || renderingTint || (amount == 0 && visible == 100) || !args ||
        args->cbSize < sizeof(*args) || !args->hdcDst ||
        (args->fStyle & (ILD_MASK | ILD_ROP))) {
        return false;
    }

    if (visible == 0) return true;

    int width = args->cx;
    int height = args->cy;
    if (!width || !height) {
        int nativeWidth = 0;
        int nativeHeight = 0;
        if (!ImageList_GetIconSize(args->himl, &nativeWidth, &nativeHeight)) {
            return false;
        }
        if (!width) width = nativeWidth;
        if (!height) height = nativeHeight;
    }
    if (width <= 0 || height <= 0 || width > 512 || height > 512) {
        return false;
    }

    Surface dark(args->hdcDst, width, height);
    Surface light(args->hdcDst, width, height);
    if (!dark.pixels || !light.pixels) return false;

    const int count = width * height;
    std::fill_n(dark.pixels, count, 0u);
    std::fill_n(light.pixels, count, 0x00FFFFFFu);
    auto draw = *args;
    draw.x = 0;
    draw.y = 0;
    draw.rgbBk = CLR_NONE;
    draw.fStyle |= ILD_TRANSPARENT;
    draw.hdcDst = dark.dc;
    renderingTint = true;
    const bool drewDark = drawOriginal(&draw);
    draw.hdcDst = light.dc;
    const bool drewLight = drewDark && drawOriginal(&draw);
    renderingTint = false;
    if (!drewLight) return false;
    GdiFlush();

    // The difference between white and black backdrops gives coverage,
    // including the edges of icons with older one-bit transparency masks.
    const int red = GetRValue(paintTint);
    const int green = GetGValue(paintTint);
    const int blue = GetBValue(paintTint);
    for (int i = 0; i < count; ++i) {
        const DWORD black = dark.pixels[i];
        const DWORD white = light.pixels[i];
        const int difference = Channel(white, 16) - Channel(black, 16)
                             + Channel(white, 8) - Channel(black, 8)
                             + Channel(white, 0) - Channel(black, 0);
        const int alpha = 255 - std::clamp((difference + 1) / 3, 0, 255);
        if (alpha == 0) {
            dark.pixels[i] = 0;
            continue;
        }
        const int luma = (54 * Channel(black, 16) + 183 * Channel(black, 8) +
                          19 * Channel(black, 0)) * 255 / (256 * alpha);
        const int luminance = std::min(luma, 255);
        const auto mix = [&](int base, int accent) -> DWORD {
            const int adjusted = TintChannel(luminance, accent) * alpha / 255;
            return (std::min(base, alpha) * (100 - amount) + adjusted * amount + 50) / 100;
        };
        dark.pixels[i] = (static_cast<DWORD>(alpha) << 24) |
                         (mix(Channel(black, 16), red) << 16) |
                         (mix(Channel(black, 8), green) << 8) |
                          mix(Channel(black, 0), blue);
    }

    const BLENDFUNCTION blend{
        AC_SRC_OVER, 0, static_cast<BYTE>((visible * 255 + 50) / 100), AC_SRC_ALPHA
    };
    if (!AlphaBlend(args->hdcDst, args->x, args->y, width, height,
                    dark.dc, 0, 0, width, height, blend)) return false;
    if (!reportedDraw.exchange(true)) Wh_Log(L"Processed first desktop icon");
    return true;
}

BOOL WINAPI DrawHook(IMAGELISTDRAWPARAMS* args) {
    return DrawTinted(args, [](auto* draw) { return originalDraw(draw) != FALSE; })
               ? TRUE : originalDraw(args);
}

HRESULT STDMETHODCALLTYPE ComDrawHook(IImageList* list, IMAGELISTDRAWPARAMS* args) {
    const auto draw = [list](auto* params) {
        return SUCCEEDED(originalComDraw(list, params));
    };
    return DrawTinted(args, draw) ? S_OK : originalComDraw(list, args);
}

bool ShouldHideLabel(UINT format, const RECT* bounds) {
    // Let the list view measure its labels so item geometry stays stable.
    return desktopPaint && hideLabels && bounds && !(format & DT_CALCRECT) &&
           !(format & DT_MODIFYSTRING);
}

int WINAPI DrawShadowTextHook(HDC dc, LPCWSTR text, UINT length, RECT* bounds,
                              DWORD format, COLORREF textColor, COLORREF shadowColor,
                              int offsetX, int offsetY) {
    if (ShouldHideLabel(format, bounds)) return std::max(1L, bounds->bottom - bounds->top);
    return originalDrawShadowText(dc, text, length, bounds, format,
                                  textColor, shadowColor, offsetX, offsetY);
}

int WINAPI DrawTextHook(HDC dc, LPCWSTR text, int length, RECT* bounds, UINT format) {
    if (ShouldHideLabel(format, bounds)) return std::max(1L, bounds->bottom - bounds->top);
    return originalDrawText(dc, text, length, bounds, format);
}

int WINAPI DrawTextExHook(HDC dc, LPWSTR text, int length, RECT* bounds,
                          UINT format, DRAWTEXTPARAMS* params) {
    if (ShouldHideLabel(format, bounds)) {
        if (params && params->cbSize == sizeof(*params)) {
            params->uiLengthDrawn = length < 0 && text
                ? static_cast<UINT>(wcslen(text)) : static_cast<UINT>(std::max(0, length));
        }
        return std::max(1L, bounds->bottom - bounds->top);
    }
    return originalDrawTextEx(dc, text, length, bounds, format, params);
}

LRESULT CALLBACK DesktopSubclass(HWND hwnd, UINT message, WPARAM wParam,
                                 LPARAM lParam, DWORD_PTR) {
    if (message == WM_PAINT || message == WM_PRINTCLIENT) {
        const bool previousPaint = std::exchange(desktopPaint, true);
        const COLORREF previousTint = std::exchange(paintTint, CurrentTint());
        const LRESULT result = DefSubclassProc(hwnd, message, wParam, lParam);
        paintTint = previousTint;
        desktopPaint = previousPaint;
        return result;
    }
    if (message == timerMessage) {
        const UINT_PTR timerId = reinterpret_cast<UINT_PTR>(&DesktopSubclass);
        if (wParam) {
            SetPropW(hwnd, L"DesktopIconAccentTint.Color", reinterpret_cast<HANDLE>(
                static_cast<UINT_PTR>(CurrentTint())));
            if (!SetTimer(hwnd, timerId, 900, nullptr)) {
                Wh_Log(L"Could not start accent timer");
            }
        } else {
            KillTimer(hwnd, timerId);
            RemovePropW(hwnd, L"DesktopIconAccentTint.Color");
        }
        return 0;
    }
    if (message == WM_NCDESTROY) {
        KillTimer(hwnd, reinterpret_cast<UINT_PTR>(&DesktopSubclass));
        RemovePropW(hwnd, L"DesktopIconAccentTint.Color");
        HWND expected = hwnd;
        desktopList.compare_exchange_strong(expected, nullptr);
    }
    if (message == WM_TIMER &&
        wParam == reinterpret_cast<UINT_PTR>(&DesktopSubclass)) {
        const COLORREF tint = CurrentTint();
        if (tint != static_cast<COLORREF>(reinterpret_cast<UINT_PTR>(GetPropW(hwnd, L"DesktopIconAccentTint.Color")))) {
            SetPropW(hwnd, L"DesktopIconAccentTint.Color", reinterpret_cast<HANDLE>(
                static_cast<UINT_PTR>(tint)));
            InvalidateRect(hwnd, nullptr, TRUE);
        }
        return 0;
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

HWND ListInRoot(HWND root) {
    if (!root) return nullptr;
    HWND view = FindWindowExW(root, nullptr, L"SHELLDLL_DefView", nullptr);
    return view ? FindWindowExW(view, nullptr, L"SysListView32", nullptr) : nullptr;
}

HWND FindDesktopList() {
    if (HWND list = ListInRoot(GetShellWindow())) return list;
    for (HWND root = nullptr;
         (root = FindWindowExW(nullptr, root, L"WorkerW", nullptr));) {
        if (HWND list = ListInRoot(root)) return list;
    }
    return nullptr;
}

bool HasClass(HWND window, PCWSTR expected) {
    wchar_t name[64];
    return window && GetClassNameW(window, name, ARRAYSIZE(name)) &&
           wcscmp(name, expected) == 0;
}

void AttachToDesktopList(HWND list) {
    if (!list) return;
    DWORD process = 0;
    GetWindowThreadProcessId(list, &process);
    if (process != GetCurrentProcessId()) return;

    HWND expected = nullptr;
    if (!desktopList.compare_exchange_strong(expected, list)) return;
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(list, DesktopSubclass, 0)) {
        desktopList.compare_exchange_strong(list, nullptr);
        Wh_Log(L"Could not attach to the desktop list view");
        return;
    }
    SendMessageW(list, timerMessage, TRUE, 0);
    InvalidateRect(list, nullptr, TRUE);
    Wh_Log(L"Attached to the desktop list view");
}

HWND WINAPI CreateWindowExHook(DWORD exStyle, LPCWSTR className, LPCWSTR title,
                              DWORD style, int x, int y, int width, int height,
                              HWND parent, HMENU menu, HINSTANCE instance, LPVOID param) {
    HWND window = originalCreateWindowEx(exStyle, className, title, style, x, y,
                                        width, height, parent, menu, instance, param);
    if (window && !desktopList && HasClass(window, L"SysListView32") &&
        HasClass(parent, L"SHELLDLL_DefView")) {
        HWND root = GetParent(parent);
        if (HasClass(root, L"Progman") || HasClass(root, L"WorkerW")) {
            AttachToDesktopList(window);
        }
    }
    return window;
}

void ReadSettings() {
    followAccent = Wh_GetIntSetting(L"followAccent") != 0;
    strength = std::clamp(Wh_GetIntSetting(L"strength"), 0, 100);
    opacity = std::clamp(Wh_GetIntSetting(L"opacity"), 0, 100);
    hideLabels = Wh_GetIntSetting(L"hideLabels") != 0;
    WindhawkUtils::StringSetting value(Wh_GetStringSetting(L"tint"));
    PCWSTR hex = value.get()[0] == L'#' ? value.get() + 1 : value.get();
    unsigned color = 0xA97FD3;
    if (wcslen(hex) == 6 &&
        wcsspn(hex, L"0123456789abcdefABCDEF") == 6) {
        color = wcstoul(hex, nullptr, 16);
    }
    fixedTint = RGB((color >> 16) & 255, (color >> 8) & 255, color & 255);
}

}  // namespace

BOOL Wh_ModInit() {
    timerMessage = RegisterWindowMessageW(L"Windhawk_" WH_MOD_ID L"_AccentTimer");
    if (!timerMessage) return FALSE;
    if (!WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExHook,
                                        &originalCreateWindowEx)) return FALSE;
    ReadSettings();
    const bool exportedHook =
        WindhawkUtils::SetFunctionHook(ImageList_DrawIndirect, DrawHook, &originalDraw);
    IImageList* list = nullptr;
    bool comHook = false;
    if (SUCCEEDED(SHGetImageList(SHIL_LARGE, __uuidof(IImageList),
                                 reinterpret_cast<void**>(&list)))) {
        // IUnknown (3 slots), then IImageList::Add through ::AddMasked (5 slots).
        // The exported hook alone did not catch icon draws on the tested desktop.
        auto draw = reinterpret_cast<DrawComImageList>((*reinterpret_cast<void***>(list))[8]);
        comHook = WindhawkUtils::SetFunctionHook(draw, ComDrawHook, &originalComDraw);
        list->Release();
    }
    Wh_Log(L"Desktop icon hooks: exported=%d, COM=%d", exportedHook, comHook);
    if (!exportedHook && !comHook) return FALSE;

    WindhawkUtils::SetFunctionHook(DrawShadowText, DrawShadowTextHook, &originalDrawShadowText);
    WindhawkUtils::SetFunctionHook(DrawTextW, DrawTextHook, &originalDrawText);
    WindhawkUtils::SetFunctionHook(DrawTextExW, DrawTextExHook, &originalDrawTextEx);
    return TRUE;
}

void Wh_ModAfterInit() {
    AttachToDesktopList(FindDesktopList());
}

void Wh_ModUninit() {
    if (HWND list = desktopList.exchange(nullptr)) {
        SendMessageW(list, timerMessage, FALSE, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(list, DesktopSubclass);
        InvalidateRect(list, nullptr, TRUE);
    }
}

void Wh_ModSettingsChanged() {
    ReadSettings();
    if (HWND list = desktopList) InvalidateRect(list, nullptr, TRUE);
}
