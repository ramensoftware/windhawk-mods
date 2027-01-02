// ==WindhawkMod==
// @id              shellwm-reloaded
// @name            ShellWM Reloaded
// @description     Skins the title bar, frame and caption buttons with images, using ShellWM (.cey) skins
// @version         0.24
// @author          allelimo
// @github          https://github.com/allelimo
// @include         regedit.exe
// @include         charmap.exe
// @include         mp3tag.exe
// @include         notepad3.exe
// @include         totalcmd64.exe
// @include         scite.exe
// @include         soffice.bin
// @compilerOptions -ldwmapi -luxtheme -lgdiplus -lgdi32 -lmsimg32 -lcomctl32
// @license         GPL-2.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# ShellWM Reloaded (experimental)

Skin the title bar, frame and caption buttons of classic Windows programs with
images.

This is a new take on ShellWM, an open source skinning tool of the early 2000s
that stopped working with Windows 7. Its `.cey` skins work with this mod.

## Features
* Image based title bar and borders, with active and inactive states
* Minimize, maximize and close buttons with hover and pressed states
* Optional **roll-up** and **always on top** buttons, if the skin has them
* Shaped windows (magenta, 255,0,255, is transparent)
* Skinned menu bar
* Follows the display scaling, or a fixed scale

## Screenshots
![ShellWM skin on Windows 11](https://i.imgur.com/XIjQbi1.png)

![Another ShellWM skin](https://i.imgur.com/aIV5D0z.png)

![A third ShellWM skin](https://i.imgur.com/vyxpyjZ.png)

## Getting started
The mod doesn't include any skin, so get one first.

1. Download the
   [ShellWM skin pack](https://github.com/allelimo/ShellWm-Skins/releases/latest/download/ShellWM_Skins.zip)
   and extract it to the `ShellWM Skins` folder of your user profile
   (`%USERPROFILE%\ShellWM Skins`), so that you get for example
   `%USERPROFILE%\ShellWM Skins\alphaLS\alphaLS.cey`.
2. Choose a skin in the mod's **Skin** setting (the default is `alphaLS`).
3. Open `regedit` or `charmap`.

More skins: [ShellWM skins on Skinbase](https://skinbase.org/skins/desktop-shell/shellwm).
To use one, extract it into the skins folder and type its folder name in **Other skin**.

A skin is a folder with a `.cey` file and its images (BMP or PNG).

## Tested programs
Registry Editor, Character Map, Total Commander (64-bit), Notepad3, Mp3tag,
SciTE and LibreOffice are included by default.

To try another program, add it to the custom process inclusion list in the
mod's *Advanced* tab. Classic Win32 programs are the best candidates.

## UWP apps
Apps such as Calculator and Settings work together with another mod:

1. Install **Remove UWP titlebars**.
2. Add `ApplicationFrameHost.exe` to this mod's custom process inclusion list.

## Not supported yet
* Microsoft Office (tested with 2007: its own title bar overlaps the skin)
* WinUI apps
* Chromium and Electron apps. With **Titlebar For Everyone** they get the skin,
  but show a second set of window buttons
* Programs that draw their own title bar, such as File Explorer, the new
  Notepad and Windows Terminal

## Known limitations
* A brief dark flash may show when maximizing a window.
* In the menu bar, you have to click to move from one menu to another.
* Windows with scroll bars on the frame itself are left unskinned.
* Skinned windows lose the Windows 11 shadows, rounded corners and Mica.

Tested on Windows 11 26H2. Feedback is welcome.

## Credits
Based on ShellWM, which was based on CustomEyes by Didier Abderrahmane.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- skin: alphaLS
  $name: Skin
  $description: Skins of the ShellWM skin pack
  $options:
  - alphaLS: alphaLS
  - BlackBox: BlackBox
  - Cloud9ine: Cloud9ine
  - sharpE: sharpE
  - simplicity-OTS: simplicity-OTS
  - template: template (Windows classic style)
- otherSkin: ''
  $name: Other skin
  $description: >-
    For a skin that isn't in the list: its folder name inside the skins folder,
    or a full path. Leave empty to use the list above.
- skinsFolder: '%USERPROFILE%\ShellWM Skins'
  $name: Skins folder
  $description: Folder that contains one folder for each skin
- scale: 0
  $name: Scale (percent)
  $description: 0 follows the display scaling. 100, 200, 300 keep old bitmap skins sharp
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <uxtheme.h>
#include <gdiplus.h>

#include <algorithm>
#include <atomic>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#define KEY_COLOR 0xFFFF00FFu  // ARGB magenta

enum Align { TOPLEFT, TOP, TOPRIGHT, BOTTOMLEFT, BOTTOMRIGHT };
enum Button { BTN_MIN, BTN_MAX, BTN_CLOSE, BTN_ONTOP, BTN_ROLLUP, BTN_COUNT, BTN_NONE = -1 };
// Hit-test codes for the two buttons Windows doesn't know about.
#define HT_ONTOP 100
#define HT_ROLLUP 101
// Frame order in the 10-frame strips of "always on top" and roll-up. "X_" is
// the toggled state (window on top, or rolled up).
enum ToggleFrame {
    T_NORMAL, T_PRESSED, T_X_NORMAL, T_X_PRESSED, T_DISABLED,
    T_INACTIVE, T_X_INACTIVE, T_INACTIVE_DISABLED, T_HOVER, T_X_HOVER
};
static int FrameCount(int button) { return button >= BTN_ONTOP ? 10 : 6; }
// Frame order inside a button strip (6 frames, side by side).
enum Frame { F_NORMAL, F_PRESSED, F_DISABLED, F_INACTIVE, F_INACTIVE_DISABLED, F_HOVER };

struct Image {
    HBITMAP bmp = nullptr;
    int w = 0, h = 0;
    ~Image() { if (bmp) DeleteObject(bmp); }
};

struct ButtonDef {
    Image img;
    int x = 0, y = 0, align = TOPRIGHT;
};

struct Skin {
    Image left, top, right, bottom, title, restore;
    int rollupHeight;
    int leftBegin, leftEnd, topBegin, topEnd, rightBegin, rightEnd, bottomBegin, bottomEnd;
    bool tileLeft, tileTop, tileRight, tileBottom;
    ButtonDef buttons[BTN_COUNT];
    int titleX, titleY, titleClip, titleAlign, titleBegin, titleEnd, fontSize;
    bool titleTile, bold, italic, underline, showIcon;
    int iconX, iconY, iconAlign;
    COLORREF active, inactive;
    std::wstring font;

    // Frame thickness in skin pixels.
    int L() const { return left.w / 2; }
    int R() const { return right.w / 2; }
    int T() const { return top.h / 2; }
    int B() const { return bottom.h / 2; }
};

struct WindowState {
    bool active = false;
    int hover = BTN_NONE;
    int pressed = BTN_NONE;
    bool pressedInside = false;
    int openMenu = -1;
    bool rolled = false;
    int unrolledHeight = 0;
    bool madeTopmost = false;
    bool painting = false;   // the mod itself is getting the window DC
    bool shaped = false;        // has the region set by the mod
    bool restoreHeight = false; // was maximized while rolled up
    bool ownRegion = false;  // the mod itself is setting the window region
};

static std::unique_ptr<Skin> g_skin;
static int g_scale;  // percent, 0 = follow DPI
static std::mutex g_mutex;
static std::vector<HWND> g_windows;
static UINT g_msgAttach, g_msgDetach, g_msgLater;
static std::atomic<bool> g_unloading;

// Timer that repaints the frame after the program has finished reacting to an
// activation change.
#define REPAINT_TIMER 0x53574D52

#define STATE_PROP L"ShellWMReloaded_State"

static WindowState* StateOf(HWND hwnd) {
    return (WindowState*)GetPropW(hwnd, STATE_PROP);
}

// ---------------------------------------------------------------- skin loading

// Creates the premultiplied 32-bit bitmap used for drawing. `pixel` returns
// the ARGB value of a source pixel.
template <typename F>
static bool MakeImage(int w, int h, F pixel, Image& out) {
    BITMAPINFO bi = {};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib) return false;

    DWORD* p = (DWORD*)bits;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++, p++) {
            DWORD c = pixel(x, y);
            DWORD a = c >> 24;
            // Partly transparent pixels would mix with the magenta of the
            // window shape and leave a pink fringe.
            a = a >= 128 ? 255 : 0;
            if ((c & 0xFFFFFF) == (KEY_COLOR & 0xFFFFFF)) a = 0;
            // AlphaBlend needs premultiplied alpha.
            *p = (a << 24) | ((((c >> 16) & 0xFF) * a / 255) << 16) |
                 ((((c >> 8) & 0xFF) * a / 255) << 8) | ((c & 0xFF) * a / 255);
        }
    }
    out.bmp = dib;
    out.w = w;
    out.h = h;
    return true;
}

static bool LoadBmp(const std::wstring& path, Image& out) {
    HBITMAP bmp = (HBITMAP)LoadImageW(nullptr, path.c_str(), IMAGE_BITMAP, 0, 0,
                                      LR_LOADFROMFILE | LR_CREATEDIBSECTION);
    if (!bmp) return false;
    BITMAP info = {};
    GetObjectW(bmp, sizeof(info), &info);
    int w = info.bmWidth, h = abs(info.bmHeight);

    BITMAPINFO bi = {};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    std::vector<DWORD> pixels((size_t)w * h);
    HDC dc = CreateCompatibleDC(nullptr);
    bool ok = w > 0 && h > 0 && GetDIBits(dc, bmp, 0, h, pixels.data(), &bi, DIB_RGB_COLORS) == h;
    DeleteDC(dc);
    DeleteObject(bmp);
    return ok && MakeImage(w, h, [&](int x, int y) { return pixels[(size_t)y * w + x] | 0xFF000000; }, out);
}

static bool LoadImageFile(const std::wstring& path, Image& out) {
    if (path.size() > 4 && _wcsicmp(path.c_str() + path.size() - 4, L".bmp") == 0)
        return LoadBmp(path, out);

    // PNG and others go through GDI+, which is only started if needed.
    ULONG_PTR token;
    Gdiplus::GdiplusStartupInput input;
    if (Gdiplus::GdiplusStartup(&token, &input, nullptr) != Gdiplus::Ok) return false;
    bool ok = false;
    {
        Gdiplus::Bitmap src(path.c_str());
        if (src.GetLastStatus() == Gdiplus::Ok) {
            ok = MakeImage(src.GetWidth(), src.GetHeight(), [&](int x, int y) {
                Gdiplus::Color c;
                src.GetPixel(x, y, &c);
                return (DWORD)c.GetValue();
            }, out);
        }
    }
    Gdiplus::GdiplusShutdown(token);
    return ok;
}

struct Ini {
    std::wstring file, folder;

    std::wstring Str(PCWSTR section, PCWSTR key, PCWSTR def = L"") const {
        WCHAR buf[MAX_PATH];
        GetPrivateProfileStringW(section, key, def, buf, MAX_PATH, file.c_str());
        return buf;
    }
    int Int(PCWSTR section, PCWSTR key, int def = 0) const {
        return GetPrivateProfileIntW(section, key, def, file.c_str());
    }
    bool Is(PCWSTR section, PCWSTR key, PCWSTR value) const {
        return _wcsicmp(Str(section, key).c_str(), value) == 0;
    }
    bool Img(PCWSTR section, PCWSTR key, Image& out) const {
        std::wstring name = Str(section, key);
        if (name.empty() || _wcsicmp(name.c_str(), L"none") == 0) return false;
        return LoadImageFile(folder + L"\\" + name, out);
    }
    int Alignment(PCWSTR section) const {
        static const PCWSTR names[] = {L"TOPLEFT", L"TOP", L"TOPRIGHT", L"BOTTOMLEFT", L"BOTTOMRIGHT"};
        for (int i = 0; i < 5; i++)
            if (Is(section, L"Alignment", names[i])) return i;
        return TOPLEFT;
    }
    COLORREF Color(PCWSTR key, COLORREF def) const {
        int r, g, b;
        if (swscanf(Str(L"Title", key).c_str(), L"%d,%d,%d", &r, &g, &b) != 3) return def;
        return RGB(r, g, b);
    }
};

static std::unique_ptr<Skin> LoadSkin(const std::wstring& folder) {
    WIN32_FIND_DATAW fd;
    HANDLE find = FindFirstFileW((folder + L"\\*.cey").c_str(), &fd);
    if (find == INVALID_HANDLE_VALUE) {
        Wh_Log(L"No .cey file in %s", folder.c_str());
        return nullptr;
    }
    FindClose(find);
    Ini ini{folder + L"\\" + fd.cFileName, folder};

    auto s = std::make_unique<Skin>();
    bool ok = ini.Img(L"Window", L"LeftImage", s->left) && ini.Img(L"Window", L"TopImage", s->top) &&
              ini.Img(L"Window", L"RightImage", s->right) && ini.Img(L"Window", L"BottomImage", s->bottom);

    s->leftBegin = ini.Int(L"Window", L"LeftBegin", 2);
    s->leftEnd = ini.Int(L"Window", L"LeftEnd", 2);
    s->topBegin = ini.Int(L"Window", L"TopBegin", 2);
    s->topEnd = ini.Int(L"Window", L"TopEnd", 2);
    s->rightBegin = ini.Int(L"Window", L"RightBegin", 2);
    s->rightEnd = ini.Int(L"Window", L"RightEnd", 2);
    s->bottomBegin = ini.Int(L"Window", L"BottomBegin", 2);
    s->bottomEnd = ini.Int(L"Window", L"BottomEnd", 2);
    s->tileLeft = !ini.Is(L"Window", L"LeftStyle", L"STRETCH");
    s->tileTop = !ini.Is(L"Window", L"TopStyle", L"STRETCH");
    s->tileRight = !ini.Is(L"Window", L"RightStyle", L"STRETCH");
    s->tileBottom = !ini.Is(L"Window", L"BottomStyle", L"STRETCH");

    static const PCWSTR sections[BTN_COUNT] = {L"Min", L"Max", L"Close", L"OnTop", L"Rollup"};
    for (int i = 0; i < BTN_COUNT; i++) {
        ButtonDef& b = s->buttons[i];
        ini.Img(sections[i], L"Image", b.img);
        b.x = ini.Int(sections[i], L"ShiftHor");
        b.y = ini.Int(sections[i], L"ShiftVer");
        b.align = ini.Alignment(sections[i]);
    }
    ini.Img(L"Restore", L"Image", s->restore);
    s->rollupHeight = ini.Int(L"Window", L"RollupHeight");

    ini.Img(L"Title", L"Image", s->title);
    s->titleX = ini.Int(L"Title", L"ShiftHor");
    s->titleY = ini.Int(L"Title", L"ShiftVer");
    s->titleClip = ini.Int(L"Title", L"Clip");
    s->titleAlign = ini.Alignment(L"Title");
    s->titleBegin = ini.Int(L"Title", L"TitleBegin");
    s->titleEnd = ini.Int(L"Title", L"TitleEnd");
    s->titleTile = !ini.Is(L"Title", L"Style", L"STRETCH");
    s->fontSize = ini.Int(L"Title", L"Size", 8);
    s->font = ini.Str(L"Title", L"Font", L"Segoe UI");
    s->bold = ini.Is(L"Title", L"Bold", L"YES");
    s->italic = ini.Is(L"Title", L"Italic", L"YES");
    s->underline = ini.Is(L"Title", L"Underline", L"YES");
    s->active = ini.Color(L"ActiveColor", RGB(255, 255, 255));
    s->inactive = ini.Color(L"InactiveColor", RGB(128, 128, 128));

    s->showIcon = !ini.Is(L"Icon", L"Style", L"NOICON");
    s->iconX = ini.Int(L"Icon", L"ShiftHor");
    s->iconY = ini.Int(L"Icon", L"ShiftVer");
    s->iconAlign = ini.Alignment(L"Icon");

    if (!ok) {
        Wh_Log(L"A frame image is missing in %s", folder.c_str());
        return nullptr;
    }
    return s;
}

// ---------------------------------------------------------------- layout

struct Layout {
    UINT dpi;
    int scale;                       // percent
    int width, height;               // window size
    RECT vis;                        // visible part (window coordinates)
    int l, t, r, b, menu;            // scaled frame and menu bar heights
    RECT buttons[BTN_COUNT];         // empty if not shown
    RECT icon;
    int S(int v) const { return MulDiv(v, scale, 100); }
};

// The skin is loaded when the first window needs it, not while the program is
// still starting up.
static std::wstring g_folder;
static std::recursive_mutex g_skinMutex;
static std::atomic<bool> g_skinTried;

static bool EnsureSkin() {
    if (!g_skinTried) {
        std::lock_guard<std::recursive_mutex> lock(g_skinMutex);
        static bool loading;
        if (!g_skinTried && !loading) {
            loading = true;
            g_skin = LoadSkin(g_folder);
            loading = false;
            g_skinTried = true;
        }
    }
    return g_skinTried && g_skin;
}

static bool IsSkinned(HWND hwnd) {
    DWORD style = GetWindowLongW(hwnd, GWL_STYLE);
    DWORD ex = GetWindowLongW(hwnd, GWL_EXSTYLE);
    return !(style & (WS_CHILD | WS_HSCROLL | WS_VSCROLL)) &&
           (style & WS_CAPTION) == WS_CAPTION && !(ex & WS_EX_TOOLWINDOW) && EnsureSkin();
}

// `proposed` is the new window rectangle, for use while it's being applied.
static Layout GetLayout(HWND hwnd, const RECT* proposed = nullptr) {
    const Skin& s = *g_skin;
    Layout m = {};
    m.dpi = GetDpiForWindow(hwnd);
    m.scale = g_scale > 0 ? g_scale : MulDiv(m.dpi, 100, 96);
    DWORD style = GetWindowLongW(hwnd, GWL_STYLE);

    RECT wr;
    if (proposed)
        wr = *proposed;
    else
        GetWindowRect(hwnd, &wr);
    m.width = wr.right - wr.left;
    m.height = wr.bottom - wr.top;
    m.vis = {0, 0, m.width, m.height};
    m.t = m.S(s.T());

    if (IsZoomed(hwnd)) {
        // A maximized window sticks out of the work area (the screen without
        // the taskbar). How much depends on the program and on the side the
        // taskbar is on, so take what's actually inside.
        MONITORINFO mi = {sizeof(mi)};
        RECT inside;
        if (GetMonitorInfoW(MonitorFromRect(&wr, MONITOR_DEFAULTTONEAREST), &mi) &&
            IntersectRect(&inside, &wr, &mi.rcWork)) {
            OffsetRect(&inside, -wr.left, -wr.top);
            m.vis = inside;
        }
    } else {
        m.l = m.S(s.L());
        m.r = m.S(s.R());
        m.b = m.S(s.B());
    }
    m.menu = GetMenu(hwnd) ? GetSystemMetricsForDpi(SM_CYMENU, m.dpi) : 0;

    WindowState* state = StateOf(hwnd);
    if (state && state->rolled && !IsZoomed(hwnd)) {
        // Only the frame remains, without the menu bar.
        int rolled = s.rollupHeight > 0 ? m.S(s.rollupHeight) : m.t + m.b;
        m.b = std::max(0, std::min(m.b, rolled - m.t));
        m.menu = 0;
    }

    bool hasMin = style & WS_MINIMIZEBOX, hasMax = style & WS_MAXIMIZEBOX;
    for (int i = 0; i < BTN_COUNT; i++) {
        const ButtonDef& b = s.buttons[i];
        if (!b.img.bmp || !(style & WS_SYSMENU)) continue;
        if ((i == BTN_MIN || i == BTN_MAX) && !hasMin && !hasMax) continue;
        int w = m.S(b.img.w / FrameCount(i)), h = m.S(b.img.h);
        bool fromRight = b.align == TOPRIGHT || b.align == BOTTOMRIGHT;
        bool fromBottom = b.align == BOTTOMLEFT || b.align == BOTTOMRIGHT;
        int x = fromRight ? m.vis.right - m.S(b.x) - w : m.vis.left + m.S(b.x);
        int y = fromBottom ? m.vis.bottom - m.S(b.y) - h : m.vis.top + m.S(b.y);
        m.buttons[i] = {x, y, x + w, y + h};
    }
    if (s.showIcon && (style & WS_SYSMENU)) {
        int size = m.S(16);
        int x = s.iconAlign == TOPRIGHT ? m.vis.right - m.S(s.iconX) - size : m.vis.left + m.S(s.iconX);
        int y = m.vis.top + m.S(s.iconY);
        m.icon = {x, y, x + size, y + size};
    }
    return m;
}

static int ButtonAt(const Layout& m, POINT pt) {
    for (int i = 0; i < BTN_COUNT; i++)
        if (PtInRect(&m.buttons[i], pt)) return i;
    return BTN_NONE;
}

static bool ButtonEnabled(HWND hwnd, int i) {
    DWORD style = GetWindowLongW(hwnd, GWL_STYLE);
    if (i == BTN_MIN) return style & WS_MINIMIZEBOX;
    if (i == BTN_MAX) return style & WS_MAXIMIZEBOX;
    if (i == BTN_ONTOP) return true;
    if (i == BTN_ROLLUP) return !IsZoomed(hwnd);
    if (GetClassLongW(hwnd, GCL_STYLE) & CS_NOCLOSE) return false;
    UINT state = GetMenuState(GetSystemMenu(hwnd, FALSE), SC_CLOSE, MF_BYCOMMAND);
    return state == (UINT)-1 || !(state & (MF_GRAYED | MF_DISABLED));
}

// ---------------------------------------------------------------- menu bar

static HFONT MenuFont(UINT dpi) {
    NONCLIENTMETRICSW ncm = {sizeof(ncm)};
    SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0, dpi);
    return CreateFontIndirectW(&ncm.lfMenuFont);
}

static std::wstring MenuText(HMENU menu, int i) {
    WCHAR buf[128] = {};
    GetMenuStringW(menu, i, buf, 128, MF_BYPOSITION);
    return buf;
}

static std::vector<RECT> MenuRects(HWND hwnd, const Layout& m) {
    std::vector<RECT> out;
    HMENU menu = GetMenu(hwnd);
    if (!menu) return out;
    HDC dc = GetWindowDC(hwnd);
    HFONT font = MenuFont(m.dpi);
    HGDIOBJ old = SelectObject(dc, font);
    int x = m.vis.left + m.l;
    int y = m.vis.top + m.t;
    int pad = MulDiv(7, m.dpi, 96);
    for (int i = 0; i < GetMenuItemCount(menu); i++) {
        std::wstring text = MenuText(menu, i);
        RECT rc = {};
        DrawTextW(dc, text.c_str(), -1, &rc, DT_CALCRECT | DT_SINGLELINE);
        out.push_back({x, y, x + rc.right + 2 * pad, y + m.menu});
        x += rc.right + 2 * pad;
    }
    SelectObject(dc, old);
    DeleteObject(font);
    ReleaseDC(hwnd, dc);
    return out;
}

static void Paint(HWND hwnd, WindowState* st);

static void OpenMenu(HWND hwnd, WindowState* st, int i) {
    HMENU menu = GetMenu(hwnd);
    if (!menu || i < 0 || i >= GetMenuItemCount(menu)) return;
    Layout m = GetLayout(hwnd);
    std::vector<RECT> rects = MenuRects(hwnd, m);
    if (i >= (int)rects.size()) return;
    HMENU sub = GetSubMenu(menu, i);
    if (!sub) {
        UINT id = GetMenuItemID(menu, i);
        if (id != (UINT)-1) PostMessageW(hwnd, WM_COMMAND, id, 0);
        return;
    }
    RECT wr;
    GetWindowRect(hwnd, &wr);
    st->openMenu = i;
    Paint(hwnd, st);
    TrackPopupMenuEx(sub, TPM_LEFTALIGN | TPM_TOPALIGN, wr.left + rects[i].left,
                     wr.top + rects[i].bottom, hwnd, nullptr);
    // The window may be gone or restored by now.
    if (IsWindow(hwnd)) RedrawWindow(hwnd, nullptr, nullptr, RDW_FRAME | RDW_INVALIDATE);
}

static int MenuMnemonic(HWND hwnd, WCHAR ch) {
    HMENU menu = GetMenu(hwnd);
    for (int i = 0; menu && i < GetMenuItemCount(menu); i++) {
        std::wstring t = MenuText(menu, i);
        size_t p = t.find(L'&');
        if (p != std::wstring::npos && p + 1 < t.size() && towlower(t[p + 1]) == towlower(ch))
            return i;
    }
    return -1;
}

// ---------------------------------------------------------------- drawing

static void Blit(HDC dc, HDC src, const Image& img, RECT from, RECT to) {
    from.left = std::max<LONG>(from.left, 0);
    from.top = std::max<LONG>(from.top, 0);
    from.right = std::min<LONG>(from.right, img.w);
    from.bottom = std::min<LONG>(from.bottom, img.h);
    int sw = from.right - from.left, sh = from.bottom - from.top;
    int dw = to.right - to.left, dh = to.bottom - to.top;
    if (sw <= 0 || sh <= 0 || dw <= 0 || dh <= 0) return;
    SelectObject(src, img.bmp);
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    AlphaBlend(dc, to.left, to.top, dw, dh, src, from.left, from.top, sw, sh, bf);
}

// Draws a frame side: fixed start, tiled or stretched middle, fixed end.
// `half` is the active or inactive part of the image.
static void DrawSide(HDC dc, HDC src, const Image& img, RECT half, RECT dst, bool horizontal,
                     int begin, int end, bool tile, const Layout& m) {
    int srcLen = horizontal ? half.right - half.left : half.bottom - half.top;
    int dstLen = horizontal ? dst.right - dst.left : dst.bottom - dst.top;
    auto part = [&](RECT base, int a, int b) {
        RECT r = base;
        if (horizontal) { r.left = base.left + a; r.right = base.left + b; }
        else { r.top = base.top + a; r.bottom = base.top + b; }
        return r;
    };
    int db = std::min(m.S(begin), dstLen), de = std::min(m.S(end), dstLen - db);
    Blit(dc, src, img, part(half, 0, begin), part(dst, 0, db));
    Blit(dc, src, img, part(half, srcLen - end, srcLen), part(dst, dstLen - de, dstLen));
    int mid = srcLen - begin - end;
    if (mid <= 0) return;
    if (!tile) {
        Blit(dc, src, img, part(half, begin, srcLen - end), part(dst, db, dstLen - de));
        return;
    }
    int step = std::max(1, m.S(mid));
    for (int p = db; p < dstLen - de; p += step) {
        int len = std::min(step, dstLen - de - p);
        int srcPart = std::max(1, MulDiv(mid, len, step));
        Blit(dc, src, img, part(half, begin, begin + srcPart), part(dst, p, p + len));
    }
}

static void DrawFrame(HDC dc, HWND hwnd, const WindowState* st, const Layout& m) {
    const Skin& s = *g_skin;
    HDC src = CreateCompatibleDC(dc);
    HGDIOBJ oldSrc = GetCurrentObject(src, OBJ_BITMAP);
    bool on = st->active;
    RECT v = m.vis;

    // Top and bottom images: active half above, inactive half below.
    int th = s.T(), bh = s.B(), lw = s.L(), rw = s.R();
    RECT topHalf = {0, on ? 0 : th, s.top.w, on ? th : 2 * th};
    DrawSide(dc, src, s.top, topHalf, {v.left + m.l, v.top, v.right - m.r, v.top + m.t}, true,
             s.topBegin, s.topEnd, s.tileTop, m);
    if (m.b) {
        RECT bottomHalf = {0, on ? 0 : bh, s.bottom.w, on ? bh : 2 * bh};
        DrawSide(dc, src, s.bottom, bottomHalf, {v.left + m.l, v.bottom - m.b, v.right - m.r, v.bottom},
                 true, s.bottomBegin, s.bottomEnd, s.tileBottom, m);
    }
    // Left and right images: active half on the left, inactive on the right.
    if (m.l) {
        RECT leftHalf = {on ? 0 : lw, 0, on ? lw : 2 * lw, s.left.h};
        DrawSide(dc, src, s.left, leftHalf, {v.left, v.top, v.left + m.l, v.bottom}, false,
                 s.leftBegin, s.leftEnd, s.tileLeft, m);
    }
    if (m.r) {
        RECT rightHalf = {on ? 0 : rw, 0, on ? rw : 2 * rw, s.right.h};
        DrawSide(dc, src, s.right, rightHalf, {v.right - m.r, v.top, v.right, v.bottom}, false,
                 s.rightBegin, s.rightEnd, s.tileRight, m);
    }

    // Title
    WCHAR text[512] = {};
    InternalGetWindowText(hwnd, text, 512);
    LOGFONTW lf = {};
    lf.lfHeight = -m.S(MulDiv(s.fontSize, 96, 72));
    lf.lfWeight = s.bold ? FW_BOLD : FW_NORMAL;
    lf.lfItalic = s.italic;
    lf.lfUnderline = s.underline;
    lf.lfCharSet = DEFAULT_CHARSET;
    lstrcpynW(lf.lfFaceName, s.font.c_str(), LF_FACESIZE);
    HFONT font = CreateFontIndirectW(&lf);
    HGDIOBJ oldFont = SelectObject(dc, font);
    SIZE sz = {};
    GetTextExtentPoint32W(dc, text, lstrlenW(text), &sz);
    int minX = v.left + m.S(s.titleX);
    int maxX = v.right - m.S(s.titleClip);
    int tw = std::max(0, std::min<int>(sz.cx, maxX - minX));
    int x = minX;
    if (s.titleAlign == TOP) x = (v.left + v.right - tw) / 2;
    if (s.titleAlign == TOPRIGHT) x = v.right - m.S(s.titleX) - tw;
    x = std::max(x, minX);
    RECT tr = {x, v.top + m.S(s.titleY), x + tw, v.top + m.t};

    if (s.title.bmp && tw > 0) {
        int half = s.title.h / 2;
        RECT from = {0, on ? 0 : half, s.title.w, on ? half : 2 * half};
        RECT to = {x - m.S(s.titleBegin), v.top, x + tw + m.S(s.titleEnd), v.top + m.S(half)};
        DrawSide(dc, src, s.title, from, to, true, s.titleBegin, s.titleEnd, s.titleTile, m);
    }
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, on ? s.active : s.inactive);
    DrawTextW(dc, text, -1, &tr, DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
    SelectObject(dc, oldFont);
    DeleteObject(font);

    // Icon
    if (!IsRectEmpty(&m.icon)) {
        HICON icon = (HICON)SendMessageW(hwnd, WM_GETICON, ICON_SMALL2, m.dpi);
        if (!icon) icon = (HICON)GetClassLongPtrW(hwnd, GCLP_HICONSM);
        if (!icon) icon = LoadIconW(nullptr, IDI_APPLICATION);
        DrawIconEx(dc, m.icon.left, m.icon.top, icon, m.icon.right - m.icon.left,
                   m.icon.bottom - m.icon.top, 0, nullptr, DI_NORMAL);
    }

    // Buttons
    for (int i = 0; i < BTN_COUNT; i++) {
        if (IsRectEmpty(&m.buttons[i])) continue;
        const Image* img = &s.buttons[i].img;
        if (i == BTN_MAX && IsZoomed(hwnd) && s.restore.bmp) img = &s.restore;
        bool enabled = ButtonEnabled(hwnd, i);
        bool pressed = st->pressed == i && st->pressedInside;
        bool hover = st->pressed == BTN_NONE && st->hover == i;
        int frame;
        if (FrameCount(i) == 6) {
            frame = on ? F_NORMAL : F_INACTIVE;
            if (!enabled) frame = on ? F_DISABLED : F_INACTIVE_DISABLED;
            else if (pressed) frame = F_PRESSED;
            else if (hover) frame = F_HOVER;
        } else {
            bool x = i == BTN_ONTOP ? (GetWindowLongW(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0
                                    : st->rolled;
            frame = on ? (x ? T_X_NORMAL : T_NORMAL) : (x ? T_X_INACTIVE : T_INACTIVE);
            if (!enabled) frame = on ? T_DISABLED : T_INACTIVE_DISABLED;
            else if (pressed) frame = x ? T_X_PRESSED : T_PRESSED;
            else if (hover) frame = x ? T_X_HOVER : T_HOVER;
        }
        int fw = img->w / FrameCount(i);
        Blit(dc, src, *img, {fw * frame, 0, fw * (frame + 1), img->h}, m.buttons[i]);
    }

    // Menu bar
    if (m.menu) {
        RECT bar = {v.left + m.l, v.top + m.t, v.right - m.r, v.top + m.t + m.menu};
        FillRect(dc, &bar, GetSysColorBrush(COLOR_MENU));
        HMENU menu = GetMenu(hwnd);
        std::vector<RECT> rects = MenuRects(hwnd, m);
        HFONT mf = MenuFont(m.dpi);
        oldFont = SelectObject(dc, mf);
        for (int i = 0; i < (int)rects.size(); i++) {
            bool open = st->openMenu == i;
            if (open) FillRect(dc, &rects[i], GetSysColorBrush(COLOR_HIGHLIGHT));
            SetTextColor(dc, GetSysColor(open ? COLOR_HIGHLIGHTTEXT : COLOR_MENUTEXT));
            std::wstring t = MenuText(menu, i);
            DrawTextW(dc, t.c_str(), -1, &rects[i], DT_SINGLELINE | DT_CENTER | DT_VCENTER);
        }
        SelectObject(dc, oldFont);
        DeleteObject(mf);
    }

    SelectObject(src, oldSrc);
    DeleteDC(src);
}

// Offscreen copy of the whole window, filled with the key color.
struct Canvas {
    HDC dc;
    HBITMAP bmp;
    HGDIOBJ old;
    DWORD* bits = nullptr;

    Canvas(HDC ref, int w, int h) {
        BITMAPINFO bi = {};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
        dc = CreateCompatibleDC(ref);
        bmp = CreateDIBSection(ref, &bi, DIB_RGB_COLORS, (void**)&bits, nullptr, 0);
        old = bmp ? SelectObject(dc, bmp) : nullptr;
        if (bits) std::fill(bits, bits + (size_t)w * h, KEY_COLOR);
    }
    ~Canvas() {
        if (old) SelectObject(dc, old);
        if (bmp) DeleteObject(bmp);
        DeleteDC(dc);
    }
};

static void Paint(HWND hwnd, WindowState* st) {
    if (!IsSkinned(hwnd) || IsIconic(hwnd) || !IsWindowVisible(hwnd)) return;
    Layout m = GetLayout(hwnd);
    if (m.width <= 0 || m.height <= 0) return;
    st->painting = true;
    HDC wdc = GetWindowDC(hwnd);
    st->painting = false;
    {
        Canvas c(wdc, m.width, m.height);
        if (c.bits) {
            DrawFrame(c.dc, hwnd, st, m);
            // Never paint over the client area.
            ExcludeClipRect(wdc, m.vis.left + m.l, m.vis.top + m.t + m.menu,
                            m.vis.right - m.r, m.vis.bottom - m.b);
            // Magenta only marks the holes of the window shape: it must never
            // reach the screen, not even while the region is changing.
            TransparentBlt(wdc, 0, 0, m.width, m.height, c.dc, 0, 0, m.width, m.height,
                           RGB(255, 0, 255));
        }
    }
    ReleaseDC(hwnd, wdc);
}

// Cuts the window shape out of the magenta pixels of the frame.
static void UpdateRegion(HWND hwnd, WindowState* st) {
    // SetWindowRgn sends WM_WINDOWPOSCHANGED, which leads back here.
    if (IsIconic(hwnd) || st->ownRegion) return;
    Layout m = GetLayout(hwnd);
    if (IsZoomed(hwnd) || m.width <= 0 || m.height <= 0) {
        // Only remove a region that is there: removing none still changes the
        // frame, which would loop forever.
        RECT box;
        if (GetWindowRgnBox(hwnd, &box) != ERROR) {
            st->ownRegion = true;
            SetWindowRgn(hwnd, nullptr, TRUE);
            st->ownRegion = false;
        }
        return;
    }
    HDC wdc = GetWindowDC(hwnd);
    HRGN rgn = CreateRectRgn(0, 0, m.width, m.height);
    {
        Canvas c(wdc, m.width, m.height);
        if (c.bits) {
            DrawFrame(c.dc, hwnd, st, m);
            GdiFlush();
            for (int y = 0; y < m.height; y++) {
                bool fullRow = y < m.t || y >= m.height - m.b;
                const DWORD* row = c.bits + (size_t)y * m.width;
                for (int x = 0; x < m.width;) {
                    if (!fullRow && x == m.l) x = std::max(m.l + 1, m.width - m.r);
                    if (x >= m.width) break;
                    int start = x;
                    // The client area is magenta too: don't run into it.
                    int stop = !fullRow && x < m.l ? m.l : m.width;
                    while (x < stop && (row[x] & 0xFFFFFF) == 0xFF00FF) x++;
                    if (x > start) {
                        HRGN hole = CreateRectRgn(start, y, x, y + 1);
                        CombineRgn(rgn, rgn, hole, RGN_DIFF);
                        DeleteObject(hole);
                    } else {
                        x++;
                    }
                }
            }
        }
    }
    ReleaseDC(hwnd, wdc);

    st->shaped = true;
    HRGN current = CreateRectRgn(0, 0, 0, 0);
    bool same = GetWindowRgn(hwnd, current) != ERROR && EqualRgn(current, rgn);
    DeleteObject(current);
    // The system owns the region after a successful SetWindowRgn.
    if (same) {
        DeleteObject(rgn);
        return;
    }
    st->ownRegion = true;
    if (!SetWindowRgn(hwnd, rgn, TRUE)) DeleteObject(rgn);
    st->ownRegion = false;
}

// ---------------------------------------------------------------- window proc

static void RefreshFrame(HWND hwnd) {
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    RedrawWindow(hwnd, nullptr, nullptr, RDW_FRAME | RDW_INVALIDATE | RDW_ALLCHILDREN);
}

static void SetRolled(HWND hwnd, WindowState* st, bool rolled) {
    if (st->rolled == rolled) return;
    RECT wr;
    GetWindowRect(hwnd, &wr);
    if (rolled) st->unrolledHeight = wr.bottom - wr.top;
    st->rolled = rolled;
    int height = st->unrolledHeight;
    UINT flags = SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED;
    if (rolled) {
        Layout m = GetLayout(hwnd);
        height = g_skin->rollupHeight > 0 ? m.S(g_skin->rollupHeight) : m.t + m.b;
        // Programs with a minimum window size (Total Commander) must not get a
        // say, or only the menu bar disappears.
        flags |= SWP_NOSENDCHANGING;
    }
    SetWindowPos(hwnd, nullptr, 0, 0, wr.right - wr.left, height, flags);
    RedrawWindow(hwnd, nullptr, nullptr, RDW_FRAME | RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}

static void SetOnTop(HWND hwnd, WindowState* st, bool onTop) {
    st->madeTopmost = onTop;
    SetWindowPos(hwnd, onTop ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    Paint(hwnd, st);
}

// Grows or shrinks the window so that a frame change keeps the client size,
// otherwise a thicker skin would clip dialog controls.
static void KeepClientSize(HWND hwnd, const RECT& before) {
    // Programs save the size of resizable windows and restore it on the next
    // start, so resizing them here would add up on every launch.
    if (GetWindowLongW(hwnd, GWL_STYLE) & WS_THICKFRAME) return;
    if (IsZoomed(hwnd) || IsIconic(hwnd) || IsRectEmpty(&before)) return;
    RECT wr, now;
    GetWindowRect(hwnd, &wr);
    GetClientRect(hwnd, &now);
    int dx = before.right - now.right, dy = before.bottom - now.bottom;
    if (!dx && !dy) return;
    SetWindowPos(hwnd, nullptr, 0, 0, wr.right - wr.left + dx, wr.bottom - wr.top + dy,
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

static void Restore(HWND hwnd) {
    DWMNCRENDERINGPOLICY policy = DWMNCRP_USEWINDOWSTYLE;
    DwmSetWindowAttribute(hwnd, DWMWA_NCRENDERING_POLICY, &policy, sizeof(policy));
    SetWindowTheme(hwnd, nullptr, nullptr);
    SetWindowRgn(hwnd, nullptr, TRUE);
}

static void Forget(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_mutex);
    std::erase(g_windows, hwnd);
}

static LRESULT HitTest(HWND hwnd, LPARAM lp) {
    Layout m = GetLayout(hwnd);
    RECT wr;
    GetWindowRect(hwnd, &wr);
    POINT p = {GET_X_LPARAM(lp) - wr.left, GET_Y_LPARAM(lp) - wr.top};
    int button = ButtonAt(m, p);
    if (button == BTN_MIN) return HTMINBUTTON;
    if (button == BTN_MAX) return HTMAXBUTTON;
    if (button == BTN_CLOSE) return HTCLOSE;
    if (button == BTN_ONTOP) return HT_ONTOP;
    if (button == BTN_ROLLUP) return HT_ROLLUP;
    if (PtInRect(&m.icon, p)) return HTSYSMENU;

    WindowState* st = StateOf(hwnd);
    if ((GetWindowLongW(hwnd, GWL_STYLE) & WS_THICKFRAME) && !IsZoomed(hwnd) &&
        !(st && st->rolled)) {
        int grab = MulDiv(5, m.dpi, 96), corner = MulDiv(16, m.dpi, 96);
        bool left = p.x < std::max(m.l, grab), right = p.x >= m.width - std::max(m.r, grab);
        bool top = p.y < grab, bottom = p.y >= m.height - std::max(m.b, grab);
        if (top || bottom) {
            if (p.x < corner) return top ? HTTOPLEFT : HTBOTTOMLEFT;
            if (p.x >= m.width - corner) return top ? HTTOPRIGHT : HTBOTTOMRIGHT;
            return top ? HTTOP : HTBOTTOM;
        }
        if (left) return p.y >= m.height - corner ? HTBOTTOMLEFT : HTLEFT;
        if (right) return p.y >= m.height - corner ? HTBOTTOMRIGHT : HTRIGHT;
    }
    if (p.y < m.vis.top + m.t) return HTCAPTION;
    if (p.y < m.vis.top + m.t + m.menu) return HTMENU;
    if (p.x < m.vis.left + m.l || p.x >= m.vis.right - m.r || p.y >= m.vis.bottom - m.b)
        return HTBORDER;
    return HTCLIENT;
}

// Frame messages. Called from the subclass and from the DefWindowProc hook,
// because other mods may send them straight to DefWindowProc.
static bool HandleNc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, WindowState* st, LRESULT& res) {
    switch (msg) {
        case WM_NCCALCSIZE: {
            if (IsIconic(hwnd)) return false;
            RECT* rc = (RECT*)lp;  // first member of NCCALCSIZE_PARAMS too
            Layout m = GetLayout(hwnd, rc);
            RECT client = {rc->left + m.vis.left + m.l, rc->top + m.vis.top + m.t + m.menu,
                           rc->left + m.vis.right - m.r, rc->top + m.vis.bottom - m.b};
            client.right = std::max(client.right, client.left);
            client.bottom = std::max(client.bottom, client.top);
            *rc = client;
            res = 0;
            return true;
        }

        case WM_NCPAINT:
            if (IsIconic(hwnd)) return false;
            Paint(hwnd, st);
            res = 0;
            return true;

        case 0x00AE:  // WM_NCUAHDRAWCAPTION
        case 0x00AF:  // WM_NCUAHDRAWFRAME
            res = 0;
            return true;

        case WM_NCHITTEST:
            if (IsIconic(hwnd)) return false;
            res = HitTest(hwnd, lp);
            return true;

        case WM_NCLBUTTONDOWN:
        case WM_NCLBUTTONDBLCLK: {
            int button = wp == HTMINBUTTON ? BTN_MIN
                         : wp == HTMAXBUTTON ? BTN_MAX
                         : wp == HTCLOSE ? BTN_CLOSE
                         : wp == HT_ONTOP ? BTN_ONTOP
                         : wp == HT_ROLLUP ? BTN_ROLLUP : BTN_NONE;
            if (button != BTN_NONE) {
                if (ButtonEnabled(hwnd, button)) {
                    st->pressed = button;
                    st->pressedInside = true;
                    SetCapture(hwnd);
                    Paint(hwnd, st);
                }
                res = 0;
                return true;
            }
            if (wp == HTMENU) {
                Layout m = GetLayout(hwnd);
                RECT wr;
                GetWindowRect(hwnd, &wr);
                POINT p = {GET_X_LPARAM(lp) - wr.left, GET_Y_LPARAM(lp) - wr.top};
                std::vector<RECT> rects = MenuRects(hwnd, m);
                for (int i = 0; i < (int)rects.size(); i++) {
                    if (PtInRect(&rects[i], p)) {
                        OpenMenu(hwnd, st, i);
                        break;
                    }
                }
                res = 0;
                return true;
            }
            return false;
        }
    }
    return false;
}

static LRESULT CALLBACK SubclassProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR ref) {
    WindowState* st = (WindowState*)ref;

    if (msg == g_msgAttach) {
        DWMNCRENDERINGPOLICY policy = DWMNCRP_DISABLED;
        DwmSetWindowAttribute(hwnd, DWMWA_NCRENDERING_POLICY, &policy, sizeof(policy));
        SetWindowTheme(hwnd, L"", L"");
        st->active = GetForegroundWindow() == hwnd;
        RECT client;
        GetClientRect(hwnd, &client);
        RefreshFrame(hwnd);
        KeepClientSize(hwnd, client);
        UpdateRegion(hwnd, st);
        return 0;
    }
    if (msg == g_msgDetach) {
        // Nothing could undo these without the buttons.
        if (!IsIconic(hwnd) && !IsZoomed(hwnd)) {
            SetRolled(hwnd, st, false);
        } else if (st->rolled || st->restoreHeight) {
            // Give back the height it will be restored to.
            st->rolled = false;
            WINDOWPLACEMENT place = {sizeof(place)};
            if (GetWindowPlacement(hwnd, &place)) {
                place.rcNormalPosition.bottom = place.rcNormalPosition.top + st->unrolledHeight;
                place.showCmd = !IsWindowVisible(hwnd) ? SW_HIDE
                                : IsIconic(hwnd)       ? SW_SHOWMINNOACTIVE
                                                       : SW_SHOWMAXIMIZED;
                SetWindowPlacement(hwnd, &place);
            }
        }
        if (st->madeTopmost) SetOnTop(hwnd, st, false);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, SubclassProc);
        RemovePropW(hwnd, STATE_PROP);
        KillTimer(hwnd, REPAINT_TIMER);
        RECT client;
        GetClientRect(hwnd, &client);
        Restore(hwnd);
        RefreshFrame(hwnd);
        KeepClientSize(hwnd, client);
        delete st;
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        Forget(hwnd);
        RemovePropW(hwnd, STATE_PROP);
        delete st;
        return DefSubclassProc(hwnd, msg, wp, lp);
    }
    if (!IsSkinned(hwnd)) {
        // For example a full-screen mode without caption.
        if (st->shaped && (msg == WM_STYLECHANGED || msg == WM_WINDOWPOSCHANGED)) {
            st->shaped = false;
            st->ownRegion = true;
            SetWindowRgn(hwnd, nullptr, TRUE);
            st->ownRegion = false;
        }
        return DefSubclassProc(hwnd, msg, wp, lp);
    }

    LRESULT handled = 0;
    if (HandleNc(hwnd, msg, wp, lp, st, handled)) return handled;

    switch (msg) {
        // Themed menu bar painting (also used by dark mode code in programs):
        // it would draw the system menu bar over ours.
        case 0x0091:  // WM_UAHDRAWMENU
        case 0x0092:  // WM_UAHDRAWMENUITEM
            Paint(hwnd, st);
            return TRUE;

        case WM_NCACTIVATE: {
            st->active = wp;
            // lParam -1 stops the default caption painting. Chromium and
            // Electron windows draw a classic frame anyway, so for them the
            // message doesn't reach the program (it still gets WM_ACTIVATE).
            WCHAR cls[32] = {};
            GetClassNameW(hwnd, cls, 32);
            LRESULT res = wcsncmp(cls, L"Chrome_WidgetWin_", 17) == 0
                              ? DefWindowProcW(hwnd, msg, wp, -1)
                              : DefSubclassProc(hwnd, msg, wp, -1);
            if (StateOf(hwnd) != st) return res;
            Paint(hwnd, st);
            SetTimer(hwnd, REPAINT_TIMER, 50, nullptr);
            return res;
        }

        case WM_ACTIVATE:
            SetTimer(hwnd, REPAINT_TIMER, 50, nullptr);
            break;

        case WM_TIMER:
            if (wp == REPAINT_TIMER) {
                KillTimer(hwnd, REPAINT_TIMER);
                Paint(hwnd, st);
                return 0;
            }
            break;

        case WM_SETTEXT:
        case WM_SETICON:
        case WM_STYLECHANGED: {
            LRESULT res = DefSubclassProc(hwnd, msg, wp, lp);
            if (StateOf(hwnd) != st) return res;
            Paint(hwnd, st);
            return res;
        }

        case WM_WINDOWPOSCHANGED: {
            LRESULT res = DefSubclassProc(hwnd, msg, wp, lp);
            if (StateOf(hwnd) != st) return res;
            const WINDOWPOS* pos = (const WINDOWPOS*)lp;
            if (!(pos->flags & SWP_NOSIZE) || (pos->flags & (SWP_FRAMECHANGED | SWP_SHOWWINDOW))) {
                UpdateRegion(hwnd, st);
                Paint(hwnd, st);
            }
            return res;
        }

        case WM_NCMOUSEMOVE: {
            Layout m = GetLayout(hwnd);
            RECT wr;
            GetWindowRect(hwnd, &wr);
            int button = ButtonAt(m, {GET_X_LPARAM(lp) - wr.left, GET_Y_LPARAM(lp) - wr.top});
            if (button != st->hover) {
                st->hover = button;
                Paint(hwnd, st);
            }
            TRACKMOUSEEVENT tme = {sizeof(tme), TME_LEAVE | TME_NONCLIENT, hwnd, 0};
            TrackMouseEvent(&tme);
            // The program must not see it: Office draws its own title bar
            // buttons on hover, and the default handling highlights the
            // system menu bar.
            return 0;
        }

        case WM_NCMOUSELEAVE:
            if (st->hover != BTN_NONE) {
                st->hover = BTN_NONE;
                Paint(hwnd, st);
            }
            return 0;

        case WM_NCMOUSEHOVER:
            return 0;

        case WM_EXITMENULOOP:
            if (st->openMenu >= 0) {
                st->openMenu = -1;
                Paint(hwnd, st);
            }
            break;

        case WM_MOUSEMOVE:
        case WM_LBUTTONUP: {
            if (st->pressed == BTN_NONE) break;
            Layout m = GetLayout(hwnd);
            RECT wr;
            GetWindowRect(hwnd, &wr);
            POINT p = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ClientToScreen(hwnd, &p);
            p.x -= wr.left;
            p.y -= wr.top;
            int button = st->pressed;
            bool inside = PtInRect(&m.buttons[button], p);
            if (msg == WM_MOUSEMOVE) {
                if (inside != st->pressedInside) {
                    st->pressedInside = inside;
                    Paint(hwnd, st);
                }
                return 0;
            }
            st->pressed = st->hover = BTN_NONE;
            ReleaseCapture();
            Paint(hwnd, st);
            if (inside && button == BTN_ONTOP) {
                SetOnTop(hwnd, st, !(GetWindowLongW(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST));
            } else if (inside && button == BTN_ROLLUP) {
                SetRolled(hwnd, st, !st->rolled);
            } else if (inside) {
                WPARAM command = button == BTN_CLOSE ? SC_CLOSE
                                 : button == BTN_MIN ? SC_MINIMIZE
                                 : IsZoomed(hwnd) ? SC_RESTORE : SC_MAXIMIZE;
                PostMessageW(hwnd, WM_SYSCOMMAND, command, 0);
            }
            return 0;
        }

        case WM_CAPTURECHANGED:
            if (st->pressed != BTN_NONE) {
                st->pressed = BTN_NONE;
                Paint(hwnd, st);
            }
            break;

        case WM_SYSCOMMAND:
            if (st->rolled && (wp & 0xFFF0) == SC_MAXIMIZE) SetRolled(hwnd, st, false);
            if (st->rolled && (wp & 0xFFF0) == SC_KEYMENU) break;
            // Alt, F10 and Alt+letter: open our menu bar instead of the system one.
            if ((wp & 0xFFF0) == SC_KEYMENU && lp != L' ' && GetMenu(hwnd) && !IsIconic(hwnd)) {
                int i = lp ? MenuMnemonic(hwnd, (WCHAR)lp) : 0;
                if (i >= 0) {
                    OpenMenu(hwnd, st, i);
                    return 0;
                }
            }
            break;

        case WM_WINDOWPOSCHANGING: {
            LRESULT res = DefSubclassProc(hwnd, msg, wp, lp);
            if (StateOf(hwnd) != st) return res;
            WINDOWPOS* pos = (WINDOWPOS*)lp;
            if (st->rolled && !(pos->flags & SWP_NOSIZE) && !IsIconic(hwnd) && !IsZoomed(hwnd)) {
                Layout m = GetLayout(hwnd);
                pos->cy = g_skin->rollupHeight > 0 ? m.S(g_skin->rollupHeight) : m.t + m.b;
            }
            return res;
        }

        case WM_SIZE:
            // Maximized by dragging or snapping while rolled up.
            if (st->rolled && wp == SIZE_MAXIMIZED) {
                st->rolled = false;
                st->restoreHeight = true;
                RefreshFrame(hwnd);
            } else if (st->restoreHeight && wp == SIZE_RESTORED) {
                st->restoreHeight = false;
                RECT wr;
                GetWindowRect(hwnd, &wr);
                SetWindowPos(hwnd, nullptr, 0, 0, wr.right - wr.left, st->unrolledHeight,
                             SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
            break;

        case WM_GETMINMAXINFO: {
            LRESULT res = DefSubclassProc(hwnd, msg, wp, lp);
            if (StateOf(hwnd) != st) return res;
            MINMAXINFO* info = (MINMAXINFO*)lp;
            Layout m = GetLayout(hwnd);
            LONG minWidth = m.l + m.r + m.S(g_skin->titleClip + g_skin->titleX);
            info->ptMinTrackSize.x = std::max(info->ptMinTrackSize.x, minWidth);
            if (st->rolled) info->ptMinTrackSize.y = m.t + m.b;
            return res;
        }
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

// ---------------------------------------------------------------- attach

static void Attach(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (g_unloading || pid != GetCurrentProcessId() || StateOf(hwnd) || !IsSkinned(hwnd)) return;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (g_unloading) return;
        if (std::find(g_windows.begin(), g_windows.end(), hwnd) != g_windows.end()) return;
        g_windows.push_back(hwnd);
    }
    WCHAR cls[64] = {};
    GetClassNameW(hwnd, cls, 64);
    Wh_Log(L"Skinning %p, class %s", hwnd, cls);
    WindowState* st = new WindowState;
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, SubclassProc, (DWORD_PTR)st)) {
        delete st;
        Forget(hwnd);
        return;
    }
    SetPropW(hwnd, STATE_PROP, st);
    SendMessageW(hwnd, g_msgAttach, 0, 0);
}

static BOOL CALLBACK AttachProc(HWND hwnd, LPARAM) {
    Attach(hwnd);
    return TRUE;
}

static void AttachAll() {
    EnumWindows(AttachProc, 0);
}

static void DetachAll() {
    std::vector<HWND> windows;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        windows.swap(g_windows);
    }
    for (HWND hwnd : windows) SendMessageW(hwnd, g_msgDetach, 0, 0);
}

// A program isn't ready for new window messages while it's still creating the
// window (Total Commander fails to start), so attach from its message loop.
// Windows shown earlier are caught by ShowWindow and activation.
static void AttachLater(HWND hwnd, DWORD style) {
    if (hwnd && !(style & WS_CHILD) && (style & WS_CAPTION) == WS_CAPTION)
        PostMessageW(hwnd, g_msgLater, 0, 0);
}

// Windows are never skinned while the program is still creating or showing
// them (SciTE and Total Commander then fail to start), only once their message
// loop runs, as when the mod is enabled on a running program.
static void RequestAttach(HWND hwnd) {
    if (hwnd && !StateOf(hwnd)) AttachLater(hwnd, GetWindowLongW(hwnd, GWL_STYLE));
}

static void AttachNow(HWND hwnd) {
    if (IsWindowVisible(hwnd)) Attach(hwnd);
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
static CreateWindowExW_t CreateWindowExW_Original;
static HWND WINAPI CreateWindowExW_Hook(DWORD ex, LPCWSTR cls, LPCWSTR name, DWORD style, int x, int y,
                                        int w, int h, HWND parent, HMENU menu, HINSTANCE inst, LPVOID param) {
    HWND hwnd = CreateWindowExW_Original(ex, cls, name, style, x, y, w, h, parent, menu, inst, param);
    AttachLater(hwnd, style);
    return hwnd;
}

using CreateWindowExA_t = decltype(&CreateWindowExA);
static CreateWindowExA_t CreateWindowExA_Original;
static HWND WINAPI CreateWindowExA_Hook(DWORD ex, LPCSTR cls, LPCSTR name, DWORD style, int x, int y,
                                        int w, int h, HWND parent, HMENU menu, HINSTANCE inst, LPVOID param) {
    HWND hwnd = CreateWindowExA_Original(ex, cls, name, style, x, y, w, h, parent, menu, inst, param);
    AttachLater(hwnd, style);
    return hwnd;
}

// Dialogs aren't created through CreateWindowEx: catch them on activation.
using DefDlgProcW_t = decltype(&DefDlgProcW);
static DefDlgProcW_t DefDlgProcW_Original;
static LRESULT WINAPI DefDlgProcW_Hook(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_NCACTIVATE)
        RequestAttach(hwnd);
    else if (msg == g_msgLater)
        AttachNow(hwnd);
    return DefDlgProcW_Original(hwnd, msg, wp, lp);
}

// Some frames (UWP hosts, windows made by internal functions) never pass
// through the hooks above: catch them when they're first activated.
static LRESULT OnDefWindowProc(WNDPROC original, HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if ((msg == WM_NCACTIVATE && wp) || msg == WM_STYLECHANGED)
        RequestAttach(hwnd);
    else if (msg == g_msgLater)
        AttachNow(hwnd);

    WindowState* st = StateOf(hwnd);
    if (st && IsSkinned(hwnd)) {
        if (msg == WM_NCACTIVATE && lp != -1) {
            st->active = wp;
            LRESULT res = original(hwnd, msg, wp, -1);
            Paint(hwnd, st);
            return res;
        }
        LRESULT res = 0;
        if (HandleNc(hwnd, msg, wp, lp, st, res)) return res;
    }
    return original(hwnd, msg, wp, lp);
}

using DefWindowProcW_t = decltype(&DefWindowProcW);
static DefWindowProcW_t DefWindowProcW_Original;
static LRESULT WINAPI DefWindowProcW_Hook(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    return OnDefWindowProc(DefWindowProcW_Original, hwnd, msg, wp, lp);
}

using DefWindowProcA_t = decltype(&DefWindowProcA);
static DefWindowProcA_t DefWindowProcA_Original;
static LRESULT WINAPI DefWindowProcA_Hook(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    return OnDefWindowProc(DefWindowProcA_Original, hwnd, msg, wp, lp);
}

// Some programs add the caption after creating the window.
using ShowWindow_t = decltype(&ShowWindow);
static ShowWindow_t ShowWindow_Original;
static BOOL WINAPI ShowWindow_Hook(HWND hwnd, int cmd) {
    BOOL res = ShowWindow_Original(hwnd, cmd);
    if (cmd != SW_HIDE) RequestAttach(hwnd);
    return res;
}

// Programs like Office cut their own window shape, which would clip the skin.
using SetWindowRgn_t = decltype(&SetWindowRgn);
static SetWindowRgn_t SetWindowRgn_Original;
static int WINAPI SetWindowRgn_Hook(HWND hwnd, HRGN rgn, BOOL redraw) {
    WindowState* st = StateOf(hwnd);
    if (st && !st->ownRegion && IsSkinned(hwnd)) {
        if (rgn) DeleteObject(rgn);
        return 1;
    }
    return SetWindowRgn_Original(hwnd, rgn, redraw);
}

// The frame belongs to the skin. Programs that draw their own title or menu bar
// through a window DC (Total Commander, Office) get one clipped to the client.
static void ProtectFrame(HWND hwnd, HDC dc) {
    WindowState* st = dc ? StateOf(hwnd) : nullptr;
    if (!st || st->painting || !IsSkinned(hwnd) || IsIconic(hwnd)) return;
    Layout m = GetLayout(hwnd);
    IntersectClipRect(dc, m.vis.left + m.l, m.vis.top + m.t + m.menu, m.vis.right - m.r,
                      m.vis.bottom - m.b);}

using GetWindowDC_t = decltype(&GetWindowDC);
static GetWindowDC_t GetWindowDC_Original;
static HDC WINAPI GetWindowDC_Hook(HWND hwnd) {
    HDC dc = GetWindowDC_Original(hwnd);
    ProtectFrame(hwnd, dc);
    return dc;
}

using GetDCEx_t = decltype(&GetDCEx);
static GetDCEx_t GetDCEx_Original;
static HDC WINAPI GetDCEx_Hook(HWND hwnd, HRGN clip, DWORD flags) {
    HDC dc = GetDCEx_Original(hwnd, clip, flags);
    if (flags & DCX_WINDOW) ProtectFrame(hwnd, dc);
    return dc;
}

// ------------------------------------------------------------- Office glass

// With desktop composition, Office 2007 turns the top of its client area into
// glass (the Quick Access Toolbar row). The skinned window has no system frame
// behind it, so the desktop shows through. Telling Office that composition is
// off makes it paint that area opaque.
static bool g_isOffice;

static bool IsOfficeProcess() {
    WCHAR path[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    const WCHAR* name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    for (PCWSTR exe : {L"winword.exe", L"excel.exe", L"powerpnt.exe", L"outlook.exe",
                       L"msaccess.exe"}) {
        if (_wcsicmp(name, exe) == 0) return true;
    }
    return false;
}

static bool HideComposition() {
    return g_isOffice && !g_unloading && EnsureSkin();
}

using DwmIsCompositionEnabled_t = decltype(&DwmIsCompositionEnabled);
static DwmIsCompositionEnabled_t DwmIsCompositionEnabled_Original;
static HRESULT WINAPI DwmIsCompositionEnabled_Hook(BOOL* enabled) {
    if (enabled && HideComposition()) {
        *enabled = FALSE;
        return S_OK;
    }
    return DwmIsCompositionEnabled_Original(enabled);
}

using DwmExtendFrame_t = decltype(&DwmExtendFrameIntoClientArea);
static DwmExtendFrame_t DwmExtendFrame_Original;
static HRESULT WINAPI DwmExtendFrame_Hook(HWND hwnd, const MARGINS* margins) {
    if (HideComposition()) {
        MARGINS none = {};
        return DwmExtendFrame_Original(hwnd, &none);
    }
    return DwmExtendFrame_Original(hwnd, margins);
}

// ---------------------------------------------------------------- mod entry

static void LoadSettings() {
    auto setting = [](PCWSTR name) {
        return std::wstring(WindhawkUtils::StringSetting::make(name).get());
    };
    std::wstring folder = setting(L"otherSkin");
    if (folder.empty()) folder = setting(L"skin");
    // Anything but a full path is a folder name inside the skins folder.
    if (folder.find_first_of(L":%") == std::wstring::npos && folder.rfind(L"\\\\", 0) != 0)
        folder = setting(L"skinsFolder") + L"\\" + folder;
    WCHAR expanded[MAX_PATH] = {};
    ExpandEnvironmentStringsW(folder.c_str(), expanded, MAX_PATH);
    g_scale = Wh_GetIntSetting(L"scale");
    std::lock_guard<std::recursive_mutex> lock(g_skinMutex);
    g_folder = expanded;
    g_skin.reset();
    g_skinTried = false;
}

BOOL Wh_ModInit() {
    g_msgAttach = RegisterWindowMessageW(L"ShellWMReloaded_Attach");
    g_msgDetach = RegisterWindowMessageW(L"ShellWMReloaded_Detach");
    g_msgLater = RegisterWindowMessageW(L"ShellWMReloaded_AttachLater");
    LoadSettings();
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);
    WindhawkUtils::SetFunctionHook(CreateWindowExA, CreateWindowExA_Hook, &CreateWindowExA_Original);
    WindhawkUtils::SetFunctionHook(DefDlgProcW, DefDlgProcW_Hook, &DefDlgProcW_Original);
    WindhawkUtils::SetFunctionHook(DefWindowProcW, DefWindowProcW_Hook, &DefWindowProcW_Original);
    WindhawkUtils::SetFunctionHook(DefWindowProcA, DefWindowProcA_Hook, &DefWindowProcA_Original);
    WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook, &ShowWindow_Original);
    WindhawkUtils::SetFunctionHook(SetWindowRgn, SetWindowRgn_Hook, &SetWindowRgn_Original);
    g_isOffice = IsOfficeProcess();
    if (g_isOffice) {
        WindhawkUtils::SetFunctionHook(DwmIsCompositionEnabled, DwmIsCompositionEnabled_Hook,
                                       &DwmIsCompositionEnabled_Original);
        WindhawkUtils::SetFunctionHook(DwmExtendFrameIntoClientArea, DwmExtendFrame_Hook,
                                       &DwmExtendFrame_Original);
    }
    WindhawkUtils::SetFunctionHook(GetWindowDC, GetWindowDC_Hook, &GetWindowDC_Original);
    WindhawkUtils::SetFunctionHook(GetDCEx, GetDCEx_Hook, &GetDCEx_Original);
    return TRUE;
}

void Wh_ModAfterInit() {
    AttachAll();
}

void Wh_ModSettingsChanged() {
    // No window may be skinned while the old skin is being replaced.
    g_unloading = true;
    DetachAll();
    LoadSettings();
    g_unloading = false;
    AttachAll();
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
    DetachAll();
}

void Wh_ModUninit() {
    g_skin.reset();
}
