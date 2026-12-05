// ==WindhawkMod==
// @id              directional-cursor
// @name            Directional Cursor
// @description     Rotates your existing Windows mouse cursor towards movement direction.
// @version         1.0.0
// @author          Slider-Override
// @github          https://github.com/Slider-Override
// @include         explorer.exe
// @compilerOptions -lgdi32 -luser32 -lwinmm
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Directional Cursor
Rotates the active Windows scheme's normal and optionally hand cursor around
its original click hotspot. No custom theme, overlay or mouse input injection.
Inspired by WormsCursor (https://github.com/dawidope/WormsCursor).
This is an independent implementation of its directional effect.

Disable the mod before changing the Windows cursor scheme, then enable it again.
Do not run other system cursor replacement tools simultaneously.
If Explorer is forcibly terminated, toggle the mod or reapply the cursor scheme.
Application-owned cursors and animated/inverting cursor themes are not fully supported.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- arrowEnabled: true
  $name: Rotate normal cursor
- handEnabled: true
  $name: Rotate link / hand cursor
- sensitivity: 6
  $name: Movement threshold (pixels)
  $description: Distance before a new direction is accepted. Lower is more sensitive. Range 1-50.
- smoothness: 65
  $name: Smoothness (0-100)
  $description: Higher values give softer, slower turns. Zero snaps to the target.
- turnSpeed: 1080
  $name: Maximum turn speed (degrees/second)
  $description: Range 90-3600. Ignored when Smoothness is zero.
- hysteresis: 3
  $name: Direction dead zone (degrees)
  $description: Ignores tiny changes in direction. Range 0-45.
- refreshRate: 144
  $name: Update rate (Hz)
  $description: Range 30-240. Actual rate depends on Windows scheduling.
- angleStep: 3
  $name: Rotation step (degrees)
  $description: 1 gives finer rotation, 3 is a good balance, 5 saves resources. Range 1-15.
- arrowBaseAngle: -135
  $name: Original arrow direction (degrees)
  $description: Right = 0, down = 90, left = 180, up = -90, upper left = -135.
- handBaseAngle: -90
  $name: Original hand direction (degrees)
- idleResetMs: 0
  $name: Return to original after idle (milliseconds)
  $description: Zero keeps the last direction. For example, 1500 returns after 1.5 seconds.
- pauseKey: 0
  $name: Hold key to temporarily restore original cursor
  $description: 0 = disabled, 16 = Shift, 17 = Ctrl, 18 = Alt. Other virtual-key codes also work.
*/
// ==/WindhawkModSettings==

#define NOMINMAX
#include <windows.h>
#include <mmsystem.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

namespace {
constexpr double PI = 3.14159265358979323846;
constexpr UINT ARROW_ID = 32512, HAND_ID = 32649;
struct Settings {
    bool arrow, hand;
    int distance, smooth, speed, hysteresis, hz, step, arrowAngle, handAngle, idle, pause;
} g_settings;
HANDLE g_stop = nullptr, g_thread = nullptr;

int Setting(PCWSTR key, int low, int high) {
    return std::clamp(Wh_GetIntSetting(key), low, high);
}
void ReadSettings() {
    g_settings = {
        Wh_GetIntSetting(L"arrowEnabled") != 0,
        Wh_GetIntSetting(L"handEnabled") != 0,
        Setting(L"sensitivity", 1, 50), Setting(L"smoothness", 0, 100),
        Setting(L"turnSpeed", 90, 3600), Setting(L"hysteresis", 0, 45),
        Setting(L"refreshRate", 30, 240), Setting(L"angleStep", 1, 15),
        Setting(L"arrowBaseAngle", -360, 360), Setting(L"handBaseAngle", -360, 360),
        Setting(L"idleResetMs", 0, 60000), Setting(L"pauseKey", 0, 254)
    };
}
double Wrap(double a) { return std::remainder(a, 360.0); }
int Byte(double x) { return std::clamp(static_cast<int>(std::lround(x)), 0, 255); }

struct Dib {
    HBITMAP bmp = nullptr;
    uint32_t* pixels = nullptr;
    Dib(int w, int h) {
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = w;
        info.bmiHeader.biHeight = -h;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        void* p = nullptr;
        bmp = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &p, nullptr, 0);
        pixels = static_cast<uint32_t*>(p);
    }
    ~Dib() { if (bmp) DeleteObject(bmp); }
    Dib(const Dib&) = delete;
    Dib& operator=(const Dib&) = delete;
};

bool DrawOnBackground(HCURSOR cursor, Dib& dib, int w, int h, uint32_t background) {
    if (!dib.bmp || !dib.pixels) return false;
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) return false;
    HGDIOBJ old = SelectObject(dc, dib.bmp);
    if (!old || old == HGDI_ERROR) { DeleteDC(dc); return false; }
    std::fill_n(dib.pixels, static_cast<size_t>(w) * h, background);
    BOOL ok = DrawIconEx(dc, 0, 0, cursor, w, h, 0, nullptr, DI_NORMAL);
    GdiFlush();
    SelectObject(dc, old);
    DeleteDC(dc);
    return ok != FALSE;
}

