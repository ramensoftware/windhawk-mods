// ==WindhawkMod==
// @id              fluid-zoom
// @name            Fluid-Zoom
// @description     Smooth fullscreen zoom for Windows using Alt, Shift, Caps Lock, or Win + Scroll, or touchpad pinch. Stay fully interactive while zoomed. Inspired by the macOS zoom experience.
// @version         1.2.0
// @author          Gaurav Nehra
// @github          https://github.com/gauravrocks009
// @include         windhawk.exe
// @compilerOptions -lshell32 -lgdi32 -lhid
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Fluid-Zoom

A smooth, system-wide screen magnifier for Windows with touchpad pinch gestures and mouse wheel zoom. It brings macOS zoom capabilities to Windows.

![Fluid Zoom Demo](https://raw.githubusercontent.com/gauravrocks009/Windhawk-Fluid-Zoom/main/images/demo.gif)

## Features
- System-wide zooming across all Windows applications.
- Native touchpad pinch gesture support.
- Mouse wheel zoom support.
- Hardware-accelerated rendering using the Windows Magnification API.
- Cursor-centered zoom that follows your mouse.
- Fully interactive while zoomed (click, type, drag, scroll normally).

## Controls
| Action | Shortcut |
|----------|-----------|
| Zoom In | Hold Modifier Key + Pinch Out (spread fingers) / Mouse Wheel Up |
| Zoom Out | Hold Modifier Key + Pinch In / Mouse Wheel Down |
| Reset Zoom | `Esc` |

## Settings Explained

**Modifier Key**
The keyboard key required to activate the zoom controls. Options include Alt, Shift, Caps Lock, or Win.

**Zoom Speed (%)**
Controls how much the zoom level changes with each pinch gesture or mouse wheel step. Lower values provide finer control, while higher values zoom faster.

**Max Zoom Level**
Limits how far the screen can be magnified.

**Responsiveness**
Controls how quickly the zoom animation settles. Lower values (e.g., 5) create longer, more cinematic transitions. Higher values (e.g., 100) make zooming feel instantaneous.

**Smooth Edges**
Uses Windows' built-in anti-aliasing to smooth jagged edges while zoomed.
- **Unchecked (Disabled):** Sharper pixels and crisp text. Ideal for coding and reading.
- **Checked (Enabled):** Smoother visuals. Better for images, videos, and presentations.

**Integer Zoom Only**
Restricts the zoom to whole-number magnification levels (e.g., 2x, 3x, 4x) for precise pixel scaling.

**Touchpad Pinch Zoom**
Enables two-finger pinch zoom on Windows Precision Touchpads while the modifier key is held (requires **Touchpad scroll support**).

**Vendor Touchpad Pinch Without Modifier**
Disabled by default. Allows vendor-driver touchpads that emit injected `Ctrl + Wheel` events to zoom the screen even without holding the modifier key. Leave off if you use remote-control, key-remapping, or mouse software that injects `Ctrl + Wheel`.

**Touchpad Scroll Support**
Allows modifier + two-finger touchpad scrolling (and Precision Touchpad pinch) to zoom by temporarily placing an invisible overlay over the screen while the modifier is held. Only activates when a Precision Touchpad is detected.

## Standalone Application
I have also converted this mod into a standalone application for Windows. It is extremely lightweight and uses less than 50MBs of RAM!
Here is the link for it:
[Fluid-Zoom Standalone](https://github.com/gauravrocks009/Fluid-Zoom/)

![Fluid Zoom Settings](https://raw.githubusercontent.com/gauravrocks009/Windhawk-Fluid-Zoom/main/images/settings.png)

## Support the Project
If you like this mod, please star it on GitHub!

If you experience any issues, please open a ticket here: [GitHub Issues](https://github.com/gauravrocks009/Windhawk-Fluid-Zoom/issues)

Check out other amazing projects: [gauravrocks009 on GitHub](https://github.com/gauravrocks009)
*/

// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- modifierKey: alt
  $name: Modifier Key
  $description: Hold this key while scrolling to zoom
  $options:
  - alt: Alt
  - shift: Shift
  - caps_lock: Caps Lock
  - win: Win
- zoomStep: 15
  $name: Zoom Speed (%)
  $description: How much each scroll notch zooms (5 = subtle, 100 = dramatic)
- maxZoom: 20
  $name: Max Zoom Level
  $description: Maximum zoom multiplier (2 - 50)
- animSpeed: 45
  $name: Responsiveness
  $description: "Animation speed (5 = cinematic, 100 = instant)."
- smoothEdges: false
  $name: Smooth edges
  $description: Sharp/pixelated (best for coding) when off, soft/blurry (best for media) when on.
- integerSnap: false
  $name: Integer zoom only
  $description: Snap the zoom level to whole multipliers (2x, 3x, 4x...).
- pinchZoom: true
  $name: Touchpad pinch zoom
  $description: "Pinch on Windows Precision Touchpads zooms the whole screen while the modifier key is held (needs Touchpad scroll support)."
- vendorPinchWithoutModifier: false
  $name: Vendor touchpad pinch without modifier
  $description: "Allows vendor-driver touchpads that send injected Ctrl + wheel to zoom the whole screen without holding the modifier. Warning: this can also hijack Ctrl + wheel from remote-control, remapping, or mouse software."
- touchpadScroll: true
  $name: Touchpad scroll support
  $description: Lets modifier + two-finger touchpad scroll zoom, by covering the screen with an invisible window while the modifier is held (only active when a Precision Touchpad is present).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <hidusage.h>
#include <hidpi.h>
#include <cmath>
#include <cstdlib>
#include <cwchar>
#include <vector>
#include <windhawk_utils.h>

// ---- touchpad core begin: no Windhawk calls in here ----
#define PTP_MAX_SLOTS     10
#define PINCH_MIN_DIST    0.05   // touchpad widths; two fingers closer than this are a sensor glitch
#define PINCH_DEADZONE    0.06   // relative distance change before two fingers count as a pinch, not a scroll
#define PINCH_MAX_STEP    0.4    // largest ln(distance) change accepted between two frames
#define PINCH_WHEEL_PER_E 840.0  // wheel units per e-fold of finger distance: about 1:1 at the default Zoom Speed

static const USAGE kPageGeneric = 0x01, kPageDigitizer = 0x0D;
static const USAGE kUsageX = 0x30, kUsageY = 0x31, kUsageTip = 0x42, kUsageContactId = 0x51, kUsageContactCount = 0x54;

struct PtpContact { int id; double x, y; bool tip; };

struct PtpLayout {
    PHIDP_PREPARSED_DATA pp;
    USHORT slotLink[PTP_MAX_SLOTS];  // one link collection per finger slot in a report
    int    slots;
    USHORT countLink;
    LONG   xMin, yMin;
    double xScale, yScale;           // logical units to touchpad widths, physically square in both axes
};

struct PtpFrame { PtpContact c[PTP_MAX_SLOTS]; int n, expected; };

struct PinchState { bool tracking, engaged; int id0, id1; double d0, dPrev, acc; };

static bool PtpLoadLayout(PtpLayout &L, PHIDP_PREPARSED_DATA pp) {
    L = {};
    L.pp = pp;
    HIDP_CAPS caps;
    if (HidP_GetCaps(pp, &caps) != HIDP_STATUS_SUCCESS || caps.NumberInputValueCaps > 128) return false;
    HIDP_VALUE_CAPS vc[128];
    USHORT n = caps.NumberInputValueCaps;
    if (HidP_GetValueCaps(HidP_Input, vc, &n, pp) != HIDP_STATUS_SUCCESS) return false;
    const HIDP_VALUE_CAPS *xc = nullptr, *yc = nullptr;
    bool hasCount = false;
    for (USHORT i = 0; i < n; i++) {
        USAGE u = vc[i].IsRange ? vc[i].Range.UsageMin : vc[i].NotRange.Usage;
        if (vc[i].UsagePage == kPageDigitizer && u == kUsageContactId) {
            bool dup = false;
            for (int s = 0; s < L.slots; s++) dup |= L.slotLink[s] == vc[i].LinkCollection;
            if (!dup && L.slots < PTP_MAX_SLOTS) L.slotLink[L.slots++] = vc[i].LinkCollection;
        } else if (vc[i].UsagePage == kPageDigitizer && u == kUsageContactCount) {
            L.countLink = vc[i].LinkCollection; hasCount = true;
        } else if (vc[i].UsagePage == kPageGeneric && u == kUsageX && !xc) {
            xc = &vc[i];
        } else if (vc[i].UsagePage == kPageGeneric && u == kUsageY && !yc) {
            yc = &vc[i];
        }
    }
    if (!L.slots || !hasCount || !xc || !yc) return false;
    LONG xr = xc->LogicalMax - xc->LogicalMin, yr = yc->LogicalMax - yc->LogicalMin;
    LONG xp = xc->PhysicalMax - xc->PhysicalMin, yp = yc->PhysicalMax - yc->PhysicalMin;
    if (xr <= 0 || yr <= 0) return false;
    L.xMin = xc->LogicalMin; L.yMin = yc->LogicalMin;
    L.xScale = 1.0 / xr;
    L.yScale = (xp > 0 && yp > 0) ? (double)yp / xp / yr : 1.0 / xr;
    return true;
}

// Fails on reports of another report ID (the touchpad's mouse-mode or vendor reports).
static bool PtpParseReport(const PtpLayout &L, BYTE *report, ULONG len, int &count, PtpContact *out, int &n) {
    n = 0;
    ULONG v, id, x, y;
    if (HidP_GetUsageValue(HidP_Input, kPageDigitizer, L.countLink, kUsageContactCount, &v, L.pp, (PCHAR)report, len) != HIDP_STATUS_SUCCESS)
        return false;
    count = (int)v;
    for (int s = 0; s < L.slots; s++) {
        USHORT link = L.slotLink[s];
        if (HidP_GetUsageValue(HidP_Input, kPageDigitizer, link, kUsageContactId, &id, L.pp, (PCHAR)report, len) != HIDP_STATUS_SUCCESS ||
            HidP_GetUsageValue(HidP_Input, kPageGeneric, link, kUsageX, &x, L.pp, (PCHAR)report, len) != HIDP_STATUS_SUCCESS ||
            HidP_GetUsageValue(HidP_Input, kPageGeneric, link, kUsageY, &y, L.pp, (PCHAR)report, len) != HIDP_STATUS_SUCCESS)
            return false;
        USAGE usages[16];
        ULONG nu = 16;
        bool tip = false;
        if (HidP_GetUsages(HidP_Input, kPageDigitizer, link, usages, &nu, L.pp, (PCHAR)report, len) == HIDP_STATUS_SUCCESS)
            for (ULONG i = 0; i < nu; i++) tip |= usages[i] == kUsageTip;
        out[n++] = {(int)id, ((LONG)x - L.xMin) * L.xScale, ((LONG)y - L.yMin) * L.yScale, tip};
    }
    return true;
}

// Hybrid-mode touchpads spread one frame over several reports; only the first one carries the contact count.
static bool PtpFrameAdd(PtpFrame &f, int count, const PtpContact *c, int n) {
    if (count > 0) { f.n = 0; f.expected = count < PTP_MAX_SLOTS ? count : PTP_MAX_SLOTS; }
    for (int i = 0; i < n && f.n < f.expected; i++) f.c[f.n++] = c[i];
    if (!f.expected || f.n < f.expected) return false;
    f.expected = 0;
    return true;
}

// Feeds one complete frame and returns the wheel delta to zoom by (fingers moving apart = positive = zoom in).
// Only exactly two touching fingers with the same contact IDs make a gesture; anything else ends it.
static int PinchUpdate(PinchState &s, const PtpContact *c, int n) {
    const PtpContact *a = nullptr, *b = nullptr;
    int touching = 0;
    for (int i = 0; i < n; i++) {
        if (!c[i].tip) continue;
        if (!a) a = &c[i]; else if (!b) b = &c[i];
        touching++;
    }
    double d = touching == 2 ? std::hypot(a->x - b->x, a->y - b->y) : 0.0;
    if (touching != 2 || d < PINCH_MIN_DIST) { s = {}; return 0; }
    int lo = a->id < b->id ? a->id : b->id, hi = a->id < b->id ? b->id : a->id;
    if (!s.tracking || lo != s.id0 || hi != s.id1) {
        s = {true, false, lo, hi, d, d, 0.0};
        return 0;
    }
    if (!s.engaged) {
        if (std::fabs(std::log(d / s.d0)) < std::log1p(PINCH_DEADZONE)) return 0;
        s.engaged = true;  // dPrev is still d0, so the movement inside the dead zone counts too
    }
    double r = std::fmax(-PINCH_MAX_STEP, std::fmin(PINCH_MAX_STEP, std::log(d / s.dPrev)));
    s.dPrev = d;
    s.acc += r * PINCH_WHEEL_PER_E;
    int out = (int)s.acc;
    s.acc -= out;
    return out;
}
// ---- touchpad core end ----

// All zoom/input state below is only touched by the zoom thread: low-level hooks
// run on the thread that installed them, and the thread is stopped before settings reload.

typedef BOOL (WINAPI *FnMagInit)(void);
typedef BOOL (WINAPI *FnMagUninit)(void);
typedef BOOL (WINAPI *FnMagSetFST)(float, int, int);
typedef BOOL (WINAPI *FnMagSetSmoothing)(BOOL);

static HMODULE           g_hMagDll         = NULL;
static FnMagInit         g_MagInit         = NULL;
static FnMagUninit       g_MagUninit       = NULL;
static FnMagSetFST       g_MagSetFST       = NULL;
static FnMagSetSmoothing g_MagSetSmoothing = NULL;

static bool LoadMagnificationAPI() {
    g_hMagDll = LoadLibraryExW(L"Magnification.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_hMagDll) return false;
    g_MagInit         = (FnMagInit)        GetProcAddress(g_hMagDll, "MagInitialize");
    g_MagUninit       = (FnMagUninit)      GetProcAddress(g_hMagDll, "MagUninitialize");
    g_MagSetFST       = (FnMagSetFST)      GetProcAddress(g_hMagDll, "MagSetFullscreenTransform");
    g_MagSetSmoothing = (FnMagSetSmoothing)GetProcAddress(g_hMagDll, "MagSetFullscreenUseBitmapSmoothing");
    if (!g_MagInit || !g_MagUninit || !g_MagSetFST) {
        FreeLibrary(g_hMagDll); g_hMagDll = NULL; return false;
    }
    return true;
}

#define ZEPS 0.003f
#define TIMER_ANIM     1
#define TIMER_RESHOW   2
#define TIMER_GUARD    3
#define WM_APP_OVERLAY (WM_APP + 1)  // wParam: 1=show, 0=hide
#define WM_APP_TICK    (WM_APP + 2)
#define INPUT_TAG      ((ULONG_PTR)0x465A4531)  // marks input we inject so our hooks skip it
#define PINCH_WINDOW_MS 500
#define MASK_VK        0xE8  // unassigned virtual key used to mask Alt/Win release without triggering Ctrl shortcuts

static const wchar_t kOverlayClass[] = L"FluidZoom_Overlay";

static float  g_zCur = 1.0f;
static float  g_zTgt = 1.0f;
static POINT  g_ptLast = {-1, -1};
static float  g_zLast = 0.0f;
static LONGLONG g_qpcLast = 0;
static LONGLONG g_qpcFreq = 1;
static int    g_iWheelAcc = 0;

static HWND     g_hOverlay   = NULL;
static HANDLE   g_hThread    = NULL;
static HANDLE   g_hReady     = NULL;
static UINT_PTR g_uAnimTimer = 0;
static HHOOK    g_hKbdHook   = NULL;
static HHOOK    g_hMouseHook = NULL;
static HCURSOR  g_hCursor    = NULL;  // cursor of the app under the overlay when it was shown

static bool  g_bModHeld      = false;
static bool  g_bModUsed      = false;  // a zoom happened during this modifier hold
static bool  g_bOverlayShown = false;
static bool  g_bHasPtp       = false;
static bool  g_bAltGrPending = false;
static DWORD g_dwAltGrTime   = 0;
static bool  g_bPinchCtrl    = false;  // injected Ctrl is down (touchpad pinch candidate)
static bool  g_bPinchActive  = false;  // a wheel confirmed the pinch during this Ctrl press
static bool  g_bPinchLogged  = false;
static bool  g_bMagFailLogged = false;
static DWORD g_dwPinchTime   = 0;

static int   g_iModVK   = VK_MENU;    // VK_MENU, VK_SHIFT, VK_CAPITAL, or VK_LWIN (covers both Win keys)
static float g_fStep    = 1.15f;
static float g_fMaxZoom = 20.0f;
static float g_fLerp    = 0.45f;
static bool  g_bSmooth  = false;
static bool  g_bSnap    = false;
static bool  g_bPinchZoom = true;
static bool  g_bVendorPinchNoMod = false;
static bool  g_bTouchpadScroll = true;

#define PTP_MAX_DEVICES 4
#define PTP_LOG_REPORTS 60   // raw touchpad reports logged per mod load, counted only while the modifier is held
#define PINCH_HOLD_MS   150  // a pinch whose last frame is older than this no longer blocks scroll-zoom

struct PtpDevice { HANDLE h; BYTE *data; PtpLayout L; PtpFrame f; };  // data == NULL: not a usable touchpad
static PtpDevice  g_ptp[PTP_MAX_DEVICES];
static int        g_nPtp = 0;
static bool       g_bRawInput = false;
static DWORD      g_dwRawInputFlags = 0;
static PinchState g_pinch = {};
static DWORD      g_dwPinchTick = 0;
static int        g_iPinchSum = 0;
static int        g_iPtpLogLeft = 0;

static HMODULE SelfModule() {
    HMODULE h = NULL;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&SelfModule, &h);
    return h;
}

static bool HasPrecisionTouchpad() {
    UINT n = 0;
    if (GetRawInputDeviceList(nullptr, &n, sizeof(RAWINPUTDEVICELIST)) != 0 || !n) return false;
    std::vector<RAWINPUTDEVICELIST> list(n);
    n = GetRawInputDeviceList(list.data(), &n, sizeof(RAWINPUTDEVICELIST));
    if (n == (UINT)-1) return false;
    for (UINT i = 0; i < n; i++) {
        if (list[i].dwType != RIM_TYPEHID) continue;
        RID_DEVICE_INFO info = {sizeof(info)};
        UINT size = sizeof(info);
        if (GetRawInputDeviceInfoW(list[i].hDevice, RIDI_DEVICEINFO, &info, &size) != (UINT)-1 &&
            info.hid.usUsagePage == 0x0D && info.hid.usUsage == 0x05)
            return true;
    }
    return false;
}

static void UpdateRawInputRegistration() {
    if (!g_hOverlay) return;
    // Stay registered for arrival/removal notifications; reports only arrive with RIDEV_INPUTSINK,
    // since the overlay never becomes the foreground window.
    bool reports = g_bPinchZoom && g_bTouchpadScroll && g_bHasPtp;
    DWORD flags = RIDEV_DEVNOTIFY | (reports ? RIDEV_INPUTSINK : 0);
    if (g_bRawInput && flags == g_dwRawInputFlags) return;  // unchanged: registering again may re-send arrivals
    RAWINPUTDEVICE rid = {0x0D, 0x05, flags, g_hOverlay};
    g_bRawInput = RegisterRawInputDevices(&rid, 1, sizeof(rid)) != FALSE;
    if (g_bRawInput) g_dwRawInputFlags = flags;
    else Wh_Log(L"[PTP] RegisterRawInputDevices failed: %lu", GetLastError());
}

static bool KeyDown(int vk) { return GetAsyncKeyState(vk) < 0; }

static bool AnyMouseButtonDown() {
    return KeyDown(VK_LBUTTON) || KeyDown(VK_RBUTTON) || KeyDown(VK_MBUTTON) ||
           KeyDown(VK_XBUTTON1) || KeyDown(VK_XBUTTON2);
}

static bool IsModVk(DWORD vk) {
    switch (g_iModVK) {
        case VK_MENU:    return vk == VK_MENU || vk == VK_LMENU || vk == VK_RMENU;
        case VK_SHIFT:   return vk == VK_SHIFT || vk == VK_LSHIFT || vk == VK_RSHIFT;
        case VK_CAPITAL: return vk == VK_CAPITAL;
        default:         return vk == VK_LWIN || vk == VK_RWIN;
    }
}

// The key-up can be missed (Win+L, secure desktop, elevated foreground window), so trust the physical state.
static bool ModHeld() {
    if (!g_bModHeld) return false;
    bool phys = (g_iModVK == VK_LWIN) ? (KeyDown(VK_LWIN) || KeyDown(VK_RWIN)) : KeyDown(g_iModVK);
    if (!phys) {
        g_bModHeld = false;
        if (g_hOverlay) PostMessageW(g_hOverlay, WM_APP_OVERLAY, 0, 0);
    }
    return phys;
}

// Vendor-driver touchpads send an injected Ctrl press around wheel events.
static bool PinchWheel(DWORD time) {
    if (!g_bVendorPinchNoMod || !g_bPinchCtrl) return false;
    if (!g_bPinchActive && time - g_dwPinchTime > PINCH_WINDOW_MS) {
        if (!g_bPinchLogged) {
            g_bPinchLogged = true;
            Wh_Log(L"Injected Ctrl + wheel %lu ms apart, not treated as pinch", time - g_dwPinchTime);
        }
        return false;
    }
    if (!g_bPinchActive) Wh_Log(L"Vendor pinch zoom started");
    g_bPinchActive = true;
    return true;
}

static void SendTagged(INPUT *in, UINT n) {
    for (UINT i = 0; i < n; i++) {
        if (in[i].type == INPUT_MOUSE) in[i].mi.dwExtraInfo = INPUT_TAG;
        else                           in[i].ki.dwExtraInfo = INPUT_TAG;
    }
    SendInput(n, in, sizeof(INPUT));
}

// Releasing Win (or Alt) alone opens Start (or the menu bar); tapping an unassigned key masks it cleanly.
static void SendDummyTap() {
    INPUT in[2] = {};
    in[0].type = in[1].type = INPUT_KEYBOARD;
    in[0].ki.wVk = in[1].ki.wVk = MASK_VK;
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendTagged(in, 2);
}

static void StartAnim() {
    if (g_uAnimTimer || !g_hOverlay) return;
    g_uAnimTimer = SetTimer(g_hOverlay, TIMER_ANIM, 16, NULL);
    g_qpcLast = 0;
}

static void ApplyZoomDelta(short delta) {
    float t = g_zTgt;
    if (g_bSnap) {
        // High-resolution wheels and touchpads split a notch into small deltas; step once per full notch.
        if ((g_iWheelAcc < 0) != (delta < 0)) g_iWheelAcc = 0;
        g_iWheelAcc += delta;
        if (std::abs(g_iWheelAcc) < WHEEL_DELTA) return;
        g_iWheelAcc = 0;
        t = (delta > 0) ? (std::floor(t) + 1.0f) : (std::ceil(t) - 1.0f);
    } else {
        t *= std::pow(g_fStep, (float)delta / WHEEL_DELTA);
    }
    g_zTgt = std::fmin(std::fmax(t, 1.0f), g_fMaxZoom);
    StartAnim();
    if (g_hOverlay) PostMessageW(g_hOverlay, WM_APP_TICK, 0, 0);
}

static void AnimTick() {
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    float dt = g_qpcLast ? (float)(now.QuadPart - g_qpcLast) / (float)g_qpcFreq : 1.0f / 60.0f;
    g_qpcLast = now.QuadPart;
    dt = std::fmin(dt, 0.1f);

    // g_fLerp is the fraction covered per 60 Hz frame; scale it to the real frame time.
    float a = 1.0f - std::pow(1.0f - g_fLerp, dt * 60.0f);
    float diff = g_zTgt - g_zCur;
    if (std::fabs(diff) > ZEPS) g_zCur += diff * a;
    else                        g_zCur = g_zTgt;

    // The target is kept: sub-threshold steps from slow pinches and fine wheels have to add up to a visible zoom.
    if (g_zCur < 1.0f + ZEPS && g_zTgt < 1.0f + ZEPS) {
        g_zCur = 1.0f;
        g_MagSetFST(1.0f, 0, 0);
        if (g_uAnimTimer) { KillTimer(g_hOverlay, TIMER_ANIM); g_uAnimTimer = 0; }
        g_ptLast.x = -1; g_zLast = 0;
        return;
    }

    POINT c;
    bool gotPos = GetCursorPos(&c) != FALSE;  // fails on the secure desktop (lock screen, UAC)
    if (!gotPos || (std::fabs(g_zCur - g_zLast) <= 0.001f && c.x == g_ptLast.x && c.y == g_ptLast.y)) {
        // Idle: the mouse hook's StartAnim() resumes on the next move.
        if (g_zCur == g_zTgt && g_uAnimTimer) { KillTimer(g_hOverlay, TIMER_ANIM); g_uAnimTimer = 0; }
        return;
    }
    g_ptLast = c; g_zLast = g_zCur;

    // The offset is the source point shown at the primary monitor's top-left, so screen s shows
    // source ox + s/z (MagSetFullscreenTransform docs). ox = c*f keeps the cursor's point fixed,
    // and [vx*f, (vx+vw)*f] is exactly the range where the view stays inside the virtual screen.
    float f = 1.0f - 1.0f / g_zCur;
    int vx = GetSystemMetrics(SM_XVIRTUALSCREEN);
    int vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    float ox = std::fmin(std::fmax((float)c.x * f, (float)vx * f), (float)(vx + vw) * f);
    float oy = std::fmin(std::fmax((float)c.y * f, (float)vy * f), (float)(vy + vh) * f);

    if (!g_MagSetFST(g_zCur, (int)ox, (int)oy) && !g_bMagFailLogged) {
        g_bMagFailLogged = true;
        Wh_Log(L"MagSetFullscreenTransform(%d/1000, %d, %d) failed: %lu", (int)(g_zCur * 1000), (int)ox, (int)oy, GetLastError());
    }
}

// The overlay stays hidden unless the modifier is held on a system with a Precision Touchpad.
static void ShowOverlay() {
    if (g_bOverlayShown || !g_hOverlay || !g_bTouchpadScroll || !g_bHasPtp) return;
    CURSORINFO ci = {};
    ci.cbSize = sizeof(ci);
    g_hCursor = GetCursorInfo(&ci) && ci.hCursor ? ci.hCursor : LoadCursorW(NULL, IDC_ARROW);
    g_bOverlayShown = true;
    SetWindowPos(g_hOverlay, HWND_TOPMOST,
                 GetSystemMetrics(SM_XVIRTUALSCREEN), GetSystemMetrics(SM_YVIRTUALSCREEN),
                 GetSystemMetrics(SM_CXVIRTUALSCREEN), GetSystemMetrics(SM_CYVIRTUALSCREEN),
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SetTimer(g_hOverlay, TIMER_GUARD, 100, NULL);
}

static void HideOverlay() {
    if (!g_bOverlayShown || !g_hOverlay) return;
    g_bOverlayShown = false;
    KillTimer(g_hOverlay, TIMER_GUARD);
    ShowWindow(g_hOverlay, SW_HIDE);
}

static void OnZoomInput(short delta, bool viaModifier) {
    if (viaModifier) g_bModUsed = true;
    ApplyZoomDelta(delta);
}

// Hooks must return fast: they only update state, post messages and set timers.
LRESULT CALLBACK LLKbdProc(int nCode, WPARAM wp, LPARAM lp) {
    if (nCode == HC_ACTION) {
        KBDLLHOOKSTRUCT *k = (KBDLLHOOKSTRUCT*)lp;
        if (k->dwExtraInfo == INPUT_TAG) return CallNextHookEx(NULL, nCode, wp, lp);
        bool down = (wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN);

        // On AltGr layouts, right Alt arrives right after a synthetic left Ctrl with scanCode 0x21D.
        if (k->vkCode == VK_LCONTROL && down && k->scanCode == 0x21D) {
            g_bAltGrPending = true;
            g_dwAltGrTime = k->time;
        }

        if (IsModVk(k->vkCode)) {
            if (g_iModVK == VK_MENU && k->vkCode == VK_RMENU && g_bAltGrPending && (k->time - g_dwAltGrTime < 50)) {
                g_bAltGrPending = false;
                return CallNextHookEx(NULL, nCode, wp, lp);
            }
            if (k->vkCode == VK_RMENU && !down) {
                g_bAltGrPending = false;
            }

            // ModHeld() reads the state from before this event: still down on auto-repeat, up after a missed
            // key-up, where a stale g_bModUsed would otherwise keep the next plain Win tap from opening Start.
            if (down && !ModHeld()) {
                g_bModHeld = true;
                g_bModUsed = false;
                if (g_hOverlay) PostMessageW(g_hOverlay, WM_APP_OVERLAY, 1, 0);
            } else if (!down && g_bModHeld) {
                g_bModHeld = false;
                if (g_hOverlay) PostMessageW(g_hOverlay, WM_APP_OVERLAY, 0, 0);
                if (g_bModUsed && g_iModVK == VK_CAPITAL) {
                    // Undo the Caps Lock toggle from key-down and swallow the original release.
                    INPUT in[3] = {};
                    for (INPUT &i : in) {
                        i.type = INPUT_KEYBOARD;
                        i.ki.wVk = VK_CAPITAL;
                        i.ki.dwExtraInfo = INPUT_TAG;
                    }
                    in[0].ki.dwFlags = in[2].ki.dwFlags = KEYEVENTF_KEYUP;
                    if (SendInput(3, in, sizeof(INPUT)) == 3) return 1;
                }
                // Auto-repeat re-sends Win-down, so the tap has to come right before the release.
                if (g_bModUsed && (g_iModVK == VK_MENU || g_iModVK == VK_LWIN)) SendDummyTap();
            }
        }

        if (k->vkCode == VK_CONTROL || k->vkCode == VK_LCONTROL || k->vkCode == VK_RCONTROL) {
            if (down && (k->flags & LLKHF_INJECTED)) {
                if (!g_bPinchCtrl) {
                    g_bPinchCtrl = true; g_bPinchActive = false; g_bPinchLogged = false;
                    g_dwPinchTime = k->time;
                    if (g_bVendorPinchNoMod) Wh_Log(L"Injected Ctrl down (pinch candidate)");
                }
            } else if (!down) {
                g_bPinchCtrl = g_bPinchActive = false;
            }
        }

        if (k->vkCode == VK_ESCAPE && down && g_zTgt > 1.0f + ZEPS) {
            g_zTgt = 1.0f;
            StartAnim();
        }
    }
    return CallNextHookEx(NULL, nCode, wp, lp);
}

LRESULT CALLBACK LLMouseProc(int nCode, WPARAM wp, LPARAM lp) {
    if (nCode == HC_ACTION) {
        MSLLHOOKSTRUCT *m = (MSLLHOOKSTRUCT*)lp;
        if (m->dwExtraInfo == INPUT_TAG) return CallNextHookEx(NULL, nCode, wp, lp);

        if (wp == WM_MOUSEWHEEL) {
            short delta = (short)HIWORD(m->mouseData);
            if (ModHeld())           { OnZoomInput(delta, true);  return 1; }
            if (PinchWheel(m->time)) { OnZoomInput(delta, false); return 1; }
        }

        if (wp == WM_MOUSEMOVE && g_zCur > 1.0f + ZEPS) StartAnim();
    }
    return CallNextHookEx(NULL, nCode, wp, lp);
}

static PtpDevice *FindPtpDevice(HANDLE h) {
    for (int i = 0; i < g_nPtp; i++) if (g_ptp[i].h == h) return &g_ptp[i];
    if (g_nPtp == PTP_MAX_DEVICES) return NULL;
    PtpDevice *d = &g_ptp[g_nPtp++];
    *d = {};
    d->h = h;
    UINT size = 0;
    if (GetRawInputDeviceInfoW(h, RIDI_PREPARSEDDATA, NULL, &size) != 0 || !size ||
        !(d->data = (BYTE *)HeapAlloc(GetProcessHeap(), 0, size)) ||
        GetRawInputDeviceInfoW(h, RIDI_PREPARSEDDATA, d->data, &size) == (UINT)-1 ||
        !PtpLoadLayout(d->L, (PHIDP_PREPARSED_DATA)d->data)) {
        Wh_Log(L"[PTP] device %p: no usable touchpad layout (error %lu)", h, GetLastError());
        if (d->data) HeapFree(GetProcessHeap(), 0, d->data);
        d->data = NULL;
        return d;
    }
    Wh_Log(L"[PTP] device %p: %d finger slot(s) per report, contact count on link %u, y/x unit ratio %d/1000",
           h, d->L.slots, d->L.countLink, (int)(d->L.yScale / d->L.xScale * 1000.0 + 0.5));
    return d;
}

static void RemovePtpDevice(HANDLE h) {
    for (int i = 0; i < g_nPtp; i++) {
        if (g_ptp[i].h != h) continue;
        if (g_ptp[i].data) HeapFree(GetProcessHeap(), 0, g_ptp[i].data);
        g_ptp[i] = g_ptp[--g_nPtp];
        g_ptp[g_nPtp] = {};
        return;
    }
}

static void FreePtpDevices() {
    for (int i = 0; i < g_nPtp; i++) if (g_ptp[i].data) HeapFree(GetProcessHeap(), 0, g_ptp[i].data);
    g_nPtp = 0;
}

static bool PinchEngaged() { return g_pinch.engaged && GetTickCount() - g_dwPinchTick < PINCH_HOLD_MS; }

// Precision touchpads keep pinch inside the gesture stack, so the low-level hook never sees it; read the
// contacts from raw input instead. Raw input can't be consumed, so only zoom while the overlay covers the
// screen (modifier held) and receives the gesture in place of the app underneath.
static void OnRawInput(HRAWINPUT hri) {
    if (!g_bOverlayShown || !ModHeld()) {
        if (g_pinch.tracking) g_pinch = {};
        return;
    }
    alignas(8) BYTE buf[1024];
    UINT size = sizeof(buf);
    if (GetRawInputData(hri, RID_INPUT, buf, &size, sizeof(RAWINPUTHEADER)) == (UINT)-1) {
        if (g_iPtpLogLeft > 0) { g_iPtpLogLeft--; Wh_Log(L"[PTP] GetRawInputData failed: %lu (size %u)", GetLastError(), size); }
        return;
    }
    RAWINPUT *ri = (RAWINPUT *)buf;
    if (ri->header.dwType != RIM_TYPEHID) return;
    PtpDevice *d = FindPtpDevice(ri->header.hDevice);
    if (!d || !d->data) return;

    for (DWORD r = 0; r < ri->data.hid.dwCount; r++) {
        BYTE *report = ri->data.hid.bRawData + r * ri->data.hid.dwSizeHid;
        PtpContact c[PTP_MAX_SLOTS];
        int count = 0, n = 0;
        bool ok = PtpParseReport(d->L, report, ri->data.hid.dwSizeHid, count, c, n);
        if (g_iPtpLogLeft > 0) {
            g_iPtpLogLeft--;
            wchar_t line[512];
            int len = swprintf(line, 512, L"[PTP] report id %u, %lu bytes, %s, contact count %d:", report[0],
                               ri->data.hid.dwSizeHid, ok ? L"parsed" : L"not a touch report", count);
            for (int i = 0; i < n && len > 0 && len < 440; i++)
                len += swprintf(line + len, 512 - len, L" [id %d tip %d x %d y %d]", c[i].id, c[i].tip,
                                (int)(c[i].x * 1000), (int)(c[i].y * 1000));
            Wh_Log(L"%s", line);
        }
        if (!ok || !PtpFrameAdd(d->f, count, c, n)) continue;

        bool was = g_pinch.engaged;
        int delta = PinchUpdate(g_pinch, d->f.c, d->f.n);
        if (g_pinch.engaged) {
            g_dwPinchTick = GetTickCount();
            if (!was) { g_iPinchSum = 0; Wh_Log(L"[PTP] pinch started, finger distance %d/1000 of the width", (int)(g_pinch.d0 * 1000)); }
        } else if (was) {
            Wh_Log(L"[PTP] pinch ended, zoomed by %d wheel units", g_iPinchSum);
        }
        if (delta) { g_iPinchSum += delta; OnZoomInput((short)delta, true); }
    }
}

// Hide the overlay, replay the event to the app underneath, and re-show it after the double-click
// time so a second click lands on the app directly and the app sees a real double-click.
static void ForwardMouse(HWND hwnd, DWORD flags, DWORD data) {
    HideOverlay();
    INPUT in = {};
    in.type = INPUT_MOUSE;
    in.mi.dwFlags = flags;
    in.mi.mouseData = data;
    SendTagged(&in, 1);
    SetTimer(hwnd, TIMER_RESHOW, GetDoubleClickTime(), NULL);
}

LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_APP_OVERLAY:
        if (wp && g_bModHeld) {
            // TIMER_RESHOW shows it once the buttons are released so drag-and-drop isn't interrupted.
            if (AnyMouseButtonDown()) SetTimer(hwnd, TIMER_RESHOW, 50, NULL);
            else                      ShowOverlay();
        } else if (!wp) {
            HideOverlay();
        }
        return 0;

    case WM_APP_TICK:
        AnimTick();
        return 0;

    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;

    case WM_SETCURSOR:
        SetCursor(g_hCursor);
        return TRUE;

    case WM_DISPLAYCHANGE:
        g_ptLast.x = -1;
        StartAnim();
        return 0;

    case WM_INPUT_DEVICE_CHANGE:
        if (wp == GIDC_REMOVAL) {
            RemovePtpDevice((HANDLE)lp);
            g_pinch = {};
        }
        g_bHasPtp = HasPrecisionTouchpad();
        if (!g_bHasPtp) HideOverlay();
        UpdateRawInputRegistration();
        return 0;

    // Touchpad two-finger scroll lands here because the overlay covers the screen while the modifier is held.
    // While a raw-input pinch drives the zoom, drop the wheels the gesture stack synthesizes for the same fingers.
    case WM_MOUSEWHEEL:
        if (PinchEngaged()) return 0;
        if (ModHeld()) OnZoomInput(GET_WHEEL_DELTA_WPARAM(wp), true);
        else ForwardMouse(hwnd, MOUSEEVENTF_WHEEL, (DWORD)(LONG)GET_WHEEL_DELTA_WPARAM(wp));
        return 0;
    case WM_MOUSEHWHEEL:
        ForwardMouse(hwnd, MOUSEEVENTF_HWHEEL, (DWORD)(LONG)GET_WHEEL_DELTA_WPARAM(wp));
        return 0;

    case WM_LBUTTONDOWN: ForwardMouse(hwnd, MOUSEEVENTF_LEFTDOWN, 0);   return 0;
    case WM_RBUTTONDOWN: ForwardMouse(hwnd, MOUSEEVENTF_RIGHTDOWN, 0);  return 0;
    case WM_MBUTTONDOWN: ForwardMouse(hwnd, MOUSEEVENTF_MIDDLEDOWN, 0); return 0;
    case WM_LBUTTONUP:   ForwardMouse(hwnd, MOUSEEVENTF_LEFTUP, 0);     return 0;
    case WM_RBUTTONUP:   ForwardMouse(hwnd, MOUSEEVENTF_RIGHTUP, 0);    return 0;
    case WM_MBUTTONUP:   ForwardMouse(hwnd, MOUSEEVENTF_MIDDLEUP, 0);   return 0;
    case WM_XBUTTONDOWN: ForwardMouse(hwnd, MOUSEEVENTF_XDOWN, GET_XBUTTON_WPARAM(wp)); return TRUE;
    case WM_XBUTTONUP:   ForwardMouse(hwnd, MOUSEEVENTF_XUP, GET_XBUTTON_WPARAM(wp));   return TRUE;

    case WM_INPUT:
        OnRawInput((HRAWINPUT)lp);
        return DefWindowProcW(hwnd, msg, wp, lp);  // lets the system free the raw input buffer

    case WM_TIMER:
        if (wp == TIMER_ANIM) { AnimTick(); return 0; }
        if (wp == TIMER_GUARD) {
            if (!ModHeld()) HideOverlay();
            return 0;
        }
        if (wp == TIMER_RESHOW) {
            if (!ModHeld()) { KillTimer(hwnd, TIMER_RESHOW); return 0; }
            // Don't cover the screen in the middle of a drag.
            if (AnyMouseButtonDown()) return 0;
            KillTimer(hwnd, TIMER_RESHOW);
            ShowOverlay();
            return 0;
        }
        return DefWindowProcW(hwnd, msg, wp, lp);

    case WM_DESTROY:
        g_hOverlay = NULL;
        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProcW(hwnd, msg, wp, lp);
    }
}

static DWORD WINAPI ZoomThread(LPVOID) {
    g_zCur = g_zTgt = 1.0f;
    g_ptLast.x = -1; g_zLast = 0; g_iWheelAcc = 0;
    g_bModHeld = g_bModUsed = g_bOverlayShown = g_bPinchCtrl = g_bPinchActive = false;
    g_bAltGrPending = false; g_dwAltGrTime = 0;
    g_bHasPtp = HasPrecisionTouchpad();
    g_pinch = {}; g_nPtp = 0; g_bRawInput = false; g_dwRawInputFlags = 0; g_iPtpLogLeft = PTP_LOG_REPORTS; g_bMagFailLogged = false;
    LARGE_INTEGER fq; QueryPerformanceFrequency(&fq); g_qpcFreq = fq.QuadPart;

    if (!LoadMagnificationAPI()) { Wh_Log(L"Magnification.dll unavailable: %lu", GetLastError()); return 1; }
    if (!g_MagInit()) {
        Wh_Log(L"MagInitialize failed: %lu", GetLastError());
        FreeLibrary(g_hMagDll); g_hMagDll = NULL;
        return 1;
    }

    if (g_MagSetSmoothing) g_MagSetSmoothing(g_bSmooth ? TRUE : FALSE);

    // Pre-warm to avoid a hitch on the first zoom.
    if (!g_MagSetFST(1.001f, 0, 0)) Wh_Log(L"MagSetFullscreenTransform failed: %lu", GetLastError());
    g_MagSetFST(1.0f, 0, 0);

    HMODULE hMod = SelfModule();
    WNDCLASSW wc = {};
    wc.lpfnWndProc   = OverlayWndProc;
    wc.hInstance     = hMod;
    wc.lpszClassName = kOverlayClass;
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    ATOM cls = RegisterClassW(&wc);
    if (!cls) Wh_Log(L"RegisterClassW failed: %lu", GetLastError());

    if (cls) {
        // Alpha 1 keeps it invisible but still hit-testable while shown; created hidden.
        g_hOverlay = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            kOverlayClass, NULL, WS_POPUP, 0, 0, 0, 0, NULL, NULL, hMod, NULL);
        if (!g_hOverlay) Wh_Log(L"CreateWindowExW failed: %lu", GetLastError());
    }
    if (g_hOverlay) {
        SetLayeredWindowAttributes(g_hOverlay, 0, 1, LWA_ALPHA);
        g_hKbdHook   = SetWindowsHookExW(WH_KEYBOARD_LL, LLKbdProc,   hMod, 0);
        if (!g_hKbdHook) Wh_Log(L"Keyboard hook failed: %lu", GetLastError());
        g_hMouseHook = SetWindowsHookExW(WH_MOUSE_LL,    LLMouseProc, hMod, 0);
        if (!g_hMouseHook) Wh_Log(L"Mouse hook failed: %lu", GetLastError());
        UpdateRawInputRegistration();
    }

    if (g_hKbdHook && g_hMouseHook) {
        SetEvent(g_hReady);
        MSG msg;
        while (GetMessageW(&msg, NULL, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    if (g_hKbdHook)   UnhookWindowsHookEx(g_hKbdHook);
    if (g_hMouseHook) UnhookWindowsHookEx(g_hMouseHook);
    if (g_bRawInput) {
        RAWINPUTDEVICE rid = {0x0D, 0x05, RIDEV_REMOVE, NULL};
        if (!RegisterRawInputDevices(&rid, 1, sizeof(rid))) Wh_Log(L"[PTP] raw input removal failed: %lu", GetLastError());
        g_bRawInput = false;
        g_dwRawInputFlags = 0;
    }
    if (g_hOverlay)   DestroyWindow(g_hOverlay);  // also kills its timers
    FreePtpDevices();
    if (cls)          UnregisterClassW(kOverlayClass, hMod);

    g_MagSetFST(1.0f, 0, 0);
    g_MagUninit();
    FreeLibrary(g_hMagDll);

    g_hOverlay = NULL; g_hKbdHook = NULL; g_hMouseHook = NULL; g_hMagDll = NULL; g_uAnimTimer = 0;
    return 0;
}

static int ClampedIntSetting(PCWSTR name, int lo, int hi) {
    int v = Wh_GetIntSetting(name);
    return v < lo ? lo : v > hi ? hi : v;
}

static void LoadSettings() {
    auto k = WindhawkUtils::StringSetting::make(L"modifierKey");
    g_iModVK = !wcscmp(k, L"shift")     ? VK_SHIFT :
               !wcscmp(k, L"caps_lock") ? VK_CAPITAL :
               !wcscmp(k, L"win")       ? VK_LWIN : VK_MENU;
    g_fStep    = 1.0f + (float)ClampedIntSetting(L"zoomStep", 5, 100) / 100.0f;
    g_fMaxZoom = (float)ClampedIntSetting(L"maxZoom", 2, 50);
    g_fLerp    = (float)ClampedIntSetting(L"animSpeed", 5, 100) / 100.0f;
    g_bSmooth  = Wh_GetIntSetting(L"smoothEdges") != 0;
    g_bSnap    = Wh_GetIntSetting(L"integerSnap") != 0;
    g_bPinchZoom        = Wh_GetIntSetting(L"pinchZoom") != 0;
    g_bVendorPinchNoMod = Wh_GetIntSetting(L"vendorPinchWithoutModifier") != 0;
    g_bTouchpadScroll   = Wh_GetIntSetting(L"touchpadScroll") != 0;
}

static void StopZoomThread() {
    if (!g_hThread) return;
    if (g_hOverlay) PostMessageW(g_hOverlay, WM_CLOSE, 0, 0);
    WaitForSingleObject(g_hThread, INFINITE);
    CloseHandle(g_hThread);
    CloseHandle(g_hReady);
    g_hThread = NULL; g_hReady = NULL;
}

// Returns once the thread is running its message loop (overlay + hooks in place) or has failed and exited.
static bool StartZoomThread() {
    g_hReady = CreateEventW(NULL, TRUE, FALSE, NULL);
    if (!g_hReady) { Wh_Log(L"CreateEvent failed: %lu", GetLastError()); return false; }
    g_hThread = CreateThread(NULL, 0, ZoomThread, NULL, 0, NULL);
    if (!g_hThread) {
        Wh_Log(L"CreateThread failed: %lu", GetLastError());
        CloseHandle(g_hReady); g_hReady = NULL;
        return false;
    }
    HANDLE h[2] = {g_hReady, g_hThread};
    if (WaitForMultipleObjects(2, h, FALSE, INFINITE) == WAIT_OBJECT_0) return true;
    StopZoomThread();
    return false;
}

BOOL WhTool_ModInit() {
    LoadSettings();
    return StartZoomThread() ? TRUE : FALSE;
}

void WhTool_ModUninit() {
    StopZoomThread();
}

void WhTool_ModSettingsChanged() {
    StopZoomThread();
    LoadSettings();
    if (!StartZoomThread()) Wh_Log(L"Restart after settings change failed");
}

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
