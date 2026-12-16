// ==WindhawkMod==
// @id              tray-icon-smooth
// @name            Smooth Tray Icons
// @name:pt         Ícones da Bandeja Suaves
// @description     Fixes jagged tray icons by downscaling oversized icons with a high-quality filter (Lanczos 3 / Lanczos 2 / Mitchell / Area)
// @description:pt  Corrige ícones serrilhados na bandeja reduzindo ícones grandes com filtro de alta qualidade (Lanczos 3 / Lanczos 2 / Mitchell / Area)
// @version         1.0.0
// @author          frankinyu_SKETCH
// @github          https://github.com/franKinyuSKETCH
// @include         explorer.exe
// @compilerOptions -lcomctl32 -lgdi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Smooth Tray Icons

Many apps hand the notification area (system tray) an icon that is bigger than
the tray slot, such as a 32x32 icon for a 16x16 or 20x20 slot. Windows then
shrinks it with a basic filter, and the icon looks jagged.

This mod runs only in `explorer.exe`. When an app adds or updates a tray icon,
the request reaches the taskbar window, and the mod resizes the icon to the
exact tray size for the current DPI with a high-quality filter before the
taskbar uses it. Apps themselves are never injected.

![Before and after, zoomed in](https://raw.githubusercontent.com/franKinyuSKETCH/windhawk-mod-images/main/tray-icon-smooth/before-after.png)

## Features

* **High-quality downscaling:** Lanczos 3 (default), Lanczos 2,
  Mitchell-Netravali or Area, done in premultiplied alpha so transparent edges
  don't get dark halos.
* **Only touches icons that need it:** icons that already match the tray size
  are passed through unchanged. Icons smaller than the tray are also left
  alone, since upscaling can't add detail.
* **Works with animated and dynamic icons:** results are cached by a hash of
  the icon's pixels, so icons that change often (syncing, unread counters) are
  only resized once per frame.

## Notes

* The taskbar keeps its own copy of each icon, and apps send their icon only
  when they start or when it changes. So after enabling the mod, changing the
  filter, changing the display scale or disabling the mod, existing icons
  update only when their app sends the icon again. Restarting Explorer (or
  signing out) makes every app add its icons again.
* The tray size is read from the taskbar's DPI (16x16 at 100%, 20x20 at 125%,
  24x24 at 150%, 32x32 at 200%). If another mod or theme makes tray icons
  larger than that, this mod's result is scaled back up by the taskbar and
  looks blurrier, so it's best not to combine them.
