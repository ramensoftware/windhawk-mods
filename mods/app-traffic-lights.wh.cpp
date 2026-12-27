// ==WindhawkMod==
// @id              app-traffic-lights
// @name            App Traffic Lights
// @name:es         Semáforo para apps
// @description     macOS-style circles for programs that draw their own minimize, maximize and close buttons
// @description:es  Círculos minimalistas estilo macOS en los programas que dibujan sus propios botones de ventana
// @version         4.4
// @author          atttom
// @github          https://github.com/atttom-dev
// @license         MIT
// @include         *
// @include         windhawk.exe
// @exclude         explorer.exe
// @exclude         *\steamapps\common\*
// @exclude         *\XboxGames\*
// @exclude         *\RobloxPlayerBeta.exe
// @compilerOptions -lcomctl32 -lgdi32 -ldwmapi -lshell32 -lole32 -loleaut32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# App Traffic Lights
Covers the window buttons with macOS-style circles in programs that draw their
own: browsers, Office, Terminal, Store apps... The symbols appear when the mouse
is over them. Clicks still reach the program, so the buttons do what they always
did.

Use it together with *Caption Buttons Customizer*, which changes classic windows
and File Explorer. This mod leaves those alone.

## New programs
There is no need to add them. The mod asks the program where its buttons are and,
if it doesn't answer, looks for them through accessibility, like a screen reader.
It only draws when it finds minimize, maximize and close next to each other.

Launchers such as Steam or Epic are changed, but the mod doesn't enter Steam,
Xbox or Roblox games, because of their anti-cheat systems.

## Programs that don't change
If a program reports its buttons in neither way, add it to *Programs with fixed
sizes*: the width and height of each button at 100% scale, and the program's
name. For example: `34 39 rustyfiles.exe`

## Programs that Windhawk can't enter
For those in *Programs drawn from outside*, such as Claude, a separate Windhawk
process draws the circles on top without modifying the program. They can lag
behind for a moment while the window moves. If the program doesn't report its
buttons either, put the width and height first: `32 32 program.exe`. Steam and
the Rockstar Games Launcher are built in.

## Limitations
- The buttons stay on the right and in the Windows order.
- The background continues the title bar just to the left of the buttons. With an
  image or a horizontal gradient behind them, a rectangle can be noticeable.

## Credits
The drawing of the circles and symbols comes from *Caption Buttons Customizer*
by grn15RenS (MIT license): https://github.com/grn15RenS
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- minimizeColor: "#FEBC2E"
  $name: Minimize color
  $name:es: Color de minimizar
- maximizeColor: "#28C840"
  $name: Maximize color
  $name:es: Color de maximizar
- closeColor: "#FF5F57"
  $name: Close color
  $name:es: Color de cerrar
- diameter: 12
  $name: Circle size (px)
  $name:es: Tamaño de los círculos (px)
  $description: From 8 to 24
  $description:es: De 8 a 24
- tighten: 14
  $name: Bring the circles together (px)
  $name:es: Juntar los círculos (px)
  $description: 0 = original spacing. Each circle always stays inside its click area.
  $description:es: 0 = separación original. Cada círculo se queda siempre dentro de su zona de clic.
- fixedApps: ["34 39 rustyfiles.exe"]
  $name: Programs with fixed sizes
  $name:es: Apps con medidas fijas
  $description: "For programs that don't report their buttons: width, height and program name"
  $description:es: "Para programas que no informan de sus botones: ancho, alto y nombre del programa"
- externalApps: ["claude.exe"]
  $name: Programs drawn from outside
  $name:es: Apps desde fuera
  $description: "Programs that Windhawk can't enter: name, or width, height and name if they don't report their buttons"
  $description:es: "Programas en los que Windhawk no puede entrar: nombre, o ancho, alto y nombre si no informan de sus botones"
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <commctrl.h>
#include <dwmapi.h>
#include <uiautomation.h>
#include <windows.h>
#include <windowsx.h>
#include <wrl/client.h>

#include <algorithm>
#include <cmath>
#include <mutex>
#include <string>
#include <vector>

enum { ROLE_MIN, ROLE_MAX, ROLE_CLOSE, ROLE_COUNT };
enum { TIMER_POLL = 1, TIMER_SOON, TIMER_HOVER };

static constexpr int EDGE = 3;
static const wchar_t kOverlayClass[] = L"TrafficLights_" WH_MOD_ID;

struct Slot {
    int left, right;  // client px, right exclusive; empty when left >= right
    bool operator==(const Slot&) const = default;
};

struct Look {
    COLORREF Row(int y) const { return y < (int)rows.size() ? rows[y] : bg; }

    RECT cover;  // client px
    Slot slots[ROLE_COUNT];
    COLORREF bg;
    std::vector<COLORREF> rows;  // the title bar's color at each row of the cover
    COLORREF side[EDGE];         // the window's right border from the outside in, CLR_INVALID = none
    bool hover, active, maximized, rounded;
    UINT dpi;
};

// Buttons found through accessibility, for programs that don't answer hit tests
struct Named {
    RECT rc[ROLE_COUNT];  // x from the client area's right edge, y from its top
    UINT dpi;             // 0 = not found yet
    int searches;
    ULONGLONG nextSearch;
};

struct Overlay {
    HWND parent = nullptr;
    HWND wnd = nullptr;
    HWND source = nullptr;  // the window that knows where the buttons are: parent or a child of it
    Named named[2]{};  // restored, maximized
    SIZE fixed{};      // button size, for programs that don't tell it
    bool hover = false;
    bool drawn = false;
    bool sampled = false;
    HWINEVENTHOOK moveHook = nullptr;  // only for windows of other processes
    bool detached = false;  // Wh_ModUninit frees it instead of WM_NCDESTROY
    Look look{};
};

static struct {
    COLORREF color[ROLE_COUNT];
    int diameter, tighten;
    SIZE fixed;  // button size when this program is in fixedApps
} g_settings;

static HINSTANCE g_instance;
static UINT g_msgAttach, g_msgDetach, g_msgRedraw, g_msgSearch, g_msgFound;
static bool g_isTool;       // this is the process that draws over externalApps
static bool g_hitTimedOut;  // the program was too busy to answer
static HANDLE g_thread;
static DWORD g_threadId;
static std::mutex g_mutex;
static std::vector<HWND> g_windows;

