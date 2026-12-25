// ==WindhawkMod==
// @id              center-titlebar
// @name            Center Titlebar
// @description     Center align the text in titlebar
// @version         1.1
// @author          rounk-ctrl
// @github          https://github.com/rounk-ctrl
// @include         dwm.exe
// @compilerOptions -ldwrite -lWevtapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Center Titlebar
A port of valinet's [WinCenterTitle](https://github.com/valinet/WinCenterTitle).

![Screenshot](https://i.imgur.com/ULXuIQn.png)

![Control Panel with a centered title on build 28000](https://raw.githubusercontent.com/SamZong233/windhawk-dwm-center-titlebar-text/main/screenshots/control-panel.png)

Only has the non-aero path for now.

## Supported builds

* Older builds, where uDWM draws the title with GDI: the text is centered
  through a `DrawTextW` hook.
* Newer builds (e.g. Windows 11 26H1, build 28000), where uDWM draws the title
  with DirectWrite (`CDWriteText`): the text is centered through a symbol hook
  on `CDWriteText::CreateTextLayout` plus two DirectWrite hooks. On these
  builds the *Centering mode* setting chooses between centering relative to the
  whole window (falling back to the space between icon and caption buttons
  when the text would overlap them) and centering between icon and caption
  buttons. Titles that don't fit stay left aligned with the usual ellipsis.
  Tested on build 28000.3620 (`uDWM.dll` 10.0.28000.3614).

The mod downloads the symbols of `uDWM.dll` once to find out which path the
current build uses. When the mod is enabled, disabled or its settings change,
it asks DWM to lay out all windows again, so open windows update right away.

  ## ⚠ Important usage note ⚠ 
  
 This mod needs to hook into `dwm.exe` to work. Please navigate to Windhawk's 
 Settings > Advanced settings > More advanced settings > Process inclusion list, 
 and make sure that `dwm.exe` is in the list. 
  
 ![Advanced settings screenshot](https://i.imgur.com/LRhREtJ.png) 
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- mode: window
  $name: Centering mode
  $description: Used on builds where the title is drawn with DirectWrite
  $options:
  - window: Center relative to the whole window
  - titlebar: Center between the icon and the caption buttons
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <dwrite.h>
#include <winevt.h>
#include <atomic>
#include <cmath>

namespace {

// GDI path (older builds).

#define ENTIRE_TITLEBAR 10000

// DrawTextW
using DrawTextW_t = decltype(&DrawTextW);
DrawTextW_t DrawTextW_Orig;
int WINAPI DrawTextW_Hook(HDC hdc, LPCWSTR lpchText, int cchText, LPRECT lprc, UINT format)
{
    int ret;

    if (!(format & DT_CALCRECT))
    {
        // fixes title label sometimes overlapping right margin of window
        lprc->right -= 2;
    }
    ret = DrawTextW_Orig(
        hdc,
        lpchText,
        cchText,
        lprc,
        (format & (~DT_LEFT)) | DT_CENTER
    );
    if (format & DT_CALCRECT) lprc->right = ENTIRE_TITLEBAR;
    return ret;
}

// DirectWrite path (newer builds, uDWM's CDWriteText).


enum class CenterMode { Window, Titlebar };

std::atomic<CenterMode> g_mode{CenterMode::Window};

// CVisual layout fields (CDWriteText derives from CSpriteVisual -> CVisual).
// Verified in uDWM.dll 10.0.28000.3614:
//   CVisual::SetSize                  writes +0x40 (cx), +0x44 (cy)
//   CVisual::SetInsetFromParentLeft   writes +0x48
//   CVisual::SetInsetFromParentRight  writes +0x4C
//   CDWriteText::CreateTextLayout     uses (float)+0x40 as maxWidth
// The values are cross-checked against the maxWidth DWM passes to DirectWrite
// before being used, so a layout change in a future build just degrades to
// "title area" centering instead of misbehaving.
constexpr size_t kVisualWidth = 0x40;
constexpr size_t kVisualInsetLeft = 0x48;
constexpr size_t kVisualInsetRight = 0x4C;

// IDWriteFactory::CreateTextLayout vtable slot (0x90 / 8).
constexpr size_t kFactoryCreateTextLayoutIndex = 18;

// Layout width used to measure a title without trimming.
constexpr float kUnboundedWidth = 1000000.0f;

// Per-thread capture of the layout created by CDWriteText::CreateTextLayout.
thread_local bool t_inTitleLayout = false;
thread_local IDWriteTextLayout* t_titleLayout = nullptr;
thread_local float t_titleMaxWidth = 0.0f;

// The layout we just shifted, and by how much. CDWriteText::UpdateText calls
// GetOverhangMetrics on it right after CreateTextLayout (same thread) to crop
// the rendered surface to the ink bounds; we compensate there once.
thread_local IDWriteTextLayout* t_shiftedLayout = nullptr;
thread_local float t_shiftX = 0.0f;

// IDWriteTextLayout::GetOverhangMetrics vtable slot (0x1E8 / 8).
constexpr size_t kLayoutGetOverhangMetricsIndex = 61;

void LoadSettings() {
    auto mode = WindhawkUtils::StringSetting::make(L"mode");
    g_mode = wcscmp(mode, L"titlebar") == 0 ? CenterMode::Titlebar
                                            : CenterMode::Window;
}

// Asks DWM to lay out every window again (as if the system colors changed),
// so already-open title bars pick up the current centering right away. The
// message is posted, so on unload it's handled after the hooks are removed.
void RequestDwmRefresh() {
    HWND dwmWindow = FindWindowW(L"Dwm", nullptr);
    if (!dwmWindow) {
        Wh_Log(L"DWM notification window wasn't found");
        return;
    }
    PostMessageW(dwmWindow, WM_SYSCOLORCHANGE, 0, 0);
}

bool ReadVisualInsets(void* visual, float maxWidth, int* left, int* right) {
    // `visual` is a live CDWriteText (several hundred bytes), so these reads
    // are always in bounds; only their meaning needs validating.
    auto* p = static_cast<BYTE*>(visual);
    int width = *reinterpret_cast<int*>(p + kVisualWidth);
    int l = *reinterpret_cast<int*>(p + kVisualInsetLeft);
    int r = *reinterpret_cast<int*>(p + kVisualInsetRight);
    // DWM computes maxWidth as (float)width, so this must match exactly.
    if (width <= 0 || static_cast<float>(width) != maxWidth) {
        return false;
    }
    if (l < 0 || r < 0 || l > 0x4000 || r > 0x4000) {
        return false;
    }
    *left = l;
    *right = r;
    return true;
}

// Returns how far the text was moved to the right (0 if untouched).
float CenterTitleLayout(void* visual, IDWriteTextLayout* layout,
                        float maxWidth) {
    // Leave RTL and "reverse alignment" titles as DWM made them.
    if (layout->GetReadingDirection() !=
            DWRITE_READING_DIRECTION_LEFT_TO_RIGHT ||
        layout->GetTextAlignment() != DWRITE_TEXT_ALIGNMENT_LEADING) {
        return 0.0f;
    }

    float boxWidth = maxWidth;
    if (!(boxWidth > 0.0f)) {
        return 0.0f;
    }

    // Measure the untrimmed title. In DWM's own box a title that doesn't fit is
    // already trimmed, and the trimmed width (ellipsis included) is usually a
    // little below the box width, so it can't tell us whether trimming
    // happened. The layout uses no wrapping, so a huge box gives the full
    // single-line width.
    DWRITE_TEXT_METRICS metrics{};
    if (FAILED(layout->SetMaxWidth(kUnboundedWidth)) ||
        FAILED(layout->GetMetrics(&metrics))) {
        layout->SetMaxWidth(boxWidth);
        return 0.0f;
    }

    float textWidth = metrics.width;
    if (!(textWidth > 0.0f) || textWidth >= boxWidth) {
        // Nothing to center, or the text has to be trimmed: keep DWM's
        // left-aligned, ellipsized layout.
        layout->SetMaxWidth(boxWidth);
        return 0.0f;
    }

    // Center between icon and caption buttons.
    float x = (boxWidth - textWidth) / 2.0f;

    if (g_mode == CenterMode::Window) {
        int insetLeft, insetRight;
        if (ReadVisualInsets(visual, maxWidth, &insetLeft, &insetRight)) {
            float parentWidth =
                static_cast<float>(insetLeft) + boxWidth +
                static_cast<float>(insetRight);
            float xWindow =
                (parentWidth - textWidth) / 2.0f - static_cast<float>(insetLeft);
            // Only use true window centering if it does not run into the icon
            // or the caption buttons (same fallback as WinCenterTitle).
            if (xWindow >= 0.0f && xWindow + textWidth <= boxWidth) {
                x = xWindow;
            }
        }
    }

    x = floorf(x);
    if (x < 1.0f) {
        layout->SetMaxWidth(boxWidth);
        return 0.0f;
    }

    // Shrink the layout box so it ends exactly where the centered text should
    // end, and align the text to its trailing edge. The box stays inside the
    // original one, so DWM's surface sizing and clipping keep working.
    if (FAILED(layout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING))) {
        layout->SetMaxWidth(boxWidth);
        return 0.0f;
    }
    if (FAILED(layout->SetMaxWidth(x + textWidth))) {
        layout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        layout->SetMaxWidth(boxWidth);
        return 0.0f;
    }
    return x;
}

// IDWriteTextLayout::GetOverhangMetrics
using DWriteTextLayout_GetOverhangMetrics_t =
    HRESULT(STDMETHODCALLTYPE*)(IDWriteTextLayout* pThis,
                                DWRITE_OVERHANG_METRICS* overhangs);
DWriteTextLayout_GetOverhangMetrics_t
    DWriteTextLayout_GetOverhangMetrics_Original;

HRESULT STDMETHODCALLTYPE
DWriteTextLayout_GetOverhangMetrics_Hook(IDWriteTextLayout* pThis,
                                         DWRITE_OVERHANG_METRICS* overhangs) {
    HRESULT hr = DWriteTextLayout_GetOverhangMetrics_Original(pThis, overhangs);
    if (pThis == t_shiftedLayout) {
        t_shiftedLayout = nullptr;
        if (SUCCEEDED(hr) && overhangs) {
            // DWM crops the surface to [-overhang.left, ...] and then places
            // it at x=0, which would throw our leading space away. Report the
            // overhang as if the text still started at the box's left edge,
            // so the blank space in front of the text is kept.
            overhangs->left += t_shiftX;
        }
    }
    return hr;
}

// IDWriteFactory::CreateTextLayout
using DWriteFactory_CreateTextLayout_t =
    HRESULT(STDMETHODCALLTYPE*)(IDWriteFactory* pThis,
                                const WCHAR* string,
                                UINT32 stringLength,
                                IDWriteTextFormat* textFormat,
                                FLOAT maxWidth,
                                FLOAT maxHeight,
                                IDWriteTextLayout** textLayout);
DWriteFactory_CreateTextLayout_t DWriteFactory_CreateTextLayout_Original;

HRESULT STDMETHODCALLTYPE
DWriteFactory_CreateTextLayout_Hook(IDWriteFactory* pThis,
                                    const WCHAR* string,
                                    UINT32 stringLength,
                                    IDWriteTextFormat* textFormat,
                                    FLOAT maxWidth,
                                    FLOAT maxHeight,
                                    IDWriteTextLayout** textLayout) {
    HRESULT hr = DWriteFactory_CreateTextLayout_Original(
        pThis, string, stringLength, textFormat, maxWidth, maxHeight,
        textLayout);
    if (t_inTitleLayout && SUCCEEDED(hr) && textLayout && *textLayout) {
        t_titleLayout = *textLayout;
        t_titleMaxWidth = maxWidth;
    }
    return hr;
}

// private: long __cdecl CDWriteText::CreateTextLayout(void)
using CDWriteText_CreateTextLayout_t = HRESULT(WINAPI*)(void* pThis);
CDWriteText_CreateTextLayout_t CDWriteText_CreateTextLayout_Original;

HRESULT WINAPI CDWriteText_CreateTextLayout_Hook(void* pThis) {
    t_inTitleLayout = true;
    t_titleLayout = nullptr;

    HRESULT hr = CDWriteText_CreateTextLayout_Original(pThis);

    t_inTitleLayout = false;
    IDWriteTextLayout* layout = t_titleLayout;
    float maxWidth = t_titleMaxWidth;
    t_titleLayout = nullptr;

    t_shiftedLayout = nullptr;

    // On success the CDWriteText instance owns a reference to the layout.
    if (SUCCEEDED(hr) && layout) {
        float shift = CenterTitleLayout(pThis, layout, maxWidth);
        if (shift > 0.0f) {
            t_shiftedLayout = layout;
            t_shiftX = shift;
        }
    }

    return hr;
}

bool HookDWriteFactory() {
    // uDWM uses the same shared factory (DWRITE_FACTORY_TYPE_SHARED,
    // IDWriteFactory), so this gives us the implementation it calls.
    IDWriteFactory* factory = nullptr;
    HRESULT hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
                                     __uuidof(IDWriteFactory),
                                     reinterpret_cast<IUnknown**>(&factory));
    if (FAILED(hr) || !factory) {
        Wh_Log(L"DWriteCreateFactory failed: 0x%08X", hr);
        return false;
    }

    // Create a throwaway layout to find the IDWriteTextLayout implementation.
    IDWriteTextFormat* format = nullptr;
    IDWriteTextLayout* layout = nullptr;
    hr = factory->CreateTextFormat(
        L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.0f, L"en-us",
        &format);
    if (SUCCEEDED(hr)) {
        hr = factory->CreateTextLayout(L"x", 1, format, 100.0f, 100.0f,
                                       &layout);
    }
    if (FAILED(hr) || !layout) {
        Wh_Log(L"Failed to create a probe text layout: 0x%08X", hr);
        if (format) {
            format->Release();
        }
        factory->Release();
        return false;
    }

    auto createTextLayoutTarget =
        reinterpret_cast<DWriteFactory_CreateTextLayout_t>(
            (*reinterpret_cast<void***>(factory))
                [kFactoryCreateTextLayoutIndex]);
    auto getOverhangMetricsTarget =
        reinterpret_cast<DWriteTextLayout_GetOverhangMetrics_t>(
            (*reinterpret_cast<void***>(layout))
                [kLayoutGetOverhangMetricsIndex]);

    layout->Release();
    format->Release();
    factory->Release();

    if (!WindhawkUtils::SetFunctionHook(
            createTextLayoutTarget, DWriteFactory_CreateTextLayout_Hook,
            &DWriteFactory_CreateTextLayout_Original)) {
        Wh_Log(L"Failed to hook IDWriteFactory::CreateTextLayout");
        return false;
    }

    if (!WindhawkUtils::SetFunctionHook(
            getOverhangMetricsTarget, DWriteTextLayout_GetOverhangMetrics_Hook,
            &DWriteTextLayout_GetOverhangMetrics_Original)) {
        Wh_Log(L"Failed to hook IDWriteTextLayout::GetOverhangMetrics");
        return false;
    }

    return true;
}

// Returns true if uDWM draws the title with CDWriteText and the hook was set.
bool HookUdwm() {
    HMODULE udwm = GetModuleHandleW(L"udwm.dll");
    if (!udwm) {
        Wh_Log(L"udwm.dll is not loaded");
        return false;
    }

    // Optional: older builds don't have CDWriteText and use the GDI path.
    WindhawkUtils::SYMBOL_HOOK udwmDllHooks[] = {
        {
            {L"private: long __cdecl CDWriteText::CreateTextLayout(void)"},
            reinterpret_cast<void**>(&CDWriteText_CreateTextLayout_Original),
            reinterpret_cast<void*>(CDWriteText_CreateTextLayout_Hook),
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(udwm, udwmDllHooks, ARRAYSIZE(udwmDllHooks))) {
        Wh_Log(L"Failed to hook uDWM symbols");
        return false;
    }

    return CDWriteText_CreateTextLayout_Original != nullptr;
}

}  // namespace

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

BOOL Wh_ModInit() {
    Wh_Log(L">");
  
    // Skip the event log query unless the previous init is recent. 
    FILETIME nowFt; 
    GetSystemTimeAsFileTime(&nowFt); 
    ULONGLONG now = ((ULONGLONG)nowFt.dwHighDateTime << 32) | nowFt.dwLowDateTime; 
    ULONGLONG lastInitTime = 0; 
    Wh_GetBinaryValue(L"lastInitTime", &lastInitTime, sizeof(lastInitTime)); 
    Wh_SetBinaryValue(L"lastInitTime", &now, sizeof(now)); 
  
    constexpr ULONGLONG kOneMinute = 60 * 10000000ULL; 
    if (now - lastInitTime <= kOneMinute && 
       HasMultipleDwminitWarningsInLastMinute()) { 
       Wh_Log(L"Refusing to load: multiple recent Dwminit warnings"); 
       return FALSE; 
    } 
    LoadSettings();

    // hook DrawTextW
    if (!WindhawkUtils::SetFunctionHook(DrawTextW, DrawTextW_Hook,
                                        &DrawTextW_Orig)) {
        Wh_Log(L"Failed to hook DrawTextW");
        return FALSE;
    }

    if (HookUdwm()) {
        Wh_Log(L"Using the CDWriteText path");
        if (!HookDWriteFactory()) {
            return FALSE;
        }
    } else {
        Wh_Log(L"CDWriteText not found, using the DrawTextW path only");
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    RequestDwmRefresh();
}

void Wh_ModUninit() {
    Wh_Log(L">");
    RequestDwmRefresh();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    LoadSettings();
    RequestDwmRefresh();
}
