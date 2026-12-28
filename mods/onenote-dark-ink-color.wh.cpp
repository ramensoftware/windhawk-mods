// ==WindhawkMod==
// @id              onenote-dark-ink-color
// @name            OneNote Dark Mode Ink Color
// @description     Choose the color that black ink and text are shown as in OneNote's dark mode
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
them in a color of your choice instead, for example amber.

Your notes stay saved as black, so they look the same in light mode, in exports,
and on your other devices.

![Before and after](https://raw.githubusercontent.com/RosarioDV/windhawk-mods/fd044386a6a9364c9561850958690e6d4b20f3a4/onenote-dark-ink-color/before_after.png)

## Notes

* For the desktop OneNote app (Microsoft 365), 64-bit.
* Ribbon pen swatches stay as OneNote shows them. Finished strokes, live lines
  while drawing, 2D shapes/lines, typed text, and the pen cursor use your color.
* The mod can be switched off or updated while OneNote is open. For the live
  line, it adds one entry to OneNote's in-memory color table, so that strokes
  still get saved as black without the mod.
* **Fix colors of shapes drawn in dark mode** works around a OneNote bug where
  Draw > Shapes saves the color shown on the dark page (for a black pen, an
  off-white) instead of the pen's color.
* A new color setting shows up the next time the page is redrawn (switch pens
  once to update the live line).
* The first start after an Office update can take longer while Windhawk fetches
  symbols.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- inkColor: "#FFB000"
  $name: Ink color
  $description: >-
    Shown instead of black ink, as #RRGGBB. Leave empty to keep OneNote's
    near-white.
- textColor: "#FFB000"
  $name: Text color
  $description: >-
    Shown instead of black text, as #RRGGBB. Leave empty to keep OneNote's
    near-white.
- colorLiveInk: true
  $name: Color the live line while drawing
  $description: >-
    Also color the in-progress line under the pen tip before lifting the pen.
- fixDarkModeShapes: true
  $name: Fix colors of shapes drawn in dark mode
  $description: >-
    Work around OneNote saving shapes in the color shown on the dark page, so
    that new shapes are saved in the pen's color, like hand-drawn lines.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <atomic>
#include <cwctype>

// Colors are COLORREF values (0x00BBGGRR)
constexpr DWORD kNoColor = 0xFFFFFFFF;
// OneNote's DarkModeColorMap maps persisted black ink (#000000) to #EDEBE9
constexpr DWORD kDarkModeBlackInk = 0x00E9EBED;
// The live line gets the ink color with the lowest blue bit flipped. That looks
// the same, and stays distinct from a pen the user set to the same #RRGGBB
constexpr DWORD kWetInkSentinelBit = 0x00010000;

std::atomic<DWORD> g_inkColor{kNoColor};
std::atomic<DWORD> g_textColor{kNoColor};
std::atomic<bool> g_colorLiveInk{true};
std::atomic<bool> g_fixDarkModeShapes{true};

// OneNote's color functions also run while content is imported or pasted, and
// what they return can then be saved. So a color is only replaced inside
// specific paint, cursor, dynamic wet-ink, or shape-style scopes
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

// DarkModeColorMap: stored color to on-screen color
using ColorMapMethod_t = unsigned long(__cdecl*)(void* pThis,
                                                 unsigned long color);

// DarkModeColorMap: on-screen ink color back to stored color, which OneNote
// applies to every hand-drawn stroke before saving it. Hooked with a shared
// reader lock when live-line coloring is active so map reads never race with
// TeachOneNoteBlack()
ColorMapMethod_t ScreenToInk_Fn = nullptr;
ColorMapMethod_t ScreenToInk_Original = nullptr;

// Where DarkModeColorMap keeps the std::map that ScreenToInk_Fn looks into,
// and that map's insert function. A newly inserted key has the value 0, black
int g_reverseMapOffset = 0;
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
    AcquireSRWLockShared(&g_colorMapLock);
    unsigned long result = ScreenToInk_Original(pThis, color);
    ReleaseSRWLockShared(&g_colorMapLock);
    return result;
}

// Makes OneNote itself turn screenColor back into black when a stroke is saved.
// The entry stays until OneNote exits, also if the mod is unloaded before that
bool TeachOneNoteBlack(void* colorMap, unsigned long screenColor) {
    if (!ScreenToInk_Original || !TryEmplace_Fn || !g_reverseMapOffset) {
        return false;
    }

    AcquireSRWLockShared(&g_colorMapLock);
    if (ScreenToInk_Original(colorMap, screenColor) == 0) {
        ReleaseSRWLockShared(&g_colorMapLock);
        return true;
    }
    ReleaseSRWLockShared(&g_colorMapLock);

    AcquireSRWLockExclusive(&g_colorMapLock);
    if (ScreenToInk_Original(colorMap, screenColor) != 0) {
        TryEmplaceResult result{};
        TryEmplace_Fn(static_cast<BYTE*>(colorMap) + g_reverseMapOffset,
                      &result, &screenColor);
    }
    bool learned = ScreenToInk_Original(colorMap, screenColor) == 0;
    ReleaseSRWLockExclusive(&g_colorMapLock);

    return learned;
}

