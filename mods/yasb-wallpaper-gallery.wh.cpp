// ==WindhawkMod==
// @id              yasb-wallpaper-gallery
// @name            YASB Wallpaper Gallery
// @description     A Windows 11 wallpaper gallery with hotkey cycling and a circular reveal transition
// @version         1.0.0
// @author          Sreejith S H
// @github          https://github.com/DR-WRITES-ALOT
// @include         windhawk.exe
// @compilerOptions -ldwmapi -ld2d1 -lwindowscodecs -lshlwapi -lole32 -luuid -lgdi32 -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# YASB Wallpaper Gallery

Browse and switch Windows 11 desktop wallpapers with a keyboard shortcut or the system tray. The gallery displays up to three tilted thumbnails. A circular reveal animates the wallpaper change when enabled.

![Live demo of the swatch and circular reveal](https://raw.githubusercontent.com/DR-WRITES-ALOT/yasb-wallpaper-gallery/main/yasb-wallpaper-gallery-demo.gif)

## Getting started

1. Set **Wallpaper Folder** to a folder with images. The default is `C:\Users\Public\Pictures`. The gallery reads JPG, JPEG, PNG, BMP, and WebP files in that folder.
2. Press **Ctrl+Alt+N** to open the gallery and advance the selection. Press it again to keep cycling. After about one second without another press, the selected image becomes the Windows desktop wallpaper.
3. Left-click the tray icon to open or close the gallery. Right-click it to switch directly to the next wallpaper.

You can change the shortcut, thumbnail size, corner radius, and circular reveal in Windhawk's settings for this mod.

The mod saves only your wallpaper selection through the Windows wallpaper settings when you choose an image. Windows keeps that wallpaper when you disable or uninstall the mod.

The gallery is inspired by YASB's wallpaper widget and works without installing YASB. [Fast Wallpaper Switcher](https://windhawk.net/mods/fast-wallpaper-switcher) separates its picker from its direct next/previous shortcuts. [Simple Wallpaper Switcher](https://windhawk.net/mods/simple-wallpaper-switcher) also provides separate picker and next-wallpaper commands. This gallery uses one repeatable shortcut for browsing with visual feedback and applies the highlighted wallpaper automatically when you pause. Change the shortcut if another wallpaper mod already uses it. It provides a standalone keyboard and tray workflow for changing wallpaper while keeping the stock Windows taskbar.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- wallpaperFolder: C:\Users\Public\Pictures
  $name: Wallpaper Folder
  $description: Directory path to scan for .jpg, .jpeg, .png, .bmp, and .webp wallpapers
- thumbnailWidth: 250
  $name: Thumbnail Width
  $description: Width in pixels of each wallpaper swatch card in the gallery
- thumbnailHeight: 400
  $name: Thumbnail Height
  $description: Height in pixels of each wallpaper swatch card
- cornerRadius: 8
  $name: Corner Radius
  $description: Rounded corner radius in pixels for individual wallpaper thumbnails
- enableCircleTransition: true
  $name: Enable Circle Transition
  $description: Toggle the animated circular reveal transition when changing wallpapers
- transitionDurationMs: 500
  $name: Transition Duration (ms)
  $description: Duration of the circular reveal animation in milliseconds
- hotkey: Ctrl+Alt+N
  $name: Global Hotkey
  $description: Global hotkey to open the gallery and cycle wallpapers
*/
// ==/WindhawkModSettings==

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <d2d1.h>
#include <wincodec.h>
#include <shlwapi.h>
#include <windhawk_api.h>

#include <filesystem>
#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include <mutex>
#include <condition_variable>
#include <future>
#include <optional>
#include <algorithm>
#include <cmath>
#include <cwctype>


template <typename T>
inline void SafeRelease(T** ppT) {
    if (*ppT) {
        (*ppT)->Release();
        *ppT = nullptr;
    }
}

struct ModSettings {
    std::wstring wallpaperFolder = L"C:\\Users\\Public\\Pictures";
    int thumbnailWidth = 250;
    int thumbnailHeight = 400;
    int cornerRadius = 8;
    bool enableCircleTransition = true;
    int transitionDurationMs = 500;
    std::wstring hotkey = L"Ctrl+Alt+N";
};

struct WallpaperItem {
    std::wstring path;
    ID2D1Bitmap* bitmap = nullptr;
    ID2D1BitmapBrush* brush = nullptr;
    bool loadFailed = false;
};

struct CircleTransitionState {
    bool active = false;
    bool animating = false;
    UINT id = 0;
    HWND hwndOverlay = nullptr;
    ID2D1HwndRenderTarget* overlayTarget = nullptr;
    ID2D1Bitmap* oldBmp = nullptr;
    ID2D1Bitmap* newBmp = nullptr;
    ID2D1BitmapBrush* newBrush = nullptr;
    int screenX = 0;
    int screenY = 0;
    int screenW = 0;
    int screenH = 0;
    float cx = 0.0f;
    float cy = 0.0f;
    float maxRadius = 0.0f;
    int durationMs = 500;
    LARGE_INTEGER startTime{};
    LARGE_INTEGER freq{};
};

static constexpr UINT WM_TRAYICON = WM_APP + 101;
static constexpr UINT WM_MOD_RELOAD_SETTINGS = WM_APP + 102;
static constexpr UINT WM_MOD_QUIT = WM_APP + 103;
static constexpr UINT WM_WALLPAPER_APPLIED = WM_APP + 104;
static constexpr UINT ID_TRAY_ICON = 9001;
static constexpr int ID_HOTKEY = 9002;
static constexpr UINT_PTR ID_RENDER_TIMER = 1;
static constexpr UINT_PTR ID_TRANSITION_TIMER = 2;
static constexpr UINT_PTR ID_INACTIVITY_TIMER = 3;
static constexpr UINT_PTR ID_COMMIT_TIMER = 4;

static constexpr int kGalleryPaddingX = 28;
static constexpr int kGalleryPaddingY = 30;
static constexpr int kThumbnailGap = 16;
static constexpr int kVisibleCardsCap = 3;
static constexpr float kSkewAngleDeg = -11.0f;
static constexpr float kDegToRad = 3.14159265f / 180.0f;
static constexpr UINT kInactivityTimeoutMs = 2000;
static constexpr UINT kCommitDelayMs = 1000;
static constexpr float kOpenAnimDurationMs = 160.0f;
static constexpr float kCloseAnimDurationMs = 180.0f;
static constexpr float kSlideDistanceDip = 14.0f;

static ModSettings g_settings;
static std::mutex g_settingsMutex;
struct WallpaperRequest {
    std::wstring path;
    UINT transitionId;
    int screenW;
    int screenH;
};
[[clang::no_destroy]] static std::mutex g_applyMutex;
[[clang::no_destroy]] static std::condition_variable g_applyChanged;
[[clang::no_destroy]] static std::optional<WallpaperRequest> g_pendingWallpaper;
[[clang::no_destroy]] static std::optional<std::thread> g_applyThread;
[[clang::no_destroy]] static std::optional<std::thread> g_workerThread;
static std::atomic<HWND> g_messageHwnd{nullptr};
static bool g_applyStopping = true;
static std::atomic<UINT> g_latestTransitionId{0};

struct GalleryState {
    HINSTANCE hInstance = nullptr;
    HWND hwndMessage = nullptr;
    HWND hwndGallery = nullptr;
    HICON hTrayIcon = nullptr;
    bool trayRegistered = false;
    bool hotkeyRegistered = false;
    bool galleryVisible = false;
    bool galleryClosing = false;
    bool pendingCommit = false;
    bool closeAfterTransition = false;

    float dpiScale = 1.0f;
    int basePosX = 0;
    int basePosY = 0;
    int physWidth = 100;
    int physHeight = 100;
    int dibWidth = 0;
    int dibHeight = 0;
    float viewDipW = 100.0f;
    float viewDipH = 100.0f;
    float effectivePadX = 28.0f;
    bool directoryScanned = false;

    HDC hdcGallery = nullptr;
    HBITMAP hbmGallery = nullptr;
    HGDIOBJ oldGalleryObj = nullptr;

    ID2D1Factory* d2dFactory = nullptr;
    IWICImagingFactory* wicFactory = nullptr;
    ID2D1DCRenderTarget* renderTarget = nullptr;
    ID2D1SolidColorBrush* brushGlow = nullptr;
    ID2D1SolidColorBrush* brushCardBg = nullptr;

    std::vector<WallpaperItem> items;
    int currentWallpaperIndex = -1;
    int selectedIndex = -1;
    int virtualSelectedSlot = 0;

    float scrollOffset = 0.0f;
    float targetScrollOffset = 0.0f;
    float scrollVelocity = 0.0f;
    bool scrollAnimating = false;

    float openCloseProgress = 0.0f;
    float displayGlowCharge = 0.0f;

    LARGE_INTEGER animLastTime{};
    LARGE_INTEGER animFreq{};
    LARGE_INTEGER commitStartTime{};

    ModSettings activeSettings;
    CircleTransitionState transition;
};

static GalleryState g_state;

static float GetWindowDpiScale(HWND hwnd) {
    using GetDpiForWindowFn = UINT(WINAPI*)(HWND);
    static GetDpiForWindowFn pGetDpiForWindow = reinterpret_cast<GetDpiForWindowFn>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    if (pGetDpiForWindow && hwnd) {
        UINT dpi = pGetDpiForWindow(hwnd);
        if (dpi > 0) {
            return static_cast<float>(dpi) / 96.0f;
        }
    }
    return 1.0f;
}

static ModSettings ReadSettingsFromWindhawk() {
    ModSettings s;
    PCWSTR folder = Wh_GetStringSetting(L"wallpaperFolder");
    if (folder && folder[0] != L'\0') {
        s.wallpaperFolder = folder;
    }
    Wh_FreeStringSetting(folder);

    s.thumbnailWidth = std::clamp(Wh_GetIntSetting(L"thumbnailWidth"), 60, 800);
    s.thumbnailHeight = std::clamp(Wh_GetIntSetting(L"thumbnailHeight"), 60, 800);
    s.cornerRadius = std::clamp(Wh_GetIntSetting(L"cornerRadius"), 0, 48);
    s.enableCircleTransition = Wh_GetIntSetting(L"enableCircleTransition") != 0;
    s.transitionDurationMs = std::clamp(Wh_GetIntSetting(L"transitionDurationMs"), 80, 3000);

    PCWSTR hk = Wh_GetStringSetting(L"hotkey");
    if (hk && hk[0] != L'\0') {
        s.hotkey = hk;
    }
    Wh_FreeStringSetting(hk);

    return s;
}

static std::wstring ToLower(std::wstring str) {
    std::transform(str.begin(), str.end(), str.begin(), [](wchar_t c) {
        return static_cast<wchar_t>(std::towlower(c));
    });
    return str;
}

static bool ParseHotkeyString(const std::wstring& hotkeyStr, UINT* outModifiers, UINT* outVk) {
    UINT mods = MOD_NOREPEAT;
    UINT vk = 0;

    std::wstring token;
    auto processToken = [&](const std::wstring& raw) {
        std::wstring t = ToLower(raw);
        size_t first = t.find_first_not_of(L" \t");
        if (first == std::wstring::npos) return;
        size_t last = t.find_last_not_of(L" \t");
        t = t.substr(first, last - first + 1);

        if (t == L"win" || t == L"windows" || t == L"super" || t == L"meta") {
            mods |= MOD_WIN;
        } else if (t == L"alt" || t == L"menu") {
            mods |= MOD_ALT;
        } else if (t == L"ctrl" || t == L"control") {
            mods |= MOD_CONTROL;
        } else if (t == L"shift") {
            mods |= MOD_SHIFT;
        } else if (t.length() == 1) {
            wchar_t ch = t[0];
            if (ch >= L'a' && ch <= L'z') {
                vk = static_cast<UINT>(ch - L'a' + 'A');
            } else if (ch >= L'0' && ch <= L'9') {
                vk = static_cast<UINT>(ch);
            }
        } else if (t[0] == L'f' && t.length() <= 3) {
            int fn = _wtoi(t.c_str() + 1);
            if (fn >= 1 && fn <= 24) {
                vk = VK_F1 + (fn - 1);
            }
        } else if (t == L"space") {
            vk = VK_SPACE;
        } else if (t == L"tab") {
            vk = VK_TAB;
        }
    };

    for (wchar_t c : hotkeyStr) {
        if (c == L'+' || c == L'-') {
            processToken(token);
            token.clear();
        } else {
            token.push_back(c);
        }
    }
    processToken(token);

    if (vk == 0) {
        mods = MOD_CONTROL | MOD_ALT | MOD_NOREPEAT;
        vk = 'N';
    }

    *outModifiers = mods;
    *outVk = vk;
    return true;
}

static HICON CreateTraySwatchIcon() {
    constexpr int size = 16;
    BITMAPV5HEADER bi{};
    bi.bV5Size = sizeof(BITMAPV5HEADER);
    bi.bV5Width = size;
    bi.bV5Height = -size;
    bi.bV5Planes = 1;
    bi.bV5BitCount = 32;
    bi.bV5Compression = BI_BITFIELDS;
    bi.bV5RedMask = 0x00FF0000;
    bi.bV5GreenMask = 0x0000FF00;
    bi.bV5BlueMask = 0x000000FF;
    bi.bV5AlphaMask = 0xFF000000;

    HDC hdc = GetDC(nullptr);
    void* bits = nullptr;
    HBITMAP hColor = CreateDIBSection(hdc, reinterpret_cast<BITMAPINFO*>(&bi), DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, hdc);
    if (!hColor || !bits) {
        return LoadIconW(nullptr, IDI_APPLICATION);
    }

    DWORD* pixels = static_cast<DWORD*>(bits);
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            bool border = (x == 1 || x == size - 2 || y == 2 || y == size - 3);
            bool inside = (x > 1 && x < size - 2 && y > 2 && y < size - 3);
            if (border) {
                pixels[y * size + x] = 0xFFE0F2FE;
            } else if (inside) {
                bool mountain = (y >= 10 - std::abs(x - 6)) || (y >= 9 - std::abs(x - 11));
                pixels[y * size + x] = mountain ? 0xFF38BDF8 : 0xFF0284C7;
            } else {
                pixels[y * size + x] = 0x00000000;
            }
        }
    }

    HBITMAP hMask = CreateBitmap(size, size, 1, 1, nullptr);
    ICONINFO ii{};
    ii.fIcon = TRUE;
    ii.hbmMask = hMask;
    ii.hbmColor = hColor;
    HICON hIcon = CreateIconIndirect(&ii);

    DeleteObject(hColor);
    DeleteObject(hMask);
    return hIcon ? hIcon : LoadIconW(nullptr, IDI_APPLICATION);
}

