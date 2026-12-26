// ==WindhawkMod==
// @id              notch-dock
// @name            Notch Dock
// @description     Replaces the taskbar with a pure black notch dock that grows out of the bottom edge, and a top notch: hover shows the time, click opens the controls.
// @version         1.0.0
// @author          alyx
// @github          https://github.com/humblestar507
// @homepage        https://github.com/humblestar507/notch-dock
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -DWIN32_LEAN_AND_MEAN -lgdiplus -lgdi32 -luser32 -ladvapi32 -ldwmapi -lshell32 -lshlwapi -lole32 -loleaut32 -luuid -lpropsys -lwlanapi -liphlpapi -lversion -lruntimeobject -lshcore
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Notch Dock

A replacement for the Windows taskbar: one pure black slab that grows out of
the bottom screen edge with soft shoulders, inspired by the Camera Control
overlay on iPhone. A second notch lives at the top edge: hover the top center
to see the time, click it to open quick controls for Wi-Fi, Bluetooth,
notifications, media playback, volume, settings, and system tray icons.

![Bottom Notch Dock with Live Window Preview](https://raw.githubusercontent.com/humblestar507/notch-dock/main/images/dock.png)

![Top Control Notch](https://raw.githubusercontent.com/humblestar507/notch-dock/main/images/top-notch.png)

## Features

- **Bottom Notch Dock:** Fluid critically-damped spring animations with smart
  hide (hides only when the active window overlaps the dock), auto-hide, or
  always-visible modes, plus automatic fullscreen/game detection.
- **Live Window Previews:** Hover any running app to grow a merged DWM live
  thumbnail tab directly out of the dock, seamlessly morphing from app to app.
- **Built-in App Launcher (Start Menu):** Press the Start button or the `Win`
  key to slide an integrated app launcher with instant search and pinned apps
  straight out of the dock (can be toggled off in settings to keep the native
  Windows Start menu).
- **Top Control Notch:** Hover the top-center edge to reveal the clock pill;
  click to expand media controls (SMTC with album art), volume slider, Wi-Fi,
  Bluetooth, notifications, settings, and live system tray icons.

## Controls

- **Left click on app:** Open, switch to, cycle windows, or minimize.
- **Drag app icon:** Reorder dock icons.
- **Middle click:** Open a new window (or close a hovered window preview).
- **Right click on app:** New window, pin/unpin, close window(s).
- **Right click on Start or top notch:** Task Manager, File Explorer, Settings,
  and a quick toggle to temporarily show the native Windows taskbar.
- **Scroll wheel over top notch:** Adjust system volume.

Dock pins start automatically from your existing Windows taskbar pins.

**Note on hiding the native taskbar:** When *Hide the system taskbar* is enabled,
the mod enables Windows' taskbar auto-hide (`ABM_SETSTATE`) so maximized windows
can use the full screen area, and restores your previous setting when unloaded
(including automatic per-user recovery on next load after an unclean Explorer exit).

**How this differs from other dock/island mods:** Unlike *Mac Island & Dock*,
*MacOS Style Dock*, or media-only Dynamic Island mods (which restyle the native
taskbar or render floating translucent macOS pills), Notch Dock replaces the
entire shell chrome with a custom pure-black GDI+/SDF renderer whose surfaces
fuse directly into the screen edges with concave shoulders, SDF-melted live DWM
window preview tabs, and an integrated multi-threaded Start menu launcher.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- dockMode: smart
  $name: Dock behaviour
  $options:
  - smart: Hide only when the active window touches the dock
  - autohide: Always hide, show at the bottom edge
  - always: Always visible
- dockIconPx: 32
  $name: Icon size (px at 100% scale)
- hideNativeTaskbar: true
  $name: Hide the system taskbar
- topIsland: true
  $name: Top notch
- dockStartMenu: true
  $name: Start menu in the dock style (slides out of the dock; button and Win key)
- skipFullscreen: true
  $name: Stay hidden over fullscreen apps and games
*/
// ==/WindhawkModSettings==

#include <winsock2.h>
#include <windows.h>
#include <windowsx.h>
#include <iphlpapi.h>
#include <wlanapi.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlwapi.h>
#include <propsys.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <objidl.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <string>
#include <vector>
#include <unordered_map>

using std::min;
using std::max;
#include <gdiplus.h>
#include <shcore.h>
#include <shellscalingapi.h>
#include <sddl.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Media.Control.h>

// ======================================================================
// GUIDs (declared here so the build does not depend on uuid libs)
// ======================================================================
static const GUID kCLSID_MMDeviceEnumerator = {0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}};
static const GUID kIID_IMMDeviceEnumerator = {0xA95664D2, 0x9614, 0x4F35, {0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6}};
static const GUID kIID_IAudioEndpointVolume = {0x5CDF2C82, 0x841E, 0x4546, {0x97, 0x22, 0x0C, 0xF7, 0x40, 0x78, 0x22, 0x9A}};
static const GUID kIID_IShellItemImageFactory = {0xBCC18B79, 0xBA16, 0x442F, {0x80, 0xC4, 0x8A, 0x59, 0xC3, 0x0C, 0x46, 0x3B}};
static const GUID kIID_IShellItem = {0x43826D1E, 0xE718, 0x42EE, {0xBC, 0x55, 0xA1, 0xE2, 0x61, 0xC3, 0x7B, 0xFE}};
static const GUID kCLSID_ShellLink = {0x00021401, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID kIID_IShellLinkW = {0x000214F9, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID kIID_IPersistFile = {0x0000010B, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID kIID_IPropertyStore = {0x886D8EEB, 0x8CF2, 0x4446, {0x8D, 0x02, 0xCD, 0xBA, 0x1D, 0xBD, 0xCF, 0x99}};
static const PROPERTYKEY kPKEY_AUMID = {{0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};

// ======================================================================
// settings
// ======================================================================
enum { MODE_SMART = 0, MODE_AUTOHIDE = 1, MODE_ALWAYS = 2 };
static int g_mode = MODE_SMART;
static int g_iconSize = 32;
static bool g_hideNative = true;
static bool g_topIsland = true;
static bool g_topClock = false;
static bool g_skipFullscreen = true;
static bool g_replaceStartSetting = true;

static void LoadSettings() {
    PCWSTR m = Wh_GetStringSetting(L"dockMode");
    g_mode = (m && !wcscmp(m, L"autohide")) ? MODE_AUTOHIDE : (m && !wcscmp(m, L"always")) ? MODE_ALWAYS : MODE_SMART;
    Wh_FreeStringSetting(m);
    g_iconSize = Wh_GetIntSetting(L"dockIconPx");
    if (g_iconSize < 14 || g_iconSize > 64) g_iconSize = 32;
    g_hideNative = Wh_GetIntSetting(L"hideNativeTaskbar") != 0;
    g_topIsland = Wh_GetIntSetting(L"topIsland") != 0;
    g_topClock = false;  // the top notch is always hidden until hovered
    g_replaceStartSetting = Wh_GetIntSetting(L"dockStartMenu") != 0;
    g_skipFullscreen = Wh_GetIntSetting(L"skipFullscreen") != 0;
}

// ======================================================================
// small helpers
// ======================================================================
static inline float Clamp01(float v) { return v < 0 ? 0 : (v > 1 ? 1 : v); }
static inline float Lerp(float a, float b, float t) { return a + (b - a) * t; }
static inline BYTE A8(float a) { return (BYTE)(Clamp01(a) * 255.0f + 0.5f); }
static float g_scale = 1.0f;
static void UpdateScale() {
    POINT o = {0, 0};
    HMONITOR m = MonitorFromPoint(o, MONITOR_DEFAULTTOPRIMARY);
    UINT dx = 96, dy = 96;
    if (m && SUCCEEDED(GetDpiForMonitor(m, MDT_EFFECTIVE_DPI, &dx, &dy)) && dx > 0)
        g_scale = dx / 96.0f;
    else
        g_scale = GetDpiForSystem() / 96.0f;
}
static float Scale() { return g_scale; }

static HMODULE ModModule() {
    HMODULE hm = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&ModModule, &hm);
    return hm;
}

// Prefix per-user storage keys with the current user's SID (mod storage in HKLM is machine-wide).
static const std::wstring& UserSidPrefix() {
    static std::wstring prefix = []() {
        std::wstring out;
        HANDLE tok = nullptr;
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tok)) {
            DWORD len = 0;
            GetTokenInformation(tok, TokenUser, nullptr, 0, &len);
            if (len > 0) {
                std::vector<BYTE> buf(len);
                if (GetTokenInformation(tok, TokenUser, buf.data(), len, &len)) {
                    auto* tu = (TOKEN_USER*)buf.data();
                    LPWSTR sidStr = nullptr;
                    if (ConvertSidToStringSidW(tu->User.Sid, &sidStr) && sidStr) {
                        out = std::wstring(sidStr) + L"_";
                        LocalFree(sidStr);
                    }
                }
            }
            CloseHandle(tok);
        }
        return out;
    }();
    return prefix;
}

static std::wstring UserKey(const std::wstring& name) { return UserSidPrefix() + name; }

static RECT PrimaryMon() {
    POINT o = {0, 0};
    HMONITOR m = MonitorFromPoint(o, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(m, &mi);
    return mi.rcMonitor;
}

static std::wstring Lower(std::wstring s) {
    for (auto& c : s) c = (WCHAR)towlower(c);
    return s;
}

static bool IEq(const std::wstring& a, const std::wstring& b) { return _wcsicmp(a.c_str(), b.c_str()) == 0; }

// Critically-damped-ish spring; integrates in small fixed substeps so it
// behaves the same at 60 Hz and at 165 Hz.
struct Spring {
    float x = 0, v = 0, t = 0, eps = 0.002f;
    void Snap(float val) { x = t = val; v = 0; }
    bool Step(float dt, float k, float zeta) {
        if (x == t && v == 0) return false;
        float c = 2.0f * zeta * sqrtf(k);
        while (dt > 0) {
            float h = dt < (1.0f / 480.0f) ? dt : (1.0f / 480.0f);
            float a = -k * (x - t) - c * v;
            v += a * h;
            x += v * h;
            dt -= h;
        }
        float tol = eps * (fabsf(t) > 1 ? fabsf(t) : 1);
        if (fabsf(x - t) < tol && fabsf(v) < tol * 8) {
            x = t;
            v = 0;
        }
        return true;
    }
};

// address of a temporary that lives to the end of the full expression
template <class T>
static T* Tmp(T&& t) { return &t; }

// exponential follower for hover fades
static bool Follow(float& v, float target, float dt, float rate) {
    if (v == target) return false;
    v += (target - v) * (1.0f - expf(-dt * rate));
    if (fabsf(v - target) < 0.004f) v = target;
    return true;
}

static void SendKeys(std::initializer_list<WORD> keys) {
    std::vector<INPUT> in;
    for (WORD k : keys) {
        INPUT i = {};
        i.type = INPUT_KEYBOARD;
        i.ki.wVk = k;
        in.push_back(i);
    }
    for (auto it = keys.end(); it != keys.begin();) {
        --it;
        INPUT i = {};
        i.type = INPUT_KEYBOARD;
        i.ki.wVk = *it;
        i.ki.dwFlags = KEYEVENTF_KEYUP;
        in.push_back(i);
    }
    SendInput((UINT)in.size(), in.data(), sizeof(INPUT));
}

static void Run(const std::wstring& what, PCWSTR args = nullptr) {
    ShellExecuteW(nullptr, nullptr, what.c_str(), args, nullptr, SW_SHOWNORMAL);
}

// ======================================================================
// layered surface (premultiplied DIB + UpdateLayeredWindow)
// ======================================================================
struct Surface {
    HWND hwnd = nullptr;
    HDC dc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ old = nullptr;
    Gdiplus::Bitmap* gb = nullptr;
    UINT32* px = nullptr;  // premultiplied BGRA, top-down
    int w = 0, h = 0;
    bool shown = false;

    void Free() {
        delete gb;
        gb = nullptr;
        if (dc) {
            SelectObject(dc, old);
            DeleteDC(dc);
            dc = nullptr;
        }
        if (bmp) {
            DeleteObject(bmp);
            bmp = nullptr;
        }
        w = h = 0;
    }
    bool Ensure(int W, int H) {
        if (bmp && w == W && h == H) return true;
        Free();
        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = W;
        bi.bmiHeader.biHeight = -H;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HDC screen = GetDC(nullptr);
        bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        dc = CreateCompatibleDC(screen);
        ReleaseDC(nullptr, screen);
        if (!bmp || !bits || !dc) {
            Free();
            return false;
        }
        old = SelectObject(dc, bmp);
        w = W;
        h = H;
        gb = new Gdiplus::Bitmap(W, H, W * 4, PixelFormat32bppPARGB, (BYTE*)bits);
        px = (UINT32*)bits;
        return true;
    }
    void Present(int X, int Y) {
        if (!dc) return;
        POINT dst = {X, Y};
        SIZE sz = {w, h};
        POINT src = {0, 0};
        BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(hwnd, nullptr, &dst, &sz, dc, &src, 0, &bf, ULW_ALPHA);
        if (!shown) {
            SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
            shown = true;
        }
    }
    void Hide() {
        if (shown) {
            ShowWindow(hwnd, SW_HIDE);
            shown = false;
        }
        Free();
    }
};

static Surface g_dock, g_top;

// ======================================================================
// drawing primitives
// ======================================================================
static void RoundPath(Gdiplus::GraphicsPath& p, Gdiplus::RectF r, float rad) {
    rad = fminf(rad, fminf(r.Width, r.Height) / 2);
    if (rad < 0.3f) {
        p.AddRectangle(r);
        return;
    }
    float d = rad * 2;
    p.AddArc(r.X, r.Y, d, d, 180, 90);
    p.AddArc(r.X + r.Width - d, r.Y, d, d, 270, 90);
    p.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0, 90);
    p.AddArc(r.X, r.Y + r.Height - d, d, d, 90, 90);
    p.CloseFigure();
}

static void FillRound(Gdiplus::Graphics& g, const Gdiplus::Color& c, Gdiplus::RectF r, float rad) {
    Gdiplus::GraphicsPath p;
    RoundPath(p, r, rad);
    Gdiplus::SolidBrush b(c);
    g.FillPath(&b, &p);
}

// The notch: a slab attached to a screen edge. Away from the edge it has
// convex corners (R); where it meets the edge it flares out into concave
// shoulders (F). All four bends are cubic curves with a soft handle, so the
// outline flows into the edge with no visible kink. W is the flat width
// between the two sides, the shoulders extend F beyond it. edgeY is the edge
// in window coordinates and fromTop picks the direction the slab grows in.
static void SmoothNotch(Gdiplus::GraphicsPath& path, float cx, float W, float H, float R, float F, bool fromTop,
                        float edgeY) {
    using Gdiplus::PointF;
    if (H <= 0.25f || W <= 0.5f) return;
    if (F + R > H) {
        float k = H / (F + R);
        F *= k;
        R *= k;
    }
    R = fminf(R, W / 2);
    const float K = 0.62f;  // softer than a circle (0.552)
    float xl = cx - W / 2, xr = cx + W / 2;
    float sg = fromTop ? 1.0f : -1.0f;
    auto P = [&](float x, float d) { return PointF(x, edgeY + sg * d); };
    path.StartFigure();
    path.AddLine(P(xl - F - 2, -3), P(xl - F, 0));
    path.AddBezier(P(xl - F, 0), P(xl - F + F * K, 0), P(xl, F - F * K), P(xl, F));
    path.AddLine(P(xl, F), P(xl, H - R));
    path.AddBezier(P(xl, H - R), P(xl, H - R + R * K), P(xl + R - R * K, H), P(xl + R, H));
    path.AddLine(P(xl + R, H), P(xr - R, H));
    path.AddBezier(P(xr - R, H), P(xr - R + R * K, H), P(xr, H - R + R * K), P(xr, H - R));
    path.AddLine(P(xr, H - R), P(xr, F));
    path.AddBezier(P(xr, F), P(xr, F - F * K), P(xr + F - F * K, 0), P(xr + F, 0));
    path.AddLine(P(xr + F, 0), P(xr + F + 2, -3));
    path.CloseFigure();
}

static void FillBlack(Gdiplus::Graphics& g, Gdiplus::GraphicsPath& path) {
    Gdiplus::SolidBrush b(Gdiplus::Color(255, 0, 0, 0));
    g.FillPath(&b, &path);
}

static void DrawBitmapAlpha(Gdiplus::Graphics& g, Gdiplus::Bitmap* bmp, Gdiplus::RectF r, float alpha) {
    using namespace Gdiplus;
    if (alpha >= 0.995f) {
        if ((int)bmp->GetWidth() == (int)lroundf(r.Width) && (int)bmp->GetHeight() == (int)lroundf(r.Height)) {
            g.DrawImage(bmp, (INT)lroundf(r.X), (INT)lroundf(r.Y));
            return;
        }
        g.DrawImage(bmp, r);
        return;
    }
    ColorMatrix cm = {{{1, 0, 0, 0, 0}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0}, {0, 0, 0, alpha, 0}, {0, 0, 0, 0, 1}}};
    ImageAttributes ia;
    ia.SetColorMatrix(&cm);
    g.DrawImage(bmp, r, 0, 0, (REAL)bmp->GetWidth(), (REAL)bmp->GetHeight(), UnitPixel, &ia);
}

// ======================================================================
// fonts
// ======================================================================
static Gdiplus::FontFamily* g_ffText = nullptr;
static Gdiplus::FontFamily* g_ffSemi = nullptr;
static Gdiplus::FontFamily* g_ffDisplay = nullptr;

static Gdiplus::FontFamily* PickFamily(std::initializer_list<PCWSTR> names) {
    for (PCWSTR n : names) {
        auto* f = new Gdiplus::FontFamily(n);
        if (f->IsAvailable()) return f;
        delete f;
    }
    return new Gdiplus::FontFamily(L"Segoe UI");
}

static void InitFonts() {
    g_ffText = PickFamily({L"Segoe UI Variable Text", L"Segoe UI"});
    g_ffSemi = PickFamily({L"Segoe UI Variable Text Semibold", L"Segoe UI Semibold", L"Segoe UI"});
    g_ffDisplay = PickFamily({L"Segoe UI Variable Display Semib", L"Segoe UI Variable Display Semibold",
                              L"Segoe UI Semibold", L"Segoe UI"});
}

static void FreeFonts() {
    delete g_ffText;
    delete g_ffSemi;
    delete g_ffDisplay;
    g_ffText = g_ffSemi = g_ffDisplay = nullptr;
}

static void Text(Gdiplus::Graphics& g, const std::wstring& s, Gdiplus::FontFamily* ff, float px, Gdiplus::RectF r,
                 Gdiplus::Color c, Gdiplus::StringAlignment ha = Gdiplus::StringAlignmentNear,
                 Gdiplus::StringAlignment va = Gdiplus::StringAlignmentCenter) {
    using namespace Gdiplus;
    Font f(ff, px, FontStyleRegular, UnitPixel);
    StringFormat sf;
    sf.SetAlignment(ha);
    sf.SetLineAlignment(va);
    sf.SetTrimming(StringTrimmingEllipsisCharacter);
    sf.SetFormatFlags(StringFormatFlagsNoWrap);
    SolidBrush b(c);
    g.DrawString(s.c_str(), -1, &f, r, &sf, &b);
}

// ======================================================================
// icons and app identity
// ======================================================================
static Gdiplus::Bitmap* BitmapFromHBITMAP(HBITMAP hb) {
    BITMAP bm = {};
    if (!GetObjectW(hb, sizeof(bm), &bm) || bm.bmWidth <= 0) return nullptr;
    int w = bm.bmWidth, h = abs(bm.bmHeight);
    std::vector<UINT32> px((size_t)w * h);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC dc = GetDC(nullptr);
    int ok = GetDIBits(dc, hb, 0, h, px.data(), &bi, DIB_RGB_COLORS);
    ReleaseDC(nullptr, dc);
    if (!ok) return nullptr;
    bool anyAlpha = false, premul = true;
    for (UINT32 p : px) {
        UINT32 a = p >> 24;
        if (a) anyAlpha = true;
        if (((p >> 16) & 255) > a || ((p >> 8) & 255) > a || (p & 255) > a) premul = false;
    }
    for (UINT32& p : px) {
        if (!anyAlpha) {
            p |= 0xFF000000u;
        } else if (!premul) {
            UINT32 a = p >> 24;
            UINT32 r = ((p >> 16) & 255) * a / 255, gg = ((p >> 8) & 255) * a / 255, b = (p & 255) * a / 255;
            p = (a << 24) | (r << 16) | (gg << 8) | b;
        }
    }
    auto* out = new Gdiplus::Bitmap(w, h, PixelFormat32bppPARGB);
    Gdiplus::BitmapData bd;
    Gdiplus::Rect rc(0, 0, w, h);
    if (out->LockBits(&rc, Gdiplus::ImageLockModeWrite, PixelFormat32bppPARGB, &bd) == Gdiplus::Ok) {
        for (int y = 0; y < h; y++) memcpy((BYTE*)bd.Scan0 + (size_t)y * bd.Stride, &px[(size_t)y * w], (size_t)w * 4);
        out->UnlockBits(&bd);
    }
    return out;
}

static Gdiplus::Bitmap* Resample(Gdiplus::Bitmap* src, int n) {
    if (!src) return nullptr;
    auto* out = new Gdiplus::Bitmap(n, n, PixelFormat32bppPARGB);
    {
        Gdiplus::Graphics g(out);
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        g.SetCompositingMode(Gdiplus::CompositingModeSourceCopy);
        g.DrawImage(src, Gdiplus::RectF(0, 0, (float)n, (float)n));
    }
    return out;
}

static Gdiplus::Bitmap* ShellIcon(const std::wstring& parsingName, int n) {
    if (parsingName.empty() || n <= 0) return nullptr;
    IShellItemImageFactory* f = nullptr;
    if (FAILED(SHCreateItemFromParsingName(parsingName.c_str(), nullptr, kIID_IShellItemImageFactory, (void**)&f)) || !f)
        return nullptr;
    HBITMAP hb = nullptr;
    int req = min(n * 2, 128);
    SIZE sz = {req, req};
    HRESULT hr = f->GetImage(sz, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &hb);
    if (FAILED(hr) || !hb) hr = f->GetImage(sz, SIIGBF_BIGGERSIZEOK, &hb);
    if (FAILED(hr) || !hb) {
        SIZE sz1 = {n, n};
        hr = f->GetImage(sz1, SIIGBF_RESIZETOFIT, &hb);
    }
    f->Release();
    if (FAILED(hr) || !hb) return nullptr;
    Gdiplus::Bitmap* raw = BitmapFromHBITMAP(hb);
    DeleteObject(hb);
    if (!raw) return nullptr;
    Gdiplus::Bitmap* out = ((int)raw->GetWidth() == n && (int)raw->GetHeight() == n) ? raw : Resample(raw, n);
    if (out != raw) delete raw;
    return out;
}

static Gdiplus::Bitmap* WindowIcon(HWND h, int n) {
    HICON hi = nullptr;
    DWORD_PTR r = 0;
    if (SendMessageTimeoutW(h, WM_GETICON, ICON_BIG, 0, SMTO_ABORTIFHUNG, 80, &r) && r) hi = (HICON)r;
    if (!hi) hi = (HICON)GetClassLongPtrW(h, GCLP_HICON);
    if (!hi) return nullptr;
    ICONINFO ii = {};
    if (!GetIconInfo(hi, &ii)) return nullptr;
    Gdiplus::Bitmap* raw = ii.hbmColor ? BitmapFromHBITMAP(ii.hbmColor) : nullptr;
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    if (!raw) return nullptr;
    Gdiplus::Bitmap* out = Resample(raw, n);
    delete raw;
    return out;
}

static std::wstring ShellDisplayName(const std::wstring& parsingName) {
    IShellItem* it = nullptr;
    std::wstring out;
    if (SUCCEEDED(SHCreateItemFromParsingName(parsingName.c_str(), nullptr, kIID_IShellItem, (void**)&it)) && it) {
        PWSTR n = nullptr;
        if (SUCCEEDED(it->GetDisplayName(SIGDN_NORMALDISPLAY, &n)) && n) {
            out = n;
            CoTaskMemFree(n);
        }
        it->Release();
    }
    return out;
}

static std::wstring FileStem(const std::wstring& path) {
    size_t a = path.find_last_of(L"\\/");
    std::wstring f = a == std::wstring::npos ? path : path.substr(a + 1);
    size_t d = f.find_last_of(L'.');
    if (d != std::wstring::npos && d > 0) f = f.substr(0, d);
    return f;
}

static std::wstring FileDescription(const std::wstring& exe) {
    DWORD dummy = 0, sz = GetFileVersionInfoSizeW(exe.c_str(), &dummy);
    if (sz) {
        std::vector<BYTE> buf(sz);
        if (GetFileVersionInfoW(exe.c_str(), 0, sz, buf.data())) {
            struct LangCp {
                WORD lang, cp;
            }* tr = nullptr;
            UINT len = 0;
            if (VerQueryValueW(buf.data(), L"\\VarFileInfo\\Translation", (void**)&tr, &len) && len >= sizeof(LangCp)) {
                wchar_t key[96];
                swprintf(key, 96, L"\\StringFileInfo\\%04x%04x\\FileDescription", tr->lang, tr->cp);
                wchar_t* v = nullptr;
                UINT vl = 0;
                if (VerQueryValueW(buf.data(), key, (void**)&v, &vl) && v && vl > 1) {
                    std::wstring s(v);
                    while (!s.empty() && iswspace(s.back())) s.pop_back();
                    if (!s.empty() && s.size() < 40) return s;
                }
            }
        }
    }
    return FileStem(exe);
}

static std::wstring ProcessPath(DWORD pid) {
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return L"";
    wchar_t buf[MAX_PATH * 2];
    DWORD n = MAX_PATH * 2;
    std::wstring out;
    if (QueryFullProcessImageNameW(p, 0, buf, &n)) out.assign(buf, n);
    CloseHandle(p);
    return out;
}

typedef LONG(WINAPI* GetAumidFn)(HANDLE, UINT32*, PWSTR);
static std::wstring PackageAumid(DWORD pid) {
    static GetAumidFn fn = (GetAumidFn)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetApplicationUserModelId");
    if (!fn) return L"";
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return L"";
    wchar_t buf[512];
    UINT32 n = 512;
    std::wstring out;
    if (fn(p, &n, buf) == ERROR_SUCCESS) out = buf;
    CloseHandle(p);
    return out;
}

static std::wstring StoreString(IPropertyStore* ps, const PROPERTYKEY& key) {
    std::wstring out;
    PROPVARIANT pv;
    PropVariantInit(&pv);
    if (SUCCEEDED(ps->GetValue(key, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal) out = pv.pwszVal;
    PropVariantClear(&pv);
    return out;
}

static std::wstring WindowAumid(HWND h) {
    IPropertyStore* ps = nullptr;
    std::wstring out;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(h, kIID_IPropertyStore, (void**)&ps)) && ps) {
        out = StoreString(ps, kPKEY_AUMID);
        ps->Release();
    }
    return out;
}

struct LinkInfo {
    std::wstring target, aumid;
};
static LinkInfo ReadLink(const std::wstring& lnk) {
    LinkInfo li;
    IShellLinkW* sl = nullptr;
    if (FAILED(CoCreateInstance(kCLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, kIID_IShellLinkW, (void**)&sl)) || !sl)
        return li;
    IPersistFile* pf = nullptr;
    if (SUCCEEDED(sl->QueryInterface(kIID_IPersistFile, (void**)&pf)) && pf) {
        if (SUCCEEDED(pf->Load(lnk.c_str(), STGM_READ))) {
            wchar_t buf[MAX_PATH * 2] = {};
            if (SUCCEEDED(sl->GetPath(buf, MAX_PATH * 2, nullptr, SLGP_RAWPATH))) {
                wchar_t ex[MAX_PATH * 2];
                ExpandEnvironmentStringsW(buf, ex, MAX_PATH * 2);
                li.target = ex;
            }
            IPropertyStore* ps = nullptr;
            if (SUCCEEDED(sl->QueryInterface(kIID_IPropertyStore, (void**)&ps)) && ps) {
                li.aumid = StoreString(ps, kPKEY_AUMID);
                ps->Release();
            }
        }
        pf->Release();
    }
    sl->Release();
    return li;
}

// ======================================================================
// apps
// ======================================================================
struct App {
    std::wstring aumid, exe, launch, name, iconSrc;
    bool packaged = false;
    bool pinned = false;
    bool alive = true;  // false: animating out
    std::vector<HWND> wins;
    Gdiplus::Bitmap* icon = nullptr;
    bool iconTried = false;
    bool attention = false;
    ULONGLONG launchUntil = 0;
    Spring pos, appear, hover, press, active;
};

static std::vector<App*> g_apps;
static std::vector<std::wstring> g_pins;  // launch strings, in order
static App* g_pressApp = nullptr;

struct Ident {
    DWORD pid = 0;
    std::wstring aumid, exe, pkg;
};
static std::unordered_map<HWND, Ident> g_identCache;

static bool Matches(const App* a, const std::wstring& aumid, const std::wstring& exe) {
    if (!aumid.empty() && !a->aumid.empty()) return IEq(aumid, a->aumid);
    if (!exe.empty() && !a->exe.empty()) return IEq(exe, a->exe);
    return false;
}

static void FillFromLaunch(App* a, const std::wstring& launch) {
    a->launch = launch;
    std::wstring low = Lower(launch);
    if (low.rfind(L"shell:appsfolder\\", 0) == 0) {
        a->aumid = launch.substr(17);
        a->packaged = true;
        a->iconSrc = launch;
        a->name = ShellDisplayName(launch);
    } else if (low.size() > 4 && low.compare(low.size() - 4, 4, L".lnk") == 0) {
        LinkInfo li = ReadLink(launch);
        a->exe = li.target;
        a->aumid = li.aumid;
        a->iconSrc = launch;
        a->name = FileStem(launch);
    } else {
        a->exe = launch;
        a->iconSrc = launch;
        a->name = FileDescription(launch);
    }
    if (a->name.empty()) a->name = FileStem(launch);
}

static void FillFromIdent(App* a, const Ident& id) {
    a->exe = id.exe;
    a->aumid = id.aumid;
    if (!id.pkg.empty()) {
        a->packaged = true;
        a->iconSrc = L"shell:AppsFolder\\" + id.pkg;
        a->name = ShellDisplayName(a->iconSrc);
    } else {
        a->iconSrc = id.exe;
        a->name = FileDescription(id.exe);
    }
    if (a->name.empty()) a->name = FileStem(id.exe);
}

static std::wstring LaunchTarget(const App* a) {
    if (!a->launch.empty()) return a->launch;
    if (a->packaged) return L"shell:AppsFolder\\" + a->aumid;
    return a->exe;
}

static int IconPx() { return (int)lroundf(g_iconSize * 0.94f * Scale()); }  // 6% air around each icon

static void EnsureIcon(App* a) {
    if (a->iconTried) return;
    a->iconTried = true;
    int n = IconPx();
    a->icon = ShellIcon(a->iconSrc, n);
    if (!a->icon && !a->exe.empty() && a->exe != a->iconSrc) a->icon = ShellIcon(a->exe, n);
    if (!a->icon && !a->wins.empty()) a->icon = WindowIcon(a->wins[0], n);
}

static void FreeIcons() {
    for (App* a : g_apps) {
        delete a->icon;
        a->icon = nullptr;
        a->iconTried = false;
    }
}

// ---- pins (kept in the mod's own storage as per-user numbered keys for INI/portable compatibility) ----
static void SavePins() {
    Wh_SetIntValue(UserKey(L"pinCount").c_str(), (int)g_pins.size());
    for (size_t i = 0; i < g_pins.size(); i++) {
        std::wstring k = UserKey(L"pin" + std::to_wstring(i));
        Wh_SetStringValue(k.c_str(), g_pins[i].c_str());
    }
}

static void SeedPins() {
    g_pins.clear();
    wchar_t appdata[MAX_PATH];
    if (!GetEnvironmentVariableW(L"APPDATA", appdata, MAX_PATH)) return;
    std::wstring dir = std::wstring(appdata) + L"\\Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar\\";
    std::vector<std::wstring> files;
    WIN32_FIND_DATAW fd;
    HANDLE f = FindFirstFileW((dir + L"*.lnk").c_str(), &fd);
    if (f != INVALID_HANDLE_VALUE) {
        do {
            files.push_back(fd.cFileName);
        } while (FindNextFileW(f, &fd));
        FindClose(f);
    }
    // the real order lives in a binary blob; find each name's position in it
    std::vector<BYTE> blob;
    DWORD sz = 0;
    PCWSTR key = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Taskband";
    if (RegGetValueW(HKEY_CURRENT_USER, key, L"Favorites", RRF_RT_REG_BINARY, nullptr, nullptr, &sz) == ERROR_SUCCESS &&
        sz) {
        blob.resize(sz);
        if (RegGetValueW(HKEY_CURRENT_USER, key, L"Favorites", RRF_RT_REG_BINARY, nullptr, blob.data(), &sz) !=
            ERROR_SUCCESS)
            blob.clear();
    }
    std::vector<std::pair<size_t, std::wstring>> ordered;
    for (auto& n : files) {
        size_t pos = (size_t)-1;
        if (!blob.empty()) {
            const BYTE* nb = (const BYTE*)n.c_str();
            size_t nl = n.size() * 2;
            auto it = std::search(blob.begin(), blob.end(), nb, nb + nl);
            if (it != blob.end()) pos = (size_t)(it - blob.begin());
        }
        ordered.emplace_back(pos, dir + n);
    }
    std::stable_sort(ordered.begin(), ordered.end(), [](auto& a, auto& b) { return a.first < b.first; });
    for (auto& o : ordered) g_pins.push_back(o.second);
}

static void LoadPins() {
    int cnt = Wh_GetIntValue(UserKey(L"pinCount").c_str(), -1);
    if (cnt < 0) {
        SeedPins();
        SavePins();
        return;
    }
    g_pins.clear();
    wchar_t buf[MAX_PATH * 4];
    for (int i = 0; i < cnt; i++) {
        std::wstring k = UserKey(L"pin" + std::to_wstring(i));
        size_t n = Wh_GetStringValue(k.c_str(), buf, _countof(buf));
        if (n > 0) g_pins.emplace_back(buf, wcsnlen(buf, _countof(buf)));
    }
}

// ---- window list ----
static bool IsTaskbarWindow(HWND h) {
    if (!IsWindowVisible(h)) return false;
    LONG ex = GetWindowLongW(h, GWL_EXSTYLE);
    if (!(ex & WS_EX_APPWINDOW)) {
        if (GetWindow(h, GW_OWNER)) return false;
        if (ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) return false;
    }
    BOOL cloaked = FALSE;
    DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    if (cloaked) return false;
    wchar_t cls[64];
    GetClassNameW(h, cls, 64);
    static PCWSTR skip[] = {L"Progman", L"WorkerW", L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd",
                            L"NotchDockWnd", L"NotchTopWnd", L"Windows.UI.Core.CoreWindow"};
    for (PCWSTR c : skip)
        if (!wcscmp(cls, c)) return false;
    return true;
}

struct ChildFind {
    DWORD hostPid, found;
};
static BOOL CALLBACK FindCoreChild(HWND c, LPARAM lp) {
    auto* cf = (ChildFind*)lp;
    DWORD pid = 0;
    GetWindowThreadProcessId(c, &pid);
    if (pid && pid != cf->hostPid) {
        cf->found = pid;
        return FALSE;
    }
    return TRUE;
}

static const Ident& IdentFor(HWND h) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    auto it = g_identCache.find(h);
    if (it != g_identCache.end() && it->second.pid == pid && !it->second.exe.empty()) return it->second;
    Ident id;
    id.pid = pid;
    wchar_t cls[64];
    GetClassNameW(h, cls, 64);
    DWORD realPid = pid;
    if (!wcscmp(cls, L"ApplicationFrameWindow")) {
        ChildFind cf = {pid, 0};
        EnumChildWindows(h, FindCoreChild, (LPARAM)&cf);
        if (cf.found) realPid = cf.found;
    }
    id.exe = ProcessPath(realPid);
    id.pkg = PackageAumid(realPid);
    id.aumid = WindowAumid(h);
    if (id.aumid.empty()) id.aumid = id.pkg;
    // a frame host without a live child yet: do not cache, try again next time
    if (realPid == pid && !wcscmp(cls, L"ApplicationFrameWindow")) id.exe.clear();
    return g_identCache[h] = id;
}