* With **Debug logging** enabled (in the mod's **Advanced** tab), each unique
  icon is logged once with its app, sizes and DPI.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- filter: lanczos3
  $name: Resize filter
  $description: Filter used to shrink icons that are bigger than the tray size
  $options:
  - lanczos3: Lanczos 3 (sharpest)
  - lanczos2: Lanczos 2 (sharp, less ringing at 16x16)
  - mitchell: Mitchell-Netravali (smooth, clean bicubic)
  - area: Box / Area (good for exact 2x, such as 32x32 to 16x16)
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <windhawk_utils.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <list>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

constexpr float kPi = 3.14159265358979323846f;
constexpr size_t kMaxCacheEntries = 256;
constexpr size_t kMaxLoggedHashes = 1024;

enum class FilterType {
    Lanczos3,
    Lanczos2,
    Mitchell,
    Area,
};

std::mutex g_mutex;
FilterType g_filter = FilterType::Lanczos3;

using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
using GetSystemMetricsForDpi_t = int(WINAPI*)(int, UINT);

GetDpiForWindow_t pGetDpiForWindow = nullptr;
GetSystemMetricsForDpi_t pGetSystemMetricsForDpi = nullptr;

// ==================== CACHE ====================

// LRU cache of resized pixels, so animated icons aren't resized again for
// every frame. Only pixels are cached: an icon handle is created for each
// message and destroyed once the taskbar has made its own copy.
struct CacheKey {
    uint64_t hash;
    int dstW;
    int dstH;
    int filter;

    bool operator==(const CacheKey& o) const {
        return hash == o.hash && dstW == o.dstW && dstH == o.dstH &&
               filter == o.filter;
    }
};

struct CacheKeyHash {
    size_t operator()(const CacheKey& k) const {
        uint64_t h = k.hash;
        h ^= static_cast<uint64_t>(k.dstW) * 0x9E3779B97F4A7C15ULL;
        h ^= static_cast<uint64_t>(k.dstH) * 0xBF58476D1CE4E5B9ULL;
        h ^= static_cast<uint64_t>(k.filter) * 0x94D049BB133111EBULL;
        return static_cast<size_t>(h);
    }
};

struct CacheEntry {
    CacheKey key;
    std::vector<uint8_t> pixels;
};

std::list<CacheEntry> g_lruList;
std::unordered_map<CacheKey, std::list<CacheEntry>::iterator, CacheKeyHash> g_lruMap;
std::unordered_set<uint64_t> g_loggedHashes;

void ClearCacheLocked() {
    g_lruList.clear();
    g_lruMap.clear();
    g_loggedHashes.clear();
}

bool LookupCacheLocked(const CacheKey& key, std::vector<uint8_t>& out) {
    auto it = g_lruMap.find(key);
    if (it == g_lruMap.end()) {
        return false;
    }
    g_lruList.splice(g_lruList.begin(), g_lruList, it->second);
    out = it->second->pixels;
    return true;
}

void InsertCacheLocked(const CacheKey& key, const std::vector<uint8_t>& pixels) {
    auto it = g_lruMap.find(key);
    if (it != g_lruMap.end()) {
        it->second->pixels = pixels;
        g_lruList.splice(g_lruList.begin(), g_lruList, it->second);
        return;
    }

    if (g_lruList.size() >= kMaxCacheEntries) {
        g_lruMap.erase(g_lruList.back().key);
        g_lruList.pop_back();
    }

    g_lruList.push_front(CacheEntry{key, pixels});
    g_lruMap[key] = g_lruList.begin();
}

// Returns true the first time a hash is seen, so each icon is logged once.
bool ShouldLogLocked(uint64_t hash) {
    if (g_loggedHashes.count(hash)) {
        return false;
    }
    if (g_loggedHashes.size() >= kMaxLoggedHashes) {
        g_loggedHashes.clear();
    }
    g_loggedHashes.insert(hash);
    return true;
}

// ==================== SETTINGS ====================

void LoadSettings() {
    FilterType filter = FilterType::Lanczos3;

    PCWSTR filterStr = Wh_GetStringSetting(L"filter");
    if (wcscmp(filterStr, L"lanczos2") == 0) {
        filter = FilterType::Lanczos2;
    } else if (wcscmp(filterStr, L"mitchell") == 0) {
        filter = FilterType::Mitchell;
    } else if (wcscmp(filterStr, L"area") == 0) {
        filter = FilterType::Area;
    }
    Wh_FreeStringSetting(filterStr);

    std::lock_guard<std::mutex> lock(g_mutex);
    g_filter = filter;
    ClearCacheLocked();
}

// ==================== IMAGE EXTRACTION & HASH ====================

struct ImageBGRA {
    int width = 0;
    int height = 0;
    std::vector<uint8_t> pixels; // 4 bytes/pixel (B, G, R, A), top-down
    uint64_t hash = 0;
};

uint64_t HashPixels(const std::vector<uint8_t>& pixels) {
    uint64_t hash = 14695981039346656037ULL;
    for (uint8_t b : pixels) {
        hash ^= b;
        hash *= 1099511628211ULL;
    }
    return hash;
}

bool ExtractHIconBGRA(HICON hIcon, ImageBGRA& out) {
    if (!hIcon) return false;

    ICONINFO ii = {};
    if (!GetIconInfo(hIcon, &ii)) return false;

    bool ok = false;
    BITMAP bm = {};
    if (ii.hbmColor && GetObjectW(ii.hbmColor, sizeof(bm), &bm) > 0 &&
        bm.bmWidth > 0 && bm.bmHeight > 0 && bm.bmWidth <= 1024 && bm.bmHeight <= 1024) {
        HDC hdc = GetDC(nullptr);
        if (hdc) {
            BITMAPINFO bmi = {};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = bm.bmWidth;
            bmi.bmiHeader.biHeight = -bm.bmHeight; // top-down
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;

            out.width = bm.bmWidth;
            out.height = bm.bmHeight;
            out.pixels.resize(static_cast<size_t>(bm.bmWidth) * bm.bmHeight * 4);

            if (GetDIBits(hdc, ii.hbmColor, 0, bm.bmHeight, out.pixels.data(), &bmi, DIB_RGB_COLORS)) {
                bool hasAlpha = false;
                for (size_t i = 3; i < out.pixels.size(); i += 4) {
                    if (out.pixels[i] != 0) {
                        hasAlpha = true;
                        break;
                    }
                }

                // Legacy icon without a real alpha channel: build alpha from hbmMask
                if (!hasAlpha && ii.hbmMask) {
                    std::vector<uint8_t> maskPixels(static_cast<size_t>(bm.bmWidth) * bm.bmHeight * 4);
                    if (GetDIBits(hdc, ii.hbmMask, 0, bm.bmHeight, maskPixels.data(), &bmi, DIB_RGB_COLORS)) {
                        for (size_t i = 0; i < out.pixels.size(); i += 4) {
                            // In the AND mask, 0 = opaque, 255 = transparent
                            out.pixels[i + 3] = (maskPixels[i] == 0) ? 255 : 0;
                        }
                    } else {
                        for (size_t i = 3; i < out.pixels.size(); i += 4) {
                            out.pixels[i] = 255;
                        }
                    }
                }

                out.hash = HashPixels(out.pixels);
                ok = true;
            }
            ReleaseDC(nullptr, hdc);
        }
    }

    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    return ok;
}

// ==================== RESAMPLING (PREMULTIPLIED ALPHA) ====================

float Sinc(float x) {
    if (std::fabs(x) < 1e-6f) return 1.0f;
    float px = kPi * x;
    return std::sin(px) / px;
}

float EvalKernel(float x, FilterType filter) {
    x = std::fabs(x);
    switch (filter) {
        case FilterType::Lanczos3:
            if (x >= 3.0f) return 0.0f;
            return Sinc(x) * Sinc(x / 3.0f);

        case FilterType::Lanczos2:
            if (x >= 2.0f) return 0.0f;
            return Sinc(x) * Sinc(x / 2.0f);

        case FilterType::Mitchell: {
            // Mitchell-Netravali (B = 1/3, C = 1/3)
            constexpr float B = 1.0f / 3.0f;
            constexpr float C = 1.0f / 3.0f;
            if (x < 1.0f) {
                return ((12.0f - 9.0f * B - 6.0f * C) * x * x * x +
                        (-18.0f + 12.0f * B + 6.0f * C) * x * x +
                        (6.0f - 2.0f * B)) / 6.0f;
            }
            if (x < 2.0f) {
                return ((-B - 6.0f * C) * x * x * x +
                        (6.0f * B + 30.0f * C) * x * x +
                        (-12.0f * B - 48.0f * C) * x +
                        (8.0f * B + 24.0f * C)) / 6.0f;
            }
            return 0.0f;
        }

        case FilterType::Area:
            return (x < 0.5f) ? 1.0f : 0.0f;
    }
    return 0.0f;
}

float KernelRadius(FilterType filter) {
    switch (filter) {
        case FilterType::Lanczos3: return 3.0f;
        case FilterType::Lanczos2: return 2.0f;
        case FilterType::Mitchell: return 2.0f;
        case FilterType::Area: return 0.5f;
    }
    return 3.0f;
}

struct Tap {
    int idx;
    float weight;
};

std::vector<std::vector<Tap>> BuildTaps(int srcLen, int dstLen, FilterType filter) {
    std::vector<std::vector<Tap>> allTaps(dstLen);
    float scale = static_cast<float>(srcLen) / static_cast<float>(dstLen);
    float filterScale = (scale > 1.0f) ? scale : 1.0f;
    float radius = KernelRadius(filter) * filterScale;

    for (int dst = 0; dst < dstLen; ++dst) {
        float center = (static_cast<float>(dst) + 0.5f) * scale - 0.5f;
        int left = static_cast<int>(std::floor(center - radius));
        int right = static_cast<int>(std::ceil(center + radius));

        std::vector<Tap> taps;
        taps.reserve(std::max(1, right - left + 1));
        float sum = 0.0f;

        for (int s = left; s <= right; ++s) {
            int clamped = std::clamp(s, 0, srcLen - 1);
            float dist = (static_cast<float>(s) - center) / filterScale;
            float w = EvalKernel(dist, filter);
            if (w != 0.0f) {
                taps.push_back(Tap{clamped, w});
                sum += w;
            }
        }

        if (std::fabs(sum) > 1e-6f) {
            for (auto& t : taps) {
                t.weight /= sum;
            }
        } else {
            int nearest = std::clamp(static_cast<int>(std::round(center)), 0, srcLen - 1);
            taps.clear();
            taps.push_back(Tap{nearest, 1.0f});
        }

        allTaps[dst] = std::move(taps);
    }
    return allTaps;
}

std::vector<uint8_t> ResampleBGRA(
    const ImageBGRA& src,
    int dstW,
    int dstH,
    FilterType filter
) {
    const int srcW = src.width;
    const int srcH = src.height;

    // 1. Convert to float with premultiplied alpha
    std::vector<float> premul(static_cast<size_t>(srcW) * srcH * 4);
    for (size_t i = 0; i < src.pixels.size(); i += 4) {
        float a = src.pixels[i + 3] / 255.0f;
        premul[i + 0] = (src.pixels[i + 0] / 255.0f) * a;
        premul[i + 1] = (src.pixels[i + 1] / 255.0f) * a;
        premul[i + 2] = (src.pixels[i + 2] / 255.0f) * a;
        premul[i + 3] = a;
    }

    // 2. Horizontal pass (srcW -> dstW)
    auto hTaps = BuildTaps(srcW, dstW, filter);
    std::vector<float> temp(static_cast<size_t>(dstW) * srcH * 4, 0.0f);

    for (int y = 0; y < srcH; ++y) {
        const float* srcRow = &premul[static_cast<size_t>(y) * srcW * 4];
        float* dstRow = &temp[static_cast<size_t>(y) * dstW * 4];
        for (int x = 0; x < dstW; ++x) {
            float b = 0.0f, g = 0.0f, r = 0.0f, a = 0.0f;
            for (const auto& t : hTaps[x]) {
                const float* p = &srcRow[static_cast<size_t>(t.idx) * 4];
                b += p[0] * t.weight;
                g += p[1] * t.weight;
                r += p[2] * t.weight;
                a += p[3] * t.weight;
            }
            dstRow[x * 4 + 0] = b;
            dstRow[x * 4 + 1] = g;
            dstRow[x * 4 + 2] = r;
            dstRow[x * 4 + 3] = a;
        }
    }

    // 3. Vertical pass (srcH -> dstH) + un-premultiply + clamp
    auto vTaps = BuildTaps(srcH, dstH, filter);
    std::vector<uint8_t> out(static_cast<size_t>(dstW) * dstH * 4);

    for (int y = 0; y < dstH; ++y) {
        uint8_t* outRow = &out[static_cast<size_t>(y) * dstW * 4];
        for (int x = 0; x < dstW; ++x) {
            float b = 0.0f, g = 0.0f, r = 0.0f, a = 0.0f;
            for (const auto& t : vTaps[y]) {
                const float* p = &temp[(static_cast<size_t>(t.idx) * dstW + x) * 4];
                b += p[0] * t.weight;
                g += p[1] * t.weight;
                r += p[2] * t.weight;
                a += p[3] * t.weight;
            }

            a = std::clamp(a, 0.0f, 1.0f);
            if (a > 1e-4f) {
                b = std::clamp(b / a, 0.0f, 1.0f);
                g = std::clamp(g / a, 0.0f, 1.0f);
                r = std::clamp(r / a, 0.0f, 1.0f);
            } else {
                b = g = r = 0.0f;
                a = 0.0f;
            }

            outRow[x * 4 + 0] = static_cast<uint8_t>(std::lround(b * 255.0f));
            outRow[x * 4 + 1] = static_cast<uint8_t>(std::lround(g * 255.0f));
            outRow[x * 4 + 2] = static_cast<uint8_t>(std::lround(r * 255.0f));
            outRow[x * 4 + 3] = static_cast<uint8_t>(std::lround(a * 255.0f));
        }
    }

    return out;
}

HICON CreateHIconFromBGRA(const std::vector<uint8_t>& pixels, int width, int height) {
    BITMAPV5HEADER bi = {};
    bi.bV5Size = sizeof(BITMAPV5HEADER);
    bi.bV5Width = width;
    bi.bV5Height = -height; // top-down
    bi.bV5Planes = 1;
    bi.bV5BitCount = 32;
    bi.bV5Compression = BI_BITFIELDS;
    bi.bV5RedMask = 0x00FF0000;
    bi.bV5GreenMask = 0x0000FF00;
    bi.bV5BlueMask = 0x000000FF;
    bi.bV5AlphaMask = 0xFF000000;

    void* bits = nullptr;
    HDC hdc = GetDC(nullptr);
    HBITMAP hColor = CreateDIBSection(
        hdc, reinterpret_cast<BITMAPINFO*>(&bi), DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, hdc);

    if (!hColor || !bits) {
        if (hColor) DeleteObject(hColor);
        return nullptr;
    }

    memcpy(bits, pixels.data(), static_cast<size_t>(width) * height * 4);

    // AND mask built from the alpha channel (bit set = transparent), for
    // consumers that draw the icon without its alpha channel, such as a Remote
    // Desktop session at a low color depth. Monochrome rows are WORD-aligned.
    const int maskStride = ((width + 15) / 16) * 2;
    std::vector<uint8_t> maskBits(static_cast<size_t>(maskStride) * height, 0);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            uint8_t alpha = pixels[(static_cast<size_t>(y) * width + x) * 4 + 3];
            if (alpha == 0) {
                maskBits[static_cast<size_t>(y) * maskStride + x / 8] |=
                    static_cast<uint8_t>(0x80 >> (x % 8));
            }
        }
    }

    HBITMAP hMask = CreateBitmap(width, height, 1, 1, maskBits.data());
    if (!hMask) {
        DeleteObject(hColor);
        return nullptr;
    }

    ICONINFO ii = {};
    ii.fIcon = TRUE;
    ii.hbmColor = hColor;
    ii.hbmMask = hMask;

    HICON hIcon = CreateIconIndirect(&ii);

    DeleteObject(hColor);
    DeleteObject(hMask);
    return hIcon;
}