static void ReleaseItemResources(WallpaperItem& item) {
    SafeRelease(&item.brush);
    SafeRelease(&item.bitmap);
}

static void ReleaseThumbnails() {
    for (auto& item : g_state.items) {
        ReleaseItemResources(item);
        item.loadFailed = false;
    }
}

static void DiscardDeviceResources() {
    ReleaseThumbnails();
    SafeRelease(&g_state.brushGlow);
    SafeRelease(&g_state.brushCardBg);
    SafeRelease(&g_state.renderTarget);

    if (g_state.hdcGallery) {
        if (g_state.oldGalleryObj) SelectObject(g_state.hdcGallery, g_state.oldGalleryObj);
        DeleteDC(g_state.hdcGallery);
        g_state.hdcGallery = nullptr;
        g_state.oldGalleryObj = nullptr;
    }
    if (g_state.hbmGallery) {
        DeleteObject(g_state.hbmGallery);
        g_state.hbmGallery = nullptr;
    }
    g_state.dibWidth = 0;
    g_state.dibHeight = 0;
}

static int WrapIndex(int slot, int count) {
    if (count <= 0) return -1;
    int m = slot % count;
    return m < 0 ? m + count : m;
}

static void ScanWallpaperDirectory() {
    ReleaseThumbnails();
    g_state.items.clear();

    wchar_t currentWall[MAX_PATH] = {0};
    SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, currentWall, 0);
    std::wstring currentWallLower = ToLower(currentWall);

    std::error_code ec;
    std::filesystem::path dirPath(g_state.activeSettings.wallpaperFolder);
    if (!std::filesystem::exists(dirPath, ec) || !std::filesystem::is_directory(dirPath, ec)) {
        g_state.directoryScanned = true;
        return;
    }

    std::filesystem::directory_iterator entryIt(
        dirPath, std::filesystem::directory_options::skip_permission_denied, ec);
    for (; !ec && entryIt != std::filesystem::directory_iterator(); entryIt.increment(ec)) {
        const auto& entry = *entryIt;
        if (ec) break;
        std::error_code fileEc;
        if (!entry.is_regular_file(fileEc) || fileEc) continue;

        std::wstring ext = ToLower(entry.path().extension().wstring());
        if (ext == L".jpg" || ext == L".jpeg" || ext == L".png" || ext == L".bmp" || ext == L".webp") {
            WallpaperItem item;
            item.path = entry.path().wstring();
            g_state.items.push_back(std::move(item));
        }
    }

    std::sort(g_state.items.begin(), g_state.items.end(), [](const WallpaperItem& a, const WallpaperItem& b) {
        return StrCmpLogicalW(a.path.c_str(), b.path.c_str()) < 0;
    });

    g_state.currentWallpaperIndex = -1;
    for (size_t i = 0; i < g_state.items.size(); ++i) {
        if (ToLower(g_state.items[i].path) == currentWallLower) {
            g_state.currentWallpaperIndex = static_cast<int>(i);
            break;
        }
    }
    g_state.directoryScanned = true;
}

