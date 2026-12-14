// ==WindhawkMod==
// @id              macos-traffic-lights
// @name            MacOS Traffic Lights
// @description     Replaces the minimize, maximize and close buttons with macOS-style traffic lights. Works with Win32, system and Electron/Chromium apps, with configurable size, spacing and position.
// @version         1.0.0
// @author          EdsonATB
// @github          https://github.com/EdsonATB
// @homepage        https://github.com/EdsonATB/windhawk-macos-traffic-lights
// @include         *
// @exclude         dwm.exe
// @exclude         csrss.exe
// @exclude         winlogon.exe
// @exclude         LogonUI.exe
// @exclude         lsass.exe
// @exclude         services.exe
// @exclude         svchost.exe
// @exclude         sihost.exe
// @exclude         fontdrvhost.exe
// @exclude         SearchHost.exe
// @exclude         StartMenuExperienceHost.exe
// @exclude         ShellExperienceHost.exe
// @exclude         TextInputHost.exe
// @exclude         ApplicationFrameHost.exe
// @exclude         SystemSettings.exe
// @exclude         chrome.exe
// @exclude         msedge.exe
// @exclude         msedgewebview2.exe
// @exclude         firefox.exe
// @exclude         brave.exe
// @exclude         opera.exe
// @exclude         vivaldi.exe
// @exclude         ms-teams.exe
// @exclude         steam.exe
// @exclude         steamwebhelper.exe
// @exclude         *\steamapps\*
// @exclude         *\SteamLibrary\*
// @exclude         *\Epic Games\*
// @exclude         *\XboxGames\*
// @exclude         *\Riot Games\*
// @exclude         *\Battle.net\*
// @exclude         *\Ubisoft Game Launcher\*
// @exclude         *\GOG Games\*
// @exclude         *\GOG Galaxy\Games\*
// @exclude         *\EA Games\*
// @exclude         *\Origin Games\*
// @exclude         *\Rockstar Games\*
// @exclude         *\Games\*
// @exclude         *\EasyAntiCheat\*
// @exclude         *\BattlEye\*
// @exclude         EasyAntiCheat.exe
// @exclude         EasyAntiCheat_EOS.exe
// @exclude         BEService.exe
// @exclude         vgc.exe
// @exclude         EAAntiCheat.GameService.exe
// @exclude         WINWORD.EXE
// @exclude         EXCEL.EXE
// @exclude         POWERPNT.EXE
// @exclude         OUTLOOK.EXE
// @exclude         ONENOTE.EXE
// @exclude         devenv.exe
// @compilerOptions -lgdiplus -ldwmapi -lcomctl32 -lgdi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# MacOS Traffic Lights

Replaces the minimize, maximize and close buttons with macOS-style traffic lights
(red, yellow, green), placed on the right side of the title bar.

## How it works

- **Regular windows** (Win32 apps, File Explorer, Task Manager, ...): the mod removes
  the system caption buttons and draws the dots in a small transparent window on top of
  the title bar, so it works over Mica, tabs and other backgrounds.
- **Electron/Chromium apps** (Discord, Claude, ...): these draw their own buttons, so the
  mod hides them with a patch in the title bar color (sampled from the screen) and draws
  the dots on top.
- Windows that only have a close button (many dialogs) get a single red dot.
- The title bar height is measured automatically so the dots are vertically centered.

## Notes and limitations

- Cover mode works best with a solid-color title bar. Gradients or transparency can make
  the patch visible.
- Cover mode is experimental. It works in the Claude desktop app, but in some Electron
  apps (Discord, for example) the native buttons may still show through the dots.
  Reports are welcome.
- Browsers, Office, Teams, UWP apps (Settings, ...) and games are excluded by default:
  they draw their own title bars in ways that cannot be covered cleanly, or run anti-cheat.
  Add or remove programs in the Advanced tab of the mod.
- Snap Layouts (hovering the maximize button) is not available.
- Programs running as administrator are only affected if Windhawk runs as administrator.

## Settings

Dot size, spacing, margins, the size of the cover patch, and a list of programs that
should always use cover mode (optionally with their title bar height, e.g.
`claude.exe=44`).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- dotSize: 14
  $name: Dot diameter
  $description: In pixels at 100% scaling (macOS uses 12-14).
- dotSpacing: 24
  $name: Spacing between dot centers
  $description: In pixels at 100% scaling.
