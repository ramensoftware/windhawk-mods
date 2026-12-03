// ==WindhawkMod==
// @id              windowstack
// @name            WindowStack
// @description     Pin windows on top, manage their stacking order from a compact glass pill on the screen edge, switch between them with the mouse wheel, and have Windows remember where every window goes
// @version         1.2.0
// @author          rockinggreninja-bot
// @github          https://github.com/rockinggreninja-bot
// @include         explorer.exe
// @compilerOptions -lgdiplus -lgdi32 -ldwmapi -luser32 -lshell32 -lshlwapi -lshcore -ladvapi32 -lversion -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# WindowStack

**Keep the windows you need always in view, and control their order from one small glass pill.**

WindowStack adds a pin button to your windows, a compact translucent pill on the edge of your screen to
manage everything you have pinned, and a memory for where each window likes to live.

## What it does

### Pin any window on top
A small pin button appears next to the minimize, maximize and close buttons of your windows. Click it and the
window stays above everything else. Click again to unpin. The same thing works from the keyboard (see Hotkeys).

### The pill
* It stays out of sight until you pin a **second** window, then slides in at the edge of your screen.
* **Collapsed**, it is a tiny handle with one dot for each pinned window.
* **Expanded**, it lists your pinned windows. Click a row to bring that window forward, click the pin icon on a
  row to unpin it, or drag a row up or down to change the stacking order. The real windows follow the list:
  the window at the top is the one on top of the others.
* Drag the handle or the header up and down to place the pill where you like. The position is remembered
  (separately for each monitor).
* Click the **gear** (or right-click the header) for quick options: display style, which edge, theme,
  which monitor, reset the position, unpin everything, and clear saved window positions.

### Two ways to list windows
* **Icon + application name** (compact), or
* **Application name + thumbnail** (a small live preview of each window).

### Switch windows with the mouse wheel
Put the cursor on the dots of the collapsed pill and scroll. Each notch brings the next (or previous) pinned
window to the front and shows its name in a small pop-up. The wheel is only captured while your cursor is on
the pill, so scrolling anywhere else is never affected.

### Expand on hover (with its own button)
With "Expand the pill on" set to Hover, a small chevron button sits above the dots. Rest the cursor on that
button to expand the pill. Resting on the dots never expands it, so the mouse wheel stays free there.

### Remember window positions
Windows reopen where you left them: position, size, maximized state, the monitor they were on, and whether
they were pinned. If a monitor is unplugged, windows come back on a visible part of your main screen instead
of off-screen.

### Looks and feel
Real Windows glass (the same system blur used by Windows itself) with a tint, soft light along the edge, a
gentle shadow, rounded corners, and spring animations that follow your monitor's refresh rate. Dark and light
themes, optional extra blur and color boost, and it respects Windows' "reduce animations" and "transparency
effects" settings.

## Hotkeys
Set them in the mod settings, for example `Ctrl+Alt+P`. Leave a box empty to turn that hotkey off. Every
hotkey needs at least one of Ctrl, Alt, Shift or Win.

| Default | Action |
|---|---|
| Ctrl+Alt+P | Pin or unpin the window you are using |
| Ctrl+Alt+W | Show or hide the pill |
| Ctrl+Alt+Down | Next pinned window |
| Ctrl+Alt+Up | Previous pinned window |

## Good to know
* Windows that run **as administrator** cannot be pinned or moved (Windows blocks this on purpose). You will
  see a short message if you try.
* Some apps draw their own title bar. The pin button is placed where the standard buttons usually are; if it
  looks off for a particular app, use the hotkey or the pill instead.
* The pill hides itself while a full-screen app is active on its monitor.
* If Windows has **Transparency effects** turned off (or Energy saver is on), the pill uses a solid look
  instead of glass, and switches back by itself.
* Settings you change from the pill's gear menu win over the same setting here until you change that setting
  here again.
* Your saved positions and choices live in `%LOCALAPPDATA%\WindowStack\state.jsonl`. Deleting that file resets
  them.

## Troubleshooting
* **No glass, just a flat color** - check Windows Settings > Personalization > Colors > Transparency effects,
  and that "Background blur" is on below. The Windhawk log says why glass could not start.
* **A window will not pin** - it is probably running as administrator.
* **A hotkey does nothing** - another program may already own it. Pick a different combination.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enabled: true
  $name: Turn WindowStack on
  $description: Master switch. When off, pinned windows go back to normal and all buttons and the pill are hidden. Your pins are remembered and return when you turn it on again.
- pinOverlay: true
  $name: Show a pin button on windows
  $description: Adds a small pin button next to each window's minimize, maximize and close buttons.
- autoShowPill: true
  $name: Show the pill automatically
  $description: The pill appears by itself once two or more windows are pinned. If off, use the show or hide hotkey instead.
- positionMemory: true
  $name: Remember where windows were
  $description: Saves each window's position, size and monitor so it can be put back next time you open it.
- displayMode: icon
  $name: How to list pinned windows
  $description: Choose a compact list of icons and names, or names with a small preview of each window.
  $options:
  - icon: Icon and application name
  - thumb: Application name and thumbnail
- theme: system
  $name: Color theme
  $description: Follow your Windows setting, or force the pill to dark or light.
  $options:
  - system: Follow Windows
  - dark: Dark
  - light: Light
- animations: true
  $name: Smooth animations
  $description: Slides, springs and fades. Turn off for instant changes. Windows' own reduce animations setting is always respected.
- blur: true
  $name: Glass blur effect
  $description: Blurs what is behind the pill like frosted glass. If off, or if Windows has transparency effects turned off, a solid color is used instead.
- opacity: 60
  $name: Glass tint strength (5 to 95)
  $description: How much color is laid over the glass. Lower is clearer, higher is more solid and easier to read over busy backgrounds.
- blurStrength: 0
  $name: Extra blur (0 to 100)
  $description: Adds more blur on top of Windows' own. 0 keeps the standard Windows blur.
- glassSaturation: 100
  $name: Glass color boost (100 to 200)
  $description: Makes the colors showing through the glass more vivid. 100 is natural.
- shadow: true
  $name: Soft shadow
  $description: A gentle shadow around the pill and its menu so they lift off the desktop.
- pillSide: right
  $name: Screen edge
  $description: Which side of the screen the pill sits on.
  $options:
  - left: Left edge
  - right: Right edge
- pillMonitor: primary
  $name: Show the pill on
  $description: Always on your main monitor, or follow the monitor you are working on. When following, the pill moves after you stay on another monitor for a moment.
  $options:
  - primary: Main monitor
  - active: Monitor of the active window
- expandMode: hover
  $name: Open the pill by
  $description: Hover shows a small expand button above the dots - rest the cursor on it to open the pill. The dots stay free for the mouse wheel. Click only opens it when you click.
  $options:
  - hover: Hovering the expand button
  - click: Clicking only
- autoCollapse: true
  $name: Close the pill by itself
  $description: Collapses the pill back to its handle after you stop using it. If off, it stays open until you close it with the arrow.
- autoCollapseSeconds: 4
  $name: Close delay for click mode (1 to 60 seconds)
  $description: How long to wait before closing when the pill was opened by clicking. In hover mode it closes shortly after the cursor leaves.
- activateReorders: true
  $name: Clicked windows move to the top of the list
  $description: When you bring a pinned window forward, it also becomes first in the list. Turn off to keep exactly the order you set by dragging.
- thumbnails: live
  $name: Window previews
  $description: Used when the list shows thumbnails. Live is smooth but uses a little more power, snapshots refresh every few seconds, off shows icons only.
  $options:
  - live: Live previews
  - static: Snapshots
  - off: Off
- restorePositions: true
  $name: Put windows back where they were
  $description: When an app opens, move it to its saved position and size.
- restoreMaximized: true
  $name: Restore maximized windows
  $description: Reopen windows maximized if they were maximized last time.
- restorePinned: true
  $name: Restore pinned windows
  $description: Pin windows again automatically if they were pinned last time, in the same order.
- hotkeyTogglePill: Ctrl+Alt+W
  $name: Hotkey - show or hide the pill
  $description: Example Ctrl+Alt+W. Use Ctrl, Alt, Shift or Win plus a key (letters, numbers, F1 to F24, arrows, Home, End, PageUp, PageDown, Space, Tab). Leave empty to disable.
- hotkeyTogglePin: Ctrl+Alt+P
  $name: Hotkey - pin or unpin the active window
  $description: Pins the window you are using, or unpins it if it is already pinned. Leave empty to disable.
- hotkeyNext: Ctrl+Alt+Down
  $name: Hotkey - next pinned window
  $description: Brings the next pinned window to the front. Leave empty to disable.
- hotkeyPrev: Ctrl+Alt+Up
  $name: Hotkey - previous pinned window
  $description: Brings the previous pinned window to the front. Leave empty to disable.
*/
// ==/WindhawkModSettings==

#include <dwmapi.h>
#include <shellscalingapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <windows.h>
#include <windowsx.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>
#include <unordered_map>
#include <vector>
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif
#include <dispatcherqueue.h>
#undef GetCurrentTime
// Windows.UI.Composition: the compositor that draws the glass (see the Glass section).
#include <gdiplus.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.h>
namespace gp = Gdiplus;

// ===================================================================
// Constants, small helpers
// ===================================================================
enum : UINT { WM_WS_RELOAD = WM_APP + 1, WM_WS_QUIT, WM_WS_WHEEL };
enum : UINT_PTR {
    T_RECONCILE = 1,
    T_ANIM = 2,
    T_PENDING = 3,
    T_ZCHECK = 4
};  // controller timers
enum { HK_PILL = 1, HK_PIN, HK_NEXT, HK_PREV };
enum {
    DWA_TRANSITIONS_OFF = 3,
    DWA_CAPTION_BTN_BOUNDS = 5,
    DWA_FRAME_BOUNDS = 9,
    DWA_CLOAKED = 14,
    DWA_DARK = 20
};

static inline int imin(int a, int b) {
    return a < b ? a : b;
}
static inline int imax(int a, int b) {
    return a > b ? a : b;
}
static inline int iclamp(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}
static inline float Clamp01(float v) {
    return v < 0 ? 0 : (v > 1 ? 1 : v);
}
static inline float Lerp(float a, float b, float t) {
    return a + (b - a) * t;
}
static inline float Ease(float t) {
    t = Clamp01(t);
    float u = 1 - t;
    return 1 - u * u * u;
}

static std::string ToUtf8(const std::wstring& s) {
    if (s.empty())
        return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0,
                                nullptr, nullptr);
    std::string o(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, s.data(), (int)s.size(), &o[0], n, nullptr,
                        nullptr);
    return o;
}
static std::wstring FromUtf8(const std::string& s) {
    if (s.empty())
        return {};
    int n =
        MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring o(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), &o[0], n);
    return o;
}
static std::wstring Lower(std::wstring s) {
    for (auto& c : s)
        c = (wchar_t)towlower(c);
    return s;
}
static gp::Color C(int a, int r, int g, int b) {
    return gp::Color((BYTE)a, (BYTE)r, (BYTE)g, (BYTE)b);
}
static gp::Color Ca(gp::Color c, float a) {
    return gp::Color((BYTE)(c.GetA() * Clamp01(a)), c.GetR(), c.GetG(),
                     c.GetB());
}

// ===================================================================
// Settings (Windhawk schema + quick-menu overrides stored in the state file)
// ===================================================================
struct Cfg {
    bool enabled = true, pinOverlay = true, autoShow = true, posMemory = true;
    bool thumbMode = false;
    int theme = 0;  // 0 system, 1 dark, 2 light
    int opacity = 60;
    bool blur = true, anim = true, shadow = true;
    int blurStrength = 0, glassSat = 100, pillMon = 0;
    bool sideRight = true, hoverExpand = true, autoCollapse = true;
    int collapseSec = 4;
    bool activateReorders = true;
    int thumbs = 0;  // 0 live, 1 static, 2 off
    bool restorePos = true, restoreMax = true, restorePin = true;
    std::wstring hk[4];
};
static Cfg g_cfg;
static std::unordered_map<std::wstring, std::wstring>
    g_prefs;  // user overrides from the quick menu
static std::unordered_map<std::wstring, std::wstring>
    g_schemaSnap;  // last schema values (to drop stale overrides)

static std::wstring GetStr(const wchar_t* name) {
    PCWSTR s = Wh_GetStringSetting(name);
    std::wstring r = s ? s : L"";
    Wh_FreeStringSetting(s);
    return r;
}

// ===================================================================
// Persistent store: JSON Lines (one flat JSON object per line), atomic writes
// ===================================================================
struct Rec {
    std::wstring exe, cls, title, monDev;
    int rx = 0, ry = 0, w = 0,
        h = 0;  // normal rect, relative to the monitor origin
    int monW = 0, monH = 0;
    bool maximized = false, pinned = false;
    int order = 0;
    long long ts = 0;
    HWND owner =
        nullptr;  // runtime only: window currently claiming this record
};
static std::vector<Rec> g_recs;
static bool g_storeDirty = false;
static DWORD g_storeDirtyTick = 0;

typedef std::vector<std::pair<std::wstring, std::wstring>> KV;
static void JsonEsc(std::string& out, const std::wstring& v) {
    for (unsigned char c : ToUtf8(v)) {
        if (c == '"' || c == '\\') {
            out += '\\';
            out += (char)c;
        } else if (c < 0x20) {
            char b[8];
            snprintf(b, sizeof b, "\\u%04x", c);
            out += b;
        } else
            out += (char)c;
    }
}
static std::string JsonLine(const KV& kv) {
    std::string o = "{";
    for (size_t i = 0; i < kv.size(); i++) {
        if (i)
            o += ',';
        o += '"';
        o += ToUtf8(kv[i].first);
        o += "\":\"";
        JsonEsc(o, kv[i].second);
        o += '"';
    }
    return o + "}";
}
// Parses one flat object whose values are all strings (the only thing we write).
static bool JsonParseLine(const std::string& s, KV& kv) {
    size_t i = 0, n = s.size();
    auto skip = [&] {
        while (i < n && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r'))
            i++;
    };
    auto rd = [&](std::string& out) -> bool {
        if (i >= n || s[i] != '"')
            return false;
        i++;
        while (i < n && s[i] != '"') {
            if (s[i] == '\\' && i + 1 < n) {
                i++;
                if (s[i] == 'u' && i + 4 < n) {
                    unsigned v = (unsigned)strtoul(s.substr(i + 1, 4).c_str(),
                                                   nullptr, 16);
                    out += (char)(v < 0x80 ? v : '?');
                    i += 4;
                } else
                    out += s[i];
                i++;
            } else
                out += s[i++];
        }
        if (i >= n)
            return false;
        i++;
        return true;
    };
    skip();
    if (i >= n || s[i] != '{')
        return false;
    i++;
    for (;;) {
        skip();
        if (i < n && s[i] == '}')
            return true;
        std::string k, v;
        if (!rd(k))
            return false;
        skip();
        if (i >= n || s[i] != ':')
            return false;
        i++;
        skip();
        if (!rd(v))
            return false;
        kv.push_back({FromUtf8(k), FromUtf8(v)});
        skip();
        if (i < n && s[i] == ',')
            i++;
    }
}
static std::wstring KvGet(const KV& kv, const wchar_t* k) {
    for (auto& p : kv)
        if (p.first == k)
            return p.second;
    return L"";
}
static std::wstring StoreDir() {
    wchar_t b[MAX_PATH];
    if (FAILED(SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr, 0, b)))
        return L"";
    return std::wstring(b) + L"\\WindowStack";
}
static void MarkDirty() {
    g_storeDirty = true;
    g_storeDirtyTick = GetTickCount();
}