// ==================== MAIN PROCESSING ====================

void GetTargetTraySize(HWND hTray, int& outW, int& outH, UINT& outDpi) {
    outDpi = 96;
    if (hTray && pGetDpiForWindow) {
        UINT d = pGetDpiForWindow(hTray);
        if (d > 0) outDpi = d;
    }
    outW = pGetSystemMetricsForDpi
        ? pGetSystemMetricsForDpi(SM_CXSMICON, outDpi)
        : GetSystemMetrics(SM_CXSMICON);
    outH = pGetSystemMetricsForDpi
        ? pGetSystemMetricsForDpi(SM_CYSMICON, outDpi)
        : GetSystemMetrics(SM_CYSMICON);
    if (outW <= 0) outW = 16;
    if (outH <= 0) outH = 16;
}

// Returns the executable name (e.g. "Discord.exe") of the process that owns
// the given window, or "<unknown>". Only used for logging.
std::wstring GetWindowProcessName(HWND hWnd) {
    DWORD pid = 0;
    if (!hWnd || !GetWindowThreadProcessId(hWnd, &pid) || !pid) {
        return L"<unknown>";
    }

    HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProcess) {
        return L"<unknown>";
    }

    wchar_t path[MAX_PATH] = {};
    DWORD size = ARRAYSIZE(path);
    std::wstring name = L"<unknown>";
    if (QueryFullProcessImageNameW(hProcess, 0, path, &size)) {
        const wchar_t* slash = wcsrchr(path, L'\\');
        name = slash ? (slash + 1) : path;
    }
    CloseHandle(hProcess);
    return name;
}