- topOffset: 22
  $name: Distance from window top to dot centers
  $description: In pixels at 100% scaling. Increase to move the dots down.
- rightMargin: 18
  $name: Distance from the right edge
  $description: In pixels at 100% scaling.
- coverWidth: 140
  $name: Cover width (Electron/Chromium apps)
  $description: Width of the patch that hides the app's own caption buttons. Windows 11 buttons are 3 x 46 = 138 px at 100% scaling.
- coverHeight: 32
  $name: Cover height (Electron/Chromium apps)
  $description: Height of that patch in pixels at 100% scaling.
- topOffsetStandard: 16
  $name: Dot center for windows with a standard title bar
  $description: Used when the app keeps the system title bar (its content starts below the bar), e.g. Windhawk. 16 centers the dots in a 32 px bar.
- forceCover: Discord.exe;claude.exe=44
  $name: Always use cover mode for these programs
  $description: Semicolon-separated executable names, each optionally followed by =height (the title bar height in pixels at 100% scaling), e.g. Discord.exe;claude.exe=44. For apps that draw their own caption buttons and are not detected automatically, or whose bar height is not measured correctly.
*/
// ==/WindhawkModSettings==

// How it works:
//  1. For each regular top-level window of the process (caption + system menu),
//     WS_SYSMENU is removed. DWM then stops drawing the native caption buttons
//     (XAML/WinUI apps and File Explorer only reserve the space for them).
//  2. A layered overlay window (per-pixel alpha) is placed at the right end of the
//     title bar and draws only the dots, so it works over Mica, Explorer tabs, etc.
//     without having to match any colors.
//  3. A subclass keeps WS_SYSMENU removed and makes Alt+F4 keep working (Windows
//     ignores Alt+F4 on windows without WS_SYSMENU).
//
// Cover mode (automatic): windows of class Chrome_WidgetWin_* (Electron, Chromium)
// draw their own buttons, so removing WS_SYSMENU does not help. For those the mod
// leaves the window styles alone: it places an opaque patch over the buttons, in the
// title bar color (sampled from the screen), and draws the dots on top. This works
// well with solid-color title bars; with gradients or transparency the patch may be
// visible.
//
// When the mod is disabled, WS_SYSMENU is restored on the windows.
// The mod targets every process (@include *) except those in the @exclude list:
// browsers (themed tab strip), Teams and Office draw their own buttons in ways that
// cannot be covered cleanly. If an app misbehaves, add it to the exclusion list in
// the mod's Advanced tab (or as an @exclude line here).
// Games with anti-cheat: exclude them too, to avoid any risk of bans.

#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <commctrl.h>
#include <windhawk_utils.h>
#include <algorithm>
using std::min;
using std::max;
#include <gdiplus.h>
#include <map>
#include <string>

using namespace Gdiplus;

#ifndef DWMWA_CAPTION_BUTTON_BOUNDS
#define DWMWA_CAPTION_BUTTON_BOUNDS 5
#endif

static const wchar_t* kClass = L"WH_MacLightsRight";

struct Info {
    HWND target = nullptr;
    HWND overlay = nullptr;
    LONG ver = -1;  // settings version already rendered
    bool canMin = true;
    bool canMax = true;
    bool cover = false;       // cover mode (Electron/Chromium)
    int count = 3;            // dots drawn (1 on windows that only have a close button)
    int centerDip = 22;       // dot center height, in DIPs from the window top
    int barDip = 0;           // measured title bar height (DIP); 0 = unknown
    int forcedBarDip = 0;     // height forced by the settings (forceCover "name=height")
    unsigned measureTick = 0;
    bool zoomed = false;
    bool colorValid = false;  // title bar color already sampled?
    COLORREF color = 0;
    unsigned sampleTick = 0;
    bool stripped = false;     // we removed WS_SYSMENU and installed the subclass on this window
    int checks = 0;            // "are the native buttons gone?" checks already done
    unsigned lastCheck = 0;
    bool hover = false;
    bool track = false;
    bool active = false;
    bool dirty = true;
    int w = 0, h = 0;
    int x = 0, y = 0;
    UINT dpi = 0;
};