static void LoadStore() {
    std::wstring dir = StoreDir();
    if (dir.empty())
        return;
    HANDLE f = CreateFileW((dir + L"\\state.jsonl").c_str(), GENERIC_READ,
                           FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return;
    LARGE_INTEGER sz{};
    GetFileSizeEx(f, &sz);
    std::string data;
    if (sz.QuadPart > 0 && sz.QuadPart < (16 << 20)) {
        data.resize((size_t)sz.QuadPart);
        DWORD got = 0;
        if (!ReadFile(f, &data[0], (DWORD)data.size(), &got, nullptr))
            got = 0;
        data.resize(got);
    }
    CloseHandle(f);
    size_t pos = 0;
    while (pos < data.size()) {
        size_t e = data.find('\n', pos);
        if (e == std::string::npos)
            e = data.size();
        std::string line = data.substr(pos, e - pos);
        pos = e + 1;
        KV kv;
        if (!JsonParseLine(line, kv))
            continue;  // a corrupt line only loses itself
        std::wstring t = KvGet(kv, L"t");
        if (t == L"pref")
            g_prefs[KvGet(kv, L"k")] = KvGet(kv, L"v");
        else if (t == L"win") {
            Rec r;
            r.exe = KvGet(kv, L"exe");
            r.cls = KvGet(kv, L"cls");
            r.title = KvGet(kv, L"title");
            r.monDev = KvGet(kv, L"mon");
            r.rx = _wtoi(KvGet(kv, L"rx").c_str());
            r.ry = _wtoi(KvGet(kv, L"ry").c_str());
            r.w = _wtoi(KvGet(kv, L"w").c_str());
            r.h = _wtoi(KvGet(kv, L"h").c_str());
            r.monW = _wtoi(KvGet(kv, L"mw").c_str());
            r.monH = _wtoi(KvGet(kv, L"mh").c_str());
            r.maximized = KvGet(kv, L"max") == L"1";
            r.pinned = KvGet(kv, L"pin") == L"1";
            r.order = _wtoi(KvGet(kv, L"ord").c_str());
            r.ts = _wtoi64(KvGet(kv, L"ts").c_str());
            if (!r.exe.empty() && r.w > 0 && r.h > 0)
                g_recs.push_back(r);
            else if (!r.exe.empty() && r.pinned)
                g_recs.push_back(r);
        }
    }
}
static void SaveStore(bool force) {
    if (!g_storeDirty && !force)
        return;
    std::wstring dir = StoreDir();
    if (dir.empty())
        return;
    CreateDirectoryW(dir.c_str(), nullptr);
    std::string out;
    for (auto& p : g_prefs)
        out += JsonLine({{L"t", L"pref"}, {L"k", p.first}, {L"v", p.second}}) +
               "\n";
    for (auto& r : g_recs) {
        out += JsonLine({{L"t", L"win"},
                         {L"exe", r.exe},
                         {L"cls", r.cls},
                         {L"title", r.title},
                         {L"mon", r.monDev},
                         {L"rx", std::to_wstring(r.rx)},
                         {L"ry", std::to_wstring(r.ry)},
                         {L"w", std::to_wstring(r.w)},
                         {L"h", std::to_wstring(r.h)},
                         {L"mw", std::to_wstring(r.monW)},
                         {L"mh", std::to_wstring(r.monH)},
                         {L"max", r.maximized ? L"1" : L"0"},
                         {L"pin", r.pinned ? L"1" : L"0"},
                         {L"ord", std::to_wstring(r.order)},
                         {L"ts", std::to_wstring(r.ts)}}) +
               "\n";
    }
    // Write to a temp file, flush, then atomically replace: a crash never leaves a half-written state file.
    std::wstring fin = dir + L"\\state.jsonl", tmp = fin + L".tmp";
    HANDLE f = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE)
        return;
    DWORD wr = 0;
    bool ok = WriteFile(f, out.data(), (DWORD)out.size(), &wr, nullptr) &&
              wr == out.size() && FlushFileBuffers(f);
    CloseHandle(f);
    if (ok && MoveFileExW(tmp.c_str(), fin.c_str(),
                          MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        g_storeDirty = false;
    else
        DeleteFileW(tmp.c_str());
}

static void LoadSettings(bool fromWindhawk) {
    Cfg c;
    c.enabled = Wh_GetIntSetting(L"enabled") != 0;
    c.pinOverlay = Wh_GetIntSetting(L"pinOverlay") != 0;
    c.autoShow = Wh_GetIntSetting(L"autoShowPill") != 0;
    c.posMemory = Wh_GetIntSetting(L"positionMemory") != 0;
    c.opacity = iclamp(Wh_GetIntSetting(L"opacity"), 5, 95);
    c.blur = Wh_GetIntSetting(L"blur") != 0;
    c.shadow = Wh_GetIntSetting(L"shadow") != 0;
    c.blurStrength = iclamp(Wh_GetIntSetting(L"blurStrength"), 0, 100);
    c.glassSat = iclamp(Wh_GetIntSetting(L"glassSaturation"), 100, 200);
    c.anim = Wh_GetIntSetting(L"animations") != 0;
    c.autoCollapse = Wh_GetIntSetting(L"autoCollapse") != 0;
    c.collapseSec = iclamp(Wh_GetIntSetting(L"autoCollapseSeconds"), 1, 60);
    c.activateReorders = Wh_GetIntSetting(L"activateReorders") != 0;
    c.restorePos = Wh_GetIntSetting(L"restorePositions") != 0;
    c.restoreMax = Wh_GetIntSetting(L"restoreMaximized") != 0;
    c.restorePin = Wh_GetIntSetting(L"restorePinned") != 0;
    c.hoverExpand = GetStr(L"expandMode") == L"hover";
    std::wstring th = GetStr(L"thumbnails");
    c.thumbs = th == L"static" ? 1 : (th == L"off" ? 2 : 0);
    c.hk[0] = GetStr(L"hotkeyTogglePill");
    c.hk[1] = GetStr(L"hotkeyTogglePin");
    c.hk[2] = GetStr(L"hotkeyNext");
    c.hk[3] = GetStr(L"hotkeyPrev");
    const wchar_t* keys[4] = {L"displayMode", L"pillSide", L"theme",
                              L"pillMonitor"};
    std::wstring val[4] = {GetStr(keys[0]), GetStr(keys[1]), GetStr(keys[2]),
                           GetStr(keys[3])};
    for (int i = 0; i < 4; i++) {
        // If the user changed the value in Windhawk's settings, that wins over an older quick-menu override.
        if (fromWindhawk && g_schemaSnap.count(keys[i]) &&
            g_schemaSnap[keys[i]] != val[i]) {
            g_prefs.erase(keys[i]);
            MarkDirty();
        }
        g_schemaSnap[keys[i]] = val[i];
        if (g_prefs.count(keys[i]))
            val[i] = g_prefs[keys[i]];
    }
    c.thumbMode = val[0] == L"thumb";
    c.sideRight = val[1] != L"left";
    c.theme = val[2] == L"dark" ? 1 : (val[2] == L"light" ? 2 : 0);
    c.pillMon = val[3] == L"active" ? 1 : 0;
    g_cfg = c;
}
static void SetPref(const wchar_t* k, const wchar_t* v) {
    g_prefs[k] = v;
    MarkDirty();
}

// ===================================================================
// Forward declarations & global state
// ===================================================================
struct Win;
static Win* FindWin(HWND h);
static void OnPinnedChanged();
static void UpdateOverlay(Win* w);
static void UpdateAllOverlays();
static void KickAnim();
struct Glass;
static bool PinWindow(HWND h, bool pin, bool restoring);
static void RefreshRows();
static void PillApply();
static void PillInvalidate();
static void UpdatePillTarget();
static void RaiseOwn();
static void ApplyZOrder();
static void ThumbDropAll();
static void UpdateThumbs();
static void HideToast();
static void ShowToast(const std::wstring& text,
                      gp::Image* icon,
                      RECT anchor,
                      int placement,
                      DWORD durMs);
static void CycleStep(int dir);
static void ApplySettings();
static void RegisterHotkeys();
static bool MenuStep(double dt);
static void CloseMenu();

static HWND g_ctl = nullptr;
static HANDLE g_thread = nullptr, g_mutex = nullptr, g_ready = nullptr;
static DWORD g_threadId = 0;
static HINSTANCE g_inst = nullptr;
static float g_scale = 1.0f;
static bool g_sysLight = false, g_blurSupported = false,
            g_reducedMotion = false;
static DWORD g_noCaptureUntil = 0;
static gp::FontFamily* g_ffText = nullptr;
static gp::FontFamily* g_ffIcon = nullptr;
static ULONG_PTR g_gdipToken = 0;
static int Sc(float v) {
    return (int)lroundf(v * g_scale);
}

static void ToastAtCursor(const std::wstring& text);

// ===================================================================
// Canvas: 32-bit premultiplied DIB + GDI+ Graphics (per-pixel alpha drawing)
// ===================================================================
struct Canvas {
    HDC dc = nullptr;
    HBITMAP bmp = nullptr, old = nullptr;
    void* bits = nullptr;
    int w = 0, h = 0;
    gp::Bitmap* gb = nullptr;
    gp::Graphics* g = nullptr;
    void Free() {
        delete g;
        g = nullptr;
        delete gb;
        gb = nullptr;
        if (dc) {
            if (old)
                SelectObject(dc, old);
            DeleteObject(bmp);
            DeleteDC(dc);
        }
        dc = nullptr;
        bmp = nullptr;
        old = nullptr;
        bits = nullptr;
        w = h = 0;
    }
    ~Canvas() { Free(); }
    bool Ensure(int W, int H, bool exact) {
        W = imax(W, 1);
        H = imax(H, 1);
        if (bmp && (exact ? (W == w && H == h) : (W <= w && H <= h)))
            return true;
        if (!exact) {
            W = imax(W, w);
            H = imax(H, h);
        }
        Free();
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = W;
        bi.bmiHeader.biHeight = -H;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        bmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!bmp)
            return false;
        dc = CreateCompatibleDC(nullptr);
        old = (HBITMAP)SelectObject(dc, bmp);
        gb = new gp::Bitmap(W, H, W * 4, PixelFormat32bppPARGB, (BYTE*)bits);
        g = new gp::Graphics(gb);
        g->SetSmoothingMode(gp::SmoothingModeAntiAlias);
        g->SetPixelOffsetMode(gp::PixelOffsetModeHighQuality);
        g->SetInterpolationMode(gp::InterpolationModeHighQualityBicubic);
        g->SetTextRenderingHint(
            gp::TextRenderingHintAntiAlias);  // grayscale AA: correct on alpha surfaces
        w = W;
        h = H;
        return true;
    }
    void Clear(int W, int H) {
        g->SetClip(gp::Rect(0, 0, W, H));
        g->Clear(gp::Color(0, 0, 0, 0));
        g->ResetClip();
    }
};

static void RoundPath(gp::GraphicsPath& p,
                      float x,
                      float y,
                      float w,
                      float h,
                      float r) {
    if (r > w / 2)
        r = w / 2;
    if (r > h / 2)
        r = h / 2;
    float d = r * 2;
    if (d < 0.5f) {
        p.AddRectangle(gp::RectF(x, y, w, h));
        return;
    }
    p.AddArc(x, y, d, d, 180, 90);
    p.AddArc(x + w - d, y, d, d, 270, 90);
    p.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    p.AddArc(x, y + h - d, d, d, 90, 90);
    p.CloseFigure();
}
static void FillRound(gp::Graphics& g,
                      gp::Color c,
                      float x,
                      float y,
                      float w,
                      float h,
                      float r) {
    gp::GraphicsPath p;
    RoundPath(p, x, y, w, h, r);
    gp::SolidBrush b(c);
    g.FillPath(&b, &p);
}
static void StrokeRound(gp::Graphics& g,
                        gp::Color c,
                        float x,
                        float y,
                        float w,
                        float h,
                        float r,
                        float t = 1.f) {
    gp::GraphicsPath p;
    RoundPath(p, x, y, w, h, r);
    gp::Pen pen(c, t);
    g.DrawPath(&pen, &p);
}
static void DrawTxt(gp::Graphics& g,
                    const std::wstring& s,
                    float px,
                    bool bold,
                    gp::Color col,
                    gp::RectF r,
                    gp::StringAlignment al = gp::StringAlignmentNear) {
    if (s.empty())
        return;
    gp::Font f(g_ffText, px, bold ? gp::FontStyleBold : gp::FontStyleRegular,
               gp::UnitPixel);
    gp::StringFormat sf;
    sf.SetAlignment(al);
    sf.SetLineAlignment(gp::StringAlignmentCenter);
    sf.SetFormatFlags(gp::StringFormatFlagsNoWrap);
    sf.SetTrimming(gp::StringTrimmingEllipsisCharacter);
    gp::SolidBrush b(col);
    g.DrawString(s.c_str(), (INT)s.size(), &f, r, &sf, &b);
}
static void DrawGlyph(gp::Graphics& g,
                      wchar_t glyph,
                      float px,
                      gp::Color col,
                      gp::RectF r) {
    gp::Font f(g_ffIcon, px, gp::FontStyleRegular, gp::UnitPixel);
    gp::StringFormat sf;
    sf.SetAlignment(gp::StringAlignmentCenter);
    sf.SetLineAlignment(gp::StringAlignmentCenter);
    sf.SetFormatFlags(gp::StringFormatFlagsNoWrap);
    gp::SolidBrush b(col);
    wchar_t s[2] = {glyph, 0};
    g.DrawString(s, 1, &f, r, &sf, &b);
}
static void DrawIconImg(gp::Graphics& g,
                        gp::Image* img,
                        gp::Rect dst,
                        float alpha) {
    if (!img)
        return;
    gp::ColorMatrix cm = {{{1, 0, 0, 0, 0},
                           {0, 1, 0, 0, 0},
                           {0, 0, 1, 0, 0},
                           {0, 0, 0, alpha, 0},
                           {0, 0, 0, 0, 1}}};
    gp::ImageAttributes ia;
    ia.SetColorMatrix(&cm);
    g.DrawImage(img, dst, 0, 0, (INT)img->GetWidth(), (INT)img->GetHeight(),
                gp::UnitPixel, &ia);
}

// ===================================================================
// Theme & acrylic
// ===================================================================
struct Theme {
    bool dark;
    gp::Color fg, muted, hover, active, border, accent, solid;
    COLORREF tint;
};
static gp::Color AccentColor(bool dark) {
    DWORD c = 0;
    BOOL op = FALSE;
    if (FAILED(DwmGetColorizationColor(&c, &op)))
        c = 0xFF4CA6E8;
    int r = (c >> 16) & 255, g = (c >> 8) & 255, b = c & 255;
    if (dark) {
        r = (r * 6 + 255 * 4) / 10;
        g = (g * 6 + 255 * 4) / 10;
        b = (b * 6 + 255 * 4) / 10;
    } else {
        r = r * 85 / 100;
        g = g * 85 / 100;
        b = b * 85 / 100;
    }
    return C(255, r, g, b);
}
static Theme CurTheme() {
    Theme t;
    t.dark = g_cfg.theme == 1 || (g_cfg.theme == 0 && !g_sysLight);
    if (t.dark) {
        t.fg = C(240, 255, 255, 255);
        t.muted = C(150, 255, 255, 255);
        t.hover = C(22, 255, 255, 255);
        t.active = C(40, 255, 255, 255);
        t.border = C(48, 255, 255, 255);
        t.solid = C(255, 36, 36, 38);
        t.tint = RGB(32, 32, 32);
    } else {
        t.fg = C(235, 0, 0, 0);
        t.muted = C(140, 0, 0, 0);
        t.hover = C(14, 0, 0, 0);
        t.active = C(28, 0, 0, 0);
        t.border = C(44, 0, 0, 0);
        t.solid = C(255, 243, 243, 245);
        t.tint = RGB(243, 243, 243);
    }
    t.accent = AccentColor(t.dark);
    return t;
}
static bool g_transparencyOn = true, g_energySaver = false,
            g_glassFailed = false;
// Glass shows only when enabled, supported, and Windows' own transparency effects / energy saver allow it.
static bool BlurActive() {
    return g_cfg.blur && g_blurSupported && g_transparencyOn &&
           !g_energySaver && !g_glassFailed;
}
// Modern 1px edge: bright at the top, fading toward the bottom (reads as light catching the glass).
static void StrokeEdge(gp::Graphics& g,
                       const Theme& th,
                       float x,
                       float y,
                       float w,
                       float h,
                       float r,
                       float a = 1.f) {
    gp::GraphicsPath p;
    RoundPath(p, x, y, w, h, r);
    gp::Color top = th.dark ? C(96, 255, 255, 255) : C(170, 255, 255, 255);
    gp::Color bot = th.dark ? C(28, 255, 255, 255) : C(52, 0, 0, 0);
    gp::LinearGradientBrush lg(gp::PointF(0, y), gp::PointF(0, y + h + 1),
                               Ca(top, a), Ca(bot, a));
    gp::Pen pen(&lg, 1.f);
    g.DrawPath(&pen, &p);
}

static void NoTransitions(HWND h) {
    BOOL v = TRUE;
    DwmSetWindowAttribute(h, DWA_TRANSITIONS_OFF, &v, sizeof v);
}

// ===================================================================
// Window information & eligibility
// ===================================================================
static std::wstring ClsOf(HWND h) {
    wchar_t b[256];
    int n = GetClassNameW(h, b, 256);
    return std::wstring(b, n > 0 ? n : 0);
}
static std::wstring TitleOf(HWND h) {
    int n = GetWindowTextLengthW(h);
    if (n <= 0)
        return L"";
    std::wstring s(n + 1, L'\0');
    int got = GetWindowTextW(h, &s[0], n + 1);
    s.resize(got > 0 ? got : 0);
    return s;
}
static bool IsCloaked(HWND h) {
    DWORD c = 0;
    return SUCCEEDED(DwmGetWindowAttribute(h, DWA_CLOAKED, &c, sizeof c)) && c;
}
static bool Blacklisted(const std::wstring& c) {
    static const wchar_t* bl[] = {L"Shell_TrayWnd",
                                  L"Shell_SecondaryTrayWnd",
                                  L"Progman",
                                  L"WorkerW",
                                  L"NotifyIconOverflowWindow",
                                  L"TopLevelWindowForOverflowXamlIsland",
                                  L"Windows.UI.Core.CoreWindow",
                                  L"XamlExplorerHostIslandWindow",
                                  L"ForegroundStaging",
                                  L"MultitaskingViewFrame",
                                  L"TaskListThumbnailWnd",
                                  L"TaskListOverlayWnd",
                                  L"#32768",
                                  L"tooltips_class32",
                                  L"Shell_InputSwitchTopLevelWindow"};
    if (c.compare(0, 11, L"WindowStack") == 0)
        return true;
    for (auto b : bl)
        if (c == b)
            return true;
    return false;
}
static bool IsEligible(HWND h) {
    if (!IsWindow(h) || !IsWindowVisible(h))
        return false;
    if (GetAncestor(h, GA_ROOT) != h || GetWindow(h, GW_OWNER))
        return false;
    LONG ex = GetWindowLongW(h, GWL_EXSTYLE), st = GetWindowLongW(h, GWL_STYLE);
    if ((ex & WS_EX_TOOLWINDOW) ||
        ((ex & WS_EX_NOACTIVATE) && !(ex & WS_EX_APPWINDOW)))
        return false;
    if (st & WS_CHILD)
        return false;
    // Standard caption, or a resizable frame (custom-drawn title bars such as Electron), or an explicit app window.
    if (!((st & WS_CAPTION) == WS_CAPTION || (st & WS_THICKFRAME) ||
          (ex & WS_EX_APPWINDOW)))
        return false;
    if (IsCloaked(h) || Blacklisted(ClsOf(h)))
        return false;
    if (!IsIconic(h)) {
        RECT r;
        GetWindowRect(h, &r);
        if (r.right - r.left < 160 || r.bottom - r.top < 80)
            return false;
    }
    return GetWindowTextLengthW(h) > 0;
}
static bool IsFullscreenWin(HWND h) {
    RECT r;
    if (!GetWindowRect(h, &r))
        return false;
    MONITORINFO mi{};
    mi.cbSize = sizeof mi;
    if (!GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &mi))
        return false;
    return r.left <= mi.rcMonitor.left && r.top <= mi.rcMonitor.top &&
           r.right >= mi.rcMonitor.right && r.bottom >= mi.rcMonitor.bottom;
}

struct Win {
    HWND h = nullptr;
    DWORD pid = 0;
    std::wstring exe, cls, title, appName;
    int rec = -1;
    DWORD firstSeen = 0;
    bool initial = false, processed = false, pinned = false, noAccess = false;
    HWND ov = nullptr;
    gp::Bitmap* icon = nullptr;
    DWORD iconTick = 0;
    gp::Bitmap* snap = nullptr;
    DWORD snapTick = 0;
};
static std::unordered_map<HWND, Win*> g_wins;
static std::unordered_map<HWND, DWORD>
    g_ignore;  // negative cache for windows we cannot track
static std::vector<HWND> g_pinned;  // index 0 = top of the pinned stack
static Win* FindWin(HWND h) {
    auto it = g_wins.find(h);
    return it == g_wins.end() ? nullptr : it->second;
}

static std::unordered_map<std::wstring, std::wstring> g_nameCache;
static std::wstring AppDisplayName(const Win* w) {
    std::wstring le = Lower(w->exe);
    if (le.size() >= 12 && le.compare(le.size() - 12, 12, L"explorer.exe") == 0)
        return L"File Explorer";
    if (le.empty() ||
        le.find(L"applicationframehost.exe") != std::wstring::npos)
        return w->title;
    auto it = g_nameCache.find(le);
    if (it != g_nameCache.end())
        return it->second;
    std::wstring name;
    DWORD dummy = 0, sz = GetFileVersionInfoSizeW(w->exe.c_str(), &dummy);
    if (sz) {
        std::vector<BYTE> buf(sz);
        if (GetFileVersionInfoW(w->exe.c_str(), 0, sz, buf.data())) {
            struct LT {
                WORD l, c;
            };
            LT* tr = nullptr;
            UINT len = 0;
            if (VerQueryValueW(buf.data(), L"\\VarFileInfo\\Translation",
                               (LPVOID*)&tr, &len) &&
                len >= sizeof(LT)) {
                wchar_t q[96];
                wchar_t* d = nullptr;
                UINT dl = 0;
                swprintf(q, 96, L"\\StringFileInfo\\%04x%04x\\FileDescription",
                         tr->l, tr->c);
                if (VerQueryValueW(buf.data(), q, (LPVOID*)&d, &dl) && d &&
                    dl > 1)
                    name = d;
            }
        }
    }
    if (name.empty()) {
        size_t s = w->exe.find_last_of(L'\\');
        name = w->exe.substr(s == std::wstring::npos ? 0 : s + 1);
        if (name.size() > 4)
            name.resize(name.size() - 4);
    }
    g_nameCache[le] = name;
    return name;
}
static bool FillProcInfo(Win* w) {
    GetWindowThreadProcessId(w->h, &w->pid);
    DWORD pid = w->pid;
    if (w->cls ==
        L"ApplicationFrameWindow") {  // packaged apps: identify the hosted app, not the frame host
        HWND core = FindWindowExW(w->h, nullptr, L"Windows.UI.Core.CoreWindow",
                                  nullptr);
        DWORD p2 = 0;
        if (core)
            GetWindowThreadProcessId(core, &p2);
        if (p2)
            pid = p2;
    }
    HANDLE hp = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hp)
        return false;
    wchar_t buf[2 * MAX_PATH];
    DWORD n = ARRAYSIZE(buf);
    bool ok = QueryFullProcessImageNameW(hp, 0, buf, &n) != 0;
    CloseHandle(hp);
    if (!ok)
        return false;
    w->exe = buf;
    // Elevated processes deny OpenProcessToken to a non-elevated Explorer: UIPI would block SetWindowPos anyway.
    HANDLE hw = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, w->pid),
           tok = nullptr;
    if (hw) {
        if (!OpenProcessToken(hw, TOKEN_QUERY, &tok)) {
            if (GetLastError() == ERROR_ACCESS_DENIED)
                ok = false;
        } else
            CloseHandle(tok);
        CloseHandle(hw);
    }
    return ok;
}
static gp::Bitmap* LoadIconBitmap(Win* w) {
    HICON ic = nullptr;
    DWORD_PTR r = 0;
    bool own = false;
    const WPARAM kinds[3] = {ICON_BIG, ICON_SMALL2, ICON_SMALL};
    for (WPARAM k : kinds) {
        r = 0;
        if (SendMessageTimeoutW(w->h, WM_GETICON, k, 0,
                                SMTO_ABORTIFHUNG | SMTO_BLOCK, 60, &r) &&
            r) {
            ic = (HICON)r;
            break;
        }
    }
    if (!ic)
        ic = (HICON)GetClassLongPtrW(w->h, GCLP_HICON);
    if (!ic)
        ic = (HICON)GetClassLongPtrW(w->h, GCLP_HICONSM);
    if (!ic) {
        SHFILEINFOW sfi{};
        if (SHGetFileInfoW(w->exe.c_str(), 0, &sfi, sizeof sfi,
                           SHGFI_ICON | SHGFI_LARGEICON)) {
            ic = sfi.hIcon;
            own = true;
        }
    }
    if (!ic)
        return nullptr;
    gp::Bitmap* b = gp::Bitmap::FromHICON(ic);
    if (own)
        DestroyIcon(ic);
    return b;
}
static gp::Bitmap* IconOf(Win* w) {
    DWORD now = GetTickCount();
    if (!w->icon || now - w->iconTick > 30000) {
        gp::Bitmap* b = LoadIconBitmap(w);
        if (b) {
            delete w->icon;
            w->icon = b;
        }
        w->iconTick = now;
    }
    return w->icon;
}