// Returns a new, resized icon that the caller must destroy, or nullptr if the
// original icon should be used as is.
HICON ProcessTrayIcon(HICON origIcon, HWND hTray, HWND appWnd) {
    if (!origIcon) return nullptr;

    int dstW = 16, dstH = 16;
    UINT trayDpi = 96;
    GetTargetTraySize(hTray, dstW, dstH, trayDpi);

    ImageBGRA src;
    if (!ExtractHIconBGRA(origIcon, src)) {
        return nullptr;
    }

    FilterType filter;
    bool shouldLog;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        filter = g_filter;
        shouldLog = ShouldLogLocked(src.hash);
    }

    const bool sameSize = src.width == dstW && src.height == dstH;
    const bool smaller = src.width < dstW && src.height < dstH;

    if (shouldLog) {
        Wh_Log(L"[%s] %dx%d -> tray %dx%d (DPI=%u) | hash=0x%016llX | %s",
               GetWindowProcessName(appWnd).c_str(), src.width, src.height,
               dstW, dstH, trayDpi, static_cast<unsigned long long>(src.hash),
               sameSize  ? L"Kept, already the tray size"
               : smaller ? L"Kept, smaller than the tray"
                         : L"Smoothed");
    }

    // Already the right size, or smaller (upscaling can't add detail)
    if (sameSize || smaller) {
        return nullptr;
    }

    CacheKey key{src.hash, dstW, dstH, static_cast<int>(filter)};
    std::vector<uint8_t> resampled;
    bool cached;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        cached = LookupCacheLocked(key, resampled);
    }

    if (!cached) {
        resampled = ResampleBGRA(src, dstW, dstH, filter);
        std::lock_guard<std::mutex> lock(g_mutex);
        InsertCacheLocked(key, resampled);
    }

    return CreateHIconFromBGRA(resampled, dstW, dstH);
}