static BOOL CALLBACK CollectWindows(HWND h, LPARAM lp) {
    if (IsTaskbarWindow(h)) ((std::vector<HWND>*)lp)->push_back(h);
    return TRUE;
}

static bool g_dockDirty = true, g_topDirty = true;

static void LayoutDock(bool snap);

static void RebuildApps(bool snap = false) {
    std::vector<HWND> wins;
    EnumWindows(CollectWindows, (LPARAM)&wins);

    // forget cache entries for windows that are gone
    for (auto it = g_identCache.begin(); it != g_identCache.end();) {
        if (!IsWindow(it->first)) it = g_identCache.erase(it);
        else ++it;
    }

    std::vector<App*> next;
    std::vector<App*> old = g_apps;
    for (App* a : old) a->wins.clear();

    // pinned, in pin order
    for (auto& p : g_pins) {
        App* found = nullptr;
        for (App* a : old)
            if (a->pinned && a->launch == p && std::find(next.begin(), next.end(), a) == next.end()) {
                found = a;
                break;
            }
        if (!found) {
            for (App* a : old)
                if (!a->pinned && !a->launch.empty() && IEq(a->launch, p)) {
                    found = a;
                    break;
                }
        }
        if (!found) {
            found = new App();
            FillFromLaunch(found, p);
            found->appear.Snap(snap ? 1.0f : 0.0f);
        }
        found->pinned = true;
        found->alive = true;
        next.push_back(found);
    }
    // everything else we already had keeps its slot
    for (App* a : old)
        if (std::find(next.begin(), next.end(), a) == next.end()) {
            a->pinned = false;
            next.push_back(a);
        }

    // attach windows (z-order: topmost first)
    for (HWND h : wins) {
        const Ident& id = IdentFor(h);
        if (id.exe.empty() && id.aumid.empty()) continue;
        App* target = nullptr;
        for (App* a : next)
            if ((a->alive || a->pinned) && Matches(a, id.aumid, id.exe)) {
                target = a;
                break;
            }
        if (!target)
            for (App* a : next)
                if (!a->alive && Matches(a, id.aumid, id.exe)) {
                    target = a;
                    break;
                }
        if (!target) {
            target = new App();
            FillFromIdent(target, id);
            target->appear.Snap(snap ? 1.0f : 0.0f);
            next.push_back(target);
        }
        target->alive = true;
        target->wins.push_back(h);
    }

    for (App* a : next) {
        if (!a->pinned && a->wins.empty()) a->alive = false;
        if (!a->wins.empty()) a->launchUntil = 0;
        if (a->alive) EnsureIcon(a);
    }
    bool changed = next.size() != g_apps.size() || !std::equal(next.begin(), next.end(), g_apps.begin());
    // an app that just lost its last window (or came back) changes the row even when the order is the
    // same: without a relayout it never animates out and stays in the dock after it was closed
    for (App* a : next)
        if (a->alive ? a->appear.t == 0 : a->appear.t != 0) changed = true;
    g_apps = next;
    if (changed || snap) LayoutDock(snap);
    g_dockDirty = true;
}

// ======================================================================
// dock geometry (logical px; multiplied by the DPI scale when drawn)
// ======================================================================
static const float GAP = 8, PADX = 9, DIV_W = 1;
static float SlabH() { return g_iconSize + 15.0f; }
static float DockR() { return SlabH() * 0.46f; }    // convex top corners
static float DockF() { return SlabH() * 0.54f; }    // shoulders into the edge
static float IconTop() { return 6.0f; }             // icon offset below the slab top

static Spring g_reveal, g_slabW, g_startPress;
static bool g_dockWant = false;
static ULONGLONG g_dockLeaveAt = 0;
static bool g_menuOpen = false;
static bool g_nativeTemp = false;  // user asked to see the system taskbar for a while
static bool g_fullscreen = false;
static bool g_trackDock = false, g_trackTop = false;

static int AliveCount() {
    int n = 0;
    for (App* a : g_apps) n += a->alive ? 1 : 0;
    return n;
}

static App* g_dragApp = nullptr;  // pressed app that may turn into a drag
static bool g_dragOn = false;     // the drag really started (cursor moved far enough)
static float g_dragSx = 0;        // press position, dock window pixels

static void LayoutDock(bool snap) {
    float icon = (float)g_iconSize;
    int n = AliveCount();
    float contentW = PADX * 2 + icon + (n ? GAP * 2 + DIV_W + n * icon + (n - 1) * GAP : 0);
    g_slabW.t = contentW;
    g_slabW.eps = 0.02f;
    if (snap) g_slabW.Snap(contentW);
    float x = -contentW / 2 + PADX + icon + GAP * 2 + DIV_W;
    for (App* a : g_apps) {
        a->pos.eps = 0.02f;
        if (!a->alive) {
            a->appear.t = 0;
            continue;
        }
        float target = x + icon / 2;
        bool fresh = a->appear.x == 0 && a->appear.t == 0;
        if (a == g_dragApp && g_dragOn) {
            // the dragged icon rides the cursor, the others make room around it
            a->appear.t = 1;
            x += icon + GAP;
            continue;
        }
        a->pos.t = target;
        if (snap || fresh) a->pos.Snap(target);
        a->appear.t = 1;
        if (snap) a->appear.Snap(1);
        x += icon + GAP;
    }
}

static float StartX() { return -g_slabW.x / 2 + PADX + g_iconSize / 2.0f; }

// ---- drag to reorder: icons swap places while the pressed one follows the cursor ----
static float SlotX(int i) {
    float icon = (float)g_iconSize;
    return -g_slabW.t / 2 + PADX + icon + GAP * 2 + DIV_W + icon / 2 + i * (icon + GAP);
}

// the pin list follows the on-screen order of the pinned apps
static void SyncPinsFromApps() {
    std::vector<std::wstring> np;
    for (App* a : g_apps)
        if (a->pinned && !a->launch.empty()) np.push_back(a->launch);
    if (np.size() == g_pins.size()) g_pins = np;
}

static void DragMove(float lx) {
    App* d = g_dragApp;
    if (!d || !d->alive) return;
    std::vector<App*> alive;
    for (App* a : g_apps)
        if (a->alive) alive.push_back(a);
    int cur = -1, lo = -1, hi = -1;
    for (int i = 0; i < (int)alive.size(); i++) {
        if (alive[i] == d) cur = i;
        if (alive[i]->pinned == d->pinned) {  // pinned and loose apps keep to their own part of the row
            if (lo < 0) lo = i;
            hi = i;
        }
    }
    if (cur < 0 || lo < 0) return;
    float step = g_iconSize + GAP;
    int target = (int)lroundf((lx - SlotX(0)) / step);
    target = target < lo ? lo : (target > hi ? hi : target);
    float px = fminf(fmaxf(lx, SlotX(lo)), SlotX(hi));
    d->pos.Snap(px);
    if (target != cur) {
        App* other = alive[target];
        g_apps.erase(std::find(g_apps.begin(), g_apps.end(), d));
        auto it = std::find(g_apps.begin(), g_apps.end(), other);
        g_apps.insert(target > cur ? it + 1 : it, d);
        if (d->pinned) SyncPinsFromApps();
        LayoutDock(false);
    }
    g_dockDirty = true;
}

static void DragEnd() {
    bool was = g_dragOn;
    g_dragApp = nullptr;
    g_dragOn = false;
    if (was) {
        SyncPinsFromApps();
        SavePins();
        LayoutDock(false);
        g_dockDirty = true;
    }
}

static void ActivateWindow(HWND h) {
    if (IsIconic(h)) ShowWindow(h, SW_RESTORE);
    if (!SetForegroundWindow(h)) SwitchToThisWindow(h, TRUE);
}

static HWND g_lastFg = nullptr;

static void LaunchApp(App* a) {
    Run(LaunchTarget(a));
    a->launchUntil = GetTickCount64() + 8000;
    g_dockDirty = true;
}

static void ClickApp(App* a) {
    if (a->wins.empty()) {
        LaunchApp(a);
        return;
    }
    HWND fg = GetForegroundWindow();
    HWND root = fg ? GetAncestor(fg, GA_ROOTOWNER) : nullptr;
    int idx = -1;
    for (size_t i = 0; i < a->wins.size(); i++)
        if (a->wins[i] == fg || a->wins[i] == root) idx = (int)i;
    if (idx < 0) {
        ActivateWindow(a->wins[0]);
    } else if (a->wins.size() == 1) {
        ShowWindow(a->wins[0], SW_MINIMIZE);
    } else {
        ActivateWindow(a->wins.back());  // bottom of the z-order: cycles through them
    }
}

static void UpdateActive() {
    HWND fg = GetForegroundWindow();
    HWND root = fg ? GetAncestor(fg, GA_ROOTOWNER) : nullptr;
    for (App* a : g_apps) {
        bool act = false;
        for (HWND h : a->wins)
            if (h == fg || h == root) act = true;
        a->active.t = act ? 1.0f : 0.0f;
        if (act) a->attention = false;
    }
}

// ======================================================================
// native taskbar
// ======================================================================
static bool g_nativeHidden = false;
static bool g_abChanged = false;
static UINT g_prevAbState = 0;
static std::vector<HWND> g_trays;
static ULONGLONG g_traysAt = 0;

static BOOL CALLBACK CollectTrays(HWND h, LPARAM) {
    wchar_t cls[64];
    GetClassNameW(h, cls, 64);
    if (!wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd")) g_trays.push_back(h);
    return TRUE;
}

static void RefreshTrays() {
    g_trays.clear();
    EnumWindows(CollectTrays, 0);
    g_traysAt = GetTickCount64();
}

static void EnforceHidden() {
    if (GetTickCount64() - g_traysAt > 2000) RefreshTrays();
    for (HWND h : g_trays)
        if (IsWindowVisible(h)) ShowWindowAsync(h, SW_HIDE);
}

static void HideNative() {
    if (g_nativeHidden) return;
    RefreshTrays();
    APPBARDATA abd = {sizeof(abd)};
    abd.hWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!abd.hWnd) return;
    if (!g_abChanged && Wh_GetIntValue(UserKey(L"abOwned").c_str(), 0) != 0) {
        g_abChanged = true;
        g_prevAbState = (UINT)Wh_GetIntValue(UserKey(L"abPrev").c_str(), 0);
    }
    UINT st = (UINT)SHAppBarMessage(ABM_GETSTATE, &abd);
    if (!(st & ABS_AUTOHIDE)) {
        g_prevAbState = st;
        abd.lParam = st | ABS_AUTOHIDE;
        SHAppBarMessage(ABM_SETSTATE, &abd);
        g_abChanged = true;
        Wh_SetIntValue(UserKey(L"abPrev").c_str(), (int)g_prevAbState);
        Wh_SetIntValue(UserKey(L"abOwned").c_str(), 1);
    }
    g_nativeHidden = true;
    EnforceHidden();
}

static void ShowNative(bool restoreAutoHide) {
    RefreshTrays();
    for (HWND h : g_trays) ShowWindowAsync(h, SW_SHOWNOACTIVATE);
    if (restoreAutoHide && (g_abChanged || Wh_GetIntValue(UserKey(L"abOwned").c_str(), 0) != 0)) {
        UINT prev = g_abChanged ? g_prevAbState : (UINT)Wh_GetIntValue(UserKey(L"abPrev").c_str(), 0);
        APPBARDATA abd = {sizeof(abd)};
        abd.hWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (abd.hWnd) {
            abd.lParam = prev;
            SHAppBarMessage(ABM_SETSTATE, &abd);
        }
        g_abChanged = false;
        Wh_SetIntValue(UserKey(L"abOwned").c_str(), 0);
    }
    g_nativeHidden = false;
}

// The shell's QUNS_BUSY is also raised by live-wallpaper apps, so it only
// counts when the foreground window really covers the whole monitor.
static bool FgCoversMonitor() {
    HWND fg = GetForegroundWindow();
    if (!fg || !IsWindowVisible(fg) || IsIconic(fg)) return false;
    wchar_t cls[64];
    GetClassNameW(fg, cls, 64);
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") || !wcscmp(cls, L"Shell_TrayWnd") ||
        !wcscmp(cls, L"NotchDockWnd") || !wcscmp(cls, L"NotchTopWnd"))
        return false;
    LONG st = GetWindowLongW(fg, GWL_STYLE);
    if ((st & WS_CAPTION) == WS_CAPTION && (st & WS_MAXIMIZE)) return false;  // plain maximized window
    RECT wr;
    GetWindowRect(fg, &wr);
    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST), &mi);
    return wr.left <= mi.rcMonitor.left && wr.top <= mi.rcMonitor.top && wr.right >= mi.rcMonitor.right &&
           wr.bottom >= mi.rcMonitor.bottom;
}

static bool FullscreenBlocked() {
    QUERY_USER_NOTIFICATION_STATE st;
    if (SUCCEEDED(SHQueryUserNotificationState(&st))) {
        if (st == QUNS_RUNNING_D3D_FULL_SCREEN || st == QUNS_PRESENTATION_MODE) return true;
        if (st == QUNS_BUSY) return FgCoversMonitor();
    }
    return false;
}

// ======================================================================
// system state for the top island
// ======================================================================
static IAudioEndpointVolume* g_epv = nullptr;
static float g_vol = 0.5f;
static bool g_mute = false, g_volOk = false;
static Spring g_volDisp;

static void ReleaseVolume() {
    if (g_epv) {
        g_epv->Release();
        g_epv = nullptr;
    }
}

static void AcquireVolume() {
    ReleaseVolume();
    IMMDeviceEnumerator* en = nullptr;
    if (FAILED(CoCreateInstance(kCLSID_MMDeviceEnumerator, nullptr, CLSCTX_ALL, kIID_IMMDeviceEnumerator, (void**)&en)) ||
        !en)
        return;
    IMMDevice* dev = nullptr;
    if (SUCCEEDED(en->GetDefaultAudioEndpoint(eRender, eMultimedia, &dev)) && dev) {
        dev->Activate(kIID_IAudioEndpointVolume, CLSCTX_ALL, nullptr, (void**)&g_epv);
        dev->Release();
    }
    en->Release();
}

static void ReadVolume(bool reacquire) {
    if (reacquire || !g_epv) AcquireVolume();
    g_volOk = false;
    if (!g_epv) return;
    float v = 0;
    BOOL m = FALSE;
    if (SUCCEEDED(g_epv->GetMasterVolumeLevelScalar(&v)) && SUCCEEDED(g_epv->GetMute(&m))) {
        g_volOk = true;
        if (fabsf(v - g_vol) > 0.001f || (m != 0) != g_mute) g_topDirty = true;
        g_vol = v;
        g_mute = m != 0;
        g_volDisp.t = g_vol;
    } else {
        ReleaseVolume();
    }
}

static void SetVolume(float v) {
    v = Clamp01(v);
    if (!g_epv) AcquireVolume();
    if (!g_epv) return;
    g_epv->SetMasterVolumeLevelScalar(v, nullptr);
    if (g_mute && v > 0) {
        g_epv->SetMute(FALSE, nullptr);
        g_mute = false;
    }
    g_vol = v;
    g_volDisp.t = v;
    g_topDirty = true;
}