static std::map<HWND, Info*> g_info;
static HANDLE g_thread = nullptr;
static DWORD g_threadId = 0;
static ULONG_PTR g_gdipToken = 0;
static unsigned g_tick = 0;
static UINT_PTR g_timer = 0;
static bool g_fast = false;
static bool g_gdipStarted = false;
static bool g_classRegistered = false;

static bool IsDark() {
    DWORD v = 1, sz = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz);
    return v == 0;
}

// Geometry (in DIPs, i.e. px at 100% scaling). Configurable in the mod settings.
static int g_dotSize = 14;
static int g_dotSpacing = 24;
static int g_topOffset = 22;
static int g_rightMargin = 18;
static int g_coverW = 140;
static int g_coverH = 32;
static int g_topOffsetStd = 16;
static std::wstring g_forceCover;
static SRWLOCK g_lock = SRWLOCK_INIT;
static LONG g_settingsVersion = 0;
static const int kPadH = 6;  // horizontal padding of the overlay around the dots
static const int kPadV = 4;  // vertical padding of the overlay around the dots

static void LoadSettings() {
    g_dotSize = max(8, min(32, Wh_GetIntSetting(L"dotSize")));
    g_dotSpacing = max(g_dotSize + 4, min(60, Wh_GetIntSetting(L"dotSpacing")));
    g_topOffset = max(8, min(80, Wh_GetIntSetting(L"topOffset")));
    g_rightMargin = max(0, min(120, Wh_GetIntSetting(L"rightMargin")));
    g_coverW = max(60, min(300, Wh_GetIntSetting(L"coverWidth")));
    g_coverH = max(20, min(80, Wh_GetIntSetting(L"coverHeight")));
    g_topOffsetStd = max(8, min(80, Wh_GetIntSetting(L"topOffsetStandard")));

    PCWSTR fc = Wh_GetStringSetting(L"forceCover");
    AcquireSRWLockExclusive(&g_lock);
    g_forceCover = fc ? fc : L"";
    ReleaseSRWLockExclusive(&g_lock);
    Wh_FreeStringSetting(fc);

    InterlockedIncrement(&g_settingsVersion);
}

static int OverlayW(int n = 3) { return 2 * kPadH + g_dotSize + (n - 1) * g_dotSpacing; }
static int OverlayH() { return 2 * kPadV + g_dotSize; }

// X center of dot i inside the overlay (in already-scaled px).
// Normal mode: the overlay is just the size of the dot group. Cover mode: the overlay is
// the size of the app's button area, with the group right-aligned.
static float DotCX(const Info* in, int i, float s) {
    if (in->cover)
        return (g_coverW - g_rightMargin - g_dotSize / 2.f - (in->count - 1 - i) * g_dotSpacing) *
               s;
    return (kPadH + g_dotSize / 2.f + i * g_dotSpacing) * s;
}

static float DotCY(const Info* in, float s) {
    if (!in->cover) return in->h / 2.f;
    float r = g_dotSize / 2.f * s;
    return max(r + 1, min(in->centerDip * s, in->h - r - 1));
}

static int HitDot(const Info* in, int x, int y, float s) {
    float rad = (g_dotSize / 2.f + 4) * s;
    for (int i = 0; i < in->count; i++) {
        float dx = x - DotCX(in, i, s), dy = y - DotCY(in, s);
        if (dx * dx + dy * dy <= rad * rad) return i;
    }
    return -1;
}

// Electron and Chromium use the Chrome_WidgetWin_* class on their main windows.
static bool IsChromiumWindow(HWND h) {
    wchar_t cls[64];
    if (!GetClassNameW(h, cls, 64)) return false;
    return wcsncmp(cls, L"Chrome_WidgetWin_", 17) == 0;
}

// Is the current process in the "forceCover" settings list?
static bool ForceCoverProcess(int* heightDip) {
    *heightDip = 0;
    wchar_t path[MAX_PATH];
    if (!GetModuleFileNameW(nullptr, path, MAX_PATH)) return false;
    const wchar_t* name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;

    AcquireSRWLockShared(&g_lock);
    std::wstring list = g_forceCover;
    ReleaseSRWLockShared(&g_lock);

    size_t pos = 0;
    while (pos <= list.size()) {
        size_t end = list.find(L';', pos);
        if (end == std::wstring::npos) end = list.size();
        std::wstring item = list.substr(pos, end - pos);
        while (!item.empty() && item.front() == L' ') item.erase(0, 1);
        while (!item.empty() && item.back() == L' ') item.pop_back();
        int h = 0;
        size_t eq = item.find(L'=');
        if (eq != std::wstring::npos) {
            h = _wtoi(item.c_str() + eq + 1);
            item.erase(eq);
            while (!item.empty() && item.back() == L' ') item.pop_back();
        }
        if (!item.empty() && _wcsicmp(item.c_str(), name) == 0) {
            *heightDip = max(0, min(80, h));
            return true;
        }
        pos = end + 1;
    }
    return false;
}