static IWICBitmap* DecodeCroppedWicBitmap(IWICImagingFactory* wic, const std::wstring& path, UINT targetW, UINT targetH) {
    if (!wic || targetW == 0 || targetH == 0) return nullptr;

    IWICBitmapDecoder* decoder = nullptr;
    HRESULT hr = wic->CreateDecoderFromFilename(
        path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &decoder);
    if (FAILED(hr) || !decoder) return nullptr;

    IWICBitmapFrameDecode* frame = nullptr;
    hr = decoder->GetFrame(0, &frame);
    if (FAILED(hr) || !frame) {
        SafeRelease(&decoder);
        return nullptr;
    }

    UINT srcW = 0, srcH = 0;
    hr = frame->GetSize(&srcW, &srcH);
    if (FAILED(hr) || srcW == 0 || srcH == 0) {
        SafeRelease(&frame);
        SafeRelease(&decoder);
        return nullptr;
    }

    double scaleX = static_cast<double>(targetW) / static_cast<double>(srcW);
    double scaleY = static_cast<double>(targetH) / static_cast<double>(srcH);
    double scale = std::max(scaleX, scaleY);

    UINT scaledW = std::max(targetW, static_cast<UINT>(std::ceil(srcW * scale)));
    UINT scaledH = std::max(targetH, static_cast<UINT>(std::ceil(srcH * scale)));

    IWICBitmapScaler* scaler = nullptr;
    hr = wic->CreateBitmapScaler(&scaler);
    if (FAILED(hr) || !scaler) {
        SafeRelease(&frame);
        SafeRelease(&decoder);
        return nullptr;
    }

    hr = scaler->Initialize(frame, scaledW, scaledH, WICBitmapInterpolationModeLinear);
    if (FAILED(hr)) {
        SafeRelease(&scaler);
        SafeRelease(&frame);
        SafeRelease(&decoder);
        return nullptr;
    }

    UINT cropX = (scaledW > targetW) ? (scaledW - targetW) / 2 : 0;
    UINT cropY = (scaledH > targetH) ? (scaledH - targetH) / 2 : 0;

    IWICBitmapClipper* clipper = nullptr;
    hr = wic->CreateBitmapClipper(&clipper);
    if (FAILED(hr) || !clipper) {
        SafeRelease(&scaler);
        SafeRelease(&frame);
        SafeRelease(&decoder);
        return nullptr;
    }

    WICRect cropRect{static_cast<INT>(cropX), static_cast<INT>(cropY), static_cast<INT>(targetW), static_cast<INT>(targetH)};
    hr = clipper->Initialize(scaler, &cropRect);
    if (FAILED(hr)) {
        SafeRelease(&clipper);
        SafeRelease(&scaler);
        SafeRelease(&frame);
        SafeRelease(&decoder);
        return nullptr;
    }

    IWICFormatConverter* converter = nullptr;
    hr = wic->CreateFormatConverter(&converter);
    if (FAILED(hr) || !converter) {
        SafeRelease(&clipper);
        SafeRelease(&scaler);
        SafeRelease(&frame);
        SafeRelease(&decoder);
        return nullptr;
    }

    hr = converter->Initialize(
        clipper, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone,
        nullptr, 0.0f, WICBitmapPaletteTypeMedianCut);

    IWICBitmap* result = nullptr;
    if (SUCCEEDED(hr)) {
        wic->CreateBitmapFromSource(converter, WICBitmapCacheOnLoad, &result);
    }

    SafeRelease(&converter);
    SafeRelease(&clipper);
    SafeRelease(&scaler);
    SafeRelease(&frame);
    SafeRelease(&decoder);

    return result;
}

static bool LoadCroppedThumbnail(WallpaperItem& item, UINT targetW, UINT targetH) {
    if (!g_state.wicFactory || !g_state.renderTarget || targetW == 0 || targetH == 0) {
        return false;
    }

    IWICBitmap* wicBmp = DecodeCroppedWicBitmap(g_state.wicFactory, item.path, targetW, targetH);
    if (!wicBmp) return false;

    HRESULT hr = g_state.renderTarget->CreateBitmapFromWicBitmap(wicBmp, nullptr, &item.bitmap);
    if (SUCCEEDED(hr) && item.bitmap) {
        D2D1_BITMAP_BRUSH_PROPERTIES brushProps = D2D1::BitmapBrushProperties(
            D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        g_state.renderTarget->CreateBitmapBrush(item.bitmap, brushProps, &item.brush);
    }

    SafeRelease(&wicBmp);
    return item.bitmap != nullptr && item.brush != nullptr;
}

static void FinishHideGalleryWindow() {
    if (!g_state.hwndGallery) return;
    KillTimer(g_state.hwndGallery, ID_RENDER_TIMER);
    KillTimer(g_state.hwndGallery, ID_INACTIVITY_TIMER);
    KillTimer(g_state.hwndGallery, ID_COMMIT_TIMER);
    ShowWindow(g_state.hwndGallery, SW_HIDE);
    g_state.galleryVisible = false;
    g_state.galleryClosing = false;
    g_state.scrollAnimating = false;
    g_state.pendingCommit = false;
    g_state.closeAfterTransition = false;
    g_state.openCloseProgress = 0.0f;
    g_state.displayGlowCharge = 0.0f;
    g_state.scrollVelocity = 0.0f;
}

static void BeginCloseGalleryWindow() {
    if (!g_state.galleryVisible || !g_state.hwndGallery) return;
    KillTimer(g_state.hwndGallery, ID_INACTIVITY_TIMER);
    KillTimer(g_state.hwndGallery, ID_COMMIT_TIMER);
    g_state.pendingCommit = false;
    g_state.closeAfterTransition = false;
    if (!g_state.galleryClosing) {
        g_state.galleryClosing = true;
        QueryPerformanceFrequency(&g_state.animFreq);
        QueryPerformanceCounter(&g_state.animLastTime);
        SetTimer(g_state.hwndGallery, ID_RENDER_TIMER, 8, nullptr);
    }
}

static void WallpaperApplyThreadProc() {
    const HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IWICImagingFactory* wic = nullptr;
    if (SUCCEEDED(com)) {
        CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                         IID_PPV_ARGS(&wic));
    }
    for (;;) {
        WallpaperRequest request;
        {
            std::unique_lock lock(g_applyMutex);
            g_applyChanged.wait(lock, [] { return g_applyStopping || g_pendingWallpaper; });
            if (g_applyStopping) break;
            request = std::move(*g_pendingWallpaper);
            g_pendingWallpaper.reset();
        }

        IWICBitmap* decoded = nullptr;
        if (wic && request.transitionId && request.screenW > 0 && request.screenH > 0) {
            decoded = DecodeCroppedWicBitmap(wic, request.path, request.screenW, request.screenH);
        }

        bool stillCurrent;
        {
            std::lock_guard lock(g_applyMutex);
            stillCurrent = !g_applyStopping && !g_pendingWallpaper;
        }
        if (stillCurrent && (!request.transitionId ||
                             request.transitionId == g_latestTransitionId.load())) {
            const BOOL applied = SystemParametersInfoW(
                SPI_SETDESKWALLPAPER, 0, request.path.data(),
                SPIF_UPDATEINIFILE | SPIF_SENDCHANGE);
            HWND hwnd = g_messageHwnd.load();
            if (!applied) SafeRelease(&decoded);
            if (hwnd && request.transitionId &&
                PostMessageW(hwnd, WM_WALLPAPER_APPLIED, request.transitionId,
                             reinterpret_cast<LPARAM>(decoded))) {
                decoded = nullptr;
            }
        }
        SafeRelease(&decoded);
    }
    SafeRelease(&wic);
    if (SUCCEEDED(com)) CoUninitialize();
}