static COLORREF ReadColor(PCWSTR name, COLORREF fallback) {
    PCWSTR text = Wh_GetStringSetting(name);
    unsigned r, g, b;
    COLORREF color = swscanf(text, L"#%2x%2x%2x", &r, &g, &b) == 3 ? RGB(r, g, b) : fallback;
    Wh_FreeStringSetting(text);
    return color;
}

static void LoadSettings() {
    g_settings.color[ROLE_MIN] = ReadColor(L"minimizeColor", RGB(0xFE, 0xBC, 0x2E));
    g_settings.color[ROLE_MAX] = ReadColor(L"maximizeColor", RGB(0x28, 0xC8, 0x40));
    g_settings.color[ROLE_CLOSE] = ReadColor(L"closeColor", RGB(0xFF, 0x5F, 0x57));
    g_settings.diameter = std::clamp(Wh_GetIntSetting(L"diameter"), 8, 24);
    g_settings.tighten = std::clamp(Wh_GetIntSetting(L"tighten"), 0, 40);

    wchar_t path[MAX_PATH] = L"";
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    PCWSTR slash = wcsrchr(path, L'\\');
    g_settings.fixed = {};
    for (int i = 0;; i++) {
        PCWSTR entry = Wh_GetStringSetting(L"fixedApps[%d]", i);
        int w, h;
        wchar_t name[MAX_PATH];
        bool last = !*entry;
        bool match = swscanf(entry, L"%d %d %259[^\n]", &w, &h, name) == 3 && slash && !_wcsicmp(name, slash + 1);
        Wh_FreeStringSetting(entry);
        if (match && w >= 16 && w <= 100 && h >= 16 && h <= 100) g_settings.fixed = {w, h};
        if (last || match) break;
    }
}

// ---------------- drawing (circles and symbols from Caption Buttons Customizer) ----------------
static float DistSeg(float px, float py, float ax, float ay, float bx, float by) {
    float vx = bx - ax, vy = by - ay;
    float t = std::clamp(((px - ax) * vx + (py - ay) * vy) / (vx * vx + vy * vy), 0.0f, 1.0f);
    return hypotf(px - (ax + t * vx), py - (ay + t * vy));
}

static bool InSymbol(int role, float ux, float uy) {
    const float th = 0.6f, L = 2.4f;
    if (role == ROLE_CLOSE)
        return DistSeg(ux, uy, -L, -L, L, L) <= th || DistSeg(ux, uy, -L, L, L, -L) <= th;
    if (role == ROLE_MIN)
        return DistSeg(ux, uy, -L - 0.4f, 0, L + 0.4f, 0) <= th;
    // Two right triangles with a gap between them
    const float a = 3.0f, d = 4.8f;
    return (ux <= a && uy >= -a && ux - uy >= 2 * a - d) ||
           (ux >= -a && uy <= a && ux - uy <= d - 2 * a);
}

static COLORREF Mix(COLORREF a, COLORREF b, int aParts, int total) {
    auto channel = [&](int x, int y) { return (x * aParts + y * (total - aParts)) / total; };
    return RGB(channel(GetRValue(a), GetRValue(b)), channel(GetGValue(a), GetGValue(b)),
               channel(GetBValue(a), GetBValue(b)));
}

static DWORD ToPixel(COLORREF c) {
    return 0xFF000000 | GetRValue(c) << 16 | GetGValue(c) << 8 | GetBValue(c);
}

static void DrawCircle(DWORD* px, int w, int h, float cx, float cy, float diameter, int role,
                       const Look& look) {
    COLORREF fill = g_settings.color[role];
    if (!look.active && !look.hover) fill = Mix(fill, look.bg, 1, 2);
    COLORREF symbol = Mix(fill, RGB(0, 0, 0), 45, 100);
    float radius = diameter / 2, scale = 12.0f / diameter;

    for (int y = std::max(0, (int)(cy - radius) - 1); y < std::min(h, (int)(cy + radius) + 2); y++) {
        for (int x = std::max(0, (int)(cx - radius) - 1); x < std::min(w, (int)(cx + radius) + 2); x++) {
            int inside = 0, inSymbol = 0;
            for (int s = 0; s < 16; s++) {
                float ux = x + (s % 4 + 0.5f) / 4 - cx, uy = y + (s / 4 + 0.5f) / 4 - cy;
                if (ux * ux + uy * uy > radius * radius) continue;
                inside++;
                if (look.hover && InSymbol(role, ux * scale, uy * scale)) inSymbol++;
            }
            if (inside)
                px[y * w + x] = ToPixel(Mix(Mix(symbol, fill, inSymbol, inside), look.Row(y), inside, 16));
        }
    }
}