static bool Eligible(HWND h) {
    DWORD pid;
    GetWindowThreadProcessId(h, &pid);
    if (pid != GetCurrentProcessId()) return false;
    if (!IsWindowVisible(h)) return false;
    DWORD s = (DWORD)GetWindowLongW(h, GWL_STYLE);
    DWORD ex = (DWORD)GetWindowLongW(h, GWL_EXSTYLE);
    if (ex & WS_EX_TOOLWINDOW) return false;
    // Chromium windows: there may be no WS_CAPTION/WS_SYSMENU (title bar drawn by the app).
    // Requiring min/max filters out menus, tooltips and popups, which use the same class.
    if (IsChromiumWindow(h)) return (s & (WS_MINIMIZEBOX | WS_MAXIMIZEBOX)) != 0;
    const DWORD need = WS_CAPTION | WS_SYSMENU;
    if ((s & need) != need) return false;
    return true;
}

// ---------------------------------------------------------------- subclass

static LRESULT CALLBACK SubProc(HWND h, UINT m, WPARAM wp, LPARAM lp, DWORD_PTR) {
    switch (m) {
        case WM_STYLECHANGING:
            if (wp == GWL_STYLE) {
                STYLESTRUCT* ss = (STYLESTRUCT*)lp;
                ss->styleNew &= ~WS_SYSMENU;
                return 0;
            }
            break;
        case WM_SYSKEYDOWN:
            if (wp == VK_F4 && (lp & (1 << 29))) {
                PostMessageW(h, WM_CLOSE, 0, 0);
                return 0;
            }
            break;
    }
    return DefSubclassProc(h, m, wp, lp);
}

// ---------------------------------------------------------------- overlay

static void Render(Info* in) {
    int w = in->w, h = in->h;
    if (w <= 0 || h <= 0 || !in->overlay) return;

    HDC scr = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(scr);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(scr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp) {
        DeleteDC(mem);
        ReleaseDC(nullptr, scr);
        return;
    }
    HGDIOBJ old = SelectObject(mem, bmp);

    {
        Bitmap bm(w, h, w * 4, PixelFormat32bppPARGB, (BYTE*)bits);
        Graphics g(&bm);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        float s = in->dpi / 96.f;
        bool dark = IsDark();
        if (in->cover) {
            // Cover mode: opaque rectangle in the title bar color, hiding the app's own buttons.
            COLORREF c = in->colorValid ? in->color : (dark ? RGB(31, 31, 31) : RGB(243, 243, 243));
            g.Clear(Color(0, 0, 0, 0));
            SolidBrush bg(Color(255, GetRValue(c), GetGValue(c), GetBValue(c)));
            if (in->zoomed) {
                g.FillRectangle(&bg, 0, 0, w, h);
            } else {
                // Rounded top-right corner, like the window's.
                float rad = 8 * s;
                GraphicsPath path;
                path.AddLine(0.f, 0.f, w - rad, 0.f);
                path.AddArc(w - 2 * rad, 0.f, 2 * rad, 2 * rad, 270.f, 90.f);
                path.AddLine((REAL)w, rad, (REAL)w, (REAL)h);
                path.AddLine((REAL)w, (REAL)h, 0.f, (REAL)h);
                path.CloseFigure();
                g.FillPath(&bg, &path);
            }
        } else {
            // Alpha 1/255: invisible, but lets the area receive the mouse (group hover).
            g.Clear(Color(1, 0, 0, 0));
        }
        Color cols[3] = {Color(255, 255, 95, 87), Color(255, 254, 188, 46),
                         Color(255, 40, 200, 64)};
        Color inactive = dark ? Color(255, 90, 90, 90) : Color(255, 190, 190, 190);
        bool colored = in->active || in->hover;

        for (int i = 0; i < in->count; i++) {
            float cx = DotCX(in, i, s), cy = DotCY(in, s), r = g_dotSize / 2.f * s;
            bool enabled = (i == 0) || (i == 1 && in->canMin) || (i == 2 && in->canMax);
            SolidBrush b((colored && enabled) ? cols[i] : inactive);
            g.FillEllipse(&b, cx - r, cy - r, 2 * r, 2 * r);
            if (in->hover && enabled) {
                Pen p(Color(255, 70, 20, 10), 0.11f * g_dotSize * s);
                float k = g_dotSize * 0.22f * s;
                if (i == 0) {
                    g.DrawLine(&p, cx - k, cy - k, cx + k, cy + k);
                    g.DrawLine(&p, cx - k, cy + k, cx + k, cy - k);
                } else if (i == 1) {
                    g.DrawLine(&p, cx - k, cy, cx + k, cy);
                } else {
                    g.DrawLine(&p, cx - k, cy, cx + k, cy);
                    g.DrawLine(&p, cx, cy - k, cx, cy + k);
                }
            }
        }
    }

    POINT src = {0, 0};
    SIZE sz = {w, h};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(in->overlay, scr, nullptr, &sz, mem, &src, 0, &bf, ULW_ALPHA);

    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
    ReleaseDC(nullptr, scr);
    in->dirty = false;
}