static void SetWallpaperAsync(std::wstring path, UINT transitionId, int screenW, int screenH) {
    {
        std::lock_guard lock(g_applyMutex);
        if (g_applyStopping) return;
        g_pendingWallpaper = WallpaperRequest{std::move(path), transitionId, screenW, screenH};
    }
    g_applyChanged.notify_one();
}

static LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_ERASEBKGND) {
        return 1;
    }
    if (msg == WM_PAINT) {
        ValidateRect(hwnd, nullptr);
        auto& tr = g_state.transition;
        if (tr.active && tr.overlayTarget && tr.oldBmp && !tr.animating) {
            tr.overlayTarget->BeginDraw();
            tr.overlayTarget->DrawBitmap(
                tr.oldBmp,
                D2D1::RectF(0.0f, 0.0f, static_cast<float>(tr.screenW), static_cast<float>(tr.screenH)));
            tr.overlayTarget->EndDraw();
        }
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void CleanupTransition() {
    if (g_state.hwndMessage) {
        KillTimer(g_state.hwndMessage, ID_TRANSITION_TIMER);
    }
    auto& tr = g_state.transition;
    tr.active = false;
    tr.animating = false;

    SafeRelease(&tr.newBrush);
    SafeRelease(&tr.newBmp);
    SafeRelease(&tr.oldBmp);
    SafeRelease(&tr.overlayTarget);

    if (tr.hwndOverlay) {
        DestroyWindow(tr.hwndOverlay);
        tr.hwndOverlay = nullptr;
    }

    if (g_state.closeAfterTransition) {
        BeginCloseGalleryWindow();
    }
}

static void StepTransition() {
    auto& tr = g_state.transition;
    if (!tr.active || !tr.animating || !tr.hwndOverlay || !tr.overlayTarget || !tr.oldBmp) {
        CleanupTransition();
        return;
    }

    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    double elapsedMs = static_cast<double>(now.QuadPart - tr.startTime.QuadPart) * 1000.0 / static_cast<double>(tr.freq.QuadPart);
    float t = static_cast<float>(std::clamp(elapsedMs / static_cast<double>(tr.durationMs), 0.0, 1.0));
    float inv = 1.0f - t;
    float eased = 1.0f - (inv * inv * inv * inv);
    float r = std::max(1.0f, eased * tr.maxRadius);

    tr.overlayTarget->BeginDraw();
    tr.overlayTarget->DrawBitmap(
        tr.oldBmp,
        D2D1::RectF(0.0f, 0.0f, static_cast<float>(tr.screenW), static_cast<float>(tr.screenH)));
    if (tr.newBrush) {
        tr.overlayTarget->FillEllipse(
            D2D1::Ellipse(D2D1::Point2F(tr.cx, tr.cy), r, r),
            tr.newBrush);
    }
    HRESULT hr = tr.overlayTarget->EndDraw();

    if (t >= 1.0f || hr == D2DERR_RECREATE_TARGET) {
        CleanupTransition();
    }
}

static void ApplyWallpaperWithTransition(const std::wstring& newPath, POINT originPt, bool closeAfter) {
    g_state.closeAfterTransition = false;
    CleanupTransition();
    g_state.closeAfterTransition = closeAfter;

    UINT tid = g_latestTransitionId.fetch_add(1) + 1;
    bool useTransition = g_state.activeSettings.enableCircleTransition;
    int durationMs = g_state.activeSettings.transitionDurationMs;

    if (!useTransition || durationMs <= 0 || !g_state.d2dFactory) {
        SetWallpaperAsync(newPath, 0, 0, 0);
        if (g_state.closeAfterTransition) {
            BeginCloseGalleryWindow();
        }
        return;
    }

    int screenX = GetSystemMetrics(SM_XVIRTUALSCREEN);
    int screenY = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int screenW = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int screenH = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (screenW <= 0 || screenH <= 0) {
        screenX = 0;
        screenY = 0;
        screenW = GetSystemMetrics(SM_CXSCREEN);
        screenH = GetSystemMetrics(SM_CYSCREEN);
    }

    HDC hdcScreen = GetDC(nullptr);
    HDC hdcCapture = CreateCompatibleDC(hdcScreen);
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = screenW;
    bmi.bmiHeader.biHeight = -screenH;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* captureBits = nullptr;
    HBITMAP hbmCapture = CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, &captureBits, nullptr, 0);
    if (!hdcCapture || !hbmCapture || !captureBits) {
        if (hbmCapture) DeleteObject(hbmCapture);
        if (hdcCapture) DeleteDC(hdcCapture);
        ReleaseDC(nullptr, hdcScreen);
        SetWallpaperAsync(newPath, 0, 0, 0);
        if (g_state.closeAfterTransition) {
            BeginCloseGalleryWindow();
        }
        return;
    }

    HGDIOBJ oldCapObj = SelectObject(hdcCapture, hbmCapture);
    BitBlt(hdcCapture, 0, 0, screenW, screenH, hdcScreen, screenX, screenY, SRCCOPY);
    ReleaseDC(nullptr, hdcScreen);

    HWND hwndOverlay = CreateWindowExW(
        WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
        L"YASBWallpaperOverlayClass",
        L"",
        WS_POPUP,
        screenX, screenY, screenW, screenH,
        nullptr, nullptr, g_state.hInstance, nullptr);

    ID2D1HwndRenderTarget* overlayTarget = nullptr;
    ID2D1Bitmap* oldBmp = nullptr;

    if (hwndOverlay) {
        D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE),
            96.0f, 96.0f);
        if (SUCCEEDED(g_state.d2dFactory->CreateHwndRenderTarget(
                rtProps,
                D2D1::HwndRenderTargetProperties(
                    hwndOverlay,
                    D2D1::SizeU(static_cast<UINT32>(screenW), static_cast<UINT32>(screenH)),
                    D2D1_PRESENT_OPTIONS_IMMEDIATELY),
                &overlayTarget)) && overlayTarget) {
            D2D1_BITMAP_PROPERTIES bmpProps = D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE),
                96.0f, 96.0f);
            overlayTarget->CreateBitmap(
                D2D1::SizeU(static_cast<UINT32>(screenW), static_cast<UINT32>(screenH)),
                captureBits,
                static_cast<UINT32>(screenW * 4),
                &bmpProps,
                &oldBmp);
        }
    }

    SelectObject(hdcCapture, oldCapObj);
    DeleteObject(hbmCapture);
    DeleteDC(hdcCapture);

    if (!hwndOverlay || !overlayTarget || !oldBmp) {
        SafeRelease(&oldBmp);
        SafeRelease(&overlayTarget);
        if (hwndOverlay) DestroyWindow(hwndOverlay);
        SetWallpaperAsync(newPath, 0, 0, 0);
        if (g_state.closeAfterTransition) {
            BeginCloseGalleryWindow();
        }
        return;
    }

    auto& tr = g_state.transition;
    tr.active = true;
    tr.animating = false;
    tr.id = tid;
    tr.hwndOverlay = hwndOverlay;
    tr.overlayTarget = overlayTarget;
    tr.oldBmp = oldBmp;
    tr.screenX = screenX;
    tr.screenY = screenY;
    tr.screenW = screenW;
    tr.screenH = screenH;
    tr.cx = std::clamp(static_cast<float>(originPt.x - screenX), 0.0f, static_cast<float>(screenW));
    tr.cy = std::clamp(static_cast<float>(originPt.y - screenY), 0.0f, static_cast<float>(screenH));

    float d1 = std::hypot(tr.cx, tr.cy);
    float d2 = std::hypot(static_cast<float>(screenW) - tr.cx, tr.cy);
    float d3 = std::hypot(tr.cx, static_cast<float>(screenH) - tr.cy);
    float d4 = std::hypot(static_cast<float>(screenW) - tr.cx, static_cast<float>(screenH) - tr.cy);
    tr.maxRadius = std::max({d1, d2, d3, d4}) + 24.0f;
    tr.durationMs = durationMs;

    if (g_state.galleryVisible && g_state.hwndGallery) {
        SetWindowPos(hwndOverlay, g_state.hwndGallery, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    } else {
        ShowWindow(hwndOverlay, SW_SHOWNOACTIVATE);
    }

    overlayTarget->BeginDraw();
    overlayTarget->DrawBitmap(oldBmp, D2D1::RectF(0.0f, 0.0f, static_cast<float>(screenW), static_cast<float>(screenH)));
    overlayTarget->EndDraw();
    ValidateRect(hwndOverlay, nullptr);
    DwmFlush();

    SetWallpaperAsync(newPath, tid, screenW, screenH);
}