static void Draw(Overlay* o) {
    const Look& look = o->look;
    int w = look.cover.right - look.cover.left, h = look.cover.bottom - look.cover.top;

    BITMAPINFO bi{};
    bi.bmiHeader = {.biSize = sizeof(BITMAPINFOHEADER), .biWidth = w, .biHeight = -h,
                    .biPlanes = 1, .biBitCount = 32, .biCompression = BI_RGB};
    DWORD* px = nullptr;
    HBITMAP bitmap = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, (void**)&px, nullptr, 0);
    if (!bitmap) return;
    for (int y = 0; y < h; y++) std::fill_n(px + y * w, w, ToPixel(look.Row(y)));

    float diameter = g_settings.diameter * look.dpi / 96.0f;
    const Slot* slots = look.slots;
    bool allThree = std::all_of(slots, slots + ROLE_COUNT, [](Slot s) { return s.left < s.right; });
    for (int role = 0; role < ROLE_COUNT; role++) {
        if (slots[role].left >= slots[role].right) continue;
        float half = (slots[role].right - slots[role].left) / 2.0f;
        float cx = slots[role].left + half - look.cover.left;
        if (allThree && role != ROLE_MAX) {
            // Keep the circle inside the area where a click reaches its button
            float shift = std::clamp(g_settings.tighten * look.dpi / 96.0f, 0.0f,
                                     std::max(0.0f, half - diameter / 2 - 1));
            cx += role == ROLE_MIN ? shift : -shift;
        }
        DrawCircle(px, w, h, cx, h / 2.0f, diameter, role, look);
    }

    if (!look.maximized) {
        // Continue the window's border over the buttons
        int radius = look.rounded ? 7 : 0;  // measured on Windows 11 at 150% scaling, it isn't scaled
        for (int y = 0; y < h; y++) {
            for (int x = 0; x < w; x++) {
                float depth = w - 1 - x + 0.5f;  // distance to the window's outline
                COLORREF color = depth < EDGE ? look.side[(int)depth] : CLR_INVALID;
                float dx = x + 0.5f - (w - radius), dy = radius - y - 0.5f;
                if (dx > 0 && dy > 0) {
                    depth = radius - hypotf(dx, dy);
                    if (depth < EDGE) color = look.Row(std::max(0, (int)depth));  // the top border bends down
                }
                if (depth >= EDGE || color == CLR_INVALID) continue;
                DWORD& p = px[y * w + x];
                p = ToPixel(color);
                if (depth < 0 && dx > 0 && dy > 0) {  // smooth the outside of the corner
                    int alpha = (int)(std::clamp(depth + 1, 0.0f, 1.0f) * 255);
                    p = (DWORD)alpha << 24 | (p >> 16 & 255) * alpha / 255 << 16 |
                        (p >> 8 & 255) * alpha / 255 << 8 | (p & 255) * alpha / 255;
                }
            }
        }
    }

    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ old = SelectObject(dc, bitmap);
    POINT origin{};
    SIZE size{w, h};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    o->drawn = UpdateLayeredWindow(o->wnd, nullptr, nullptr, &size, dc, &origin, 0, &blend, ULW_ALPHA);
    if (!o->drawn) Wh_Log(L"UpdateLayeredWindow failed: %u", GetLastError());
    SelectObject(dc, old);
    DeleteDC(dc);
    DeleteObject(bitmap);
}

// ---------------- locating the buttons ----------------
static int RoleFromHit(LRESULT hit) {
    return hit == HTMINBUTTON ? ROLE_MIN : hit == HTMAXBUTTON ? ROLE_MAX : hit == HTCLOSE ? ROLE_CLOSE : -1;
}

static int RoleAt(HWND hWnd, POINT screen) {
    DWORD_PTR hit = 0;
    if (g_hitTimedOut) return -1;
    if (!SendMessageTimeoutW(hWnd, WM_NCHITTEST, 0, MAKELPARAM(screen.x, screen.y), SMTO_ABORTIFHUNG, 100, &hit)) {
        g_hitTimedOut = true;
        return -1;
    }
    return RoleFromHit(hit);
}

struct SourceSearch {
    POINT pt;
    DWORD thread;
    int role;
    HWND found;
};

static BOOL CALLBACK FindSourceChild(HWND hWnd, LPARAM lParam) {
    auto* search = (SourceSearch*)lParam;
    RECT rc;
    if (IsWindowVisible(hWnd) && GetWindowThreadProcessId(hWnd, nullptr) == search->thread &&
        GetWindowRect(hWnd, &rc) && PtInRect(&rc, search->pt) && RoleAt(hWnd, search->pt) == search->role)
        search->found = hWnd;
    return !search->found;
}

// The window, or the child of it, that says this button is at that point
static HWND FindSource(HWND parent, POINT pt, int role) {
    SourceSearch search{pt, GetWindowThreadProcessId(parent, nullptr), role, nullptr};
    if (RoleAt(parent, pt) == role) return parent;
    EnumChildWindows(parent, FindSourceChild, (LPARAM)&search);
    return search.found;
}

// Some programs (AutoCAD, Civil 3D) report only the maximize button, which Windows needs for its snap menu.
// If the space to its right is as wide as the button, that is the close button, and minimize is to its left.
static bool FindByMaximize(HWND parent, UINT dpi, int right, int firstY, Look* look) {
    auto dip = [dpi](int v) { return MulDiv(v, dpi, 96); };
    POINT origin{};
    ClientToScreen(parent, &origin);
    int middle = right - dip(69), probeY = firstY + dip(14);  // the usual buttons are 46 wide
    HWND source = FindSource(parent, {origin.x + middle, origin.y + probeY}, ROLE_MAX);
    if (!source || !(GetWindowLongW(parent, GWL_STYLE) & WS_MINIMIZEBOX)) return false;
    auto isMax = [&](int x, int y) { return RoleAt(source, {origin.x + x, origin.y + y}) == ROLE_MAX; };
    int l = middle, r = middle + 1, top = probeY, bottom = probeY + 1;
    while (l > middle - dip(60) && isMax(l - 1, probeY)) l--;
    while (r < right && isMax(r, probeY)) r++;
    while (top > firstY && isMax(middle, top - 1)) top--;
    while (bottom < firstY + dip(80) && isMax(middle, bottom)) bottom++;
    int width = r - l;
    if (width < dip(24) || std::abs(right - r - width) > dip(8)) return false;
    look->slots[ROLE_MIN] = {l - width, l};
    look->slots[ROLE_MAX] = {l, r};
    look->slots[ROLE_CLOSE] = {r, right};
    look->cover = {l - width, top <= firstY + dip(10) ? firstY : top, right, bottom};
    return true;
}

static bool HasRoleName(int role, std::wstring text) {
    static const std::vector<PCWSTR> kWords[ROLE_COUNT] = {
        {L"min"}, {L"max", L"restor", L"restaur"}, {L"clos", L"cerr"}};
    CharLowerW(text.data());
    return std::any_of(kWords[role].begin(), kWords[role].end(),
                       [&](PCWSTR word) { return text.find(word) != std::wstring::npos; });
}