static void ToggleMute() {
    if (!g_epv) AcquireVolume();
    if (!g_epv) return;
    g_epv->SetMute(g_mute ? FALSE : TRUE, nullptr);
    g_mute = !g_mute;
    g_topDirty = true;
}

static HANDLE g_wlan = nullptr;
static std::wstring g_netName;
static int g_netKind = 0;  // 0 offline, 1 wifi, 2 ethernet
static int g_wifiSignal = 0;

static void ReadNetwork() {
    std::wstring name;
    int kind = 0, signal = 0;
    if (!g_wlan) {
        DWORD ver = 0;
        if (WlanOpenHandle(2, nullptr, &ver, &g_wlan) != ERROR_SUCCESS) g_wlan = nullptr;
    }
    if (g_wlan) {
        PWLAN_INTERFACE_INFO_LIST list = nullptr;
        if (WlanEnumInterfaces(g_wlan, nullptr, &list) == ERROR_SUCCESS && list) {
            for (DWORD i = 0; i < list->dwNumberOfItems && !kind; i++) {
                if (list->InterfaceInfo[i].isState != wlan_interface_state_connected) continue;
                kind = 1;  // connected even if the SSID is hidden from us (location permission)
                name = L"Wi-Fi";
                signal = 100;
                PWLAN_CONNECTION_ATTRIBUTES ca = nullptr;
                DWORD sz = 0;
                WLAN_OPCODE_VALUE_TYPE vt;
                if (WlanQueryInterface(g_wlan, &list->InterfaceInfo[i].InterfaceGuid,
                                       wlan_intf_opcode_current_connection, nullptr, &sz, (PVOID*)&ca,
                                       &vt) == ERROR_SUCCESS &&
                    ca) {
                    auto& ssid = ca->wlanAssociationAttributes.dot11Ssid;
                    wchar_t buf[64] = {};
                    int n = MultiByteToWideChar(CP_UTF8, 0, (LPCCH)ssid.ucSSID, (int)ssid.uSSIDLength, buf, 63);
                    if (n > 0) name.assign(buf, n);
                    signal = (int)ca->wlanAssociationAttributes.wlanSignalQuality;
                    kind = 1;
                    WlanFreeMemory(ca);
                }
            }
            WlanFreeMemory(list);
        }
    }
    if (!kind) {
        ULONG sz = 16384;
        std::vector<BYTE> buf(sz);
        ULONG flags = GAA_FLAG_INCLUDE_GATEWAYS | GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER;
        ULONG r = GetAdaptersAddresses(AF_UNSPEC, flags, nullptr, (PIP_ADAPTER_ADDRESSES)buf.data(), &sz);
        if (r == ERROR_BUFFER_OVERFLOW) {
            buf.resize(sz);
            r = GetAdaptersAddresses(AF_UNSPEC, flags, nullptr, (PIP_ADAPTER_ADDRESSES)buf.data(), &sz);
        }
        if (r == NO_ERROR) {
            for (auto* a = (PIP_ADAPTER_ADDRESSES)buf.data(); a; a = a->Next) {
                if (a->OperStatus != IfOperStatusUp || !a->FirstGatewayAddress) continue;
                if (a->IfType == IF_TYPE_IEEE80211) {
                    kind = 1;
                    name = L"Wi-Fi";
                    signal = 100;
                    break;
                }
                if (a->IfType == IF_TYPE_ETHERNET_CSMACD) {
                    kind = 2;
                    name = L"Ethernet";
                    break;
                }
            }
        }
    }
    if (kind != g_netKind || name != g_netName || signal != g_wifiSignal) g_topDirty = true;
    g_netKind = kind;
    g_netName = kind ? name : L"Offline";
    g_wifiSignal = signal;
}

static int g_batt = -1;
static bool g_charging = false;
static void ReadBattery() {
    SYSTEM_POWER_STATUS ps;
    g_batt = -1;
    if (GetSystemPowerStatus(&ps) && ps.BatteryFlag != 128 && ps.BatteryFlag != 255 && ps.BatteryLifePercent <= 100) {
        g_batt = ps.BatteryLifePercent;
        g_charging = ps.ACLineStatus == 1;
    }
}

static std::wstring TimeString() {
    wchar_t b[64] = {};
    GetTimeFormatEx(L"en-US", TIME_NOSECONDS, nullptr, nullptr, b, 64);
    return b;
}

static std::wstring DateString() {
    wchar_t b[128] = {};
    GetDateFormatEx(L"en-US", 0, nullptr, L"dddd, d MMMM", b, 128, nullptr);
    std::wstring s = b;
    if (!s.empty()) s[0] = (wchar_t)towupper(s[0]);
    return s;
}

// ======================================================================
// media: the system media session, read on its own MTA thread
// ======================================================================
namespace wmc = winrt::Windows::Media::Control;

struct MediaView {
    bool has = false, playing = false;
    std::wstring title, artist;
    Gdiplus::Bitmap* art = nullptr;
};
static MediaView g_mv;       // the dock thread's copy (owns g_mv.art)
static MediaView g_mShared;  // written by the media thread, guarded by g_mediaCs
static bool g_mArtFresh = false;
static CRITICAL_SECTION g_mediaCs;
static HANDLE g_mediaThread = nullptr, g_mediaWake = nullptr, g_mediaStop = nullptr;
static volatile LONG g_mediaEvt = 0, g_mediaCmd = -1, g_mediaDirty = 0, g_mediaWatch = 0;

enum { MEV_SESSION = 1, MEV_PROPS = 2, MEV_PLAY = 4, MEV_ART = 8 };

static void MediaKick(LONG bits) {
    InterlockedOr(&g_mediaEvt, bits);
    if (g_mediaWake) SetEvent(g_mediaWake);
}

// Call wait_for exactly once per WinRT async operation (multiple calls throw
// hresult_illegal_delegate_assignment). On timeout, Cancel() and wait briefly
// for Status() to leave Started so the completion delegate does not outlive unload.
template <class Op>
static bool WaitWinRT(Op& op, int maxMs = 1500) {
    if (g_mediaStop && WaitForSingleObject(g_mediaStop, 0) == WAIT_OBJECT_0) {
        try { op.Cancel(); } catch (...) {}
        return false;
    }
    auto st = op.wait_for(std::chrono::milliseconds(maxMs));
    if (st == winrt::Windows::Foundation::AsyncStatus::Completed) return true;
    if (st == winrt::Windows::Foundation::AsyncStatus::Started) {
        try { op.Cancel(); } catch (...) {}
        for (int i = 0; i < 25; i++) {
            try {
                if (op.Status() != winrt::Windows::Foundation::AsyncStatus::Started) break;
            } catch (...) {
                break;
            }
            Sleep(20);
        }
    }
    return false;
}

// cover: centred square crop, scaled down to 128 px
static Gdiplus::Bitmap* LoadCover(const winrt::Windows::Storage::Streams::IRandomAccessStreamReference& ref) {
    if (!ref) return nullptr;
    auto op = ref.OpenReadAsync();
    if (!WaitWinRT(op, 1500)) return nullptr;
    auto stream = op.GetResults();
    IStream* is = nullptr;
    if (FAILED(CreateStreamOverRandomAccessStream(winrt::get_unknown(stream), IID_PPV_ARGS(&is))) || !is)
        return nullptr;
    Gdiplus::Bitmap* src = Gdiplus::Bitmap::FromStream(is);
    is->Release();
    if (!src) return nullptr;
    UINT w = src->GetWidth(), h = src->GetHeight();
    if (src->GetLastStatus() != Gdiplus::Ok || !w || !h) {
        delete src;
        return nullptr;
    }
    const int N = 128;
    UINT side = min(w, h);
    auto* out = new Gdiplus::Bitmap(N, N, PixelFormat32bppPARGB);
    {
        Gdiplus::Graphics g(out);
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        g.DrawImage(src, Gdiplus::Rect(0, 0, N, N), (INT)((w - side) / 2), (INT)((h - side) / 2), (INT)side, (INT)side,
                    Gdiplus::UnitPixel);
    }
    delete src;
    return out;
}

static unsigned BitmapSig(Gdiplus::Bitmap* b) {
    unsigned sig = 2166136261u;
    UINT w = b->GetWidth(), h = b->GetHeight();
    for (int iy = 0; iy < 8; iy++)
        for (int ix = 0; ix < 8; ix++) {
            Gdiplus::Color c;
            b->GetPixel((INT)((ix + 0.5f) * w / 8), (INT)((iy + 0.5f) * h / 8), &c);
            sig = (sig ^ c.GetValue()) * 16777619u;
        }
    return sig;
}

static DWORD WINAPI MediaThread(LPVOID) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    {
        wmc::GlobalSystemMediaTransportControlsSessionManager mgr{nullptr};
        wmc::GlobalSystemMediaTransportControlsSession sess{nullptr};
        winrt::event_token tMgr{}, tProps{}, tPlay{};
        try {
            auto reqOp = wmc::GlobalSystemMediaTransportControlsSessionManager::RequestAsync();
            if (WaitWinRT(reqOp, 2000)) {
                mgr = reqOp.GetResults();
                tMgr = mgr.CurrentSessionChanged([](auto&&, auto&&) { MediaKick(MEV_SESSION); });
            }
        } catch (...) {
            mgr = nullptr;
        }
        MediaKick(MEV_SESSION);
        MediaView cur;  // never owns art here
        std::wstring key;
        unsigned sig = 0;
        int retries = 0;
        ULONGLONG retryAt = 0;
        for (;;) {
            DWORD timeout = retries ? 450 : (InterlockedCompareExchange(&g_mediaWatch, 0, 0) ? 1500 : INFINITE);
            HANDLE hs[2] = {g_mediaStop, g_mediaWake};
            DWORD w = WaitForMultipleObjects(2, hs, FALSE, timeout);
            if (w == WAIT_OBJECT_0) break;
            LONG ev = InterlockedExchange(&g_mediaEvt, 0);
            LONG cmd = InterlockedExchange(&g_mediaCmd, -1);
            if (w == WAIT_TIMEOUT) ev |= MEV_PLAY;
            ULONGLONG now = GetTickCount64();
            // players often publish the new cover a moment after the new title
            if (retries && now >= retryAt) {
                ev |= MEV_ART;
                retries--;
                retryAt = now + 450;
            }
            if (ev & MEV_SESSION) {
                try {
                    if (sess) {
                        sess.MediaPropertiesChanged(tProps);
                        sess.PlaybackInfoChanged(tPlay);
                    }
                } catch (...) {
                }
                sess = nullptr;
                try {
                    if (mgr) sess = mgr.GetCurrentSession();
                    if (sess) {
                        tProps = sess.MediaPropertiesChanged([](auto&&, auto&&) { MediaKick(MEV_PROPS); });
                        tPlay = sess.PlaybackInfoChanged([](auto&&, auto&&) { MediaKick(MEV_PLAY); });
                    }
                } catch (...) {
                    sess = nullptr;
                }
                ev |= MEV_PROPS | MEV_PLAY;
                key.clear();
            }
            if (cmd >= 0 && sess) {
                try {
                    if (cmd == 0) sess.TrySkipPreviousAsync();
                    else if (cmd == 1) sess.TryTogglePlayPauseAsync();
                    else sess.TrySkipNextAsync();
                } catch (...) {
                }
            }
            bool changed = false, artChanged = false;
            Gdiplus::Bitmap* newArt = nullptr;
            if (!sess) {
                if (cur.has) {
                    cur = MediaView();
                    changed = artChanged = true;
                    sig = 0;
                    key.clear();
                }
            } else {
                if (ev & (MEV_PROPS | MEV_ART)) {
                    try {
                        auto propOp = sess.TryGetMediaPropertiesAsync();
                        if (!WaitWinRT(propOp, 1500)) continue;
                        auto p = propOp.GetResults();
                        std::wstring t = p.Title().c_str(), a = p.Artist().c_str();
                        if (a.empty()) a = p.AlbumArtist().c_str();
                        std::wstring k = t + L"\x1f" + a;
                        bool keyChanged = k != key;
                        if (keyChanged || (ev & MEV_ART)) {
                            Gdiplus::Bitmap* art = nullptr;
                            try {
                                art = LoadCover(p.Thumbnail());
                            } catch (...) {
                            }
                            unsigned s2 = art ? BitmapSig(art) : 0;
                            if (keyChanged || s2 != sig) {
                                newArt = art;
                                artChanged = true;
                                sig = s2;
                            } else {
                                delete art;
                            }
                            if (keyChanged) {
                                retries = 3;
                                retryAt = now + 450;
                            }
                            key = k;
                        }
                        if (!cur.has || t != cur.title || a != cur.artist) changed = true;
                        cur.has = true;
                        cur.title = t;
                        cur.artist = a;
                    } catch (...) {
                    }
                }
                if (ev & MEV_PLAY) {
                    try {
                        bool pl = sess.GetPlaybackInfo().PlaybackStatus() ==
                                  wmc::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
                        if (pl != cur.playing || !cur.has) changed = true;
                        cur.playing = pl;
                        cur.has = true;
                    } catch (...) {
                    }
                }
            }
            if (changed || artChanged) {
                EnterCriticalSection(&g_mediaCs);
                g_mShared.has = cur.has;
                g_mShared.playing = cur.playing;
                g_mShared.title = cur.title;
                g_mShared.artist = cur.artist;
                if (artChanged) {
                    delete g_mShared.art;  // a cover nobody picked up yet
                    g_mShared.art = newArt;
                    g_mArtFresh = true;
                }
                LeaveCriticalSection(&g_mediaCs);
                InterlockedExchange(&g_mediaDirty, 1);
            }
        }
        try {
            if (sess) {
                sess.MediaPropertiesChanged(tProps);
                sess.PlaybackInfoChanged(tPlay);
            }
            if (mgr) mgr.CurrentSessionChanged(tMgr);
        } catch (...) {
        }
    }
    winrt::uninit_apartment();
    return 0;
}

static void StartMedia() {
    InitializeCriticalSection(&g_mediaCs);
    g_mediaWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_mediaStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_mediaWake && g_mediaStop) g_mediaThread = CreateThread(nullptr, 0, MediaThread, nullptr, 0, nullptr);
}

static void StopMedia() {
    if (g_mediaThread) {
        SetEvent(g_mediaStop);
        WaitForSingleObject(g_mediaThread, INFINITE);
        CloseHandle(g_mediaThread);
        g_mediaThread = nullptr;
    }
    if (g_mediaWake) CloseHandle(g_mediaWake);
    if (g_mediaStop) CloseHandle(g_mediaStop);
    g_mediaWake = g_mediaStop = nullptr;
    delete g_mShared.art;
    g_mShared.art = nullptr;
    delete g_mv.art;
    g_mv.art = nullptr;
}

static bool PullMedia() {
    if (!InterlockedExchange(&g_mediaDirty, 0)) return false;
    EnterCriticalSection(&g_mediaCs);
    g_mv.has = g_mShared.has;
    g_mv.playing = g_mShared.playing;
    g_mv.title = g_mShared.title;
    g_mv.artist = g_mShared.artist;
    if (g_mArtFresh) {
        delete g_mv.art;
        g_mv.art = g_mShared.art;
        g_mShared.art = nullptr;
        g_mArtFresh = false;
    }
    LeaveCriticalSection(&g_mediaCs);
    return true;
}

static void MediaCommand(int c) {
    if (!g_mv.has) return;
    InterlockedExchange(&g_mediaCmd, c);
    if (c == 1) g_mv.playing = !g_mv.playing;  // answer the click now, the session confirms later
    MediaKick(0);
}

// ======================================================================
// tray icons: read on their way to the hidden system tray
// ======================================================================
// Shell_NotifyIcon sends WM_COPYDATA (dwData 1) to Shell_TrayWnd with this
// 32-bit-compatible layout. A WH_CALLWNDPROC hook on the tray thread (it is
// our own process) sees every add/modify/delete before the tray does.
struct NID32 {
    DWORD cbSize, hWnd;
    UINT uID, uFlags, uCallbackMessage;
    DWORD hIcon;
    WCHAR szTip[128];
    DWORD dwState, dwStateMask;
    WCHAR szInfo[256];
    UINT uVersion;
    WCHAR szInfoTitle[64];
    DWORD dwInfoFlags;
    GUID guidItem;
    DWORD hBalloonIcon;
};
struct TrayMsg32 {
    DWORD sig, msg;
    NID32 nid;
};
enum { kNIM_ADD = 0, kNIM_MODIFY = 1, kNIM_DELETE = 2, kNIM_SETVERSION = 4 };
enum { kNIF_MESSAGE = 1, kNIF_ICON = 2, kNIF_TIP = 4, kNIF_STATE = 8, kNIF_GUID = 0x20 };

struct TrayIcon {
    HWND hwnd = nullptr;
    UINT id = 0, cbMsg = 0, version = 0;
    GUID guid = {};
    bool hasGuid = false, hidden = false, iconDirty = true;
    HICON hicon = nullptr;  // our own copy
    std::wstring tip;
    DWORD pid = 0;
};
static std::vector<TrayIcon> g_tray;  // guarded by g_trayCs
static CRITICAL_SECTION g_trayCs;
static volatile LONG g_trayDirty = 0;
static HHOOK g_trayHook = nullptr;
static HWND g_trayWnd = nullptr;

static void TrayOnMessage(const TrayMsg32* m, DWORD bytes) {
    NID32 n = {};
    DWORD take = min((DWORD)sizeof(NID32), bytes - 8);
    if (m->nid.cbSize && m->nid.cbSize < take) take = m->nid.cbSize;
    memcpy(&n, &m->nid, take);
    bool hasGuid = (n.uFlags & kNIF_GUID) && take >= offsetof(NID32, guidItem) + sizeof(GUID);
    HWND hw = (HWND)(ULONG_PTR)n.hWnd;
    EnterCriticalSection(&g_trayCs);
    int idx = -1;
    for (int i = 0; i < (int)g_tray.size(); i++) {
        const TrayIcon& t = g_tray[i];
        if (hasGuid ? (t.hasGuid && IsEqualGUID(t.guid, n.guidItem)) : (t.hwnd == hw && t.id == n.uID)) {
            idx = i;
            break;
        }
    }
    if (m->msg == kNIM_ADD || m->msg == kNIM_MODIFY) {
        if (idx < 0) {
            g_tray.push_back(TrayIcon());
            idx = (int)g_tray.size() - 1;
            g_tray[idx].hasGuid = hasGuid;
            if (hasGuid) g_tray[idx].guid = n.guidItem;
        }
        TrayIcon& t = g_tray[idx];
        if (hw) {
            t.hwnd = hw;
            t.id = n.uID;
            GetWindowThreadProcessId(hw, &t.pid);
        }
        if (n.uFlags & kNIF_MESSAGE) t.cbMsg = n.uCallbackMessage;
        if (n.uFlags & kNIF_ICON) {
            if (t.hicon) DestroyIcon(t.hicon);
            t.hicon = n.hIcon ? CopyIcon((HICON)(ULONG_PTR)n.hIcon) : nullptr;
            t.iconDirty = true;
        }
        if (n.uFlags & kNIF_TIP) t.tip.assign(n.szTip, wcsnlen(n.szTip, 128));
        if ((n.uFlags & kNIF_STATE) && (n.dwStateMask & 1)) t.hidden = (n.dwState & 1) != 0;
    } else if (m->msg == kNIM_DELETE) {
        if (idx >= 0) {
            if (g_tray[idx].hicon) DestroyIcon(g_tray[idx].hicon);
            g_tray.erase(g_tray.begin() + idx);
        }
    } else if (m->msg == kNIM_SETVERSION) {
        if (idx >= 0) g_tray[idx].version = n.uVersion;
    }
    LeaveCriticalSection(&g_trayCs);
    InterlockedExchange(&g_trayDirty, 1);
}

static LRESULT CALLBACK TrayHookProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION && lp) {
        auto* c = (CWPSTRUCT*)lp;
        if (c->message == WM_COPYDATA && c->lParam && c->hwnd == g_trayWnd) {
            auto* cds = (COPYDATASTRUCT*)c->lParam;
            if (cds->dwData == 1 && cds->lpData && cds->cbData >= 8 + 24) {
                auto* m = (const TrayMsg32*)cds->lpData;
                if (m->sig == 0x34753423) TrayOnMessage(m, cds->cbData);
            }
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

// Apps answer "TaskbarCreated" by adding their tray icons again. The shell's
// own hosts (Start, search, notification center) treat it as an explorer
// restart and rebuild themselves, which drops Start menu styling, so they
// never get it.
static bool IsShellHostPid(DWORD pid) {
    static PCWSTR hosts[] = {L"explorer.exe", L"StartMenuExperienceHost.exe", L"SearchHost.exe",
                             L"SearchApp.exe", L"ShellExperienceHost.exe", L"ShellHost.exe",
                             L"TextInputHost.exe", L"LockApp.exe", L"Widgets.exe", L"WidgetService.exe",
                             L"ApplicationFrameHost.exe", L"dwm.exe", L"ctfmon.exe"};
    if (!pid || pid == GetCurrentProcessId()) return true;
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return true;  // protected or system process: leave it alone
    wchar_t path[MAX_PATH];
    DWORD n = MAX_PATH;
    bool shell = true;
    if (QueryFullProcessImageNameW(p, 0, path, &n)) {
        PCWSTR f = PathFindFileNameW(path);
        shell = false;
        for (PCWSTR h : hosts)
            if (!_wcsicmp(f, h)) shell = true;
    }
    CloseHandle(p);
    return shell;
}

static BOOL CALLBACK AskTrayProc(HWND h, LPARAM msg) {
    wchar_t cls[64];
    GetClassNameW(h, cls, 64);
    if (!wcscmp(cls, L"Windows.UI.Core.CoreWindow")) return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    static std::unordered_map<DWORD, bool> cache;
    auto it = cache.find(pid);
    bool shell = it != cache.end() ? it->second : (cache[pid] = IsShellHostPid(pid));
    if (!shell) PostMessageW(h, (UINT)msg, 0, 0);
    return TRUE;
}

static void AskAppsForTrayIcons() {
    EnumWindows(AskTrayProc, (LPARAM)RegisterWindowMessageW(L"TaskbarCreated"));
}

static void StartTray(HWND fakeOwner) {
    InitializeCriticalSection(&g_trayCs);
    g_trayWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    DWORD tid = g_trayWnd ? GetWindowThreadProcessId(g_trayWnd, &pid) : 0;
    if (tid && pid == GetCurrentProcessId()) {
        HMODULE mod = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           (LPCWSTR)(void*)&TrayHookProc, &mod);
        g_trayHook = SetWindowsHookExW(WH_CALLWNDPROC, TrayHookProc, mod, tid);
        // apps answer "TaskbarCreated" by adding their icons again, which is how we learn the current set
        if (g_trayHook) AskAppsForTrayIcons();
        return;
    }
    // outside explorer (test harness): a few stand-in icons, if asked for
    wchar_t b[8] = {};
    if (!GetEnvironmentVariableW(L"ND_FAKETRAY", b, 8)) return;
    int n = _wtoi(b);
    std::vector<HICON> icons;
    for (HWND h = GetTopWindow(nullptr); h && (int)icons.size() < n; h = GetWindow(h, GW_HWNDNEXT)) {
        if (!IsWindowVisible(h) || GetWindow(h, GW_OWNER)) continue;
        DWORD_PTR r = 0;
        if (!SendMessageTimeoutW(h, WM_GETICON, ICON_SMALL2, 0, SMTO_ABORTIFHUNG, 80, &r) || !r)
            r = (DWORD_PTR)GetClassLongPtrW(h, GCLP_HICONSM);
        if (!r) continue;
        HICON c = CopyIcon((HICON)r);
        if (c) icons.push_back(c);
    }
    EnterCriticalSection(&g_trayCs);
    for (int i = 0; i < (int)icons.size(); i++) {
        TrayIcon t;
        t.hwnd = fakeOwner;
        t.id = i + 1;
        t.hicon = icons[i];
        g_tray.push_back(t);
    }
    LeaveCriticalSection(&g_trayCs);
    InterlockedExchange(&g_trayDirty, 1);
}

static void StopTray() {
    if (g_trayHook) {
        UnhookWindowsHookEx(g_trayHook);
        g_trayHook = nullptr;
        DWORD_PTR r;
        if (g_trayWnd) SendMessageTimeoutW(g_trayWnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 300, &r);  // let a running hook call finish
    }
    EnterCriticalSection(&g_trayCs);
    for (auto& t : g_tray)
        if (t.hicon) DestroyIcon(t.hicon);
    g_tray.clear();
    LeaveCriticalSection(&g_trayCs);
}

// HICON -> premultiplied bitmap; drawn on black and on white to recover the alpha
static Gdiplus::Bitmap* IconBitmap(HICON hi, int n) {
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = n;
    bi.bmiHeader.biHeight = -n;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC dc = CreateCompatibleDC(nullptr);
    void *pb = nullptr, *pw = nullptr;
    HBITMAP bb = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &pb, nullptr, 0);
    HBITMAP bw = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &pw, nullptr, 0);
    Gdiplus::Bitmap* out = nullptr;
    if (dc && bb && bw && pb && pw) {
        memset(pb, 0, (size_t)n * n * 4);
        memset(pw, 0xFF, (size_t)n * n * 4);
        HGDIOBJ o = SelectObject(dc, bb);
        DrawIconEx(dc, 0, 0, hi, n, n, 0, nullptr, DI_NORMAL);
        SelectObject(dc, bw);
        DrawIconEx(dc, 0, 0, hi, n, n, 0, nullptr, DI_NORMAL);
        SelectObject(dc, o);
        GdiFlush();
        out = new Gdiplus::Bitmap(n, n, PixelFormat32bppPARGB);
        Gdiplus::BitmapData bd;
        Gdiplus::Rect rc(0, 0, n, n);
        if (out->LockBits(&rc, Gdiplus::ImageLockModeWrite, PixelFormat32bppPARGB, &bd) == Gdiplus::Ok) {
            const UINT32* B = (const UINT32*)pb;
            const UINT32* W = (const UINT32*)pw;
            for (int y = 0; y < n; y++) {
                UINT32* row = (UINT32*)((BYTE*)bd.Scan0 + (size_t)y * bd.Stride);
                for (int x = 0; x < n; x++) {
                    UINT32 b = B[y * n + x], w = W[y * n + x];
                    int a = 0;
                    for (int sh = 0; sh < 24; sh += 8) a = max(a, 255 - (int)(((w >> sh) & 255) - ((b >> sh) & 255)));
                    a = a < 0 ? 0 : a > 255 ? 255 : a;
                    UINT32 px = (UINT32)a << 24;
                    for (int sh = 0; sh < 24; sh += 8) px |= (UINT32)min((int)((b >> sh) & 255), a) << sh;
                    row[x] = px;
                }
            }
            out->UnlockBits(&bd);
        }
    }
    if (bb) DeleteObject(bb);
    if (bw) DeleteObject(bw);
    if (dc) DeleteDC(dc);
    return out;
}

