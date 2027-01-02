// ==WindhawkMod==
// @id              deskpins
// @name            DeskPins
// @description     Pin any window always-on-top, DeskPins style: click the tray icon, then click a window. Click the pin to unpin, drag it to move it. Global hotkeys are configurable in the mod settings.
// @version         1.1
// @author          Tynfolz
// @github          https://github.com/Tynfolz
// @include         windhawk.exe
// @compilerOptions -luser32 -lgdi32 -lshell32 -ldwmapi -lshcore
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# DeskPins

![DeskPins in action](https://raw.githubusercontent.com/Tynfolz/windhawk-deskpins/main/deskpins-demo.png)

A small DeskPins-style tool that runs as a Windhawk tool mod in its own
`windhawk.exe` process. It keeps chosen windows above all other windows.

## How to use

1. Click the pin icon in the notification area (system tray). The mouse
   cursor turns into a red pin: pin mode is active.
2. Click any window. It becomes always-on-top and a pin icon appears on it.
3. Click the pin icon on the window to unpin it, or drag the pin icon to move
   it anywhere inside the window.

While in pin mode:
- Right-click a window (or anywhere else) to cancel pin mode.
- Clicking the tray icon again cancels pin mode as well.

## Tray menu

Right-click the tray icon for:
- **Pin window mode** - toggle pin mode.
- **Unpin all windows** - remove every pin.

## Hotkeys

No hotkeys are assigned by default. Global hotkeys can be set in the mod
settings:

- **Toggle pin mode** (`togglePinModeHotkey`, for example `Ctrl+Alt+P`) - turns
  pin mode on or off.
- **Pin/unpin window under cursor** (`pinUnderCursorHotkey`, for example
  `Ctrl+Alt+W`) - pins the window under the mouse cursor, or unpins it if it is
  already pinned.
- **Unpin all windows** (`unpinAllHotkey`, for example `Ctrl+Alt+U`) - removes
  all pins.

Leave a field empty to disable that hotkey. Format: modifiers and a key joined
by `+`, for example `Ctrl+Alt+P`, `Ctrl+Shift+F9`, or `Win+Alt+K`. Supported
modifiers: `Ctrl`, `Alt`, `Shift`, `Win`.

Supported keys: `A`-`Z`, `0`-`9`, `F1`-`F24`, `Numpad0`-`Numpad9`, `Space`,
`Tab`, `Enter`, `Esc`, `Backspace`, `Delete`, `Insert`, `Home`, `End`,
`PageUp`, `PageDown`, `Up`, `Down`, `Left`, `Right`, `PrintScreen`, `Pause`,
`Break`, `CapsLock`, `NumLock`, `ScrollLock`, `Apps`, volume and media keys,
`NumpadAdd`, `NumpadSubtract`, `NumpadMultiply`, `NumpadDivide`,
`NumpadDecimal`, and punctuation by name (`Semicolon`, `Equals`, `Comma`,
`Minus`, `Period`, `Slash`, `Backtick`, `LeftBracket`, `Backslash`,
`RightBracket`, `Quote`). Function keys may also be used without a modifier;
other keys require at least one modifier.

Windows reports AltGr as Ctrl+Alt, so a hotkey using Ctrl+Alt also catches
AltGr+key on keyboard layouts that use AltGr (for example `Ctrl+Alt+W` catches
AltGr+W). Prefer a Win-based combination or a different modifier combination
if you need those characters.

If a hotkey is invalid or already used by another program, DeskPins shows a
notification and keeps the other hotkeys working.

## How it differs from similar mods

- **Always On Top Windows** pins and unpins the active window with a keyboard
  shortcut or a system-menu entry and focuses on border highlighting, opacity
  and sounds. DeskPins is mouse-driven: start pin mode from the tray, click
  the window you want, and a pin icon appears on it so you can see what is
  pinned, drag the pin, or click it to unpin.
- **Vision** is a title-bar gesture mod for per-window opacity and dimming
  that also offers an always-on-top gesture. It has no tray pin mode,
  click-a-window selection, pin markers, or pin management.
- **Middle Click Minimize** adds configurable title-bar middle-click actions,
  including an optional always-on-top toggle. It does not show which windows
  are pinned and has no mouse-driven pin mode or pin overlays.
- **Window Rules** applies automatic rules to windows based on executable,
  class or title, where keeping a window on top is one of several rule
  actions. DeskPins is an interactive tool for pinning individual windows on
  the fly.
- **Super Topmost Windows** uses a higher topmost band to place windows
  above almost everything and targets system processes. DeskPins sets
  ordinary always-on-top state and lets the user pin/unpin individual
  windows interactively.

## Notes

- Pins are not persistent: unpinning (or disabling/unloading the mod) removes
  the always-on-top state from the windows. A window that was already topmost
  before being pinned stays topmost after unpinning.
- Windows of apps running as administrator can't be pinned, unless you use
  portable Windhawk started as administrator.
- If Windows removes the topmost state from a pinned window, the mod puts it
  back, usually within a second.
- Pin mode replaces the normal arrow pointer with the pin cursor. Other
  pointer shapes (text I-beam, hand, resize arrows) stay as they are, but
  clicking still pins the window. When pin mode ends, the cursor scheme is
  reloaded from the current Windows pointer scheme.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- togglePinModeHotkey: ""
  $name: Toggle pin mode hotkey
  $description: >-
    Global hotkey that turns pin mode on or off. Leave empty to disable.
    Format: modifiers and a key joined by '+', for example Ctrl+Alt+P,
    Ctrl+Shift+F9, or Win+Alt+K. Modifiers: Ctrl, Alt, Shift, Win; without a
    modifier only F1-F24 are allowed. Note: Windows reports AltGr as Ctrl+Alt,
    so a Ctrl+Alt hotkey also catches AltGr characters on layouts that use
    AltGr.
- pinUnderCursorHotkey: ""
  $name: Pin/unpin window under cursor hotkey
  $description: >-
    Pins the window under the mouse cursor, or unpins it if it is already
    pinned. Leave empty to disable. Same format and AltGr note as above.
- unpinAllHotkey: ""
  $name: Unpin all windows hotkey
  $description: >-
    Removes all pins. Leave empty to disable. Same format and AltGr note as
    above.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <dwmapi.h>
#include <windhawk_utils.h>
#include <atomic>
#include <cmath>
#include <map>
#include <string>
#include <vector>

#ifndef OCR_NORMAL
#define OCR_NORMAL 32512  // IDC_ARROW
#endif
#ifndef EVENT_OBJECT_CLOAKED
#define EVENT_OBJECT_CLOAKED 0x8017
#endif
#ifndef EVENT_OBJECT_UNCLOAKED
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif

// ---------------------------------------------------------------------------
// Constants and globals
// ---------------------------------------------------------------------------

static const WCHAR kHostClass[] = L"DeskPinsWindhawkHost";
static const WCHAR kPinClass[] = L"DeskPinsWindhawkPin";

static const UINT kTrayId = 1;
static const UINT_PTR kMaintenanceTimerId = 1;
static const UINT_PTR kTrayRetryTimerId = 2;
static const UINT kMaintenanceTimerIntervalMs = 1000;
static const UINT kTrayRetryIntervalMs = 1000;
static const int kTrayRetryMaxAttempts = 5;
static const UINT kMouseHookOnMsg = WM_APP + 1;

static const UINT WM_APP_TRAY = WM_APP + 10;
static const UINT WM_APP_PIN_AT = WM_APP + 11;
static const UINT WM_APP_CANCEL = WM_APP + 12;
static const UINT WM_APP_QUIT = WM_APP + 13;
static const UINT WM_APP_RELOAD_HOTKEYS = WM_APP + 14;

// Hotkey identifiers in the DLL range (0xC000-0xFFFF).
static const int kHotkeyIdBase = 0xD100;

static const WCHAR kTipIdle[] = L"DeskPins - click here, then click a window to pin it";
static const WCHAR kTipPinning[] = L"DeskPins - pin mode: click a window (right-click cancels)";

static HINSTANCE g_hinst = nullptr;
static HWND g_hostWnd = nullptr;
static UINT g_msgTaskbarCreated = 0;

static std::atomic<bool> g_pinMode{false};

static HICON g_trayIcon = nullptr;
static bool g_trayIconOwned = false;
static bool g_trayAdded = false;
static bool g_trayVersion4 = false;
static int g_trayRetryAttempts = 0;
static bool g_trayRetryScheduled = false;

static bool g_maintenanceTimerActive = false;
static HWINEVENTHOOK g_pinHooks[8] = {};
static int g_pinHookCount = 0;
static bool g_pinTrackingActive = false;

// Mouse hook thread.
static HANDLE g_mouseThread = nullptr;
static DWORD g_mouseThreadId = 0;
static HANDLE g_mouseReady = nullptr;
static HHOOK g_mouseHook = nullptr;
static bool g_swallowNextUp = false;  // hook thread only

// ---------------------------------------------------------------------------
// Pin icon drawing (premultiplied BGRA, rendered from signed distance fields)
// ---------------------------------------------------------------------------

static float ClampF(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

static void EvalPinSdf(float u, float v, float& dHead, float& dBody, float& dNeedle) {
    // Ball head: circle centered at (16, 11), radius 8.
    float hx = u - 16.0f;
    float hy = v - 11.0f;
    dHead = sqrtf(hx * hx + hy * hy) - 8.0f;

    // Metal collar: trapezoid y in [18, 21.5].
    float t = ClampF((v - 18.0f) / 3.5f, 0.0f, 1.0f);
    float halfW = 6.5f + (4.2f - 6.5f) * t;
    float dx = fabsf(u - 16.0f) - halfW;
    float dy = 18.0f - v > v - 21.5f ? 18.0f - v : v - 21.5f;
    if (dx <= 0.0f && dy <= 0.0f) {
        dBody = dx > dy ? dx : dy;
    } else {
        float ox = dx > 0.0f ? dx : 0.0f;
        float oy = dy > 0.0f ? dy : 0.0f;
        dBody = sqrtf(ox * ox + oy * oy);
    }

    // Needle: tapered segment from (16, 21) to (16, 30.2).
    float ny = ClampF(v, 21.0f, 30.2f);
    float nt = (ny - 21.0f) / 9.2f;
    float nr = 1.6f + (0.45f - 1.6f) * nt;
    float ndx = u - 16.0f;
    float ndy = v - ny;
    dNeedle = sqrtf(ndx * ndx + ndy * ndy) - nr;
}

static void RenderPinPixels(int size, unsigned char* bits) {
    const float basePerPixel = 32.0f / (float)size;
    const float pixelPerBase = (float)size / 32.0f;
    const int SS = 4;
    const float invSamples = 1.0f / (float)(SS * SS);

    for (int py = 0; py < size; ++py) {
        for (int px = 0; px < size; ++px) {
            float accR = 0.0f, accG = 0.0f, accB = 0.0f, accA = 0.0f;
            for (int sy = 0; sy < SS; ++sy) {
                for (int sx = 0; sx < SS; ++sx) {
                    float fx = (float)px + ((float)sx + 0.5f) / (float)SS;
                    float fy = (float)py + ((float)sy + 0.5f) / (float)SS;
                    float u = fx * basePerPixel;
                    float v = fy * basePerPixel;

                    // Soft drop shadow, shifted right and down.
                    float shH, shB, shN;
                    EvalPinSdf(u - 0.8f, v - 1.3f, shH, shB, shN);
                    float shMin = shH < shB ? shH : shB;
                    if (shN < shMin) shMin = shN;
                    float shCov = ClampF(0.5f - (shMin - 0.9f) * pixelPerBase, 0.0f, 1.0f) * 0.34f;

                    // Pin.

                    float dH, dB, dN;
                    EvalPinSdf(u, v, dH, dB, dN);
                    float dMin = dH < dB ? dH : dB;
                    if (dN < dMin) dMin = dN;
                    float pinCov = ClampF(0.5f - dMin * pixelPerBase, 0.0f, 1.0f);

                    float r = 0.0f, g = 0.0f, b = 0.0f;
                    if (pinCov > 0.0f) {
                        int kind;
                        if (dH <= dB && dH <= dN) {
                            kind = 0;
                        } else if (dB <= dN) {
                            kind = 1;
                        } else {
                            kind = 2;
                        }

                        if (kind == 0) {
                            // Red ball head with a softer highlight.
                            float dx = u - 12.4f;
                            float dy = v - 7.6f;
                            float hl = ClampF(1.0f - sqrtf(dx * dx + dy * dy) / 11.0f, 0.0f, 1.0f);
                            r = 0.66f + 0.34f * hl;
                            g = 0.05f + 0.22f * hl;
                            b = 0.09f + 0.16f * hl;
                            float sx = u - 12.3f;
                            float sy = v - 7.8f;
                            float spec = ClampF(1.0f - sqrtf(sx * sx + sy * sy) / 3.0f, 0.0f, 1.0f);
                            spec *= spec;
                            r += (1.0f - r) * spec * 0.8f;
                            g += (1.0f - g) * spec * 0.8f;
                            b += (1.0f - b) * spec * 0.8f;
                            float edge = ClampF(dH + 1.0f, 0.0f, 1.0f) * 0.8f;
                            r += (0.30f - r) * edge;
                            g += (0.02f - g) * edge;
                            b += (0.04f - b) * edge;
                        } else if (kind == 1) {
                            // Chrome collar.
                            float hl = ClampF(1.0f - fabsf(u - 14.2f) / 4.2f, 0.0f, 1.0f);
                            r = 0.58f + 0.39f * hl;
                            g = 0.62f + 0.35f * hl;
                            b = 0.68f + 0.31f * hl;
                            float edge = ClampF((dB + 0.9f) / 0.9f, 0.0f, 1.0f) * 0.85f;
                            r += (0.22f - r) * edge;
                            g += (0.24f - g) * edge;
                            b += (0.28f - b) * edge;
                        } else {
                            // Steel needle.
                            float tt = ClampF((v - 21.0f) / 9.2f, 0.0f, 1.0f);
                            float side = ClampF((u - 14.2f) / 2.0f, 0.0f, 1.0f);
                            float c = (0.86f - 0.40f * tt) * (1.0f - 0.25f * side);
                            r = c * 0.97f;
                            g = c * 0.99f;
                            b = c * 1.02f;
                        }
                        r = ClampF(r, 0.0f, 1.0f);
                        g = ClampF(g, 0.0f, 1.0f);
                        b = ClampF(b, 0.0f, 1.0f);
                    }

                    // Pin composited over the shadow.
                    accA += pinCov + shCov * (1.0f - pinCov);
                    accR += r * pinCov + 0.02f * shCov * (1.0f - pinCov);
                    accG += g * pinCov + 0.02f * shCov * (1.0f - pinCov);
                    accB += b * pinCov + 0.03f * shCov * (1.0f - pinCov);
                }
            }

            int A = (int)(ClampF(accA * invSamples, 0.0f, 1.0f) * 255.0f + 0.5f);
            int R = (int)(ClampF(accR * invSamples, 0.0f, 1.0f) * 255.0f + 0.5f);
            int G = (int)(ClampF(accG * invSamples, 0.0f, 1.0f) * 255.0f + 0.5f);
            int B = (int)(ClampF(accB * invSamples, 0.0f, 1.0f) * 255.0f + 0.5f);
            if (R > A) R = A;
            if (G > A) G = A;
            if (B > A) B = A;

            unsigned char* p = bits + ((size_t)py * (size_t)size + (size_t)px) * 4;
            p[0] = (unsigned char)B;
            p[1] = (unsigned char)G;
            p[2] = (unsigned char)R;
            p[3] = (unsigned char)A;
        }
    }
}

static HBITMAP CreatePinDib(int size) {
    if (size < 8) size = 8;
    if (size > 256) size = 256;

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;  // top-down
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    HBITMAP bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (screen) ReleaseDC(nullptr, screen);
    if (!bmp || !bits) {
        if (bmp) DeleteObject(bmp);
        return nullptr;
    }
    RenderPinPixels(size, (unsigned char*)bits);
    GdiFlush();
    return bmp;
}

static HICON CreatePinIcon(int size, int hotX, int hotY, bool isCursor) {
    HBITMAP color = CreatePinDib(size);
    if (!color) return nullptr;
    HBITMAP mask = CreateBitmap(size, size, 1, 1, nullptr);

    ICONINFO ii = {};
    ii.fIcon = isCursor ? FALSE : TRUE;
    ii.xHotspot = (DWORD)hotX;
    ii.yHotspot = (DWORD)hotY;
    ii.hbmMask = mask;
    ii.hbmColor = color;

    HICON icon = CreateIconIndirect(&ii);
    if (mask) DeleteObject(mask);
    DeleteObject(color);
    return icon;
}

// Cached memory DC + bitmap for UpdateLayeredWindow, keyed by pixel size.
struct PinImage {
    HDC dc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ old = nullptr;
};

static std::map<int, PinImage> g_pinImages;

static PinImage* GetPinImage(int size) {
    auto it = g_pinImages.find(size);
    if (it != g_pinImages.end()) return &it->second;

    PinImage img;
    img.bmp = CreatePinDib(size);
    if (!img.bmp) return nullptr;
    img.dc = CreateCompatibleDC(nullptr);
    if (!img.dc) {
        DeleteObject(img.bmp);
        return nullptr;
    }
    img.old = SelectObject(img.dc, img.bmp);
    auto res = g_pinImages.emplace(size, img);
    return &res.first->second;
}

static void CleanupPinImages() {
    for (auto& kv : g_pinImages) {
        PinImage& img = kv.second;
        if (img.dc && img.old) SelectObject(img.dc, img.old);
        if (img.bmp) DeleteObject(img.bmp);
        if (img.dc) DeleteDC(img.dc);
    }
    g_pinImages.clear();
}

// ---------------------------------------------------------------------------
// Window helpers
// ---------------------------------------------------------------------------

// Uses the monitor's effective DPI instead of GetDpiForWindow, because the
// latter returns 96 or the system DPI for windows whose process is DPI
// unaware or system-DPI aware.
static UINT GetWindowDpiSafe(HWND hwnd) {
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    UINT dpiX = 96;
    UINT dpiY = 96;
    if (monitor &&
        SUCCEEDED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY)) &&
        dpiX >= 72 && dpiX <= 480) {
        return dpiX;
    }
    UINT dpi = GetDpiForWindow(hwnd);
    return (dpi >= 72 && dpi <= 480) ? dpi : 96;
}