// ===================================================================
// Monitors & position memory
// ===================================================================
struct Mon {
    HMONITOR h;
    RECT rc, work;
    wchar_t dev[CCHDEVICENAME];
    bool primary;
};
static std::vector<Mon> g_mons;
static BOOL CALLBACK MonEnumProc(HMONITOR m, HDC, LPRECT, LPARAM lp) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof mi;
    if (GetMonitorInfoW(m, &mi)) {
        Mon x{};
        x.h = m;
        x.rc = mi.rcMonitor;
        x.work = mi.rcWork;
        wcsncpy(x.dev, mi.szDevice, CCHDEVICENAME - 1);
        x.primary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
        ((std::vector<Mon>*)lp)->push_back(x);
    }
    return TRUE;
}
static void RefreshMonitors() {
    g_mons.clear();
    EnumDisplayMonitors(nullptr, nullptr, MonEnumProc, (LPARAM)&g_mons);
}
static std::wstring TitleSuffix(const std::wstring& t) {
    size_t p = std::wstring::npos;
    for (const wchar_t* sep : {L" - ", L" \u2014 ", L" \u2013 "}) {
        size_t q = t.rfind(sep);
        if (q != std::wstring::npos && (p == std::wstring::npos || q > p))
            p = q;
    }
    return p == std::wstring::npos ? L"" : t.substr(p + 3);
}
// Identity = exe path + window class, then title. Weak matches are rejected when they would be ambiguous.
static int MatchRec(Win* w) {
    std::wstring suf = TitleSuffix(w->title);
    int same = 0, best = -1, bestScore = 0, atBest = 0;
    long long bestTs = -1;
    for (size_t i = 0; i < g_recs.size(); i++) {
        Rec& r = g_recs[i];
        if (_wcsicmp(r.exe.c_str(), w->exe.c_str()) != 0 || r.cls != w->cls)
            continue;
        same++;
        if (r.owner)
            continue;
        int sc = 1;
        if (r.title == w->title)
            sc = 3;
        else if (!suf.empty() && TitleSuffix(r.title) == suf)
            sc = 2;
        if (sc > bestScore) {
            bestScore = sc;
            best = (int)i;
            bestTs = r.ts;
            atBest = 1;
        } else if (sc == bestScore) {
            atBest++;
            if (r.ts > bestTs) {
                best = (int)i;
                bestTs = r.ts;
            }
        }
    }
    if (best < 0)
        return -1;
    if (bestScore == 3)
        return best;
    if (bestScore == 2 && atBest == 1)
        return best;
    if (bestScore == 1 && same == 1)
        return best;
    return -1;
}
static void CompactRecs() {
    const size_t cap = 400;
    std::vector<size_t> unc;
    size_t claimed = 0;
    for (size_t i = 0; i < g_recs.size(); i++) {
        if (g_recs[i].owner || g_recs[i].pinned)
            claimed++;
        else
            unc.push_back(i);
    }
    std::sort(unc.begin(), unc.end(),
              [](size_t a, size_t b) { return g_recs[a].ts > g_recs[b].ts; });
    size_t keepN = cap > claimed ? cap - claimed : 0;
    std::vector<bool> keep(g_recs.size(), false);
    for (size_t i = 0; i < g_recs.size(); i++)
        if (g_recs[i].owner || g_recs[i].pinned)
            keep[i] = true;
    for (size_t k = 0; k < unc.size() && k < keepN; k++)
        keep[unc[k]] = true;
    std::vector<Rec> nv;
    for (size_t i = 0; i < g_recs.size(); i++)
        if (keep[i])
            nv.push_back(g_recs[i]);
    g_recs.swap(nv);
    for (auto& p : g_wins)
        p.second->rec = -1;
    for (size_t i = 0; i < g_recs.size(); i++)
        if (g_recs[i].owner) {
            Win* w = FindWin(g_recs[i].owner);
            if (w)
                w->rec = (int)i;
        }
    MarkDirty();
}
static void EnsureRec(Win* w) {
    if (w->rec >= 0)
        return;
    Rec r;
    r.exe = w->exe;
    r.cls = w->cls;
    r.title = w->title;
    r.owner = w->h;
    r.ts = (long long)time(nullptr);
    g_recs.push_back(r);
    w->rec = (int)g_recs.size() - 1;
    MarkDirty();
    if (g_recs.size() > 500)
        CompactRecs();
}
static void CaptureGeometry(Win* w) {
    if (!g_cfg.enabled || !g_cfg.posMemory || w->rec < 0 || g_mons.empty())
        return;
    if (GetTickCount() < g_noCaptureUntil)
        return;  // monitor layout is changing: do not overwrite saved positions
    WINDOWPLACEMENT wp{};
    wp.length = sizeof wp;
    if (!GetWindowPlacement(w->h, &wp))
        return;
    // rcNormalPosition is in workspace coordinates: shift by the primary monitor's taskbar offset to get screen coords.
    int ox = 0, oy = 0;
    for (auto& m : g_mons)
        if (m.primary) {
            ox = m.work.left - m.rc.left;
            oy = m.work.top - m.rc.top;
        }
    RECT n = wp.rcNormalPosition;
    OffsetRect(&n, ox, oy);
    if (n.right - n.left < 50 || n.bottom - n.top < 30)
        return;
    HMONITOR hm = MonitorFromRect(&n, MONITOR_DEFAULTTONEAREST);
    const Mon* mm = nullptr;
    for (auto& m : g_mons)
        if (m.h == hm)
            mm = &m;
    if (!mm)
        return;
    Rec& r = g_recs[w->rec];
    bool mx =
        wp.showCmd == SW_SHOWMAXIMIZED || (wp.flags & WPF_RESTORETOMAXIMIZED);
    int rx = n.left - mm->rc.left, ry = n.top - mm->rc.top,
        ww = n.right - n.left, hh = n.bottom - n.top;
    bool ch = rx != r.rx || ry != r.ry || ww != r.w || hh != r.h ||
              mx != r.maximized || r.monDev != mm->dev || r.title != w->title;
    if (!ch)
        return;
    r.rx = rx;
    r.ry = ry;
    r.w = ww;
    r.h = hh;
    r.maximized = mx;
    r.monDev = mm->dev;
    r.monW = mm->rc.right - mm->rc.left;
    r.monH = mm->rc.bottom - mm->rc.top;
    r.title = w->title;
    r.ts = (long long)time(nullptr);
    MarkDirty();
}
static void RestoreWindow(Win* w, const Rec& r) {
    if (r.w <= 0 || r.h <= 0 || !IsWindow(w->h) || IsIconic(w->h) ||
        g_mons.empty())
        return;
    const Mon* m = nullptr;
    for (auto& x : g_mons)
        if (!_wcsicmp(x.dev, r.monDev.c_str()))
            m = &x;
    bool found = m != nullptr;
    if (!m)
        for (auto& x : g_mons)
            if (x.primary)
                m = &x;
    if (!m)
        m = &g_mons[0];
    int ww = m->work.right - m->work.left, wh = m->work.bottom - m->work.top;
    int w2 = imin(r.w, ww), h2 = imin(r.h, wh);
    int x, y;
    if (found) {  // same monitor still present: keep the saved offset, but keep part of the window reachable
        x = iclamp(m->rc.left + r.rx, m->work.left - (w2 - 120),
                   m->work.right - 120);
        y = iclamp(m->rc.top + r.ry, m->work.top, m->work.bottom - 48);
    } else {  // monitor was disconnected: fall back to a fully visible spot on the primary work area
        x = m->work.left + iclamp(r.rx, 0, imax(0, ww - w2));
        y = m->work.top + iclamp(r.ry, 0, imax(0, wh - h2));
    }
    LONG st = GetWindowLongW(w->h, GWL_STYLE);
    if (st & WS_MAXIMIZE)
        ShowWindow(w->h, SW_RESTORE);
    UINT fl = SWP_NOZORDER | SWP_NOACTIVATE;
    if (!(st & WS_THICKFRAME))
        fl |= SWP_NOSIZE;
    SetWindowPos(w->h, nullptr, x, y, w2, h2, fl);
    // Maximize *after* placing the normal rect so Windows maximizes on the right monitor and remembers the rect.
    if (r.maximized && g_cfg.restoreMax)
        ShowWindow(w->h, SW_MAXIMIZE);
}
static void StartPending() {
    SetTimer(g_ctl, T_PENDING, 120, nullptr);
}
static void ProcessWin(Win* w) {
    w->processed = true;
    w->title = TitleOf(w->h);
    w->appName = AppDisplayName(w);
    if (!g_cfg.enabled || !(g_cfg.posMemory || g_cfg.restorePin))
        return;
    int r = MatchRec(w);
    if (r >= 0) {
        g_recs[r].owner = w->h;
        w->rec = r;
        if (!w->initial && g_cfg.posMemory && g_cfg.restorePos)
            RestoreWindow(w, g_recs[r]);  // never restore twice
        if (g_cfg.restorePin && g_recs[r].pinned)
            PinWindow(w->h, true, true);
    } else {
        EnsureRec(w);
        CaptureGeometry(w);
    }
}
static void ProcessPending() {
    std::vector<HWND> todo;
    DWORD now = GetTickCount();
    bool left = false;
    for (auto& p : g_wins) {
        if (p.second->processed)
            continue;
        if (now - p.second->firstSeen >= 150)
            todo.push_back(p.first);
        else
            left = true;
    }
    for (HWND h : todo)
        if (Win* w = FindWin(h))
            ProcessWin(w);
    if (!left)
        KillTimer(g_ctl, T_PENDING);
}

static void ConsiderWindow(HWND h, bool initial) {
    if (!g_cfg.enabled || g_wins.count(h))
        return;
    auto ig = g_ignore.find(h);
    if (ig != g_ignore.end() && GetTickCount() - ig->second < 10000)
        return;
    if (!IsEligible(h))
        return;
    Win* w = new Win;
    w->h = h;
    w->cls = ClsOf(h);
    w->title = TitleOf(h);
    w->firstSeen = GetTickCount();
    w->initial = initial;
    if (!FillProcInfo(w)) {
        delete w;
        g_ignore[h] = GetTickCount();
        return;
    }
    g_wins[h] = w;
    w->appName = AppDisplayName(w);
    StartPending();
    UpdateOverlay(w);
}
static void RemoveWin(HWND h) {
    auto it = g_wins.find(h);
    if (it == g_wins.end())
        return;
    Win* w = it->second;
    if (w->pinned) {  // closed while pinned: leave rec.pinned set so it is re-pinned when reopened
        g_pinned.erase(std::remove(g_pinned.begin(), g_pinned.end(), h),
                       g_pinned.end());
    }
    if (w->rec >= 0 && w->rec < (int)g_recs.size())
        g_recs[w->rec].owner = nullptr;
    if (w->ov)
        DestroyWindow(w->ov);
    delete w->icon;
    delete w->snap;
    g_wins.erase(it);
    delete w;
    OnPinnedChanged();
}

// ===================================================================
// Pin manager & Z-order
// ===================================================================
static bool IsPinned(HWND h) {
    return std::find(g_pinned.begin(), g_pinned.end(), h) != g_pinned.end();
}
static std::vector<HWND> VisiblePinned() {
    std::vector<HWND> v;
    for (HWND h : g_pinned)
        if (IsWindow(h) && (IsWindowVisible(h) || IsIconic(h)) && !IsCloaked(h))
            v.push_back(h);
    return v;
}
static void SaveOrders() {
    for (size_t i = 0; i < g_pinned.size(); i++) {
        Win* w = FindWin(g_pinned[i]);
        if (w && w->rec >= 0)
            g_recs[w->rec].order = (int)i;
    }
    MarkDirty();
}
static void MoveToFront(HWND h) {
    auto it = std::find(g_pinned.begin(), g_pinned.end(), h);
    if (it == g_pinned.end() || it == g_pinned.begin())
        return;
    std::rotate(g_pinned.begin(), it, it + 1);
    SaveOrders();
}
// All pinned windows live in the topmost band. Re-issuing HWND_TOPMOST from the bottom of the list upward puts
// each window above the previous one, so the final stack equals the list order (index 0 on top).
static void ApplyZOrder() {
    for (int i = (int)g_pinned.size() - 1; i >= 0; i--)
        if (IsWindow(g_pinned[i]))
            SetWindowPos(
                g_pinned[i], HWND_TOPMOST, 0, 0, 0, 0,
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    RaiseOwn();  // our own pill/toast/overlays must stay above the pinned windows
}
static bool PinWindow(HWND h, bool pin, bool restoring) {
    Win* w = FindWin(h);
    if (!w) {
        if (!pin)
            return false;
        g_ignore.erase(h);
        ConsiderWindow(h, false);
        w = FindWin(h);
        if (!w) {
            ToastAtCursor(L"This window can't be pinned");
            return false;
        }
    }
    if (pin) {
        if (w->pinned)
            return true;
        if (!SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0,
                          SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE)) {
            if (!restoring)
                ToastAtCursor(L"Windows refused to pin this window");
            return false;
        }
        size_t pos = 0;
        if (restoring && w->rec >= 0) {
            int ord = g_recs[w->rec].order;
            while (pos < g_pinned.size()) {
                Win* o = FindWin(g_pinned[pos]);
                if (o && o->rec >= 0 && g_recs[o->rec].order > ord)
                    break;
                pos++;
            }
        }
        g_pinned.insert(g_pinned.begin() + pos, h);
        w->pinned = true;
    } else {
        if (!w->pinned)
            return true;
        SetWindowPos(h, HWND_NOTOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        g_pinned.erase(std::remove(g_pinned.begin(), g_pinned.end(), h),
                       g_pinned.end());
        w->pinned = false;
    }
    if (g_cfg.posMemory || g_cfg.restorePin) {
        EnsureRec(w);
        g_recs[w->rec].pinned = pin;
    }
    SaveOrders();
    ApplyZOrder();
    UpdateOverlay(w);
    OnPinnedChanged();
    return true;
}
static void ActivateWindow(HWND h) {
    if (!IsWindow(h))
        return;
    if (IsIconic(h))
        ShowWindow(h,
                   SW_RESTORE);  // restore minimized windows before activating
    if (!SetForegroundWindow(h)) {
        DWORD fg = GetWindowThreadProcessId(GetForegroundWindow(), nullptr),
              me = GetCurrentThreadId();
        if (fg && fg != me && AttachThreadInput(me, fg, TRUE)) {
            SetForegroundWindow(h);
            BringWindowToTop(h);
            AttachThreadInput(me, fg, FALSE);
        }
    }
}

// ===================================================================
// Animation clock: springs + frame pacing (learned from Mac Island & Dock)
// ===================================================================
static double NowSec() {
    static LARGE_INTEGER f = {};
    if (!f.QuadPart)
        QueryPerformanceFrequency(&f);
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)f.QuadPart;
}
// Moves `value` toward `target` like a damped spring over about `seconds`. damping 1 settles with no overshoot;
// lower values bounce a little. Integrated in fixed sub-steps so it stays stable at any frame rate.
// Returns true while still moving. With animations off (or reduced motion) it jumps straight there.
static bool SpringTowards(double& value,
                          double& velocity,
                          double target,
                          double seconds,
                          double dt,
                          double damping = 1.0) {
    if (!(g_cfg.anim && !g_reducedMotion)) {
        bool jumped = value != target || velocity != 0;
        value = target;
        velocity = 0;
        return jumped;
    }
    const double omega = 8.0 / seconds, kStep = 1.0 / 480;
    for (double remaining = dt; remaining > 0; remaining -= kStep) {
        double h = remaining < kStep ? remaining : kStep;
        velocity += (omega * omega * (target - value) -
                     2 * damping * omega * velocity) *
                    h;
        value += velocity * h;
    }
    if (fabs(target - value) < 0.001 && fabs(velocity) < 0.01) {
        value = target;
        velocity = 0;
        return false;
    }
    return true;
}
// Frames are paced by a high-resolution waitable timer set to the monitor's refresh interval, not WM_TIMER
// (15.6 ms granularity, low priority). A frame running late starts the next interval from now.
static HANDLE g_frameTimer = nullptr;
static bool g_animOn = false;
static double g_frameNext = 0, g_rate = 60, g_rateAt = -100, g_lastAnimSec = 0;
static bool AnimStep();
static bool AnimTick() {
    bool busy = AnimStep();
    if (!busy)
        g_animOn = false;
    return busy;
}
static void ArmFrame() {
    if (!g_frameTimer)
        g_frameTimer = CreateWaitableTimerExW(
            nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
            TIMER_MODIFY_STATE | SYNCHRONIZE);
    double now = NowSec();
    if (now - g_rateAt > 5) {
        g_rateAt = now;
        DWM_TIMING_INFO t{};
        t.cbSize = sizeof t;
        if (SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &t)) &&
            t.rateRefresh.uiDenominator && t.rateRefresh.uiNumerator)
            g_rate =
                (double)t.rateRefresh.uiNumerator / t.rateRefresh.uiDenominator;
    }
    double interval = 1.0 / fmax(30.0, fmin(g_rate, 240.0));
    g_frameNext = fmax(g_frameNext + interval, now);
    double wait = fmax(g_frameNext - now, 0.0005);
    LARGE_INTEGER due;
    due.QuadPart = -(LONGLONG)(wait * 10000000.0);
    if (!g_frameTimer ||
        !SetWaitableTimer(g_frameTimer, &due, 0, nullptr, nullptr, FALSE))
        SetTimer(
            g_ctl, T_ANIM, 16,
            nullptr);  // fallback on systems without high-resolution timers
}
static void KickAnim() {
    if (!g_ctl || g_animOn)
        return;
    g_animOn = true;
    g_lastAnimSec = NowSec();
    g_frameNext = 0;
    ArmFrame();
}
static bool
PresentLayered(HWND h, Canvas& c, int x, int y, int w, int hh, float opacity) {
    POINT pos = {x, y}, src = {0, 0};
    SIZE sz = {w, hh};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0,
                        (BYTE)iclamp((int)(opacity * 255 + 0.5f), 0, 255),
                        AC_SRC_ALPHA};
    return UpdateLayeredWindow(h, nullptr, &pos, &sz, c.dc, &src, 0, &bf,
                               ULW_ALPHA) != 0;
}

// ===================================================================
// Glass: Windows' real backdrop blur, drawn by the system compositor.
// Content lives on a per-pixel-alpha layered window; a second no-redirection-bitmap window sits directly
// BEHIND it and carries a Windows.UI.Composition tree: host-backdrop blur (the system acrylic), a tint, a top
// sheen, a gradient rim, all clipped to a rounded shape on the GPU, plus layered soft shadows around it.
// Nothing is redrawn by us per frame for the glass itself, and screenshots/recordings see it.
// ===================================================================
namespace comp = winrt::Windows::UI::Composition;
constexpr DWORD kDwmUseHostBackdropBrush = 17;
struct ICompositorDesktopInteropLocal : ::IUnknown {
    virtual HRESULT __stdcall CreateDesktopWindowTarget(HWND window,
                                                        BOOL isTopmost,
                                                        void** target) = 0;
    virtual HRESULT __stdcall EnsureOnThread(DWORD threadId) = 0;
};
template <>
inline constexpr winrt::guid
    winrt::impl::guid_v<ICompositorDesktopInteropLocal>{
        0x29E691FA,
        0x4567,
        0x4DCA,
        {0xB3, 0x19, 0xD0, 0xF2, 0x07, 0xEB, 0x68, 0x07}};

struct GlassParts {
    winrt::Windows::System::DispatcherQueueController queue{nullptr};
    comp::Compositor compositor{nullptr};
    comp::CompositionBackdropBrush backdrop{nullptr};
};
static GlassParts* g_gparts = nullptr;
static winrt::Windows::UI::Color WColor(int a, int r, int g, int b) {
    return winrt::Windows::UI::Color{(uint8_t)a, (uint8_t)r, (uint8_t)g,
                                     (uint8_t)b};
}
static GlassParts* GlassPartsGet() {
    if (g_gparts)
        return g_gparts;
    if (g_glassFailed)
        return nullptr;
    typedef HRESULT(WINAPI * CreateController_t)(DispatcherQueueOptions,
                                                 void**);
    static const HMODULE messaging = LoadLibraryExW(
        L"CoreMessaging.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    CreateController_t create =
        messaging ? (CreateController_t)GetProcAddress(
                        messaging, "CreateDispatcherQueueController")
                  : nullptr;
    const DispatcherQueueOptions opt{sizeof(DispatcherQueueOptions),
                                     DQTYPE_THREAD_CURRENT, DQTAT_COM_STA};
    GlassParts* p = new GlassParts;
    HRESULT hr = E_NOTIMPL;
    try {
        if (!create || FAILED(hr = create(opt, winrt::put_abi(p->queue)))) {
            Wh_Log(L"WindowStack: glass unavailable (dispatcher queue): %08X",
                   (unsigned)hr);
            g_glassFailed = true;
            delete p;
            return nullptr;
        }
        p->compositor = comp::Compositor();
        p->backdrop =
            p->compositor
                .CreateHostBackdropBrush();  // Windows' own blur of what is behind
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"WindowStack: glass unavailable: %08X", (unsigned)e.code());
        g_glassFailed = true;
        delete p;
        return nullptr;
    }
    g_gparts = p;
    return p;
}

// ---- Extra blur and saturation: a custom effect over Windows' backdrop (the way the taskbar styler's
// WindhawkBlur / TranslucentTB do it). Windows.UI.Composition takes Direct2D's effects through this interop.
struct IGraphicsEffectD2D1InteropLocal : ::IUnknown {
    virtual HRESULT __stdcall GetEffectId(GUID* id) = 0;
    virtual HRESULT __stdcall GetNamedPropertyMapping(LPCWSTR name,
                                                      UINT* index,
                                                      int* mapping) = 0;
    virtual HRESULT __stdcall GetPropertyCount(UINT* count) = 0;
    virtual HRESULT __stdcall GetProperty(UINT index, void** value) = 0;
    virtual HRESULT __stdcall GetSource(UINT index, void** source) = 0;
    virtual HRESULT __stdcall GetSourceCount(UINT* count) = 0;
};
template <>
inline constexpr winrt::guid
    winrt::impl::guid_v<IGraphicsEffectD2D1InteropLocal>{
        0x2FC57384,
        0xA068,
        0x44D7,
        {0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77}};
// CLSID_D2D1GaussianBlur and CLSID_D2D1ColorMatrix (d2d1effects.h).
constexpr GUID kD2DGaussianBlur{
    0x1FEB6D69,
    0x2FE6,
    0x4AC9,
    {0x8C, 0x58, 0x1D, 0x7F, 0x93, 0xE7, 0xA6, 0xA5}};
constexpr GUID kD2DColorMatrix{
    0x921F03D6,
    0x641C,
    0x47DF,
    {0x85, 0x2D, 0xB4, 0xBB, 0x61, 0x53, 0xAE, 0x11}};

// One effect: a Gaussian blur ("BlurAmount" can change on the brush) or a color matrix (livelier colors).
struct GlassEffect
    : winrt::implements<
          GlassEffect,
          winrt::Windows::Graphics::Effects::IGraphicsEffect,
          winrt::Windows::Graphics::Effects::IGraphicsEffectSource,
          IGraphicsEffectD2D1InteropLocal> {
    bool blurs = true;
    float blur = 0;
    float matrix[20] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0,
                        1, 0, 0, 0, 0, 1, 0, 0, 0, 0};
    winrt::Windows::Graphics::Effects::IGraphicsEffectSource input{nullptr};
    winrt::hstring Name() { return m_name; }
    void Name(winrt::hstring const& name) { m_name = name; }
    HRESULT __stdcall GetEffectId(GUID* id) noexcept override {
        if (!id)
            return E_INVALIDARG;
        *id = blurs ? kD2DGaussianBlur : kD2DColorMatrix;
        return S_OK;
    }
    HRESULT __stdcall GetNamedPropertyMapping(LPCWSTR name,
                                              UINT* index,
                                              int* mapping) noexcept override {
        if (!name || !index || !mapping)
            return E_INVALIDARG;
        if (blurs && wcscmp(name, L"BlurAmount") == 0) {
            *index = 0;
            *mapping = 1; /* DIRECT */
            return S_OK;
        }
        return E_INVALIDARG;
    }
    HRESULT __stdcall GetPropertyCount(UINT* count) noexcept override {
        if (!count)
            return E_INVALIDARG;
        *count = 3;
        return S_OK;
    }
    HRESULT __stdcall GetProperty(UINT index, void** value) noexcept override {
        if (!value)
            return E_INVALIDARG;
        try {
            namespace F = winrt::Windows::Foundation;
            F::IInspectable property{nullptr};
            if (index == 0) {
                property = blurs ? F::PropertyValue::CreateSingle(blur)
                                 : F::PropertyValue::CreateSingleArray(
                                       winrt::array_view<const float>(
                                           matrix, matrix + 20));
            } else if (index == 1) {
                property = F::PropertyValue::CreateUInt32(
                    1);  // balanced optimization / premultiplied alpha
            } else if (index == 2) {
                property = blurs ? F::PropertyValue::CreateUInt32(1)
                                 : F::PropertyValue::CreateBoolean(
                                       false);  // hard border / no clamp
            } else
                return E_BOUNDS;
            *value = winrt::detach_abi(property.as<F::IPropertyValue>());
            return S_OK;
        } catch (...) {
            return winrt::to_hresult();
        }
    }
    HRESULT __stdcall GetSource(UINT index, void** source) noexcept override {
        if (!source)
            return E_INVALIDARG;
        if (index != 0 || !input)
            return E_BOUNDS;
        *source = nullptr;
        winrt::copy_to_abi(input, *source);
        return S_OK;
    }
    HRESULT __stdcall GetSourceCount(UINT* count) noexcept override {
        if (!count)
            return E_INVALIDARG;
        *count = 1;
        return S_OK;
    }

   private:
    winrt::hstring m_name;
};

