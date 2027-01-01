// ==WindhawkMod==
// @id              custom-border-width
// @name            Custom Border Width
// @description     Sets the visible width of the native Windows 11 window border
// @version         0.4
// @author          meteoni
// @github          https://github.com/Meteoni
// @include         dwm.exe
// @architecture    x86-64
// @compilerOptions -ld2d1 -lwevtapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Custom Border Width

Sets the visible native border width on Windows 11 x64. The setting is
in pixels at 100% scaling. DWM uses the window's DPI to round the width
to physical pixels. For example, width 2 is 2 px at 100%, 3 px at 125%
or 150%, and 4 px at 200%. Width 1 uses the stock border.

![Screenshot](https://raw.githubusercontent.com/Meteoni/meteoni-assets/main/custom-border-width/screenshot.png)

_Before & After_

Tip: the wider border stands out most when it's colored. Turn on
Settings > Personalization > Colors > "Show accent color on title bars and
window borders", or use a mod that colors the border, such as
[Windows 11 Accent Window Border](https://windhawk.net/mods/win11-accent-border).

## ⚠ Important usage note ⚠

This mod needs to hook into `dwm.exe` to work. Please navigate to Windhawk's
Settings > Advanced settings > More advanced settings > Process inclusion list,
and make sure that `dwm.exe` is in the list.

![Advanced settings screenshot](https://raw.githubusercontent.com/Meteoni/meteoni-assets/main/custom-border-width/advanced-settings-screenshot.png)

The mod requires Microsoft symbols for the installed copy of uDWM.
It uses the original drawing behavior if the required functions or
geometry cannot be identified.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- borderWidth: 2
  $name: Border width at 100% scaling
  $description: Whole pixels from 1 to 4. The width scales with each window's DPI. Set to 1 for the stock border.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <d2d1.h>
#include <winevt.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <limits>
#include <map>
#include <mutex>
#include <tuple>
#include <unordered_map>

namespace {

using CreateBorderSurface = HRESULT(WINAPI*)(float, int, const D3DCOLORVALUE&,
                                             int, int, void**);
using CreateRoundedRectangle = HRESULT(STDMETHODCALLTYPE*)(
    ID2D1Factory*, const D2D1_ROUNDED_RECT*, ID2D1RoundedRectangleGeometry**);
using SetBorderParameters = HRESULT(WINAPI*)(void*, const RECT&, float, int,
                                              const D3DCOLORVALUE&, int, int);
using FindOrCreateBorderBrush = HRESULT(WINAPI*)(float, int, const D3DCOLORVALUE&,
                                                  int, int, void*);
using CreateAndAttachBorderBrush = HRESULT(WINAPI*)(void*, void*);
using DestroyBorder = void(WINAPI*)(void*);
using SetClipRectangle = void(WINAPI*)(void*, void*, const RECT&);
using SetRectangle = HRESULT(WINAPI*)(void*, float, float, float, float, float,
                                     float, float, float, float, float, float,
                                     float, bool);

CreateBorderSurface createBorderSurfaceOriginal;
CreateRoundedRectangle createRoundedRectangleOriginal;
SetBorderParameters setBorderParametersOriginal;
FindOrCreateBorderBrush getBorderBrushOriginal;
FindOrCreateBorderBrush createBorderBrushOriginal;
CreateAndAttachBorderBrush createAndAttachBorderBrushOriginal;
DestroyBorder destroyBorderOriginal;
SetClipRectangle setClipRectangleOriginal;
SetRectangle setRectangleOriginal;
PRUNTIME_FUNCTION borderSurfaceUnwindEntry;
PRUNTIME_FUNCTION attachBrushUnwindEntry;

struct BorderSurface {
    float extraWidth;
    float innerRadius;
    bool widened = false;
};

struct BorderInsets {
    int nativeWidth;
    int extraWidth;
};

struct BrushLookup {
    void* output;
    int width;
    bool rebuilt = false;
    BorderInsets insets{};
};

struct BrushAttachment {
    BorderInsets insets{};
    bool sawLookup = false;
};

struct ContentClip {
    void* geometry;
    const RECT& bounds;
    BorderInsets insets;
};

using BrushKey = std::tuple<int, int, int, float, float, float, float, float>;

thread_local BorderSurface* drawingBorder;
thread_local BrushLookup* lookingUpBrush;
thread_local BrushLookup* buildingBrush;
thread_local BrushAttachment* attachingBrush;
thread_local int updatingWidth;
thread_local const ContentClip* drawingClip;

constexpr int maxBorderWidth = 4;
constexpr size_t maxRememberedBrushes = 512;
std::atomic<int> borderWidth;
std::mutex borderStateMutex;
std::map<BrushKey, BorderInsets> renderedBrushes;
std::unordered_map<void*, BorderInsets> attachedInsets;

// DWM keeps its border brush cache for the life of dwm.exe, but
// renderedBrushes starts empty on each load. Give each load its own cache
// keys so it never reuses a surface an earlier load widened. The count
// survives reloads as a property on DWM's notification window.
constexpr WCHAR kLoadCountProp[] = L"Windhawk_LoadCount_" WH_MOD_ID;
std::atomic<int> loadGeneration;  // 0..255, also advanced when renderedBrushes is cleared

void LoadSettings() {
    borderWidth = std::clamp(Wh_GetIntSetting(L"borderWidth"), 1, maxBorderWidth);
}

void RequestDwmRefresh() {
    // Custom Window Corner Radius uses DWM's notification window to mark
    // existing window visuals dirty on the next compositor frame.
    if (HWND notificationWindow = FindWindowW(L"Dwm", nullptr)) {
        PostMessageW(notificationWindow, WM_SYSCOLORCHANGE, 0, 0);
    }
}

HRESULT WINAPI SetBorderParametersHook(void* border, const RECT& bounds,
                                       float radius, int dpi,
                                       const D3DCOLORVALUE& color, int style,
                                       int shadowStyle) {
    auto brushColor = color;
    const int width = borderWidth.load();
    if (width > 1 && color.a > 0 && color.b >= 0 && color.b <= 1) {
        // The brush cache compares float colors exactly. Give each load and
        // width a distinct key with a shift well below an 8-bit color step.
        const float shift = (loadGeneration.load() * maxBorderWidth + width) *
                            std::numeric_limits<float>::epsilon() * 4;
        brushColor.b += color.b <= 0.5f ? shift : -shift;
    }
    const int previous = updatingWidth;
    updatingWidth = width;
    const HRESULT result = setBorderParametersOriginal(
        border, bounds, radius, dpi, brushColor, style, shadowStyle);
    updatingWidth = previous;
    return result;
}

HRESULT WINAPI CreateAndAttachBorderBrushHook(void* border, void* visual) {
    {
        std::lock_guard lock(borderStateMutex);
        attachedInsets.erase(border);
    }

    BrushAttachment attachment;
    auto* previous = attachingBrush;
    attachingBrush = &attachment;
    const HRESULT result = createAndAttachBorderBrushOriginal(border, visual);
    attachingBrush = previous;

    if (SUCCEEDED(result) && attachment.insets.extraWidth > 0) {
        std::lock_guard lock(borderStateMutex);
        attachedInsets.insert_or_assign(border, attachment.insets);
    }
    return result;
}

HRESULT WINAPI GetBorderBrushHook(float radius, int dpi, const D3DCOLORVALUE& color,
                                  int style, int shadowStyle, void* output) {
    BrushAttachment* attachment = nullptr;
    if (attachingBrush) {
        DWORD64 imageBase;
        const auto caller = reinterpret_cast<DWORD64>(__builtin_return_address(0));
        if (RtlLookupFunctionEntry(caller, &imageBase, nullptr) == attachBrushUnwindEntry) {
            attachingBrush->insets = {};
            if (!attachingBrush->sawLookup) {
                attachment = attachingBrush;
                attachingBrush->sawLookup = true;
            }
        }
    }

    BrushLookup lookup{output, updatingWidth ? updatingWidth : borderWidth.load()};
    auto* previous = lookingUpBrush;
    lookingUpBrush = &lookup;
    const HRESULT result = getBorderBrushOriginal(radius, dpi, color, style,
                                                  shadowStyle, output);
    lookingUpBrush = previous;

    // Match DWM's full cache key. Keep NaN and infinity out of the ordered map.
    if (!std::isfinite(radius) || !std::isfinite(color.r) || !std::isfinite(color.g) ||
        !std::isfinite(color.b) || !std::isfinite(color.a)) {
        return result;
    }

    const BrushKey key{dpi, style, shadowStyle, radius, color.r, color.g, color.b, color.a};
    std::lock_guard lock(borderStateMutex);
    if (lookup.rebuilt) {
        if (SUCCEEDED(result) && lookup.insets.extraWidth > 0) {
            // Forget old evidence conservatively if the cache history grows.
            // DWM still caches the forgotten keys, so move to new ones.
            if (renderedBrushes.size() >= maxRememberedBrushes) {
                renderedBrushes.clear();
                loadGeneration = (loadGeneration + 1) % 256;
            }
            renderedBrushes.insert_or_assign(key, lookup.insets);
        } else {
            renderedBrushes.erase(key);
        }
    }
    if (SUCCEEDED(result) && attachment) {
        if (const auto entry = renderedBrushes.find(key); entry != renderedBrushes.end()) {
            attachment->insets = entry->second;
        }
    }
    return result;
}

HRESULT WINAPI CreateBorderBrushHook(float radius, int dpi, const D3DCOLORVALUE& color,
                                     int style, int shadowStyle, void* output) {
    auto* previous = buildingBrush;
    buildingBrush = lookingUpBrush && lookingUpBrush->output == output ? lookingUpBrush : nullptr;
    if (buildingBrush) {
        buildingBrush->rebuilt = true;
        buildingBrush->insets = {};
    }
    const HRESULT result = createBorderBrushOriginal(radius, dpi, color, style,
                                                     shadowStyle, output);
    buildingBrush = previous;
    return result;
}

void WINAPI DestroyBorderHook(void* border) {
    {
        std::lock_guard lock(borderStateMutex);
        attachedInsets.erase(border);
    }
    destroyBorderOriginal(border);
}

HRESULT WINAPI CreateBorderSurfaceHook(float radius, int dpi,
                                       const D3DCOLORVALUE& color, int style,
                                       int shadowStyle, void** surface) {
    const int width = buildingBrush ? buildingBrush->width : 1;
    const int nativeWidth = MulDiv(dpi, 1, USER_DEFAULT_SCREEN_DPI);
    const int extraWidth = MulDiv(dpi, width, USER_DEFAULT_SCREEN_DPI) - nativeWidth;
    const float outerRadius = radius * dpi / USER_DEFAULT_SCREEN_DPI;
    // The style-zero surface places the hole an extra pixel inside its mask.
    BorderSurface drawing{static_cast<float>(extraWidth),
                          outerRadius - nativeWidth - (style == 0)};
    auto* previous = drawingBorder;
    const bool canWiden = buildingBrush && nativeWidth > 0 && extraWidth > 0 &&
                          extraWidth < 32 && color.a > 0;
    drawingBorder = canWiden ? &drawing : nullptr;
    const HRESULT result = createBorderSurfaceOriginal(radius, dpi, color, style,
                                                       shadowStyle, surface);
    drawingBorder = previous;
    if (SUCCEEDED(result) && drawing.widened) {
        buildingBrush->insets = {nativeWidth, extraWidth};
    }
    return result;
}

HRESULT WINAPI CreateRoundedRectangleHook(
    ID2D1Factory* factory, const D2D1_ROUNDED_RECT* bounds,
    ID2D1RoundedRectangleGeometry** geometry) {
    if (!drawingBorder || drawingBorder->widened ||
        std::abs(bounds->radiusX - drawingBorder->innerRadius) > 0.05f ||
        bounds->radiusX != bounds->radiusY) {
        return createRoundedRectangleOriginal(factory, bounds, geometry);
    }

    // Look up the caller using Windows' unwind metadata so code can move
    // between builds without making unrelated Direct2D calls eligible.
    DWORD64 imageBase;
    const auto caller = reinterpret_cast<DWORD64>(__builtin_return_address(0));
    const float inset = drawingBorder->extraWidth;
    if (RtlLookupFunctionEntry(caller, &imageBase, nullptr) != borderSurfaceUnwindEntry ||
        bounds->rect.right - bounds->rect.left <= 2 * inset ||
        bounds->rect.bottom - bounds->rect.top <= 2 * inset) {
        return createRoundedRectangleOriginal(factory, bounds, geometry);
    }

    auto inner = *bounds;
    inner.rect.left += inset;
    inner.rect.top += inset;
    inner.rect.right -= inset;
    inner.rect.bottom -= inset;
    inner.radiusX = inner.radiusY = std::max(0.0f, inner.radiusX - inset);
    const HRESULT result = createRoundedRectangleOriginal(factory, &inner, geometry);
    drawingBorder->widened = SUCCEEDED(result);
    return drawingBorder->widened ? result
                                  : createRoundedRectangleOriginal(factory, bounds, geometry);
}

void WINAPI SetClipRectangleHook(void* border, void* geometry, const RECT& bounds) {
    BorderInsets insets{};
    {
        std::lock_guard lock(borderStateMutex);
        if (const auto entry = attachedInsets.find(border); entry != attachedInsets.end()) {
            insets = entry->second;
        }
    }
    const ContentClip clip{geometry, bounds, insets};
    const auto* previous = drawingClip;
    drawingClip = insets.extraWidth > 0 ? &clip : nullptr;
    setClipRectangleOriginal(border, geometry, bounds);
    drawingClip = previous;
}

HRESULT WINAPI SetRectangleHook(void* geometry, float left, float top,
                                float right, float bottom, float topLeftX,
                                float topLeftY, float topRightX, float topRightY,
                                float bottomLeftX, float bottomLeftY,
                                float bottomRightX, float bottomRightY, bool flag) {
    if (drawingClip && drawingClip->geometry == geometry) {
        const RECT& bounds = drawingClip->bounds;
        const float stockInset = static_cast<float>(drawingClip->insets.nativeWidth);
        const float inset = static_cast<float>(drawingClip->insets.extraWidth);
        // A matching positive inset on all four sides is the stock border width.
        // A zero inset means the clip should keep the full window bounds.
        if (left - bounds.left == stockInset && top - bounds.top == stockInset &&
            bounds.right - right == stockInset && bounds.bottom - bottom == stockInset &&
            right - left > 2 * inset && bottom - top > 2 * inset) {
            left += inset;
            top += inset;
            right -= inset;
            bottom -= inset;
            topLeftX = std::max(0.0f, topLeftX - inset);
            topLeftY = std::max(0.0f, topLeftY - inset);
            topRightX = std::max(0.0f, topRightX - inset);
            topRightY = std::max(0.0f, topRightY - inset);
            bottomLeftX = std::max(0.0f, bottomLeftX - inset);
            bottomLeftY = std::max(0.0f, bottomLeftY - inset);
            bottomRightX = std::max(0.0f, bottomRightX - inset);
            bottomRightY = std::max(0.0f, bottomRightY - inset);
        }
    }

    return setRectangleOriginal(geometry, left, top, right, bottom, topLeftX,
                                topLeftY, topRightX, topRightY, bottomLeftX,
                                bottomLeftY, bottomRightX, bottomRightY, flag);
}

// Returns true if at least two Dwminit warnings (Level=3) were logged in the
// Application event log within the last 60 seconds. DWM logs warnings here when
// it crashes and is restarted by the session manager, so repeated warnings are
// a strong signal that something in the desktop pipeline is unstable.
bool HasMultipleDwminitWarningsInLastMinute() {
    const WCHAR* queryPath = L"Application";
    const WCHAR* query =
        L"*[System[Provider[@Name='Dwminit'] and (Level=3) and "
        L"TimeCreated[timediff(@SystemTime) <= 60000]]]";

    EVT_HANDLE queryHandle = EvtQuery(nullptr,    // Local machine
                                      queryPath,  // Application log
                                      query, EvtQueryChannelPath);
    if (!queryHandle) {
        Wh_Log(L"EvtQuery failed with error: %u", GetLastError());
        return false;
    }

    EVT_HANDLE events[2] = {};
    DWORD returned = 0;
    constexpr DWORD kTimeout = 1000;
    BOOL ok =
        EvtNext(queryHandle, ARRAYSIZE(events), events, kTimeout, 0, &returned);
    if (!ok && GetLastError() != ERROR_NO_MORE_ITEMS) {
        Wh_Log(L"EvtNext failed with error: %u", GetLastError());
    }
    for (DWORD i = 0; i < returned; i++) {
        EvtClose(events[i]);
    }

    EvtClose(queryHandle);
    return ok && returned >= ARRAYSIZE(events);
}

}  // namespace

BOOL Wh_ModInit() {
    // Skip the event log query unless the previous init is recent.
    FILETIME nowFt;
    GetSystemTimeAsFileTime(&nowFt);
    ULONGLONG now =
        ((ULONGLONG)nowFt.dwHighDateTime << 32) | nowFt.dwLowDateTime;
    ULONGLONG lastInitTime = 0;
    Wh_GetBinaryValue(L"lastInitTime", &lastInitTime, sizeof(lastInitTime));
    Wh_SetBinaryValue(L"lastInitTime", &now, sizeof(now));

    constexpr ULONGLONG kOneMinute = 60 * 10000000ULL;
    if (now - lastInitTime <= kOneMinute &&
        HasMultipleDwminitWarningsInLastMinute()) {
        Wh_Log(L"Refusing to load: multiple recent Dwminit warnings");
        return FALSE;
    }

    if (HWND dwm = FindWindowW(L"Dwm", nullptr)) {
        loadGeneration = (PtrToInt(GetPropW(dwm, kLoadCountProp)) + 1) % 256;
    }

    LoadSettings();
    HMODULE udwm = GetModuleHandleW(L"udwm.dll");
    if (!udwm) {
        return FALSE;
    }

    CreateBorderSurface createBorderSurface;
    CreateAndAttachBorderBrush createAndAttachBorderBrush;
    SetClipRectangle setClipRectangle;
    SetRectangle setRectangle;
    const WindhawkUtils::SYMBOL_HOOK udwmDllHooks[] = {
        {{LR"(public: long __cdecl CWindowBorder::SetBorderParameters(struct tagRECT const &,float,int,struct _D3DCOLORVALUE const &,enum CWindowBorder::BorderStyle,enum CWindowBorder::ShadowStyle))"},
         &setBorderParametersOriginal, SetBorderParametersHook},
        {{LR"(private: long __cdecl CWindowBorder::CreateAndAttachBorderBrush(struct Windows::UI::Composition::ISpriteVisual *))"},
         &createAndAttachBorderBrush},
        {{LR"(public: static long __cdecl CWindowBorder::CCachedBorderBrush::GetBorderBrush(float,int,struct _D3DCOLORVALUE const &,enum CWindowBorder::BorderStyle,enum CWindowBorder::ShadowStyle,class std::shared_ptr<class CWindowBorder::CCachedBorderBrush> *))"},
         &getBorderBrushOriginal, GetBorderBrushHook},
        {{LR"(private: static long __cdecl CWindowBorder::CCachedBorderBrush::CreateBorderBrush(float,int,struct _D3DCOLORVALUE const &,enum CWindowBorder::BorderStyle,enum CWindowBorder::ShadowStyle,class std::shared_ptr<class CWindowBorder::CCachedBorderBrush> *))"},
         &createBorderBrushOriginal, CreateBorderBrushHook},
        {{LR"(public: virtual __cdecl CWindowBorder::~CWindowBorder(void))"},
         &destroyBorderOriginal, DestroyBorderHook},
        {{LR"(public: static long __cdecl CWindowBorder::CCachedBorderBrush::CreateBorderSurface(float,int,struct _D3DCOLORVALUE const &,enum CWindowBorder::BorderStyle,enum CWindowBorder::ShadowStyle,struct Windows::UI::Composition::ICompositionSurface * *))"},
         &createBorderSurface},
        {{LR"(private: void __cdecl CWindowBorder::SetClipRectangle(class CRectangleGeometryProxy *,struct tagRECT const &))"},
         &setClipRectangle},
        {{LR"(public: long __cdecl CRectangleGeometryProxy::SetRectangle(float,float,float,float,float,float,float,float,float,float,float,float,bool))"},
         &setRectangle},
    };
    if (!WindhawkUtils::HookSymbols(udwm, udwmDllHooks, ARRAYSIZE(udwmDllHooks))) {
        Wh_Log(L"Required uDWM border symbols are unavailable");
        return FALSE;
    }

    DWORD64 imageBase;
    borderSurfaceUnwindEntry = RtlLookupFunctionEntry(
        reinterpret_cast<DWORD64>(createBorderSurface), &imageBase, nullptr);
    attachBrushUnwindEntry = RtlLookupFunctionEntry(
        reinterpret_cast<DWORD64>(createAndAttachBorderBrush), &imageBase, nullptr);
    if (!borderSurfaceUnwindEntry || !attachBrushUnwindEntry) {
        return FALSE;
    }

    ID2D1Factory* factory = nullptr;
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory),
                                 nullptr, reinterpret_cast<void**>(&factory)))) {
        Wh_Log(L"Could not create a Direct2D factory");
        return FALSE;
    }
    // ID2D1Factory vtable: IUnknown (0-2), ReloadSystemMetrics, GetDesktopDpi,
    // CreateRectangleGeometry, then CreateRoundedRectangleGeometry.
    const auto createRoundedRectangle = reinterpret_cast<CreateRoundedRectangle>(
        (*reinterpret_cast<void***>(factory))[6]);
    factory->Release();

    return WindhawkUtils::SetFunctionHook(createBorderSurface, CreateBorderSurfaceHook,
                                         &createBorderSurfaceOriginal) &&
           WindhawkUtils::SetFunctionHook(createAndAttachBorderBrush,
                                         CreateAndAttachBorderBrushHook,
                                         &createAndAttachBorderBrushOriginal) &&
           WindhawkUtils::SetFunctionHook(createRoundedRectangle, CreateRoundedRectangleHook,
                                         &createRoundedRectangleOriginal) &&
           WindhawkUtils::SetFunctionHook(setClipRectangle, SetClipRectangleHook,
                                         &setClipRectangleOriginal) &&
           WindhawkUtils::SetFunctionHook(setRectangle, SetRectangleHook, &setRectangleOriginal);
}

void Wh_ModAfterInit() {
    RequestDwmRefresh();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    RequestDwmRefresh();
}

void Wh_ModUninit() {
    if (HWND dwm = FindWindowW(L"Dwm", nullptr)) {
        SetPropW(dwm, kLoadCountProp, IntToPtr(loadGeneration.load()));
    }
    RequestDwmRefresh();
}
