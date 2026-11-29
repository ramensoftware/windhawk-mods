// ==WindhawkMod==
// @id              tray-icon-smooth
// @name            Smooth Tray Icons
// @name:pt         Ícones da Bandeja Suaves
// @description     Fixes jagged tray icons by downscaling oversized icons with a high-quality filter (Lanczos 3 / Lanczos 2 / Mitchell / Area), with optional per-app icon overrides
// @description:pt  Corrige ícones serrilhados na bandeja reduzindo ícones grandes com filtro de alta qualidade (Lanczos 3 / Lanczos 2 / Mitchell / Area), com substituição opcional por app
// @version         1.0.0
// @author          frank
// @github          https://github.com/franKinyuSKETCH
// @include         explorer.exe
// @compilerOptions -lcomctl32 -lgdi32 -luser32 -lole32 -lwindowscodecs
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
  only processed once per frame.
* **Custom icons (optional):** replace the tray icon of a specific `.exe` with
  a local `.png` or `.ico` file. The replacement can be limited to one icon
  hash, so other states of the same app (such as a notification badge) keep
  their own icon.
* **Deduplicated logging:** each unique icon is logged once, with its process
  name, sizes, DPI and hash, which makes it easy to find the values for a
  custom icon rule.

## Finding an icon's hash

1. Enable the mod, then enable **Debug logging** in the mod's **Advanced** tab.
2. Restart the app, or wait for it to update its tray icon.
3. The log shows lines such as
   `[NVIDIA App.exe] SMOOTH 32x32 -> 20x20 (DPI=120) | hash=0x0E849E657AAAD226`.

## Notes

* Apps send their tray icon when they start, so restart an app (or sign out)
  to see the effect on icons that were already in the tray.
* The tray size is read from the taskbar's DPI (16x16 at 100%, 20x20 at 125%,
  24x24 at 150%, 32x32 at 200%).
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
- logOncePerIcon: true
  $name: Log each unique icon once
  $description: >-
    When debug logging is enabled, log only the first time each icon hash is
    seen
- customIcons:
  - - processName: ""
      $name: "Executable name (e.g. NVIDIA App.exe)"
    - iconPath: ""
      $name: "Icon path (.png or .ico)"
    - onlyIfHash: ""
      $name: "Only if the hash matches (optional, e.g. 0x0E849E657AAAD226)"
  $name: Custom icons (optional)
  $description: >-
    Replace the tray icon of a specific app with a .png or .ico file, which is
    also resized with the selected filter
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <windhawk_utils.h>
#include <wincodec.h>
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

enum class FilterType {
    Lanczos3,
    Lanczos2,
    Mitchell,
    Area,
};

struct CustomIconRule {
    std::wstring processName;
    std::wstring iconPath;
    bool hasHashFilter = false;
    uint64_t onlyIfHash = 0;
};

struct ModSettings {
    FilterType filter = FilterType::Lanczos3;
    bool logOncePerIcon = true;
    std::vector<CustomIconRule> customIcons;
};

std::mutex g_mutex;
ModSettings g_settings;

using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
using GetSystemMetricsForDpi_t = int(WINAPI*)(int, UINT);

GetDpiForWindow_t pGetDpiForWindow = nullptr;
GetSystemMetricsForDpi_t pGetSystemMetricsForDpi = nullptr;

// LRU cache of HICONs created by the mod (avoids GDI leaks and reprocessing
// animated icons)
struct CacheKey {
    uint64_t hash;
    int dstW;
    int dstH;
    int filter;
    bool isCustom;

    bool operator==(const CacheKey& o) const {
        return hash == o.hash && dstW == o.dstW && dstH == o.dstH &&
               filter == o.filter && isCustom == o.isCustom;
    }
};

struct CacheKeyHash {
    size_t operator()(const CacheKey& k) const {
        uint64_t h = k.hash;
        h ^= static_cast<uint64_t>(k.dstW) * 0x9E3779B97F4A7C15ULL;
        h ^= static_cast<uint64_t>(k.dstH) * 0xBF58476D1CE4E5B9ULL;
        h ^= static_cast<uint64_t>(k.filter + (k.isCustom ? 16 : 0)) * 0x94D049BB133111EBULL;
        return static_cast<size_t>(h);
    }
};