struct Glass {
    HWND hwnd = nullptr;
    winrt::Windows::UI::Composition::Desktop::DesktopWindowTarget target{
        nullptr};
    comp::ContainerVisual root{nullptr}, container{nullptr};
    comp::SpriteVisual backdrop{nullptr}, tint{nullptr}, sheen{nullptr};
    comp::ShapeVisual rim{nullptr}, shadow{nullptr};
    comp::CompositionColorBrush tintBrush{nullptr};
    comp::CompositionLinearGradientBrush sheenBrush{nullptr}, rimBrush{nullptr};
    comp::CompositionSpriteShape rimShape{nullptr};
    comp::CompositionRoundedRectangleGeometry fill{nullptr}, edge{nullptr};
    comp::CompositionEffectBrush effect{
        nullptr};  // extra blur / saturation over Windows' backdrop
    std::vector<comp::CompositionColorGradientStop> sheenStops, rimStops;
    bool effFailed = false;
    int effSat = -1, brushMode = -1, darkKey = -1;
    float effBlur = -1;
    struct Layer {
        comp::CompositionRoundedRectangleGeometry geo{nullptr};
        comp::CompositionColorBrush brush{nullptr};
    };
    std::vector<Layer> layers;
    bool
        ok = false,
        placed =
            false;  // ok: the glass is showing, so content may leave its background clear
    double refusedAt =
        -100;  // Windows refused the blur: retry later, plain color meanwhile
    int W = 0, H = 0, cw = 0, ch = 0, M = 0, px = 0, py = 0;
    float rad = -1, shOpacity = -1;
    unsigned tintKey = 0;
    bool shOn = false;
};
static LRESULT CALLBACK GlassProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_NCHITTEST)
        return HTTRANSPARENT;  // the mouse goes through the glass to the content above it
    return DefWindowProcW(h, m, w, l);
}
static void GlassHide(Glass& gl) {
    if (gl.hwnd && IsWindowVisible(gl.hwnd))
        ShowWindow(gl.hwnd, SW_HIDE);
    gl.ok = false;
    gl.placed = false;
}
static void GlassDestroy(Glass& gl) {
    gl.layers.clear();
    gl.shadow = nullptr;
    gl.rim = nullptr;
    gl.rimShape = nullptr;
    gl.rimBrush = nullptr;
    gl.sheen = nullptr;
    gl.sheenBrush = nullptr;
    gl.tint = nullptr;
    gl.tintBrush = nullptr;
    gl.backdrop = nullptr;
    gl.fill = nullptr;
    gl.edge = nullptr;
    gl.container = nullptr;
    gl.root = nullptr;
    gl.target = nullptr;
    gl.effect = nullptr;
    gl.sheenStops.clear();
    gl.rimStops.clear();
    gl.effSat = -1;
    gl.effBlur = -1;
    gl.brushMode = -1;
    gl.darkKey = -1;
    if (gl.hwnd) {
        DestroyWindow(gl.hwnd);
        gl.hwnd = nullptr;
    }
    gl.ok = false;
    gl.placed = false;
    gl.W = gl.H = gl.cw = gl.ch = 0;
    gl.rad = -1;
    gl.shOpacity = -1;
    gl.tintKey = 0;
}
// Theme tuning: dark glass gets white light (sheen and rim); light glass needs a stronger sheen and a rim that
// is white on top but dark at the sides and bottom, or the edge disappears against a light desktop.
static void GlassApplyTheme(Glass& gl, bool dark) {
    if (gl.sheenStops.size() == 2) {
        gl.sheenStops[0].Color(WColor(dark ? 0x22 : 0x58, 255, 255, 255));
        gl.sheenStops[1].Color(WColor(0, 255, 255, 255));
    }
    if (gl.rimStops.size() == 4) {
        if (dark) {
            const int a[4] = {0x88, 0x24, 0x12, 0x4C};
            for (int i = 0; i < 4; i++)
                gl.rimStops[i].Color(WColor(a[i], 255, 255, 255));
        } else {
            gl.rimStops[0].Color(WColor(0xE0, 255, 255, 255));
            gl.rimStops[1].Color(WColor(0x1C, 0, 0, 0));
            gl.rimStops[2].Color(WColor(0x18, 0, 0, 0));
            gl.rimStops[3].Color(WColor(0x3C, 0, 0, 0));
        }
    }
}
// Which brush fills the backdrop: Windows' own blur, or an effect on top of it (more blur and/or livelier colors).
static void GlassBackdropUpdate(Glass& gl,
                                GlassParts& P,
                                float blur,
                                float sat) {
    const bool lively = sat > 1.005f;
    if ((blur <= 0.01f && !lively) || gl.effFailed) {
        if (gl.brushMode != 0) {
            gl.backdrop.Brush(P.backdrop);
            gl.brushMode = 0;
        }
        return;
    }
    try {
        const int satKey = (int)lroundf(sat * 100);
        if (!gl.effect || gl.effSat != satKey) {
            auto blurred = winrt::make_self<GlassEffect>();
            blurred->Name(L"Blur");
            blurred->input =
                comp::CompositionEffectSourceParameter(L"backdrop");
            winrt::Windows::Graphics::Effects::IGraphicsEffect top =
                blurred
                    .as<winrt::Windows::Graphics::Effects::IGraphicsEffect>();
            if (sat > 1.005f) {  // saturation as a color matrix (Rec. 709 luma)
                auto live = winrt::make_self<GlassEffect>();
                live->Name(L"Lively");
                live->blurs = false;
                const float luma[3] = {0.2126f * (1 - sat), 0.7152f * (1 - sat),
                                       0.0722f * (1 - sat)};
                for (int row = 0; row < 3; row++)
                    for (int col = 0; col < 3; col++)
                        live->matrix[row * 4 + col] =
                            luma[row] + (row == col ? sat : 0.f);
                live->input = blurred.as<
                    winrt::Windows::Graphics::Effects::IGraphicsEffectSource>();
                top = live.as<
                    winrt::Windows::Graphics::Effects::IGraphicsEffect>();
            }
            const auto factory = P.compositor.CreateEffectFactory(
                top, winrt::single_threaded_vector<winrt::hstring>(
                         {L"Blur.BlurAmount"}));
            gl.effect = factory.CreateBrush();
            gl.effect.SetSourceParameter(L"backdrop", P.backdrop);
            gl.effSat = satKey;
            gl.effBlur = -1;
            gl.brushMode = -1;
        }
        if (blur != gl.effBlur) {
            gl.effect.Properties().InsertScalar(L"Blur.BlurAmount", blur);
            gl.effBlur = blur;
        }
        if (gl.brushMode != 1) {
            gl.backdrop.Brush(gl.effect);
            gl.brushMode = 1;
        }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(
            L"WindowStack: the glass effect failed, using Windows' blur: %08X",
            (unsigned)e.code());
        gl.effect = nullptr;
        gl.effFailed = true;
        gl.backdrop.Brush(P.backdrop);
        gl.brushMode = 0;
    }
}
static bool GlassBuild(Glass& gl, GlassParts& P) {
    gl.hwnd = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED |
                                  WS_EX_TRANSPARENT | WS_EX_TOPMOST |
                                  WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                              L"WindowStackGlass", L"", WS_POPUP, 0, 0, 0, 0,
                              nullptr, nullptr, g_inst, nullptr);
    if (!gl.hwnd)
        return false;
    SetLayeredWindowAttributes(gl.hwnd, 0, 255, LWA_ALPHA);
    // An app that is not from the Store gets Windows' blur of what is behind it only with this attribute.
    BOOL hostBackdrop = TRUE;
    if (FAILED(DwmSetWindowAttribute(gl.hwnd, kDwmUseHostBackdropBrush,
                                     &hostBackdrop, sizeof hostBackdrop)))
        return false;
    NoTransitions(gl.hwnd);
    const comp::Compositor& c = P.compositor;
    auto interop = c.as<ICompositorDesktopInteropLocal>();
    winrt::check_hresult(interop->CreateDesktopWindowTarget(
        gl.hwnd, TRUE, winrt::put_abi(gl.target)));
    gl.root = c.CreateContainerVisual();
    gl.target.Root(gl.root);
    gl.container = c.CreateContainerVisual();
    gl.backdrop = c.CreateSpriteVisual();
    gl.backdrop.Brush(P.backdrop);
    gl.tintBrush = c.CreateColorBrush();
    gl.tint = c.CreateSpriteVisual();
    gl.tint.Brush(gl.tintBrush);
    // Sheen: a soft light over the upper half.
    gl.sheenBrush = c.CreateLinearGradientBrush();
    gl.sheenBrush.MappingMode(comp::CompositionMappingMode::Absolute);
    for (float o : {0.f, 1.f}) {  // colors are set per theme (GlassApplyTheme)
        auto st = c.CreateColorGradientStop(o, WColor(0, 255, 255, 255));
        gl.sheenBrush.ColorStops().Append(st);
        gl.sheenStops.push_back(st);
    }
    gl.sheen = c.CreateSpriteVisual();
    gl.sheen.Brush(gl.sheenBrush);
    // Rim: bright at the top, faint on the sides, a little again at the bottom.
    gl.rimBrush = c.CreateLinearGradientBrush();
    gl.rimBrush.MappingMode(comp::CompositionMappingMode::Absolute);
    for (float o : {0.f, 0.35f, 0.7f, 1.f}) {
        auto st = c.CreateColorGradientStop(o, WColor(0, 255, 255, 255));
        gl.rimBrush.ColorStops().Append(st);
        gl.rimStops.push_back(st);
    }
    gl.rimShape = c.CreateSpriteShape();
    gl.rimShape.StrokeBrush(gl.rimBrush);
    gl.rimShape.StrokeThickness(1);
    gl.rim = c.CreateShapeVisual();
    gl.rim.Shapes().Append(gl.rimShape);
    gl.fill = c.CreateRoundedRectangleGeometry();
    gl.edge = c.CreateRoundedRectangleGeometry();
    gl.rimShape.Geometry(gl.edge);
    for (const comp::SpriteVisual& sv : {gl.backdrop, gl.tint, gl.sheen})
        sv.Clip(c.CreateGeometricClip(gl.fill));  // GPU rounded cut
    for (const comp::Visual& v :
         {gl.backdrop.as<comp::Visual>(), gl.tint.as<comp::Visual>(),
          gl.sheen.as<comp::Visual>(), gl.rim.as<comp::Visual>()})
        gl.container.Children().InsertAtTop(v);
    // Shadow: layers of the same shape growing out and fading, under the glass.
    gl.shadow = c.CreateShapeVisual();
    for (int i = 0; i < 6; i++) {
        Glass::Layer ly;
        ly.geo = c.CreateRoundedRectangleGeometry();
        ly.brush = c.CreateColorBrush();
        auto sp = c.CreateSpriteShape(ly.geo);
        sp.FillBrush(ly.brush);
        gl.shadow.Shapes().Append(sp);
        gl.layers.push_back(ly);
    }
    gl.root.Children().InsertAtTop(gl.shadow);
    gl.root.Children().InsertAtTop(gl.container);
    gl.brushMode = 0;
    return true;
}
// Puts the glass behind `content` (a screen rect) as a rounded shape. Cheap when nothing changed.
static void GlassUpdate(Glass& gl,
                        HWND content,
                        const RECT& rc,
                        float radius,
                        float opacity,
                        float tintA,
                        const Theme& th,
                        bool shadowOn) {
    if (!BlurActive()) {
        GlassHide(gl);
        return;
    }
    GlassParts* P = GlassPartsGet();
    if (!P) {
        GlassHide(gl);
        return;
    }
    try {
        if (!gl.hwnd) {
            if (NowSec() - gl.refusedAt < 5) {
                gl.ok = false;
                return;
            }
            if (!GlassBuild(gl, *P)) {
                gl.refusedAt = NowSec();
                GlassDestroy(gl);
                return;
            }
        }
        GlassBackdropUpdate(gl, *P, 20.f * g_cfg.blurStrength / 100.f,
                            g_cfg.glassSat / 100.f);
        const int dk = th.dark ? 1 : 0;
        if (gl.darkKey != dk) {
            GlassApplyTheme(gl, th.dark);
            gl.darkKey = dk;
            gl.shOpacity = -1;
        }
        const float s = g_scale;
        const int M = Sc(20);
        const int cw = rc.right - rc.left, ch = rc.bottom - rc.top,
                  W = cw + 2 * M, H = ch + 2 * M;
        if (W != gl.W || H != gl.H) {
            winrt::Windows::Foundation::Numerics::float2 whole{(float)W,
                                                               (float)H};
            gl.backdrop.Size(whole);
            gl.tint.Size(whole);
            gl.sheen.Size(whole);
            gl.rim.Size(whole);
            gl.shadow.Size(whole);
            gl.W = W;
            gl.H = H;
        }
        if (cw != gl.cw || ch != gl.ch || M != gl.M ||
            fabsf(radius - gl.rad) > 0.05f) {
            gl.fill.Offset({(float)M, (float)M});
            gl.fill.Size({(float)cw, (float)ch});
            gl.fill.CornerRadius({radius, radius});
            float er = fmaxf(0.f, radius - 0.5f);
            gl.edge.Offset({M + 0.5f, M + 0.5f});
            gl.edge.Size({cw - 1.f, ch - 1.f});
            gl.edge.CornerRadius({er, er});
            gl.sheenBrush.StartPoint({0, (float)M});
            gl.sheenBrush.EndPoint(
                {0, M + fmaxf(1.f, fminf(ch * 0.5f, 40 * s))});
            gl.rimBrush.StartPoint({0, (float)M});
            gl.rimBrush.EndPoint({0, (float)(M + ch)});
            gl.rimShape.StrokeThickness(fmaxf(1.f, s));
            gl.cw = cw;
            gl.ch = ch;
            gl.M = M;
            gl.rad = radius;
            gl.shOpacity = -1;  // the shadow follows the shape
        }
        gl.container.Opacity(Clamp01(opacity));
        unsigned key = ((unsigned)(Clamp01(tintA) * 255) << 24) |
                       (unsigned)(th.tint & 0xFFFFFF);
        if (key != gl.tintKey) {
            gl.tintBrush.Color(WColor((int)(Clamp01(tintA) * 255),
                                      GetRValue(th.tint), GetGValue(th.tint),
                                      GetBValue(th.tint)));
            gl.tintKey = key;
        }
        // Shadow: depends on the glass size (small handle: close and light; a panel: wider and deeper) and on opacity.
        float so = shadowOn ? Clamp01(opacity) : 0.f;
        if (fabsf(so - gl.shOpacity) > 0.04f ||
            (so > 0.01f) != (gl.shOpacity > 0.01f) || gl.shOn != shadowOn) {
            gl.shOpacity = so;
            gl.shOn = shadowOn;
            const float size = Clamp01(fminf((float)cw, (float)ch) / (140 * s));
            const float spread = (4 + (9.5f - 4) * size) * s,
                        drop = (1.5f + (2.5f - 1.5f) * size) * s;
            const float strength =
                0.11f * (0.35f + 0.65f * size) * so *
                (th.dark ? 1.f : 0.7f);  // lighter shadow on light themes
            const int L = (int)gl.layers.size();
            for (int i = 1; i <= L; i++) {
                Glass::Layer& ly = gl.layers[i - 1];
                float grown = spread * i / L;
                ly.geo.Offset({M - grown, M - grown + drop});
                ly.geo.Size({cw + grown * 2, ch + grown * 2});
                float corner = fmaxf(0.f, radius) + grown;
                ly.geo.CornerRadius({corner, corner});
                float weight =
                    2.0f * (L + 1 - i) /
                    (float)(L *
                            (L + 1));  // lighter further out; weights sum to 1
                ly.brush.Color(
                    WColor((int)lroundf(255 * strength * weight), 0, 0, 0));
            }
        }
        bool moved = !gl.placed || rc.left != gl.px || rc.top != gl.py;
        if (moved || !IsWindowVisible(gl.hwnd) ||
            GetWindow(content, GW_HWNDNEXT) != gl.hwnd) {
            SetWindowPos(gl.hwnd, content, rc.left - M, rc.top - M, W, H,
                         SWP_NOACTIVATE |
                             SWP_SHOWWINDOW);  // directly behind the content
            gl.px = rc.left;
            gl.py = rc.top;
            gl.placed = true;
        }
        gl.ok = true;
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"WindowStack: glass refused: %08X", (unsigned)e.code());
        gl.refusedAt = NowSec();
        GlassDestroy(gl);
    }
}
static void GlassFollow(Glass& gl, HWND content) {
    if (gl.hwnd && gl.ok && IsWindowVisible(gl.hwnd) &&
        GetWindow(content, GW_HWNDNEXT) != gl.hwnd)
        SetWindowPos(gl.hwnd, content, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}
static void GlassRelease() {
    if (!g_gparts) {
        g_glassFailed = false;
        return;
    }
    auto queue = std::move(g_gparts->queue);
    delete g_gparts;
    g_gparts = nullptr;
    if (queue) {
        try {
            auto done = queue.ShutdownQueueAsync();
            for (int i = 0;
                 i < 100 &&
                 done.Status() ==
                     winrt::Windows::Foundation::AsyncStatus::Started;
                 i++) {
                MsgWaitForMultipleObjects(0, nullptr, FALSE, 10, QS_ALLINPUT);
                MSG msg;
                while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
                    DispatchMessageW(&msg);
            }
        } catch (winrt::hresult_error const&) {
        }
    }
    g_glassFailed = false;
}

// ===================================================================
// Toast (cycling feedback + tooltips): one reusable acrylic window
// ===================================================================
struct ToastState {
    HWND hwnd = nullptr;
    Canvas cv;
    std::wstring text;
    gp::Image* icon = nullptr;
    double alpha = 0, vel = 0;
    float target = 0;
    DWORD hideAt = 0;
    int W = 0, H = 0, x = 0, y = 0;
    float r = 10;
    Glass glass;
} g_toast;
static float TintAlphaF() {
    return Clamp01(g_cfg.opacity / 100.f) * 0.9f;
}

static void HideToast() {
    g_toast.target = 0;
    g_toast.hideAt = 0;
    KickAnim();
}
static void ToastPresent() {
    if (!g_toast.hwnd || g_toast.W < 2)
        return;
    float a = (float)Clamp01((float)g_toast.alpha);
    if (a <= 0.001f && g_toast.target <= 0) {
        if (IsWindowVisible(g_toast.hwnd))
            ShowWindow(g_toast.hwnd, SW_HIDE);
        GlassHide(g_toast.glass);
        return;
    }
    if (!IsWindowVisible(g_toast.hwnd))
        ShowWindow(g_toast.hwnd, SW_SHOWNOACTIVATE);
    Theme th = CurTheme();
    RECT rc = {g_toast.x, g_toast.y, g_toast.x + g_toast.W,
               g_toast.y + g_toast.H};
    GlassUpdate(g_toast.glass, g_toast.hwnd, rc, g_toast.r, a, TintAlphaF(), th,
                g_cfg.shadow);
    int W = g_toast.W, H = g_toast.H;
    if (!g_toast.cv.Ensure(W, H, false))
        return;
    Canvas& c = g_toast.cv;
    c.Clear(W, H);
    gp::Graphics& g = *c.g;
    if (!g_toast.glass.ok) {
        FillRound(g, th.solid, 0, 0, (float)W, (float)H, g_toast.r);
        StrokeEdge(g, th, 0.5f, 0.5f, W - 1.f, H - 1.f, g_toast.r);
    }
    float x = (float)Sc(12);
    if (g_toast.icon) {
        DrawIconImg(g, g_toast.icon,
                    gp::Rect((int)x, (H - Sc(20)) / 2, Sc(20), Sc(20)), 1.f);
        x += Sc(28);
    }
    DrawTxt(g, g_toast.text, (float)Sc(13), false, th.fg,
            gp::RectF(x, 0, W - x - Sc(8), (float)H));
    PresentLayered(g_toast.hwnd, c, g_toast.x, g_toast.y, W, H,
                   a);  // content fades together with the glass
}
static void ShowToast(const std::wstring& text,
                      gp::Image* icon,
                      RECT a,
                      int placement,
                      DWORD durMs) {
    if (!g_toast.hwnd || !g_cfg.enabled)
        return;
    delete g_toast.icon;
    g_toast.icon = icon ? icon->Clone() : nullptr;
    g_toast.text = text;
    int H = Sc(36), pad = Sc(12), isz = icon ? Sc(28) : 0;
    g_toast.cv.Ensure(Sc(320), Sc(48), false);
    gp::Font f(g_ffText, (float)Sc(13), gp::FontStyleRegular, gp::UnitPixel);
    gp::RectF box;
    g_toast.cv.g->MeasureString(text.c_str(), (INT)text.size(), &f,
                                gp::RectF(0, 0, (float)Sc(280), (float)H),
                                &box);
    int W = imin(pad * 2 + isz + (int)ceilf(box.Width) + Sc(4), Sc(320));
    MONITORINFO mi{};
    mi.cbSize = sizeof mi;
    GetMonitorInfoW(MonitorFromRect(&a, MONITOR_DEFAULTTONEAREST), &mi);
    int gap = Sc(8), x, y;
    if (placement == 0) {
        x = a.left - gap - W;
        y = (a.top + a.bottom) / 2 - H / 2;
    } else if (placement == 1) {
        x = a.right + gap;
        y = (a.top + a.bottom) / 2 - H / 2;
    } else if (placement == 2) {
        x = (a.left + a.right) / 2 - W / 2;
        y = a.bottom + gap;
    } else {
        x = (a.left + a.right) / 2 - W / 2;
        y = a.top - gap - H;
    }
    g_toast.x =
        iclamp(x, mi.rcWork.left, imax(mi.rcWork.left, mi.rcWork.right - W));
    g_toast.y =
        iclamp(y, mi.rcWork.top, imax(mi.rcWork.top, mi.rcWork.bottom - H));
    g_toast.W = W;
    g_toast.H = H;
    g_toast.r = (float)Sc(12);
    g_toast.target = 1;
    g_toast.hideAt = durMs ? GetTickCount() + durMs : 0;
    if (!(g_cfg.anim && !g_reducedMotion))
        g_toast.alpha = 1;
    ToastPresent();
    KickAnim();
}
static void ToastAtCursor(const std::wstring& text) {
    POINT p;
    GetCursorPos(&p);
    RECT r = {p.x - 1, p.y - 1, p.x + 1, p.y + 1};
    ShowToast(text, nullptr, r, 2, 2200);
}
static bool ToastStep(double dt) {
    if (!g_toast.hwnd ||
        (!IsWindowVisible(g_toast.hwnd) && g_toast.target <= 0))
        return false;
    if (g_toast.target > 0 && g_toast.hideAt && GetTickCount() > g_toast.hideAt)
        g_toast.target = 0;
    SpringTowards(g_toast.alpha, g_toast.vel, g_toast.target, 0.22, dt, 1.0);
    ToastPresent();
    return IsWindowVisible(g_toast.hwnd) || g_toast.target > 0;
}
static LRESULT CALLBACK ToastProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_PAINT:
            ValidateRect(h, nullptr);
            return 0;  // layered window: content is pushed with UpdateLayeredWindow
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
    }
    return DefWindowProcW(h, m, w, l);
}