struct CursorFrames {
    UINT id = 0;
    int baseAngle = 0, w = 0, h = 0, hx = 0, hy = 0, radius = 0, count = 0;
    std::vector<uint32_t> source;  // Premultiplied BGRA, from the real cursor.
    std::vector<HCURSOR> frames;
    double displayed = 0.0;
    int applied = 0;
    ~CursorFrames() { for (HCURSOR f : frames) if (f) DestroyCursor(f); }
    CursorFrames() = default;
    CursorFrames(const CursorFrames&) = delete;
    CursorFrames& operator=(const CursorFrames&) = delete;

    bool Capture(UINT cursorId, int direction, int step) {
        id = cursorId;
        baseAngle = direction;
        HCURSOR original = LoadCursorW(nullptr, MAKEINTRESOURCEW(id));
        if (!original) return false;
        ICONINFO ii{};
        if (!GetIconInfo(original, &ii)) return false;
        BITMAP bm{};
        bool color = ii.hbmColor != nullptr;
        bool got = GetObjectW(color ? ii.hbmColor : ii.hbmMask, sizeof(bm), &bm) != 0;
        hx = static_cast<int>(ii.xHotspot); hy = static_cast<int>(ii.yHotspot);
        if (ii.hbmColor) DeleteObject(ii.hbmColor);
        if (ii.hbmMask) DeleteObject(ii.hbmMask);
        if (!got) return false;
        w = bm.bmWidth; h = color ? bm.bmHeight : bm.bmHeight / 2;
        if (w <= 0 || h <= 0 || w > 256 || h > 256 || hx < 0 || hy < 0 || hx >= w || hy >= h) return false;
        Dib black(w, h), white(w, h);
        if (!DrawOnBackground(original, black, w, h, 0) ||
            !DrawOnBackground(original, white, w, h, 0x00FFFFFF)) return false;
        source.resize(static_cast<size_t>(w) * h);
        double farthest = 0;
        bool visible = false;
        // Black/white compositing preserves alpha and legacy AND-mask cursors.
        // True XOR/inversion pixels cannot be represented by a normal ARGB image.
        for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
            size_t i = static_cast<size_t>(y) * w + x;
            uint32_t b = black.pixels[i], v = white.pixels[i];
            int diff[3];
            for (int c = 0; c < 3; ++c) {
                diff[c] = int((v >> (8*c)) & 255) - int((b >> (8*c)) & 255);
                if (diff[c] < -2) return false;  // Leave inversion cursor intact.
            }
            int a = 255 - std::clamp((diff[0] + diff[1] + diff[2] + 1) / 3, 0, 255);
            uint32_t out = uint32_t(a) << 24;
            for (int c = 0; c < 3; ++c)
                out |= uint32_t(std::min(a, int((b >> (8*c)) & 255))) << (8*c);
            source[i] = out;
            if (a) {
                visible = true;
                farthest = std::max(farthest, std::hypot(double(x-hx), double(y-hy)));
            }
        }
        if (!visible) return false;
        radius = int(std::ceil(farthest)) + 2;
        if (radius > 255) return false;
        count = (360 + step - 1) / step;
        frames.assign(count, nullptr);
        frames[0] = CopyCursor(original);  // Untouched original at rest.
        return frames[0] != nullptr;
    }

    uint32_t Pixel(int x, int y) const {
        if (x < 0 || y < 0 || x >= w || y >= h) return 0;
        return source[static_cast<size_t>(y) * w + x];
    }
    uint32_t Sample(double x, double y) const {
        int ix = int(std::floor(x)), iy = int(std::floor(y));
        double fx = x - ix, fy = y - iy;
        uint32_t p[] = { Pixel(ix, iy), Pixel(ix+1, iy), Pixel(ix, iy+1), Pixel(ix+1, iy+1) };
        double weight[] = {(1-fx)*(1-fy), fx*(1-fy), (1-fx)*fy, fx*fy};
        uint32_t result = 0;
        for (int c = 0; c < 4; ++c) {
            double sum = 0;
            for (int k = 0; k < 4; ++k) sum += ((p[k] >> (8*c)) & 255) * weight[k];
            result |= uint32_t(Byte(sum)) << (8*c);
        }
        return result;
    }
    HCURSOR Build(int index) {
        const int size = 2*radius + 1;
        Dib dst(size, size);
        if (!dst.bmp || !dst.pixels) return nullptr;
        double rad = (360.0 * index / count) * PI / 180.0;
        double c = std::cos(rad), s = std::sin(rad);
        // Inverse mapping: destination pixel -> source, around the click hotspot.
        for (int y = 0; y < size; ++y) for (int x = 0; x < size; ++x) {
            double dx = x-radius, dy = y-radius;
            dst.pixels[static_cast<size_t>(y)*size+x] = Sample(hx+c*dx+s*dy, hy-s*dx+c*dy);
        }
        // Monochrome AND mask, word-aligned, for CreateIconIndirect.
        int stride = ((size + 15) / 16) * 2;
        std::vector<BYTE> mask(static_cast<size_t>(stride)*size, 0);
        for (int y = 0; y < size; ++y) for (int x = 0; x < size; ++x)
            if (!(dst.pixels[static_cast<size_t>(y)*size+x] >> 24))
                mask[static_cast<size_t>(y)*stride+x/8] |= BYTE(0x80 >> (x%8));
        HBITMAP mono = CreateBitmap(size, size, 1, 1, mask.data());
        if (!mono) return nullptr;
        ICONINFO ii{};
        ii.fIcon = FALSE;
        ii.xHotspot = ii.yHotspot = radius;
        ii.hbmColor = dst.bmp; ii.hbmMask = mono;
        HCURSOR cursor = reinterpret_cast<HCURSOR>(CreateIconIndirect(&ii));
        DeleteObject(mono);
        return cursor;
    }
    bool Apply(int idx) {
        if (idx == applied) return true;
        if (!frames[idx]) frames[idx] = Build(idx);
        if (!frames[idx]) return false;
        HCURSOR copy = CopyCursor(frames[idx]);
        if (!copy) return false;
        // SetSystemCursor takes ownership of the copy, not the cached master.
        if (!SetSystemCursor(copy, id)) return false;
        applied = idx;
        return true;
    }
    bool Tick(bool aiming, bool pause, double direction, double dt, const Settings& st) {
        double target = aiming && !pause ? Wrap(direction-baseAngle) : 0.0;
        double error = Wrap(target-displayed);
        if (pause || st.smooth == 0) displayed = target;
        else {
            double tau = 0.008 + 0.18 * std::pow(st.smooth / 100.0, 2.0);
            double maxTurn = st.speed * dt;
            double delta = std::clamp(error*(1-std::exp(-dt/tau)), -maxTurn, maxTurn);
            displayed = std::abs(error) < 0.15 ? target : Wrap(displayed+delta);
        }
        int idx = (int(std::lround(displayed * count / 360.0)) % count + count) % count;
        return Apply(idx);
    }
};