static int PinSizeForDpi(UINT dpi) {
    int size = MulDiv(32, (int)dpi, 96);
    if (size < 20) size = 20;
    if (size > 96) size = 96;
    return size;
}

static bool IsWindowCloaked(HWND hwnd) {
    int cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked)))) {
        return cloaked != 0;
    }
    return false;
}

static bool GetTargetRect(HWND hwnd, RECT* rc) {
    RECT tmp = {};
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &tmp, sizeof(tmp))) &&
        tmp.right > tmp.left && tmp.bottom > tmp.top) {
        *rc = tmp;
        return true;
    }
    return GetWindowRect(hwnd, rc) != FALSE;
}

static bool IsWindowAbove(HWND a, HWND b) {
    for (HWND h = GetWindow(b, GW_HWNDPREV); h; h = GetWindow(h, GW_HWNDPREV)) {
        if (h == a) return true;
    }
    return false;
}

// Finds the top-level window under a screen point that is worth pinning.
// Called from the low-level mouse hook thread.
static bool IsPinnableRoot(HWND root) {
    if (!root || root == GetDesktopWindow()) return false;
    if (root == g_hostWnd) return false;

    DWORD pid = 0;
    GetWindowThreadProcessId(root, &pid);
    if (pid == GetCurrentProcessId()) return false;

    WCHAR cls[128] = {};
    if (!GetClassNameW(root, cls, ARRAYSIZE(cls))) return false;

    static const WCHAR* const kSkipClasses[] = {
        L"Progman",
        L"WorkerW",
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"Windows.UI.Core.CoreWindow",
        L"MultitaskingViewFrame",
        L"ForegroundStaging",
        L"XamlExplorerHostIslandWindow",
        L"TopLevelWindowForOverflowXamlIsland",
        L"DesktopWindowXamlSource",
        L"PopupHost",
        L"#32768",
    };
    for (const WCHAR* skip : kSkipClasses) {
        if (wcscmp(cls, skip) == 0) return false;
    }

    if (!IsWindowVisible(root) || IsIconic(root)) return false;
    return true;
}