struct TrayView {
    HWND hwnd = nullptr;
    UINT id = 0, cbMsg = 0, version = 0;
    DWORD pid = 0;
    std::wstring tip;
    Gdiplus::Bitmap* bmp = nullptr;
};
static std::vector<TrayView> g_tv;  // dock thread copy
static ULONGLONG g_trayLastClick = 0;
static int g_trayLastIdx = -1;
static const int TRAY_MAX = 30;

static bool PullTray() {
    if (!InterlockedExchange(&g_trayDirty, 0)) return false;
    int n = (int)lroundf(16 * Scale());
    std::vector<TrayView> nv;
    EnterCriticalSection(&g_trayCs);
    for (auto& t : g_tray) {
        if (t.hidden || !t.hicon || !IsWindow(t.hwnd) || (int)nv.size() >= TRAY_MAX) continue;
        TrayView v;
        v.hwnd = t.hwnd;
        v.id = t.id;
        v.cbMsg = t.cbMsg;
        v.version = t.version;
        v.pid = t.pid;
        v.tip = t.tip;
        if (!t.iconDirty)
            for (auto& o : g_tv)
                if (o.hwnd == t.hwnd && o.id == t.id && o.bmp) {
                    v.bmp = o.bmp;
                    o.bmp = nullptr;
                    break;
                }
        if (!v.bmp) v.bmp = IconBitmap(t.hicon, n);
        t.iconDirty = false;
        nv.push_back(v);
    }
    LeaveCriticalSection(&g_trayCs);
    for (auto& o : g_tv) delete o.bmp;
    g_tv = nv;
    return true;
}

static void FreeTrayView() {
    for (auto& o : g_tv) delete o.bmp;
    g_tv.clear();
}

// clicks reach the app the way the tray delivers them, through its callback message
static void TrayClick(const TrayView& v, bool right, bool dbl) {
    if (!IsWindow(v.hwnd)) {
        InterlockedExchange(&g_trayDirty, 1);
        return;
    }
    if (!v.cbMsg) return;
    if (v.pid) AllowSetForegroundWindow(v.pid);
    POINT pt;
    GetCursorPos(&pt);
    auto send = [&](UINT m) {
        WPARAM w;
        LPARAM l;
        if (v.version >= 4) {
            w = MAKEWPARAM(pt.x, pt.y);
            l = MAKELPARAM(m, v.id);
        } else {
            w = v.id;
            l = m;
        }
        SendNotifyMessageW(v.hwnd, v.cbMsg, w, l);
    };
    send(WM_MOUSEMOVE);
    if (right) {
        send(WM_RBUTTONDOWN);
        send(WM_RBUTTONUP);
        if (v.version >= 4) send(WM_CONTEXTMENU);
    } else if (dbl) {
        send(WM_LBUTTONDBLCLK);
        send(WM_LBUTTONUP);
    } else {
        send(WM_LBUTTONDOWN);
        send(WM_LBUTTONUP);
        if (v.version >= 4) send(WM_USER);  // NIN_SELECT
    }
}

static void TrayClickAt(int i, bool right) {
    if (i < 0 || i >= (int)g_tv.size()) return;
    ULONGLONG now = GetTickCount64();
    bool dbl = !right && i == g_trayLastIdx && now - g_trayLastClick <= GetDoubleClickTime();
    g_trayLastIdx = right ? -1 : i;
    g_trayLastClick = dbl ? 0 : now;
    TrayClick(g_tv[i], right, dbl);
}

// ======================================================================
// top notch: 0 hidden, 1 time pill, 2 open panel (+ tray strip on the right)
// ======================================================================
static const float PW = 336, PH = 236, PILL_W = 92, PILL_H = 28, TMARGIN = 30;
static const float TRAY_CELL = 34, TRAY_LPAD = 12, TRAY_RPAD = 14, TRAY_TOP = 18;
static const int TRAY_ROWS = 6;
static const float TRAY_MAXW = TRAY_LPAD + TRAY_RPAD + TRAY_CELL * 5;
static Spring g_tw, g_th, g_trayX;
static bool g_trayOpen = false;
static int g_topState = 0;
static ULONGLONG g_topDwell = 0, g_topLeave = 0;
enum { Z_WIFI = 0, Z_BT, Z_NOTIF, Z_GEAR, Z_TRAY, Z_PREV, Z_PLAY, Z_NEXT, Z_MUTE, Z_SLIDER, Z_COUNT };
static float g_hz[Z_COUNT] = {}, g_pz[Z_COUNT] = {};
static float g_thz[TRAY_MAX] = {};
static int g_topHover = -1, g_topPress = -1;
static bool g_volDrag = false;
static ULONGLONG g_nextVolRead = 0, g_nextNetRead = 0, g_nextTrayCheck = 0;
static int g_lastMinute = -1;

static bool TopActive() { return g_topIsland && !g_fullscreen && !g_nativeTemp; }

static int TrayCols() { return max(1, ((int)g_tv.size() + TRAY_ROWS - 1) / TRAY_ROWS); }
static float TrayW() { return TRAY_LPAD + TRAY_RPAD + TrayCols() * TRAY_CELL; }

static void SetTopTargets() {
    int st = TopActive() ? max(g_topState, g_topClock ? 1 : 0) : 0;
    g_tw.t = st == 2 ? PW : PILL_W;
    g_th.t = st == 2 ? PH : st == 1 ? PILL_H : 0;
    g_trayX.t = st == 2 && g_trayOpen ? TrayW() : 0;
    g_tw.eps = g_th.eps = g_trayX.eps = 0.02f;
}

static float Openness() { return Clamp01((g_th.x - PILL_H) / (PH - PILL_H)); }
static float TopF() { return Lerp(11, 16, Openness()); }
static float TopR() { return Lerp(13, 26, Openness()); }

static void OpenPanel() {
    if (!TopActive()) return;
    g_topState = 2;
    g_topLeave = 0;
    ReadVolume(true);
    g_volDisp.Snap(g_vol);
    ReadNetwork();
    ReadBattery();
    ULONGLONG now = GetTickCount64();
    g_nextVolRead = now + 300;
    g_nextNetRead = now + 3000;
    InterlockedExchange(&g_mediaWatch, 1);
    MediaKick(MEV_PROPS | MEV_PLAY);
    InterlockedExchange(&g_trayDirty, 1);
    SetTopTargets();
}

static void ClosePanel() {
    g_topState = 0;
    g_topDwell = 0;
    g_topHover = g_topPress = -1;
    g_trayOpen = false;
    InterlockedExchange(&g_mediaWatch, 0);
}

struct TopLayout {
    float left, s, trayLeft;
    Gdiplus::RectF tile[3], gear, tray, cover, prev, play, next, mute, slider;
};

static TopLayout GetTopLayout() {
    TopLayout L;
    float s = L.s = Scale();
    L.left = g_top.w / 2.0f - PW * s / 2;
    L.trayLeft = L.left + PW * s;
    const float pad = 18;
    float tw = (PW - pad * 2 - 16) / 3;
    auto R = [&](float x, float y, float w, float h) { return Gdiplus::RectF(L.left + x * s, y * s, w * s, h * s); };
    for (int i = 0; i < 3; i++) L.tile[i] = R(pad + i * (tw + 8), 78, tw, 40);
    L.tray = R(PW - pad - 30, 17, 30, 30);
    L.gear = R(PW - pad - 30 - 38, 17, 30, 30);
    L.cover = R(pad, 132, 44, 44);
    L.next = R(PW - pad - 31, 139, 30, 30);
    L.play = R(PW - pad - 31 - 36, 139, 30, 30);
    L.prev = R(PW - pad - 31 - 72, 139, 30, 30);
    L.mute = R(pad - 6, 190, 30, 30);
    L.slider = R(pad + 34, 190, PW - pad * 2 - 34 - 40, 30);
    return L;
}

static Gdiplus::RectF TrayCell(const TopLayout& L, int i) {
    float s = L.s;
    int col = i / TRAY_ROWS, row = i % TRAY_ROWS;
    return Gdiplus::RectF(L.trayLeft + (TRAY_LPAD + col * TRAY_CELL) * s, (TRAY_TOP + row * TRAY_CELL) * s,
                          TRAY_CELL * s, TRAY_CELL * s);
}

static float TrayProgress() { return Clamp01(g_trayX.x / fmaxf(1.0f, TrayW())); }

static int HitTop(int x, int y) {
    if (Openness() < 0.85f) return -1;
    TopLayout L = GetTopLayout();
    Gdiplus::PointF p((float)x, (float)y);
    for (int i = 0; i < 3; i++)
        if (L.tile[i].Contains(p)) return Z_WIFI + i;
    if (L.gear.Contains(p)) return Z_GEAR;
    if (L.tray.Contains(p)) return Z_TRAY;
    if (L.prev.Contains(p)) return Z_PREV;
    if (L.play.Contains(p)) return Z_PLAY;
    if (L.next.Contains(p)) return Z_NEXT;
    if (L.mute.Contains(p)) return Z_MUTE;
    Gdiplus::RectF sl = L.slider;
    sl.Inflate(6 * L.s, 2 * L.s);
    if (sl.Contains(p)) return Z_SLIDER;
    if (g_trayOpen && TrayProgress() > 0.9f)
        for (int i = 0; i < (int)g_tv.size(); i++)
            if (TrayCell(L, i).Contains(p)) return Z_COUNT + i;
    return -1;
}

static void VolumeFromX(int x) {
    TopLayout L = GetTopLayout();
    SetVolume((x - L.slider.X) / L.slider.Width);
}

// ======================================================================
// vector icons (drawn in a 16-unit box centred on cx, cy)
// ======================================================================
static Gdiplus::Pen* IconPen(Gdiplus::Color c, float u) {
    auto* p = new Gdiplus::Pen(c, 1.45f * u);
    p->SetStartCap(Gdiplus::LineCapRound);
    p->SetEndCap(Gdiplus::LineCapRound);
    p->SetLineJoin(Gdiplus::LineJoinRound);
    return p;
}

static void StrokeIn(Gdiplus::Graphics& g, Gdiplus::GraphicsPath& p, float cx, float cy, float u, Gdiplus::Color c) {
    Gdiplus::Matrix m(u, 0, 0, u, cx, cy);
    p.Transform(&m);
    Gdiplus::Pen* pen = IconPen(c, u);
    g.DrawPath(pen, &p);
    delete pen;
}

static void FillIn(Gdiplus::Graphics& g, Gdiplus::GraphicsPath& p, float cx, float cy, float u, Gdiplus::Color c) {
    Gdiplus::Matrix m(u, 0, 0, u, cx, cy);
    p.Transform(&m);
    Gdiplus::SolidBrush b(c);
    g.FillPath(&b, &p);
}

static Gdiplus::Color Fade(Gdiplus::Color c, float k) { return Gdiplus::Color(A8(c.GetA() / 255.0f * k), c.GetR(), c.GetG(), c.GetB()); }

static void IconWifi(Gdiplus::Graphics& g, float cx, float cy, float u, Gdiplus::Color c, int bars, bool off) {
    for (int i = 0; i < 3; i++) {
        float r = 2.6f + i * 2.7f;
        Gdiplus::GraphicsPath p;
        p.AddArc(-r, 4.5f - r, r * 2, r * 2, 225, 90);
        StrokeIn(g, p, cx, cy, u, i < bars && !off ? c : Fade(c, 0.3f));
    }
    Gdiplus::GraphicsPath d;
    d.AddEllipse(-1.1f, 3.4f, 2.2f, 2.2f);
    FillIn(g, d, cx, cy, u, off ? Fade(c, 0.3f) : c);
    if (off) {
        Gdiplus::GraphicsPath s;
        s.AddLine(-6.0f, -6.0f, 6.0f, 6.0f);
        StrokeIn(g, s, cx, cy, u, c);
    }
}

static void IconEthernet(Gdiplus::Graphics& g, float cx, float cy, float u, Gdiplus::Color c) {
    Gdiplus::GraphicsPath p;
    RoundPath(p, Gdiplus::RectF(-5.5f, -4.5f, 11, 9), 2.2f);
    p.StartFigure();
    p.AddLine(-2.2f, -1.5f, -2.2f, 0.5f);
    p.StartFigure();
    p.AddLine(0.0f, -1.5f, 0.0f, 0.5f);
    p.StartFigure();
    p.AddLine(2.2f, -1.5f, 2.2f, 0.5f);
    StrokeIn(g, p, cx, cy, u, c);
}

static void IconBluetooth(Gdiplus::Graphics& g, float cx, float cy, float u, Gdiplus::Color c) {
    Gdiplus::PointF pts[] = {{-3.4f, -3.2f}, {3.4f, 3.0f}, {0.0f, 6.4f}, {0.0f, -6.4f}, {3.4f, -3.0f}, {-3.4f, 3.2f}};
    Gdiplus::GraphicsPath p;
    p.AddLines(pts, 6);
    StrokeIn(g, p, cx, cy, u, c);
}

static void IconBell(Gdiplus::Graphics& g, float cx, float cy, float u, Gdiplus::Color c) {
    Gdiplus::GraphicsPath p;
    p.AddLine(-5.8f, 3.6f, -4.5f, 2.0f);
    p.AddLine(-4.5f, 2.0f, -4.5f, -1.4f);
    p.AddArc(-4.5f, -5.9f, 9.0f, 9.0f, 180, 180);
    p.AddLine(4.5f, -1.4f, 4.5f, 2.0f);
    p.AddLine(4.5f, 2.0f, 5.8f, 3.6f);
    p.CloseFigure();
    p.StartFigure();
    p.AddArc(-1.9f, 3.9f, 3.8f, 3.8f, 0, 180);
    StrokeIn(g, p, cx, cy, u, c);
}

static void IconSliders(Gdiplus::Graphics& g, float cx, float cy, float u, Gdiplus::Color c) {
    const float ys[3] = {-4.2f, 0.0f, 4.2f}, ks[3] = {2.6f, -2.4f, 1.0f};
    Gdiplus::GraphicsPath lines, knobs;
    for (int i = 0; i < 3; i++) {
        lines.StartFigure();
        lines.AddLine(-6.0f, ys[i], 6.0f, ys[i]);
        knobs.AddEllipse(ks[i] - 1.7f, ys[i] - 1.7f, 3.4f, 3.4f);
    }
    StrokeIn(g, lines, cx, cy, u, Fade(c, 0.55f));
    FillIn(g, knobs, cx, cy, u, c);
}

static void IconSpeaker(Gdiplus::Graphics& g, float cx, float cy, float u, Gdiplus::Color c, float level, bool mute) {
    Gdiplus::PointF body[] = {{-6.8f, -2.3f}, {-4.0f, -2.3f}, {-0.4f, -5.6f}, {-0.4f, 5.6f}, {-4.0f, 2.3f}, {-6.8f, 2.3f}};
    Gdiplus::GraphicsPath b;
    b.AddPolygon(body, 6);
    FillIn(g, b, cx, cy, u, c);
    if (mute) {
        Gdiplus::GraphicsPath x;
        x.AddLine(2.6f, -2.4f, 7.0f, 2.0f);
        x.StartFigure();
        x.AddLine(7.0f, -2.4f, 2.6f, 2.0f);
        StrokeIn(g, x, cx, cy, u, c);
        return;
    }
    for (int i = 0; i < 2; i++) {
        float r = 3.2f + i * 3.2f;
        Gdiplus::GraphicsPath w;
        w.AddArc(-0.4f - r, -r, r * 2, r * 2, -50, 100);
        StrokeIn(g, w, cx, cy, u, level > (i == 0 ? 0.005f : 0.5f) ? c : Fade(c, 0.25f));
    }
}

// ======================================================================
// launcher: replaces the Start menu, grows out of the dock
// ======================================================================
#define WM_APP_LSCAN_DONE (WM_APP + 12)
struct LApp {
    std::wstring name, id, lname;
    Gdiplus::Bitmap* icon = nullptr;
    volatile LONG ready = 0;  // set by the icon worker once `icon` is final
};
static std::vector<LApp*> g_lapps;
struct IconJob {
    std::vector<LApp*> items;
    volatile LONG next = 0;
    int px = 34;
};
static IconJob* g_iconJob = nullptr;
static HANDLE g_iconThreads[3] = {};
static volatile LONG g_iconStop = 0;
static volatile LONG g_lnIconDirty = 0;
static HANDLE g_scanThread = nullptr;
static volatile LONG g_scanStop = 0;
static bool g_lnScanning = false;
static int g_lIconPx = 0;
static std::vector<LApp*> g_lview;  // filtered by the query
static ULONGLONG g_lappsAt = 0;
static ULONGLONG g_lnOpenedAt = 0;
static bool g_lnFocused = false;
static bool g_startDown = false;
static bool g_lastCaret = false;
static std::wstring g_query;
static bool g_lnOpen = false;
static Spring g_ln;
static float g_lnScroll = 0, g_lnScrollT = 0;
static int g_lnHover = -1, g_lnPress = -1, g_lnSel = -1;
static int g_lnBtnHover = 0, g_lnBtnPress = 0;  // 0 = none, 1 = restart, 2 = shutdown, 3 = clear search
static float g_lnBtnHz[2] = {};
static bool g_lnScrollDrag = false, g_lnScrollHover = false;
static const float LW = 520, LH = 500, LPAD = 25, LCELL_W = 94, LCELL_H = 82, LGRID_TOP = 66, LICON = 34, LHDR = 28, LSEC_GAP = 12;
static const int LCOLS = 5;

// apps pinned to the Start menu (ids from shell:AppsFolder), kept in the mod's own storage
static std::vector<std::wstring> g_lpins;
static bool g_lpinsLoaded = false;
static int g_lnPin = 0;  // how many pinned apps lead the current view (0 while searching)

static const GUID kBHID_EnumItems = {0x94F60519, 0x2850, 0x4924, {0xAA, 0x5A, 0xD1, 0x5E, 0x84, 0x86, 0x80, 0x39}};
static const GUID kIID_IEnumShellItems = {0x70629033, 0xE363, 0x4A28, {0xA5, 0x67, 0x0D, 0xB7, 0x80, 0x06, 0xE6, 0xD7}};

static std::wstring LowerW(std::wstring s) {
    if (!s.empty()) CharLowerBuffW(&s[0], (DWORD)s.size());
    return s;
}

static bool EndsWith(const std::wstring& s, const std::wstring& t) {
    return s.size() >= t.size() && s.compare(s.size() - t.size(), t.size(), t) == 0;
}

// manuals, uninstallers and web links clutter the Start "All apps" list
static bool JunkApp(const std::wstring& lname, const std::wstring& lid) {
    static PCWSTR words[] = {L"uninstall", L"readme", L"read me", L"manual", L"user guide", L"documentation",
                             L"website", L"web site", L"help", L"license", L"changelog", L"release notes",
                             L"faq", L"\u0443\u0434\u0430\u043b\u0438\u0442\u044c", L"tutorial"};
    for (PCWSTR w : words)
        if (lname.find(w) != std::wstring::npos) return true;
    static PCWSTR exts[] = {L".url", L".txt", L".pdf", L".chm", L".htm", L".html", L".rtf", L".ini"};
    for (PCWSTR e : exts)
        if (EndsWith(lid, e)) return true;
    return false;
}

static void StopIconWorker() {
    InterlockedExchange(&g_iconStop, 1);
    HANDLE hs[3];
    int n = 0;
    for (HANDLE& h : g_iconThreads) {
        if (h) {
            hs[n++] = h;
            h = nullptr;
        }
    }
    if (n > 0) {
        WaitForMultipleObjects(n, hs, TRUE, INFINITE);
        for (int i = 0; i < n; i++) CloseHandle(hs[i]);
    }
    delete g_iconJob;
    g_iconJob = nullptr;
    InterlockedExchange(&g_iconStop, 0);
}

static void StopLauncherScan() {
    InterlockedExchange(&g_scanStop, 1);
    if (g_scanThread) {
        WaitForSingleObject(g_scanThread, INFINITE);
        CloseHandle(g_scanThread);
        g_scanThread = nullptr;
    }
    g_lnScanning = false;
    InterlockedExchange(&g_scanStop, 0);
}

// Shell icons can take tens of ms each; load them in parallel off the render thread.
static DWORD WINAPI IconWorker(LPVOID p) {
    auto* job = (IconJob*)p;
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    size_t count = job->items.size();
    while (!InterlockedCompareExchange(&g_iconStop, 0, 0)) {
        LONG idx = InterlockedIncrement(&job->next) - 1;
        if (idx < 0 || (size_t)idx >= count) break;
        LApp* a = job->items[(size_t)idx];
        if (InterlockedCompareExchange(&a->ready, 0, 0)) continue;
        a->icon = ShellIcon(L"shell:AppsFolder\\" + a->id, job->px);
        InterlockedExchange(&a->ready, 1);
        InterlockedExchange(&g_lnIconDirty, 1);
    }
    CoUninitialize();
    return 0;
}

static void StartIconWorker() {
    StopIconWorker();
    if (g_lapps.empty()) return;
    auto* job = new IconJob();
    job->px = g_lIconPx > 0 ? g_lIconPx : (int)lroundf(LICON * Scale());
    // Queue pinned apps first so visible icons appear immediately.
    std::unordered_map<LApp*, bool> queued;
    for (auto& p : g_lpins) {
        for (LApp* a : g_lapps) {
            if (IEq(a->id, p)) {
                if (!InterlockedCompareExchange(&a->ready, 0, 0) && !queued[a]) {
                    job->items.push_back(a);
                    queued[a] = true;
                }
                break;
            }
        }
    }
    for (LApp* a : g_lapps) {
        if (!InterlockedCompareExchange(&a->ready, 0, 0) && !queued[a]) {
            job->items.push_back(a);
            queued[a] = true;
        }
    }
    if (job->items.empty()) {
        delete job;
        return;
    }
    g_iconJob = job;
    int workers = min(3, (int)job->items.size());
    for (int i = 0; i < workers; i++) {
        g_iconThreads[i] = CreateThread(nullptr, 0, IconWorker, job, 0, nullptr);
        if (g_iconThreads[i]) SetThreadPriority(g_iconThreads[i], THREAD_PRIORITY_BELOW_NORMAL);
    }
}

static void FreeLauncherApps() {
    StopLauncherScan();
    StopIconWorker();
    if (g_dock.hwnd) {
        MSG m;
        while (PeekMessageW(&m, g_dock.hwnd, WM_APP_LSCAN_DONE, WM_APP_LSCAN_DONE, PM_REMOVE)) {
            auto* list = (std::vector<LApp*>*)m.lParam;
            if (list) {
                for (LApp* a : *list) {
                    delete a->icon;
                    delete a;
                }
                delete list;
            }
        }
    }
    for (LApp* a : g_lapps) {
        delete a->icon;
        delete a;
    }
    g_lapps.clear();
    g_lview.clear();
}

static DWORD WINAPI LauncherScanThread(LPVOID p) {
    HWND hwnd = (HWND)p;
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    auto* fresh = new std::vector<LApp*>();
    IShellItem* folder = nullptr;
    if (SUCCEEDED(SHCreateItemFromParsingName(L"shell:AppsFolder", nullptr, kIID_IShellItem, (void**)&folder)) && folder) {
        IEnumShellItems* en = nullptr;
        if (SUCCEEDED(folder->BindToHandler(nullptr, kBHID_EnumItems, kIID_IEnumShellItems, (void**)&en)) && en) {
            IShellItem* it = nullptr;
            ULONG got = 0;
            while (!InterlockedCompareExchange(&g_scanStop, 0, 0) && en->Next(1, &it, &got) == S_OK && it) {
                PWSTR n = nullptr, id = nullptr;
                if (SUCCEEDED(it->GetDisplayName(SIGDN_NORMALDISPLAY, &n)) &&
                    SUCCEEDED(it->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &id)) && n && id) {
                    auto* a = new LApp();
                    a->name = n;
                    a->id = id;
                    a->lname = LowerW(a->name);
                    if (!a->name.empty() && !JunkApp(a->lname, LowerW(a->id))) fresh->push_back(a);
                    else delete a;
                }
                if (n) CoTaskMemFree(n);
                if (id) CoTaskMemFree(id);
                it->Release();
                it = nullptr;
            }
            en->Release();
        }
        folder->Release();
    }
    CoUninitialize();
    if (InterlockedCompareExchange(&g_scanStop, 0, 0)) {
        for (LApp* a : *fresh) delete a;
        delete fresh;
        return 0;
    }
    std::sort(fresh->begin(), fresh->end(), [](LApp* a, LApp* b) { return a->lname < b->lname; });
    std::vector<LApp*> uniq;
    uniq.reserve(fresh->size());
    for (LApp* a : *fresh) {
        if (!uniq.empty() && uniq.back()->lname == a->lname) {
            delete a;
            continue;
        }
        uniq.push_back(a);
    }
    *fresh = std::move(uniq);
    if (!hwnd || !PostMessageW(hwnd, WM_APP_LSCAN_DONE, 0, (LPARAM)fresh)) {
        for (LApp* a : *fresh) delete a;
        delete fresh;
    }
    return 0;
}