// ===================================================================
// Pin overlay: tiny per-pixel-alpha layered window glued to a title bar
// ===================================================================
struct Ov {
    HWND self = nullptr, target = nullptr;
    Canvas cv;
    bool hover = false, down = false, pinned = false, dark = true,
         needsDraw = true;
    DWORD pulse = 0;
    int W = 0, H = 0;
    RECT rc{};
    float sc = 1;
};
static Ov* OvOf(HWND h) {
    return (Ov*)GetWindowLongPtrW(h, GWLP_USERDATA);
}
static void OvRedraw(Ov* o) {
    if (o->W < 2 || !o->cv.Ensure(o->W, o->H, true))
        return;
    Canvas& c = o->cv;
    c.Clear(o->W, o->H);
    gp::Graphics& g = *c.g;
    Theme th = CurTheme();
    float s = o->sc;
    gp::Color base = o->dark ? C(255, 255, 255, 255) : C(255, 0, 0, 0);
    // Alpha 1 background keeps the whole button hit-testable without being visible.
    FillRound(g, C(1, 0, 0, 0), 0, 0, (float)o->W, (float)o->H, 6 * s);
    if (o->hover || o->down)
        FillRound(g, Ca(base, o->down ? 0.16f : 0.11f), 1, 1, o->W - 2.f,
                  o->H - 2.f, 6 * s);
    else if (o->pinned)
        FillRound(g, Ca(th.accent, 0.22f), 1, 1, o->W - 2.f, o->H - 2.f, 6 * s);
    gp::Color gc = o->pinned ? th.accent : Ca(base, o->hover ? 0.92f : 0.62f);
    float ang = 0, scl = 1;
    if (o->pulse) {  // short toggle animation: spin + pop
        float t = (GetTickCount() - o->pulse) / 200.f;
        if (t >= 1) {
            o->pulse = 0;
            KillTimer(o->self, 2);
        } else {
            float e = Ease(t);
            ang = (1 - e) * -40.f;
            scl = 1 + 0.25f * sinf(t * 3.14159f);
        }
    }
    gp::GraphicsState st = g.Save();
    g.TranslateTransform(o->W / 2.f, o->H / 2.f);
    g.RotateTransform(ang);
    g.ScaleTransform(scl, scl);
    DrawGlyph(g, o->pinned ? 0xE842 : 0xE718, 13 * s, gc,
              gp::RectF(-o->W / 2.f, -o->H / 2.f, (float)o->W, (float)o->H));
    g.Restore(st);
    POINT src = {0, 0};
    SIZE sz = {o->W, o->H};
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(o->self, nullptr, nullptr, &sz, c.dc, &src, 0, &bf,
                        ULW_ALPHA);
    o->needsDraw = false;
}
static void OvTip(Ov* o) {
    RECT r;
    GetWindowRect(o->self, &r);
    ShowToast(o->pinned ? L"Unpin window" : L"Pin window on top", nullptr, r, 2,
              0);
}
static LRESULT CALLBACK OvProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    Ov* o = OvOf(h);
    switch (m) {
        case WM_NCCREATE:
            SetWindowLongPtrW(h, GWLP_USERDATA,
                              (LONG_PTR)((CREATESTRUCTW*)l)->lpCreateParams);
            break;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;  // clicking the button never steals focus
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_MOUSEMOVE:
            if (o && !o->hover) {
                o->hover = true;
                TRACKMOUSEEVENT t = {sizeof t, TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
                SetTimer(h, 1, 500, nullptr);
                OvRedraw(o);
            }
            return 0;
        case WM_MOUSELEAVE:
            if (o) {
                o->hover = false;
                o->down = false;
                KillTimer(h, 1);
                HideToast();
                OvRedraw(o);
            }
            return 0;
        case WM_TIMER:
            if (o && w == 1) {
                KillTimer(h, 1);
                OvTip(o);
            } else if (o && w == 2)
                OvRedraw(o);
            return 0;
        case WM_LBUTTONDOWN:
            if (o) {
                o->down = true;
                SetCapture(h);
                OvRedraw(o);
            }
            return 0;
        case WM_LBUTTONUP:
            if (o && o->down) {
                o->down = false;
                ReleaseCapture();
                POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
                RECT rc = {0, 0, o->W, o->H};
                HWND t = o->target;
                if (PtInRect(&rc, p)) {
                    bool np = !IsPinned(t);
                    if (PinWindow(t, np, false)) {
                        Ov* o2 = FindWin(t) ? OvOf(FindWin(t)->ov) : nullptr;
                        if (o2) {
                            o2->pulse = GetTickCount();
                            SetTimer(o2->self, 2, 16, nullptr);
                        }
                        HideToast();
                    }
                }
                OvRedraw(o);
            }
            return 0;
        case WM_NCDESTROY:
            delete o;
            SetWindowLongPtrW(h, GWLP_USERDATA, 0);
            break;
    }
    return DefWindowProcW(h, m, w, l);
}
// A real title-bar button cannot be injected into other processes' non-client area, so the button is a
// no-activate overlay placed left of the caption buttons and z-ordered directly above its target window.
static void UpdateOverlay(Win* w) {
    HWND t = w->h;
    bool want = g_cfg.enabled && g_cfg.pinOverlay && IsWindowVisible(t) &&
                !IsIconic(t) && !IsCloaked(t) && !IsFullscreenWin(t);
    RECT wr{}, eb{}, cb{};
    if (want) {
        GetWindowRect(t, &wr);
        if (FAILED(DwmGetWindowAttribute(t, DWA_FRAME_BOUNDS, &eb, sizeof eb)))
            eb = wr;
    }
    float sc = 1.f;
    int x = 0, y = 0, W = 0, H = 0;
    if (want) {
        sc = GetDpiForWindow(t) / 96.f;
        LONG st = GetWindowLongW(t, GWL_STYLE);
        bool hasCb = SUCCEEDED(DwmGetWindowAttribute(t, DWA_CAPTION_BTN_BOUNDS,
                                                     &cb, sizeof cb)) &&
                     cb.right > cb.left;
        int btnLeft, capH;
        if (hasCb) {
            btnLeft = wr.left + cb.left;
            capH = cb.bottom - cb.top;
        } else {  // custom-drawn title bar: assume the standard caption button strip
            int n = 1 + ((st & WS_MINIMIZEBOX) ? 1 : 0) +
                    ((st & WS_MAXIMIZEBOX) ? 1 : 0);
            btnLeft = eb.right - (int)(n * 46 * sc);
            capH = (int)(32 * sc);
        }
        W = (int)(30 * sc);
        H = (int)(24 * sc);
        x = btnLeft - W - (int)(6 * sc);
        y = eb.top + (capH - H) / 2;
        if (x < eb.left + (int)(120 * sc))
            want = false;  // window too narrow
    }
    if (!want) {
        if (w->ov && IsWindowVisible(w->ov))
            ShowWindow(w->ov, SW_HIDE);
        return;
    }
    if (!w->ov) {
        Ov* o = new Ov;
        o->target = t;
        w->ov =
            CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                            L"WindowStackPin", L"", WS_POPUP, 0, 0, 1, 1,
                            nullptr, nullptr, g_inst, o);
        if (!w->ov) {
            delete o;
            return;
        }
        o->self = w->ov;
        NoTransitions(w->ov);
    }
    Ov* o = OvOf(w->ov);
    if (!o)
        return;
    BOOL dk = FALSE;
    bool dark = SUCCEEDED(DwmGetWindowAttribute(t, DWA_DARK, &dk, sizeof dk))
                    ? dk != 0
                    : CurTheme().dark;
    if (o->W != W || o->H != H || o->pinned != w->pinned || o->dark != dark ||
        o->sc != sc)
        o->needsDraw = true;
    o->W = W;
    o->H = H;
    o->pinned = w->pinned;
    o->dark = dark;
    o->sc = sc;
    if (o->needsDraw)
        OvRedraw(o);
    HWND prev = GetWindow(t, GW_HWNDPREV);
    while (prev == o->self)
        prev = GetWindow(prev, GW_HWNDPREV);
    bool above = GetWindow(t, GW_HWNDPREV) == o->self;
    HWND after = prev ? prev : HWND_TOPMOST;
    RECT now = {x, y, x + W, y + H};
    UINT fl = SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER;
    if (above)
        fl |= SWP_NOZORDER;
    if (!above || !EqualRect(&now, &o->rc) || !IsWindowVisible(o->self)) {
        SetWindowPos(o->self, after, x, y, W, H, fl);
        o->rc = now;
    }
}
static void UpdateAllOverlays() {
    for (auto& p : g_wins)
        UpdateOverlay(p.second);
}

// ===================================================================
// Thumbnails: live (DWM) and static (PrintWindow) support
// ===================================================================
// Live thumbnails need a NON-layered top-level destination window, so each one gets a tiny host window placed
// over its row (also gives the thumbnail rounded corners through a window region).
struct ThumbHost {
    HWND host = nullptr;
    HTHUMBNAIL t = nullptr;
    RECT rc{};
    int rw = 0, rh = 0;
    bool full = false;
};
static std::unordered_map<HWND, ThumbHost> g_thumbs;
static std::unordered_map<HWND, DWORD> g_thumbFail;
static void ThumbDrop(HWND h) {
    auto it = g_thumbs.find(h);
    if (it == g_thumbs.end())
        return;
    if (it->second.t)
        DwmUnregisterThumbnail(it->second.t);
    if (it->second.host)
        DestroyWindow(it->second.host);
    g_thumbs.erase(it);
}
static void ThumbDropAll() {
    for (auto& p : g_thumbs) {
        if (p.second.t)
            DwmUnregisterThumbnail(p.second.t);
        if (p.second.host)
            DestroyWindow(p.second.host);
    }
    g_thumbs.clear();
}
static LRESULT CALLBACK ThumbProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;  // clicks fall through to the pill underneath
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND: {
            RECT r;
            GetClientRect(h, &r);
            FillRect((HDC)w, &r, (HBRUSH)GetStockObject(BLACK_BRUSH));
            return 1;
        }
    }
    return DefWindowProcW(h, m, w, l);
}
static void CaptureSnap(Win* w) {
    w->snapTick = GetTickCount();
    if (IsIconic(w->h) || IsHungAppWindow(w->h))
        return;
    RECT r;
    GetWindowRect(w->h, &r);
    int sw = r.right - r.left, sh = r.bottom - r.top;
    if (sw < 8 || sh < 8)
        return;
    HDC sdc = GetDC(nullptr), mdc = CreateCompatibleDC(sdc),
        d2 = CreateCompatibleDC(sdc);
    HBITMAP hb = CreateCompatibleBitmap(sdc, sw, sh);
    float k = fminf((float)Sc(84) * 2 / sw, (float)Sc(52) * 2 / sh);
    int tw = imax(1, (int)(sw * k)), th = imax(1, (int)(sh * k));
    HBITMAP hb2 = CreateCompatibleBitmap(sdc, tw, th);
    HGDIOBJ o1 = SelectObject(mdc, hb), o2 = SelectObject(d2, hb2);
    if (PrintWindow(w->h, mdc, 2 /*PW_RENDERFULLCONTENT*/)) {
        SetStretchBltMode(d2, HALFTONE);
        StretchBlt(d2, 0, 0, tw, th, mdc, 0, 0, sw, sh, SRCCOPY);
        SelectObject(d2, o2);
        gp::Bitmap* tmp = gp::Bitmap::FromHBITMAP(hb2, nullptr);
        if (tmp) {
            gp::Bitmap* nb =
                tmp->Clone(0, 0, (INT)tmp->GetWidth(), (INT)tmp->GetHeight(),
                           PixelFormat32bppPARGB);
            delete tmp;
            if (nb) {
                delete w->snap;
                w->snap = nb;
            }
        }
    }
    SelectObject(mdc, o1);
    DeleteObject(hb);
    DeleteObject(hb2);
    DeleteDC(mdc);
    DeleteDC(d2);
    ReleaseDC(nullptr, sdc);
}

// ===================================================================
// Compact side pill
// ===================================================================
struct Row {
    HWND h;
    float y;
    float vy = 0;
};
static std::vector<Row>
    g_rows;  // display order == pinned order (visible windows only)
enum { H_NONE, H_HANDLE, H_HEADER, H_CHEV, H_GEAR, H_ROW, H_PIN, H_EXPAND };
struct Hit {
    int k;
    int idx;
};
struct PillState {
    HWND hwnd = nullptr;
    Canvas cv;
    float appear = 0, expand = 0;
    double appearV = 0, expandV = 0;
    bool wantAppear = false, wantExpand = false;
    int x = 0, y = 0;
    float radius = 0;
    bool dirty = false;
    Glass glass;
    float yFrac = 0.4f;
    int scroll = 0, curW = 0, curH = 0;
    int hoverRow = -1;
    bool hoverPin = false, tracking = false;
    DWORD lastInteract = 0, suppressUntil = 0;
    bool pressed = false;
    Hit pressHit{H_NONE, -1};
    POINT pressPt{};
    bool dragRow = false, dragPill = false;
    int dragIdx = -1, dragInsert = 0;
    float dragGrab = 0;
    int grabOff = 0;
    bool menuOpen = false, menuWasOpen = false, hoverPill = false,
         hoverTimer = false;
    int hoverBtn = 0;
    HHOOK hook = nullptr;
} g_pill;
static bool g_pillToggled = false, g_fsSuppress = false;

#define WM_WS_MENUCLOSE (WM_APP + 4)
struct MenuItem {
    int id;
    std::wstring text;
    bool checked;
    int kind;
};  // kind: 0 item, 1 section header, 2 separator
struct MenuState {
    HWND hwnd = nullptr;
    Canvas cv;
    std::vector<MenuItem> items;
    int hover = -1, press = -1, W = 0, H = 0, x = 0, y = 0;
    float r = 16, target = 0;
    double alpha = 0, vel = 0;
    bool dirty = false;
    Glass glass;
} g_menu;
static HHOOK g_menuHook = nullptr;
static bool IsMenuOpen() {
    return g_menu.hwnd && g_menu.target > 0;
}

// The monitor the pill lives on: the primary one, or the one holding the active window (see UpdatePillMonitor).
static HMONITOR g_pillMon = nullptr, g_pendingMon = nullptr;
static DWORD g_pendingTick = 0;
static std::wstring g_pillDev;
static HMONITOR PrimaryMon() {
    POINT o{0, 0};
    return MonitorFromPoint(o, MONITOR_DEFAULTTOPRIMARY);
}
static HMONITOR PillMonitor() {
    return g_pillMon ? g_pillMon : PrimaryMon();
}
static void UpdateScale() {
    UINT dx = 96, dy = 96;
    if (SUCCEEDED(GetDpiForMonitor(PillMonitor(), MDT_EFFECTIVE_DPI, &dx, &dy)))
        g_scale = dx / 96.f;
}
struct Geo {
    int hw, hh, ew, eh, hdr, rowH, pad, margin, thW, thH;
    RECT work;
};
static Geo GeoNow() {
    Geo g{};
    MONITORINFO mi{};
    mi.cbSize = sizeof mi;
    GetMonitorInfoW(PillMonitor(), &mi);
    g.work = mi.rcWork;
    g.margin = Sc(8);
    g.hw = Sc(g_cfg.hoverExpand ? 20 : 12);
    g.hh = Sc(g_cfg.hoverExpand ? 82 : 54);
    g.hdr = Sc(46);
    g.pad = Sc(8);
    g.rowH = Sc(g_cfg.thumbMode ? 76 : 48);
    g.ew = Sc(g_cfg.thumbMode ? 284 : 248);
    g.thW = Sc(84);
    g.thH = Sc(52);
    int maxH = (g.work.bottom - g.work.top) - Sc(48);
    g.eh = imin(g.hdr + g.pad * 2 + (int)g_rows.size() * g.rowH, maxH);
    return g;
}
static float RowBase(const Geo& g) {
    return (float)(g.hdr + g.pad);
}
static int MaxScroll(const Geo& g) {
    return imax(0, (int)g_rows.size() * g.rowH - (g.eh - g.hdr - 2 * g.pad));
}
static float TargetY(const Geo& g, int i) {
    int pos = i;
    if (g_pill.dragRow && g_pill.dragIdx >= 0) {
        if (i == g_pill.dragIdx)
            return g_rows[i].y;
        int o = i - (i > g_pill.dragIdx ? 1 : 0);
        pos = o + (o >= g_pill.dragInsert
                       ? 1
                       : 0);  // open a gap at the insertion slot
    }
    return RowBase(g) + pos * g.rowH - g_pill.scroll;
}
static RECT RowRectI(const Geo& g, int W, float y) {
    RECT r = {g.pad, (int)y, W - g.pad, (int)y + g.rowH - Sc(4)};
    return r;
}
static RECT ThumbRectOf(const Geo& g, const RECT& r) {
    int x = r.left + Sc(10), y = r.top + ((r.bottom - r.top) - g.thH) / 2;
    RECT t = {x, y, x + g.thW, y + g.thH};
    return t;
}
static RECT PinRectOf(const RECT& r) {
    int s = Sc(22), x = r.right - s - Sc(6),
        y = g_cfg.thumbMode ? r.top + Sc(8)
                            : r.top + ((r.bottom - r.top) - s) / 2;
    RECT p = {x, y, x + s, y + s};
    return p;
}
static RECT ChevRect(const Geo& g, int W) {
    int s = Sc(30);
    RECT r = {W - Sc(12) - s, (g.hdr - s) / 2, W - Sc(12), (g.hdr - s) / 2 + s};
    return r;
}
// Hover mode: a dedicated expand button at the top of the collapsed handle, above the dots. Only it expands the
// pill on hover, so resting the cursor on the dots (to use the mouse wheel) never opens it.
static RECT ExpandBtnRect(const Geo&, int W) {
    int s = Sc(16);
    RECT r = {(W - s) / 2, Sc(6), (W - s) / 2 + s, Sc(6) + s};
    return r;
}
static RECT GearRect(const Geo& g, int W) {
    RECT r = ChevRect(g, W);
    OffsetRect(&r, -Sc(32), 0);
    return r;
}

struct PR {
    int x, y, w, h;
    float r;
};
static PR PillRect() {
    Geo g = GeoNow();
    float
        e = fmaxf(0.f, g_pill.expand),
        a = g_pill
                .appear;  // raw spring values: a little overshoot reads as a settle
    PR p;
    p.w = (int)Lerp((float)g.hw, (float)g.ew, e);
    p.h = (int)Lerp((float)g.hh, (float)g.eh, e);
    int wh = g.work.bottom - g.work.top,
        cy = g.work.top + (int)(g_pill.yFrac * wh);
    p.y = iclamp(cy - p.h / 2, g.work.top + g.margin,
                 imax(g.work.top + g.margin, g.work.bottom - g.margin - p.h));
    int slide = (int)((1 - a) * (p.w + g.margin));
    p.x = g_cfg.sideRight ? g.work.right - g.margin - p.w + slide
                          : g.work.left + g.margin - slide;
    p.r =
        fminf(Lerp(g.hw / 2.f, (float)Sc(22), e), fminf(p.w / 2.f, p.h / 2.f));
    return p;
}

