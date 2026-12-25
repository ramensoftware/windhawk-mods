// ==WindhawkMod==
// @id              lazarus-desktop-widgets
// @name            Lazarus Desktop Widgets
// @description     Wallpaper-blurred glass desktop widgets
// @version         3.5.9
// @author          Lazarus
// @github          https://github.com/aimanalfarizy21-sketch
// @include         explorer.exe
// @compilerOptions -lgdiplus -lgdi32 -luser32 -lshell32 -lole32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Lazarus Desktop Widgets

A customizable desktop widget collection for Windows with a wallpaper-blurred glass-style appearance.

## Features

- Desktop clock and calendar.
- Device and system information, including CPU, memory, and battery widgets.
- Photo widgets that can display images from user-selected locations.
- Media information and rotating quotes widgets.
- Adjustable widget scale, opacity, position, and appearance through Windhawk settings.

## Installation

1. Install Windhawk.
2. Open this mod in Windhawk and install or compile it.
3. Open the mod settings to enable, position, and customize the widgets.
4. Set any optional file or folder paths in the settings to locations that exist on your computer.

The mod targets `explorer.exe`.
*/
// ==/WindhawkModReadme==

// Credit: Lazarus
// Project: Lazarus Desktop Widgets


// ==WindhawkModSettings==
/*
- scale: 100
  $name: Global widget scale (%)
- opacity: 65
  $name: Wallpaper opacity (0–255; kecil = lebih tembus pandang)
- darken: 65
  $name: Widget background darkness (0–255; 0 = tanpa lapisan gelap)
- hoverLift: 5
  $name: Hover zoom strength (0-20; animasi halus)
- offsetX: 0
  $name: Move all widgets right
- offsetY: 0
  $name: Move all widgets down
- device:
  - enabled: true
    $name: Show device information
  - x: 272
    $name: X position
  - y: 272
    $name: Y position
  - scale: 100
    $name: Scale (%)
  $name: Device dashboard
- clock:
  - enabled: true
    $name: Show clock
  - x: 272
    $name: X position
  - y: 0
    $name: Y position
  - scale: 100
    $name: Scale (%)
  $name: Clock
- calendar:
  - enabled: true
    $name: Show calendar
  - x: 540
    $name: X position
  - y: 0
    $name: Y position
  - scale: 100
    $name: Scale (%)
  $name: Calendar
- stats:
  - enabled: true
    $name: Show CPU and RAM
  - x: 180
    $name: X position
  - y: 88
    $name: Y position
  - scale: 100
    $name: Scale (%)
  $name: CPU dan RAM
- battery:
  - enabled: true
    $name: Show battery
  - x: 0
    $name: X position
  - y: 184
    $name: Y position
  - scale: 100
    $name: Scale (%)
  $name: Battery
- photo1:
  - enabled: true
    $name: Show photo
  - x: 0
    $name: X position
  - y: 0
    $name: Y position
  - scale: 100
    $name: Scale (%)
  - path: C:\Users\USER\Walpaper Dekstop
    $name: Photo folder or file (random from folder)
  $name: Large photo
- photo2:
  - enabled: true
    $name: Show photo
  - x: 180
    $name: X position
  - y: 0
    $name: Y position
  - scale: 100
    $name: Scale (%)
  - path: C:\Users\USER\Walpaper Dekstop
    $name: Photo folder or file (random from folder)
  $name: Small photo
- photo3:
  - enabled: true
    $name: Show photo
  - x: 272
    $name: X position
  - y: 184
    $name: Y position
  - scale: 100
    $name: Scale (%)
  - path: C:\Users\USER\Walpaper Dekstop
    $name: Photo folder or file (random from folder)
  $name: Horizontal photo 1
- photo4:
  - enabled: true
    $name: Show photo
  - x: 448
    $name: X position
  - y: 184
    $name: Y position
  - scale: 100
    $name: Scale (%)
  - path: C:\Users\USER\Walpaper Dekstop
    $name: Photo folder or file (random from folder)
  $name: Middle small photo
- photo5:
  - enabled: true
    $name: Show photo
  - x: 540
    $name: X position
  - y: 184
    $name: Y position
  - scale: 100
    $name: Scale (%)
  - path: C:\Users\USER\Walpaper Dekstop
    $name: Photo folder or file (random from folder)
  $name: Right small photo
- photo6:
  - enabled: true
    $name: Show photo
  - x: 632
    $name: X position
  - y: 360
    $name: Y position
  - scale: 100
    $name: Scale (%)
  - path: C:\Users\USER\Walpaper Dekstop
    $name: Photo folder or file (random from folder)
  $name: Small media photo
- photo7:
  - enabled: true
    $name: Show photo
  - x: 448
    $name: X position
  - y: 272
    $name: Y position
  - scale: 100
    $name: Scale (%)
  - path: C:\Users\USER\Walpaper Dekstop
    $name: Photo folder or file (random from folder)
  $name: Horizontal photo 4
- media:
  - enabled: true
    $name: Show active media
  - x: 272
    $name: X position
  - y: 360
    $name: Y position
  - scale: 100
    $name: Scale (%)
  $name: Now playing
- customText:
  - enabled: false
    $name: Show custom text card
  - scale: 100
    $name: Scale (%)
  - text: ""
    $name: Custom text content
  $name: Custom text card
- laptopModel: ""
  $name: Device name
- gpuLabel: ""
  $name: GPU label
- quotesPath: 'Q:\Windhawk\quotes.txt'
  $name: Quotes file path
- quotes:
  - enabled: true
    $name: Show quotes
  - x: 272
    $name: X position
  - y: 416
    $name: Y position
  - scale: 100
    $name: Scale (%)
  $name: English quotes
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <string>
#include <algorithm>
#include <cwchar>
#include <cmath>
#include <vector>
#include <random>
#include <cwctype>

using namespace Gdiplus;

struct Widget {
    const wchar_t* key;
    int w, h, type;
    HWND hwnd;
    Image* image;
    HICON icons[4];
    std::wstring apps[4];
    int width, height;
    int x, y;
    float hover;
    float iconHover[4];
    int hotIcon;
    bool tracking;
    ULONGLONG lastHoverFrame;
    int lastZoomWidth, lastZoomHeight;
    ULONGLONG lastUpdate;
    std::wstring photoFolder, currentPhoto;
    Image* previousPhoto;
    ULONGLONG photoChanged, clickTime;
    bool photoPressed;
};

static Widget widgets[] = {
    {L"clock",     256, 172, 0},
    {L"calendar",  172, 172, 1},
    {L"stats",      80,  84, 2},
    {L"battery",   168,  76, 3},
    {L"photo1",    168, 172, 5},
    {L"photo2",     80,  76, 5},
    {L"photo3",    164,  76, 5},
    {L"photo4",     80,  76, 5},
    {L"photo5",     80,  76, 5},
    {L"photo7",     88,  76, 5},
    {L"device",    180,  76, 6},
    {L"media",     180,  76, 7},
    {L"quotes",    176,  76, 8},
    {L"customText", 168,  76, 9},
    {L"photo6",     80,  76, 5}
};

static HANDLE threadHandle = nullptr;
static HANDLE readyEvent = nullptr;
static HWND host = nullptr;
static ULONG_PTR gdipToken = 0;
static HINSTANCE instance = nullptr;
static const wchar_t* className = L"LazarusWhiteGlassWidgets";

static int globalScale = 100;
static int opacity = 65;
static int darken = 65;
static int hoverLift = 5;
static int offsetX = 0;
static int offsetY = 0;
static bool started = false;

static double cpu = 0;
static ULONGLONG oldIdle = 0;
static ULONGLONG oldKernel = 0;
static ULONGLONG oldUser = 0;

static const Color ink(255, 255, 255, 255);
static const Color muted(235, 245, 247, 255);
static const Color accent(255, 45, 125, 215);
static const Color green(255, 36, 163, 103);
static const Color purple(255, 131, 91, 205);
static const Color red(255, 215, 65, 90);
static const Color white(255, 255, 255, 255);

static const wchar_t* days[] = {
    L"Minggu", L"Senin", L"Selasa", L"Rabu",
    L"Kamis", L"Jumat", L"Sabtu"
};

static const wchar_t* months[] = {
    L"Januari", L"Februari", L"Maret", L"April",
    L"Mei", L"Juni", L"Juli", L"Agustus",
    L"September", L"Oktober", L"November", L"Desember"
};

static int clampInt(int v, int lo, int hi) {
    return (std::max)(lo, (std::min)(hi, v));
}

static std::wstring setting(const std::wstring& key) {
    PCWSTR p = Wh_GetStringSetting(key.c_str());
    std::wstring s = p ? p : L"";
    if (p) Wh_FreeStringSetting(p);
    return s;
}

static ULONGLONG ftValue(FILETIME f) {
    return (ULONGLONG(f.dwHighDateTime) << 32) |
           f.dwLowDateTime;
}

static void updateCPU() {
    FILETIME i, k, u;
    if (!GetSystemTimes(&i, &k, &u)) return;

    ULONGLONG idle = ftValue(i);
    ULONGLONG kernel = ftValue(k);
    ULONGLONG user = ftValue(u);

    if (oldKernel && kernel >= oldKernel &&
        user >= oldUser && idle >= oldIdle) {
        ULONGLONG total =
            (kernel - oldKernel) + (user - oldUser);
        ULONGLONG delta = idle - oldIdle;

        if (total && delta <= total)
            cpu = 100.0 * (1.0 - double(delta) / double(total));
    }

    oldIdle = idle;
    oldKernel = kernel;
    oldUser = user;
}

static void rounded(GraphicsPath& p, float x, float y,
                    float w, float h, float r) {
    float d = r * 2.0f;
    p.AddArc(x, y, d, d, 180.0f, 90.0f);
    p.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    p.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    p.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    p.CloseFigure();
}

static void textAt(Graphics& g, const std::wstring& s,
                   float x, float y, float w, float h,
                   float size, Color color,
                   bool bold = false, bool center = false) {
    Font f(L"Times New Roman", size,
           bold ? FontStyleBold : FontStyleRegular, UnitPixel);
    SolidBrush b(color);
    StringFormat fmt;
    fmt.SetAlignment(center ? StringAlignmentCenter
                            : StringAlignmentNear);
    fmt.SetLineAlignment(StringAlignmentCenter);
    fmt.SetTrimming(StringTrimmingEllipsisCharacter);

    g.DrawString(s.c_str(), -1, &f,
                 RectF(x, y, w, h), &fmt, &b);
}

// Single-line justified text. Long strings use the normal wrapped/ellipsis renderer.
static void justifiedText(Graphics& g, const std::wstring& s,
                          float x, float y, float w, float h, float size,
                          Color color, bool bold = false) {
    Font f(L"Times New Roman", size, bold ? FontStyleBold : FontStyleRegular, UnitPixel);
    StringFormat measure(StringFormat::GenericTypographic());
    measure.SetFormatFlags(measure.GetFormatFlags() | StringFormatFlagsMeasureTrailingSpaces);
    std::vector<std::wstring> words;
    size_t i = 0;
    while (i < s.size()) {
        while (i < s.size() && s[i] == L' ') ++i;
        size_t start = i;
        while (i < s.size() && s[i] != L' ') ++i;
        if (i > start) words.push_back(s.substr(start, i-start));
    }
    std::vector<float> widths;
    float total = 0;
    for (const auto& word : words) {
        RectF bounds;
        g.MeasureString(word.c_str(), -1, &f, PointF(0, 0), &measure, &bounds);
        widths.push_back(bounds.Width); total += bounds.Width;
    }
    RectF spaceBounds;
    g.MeasureString(L" ", -1, &f, PointF(0, 0), &measure, &spaceBounds);
    float space = spaceBounds.Width;
    if (words.size() < 2 || total + space * float(words.size()-1) > w) {
        textAt(g, s, x, y, w, h, size, color, bold); return;
    }
    float gap = (w-total)/float(words.size()-1);
    SolidBrush brush(color);
    measure.SetLineAlignment(StringAlignmentCenter);
    for (size_t n=0; n<words.size(); ++n) {
        g.DrawString(words[n].c_str(), -1, &f, RectF(x,y,widths[n]+2,h), &measure, &brush);
        x += widths[n]+gap;
    }
}

// Wallpaper-only glass: a downsampled wallpaper, never a screen capture.
// Primary monitor only; supports the usual Fill, Fit, Stretch and Center modes.
static Bitmap* blurredWallpaper = nullptr;
static int wallW = 0, wallH = 0;
static std::wstring wallKey;
static ULONGLONG lastWallCheck = 0;

// Windows can reuse the same wallpaper filename during a slideshow.
// Include the file modification time, positioning and screen size in the key.
static std::wstring wallpaperKey() {
    wchar_t path[32768] = {};
    if (!SystemParametersInfoW(SPI_GETDESKWALLPAPER, 32768, path, 0) || !path[0])
        return L"";
    WIN32_FILE_ATTRIBUTE_DATA data = {};
    ULONGLONG stamp = 0;
    if (GetFileAttributesExW(path, GetFileExInfoStandard, &data))
        stamp = (ULONGLONG(data.ftLastWriteTime.dwHighDateTime) << 32) |
                 data.ftLastWriteTime.dwLowDateTime;
    wchar_t style[32] = {}, tile[32] = {};
    DWORD size = sizeof(style);
    RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Desktop", L"WallpaperStyle", RRF_RT_REG_SZ, nullptr, style, &size);
    size = sizeof(tile);
    RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Desktop", L"TileWallpaper", RRF_RT_REG_SZ, nullptr, tile, &size);
    return std::wstring(path) + L"|" + std::to_wstring(stamp) + L"|" + style + L"|" + tile + L"|" +
        std::to_wstring(GetSystemMetrics(SM_CXSCREEN)) + L"x" + std::to_wstring(GetSystemMetrics(SM_CYSCREEN));
}


static void loadWallpaper() {
    delete blurredWallpaper;
    blurredWallpaper = nullptr;
    wallW = GetSystemMetrics(SM_CXSCREEN);
    wallH = GetSystemMetrics(SM_CYSCREEN);
    if (wallW <= 0 || wallH <= 0) return;
    wchar_t path[32768] = {};
    if (!SystemParametersInfoW(SPI_GETDESKWALLPAPER, 32768, path, 0) || !path[0]) return;
    Image image(path);
    if (image.GetLastStatus() != Ok) return;
    float iw = float(image.GetWidth()), ih = float(image.GetHeight());
    if (iw <= 0 || ih <= 0) return;
    // Read Windows wallpaper positioning from the current user's desktop settings.
    wchar_t style[32] = {}, tile[32] = {};
    DWORD size = sizeof(style);
    RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Desktop", L"WallpaperStyle", RRF_RT_REG_SZ, nullptr, style, &size);
    size = sizeof(tile);
    RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Desktop", L"TileWallpaper", RRF_RT_REG_SZ, nullptr, tile, &size);
    int mode = _wtoi(style);
    float w = float(wallW), h = float(wallH), x = 0, y = 0;
    if (mode == 6 || mode == 10 || mode == 22) {
        float scale = mode == 6 ? (std::min)(w / iw, h / ih) : (std::max)(w / iw, h / ih);
        w = iw * scale; h = ih * scale;
        x = (wallW - w) / 2; y = (wallH - h) / 2;
    } else if (mode != 6 && mode != 10 && mode != 22 && mode != 2 && mode != 0) {
        // Stretch is the default for unrecognized modes.
    } else if (mode == 0) {
        w = iw; h = ih; x = (wallW - w) / 2; y = (wallH - h) / 2;
    }
    // Render to a small texture; bilinear enlargement gives a soft blur.
    int sw = (std::max)(1, wallW / 24), sh = (std::max)(1, wallH / 24);
    Bitmap* bmp = new Bitmap(sw, sh, PixelFormat32bppPARGB);
    if (bmp->GetLastStatus() != Ok) { delete bmp; return; }
    {
        Graphics g(bmp);
        g.Clear(Color(0, 0, 0, 0));
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.ScaleTransform(float(sw) / wallW, float(sh) / wallH);
        if (tile[0] == L'1' && mode == 0) {
            for (float ty = 0; ty < wallH; ty += ih)
                for (float tx = 0; tx < wallW; tx += iw)
                    g.DrawImage(&image, RectF(tx, ty, iw, ih));
        } else {
            g.DrawImage(&image, RectF(x, y, w, h));
        }
    }
    blurredWallpaper = bmp;
}

static void paintWidget(Widget& a);

// Optional live appearance overrides. Source changes still require compilation.
static void refreshLiveConfig() {
    wchar_t dir[MAX_PATH] = {};
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", dir, MAX_PATH);
    if (!n || n >= MAX_PATH) return;
    std::wstring path = std::wstring(dir) + L"\\LazarusWidgets.ini";
    if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) return;
    int o = clampInt((int)GetPrivateProfileIntW(L"Glass", L"Opacity", opacity, path.c_str()), 0, 255);
    int d = clampInt((int)GetPrivateProfileIntW(L"Glass", L"Darken", darken, path.c_str()), 0, 255);
    int h = clampInt((int)GetPrivateProfileIntW(L"Glass", L"HoverLift", hoverLift, path.c_str()), 0, 20);
    if (o == opacity && d == darken && h == hoverLift) return;
    opacity = o; darken = d; hoverLift = h;
    for (auto& widget : widgets) {
        if (widget.hwnd) paintWidget(widget);
    }
}

// Called on the widget UI thread. Rebuild the cached wallpaper on change.
static void refreshWallpaper() {
    ULONGLONG now = GetTickCount64();
    if (now - lastWallCheck < 1000) return;
    lastWallCheck = now;
    refreshLiveConfig();
    std::wstring key = wallpaperKey();
    if (key == wallKey && blurredWallpaper) return;
    wallKey = key;
    loadWallpaper();
    for (auto& widget : widgets) {
        if (widget.hwnd) paintWidget(widget);
    }
}

static void panel(Graphics& g, Widget& a) {
    float w = float(a.w), h = float(a.h);
    GraphicsPath p;
    rounded(p, 1.0f, 1.0f, w - 2.0f, h - 2.0f, 13.0f);
    if (blurredWallpaper && a.hwnd && wallW > 0 && wallH > 0) {
        RECT r = {};
        if (GetWindowRect(a.hwnd, &r)) {
            GraphicsState state = g.Save();
            g.SetClip(&p);
            g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
            float sx = w / float(a.width), sy = h / float(a.height);
            // Blend the wallpaper texture with the real desktop beneath the widget.
            // No opaque black or grey layer: wallpaper hues remain visible.
            ColorMatrix matrix = {{
                {1,0,0,0,0}, {0,1,0,0,0}, {0,0,1,0,0},
                {0,0,0,clampInt(opacity, 0, 255) / 255.0f,0}, {0,0,0,0,1}
            }};
            ImageAttributes attrs;
            attrs.SetColorMatrix(&matrix, ColorMatrixFlagsDefault, ColorAdjustTypeBitmap);
            RectF dest(-r.left * sx, -r.top * sy, wallW * sx, wallH * sy);
            g.DrawImage(blurredWallpaper, dest, 0.0f, 0.0f,
                        float(blurredWallpaper->GetWidth()), float(blurredWallpaper->GetHeight()),
                        UnitPixel, &attrs);
            g.Restore(state);
        }
    }
    // Neutral translucent shade over the wallpaper blur; no outline.
    if (blurredWallpaper) {
        SolidBrush bg(Color(BYTE(clampInt(darken, 0, 255)), 0, 0, 0));
        g.FillPath(&bg, &p);
    }

}

static void ring(Graphics& g, float x, float y, float size,
                 double pct, Color c) {
    Pen base(Color(80, 110, 125, 145), 3.5f);
    Pen active(c, 3.5f);
    active.SetStartCap(LineCapRound);
    active.SetEndCap(LineCapRound);

    g.DrawEllipse(&base, x, y, size, size);
    if (pct > 0)
        g.DrawArc(&active, x, y, size, size,
                  -90.0f, float(pct * 3.6));
}

// Each photo widget accepts a folder or a file (its parent folder is used).
static std::mt19937 photoRng{std::random_device{}()};
static const ULONGLONG photoInterval = 15ULL * 60ULL * 1000ULL;

static std::wstring parentFolder(const std::wstring& path) {
    size_t pos = path.find_last_of(L"\\/");
    if (pos == std::wstring::npos) return L".";
    if (pos == 2 && path.size() > 2 && path[1] == L':') return path.substr(0, 3);
    return path.substr(0, pos);
}

static bool isImageName(const std::wstring& name) {
    size_t dot = name.find_last_of(L'.');
    if (dot == std::wstring::npos) return false;
    std::wstring ext = name.substr(dot);
    for (auto& c : ext) c = (wchar_t)towlower(c);
    return ext == L".jpg" || ext == L".jpeg" || ext == L".png" ||
           ext == L".bmp" || ext == L".gif" || ext == L".tif" || ext == L".tiff";
}

static void changePhoto(Widget& a, ULONGLONG now) {
    if (a.photoFolder.empty()) return;
    std::wstring pattern = a.photoFolder + L"\\*";
    WIN32_FIND_DATAW fd = {};
    HANDLE h = FindFirstFileW(pattern.c_str(), &fd);
    std::vector<std::wstring> files;
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && isImageName(fd.cFileName)) {
                std::wstring path = a.photoFolder + L"\\" + fd.cFileName;
                // Prefer different files across photo widgets.
                bool used = !a.currentPhoto.empty() &&
                    _wcsicmp(path.c_str(), a.currentPhoto.c_str()) == 0;
                if (!used) {
                    for (const auto& other : widgets) {
                        if (&other != &a && other.type == 5 &&
                            !other.currentPhoto.empty() &&
                            _wcsicmp(path.c_str(), other.currentPhoto.c_str()) == 0) {
                            used = true;
                            break;
                        }
                    }
                }
                if (!used) files.push_back(path);
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    std::shuffle(files.begin(), files.end(), photoRng);
    for (const auto& path : files) {
        Image* img = new Image(path.c_str());
        if (img->GetLastStatus() != Ok || !img->GetWidth() || !img->GetHeight()) {
            delete img;
            continue;
        }
        delete a.previousPhoto;
        a.previousPhoto = a.image;
        a.image = img;
        a.currentPhoto = path;
        a.photoChanged = now;
        return;
    }
}

static void drawPhotoImage(Graphics& g, Widget& a, Image* image, BYTE alpha) {
    if (!image || !alpha) return;
    float iw = float(image->GetWidth()), ih = float(image->GetHeight());
    if (iw <= 0 || ih <= 0) return;
    float ratio = (std::max)(float(a.w) / iw, float(a.h) / ih);
    float sw = float(a.w) / ratio, sh = float(a.h) / ratio;
    ImageAttributes attrs;
    ColorMatrix matrix = {{
        {1,0,0,0,0}, {0,1,0,0,0}, {0,0,1,0,0},
        {0,0,0,float(alpha)/255.0f,0}, {0,0,0,0,1}
    }};
    attrs.SetColorMatrix(&matrix);
    g.DrawImage(image, RectF(0, 0, float(a.w), float(a.h)),
                (iw-sw)/2, (ih-sh)/2, sw, sh, UnitPixel, &attrs);
}

static void photo(Graphics& g, Widget& a) {
    if (!a.image) {
        textAt(g, L"Foto", 0, 0, float(a.w), float(a.h), 15, muted, false, true);
        return;
    }
    GraphicsPath p;
    rounded(p, 1, 1, float(a.w-2), float(a.h-2), 13);
    GraphicsState state = g.Save();
    g.SetClip(&p);
    ULONGLONG elapsed = GetTickCount64() - a.photoChanged;
    if (a.previousPhoto && elapsed < 500) {
        drawPhotoImage(g, a, a.previousPhoto, 255);
        drawPhotoImage(g, a, a.image, BYTE(elapsed * 255 / 500));
    } else {
        drawPhotoImage(g, a, a.image, 255);
    }
    // Brief dark press feedback, without a border.
    if (a.clickTime && GetTickCount64() - a.clickTime < 250) {
        float t = float(GetTickCount64() - a.clickTime) / 250.0f;
        SolidBrush shade(Color(BYTE(45 * (1-t)), 0, 0, 0));
        g.FillPath(&shade, &p);
    }
    g.Restore(state);
}

static HICON loadAppIcon(const std::wstring& app) {
    if (app.empty()) return nullptr;

    std::wstring path = app;
    wchar_t resolved[MAX_PATH] = {};

    if (SearchPathW(nullptr, app.c_str(), L".exe",
                    MAX_PATH, resolved, nullptr)) {
        path = resolved;
    }

    SHFILEINFOW info = {};
    if (SHGetFileInfoW(path.c_str(), 0, &info, sizeof(info),
                       SHGFI_ICON | SHGFI_LARGEICON)) {
        return info.hIcon;
    }

    return nullptr;
}

static std::wstring appLabel(const std::wstring& app) {
    size_t pos = app.find_last_of(L"\\/");
    std::wstring s = pos == std::wstring::npos
        ? app : app.substr(pos + 1);

    size_t dot = s.find_last_of(L'.');
    if (dot != std::wstring::npos) s.resize(dot);
    return s;
}

// Integrated Desktop Minimal Clock style, fitted to the existing clock tile.
// All coordinates use the tile's 256 x 172 design space.
static void drawMinimalClock(Graphics& g, const SYSTEMTIME& t) {
    const REAL cx = 128.0f;
    const REAL timeY = 17.0f, timeH = 83.0f, gap = 10.0f;
    FontFamily family(L"Times New Roman");
    Font timeFont(&family, 65.0f, FontStyleBold, UnitPixel);
    StringFormat left, right;
    left.SetAlignment(StringAlignmentNear);
    right.SetAlignment(StringAlignmentFar);
    left.SetLineAlignment(StringAlignmentCenter);
    right.SetLineAlignment(StringAlignmentCenter);
    left.SetFormatFlags(StringFormatFlagsNoWrap);
    right.SetFormatFlags(StringFormatFlagsNoWrap);
    wchar_t hh[3] = {}, mm[3] = {};
    swprintf_s(hh, L"%02u", unsigned(t.wHour));
    swprintf_s(mm, L"%02u", unsigned(t.wMinute));
    RectF hr(5.0f, timeY, cx-gap-5.0f, timeH);
    RectF mr(cx+gap, timeY, cx-gap-5.0f, timeH);
    SolidBrush shadow(Color(55, 0, 20, 28));
    SolidBrush digits(Color(255, 255, 255, 255));
    RectF hs = hr, ms = mr;
    hs.Y += 1.5f; ms.Y += 1.5f;
    g.DrawString(hh, -1, &timeFont, hs, &right, &shadow);
    g.DrawString(mm, -1, &timeFont, ms, &left, &shadow);
    g.DrawString(hh, -1, &timeFont, hr, &right, &digits);
    g.DrawString(mm, -1, &timeFont, mr, &left, &digits);
    BYTE blink = t.wMilliseconds < 500 ? 255 : 80;
    SolidBrush glow(Color(BYTE(blink / 9), 184, 255, 94));
    SolidBrush dot(Color(blink, 184, 255, 94));
    for (REAL cy : {timeY + timeH/2 - 12.0f, timeY + timeH/2 + 12.0f}) {
        g.FillEllipse(&glow, cx-5.5f, cy-5.5f, 11.0f, 11.0f);
        g.FillEllipse(&dot, cx-2.8f, cy-2.8f, 5.6f, 5.6f);
    }
    const REAL tx=59.0f, ty=108.0f, tw=138.0f, th=2.0f;
    SolidBrush track(Color(50, 255, 255, 255));
    g.FillRectangle(&track, tx, ty, tw, th);
    REAL progress = (t.wSecond + t.wMilliseconds / 1000.0f) / 60.0f;
    REAL fill = tw * progress;
    LinearGradientBrush bar(PointF(tx, ty), PointF(tx+tw, ty),
                          Color(255, 184, 255, 94), Color(255, 61, 255, 196));
    if (fill > 0) g.FillRectangle(&bar, tx, ty, fill, th);
    SolidBrush halo(Color(45, 184, 255, 94));
    SolidBrush head(Color(255, 214, 255, 140));
    g.FillEllipse(&halo, tx+fill-4.0f, ty-3.0f, 8.0f, 8.0f);
    g.FillEllipse(&head, tx+fill-2.0f, ty-1.0f, 4.0f, 4.0f);
    wchar_t date[128] = {};
    if (!GetDateFormatEx(L"id-ID", 0, &t, L"dddd, d MMMM yyyy", date, 128, nullptr))
        swprintf_s(date, L"%ls, %d %ls %d", days[t.wDayOfWeek], t.wDay,
                   months[t.wMonth-1], t.wYear);
    Font dateFont(L"Times New Roman", 12.5f, FontStyleRegular, UnitPixel);
    StringFormat center;
    center.SetAlignment(StringAlignmentCenter);
    center.SetLineAlignment(StringAlignmentCenter);
    RectF dr(5.0f, 121.0f, 246.0f, 28.0f), ds=dr;
    ds.Y += 1.0f;
    SolidBrush dateShadow(Color(70, 0, 20, 28));
    SolidBrush dateInk(Color(235, 255, 255, 255));
    g.DrawString(date, -1, &dateFont, ds, &center, &dateShadow);
    g.DrawString(date, -1, &dateFont, dr, &center, &dateInk);
}

// Universal Windows media sessions (SMTC): chooses a currently-playing session,
// refreshes metadata/timeline, and retrieves album art using its actual image format.
// Transport buttons send standard Windows media-key events to the active session.
static CRITICAL_SECTION mediaLock;
static HANDLE mediaThread = nullptr, mediaStop = nullptr;
static std::wstring mediaTitle, mediaArtist;
static double mediaPosition = 0.0, mediaDuration = 0.0;
static bool mediaPlaying = false;
static ULONGLONG mediaSampleTick = 0;
static std::wstring mediaCoverPath = L"";
static void setMedia(const std::wstring& title, const std::wstring& artist,
                     double pos, double duration, bool playing, const std::wstring& coverPath) {
    EnterCriticalSection(&mediaLock);
    mediaTitle = title; mediaArtist = artist;
    mediaPosition = pos; mediaDuration = duration; mediaPlaying = playing; mediaSampleTick = GetTickCount64();
    if (!coverPath.empty()) mediaCoverPath = coverPath;
    LeaveCriticalSection(&mediaLock);
}
static DWORD WINAPI mediaWorker(void*) {
    // WinRT asynchronous operations are awaited using the .NET bridge.
    const wchar_t* script = LR"PS(
$ErrorActionPreference='Stop'
[Console]::OutputEncoding = New-Object System.Text.UTF8Encoding($false)
try {
 Add-Type -AssemblyName System.Runtime.WindowsRuntime
 $null=[Windows.Media.Control.GlobalSystemMediaTransportControlsSessionManager,Windows.Media.Control,ContentType=WindowsRuntime]
 $null=[Windows.Media.Control.GlobalSystemMediaTransportControlsSessionMediaProperties,Windows.Media.Control,ContentType=WindowsRuntime]
 $null=[Windows.Media.Control.GlobalSystemMediaTransportControlsSessionPlaybackInfo,Windows.Media.Control,ContentType=WindowsRuntime]
 $null=[Windows.Media.Control.GlobalSystemMediaTransportControlsSessionTimelineProperties,Windows.Media.Control,ContentType=WindowsRuntime]
 $null=[Windows.Storage.Streams.DataReader,Windows.Storage.Streams,ContentType=WindowsRuntime]
 $asTask=([System.WindowsRuntimeSystemExtensions].GetMethods() | Where-Object { $_.Name -eq 'AsTask' -and $_.GetParameters().Count -eq 1 -and $_.GetParameters()[0].ParameterType.Name -eq 'IAsyncOperation`1' })[0]
 function Await($op,$type) {
  $task=$asTask.MakeGenericMethod($type).Invoke($null,@($op))
  $task.Wait(); $task.Result
 }
 $manager=Await ([Windows.Media.Control.GlobalSystemMediaTransportControlsSessionManager]::RequestAsync()) ([Windows.Media.Control.GlobalSystemMediaTransportControlsSessionManager])
 while($true) {
  try {
   $session=$null; $sessions=$manager.GetSessions()
   # Prefer a session currently playing; otherwise use the manager's current session.
   foreach($candidate in $sessions) { try { if($candidate.GetPlaybackInfo().PlaybackStatus.ToString() -eq 'Playing') { $session=$candidate; break } } catch {} }
   if($null -eq $session) { $session=$manager.GetCurrentSession() }
   $title=''; $artist=''; $pos=0.0; $dur=0.0; $playing=0; $coverPath=''
   if($null -ne $session) {
    $props=Await ($session.TryGetMediaPropertiesAsync()) ([Windows.Media.Control.GlobalSystemMediaTransportControlsSessionMediaProperties])
    if($null -ne $props) {
     $title=[string]$props.Title; $artist=[string]$props.Artist

    }
    try { $tl=Await ($session.GetTimelinePropertiesAsync()) ([Windows.Media.Control.GlobalSystemMediaTransportControlsSessionTimelineProperties]); $pos=$tl.Position.TotalSeconds; $dur=$tl.EndTime.TotalSeconds } catch {}
    try { $playing= if($session.GetPlaybackInfo().PlaybackStatus.ToString() -eq 'Playing'){1}else{0} } catch {}
   }
   $title=$title -replace '[\r\n\t]',' '; $artist=$artist -replace '[\r\n\t]',' '
   [Console]::WriteLine($title + "`t" + $artist + "`t" + $pos + "`t" + $dur + "`t" + $playing + "`t" + $coverPath)
  } catch { [Console]::WriteLine("`t") }
  Start-Sleep -Milliseconds 900
 }
} catch { [Console]::WriteLine("`t") }
)PS";
    SECURITY_ATTRIBUTES sa = {sizeof(sa), nullptr, TRUE};
    HANDLE rd = nullptr, wr = nullptr;
    if (!CreatePipe(&rd, &wr, &sa, 0)) return 0;
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOW si = {}; si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE; si.hStdOutput = wr; si.hStdError = wr;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    PROCESS_INFORMATION pi = {};
    // Encode as UTF-16LE Base64 for reliable PowerShell quoting.
    const BYTE* bytes = reinterpret_cast<const BYTE*>(script);
    size_t n = wcslen(script) * sizeof(wchar_t);
    const wchar_t* alphabet = L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::wstring enc;
    for (size_t i=0; i<n; i+=3) {
        unsigned v = unsigned(bytes[i]) << 16;
        if (i+1<n) v |= unsigned(bytes[i+1]) << 8;
        if (i+2<n) v |= bytes[i+2];
        enc += alphabet[(v>>18)&63]; enc += alphabet[(v>>12)&63];
        enc += i+1<n ? alphabet[(v>>6)&63] : L'=';
        enc += i+2<n ? alphabet[v&63] : L'=';
    }
    std::wstring cmd = L"powershell.exe -NoLogo -NoProfile -NonInteractive -WindowStyle Hidden -EncodedCommand " + enc;
    BOOL ok = CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
    CloseHandle(wr);
    if (!ok) { CloseHandle(rd); return 0; }
    CloseHandle(pi.hThread);
    std::string pending;
    while (WaitForSingleObject(mediaStop, 100) == WAIT_TIMEOUT) {
        DWORD available = 0;
        if (!PeekNamedPipe(rd, nullptr, 0, nullptr, &available, nullptr)) break;
        if (!available) { if (WaitForSingleObject(pi.hProcess, 0) == WAIT_OBJECT_0) break; continue; }
        char buf[4096]; DWORD got = 0;
        if (!ReadFile(rd, buf, (std::min)(available, DWORD(sizeof(buf))), &got, nullptr)) break;
        pending.append(buf, got);
        size_t end;
        while ((end = pending.find('\n')) != std::string::npos) {
            std::string line = pending.substr(0, end); pending.erase(0, end+1);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            int len = MultiByteToWideChar(CP_UTF8, 0, line.data(), int(line.size()), nullptr, 0);
            std::wstring wide(len, L'\0');
            if (len) MultiByteToWideChar(CP_UTF8, 0, line.data(), int(line.size()), &wide[0], len);
            std::vector<std::wstring> fields; size_t st=0, at;
            while ((at=wide.find(L'\t',st))!=std::wstring::npos) { fields.push_back(wide.substr(st,at-st)); st=at+1; }
            fields.push_back(wide.substr(st));
            if (fields.size() >= 5) {
                setMedia(fields[0], fields[1], _wtof(fields[2].c_str()), _wtof(fields[3].c_str()), fields[4]==L"1", fields.size() >= 6 ? fields[5] : L"");
            }
        }
        if (pending.size() > 65536) pending.clear();
    }
    if (WaitForSingleObject(pi.hProcess, 0) == WAIT_TIMEOUT) TerminateProcess(pi.hProcess, 0);
    WaitForSingleObject(pi.hProcess, 1000);
    CloseHandle(pi.hProcess); CloseHandle(rd); setMedia(L"", L"", 0, 0, false, L"");
    return 0;
}

// UTF-8, one quote per line. The file is re-read at each rotation.
static std::wstring currentQuote;
static ULONGLONG lastQuoteChange = 0;
static const ULONGLONG quoteInterval = 5ULL * 60ULL * 1000ULL;
static std::mt19937 quoteRng{std::random_device{}()};

static void updateQuote(ULONGLONG now) {
    lastQuoteChange = now;
    std::wstring path = setting(L"quotesPath");
    if (path.empty()) path = L"Q:\\Windhawk\\quotes.txt";
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        currentQuote = L"File quotes tidak ditemukan";
        return;
    }
    LARGE_INTEGER size = {};
    std::string bytes;
    if (GetFileSizeEx(file, &size) && size.QuadPart > 0 && size.QuadPart <= 1048576) {
        bytes.resize(static_cast<size_t>(size.QuadPart));
        DWORD got = 0;
        if (ReadFile(file, &bytes[0], static_cast<DWORD>(bytes.size()), &got, nullptr))
            bytes.resize(got);
        else bytes.clear();
    }
    CloseHandle(file);
    if (bytes.compare(0, 3, "\xEF\xBB\xBF") == 0) bytes.erase(0, 3);
    int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
        bytes.data(), static_cast<int>(bytes.size()), nullptr, 0);
    if (count <= 0) { currentQuote = L"File quotes kosong atau bukan UTF-8"; return; }
    std::wstring text(count, L'\0');
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, bytes.data(),
        static_cast<int>(bytes.size()), &text[0], count);
    std::vector<std::wstring> choices;
    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find(L'\n', start);
        if (end == std::wstring::npos) end = text.size();
        std::wstring line = text.substr(start, end - start);
        while (!line.empty() && (line.back() == L'\r' || line.back() == L' ' || line.back() == L'\t')) line.pop_back();
        size_t first = line.find_first_not_of(L" \t");
        if (first != std::wstring::npos) {
            line.erase(0, first);
            if (line != currentQuote) choices.push_back(line);
        }
        start = end + 1;
    }
    if (!choices.empty()) {
        std::uniform_int_distribution<size_t> pick(0, choices.size() - 1);
        currentQuote = choices[pick(quoteRng)];
    } else if (text.find_first_not_of(L" \t\r\n") == std::wstring::npos) {
        currentQuote = L"File quotes kosong";
    }
}

static void render(Graphics& g, Widget& a) {
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
    g.Clear(Color(0, 0, 0, 0));

    g.ScaleTransform(float(a.width) / float(a.w),
                     float(a.height) / float(a.h));

    panel(g, a);

    SYSTEMTIME t;
    GetLocalTime(&t);
    wchar_t buf[128] = {};

    if (a.type == 5) {
        photo(g, a);

    } else if (a.type == 0) {
        drawMinimalClock(g, t);

    } else if (a.type == 1) {
        textAt(g, days[t.wDayOfWeek], 9, 4, 100, 15,
               9, red, true);

        swprintf_s(buf, L"%ls %d", months[t.wMonth - 1],
                   t.wYear);
        textAt(g, buf, 9, 19, 116, 19, 13, ink, true);
        // Reserve a full two-digit field; the old 25px field clipped dates.
        textAt(g, std::to_wstring(t.wDay), 128, 3, 37, 34,
               19, red, true, true);

        SYSTEMTIME first = t, result = {};
        first.wDay = 1;
        FILETIME ft;
        if (SystemTimeToFileTime(&first, &ft))
            FileTimeToSystemTime(&ft, &result);

        int start = (result.wDayOfWeek + 6) % 7;
        int md[] = {31,28,31,30,31,30,31,31,30,31,30,31};

        if (t.wYear % 4 == 0 &&
            (t.wYear % 100 != 0 || t.wYear % 400 == 0))
            md[1] = 29;

        const wchar_t* week[] = {
            L"S", L"S", L"R", L"K", L"J", L"S", L"M"
        };

        for (int c = 0; c < 7; ++c)
            textAt(g, week[c], 7.0f + c * 23.0f, 40.0f,
                   23.0f, 16.0f, 10, muted, true, true);

        for (int d = 1; d <= md[t.wMonth - 1]; ++d) {
            int n = start + d - 1;
            float x = 7.0f + (n % 7) * 23.0f;
            float y = 57.0f + (n / 7) * 17.5f;

            if (d == t.wDay) {
                SolidBrush b(red);
                g.FillEllipse(&b, x + 3.0f, y,
                              17.0f, 17.0f);
            }

            textAt(g, std::to_wstring(d), x, y,
                   23.0f, 17.0f, 10,
                   d == t.wDay ? white : ink,
                   d == t.wDay, true);
        }

    } else if (a.type == 2) {
        MEMORYSTATUSEX m = {};
        m.dwLength = sizeof(m);
        GlobalMemoryStatusEx(&m);

        ring(g, 8, 10, 27, cpu, green);
        ring(g, 45, 10, 27, m.dwMemoryLoad, purple);

        textAt(g, std::to_wstring(int(cpu + 0.5)) + L"%",
               6, 10, 31, 27, 9, ink, true, true);
        textAt(g, std::to_wstring(m.dwMemoryLoad) + L"%",
               43, 10, 31, 27, 9, ink, true, true);

        textAt(g, L"CPU", 4, 39, 35, 15, 10,
               muted, false, true);
        textAt(g, L"RAM", 41, 39, 35, 15, 10,
               muted, false, true);

        double used = double(m.ullTotalPhys - m.ullAvailPhys)
                      / 1073741824.0;
        swprintf_s(buf, L"%.1f GB", used);
        textAt(g, buf, 5, 58, 70, 17, 10,
               ink, false, true);

    } else if (a.type == 3) {
        SYSTEM_POWER_STATUS p = {};

        if (GetSystemPowerStatus(&p) &&
            p.BatteryLifePercent != 255) {
            int pct = p.BatteryLifePercent;
            ring(g, 10, 12, 50, pct, green);

            textAt(g, std::to_wstring(pct) + L"%",
                   8, 12, 54, 50, 14, ink, true, true);
            textAt(g, L"Baterai", 70, 9, 90, 20,
                   14, ink, true);
            textAt(g, p.ACLineStatus == 1
                   ? L"Terhubung AC" : L"Mode baterai",
                   70, 30, 90, 17, 10, muted);

            SolidBrush b(green);
            g.FillRectangle(&b, 70.0f, 55.0f,
                            85.0f * float(pct) / 100.0f, 4.0f);
        } else {
            textAt(g, L"Baterai tidak tersedia",
                   5, 10, 158, 55, 12, muted, false, true);
        }

    } else if (a.type == 7) {
        std::wstring title, artist;
        EnterCriticalSection(&mediaLock);
        title = mediaTitle; artist = mediaArtist;
        LeaveCriticalSection(&mediaLock);
        // Title: left aligned, wrapped within the card; artist: right aligned.
        Font titleFont(L"Times New Roman", 12.0f, FontStyleRegular, UnitPixel);
        Font artistFont(L"Times New Roman", 10.5f, FontStyleRegular, UnitPixel);
        StringFormat titleFmt;
        titleFmt.SetAlignment(StringAlignmentNear);
        titleFmt.SetLineAlignment(StringAlignmentNear);
        titleFmt.SetTrimming(StringTrimmingEllipsisWord);
        titleFmt.SetFormatFlags(StringFormatFlagsLineLimit);
        SolidBrush titleBrush(ink), artistBrush(muted);
        g.DrawString((title.empty() ? L"Tidak ada media aktif" : title.c_str()), -1,
                     &titleFont, RectF(9, 7, float(a.w)-18, 38), &titleFmt, &titleBrush);
        StringFormat artistFmt;
        artistFmt.SetAlignment(StringAlignmentFar);
        artistFmt.SetLineAlignment(StringAlignmentCenter);
        artistFmt.SetTrimming(StringTrimmingEllipsisWord);
        artistFmt.SetFormatFlags(StringFormatFlagsNoWrap);
        g.DrawString((artist.empty() ? L"Putar musik untuk melihat info" : artist.c_str()), -1,
                     &artistFont, RectF(9, 48, float(a.w)-18, 20), &artistFmt, &artistBrush);
    } else if (a.type == 8) {
        // Compact quote card: centered, wrapped serif text.
        const std::wstring quote = currentQuote.empty() ? L"Loading quote..." : currentQuote;
        const float fontSize = quote.size() > 100 ? 9.0f :
                               quote.size() > 65 ? 10.0f : 12.0f;
        // Full-card pearl glaze, with an inset ornamental frame.
        GraphicsPath quoteGlass;
        rounded(quoteGlass, 0.5f, 0.5f, float(a.w)-1.0f, float(a.h)-1.0f, 10.0f);
        SolidBrush pearl(Color(115, 245, 247, 255));
        g.FillPath(&pearl, &quoteGlass);
        GraphicsPath frame;
        rounded(frame, 3.0f, 3.0f, float(a.w)-6.0f, float(a.h)-6.0f, 8.0f);
        Pen border(Color(145, 255, 255, 255), 0.8f);
        g.DrawPath(&border, &frame);
        Pen ornament(Color(200, 255, 255, 255), 1.0f);
        const float sx[] = {10.0f, float(a.w)-10.0f, 10.0f, float(a.w)-10.0f};
        const float sy[] = {10.0f, 10.0f, float(a.h)-10.0f, float(a.h)-10.0f};
        for (int k=0;k<4;++k) {
            float x=sx[k], y=sy[k], r=3.5f;
            g.DrawLine(&ornament,x-r,y,x+r,y);
            g.DrawLine(&ornament,x,y-r,x,y+r);
            g.DrawLine(&ornament,x-1.5f,y-1.5f,x+1.5f,y+1.5f);
            g.DrawLine(&ornament,x-1.5f,y+1.5f,x+1.5f,y-1.5f);
        }
        Font quoteFont(L"Times New Roman", fontSize, FontStyleRegular, UnitPixel);
        StringFormat quoteFormat;
        quoteFormat.SetAlignment(StringAlignmentCenter);
        quoteFormat.SetLineAlignment(StringAlignmentCenter);
        quoteFormat.SetTrimming(StringTrimmingEllipsisWord);
        SolidBrush quoteBrush(ink);
        g.DrawString(quote.c_str(), -1, &quoteFont, RectF(9, 5, 158, 66),
                     &quoteFormat, &quoteBrush);
    } else if (a.type == 6) {
        MEMORYSTATUSEX m = {}; m.dwLength = sizeof(m);
        GlobalMemoryStatusEx(&m);
        SYSTEM_POWER_STATUS power = {};
        GetSystemPowerStatus(&power);
        ULONGLONG mins = GetTickCount64() / 60000;
        // Compact vector symbols: no emoji font dependency.
        textAt(g, L"SYSTEM  /  STATUS", 0, 3, float(a.w), 15, 10, muted, true, true);
        Pen iconPen(green, 1.3f);
        Pen batteryPen(purple, 1.3f);
        Pen clockPen(muted, 1.2f);
        // Memory chip
        g.DrawRectangle(&iconPen, 10.0f, 23.0f, 9.0f, 8.0f);
        for (int i = 0; i < 3; ++i) {
            float x = 11.5f + i * 3.0f;
            g.DrawLine(&iconPen, x, 21.0f, x, 23.0f);
            g.DrawLine(&iconPen, x, 31.0f, x, 33.0f);
        }
        // Uptime clock
        g.DrawEllipse(&clockPen, 9.5f, 38.0f, 10.0f, 10.0f);
        g.DrawLine(&clockPen, 14.5f, 40.0f, 14.5f, 43.0f);
        g.DrawLine(&clockPen, 14.5f, 43.0f, 17.0f, 44.0f);
        // Battery outline and terminal
        g.DrawRectangle(&batteryPen, 9.0f, 55.0f, 10.0f, 7.0f);
        g.DrawLine(&batteryPen, 19.0f, 57.0f, 21.0f, 57.0f);
        g.DrawLine(&batteryPen, 19.0f, 60.0f, 21.0f, 60.0f);
        swprintf_s(buf, L"RAM %.1f / %.1f GB", double(m.ullTotalPhys-m.ullAvailPhys)/1073741824.0, double(m.ullTotalPhys)/1073741824.0);
        textAt(g, buf, 27, 19, 146, 16, 11, ink, true);
        swprintf_s(buf, L"Uptime %llu j %llu m", mins/60, mins%60);
        textAt(g, buf, 27, 35, 146, 16, 10, muted);
        if (power.BatteryLifePercent != 255)
            swprintf_s(buf, L"Baterai %u%%  |  %ls", unsigned(power.BatteryLifePercent), power.ACLineStatus == 1 ? L"AC" : L"DC");
        else swprintf_s(buf, L"Baterai tidak tersedia");
        textAt(g, buf, 27, 51, 146, 16, 10, muted);
    } else if (a.type == 9) {
        std::wstring value = setting(L"customText.text");
        if (value == L"Tulis pesan kamu di sini") value.clear();
        // Three-line identity card. Keep the name editable in settings.
        StringFormat fmt;
        fmt.SetAlignment(StringAlignmentCenter);
        fmt.SetLineAlignment(StringAlignmentCenter);
        fmt.SetTrimming(StringTrimmingEllipsisCharacter);
        fmt.SetFormatFlags(StringFormatFlagsNoWrap);
        Font nameFont(L"Segoe UI", 10.5f, FontStyleBold, UnitPixel);
        Font modelFont(L"Segoe UI", 10.0f, FontStyleRegular, UnitPixel);
        Font gpuFont(L"Segoe UI", 9.0f, FontStyleRegular, UnitPixel);
        SolidBrush nameBrush(ink), subBrush(muted);
        g.DrawString(value.c_str(), -1, &nameFont, RectF(5, 10, 158, 17), &fmt, &nameBrush);
        std::wstring model = setting(L"laptopModel");
        std::wstring gpu = setting(L"gpuLabel");

        g.DrawString(model.c_str(), -1, &modelFont, RectF(5, 28, 158, 15), &fmt, &subBrush);
        g.DrawString(gpu.c_str(), -1, &gpuFont, RectF(5, 45, 158, 15), &fmt, &subBrush);
        // Small geometric accents beside the GPU label.
        Pen accent(ink, 1.0f);
        if (!gpu.empty()) {
            g.DrawLine(&accent, 39.0f, 52.0f, 49.0f, 52.0f);
            g.DrawLine(&accent, 119.0f, 52.0f, 129.0f, 52.0f);
        }
    }
}

static void paintWidget(Widget& a) {
    if (!a.hwnd || a.width <= 0 || a.height <= 0) return;

    // Keep the native layered window at a fixed size. Resizing a layered child
    // window on every hover frame causes shell jitter and horizontal drift.
    HDC screen = GetDC(nullptr);
    if (!screen) return;

    HDC dc = CreateCompatibleDC(screen);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = a.width;
    bi.bmiHeader.biHeight = -a.height;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS,
                                   &bits, nullptr, 0);

    if (bmp && bits && dc) {
        ZeroMemory(bits, size_t(a.width) * size_t(a.height) * 4);
        HGDIOBJ old = SelectObject(dc, bmp);

        {
            Bitmap surface(a.width, a.height, a.width * 4,
                           PixelFormat32bppPARGB,
                           static_cast<BYTE*>(bits));
            Graphics g(&surface);
            g.SetSmoothingMode(SmoothingModeAntiAlias);
            g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
            g.SetPixelOffsetMode(PixelOffsetModeHighQuality);
            float zoom = 1.0f + float(hoverLift) * 0.006f * a.hover;
            g.TranslateTransform(a.width * 0.5f, a.height * 0.5f);
            g.ScaleTransform(zoom, zoom);
            g.TranslateTransform(-a.width * 0.5f, -a.height * 0.5f);
            render(g, a);
            g.Flush(FlushIntentionSync);
        }

        POINT src = {0, 0};
        SIZE size = {a.width, a.height};
        BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};

        UpdateLayeredWindow(a.hwnd, screen, nullptr, &size,
                            dc, &src, 0, &blend, ULW_ALPHA);
        SelectObject(dc, old);
    }

    if (bmp) DeleteObject(bmp);
    if (dc) DeleteDC(dc);
    ReleaseDC(nullptr, screen);
}

static float approach(float value, float target, float step) {
    if (value < target)
        return (std::min)(target, value + step);
    if (value > target)
        return (std::max)(target, value - step);
    return value;
}

// Keep the widget HWND and its screen position fixed. Zoom is rendered inside
// the bitmap, avoiding repeated SetWindowPos calls that make the widget drift.
static void positionWidget(Widget& a) {
    (void)a;
}

static LRESULT CALLBACK wndProc(HWND hwnd, UINT msg,
                               WPARAM wp, LPARAM lp) {
    Widget* a = reinterpret_cast<Widget*>(
        GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    if (msg == WM_NCCREATE) {
        auto cs = reinterpret_cast<CREATESTRUCTW*>(lp);
        a = static_cast<Widget*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(a));
    }

    // Hover is polled on the timer: desktop shell may not deliver mouse messages.
    if (a && (msg == WM_MOUSEMOVE || msg == WM_MOUSELEAVE)) {
        return 0;
    }

    if (a && msg == WM_TIMER) {
        refreshWallpaper();
        ULONGLONG now = GetTickCount64();
        bool redraw = false;

        POINT cursor = {};
        bool inside = false;
        if (GetCursorPos(&cursor)) {
            HWND under = WindowFromPoint(cursor);
            bool desktopVisible = under && host &&
                GetAncestor(under, GA_ROOT) == GetAncestor(host, GA_ROOT);
            POINT local = cursor;
            if (host && ScreenToClient(host, &local)) {
                int left = a->x;
                int top = a->y;
                inside = desktopVisible && local.x >= left &&
                    local.x < left + a->width && local.y >= top &&
                    local.y < top + a->height;
                if (a->type == 4 && inside && a->width > 0)
                    a->hotIcon = clampInt((local.x - left) * 4 / (std::max)(1, a->width), 0, 3);
            }
        }
        a->tracking = inside;
        if (!inside) a->hotIcon = -1;

        float target = a->tracking ? 1.0f : 0.0f;
        // Time-based smooth easing: animation speed is independent of timer jitter.
        ULONGLONG hoverNow = now;
        float dt = a->lastHoverFrame ? float(hoverNow - a->lastHoverFrame) / 1000.0f : 0.016f;
        a->lastHoverFrame = hoverNow;
        dt = (std::max)(0.0f, (std::min)(dt, 0.05f));
        float blend = 1.0f - std::exp(-dt * 15.0f);
        float next = a->hover + (target - a->hover) * blend;
        if (std::abs(target - next) < 0.0008f) next = target;

        if (std::abs(next - a->hover) > 0.0001f) {
            a->hover = next;
            positionWidget(*a);
            redraw = true;
        }

        if (a->type == 4) {
            for (int i = 0; i < 4; ++i) {
                float goal = a->tracking && a->hotIcon == i
                    ? 1.0f : 0.0f;
                float v = a->iconHover[i] + (goal - a->iconHover[i]) * 0.22f;
                if (std::abs(goal - v) < 0.001f) v = goal;
                if (v != a->iconHover[i]) {
                    a->iconHover[i] = v;
                    redraw = true;
                }
            }
        }

        if (a->type == 5) {
            if (now - a->lastUpdate >= (a->image ? photoInterval : 2000ULL)) {
                a->lastUpdate = now;
                changePhoto(*a, now);
                redraw = true;
            }
            if (a->previousPhoto) {
                if (now - a->photoChanged < 500) redraw = true;
                else { delete a->previousPhoto; a->previousPhoto = nullptr; redraw = true; }
            }
            if (a->clickTime) {
                if (now - a->clickTime < 250) redraw = true;
                else { a->clickTime = 0; redraw = true; }
                positionWidget(*a);
            }
        }
        if (a->type == 8 && (!lastQuoteChange || now - lastQuoteChange >= quoteInterval)) {
            updateQuote(now);
            redraw = true;
        }
        // Animate the clock colon and second progress bar inside the tile.
        if (a->type == 0) redraw = true;
        if ((a->type < 4 || a->type == 6 || a->type == 7) && now - a->lastUpdate >= (a->type == 7 ? 200 : 1000)) {
            a->lastUpdate = now;
            if (a->type == 2) updateCPU();
            redraw = true;
        }

        if (redraw) paintWidget(*a);
        return 0;
    }

    if (a && msg == WM_LBUTTONUP && a->type == 5) {
        a->clickTime = GetTickCount64();
        paintWidget(*a);
        if (!a->photoFolder.empty())
            ShellExecuteW(nullptr, L"open", a->photoFolder.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        return 0;
    }

    if (msg == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    if (msg == WM_ERASEBKGND) return 1;
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static HWND desktopHost() {
    HWND top = nullptr;
    while ((top = FindWindowExW(nullptr, top, nullptr, nullptr))) {
        HWND view = FindWindowExW(top, nullptr,
                                  L"SHELLDLL_DefView", nullptr);
        if (view) return view;
    }
    return nullptr;
}

static DWORD WINAPI runWidgets(void*) {
    // Create the message queue before allowing Windhawk to continue. Wallpaper
    // and media initialization must not block Explorer during sign-in.
    MSG pending = {};
    PeekMessageW(&pending, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    started = true;
    SetEvent(readyEvent);

    // Wait for the desktop shell and wallpaper to become available. A quit
    // message cancels startup immediately if the mod is disabled meanwhile.
    const ULONGLONG startup = GetTickCount64();
    while (GetTickCount64() - startup < 15000) {
        if (PeekMessageW(&pending, nullptr, WM_QUIT, WM_QUIT, PM_REMOVE))
            return 0;
        wchar_t path[32768] = {};
        HWND candidate = desktopHost();
        if (GetTickCount64() - startup >= 2000 && candidate &&
            IsWindowVisible(candidate) &&
            SystemParametersInfoW(SPI_GETDESKWALLPAPER, 32768, path, 0) && path[0])
            break;
        MsgWaitForMultipleObjects(0, nullptr, FALSE, 200, QS_POSTMESSAGE);
    }
    if (PeekMessageW(&pending, nullptr, WM_QUIT, WM_QUIT, PM_REMOVE)) return 0;
    GdiplusStartupInput input;

    if (GdiplusStartup(&gdipToken, &input, nullptr) != Ok) {
        return 0;
    }

    WNDCLASSW wc = {};
    wc.lpfnWndProc = wndProc;
    wc.hInstance = instance;
    wc.lpszClassName = className;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);

    if (!RegisterClassW(&wc)) {
        GdiplusShutdown(gdipToken);
        return 0;
    }

    loadWallpaper();
    wallKey = wallpaperKey();
    lastWallCheck = GetTickCount64();
    host = desktopHost();
    RECT r = {};
    if (host) GetClientRect(host, &r);

    float s = float(globalScale) / 100.0f;
    int originX = (r.right - int(712.0f * s)) / 2 + offsetX;
    int originY = (r.bottom - int(424.0f * s)) / 2 + offsetY;

    lastQuoteChange = 0;
    updateQuote(GetTickCount64());
    updateCPU();
    InitializeCriticalSection(&mediaLock);
    mediaStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (mediaStop) mediaThread = CreateThread(nullptr, 0, mediaWorker, nullptr, 0, nullptr);

    if (host) {
        for (auto& a : widgets) {
            std::wstring key = a.key;
            if (!Wh_GetIntSetting((key + L".enabled").c_str()))
                continue;

            int local = clampInt(
                Wh_GetIntSetting((key + L".scale").c_str()),
                25, 300);

            float factor = s * float(local) / 100.0f;

            // Three aligned rows. Positions are fixed so old saved coordinates
            // cannot reintroduce gaps. Global offsets still move the whole grid.
            int gx = 0, gy = 0;
            if (key == L"photo1") { gx = 0; gy = 0; }
            else if (key == L"photo2") { gx = 180; gy = 0; }
            else if (key == L"stats") { gx = 180; gy = 88; }
            else if (key == L"clock") { gx = 272; gy = 0; }
            else if (key == L"calendar") { gx = 540; gy = 0; }
            else if (key == L"battery") { gx = 0; gy = 180; }
            else if (key == L"shortcuts") { gx = 180; gy = 180; }
            else if (key == L"device") { gx = 348; gy = 180; }
            else if (key == L"photo7") { gx = 536; gy = 180; }
            else if (key == L"photo5") { gx = 632; gy = 180; }
            else if (key == L"photo3") { gx = 0; gy = 264; }
            else if (key == L"photo4") { gx = 174; gy = 180; }
            else if (key == L"photo6") { gx = 262; gy = 180; }
            else if (key == L"customText") { gx = 172; gy = 264; }
            else if (key == L"media") { gx = 348; gy = 264; }
            else if (key == L"quotes") { gx = 536; gy = 264; }
            a.x = originX + int(gx * s);
            a.y = originY + int(gy * s);

            a.width = (std::max)(1, int(a.w * factor));
            a.height = (std::max)(1, int(a.h * factor));
            a.hotIcon = -1;
            a.hover = 0.0f;
            a.tracking = false;
            a.lastUpdate = GetTickCount64();

            if (a.type == 5) {
                // Each photo uses its own path setting, with the same default folder.
                std::wstring path = setting(key + L".path");
                // Migrate the old default photo paths, while preserving custom paths.
                if (path.empty() || path == L"C:\\LazarusWidgets" || path == L"C:\\LazarusWidgets\\photo" + key.substr(5) + L".jpg")
                    path = L"C:\\Users\\USER\\Walpaper Dekstop";
                DWORD attr = GetFileAttributesW(path.c_str());
                if (attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY))
                    a.photoFolder = path;
                else if (!path.empty()) a.photoFolder = parentFolder(path);
                a.photoChanged = GetTickCount64();
                changePhoto(a, a.photoChanged);
            }

            a.hwnd = CreateWindowExW(
                WS_EX_LAYERED | WS_EX_NOACTIVATE |
                WS_EX_TOOLWINDOW,
                className, L"Lazarus Widget",
                WS_CHILD | WS_VISIBLE,
                a.x, a.y, a.width, a.height,
                host, nullptr, instance, &a
            );

            if (a.hwnd) {
                paintWidget(a);
                SetTimer(a.hwnd, 1, 16, nullptr);
            }
        }
    }

    // No widgets are created without a valid desktop host.

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    for (auto& a : widgets) {
        if (a.hwnd) {
            KillTimer(a.hwnd, 1);
            DestroyWindow(a.hwnd);
            a.hwnd = nullptr;
        }

        delete a.image;
        a.image = nullptr;
        delete a.previousPhoto;
        a.previousPhoto = nullptr;
        a.photoFolder.clear();
        a.currentPhoto.clear();
        a.clickTime = 0;

        for (int i = 0; i < 4; ++i) {
            if (a.icons[i]) {
                DestroyIcon(a.icons[i]);
                a.icons[i] = nullptr;
            }
        }
    }

    if (mediaStop) SetEvent(mediaStop);
    if (mediaThread) { WaitForSingleObject(mediaThread, INFINITE); CloseHandle(mediaThread); mediaThread = nullptr; }
    if (mediaStop) { CloseHandle(mediaStop); mediaStop = nullptr; }
    DeleteCriticalSection(&mediaLock);
    delete blurredWallpaper;
    blurredWallpaper = nullptr;
    UnregisterClassW(className, instance);
    GdiplusShutdown(gdipToken);
    gdipToken = 0;
    return 0;
}

BOOL Wh_ModInit() {
    HMODULE mod = nullptr;

    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&Wh_ModInit), &mod);

    instance = mod;
    started = false;

    globalScale = clampInt(Wh_GetIntSetting(L"scale"), 50, 200);
    opacity = clampInt(Wh_GetIntSetting(L"opacity"), 0, 255);
    darken = clampInt(Wh_GetIntSetting(L"darken"), 0, 255);
    hoverLift = clampInt(Wh_GetIntSetting(L"hoverLift"), 0, 20);
    offsetX = Wh_GetIntSetting(L"offsetX");
    offsetY = Wh_GetIntSetting(L"offsetY");

    readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!readyEvent) return FALSE;

    threadHandle = CreateThread(nullptr, 0, runWidgets,
                                nullptr, 0, nullptr);
    if (!threadHandle) {
        CloseHandle(readyEvent);
        readyEvent = nullptr;
        return FALSE;
    }

    WaitForSingleObject(readyEvent, INFINITE);
    CloseHandle(readyEvent);
    readyEvent = nullptr;

    if (!started) {
        WaitForSingleObject(threadHandle, INFINITE);
        CloseHandle(threadHandle);
        threadHandle = nullptr;
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    if (!threadHandle) return;

    PostThreadMessageW(GetThreadId(threadHandle), WM_QUIT, 0, 0);
    WaitForSingleObject(threadHandle, INFINITE);
    CloseHandle(threadHandle);
    threadHandle = nullptr;
    started = false;
}