static void StartLauncherScan() {
    if (g_lnScanning || !g_dock.hwnd) return;
    if (g_scanThread) {
        WaitForSingleObject(g_scanThread, INFINITE);
        CloseHandle(g_scanThread);
        g_scanThread = nullptr;
    }
    g_lnScanning = true;
    InterlockedExchange(&g_scanStop, 0);
    g_scanThread = CreateThread(nullptr, 0, LauncherScanThread, g_dock.hwnd, 0, nullptr);
    if (g_scanThread) SetThreadPriority(g_scanThread, THREAD_PRIORITY_BELOW_NORMAL);
    else g_lnScanning = false;
}

static void SaveLPins() {
    Wh_SetIntValue(UserKey(L"lpinCount").c_str(), (int)g_lpins.size());
    for (size_t i = 0; i < g_lpins.size(); i++) {
        std::wstring k = UserKey(L"lpin" + std::to_wstring(i));
        Wh_SetStringValue(k.c_str(), g_lpins[i].c_str());
    }
}

// first run: universal default pins matched against installed apps
static void SeedLPins() {
    static PCWSTR names[] = {L"settings", L"file explorer", L"terminal", L"windows terminal", L"command prompt",
                             L"microsoft store", L"notepad", L"calculator", L"snipping tool", L"paint",
                             L"google chrome", L"microsoft edge", L"mozilla firefox", L"brave",
                             L"visual studio code", L"telegram", L"discord", L"spotify", L"obsidian"};
    g_lpins.clear();
    for (PCWSTR n : names) {
        std::wstring name = n;
        LApp* hit = nullptr;
        for (LApp* a : g_lapps)
            if (a->lname == name) {
                hit = a;
                break;
            }
        if (!hit && name.size() >= 4)
            for (LApp* a : g_lapps)
                if (a->lname.rfind(name + L" ", 0) == 0) {
                    hit = a;
                    break;
                }
        if (hit) g_lpins.push_back(hit->id);
    }
}

static void LoadLPins() {
    if (g_lpinsLoaded || g_lapps.empty()) return;
    g_lpinsLoaded = true;
    int cnt = Wh_GetIntValue(UserKey(L"lpinCount").c_str(), -1);
    if (cnt < 0) {
        SeedLPins();
        SaveLPins();
        return;
    }
    g_lpins.clear();
    wchar_t buf[MAX_PATH * 4];
    for (int i = 0; i < cnt; i++) {
        std::wstring k = UserKey(L"lpin" + std::to_wstring(i));
        size_t n = Wh_GetStringValue(k.c_str(), buf, _countof(buf));
        if (n > 0) g_lpins.emplace_back(buf, wcsnlen(buf, _countof(buf)));
    }
}

static bool LIsPinned(const std::wstring& id) {
    for (auto& p : g_lpins)
        if (IEq(p, id)) return true;
    return false;
}

static void FilterLauncher() {
    g_lview.clear();
    g_lnPin = 0;
    std::wstring q = LowerW(g_query);
    if (q.empty()) {
        // pinned apps first, then the whole list
        for (auto& p : g_lpins)
            for (LApp* a : g_lapps)
                if (IEq(a->id, p)) {
                    g_lview.push_back(a);
                    g_lnPin++;
                    break;
                }
        for (LApp* a : g_lapps) g_lview.push_back(a);
    } else {
        for (LApp* a : g_lapps)
            if (a->lname.find(q) != std::wstring::npos) g_lview.push_back(a);
    }
    g_lnScrollT = 0;
    g_lnHover = g_lnPress = -1;
    g_lnSel = (!g_query.empty() && !g_lview.empty()) ? 0 : -1;
    g_dockDirty = true;
}

static void ClosePreview();
static void OnLauncherScanDone(std::vector<LApp*>* fresh);

static void ForceForeground(HWND hwnd) {
    if (GetForegroundWindow() == hwnd) return;
    // Standard safe foreground unlock without AttachThreadInput
    INPUT input = {};
    SendInput(1, &input, sizeof(INPUT));
    SetForegroundWindow(hwnd);
}

static void OpenLauncher() {
    if (g_lnOpen) return;
    ClosePreview();
    if (g_lapps.empty() || GetTickCount64() - g_lappsAt >= 300000) StartLauncherScan();
    LoadLPins();
    g_query.clear();
    FilterLauncher();
    g_lnScroll = g_lnScrollT = 0;
    g_lnOpen = true;
    g_lnOpenedAt = GetTickCount64();
    g_ln.eps = 0.001f;
    g_ln.t = 1;
    ForceForeground(g_dock.hwnd);  // reliably gives the search line keyboard focus
    g_lnFocused = (GetForegroundWindow() == g_dock.hwnd);
    g_dockDirty = true;
}

static void CloseLauncher() {
    if (!g_lnOpen) return;
    g_lnOpen = false;
    g_lnFocused = false;
    g_ln.t = 0;
    g_lnHover = g_lnPress = g_lnSel = -1;
    g_lnBtnHover = g_lnBtnPress = 0;
    g_lnScrollDrag = g_lnScrollHover = false;
}

static void ToggleLauncher() {
    if (g_lnOpen) CloseLauncher();
    else OpenLauncher();
}

static void LaunchLApp(LApp* a) {
    Run(L"shell:AppsFolder\\" + a->id);
    CloseLauncher();
}

static void PowerAction(bool restart) {
    CloseLauncher();
    ShellExecuteW(nullptr, nullptr, L"shutdown.exe", restart ? L"/r /t 0" : L"/s /t 0", nullptr, SW_HIDE);
}

struct LLayout {
    float left, top, s, gridTop, gridBottom;
    Gdiplus::RectF search, btnClear, btnRestart, btnPower, scrollTrack;
};

static LLayout GetLLayout() {
    LLayout L;
    float s = L.s = Scale();
    L.left = g_dock.w / 2.0f - LW * s / 2;
    L.top = g_dock.h - (SlabH() + LH) * s;
    float barY = L.top + 18 * s, barH = 34 * s, btnSz = 34 * s, btnGap = 6 * s;
    float rightEdge = L.left + (LW - LPAD) * s;
    L.btnPower = Gdiplus::RectF(rightEdge - btnSz, barY, btnSz, btnSz);
    L.btnRestart = Gdiplus::RectF(L.btnPower.X - btnGap - btnSz, barY, btnSz, btnSz);
    L.search = Gdiplus::RectF(L.left + LPAD * s, barY, (L.btnRestart.X - 10 * s) - (L.left + LPAD * s), barH);
    L.btnClear = Gdiplus::RectF(L.search.GetRight() - 28 * s, L.search.Y + 3 * s, 24 * s, L.search.Height - 6 * s);
    L.gridTop = L.top + LGRID_TOP * s;
    L.gridBottom = g_dock.h - (SlabH() + 6) * s;
    L.scrollTrack = Gdiplus::RectF(L.left + (LW - 16) * s, L.gridTop + 4 * s, 14 * s, (L.gridBottom - L.gridTop) - 10 * s);
    return L;
}

static int HitLauncherBtn(int x, int y) {
    if (!g_lnOpen || g_ln.x < 0.6f) return 0;
    LLayout L = GetLLayout();
    if (L.btnRestart.Contains((float)x, (float)y)) return 1;
    if (L.btnPower.Contains((float)x, (float)y)) return 2;
    if (!g_query.empty() && L.btnClear.Contains((float)x, (float)y)) return 3;
    return 0;
}

// content height of the pinned block (header + rows + section gap), 0 when nothing is pinned or while searching
static float LPinH() {
    if (!g_query.empty() || g_lnPin <= 0) return 0;
    return LHDR + ((g_lnPin + LCOLS - 1) / LCOLS) * LCELL_H + LSEC_GAP;
}

// top of cell i inside the scrolling content, logical px
static float LCellY(int i) {
    if (!g_query.empty()) return (i / LCOLS) * LCELL_H;
    if (i < g_lnPin) return LHDR + (i / LCOLS) * LCELL_H;
    return LPinH() + LHDR + ((i - g_lnPin) / LCOLS) * LCELL_H;
}

static int LCellCol(int i) { return (g_query.empty() && i >= g_lnPin) ? (i - g_lnPin) % LCOLS : i % LCOLS; }

static float LContentH() {
    int n = (int)g_lview.size();
    if (!g_query.empty()) return ((n + LCOLS - 1) / LCOLS) * LCELL_H;
    return LPinH() + LHDR + (((n - g_lnPin) + LCOLS - 1) / LCOLS) * LCELL_H;
}

static float LMaxScroll(const LLayout& L) {
    return fmaxf(0.0f, LContentH() - (L.gridBottom - L.gridTop) / L.s + 8);
}

static void OnLauncherScanDone(std::vector<LApp*>* fresh) {
    g_lnScanning = false;
    if (!fresh) return;
    StopIconWorker();
    int px = (int)lroundf(LICON * Scale());
    bool samePx = (px == g_lIconPx);
    std::unordered_map<std::wstring, LApp*> oldById;
    oldById.reserve(g_lapps.size());
    for (LApp* a : g_lapps) oldById[LowerW(a->id)] = a;
    if (samePx) {
        for (LApp* a : *fresh) {
            auto it = oldById.find(LowerW(a->id));
            if (it != oldById.end() && InterlockedCompareExchange(&it->second->ready, 0, 0)) {
                a->icon = it->second->icon;
                it->second->icon = nullptr;
                a->ready = 1;
            }
        }
    }
    for (LApp* a : g_lapps) {
        delete a->icon;
        delete a;
    }
    g_lapps = std::move(*fresh);
    delete fresh;
    g_lappsAt = GetTickCount64();
    g_lIconPx = px;
    LoadLPins();
    StartIconWorker();
    if (g_lnOpen) {
        float keep = g_lnScrollT;
        FilterLauncher();
        g_lnScrollT = fminf(keep, LMaxScroll(GetLLayout()));
    }
}

static Gdiplus::RectF LCell(const LLayout& L, int i) {
    float s = L.s;
    return Gdiplus::RectF(L.left + (LPAD + LCellCol(i) * LCELL_W) * s, L.gridTop + (LCellY(i) - g_lnScroll) * s,
                          (LCELL_W - 4) * s, (LCELL_H - 4) * s);
}

static int HitLauncher(int x, int y) {
    if (!g_lnOpen || g_ln.x < 0.6f) return -1;
    LLayout L = GetLLayout();
    if (y < L.gridTop || y > L.gridBottom) return -1;
    for (int i = 0; i < (int)g_lview.size(); i++)
        if (LCell(L, i).Contains((float)x, (float)y)) return i;
    return -1;
}

static void ScrollLauncher(int wheel) {
    LLayout L = GetLLayout();
    g_lnScrollT = fminf(fmaxf(g_lnScrollT - wheel / 120.0f * LCELL_H, 0.0f), LMaxScroll(L));
}

static void ScrollFromY(int y) {
    LLayout L = GetLLayout();
    float maxS = LMaxScroll(L);
    if (maxS <= 0.5f) return;
    float frac = Clamp01(((float)y - L.scrollTrack.Y) / fmaxf(L.scrollTrack.Height, 1.0f));
    g_lnScrollT = frac * maxS;
    g_dockDirty = true;
}

static void EnsureSelVisible() {
    if (g_lnSel < 0 || g_lnSel >= (int)g_lview.size()) return;
    LLayout L = GetLLayout();
    float viewH = (L.gridBottom - L.gridTop) / L.s;
    float top = LCellY(g_lnSel) - 10;
    float bot = LCellY(g_lnSel) + LCELL_H + 14;
    if (top < g_lnScrollT) g_lnScrollT = fmaxf(0.0f, top);
    else if (bot > g_lnScrollT + viewH) g_lnScrollT = fminf(LMaxScroll(L), bot - viewH);
}

static void MoveLauncherSel(WPARAM vk, bool shift) {
    int n = (int)g_lview.size();
    if (n <= 0) return;
    if (g_lnSel < 0 || g_lnSel >= n) {
        g_lnSel = (vk == VK_UP || vk == VK_END || (vk == VK_TAB && shift)) ? n - 1 : 0;
        EnsureSelVisible();
        g_dockDirty = true;
        return;
    }
    int cur = g_lnSel;
    if (vk == VK_RIGHT || (vk == VK_TAB && !shift)) {
        cur = (cur + 1) % n;
    } else if (vk == VK_LEFT || (vk == VK_TAB && shift)) {
        cur = (cur - 1 + n) % n;
    } else if (vk == VK_HOME) {
        cur = 0;
    } else if (vk == VK_END) {
        cur = n - 1;
    } else if (vk == VK_PRIOR) {
        cur = max(0, cur - LCOLS * 4);
    } else if (vk == VK_NEXT) {
        cur = min(n - 1, cur + LCOLS * 4);
    } else if (vk == VK_DOWN || vk == VK_UP) {
        int dir = (vk == VK_DOWN) ? 1 : -1;
        int col = LCellCol(cur);
        bool inPin = g_query.empty() && cur < g_lnPin;
        int secStart = inPin ? 0 : (g_query.empty() ? g_lnPin : 0);
        int secEnd = inPin ? g_lnPin : n;
        int next = cur + dir * LCOLS;
        if (next >= secStart && next < secEnd) {
            cur = next;
        } else if (dir > 0 && inPin && g_lnPin < n) {
            cur = min(n - 1, g_lnPin + col);
        } else if (dir < 0 && !inPin && g_query.empty() && g_lnPin > 0) {
            int lastRowStart = ((g_lnPin - 1) / LCOLS) * LCOLS;
            cur = min(g_lnPin - 1, lastRowStart + col);
        } else {
            cur = dir > 0 ? secEnd - 1 : secStart;
        }
    }
    g_lnSel = cur;
    EnsureSelVisible();
    g_dockDirty = true;
}

static void PasteIntoSearch() {
    if (!OpenClipboard(g_dock.hwnd)) return;
    HANDLE h = GetClipboardData(CF_UNICODETEXT);
    if (h) {
        PCWSTR t = (PCWSTR)GlobalLock(h);
        if (t) {
            for (; *t && g_query.size() < 80; ++t) {
                if (*t == L'\r' || *t == L'\n') break;
                if (*t >= 32) g_query.push_back(*t);
            }
            GlobalUnlock(h);
            FilterLauncher();
        }
    }
    CloseClipboard();
}

static void RenderLauncher(Gdiplus::Graphics& g, float open) {
    using namespace Gdiplus;
    float a = Clamp01((open - 0.5f) / 0.5f);
    a = a * a * (3 - 2 * a);
    if (a < 0.01f) return;
    LLayout L = GetLLayout();
    float s = L.s;
    Matrix m;
    m.Translate(0, (1 - a) * 8 * s);
    g.SetTransform(&m);
    Color white(255, 255, 255, 255);

    // search line (clean original style)
    FillRound(g, Color(A8(0.075f * a), 255, 255, 255), L.search, 11 * s);
    {
        float mx = L.search.X + 17 * s, my = L.search.Y + L.search.Height / 2;
        GraphicsPath p;
        p.AddEllipse(-4.5f, -5.0f, 8.0f, 8.0f);
        p.StartFigure();
        p.AddLine(2.4f, 2.0f, 5.2f, 4.8f);
        StrokeIn(g, p, mx, my, s, Fade(white, 0.55f * a));
    }
    RectF tr(L.search.X + 34 * s, L.search.Y, L.search.Width - (g_query.empty() ? 46 : 64) * s, L.search.Height);
    bool caretVis = ((GetTickCount64() / 530) % 2 == 0) && GetForegroundWindow() == g_dock.hwnd;
    if (g_query.empty()) {
        if (caretVis) {
            SolidBrush cb(Fade(white, 0.85f * a));
            g.FillRectangle(&cb, RectF(tr.X - 2.0f * s, L.search.Y + 9 * s, 1.3f * s, L.search.Height - 18 * s));
        }
        Text(g, L"Search", g_ffText, 13 * s, RectF(tr.X + 2 * s, tr.Y, tr.Width - 2 * s, tr.Height),
             Fade(white, 0.35f * a));
    } else {
        Text(g, g_query + (caretVis ? L"|" : L""), g_ffText, 13 * s, tr, Fade(white, 0.92f * a));
        float cx = L.btnClear.X + L.btnClear.Width / 2, cy = L.btnClear.Y + L.btnClear.Height / 2;
        if (g_lnBtnHover == 3) FillRound(g, Color(A8(0.12f * a), 255, 255, 255), L.btnClear, 7 * s);
        GraphicsPath xp;
        xp.AddLine(-3.5f, -3.5f, 3.5f, 3.5f);
        xp.StartFigure();
        xp.AddLine(3.5f, -3.5f, -3.5f, 3.5f);
        StrokeIn(g, xp, cx, cy, s, Fade(white, (g_lnBtnHover == 3 ? 0.9f : 0.45f) * a));
    }

    // restart & power buttons next to search
    {
        float rh = g_lnBtnHz[0], ph = g_lnBtnHz[1];
        if (rh > 0.005f) {
            float al = (0.09f + (g_lnBtnPress == 1 ? 0.05f : 0.0f)) * rh * a;
            FillRound(g, Color(A8(al), 255, 255, 255), L.btnRestart, 10 * s);
        }
        {
            float cx = L.btnRestart.X + L.btnRestart.Width / 2, cy = L.btnRestart.Y + L.btnRestart.Height / 2;
            GraphicsPath p;
            p.AddArc(-5.2f, -5.2f, 10.4f, 10.4f, 25.0f, 290.0f);
            p.StartFigure();
            p.AddLine(3.7f, -6.3f, 4.1f, -3.3f);
            p.AddLine(4.1f, -3.3f, 1.0f, -3.7f);
            StrokeIn(g, p, cx, cy, s, Fade(white, (0.55f + 0.37f * rh) * a));
        }
        if (ph > 0.005f) {
            float al = (0.15f + (g_lnBtnPress == 2 ? 0.06f : 0.0f)) * ph * a;
            FillRound(g, Color(A8(al), 255, 78, 78), L.btnPower, 10 * s);
        }
        {
            float cx = L.btnPower.X + L.btnPower.Width / 2, cy = L.btnPower.Y + L.btnPower.Height / 2;
            GraphicsPath p;
            p.AddArc(-5.2f, -5.2f, 10.4f, 10.4f, -55.0f, 290.0f);
            p.StartFigure();
            p.AddLine(0.0f, -6.4f, 0.0f, -1.1f);
            Color pc(255, 255, (BYTE)lroundf(Lerp(255, 110, ph)), (BYTE)lroundf(Lerp(255, 110, ph)));
            StrokeIn(g, p, cx, cy, s, Fade(pc, (0.55f + 0.40f * ph) * a));
        }
    }

    // grid
    float viewH = L.gridBottom - L.gridTop;
    g.SetClip(RectF(L.left, L.gridTop, LW * s, viewH), CombineModeIntersect);
    if (g_query.empty()) {
        // subtle section headers + divider between Pinned and All
        float lx = L.left + (LPAD + 4) * s;
        float rw = (LW - LPAD * 2 - 8) * s;
        if (g_lnPin > 0) {
            RectF hp(lx, L.gridTop + (2 - g_lnScroll) * s, 160 * s, (LHDR - 4) * s);
            Text(g, L"Pinned", g_ffSemi, 11.0f * s, hp, Fade(white, 0.42f * a));
            float sepY = L.gridTop + (LPinH() - LSEC_GAP * 0.55f - g_lnScroll) * s;
            SolidBrush sb(Color(A8(0.08f * a), 255, 255, 255));
            g.FillRectangle(&sb, RectF(lx, roundf(sepY), rw, 1.0f * s));
        }
        RectF ha(lx, L.gridTop + (LPinH() + 2 - g_lnScroll) * s, 160 * s, (LHDR - 4) * s);
        Text(g, L"All apps", g_ffSemi, 11.0f * s, ha, Fade(white, 0.42f * a));
    }
    int n = g_lIconPx > 0 ? g_lIconPx : (int)lroundf(LICON * s);
    g.SetInterpolationMode(InterpolationModeBilinear);
    for (int i = 0; i < (int)g_lview.size(); i++) {
        RectF c = LCell(L, i);
        if (c.GetBottom() < L.gridTop - 4 * s || c.Y > L.gridBottom + 4 * s) continue;
        LApp* ap = g_lview[i];
        bool hov = (i == g_lnHover), sel = (i == g_lnSel);
        if (hov || sel) {
            float bgAl = (g_lnPress == i ? 0.13f : (sel ? 0.095f : 0.075f)) * a;
            FillRound(g, Color(A8(bgAl), 255, 255, 255), c, 13 * s);
            GraphicsPath hp;
            RoundPath(hp, RectF(c.X + 0.5f, c.Y + 0.5f, c.Width - 1.0f, c.Height - 1.0f), 13 * s);
            Pen hpen(Color(A8((sel ? 0.24f : 0.075f) * a), 255, 255, 255), (sel ? 1.25f : 1.0f) * s);
            g.DrawPath(&hpen, &hp);
        }
        bool ready = InterlockedCompareExchange(&ap->ready, 0, 0) != 0;
        RectF ir(roundf(c.X + (c.Width - n) / 2), roundf(c.Y + 10 * s), (float)n, (float)n);
        if (ready && ap->icon) {
            DrawBitmapAlpha(g, ap->icon, ir, a);
        } else {
            FillRound(g, Color(A8(a), 34, 34, 38), ir, n * 0.28f);
            if (ready && !ap->name.empty()) {
                Text(g, ap->name.substr(0, 1), g_ffSemi, n * 0.42f, ir, Fade(white, 0.80f * a), StringAlignmentCenter);
            }
        }
        Text(g, ap->name, g_ffText, 10.5f * s, RectF(c.X + 4 * s, c.Y + 50 * s, c.Width - 8 * s, 18 * s),
             Fade(white, ((hov || sel) ? 0.96f : 0.72f) * a), StringAlignmentCenter);
    }
    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    if (g_lview.empty())
        Text(g, g_lnScanning ? L"Loading apps..." : L"No results", g_ffText, 12.0f * s,
             RectF(L.left, L.gridTop + 34 * s, LW * s, 24 * s), Fade(white, 0.38f * a), StringAlignmentCenter);

    // soft top/bottom edge fades so scrolled rows melt cleanly into black
    if (g_lnScroll > 1.0f) {
        float fh = 14 * s;
        RectF fr(L.left, L.gridTop - 1, LW * s, fh + 1);
        LinearGradientBrush fb(PointF(0, L.gridTop), PointF(0, L.gridTop + fh), Color(255, 0, 0, 0), Color(0, 0, 0, 0));
        g.FillRectangle(&fb, fr);
    }
    {
        float fh = 18 * s;
        RectF fr(L.left, L.gridBottom - fh, LW * s, fh + 2);
        LinearGradientBrush fb(PointF(0, L.gridBottom - fh), PointF(0, L.gridBottom), Color(0, 0, 0, 0), Color(255, 0, 0, 0));
        g.FillRectangle(&fb, fr);
    }
    // interactive overlay scrollbar
    {
        float maxS = LMaxScroll(L);
        if (maxS > 1.0f) {
            float totalH = LContentH();
            float trackH = L.scrollTrack.Height;
            float thumbH = fmaxf(28 * s, trackH * ((viewH / s) / fmaxf(totalH, 1.0f)));
            float frac = Clamp01(g_lnScroll / maxS);
            float ty = L.scrollTrack.Y + (trackH - thumbH) * frac;
            bool activeSb = g_lnScrollDrag || g_lnScrollHover;
            float sw = (activeSb ? 5.0f : 3.0f) * s;
            float sx = L.left + (LW - (activeSb ? 11.0f : 10.0f)) * s;
            FillRound(g, Color(A8((activeSb ? 0.36f : 0.18f) * a), 255, 255, 255), RectF(sx, ty, sw, thumbH), sw / 2);
        }
    }
    // tooltip pill for Restart / Shut down
    if (g_lnBtnHover == 1 || g_lnBtnHover == 2) {
        g.ResetClip();
        PCWSTR tip = g_lnBtnHover == 1 ? L"Restart" : L"Shut down";
        RectF anchor = g_lnBtnHover == 1 ? L.btnRestart : L.btnPower;
        float tw = (g_lnBtnHover == 1 ? 58 : 72) * s, th = 22 * s;
        float tx = fminf(anchor.X + anchor.Width / 2 - tw / 2, L.left + (LW - 12) * s - tw);
        RectF trTip(tx, anchor.GetBottom() + 4 * s, tw, th);
        FillRound(g, Color(A8(0.92f * a), 24, 24, 28), trTip, 7 * s);
        GraphicsPath tp;
        RoundPath(tp, trTip, 7 * s);
        Pen tpen(Color(A8(0.14f * a), 255, 255, 255), 1.0f * s);
        g.DrawPath(&tpen, &tp);
        Text(g, tip, g_ffText, 10.5f * s, trTip, Fade(white, 0.90f * a), StringAlignmentCenter);
    }
    g.ResetTransform();
}

// ---- Win key: a lone press opens the launcher instead of Start ----
// Runs on its own dedicated message-pump thread so keyboard input across the
// system never waits on dock rendering, icon loading, or DwmFlush.
static HANDLE g_kbThread = nullptr;
static HANDLE g_kbReady = nullptr;
static DWORD g_kbTid = 0;
static bool g_winDown = false, g_winCombo = false;
static std::atomic<bool> g_replaceStart{false};
static std::atomic<bool> g_kbFullscreen{false};
static std::atomic<HWND> g_kbDockHwnd{nullptr};
#define WM_APP_LAUNCHER (WM_APP + 11)

