// ==WindhawkMod==
// @id              desktop-icon-layout
// @name            Desktop icon layout keeper
// @description     Saves your desktop icon arrangement whenever you change it, and puts it back after a display switch or Explorer restart.
// @version         1.0
// @author          tojala1998
// @github          https://github.com/tojala1998
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lshlwapi -lcomctl32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop icon layout keeper

* Move, add or delete desktop icons and, a couple of seconds later, that arrangement is saved.
* When the display setup changes (another screen, resolution, scaling) or Explorer restarts,
  the saved arrangement is put back.

The layout is stored as grid cells anchored to the nearest edge (left columns count from the
primary screen's left edge, icons on the right from the rightmost screen's right edge, a group
sitting at the bottom from the bottom), so it fits other screens and multi-monitor setups. Only
icons in an unbroken run up from the bottom row count as a bottom group; an icon dropped anywhere
else lines up with the rows counted from the top.

**Exact edges** (on by default): Windows' grid starts at the left edge, so the right-hand column
usually ends up further from the right edge than the left column is from the left. With this on,
the mod turns off "Align icons to grid" and places icons itself: right-hand icons sit exactly as
far from the right edge as left-hand ones do from the left, and icons kept at the bottom end
(bottom of their name) exactly as far from the bottom edge as the top icons start (top of their
picture) from the top. An icon you drag lands in the nearest
slot about 2 seconds after you drop it. Turn the setting off to go back to Windows' own grid
(the mod then turns "Align icons to grid" back on).

**Gap from screen edges** (16 by default): with Exact edges on, what you see keeps this distance
from each screen edge: the picture at the left, right and top, the bottom of the name at the
bottom. It's in pixels at 100% scaling and grows with the display's scaling (16 = 20 px at 125%),
so it looks the same on every screen. -1 keeps Windows' own margin.

**Only your changes are saved:** icons you drag (they stay selected after the drop), and icons
that are added, removed or renamed. When Windows moves icons by itself (a refresh bringing back
its own old positions, a scaling or taskbar change), the mod puts them back; if Windows keeps
moving them, it leaves them be without overwriting your saved layout. Windows' "Sort by" and
"Auto arrange" count as Windows moving them, so arrange icons by dragging.

**Row height** (with Exact edges on): the distance between rows, in pixels at 100% scaling and
growing with the scaling. Windows' own rows get noticeably roomier at high scaling (about 114 px
per 100% at 200%, against 100 at 125%), so a fixed value keeps every screen alike. Rows never
get shorter than the tallest icon with its name. -1 keeps Windows' row spacing.