static LRESULT CALLBACK OvProc(HWND h, UINT m, WPARAM wp, LPARAM lp) {
    Info* in = (Info*)GetWindowLongPtrW(h, GWLP_USERDATA);
    switch (m) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE:
            if (in) {
                if (!in->track) {
                    TRACKMOUSEEVENT t = {sizeof(t), TME_LEAVE, h, 0};
                    TrackMouseEvent(&t);
                    in->track = true;
                }
                bool over = true;
                if (in->cover) {
                    // The cover is larger than the group: only count hover over the dots.
                    float s = in->dpi / 96.f, rad = (g_dotSize / 2.f + 4) * s;
                    float mx = (float)(short)LOWORD(lp);
                    over = mx >= DotCX(in, 0, s) - rad &&
                           mx <= DotCX(in, in->count - 1, s) + rad;
                }
                if (over != in->hover) {
                    in->hover = over;
                    Render(in);
                }
            }
            return 0;
        case WM_MOUSELEAVE:
            if (in) {
                in->track = false;
                in->hover = false;
                Render(in);
            }
            return 0;
        case WM_LBUTTONDOWN:
            if (in) SetForegroundWindow(in->target);
            return 0;
        case WM_LBUTTONUP:
            if (in) {
                float s = in->dpi / 96.f;
                int i = HitDot(in, (short)LOWORD(lp), (short)HIWORD(lp), s);
                HWND t = in->target;
                if (i == 0)
                    PostMessageW(t, WM_CLOSE, 0, 0);
                else if (i == 1 && in->canMin)
                    ShowWindowAsync(t, SW_MINIMIZE);
                else if (i == 2 && in->canMax)
                    ShowWindowAsync(t, IsZoomed(t) ? SW_RESTORE : SW_MAXIMIZE);
            }
            return 0;
        case WM_NCDESTROY:
            SetWindowLongPtrW(h, GWLP_USERDATA, 0);
            break;
    }
    return DefWindowProcW(h, m, wp, lp);
}

// ---------------------------------------------------------------- attach/detach

// GDI+ and the overlay class are only created when there is a window to decorate,
// so processes that never have one are not burdened.
static bool EnsureInit() {
    if (!g_gdipStarted) {
        GdiplusStartupInput gin;
        if (GdiplusStartup(&g_gdipToken, &gin, nullptr) != Ok) return false;
        g_gdipStarted = true;
    }
    if (!g_classRegistered) {
        WNDCLASSW wc = {};
        wc.lpfnWndProc = OvProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = kClass;
        if (!RegisterClassW(&wc)) return false;
        g_classRegistered = true;
    }
    return true;
}