// Asks the program's accessibility tree for the three buttons, in screen coordinates. The program answers on
// its UI thread, so this must run on another one. Only what touches the top right corner is visited.
static bool SearchByName(HWND hWnd, UINT dpi, RECT (&found)[ROLE_COUNT]) {
    using Microsoft::WRL::ComPtr;
    struct Button {
        RECT rc;
        std::wstring text;
    };
    auto dip = [dpi](int v) { return MulDiv(v, dpi, 96); };
    RECT zone;
    ComPtr<IUIAutomation2> uia;
    ComPtr<IUIAutomationCacheRequest> cache;
    ComPtr<IUIAutomationCondition> controls;
    ComPtr<IUIAutomationElement> root;
    if (!GetWindowRect(hWnd, &zone) ||
        FAILED(CoCreateInstance(__uuidof(CUIAutomation8), nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&uia))))
        return false;
    zone.left = std::max(zone.left, zone.right - dip(300));
    zone.bottom = zone.top + dip(60);
    uia->put_ConnectionTimeout(1000);
    uia->put_TransactionTimeout(1000);
    if (FAILED(uia->CreateCacheRequest(&cache)) || FAILED(uia->get_ControlViewCondition(&controls)) ||
        FAILED(uia->ElementFromHandle(hWnd, &root)) || !root)
        return false;
    for (PROPERTYID id : {UIA_BoundingRectanglePropertyId, UIA_ControlTypePropertyId, UIA_AutomationIdPropertyId,
                          UIA_NamePropertyId})
        cache->AddProperty(id);

    std::vector<ComPtr<IUIAutomationElement>> pending{root};
    std::vector<Button> buttons;
    ULONGLONG deadline = GetTickCount64() + 3000;
    for (size_t i = 0; i < pending.size() && pending.size() < 1000 && GetTickCount64() < deadline; i++) {
        ComPtr<IUIAutomationElementArray> children;
        int count = 0;
        if (FAILED(pending[i]->FindAllBuildCache(TreeScope_Children, controls.Get(), cache.Get(), &children)) ||
            !children || FAILED(children->get_Length(&count)))
            continue;
        for (int c = 0; c < count; c++) {
            ComPtr<IUIAutomationElement> child;
            RECT rc{}, common;
            CONTROLTYPEID type = 0;
            if (FAILED(children->GetElement(c, &child)) || FAILED(child->get_CachedBoundingRectangle(&rc)) ||
                FAILED(child->get_CachedControlType(&type)))
                continue;
            if (!IsRectEmpty(&rc) && !IntersectRect(&common, &rc, &zone)) continue;
            if (type != UIA_ButtonControlTypeId) {
                pending.push_back(child);
                continue;
            }
            BSTR id = nullptr, name = nullptr;
            child->get_CachedAutomationId(&id);
            child->get_CachedName(&name);
            buttons.push_back({rc, std::wstring(id ? id : L"") + L"|" + (name ? name : L"")});
            SysFreeString(id);
            SysFreeString(name);
        }
    }

    // One name proves little. Three alike side by side, in this order, are the caption buttons.
    auto leftOf = [&](const RECT& next, int role) -> const Button* {
        for (const Button& b : buttons)
            if (HasRoleName(role, b.text) && std::abs(b.rc.right - next.left) <= dip(8) &&
                std::abs(b.rc.top - next.top) <= dip(2) && std::abs(b.rc.bottom - next.bottom) <= dip(2) &&
                std::abs((b.rc.right - b.rc.left) - (next.right - next.left)) <= dip(6))
                return &b;
        return nullptr;
    };
    for (const Button& close : buttons) {
        if (!HasRoleName(ROLE_CLOSE, close.text) || close.rc.right - close.rc.left < dip(16)) continue;
        const Button* max = leftOf(close.rc, ROLE_MAX);
        const Button* min = max ? leftOf(max->rc, ROLE_MIN) : nullptr;
        if (!min) continue;
        found[ROLE_MIN] = min->rc;
        found[ROLE_MAX] = max->rc;
        found[ROLE_CLOSE] = close.rc;
        return true;
    }
    return false;
}

static void StoreNamed(Overlay* o, UINT dpi, const RECT* found) {
    Named& named = o->named[!!IsZoomed(o->parent)];
    RECT client;
    GetClientRect(o->parent, &client);
    named = {.dpi = dpi};
    for (int role = 0; role < ROLE_COUNT; role++) {
        named.rc[role] = found[role];
        MapWindowPoints(nullptr, o->parent, (POINT*)&named.rc[role], 2);
        OffsetRect(&named.rc[role], -client.right, 0);
    }
}

static bool FindByName(Overlay* o, UINT dpi, int right, int firstY, Look* look) {
    auto dip = [dpi](int v) { return MulDiv(v, dpi, 96); };
    Named& named = o->named[!!IsZoomed(o->parent)];
    RECT client;
    GetClientRect(o->parent, &client);
    const RECT& close = named.rc[ROLE_CLOSE];
    if (named.dpi != dpi || right - (client.right + close.right) > dip(12)) {
        ULONGLONG now = GetTickCount64();
        // shortcut: gives up two minutes after the first look, raise it if a program takes longer to load
        if (!g_isTool && named.searches < 7 && now >= named.nextSearch) {
            named.nextSearch = now + (1000ull << named.searches++);
            PostThreadMessageW(g_threadId, g_msgSearch, (WPARAM)o->parent, dpi);
        }
        return false;
    }
    for (int role = 0; role < ROLE_COUNT; role++)
        look->slots[role] = {(int)(client.right + named.rc[role].left), (int)(client.right + named.rc[role].right)};
    int top = close.top <= firstY + dip(10) ? firstY : close.top;
    look->cover = {look->slots[ROLE_MIN].left, top, right, close.bottom};
    return true;
}