static LRESULT CALLBACK KbProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        auto* k = (KBDLLHOOKSTRUCT*)lp;
        if (!(k->flags & LLKHF_INJECTED)) {
            bool down = wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN;
            if (k->vkCode == VK_LWIN || k->vkCode == VK_RWIN) {
                if (down) {
                    if (!g_winDown) {
                        g_winDown = true;
                        g_winCombo = false;
                    }
                } else {
                    bool alone = g_winDown && !g_winCombo;
                    g_winDown = false;
                    if (alone && g_replaceStart.load(std::memory_order_relaxed) &&
                        !g_kbFullscreen.load(std::memory_order_relaxed)) {
                        // an unassigned key in between makes Windows treat it as a combo: Start stays shut
                        INPUT in[2] = {};
                        in[0].type = in[1].type = INPUT_KEYBOARD;
                        in[0].ki.wVk = in[1].ki.wVk = 0xE8;
                        in[1].ki.dwFlags = KEYEVENTF_KEYUP;
                        SendInput(2, in, sizeof(INPUT));
                        HWND dock = g_kbDockHwnd.load(std::memory_order_relaxed);
                        if (dock) PostMessageW(dock, WM_APP_LAUNCHER, 0, 0);
                    }
                }
            } else if (down && g_winDown) {
                g_winCombo = true;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

static DWORD WINAPI KbThread(LPVOID) {
    MSG m;
    PeekMessageW(&m, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // force message queue creation
    HHOOK hook = SetWindowsHookExW(WH_KEYBOARD_LL, KbProc, ModModule(), 0);
    if (g_kbReady) SetEvent(g_kbReady);
    if (hook) {
        while (GetMessageW(&m, nullptr, 0, 0) > 0) {
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
        UnhookWindowsHookEx(hook);
    }
    return 0;
}

static void UpdateKbHook() {
    bool want = g_replaceStart.load(std::memory_order_relaxed);
    if (want && !g_kbThread) {
        g_kbReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        g_kbThread = CreateThread(nullptr, 0, KbThread, nullptr, 0, &g_kbTid);
        if (g_kbThread && g_kbReady) WaitForSingleObject(g_kbReady, INFINITE);
        if (g_kbReady) {
            CloseHandle(g_kbReady);
            g_kbReady = nullptr;
        }
    }
    if (!want && g_kbThread) {
        PostThreadMessageW(g_kbTid, WM_QUIT, 0, 0);
        WaitForSingleObject(g_kbThread, INFINITE);
        CloseHandle(g_kbThread);
        g_kbThread = nullptr;
        g_kbTid = 0;
    }
}

// ======================================================================
// window previews: a tab grows out of the dock above the hovered app, each
// thumbnail as wide as its window's proportions ask for
// ======================================================================
static const float PRV_TH = 124, PRV_TITLE = 24, PRV_GAP = 8, PRV_PAD = 10, PRV_MINW = 120, PRV_MAXW = 320;
static const float PRV_H = PRV_PAD + PRV_TITLE + PRV_TH + PRV_PAD;
static const float PRV_R = 16, PRV_F = 14;  // convex top corners, concave shoulders into the dock
static const int PRV_MAX = 4;
static Spring g_pv, g_pvW, g_pvX;  // open, tab width, tab centre (logical px from the dock centre)
static bool g_pvOpen = false;
static App* g_pvApp = nullptr;
static App* g_pvSuppress = nullptr;  // just clicked: no preview until the cursor moves to another app
static App* g_hoverApp = nullptr;
static std::vector<HWND> g_pvWins;
static std::vector<std::wstring> g_pvTitles;
static std::vector<HTHUMBNAIL> g_pvThumbs;
static std::vector<float> g_pvCW;  // thumbnail width per window, logical px
static ULONGLONG g_hoverSince = 0, g_pvLeaveAt = 0;
static int g_pvHover = -1, g_pvPress = -1;
static float g_pvHz[PRV_MAX] = {};
static bool g_startOpen = false;  // the system Start menu or search is open
static int g_pvCloseHover = -1, g_pvClosePress = -1;  // the little x on each window's title row
static const float PRV_X = 20;  // its hit size

static void DropThumbs() {
    for (HTHUMBNAIL t : g_pvThumbs)
        if (t) DwmUnregisterThumbnail(t);
    g_pvThumbs.clear();
}

static std::vector<HWND> PvWinsOf(const App* a) {
    std::vector<HWND> v;
    for (HWND h : a->wins) {
        if ((int)v.size() >= PRV_MAX) break;
        v.push_back(h);
    }
    return v;
}

static SIZE PvSourceSize(int i) {
    SIZE src = {16, 10};
    if (i < (int)g_pvThumbs.size() && g_pvThumbs[i]) DwmQueryThumbnailSourceSize(g_pvThumbs[i], &src);
    if (src.cx <= 0 || src.cy <= 0) src = {16, 10};
    return src;
}

static float PvContentW() {
    float w = 0;
    for (float c : g_pvCW) w += c;
    return w + (g_pvCW.empty() ? 0 : (g_pvCW.size() - 1) * PRV_GAP);
}

// widths follow the windows (they can be resized while the preview is open)
static void MeasurePreview() {
    if (!g_pvApp) return;
    std::vector<float> cw;
    for (int i = 0; i < (int)g_pvWins.size(); i++) {
        SIZE src = PvSourceSize(i);
        cw.push_back(roundf(fmaxf(PRV_MINW, fminf(PRV_MAXW, PRV_TH * src.cx / (float)src.cy))));
    }
    if (cw == g_pvCW) return;
    g_pvCW = cw;
    g_pvW.t = PvContentW() + PRV_PAD * 2;
    // centred over the app icon, kept on the screen
    float half = (PrimaryMon().right - PrimaryMon().left) / Scale() / 2 - g_pvW.t / 2 - PRV_F - 6;
    g_pvX.t = fmaxf(-half, fminf(half, g_pvApp->pos.t));
    g_dockDirty = true;
}

static void SetPreviewApp(App* a) {
    DropThumbs();
    g_pvApp = a;
    g_pvWins = PvWinsOf(a);
    g_pvTitles.clear();
    g_pvCW.clear();
    for (HWND h : g_pvWins) {
        wchar_t t[256] = {};
        GetWindowTextW(h, t, 256);
        g_pvTitles.push_back(t[0] ? std::wstring(t) : a->name);
        HTHUMBNAIL th = nullptr;
        if (FAILED(DwmRegisterThumbnail(g_dock.hwnd, h, &th))) th = nullptr;
        g_pvThumbs.push_back(th);
    }
    g_pvW.eps = g_pvX.eps = 0.02f;
    MeasurePreview();
    float half = (PrimaryMon().right - PrimaryMon().left) / Scale() / 2 - g_pvW.t / 2 - PRV_F - 6;
    g_pvX.t = fmaxf(-half, fminf(half, a->pos.t));
    if (g_pv.x < 0.02f) {
        g_pvW.Snap(g_pvW.t);
        g_pvX.Snap(g_pvX.t);
    }
    g_pvHover = g_pvPress = -1;
    g_dockDirty = true;
}

static void OpenPreview(App* a) {
    g_pvOpen = true;
    g_pv.eps = 0.001f;
    g_pv.t = 1;
    g_pvLeaveAt = 0;
    SetPreviewApp(a);
}

static void ClosePreview() {
    if (!g_pvOpen) return;
    g_pvOpen = false;
    g_pv.t = 0;
    g_pvHover = g_pvPress = -1;
    g_pvLeaveAt = 0;
    g_dockDirty = true;
}

// the tab in dock window pixels: it grows up out of the slab top, starting icon-wide
struct PvGeo {
    float cx, w, h, edge, top;
};
static PvGeo GetPvGeo() {
    float s = Scale(), pv = Clamp01(g_pv.x);
    PvGeo G;
    G.edge = g_dock.h - SlabH() * Clamp01(g_reveal.x) * s;
    G.h = PRV_H * pv * s;
    G.w = Lerp(g_iconSize + 16.0f, g_pvW.x, pv) * s;
    G.cx = g_dock.w / 2.0f + g_pvX.x * s;
    G.top = G.edge - G.h;
    return G;
}

// cell i in dock window pixels: title row + thumbnail, riding on the top of the tab
static Gdiplus::RectF PvCell(int i) {
    float s = Scale();
    PvGeo G = GetPvGeo();
    float x = G.cx - PvContentW() * s / 2;
    for (int j = 0; j < i && j < (int)g_pvCW.size(); j++) x += (g_pvCW[j] + PRV_GAP) * s;
    float w = i < (int)g_pvCW.size() ? g_pvCW[i] : PRV_MINW;
    return Gdiplus::RectF(x, G.top + PRV_PAD * s, w * s, (PRV_TITLE + PRV_TH) * s);
}

static int HitPreview(int x, int y) {
    if (!g_pvOpen || g_pv.x < 0.9f) return -1;
    float s = Scale();
    for (int i = 0; i < (int)g_pvWins.size(); i++) {
        Gdiplus::RectF c = PvCell(i);
        c.Inflate(PRV_GAP / 2 * s, PRV_PAD / 2 * s);
        if (c.Contains((float)x, (float)y)) return i;
    }
    return -1;
}

// the x sits at the right end of the title row of cell i
static Gdiplus::RectF PvCloseRect(int i) {
    float s = Scale();
    Gdiplus::RectF c = PvCell(i);
    return Gdiplus::RectF(c.GetRight() - PRV_X * s, c.Y + (PRV_TITLE / 2 - 2 - PRV_X / 2) * s, PRV_X * s, PRV_X * s);
}

static int HitPreviewClose(int x, int y) {
    if (!g_pvOpen || g_pv.x < 0.9f) return -1;
    float s = Scale();
    for (int i = 0; i < (int)g_pvWins.size(); i++) {
        Gdiplus::RectF r = PvCloseRect(i);
        r.Inflate(2 * s, 2 * s);
        if (r.Contains((float)x, (float)y)) return i;
    }
    return -1;
}

static float PvContentAlpha() {
    float a = Clamp01((g_pv.x - 0.6f) / 0.4f);
    a = a * a * (3 - 2 * a);
    return a * Clamp01(1 - fabsf(g_pvW.x - g_pvW.t) / 16);
}

static RECT PvThumbRect(int i) {
    float s = Scale();
    Gdiplus::RectF c = PvCell(i);
    float bx = c.X, by = c.Y + PRV_TITLE * s, bw = c.Width, bh = PRV_TH * s;
    SIZE src = PvSourceSize(i);
    float k = fminf(bw / src.cx, bh / src.cy);
    float w = src.cx * k, h = src.cy * k;
    float x = bx + (bw - w) / 2, y = by + (bh - h) / 2;
    RECT r = {(LONG)lroundf(x), (LONG)lroundf(y), (LONG)lroundf(x + w), (LONG)lroundf(y + h)};
    return r;
}

// thumbnails are composed by DWM above our pixels, so they follow the frame here
static void UpdateThumbs() {
    float a = PvContentAlpha();
    for (int i = 0; i < (int)g_pvThumbs.size(); i++) {
        if (!g_pvThumbs[i]) continue;
        DWM_THUMBNAIL_PROPERTIES p = {};
        p.dwFlags = DWM_TNP_VISIBLE | DWM_TNP_RECTDESTINATION | DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY;
        p.fSourceClientAreaOnly = FALSE;
        p.fVisible = a > 0.01f;
        p.opacity = A8(a);
        p.rcDestination = PvThumbRect(i);
        DwmUpdateThumbnailProperties(g_pvThumbs[i], &p);
    }
}

static void RenderPreviews(Gdiplus::Graphics& g) {
    using namespace Gdiplus;
    float a = PvContentAlpha();
    if (a < 0.01f || !g_pvApp) return;
    float s = Scale();
    for (int i = 0; i < (int)g_pvWins.size(); i++) {
        RectF c = PvCell(i);
        float hv = g_pvHz[i];
        if (hv > 0.01f) {
            RectF hr = c;
            hr.Inflate(5 * s, 5 * s);
            FillRound(g, Color(A8((0.07f + 0.03f * (g_pvPress == i)) * hv * a), 255, 255, 255), hr, 11 * s);
        }
        float tx = c.X + 2 * s;
        if (g_pvApp->icon) {
            float n = 14 * s;
            DrawBitmapAlpha(g, g_pvApp->icon, RectF(tx, c.Y + (PRV_TITLE * s - n) / 2 - 2 * s, n, n), a);
            tx += 20 * s;
        }
        Text(g, i < (int)g_pvTitles.size() ? g_pvTitles[i] : g_pvApp->name, g_ffText, 11.5f * s,
             RectF(tx, c.Y - 2 * s, c.GetRight() - tx - (PRV_X + 2) * s, PRV_TITLE * s), Color(A8(0.8f * a), 255, 255, 255));
        {   // close x: faint at rest, brighter with the row, red under the cursor
            RectF xr = PvCloseRect(i);
            bool xh = g_pvCloseHover == i;
            float xcx = xr.X + xr.Width / 2, xcy = xr.Y + xr.Height / 2;
            if (xh) FillRound(g, Color(A8((g_pvClosePress == i ? 0.85f : 1.0f) * a), 196, 43, 28), xr, xr.Width * 0.3f);
            GraphicsPath xp;
            xp.AddLine(-3.6f, -3.6f, 3.6f, 3.6f);
            xp.StartFigure();
            xp.AddLine(3.6f, -3.6f, -3.6f, 3.6f);
            float xa = xh ? 1.0f : (0.4f + 0.35f * hv);
            StrokeIn(g, xp, xcx, xcy, s, Fade(Color(255, 255, 255, 255), xa * a));
        }
        if (i >= (int)g_pvThumbs.size() || !g_pvThumbs[i]) {
            RECT r = PvThumbRect(i);
            FillRound(g, Color(A8(0.06f * a), 255, 255, 255),
                      RectF((float)r.left, (float)r.top, (float)(r.right - r.left), (float)(r.bottom - r.top)), 8 * s);
        }
    }
}

// opens after a short dwell over a running app, then follows the cursor from app to app
static void PreviewLogic(ULONGLONG now, POINT pt, const RECT& dr) {
    if (!g_dockWant || g_lnOpen || g_menuOpen || g_startOpen || g_dragOn || g_reveal.x < 0.9f) {
        ClosePreview();
        return;
    }
    App* h = g_hoverApp;
    bool runnable = h && h->alive && !h->wins.empty();
    if (runnable && h != g_pvSuppress) {
        if (g_pvOpen) {
            if (h != g_pvApp) SetPreviewApp(h);
            g_pvLeaveAt = 0;
        } else if (now - g_hoverSince >= 450 && !(GetAsyncKeyState(VK_LBUTTON) & 0x8000)) {
            OpenPreview(h);
        }
        return;
    }
    if (!g_pvOpen) return;
    if (!h && PtInRect(&dr, pt)) {
        g_pvLeaveAt = 0;
        return;
    }
    if (!g_pvLeaveAt) g_pvLeaveAt = now + 260;
    if (now >= g_pvLeaveAt) ClosePreview();
}

// windows of the shown app opened, closed or were resized: refresh the tab
static void SyncPreviewWins() {
    if (!g_pvOpen || !g_pvApp) return;
    if (!g_pvApp->alive || g_pvApp->wins.empty()) {
        ClosePreview();
        return;
    }
    if (PvWinsOf(g_pvApp) != g_pvWins) SetPreviewApp(g_pvApp);
    else MeasurePreview();
}

// ======================================================================
// rendering: dock
// ======================================================================
static const Gdiplus::Color kAccent(255, 255, 214, 10);

static void DrawStartGlyph(Gdiplus::Graphics& g, float cx, float cy, float size, float alpha) {
    float side = size * 0.82f;
    FillRound(g, Gdiplus::Color(A8(alpha * 0.95f), 255, 255, 255),
              Gdiplus::RectF(cx - side / 2, cy - side / 2, side, side), side * 0.2f);
}

static void SetupGraphics(Gdiplus::Graphics& g) {
    using namespace Gdiplus;
    g.SetSmoothingMode(SmoothingModeAntiAlias8x8);
    g.SetPixelOffsetMode(PixelOffsetModeHighQuality);
    g.SetCompositingQuality(CompositingQualityHighQuality);
    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    g.SetTextRenderingHint(TextRenderingHintAntiAlias);
    g.Clear(Color(0, 0, 0, 0));
}

static float SdBox(float px, float py, float cx, float cy, float hx, float hy, float r) {
    r = fminf(r, fminf(hx, hy));
    float qx = fabsf(px - cx) - (hx - r), qy = fabsf(py - cy) - (hy - r);
    float ox = fmaxf(qx, 0.0f), oy = fmaxf(qy, 0.0f);
    return sqrtf(ox * ox + oy * oy) + fminf(fmaxf(qx, qy), 0.0f) - r;
}

// The preview tab and the slab are merged with a smooth minimum of their
// distance fields: every inner corner becomes a soft fillet, whether the tab
// sits on the flat top or hangs past the end of the slab.
static void MeltTab(const PvGeo& G, float slabCx, float slabW, float slabR) {
    if (!g_dock.px || G.h < 0.5f || G.w < 0.5f) return;
    float s = Scale();
    float k = PRV_F * s * fminf(1.0f, G.h / (PRV_F * s * 2));  // fillet size, small while the tab is short
    float tr = fminf(PRV_R * s, fminf(G.w, G.h) / 2);
    float tcx = G.cx, tcy = G.top + G.h / 2 + 1 * s, thx = G.w / 2, thy = G.h / 2 + 1 * s;
    float big = (float)g_dock.h * 4;
    float scy = G.edge + big, shx = slabW / 2, shy = big;
    int x0 = max(0, (int)floorf(G.cx - G.w / 2 - k * 2)), x1 = min(g_dock.w, (int)ceilf(G.cx + G.w / 2 + k * 2));
    int y0 = max(0, (int)floorf(G.top - 2)), y1 = min(g_dock.h, (int)ceilf(G.edge + k * 2 + slabR));
    for (int y = y0; y < y1; y++) {
        UINT32* row = g_dock.px + (size_t)y * g_dock.w;
        float py = y + 0.5f;
        for (int x = x0; x < x1; x++) {
            float pxx = x + 0.5f;
            float ds = SdBox(pxx, py, slabCx, scy, shx, shy, slabR);
            if (ds < -1.5f) continue;  // inside the slab: icons live there
            float dt = SdBox(pxx, py, tcx, tcy, thx, thy, tr);
            float h = Clamp01(0.5f + 0.5f * (ds - dt) / k);
            float d = Lerp(ds, dt, h) - k * h * (1 - h);
            float a = Clamp01(0.5f - d);
            if (a <= 0) continue;
            UINT32 c = row[x];
            float inv = 1 - a;
            UINT32 A = (UINT32)lroundf((c >> 24) * inv + 255 * a);
            UINT32 R = (UINT32)lroundf(((c >> 16) & 255) * inv), Gc = (UINT32)lroundf(((c >> 8) & 255) * inv),
                   B = (UINT32)lroundf((c & 255) * inv);
            row[x] = (A << 24) | (R << 16) | (Gc << 8) | B;
        }
    }
}

static void RenderDock() {
    using namespace Gdiplus;
    float s = Scale();
    float slabH = SlabH();
    float open = Clamp01(g_ln.x);
    float pv = Clamp01(g_pv.x);
    bool lnSpace = g_lnOpen || g_ln.x > 0.001f;
    bool pvSpace = g_pvOpen || g_pv.x > 0.001f;
    float maxW = fmaxf(fmaxf(g_slabW.x, g_slabW.t), lnSpace ? LW : 0.0f);
    if (pvSpace)
        maxW = fmaxf(maxW, 2 * (fmaxf(fabsf(g_pvX.x), fabsf(g_pvX.t)) + fmaxf(g_pvW.x, g_pvW.t) / 2 + PRV_F + DockR() + DockF()));
    int winW = ((int)((maxW + 64) * s) + 63) & ~63;
    int winH = (int)ceilf((slabH + fmaxf(lnSpace ? LH : 0.0f, pvSpace ? PRV_H + 4 : 0.0f) + 2) * s);
    if (!g_dock.Ensure(winW, winH)) return;

    Graphics g(g_dock.gb);
    SetupGraphics(g);

    float r = Clamp01(g_reveal.x);
    if (r < 0.001f && open < 0.001f && pv < 0.001f) return;
    float cx = winW / 2.0f, edge = (float)winH;
    float H = (slabH * r + LH * open) * s;
    float W = Lerp(g_slabW.x, fmaxf(g_slabW.x, LW), open) * s;
    float R = Lerp(DockR(), 28, open), F = Lerp(DockF(), 18, open);
    GraphicsPath path;
    SmoothNotch(path, cx, W, H, R * s, F * s, false, edge);
    FillBlack(g, path);
    g.SetClip(&path);

    float rowTop = edge - slabH * r * s;  // the icon row rides on the growing edge
    float iconN = (float)IconPx();
    float cy = rowTop + (IconTop() + g_iconSize / 2.0f) * s;
    float ca = Clamp01((r - 0.35f) / 0.65f);
    ca = ca * ca * (3 - 2 * ca);
    auto X = [&](float logical) { return cx + logical * s; };

    float sp = Clamp01(g_startPress.x);
    DrawStartGlyph(g, X(StartX()), cy, iconN * 0.62f * (1 - 0.08f * sp), ca * (1 - 0.35f * sp));

    if (AliveCount() > 0) {
        float dx = X(-g_slabW.x / 2 + PADX + g_iconSize + GAP + DIV_W / 2);
        float dh = iconN * 0.5f;
        SolidBrush db(Color(A8(0.16f * ca), 255, 255, 255));
        g.FillRectangle(&db, RectF(roundf(dx) - 0.5f * s, cy - dh / 2, 1.0f * s, dh));
    }

    ULONGLONG now = GetTickCount64();
    for (App* a : g_apps) {
        float ap = Clamp01(a->appear.x);
        if (ap < 0.01f) continue;
        float pr = Clamp01(a->press.x);
        bool drag = a == g_dragApp && g_dragOn;
        float sc = (0.92f + 0.08f * ap) * (1 - 0.06f * pr);
        float alpha = ca * ap * (1 - 0.35f * pr);
        if (drag) {
            sc = 1.12f;
            alpha = ca * ap;
        }
        float x = X(a->pos.x);
        float sz = iconN * sc;
        // at rest the bitmap lands 1:1 on whole pixels, so it stays sharp
        RectF rc = sc > 0.999f ? RectF(roundf(x - iconN / 2), roundf(cy - iconN / 2), iconN, iconN)
                               : RectF(x - sz / 2, cy - sz / 2, sz, sz);
        if (a->icon) {
            DrawBitmapAlpha(g, a->icon, rc, alpha);
        } else {
            FillRound(g, Color(A8(alpha), 38, 38, 40), rc, sz * 0.26f);
            std::wstring ch = a->name.empty() ? L"" : a->name.substr(0, 1);
            Text(g, ch, g_ffSemi, sz * 0.44f, rc, Color(A8(alpha), 255, 255, 255), StringAlignmentCenter);
        }
        bool launching = a->wins.empty() && a->launchUntil > now;
        if (!a->wins.empty() || launching) {
            float act = Clamp01(a->active.x);
            float iw = (3.0f + 7.0f * act) * s, ih = 3.0f * s;
            float iy = rowTop + (IconTop() + g_iconSize + 4.5f) * s;
            float ia = launching ? 0.3f + 0.5f * (0.5f + 0.5f * sinf(now / 300.0f)) : 0.45f + 0.55f * act;
            Color c = a->attention ? Color(A8(ca * ap), kAccent.GetR(), kAccent.GetG(), kAccent.GetB())
                                   : Color(A8(ia * ca * ap), 255, 255, 255);
            FillRound(g, c, RectF(x - iw / 2, iy - ih / 2, iw, ih), ih / 2);
        }
    }

    if (open > 0.01f) RenderLauncher(g, open);
    g.ResetClip();

    if (pv > 0.001f) {
        PvGeo G = GetPvGeo();
        g.Flush(FlushIntentionSync);
        MeltTab(G, cx, W, R * s);
        GraphicsPath body;
        RoundPath(body, RectF(G.cx - G.w / 2, G.top, G.w, G.h), fminf(PRV_R * s, fminf(G.w, G.h) / 2));
        g.SetClip(&body);
        RenderPreviews(g);
        g.ResetClip();
    }
}

// ======================================================================
// rendering: top notch
// ======================================================================
static void DrawBattery(Gdiplus::Graphics& g, float x, float cy, float s, float alpha) {
    using namespace Gdiplus;
    float w = 22 * s, h = 11 * s;
    RectF body(x, cy - h / 2, w, h);
    GraphicsPath p;
    RoundPath(p, body, 3.2f * s);
    Pen pen(Color(A8(0.4f * alpha), 255, 255, 255), 1.1f * s);
    g.DrawPath(&pen, &p);
    FillRound(g, Color(A8(0.4f * alpha), 255, 255, 255), RectF(x + w + 1.2f * s, cy - 2.2f * s, 1.8f * s, 4.4f * s), 0.9f * s);
    float f = g_batt / 100.0f;
    Color c = g_batt <= 20 && !g_charging ? Color(A8(alpha), 255, 69, 58) : Color(A8(alpha), 255, 255, 255);
    FillRound(g, c, RectF(x + 2 * s, cy - h / 2 + 2 * s, (w - 4 * s) * f, h - 4 * s), 1.8f * s);
}

// transport glyphs: soft triangles with round joins
static void RoundTriangle(Gdiplus::Graphics& g, const Gdiplus::Color& col, float cx, float cy, float h, bool right) {
    using namespace Gdiplus;
    float w = h * 0.86f, k = h * 0.09f, dir = right ? 1.0f : -1.0f;
    float xBack = cx - dir * w / 2 + dir * k, xTip = cx + dir * w / 2 - dir * k;
    PointF pts[3] = {PointF(xBack, cy - h / 2 + k * 1.2f), PointF(xBack, cy + h / 2 - k * 1.2f), PointF(xTip, cy)};
    SolidBrush br(col);
    g.FillPolygon(&br, pts, 3);
    Pen pen(col, k * 2);
    pen.SetLineJoin(LineJoinRound);
    g.DrawPolygon(&pen, pts, 3);
}

// kind: 0 previous, 1 play, 2 next, 3 pause
static void DrawTransport(Gdiplus::Graphics& g, int kind, float cx, float cy, float s, const Gdiplus::Color& col) {
    using namespace Gdiplus;
    if (kind == 0 || kind == 2) {
        float d = kind == 2 ? 1.0f : -1.0f;
        RoundTriangle(g, col, cx - d * 2.5f * s, cy, 15 * s, kind == 2);
        FillRound(g, col, RectF(cx + d * 7.0f * s - 1.7f * s, cy - 7.5f * s, 3.4f * s, 15 * s), 1.7f * s);
    } else if (kind == 3) {
        FillRound(g, col, RectF(cx - 7.2f * s, cy - 9.5f * s, 5.2f * s, 19 * s), 2.2f * s);
        FillRound(g, col, RectF(cx + 2.0f * s, cy - 9.5f * s, 5.2f * s, 19 * s), 2.2f * s);
    } else {
        RoundTriangle(g, col, cx + 1.2f * s, cy, 20 * s, true);
    }
}

static void IconNote(Gdiplus::Graphics& g, float cx, float cy, float u, Gdiplus::Color c) {
    Gdiplus::GraphicsPath stem;
    stem.AddLine(1.6f, 3.6f, 1.6f, -5.6f);
    stem.AddLine(1.6f, -5.6f, 5.2f, -4.2f);
    StrokeIn(g, stem, cx, cy, u, c);
    Gdiplus::GraphicsPath head;
    head.AddEllipse(-4.2f, 1.4f, 5.8f, 4.6f);
    FillIn(g, head, cx, cy, u, c);
}

// chevron that turns from ">" (closed) to "<" (open)
static void IconChevron(Gdiplus::Graphics& g, float cx, float cy, float u, Gdiplus::Color c, float turn) {
    float k = 1 - 2 * turn;  // 1 points right, -1 points left
    Gdiplus::GraphicsPath p;
    p.AddLine(-1.8f * k, -4.2f, 2.0f * k, 0.0f);
    p.AddLine(2.0f * k, 0.0f, -1.8f * k, 4.2f);
    StrokeIn(g, p, cx, cy, u, c);
}

// controls are bare icons; a rounded-square plate fades in only under the cursor
static void HoverPlate(Gdiplus::Graphics& g, const Gdiplus::RectF& r, float hover, float press, float a, float rad) {
    float al = (0.09f + 0.04f * press) * hover * a;
    if (al < 0.004f) return;
    FillRound(g, Gdiplus::Color(A8(al), 255, 255, 255), r, rad);
}

static void RenderTop() {
    using namespace Gdiplus;
    float s = Scale();
    // the window stays centred on the screen; the tray strip grows to the right of the panel
    int winW = (int)((PW + TRAY_MAXW * 2 + 16 * 2 + TMARGIN * 2) * s);
    int winH = (int)((PH + 8) * s);
    if (!g_top.Ensure(winW, winH)) return;

    Graphics g(g_top.gb);
    SetupGraphics(g);

    float tx = g_trayX.x;
    float W = (g_tw.x + tx) * s, H = g_th.x * s;
    if (H < 0.5f) return;
    float cx = winW / 2.0f + tx * s / 2;
    float open = Openness();
    GraphicsPath path;
    SmoothNotch(path, cx, W, H, TopR() * s, TopF() * s, true, 0);
    FillBlack(g, path);
    g.SetClip(&path);

    Color white(255, 255, 255, 255);
    float a0 = Clamp01(1 - open * 4) * Clamp01((g_th.x - PILL_H * 0.5f) / (PILL_H * 0.5f));
    if (a0 > 0.01f)
        Text(g, TimeString(), g_ffSemi, 12.5f * s, RectF(winW / 2.0f - 60 * s, 0, 120 * s, PILL_H * s - 1.5f * s),
             Color(A8(a0), 255, 255, 255), StringAlignmentCenter);

    float a1 = Clamp01((open - 0.6f) / 0.4f);
    a1 = a1 * a1 * (3 - 2 * a1);
    if (a1 <= 0.01f) {
        g.ResetClip();
        return;
    }
    TopLayout L = GetTopLayout();
    Matrix m;
    m.Translate(0, -(1 - a1) * 6 * s);
    g.SetTransform(&m);
    float left = L.left;
    const float pad = 18;

    // row 1: time, date, battery, settings, tray
    Text(g, TimeString(), g_ffDisplay, 31 * s, RectF(left + 17 * s, 12 * s, 200 * s, 40 * s), Fade(white, a1));
    Text(g, DateString(), g_ffText, 12 * s, RectF(left + 19 * s, 50 * s, 200 * s, 18 * s), Fade(white, 0.48f * a1));
    {
        RectF gr = L.gear;
        HoverPlate(g, gr, g_hz[Z_GEAR], g_pz[Z_GEAR], a1, 8 * s);
        IconSliders(g, gr.X + gr.Width / 2, gr.Y + gr.Height / 2, 0.8f * s * (1 - 0.06f * g_pz[Z_GEAR]),
                    Fade(white, 0.9f * a1));
        RectF tr = L.tray;
        HoverPlate(g, tr, g_hz[Z_TRAY], g_pz[Z_TRAY], a1, 8 * s);
        IconChevron(g, tr.X + tr.Width / 2, tr.Y + tr.Height / 2, 0.95f * s * (1 - 0.06f * g_pz[Z_TRAY]),
                    Fade(white, 0.9f * a1), TrayProgress());
        if (g_batt >= 0) {
            float bx = gr.X - 34 * s;
            DrawBattery(g, bx, gr.Y + gr.Height / 2, s, 0.85f * a1);
            Text(g, std::to_wstring(g_batt) + L"%", g_ffSemi, 11.5f * s, RectF(bx - 40 * s, gr.Y, 36 * s, gr.Height),
                 Fade(white, 0.7f * a1), StringAlignmentFar);
        }
    }

    // row 2: tiles, icons only
    for (int i = 0; i < 3; i++) {
        RectF t = L.tile[i];
        float k = 1 - 0.03f * g_pz[i];
        RectF tr(t.X + t.Width * (1 - k) / 2, t.Y + t.Height * (1 - k) / 2, t.Width * k, t.Height * k);
        HoverPlate(g, tr, g_hz[i], g_pz[i], a1, 12 * s);
        float icx = tr.X + tr.Width / 2, icy = tr.Y + tr.Height / 2;
        Color ic = Fade(white, 0.92f * a1);
        if (i == 0) {
            if (g_netKind == 2) IconEthernet(g, icx, icy, 0.92f * s, ic);
            else IconWifi(g, icx, icy - 1.0f * s, 0.92f * s, ic, g_wifiSignal > 66 ? 3 : g_wifiSignal > 33 ? 2 : 1,
                          g_netKind == 0);
        } else if (i == 1) {
            IconBluetooth(g, icx, icy, 0.86f * s, ic);
        } else {
            IconBell(g, icx, icy, 0.86f * s, ic);
        }
    }

    // row 3: media
    {
        RectF cv = L.cover;
        if (g_mv.art) {
            Region old;
            g.GetClip(&old);
            GraphicsPath rp;
            RoundPath(rp, cv, 9 * s);
            g.SetClip(&rp, CombineModeIntersect);
            DrawBitmapAlpha(g, g_mv.art, cv, a1);
            g.SetClip(&old);
        } else {
            FillRound(g, Color(A8(0.07f * a1), 255, 255, 255), cv, 9 * s);
            IconNote(g, cv.X + cv.Width / 2, cv.Y + cv.Height / 2, 1.0f * s, Fade(white, 0.4f * a1));
        }
        float tx0 = cv.GetRight() + 12 * s, tw = L.prev.X - 6 * s - tx0;
        if (g_mv.has && !g_mv.title.empty()) {
            Text(g, g_mv.title, g_ffSemi, 12.5f * s, RectF(tx0, cv.Y + 3 * s, tw, 19 * s), Fade(white, 0.95f * a1));
            Text(g, g_mv.artist, g_ffText, 11.5f * s, RectF(tx0, cv.Y + 22 * s, tw, 17 * s), Fade(white, 0.5f * a1));
        } else {
            Text(g, L"Not playing", g_ffText, 12 * s, RectF(tx0, cv.Y, tw, cv.Height), Fade(white, 0.42f * a1));
        }
        float en = g_mv.has ? 1.0f : 0.35f;
        RectF bs[3] = {L.prev, L.play, L.next};
        int kinds[3] = {0, g_mv.playing ? 3 : 1, 2};
        for (int i = 0; i < 3; i++) {
            int z = Z_PREV + i;
            HoverPlate(g, bs[i], g_mv.has ? g_hz[z] : 0.0f, g_pz[z], a1, 8 * s);
            float k = 0.6f * (i == 1 ? 1.08f : 1.0f) * (1 - 0.08f * g_pz[z]);
            DrawTransport(g, kinds[i], bs[i].X + bs[i].Width / 2, bs[i].Y + bs[i].Height / 2, k * s,
                          Fade(white, 0.92f * en * a1));
        }
    }

    // row 4: volume, speaker + tick ruler with an accent cursor
    {
        RectF mr = L.mute;
        HoverPlate(g, mr, g_hz[Z_MUTE], g_pz[Z_MUTE], a1, 8 * s);
        IconSpeaker(g, mr.X + mr.Width / 2, mr.Y + mr.Height / 2, 0.82f * s, Fade(white, 0.9f * a1), g_vol,
                    g_mute || g_vol < 0.005f);
        RectF sl = L.slider;
        float v = Clamp01(g_volDisp.x);
        float dim = g_mute ? 0.4f : 1.0f;
        const int N = 29;
        float mid = sl.Y + sl.Height / 2;
        for (int i = 0; i < N; i++) {
            float f = i / (float)(N - 1);
            float x = sl.X + f * sl.Width;
            bool lit = f <= v + 0.0001f;
            float th = (i % 7 == 0 ? 11.0f : 7.0f) * s;
            float ta = lit ? 0.85f * dim : 0.2f;
            FillRound(g, Color(A8(ta * a1), 255, 255, 255), RectF(x - 0.8f * s, mid - th / 2, 1.6f * s, th), 0.8f * s);
        }
        float kx = sl.X + v * sl.Width;
        float kh = (19 + 3 * g_hz[Z_SLIDER]) * s;
        Color kc = g_mute ? Color(A8(0.5f * a1), 150, 150, 150) : Fade(kAccent, a1);
        FillRound(g, kc, RectF(kx - 1.4f * s, mid - kh / 2, 2.8f * s, kh), 1.4f * s);
        std::wstring pct = g_volOk ? std::to_wstring((int)lroundf(g_vol * 100)) : L"-";
        Text(g, pct, g_ffSemi, 12 * s, RectF(sl.X + sl.Width + 4 * s, sl.Y, 34 * s, sl.Height), Fade(white, 0.75f * a1),
             StringAlignmentFar);
    }

    // tray strip
    if (tx > 0.5f) {
        float ta = Clamp01((TrayProgress() - 0.35f) / 0.65f);
        ta = ta * ta * (3 - 2 * ta) * a1;
        SolidBrush db(Color(A8(0.1f * ta), 255, 255, 255));
        g.FillRectangle(&db, RectF(L.trayLeft, 26 * s, 1.0f * s, (PH - 52) * s));
        if (g_tv.empty()) {
            Text(g, L"-", g_ffText, 12 * s, RectF(L.trayLeft, TRAY_TOP * s, TrayW() * s, TRAY_CELL * s),
                 Fade(white, 0.35f * ta), StringAlignmentCenter);
        }
        int n = (int)lroundf(16 * s);
        for (int i = 0; i < (int)g_tv.size(); i++) {
            RectF c = TrayCell(L, i);
            float hv = i < TRAY_MAX ? g_thz[i] : 0;
            if (hv > 0.01f) FillRound(g, Color(A8((0.06f + 0.04f * hv) * hv * ta), 255, 255, 255), RectF(c.X + 2 * s, c.Y + 2 * s, c.Width - 4 * s, c.Height - 4 * s), 9 * s);
            if (g_tv[i].bmp)
                DrawBitmapAlpha(g, g_tv[i].bmp, RectF(roundf(c.X + (c.Width - n) / 2), roundf(c.Y + (c.Height - n) / 2), (float)n, (float)n), ta);
        }
    }
    (void)pad;
    g.ResetTransform();
    g.ResetClip();
}

// ======================================================================
// frame logic
// ======================================================================
static LARGE_INTEGER g_qpcFreq;
static ULONGLONG g_nextRebuild = 0, g_rebuildAt = 0, g_nextFs = 0;
static UINT g_shellMsg = 0;

static RECT DockScreenRect(const RECT& mon) {
    float s = Scale();
    float w = (g_slabW.t + DockF() * 2) * s;
    float h = SlabH();
    int cx = (mon.left + mon.right) / 2;
    RECT r = {cx - (int)(w / 2), mon.bottom - (int)(h * s), cx + (int)(w / 2), mon.bottom};
    if (g_pvOpen) {
        int ccx = cx + (int)(g_pvX.t * s), hw = (int)(g_pvW.t * s / 2);
        RECT c = {ccx - hw, mon.bottom - (int)((h + PRV_H) * s), ccx + hw, mon.bottom};
        UnionRect(&r, &r, &c);
    }
    return r;
}

static bool FgOverlapsDock(const RECT& dock) {
    HWND fg = GetForegroundWindow();
    if (!fg || fg == g_dock.hwnd || fg == g_top.hwnd || IsIconic(fg) || !IsWindowVisible(fg)) return false;
    wchar_t cls[64];
    GetClassNameW(fg, cls, 64);
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") || !wcscmp(cls, L"Shell_TrayWnd")) return false;
    RECT wr;
    if (FAILED(DwmGetWindowAttribute(fg, DWMWA_EXTENDED_FRAME_BOUNDS, &wr, sizeof(wr)))) GetWindowRect(fg, &wr);
    RECT x;
    return IntersectRect(&x, &wr, &dock) != 0;
}

// the system Start menu and search live in these hosts; the dock steps aside for them
static bool IsStartSurface(HWND h) {
    if (!h) return false;
    wchar_t cls[64];
    GetClassNameW(h, cls, 64);
    if (wcscmp(cls, L"Windows.UI.Core.CoreWindow")) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p) return false;
    wchar_t path[MAX_PATH];
    DWORD n = MAX_PATH;
    bool r = false;
    if (QueryFullProcessImageNameW(p, 0, path, &n)) {
        PCWSTR f = PathFindFileNameW(path);
        r = !_wcsicmp(f, L"StartMenuExperienceHost.exe") || !_wcsicmp(f, L"SearchHost.exe");
    }
    CloseHandle(p);
    return r;
}

static void DockLogic(ULONGLONG now, POINT pt, const RECT& mon) {
    bool want;
    RECT dr = DockScreenRect(mon);
    if (g_nativeTemp || g_startOpen || (g_fullscreen && !g_menuOpen && !g_lnOpen)) {
        want = false;
    } else if (g_mode == MODE_ALWAYS || g_menuOpen || g_lnOpen || g_pvOpen) {
        want = true;
    } else {
        bool edge = pt.y >= mon.bottom - 2 && pt.x >= mon.left && pt.x < mon.right;
        RECT hot = dr;
        InflateRect(&hot, (int)(8 * Scale()), (int)(8 * Scale()));
        bool over = g_dockWant && PtInRect(&hot, pt);
        bool clear = g_mode == MODE_SMART && !FgOverlapsDock(dr);
        if (edge || over || clear) {
            want = true;
            g_dockLeaveAt = 0;
        } else if (g_dockWant) {
            if (!g_dockLeaveAt) g_dockLeaveAt = now + 300;
            want = now < g_dockLeaveAt;
        } else {
            want = false;
        }
    }
    if (want != g_dockWant) {
        g_dockWant = want;
        g_reveal.t = want ? 1.0f : 0.0f;
        if (!want) {
            g_pressApp = nullptr;
            for (App* a : g_apps) a->press.t = 0;
            g_startPress.t = 0;
        }
    }
    PreviewLogic(now, pt, dr);
}

static void TopLogic(ULONGLONG now, POINT pt, const RECT& mon) {
    float s = Scale();
    int mid = (mon.left + mon.right) / 2;
    int dx = abs(pt.x - mid);
    bool lbutton = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    bool hot = pt.y <= mon.top + 1 && pt.y >= mon.top - 1 && dx <= (int)(150 * s);
    bool inPill = dx <= (int)((PILL_W / 2 + 16) * s) && pt.y <= mon.top + (int)((PILL_H + 8) * s) && pt.y >= mon.top - 1;
    // the panel is centred on the screen and the tray strip extends it to the right
    bool inPanel = pt.x >= mid - (int)((g_tw.x / 2 + 16) * s) - 6 &&
                   pt.x <= mid + (int)((g_tw.x / 2 + g_trayX.x + 16) * s) + 6 &&
                   pt.y <= mon.top + (int)(g_th.x * s) + 12 && pt.y >= mon.top - 1;

    if (!TopActive()) {
        if (g_topState) ClosePanel();
    } else if (g_topState == 0) {
        bool close = hot || (g_topClock && inPill);
        if (close && !lbutton) {
            if (!g_topDwell) g_topDwell = now;
            if (now - g_topDwell >= 70) {
                g_topState = 1;
                g_topLeave = 0;
            }
        } else {
            g_topDwell = 0;
        }
    } else if (g_topState == 1) {
        if (inPill || hot) {
            g_topLeave = 0;
        } else {
            if (!g_topLeave) g_topLeave = now + 280;
            if (now >= g_topLeave) {
                g_topState = 0;
                g_topDwell = 0;
            }
        }
    } else {
        if (inPanel || g_volDrag || g_menuOpen) {
            g_topLeave = 0;
        } else {
            if (!g_topLeave) g_topLeave = now + 420;
            if (now >= g_topLeave) ClosePanel();
        }
        if (g_topState == 2 && now >= g_nextVolRead && !g_volDrag) {
            ReadVolume(false);
            g_nextVolRead = now + 300;
        }
        if (g_topState == 2 && now >= g_nextNetRead) {
            ReadNetwork();
            ReadBattery();
            g_nextNetRead = now + 3000;
        }
        if (g_topState == 2 && g_trayOpen && now >= g_nextTrayCheck) {
            InterlockedExchange(&g_trayDirty, 1);  // drops icons of apps that quit without saying so
            g_nextTrayCheck = now + 2000;
        }
    }
    SetTopTargets();

    SYSTEMTIME st;
    GetLocalTime(&st);
    if (st.wMinute != g_lastMinute) {
        g_lastMinute = st.wMinute;
        g_topDirty = true;
    }
}

static void Poll(ULONGLONG now) {
    RECT mon = PrimaryMon();
    POINT pt;
    GetCursorPos(&pt);
    if (now >= g_nextFs) {
        g_fullscreen = g_skipFullscreen && FullscreenBlocked();
        g_kbFullscreen.store(g_fullscreen, std::memory_order_relaxed);
        g_nextFs = now + 400;
    }
    if (g_hideNative && !g_nativeTemp) EnforceHidden();
    if (now >= g_nextRebuild || (g_rebuildAt && now >= g_rebuildAt)) {
        RebuildApps();
        g_nextRebuild = now + 3000;
        g_rebuildAt = 0;
        g_lastFg = nullptr;
    }
    HWND fg = GetForegroundWindow();
    if (fg != g_lastFg) {
        g_lastFg = fg;
        g_startOpen = !g_replaceStart && IsStartSurface(fg);
        UpdateActive();
    }
    if (PullMedia()) g_topDirty = true;
    if (PullTray()) g_topDirty = true;
    DockLogic(now, pt, mon);
    TopLogic(now, pt, mon);
}

// Every spring is critically damped: things glide into place and stop,
// nothing bounces or wobbles.
static bool StepDock(float dt) {
    bool anim = false;
    bool showing = g_reveal.t > 0.5f;
    g_reveal.eps = 0.001f;
    anim |= g_reveal.Step(dt, showing ? 130.0f : (g_startOpen ? 380.0f : 200.0f), 1.0f);
    anim |= g_ln.Step(dt, g_ln.t > 0.5f ? 130.0f : 200.0f, 1.0f);
    anim |= Follow(g_lnScroll, g_lnScrollT, dt, 18);
    anim |= Follow(g_lnBtnHz[0], g_lnBtnHover == 1 ? 1.0f : 0.0f, dt, 14);
    anim |= Follow(g_lnBtnHz[1], g_lnBtnHover == 2 ? 1.0f : 0.0f, dt, 14);
    if (g_lnOpen) {
        bool caret = ((GetTickCount64() / 530) % 2) == 0 && GetForegroundWindow() == g_dock.hwnd;
        if (caret != g_lastCaret) {
            g_lastCaret = caret;
            g_dockDirty = true;
        }
        if (InterlockedExchange(&g_lnIconDirty, 0)) g_dockDirty = true;
    }
    anim |= g_slabW.Step(dt, 170, 1.0f);
    anim |= g_startPress.Step(dt, 700, 1.0f);
    SyncPreviewWins();
    anim |= g_pv.Step(dt, g_pv.t > 0.5f ? 150.0f : 220.0f, 1.0f);
    anim |= g_pvW.Step(dt, 200, 1.0f);
    anim |= g_pvX.Step(dt, 190, 1.0f);
    for (int i = 0; i < PRV_MAX; i++) anim |= Follow(g_pvHz[i], g_pvHover == i ? 1.0f : 0.0f, dt, 14);
    if (!g_pvOpen && g_pv.x <= 0.0f && g_pvApp) {
        DropThumbs();
        g_pvApp = nullptr;
        g_pvWins.clear();
        g_pvTitles.clear();
    }
    ULONGLONG now = GetTickCount64();
    for (size_t i = 0; i < g_apps.size();) {
        App* a = g_apps[i];
        anim |= a->pos.Step(dt, 170, 1.0f);
        anim |= a->appear.Step(dt, 150, 1.0f);
        anim |= a->press.Step(dt, 700, 1.0f);
        anim |= a->active.Step(dt, 260, 1.0f);
        if (a->wins.empty() && a->launchUntil > now) anim = true;
        if (!a->alive && a->appear.t == 0 && a->appear.x <= 0.01f) {
            if (g_pressApp == a) g_pressApp = nullptr;
            if (g_dragApp == a) {
                g_dragApp = nullptr;
                g_dragOn = false;
            }
            if (g_hoverApp == a) g_hoverApp = nullptr;
            if (g_pvSuppress == a) g_pvSuppress = nullptr;
            if (g_pvApp == a) {
                g_pvOpen = false;
                g_pv.Snap(0);
                DropThumbs();
                g_pvApp = nullptr;
                g_pvWins.clear();
                g_pvTitles.clear();
            }
            delete a->icon;
            delete a;
            g_apps.erase(g_apps.begin() + i);
            anim = true;
            continue;
        }
        i++;
    }
    return anim;
}

static bool StepTop(float dt) {
    bool anim = false;
    bool opening = g_th.t > g_th.x;
    anim |= g_th.Step(dt, opening ? 130.0f : 200.0f, 1.0f);
    anim |= g_tw.Step(dt, opening ? 150.0f : 200.0f, 1.0f);
    anim |= g_trayX.Step(dt, g_trayX.t > g_trayX.x ? 150.0f : 220.0f, 1.0f);
    g_volDisp.eps = 0.001f;
    anim |= g_volDisp.Step(dt, 500, 1.0f);
    for (int i = 0; i < Z_COUNT; i++) {
        anim |= Follow(g_hz[i], g_topHover == i ? 1.0f : 0.0f, dt, 14);
        anim |= Follow(g_pz[i], g_topPress == i ? 1.0f : 0.0f, dt, 26);
    }
    for (int i = 0; i < TRAY_MAX; i++) anim |= Follow(g_thz[i], g_topHover == Z_COUNT + i ? 1.0f : 0.0f, dt, 14);
    return anim;
}

static void UpdateDockSurface() {
    if (g_reveal.x <= 0.002f && g_reveal.t == 0 && g_ln.x <= 0.002f && !g_lnOpen && g_pv.x <= 0.002f && !g_pvOpen) {
        g_dock.Hide();
        return;
    }
    RenderDock();
    RECT mon = PrimaryMon();
    g_dock.Present((mon.left + mon.right) / 2 - g_dock.w / 2, mon.bottom - g_dock.h);
    UpdateThumbs();
}

static void UpdateTopSurface() {
    if (g_th.x <= 0.3f && g_th.t == 0) {
        g_top.Hide();
        return;
    }
    RenderTop();
    RECT mon = PrimaryMon();
    g_top.Present((mon.left + mon.right) / 2 - g_top.w / 2, mon.top);
}

// ======================================================================
// input
// ======================================================================
#define WM_APP_SETTINGS (WM_APP + 10)

static bool HitDock(int mx, int my, bool* start, App** app) {
    *start = false;
    *app = nullptr;
    if (!g_dock.w || g_reveal.x < 0.25f) return false;
    if (HitLauncher(mx, my) >= 0 || HitPreview(mx, my) >= 0) return false;
    float s = Scale();
    float lx = (mx - g_dock.w / 2.0f) / s;
    float d = (g_dock.h - my) / s;
    if (d < 0 || d > SlabH()) return false;
    float half = (g_iconSize + GAP) / 2;
    if (fabsf(lx - StartX()) <= half) {
        *start = true;
        return true;
    }
    for (App* a : g_apps)
        if (a->alive && fabsf(lx - a->pos.x) <= half) {
            *app = a;
            return true;
        }
    return false;
}

static int RunMenu(HWND owner, HMENU m, POINT pt, UINT align) {
    g_menuOpen = true;
    SetForegroundWindow(owner);
    int cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON | align, pt.x, pt.y, 0, owner, nullptr);
    PostMessageW(owner, WM_NULL, 0, 0);
    g_menuOpen = false;
    DestroyMenu(m);
    return cmd;
}

static void ShellMenu(HWND owner, POINT pt, UINT align) {
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING, 1, L"Task Manager");
    AppendMenuW(m, MF_STRING, 2, L"File Explorer");
    AppendMenuW(m, MF_STRING, 3, L"Settings");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 4, g_nativeTemp ? L"Back to Notch Dock" : L"Show system taskbar");
    switch (RunMenu(owner, m, pt, align)) {
    case 1: Run(L"taskmgr.exe"); break;
    case 2: Run(L"explorer.exe"); break;
    case 3: Run(L"ms-settings:"); break;
    case 4:
        g_nativeTemp = !g_nativeTemp;
        if (g_nativeTemp) ShowNative(false);
        else if (g_hideNative) {
            g_nativeHidden = false;
            HideNative();
        }
        break;
    }
}