static bool EnsureGallerySurface() {
    if (g_state.physWidth <= 0 || g_state.physHeight <= 0) return false;

    if (g_state.renderTarget &&
        g_state.dibWidth == g_state.physWidth &&
        g_state.dibHeight == g_state.physHeight) {
        return true;
    }

    DiscardDeviceResources();

    HDC hdcScreen = GetDC(nullptr);
    g_state.hdcGallery = CreateCompatibleDC(hdcScreen);
    ReleaseDC(nullptr, hdcScreen);
    if (!g_state.hdcGallery) return false;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = g_state.physWidth;
    bmi.bmiHeader.biHeight = -g_state.physHeight;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    g_state.hbmGallery = CreateDIBSection(g_state.hdcGallery, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!g_state.hbmGallery) {
        DiscardDeviceResources();
        return false;
    }

    g_state.oldGalleryObj = SelectObject(g_state.hdcGallery, g_state.hbmGallery);
    g_state.dibWidth = g_state.physWidth;
    g_state.dibHeight = g_state.physHeight;

    float dpi = 96.0f * g_state.dpiScale;
    D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
        dpi, dpi);

    HRESULT hr = g_state.d2dFactory->CreateDCRenderTarget(&rtProps, &g_state.renderTarget);
    if (FAILED(hr) || !g_state.renderTarget) {
        DiscardDeviceResources();
        return false;
    }

    RECT bindRect{0, 0, g_state.physWidth, g_state.physHeight};
    g_state.renderTarget->BindDC(g_state.hdcGallery, &bindRect);
    g_state.renderTarget->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

    g_state.renderTarget->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f), &g_state.brushGlow);
    g_state.renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.12f, 0.12f, 0.14f, 0.65f), &g_state.brushCardBg);

    return true;
}

static void WarmupThumbnails() {
    if (!EnsureGallerySurface()) return;
    int itemCount = static_cast<int>(g_state.items.size());
    if (itemCount <= 0) return;

    UINT physThumbW = static_cast<UINT>(std::ceil(static_cast<float>(g_state.activeSettings.thumbnailWidth) * g_state.dpiScale));
    UINT physThumbH = static_cast<UINT>(std::ceil(static_cast<float>(g_state.activeSettings.thumbnailHeight) * g_state.dpiScale));

    int preloadRadius = std::min(itemCount, 8);
    for (int offset = -preloadRadius; offset <= preloadRadius; ++offset) {
        int idx = WrapIndex(g_state.virtualSelectedSlot + offset, itemCount);
        if (idx >= 0) {
            auto& item = g_state.items[static_cast<size_t>(idx)];
            if (!item.brush && !item.loadFailed) {
                if (!LoadCroppedThumbnail(item, physThumbW, physThumbH)) {
                    item.loadFailed = true;
                }
            }
        }
    }
}

static void DrawSoftWhiteHaze(const D2D1_RECT_F& cardRect, float radius, float intensity) {
    if (!g_state.brushGlow || intensity <= 0.002f) return;

    struct HazeRing {
        float expand;
        float opacity;
    };
    static constexpr HazeRing rings[] = {
        {20.0f, 0.014f},
        {17.0f, 0.024f},
        {14.0f, 0.038f},
        {11.5f, 0.056f},
        {9.0f,  0.080f},
        {7.0f,  0.110f},
        {5.2f,  0.145f},
        {3.6f,  0.190f},
        {2.2f,  0.245f},
        {1.0f,  0.310f}
    };

    float spreadScale = 0.85f + 0.25f * std::min(1.5f, intensity);
    for (const auto& ring : rings) {
        float exp = ring.expand * spreadScale;
        D2D1_ROUNDED_RECT r = D2D1::RoundedRect(
            D2D1::RectF(
                cardRect.left - exp,
                cardRect.top - exp,
                cardRect.right + exp,
                cardRect.bottom + exp),
            radius + exp * 0.55f,
            radius + exp * 0.55f);
        g_state.brushGlow->SetOpacity(std::min(1.0f, ring.opacity * intensity));
        g_state.renderTarget->FillRoundedRectangle(r, g_state.brushGlow);
    }
    g_state.brushGlow->SetOpacity(1.0f);
}

