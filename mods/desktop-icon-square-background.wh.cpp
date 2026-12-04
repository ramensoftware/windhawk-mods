// ==WindhawkMod==
// @id              desktop-icon-square-background
// @name            Desktop Icon Glass Tiles
// @description     Rounded beige glass tiles behind Desktop icons (dark glass optional)
// @version         2.0.0
// @author          ha8372551
// @github          https://github.com/ha8372551
// @include         explorer.exe
// @compilerOptions -lcomctl32 -lgdi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Icon Glass Tiles

Draws a rounded tile behind every icon on the Windows Desktop.

- **Beige glass** (default): solid `#EBE6DB` merged with a light glass effect
  (blurred wallpaper, soft gradient, glossy highlight, bright rim).
- **Dark glass** (optional): smoky dark tint with depth shading and a fading
  rim light.

### Screenshots

**Beige glass:**
![Beige glass style](https://github.com/ha8372551/windhawk-mods/blob/main/Screenshot%202026-12-04%20155316.png?raw=true)

**Dark glass:**
![Dark glass style](https://github.com/ha8372551/windhawk-mods/blob/main/Screenshot%202026-12-04%20155341.png?raw=true)

Only the Desktop's `SHELLDLL_DefView` (parent `Progman` or `WorkerW`) is
subclassed, so File Explorer windows, the Start Menu and the Taskbar are
untouched. Rendering uses GDI+ (loaded at runtime), with a plain GDI fallback.

## Settings
- **GlassStyle**: beige / dark (default beige).
- **TileColorHex**: beige glass color (default `EBE6DB`).
- **DarkTintHex**: dark glass tint color (default `0F1115`).
- **TileCornerRadius**: 0 = sharp square, higher = rounder (default 16).
- **TilePadding**: pixels of tile around the icon (default 6).
- **BeigeGlassOpacity**: beige tint strength 0-255 (default 200).
- **DarkGlassOpacity**: dark tint strength 0-255 (default 150).
- **GlassBlur**: backdrop blur strength 1-16 (default 8).

Press F5 on the desktop if it doesn't repaint immediately.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- GlassStyle: beige
  $name: Tile style
  $description: Choose how the tile behind each icon looks
  $options:
  - beige: Beige glass
  - dark: Dark glass
- TileColorHex: "EBE6DB"
  $name: Beige glass color
  $description: Hex color (RRGGBB) of the beige glass tile
- DarkTintHex: "0F1115"
  $name: Dark glass tint color
  $description: Hex color (RRGGBB) used to tint the dark glass
- TileCornerRadius: 16
  $name: Corner radius
  $description: 0 for sharp squares, higher values for rounder corners
- TilePadding: 6
  $name: Icon padding
  $description: Padding in pixels between the icon and the tile edge
- BeigeGlassOpacity: 200
  $name: Beige glass tint strength (0-255)
  $description: Lower values are more transparent, higher values are more solid
- DarkGlassOpacity: 150
  $name: Dark glass tint strength (0-255)
  $description: Lower values are more transparent, higher values are more solid
- GlassBlur: 8
  $name: Backdrop blur (1-16)
  $description: How strongly the wallpaper behind each tile is blurred
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <commctrl.h>
#include <commoncontrols.h>

#include <mutex>
#include <set>

// ---------------------------------------------------------------- settings

enum TileStyle {
    STYLE_BEIGE = 0,
    STYLE_DARK = 1,
};

struct Settings {
    int style = STYLE_BEIGE;
    COLORREF color = RGB(0xEB, 0xE6, 0xDB);
    COLORREF darkTint = RGB(0x0F, 0x11, 0x15);
    int cornerRadius = 16;
    int padding = 6;
    int opacity = 200;
    int darkOpacity = 150;
    int blur = 8;
};

static Settings g_settings;
static std::mutex g_settingsMutex;

static COLORREF ParseHexColor(PCWSTR str, COLORREF fallback) {
    if (!str) return fallback;
    while (*str == L' ' || *str == L'#') str++;
    wchar_t* end = nullptr;
    unsigned long v = wcstoul(str, &end, 16);
    if (end == str) return fallback;
    return RGB((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF);
}

static int Clamp(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

static void LoadSettings() {
    Settings s;

    PCWSTR styleStr = Wh_GetStringSetting(L"GlassStyle");
    if (styleStr) {
        s.style = (_wcsicmp(styleStr, L"dark") == 0) ? STYLE_DARK : STYLE_BEIGE;
        Wh_FreeStringSetting(styleStr);
    }

    PCWSTR colorStr = Wh_GetStringSetting(L"TileColorHex");
    s.color = ParseHexColor(colorStr, RGB(0xEB, 0xE6, 0xDB));
    if (colorStr) Wh_FreeStringSetting(colorStr);

    PCWSTR darkStr = Wh_GetStringSetting(L"DarkTintHex");
    s.darkTint = ParseHexColor(darkStr, RGB(0x0F, 0x11, 0x15));
    if (darkStr) Wh_FreeStringSetting(darkStr);

    s.cornerRadius = Clamp(Wh_GetIntSetting(L"TileCornerRadius"), 0, 128);
    s.padding = Clamp(Wh_GetIntSetting(L"TilePadding"), 0, 64);
    s.opacity = Clamp(Wh_GetIntSetting(L"BeigeGlassOpacity"), 0, 255);
    s.darkOpacity = Clamp(Wh_GetIntSetting(L"DarkGlassOpacity"), 0, 255);
    s.blur = Clamp(Wh_GetIntSetting(L"GlassBlur"), 1, 16);

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = s;
}

static Settings GetSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// ---------------------------------------------------------------- GDI+ (runtime-loaded flat API)

struct GpStartupInput {
    UINT32 GdiplusVersion;
    void* DebugEventCallback;
    BOOL SuppressBackgroundThread;
    BOOL SuppressExternalCodecs;
};

struct GpRectI {
    INT X, Y, Width, Height;
};

typedef int(WINAPI* GdiplusStartup_t)(ULONG_PTR*, const GpStartupInput*, void*);
typedef void(WINAPI* GdiplusShutdown_t)(ULONG_PTR);
typedef int(WINAPI* GdipCreateFromHDC_t)(HDC, void**);
typedef int(WINAPI* GdipDeleteGraphics_t)(void*);
typedef int(WINAPI* GdipSetSmoothingMode_t)(void*, int);
typedef int(WINAPI* GdipSetInterpolationMode_t)(void*, int);
typedef int(WINAPI* GdipCreateSolidFill_t)(UINT32, void**);
typedef int(WINAPI* GdipDeleteBrush_t)(void*);
typedef int(WINAPI* GdipCreatePath_t)(int, void**);
typedef int(WINAPI* GdipDeletePath_t)(void*);
typedef int(WINAPI* GdipAddPathArc_t)(void*, float, float, float, float, float, float);
typedef int(WINAPI* GdipClosePathFigure_t)(void*);
typedef int(WINAPI* GdipFillPath_t)(void*, void*, void*);
typedef int(WINAPI* GdipDrawPath_t)(void*, void*, void*);
typedef int(WINAPI* GdipCreatePen1_t)(UINT32, float, int, void**);
typedef int(WINAPI* GdipCreatePen2_t)(void*, float, int, void**);
typedef int(WINAPI* GdipDeletePen_t)(void*);
typedef int(WINAPI* GdipCreateBitmapFromHBITMAP_t)(HBITMAP, HPALETTE, void**);
typedef int(WINAPI* GdipDisposeImage_t)(void*);
typedef int(WINAPI* GdipCreateTexture_t)(void*, int, void**);
typedef int(WINAPI* GdipScaleTextureTransform_t)(void*, float, float, int);
typedef int(WINAPI* GdipTranslateTextureTransform_t)(void*, float, float, int);
typedef int(WINAPI* GdipCreateLineBrushFromRectI_t)(const GpRectI*, UINT32, UINT32, int, int, void**);

static HMODULE g_hGdiplus = nullptr;
static ULONG_PTR g_gdipToken = 0;
static bool g_gdipReady = false;

static GdiplusStartup_t pGdiplusStartup;
static GdiplusShutdown_t pGdiplusShutdown;
static GdipCreateFromHDC_t pGdipCreateFromHDC;
static GdipDeleteGraphics_t pGdipDeleteGraphics;
static GdipSetSmoothingMode_t pGdipSetSmoothingMode;
static GdipSetInterpolationMode_t pGdipSetInterpolationMode;
static GdipCreateSolidFill_t pGdipCreateSolidFill;
static GdipDeleteBrush_t pGdipDeleteBrush;
static GdipCreatePath_t pGdipCreatePath;
static GdipDeletePath_t pGdipDeletePath;
static GdipAddPathArc_t pGdipAddPathArc;
static GdipClosePathFigure_t pGdipClosePathFigure;
static GdipFillPath_t pGdipFillPath;
static GdipDrawPath_t pGdipDrawPath;
static GdipCreatePen1_t pGdipCreatePen1;
static GdipCreatePen2_t pGdipCreatePen2;
static GdipDeletePen_t pGdipDeletePen;
static GdipCreateBitmapFromHBITMAP_t pGdipCreateBitmapFromHBITMAP;
static GdipDisposeImage_t pGdipDisposeImage;
static GdipCreateTexture_t pGdipCreateTexture;
static GdipScaleTextureTransform_t pGdipScaleTextureTransform;
static GdipTranslateTextureTransform_t pGdipTranslateTextureTransform;
static GdipCreateLineBrushFromRectI_t pGdipCreateLineBrushFromRectI;

template <typename T>
static bool LoadGdipFunc(T& fn, const char* name) {
    fn = reinterpret_cast<T>(GetProcAddress(g_hGdiplus, name));
    return fn != nullptr;
}

static void InitGdiplus() {
    g_hGdiplus = LoadLibraryW(L"gdiplus.dll");
    if (!g_hGdiplus) return;

    bool ok =
        LoadGdipFunc(pGdiplusStartup, "GdiplusStartup") &&
        LoadGdipFunc(pGdiplusShutdown, "GdiplusShutdown") &&
        LoadGdipFunc(pGdipCreateFromHDC, "GdipCreateFromHDC") &&
        LoadGdipFunc(pGdipDeleteGraphics, "GdipDeleteGraphics") &&
        LoadGdipFunc(pGdipSetSmoothingMode, "GdipSetSmoothingMode") &&
        LoadGdipFunc(pGdipSetInterpolationMode, "GdipSetInterpolationMode") &&
        LoadGdipFunc(pGdipCreateSolidFill, "GdipCreateSolidFill") &&
        LoadGdipFunc(pGdipDeleteBrush, "GdipDeleteBrush") &&
        LoadGdipFunc(pGdipCreatePath, "GdipCreatePath") &&
        LoadGdipFunc(pGdipDeletePath, "GdipDeletePath") &&
        LoadGdipFunc(pGdipAddPathArc, "GdipAddPathArc") &&
        LoadGdipFunc(pGdipClosePathFigure, "GdipClosePathFigure") &&
        LoadGdipFunc(pGdipFillPath, "GdipFillPath") &&
        LoadGdipFunc(pGdipDrawPath, "GdipDrawPath") &&
        LoadGdipFunc(pGdipCreatePen1, "GdipCreatePen1") &&
        LoadGdipFunc(pGdipCreatePen2, "GdipCreatePen2") &&
        LoadGdipFunc(pGdipDeletePen, "GdipDeletePen") &&
        LoadGdipFunc(pGdipCreateBitmapFromHBITMAP, "GdipCreateBitmapFromHBITMAP") &&
        LoadGdipFunc(pGdipDisposeImage, "GdipDisposeImage") &&
        LoadGdipFunc(pGdipCreateTexture, "GdipCreateTexture") &&
        LoadGdipFunc(pGdipScaleTextureTransform, "GdipScaleTextureTransform") &&
        LoadGdipFunc(pGdipTranslateTextureTransform, "GdipTranslateTextureTransform") &&
        LoadGdipFunc(pGdipCreateLineBrushFromRectI, "GdipCreateLineBrushFromRectI");
    if (!ok) {
        FreeLibrary(g_hGdiplus);
        g_hGdiplus = nullptr;
        return;
    }

    GpStartupInput in = {};
    in.GdiplusVersion = 1;
    if (pGdiplusStartup(&g_gdipToken, &in, nullptr) != 0) {
        FreeLibrary(g_hGdiplus);
        g_hGdiplus = nullptr;
        return;
    }
    g_gdipReady = true;
}

static void UninitGdiplus() {
    if (g_gdipReady && pGdiplusShutdown) {
        pGdiplusShutdown(g_gdipToken);
    }
    g_gdipReady = false;
    if (g_hGdiplus) {
        FreeLibrary(g_hGdiplus);
        g_hGdiplus = nullptr;
    }
}

static UINT32 MakeArgb(int a, COLORREF c) {
    a = Clamp(a, 0, 255);
    return (static_cast<UINT32>(a) << 24) |
           (static_cast<UINT32>(GetRValue(c)) << 16) |
           (static_cast<UINT32>(GetGValue(c)) << 8) |
           static_cast<UINT32>(GetBValue(c));
}

// Builds a rounded-rect path. Caller deletes it.
static void* BuildRoundPath(float x, float y, float w, float h, float r) {
    if (w <= 1.0f || h <= 1.0f) return nullptr;
    if (r > w / 2) r = w / 2;
    if (r > h / 2) r = h / 2;
    if (r < 0.5f) r = 0.5f;
    float d = r * 2.0f;

    void* path = nullptr;
    if (pGdipCreatePath(0, &path) != 0 || !path) return nullptr;

    pGdipAddPathArc(path, x, y, d, d, 180.0f, 90.0f);
    pGdipAddPathArc(path, x + w - d, y, d, d, 270.0f, 90.0f);
    pGdipAddPathArc(path, x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    pGdipAddPathArc(path, x, y + h - d, d, d, 90.0f, 90.0f);
    pGdipClosePathFigure(path);
    return path;
}

static void FillPathSolid(void* g, void* path, UINT32 argb) {
    void* brush = nullptr;
    if (pGdipCreateSolidFill(argb, &brush) == 0 && brush) {
        pGdipFillPath(g, brush, path);
        pGdipDeleteBrush(brush);
    }
}

// Vertical gradient fill (top color -> bottom color) over the given bounds.
static void FillPathVGradient(void* g, void* path, int x, int y, int w, int h,
                              UINT32 top, UINT32 bottom) {
    if (w <= 0 || h <= 0) return;
    GpRectI rect = {x, y, w, h};
    void* brush = nullptr;
    // LinearGradientModeVertical = 1, WrapModeTileFlipXY = 3
    if (pGdipCreateLineBrushFromRectI(&rect, top, bottom, 1, 3, &brush) == 0 &&
        brush) {
        pGdipFillPath(g, brush, path);
        pGdipDeleteBrush(brush);
    }
}

static void StrokePath(void* g, void* path, UINT32 argb, float width) {
    void* pen = nullptr;
    // UnitPixel = 2
    if (pGdipCreatePen1(argb, width, 2, &pen) == 0 && pen) {
        pGdipDrawPath(g, pen, path);
        pGdipDeletePen(pen);
    }
}

// Outline with a vertical gradient (a rim light that fades downward).
static void StrokePathVGradient(void* g, void* path, int x, int y, int w,
                                int h, UINT32 top, UINT32 bottom,
                                float width) {
    if (w <= 0 || h <= 0) return;
    GpRectI rect = {x, y, w, h};
    void* brush = nullptr;
    if (pGdipCreateLineBrushFromRectI(&rect, top, bottom, 1, 3, &brush) == 0 &&
        brush) {
        void* pen = nullptr;
        if (pGdipCreatePen2(brush, width, 2, &pen) == 0 && pen) {
            pGdipDrawPath(g, pen, path);
            pGdipDeletePen(pen);
        }
        pGdipDeleteBrush(brush);
    }
}

// Blurred copy of what is behind the tile: shrink the region, then let the
// texture brush scale it back up smoothly.
static void FillBlurredBackdrop(HDC hdc, void* g, void* path, const RECT& rc,
                                int blur) {
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    int sw = w / blur;
    int sh = h / blur;
    if (sw < 1) sw = 1;
    if (sh < 1) sh = 1;

    HDC sdc = CreateCompatibleDC(hdc);
    HBITMAP sbm = sdc ? CreateCompatibleBitmap(hdc, sw, sh) : nullptr;
    void* gdipBmp = nullptr;
    void* tex = nullptr;

    if (sdc && sbm) {
        HGDIOBJ old = SelectObject(sdc, sbm);
        SetStretchBltMode(sdc, HALFTONE);
        SetBrushOrgEx(sdc, 0, 0, nullptr);
        StretchBlt(sdc, 0, 0, sw, sh, hdc, rc.left, rc.top, w, h, SRCCOPY);
        SelectObject(sdc, old);

        if (pGdipCreateBitmapFromHBITMAP(sbm, nullptr, &gdipBmp) == 0 &&
            gdipBmp && pGdipCreateTexture(gdipBmp, 3, &tex) == 0 && tex) {
            pGdipScaleTextureTransform(tex, static_cast<float>(w) / sw,
                                       static_cast<float>(h) / sh, 1);
            pGdipTranslateTextureTransform(tex, static_cast<float>(rc.left),
                                           static_cast<float>(rc.top), 1);
            pGdipFillPath(g, tex, path);
        }
    }
    if (tex) pGdipDeleteBrush(tex);
    if (gdipBmp) pGdipDisposeImage(gdipBmp);
    if (sbm) DeleteObject(sbm);
    if (sdc) DeleteDC(sdc);
}

// ---------------------------------------------------------------- tile styles

// Beige glass: solid #EBE6DB merged with the light glass effect.
static void PaintBeigeGlass(void* g, void* outer, const RECT& rc, float fx,
                            float fy, float fw, float fh, float fr,
                            const Settings& s) {
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;

    // Beige tint.
    FillPathSolid(g, outer, MakeArgb(s.opacity, s.color));

    // Soft light gradient (brighter at the top).
    FillPathVGradient(g, outer, rc.left, rc.top, w, h,
                      MakeArgb(80, RGB(255, 255, 255)),
                      MakeArgb(8, RGB(255, 255, 255)));

    // Glossy specular highlight on the upper half.
    {
        float inset = 2.0f;
        float hh = fh * 0.48f;
        void* spec = BuildRoundPath(fx + inset, fy + inset, fw - inset * 2, hh,
                                    fr > inset ? fr - inset : 0.5f);
        if (spec) {
            FillPathVGradient(g, spec, rc.left + 2, rc.top + 2, w - 4,
                              static_cast<int>(hh),
                              MakeArgb(105, RGB(255, 255, 255)),
                              MakeArgb(0, RGB(255, 255, 255)));
            pGdipDeletePath(spec);
        }
    }

    // Bottom inner glow.
    {
        float gh = fh * 0.35f;
        void* glow = BuildRoundPath(fx + 1.5f, fy + fh - gh - 1.5f, fw - 3.0f,
                                    gh, fr > 1.5f ? fr - 1.5f : 0.5f);
        if (glow) {
            FillPathVGradient(g, glow, rc.left + 1,
                              static_cast<int>(fy + fh - gh - 1.5f), w - 3,
                              static_cast<int>(gh),
                              MakeArgb(0, RGB(255, 255, 255)),
                              MakeArgb(45, RGB(255, 255, 255)));
            pGdipDeletePath(glow);
        }
    }

    // Bright inner rim + faint dark outer edge.
    {
        void* rim = BuildRoundPath(fx + 0.75f, fy + 0.75f, fw - 1.5f,
                                   fh - 1.5f, fr > 0.75f ? fr - 0.75f : 0.5f);
        if (rim) {
            StrokePath(g, rim, MakeArgb(170, RGB(255, 255, 255)), 1.5f);
            pGdipDeletePath(rim);
        }
        void* edge = BuildRoundPath(fx + 0.25f, fy + 0.25f, fw - 0.5f,
                                    fh - 0.5f, fr);
        if (edge) {
            StrokePath(g, edge, MakeArgb(55, RGB(0, 0, 0)), 1.0f);
            pGdipDeletePath(edge);
        }
    }
}

static void PaintDarkGlass(void* g, void* outer, const RECT& rc, float fx,
                           float fy, float fw, float fh, float fr,
                           const Settings& s) {
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;

    // Smoky dark tint.
    FillPathSolid(g, outer, MakeArgb(s.darkOpacity, s.darkTint));

    // Depth shading: faint light at the top fading into deeper shadow.
    FillPathVGradient(g, outer, rc.left, rc.top, w, h,
                      MakeArgb(46, RGB(255, 255, 255)),
                      MakeArgb(70, RGB(0, 0, 0)));

    // Soft specular highlight on the upper part (subtle, cool white).
    {
        float inset = 2.5f;
        float hh = fh * 0.42f;
        void* spec = BuildRoundPath(fx + inset, fy + inset, fw - inset * 2, hh,
                                    fr > inset ? fr - inset : 0.5f);
        if (spec) {
            FillPathVGradient(g, spec, rc.left + 2, rc.top + 2, w - 4,
                              static_cast<int>(hh),
                              MakeArgb(58, RGB(215, 225, 255)),
                              MakeArgb(0, RGB(215, 225, 255)));
            pGdipDeletePath(spec);
        }
    }

    // Cool blue glow near the bottom edge.
    {
        float gh = fh * 0.40f;
        void* glow = BuildRoundPath(fx + 1.5f, fy + fh - gh - 1.5f, fw - 3.0f,
                                    gh, fr > 1.5f ? fr - 1.5f : 0.5f);
        if (glow) {
            FillPathVGradient(g, glow, rc.left + 1,
                              static_cast<int>(fy + fh - gh - 1.5f), w - 3,
                              static_cast<int>(gh),
                              MakeArgb(0, RGB(120, 150, 255)),
                              MakeArgb(46, RGB(120, 150, 255)));
            pGdipDeletePath(glow);
        }
    }

    // Rim light: bright at the top, fading toward the bottom.
    {
        void* rim = BuildRoundPath(fx + 0.75f, fy + 0.75f, fw - 1.5f,
                                   fh - 1.5f, fr > 0.75f ? fr - 0.75f : 0.5f);
        if (rim) {
            StrokePathVGradient(g, rim, rc.left, rc.top, w, h,
                                MakeArgb(165, RGB(255, 255, 255)),
                                MakeArgb(28, RGB(255, 255, 255)), 1.4f);
            pGdipDeletePath(rim);
        }
        void* edge = BuildRoundPath(fx + 0.25f, fy + 0.25f, fw - 0.5f,
                                    fh - 0.5f, fr);
        if (edge) {
            StrokePath(g, edge, MakeArgb(120, RGB(0, 0, 0)), 1.0f);
            pGdipDeletePath(edge);
        }
    }
}

// Draws the selected tile style. Returns false if GDI+ is unavailable.
static bool DrawTile(HDC hdc, const RECT& rc, int radius, const Settings& s) {
    if (!g_gdipReady || !hdc) return false;

    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 4 || h <= 4) return false;

    void* g = nullptr;
    if (pGdipCreateFromHDC(hdc, &g) != 0 || !g) return false;

    pGdipSetSmoothingMode(g, 4);      // anti-alias
    pGdipSetInterpolationMode(g, 6);  // high quality bilinear

    float fx = static_cast<float>(rc.left);
    float fy = static_cast<float>(rc.top);
    float fw = static_cast<float>(w);
    float fh = static_cast<float>(h);
    float fr = static_cast<float>(radius);

    void* outer = BuildRoundPath(fx, fy, fw, fh, fr);
    if (!outer) {
        pGdipDeleteGraphics(g);
        return false;
    }

    FillBlurredBackdrop(hdc, g, outer, rc, s.blur);
    if (s.style == STYLE_DARK) {
        PaintDarkGlass(g, outer, rc, fx, fy, fw, fh, fr, s);
    } else {
        PaintBeigeGlass(g, outer, rc, fx, fy, fw, fh, fr, s);
    }

    pGdipDeletePath(outer);
    pGdipDeleteGraphics(g);
    return true;
}

// ---------------------------------------------------------------- helpers

static bool IsWindowOfClass(HWND hWnd, PCWSTR className) {
    if (!hWnd) return false;
    WCHAR buf[64];
    int len = GetClassNameW(hWnd, buf, ARRAYSIZE(buf));
    return len > 0 && _wcsicmp(buf, className) == 0;
}

// True only for the Desktop's SHELLDLL_DefView (parent is Progman or WorkerW).
static bool IsDesktopDefView(HWND hDefView) {
    if (!hDefView || !IsWindow(hDefView)) return false;
    if (!IsWindowOfClass(hDefView, L"SHELLDLL_DefView")) return false;
    HWND parent = GetParent(hDefView);
    if (!parent) return false;
    return IsWindowOfClass(parent, L"Progman") ||
           IsWindowOfClass(parent, L"WorkerW");
}

static std::mutex g_subclassedMutex;
static std::set<HWND> g_subclassed;

static void FillTile(HDC hdc, const RECT& rc, int radius, const Settings& s) {
    if (DrawTile(hdc, rc, radius, s)) return;

    // Fallback without GDI+: plain solid rounded rect.
    COLORREF color = (s.style == STYLE_DARK) ? s.darkTint : s.color;
    HBRUSH brush = CreateSolidBrush(color);
    if (!brush) return;
    if (radius > 0) {
        int saved = SaveDC(hdc);
        if (saved) {
            SelectObject(hdc, brush);
            SelectObject(hdc, GetStockObject(NULL_PEN));
            RoundRect(hdc, rc.left, rc.top, rc.right + 1, rc.bottom + 1,
                      radius * 2, radius * 2);
            RestoreDC(hdc, saved);
        }
    } else {
        FillRect(hdc, &rc, brush);
    }
    DeleteObject(brush);
}

static void InvalidateDesktopListView(HWND hDefView) {
    if (!hDefView || !IsWindow(hDefView)) return;
    HWND hList = FindWindowExW(hDefView, nullptr, L"SysListView32", nullptr);
    if (hList) {
        InvalidateRect(hList, nullptr, TRUE);
    }
}

// Actual icon size used by the desktop ListView (e.g. 48 at 100% scaling).
static bool GetListIconSize(HWND hList, int* cx, int* cy) {
    HIMAGELIST himl = ListView_GetImageList(hList, LVSIL_NORMAL);
    if (!himl) return false;
    int w = 0, h = 0;
    if (!ImageList_GetIconSize(himl, &w, &h) || w <= 0 || h <= 0) return false;
    *cx = w;
    *cy = h;
    return true;
}

// ---------------------------------------------------------------- subclass

static LRESULT CALLBACK DefViewSubclassProc(HWND hWnd,
                                            UINT uMsg,
                                            WPARAM wParam,
                                            LPARAM lParam,
                                            DWORD_PTR dwRefData) {
    if (uMsg == WM_NCDESTROY) {
        {
            std::lock_guard<std::mutex> lock(g_subclassedMutex);
            g_subclassed.erase(hWnd);
        }
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd,
                                                         DefViewSubclassProc);
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    if (uMsg == WM_NOTIFY && lParam) {
        NMHDR* hdr = reinterpret_cast<NMHDR*>(lParam);
        if (hdr->code == NM_CUSTOMDRAW && hdr->hwndFrom &&
            IsWindowOfClass(hdr->hwndFrom, L"SysListView32")) {
            NMLVCUSTOMDRAW* cd = reinterpret_cast<NMLVCUSTOMDRAW*>(lParam);

            if (cd->nmcd.dwDrawStage == CDDS_PREPAINT) {
                LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
                // Make sure we get per-item notifications.
                if (!(res & CDRF_SKIPDEFAULT)) {
                    res |= CDRF_NOTIFYITEMDRAW;
                }
                return res;
            }

            if (cd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
                LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);

                HDC hdc = cd->nmcd.hdc;
                HWND hList = hdr->hwndFrom;
                if (hdc && hList) {
                    RECT rcIcon = {};
                    if (ListView_GetItemRect(
                            hList, static_cast<int>(cd->nmcd.dwItemSpec),
                            &rcIcon, LVIR_ICON)) {
                        Settings s = GetSettings();

                        int w = rcIcon.right - rcIcon.left;
                        int h = rcIcon.bottom - rcIcon.top;
                        if (w > 0 && h > 0) {
                            int iw = 0, ih = 0;
                            if (!GetListIconSize(hList, &iw, &ih)) {
                                iw = ih = (w < h ? w : h);
                            }
                            int side = (iw > ih ? iw : ih) + s.padding * 2;

                            int cx = rcIcon.left + w / 2;
                            int cy = rcIcon.top + h / 2;

                            RECT tile;
                            tile.left = cx - side / 2;
                            tile.top = cy - side / 2;
                            tile.right = tile.left + side;
                            tile.bottom = tile.top + side;

                            int radius = s.cornerRadius;
                            if (radius > side / 2) radius = side / 2;

                            // Drawn before the shell draws the icon on top.
                            FillTile(hdc, tile, radius, s);
                        }
                    }
                }
                return res;
            }
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

static void SubclassDesktopDefView(HWND hDefView) {
    if (!IsDesktopDefView(hDefView)) return;

    {
        std::lock_guard<std::mutex> lock(g_subclassedMutex);
        if (g_subclassed.count(hDefView)) return;
    }

    if (WindhawkUtils::SetWindowSubclassFromAnyThread(
            hDefView, DefViewSubclassProc, 0)) {
        {
            std::lock_guard<std::mutex> lock(g_subclassedMutex);
            g_subclassed.insert(hDefView);
        }
        InvalidateDesktopListView(hDefView);
    }
}

// ---------------------------------------------------------------- discovery

static BOOL CALLBACK EnumWorkerWProc(HWND hWnd, LPARAM) {
    if (IsWindowOfClass(hWnd, L"WorkerW")) {
        HWND defView =
            FindWindowExW(hWnd, nullptr, L"SHELLDLL_DefView", nullptr);
        if (defView) SubclassDesktopDefView(defView);
    }
    return TRUE;
}

static void FindAndSubclassExistingDesktop() {
    HWND progman = FindWindowW(L"Progman", nullptr);
    if (progman) {
        HWND defView =
            FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr);
        if (defView) SubclassDesktopDefView(defView);
    }
    EnumWindows(EnumWorkerWProc, 0);
}

// The desktop's DefView can be re-created; catch the new SysListView32 and
// subclass its parent (validated as the desktop DefView inside).
using CreateWindowExW_t = decltype(&CreateWindowExW);
static CreateWindowExW_t CreateWindowExW_Original;

static HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle,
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
    if (hWnd && hWndParent && IsWindowOfClass(hWnd, L"SysListView32")) {
        SubclassDesktopDefView(hWndParent);
    }
    return hWnd;
}

// ---------------------------------------------------------------- lifecycle

BOOL Wh_ModInit() {
    LoadSettings();
    InitGdiplus();

    if (!Wh_SetFunctionHook((void*)CreateWindowExW,
                            (void*)CreateWindowExW_Hook,
                            (void**)&CreateWindowExW_Original)) {
        Wh_Log(L"Failed to hook CreateWindowExW");
        UninitGdiplus();
        return FALSE;
    }

    FindAndSubclassExistingDesktop();
    return TRUE;
}

void Wh_ModAfterInit() {
    FindAndSubclassExistingDesktop();
}

void Wh_ModSettingsChanged() {
    LoadSettings();

    std::set<HWND> copy;
    {
        std::lock_guard<std::mutex> lock(g_subclassedMutex);
        copy = g_subclassed;
    }
    for (HWND h : copy) {
        InvalidateDesktopListView(h);
    }
}

void Wh_ModUninit() {
    std::set<HWND> copy;
    {
        std::lock_guard<std::mutex> lock(g_subclassedMutex);
        copy.swap(g_subclassed);
    }
    for (HWND h : copy) {
        if (IsWindow(h)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(
                h, DefViewSubclassProc);
            InvalidateDesktopListView(h);
        }
    }
    UninitGdiplus();
}