// Programs answer hit tests with the button under a point, whatever their version, theme or scaling.
// Some do it in the window itself, others (Office, Terminal) in a child window.
static bool FindButtons(Overlay* o, UINT dpi, Look* look) {
    HWND parent = o->parent;
    auto dip = [dpi](int v) { return MulDiv(v, dpi, 96); };
    RECT client, window;
    GetClientRect(parent, &client);
    GetWindowRect(parent, &window);
    POINT origin{};
    ClientToScreen(parent, &origin);

    int firstY = 0, right = client.right;
    MONITORINFO mi{.cbSize = sizeof(mi)};
    GetMonitorInfoW(MonitorFromWindow(parent, MONITOR_DEFAULTTONEAREST), &mi);
    if (IsZoomed(parent)) {  // the edges of a maximized window can be off screen
        window.top = std::max(window.top, mi.rcWork.top);
        firstY = std::max(0L, mi.rcWork.top - origin.y);
        right = std::min((LONG)right, mi.rcWork.right - origin.x);
    }
    if (origin.y - window.top > dip(12)) return false;  // standard title bar, drawn by Windows

    RECT covered;
    bool fullScreen = IntersectRect(&covered, &window, &mi.rcMonitor) && EqualRect(&covered, &mi.rcMonitor) &&
                      !IsZoomed(parent);
    SIZE fixed = o->fixed.cx ? o->fixed : g_settings.fixed;
    if (fixed.cx) {
        if (fullScreen) return false;
        int w = dip(fixed.cx);
        for (int role = 0; role < ROLE_COUNT; role++)
            look->slots[role] = {right - w * (ROLE_COUNT - role), right - w * (ROLE_COUNT - role - 1)};
        look->cover = {right - w * ROLE_COUNT, firstY, right, firstY + dip(fixed.cy)};
        return true;
    }

    auto at = [&](int x, int y) { return POINT{origin.x + x, origin.y + y}; };
    int probeY = firstY + dip(14);
    POINT inClose = at(right - dip(20), probeY);
    if (!o->source || !IsWindow(o->source) || RoleAt(o->source, inClose) != ROLE_CLOSE) {
        o->source = FindSource(parent, inClose, ROLE_CLOSE);
        if (!o->source)
            return !fullScreen && (FindByMaximize(parent, dpi, right, firstY, look) ||
                                   (!g_hitTimedOut && FindByName(o, dpi, right, firstY, look)));
    }

    std::fill_n(look->slots, ROLE_COUNT, Slot{INT_MAX, 0});
    int edge = right, left = right - dip(20);
    for (int x = left; x < edge && RoleAt(o->source, at(x, probeY)) == ROLE_CLOSE; x++) right = x + 1;
    for (int x = right - 1; x >= std::max(0, edge - dip(300)); x--) {
        int role = RoleAt(o->source, at(x, probeY));
        if (role < 0) break;
        look->slots[role].left = x;
        look->slots[role].right = std::max(look->slots[role].right, x + 1);
        left = x;
    }

    int x = (look->slots[ROLE_CLOSE].left + look->slots[ROLE_CLOSE].right) / 2, top = probeY, bottom = probeY;
    while (top > firstY && RoleAt(o->source, at(x, top - 1)) == ROLE_CLOSE) top--;
    while (bottom < firstY + dip(80) && RoleAt(o->source, at(x, bottom)) == ROLE_CLOSE) bottom++;
    RECT source;  // Terminal's child window gives the same answer below its own edge
    GetWindowRect(o->source, &source);
    bottom = std::min((LONG)bottom, source.bottom - origin.y);
    // The window's resize border hides the outer edge of the buttons from hit tests
    if (top <= firstY + dip(10)) top = firstY;
    if (edge - right <= dip(12)) right = edge;
    look->cover = {left, top, right, bottom};
    return true;
}

static bool IsClose(COLORREF a, COLORREF b) {
    return std::abs(GetRValue(a) - GetRValue(b)) <= 4 && std::abs(GetGValue(a) - GetGValue(b)) <= 4 &&
           std::abs(GetBValue(a) - GetBValue(b)) <= 4;
}

// The strip to the left of the buttons has what must be behind the circles: gradients and lines included.
static bool SampleBackground(HWND parent, Look* look) {
    const int kGap = 3, kFar = MulDiv(8, look->dpi, 96), kBelow = 3;
    RECT rc = look->cover;
    MapWindowPoints(parent, nullptr, (POINT*)&rc, 2);
    int height = rc.bottom - rc.top, middle = MulDiv(6, look->dpi, 96);
    if (height <= middle) return false;
    auto isOurs = [&](int x, int y) { return GetAncestor(WindowFromPoint({x, y}), GA_ROOT) == parent; };
    auto onScreen = [](int x, int y) { return MonitorFromPoint({x, y}, MONITOR_DEFAULTTONULL) != nullptr; };
    if (!onScreen(rc.left - kGap, rc.top + middle)) return false;
    for (int y : {0, middle, height - 1})  // covered by another window
        if (onScreen(rc.left - kGap, rc.top + y) && !isOurs(rc.left - kGap, rc.top + y)) return false;

    int left = rc.left - kFar, w = rc.right - left, h = height + kBelow;
    BITMAPINFO bi{};
    bi.bmiHeader = {.biSize = sizeof(BITMAPINFOHEADER), .biWidth = w, .biHeight = -h,
                    .biPlanes = 1, .biBitCount = 32, .biCompression = BI_RGB};
    RGBQUAD* px = nullptr;
    HDC screen = GetDC(nullptr), dc = CreateCompatibleDC(screen);
    HBITMAP bitmap = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, (void**)&px, nullptr, 0);
    HGDIOBJ old = bitmap ? SelectObject(dc, bitmap) : nullptr;
    // Reading the screen can take milliseconds whatever the size, so everything is read at once
    bool ok = bitmap && BitBlt(dc, 0, 0, w, h, screen, left, rc.top, SRCCOPY);
    if (ok) {
        GdiFlush();
        auto color = [&](int x, int y) {
            const RGBQUAD& q = px[y * w + x];
            return RGB(q.rgbRed, q.rgbGreen, q.rgbBlue);
        };
        look->bg = color(kFar - kGap, middle);
        look->rows.assign(height, look->bg);
        for (int y = 0; y < height; y++) {
            COLORREF c = color(kFar - kGap, y);
            // Where the two columns differ there is an icon or a text, not the background
            if (onScreen(rc.left - kGap, rc.top + y) && IsClose(c, color(0, y))) look->rows[y] = c;
            else if (y) look->rows[y] = look->rows[y - 1];
        }
        COLORREF inner = color(w - EDGE - 2, h - 1);
        bool visible = onScreen(rc.right - 1, rc.bottom + kBelow - 1) && isOurs(rc.right - EDGE - 2, rc.bottom + kBelow - 1);
        for (int i = 0; i < EDGE; i++) {
            COLORREF c = color(w - 1 - i, h - 1);
            look->side[i] = visible && !IsClose(c, inner) ? c : CLR_INVALID;
        }
    }
    if (bitmap) SelectObject(dc, old);
    DeleteObject(bitmap);
    DeleteDC(dc);
    ReleaseDC(nullptr, screen);
    return ok;
}

