// ==WindhawkMod==
// @id              onenote-dark-ink-color
// @name            OneNote Dark Mode Ink Color
// @description     Choose the colors that black and other ink/text are shown as in OneNote's dark mode
// @version         1.0.0
// @author          RosarioDV
// @github          https://github.com/RosarioDV
// @include         ONENOTE.EXE
// @architecture    x86-64
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# OneNote Dark Mode Ink Color

In dark mode, OneNote shows black ink and text as near-white. This mod shows
them in a color of your choice instead, for example amber, and optionally lets
you remap additional ink or text colors.

Your notes stay saved in their original colors, so they look the same in light
mode, in exports, and on your other devices.

![Before and after](https://raw.githubusercontent.com/RosarioDV/windhawk-mods/6a91aa7dbf530033920b2a33a97a8dad57e4df72/onenote-dark-ink-color/before_after.png)

![Live drawing and light background switch](https://raw.githubusercontent.com/RosarioDV/windhawk-mods/6a91aa7dbf530033920b2a33a97a8dad57e4df72/onenote-dark-ink-color/demo.webp)

## Notes

* For the desktop OneNote app (Microsoft 365), 64-bit.
* Finished strokes, live lines while drawing, 2D shapes/lines, typed text, the
  pen cursor, and (optionally) Draw toolbar pen icons use your dark-mode colors.
  Light mode, High Contrast, and light-background pages (`View > Switch
  Background`) are left unchanged.
* The mod can be switched off or updated while OneNote is open. For the live
  line, it adds one entry per remapped color to OneNote's in-memory color table,
  so strokes still get saved in their original color without the mod.
* **Fix colors of shapes drawn in dark mode** works around a OneNote bug where
  Draw > Shapes saves the color shown on the dark page (for a black pen, an
  off-white) instead of the pen's color.
* A new color setting takes effect on the next page redraw (scroll, zoom, or
  switch pages; switch pens to refresh the live line, and restart OneNote or
  change the Office/Windows theme to refresh Draw toolbar pen icons).
* The first start after an Office update can take longer while Windhawk fetches
  symbols.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- inkColor: "#FFB000"
  $name: Black ink color
  $description: >
    Shown instead of black ink (#000000) in dark mode, as #RRGGBB. Leave empty
    to keep OneNote's near-white.
- textColor: "#FFB000"
  $name: Black text color
  $description: >
    Shown instead of black text (#000000) in dark mode, as #RRGGBB. Leave empty
    to keep OneNote's near-white.
- colorLiveInk: true
  $name: Color the live line while drawing
  $description: >
    Also color the in-progress line under the pen tip before lifting the pen.
- colorPenIcons: true
  $name: Color pen icons in the Draw toolbar
  $description: >
    Show remapped pens in the Draw ribbon using your dark-mode colors without
    changing saved pen settings.
- fixDarkModeShapes: true
  $name: Fix colors of shapes drawn in dark mode
  $description: >
    Work around OneNote saving shapes in the color shown on the dark page, so
    that new shapes are saved in the pen's color, like hand-drawn lines.
- additionalColors:
  - - sourceColor: ""
      $name: Original color
      $description: >
        Saved color to replace in dark mode, as #RRGGBB (for example #004F8B
        for dark blue).
    - targetColor: ""
      $name: Dark mode color
      $description: >
        Color shown instead in dark mode, as #RRGGBB.
    - applyTo: both
      $name: Apply to
      $options:
      - both: Ink and text
      - ink: Ink only
      - text: Text only
  $name: Additional color remappings
  $description: >
    Optional extra color replacements beyond black. Notes stay saved in their
    original colors.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <vector>

// Colors are COLORREF values (0x00BBGGRR)
constexpr DWORD kNoColor = 0xFFFFFFFF;
// OneNote's DarkModeColorMap maps persisted black ink (#000000) to #EDEBE9
constexpr DWORD kDarkModeBlackInk = 0x00E9EBED;
// Visually identical 1-LSB sentinel masks for live wet ink so it stays distinct
// from a pen the user explicitly set to the same #RRGGBB color
constexpr DWORD kWetInkSentinelMasks[] = {
    0x00010000,
    0x00000100,
    0x00000001,
    0x00010100,
    0x00010001,
    0x00000101,
    0x00010101,
};

// MSVC x64 std::_Tree_node<std::pair<const DWORD, DWORD>, void*> layout
constexpr size_t kMapNodeKeyOffset = 0x1C;
constexpr size_t kMapNodeValueOffset = 0x20;
// InkToolbox::PenToolboxItem layout: DWORD toolType at +0x00,
// std::variant<Mso::SolidColorFillEffect, Mso::BitmapFillEffect> at +0x08
// (four float RGBA channels at +0x08..+0x17, variant tag byte at +0x38)
constexpr size_t kPenItemFillOffset = 0x08;
constexpr size_t kPenItemVariantTagOffset = 0x38;

struct ColorRemap {
    DWORD source;
    DWORD target;
};

std::atomic<DWORD> g_blackInkColor{kNoColor};
std::atomic<DWORD> g_blackTextColor{kNoColor};
std::atomic<bool> g_hasExtraInkRemaps{false};
std::atomic<bool> g_hasExtraTextRemaps{false};
std::atomic<bool> g_colorLiveInk{true};
std::atomic<bool> g_colorPenIcons{true};
std::atomic<bool> g_fixDarkModeShapes{true};

SRWLOCK g_settingsLock = SRWLOCK_INIT;
std::vector<ColorRemap> g_extraInkRemaps;
std::vector<ColorRemap> g_extraTextRemaps;

// OneNote's color functions also run while content is imported or pasted, and
// what they return can then be saved. So a color is only replaced inside
// specific paint, cursor, dynamic wet-ink, ribbon-icon, or shape-style scopes
thread_local int t_paintingInk = 0;
thread_local int t_paintingText = 0;
thread_local int t_buildingCursor = 0;
thread_local int t_updatingWetInk = 0;
thread_local int t_applyingShapeStyle = 0;

struct ScopedMark {
    int& depth;
    explicit ScopedMark(int& depth) : depth(depth) { depth++; }
    ~ScopedMark() { depth--; }
};

struct ScopedSRWLockShared {
    SRWLOCK* lock;
    explicit ScopedSRWLockShared(SRWLOCK* lock) : lock(lock) {
        AcquireSRWLockShared(lock);
    }
    ~ScopedSRWLockShared() { ReleaseSRWLockShared(lock); }
    ScopedSRWLockShared(const ScopedSRWLockShared&) = delete;
    ScopedSRWLockShared& operator=(const ScopedSRWLockShared&) = delete;
};

struct ScopedSRWLockExclusive {
    SRWLOCK* lock;
    explicit ScopedSRWLockExclusive(SRWLOCK* lock) : lock(lock) {
        AcquireSRWLockExclusive(lock);
    }
    ~ScopedSRWLockExclusive() { ReleaseSRWLockExclusive(lock); }
    ScopedSRWLockExclusive(const ScopedSRWLockExclusive&) = delete;
    ScopedSRWLockExclusive& operator=(const ScopedSRWLockExclusive&) = delete;
};

DWORD LookupRemap(DWORD persistedRgb,
                  const std::atomic<DWORD>& blackColor,
                  const std::atomic<bool>& hasExtra,
                  const std::vector<ColorRemap>& extraRemaps) {
    if (persistedRgb == 0) {
        return blackColor.load(std::memory_order_relaxed);
    }

    if (!hasExtra.load(std::memory_order_relaxed)) {
        return kNoColor;
    }

    ScopedSRWLockShared guard(&g_settingsLock);
    for (const auto& entry : extraRemaps) {
        if (entry.source == persistedRgb) {
            return entry.target;
        }
    }
    return kNoColor;
}

DWORD LookupInkRemap(DWORD persistedRgb) {
    return LookupRemap(persistedRgb, g_blackInkColor, g_hasExtraInkRemaps,
                       g_extraInkRemaps);
}

DWORD LookupTextRemap(DWORD persistedRgb) {
    return LookupRemap(persistedRgb, g_blackTextColor, g_hasExtraTextRemaps,
                       g_extraTextRemaps);
}

// DarkModeColorMap: stored color to on-screen color
using ColorMapMethod_t = unsigned long(__cdecl*)(void* pThis,
                                                 unsigned long color);
ColorMapMethod_t InkToScreen_Original = nullptr;

// DarkModeColorMap: on-screen ink color back to stored color, which OneNote
// applies to every hand-drawn stroke before saving it. Hooked with a shared
// reader lock whenever the reverse-map byte pattern matches, so map reads
// never race with TeachOneNoteColor()
ColorMapMethod_t ScreenToInk_Fn = nullptr;
ColorMapMethod_t ScreenToInk_Original = nullptr;

// Where DarkModeColorMap keeps the std::map that ScreenToInk_Fn looks into,
// and that map's insert function. A newly inserted key has the value 0 (black)
int g_reverseMapOffset = 0;
bool g_canWriteReverseMapValue = false;

struct TryEmplaceResult {
    void* node;
    bool inserted;
};
using TryEmplace_t = TryEmplaceResult*(__cdecl*)(void* map,
                                                 TryEmplaceResult* result,
                                                 const unsigned long* key);
TryEmplace_t TryEmplace_Fn = nullptr;
SRWLOCK g_colorMapLock = SRWLOCK_INIT;

unsigned long __cdecl ScreenToInk_Hook(void* pThis, unsigned long color) {
    ScopedSRWLockShared guard(&g_colorMapLock);
    return ScreenToInk_Original(pThis, color);
}

DWORD ResolvePersistedInkColor(void* colorMap, DWORD rgb) {
    if (ScreenToInk_Original) {
        return ScreenToInk_Hook(colorMap, rgb) & 0xFFFFFF;
    }
    if (ScreenToInk_Fn) {
        return ScreenToInk_Fn(colorMap, rgb) & 0xFFFFFF;
    }
    return rgb == kDarkModeBlackInk ? 0 : rgb;
}

// Makes OneNote itself turn screenColor back into persistedColor when a stroke
// is saved. The entry stays until OneNote exits, also if the mod is unloaded
bool TeachOneNoteColor(void* colorMap,
                       unsigned long screenColor,
                       unsigned long persistedColor) {
    if (!ScreenToInk_Original || !TryEmplace_Fn || !g_reverseMapOffset) {
        return false;
    }

    if (persistedColor != 0 && !g_canWriteReverseMapValue) {
        return false;
    }

    DWORD existing;
    {
        ScopedSRWLockShared guard(&g_colorMapLock);
        existing = ScreenToInk_Original(colorMap, screenColor) & 0xFFFFFF;
    }
    if (existing == persistedColor) {
        return true;
    }
    if (existing != screenColor) {
        return false;
    }

    ScopedSRWLockExclusive guard(&g_colorMapLock);
    existing = ScreenToInk_Original(colorMap, screenColor) & 0xFFFFFF;
    if (existing == persistedColor) {
        return true;
    }
    if (existing != screenColor) {
        return false;
    }

    TryEmplaceResult result{};
    TryEmplace_Fn(static_cast<BYTE*>(colorMap) + g_reverseMapOffset, &result,
                  &screenColor);
    if (persistedColor != 0 && result.inserted && result.node) {
        auto* nodeBytes = static_cast<BYTE*>(result.node);
        auto* keyPtr = reinterpret_cast<DWORD*>(nodeBytes + kMapNodeKeyOffset);
        auto* valPtr =
            reinterpret_cast<DWORD*>(nodeBytes + kMapNodeValueOffset);
        if (*keyPtr == screenColor && *valPtr == 0) {
            *valPtr = persistedColor;
        }
    }
    return (ScreenToInk_Original(colorMap, screenColor) & 0xFFFFFF) ==
           persistedColor;
}

DWORD PickLiveWetInkSentinel(void* colorMap,
                             DWORD targetColor,
                             DWORD persistedColor) {
    for (DWORD mask : kWetInkSentinelMasks) {
        DWORD sentinel = targetColor ^ mask;
        // Never insert a built-in persisted ink color (including #000000) into
        // the reverse map, or reverse lookups of raw persisted colors would be
        // redirected to persistedColor
        if (sentinel != persistedColor &&
            (sentinel == 0 ||
             (InkToScreen_Original &&
              (InkToScreen_Original(colorMap, sentinel) & 0xFFFFFF) !=
                  sentinel))) {
            continue;
        }
        if (TeachOneNoteColor(colorMap, sentinel, persistedColor)) {
            return sentinel;
        }
    }
    return kNoColor;
}

unsigned long __cdecl InkToScreen_Hook(void* pThis, unsigned long color) {
    // OneNote's own ink lookup masks with 0xFFFFFF too
    DWORD rgb = color & 0xFFFFFF;

    if (t_paintingInk > 0) {
        DWORD mapped = LookupInkRemap(rgb);
        if (mapped != kNoColor) {
            return mapped;
        }
    }

    // Cursor and dynamic wet-ink paths receive the dark-mode mapped color from
    // CPenStyle (or a raw persisted color for pre-dark-mode styles)
    if (t_buildingCursor > 0) {
        DWORD persisted = ResolvePersistedInkColor(pThis, rgb);
        DWORD mapped = LookupInkRemap(persisted);
        if (mapped != kNoColor) {
            return mapped;
        }
    }

    if (t_updatingWetInk > 0 &&
        g_colorLiveInk.load(std::memory_order_relaxed)) {
        DWORD persisted = ResolvePersistedInkColor(pThis, rgb);
        DWORD mapped = LookupInkRemap(persisted);
        if (mapped != kNoColor) {
            DWORD sentinel = PickLiveWetInkSentinel(pThis, mapped, persisted);
            if (sentinel != kNoColor) {
                return sentinel;
            }
        }
    }

    return InkToScreen_Original(pThis, color);
}

ColorMapMethod_t TextToScreen_Original;
unsigned long __cdecl TextToScreen_Hook(void* pThis, unsigned long color) {
    // Exact 32-bit match: with a top byte set, OneNote treats it as another
    // color
    if (t_paintingText > 0 && (color & 0xFF000000) == 0) {
        DWORD mapped = LookupTextRemap(color);
        if (mapped != kNoColor) {
            return mapped;
        }
    }

    return TextToScreen_Original(pThis, color);
}

// Jot: the color callback OneNote's text boxes call while painting
using AdjustColors_t = long(__cdecl*)(void* colors);
AdjustColors_t AdjustColors_Original;
long __cdecl AdjustColors_Hook(void* colors) {
    ScopedMark mark(t_paintingText);
    return AdjustColors_Original(colors);
}

// Jot: paints one finished stroke, with Direct2D or the generic renderer. The
// geometry argument is a class passed by value, which takes one register
using RenderInkStroke_t = void(__cdecl*)(void* context,
                                         void* geometry,
                                         const void* data,
                                         bool flag1,
                                         bool flag2);

RenderInkStroke_t RenderInkStrokeD2D_Original;
void __cdecl RenderInkStrokeD2D_Hook(void* context,
                                     void* geometry,
                                     const void* data,
                                     bool flag1,
                                     bool flag2) {
    ScopedMark mark(t_paintingInk);
    RenderInkStrokeD2D_Original(context, geometry, data, flag1, flag2);
}

RenderInkStroke_t RenderInkStroke_Original;
void __cdecl RenderInkStroke_Hook(void* context,
                                  void* geometry,
                                  const void* data,
                                  bool flag1,
                                  bool flag2) {
    ScopedMark mark(t_paintingInk);
    RenderInkStroke_Original(context, geometry, data, flag1, flag2);
}

// Jot: builds the custom pen cursor HICON (purely visual, never persisted)
using ConstructCustomCursor_t = HICON(__cdecl*)(unsigned int width,
                                                unsigned int height,
                                                unsigned long color,
                                                HBITMAP bitmap,
                                                bool flag1,
                                                bool flag2,
                                                bool flag3,
                                                bool flag4,
                                                bool flag5);
ConstructCustomCursor_t ConstructCustomCursor_Original;
HICON __cdecl ConstructCustomCursor_Hook(unsigned int width,
                                         unsigned int height,
                                         unsigned long color,
                                         HBITMAP bitmap,
                                         bool flag1,
                                         bool flag2,
                                         bool flag3,
                                         bool flag4,
                                         bool flag5) {
    ScopedMark mark(t_buildingCursor);
    return ConstructCustomCursor_Original(width, height, color, bitmap, flag1,
                                          flag2, flag3, flag4, flag5);
}

// Jot: configures the AirSpace dynamic wet-ink renderer (live line under tip).
// Never touches CPenStyleManager, registry pen preferences, or 2D shapes
using UpdatePenStyle_t = void(__cdecl*)(void* pThis,
                                        const void* penStyle,
                                        void* context);
UpdatePenStyle_t UpdatePenStyle_Original;
void __cdecl UpdatePenStyle_Hook(void* pThis,
                                 const void* penStyle,
                                 void* context) {
    ScopedMark mark(t_updatingWetInk);
    UpdatePenStyle_Original(pThis, penStyle, context);
}

// Jot: queries whether the active OneNote canvas is displaying dark mode
using CanvasShouldDisplayDarkMode_t = bool(__cdecl*)();
CanvasShouldDisplayDarkMode_t CanvasShouldDisplayDarkMode_Fn = nullptr;

// Jot: queries whether High Contrast content mode is enabled
using FHighContrastContentEnabled_t = bool(__cdecl*)();
FHighContrastContentEnabled_t FHighContrastContentEnabled_Fn = nullptr;

// Jot: applies the selected pen's CPenStyle to a newly created 2D shape or line
using ApplySelectedStyleToShape_t = void(__cdecl*)(void* pThis,
                                                   void* graphIter);
ApplySelectedStyleToShape_t ApplySelectedStyleToShape_Original;
void __cdecl ApplySelectedStyleToShape_Hook(void* pThis, void* graphIter) {
    ScopedMark mark(t_applyingShapeStyle);
    ApplySelectedStyleToShape_Original(pThis, graphIter);
}

// ColorMap: the active color map and DarkModeColorMap's vftable for verifying
// the concrete type before calling DarkModeColorMap methods directly
using UseColorMap_t = void*(__cdecl*)();
UseColorMap_t UseColorMap_Fn = nullptr;
void* DarkModeColorMap_vftable = nullptr;

void* GetActiveDarkModeColorMap() {
    if (!UseColorMap_Fn || !DarkModeColorMap_vftable) {
        return nullptr;
    }
    void* map = UseColorMap_Fn();
    return map && *static_cast<void**>(map) == DarkModeColorMap_vftable
               ? map
               : nullptr;
}

// OInk: sets the stroke color on IInkDrawingAttributes3. Inside Draw > Shapes
// (ApplySelectedStyleToShape), OneNote copies the pen's on-screen color into
// the shape, without the conversion it applies to hand-drawn strokes
using PutColor_t = long(__cdecl*)(void* pThis, unsigned long color);
PutColor_t PutColor_Original;
long __cdecl PutColor_Hook(void* pThis, unsigned long color) {
    if (t_applyingShapeStyle > 0 &&
        g_fixDarkModeShapes.load(std::memory_order_relaxed) &&
        CanvasShouldDisplayDarkMode_Fn && CanvasShouldDisplayDarkMode_Fn() &&
        !(FHighContrastContentEnabled_Fn &&
          FHighContrastContentEnabled_Fn()) &&
        (ScreenToInk_Original || ScreenToInk_Fn)) {
        if (void* colorMap = GetActiveDarkModeColorMap()) {
            DWORD rgb = color & 0xFFFFFF;
            DWORD persisted = ResolvePersistedInkColor(colorMap, rgb);
            // Only convert genuine built-in dark-mode display colors (skips
            // taught wet-ink sentinels and unknown colors)
            if (persisted != rgb && InkToScreen_Original &&
                (InkToScreen_Original(colorMap, persisted) & 0xFFFFFF) == rgb) {
                color = (color & 0xFF000000) | (persisted & 0x00FFFFFF);
            }
        }
    }

    return PutColor_Original(pThis, color);
}

// Changeable: projects one InkTool into the Draw ribbon's UI PenToolboxItem
// (purely visual, never persisted). Only recolor non-highlighter ink pens
// (0 = Pen, 2 = Pencil, 10 = Fountain Pen, 11 = Brush Pen), skipping
// highlighters (1) and laser pointers (9)
using PenToolboxMapItem_t = void*(__cdecl*)(void* pThis,
                                            void* outItem,
                                            size_t index);
PenToolboxMapItem_t PenToolboxMapItem_Original;
void* __cdecl PenToolboxMapItem_Hook(void* pThis, void* outItem, size_t index) {
    void* ret = PenToolboxMapItem_Original(pThis, outItem, index);
    if (!ret || !g_colorPenIcons.load(std::memory_order_relaxed) ||
        !CanvasShouldDisplayDarkMode_Fn || !CanvasShouldDisplayDarkMode_Fn() ||
        (FHighContrastContentEnabled_Fn && FHighContrastContentEnabled_Fn())) {
        return ret;
    }

    void* colorMap = GetActiveDarkModeColorMap();
    if (!colorMap) {
        return ret;
    }

    auto* itemBytes = static_cast<BYTE*>(ret);
    DWORD toolType = *reinterpret_cast<const DWORD*>(itemBytes);
    if (toolType != 0 && toolType != 2 && toolType != 10 && toolType != 11) {
        return ret;
    }

    if (itemBytes[kPenItemVariantTagOffset] != 0) {
        return ret;
    }

    auto* rgba = reinterpret_cast<float*>(itemBytes + kPenItemFillOffset);
    if (rgba[3] != 1.0f || !(rgba[0] >= 0.0f && rgba[0] <= 1.0f) ||
        !(rgba[1] >= 0.0f && rgba[1] <= 1.0f) ||
        !(rgba[2] >= 0.0f && rgba[2] <= 1.0f)) {
        return ret;
    }

    BYTE r = static_cast<BYTE>(std::lround(rgba[0] * 255.0f));
    BYTE g = static_cast<BYTE>(std::lround(rgba[1] * 255.0f));
    BYTE b = static_cast<BYTE>(std::lround(rgba[2] * 255.0f));
    DWORD persisted = ResolvePersistedInkColor(colorMap, RGB(r, g, b));
    DWORD mapped = LookupInkRemap(persisted);
    if (mapped != kNoColor) {
        rgba[0] = GetRValue(mapped) / 255.0f;
        rgba[1] = GetGValue(mapped) / 255.0f;
        rgba[2] = GetBValue(mapped) / 255.0f;
    }

    return ret;
}

DWORD ParseHexColor(PCWSTR raw, PCWSTR settingName) {
    if (!raw || !*raw) {
        return kNoColor;
    }

    PCWSTR text = raw;
    if (*text == L'#') {
        text++;
    }

    int digits = 0;
    while (digits < 6 && std::iswxdigit(text[digits])) {
        digits++;
    }

    if (digits != 6 || text[6] != L'\0') {
        Wh_Log(L"%s: \"%s\" isn't a #RRGGBB color", settingName, raw);
        return kNoColor;
    }

    unsigned long rgb = std::wcstoul(text, nullptr, 16);
    return RGB(rgb >> 16, (rgb >> 8) & 0xFF, rgb & 0xFF);
}

void UpsertRemap(std::vector<ColorRemap>& list, DWORD source, DWORD target) {
    for (auto& entry : list) {
        if (entry.source == source) {
            entry.target = target;
            return;
        }
    }
    list.push_back({source, target});
}

void LoadSettings() {
    auto inkSetting = WindhawkUtils::StringSetting::make(L"inkColor");
    auto textSetting = WindhawkUtils::StringSetting::make(L"textColor");
    DWORD blackInk = ParseHexColor(inkSetting.get(), L"inkColor");
    DWORD blackText = ParseHexColor(textSetting.get(), L"textColor");

    std::vector<ColorRemap> extraInk;
    std::vector<ColorRemap> extraText;

    for (int i = 0;; i++) {
        auto srcStr = WindhawkUtils::StringSetting::make(
            L"additionalColors[%d].sourceColor", i);
        auto dstStr = WindhawkUtils::StringSetting::make(
            L"additionalColors[%d].targetColor", i);
        auto applyStr = WindhawkUtils::StringSetting::make(
            L"additionalColors[%d].applyTo", i);

        if (!*srcStr.get() && !*dstStr.get() && !*applyStr.get()) {
            break;
        }

        DWORD src =
            ParseHexColor(srcStr.get(), L"additionalColors.sourceColor");
        DWORD dst =
            ParseHexColor(dstStr.get(), L"additionalColors.targetColor");
        if (src == kNoColor || dst == kNoColor) {
            continue;
        }

        bool applyInk = std::wcscmp(applyStr.get(), L"text") != 0;
        bool applyText = std::wcscmp(applyStr.get(), L"ink") != 0;

        if (applyInk) {
            if (src == 0) {
                blackInk = dst;
            } else {
                UpsertRemap(extraInk, src, dst);
            }
        }
        if (applyText) {
            if (src == 0) {
                blackText = dst;
            } else {
                UpsertRemap(extraText, src, dst);
            }
        }
    }

    bool hasInk;
    bool hasText;
    {
        ScopedSRWLockExclusive guard(&g_settingsLock);
        g_extraInkRemaps = std::move(extraInk);
        g_extraTextRemaps = std::move(extraText);
        hasInk = !g_extraInkRemaps.empty();
        hasText = !g_extraTextRemaps.empty();
    }

    g_blackInkColor.store(blackInk, std::memory_order_relaxed);
    g_blackTextColor.store(blackText, std::memory_order_relaxed);
    g_hasExtraInkRemaps.store(hasInk, std::memory_order_relaxed);
    g_hasExtraTextRemaps.store(hasText, std::memory_order_relaxed);
    g_colorLiveInk.store(Wh_GetIntSetting(L"colorLiveInk") != 0,
                         std::memory_order_relaxed);
    g_colorPenIcons.store(Wh_GetIntSetting(L"colorPenIcons") != 0,
                          std::memory_order_relaxed);
    g_fixDarkModeShapes.store(Wh_GetIntSetting(L"fixDarkModeShapes") != 0,
                              std::memory_order_relaxed);
}

bool VerifyReverseMapNodeOffsets(const BYTE* screenToInkCode) {
    // Follows the tail jmp rel32 to GetColorFromMapIfPresent and checks for
    // "cmp [rcx+0x1C], edx" (39 51 1C) and "mov eax, [r8+0x20]" (41 8B 40 20)
    if (screenToInkCode[10] != 0xE9) {
        return false;
    }

    int32_t rel = 0;
    std::memcpy(&rel, screenToInkCode + 11, sizeof(rel));
    const BYTE* lookup = screenToInkCode + 15 + rel;

    bool foundKey = false;
    bool foundValue = false;
    for (size_t i = 0; i + 4 <= 72; i++) {
        if (lookup[i] == 0xC3) {
            break;
        }
        if (lookup[i] == 0x39 && lookup[i + 1] == 0x51 &&
            lookup[i + 2] == kMapNodeKeyOffset) {
            foundKey = true;
        }
        if (lookup[i] == 0x41 && lookup[i + 1] == 0x8B &&
            lookup[i + 2] == 0x40 && lookup[i + 3] == kMapNodeValueOffset) {
            foundValue = true;
        }
        if (foundKey && foundValue) {
            return true;
        }
    }

    return false;
}

BOOL Wh_ModInit() {
    LoadSettings();

    // onmain.dll is a static import of ONENOTE.EXE; prefer GetModuleHandleW to
    // avoid adding an unmatched LoadLibrary refcount
    HMODULE onmain = GetModuleHandleW(L"onmain.dll");
    if (!onmain) {
        onmain = LoadLibraryExW(L"onmain.dll", nullptr,
                                LOAD_LIBRARY_SEARCH_APPLICATION_DIR);
    }
    if (!onmain) {
        Wh_Log(L"onmain.dll not found");
        return FALSE;
    }

    // onmain.dll
    WindhawkUtils::SYMBOL_HOOK onmainHooks[] = {
        {{L"?GetMappedInkColorFromPersistedColor@DarkModeColorMap@ColorMap@"
          L"OneNote@@UEBAKK@Z"},
         &InkToScreen_Original,
         InkToScreen_Hook},
        {{L"?GetPersistedInkColorFromMappedColor@DarkModeColorMap@ColorMap@"
          L"OneNote@@UEBAKK@Z"},
         &ScreenToInk_Fn,
         nullptr,
         true},
        {{L"??$_Try_emplace@AEBK$$V@?$map@KKU?$less@K@std@@V?$allocator@U?"
          L"$pair@$$CBKK@std@@@2@@std@@AEAA?AU?$pair@PEAU?$_Tree_node@U?$pair@"
          L"$$CBKK@std@@PEAX@std@@_N@1@AEBK@Z"},
         &TryEmplace_Fn,
         nullptr,
         true},
        {{L"?UseColorMap@ColorMap@OneNote@@YAAEAUAColorMap@12@XZ"},
         &UseColorMap_Fn,
         nullptr,
         true},
        {{L"??_7DarkModeColorMap@ColorMap@OneNote@@6B@"},
         &DarkModeColorMap_vftable,
         nullptr,
         true},
        {{L"?GetMappedColorFromPersistedColor@DarkModeColorMap@ColorMap@"
          L"OneNote@@UEBAKK@Z"},
         &TextToScreen_Original,
         TextToScreen_Hook},
        {{L"?AdjustColorsProc@Jot@@YAJAEAUEmAdjustColors@@@Z"},
         &AdjustColors_Original,
         AdjustColors_Hook},
        {{L"?RenderInkStroke@Graphics@Jot@@YAXAEAUAInkRenderContext@D2D@1OInk@@"
          L"VPInkStrokeGeometry@12@AEBUInkRenderData@12@_N3@Z"},
         &RenderInkStrokeD2D_Original,
         RenderInkStrokeD2D_Hook},
        {{L"?RenderInkStroke@Graphics@Jot@@YAXAEAUAInkRenderContext@1OInk@@"
          L"VPInkStrokeGeometry@12@AEBUInkRenderData@12@_N3@Z"},
         &RenderInkStroke_Original,
         RenderInkStroke_Hook},
        {{L"?ConstructCustomCursor@Cursors@Jot@@YAPEAUHICON__@@IIK"
          L"PEAUHBITMAP__@@_N1111@Z"},
         &ConstructCustomCursor_Original,
         ConstructCustomCursor_Hook,
         true},
        {{L"?UpdatePenStyle@CAirSpaceInkInputTextureDynamicInkRenderer@Jot@@"
          L"EEAAXAEBVCPenStyle@2@PEAU?$IContextWith@UIInkDrawingAttributes3@"
          L"OInk@@@UsageContext@@@Z"},
         &UpdatePenStyle_Original,
         UpdatePenStyle_Hook,
         true},
        {{L"?CanvasShouldDisplayDarkMode@System@Jot@@YA_NXZ"},
         &CanvasShouldDisplayDarkMode_Fn,
         nullptr,
         true},
        {{L"?FHighContrastContentEnabled@HighContrast@Jot@@YA_NXZ"},
         &FHighContrastContentEnabled_Fn,
         nullptr,
         true},
        {{L"?ApplySelectedStyleToShape@CBaseDrawingToolsInsertTool@Jot@@"
          L"IEAAXPEAVCGraphIterator@2@@Z"},
         &ApplySelectedStyleToShape_Original,
         ApplySelectedStyleToShape_Hook,
         true},
        {{L"?put_Color@InkDrawingAttributes3@OInk@@UEAAJK@Z"},
         &PutColor_Original,
         PutColor_Hook,
         true},
        {{L"?Item@?$MapBase@UInkTool@Jot@@UPenToolboxItem@InkToolbox@@@"
          L"Details@Changeable@@QEBA?AUPenToolboxItem@InkToolbox@@_K@Z"},
         &PenToolboxMapItem_Original,
         PenToolboxMapItem_Hook,
         true},
    };

    WH_HOOK_SYMBOLS_OPTIONS options{};
    options.optionsSize = sizeof(options);
    options.noUndecoratedSymbols = TRUE;

    if (!WindhawkUtils::HookSymbols(onmain, onmainHooks, ARRAYSIZE(onmainHooks),
                                    &options)) {
        return FALSE;
    }

    if (!UseColorMap_Fn || !DarkModeColorMap_vftable) {
        Wh_Log(L"DarkModeColorMap not found, shapes and pen icons unchanged");
    }

    // ScreenToInk starts with "lea r8, [rcx+disp8]; and edx, 0x00FFFFFF",
    // which gives the map's place in the object. Without a match, the live
    // line keeps OneNote's color
    const BYTE* code = reinterpret_cast<const BYTE*>(ScreenToInk_Fn);
    if (code && code[0] == 0x4C && code[1] == 0x8D && code[2] == 0x41 &&
        code[3] < 0x80 && code[4] == 0x81 && code[5] == 0xE2 &&
        code[6] == 0xFF && code[7] == 0xFF && code[8] == 0xFF &&
        code[9] == 0x00) {
        g_canWriteReverseMapValue = VerifyReverseMapNodeOffsets(code);
        if (WindhawkUtils::SetFunctionHook(ScreenToInk_Fn, ScreenToInk_Hook,
                                           &ScreenToInk_Original)) {
            g_reverseMapOffset = code[3];
        } else {
            Wh_Log(L"Failed to hook ScreenToInk, the live line isn't colored");
        }
    } else {
        Wh_Log(L"Color table not recognized, the live line isn't colored");
    }

    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