static void RenderAndPresentGallery() {
    if (!g_state.galleryVisible || !g_state.hwndGallery) return;
    if (!EnsureGallerySurface()) return;

    float viewW = g_state.viewDipW;
    float viewH = g_state.viewDipH;

    int thumbW = g_state.activeSettings.thumbnailWidth;
    int thumbH = g_state.activeSettings.thumbnailHeight;
    float radius = static_cast<float>(g_state.activeSettings.cornerRadius);
    float stride = static_cast<float>(thumbW + kThumbnailGap);
    float skewMargin = std::ceil(std::fabs(std::tan(kSkewAngleDeg * kDegToRad)) * (static_cast<float>(thumbH) * 0.5f));

    float oc = std::clamp(g_state.openCloseProgress, 0.0f, 1.0f);
    float ocInv = 1.0f - oc;
    float ocEased = 1.0f - (ocInv * ocInv * ocInv);
    float overallScale = 0.94f + 0.06f * ocEased;
    float slideY = (1.0f - ocEased) * kSlideDistanceDip;

    D2D1_POINT_2F viewCenter{viewW * 0.5f, viewH * 0.5f};
    D2D1::Matrix3x2F globalTransform =
        D2D1::Matrix3x2F::Scale(overallScale, overallScale, viewCenter) *
        D2D1::Matrix3x2F::Translation(0.0f, slideY);

    g_state.renderTarget->BeginDraw();
    g_state.renderTarget->SetTransform(D2D1::Matrix3x2F::Identity());
    g_state.renderTarget->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));

    int itemCount = static_cast<int>(g_state.items.size());
    if (itemCount == 0) {
        g_state.renderTarget->SetTransform(globalTransform);
        D2D1_ROUNDED_RECT emptyRect = D2D1::RoundedRect(
            D2D1::RectF(
                g_state.effectivePadX,
                static_cast<float>(kGalleryPaddingY),
                viewW - g_state.effectivePadX,
                viewH - static_cast<float>(kGalleryPaddingY)),
            radius, radius);
        if (g_state.brushCardBg) {
            g_state.renderTarget->FillRoundedRectangle(emptyRect, g_state.brushCardBg);
        }
    } else {
        int minSlot = static_cast<int>(std::floor((g_state.scrollOffset - g_state.effectivePadX - skewMargin) / stride)) - 1;
        int maxSlot = static_cast<int>(std::ceil((g_state.scrollOffset + viewW - g_state.effectivePadX + skewMargin) / stride)) + 1;

        UINT physThumbW = static_cast<UINT>(std::ceil(static_cast<float>(thumbW) * g_state.dpiScale));
        UINT physThumbH = static_cast<UINT>(std::ceil(static_cast<float>(thumbH) * g_state.dpiScale));

        for (int pass = 0; pass < 2; ++pass) {
            for (int slot = minSlot; slot <= maxSlot; ++slot) {
                float cardX = g_state.effectivePadX + static_cast<float>(slot) * stride - g_state.scrollOffset;
                float cardY = static_cast<float>(kGalleryPaddingY);
                float cardRight = cardX + static_cast<float>(thumbW);
                float cardBottom = cardY + static_cast<float>(thumbH);

                if (cardRight + skewMargin < 0.0f || cardX - skewMargin > viewW) {
                    continue;
                }

                float cardCenterX = cardX + static_cast<float>(thumbW) * 0.5f;
                float distRatio = std::fabs(cardCenterX - viewW * 0.5f) / stride;
                float centerWeight = std::clamp(1.0f - distRatio, 0.0f, 1.0f);
                float smoothFocus = centerWeight * centerWeight * (3.0f - 2.0f * centerWeight);

                bool isFocusedPass = (smoothFocus > 0.35f);
                if ((pass == 0 && isFocusedPass) || (pass == 1 && !isFocusedPass)) {
                    continue;
                }

                int idx = WrapIndex(slot, itemCount);
                auto& item = g_state.items[static_cast<size_t>(idx)];

                if (!item.brush && !item.loadFailed) {
                    if (!LoadCroppedThumbnail(item, physThumbW, physThumbH)) {
                        item.loadFailed = true;
                    }
                }

                D2D1_POINT_2F center{cardCenterX, cardY + static_cast<float>(thumbH) * 0.5f};
                D2D1::Matrix3x2F cardTransform = D2D1::Matrix3x2F::Skew(kSkewAngleDeg, 0.0f, center);

                float cardScale = 1.0f + smoothFocus * (0.024f + 0.030f * g_state.displayGlowCharge);
                if (cardScale > 1.0005f) {
                    cardTransform = D2D1::Matrix3x2F::Scale(cardScale, cardScale, center) * cardTransform;
                }

                g_state.renderTarget->SetTransform(cardTransform * globalTransform);

                D2D1_RECT_F cardRect = D2D1::RectF(cardX, cardY, cardRight, cardBottom);
                D2D1_ROUNDED_RECT roundedCard = D2D1::RoundedRect(cardRect, radius, radius);

                if (smoothFocus > 0.01f) {
                    float hazeIntensity = smoothFocus * (0.42f + 1.05f * g_state.displayGlowCharge);
                    DrawSoftWhiteHaze(cardRect, radius, hazeIntensity);
                }

                if (item.brush) {
                    item.brush->SetTransform(D2D1::Matrix3x2F::Translation(cardX, cardY));
                    g_state.renderTarget->FillRoundedRectangle(roundedCard, item.brush);
                } else if (g_state.brushCardBg) {
                    g_state.renderTarget->FillRoundedRectangle(roundedCard, g_state.brushCardBg);
                }
            }
        }
    }

    g_state.renderTarget->SetTransform(D2D1::Matrix3x2F::Identity());
    HRESULT hr = g_state.renderTarget->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        DiscardDeviceResources();
        return;
    }

    HDC hdcScreen = GetDC(nullptr);
    POINT ptPos{g_state.basePosX, g_state.basePosY};
    SIZE szWnd{g_state.physWidth, g_state.physHeight};
    POINT ptSrc{0, 0};
    BLENDFUNCTION blend{};
    blend.BlendOp = AC_SRC_OVER;
    blend.SourceConstantAlpha = static_cast<BYTE>(std::clamp(static_cast<int>(std::round(ocEased * 255.0f)), 0, 255));
    blend.AlphaFormat = AC_SRC_ALPHA;

    UpdateLayeredWindow(
        g_state.hwndGallery, hdcScreen, &ptPos, &szWnd,
        g_state.hdcGallery, &ptSrc, 0, &blend, ULW_ALPHA);
    ReleaseDC(nullptr, hdcScreen);
}

static void ResetInactivityTimer() {
    if (g_state.galleryVisible && !g_state.galleryClosing && g_state.hwndGallery && !g_state.closeAfterTransition) {
        SetTimer(g_state.hwndGallery, ID_INACTIVITY_TIMER, kInactivityTimeoutMs, nullptr);
    }
}

static void CommitSelectedWallpaper(POINT originPt) {
    if (g_state.items.empty()) return;
    int idx = WrapIndex(g_state.virtualSelectedSlot, static_cast<int>(g_state.items.size()));
    if (idx < 0) return;

    g_state.pendingCommit = false;
    KillTimer(g_state.hwndGallery, ID_COMMIT_TIMER);
    KillTimer(g_state.hwndGallery, ID_INACTIVITY_TIMER);

    g_state.selectedIndex = idx;
    g_state.currentWallpaperIndex = idx;
    std::wstring chosenPath = g_state.items[static_cast<size_t>(idx)].path;

    g_state.closeAfterTransition = true;
    QueryPerformanceFrequency(&g_state.animFreq);
    QueryPerformanceCounter(&g_state.animLastTime);
    SetTimer(g_state.hwndGallery, ID_RENDER_TIMER, 8, nullptr);
    RenderAndPresentGallery();
    ApplyWallpaperWithTransition(chosenPath, originPt, true);
}

static float ComputeCenteredScrollForSlot(int slot) {
    float stride = static_cast<float>(g_state.activeSettings.thumbnailWidth + kThumbnailGap);
    float thumbW = static_cast<float>(g_state.activeSettings.thumbnailWidth);
    float cardCenter = g_state.effectivePadX + static_cast<float>(slot) * stride + thumbW * 0.5f;
    return cardCenter - g_state.viewDipW * 0.5f;
}

static void ShowGalleryWindow(bool advanceNext) {
    if (!g_state.hwndGallery) return;

    if (g_state.closeAfterTransition) {
        g_state.closeAfterTransition = false;
        CleanupTransition();
    }

    bool wasHidden = !g_state.galleryVisible;

    if (wasHidden) {
        {
            std::lock_guard<std::mutex> lock(g_settingsMutex);
            g_state.activeSettings = g_settings;
        }
        if (!g_state.directoryScanned) {
            ScanWallpaperDirectory();
        }
    }

    int itemCount = static_cast<int>(g_state.items.size());
    int visibleCards = std::clamp(itemCount, 1, kVisibleCardsCap);
    int thumbW = g_state.activeSettings.thumbnailWidth;
    int thumbH = g_state.activeSettings.thumbnailHeight;

    float skewExtra = std::ceil(std::fabs(std::tan(kSkewAngleDeg * kDegToRad)) * (static_cast<float>(thumbH) * 0.5f));
    g_state.effectivePadX = static_cast<float>(kGalleryPaddingX) + skewExtra;

    g_state.viewDipW = g_state.effectivePadX * 2.0f + static_cast<float>(visibleCards * thumbW + std::max(0, visibleCards - 1) * kThumbnailGap);
    g_state.viewDipH = static_cast<float>(kGalleryPaddingY * 2 + thumbH);

    POINT cursorPt{};
    GetCursorPos(&cursorPt);
    HMONITOR hMon = MonitorFromPoint(cursorPt, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(MONITORINFO)};
    GetMonitorInfoW(hMon, &mi);

    if (wasHidden) {
        g_state.dpiScale = GetWindowDpiScale(g_state.hwndGallery);
        g_state.physWidth = static_cast<int>(std::ceil(g_state.viewDipW * g_state.dpiScale));
        g_state.physHeight = static_cast<int>(std::ceil(g_state.viewDipH * g_state.dpiScale));

        int monW = mi.rcMonitor.right - mi.rcMonitor.left;
        int monH = mi.rcMonitor.bottom - mi.rcMonitor.top;
        g_state.basePosX = mi.rcMonitor.left + (monW - g_state.physWidth) / 2;
        g_state.basePosY = mi.rcMonitor.top + (monH - g_state.physHeight) / 2;

        g_state.virtualSelectedSlot = (g_state.currentWallpaperIndex >= 0) ? g_state.currentWallpaperIndex : 0;
        g_state.selectedIndex = WrapIndex(g_state.virtualSelectedSlot, itemCount);

        float initialScroll = ComputeCenteredScrollForSlot(g_state.virtualSelectedSlot);
        g_state.scrollOffset = initialScroll;
        g_state.targetScrollOffset = initialScroll;
        g_state.scrollVelocity = 0.0f;
        g_state.scrollAnimating = false;
        g_state.displayGlowCharge = 0.0f;
        g_state.openCloseProgress = 0.08f;
        g_state.galleryClosing = false;
        g_state.galleryVisible = true;

        WarmupThumbnails();

        if (advanceNext && itemCount > 0) {
            g_state.virtualSelectedSlot += 1;
            g_state.selectedIndex = WrapIndex(g_state.virtualSelectedSlot, itemCount);
            g_state.targetScrollOffset = ComputeCenteredScrollForSlot(g_state.virtualSelectedSlot);
            g_state.scrollAnimating = true;
            g_state.pendingCommit = true;
            QueryPerformanceCounter(&g_state.commitStartTime);
        } else {
            g_state.pendingCommit = false;
        }

        RenderAndPresentGallery();

        SetWindowPos(
            g_state.hwndGallery, HWND_TOPMOST,
            g_state.basePosX, g_state.basePosY, g_state.physWidth, g_state.physHeight,
            SWP_SHOWWINDOW | SWP_NOACTIVATE);
    } else {
        g_state.galleryClosing = false;
        if (advanceNext && itemCount > 0) {
            g_state.virtualSelectedSlot += 1;
            g_state.selectedIndex = WrapIndex(g_state.virtualSelectedSlot, itemCount);
            g_state.pendingCommit = true;
            QueryPerformanceCounter(&g_state.commitStartTime);
            g_state.targetScrollOffset = ComputeCenteredScrollForSlot(g_state.virtualSelectedSlot);
            g_state.scrollAnimating = true;
            WarmupThumbnails();
        }
    }

    QueryPerformanceFrequency(&g_state.animFreq);
    QueryPerformanceCounter(&g_state.animLastTime);
    SetTimer(g_state.hwndGallery, ID_RENDER_TIMER, 8, nullptr);

    if (g_state.pendingCommit && itemCount > 0) {
        SetTimer(g_state.hwndGallery, ID_COMMIT_TIMER, kCommitDelayMs, nullptr);
    }

    ResetInactivityTimer();
}