static void Place(Overlay* o) {
    POINT pt{o->look.cover.left, o->look.cover.top};
    ClientToScreen(o->parent, &pt);
    SetWindowPos(o->wnd, nullptr, pt.x, pt.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
}

// Some programs (Civil 3D) come to the front without bringing the windows they own
static void KeepAbove(Overlay* o) {
    HWND above = GetWindow(o->parent, GW_HWNDPREV);
    for (HWND h = above; h; h = GetWindow(h, GW_HWNDPREV))
        if (h == o->wnd) return;
    auto isTopmost = [](HWND h) { return (GetWindowLongW(h, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0; };
    HWND after = isTopmost(o->parent) ? HWND_TOPMOST : !above || isTopmost(above) ? HWND_NOTOPMOST : above;
    SetWindowPos(o->wnd, after, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
}

static bool IsShown(HWND hWnd) {
    DWORD cloaked = 0;  // suspended Store apps and other virtual desktops
    DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    return IsWindowVisible(hWnd) && !cloaked;
}

static bool IsCursorOver(Overlay* o) {
    POINT pt;
    RECT rc;
    return IsWindowVisible(o->wnd) && GetCursorPos(&pt) && GetWindowRect(o->wnd, &rc) && PtInRect(&rc, pt) &&
           GetAncestor(WindowFromPoint(pt), GA_ROOT) == o->parent;
}

static void Update(Overlay* o, bool sample) {
    if (!o->wnd || IsIconic(o->parent)) return;  // Windows hides owned windows along with a minimized one

    Look look = o->look;
    look.dpi = GetDpiForWindow(o->parent);
    g_hitTimedOut = false;
    bool found = IsShown(o->parent) && FindButtons(o, look.dpi, &look);
    if (g_hitTimedOut) return;  // keep what is there and try again on the next timer
    if (found && (sample || !o->sampled) && SampleBackground(o->parent, &look)) o->sampled = true;
    if (!found || !o->sampled) {
        ShowWindow(o->wnd, SW_HIDE);
        o->drawn = false;
        return;
    }
    look.active = GetForegroundWindow() == o->parent;
    look.hover = o->hover;
    look.maximized = IsZoomed(o->parent);
    // Windows squares the corners of snapped windows
    static auto isArranged =
        (BOOL(WINAPI*)(HWND))GetProcAddress(GetModuleHandleW(L"user32.dll"), "IsWindowArranged");
    look.rounded = !look.maximized && !(isArranged && isArranged(o->parent));

    bool changed = !o->drawn || !EqualRect(&look.cover, &o->look.cover) || look.maximized != o->look.maximized ||
                   look.rounded != o->look.rounded || look.rows != o->look.rows ||
                   !std::equal(look.side, look.side + EDGE, o->look.side) ||
                   look.bg != o->look.bg || look.hover != o->look.hover ||
                   look.active != o->look.active || look.dpi != o->look.dpi ||
                   !std::equal(look.slots, look.slots + ROLE_COUNT, o->look.slots);
    o->look = look;
    Place(o);
    // Unless the window itself answers hit tests, a child may get the mouse messages: poll the cursor
    if (g_isTool || o->source != o->parent) SetTimer(o->wnd, TIMER_HOVER, 100, nullptr);
    else KillTimer(o->wnd, TIMER_HOVER);
    if (changed) Draw(o);
    if (o->drawn && !(GetWindowLongW(o->wnd, GWL_STYLE) & WS_VISIBLE)) ShowWindow(o->wnd, SW_SHOWNA);
    KeepAbove(o);
}

static void SetHover(Overlay* o, bool hover) {
    if (o->hover == hover) return;
    o->hover = o->look.hover = hover;
    if (o->drawn) Draw(o);
}

static std::vector<Overlay*> g_external;  // used only by the tool process's thread

static LRESULT CALLBACK OverlayProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* o = (Overlay*)GetWindowLongPtrW(hWnd, GWLP_USERDATA);
    switch (msg) {
        case WM_TIMER:
            if (wParam == TIMER_SOON) KillTimer(hWnd, TIMER_SOON);
            if (!o) return 0;
            if (wParam == TIMER_HOVER) {
                SetHover(o, IsCursorOver(o));
                return 0;
            }
            if (!IsCursorOver(o)) o->hover = false;
            Update(o, true);
            return 0;
        case WM_NCDESTROY:
            if (o) o->wnd = nullptr;
            if (o && g_isTool) {
                if (o->moveHook) UnhookWinEvent(o->moveHook);
                std::erase(g_external, o);
                delete o;
            }
            break;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

static void CreateOverlay(Overlay* o) {
    if (o->wnd) return;
    // Owned popup, always above the program: DirectComposition output would cover a child window.
    // WS_EX_TRANSPARENT leaves the mouse to the program.
    o->wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
                             kOverlayClass, nullptr, WS_POPUP, 0, 0, 0, 0, o->parent, nullptr, g_instance, nullptr);
    if (!o->wnd) {
        Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
        return;
    }
    SetWindowLongPtrW(o->wnd, GWLP_USERDATA, (LONG_PTR)o);
    // shortcut: theme changes are noticed by polling once a second, hook the program's repaint if that is too slow
    SetTimer(o->wnd, TIMER_POLL, 1000, nullptr);
    SetTimer(o->wnd, TIMER_SOON, 80, nullptr);
}

// ---------------- the program's windows ----------------
static LRESULT CALLBACK ParentProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, DWORD_PTR ref) {
    auto* o = (Overlay*)ref;
    if (msg == g_msgAttach) {
        CreateOverlay(o);
        return 0;
    }
    if (msg == g_msgDetach) {
        if (o->wnd) DestroyWindow(o->wnd);
        o->detached = true;
        std::lock_guard lock(g_mutex);
        std::erase(g_windows, hWnd);
        return (LRESULT)o;
    }
    if (msg == g_msgFound) {
        StoreNamed(o, (UINT)wParam, (const RECT*)lParam);
        Update(o, true);
        return 0;
    }
    if (msg == g_msgRedraw) {
        o->drawn = false;
        Update(o, true);
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        {
            std::lock_guard lock(g_mutex);
            std::erase(g_windows, hWnd);
        }
        LRESULT result = DefSubclassProc(hWnd, msg, wParam, lParam);
        if (!o->detached) delete o;
        return result;
    }

    LRESULT result = DefSubclassProc(hWnd, msg, wParam, lParam);
    switch (msg) {
        case WM_NCMOUSEMOVE:
            SetHover(o, RoleFromHit(wParam) >= 0);
            break;
        case WM_MOUSEMOVE:
        case WM_MOUSELEAVE:
        case WM_NCMOUSELEAVE:
            SetHover(o, (g_settings.fixed.cx || !o->source) && IsCursorOver(o));
            break;
        case WM_WINDOWPOSCHANGED: {
            const UINT kOther = SWP_FRAMECHANGED | SWP_SHOWWINDOW | SWP_HIDEWINDOW;
            UINT flags = ((WINDOWPOS*)lParam)->flags;
            if ((flags & (SWP_NOSIZE | kOther)) == SWP_NOSIZE) {
                if (o->wnd && !(flags & SWP_NOMOVE)) Place(o);
                break;
            }
            [[fallthrough]];
        }
        case WM_NCACTIVATE:
        case WM_DPICHANGED:
            if (msg != WM_NCACTIVATE) Update(o, false);
            // The program repaints its title bar a moment later; look at its color then
            if (o->wnd) SetTimer(o->wnd, TIMER_SOON, 80, nullptr);
            break;
    }
    return result;
}

static bool IsAppWindow(HWND hWnd) {
    LONG style = GetWindowLongW(hWnd, GWL_STYLE);  // Electron windows can lack WS_SYSMENU
    return IsWindowVisible(hWnd) && GetAncestor(hWnd, GA_ROOT) == hWnd &&
           ((style & WS_SYSMENU) || (style & WS_CAPTION) == WS_CAPTION) &&
           !(GetWindowLongW(hWnd, GWL_EXSTYLE) & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE));
}

static void AttachTo(HWND hWnd) {
    if (!IsAppWindow(hWnd)) return;
    {
        std::lock_guard lock(g_mutex);
        if (std::find(g_windows.begin(), g_windows.end(), hWnd) != g_windows.end()) return;
        g_windows.push_back(hWnd);
    }
    auto* o = new Overlay{.parent = hWnd};
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, ParentProc, (DWORD_PTR)o)) {
        SendMessageW(hWnd, g_msgAttach, 0, 0);
        return;
    }
    Wh_Log(L"Subclassing %p failed", hWnd);
    delete o;
    std::lock_guard lock(g_mutex);
    std::erase(g_windows, hWnd);
}