static void Attach(HWND h) {
    if (!EnsureInit()) return;
    Info* in = new Info();
    in->target = h;

    in->overlay = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kClass, L"",
                                  WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                                  GetModuleHandleW(nullptr), nullptr);
    if (!in->overlay) {
        delete in;
        return;
    }
    SetWindowLongPtrW(in->overlay, GWLP_USERDATA, (LONG_PTR)in);

    int forcedH = 0;
    bool forced = ForceCoverProcess(&forcedH);
    in->cover = IsChromiumWindow(h) || forced;
    in->forcedBarDip = forcedH;
    in->lastCheck = g_tick;
    {
        wchar_t cls[64] = L"";
        GetClassNameW(h, cls, 64);
        Wh_Log(L"Attach %p class=%s cover=%d", h, cls, (int)in->cover);
    }
    if (!in->cover) {
        in->stripped = true;
        // Regular window: remove WS_SYSMENU so DWM stops drawing the native buttons.
        WindhawkUtils::SetWindowSubclassFromAnyThread(h, SubProc, 0);
        LONG_PTR style = GetWindowLongPtrW(h, GWL_STYLE);
        SetWindowLongPtrW(h, GWL_STYLE, style & ~(LONG_PTR)WS_SYSMENU);
        SetWindowPos(h, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED |
                         SWP_ASYNCWINDOWPOS);
    }

    g_info[h] = in;
}

static void Detach(Info* in, bool restore) {
    HWND t = in->target;
    if (restore && in->stripped && IsWindow(t)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(t, SubProc);
        LONG_PTR style = GetWindowLongPtrW(t, GWL_STYLE);
        SetWindowLongPtrW(t, GWL_STYLE, style | WS_SYSMENU);
        SetWindowPos(t, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED |
                         SWP_ASYNCWINDOWPOS);
    }
    if (in->overlay) DestroyWindow(in->overlay);
    delete in;
}

// After removing WS_SYSMENU the native buttons should be gone. Some apps draw their own
// buttons and keep showing them. This check looks at the minimize/maximize button region
// (to the left of the dot group): on a clean bar the pixels are nearly identical; if there
// are glyphs, several pixels stand out.
static bool NativeButtonsVisible(const RECT& ext, float s) {
    HDC scr = GetDC(nullptr);
    if (!scr) return false;
    int x0 = ext.right - (int)(136 * s), x1 = ext.right - (int)(96 * s);
    int y0 = ext.top + (int)(6 * s), y1 = ext.top + (int)(26 * s);
    int step = max(1, (int)(2 * s));
    COLORREF ref = GetPixel(scr, x0, y0);
    int diffs = 0;
    if (ref != CLR_INVALID) {
        // 1 px step vertically: the minimize button's "-" glyph is 1 px thick.
        for (int y = y0; y <= y1; y += 1) {
            for (int x = x0; x <= x1; x += step) {
                COLORREF c = GetPixel(scr, x, y);
                if (c == CLR_INVALID) continue;
                int d = abs((int)GetRValue(c) - (int)GetRValue(ref)) +
                        abs((int)GetGValue(c) - (int)GetGValue(ref)) +
                        abs((int)GetBValue(c) - (int)GetBValue(ref));
                if (d > 40) diffs++;
            }
        }
    }
    ReleaseDC(nullptr, scr);
    return diffs >= 3;
}

// "Standard" bar: the client area starts below the system title bar (e.g. classic Win32
// apps). In apps that extend their content into the bar (Explorer, Task Manager, WinUI,
// Electron) the client area starts at the top of the window.
static bool HasStandardCaption(HWND t, const RECT& ext, float s) {
    POINT p = {0, 0};
    if (!ClientToScreen(t, &p)) return false;
    return (p.y - ext.top) >= (int)(24 * s);
}

// Does the screen point really belong to the target window (and not to another window
// above it)? Allows sampling pixels without requiring the window to be in the foreground.
static bool PointIsTarget(HWND t, int x, int y) {
    POINT p = {x, y};
    HWND w = WindowFromPoint(p);
    return w && GetAncestor(w, GA_ROOT) == t;
}

// Copies the title bar color from the screen: a pixel just left of the covered area, near
// the top (away from icons, which are usually centered in the bar).
static void SampleColor(Info* in, const RECT& ext, float s) {
    in->sampleTick = g_tick;
    HDC scr = GetDC(nullptr);
    if (!scr) return;
    int px = ext.right - (int)(g_coverW * s) - (int)(6 * s);
    int py = ext.top + (int)(4 * s);
    if (!PointIsTarget(in->target, px, py)) {
        ReleaseDC(nullptr, scr);
        return;
    }
    COLORREF c = GetPixel(scr, px, py);
    ReleaseDC(nullptr, scr);
    if (c == CLR_INVALID) return;
    if (!in->colorValid || c != in->color) {
        in->color = c;
        in->colorValid = true;
        in->dirty = true;
    }
}