static void ToggleGalleryWindow() {
    if (g_state.galleryVisible && !g_state.galleryClosing) {
        BeginCloseGalleryWindow();
    } else {
        ShowGalleryWindow(false);
    }
}

static void CycleNextWallpaper() {
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_state.activeSettings = g_settings;
    }

    if (g_state.galleryVisible) {
        FinishHideGalleryWindow();
    }

    if (!g_state.directoryScanned) {
        ScanWallpaperDirectory();
    }
    if (g_state.items.empty()) return;

    int nextIndex = WrapIndex(g_state.currentWallpaperIndex + 1, static_cast<int>(g_state.items.size()));
    g_state.currentWallpaperIndex = nextIndex;
    g_state.selectedIndex = nextIndex;
    std::wstring nextPath = g_state.items[static_cast<size_t>(nextIndex)].path;

    POINT pt{};
    if (!GetCursorPos(&pt)) {
        pt.x = GetSystemMetrics(SM_CXSCREEN) / 2;
        pt.y = GetSystemMetrics(SM_CYSCREEN) / 2;
    }

    ApplyWallpaperWithTransition(nextPath, pt, false);
}

static void StepGalleryAnimations(HWND hwnd) {
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    float dtMs = static_cast<float>(now.QuadPart - g_state.animLastTime.QuadPart) * 1000.0f / static_cast<float>(g_state.animFreq.QuadPart);
    g_state.animLastTime = now;
    dtMs = std::clamp(dtMs, 0.5f, 40.0f);
    float dtSec = dtMs * 0.001f;

    bool keepRunning = false;

    if (g_state.galleryClosing) {
        g_state.openCloseProgress = std::max(0.0f, g_state.openCloseProgress - dtMs / kCloseAnimDurationMs);
        if (g_state.openCloseProgress <= 0.0f) {
            FinishHideGalleryWindow();
            return;
        }
        keepRunning = true;
    } else if (g_state.openCloseProgress < 1.0f) {
        g_state.openCloseProgress = std::min(1.0f, g_state.openCloseProgress + dtMs / kOpenAnimDurationMs);
        if (g_state.openCloseProgress < 1.0f) {
            keepRunning = true;
        }
    }

    if (g_state.scrollAnimating) {
        constexpr float omega = 24.0f;
        float x = g_state.scrollOffset - g_state.targetScrollOffset;
        float expTerm = std::exp(-omega * dtSec);
        float temp = (g_state.scrollVelocity + omega * x) * dtSec;
        g_state.scrollOffset = g_state.targetScrollOffset + (x + temp) * expTerm;
        g_state.scrollVelocity = (g_state.scrollVelocity - omega * temp) * expTerm;

        if (std::fabs(g_state.targetScrollOffset - g_state.scrollOffset) < 0.15f &&
            std::fabs(g_state.scrollVelocity) < 2.0f) {
            g_state.scrollOffset = g_state.targetScrollOffset;
            g_state.scrollVelocity = 0.0f;
            g_state.scrollAnimating = false;
        } else {
            keepRunning = true;
        }
    }

    float targetCharge = 0.0f;
    if (g_state.closeAfterTransition) {
        targetCharge = 1.0f;
    } else if (g_state.pendingCommit) {
        double elapsedMs = static_cast<double>(now.QuadPart - g_state.commitStartTime.QuadPart) * 1000.0 / static_cast<double>(g_state.animFreq.QuadPart);
        float t = static_cast<float>(std::clamp(elapsedMs / static_cast<double>(kCommitDelayMs), 0.0, 1.0));
        targetCharge = t * (2.0f - t);
        keepRunning = true;
    }

    float chargeDiff = targetCharge - g_state.displayGlowCharge;
    if (std::fabs(chargeDiff) > 0.002f) {
        float rate = (targetCharge >= g_state.displayGlowCharge) ? 0.016f : 0.022f;
        g_state.displayGlowCharge += chargeDiff * (1.0f - std::exp(-dtMs * rate));
        keepRunning = true;
    } else {
        g_state.displayGlowCharge = targetCharge;
    }

    RenderAndPresentGallery();

    if (!keepRunning) {
        KillTimer(hwnd, ID_RENDER_TIMER);
    }
}

static LRESULT CALLBACK GalleryWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;

        case WM_NCHITTEST:
            return HTTRANSPARENT;

        case WM_TIMER: {
            if (wParam == ID_RENDER_TIMER) {
                StepGalleryAnimations(hwnd);
            } else if (wParam == ID_COMMIT_TIMER) {
                KillTimer(hwnd, ID_COMMIT_TIMER);
                if (g_state.pendingCommit && !g_state.items.empty() && !g_state.galleryClosing) {
                    POINT originPt{
                        g_state.basePosX + g_state.physWidth / 2,
                        g_state.basePosY + g_state.physHeight / 2
                    };
                    CommitSelectedWallpaper(originPt);
                }
            } else if (wParam == ID_INACTIVITY_TIMER) {
                if (!g_state.closeAfterTransition) {
                    BeginCloseGalleryWindow();
                }
            }
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void RegisterOrUpdateHotkey(HWND hwnd) {
    if (g_state.hotkeyRegistered) {
        UnregisterHotKey(hwnd, ID_HOTKEY);
        g_state.hotkeyRegistered = false;
    }

    ModSettings current;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        current = g_settings;
    }

    UINT mods = 0, vk = 0;
    if (ParseHotkeyString(current.hotkey, &mods, &vk)) {
        if (RegisterHotKey(hwnd, ID_HOTKEY, mods, vk)) {
            g_state.hotkeyRegistered = true;
        }
    }
}

static void RegisterTrayIcon(HWND hwnd) {
    if (g_state.trayRegistered) return;
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(NOTIFYICONDATAW);
    nid.hWnd = hwnd;
    nid.uID = ID_TRAY_ICON;
    nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    nid.uCallbackMessage = WM_TRAYICON;
    nid.hIcon = g_state.hTrayIcon;
    wcsncpy_s(nid.szTip, L"YASB Wallpaper Gallery (Left: Gallery, Right: Next)", _TRUNCATE);

    if (Shell_NotifyIconW(NIM_ADD, &nid)) {
        g_state.trayRegistered = true;
    }
}

static void RemoveTrayIcon(HWND hwnd) {
    if (!g_state.trayRegistered) return;
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(NOTIFYICONDATAW);
    nid.hWnd = hwnd;
    nid.uID = ID_TRAY_ICON;
    Shell_NotifyIconW(NIM_DELETE, &nid);
    g_state.trayRegistered = false;
}