static void CALLBACK OnWindowShown(HWINEVENTHOOK, DWORD, HWND hWnd, LONG object, LONG child, DWORD, DWORD) {
    if (object == OBJID_WINDOW && child == CHILDID_SELF) AttachTo(hWnd);
}

static BOOL CALLBACK AttachToOwn(HWND hWnd, LPARAM) {
    DWORD pid;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId()) AttachTo(hWnd);
    return TRUE;
}

static DWORD WINAPI WatchThread(void* ready) {
    HWINEVENTHOOK hook = SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_SHOW, nullptr, OnWindowShown,
                                         GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT);
    MSG msg;
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);  // creates the queue that Wh_ModUninit posts to
    SetEvent((HANDLE)ready);
    if (!hook) return 0;  // sandboxed process without access to windows
    HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    EnumWindows(AttachToOwn, 0);
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!msg.hwnd && msg.message == g_msgSearch) {
            HWND hWnd = (HWND)msg.wParam;
            RECT before, after, found[ROLE_COUNT];
            if (GetWindowRect(hWnd, &before) && SearchByName(hWnd, (UINT)msg.lParam, found) &&
                GetWindowRect(hWnd, &after) && EqualRect(&before, &after))
                SendMessageW(hWnd, g_msgFound, msg.lParam, (LPARAM)found);
        } else {
            DispatchMessageW(&msg);
        }
    }
    if (SUCCEEDED(com)) CoUninitialize();
    UnhookWinEvent(hook);
    return 0;
}

// ---------------- windows of programs that Windhawk can't load into ----------------
struct ExternalApp {
    std::wstring name;
    SIZE fixed;
};

static std::vector<ExternalApp> ReadExternalApps() {
    std::vector<ExternalApp> apps;
    for (int i = 0;; i++) {
        PCWSTR entry = Wh_GetStringSetting(L"externalApps[%d]", i);
        ExternalApp app{entry, {}};
        int w, h, name = 0;
        if (swscanf(entry, L"%d %d %n", &w, &h, &name) == 2 && name && w >= 16 && w <= 100 && h >= 16 && h <= 100)
            app = {entry + name, {w, h}};
        Wh_FreeStringSetting(entry);
        if (app.name.empty()) {
            // Last, so that an entry in the settings wins
            apps.push_back({L"steamwebhelper.exe", {32, 32}});
            apps.push_back({L"SocialClubHelper.exe", {39, 41}});  // Rockstar Games Launcher
            return apps;
        }
        apps.push_back(app);
    }
}

static const ExternalApp* FindExternalApp(DWORD pid, const std::vector<ExternalApp>& apps) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return nullptr;
    wchar_t path[MAX_PATH];
    DWORD length = MAX_PATH;
    bool ok = QueryFullProcessImageNameW(process, 0, path, &length);
    CloseHandle(process);
    PCWSTR slash = ok ? wcsrchr(path, L'\\') : nullptr;
    for (const ExternalApp& app : apps)
        if (slash && !_wcsicmp(app.name.c_str(), slash + 1)) return &app;
    return nullptr;
}