ColorMapMethod_t InkToScreen_Original;
unsigned long __cdecl InkToScreen_Hook(void* pThis, unsigned long color) {
    DWORD ink = g_inkColor.load(std::memory_order_relaxed);
    if (ink != kNoColor) {
        // OneNote's own ink lookup masks with 0xFFFFFF too
        DWORD rgb = color & 0xFFFFFF;
        if (t_paintingInk > 0 && rgb == 0) {
            return ink;
        }

        // Cursor and dynamic wet-ink paths receive the already-mapped dark-mode
        // black (0xE9EBED) from CPenStyle, or 0x000000 for pre-dark-mode styles
        if (t_buildingCursor > 0 && (rgb == 0 || rgb == kDarkModeBlackInk)) {
            return ink;
        }

        if (t_updatingWetInk > 0 &&
            g_colorLiveInk.load(std::memory_order_relaxed) &&
            (rgb == 0 || rgb == kDarkModeBlackInk)) {
            DWORD sentinel = ink ^ kWetInkSentinelBit;
            if (TeachOneNoteBlack(pThis, sentinel)) {
                return sentinel;
            }
        }
    }

    return InkToScreen_Original(pThis, color);
}

ColorMapMethod_t TextToScreen_Original;
unsigned long __cdecl TextToScreen_Hook(void* pThis, unsigned long color) {
    DWORD text = g_textColor.load(std::memory_order_relaxed);
    // Exact 32-bit match: with a top byte set, OneNote treats it as another
    // color
    if (t_paintingText > 0 && text != kNoColor && color == 0) {
        return text;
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

// Jot: applies the selected pen's CPenStyle to a newly created 2D shape or line
using ApplySelectedStyleToShape_t = void(__cdecl*)(void* pThis,
                                                   void* graphIter);
ApplySelectedStyleToShape_t ApplySelectedStyleToShape_Original;
void __cdecl ApplySelectedStyleToShape_Hook(void* pThis, void* graphIter) {
    ScopedMark mark(t_applyingShapeStyle);
    ApplySelectedStyleToShape_Original(pThis, graphIter);
}

// ColorMap: the color map in use, DarkModeColorMap
using UseColorMap_t = void*(__cdecl*)();
UseColorMap_t UseColorMap_Fn = nullptr;

// OInk: sets the stroke color on IInkDrawingAttributes3. Inside Draw > Shapes
// (ApplySelectedStyleToShape), OneNote copies the pen's on-screen color into
// the shape, without the conversion it applies to hand-drawn strokes
using PutColor_t = long(__cdecl*)(void* pThis, unsigned long color);
PutColor_t PutColor_Original;
long __cdecl PutColor_Hook(void* pThis, unsigned long color) {
    if (t_applyingShapeStyle > 0 &&
        g_fixDarkModeShapes.load(std::memory_order_relaxed) &&
        CanvasShouldDisplayDarkMode_Fn && CanvasShouldDisplayDarkMode_Fn() &&
        UseColorMap_Fn && ScreenToInk_Fn) {
        // Returns colors it doesn't know unchanged
        DWORD mapped = ScreenToInk_Fn(UseColorMap_Fn(), color);
        color = (color & 0xFF000000) | (mapped & 0x00FFFFFF);
    }

    return PutColor_Original(pThis, color);
}

DWORD ReadColorSetting(PCWSTR name) {
    auto setting = WindhawkUtils::StringSetting::make(name);
    PCWSTR text = setting.get();
    if (*text == L'#') {
        text++;
    }

    int digits = 0;
    while (digits < 6 && std::iswxdigit(text[digits])) {
        digits++;
    }

    if (digits != 6 || text[6] != L'\0') {
        if (*text) {
            Wh_Log(L"%s: \"%s\" isn't a #RRGGBB color", name, setting.get());
        }
        return kNoColor;
    }

    unsigned long rgb = wcstoul(text, nullptr, 16);
    return RGB(rgb >> 16, (rgb >> 8) & 0xFF, rgb & 0xFF);
}

void LoadSettings() {
    g_inkColor.store(ReadColorSetting(L"inkColor"), std::memory_order_relaxed);
    g_textColor.store(ReadColorSetting(L"textColor"),
                      std::memory_order_relaxed);
    g_colorLiveInk.store(Wh_GetIntSetting(L"colorLiveInk") != 0,
                         std::memory_order_relaxed);
    g_fixDarkModeShapes.store(Wh_GetIntSetting(L"fixDarkModeShapes") != 0,
                              std::memory_order_relaxed);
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
        {{L"?ApplySelectedStyleToShape@CBaseDrawingToolsInsertTool@Jot@@"
          L"IEAAXPEAVCGraphIterator@2@@Z"},
         &ApplySelectedStyleToShape_Original,
         ApplySelectedStyleToShape_Hook,
         true},
        {{L"?put_Color@InkDrawingAttributes3@OInk@@UEAAJK@Z"},
         &PutColor_Original,
         PutColor_Hook,
         true},
    };

    WH_HOOK_SYMBOLS_OPTIONS options{};
    options.optionsSize = sizeof(options);
    options.noUndecoratedSymbols = TRUE;

    if (!WindhawkUtils::HookSymbols(onmain, onmainHooks, ARRAYSIZE(onmainHooks),
                                    &options)) {
        return FALSE;
    }

    // ScreenToInk starts with "lea r8, [rcx+disp8]; and edx, 0x00FFFFFF",
    // which gives the map's place in the object. Without a match, the live
    // line keeps OneNote's color
    const BYTE* code = reinterpret_cast<const BYTE*>(ScreenToInk_Fn);
    if (code && code[0] == 0x4C && code[1] == 0x8D && code[2] == 0x41 &&
        code[3] < 0x80 && code[4] == 0x81 && code[5] == 0xE2 &&
        code[6] == 0xFF && code[7] == 0xFF && code[8] == 0xFF &&
        code[9] == 0x00) {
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