void RestoreScheme() {
    if (!SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0))
        Wh_Log(L"Failed to restore cursor scheme: %lu", GetLastError());
}

void Run(const Settings& st) {
    // Recover from a previously force-killed instance and capture the configured scheme.
    RestoreScheme();
    CursorFrames arrow, hand;
    bool a = st.arrow && arrow.Capture(ARROW_ID, st.arrowAngle, st.step);
    bool h = st.hand && hand.Capture(HAND_ID, st.handAngle, st.step);
    if (st.arrow && !a) Wh_Log(L"Normal cursor could not be captured; leaving it unchanged.");
    if (st.hand && !h) Wh_Log(L"Hand cursor could not be captured; leaving it unchanged.");
    if (!a && !h) return;
    POINT last{}, anchor{};
    bool havePos = false, aiming = false;
    double direction = 0;
    ULONGLONG lastMove = GetTickCount64();
    LARGE_INTEGER freq{}, previous{};
    QueryPerformanceFrequency(&freq); QueryPerformanceCounter(&previous);
    while (WaitForSingleObject(g_stop, 0) == WAIT_TIMEOUT) {
        LARGE_INTEGER now{}; QueryPerformanceCounter(&now);
        double dt = std::clamp(double(now.QuadPart-previous.QuadPart)/freq.QuadPart, 0.001, 0.1);
        previous = now;
        POINT p{};
        bool pause = st.pause && (GetAsyncKeyState(st.pause) & 0x8000);
        if (GetPhysicalCursorPos(&p)) {
            ULONGLONG tick = GetTickCount64();
            if (!havePos || pause) {
                anchor = last = p; havePos = true; aiming = false; lastMove = tick;
            } else {
                if (p.x != last.x || p.y != last.y) {
                    lastMove = tick; last = p;
                }
                double dx = double(p.x)-anchor.x, dy = double(p.y)-anchor.y;
                if (std::hypot(dx, dy) >= st.distance) {
                    double next = std::atan2(dy, dx)*180.0/PI;
                    if (!aiming || std::abs(Wrap(next-direction)) >= st.hysteresis) direction = next;
                    aiming = true; anchor = p;
                }
                if (st.idle && tick-lastMove >= static_cast<ULONGLONG>(st.idle)) {
                    aiming = false; anchor = p;
                }
            }
            if ((a && !arrow.Tick(aiming, pause, direction, dt, st)) ||
                (h && !hand.Tick(aiming, pause, direction, dt, st))) {
                Wh_Log(L"Cursor update failed; restoring Windows scheme.");
                break;
            }
        } else {
            // No access to input desktop (e.g. secure desktop). Re-anchor on return.
            havePos = false;
        }
        DWORD waitMs = static_cast<DWORD>(std::max(1.0, std::round(1000.0/st.hz)));
        if (WaitForSingleObject(g_stop, waitMs) != WAIT_TIMEOUT) break;
    }
}