static void CALLBACK OnExternalMoved(HWINEVENTHOOK, DWORD, HWND hWnd, LONG object, LONG, DWORD, DWORD) {
    if (object != OBJID_WINDOW) return;
    for (Overlay* o : g_external) {
        if (o->parent != hWnd) continue;
        RECT client;
        GetClientRect(hWnd, &client);
        // The cover reaches the right edge, so another right edge means another size
        if (o->drawn && client.right == o->look.cover.right && !!IsZoomed(hWnd) == o->look.maximized) Place(o);
        else Update(o, false);
        SetTimer(o->wnd, TIMER_SOON, 80, nullptr);
    }
}

static void CALLBACK OnForegroundChanged(HWINEVENTHOOK, DWORD, HWND, LONG, LONG, DWORD, DWORD) {
    for (Overlay* o : g_external) SetTimer(o->wnd, TIMER_SOON, 80, nullptr);
}

static BOOL CALLBACK AttachExternal(HWND hWnd, LPARAM lParam) {
    DWORD pid;
    if (!IsAppWindow(hWnd) || !GetWindowThreadProcessId(hWnd, &pid) ||
        std::any_of(g_external.begin(), g_external.end(), [&](Overlay* o) { return o->parent == hWnd; }))
        return TRUE;
    const ExternalApp* app = FindExternalApp(pid, *(const std::vector<ExternalApp>*)lParam);
    if (!app) return TRUE;
    // Without hit tests, only a window that can be maximized is known to have the three buttons
    const LONG kBoxes = WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_THICKFRAME;
    if (app->fixed.cx && (GetWindowLongW(hWnd, GWL_STYLE) & kBoxes) != kBoxes) return TRUE;
    // shortcut: owning a window of another process joins both input queues, use one thread per program
    // if a frozen program in externalApps ever blocks the others
    auto* o = new Overlay{.parent = hWnd};
    o->fixed = app->fixed;
    CreateOverlay(o);
    if (!o->wnd) {
        delete o;
        return TRUE;
    }
    o->moveHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
                                  OnExternalMoved, pid, 0, WINEVENT_OUTOFCONTEXT);
    g_external.push_back(o);
    return TRUE;
}

static DWORD WINAPI ExternalThread(void* ready) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    MSG msg;
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    SetEvent((HANDLE)ready);
    HWINEVENTHOOK hook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                                         OnForegroundChanged, 0, 0, WINEVENT_OUTOFCONTEXT);
    auto apps = ReadExternalApps();
    EnumWindows(AttachExternal, (LPARAM)&apps);
    SetTimer(nullptr, 0, 1000, nullptr);  // looks for new windows
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!msg.hwnd && msg.message == WM_TIMER) {
            EnumWindows(AttachExternal, (LPARAM)&apps);
        } else if (!msg.hwnd && msg.message == g_msgRedraw) {
            apps = ReadExternalApps();
            while (!g_external.empty()) DestroyWindow(g_external.back()->wnd);
            EnumWindows(AttachExternal, (LPARAM)&apps);
        } else {
            DispatchMessageW(&msg);
        }
    }
    while (!g_external.empty()) DestroyWindow(g_external.back()->wnd);
    if (hook) UnhookWinEvent(hook);
    return 0;
}

// ---------------- start and stop, both in the programs and in the tool process ----------------
static bool Start(LPTHREAD_START_ROUTINE threadProc) {
    LoadSettings();
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)OverlayProc, &g_instance);
    g_msgAttach = RegisterWindowMessageW(L"Attach_" WH_MOD_ID);
    g_msgDetach = RegisterWindowMessageW(L"Detach_" WH_MOD_ID);
    g_msgRedraw = RegisterWindowMessageW(L"Redraw_" WH_MOD_ID);
    g_msgSearch = RegisterWindowMessageW(L"Search_" WH_MOD_ID);
    g_msgFound = RegisterWindowMessageW(L"Found_" WH_MOD_ID);

    WNDCLASSW wc{.lpfnWndProc = OverlayProc, .hInstance = g_instance, .lpszClassName = kOverlayClass};
    if (!RegisterClassW(&wc)) {
        Wh_Log(L"RegisterClass failed: %u", GetLastError());
        return false;
    }

    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, threadProc, ready, 0, &g_threadId);
    if (g_thread) WaitForSingleObject(ready, INFINITE);
    CloseHandle(ready);
    if (!g_thread) UnregisterClassW(kOverlayClass, g_instance);
    return g_thread != nullptr;
}

static std::vector<HWND> CurrentWindows() {
    std::lock_guard lock(g_mutex);
    return g_windows;
}

static void Stop() {
    PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    for (HWND hWnd : CurrentWindows()) {
        auto* o = (Overlay*)SendMessageW(hWnd, g_msgDetach, 0, 0);  // null if the window is already gone
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, ParentProc);
        delete o;
    }
    UnregisterClassW(kOverlayClass, g_instance);
}

static bool IsWindhawkProcess() {
    wchar_t path[MAX_PATH] = L"";
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    PCWSTR slash = wcsrchr(path, L'\\');
    return slash && !_wcsicmp(slash + 1, L"windhawk.exe");
}

static BOOL WhTool_ModInit() {
    g_isTool = true;
    return Start(ExternalThread);
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// Changed so that only windhawk.exe uses it; other programs run the mod directly.

static bool g_isToolModProcessLauncher;
static HANDLE g_toolModProcessMutex;

static void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    if (!IsWindhawkProcess()) {
        // The helper processes of browsers and Electron apps have no windows
        if (wcsstr(GetCommandLineW(), L"--type=") || wcsstr(GetCommandLineW(), L"-contentproc")) return FALSE;
        if (FindExternalApp(GetCurrentProcessId(), ReadExternalApps())) return FALSE;  // drawn by the tool process
        return Start(WatchThread);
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

    LoadSettings();
    if (g_isTool) PostThreadMessageW(g_threadId, g_msgRedraw, 0, 0);
    for (HWND hWnd : CurrentWindows()) SendMessageW(hWnd, g_msgRedraw, 0, 0);
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    Stop();
    if (g_isTool) ExitProcess(0);
}