static HWND TargetWindowAt(POINT pt) {
    HWND h = WindowFromPoint(pt);
    if (!h) return nullptr;
    HWND root = GetAncestor(h, GA_ROOT);
    if (!root) root = h;
    if (!IsPinnableRoot(root)) return nullptr;
    return root;
}

// ---------------------------------------------------------------------------
// Small string / tray helpers
// ---------------------------------------------------------------------------

static void CopyStr(WCHAR* dst, size_t dstCount, const WCHAR* src) {
    if (!dstCount) return;
    size_t i = 0;
    for (; i + 1 < dstCount && src[i]; ++i) dst[i] = src[i];
    dst[i] = 0;
}

static bool TryAddTrayIcon();
static void TrayUpdateTip();
static void ShowBalloon(const WCHAR* title, const WCHAR* text, DWORD flags);

static void RemoveTrayIcon() {
    if (!g_trayAdded) return;
    NOTIFYICONDATAW nid = {};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_hostWnd;
    nid.uID = kTrayId;
    Shell_NotifyIconW(NIM_DELETE, &nid);
    g_trayAdded = false;
}

static bool TryAddTrayIcon() {
    if (g_trayAdded || !g_hostWnd) return g_trayAdded;
    if (!g_trayIcon) {
        int sz = GetSystemMetrics(SM_CXSMICON);
        if (sz < 16) sz = 16;
        g_trayIcon = CreatePinIcon(sz, 0, 0, false);
        g_trayIconOwned = g_trayIcon != nullptr;
        if (!g_trayIcon) g_trayIcon = LoadIconW(nullptr, IDI_APPLICATION);
    }

    NOTIFYICONDATAW nid = {};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_hostWnd;
    nid.uID = kTrayId;
    nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    nid.uCallbackMessage = WM_APP_TRAY;
    nid.hIcon = g_trayIcon;
    CopyStr(nid.szTip, ARRAYSIZE(nid.szTip), g_pinMode.load() ? kTipPinning : kTipIdle);

    if (Shell_NotifyIconW(NIM_ADD, &nid)) {
        g_trayAdded = true;
        nid.uVersion = NOTIFYICON_VERSION_4;
        g_trayVersion4 = Shell_NotifyIconW(NIM_SETVERSION, &nid) != FALSE;
        if (!g_trayVersion4) {
            Wh_Log(L"Shell_NotifyIconW(NIM_SETVERSION) failed: %lu",
                   GetLastError());
        }
        return true;
    }
    Wh_Log(L"Shell_NotifyIconW(NIM_ADD) failed: %lu", GetLastError());
    return false;
}

static void TrayUpdateTip() {
    if (!g_trayAdded) return;
    NOTIFYICONDATAW nid = {};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_hostWnd;
    nid.uID = kTrayId;
    nid.uFlags = NIF_TIP;
    CopyStr(nid.szTip, ARRAYSIZE(nid.szTip), g_pinMode.load() ? kTipPinning : kTipIdle);
    Shell_NotifyIconW(NIM_MODIFY, &nid);
}