// Measures the real title bar height (in DIPs) by looking at the screen: walks down a few
// columns left of the button area until the color changes persistently (start of content).
// Icons in the bar only produce smaller values, so the largest value found wins.
// Returns 0 if it cannot measure (e.g. bar and content have the same color).
static int MeasureBarDip(const Info* in, const RECT& ext, float s) {
    HDC scr = GetDC(nullptr);
    if (!scr) return 0;
    COLORREF ref = in->color;
    const int offs[3] = {14, 44, 90};
    int best = 0;
    for (int k = 0; k < 3; k++) {
        int x = ext.right - (int)((g_coverW + offs[k]) * s);
        if (x < ext.left + (int)(10 * s)) continue;
        if (!PointIsTarget(in->target, x, ext.top + (int)(5 * s))) continue;
        int run = 0, start = 0, found = 0;
        for (int dy = (int)(3 * s); dy <= (int)(64 * s); dy++) {
            COLORREF c = GetPixel(scr, x, ext.top + dy);
            if (c == CLR_INVALID) break;
            int d = abs((int)GetRValue(c) - (int)GetRValue(ref)) +
                    abs((int)GetGValue(c) - (int)GetGValue(ref)) +
                    abs((int)GetBValue(c) - (int)GetBValue(ref));
            if (d > 14) {
                if (run == 0) start = dy;
                if (++run >= 3) {
                    found = start;
                    break;
                }
            } else {
                run = 0;
            }
        }
        if (found >= (int)(20 * s)) best = max(best, found);
    }
    ReleaseDC(nullptr, scr);
    return best > 0 ? (int)(best / s + 0.5f) : 0;
}