static void RenderRow(gp::Graphics& g,
                      const Theme& th,
                      const Geo& geo,
                      int W,
                      int i,
                      float ca,
                      bool elev) {
    Row& row = g_rows[i];
    Win* w = FindWin(row.h);
    if (!w)
        return;
    RECT rc = RowRectI(geo, W, row.y);
    float x = (float)rc.left, y = (float)rc.top,
          rw = (float)(rc.right - rc.left), rh = (float)(rc.bottom - rc.top);
    bool hov = g_pill.hoverRow == i && !g_pill.dragRow,
         fg = GetForegroundWindow() == row.h;
    float rr = (float)Sc(12);
    if (elev) {  // lifted row: soft layered shadow + opaque surface
        for (int k = 5; k >= 1; k--)
            FillRound(g, C(8, 0, 0, 0), x - k, y - k + 4, rw + k * 2.f,
                      rh + k * 2.f, rr + k);
        FillRound(g, th.solid, x, y, rw, rh, rr);
        FillRound(g, th.active, x, y, rw, rh, rr);
        StrokeRound(g, Ca(th.accent, 0.85f), x + 0.5f, y + 0.5f, rw - 1, rh - 1,
                    rr);
    } else if (hov)
        FillRound(g, Ca(th.active, ca), x, y, rw, rh, rr);
    else if (fg)
        FillRound(g, Ca(th.accent, 0.13f * ca), x, y, rw, rh, rr);
    if (fg && !elev)
        FillRound(g, Ca(th.accent, ca), x + Sc(3), y + rh / 2 - Sc(9),
                  (float)Sc(3), (float)Sc(18), 1.5f);
    gp::Color fgc = Ca(th.fg, ca), mut = Ca(th.muted, ca);
    RECT pr = PinRectOf(rc);
    bool hp = hov && g_pill.hoverPin;
    if (hp)
        FillRound(g, Ca(th.active, ca), (float)pr.left, (float)pr.top,
                  (float)(pr.right - pr.left), (float)(pr.bottom - pr.top),
                  (float)Sc(7));
    DrawGlyph(
        g, hp ? 0xE77A : 0xE842, (float)Sc(12), hp ? fgc : Ca(th.accent, ca),
        gp::RectF((float)pr.left, (float)pr.top, (float)(pr.right - pr.left),
                  (float)(pr.bottom - pr.top)));
    float tx;
    if (!g_cfg.thumbMode) {
        int plate = Sc(34), isz = Sc(24), px = rc.left + Sc(10),
            py = rc.top + ((rc.bottom - rc.top) - plate) / 2;
        FillRound(g, Ca(th.hover, ca), (float)px, (float)py, (float)plate,
                  (float)plate, (float)Sc(9));
        DrawIconImg(
            g, IconOf(w),
            gp::Rect(px + (plate - isz) / 2, py + (plate - isz) / 2, isz, isz),
            ca);
        tx = (float)(px + plate + Sc(12));
        DrawTxt(g, w->appName, (float)Sc(13.5f), false, fgc,
                gp::RectF(tx, y, (float)pr.left - tx - Sc(2), rh));
    } else {
        RECT tr = ThumbRectOf(geo, rc);
        float tx0 = (float)tr.left, ty0 = (float)tr.top,
              tw = (float)(tr.right - tr.left),
              th2 = (float)(tr.bottom - tr.top);
        FillRound(g, Ca(th.hover, ca), tx0, ty0, tw, th2, (float)Sc(7));
        gp::GraphicsState st = g.Save();
        gp::GraphicsPath cp;
        RoundPath(cp, tx0, ty0, tw, th2, (float)Sc(7));
        g.SetClip(&cp, gp::CombineModeIntersect);
        if (w->snap)
            g.DrawImage(
                w->snap,
                gp::RectF(
                    tx0, ty0, tw,
                    th2));  // static fallback; the DWM thumbnail covers it when live
        else
            DrawIconImg(g, IconOf(w),
                        gp::Rect((int)(tx0 + tw / 2 - Sc(14)),
                                 (int)(ty0 + th2 / 2 - Sc(14)), Sc(28), Sc(28)),
                        ca);
        g.Restore(st);
        StrokeRound(g, Ca(th.border, ca), tx0 - 0.5f, ty0 - 0.5f, tw + 1,
                    th2 + 1, (float)Sc(7));
        tx = tx0 + tw + Sc(12);
        DrawTxt(g, w->appName, (float)Sc(13.5f), true, fgc,
                gp::RectF(tx, y + Sc(12), (float)pr.left - tx - Sc(2),
                          (float)Sc(20)));
        DrawTxt(g, w->title, (float)Sc(11.5f), false, mut,
                gp::RectF(tx, y + Sc(34), (float)rc.right - tx - Sc(10),
                          (float)Sc(18)));
    }
}
static void RenderPill(int W, int H, float r) {
    Canvas& c = g_pill.cv;
    if (!c.Ensure(W, H, false))
        return;
    c.Clear(W, H);
    gp::Graphics& g = *c.g;
    Theme th = CurTheme();
    Geo geo = GeoNow();
    float e = g_pill.expand;
    bool gl = g_pill.glass.ok;
    // With glass behind, the background stays clear (alpha 2 keeps it hit-testable); otherwise a solid surface.
    if (!gl)
        FillRound(g, th.solid, 0, 0, (float)W, (float)H, r);
    else
        FillRound(g, C(2, 0, 0, 0), 0, 0, (float)W, (float)H, r);
    bool hotHandle = g_pill.hoverPill && e < 0.5f;
    if (hotHandle)
        FillRound(g, th.hover, 0, 0, (float)W, (float)H, r);
    if (!gl)
        StrokeEdge(g, th, 0.5f, 0.5f, W - 1.f, H - 1.f,
                   r);  // glass draws its own rim
    if (hotHandle)
        StrokeRound(g, Ca(th.accent, 0.7f), 0.5f, 0.5f, W - 1.f, H - 1.f, r);
    float ha = 1 - Clamp01(e / 0.35f);
    if (ha > 0) {  // collapsed handle: one accent dot per pinned window (max 4)
        float cy = H / 2.f;
        if (g_cfg.hoverExpand) {
            RECT br = ExpandBtnRect(geo, W);
            bool hb = g_pill.hoverBtn == H_EXPAND;
            FillRound(g, Ca(hb ? th.active : th.hover, ha), (float)br.left,
                      (float)br.top, (float)(br.right - br.left),
                      (float)(br.bottom - br.top), (br.right - br.left) / 2.f);
            if (hb)
                StrokeRound(g, Ca(th.accent, 0.8f * ha), br.left + 0.5f,
                            br.top + 0.5f, (float)(br.right - br.left) - 1,
                            (float)(br.bottom - br.top) - 1,
                            (br.right - br.left) / 2.f);
            DrawGlyph(g, g_cfg.sideRight ? 0xE76B : 0xE76C, (float)Sc(10),
                      hb ? Ca(th.accent, ha) : Ca(th.fg, 0.85f * ha),
                      gp::RectF((float)br.left, (float)br.top,
                                (float)(br.right - br.left),
                                (float)(br.bottom - br.top)));
            float top = (float)(br.bottom + Sc(6));
            cy = top + (H - Sc(6) - top) /
                           2.f;  // the dots sit in the space below the button
        }
        int n = imin((int)g_rows.size(), 4);
        float d = (float)Sc(hotHandle ? 5 : 4), gap = (float)Sc(5),
              tot = n * d + (n - 1) * gap;
        gp::SolidBrush b(Ca(th.accent, ha));
        for (int i = 0; i < n; i++)
            g.FillEllipse(&b, W / 2.f - d / 2, cy - tot / 2 + i * (d + gap), d,
                          d);
    }
    float ca = Clamp01((e - 0.5f) / 0.5f);
    if (ca <= 0)
        return;
    // header: pin glyph, title, count badge, gear + collapse buttons
    DrawGlyph(g, 0xE718, (float)Sc(14), Ca(th.accent, ca),
              gp::RectF((float)Sc(12), 0, (float)Sc(24), (float)geo.hdr));
    DrawTxt(g, L"Pinned", (float)Sc(14), true, Ca(th.fg, ca),
            gp::RectF((float)Sc(38), 0, (float)Sc(70), (float)geo.hdr));
    float bx = (float)Sc(96), by = (geo.hdr - Sc(20)) / 2.f;
    FillRound(g, Ca(th.accent, 0.22f * ca), bx, by, (float)Sc(24),
              (float)Sc(20), (float)Sc(10));
    DrawTxt(g, std::to_wstring(g_rows.size()), (float)Sc(12), true,
            Ca(th.accent, ca), gp::RectF(bx, by, (float)Sc(24), (float)Sc(20)),
            gp::StringAlignmentCenter);
    RECT cr = ChevRect(geo, W), gr = GearRect(geo, W);
    if (g_pill.hoverBtn == H_CHEV)
        FillRound(g, Ca(th.active, ca), (float)cr.left, (float)cr.top,
                  (float)(cr.right - cr.left), (float)(cr.bottom - cr.top),
                  (float)Sc(9));
    if (g_pill.hoverBtn == H_GEAR || IsMenuOpen())
        FillRound(g, Ca(th.active, ca), (float)gr.left, (float)gr.top,
                  (float)(gr.right - gr.left), (float)(gr.bottom - gr.top),
                  (float)Sc(9));
    DrawGlyph(
        g, g_cfg.sideRight ? 0xE76C : 0xE76B, (float)Sc(12),
        Ca(th.fg, ca * 0.8f),
        gp::RectF((float)cr.left, (float)cr.top, (float)(cr.right - cr.left),
                  (float)(cr.bottom - cr.top)));
    DrawGlyph(
        g, 0xE713, (float)Sc(14), Ca(th.fg, ca * 0.8f),
        gp::RectF((float)gr.left, (float)gr.top, (float)(gr.right - gr.left),
                  (float)(gr.bottom - gr.top)));
    FillRound(g, Ca(th.border, 0.7f * ca), (float)geo.pad + Sc(4),
              (float)geo.hdr - 1, (float)(W - 2 * geo.pad - Sc(8)), 1.f, 0.5f);
    g.SetClip(gp::RectF(0, (float)geo.hdr, (float)W, (float)(H - geo.hdr)));
    if (g_pill.dragRow) {  // insertion indicator: ghost slot + accent edge
        float sy = RowBase(geo) + g_pill.dragInsert * geo.rowH - g_pill.scroll;
        FillRound(g, Ca(th.accent, 0.10f * ca), (float)geo.pad, sy,
                  (float)(W - 2 * geo.pad), (float)(geo.rowH - Sc(4)),
                  (float)Sc(12));
        FillRound(g, th.accent, (float)geo.pad + Sc(8), sy - 1,
                  (float)(W - 2 * geo.pad - Sc(16)), 2.f, 1.f);
    }
    for (int i = 0; i < (int)g_rows.size(); i++) {
        if (i == g_pill.dragIdx && g_pill.dragRow)
            continue;
        if (g_rows[i].y + geo.rowH < geo.hdr || g_rows[i].y > H)
            continue;
        RenderRow(g, th, geo, W, i, ca, false);
    }
    if (g_pill.dragRow && g_pill.dragIdx >= 0 &&
        g_pill.dragIdx < (int)g_rows.size())
        RenderRow(g, th, geo, W, g_pill.dragIdx, ca, true);
    int ms = MaxScroll(geo);
    if (ms > 0) {
        float vh = (float)(H - geo.hdr - 2 * geo.pad),
              th2 = fmaxf(vh * vh / (vh + ms), (float)Sc(24));
        FillRound(g, Ca(th.muted, 0.6f * ca), (float)(W - Sc(5)),
                  geo.hdr + geo.pad + (vh - th2) * g_pill.scroll / ms,
                  (float)Sc(2), th2, 1.f);
    }
    g.ResetClip();
}
static void PillInvalidate() {
    g_pill.dirty = true;
    KickAnim();
}
static void PillApply() {
    if (!g_pill.hwnd)
        return;
    UpdateScale();
    Geo geo = GeoNow();
    g_pill.scroll = iclamp(g_pill.scroll, 0, MaxScroll(geo));
    PR p = PillRect();
    g_pill.x = p.x;
    g_pill.y = p.y;
    g_pill.curW = p.w;
    g_pill.curH = p.h;
    g_pill.radius = p.r;
    g_pill.dirty = true;
    KickAnim();
}
static void RenderPill(int W, int H, float r);
// One frame of the pill: glass first (so the content knows whether it may leave its background clear),
// then the content pushed as a per-pixel-alpha layered bitmap.
static void PillPresent() {
    g_pill.dirty = false;
    bool want = g_pill.appear > 0.001f || g_pill.wantAppear;
    if (!g_pill.hwnd || !want || g_pill.curW < 2) {
        if (g_pill.hwnd && IsWindowVisible(g_pill.hwnd))
            ShowWindow(g_pill.hwnd, SW_HIDE);
        GlassHide(g_pill.glass);
        return;
    }
    if (!IsWindowVisible(g_pill.hwnd))
        SetWindowPos(g_pill.hwnd, HWND_TOPMOST, g_pill.x, g_pill.y, g_pill.curW,
                     g_pill.curH, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    Theme th = CurTheme();
    RECT rc = {g_pill.x, g_pill.y, g_pill.x + g_pill.curW,
               g_pill.y + g_pill.curH};
    GlassUpdate(g_pill.glass, g_pill.hwnd, rc, g_pill.radius, 1.f, TintAlphaF(),
                th, g_cfg.shadow);
    RenderPill(g_pill.curW, g_pill.curH, g_pill.radius);
    PresentLayered(g_pill.hwnd, g_pill.cv, g_pill.x, g_pill.y, g_pill.curW,
                   g_pill.curH, 1.f);
}
static void ApplyPillAccent() {
    g_pill.dirty = g_menu.dirty = true;
    KickAnim();
}

static Hit PillHit(POINT p) {
    Geo g = GeoNow();
    int W = g_pill.curW;
    if (g_pill.expand < 0.9f) {
        if (g_cfg.hoverExpand) {
            RECT b = ExpandBtnRect(g, W);
            InflateRect(&b, Sc(2), Sc(3));
            if (PtInRect(&b, p))
                return {H_EXPAND, -1};
        }
        return {H_HANDLE, -1};
    }
    if (p.y < g.hdr) {
        RECT c = ChevRect(g, W), ge = GearRect(g, W);
        if (PtInRect(&c, p))
            return {H_CHEV, -1};
        if (PtInRect(&ge, p))
            return {H_GEAR, -1};
        return {H_HEADER, -1};
    }
    for (int i = 0; i < (int)g_rows.size(); i++) {
        RECT r = RowRectI(g, W, g_rows[i].y);
        if (PtInRect(&r, p)) {
            RECT pr = PinRectOf(r);
            return {PtInRect(&pr, p) ? H_PIN : H_ROW, i};
        }
    }
    return {H_NONE, -1};
}

// Live thumbnails: one DWM registration + host window per row, released as soon as a row leaves the list.
static void UpdateThumbs() {
    bool want = g_cfg.enabled && g_cfg.thumbMode && g_cfg.thumbs == 0 &&
                g_pill.expand >= 0.99f && g_pill.hwnd &&
                IsWindowVisible(g_pill.hwnd) && g_pill.curW > 0;
    if (!want) {
        ThumbDropAll();
        return;
    }
    Geo geo = GeoNow();
    int W = g_pill.curW, H = g_pill.curH;
    RECT vp = {0, geo.hdr, W, H - Sc(2)};
    std::vector<HWND> keep;
    bool created = false;
    for (auto& row : g_rows) {
        keep.push_back(row.h);
        RECT rc = RowRectI(geo, W, row.y), tr = ThumbRectOf(geo, rc);
        auto it = g_thumbs.find(row.h);
        if (IsIconic(row.h)) {
            if (it != g_thumbs.end())
                ThumbDrop(row.h);
            continue;
        }  // icon fallback is drawn instead
        if (it == g_thumbs.end()) {
            auto f = g_thumbFail.find(row.h);
            if (f != g_thumbFail.end() && GetTickCount() - f->second < 5000)
                continue;
            HWND host = CreateWindowExW(
                WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST,
                L"WindowStackThumb", L"", WS_POPUP, 0, 0, 1, 1, nullptr,
                nullptr, g_inst, nullptr);
            HTHUMBNAIL t = nullptr;
            if (!host || FAILED(DwmRegisterThumbnail(host, row.h, &t)) || !t) {
                if (host)
                    DestroyWindow(host);
                g_thumbFail[row.h] = GetTickCount();
                continue;
            }
            ThumbHost th;
            th.host = host;
            th.t = t;
            it = g_thumbs.emplace(row.h, th).first;
            created = true;
        }
        ThumbHost& th = it->second;
        SIZE ss{};
        if (FAILED(DwmQueryThumbnailSourceSize(th.t, &ss)) || ss.cx < 1 ||
            ss.cy < 1)
            continue;
        float k = fminf((float)(tr.right - tr.left) / ss.cx,
                        (float)(tr.bottom - tr.top) / ss.cy);
        int dw = imax(1, (int)(ss.cx * k)), dh = imax(1, (int)(ss.cy * k));
        RECT d = {tr.left + ((tr.right - tr.left) - dw) / 2,
                  tr.top + ((tr.bottom - tr.top) - dh) / 2, 0, 0};
        d.right = d.left + dw;
        d.bottom = d.top + dh;
        RECT v;
        bool vis = IntersectRect(&v, &d, &vp) != 0;
        if (!vis) {
            if (IsWindowVisible(th.host))
                ShowWindow(th.host, SW_HIDE);
            continue;
        }
        int vw = v.right - v.left, vh = v.bottom - v.top;
        RECT scr = {g_pill.x + v.left, g_pill.y + v.top, g_pill.x + v.right,
                    g_pill.y + v.bottom};
        bool full = EqualRect(&v, &d) != 0;
        if (!EqualRect(&scr, &th.rc) || !IsWindowVisible(th.host)) {
            SetWindowPos(th.host, nullptr, scr.left, scr.top, vw, vh,
                         SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
            if (vw != th.rw || vh != th.rh || full != th.full) {
                if (full)
                    SetWindowRgn(th.host,
                                 CreateRoundRectRgn(0, 0, vw + 1, vh + 1,
                                                    Sc(12), Sc(12)),
                                 FALSE);  // rounded thumbnail
                else
                    SetWindowRgn(th.host, nullptr, FALSE);
                th.rw = vw;
                th.rh = vh;
                th.full = full;
            }
            th.rc = scr;
        }
        DWM_THUMBNAIL_PROPERTIES pr{};
        pr.dwFlags = DWM_TNP_VISIBLE | DWM_TNP_OPACITY |
                     DWM_TNP_SOURCECLIENTAREAONLY | DWM_TNP_RECTDESTINATION |
                     DWM_TNP_RECTSOURCE;
        pr.fVisible = TRUE;
        pr.opacity = 255;
        pr.fSourceClientAreaOnly = FALSE;
        pr.rcDestination = {0, 0, vw, vh};
        pr.rcSource = {(LONG)((v.left - d.left) * ss.cx / dw),
                       (LONG)((v.top - d.top) * ss.cy / dh),
                       (LONG)((v.right - d.left) * ss.cx / dw),
                       (LONG)((v.bottom - d.top) * ss.cy / dh)};
        DwmUpdateThumbnailProperties(th.t, &pr);
    }
    std::vector<HWND> gone;
    for (auto& p : g_thumbs)
        if (std::find(keep.begin(), keep.end(), p.first) == keep.end())
            gone.push_back(p.first);
    for (HWND h : gone)
        ThumbDrop(h);
    if (created)
        RaiseOwn();  // hosts must sit above the pill and below the flyout/toast
}

static void RefreshRows() {
    std::vector<HWND> vis = VisiblePinned();
    std::unordered_map<HWND, float> old;
    for (auto& r : g_rows)
        old[r.h] = r.y;
    Geo geo = GeoNow();
    g_rows.clear();
    bool dragPresent = false;
    for (size_t i = 0; i < vis.size(); i++) {
        auto it = old.find(vis[i]);
        g_rows.push_back(
            {vis[i], it != old.end()
                         ? it->second
                         : RowBase(geo) + (float)i * geo.rowH - g_pill.scroll});
    }
    if (g_pill.dragRow) {
        for (auto& r : g_rows)
            (void)r;
        dragPresent =
            g_pill.dragIdx >= 0 && g_pill.dragIdx < (int)g_rows.size();
        if (!dragPresent)
            g_pill.dragRow = false;
    }
    if (g_cfg.thumbMode && g_cfg.thumbs == 1)
        for (auto& r : g_rows) {
            Win* w = FindWin(r.h);
            if (w && !w->snap)
                CaptureSnap(w);
        }
    if (g_pill.hoverRow >= (int)g_rows.size())
        g_pill.hoverRow = -1;
}
static void UpdatePillTarget() {
    int n = (int)VisiblePinned().size();
    if (n < 2)
        g_pillToggled = false;
    bool show = g_cfg.enabled && n >= 2 && !g_fsSuppress &&
                (g_cfg.autoShow ? !g_pillToggled : g_pillToggled);
    if (show == g_pill.wantAppear)
        return;
    g_pill.wantAppear = show;
    if (!show) {
        g_pill.wantExpand = false;
        HideToast();
    } else
        PillApply();
    KickAnim();
}
static void OnPinnedChanged() {
    RefreshRows();
    UpdatePillTarget();
    PillInvalidate();
    KickAnim();
}
static void RaiseOwn() {
    for (HWND h : g_pinned)
        if (Win* w = FindWin(h))
            UpdateOverlay(w);
    UINT fl = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;
    // Stack, top to bottom: toast, flyout (+glass), thumbnail hosts, pill (+glass). Each raise lands on top of the last.
    if (g_pill.hwnd && IsWindowVisible(g_pill.hwnd)) {
        SetWindowPos(g_pill.hwnd, HWND_TOPMOST, 0, 0, 0, 0, fl);
        GlassFollow(g_pill.glass, g_pill.hwnd);
    }
    for (auto& p : g_thumbs)
        if (p.second.host && IsWindowVisible(p.second.host))
            SetWindowPos(p.second.host, HWND_TOPMOST, 0, 0, 0, 0, fl);
    if (g_menu.hwnd && IsWindowVisible(g_menu.hwnd)) {
        SetWindowPos(g_menu.hwnd, HWND_TOPMOST, 0, 0, 0, 0, fl);
        GlassFollow(g_menu.glass, g_menu.hwnd);
    }
    if (g_toast.hwnd && IsWindowVisible(g_toast.hwnd)) {
        SetWindowPos(g_toast.hwnd, HWND_TOPMOST, 0, 0, 0, 0, fl);
        GlassFollow(g_toast.glass, g_toast.hwnd);
    }
}
// A pinned window can be raised above the pill by Windows or by the app itself (no event tells us). Walk the
// windows above the pill and, if any pinned one is there, put our surfaces back on top.
static void KeepOwnOnTop() {
    if (!g_pill.hwnd || !IsWindowVisible(g_pill.hwnd))
        return;
    static DWORD last = 0;
    DWORD now = GetTickCount();
    if (now - last < 30)
        return;
    last = now;
    for (HWND h = GetWindow(g_pill.hwnd, GW_HWNDPREV); h;
         h = GetWindow(h, GW_HWNDPREV))
        if (IsPinned(h)) {
            RaiseOwn();
            return;
        }
}
static void SetExpanded(bool e) {
    if (g_pill.wantExpand == e || !g_pill.wantAppear)
        return;
    g_pill.wantExpand = e;
    g_pill.lastInteract = GetTickCount();
    if (e)
        SetTimer(g_pill.hwnd, 13, 200, nullptr);
    else {
        KillTimer(g_pill.hwnd, 13);
        HideToast();
        CloseMenu();
        g_pill.scroll = 0;
    }
    KickAnim();
}

// Mouse-wheel over the collapsed handle: a low-level hook exists ONLY while the cursor is over the handle,
// so wheel input is never intercepted anywhere else.
static LRESULT CALLBACK LowLevelMouse(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION && wp == WM_MOUSEWHEEL && g_pill.hwnd &&
        g_pill.expand < 0.05f && g_pill.appear > 0.9f) {
        MSLLHOOKSTRUCT* ms = (MSLLHOOKSTRUCT*)lp;
        RECT r;
        if (GetWindowRect(g_pill.hwnd, &r) && PtInRect(&r, ms->pt)) {
            PostMessageW(g_pill.hwnd, WM_WS_WHEEL,
                         (short)HIWORD(ms->mouseData) < 0 ? 1 : 0, 0);
            return 1;
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}
static void WheelHook(bool on) {
    if (on && !g_pill.hook)
        g_pill.hook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouse,
                                        GetModuleHandleW(nullptr), 0);
    else if (!on && g_pill.hook) {
        UnhookWindowsHookEx(g_pill.hook);
        g_pill.hook = nullptr;
    }
}

static bool AnimStep() {
    double now = NowSec(), dt = now - g_lastAnimSec;
    g_lastAnimSec = now;
    dt = dt < 0.001 ? 0.001 : (dt > 0.05 ? 0.05 : dt);
    bool busy = false;
    {  // The pill slides in and out, and opens, on springs (a slight bounce, like the iPhone's Dynamic Island).
        double v = g_pill.appear, vel = g_pill.appearV;
        if (SpringTowards(v, vel, g_pill.wantAppear ? 1.0 : 0.0, 0.42, dt,
                          0.82))
            busy = true;
        g_pill.appear = (float)v;
        g_pill.appearV = vel;
        v = g_pill.expand;
        vel = g_pill.expandV;
        if (SpringTowards(v, vel, g_pill.wantExpand ? 1.0 : 0.0, 0.34, dt,
                          0.80))
            busy = true;
        g_pill.expand = (float)v;
        g_pill.expandV = vel;
    }
    Geo geo = GeoNow();
    if (g_pill.dragRow && g_pill.dragIdx >= 0 &&
        g_pill.dragIdx < (int)g_rows.size()) {
        POINT p;
        GetCursorPos(&p);
        ScreenToClient(g_pill.hwnd, &p);
        int step = (int)lround(Sc(8) * dt * 60);
        if (p.y < geo.hdr + Sc(14))
            g_pill.scroll -= step;
        else if (p.y > g_pill.curH - Sc(14))
            g_pill.scroll += step;
        g_pill.scroll = iclamp(g_pill.scroll, 0, MaxScroll(geo));
        float top = p.y - g_pill.dragGrab;
        g_rows[g_pill.dragIdx].y = top;
        g_rows[g_pill.dragIdx].vy = 0;
        g_pill.dragInsert =
            iclamp((int)floorf(
                       (top + geo.rowH / 2.f - (RowBase(geo) - g_pill.scroll)) /
                       geo.rowH),
                   0, (int)g_rows.size() - 1);
        busy = true;
    }
    for (int i = 0; i < (int)g_rows.size(); i++) {
        if (g_pill.dragRow && i == g_pill.dragIdx)
            continue;
        double y = g_rows[i].y, vy = g_rows[i].vy;
        if (SpringTowards(y, vy, TargetY(geo, i), 0.22, dt, 1.0))
            busy = true;  // neighbouring rows glide aside
        g_rows[i].y = (float)y;
        g_rows[i].vy = (float)vy;
    }
    PillApply();
    if (g_pill.expand >= 0.99f)
        UpdateThumbs();
    else
        ThumbDropAll();
    if (!g_pill.wantAppear && g_pill.appear <= 0.001f && g_pill.hwnd &&
        IsWindowVisible(g_pill.hwnd)) {
        ThumbDropAll();
        WheelHook(false);
        g_pill.curW = 0;
    }
    if (IsMenuOpen() && (g_pill.expand < 0.5f || !g_pill.wantAppear))
        CloseMenu();
    bool tb = ToastStep(dt), mb = MenuStep(dt);
    if (g_pill.dirty)
        PillPresent();
    return busy || tb || mb || g_pill.dragRow || g_pill.dragPill;
}

static void CommitDrag() {
    if (g_pill.dragIdx < 0 || g_pill.dragIdx >= (int)g_rows.size()) {
        g_pill.dragRow = false;
        return;
    }
    std::vector<HWND> order;
    for (auto& r : g_rows)
        order.push_back(r.h);
    HWND d = order[g_pill.dragIdx];
    order.erase(order.begin() + g_pill.dragIdx);
    order.insert(
        order.begin() + iclamp(g_pill.dragInsert, 0, (int)order.size()), d);
    for (HWND h : g_pinned)
        if (std::find(order.begin(), order.end(), h) == order.end())
            order.push_back(h);  // hidden pins keep trailing slots
    g_pinned = order;
    g_pill.dragRow = false;
    g_pill.dragIdx = -1;
    SaveOrders();
    ApplyZOrder();  // the real windows now follow the list order
    std::vector<HWND> vis = VisiblePinned();
    std::vector<Row> nr;
    for (HWND h : vis) {
        float y = 0;
        for (auto& r : g_rows)
            if (r.h == h)
                y = r.y;
        nr.push_back({h, y});
    }
    g_rows = nr;
    KickAnim();
}
// ---- Settings flyout: a rounded acrylic window docked OUTSIDE the pill (never over or under it) ----
enum {
    MID_DI = 100,
    MID_DT,
    MID_SL,
    MID_SR,
    MID_TS,
    MID_TD,
    MID_TL,
    MID_MP,
    MID_MA,
    MID_RESET,
    MID_UNPIN,
    MID_CLEAR
};
static int MenuKindH(int kind) {
    return Sc(kind == 0 ? 34 : (kind == 1 ? 30 : 10));
}
static int MenuHit(POINT p) {
    int y = Sc(8);
    for (int i = 0; i < (int)g_menu.items.size(); i++) {
        int h = MenuKindH(g_menu.items[i].kind);
        if (g_menu.items[i].kind == 0 && p.y >= y && p.y < y + h && p.x >= 0 &&
            p.x < g_menu.W)
            return i;
        y += h;
    }
    return -1;
}
static void RenderMenu() {
    int W = g_menu.W, H = g_menu.H;
    if (W < 2 || !g_menu.cv.Ensure(W, H, false))
        return;
    Canvas& c = g_menu.cv;
    c.Clear(W, H);
    gp::Graphics& g = *c.g;
    Theme th = CurTheme();
    bool gl = g_menu.glass.ok;
    if (!gl) {
        FillRound(g, th.solid, 0, 0, (float)W, (float)H, g_menu.r);
        StrokeEdge(g, th, 0.5f, 0.5f, W - 1.f, H - 1.f, g_menu.r);
    } else
        FillRound(g, C(2, 0, 0, 0), 0, 0, (float)W, (float)H, g_menu.r);
    int y = Sc(8);
    for (int i = 0; i < (int)g_menu.items.size(); i++) {
        MenuItem& it = g_menu.items[i];
        int h = MenuKindH(it.kind);
        if (it.kind == 1)
            DrawTxt(g, it.text, (float)Sc(11), true, th.muted,
                    gp::RectF((float)Sc(18), (float)y + Sc(4),
                              (float)(W - Sc(36)), (float)(h - Sc(4))));
        else if (it.kind == 2)
            FillRound(g, Ca(th.border, 0.8f), (float)Sc(14), (float)y + h / 2.f,
                      (float)(W - Sc(28)), 1.f, 0.5f);
        else {
            if (i == g_menu.hover)
                FillRound(g, th.active, (float)Sc(6), (float)y,
                          (float)(W - Sc(12)), (float)h, (float)Sc(10));
            if (it.checked)
                DrawGlyph(g, 0xE73E, (float)Sc(13), th.accent,
                          gp::RectF((float)Sc(12), (float)y, (float)Sc(24),
                                    (float)h));
            DrawTxt(g, it.text, (float)Sc(13.5f), false, th.fg,
                    gp::RectF((float)Sc(40), (float)y, (float)(W - Sc(52)),
                              (float)h));
        }
        y += h;
    }
}
static LRESULT CALLBACK MenuMouseHook(int code, WPARAM wp, LPARAM lp) {
    // Installed only while the flyout is open: a click anywhere outside the flyout and the pill dismisses it.
    if (code == HC_ACTION && IsMenuOpen() &&
        (wp == WM_LBUTTONDOWN || wp == WM_RBUTTONDOWN ||
         wp == WM_MBUTTONDOWN)) {
        MSLLHOOKSTRUCT* ms = (MSLLHOOKSTRUCT*)lp;
        RECT a, b;
        GetWindowRect(g_menu.hwnd, &a);
        GetWindowRect(g_pill.hwnd, &b);
        if (!PtInRect(&a, ms->pt) && !PtInRect(&b, ms->pt))
            PostMessageW(g_menu.hwnd, WM_WS_MENUCLOSE, 0, 0);
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}
static void MenuHook(bool on) {
    if (on && !g_menuHook)
        g_menuHook = SetWindowsHookExW(WH_MOUSE_LL, MenuMouseHook,
                                       GetModuleHandleW(nullptr), 0);
    else if (!on && g_menuHook) {
        UnhookWindowsHookEx(g_menuHook);
        g_menuHook = nullptr;
    }
}
static void CloseMenu() {
    if (!g_menu.hwnd || g_menu.target <= 0)
        return;
    g_menu.target = 0;
    g_pill.menuOpen = false;
    g_pill.lastInteract = GetTickCount();
    MenuHook(false);
    if (!(g_cfg.anim && !g_reducedMotion))
        g_menu.alpha = 0;
    g_menu.dirty = true;
    PillInvalidate();
    KickAnim();
}
static void OpenMenu() {
    if (!g_menu.hwnd || IsMenuOpen())
        return;
    HideToast();
    auto I = [](int id, const wchar_t* t, bool chk) {
        return MenuItem{id, t, chk, 0};
    };
    g_menu.items = {{0, L"Display", false, 1},
                    I(MID_DI, L"Icon + application name", !g_cfg.thumbMode),
                    I(MID_DT, L"Application name + thumbnail", g_cfg.thumbMode),
                    {0, L"", false, 2},
                    {0, L"Dock to", false, 1},
                    I(MID_SL, L"Left edge", !g_cfg.sideRight),
                    I(MID_SR, L"Right edge", g_cfg.sideRight),
                    {0, L"", false, 2},
                    {0, L"Theme", false, 1},
                    I(MID_TS, L"Follow Windows", g_cfg.theme == 0),
                    I(MID_TD, L"Dark", g_cfg.theme == 1),
                    I(MID_TL, L"Light", g_cfg.theme == 2),
                    {0, L"", false, 2},
                    {0, L"Show on", false, 1},
                    I(MID_MP, L"Primary monitor", g_cfg.pillMon == 0),
                    I(MID_MA, L"Active window's monitor", g_cfg.pillMon == 1),
                    {0, L"", false, 2},
                    I(MID_RESET, L"Reset pill position", false),
                    I(MID_UNPIN, L"Unpin all windows", false),
                    I(MID_CLEAR, L"Clear saved window positions", false)};
    int H = Sc(16);
    for (auto& it : g_menu.items)
        H += MenuKindH(it.kind);
    int W = Sc(264);
    RECT pr;
    GetWindowRect(g_pill.hwnd, &pr);
    MONITORINFO mi{};
    mi.cbSize = sizeof mi;
    GetMonitorInfoW(MonitorFromRect(&pr, MONITOR_DEFAULTTONEAREST), &mi);
    int gap = Sc(14);  // room for the pill's shadow too
    int x = g_cfg.sideRight
                ? pr.left - gap - W
                : pr.right + gap;  // stacked beside the pill, on its inner side
    int y = iclamp(pr.top, mi.rcWork.top + Sc(8),
                   imax(mi.rcWork.top + Sc(8), mi.rcWork.bottom - Sc(8) - H));
    x = iclamp(x, mi.rcWork.left, imax(mi.rcWork.left, mi.rcWork.right - W));
    g_menu.W = W;
    g_menu.H = H;
    g_menu.x = x;
    g_menu.y = y;
    g_menu.r = (float)Sc(18);
    g_menu.hover = g_menu.press = -1;
    g_menu.target = 1;
    g_menu.vel = 0;
    g_menu.alpha = (g_cfg.anim && !g_reducedMotion) ? 0.0 : 1.0;
    g_pill.menuOpen = true;
    g_menu.dirty = true;
    MenuHook(true);
    PillInvalidate();
    KickAnim();
}
// One frame of the flyout: it glides out from the pill on a spring while the glass and content fade as one.
static bool MenuStep(double dt) {
    if (!g_menu.hwnd)
        return false;
    bool open = g_menu.target > 0, shown = IsWindowVisible(g_menu.hwnd) != 0;
    if (!open && !shown)
        return false;
    bool moving =
        SpringTowards(g_menu.alpha, g_menu.vel, g_menu.target, 0.30, dt, 0.78);
    if (!moving && !g_menu.dirty && shown)
        return false;
    g_menu.dirty = false;
    float a = Clamp01((float)g_menu.alpha);
    if (!open && g_menu.alpha <= 0.002) {
        ShowWindow(g_menu.hwnd, SW_HIDE);
        GlassHide(g_menu.glass);
        return false;
    }
    int off = (int)((1 - g_menu.alpha) * Sc(18)) *
              (g_cfg.sideRight ? 1 : -1);  // toward the pill while closed
    int x = g_menu.x + off, y = g_menu.y;
    if (!shown)
        ShowWindow(g_menu.hwnd, SW_SHOWNOACTIVATE);
    Theme th = CurTheme();
    RECT rc = {x, y, x + g_menu.W, y + g_menu.H};
    GlassUpdate(g_menu.glass, g_menu.hwnd, rc, g_menu.r, a, TintAlphaF(), th,
                g_cfg.shadow);
    RenderMenu();
    PresentLayered(g_menu.hwnd, g_menu.cv, x, y, g_menu.W, g_menu.H, a);
    if (!shown)
        RaiseOwn();
    return moving || open;
}
static void MenuExec(int id) {
    switch (id) {
        case MID_DI:
            SetPref(L"displayMode", L"icon");
            break;
        case MID_DT:
            SetPref(L"displayMode", L"thumb");
            break;
        case MID_SL:
            SetPref(L"pillSide", L"left");
            break;
        case MID_SR:
            SetPref(L"pillSide", L"right");
            break;
        case MID_TS:
            SetPref(L"theme", L"system");
            break;
        case MID_TD:
            SetPref(L"theme", L"dark");
            break;
        case MID_TL:
            SetPref(L"theme", L"light");
            break;
        case MID_MP:
            SetPref(L"pillMonitor", L"primary");
            break;
        case MID_MA:
            SetPref(L"pillMonitor", L"active");
            break;
        case MID_RESET:
            g_pill.yFrac = 0.4f;
            g_prefs.erase(L"pillY:" + g_pillDev);
            if (g_pillMon == PrimaryMon())
                g_prefs.erase(L"pillY");
            MarkDirty();
            break;
        case MID_UNPIN: {
            std::vector<HWND> v = g_pinned;
            for (HWND h : v)
                PinWindow(h, false, false);
            break;
        }
        case MID_CLEAR:
            g_recs.clear();
            for (auto& p : g_wins) {
                p.second->rec = -1;
                if (p.second->pinned) {
                    EnsureRec(p.second);
                    g_recs[p.second->rec].pinned = true;
                }
            }
            SaveOrders();
            break;
    }
    if (id >= MID_DI && id <= MID_MA) {
        LoadSettings(false);
        ApplySettings();
    }
    PillApply();
    KickAnim();
}
static LRESULT CALLBACK MenuProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_PAINT:
            ValidateRect(h, nullptr);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_ARROW));
            return TRUE;
        case WM_MOUSEMOVE: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            TRACKMOUSEEVENT t = {sizeof t, TME_LEAVE, h, 0};
            TrackMouseEvent(&t);
            int i = MenuHit(p);
            if (i != g_menu.hover) {
                g_menu.hover = i;
                g_menu.dirty = true;
                KickAnim();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_menu.hover = -1;
            g_menu.dirty = true;
            KickAnim();
            return 0;
        case WM_LBUTTONDOWN: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            g_menu.press = MenuHit(p);
            return 0;
        }
        case WM_LBUTTONUP: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            int i = MenuHit(p);
            if (i >= 0 && i == g_menu.press) {
                int id = g_menu.items[i].id;
                CloseMenu();
                MenuExec(id);
            }
            g_menu.press = -1;
            return 0;
        }
        case WM_WS_MENUCLOSE:
            CloseMenu();
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
static void ClickHit(Hit h) {
    switch (h.k) {
        case H_HANDLE:
        case H_EXPAND:
            SetExpanded(true);
            break;  // a click always opens it
        case H_CHEV:
            SetExpanded(false);
            break;
        case H_GEAR:
            if (!g_pill.menuWasOpen)
                OpenMenu();
            break;  // a second click on the gear closes it
        case H_ROW:
            if (h.idx >= 0 && h.idx < (int)g_rows.size()) {
                HWND t = g_rows[h.idx].h;
                ActivateWindow(t);
                MoveToFront(t);
                ApplyZOrder();
                RefreshRows();
                KickAnim();
            }
            break;
        case H_PIN:
            if (h.idx >= 0 && h.idx < (int)g_rows.size())
                PinWindow(g_rows[h.idx].h, false, false);
            break;
    }
}
// Vertical position is remembered per monitor (keyed by its device name).
static void SavePillY() {
    g_prefs[L"pillY:" + g_pillDev] =
        std::to_wstring((int)(g_pill.yFrac * 1000));
    MarkDirty();
}
static void LoadPillY() {
    auto it = g_prefs.find(L"pillY:" + g_pillDev);
    if (it == g_prefs.end() && g_pillMon == PrimaryMon())
        it = g_prefs.find(L"pillY");  // older single position
    g_pill.yFrac = (it != g_prefs.end())
                       ? iclamp(_wtoi(it->second.c_str()), 50, 950) / 1000.f
                       : 0.4f;
}
static std::wstring MonDev(HMONITOR m) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof mi;
    return GetMonitorInfoW(m, (MONITORINFO*)&mi) ? std::wstring(mi.szDevice)
                                                 : std::wstring();
}
// Chooses the pill's monitor. Following the active window is debounced (350 ms) so Alt-Tab or a passing
// focus change does not make the pill hop around; a hop collapses the pill and slides it in on the new monitor.
static void UpdatePillMonitor(bool force) {
    HMONITOR primary = PrimaryMon(), want = primary;
    if (g_cfg.pillMon == 1) {
        HWND fg = GetForegroundWindow();
        if (fg && fg != g_pill.hwnd && !Blacklisted(ClsOf(fg)))
            want = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
        else
            want = g_pillMon ? g_pillMon : primary;
    }
    bool valid = g_mons.empty();
    for (auto& m : g_mons)
        if (m.h == want)
            valid = true;
    if (!valid)
        want = primary;
    if (want == g_pillMon) {
        g_pendingMon = nullptr;
        return;
    }
    DWORD now = GetTickCount();
    if (!force && g_pillMon) {
        if (want != g_pendingMon) {
            g_pendingMon = want;
            g_pendingTick = now;
            return;
        }
        if (now - g_pendingTick < 350)
            return;
    }
    g_pendingMon = nullptr;
    bool had = g_pillMon != nullptr;
    g_pillMon = want;
    g_pillDev = MonDev(want);
    UpdateScale();
    LoadPillY();
    if (had && g_pill.hwnd && IsWindowVisible(g_pill.hwnd)) {
        CloseMenu();
        ThumbDropAll();
        HideToast();
        g_pill.wantExpand = false;
        g_pill.expand = 0;
        g_pill.expandV = 0;
        g_pill.appear = 0;
        g_pill.appearV = 0;
        KillTimer(g_pill.hwnd, 13);
    }
    PillApply();
    KickAnim();
}