static void ShowBalloon(const WCHAR* title, const WCHAR* text, DWORD flags) {
    if (!g_trayAdded) return;
    NOTIFYICONDATAW nid = {};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_hostWnd;
    nid.uID = kTrayId;
    nid.uFlags = NIF_INFO;
    CopyStr(nid.szInfoTitle, ARRAYSIZE(nid.szInfoTitle), title);
    CopyStr(nid.szInfo, ARRAYSIZE(nid.szInfo), text);
    nid.dwInfoFlags = flags;
    Shell_NotifyIconW(NIM_MODIFY, &nid);
}

static void CancelTrayRetry() {
    if (g_hostWnd && g_trayRetryScheduled) {
        KillTimer(g_hostWnd, kTrayRetryTimerId);
    }
    g_trayRetryScheduled = false;
}

static void ScheduleTrayRetry() {
    if (!g_hostWnd || g_trayAdded || g_trayRetryScheduled) return;
    if (g_trayRetryAttempts >= kTrayRetryMaxAttempts) {
        // Explorer broadcasts TaskbarCreated when its taskbar is ready; that
        // resets the attempts and tries again.
        Wh_Log(L"giving up tray icon retries until TaskbarCreated");
        return;
    }
    ++g_trayRetryAttempts;
    g_trayRetryScheduled =
        SetTimer(g_hostWnd, kTrayRetryTimerId, kTrayRetryIntervalMs, nullptr) !=
        0;
}

// ---------------------------------------------------------------------------
// Pins
// ---------------------------------------------------------------------------

struct Pin {
    HWND overlay = nullptr;
    bool wasTopmost = false;
    bool shown = false;
    int size = 32;
    POINT offset = {};      // overlay top-left relative to target window rect
    POINT lastPos = {};     // last screen position applied
    bool dragging = false;
    bool dragMoved = false;
    POINT dragStartCursor = {};
    POINT dragStartOffset = {};
};

static std::map<HWND, Pin> g_pins;                  // key: target window
static std::map<HWND, HWND> g_overlayToTarget;      // key: overlay window

static void SetPinMode(bool enable);
static void DestroyPin(HWND target, bool restoreTopmost);
static void UpdatePinTracking();
static void CALLBACK WinEventProc(HWINEVENTHOOK hook, DWORD event, HWND hwnd,
                                  LONG idObject, LONG idChild,
                                  DWORD idEventThread, DWORD eventTime);