static LRESULT CALLBACK MessageWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static UINT s_taskbarCreatedMsg = 0;
    if (msg == WM_CREATE) {
        s_taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");
        return 0;
    }

    if (s_taskbarCreatedMsg != 0 && msg == s_taskbarCreatedMsg) {
        g_state.trayRegistered = false;
        RegisterTrayIcon(hwnd);
        return 0;
    }

    switch (msg) {
        case WM_TRAYICON: {
            UINT mouseMsg = LOWORD(lParam);
            if (mouseMsg == WM_LBUTTONUP) {
                ToggleGalleryWindow();
            } else if (mouseMsg == WM_RBUTTONUP || mouseMsg == WM_CONTEXTMENU) {
                CycleNextWallpaper();
            }
            return 0;
        }

        case WM_HOTKEY: {
            if (wParam == ID_HOTKEY) {
                ShowGalleryWindow(true);
            }
            return 0;
        }

        case WM_WALLPAPER_APPLIED: {
            UINT tid = static_cast<UINT>(wParam);
            IWICBitmap* decoded = reinterpret_cast<IWICBitmap*>(lParam);
            auto& tr = g_state.transition;
            if (tr.active && !tr.animating && tr.id == tid && tr.overlayTarget && decoded) {
                if (SUCCEEDED(tr.overlayTarget->CreateBitmapFromWicBitmap(decoded, nullptr, &tr.newBmp)) && tr.newBmp) {
                    D2D1_BITMAP_BRUSH_PROPERTIES brushProps = D2D1::BitmapBrushProperties(
                        D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
                    tr.overlayTarget->CreateBitmapBrush(tr.newBmp, brushProps, &tr.newBrush);
                }
                SafeRelease(&decoded);
                tr.animating = true;
                QueryPerformanceFrequency(&tr.freq);
                QueryPerformanceCounter(&tr.startTime);
                StepTransition();
                if (tr.active) {
                    SetTimer(hwnd, ID_TRANSITION_TIMER, 8, nullptr);
                }
            } else {
                SafeRelease(&decoded);
                if (tr.active && tr.id == tid) {
                    CleanupTransition();
                }
            }
            return 0;
        }

        case WM_TIMER: {
            if (wParam == ID_TRANSITION_TIMER) {
                StepTransition();
                return 0;
            }
            break;
        }

        case WM_MOD_RELOAD_SETTINGS: {
            RegisterOrUpdateHotkey(hwnd);
            g_state.directoryScanned = false;
            DiscardDeviceResources();
            if (g_state.galleryVisible) {
                FinishHideGalleryWindow();
                ShowGalleryWindow(false);
            }
            return 0;
        }

        case WM_MOD_QUIT:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void WorkerThreadProc(std::promise<bool> started) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    g_state.hInstance = GetModuleHandleW(nullptr);

    D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &g_state.d2dFactory);
    CoCreateInstance(
        CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&g_state.wicFactory));

    WNDCLASSEXW wcMsg{};
    wcMsg.cbSize = sizeof(WNDCLASSEXW);
    wcMsg.lpfnWndProc = MessageWndProc;
    wcMsg.hInstance = g_state.hInstance;
    wcMsg.lpszClassName = L"YASBWallpaperMsgClass";
    RegisterClassExW(&wcMsg);

    WNDCLASSEXW wcGal{};
    wcGal.cbSize = sizeof(WNDCLASSEXW);
    wcGal.style = CS_HREDRAW | CS_VREDRAW;
    wcGal.lpfnWndProc = GalleryWndProc;
    wcGal.hInstance = g_state.hInstance;
    wcGal.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcGal.lpszClassName = L"YASBWallpaperGalleryClass";
    RegisterClassExW(&wcGal);

    WNDCLASSEXW wcOvr{};
    wcOvr.cbSize = sizeof(WNDCLASSEXW);
    wcOvr.lpfnWndProc = OverlayWndProc;
    wcOvr.hInstance = g_state.hInstance;
    wcOvr.lpszClassName = L"YASBWallpaperOverlayClass";
    RegisterClassExW(&wcOvr);

    g_state.hTrayIcon = CreateTraySwatchIcon();

    g_state.hwndMessage = CreateWindowExW(
        0, L"YASBWallpaperMsgClass", L"YASBWallpaperWorker",
        WS_OVERLAPPED, 0, 0, 0, 0,
        nullptr, nullptr, g_state.hInstance, nullptr);
    g_messageHwnd.store(g_state.hwndMessage);

    g_state.hwndGallery = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
        L"YASBWallpaperGalleryClass", L"",
        WS_POPUP, 0, 0, 100, 100,
        nullptr, nullptr, g_state.hInstance, nullptr);

    const bool initialized = g_state.hwndMessage && g_state.hwndGallery &&
                             g_state.d2dFactory && g_state.wicFactory;
    if (initialized) {
        RegisterTrayIcon(g_state.hwndMessage);
        RegisterOrUpdateHotkey(g_state.hwndMessage);
    }
    started.set_value(initialized);

    UINT_PTR retryTimer = initialized ? SetTimer(nullptr, 0, 3000, nullptr) : 0;

    MSG msg{};
    while (initialized && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.hwnd == nullptr && msg.message == WM_TIMER && msg.wParam == retryTimer) {
            if (!g_state.trayRegistered && g_state.hwndMessage) {
                RegisterTrayIcon(g_state.hwndMessage);
            } else if (g_state.trayRegistered) {
                KillTimer(nullptr, retryTimer);
                retryTimer = 0;
            }
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (retryTimer != 0) {
        KillTimer(nullptr, retryTimer);
    }

    g_messageHwnd.store(nullptr);
    g_state.closeAfterTransition = false;
    CleanupTransition();
    FinishHideGalleryWindow();
    DiscardDeviceResources();
    if (g_state.hwndMessage) {
        if (g_state.hotkeyRegistered) {
            UnregisterHotKey(g_state.hwndMessage, ID_HOTKEY);
            g_state.hotkeyRegistered = false;
        }
        RemoveTrayIcon(g_state.hwndMessage);
        while (PeekMessageW(&msg, g_state.hwndMessage, WM_WALLPAPER_APPLIED,
                            WM_WALLPAPER_APPLIED, PM_REMOVE)) {
            auto* bitmap = reinterpret_cast<IWICBitmap*>(msg.lParam);
            SafeRelease(&bitmap);
        }
    }
    if (g_state.hwndGallery) {
        DestroyWindow(g_state.hwndGallery);
        g_state.hwndGallery = nullptr;
    }
    if (g_state.hwndMessage) {
        DestroyWindow(g_state.hwndMessage);
        g_state.hwndMessage = nullptr;
    }
    g_state.items.clear();
    g_state.items.shrink_to_fit();

    if (g_state.hTrayIcon) {
        DestroyIcon(g_state.hTrayIcon);
        g_state.hTrayIcon = nullptr;
    }

    SafeRelease(&g_state.wicFactory);
    SafeRelease(&g_state.d2dFactory);

    UnregisterClassW(L"YASBWallpaperOverlayClass", g_state.hInstance);
    UnregisterClassW(L"YASBWallpaperGalleryClass", g_state.hInstance);
    UnregisterClassW(L"YASBWallpaperMsgClass", g_state.hInstance);

    CoUninitialize();
}

BOOL WhTool_ModInit() {
    {
        std::lock_guard lock(g_settingsMutex);
        g_settings = ReadSettingsFromWindhawk();
    }
    std::promise<bool> started;
    auto ready = started.get_future();
    g_workerThread.emplace(WorkerThreadProc, std::move(started));
    if (!ready.get()) {
        g_workerThread->join();
        g_workerThread.reset();
        return FALSE;
    }
    {
        std::lock_guard lock(g_applyMutex);
        g_applyStopping = false;
    }
    g_applyThread.emplace(WallpaperApplyThreadProc);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = ReadSettingsFromWindhawk();
    }
    HWND hwnd = g_messageHwnd.load();
    if (hwnd) {
        PostMessageW(hwnd, WM_MOD_RELOAD_SETTINGS, 0, 0);
    }
}

void WhTool_ModUninit() {
    {
        std::lock_guard lock(g_applyMutex);
        g_applyStopping = true;
        g_pendingWallpaper.reset();
    }
    g_applyChanged.notify_one();
    g_applyThread->join();
    g_applyThread.reset();

    if (HWND hwnd = g_messageHwnd.load()) {
        PostMessageW(hwnd, WM_MOD_QUIT, 0, 0);
    }
    g_workerThread->join();
    g_workerThread.reset();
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