static void BeginRowDrag(int idx, float grab) {
    g_pill.dragRow = true;
    g_pill.dragIdx = idx;
    g_pill.dragGrab = grab;
    g_pill.dragInsert = idx;
    KickAnim();
}
static LRESULT CALLBACK PillProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_PAINT:
            ValidateRect(h, nullptr);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, g_pill.dragPill || g_pill.dragRow
                                               ? IDC_SIZENS
                                               : IDC_ARROW));
            return TRUE;
        case WM_MOUSEMOVE: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            g_pill.lastInteract = GetTickCount();
            if (!g_pill.tracking) {
                TRACKMOUSEEVENT t = {sizeof t, TME_LEAVE, h, 0};
                TrackMouseEvent(&t);
                g_pill.tracking = true;
            }
            if (!g_pill.hoverPill) {
                g_pill.hoverPill = true;
                PillInvalidate();
            }
            if (g_pill.pressed) {
                int dx = abs(p.x - g_pill.pressPt.x),
                    dy = abs(p.y - g_pill.pressPt.y);
                Geo geo = GeoNow();
                if ((g_pill.pressHit.k == H_HANDLE ||
                     g_pill.pressHit.k == H_EXPAND ||
                     g_pill.pressHit.k == H_HEADER) &&
                    (g_pill.dragPill || dy > Sc(4) || dx > Sc(4))) {
                    if (!g_pill.dragPill) {
                        g_pill.dragPill = true;
                        POINT c;
                        GetCursorPos(&c);
                        RECT r;
                        GetWindowRect(h, &r);
                        g_pill.grabOff = c.y - (r.top + r.bottom) / 2;
                        CloseMenu();
                    }
                    POINT c;
                    GetCursorPos(&c);
                    int wh = geo.work.bottom - geo.work.top;
                    g_pill.yFrac =
                        fminf(0.95f, fmaxf(0.05f, (float)(c.y - g_pill.grabOff -
                                                          geo.work.top) /
                                                      wh));
                    PillApply();
                } else if (g_pill.pressHit.k == H_ROW && !g_pill.dragRow &&
                           dy > Sc(4)) {
                    BeginRowDrag(g_pill.pressHit.idx,
                                 p.y - g_rows[g_pill.pressHit.idx].y);
                }
                return 0;
            }
            if (g_pill.expand < 0.5f) {
                if (g_pill.appear > 0.9f) {
                    WheelHook(true);
                    // Hover-to-expand only counts on the dedicated button; the dots below it stay free for the mouse wheel.
                    Hit ht = PillHit(p);
                    int hb = ht.k == H_EXPAND ? H_EXPAND : 0;
                    if (hb != g_pill.hoverBtn) {
                        g_pill.hoverBtn = hb;
                        PillInvalidate();
                    }
                    if (g_cfg.hoverExpand) {
                        if (ht.k == H_EXPAND) {
                            if (!g_pill.wantExpand && !g_pill.hoverTimer &&
                                GetTickCount() >= g_pill.suppressUntil) {
                                g_pill.hoverTimer = true;
                                SetTimer(h, 11, 180, nullptr);
                            }
                        } else if (g_pill.hoverTimer) {
                            KillTimer(h, 11);
                            g_pill.hoverTimer = false;
                        }
                    }
                }
            } else {
                Hit ht = PillHit(p);
                int hr = (ht.k == H_ROW || ht.k == H_PIN) ? ht.idx : -1,
                    hb = (ht.k == H_CHEV || ht.k == H_GEAR) ? ht.k : 0;
                bool hp = ht.k == H_PIN;
                if (hr != g_pill.hoverRow || hp != g_pill.hoverPin ||
                    hb != g_pill.hoverBtn) {
                    g_pill.hoverRow = hr;
                    g_pill.hoverPin = hp;
                    g_pill.hoverBtn = hb;
                    HideToast();
                    KillTimer(h, 12);
                    if (hr >= 0)
                        SetTimer(h, 12, 600, nullptr);
                    PillInvalidate();
                }
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_pill.tracking = false;
            g_pill.hoverRow = -1;
            g_pill.hoverPin = false;
            g_pill.hoverBtn = 0;
            g_pill.hoverPill = false;
            g_pill.hoverTimer = false;
            KillTimer(h, 11);
            KillTimer(h, 12);
            HideToast();
            if (!g_pill.pressed)
                WheelHook(false);
            PillInvalidate();
            return 0;
        case WM_LBUTTONDOWN: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            g_pill.menuWasOpen = IsMenuOpen();
            if (g_pill.menuWasOpen)
                CloseMenu();
            g_pill.pressed = true;
            g_pill.pressPt = p;
            g_pill.pressHit = PillHit(p);
            g_pill.lastInteract = GetTickCount();
            g_pill.dragPill = g_pill.dragRow = false;
            SetCapture(h);
            HideToast();
            if (g_pill.pressHit.k == H_ROW)
                SetTimer(h, 10, 170,
                         nullptr);  // press-and-hold also starts a drag
            return 0;
        }
        case WM_LBUTTONUP: {
            if (!g_pill.pressed)
                return 0;
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            bool dr = g_pill.dragRow, dp = g_pill.dragPill;
            Hit pr = g_pill.pressHit;
            g_pill.pressed = false;
            KillTimer(h, 10);
            ReleaseCapture();
            if (dr)
                CommitDrag();
            else if (dp) {
                g_pill.dragPill = false;
                SavePillY();
            } else {
                Hit now = PillHit(p);
                if (now.k == pr.k && now.idx == pr.idx)
                    ClickHit(now);
            }
            PillInvalidate();
            return 0;
        }
        case WM_CAPTURECHANGED:
            g_pill.pressed = false;
            g_pill.dragPill = false;
            if (g_pill.dragRow) {
                g_pill.dragRow = false;
                RefreshRows();
            }
            KillTimer(h, 10);
            return 0;
        case WM_RBUTTONUP: {
            POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            if (g_pill.expand > 0.9f && p.y < GeoNow().hdr && !IsMenuOpen())
                OpenMenu();
            return 0;
        }
        case WM_MOUSEWHEEL: {
            int d = GET_WHEEL_DELTA_WPARAM(w);
            Geo geo = GeoNow();
            if (g_pill.expand > 0.9f &&
                MaxScroll(geo) > 0) {  // long list: scroll it
                g_pill.scroll =
                    iclamp(g_pill.scroll - d * Sc(40) / 120, 0, MaxScroll(geo));
                for (int i = 0; i < (int)g_rows.size(); i++)
                    g_rows[i].y = TargetY(geo, i);
                g_pill.lastInteract = GetTickCount();
                PillInvalidate();
                UpdateThumbs();
            } else {  // short list / collapsed: cycle windows
                g_pill.suppressUntil = GetTickCount() + 1500;
                g_pill.lastInteract = GetTickCount();
                KillTimer(h, 11);
                g_pill.hoverTimer = false;
                CycleStep(d < 0 ? 1 : -1);
            }
            return 0;
        }
        case WM_WS_WHEEL:
            g_pill.suppressUntil = GetTickCount() + 1500;
            KillTimer(h, 11);
            g_pill.hoverTimer = false;
            CycleStep(w ? 1 : -1);
            return 0;
        case WM_TIMER:
            if (w == 10) {
                KillTimer(h, 10);
                if (g_pill.pressed && g_pill.pressHit.k == H_ROW &&
                    !g_pill.dragRow && g_pill.pressHit.idx < (int)g_rows.size())
                    BeginRowDrag(
                        g_pill.pressHit.idx,
                        g_pill.pressPt.y - g_rows[g_pill.pressHit.idx].y);
            } else if (w == 11) {
                KillTimer(h, 11);
                g_pill.hoverTimer = false;
                POINT c;
                GetCursorPos(&c);
                ScreenToClient(h, &c);
                if (PillHit(c).k == H_EXPAND &&
                    GetTickCount() >= g_pill.suppressUntil)
                    SetExpanded(true);
            } else if (w == 12) {
                KillTimer(h, 12);
                if (g_pill.hoverRow >= 0 &&
                    g_pill.hoverRow < (int)g_rows.size()) {
                    Win* ww = FindWin(g_rows[g_pill.hoverRow].h);
                    if (ww) {
                        Geo geo = GeoNow();
                        RECT rc = RowRectI(geo, g_pill.curW,
                                           g_rows[g_pill.hoverRow].y);
                        MapWindowPoints(h, nullptr, (POINT*)&rc, 2);
                        ShowToast(ww->title, nullptr, rc,
                                  g_cfg.sideRight ? 0 : 1, 0);
                    }
                }
            } else if (w == 13) {
                POINT c;
                GetCursorPos(&c);
                RECT r;
                GetWindowRect(h, &r);
                DWORD delay =
                    g_cfg.hoverExpand
                        ? 800
                        : (DWORD)g_cfg.collapseSec *
                              1000;  // hover mode collapses shortly after the cursor leaves
                if (g_cfg.autoCollapse && !g_pill.pressed && !g_pill.menuOpen &&
                    !PtInRect(&r, c) &&
                    GetTickCount() - g_pill.lastInteract > delay)
                    SetExpanded(false);
            }
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