static void InstallPinTracking() {
    if (g_pinTrackingActive) return;
    g_pinTrackingActive = true;
    static const struct {
        DWORD minEvent;
        DWORD maxEvent;
    } kRanges[] = {
        {EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
        {EVENT_SYSTEM_MOVESIZEEND, EVENT_SYSTEM_MOVESIZEEND},
        {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
        {EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE},
        {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE},
        {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED},
    };
    for (const auto& range : kRanges) {
        if (g_pinHookCount >= ARRAYSIZE(g_pinHooks)) break;
        HWINEVENTHOOK hook = SetWinEventHook(
            range.minEvent, range.maxEvent, nullptr, WinEventProc, 0, 0,
            WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        if (hook) {
            g_pinHooks[g_pinHookCount++] = hook;
        } else {
            Wh_Log(L"SetWinEventHook failed: %lu", GetLastError());
        }
    }
}

static void UninstallPinTracking() {
    for (int i = 0; i < g_pinHookCount; ++i) {
        UnhookWinEvent(g_pinHooks[i]);
        g_pinHooks[i] = nullptr;
    }
    g_pinHookCount = 0;
    g_pinTrackingActive = false;
}

// WinEvent hooks and the 1-second maintenance timer are only active while at
// least one window is pinned. With no pins, the mod is fully event-driven.
static void UpdatePinTracking() {
    if (!g_hostWnd) return;
    if (!g_pins.empty()) {
        InstallPinTracking();
        if (!g_maintenanceTimerActive) {
            g_maintenanceTimerActive =
                SetTimer(g_hostWnd, kMaintenanceTimerId,
                         kMaintenanceTimerIntervalMs, nullptr) != 0;
        }
    } else {
        if (g_maintenanceTimerActive) {
            KillTimer(g_hostWnd, kMaintenanceTimerId);
            g_maintenanceTimerActive = false;
        }
        UninstallPinTracking();
    }
}

static void UpdateOnePin(HWND target) {
    auto it = g_pins.find(target);
    if (it == g_pins.end()) return;
    Pin& pin = it->second;
    if (!IsWindow(pin.overlay)) return;

    bool visible = IsWindowVisible(target) && !IsIconic(target) && !IsWindowCloaked(target);
    RECT rc = {};
    if (visible && !GetTargetRect(target, &rc)) visible = false;
    if (!visible) {
        if (pin.shown) {
            ShowWindow(pin.overlay, SW_HIDE);
            pin.shown = false;
        }
        return;
    }

    // Keep the target topmost. Async so a hung target can't block the UI
    // thread (or unload).
    if ((GetWindowLongPtrW(target, GWL_EXSTYLE) & WS_EX_TOPMOST) == 0) {
        SetWindowPos(target, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                         SWP_ASYNCWINDOWPOS);
    }

    // Follow the target window if it moves to a monitor with another DPI.
    int newSize = PinSizeForDpi(GetWindowDpiSafe(target));
    bool sizeChanged = newSize != pin.size;
    if (sizeChanged) {
        pin.offset.x = MulDiv(pin.offset.x, newSize, pin.size);
        pin.offset.y = MulDiv(pin.offset.y, newSize, pin.size);
        pin.size = newSize;
    }

    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    int maxX = w - pin.size;
    int maxY = h - pin.size;
    if (maxX < 0) maxX = 0;
    if (maxY < 0) maxY = 0;
    if (pin.offset.x < 0) pin.offset.x = 0;
    else if (pin.offset.x > maxX) pin.offset.x = maxX;
    if (pin.offset.y < 0) pin.offset.y = 0;
    else if (pin.offset.y > maxY) pin.offset.y = maxY;

    POINT dst = {rc.left + pin.offset.x, rc.top + pin.offset.y};
    bool above = IsWindowAbove(pin.overlay, target);
    bool posChanged = !pin.shown || sizeChanged ||
                      dst.x != pin.lastPos.x || dst.y != pin.lastPos.y;
    if (!posChanged && above) return;

    PinImage* img = GetPinImage(pin.size);
    if (!img) return;

    if (!above) {
        // The target was raised above our overlay; put the overlay back on top.
        SetWindowPos(pin.overlay, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    if (!pin.shown) {
        ShowWindow(pin.overlay, SW_SHOWNOACTIVATE);
        pin.shown = true;
    }

    SIZE sz = {pin.size, pin.size};
    POINT src = {0, 0};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (!UpdateLayeredWindow(pin.overlay, nullptr, &dst, &sz, img->dc, &src, 0, &bf, ULW_ALPHA)) {
        Wh_Log(L"UpdateLayeredWindow failed: %lu", GetLastError());
    }
    pin.lastPos = dst;
}

static bool PinWindow(HWND target, POINT clickPt) {
    if (!IsWindow(target) || !IsPinnableRoot(target)) return false;

    if (g_pins.find(target) != g_pins.end()) {
        // Already pinned; leave it as is.
        SetPinMode(false);
        return true;
    }

    BOOL wasTopmost = (GetWindowLongPtrW(target, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    if (!wasTopmost) {
        if (!SetWindowPos(target, HWND_TOPMOST, 0, 0, 0, 0,
                          SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE)) {
            Wh_Log(L"SetWindowPos(HWND_TOPMOST) failed for %p: %lu",
                   target, GetLastError());
            ShowBalloon(
                L"DeskPins",
                L"Could not pin this window. Apps running as administrator can "
                L"only be pinned with portable Windhawk started as administrator.",
                NIIF_WARNING);
            SetPinMode(false);
            return false;
        }
    }

    UINT dpi = GetWindowDpiSafe(target);
    int size = PinSizeForDpi(dpi);

    RECT rc = {};
    if (!GetTargetRect(target, &rc)) {
        if (!wasTopmost) {
            SetWindowPos(target, HWND_NOTOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                             SWP_ASYNCWINDOWPOS);
        }
        return false;
    }
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    int maxX = w - size;
    int maxY = h - size;
    if (maxX < 0) maxX = 0;
    if (maxY < 0) maxY = 0;

    int offX = clickPt.x - rc.left - size / 2;
    if (offX < 0) offX = 0;
    else if (offX > maxX) offX = maxX;
    int offY = MulDiv(3, (int)dpi, 96);
    if (offY < 0) offY = 0;
    else if (offY > maxY) offY = maxY;

    HWND overlay = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED,
        kPinClass, L"", WS_POPUP, 0, 0, size, size, nullptr, nullptr, g_hinst, nullptr);
    if (!overlay) {
        Wh_Log(L"failed to create pin overlay: %lu", GetLastError());
        if (!wasTopmost) {
            SetWindowPos(target, HWND_NOTOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                             SWP_ASYNCWINDOWPOS);
        }
        return false;
    }

    Pin pin;
    pin.overlay = overlay;
    pin.wasTopmost = wasTopmost != 0;
    pin.size = size;
    pin.offset.x = offX;
    pin.offset.y = offY;

    g_pins.emplace(target, pin);
    g_overlayToTarget[overlay] = target;

    UpdateOnePin(target);
    UpdatePinTracking();
    SetPinMode(false);
    return true;
}

static void DestroyPin(HWND target, bool restoreTopmost) {
    auto it = g_pins.find(target);
    if (it == g_pins.end()) return;
    Pin pin = it->second;

    if (IsWindow(pin.overlay)) {
        if (GetCapture() == pin.overlay) ReleaseCapture();
        DestroyWindow(pin.overlay);
    }
    g_overlayToTarget.erase(pin.overlay);
    g_pins.erase(it);
    UpdatePinTracking();

    if (restoreTopmost && !pin.wasTopmost && IsWindow(target)) {
        if ((GetWindowLongPtrW(target, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0) {
            SetWindowPos(target, HWND_NOTOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                             SWP_ASYNCWINDOWPOS);
        }
    }
}

static void UnpinAll() {
    std::vector<HWND> targets;
    targets.reserve(g_pins.size());
    for (auto& kv : g_pins) targets.push_back(kv.first);
    for (HWND target : targets) DestroyPin(target, true);
}

static void MaintainPins() {
    std::vector<HWND> targets;
    targets.reserve(g_pins.size());
    for (auto& kv : g_pins) targets.push_back(kv.first);

    for (HWND target : targets) {
        if (!IsWindow(target)) {
            DestroyPin(target, false);
        } else {
            UpdateOnePin(target);
        }
    }
    UpdatePinTracking();
}

static void CALLBACK WinEventProc(HWINEVENTHOOK,
                                  DWORD event,
                                  HWND hwnd,
                                  LONG idObject,
                                  LONG idChild,
                                  DWORD,
                                  DWORD) {
    if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd) return;

    if (event == EVENT_SYSTEM_FOREGROUND) {
        // A pinned window may have been raised above its overlay.
        std::vector<HWND> targets;
        targets.reserve(g_pins.size());
        for (auto& kv : g_pins) targets.push_back(kv.first);
        for (HWND target : targets) UpdateOnePin(target);
        return;
    }

    if (g_pins.find(hwnd) == g_pins.end()) return;
    if (event == EVENT_OBJECT_DESTROY) {
        DestroyPin(hwnd, false);
    } else {
        UpdateOnePin(hwnd);
    }
}

// Pin overlay window procedure.
static LRESULT CALLBACK PinWndProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    auto oit = g_overlayToTarget.find(wnd);
    if (oit == g_overlayToTarget.end()) return DefWindowProcW(wnd, msg, wp, lp);
    HWND target = oit->second;
    auto pit = g_pins.find(target);
    if (pit == g_pins.end()) return DefWindowProcW(wnd, msg, wp, lp);
    Pin& pin = pit->second;

    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            return TRUE;

        case WM_LBUTTONDOWN: {
            SetCapture(wnd);
            pin.dragging = true;
            pin.dragMoved = false;
            GetCursorPos(&pin.dragStartCursor);
            pin.dragStartOffset = pin.offset;
            return 0;
        }

        case WM_MOUSEMOVE: {
            if (!pin.dragging) return 0;
            POINT pt = {};
            GetCursorPos(&pt);
            int dx = pt.x - pin.dragStartCursor.x;
            int dy = pt.y - pin.dragStartCursor.y;
            int threshold = pin.size / 8;
            if (threshold < 3) threshold = 3;
            if (abs(dx) >= threshold || abs(dy) >= threshold) pin.dragMoved = true;
            if (!pin.dragMoved) return 0;

            RECT rc = {};
            if (!GetTargetRect(target, &rc)) return 0;
            int maxX = (rc.right - rc.left) - pin.size;
            int maxY = (rc.bottom - rc.top) - pin.size;
            if (maxX < 0) maxX = 0;
            if (maxY < 0) maxY = 0;

            int nx = pin.dragStartOffset.x + dx;
            int ny = pin.dragStartOffset.y + dy;
            if (nx < 0) nx = 0;
            else if (nx > maxX) nx = maxX;
            if (ny < 0) ny = 0;
            else if (ny > maxY) ny = maxY;

            if (nx != pin.offset.x || ny != pin.offset.y) {
                pin.offset.x = nx;
                pin.offset.y = ny;
                UpdateOnePin(target);
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            if (pin.dragging) {
                bool moved = pin.dragMoved;
                pin.dragging = false;
                pin.dragMoved = false;
                ReleaseCapture();
                if (!moved) DestroyPin(target, true);
            }
            return 0;
        }

        case WM_CAPTURECHANGED: {
            pin.dragging = false;
            pin.dragMoved = false;
            return 0;
        }
    }
    return DefWindowProcW(wnd, msg, wp, lp);
}

// ---------------------------------------------------------------------------
// Pin mode (system pin cursor + low-level mouse hook)
// ---------------------------------------------------------------------------

static void SetPinMode(bool enable) {
    if (g_pinMode.load() == enable) return;
    g_pinMode.store(enable);

    if (enable) {
        // Replace the normal arrow cursor with the pin cursor.
        UINT dpi = GetDpiForSystem();
        if (dpi < 72 || dpi > 480) dpi = 96;
        int size = PinSizeForDpi(dpi);
        HICON cursor = CreatePinIcon(size, size / 2, MulDiv(30, size, 32), true);
        if (cursor) {
            if (!SetSystemCursor(cursor, OCR_NORMAL)) {
                Wh_Log(L"SetSystemCursor failed: %lu", GetLastError());
                DestroyIcon(cursor);
            }
        }
        if (g_mouseThreadId) {
            PostThreadMessageW(g_mouseThreadId, kMouseHookOnMsg, 1, 0);
        }
        TrayUpdateTip();
    } else {
        if (g_mouseThreadId) {
            PostThreadMessageW(g_mouseThreadId, kMouseHookOnMsg, 0, 0);
        }
        // Reload the cursor scheme from the registry.
        SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);
        TrayUpdateTip();
    }
}

static LRESULT CALLBACK LowLevelMouseProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        // Always finish swallowing the matching button-up, even if pin mode
        // was turned off while the button was held down. Otherwise the target
        // gets a button-up without a button-down (or opens its context menu).
        if (g_swallowNextUp && (wp == WM_LBUTTONUP || wp == WM_RBUTTONUP)) {
            g_swallowNextUp = false;
            if (!g_pinMode.load(std::memory_order_relaxed)) {
                PostThreadMessageW(GetCurrentThreadId(), kMouseHookOnMsg, 0, 0);
            }
            return 1;
        }

        if (g_pinMode.load(std::memory_order_relaxed)) {
            const MSLLHOOKSTRUCT* ms = (const MSLLHOOKSTRUCT*)lp;
            if (wp == WM_LBUTTONDOWN) {
                HWND target = TargetWindowAt(ms->pt);
                if (target) {
                    g_swallowNextUp = true;
                    PostMessageW(g_hostWnd, WM_APP_PIN_AT, (WPARAM)target,
                                 (LPARAM)MAKELPARAM((short)ms->pt.x,
                                                    (short)ms->pt.y));
                    return 1;
                }
            } else if (wp == WM_RBUTTONDOWN) {
                g_swallowNextUp = true;
                PostMessageW(g_hostWnd, WM_APP_CANCEL, 0, 0);
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

static DWORD WINAPI MouseThread(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    if (g_mouseReady) SetEvent(g_mouseReady);

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.hwnd == nullptr && msg.message == kMouseHookOnMsg) {
            bool want = msg.wParam != 0;
            if (want && !g_mouseHook) {
                g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc,
                                                GetModuleHandleW(nullptr), 0);
                if (!g_mouseHook) {
                    Wh_Log(L"SetWindowsHookExW(WH_MOUSE_LL) failed: %lu",
                           GetLastError());
                }
            } else if (!want && g_mouseHook && !g_swallowNextUp) {
                UnhookWindowsHookEx(g_mouseHook);
                g_mouseHook = nullptr;
            }
        }
    }

    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
    return 0;
}

static bool StartMouseThread() {
    g_mouseReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_mouseReady) {
        Wh_Log(L"failed to create the mouse thread event");
        return false;
    }
    g_mouseThread = CreateThread(nullptr, 0, MouseThread, nullptr, 0, &g_mouseThreadId);
    if (!g_mouseThread) {
        Wh_Log(L"failed to start the mouse hook thread: %lu", GetLastError());
        CloseHandle(g_mouseReady);
        g_mouseReady = nullptr;
        return false;
    }
    WaitForSingleObject(g_mouseReady, 5000);
    CloseHandle(g_mouseReady);
    g_mouseReady = nullptr;
    return true;
}

static void StopMouseThread() {
    if (g_mouseThread) {
        PostThreadMessageW(g_mouseThreadId, WM_QUIT, 0, 0);
        if (WaitForSingleObject(g_mouseThread, 3000) == WAIT_TIMEOUT) {
            Wh_Log(L"mouse hook thread did not stop in time");
        }
        CloseHandle(g_mouseThread);
        g_mouseThread = nullptr;
    }
    g_mouseThreadId = 0;
    g_mouseHook = nullptr;
}

// ---------------------------------------------------------------------------
// Host window, tray menu, main thread
// ---------------------------------------------------------------------------

static void TogglePinMode() {
    SetPinMode(!g_pinMode.load());
}

// ---------------------------------------------------------------------------
// Global hotkeys
// ---------------------------------------------------------------------------

enum HotkeyAction {
    kHotkeyTogglePinMode = 0,
    kHotkeyPinUnderCursor,
    kHotkeyUnpinAll,
    kHotkeyActionCount,
};

struct HotkeyActionDef {
    const WCHAR* settingName;
    const WCHAR* label;
};

static const HotkeyActionDef kHotkeyActions[kHotkeyActionCount] = {
    {L"togglePinModeHotkey", L"Pin window mode"},
    {L"pinUnderCursorHotkey", L"Pin/unpin window under cursor"},
    {L"unpinAllHotkey", L"Unpin all windows"},
};

struct HotkeyBinding {
    bool registered = false;
    UINT mods = 0;
    UINT vk = 0;
};

static HotkeyBinding g_hotkeys[kHotkeyActionCount];
static std::wstring g_hotkeyLabels[kHotkeyActionCount];

static bool IsHotkeySpace(WCHAR ch) {
    return ch == L' ' || ch == L'\t' || ch == L'\r' || ch == L'\n';
}

static bool EqualsIgnoreCase(const WCHAR* a, size_t len, const WCHAR* b) {
    size_t bLen = wcslen(b);
    return len == bLen && _wcsnicmp(a, b, len) == 0;
}

static std::wstring TrimHotkeyText(const WCHAR* text) {
    if (!text) return std::wstring();
    const WCHAR* start = text;
    while (*start && IsHotkeySpace(*start)) ++start;
    const WCHAR* end = start + wcslen(start);
    while (end > start && IsHotkeySpace(end[-1])) --end;
    return std::wstring(start, (size_t)(end - start));
}

static bool IsModifierToken(const WCHAR* tok, size_t len, UINT* mod) {
    if (EqualsIgnoreCase(tok, len, L"ctrl") ||
        EqualsIgnoreCase(tok, len, L"control")) {
        *mod = MOD_CONTROL;
        return true;
    }
    if (EqualsIgnoreCase(tok, len, L"alt") ||
        EqualsIgnoreCase(tok, len, L"option")) {
        *mod = MOD_ALT;
        return true;
    }
    if (EqualsIgnoreCase(tok, len, L"shift")) {
        *mod = MOD_SHIFT;
        return true;
    }
    if (EqualsIgnoreCase(tok, len, L"win") ||
        EqualsIgnoreCase(tok, len, L"windows") ||
        EqualsIgnoreCase(tok, len, L"meta") ||
        EqualsIgnoreCase(tok, len, L"super")) {
        *mod = MOD_WIN;
        return true;
    }
    return false;
}

static bool ParseHotkeyKey(const WCHAR* tok, UINT* vk) {
    size_t len = wcslen(tok);

    if (len == 1) {
        WCHAR ch = tok[0];
        if (ch >= L'a' && ch <= L'z') {
            *vk = (UINT)towupper(ch);
            return true;
        }
        if (ch >= L'0' && ch <= L'9') {
            *vk = (UINT)ch;
            return true;
        }
    }

    // F1-F24.
    if (len >= 2 && len <= 3 && tok[0] == L'f') {
        int n = 0;
        bool digits = true;
        for (size_t i = 1; i < len; ++i) {
            if (tok[i] < L'0' || tok[i] > L'9') {
                digits = false;
                break;
            }
            n = n * 10 + (int)(tok[i] - L'0');
        }
        if (digits && n >= 1 && n <= 24) {
            *vk = VK_F1 + (UINT)(n - 1);
            return true;
        }
    }

    // Numpad0-Numpad9.
    if (len == 7 && wcsncmp(tok, L"numpad", 6) == 0 &&
        tok[6] >= L'0' && tok[6] <= L'9') {
        *vk = VK_NUMPAD0 + (UINT)(tok[6] - L'0');
        return true;
    }

    struct NamedKey {
        const WCHAR* name;
        UINT vk;
    };
    static const NamedKey kNamedKeys[] = {
        {L"space", VK_SPACE},
        {L"spacebar", VK_SPACE},
        {L"tab", VK_TAB},
        {L"enter", VK_RETURN},
        {L"return", VK_RETURN},
        {L"esc", VK_ESCAPE},
        {L"escape", VK_ESCAPE},
        {L"backspace", VK_BACK},
        {L"back", VK_BACK},
        {L"delete", VK_DELETE},
        {L"del", VK_DELETE},
        {L"insert", VK_INSERT},
        {L"ins", VK_INSERT},
        {L"home", VK_HOME},
        {L"end", VK_END},
        {L"pageup", VK_PRIOR},
        {L"pgup", VK_PRIOR},
        {L"pagedown", VK_NEXT},
        {L"pgdn", VK_NEXT},
        {L"up", VK_UP},
        {L"arrowup", VK_UP},
        {L"down", VK_DOWN},
        {L"arrowdown", VK_DOWN},
        {L"left", VK_LEFT},
        {L"arrowleft", VK_LEFT},
        {L"right", VK_RIGHT},
        {L"arrowright", VK_RIGHT},
        {L"printscreen", VK_SNAPSHOT},
        {L"prtsc", VK_SNAPSHOT},
        {L"prtscr", VK_SNAPSHOT},
        {L"pause", VK_PAUSE},
        {L"break", VK_CANCEL},
        {L"capslock", VK_CAPITAL},
        {L"caps", VK_CAPITAL},
        {L"numlock", VK_NUMLOCK},
        {L"scrolllock", VK_SCROLL},
        {L"scroll", VK_SCROLL},
        {L"apps", VK_APPS},
        {L"contextmenu", VK_APPS},
        {L"menu", VK_APPS},
        {L"numpadadd", VK_ADD},
        {L"numpadplus", VK_ADD},
        {L"add", VK_ADD},
        {L"numpadsubtract", VK_SUBTRACT},
        {L"numpadminus", VK_SUBTRACT},
        {L"subtract", VK_SUBTRACT},
        {L"numpadmultiply", VK_MULTIPLY},
        {L"multiply", VK_MULTIPLY},
        {L"numpaddivide", VK_DIVIDE},
        {L"divide", VK_DIVIDE},
        {L"numpaddecimal", VK_DECIMAL},
        {L"decimal", VK_DECIMAL},
        {L"semicolon", VK_OEM_1},
        {L"equals", VK_OEM_PLUS},
        {L"equal", VK_OEM_PLUS},
        {L"comma", VK_OEM_COMMA},
        {L"minus", VK_OEM_MINUS},
        {L"period", VK_OEM_PERIOD},
        {L"dot", VK_OEM_PERIOD},
        {L"slash", VK_OEM_2},
        {L"backtick", VK_OEM_3},
        {L"grave", VK_OEM_3},
        {L"leftbracket", VK_OEM_4},
        {L"lbracket", VK_OEM_4},
        {L"backslash", VK_OEM_5},
        {L"rightbracket", VK_OEM_6},
        {L"rbracket", VK_OEM_6},
        {L"quote", VK_OEM_7},
        {L"apostrophe", VK_OEM_7},
        {L"volumeup", VK_VOLUME_UP},
        {L"volumedown", VK_VOLUME_DOWN},
        {L"volumemute", VK_VOLUME_MUTE},
        {L"mute", VK_VOLUME_MUTE},
        {L"medianext", VK_MEDIA_NEXT_TRACK},
        {L"mediaprev", VK_MEDIA_PREV_TRACK},
        {L"mediastop", VK_MEDIA_STOP},
        {L"mediaplaypause", VK_MEDIA_PLAY_PAUSE},
    };
    for (const NamedKey& named : kNamedKeys) {
        if (wcscmp(tok, named.name) == 0) {
            *vk = named.vk;
            return true;
        }
    }
    return false;
}

// Parses a setting such as "Ctrl+Alt+P". Returns false for an invalid spec.
static bool ParseHotkey(const WCHAR* spec, UINT* outMods, UINT* outVk) {
    UINT mods = 0;
    UINT vk = 0;
    bool haveKey = false;

    const WCHAR* p = spec;
    for (;;) {
        const WCHAR* plus = wcschr(p, L'+');
        const WCHAR* end = plus ? plus : p + wcslen(p);
        while (p < end && IsHotkeySpace(*p)) ++p;
        const WCHAR* tokEnd = end;
        while (tokEnd > p && IsHotkeySpace(tokEnd[-1])) --tokEnd;
        if (p == tokEnd) return false;  // empty token

        size_t len = (size_t)(tokEnd - p);
        if (len >= 48) return false;
        WCHAR tok[48];
        for (size_t i = 0; i < len; ++i) {
            tok[i] = (WCHAR)towlower(p[i]);
        }
        tok[len] = 0;

        UINT mod = 0;
        if (IsModifierToken(tok, len, &mod)) {
            mods |= mod;
        } else if (haveKey) {
            return false;  // more than one non-modifier key
        } else if (ParseHotkeyKey(tok, &vk)) {
            haveKey = true;
        } else {
            return false;
        }

        if (!plus) break;
        p = plus + 1;
    }

    if (!haveKey) return false;
    // A key without a modifier would grab a normal typing key globally, so
    // only function keys are allowed without a modifier.
    if (mods == 0 && (vk < VK_F1 || vk > VK_F24)) return false;
    *outMods = mods;
    *outVk = vk;
    return true;
}

static void UnregisterHotkeys() {
    for (int i = 0; i < kHotkeyActionCount; ++i) {
        if (g_hotkeys[i].registered) {
            UnregisterHotKey(g_hostWnd, kHotkeyIdBase + i);
            g_hotkeys[i] = HotkeyBinding{};
        }
    }
}

static void ReloadHotkeys() {
    UnregisterHotkeys();
    if (!g_hostWnd) return;

    std::wstring problems;
    for (int i = 0; i < kHotkeyActionCount; ++i) {
        g_hotkeyLabels[i].clear();
        auto raw =
            WindhawkUtils::StringSetting::make(kHotkeyActions[i].settingName);
        std::wstring text = TrimHotkeyText(raw.get());

        if (text.empty()) {
            Wh_Log(L"hotkey for %s is disabled",
                   kHotkeyActions[i].label);
            continue;
        }

        UINT mods = 0;
        UINT vk = 0;
        if (!ParseHotkey(text.c_str(), &mods, &vk)) {
            Wh_Log(L"invalid hotkey for %s: %s",
                   kHotkeyActions[i].label, text.c_str());
            if (!problems.empty()) problems += L"\n";
            problems += text + L" (invalid)";
            continue;
        }

        int id = kHotkeyIdBase + i;
        if (!RegisterHotKey(g_hostWnd, id, mods | MOD_NOREPEAT, vk)) {
            DWORD err = GetLastError();
            Wh_Log(L"RegisterHotKey failed for %s (%s): %lu",
                   kHotkeyActions[i].label, text.c_str(), err);
            if (!problems.empty()) problems += L"\n";
            problems += text + (err == ERROR_HOTKEY_ALREADY_REGISTERED
                                    ? L" (already in use)"
                                    : L" (registration failed)");
            continue;
        }

        g_hotkeys[i].registered = true;
        g_hotkeys[i].mods = mods;
        g_hotkeys[i].vk = vk;
        g_hotkeyLabels[i] = text;
        Wh_Log(L"hotkey %s registered for %s", text.c_str(),
               kHotkeyActions[i].label);
    }

    if (!problems.empty()) {
        std::wstring message =
            L"Some hotkeys could not be registered:\n" + problems;
        ShowBalloon(L"DeskPins", message.c_str(), NIIF_WARNING);
    }
}

static void TogglePinUnderCursor() {
    POINT pt = {};
    if (!GetCursorPos(&pt)) return;
    HWND target = TargetWindowAt(pt);
    if (!target) return;
    if (g_pins.find(target) != g_pins.end()) {
        DestroyPin(target, true);
    } else {
        PinWindow(target, pt);
    }
}

static void HandleHotkeyAction(int action) {
    switch (action) {
        case kHotkeyTogglePinMode:
            TogglePinMode();
            break;
        case kHotkeyPinUnderCursor:
            TogglePinUnderCursor();
            break;
        case kHotkeyUnpinAll:
            UnpinAll();
            break;
    }
}

static void AppendHotkeyMenuItem(HMENU menu, UINT flags, UINT_PTR id,
                                 int action) {
    std::wstring label = kHotkeyActions[action].label;
    if (g_hotkeys[action].registered && !g_hotkeyLabels[action].empty()) {
        label += L"\t";
        label += g_hotkeyLabels[action];
    }
    AppendMenuW(menu, flags, id, label.c_str());
}

static void ShowTrayMenu(POINT pt) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendHotkeyMenuItem(menu,
                         MF_STRING | (g_pinMode.load() ? MF_CHECKED : 0), 1,
                         kHotkeyTogglePinMode);
    AppendHotkeyMenuItem(menu,
                         MF_STRING | (g_pins.empty() ? MF_GRAYED : 0), 2,
                         kHotkeyUnpinAll);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING | MF_GRAYED, 0, L"DeskPins for Windhawk");

    SetForegroundWindow(g_hostWnd);
    UINT cmd = (UINT)TrackPopupMenu(
        menu, TPM_RIGHTBUTTON | TPM_RETURNCMD | TPM_NONOTIFY, pt.x, pt.y, 0, g_hostWnd, nullptr);
    PostMessageW(g_hostWnd, WM_NULL, 0, 0);
    DestroyMenu(menu);

    if (cmd == 1) TogglePinMode();
    else if (cmd == 2) UnpinAll();
}

static LRESULT CALLBACK HostWndProc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (g_msgTaskbarCreated && msg == g_msgTaskbarCreated) {
        // Explorer restarted; re-add the tray icon.
        g_trayAdded = false;
        g_trayRetryAttempts = 0;
        CancelTrayRetry();
        if (!TryAddTrayIcon()) ScheduleTrayRetry();
        return 0;
    }

    switch (msg) {
        case WM_APP_TRAY: {
            // With NOTIFYICON_VERSION_4 the shell still sends the mouse
            // messages, and sends NIN_SELECT / NIN_KEYSELECT after
            // WM_LBUTTONUP and WM_CONTEXTMENU after WM_RBUTTONUP. Handle only
            // the v4 notifications, otherwise a click would toggle twice.
            UINT event = LOWORD(lp);
            if (g_trayVersion4) {
                if (event == NIN_SELECT || event == NIN_KEYSELECT) {
                    TogglePinMode();
                } else if (event == WM_CONTEXTMENU) {
                    POINT pt = {(int)(short)LOWORD(wp), (int)(short)HIWORD(wp)};
                    ShowTrayMenu(pt);
                }
            } else if (event == WM_LBUTTONUP) {
                TogglePinMode();
            } else if (event == WM_RBUTTONUP) {
                POINT pt = {};
                GetCursorPos(&pt);
                ShowTrayMenu(pt);
            }
            return 0;
        }

        case WM_APP_PIN_AT: {
            POINT pt = {};

            pt.x = (int)(short)LOWORD(lp);
            pt.y = (int)(short)HIWORD(lp);
            PinWindow((HWND)wp, pt);
            return 0;
        }

        case WM_APP_CANCEL:
            SetPinMode(false);
            return 0;

        case WM_APP_RELOAD_HOTKEYS:
            ReloadHotkeys();
            return 0;

        case WM_HOTKEY: {
            int action = (int)wp - kHotkeyIdBase;
            if (action >= 0 && action < kHotkeyActionCount) {
                HandleHotkeyAction(action);
            }
            return 0;
        }

        case WM_TIMER:
            if (wp == kMaintenanceTimerId) {
                MaintainPins();
            } else if (wp == kTrayRetryTimerId) {
                KillTimer(wnd, kTrayRetryTimerId);
                g_trayRetryScheduled = false;
                if (!TryAddTrayIcon()) ScheduleTrayRetry();
            }
            return 0;

        case WM_APP_QUIT:
            // Leave the window alive until MainThread finishes its teardown
            // (timers, hotkeys, tray icon, pins and window classes).
            PostQuitMessage(0);
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(wnd, msg, wp, lp);
}

static HANDLE g_mainThread = nullptr;
static HANDLE g_mainReady = nullptr;
static bool g_mainStartOk = false;

static DWORD WINAPI MainThread(LPVOID) {
    g_hinst = GetModuleHandleW(nullptr);
    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    // Restore the default cursor scheme in case a previous run left the pin cursor.
    SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);

    bool ok = true;

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = HostWndProc;
    wc.hInstance = g_hinst;
    wc.lpszClassName = kHostClass;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassExW(host) failed: %lu", GetLastError());
        ok = false;
    }

    if (ok) {
        WNDCLASSEXW pc = {};
        pc.cbSize = sizeof(pc);
        pc.lpfnWndProc = PinWndProc;
        pc.hInstance = g_hinst;
        pc.lpszClassName = kPinClass;
        if (!RegisterClassExW(&pc)) {
            Wh_Log(L"RegisterClassExW(pin) failed: %lu", GetLastError());
            UnregisterClassW(kHostClass, g_hinst);
            ok = false;
        }
    }

    if (ok) {
        // A hidden top-level tool window (not WS_VISIBLE, not a message-only
        // window): it receives the TaskbarCreated broadcast and can own the
        // tray context menu.
        g_hostWnd = CreateWindowExW(WS_EX_TOOLWINDOW, kHostClass, L"DeskPins",
                                    WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
                                    g_hinst, nullptr);
        if (!g_hostWnd) {
            Wh_Log(L"failed to create the host window: %lu", GetLastError());
            UnregisterClassW(kPinClass, g_hinst);
            UnregisterClassW(kHostClass, g_hinst);
            ok = false;
        }
    }

    g_mainStartOk = ok;
    if (g_mainReady) SetEvent(g_mainReady);
    if (!ok) {
        return 0;
    }

    StartMouseThread();
    TryAddTrayIcon();
    if (!g_trayAdded) ScheduleTrayRetry();
    ReloadHotkeys();
    Wh_Log(L"started");

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    // Teardown. The host window is still alive here: WM_APP_QUIT only posted
    // WM_QUIT, so timers, hotkeys, the tray icon and pins can be cleaned up
    // using a valid window.
    CancelTrayRetry();
    UnregisterHotkeys();
    SetPinMode(false);
    StopMouseThread();
    UnpinAll();
    if (g_maintenanceTimerActive) {
        KillTimer(g_hostWnd, kMaintenanceTimerId);
        g_maintenanceTimerActive = false;
    }
    UninstallPinTracking();
    RemoveTrayIcon();
    if (IsWindow(g_hostWnd)) DestroyWindow(g_hostWnd);
    g_hostWnd = nullptr;
    CleanupPinImages();
    if (g_trayIcon) {
        if (g_trayIconOwned) DestroyIcon(g_trayIcon);
        g_trayIcon = nullptr;
        g_trayIconOwned = false;
    }
    UnregisterClassW(kPinClass, g_hinst);
    UnregisterClassW(kHostClass, g_hinst);
    Wh_Log(L"stopped");
    return 0;
}