DWORD WINAPI Worker(void*) {
    // Explorer can have multiple instances. Only one may own the system cursors.
    HANDLE mutex = CreateMutexW(nullptr, FALSE, L"Local\\Windhawk.DirectionalCursor.1");
    if (!mutex) return 0;
    HANDLE events[] = {g_stop, mutex};
    DWORD result = WaitForMultipleObjects(2, events, FALSE, INFINITE);
    if (result != WAIT_OBJECT_0+1 && result != WAIT_ABANDONED_0+1) {
        CloseHandle(mutex); return 0;
    }
    if (WaitForSingleObject(g_stop, 0) == WAIT_TIMEOUT) {
        auto oldDpi = SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        bool timer = timeBeginPeriod(1) == TIMERR_NOERROR;
        try { Run(g_settings); }
        catch (...) { Wh_Log(L"Unexpected error in directional cursor worker."); }
        RestoreScheme();
        if (timer) timeEndPeriod(1);
        if (oldDpi) SetThreadDpiAwarenessContext(oldDpi);
    }
    ReleaseMutex(mutex); CloseHandle(mutex);
    return 0;
}

bool Start() {
    if (!g_settings.arrow && !g_settings.hand) return true;
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stop) return false;
    g_thread = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
    if (!g_thread) { CloseHandle(g_stop); g_stop = nullptr; return false; }
    return true;
}
void Stop() {
    if (g_thread) {
        SetEvent(g_stop);
        WaitForSingleObject(g_thread, INFINITE); // Never unload while worker is executing mod code.
        CloseHandle(g_thread); g_thread = nullptr;
    }
    if (g_stop) { CloseHandle(g_stop); g_stop = nullptr; }
}
} // namespace

BOOL Wh_ModInit() {
    ReadSettings();
    return Start() ? TRUE : FALSE;
}
void Wh_ModBeforeUninit() { Stop(); }
void Wh_ModUninit() { Stop(); }
void Wh_ModSettingsChanged() {
    Stop();
    ReadSettings();
    if (!Start()) Wh_Log(L"Failed to restart directional cursor worker.");
}