// ===================================================================
// Hotkeys, cycling, event tracking, reconciliation
// ===================================================================
static bool SystemAppsLight() {
    DWORD v = 1, sz = sizeof v;
    RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz);
    return v != 0;
}
// Windows' own "transparency effects" switch and the energy saver turn glass off system-wide: show the solid look then.
static void RefreshSystemFlags() {
    DWORD on = 1, sz = sizeof on;
    RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &on, &sz);
    SYSTEM_POWER_STATUS sp{};
    bool saver = GetSystemPowerStatus(&sp) && sp.SystemStatusFlag == 1;
    bool changed = (on != 0) != g_transparencyOn || saver != g_energySaver;
    g_transparencyOn = on != 0;
    g_energySaver = saver;
    if (changed) {
        g_pill.dirty = g_menu.dirty = true;
        KickAnim();
    }
}
// A glass made as Windows starts or resumes may never get the blur: build them again.
static void GlassRenewAll() {
    GlassDestroy(g_pill.glass);
    GlassDestroy(g_menu.glass);
    GlassDestroy(g_toast.glass);
    g_pill.dirty = g_menu.dirty = true;
    KickAnim();
}
static DWORD OsBuild() {
    typedef LONG(WINAPI * Fn)(OSVERSIONINFOW*);
    Fn f = (Fn)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion");
    OSVERSIONINFOW v{};
    v.dwOSVersionInfoSize = sizeof v;
    return (f && f(&v) == 0) ? v.dwBuildNumber : 0;
}
static bool ParseHotkey(const std::wstring& s, UINT& mods, UINT& vk) {
    mods = 0;
    vk = 0;
    std::wstring tmp = s + L"+", tok;
    std::vector<std::wstring> t;
    for (wchar_t ch : tmp) {
        if (ch == L'+') {
            if (!tok.empty()) {
                t.push_back(Lower(tok));
                tok.clear();
            }
        } else if (ch != L' ')
            tok += ch;
    }
    for (auto& k : t) {
        if (k == L"ctrl" || k == L"control")
            mods |= MOD_CONTROL;
        else if (k == L"alt")
            mods |= MOD_ALT;
        else if (k == L"shift")
            mods |= MOD_SHIFT;
        else if (k == L"win")
            mods |= MOD_WIN;
        else if (k.size() == 1 && iswalnum(k[0]))
            vk = (UINT)towupper(k[0]);
        else if (k == L"up")
            vk = VK_UP;
        else if (k == L"down")
            vk = VK_DOWN;
        else if (k == L"left")
            vk = VK_LEFT;
        else if (k == L"right")
            vk = VK_RIGHT;
        else if (k == L"home")
            vk = VK_HOME;
        else if (k == L"end")
            vk = VK_END;
        else if (k == L"pageup")
            vk = VK_PRIOR;
        else if (k == L"pagedown")
            vk = VK_NEXT;
        else if (k == L"space")
            vk = VK_SPACE;
        else if (k == L"tab")
            vk = VK_TAB;
        else if (k.size() >= 2 && k[0] == L'f') {
            int n = _wtoi(k.c_str() + 1);
            if (n >= 1 && n <= 24)
                vk = VK_F1 + n - 1;
        }
    }
    return mods &&
           vk;  // a modifier is mandatory so a bare key is never hijacked
}
static void RegisterHotkeys() {
    for (int i = HK_PILL; i <= HK_PREV; i++)
        UnregisterHotKey(g_ctl, i);
    if (!g_cfg.enabled)
        return;
    for (int i = 0; i < 4; i++) {
        UINT mods, vk;
        if (g_cfg.hk[i].empty() || !ParseHotkey(g_cfg.hk[i], mods, vk))
            continue;
        if (!RegisterHotKey(g_ctl, HK_PILL + i, mods | MOD_NOREPEAT, vk))
            Wh_Log(L"WindowStack: hotkey %d is already in use", i);
    }
}

static std::vector<HWND> g_cycleList;
static int g_cycleIdx = 0;
static DWORD g_cycleTick = 0;
// A cycling "session" snapshots the order so Chrome -> VS Code -> Explorer -> Chrome works even though
// every selection is moved to the top of the real pinned order.
static void CycleStep(int dir) {
    std::vector<HWND> vis = VisiblePinned();
    if (vis.size() < 2)
        return;
    DWORD now = GetTickCount();
    if (g_cycleList.empty() || now - g_cycleTick > 2000) {
        g_cycleList = vis;
        g_cycleIdx = 0;
    }
    g_cycleList.erase(std::remove_if(g_cycleList.begin(), g_cycleList.end(),
                                     [&](HWND h) {
                                         return std::find(vis.begin(),
                                                          vis.end(),
                                                          h) == vis.end();
                                     }),
                      g_cycleList.end());  // skip stale handles
    if (g_cycleList.empty())
        return;
    int n = (int)g_cycleList.size();
    g_cycleIdx = iclamp(g_cycleIdx, 0, n - 1);
    HWND sel = nullptr;
    for (int k = 0; k < n && !sel; k++) {
        g_cycleIdx = (g_cycleIdx + dir + n) % n;
        HWND c = g_cycleList[g_cycleIdx];
        if (IsWindow(c) && (IsWindowVisible(c) || IsIconic(c)) && !IsCloaked(c))
            sel = c;
    }
    if (!sel)
        return;
    g_cycleTick = now;
    ActivateWindow(sel);
    MoveToFront(sel);
    ApplyZOrder();
    RefreshRows();
    Win* w = FindWin(sel);
    if (w) {
        RECT r;
        GetWindowRect(g_pill.hwnd, &r);
        ShowToast(w->appName, IconOf(w), r, g_cfg.sideRight ? 0 : 1, 1100);
    }
    PillInvalidate();
    KickAnim();
}

static HWND g_prevFg = nullptr;
static void OnForeground(HWND hwnd) {
    HWND root = GetAncestor(hwnd, GA_ROOT);
    if (!root)
        root = hwnd;
    ConsiderWindow(root, false);
    if (IsPinned(root)) {
        if (g_cfg.activateReorders) {
            MoveToFront(root);
            RefreshRows();
        } else
            ApplyZOrder();
    }
    if (Win* w = FindWin(root))
        UpdateOverlay(w);
    if (g_prevFg && g_prevFg != root)
        if (Win* p = FindWin(g_prevFg))
            UpdateOverlay(p);
    g_prevFg = root;
    UpdatePillMonitor(false);
    RaiseOwn();  // an activated topmost window would otherwise cover the pill
    PillInvalidate();
}
static void CALLBACK WinEventProc(HWINEVENTHOOK,
                                  DWORD ev,
                                  HWND hwnd,
                                  LONG idObj,
                                  LONG idChild,
                                  DWORD,
                                  DWORD) {
    if (!hwnd || idObj != OBJID_WINDOW || idChild != CHILDID_SELF ||
        !g_cfg.enabled)
        return;
    Win* w = FindWin(hwnd);
    switch (ev) {
        case EVENT_SYSTEM_FOREGROUND:
            OnForeground(hwnd);
            break;
        case EVENT_OBJECT_DESTROY:
            if (w)
                RemoveWin(hwnd);
            g_ignore.erase(hwnd);
            break;
        case EVENT_OBJECT_SHOW:
        case EVENT_OBJECT_UNCLOAKED:
            if (!w)
                ConsiderWindow(hwnd, false);
            else {
                UpdateOverlay(w);
                OnPinnedChanged();
                if (w->pinned)
                    KeepOwnOnTop();
            }
            break;
        case EVENT_OBJECT_HIDE:
        case EVENT_OBJECT_CLOAKED:
            if (w) {
                UpdateOverlay(w);
                OnPinnedChanged();
            }
            break;
        case EVENT_OBJECT_LOCATIONCHANGE:
            if (w) {
                UpdateOverlay(w);
                CaptureGeometry(w);
                if (w->pinned)
                    KeepOwnOnTop();
            }
            break;
        case EVENT_SYSTEM_MOVESIZEEND:
            if (w) {
                CaptureGeometry(w);
                UpdateOverlay(w);
            }
            break;
        case EVENT_SYSTEM_MINIMIZESTART:
        case EVENT_SYSTEM_MINIMIZEEND:
            if (w) {
                UpdateOverlay(w);
                OnPinnedChanged();
                if (w->pinned)
                    KeepOwnOnTop();
            } else
                ConsiderWindow(hwnd, false);
            break;
        case EVENT_OBJECT_NAMECHANGE:
            if (w) {
                w->title = TitleOf(hwnd);
                if (w->exe.find(L"ApplicationFrameHost") != std::wstring::npos)
                    w->appName = w->title;
                CaptureGeometry(w);
                PillInvalidate();
            } else
                ConsiderWindow(hwnd, false);
            break;
    }
}
static HWINEVENTHOOK g_hooks[6];
static void InstallHooks() {
    const DWORD r[6][2] = {
        {EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND},
        {EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND},
        {EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND},
        {EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE},
        {EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_NAMECHANGE},
        {EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED}};
    for (int i = 0; i < 6; i++)
        g_hooks[i] = SetWinEventHook(r[i][0], r[i][1], nullptr, WinEventProc, 0,
                                     0, WINEVENT_OUTOFCONTEXT);
}
static BOOL CALLBACK EnumProc(HWND h, LPARAM lp) {
    if (IsWindowVisible(h))
        ConsiderWindow(h, lp != 0);
    return TRUE;
}

// Low-frequency safety net behind the event hooks (missed events, apps changing their own topmost state).
static void Reconcile() {
    DWORD now = GetTickCount();
    if (g_cfg.enabled) {
        std::vector<HWND> dead;
        for (auto& p : g_wins)
            if (!IsWindow(p.first))
                dead.push_back(p.first);
        for (HWND h : dead)
            RemoveWin(h);
        EnumWindows(
            EnumProc,
            1);  // windows found this way are never repositioned (they already existed)
        bool re = false;
        for (HWND h : g_pinned)
            if (IsWindow(h) && !IsIconic(h) &&
                !(GetWindowLongW(h, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
                SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0,
                             SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                re = true;
            }
        if (re)
            ApplyZOrder();
        UpdateAllOverlays();
        HWND fg = GetForegroundWindow();
        bool fs = false;
        if (fg && fg != g_pill.hwnd && !Blacklisted(ClsOf(fg)))
            fs = IsFullscreenWin(fg) &&
                 MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST) ==
                     PillMonitor();  // only on the pill's own monitor
        if (fs != g_fsSuppress) {
            g_fsSuppress = fs;
            UpdatePillTarget();
        }
        if (g_cfg.thumbMode && g_cfg.thumbs == 1 && g_pill.expand > 0.9f) {
            for (auto& r : g_rows)
                if (Win* w = FindWin(r.h))
                    if (now - w->snapTick > 4000)
                        CaptureSnap(w);
            PillInvalidate();
        }
    }
    for (auto it = g_ignore.begin(); it != g_ignore.end();)
        it = (now - it->second > 60000) ? g_ignore.erase(it) : std::next(it);
    if (g_storeDirty && now - g_storeDirtyTick > 3000)
        SaveStore(false);  // debounced, atomic
}
static void ApplySettings() {
    g_sysLight = SystemAppsLight();
    RefreshSystemFlags();
    BOOL ca = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &ca, 0);
    g_reducedMotion = !ca;
    RegisterHotkeys();
    ApplyPillAccent();
    UpdatePillMonitor(true);
    if (!g_cfg.enabled) {
        for (HWND h : g_pinned) {
            SetWindowPos(h, HWND_NOTOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            if (Win* w = FindWin(h))
                w->pinned = false;
        }
        g_pinned.clear();
        WheelHook(false);
    } else {
        EnumWindows(EnumProc, 1);
        if (g_cfg.restorePin) {
            std::vector<std::pair<int, HWND>> want;
            for (auto& p : g_wins)
                if (p.second->processed && p.second->rec >= 0 &&
                    g_recs[p.second->rec].pinned && !p.second->pinned)
                    want.push_back({g_recs[p.second->rec].order, p.first});
            std::sort(want.begin(), want.end());
            for (auto& q : want)
                PinWindow(q.second, true, true);
        }
    }
    for (auto& p : g_wins)
        UpdateOverlay(p.second);
    ThumbDropAll();
    RefreshRows();
    UpdatePillTarget();
    PillApply();
    PillInvalidate();
    KickAnim();
}

static LRESULT CALLBACK CtlProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_TIMER:
            if (w == T_RECONCILE)
                Reconcile();
            else if (w == T_ANIM) {
                if (!AnimTick())
                    KillTimer(h, T_ANIM);
            } else if (w == T_PENDING)
                ProcessPending();
            else if (w == T_ZCHECK) {
                UpdatePillMonitor(false);
                KeepOwnOnTop();
            }
            return 0;
        case WM_HOTKEY:
            if (w == HK_PILL) {
                g_pillToggled = !g_pillToggled;
                UpdatePillTarget();
            } else if (w == HK_PIN) {
                HWND fg = GetForegroundWindow(),
                     root = fg ? GetAncestor(fg, GA_ROOT) : nullptr;
                if (!root || Blacklisted(ClsOf(root)))
                    ToastAtCursor(L"No window to pin");
                else
                    PinWindow(root, !IsPinned(root), false);
            } else if (w == HK_NEXT)
                CycleStep(1);
            else if (w == HK_PREV)
                CycleStep(-1);
            return 0;
        case WM_SETTINGCHANGE:
            g_sysLight = SystemAppsLight();
            {
                BOOL ca = TRUE;
                SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &ca, 0);
                g_reducedMotion = !ca;
            }
            RefreshSystemFlags();
            ApplyPillAccent();
            UpdateAllOverlays();
            PillInvalidate();
            return 0;
        case WM_DISPLAYCHANGE:
            g_noCaptureUntil =
                GetTickCount() +
                6000;  // windows are being shuffled by Windows: do not overwrite saved spots
            RefreshMonitors();
            g_pillMon = nullptr;
            UpdatePillMonitor(true);
            ThumbDropAll();
            GlassRenewAll();
            PillApply();
            KickAnim();
            return 0;
        case WM_POWERBROADCAST:
            if (w == PBT_APMPOWERSTATUSCHANGE)
                RefreshSystemFlags();
            if (w == PBT_APMSUSPEND || w == PBT_APMRESUMEAUTOMATIC ||
                w == PBT_APMRESUMESUSPEND) {
                g_noCaptureUntil = GetTickCount() + 6000;
                ThumbDropAll();
                RefreshMonitors();
                GlassRenewAll();
            }
            return TRUE;
        case WM_WS_RELOAD:
            LoadSettings(true);
            ApplySettings();
            return 0;
        case WM_WS_QUIT:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(h, m, w, l);
}

static void Shutdown() {
    KillTimer(g_ctl, T_RECONCILE);
    KillTimer(g_ctl, T_ANIM);
    KillTimer(g_ctl, T_PENDING);
    KillTimer(g_ctl, T_ZCHECK);
    WheelHook(false);
    MenuHook(false);
    for (int i = 0; i < 6; i++)
        if (g_hooks[i])
            UnhookWinEvent(g_hooks[i]);
    for (int i = HK_PILL; i <= HK_PREV; i++)
        UnregisterHotKey(g_ctl, i);
    for (auto& p : g_wins)
        CaptureGeometry(p.second);
    SaveStore(
        true);  // pinned flags + order stay saved so a reload restores them
    ThumbDropAll();
    for (HWND h : g_pinned)
        if (IsWindow(h))
            SetWindowPos(h, HWND_NOTOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    for (auto& p : g_wins) {
        if (p.second->ov)
            DestroyWindow(p.second->ov);
        delete p.second->icon;
        delete p.second->snap;
        delete p.second;
    }
    g_wins.clear();
    g_pinned.clear();
    g_rows.clear();
    GlassDestroy(g_pill.glass);
    GlassDestroy(g_menu.glass);
    GlassDestroy(g_toast.glass);
    if (g_pill.hwnd)
        DestroyWindow(g_pill.hwnd);
    if (g_toast.hwnd)
        DestroyWindow(g_toast.hwnd);
    if (g_menu.hwnd)
        DestroyWindow(g_menu.hwnd);
    DestroyWindow(g_ctl);
    g_pill.cv.Free();
    g_toast.cv.Free();
    g_menu.cv.Free();
    g_menu.hwnd = nullptr;
    GlassRelease();
    if (g_frameTimer) {
        CloseHandle(g_frameTimer);
        g_frameTimer = nullptr;
    }
    g_animOn = false;
    delete g_toast.icon;
    g_toast.icon = nullptr;
    g_pill.hwnd = g_toast.hwnd = g_ctl = nullptr;
    UnregisterClassW(L"WindowStackCtl", g_inst);
    UnregisterClassW(L"WindowStackPill", g_inst);
    UnregisterClassW(L"WindowStackToast", g_inst);
    UnregisterClassW(L"WindowStackMenu", g_inst);
    UnregisterClassW(L"WindowStackGlass", g_inst);
    UnregisterClassW(L"WindowStackThumb", g_inst);
    UnregisterClassW(L"WindowStackPin", g_inst);
    delete g_ffText;
    delete g_ffIcon;
    g_ffText = g_ffIcon = nullptr;
    gp::GdiplusShutdown(g_gdipToken);
}
static DWORD WINAPI UiThread(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    gp::GdiplusStartupInput in;
    gp::GdiplusStartup(&g_gdipToken, &in, nullptr);
    g_ffText = new gp::FontFamily(L"Segoe UI Variable Text");
    if (!g_ffText->IsAvailable()) {
        delete g_ffText;
        g_ffText = new gp::FontFamily(L"Segoe UI");
    }
    g_ffIcon = new gp::FontFamily(L"Segoe Fluent Icons");
    if (!g_ffIcon->IsAvailable()) {
        delete g_ffIcon;
        g_ffIcon = new gp::FontFamily(L"Segoe MDL2 Assets");
    }
    g_blurSupported = OsBuild() >= 17134;
    g_frameTimer = CreateWaitableTimerExW(nullptr, nullptr,
                                          CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                          TIMER_MODIFY_STATE | SYNCHRONIZE);
    g_inst = GetModuleHandleW(nullptr);
    struct {
        const wchar_t* n;
        WNDPROC p;
    } cls[7] = {
        {L"WindowStackCtl", CtlProc},     {L"WindowStackPill", PillProc},
        {L"WindowStackToast", ToastProc}, {L"WindowStackPin", OvProc},
        {L"WindowStackMenu", MenuProc},   {L"WindowStackGlass", GlassProc},
        {L"WindowStackThumb", ThumbProc}};
    for (auto& c : cls) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof wc;
        wc.lpfnWndProc = c.p;
        wc.hInstance = g_inst;
        wc.lpszClassName = c.n;
        RegisterClassExW(&wc);
    }
    g_ctl = CreateWindowExW(WS_EX_TOOLWINDOW, L"WindowStackCtl", L"", WS_POPUP,
                            0, 0, 0, 0, nullptr, nullptr, g_inst, nullptr);
    const DWORD ex = WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST |
                     WS_EX_LAYERED;  // content windows: per-pixel alpha
    g_pill.hwnd = CreateWindowExW(ex, L"WindowStackPill", L"", WS_POPUP, 0, 0,
                                  1, 1, nullptr, nullptr, g_inst, nullptr);
    g_toast.hwnd = CreateWindowExW(ex | WS_EX_TRANSPARENT, L"WindowStackToast",
                                   L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
                                   g_inst, nullptr);
    g_menu.hwnd = CreateWindowExW(ex, L"WindowStackMenu", L"", WS_POPUP, 0, 0,
                                  1, 1, nullptr, nullptr, g_inst, nullptr);
    if (g_menu.hwnd)
        NoTransitions(g_menu.hwnd);
    if (g_pill.hwnd)
        NoTransitions(g_pill.hwnd);
    if (g_toast.hwnd)
        NoTransitions(g_toast.hwnd);
    LoadStore();
    LoadSettings(false);
    RefreshMonitors();
    UpdateScale();
    InstallHooks();
    SetTimer(g_ctl, T_RECONCILE, 1000, nullptr);
    SetTimer(g_ctl, T_ZCHECK, 250, nullptr);
    ApplySettings();
    SetEvent(g_ready);
    // Message loop that also wakes on the frame timer, so animation frames land on the monitor's refresh interval.
    for (bool quit = false; !quit;) {
        HANDLE hs[1] = {g_frameTimer};
        DWORD n = g_frameTimer ? 1 : 0;
        DWORD r = MsgWaitForMultipleObjectsEx(n, n ? hs : nullptr, INFINITE,
                                              QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (n && r == WAIT_OBJECT_0 && g_animOn) {
            if (AnimTick())
                ArmFrame();
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    Shutdown();
    return 0;
}

// ===================================================================
// Windhawk entry points
// ===================================================================
BOOL Wh_ModInit() {
    // Explorer may run several processes; only the first one hosts WindowStack (one pill, one set of hooks).
    g_mutex = CreateMutexW(nullptr, FALSE, L"Local\\WindowStack.Instance");
    if (!g_mutex)
        return FALSE;
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(g_mutex);
        g_mutex = nullptr;
        return FALSE;
    }
    g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, UiThread, nullptr, 0, &g_threadId);
    if (!g_thread) {
        CloseHandle(g_mutex);
        g_mutex = nullptr;
        return FALSE;
    }
    return TRUE;
}
void Wh_ModSettingsChanged() {
    if (g_ctl)
        PostMessageW(g_ctl, WM_WS_RELOAD, 0, 0);
}
void Wh_ModUninit() {
    if (g_thread) {
        WaitForSingleObject(g_ready, 4000);
        if (g_ctl)
            PostMessageW(g_ctl, WM_WS_QUIT, 0, 0);
        else
            PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, 10000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_ready) {
        CloseHandle(g_ready);
        g_ready = nullptr;
    }
    if (g_mutex) {
        CloseHandle(g_mutex);
        g_mutex = nullptr;
    }
}