// ----- Tool mod lifecycle -----

BOOL WhTool_ModInit() {
    Wh_Log(L"initializing");
    g_mainReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_mainReady) {
        g_mainThread = CreateThread(nullptr, 0, MainThread, nullptr, 0, nullptr);
    }
    if (!g_mainThread) {
        Wh_Log(L"failed to start the main thread");
        if (g_mainReady) CloseHandle(g_mainReady);
        g_mainReady = nullptr;
        return FALSE;
    }
    WaitForSingleObject(g_mainReady, INFINITE);
    CloseHandle(g_mainReady);
    g_mainReady = nullptr;
    if (!g_mainStartOk) {
        WaitForSingleObject(g_mainThread, INFINITE);
        CloseHandle(g_mainThread);
        g_mainThread = nullptr;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"settings changed");
    if (g_hostWnd) {
        PostMessageW(g_hostWnd, WM_APP_RELOAD_HOTKEYS, 0, 0);
    }
}

void WhTool_ModUninit() {
    Wh_Log(L"unloading");
    if (g_hostWnd) {
        PostMessageW(g_hostWnd, WM_APP_QUIT, 0, 0);
    }
    if (g_mainThread) {
        WaitForSingleObject(g_mainThread, INFINITE);
        CloseHandle(g_mainThread);
        g_mainThread = nullptr;
    }
    Wh_Log(L"unloaded");
}

// clang-format off
////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
// clang-format on