static void AppMenu(HWND owner, App* a, POINT pt) {
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING | MF_GRAYED, 0, a->name.c_str());
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 1, L"New window");
    AppendMenuW(m, MF_STRING, 2, a->pinned ? L"Unpin" : L"Pin");
    if (!a->wins.empty())
        AppendMenuW(m, MF_STRING, 3, a->wins.size() > 1 ? L"Close all windows" : L"Close window");
    int cmd = RunMenu(owner, m, pt, TPM_BOTTOMALIGN | TPM_CENTERALIGN);
    if (cmd == 1) {
        LaunchApp(a);
    } else if (cmd == 2) {
        if (a->pinned) {
            g_pins.erase(std::remove(g_pins.begin(), g_pins.end(), a->launch), g_pins.end());
            a->pinned = false;
        } else {
            if (a->launch.empty()) a->launch = LaunchTarget(a);
            g_pins.push_back(a->launch);
            a->pinned = true;
        }
        SavePins();
        g_rebuildAt = GetTickCount64();
    } else if (cmd == 3) {
        for (HWND h : a->wins) PostMessageW(h, WM_SYSCOMMAND, SC_CLOSE, 0);
    }
}

// right click on an app in the Start menu
static void LauncherMenu(HWND owner, LApp* a, POINT pt) {
    bool pinned = LIsPinned(a->id);
    std::wstring launch = L"shell:AppsFolder\\" + a->id;
    bool onDock = false;
    for (auto& p : g_pins)
        if (IEq(p, launch)) onDock = true;
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING, 1, L"Open");
    AppendMenuW(m, MF_STRING, 2, pinned ? L"Unpin from Start" : L"Pin to Start");
    AppendMenuW(m, MF_STRING, 3, onDock ? L"Unpin from dock" : L"Pin to dock");
    int cmd = RunMenu(owner, m, pt, TPM_LEFTALIGN | TPM_TOPALIGN);
    if (cmd == 1) {
        LaunchLApp(a);
    } else if (cmd == 2) {
        if (pinned) g_lpins.erase(std::remove_if(g_lpins.begin(), g_lpins.end(), [&](auto& p) { return IEq(p, a->id); }), g_lpins.end());
        else g_lpins.push_back(a->id);
        SaveLPins();
        float keep = g_lnScrollT;
        FilterLauncher();
        g_lnScrollT = keep;
    } else if (cmd == 3) {
        if (onDock) g_pins.erase(std::remove_if(g_pins.begin(), g_pins.end(), [&](auto& p) { return IEq(p, launch); }), g_pins.end());
        else g_pins.push_back(launch);
        SavePins();
        g_rebuildAt = GetTickCount64();
    }
}