struct CacheEntry {
    CacheKey key;
    HICON hIcon;
};

std::list<CacheEntry> g_lruList;
std::unordered_map<CacheKey, std::list<CacheEntry>::iterator, CacheKeyHash> g_lruMap;
std::unordered_set<uint64_t> g_loggedHashes;

void ClearIconCacheLocked() {
    for (auto& entry : g_lruList) {
        if (entry.hIcon) {
            DestroyIcon(entry.hIcon);
        }
    }
    g_lruList.clear();
    g_lruMap.clear();
}

HICON LookupCacheLocked(const CacheKey& key) {
    auto it = g_lruMap.find(key);
    if (it == g_lruMap.end()) {
        return nullptr;
    }
    g_lruList.splice(g_lruList.begin(), g_lruList, it->second);
    return it->second->hIcon;
}

void InsertCacheLocked(const CacheKey& key, HICON hIcon) {
    if (!hIcon) return;
    auto it = g_lruMap.find(key);
    if (it != g_lruMap.end()) {
        if (it->second->hIcon && it->second->hIcon != hIcon) {
            DestroyIcon(it->second->hIcon);
        }
        it->second->hIcon = hIcon;
        g_lruList.splice(g_lruList.begin(), g_lruList, it->second);
        return;
    }

    if (g_lruList.size() >= kMaxCacheEntries) {
        auto& back = g_lruList.back();
        if (back.hIcon) {
            DestroyIcon(back.hIcon);
        }
        g_lruMap.erase(back.key);
        g_lruList.pop_back();
    }

    g_lruList.push_front(CacheEntry{key, hIcon});
    g_lruMap[key] = g_lruList.begin();
}

// ==================== SETTINGS ====================

bool EqualsIgnoreCase(const std::wstring& a, const std::wstring& b) {
    if (a.size() != b.size()) return false;
    return _wcsicmp(a.c_str(), b.c_str()) == 0;
}

uint64_t ParseHexHash(const wchar_t* str, bool& ok) {
    ok = false;
    if (!str || !*str) return 0;
    wchar_t* end = nullptr;
    unsigned long long val = wcstoull(str, &end, 16);
    if (end != str) {
        ok = true;
        return static_cast<uint64_t>(val);
    }
    return 0;
}