// ==================== TASKBAR WINDOW HOOK ====================

// Shell_NotifyIcon (shell32) sends each tray request to the Shell_TrayWnd
// window as WM_COPYDATA with dwData == 1. The payload layout is the same for
// 32-bit and 64-bit callers: window and icon handles are stored as 32-bit
// values (user handles fit in 32 bits).
constexpr ULONG_PTR kCopyDataNotifyIcon = 1;
constexpr DWORD kTrayNotifySignature = 0x34753423;

struct NotifyIconData32 {
    DWORD cbSize;
    DWORD hWnd;
    UINT uID;
    UINT uFlags;
    UINT uCallbackMessage;
    DWORD hIcon;
    // The rest of the structure isn't used by the mod.
};

struct TrayNotifyData {
    DWORD dwSignature;
    DWORD dwMessage;
    NotifyIconData32 nid;
};

std::atomic<HWND> g_trayWnd{nullptr};
std::atomic<bool> g_loggedFirstMessage{false};

LRESULT CALLBACK TrayWndSubclassProc(HWND hWnd,
                                     UINT uMsg,
                                     WPARAM wParam,
                                     LPARAM lParam,
                                     DWORD_PTR dwRefData) {
    if (uMsg == WM_COPYDATA && lParam) {
        auto* cds = reinterpret_cast<const COPYDATASTRUCT*>(lParam);
        if (cds->dwData == kCopyDataNotifyIcon && cds->lpData &&
            cds->cbData >= sizeof(TrayNotifyData)) {
            auto* tnd = static_cast<const TrayNotifyData*>(cds->lpData);

            if (!g_loggedFirstMessage.exchange(true)) {
                Wh_Log(L"First tray message received (signature=0x%08X)",
                       tnd->dwSignature);
            }

            if (tnd->dwSignature == kTrayNotifySignature &&
                (tnd->dwMessage == NIM_ADD || tnd->dwMessage == NIM_MODIFY) &&
                (tnd->nid.uFlags & NIF_ICON) && tnd->nid.hIcon) {
                HICON orig = reinterpret_cast<HICON>(
                    static_cast<ULONG_PTR>(tnd->nid.hIcon));
                HWND appWnd = reinterpret_cast<HWND>(
                    static_cast<ULONG_PTR>(tnd->nid.hWnd));

                HICON smooth = ProcessTrayIcon(orig, hWnd, appWnd);
                if (smooth) {
                    // Pass a modified copy of the payload to the taskbar.
                    const BYTE* begin = static_cast<const BYTE*>(cds->lpData);
                    std::vector<BYTE> data(begin, begin + cds->cbData);
                    auto* newTnd = reinterpret_cast<TrayNotifyData*>(data.data());
                    newTnd->nid.hIcon =
                        static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(smooth));

                    COPYDATASTRUCT newCds = *cds;
                    newCds.lpData = data.data();
                    LRESULT result = DefSubclassProc(
                        hWnd, uMsg, wParam, reinterpret_cast<LPARAM>(&newCds));

                    // The taskbar has made its own copy of the icon by now.
                    DestroyIcon(smooth);
                    return result;
                }
            }
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

bool IsTrayWindowOfThisProcess(HWND hWnd) {
    if (!hWnd) return false;

    wchar_t className[32] = {};
    if (!GetClassNameW(hWnd, className, ARRAYSIZE(className)) ||
        _wcsicmp(className, L"Shell_TrayWnd") != 0) {
        return false;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    return pid == GetCurrentProcessId();
}

void SubclassTrayWindow(HWND hWnd) {
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, TrayWndSubclassProc, 0)) {
        g_trayWnd = hWnd;
        Wh_Log(L"Subclassed Shell_TrayWnd %p", hWnd);
    } else {
        Wh_Log(L"Failed to subclass Shell_TrayWnd %p", hWnd);
    }
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original = nullptr;

HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle,
                                 LPCWSTR lpClassName,
                                 LPCWSTR lpWindowName,
                                 DWORD dwStyle,
                                 int X,
                                 int Y,
                                 int nWidth,
                                 int nHeight,
                                 HWND hWndParent,
                                 HMENU hMenu,
                                 HINSTANCE hInstance,
                                 LPVOID lpParam) {
    HWND hWnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                         dwStyle, X, Y, nWidth, nHeight,
                                         hWndParent, hMenu, hInstance, lpParam);

    // The taskbar was created, e.g. when Explorer starts.
    if (hWnd && !hWndParent && IsTrayWindowOfThisProcess(hWnd)) {
        SubclassTrayWindow(hWnd);
    }

    return hWnd;
}

} // namespace

BOOL Wh_ModInit() {
    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    if (hUser32) {
        pGetDpiForWindow = reinterpret_cast<GetDpiForWindow_t>(
            GetProcAddress(hUser32, "GetDpiForWindow"));
        pGetSystemMetricsForDpi = reinterpret_cast<GetSystemMetricsForDpi_t>(
            GetProcAddress(hUser32, "GetSystemMetricsForDpi"));
    }

    LoadSettings();

    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);

    return TRUE;
}

void Wh_ModAfterInit() {
    // The mod was enabled while Explorer is already running.
    HWND hWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (IsTrayWindowOfThisProcess(hWnd)) {
        SubclassTrayWindow(hWnd);
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModBeforeUninit() {
    HWND hWnd = g_trayWnd.exchange(nullptr);
    if (hWnd) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, TrayWndSubclassProc);
    }
}

void Wh_ModUninit() {
    std::lock_guard<std::mutex> lock(g_mutex);
    ClearCacheLocked();
}