static void ApplySettings() {
    g_replaceStart = g_replaceStartSetting;
    UpdateKbHook();
    if (!g_replaceStart) CloseLauncher();
    else if (g_lapps.empty() && !g_lnScanning) StartLauncherScan();
    FreeIcons();
    for (App* a : g_apps) EnsureIcon(a);
    if (g_hideNative && !g_nativeTemp) HideNative();
    else if (!g_hideNative && g_nativeHidden) ShowNative(true);
    LayoutDock(false);
    SetTopTargets();
    g_dockDirty = g_topDirty = true;
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    bool isDock = hwnd == g_dock.hwnd;
    if (g_shellMsg && msg == g_shellMsg) {
        UINT code = (UINT)(wp & 0x7FFF);
        if (wp == 0x8006) {  // HSHELL_FLASH
            for (App* a : g_apps)
                for (HWND h : a->wins)
                    if (h == (HWND)lp && a->active.t < 0.5f) a->attention = true;
            g_dockDirty = true;
        }
        if (code == HSHELL_WINDOWCREATED || code == HSHELL_WINDOWDESTROYED || code == HSHELL_WINDOWACTIVATED ||
            code == HSHELL_REDRAW)
            g_rebuildAt = GetTickCount64() + 40;
        return 0;
    }
    switch (msg) {
    case WM_APP_SETTINGS:
        LoadSettings();
        ApplySettings();
        return 0;
    case WM_DISPLAYCHANGE:
    case WM_DPICHANGED:
        if (isDock) {
            float prev = g_scale;
            UpdateScale();
            if (fabsf(g_scale - prev) > 0.001f) {
                FreeIcons();
                for (App* a : g_apps) EnsureIcon(a);
                if (g_replaceStart) StartLauncherScan();
            }
            LayoutDock(false);
            SetTopTargets();
            g_dockDirty = g_topDirty = true;
        }
        return 0;
    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;
    case WM_ERASEBKGND:
        return 1;
    case WM_MOUSEMOVE: {
        bool& tracking = isDock ? g_trackDock : g_trackTop;
        if (!tracking) {
            TRACKMOUSEEVENT t = {sizeof(t), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&t);
            tracking = true;
        }
        int x = GET_X_LPARAM(lp), y = GET_Y_LPARAM(lp);
        if (isDock) {
            if (g_lnOpen) {
                if (g_lnScrollDrag) {
                    ScrollFromY(y);
                } else {
                    LLayout L = GetLLayout();
                    bool sbh = LMaxScroll(L) > 1.0f && L.scrollTrack.Contains((float)x, (float)y);
                    if (sbh != g_lnScrollHover) {
                        g_lnScrollHover = sbh;
                        g_dockDirty = true;
                    }
                    int h = HitLauncher(x, y);
                    if (h != g_lnHover) {
                        g_lnHover = h;
                        if (h >= 0) g_lnSel = -1;
                        g_dockDirty = true;
                    }
                    int bh = HitLauncherBtn(x, y);
                    if (bh != g_lnBtnHover) {
                        g_lnBtnHover = bh;
                        g_dockDirty = true;
                    }
                }
            }
            bool st;
            App* a;
            HitDock(x, y, &st, &a);
            if (a != g_hoverApp) {
                g_hoverApp = a;
                g_hoverSince = GetTickCount64();
                if (a != g_pvSuppress) g_pvSuppress = nullptr;
            }
            if (g_dragApp && (wp & MK_LBUTTON)) {
                if (!g_dragOn && fabsf((float)x - g_dragSx) > 6 * Scale()) {
                    g_dragOn = true;
                    g_pressApp = nullptr;  // not a click any more
                    for (App* ap : g_apps) ap->press.t = 0;
                    SetCapture(hwnd);
                    ClosePreview();
                }
                if (g_dragOn) DragMove((x - g_dock.w / 2.0f) / Scale());
            }
            int ph = HitPreview(x, y);
            if (ph != g_pvHover) {
                g_pvHover = ph;
                g_dockDirty = true;
            }
            int ch = HitPreviewClose(x, y);
            if (ch != g_pvCloseHover) {
                g_pvCloseHover = ch;
                g_dockDirty = true;
            }
        } else {
            if (g_volDrag) VolumeFromX(x);
            g_topHover = g_volDrag ? Z_SLIDER : HitTop(x, y);
        }
        return 0;
    }
    case WM_MOUSELEAVE:
        if (isDock) {
            g_trackDock = false;
            if (g_lnHover >= 0 || g_lnPress >= 0 || g_lnBtnHover > 0 || g_lnBtnPress > 0 || g_lnScrollHover || g_pvHover >= 0 || g_pvCloseHover >= 0) g_dockDirty = true;
            g_lnHover = g_lnPress = -1;
            g_lnBtnHover = g_lnBtnPress = 0;
            if (!g_lnScrollDrag) g_lnScrollHover = false;
            g_pvHover = g_pvPress = -1;
            g_pvCloseHover = g_pvClosePress = -1;
            g_hoverApp = nullptr;
            if (!g_dragOn) g_pressApp = nullptr;
            for (App* a : g_apps) a->press.t = 0;
            g_startPress.t = 0;
        } else {
            g_trackTop = false;
            if (!g_volDrag) g_topHover = g_topPress = -1;
        }
        return 0;
    case WM_LBUTTONDOWN: {
        int x = GET_X_LPARAM(lp), y = GET_Y_LPARAM(lp);
        if (isDock) {
            int pi = HitPreview(x, y), li = HitLauncher(x, y), ci = HitPreviewClose(x, y), lb = HitLauncherBtn(x, y);
            if (g_lnOpen && g_ln.x >= 0.6f && LMaxScroll(GetLLayout()) > 1.0f && GetLLayout().scrollTrack.Contains((float)x, (float)y)) {
                g_lnScrollDrag = true;
                SetCapture(hwnd);
                ScrollFromY(y);
            } else if (ci >= 0) {
                g_pvClosePress = ci;
                g_dockDirty = true;
            } else if (pi >= 0) {
                g_pvPress = pi;
                g_dockDirty = true;
            } else if (lb > 0) {
                g_lnBtnPress = lb;
                g_dockDirty = true;
            } else if (li >= 0) {
                g_lnPress = li;
                g_dockDirty = true;
            } else {
                // a click on the search line gives the launcher the keyboard
                if (g_lnOpen && GetLLayout().search.Contains((float)x, (float)y)) SetForegroundWindow(hwnd);
                bool st;
                App* a;
                HitDock(x, y, &st, &a);
                g_startDown = st;
                g_startPress.t = st ? 1.0f : 0.0f;
                g_pressApp = a;
                if (a) {
                    a->press.t = 1;
                    ClosePreview();
                    g_pvSuppress = a;
                    g_dragApp = a;
                    g_dragOn = false;
                    g_dragSx = (float)x;
                }
            }
        } else if (g_topState < 2) {
            OpenPanel();  // the time pill opens the panel on click
        } else {
            int z = HitTop(x, y);
            g_topPress = z;
            if (z == Z_SLIDER) {
                g_volDrag = true;
                SetCapture(hwnd);
                VolumeFromX(x);
            }
        }
        return 0;
    }
    case WM_LBUTTONUP: {
        int x = GET_X_LPARAM(lp), y = GET_Y_LPARAM(lp);
        if (isDock && !g_dragOn) g_dragApp = nullptr;
        if (isDock && g_lnScrollDrag) {
            g_lnScrollDrag = false;
            ReleaseCapture();
            g_dockDirty = true;
        } else if (isDock && g_dragOn) {
            DragEnd();
            g_pressApp = nullptr;
            for (App* ap : g_apps) ap->press.t = 0;
            ReleaseCapture();
        } else if (isDock && g_pvClosePress >= 0) {
            int c = HitPreviewClose(x, y), p = g_pvClosePress;
            g_pvClosePress = -1;
            g_dockDirty = true;
            if (c == p && c < (int)g_pvWins.size()) {
                PostMessageW(g_pvWins[c], WM_SYSCOMMAND, SC_CLOSE, 0);
                g_rebuildAt = GetTickCount64() + 150;
            }
        } else if (isDock && g_pvPress >= 0) {
            int h = HitPreview(x, y), p = g_pvPress;
            g_pvPress = -1;
            g_dockDirty = true;
            if (h == p && h < (int)g_pvWins.size()) {
                HWND w = g_pvWins[h];
                g_pvSuppress = g_pvApp;
                ClosePreview();
                ActivateWindow(w);
            }
        } else if (isDock && g_lnBtnPress > 0) {
            int b = HitLauncherBtn(x, y), p = g_lnBtnPress;
            g_lnBtnPress = 0;
            g_dockDirty = true;
            if (b == p) {
                if (b == 3) {
                    g_query.clear();
                    FilterLauncher();
                } else {
                    PowerAction(b == 1);
                }
            }
        } else if (isDock && g_lnPress >= 0) {
            int h = HitLauncher(x, y), p = g_lnPress;
            g_lnPress = -1;
            g_dockDirty = true;
            if (h == p && h < (int)g_lview.size()) LaunchLApp(g_lview[h]);
        } else if (isDock) {
            bool st;
            App* a;
            HitDock(x, y, &st, &a);
            bool wasStart = g_startDown || g_startPress.t > 0.5f;
            App* pressed = g_pressApp;
            g_startDown = false;
            g_startPress.t = 0;
            g_pressApp = nullptr;
            for (App* ap : g_apps) ap->press.t = 0;
            if (st && wasStart) {
                if (g_replaceStart) ToggleLauncher();
                else SendKeys({VK_LWIN});  // the system Start menu, with its own pins
            } else if (a && a == pressed) {
                ClickApp(a);
            }
        } else {
            int z = HitTop(x, y);
            int pressed = g_topPress;
            g_topPress = -1;
            if (g_volDrag) {
                g_volDrag = false;
                ReleaseCapture();
            } else if (z >= 0 && z == pressed) {
                if (z >= Z_COUNT) {
                    TrayClickAt(z - Z_COUNT, false);
                } else {
                    switch (z) {
                    case Z_WIFI: Run(L"ms-availablenetworks:"); break;
                    case Z_BT: Run(L"ms-settings:bluetooth"); break;
                    case Z_NOTIF: SendKeys({VK_LWIN, 'N'}); break;
                    case Z_GEAR: Run(L"ms-settings:"); break;
                    case Z_TRAY:
                        g_trayOpen = !g_trayOpen;
                        InterlockedExchange(&g_trayDirty, 1);
                        PullTray();
                        SetTopTargets();
                        break;
                    case Z_PREV: MediaCommand(0); break;
                    case Z_PLAY: MediaCommand(1); break;
                    case Z_NEXT: MediaCommand(2); break;
                    case Z_MUTE: ToggleMute(); break;
                    }
                }
                g_topDirty = true;
            }
        }
        return 0;
    }
    case WM_MBUTTONUP:
        if (isDock) {
            int x = GET_X_LPARAM(lp), y = GET_Y_LPARAM(lp);
            int pi = HitPreview(x, y);
            bool st;
            App* a;
            if (pi >= 0 && pi < (int)g_pvWins.size()) PostMessageW(g_pvWins[pi], WM_SYSCOMMAND, SC_CLOSE, 0);
            else if (HitDock(x, y, &st, &a) && a) LaunchApp(a);
        }
        return 0;
    case WM_RBUTTONUP: {
        POINT pt = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
        if (isDock && g_lnOpen) {
            int li = HitLauncher(pt.x, pt.y);
            if (li >= 0 && li < (int)g_lview.size()) {
                ClientToScreen(hwnd, &pt);
                LauncherMenu(hwnd, g_lview[li], pt);
                return 0;
            }
        }
        int z = isDock ? -1 : HitTop(pt.x, pt.y);
        bool st;
        App* a = nullptr;
        if (isDock) HitDock(pt.x, pt.y, &st, &a);
        ClientToScreen(hwnd, &pt);
        if (isDock) {
            ClosePreview();
            RECT mon = PrimaryMon();
            POINT mp = {pt.x, mon.bottom - (int)((SlabH() + 8) * Scale())};
            if (a) AppMenu(hwnd, a, mp);
            else if (st) ShellMenu(hwnd, mp, TPM_BOTTOMALIGN | TPM_LEFTALIGN);
        } else if (z >= Z_COUNT) {
            TrayClickAt(z - Z_COUNT, true);
        } else {
            ShellMenu(hwnd, pt, TPM_TOPALIGN | TPM_CENTERALIGN);
        }
        return 0;
    }
    case WM_APP_LSCAN_DONE:
        OnLauncherScanDone((std::vector<LApp*>*)lp);
        return 0;
    case WM_APP_LAUNCHER:
        ClosePreview();
        ToggleLauncher();
        return 0;
    case WM_ACTIVATE:
        if (isDock) {
            if (LOWORD(wp) != WA_INACTIVE) {
                g_lnFocused = true;
            } else if (g_lnOpen && !g_menuOpen && GetTickCount64() - g_lnOpenedAt > 180) {
                CloseLauncher();
            }
        }
        return 0;
    case WM_CHAR:
        if (isDock && g_lnOpen) {
            if (wp == 8) {
                if (!g_query.empty()) {
                    g_query.pop_back();
                    FilterLauncher();
                }
            } else if (wp == 127) {  // Ctrl+Backspace: delete previous word
                if (!g_query.empty()) {
                    while (!g_query.empty() && g_query.back() == L' ') g_query.pop_back();
                    while (!g_query.empty() && g_query.back() != L' ') g_query.pop_back();
                    FilterLauncher();
                }
            } else if (wp == 21) {  // Ctrl+U: clear query
                if (!g_query.empty()) {
                    g_query.clear();
                    FilterLauncher();
                }
            } else if (wp >= 32) {
                g_query.push_back((wchar_t)wp);
                FilterLauncher();
            }
        }
        return 0;
    case WM_KEYDOWN:
        if (isDock && g_lnOpen) {
            bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
            bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
            if (wp == VK_ESCAPE) {
                if (!g_query.empty()) {
                    g_query.clear();
                    FilterLauncher();
                } else {
                    CloseLauncher();
                }
            } else if (wp == VK_RETURN && !g_lview.empty()) {
                int idx = (g_lnSel >= 0 && g_lnSel < (int)g_lview.size()) ? g_lnSel : 0;
                LaunchLApp(g_lview[idx]);
            } else if (ctrl && wp == 'V') {
                PasteIntoSearch();
            } else if ((ctrl && wp == 'A') || wp == VK_DELETE) {
                if (!g_query.empty()) {
                    g_query.clear();
                    FilterLauncher();
                }
            } else if (wp == VK_LEFT || wp == VK_RIGHT || wp == VK_UP || wp == VK_DOWN || wp == VK_TAB ||
                       wp == VK_HOME || wp == VK_END || wp == VK_PRIOR || wp == VK_NEXT) {
                MoveLauncherSel(wp, shift);
            }
        }
        return 0;
    case WM_MOUSEWHEEL:
        if (isDock && g_lnOpen) {
            ScrollLauncher(GET_WHEEL_DELTA_WPARAM(wp));
            return 0;
        }
        if (!isDock && TopActive()) {
            if (!g_epv) ReadVolume(true);
            int d = GET_WHEEL_DELTA_WPARAM(wp);
            SetVolume(g_vol + (d > 0 ? 0.02f : -0.02f));
        }
        return 0;
    case WM_CAPTURECHANGED:
        if (!isDock) g_volDrag = false;
        else if (g_lnScrollDrag) {
            g_lnScrollDrag = false;
            g_dockDirty = true;
        } else if (g_dragOn) {
            DragEnd();
            g_pressApp = nullptr;
            for (App* ap : g_apps) ap->press.t = 0;
        }
        return 0;
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        if (isDock) PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// ======================================================================
// thread
// ======================================================================
static HANDLE g_thread = nullptr;
static HANDLE g_stopEvent = nullptr;
static ULONG_PTR g_gdipToken = 0;

static void CALLBACK ShellWinEventProc(HWINEVENTHOOK, DWORD event, HWND, LONG idObject, LONG, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW) return;
    if (event == EVENT_SYSTEM_FOREGROUND || event == EVENT_OBJECT_CLOAKED || event == EVENT_OBJECT_UNCLOAKED) {
        g_rebuildAt = GetTickCount64() + 40;
        if (g_dock.hwnd) PostMessageW(g_dock.hwnd, WM_NULL, 0, 0);
    }
}

static DWORD WINAPI DockThread(LPVOID) {
    // Wait until Shell_TrayWnd exists (at sign-in / Explorer restart), cancellable via g_stopEvent.
    // Run only in the primary explorer.exe that owns Shell_TrayWnd (skip separate folder processes).
    HWND trayWnd = nullptr;
    while (WaitForSingleObject(g_stopEvent, 0) != WAIT_OBJECT_0) {
        trayWnd = FindWindowW(L"Shell_TrayWnd", nullptr);
        if (trayWnd) break;
        WaitForSingleObject(g_stopEvent, 100);
    }
    if (!trayWnd || WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) return 0;
    DWORD trayPid = 0;
    GetWindowThreadProcessId(trayWnd, &trayPid);
    wchar_t selfExe[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, selfExe, MAX_PATH);
    if (!_wcsicmp(PathFindFileNameW(selfExe), L"explorer.exe") && trayPid != GetCurrentProcessId()) return 0;

    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    Gdiplus::GdiplusStartupInput gsi;
    Gdiplus::GdiplusStartup(&g_gdipToken, &gsi, nullptr);
    UpdateScale();
    InitFonts();
    QueryPerformanceFrequency(&g_qpcFreq);

    HINSTANCE inst = ModModule();
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = L"NotchDockWnd";
    bool regDock = RegisterClassW(&wc) != 0;
    wc.lpszClassName = L"NotchTopWnd";
    bool regTop = regDock && (RegisterClassW(&wc) != 0);
    if (regDock && regTop) {
        DWORD ex = WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;
        g_dock.hwnd = CreateWindowExW(ex, L"NotchDockWnd", L"", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr, inst, nullptr);
        g_top.hwnd = CreateWindowExW(ex, L"NotchTopWnd", L"", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr, inst, nullptr);
    }

    if (g_dock.hwnd && g_top.hwnd) {
        g_kbDockHwnd.store(g_dock.hwnd, std::memory_order_relaxed);
        g_shellMsg = RegisterWindowMessageW(L"SHELLHOOK");
        RegisterShellHookWindow(g_dock.hwnd);
        HWINEVENTHOOK evFg = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                                             ShellWinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        HWINEVENTHOOK evCloak = SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr,
                                                ShellWinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        StartMedia();
        StartTray(g_dock.hwnd);
        g_replaceStart = g_replaceStartSetting;
        UpdateKbHook();
        LoadPins();
        if (g_replaceStart) StartLauncherScan();
        if (g_hideNative) HideNative();
        else if (Wh_GetIntValue(UserKey(L"abOwned").c_str(), 0) != 0) ShowNative(true);
        RebuildApps(true);
        UpdateActive();
        g_reveal.Snap(0);
        SetTopTargets();
        g_tw.Snap(g_tw.t);
        g_trayX.Snap(0);
        g_th.Snap(0);

        LARGE_INTEGER last;
        QueryPerformanceCounter(&last);
        bool quit = false;
        while (!quit && WaitForSingleObject(g_stopEvent, 0) != WAIT_OBJECT_0) {
            MSG m;
            while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
                if (m.message == WM_QUIT) {
                    quit = true;
                    break;
                }
                TranslateMessage(&m);
                DispatchMessageW(&m);
            }
            if (quit || WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) break;
            LARGE_INTEGER q;
            QueryPerformanceCounter(&q);
            float dt = (float)((double)(q.QuadPart - last.QuadPart) / (double)g_qpcFreq.QuadPart);
            last = q;
            if (dt > 1.0f / 30) dt = 1.0f / 30;
            if (dt < 0) dt = 0;

            Poll(GetTickCount64());
            bool ad = StepDock(dt);
            bool at = StepTop(dt);
            if (ad || g_dockDirty) {
                g_dockDirty = false;
                UpdateDockSurface();
            }
            if (at || g_topDirty) {
                g_topDirty = false;
                UpdateTopSurface();
            }
            if (ad || at) {
                if (FAILED(DwmFlush())) WaitForSingleObject(g_stopEvent, 7);
            } else {
                bool activeUi = g_lnOpen || g_pvOpen || g_topState > 0 || g_dockWant;
                DWORD waitMs = activeUi ? 50 : 150;
                DWORD w = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, waitMs, QS_ALLINPUT);
                if (w == WAIT_OBJECT_0) break;
            }
        }
        if (evFg) UnhookWinEvent(evFg);
        if (evCloak) UnhookWinEvent(evCloak);
        DeregisterShellHookWindow(g_dock.hwnd);
        StopTray();
        StopMedia();
    }
    DropThumbs();
    FreeTrayView();
    g_replaceStart = false;
    g_kbDockHwnd.store(nullptr, std::memory_order_relaxed);
    UpdateKbHook();
    FreeLauncherApps();

    if (g_nativeHidden || g_nativeTemp) ShowNative(true);
    if (g_top.hwnd) DestroyWindow(g_top.hwnd);
    if (g_dock.hwnd && IsWindow(g_dock.hwnd)) DestroyWindow(g_dock.hwnd);
    g_dock.Free();
    g_top.Free();
    g_dock.hwnd = g_top.hwnd = nullptr;
    for (App* a : g_apps) {
        delete a->icon;
        delete a;
    }
    g_apps.clear();
    g_identCache.clear();
    ReleaseVolume();
    if (g_wlan) {
        WlanCloseHandle(g_wlan, nullptr);
        g_wlan = nullptr;
    }
    FreeFonts();
    if (regDock) UnregisterClassW(L"NotchDockWnd", inst);
    if (regTop) UnregisterClassW(L"NotchTopWnd", inst);
    Gdiplus::GdiplusShutdown(g_gdipToken);
    CoUninitialize();
    return 0;
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) return FALSE;
    g_thread = CreateThread(nullptr, 0, DockThread, nullptr, 0, nullptr);
    if (!g_thread) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    if (g_dock.hwnd) PostMessageW(g_dock.hwnd, WM_APP_SETTINGS, 0, 0);
}

void Wh_ModUninit() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_dock.hwnd) PostMessageW(g_dock.hwnd, WM_CLOSE, 0, 0);
    if (g_thread) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}