static void Sync(Info* in) {
    HWND t = in->target, ov = in->overlay;

    DWORD style = (DWORD)GetWindowLongW(t, GWL_STYLE);
    bool hasCaption = (style & WS_CAPTION) == WS_CAPTION;
    bool canMin = (style & WS_MINIMIZEBOX) != 0;
    bool canMax = (style & WS_MAXIMIZEBOX) != 0;
    int count = (canMin || canMax) ? 3 : 1;
    if (canMin != in->canMin || canMax != in->canMax || count != in->count) {
        in->canMin = canMin;
        in->canMax = canMax;
        in->count = count;
        in->dirty = true;
    }

    BOOL cloaked = FALSE;
    DwmGetWindowAttribute(t, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    // No caption (e.g. fullscreen): there is no bar to decorate. In cover mode the window
    // may not even have WS_CAPTION; there, fullscreen is detected by size, further below.
    if ((!in->cover && !hasCaption) || !IsWindowVisible(t) || IsIconic(t) || cloaked) {
        if (IsWindowVisible(ov)) ShowWindow(ov, SW_HIDE);
        return;
    }

    RECT ext;
    if (FAILED(DwmGetWindowAttribute(t, DWMWA_EXTENDED_FRAME_BOUNDS, &ext, sizeof(ext)))) return;

    UINT dpi = GetDpiForWindow(t);
    float s = dpi / 96.f;

    // Title bar height: the one forced in the settings, else the one measured on screen,
    // else unknown (0). The dots are centered in the bar; if the height is unknown, fall
    // back to the default for the kind of window.
    int bar = in->forcedBarDip > 0 ? in->forcedBarDip : in->barDip;
    int centerDip = bar > 0 ? max(8, bar / 2)
                  : in->cover ? max(8, g_coverH / 2)
                              : (HasStandardCaption(t, ext, s) ? g_topOffsetStd : g_topOffset);
    if (centerDip != in->centerDip) {
        in->centerDip = centerDip;
        in->dirty = true;
    }

    // Up to 3 checks, with the window in the foreground: if the native buttons still
    // show up (the app draws them itself), switch to cover mode.
    if (!in->cover && in->checks < 3 && GetForegroundWindow() == t &&
        (g_tick - in->lastCheck) > 60) {
        in->checks++;
        in->lastCheck = g_tick;
        if (NativeButtonsVisible(ext, s)) {
            in->cover = true;
            in->colorValid = false;
            in->dirty = true;
        }
    }

    int w, h, x, y;
    if (in->cover) {
        MONITORINFO mi = {};
        mi.cbSize = sizeof(mi);
        GetMonitorInfoW(MonitorFromWindow(t, MONITOR_DEFAULTTONEAREST), &mi);
        if (EqualRect(&ext, &mi.rcMonitor)) {  // fullscreen: no bar
            if (IsWindowVisible(ov)) ShowWindow(ov, SW_HIDE);
            return;
        }
        w = (int)(g_coverW * s);
        h = (int)((bar > 0 ? bar : g_coverH) * s);
        x = ext.right - w;
        y = ext.top;
    } else {
        w = (int)(OverlayW(in->count) * s);
        h = (int)(OverlayH() * s);
        // Right-aligned: with 1 dot, it sits where the close button used to be.
        x = ext.right - (int)(g_rightMargin * s) + (int)(kPadH * s) - w;
        y = ext.top + (int)(in->centerDip * s) - h / 2;
    }
    bool active = GetForegroundWindow() == t;
    bool zoomed = IsZoomed(t) != FALSE;

    // Re-sample the bar color from time to time (only from points that really belong to
    // the window).
    if (!in->colorValid || (g_tick - in->sampleTick) > 30) SampleColor(in, ext, s);

    // Measure the bar height from time to time (also works while the window is inactive,
    // as long as the measured region is not covered by another window).
    if (in->colorValid && (g_tick - in->measureTick) > 60) {
        in->measureTick = g_tick;
        int m = MeasureBarDip(in, ext, s);
        if (m > 0 && m != in->barDip) {
            in->barDip = m;
            in->dirty = true;
        }
    }

    bool resized = (w != in->w || h != in->h || dpi != in->dpi);
    if (resized || active != in->active || zoomed != in->zoomed || in->ver != g_settingsVersion)
        in->dirty = true;
    in->zoomed = zoomed;
    in->ver = g_settingsVersion;
    in->w = w;
    in->h = h;
    in->dpi = dpi;
    in->active = active;

    HWND prev = GetWindow(t, GW_HWNDPREV);
    bool needZ = (prev != ov);
    bool moved = (x != in->x || y != in->y);
    if (needZ || moved || resized || !IsWindowVisible(ov)) {
        UINT f = SWP_NOACTIVATE | SWP_SHOWWINDOW;
        HWND after = HWND_TOP;
        if (!needZ)
            f |= SWP_NOZORDER;
        else if (prev)
            after = prev;
        SetWindowPos(ov, after, x, y, w, h, f);
        in->x = x;
        in->y = y;
    }
    if (in->dirty) Render(in);
}

static BOOL CALLBACK EnumProc(HWND h, LPARAM) {
    if (!g_info.count(h) && Eligible(h)) Attach(h);
    return TRUE;
}

static void Tick() {
    // No decorated windows: only look for new ones (slowly). With windows: 16 ms.
    if (g_info.empty() || g_tick % 20 == 0) EnumWindows(EnumProc, 0);
    g_tick++;

    for (auto it = g_info.begin(); it != g_info.end();) {
        Info* in = it->second;
        if (!IsWindow(in->target)) {
            Detach(in, false);
            it = g_info.erase(it);
            continue;
        }
        Sync(in);
        ++it;
    }

    bool fast = !g_info.empty();
    if (fast != g_fast) {
        g_fast = fast;
        g_timer = SetTimer(nullptr, g_timer, fast ? 16 : 250, nullptr);
    }
}

static DWORD WINAPI Worker(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    g_timer = SetTimer(nullptr, 0, 250, nullptr);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_TIMER && msg.hwnd == nullptr) {
            Tick();
        } else {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    KillTimer(nullptr, g_timer);
    for (auto& kv : g_info) Detach(kv.second, true);
    g_info.clear();
    if (g_classRegistered) {
        UnregisterClassW(kClass, GetModuleHandleW(nullptr));
        g_classRegistered = false;
    }
    if (g_gdipStarted) {
        GdiplusShutdown(g_gdipToken);
        g_gdipStarted = false;
    }
    return 0;
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_thread = CreateThread(nullptr, 0, Worker, nullptr, 0, &g_threadId);
    return g_thread != nullptr;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    if (g_thread) {
        PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}