void LoadSettings() {
    ModSettings s;

    PCWSTR filterStr = Wh_GetStringSetting(L"filter");
    if (filterStr) {
        if (wcscmp(filterStr, L"lanczos2") == 0) {
            s.filter = FilterType::Lanczos2;
        } else if (wcscmp(filterStr, L"mitchell") == 0) {
            s.filter = FilterType::Mitchell;
        } else if (wcscmp(filterStr, L"area") == 0) {
            s.filter = FilterType::Area;
        } else {
            s.filter = FilterType::Lanczos3;
        }
        Wh_FreeStringSetting(filterStr);
    }

    s.logOncePerIcon = Wh_GetIntSetting(L"logOncePerIcon") != 0;

    for (int i = 0; ; ++i) {
        PCWSTR proc = Wh_GetStringSetting(L"customIcons[%d].processName", i);
        PCWSTR path = Wh_GetStringSetting(L"customIcons[%d].iconPath", i);
        PCWSTR hashStr = Wh_GetStringSetting(L"customIcons[%d].onlyIfHash", i);

        bool hasProc = proc && proc[0] != L'\0';
        bool hasPath = path && path[0] != L'\0';

        if (!hasProc && !hasPath) {
            if (proc) Wh_FreeStringSetting(proc);
            if (path) Wh_FreeStringSetting(path);
            if (hashStr) Wh_FreeStringSetting(hashStr);
            if (i > 0) break;
            // Stop at the first empty item
            break;
        }

        if (hasProc && hasPath) {
            CustomIconRule rule;
            rule.processName = proc;
            rule.iconPath = path;
            if (hashStr && hashStr[0] != L'\0') {
                bool ok = false;
                uint64_t h = ParseHexHash(hashStr, ok);
                if (ok) {
                    rule.hasHashFilter = true;
                    rule.onlyIfHash = h;
                }
            }
            s.customIcons.push_back(std::move(rule));
        }

        if (proc) Wh_FreeStringSetting(proc);
        if (path) Wh_FreeStringSetting(path);
        if (hashStr) Wh_FreeStringSetting(hashStr);
    }

    std::lock_guard<std::mutex> lock(g_mutex);
    g_settings = std::move(s);
    ClearIconCacheLocked();
    g_loggedHashes.clear();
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

bool LoadImageFileBGRA(const std::wstring& filePath, ImageBGRA& out) {
    HRESULT hrInit = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool shouldUninit = SUCCEEDED(hrInit);

    IWICImagingFactory* factory = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICFormatConverter* converter = nullptr;
    bool ok = false;

    HRESULT hr = CoCreateInstance(
        CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&factory));

    if (SUCCEEDED(hr) && factory) {
        hr = factory->CreateDecoderFromFilename(
            filePath.c_str(), nullptr, GENERIC_READ,
            WICDecodeMetadataCacheOnLoad, &decoder);
    }

    if (SUCCEEDED(hr) && decoder) {
        // For .ico files with several frames, pick the largest one
        UINT frameCount = 0;
        decoder->GetFrameCount(&frameCount);
        UINT bestIndex = 0;
        UINT bestArea = 0;
        for (UINT i = 0; i < frameCount; ++i) {
            IWICBitmapFrameDecode* f = nullptr;
            if (SUCCEEDED(decoder->GetFrame(i, &f)) && f) {
                UINT w = 0, h = 0;
                if (SUCCEEDED(f->GetSize(&w, &h))) {
                    if (w * h >= bestArea) {
                        bestArea = w * h;
                        bestIndex = i;
                    }
                }
                f->Release();
            }
        }
        hr = decoder->GetFrame(bestIndex, &frame);
    }

    if (SUCCEEDED(hr) && frame) {
        hr = factory->CreateFormatConverter(&converter);
    }

    if (SUCCEEDED(hr) && converter) {
        hr = converter->Initialize(
            frame, GUID_WICPixelFormat32bppBGRA,
            WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom);
    }

    if (SUCCEEDED(hr) && converter) {
        UINT w = 0, h = 0;
        if (SUCCEEDED(converter->GetSize(&w, &h)) && w > 0 && h > 0 && w <= 2048 && h <= 2048) {
            out.width = static_cast<int>(w);
            out.height = static_cast<int>(h);
            out.pixels.resize(static_cast<size_t>(w) * h * 4);
            hr = converter->CopyPixels(nullptr, w * 4, static_cast<UINT>(out.pixels.size()), out.pixels.data());
            if (SUCCEEDED(hr)) {
                out.hash = HashPixels(out.pixels);
                ok = true;
            }
        }
    }

    if (converter) converter->Release();
    if (frame) frame->Release();
    if (decoder) decoder->Release();
    if (factory) factory->Release();
    if (shouldUninit) CoUninitialize();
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

    // Empty monochrome mask (the alpha channel of hColor controls transparency)
    HBITMAP hMask = CreateBitmap(width, height, 1, 1, nullptr);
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

// ==================== PROCESSAMENTO PRINCIPAL ====================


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
// the given window, or "<unknown>".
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

HICON ProcessTrayIcon(HICON origIcon, HWND hTray, const std::wstring& processName) {
    if (!origIcon) return origIcon;

    int dstW = 16, dstH = 16;
    UINT trayDpi = 96;
    GetTargetTraySize(hTray, dstW, dstH, trayDpi);

    ImageBGRA src;
    if (!ExtractHIconBGRA(origIcon, src)) {
        return origIcon;
    }

    FilterType filter;
    bool logOnce;
    std::wstring customPath;
    bool shouldLog = false;

    {
        std::lock_guard<std::mutex> lock(g_mutex);
        filter = g_settings.filter;
        logOnce = g_settings.logOncePerIcon;

        for (const auto& rule : g_settings.customIcons) {
            if (EqualsIgnoreCase(rule.processName, processName)) {
                if (!rule.hasHashFilter || rule.onlyIfHash == src.hash) {
                    customPath = rule.iconPath;
                    break;
                }
            }
        }

        if (logOnce) {
            if (g_loggedHashes.find(src.hash) == g_loggedHashes.end()) {
                if (g_loggedHashes.size() > 1024) g_loggedHashes.clear();
                g_loggedHashes.insert(src.hash);
                shouldLog = true;
            }
        } else {
            shouldLog = true;
        }
    }

    const bool isCustom = !customPath.empty();

    // No custom icon and the size already matches: leave it as is
    if (!isCustom && src.width == dstW && src.height == dstH) {
        if (shouldLog) {
            Wh_Log(L"[%s] HICON=%dx%d == Tray=%dx%d (DPI=%u) | hash=0x%016llX | Kept original",
                   processName.c_str(), src.width, src.height, dstW, dstH, trayDpi,
                   static_cast<unsigned long long>(src.hash));
        }
        return origIcon;
    }

    // The icon is smaller than the tray: upscaling can't add detail, so leave it
    if (!isCustom && src.width < dstW && src.height < dstH) {
        if (shouldLog) {
            Wh_Log(L"[%s] HICON=%dx%d < Tray=%dx%d (DPI=%u) | hash=0x%016llX | Smaller than the tray (use customIcons to replace it)",
                   processName.c_str(), src.width, src.height, dstW, dstH, trayDpi,
                   static_cast<unsigned long long>(src.hash));
        }
        return origIcon;
    }

    // Cache key
    CacheKey key{src.hash, dstW, dstH, static_cast<int>(filter), isCustom};
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        HICON cached = LookupCacheLocked(key);
        if (cached) {
            return cached;
        }
    }

    ImageBGRA toResample;
    if (isCustom) {
        if (!LoadImageFileBGRA(customPath, toResample)) {
            if (shouldLog) {
                Wh_Log(L"[%s] Failed to load custom icon: %s",
                       processName.c_str(), customPath.c_str());
            }
            return origIcon;
        }
    } else {
        toResample = std::move(src);
    }

    std::vector<uint8_t> resampled = ResampleBGRA(toResample, dstW, dstH, filter);
    HICON newIcon = CreateHIconFromBGRA(resampled, dstW, dstH);
    if (!newIcon) {
        return origIcon;
    }

    {
        std::lock_guard<std::mutex> lock(g_mutex);
        InsertCacheLocked(key, newIcon);
    }

    if (shouldLog) {
        Wh_Log(L"[%s] %s %dx%d -> %dx%d (DPI=%u) | hash=0x%016llX",
               processName.c_str(),
               isCustom ? L"CUSTOM" : L"SMOOTH",
               toResample.width, toResample.height,
               dstW, dstH, trayDpi,
               static_cast<unsigned long long>(key.hash));
    }

    return newIcon;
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

                HICON smooth =
                    ProcessTrayIcon(orig, hWnd, GetWindowProcessName(appWnd));
                if (smooth && smooth != orig) {
                    // Pass a modified copy of the payload to the taskbar.
                    const BYTE* begin = static_cast<const BYTE*>(cds->lpData);
                    std::vector<BYTE> data(begin, begin + cds->cbData);
                    auto* newTnd = reinterpret_cast<TrayNotifyData*>(data.data());
                    newTnd->nid.hIcon =
                        static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(smooth));

                    COPYDATASTRUCT newCds = *cds;
                    newCds.lpData = data.data();
                    return DefSubclassProc(hWnd, uMsg, wParam,
                                           reinterpret_cast<LPARAM>(&newCds));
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

    Wh_SetFunctionHook(
        reinterpret_cast<void*>(CreateWindowExW),
        reinterpret_cast<void*>(CreateWindowExW_Hook),
        reinterpret_cast<void**>(&CreateWindowExW_Original)
    );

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
    ClearIconCacheLocked();
    g_loggedHashes.clear();
}
