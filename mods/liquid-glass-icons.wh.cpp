// ==WindhawkMod==
// @id              liquid-glass-icons
// @name            Liquid Glass Icons
// @description     Real-time optical Liquid Glass transformation for Windows 11 Taskbar, Start Menu, and System Tray icons
// @version         1.0.0
// @author          bryanhuang0511
// @github          https://github.com/bryanhuang0511
// @homepage        https://github.com/bryanhuang0511/Liquid-Glass-for-Windows
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshcore -lwindowscodecs -ldwmapi
// ==/WindhawkMod==

// Source code is published under the MIT License.
//
// Companion repository (for optional Desktop shortcut `.ico` transformation):
// https://github.com/bryanhuang0511/Liquid-Glass-for-Windows

// ==WindhawkModReadme==
/*
# Liquid Glass Icons

Applies real-time, pure-RAM optical Liquid Glass rendering (translucent
ice-white glass body, frosted surface highlights, directional Fresnel inner
bevel rim, and detail-guarded internal seam glints) to Windows 11 icons across:

* **Taskbar** app buttons (`Taskbar.View.dll`)
* **Start Menu** pinned apps, All Apps, categories, and expanded folder modals (`StartMenuExperienceHost.exe`)
* **System Tray & Overflow (`^`)** notification area icons (`SystemTray.dll`)

No `.lnk` shortcuts, registry entries, or temporary icon files on disk are
modified. Disabling or unloading the mod immediately restores original icons.

## Screenshots

All 5 Windows 11 shell surfaces styled in real time by this mod:

### Taskbar
App buttons on the Windows 11 taskbar styled with translucent Liquid Glass.

![Taskbar icons styled with Liquid Glass](https://raw.githubusercontent.com/bryanhuang0511/Liquid-Glass-for-Windows/main/docs/windhawk-v1/01-taskbar.png)

### Start Menu -- Pinned apps
Pinned app icons inside the Windows 11 Start Menu.

![Start Menu pinned apps styled with Liquid Glass](https://raw.githubusercontent.com/bryanhuang0511/Liquid-Glass-for-Windows/main/docs/windhawk-v1/02-start-menu-pinned.jpg)

### Start Menu -- All Apps list
The Start Menu All Apps list view also receives consistent Liquid Glass styling.

![Start Menu All Apps list styled with Liquid Glass](https://raw.githubusercontent.com/bryanhuang0511/Liquid-Glass-for-Windows/main/docs/windhawk-v1/03-start-menu-all-apps.jpg)

### Start Menu -- Expanded folder
Icons inside expanded Start Menu folder modals are transformed automatically as well.

![Start Menu expanded folder modal styled with Liquid Glass](https://raw.githubusercontent.com/bryanhuang0511/Liquid-Glass-for-Windows/main/docs/windhawk-v1/04-start-menu-folder.jpg)

### System Tray overflow (`^`)
Notification area and overflow popup icons styled in real time (excluded live sensor icons such as HWiNFO and Mem Reduct keep their original colors).

![System Tray overflow icons styled with Liquid Glass](https://raw.githubusercontent.com/bryanhuang0511/Liquid-Glass-for-Windows/main/docs/windhawk-v1/05-system-tray-overflow.png)

## Compatibility

* **OS**: Windows 11 (22H2 / 23H2 / 24H2, x86-64).
* **Memory budget**: Bounded pure-RAM LRU caches (12 MiB cap per subsystem) with automatic stale-generation eviction when optical sliders change.
* **Sensor / numeric tray icons**: Built-in exclusion list (defaulting to HWiNFO and Mem Reduct) preserves original colors for live numeric tray readouts.

## Desktop Icons Companion

This Windhawk mod focuses on live WinUI/XAML shell surfaces (Taskbar, Start
Menu, and System Tray). If you also want matching Liquid Glass icons on your
**Desktop** shortcuts and Recycle Bin, check out the companion open-source tool:
[Liquid Glass for Windows](https://github.com/bryanhuang0511/Liquid-Glass-for-Windows).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enableTaskbar: true
  $name: Taskbar icons
  $description: Apply real-time Liquid Glass rendering to Windows 11 taskbar app icons.
- enableStartMenu: true
  $name: Start Menu icons
  $description: Apply real-time Liquid Glass rendering to Start Menu pinned, All Apps, category, and folder icons.
- enableTray: true
  $name: System tray & overflow icons
  $description: Apply real-time Liquid Glass rendering to notification area and overflow (^) icons.
- opacity: 100
  $name: Glass body opacity (%)
  $description: Overall translucent glass body opacity (20 to 180, default 100).
- frost: 100
  $name: Frost highlight intensity (%)
  $description: Intensity of bright neutral-white frosted surface regions (20 to 130, default 100).
- glow: 100
  $name: Rim & seam glow (%)
  $description: Intensity of directional Fresnel bevel rims and internal seam glints (30 to 180, default 100).
- darkProtect: 100
  $name: Dark logo floor protection (%)
  $description: Preserves detail and visibility of dark-colored logos (50 to 200, default 100).
- trayExcludedApps:
  - HWiNFO64.exe
  - HWiNFO32.exe
  - HWiNFO
  - memreduct.exe
  - Mem Reduct
  $name: System tray excluded apps
  $description: >-
    Executable names or tooltip keywords for tray icons that should keep their
    original colors (for example, hardware temperature or RAM readouts).
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#undef GetCurrentTime

#include <windows.h>
#include <dwmapi.h>
#include <objbase.h>
#include <robuffer.h>
#include <shcore.h>
#include <wincodec.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <cwctype>
#include <deque>
#include <list>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

#ifndef SPI_SETLOGICALDPIOVERRIDE
#define SPI_SETLOGICALDPIOVERRIDE 0x009F
#endif

namespace wf = winrt::Windows::Foundation;
namespace wgi = winrt::Windows::Graphics::Imaging;
namespace wss = winrt::Windows::Storage::Streams;
namespace wuc = winrt::Windows::UI::Core;
namespace wux = winrt::Windows::UI::Xaml;
namespace wuxa = winrt::Windows::UI::Xaml::Automation;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxcp = winrt::Windows::UI::Xaml::Controls::Primitives;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxmi = winrt::Windows::UI::Xaml::Media::Imaging;

// ===========================================================================
// Shared Core: Settings, Optical Engine, Bounded LRU Cache & Win32 Helpers
// ===========================================================================

namespace lg {

constexpr int kWorkSize = 256;
constexpr uint32_t kMaxInputBitmapPx = 1024;
constexpr size_t kMaxCacheBytes = 12ull * 1024ull * 1024ull;
constexpr double kPi = 3.14159265358979323846;

enum class ProcessRole {
    Unknown,
    Explorer,
    StartMenu,
};

struct OpticalSettings {
    bool enableTaskbar = true;
    bool enableStartMenu = true;
    bool enableTray = true;
    int opacityPct = 100;
    int frostPct = 100;
    int glowPct = 100;
    int darkProtectPct = 100;
    std::vector<std::wstring> trayExcludedApps;
    uint32_t opticalGeneration = 1;
    uint32_t generation = 1;
};

struct RawImage {
    uint32_t width = 0;
    uint32_t height = 0;
    std::vector<uint8_t> bgra;  // width * height * 4 bytes
};

struct CacheKey {
    uint64_t srcHash = 0;
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t generation = 0;

    bool operator==(const CacheKey& o) const noexcept {
        return srcHash == o.srcHash && width == o.width &&
               height == o.height && generation == o.generation;
    }
};

struct CacheKeyHash {
    size_t operator()(const CacheKey& k) const noexcept {
        uint64_t h = k.srcHash;
        h ^= (static_cast<uint64_t>(k.width) << 32) | k.height;
        h *= 0x9E3779B97F4A7C15ULL;
        h ^= k.generation;
        return static_cast<size_t>(h);
    }
};

template <typename PayloadT>
class BoundedLruCache {
public:
    struct Entry {
        CacheKey key;
        PayloadT payload;
        uint64_t payloadHash = 0;
        size_t byteSize = 0;
    };

    BoundedLruCache(size_t maxEntries, size_t maxBytes)
        : m_maxEntries(maxEntries), m_maxBytes(maxBytes) {}

    bool Get(const CacheKey& key, PayloadT& outPayload, uint64_t& outHash) {
        auto it = m_map.find(key);
        if (it == m_map.end()) {
            return false;
        }
        m_list.splice(m_list.begin(), m_list, it->second);
        outPayload = it->second->payload;
        outHash = it->second->payloadHash;
        return true;
    }

    void Put(const CacheKey& key, const PayloadT& payload, uint64_t payloadHash, size_t byteSize) {
        if (byteSize > m_maxBytes || m_map.find(key) != m_map.end()) {
            return;
        }
        while (!m_list.empty() &&
               (m_list.size() >= m_maxEntries || m_totalBytes + byteSize > m_maxBytes)) {
            const auto& back = m_list.back();
            m_totalBytes -= back.byteSize;
            m_map.erase(back.key);
            m_list.pop_back();
        }
        m_list.push_front(Entry{key, payload, payloadHash, byteSize});
        m_totalBytes += byteSize;
        m_map[key] = m_list.begin();
    }

    void PurgeStale(uint32_t keepGeneration) {
        for (auto it = m_list.begin(); it != m_list.end();) {
            if (it->key.generation != keepGeneration) {
                m_totalBytes -= it->byteSize;
                m_map.erase(it->key);
                it = m_list.erase(it);
            } else {
                ++it;
            }
        }
    }

    void Clear() {
        m_list.clear();
        m_map.clear();
        m_totalBytes = 0;
    }

    size_t Size() const noexcept { return m_list.size(); }
    size_t TotalBytes() const noexcept { return m_totalBytes; }

private:
    size_t m_maxEntries;
    size_t m_maxBytes;
    size_t m_totalBytes = 0;
    std::list<Entry> m_list;
    std::unordered_map<CacheKey, typename std::list<Entry>::iterator, CacheKeyHash> m_map;
};

struct WhitelistRule {
    std::wstring rawLower;
    std::wstring stemLower;
    std::wstring alnumLower;
};

// Shared process-wide state
ProcessRole g_role = ProcessRole::Unknown;
std::mutex g_settingsMutex;
OpticalSettings g_settings;
std::atomic<bool> g_unloading{false};
std::atomic<uint32_t> g_settingsGeneration{1};
std::atomic<int> g_pendingAsyncOps{0};

std::shared_ptr<void> MakeAsyncOpGuard() {
    g_pendingAsyncOps.fetch_add(1, std::memory_order_acq_rel);
    return std::shared_ptr<void>(nullptr, [](void*) {
        g_pendingAsyncOps.fetch_sub(1, std::memory_order_acq_rel);
    });
}

// ---------------------------------------------------------------------------
// Utility & String Helpers
// ---------------------------------------------------------------------------

inline uint64_t Fnv1a64(const uint8_t* data, size_t len) noexcept {
    uint64_t h = 14695981039346656037ULL;
    for (size_t i = 0; i < len; ++i) {
        h ^= data[i];
        h *= 1099511628211ULL;
    }
    return h;
}

inline float Clamp01(float v) noexcept {
    return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
}

inline float Smoothstep(float e0, float e1, float x) noexcept {
    float denom = e1 - e0;
    if (denom < 1e-6f) denom = 1e-6f;
    float t = Clamp01((x - e0) / denom);
    return t * t * (3.0f - 2.0f * t);
}

std::wstring ToLowerW(std::wstring s) {
    for (wchar_t& ch : s) {
        ch = static_cast<wchar_t>(std::towlower(ch));
    }
    return s;
}

std::wstring TrimW(std::wstring s) {
    while (!s.empty() && std::iswspace(s.front())) s.erase(s.begin());
    while (!s.empty() && std::iswspace(s.back())) s.pop_back();
    return s;
}

std::wstring StripNonAlnumLower(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (wchar_t ch : s) {
        if (std::iswalnum(ch)) {
            out.push_back(static_cast<wchar_t>(std::towlower(ch)));
        }
    }
    return out;
}

std::wstring FirstLineTrimmedW(const std::wstring& s) {
    size_t pos = s.find_first_of(L"\r\n");
    std::wstring head = (pos == std::wstring::npos) ? s : s.substr(0, pos);
    return TrimW(std::move(head));
}

std::wstring BasenameLowerW(const std::wstring& path) {
    size_t slash = path.find_last_of(L"\\/");
    std::wstring fn = (slash == std::wstring::npos) ? path : path.substr(slash + 1);
    return ToLowerW(TrimW(std::move(fn)));
}

bool ContainsNoCase(const std::wstring& hay, const wchar_t* needle) {
    if (hay.empty() || !needle) return false;
    size_t nlen = wcslen(needle);
    if (hay.size() < nlen) return false;
    for (size_t i = 0; i <= hay.size() - nlen; ++i) {
        if (_wcsnicmp(hay.c_str() + i, needle, nlen) == 0) {
            return true;
        }
    }
    return false;
}

std::vector<WhitelistRule> BuildWhitelistRules(const std::vector<std::wstring>& entries) {
    std::vector<WhitelistRule> out;
    auto pushToken = [&](const std::wstring& rawTok) {
        std::wstring tok = ToLowerW(TrimW(rawTok));
        if (tok.empty()) return;
        WhitelistRule rule;
        rule.rawLower = tok;
        rule.stemLower = tok;
        if (rule.stemLower.size() > 4 &&
            rule.stemLower.compare(rule.stemLower.size() - 4, 4, L".exe") == 0) {
            rule.stemLower.resize(rule.stemLower.size() - 4);
        }
        rule.alnumLower = StripNonAlnumLower(rule.stemLower);
        out.push_back(std::move(rule));
    };

    for (const auto& entry : entries) {
        std::wstring cur;
        for (wchar_t ch : entry) {
            if (ch == L';' || ch == L',' || ch == L'\n' || ch == L'\r') {
                pushToken(cur);
                cur.clear();
            } else {
                cur.push_back(ch);
            }
        }
        pushToken(cur);
    }
    return out;
}

bool CandidateMatchesRules(const std::wstring& candidate, const std::vector<WhitelistRule>& rules) {
    if (candidate.empty() || rules.empty()) return false;
    std::wstring candLower = ToLowerW(TrimW(candidate));
    if (candLower.empty()) return false;
    std::wstring candAlnum = StripNonAlnumLower(candLower);
    for (const auto& rule : rules) {
        if (!rule.rawLower.empty() && candLower.find(rule.rawLower) != std::wstring::npos) {
            return true;
        }
        if (rule.stemLower.size() >= 3 && candLower.find(rule.stemLower) != std::wstring::npos) {
            return true;
        }
        if (rule.alnumLower.size() >= 4 && !candAlnum.empty() &&
            candAlnum.find(rule.alnumLower) != std::wstring::npos) {
            return true;
        }
    }
    return false;
}

void* GetCanonicalUnknown(IUnknown* unk) noexcept {
    if (!unk) return nullptr;
    winrt::com_ptr<IUnknown> canon;
    if (SUCCEEDED(unk->QueryInterface(IID_PPV_ARGS(canon.put())))) {
        return canon.get();
    }
    return nullptr;
}

template <typename T>
void* GetCanonicalInspectable(const T& obj) noexcept {
    if (!obj) return nullptr;
    return GetCanonicalUnknown(reinterpret_cast<IUnknown*>(winrt::get_abi(obj)));
}

ProcessRole DetectCurrentProcessRole() {
    wchar_t path[MAX_PATH]{};
    DWORD n = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (n == 0 || n >= ARRAYSIZE(path)) {
        return ProcessRole::Unknown;
    }
    std::wstring base = BasenameLowerW(std::wstring(path, n));
    if (base == L"explorer.exe") {
        return ProcessRole::Explorer;
    }
    if (base == L"startmenuexperiencehost.exe") {
        return ProcessRole::StartMenu;
    }
    return ProcessRole::Unknown;
}

OpticalSettings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

void LoadSettings() {
    OpticalSettings next;
    next.enableTaskbar = Wh_GetIntSetting(L"enableTaskbar") != 0;
    next.enableStartMenu = Wh_GetIntSetting(L"enableStartMenu") != 0;
    next.enableTray = Wh_GetIntSetting(L"enableTray") != 0;
    next.opacityPct = std::clamp(Wh_GetIntSetting(L"opacity"), 20, 180);
    next.frostPct = std::clamp(Wh_GetIntSetting(L"frost"), 20, 130);
    next.glowPct = std::clamp(Wh_GetIntSetting(L"glow"), 30, 180);
    next.darkProtectPct = std::clamp(Wh_GetIntSetting(L"darkProtect"), 50, 200);

    for (int i = 0; i < 256; ++i) {
        WindhawkUtils::StringSetting item = WindhawkUtils::StringSetting::make(L"trayExcludedApps[%d]", i);
        if (item.get()[0] == L'\0') {
            break;
        }
        next.trayExcludedApps.emplace_back(item.get());
    }

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    const bool opticalChanged =
        (next.opacityPct != g_settings.opacityPct ||
         next.frostPct != g_settings.frostPct ||
         next.glowPct != g_settings.glowPct ||
         next.darkProtectPct != g_settings.darkProtectPct);
    const bool anyChanged =
        opticalChanged ||
        next.enableTaskbar != g_settings.enableTaskbar ||
        next.enableStartMenu != g_settings.enableStartMenu ||
        next.enableTray != g_settings.enableTray ||
        next.trayExcludedApps != g_settings.trayExcludedApps;

    next.opticalGeneration = g_settings.opticalGeneration + (opticalChanged ? 1u : 0u);
    next.generation = g_settings.generation + (anyChanged ? 1u : 0u);
    g_settings = std::move(next);
    g_settingsGeneration.store(g_settings.generation, std::memory_order_release);
}

// ---------------------------------------------------------------------------
// Shared Optical Liquid Glass Engine (Single Source of Truth)
// ---------------------------------------------------------------------------

void SeparableGaussianBlur(const std::vector<float>& src, int w, int h, float radius,
                           std::vector<float>& tmp, std::vector<float>& dst,
                           bool zeroPad = false) {
    dst.resize(static_cast<size_t>(w) * h);
    if (radius < 0.05f) {
        dst = src;
        return;
    }
    int r = std::max(1, static_cast<int>(std::ceil(2.5f * radius)));
    std::vector<float> kernel(static_cast<size_t>(2 * r + 1));
    double sum = 0.0;
    double invTwoSigma2 = 1.0 / (2.0 * static_cast<double>(radius) * static_cast<double>(radius));
    for (int i = -r; i <= r; ++i) {
        double v = std::exp(-(i * i) * invTwoSigma2);
        kernel[static_cast<size_t>(i + r)] = static_cast<float>(v);
        sum += v;
    }
    float invSum = static_cast<float>(1.0 / sum);
    for (float& kv : kernel) {
        kv *= invSum;
    }

    tmp.resize(static_cast<size_t>(w) * h);
    for (int y = 0; y < h; ++y) {
        const float* row = &src[static_cast<size_t>(y) * w];
        float* outRow = &tmp[static_cast<size_t>(y) * w];
        for (int x = 0; x < w; ++x) {
            float acc = 0.0f;
            for (int k = -r; k <= r; ++k) {
                int sx = x + k;
                float val = 0.0f;
                if (sx >= 0 && sx < w) {
                    val = row[sx];
                } else if (!zeroPad) {
                    val = row[std::clamp(sx, 0, w - 1)];
                }
                acc += val * kernel[static_cast<size_t>(k + r)];
            }
            outRow[x] = acc;
        }
    }
    for (int y = 0; y < h; ++y) {
        float* outRow = &dst[static_cast<size_t>(y) * w];
        for (int x = 0; x < w; ++x) {
            float acc = 0.0f;
            for (int k = -r; k <= r; ++k) {
                int sy = y + k;
                float val = 0.0f;
                if (sy >= 0 && sy < h) {
                    val = tmp[static_cast<size_t>(sy) * w + x];
                } else if (!zeroPad) {
                    val = tmp[static_cast<size_t>(std::clamp(sy, 0, h - 1)) * w + x];
                }
                acc += val * kernel[static_cast<size_t>(k + r)];
            }
            outRow[x] = acc;
        }
    }
}

void SobelGradients(const std::vector<float>& src, int w, int h,
                    std::vector<float>& gx, std::vector<float>& gy, std::vector<float>& mag,
                    bool zeroPad = false) {
    size_t n = static_cast<size_t>(w) * h;
    gx.resize(n);
    gy.resize(n);
    mag.resize(n);
    auto sample = [&](int x, int y) noexcept -> float {
        if (x >= 0 && x < w && y >= 0 && y < h) {
            return src[static_cast<size_t>(y) * w + x];
        }
        if (zeroPad) return 0.0f;
        return src[static_cast<size_t>(std::clamp(y, 0, h - 1)) * w + std::clamp(x, 0, w - 1)];
    };
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            float dx = ((sample(x + 1, y - 1) + 2.0f * sample(x + 1, y) + sample(x + 1, y + 1)) -
                        (sample(x - 1, y - 1) + 2.0f * sample(x - 1, y) + sample(x - 1, y + 1))) * 0.125f;
            float dy = ((sample(x - 1, y + 1) + 2.0f * sample(x, y + 1) + sample(x + 1, y + 1)) -
                        (sample(x - 1, y - 1) + 2.0f * sample(x, y - 1) + sample(x + 1, y - 1))) * 0.125f;
            size_t idx = static_cast<size_t>(y) * w + x;
            gx[idx] = dx;
            gy[idx] = dy;
            mag[idx] = std::hypot(dx, dy);
        }
    }
}

inline double Sinc(double x) noexcept {
    if (std::abs(x) < 1e-8) return 1.0;
    double px = kPi * x;
    return std::sin(px) / px;
}

inline double Lanczos3Weight(double x) noexcept {
    double ax = std::abs(x);
    if (ax >= 3.0) return 0.0;
    return Sinc(x) * Sinc(x / 3.0);
}

inline double CatmullRomWeight(double x) noexcept {
    double ax = std::abs(x);
    if (ax <= 1.0) return (1.5 * ax - 2.5) * ax * ax + 1.0;
    if (ax < 2.0) return ((-0.5 * ax + 2.5) * ax - 4.0) * ax + 2.0;
    return 0.0;
}

// Takes straight RGBA channels in [0, 1], resamples in premultiplied space, and outputs straight RGBA.
void PremultipliedResizeFloat(
    const float* srcR, const float* srcG, const float* srcB, const float* srcA,
    int sw, int sh,
    std::vector<float>& dstR, std::vector<float>& dstG, std::vector<float>& dstB, std::vector<float>& dstA,
    int dw, int dh, bool useLanczos) {

    size_t srcN = static_cast<size_t>(sw) * sh;
    std::vector<float> pR(srcN), pG(srcN), pB(srcN), pA(srcN);
    for (size_t i = 0; i < srcN; ++i) {
        float a = Clamp01(srcA[i]);
        pR[i] = srcR[i] * a;
        pG[i] = srcG[i] * a;
        pB[i] = srcB[i] * a;
        pA[i] = a;
    }

    auto filterFn = useLanczos ? Lanczos3Weight : CatmullRomWeight;
    double supportBase = useLanczos ? 3.0 : 2.0;

    double scaleX = static_cast<double>(sw) / dw;
    double radiusX = scaleX > 1.0 ? supportBase * scaleX : supportBase;
    double invScaleX = scaleX > 1.0 ? (1.0 / scaleX) : 1.0;

    size_t midN = static_cast<size_t>(dw) * sh;
    std::vector<float> mR(midN), mG(midN), mB(midN), mA(midN);
    std::vector<std::vector<std::pair<int, float>>> xTaps(static_cast<size_t>(dw));
    for (int dx = 0; dx < dw; ++dx) {
        double center = (dx + 0.5) * scaleX - 0.5;
        int left = static_cast<int>(std::floor(center - radiusX));
        int right = static_cast<int>(std::ceil(center + radiusX));
        double wsum = 0.0;
        for (int sx = left; sx <= right; ++sx) {
            double w = filterFn((sx - center) * invScaleX);
            if (std::abs(w) > 1e-6) {
                xTaps[static_cast<size_t>(dx)].emplace_back(std::clamp(sx, 0, sw - 1), static_cast<float>(w));
                wsum += w;
            }
        }
        if (std::abs(wsum) > 1e-8) {
            for (auto& p : xTaps[static_cast<size_t>(dx)]) {
                p.second = static_cast<float>(p.second / wsum);
            }
        }
    }

    for (int y = 0; y < sh; ++y) {
        size_t sOff = static_cast<size_t>(y) * sw;
        size_t mOff = static_cast<size_t>(y) * dw;
        for (int dx = 0; dx < dw; ++dx) {
            float ar = 0.0f, ag = 0.0f, ab = 0.0f, aa = 0.0f;
            for (const auto& [sx, w] : xTaps[static_cast<size_t>(dx)]) {
                size_t si = sOff + static_cast<size_t>(sx);
                ar += pR[si] * w;
                ag += pG[si] * w;
                ab += pB[si] * w;
                aa += pA[si] * w;
            }
            size_t mi = mOff + static_cast<size_t>(dx);
            mR[mi] = ar;
            mG[mi] = ag;
            mB[mi] = ab;
            mA[mi] = aa;
        }
    }

    double scaleY = static_cast<double>(sh) / dh;
    double radiusY = scaleY > 1.0 ? supportBase * scaleY : supportBase;
    double invScaleY = scaleY > 1.0 ? (1.0 / scaleY) : 1.0;

    std::vector<std::vector<std::pair<int, float>>> yTaps(static_cast<size_t>(dh));
    for (int dy = 0; dy < dh; ++dy) {
        double center = (dy + 0.5) * scaleY - 0.5;
        int top = static_cast<int>(std::floor(center - radiusY));
        int bot = static_cast<int>(std::ceil(center + radiusY));
        double wsum = 0.0;
        for (int sy = top; sy <= bot; ++sy) {
            double w = filterFn((sy - center) * invScaleY);
            if (std::abs(w) > 1e-6) {
                yTaps[static_cast<size_t>(dy)].emplace_back(std::clamp(sy, 0, sh - 1), static_cast<float>(w));
                wsum += w;
            }
        }
        if (std::abs(wsum) > 1e-8) {
            for (auto& p : yTaps[static_cast<size_t>(dy)]) {
                p.second = static_cast<float>(p.second / wsum);
            }
        }
    }

    size_t dstN = static_cast<size_t>(dw) * dh;
    dstR.resize(dstN);
    dstG.resize(dstN);
    dstB.resize(dstN);
    dstA.resize(dstN);
    for (int dy = 0; dy < dh; ++dy) {
        size_t dOff = static_cast<size_t>(dy) * dw;
        for (int x = 0; x < dw; ++x) {
            float ar = 0.0f, ag = 0.0f, ab = 0.0f, aa = 0.0f;
            for (const auto& [sy, w] : yTaps[static_cast<size_t>(dy)]) {
                size_t mi = static_cast<size_t>(sy) * dw + static_cast<size_t>(x);
                ar += mR[mi] * w;
                ag += mG[mi] * w;
                ab += mB[mi] * w;
                aa += mA[mi] * w;
            }
            float a = Clamp01(aa);
            size_t di = dOff + static_cast<size_t>(x);
            dstA[di] = a;
            if (a > 1e-4f) {
                dstR[di] = Clamp01(ar / a);
                dstG[di] = Clamp01(ag / a);
                dstB[di] = Clamp01(ab / a);
            } else {
                dstR[di] = dstG[di] = dstB[di] = 0.0f;
            }
        }
    }
}

bool DownsampleStraightImageIfNeeded(RawImage& img, uint32_t maxDim) {
    if (img.width <= maxDim && img.height <= maxDim) return true;
    if (img.width == 0 || img.height == 0 || img.bgra.empty()) return false;
    int sw = static_cast<int>(img.width);
    int sh = static_cast<int>(img.height);
    double scale = std::min(static_cast<double>(maxDim) / sw, static_cast<double>(maxDim) / sh);
    int dw = std::max(8, static_cast<int>(std::lround(sw * scale)));
    int dh = std::max(8, static_cast<int>(std::lround(sh * scale)));
    size_t srcN = static_cast<size_t>(sw) * sh;
    std::vector<float> sR(srcN), sG(srcN), sB(srcN), sA(srcN);
    for (size_t i = 0; i < srcN; ++i) {
        sB[i] = img.bgra[i * 4 + 0] / 255.0f;
        sG[i] = img.bgra[i * 4 + 1] / 255.0f;
        sR[i] = img.bgra[i * 4 + 2] / 255.0f;
        sA[i] = img.bgra[i * 4 + 3] / 255.0f;
    }
    std::vector<float> dR, dG, dB, dA;
    PremultipliedResizeFloat(sR.data(), sG.data(), sB.data(), sA.data(), sw, sh,
                             dR, dG, dB, dA, dw, dh, true);
    size_t dstN = static_cast<size_t>(dw) * dh;
    img.width = static_cast<uint32_t>(dw);
    img.height = static_cast<uint32_t>(dh);
    img.bgra.resize(dstN * 4);
    for (size_t i = 0; i < dstN; ++i) {
        float oa = Clamp01(dA[i]);
        if (oa <= 1e-4f) {
            img.bgra[i * 4 + 0] = 0;
            img.bgra[i * 4 + 1] = 0;
            img.bgra[i * 4 + 2] = 0;
            img.bgra[i * 4 + 3] = 0;
        } else {
            img.bgra[i * 4 + 0] = static_cast<uint8_t>(std::min(255.0f, Clamp01(dB[i]) * 255.0f + 0.5f));
            img.bgra[i * 4 + 1] = static_cast<uint8_t>(std::min(255.0f, Clamp01(dG[i]) * 255.0f + 0.5f));
            img.bgra[i * 4 + 2] = static_cast<uint8_t>(std::min(255.0f, Clamp01(dR[i]) * 255.0f + 0.5f));
            img.bgra[i * 4 + 3] = static_cast<uint8_t>(std::min(255.0f, oa * 255.0f + 0.5f));
        }
    }
    return true;
}

void RenderOpticalLiquidGlass(const RawImage& src,
                              const OpticalSettings& cfg,
                              RawImage& out,
                              bool premultiplyOutput) {
    const int sw = static_cast<int>(src.width);
    const int sh = static_cast<int>(src.height);
    if (sw <= 0 || sh <= 0 || src.bgra.size() < static_cast<size_t>(sw) * sh * 4) {
        out = {};
        return;
    }
    size_t srcN = static_cast<size_t>(sw) * sh;

    std::vector<float> sR(srcN), sG(srcN), sB(srcN), sA(srcN);
    for (size_t i = 0; i < srcN; ++i) {
        sB[i] = src.bgra[i * 4 + 0] / 255.0f;
        sG[i] = src.bgra[i * 4 + 1] / 255.0f;
        sR[i] = src.bgra[i * 4 + 2] / 255.0f;
        sA[i] = src.bgra[i * 4 + 3] / 255.0f;
    }

    constexpr int W = kWorkSize;
    constexpr int H = kWorkSize;
    constexpr size_t N = static_cast<size_t>(W) * H;
    std::vector<float> r, g, b, a;
    if (sw == W && sh == H) {
        r = std::move(sR);
        g = std::move(sG);
        b = std::move(sB);
        a = std::move(sA);
    } else {
        bool downscale = (sw > W && sh > H);
        PremultipliedResizeFloat(sR.data(), sG.data(), sB.data(), sA.data(), sw, sh,
                                 r, g, b, a, W, H, downscale);
    }

    std::vector<float> lum(N), interiorLums;
    interiorLums.reserve(N / 2);
    double sumLum = 0.0;
    for (size_t i = 0; i < N; ++i) {
        float L = 0.2126f * r[i] + 0.7152f * g[i] + 0.0722f * b[i];
        lum[i] = L;
        if (a[i] > 0.25f) {
            interiorLums.push_back(L);
            sumLum += L;
        }
    }

    float p90 = 0.5f, p15 = 0.1f, meanL = 0.5f;
    if (!interiorLums.empty()) {
        meanL = static_cast<float>(sumLum / interiorLums.size());
        std::sort(interiorLums.begin(), interiorLums.end());
        auto pct = [&](double p) -> float {
            double pos = (p / 100.0) * (interiorLums.size() - 1);
            size_t lo = static_cast<size_t>(std::floor(pos));
            size_t hi = std::min(interiorLums.size() - 1, lo + 1);
            double frac = pos - lo;
            return static_cast<float>(interiorLums[lo] * (1.0 - frac) + interiorLums[hi] * frac);
        };
        p90 = pct(90.0);
        p15 = pct(15.0);
    }

    const bool hasDarkCutout = (p90 > 0.62f) && (p15 < 0.12f);
    const bool isDarkLogo = (meanL < 0.34f);

    const float opacityScale = cfg.opacityPct / 100.0f;
    const float frostScale = cfg.frostPct / 100.0f;
    const float glowScale = cfg.glowPct / 100.0f;
    const float darkProtectScale = cfg.darkProtectPct / 100.0f;

    const float srcScale = static_cast<float>(W) / std::max(1, std::min(sw, sh));
    const float tLow = Clamp01((srcScale - 1.0f) / 6.0f);
    const float sigma1 = 1.9f + 1.0f * tLow;
    const float sigma2 = 5.4f + 2.8f * tLow;
    const float edgeGain = 1.0f + 1.45f * tLow;
    const float gradGain = 1.0f + 2.35f * tLow;

    std::vector<float> tmp, aB1, aB2, rB, gB, bB, lB;
    SeparableGaussianBlur(a, W, H, sigma1, tmp, aB1, true);
    SeparableGaussianBlur(a, W, H, sigma2, tmp, aB2, true);
    SeparableGaussianBlur(r, W, H, 0.6f, tmp, rB, false);
    SeparableGaussianBlur(g, W, H, 0.6f, tmp, gB, false);
    SeparableGaussianBlur(b, W, H, 0.6f, tmp, bB, false);
    SeparableGaussianBlur(lum, W, H, 0.6f, tmp, lB, false);

    std::vector<float> gxs, gys, ms, dummyGx, dummyGy, gr, gg, gb, gl;
    SobelGradients(aB1, W, H, gxs, gys, ms, true);
    SobelGradients(rB, W, H, dummyGx, dummyGy, gr, false);
    SobelGradients(gB, W, H, dummyGx, dummyGy, gg, false);
    SobelGradients(bB, W, H, dummyGx, dummyGy, gb, false);
    SobelGradients(lB, W, H, dummyGx, dummyGy, gl, false);

    std::vector<float> rawGrad(N), rawGradClamped(N), gradDensity;
    for (size_t i = 0; i < N; ++i) {
        float cEdge = std::sqrt(gr[i] * gr[i] + gg[i] * gg[i] + gb[i] * gb[i]) / 1.7320508f;
        float rg = std::max(gl[i], 1.25f * cEdge) * gradGain;
        rawGrad[i] = rg;
        rawGradClamped[i] = Clamp01(rg * 4.0f);
    }
    SeparableGaussianBlur(rawGradClamped, W, H, 3.6f, tmp, gradDensity, false);

    std::vector<float> outR(N), outG(N), outB(N), outA(N);
    for (int y = 0; y < H; ++y) {
        float ny = (y / static_cast<float>(H - 1)) * 2.0f - 1.0f;
        for (int x = 0; x < W; ++x) {
            float nx = (x / static_cast<float>(W - 1)) * 2.0f - 1.0f;
            size_t i = static_cast<size_t>(y) * W + static_cast<size_t>(x);

            float ai = a[i];
            if (ai <= 1e-5f) {
                outR[i] = outG[i] = outB[i] = outA[i] = 0.0f;
                continue;
            }

            float L = lum[i];
            float cMin = std::min(r[i], std::min(g[i], b[i]));
            float cMax = std::max(r[i], std::max(g[i], b[i]));
            float chroma = cMax - cMin;
            float neutralWhite = 1.0f - Smoothstep(0.18f, 0.50f, chroma);
            float frostSignal = Smoothstep(0.45f, 0.88f, cMin) * neutralWhite;

            float bodyAlpha = 0.0f;
            if (hasDarkCutout) {
                float cutout = 1.0f - Smoothstep(0.03f, 0.22f, L);
                bodyAlpha = (0.048f + 0.080f * std::pow(Clamp01(L), 0.90f)) * (1.0f - 0.86f * cutout);
            } else if (isDarkLogo) {
                float relLum = Clamp01((L - 0.03f) / std::max(p90, 0.22f));
                bodyAlpha = 0.065f + 0.070f * std::pow(Clamp01(L), 0.85f) + 0.065f * darkProtectScale * relLum;
            } else {
                bodyAlpha = 0.050f + 0.075f * std::pow(Clamp01(L), 0.90f);
            }
            bodyAlpha = Clamp01(bodyAlpha * opacityScale);
            float frostAlpha = Clamp01(0.58f * frostScale) * std::clamp(opacityScale * 0.35f + 0.65f, 0.35f, 1.25f);
            float baseAlpha = frostAlpha * frostSignal + bodyAlpha * (1.0f - frostSignal);

            float diag = Clamp01(0.58f - 0.42f * (0.68f * nx + 0.73f * ny));
            float dxArc = nx + 0.38f;
            float dyArc = ny + 0.42f;
            float arc = std::exp(-(dxArc * dxArc + dyArc * dyArc) * 2.4f);
            float sup = hasDarkCutout ? (1.0f - Smoothstep(0.03f, 0.16f, L)) : 0.0f;
            float sheen = (0.060f * std::pow(diag, 1.7f) + 0.095f * arc) *
                          (1.0f - 0.55f * frostSignal) * (1.0f - 0.85f * sup) * glowScale;

            float edgeRaw = Clamp01((ai - aB1[i]) * 3.0f) + Clamp01((aB1[i] - aB2[i]) * 2.1f);
            float edgePlateau = Smoothstep(0.14f, 0.46f, std::min(edgeRaw * edgeGain, 1.5f));
            float edgeBand = edgePlateau * Smoothstep(0.28f, 0.80f, ai);
            float invM = 1.0f / std::max(ms[i], 1e-4f);
            float onx = -gxs[i] * invM;
            float ony = -gys[i] * invM;
            float dot = -0.70710678f * (onx + ony);
            float rim = edgeBand * (0.32f +
                                    0.72f * std::pow(Clamp01(dot), 1.10f) +
                                    0.40f * std::pow(Clamp01(-dot), 1.35f)) * glowScale;

            float seamThreshHi = 0.16f + 0.10f * Clamp01(gradDensity[i]);
            float seam = Smoothstep(0.020f, seamThreshHi, rawGrad[i]) *
                         Smoothstep(0.48f, 0.92f, ai);
            float seamLight = 0.58f * glowScale * seam * (1.0f - 0.30f * edgeBand);

            float finalA = std::min(std::max(baseAlpha + sheen + rim + seamLight, 0.0f), 0.90f) * ai;
            float spec = Clamp01(frostSignal + 0.95f * rim + 0.80f * seamLight + 0.65f * sheen);
            outR[i] = 0.94f + 0.06f * spec;
            outG[i] = 0.97f + 0.03f * spec;
            outB[i] = 1.00f;
            outA[i] = finalA;
        }
    }

    std::vector<float> finR, finG, finB, finA;
    if (sw == W && sh == H) {
        finR = std::move(outR);
        finG = std::move(outG);
        finB = std::move(outB);
        finA = std::move(outA);
    } else {
        PremultipliedResizeFloat(outR.data(), outG.data(), outB.data(), outA.data(), W, H,
                                 finR, finG, finB, finA, sw, sh, true);
    }

    out.width = src.width;
    out.height = src.height;
    out.bgra.resize(srcN * 4);
    for (size_t i = 0; i < srcN; ++i) {
        float oa = std::min(Clamp01(finA[i]), 0.90f);
        if (oa <= 1e-4f) {
            out.bgra[i * 4 + 0] = 0;
            out.bgra[i * 4 + 1] = 0;
            out.bgra[i * 4 + 2] = 0;
            out.bgra[i * 4 + 3] = 0;
        } else {
            uint8_t a8 = static_cast<uint8_t>(std::min(255.0f, oa * 255.0f + 0.5f));
            float rVal = std::max(0.94f, Clamp01(finR[i]));
            float gVal = std::max(0.97f, Clamp01(finG[i]));
            uint8_t r8 = static_cast<uint8_t>(std::min(255.0f, rVal * 255.0f + 0.5f));
            uint8_t g8 = static_cast<uint8_t>(std::min(255.0f, gVal * 255.0f + 0.5f));
            uint8_t b8 = 255u;
            if (premultiplyOutput) {
                uint32_t ua = a8;
                out.bgra[i * 4 + 0] = static_cast<uint8_t>((static_cast<uint32_t>(b8) * ua + 127u) / 255u);
                out.bgra[i * 4 + 1] = static_cast<uint8_t>((static_cast<uint32_t>(g8) * ua + 127u) / 255u);
                out.bgra[i * 4 + 2] = static_cast<uint8_t>((static_cast<uint32_t>(r8) * ua + 127u) / 255u);
                out.bgra[i * 4 + 3] = a8;
            } else {
                out.bgra[i * 4 + 0] = b8;
                out.bgra[i * 4 + 1] = g8;
                out.bgra[i * 4 + 2] = r8;
                out.bgra[i * 4 + 3] = a8;
            }
        }
    }
}

void StraightToPremul(const RawImage& straight, RawImage& outPremul) {
    outPremul.width = straight.width;
    outPremul.height = straight.height;
    size_t pxCount = static_cast<size_t>(straight.width) * straight.height;
    outPremul.bgra.resize(pxCount * 4);
    for (size_t i = 0; i < pxCount; ++i) {
        uint8_t b = straight.bgra[i * 4 + 0];
        uint8_t g = straight.bgra[i * 4 + 1];
        uint8_t r = straight.bgra[i * 4 + 2];
        uint8_t a = straight.bgra[i * 4 + 3];
        if (a == 0) {
            outPremul.bgra[i * 4 + 0] = 0;
            outPremul.bgra[i * 4 + 1] = 0;
            outPremul.bgra[i * 4 + 2] = 0;
            outPremul.bgra[i * 4 + 3] = 0;
        } else if (a == 255) {
            outPremul.bgra[i * 4 + 0] = b;
            outPremul.bgra[i * 4 + 1] = g;
            outPremul.bgra[i * 4 + 2] = r;
            outPremul.bgra[i * 4 + 3] = 255;
        } else {
            uint32_t ua = a;
            outPremul.bgra[i * 4 + 0] = static_cast<uint8_t>((static_cast<uint32_t>(b) * ua + 127u) / 255u);
            outPremul.bgra[i * 4 + 1] = static_cast<uint8_t>((static_cast<uint32_t>(g) * ua + 127u) / 255u);
            outPremul.bgra[i * 4 + 2] = static_cast<uint8_t>((static_cast<uint32_t>(r) * ua + 127u) / 255u);
            outPremul.bgra[i * 4 + 3] = a;
        }
    }
}

void PremulBytesToStraight(const BYTE* src, uint32_t w, uint32_t h,
                           RawImage& outStraight, size_t& outNonZeroAlpha) {
    outNonZeroAlpha = 0;
    outStraight.width = w;
    outStraight.height = h;
    size_t pxCount = static_cast<size_t>(w) * h;
    outStraight.bgra.resize(pxCount * 4);
    for (size_t i = 0; i < pxCount; ++i) {
        uint8_t b = src[i * 4 + 0];
        uint8_t g = src[i * 4 + 1];
        uint8_t r = src[i * 4 + 2];
        uint8_t a = src[i * 4 + 3];
        if (a == 0) {
            outStraight.bgra[i * 4 + 0] = 0;
            outStraight.bgra[i * 4 + 1] = 0;
            outStraight.bgra[i * 4 + 2] = 0;
            outStraight.bgra[i * 4 + 3] = 0;
        } else {
            ++outNonZeroAlpha;
            if (a == 255) {
                outStraight.bgra[i * 4 + 0] = b;
                outStraight.bgra[i * 4 + 1] = g;
                outStraight.bgra[i * 4 + 2] = r;
                outStraight.bgra[i * 4 + 3] = 255;
            } else {
                uint32_t ua = a;
                outStraight.bgra[i * 4 + 0] = static_cast<uint8_t>(std::min<uint32_t>(255u, (static_cast<uint32_t>(b) * 255u + ua / 2u) / ua));
                outStraight.bgra[i * 4 + 1] = static_cast<uint8_t>(std::min<uint32_t>(255u, (static_cast<uint32_t>(g) * 255u + ua / 2u) / ua));
                outStraight.bgra[i * 4 + 2] = static_cast<uint8_t>(std::min<uint32_t>(255u, (static_cast<uint32_t>(r) * 255u + ua / 2u) / ua));
                outStraight.bgra[i * 4 + 3] = a;
            }
        }
    }
}

bool ExtractStraightFromBuffer(const wss::IBuffer& buf, uint32_t w, uint32_t h,
                               bool isPremul, uint32_t maxAllowedPx,
                               bool downsampleToWorkSize, RawImage& outStraight) {
    if (!buf || w == 0 || h == 0 || w > maxAllowedPx || h > maxAllowedPx) return false;
    static constexpr GUID kIBufferByteAccessIid = {
        0x905a0fef, 0xbc53, 0x11df, {0x8c, 0x49, 0x00, 0x1e, 0x4f, 0xc6, 0x86, 0xda}};
    winrt::com_ptr<::Windows::Storage::Streams::IBufferByteAccess> access;
    IUnknown* rawBuf = reinterpret_cast<IUnknown*>(winrt::get_abi(buf));
    if (!rawBuf || FAILED(rawBuf->QueryInterface(kIBufferByteAccessIid, reinterpret_cast<void**>(access.put()))) || !access) {
        return false;
    }
    BYTE* pixels = nullptr;
    if (FAILED(access->Buffer(&pixels)) || !pixels) return false;
    uint64_t expected = static_cast<uint64_t>(w) * h * 4ull;
    if (static_cast<uint64_t>(buf.Length()) < expected) return false;
    size_t nonZero = 0;
    if (isPremul) {
        PremulBytesToStraight(pixels, w, h, outStraight, nonZero);
    } else {
        outStraight.width = w;
        outStraight.height = h;
        outStraight.bgra.assign(pixels, pixels + expected);
        for (size_t i = 3; i < expected; i += 4) {
            if (pixels[i] > 0) ++nonZero;
        }
    }
    if (nonZero < 4) return false;
    if (downsampleToWorkSize) {
        return DownsampleStraightImageIfNeeded(outStraight, kWorkSize);
    }
    return true;
}

wgi::SoftwareBitmap MakePremulSoftwareBitmap(const RawImage& premul) {
    if (premul.width == 0 || premul.height == 0 || premul.bgra.empty()) return nullptr;
    try {
        uint32_t bytes = static_cast<uint32_t>(premul.bgra.size());
        wss::Buffer buf(bytes);
        buf.Length(bytes);
        static constexpr GUID kIBufferByteAccessIid = {
            0x905a0fef, 0xbc53, 0x11df, {0x8c, 0x49, 0x00, 0x1e, 0x4f, 0xc6, 0x86, 0xda}};
        winrt::com_ptr<::Windows::Storage::Streams::IBufferByteAccess> access;
        IUnknown* rawBuf = reinterpret_cast<IUnknown*>(winrt::get_abi(buf));
        if (!rawBuf || FAILED(rawBuf->QueryInterface(kIBufferByteAccessIid, reinterpret_cast<void**>(access.put()))) || !access) {
            return nullptr;
        }
        BYTE* dst = nullptr;
        if (FAILED(access->Buffer(&dst)) || !dst) return nullptr;
        std::memcpy(dst, premul.bgra.data(), bytes);
        return wgi::SoftwareBitmap::CreateCopyFromBuffer(
            buf, wgi::BitmapPixelFormat::Bgra8,
            static_cast<int32_t>(premul.width), static_cast<int32_t>(premul.height),
            wgi::BitmapAlphaMode::Premultiplied);
    } catch (...) {
        return nullptr;
    }
}

// ---------------------------------------------------------------------------
// Shared Win32 Window & UI Thread Dispatch Helpers
// ---------------------------------------------------------------------------

using RunFromWindowThreadProc_t = void(WINAPI*)(void* param);

bool RunFromWindowThread(HWND window, RunFromWindowThreadProc_t proc, void* param) {
    if (!window || !IsWindow(window)) return false;
    static const UINT msgId = RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    struct Payload {
        RunFromWindowThreadProc_t fn;
        void* p;
    };
    DWORD tid = GetWindowThreadProcessId(window, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) {
        proc(param);
        return true;
    }
    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wp, LPARAM lp) -> LRESULT {
            if (code == HC_ACTION) {
                const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lp);
                if (cwp && cwp->message == msgId && cwp->lParam) {
                    auto* pl = reinterpret_cast<Payload*>(cwp->lParam);
                    pl->fn(pl->p);
                }
            }
            return CallNextHookEx(nullptr, code, wp, lp);
        },
        nullptr, tid);
    if (!hook) return false;
    Payload pl{proc, param};
    SendMessageW(window, msgId, 0, reinterpret_cast<LPARAM>(&pl));
    UnhookWindowsHookEx(hook);
    return true;
}

std::vector<HWND> EnumCurrentProcessTaskbarWindows() {
    std::vector<HWND> out;
    struct Ctx {
        DWORD pid;
        std::vector<HWND>* list;
    } ctx{GetCurrentProcessId(), &out};
    EnumWindows(
        [](HWND hWnd, LPARAM lp) -> BOOL {
            auto* c = reinterpret_cast<Ctx*>(lp);
            DWORD pid = 0;
            if (!GetWindowThreadProcessId(hWnd, &pid) || pid != c->pid) return TRUE;
            WCHAR cls[48]{};
            if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) > 0) {
                if (_wcsicmp(cls, L"Shell_TrayWnd") == 0) {
                    c->list->insert(c->list->begin(), hWnd);
                } else if (_wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
                    c->list->push_back(hWnd);
                }
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
    return out;
}

}  // namespace lg

// ===========================================================================
// Subsystem 1: Taskbar App Icons (explorer.exe / Taskbar.View.dll)
// ===========================================================================

namespace taskbar {

struct ButtonRecord {
    winrt::weak_ref<wux::FrameworkElement> weakFe;
    std::vector<uint8_t> origStreamBytes;
    uint64_t origStreamHash = 0;
    uint64_t lastGlassPngHash = 0;
    uint32_t appliedGeneration = 0;
    bool captureInFlight = false;
    uint32_t captureAttemptedGen = 0;
};

struct FrameEntry {
    winrt::weak_ref<wux::FrameworkElement> frame;
    uint32_t sweptGen = 0;
};

struct PixKeepEntry {
    uint64_t token = 0;
    wf::IAsyncAction renderOp{nullptr};
    wf::IAsyncOperation<wss::IBuffer> pixOp{nullptr};
};

std::mutex g_stateMutex;
std::atomic<bool> g_initialized{false};
std::atomic<bool> g_hasTaskListButtonIid{false};
GUID g_iidTaskListButton{};

std::vector<FrameEntry> g_frameEntries;
std::unordered_map<void*, ButtonRecord> g_buttons;
lg::BoundedLruCache<std::vector<uint8_t>> g_lru(64, lg::kMaxCacheBytes);

std::atomic<uint32_t> g_lastSweepGeneration{0};
std::atomic<size_t> g_sweptFrameCount{0};
std::atomic<size_t> g_targetTaskbarCount{1};
std::atomic<uint64_t> g_pixTokenSeq{0};

std::mutex g_pixKeepMutex;
std::vector<PixKeepEntry> g_pixKeepAlive;

thread_local bool t_inPutIconOverride = false;

using TaskListButton_put_Icon_t = int(WINAPI*)(void* pThis, void* value);
using TaskListButton_get_Icon_t = int(WINAPI*)(void* pThis, void** outValue);
using TaskListButton_OnApplyTemplate_t = int(WINAPI*)(void* pThis);
using TaskListButton_put_IsActive_t = int(WINAPI*)(void* pThis, bool value);
using FrameElement_ArrangeOverride_t = int(WINAPI*)(void* pThis, wf::Size size, wf::Size* pReturnSize);
using TaskbarFrame_MeasureOverride_t = int32_t(WINAPI*)(void* pThis, wf::Size size, wf::Size* pReturnSize);

TaskListButton_put_Icon_t TaskListButton_put_Icon_Original = nullptr;
TaskListButton_get_Icon_t TaskListButton_get_Icon_Raw = nullptr;
TaskListButton_OnApplyTemplate_t TaskListButton_OnApplyTemplate_Original = nullptr;
TaskListButton_put_IsActive_t TaskListButton_put_IsActive_Original = nullptr;
FrameElement_ArrangeOverride_t TaskListButton_ArrangeOverride_Original = nullptr;
TaskbarFrame_MeasureOverride_t TaskbarFrame_MeasureOverride_Original = nullptr;

winrt::com_ptr<IWICImagingFactory> CreateWicFactory() {
    winrt::com_ptr<IWICImagingFactory> factory;
    if (FAILED(CoCreateInstance(
            CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
            IID_PPV_ARGS(factory.put())))) {
        return nullptr;
    }
    return factory;
}

bool ReadStreamToBytes(IUnknown* rasUnknown, std::vector<uint8_t>& outBytes) {
    outBytes.clear();
    if (!rasUnknown) return false;
    try {
        wss::IRandomAccessStream ras{nullptr};
        if (FAILED(rasUnknown->QueryInterface(
                winrt::guid_of<wss::IRandomAccessStream>(), winrt::put_abi(ras))) || !ras) {
            return false;
        }
        wss::IRandomAccessStream cloned = ras.CloneStream();
        if (!cloned) cloned = ras;
        uint64_t sz = cloned.Size();
        if (sz == 0 || sz > 16ull * 1024ull * 1024ull) return false;

        winrt::com_ptr<IStream> comStream;
        if (FAILED(CreateStreamOverRandomAccessStream(
                reinterpret_cast<IUnknown*>(winrt::get_abi(cloned)),
                IID_PPV_ARGS(comStream.put()))) || !comStream) {
            return false;
        }
        LARGE_INTEGER zero{};
        comStream->Seek(zero, STREAM_SEEK_SET, nullptr);
        outBytes.resize(static_cast<size_t>(sz));
        size_t offset = 0;
        while (offset < outBytes.size()) {
            ULONG chunk = static_cast<ULONG>(std::min<size_t>(outBytes.size() - offset, 65536));
            ULONG readNow = 0;
            HRESULT hr = comStream->Read(outBytes.data() + offset, chunk, &readNow);
            if (FAILED(hr) || readNow == 0) break;
            offset += readNow;
        }
        outBytes.resize(offset);
        return !outBytes.empty();
    } catch (...) {
        return false;
    }
}

bool BytesToRandomAccessStream(const std::vector<uint8_t>& bytes, wss::IRandomAccessStream& outRas) {
    outRas = nullptr;
    if (bytes.empty()) return false;
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes.size());
    if (!hMem) return false;
    void* locked = GlobalLock(hMem);
    if (!locked) {
        GlobalFree(hMem);
        return false;
    }
    std::memcpy(locked, bytes.data(), bytes.size());
    GlobalUnlock(hMem);

    winrt::com_ptr<IStream> memStream;
    if (FAILED(CreateStreamOnHGlobal(hMem, TRUE, memStream.put())) || !memStream) {
        GlobalFree(hMem);
        return false;
    }
    HRESULT hr = CreateRandomAccessStreamOverStream(
        memStream.get(), BSOS_DEFAULT,
        winrt::guid_of<wss::IRandomAccessStream>(),
        winrt::put_abi(outRas));
    return SUCCEEDED(hr) && outRas != nullptr;
}

bool DecodeBytesToRawBgra(const std::vector<uint8_t>& bytes, lg::RawImage& outImg) {
    outImg = {};
    winrt::com_ptr<IWICImagingFactory> wic = CreateWicFactory();
    if (!wic || bytes.empty()) return false;

    winrt::com_ptr<IWICStream> wicStream;
    if (FAILED(wic->CreateStream(wicStream.put())) || !wicStream) return false;
    if (FAILED(wicStream->InitializeFromMemory(
            const_cast<BYTE*>(bytes.data()), static_cast<DWORD>(bytes.size())))) {
        return false;
    }
    winrt::com_ptr<IWICBitmapDecoder> decoder;
    if (FAILED(wic->CreateDecoderFromStream(
            wicStream.get(), nullptr, WICDecodeMetadataCacheOnLoad, decoder.put())) || !decoder) {
        return false;
    }
    UINT frameCount = 0;
    if (FAILED(decoder->GetFrameCount(&frameCount)) || frameCount == 0) return false;

    winrt::com_ptr<IWICBitmapFrameDecode> bestFrame;
    UINT bestW = 0, bestH = 0;
    for (UINT i = 0; i < frameCount; ++i) {
        winrt::com_ptr<IWICBitmapFrameDecode> fr;
        if (SUCCEEDED(decoder->GetFrame(i, fr.put())) && fr) {
            UINT w = 0, h = 0;
            if (SUCCEEDED(fr->GetSize(&w, &h)) && (w * h >= bestW * bestH)) {
                bestW = w;
                bestH = h;
                bestFrame = fr;
            }
        }
    }
    if (!bestFrame || bestW == 0 || bestH == 0 || bestW > 2048 || bestH > 2048) return false;

    winrt::com_ptr<IWICFormatConverter> converter;
    if (FAILED(wic->CreateFormatConverter(converter.put())) || !converter) return false;
    if (FAILED(converter->Initialize(
            bestFrame.get(), GUID_WICPixelFormat32bppBGRA,
            WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom))) {
        return false;
    }

    outImg.width = bestW;
    outImg.height = bestH;
    outImg.bgra.resize(static_cast<size_t>(bestW) * bestH * 4);
    return SUCCEEDED(converter->CopyPixels(
        nullptr, bestW * 4, static_cast<UINT>(outImg.bgra.size()), outImg.bgra.data()));
}

bool EncodeRawBgraToPng(const lg::RawImage& img, std::vector<uint8_t>& outPng) {
    outPng.clear();
    winrt::com_ptr<IWICImagingFactory> wic = CreateWicFactory();
    if (!wic || img.width == 0 || img.height == 0 || img.bgra.empty()) return false;

    winrt::com_ptr<IStream> comStream;
    if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, comStream.put())) || !comStream) return false;
    winrt::com_ptr<IWICBitmapEncoder> encoder;
    if (FAILED(wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, encoder.put())) || !encoder) return false;
    if (FAILED(encoder->Initialize(comStream.get(), WICBitmapEncoderNoCache))) return false;
    winrt::com_ptr<IWICBitmapFrameEncode> frame;
    if (FAILED(encoder->CreateNewFrame(frame.put(), nullptr)) || !frame) return false;
    if (FAILED(frame->Initialize(nullptr))) return false;
    if (FAILED(frame->SetSize(img.width, img.height))) return false;
    WICPixelFormatGUID fmt = GUID_WICPixelFormat32bppBGRA;
    if (FAILED(frame->SetPixelFormat(&fmt))) return false;
    if (FAILED(frame->WritePixels(
            img.height, img.width * 4, static_cast<UINT>(img.bgra.size()),
            const_cast<BYTE*>(img.bgra.data())))) {
        return false;
    }
    if (FAILED(frame->Commit()) || FAILED(encoder->Commit())) return false;

    STATSTG stat{};
    if (FAILED(comStream->Stat(&stat, STATFLAG_NONAME))) return false;
    uint64_t sz = stat.cbSize.QuadPart;
    if (sz == 0 || sz > 16ull * 1024ull * 1024ull) return false;

    LARGE_INTEGER zero{};
    comStream->Seek(zero, STREAM_SEEK_SET, nullptr);
    outPng.resize(static_cast<size_t>(sz));
    ULONG readBytes = 0;
    if (FAILED(comStream->Read(outPng.data(), static_cast<ULONG>(sz), &readBytes)) || readBytes != sz) {
        outPng.clear();
        return false;
    }
    return true;
}

bool TransformBytesWithLru(const std::vector<uint8_t>& origBytes,
                           const lg::OpticalSettings& cfg,
                           std::vector<uint8_t>& outPngBytes,
                           uint64_t& outPngHash) {
    outPngBytes.clear();
    outPngHash = 0;

    lg::RawImage decoded;
    if (!DecodeBytesToRawBgra(origBytes, decoded)) return false;

    uint64_t pixHash = lg::Fnv1a64(decoded.bgra.data(), decoded.bgra.size());
    lg::CacheKey key{pixHash, decoded.width, decoded.height, cfg.opticalGeneration};

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_lru.Get(key, outPngBytes, outPngHash)) {
            return true;
        }
    }

    lg::RawImage rendered;
    lg::RenderOpticalLiquidGlass(decoded, cfg, rendered, false);
    if (!EncodeRawBgraToPng(rendered, outPngBytes)) return false;
    outPngHash = lg::Fnv1a64(outPngBytes.data(), outPngBytes.size());

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_lru.Put(key, outPngBytes, outPngHash, outPngBytes.size());
    }
    return true;
}

bool ResolveComInterfaceSlot(IUnknown* obj,
                             IUnknown* knownPtr,
                             const void* const* rawTargets,
                             size_t targetCount,
                             GUID& outIid) {
    if (!obj) return false;
    wf::IInspectable insp{nullptr};
    if (FAILED(obj->QueryInterface(winrt::guid_of<wf::IInspectable>(), winrt::put_abi(insp))) || !insp) {
        return false;
    }
    auto* abiInsp = reinterpret_cast<winrt::impl::inspectable_abi*>(winrt::get_abi(insp));
    uint32_t iidCount = 0;
    winrt::guid* iids = nullptr;
    if (!abiInsp || FAILED(abiInsp->GetIids(&iidCount, &iids)) || !iids) return false;

    bool found = false;
    int bestSlot = 96;
    GUID resolved{};
    for (uint32_t i = 0; i < iidCount; ++i) {
        winrt::com_ptr<IUnknown> probe;
        REFIID riid = *reinterpret_cast<const GUID*>(&iids[i]);
        if (SUCCEEDED(obj->QueryInterface(riid, reinterpret_cast<void**>(probe.put()))) && probe) {
            if (knownPtr && probe.get() == knownPtr) {
                resolved = riid;
                found = true;
                break;
            }
            if (!knownPtr && rawTargets && targetCount > 0) {
                void** vtbl = *reinterpret_cast<void***>(probe.get());
                if (vtbl) {
                    bool matchedThisIid = false;
                    for (int slot = 6; slot < bestSlot; ++slot) {
                        if (!vtbl[slot]) break;
                        for (size_t t = 0; t < targetCount; ++t) {
                            if (rawTargets[t] && vtbl[slot] == rawTargets[t]) {
                                bestSlot = slot;
                                resolved = riid;
                                found = true;
                                matchedThisIid = true;
                                break;
                            }
                        }
                        if (matchedThisIid) break;
                    }
                }
            }
        }
    }
    CoTaskMemFree(iids);
    if (found) outIid = resolved;
    return found;
}

bool EnsureTaskListButtonIid(IUnknown* anyButtonComPtr, IUnknown* knownItbPtr) {
    if (g_hasTaskListButtonIid.load(std::memory_order_acquire)) return true;
    GUID resolved{};
    const void* rawTarget = reinterpret_cast<const void*>(TaskListButton_get_Icon_Raw);
    if (!ResolveComInterfaceSlot(anyButtonComPtr, knownItbPtr, &rawTarget, 1, resolved)) {
        return false;
    }
    std::lock_guard<std::mutex> lock(g_stateMutex);
    if (!g_hasTaskListButtonIid.load()) {
        g_iidTaskListButton = resolved;
        g_hasTaskListButtonIid.store(true, std::memory_order_release);
    }
    return true;
}

void ApplyOrCaptureButton(const wux::FrameworkElement& btnFe, const lg::OpticalSettings& cfg);

wuxc::Image FindIconImageInButton(const wux::FrameworkElement& btnFe) {
    if (!btnFe) return nullptr;
    try {
        if (auto named = btnFe.FindName(L"Icon")) {
            if (auto img = named.try_as<wuxc::Image>()) return img;
        }
        std::vector<wux::DependencyObject> queue;
        queue.push_back(btnFe);
        for (size_t qi = 0; qi < queue.size() && queue.size() < 40; ++qi) {
            int cc = wuxm::VisualTreeHelper::GetChildrenCount(queue[qi]);
            for (int ci = 0; ci < cc && queue.size() < 40; ++ci) {
                auto ch = wuxm::VisualTreeHelper::GetChild(queue[qi], ci);
                if (!ch) continue;
                if (auto img = ch.try_as<wuxc::Image>()) {
                    if (img.Name() == L"Icon") return img;
                }
                queue.push_back(ch);
            }
        }
    } catch (...) {
    }
    return nullptr;
}

void ClearCaptureInFlight(void* key) {
    std::lock_guard<std::mutex> lock(g_stateMutex);
    auto it = g_buttons.find(key);
    if (it != g_buttons.end()) {
        it->second.captureInFlight = false;
    }
}

void ScheduleColdButtonCapture(const wux::FrameworkElement& btnFe, void* key, const lg::OpticalSettings& cfg) {
    if (!btnFe || !key || !cfg.enableTaskbar || lg::g_unloading.load(std::memory_order_acquire)) return;
    wuxc::Image iconImg = FindIconImageInButton(btnFe);
    if (!iconImg) return;
    try {
        if (iconImg.Visibility() != wux::Visibility::Visible ||
            iconImg.ActualWidth() < 4.0 || iconImg.ActualHeight() < 4.0 || !iconImg.Source()) {
            return;
        }
        int32_t targetPx = 0;
        if (auto bmpSrc = iconImg.Source().try_as<wuxmi::BitmapSource>()) {
            int32_t maxDim = std::max(bmpSrc.PixelWidth(), bmpSrc.PixelHeight());
            if (maxDim >= 64) {
                targetPx = std::clamp(maxDim, 64, 128);
            }
        }

        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            auto& rec = g_buttons[key];
            rec.weakFe = winrt::make_weak(btnFe);
            if (!rec.origStreamBytes.empty() || rec.captureInFlight || rec.captureAttemptedGen == cfg.generation) {
                return;
            }
            rec.captureInFlight = true;
            rec.captureAttemptedGen = cfg.generation;
        }

        auto disp = btnFe.Dispatcher();
        if (!disp) {
            ClearCaptureInFlight(key);
            return;
        }
        auto weakBtn = winrt::make_weak(btnFe);
        auto weakImg = winrt::make_weak(iconImg);
        auto opGuard = lg::MakeAsyncOpGuard();

        disp.RunAsync(wuc::CoreDispatcherPriority::Normal, [weakBtn, weakImg, key, targetPx, opGuard]() {
            if (lg::g_unloading.load(std::memory_order_acquire)) {
                ClearCaptureInFlight(key);
                return;
            }
            try {
                auto fe = weakBtn.get();
                auto img = weakImg.get();
                if (!fe || !img) {
                    ClearCaptureInFlight(key);
                    return;
                }
                lg::OpticalSettings curCfg = lg::GetSettingsSnapshot();
                bool alreadyHave = false;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    auto it = g_buttons.find(key);
                    if (it != g_buttons.end() && !it->second.origStreamBytes.empty()) {
                        alreadyHave = true;
                        it->second.captureInFlight = false;
                    }
                }
                if (alreadyHave) {
                    ApplyOrCaptureButton(fe, curCfg);
                    return;
                }
                if (!curCfg.enableTaskbar ||
                    img.Visibility() != wux::Visibility::Visible ||
                    img.ActualWidth() < 4.0 || img.ActualHeight() < 4.0 || !img.Source()) {
                    ClearCaptureInFlight(key);
                    return;
                }

                wuxmi::RenderTargetBitmap rtb;
                uint64_t opToken = g_pixTokenSeq.fetch_add(1, std::memory_order_relaxed) + 1;
                auto renderOp = (targetPx > 0) ? rtb.RenderAsync(img, targetPx, 0) : rtb.RenderAsync(img);
                {
                    std::lock_guard<std::mutex> lk(g_pixKeepMutex);
                    g_pixKeepAlive.push_back(PixKeepEntry{opToken, renderOp, nullptr});
                }
                auto removeKeep = [opToken]() {
                    std::lock_guard<std::mutex> lk(g_pixKeepMutex);
                    for (size_t i = 0; i < g_pixKeepAlive.size(); ++i) {
                        if (g_pixKeepAlive[i].token == opToken) {
                            g_pixKeepAlive[i] = std::move(g_pixKeepAlive.back());
                            g_pixKeepAlive.pop_back();
                            break;
                        }
                    }
                };
                renderOp.Completed([weakBtn, key, rtb, opGuard, opToken, removeKeep](wf::IAsyncAction const&, wf::AsyncStatus status) {
                    if (lg::g_unloading.load(std::memory_order_acquire) || status != wf::AsyncStatus::Completed) {
                        removeKeep();
                        ClearCaptureInFlight(key);
                        return;
                    }
                    try {
                        int32_t pw = rtb.PixelWidth();
                        int32_t ph = rtb.PixelHeight();
                        if (pw <= 0 || ph <= 0 || pw > 512 || ph > 512) {
                            removeKeep();
                            ClearCaptureInFlight(key);
                            return;
                        }
                        auto pixOp = rtb.GetPixelsAsync();
                        {
                            std::lock_guard<std::mutex> lk(g_pixKeepMutex);
                            for (auto& entry : g_pixKeepAlive) {
                                if (entry.token == opToken) {
                                    entry.pixOp = pixOp;
                                    break;
                                }
                            }
                        }
                        pixOp.Completed([weakBtn, key, pw, ph, rtb, opGuard, removeKeep](
                                            wf::IAsyncOperation<wss::IBuffer> const& op, wf::AsyncStatus pstatus) {
                            removeKeep();
                            if (lg::g_unloading.load(std::memory_order_acquire) || pstatus != wf::AsyncStatus::Completed) {
                                ClearCaptureInFlight(key);
                                return;
                            }
                            try {
                                wss::IBuffer buf = op.GetResults();
                                lg::RawImage cap;
                                std::vector<uint8_t> pngBytes;
                                if (!lg::ExtractStraightFromBuffer(
                                        buf, static_cast<uint32_t>(pw), static_cast<uint32_t>(ph),
                                        true, 512, false, cap) ||
                                    !EncodeRawBgraToPng(cap, pngBytes) || pngBytes.empty()) {
                                    ClearCaptureInFlight(key);
                                    return;
                                }
                                uint64_t h = lg::Fnv1a64(pngBytes.data(), pngBytes.size());
                                lg::OpticalSettings applyCfg = lg::GetSettingsSnapshot();
                                {
                                    std::lock_guard<std::mutex> lock(g_stateMutex);
                                    auto& rec = g_buttons[key];
                                    rec.captureInFlight = false;
                                    if (rec.origStreamBytes.empty() && h != rec.lastGlassPngHash) {
                                        rec.origStreamBytes = std::move(pngBytes);
                                        rec.origStreamHash = h;
                                    }
                                }

                                auto fe = weakBtn.get();
                                if (!fe || lg::g_unloading.load(std::memory_order_acquire)) return;
                                auto btnDisp = fe.Dispatcher();
                                if (btnDisp && !btnDisp.HasThreadAccess()) {
                                    btnDisp.RunAsync(wuc::CoreDispatcherPriority::Normal, [weakBtn, opGuard]() {
                                        if (lg::g_unloading.load(std::memory_order_acquire)) return;
                                        if (auto feUi = weakBtn.get()) {
                                            ApplyOrCaptureButton(feUi, lg::GetSettingsSnapshot());
                                        }
                                    });
                                } else {
                                    ApplyOrCaptureButton(fe, applyCfg);
                                }
                            } catch (...) {
                                ClearCaptureInFlight(key);
                            }
                        });
                    } catch (...) {
                        removeKeep();
                        ClearCaptureInFlight(key);
                    }
                });
            } catch (...) {
                ClearCaptureInFlight(key);
            }
        });
    } catch (...) {
        ClearCaptureInFlight(key);
    }
}

bool QueryTaskListButtonInterface(const wux::FrameworkElement& fe, winrt::com_ptr<IUnknown>& outItb) {
    outItb = nullptr;
    if (!fe) return false;
    IUnknown* unk = reinterpret_cast<IUnknown*>(winrt::get_abi(fe));
    if (!unk || !EnsureTaskListButtonIid(unk, nullptr)) return false;
    return SUCCEEDED(unk->QueryInterface(g_iidTaskListButton, reinterpret_cast<void**>(outItb.put()))) && outItb;
}

void RecordTaskbarFrame(const wux::FrameworkElement& anyEl) {
    if (!anyEl) return;
    try {
        wux::DependencyObject cur = anyEl;
        while (cur) {
            auto fe = cur.try_as<wux::FrameworkElement>();
            if (fe && winrt::get_class_name(fe) == L"Taskbar.TaskbarFrame") {
                std::erase_if(g_frameEntries, [](const auto& e) { return !e.frame.get(); });
                bool exists = false;
                for (const auto& e : g_frameEntries) {
                    if (e.frame.get() == fe) {
                        exists = true;
                        break;
                    }
                }
                if (!exists) {
                    g_frameEntries.push_back(FrameEntry{winrt::make_weak(fe), 0});
                }
                break;
            }
            cur = wuxm::VisualTreeHelper::GetParent(cur);
        }
    } catch (...) {
    }
}

void CallPutIconOriginal(void* itbPtr, const std::vector<uint8_t>& streamBytes) {
    if (!itbPtr || !TaskListButton_put_Icon_Original || streamBytes.empty()) return;
    wss::IRandomAccessStream ras{nullptr};
    if (!BytesToRandomAccessStream(streamBytes, ras) || !ras) return;
    t_inPutIconOverride = true;
    TaskListButton_put_Icon_Original(itbPtr, winrt::get_abi(ras));
    t_inPutIconOverride = false;
}

void ApplyOrCaptureButton(const wux::FrameworkElement& btnFe, const lg::OpticalSettings& cfg) {
    if (!btnFe || !TaskListButton_put_Icon_Original) return;

    winrt::com_ptr<IUnknown> itb;
    if (!QueryTaskListButtonInterface(btnFe, itb)) return;
    void* key = lg::GetCanonicalUnknown(itb.get());
    if (!key) return;

    std::vector<uint8_t> origBytes;
    bool needApply = false;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        auto it = g_buttons.find(key);
        if (it != g_buttons.end() && !it->second.origStreamBytes.empty()) {
            origBytes = it->second.origStreamBytes;
            if (cfg.enableTaskbar && !lg::g_unloading.load()) {
                needApply = (it->second.appliedGeneration != cfg.generation);
            } else {
                needApply = (it->second.appliedGeneration != 0);
            }
        }
    }

    if (origBytes.empty()) {
        std::vector<uint8_t> curBytes;
        if (TaskListButton_get_Icon_Raw) {
            void* rawStreamAbi = nullptr;
            if (SUCCEEDED(TaskListButton_get_Icon_Raw(itb.get(), &rawStreamAbi)) && rawStreamAbi) {
                winrt::com_ptr<IUnknown> streamRef;
                streamRef.attach(reinterpret_cast<IUnknown*>(rawStreamAbi));
                ReadStreamToBytes(streamRef.get(), curBytes);
            }
        }
        if (!curBytes.empty()) {
            uint64_t h = lg::Fnv1a64(curBytes.data(), curBytes.size());
            std::lock_guard<std::mutex> lock(g_stateMutex);
            auto& rec = g_buttons[key];
            rec.weakFe = winrt::make_weak(btnFe);
            if (rec.origStreamBytes.empty() && h != rec.lastGlassPngHash) {
                rec.origStreamBytes = std::move(curBytes);
                rec.origStreamHash = h;
            }
            origBytes = rec.origStreamBytes;
            needApply = cfg.enableTaskbar && !lg::g_unloading.load() && (rec.appliedGeneration != cfg.generation);
        } else if (cfg.enableTaskbar && !lg::g_unloading.load()) {
            ScheduleColdButtonCapture(btnFe, key, cfg);
        }
    }

    if (origBytes.empty() || !needApply) return;

    if (!cfg.enableTaskbar || lg::g_unloading.load()) {
        CallPutIconOriginal(itb.get(), origBytes);
        std::lock_guard<std::mutex> lock(g_stateMutex);
        auto it = g_buttons.find(key);
        if (it != g_buttons.end()) {
            it->second.appliedGeneration = 0;
        }
        return;
    }

    std::vector<uint8_t> pngBytes;
    uint64_t pngHash = 0;
    if (TransformBytesWithLru(origBytes, cfg, pngBytes, pngHash)) {
        CallPutIconOriginal(itb.get(), pngBytes);
        std::lock_guard<std::mutex> lock(g_stateMutex);
        auto it = g_buttons.find(key);
        if (it != g_buttons.end()) {
            it->second.weakFe = winrt::make_weak(btnFe);
            it->second.lastGlassPngHash = pngHash;
            it->second.appliedGeneration = cfg.generation;
        }
    }
}

void WalkButtonsInSubtree(const wux::DependencyObject& node, const lg::OpticalSettings& cfg) {
    if (!node) return;
    try {
        if (winrt::get_class_name(node) == L"Taskbar.TaskListButton") {
            if (auto btnFe = node.try_as<wux::FrameworkElement>()) {
                ApplyOrCaptureButton(btnFe, cfg);
            }
            return;
        }
        int c = wuxm::VisualTreeHelper::GetChildrenCount(node);
        for (int i = 0; i < c; ++i) {
            if (auto ch = wuxm::VisualTreeHelper::GetChild(node, i)) {
                WalkButtonsInSubtree(ch, cfg);
            }
        }
    } catch (...) {
    }
}

void SweepRecordedFramesForGen(const lg::OpticalSettings& cfg) {
    if (!cfg.enableTaskbar || lg::g_unloading.load()) return;
    std::erase_if(g_frameEntries, [](const auto& e) { return !e.frame.get(); });
    std::vector<wux::FrameworkElement> toSweep;
    size_t alreadySwept = 0;
    for (auto& e : g_frameEntries) {
        auto fr = e.frame.get();
        if (!fr) continue;
        if (e.sweptGen != cfg.generation) {
            e.sweptGen = cfg.generation;
            toSweep.push_back(std::move(fr));
        } else {
            ++alreadySwept;
        }
    }
    for (const auto& fr : toSweep) {
        WalkButtonsInSubtree(fr, cfg);
    }
    g_sweptFrameCount.store(alreadySwept + toSweep.size(), std::memory_order_release);
    g_lastSweepGeneration.store(cfg.generation, std::memory_order_release);
}

void ReapplyOrRestoreAllTrackedOnUiThread(bool restoreOnly) {
    lg::OpticalSettings cfg = lg::GetSettingsSnapshot();
    if (restoreOnly) cfg.enableTaskbar = false;

    std::vector<std::pair<void*, ButtonRecord>> snapshot;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        std::erase_if(g_buttons, [](const auto& kv) { return !kv.second.weakFe.get(); });
        snapshot.reserve(g_buttons.size());
        for (const auto& kv : g_buttons) {
            snapshot.push_back(kv);
        }
    }

    for (auto& [key, rec] : snapshot) {
        if (auto fe = rec.weakFe.get()) {
            ApplyOrCaptureButton(fe, cfg);
        }
    }

    if (!restoreOnly && cfg.enableTaskbar && !lg::g_unloading.load()) {
        SweepRecordedFramesForGen(cfg);
    }
}

void HandleFrameElementLifecycle(IUnknown* unk, bool requireTaskbarFrameClass,
                                 bool applySelfButton, bool respectSweepFastPath) {
    if (!unk || lg::g_unloading.load()) return;
    uint32_t curGen = lg::g_settingsGeneration.load(std::memory_order_acquire);
    if (respectSweepFastPath &&
        g_lastSweepGeneration.load(std::memory_order_acquire) == curGen &&
        g_sweptFrameCount.load(std::memory_order_acquire) >= g_targetTaskbarCount.load(std::memory_order_acquire)) {
        return;
    }
    try {
        wux::FrameworkElement fe{nullptr};
        if (FAILED(unk->QueryInterface(winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(fe))) || !fe) {
            return;
        }
        if (requireTaskbarFrameClass && winrt::get_class_name(fe) != L"Taskbar.TaskbarFrame") {
            return;
        }
        RecordTaskbarFrame(fe);
        lg::OpticalSettings cfg = lg::GetSettingsSnapshot();
        if (cfg.enableTaskbar) {
            if (applySelfButton) {
                ApplyOrCaptureButton(fe, cfg);
            }
            SweepRecordedFramesForGen(cfg);
        }
    } catch (...) {
    }
}

int WINAPI TaskListButton_put_Icon_Hook(void* pThis, void* value) {
    if (t_inPutIconOverride || lg::g_unloading.load()) {
        return TaskListButton_put_Icon_Original(pThis, value);
    }

    try {
        IUnknown* itbUnk = reinterpret_cast<IUnknown*>(pThis);
        wux::FrameworkElement fe{nullptr};
        if (itbUnk) {
            itbUnk->QueryInterface(winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(fe));
            EnsureTaskListButtonIid(itbUnk, itbUnk);
            if (fe) RecordTaskbarFrame(fe);
        }

        if (!value) {
            if (void* key = lg::GetCanonicalUnknown(itbUnk)) {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                g_buttons.erase(key);
            }
            return TaskListButton_put_Icon_Original(pThis, value);
        }

        std::vector<uint8_t> inBytes;
        if (!ReadStreamToBytes(reinterpret_cast<IUnknown*>(value), inBytes)) {
            return TaskListButton_put_Icon_Original(pThis, value);
        }

        uint64_t inHash = lg::Fnv1a64(inBytes.data(), inBytes.size());
        void* key = lg::GetCanonicalUnknown(itbUnk);
        lg::OpticalSettings cfg = lg::GetSettingsSnapshot();
        bool isFeedbackEcho = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (key) {
                auto& rec = g_buttons[key];
                if (fe) rec.weakFe = winrt::make_weak(fe);
                if (inHash == rec.lastGlassPngHash && rec.lastGlassPngHash != 0) {
                    isFeedbackEcho = true;
                } else {
                    rec.origStreamBytes = inBytes;
                    rec.origStreamHash = inHash;
                }
            }
        }

        if (isFeedbackEcho || !cfg.enableTaskbar) {
            if (key && !cfg.enableTaskbar) {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                g_buttons[key].appliedGeneration = 0;
            }
            return TaskListButton_put_Icon_Original(pThis, value);
        }

        std::vector<uint8_t> pngBytes;
        uint64_t pngHash = 0;
        if (TransformBytesWithLru(inBytes, cfg, pngBytes, pngHash)) {
            wss::IRandomAccessStream outRas{nullptr};
            if (BytesToRandomAccessStream(pngBytes, outRas) && outRas) {
                if (key) {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    auto& rec = g_buttons[key];
                    rec.lastGlassPngHash = pngHash;
                    rec.appliedGeneration = cfg.generation;
                }
                t_inPutIconOverride = true;
                int hr = TaskListButton_put_Icon_Original(pThis, winrt::get_abi(outRas));
                t_inPutIconOverride = false;
                SweepRecordedFramesForGen(cfg);
                return hr;
            }
        }
    } catch (...) {
    }
    return TaskListButton_put_Icon_Original(pThis, value);
}

int WINAPI TaskListButton_OnApplyTemplate_Hook(void* pThis) {
    int hr = TaskListButton_OnApplyTemplate_Original(pThis);
    HandleFrameElementLifecycle(reinterpret_cast<IUnknown*>(pThis), false, true, false);
    return hr;
}

int WINAPI TaskListButton_put_IsActive_Hook(void* pThis, bool value) {
    int hr = TaskListButton_put_IsActive_Original(pThis, value);
    if (!lg::g_unloading.load() && pThis) {
        IUnknown* itbUnk = reinterpret_cast<IUnknown*>(pThis);
        EnsureTaskListButtonIid(itbUnk, itbUnk);
        HandleFrameElementLifecycle(itbUnk, false, true, true);
    }
    return hr;
}

int WINAPI TaskListButton_ArrangeOverride_Hook(void* pThis, wf::Size size, wf::Size* pReturnSize) {
    int hr = TaskListButton_ArrangeOverride_Original(pThis, size, pReturnSize);
    HandleFrameElementLifecycle(reinterpret_cast<IUnknown*>(pThis), false, false, true);
    return hr;
}

void OnTaskbarFrameMeasure(void* pThis) {
    if (!g_initialized.load(std::memory_order_acquire)) return;
    HandleFrameElementLifecycle(reinterpret_cast<IUnknown*>(pThis), true, false, true);
}

using SharedMeasureCallback_t = void(*)(void* pThis);
SharedMeasureCallback_t g_sharedMeasureCallback = nullptr;

int32_t WINAPI TaskbarFrame_MeasureOverride_Hook(void* pThis, wf::Size size, wf::Size* pReturnSize) {
    int32_t hr = TaskbarFrame_MeasureOverride_Original(pThis, size, pReturnSize);
    if (!lg::g_unloading.load(std::memory_order_acquire)) {
        OnTaskbarFrameMeasure(pThis);
        if (g_sharedMeasureCallback) g_sharedMeasureCallback(pThis);
    }
    return hr;
}

bool InitHooks(HMODULE tbView, SharedMeasureCallback_t sharedCallback, bool& outHasSharedMeasure) {
    outHasSharedMeasure = false;
    if (!tbView) return false;
    g_sharedMeasureCallback = sharedCallback;
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskListButton>::put_Icon(void *))"},
            &TaskListButton_put_Icon_Original,
            TaskListButton_put_Icon_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskListButton>::get_Icon(void * *))"},
            &TaskListButton_get_Icon_Raw,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))"},
            &TaskListButton_OnApplyTemplate_Original,
            TaskListButton_OnApplyTemplate_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Taskbar::ITaskListButton>::put_IsActive(bool))"},
            &TaskListButton_put_IsActive_Original,
            TaskListButton_put_IsActive_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListButton,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::ArrangeOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &TaskListButton_ArrangeOverride_Original,
            TaskListButton_ArrangeOverride_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &TaskbarFrame_MeasureOverride_Original,
            TaskbarFrame_MeasureOverride_Hook,
            true,
        },
    };
    if (!WindhawkUtils::HookSymbols(tbView, taskbarViewHooks, ARRAYSIZE(taskbarViewHooks))) {
        Wh_Log(L"[Taskbar] HookSymbols failed on Taskbar.View");
        return false;
    }
    outHasSharedMeasure = (TaskbarFrame_MeasureOverride_Original != nullptr);
    g_initialized.store(true, std::memory_order_release);
    Wh_Log(L"[Taskbar] Hooks initialized (sharedMeasure=%d)", outHasSharedMeasure ? 1 : 0);
    return true;
}

void ApplyCurrentSettingsAndSweepIfCold(bool triggerColdNudge) {
    if (!g_initialized.load(std::memory_order_acquire)) return;
    lg::OpticalSettings cfg = lg::GetSettingsSnapshot();
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_lru.PurgeStale(cfg.opticalGeneration);
    }
    g_sweptFrameCount.store(0, std::memory_order_release);

    auto hwnds = lg::EnumCurrentProcessTaskbarWindows();
    g_targetTaskbarCount.store(std::max<size_t>(1, hwnds.size()), std::memory_order_release);
    if (hwnds.empty()) return;

    lg::RunFromWindowThread(
        hwnds[0],
        [](void*) { ReapplyOrRestoreAllTrackedOnUiThread(false); },
        nullptr);

    if (triggerColdNudge && cfg.enableTaskbar && !lg::g_unloading.load() &&
        g_sweptFrameCount.load(std::memory_order_acquire) < g_targetTaskbarCount.load(std::memory_order_acquire)) {
        SendMessageTimeoutW(hwnds[0], WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0, SMTO_ABORTIFHUNG, 500, nullptr);
        if (g_sweptFrameCount.load(std::memory_order_acquire) < g_targetTaskbarCount.load(std::memory_order_acquire)) {
            SendMessageTimeoutW(hwnds[0], WM_SETTINGCHANGE, 0, reinterpret_cast<LPARAM>(L"TraySettings"), SMTO_ABORTIFHUNG, 500, nullptr);
        }
        if (g_sweptFrameCount.load(std::memory_order_acquire) < g_targetTaskbarCount.load(std::memory_order_acquire)) {
            SendMessageTimeoutW(hwnds[0], WM_SETTINGCHANGE, 0, reinterpret_cast<LPARAM>(L"VisualEffects"), SMTO_ABORTIFHUNG, 500, nullptr);
        }
        if (g_sweptFrameCount.load(std::memory_order_acquire) < g_targetTaskbarCount.load(std::memory_order_acquire)) {
            SendMessageTimeoutW(hwnds[0], WM_SETTINGCHANGE, 0, reinterpret_cast<LPARAM>(L"WindowMetrics"), SMTO_ABORTIFHUNG, 500, nullptr);
        }
        lg::RunFromWindowThread(
            hwnds[0],
            [](void*) { ReapplyOrRestoreAllTrackedOnUiThread(false); },
            nullptr);
    }
}

void BeforeUninit() {
    if (!g_initialized.load(std::memory_order_acquire)) return;
    {
        std::vector<PixKeepEntry> toCancel;
        {
            std::lock_guard<std::mutex> lk(g_pixKeepMutex);
            toCancel = g_pixKeepAlive;
        }
        for (auto& e : toCancel) {
            try { if (e.renderOp) e.renderOp.Cancel(); } catch (...) {}
            try { if (e.pixOp) e.pixOp.Cancel(); } catch (...) {}
        }
    }
    auto hwnds = lg::EnumCurrentProcessTaskbarWindows();
    if (!hwnds.empty()) {
        lg::RunFromWindowThread(
            hwnds[0],
            [](void*) { ReapplyOrRestoreAllTrackedOnUiThread(true); },
            nullptr);
    }
    while (lg::g_pendingAsyncOps.load(std::memory_order_acquire) > 0) {
        Sleep(10);
    }
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_buttons.clear();
        g_frameEntries.clear();
        g_lru.Clear();
    }
    {
        std::lock_guard<std::mutex> lk(g_pixKeepMutex);
        g_pixKeepAlive.clear();
    }
    g_sweptFrameCount.store(0, std::memory_order_release);
}

}  // namespace taskbar

// ===========================================================================
// Subsystem 2: System Tray & Overflow Icons (explorer.exe / SystemTray.dll)
// ===========================================================================

namespace tray {

constexpr size_t kMaxImgRecords = 512;
constexpr int kMaxConcurrentRtb = 4;

struct TrayImgRecord {
    winrt::weak_ref<wuxc::Image> weakImg;
    wuc::CoreDispatcher dispatcher{nullptr};
    wuxm::ImageSource origSource{nullptr};
    wuxmi::SoftwareBitmapSource glassSbs{nullptr};
    void* origSourceKey = nullptr;
    void* glassSbsKey = nullptr;
    lg::RawImage origBgra;
    uint64_t origHash = 0;
    uint32_t appliedGeneration = 0;
    uint32_t captureAttemptedGen = 0;
    uint32_t whitelistCheckedGen = 0;
    void* whitelistCheckedSrcKey = nullptr;
    bool isWhitelisted = false;
    bool captureInFlight = false;
    bool captureQueued = false;
    uint8_t failedCaptureCount = 0;
    bool callbacksAttached = false;
    int64_t propToken = 0;
    winrt::event_token unloadedToken{};
};

struct TrayRtbTask {
    winrt::weak_ref<wuxc::Image> weakImg;
    void* imgKey = nullptr;
    uint32_t gen = 0;
};

struct PendingRtbOp {
    wf::IAsyncAction renderOp{nullptr};
    wf::IAsyncOperation<wss::IBuffer> pixOp{nullptr};
};

std::mutex g_stateMutex;
std::atomic<bool> g_initialized{false};
std::atomic<int> g_activeRtbCount{0};

[[clang::no_destroy]] std::optional<std::unordered_map<void*, TrayImgRecord>> g_imgMap;
std::deque<TrayRtbTask> g_rtbQueue;
[[clang::no_destroy]] wux::DispatcherTimer g_overflowPostShowTimer{nullptr};
winrt::event_token g_overflowPostShowToken{};

std::unordered_map<void*, TrayImgRecord>& EnsureImgMapLocked() {
    if (!g_imgMap.has_value()) {
        g_imgMap.emplace();
    }
    return *g_imgMap;
}
lg::BoundedLruCache<lg::RawImage> g_lru(128, lg::kMaxCacheBytes);
winrt::weak_ref<wux::FrameworkElement> g_trayFrameWeak;
winrt::weak_ref<wux::FrameworkElement> g_overflowWeak;
std::atomic<uint64_t> g_lastTraySweepTick{0};
std::atomic<uint32_t> g_lastTraySweepGen{0};
std::atomic<uint64_t> g_lastOverflowSweepTick{0};
std::atomic<uint32_t> g_lastOverflowSweepGen{0};
std::atomic<bool> g_systemTrayFound{false};

std::mutex g_keepMutex;
std::vector<std::shared_ptr<PendingRtbOp>> g_keepRtbOps;
std::vector<wf::IAsyncAction> g_keepSbsOps;

std::mutex g_whitelistMutex;
std::vector<lg::WhitelistRule> g_whitelistRules;
std::vector<std::wstring> g_regWhitelistedTooltips;
uint64_t g_lastRegScanTick = 0;

thread_local bool t_inOurSourceOverride = false;

using MeasureOverride_t = int32_t(WINAPI*)(void* pThis, wf::Size size, wf::Size* pReturnSize);
using OnApplyTemplate_t = int32_t(WINAPI*)(void* pThis);
using SimpleThisProc_t = void(WINAPI*)(void* pThis);
using OverflowManagerShow_t = void(WINAPI*)(void* pThis, POINT pt, int32_t inputDeviceKind);
using OverflowManagerOnLoaded_t = void(WINAPI*)(void* pThis, void* pSender, void* pArgs);
using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);

MeasureOverride_t SystemTrayFrame_ArrangeOverride_Original = nullptr;
MeasureOverride_t SystemTrayFrame_MeasureOverride_Original = nullptr;
MeasureOverride_t Overflow_ArrangeOverride_Original = nullptr;
OnApplyTemplate_t Overflow_OnApplyTemplate_Original = nullptr;
MeasureOverride_t ImageIconContent_MeasureOverride_Original = nullptr;
SimpleThisProc_t OverflowManager_InitializeIfNeeded_Original = nullptr;
OverflowManagerShow_t OverflowManager_Show_Original = nullptr;
OverflowManagerOnLoaded_t OverflowManager_OnLoaded_Original = nullptr;
SimpleThisProc_t SystemTrayController_UpdateOverflowIcons_Original = nullptr;

void* CTaskBand_ITaskListWndSite_vftable = nullptr;
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
void* TaskbarHost_FrameHeight_Original = nullptr;
SimpleThisProc_t std__Ref_count_base__Decref_Original = nullptr;

void RefreshRegistryWhitelistTooltipsLocked(bool force) {
    uint64_t now = GetTickCount64();
    if (!force && g_lastRegScanTick != 0 && (now - g_lastRegScanTick) < 5000) return;
    g_lastRegScanTick = now;
    g_regWhitelistedTooltips.clear();
    if (g_whitelistRules.empty()) return;

    HKEY hRoot = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\NotifyIconSettings", 0, KEY_READ, &hRoot) != ERROR_SUCCESS) {
        return;
    }
    wchar_t subName[256];
    for (DWORD idx = 0;; ++idx) {
        DWORD subLen = ARRAYSIZE(subName);
        LONG er = RegEnumKeyExW(hRoot, idx, subName, &subLen, nullptr, nullptr, nullptr, nullptr);
        if (er == ERROR_NO_MORE_ITEMS) break;
        if (er != ERROR_SUCCESS) continue;

        HKEY hSub = nullptr;
        if (RegOpenKeyExW(hRoot, subName, 0, KEY_READ, &hSub) != ERROR_SUCCESS) continue;

        auto readRegStr = [&](const wchar_t* valName) -> std::wstring {
            DWORD type = 0, cb = 0;
            if (RegQueryValueExW(hSub, valName, nullptr, &type, nullptr, &cb) != ERROR_SUCCESS ||
                (type != REG_SZ && type != REG_EXPAND_SZ) || cb < sizeof(wchar_t) || cb > 32768) {
                return {};
            }
            std::wstring buf(cb / sizeof(wchar_t), L'\0');
            if (RegQueryValueExW(hSub, valName, nullptr, &type, reinterpret_cast<LPBYTE>(buf.data()), &cb) != ERROR_SUCCESS) {
                return {};
            }
            while (!buf.empty() && buf.back() == L'\0') buf.pop_back();
            return buf;
        };

        std::wstring exePath = readRegStr(L"ExecutablePath");
        std::wstring exeName = lg::BasenameLowerW(exePath);
        if (lg::CandidateMatchesRules(exePath, g_whitelistRules) ||
            lg::CandidateMatchesRules(exeName, g_whitelistRules)) {
            std::wstring tip = lg::TrimW(readRegStr(L"InitialTooltip"));
            if (!tip.empty()) {
                std::wstring fullLow = lg::ToLowerW(tip);
                if (std::find(g_regWhitelistedTooltips.begin(), g_regWhitelistedTooltips.end(), fullLow) ==
                    g_regWhitelistedTooltips.end()) {
                    g_regWhitelistedTooltips.push_back(fullLow);
                }
                std::wstring firstLow = lg::ToLowerW(lg::FirstLineTrimmedW(tip));
                if (firstLow.size() >= 2 &&
                    std::find(g_regWhitelistedTooltips.begin(), g_regWhitelistedTooltips.end(), firstLow) ==
                        g_regWhitelistedTooltips.end()) {
                    g_regWhitelistedTooltips.push_back(firstLow);
                }
            }
        }
        RegCloseKey(hSub);
    }
    RegCloseKey(hRoot);
}

void SyncWhitelistFromSettings(const lg::OpticalSettings& cfg) {
    std::lock_guard<std::mutex> wlLock(g_whitelistMutex);
    g_whitelistRules = lg::BuildWhitelistRules(cfg.trayExcludedApps);
    RefreshRegistryWhitelistTooltipsLocked(true);
}

bool TransformRawWithLru(const lg::RawImage& origStraight,
                         uint64_t origHash,
                         const lg::OpticalSettings& cfg,
                         lg::RawImage& outPremul,
                         uint64_t& outPremulHash) {
    if (origStraight.width == 0 || origStraight.height == 0 || origStraight.bgra.empty()) return false;
    lg::CacheKey key{origHash, origStraight.width, origStraight.height, cfg.opticalGeneration};
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_lru.Get(key, outPremul, outPremulHash)) {
            return true;
        }
    }

    lg::RenderOpticalLiquidGlass(origStraight, cfg, outPremul, true);
    outPremulHash = lg::Fnv1a64(outPremul.bgra.data(), outPremul.bgra.size());

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_lru.Put(key, outPremul, outPremulHash, outPremul.bgra.size());
    }
    return true;
}

void KeepSbsAction(wf::IAsyncAction const& act) {
    if (!act) return;
    {
        std::lock_guard<std::mutex> lk(g_keepMutex);
        g_keepSbsOps.push_back(act);
    }
    auto opGuard = lg::MakeAsyncOpGuard();
    act.Completed([act, opGuard](wf::IAsyncAction const&, wf::AsyncStatus) {
        std::lock_guard<std::mutex> lk(g_keepMutex);
        for (size_t i = 0; i < g_keepSbsOps.size(); ++i) {
            if (winrt::get_abi(g_keepSbsOps[i]) == winrt::get_abi(act)) {
                g_keepSbsOps[i] = std::move(g_keepSbsOps.back());
                g_keepSbsOps.pop_back();
                break;
            }
        }
    });
}

void PruneImgMapLocked() {
    if (!g_imgMap.has_value()) return;
    if (g_imgMap->size() > kMaxImgRecords) {
        std::erase_if(*g_imgMap, [](const auto& kv) { return !kv.second.weakImg.get(); });
    }
}

bool HasNotifyIconViewAncestor(const wux::FrameworkElement& fe) {
    try {
        wux::DependencyObject cur = fe;
        for (int depth = 0; depth < 6 && cur; ++depth) {
            if (winrt::get_class_name(cur) == L"SystemTray.NotifyIconView") return true;
            cur = wuxm::VisualTreeHelper::GetParent(cur);
        }
    } catch (...) {
    }
    return false;
}

wuxc::Image FindChildImage(const wux::DependencyObject& root, int maxDepth = 4) {
    if (!root || maxDepth <= 0) return nullptr;
    try {
        int count = wuxm::VisualTreeHelper::GetChildrenCount(root);
        for (int i = 0; i < count; ++i) {
            auto child = wuxm::VisualTreeHelper::GetChild(root, i);
            if (!child) continue;
            if (auto img = child.try_as<wuxc::Image>()) return img;
            if (auto found = FindChildImage(child, maxDepth - 1)) return found;
        }
    } catch (...) {
    }
    return nullptr;
}

bool ApplyRenderedGlassOverlay(const wuxc::Image& img,
                               void* imgKey,
                               const lg::RawImage& origStraight,
                               uint64_t origHash,
                               const lg::OpticalSettings& cfg) {
    if (!img || !imgKey || !cfg.enableTray || lg::g_unloading.load()) return false;
    lg::RawImage premul;
    uint64_t premulHash = 0;
    if (!TransformRawWithLru(origStraight, origHash, cfg, premul, premulHash)) return false;
    wgi::SoftwareBitmap bmp = lg::MakePremulSoftwareBitmap(premul);
    if (!bmp) return false;

    wuxmi::SoftwareBitmapSource sbs{nullptr};
    wuxm::ImageSource curSrc = img.Source();
    void* curKey = lg::GetCanonicalInspectable(curSrc);
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        auto& map = EnsureImgMapLocked();
        auto it = map.find(imgKey);
        if (it != map.end() && it->second.glassSbs) {
            sbs = it->second.glassSbs;
        }
    }
    if (!sbs) sbs = wuxmi::SoftwareBitmapSource();
    void* sbsKey = lg::GetCanonicalInspectable(sbs);

    try {
        auto act = sbs.SetBitmapAsync(bmp);
        KeepSbsAction(act);
    } catch (...) {
        return false;
    }

    wuxm::ImageSource sbsAsSrc = sbs.as<wuxm::ImageSource>();
    bool needAssign = (curKey != sbsKey);
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (!g_imgMap.has_value()) return false;
        auto it = g_imgMap->find(imgKey);
        if (it == g_imgMap->end()) return false;
        if (curKey && curKey != sbsKey) {
            it->second.origSource = curSrc;
            it->second.origSourceKey = curKey;
        }
        it->second.glassSbs = sbs;
        it->second.glassSbsKey = sbsKey;
        it->second.origBgra = origStraight;
        it->second.origHash = origHash;
        it->second.appliedGeneration = cfg.generation;
    }

    if (needAssign) {
        t_inOurSourceOverride = true;
        img.Source(sbsAsSrc);
        t_inOurSourceOverride = false;
    }
    return true;
}

void RestoreImageToOriginalOnUiThread(const wuxc::Image& img, void* imgKey) {
    if (!img || !imgKey) return;
    wuxm::ImageSource restoreSrc{nullptr};
    void* glassKey = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (!g_imgMap.has_value()) return;
        auto it = g_imgMap->find(imgKey);
        if (it == g_imgMap->end()) return;
        restoreSrc = it->second.origSource;
        glassKey = it->second.glassSbsKey;
        it->second.appliedGeneration = 0;
    }
    try {
        wuxm::ImageSource curSrc = img.Source();
        void* curKey = lg::GetCanonicalInspectable(curSrc);
        if (restoreSrc && curKey && glassKey && curKey == glassKey) {
            t_inOurSourceOverride = true;
            img.Source(restoreSrc);
            t_inOurSourceOverride = false;
        }
    } catch (...) {
        t_inOurSourceOverride = false;
    }
}

void DetachCallbacksLocked(TrayImgRecord& rec, const wuxc::Image& img) {
    if (!rec.callbacksAttached || !img) return;
    try {
        if (rec.propToken != 0) {
            img.UnregisterPropertyChangedCallback(wuxc::Image::SourceProperty(), rec.propToken);
            rec.propToken = 0;
        }
        if (rec.unloadedToken) {
            img.Unloaded(rec.unloadedToken);
            rec.unloadedToken = {};
        }
    } catch (...) {
    }
    rec.callbacksAttached = false;
}

void ProcessImageOnUiThread(const wuxc::Image& img, bool allowAsyncCapture);
void PumpTrayRtbQueueOnUiThread();

bool IsOverflowPopupVisibleInCurrentProcess() {
    struct Ctx {
        DWORD pid;
        bool visible;
    } ctx{GetCurrentProcessId(), false};
    EnumWindows(
        [](HWND hwnd, LPARAM lp) -> BOOL {
            auto* c = reinterpret_cast<Ctx*>(lp);
            DWORD pid = 0;
            GetWindowThreadProcessId(hwnd, &pid);
            if (pid != c->pid) return TRUE;
            wchar_t cls[96]{};
            if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0 &&
                wcscmp(cls, L"TopLevelWindowForOverflowXamlIsland") == 0) {
                if (IsWindowVisible(hwnd)) {
                    c->visible = true;
                    return FALSE;
                }
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
    return ctx.visible;
}

bool IsInOverflowVisualTree(const wux::DependencyObject& node) {
    if (!node) return false;
    try {
        if (auto ov = g_overflowWeak.get()) {
            void* ovRootKey = lg::GetCanonicalInspectable(ov.XamlRoot());
            if (auto fe = node.try_as<wux::FrameworkElement>()) {
                void* nodeRootKey = lg::GetCanonicalInspectable(fe.XamlRoot());
                if (ovRootKey && nodeRootKey && ovRootKey == nodeRootKey) {
                    return true;
                }
            }
        }
        wux::DependencyObject cur = node;
        for (int depth = 0; depth < 16 && cur; ++depth) {
            if (winrt::get_class_name(cur) == L"SystemTray.NotificationAreaOverflow") {
                return true;
            }
            cur = wuxm::VisualTreeHelper::GetParent(cur);
        }
    } catch (...) {
    }
    return false;
}

void StopOverflowPostShowTimerOnUiThread() {
    try {
        if (g_overflowPostShowTimer) {
            g_overflowPostShowTimer.Stop();
            if (g_overflowPostShowToken) {
                g_overflowPostShowTimer.Tick(g_overflowPostShowToken);
                g_overflowPostShowToken = {};
            }
            g_overflowPostShowTimer = nullptr;
        }
    } catch (...) {
        g_overflowPostShowToken = {};
        g_overflowPostShowTimer = nullptr;
    }
}

void ResetUnstyledTrayRetriesLocked() {
    if (!g_imgMap.has_value()) return;
    for (auto& [key, rec] : *g_imgMap) {
        if (rec.appliedGeneration == 0) {
            rec.failedCaptureCount = 0;
            rec.captureAttemptedGen = 0;
        }
    }
}

void ClearRtbQueueLocked() {
    g_rtbQueue.clear();
    if (!g_imgMap.has_value()) return;
    for (auto& [key, rec] : *g_imgMap) {
        rec.captureQueued = false;
    }
}

void SchedulePumpTrayRtbQueue(const wuc::CoreDispatcher& disp) {
    if (lg::g_unloading.load(std::memory_order_acquire)) return;
    try {
        if (disp) {
            if (disp.HasThreadAccess()) {
                PumpTrayRtbQueueOnUiThread();
            } else {
                auto opGuard = lg::MakeAsyncOpGuard();
                disp.RunAsync(wuc::CoreDispatcherPriority::Normal, [opGuard]() {
                    if (!lg::g_unloading.load(std::memory_order_acquire)) {
                        PumpTrayRtbQueueOnUiThread();
                    }
                });
            }
        }
    } catch (...) {
    }
}

void BeginSafeRtbCaptureOnUiThread(const wuxc::Image& img, void* imgKey, uint32_t targetGen) {
    if (!img || !imgKey || lg::g_unloading.load()) return;
    if (!img.IsLoaded() || img.Visibility() != wux::Visibility::Visible) return;
    if (img.ActualWidth() < 8.0 || img.ActualHeight() < 8.0) return;
    if (!wuxm::VisualTreeHelper::GetParent(img)) return;
    if (IsInOverflowVisualTree(img) && !IsOverflowPopupVisibleInCurrentProcess()) return;

    wuxm::ImageSource curSrc = img.Source();
    if (!curSrc) return;
    void* curKey = lg::GetCanonicalInspectable(curSrc);

    wuc::CoreDispatcher imgDisp{nullptr};
    try {
        imgDisp = img.Dispatcher();
    } catch (...) {
    }

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (!g_imgMap.has_value()) return;
        auto it = g_imgMap->find(imgKey);
        if (it == g_imgMap->end()) return;
        if (curKey && curKey == it->second.glassSbsKey) return;
        if (it->second.captureInFlight) return;
        if (g_activeRtbCount.load(std::memory_order_acquire) >= kMaxConcurrentRtb) return;
        it->second.captureInFlight = true;
        if (curKey) {
            it->second.origSource = curSrc;
            it->second.origSourceKey = curKey;
        }
    }

    auto op = std::make_shared<PendingRtbOp>();
    auto opGuard = lg::MakeAsyncOpGuard();
    try {
        g_activeRtbCount.fetch_add(1, std::memory_order_acq_rel);

        wuxmi::RenderTargetBitmap rtb;
        {
            std::lock_guard<std::mutex> lk(g_keepMutex);
            g_keepRtbOps.push_back(op);
        }
        op->renderOp = rtb.RenderAsync(img, 128, 0);
        op->renderOp.Completed([weakImg = winrt::make_weak(img), imgKey, curKey, targetGen, imgDisp, rtb, op, opGuard](
                                   wf::IAsyncAction const& act, wf::AsyncStatus status) {
            auto releaseRtb = [&]() {
                g_activeRtbCount.fetch_sub(1, std::memory_order_acq_rel);
                {
                    std::lock_guard<std::mutex> lk(g_keepMutex);
                    g_keepRtbOps.erase(std::remove(g_keepRtbOps.begin(), g_keepRtbOps.end(), op), g_keepRtbOps.end());
                }
                if (!lg::g_unloading.load()) {
                    SchedulePumpTrayRtbQueue(imgDisp);
                }
            };
            auto finishInFlight = [&](bool failed) {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                if (!g_imgMap.has_value()) return;
                auto it = g_imgMap->find(imgKey);
                if (it != g_imgMap->end()) {
                    it->second.captureInFlight = false;
                    if (failed && it->second.failedCaptureCount < 255) {
                        ++it->second.failedCaptureCount;
                        if (it->second.failedCaptureCount >= 3) {
                            it->second.captureAttemptedGen = targetGen;
                        }
                    }
                }
            };

            if (lg::g_unloading.load() || status != wf::AsyncStatus::Completed) {
                finishInFlight(!lg::g_unloading.load());
                releaseRtb();
                return;
            }
            try {
                act.GetResults();
                uint32_t pw = static_cast<uint32_t>(std::max(0, rtb.PixelWidth()));
                uint32_t ph = static_cast<uint32_t>(std::max(0, rtb.PixelHeight()));
                if (pw == 0 || ph == 0 || pw > lg::kMaxInputBitmapPx || ph > lg::kMaxInputBitmapPx) {
                    finishInFlight(true);
                    releaseRtb();
                    return;
                }
                op->pixOp = rtb.GetPixelsAsync();
                op->pixOp.Completed([weakImg, imgKey, curKey, targetGen, imgDisp, pw, ph, op, opGuard](
                                        wf::IAsyncOperation<wss::IBuffer> const& pixAct, wf::AsyncStatus pixStatus) {
                    auto releaseAll = [&](bool succeeded, bool recordFailure) {
                        {
                            std::lock_guard<std::mutex> lock(g_stateMutex);
                            if (g_imgMap.has_value()) {
                                auto it = g_imgMap->find(imgKey);
                                if (it != g_imgMap->end()) {
                                    it->second.captureInFlight = false;
                                    if (succeeded) {
                                        it->second.failedCaptureCount = 0;
                                        it->second.captureAttemptedGen = targetGen;
                                    } else if (recordFailure && it->second.failedCaptureCount < 255) {
                                        ++it->second.failedCaptureCount;
                                        if (it->second.failedCaptureCount >= 3) {
                                            it->second.captureAttemptedGen = targetGen;
                                        }
                                    }
                                }
                            }
                        }
                        g_activeRtbCount.fetch_sub(1, std::memory_order_acq_rel);
                        {
                            std::lock_guard<std::mutex> lk(g_keepMutex);
                            g_keepRtbOps.erase(std::remove(g_keepRtbOps.begin(), g_keepRtbOps.end(), op), g_keepRtbOps.end());
                        }
                        if (!lg::g_unloading.load()) {
                            SchedulePumpTrayRtbQueue(imgDisp);
                        }
                    };
                    if (lg::g_unloading.load() || pixStatus != wf::AsyncStatus::Completed) {
                        releaseAll(false, !lg::g_unloading.load());
                        return;
                    }
                    bool applied = false;
                    try {
                        wss::IBuffer buf = pixAct.GetResults();
                        lg::RawImage straight;
                        if (!lg::ExtractStraightFromBuffer(buf, pw, ph, true, lg::kMaxInputBitmapPx, true, straight)) {
                            releaseAll(false, true);
                            return;
                        }
                        uint64_t origHash = lg::Fnv1a64(straight.bgra.data(), straight.bgra.size());
                        lg::OpticalSettings cfg = lg::GetSettingsSnapshot();
                        auto liveImg = weakImg.get();
                        if (liveImg && cfg.enableTray && !lg::g_unloading.load()) {
                            wuxm::ImageSource nowSrc = liveImg.Source();
                            if (lg::GetCanonicalInspectable(nowSrc) == curKey) {
                                applied = ApplyRenderedGlassOverlay(liveImg, imgKey, straight, origHash, cfg);
                            }
                        }
                    } catch (...) {
                    }
                    releaseAll(applied, !applied && !lg::g_unloading.load());
                });
            } catch (...) {
                finishInFlight(!lg::g_unloading.load());
                releaseRtb();
            }
        });
    } catch (...) {
        g_activeRtbCount.fetch_sub(1, std::memory_order_acq_rel);
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (g_imgMap.has_value()) {
                auto it = g_imgMap->find(imgKey);
                if (it != g_imgMap->end()) {
                    it->second.captureInFlight = false;
                    if (it->second.failedCaptureCount < 255) {
                        ++it->second.failedCaptureCount;
                        if (it->second.failedCaptureCount >= 3) {
                            it->second.captureAttemptedGen = targetGen;
                        }
                    }
                }
            }
        }
        {
            std::lock_guard<std::mutex> lk(g_keepMutex);
            g_keepRtbOps.erase(std::remove(g_keepRtbOps.begin(), g_keepRtbOps.end(), op), g_keepRtbOps.end());
        }
        if (!lg::g_unloading.load()) {
            SchedulePumpTrayRtbQueue(imgDisp);
        }
    }
}

void PumpTrayRtbQueueOnUiThread() {
    while (!lg::g_unloading.load(std::memory_order_acquire) &&
           g_activeRtbCount.load(std::memory_order_acquire) < kMaxConcurrentRtb) {
        TrayRtbTask task;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (g_rtbQueue.empty()) break;
            task = std::move(g_rtbQueue.front());
            g_rtbQueue.pop_front();
            if (g_imgMap.has_value()) {
                auto it = g_imgMap->find(task.imgKey);
                if (it != g_imgMap->end()) {
                    it->second.captureQueued = false;
                }
            }
        }
        auto live = task.weakImg.get();
        if (!live) continue;
        try {
            if (auto disp = live.Dispatcher(); disp && !disp.HasThreadAccess()) {
                auto opGuard = lg::MakeAsyncOpGuard();
                disp.RunAsync(wuc::CoreDispatcherPriority::Normal,
                              [weakImg = task.weakImg, imgKey = task.imgKey, gen = task.gen, opGuard]() {
                                  if (lg::g_unloading.load()) return;
                                  if (auto l = weakImg.get()) {
                                      BeginSafeRtbCaptureOnUiThread(l, imgKey, gen);
                                  }
                              });
                continue;
            }
        } catch (...) {
        }
        BeginSafeRtbCaptureOnUiThread(live, task.imgKey, task.gen);
    }
}

void EnqueueTrayRtbCapture(const wuxc::Image& img, void* imgKey, uint32_t targetGen) {
    if (!img || !imgKey || lg::g_unloading.load(std::memory_order_acquire)) return;
    if (IsInOverflowVisualTree(img) && !IsOverflowPopupVisibleInCurrentProcess()) return;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (!g_imgMap.has_value()) return;
        auto it = g_imgMap->find(imgKey);
        if (it == g_imgMap->end()) return;
        if (it->second.captureInFlight || it->second.captureQueued) return;
        if (g_rtbQueue.size() >= 64) return;
        it->second.captureQueued = true;
        g_rtbQueue.push_back(TrayRtbTask{winrt::make_weak(img), imgKey, targetGen});
    }
    PumpTrayRtbQueueOnUiThread();
}

void EnsureImageTrackedOnUiThread(const wuxc::Image& img, void* imgKey) {
    if (!img || !imgKey || lg::g_unloading.load()) return;
    bool needAttach = false;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        PruneImgMapLocked();
        auto& rec = EnsureImgMapLocked()[imgKey];
        rec.weakImg = winrt::make_weak(img);
        if (!rec.dispatcher) rec.dispatcher = img.Dispatcher();
        needAttach = !rec.callbacksAttached;
        if (needAttach) rec.callbacksAttached = true;
    }
    if (!needAttach) return;

    int64_t propTok = 0;
    winrt::event_token unlTok{};
    try {
        propTok = img.RegisterPropertyChangedCallback(
            wuxc::Image::SourceProperty(),
            [](wux::DependencyObject const& sender, wux::DependencyProperty const&) {
                if (t_inOurSourceOverride || lg::g_unloading.load()) return;
                if (auto live = sender.try_as<wuxc::Image>()) {
                    ProcessImageOnUiThread(live, true);
                }
            });
        unlTok = img.Unloaded([imgKey](wf::IInspectable const& sender, wux::RoutedEventArgs const&) {
            auto live = sender.try_as<wuxc::Image>();
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (!g_imgMap.has_value()) return;
            auto it = g_imgMap->find(imgKey);
            if (it != g_imgMap->end()) {
                DetachCallbacksLocked(it->second, live);
                g_imgMap->erase(it);
            }
        });
    } catch (...) {
    }

    std::lock_guard<std::mutex> lock(g_stateMutex);
    if (!g_imgMap.has_value()) return;
    auto it = g_imgMap->find(imgKey);
    if (it != g_imgMap->end()) {
        it->second.propToken = propTok;
        it->second.unloadedToken = unlTok;
    }
}

void FindTrayOwnerAncestors(const wuxc::Image& img,
                            wux::FrameworkElement& outNotifyView,
                            wux::FrameworkElement& outContentView) {
    outNotifyView = nullptr;
    outContentView = nullptr;
    try {
        wux::DependencyObject cur = img;
        for (int depth = 0; depth < 12 && cur; ++depth) {
            auto cls = winrt::get_class_name(cur);
            if (!outContentView && cls == L"SystemTray.ImageIconContent") {
                outContentView = cur.try_as<wux::FrameworkElement>();
            }
            if (cls == L"SystemTray.NotifyIconView") {
                outNotifyView = cur.try_as<wux::FrameworkElement>();
                break;
            }
            cur = wuxm::VisualTreeHelper::GetParent(cur);
        }
    } catch (...) {
    }
}

std::wstring ExtractTooltipControlString(const wux::DependencyObject& obj) {
    if (!obj) return {};
    try {
        if (auto raw = wuxc::ToolTipService::GetToolTip(obj)) {
            if (auto s = winrt::unbox_value_or<winrt::hstring>(raw, L""); !s.empty()) {
                return std::wstring(s.c_str(), s.size());
            }
            if (auto tt = raw.try_as<wuxc::ToolTip>()) {
                auto content = tt.Content();
                if (auto s = winrt::unbox_value_or<winrt::hstring>(content, L""); !s.empty()) {
                    return std::wstring(s.c_str(), s.size());
                }
                if (auto tb = content.try_as<wuxc::TextBlock>()) {
                    auto t = tb.Text();
                    return std::wstring(t.c_str(), t.size());
                }
            }
        }
    } catch (...) {
    }
    return {};
}

bool MatchesRegistryTooltipLocked(const std::wstring& candidate) {
    if (candidate.empty() || g_regWhitelistedTooltips.empty()) return false;
    std::wstring low = lg::ToLowerW(lg::TrimW(candidate));
    std::wstring first = lg::ToLowerW(lg::FirstLineTrimmedW(candidate));
    for (const auto& r : g_regWhitelistedTooltips) {
        if (!low.empty() && low == r) return true;
        if (!first.empty() && first == r) return true;
    }
    return false;
}

bool IsImageWhitelistedOnUiThread(const wuxc::Image& img, void* imgKey, uint32_t targetGen) {
    bool rulesEmpty = false;
    {
        std::lock_guard<std::mutex> wlLock(g_whitelistMutex);
        rulesEmpty = g_whitelistRules.empty();
    }
    if (rulesEmpty) {
        std::lock_guard<std::mutex> stLock(g_stateMutex);
        if (g_imgMap.has_value()) {
            auto it = g_imgMap->find(imgKey);
            if (it != g_imgMap->end()) {
                it->second.whitelistCheckedGen = targetGen;
                it->second.isWhitelisted = false;
            }
        }
        return false;
    }

    void* curSrcKey = nullptr;
    try {
        curSrcKey = lg::GetCanonicalInspectable(img.Source());
    } catch (...) {
    }
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_imgMap.has_value()) {
            auto it = g_imgMap->find(imgKey);
            if (it != g_imgMap->end() && it->second.whitelistCheckedGen == targetGen &&
                (it->second.whitelistCheckedSrcKey == curSrcKey ||
                 (it->second.glassSbsKey != nullptr && curSrcKey == it->second.glassSbsKey))) {
                return it->second.isWhitelisted;
            }
        }
    }

    wux::FrameworkElement feNotify{nullptr};
    wux::FrameworkElement feContent{nullptr};
    FindTrayOwnerAncestors(img, feNotify, feContent);

    std::vector<std::wstring> candidates;
    auto collectFrom = [&](const wux::DependencyObject& obj) {
        if (!obj) return;
        try {
            auto a = wuxa::AutomationProperties::GetName(obj);
            if (!a.empty()) candidates.emplace_back(a.c_str(), a.size());
        } catch (...) {
        }
        std::wstring tip = ExtractTooltipControlString(obj);
        if (!tip.empty()) candidates.push_back(std::move(tip));
    };
    collectFrom(feNotify);
    collectFrom(feContent);
    collectFrom(img);

    bool matched = false;
    {
        std::lock_guard<std::mutex> wlLock(g_whitelistMutex);
        for (const auto& c : candidates) {
            if (lg::CandidateMatchesRules(c, g_whitelistRules) || MatchesRegistryTooltipLocked(c)) {
                matched = true;
                break;
            }
        }
        if (!matched) {
            RefreshRegistryWhitelistTooltipsLocked(false);
            for (const auto& c : candidates) {
                if (MatchesRegistryTooltipLocked(c)) {
                    matched = true;
                    break;
                }
            }
        }
    }

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_imgMap.has_value()) {
            auto it = g_imgMap->find(imgKey);
            if (it != g_imgMap->end()) {
                it->second.whitelistCheckedGen = targetGen;
                it->second.whitelistCheckedSrcKey = curSrcKey;
                it->second.isWhitelisted = matched;
            }
        }
    }
    return matched;
}

void ProcessImageOnUiThread(const wuxc::Image& img, bool allowAsyncCapture) {
    if (!img || lg::g_unloading.load()) return;
    void* imgKey = lg::GetCanonicalInspectable(img);
    if (!imgKey) return;

    EnsureImageTrackedOnUiThread(img, imgKey);

    lg::OpticalSettings cfg = lg::GetSettingsSnapshot();
    if (!cfg.enableTray) {
        RestoreImageToOriginalOnUiThread(img, imgKey);
        return;
    }

    if (IsImageWhitelistedOnUiThread(img, imgKey, cfg.generation)) {
        RestoreImageToOriginalOnUiThread(img, imgKey);
        return;
    }

    wuxm::ImageSource curSrc = img.Source();
    if (!curSrc) return;
    void* curKey = lg::GetCanonicalInspectable(curSrc);
    if (!curKey) return;

    bool isOurGlass = false;
    bool alreadyCurrentGen = false;
    bool sameOrigSource = false;
    bool alreadyAttemptedGen = false;
    lg::RawImage savedOrig;
    uint64_t savedHash = 0;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (!g_imgMap.has_value()) return;
        auto it = g_imgMap->find(imgKey);
        if (it == g_imgMap->end()) return;
        isOurGlass = (it->second.glassSbsKey != nullptr && curKey == it->second.glassSbsKey);
        if (isOurGlass) {
            alreadyCurrentGen = (it->second.appliedGeneration == cfg.generation);
            if (!alreadyCurrentGen && !it->second.origBgra.bgra.empty()) {
                savedOrig = it->second.origBgra;
                savedHash = it->second.origHash;
            }
        } else {
            sameOrigSource = (it->second.origSourceKey == curKey && !it->second.origBgra.bgra.empty());
            alreadyAttemptedGen = (it->second.origSourceKey == curKey &&
                                   it->second.captureAttemptedGen == cfg.generation);
            if (sameOrigSource) {
                savedOrig = it->second.origBgra;
                savedHash = it->second.origHash;
            } else {
                it->second.origSource = curSrc;
                it->second.origSourceKey = curKey;
                it->second.appliedGeneration = 0;
                it->second.failedCaptureCount = 0;
                it->second.captureAttemptedGen = 0;
            }
        }
    }

    if (isOurGlass) {
        if (!alreadyCurrentGen && !savedOrig.bgra.empty()) {
            ApplyRenderedGlassOverlay(img, imgKey, savedOrig, savedHash, cfg);
        }
        return;
    }

    if (sameOrigSource && !savedOrig.bgra.empty()) {
        ApplyRenderedGlassOverlay(img, imgKey, savedOrig, savedHash, cfg);
        return;
    }

    if (auto wb = curSrc.try_as<wuxmi::WriteableBitmap>()) {
        try {
            int32_t w = wb.PixelWidth();
            int32_t h = wb.PixelHeight();
            if (w >= 8 && h >= 8 &&
                static_cast<uint32_t>(w) <= lg::kMaxInputBitmapPx &&
                static_cast<uint32_t>(h) <= lg::kMaxInputBitmapPx) {
                lg::RawImage straight;
                if (lg::ExtractStraightFromBuffer(
                        wb.PixelBuffer(), static_cast<uint32_t>(w), static_cast<uint32_t>(h),
                        true, lg::kMaxInputBitmapPx, true, straight)) {
                    uint64_t hash = lg::Fnv1a64(straight.bgra.data(), straight.bgra.size());
                    ApplyRenderedGlassOverlay(img, imgKey, straight, hash, cfg);
                    return;
                }
            }
        } catch (...) {
        }
    }

    if (!allowAsyncCapture || alreadyAttemptedGen) return;
    EnqueueTrayRtbCapture(img, imgKey, cfg.generation);
}

void RestoreAndDetachAccessibleOnCurrentUiThread() {
    StopOverflowPostShowTimerOnUiThread();
    struct WorkItem {
        void* imgKey;
        winrt::weak_ref<wuxc::Image> weakImg;
    };
    std::vector<WorkItem> items;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (!g_imgMap.has_value()) return;
        for (auto& [key, rec] : *g_imgMap) {
            if (rec.dispatcher) {
                try {
                    if (!rec.dispatcher.HasThreadAccess()) continue;
                } catch (...) {
                }
            }
            items.push_back(WorkItem{key, rec.weakImg});
        }
    }
    for (const auto& item : items) {
        if (auto live = item.weakImg.get()) {
            RestoreImageToOriginalOnUiThread(live, item.imgKey);
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (g_imgMap.has_value()) {
                auto it = g_imgMap->find(item.imgKey);
                if (it != g_imgMap->end()) {
                    DetachCallbacksLocked(it->second, live);
                }
            }
        }
    }
}

void ReapplyOrRestoreAllDispatchers(bool restoreOnly) {
    struct WorkItem {
        void* imgKey;
        winrt::weak_ref<wuxc::Image> weakImg;
        wuc::CoreDispatcher dispatcher{nullptr};
    };
    std::unordered_map<void*, std::vector<WorkItem>> byDispatcher;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (!g_imgMap.has_value()) return;
        for (auto& [key, rec] : *g_imgMap) {
            if (!rec.dispatcher) continue;
            void* dKey = winrt::get_abi(rec.dispatcher);
            byDispatcher[dKey].push_back(WorkItem{key, rec.weakImg, rec.dispatcher});
        }
    }

    for (auto& [dKey, items] : byDispatcher) {
        if (items.empty()) continue;
        wuc::CoreDispatcher disp = items[0].dispatcher;
        if (!disp) continue;

        auto runBatch = [items = std::move(items), restoreOnly]() {
            for (const auto& item : items) {
                auto live = item.weakImg.get();
                if (!live) continue;
                if (restoreOnly || lg::g_unloading.load()) {
                    RestoreImageToOriginalOnUiThread(live, item.imgKey);
                    if (lg::g_unloading.load()) {
                        std::lock_guard<std::mutex> lock(g_stateMutex);
                        if (g_imgMap.has_value()) {
                            auto it = g_imgMap->find(item.imgKey);
                            if (it != g_imgMap->end()) {
                                DetachCallbacksLocked(it->second, live);
                            }
                        }
                    }
                } else {
                    ProcessImageOnUiThread(live, true);
                }
            }
        };

        try {
            if (disp.HasThreadAccess()) {
                runBatch();
            } else {
                auto opGuard = lg::MakeAsyncOpGuard();
                disp.RunAsync(
                    restoreOnly ? wuc::CoreDispatcherPriority::High : wuc::CoreDispatcherPriority::Normal,
                    [runBatch = std::move(runBatch), opGuard]() mutable {
                        runBatch();
                    });
            }
        } catch (...) {
        }
    }
}

void WalkTraySubtree(const wux::DependencyObject& node, int depth = 0) {
    if (!node || depth > 24 || lg::g_unloading.load()) return;
    try {
        if (winrt::get_class_name(node) == L"SystemTray.NotifyIconView") {
            if (auto img = FindChildImage(node, 10)) {
                ProcessImageOnUiThread(img, true);
            }
            return;
        }
        int count = wuxm::VisualTreeHelper::GetChildrenCount(node);
        for (int i = 0; i < count; ++i) {
            if (auto child = wuxm::VisualTreeHelper::GetChild(node, i)) {
                WalkTraySubtree(child, depth + 1);
            }
        }
    } catch (...) {
    }
}

wux::FrameworkElement FindVisualChildByClassName(const wux::DependencyObject& node,
                                                 const wchar_t* targetCls,
                                                 int maxDepth) {
    if (!node || maxDepth <= 0 || lg::g_unloading.load()) return nullptr;
    try {
        if (winrt::get_class_name(node) == targetCls) {
            return node.try_as<wux::FrameworkElement>();
        }
        int count = wuxm::VisualTreeHelper::GetChildrenCount(node);
        for (int i = 0; i < count; ++i) {
            if (auto child = wuxm::VisualTreeHelper::GetChild(node, i)) {
                if (auto found = FindVisualChildByClassName(child, targetCls, maxDepth - 1)) {
                    return found;
                }
            }
        }
    } catch (...) {
    }
    return nullptr;
}

wux::FrameworkElement FindSystemTrayFrameInTaskbar(const wux::FrameworkElement& rootFe) {
    if (!rootFe) return nullptr;
    try {
        if (winrt::get_class_name(rootFe) == L"SystemTray.SystemTrayFrame") return rootFe;
        if (auto rep = rootFe.FindName(L"TaskbarFrameRepeater").try_as<wux::DependencyObject>()) {
            int count = wuxm::VisualTreeHelper::GetChildrenCount(rep);
            for (int i = 0; i < count; ++i) {
                auto item = wuxm::VisualTreeHelper::GetChild(rep, i);
                if (!item || winrt::get_class_name(item) != L"Taskbar.TaskbarExtensionElement") continue;
                if (auto cc = item.try_as<wuxc::ContentControl>()) {
                    if (auto content = cc.Content().try_as<wux::FrameworkElement>()) {
                        if (winrt::get_class_name(content) == L"SystemTray.SystemTrayFrame") {
                            return content;
                        }
                    }
                }
            }
        }
        return FindVisualChildByClassName(rootFe, L"SystemTray.SystemTrayFrame", 10);
    } catch (...) {
    }
    return nullptr;
}

wux::XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    if (!hTaskbarWnd || !CTaskBand_ITaskListWndSite_vftable ||
        !CTaskBand_GetTaskbarHost_Original || !TaskbarHost_FrameHeight_Original ||
        !std__Ref_count_base__Decref_Original) {
        return nullptr;
    }
    HWND hTaskSwWnd = reinterpret_cast<HWND>(GetPropW(hTaskbarWnd, L"TaskbandHWND"));
    if (!hTaskSwWnd) return nullptr;
    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(hTaskSwWnd, 0));
    if (!taskBand) return nullptr;

    void* taskBandForSite = taskBand;
    bool foundSite = false;
    for (int i = 0; i < 20; ++i) {
        if (*reinterpret_cast<void**>(taskBandForSite) == CTaskBand_ITaskListWndSite_vftable) {
            foundSite = true;
            break;
        }
        taskBandForSite = reinterpret_cast<void**>(taskBandForSite) + 1;
    }
    if (!foundSite) return nullptr;

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForSite, taskbarHostSharedPtr);
    if (!taskbarHostSharedPtr[0]) {
        if (taskbarHostSharedPtr[1]) std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
        return nullptr;
    }

    size_t elemOffset = 0x10;
#if defined(_M_X64) || defined(__x86_64__)
    {
        const BYTE* b = reinterpret_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
        if (b && b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            elemOffset = b[7];
        }
    }
#elif defined(_M_ARM64)
    {
        // 7f2303d5 pacibsp
        // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
        // fd030091 mov     fp, sp
        // 080c41f8 ldr     x8, [x0, #0x10]!
        const DWORD* p = reinterpret_cast<const DWORD*>(TaskbarHost_FrameHeight_Original);
        if (p && p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            elemOffset = (p[3] >> 12) & 0xFF;
        }
    }
#else
#error "Unsupported architecture"
#endif

    wux::XamlRoot result{nullptr};
    IUnknown* elemUnk = *reinterpret_cast<IUnknown* const*>(
        reinterpret_cast<const uint8_t*>(taskbarHostSharedPtr[0]) + elemOffset);
    if (elemUnk) {
        try {
            wux::FrameworkElement taskbarElement{nullptr};
            if (SUCCEEDED(elemUnk->QueryInterface(winrt::guid_of<wux::FrameworkElement>(),
                                                  winrt::put_abi(taskbarElement))) && taskbarElement) {
                result = taskbarElement.XamlRoot();
            }
        } catch (...) {
        }
    }

    if (taskbarHostSharedPtr[1]) std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
    return result;
}

void NudgeTaskbarLayoutIfCold() {
    auto hwnds = lg::EnumCurrentProcessTaskbarWindows();
    for (HWND hwnd : hwnds) {
        SendMessageTimeoutW(hwnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0, SMTO_ABORTIFHUNG, 500, nullptr);
        SendMessageTimeoutW(hwnd, WM_SETTINGCHANGE, 0, reinterpret_cast<LPARAM>(L"TraySettings"), SMTO_ABORTIFHUNG, 500, nullptr);
    }
}

void DispatchWalkContainer(winrt::weak_ref<wux::FrameworkElement>& weakRoot, bool lowPriority = false) {
    auto fe = weakRoot.get();
    if (!fe || lg::g_unloading.load()) return;
    try {
        if (auto disp = fe.Dispatcher()) {
            auto prio = lowPriority ? wuc::CoreDispatcherPriority::Low : wuc::CoreDispatcherPriority::Normal;
            auto opGuard = lg::MakeAsyncOpGuard();
            disp.RunAsync(prio, [weakRoot, opGuard]() {
                if (lg::g_unloading.load()) return;
                if (auto live = weakRoot.get()) {
                    WalkTraySubtree(live);
                }
            });
        }
    } catch (...) {
    }
}

void SweepTaskbarColdStart() {
    if (!g_initialized.load(std::memory_order_acquire) || lg::g_unloading.load()) return;
    if (!lg::GetSettingsSnapshot().enableTray) return;

    auto hwnds = lg::EnumCurrentProcessTaskbarWindows();
    bool anyFound = false;
    for (HWND hTaskbarWnd : hwnds) {
        struct SweepParam {
            HWND hWnd;
            bool found;
        } param{hTaskbarWnd, false};
        lg::RunFromWindowThread(
            hTaskbarWnd,
            [](void* lp) {
                if (lg::g_unloading.load()) return;
                auto* sp = reinterpret_cast<SweepParam*>(lp);
                auto xamlRoot = GetTaskbarXamlRoot(sp->hWnd);
                if (!xamlRoot) return;
                try {
                    if (auto rootFe = xamlRoot.Content().try_as<wux::FrameworkElement>()) {
                        if (auto stFrame = FindSystemTrayFrameInTaskbar(rootFe)) {
                            g_trayFrameWeak = winrt::make_weak(stFrame);
                            g_systemTrayFound.store(true, std::memory_order_release);
                            uint32_t curGen = lg::g_settingsGeneration.load(std::memory_order_acquire);
                            g_lastTraySweepGen.store(curGen, std::memory_order_release);
                            g_lastTraySweepTick.store(GetTickCount64(), std::memory_order_relaxed);
                            WalkTraySubtree(stFrame);
                            sp->found = true;
                        }
                    }
                } catch (...) {
                }
            },
            &param);
        if (param.found) anyFound = true;
    }
    if (!anyFound && !g_systemTrayFound.load()) {
        NudgeTaskbarLayoutIfCold();
    }
}

void SweepContainerOnArrange(void* pThis,
                             winrt::weak_ref<wux::FrameworkElement>& storeWeak,
                             std::atomic<uint64_t>& lastTick,
                             std::atomic<uint32_t>& lastGen,
                             uint64_t minIntervalMs,
                             std::atomic<bool>* foundFlag) {
    if (lg::g_unloading.load() || !pThis) return;
    try {
        wux::FrameworkElement fe{nullptr};
        if (FAILED(reinterpret_cast<IUnknown*>(pThis)->QueryInterface(
                winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(fe))) || !fe) {
            return;
        }
        storeWeak = winrt::make_weak(fe);
        if (foundFlag) foundFlag->store(true, std::memory_order_release);
        uint32_t curGen = lg::g_settingsGeneration.load(std::memory_order_acquire);
        uint64_t now = GetTickCount64();
        if (lastGen.load(std::memory_order_acquire) == curGen &&
            (now - lastTick.load(std::memory_order_relaxed)) < minIntervalMs) {
            return;
        }
        lastGen.store(curGen, std::memory_order_release);
        lastTick.store(now, std::memory_order_relaxed);
        WalkTraySubtree(fe);
    } catch (...) {
    }
}

int32_t WINAPI SystemTrayFrame_ArrangeOverride_Hook(void* pThis, wf::Size size, wf::Size* pReturnSize) {
    int32_t hr = SystemTrayFrame_ArrangeOverride_Original(pThis, size, pReturnSize);
    SweepContainerOnArrange(pThis, g_trayFrameWeak, g_lastTraySweepTick, g_lastTraySweepGen, 250, &g_systemTrayFound);
    return hr;
}

int32_t WINAPI SystemTrayFrame_MeasureOverride_Hook(void* pThis, wf::Size size, wf::Size* pReturnSize) {
    int32_t hr = SystemTrayFrame_MeasureOverride_Original(pThis, size, pReturnSize);
    SweepContainerOnArrange(pThis, g_trayFrameWeak, g_lastTraySweepTick, g_lastTraySweepGen, 250, &g_systemTrayFound);
    return hr;
}

int32_t WINAPI Overflow_ArrangeOverride_Hook(void* pThis, wf::Size size, wf::Size* pReturnSize) {
    int32_t hr = Overflow_ArrangeOverride_Original(pThis, size, pReturnSize);
    SweepContainerOnArrange(pThis, g_overflowWeak, g_lastOverflowSweepTick, g_lastOverflowSweepGen, 80, nullptr);
    return hr;
}

int32_t WINAPI Overflow_OnApplyTemplate_Hook(void* pThis) {
    int32_t hr = Overflow_OnApplyTemplate_Original(pThis);
    if (lg::g_unloading.load() || !pThis) return hr;
    try {
        wux::FrameworkElement fe{nullptr};
        if (SUCCEEDED(reinterpret_cast<IUnknown*>(pThis)->QueryInterface(
                winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(fe))) && fe) {
            g_overflowWeak = winrt::make_weak(fe);
            DispatchWalkContainer(g_overflowWeak, true);
        }
    } catch (...) {
    }
    return hr;
}

void CaptureOverflowRootGridFromManager(void* pManager) {
    if (lg::g_unloading.load() || !pManager || g_overflowWeak.get()) return;
    // Same pattern as Windhawk's official taskbar-notification-icon-spacing mod:
    // warm TopLevelWindowForOverflowXamlIsland popups do not re-fire OnApplyTemplate/ArrangeOverride.
    IUnknown* raw = reinterpret_cast<IUnknown**>(pManager)[5];
    if (!raw) return;
    try {
        wuxc::Grid grid{nullptr};
        if (SUCCEEDED(raw->QueryInterface(winrt::guid_of<wuxc::Grid>(), winrt::put_abi(grid))) &&
            grid && grid.IsLoaded()) {
            g_overflowWeak = winrt::make_weak(grid.as<wux::FrameworkElement>());
        }
    } catch (...) {
    }
}

void ScheduleOverflowPostShowWalkOnUiThread() {
    if (lg::g_unloading.load(std::memory_order_acquire)) return;
    try {
        if (!g_overflowPostShowTimer) {
            g_overflowPostShowTimer = wux::DispatcherTimer();
            g_overflowPostShowTimer.Interval(std::chrono::milliseconds(180));
            g_overflowPostShowToken = g_overflowPostShowTimer.Tick(
                [](wf::IInspectable const&, wf::IInspectable const&) {
                    StopOverflowPostShowTimerOnUiThread();
                    if (lg::g_unloading.load(std::memory_order_acquire)) return;
                    if (auto live = g_overflowWeak.get()) {
                        WalkTraySubtree(live);
                    }
                });
        } else {
            g_overflowPostShowTimer.Stop();
        }
        g_overflowPostShowTimer.Start();
    } catch (...) {
    }
}

void WINAPI OverflowManager_OnLoaded_Hook(void* pThis, void* pSender, void* pArgs) {
    OverflowManager_OnLoaded_Original(pThis, pSender, pArgs);
    if (lg::g_unloading.load() || !pSender) return;
    try {
        IUnknown* senderUnk = *reinterpret_cast<IUnknown* const*>(pSender);
        if (!senderUnk) return;
        wux::FrameworkElement fe{nullptr};
        if (SUCCEEDED(senderUnk->QueryInterface(winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(fe))) && fe) {
            g_overflowWeak = winrt::make_weak(fe);
            DispatchWalkContainer(g_overflowWeak, false);
        }
    } catch (...) {
    }
}

void WINAPI OverflowManager_InitializeIfNeeded_Hook(void* pThis) {
    OverflowManager_InitializeIfNeeded_Original(pThis);
    if (lg::g_unloading.load()) return;
    if (!g_overflowWeak.get()) CaptureOverflowRootGridFromManager(pThis);
    if (g_overflowWeak.get()) DispatchWalkContainer(g_overflowWeak, false);
}

void WINAPI OverflowManager_Show_Hook(void* pThis, POINT pt, int32_t inputDeviceKind) {
    OverflowManager_Show_Original(pThis, pt, inputDeviceKind);
    if (lg::g_unloading.load()) return;
    {
        std::lock_guard<std::mutex> lk(g_stateMutex);
        ResetUnstyledTrayRetriesLocked();
    }
    if (!g_overflowWeak.get()) CaptureOverflowRootGridFromManager(pThis);
    if (g_overflowWeak.get()) {
        DispatchWalkContainer(g_overflowWeak, false);
        ScheduleOverflowPostShowWalkOnUiThread();
    }
}

void WINAPI SystemTrayController_UpdateOverflowIcons_Hook(void* pThis) {
    SystemTrayController_UpdateOverflowIcons_Original(pThis);
    if (lg::g_unloading.load()) return;
    if (g_overflowWeak.get()) DispatchWalkContainer(g_overflowWeak, true);
}

int32_t WINAPI ImageIconContent_MeasureOverride_Hook(void* pThis, wf::Size size, wf::Size* pReturnSize) {
    int32_t hr = ImageIconContent_MeasureOverride_Original(pThis, size, pReturnSize);
    if (lg::g_unloading.load() || !pThis) return hr;
    try {
        wux::FrameworkElement fe{nullptr};
        if (SUCCEEDED(reinterpret_cast<IUnknown*>(pThis)->QueryInterface(
                winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(fe))) &&
            fe && fe.IsLoaded() && fe.Visibility() == wux::Visibility::Visible &&
            HasNotifyIconViewAncestor(fe)) {
            if (auto img = FindChildImage(fe)) {
                ProcessImageOnUiThread(img, true);
            }
        }
    } catch (...) {
    }
    return hr;
}

void OnTaskbarFrameMeasure(void* pThis) {
    if (!g_initialized.load(std::memory_order_acquire) || lg::g_unloading.load() || !pThis) return;
    try {
        uint32_t curGen = lg::g_settingsGeneration.load(std::memory_order_acquire);
        if (g_trayFrameWeak.get() && g_lastTraySweepGen.load(std::memory_order_acquire) == curGen) {
            return;
        }
        wux::FrameworkElement fe{nullptr};
        if (SUCCEEDED(reinterpret_cast<IUnknown*>(pThis)->QueryInterface(
                winrt::guid_of<wux::FrameworkElement>(), winrt::put_abi(fe))) && fe) {
            if (auto stFrame = FindSystemTrayFrameInTaskbar(fe)) {
                g_trayFrameWeak = winrt::make_weak(stFrame);
                g_systemTrayFound.store(true, std::memory_order_release);
                g_lastTraySweepGen.store(curGen, std::memory_order_release);
                g_lastTraySweepTick.store(GetTickCount64(), std::memory_order_relaxed);
                WalkTraySubtree(stFrame);
            }
        }
    } catch (...) {
    }
}

void MarkSharedMeasureReady() {
    g_initialized.store(true, std::memory_order_release);
}

bool InitSystemTrayHooks(HMODULE sysTray) {
    if (!sysTray) return false;
    WindhawkUtils::SYMBOL_HOOK systemTrayDllHooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::ArrangeOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &SystemTrayFrame_ArrangeOverride_Original,
            SystemTrayFrame_ArrangeOverride_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &SystemTrayFrame_MeasureOverride_Original,
            SystemTrayFrame_MeasureOverride_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::NotificationAreaOverflow,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::ArrangeOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &Overflow_ArrangeOverride_Original,
            Overflow_ArrangeOverride_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::NotificationAreaOverflow,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))"},
            &Overflow_OnApplyTemplate_Original,
            Overflow_OnApplyTemplate_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::ImageIconContent,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &ImageIconContent_MeasureOverride_Original,
            ImageIconContent_MeasureOverride_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::OverflowXamlIslandManager::InitializeIfNeeded(void))"},
            &OverflowManager_InitializeIfNeeded_Original,
            OverflowManager_InitializeIfNeeded_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl winrt::SystemTray::OverflowXamlIslandManager::Show(struct tagPOINT,enum winrt::WindowsUdk::UI::Shell::InputDeviceKind))"},
            &OverflowManager_Show_Original,
            OverflowManager_Show_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::OverflowXamlIslandManager::OnLoaded(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Windows::UI::Xaml::RoutedEventArgs const &))"},
            &OverflowManager_OnLoaded_Original,
            OverflowManager_OnLoaded_Hook,
            true,
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayController::UpdateNotificationAreaOverflowIcons(void))"},
            &SystemTrayController_UpdateOverflowIcons_Original,
            SystemTrayController_UpdateOverflowIcons_Hook,
            true,
        },
    };
    bool ok = WindhawkUtils::HookSymbols(sysTray, systemTrayDllHooks, ARRAYSIZE(systemTrayDllHooks));
    if (ok &&
        (SystemTrayFrame_ArrangeOverride_Original || SystemTrayFrame_MeasureOverride_Original ||
         Overflow_ArrangeOverride_Original || Overflow_OnApplyTemplate_Original ||
         ImageIconContent_MeasureOverride_Original || OverflowManager_InitializeIfNeeded_Original ||
         OverflowManager_Show_Original || OverflowManager_OnLoaded_Original ||
         SystemTrayController_UpdateOverflowIcons_Original)) {
        g_initialized.store(true, std::memory_order_release);
        Wh_Log(L"[Tray] SystemTray.dll hooks initialized");
        return true;
    }
    return false;
}

bool InitTaskbarDllHooks(HMODULE taskbarDll) {
    if (!taskbarDll) return false;
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable, nullptr, true,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original, nullptr, true,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original, nullptr, true,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original, nullptr, true,
        },
    };
    bool ok = WindhawkUtils::HookSymbols(taskbarDll, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
    if (ok && CTaskBand_GetTaskbarHost_Original) {
        g_initialized.store(true, std::memory_order_release);
        Wh_Log(L"[Tray] taskbar.dll lookups initialized");
        return true;
    }
    return false;
}

void OnSettingsChanged() {
    if (!g_initialized.load(std::memory_order_acquire)) return;
    lg::OpticalSettings cfg = lg::GetSettingsSnapshot();
    SyncWhitelistFromSettings(cfg);
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_lru.PurgeStale(cfg.opticalGeneration);
    }
    auto hwnds = lg::EnumCurrentProcessTaskbarWindows();
    if (!hwnds.empty()) {
        bool needCold = false;
        lg::RunFromWindowThread(
            hwnds[0],
            [](void* p) {
                bool* outNeedCold = reinterpret_cast<bool*>(p);
                lg::OpticalSettings cur = lg::GetSettingsSnapshot();
                ReapplyOrRestoreAllDispatchers(!cur.enableTray);
                if (cur.enableTray) {
                    if (g_trayFrameWeak.get()) {
                        DispatchWalkContainer(g_trayFrameWeak, false);
                    } else if (outNeedCold) {
                        *outNeedCold = true;
                    }
                    DispatchWalkContainer(g_overflowWeak, true);
                }
            },
            &needCold);
        if (needCold) {
            SweepTaskbarColdStart();
        }
    }
}

void BeforeUninit() {
    if (!g_initialized.load(std::memory_order_acquire)) return;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        ClearRtbQueueLocked();
    }
    {
        std::vector<std::shared_ptr<PendingRtbOp>> rtbCancel;
        std::vector<wf::IAsyncAction> sbsCancel;
        {
            std::lock_guard<std::mutex> lk(g_keepMutex);
            rtbCancel = g_keepRtbOps;
            sbsCancel = g_keepSbsOps;
        }
        for (auto& op : rtbCancel) {
            if (!op) continue;
            try { if (op->renderOp) op->renderOp.Cancel(); } catch (...) {}
            try { if (op->pixOp) op->pixOp.Cancel(); } catch (...) {}
        }
        for (auto& act : sbsCancel) {
            try { if (act) act.Cancel(); } catch (...) {}
        }
    }
    auto hwnds = lg::EnumCurrentProcessTaskbarWindows();
    for (HWND hwnd : hwnds) {
        lg::RunFromWindowThread(
            hwnd,
            [](void*) { RestoreAndDetachAccessibleOnCurrentUiThread(); },
            nullptr);
    }
    ReapplyOrRestoreAllDispatchers(true);
    while (lg::g_pendingAsyncOps.load(std::memory_order_acquire) > 0) {
        Sleep(10);
    }
    if (!hwnds.empty()) {
        lg::RunFromWindowThread(
            hwnds[0],
            [](void*) {
                StopOverflowPostShowTimerOnUiThread();
                g_overflowWeak = nullptr;
                g_trayFrameWeak = nullptr;
                std::lock_guard<std::mutex> lock(g_stateMutex);
                g_imgMap.reset();
            },
            nullptr);
    }
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_lru.Clear();
    }
    {
        std::lock_guard<std::mutex> lk(g_keepMutex);
        g_keepRtbOps.clear();
        g_keepSbsOps.clear();
    }
}

}  // namespace tray

// ===========================================================================
// Subsystem 3: Start Menu Icons (StartMenuExperienceHost.exe)
// ===========================================================================

namespace startmenu {

constexpr size_t kMaxSbsRecords = 1024;
constexpr int kMaxConcurrentRtb = 6;

struct SbsRecord {
    winrt::weak_ref<wuxmi::SoftwareBitmapSource> weakSbs;
    lg::RawImage origBgra;
    uint64_t origHash = 0;
    uint64_t lastGlassPremulHash = 0;
    uint32_t appliedGeneration = 0;
    bool approvedAppIcon = false;
    bool disallowedUiIcon = false;
    bool captureInFlight = false;
    uint32_t captureAttemptedGen = 0;
};

struct ImgRecord {
    winrt::weak_ref<wuxc::Image> weakImg;
    wuxm::ImageSource origNonSbsSource{nullptr};
    winrt::weak_ref<wuxmi::SoftwareBitmapSource> glassSbsOverlay;
    lg::RawImage origBgra;
    uint64_t origHash = 0;
    uint32_t appliedGeneration = 0;
    bool captureInFlight = false;
    uint32_t captureAttemptedGen = 0;
    bool callbacksAttached = false;
    int64_t propToken = 0;
    winrt::event_token openedToken{};
};

struct PendingRtbOp {
    wf::IAsyncAction renderOp{nullptr};
    wf::IAsyncOperation<wss::IBuffer> pixOp{nullptr};
};

struct CaptureTask {
    winrt::weak_ref<wuxc::Image> weakImg;
    void* imgKey = nullptr;
    void* sbsKey = nullptr;
    bool isSbs = false;
    std::wstring uriKey;
};

std::mutex g_stateMutex;
std::atomic<int> g_activeRtbCount{0};
std::atomic<bool> g_hookInstalled{false};
std::atomic<uint64_t> g_lastWalkTick{0};
std::atomic<uint64_t> g_pendingTrailingScanTick{0};

std::unordered_map<void*, SbsRecord> g_sbsMap;
[[clang::no_destroy]] std::optional<std::unordered_map<void*, ImgRecord>> g_imgMap;
std::unordered_map<std::wstring, lg::RawImage> g_uriOrigCache;
std::deque<CaptureTask> g_rtbQueue;
lg::BoundedLruCache<lg::RawImage> g_lru(256, lg::kMaxCacheBytes);

std::unordered_map<void*, ImgRecord>& EnsureImgMapLocked() {
    if (!g_imgMap.has_value()) {
        g_imgMap.emplace();
    }
    return *g_imgMap;
}

std::mutex g_keepMutex;
std::vector<std::shared_ptr<PendingRtbOp>> g_keepRtbOps;
std::vector<wf::IAsyncAction> g_keepSbsOps;

std::atomic<HWND> g_coreWnd{nullptr};
[[clang::no_destroy]] wux::FrameworkElement g_rootFe{nullptr};
[[clang::no_destroy]] wuc::CoreWindow g_coreWinObj{nullptr};
[[clang::no_destroy]] wux::Window g_xamlWinObj{nullptr};
winrt::event_token g_layoutUpdatedToken{};
winrt::event_token g_coreVisToken{};
winrt::event_token g_winActToken{};
bool g_uiEventsHooked = false;

std::mutex g_cvMutex;
std::condition_variable g_cv;
[[clang::no_destroy]] std::optional<std::thread> g_worker;

thread_local bool t_inOurSetBitmap = false;
thread_local bool t_inImgSourceOverride = false;

using SetBitmapAsync_t = int32_t(WINAPI*)(void* pThis, void* pBitmap, void** ppAsyncAction);
SetBitmapAsync_t SetBitmapAsync_Original = nullptr;

bool IsWindowCloaked(HWND hwnd) {
    if (!hwnd) return true;
    BOOL cloaked = FALSE;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked)))) {
        return cloaked != FALSE;
    }
    return false;
}

bool IsStartMenuVisibleOnScreen(HWND hwnd) {
    return hwnd && IsWindow(hwnd) && IsWindowVisible(hwnd) && !IsWindowCloaked(hwnd);
}

bool ExtractStraightFromSoftwareBitmap(const wgi::SoftwareBitmap& bmp,
                                       lg::RawImage& outStraight,
                                       uint64_t& outPremulHash) {
    if (!bmp) return false;
    try {
        int32_t w = bmp.PixelWidth();
        int32_t h = bmp.PixelHeight();
        if (w <= 0 || h <= 0 || w > 512 || h > 512) return false;

        wgi::SoftwareBitmap readBmp = bmp;
        bool isPremul = (bmp.BitmapAlphaMode() == wgi::BitmapAlphaMode::Premultiplied);
        if (bmp.BitmapPixelFormat() != wgi::BitmapPixelFormat::Bgra8 ||
            bmp.BitmapAlphaMode() == wgi::BitmapAlphaMode::Ignore) {
            readBmp = wgi::SoftwareBitmap::Convert(
                bmp, wgi::BitmapPixelFormat::Bgra8, wgi::BitmapAlphaMode::Premultiplied);
            isPremul = true;
        }
        uint32_t byteLen = static_cast<uint32_t>(w) * static_cast<uint32_t>(h) * 4u;
        wss::Buffer buf(byteLen);
        buf.Length(byteLen);
        readBmp.CopyToBuffer(buf);

        static constexpr GUID kIBufferByteAccessIid = {
            0x905a0fef, 0xbc53, 0x11df, {0x8c, 0x49, 0x00, 0x1e, 0x4f, 0xc6, 0x86, 0xda}};
        winrt::com_ptr<::Windows::Storage::Streams::IBufferByteAccess> access;
        IUnknown* rawBuf = reinterpret_cast<IUnknown*>(winrt::get_abi(buf));
        BYTE* pixels = nullptr;
        if (rawBuf && SUCCEEDED(rawBuf->QueryInterface(kIBufferByteAccessIid, reinterpret_cast<void**>(access.put()))) &&
            access && SUCCEEDED(access->Buffer(&pixels)) && pixels) {
            outPremulHash = isPremul ? lg::Fnv1a64(pixels, byteLen) : 0;
            return lg::ExtractStraightFromBuffer(
                buf, static_cast<uint32_t>(w), static_cast<uint32_t>(h),
                isPremul, 512, false, outStraight);
        }
        return false;
    } catch (...) {
        return false;
    }
}

bool TransformRawWithLru(const lg::RawImage& origStraight,
                         uint64_t origHash,
                         const lg::OpticalSettings& cfg,
                         lg::RawImage& outPremul,
                         uint64_t& outPremulHash) {
    if (origStraight.width == 0 || origStraight.height == 0 || origStraight.bgra.empty()) return false;
    lg::CacheKey key{origHash, origStraight.width, origStraight.height, cfg.opticalGeneration};
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_lru.Get(key, outPremul, outPremulHash)) {
            return true;
        }
    }

    lg::RenderOpticalLiquidGlass(origStraight, cfg, outPremul, true);
    outPremulHash = lg::Fnv1a64(outPremul.bgra.data(), outPremul.bgra.size());

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_lru.Put(key, outPremul, outPremulHash, outPremul.bgra.size());
    }
    return true;
}

void KeepSbsAction(wf::IAsyncAction const& act) {
    if (!act) return;
    {
        std::lock_guard<std::mutex> lk(g_keepMutex);
        g_keepSbsOps.push_back(act);
    }
    auto opGuard = lg::MakeAsyncOpGuard();
    act.Completed([act, opGuard](wf::IAsyncAction const&, wf::AsyncStatus) {
        std::lock_guard<std::mutex> lk(g_keepMutex);
        for (size_t i = 0; i < g_keepSbsOps.size(); ++i) {
            if (winrt::get_abi(g_keepSbsOps[i]) == winrt::get_abi(act)) {
                g_keepSbsOps[i] = std::move(g_keepSbsOps.back());
                g_keepSbsOps.pop_back();
                break;
            }
        }
    });
}

bool ApplyPixelsToSbs(const wuxmi::SoftwareBitmapSource& sbs, const lg::RawImage& premul) {
    if (!sbs) return false;
    wgi::SoftwareBitmap bmp = lg::MakePremulSoftwareBitmap(premul);
    if (!bmp) return false;
    try {
        t_inOurSetBitmap = true;
        auto act = sbs.SetBitmapAsync(bmp);
        t_inOurSetBitmap = false;
        KeepSbsAction(act);
        return true;
    } catch (...) {
        t_inOurSetBitmap = false;
        return false;
    }
}

void PruneMapsLocked() {
    if (g_sbsMap.size() > kMaxSbsRecords) {
        std::erase_if(g_sbsMap, [](const auto& kv) { return !kv.second.weakSbs.get(); });
    }
    if (g_imgMap.has_value() && g_imgMap->size() > kMaxSbsRecords) {
        std::erase_if(*g_imgMap, [](const auto& kv) { return !kv.second.weakImg.get(); });
    }
}

int32_t WINAPI SetBitmapAsync_Hook(void* pThis, void* pBitmap, void** ppAsyncAction) {
    if (t_inOurSetBitmap || lg::g_unloading.load(std::memory_order_acquire) || !pThis || !pBitmap) {
        return SetBitmapAsync_Original(pThis, pBitmap, ppAsyncAction);
    }

    try {
        wuxmi::SoftwareBitmapSource sbs{nullptr};
        winrt::copy_from_abi(sbs, pThis);
        wgi::SoftwareBitmap inBmp{nullptr};
        winrt::copy_from_abi(inBmp, pBitmap);

        void* key = lg::GetCanonicalUnknown(reinterpret_cast<IUnknown*>(pThis));
        lg::RawImage straight;
        uint64_t premulHash = 0;
        if (key && sbs && inBmp && ExtractStraightFromSoftwareBitmap(inBmp, straight, premulHash)) {
            uint64_t straightHash = lg::Fnv1a64(straight.bgra.data(), straight.bgra.size());
            lg::OpticalSettings cfg = lg::GetSettingsSnapshot();
            bool shouldTransformInline = false;
            bool isEcho = false;

            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                auto& rec = g_sbsMap[key];
                rec.weakSbs = winrt::make_weak(sbs);
                if (premulHash != 0 && premulHash == rec.lastGlassPremulHash) {
                    isEcho = true;
                } else {
                    rec.origBgra = std::move(straight);
                    rec.origHash = straightHash;
                    rec.appliedGeneration = 0;
                    rec.lastGlassPremulHash = 0;
                    rec.captureInFlight = false;
                    const bool iconSized = (rec.origBgra.width >= 16 && rec.origBgra.height >= 16 &&
                                            rec.origBgra.width <= 256 && rec.origBgra.height <= 256);
                    shouldTransformInline =
                        (!rec.disallowedUiIcon && (rec.approvedAppIcon || iconSized) && cfg.enableStartMenu);
                }
                PruneMapsLocked();
            }

            if (!isEcho && shouldTransformInline) {
                lg::RawImage origSnap;
                uint64_t origH = 0;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    auto it = g_sbsMap.find(key);
                    if (it != g_sbsMap.end()) {
                        origSnap = it->second.origBgra;
                        origH = it->second.origHash;
                    }
                }
                lg::RawImage glassPremul;
                uint64_t glassPremulHash = 0;
                if (!origSnap.bgra.empty() &&
                    TransformRawWithLru(origSnap, origH, cfg, glassPremul, glassPremulHash)) {
                    wgi::SoftwareBitmap glassBmp = lg::MakePremulSoftwareBitmap(glassPremul);
                    if (glassBmp) {
                        t_inOurSetBitmap = true;
                        int32_t hr = SetBitmapAsync_Original(pThis, winrt::get_abi(glassBmp), ppAsyncAction);
                        t_inOurSetBitmap = false;
                        if (SUCCEEDED(hr)) {
                            std::lock_guard<std::mutex> lock(g_stateMutex);
                            auto it = g_sbsMap.find(key);
                            if (it != g_sbsMap.end()) {
                                it->second.appliedGeneration = cfg.generation;
                                it->second.lastGlassPremulHash = glassPremulHash;
                            }
                            return hr;
                        }
                    }
                }
            } else if (!isEcho && cfg.enableStartMenu) {
                g_pendingTrailingScanTick.store(GetTickCount64(), std::memory_order_release);
                g_cv.notify_all();
            }
        }
    } catch (...) {
        t_inOurSetBitmap = false;
    }

    return SetBitmapAsync_Original(pThis, pBitmap, ppAsyncAction);
}

void EnsureSetBitmapHookInstalledOnUiThread() {
    if (g_hookInstalled.load(std::memory_order_acquire)) return;
    try {
        wuxmi::SoftwareBitmapSource probe;
        auto iface = probe.try_as<wuxmi::ISoftwareBitmapSource>();
        if (!iface) return;
        void** vtbl = *reinterpret_cast<void***>(winrt::get_abi(iface));
        if (!vtbl || !vtbl[6]) return;

        void* target = vtbl[6];
        if (!g_hookInstalled.exchange(true, std::memory_order_acq_rel)) {
            if (WindhawkUtils::SetFunctionHook(
                    reinterpret_cast<SetBitmapAsync_t>(target),
                    SetBitmapAsync_Hook,
                    &SetBitmapAsync_Original)) {
                Wh_ApplyHookOperations();
                Wh_Log(L"[StartMenu] SoftwareBitmapSource::SetBitmapAsync hooked");
            } else {
                g_hookInstalled.store(false, std::memory_order_release);
            }
        }
    } catch (...) {
        g_hookInstalled.store(false, std::memory_order_release);
    }
}

bool IsDisallowedStartMenuUiImage(const wuxc::Image& img) {
    if (!img) return true;
    try {
        std::wstring nm(img.Name());
        if (nm == L"SearchIconOff" || nm == L"SearchIconOn" ||
            nm == L"PlaceholderIcon" || nm == L"SearchBoxOnTaskbarGleamImage") {
            return true;
        }
        wux::DependencyObject cur = img;
        for (int depth = 0; depth < 16 && cur; ++depth) {
            cur = wuxm::VisualTreeHelper::GetParent(cur);
            if (!cur) break;
            std::wstring pCls(winrt::get_class_name(cur));
            std::wstring pName;
            if (auto fe = cur.try_as<wux::FrameworkElement>()) pName = fe.Name();
            if (lg::ContainsNoCase(pName, L"UserTile") || lg::ContainsNoCase(pCls, L"UserTile") ||
                lg::ContainsNoCase(pCls, L"AccountControl") || lg::ContainsNoCase(pCls, L"PersonPicture") ||
                lg::ContainsNoCase(pName, L"PersonPicture") || lg::ContainsNoCase(pCls, L"SearchBox") ||
                lg::ContainsNoCase(pName, L"SearchBox") || lg::ContainsNoCase(pCls, L"Cortana") ||
                lg::ContainsNoCase(pName, L"RightCompanion")) {
                return true;
            }
        }
        return false;
    } catch (...) {
        return false;
    }
}

bool IsApprovedStartMenuIconImage(const wuxc::Image& img) {
    if (!img || IsDisallowedStartMenuUiImage(img)) return false;
    try {
        std::wstring nm(img.Name());
        double aw = img.ActualWidth();
        double ah = img.ActualHeight();
        if (aw > 0.0 && ah > 0.0 && (aw < 8.0 || ah < 8.0 || aw > 128.0 || ah > 128.0)) {
            return false;
        }
        bool nameMatched = (nm == L"Logo" || nm == L"AllAppsItemLogo" || nm == L"AllAppsTileLogo" ||
                            nm == L"AppListItemLogo" || nm == L"FolderItemLogo" || nm == L"TileLogo" ||
                            nm == L"AppIcon");
        bool parentMatched = false;

        wux::DependencyObject cur = img;
        for (int depth = 0; depth < 16 && cur; ++depth) {
            cur = wuxm::VisualTreeHelper::GetParent(cur);
            if (!cur) break;
            std::wstring pCls(winrt::get_class_name(cur));
            std::wstring pName;
            if (auto fe = cur.try_as<wux::FrameworkElement>()) pName = fe.Name();
            if (depth <= 2 && (pName == L"LogoContainer" || pName == L"LogoBackgroundPlate" ||
                               pName == L"LogoBorder" || pName == L"LogosContainer")) {
                parentMatched = true;
            }
            if (lg::ContainsNoCase(pCls, L"FolderModal") || lg::ContainsNoCase(pName, L"FolderModal") ||
                lg::ContainsNoCase(pCls, L"ExpandedFolder") || lg::ContainsNoCase(pName, L"ExpandedFolder") ||
                lg::ContainsNoCase(pName, L"FolderList") || lg::ContainsNoCase(pName, L"FolderRegion") ||
                lg::ContainsNoCase(pCls, L"PinnedListTile") || lg::ContainsNoCase(pCls, L"UniversalTileContainer") ||
                lg::ContainsNoCase(pName, L"LogosItemsControl") || lg::ContainsNoCase(pCls, L"GridViewItem") ||
                lg::ContainsNoCase(pCls, L"ListViewItem")) {
                parentMatched = true;
            }
        }
        return nameMatched || parentMatched;
    } catch (...) {
        return false;
    }
}

void ScanStartMenuOnUiThread(bool allowCapture);
void PumpColdCaptureQueue();

void ApplyToImgNonSbs(const wuxc::Image& img, void* imgKey, const lg::OpticalSettings& cfg) {
    lg::RawImage origSnap;
    uint64_t origH = 0;
    wuxm::ImageSource origSrc{nullptr};
    uint32_t curApplied = 0;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (!g_imgMap.has_value()) return;
        auto it = g_imgMap->find(imgKey);
        if (it == g_imgMap->end()) return;
        origSnap = it->second.origBgra;
        origH = it->second.origHash;
        origSrc = it->second.origNonSbsSource;
        curApplied = it->second.appliedGeneration;
    }

    if (!cfg.enableStartMenu || lg::g_unloading.load(std::memory_order_acquire)) {
        if (curApplied != 0 && origSrc) {
            try {
                t_inImgSourceOverride = true;
                img.Source(origSrc);
                t_inImgSourceOverride = false;
                std::lock_guard<std::mutex> lock(g_stateMutex);
                if (g_imgMap.has_value()) {
                    auto it = g_imgMap->find(imgKey);
                    if (it != g_imgMap->end()) {
                        it->second.appliedGeneration = 0;
                        it->second.glassSbsOverlay = nullptr;
                    }
                }
            } catch (...) {
                t_inImgSourceOverride = false;
            }
        }
        return;
    }

    if (origSnap.bgra.empty() || curApplied == cfg.generation) return;

    lg::RawImage premul;
    uint64_t premulHash = 0;
    if (!TransformRawWithLru(origSnap, origH, cfg, premul, premulHash)) return;
    wuxmi::SoftwareBitmapSource glassSbs;
    if (!ApplyPixelsToSbs(glassSbs, premul)) return;
    try {
        t_inImgSourceOverride = true;
        img.Source(glassSbs);
        t_inImgSourceOverride = false;
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_imgMap.has_value()) {
            auto it = g_imgMap->find(imgKey);
            if (it != g_imgMap->end()) {
                it->second.glassSbsOverlay = winrt::make_weak(glassSbs);
                it->second.appliedGeneration = cfg.generation;
            }
        }
    } catch (...) {
        t_inImgSourceOverride = false;
    }
}

void ApplyToSbsKey(void* sbsKey, const lg::OpticalSettings& cfg) {
    wuxmi::SoftwareBitmapSource sbs{nullptr};
    lg::RawImage origSnap;
    uint64_t origH = 0;
    uint32_t curApplied = 0;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        auto it = g_sbsMap.find(sbsKey);
        if (it == g_sbsMap.end()) return;
        sbs = it->second.weakSbs.get();
        origSnap = it->second.origBgra;
        origH = it->second.origHash;
        curApplied = it->second.appliedGeneration;
    }
    if (!sbs || origSnap.bgra.empty()) return;

    if (!cfg.enableStartMenu || lg::g_unloading.load(std::memory_order_acquire)) {
        if (curApplied == 0) return;
        lg::RawImage origPremul;
        lg::StraightToPremul(origSnap, origPremul);
        if (ApplyPixelsToSbs(sbs, origPremul)) {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            auto it = g_sbsMap.find(sbsKey);
            if (it != g_sbsMap.end()) {
                it->second.appliedGeneration = 0;
                it->second.lastGlassPremulHash = 0;
            }
        }
        return;
    }

    if (curApplied == cfg.generation) return;

    lg::RawImage premul;
    uint64_t premulHash = 0;
    if (TransformRawWithLru(origSnap, origH, cfg, premul, premulHash) &&
        ApplyPixelsToSbs(sbs, premul)) {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        auto it = g_sbsMap.find(sbsKey);
        if (it != g_sbsMap.end()) {
            it->second.appliedGeneration = cfg.generation;
            it->second.lastGlassPremulHash = premulHash;
        }
    }
}

void QueueColdCapture(const wuxc::Image& img, void* imgKey, void* sbsKey,
                      bool isSbs, const std::wstring& uriKey, uint32_t gen) {
    if (!img || !imgKey || lg::g_unloading.load(std::memory_order_acquire)) return;
    if (img.Visibility() != wux::Visibility::Visible || img.ActualWidth() < 8.0 || img.ActualHeight() < 8.0) {
        return;
    }

    std::lock_guard<std::mutex> lock(g_stateMutex);
    if (isSbs) {
        auto& rec = g_sbsMap[sbsKey];
        if (!rec.origBgra.bgra.empty() || rec.captureInFlight || rec.captureAttemptedGen == gen) return;
        rec.captureInFlight = true;
        rec.captureAttemptedGen = gen;
    } else {
        auto& rec = EnsureImgMapLocked()[imgKey];
        if (!rec.origBgra.bgra.empty() || rec.captureInFlight || rec.captureAttemptedGen == gen) return;
        rec.captureInFlight = true;
        rec.captureAttemptedGen = gen;
    }
    if (g_rtbQueue.size() < 256) {
        g_rtbQueue.push_back(CaptureTask{winrt::make_weak(img), imgKey, sbsKey, isSbs, uriKey});
    } else {
        if (isSbs) g_sbsMap[sbsKey].captureInFlight = false;
        else if (g_imgMap.has_value()) (*g_imgMap)[imgKey].captureInFlight = false;
    }
}

void ClearCaptureInFlightFlag(const CaptureTask& task, bool resetGen = false) {
    std::lock_guard<std::mutex> lock(g_stateMutex);
    if (task.isSbs) {
        auto it = g_sbsMap.find(task.sbsKey);
        if (it != g_sbsMap.end()) {
            it->second.captureInFlight = false;
            if (resetGen) it->second.captureAttemptedGen = 0;
        }
    } else if (g_imgMap.has_value()) {
        auto it = g_imgMap->find(task.imgKey);
        if (it != g_imgMap->end()) {
            it->second.captureInFlight = false;
            if (resetGen) it->second.captureAttemptedGen = 0;
        }
    }
}

void StartSingleRtbCapture(const CaptureTask& task) {
    if (lg::g_unloading.load(std::memory_order_acquire) || !IsStartMenuVisibleOnScreen(g_coreWnd.load(std::memory_order_acquire))) {
        ClearCaptureInFlightFlag(task, true);
        return;
    }
    auto img = task.weakImg.get();
    if (!img) {
        ClearCaptureInFlightFlag(task);
        return;
    }
    try {
        if (img.Visibility() != wux::Visibility::Visible ||
            img.ActualWidth() < 8.0 || img.ActualHeight() < 8.0 || !img.Source()) {
            ClearCaptureInFlightFlag(task, true);
            return;
        }

        bool reuseSbs = false;
        bool reuseUri = false;
        lg::OpticalSettings reuseCfg = lg::GetSettingsSnapshot();
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (task.isSbs) {
                auto it = g_sbsMap.find(task.sbsKey);
                if (it != g_sbsMap.end() && !it->second.origBgra.bgra.empty()) {
                    it->second.captureInFlight = false;
                    reuseSbs = true;
                }
            } else if (!task.uriKey.empty()) {
                auto uit = g_uriOrigCache.find(task.uriKey);
                if (uit != g_uriOrigCache.end() && g_imgMap.has_value()) {
                    auto it = g_imgMap->find(task.imgKey);
                    if (it != g_imgMap->end()) {
                        it->second.origBgra = uit->second;
                        it->second.origHash = lg::Fnv1a64(uit->second.bgra.data(), uit->second.bgra.size());
                        it->second.captureInFlight = false;
                    }
                    reuseUri = true;
                }
            }
        }
        if (reuseSbs) {
            ApplyToSbsKey(task.sbsKey, reuseCfg);
            return;
        }
        if (reuseUri) {
            ApplyToImgNonSbs(img, task.imgKey, reuseCfg);
            return;
        }

        g_activeRtbCount.fetch_add(1, std::memory_order_acq_rel);
        auto opGuard = lg::MakeAsyncOpGuard();

        wuxmi::RenderTargetBitmap rtb;
        auto renderOp = rtb.RenderAsync(img);
        auto keeper = std::make_shared<PendingRtbOp>();
        keeper->renderOp = renderOp;
        {
            std::lock_guard<std::mutex> lk(g_keepMutex);
            g_keepRtbOps.push_back(keeper);
        }

        auto finishKeep = [keeper]() {
            {
                std::lock_guard<std::mutex> lk(g_keepMutex);
                std::erase(g_keepRtbOps, keeper);
            }
            g_activeRtbCount.fetch_sub(1, std::memory_order_acq_rel);
            if (!lg::g_unloading.load(std::memory_order_acquire)) {
                PumpColdCaptureQueue();
            }
        };

        renderOp.Completed([rtb, keeper, task, finishKeep, opGuard](wf::IAsyncAction const&, wf::AsyncStatus st) {
            if (lg::g_unloading.load(std::memory_order_acquire) || st != wf::AsyncStatus::Completed) {
                ClearCaptureInFlightFlag(task, st != wf::AsyncStatus::Completed);
                finishKeep();
                return;
            }
            try {
                int32_t pw = rtb.PixelWidth();
                int32_t ph = rtb.PixelHeight();
                if (pw <= 0 || ph <= 0 || pw > 512 || ph > 512) {
                    ClearCaptureInFlightFlag(task, true);
                    finishKeep();
                    return;
                }
                auto pixOp = rtb.GetPixelsAsync();
                keeper->pixOp = pixOp;
                pixOp.Completed([rtb, keeper, pw, ph, task, finishKeep, opGuard](
                                    wf::IAsyncOperation<wss::IBuffer> const& op, wf::AsyncStatus pst) {
                    if (lg::g_unloading.load(std::memory_order_acquire) || pst != wf::AsyncStatus::Completed) {
                        ClearCaptureInFlightFlag(task, pst != wf::AsyncStatus::Completed);
                        finishKeep();
                        return;
                    }
                    try {
                        wss::IBuffer buf = op.GetResults();
                        lg::RawImage straight;
                        if (!lg::ExtractStraightFromBuffer(
                                buf, static_cast<uint32_t>(pw), static_cast<uint32_t>(ph),
                                true, 512, false, straight)) {
                            ClearCaptureInFlightFlag(task, true);
                            finishKeep();
                            return;
                        }
                        uint64_t sh = lg::Fnv1a64(straight.bgra.data(), straight.bgra.size());
                        {
                            std::lock_guard<std::mutex> lock(g_stateMutex);
                            if (task.isSbs) {
                                auto& rec = g_sbsMap[task.sbsKey];
                                rec.captureInFlight = false;
                                if (rec.origBgra.bgra.empty()) {
                                    rec.origBgra = std::move(straight);
                                    rec.origHash = sh;
                                }
                            } else if (g_imgMap.has_value()) {
                                auto& rec = (*g_imgMap)[task.imgKey];
                                rec.captureInFlight = false;
                                if (rec.origBgra.bgra.empty()) {
                                    rec.origBgra = straight;
                                    rec.origHash = sh;
                                }
                                if (!task.uriKey.empty() && g_uriOrigCache.size() < 128) {
                                    g_uriOrigCache.try_emplace(task.uriKey, std::move(straight));
                                }
                            }
                        }

                        auto dispatchApply = [task]() {
                            if (lg::g_unloading.load(std::memory_order_acquire)) return;
                            lg::OpticalSettings latest = lg::GetSettingsSnapshot();
                            if (task.isSbs) {
                                ApplyToSbsKey(task.sbsKey, latest);
                            } else if (auto im = task.weakImg.get()) {
                                ApplyToImgNonSbs(im, task.imgKey, latest);
                            }
                        };

                        if (auto im = task.weakImg.get()) {
                            auto disp = im.Dispatcher();
                            if (disp && !disp.HasThreadAccess()) {
                                auto applyGuard = lg::MakeAsyncOpGuard();
                                disp.RunAsync(wuc::CoreDispatcherPriority::Normal, [dispatchApply, applyGuard]() { dispatchApply(); });
                            } else {
                                dispatchApply();
                            }
                        }
                    } catch (...) {
                        ClearCaptureInFlightFlag(task);
                    }
                    finishKeep();
                });
            } catch (...) {
                ClearCaptureInFlightFlag(task);
                finishKeep();
            }
        });
    } catch (...) {
        ClearCaptureInFlightFlag(task);
    }
}

void PumpColdCaptureQueue() {
    while (!lg::g_unloading.load(std::memory_order_acquire) &&
           g_activeRtbCount.load(std::memory_order_acquire) < kMaxConcurrentRtb) {
        CaptureTask next;
        bool hasNext = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (!g_rtbQueue.empty()) {
                next = std::move(g_rtbQueue.front());
                g_rtbQueue.pop_front();
                hasNext = true;
            }
        }
        if (!hasNext) break;
        StartSingleRtbCapture(next);
    }
}

void ProcessImageElement(const wuxc::Image& img, const lg::OpticalSettings& cfg, bool allowCapture) {
    if (!img || lg::g_unloading.load(std::memory_order_acquire)) return;
    void* imgKey = lg::GetCanonicalInspectable(img);
    if (!imgKey) return;

    bool needAttach = false;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        auto& irec = EnsureImgMapLocked()[imgKey];
        irec.weakImg = winrt::make_weak(img);
        needAttach = !irec.callbacksAttached;
        if (needAttach) irec.callbacksAttached = true;
    }

    if (needAttach) {
        try {
            auto weakImg = winrt::make_weak(img);
            int64_t pTok = img.RegisterPropertyChangedCallback(
                wuxc::Image::SourceProperty(),
                [weakImg, imgKey](wux::DependencyObject const&, wux::DependencyProperty const&) {
                    if (t_inImgSourceOverride || lg::g_unloading.load(std::memory_order_acquire)) return;
                    if (auto im = weakImg.get()) {
                        auto s = im.Source();
                        {
                            std::lock_guard<std::mutex> lock(g_stateMutex);
                            if (g_imgMap.has_value()) {
                                auto it = g_imgMap->find(imgKey);
                                if (it != g_imgMap->end()) {
                                    auto ov = it->second.glassSbsOverlay.get();
                                    if (ov && s && winrt::get_abi(ov) == winrt::get_abi(s)) return;
                                    if (s) {
                                        it->second.origNonSbsSource = s.try_as<wuxmi::SoftwareBitmapSource>() ? nullptr : s;
                                    }
                                    it->second.origBgra.bgra.clear();
                                    it->second.origHash = 0;
                                    it->second.appliedGeneration = 0;
                                    it->second.captureAttemptedGen = 0;
                                }
                            }
                        }
                        lg::OpticalSettings cur = lg::GetSettingsSnapshot();
                        if (cur.enableStartMenu) {
                            ProcessImageElement(im, cur, IsStartMenuVisibleOnScreen(g_coreWnd.load(std::memory_order_acquire)));
                        }
                    }
                });
            auto oTok = img.ImageOpened([weakImg](wf::IInspectable const&, wux::RoutedEventArgs const&) {
                if (lg::g_unloading.load(std::memory_order_acquire)) return;
                if (auto im = weakImg.get()) {
                    lg::OpticalSettings cur = lg::GetSettingsSnapshot();
                    if (cur.enableStartMenu) {
                        ProcessImageElement(im, cur, IsStartMenuVisibleOnScreen(g_coreWnd.load(std::memory_order_acquire)));
                    }
                }
            });
            std::lock_guard<std::mutex> lock(g_stateMutex);
            if (g_imgMap.has_value()) {
                auto it = g_imgMap->find(imgKey);
                if (it != g_imgMap->end()) {
                    it->second.propToken = pTok;
                    it->second.openedToken = oTok;
                }
            }
        } catch (...) {
        }
    }

    auto src = img.Source();
    if (!src) return;

    if (auto sbs = src.try_as<wuxmi::SoftwareBitmapSource>()) {
        void* sbsKey = lg::GetCanonicalInspectable(sbs);
        if (!sbsKey) return;

        bool hasOrig = false;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            auto& srec = g_sbsMap[sbsKey];
            srec.weakSbs = winrt::make_weak(sbs);
            srec.approvedAppIcon = true;
            hasOrig = !srec.origBgra.bgra.empty();
            if (g_imgMap.has_value()) {
                auto it = g_imgMap->find(imgKey);
                if (it != g_imgMap->end()) it->second.origNonSbsSource = nullptr;
            }
        }
        if (hasOrig) {
            ApplyToSbsKey(sbsKey, cfg);
        } else if (cfg.enableStartMenu && allowCapture) {
            QueueColdCapture(img, imgKey, sbsKey, true, L"", cfg.generation);
        }
        return;
    }

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_imgMap.has_value()) {
            auto it = g_imgMap->find(imgKey);
            if (it != g_imgMap->end()) {
                auto ov = it->second.glassSbsOverlay.get();
                if (ov && winrt::get_abi(ov) == winrt::get_abi(src)) {
                    if (cfg.enableStartMenu && it->second.appliedGeneration == cfg.generation) return;
                } else {
                    it->second.origNonSbsSource = src;
                }
            }
        }
    }

    if (!cfg.enableStartMenu) {
        ApplyToImgNonSbs(img, imgKey, cfg);
        return;
    }

    std::wstring uriKey;
    if (auto bi = src.try_as<wuxmi::BitmapImage>()) {
        if (auto u = bi.UriSource()) uriKey = std::wstring(u.RawUri());
    }

    bool ready = false;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_imgMap.has_value()) {
            auto it = g_imgMap->find(imgKey);
            if (it != g_imgMap->end()) {
                if (it->second.origBgra.bgra.empty() && !uriKey.empty()) {
                    auto uit = g_uriOrigCache.find(uriKey);
                    if (uit != g_uriOrigCache.end()) {
                        it->second.origBgra = uit->second;
                        it->second.origHash = lg::Fnv1a64(uit->second.bgra.data(), uit->second.bgra.size());
                    }
                }
                ready = !it->second.origBgra.bgra.empty();
            }
        }
    }

    if (ready) {
        ApplyToImgNonSbs(img, imgKey, cfg);
    } else if (allowCapture) {
        QueueColdCapture(img, imgKey, nullptr, false, uriKey, cfg.generation);
    }
}

void WalkSubtree(const wux::DependencyObject& node, const lg::OpticalSettings& cfg,
                 bool allowCapture, int depth, int& count) {
    if (!node || depth > 64 || count >= 20000 || lg::g_unloading.load(std::memory_order_acquire)) return;
    ++count;
    try {
        if (auto img = node.try_as<wuxc::Image>()) {
            if (IsDisallowedStartMenuUiImage(img)) {
                if (auto src = img.Source()) {
                    if (auto sbs = src.try_as<wuxmi::SoftwareBitmapSource>()) {
                        if (void* sbsKey = lg::GetCanonicalInspectable(sbs)) {
                            lg::RawImage restoreOrig;
                            {
                                std::lock_guard<std::mutex> lock(g_stateMutex);
                                auto& srec = g_sbsMap[sbsKey];
                                srec.disallowedUiIcon = true;
                                srec.approvedAppIcon = false;
                                if (srec.appliedGeneration != 0 && !srec.origBgra.bgra.empty()) {
                                    restoreOrig = srec.origBgra;
                                    srec.appliedGeneration = 0;
                                    srec.lastGlassPremulHash = 0;
                                }
                            }
                            if (!restoreOrig.bgra.empty()) {
                                lg::RawImage origPremul;
                                lg::StraightToPremul(restoreOrig, origPremul);
                                ApplyPixelsToSbs(sbs, origPremul);
                            }
                        }
                    }
                }
            } else if (IsApprovedStartMenuIconImage(img)) {
                ProcessImageElement(img, cfg, allowCapture);
            }
        }
        if (auto pu = node.try_as<wuxcp::Popup>()) {
            if (auto ch = pu.Child()) {
                WalkSubtree(ch, cfg, allowCapture, depth + 1, count);
            }
        }
        int c = wuxm::VisualTreeHelper::GetChildrenCount(node);
        for (int i = 0; i < c; ++i) {
            WalkSubtree(wuxm::VisualTreeHelper::GetChild(node, i), cfg, allowCapture, depth + 1, count);
        }
    } catch (...) {
    }
}

void ScanStartMenuOnUiThread(bool allowCapture) {
    if (lg::g_unloading.load(std::memory_order_acquire)) return;
    g_pendingTrailingScanTick.store(0, std::memory_order_release);
    lg::OpticalSettings cfg = lg::GetSettingsSnapshot();

    if (!cfg.enableStartMenu) {
        std::vector<void*> sbsKeys;
        std::vector<std::pair<void*, wuxc::Image>> imgs;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            for (const auto& [k, rec] : g_sbsMap) {
                if (rec.appliedGeneration != 0) sbsKeys.push_back(k);
            }
            if (g_imgMap.has_value()) {
                for (const auto& [k, rec] : *g_imgMap) {
                    if (rec.appliedGeneration != 0) {
                        if (auto im = rec.weakImg.get()) imgs.emplace_back(k, std::move(im));
                    }
                }
            }
        }
        for (void* k : sbsKeys) ApplyToSbsKey(k, cfg);
        for (const auto& [k, im] : imgs) ApplyToImgNonSbs(im, k, cfg);
        return;
    }

    try {
        auto win = wux::Window::Current();
        if (!win) return;
        int visited = 0;
        if (auto content = win.Content()) {
            wux::DependencyObject topRoot = content;
            for (int up = 0; up < 16; ++up) {
                auto parent = wuxm::VisualTreeHelper::GetParent(topRoot);
                if (!parent) break;
                topRoot = parent;
            }
            WalkSubtree(topRoot, cfg, allowCapture, 0, visited);
            try {
                if (auto xr = content.XamlRoot()) {
                    if (auto xrPopups = wuxm::VisualTreeHelper::GetOpenPopupsForXamlRoot(xr)) {
                        for (auto const& pu : xrPopups) {
                            int puVisited = 0;
                            WalkSubtree(pu, cfg, allowCapture, 0, puVisited);
                        }
                    }
                }
            } catch (...) {
            }
        }
        if (auto popups = wuxm::VisualTreeHelper::GetOpenPopups(win)) {
            for (auto const& pu : popups) {
                int puVisited = 0;
                WalkSubtree(pu, cfg, allowCapture, 0, puVisited);
            }
        }

        std::vector<void*> pendingSbsKeys;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            for (const auto& [k, rec] : g_sbsMap) {
                if (!rec.disallowedUiIcon && !rec.origBgra.bgra.empty() &&
                    rec.appliedGeneration != cfg.generation &&
                    rec.origBgra.width >= 16 && rec.origBgra.height >= 16 &&
                    rec.origBgra.width <= 256 && rec.origBgra.height <= 256) {
                    pendingSbsKeys.push_back(k);
                }
            }
        }
        for (void* k : pendingSbsKeys) ApplyToSbsKey(k, cfg);
        if (allowCapture) PumpColdCaptureQueue();
    } catch (...) {
    }
}

void AttachCoreUiEventsOnUiThread() {
    EnsureSetBitmapHookInstalledOnUiThread();
    if (g_uiEventsHooked) return;
    try {
        auto win = wux::Window::Current();
        if (!win) return;
        g_xamlWinObj = win;
        if (auto fe = win.Content().try_as<wux::FrameworkElement>()) {
            g_rootFe = fe;
            g_layoutUpdatedToken = fe.LayoutUpdated([](wf::IInspectable const&, wf::IInspectable const&) {
                if (lg::g_unloading.load(std::memory_order_acquire)) return;
                if (!IsStartMenuVisibleOnScreen(g_coreWnd.load(std::memory_order_acquire))) return;
                if (!lg::GetSettingsSnapshot().enableStartMenu) return;
                g_pendingTrailingScanTick.store(GetTickCount64(), std::memory_order_release);
                g_cv.notify_all();
            });
        }
        if (auto cw = wuc::CoreWindow::GetForCurrentThread()) {
            g_coreWinObj = cw;
            g_winActToken = cw.Activated([](wuc::CoreWindow const&, wuc::WindowActivatedEventArgs const&) {
                if (lg::g_unloading.load(std::memory_order_acquire)) return;
                if (IsStartMenuVisibleOnScreen(g_coreWnd.load(std::memory_order_acquire)) && lg::GetSettingsSnapshot().enableStartMenu) {
                    ScanStartMenuOnUiThread(true);
                }
            });
            g_coreVisToken = cw.VisibilityChanged([](wuc::CoreWindow const&, wuc::VisibilityChangedEventArgs const& args) {
                if (lg::g_unloading.load(std::memory_order_acquire)) return;
                if (args.Visible() && IsStartMenuVisibleOnScreen(g_coreWnd.load(std::memory_order_acquire)) && lg::GetSettingsSnapshot().enableStartMenu) {
                    ScanStartMenuOnUiThread(true);
                }
            });
        }
        g_uiEventsHooked = true;
    } catch (...) {
    }
}

void DetachAndRestoreAllOnUiThread() {
    if (g_uiEventsHooked) {
        try {
            if (g_coreWinObj && g_winActToken.value) g_coreWinObj.Activated(g_winActToken);
        } catch (...) {
        }
        try {
            if (g_rootFe && g_layoutUpdatedToken.value) g_rootFe.LayoutUpdated(g_layoutUpdatedToken);
        } catch (...) {
        }
        try {
            if (g_coreWinObj && g_coreVisToken.value) g_coreWinObj.VisibilityChanged(g_coreVisToken);
        } catch (...) {
        }
        g_winActToken = {};
        g_layoutUpdatedToken = {};
        g_coreVisToken = {};
        g_xamlWinObj = nullptr;
        g_rootFe = nullptr;
        g_coreWinObj = nullptr;
        g_uiEventsHooked = false;
    }

    lg::OpticalSettings restoreCfg = lg::GetSettingsSnapshot();
    restoreCfg.enableStartMenu = false;

    std::vector<void*> sbsKeys;
    std::vector<std::pair<void*, wuxc::Image>> imgs;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        for (const auto& [k, rec] : g_sbsMap) {
            if (rec.appliedGeneration != 0) sbsKeys.push_back(k);
        }
        if (g_imgMap.has_value()) {
            for (const auto& [k, rec] : *g_imgMap) {
                if (rec.appliedGeneration != 0) {
                    if (auto im = rec.weakImg.get()) imgs.emplace_back(k, std::move(im));
                }
            }
        }
    }
    for (void* k : sbsKeys) ApplyToSbsKey(k, restoreCfg);
    for (const auto& [k, im] : imgs) ApplyToImgNonSbs(im, k, restoreCfg);

    std::vector<ImgRecord> imgCleanup;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        if (g_imgMap.has_value()) {
            for (auto& [k, rec] : *g_imgMap) imgCleanup.push_back(std::move(rec));
            g_imgMap.reset();
        }
        g_sbsMap.clear();
        g_uriOrigCache.clear();
        g_rtbQueue.clear();
        g_lru.Clear();
    }

    for (auto& rec : imgCleanup) {
        if (auto im = rec.weakImg.get()) {
            try {
                if (rec.propToken) im.UnregisterPropertyChangedCallback(wuxc::Image::SourceProperty(), rec.propToken);
                if (rec.openedToken.value) im.ImageOpened(rec.openedToken);
            } catch (...) {
            }
        }
    }
}

HWND FindCoreWnd() {
    HWND found = nullptr;
    EnumWindows(
        [](HWND hwnd, LPARAM lp) -> BOOL {
            DWORD wp = 0;
            GetWindowThreadProcessId(hwnd, &wp);
            if (wp != GetCurrentProcessId()) return TRUE;
            wchar_t cls[64]{};
            if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) &&
                _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
                *reinterpret_cast<HWND*>(lp) = hwnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&found));
    return found;
}

void ApplyOrRestoreOnCoreThread(bool allowCapture) {
    HWND cur = g_coreWnd.load(std::memory_order_acquire);
    HWND core = (cur && IsWindow(cur)) ? cur : FindCoreWnd();
    if (!core) return;
    g_coreWnd.store(core, std::memory_order_release);
    lg::RunFromWindowThread(
        core,
        [](void* p) {
            bool cap = (p != nullptr);
            AttachCoreUiEventsOnUiThread();
            ScanStartMenuOnUiThread(cap);
        },
        reinterpret_cast<void*>(static_cast<uintptr_t>(allowCapture ? 1 : 0)));
}

void WorkerLoop() {
    bool wasVisible = false;
    while (!lg::g_unloading.load(std::memory_order_acquire)) {
        HWND core = g_coreWnd.load(std::memory_order_acquire);
        if (!core || !IsWindow(core)) {
            if (HWND found = FindCoreWnd()) {
                g_coreWnd.store(found, std::memory_order_release);
                core = found;
                lg::RunFromWindowThread(
                    core,
                    [](void*) {
                        AttachCoreUiEventsOnUiThread();
                        if (lg::GetSettingsSnapshot().enableStartMenu) {
                            ScanStartMenuOnUiThread(IsStartMenuVisibleOnScreen(g_coreWnd.load(std::memory_order_acquire)));
                        }
                    },
                    nullptr);
            } else {
                g_pendingTrailingScanTick.store(0, std::memory_order_release);
            }
        } else {
            bool nowVisible = IsStartMenuVisibleOnScreen(core);
            if (!nowVisible) {
                g_pendingTrailingScanTick.store(0, std::memory_order_release);
            }
            uint64_t nowTick = GetTickCount64();
            uint64_t pendingTick = g_pendingTrailingScanTick.load(std::memory_order_acquire);
            bool needTrailing = nowVisible && pendingTick != 0 &&
                                nowTick >= pendingTick && (nowTick - pendingTick >= 150);
            if ((nowVisible && !wasVisible) || needTrailing) {
                g_pendingTrailingScanTick.store(0, std::memory_order_release);
                if (lg::GetSettingsSnapshot().enableStartMenu) {
                    g_lastWalkTick.store(nowTick, std::memory_order_relaxed);
                    lg::RunFromWindowThread(
                        core,
                        [](void*) {
                            AttachCoreUiEventsOnUiThread();
                            ScanStartMenuOnUiThread(true);
                        },
                        nullptr);
                }
            }
            wasVisible = nowVisible;
        }

        auto timeout = std::chrono::milliseconds(150);
        if (uint64_t pending = g_pendingTrailingScanTick.load(std::memory_order_acquire)) {
            uint64_t nowTick = GetTickCount64();
            uint64_t elapsed = (nowTick >= pending) ? (nowTick - pending) : 0;
            timeout = std::chrono::milliseconds(elapsed >= 150 ? 1 : (150 - elapsed));
        }
        std::unique_lock<std::mutex> lk(g_cvMutex);
        g_cv.wait_for(lk, timeout, []() {
            return lg::g_unloading.load(std::memory_order_acquire);
        });
    }
}

void AfterInit() {
    if (HWND core = FindCoreWnd()) {
        g_coreWnd.store(core, std::memory_order_release);
        lg::RunFromWindowThread(
            core,
            [](void*) {
                AttachCoreUiEventsOnUiThread();
                if (lg::GetSettingsSnapshot().enableStartMenu) {
                    ScanStartMenuOnUiThread(IsStartMenuVisibleOnScreen(g_coreWnd.load(std::memory_order_acquire)));
                }
            },
            nullptr);
    }
    g_worker.emplace(WorkerLoop);
}

void OnSettingsChanged() {
    lg::OpticalSettings cfg = lg::GetSettingsSnapshot();
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_lru.PurgeStale(cfg.opticalGeneration);
    }
    ApplyOrRestoreOnCoreThread(cfg.enableStartMenu && IsStartMenuVisibleOnScreen(g_coreWnd.load(std::memory_order_acquire)));
}

void BeforeUninit() {
    g_cv.notify_all();
    if (g_worker.has_value()) {
        if (g_worker->joinable()) {
            g_worker->join();
        }
        g_worker.reset();
    }
    {
        std::vector<std::shared_ptr<PendingRtbOp>> rtbCancel;
        std::vector<wf::IAsyncAction> sbsCancel;
        {
            std::lock_guard<std::mutex> lk(g_keepMutex);
            rtbCancel = g_keepRtbOps;
            sbsCancel = g_keepSbsOps;
        }
        for (auto& op : rtbCancel) {
            if (!op) continue;
            try { if (op->renderOp) op->renderOp.Cancel(); } catch (...) {}
            try { if (op->pixOp) op->pixOp.Cancel(); } catch (...) {}
        }
        for (auto& act : sbsCancel) {
            try { if (act) act.Cancel(); } catch (...) {}
        }
    }
    HWND cur = g_coreWnd.load(std::memory_order_acquire);
    HWND core = (cur && IsWindow(cur)) ? cur : FindCoreWnd();
    if (core && IsWindow(core)) {
        lg::RunFromWindowThread(core, [](void*) { DetachAndRestoreAllOnUiThread(); }, nullptr);
    }
    while (lg::g_pendingAsyncOps.load(std::memory_order_acquire) > 0) {
        Sleep(10);
    }
    if (core && IsWindow(core)) {
        lg::RunFromWindowThread(
            core,
            [](void*) {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                g_imgMap.reset();
                g_rootFe = nullptr;
                g_coreWinObj = nullptr;
                g_xamlWinObj = nullptr;
            },
            nullptr);
    }
    {
        std::lock_guard<std::mutex> lk(g_keepMutex);
        g_keepRtbOps.clear();
        g_keepSbsOps.clear();
    }
}

}  // namespace startmenu

// ===========================================================================
// Shared Explorer Hook & Windhawk Entry Points
// ===========================================================================

namespace {

std::atomic<bool> g_taskbarViewHooked{false};
std::atomic<bool> g_systemTrayHooked{false};
std::atomic<bool> g_taskbarDllHooked{false};

HMODULE GetTaskbarViewModule() {
    if (HMODULE m = GetModuleHandleW(L"Taskbar.View.dll")) return m;
    return GetModuleHandleW(L"ExplorerExtensions.dll");
}

bool TryHookTaskbarView(HMODULE tbView) {
    if (!tbView || g_taskbarViewHooked.exchange(true, std::memory_order_acq_rel)) return false;
    bool hasSharedMeasure = false;
    bool ok = taskbar::InitHooks(tbView, &tray::OnTaskbarFrameMeasure, hasSharedMeasure);
    if (hasSharedMeasure) {
        tray::MarkSharedMeasureReady();
    }
    return ok;
}

bool TryHookSystemTray(HMODULE sysTray) {
    if (!sysTray || g_systemTrayHooked.exchange(true, std::memory_order_acq_rel)) return false;
    return tray::InitSystemTrayHooks(sysTray);
}

bool TryHookTaskbarDll(HMODULE taskbarDll) {
    if (!taskbarDll || g_taskbarDllHooked.exchange(true, std::memory_order_acq_rel)) return false;
    return tray::InitTaskbarDllHooks(taskbarDll);
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE mod = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (!mod || lg::g_unloading.load(std::memory_order_acquire)) {
        return mod;
    }
    bool hooked = false;
    if (!g_systemTrayHooked.load(std::memory_order_acquire) &&
        GetModuleHandleW(L"SystemTray.dll") == mod) {
        hooked |= TryHookSystemTray(mod);
    }
    if (!g_taskbarViewHooked.load(std::memory_order_acquire) &&
        GetTaskbarViewModule() == mod) {
        hooked |= TryHookTaskbarView(mod);
    }
    if (!g_taskbarDllHooked.load(std::memory_order_acquire) &&
        GetModuleHandleW(L"taskbar.dll") == mod) {
        hooked |= TryHookTaskbarDll(mod);
    }
    if (hooked) {
        Wh_ApplyHookOperations();
    }
    return mod;
}

}  // namespace

BOOL Wh_ModInit() {
    lg::g_unloading.store(false, std::memory_order_release);
    lg::g_role = lg::DetectCurrentProcessRole();
    if (lg::g_role == lg::ProcessRole::Unknown) {
        return FALSE;
    }

    lg::LoadSettings();

    if (lg::g_role == lg::ProcessRole::StartMenu) {
        Wh_Log(L"Liquid Glass Icons initialized for StartMenuExperienceHost.exe");
        return TRUE;
    }

    // ProcessRole::Explorer -- hook loaded modules and monitor delay-loaded ones.
    tray::SyncWhitelistFromSettings(lg::GetSettingsSnapshot());

    TryHookTaskbarView(GetTaskbarViewModule());
    TryHookSystemTray(GetModuleHandleW(L"SystemTray.dll"));
    TryHookTaskbarDll(GetModuleHandleW(L"taskbar.dll"));

    if (!g_taskbarViewHooked.load(std::memory_order_acquire) ||
        !g_systemTrayHooked.load(std::memory_order_acquire) ||
        !g_taskbarDllHooked.load(std::memory_order_acquire)) {
        if (HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll")) {
            auto pLoadLibraryExW = reinterpret_cast<LoadLibraryExW_t>(
                GetProcAddress(kernelBase, "LoadLibraryExW"));
            if (pLoadLibraryExW) {
                WindhawkUtils::SetFunctionHook(
                    pLoadLibraryExW, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
            }
        }
    }

    Wh_Log(L"Liquid Glass Icons initialized for explorer.exe (tbView=%d, sysTray=%d, taskbarDll=%d)",
           g_taskbarViewHooked.load() ? 1 : 0,
           g_systemTrayHooked.load() ? 1 : 0,
           g_taskbarDllHooked.load() ? 1 : 0);
    return TRUE;
}

void Wh_ModAfterInit() {
    if (lg::g_role == lg::ProcessRole::StartMenu) {
        startmenu::AfterInit();
        return;
    }
    if (lg::g_role == lg::ProcessRole::Explorer) {
        bool newlyHooked = false;
        if (!g_taskbarViewHooked.load(std::memory_order_acquire)) {
            newlyHooked |= TryHookTaskbarView(GetTaskbarViewModule());
        }
        if (!g_systemTrayHooked.load(std::memory_order_acquire)) {
            newlyHooked |= TryHookSystemTray(GetModuleHandleW(L"SystemTray.dll"));
        }
        if (!g_taskbarDllHooked.load(std::memory_order_acquire)) {
            newlyHooked |= TryHookTaskbarDll(GetModuleHandleW(L"taskbar.dll"));
        }
        if (newlyHooked) {
            Wh_ApplyHookOperations();
        }
        lg::OpticalSettings cfg = lg::GetSettingsSnapshot();
        if (cfg.enableTaskbar) {
            taskbar::ApplyCurrentSettingsAndSweepIfCold(true);
        }
        if (cfg.enableTray) {
            tray::SweepTaskbarColdStart();
        }
    }
}

void Wh_ModSettingsChanged() {
    lg::LoadSettings();
    if (lg::g_role == lg::ProcessRole::StartMenu) {
        startmenu::OnSettingsChanged();
        return;
    }
    if (lg::g_role == lg::ProcessRole::Explorer) {
        taskbar::ApplyCurrentSettingsAndSweepIfCold(true);
        tray::OnSettingsChanged();
    }
}

void Wh_ModBeforeUninit() {
    lg::g_unloading.store(true, std::memory_order_release);
    if (lg::g_role == lg::ProcessRole::StartMenu) {
        startmenu::BeforeUninit();
        return;
    }
    if (lg::g_role == lg::ProcessRole::Explorer) {
        taskbar::BeforeUninit();
        tray::BeforeUninit();
    }
}