Files, in `%LOCALAPPDATA%\DesktopIconLayout` unless you pick another folder in the settings:
`layout.txt`, `grids.txt` (measured grid per display setup) and `history\` (the previous 30 layouts).

Other programs can ask for a save or restore by sending the registered window messages
`DesktopIconLayout.Save` / `DesktopIconLayout.Restore` to the desktop's SysListView32 window.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- folder: "%LOCALAPPDATA%\\DesktopIconLayout"
  $name: Layout folder
  $description: Where layout.txt, grids.txt and history are kept. Environment variables such as %LOCALAPPDATA% work.
- exactEdges: true
  $name: Exact edges
  $description: Place right-hand icons exactly as far from the right edge as left-hand ones are from the left, and bottom icons as far from the bottom as top icons are from the top. Turns off Windows' "Align icons to grid"; the mod snaps dropped icons itself.
- edgeGapPicture: 16
  $name: Gap from screen edges
  $description: With Exact edges on, how far icons sit from every screen edge, measured to the picture (left, right, top) and to the bottom of the name (bottom). In pixels at 100% scaling; it grows with the display's scaling so every screen looks alike. -1 keeps Windows' own margin.
- rowHeight: -1
  $name: Row height
  $description: With Exact edges on, the distance from one row of icons to the next, in pixels at 100% scaling; it grows with the display's scaling, so rows look the same at every scaling (Windows' own rows get roomier at high scaling). Rows never get shorter than the tallest icon with its name. -1 keeps Windows' row spacing; 100 matches Windows at 125%.
*/
// ==/WindhawkModSettings==

// How it works: all work happens on the desktop window's own thread (via a window subclass and a
// timer), talking to the desktop through its documented IFolderView interface. No hooks into
// internal Windows code, so Windows updates shouldn't break it.

#include <windows.h>
#include <shlobj.h>
#include <exdisp.h>
#include <shlwapi.h>
#include <commctrl.h>

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cwchar>
#include <map>
#include <set>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include <windhawk_utils.h>

void StartFinder();

namespace {

// ---------------------------------------------------------------- constants

const CLSID kClsidShellWindows = {0x9BA05972, 0xF6A8, 0x11CF, {0xA4, 0x42, 0x00, 0xA0, 0xC9, 0x0A, 0x8F, 0x39}};
const IID kIidShellWindows = {0x85CB6900, 0x4D95, 0x11CF, {0x96, 0x0C, 0x00, 0x80, 0xC7, 0xF4, 0xEE, 0x85}};
const IID kIidServiceProvider = {0x6D5140C1, 0x7436, 0x11CE, {0x80, 0x34, 0x00, 0xAA, 0x00, 0x60, 0x09, 0xFA}};
const GUID kSidTopLevelBrowser = {0x4C96BE40, 0x915C, 0x11CF, {0x99, 0xD3, 0x00, 0xAA, 0x00, 0x4A, 0xE8, 0x37}};
const IID kIidShellBrowser = {0x000214E2, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
const IID kIidFolderView = {0xCDE725B0, 0xCCC9, 0x4519, {0x91, 0x7E, 0x32, 0x5D, 0x72, 0xFA, 0xB4, 0xCE}};
const IID kIidShellFolder = {0x000214E6, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
const IID kIidFolderView2 = {0x1AF3A467, 0x214F, 0x4298, {0x90, 0x8E, 0x06, 0xB0, 0x3E, 0x0B, 0x39, 0xF9}};

constexpr UINT_PTR kTimerId = 0x5A170001;
constexpr UINT kTickMs = 1000;            // in-process check; costs microseconds
constexpr ULONGLONG kRestoreDelayMs = 2000;  // after a display change, let Windows finish its own shuffle
// After a restore, undo any late moves by Windows. Plugging in a TV or monitor can set off display
// changes for well over 20 s, and a late shuffle must not be saved as the layout.
constexpr ULONGLONG kSettleMs = 60000;
constexpr ULONGLONG kSettleExtendMs = 15000;  // each late move Windows makes keeps the guard up this much longer
constexpr ULONGLONG kSaveDelayMs = 2000;     // a change must hold still this long before it's saved
constexpr int kHistoryKeep = 30;
constexpr int kMeasureRetries = 10;          // a scaling change can take Windows a while to finish
constexpr ULONGLONG kMeasureRetryMs = 3000;
constexpr int kPutBackTries = 3;             // Windows keeps moving an icon back: stop fighting it
constexpr ULONGLONG kTouchWindowMs = 10000;  // a change seen this soon after you let go of the mouse is yours

UINT g_msgStart, g_msgStop, g_msgSave, g_msgRestore, g_msgSettings;
bool g_exact = true;       // "Exact edges": mirror right-hand icons from the right edge, no Windows grid
int g_edgeGap = 16;        // px at 100% scaling from every screen edge to what you see; -1 = Windows' margin
int g_rowHeight = -1;      // px at 100% scaling from row to row; -1 = Windows' rows

// ---------------------------------------------------------------- state (desktop thread only)

HWND g_lv;                 // desktop SysListView32
IFolderView* g_view;
IShellFolder* g_folder;
bool g_inTick, g_started;
std::wstring g_lastSig, g_lastModeSig, g_lastSnap, g_pendingSnap;
ULONGLONG g_pendingSince, g_restoreAt, g_settleUntil;
bool g_measureFailed;      // the last GetGrid couldn't measure this display's grid
int g_measureRetries;
ULONGLONG g_touchedAt;     // last click or key press on the desktop (kept fresh while a drag lasts)
std::wstring g_lastIds;    // which icons were on the desktop at g_lastSnap
std::map<std::wstring, POINT> g_lastPos;  // where each icon was at g_lastSnap (lower-cased id)
std::set<std::wstring> g_pendingSel;      // icons seen selected since the last save or put-back (lower-cased ids)
int g_putBacks;            // put-backs in a row that Windows undid

std::wstring g_dir;        // layout folder (set from settings)
HANDLE g_finderThread, g_stopEvent;

struct Icon {
    std::wstring id, name;
    int x, y;
    bool selected = false;  // icons you drag stay selected after the drop
};
struct Grid {             // cell size, and the icon's margin inside its cell
    int mx, my, dx, dy;
};
struct Area {             // one screen's grid: cell (c, r) holds an icon at (ox + c*dx, oy + r*dy)
    int ox, oy, cols, rows;
    int oyB;              // the same rows anchored to the bottom edge (for icons kept at the bottom)
};
struct Entry {           // one saved icon
    wchar_t h, v;        // 'L'/'R', 'T'/'B'
    int col, row;
    std::wstring id, name;
};

// ---------------------------------------------------------------- small helpers

std::wstring Lower(std::wstring s) {
    if (!s.empty()) CharLowerBuffW(s.data(), (DWORD)s.size());
    return s;
}

std::vector<std::wstring> Split(const std::wstring& s, wchar_t sep) {
    std::vector<std::wstring> out;
    size_t start = 0;
    for (;;) {
        size_t p = s.find(sep, start);
        out.push_back(s.substr(start, p == std::wstring::npos ? std::wstring::npos : p - start));
        if (p == std::wstring::npos) break;
        start = p + 1;
    }
    return out;
}

std::wstring Path(const wchar_t* name) { return g_dir + L"\\" + name; }

bool ReadLines(const std::wstring& path, std::vector<std::wstring>& lines) {
    lines.clear();
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    GetFileSizeEx(h, &size);
    std::string data((size_t)std::min<LONGLONG>(size.QuadPart, 4 << 20), '\0');
    DWORD read = 0;
    BOOL ok = ReadFile(h, data.data(), (DWORD)data.size(), &read, nullptr);
    CloseHandle(h);
    if (!ok) return false;
    data.resize(read);
    size_t skip = (data.size() >= 3 && (unsigned char)data[0] == 0xEF && (unsigned char)data[1] == 0xBB &&
                   (unsigned char)data[2] == 0xBF) ? 3 : 0;
    int n = MultiByteToWideChar(CP_UTF8, 0, data.data() + skip, (int)(data.size() - skip), nullptr, 0);
    std::wstring text(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, data.data() + skip, (int)(data.size() - skip), text.data(), n);
    for (auto& line : Split(text, L'\n')) {
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        if (!line.empty()) lines.push_back(line);
    }
    return true;
}

bool WriteText(const std::wstring& path, const std::wstring& text) {
    int n = WideCharToMultiByte(CP_UTF8, 0, text.data(), (int)text.size(), nullptr, 0, nullptr, nullptr);
    std::string data(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), (int)text.size(), data.data(), n, nullptr, nullptr);
    std::wstring tmp = path + L".tmp";
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    BOOL ok = WriteFile(h, data.data(), (DWORD)data.size(), &written, nullptr);
    CloseHandle(h);
    if (!ok || written != data.size()) { DeleteFileW(tmp.c_str()); return false; }
    return MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING) != FALSE;
}

std::wstring Timestamp(bool forFile) {
    SYSTEMTIME t;
    GetLocalTime(&t);
    wchar_t b[32];
    if (forFile)
        _snwprintf(b, 32, L"%04u%02u%02u-%02u%02u%02u", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond);
    else
        _snwprintf(b, 32, L"%04u-%02u-%02u %02u:%02u:%02u", t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond);
    b[31] = 0;
    return b;
}

void LoadSettings() {
    PCWSTR raw = Wh_GetStringSetting(L"folder");
    wchar_t expanded[MAX_PATH * 2] = {};
    ExpandEnvironmentStringsW(raw && *raw ? raw : L"%LOCALAPPDATA%\\DesktopIconLayout", expanded, ARRAYSIZE(expanded));
    if (raw) Wh_FreeStringSetting(raw);
    g_dir = expanded;
    while (!g_dir.empty() && (g_dir.back() == L'\\' || g_dir.back() == L'/')) g_dir.pop_back();
    CreateDirectoryW(g_dir.c_str(), nullptr);
    g_exact = Wh_GetIntSetting(L"exactEdges") != 0;
    g_edgeGap = std::clamp(Wh_GetIntSetting(L"edgeGapPicture"), -1, 500);
    g_rowHeight = std::clamp(Wh_GetIntSetting(L"rowHeight"), -1, 1000);
}

// ---------------------------------------------------------------- the desktop view

void Disconnect() {
    if (g_folder) { g_folder->Release(); g_folder = nullptr; }
    if (g_view) { g_view->Release(); g_view = nullptr; }
}

bool Connect() {
    if (g_view) return true;
    IShellWindows* sw = nullptr;
    if (FAILED(CoCreateInstance(kClsidShellWindows, nullptr, CLSCTX_ALL, kIidShellWindows, (void**)&sw)) || !sw)
        return false;
    VARIANT loc, root;
    VariantInit(&loc);
    VariantInit(&root);
    loc.vt = VT_I4;
    loc.lVal = CSIDL_DESKTOP;
    LONG hwnd = 0;
    IDispatch* disp = nullptr;
    HRESULT hr = sw->FindWindowSW(&loc, &root, SWC_DESKTOP, &hwnd, SWFO_NEEDDISPATCH, &disp);
    sw->Release();
    if (hr != S_OK || !disp) return false;
    IServiceProvider* sp = nullptr;
    hr = disp->QueryInterface(kIidServiceProvider, (void**)&sp);
    disp->Release();
    if (FAILED(hr) || !sp) return false;
    IShellBrowser* sb = nullptr;
    hr = sp->QueryService(kSidTopLevelBrowser, kIidShellBrowser, (void**)&sb);
    sp->Release();
    if (FAILED(hr) || !sb) return false;
    IShellView* sv = nullptr;
    hr = sb->QueryActiveShellView(&sv);
    sb->Release();
    if (FAILED(hr) || !sv) return false;
    IFolderView* fv = nullptr;
    hr = sv->QueryInterface(kIidFolderView, (void**)&fv);
    sv->Release();
    if (FAILED(hr) || !fv) return false;
    IShellFolder* f = nullptr;
    if (FAILED(fv->GetFolder(kIidShellFolder, (void**)&f)) || !f) { fv->Release(); return false; }
    g_view = fv;
    g_folder = f;
    return true;
}

std::wstring NameOf(PCUITEMID_CHILD pidl, SHGDNF flags) {
    STRRET sr{};
    if (FAILED(g_folder->GetDisplayNameOf(pidl, flags, &sr))) return L"";
    wchar_t buf[2048];
    if (FAILED(StrRetToBufW(&sr, pidl, buf, ARRAYSIZE(buf)))) return L"";
    return buf;
}

bool GetIcons(std::vector<Icon>& out) {
    out.clear();
    if (!Connect()) return false;
    int n = 0;
    if (FAILED(g_view->ItemCount(SVGIO_ALLVIEW, &n))) { Disconnect(); return false; }
    // Which icons are selected: the view's own list of selected items, and the desktop list
    // control's item state (asking for each item's selection state doesn't work on the desktop).
    std::set<int> selected;
    IFolderView2* fv2 = nullptr;
    if (SUCCEEDED(g_view->QueryInterface(kIidFolderView2, (void**)&fv2)) && fv2) {
        for (int idx = -1, start = 0; start < n && fv2->GetSelectedItem(start, &idx) == S_OK && idx >= start; start = idx + 1)
            selected.insert(idx);
        fv2->Release();
    }
    if (g_lv && (int)SendMessageW(g_lv, LVM_GETITEMCOUNT, 0, 0) == n) {
        for (int i = 0; i < n; i++)
            if (SendMessageW(g_lv, LVM_GETITEMSTATE, i, LVIS_SELECTED) & LVIS_SELECTED) selected.insert(i);
    }
    for (int i = 0; i < n; i++) {
        PITEMID_CHILD pidl = nullptr;
        if (FAILED(g_view->Item(i, &pidl)) || !pidl) continue;
        POINT pt{};
        g_view->GetItemPosition(pidl, &pt);
        Icon ic{NameOf(pidl, SHGDN_FORPARSING), NameOf(pidl, SHGDN_INFOLDER), (int)pt.x, (int)pt.y};
        ic.selected = selected.count(i) != 0;
        CoTaskMemFree(pidl);
        if (!ic.id.empty()) out.push_back(std::move(ic));
    }
    return true;
}

// Moves icons (keyed by lower-cased parsing name) to view coordinates. Returns how many moved.
int MoveIcons(const std::map<std::wstring, POINT>& want) {
    if (want.empty() || !Connect()) return 0;
    int n = 0, moved = 0;
    if (FAILED(g_view->ItemCount(SVGIO_ALLVIEW, &n))) return 0;
    for (int i = 0; i < n; i++) {
        PITEMID_CHILD pidl = nullptr;
        if (FAILED(g_view->Item(i, &pidl)) || !pidl) continue;
        auto it = want.find(Lower(NameOf(pidl, SHGDN_FORPARSING)));
        if (it != want.end()) {
            PCUITEMID_CHILD items[1] = {pidl};
            POINT pt = it->second;
            if (SUCCEEDED(g_view->SelectAndPositionItems(1, items, &pt, SVSI_POSITIONITEM))) moved++;
        }
        CoTaskMemFree(pidl);
    }
    return moved;
}

// Turns the desktop's "Align icons to grid" on or off (as its View menu does). Returns the old state.
bool SetSnapToGrid(bool on) {
    bool was = true;
    if (!Connect()) return was;
    IFolderView2* fv2 = nullptr;
    if (SUCCEEDED(g_view->QueryInterface(kIidFolderView2, (void**)&fv2)) && fv2) {
        DWORD flags = 0;
        if (SUCCEEDED(fv2->GetCurrentFolderFlags(&flags))) {
            was = (flags & FWF_SNAPTOGRID) != 0;
            if (was != on) fv2->SetCurrentFolderFlags(FWF_SNAPTOGRID, on ? FWF_SNAPTOGRID : 0);
        }
        fv2->Release();
    }
    return was;
}

const Icon* FindIcon(const std::vector<Icon>& icons, const std::wstring& id) {
    for (auto& ic : icons)
        if (CompareStringOrdinal(ic.id.c_str(), -1, id.c_str(), -1, TRUE) == CSTR_EQUAL) return &ic;
    return nullptr;
}

std::wstring Snapshot(const std::vector<Icon>& icons) {
    std::vector<std::wstring> parts;
    for (auto& ic : icons) parts.push_back(ic.id + L"|" + std::to_wstring(ic.x) + L"|" + std::to_wstring(ic.y));
    std::sort(parts.begin(), parts.end());
    std::wstring s;
    for (auto& p : parts) s += p + L"\n";
    return s;
}

void SetBasePositions(const std::vector<Icon>& icons) {
    g_lastPos.clear();
    for (auto& ic : icons) g_lastPos[Lower(ic.id)] = POINT{ic.x, ic.y};
}

std::wstring IdSet(const std::vector<Icon>& icons) {
    std::vector<std::wstring> ids;
    for (auto& ic : icons) ids.push_back(Lower(ic.id));
    std::sort(ids.begin(), ids.end());
    std::wstring s;
    for (auto& id : ids) s += id + L"\n";
    return s;
}

// Every screen's work area (minus taskbar) in the desktop view's coordinates. Icons on the left
// side count from the primary screen's left edge, icons on the right from the rightmost screen's.
struct Monitors {
    RECT primary{}, right{};
    std::vector<RECT> all;
};

BOOL CALLBACK CollectMonitorProc(HMONITOR mon, HDC, LPRECT, LPARAM param) {
    MONITORINFO mi{sizeof(mi)};
    if (GetMonitorInfoW(mon, &mi))
        ((std::vector<std::pair<RECT, bool>>*)param)->push_back({mi.rcWork, (mi.dwFlags & MONITORINFOF_PRIMARY) != 0});
    return TRUE;
}

Monitors GetMonitors() {
    std::vector<std::pair<RECT, bool>> list;
    EnumDisplayMonitors(nullptr, nullptr, CollectMonitorProc, (LPARAM)&list);
    RECT lv{};
    GetWindowRect(g_lv, &lv);
    Monitors m;
    bool havePrimary = false;
    for (auto& [work, isPrimary] : list) {
        RECT r = work;
        OffsetRect(&r, -lv.left, -lv.top);
        if (m.all.empty() || r.right > m.right.right || (r.right == m.right.right && r.top < m.right.top)) m.right = r;
        if (isPrimary) { m.primary = r; havePrimary = true; }
        m.all.push_back(r);
    }
    if (!havePrimary) m.primary = m.right;
    return m;
}

// The desktop's scaling in DPI. Read from the screen: after a live scaling change the desktop window
// can keep reporting its old DPI (225% while the screen is at 200%) until Explorer restarts.
UINT DesktopDpi() {
    using GetDpiForMonitorFn = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static GetDpiForMonitorFn fn = [] {
        HMODULE m = LoadLibraryW(L"shcore.dll");
        return m ? (GetDpiForMonitorFn)(void*)GetProcAddress(m, "GetDpiForMonitor") : nullptr;
    }();
    UINT x = 0, y = 0;
    HMONITOR mon = MonitorFromWindow(g_lv, MONITOR_DEFAULTTOPRIMARY);
    if (fn && mon && SUCCEEDED(fn(mon, 0 /* MDT_EFFECTIVE_DPI */, &x, &y)) && x) return x;
    UINT d = g_lv ? GetDpiForWindow(g_lv) : 0;
    return d ? d : 96;
}

// Windows' icon spacing, at the screen's real scaling. After a live scaling change the desktop window
// reports spacing for its old DPI (too small by exactly 1.25x going from 100% to 125%), and the
// grid probe can't tell a real cell from an unsnapped nudge, so scale it by real DPI / window DPI.
POINT ReportedSpacing() {
    DWORD s = (DWORD)SendMessageW(g_lv, LVM_GETITEMSPACING, FALSE, 0);
    POINT p{LOWORD(s), HIWORD(s)};
    UINT wnd = g_lv ? GetDpiForWindow(g_lv) : 0, real = DesktopDpi();
    if (wnd && real && wnd != real) { p.x = MulDiv(p.x, (int)real, (int)wnd); p.y = MulDiv(p.y, (int)real, (int)wnd); }
    return p;
}

BOOL CALLBACK MonitorProc(HMONITOR mon, HDC, LPRECT, LPARAM param) {
    auto* parts = (std::vector<std::wstring>*)param;
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    auto n = [](LONG v) { return std::to_wstring(v); };
    parts->push_back(n(mi.rcMonitor.left) + L"," + n(mi.rcMonitor.top) + L"," + n(mi.rcMonitor.right) + L"," +
                     n(mi.rcMonitor.bottom) + L"/" + n(mi.rcWork.left) + L"," + n(mi.rcWork.top) + L"," +
                     n(mi.rcWork.right) + L"," + n(mi.rcWork.bottom));
    return TRUE;
}

// Identifies the display setup: every monitor's area and work area, plus the grid size (follows scaling).
std::wstring DisplaySignature() {
    std::vector<std::wstring> parts;
    EnumDisplayMonitors(nullptr, nullptr, MonitorProc, (LPARAM)&parts);
    std::sort(parts.begin(), parts.end());
    std::wstring s;
    for (size_t i = 0; i < parts.size(); i++) s += (i ? L";" : L"") + parts[i];
    POINT sp = ReportedSpacing();
    return s + L"|grid " + std::to_wstring(sp.x) + L"x" + std::to_wstring(sp.y);
}

// ---------------------------------------------------------------- grid

// Each screen has its own grid, starting at its work area's top-left corner: cell (c, r) of a
// screen holds an icon at (left + mx + c*dx, top + my + r*dy), mx/my being the icon's margin.
Area AreaOf(const Grid& g, const RECT& r) {
    return Area{r.left + g.mx, r.top + g.my, std::max(0, (int)(r.right - r.left) / g.dx),
                std::max(0, (int)(r.bottom - r.top) / g.dy), r.top + g.my};
}
POINT AreaPos(const Grid& g, const Area& a, int c, int r) { return POINT{a.ox + c * g.dx, a.oy + r * g.dy}; }
int AreaCol(const Grid& g, const Area& a, int x) { return (int)std::lround((x - a.ox) / (double)g.dx); }
int AreaRow(const Grid& g, const Area& a, int y) { return (int)std::lround((y - a.oy) / (double)g.dy); }

// The screen an icon at (x, y) is on (the nearest one if it's off all of them).
size_t ScreenOf(const Monitors& m, int x, int y) {
    size_t best = 0;
    long long bestD = -1;
    for (size_t i = 0; i < m.all.size(); i++) {
        const RECT& w = m.all[i];
        long long ddx = x < w.left ? w.left - x : x >= w.right ? x - w.right + 1 : 0;
        long long ddy = y < w.top ? w.top - y : y >= w.bottom ? y - w.bottom + 1 : 0;
        long long d = ddx * ddx + ddy * ddy;
        if (bestD < 0 || d < bestD) { best = i; bestD = d; }
    }
    return best;
}

bool SameRect(const RECT& a, const RECT& b) { return EqualRect(&a, &b) != FALSE; }

// An icon's box as the desktop draws it: its width, how far its position sits inside the box, and
// how far below its position the box starts. (At 125% with a 91 px grid: a 90 px box, position
// 15 px in, box top 3 px below the position, the 60 px picture centred.)
void ItemBox(const Grid& g, int& w, int& off, int& top, int& insetX, int& insetY) {
    w = g.dx - 1;
    off = g.mx;
    top = 0;
    insetX = insetY = 0;
    if (!g_lv || ListView_GetItemCount(g_lv) <= 0) return;
    RECT rc{};
    POINT pt{};
    if (ListView_GetItemRect(g_lv, 0, &rc, LVIR_ICON) && ListView_GetItemPosition(g_lv, 0, &pt)) {
        int cw = rc.right - rc.left, co = pt.x - rc.left, ct = rc.top - pt.y, ch = rc.bottom - rc.top;
        if (cw > 0 && cw <= g.dx * 2 && co >= 0 && co < cw) { w = cw; off = co; }
        if (ct >= 0 && ct < g.dy / 2) top = ct;
        // the picture is centred in the top part of the box: how far in from the box's edges it is
        int iw = 0, ih = 0;
        HIMAGELIST il = ListView_GetImageList(g_lv, LVSIL_NORMAL);
        if (!il || !ImageList_GetIconSize(il, &iw, &ih) || iw <= 0 || ih <= 0 || iw > w || ih > ch) iw = ih = ch - 4;
        if (ch > 0 && iw > 0) { insetX = std::max(0, (w - iw) / 2); insetY = std::max(0, (ch - ih) / 2); }
    }
}

// Every icon's full height (picture + label), keyed by its position, and the usual tallest one
// (a two-line label). A selected icon can show its whole name, so it's capped at that height.
struct Heights {
    std::map<std::pair<int, int>, int> at;
    int ref = 0;
    int Of(int x, int y) const {
        auto it = at.find({x, y});
        return it == at.end() ? ref : std::min(it->second, ref);
    }
};
Heights ItemHeights() {
    Heights h;
    int n = g_lv ? ListView_GetItemCount(g_lv) : 0, smallest = 0;
    for (int i = 0; i < n; i++) {
        RECT rc{};
        POINT pt{};
        if (!ListView_GetItemRect(g_lv, i, &rc, LVIR_BOUNDS) || !ListView_GetItemPosition(g_lv, i, &pt)) continue;
        int ht = rc.bottom - rc.top;
        if (ht <= 0) continue;
        h.at[{pt.x, pt.y}] = ht;
        if (!ListView_GetItemState(g_lv, i, LVIS_SELECTED)) h.ref = std::max(h.ref, ht);
        smallest = smallest ? std::min(smallest, ht) : ht;
    }
    if (!h.ref) h.ref = smallest;
    return h;
}

// A side's grid with Exact edges. The rightmost screen's columns are anchored to its right edge,
// so the right-hand column's box sits as far from the right edge as the left column's from the
// left. Rows kept at the bottom are anchored to the bottom edge: the bottom of the lowest icon's
// label sits as far from the bottom as the top of the highest icon's picture is from the top.
// With a gap setting, what you see keeps that distance from each screen edge: the picture at the
// left, right and top, the bottom of the name at the bottom. Columns and rows are however many fit.
Area ExactArea(const Grid& g, const RECT& r, bool right, const Heights& h) {
    Area a = AreaOf(g, r);
    if (!g_exact || a.cols <= 0 || a.rows <= 0) return a;
    int w, off, top, insetX, insetY;
    ItemBox(g, w, off, top, insetX, insetY);
    int hb = h.ref > 0 ? h.ref : g.dy - 1;
    // distance from the edge to the box: from the setting (scaled like the icons are), or what
    // Windows' grid gives at the left/top
    int gap = g_edgeGap >= 0 ? MulDiv(g_edgeGap, (int)DesktopDpi(), 96) : -1;
    int gapX = gap >= 0 ? std::max(0, gap - insetX) : g.mx - off;  // box to left/right edge
    int gapT = gap >= 0 ? std::max(0, gap - insetY) : g.my + top;   // box to top edge
    int gapB = gap >= 0 ? gap : g.my + top;                          // box (name) to bottom edge
    if (gap >= 0) {
        a.ox = r.left + gapX + off;
        a.oy = r.top + gapT - top;
        a.cols = std::max(1, (int)(r.right - r.left - 2 * gapX - w) / g.dx + 1);
        a.rows = std::max(1, (int)(r.bottom - r.top - gapT - gapB - hb) / g.dy + 1);
    }
    if (right) a.ox = r.right - gapX - w + off - (a.cols - 1) * g.dx;
    a.oyB = h.ref > 0 ? r.bottom - gapB - top - h.ref - (a.rows - 1) * g.dy : a.oy;
    return a;
}

// Which side's grid an icon at (x, y) belongs to, and its column and row on it. Icons on the
// rightmost screen count from its right edge (on a single screen, only those in its right half);
// everything else counts from the primary screen's left edge. The row is counted from the top grid;
// SaveLayout works out the bottom-grid row itself (it needs the label heights).
struct Spot { bool right; int c, r; };
Spot Locate(const Grid& g, const Monitors& m, const Area& L, const Area& R, int x, int y) {
    const RECT& screen = m.all[ScreenOf(m, x, y)];
    bool onRight = SameRect(screen, m.right), onPrimary = SameRect(screen, m.primary);
    bool right = onRight && (!onPrimary || AreaCol(g, R, x) > (R.cols - 1) / 2.0);
    const Area& a = right ? R : L;
    return Spot{right, AreaCol(g, a, x), AreaRow(g, a, y)};
}

// Windows' reported spacing is close to the real grid (0.85x to 1.2x seen), never double.
bool GridLooksRight(int dx, int dy, POINT sp) {
    return dx >= sp.x * 8 / 10 && dx <= sp.x * 3 / 2 && dy >= sp.y * 8 / 10 && dy <= sp.y * 3 / 2;
}

// Windows reports an icon spacing that isn't the desktop's real grid, so measure it: move one icon
// to an empty spot, let the desktop snap it, then nudge it right and down separately and snap again.
bool MeasureGrid(Grid& g) {
    std::vector<Icon> icons;
    if (!GetIcons(icons) || icons.empty()) return false;
    Monitors m = GetMonitors();
    if (m.all.empty()) return false;
    // Snapping needs "Align icons to grid" on; with Exact edges it's off, so turn it on for the probe.
    bool snapWas = SetSnapToGrid(true);
    const Icon probe = icons[0];
    std::wstring key = Lower(probe.id);
    RECT wa = m.primary;
    POINT sp = ReportedSpacing();
    if (sp.x <= 0 || sp.y <= 0) return false;
    auto moveSnapRead = [&](int x, int y, POINT& out) {
        MoveIcons({{key, POINT{x, y}}});
        SendMessageW(g_lv, LVM_ARRANGE, LVA_SNAPTOGRID, 0);
        std::vector<Icon> now;
        GetIcons(now);
        const Icon* p = FindIcon(now, probe.id);
        if (!p) return false;
        out = POINT{p->x, p->y};
        return true;
    };
    auto crowded = [&](int x, int y) {  // another icon within 3 cells would push the probe around
        for (size_t i = 1; i < icons.size(); i++)
            if (std::abs(icons[i].x - x) < sp.x * 3 && std::abs(icons[i].y - y) < sp.y * 3) return true;
        return false;
    };
    static const double kSpots[][2] = {{.5, .5}, {.35, .5}, {.65, .5}, {.5, .35}, {.5, .65},
                                       {.3, .3}, {.7, .3}, {.3, .7}, {.7, .7}};
    std::vector<POINT> spots, busy;
    for (auto& s : kSpots) {
        POINT p{wa.left + (int)((wa.right - wa.left) * s[0]), wa.top + (int)((wa.bottom - wa.top) * s[1])};
        (crowded(p.x, p.y) ? busy : spots).push_back(p);
    }
    spots.insert(spots.end(), busy.begin(), busy.end());
    bool found = false;
    for (auto& s : spots) {
        POINT p1{}, px{}, py{};
        // a step of 1.25 reported cells is one real cell; 1.5 was a coin flip between one and two
        if (!moveSnapRead(s.x, s.y, p1) || !moveSnapRead(p1.x + sp.x * 5 / 4, p1.y, px) ||
            !moveSnapRead(p1.x, p1.y + sp.y * 5 / 4, py))
            continue;
        int dx = px.x - p1.x, dy = py.y - p1.y;
        bool snapped = dx != sp.x * 5 / 4 || dy != sp.y * 5 / 4;  // an unsnapped nudge proves nothing
        if (!snapped || px.y != p1.y || py.x != p1.x || !GridLooksRight(dx, dy, sp)) {
            Wh_Log(L"Grid probe got step %dx%d (Windows says %dx%d); trying another spot", dx, dy, (int)sp.x,
                   (int)sp.y);
            continue;
        }
        int ox = p1.x - wa.left, oy = p1.y - wa.top;  // margin, measured from the screen's corner
        g = Grid{((ox % dx) + dx) % dx, ((oy % dy) + dy) % dy, dx, dy};
        found = true;
        break;
    }
    SetSnapToGrid(snapWas);
    // put the probe back, and (snapping moved them all) every other icon too
    std::map<std::wstring, POINT> back;
    for (auto& ic : icons) back[Lower(ic.id)] = POINT{ic.x, ic.y};
    MoveIcons(back);
    if (!found) Wh_Log(L"Couldn't measure the icon grid.");
    return found;
}

bool GetWindowsGrid(Grid& g) {
    std::wstring sig = DisplaySignature();
    POINT sp = ReportedSpacing();
    std::vector<std::wstring> lines;
    ReadLines(Path(L"grids.txt"), lines);
    std::wstring keep;
    for (auto& line : lines) {
        auto f = Split(line, L'\t');
        if (f.size() >= 5 && f[0] == sig) {
            Grid c{_wtoi(f[1].c_str()), _wtoi(f[2].c_str()), _wtoi(f[3].c_str()), _wtoi(f[4].c_str())};
            if (c.dx > 0 && c.dy > 0 && GridLooksRight(c.dx, c.dy, sp)) {
                g = Grid{((c.mx % c.dx) + c.dx) % c.dx, ((c.my % c.dy) + c.dy) % c.dy, c.dx, c.dy};
                return true;
            }
            continue;  // a bad earlier measurement: drop it and measure again
        }
        keep += line + L"\n";
    }
    if (!MeasureGrid(g)) {
        g_measureFailed = true;  // usually Windows is still mid-switch; the restore is retried shortly
        return false;
    }
    keep += sig + L"\t" + std::to_wstring(g.mx) + L"\t" + std::to_wstring(g.my) + L"\t" + std::to_wstring(g.dx) +
            L"\t" + std::to_wstring(g.dy) + L"\n";
    WriteText(Path(L"grids.txt"), keep);
    Wh_Log(L"Measured grid for this display: %dx%d px", g.dx, g.dy);
    return true;
}

// Windows' grid, with the row spacing replaced by the Row height setting (Exact edges only, since
// the mod places the icons itself then). Never shorter than the tallest icon with its name.
bool GetGrid(Grid& g) {
    if (!GetWindowsGrid(g)) return false;
    if (g_exact && g_rowHeight > 0 && g_lv) {
        int scale = (int)DesktopDpi();
        int dy = MulDiv(g_rowHeight, scale, 96);
        int tallest = ItemHeights().ref;
        if (tallest > 0) dy = std::max(dy, tallest + MulDiv(4, scale, 96));
        if (dy > 0) g.dy = dy;
    }
    return true;
}

// ---------------------------------------------------------------- save

void PruneHistory(const std::wstring& histDir) {
    std::vector<std::wstring> names;
    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((histDir + L"\\layout-*.txt").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do names.push_back(fd.cFileName); while (FindNextFileW(h, &fd));
    FindClose(h);
    std::sort(names.begin(), names.end());
    for (size_t i = 0; i + kHistoryKeep < names.size(); i++) DeleteFileW((histDir + L"\\" + names[i]).c_str());
}

bool SaveLayout(const std::vector<Icon>& icons) {
    Grid g;
    if (!GetGrid(g)) return false;
    Monitors m = GetMonitors();
    if (m.all.empty()) return false;
    Heights hts = ItemHeights();
    Area L = ExactArea(g, m.primary, false, hts), R = ExactArea(g, m.right, true, hts);
    if (L.cols <= 0 || L.rows <= 0 || R.cols <= 0 || R.rows <= 0) return false;
    // r: row on the top grid. rb: row on the bottom-anchored grid (with Exact edges it sits up to a
    // row's height off the top grid, and a shorter label sits lower on it, as RestoreLayout places it).
    struct Cell { const Icon* ic; bool right; int c, r, rb; };
    std::vector<Cell> cells;
    std::set<std::tuple<bool, int, int>> taken, takenB;
    for (auto& ic : icons) {
        Spot s = Locate(g, m, L, R, ic.x, ic.y);
        const Area& a = s.right ? R : L;
        int adj = g_exact && hts.ref > 0 ? hts.ref - hts.Of(ic.x, ic.y) : 0;
        int rb = (int)std::lround((ic.y - a.oyB - adj) / (double)g.dy);
        cells.push_back({&ic, s.right, s.c, s.r, rb});
        taken.insert({s.right, s.c, s.r});
        takenB.insert({s.right, s.c, rb});
    }
    std::wstring text = L"# Desktop icon layout, saved " + Timestamp(false) +
                        L". Columns: side, column, top/bottom, row, id, name\n";
    for (auto& cell : cells) {
        const Area& a = cell.right ? R : L;
        // Bottom group: an unbroken run up from the bottom row, in the lower half, not part of a run
        // down from the top. Anything else counts from the top, so it lines up with other columns.
        bool fromTop = true;
        for (int r = 0; r < cell.r && fromTop; r++) fromTop = taken.count({cell.right, cell.c, r}) > 0;
        bool bottom = !fromTop && cell.r > (a.rows - 1) / 2.0 && cell.rb < a.rows;
        for (int r = cell.rb + 1; r < a.rows && bottom; r++) bottom = takenB.count({cell.right, cell.c, r}) > 0;
        text += std::wstring(1, cell.right ? L'R' : L'L') + L"\t" +
                std::to_wstring(cell.right ? a.cols - 1 - cell.c : cell.c) + L"\t" + (bottom ? L"B" : L"T") + L"\t" +
                std::to_wstring(bottom ? a.rows - 1 - cell.rb : cell.r) + L"\t" + cell.ic->id + L"\t" + cell.ic->name +
                L"\n";
    }
    std::wstring layout = Path(L"layout.txt"), histDir = Path(L"history");
    if (GetFileAttributesW(layout.c_str()) != INVALID_FILE_ATTRIBUTES) {
        CreateDirectoryW(histDir.c_str(), nullptr);
        CopyFileW(layout.c_str(), (histDir + L"\\layout-" + Timestamp(true) + L".txt").c_str(), FALSE);
        PruneHistory(histDir);
    }
    if (!WriteText(layout, text)) { Wh_Log(L"Couldn't write %s", layout.c_str()); return false; }
    Wh_Log(L"Saved layout (%d icons).", (int)icons.size());
    return true;
}

// ---------------------------------------------------------------- restore

bool LoadLayout(std::vector<Entry>& out) {
    out.clear();
    std::vector<std::wstring> lines;
    if (!ReadLines(Path(L"layout.txt"), lines)) return false;
    for (auto& line : lines) {
        if (line[0] == L'#') continue;
        auto f = Split(line, L'\t');
        if (f.size() < 5 || f[0].empty() || f[2].empty()) continue;
        out.push_back(Entry{f[0][0], f[2][0], _wtoi(f[1].c_str()), _wtoi(f[3].c_str()), f[4], f.size() > 5 ? f[5] : L""});
    }
    return !out.empty();
}

int RestoreLayout() {
    std::vector<Entry> layout;
    if (!LoadLayout(layout)) { Wh_Log(L"No saved layout yet."); return 0; }
    Grid g;
    if (!GetGrid(g)) return 0;
    Monitors m = GetMonitors();
    if (m.all.empty()) return 0;
    if (g_exact) SetSnapToGrid(false);  // or Windows pulls the icons back onto its own grid
    Heights hts = ItemHeights();
    Area L = ExactArea(g, m.primary, false, hts), R = ExactArea(g, m.right, true, hts);
    if (L.cols <= 0 || L.rows <= 0 || R.cols <= 0 || R.rows <= 0) return 0;
    std::vector<Icon> icons;
    if (!GetIcons(icons)) return 0;

    std::set<std::wstring> known;
    for (auto& e : layout) known.insert(Lower(e.id));
    // icons the layout doesn't know (new ones) keep their spot, and nothing is placed on top of them
    std::set<std::tuple<bool, int, int>> taken;
    for (auto& ic : icons)
        if (!known.count(Lower(ic.id))) {
            Spot s = Locate(g, m, L, R, ic.x, ic.y);
            taken.insert({s.right, s.c, s.r});
        }

    // columns and rows in the plan count on that side's screen (primary for L, rightmost for R)
    struct Plan { const Entry* e; int c, r, order; };
    std::vector<Plan> plan;
    for (auto& e : layout) {
        if (!FindIcon(icons, e.id)) continue;  // deleted since
        const Area& a = e.h == L'R' ? R : L;
        plan.push_back({&e, e.h == L'R' ? a.cols - 1 - e.col : e.col, e.v == L'B' ? a.rows - 1 - e.row : e.row,
                        e.v == L'B' ? -e.row : e.row});
    }
    // Shorter screen: a column that no longer fits wraps into an extra column of its own, and the
    // columns after it (same side) move over, so each group still starts at the top.
    for (wchar_t side : {L'L', L'R'}) {
        int dir = side == L'R' ? -1 : 1, rows = side == L'R' ? R.rows : L.rows;
        std::map<int, std::vector<Plan*>> groups;
        for (auto& p : plan)
            if (p.e->h == side && p.e->v == L'T') groups[p.e->col].push_back(&p);
        int shift = 0;
        for (auto& [col, members] : groups) {
            int extra = 0;
            for (Plan* p : members) {
                int wrap = p->r >= 0 ? p->r / rows : 0;
                p->c += dir * (shift + wrap);
                if (p->r >= 0) p->r %= rows;
                extra = std::max(extra, wrap);
            }
            shift += extra;
        }
    }
    std::stable_sort(plan.begin(), plan.end(), [](const Plan& a, const Plan& b) {
        if (a.e->h != b.e->h) return a.e->h < b.e->h;
        if (a.e->col != b.e->col) return a.e->col < b.e->col;
        bool ab = a.e->v == L'B', bb = b.e->v == L'B';
        if (ab != bb) return !ab;
        return a.order < b.order;
    });
    std::map<std::wstring, POINT> want;
    for (auto& p : plan) {
        bool right = p.e->h == L'R', bottom = p.e->v == L'B';
        const Area& a = right ? R : L;
        int c = p.c, r = p.r;
        int stepC = right ? -1 : 1, stepR = bottom ? -1 : 1;
        auto bad = [&] { return r < 0 || r >= a.rows || c < 0 || c >= a.cols || taken.count({right, c, r}); };
        // off-screen (smaller display) or already taken: continue down the column, then the next one
        for (int guard = 0; bad() && guard < 5000; guard++) {
            if (r < 0 || r >= a.rows) { c += stepC; r = stepR > 0 ? 0 : a.rows - 1; }
            else r += stepR;
            if (c < 0 || c >= a.cols) c = stepC > 0 ? 0 : a.cols - 1;
        }
        taken.insert({right, c, r});
        POINT q = AreaPos(g, a, c, r);
        if (bottom && g_exact) {  // bottom-anchored row; a shorter (one-line) label sits lower
            const Icon* ic = FindIcon(icons, p.e->id);
            q.y = a.oyB + r * g.dy + (ic ? hts.ref - hts.Of(ic->x, ic->y) : 0);
        }
        want[Lower(p.e->id)] = q;
    }
    int moved = MoveIcons(want);
    Wh_Log(L"Restored %d of %d icons.", moved, (int)want.size());
    return moved;
}

// ---------------------------------------------------------------- watching

// Each screen's current mode (resolution, refresh rate, colour depth, orientation). A refresh-rate,
// HDR or mode switch can make Windows shuffle icons without moving any screen, so the display
// signature (screen rectangles) stays the same; this catches those. Not used as a grids.txt key.
BOOL CALLBACK ModeMonitorProc(HMONITOR mon, HDC, LPRECT, LPARAM param) {
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(mon, &mi)) return TRUE;
    DEVMODEW dm{};
    dm.dmSize = sizeof(dm);
    std::wstring s = mi.szDevice;
    if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm))
        s += L"=" + std::to_wstring(dm.dmPelsWidth) + L"x" + std::to_wstring(dm.dmPelsHeight) + L"@" +
             std::to_wstring(dm.dmDisplayFrequency) + L"/" + std::to_wstring(dm.dmBitsPerPel) + L"/" +
             std::to_wstring(dm.dmDisplayOrientation);
    reinterpret_cast<std::vector<std::wstring>*>(param)->push_back(s);
    return TRUE;
}
std::wstring ModeSignature() {
    std::vector<std::wstring> parts;
    EnumDisplayMonitors(nullptr, nullptr, ModeMonitorProc, reinterpret_cast<LPARAM>(&parts));
    std::sort(parts.begin(), parts.end());
    std::wstring s;
    for (auto& p : parts) s += p + L";";
    return s;
}

void RefreshBaseline() {
    std::vector<Icon> icons;
    if (GetIcons(icons)) { g_lastSnap = Snapshot(icons); g_lastIds = IdSet(icons); SetBasePositions(icons); }
    g_lastSig = DisplaySignature();
    g_pendingSnap.clear();
    g_pendingSel.clear();
}

void Tick() {
    std::vector<Icon> icons;
    if (!GetIcons(icons)) return;
    std::wstring snap = Snapshot(icons), sig = DisplaySignature(), modeSig = ModeSignature();
    ULONGLONG now = GetTickCount64();
    if (g_touchedAt && now - g_touchedAt < 2 * kTickMs && (GetAsyncKeyState(VK_LBUTTON) < 0 || GetAsyncKeyState(VK_RBUTTON) < 0))
        g_touchedAt = now;

    if (!g_started) {
        g_started = true;
        g_lastSig = sig;
        g_lastModeSig = modeSig;
        g_lastSnap = snap;
        g_lastIds = IdSet(icons);
        SetBasePositions(icons);
        if (GetFileAttributesW(Path(L"layout.txt").c_str()) == INVALID_FILE_ATTRIBUTES) SaveLayout(icons);
        else g_restoreAt = now + kRestoreDelayMs;  // Explorer (re)started: put things back once
        return;
    }
    if (sig != g_lastSig) {
        Wh_Log(L"Display setup changed: %s", sig.c_str());
        g_lastSig = sig;
        g_lastModeSig = modeSig;
        g_restoreAt = now + kRestoreDelayMs;
        g_pendingSnap.clear();
    } else if (modeSig != g_lastModeSig) {  // same screens, new mode (refresh rate, HDR, resolution)
        Wh_Log(L"Display mode changed: %s", modeSig.c_str());
        g_lastModeSig = modeSig;
        g_restoreAt = now + kRestoreDelayMs;
        g_pendingSnap.clear();
    }
    if (g_restoreAt) {
        if (now >= g_restoreAt) {
            g_restoreAt = 0;
            g_measureFailed = false;
            RestoreLayout();
            RefreshBaseline();
            g_settleUntil = GetTickCount64() + kSettleMs;
            // Measuring fails while Windows is still applying a scaling or taskbar change: try again.
            if (g_measureFailed && g_measureRetries < kMeasureRetries) {
                g_measureRetries++;
                g_restoreAt = GetTickCount64() + kMeasureRetryMs;
                Wh_Log(L"Couldn't measure the grid yet; trying again (%d/%d).", g_measureRetries, kMeasureRetries);
            } else {
                g_measureRetries = 0;
            }
        }
    } else if (snap != g_lastSnap) {
        if (now < g_settleUntil) {          // Windows moved them again right after a switch
            Wh_Log(L"Icons moved during the settle window; putting them back.");
            RestoreLayout();
            RefreshBaseline();
            g_settleUntil = std::max(g_settleUntil, GetTickCount64() + kSettleExtendMs);
        } else if (snap == g_pendingSnap) {
            for (auto& ic : icons) if (ic.selected) g_pendingSel.insert(Lower(ic.id));
            if (now - g_pendingSince >= kSaveDelayMs) {   // the change held still
                // Only your own changes are saved: icons added, removed or renamed, and icons you
                // dragged (they're still selected, and you clicked the desktop just before). Any other
                // icon that moved was moved by Windows (a refresh bringing back its own old positions,
                // a scaling or taskbar change pushing one out from under the taskbar): it goes back.
                bool touched = g_touchedAt && g_touchedAt + kTouchWindowMs >= g_pendingSince;
                bool yours = IdSet(icons) != g_lastIds;
                std::map<std::wstring, POINT> windowsMoved;
                for (auto& ic : icons) {
                    auto base = g_lastPos.find(Lower(ic.id));
                    if (base == g_lastPos.end() || (base->second.x == ic.x && base->second.y == ic.y)) continue;
                    if (touched && (ic.selected || g_pendingSel.count(base->first))) yours = true;
                    else windowsMoved[base->first] = base->second;
                }
                if (yours && !windowsMoved.empty()) {
                    Wh_Log(L"Putting back %d icons Windows moved alongside your change.", (int)windowsMoved.size());
                    MoveIcons(windowsMoved);
                    GetIcons(icons);
                }
                if (yours) {
                    g_putBacks = 0;
                    if (SaveLayout(icons) && g_exact) {
                        RestoreLayout();  // with no Windows grid, this is the snap: dropped icons land in their slot
                        RefreshBaseline();
                    } else {
                        g_lastSnap = Snapshot(icons);
                        g_lastIds = IdSet(icons);
                        SetBasePositions(icons);
                        g_pendingSnap.clear();
                        g_pendingSel.clear();
                    }
                } else if (g_putBacks < kPutBackTries) {
                    g_putBacks++;
                    Wh_Log(L"Windows moved icons on its own; putting them back (%d/%d).", g_putBacks, kPutBackTries);
                    RestoreLayout();
                    RefreshBaseline();
                } else {
                    // Windows won't let them sit there (no room on screen?): leave them, but keep the
                    // saved layout for when the display changes back.
                    Wh_Log(L"Windows keeps moving icons back; leaving them where they are without saving.");
                    RefreshBaseline();
                }
            }
        } else {
            g_pendingSnap = snap;
            g_pendingSince = now;
            for (auto& ic : icons) if (ic.selected) g_pendingSel.insert(Lower(ic.id));
        }
    } else {
        g_pendingSnap.clear();
    }
}

LRESULT CALLBACK DesktopSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    if (uMsg == WM_TIMER && wParam == kTimerId) {
        // COM calls can pump messages; never run a tick inside another one
        if (!g_inTick) { g_inTick = true; Tick(); g_inTick = false; }
        return 0;
    }
    switch (uMsg) {  // you're working with the desktop: changes from here on are yours to save
        case WM_LBUTTONDOWN: case WM_RBUTTONDOWN: case WM_MBUTTONDOWN: case WM_LBUTTONUP:
        case WM_KEYDOWN: case WM_CONTEXTMENU:
            g_touchedAt = GetTickCount64();
            g_putBacks = 0;
            // You're arranging icons: the settle window after a display change is over. From here
            // on, icons you drag are saved and anything else Windows moves still goes back.
            g_settleUntil = 0;
            break;
    }
    if (uMsg == g_msgStart) {
        SetTimer(hWnd, kTimerId, kTickMs, nullptr);
        return 1;
    }
    if (uMsg == g_msgStop || uMsg == WM_NCDESTROY) {
        KillTimer(hWnd, kTimerId);
        Disconnect();
        g_started = false;
        if (uMsg == g_msgStop) return 1;
        g_lv = nullptr;  // desktop window going away; the finder looks for the new one
    }
    if (uMsg == g_msgSettings) {  // Exact edges switched: set the grid option, then re-place the icons
        if (!g_exact) SetSnapToGrid(true);
        g_restoreAt = GetTickCount64() + kRestoreDelayMs;
        g_pendingSnap.clear();
        return 1;
    }
    if (uMsg == g_msgSave || uMsg == g_msgRestore) {
        if (g_inTick) return 0;
        g_inTick = true;
        if (uMsg == g_msgSave) {
            std::vector<Icon> icons;
            if (GetIcons(icons)) SaveLayout(icons);
        } else {
            RestoreLayout();
        }
        RefreshBaseline();
        g_inTick = false;
        return 1;
    }
    if (uMsg == WM_LBUTTONDOWN && !g_inTick) {
        // A drag runs inside the list's left-button handling, so when it returns any drag is
        // over and the icons you dragged are the selected ones: remember them as yours.
        LRESULT r = DefSubclassProc(hWnd, uMsg, wParam, lParam);
        if (Connect()) {
            for (int i = -1; (i = (int)SendMessageW(hWnd, LVM_GETNEXTITEM, i, LVNI_SELECTED)) >= 0;) {
                PITEMID_CHILD pidl = nullptr;
                if (SUCCEEDED(g_view->Item(i, &pidl)) && pidl) {
                    std::wstring id = NameOf(pidl, SHGDN_FORPARSING);
                    CoTaskMemFree(pidl);
                    if (!id.empty()) g_pendingSel.insert(Lower(id));
                }
            }
        }
        g_touchedAt = GetTickCount64();
        return r;
    }
    LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);    if (uMsg == WM_NCDESTROY && g_stopEvent && WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        StartFinder();
    }
    return result;
}

HWND FindDesktopListView() {
    HWND progman = FindWindowW(L"Progman", nullptr);
    HWND defView = FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr);
    for (HWND w = nullptr; !defView && (w = FindWindowExW(nullptr, w, L"WorkerW", nullptr));)
        defView = FindWindowExW(w, nullptr, L"SHELLDLL_DefView", nullptr);
    return defView ? FindWindowExW(defView, nullptr, L"SysListView32", nullptr) : nullptr;
}

// Waits for the desktop to exist (Explorer may still be starting), then attaches to it.
// Exits quietly in Explorer processes that don't own the desktop (separate folder windows).
DWORD WINAPI FinderThread(LPVOID) {
    for (;;) {
        HWND progman = FindWindowW(L"Progman", nullptr);
        DWORD pid = 0;
        if (progman) GetWindowThreadProcessId(progman, &pid);
        if (progman && pid != GetCurrentProcessId()) return 0;  // another Explorer has the desktop
        HWND lv = progman ? FindDesktopListView() : nullptr;
        DWORD lvPid = 0;
        if (lv) GetWindowThreadProcessId(lv, &lvPid);
        if (lv && lvPid == GetCurrentProcessId() &&
            WindhawkUtils::SetWindowSubclassFromAnyThread(lv, DesktopSubclassProc, 0)) {
            g_lv = lv;
            SendMessageW(lv, g_msgStart, 0, 0);
            Wh_Log(L"Attached to the desktop.");
            return 0;
        }
        if (WaitForSingleObject(g_stopEvent, 1000) != WAIT_TIMEOUT) return 0;
    }
}

}  // namespace

void StartFinder() {
    if (g_finderThread) { CloseHandle(g_finderThread); g_finderThread = nullptr; }
    g_finderThread = CreateThread(nullptr, 0, FinderThread, nullptr, 0, nullptr);
}

BOOL Wh_ModInit() {
    g_msgStart = RegisterWindowMessageW(L"DesktopIconLayout.Start");
    g_msgStop = RegisterWindowMessageW(L"DesktopIconLayout.Stop");
    g_msgSave = RegisterWindowMessageW(L"DesktopIconLayout.Save");
    g_msgRestore = RegisterWindowMessageW(L"DesktopIconLayout.Restore");
    g_msgSettings = RegisterWindowMessageW(L"DesktopIconLayout.Settings");
    LoadSettings();
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    return g_stopEvent != nullptr;
}

void Wh_ModAfterInit() { StartFinder(); }

void Wh_ModSettingsChanged() {
    bool wasExact = g_exact;
    int wasGap = g_edgeGap, wasRow = g_rowHeight;
    LoadSettings();
    if (g_exact != wasExact || g_edgeGap != wasGap || g_rowHeight != wasRow)
        if (HWND lv = g_lv) SendMessageW(lv, g_msgSettings, 0, 0);
}

void Wh_ModUninit() {
    SetEvent(g_stopEvent);
    if (g_finderThread) {
        WaitForSingleObject(g_finderThread, 5000);
        CloseHandle(g_finderThread);
        g_finderThread = nullptr;
    }
    if (HWND lv = g_lv) {
        SendMessageW(lv, g_msgStop, 0, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(lv, DesktopSubclassProc);
        g_lv = nullptr;
    }
    CloseHandle(g_stopEvent);
    g_stopEvent = nullptr;
}
