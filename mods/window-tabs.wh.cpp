// ==WindhawkMod==
// @id              window-tabs
// @name            Window Tabs
// @description     Group desktop windows into tabs, arrange them side by side, and save workspaces.
// @version         1.0.24
// @author          nami
// @github          https://github.com/nakunakumanami-design
// @include         windhawk.exe
// @include         windhawk-mod.exe
// @include         windhawk-mod-uiaccess.exe
// @compilerOptions -lgdi32 -ldwmapi -lshell32 -ladvapi32 -lole32 -loleaut32 -luuid -lwindowscodecs -loleacc
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
## Current features

- Group up to 16 windows per group across 16 groups
- Drag, reorder, detach, transfer and merge tabs
- Move, resize, snap and minimize grouped windows together
- Horizontal tabs, vertical sidebars and collapsible icon rails
- Two to four panes with adjustable dividers and pane swapping
- Individual and group-wide icon-only tabs
- Pin, rename, duplicate and reopen tabs
- Rename and lock groups
- Live tab previews and tab search
- Drag and drop files across tabs
- Launch applications and folders from the tab strip
- Recent applications, folders and closed tabs
- Automatic grouping and application rules
- Native File Explorer tab integration
- Browser favicons and File Explorer folder icons
- Audio indicators with click-to-mute controls
- Attention indicators
- Saved workspaces and session restoration
- Light, dark and Windows-matching themes
- Mica tint, transparency and custom colors
- Customizable tab dimensions, typography, outlines and hover effects
- Configurable keyboard shortcuts and mouse-wheel navigation

## Planned features

- Multiple independent split views in one group
- Group templates and application launch sets
- Advanced grouping rules and per-application settings
- Collapsible tab collections and multi-selection
- Custom mouse actions and recent-tab switching
- Tab tooltips and automatic strip hiding
- Workspace import, export and startup profiles
- Additional appearance and animation presets
- Taskbar grouping and integration

## How to use

- Drag a window by its title bar over another window. Hold until the join hint appears, then release.
- Or press **Ctrl+Shift+F6** in the first window, then again in the second.
- To split two tabs in the same group, drag one over the center of the other. Release when the target tab turns blue.
- For stacked windows, right-click a tab and choose **Layout → Split top** or **Split bottom**. Use **Swap panes** to exchange windows.
- Click a separate tab to view it at full group size. Click any split member to return to the same panes. Change this behavior under **Layout**.
- To add a third or fourth pane, drag another tab in the group onto a visible pane’s tab and release when it turns blue.
- Choose **Layout → Three panes** for a large pane beside two stacked windows or **Four panes** for a grid. The clicked tab anchors the layout.
- Drag a divider to adjust pane sizes. Double-click it to reset to 50/50.
- Drag a pane’s tab to empty strip space or onto another pane’s tab to remove it from the split. It stays in the group. Drag outside the strip to detach.
- Use **End split view** to return the entire group to a single window at a time.
- Right-click a tab or the strip for more actions. Change global shortcuts in Settings or set a key to 0 to disable it.

On Windhawk 2.0, the UIAccess host supports grouping elevated Task Manager. Other elevated windows are excluded. The active strip may overlap other always-on-top windows. Experimental shadow reduction is off by default; external closes and shutdown may save reduced window sizes.

## Screenshots

![Window Tabs screenshot 1](https://i.imgur.com/ZGE2E18.png)

![Window Tabs screenshot 2](https://i.imgur.com/uVis17j.png)

![Window Tabs screenshot 3](https://i.imgur.com/1YzhmEV.png)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Tabs:
    - IconOnlyTabs: false
      $name: Use icon-only tabs by default
      $description: Right-click the strip and choose Tab style for the group. Right-click a tab to override it.
    - WindowTitles: true
      $name: Use window titles instead of app names
    - ShowIcons: true
      $name: Show application icons
    - CloseButtons: true
      $name: Show tab close buttons
      $description: Applies to unpinned tabs with titles, even when the group is in the background.
    - PillTabs: true
      $name: Rounded tabs
  $name: Tabs and titles
- Layout:
    - TabWidth: 220
      $name: Preferred tab width (96–320 px)
    - StripHeight: 38
      $name: Minimum strip height (24–48 px)
      $description: The strip grows to fit larger text.
    - SidebarWidth: 190
      $name: Sidebar width (128–320 px)
    - TabTextSize: 12
      $name: Tab text size (10–24 px)
    - CornerRadius: 8
      $name: Corner radius (0–16 px)
      $description: Applies to the strip and to tabs without fully rounded ends.
    - SideInset: 1
      $name: Side inset (0–3 px)
      $description: Adjust each side to the window border. Maximized windows keep their full width.
  $name: Strip size and spacing
- Appearance:
    - FollowWindowsTheme: false
      $name: Follow Windows theme
      $description: Match Windows app colors automatically. Turn off to choose light or dark manually.
    - LightTheme: true
      $name: Use light theme
      $description: When Follow Windows theme is off, choose light (on) or dark (off).
    - LightStripColor: '#E3E8EE'
      $name: Light strip color
      $description: 'Used when Mica tint is off and the group has no custom strip color. Example: #E3E8EE.'
    - DarkStripColor: '#202022'
      $name: Dark strip color
      $description: 'Used when Mica tint is off and the group has no custom strip color. Example: #202022.'
    - MicaStrip: true
      $name: Mica tint
      $description: Use wallpaper tint instead of Light and Dark strip colors. A strip color selected from the group menu overrides the tint.
    - ReduceStackedShadows: false
      $name: Reduce stacked window shadows (experimental)
      $description: Inset inactive windows behind the selected tab. External closes and shutdown may save reduced window sizes. Off by default.
    - StripTransparency: 0
      $name: Strip transparency (0–90%)
      $description: Zero is opaque. Text and buttons stay solid.
  $name: Theme and colors
- SplitDivider:
    - Width: 7
      $name: Divider width (3–15)
      $description: Width of the resize handle in pixels at 100% display scaling.
    - IdleOpacity: 0
      $name: Idle opacity (0–100%)
      $description: Set to zero to show the divider only on hover or while dragging.
    - HoverOpacity: 73
      $name: Hover and drag opacity (0–100%)
    - LightColor: '#005FB8'
      $name: Divider color (light theme)
    - DarkColor: '#60CDFF'
      $name: Divider color (dark theme)
  $name: Split view divider
- TabHover:
    - OutlineOnly: false
      $name: Outline only
      $description: Outline inactive tabs and the close, add and reopen buttons without filling them.
    - LightBackground: auto
      $name: Hover background (light theme)
    - DarkBackground: auto
      $name: Hover background (dark theme)
    - LightOutline: auto
      $name: Hover outline (light theme)
    - DarkOutline: auto
      $name: Hover outline (dark theme)
  $name: Tab hover
  $description: Use auto or a six-digit hex color such as '#6699CC'. Right-click the strip to customize one group.
- Buttons:
    - ShowPlus: true
      $name: Show the add tab button (+)
    - ReopenButton: true
      $name: Show the reopen button
      $description: Appears beside the group close button when there is room. Enable both buttons.
    - ShowGroupX: true
      $name: Show the group close button (×) on hover
    - GroupXOnRight: true
      $name: Place the group close button on the right
      $description: Turn off to place it on the left.
    - CloseGroupWindows: false
      $name: Close all windows with the group close button
      $description: When off, the button ungroups windows and leaves them open. When on, closing requires confirmation.
  $name: Strip buttons
- Indicators:
    - FolderTabIcons: false
      $name: Show File Explorer folder icons
      $description: When off, Explorer always uses its application icon.
    - BrowserTabIcons: true
      $name: Show browser tab icons (experimental)
      $description: Read the visible icon area of the selected horizontal tab locally using accessibility. No browser history access or network requests.
    - BrowserIconBadge: true
      $name: Show site icons as badges
      $description: Show the site icon over the browser icon. Turn off to show the site icon alone. Requires browser tab icons.
    - AudioIndicators: true
      $name: Audio indicators
      $description: Click the speaker or audio dot to toggle mute. Windows sharing an audio session may mute together.
    - AttentionIndicators: true
      $name: Attention indicators
      $description: Mark tabs that request a Windows taskbar flash until you focus them.
  $name: Icons and indicators
- Interaction:
    - LivePreviews: true
      $name: Live tab previews
      $description: Show live thumbnails only for unselected tabs.
    - PreviewDelay: 375
      $name: Preview delay (0–2000 ms)
    - WheelSwitch: true
      $name: Switch tabs with the mouse wheel
    - StripResize: true
      $name: Resize from strip edges
      $description: Drag the top, left, right or either top corner when restored.
    - DragHoverSwitch: true
      $name: Switch tabs while dragging items
      $description: Hover over a tab, then drop inside the destination application.
    - DragHoverDelay: 200
      $name: Drag hover delay (150–2000 ms)
  $name: Previews and mouse controls
- Grouping:
    - AutomaticRules: false
      $name: Enable automatic grouping rules
      $description: The first matching rule applies to each new foreground window.
    - CreateGroups: false
      $name: Create groups automatically
      $description: Allow Same app and Named group rules to pair a new window with a matching standalone window.
    - SameAppFallback: false
      $name: Group unmatched windows by application
      $description: Apply Same app after custom rules and automatic File Explorer grouping.
    - AutoGroupExplorer: true
      $name: Group new File Explorer windows
      $description: Add new windows to an existing group containing File Explorer.
    - NativeExplorerTabs: true
      $name: Prefer native Explorer tabs (experimental)
      $description: Switch to an existing tab for the same folder or open a new tab in a grouped File Explorer window.
  $name: Automatic grouping and File Explorer
- GroupingRules:
    - - Apps: ''
        $name: Applications
        $description: Executable names separated by commas, such as notepad.exe, WINWORD.EXE. Use * for all.
      - Title: ''
        $name: Window title contains (optional)
      - WindowClass: ''
        $name: Window class (optional)
      - Action: same
        $name: Action
        $options:
          - same: Same app
          - named: Named group
          - recent: Most recent group
          - exclude: Keep separate
      - GroupName: ''
        $name: Group name for Named group
  $name: Grouping rules
  $description: Enable rules under Automatic grouping and File Explorer. Put exclusions first. Blank application rows are ignored.
- RememberSession: false
  $name: Restore the last session on startup
  $description: Reconnect open windows to the last nonempty layout. Missing apps stay closed until you launch them.
- Shortcuts:
    - WithShift: true
      $name: Include Shift with Ctrl
    - WithAlt: false
      $name: Include Alt with Ctrl
    - JoinKey: 6
      $name: Mark a window or join a group
    - CycleKey: 7
      $name: Cycle tabs
    - ReleaseKey: 8
      $name: Ungroup or cancel a mark
    - MergeKey: 9
      $name: Merge groups
    - SearchKey: 10
      $name: Search tabs
    - WorkspaceKey: 11
      $name: Open workspaces
  $name: Keyboard shortcuts
  $description: Ctrl is always included. Enter 1–24 for F1–F24 or 0 to disable. Use a different key for each action.
*/
// ==/WindhawkModSettings==

#include <algorithm>
#include <atomic>
#include <cmath>
#include <vector>
#include <windows.h>
#include <commctrl.h>
#include <climits>
#include <tlhelp32.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <audiopolicy.h>
#include <exdisp.h>
#include <shldisp.h>
#include <oleauto.h>
#include <oleacc.h>
#include <ole2.h>
#include <shlguid.h>
#include <servprov.h>
#include <memory>
#include <objbase.h>
#include <shobjidl.h>
#include <sddl.h>
#include <shlobj.h>
#include <utility>
#include <shellapi.h>
#include <dwmapi.h>
#include <wincodec.h>
#include <cwchar>
#include <cstdlib>
#include <string>
#if __has_include(<windhawk_tool_mod.h>)
#define WT_NATIVE_TOOL 1
#include <windhawk_tool_mod.h>
#else
#define WT_NATIVE_TOOL 0
#endif

namespace {
struct Info {
    bool taskManager = false;
    DWORD pid = 0, tid = 0;
    HWND owner = nullptr;
    bool shell = false, dialog = false, tool = false, blocked =
        false, top = false;
    bool minimized = false, maximized = false, resizable = false, known = false;
    DWORD cloak = 0, integrity = 0, queryError = 0;
    PCWSTR reason = L"ok";
    DWORD styleError = 0, boundsError = 0, imageError = 0;
    HRESULT cloakResult = S_OK;
    RECT rect{};
    UINT dpi = 0;
    std::wstring app, cls, executable;
};

const wchar_t* Classify(const Info& x) {
    if (x.shell)
        return L"shell";
    if (x.dialog)
        return L"dialog";
    if (x.owner)
        return L"owned";
    if (x.tool)
        return L"tool";
    if (x.cloak)
        return L"cloaked";
    if (x.blocked)
        return L"disabled";
    if (!x.known) {
        if (!wcscmp(x.reason, L"high-or-system") ||
            !wcscmp(x.reason, L"below-medium"))
            return L"excluded-integrity";
        return L"unknown";
    }
    if (x.top)
        return L"topmost";
    if (x.minimized)
        return L"minimized";
    if (x.maximized)
        return L"maximized";
    if (!x.resizable)
        return L"fixed";
    return L"candidate";
}

HANDLE stopEvent, readyEvent, worker, settingsEvent;
bool started;
// A live worker may still be executing mod code. Diagnose a slow exit without
// detaching the thread or unloading the DLL underneath it.
void JoinWorker(HANDLE handle, PCWSTR name) {
    if (WaitForSingleObject(handle, 3000) == WAIT_TIMEOUT) {
        Wh_Log(L"still waiting for %ls shutdown", name);
        WaitForSingleObject(handle, INFINITE);
    }
}

DWORD IntegrityOf(HANDLE process, Info& x) {
    HANDLE token = nullptr;
    if (!OpenProcessToken(process, TOKEN_QUERY, &token)) {
        x.queryError = GetLastError();
        x.reason = L"open-token";
        return 0;
    }
    alignas(TOKEN_MANDATORY_LABEL) BYTE data[sizeof(TOKEN_MANDATORY_LABEL) +
        SECURITY_MAX_SID_SIZE]{};
    DWORD size = 0, level = 0;
    if (GetTokenInformation(token, TokenIntegrityLevel, data,
        sizeof(data), &size)) {
        PSID sid = reinterpret_cast<TOKEN_MANDATORY_LABEL *>(data)->Label.Sid;
        if (IsValidSid(sid)) {
            BYTE n = *GetSidSubAuthorityCount(sid);
            if (n)
                level = *GetSidSubAuthority(sid, n - 1);
        }
        if (!IsValidSid(sid) || !*GetSidSubAuthorityCount(sid))
            x.reason = L"invalid-integrity-sid";
    } else {
        x.queryError = GetLastError();
        x.reason = L"token-info";
    }
    CloseHandle(token);
    return level;
}

DWORD observerLevel = 0;
bool observerUIAccess = false;
bool SystemTaskManager(PCWSTR path) {
    wchar_t dir[MAX_PATH]{};
    UINT n = GetSystemDirectoryW(dir, MAX_PATH);
    return n && n < MAX_PATH && !_wcsicmp(path,
        (std::wstring(dir) + L"\\Taskmgr.exe").c_str());
}

bool ElevatedManager(const Info& x) {
    // Inspect verifies the executable path. Windows still decides whether
    // ordinary window positioning and activation requests are permitted.
    return x.taskManager && x.cls == L"TaskManagerWindow" &&
        x.integrity == SECURITY_MANDATORY_HIGH_RID;
}

PCWSTR EligibilityReason(const Info& x, bool style, bool bounds) {
    if (ElevatedManager(x) && observerLevel < x.integrity && !observerUIAccess)
        return L"uiaccess-host-required";
    if (x.integrity >= SECURITY_MANDATORY_HIGH_RID && !ElevatedManager(x)) {
        return L"high-or-system";
    }
    if (x.integrity < SECURITY_MANDATORY_MEDIUM_RID)
        return L"below-medium";
    if (!style || x.styleError)
        return L"style";
    if (!bounds)
        return L"bounds";
    if (FAILED(x.cloakResult))
        return L"dwm-cloak";
    if (!x.dpi)
        return L"dpi";
    if (x.app == L"?")
        return L"image";
    return L"ok";
}

bool Inspect(HWND h, Info& x, std::wstring* image = nullptr,
    const Info* dragIdentity = nullptr) {
    x.tid = GetWindowThreadProcessId(h, &x.pid);
    if (!x.tid || x.pid == GetCurrentProcessId() || !IsWindowVisible(h) ||
        GetAncestor(h, GA_ROOT) != h)
        return false;
    wchar_t cls[256]{};
    if (!GetClassNameW(h, cls, 256))
        return false;
    x.cls = cls;
    x.owner = GetWindow(h, GW_OWNER);
    SetLastError(0);
    LONG_PTR style = GetWindowLongPtrW(h, GWL_STYLE);
    if (!style)
        x.styleError = GetLastError();
    if (style & WS_CHILD)
        return false;
    SetLastError(0);
    LONG_PTR ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
    if (!ex && !x.styleError)
        x.styleError = GetLastError();
    x.shell = h == GetShellWindow() || x.cls == L"Shell_TrayWnd" || x.cls ==
        L"Shell_SecondaryTrayWnd" || x.cls == L"Progman" || x.cls == L"WorkerW";
    x.dialog = x.cls == L"#32770";
    x.tool = (ex & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) != 0;
    x.top = (ex & WS_EX_TOPMOST) != 0;
    x.blocked = !IsWindowEnabled(h);
    x.resizable = (style & WS_THICKFRAME) != 0;
    x.minimized = IsIconic(h) != FALSE;
    x.maximized = IsZoomed(h) != FALSE;
    x.dpi = GetDpiForWindow(h);
    bool bounds = GetWindowRect(h, &x.rect) != FALSE;
    if (!bounds)
        x.boundsError = GetLastError();
    x.cloakResult = DwmGetWindowAttribute(h, DWMWA_CLOAKED, &x.cloak,
        sizeof(x.cloak));
    x.app = L"?";
    // During continuous movement reuse only the stable process metadata.
    // Recheck the live window, class, styles, state and bounds every time.
    if (dragIdentity && !image && dragIdentity->pid == x.pid &&
        dragIdentity->tid == x.tid && dragIdentity->cls == x.cls &&
        dragIdentity->integrity < SECURITY_MANDATORY_HIGH_RID) {
        x.app = dragIdentity->app;
        x.integrity = dragIdentity->integrity;
        x.taskManager = dragIdentity->taskManager;
    } else {
        HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, x.pid);
        if (p) {
            wchar_t path[1024]{};
            DWORD n = 1024;
            if (QueryFullProcessImageNameW(p, 0, path, &n)) {
                auto last = wcsrchr(path, L'\\');
                x.app = last ? last + 1 : path;
                x.taskManager = !_wcsicmp(x.app.c_str(), L"Taskmgr.exe") &&
                    SystemTaskManager(path);
                x.executable = path;
                if (image)
                    *image = path;
            } else
                x.imageError = GetLastError();
            x.integrity = IntegrityOf(p, x);
            CloseHandle(p);
        } else {
            x.queryError = GetLastError();
            x.reason = L"open-process";
        }
    }
    if (!wcscmp(x.reason, L"ok")) {
        x.reason = EligibilityReason(x, style != 0, bounds);
        x.known = !wcscmp(x.reason, L"ok");
    }
    DWORD pid = 0;
    return GetWindowThreadProcessId(h, &pid) == x.tid && pid == x.pid;
}

struct Member {
    HWND h = nullptr;
    Info initial;
};

constexpr int markKey = 0x4510, switchKey = markKey + 1,
    releaseKey = markKey + 2;

bool SameIdentity(const Info& x, const Info& y) {
    return x.pid == y.pid && x.tid == y.tid && x.cls == y.cls && x.app == y.app;
}

bool NormalBounds(HWND h, const Info& x) {
    MONITORINFO m{};
    m.cbSize = sizeof(m);
    if (!GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTONULL), &m))
        return false;
    auto r = x.rect;
    if (r.right - r.left < 160 || r.bottom - r.top < 100 ||
        r.top < m.rcWork.top - 12 || r.top > m.rcWork.bottom - 40 ||
        r.right < m.rcWork.left + 80 || r.left > m.rcWork.right - 80)
            return false;
    return !(r.left <= m.rcMonitor.left && r.top <= m.rcMonitor.top &&
        r.right >= m.rcMonitor.right && r.bottom >= m.rcMonitor.bottom);
}

bool Usable(HWND h, Info& x) {
    if (!h || !Inspect(h, x))
        return false;
    if (wcscmp(Classify(x), L"candidate") || IsHungAppWindow(h))
        return false;
    if (x.cls == L"Windows.UI.Core.CoreWindow" || x.cls == L"#32768" ||
        (!_wcsicmp(x.app.c_str(), L"explorer.exe") &&
        x.cls != L"CabinetWClass"))
        return false;
    return NormalBounds(h, x);
}

bool Current(const Member& m, Info& now) {
    return Usable(m.h, now) && SameIdentity(m.initial, now);
}

bool Compatible(HWND a, const Info& x, HWND b, const Info& y) {
    auto mon = MonitorFromWindow(a, MONITOR_DEFAULTTONULL);
    return a != b && mon && mon == MonitorFromWindow(b, MONITOR_DEFAULTTONULL)
        && x.dpi == y.dpi && (x.integrity == y.integrity ||
        (ElevatedManager(x) && y.integrity == SECURITY_MANDATORY_MEDIUM_RID) ||
        (ElevatedManager(y) && x.integrity == SECURITY_MANDATORY_MEDIUM_RID));
}

bool Place(HWND h, const RECT& r) {
    return SetWindowPos(h, nullptr, r.left, r.top, r.right - r.left,
        r.bottom - r.top, SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE |
        SWP_ASYNCWINDOWPOS) != FALSE;
}

constexpr wchar_t stripClass[] = L"Nami.WindowTabs.F28.0";
// The controller stays hidden. Each group keeps its own visible window across focus changes.
HWND controller, strip, displayed, pending;
constexpr UINT focusNotice = WM_APP + 91;
ULONGLONG requestedAt;
int hover = -1;
HWND pressed = nullptr;
UINT scale = 96;
PCWSTR lastState = L"";
bool paintLogged = false;

struct Options {
    int dividerWidth = 7, dividerIdle = 0, dividerHover = 73;
    COLORREF dividerLight = RGB(0, 95, 184), dividerDark = RGB(96, 205, 255);
    bool hoverOutline = false;
    COLORREF hoverTone[2][2] = {{0xffffffffu, 0xffffffffu}, {0xffffffffu,
        0xffffffffu}};
    bool browserBadge = true;
    bool attentionIndicators = true;
    bool audioIndicators = true;
    bool dataSwitch = true, folderIcons = false, browserIcons = true;
    UINT dataDelay = 200;
    int transparency = 0;
    bool followWindows = false, mica = true, manualLight = true;
    COLORREF day = RGB(227, 232, 238), night = RGB(32, 32, 34);
    bool reopen = true;
    bool session = false;
    bool resizeStrip = true;
    bool previews = true;
    bool autoRules = false, makeGroups = false, sameApp = false;
    int previewDelay = 375;
    bool autoExplorer = true, nativeExplorer = true;
    bool reduceShadows = false;
    bool pills = true;
    int railWidth = 190;
    int width = 220, height = 38, radius = 8, textSize = 12, sideInset = 1;
    bool groupLeft = false, groupX = true, closeGroup = false, plus = true;
    bool iconPills = false;
    bool icons = true, titles = true, close = true, light = true, wheel = true;
}

opt;
std::atomic<bool> dirty{true};
// No desktop capture. Decode a small sample of the user's local wallpaper
// only on first use and after a wallpaper change, never during painting.
bool tintDirty = true;
COLORREF wallpaperColor = RGB(128, 142, 152);
bool SampleWallpaper(COLORREF& result) {
    wchar_t file[MAX_PATH]{};
    if (!SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, file, 0) ||
        !file[0] || file[1] != L':' || file[2] != L'\\')
        return false;
    wchar_t root[] = {file[0], L':', L'\\', 0};
    if (GetDriveTypeW(root) != DRIVE_FIXED)
        return false;
    IWICImagingFactory* factory = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* convert = nullptr;
    constexpr UINT n = 16;
    BYTE pixels[n * n * 4]{};
    UINT width = 0, height = 0;
    bool ok = SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory,
        nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) &&
        SUCCEEDED(factory->CreateDecoderFromFilename(file, nullptr,
        GENERIC_READ, WICDecodeMetadataCacheOnDemand, &decoder)) &&
        SUCCEEDED(decoder->GetFrame(0, &frame)) &&
        SUCCEEDED(frame->GetSize(&width, &height)) && width &&
        height && ULONGLONG(width) * height <= 64000000 &&
        SUCCEEDED(factory->CreateBitmapScaler(&scaler)) &&
        SUCCEEDED(scaler->Initialize(frame, n,
        n, WICBitmapInterpolationModeFant)) &&
        SUCCEEDED(factory->CreateFormatConverter(&convert)) &&
        SUCCEEDED(convert->Initialize(scaler, GUID_WICPixelFormat32bppBGRA,
        WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)) &&
        SUCCEEDED(convert->CopyPixels(nullptr, n * 4, sizeof(pixels), pixels));
    if (convert)
        convert->Release();
    if (scaler)
        scaler->Release();
    if (frame)
        frame->Release();
    if (decoder)
        decoder->Release();
    if (factory)
        factory->Release();
    if (!ok)
        return false;
    unsigned red = 0, green = 0, blue = 0;
    for (UINT i = 0; i < n * n; i++) {
        red += pixels[i * 4 + 2];
        green += pixels[i * 4 + 1];
        blue += pixels[i * 4];
    }
    result = RGB(red / (n * n), green / (n * n), blue / (n * n));
    return true;
}

void RefreshTint() {
    if (!opt.mica || !tintDirty)
        return;
    tintDirty = false;
    if (!SampleWallpaper(wallpaperColor)) {
        DWORD argb = 0;
        BOOL opaque = FALSE;
        wallpaperColor = SUCCEEDED(DwmGetColorizationColor(&argb, &opaque)) ?
            RGB((argb >> 16) & 255, (argb >> 8) & 255, argb & 255) :
            GetSysColor(COLOR_BACKGROUND);
    }
}

COLORREF TintBlend(COLORREF sample, bool light) {
    auto channel = [light](int value) {
        return light ? (251 * 84 + value * 16 + 50) / 100 :
            (24 * 88 + value * 12 + 50) / 100;
    };
    return RGB(channel(GetRValue(sample)), channel(GetGValue(sample)),
        channel(GetBValue(sample)));
}

ULONGLONG nextThemeCheck = 0;
bool WindowsLight(bool fallback) {
    DWORD value = 0, bytes = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
        &bytes) != ERROR_SUCCESS)
        return fallback;
    return value != 0;
}

void ResolveTheme() {
    opt.light = opt.followWindows ? WindowsLight(opt.manualLight) :
        opt.manualLight;
    nextThemeCheck = GetTickCount64() + 2000;
}

COLORREF StripTint(PCWSTR text, COLORREF fallback) {
    if (!text)
        return fallback;
    if (*text == L'#')
        ++text;
    if (wcslen(text) != 6)
        return fallback;
    unsigned n = 0;
    for (; *text; ++text) {
        wchar_t c = *text;
        int v = c >= L'0' && c <= L'9' ? c - L'0' : c >= L'a' &&
            c <= L'f' ? c - L'a' + 10 :
              c >= L'A' && c <= L'F' ? c - L'A' + 10 : -1;
        if (v < 0)
            return fallback;
        n = n * 16 + v;
    }
    return RGB(n >> 16, (n >> 8) & 255, n & 255);
}

void ReadOptions() {
    auto number = [](PCWSTR key, int lo, int hi) {
        int n = Wh_GetIntSetting(key);
        return n < lo ? lo : n > hi ? hi : n;
    };
    auto color = [](PCWSTR key, COLORREF fallback) {
        auto raw = Wh_GetStringSetting(key);
        auto value = StripTint(raw, fallback);
        if (raw)
            Wh_FreeStringSetting(raw);
        return value;
    };
    opt.dividerWidth = number(L"SplitDivider.Width", 3, 15);
    opt.dividerIdle = number(L"SplitDivider.IdleOpacity", 0, 100);
    opt.dividerHover = number(L"SplitDivider.HoverOpacity", 0, 100);
    opt.dividerLight = color(L"SplitDivider.LightColor", RGB(0, 95, 184));
    opt.dividerDark = color(L"SplitDivider.DarkColor", RGB(96, 205, 255));
    opt.day = color(L"Appearance.LightStripColor", RGB(227, 232, 238));
    opt.night = color(L"Appearance.DarkStripColor", RGB(32, 32, 34));
    opt.hoverOutline = Wh_GetIntSetting(L"TabHover.OutlineOnly") != 0;
    opt.hoverTone[0][0] = color(L"TabHover.DarkBackground", 0xffffffffu);
    opt.hoverTone[0][1] = color(L"TabHover.LightBackground", 0xffffffffu);
    opt.hoverTone[1][0] = color(L"TabHover.DarkOutline", 0xffffffffu);
    opt.hoverTone[1][1] = color(L"TabHover.LightOutline", 0xffffffffu);
    opt.reopen = Wh_GetIntSetting(L"Buttons.ReopenButton") != 0;
    opt.autoRules = Wh_GetIntSetting(L"Grouping.AutomaticRules") != 0;
    opt.makeGroups = Wh_GetIntSetting(L"Grouping.CreateGroups") != 0;
    opt.sameApp = Wh_GetIntSetting(L"Grouping.SameAppFallback") != 0;
    opt.session = Wh_GetIntSetting(L"RememberSession") != 0;
    opt.resizeStrip = Wh_GetIntSetting(L"Interaction.StripResize") != 0;
    opt.previews = Wh_GetIntSetting(L"Interaction.LivePreviews") != 0;
    opt.previewDelay = number(L"Interaction.PreviewDelay", 0, 2000);
    opt.nativeExplorer = Wh_GetIntSetting(L"Grouping.NativeExplorerTabs") != 0;
    opt.autoExplorer = Wh_GetIntSetting(L"Grouping.AutoGroupExplorer") != 0;
    opt.plus = Wh_GetIntSetting(L"Buttons.ShowPlus") != 0;
    opt.groupLeft = Wh_GetIntSetting(L"Buttons.GroupXOnRight") == 0;
    opt.groupX = Wh_GetIntSetting(L"Buttons.ShowGroupX") != 0;
    opt.closeGroup = Wh_GetIntSetting(L"Buttons.CloseGroupWindows") != 0;
    opt.reduceShadows = Wh_GetIntSetting(L"Appearance.ReduceStackedShadows") !=
        0;
    opt.pills = Wh_GetIntSetting(L"Tabs.PillTabs") != 0;
    opt.sideInset = number(L"Layout.SideInset", 0, 3);
    opt.radius = number(L"Layout.CornerRadius", 0, 16);
    opt.width = number(L"Layout.TabWidth", 96, 320);
    opt.railWidth = number(L"Layout.SidebarWidth", 128, 320);
    opt.height = number(L"Layout.StripHeight", 24, 48);
    opt.textSize = number(L"Layout.TabTextSize", 10, 24);
    int needed = (opt.textSize * 4 + 2) / 3 + 10;
    if (opt.height < needed)
        opt.height = needed;
    opt.dataSwitch = Wh_GetIntSetting(L"Interaction.DragHoverSwitch") != 0;
    opt.dataDelay = number(L"Interaction.DragHoverDelay", 150, 2000);
    opt.folderIcons = Wh_GetIntSetting(L"Indicators.FolderTabIcons") != 0;
    opt.attentionIndicators =
        Wh_GetIntSetting(L"Indicators.AttentionIndicators") != 0;
    opt.audioIndicators = Wh_GetIntSetting(L"Indicators.AudioIndicators") != 0;
    opt.browserBadge = Wh_GetIntSetting(L"Indicators.BrowserIconBadge") != 0;
    opt.browserIcons = Wh_GetIntSetting(L"Indicators.BrowserTabIcons") != 0;
    opt.iconPills = Wh_GetIntSetting(L"Tabs.IconOnlyTabs") != 0;
    opt.icons = Wh_GetIntSetting(L"Tabs.ShowIcons") != 0;
    opt.titles = Wh_GetIntSetting(L"Tabs.WindowTitles") != 0;
    opt.close = Wh_GetIntSetting(L"Tabs.CloseButtons") != 0;
    opt.manualLight = Wh_GetIntSetting(L"Appearance.LightTheme") != 0;
    opt.followWindows = Wh_GetIntSetting(L"Appearance.FollowWindowsTheme") != 0;
    opt.transparency = number(L"Appearance.StripTransparency", 0, 90);
    opt.mica = Wh_GetIntSetting(L"Appearance.MicaStrip") != 0;
    ResolveTheme();
    opt.wheel = Wh_GetIntSetting(L"Interaction.WheelSwitch") != 0;
}

int wheelDelta = 0, hotClose = -1;
HWND closeDown = nullptr;
bool revealX = false, pressX = false;
HWND undoDown = nullptr;
void HideDivider();
void ReleaseStripLayer();
void HideStrip() {
    ReleaseStripLayer();
    HideDivider();
    revealX = pressX = false;
    closeDown = nullptr;
    hotClose = -1;
    wheelDelta = 0;
    if (strip && strip != controller && IsWindowVisible(strip))
        ShowWindow(strip, SW_HIDE);
    pressed = nullptr;
    displayed = nullptr;
    hover = -1;
}

void Confirm(HWND fg) {
    if (!pending)
        return;
    auto elapsed = GetTickCount64() - requestedAt;
    if (fg != pending && elapsed < 750)
        return;
    Wh_Log(L"activation target=%p confirmed=%d elapsedMs=%llu", (void*) pending,
        fg == pending, (unsigned long long) elapsed);
    pending = nullptr;
}

int CornerDepth(UINT dpi) {
    return MulDiv(8, dpi, 96);
}

int CornerSpan(int depth, int y) {
    // Round to the nearest pixel so the curve ends without a thin vertical spur.
    int v = depth - y;
    int x = 0;
    while ((x + 1) * (x + 1) + v * v <= depth * depth)
        ++x;
    if ((2 * x + 1) * (2 * x + 1) <= 4 * (depth * depth - v * v))
        ++x;
    return depth - x;
}

bool Layout(const RECT& frame, const RECT& work, UINT dpi, RECT& out) {
    LONG height = MulDiv(opt.height, dpi, 96);
    LONG x = frame.left > work.left ? frame.left : work.left;
    LONG end = frame.right < work.right ? frame.right : work.right;
    // DWM includes a thin transparent border on restored windows. Trim only
    // exposed sides, preserving full width at the monitor's work area edges.
    if (frame.left > work.left)
        x += opt.sideInset;
    if (frame.right < work.right)
        end -= opt.sideInset;
    if (end - x < MulDiv(64, dpi, 96) || height <= 0)
        return false;
    LONG y = frame.top - height;
    if (y < work.top)
        y = work.top;
    if (y + height > work.bottom)
        return false;
    out = {x, y, end, y + height + 1 + CornerDepth(dpi)};
    return true;
}

RECT RoomForBar(RECT outer, const RECT& frame, const RECT& work,
    UINT dpi, bool zoom) {
    LONG dy = work.top + MulDiv(opt.height, dpi, 96) - frame.top;
    if (dy <= 0)
        return outer;
    LONG room = work.bottom - frame.bottom;
    outer.top += dy;
    if (!zoom && room > 0)
        outer.bottom += dy < room ? dy : room;
    return outer;
}

void PauseStrip(PCWSTR state, DWORD error = 0) {
    HideStrip();
    if (wcscmp(state, lastState)) {
        Wh_Log(L"hidden reason=%ls error=%lu fg=%p", state, error,
            (void*) GetForegroundWindow());
        lastState = state;
    }
}

constexpr int maxTabs = 16, maxGroups = 16;
constexpr unsigned maxMembers = maxTabs * maxGroups;
enum class TabStyle : unsigned {
    Default, Icon, Full
};
// Fractions of the entire group width in ten-thousandths.
constexpr int splitUnit = 10000, halfSplit = splitUnit / 2,
    minSplit = splitUnit / 5;
struct Tab {
    int rowSide = 0, rowRatio = halfSplit;
    LONG seamTop = 0, seamBottom = 0;
    int splitRatio = halfSplit;
    TabStyle style = TabStyle::Default;
    bool pinned = false;
    bool attention = false;
    std::wstring lastFolder;
    int pane = 0;
    LONG seamLeft = 0, seamRight = 0;
    RECT offset{};
    LONG shadowInset = 0;
    bool shadowRefused = false, expandingShadow = false;
    ULONGLONG closeHoldUntil = 0;
    ULONGLONG closeDeadline = 0;
    bool shadowRetried = false;
    RECT shadowRefusedAt{};
    ULONGLONG retryShadowAfter = 0;
    std::wstring alias;
    RECT beforeZoom{}, reservedZoom{}, lastAttempt{};
    ULONGLONG adjustedAt = 0;
    int attempts = 0;
    Member member;
    RECT managed{}, blockedAt{};
    bool closed = false, waiting = false, blocked = false, restore = false;
    ULONGLONG sent = 0, wordHiddenAt = 0, missingAt = 0;
    bool unavailable = false, catchUp = false, asleep = false;
    UINT sourceDpi = 0;
    int stateCmd = 0;
    ULONGLONG stateSent = 0, motionChecked = 0;
};
struct HoverStyle {
    int mode = -1; // Follow settings, filled, or outline only.
    unsigned tone[2][2] = {{0xffffffffu, 0xffffffffu}, {0xffffffffu,
        0xffffffffu}};
    int opacity[2][2] = {{100, 100}, {100, 100}};
};
struct Group {
    HWND third = nullptr, fourth = nullptr;
    int rowRatio = halfSplit;
    int splitRatio = halfSplit;
    int closeAllCount = 0;
    ULONGLONG shadowHoldUntil = 0, resizeSample = 0;
    HoverStyle hoverStyle;
    TabStyle tabDefault = TabStyle::Default;
    HWND fixed = nullptr, other = nullptr;
    int fixedSide = 0, vertical = 0;
    LONG hoverInset = 0;
    int customAlpha[2] = {-1, -1}, inkOpacity[2] = {100, 100};
    unsigned customInk[2] = {0xffffffffu, 0xffffffffu};
    unsigned stripTint[2] = {0xffffffffu, 0xffffffffu};
    bool iconsOnly = false, expanded = false, tabList = false,
        followPane = false;
    bool fixedPartner = false;
    unsigned color = 0;
    ULONGLONG lastActive = 0;
    std::wstring name;
    bool locked = false;
    Tab tabs[maxTabs];
    int count = 0;
    RECT shared{}, sample{}, cachedFrame{}, cachedBounds{};
    HWND sampled = nullptr, lead = nullptr;
    bool zoom = false, sleeping = false;
    ULONGLONG sleepAt = 0, wakeUntil = 0;
    int Index(HWND h) const {
        for (int i = 0; i < count; ++i)
            if (tabs[i].member.h == h)
                return i;
        return -1;
    }
};
bool ExplorerFolder(const Info& x);
LONG RailWidth(UINT dpi) {
    return MulDiv(opt.railWidth, dpi, 96);
}

LONG ReservedWidth(const Group& g, UINT dpi) {
    return g.iconsOnly && !g.expanded ? LONG(MulDiv(42, dpi, 96)) :
        RailWidth(dpi);
}

RECT ReserveBar(const Group& g, RECT outer, const RECT& frame, const RECT& work,
    UINT dpi, bool zoom) {
    if (!g.vertical)
        return RoomForBar(outer, frame, work, dpi, zoom);
    LONG width = ReservedWidth(g, dpi);
    if (g.vertical == 1) {
        LONG d = work.left + width - frame.left;
        if (d > 0) {
            outer.left += d;
            if (!zoom)
                outer.right += (std::max)(LONG(0),
                    (std::min)(d, work.right - frame.right));
        }
    } else {
        LONG d = frame.right + width - work.right;
        if (d > 0) {
            outer.right -= d;
            if (!zoom)
                outer.left -= (std::max)(LONG(0),
                    (std::min)(d, frame.left - work.left));
        }
    }
    return outer;
}

// Calculate the maximized frame from the monitor on every pass. Only keep
// native overscan outside the work area, never a previous strip reservation.
RECT ZoomBase(RECT outer, const RECT& work, UINT dpi) {
    LONG limit = MulDiv(24, dpi, 96);
    auto border = [limit](LONG n) {
        return n > 0 && n <= limit ? n : LONG(0);
    };
    RECT r = work;
    r.left -= border(work.left - outer.left);
    r.right += border(outer.right - work.right);
    r.bottom += border(outer.bottom - work.bottom);
    r.top -= border(work.top - outer.top);
    return r;
}

RECT ZoomContent(const Group& g, RECT r, UINT dpi) {
    if (g.vertical == 1)
        r.left += ReservedWidth(g, dpi);
    else if (g.vertical == 2)
        r.right -= ReservedWidth(g, dpi);
    else
        r.top += MulDiv(opt.height, dpi, 96);
    return r;
}

bool GroupBar(const Group& g, RECT f, const RECT& work, UINT dpi, RECT& out) {
    if (!g.vertical)
        return Layout(f, work, dpi, out);
    LONG reserve = ReservedWidth(g, dpi);
    LONG w = reserve;
    LONG x = g.vertical == 1 ? f.left - reserve : f.right + reserve - w;
    // Never push the sidebar across native content to keep it on screen.
    // If a minimum size prevents reservation, clip at the work area instead.
    LONG visibleEnd = (std::min)(work.right, x + w);
    x = (std::max)(work.left, x);
    w = visibleEnd - x;
    if (w < MulDiv(32, dpi, 96))
        return false;
    LONG top = (std::max)(f.top, work.top), bottom =
        (std::min)(f.bottom, work.bottom);
    if (f.top > work.top)
        top += opt.sideInset;
    if (f.bottom < work.bottom)
        bottom -= opt.sideInset;
    if (bottom - top < MulDiv(72, dpi, 96) || w > work.right - work.left)
        return false;
    LONG tail = CornerDepth(dpi) + 1;
    out = {x - (g.vertical == 2 ? tail : 0), top,
        x + w + (g.vertical == 1 ? tail : 0), bottom};
    return true;
}

int PinCount(const Group& g) {
    int i = 0;
    while (i < g.count && g.tabs[i].pinned)
        ++i;
    return i;
}

void TogglePin(Group& g, int index) {
    if (g.locked || index < 0 || index >= g.count || g.tabs[index].closed)
        return;
    int boundary = PinCount(g);
    auto& t = g.tabs[index];
    t.pinned = !t.pinned;
    if (t.pinned)
        std::rotate(g.tabs + boundary, g.tabs + index, g.tabs + index + 1);
    else
        std::rotate(g.tabs + index, g.tabs + index + 1, g.tabs + boundary);
    g.sampled = nullptr;
}

Group groups[maxGroups];
Member mark;
Group* FindGroup(HWND h) {
    if (h)
        for (auto& g : groups)
            if (g.Index(h) >= 0)
                return &g;
    return nullptr;
}

int Id(const Group& g) {
    return static_cast<int>(&g - groups) + 1;
}

bool AnyGroups() {
    for (auto& g : groups)
        if (g.count)
            return true;
    return false;
}

// Stored group coordinates use the first member's outer rectangle. Translate
// each restored window's invisible resize borders only at the Win32 boundary.
RECT ShiftEdges(RECT r, const RECT& d, int sign = 1) {
    r.left += sign * d.left;
    r.right += sign * d.right;
    r.top += sign * d.top;
    r.bottom += sign * d.bottom;
    return r;
}

// Logical group bounds encompass both panes. Native frames keep their own borders.
LONG SplitWidth(LONG width, int ratio) {
    return static_cast<LONG>(static_cast<LONGLONG>(width) * ratio / splitUnit);
}

// Signed sides: -1 left, +1 right, -2 top, +2 bottom. The strip's own
// orientation is independent of the direction in which windows are split.
bool Stacked(int side) {
    return side == -2 || side == 2;
}

LONG SplitExtent(const RECT& r, int side) {
    return Stacked(side) ? r.bottom - r.top : r.right - r.left;
}

int ClampSplit(const RECT& bounds, int ratio, UINT dpi, int side = 1) {
    const LONG width = SplitExtent(bounds, side);
    if (width <= 0)
        return halfSplit;
    const int minimum = (std::clamp)(MulDiv(MulDiv(Stacked(side) ? 180 : 300,
        dpi, 96), splitUnit, width), minSplit, halfSplit);
    return (std::clamp)(ratio, minimum, splitUnit - minimum);
}

RECT PaneBounds(const Tab& t, RECT r) {
    if (t.rowSide) {
        LONG mid = r.top + SplitWidth(r.bottom - r.top, t.rowRatio);
        if (t.rowSide < 0)
            r.bottom = mid - t.seamBottom;
        else
            r.top = mid - t.seamTop;
    }
    if (!t.pane)
        return r;
    const bool stacked = Stacked(t.pane);
    const LONG mid = (stacked ? r.top : r.left) + SplitWidth(SplitExtent(r,
        t.pane), t.splitRatio);
    if (t.pane < 0)
        (stacked ? r.bottom : r.right) = mid - t.seamRight;
    else
        (stacked ? r.top : r.left) = mid - t.seamLeft;
    return r;
}

// Keep the shadow inset separate from the native resize border and pane
// offsets. Dragging, saved layouts and size comparisons use full group bounds.
RECT ShadowBounds(RECT r, LONG inset) {
    r.left += inset;
    r.top += inset;
    r.right -= inset;
    r.bottom -= inset;
    return r;
}

RECT OuterAt(const Tab& t, RECT r) {
    return ShadowBounds(ShiftEdges(PaneBounds(t, r), t.offset), t.shadowInset);
}

RECT ExpandAxis(RECT r, const RECT& managed, int pane, int ratio,
    LONG start, LONG end) {
    if (!pane)
        return r;
    // Invert only the change in pane width. Reconstructing the entire width
    // from a rounded fraction would lose pixels on every move or switch.
    const bool stacked = Stacked(pane);
    const LONG previous = SplitExtent(managed, pane);
    const LONG left = SplitWidth(previous, ratio);
    const LONG expected = pane < 0 ? left - end : previous - left + start;
    const LONG delta = SplitExtent(r, pane) - expected;
    const int share = pane < 0 ? ratio : splitUnit - ratio;
    const LONGLONG scaled = static_cast<LONGLONG>(delta) * splitUnit;
    LONG width = previous + static_cast<LONG>((scaled +
        (delta < 0 ? -share / 2 : share / 2)) / share);
    // Pick a neighboring integer when rounding crossed a pixel boundary.
    const LONG part = SplitWidth(width, ratio);
    const LONG error = SplitExtent(r, pane) - (pane < 0 ? part - end :
        width - part + start);
    if (error)
        width += error > 0 ? 1 : -1;
    if (stacked) {
        if (pane < 0)
            r.bottom = r.top + width;
        else
            r.top = r.bottom - width;
    } else {
        if (pane < 0)
            r.right = r.left + width;
        else
            r.left = r.right - width;
    }
    return r;
}

RECT WholeBounds(const Tab& t, RECT r) {
    if (t.rowSide)
        r = ExpandAxis(r, t.managed, t.rowSide, t.rowRatio,
            t.seamTop, t.seamBottom);
    return ExpandAxis(r, t.managed, t.pane, t.splitRatio,
        t.seamLeft, t.seamRight);
}

RECT LogicalAt(const Tab& t, RECT r) {
    return WholeBounds(t, ShiftEdges(ShadowBounds(r, -t.shadowInset),
        t.offset, -1));
}

RECT WholeFrame(const Tab& t, RECT frame, const RECT& logical) {
    return ShiftEdges(frame, ShiftEdges(logical, PaneBounds(t, logical), -1));
}

RECT Borders(HWND h) {
    RECT outer{}, visible{};
    if (!GetWindowRect(h, &outer) || FAILED(DwmGetWindowAttribute(h,
        DWMWA_EXTENDED_FRAME_BOUNDS, &visible, sizeof(visible))))
        return {};
    auto d = ShiftEdges(visible, outer, -1);
    for (auto v : {
        d.left, d.top, d.right, d.bottom
    })
        if (v > 48 || v < -48)
            return {};
    return d;
}

void FitBorders(Tab& t, const Group& g, HWND base = nullptr) {
    t.shadowInset = 0;
    t.closeDeadline = 0;
    // A newly joined tab is independent until explicitly placed in a split.
    t.pane = 0;
    t.splitRatio = g.splitRatio;
    RECT reference{};
    if (g.count) {
        const auto& first = g.tabs[0];
        reference = ShiftEdges(Borders(first.member.h), first.offset);
    } else if (base)
        reference = Borders(base);
    t.seamLeft = Stacked(g.fixedSide) ? reference.top : reference.left;
    t.seamRight = (Stacked(g.fixedSide) ? reference.bottom :
        reference.right) - 1;
    t.rowSide = 0;
    t.rowRatio = g.rowRatio;
    t.seamTop = reference.top;
    t.seamBottom = reference.bottom - 1;
    t.offset = ShiftEdges(reference, Borders(t.member.h), -1);
}

bool ReadGroup(Group& g, Info* now) {
    static HWND lastUnavailable = nullptr;
    for (int i = 0; i < g.count; ++i) {
        auto& t = g.tabs[i];
        if (t.closed || !Current(t.member, now[i]) || (i &&
            !Compatible(g.tabs[0].member.h, now[0], t.member.h, now[i]))) {
            if (lastUnavailable != t.member.h) {
                lastUnavailable = t.member.h;
                Wh_Log(L"unavailable group=%d tab=%d app=%ls status=%ls reason=%ls err=%lu",
                    Id(g), i + 1, t.member.initial.app.c_str(),
                    Classify(now[i]), now[i].reason, now[i].queryError);
            }
            return false;
        }
        now[i].rect = LogicalAt(t, now[i].rect);
    }
    lastUnavailable = nullptr;
    return true;
}

bool Request(Tab& t, const RECT& goal, const Info* moving = nullptr) {
    if (t.closed)
        return false;
    t.sourceDpi = moving ? moving->dpi : GetDpiForWindow(t.member.h);
    RECT bounds = OuterAt(t, goal);
    // Keep real size changes on the original placement path, including any
    // pending resize. A translation needs no new client or nonclient layout.
    auto sameSize = [&](const RECT& r) {
        return goal.right - goal.left == r.right - r.left &&
            goal.bottom - goal.top == r.bottom - r.top;
    };
    bool translate = moving && sameSize(moving->rect) &&
        (!t.waiting || sameSize(t.managed));
    bool ok = translate ? SetWindowPos(t.member.h, nullptr, bounds.left,
        bounds.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER |
        SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS) != FALSE :
        Place(t.member.h, bounds);
    if (!ok) {
        DWORD err = GetLastError();
        if (t.member.initial.taskManager)
            Wh_Log(L"Task Manager placement denied err=%lu host=%lu",
                err, observerLevel);
        return false;
    }
    t.managed = goal;
    t.waiting = true;
    t.sent = GetTickCount64();
    t.blocked = false;
    return true;
}

// Initial admission and topology edits still use the stricter F5 checks.
// State transitions accept an existing member only after revalidating identity.
bool Live(const Tab& t, Info& x, const Info* dragIdentity = nullptr) {
    if (t.closed || !Inspect(t.member.h, x, nullptr, dragIdentity) ||
        !SameIdentity(t.member.initial, x) || !x.known ||
        x.integrity != t.member.initial.integrity || x.owner || x.shell ||
        x.dialog || x.tool || x.top || x.blocked || x.cloak || !x.resizable ||
        IsHungAppWindow(t.member.h))
        return false;
    if (!x.minimized && !x.maximized)
        x.rect = LogicalAt(t, x.rect);
    return x.minimized || x.maximized || NormalBounds(t.member.h, x);
}

// Resize every eligible native member together. Keep the outside edge of
// the rail stationary so expanding it cannot move it out from under the pointer.
RECT SidebarDelta(RECT r, int side, LONG d) {
    if (side == 1)
        r.left += d;
    if (side == 2)
        r.right -= d;
    return r;
}

bool ReflowSidebar(Group& g, RECT goal) {
    if (EqualRect(&goal, &g.shared))
        return true;
    if (!g.count || g.sleeping || g.zoom || goal.bottom <= goal.top)
        return false;
    UINT dpi = GetDpiForWindow(g.tabs[0].member.h);
    if (!dpi || goal.right - goal.left < MulDiv(g.fixed ? 800 : 320, dpi, 96))
        return false;
    Info info[maxTabs];
    for (int i = 0; i < g.count; i++) {
        auto& t = g.tabs[i];
        if (!Live(t, info[i]) || info[i].maximized || info[i].minimized ||
            (!t.waiting && !EqualRect(&info[i].rect, &g.shared)))
            return false;
    }
    for (int i = 0; i < g.count; i++)
        if (!Request(g.tabs[i], goal)) {
            for (int j = 0; j < i; j++)
                Request(g.tabs[j], g.shared);
            return false;
        }
    g.shared = goal;
    g.cachedBounds = {};
    g.sampled = nullptr;
    return true;
}

void ExpandSidebar(Group& g, bool expand, UINT dpi) {
    if (!g.iconsOnly || !g.vertical || expand == g.expanded || !dpi)
        return;
    if (expand && g.zoom && g.Index(GetForegroundWindow()) < 0)
        return;
    LONG delta = expand ? RailWidth(dpi) - MulDiv(42, dpi, 96) : -g.hoverInset;
    if (!g.zoom && delta) {
        RECT next = SidebarDelta(g.shared, g.vertical, delta);
        if (!ReflowSidebar(g, next))
            return;
    }
    g.hoverInset = expand && !g.zoom ? delta : 0;
    g.expanded = expand;
}

bool InSplit(const Group& g, HWND h) {
    return h && g.fixed && (h == g.fixed || h == g.other ||
        h == g.third || h == g.fourth);
}

// Slots are the anchor, opposite upper, opposite lower and anchor lower.
// Only explicit members receive pane geometry. Other tabs keep the full frame.
void AssignPanes(Group& g, HWND fixed, int side, HWND other, HWND third =
    nullptr, HWND fourth = nullptr) {
    g.third = third;
    g.fourth = fourth;
    if (!third)
        g.rowRatio = halfSplit;
    RECT ref{};
    if (fixed && g.count)
        ref = ShiftEdges(Borders(g.tabs[0].member.h), g.tabs[0].offset);
    if (!fixed)
        g.splitRatio = halfSplit;
    g.fixed = fixed;
    g.fixedSide = fixed ? side : 0;
    g.other = fixed ? other : nullptr;
    for (int i = 0; i < g.count; i++) {
        auto& t = g.tabs[i];
        t.shadowInset = 0;
        t.seamLeft = Stacked(side) ? ref.top : ref.left;
        // Share a single physical border pixel, independent of display scale.
        t.seamRight = (Stacked(side) ? ref.bottom : ref.right) - 1;
        t.splitRatio = g.splitRatio;
        HWND h = t.member.h;
        if (fixed && !g.other && h != fixed)
            g.other = h;
        const bool member = InSplit(g, h);
        t.pane = !member ? 0 : (h == fixed ||
            h == fourth ? g.fixedSide : -g.fixedSide);
        t.seamTop = ref.top;
        t.seamBottom = ref.bottom - 1;
        t.rowRatio = g.rowRatio;
        t.rowSide = !member || !third || (h == fixed && !fourth) ? 0 :
                    (h == third || h == fourth ? 2 : -2);
    }
    g.cachedBounds = {};
    g.sampled = nullptr;
}

// Grow the window sharing the departing pane's column. If only the
// stacked column survives, keep its row divider as the primary divider.
struct RemainingPanes {
    HWND anchor = nullptr, opposite = nullptr, lower = nullptr;
    int side = 0, ratio = halfSplit;
};
RemainingPanes WithoutPane(const Group& g, HWND leaving) {
    if (g.fourth) {
        if (leaving == g.fixed || leaving == g.fourth)
            return {leaving == g.fixed ? g.fourth : g.fixed, g.other, g.third,
                g.fixedSide, g.splitRatio};
        return {leaving == g.other ? g.third : g.other, g.fixed, g.fourth,
            -g.fixedSide, g.splitRatio};
    }
    if (leaving == g.fixed)
        return {g.other, g.third, nullptr, -2, g.rowRatio};
    return {g.fixed, leaving == g.other ? g.third : g.other, nullptr,
        g.fixedSide, g.splitRatio};
}

void RepairPanes(Group& g, bool collapse = false) {
    if (!g.fixed)
        return;
    if (!collapse && g.third) {
        // A close notification can retire more than one window at once.
        while (g.third) {
            HWND missing = nullptr;
            for (HWND h : {g.fixed, g.other, g.third, g.fourth}) {
                if (h && g.Index(h) < 0) {
                    missing = h;
                    break;
                }
            }
            if (!missing)
                return;
            auto next = WithoutPane(g, missing);
            g.splitRatio = next.ratio;
            AssignPanes(g, next.anchor, next.side, next.opposite, next.lower);
            if (g.Index(g.fixed) >= 0 && g.Index(g.other) >= 0 &&
                (!g.third || g.Index(g.third) >= 0))
                break;
        }
        if (g.Index(g.fixed) < 0 || g.Index(g.other) < 0)
            AssignPanes(g, nullptr, 0, nullptr);
    } else if (!collapse && g.Index(g.fixed) >= 0 && g.Index(g.other) >= 0) {
        return;
    } else {
        AssignPanes(g, nullptr, 0, nullptr);
    }
    for (int i = 0; i < g.count; i++) {
        auto& t = g.tabs[i];
        Info x;
        if (Live(t, x) && !x.maximized && !x.minimized)
            Request(t, g.shared);
        else
            t.catchUp = true;
    }
}

bool ChangeSplit(Group& g, HWND fixed, int side, HWND paired = nullptr,
    HWND third = nullptr, HWND fourth = nullptr) {
    if (third && (!fixed || !paired || Stacked(side) || g.Index(third) < 0 ||
        third == fixed || third == paired))
        return false;
    if (fourth && (!third || g.Index(fourth) < 0 || fourth == third ||
        fourth == fixed || fourth == paired))
        return false;
    if (g.locked || g.zoom || g.sleeping || g.count < 2 ||
        (fixed && g.Index(fixed) < 0))
        return false;
    Info info[maxTabs];
    if (!ReadGroup(g, info))
        return false;
    Group next = g;
    RECT goal = g.shared;
    const bool sameAxis = fixed && g.fixed &&
        Stacked(side) == Stacked(g.fixedSide);
    const bool retainRows = g.third && !third && side == -2 &&
        fixed == g.other && paired == g.third;
    if (retainRows)
        next.splitRatio = g.rowRatio;
    if (fixed && !retainRows && (!sameAxis || (third && !g.third))) {
        MONITORINFO m{};
        m.cbSize = sizeof(m);
        if (!GetMonitorInfoW(MonitorFromWindow(fixed,
            MONITOR_DEFAULTTONULL), &m))
            return false;
        // Fit the native panes into the remaining work area. A sidebar
        // belongs outside their shared frame, even on a negative-origin monitor.
        RECT area = m.rcWork;
        if (g.vertical)
            area = SidebarDelta(area, g.vertical,
                ReservedWidth(g, info[0].dpi));
        const bool stacked = Stacked(side);
        if ((stacked || third) && !g.vertical)
            area.top += MulDiv(opt.height, info[0].dpi, 96);
        LONG available = SplitExtent(area, side);
        if (available < (stacked ? 240 : 320) || area.right - area.left < 160)
            return false;
        LONG need = (std::min)(LONG(MulDiv(stacked ? 560 : 900, info[0].dpi,
            96)), available);
        if (third) {
            LONG room = area.bottom - area.top;
            if (room < MulDiv(360, info[0].dpi, 96) ||
                available < MulDiv(600, info[0].dpi, 96))
                return false;
            LONG height = (std::clamp)(goal.bottom - goal.top,
                (std::min)(room, LONG(MulDiv(640, info[0].dpi, 96))), room);
            goal.top = (std::clamp)(goal.top, area.top, area.bottom - height);
            goal.bottom = goal.top + height;
            // Preserve the existing horizontal divider when a stacked
            // pair becomes one column of a three-pane layout.
            const int rows = Stacked(g.fixedSide) ? g.splitRatio : g.rowRatio;
            next.rowRatio = ClampSplit(goal, rows, info[0].dpi, 2);
        } else if (stacked) {
            LONG height = (std::clamp)(goal.bottom - goal.top, need, available);
            goal.top = (std::clamp)(goal.top, area.top, area.bottom - height);
            goal.bottom = goal.top + height;
        }
        if (third || g.vertical || (!stacked &&
            goal.right - goal.left < need)) {
            LONG width = (std::min)(area.right - area.left,
                (std::max)(goal.right - goal.left, stacked ? 160L : need));
            goal.left = (std::clamp)(goal.left, area.left, area.right - width);
            goal.right = goal.left + width;
        }
        if (third && Stacked(g.fixedSide))
            next.splitRatio = halfSplit;
        else if (g.fixed)
            next.splitRatio = ClampSplit(goal, g.splitRatio, info[0].dpi, side);
    }
    if (paired && (!fixed || paired == fixed || g.Index(paired) < 0))
        return false;
    HWND other = paired ? paired : (g.lead != fixed ? g.lead : g.other);
    if (other == fixed || g.Index(other) < 0)
        other = nullptr;
    AssignPanes(next, fixed, side, other, third, fourth);
    next.shared = goal;
    for (int i = 0; i < g.count; i++) {
        auto& t = next.tabs[i];
        if (!Request(t, goal)) {
            for (int j = 0; j < i; j++)
                Place(g.tabs[j].member.h, OuterAt(g.tabs[j], info[j].rect));
            return false;
        }
    }
    g = std::move(next);
    return true;
}

bool LeavePane(Group& g, HWND leaving) {
    if (!InSplit(g, leaving) || g.locked || g.zoom || g.sleeping)
        return false;
    if (!g.third)
        return ChangeSplit(g, nullptr, 0);
    const auto next = WithoutPane(g, leaving);
    HWND focus = GetForegroundWindow();
    if (g.Index(focus) < 0)
        return false;
    // Keep the remaining split visible when the focused pane leaves.
    if (focus == leaving) {
        int i = g.Index(next.anchor);
        Info info;
        if (i < 0 || !Live(g.tabs[i], info) || info.minimized ||
            info.maximized || !SetForegroundWindow(next.anchor) ||
            GetForegroundWindow() != next.anchor)
            return false;
    }
    if (!ChangeSplit(g, next.anchor, next.side, next.opposite, next.lower)) {
        if (focus == leaving && GetForegroundWindow() == next.anchor)
            SetForegroundWindow(leaving);
        return false;
    }
    return true;
}

bool TilePanes(Group& g, HWND anchor, int count) {
    if (g.count < count || (count != 3 && count != 4) || g.Index(anchor) < 0)
        return false;
    HWND slots[4]{anchor};
    int used = 1;
    auto add = [&](HWND h) {
        if (!h || used == count || g.Index(h) < 0)
            return;
        for (int i = 0; i < used; ++i)
            if (slots[i] == h)
                return;
        slots[used++] = h;
    };
    add(g.lead);
    for (HWND h : {g.fixed, g.other, g.third, g.fourth})
        add(h);
    for (int i = 0; i < g.count && used < count; ++i)
        add(g.tabs[i].member.h);
    return used == count && ChangeSplit(g, anchor, -1, slots[1],
        slots[2], slots[3]);
}

bool SwapPanes(Group& g) {
    if (!g.fixed || !g.other || g.Index(g.other) < 0)
        return false;
    return ChangeSplit(g, g.fixed, -g.fixedSide, g.other, g.third, g.fourth);
}

// Only the two explicit replacement modes change membership on activation.
// Repeated refreshes of a standalone tab must never consume a pane.
void FollowPane(Group& g, HWND fg) {
    if ((!g.followPane && !g.fixedPartner) || !g.fixed || !InSplit(g, g.lead) ||
        InSplit(g, fg) || g.zoom || g.sleeping || GetForegroundWindow() != fg)
        return;
    HWND replaced = g.followPane ? g.lead : g.other;
    int old = g.Index(replaced), fresh = g.Index(fg);
    if (old < 0 || fresh < 0)
        return;
    Tab prev = g.tabs[old], next = g.tabs[fresh];
    Info a, b;
    if (!Live(prev, a) || !Live(next, b) || a.minimized || b.minimized ||
        a.maximized || b.maximized)
        return;
    std::swap(prev.pane, next.pane);
    std::swap(prev.rowSide, next.rowSide);
    if (!Request(next, g.shared))
        return;
    if (!Request(prev, g.shared)) {
        Request(g.tabs[fresh], g.shared);
        return;
    }
    g.tabs[old] = std::move(prev);
    g.tabs[fresh] = std::move(next);
    if (replaced == g.other)
        g.other = fg;
    else if (replaced == g.third)
        g.third = fg;
    else if (replaced == g.fourth)
        g.fourth = fg;
    else
        g.fixed = fg;
    g.cachedBounds = {};
}

void StackPair(Group& g, HWND fg) {
    if (!g.fixed || g.zoom || g.sleeping || GetForegroundWindow() != fg)
        return;
    if (!InSplit(g, fg))
        return;
    HWND above = fg;
    for (HWND peer : {g.fixed, g.other, g.third, g.fourth}) {
        if (!peer || peer == fg)
            continue;
        int i = g.Index(peer);
        if (i < 0 || g.tabs[i].unavailable || g.tabs[i].closed ||
            IsIconic(peer) || IsZoomed(peer))
            continue;
        if (GetWindow(peer, GW_HWNDPREV) != above)
            SetWindowPos(peer, above, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE |
                SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
        above = peer;
    }
}

bool StateRequest(Tab& t, int cmd) {
    if (t.closed)
        return false;
    auto now = GetTickCount64();
    if (t.stateCmd == cmd && now - t.stateSent < 1500)
        return false;
    t.stateCmd = cmd;
    t.stateSent = now;
    BOOL ok = ShowWindowAsync(t.member.h, cmd);
    Wh_Log(L"state app=%ls cmd=%d requested=%d", t.member.initial.app.c_str(),
        cmd, (int) ok);
    return ok != FALSE;
}

// A peer may still be cloaked or busy when the first window wakes.
void WakePeers(Group& g) {
    if (!g.wakeUntil)
        return;
    bool retry = false;
    const bool expired = GetTickCount64() >= g.wakeUntil;
    for (int i = 0; i < g.count; i++) {
        auto& t = g.tabs[i];
        if (!t.asleep)
            continue;
        if (expired || t.closed) {
            t.asleep = false;
            continue;
        }
        Info peer;
        if (!Live(t, peer) || (peer.minimized &&
            !StateRequest(t, SW_SHOWNOACTIVATE))) {
            retry = true;
            continue;
        }
        t.asleep = false;
    }
    if (!retry)
        g.wakeUntil = 0;
}

bool SetShadowInset(Tab&, const RECT&, LONG);
void CheckMinimize(HWND fg) {
    for (auto& g : groups) {
        if (!g.count)
            continue;
        int k = g.Index(g.lead);
        if (!g.sleeping && k >= 0 && IsIconic(g.lead)) {
            Info leader;
            if (!Live(g.tabs[k], leader) || !leader.minimized)
                continue;
            g.sleeping = true;
            g.sampled = nullptr;
            g.sleepAt = GetTickCount64();
            g.wakeUntil = 0;
            Wh_Log(L"minimize group=%d leader=%d", Id(g), k + 1);
            for (int i = 0; i < g.count; ++i) {
                Info x;
                auto& t = g.tabs[i];
                t.asleep = false;
                if (!Live(t, x))
                    continue;
                t.stateCmd = 0;
                // Keep the native restore rectangle full-sized across minimize.
                if (t.shadowInset && !x.minimized && !x.maximized)
                    SetShadowInset(t, g.shared, 0);
                t.waiting = false;
                t.asleep = i == k || (!x.minimized &&
                    StateRequest(t, SW_SHOWMINNOACTIVE));
            }
        }
        if (!g.sleeping) {
            WakePeers(g);
            continue;
        }
        int selected = g.Index(fg);
        if (selected < 0 || IsIconic(fg))
            continue;
        auto& current = g.tabs[selected];
        // During minimization Windows can briefly activate the next member.
        if (current.stateCmd == SW_SHOWMINNOACTIVE &&
            GetTickCount64() - g.sleepAt < 350)
            continue;
        Info x;
        if (!Live(current, x) || x.minimized)
            continue;
        g.sleeping = false;
        g.lead = nullptr;
        Wh_Log(L"wake group=%d tab=%d", Id(g), selected + 1);
        g.wakeUntil = GetTickCount64() + 5000;
        for (int j = 0; j < g.count; j++)
            if (g.tabs[j].asleep)
                g.tabs[j].stateCmd = 0;
        WakePeers(g);
    }
}

// Only request a native resize on a change of role or inset. The existing
// async placement path remains responsible for confirming the final bounds.
bool SetShadowInset(Tab& t, const RECT& goal, LONG inset) {
    if (t.shadowInset == inset)
        return true;
    LONG previous = t.shadowInset;
    t.shadowInset = inset;
    if (Request(t, goal)) {
        t.expandingShadow = !inset;
        return true;
    }
    t.shadowInset = previous;
    return false;
}

// Only the controller thread owns a pending switch. Keep the outgoing
// window in front while the target processes its async resize.
struct PreparedSwitch {
    Group* group = nullptr;
    Member target;
    HWND foreground = nullptr;
    RECT bounds{};
    ULONGLONG started = 0, ready = 0;
};
PreparedSwitch prepared;
constexpr UINT switchTimer = 10;

void CancelPreparedSwitch() {
    if (!prepared.group)
        return;
    KillTimer(controller, switchTimer);
    prepared = {};
}

HWND CycleStart(Group& g, HWND current) {
    if (prepared.group == &g && prepared.foreground == current &&
        g.Index(prepared.target.h) >= 0)
        return prepared.target.h;
    return current;
}

bool PrepareSwitch(Group& g, int index, const Info& info) {
    CancelPreparedSwitch();
    auto& t = g.tabs[index];
    HWND fg = GetForegroundWindow();
    if (!fg || fg == t.member.h || g.fixed || g.zoom ||
        g.sleeping || info.minimized || info.maximized ||
        (!t.shadowInset && !t.expandingShadow))
        return false;
    if (!SetShadowInset(t, g.shared, 0))
        return true;
    if (!SetTimer(controller, switchTimer, 16, nullptr))
        return false;
    prepared = {&g, t.member, fg, g.shared, GetTickCount64(), 0};
    return true;
}

// Observe actual window bounds on separate ticks. Never wait synchronously
// for another application's UI thread or assume a resize request was applied.
HWND ReadySwitch() {
    if (!prepared.group)
        return nullptr;
    auto& g = *prepared.group;
    HWND h = prepared.target.h;
    int k = g.Index(h);
    Info info;
    auto now = GetTickCount64();
    if (k < 0 || g.fixed || g.zoom || g.sleeping || now - prepared.started >
        500 || !EqualRect(&prepared.bounds, &g.shared) || prepared.foreground !=
        GetForegroundWindow() || !Live(g.tabs[k], info) ||
        !SameIdentity(prepared.target.initial, info) || info.minimized ||
        info.maximized || g.tabs[k].shadowInset) {
        CancelPreparedSwitch();
        return nullptr;
    }
    if (!EqualRect(&info.rect, &g.shared)) {
        prepared.ready = 0;
        return nullptr;
    }
    if (!prepared.ready)
        prepared.ready = now;
    if (now - prepared.ready < 30)
        return nullptr;
    CancelPreparedSwitch();
    return h;
}

void RecordShadowRefusal(Tab& t, const RECT& bounds) {
    t.shadowRefused = true;
    t.shadowRefusedAt = bounds;
    t.retryShadowAfter = GetTickCount64() + 1500;
}

bool sessionEnding = false;

void UpdateStackShadows(Group& g, HWND fg, const Info* now) {
    if (sessionEnding)
        return;
    if (prepared.group == &g || GetTickCount64() < g.shadowHoldUntil)
        return;
    if (g.fixed || g.zoom || g.sleeping || GetForegroundWindow() != fg)
        return;
    int k = g.Index(fg);
    if (k < 0 || g.tabs[k].waiting || g.tabs[k].shadowInset ||
        !EqualRect(&now[k].rect, &g.shared))
        return;
    for (int i = 0; i < g.count; ++i) {
        auto& t = g.tabs[i];
        if (i == k || t.closed || t.closeDeadline ||
            GetTickCount64() < t.closeHoldUntil || t.pane || t.unavailable ||
            t.waiting || t.blocked || now[i].minimized || now[i].maximized ||
            !EqualRect(&now[i].rect, &g.shared))
            continue;
        UINT dpi = now[i].dpi;
        LONG inset = 0;
        LONG width = g.shared.right - g.shared.left;
        LONG height = g.shared.bottom - g.shared.top;
        if (t.shadowRefused && GetTickCount64() >= t.retryShadowAfter) {
            const RECT& old = t.shadowRefusedAt;
            LONG margin = MulDiv(32, dpi, 96);
            if (width >= old.right - old.left + margin ||
                height >= old.bottom - old.top + margin) {
                t.shadowRetried = false;
                t.shadowRefused = false;
            } else if (!t.shadowRetried && EqualRect(&old, &g.shared)) {
                // Retry a transient timeout once, never an endless resize loop.
                t.shadowRetried = true;
                t.shadowRefused = false;
            }
        }
        if (opt.reduceShadows && !t.shadowRefused && dpi) {
            // Taper the inset on smaller frames instead of suddenly exposing
            // all of their shadows at the previous size threshold.
            LONG room = (std::min)(width - MulDiv(440, dpi, 96),
                height - MulDiv(210, dpi, 96));
            inset = (std::clamp)(room / 2, LONG(0), LONG(MulDiv(32, dpi, 96)));
        }
        if (t.shadowInset == inset)
            continue;
        if (GetForegroundWindow() != fg)
            return;
        if (!SetShadowInset(t, g.shared, inset))
            RecordShadowRefusal(t, g.shared);
    }
}

bool View(Group& g, HWND fg, Info* now) {
    int k = g.Index(fg);
    if (k < 0 || g.sleeping)
        return false;
    for (int i = 0; i < g.count; ++i) {
        auto& t = g.tabs[i];
        bool ok = Live(t, now[i]);
        if (t.unavailable != (!ok)) {
            t.unavailable = !ok;
            Wh_Log(L"group=%d tab=%d available=%d status=%ls", Id(g), i + 1, ok,
                Classify(now[i]));
            InvalidateRect(strip, nullptr, FALSE);
        }
        if (!ok) {
            t.catchUp = true;
            continue;
        }
        if (now[i].minimized)
            t.catchUp = true;
    }
    auto& leader = g.tabs[k];
    auto& a = now[k];
    if (leader.unavailable || a.minimized || fg != GetForegroundWindow())
        return false;
    // Also cover activation from Alt+Tab, the taskbar and other apps.
    if (leader.shadowInset && !a.maximized) {
        if (!SetShadowInset(leader, g.shared, 0))
            return false;
        if (!Live(leader, a) || a.minimized || a.maximized)
            return false;
    }
    bool changed = g.lead != fg;
    if (changed) {
        g.lead = fg;
        // Allow the newly activated surface to cover its predecessor first.
        if (opt.reduceShadows)
            g.shadowHoldUntil = GetTickCount64() + 120;
        g.sampled = nullptr;
        leader.stateCmd = 0;
    }
    // A queued expansion can still expose the smaller frame for one tick.
    // Never let that observation replace the group's full logical bounds.
    if (leader.expandingShadow && leader.waiting &&
        !a.maximized && !EqualRect(&a.rect, &leader.managed) &&
        GetTickCount64() - leader.sent < 1000 && !g.zoom)
        return false;
    leader.expandingShadow = false;
    if (g.zoom && !a.maximized && changed) {
        if (GetForegroundWindow() != fg)
            return false;
        // SW_SHOWMAXIMIZED activates a window. Only request it for actual foreground.
        StateRequest(leader, SW_SHOWMAXIMIZED);
        return false;
    }
    if (leader.stateCmd == SW_SHOWMAXIMIZED && !a.maximized &&
        GetTickCount64() - leader.stateSent < 900)
        return false;
    leader.stateCmd = 0;
    if (g.zoom != a.maximized) {
        g.zoom = a.maximized;
        g.sampled = nullptr;
        g.cachedBounds = {};
        Wh_Log(L"zoom group=%d maximized=%d", Id(g), g.zoom);
        for (int i = 0; i < g.count; ++i) {
            auto& t = g.tabs[i];
            t.waiting = t.blocked = false;
            t.catchUp = i != k;
            t.stateCmd = 0;
        }
    }
    leader.catchUp = false;
    for (int i = 0; i < g.count; ++i)
        if (i != k) {
            auto& t = g.tabs[i];
            if (t.unavailable || now[i].minimized)
                continue;
            if (now[i].maximized && !g.zoom) {
                t.catchUp = true;
                if (t.stateCmd != SW_SHOWNOACTIVATE)
                    StateRequest(t, SW_SHOWNOACTIVATE);
            } else if (!now[i].maximized)
                t.stateCmd = 0;
        }
    return true;
}

bool CanFollow(const Tab& t, const Info& x) {
    return !t.unavailable && !x.minimized && !x.maximized;
}

// Only stable foreground changes can become the new group bounds.
bool Sync(Group& g, HWND fg, Info* now, bool switching = false) {
    int k = g.Index(fg);
    if (k < 0 || fg != GetForegroundWindow())
        return false;
    if (g.zoom || now[k].maximized || now[k].minimized)
        return false;
    bool aligned = true, busy = false;
    for (int i = 0; i < g.count; ++i) {
        auto& t = g.tabs[i];
        auto& r = now[i].rect;
        if (t.closed)
            return false;
        if (!CanFollow(t, now[i])) {
            aligned = false;
            continue;
        }
        if (EqualRect(&r, &g.shared))
            t.catchUp = false;
        else
            aligned = false;
        if (EqualRect(&r, &t.managed)) {
            if (t.waiting && t.shadowInset)
                t.shadowRetried = false;
            if (t.waiting)
                Wh_Log(L"confirmed group=%d tab=%d", Id(g), i + 1);
            t.waiting = t.blocked = false;
        } else if (t.waiting) {
            auto age = GetTickCount64() - t.sent;
            if (i != k && age >= 300 && t.sourceDpi && now[i].dpi !=
                t.sourceDpi && EqualRect(&now[k].rect, &g.shared) &&
                EqualRect(&t.managed, &g.shared)) {
                t.sourceDpi = 0; // At most one correction after a DPI change.
                if (Place(t.member.h, OuterAt(t, g.shared)))
                    t.sent = GetTickCount64();
                busy = true;
            } else if (age < 1000)
                busy = true;
            else {
                t.waiting = false;
                t.blocked = true;
                t.blockedAt = r;
                if (t.shadowInset) {
                    // A minimum size or an app override prevented the inset.
                    // Give this member its full bounds and do not retry it.
                    RecordShadowRefusal(t, g.shared);
                    SetShadowInset(t, g.shared, 0);
                    busy = true;
                    continue;
                }
                // Native minimum sizes can make a split impossible. Return to
                // the shared frame rather than repeatedly fighting the app.
                if (t.pane && (std::labs(SplitExtent(r,
                    t.pane) - SplitExtent(t.managed, t.pane)) > 24 ||
                    (t.rowSide && std::labs(SplitExtent(r, 2) -
                    SplitExtent(t.managed, 2)) > 24))) {
                    Wh_Log(L"split size refused, returning to one stack");
                    RepairPanes(g, true);
                    return false;
                }
                Wh_Log(L"timeout group=%d tab=%d", Id(g), i + 1);
            }
        }
    }
    auto& leader = g.tabs[k];
    const RECT& r = now[k].rect;
    if (!busy && EqualRect(&r, &g.shared)) {
        for (int i = 0; i < g.count; ++i) {
            auto& t = g.tabs[i];
            if (i == k || !t.catchUp || !CanFollow(t, now[i]))
                continue;
            t.catchUp = false;
            Request(t, g.shared);
        }
    }
    if (busy || aligned || EqualRect(&r, &g.shared) ||
        (leader.blocked && EqualRect(&r, &leader.blockedAt))) {
        g.sampled = nullptr;
        return aligned;
    }
    GUITHREADINFO ui{};
    ui.cbSize = sizeof(ui);
    if (!GetGUIThreadInfo(now[k].tid, &ui) || (ui.flags & GUI_INMOVESIZE)) {
        g.sampled = nullptr;
        return false;
    }
    if (!switching && (g.sampled != fg || !EqualRect(&g.sample, &r))) {
        g.sampled = fg;
        g.sample = r;
        return false;
    }
    if (GetForegroundWindow() != fg)
        return false;
    g.sampled = nullptr;
    g.shared = leader.managed = r;
    leader.blocked = false;
    int sent = 0;
    for (int i = 0; i < g.count; ++i)
        if (i != k) {
            auto& t = g.tabs[i];
            if (!CanFollow(t, now[i])) {
                t.catchUp = true;
                continue;
            }
            t.catchUp = false;
            if (EqualRect(&now[i].rect, &r)) {
                t.managed = r;
                t.blocked = false;
                continue;
            }
            if (Request(t, r))
                ++sent;
            else {
                t.blocked = true;
                t.blockedAt = now[i].rect;
            }
        }
    Wh_Log(L"sync group=%d leader=%d requested=%d", Id(g), k + 1, sent);
    return false;
}

int HitTab(int x, int width, int count) {
    if (x < 0 || x >= width || count <= 0)
        return -1;
    return ((x + 1) * count - 1) / width;
}

// Rendering and all pointer operations share the same pixel boundaries.
// A split occupies one continuous run of display slots. The underlying
// tab array stays in its original order, including intervening solo tabs.
struct SplitOrder {
    int first = -1, count = 0;
    int tabs[maxTabs]{}, slots[maxTabs]{};

    explicit SplitOrder(const Group& g, const int* permutation = nullptr,
        int leaving = -1) {
        if (!g.fixed || g.zoom)
            return;
        int panes[4]{};
        int singles[maxTabs]{}, n = 0;
        for (int j = 0; j < g.count; ++j) {
            const int i = permutation ? permutation[j] : j;
            if (i != leaving && InSplit(g, g.tabs[i].member.h)) {
                if (!count)
                    first = j;
                if (count < 4)
                    panes[count++] = j;
            } else
                singles[n++] = j;
        }
        if (count < 2) {
            first = -1;
            count = 0;
            return;
        }
        // Keep the existing left/right and top/bottom pair order.
        if (count == 2 && !g.vertical && leaving < 0) {
            HWND leading = g.fixedSide < 0 ? g.fixed : g.other;
            int index = permutation ? permutation[panes[0]] : panes[0];
            if (g.tabs[index].member.h != leading)
                std::swap(panes[0], panes[1]);
        }
        int next = 0;
        for (int j = 0; j < g.count; ++j) {
            tabs[j] = contains(j) ? panes[j - first] : singles[next++];
            slots[tabs[j]] = j;
        }
    }
    bool contains(int pos) const {
        return count && pos >= first && pos < first + count;
    }
    int tab(int pos) const {
        return count && pos >= 0 && pos < maxTabs ? tabs[pos] : pos;
    }
    int slot(int index) const {
        return count && index >= 0 && index < maxTabs ? slots[index] : index;
    }
};
constexpr unsigned styleOne = 43020, styleGroup = 43023, styleAll = 43026;
template <class Visit>
void VisitStyleTargets(Group& current, int index, unsigned base, Visit visit) {
    for (auto& target : groups) {
        if (!target.count || target.locked || (base != styleAll &&
            &current != &target))
            continue;
        for (int i = 0; i < target.count; ++i)
            if (base != styleOne || i == index)
                visit(target, i);
    }
}

bool ApplyTabStyle(Group& target, int i, unsigned base, TabStyle selected) {
    auto& style = target.tabs[i].style;
    if (base == styleOne) {
        if (style == selected)
            return false;
        style = selected;
    } else {
        target.tabDefault = selected;
        style = TabStyle::Default;
    }
    return true;
}

bool CompactTab(const Group& g, const Tab& t) {
    auto style = t.style == TabStyle::Default ? g.tabDefault : t.style;
    return style == TabStyle::Default ? opt.iconPills : style == TabStyle::Icon;
}

bool HasFullTabs(const Group& g) {
    for (int i = 0; i < g.count; i++)
        if (!CompactTab(g, g.tabs[i]))
            return true;
    return false;
}

struct Row {
    int width, edge, first, count, closeWidth, total, gutter, plus;
    int origin, list = 0, undo = 0;
    bool mixed = false;
    int stops[maxTabs + 1]{};
    bool compact[maxTabs]{};
    int end() const {
        return origin + width;
    }
    int groupStart() const {
        return origin ? 0 : total - gutter;
    }
    bool reveal(int x) const {
        return gutter && x >= 0 && x < total &&
            (origin ? x < 2 * gutter : x >= total - 2 * gutter);
    }
    int left(int i) const {
        if (mixed && i >= 0 && i <= maxTabs)
            return origin + edge + stops[i];
        return origin + edge + (i - first) * (width - 2 * edge) / count;
    }
    int hit(int x) const {
        if (x < 0 || x >= total)
            return -1;
        if (x < origin || x >= total - gutter + origin) {
            int band = origin ? x : total - 1 - x;
            if (undo && band >= gutter - undo)
                return -7;
            int w = closeWidth ? closeWidth : ((gutter - undo) * 4 + 2) / 5;
            return (origin ? x < w : x >= total - w) ? -4 : -1;
        }
        x -= origin;
        if (x >= width && x < width + plus)
            return -5;
        if (x >= width + plus && x < width + plus + list)
            return -6;
        if (x >= width)
            return -1;
        if (x < edge)
            return -2;
        if (x >= width - edge)
            return -3;
        if (mixed) {
            for (int i = first; i < first + count; i++)
                if (x - edge < stops[i + 1])
                    return i;
            return -1;
        }
        return first + HitTab(x - edge, width - 2 * edge, count);
    }
    bool onClose(int i, int x) const {
        return i >= first && i < first + count && (!mixed || !compact[i]) &&
            closeWidth && x >= left(i + 1) - closeWidth && x < left(i + 1);
    }
};
Row RowFor(const Group& g, int total, UINT dpi = scale,
    HWND anchor = displayed) {
    int gutter = opt.groupX && !g.locked ? MulDiv(30, dpi, 96) : 0;
    if (gutter > total / 3)
        gutter = total / 3;
    int undo = gutter && opt.reopen && g.count < maxTabs &&
        total >= MulDiv(220, dpi, 96) ? MulDiv(26, dpi, 96) : 0;
    gutter += undo;
    int room = total - gutter;
    int plus = opt.plus && !g.locked && g.count < maxTabs &&
        room >= MulDiv(116, dpi, 96) ? MulDiv(30, dpi, 96) : 0;
    int grip = room - plus >= MulDiv(140, dpi, 96) ? MulDiv(42, dpi, 96) : 0;
    int list = g.tabList && room - plus >= MulDiv(64, dpi, 96) ?
        MulDiv(28, dpi, 96) : 0;
    if (room - plus - list - grip < MulDiv(48, dpi, 96))
        grip = 0;
    int width = room - plus - grip - list;
    int icons = 0;
    for (int i = 0; i < g.count; i++)
        if (CompactTab(g, g.tabs[i]))
            ++icons;
    bool compact = icons == g.count;
    if (icons && !compact && !g.vertical) {
        // Pixel stops are shared by painting, close targets, previews and drag hit testing.
        Row row{width, 0, 0, g.count, 0, total, gutter, plus,
            opt.groupLeft ? gutter : 0, list, undo};
        row.mixed = true;
        SplitOrder order(g);
        int prefix[maxTabs + 1]{};
        int small = MulDiv(42, dpi, 96), minimum = MulDiv(88, dpi, 96);
        for (int i = 0; i < g.count; i++) {
            row.compact[i] = CompactTab(g, g.tabs[order.tab(i)]);
            prefix[i + 1] = prefix[i] + (row.compact[i] ? small : minimum);
        }
        int first = 0, end = g.count;
        if (prefix[end] > width) {
            row.edge = (std::min)(MulDiv(18, dpi, 96), width / 3);
            int roomForTabs = width - 2 * row.edge;
            int k = (std::max)(0, order.slot(g.Index(anchor)));
            // Keep all panes visible when space permits, otherwise retain
            // as many neighbors of the selected pane as will fit.
            first = k;
            end = k + 1;
            if (order.contains(k)) {
                while (first > order.first &&
                    prefix[end] - prefix[first - 1] <= roomForTabs)
                    --first;
                while (end < order.first + order.count &&
                    prefix[end + 1] - prefix[first] <= roomForTabs)
                    ++end;
            }
            while (first > 0 && prefix[end] - prefix[first - 1] <= roomForTabs)
                --first;
            while (end < g.count && prefix[end + 1] -
                prefix[first] <= roomForTabs)
                ++end;
        }
        row.first = first;
        row.count = end - first;
        int full = 0;
        for (int i = first; i < end; i++)
            if (!row.compact[i])
                ++full;
        int usable = width - 2 * row.edge;
        int labels = (std::min)(usable - (row.count - full) * small,
            full * MulDiv(opt.width, dpi, 96));
        if (!g.locked && opt.close && full &&
            labels >= full * MulDiv(60, dpi, 96))
            row.closeWidth = MulDiv(24, dpi, 96);
        int used = 0;
        for (int i = first; i < end; i++) {
            int span = small;
            if (!row.compact[i]) {
                span = labels * (used + 1) / full - labels * used / full;
                ++used;
            }
            row.stops[i + 1] = row.stops[i] + (std::min)(span, usable);
        }
        row.width = row.stops[end] + 2 * row.edge;
        return row;
    }
    int wanted = MulDiv(g.count * (compact ? 42 : opt.width), dpi, 96);
    if (width > wanted)
        width = wanted;
    int edge = 0, first = 0, n = g.count;
    int minimum = MulDiv(compact ? 36 : 88, dpi, 96);
    if (width < n * minimum) {
        edge = MulDiv(18, dpi, 96);
        if (edge * 3 > width)
            edge = width / 3;
        n = (width - 2 * edge) / minimum;
        if (n < 1)
            n = 1;
        SplitOrder order(g);
        int k = order.slot(g.Index(anchor));
        first = k < 0 ? 0 : (k / n) * n;
        if (first + n > g.count)
            first = g.count - n;
        if (order.contains(k))
            first = (std::min)(g.count - n, (std::max)(order.first, k - n + 1));
    }
    int close = !compact && !g.locked && opt.close &&
        width - 2 * edge >= n * MulDiv(60, dpi, 96) ? MulDiv(24, dpi, 96) : 0;
    return {width, edge, first, n, close, total, gutter, plus,
        opt.groupLeft ? gutter : 0, list, undo};
}

// Keep pointer, keyboard, rename and painting on the same row boundaries.
struct RailRows {
    int w, h, unit, first, count, arrow, plus, close, gutter, header, undo = 0;
    int start(int i) const {
        return header + arrow + (i - first) * unit;
    }
    int hit(int x, int y) const {
        if (x < 0 || x >= w || y < 0 || y >= h)
            return -1;
        if (y < header) {
            if (gutter && (opt.groupLeft ? x < gutter : x >= w - gutter))
                return -4;
            int band = opt.groupLeft ? x : w - 1 - x;
            if (undo && band >= gutter && band < gutter + undo)
                return -7;
            if (plus && (opt.groupLeft ? x >= w - plus : x < plus))
                return -5;
            return -1;
        }
        if (y < start(first))
            return -2;
        if (y >= start(first + count))
            return arrow && y < start(first + count) + arrow ? -3 : -1;
        return first + (y - start(first)) / unit;
    }
    bool cross(int x) const {
        return close && x >= w - close && x < w;
    }
};
RailRows RailFor(const Group& g, int w, int h, UINT dpi, HWND anchor) {
    int unit = MulDiv((std::max)(opt.height, 32), dpi, 96);
    int header = (std::min)(unit, h / 3);
    int arrow = h - header < unit * g.count ? (std::min)(MulDiv(18, dpi, 96),
        (h - header) / 4) : 0;
    int count = (std::max)(1, (std::min)(g.count,
        (h - header - 2 * arrow) / unit));
    unit = (std::max)(1, (std::min)(unit, (h - header - 2 * arrow) / count));
    SplitOrder order(g);
    int slot = (std::max)(0, order.slot(g.Index(anchor)));
    int first = (std::min)(g.count - count, slot / count * count);
    if (order.contains(slot))
        first = (std::min)(g.count - count, (std::max)(order.first,
            slot - count + 1));
    if (g.iconsOnly && !g.expanded)
        return {w, h, unit, first, count, arrow, 0, 0, 0, header};
    return {w, h, unit, first, count, arrow, opt.plus && !g.locked &&
        g.count < maxTabs ? header :
        0, opt.close && !g.locked && HasFullTabs(g) ? MulDiv(24, dpi, 96) : 0,
            opt.groupX && !g.locked ? header : 0, header, opt.groupX &&
            !g.locked && opt.reopen && g.count < maxTabs &&
            w >= header * 3 ? header : 0};
}

struct BarPoint {
    int index;
    bool cross, reveal;
};
BarPoint PointOnBar(const Group& g, int w, int h, UINT dpi,
    HWND anchor, int x, int y) {
    if (g.vertical) {
        w -= CornerDepth(dpi);
        if (g.vertical == 2)
            x -= CornerDepth(dpi);
        auto a = RailFor(g, w, h, dpi, anchor);
        int i = SplitOrder(g).tab(a.hit(x, y));
        int cx = x + (g.iconsOnly && g.vertical == 2 &&
            g.expanded ? MulDiv(42, dpi, 96) : 0);
        return {i, i >= 0 && i < g.count && !CompactTab(g, g.tabs[i]) &&
            a.cross(cx), a.gutter && y < a.header &&
            (opt.groupLeft ? x < 2 * a.gutter : x >= w - 2 * a.gutter)};
    }
    auto row = RowFor(g, w, dpi, anchor);
    int i = row.hit(x);
    return {SplitOrder(g).tab(i), i >= 0 && row.onClose(i, x), row.reveal(x)};
}

struct Label {
    HICON favicon = nullptr;
    ULONGLONG nextContent = 0;
    bool dynamicIcon = false;
    HWND h = nullptr;
    DWORD pid = 0;
    UINT dpi = 0;
    HICON icon = nullptr;
    std::wstring text;
    ULONGLONG updated = 0;
    void reset() {
        if (favicon)
            DestroyIcon(favicon);
        if (icon)
            DestroyIcon(icon);
        *this = Label{};
    }
};
Label groupLabels[maxGroups][maxTabs];
Label* LabelsFor(const Group& g) {
    return groupLabels[Id(g) - 1];
}

void ClearLabels() {
    for (auto& row : groupLabels)
        for (auto& l : row)
            l.reset();
}

HICON WindowIcon(HWND h, UINT dpi) {
    DWORD_PTR raw = 0;
    constexpr UINT flags = SMTO_ABORTIFHUNG | SMTO_BLOCK;
    if (SendMessageTimeoutW(h, WM_GETICON, ICON_SMALL2, dpi, flags,
        12, &raw) && !raw)
        SendMessageTimeoutW(h, WM_GETICON, ICON_SMALL, dpi, flags, 12, &raw);
    if (!raw)
        raw = GetClassLongPtrW(h, GCLP_HICONSM);
    if (!raw)
        raw = GetClassLongPtrW(h, GCLP_HICON);
    HICON icon = raw ? CopyIcon(reinterpret_cast<HICON>(raw)) : nullptr;
    return icon ? icon : CopyIcon(LoadIconW(nullptr, MAKEINTRESOURCEW(32512)));
}

// An Explorer HWND can advertise the folder it opened in, even after
// navigation. Get an owned icon from the application itself for static mode.
HICON ExplorerAppIcon(UINT dpi) {
    wchar_t root[MAX_PATH]{};
    UINT n = GetWindowsDirectoryW(root, MAX_PATH);
    if (n && n < MAX_PATH) {
        std::wstring path = std::wstring(root) + L"\\explorer.exe";
        SHFILEINFOW fi{};
        UINT flags = SHGFI_ICON | (dpi > 120 ? SHGFI_LARGEICON :
            SHGFI_SMALLICON);
        if (SHGetFileInfoW(path.c_str(), 0, &fi, sizeof(fi), flags) && fi.hIcon)
            return fi.hIcon;
        HICON icon = nullptr;
        if (dpi > 120)
            ExtractIconExW(path.c_str(), 0, &icon, nullptr, 1);
        else
            ExtractIconExW(path.c_str(), 0, nullptr, &icon, 1);
        if (icon)
            return icon;
    }
    SHSTOCKICONINFO stock{};
    stock.cbSize = sizeof(stock);
    if (SUCCEEDED(SHGetStockIconInfo(SIID_FOLDER, SHGSI_ICON | SHGSI_SMALLICON,
        &stock)) && stock.hIcon)
        return stock.hIcon;
    return CopyIcon(LoadIconW(nullptr, MAKEINTRESOURCEW(32512)));
}

HICON InitialTabIcon(const Member& m, UINT dpi) {
    if (!opt.folderIcons && ExplorerFolder(m.initial))
        return ExplorerAppIcon(dpi);
    return WindowIcon(m.h, dpi);
}

void UpdateLabels(Group& g, HWND bar, UINT dpi) {
    auto cache = LabelsFor(g);
    auto time = GetTickCount64();
    const ULONGLONG delay = bar == strip ? 350 : 1000;
    bool repaint = false;
    for (int i = 0; i < g.count; ++i) {
        const auto& t = g.tabs[i];
        const auto& m = t.member;
        auto& l = cache[i];
        if (t.closed) {
            if (l.h)
                l.reset();
            continue;
        }
        if (l.h != m.h) {
            for (int j = i + 1; j < maxTabs; ++j)
                if (cache[j].h == m.h) {
                    std::swap(l, cache[j]);
                    repaint = true;
                    break;
                }
        }
        bool fresh = l.h != m.h || l.pid != m.initial.pid || l.dpi != dpi;
        if (fresh) {
            l.reset();
            l.h = m.h;
            l.pid = m.initial.pid;
            l.dpi = dpi;
        }
        if (!fresh && time - l.updated < delay)
            continue;
        l.updated = time;
        if (!t.unavailable && (opt.icons || CompactTab(g, t)) && !l.icon) {
            l.icon = InitialTabIcon(m, dpi);
            repaint = true;
        }
        wchar_t title[512]{};
        if (opt.titles && !t.unavailable)
            GetWindowTextW(m.h, title, 512);
        // Explorer can clear the caption briefly between native tabs.
        // Leave the last valid label in place until the new title arrives.
        if (!fresh && opt.titles && !title[0] && !t.unavailable &&
            ExplorerFolder(m.initial) && !l.text.empty())
            continue;
        std::wstring text = title;
        if (text.empty()) {
            text = m.initial.app;
            if (text.size() > 4 &&
                !_wcsicmp(text.c_str() + text.size() - 4, L".exe"))
                text.resize(text.size() - 4);
        }
        if (fresh || l.text != text) {
            l.nextContent = time + 140;
            l.text = std::move(text);
            repaint = true;
        }
    }
    for (int i = g.count; i < maxTabs; ++i)
        if (cache[i].h) {
            cache[i].reset();
            repaint = true;
        }
    if (repaint)
        InvalidateRect(bar, nullptr, FALSE);
}

struct Passive {
    HWND joints[5]{};
    COLORREF jointColor = 0xffffffffu;
    int seam = -1;
    HWND h = nullptr, anchor = nullptr, down = nullptr;
    UINT dpi = 96;
    int over = -1, hot = -1;
    bool nearX = false, downX = false;

};
Passive backs[maxGroups];
Passive* Background(HWND h) {
    if (h && h != strip)
        for (auto& b : backs)
            if (b.h == h)
                return &b;
    return nullptr;
}

void HideJunctions(Passive& b);
void PositionJunctions(const Group& g, HWND anchor, UINT dpi, RECT frame);
void HideBack(Passive& b) {
    HideJunctions(b);
    if (b.anchor && b.h)
        ShowWindow(b.h, SW_HIDE);
    b.anchor = b.down = nullptr;
    b.nearX = b.downX = false;
    b.over = b.hot = -1;
}

// UIAccess windows can still be above a dimmer in another window band.
// Suspend strips for the duration of a visible overlay. Do not change membership.
bool OverlayName(PCWSTR app) {
    for (auto name : {
        L"GameBar.exe", L"GameBarFTServer.exe", L"XboxGameBarWidgets.exe",
            L"ScreenClippingHost.exe", L"ScreenSketch.exe", L"GameBarWidget.exe"
    })
        if (!_wcsicmp(app, name))
            return true;
    return false;
}

bool CoversDisplay(RECT r, RECT monitor) {
    return r.left <= monitor.left + 2 && r.top <= monitor.top + 2 &&
        r.right >= monitor.right - 2 && r.bottom >= monitor.bottom - 2;
}

struct OverlayCheck {
    HWND focus;
    DWORD focusPid;
    bool found;
};
BOOL CALLBACK ProbeOverlay(HWND h, LPARAM data) {
    auto& check = *reinterpret_cast<OverlayCheck*>(data);
    if (!IsWindowVisible(h) || IsIconic(h) || h == strip ||
        Background(h) || FindGroup(h))
        return TRUE;
    DWORD pid = 0;
    if (!GetWindowThreadProcessId(h, &pid) || pid == GetCurrentProcessId())
        return TRUE;
    auto ex = GetWindowLongPtrW(h, GWL_EXSTYLE);
    if (h != check.focus && !(ex & (WS_EX_TOPMOST | WS_EX_LAYERED |
        WS_EX_NOACTIVATE)))
        return TRUE;
    RECT r{};
    MONITORINFO m{};
    m.cbSize = sizeof(m);
    if (!GetWindowRect(h, &r) || !GetMonitorInfoW(MonitorFromWindow(h,
        MONITOR_DEFAULTTONULL), &m))
        return TRUE;
    bool full = CoversDisplay(r, m.rcMonitor);
    if (!full && h != check.focus)
        return TRUE;
    DWORD cloak = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloak,
        sizeof(cloak))) && cloak)
        return TRUE;
    wchar_t cls[96]{};
    GetClassNameW(h, cls, 96);
    bool match = !wcscmp(cls, L"SnipOverlayRootWindow") || !wcscmp(cls,
        L"MultitaskingViewFrame") || !wcscmp(cls, L"TaskSwitcherWnd") ||
        !wcscmp(cls, L"XamlExplorerHostIslandWindow");
    if (!match && full && (ex & WS_EX_TOPMOST) && ((ex & WS_EX_LAYERED) ||
        ((ex & WS_EX_TOOLWINDOW) && pid == check.focusPid)))
            match = true;
    if (!match && (h == check.focus || full)) {
        HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,
            FALSE, pid);
        if (process) {
            wchar_t path[1024]{};
            DWORD len = 1024;
            if (QueryFullProcessImageNameW(process, 0, path, &len)) {
                auto slash = std::wcsrchr(path, L'\\');
                PCWSTR app = slash ? slash + 1 : path;
                match = OverlayName(app) ||
                    (full && !_wcsicmp(app, L"SnippingTool.exe"));
            }
            CloseHandle(process);
        }
    }
    if (match) {
        check.found = true;
        return FALSE;
    }
    return TRUE;
}

bool OverlayVisible(HWND fg) {
    static HWND last = nullptr;
    static ULONGLONG sampled = 0;
    static bool blocked = false;
    auto tick = GetTickCount64();
    if (sampled && fg == last && tick - sampled < 100)
        return blocked;
    sampled = tick;
    last = fg;
    OverlayCheck check{fg, 0, false};
    if (fg)
        GetWindowThreadProcessId(fg, &check.focusPid);
    EnumWindows(ProbeOverlay, reinterpret_cast<LPARAM>(&check));
    blocked = check.found;
    return blocked;
}

// Keep the decorative overlap above the foreground frame before a click
// happens. Only our active strip may enter this layer. The foreground
// hook releases it promptly, with the regular refresh as a fallback.
bool focusHookReady = false;
bool InTopLayer(HWND bar) {
    return bar && (GetWindowLongPtrW(bar, GWL_EXSTYLE) & WS_EX_TOPMOST);
}

bool SetStripLayer(bool active) {
    HWND bar = strip;
    if (!bar || bar == controller)
        return false;
    if (InTopLayer(bar) == active)
        return true;
    return SetWindowPos(bar, active ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER) != FALSE;
}

void ReleaseStripLayer() {
    SetStripLayer(false);
}

// Never use a topmost strip as an insertion point for another window.
HWND BelowStrip(HWND bar) {
    return InTopLayer(bar) ? HWND_TOP : bar;
}

void SelectSurface(Group* front) {
    HWND next = front ? backs[Id(*front) - 1].h : controller;
    if (!next)
        next = controller;
    if (next == strip)
        return;
    ReleaseStripLayer();
    HWND old = strip;
    strip = next;
    if (old && old != controller) {
        if (auto b = Background(old)) {
            b->anchor = displayed;
            b->dpi = scale;
            b->over = b->hot = -1;
            b->nearX = b->downX = false;
            b->down = nullptr;
            InvalidateRect(old, nullptr, FALSE);
        }
    }
    displayed = nullptr;
    hover = hotClose = -1;
    closeDown = pressed = nullptr;
    revealX = pressX = false;
    wheelDelta = 0;
    if (front) {
        auto& b = backs[Id(*front) - 1];
        b.anchor = b.down = nullptr;
        b.over = b.hot = -1;
        b.nearX = b.downX = false;
    }
}

// Only lift a strip that is actually underneath its own foreground window.
// A popup already above the strip must not cause another raise on every poll.
bool BehindMember(HWND bar, HWND member) {
    if (!bar || !member || GetForegroundWindow() != member)
        return false;
    HWND above = GetWindow(bar, GW_HWNDPREV);
    for (int n = 0; above && n < 32; ++n) {
        if (above == member)
            return true;
        above = GetWindow(above, GW_HWNDPREV);
    }
    return false;
}

void RefreshBacks(Group* front) {
    for (int j = 0; j < maxGroups; j++) {
        auto& g = groups[j];
        auto& b = backs[j];
        if (!b.h)
            continue;
        if (&g == front)
            continue;
        if (!g.count || g.sleeping) {
            HideBack(b);
            continue;
        }
        HWND anchor = nullptr;
        RECT frame{}, pos{};
        UINT dpi = 0;
        for (int n = -1; n < g.count; n++) {
            int k = n < 0 ? g.Index(g.lead) : n;
            if (k < 0 || g.tabs[k].closed)
                continue;
            const auto& m = g.tabs[k].member;
            DWORD pid = 0, cloak = 0;
            if (GetWindowThreadProcessId(m.h, &pid) != m.initial.tid ||
                pid != m.initial.pid || !IsWindowVisible(m.h) ||
                IsIconic(m.h) || FAILED(DwmGetWindowAttribute(m.h,
                DWMWA_CLOAKED, &cloak, sizeof(cloak))) || cloak)
                    continue;
            if (FAILED(DwmGetWindowAttribute(m.h, DWMWA_EXTENDED_FRAME_BOUNDS,
                &frame, sizeof(frame))) && !GetWindowRect(m.h, &frame))
                continue;
            if (g.vertical && !IsZoomed(m.h) && g.tabs[k].waiting &&
                GetTickCount64() - g.tabs[k].sent < 1000) {
                RECT actual{};
                if (GetWindowRect(m.h, &actual))
                    frame = ShiftEdges(OuterAt(g.tabs[k], g.tabs[k].managed),
                        ShiftEdges(frame, actual, -1));
            }
            if (g.fixed && !IsZoomed(m.h))
                frame = WholeFrame(g.tabs[k], frame, g.shared);
            dpi = GetDpiForWindow(m.h);
            if (dpi) {
                anchor = m.h;
                break;
            }
        }
        MONITORINFO m{};
        m.cbSize = sizeof(m);
        if (!anchor || !GetMonitorInfoW(MonitorFromWindow(anchor,
            MONITOR_DEFAULTTONULL), &m)) {
            HideBack(b);
            continue;
        }
        if (IsZoomed(anchor))
            frame = ZoomContent(g, m.rcWork, dpi);
        if (!GroupBar(g, frame, m.rcWork, dpi, pos)) {
            HideBack(b);
            continue;
        }
        bool changed = b.anchor != anchor || b.dpi != dpi;
        if (changed) {
            b.down = nullptr;
            b.downX = b.nearX = false;
            b.over = b.hot = -1;
        }
        b.anchor = anchor;
        b.dpi = dpi;
        UpdateLabels(g, b.h, dpi);
        // Insert just above this group's window, below unrelated foreground windows.
        HWND prev = GetWindow(anchor, GW_HWNDPREV);
        RECT old{};
        if (changed || prev != b.h || !GetWindowRect(b.h, &old) ||
            !EqualRect(&pos, &old) || !IsWindowVisible(b.h)) {
            UINT flags = SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER;
            if (prev == b.h)
                flags |= SWP_NOZORDER;
            if (!prev || (GetWindowLongPtrW(prev, GWL_EXSTYLE) & WS_EX_TOPMOST))
                prev = HWND_TOP;
            if (!SetWindowPos(b.h, prev, pos.left, pos.top,
                pos.right - pos.left, pos.bottom - pos.top, flags))
                HideBack(b);
            else
                InvalidateRect(b.h, nullptr, FALSE);
        }
        if (b.anchor)
            PositionJunctions(g, anchor, dpi, frame);
    }
}

HWND nativeMove = nullptr;
constexpr UINT motionNotice = WM_APP + 94;
HWINEVENTHOOK motionHook = nullptr;
bool motionQueued = false;
void CALLBACK MotionEvent(HWINEVENTHOOK hook, DWORD, HWND h, LONG obj,
    LONG child, DWORD, DWORD) {
    if (hook != motionHook || !h || h != nativeMove || obj != OBJID_WINDOW ||
        child || motionQueued)
        return;
    motionQueued = PostMessageW(controller, motionNotice, 0,
        reinterpret_cast<LPARAM>(h)) != FALSE;
}

void StopNativeTracking() {
    if (controller)
        KillTimer(controller, 3);
    nativeMove = nullptr;
    motionQueued = false;
    if (motionHook) {
        UnhookWinEvent(motionHook);
        motionHook = nullptr;
    }
}

void StartNativeTracking(HWND h) {
    if (!h || nativeMove == h)
        return;
    StopNativeTracking();
    if (!SetTimer(controller, 3, 16, nullptr))
        return;
    nativeMove = h;
    DWORD pid = 0, tid = GetWindowThreadProcessId(h, &pid);
    if (pid && tid)
        motionHook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE,
            EVENT_OBJECT_LOCATIONCHANGE, nullptr, MotionEvent, pid, tid,
            WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
}

bool MotionLive(Tab& t, Info& x) {
    auto now = GetTickCount64();
    bool reuse = t.motionChecked && now - t.motionChecked < 200 &&
        t.member.initial.integrity < SECURITY_MANDATORY_HIGH_RID;
    if (!Live(t, x, reuse ? &t.member.initial : nullptr)) {
        t.motionChecked = 0;
        return false;
    }
    if (!reuse)
        t.motionChecked = now;
    return true;
}

// Keep the visible frame margins fixed throughout the drag. DWM may still
// report the previous frame while GetWindowRect already has the next one.
void TrackBarPosition(Group& g, RECT r) {
    if (g.fixed)
        HideDivider();
    auto& old = g.cachedBounds;
    RECT f = r;
    if (old.right > old.left && old.bottom > old.top) {
        f.left += g.cachedFrame.left - old.left;
        f.top += g.cachedFrame.top - old.top;
        f.right += g.cachedFrame.right - old.right;
        f.bottom += g.cachedFrame.bottom - old.bottom;
    }
    if (f.right <= f.left || f.bottom <= f.top)
        return;
    MONITORINFO m{};
    m.cbSize = sizeof(m);
    RECT pos{}, last{};
    if (!GetMonitorInfoW(MonitorFromRect(&r, MONITOR_DEFAULTTONEAREST), &m) ||
        !GroupBar(g, f, m.rcWork, scale, pos))
        return;
    g.cachedBounds = r;
    g.cachedFrame = f;
    bool lift = BehindMember(strip, displayed);
    bool measured = GetWindowRect(strip, &last) != FALSE;
    if (!lift && measured && EqualRect(&pos, &last))
        return;
    bool sameSize = measured && last.right - last.left == pos.right -
        pos.left && last.bottom - last.top == pos.bottom - pos.top;
    UINT flags = SWP_NOACTIVATE | SWP_NOOWNERZORDER;
    if (!lift)
        flags |= SWP_NOZORDER;
    if (sameSize)
        flags |= SWP_NOSIZE;
    if (SetWindowPos(strip, HWND_TOP, pos.left, pos.top, pos.right - pos.left,
        pos.bottom - pos.top, flags) && (!sameSize || lift))
        UpdateWindow(strip);
}

// Do not queue more intermediate translations behind a slow peer.
// Sync reconciles any remaining catch-up on the next settled pass.
bool DeferPeer(Tab& t, const Info& x, const RECT& goal) {
    if (!t.waiting || EqualRect(&x.rect, &t.managed) ||
        goal.right - goal.left != t.managed.right - t.managed.left ||
        goal.bottom - goal.top != t.managed.bottom - t.managed.top ||
        GetTickCount64() - t.sent >= 80)
        return false;
    t.catchUp = !EqualRect(&goal, &t.managed);
    return true;
}

// Skip redundant layout work while the previous background surface is
// still safely inside the active frame. Operate in logical coordinates.
bool DeferResize(Tab& t, const Info& peer, const RECT& goal) {
    if (t.waiting && !EqualRect(&peer.rect, &t.managed)) {
        if (GetTickCount64() - t.sent < 96) {
            t.catchUp = !EqualRect(&t.managed, &goal);
            return true;
        }
        return false;
    }
    if (!t.shadowInset || EqualRect(&peer.rect, &goal))
        return false;
    LONG slack = t.shadowInset / 2;
    const RECT& r = peer.rect;
    if (r.left < goal.left - slack || r.top < goal.top - slack ||
        r.right > goal.right + slack || r.bottom > goal.bottom + slack)
        return false;
    t.catchUp = true;
    return true;
}

bool TrackNative(Group& g, HWND h, bool finish = false) {
    int k = g.Index(h);
    if (k < 0 || g.sleeping || h != GetForegroundWindow())
        return false;
    auto& lead = g.tabs[k];
    // An older queued move can land after the pointer has stopped. Revisit
    // only split peers that missed the most recent frame, even before release.
    bool retry = false;
    if (g.fixed && !finish) {
        for (int i = 0; i < g.count; ++i) {
            const auto& peer = g.tabs[i];
            if (i != k && peer.catchUp && peer.waiting &&
                !EqualRect(&peer.managed, &g.shared)) {
                retry = true;
                break;
            }
        }
    }
    // Location notifications and the timer often observe the same frame.
    if (!finish && !retry && !g.zoom && !lead.closed && !lead.waiting &&
        lead.motionChecked && GetTickCount64() - lead.motionChecked < 200 &&
        EqualRect(&g.shared, &g.cachedBounds)) {
        DWORD pid = 0;
        RECT current{}, expected = OuterAt(lead, g.shared);
        if (GetWindowThreadProcessId(h, &pid) == lead.member.initial.tid &&
            pid == lead.member.initial.pid && GetWindowRect(h, &current) &&
            EqualRect(&current, &expected))
               return true;
    }
    Info a;
    if (!MotionLive(lead, a) || a.maximized || a.minimized ||
        g.zoom || a.dpi != scale)
        return false;
    const RECT& r = a.rect;
    bool same = EqualRect(&r, &g.shared);
    bool sizing = r.right - r.left != g.shared.right - g.shared.left ||
        r.bottom - r.top != g.shared.bottom - g.shared.top;
    if (!finish && !retry && same && EqualRect(&r, &g.cachedBounds))
        return true;
    if (!finish && sizing && g.resizeSample &&
        GetTickCount64() - g.resizeSample < 15)
        return true;
    if (sizing)
        g.resizeSample = GetTickCount64();
    if (finish)
        g.resizeSample = 0;
    // A native caption click can end a move loop without moving the frame.
    // Reconcile pending peers below, but leave the strip and dividers alone.
    if (!same || !EqualRect(&r, &g.cachedBounds))
        TrackBarPosition(g, r);
    if (!finish && same && !retry)
        return true;
    if (GetForegroundWindow() != h)
        return false;
    g.sampled = nullptr;
    g.shared = lead.managed = r;
    lead.waiting = lead.blocked = lead.catchUp = false;
    // Send visible panes their new positions before updating covered tabs.
    int order[maxTabs]{};
    int head = 0, tail = g.count;
    for (int j = 0; j < g.count; ++j) {
        if (!g.fixed || InSplit(g, g.tabs[j].member.h))
            order[head++] = j;
        else
            order[--tail] = j;
    }
    for (int n = 0; n < g.count; ++n) {
        const int i = order[n];
        if (i == k)
            continue;
        auto& t = g.tabs[i];
        if (same && !finish && !t.catchUp)
            continue;
        Info peer;
        if (!MotionLive(t, peer) || peer.minimized || peer.maximized ||
            peer.dpi != a.dpi || GetForegroundWindow() != h) {
            t.catchUp = true;
            continue;
        }
        if (!finish && (sizing ? DeferResize(t, peer, r) :
            DeferPeer(t, peer, r)))
            continue;
        if (finish && t.waiting && EqualRect(&t.managed, &r) &&
            !EqualRect(&peer.rect, &r) && GetTickCount64() - t.sent < 96)
            continue;
        if (EqualRect(&peer.rect, &t.managed))
            t.waiting = false;
        // An older asynchronous placement can still be in the queue.
        if (!t.waiting && EqualRect(&peer.rect, &r)) {
            t.managed = r;
            t.catchUp = t.blocked = false;
        } else
            t.catchUp = !Request(t, r, &peer);
    }
    return true;
}

bool HoldSidebar(HWND);
bool SlidingNow();
bool Down(int vk);
int Primary();
namespace Attention {
UINT message = 0;
bool registered = false;
bool marked(const Tab& t) {
    return opt.attentionIndicators && t.attention && !t.closed &&
        !t.unavailable;
}

void set(Group& g, Tab& t, bool value) {
    if (t.attention == value)
        return;
    t.attention = value;
    HWND bar = backs[Id(g) - 1].h;
    if (bar)
        InvalidateRect(bar, nullptr, FALSE);
}

void configure(bool enable) {
    if (!enable) {
        if (registered)
            DeregisterShellHookWindow(controller);
        registered = false;
        for (auto& g : groups)
            for (int i = 0; i < g.count; i++)
                set(g, g.tabs[i], false);
        return;
    }
    if (!controller || registered)
        return;
    message = RegisterWindowMessageW(L"SHELLHOOK");
    registered = message && RegisterShellHookWindow(controller);
    Wh_Log(L"attention listener=%d", int(registered));
}

void flash(HWND h) {
    if (!opt.attentionIndicators || !h)
        return;
    auto g = FindGroup(h);
    if (!g) {
        h = GetAncestor(h, GA_ROOTOWNER);
        g = FindGroup(h);
    }
    if (!g)
        return;
    int i = g->Index(h);
    if (i < 0)
        return;
    auto& t = g->tabs[i];
    HWND fg = GetForegroundWindow();
    if (t.closed || t.unavailable || t.attention || fg == h ||
        (fg && GetAncestor(fg, GA_ROOTOWNER) == h))
        return;
    DWORD pid = 0;
    if (GetWindowThreadProcessId(h, &pid) != t.member.initial.tid ||
        pid != t.member.initial.pid)
        return;
    set(*g, t, true);
    Wh_Log(L"attention group=%d tab=%d", Id(*g), i + 1);
}

void acknowledge(HWND fg) {
    if (!opt.attentionIndicators || !fg)
        return;
    HWND root = nullptr;
    for (auto& g : groups)
        for (int i = 0; i < g.count; i++) {
            auto& t = g.tabs[i];
            if (!t.attention)
                continue;
            if (!root)
                root = GetAncestor(fg, GA_ROOTOWNER);
            if (t.member.h == fg || (root && t.member.h == root))
                set(g, t, false);
        }
}
} // namespace Attention
void PositionDivider(Group& g);
bool AdjustingDivider();
// Do not rotate the foreground and background strips on a short native
// focus handoff. Never hold a different app or a real dialog.
bool NativeHandoff(HWND fg) {
    static HWND held = nullptr;
    static ULONGLONG since = 0;
    auto g = displayed && fg != displayed ? FindGroup(displayed) : nullptr;
    if (!g || g->sleeping || nativeMove || SlidingNow() ||
        !IsWindowVisible(strip)) {
        held = nullptr;
        return false;
    }
    const auto& t = g->tabs[g->Index(displayed)];
    DWORD pid = 0;
    if (t.closed || IsIconic(displayed) || !IsWindowVisible(displayed) ||
        GetWindowThreadProcessId(displayed, &pid) != t.member.initial.tid ||
        pid != t.member.initial.pid) {
        held = nullptr;
        return false;
    }
    if (fg) {
        wchar_t cls[64]{};
        DWORD owner = 0;
        GetWindowThreadProcessId(fg, &owner);
        if (owner != pid || GetAncestor(fg, GA_ROOTOWNER) != displayed ||
            !GetClassNameW(fg, cls, 64) ||
            (wcscmp(cls, L"XamlExplorerHostIslandWindow") &&
            wcscmp(cls, L"ShellTabWindowClass") &&
            wcscmp(cls, L"Microsoft.UI.Content.DesktopChildSiteBridge"))) {
            held = nullptr;
            return false;
        }
    }
    const auto now = GetTickCount64();
    if (held != displayed) {
        held = displayed;
        since = now;
    }
    return now - since < 150;
}

void MaintainStripLayer(HWND member) {
    if (displayed != member || GetForegroundWindow() != member) {
        ReleaseStripLayer();
        return;
    }
    if (focusHookReady && SetStripLayer(true))
        return;
    // Without a foreground hook use normal stacking only.
    if (!BehindMember(strip, member))
        return;
    HWND previous = GetWindow(member, GW_HWNDPREV);
    if (previous == strip || GetForegroundWindow() != member)
        return;
    if (previous && (GetWindowLongPtrW(previous, GWL_EXSTYLE) & WS_EX_TOPMOST))
        previous = HWND_TOP;
    SetWindowPos(strip, previous, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE |
        SWP_NOACTIVATE | SWP_NOOWNERZORDER);
}

void RefreshStrip() {
    if (AdjustingDivider())
        return;
    if (opt.followWindows && GetTickCount64() >= nextThemeCheck) {
        bool previous = opt.light;
        ResolveTheme();
        if (previous != opt.light)
            for (auto& b : backs)
                if (b.h)
                    InvalidateRect(b.h, nullptr, FALSE);
    }
    if (dirty.exchange(false)) {
        ClearLabels();
        ReadOptions();
        Attention::configure(opt.attentionIndicators);
        for (auto& b : backs) {
            if (b.h)
                InvalidateRect(b.h, nullptr, FALSE);
        }
        closeDown = nullptr;
        revealX = pressX = false;
        wheelDelta = 0;
        InvalidateRect(strip, nullptr, FALSE);
    }
    RefreshTint();
    HWND fg = GetForegroundWindow();
    if (NativeHandoff(fg))
        return;
    Attention::acknowledge(fg);
    Confirm(fg);
    CheckMinimize(fg);
    auto p = FindGroup(fg);
    if (p)
        p->lastActive = GetTickCount64();
    if (AnyGroups() && OverlayVisible(fg)) {
        for (auto& back : backs)
            HideBack(back);
        PauseStrip(L"overlay");
        return;
    }
    for (auto& group : groups)
        if (group.expanded && group.count) {
            RECT bounds{};
            POINT pt{};
            HWND h = backs[Id(group) - 1].h;
            if (HoldSidebar(h))
                continue;
            if (!IsWindowVisible(h) || !GetCursorPos(&pt) ||
                !GetWindowRect(h, &bounds) || !PtInRect(&bounds, pt))
                ExpandSidebar(group, false, GetDpiForWindow(h));
        }
    SelectSurface(p);
    RefreshBacks(p);
    if (!p) {
        PauseStrip(L"other-focus");
        return;
    }
    if (displayed == fg && IsWindowVisible(strip) && !p->sleeping) {
        GUITHREADINFO ui{};
        ui.cbSize = sizeof(ui);
        if (GetGUIThreadInfo(0, &ui) && (ui.flags & GUI_INMOVESIZE)) {
            StartNativeTracking(fg);
            if (nativeMove == fg && TrackNative(*p, fg))
                return;
        }
    }
    if (displayed != fg) {
        revealX = pressX = false;
        closeDown = pressed = nullptr;
        hotClose = hover = -1;
        p->sampled = nullptr;
        if (displayed)
            lastState = L"";
    }
    Info now[maxTabs];
    FollowPane(*p, fg);
    if (!View(*p, fg, now)) {
        PauseStrip(L"member-unavailable");
        return;
    }
    StackPair(*p, fg);
    const auto& a = now[p->Index(fg)];
    MONITORINFO m{};
    m.cbSize = sizeof(m);
    RECT frame{}, pos{}, old{};
    if (FAILED(DwmGetWindowAttribute(fg, DWMWA_EXTENDED_FRAME_BOUNDS,
        &frame, sizeof(frame))) || frame.right <= frame.left ||
        frame.bottom <= frame.top)
        frame = PaneBounds(p->tabs[p->Index(fg)], a.rect);
    if (!a.maximized && (p->fixed || p->vertical)) {
        auto& current = p->tabs[p->Index(fg)];
        frame = WholeFrame(current, frame, a.rect);
        if (current.waiting && !EqualRect(&a.rect, &current.managed) &&
            GetTickCount64() - current.sent < 1000)
            frame = ShiftEdges(current.managed, ShiftEdges(frame, a.rect, -1));
    }
    // Ignore small DWM margin changes during a repaint of the same frame.
    const bool stableFrame = !a.maximized && a.dpi == scale &&
        p->cachedFrame.right > p->cachedFrame.left && p->cachedFrame.bottom >
        p->cachedFrame.top && std::labs(frame.left - p->cachedFrame.left) <=
        2 && std::labs(frame.top - p->cachedFrame.top) <= 2 &&
        std::labs(frame.right - p->cachedFrame.right) <= 2 &&
        std::labs(frame.bottom - p->cachedFrame.bottom) <= 2;
    if ((SlidingNow() || nativeMove || stableFrame) && displayed == fg &&
        EqualRect(&a.rect, &p->cachedBounds))
        frame = p->cachedFrame;
    else {
        p->cachedBounds = a.rect;
        p->cachedFrame = frame;
    }
    if (!GetMonitorInfoW(MonitorFromWindow(fg, MONITOR_DEFAULTTONULL), &m)) {
        PauseStrip(L"monitor", GetLastError());
        return;
    }
    auto& t = p->tabs[p->Index(fg)];
    if (!a.maximized)
        t.reservedZoom = {};
    bool reserved = a.maximized && EqualRect(&t.reservedZoom, &a.rect);
    RECT goal = ReserveBar(*p, a.rect, frame, m.rcWork, a.dpi, a.maximized);
    RECT full = ZoomBase(reserved ? t.beforeZoom : a.rect, m.rcWork, a.dpi);
    if (a.maximized)
        goal = ZoomContent(*p, full, a.dpi);
    bool pendingMove = t.waiting && !EqualRect(&a.rect, &t.managed) &&
        GetTickCount64() - t.sent < 1000;
    bool adjusting = !pendingMove && !EqualRect(&goal, &a.rect);
    if (adjusting) {
        GUITHREADINFO ui{};
        ui.cbSize = sizeof(ui);
        auto nowMs = GetTickCount64();
        if (!EqualRect(&goal, &t.lastAttempt)) {
            t.attempts = 0;
            t.lastAttempt = goal;
        }
        if (t.attempts < 2 && (!t.attempts || nowMs - t.adjustedAt > 500) &&
            GetGUIThreadInfo(a.tid, &ui) && !(ui.flags & GUI_INMOVESIZE) &&
            GetForegroundWindow() == fg && goal.bottom - goal.top >= 100) {
            t.attempts++;
            t.adjustedAt = nowMs;
            bool accepted = Place(fg, a.maximized ? goal : OuterAt(t, goal));
            if (accepted && !a.maximized) {
                t.waiting = t.blocked = false;
                t.managed = goal;
            }
            if (accepted && a.maximized) {
                t.beforeZoom = full;
                t.reservedZoom = goal;
            }
        }
        if (t.attempts >= 2 && nowMs - t.adjustedAt > 600) {
            if (t.attempts == 2) {
                Wh_Log(L"top space refused group=%d zoom=%d", Id(*p),
                    (int) a.maximized);
                ++t.attempts;
            }
            adjusting = false;
        }
    } else
        t.attempts = 0;
    if (a.maximized) {
        frame = ZoomContent(*p, m.rcWork, a.dpi);
    }
    if (!GroupBar(*p, frame, m.rcWork, a.dpi, pos)) {
        PauseStrip(L"no-space");
        return;
    }
    if (fg != GetForegroundWindow()) {
        PostMessageW(controller, focusNotice, 0, 0);
        return;
    }
    bool aligned = !adjusting && Sync(*p, fg, now);
    // One slow or minimized peer must not prevent the other aligned
    // windows from regaining their insets after a switch or resize.
    if (!adjusting && !nativeMove && !SlidingNow() && !Down(Primary()))
        UpdateStackShadows(*p, fg, now);
    UpdateLabels(*p, strip, a.dpi);
    if (fg != GetForegroundWindow()) {
        PostMessageW(controller, focusNotice, 0, 0);
        return;
    }
    if (displayed != fg || scale != a.dpi || !GetWindowRect(strip, &old) ||
        !EqualRect(&old, &pos) || !IsWindowVisible(strip)) {
        scale = a.dpi;
        displayed = fg;
        if (!SetWindowPos(strip, HWND_TOP, pos.left, pos.top,
            pos.right - pos.left, pos.bottom - pos.top,
            SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER)) {
            PauseStrip(L"show-failed", GetLastError());
            return;
        }
        InvalidateRect(strip, nullptr, FALSE);
        UpdateWindow(strip);
        PCWSTR mode = a.maximized ? L"max-top" : L"above";
        if (wcscmp(lastState, mode)) {
            lastState = mode;
            RECT actual{};
            GetWindowRect(strip, &actual);
            DWORD cloak = 0;
            HRESULT hr = DwmGetWindowAttribute(strip, DWMWA_CLOAKED,
                &cloak, sizeof(cloak));
            POINT center{(actual.left + actual.right) / 2,
                (actual.top + actual.bottom) / 2};
            Wh_Log(L"strip mode=%ls rect=(%ld,%ld,%ld,%ld) visible=%d hit=%d cloak=%lu hr=0x%08lx aligned=%d",
                mode, actual.left, actual.top, actual.right, actual.bottom,
                (int) IsWindowVisible(strip), WindowFromPoint(center) == strip,
                cloak, (DWORD) hr, (int) aligned);
        }
    }
    MaintainStripLayer(fg);
    PositionDivider(*p);
}

void Fill(HDC dc, RECT r, COLORREF color) {
    SetDCBrushColor(dc, color);
    FillRect(dc, &r, (HBRUSH) GetStockObject(DC_BRUSH));
}

// Antialias just the curved edges into the off-screen buffer.
void Pill(HDC dc, RECT b, int radius, COLORREF base, COLORREF edge,
    COLORREF fill, int stroke, COLORREF rightBase = 0xffffffffu,
    bool overlay = false) {
    if (rightBase == 0xffffffffu)
        rightBase = base;
    int w = b.right - b.left, h = b.bottom - b.top;
    if (w < 2 || h < 2)
        return;
    if (radius > w / 2)
        radius = w / 2;
    if (radius > h / 2)
        radius = h / 2;
    auto mix = [](COLORREF a, COLORREF z, double alpha)->COLORREF{
        if (alpha <= 0)
            return a;
        if (alpha >= 1)
            return z;
        auto blend = [alpha](int x, int y) {
            return int(x + (y - x) * alpha + 0.5);
        };
        return RGB(blend(GetRValue(a), GetRValue(z)), blend(GetGValue(a),
            GetGValue(z)), blend(GetBValue(a), GetBValue(z)));
    };
    int side = radius > stroke ? radius : stroke;
    for (int y = 0; y < h; y++) {
        int dy = y < h - 1 - y ? y : h - 1 - y;
        Fill(dc, {b.left + side, b.top + y, b.right - side, b.top + y + 1},
            dy < stroke ? edge : fill);
        for (int x = 0; x < side; x++) {
            double dist;
            if (x < radius && dy < radius) {
                double u = radius - x - 0.5, v = radius - dy - 0.5;
                dist = radius - std::sqrt(u * u + v * v);
            } else
                dist = (x < dy ? x : dy) + 0.5;
            auto shade = [&](COLORREF under) {
                return edge == fill ? mix(under, fill, dist + 0.5) :
                    mix(mix(under, edge, dist + 0.5), fill,
                        dist - stroke + 0.5);
            };
            // The incoming tab overlaps a painted pill. Preserve its curved
            // corners and blend only the antialiased boundary pixels.
            if (overlay && dist < 0.5) {
                if (dist > -0.5) {
                    for (int u : {int(b.left + x), int(b.right - 1 - x)})
                        SetPixelV(dc, u, b.top + y,
                            shade(GetPixel(dc, u, b.top + y)));
                }
                continue;
            }
            COLORREF c = shade(base);
            SetPixelV(dc, b.left + x, b.top + y, c);
            SetPixelV(dc, b.right - 1 - x, b.top + y,
                rightBase == base ? c : shade(rightBase));
        }
    }
}

// Both diagonals share the hover disc's pixel center, independent of font metrics.
struct GroupTone {
    PCWSTR name;
    COLORREF day, night;
};
constexpr GroupTone tones[] = {
    {L"Blue", RGB(0, 100, 255), RGB(112, 177, 255)},
    {L"Teal", RGB(0, 116, 117), RGB(89, 213, 204)},
    {L"Green", RGB(26, 121, 59), RGB(126, 211, 136)},
    {L"Amber", RGB(164, 96, 0), RGB(255, 195, 84)},
    {L"Coral", RGB(198, 59, 46), RGB(255, 135, 118)},
    {L"Rose", RGB(180, 37, 110), RGB(255, 142, 201)},
    {L"Violet", RGB(114, 58, 197), RGB(189, 156, 255)},
    {L"Graphite", RGB(76, 88, 106), RGB(190, 201, 218)}
};
constexpr UINT toneFirst = 42000, toneCount = sizeof(tones) / sizeof(tones[0]),
    pinTab = 41999;
COLORREF GroupInk(unsigned i, bool light) {
    const auto& c = tones[i < toneCount ? i : 0];
    return light ? c.day : c.night;
}

COLORREF PickerMix(COLORREF a, COLORREF b, int percent) {
    auto part = [percent](int l, int z) {
        return (l * (100 - percent) + z * percent + 50) / 100;
    };
    return RGB(part(GetRValue(a), GetRValue(b)), part(GetGValue(a),
        GetGValue(b)), part(GetBValue(a), GetBValue(b)));
}

int HoverMode(const HoverStyle& style) {
    return style.mode < 0 ? int(opt.hoverOutline) : style.mode;
}

COLORREF HoverTone(const HoverStyle& style, int mode, int theme, bool bright) {
    auto c = style.tone[mode][theme];
    if (c == 0xffffffffu)
        c = opt.hoverTone[mode][theme];
    if (c != 0xffffffffu)
        return c;
    if (mode)
        return bright ? RGB(117, 131, 149) : RGB(151, 164, 181);
    return bright ? RGB(210, 212, 214) : RGB(62, 64, 68);
}

struct HoverPaint {
    COLORREF fill, line;
};
HoverPaint HoverColors(const HoverStyle& style, int theme, bool bright,
    COLORREF surface) {
    int mode = HoverMode(style);
    auto color = PickerMix(surface, HoverTone(style, mode, theme, bright),
        style.opacity[mode][theme]);
    return {mode ? surface : color, color};
}

bool BrightTab(COLORREF c) {
    return 299 * GetRValue(c) + 587 * GetGValue(c) + 114 *
        GetBValue(c) >= 140000;
}

COLORREF HoverGlyph(COLORREF background) {
    return BrightTab(background) ? RGB(25, 34, 44) : RGB(242, 245, 248);
}

HoverPaint ControlHover(const HoverStyle& style, int theme, bool light,
    COLORREF surface, bool overTab) {
    auto paint = HoverColors(style, theme, light, surface);
    // A filled tab can have the same color as its close button. Keep the
    // selected fill and separate the button with a fine contrasting rim.
    if (overTab && !HoverMode(style) && style.opacity[0][theme] > 0) {
        paint.line = PickerMix(paint.fill, HoverGlyph(paint.fill),
            (style.opacity[0][theme] * 24 + 50) / 100);
    }
    return paint;
}

void TabCross(HDC dc, int cx, int cy, UINT dpi, COLORREF bg, COLORREF ink) {
    const double scaleFactor = dpi / 96.0;
    const double tip = 3.35 * scaleFactor;
    const double halfStroke = 0.61 * scaleFactor;
    int extent = static_cast<int>(std::ceil(tip + halfStroke + 0.5));
    for (int y = 0; y < extent; ++y)
        for (int x = 0; x < extent; ++x) {
            double u = x + 0.5, v = y + 0.5;
            double p = (u + v) * 0.5;
            if (p > tip)
                p = tip;
            double a = halfStroke + 0.5 - std::sqrt((u - p) * (u - p) +
                (v - p) * (v - p));
            if (a <= 0)
                continue;
            if (a > 1)
                a = 1;
            auto mix = [a](int from, int to) {
                return int(from + (to - from) * a + 0.5);
            };
            COLORREF c = RGB(mix(GetRValue(bg), GetRValue(ink)),
                mix(GetGValue(bg), GetGValue(ink)),
                mix(GetBValue(bg), GetBValue(ink)));
            SetPixelV(dc, cx + x, cy + y, c);
            SetPixelV(dc, cx - 1 - x, cy + y, c);
            SetPixelV(dc, cx + x, cy - 1 - y, c);
            SetPixelV(dc, cx - 1 - x, cy - 1 - y, c);
        }
}

bool CanReopen();
bool SortingTab();
// Keep the opaque GDI path untouched unless transparency is requested.
void StripAlpha(DWORD* pixels, size_t count, COLORREF base, int percent) {
    DWORD key = (DWORD(GetRValue(base)) << 16) | (DWORD(GetGValue(base)) << 8) |
        GetBValue(base);
    unsigned a = (255u * (100 - percent) + 50) / 100;
    auto pre = [a](unsigned c) {
        return (c * a + 127) / 255;
    };
    DWORD tint = (a << 24) | (pre(GetRValue(base)) << 16) |
        (pre(GetGValue(base)) << 8) | pre(GetBValue(base));
    for (size_t i = 0; i < count; ++i) {
        DWORD rgb = pixels[i] & 0xffffffu;
        pixels[i] = rgb == key ? tint : rgb | 0xff000000u;
    }
}

bool SetStripLayer(HWND h, bool enabled) {
    LONG_PTR old = GetWindowLongPtrW(h, GWL_EXSTYLE);
    LONG_PTR style = enabled ? old | WS_EX_LAYERED :
        old & ~LONG_PTR(WS_EX_LAYERED);
    if (style == old)
        return true;
    SetLastError(0);
    return SetWindowLongPtrW(h, GWL_EXSTYLE, style) != 0 || !GetLastError();
}

// Position the badge relative to the icon cell, including narrow rails.
RECT BadgeRect(int x, int y, int size) {
    int d = (std::max)(1, (size * 11 + 8) / 16);
    int dx = (size * 10 + 8) / 16, dy = (size * 7 + 8) / 16;
    return {x + dx, y + dy, x + dx + d, y + dy + d};
}

void DrawMemberIcon(HDC dc, const Label& l, int x, int y, int size, COLORREF bg,
    bool compact = false) {
    if (l.favicon && compact)
        x -= (size * 2 + 8) / 16;
    DrawIconEx(dc, x, y, l.icon, size, size, 0, nullptr, DI_NORMAL);
    if (!l.favicon)
        return;
    auto b = BadgeRect(x, y, size);
    int pad = (std::max)(1, (size + 8) / 16);
    RECT halo{b.left - pad, b.top - pad, b.right + pad, b.bottom + pad};
    Pill(dc, halo, (halo.bottom - halo.top) / 2, bg, bg, bg, 1);
    DrawIconEx(dc, b.left, b.top, l.favicon, b.right - b.left, b.bottom - b.top,
        0, nullptr, DI_NORMAL);
}

// The observer only publishes grouped PIDs and consumes cached levels.
// All audio COM objects live on one MTA thread. Mixer writes require an explicit speaker click.
namespace Playback {
struct Targets {
    DWORD ids[maxMembers]{};
    unsigned count = 0;
    bool contains(DWORD id) const {
        return id && std::find(ids, ids + count, id) != ids + count;
    }
    void add(DWORD id) {
        if (id && count < maxMembers && !contains(id))
            ids[count++] = id;
    }
};
struct Hits {
    Targets apps;
    ULONGLONG until[maxMembers]{};
    void keep(DWORD id, ULONGLONG expiry) {
        apps.add(id);
        for (unsigned i = 0; i < apps.count; i++)
            if (apps.ids[i] == id)
                until[i] = expiry;
    }
    Targets active(const Targets& wanted, ULONGLONG now) const {
        Targets out;
        for (unsigned i = 0; i < apps.count; i++)
            if (now < until[i] && wanted.contains(apps.ids[i]))
                out.add(apps.ids[i]);
        return out;
    }
};
struct Process {
    DWORD pid, parent;
    std::wstring name;
};
DWORD owner(DWORD pid, const Targets& wanted,
    const std::vector<Process>& tree) {
    // Follow same-executable helpers only. Never attribute all launched
    // applications to their parent Explorer window.
    const std::wstring* name = nullptr;
    for (int hop = 0; pid && hop < 12; hop++) {
        auto it = std::find_if(tree.begin(), tree.end(),
            [pid](const Process& x) {
            return x.pid == pid;
        });
        if (it == tree.end() || (name && _wcsicmp(name->c_str(),
            it->name.c_str())))
            return 0;
        if (wanted.contains(pid))
            return pid;
        name = &it->name;
        pid = it->parent;
    }
    return 0;
}

std::vector<Process> processes() {
    std::vector<Process> out;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32W e{};
        e.dwSize = sizeof(e);
        if (Process32FirstW(snap, &e))
            do {
            out.push_back({e.th32ProcessID, e.th32ParentProcessID,
                e.szExeFile});
        } while (Process32NextW(snap, &e));
        CloseHandle(snap);
    }
    return out;
}

template <class T> struct Ref {
    T* p = nullptr;
    Ref() = default;
    Ref(const Ref&) = delete;
    Ref& operator= (const Ref&) = delete;
    Ref(Ref && r) noexcept : p(r.p) {
        r.p = nullptr;
    }
    ~Ref() {
        if (p)
            p->Release();
    }
    T* operator->() const {
        return p;
    }
    void** put() {
        return reinterpret_cast<void**>(&p);
    }
};
// Some Windhawk headers only forward-declare IAudioMeterInformation.
// Keep the COM layout private so either SDK form works without redeclaration.
struct SessionPeakMeter : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float *) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT, float *) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD*) = 0;
};
constexpr GUID sessionPeakMeterIID = {0xc02216f6, 0x8c67, 0x4b5b,
    {0x9d, 0x00, 0xd0, 0x08, 0xe7, 0x3e, 0x00, 0x64}};
struct Meter {
    DWORD app = 0;
    Ref<SessionPeakMeter> level;
    Ref<ISimpleAudioVolume> volume;
    bool isMuted() const {
        BOOL state = FALSE;
        return volume.p && SUCCEEDED(volume->GetMute(&state)) && state;
    }
    bool playingAfterMuteCheck() const {
        float gain = 1, peak = 0;
        if (FAILED(level->GetPeakValue(&peak)) || !(peak > 0.0001f))
            return false;
        if (volume.p && SUCCEEDED(volume->GetMasterVolume(&gain)) && gain <= 0)
            return false;
        return true;
    }
};
void sampleLevels(const std::vector<Meter>& meters, Targets& peaks,
    Targets& quiet) {
    for (const auto& m : meters) {
        if (m.isMuted())
            quiet.add(m.app);
        else if (m.playingAfterMuteCheck())
            peaks.add(m.app);
    }
}

bool stopping() {
    return WaitForSingleObject(stopEvent, 0) != WAIT_TIMEOUT;
}

void scan(const Targets& wanted, std::vector<Meter>& meters) {
    meters.clear();
    Ref<IMMDeviceEnumerator> enumerator;
    Ref<IMMDeviceCollection> devices;
    UINT n = 0;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
        CLSCTX_INPROC_SERVER, __uuidof(IMMDeviceEnumerator), enumerator.put()))
        || FAILED(enumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE,
        &devices.p)) || FAILED(devices->GetCount(&n)))
        return;
    std::vector<Process> tree;
    bool loaded = false;
    for (UINT i = 0; i < n && !stopping(); i++) {
        Ref<IMMDevice> device;
        Ref<IAudioSessionManager2> manager;
        Ref<IAudioSessionEnumerator> sessions;
        int count = 0;
        if (FAILED(devices->Item(i, &device.p)) ||
            FAILED(device->Activate(__uuidof(IAudioSessionManager2),
            CLSCTX_ALL, nullptr, manager.put())) ||
            FAILED(manager->GetSessionEnumerator(&sessions.p)) ||
            FAILED(sessions->GetCount(&count)))
            continue;
        for (int j = 0; j < count && !stopping(); j++) {
            Ref<IAudioSessionControl> control;
            Ref<IAudioSessionControl2> session;
            DWORD pid = 0;
            if (FAILED(sessions->GetSession(j, &control.p)) ||
                FAILED(control->QueryInterface(__uuidof(IAudioSessionControl2),
                session.put())) || session->GetProcessId(&pid) != S_OK || !pid)
                continue;
            if (!wanted.contains(pid)) {
                if (!loaded) {
                    tree = processes();
                    loaded = true;
                }
                pid = owner(pid, wanted, tree);
                if (!pid)
                    continue;
            }
            Meter m;
            m.app = pid;
            if (FAILED(control->QueryInterface(sessionPeakMeterIID,
                m.level.put())))
                continue;
            control->QueryInterface(__uuidof(ISimpleAudioVolume),
                m.volume.put());
            meters.push_back(std::move(m));
        }
    }
}

void applyMute(const std::vector<Meter>& meters, DWORD id, bool mute) {
    for (const auto& m : meters)
        if (id && m.app == id && m.volume.p) {
            BOOL current = FALSE;
            if (FAILED(m.volume->GetMute(&current)) || bool(current) == mute)
                continue;
            HRESULT hr = m.volume->SetMute(mute ? TRUE : FALSE, nullptr);
            if (FAILED(hr))
                Wh_Log(L"session mute failed hr=0x%08lX", DWORD(hr));
        }
}

struct Change {
    HWND window;
    DWORD pid, tid;
    bool mute;
};
std::vector<Change> pendingChanges;
// Caller holds guard. Multiple clicks for the same process replace pending work.
void QueueMute(const Change& request) {
    auto existing = std::find_if(pendingChanges.begin(), pendingChanges.end(),
        [&](const Change& change) {
            return change.pid == request.pid;
        });
    if (existing != pendingChanges.end())
        *existing = request;
    else if (pendingChanges.size() < maxMembers)
        pendingChanges.push_back(request);
}

Targets silenced, shownMuted;
SRWLOCK guard = SRWLOCK_INIT;
Targets requested, shown;
Hits published;
HANDLE wake = nullptr, thread = nullptr;
DWORD WINAPI run(void*) {
    HRESULT initialized = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(initialized)) {
        Wh_Log(L"audio initialization failed hr=0x%08lX", DWORD(initialized));
        return 0;
    }
    {
        HANDLE events[] = {stopEvent, wake};
        std::vector<Meter> meters;
        ULONGLONG next = 0;
        Targets previous;
        for (;;) {
            DWORD rc = WaitForMultipleObjects(2, events, FALSE,
                next ? 1500 : INFINITE);
            if (rc == WAIT_TIMEOUT) {
                meters.clear();
                next = 0;
                continue;
            }
            if (rc != WAIT_OBJECT_0 + 1)
                break;
            std::vector<Change> changes;
            AcquireSRWLockExclusive(&guard);
            Targets target = requested;
            changes.swap(pendingChanges);
            ReleaseSRWLockExclusive(&guard);
            auto now = GetTickCount64();
            if (!target.count) {
                meters.clear();
                next = 0;
                continue;
            }
            if (!changes.empty() || now >= next ||
                target.count != previous.count || !std::equal(target.ids,
                target.ids + target.count, previous.ids)) {
                scan(target, meters);
                previous = target;
                next = now + 1500;
            }
            for (const auto& change : changes) {
                DWORD pid = 0;
                if (target.contains(change.pid) &&
                    GetWindowThreadProcessId(change.window,
                    &pid) == change.tid && pid == change.pid &&
                    WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT)
                    applyMute(meters, pid, change.mute);
            }
            if (stopping())
                break;
            Targets peaks, quiet;
            sampleLevels(meters, peaks, quiet);
            AcquireSRWLockExclusive(&guard);
            if (!requested.count || requested.count != target.count ||
                !std::equal(target.ids, target.ids + target.count,
                requested.ids)) {
                ReleaseSRWLockExclusive(&guard);
                continue;
            }
            Hits fresh;
            silenced = {};
            for (unsigned i = 0; i < target.count; i++) {
                DWORD id = target.ids[i];
                if (peaks.contains(id))
                    fresh.keep(id, now + 950);
                else if (quiet.contains(id))
                    silenced.add(id);
                else
                    for (unsigned k = 0; k < published.apps.count; k++)
                        if (published.apps.ids[k] == id &&
                            published.until[k] > now)
                            fresh.keep(id, published.until[k]);
            }
            published = fresh;
            ReleaseSRWLockExclusive(&guard);
        }
    }
    CoUninitialize();
    return 0;
}

ULONGLONG retryAfter = 0;
void poll() {
    if (stopping())
        return;
    Targets target;
    if (opt.audioIndicators)
        for (auto& g : groups)
            for (int i = 0; i < g.count; i++)
                if (!g.tabs[i].closed && !g.tabs[i].unavailable)
                    target.add(g.tabs[i].member.initial.pid);
    if (!target.count && !shown.count && !requested.count)
        return;
    if (thread && WaitForSingleObject(thread, 0) == WAIT_OBJECT_0) {
        CloseHandle(thread);
        thread = nullptr;
        requested = {};
        published = {};
        silenced = {};
        pendingChanges.clear();
        shown = {};
        shownMuted = {};
        retryAfter = GetTickCount64() + 10000;
        for (auto& b : backs)
            if (b.h && IsWindowVisible(b.h))
                InvalidateRect(b.h, nullptr, FALSE);
    }
    // Reordering a group should not trigger fresh endpoint enumeration.
    if (target.count > 1)
        std::sort(target.ids, target.ids + target.count);
    if (target.count && !thread && GetTickCount64() >= retryAfter) {
        if (!wake)
            wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (wake)
            thread = CreateThread(nullptr, 0, run, nullptr, 0, nullptr);
        if (!thread) {
            Wh_Log(L"audio worker failed error=%lu", GetLastError());
            retryAfter = GetTickCount64() + 10000;
        }
    }
    if (!thread)
        return;
    AcquireSRWLockExclusive(&guard);
    bool send = target.count || requested.count;
    requested = target;
    if (!target.count) {
        published = {};
        silenced = {};
        pendingChanges.clear();
    }
    auto current = published.active(target, GetTickCount64());
    Targets mutedNow;
    for (unsigned i = 0; i < silenced.count; i++)
        if (target.contains(silenced.ids[i])) {
            current.add(silenced.ids[i]);
            mutedNow.add(silenced.ids[i]);
        }
    ReleaseSRWLockExclusive(&guard);
    if (send)
        SetEvent(wake);
    if (mutedNow.count == shownMuted.count && std::equal(mutedNow.ids,
        mutedNow.ids + mutedNow.count, shownMuted.ids) &&
        current.count == shown.count && std::equal(current.ids,
        current.ids + current.count, shown.ids))
           return;
    for (auto& g : groups) {
        if (!g.count)
            continue;
        HWND bar = backs[Id(g) - 1].h;
        if (!bar || !IsWindowVisible(bar))
            continue;
        for (int i = 0; i < g.count; i++) {
            DWORD pid = g.tabs[i].member.initial.pid;
            if (shown.contains(pid) != current.contains(pid) ||
                shownMuted.contains(pid) != mutedNow.contains(pid)) {
                InvalidateRect(bar, nullptr, FALSE);
                break;
            }
        }
    }
    shown = current;
    shownMuted = mutedNow;
}

void stop() {
    if (thread) {
        SetEvent(stopEvent);
        JoinWorker(thread, L"audio");
        CloseHandle(thread);
    }
    if (wake)
        CloseHandle(wake);
    retryAfter = 0;
    thread = wake = nullptr;
    shown = {};
    requested = {};
    published = {};
    silenced = {};
    shownMuted = {};
    pendingChanges.clear();
}

// Cache exact painted client coordinates, including the vertical viewport.
struct Button {
    HWND bar, item;
    DWORD pid;
    RECT box;
    bool muted;
};
struct Buttons {
    Button tab[maxTabs]{};
};
Buttons buttons[maxGroups];
Button down{};
Button hit(HWND bar, POINT pt) {
    if (!opt.audioIndicators || !thread)
        return {};
    auto back = Background(bar);
    HWND anchor = back ? back->anchor : displayed;
    auto g = FindGroup(anchor);
    RECT client{};
    if (!g || !GetClientRect(bar, &client) || !PtInRect(&client, pt))
        return {};
    int i = PointOnBar(*g, client.right, client.bottom,
        back ? back->dpi : scale, anchor, pt.x, pt.y).index;
    if (i < 0 || i >= g->count)
        return {};
    auto& t = g->tabs[i];
    auto button = buttons[Id(*g) - 1].tab[i];
    if (button.bar != bar || !button.item || button.item != t.member.h ||
        t.closed || t.unavailable || button.pid != t.member.initial.pid ||
        !PtInRect(&button.box, pt))
           return {};
    return button;
}

void click(Button button) {
    auto g = FindGroup(button.item);
    if (!g || !thread || !opt.audioIndicators || stopping())
        return;
    int i = g->Index(button.item);
    Info info;
    if (i < 0 || !Live(g->tabs[i], info) || info.pid != button.pid)
        return;
    AcquireSRWLockExclusive(&guard);
    if (requested.contains(info.pid)) {
        Change request{button.item, info.pid, info.tid, !button.muted};
        QueueMute(request);
    }
    ReleaseSRWLockExclusive(&guard);
    SetEvent(wake);
}
} // namespace Playback

// A drag hover uses the normal tab hover color. It never signals a drop.
HWND fileHoverBar = nullptr, fileHoverTab = nullptr;
void SetFileHover(HWND bar, HWND tab) {
    if (fileHoverBar == bar && fileHoverTab == tab)
        return;
    if (fileHoverBar && fileHoverBar != bar)
        InvalidateRect(fileHoverBar, nullptr, FALSE);
    fileHoverBar = bar;
    fileHoverTab = tab;
    if (bar)
        InvalidateRect(bar, nullptr, FALSE);
}

// Move display slots during the gesture while leaving hit testing in the
// original coordinates. This prevents a wide label and a narrow icon from
// repeatedly trading places under a stationary pointer.
bool SplitArmed();
HWND ReadySplitTarget();
struct SortPreview {
    int index[maxTabs]{};
    int splitFirst = -1, splitCount = 0, moving = -1;

    SortPreview(const Group& g, Row& row, int from, int to) {
        SplitOrder order(g);
        for (int i = 0; i < g.count; ++i)
            index[i] = order.tab(i);
        splitFirst = order.first;
        splitCount = order.count;
        if (from < 0 || from >= g.count || to < 0 || to >= g.count ||
            g.locked || g.tabs[from].pinned || g.tabs[to].unavailable ||
            g.tabs[to].closed)
            return;
        to = (std::max)(to, PinCount(g));
        if (from == to || to >= g.count)
            return;
        const bool leaving = InSplit(g, g.tabs[from].member.h);
        if (leaving && InSplit(g, g.tabs[to].member.h))
            return;
        const int start = row.first, end = start + row.count;
        if (order.slot(from) < start || order.slot(from) >= end ||
            order.slot(to) < start || order.slot(to) >= end)
            return;
        int original[maxTabs]{};
        for (int i = 0; i < g.count; ++i)
            original[i] = i;
        if (from < to)
            std::rotate(original + from, original + from + 1,
                original + to + 1);
        else
            std::rotate(original + to, original + from, original + from + 1);
        SplitOrder after(g, original, leaving ? from : -1);
        int slots[maxTabs]{};
        for (int i = start; i < end; ++i) {
            slots[i] = order.slot(original[after.tab(i)]);
            if (slots[i] < start || slots[i] >= end)
                return;
        }
        splitFirst = after.first;
        splitCount = after.count;
        moving = from;
        Row before = row;
        for (int i = start; i < end; ++i) {
            const int slot = slots[i];
            index[i] = order.tab(slot);
            if (row.mixed && !g.vertical) {
                row.compact[i] = before.compact[slot];
                row.stops[i + 1] = row.stops[i] + before.stops[slot + 1] -
                    before.stops[slot];
            }
        }
    }
};

// Render the drop preview within the original hit target. The front
// tab covers the trailing end of the blue tab without displacing neighbors.
struct SplitCards {
    RECT back, front;
};
SplitCards SplitPreviewRects(RECT bounds, int unit) {
    const LONG width = bounds.right - bounds.left;
    const LONG height = bounds.bottom - bounds.top;
    const LONG overlap = (std::min)(width / 3, height / 2);
    const LONG inset = (std::min)(LONG(unit), height / 8);
    RECT back = bounds, front = bounds;
    front.left += (width - overlap) / 2;
    front.top += inset;
    front.bottom -= inset;
    back.right = front.left + overlap;
    return {back, front};
}

COLORREF StripSurface(const Group& g) {
    COLORREF color = g.stripTint[opt.light ? 1 : 0];
    if (color != 0xffffffffu)
        return color;
    if (opt.mica)
        return TintBlend(wallpaperColor, opt.light);
    return opt.light ? opt.day : opt.night;
}

void PaintStrip(HWND h) {
    PAINTSTRUCT ps{};
    HDC screen = BeginPaint(h, &ps);
    RECT r{};
    GetClientRect(h, &r);
    auto back = Background(h);
    HWND anchor = back ? back->anchor : displayed;
    UINT dpi = back ? back->dpi : scale;
    auto p = FindGroup(anchor);
    if (!p || !r.right || !r.bottom) {
        EndPaint(h, &ps);
        return;
    }
    HDC buffer = CreateCompatibleDC(screen);
    void* bits = nullptr;
    HBITMAP image = nullptr;
    int localAlpha = p->customAlpha[opt.light ? 1 : 0];
    int transparency = localAlpha < 0 ? opt.transparency : localAlpha;
    if (buffer && transparency > 0 && !GetWindow(h, GW_CHILD)) {
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = r.right;
        bi.bmiHeader.biHeight = -r.bottom;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        image = CreateDIBSection(screen, &bi, DIB_RGB_COLORS,
            &bits, nullptr, 0);
    }
    if (!image && buffer)
        image = CreateCompatibleBitmap(screen, r.right, r.bottom);
    if (!bits)
        SetStripLayer(h, false);
    HGDIOBJ oldImage = image ? SelectObject(buffer, image) : nullptr;
    HDC dc = oldImage ? buffer : screen;
    auto px = [dpi](int n) {
        return MulDiv(n, dpi, 96);
    };
    HFONT font = CreateFontW(-px(13), 0, 0, 0, FW_MEDIUM, FALSE, FALSE,
        FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    HFONT labelFont = opt.textSize == 13 ? nullptr :
        CreateFontW(-px(opt.textSize), 0, 0, 0, FW_MEDIUM, FALSE, FALSE,
        FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    HGDIOBJ prev = font ? SelectObject(dc, font) : nullptr;
    SetBkMode(dc, TRANSPARENT);
    auto row = RowFor(*p, r.right, dpi, anchor);
    COLORREF base = StripSurface(*p);
    bool light = BrightTab(base);
    int themeIndex = opt.light ? 1 : 0;
    COLORREF activeInk = p->customInk[themeIndex] == 0xffffffffu ?
        GroupInk(p->color, light) :
        PickerMix(base, p->customInk[themeIndex], p->inkOpacity[themeIndex]);
    COLORREF ink = light ? RGB(25, 34, 44) : RGB(242, 245, 248);
    COLORREF muted = light ? RGB(73, 83, 98) : RGB(191, 199, 210);
    COLORREF accent = light ? RGB(0, 122, 114) : RGB(98, 209, 196);
    auto symbol = [&](RECT box, PCWSTR glyph, COLORREF color) {
        SetTextColor(dc, color);
        DrawTextW(dc, glyph, -1, &box, DT_CENTER | DT_VCENTER |
            DT_SINGLELINE | DT_NOPREFIX);
    };
    Fill(dc, r, base);
    LONG fullHeight = r.bottom, fullWidth = r.right;
    int railDx = p->vertical == 2 ? CornerDepth(dpi) : 0;
    if (p->vertical) {
        r.right -= CornerDepth(dpi);
        row.total = r.right;
        SetViewportOrgEx(dc, railDx, 0, nullptr);
    }
    auto rail = RailFor(*p, r.right, r.bottom, dpi, anchor);
    if (p->vertical) {
        row.first = rail.first;
        row.count = rail.count;
        row.closeWidth = rail.close;
        row.gutter = rail.gutter;
        row.undo = rail.undo;
        row.edge = 0;
        row.plus = rail.plus;
        row.origin = opt.groupLeft ? rail.gutter : 0;
        r.bottom = rail.header;
    } else
        r.bottom -= CornerDepth(dpi);
    int hotItem = back ? back->over : hover;
    COLORREF gray = light ? RGB(196, 200, 205) : RGB(82, 85, 91);
    // Keep these controls circular even when tab rounding is disabled.
    auto circle = [&](int cx, int desired, int space, COLORREF under,
        COLORREF color, COLORREF edge = 0xffffffffu) {
        int d = px(desired);
        if (d > r.bottom - px(4))
            d = r.bottom - px(4);
        if (d > space)
            d = space;
        int rad = d / 2, cy = r.bottom / 2;
        if (rad < 1)
            return;
        Pill(dc, {cx - rad, cy - rad, cx + rad, cy + rad}, rad, under,
            edge == 0xffffffffu ? color : edge, color, px(1));
    };
    auto buttonHover = [&](int cx, int size, int space, COLORREF surface,
        bool overTab) {
        auto paint = ControlHover(p->hoverStyle, themeIndex, light,
            surface, overTab);
        circle(cx, size, space, overTab ? paint.fill : surface,
            paint.fill, paint.line);
        return paint.fill;
    };
    if (p->iconsOnly && !p->expanded)
        symbol({0, 0, r.right, r.bottom}, L"⋯", muted);
    if (row.gutter && (back ? back->nearX : revealX)) {
        int inset = px(15);
        if (row.gutter < inset)
            inset = row.gutter / 2;
        int cx = row.origin ? inset : row.total - inset;
        bool hot = hotItem == -4;
        COLORREF disc = hot ? RGB(207, 34, 46) : base;
        if (hot)
            circle(cx, 16, r.bottom - 2 * px(4), base, disc);
        if (row.undo) {
            int center = p->vertical ? rail.gutter + rail.undo / 2 :
                row.gutter - row.undo / 2;
            if (!row.origin)
                center = row.total - center;
            bool available = CanReopen();
            COLORREF undoInk = available ? ink : RGB(143, 146, 153);
            if (hotItem == -7 && available)
                undoInk = HoverGlyph(buttonHover(center, 20,
                    row.undo, base, false));
            HFONT undoFont = CreateFontW(-px(13), 0, 0, 0, FW_NORMAL,
                FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH,
                L"Segoe Fluent Icons");
            if (undoFont) {
                auto old = SelectObject(dc, undoFont);
                symbol({center - px(11), 0, center + px(11), r.bottom},
                    L"\uE7A7", undoInk);
                SelectObject(dc, old);
                DeleteObject(undoFont);
            }
        }
        TabCross(dc, cx, r.bottom / 2, dpi, disc,
            hot ? RGB(255, 255, 255) : muted);
    }
    if (row.plus) {
        int cx = p->vertical ? (opt.groupLeft ? r.right - row.plus / 2 :
            row.plus / 2) : row.end() + row.plus / 2, cy = r.bottom / 2;
        COLORREF plusBg = hotItem == -5 ? buttonHover(cx, 22, row.plus,
            base, false) : base;
        int stroke = px(1), span = px(10);
        if ((span - stroke) % 2)
            --span;
        int x = cx - stroke / 2, y = cy - stroke / 2;
        int startX = cx - span / 2, startY = cy - span / 2;
        COLORREF plusInk = hotItem == -5 ? HoverGlyph(plusBg) :
            (light ? RGB(98, 107, 119) : RGB(170, 177, 188));
        Fill(dc, {startX, y, startX + span, y + stroke}, plusInk);
        Fill(dc, {x, startY, x + stroke, startY + span}, plusInk);
    }
    if (row.list) {
        int x = row.end() + row.plus;
        if (hotItem == -6)
            circle(x + row.list / 2, 22, row.list, base, gray);
        int cx = x + row.list / 2, cy = r.bottom / 2;
        double u = dpi / 96.0;
        COLORREF under = hotItem == -6 ? gray : base;
        COLORREF arrowInk = hotItem == -6 ? muted : (light ? RGB(98, 107,
            119) : RGB(170, 177, 188));
        for (int j = -px(4); j <= px(4); ++j)
            for (int i = -px(6); i <= px(6); ++i) {
                double a = std::abs(i + 0.5), b = 1.5 * u - (j + 0.5);
                double v = (std::max)(0., (std::min)(3 * u, (a + b) * .5));
                double f = (std::min)(1., .5 + .51 * u -
                    std::hypot(a - v, b - v));
                if (f <= 0)
                    continue;
                auto blend = [f](int l, int z) {
                    return int(l + (z - l) * f + .5);
                };
                SetPixelV(dc, cx + i, cy + j,
                    RGB(blend(GetRValue(under), GetRValue(arrowInk)),
                    blend(GetGValue(under), GetGValue(arrowInk)),
                    blend(GetBValue(under), GetBValue(arrowInk))));
            }
    }
    SplitOrder pair(*p);
    COLORREF amber = light ? RGB(177, 88, 0) : RGB(255, 187, 78);
    bool earlier = false, later = false;
    for (int k = 0; k < p->count; k++)
        if (Attention::marked(p->tabs[k])) {
            int slot = pair.slot(k);
            if (slot < row.first)
                earlier = true;
            if (slot >= row.first + row.count)
                later = true;
        }
    if (row.edge) {
        symbol({row.origin, 0, row.origin + row.edge, r.bottom}, L"\u2039",
            earlier ? amber : ink);
        symbol({row.end() - row.edge, 0, row.end(), r.bottom}, L"\u203A",
            later ? amber : ink);
    }
    if (p->vertical && rail.arrow) {
        int y = rail.start(rail.first + rail.count);
        symbol({0, rail.header, r.right, rail.header + rail.arrow}, L"\u2303",
            earlier ? amber : muted);
        symbol({0, y, r.right, y + rail.arrow}, L"\u2304",
            later ? amber : muted);
    }
    POINT origin{};
    if (p->vertical) {
        GetViewportOrgEx(dc, &origin);
        r.bottom = rail.unit;
    }
    auto& speakers = Playback::buttons[Id(*p) - 1];
    speakers = Playback::Buttons{};
    HFONT speakerFont = opt.audioIndicators &&
        Playback::shown.count ? CreateFontW(-px(13), 0, 0, 0, FW_NORMAL, FALSE,
        FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe Fluent Icons") : nullptr;
    HFONT pinFont = PinCount(*p) ? CreateFontW(-px(12), 0, 0, 0, FW_NORMAL,
        FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH,
        L"Segoe Fluent Icons") : nullptr;
    HWND readyTarget = !back && pressed ? ReadySplitTarget() : nullptr;
    const bool sorting = !back && pressed && SortingTab() && !SplitArmed();
    SortPreview preview(*p, row, sorting ? p->Index(pressed) : -1, hover);
    const int start = (std::max)(preview.splitFirst, row.first);
    const int end = (std::min)(preview.splitFirst + preview.splitCount,
        row.first + row.count);
    COLORREF splitBg = light ? RGB(203, 208, 215) : RGB(62, 65, 71);
    if (start < end) {
        int pad = px(4);
        RECT band = p->vertical ? RECT{px(3), rail.start(start) + pad,
            r.right - px(3), rail.start(end) - pad} :
            RECT{row.left(start) + px(3), pad, row.left(end) - px(3),
                r.bottom - pad};
        Pill(dc, band, opt.pills ? r.bottom / 2 : px(opt.radius), base,
            splitBg, splitBg, px(1));
    }
    for (int pos = row.first; pos < row.first + row.count; ++pos) {
        int i = preview.index[pos];
        const bool paired = pos >= start && pos < end;
        const COLORREF leftUnder = paired && pos > start ? splitBg : base;
        const COLORREF rightUnder = paired && pos + 1 < end ? splitBg : base;
        auto& t = p->tabs[i];
        bool selected = t.member.h == anchor;
        RECT b = {row.left(pos), 0, row.left(pos + 1), r.bottom};
        if (p->vertical) {
            SetViewportOrgEx(dc, origin.x, origin.y + rail.start(pos), nullptr);
            b = {0, 0, r.right, r.bottom};
            if (CompactTab(*p, t) && r.right > px(42)) {
                b.left = (r.right - px(42)) / 2;
                b.right = b.left + px(42);
            }
        }
        bool over = fileHoverBar == h ? fileHoverTab == t.member.h :
            (preview.moving >= 0 ? preview.moving : back ?
                back->over : hover) == i;
        COLORREF bg = paired ? splitBg : base;
        const bool ready = readyTarget && t.member.h == readyTarget;
        if (ready || selected || over) {
            int pad = px(4);
            if (r.bottom - 2 * pad < px(18))
                pad = (r.bottom - px(18)) / 2;
            RECT pill = {b.left + px(3), pad, b.right - px(3), b.bottom - pad};
            COLORREF line = activeInk;
            if (ready) {
                line = light ? RGB(40, 85, 224) : RGB(124, 184, 255);
                bg = PickerMix(base, light ? RGB(48, 132, 255) : RGB(47, 125,
                    245), light ? 42 : 46);
            } else if (selected)
                bg = base;
            else {
                auto colors = HoverColors(p->hoverStyle, themeIndex, light, bg);
                bg = colors.fill;
                line = colors.line;
            }
            if (ready && pill.right - pill.left >= px(24)) {
                int source = p->Index(pressed);
                if (source >= 0 && source != i) {
                    auto cards = SplitPreviewRects(pill, px(1));
                    const int radius = opt.pills ? r.bottom : px(opt.radius);
                    const COLORREF face = PickerMix(base,
                        light ? RGB(255, 255, 255) : RGB(58, 64, 78), 72);
                    Pill(dc, cards.back, radius, leftUnder, line, bg, px(2),
                        paired ? splitBg : base, paired && p->vertical);
                    auto labelCard = [&](int index, RECT area,
                        COLORREF surface) {
                        auto& tab = p->tabs[index];
                        auto& label = LabelsFor(*p)[index];
                        int w = area.right - area.left, height =
                            area.bottom - area.top;
                        bool compact = w < px(62) || CompactTab(*p, tab) ||
                            (p->iconsOnly && !p->expanded);
                        int size = (std::min)({px(16), w - px(3),
                            height - px(5)});
                        bool icon = size >= px(8) && label.h == tab.member.h &&
                            label.icon && (compact || opt.icons);
                        if (icon) {
                            int left = compact ? area.left + (w - size) / 2 :
                                area.left + px(7);
                            DrawMemberIcon(dc, label, left, area.top +
                                (height - size) / 2, size, surface, compact);
                            if (compact)
                                return;
                            area.left = left + size + px(label.favicon ? 8 : 4);
                        } else if (!compact)
                            area.left += px(7);
                        auto& title = tab.alias.empty() ?
                            (label.h == tab.member.h && !label.text.empty() ?
                            label.text : tab.member.initial.app) : tab.alias;
                        if (!compact)
                            area.right -= px(5);
                        SetTextColor(dc, HoverGlyph(surface));
                        auto old = labelFont ? SelectObject(dc,
                            labelFont) : nullptr;
                        DrawTextW(dc, title.c_str(), compact ? 1 : -1,
                            &area, DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX |
                            (compact ? DT_CENTER : DT_LEFT | DT_END_ELLIPSIS));
                        if (old)
                            SelectObject(dc, old);
                    };
                    RECT visible = cards.back;
                    visible.right = cards.front.left;
                    labelCard(i, visible, bg);
                    Pill(dc, cards.front, radius, bg, line, face,
                        px(1), base, true);
                    labelCard(source, cards.front, face);
                    continue;
                }
            }
            // Both curves of an interior tab sit on the shared background.
            Pill(dc, pill, opt.pills ? r.bottom : px(opt.radius), leftUnder,
                line, bg, px(ready ? 2 : 1), rightUnder, paired && p->vertical);
        }
        bool alternate = (ready || (over && !selected)) &&
            BrightTab(bg) != light;
        COLORREF tabText = alternate ? (light ? RGB(242, 245, 248) :
            RGB(25, 34, 44)) : ink;
        if (mark.h && (mark.h == t.member.h || FindGroup(mark.h) != p))
            Fill(dc, {b.left, 0, b.right, px(2)}, RGB(252, 180, 69));
        bool playing = speakerFont && !t.unavailable &&
            Playback::shown.contains(t.member.initial.pid);
        bool silent = Playback::shownMuted.contains(t.member.initial.pid);
        if (CompactTab(*p, t) || (p->iconsOnly && !p->expanded)) {
            const int center = (b.left + b.right) / 2;
            auto& label = LabelsFor(*p)[i];
            int d = (std::min)(px(16), int(r.bottom) - px(4));
            if ((CompactTab(*p, t) || opt.icons) && label.icon &&
                label.h == t.member.h && d > 0)
                DrawMemberIcon(dc, label, center - d / 2,
                    (r.bottom - d) / 2, d, bg, true);
            else {
                const auto& text = t.alias.empty() ?
                    t.member.initial.app : t.alias;
                symbol(b, text.substr(0, 1).c_str(), tabText);
            }
            if (Attention::marked(t)) {
                int x = center - px(8), y = r.bottom / 2 + px(6);
                Pill(dc, {x - px(4), y - px(4), x + px(4), y + px(4)}, px(4),
                    bg, bg, amber, px(1));
            }
            if (playing) {
                int x = center + px(8), y = r.bottom / 2 - px(6);
                if (CompactTab(*p, t)) {
                    RECT box{x - px(5), y - px(5), x + px(5), y + px(5)};
                    if (p->vertical)
                        OffsetRect(&box, railDx, rail.start(pos));
                    speakers.tab[i] = {h, t.member.h,
                        t.member.initial.pid, box, silent};
                }
                Pill(dc, {x - px(4), y - px(4), x + px(4), y + px(4)}, px(8),
                    bg, bg, silent ? (light ? RGB(177, 50, 45) : RGB(255, 154,
                    148)) : accent, px(1));
            }
            continue;
        }
        bool rightIcon = p->iconsOnly && p->vertical == 2 && p->expanded;
        if (rightIcon) {
            auto& label = LabelsFor(*p)[i];
            int x = r.right - px(21);
            if (opt.icons && label.icon && label.h == t.member.h)
                DrawMemberIcon(dc, label, x - px(8), (r.bottom - px(16)) / 2,
                    px(16), bg, true);
            else
                symbol({x - px(10), 0, x + px(10), r.bottom},
                    t.member.initial.app.substr(0, 1).c_str(), tabText);
            b.right -= px(42);
        }
        if (t.pinned) {
            int cx = b.right - px(15);
            RECT badge{cx - px(8), 0, cx + px(8), r.bottom};
            if (pinFont) {
                auto prev = SelectObject(dc, pinFont);
                symbol(badge, L"\uE718", alternate ? tabText : activeInk);
                SelectObject(dc, prev);

            }
            b.right -= px(20);
        } else if (row.closeWidth) {
            int cx = b.right - px(15);
            bool hot = !sorting && (back ? back->hot : hotClose) == i &&
                !t.unavailable;
            COLORREF closeBg = hot ? buttonHover(cx, 16, r.bottom - 2 * px(4),
                paired && !selected ? splitBg : base, !selected && over) : bg;
            if (!t.unavailable)
                TabCross(dc, cx, r.bottom / 2, dpi, closeBg,
                    hot ? HoverGlyph(closeBg) : alternate ? tabText : muted);
            b.right -= row.closeWidth;
        }
        b.left += px(10);
        b.right -= px(7);
        if (playing && b.right - b.left >= px(15)) {
            auto oldSpeaker = SelectObject(dc, speakerFont);
            int cx = b.right - px(15) / 2, cy = r.bottom / 2;
            RECT box{cx - px(10), cy - px(10), cx + px(10), cy + px(10)};
            if (p->vertical)
                OffsetRect(&box, railDx, rail.start(pos));
            speakers.tab[i] = {h, t.member.h, t.member.initial.pid,
                box, silent};
            POINT pointer{};
            bool speakerHot = GetCursorPos(&pointer) &&
                ScreenToClient(h, &pointer) && PtInRect(&box, pointer);
            if (speakerHot)
                circle(cx, 19, r.bottom - 2 * px(4), bg, gray);
            symbol({b.right - px(15), 0, b.right, b.bottom},
                silent ? L"\uE74F" : L"\uE767", speakerHot ? ink : tabText);
            SelectObject(dc, oldSpeaker);
            b.right -= px(19);
        }
        if (Attention::marked(t)) {
            if (b.right - b.left >= px(11)) {
                int x = b.left + px(4), y = r.bottom / 2;
                Pill(dc, {x - px(4), y - px(4), x + px(4), y + px(4)}, px(4),
                    bg, bg, amber, px(1));
                b.left += px(11);
            } else {
                int x = b.left - px(2), y = r.bottom / 2;
                Fill(dc, {x, y - px(4), x + px(2), y + px(4)}, amber);
            }
        }
        auto& l = LabelsFor(*p)[i];
        if (!rightIcon && opt.icons && l.icon && l.h == t.member.h &&
            b.right - b.left >= px(16)) {
            DrawMemberIcon(dc, l, b.left, (b.bottom - px(16)) / 2, px(16), bg);
            b.left += px(l.favicon ? 27 : 22);
        }
        SetTextColor(dc, t.unavailable ? RGB(133, 139, 147) : (selected ||
            over) ? tabText : muted);
        auto caption = t.alias.empty() ? (l.h == t.member.h ? l.text :
            t.member.initial.app) : t.alias;
        if (selected && !p->name.empty())
            caption = p->name + L"  /  " + caption;
        if (selected && p->locked)
            caption = L"[Locked] " + caption;
        HGDIOBJ oldFont = labelFont ? SelectObject(dc, labelFont) : nullptr;
        if (b.right > b.left)
            DrawTextW(dc, caption.c_str(), -1, &b, DT_LEFT | DT_VCENTER |
                DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        if (oldFont)
            SelectObject(dc, oldFont);
    }
    if (p->vertical)
        SetViewportOrgEx(dc, 0, 0, nullptr);
    if (speakerFont)
        DeleteObject(speakerFont);
    if (pinFont)
        DeleteObject(pinFont);
    if (labelFont)
        DeleteObject(labelFont);
    if (prev)
        SelectObject(dc, prev);
    if (font)
        DeleteObject(font);
    if (oldImage) {
        bool presented = false;
        if (bits && SetStripLayer(h, true)) {
            GdiFlush();
            StripAlpha(static_cast<DWORD*>(bits),
                size_t(fullWidth) * fullHeight, base, transparency);
            SIZE size{fullWidth, fullHeight};
            POINT origin{};
            BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
            presented = UpdateLayeredWindow(h, nullptr, nullptr, &size, dc,
                &origin, 0, &blend, ULW_ALPHA) != FALSE;
            if (!presented) {
                Wh_Log(L"transparency unavailable error=%lu", GetLastError());
                SetStripLayer(h, false);
                InvalidateRect(h, nullptr, FALSE);
                if (localAlpha >= 0)
                    p->customAlpha[opt.light ? 1 : 0] = 0;
                else
                    opt.transparency = 0;
            }
        }
        if (!presented)
            BitBlt(screen, 0, 0, fullWidth, fullHeight, dc, 0, 0, SRCCOPY);
        SelectObject(buffer, oldImage);
    }
    if (image)
        DeleteObject(image);
    if (buffer)
        DeleteDC(buffer);
    EndPaint(h, &ps);
    if (!paintLogged) {
        paintLogged = true;
        Wh_Log(L"paint size=%ldx%ld visibleTabs=%d", r.right,
            r.bottom, row.count);
    }
}

enum class Drop {
    None, Aim, Join, Detach, SplitAim, Split, Unsplit
};
struct Gesture {
    Member item, target;
    HWND focus = nullptr;
    bool tab = false, moved = false;
    POINT start{}, splitAnchor{};
    RECT zone{}, badge{};
    Drop mode = Drop::None;
    ULONGLONG since = 0, released = 0;
};
Gesture drag;
HWND hint;
constexpr UINT moveNotice = WM_APP + 43;
bool Down(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

int Primary() {
    return GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
}

bool SortingTab() {
    return drag.tab && drag.moved && Down(Primary());
}

bool SplitArmed() {
    return drag.mode == Drop::Split || drag.mode == Drop::Unsplit;
}

HWND ReadySplitTarget() {
    return drag.mode == Drop::Split ? drag.target.h : nullptr;
}

void ClearHint() {
    if (SplitArmed())
        InvalidateRect(strip, nullptr, FALSE);
    if (hint && IsWindowVisible(hint))
        ShowWindow(hint, SW_HIDE);
    drag.mode = Drop::None;
    drag.target = Member{};
    drag.since = 0;
}

void CancelDrag() {
    KillTimer(controller, 2);
    ClearHint();
    drag = Gesture{};
    pressed = nullptr;
    InvalidateRect(strip, nullptr, FALSE);
}

HFONT MenuTypeface(UINT dpi, int size, int weight = FW_NORMAL,
    PCWSTR face = L"Segoe UI") {
    return CreateFontW(-MulDiv(size, dpi, 96), 0, 0, 0, weight, FALSE, FALSE,
        FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH, face);
}

COLORREF PanelBase() {
    return opt.light ? RGB(249, 249, 249) : RGB(36, 36, 36);
}

COLORREF PanelInk() {
    return opt.light ? RGB(27, 27, 27) : RGB(245, 245, 245);
}

COLORREF PanelField() {
    return opt.light ? RGB(255, 255, 255) : RGB(49, 49, 49);
}

PCWSTR DropLabel(Drop mode, bool grouped) {
    if (mode == Drop::Unsplit) {
        auto group = FindGroup(drag.item.h);
        return group && group->third ? L"Remove pane" : L"End split view";
    }
    if (mode == Drop::Detach)
        return L"Detach tab";
    if (mode == Drop::Aim)
        return grouped ? L"Hold to join group" : L"Hold to add as tab";
    return grouped ? L"Join group" : L"Add as tab";
}

// Only the visual changes size. The complete drag.zone remains available.
RECT HintBounds(RECT box, UINT dpi, bool detach) {
    LONG w = MulDiv(detach ? 122 : 160, dpi, 96), h = MulDiv(32, dpi, 96);
    if (w > box.right - box.left)
        w = box.right - box.left;
    if (h > box.bottom - box.top)
        h = box.bottom - box.top;
    LONG x = box.left + (box.right - box.left - w) / 2,
        y = box.top + (box.bottom - box.top - h) / 2;
    return {x, y, x + w, y + h};
}

void PaintHint(HWND h) {
    PAINTSTRUCT ps{};
    HDC dc = BeginPaint(h, &ps);
    RECT r{};
    GetClientRect(h, &r);
    const UINT dpi = drag.mode != Drop::Detach && drag.target.h &&
        drag.target.initial.dpi ? drag.target.initial.dpi :
        (drag.item.initial.dpi ? drag.item.initial.dpi : 96);
    auto px = [dpi](int n) {
        return MulDiv(n, dpi, 96);
    };
    bool ready = drag.mode == Drop::Join || drag.mode == Drop::Unsplit;
    bool loose = drag.mode == Drop::Detach;
    COLORREF base = PanelBase(), accent = opt.light ? RGB(0, 95, 184) :
        RGB(96, 205, 255);
    COLORREF edge = opt.light ? RGB(196, 196, 196) : RGB(83, 83, 83);
    Fill(dc, r, base);
    Pill(dc, r, px(8), base, ready ? accent : edge, base, px(1));
    SetBkMode(dc, TRANSPARENT);
    auto label = DropLabel(drag.mode, drag.target.h &&
        FindGroup(drag.target.h));
    HFONT font = MenuTypeface(dpi, 13);
    HFONT icon = MenuTypeface(dpi, 14, FW_NORMAL, L"Segoe Fluent Icons");
    auto old = SelectObject(dc, font);
    RECT measure{};
    DrawTextW(dc, label, -1, &measure, DT_CALCRECT |
        DT_SINGLELINE | DT_NOPREFIX);
    LONG pad = (r.right - measure.right - px(23)) / 2;
    if (pad < px(6))
        pad = px(6);
    RECT glyph{pad, 0, pad + px(16), r.bottom};
    SelectObject(dc, icon);
    SetTextColor(dc, ready ? accent : PanelInk());
    DrawTextW(dc, loose ? L"\uE8A7" : ready ? L"\uE73E" : L"\uE710", -1, &glyph,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(dc, font);
    SetTextColor(dc, PanelInk());
    r.left = pad + px(23);
    r.right -= px(5);
    DrawTextW(dc, label, -1, &r, DT_VCENTER | DT_SINGLELINE |
        DT_END_ELLIPSIS | DT_NOPREFIX);
    SelectObject(dc, old);
    DeleteObject(icon);
    DeleteObject(font);
    EndPaint(h, &ps);
}

RECT NearestDrop(RECT band, LONG x, UINT dpi);
void ShowHint(Drop mode, RECT box) {
    UINT dpi = drag.item.initial.dpi ? drag.item.initial.dpi : 96;
    if (mode != Drop::Detach && drag.target.h && drag.target.initial.dpi)
        dpi = drag.target.initial.dpi;
    if (mode != Drop::Detach && box.right - box.left > MulDiv(256, dpi, 96)) {
        POINT cursor{};
        if (GetCursorPos(&cursor))
            box = NearestDrop(box, cursor.x, dpi);
    }
    box = HintBounds(box, dpi, mode == Drop::Detach);
    if (drag.mode == mode && EqualRect(&drag.badge, &box) &&
        IsWindowVisible(hint))
        return;
    if (mode != drag.mode && mode == Drop::Join)
        Wh_Log(L"armed target=%ls", drag.target.initial.app.c_str());
    LONG w = box.right - box.left, h = box.bottom - box.top;
    bool reshape = drag.mode == Drop::None || w != drag.badge.right -
        drag.badge.left || h != drag.badge.bottom - drag.badge.top;
    const bool wasArmed = SplitArmed();
    drag.mode = mode;
    if (SplitArmed() != wasArmed)
        InvalidateRect(strip, nullptr, FALSE);
    drag.badge = box;
    if (reshape) {
        int d = MulDiv(16, dpi, 96);
        HRGN clip = CreateRoundRectRgn(0, 0, w + 1, h + 1, d, d);
        if (clip && !SetWindowRgn(hint, clip, FALSE))
            DeleteObject(clip);
    }
    if (!SetWindowPos(hint, HWND_TOP, box.left, box.top, w, h,
        SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER)) {
        ClearHint();
        return;
    }
    InvalidateRect(hint, nullptr, FALSE);
    UpdateWindow(hint);
}

struct Probe {
    POINT pt;
    HWND found;
    RECT bar;
};
BOOL CALLBACK ProbeWindow(HWND h, LPARAM data) {
    auto& p = *reinterpret_cast<Probe*>(data);
    if (h == strip || h == hint || h == drag.item.h ||
        !IsWindowVisible(h) || IsIconic(h))
        return TRUE;
    RECT r{};
    if (!GetWindowRect(h, &r) || !PtInRect(&r, p.pt))
        return TRUE;
    DWORD cloak = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloak,
        sizeof(cloak))) && cloak)
        return TRUE;
    if (GetWindowLongPtrW(h, GWL_EXSTYLE) & WS_EX_TRANSPARENT)
        return TRUE;
    // Honor z-order: an unrelated window covering the bar still wins.
    if (auto back = Background(h)) {
        auto group = FindGroup(back->anchor);
        if (!group || group->sleeping || &backs[Id(*group) - 1] != back)
            return FALSE;
        if (!group->vertical)
            r.bottom -= CornerDepth(back->dpi);
        if (!PtInRect(&r, p.pt))
            return TRUE;
        p.bar = r;
        p.found = back->anchor;
        return FALSE;
    }
    // Do not reach through the rest of the source stack.
    p.found = h;
    return FALSE;
}

HWND Under(POINT pt, RECT* bar = nullptr) {
    Probe p{pt, nullptr, {}};
    EnumWindows(ProbeWindow, reinterpret_cast<LPARAM>(&p));
    if (bar)
        *bar = p.bar;
    return p.found;
}

// Pick the closest of three stable targets. On narrow windows allow
// overlap so a small target never leaves dead space between its thirds.
RECT NearestDrop(RECT band, LONG x, UINT dpi) {
    LONG span = band.right - band.left;
    LONG width = (std::min)(span, LONG(MulDiv(256, dpi, 96)));
    LONG center = band.left + (span - width) / 2;
    LONG end = band.right - width;
    LONG start = x < band.left + width / 2 + (center - band.left) /
        2 ? band.left :
        x >= center + width / 2 + (end - center + 1) / 2 ? end : center;
    return {start, band.top, start + width, band.bottom};
}

bool DropZone(RECT r, RECT work, UINT dpi, RECT& z, POINT pt) {
    RECT v{};
    if (!IntersectRect(&v, &r, &work))
        return false;
    LONG w = MulDiv(256, dpi, 96), h = MulDiv(36, dpi, 96);
    if (w > v.right - v.left)
        w = v.right - v.left;
    if (w < 100 || v.bottom - v.top < h + 8)
        return false;
    LONG y = v.top + MulDiv(36, dpi, 96);
    if (y + h > v.bottom)
        y = v.top + 4;
    z = NearestDrop({v.left, y, v.right, y + h}, pt.x, dpi);
    return true;
}

bool UnchangedSize(const RECT& a, const RECT& b) {
    return a.right - a.left == b.right - b.left &&
        a.bottom - a.top == b.bottom - b.top;
}

bool Far(POINT p, RECT r, int d) {
    return p.x < r.left - d || p.x >= r.right + d || p.y < r.top - d ||
        p.y >= r.bottom + d;
}

// Keep the outer quarters available for ordinary reorder operations.
int SplitTarget(const Group& g, HWND from, RECT bar, POINT pt) {
    const int source = g.Index(from);
    if (source < 0 || g.locked || g.zoom || g.sleeping ||
        !PtInRect(&bar, pt) || g.tabs[source].closed || g.tabs[source].pinned ||
        g.tabs[source].unavailable)
        return -1;
    const int w = bar.right - bar.left, h = bar.bottom - bar.top;
    const int x = pt.x - bar.left, y = pt.y - bar.top;
    if (!g.vertical && y >= h - CornerDepth(scale))
        return -1;
    const auto hit = PointOnBar(g, w, h, scale, displayed, x, y);
    const int i = hit.index;
    if (i < 0 || i >= g.count || i == source || hit.cross || g.tabs[i].closed ||
        g.tabs[i].unavailable)
        return -1;
    // At capacity an additional tab can still reorder, but never arm a split.
    if (g.fourth && !InSplit(g, from))
        return -1;
    if (g.third && InSplit(g, from) && !InSplit(g, g.tabs[i].member.h))
        return -1;
    int start, end, pos;
    if (g.vertical) {
        auto rail = RailFor(g, w - CornerDepth(scale), h, scale, displayed);
        start = rail.start(SplitOrder(g).slot(i));
        end = start + rail.unit;
        pos = y;
    } else {
        auto row = RowFor(g, w, scale, displayed);
        int slot = SplitOrder(g).slot(i);
        start = row.left(slot);
        end = row.left(slot + 1);
        pos = x;
    }
    const int margin = (end - start) / 4;
    return pos >= start + margin && pos < end - margin ? i : -1;
}

void PreviewSplit(Group& g, int i, RECT bar, POINT pt) {
    const auto& member = g.tabs[i].member;
    const auto now = GetTickCount64();
    if ((drag.mode != Drop::SplitAim && drag.mode != Drop::Split &&
        drag.mode != Drop::Unsplit) || drag.target.h != member.h ||
        !EqualRect(&bar, &drag.zone)) {
        ClearHint();
        drag.target = member;
        drag.zone = bar;
        drag.since = now;
        drag.splitAnchor = pt;
    }
    // A split is indicated on the destination pill. Only ending a split
    // needs a separate badge, since the pointer may be over empty space.
    if (!InSplit(g, drag.item.h) || !InSplit(g, member.h)) {
        const Drop mode = now - drag.since >= 350 ? Drop::Split :
            Drop::SplitAim;
        if (mode != drag.mode) {
            drag.mode = mode;
            if (mode == Drop::Split)
                InvalidateRect(strip, nullptr, FALSE);
        }
        return;
    }
    const LONG w = MulDiv(160, scale, 96), h = MulDiv(32, scale, 96);
    const LONG pad = MulDiv(4, scale, 96);
    LONG x = drag.splitAnchor.x - w / 2, y = bar.bottom + pad;
    if (g.vertical) {
        x = g.vertical == 1 ? bar.right + pad : bar.left - w - pad;
        y = drag.splitAnchor.y - h / 2;
    }
    ShowHint(Drop::Unsplit, {x, y, x + w, y + h});
}

bool DropSplit(Group& g, HWND from, HWND target) {
    const int a = g.Index(from), b = g.Index(target);
    if (a < 0 || b < 0 || a == b || g.locked || g.zoom || g.sleeping ||
        g.tabs[a].pinned || g.tabs[a].closed || g.tabs[b].closed)
        return false;
    if (g.tabs[a].unavailable || g.tabs[b].unavailable)
        return false;
    if (InSplit(g, from) && InSplit(g, target))
        return LeavePane(g, from);
    if (g.third && InSplit(g, from))
        return false;
    if (!InSplit(g, from) && g.fourth)
        return false;
    if (!InSplit(g, from) && InSplit(g, target)) {
        // A standalone tab can be the foreground window during a drag.
        // Leave it focused if it is joining, otherwise reveal the target first.
        HWND focus = GetForegroundWindow();
        if (g.Index(focus) < 0 || g.Index(g.other) < 0 ||
            g.Index(g.fixed) < 0 || (g.third && g.Index(g.third) < 0))
            return false;
        CancelPreparedSwitch();
        if (focus != from && !InSplit(g, focus) &&
            (!SetForegroundWindow(target) || GetForegroundWindow() != target))
            return false;
        if (g.third)
            return ChangeSplit(g, g.fixed, g.fixedSide, g.other, g.third, from);
        if (Stacked(g.fixedSide)) {
            HWND top = g.fixedSide < 0 ? g.fixed : g.other;
            HWND bottom = g.fixedSide < 0 ? g.other : g.fixed;
            return ChangeSplit(g, from, 1, top, bottom);
        }
        // Split the hovered column and keep the opposite window full height.
        const bool onFixed = target == g.fixed;
        return ChangeSplit(g, onFixed ? g.other : g.fixed,
            onFixed ? -g.fixedSide : g.fixedSide, target, from);
    }
    const SplitOrder order(g);
    const int axis = Stacked(g.fixedSide) ? 2 : 1;
    const int side = order.slot(b) < order.slot(a) ? -axis : axis;
    HWND fg = GetForegroundWindow();
    if (g.Index(fg) < 0)
        return false;
    CancelPreparedSwitch();
    if (fg != from && fg != target) {
        if (!SetForegroundWindow(from) || GetForegroundWindow() != from)
            return false;
    }
    return ChangeSplit(g, target, side, from);
}

void Preview(POINT pt, const Info& a) {
    if (drag.tab) {
        RECT bar{};
        if (!GetWindowRect(strip, &bar) ||
            !Far(pt, bar, MulDiv(32, a.dpi, 96))) {
            auto g = FindGroup(displayed);
            int i = g ? SplitTarget(*g, drag.item.h, bar, pt) : -1;
            if (g && i < 0 && InSplit(*g, drag.item.h) &&
                !g->locked && !g->zoom && PtInRect(&bar, pt) &&
                PointOnBar(*g, bar.right - bar.left, bar.bottom - bar.top,
                scale, displayed, pt.x - bar.left, pt.y - bar.top).index == -1)
                i = g->Index(drag.item.h);
            if (i >= 0) {
                PreviewSplit(*g, i, bar, pt);
                return;
            }
            ClearHint();
            return;
        }
    }
    if (drag.mode == Drop::SplitAim || drag.mode == Drop::Split ||
        drag.mode == Drop::Unsplit)
        ClearHint();
    RECT barTarget{};
    HWND h = Under(pt, &barTarget);
    auto src = FindGroup(drag.item.h), dst = FindGroup(h);
    Info b;
    MONITORINFO m{};
    m.cbSize = sizeof(m);
    if (!GetMonitorInfoW(MonitorFromWindow(drag.item.h, MONITOR_DEFAULTTONULL),
        &m) || !PtInRect(&m.rcWork, pt)) {
        ClearHint();
        return;
    }
    RECT z{};
    if ((src && src->locked) || (dst && dst->locked)) {
        ClearHint();
        return;
    }
    if (h && (!src || src != dst) && (!dst || dst->count < maxTabs) &&
        Usable(h, b) && Compatible(drag.item.h, a, h, b) && (barTarget.right >
        barTarget.left ? IntersectRect(&z, &barTarget, &m.rcWork) :
        DropZone(b.rect, m.rcWork, b.dpi ? b.dpi : a.dpi, z, pt))) {
        if (drag.target.h != h || !EqualRect(&drag.zone, &z)) {
            ClearHint();
            drag.target = {h, b};
            drag.zone = z;
        }
        if (PtInRect(&z, pt)) {
            if (!drag.since)
                drag.since = GetTickCount64();
            ShowHint(GetTickCount64() - drag.since >= 240 ?
                Drop::Join : Drop::Aim, z);
            return;
        }
        drag.since = 0;
        if (!drag.tab || !Far(pt, z, MulDiv(64, a.dpi, 96))) {
            ShowHint(Drop::Aim, z);
            return;
        }
    }
    if (!drag.tab) {
        ClearHint();
        return;
    }
    drag.target = Member{};
    drag.since = 0;
    LONG w = MulDiv(122, a.dpi, 96), height = MulDiv(32, a.dpi, 96);
    LONG x = pt.x + 16, y = pt.y + 18;
    if (x + w > m.rcWork.right)
        x = pt.x - w - 16;
    if (y + height > m.rcWork.bottom)
        y = pt.y - height - 18;
    ShowHint(Drop::Detach, {x, y, x + w, y + height});
}

void FinishDrop(POINT pt);
void BeginDrag(HWND item, bool tab) {
    if (drag.item.h)
        CancelDrag();
    Info a;
    if (!hint || !item || !Usable(item, a) ||
        tab != (FindGroup(item) != nullptr))
        return;
    if (!GetCursorPos(&drag.start) || !SetTimer(controller, 2, 25, nullptr))
        return;
    ReleaseStripLayer();
    drag.item = {item, a};
    drag.focus = GetForegroundWindow();
    drag.tab = tab;
    if (tab)
        pressed = item;
}

void PollDrag(bool ended = false) {
    if (!drag.item.h)
        return;
    if (!drag.focus) {
        CancelDrag();
        return;
    }
    POINT pt{};
    Info a;
    if (!GetCursorPos(&pt) || Down(VK_ESCAPE) || Down(VK_RBUTTON == Primary() ?
        VK_LBUTTON : VK_RBUTTON) || drag.focus != GetForegroundWindow() ||
        !Current(drag.item, a) || (drag.tab && pressed != drag.item.h) ||
        (!drag.tab && !UnchangedSize(drag.item.initial.rect, a.rect))) {
        CancelDrag();
        return;
    }
    if (ended && (Down(Primary()) || EqualRect(&a.rect,
        &drag.item.initial.rect))) {
        CancelDrag();
        return;
    }
    if (ended || !Down(Primary())) {
        if (!ended && !drag.tab) {
            if (!drag.released)
                drag.released = GetTickCount64();
            if (GetTickCount64() - drag.released < 250)
                return;
            CancelDrag();
            return;
        }
        if (drag.tab) {
            RECT bar{};
            if (GetWindowRect(strip, &bar) && pt.y < bar.bottom -
                (FindGroup(displayed) && !FindGroup(displayed)->vertical ?
                CornerDepth(scale) : 0) && PtInRect(&bar, pt)) {
                // A normal click is dispatched by the strip procedure.
                if (!drag.released)
                    drag.released = GetTickCount64();
                if (GetTickCount64() - drag.released < 100)
                    return;
                CancelDrag();
                return;
            }
        }
        FinishDrop(pt);
        return;
    }
    if (drag.released) {
        CancelDrag();
        return;
    }
    if (!drag.moved) {
        if (std::labs(pt.x - drag.start.x) + std::labs(pt.y - drag.start.y) <
            MulDiv(12, a.dpi, 96))
            return;
        if (!drag.tab && EqualRect(&a.rect, &drag.item.initial.rect))
            return;
        drag.moved = true;
        if (drag.tab)
            InvalidateRect(strip, nullptr, FALSE);
    }
    Preview(pt, a);
}

void CALLBACK MoveEvent(HWINEVENTHOOK, DWORD ev, HWND h, LONG,
    LONG, DWORD, DWORD) {
    if (strip && h)
        PostMessageW(controller, moveNotice, ev, reinterpret_cast<LPARAM>(h));
}

void Command(int key, HWND desired = nullptr);
void EditTab(Group& g, int index, HWND from, bool detach, bool transfer,
    HWND menu = nullptr);
struct GroupDrag {
    HWND h = nullptr;
    POINT start{};
    RECT original{}, last{};
    bool awaitingFocus = false;
    ULONGLONG downAt = 0;
    int edge = 0;
    LONGLONG sample = 0, probe = 0;
    bool pending = false;
    RECT goal{};
    HWINEVENTHOOK hook = nullptr;
    bool queued = false, initialized = false;
    int hz = 96;
    bool finishing = false;
};
GroupDrag sliding;
constexpr UINT slideNotice = WM_APP + 96;
void CALLBACK SlideEvent(HWINEVENTHOOK hook, DWORD, HWND h, LONG obj,
    LONG child, DWORD, DWORD) {
    if (!hook || hook != sliding.hook || !sliding.pending || sliding.queued ||
        h != sliding.h || obj != OBJID_WINDOW || child)
        return;
    sliding.queued = PostMessageW(controller, slideNotice, 0,
        reinterpret_cast<LPARAM>(h)) != FALSE;
}

int SlideBudget(DWORD hz) {
    return hz >= 24 && hz <= 1000 ? (std::clamp)(int(hz), 60, 120) : 96;
}

void InitSlideMotion(const Tab& lead) {
    sliding.initialized = true;
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    DEVMODEW mode{};
    mode.dmSize = sizeof(mode);
    if (GetMonitorInfoW(MonitorFromWindow(sliding.h, MONITOR_DEFAULTTONEAREST),
        reinterpret_cast<MONITORINFO*>(&mi)) &&
        EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &mode))
        sliding.hz = SlideBudget(mode.dmDisplayFrequency);
    auto& id = lead.member.initial;
    if (id.pid && id.tid)
        sliding.hook = SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE,
            EVENT_OBJECT_LOCATIONCHANGE, nullptr, SlideEvent, id.pid, id.tid,
            WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
}

bool SlidingNow() {
    return sliding.h != nullptr;
}

void EndSlide() {
    KillTimer(controller, 4);
    auto hook = sliding.hook;
    sliding = GroupDrag{};
    if (hook)
        UnhookWinEvent(hook);
}

// Arm on button-down before attempting a foreground transition. Never
// require every follower to have completed its asynchronous placement.
bool ArmSlide(Group& g, HWND h, POINT down, const Info& lead) {
    if (sliding.h)
        EndSlide();
    if (lead.maximized || lead.minimized || g.sleeping ||
        !SetTimer(controller, 4, 16, nullptr))
        return false;
    sliding = {h, down, lead.rect, lead.rect, GetForegroundWindow() != h,
        GetTickCount64()};
    Wh_Log(L"drag armed group=%d waiting=%d", Id(g),
        (int) sliding.awaitingFocus);
    return true;
}

void StartSlide(Group& g) {
    Info lead;
    POINT pt{};
    int k = g.Index(displayed);
    if (k >= 0 && displayed == GetForegroundWindow() && GetCursorPos(&pt) &&
        Live(g.tabs[k], lead))
        ArmSlide(g, displayed, pt, lead);
}

enum Grip{gripLeft = 1, gripRight = 2, gripTop = 4};
int GripAt(int x, int y, int width, int body, UINT dpi) {
    if (x < 0 || y < 0 || x >= width || y >= body)
        return 0;
    int side = MulDiv(4, dpi, 96), corner = MulDiv(11, dpi, 96);
    if (y < corner && x < corner)
        return gripLeft | gripTop;
    if (y < corner && x >= width - corner)
        return gripRight | gripTop;
    if (y < side)
        return gripTop;
    if (x < side)
        return gripLeft;
    if (x >= width - side)
        return gripRight;
    return 0;
}

RECT ResizeFrom(RECT start, int edge, LONG dx, LONG dy, const RECT& work,
    UINT dpi, bool vertical = false) {
    LONG minW = MulDiv(240, dpi, 96), minH = MulDiv(120, dpi, 96);
    if (minW > start.right - start.left)
        minW = start.right - start.left;
    if (minH > start.bottom - start.top)
        minH = start.bottom - start.top;
    if (edge & gripLeft)
        start.left = (std::min)(start.left + dx, start.right - minW);
    if (edge & gripRight)
        start.right = (std::max)(start.right + dx, start.left + minW);
    if (edge & gripTop) {
        LONG floor = work.top + (vertical ? 0 : MulDiv(opt.height, dpi, 96));
        start.top = (std::min)(start.bottom - minH,
            (std::max)(start.top + dy, floor));
    }
    return start;
}

// A successful asynchronous request does not mean the leader has moved.
// Only publish its observed position to the strip and the rest of the group.
void PublishSlide(Group& g, int k, const RECT& r) {
    TrackBarPosition(g, r);
    for (int i = 0; i < g.count; i++)
        if (i != k) {
            auto& t = g.tabs[i];
            Info follower;
            if (!MotionLive(t, follower) || follower.minimized ||
                follower.maximized) {
                t.catchUp = true;
                continue;
            }
            if (sliding.edge && !sliding.finishing &&
                DeferResize(t, follower, r))
                continue;
            if (!sliding.edge && DeferPeer(t, follower, r))
                continue;
            if (!t.waiting && EqualRect(&follower.rect, &r)) {
                t.managed = r;
                t.catchUp = t.blocked = false;
                continue;
            }
            t.catchUp = !Request(t, r, &follower);
        }
    g.shared = sliding.last = r;
    g.sampled = nullptr;
    sliding.pending = false;
}

bool SlideArrived(const Tab& lead) {
    RECT outer{}, expected = OuterAt(lead, sliding.goal);
    return GetWindowRect(lead.member.h, &outer) && EqualRect(&outer, &expected);
}

void Slide(bool pointer = false) {
    HWND h = sliding.h;
    if (!h)
        return;
    const bool held = Down(Primary()) && !Down(VK_ESCAPE);
    static const LONGLONG frequency = []() {
        LARGE_INTEGER f{};
        QueryPerformanceFrequency(&f);
        return f.QuadPart;
    } ();
    LARGE_INTEGER now{};
    bool timed = held && !sliding.awaitingFocus && frequency &&
        QueryPerformanceCounter(&now);
    if (timed && pointer) {
        if (!sliding.pending && sliding.sample &&
            now.QuadPart - sliding.sample < frequency / sliding.hz)
            return;
        if (sliding.pending && sliding.probe &&
            now.QuadPart - sliding.probe < frequency / 240)
            return;
    }
    if (timed)
        sliding.probe = now.QuadPart;
    auto g = FindGroup(h);
    POINT pt{};
    if (!g || !GetCursorPos(&pt)) {
        EndSlide();
        return;
    }
    if (sliding.awaitingFocus) {
        if (!Down(Primary()) || Down(VK_ESCAPE) ||
            GetTickCount64() - sliding.downAt >= 1000) {
            Wh_Log(L"drag canceled awaiting focus fg=%p",
                (void*) GetForegroundWindow());
            EndSlide();
            return;
        }
        if (GetForegroundWindow() != h)
            return;
        RefreshStrip();
        if (sliding.h != h || displayed != h || GetForegroundWindow() != h)
            return;
        sliding.awaitingFocus = false;
    }
    if (GetForegroundWindow() != h) {
        EndSlide();
        return;
    }
    bool escape = Down(VK_ESCAPE);
    int k = g->Index(h);
    if (k < 0) {
        EndSlide();
        return;
    }
    if (sliding.finishing) {
        auto& lead = g->tabs[k];
        if (SlideArrived(lead)) {
            PublishSlide(*g, k, sliding.goal);
        } else {
            if (GetTickCount64() - lead.sent < 300)
                return;
            Info observed;
            if (MotionLive(lead, observed) && !observed.minimized &&
                !observed.maximized)
                PublishSlide(*g, k, observed.rect);
        }
        EndSlide();
        return;
    }
    bool flush = sliding.pending && !held;
    if (sliding.pending && held) {
        auto& t = g->tabs[k];
        if (SlideArrived(t)) {
            PublishSlide(*g, k, sliding.goal);
        } else if (GetTickCount64() - t.sent < (sliding.edge ? 180 : 100)) {
            // Coalesce intermediate cursor positions while the app is busy.
            return;
        } else {
            // The app may have constrained its frame. Recheck before retrying.
            Info observed;
            if (!MotionLive(t, observed) || observed.maximized ||
                observed.minimized) {
                EndSlide();
                return;
            }
            PublishSlide(*g, k, observed.rect);
        }
    }
    // Timer and mouse events share the same budget. Never throttle release or Esc.
    if (timed && sliding.sample && now.QuadPart - sliding.sample <
        frequency / sliding.hz)
        return;
    RECT r = sliding.original;
    if (!flush && !escape && EqualRect(&sliding.last, &sliding.original) &&
        std::labs(pt.x - sliding.start.x) + std::labs(pt.y - sliding.start.y) <
        MulDiv(4, scale, 96)) {
        if (!Down(Primary()))
            EndSlide();
        return;
    }
    if (!escape) {
        LONG dx = pt.x - sliding.start.x, dy = pt.y - sliding.start.y;
        if (!sliding.edge) {
            r.left += dx;
            r.right += dx;
            r.top += dy;
            r.bottom += dy;
        }
        MONITORINFO m{};
        m.cbSize = sizeof(m);
        if (!GetMonitorInfoW(MonitorFromRect(&r,
            MONITOR_DEFAULTTONEAREST), &m)) {
            EndSlide();
            return;
        }
        auto& w = m.rcWork;
        if (sliding.edge) {
            r = ResizeFrom(r, sliding.edge, dx, dy, w, scale, g->vertical != 0);
            LONG minimum = (std::min)(LONG(MulDiv(720, scale, 96)),
                sliding.original.right - sliding.original.left);
            if (g->third || Stacked(g->fixedSide)) {
                LONG height = (std::min)(LONG(MulDiv(400, scale, 96)),
                    sliding.original.bottom - sliding.original.top);
                if (r.bottom - r.top < height) {
                    if (sliding.edge & gripTop)
                        r.top = r.bottom - height;
                    else
                        r.bottom = r.top + height;
                }
            }
            if (g->fixed && !Stacked(g->fixedSide) &&
                r.right - r.left < minimum) {
                if (sliding.edge & gripLeft)
                    r.left = r.right - minimum;
                else
                    r.right = r.left + minimum;
            }
        }
        else {
            LONG x = r.right < w.left + 90 ? w.left + 90 - r.right : r.left >
                w.right - 90 ? w.right - 90 - r.left :
                0;
            if (g->vertical == 1 && r.left < w.left + ReservedWidth(*g, scale))
                x = w.left + ReservedWidth(*g, scale) - r.left;
            if (g->vertical == 2 && r.right > w.right -
                ReservedWidth(*g, scale))
                x = w.right - ReservedWidth(*g, scale) - r.right;
            LONG minTop = w.top + (g->vertical ? 0 :
                MulDiv(opt.height, scale, 96));
            LONG y = r.top < minTop ? minTop - r.top : r.top > w.bottom - 48 ?
                w.bottom - 48 - r.top :
                0;
            r.left += x;
            r.right += x;
            r.top += y;
            r.bottom += y;
        }
    }
    if (flush || !EqualRect(&r, &sliding.last)) {
        auto& lead = g->tabs[k];
        Info a;
        bool alreadySent = flush && EqualRect(&r, &sliding.goal);
        if (!MotionLive(lead, a) || a.minimized || a.maximized ||
            GetForegroundWindow() != h) {
            EndSlide();
            return;
        }
        if (!sliding.initialized && held && (sliding.edge || !g->fixed)) {
            InitSlideMotion(lead);
            if (sliding.edge)
                sliding.hz = (std::min)(sliding.hz, 60);
        }
        if (!alreadySent && !Request(lead, r, &a)) {
            Wh_Log(L"drag leader unavailable group=%d", Id(*g));
            EndSlide();
            return;
        }
        if (timed)
            sliding.sample = now.QuadPart;
        sliding.goal = r;
        // Resize requests are asynchronous too. A slow or constrained
        // leader must never leave the strip at a speculative position.
        sliding.finishing = sliding.edge && !held;
        if ((sliding.edge || (held && !g->fixed)) && !SlideArrived(lead)) {
            sliding.pending = true;
            return;
        }
        PublishSlide(*g, k, r);
    }
    if (escape || !Down(Primary())) {
        // The last pointer sample may already have arrived before button-up.
        // Settle any deferred peers even when the leader no longer moves.
        if (sliding.edge && !sliding.finishing) {
            sliding.finishing = true;
            PublishSlide(*g, k, sliding.last);
        }
        EndSlide();
    }
}

constexpr wchar_t panelClass[] = L"Nami.WindowTabs.Management10";
enum {
    toggleLock = 102, duplicateOne, detachOne, detachAll, closeOne, closeAll,
        tabField, groupField, confirmClose, cancelClose
};
struct Panel {
    HWND hot = nullptr;
    HFONT font = nullptr, heading = nullptr, icons = nullptr;
    HWND h = nullptr, selected = nullptr;
    HWND members[maxTabs]{};
    int count = 0;
};
Panel panel;
void ReleaseGroup(Group&, PCWSTR);
Group* PanelGroup() {
    auto g = FindGroup(panel.selected);
    if (!g || panel.count != g->count)
        return nullptr;
    for (int i = 0; i < g->count; i++)
        if (g->tabs[i].closed || g->tabs[i].member.h != panel.members[i])
            return nullptr;
    return g;
}

void ToggleLock(Group& g) {
    g.locked = !g.locked;
    if (FindGroup(mark.h) == &g)
        mark = Member{};
    Wh_Log(L"group=%d locked=%d", Id(g), (int) g.locked);
}

bool CanDuplicate(const Group& g, int index) {
    const auto& t = g.tabs[index];
    return !g.locked && !g.sleeping && g.count < maxTabs &&
        !t.closed && !t.unavailable && !t.member.initial.taskManager &&
        _wcsicmp(t.member.initial.app.c_str(),
        L"ApplicationFrameHost.exe") != 0;
}

constexpr UINT closeRestoreTimer = 12;

// A close-all request owns the entire original membership. New arrivals
// have no deadline, and a transfer clears the departing tab's deadline.
void CancelGroupClose(Group& g) {
    g.closeAllCount = 0;
    for (int i = 0; i < g.count; ++i)
        g.tabs[i].closeDeadline = 0;
}

enum class CloseState { Invalid, Waiting, Ready };

CloseState CheckClose(Group& g, Tab& t, bool all, bool prepare) {
    Info current;
    if (sessionEnding || g.locked || (!all && (t.pinned || t.unavailable)) ||
        (!prepare && GetTickCount64() >= t.closeDeadline) ||
        !Live(t, current))
        return CloseState::Invalid;
    if (current.minimized || current.maximized)
        return t.shadowInset || t.expandingShadow
            ? CloseState::Invalid : CloseState::Ready;

    RECT actual{}, expected = OuterAt(t, g.shared);
    if (prepare && !t.shadowInset && !t.expandingShadow && !t.waiting)
        return CloseState::Ready;
    if (!t.shadowInset && GetWindowRect(t.member.h, &actual) &&
        EqualRect(&actual, &expected)) {
        t.expandingShadow = false;
        return CloseState::Ready;
    }
    if (prepare && !(t.shadowInset ? SetShadowInset(t, g.shared, 0)
                                   : Request(t, g.shared)))
        return CloseState::Invalid;
    return CloseState::Waiting;
}

bool SendTabClose(Tab& t) {
    t.closeDeadline = 0;
    if (!PostMessageW(t.member.h, WM_CLOSE, 0, 0)) {
        Wh_Log(L"close post failed err=%lu", GetLastError());
        return false;
    }
    // WM_CLOSE has no cancellation reply. Give the app time to handle it.
    // Live excludes disabled owners while a modal save prompt is open.
    t.closeHoldUntil = GetTickCount64() + 2000;
    return true;
}

bool QueueTabClose(Group& g, Tab& t) {
    if (g.closeAllCount || t.closeDeadline)
        return false;
    auto state = CheckClose(g, t, false, true);
    if (state == CloseState::Ready)
        return SendTabClose(t);
    if (state == CloseState::Invalid ||
        !SetTimer(controller, closeRestoreTimer, 25, nullptr))
        return false;
    t.closeDeadline = GetTickCount64() + 1500;
    return true;
}

// Dispatch the whole confirmed batch in one controller turn. Otherwise a
// fast first close could dissolve a two-tab group before the second post.
bool AdvanceGroupClose(Group& g, bool prepare) {
    bool waiting = false;
    if (g.count != g.closeAllCount) {
        CancelGroupClose(g);
        return false;
    }
    for (int i = 0; i < g.count; ++i) {
        auto state = CheckClose(g, g.tabs[i], true, prepare);
        if (state == CloseState::Invalid) {
            CancelGroupClose(g);
            Wh_Log(L"close all canceled before dispatch");
            return false;
        }
        if (state == CloseState::Waiting)
            waiting = true;
    }
    if (waiting)
        return true;
    g.closeAllCount = 0;
    for (int i = 0; i < g.count; ++i)
        SendTabClose(g.tabs[i]);
    return false;
}

void PollCloseRestore() {
    bool pendingClose = false;
    for (auto& g : groups) {
        if (g.closeAllCount) {
            if (AdvanceGroupClose(g, false))
                pendingClose = true;
            continue;
        }
        for (int i = 0; i < g.count; ++i) {
            auto& t = g.tabs[i];
            if (!t.closeDeadline)
                continue;
            auto state = CheckClose(g, t, false, false);
            if (state == CloseState::Ready)
                SendTabClose(t);
            else if (state == CloseState::Waiting)
                pendingClose = true;
            else
                t.closeDeadline = 0;
        }
    }
    if (!pendingClose)
        KillTimer(controller, closeRestoreTimer);
}

// Session notifications are best effort: never block Windows shutdown or
// synchronously wait for another application's UI thread.
void RestoreSessionShadows() {
    sessionEnding = true;
    CancelPreparedSwitch();
    for (auto& g : groups) {
        CancelGroupClose(g);
        for (int i = 0; i < g.count; ++i) {
            auto& t = g.tabs[i];
            Info current;
            if (!t.shadowInset || !Live(t, current))
                continue;
            if (current.minimized || current.maximized) {
                WINDOWPLACEMENT placement{};
                placement.length = sizeof(placement);
                if (GetWindowPlacement(t.member.h, &placement)) {
                    placement.rcNormalPosition = ShadowBounds(
                        placement.rcNormalPosition, -t.shadowInset);
                    placement.flags |= WPF_ASYNCWINDOWPLACEMENT;
                    if (SetWindowPlacement(t.member.h, &placement))
                        t.shadowInset = 0;
                }
            } else {
                SetShadowInset(t, g.shared, 0);
            }
        }
    }
    KillTimer(controller, closeRestoreTimer);
}

void HandleCloseConfirmation(HWND h, int action) {
    auto g = PanelGroup();
    if (action != confirmClose || !g || g->locked ||
        GetForegroundWindow() != h) {
        DestroyWindow(h);
        return;
    }
    g->closeAllCount = g->count;
    const auto deadline = GetTickCount64() + 1500;
    for (int i = 0; i < g->count; ++i)
        g->tabs[i].closeDeadline = deadline;
    if (AdvanceGroupClose(*g, true) &&
        !SetTimer(controller, closeRestoreTimer, 25, nullptr))
        CancelGroupClose(*g);
    DestroyWindow(h);
    RefreshStrip();
}

void DrawPanelAction(HWND h, const DRAWITEMSTRUCT& d) {
    auto dc = d.hDC;
    int saved = SaveDC(dc);
    UINT dpi = GetDpiForWindow(h);
    auto px = [dpi](int n) {
        return MulDiv(n, dpi, 96);
    };
    bool disabled = d.itemState & ODS_DISABLED;
    bool focused = d.itemState & ODS_FOCUS;
    bool hot = !disabled && (panel.hot == d.hwndItem ||
        (d.itemState & ODS_SELECTED));
    bool danger = d.CtlID == confirmClose;
    COLORREF base = PanelBase(), ink = PanelInk(), fill = base;
    if (hot || focused)
        fill = opt.light ? RGB(232, 232, 232) : RGB(57, 57, 57);
    if (danger)
        ink = opt.light ? RGB(180, 32, 40) : RGB(255, 151, 154);
    if (disabled)
        ink = opt.light ? RGB(151, 151, 151) : RGB(130, 130, 130);
    RECT r = d.rcItem;
    Fill(dc, r, base);
    Pill(dc, r, px(6), base, focused ? PanelInk() : fill, fill, 1);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, ink);
    wchar_t text[100]{};
    GetWindowTextW(d.hwndItem, text, 100);
    SelectObject(dc, panel.icons);
    r.left = px(12);
    DrawTextW(dc, L"\uE711", -1, &r, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
    r.left = px(40);
    SelectObject(dc, panel.font);
    DrawTextW(dc, text, -1, &r, DT_SINGLELINE | DT_VCENTER |
        DT_NOPREFIX | DT_LEFT);
    RestoreDC(dc, saved);
}

LRESULT CALLBACK PanelProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_DRAWITEM && lp && h == panel.h) {
        DrawPanelAction(h, *reinterpret_cast<DRAWITEMSTRUCT*>(lp));
        return TRUE;
    }
    if (msg == WM_TIMER && wp == 1 && h == panel.h) {
        if (OverlayVisible(GetForegroundWindow())) {
            DestroyWindow(h);
            return 0;
        }
        POINT p{};
        if (GetCursorPos(&p)) {
            HWND child = WindowFromPoint(p);
            if (!child || GetParent(child) != h || GetDlgCtrlID(child) <
                confirmClose || GetDlgCtrlID(child) > cancelClose)
                child = nullptr;
            if (panel.hot != child) {
                if (panel.hot)
                    InvalidateRect(panel.hot, nullptr, FALSE);
                panel.hot = child;
                if (child)
                    InvalidateRect(child, nullptr, FALSE);
            }
        }
        return 0;
    }
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(h, &ps);
        RECT r{};
        GetClientRect(h, &r);
        UINT dpi = GetDpiForWindow(h);
        auto px = [dpi](int n) {
            return MulDiv(n, dpi, 96);
        };
        Fill(dc, r, PanelBase());
        wchar_t title[128]{};
        GetWindowTextW(h, title, 128);
        RECT label{px(16), px(5), px(298), px(37)};
        auto prev = SelectObject(dc, panel.heading);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, PanelInk());
        DrawTextW(dc, title, -1, &label, DT_SINGLELINE | DT_VCENTER |
            DT_END_ELLIPSIS | DT_NOPREFIX);
        SelectObject(dc, prev);
        EndPaint(h, &ps);
        return 0;
    }
    if (msg == WM_SETTEXT && h == panel.h) {
        auto rc = DefWindowProcW(h, msg, wp, lp);
        InvalidateRect(h, nullptr, FALSE);
        return rc;
    }
    if (msg == WM_COMMAND && HIWORD(wp) == BN_CLICKED && h == panel.h &&
        (LOWORD(wp) == confirmClose || LOWORD(wp) == cancelClose)) {
        HandleCloseConfirmation(h, LOWORD(wp));
        return 0;
    }
    if (msg == WM_ACTIVATE && LOWORD(wp) == WA_INACTIVE && h == panel.h)
        PostMessageW(h, WM_CLOSE, 0, 0);
    if (msg == WM_NCDESTROY && h == panel.h) {
        KillTimer(h, 1);
        for (auto font : {
            panel.font, panel.icons, panel.heading
        })
            if (font)
                DeleteObject(font);
        panel = Panel{};
    }
    return DefWindowProcW(h, msg, wp, lp);
}

void OpenCloseConfirmation(Group& g, int index) {
    if (panel.h || g.locked || index < 0 || index >= g.count)
        return;
    ReleaseStripLayer();
    HWND owner = g.tabs[index].member.h;
    UINT dpi = GetDpiForWindow(owner);
    if (!dpi)
        return;
    POINT pt{};
    MONITORINFO m{};
    m.cbSize = sizeof(m);
    if (!GetCursorPos(&pt) || !GetMonitorInfoW(MonitorFromWindow(owner,
        MONITOR_DEFAULTTONULL), &m))
        return;
    auto px = [dpi](int n) {
        return MulDiv(n, dpi, 96);
    };
    DWORD style = WS_POPUP | WS_CLIPCHILDREN;
    RECT box{0, 0, px(312), px(123)};
    AdjustWindowRectExForDpi(&box, style, FALSE, WS_EX_TOOLWINDOW, dpi);
    int w = box.right - box.left, height = box.bottom - box.top;
    if (pt.x + w > m.rcWork.right)
        pt.x = m.rcWork.right - w;
    if (pt.y + height > m.rcWork.bottom)
        pt.y = m.rcWork.bottom - height;
    if (pt.x < m.rcWork.left)
        pt.x = m.rcWork.left;
    if (pt.y < m.rcWork.top)
        pt.y = m.rcWork.top;
    auto instance = GetModuleHandleW(nullptr);
    PCWSTR title = PinCount(g) ? L"Close all windows, including pinned?" :
                                 L"Close all windows in this group?";
    HWND h = CreateWindowExW(WS_EX_TOOLWINDOW, panelClass, title, style, pt.x,
        pt.y, w, height, nullptr, nullptr, instance, nullptr);
    if (!h)
        return;
    panel.h = h;
    panel.font = MenuTypeface(dpi, 14);
    panel.heading = MenuTypeface(dpi, 15, FW_SEMIBOLD);
    panel.icons = MenuTypeface(dpi, 15, FW_NORMAL, L"Segoe Fluent Icons");
    int corner = 2;
    DwmSetWindowAttribute(h, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
    HRGN shape = CreateRoundRectRgn(0, 0, w + 1, height + 1, px(16), px(16));
    if (shape && !SetWindowRgn(h, shape, FALSE))
        DeleteObject(shape);
    SetTimer(h, 1, 40, nullptr);
    panel.selected = g.tabs[index].member.h;
    panel.count = g.count;
    for (int i = 0; i < g.count; i++)
        panel.members[i] = g.tabs[i].member.h;
    auto button = [&](PCWSTR text, int id, int y) {
        HWND child = CreateWindowExW(0, L"BUTTON", text, WS_CHILD | WS_VISIBLE |
            WS_TABSTOP | BS_OWNERDRAW, px(8), px(y), px(296), px(34), h,
            reinterpret_cast<HMENU>((INT_PTR) id), instance, nullptr);
        if (!child)
            return false;
        SendMessageW(child, WM_SETFONT, (WPARAM) panel.font, TRUE);
        return true;
    };
    if (!button(L"Close all windows", confirmClose, 42) ||
        !button(L"Cancel", cancelClose, 78)) {
        DestroyWindow(h);
        return;
    }
    ShowWindow(h, SW_SHOW);
    SetForegroundWindow(h);
    SetFocus(GetDlgItem(h, cancelClose));
}

void Cycle(Group& g, int step) {
    int k = g.Index(CycleStart(g, displayed));
    if (k < 0 || displayed != GetForegroundWindow())
        return;
    for (int n = 1; n < g.count; ++n) {
        k = (k + step + g.count) % g.count;
        if (!g.tabs[k].unavailable && !g.tabs[k].closed) {
            Command(switchKey, g.tabs[k].member.h);
            return;
        }
    }
}

std::wstring CaptureFolder(HWND source);
void CloseTab(Group& g, int i, bool fromBackground = false) {
    auto canClose = [&]() {
        if (i < 0 || i >= g.count || g.locked || g.tabs[i].pinned ||
            g.tabs[i].closed || g.tabs[i].unavailable)
            return false;
        return fromBackground || (GetForegroundWindow() == displayed &&
            FindGroup(displayed) == &g);
    };
    Info current;
    if (!canClose() || !Live(g.tabs[i], current))
        return;
    const HWND target = g.tabs[i].member.h;
    if (ExplorerFolder(current)) {
        // Shell calls may dispatch messages and compact or reorder the tab array.
        auto folder = CaptureFolder(target);
        i = g.Index(target);
        Info latest;
        if (!canClose() || !Live(g.tabs[i], latest) ||
            !SameIdentity(current, latest))
            return;
        g.tabs[i].lastFolder = std::move(folder);
    }
    // A canceled save prompt must leave the window in its group.
    BOOL sent = QueueTabClose(g, g.tabs[i]);
    Wh_Log(L"close group=%d tab=%d requested=%d", Id(g), i + 1, (int) sent);
}

void FollowDrag(bool finish = false) {
    HWND h = nativeMove;
    auto g = FindGroup(h);
    GUITHREADINFO ui{};
    ui.cbSize = sizeof(ui);
    bool valid = g && displayed == h && h == GetForegroundWindow() &&
        !sliding.h;
    bool moving = valid && !finish && GetGUIThreadInfo(0, &ui) &&
        (ui.flags & GUI_INMOVESIZE);
    if (valid)
        TrackNative(*g, h, !moving);
    if (!moving) {
        StopNativeTracking();
    }
}

struct ClosedEntry {
    UINT id = 0;
    std::wstring path, app, alias, folder;
    bool explorer = false;
    int slot = 0;
    Member survivor{};
    TabStyle style = TabStyle::Default;
    TabStyle groupStyle = TabStyle::Default, survivorStyle = TabStyle::Default;
};
std::vector<ClosedEntry> closedTabs;
void RememberClosed(const Tab& t, int slot, Member survivor = {},
    TabStyle groupStyle = TabStyle::Default, TabStyle survivorStyle =
    TabStyle::Default) {
                        const auto& x = t.member.initial;
                        if (x.executable.empty() || x.taskManager ||
                            !_wcsicmp(x.app.c_str(),
                            L"ApplicationFrameHost.exe"))
                            return;
                        static UINT serial = 0;
                        if (++serial >= 1000000000)
                            serial = 1;
                        closedTabs.insert(closedTabs.begin(),
                            ClosedEntry{serial, x.executable, x.app, t.alias,
                            t.lastFolder, x.cls == L"CabinetWClass" &&
                            !_wcsicmp(x.app.c_str(), L"explorer.exe"),
                            slot, std::move(survivor), t.style,
                            groupStyle, survivorStyle});
                        if (closedTabs.size() > 10)
                            closedTabs.pop_back();
                    }
struct AddTarget {
    ClosedEntry reopen;
    bool duplicate = false;
    Member anchor;
    HWND order[maxTabs]{};
    int count = 0;
};
AddTarget Snapshot(Group& g, HWND h) {
    AddTarget target;
    int k = g.Index(h);
    if (k < 0)
        return target;
    target.anchor = g.tabs[k].member;
    target.count = g.count;
    for (int i = 0; i < g.count; i++)
        target.order[i] = g.tabs[i].member.h;
    return target;
}

Group* Destination(const AddTarget& t, Info& a) {
    auto g = FindGroup(t.anchor.h);
    if (!g || g->locked || g->sleeping || g->count != t.count ||
        g->count >= maxTabs)
        return nullptr;
    for (int i = 0; i < g->count; i++)
        if (g->tabs[i].closed || t.order[i] != g->tabs[i].member.h)
            return nullptr;
    if (!Live(g->tabs[g->Index(t.anchor.h)], a) || a.minimized ||
        !SameIdentity(t.anchor.initial, a))
        return nullptr;
    return g;
}

bool AddWindow(const AddTarget& t, const Member& item) {
    Info anchor, x;
    auto g = Destination(t, anchor);
    if (!g || FindGroup(item.h) || !Current(item, x) ||
        !Compatible(t.anchor.h, anchor, item.h, x))
        return false;
    Tab added;
    added.member = {item.h, x};
    added.restore = true;
    FitBorders(added, *g);
    if (!Request(added, g->shared))
        return false;
    int slot = t.duplicate ? g->Index(t.anchor.h) + 1 : g->count;
    if (t.reopen.id) {
        added.alias = t.reopen.alias;
        added.style = t.reopen.style;
        slot = (std::min)(t.reopen.slot, g->count);
    }
    if (slot < PinCount(*g))
        slot = PinCount(*g);
    for (int i = g->count; i > slot; --i)
        g->tabs[i] = std::move(g->tabs[i - 1]);
    g->tabs[slot] = std::move(added);
    ++g->count;
    g->sampled = nullptr;
    mark = Member{};
    paintLogged = false;
    Wh_Log(L"added group=%d tabs=%d app=%ls", Id(*g), g->count, x.app.c_str());
    SetForegroundWindow(item.h);
    RefreshStrip();
    return true;
}

bool AddMarkedWindow(Group& g, int index, WPARAM wp) {
    if (!(wp & MK_CONTROL) || index < 0 || index >= g.count || !mark.h ||
        FindGroup(mark.h))
        return false;
    Member item = mark;
    if (!AddWindow(Snapshot(g, g.tabs[index].member.h), item))
        Wh_Log(L"marked window could not join group=%d app=%ls", Id(g),
            item.initial.app.c_str());
    return true;
}

void BarDouble(Group& g, HWND h, bool shift) {
    int k = g.Index(h);
    Info a;
    if (k < 0 || !Live(g.tabs[k], a) || a.minimized || g.sleeping)
        return;
    if (h != GetForegroundWindow() && !SetForegroundWindow(h))
        return;
    int cmd = shift ? SW_MINIMIZE : a.maximized ? SW_RESTORE : SW_SHOWMAXIMIZED;
    g.lead = h;
    g.tabs[k].stateCmd = 0;
    StateRequest(g.tabs[k], cmd);
}

std::atomic<HWND> menuOwner{nullptr};
struct Picker {
    AddTarget target;
    Info info;
    std::vector<Member> choices;
};
BOOL CALLBACK ListChoices(HWND h, LPARAM data) {
    auto& p = *reinterpret_cast<Picker*>(data);
    Info x;
    if (!FindGroup(h) && Usable(h, x) &&
        Compatible(p.target.anchor.h, p.info, h, x))
        p.choices.push_back({h, x});
    return TRUE;
}

bool MozillaApp(PCWSTR path) {
    auto base = std::wcsrchr(path, L'\\');
    base = base ? base + 1 : path;
    return !_wcsicmp(base, L"firefox.exe") || !_wcsicmp(base, L"librewolf.exe");
}

struct Launch {
    bool officeHome = false, word = false, standalone = false,
        stripOnly = false;
    HWND candidate = nullptr, reported = nullptr;
    ULONGLONG since = 0;
    std::wstring browser, duplicateImage;
    HWND restoring = nullptr;
    AddTarget target;
    std::vector<HWND> before;
    ULONGLONG until = 0;
    bool folder = false, custom = false;
    DWORD launchedPid = 0;
};
Launch launch;
BOOL CALLBACK RememberWindows(HWND h, LPARAM data) {
    auto job = reinterpret_cast<Launch*>(data);
    if (IsWindowVisible(h))
        job->before.push_back(h);
    return TRUE;
}

using Paths = std::vector<std::wstring>;
Paths recentApps, pickedFolders;
void Remember(Paths & list, const std::wstring& path) {
    if (path.empty())
        return;
    for (auto it = list.begin(); it != list.end(); ++it) {
        if (!_wcsicmp(it->c_str(), path.c_str())) {
            list.erase(it);
            break;
        }
    }
    list.insert(list.begin(), path);
    if (list.size() > 6)
        list.resize(6);
}

bool LocalPath(const std::wstring& path) {
    if (path.size() < 3 || path[1] != L':' || path[2] != L'\\')
        return false;
    wchar_t root[] = {path[0], L':', L'\\', 0};
    return GetDriveTypeW(root) == DRIVE_FIXED;
}

bool LocalFolder(const std::wstring& path) {
    if (!LocalPath(path))
        return false;
    DWORD attr = GetFileAttributesW(path.c_str());
    return attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY);
}

void ObserveDesktopReturn(HWND);
void CALLBACK RecentFocus(HWINEVENTHOOK, DWORD, HWND h, LONG,
    LONG, DWORD, DWORD) {
    if (!h)
        return;
    if (displayed && GetForegroundWindow() == h && h != displayed &&
        FindGroup(h) != FindGroup(displayed))
        ReleaseStripLayer();
    ObserveDesktopReturn(h);
    if (h != GetForegroundWindow())
        return;
    if (controller && (displayed || FindGroup(h)))
        PostMessageW(controller, focusNotice, 0, 0);
    Info a;
    if (!Inspect(h, a) || !a.known || a.tool || a.shell || a.dialog ||
        a.owner || a.cloak || a.top || !a.resizable || a.minimized ||
        a.blocked || !_wcsicmp(a.app.c_str(), L"explorer.exe") ||
        !_wcsicmp(a.app.c_str(), L"notepad.exe") ||
        !_wcsicmp(a.app.c_str(), L"ApplicationFrameHost.exe"))
        return;
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, a.pid);
    if (!p)
        return;
    wchar_t buf[2048]{};
    DWORD size = 2048;
    bool ok = QueryFullProcessImageNameW(p, 0, buf, &size) != FALSE;
    CloseHandle(p);
    if (ok && size > 4 && !_wcsicmp(buf + size - 4, L".exe") && LocalPath(buf))
        Remember(recentApps, buf);
}

Paths RecentFolders() {
    Paths folders;
    for (const auto& path : pickedFolders)
        if (LocalFolder(path))
            folders.push_back(path);
    wchar_t dir[MAX_PATH]{};
    if (folders.size() == 6 || FAILED(SHGetFolderPathW(nullptr, CSIDL_RECENT,
        nullptr, 0, dir)) || !LocalPath(dir))
        return folders;
    struct Link {
        FILETIME time;
        std::wstring path;
    };
    std::vector<Link> links;
    std::wstring prefix = std::wstring(dir) + L"\\";
    WIN32_FIND_DATAW data{};
    HANDLE search = FindFirstFileW((prefix + L"*.lnk").c_str(), &data);
    if (search == INVALID_HANDLE_VALUE)
        return folders;
    do {
        if (!(data.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY |
            FILE_ATTRIBUTE_REPARSE_POINT)))
            links.push_back({data.ftLastWriteTime, prefix + data.cFileName});
    } while (FindNextFileW(search, &data));
    FindClose(search);
    std::sort(links.begin(), links.end(), [](const Link& a, const Link& b) {
        return CompareFileTime(&a.time, &b.time) > 0;
    });
    // Read stored targets only. Never resolve or execute a Recent shortcut.
    for (size_t n = 0; n < links.size() && n < 32 && folders.size() < 6; n++) {
        IShellLinkW* link = nullptr;
        if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr,
            CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&link))))
            break;
        IPersistFile* file = nullptr;
        wchar_t raw[MAX_PATH]{};
        if (SUCCEEDED(link->QueryInterface(IID_PPV_ARGS(&file)))) {
            if (SUCCEEDED(file->Load(links[n].path.c_str(), STGM_READ)))
                link->GetPath(raw, MAX_PATH, nullptr, SLGP_RAWPATH);
            file->Release();
        }
        link->Release();
        std::wstring path(raw);
        if (!LocalPath(path))
            continue;
        DWORD attrs = GetFileAttributesW(raw);
        if (attrs == INVALID_FILE_ATTRIBUTES)
            continue;
        if (!(attrs & FILE_ATTRIBUTE_DIRECTORY)) {
            auto pos = path.rfind(L'\\');
            if (pos == std::wstring::npos)
                continue;
            path.resize(pos == 2 ? 3 : pos);
        }
        if (!LocalFolder(path))
            continue;
        bool seen = false;
        for (const auto& f : folders)
            if (!_wcsicmp(f.c_str(), path.c_str()))
                seen = true;
        if (!seen)
            folders.push_back(path);
    }
    return folders;
}

// Simple two-level menus. Both surfaces use the same borderless window class.
constexpr wchar_t popupClass[] = L"Nami.WindowTabs.Popup284";
struct PopEntry {
    UINT command;
    std::wstring text, icon, detail;
    bool disabled = false;
    std::vector<PopEntry> children;
    COLORREF swatch = 0xffffffffu;
    bool divider() const {
        return text.empty();
    }
};
using PopList = std::vector<PopEntry>;
void MenuRow(PopList & list, UINT id, PCWSTR text, PCWSTR icon = L"",
    PCWSTR detail = L"", bool disabled = false) {
    list.push_back({id, text, icon, detail, disabled, {}});
}

void PopDivider(PopList & list) {
    MenuRow(list, 0, L"");
}

PopList & Branch(PopList & list, PCWSTR text, PCWSTR icon) {
    MenuRow(list, 0, text, icon);
    return list.back().children;
}

void RecentSection(PopList & list, PCWSTR title, const Paths & paths,
    UINT first, bool apps) {
    auto& sub = Branch(list, title, apps ? L"\uE823" : L"\uE8B7");
    if (paths.empty())
        MenuRow(sub, 0, apps ? L"No recent apps" : L"No recent folders",
            L"", L"", true);
    for (size_t i = 0; i < paths.size(); ++i) {
        auto name = paths[i].substr(paths[i].find_last_of(L"\\/") + 1);
        if (apps && name.size() > 4 &&
            !_wcsicmp(name.c_str() + name.size() - 4, L".exe"))
            name.resize(name.size() - 4);
        MenuRow(sub, first + static_cast<UINT>(i), name.empty() ?
            paths[i].c_str() : name.c_str(), apps ? L"\uE71D" : L"\uE8B7",
            paths[i].c_str());
    }
}

struct PopSurface {
    HWND h = nullptr;
    const PopList * rows = nullptr;
    RECT rect{};
    int hot = -1, scroll = 0, limit = 0;
    bool column = false;
};
struct PopupSession {
    PopSurface root, sub;
    RECT work{};
    UINT dpi = 96, result = 0;
    bool done = false;
    int branch = -1, pressed = -1;
    PopSurface* down = nullptr;
    int px(int n) const {
        return MulDiv(n, dpi, 96);
    }
    int height(const PopEntry& e) const {
        return px(e.divider() ? 8 : e.detail.empty() ? 27 : 40);
    }
    int top(const PopSurface& p, int index) const {
        int y = px(5) - p.scroll;
        for (int i = 0; i < index; ++i)
            y += height((*p.rows)[i]);
        return y;
    }
    int hit(const PopSurface& p, POINT point) const {
        if (!p.rows || !PtInRect(&p.rect, point))
            return -1;
        int y = p.rect.top + px(5) - p.scroll;
        for (int i = 0; i < (int) p.rows->size(); ++i) {
            const auto& e = (*p.rows)[i];
            y += height(e);
            if (point.y < y)
                return point.y >= y - height(e) && !e.disabled &&
                    !e.divider() ? i : -1;
        }
        return -1;
    }
    void closeSub() {
        if (down == &sub)
            down = nullptr;
        if (sub.h)
            ShowWindow(sub.h, SW_HIDE);
        sub.rows = nullptr;
        sub.hot = -1;
        branch = -1;
    }
    int pad(const PopSurface& p, const PopEntry& e) const {
        return px(p.column && (e.command || !e.children.empty() ||
            !e.icon.empty()) ? 38 : 14);
    }
    int menuWidth(PopSurface& p, const PopList & list, int minimum) const {
        // Keep the text column stable when a different item is checked.
        p.column = std::any_of(list.begin(), list.end(), [](const PopEntry& e) {
            return !e.icon.empty() || e.swatch != 0xffffffffu;
        });
        int width = px(minimum);
        HDC dc = GetDC(p.h);
        if (!dc)
            return width;
        HFONT font = MenuTypeface(dpi, 13);
        auto old = font ? SelectObject(dc, font) : nullptr;
        for (const auto& e : list) {
            if (e.divider())
                continue;
            SIZE size{};
            if (GetTextExtentPoint32W(dc, e.text.c_str(),
                int(e.text.size()), &size))
                width = (std::max)(width, int(size.cx) + pad(p, e) +
                    px(e.children.empty() ? 16 : 31));
        }
        if (old)
            SelectObject(dc, old);
        if (font)
            DeleteObject(font);
        ReleaseDC(p.h, dc);
        return (std::min)(width, px((std::max)(minimum, 320)));
    }
    void show(PopSurface& p, const PopList & list, int x, int y, int width) {
        p.rows = &list;
        p.scroll = 0;
        p.hot = -1;
        int total = top(p, (int) list.size()) + px(5);
        int w = (std::min)(menuWidth(p, list, width),
            int(work.right - work.left));
        int ht = (std::min)(total, int(work.bottom - work.top));
        p.limit = total - ht;
        if (&p == &sub && x + w > work.right)
            x = root.rect.left - w + 1;
        x = (std::max)(int(work.left), (std::min)(x, int(work.right) - w));
        y = (std::max)(int(work.top), (std::min)(y, int(work.bottom) - ht));
        p.rect = {x, y, x + w, y + ht};
        HRGN r = CreateRoundRectRgn(0, 0, w + 1, ht + 1, px(16), px(16));
        if (r && !SetWindowRgn(p.h, r, FALSE))
            DeleteObject(r);
        SetWindowPos(p.h, HWND_TOP, x, y, w, ht,
            SWP_NOACTIVATE | SWP_SHOWWINDOW);
        InvalidateRect(p.h, nullptr, FALSE);
    }
    void expand(int i) {
        if (i < 0 || i == branch)
            return;
        closeSub();
        const auto& e = (*root.rows)[i];
        if (e.children.empty())
            return;
        branch = i;
        int width = 165;
        for (auto& child : e.children) {
            if (!child.detail.empty())
                width = 316;
            else if (child.text.size() > 24 && width < 196)
                width = 196;
        }
        show(sub, e.children, root.rect.right - 1, root.rect.top + top(root,
            i) - px(5), width);
    }
    void select(PopSurface& p, int i) {
        if (p.hot == i)
            return;
        p.hot = i;
        if (i >= 0) {
            int y = top(p, i), bottom = y + height((*p.rows)[i]);
            int bound = p.rect.bottom - p.rect.top - px(5);
            if (y < px(5))
                p.scroll = (std::max)(0, p.scroll + y - px(5));
            else if (bottom > bound)
                p.scroll = (std::min)(p.limit, p.scroll + bottom - bound);
        }
        InvalidateRect(p.h, nullptr, FALSE);
    }
    void step(PopSurface& p, int delta) {
        int n = (int) p.rows->size(), i = p.hot < 0 ?
            (delta > 0 ? -1 : 0) : p.hot;
        for (int j = 0; j < n; ++j) {
            i = (i + n + delta) % n;
            auto& e = (*p.rows)[i];
            if (!e.disabled && !e.divider()) {
                select(p, i);
                return;
            }
        }
    }
    void boundary(PopSurface& p, bool last) {
        p.scroll = last ? p.limit : 0;
        p.hot = -1;
        step(p, last ? -1 : 1);
    }
    void choose(PopSurface& p, int i) {
        if (i < 0)
            return;
        auto& e = (*p.rows)[i];
        if (e.disabled || e.divider())
            return;
        if (!e.children.empty()) {
            expand(i);
            step(sub, 1);
            return;
        }
        result = e.command;
        done = true;
    }
    void paint(PopSurface& p) {
        PAINTSTRUCT ps{};
        HDC screen = BeginPaint(p.h, &ps);
        RECT r{};
        GetClientRect(p.h, &r);
        if (!p.rows || !r.right || !r.bottom) {
            EndPaint(p.h, &ps);
            return;
        }
        HDC dc = CreateCompatibleDC(screen);
        HBITMAP image = CreateCompatibleBitmap(screen, r.right, r.bottom);
        if (!dc || !image) {
            if (dc)
                DeleteDC(dc);
            if (image)
                DeleteObject(image);
            EndPaint(p.h, &ps);
            return;
        }
        auto prev = SelectObject(dc, image);
        bool light = opt.light;
        COLORREF bg = light ? RGB(250, 250, 250) : RGB(37, 37, 37);
        COLORREF ink = light ? RGB(28, 28, 28) : RGB(242, 242, 242);
        COLORREF dim = light ? RGB(92, 92, 92) : RGB(186, 186, 186);
        COLORREF hair = light ? RGB(226, 226, 226) : RGB(61, 61, 61);
        Fill(dc, r, bg);
        auto font = MenuTypeface(dpi, 13), small = MenuTypeface(dpi, 11);
        auto icons = MenuTypeface(dpi, 14, FW_NORMAL, L"Segoe Fluent Icons");
        auto old = SelectObject(dc, font);
        SetBkMode(dc, TRANSPARENT);
        IntersectClipRect(dc, 0, px(4), r.right, r.bottom - px(4));
        int y = px(5) - p.scroll;
        for (int i = 0; i < (int) p.rows->size(); ++i) {
            const auto& e = (*p.rows)[i];
            int t = y;
            y += height(e);
            if (y <= 0 || t >= r.bottom)
                continue;
            int mid = (t + y) / 2;
            if (e.divider()) {
                Fill(dc, {0, mid, r.right, mid + 1}, hair);
                continue;
            }
            if (p.hot == i && !e.disabled) {
                COLORREF hover = light ? RGB(237, 237, 237) : RGB(53, 53, 53);
                Pill(dc, {px(4), t + 1, r.right - px(4), y - 1}, px(4),
                    bg, hover, hover, 1);
            }
            RECT box{px(12), t, px(30), y};
            SelectObject(dc, icons);
            SetTextColor(dc, dim);
            if (e.swatch != 0xffffffffu) {
                int radius = px(7), cx = px(21);
                COLORREF surface = p.hot == i ? (light ? RGB(237, 237,
                    237) : RGB(53, 53, 53)) : bg;
                Pill(dc, {cx - radius, mid - radius, cx + radius, mid + radius},
                    radius, surface, e.icon.empty() ? hair : ink, e.swatch,
                    px(e.icon.empty() ? 1 : 2));
            } else if (e.command >= toneFirst &&
                e.command < toneFirst + toneCount) {
                int radius = px(7), cx = px(21);
                COLORREF color = GroupInk(e.command - toneFirst, light);
                COLORREF surface = p.hot == i && !e.disabled ?
                    (light ? RGB(237, 237, 237) : RGB(53, 53, 53)) : bg;
                Pill(dc, {cx - radius, mid - radius, cx + radius, mid + radius},
                    radius, surface, color, color, 1);
                if (!e.icon.empty()) {
                    int dot = px(3);
                    Pill(dc, {cx - dot, mid - dot, cx + dot, mid + dot}, dot,
                        color, bg, bg, 1);
                }
            } else
                DrawTextW(dc, e.icon.c_str(), -1, &box,
                    DT_CENTER | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
            if (!e.children.empty()) {
                int x = r.right - px(17);
                for (int k = -px(4); k <= px(4); ++k)
                    SetPixelV(dc, x + px(2) - std::abs(k), mid + k, ink);
            }
            box = {pad(p, e), t, r.right - px(e.children.empty() ? 10 : 27), y};
            if (!e.detail.empty()) {
                box.top += px(2);
                box.bottom = mid + px(1);
            }
            SelectObject(dc, font);
            SetTextColor(dc, e.disabled ? dim : ink);
            DrawTextW(dc, e.text.c_str(), -1, &box,
                DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
            if (!e.detail.empty()) {
                box.top = box.bottom;
                box.bottom = y - px(2);
                SelectObject(dc, small);
                SetTextColor(dc, dim);
                DrawTextW(dc, e.detail.c_str(), -1, &box, DT_SINGLELINE |
                    DT_VCENTER | DT_PATH_ELLIPSIS | DT_NOPREFIX);
            }
        }
        if (p.limit > 0) {
            int track = r.bottom - px(12);
            int length = (std::min)(track, (std::max)(px(16),
                MulDiv(track, r.bottom, r.bottom + p.limit)));
            int start = px(6) + MulDiv(track - length, p.scroll, p.limit);
            if (length > 0)
                Fill(dc, {r.right - px(4), start, r.right - px(2),
                    start + length}, dim);
        }
        BitBlt(screen, 0, 0, r.right, r.bottom, dc, 0, 0, SRCCOPY);
        SelectObject(dc, old);
        SelectObject(dc, prev);
        DeleteObject(font);
        DeleteObject(small);
        DeleteObject(icons);
        DeleteObject(image);
        DeleteDC(dc);
        EndPaint(p.h, &ps);
    }
};
PopupSession* currentPopup = nullptr;
LRESULT CALLBACK PopupProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    auto s = currentPopup;
    if (!s || (h != s->root.h && h != s->sub.h))
        return DefWindowProcW(h, msg, wp, lp);
    if (msg == WM_PAINT) {
        s->paint(h == s->root.h ? s->root : s->sub);
        return 0;
    }
    if (msg == WM_ERASEBKGND)
        return TRUE;
    if (msg == WM_MOUSEACTIVATE)
        return MA_NOACTIVATE;
    if (msg == WM_CLOSE || msg == WM_CANCELMODE ||
        (h == s->root.h && (msg == WM_CAPTURECHANGED ||
        (msg == WM_ACTIVATE && LOWORD(wp) == WA_INACTIVE)))) {
        s->done = true;
        return 0;
    }
    if (msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN) {
        auto& p = s->sub.rows ? s->sub : s->root;
        if (wp == VK_ESCAPE || wp == VK_LEFT) {
            if (s->sub.rows)
                s->closeSub();
            else
                s->done = true;
        } else if (wp == VK_DOWN || wp == VK_UP)
            s->step(p, wp == VK_DOWN ? 1 : -1);
        else if (wp == VK_HOME || wp == VK_END)
            s->boundary(p, wp == VK_END);
        else if (wp == VK_RETURN || wp == VK_SPACE)
            s->choose(p, p.hot);
        else if (wp == VK_RIGHT && !s->sub.rows && p.hot >= 0) {
            s->expand(p.hot);
            if (s->sub.rows)
                s->step(s->sub, 1);
        } else if (msg == WM_SYSKEYDOWN)
            s->done = true;
        return 0;
    }
    if (msg == WM_MOUSEMOVE || msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN ||
        msg == WM_LBUTTONUP || msg == WM_RBUTTONUP || msg == WM_MOUSEWHEEL ||
        msg == WM_MBUTTONDOWN) {
        POINT pt{static_cast<short>(LOWORD(lp)),
            static_cast<short>(HIWORD(lp))};
        if (msg != WM_MOUSEWHEEL)
            ClientToScreen(h, &pt);
        bool inSub = s->sub.rows && PtInRect(&s->sub.rect, pt);
        auto& p = inSub ? s->sub : s->root;
        int i = s->hit(p, pt);
        if (msg == WM_MOUSEWHEEL) {
            p.scroll = (std::clamp)(p.scroll + (GET_WHEEL_DELTA_WPARAM(wp) > 0 ?
                -1 : 1) * s->px(54), 0, p.limit);
            if (!inSub)
                s->closeSub();
            p.hot = -1;
            InvalidateRect(p.h, nullptr, FALSE);
            return 0;
        }
        if (msg == WM_MOUSEMOVE) {
            if (inSub || i >= 0 || !s->sub.rows)
                s->select(p, i);
            if (!inSub && i >= 0)
                s->expand(i);
        } else if (msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN ||
            msg == WM_MBUTTONDOWN) {
            if (!PtInRect(&p.rect, pt)) {
                s->done = true;
                return 0;
            }
            s->down = &p;
            s->pressed = i;
            s->select(p, i);
        } else {
            if (s->down == &p && s->pressed == i)
                s->choose(p, i);
            s->down = nullptr;
        }
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

UINT ShowCompactMenu(HWND bar, const PopList & list, int x, int y, int width) {
    if (currentPopup || list.empty())
        return 0;
    PopupSession s;
    MONITORINFO m{};
    m.cbSize = sizeof(m);
    if (!GetMonitorInfoW(MonitorFromWindow(bar, MONITOR_DEFAULTTONEAREST), &m))
        return 0;
    s.work = m.rcWork;
    s.dpi = GetDpiForWindow(bar);
    if (!s.dpi)
        s.dpi = 96;
    auto create = [](HWND owner, DWORD ex) {
        return CreateWindowExW(WS_EX_TOOLWINDOW | ex, popupClass, L"", WS_POPUP,
            0, 0, 1, 1, owner, nullptr, GetModuleHandleW(nullptr), nullptr);
    };
    ReleaseStripLayer();
    s.root.h = create(bar, 0);
    if (!s.root.h)
        return 0;
    s.sub.h = create(s.root.h, WS_EX_NOACTIVATE);
    if (!s.sub.h) {
        DestroyWindow(s.root.h);
        return 0;
    }
    menuOwner.store(bar);
    currentPopup = &s;
    s.show(s.root, list, x, y, width);
    SetForegroundWindow(s.root.h);
    SetFocus(s.root.h);
    SetCapture(s.root.h);
    MSG msg{};
    while (!s.done) {
        if (OverlayVisible(GetForegroundWindow()))
            break;
        DWORD rc = MsgWaitForMultipleObjectsEx(1, &stopEvent, 125, QS_ALLINPUT,
            MWMO_INPUTAVAILABLE);
        if (rc == WAIT_TIMEOUT)
            continue;
        if (rc != WAIT_OBJECT_0 + 1)
            break;
        for (int n = 0; n < 64 && !s.done && PeekMessageW(&msg, nullptr, 0, 0,
            PM_REMOVE); ++n) {
            if (msg.message == WM_QUIT) {
                PostQuitMessage((int) msg.wParam);
                s.done = true;
                break;
            }
            if (msg.message == WM_HOTKEY) {
                s.done = true;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    bool ours = GetForegroundWindow() == s.root.h;
    currentPopup = nullptr;
    if (GetCapture() == s.root.h)
        ReleaseCapture();
    if (ours)
        SetForegroundWindow(bar);
    DestroyWindow(s.sub.h);
    DestroyWindow(s.root.h);
    menuOwner.store(nullptr);
    return s.result;
}

// Sysnative is visible only to a WOW64 caller. Keep the actual image name
// for QueryFullProcessImageNameW comparisons and for the desktop shell.
struct ExecutablePaths {
    std::wstring image;
    std::wstring local;

    explicit ExecutablePaths(const std::wstring& path) : image(path),
        local(path) {
#ifndef _WIN64
        USHORT machine = IMAGE_FILE_MACHINE_UNKNOWN;
        if (!IsWow64Process2(GetCurrentProcess(), &machine, nullptr) ||
            machine == IMAGE_FILE_MACHINE_UNKNOWN)
            return;

        wchar_t root[MAX_PATH]{};
        UINT n = GetWindowsDirectoryW(root, MAX_PATH);
        if (!n || n >= MAX_PATH)
            return;
        const auto system = std::wstring(root) + L"\\System32\\";
        const auto native = std::wstring(root) + L"\\Sysnative\\";
        if (path.size() > system.size() && !_wcsnicmp(path.c_str(),
            system.c_str(), system.size()))
            local.replace(0, system.size(), native);
        else if (path.size() > native.size() && !_wcsnicmp(path.c_str(),
            native.c_str(), native.size()))
            image.replace(0, native.size(), system);
#endif
    }
};

bool ExecutableExists(const std::wstring& path) {
    const ExecutablePaths paths(path);
    DWORD attrs = GetFileAttributesW(paths.local.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES &&
        !(attrs & FILE_ATTRIBUTE_DIRECTORY);
}

// Preserve an explicitly chosen 32-bit Notepad instead of opening the default one.
bool UseDefaultNotepad(const std::wstring& app, const std::wstring& path) {
    if (_wcsicmp(app.c_str(), L"notepad.exe"))
        return false;
    wchar_t root[MAX_PATH]{};
    UINT n = GetWindowsDirectoryW(root, MAX_PATH);
    if (!n || n >= MAX_PATH)
        return false;
    const auto wow = std::wstring(root) + L"\\SysWOW64\\notepad.exe";
    return _wcsicmp(path.c_str(), wow.c_str()) != 0;
}

HRESULT ShellExecuteFromDesktop(PCWSTR);
void NewWindow(const AddTarget& target, bool folder, const std::wstring& where =
    L"", bool separate = false, bool stripOnly = false) {
    if (!where.empty() && (!folder || where.find(L'"') != std::wstring::npos))
        return;
    std::wstring args = L"/n";
    if (!where.empty())
        args += L",\"" + where + L"\"";
    wchar_t path[MAX_PATH]{};
    UINT n = folder ? GetWindowsDirectoryW(path, MAX_PATH) :
        GetSystemDirectoryW(path, MAX_PATH);
    if (!n || n >= MAX_PATH)
        return;
    std::wstring exe = std::wstring(path) + (folder ? L"\\explorer.exe" :
        L"\\notepad.exe");
    launch = Launch{};
    launch.target = target;
    launch.folder = folder;
    launch.standalone = separate;
    launch.stripOnly = stripOnly;
    if (!EnumWindows(RememberWindows, reinterpret_cast<LPARAM>(&launch)))
        return;
    if (!folder) {
        HRESULT hr = ShellExecuteFromDesktop(exe.c_str());
        Wh_Log(L"Notepad desktop launch hr=0x%08lX standalone=%d",
            (DWORD) hr, int(separate));
        if (SUCCEEDED(hr)) {
            launch.until = GetTickCount64() + 15000;
            return;
        }
    }
    const ExecutablePaths paths(exe);
    auto result = ShellExecuteW(nullptr, L"open", paths.local.c_str(),
        folder ? args.c_str() : nullptr, nullptr, SW_SHOWNORMAL);
    if (reinterpret_cast<INT_PTR>(result) > 32) {
        launch.until = GetTickCount64() + 15000;
        if (!where.empty() && !target.duplicate)
            Remember(pickedFolders, where);
    }
    else
        Wh_Log(L"launch failed");
}

std::atomic<HWND> browseDialog{nullptr};
struct PopupWatch {
    HWND owner = nullptr;
    UINT_PTR timer = 0;
    bool down = false;
}

watch;
bool MousePressed() {
    return Down(VK_LBUTTON) || Down(VK_RBUTTON) || Down(VK_MBUTTON);
}

// Only active during the Shell picker modal loop.
void CALLBACK WatchPopup(HWND, UINT, UINT_PTR id, DWORD) {
    if (id != watch.timer || !watch.owner)
        return;
    HWND dlg = browseDialog.load();
    if (dlg && (GetWindowThreadProcessId(dlg, nullptr) !=
        GetCurrentThreadId() || GetWindow(dlg, GW_OWNER) != watch.owner)) {
        browseDialog.store(nullptr);
        dlg = nullptr;
    }
    if (!dlg) {
        HWND candidate = GetActiveWindow();
        if (candidate && candidate != watch.owner &&
            GetWindow(candidate, GW_OWNER) == watch.owner) {
            dlg = candidate;
            browseDialog.store(dlg);
        }
    }
    bool down = MousePressed(), pressed = down && !watch.down;
    watch.down = down;
    if (WaitForSingleObject(stopEvent, 0) != WAIT_TIMEOUT) {
        if (dlg)
            PostMessageW(dlg, WM_CLOSE, 0, 0);
        return;
    }
    POINT pt{};
    if (!pressed || !GetCursorPos(&pt))
        return;
    HWND hit = WindowFromPoint(pt);
    if (!hit || hit == watch.owner)
        return;
    if (GetWindowThreadProcessId(hit, nullptr) == GetCurrentThreadId())
        return;
    if (dlg && IsWindow(dlg) && GetAncestor(hit, GA_ROOTOWNER) != watch.owner) {
        PostMessageW(dlg, WM_CLOSE, 0, 0);
    }
}

void StartWatch(HWND bar) {
    ReleaseStripLayer();
    menuOwner.store(bar);
    watch = {bar, 0, MousePressed()};
    watch.timer = SetTimer(nullptr, 0, 16, WatchPopup);
}

void StopWatch() {
    if (watch.timer)
        KillTimer(nullptr, watch.timer);
    watch = PopupWatch{};
    browseDialog.store(nullptr);
    menuOwner.store(nullptr);
}

void OpenPath(HWND bar, const AddTarget& target, PCWSTR selectedPath) {
    launch = Launch{};
    Launch pending;
    pending.target = target;
    auto requestedApp = target.reopen.id ? target.reopen.app.c_str() :
        target.anchor.initial.app.c_str();
    pending.word = (target.duplicate || target.reopen.id) &&
        !_wcsicmp(requestedApp, L"WINWORD.EXE");
    pending.custom = true;
    const ExecutablePaths paths(selectedPath);
    if (MozillaApp(paths.image.c_str()))
        pending.browser = paths.image;
    else
        pending.duplicateImage = paths.image;
    if (!EnumWindows(RememberWindows, reinterpret_cast<LPARAM>(&pending)))
        return;
    SHELLEXECUTEINFOW open{};
    open.cbSize = sizeof(open);
    open.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC;
    open.hwnd = bar;
    open.lpVerb = L"open";
    open.lpFile = paths.local.c_str();
    if (!pending.browser.empty())
        open.lpParameters = L"--new-window about:newtab";
    if ((target.duplicate || target.reopen.id) && pending.browser.empty()) {
        auto app = requestedApp;
        if (!_wcsicmp(app, L"Code.exe") || !_wcsicmp(app, L"VSCodium.exe") ||
            !_wcsicmp(app, L"chrome.exe") || !_wcsicmp(app, L"msedge.exe") ||
            !_wcsicmp(app, L"brave.exe"))
            open.lpParameters = L"--new-window";
        else if (!_wcsicmp(app, L"WindowsTerminal.exe"))
            open.lpParameters = L"-w new";
        else if (!_wcsicmp(app, L"WINWORD.EXE")) {
            // Use Word's normal Start screen path. /n skips normal startup.
            pending.officeHome = true;
            open.lpParameters = nullptr;
        } else if (!_wcsicmp(app, L"EXCEL.EXE")) {
            pending.officeHome = true;
            open.lpParameters = L"/x";
        }
    }
    open.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&open)) {
        Wh_Log(L"open canceled or failed");
        return;
    }
    if (open.hProcess) {
        pending.launchedPid = GetProcessId(open.hProcess);
        CloseHandle(open.hProcess);
    }
    if (pending.officeHome) {
        Wh_Log(L"Office launch app=%ls args=%ls sourcePid=%lu newPid=%lu",
            target.anchor.initial.app.c_str(), open.lpParameters ?
            open.lpParameters : L"(none)", target.anchor.initial.pid,
            pending.launchedPid);
        if (!pending.word && (!pending.launchedPid ||
            pending.launchedPid == target.anchor.initial.pid))
            return;
    }
    pending.until = GetTickCount64() + 15000;
    launch = std::move(pending);
}

bool IsAppPath(const std::wstring& path) {
    return path.size() > 4 && !_wcsicmp(path.c_str() +
        path.size() - 4, L".exe");
}

void Browse(HWND bar, const AddTarget& target, bool folder) {
    launch = Launch{};
    IFileOpenDialog* dialog = nullptr;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr,
        CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog))))
        return;
    // Separate persisted navigation locations for apps and folders.
    const GUID client = {0x715ba1cf, 0xae91, 0x4535, {0x92, 0x7d, 0x88, 0x8c,
        0x66, 0x14, 0xa0, static_cast<BYTE>(folder ? 1 : 2)}};
    dialog->SetClientGuid(client);
    FILEOPENDIALOGOPTIONS flags{};
    HRESULT hr = dialog->GetOptions(&flags);
    if (SUCCEEDED(hr))
        hr = dialog->SetOptions(flags | FOS_FORCEFILESYSTEM |
            FOS_PATHMUSTEXIST | FOS_NOCHANGEDIR | FOS_DONTADDTORECENT |
            (folder ? FOS_PICKFOLDERS : FOS_FILEMUSTEXIST));
    if (folder) {
        dialog->SetTitle(L"Add a folder to this group");
        dialog->SetOkButtonLabel(L"Add folder");
    } else {
        dialog->SetTitle(L"Choose an application");
        dialog->SetOkButtonLabel(L"Open app");
        const COMDLG_FILTERSPEC filter[] = {{L"Applications and shortcuts",
            L"*.exe;*.lnk"}};
        if (SUCCEEDED(hr))
            hr = dialog->SetFileTypes(1, filter);
        IShellItem* programs = nullptr;
        wchar_t dir[MAX_PATH]{};
        if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_COMMON_PROGRAMS, nullptr,
            0, dir)) && SUCCEEDED(SHCreateItemFromParsingName(dir, nullptr,
            IID_PPV_ARGS(&programs)))) {
            dialog->SetDefaultFolder(programs);
            programs->Release();
        }
    }
    std::wstring path;
    if (SUCCEEDED(hr) && WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT) {
        StartWatch(bar);
        if (watch.timer)
            hr = dialog->Show(bar);
        else {
            hr = E_FAIL;
            Wh_Log(L"file dialog watchdog unavailable");
        }
        StopWatch();
        IShellItem* item = nullptr;
        if (SUCCEEDED(hr) && SUCCEEDED(dialog->GetResult(&item))) {
            PWSTR value = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &value))) {
                path = value;
                CoTaskMemFree(value);
            }
            item->Release();
        }
    }
    dialog->Release();
    Info a;
    if (path.empty() || WaitForSingleObject(stopEvent, 0) != WAIT_TIMEOUT ||
        !Destination(target, a))
        return;
    if (folder)
        NewWindow(target, true, path);
    else if (IsAppPath(path))
        OpenPath(bar, target, path.c_str());
    else
        Wh_Log(L"selected item did not resolve to an executable");
}

struct NewExplorer {
    HWND h = nullptr;
    DWORD pid = 0, tid = 0;
    ULONGLONG until = 0;
    bool restoring = false;
    ULONGLONG focused = 0;
};
NewExplorer fresh[48];
bool seedTimer = false;
bool ExplorerFolder(const Info& x) {
    return x.cls == L"CabinetWClass" && !_wcsicmp(x.app.c_str(),
        L"explorer.exe");
}

enum class AutoMode {
    None, Exclude, SameApp, Named, Recent, Explorer
};
struct AutoRule {
    std::vector<std::wstring> apps;
    std::wstring title, cls, name;
    AutoMode mode = AutoMode::None;
};
std::vector<AutoRule> rules;
std::wstring RuleTrim(const std::wstring& text) {
    auto a = text.find_first_not_of(L" \t\r\n");
    if (a == std::wstring::npos)
        return {};
    return text.substr(a, text.find_last_not_of(L" \t\r\n") - a + 1);
}

std::wstring RuleFold(std::wstring text) {
    if (!text.empty())
        CharLowerBuffW(&text[0], (DWORD) text.size());
    return text;
}

std::wstring RuleSetting(int index, PCWSTR field) {
    auto path = L"GroupingRules[" + std::to_wstring(index) + L"]." + field;
    auto raw = Wh_GetStringSetting(path.c_str());
    if (!raw)
        return {};
    auto value = RuleTrim(raw);
    Wh_FreeStringSetting(raw);
    return value;
}

void LoadRules() {
    rules.clear();
    if (!opt.autoRules)
        return;
    for (int i = 0; i < 128; ++i) {
        auto action = RuleSetting(i, L"Action");
        if (action.empty())
            break;
        AutoRule r;
        auto list = RuleFold(RuleSetting(i, L"Apps"));
        size_t start = 0;
        while (start < list.size()) {
            auto end = list.find_first_of(L",;", start);
            auto app = RuleTrim(list.substr(start, end - start));
            if (!app.empty())
                r.apps.push_back(app);
            if (end == std::wstring::npos)
                break;
            start = end + 1;
        }
        if (r.apps.empty())
            continue;
        r.title = RuleFold(RuleSetting(i, L"Title"));
        r.cls = RuleFold(RuleSetting(i, L"WindowClass"));
        r.name = RuleSetting(i, L"GroupName");
        r.mode = action == L"same" ? AutoMode::SameApp :
               action == L"recent" ? AutoMode::Recent :
               action == L"named" && !r.name.empty() ? AutoMode::Named :
                   AutoMode::Exclude;
        rules.push_back(std::move(r));
    }
}

struct AutoPlan {
    AutoMode mode = AutoMode::None;
    std::wstring name;
};
AutoPlan DecideRule(const Info& x, const std::wstring& title) {
    if (x.taskManager || x.app.empty() || x.app == L"?" ||
        x.integrity >= SECURITY_MANDATORY_HIGH_RID)
        return {AutoMode::Exclude, {}};
    auto app = RuleFold(x.app);
    if (opt.autoRules) {
        for (const auto& r : rules) {
            bool applies = false;
            for (const auto& entry : r.apps)
                if (entry == L"*" || entry == app) {
                    applies = true;
                    break;
                }
            if (!applies || (!r.cls.empty() && r.cls != RuleFold(x.cls)) ||
                (!r.title.empty() && RuleFold(title).find(r.title) ==
                std::wstring::npos))
                    continue;
            return {r.mode, r.name};
        }
    }
    if (opt.autoExplorer && ExplorerFolder(x))
        return {AutoMode::Explorer, {}};
    if (opt.autoRules && opt.sameApp)
        return {AutoMode::SameApp, {}};
    return {};
}

AutoPlan PlanFor(HWND h, const Info& x) {
    wchar_t text[1024]{};
    if (opt.autoRules && !rules.empty())
        GetWindowTextW(h, text, 1024);
    return DecideRule(x, text);
}

bool AnchorMatches(const AutoPlan& p, const Info& x, const Group& g,
    const Tab& t) {
    if (t.closed)
        return false;
    switch (p.mode) {
        case AutoMode::SameApp: return !_wcsicmp(t.member.initial.app.c_str(),
            x.app.c_str());
        case AutoMode::Explorer: return ExplorerFolder(t.member.initial);
        case AutoMode::Named: return !_wcsicmp(p.name.c_str(), g.name.c_str());
        case AutoMode::Recent: return true;
        default: return false;
    }
}

bool PairMatches(const AutoPlan& p, const Info& x, const AutoPlan& other,
    const Info& y) {
    if (p.mode != other.mode)
        return false;
    if (p.mode == AutoMode::SameApp)
        return !_wcsicmp(x.app.c_str(), y.app.c_str());
    return p.mode == AutoMode::Named && !_wcsicmp(p.name.c_str(),
        other.name.c_str());
}

std::vector<Member> manualWindows;
void ForgetManual(HWND h) {
    auto it = std::find_if(manualWindows.begin(), manualWindows.end(),
        [h](const Member& m) {
                             return m.h == h;
                         });
    if (it != manualWindows.end())
        manualWindows.erase(it);
}

void KeepSeparate(HWND h, const Info& x) {
    if (!h)
        return;
    ForgetManual(h);
    manualWindows.push_back({h, x});
}

bool IsManual(HWND h, const Info& x) {
    for (auto it = manualWindows.begin(); it != manualWindows.end(); ++it) {
        if (it->h != h)
            continue;
        if (SameIdentity(it->initial, x))
            return true;
        manualWindows.erase(it);
        break;
    }
    return false;
}

struct PairProbe {
    HWND h;
    const Info& info;
    const AutoPlan& plan;
    Member seed;
};
BOOL CALLBACK FindSeed(HWND h, LPARAM data) {
    auto& p = *reinterpret_cast<PairProbe*>(data);
    if (h == p.h || FindGroup(h) || !IsWindowVisible(h) ||
        IsIconic(h) || IsZoomed(h) || GetWindow(h, GW_OWNER) ||
        !(GetWindowLongPtrW(h, GWL_STYLE) & WS_THICKFRAME))
            return TRUE;
    Info y;
    if (!Usable(h, y) || IsManual(h, y) || !Compatible(h, y, p.h, p.info) ||
        !PairMatches(p.plan, p.info, PlanFor(h, y), y))
        return TRUE;
    p.seed = {h, y};
    return FALSE;
}

bool CreateAutoGroup(HWND h, const Info& x, const AutoPlan& plan) {
    if (!opt.makeGroups || (plan.mode != AutoMode::Named &&
        plan.mode != AutoMode::SameApp))
        return false;
    Group* slot = nullptr;
    for (auto& g : groups)
        if (!g.count) {
            slot = &g;
            break;
        }
    if (!slot)
        return false;
    PairProbe probe{h, x, plan, {}};
    EnumWindows(FindSeed, reinterpret_cast<LPARAM>(&probe));
    auto& seed = probe.seed;
    Info a, b;
    if (!seed.h || !Current(seed, a) || !Current({h, x}, b) ||
        !Compatible(seed.h, a, h, b) || FindGroup(seed.h) || FindGroup(h) ||
        GetForegroundWindow() != h || slot->count)
            return false;
    Group next;
    next.shared = a.rect;
    next.count = 1;
    next.tabs[0].member = {seed.h, a};
    next.tabs[0].managed = a.rect;
    if (plan.mode == AutoMode::Named)
        next.name = plan.name;
    Tab& t = next.tabs[1];
    t.member = {h, b};
    t.restore = true;
    FitBorders(t, next);
    bool first = !AnyGroups();
    if (first && !SetTimer(controller, 1, 125, nullptr))
        return false;
    if (!Request(t, next.shared)) {
        if (first)
            KillTimer(controller, 1);
        return false;
    }
    next.count = 2;
    next.lastActive = GetTickCount64();
    *slot = std::move(next);
    paintLogged = false;
    Wh_Log(L"auto created group=%d app=%ls", Id(*slot), x.app.c_str());
    RefreshStrip();
    return true;
}

void ForgetExplorer(HWND h) {
    for (auto& f : fresh)
        if (f.h == h)
            f = {};
}

void CALLBACK ExplorerCreated(HWINEVENTHOOK, DWORD, HWND h, LONG obj,
    LONG child, DWORD, DWORD) {
    if ((!opt.autoExplorer && !opt.autoRules) || !h || obj != OBJID_WINDOW ||
        child || (!AnyGroups() && !(opt.autoRules && opt.makeGroups)) ||
        GetAncestor(h, GA_ROOT) != h ||
        (GetWindowLongPtrW(h, GWL_STYLE) & WS_CHILD))
            return;
    wchar_t cls[64]{};
    if (!opt.autoRules && (!GetClassNameW(h, cls, 64) ||
        wcscmp(cls, L"CabinetWClass")))
        return;
    if (GetWindowLongPtrW(h, GWL_EXSTYLE) & WS_EX_TOOLWINDOW)
        return;
    DWORD pid = 0, tid = GetWindowThreadProcessId(h, &pid);
    if (!tid || !pid)
        return;
    auto slot = &fresh[0];
    auto now = GetTickCount64();
    for (auto& f : fresh) {
        if (f.h == h) {
            if (f.pid == pid && f.tid == tid && now < f.until)
                return;
            slot = &f;
            break;
        }
        if (f.until < slot->until)
            slot = &f;
    }
    *slot = {h, pid, tid, now + (opt.autoRules ? 6000 : 4000), false, 0};
    if (!AnyGroups() && !seedTimer)
        seedTimer = SetTimer(controller, 6, 125, nullptr) != 0;
}

// Resolve an individual Explorer tab through its shell browser. Matching
// only the outer HWND would navigate an arbitrary pre-existing tab.
using FolderId = std::shared_ptr<ITEMIDLIST>;
template <class T> struct ShellRef {
    T* p = nullptr;
    ~ShellRef() {
        if (p)
            p->Release();
    }
    ShellRef() = default;
    ShellRef(const ShellRef&) = delete;
    ShellRef& operator= (const ShellRef&) = delete;
};
// Launch the installed Notepad via the desktop shell, like a manual launch.
// Keep the existing integrity and window identity checks on admission.
HRESULT ShellExecuteFromDesktop(PCWSTR path) {
    ShellRef<IShellWindows> list;
    HRESULT hr = CoCreateInstance(CLSID_ShellWindows, nullptr,
        CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(&list.p));
    if (FAILED(hr))
        return hr;
    VARIANT loc{}, empty{}, show{};
    loc.vt = VT_I4;
    loc.lVal = CSIDL_DESKTOP;
    show.vt = VT_I4;
    show.lVal = SW_SHOWNORMAL;
    long id = 0;
    ShellRef<IDispatch> desktop, dispatch, app;
    ShellRef<IServiceProvider> provider;
    ShellRef<IShellBrowser> browser;
    ShellRef<IShellView> view;
    ShellRef<IShellFolderViewDual> folder;
    ShellRef<IShellDispatch2> shell;
    hr = list.p->FindWindowSW(&loc, &empty, SWC_DESKTOP, &id,
        SWFO_NEEDDISPATCH, &desktop.p);
    if (hr != S_OK || !desktop.p)
        return E_FAIL;
    if (FAILED(hr = desktop.p->QueryInterface(IID_PPV_ARGS(&provider.p))) ||
        FAILED(hr = provider.p->QueryService(SID_STopLevelBrowser,
        IID_PPV_ARGS(&browser.p))) || FAILED(hr =
        browser.p->QueryActiveShellView(&view.p)) || !view.p || FAILED(hr =
        view.p->GetItemObject(SVGIO_BACKGROUND, IID_PPV_ARGS(&dispatch.p))) ||
        FAILED(hr = dispatch.p->QueryInterface(IID_PPV_ARGS(&folder.p))) ||
        FAILED(hr = folder.p->get_Application(&app.p)) || !app.p ||
        FAILED(hr = app.p->QueryInterface(IID_PPV_ARGS(&shell.p))))
            return FAILED(hr) ? hr : E_FAIL;
    BSTR exe = SysAllocString(path);
    if (!exe)
        return E_OUTOFMEMORY;
    hr = shell.p->ShellExecute(exe, empty, empty, empty, show);
    SysFreeString(exe);
    return hr;
}

std::vector<HWND> ShellTabs(HWND frame) {
    std::vector<HWND> all;
    if (!frame)
        return all;
    HWND child = nullptr;
    while ((child = FindWindowExW(frame, child, L"ShellTabWindowClass",
        nullptr))) {
        if (all.size() >= 256)
            return {};
        all.push_back(child);
    }
    return all;
}

// Enumerate once per lookup, including inactive Explorer views.
template <class Visitor> bool VisitShellTabs(Visitor visit) {
    ShellRef<IShellWindows> list;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr,
        CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(&list.p))))
        return false;
    long count = 0;
    if (FAILED(list.p->get_Count(&count)))
        return false;
    for (long i = 0; i < count; ++i) {
        VARIANT index{};
        index.vt = VT_I4;
        index.lVal = i;
        ShellRef<IDispatch> item;
        ShellRef<IServiceProvider> provider;
        ShellRef<IShellBrowser> browser;
        HWND tab = nullptr;
        if (FAILED(list.p->Item(index, &item.p)) || !item.p ||
            FAILED(item.p->QueryInterface(IID_PPV_ARGS(&provider.p))) ||
            FAILED(provider.p->QueryService(SID_STopLevelBrowser,
            IID_PPV_ARGS(&browser.p))) ||
            FAILED(browser.p->GetWindow(&tab)) || !tab)
            continue;
        if (visit(tab, browser.p))
            return true;
    }
    return false;
}

bool ReadShellFolder(IShellBrowser* shell, FolderId& folder) {
    ShellRef<IShellView> view;
    ShellRef<IFolderView> fv;
    ShellRef<IPersistFolder2> pf;
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(shell->QueryActiveShellView(&view.p)) || !view.p ||
        FAILED(view.p->QueryInterface(IID_PPV_ARGS(&fv.p))) ||
        FAILED(fv.p->GetFolder(IID_PPV_ARGS(&pf.p))) ||
        FAILED(pf.p->GetCurFolder(&pidl)) || !pidl)
        return false;
    folder = FolderId(pidl, [](ITEMIDLIST* p) {
        CoTaskMemFree(p);
    });
    return true;
}

bool ReadOrNavigate(HWND frame, HWND child, FolderId& folder, bool navigate) {
    if (!frame || !child || GetParent(child) != frame)
        return false;
    return VisitShellTabs([&](HWND tab, IShellBrowser* shell) {
        if (tab != child || GetParent(tab) != frame)
            return false;
        if (navigate)
            return folder && IsWindowVisible(tab) &&
                SUCCEEDED(shell->BrowseObject(folder.get(),
                SBSP_ABSOLUTE | SBSP_SAMEBROWSER));
        return ReadShellFolder(shell, folder);
    });
}

bool SameFolder(const FolderId& a, const FolderId& b) {
    return a && b && ILIsEqual(a.get(), b.get());
}

bool RequestNativeTab(HWND h) {
    // Windows 11 Explorer's New Tab command, sent only to its active view.
    return PostMessageW(h, WM_COMMAND, 0xA21B, 0) != FALSE;
}

struct ExplorerView {
    HWND frame = nullptr, tab = nullptr;
    FolderId location{};
};
void ReadExplorerViews(std::vector<ExplorerView>& views) {
    VisitShellTabs([&](HWND tab, IShellBrowser* shell) {
        for (auto& v : views)
            if (v.tab == tab && v.frame == GetParent(tab)) {
                ReadShellFolder(shell, v.location);
                break;
            }
        return false;
    });
}

// Explorer's position command is undocumented. Child order is not visual
// order, so a command is never proof that the right view was selected.
bool SelectExplorerIndex(HWND frame, size_t index) {
    return PostMessageW(frame, WM_COMMAND, 0xA221,
        static_cast<LPARAM>(index + 1)) != FALSE;
}

struct FolderTransfer {
    Member source;
    AddTarget target;
    HWND original = nullptr, created = nullptr;
    std::vector<HWND> before;
    FolderId folder{};
    ULONGLONG until = 0, stable = 0;
    bool requested = false, navigating = false;
    HWND match = nullptr;
    size_t nextIndex = 0;
    ULONGLONG nextTry = 0;
    unsigned scans = 0;
};
FolderTransfer transferFolder;
bool checkingTransfer = false;

// A nested destroy event can invalidate a transfer while Shell still uses its PIDL.
void CancelTransfer() {
    if (checkingTransfer)
        transferFolder.until = 0;
    else
        transferFolder = FolderTransfer{};
}

void CancelPendingFor(const Group& g) {
    if (launch.target.count && g.Index(launch.target.anchor.h) >= 0)
        launch = Launch{};
    if (transferFolder.source.h && g.Index(transferFolder.target.anchor.h) >= 0)
        CancelTransfer();
}

void StopGroupJobs() {
    // Timer 9 independently services a reopen from an ungrouped survivor.
    if (launch.target.count || !launch.target.reopen.id)
        launch = Launch{};
    if (transferFolder.source.h)
        CancelTransfer();
}

void InvalidateTransfer(HWND h) {
    auto& j = transferFolder;
    if (j.source.h && h && (h == j.source.h || h == j.target.anchor.h ||
        h == j.original || h == j.created || h == j.match))
        CancelTransfer();
}

bool StartNative(const AddTarget& dest, HWND h, const Info& x) {
    if (!opt.nativeExplorer || transferFolder.source.h || !ExplorerFolder(x))
        return false;
    auto g = FindGroup(dest.anchor.h);
    if (!g || g->locked || g->sleeping)
        return false;
    for (int n = -1; n < g->count; ++n) {
        int i = n < 0 ? g->Index(g->lead) : n;
        if (i < 0)
            continue;
        auto& t = g->tabs[i];
        Info a;
        if (!ExplorerFolder(t.member.initial) || !Live(t, a) || a.minimized ||
            !Compatible(t.member.h, a, h, x) || ShellTabs(t.member.h).empty())
                continue;
        auto& j = transferFolder;
        j.source = {h, x};
        j.target = Snapshot(*g, t.member.h);
        j.until = GetTickCount64() + 6500;
        Wh_Log(L"native Explorer pending group=%d", Id(*g));
        return true;
    }
    return false;
}

// Windows can foreground a grouped frame directly without creating a source
// window. Only examine a single desktop item on that foreground transition.
bool DesktopHost(HWND h) {
    if (!h)
        return false;
    if (h == GetShellWindow())
        return true;
    wchar_t cls[48]{};
    return GetClassNameW(h, cls, 48) && (!wcscmp(cls, L"WorkerW") ||
        !wcscmp(cls, L"Progman"));
}

std::wstring ShellPath(const FolderId& folder) {
    PWSTR raw = nullptr;
    if (!folder || FAILED(SHGetNameFromIDList(folder.get(),
        SIGDN_FILESYSPATH, &raw)) || !raw)
        return {};
    std::wstring path(raw);
    CoTaskMemFree(raw);
    return path;
}

bool SameExplorerLocation(const FolderId& a, const FolderId& b) {
    if (SameFolder(a, b))
        return true;
    if (!a || !b)
        return false;
    // The desktop namespace and a drive-rooted view can have different PIDLs.
    auto path = ShellPath(a);
    return !path.empty() && path == ShellPath(b);
}

FolderId DesktopItemAt(POINT press) {
    ShellRef<IShellWindows> list;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr,
        CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(&list.p))))
        return {};
    VARIANT loc{}, empty{};
    loc.vt = VT_I4;
    loc.lVal = CSIDL_DESKTOP;
    long id = 0;
    ShellRef<IDispatch> desktop;
    ShellRef<IServiceProvider> provider;
    ShellRef<IShellBrowser> browser;
    ShellRef<IShellView> view;
    ShellRef<IFolderView> folder;
    HWND host = nullptr;
    if (list.p->FindWindowSW(&loc, &empty, SWC_DESKTOP, &id,
        SWFO_NEEDDISPATCH, &desktop.p) != S_OK || !desktop.p ||
        FAILED(desktop.p->QueryInterface(IID_PPV_ARGS(&provider.p))) ||
        FAILED(provider.p->QueryService(SID_STopLevelBrowser,
        IID_PPV_ARGS(&browser.p))) ||
        FAILED(browser.p->QueryActiveShellView(&view.p)) ||
        !view.p || FAILED(view.p->GetWindow(&host)) || !host ||
        FAILED(view.p->QueryInterface(IID_PPV_ARGS(&folder.p))))
        return {};
    int count = 0;
    if (FAILED(folder.p->ItemCount(SVGIO_SELECTION, &count)) || count != 1)
        return {};
    ShellRef<IEnumIDList> selection;
    if (FAILED(folder.p->Items(SVGIO_SELECTION, IID_PPV_ARGS(&selection.p))) ||
        !selection.p)
        return {};
    PITEMID_CHILD child = nullptr;
    if (selection.p->Next(1, &child, nullptr) != S_OK || !child)
        return {};
    POINT pos{}, spacing{};
    auto hr = folder.p->GetItemPosition(child, &pos);
    auto step = folder.p->GetSpacing(&spacing);
    // A child of the shell desktop is already relative to the namespace root.
    auto copy = reinterpret_cast<PIDLIST_ABSOLUTE>(child);
    FolderId result(copy, [](ITEMIDLIST* p) {
        CoTaskMemFree(p);
    });
    if (!result || FAILED(hr) || FAILED(step) || spacing.x <= 0 ||
        spacing.y <= 0)
        return {};
    HWND icons = FindWindowExW(host, nullptr, L"SysListView32", nullptr);
    if (!ClientToScreen(icons ? icons : host, &pos))
        return {};
    if (press.x < pos.x - spacing.x / 2 || press.x > pos.x + spacing.x ||
        press.y < pos.y - spacing.y / 3 || press.y > pos.y + spacing.y)
           return {};
    auto path = ShellPath(result);
    if (path.size() >= 4 && !_wcsicmp(path.c_str() + path.size() - 4,
        L".lnk")) {
        if (!LocalPath(path))
            return {};
        ShellRef<IShellLinkW> link;
        ShellRef<IPersistFile> file;
        PIDLIST_ABSOLUTE target = nullptr;
        if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr,
            CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&link.p))) ||
            FAILED(link.p->QueryInterface(IID_PPV_ARGS(&file.p))) ||
            FAILED(file.p->Load(path.c_str(), STGM_READ)) ||
            link.p->GetIDList(&target) != S_OK || !target)
            return {};
        result = FolderId(target, [](ITEMIDLIST* p) {
            CoTaskMemFree(p);
        });
    }
    return result;
}

// A visible shell child alone does not establish which view owns focus.
// Use the focused descendant when available. With focus in the frame's
// chrome, use the frontmost visible shell child as a fallback.
HWND SelectedExplorerView(HWND frame, const std::vector<HWND>& tabs) {
    GUITHREADINFO ui{};
    ui.cbSize = sizeof(ui);
    if (GetForegroundWindow() == frame && GetGUIThreadInfo(0, &ui) &&
        ui.hwndFocus) {
        for (HWND tab : tabs)
            if ((ui.hwndFocus == tab || IsChild(tab, ui.hwndFocus)) &&
                IsWindowVisible(tab))
                return tab;
    }
    for (HWND tab : tabs)
        if (IsWindowVisible(tab))
            return tab;
    return nullptr;
}

struct DesktopJump {
    Member frame{};
    POINT press{};
    ULONGLONG until = 0, next = 0;
    FolderId wanted{};
    HWND match = nullptr;
    std::vector<HWND> tabs;
    size_t index = 0;
    unsigned scans = 0;
    ULONGLONG confirmAfter = 0;
    bool retriedFocus = false;
};
DesktopJump desktopJump;
void ObserveDesktopReturn(HWND h) {
    static bool desktop = false;
    bool fromDesktop = desktop;
    desktop = DesktopHost(h);
    if (desktopJump.frame.h && h != desktopJump.frame.h &&
        h == GetForegroundWindow()) {
        Wh_Log(L"desktop cancelled, foreground changed");
        desktopJump = {};
    }
    if (!fromDesktop || desktop || !opt.autoExplorer || !opt.nativeExplorer ||
        transferFolder.source.h || launch.until || !h)
        return;
    auto g = FindGroup(h);
    if (!g || g->locked || g->sleeping)
        return;
    int k = g->Index(h);
    POINT cursor{};
    if (k < 0 || !ExplorerFolder(g->tabs[k].member.initial) ||
        !GetCursorPos(&cursor))
        return;
    DesktopJump request{};
    request.frame = g->tabs[k].member;
    request.press = cursor;
    request.until = GetTickCount64() + 6000;
    desktopJump = std::move(request);
    Wh_Log(L"desktop returned to existing Explorer frame");
}

void CheckDesktopReturn() {
    static bool busy = false;
    if (busy || !desktopJump.frame.h)
        return;
    busy = true;
    struct Reset {
        bool& flag;
        ~Reset() {
            flag = false;
        }
    }
    reset{busy};
    // Shell APIs pump messages. Work on a private copy and never overwrite a
    // newer intent that arrived during a COM call.
    auto j = std::move(desktopJump);
    desktopJump = {};
    HWND h = j.frame.h;
    auto valid = [&]() {
        auto g = FindGroup(h);
        Info a;
        return !desktopJump.frame.h && opt.autoExplorer && opt.nativeExplorer &&
            !transferFolder.source.h && !launch.until && !panel.h &&
            !drag.item.h && !nativeMove && !menuOwner.load() &&
            GetTickCount64() < j.until && GetForegroundWindow() == h &&
            g && !g->locked && !g->sleeping && g->Index(h) >= 0 &&
            Live(g->tabs[g->Index(h)], a) && !a.minimized &&
            SameIdentity(j.frame.initial, a) && ExplorerFolder(a) &&
            PlanFor(h, a).mode != AutoMode::Exclude;
    };
    auto retry = [&]() {
        if (valid())
            desktopJump = std::move(j);
        else
            Wh_Log(L"desktop cancelled during lookup");
    };
    if (!valid()) {
        Wh_Log(L"desktop cancelled fg=%p expected=%p move=%d transfer=%d expired=%d",
            (void*) GetForegroundWindow(), (void*) h,
            int(nativeMove != nullptr), int(transferFolder.source.h != nullptr),
            int(GetTickCount64() >= j.until));
        return;
    }
    auto now = GetTickCount64();
    if (now < j.next) {
        retry();
        return;
    }
    if (!j.wanted) {
        j.wanted = DesktopItemAt(j.press);
        if (!j.wanted) {
            Wh_Log(L"desktop no single item at activation point");
            return;
        }
    }
    auto tabs = ShellTabs(h);
    if (!j.match) {
        std::vector<ExplorerView> views;
        for (auto tab : tabs)
            views.push_back({h, tab, {}});
        if (tabs.size() > 1)
            ReadExplorerViews(views);
        HWND selected = SelectedExplorerView(h, tabs);
        unsigned resolved = 0;
        for (auto& v : views) {
            if (v.location)
                ++resolved;
            if (SameExplorerLocation(j.wanted, v.location) &&
                (!j.match || selected == v.tab))
                j.match = v.tab;
        }
        Wh_Log(L"desktop views=%u resolved=%u target=%p selected=%p",
            unsigned(tabs.size()), resolved, (void*) j.match, (void*) selected);
        if (!j.match) {
            if (++j.scans < 3) {
                j.next = now + 200;
                retry();
            }
            else
                Wh_Log(L"desktop no matching native tab");
            return;
        }
        j.tabs = tabs;
    }
    tabs = ShellTabs(h);
    if (!valid() || tabs.size() != j.tabs.size() ||
        !std::is_permutation(tabs.begin(), tabs.end(), j.tabs.begin())) {
        Wh_Log(L"desktop frame or tab set changed");
        return;
    }
    HWND selected = SelectedExplorerView(h, tabs);
    if (selected == j.match) {
        // Explorer can restore the previously selected view after activation.
        if (!j.confirmAfter) {
            j.confirmAfter = GetTickCount64() + 300;
            j.next = j.confirmAfter;
            retry();
            return;
        }
        FolderId current{};
        if (ReadOrNavigate(h, j.match, current, false) &&
            SameExplorerLocation(j.wanted, current) && valid() &&
            SelectedExplorerView(h, ShellTabs(h)) == j.match)
            Wh_Log(L"desktop verified existing Explorer tab %p",
                (void*) j.match);
        else
            Wh_Log(L"desktop final folder or focus verification failed");
        return;
    }
    if (j.confirmAfter) {
        Wh_Log(L"desktop selection reverted");
        if (j.retriedFocus)
            return;
        j.retriedFocus = true;
        j.confirmAfter = 0;
        if (j.index)
            --j.index;
    }
    if (!selected) {
        j.next = now + 100;
        retry();
        return;
    }
    if (j.index >= tabs.size()) {
        Wh_Log(L"desktop selection exhausted");
        return;
    }
    if (!SelectExplorerIndex(h, j.index++)) {
        Wh_Log(L"desktop selection denied");
        return;
    }
    Wh_Log(L"desktop requested slot=%u selected=%p", unsigned(j.index),
        (void*) selected);
    j.next = GetTickCount64() + 100;
    retry();
}

void CheckNative() {
    // Shell COM calls can dispatch messages on this STA.
    if (checkingTransfer || !transferFolder.source.h)
        return;
    checkingTransfer = true;
    struct Reset {
        ~Reset() {
            checkingTransfer = false;
            if (!transferFolder.until)
                transferFolder = FolderTransfer{};
        }
    } reset;
    auto& j = transferFolder;
    HWND src = j.source.h, dst = j.target.anchor.h;
    auto cancel = [&](PCWSTR why) {
        Wh_Log(L"native Explorer kept source reason=%ls", why);
        j = FolderTransfer{};
    };
    auto valid = [&]() {
        Info a, b;
        HWND fg = GetForegroundWindow();
        return GetTickCount64() < j.until && opt.nativeExplorer &&
            !FindGroup(src) && (fg == src || fg == dst) && Destination(j.target,
            a) && Inspect(src, b) && SameIdentity(j.source.initial, b) &&
            b.known && !b.blocked && !b.minimized && !b.cloak && !b.owner &&
            Compatible(dst, a, src, b) && !IsHungAppWindow(src) &&
            !IsHungAppWindow(dst);
    };
    auto now = GetTickCount64();
    if (now >= j.until) {
        cancel(j.match ? L"existing tab selection timeout" : !j.requested ?
            L"source folder timeout" : !j.created ? L"new tab timeout" :
            j.navigating ? L"navigation timeout" : L"new view timeout");
        return;
    }
    if (!valid() || panel.h || drag.item.h || nativeMove) {
        cancel(L"changed window");
        return;
    }
    auto from = ShellTabs(src);
    if (from.empty() && !j.original)
        return;
    if (from.size() != 1 || (j.original && j.original != from[0])) {
        cancel(L"source tabs");
        return;
    }
    j.original = from[0];
    FolderId current;
    if (!ReadOrNavigate(src, j.original, current, false))
        return;
    if (!j.folder) {
        j.folder = current;
        j.stable = now;
        return;
    }
    if (!SameFolder(current, j.folder)) {
        if (j.requested) {
            cancel(L"source navigated");
            return;
        }
        j.folder = current;
        j.stable = now;
        j.scans = 0;
        return;
    }
    if (now - j.stable < 250)
        return;
    if (!j.requested) {
        // Keep only handles and snapshots across shell calls, which can reenter.
        if (now < j.nextTry)
            return;
        Info anchor;
        auto group = Destination(j.target, anchor);
        if (!group) {
            cancel(L"group changed");
            return;
        }
        std::vector<ExplorerView> views;
        std::vector<AddTarget> frames;
        std::vector<std::vector<HWND>> sets;
        for (int n = -1; n < group->count; n++) {
            int i = n < 0 ? group->Index(dst) : n;
            if (i < 0)
                continue;
            auto& member = group->tabs[i];
            HWND frame = member.member.h;
            if ((n >= 0 && frame == dst) ||
                !ExplorerFolder(member.member.initial))
                continue;
            Info info;
            if (!Live(member, info) || info.minimized ||
                !Compatible(frame, info, src, j.source.initial))
                continue;
            auto children = ShellTabs(frame);
            if (children.empty())
                continue;
            frames.push_back(Snapshot(*group, frame));
            sets.push_back(children);
            for (auto tab : children)
                views.push_back({frame, tab, {}});
        }
        if (views.empty())
            return;
        ReadExplorerViews(views);
        if (!valid() || ShellTabs(src) != from) {
            cancel(L"changed during lookup");
            return;
        }
        for (size_t n = 0; n < frames.size(); ++n) {
            if (ShellTabs(frames[n].anchor.h) != sets[n]) {
                j.nextTry = now + 200;
                return;
            }
        }
        const ExplorerView* best = nullptr;
        bool incomplete = false;
        for (const auto& v : views) {
            if (!v.location) {
                incomplete = true;
                continue;
            }
            if (SameExplorerLocation(v.location, j.folder) && (!best ||
                (!IsWindowVisible(best->tab) && IsWindowVisible(v.tab))))
                   best = &v;
        }
        if (best) {
            for (size_t n = 0; n < frames.size(); ++n)
                if (frames[n].anchor.h == best->frame) {
                    j.target = frames[n];
                    dst = best->frame;
                    j.before = sets[n];
                    break;
                }
            j.match = best->tab;
            j.requested = true;
            j.nextTry = 0;
            if (!valid()) {
                cancel(L"existing tab changed");
                return;
            }
            Wh_Log(L"matching Explorer view found");
        } else if (incomplete && ++j.scans < 3) {
            j.nextTry = now + 250;
            return;
        }
    }
    auto tabs = ShellTabs(dst);
    if (j.match) {
        if (tabs.size() != j.before.size() || !std::is_permutation(tabs.begin(),
            tabs.end(), j.before.begin())) {
            cancel(L"existing tab set changed");
            return;
        }
        if (SelectedExplorerView(dst, tabs) != j.match) {
            if (now < j.nextTry)
                return;
            if (j.nextIndex >= tabs.size()) {
                cancel(L"existing tab unavailable");
                return;
            }
            if (!valid() || !SelectExplorerIndex(dst, j.nextIndex++)) {
                cancel(L"tab selection denied");
                return;
            }
            j.nextTry = now + 100;
            return;
        }
        // Never navigate an existing view. Re-read both locations before
        // asking the single-window source to close.
        FolderId opened{}, original{};
        if (!ReadOrNavigate(dst, j.match, opened, false) ||
            !ReadOrNavigate(src, j.original, original, false))
            return;
        if (!SameExplorerLocation(opened, j.folder) || !SameFolder(original,
            j.folder) || !valid() || ShellTabs(src) != from || ShellTabs(dst) !=
            tabs || SelectedExplorerView(dst, tabs) != j.match) {
            cancel(L"existing folder changed");
            return;
        }
        if (GetForegroundWindow() != dst) {
            if (now < j.nextTry)
                return;
            j.nextTry = now + 350;
            if (!SetForegroundWindow(dst))
                Wh_Log(L"existing Explorer focus pending");
            return; // confirm again on the next pass after activation
        }
        bool posted = PostMessageW(src, WM_CLOSE, 0, 0) != FALSE;
        j = FolderTransfer{};
        Wh_Log(L"reused native Explorer tab closeRequested=%d", int(posted));
        return;
    }
    if (!j.requested) {
        HWND visible = nullptr;
        for (auto tab : tabs)
            if (IsWindowVisible(tab)) {
                visible = tab;
                break;
            }
        if (!visible || !valid())
            return;
        j.before = tabs;
        if (!RequestNativeTab(visible)) {
            cancel(L"new tab denied");
            return;
        }
        j.requested = true;
        return;
    }
    if (tabs.size() <= j.before.size())
        return;
    for (auto old : j.before)
        if (std::find(tabs.begin(), tabs.end(), old) == tabs.end()) {
            cancel(L"destination changed");
            return;
        }
    HWND freshTab = nullptr;
    for (auto t : tabs)
        if (std::find(j.before.begin(), j.before.end(), t) == j.before.end()) {
            if (freshTab) {
                cancel(L"ambiguous tab");
                return;
            }
            freshTab = t;
        }
    if (!freshTab || (j.created && j.created != freshTab)) {
        cancel(L"tab changed");
        return;
    }
    j.created = freshTab;
    if (!IsWindowVisible(freshTab))
        return;
    FolderId opened;
    if (!ReadOrNavigate(dst, freshTab, opened, false))
        return;
    if (!SameFolder(opened, j.folder)) {
        if (!j.navigating && valid())
            j.navigating = ReadOrNavigate(dst, freshTab, j.folder, true);
        return;
    }
    FolderId finalSource;
    if (!ReadOrNavigate(src, j.original, finalSource, false) ||
        !SameFolder(finalSource, j.folder) || !valid() || ShellTabs(src) !=
        from || ShellTabs(dst) != tabs || !IsWindowVisible(freshTab)) {
        cancel(L"final check");
        return;
    }
    bool posted = PostMessageW(src, WM_CLOSE, 0, 0) != FALSE;
    j = FolderTransfer{};
    if (posted)
        SetForegroundWindow(dst);
    Wh_Log(L"native Explorer verified closeRequested=%d", (int) posted);
}

std::wstring CaptureFolder(HWND source) {
    std::wstring folder;
    for (auto child : ShellTabs(source)) {
        if (!IsWindowVisible(child))
            continue;
        FolderId id{};
        PWSTR path = nullptr;
        if (ReadOrNavigate(source, child, id, false) && id &&
            SUCCEEDED(SHGetNameFromIDList(id.get(), SIGDN_FILESYSPATH,
            &path)) && path) {
            if (LocalFolder(path))
                folder = path;
            CoTaskMemFree(path);
        }
        break;
    }
    return folder;
}

bool DuplicateTab(Group& g, int index) {
    if (index < 0 || index >= g.count || !CanDuplicate(g, index) ||
        launch.until || transferFolder.source.h)
        return false;
    HWND source = g.tabs[index].member.h;
    auto target = Snapshot(g, source);
    target.duplicate = true;
    Info a;
    std::wstring path, where;
    if (!Inspect(source, a, &path) || !SameIdentity(target.anchor.initial, a) ||
        !IsAppPath(path) || !LocalPath(path))
        return false;
    bool folder = ExplorerFolder(a);
    if (folder) {
        FolderId id{};
        for (auto tab : ShellTabs(source)) {
            if (!IsWindowVisible(tab))
                continue;
            if (!ReadOrNavigate(source, tab, id, false) || !id)
                return false;
            break;
        }
        if (!id)
            return false;
        PWSTR raw = nullptr;
        if (FAILED(SHGetNameFromIDList(id.get(), SIGDN_DESKTOPABSOLUTEPARSING,
            &raw)) || !raw)
            return false;
        where = raw;
        CoTaskMemFree(raw);
        if (where.empty() || where.find(L'"') != std::wstring::npos)
            return false;
    }
    Info latest;
    if (Destination(target, latest) != &g)
        return false;
    SetForegroundWindow(source);
    if (folder)
        NewWindow(target, true, where);
    else if (UseDefaultNotepad(a.app, path))
        NewWindow(target, false);
    else
        OpenPath(strip, target, path.c_str());
    Wh_Log(L"duplicate app=%ls requested=%d", a.app.c_str(),
        int(launch.until != 0));
    return true;
}

bool MatchesLaunch(const Launch&, const Info&, const std::wstring&);
bool Wanted(const Info&, const std::wstring&);
bool RestoringSpace();
void CheckExplorer() {
    if (!opt.autoExplorer && !opt.autoRules)
        return;
    HWND h = GetForegroundWindow();
    auto now = GetTickCount64();
    for (auto& f : fresh) {
        if (!f.h)
            continue;
        if (now >= f.until || FindGroup(f.h)) {
            f = {};
            continue;
        }
        if (f.h != h) {
            f.focused = 0;
            continue;
        }
        if (transferFolder.source.h == h) {
            f = {};
            return;
        }
        if (!f.focused)
            f.focused = now;
        if (opt.autoRules && now - f.focused < 500)
            return;
        if (panel.h || menuOwner.load() || nativeMove || sliding.h ||
            drag.item.h || mark.h)
            return;
        Info x;
        std::wstring image;
        if (!Inspect(h, x, (launch.until || RestoringSpace()) ? &image :
            nullptr) || x.pid != f.pid || x.tid != f.tid)
            return;
        if (RestoringSpace() && Wanted(x, image))
            return;
        // A pending explicit launch only owns matching windows.
        if (launch.until && MatchesLaunch(launch, x, image)) {
            f = {};
            return;
        }
        if (x.cls == L"Windows.UI.Core.CoreWindow" || x.cls == L"#32768" ||
            (!_wcsicmp(x.app.c_str(), L"explorer.exe") && !ExplorerFolder(x))) {
            f = {};
            return;
        }
        if (wcscmp(Classify(x), L"candidate") &&
            wcscmp(Classify(x), L"maximized"))
            return;
        if (IsHungAppWindow(h))
            return;
        if (IsManual(h, x)) {
            f = {};
            return;
        }
        auto plan = PlanFor(h, x);
        if (plan.mode == AutoMode::Exclude || plan.mode == AutoMode::None) {
            f = {};
            return;
        }
        bool existing = false;
        Group* best = nullptr;
        AddTarget target;
        for (auto& g : groups) {
            if (g.count < 2)
                continue;
            for (int j = 0; j < g.count; ++j)
                if (AnchorMatches(plan, x, g, g.tabs[j])) {
                    existing = true;
                    break;
                }
            if (g.locked || g.sleeping || g.count >= maxTabs ||
                (best && best->lastActive >= g.lastActive))
                continue;
            for (int i = 0; i < g.count; i++) {
                auto& t = g.tabs[i];
                if (!AnchorMatches(plan, x, g, t))
                    continue;
                Info a;
                auto dest = Snapshot(g, t.member.h);
                if (!Destination(dest, a) || !Compatible(t.member.h, a, h, x))
                    continue;
                best = &g;
                target = dest;
                break;
            }
        }
        if (!best) {
            f = {};
            if (!existing && opt.autoRules && !x.maximized &&
                NormalBounds(h, x))
                CreateAutoGroup(h, x, plan);
            return;
        }
        if (h != GetForegroundWindow())
            return;
        if (ExplorerFolder(x) && StartNative(target, h, x)) {
            f = {};
            return;
        }
        if (x.maximized) {
            if (!f.restoring)
                f.restoring = ShowWindowAsync(h, SW_RESTORE) != FALSE;
            return;
        }
        if (!NormalBounds(h, x))
            return;
        f = {};
        if (AddWindow(target, {h, x}))
            Wh_Log(L"auto group=%d app=%ls mode=%d", Id(*best),
                x.app.c_str(), int(plan.mode));
        return;
    }
}

bool MatchesLaunch(const Launch& job, const Info& x,
    const std::wstring& image) {
    if (!job.browser.empty())
        return x.cls == L"MozillaWindowClass" && !_wcsicmp(image.c_str(),
            job.browser.c_str());
    if (job.folder)
        return ExplorerFolder(x);
    if (!job.custom)
        return !_wcsicmp(x.app.c_str(), L"notepad.exe");
    if (job.officeHome && !job.word && (!job.launchedPid ||
        x.pid != job.launchedPid || x.pid == job.target.anchor.initial.pid))
        return false;
    return !job.duplicateImage.empty() &&
        !_wcsicmp(image.c_str(), job.duplicateImage.c_str()) &&
        (!job.target.duplicate || x.cls == job.target.anchor.initial.cls);
}

bool FreshMatch(HWND h, Info& x) {
    if (!h || FindGroup(h) || (launch.restoring && h != launch.restoring) ||
        std::find(launch.before.begin(), launch.before.end(), h) !=
        launch.before.end())
            return false;
    std::wstring image;
    if (!Inspect(h, x, &image) || !MatchesLaunch(launch, x, image))
        return false;
    if (launch.reported != h && !_wcsicmp(x.app.c_str(), L"notepad.exe")) {
        launch.reported = h;
        Wh_Log(L"Notepad hwnd=%p status=%ls reason=%ls il=%lu dpi=%u class=%ls",
            (void*) h, Classify(x), x.reason, x.integrity,
            x.dpi, x.cls.c_str());
    }
    if (!x.resizable || IsHungAppWindow(h))
        return false;
    auto state = Classify(x);
    return !wcscmp(state, L"candidate") || !wcscmp(state, L"maximized");
}

struct LaunchScan {
    HWND match = nullptr;
    bool ambiguous = false;
};
BOOL CALLBACK ScanLaunch(HWND h, LPARAM data) {
    auto& scan = *reinterpret_cast<LaunchScan*>(data);
    Info x;
    if (!IsWindowVisible(h) || !FreshMatch(h, x))
        return TRUE;
    if (scan.match) {
        scan.ambiguous = true;
        return FALSE;
    }
    scan.match = h;
    return TRUE;
}

bool RebuildPair(const AddTarget& t, const Member& fresh) {
    Info anchor;
    if (!t.reopen.id || t.count || FindGroup(t.anchor.h) ||
        !Current(t.anchor, anchor))
        return false;
    Group* slot = nullptr;
    for (auto& g : groups)
        if (!g.count) {
            slot = &g;
            break;
        }
    if (!slot)
        return false;
    bool first = !AnyGroups();
    if (first && !SetTimer(controller, 1, 125, nullptr))
        return false;
    Group seed;
    seed.shared = anchor.rect;
    seed.lead = t.anchor.h;
    seed.tabDefault = t.reopen.groupStyle;
    seed.tabs[0].style = t.reopen.survivorStyle;
    seed.tabs[0].managed = seed.shared;
    seed.tabs[0].member = {t.anchor.h, anchor};
    seed.count = 1;
    *slot = std::move(seed);
    auto dest = Snapshot(*slot, t.anchor.h);
    dest.reopen = t.reopen;
    if (AddWindow(dest, fresh))
        return true;
    *slot = Group{};
    if (first)
        KillTimer(controller, 1);
    return false;
}

void CheckLaunch() {
    if (!launch.until)
        return;
    Info a;
    bool rebuilding = launch.target.reopen.id && !launch.target.count;
    bool eligible = rebuilding ? (!FindGroup(launch.target.anchor.h) &&
        Current(launch.target.anchor, a)) :
        (launch.standalone || Destination(launch.target, a));
    if (GetTickCount64() > launch.until || !eligible) {
        Wh_Log(L"launch expired or group changed");
        launch = Launch{};
        return;
    }
    HWND fg = GetForegroundWindow(), h = fg;
    Info x;
    if (!FreshMatch(h, x)) {
        // A broker can show a frame without giving it foreground focus.
        // Never take focus from an unrelated app or guess between candidates.
        if (launch.standalone || !fg ||
            (rebuilding ? fg != launch.target.anchor.h : FindGroup(fg) !=
            FindGroup(launch.target.anchor.h)))
            return;
        LaunchScan scan;
        if (!EnumWindows(ScanLaunch, reinterpret_cast<LPARAM>(&scan)) ||
            scan.ambiguous || !scan.match)
            return;
        h = scan.match;
        x = Info{};
        if (!FreshMatch(h, x))
            return;
    }
    if (GetForegroundWindow() != fg)
        return;
    if (launch.standalone) {
        KeepSeparate(h, x);
        ForgetExplorer(h);
        launch = Launch{};
        return;
    }
    if (!Compatible(launch.target.anchor.h, a, h, x)) {
        if (launch.candidate != h) {
            Wh_Log(L"incompatible app=%ls il=%lu groupIL=%lu dpi=%u groupDpi=%u",
                x.app.c_str(), x.integrity, a.integrity, x.dpi, a.dpi);
            launch.candidate = h;
            launch.since = GetTickCount64();
        }
        return;
    }
    if (launch.folder && !launch.stripOnly && !launch.target.duplicate &&
        opt.nativeExplorer && StartNative(launch.target, h, x)) {
        ForgetExplorer(h);
        launch = Launch{};
        return;
    }
    if (x.maximized) {
        if (!launch.restoring && ShowWindowAsync(h, SW_RESTORE))
            launch.restoring = h;
        return;
    }
    if (!NormalBounds(h, x))
        return;
    if (launch.word || fg != h || !_wcsicmp(x.app.c_str(), L"notepad.exe")) {
        if (launch.candidate != h) {
            launch.candidate = h;
            launch.since = GetTickCount64();
            return;
        }
        if (GetTickCount64() - launch.since < 250)
            return;
    }
    if (rebuilding ? RebuildPair(launch.target, {h, x}) :
        AddWindow(launch.target, {h, x})) {
        if (launch.target.reopen.id) {
            UINT restored = launch.target.reopen.id;
            closedTabs.erase(std::remove_if(closedTabs.begin(),
                closedTabs.end(), [restored](auto& t) {
                    return t.id == restored;
                }), closedTabs.end());
        }
        Wh_Log(L"attached app=%ls hwnd=%p pid=%lu launcher=%lu", x.app.c_str(),
            (void*) h, x.pid, launch.launchedPid);
        ForgetExplorer(h);
        launch = Launch{};
    }
}

constexpr UINT quickFirst = 44000, reopenCmd = 44100, historyFirst = 44200;
struct ToggleOption {
    PCWSTR label;
    bool Options::* value;
    bool separate = false;
};
const ToggleOption quick[] = {
    {L"Icon-only tabs by default", &Options::iconPills},
    {L"Rounded tabs", &Options::pills},
    {L"Window titles", &Options::titles},
    {L"Application icons", &Options::icons},
    {L"Tab close buttons", &Options::close},
    {L"Add tab button (+)", &Options::plus, true},
    {L"Group close button (×)", &Options::groupX},
    {L"Reopen button", &Options::reopen},
    {L"Live tab previews", &Options::previews, true},
    {L"Switch tabs with the wheel", &Options::wheel},
    {L"Switch tabs while dragging items", &Options::dataSwitch},
    {L"Resize from strip edges", &Options::resizeStrip},
    {L"File Explorer folder icons", &Options::folderIcons, true},
    {L"Browser tab icons", &Options::browserIcons},
    {L"Site icon badges", &Options::browserBadge},
    {L"Audio indicators", &Options::audioIndicators},
    {L"Attention indicators", &Options::attentionIndicators}
};
void SettingsBranch(PopList & list) {
    auto& theme = Branch(list, L"Theme", L"\uE771");
    MenuRow(theme, 0, L"This session", L"", L"", true);
    auto check = [](bool on) {
        return on ? L"\uE73E" : L"";
    };
    MenuRow(theme, quickFirst + 60, L"Light",
        check(!opt.followWindows && opt.light));
    MenuRow(theme, quickFirst + 61, L"Dark",
        check(!opt.followWindows && !opt.light));
    MenuRow(theme, quickFirst + 62, L"Follow Windows theme",
        check(opt.followWindows));
    PopDivider(theme);
    MenuRow(theme, quickFirst + 64, L"Solid", check(!opt.mica));
    MenuRow(theme, quickFirst + 63, L"Mica tint", check(opt.mica));
    PopDivider(theme);
    std::wstring strength = L"Transparency · " +
        std::to_wstring(opt.transparency) + L"%";
    MenuRow(theme, 0, strength.c_str(), L"", L"", true);
    for (UINT n = 0; n <= 9; n++) {
        auto label = n ? std::to_wstring(n * 10) + L"%" :
            std::wstring(L"Opaque");
        MenuRow(theme, quickFirst + 40 + n, label.c_str(),
            check(opt.transparency == int(n * 10)));
    }
    auto& q = Branch(list, L"Quick settings", L"\uE713");
    MenuRow(q, 0, L"Changes apply to this session", L"", L"", true);
    UINT i = 0;
    for (const auto& item : quick) {
        if (item.separate)
            PopDivider(q);
        bool disabled = (item.value == &Options::browserBadge &&
            !opt.browserIcons) || (item.value == &Options::reopen &&
            !opt.groupX);
        MenuRow(q, quickFirst + i++, item.label, check(opt.*item.value),
            L"", disabled);
    }
    PopDivider(q);
    MenuRow(q, quickFirst + 80, L"Reset to saved settings", L"\uE72C");
    MenuRow(q, quickFirst + 81, L"Open Windhawk", L"\uE8A7");
}

void OpenWindhawkApp() {
    wchar_t file[2048]{};
    DWORD n = GetModuleFileNameW(nullptr, file, 2048);
    if (!n || n >= 2048)
        return;
    std::wstring dir(file, n);
    for (int i = 0; i < 3; i++) {
        auto sep = dir.find_last_of(L'\\');
        if (sep == std::wstring::npos || sep <= 2)
            break;
        dir.resize(sep);
        auto app = dir + L"\\windhawk.exe";
        if (GetFileAttributesW(app.c_str()) != INVALID_FILE_ATTRIBUTES) {
            HRESULT hr = ShellExecuteFromDesktop(app.c_str());
            Wh_Log(L"open Windhawk hr=0x%08lX", DWORD(hr));
            return;
        }
    }
    Wh_Log(L"Windhawk application not found");
}

void EndPeek();
void QuickAction(UINT id) {
    if (id == quickFirst + 81) {
        OpenWindhawkApp();
        return;
    }
    if (id == quickFirst + 80) {
        SetEvent(settingsEvent);
        return;
    }
    if (id >= quickFirst + 40 && id <= quickFirst + 49)
        opt.transparency = int(id - quickFirst - 40) * 10;
    else if (id >= quickFirst + 60 && id <= quickFirst + 64) {
        if (id >= quickFirst + 63) {
            opt.mica = id != quickFirst + 64;
        }
        else {
            opt.followWindows = id == quickFirst + 62;
            if (!opt.followWindows)
                opt.manualLight = id == quickFirst + 60;
            ResolveTheme();
        }
    } else {
        if (id < quickFirst || id - quickFirst >= sizeof(quick) /
            sizeof(quick[0]))
            return;
        bool& setting = opt.*quick[id - quickFirst].value;
        setting = !setting;
        if (&setting == &opt.attentionIndicators)
            Attention::configure(setting);
    }
    RefreshTint();
    EndPeek();
    ClearLabels();
    closeDown = pressed = nullptr;
    pressX = revealX = false;
    hotClose = hover = -1;
    for (auto& b : backs) {
        b.down = nullptr;
        b.nearX = b.downX = false;
        b.hot = b.over = -1;
        if (b.h)
            InvalidateRect(b.h, nullptr, FALSE);
    }
    RefreshStrip();
    for (auto& b : backs)
        if (b.h && IsWindowVisible(b.h))
            UpdateWindow(b.h);
}

bool CanReopen() {
    return !closedTabs.empty() && !launch.until && !transferFolder.source.h;
}

void HistoryBranch(PopList & m, const Group& g) {
    bool disabled = g.locked || g.count >= maxTabs || launch.until ||
        transferFolder.source.h;
    MenuRow(m, reopenCmd, L"Reopen closed tab", L"\uE7A7", L"", disabled ||
        closedTabs.empty());
    if (closedTabs.empty())
        return;
    auto& sub = Branch(m, L"Recently closed", L"\uE81C");
    m.back().disabled = disabled;
    for (auto& t : closedTabs)
        MenuRow(sub, historyFirst + t.id,
            t.alias.empty() ? t.app.c_str() : t.alias.c_str(), L"\uE8A7",
            t.folder.empty() ? t.app.c_str() : t.folder.c_str());
}

void StartReopen(HWND bar, AddTarget target, ClosedEntry saved) {
    if (!CanReopen())
        return;
    if (!target.count && !SetTimer(controller, 9, 125, nullptr))
        return;
    target.reopen = saved;
    if (saved.explorer)
        NewWindow(target, true, LocalFolder(saved.folder) ? saved.folder : L"",
            false, true);
    else if (UseDefaultNotepad(saved.app, saved.path))
        NewWindow(target, false);
    else if (LocalPath(saved.path) && IsAppPath(saved.path) &&
        ExecutableExists(saved.path))
        OpenPath(bar, target, saved.path.c_str());
}

void ReopenTab(HWND bar, Group& g, HWND anchor, UINT id = 0) {
    if (!CanReopen() || g.locked || g.count >= maxTabs)
        return;
    auto it = std::find_if(closedTabs.begin(), closedTabs.end(), [id](auto& t) {
        return !id || t.id == id;
    });
    if (it == closedTabs.end())
        return;
    auto target = Snapshot(g, anchor);
    Info a;
    if (Destination(target, a) != &g)
        return;
    StartReopen(bar, target, *it);
}

void ShowPlus(HWND bar, Group& g, HWND anchor, int left) {
    if (menuOwner.load() || panel.h || !opt.plus || g.locked ||
        g.count >= maxTabs)
        return;
    Picker p;
    p.target = Snapshot(g, anchor);
    if (!Destination(p.target, p.info))
        return;
    RECT rect{};
    if (!GetWindowRect(bar, &rect))
        return;
    EnumWindows(ListChoices, reinterpret_cast<LPARAM>(&p));
    Paths apps = recentApps;
    Paths folders = RecentFolders();
    PopList menu;
    auto& explorer = Branch(menu, L"File Explorer", L"\uE838");
    MenuRow(explorer, 1, L"New tab in group", L"\uE710");
    MenuRow(explorer, 6, L"New window", L"\uE78B");
    auto& note = Branch(menu, L"Notepad", L"\uE70B");
    MenuRow(note, 2, L"New tab in group", L"\uE710");
    MenuRow(note, 7, L"New window", L"\uE78B");
    PopDivider(menu);
    MenuRow(menu, 4, L"Browse for app…", L"\uE71D");
    MenuRow(menu, 5, L"Browse for folder…", L"\uE8B7");
    PopDivider(menu);
    auto& open = Branch(menu, L"Open windows", L"\uE737");
    if (p.choices.empty())
        MenuRow(open, 0, L"No windows available", L"", L"", true);
    for (size_t i = 0; i < p.choices.size(); ++i) {
        const auto& choice = p.choices[i];
        wchar_t title[128]{};
        GetWindowTextW(choice.h, title, 128);
        MenuRow(open, 1000 + static_cast<UINT>(i),
            *title ? title : choice.initial.app.c_str(), L"\uE737");
    }
    RecentSection(menu, L"Recent apps", apps, 10, true);
    RecentSection(menu, L"Recent folders", folders, 20, false);
    PopDivider(menu);
    SettingsBranch(menu);
    HWND previousFocus = GetForegroundWindow();
    UINT chosen = ShowCompactMenu(bar, menu, g.vertical ? rect.left :
        rect.left + left, g.vertical ? rect.top + MulDiv(32, p.info.dpi,
        96) : rect.bottom - CornerDepth(p.info.dpi), 176);
    if (GetForegroundWindow() == bar && previousFocus &&
        IsWindow(previousFocus))
        SetForegroundWindow(previousFocus);
    Info latest;
    if (!chosen || WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0 ||
        !Destination(p.target, latest))
        return;
    if (chosen >= quickFirst && chosen < reopenCmd) {
        QuickAction(chosen);
        return;
    }
    if (chosen == 1 || chosen == 2 || chosen == 6 || chosen == 7)
        NewWindow(p.target, chosen == 1 || chosen == 6, L"", chosen >= 6, true);
    else if (chosen == 4 || chosen == 5)
        Browse(bar, p.target, chosen == 5);
    else if (chosen >= 10 && chosen - 10 < apps.size())
        OpenPath(bar, p.target, apps[chosen - 10].c_str());
    else if (chosen >= 20 && chosen - 20 < folders.size())
        NewWindow(p.target, true, folders[chosen - 20]);
    else if (chosen >= 1000 && chosen - 1000 < p.choices.size())
        AddWindow(p.target, p.choices[chosen - 1000]);
}

// Convert the native shared edge to strip-local pixels, including clipped
// work areas and invisible frame borders. A parallel split needs no cutout.
LONG DividerCoordinate(const Group& g) {
    return (Stacked(g.fixedSide) ? g.shared.top : g.shared.left) +
        SplitWidth(SplitExtent(g.shared, g.fixedSide), g.splitRatio);
}

int SeamPosition(const Group& g, HWND bar) {
    if (!g.fixed || g.zoom || !InSplit(g, g.lead))
        return -1;
    const bool rows = g.third && g.vertical;
    if (rows) {
        // Only the two-window column has a horizontal seam in a T layout.
        if (!g.fourth && ((g.vertical == 1) == (g.fixedSide < 0)))
            return -1;
    } else if (Stacked(g.fixedSide) != (g.vertical != 0))
        return -1;
    RECT bounds{};
    if (!GetWindowRect(bar, &bounds))
        return -1;
    LONG center = rows ? g.shared.top + SplitWidth(SplitExtent(g.shared, 2),
        g.rowRatio) : DividerCoordinate(g);
    center -= g.vertical ? bounds.top : bounds.left;
    return center > 0 && center < SplitExtent(bounds, g.vertical ? 2 : 1) ?
        int(center) : -1;
}

int SeamSpan(int depth, int offset) {
    // The strip already extends one pixel into the native frame.
    return offset < depth ? CornerSpan(depth, offset) + 1 : 0;
}

void ShapeBar(HWND h) {
    RECT r{};
    if (!GetClientRect(h, &r) || r.right < 1 || r.bottom < 1)
        return;
    auto b = Background(h);
    UINT dpi = b ? b->dpi : scale;
    auto group = FindGroup(b ? b->anchor : displayed);
    int depth = CornerDepth(dpi);
    const int seam = group ? SeamPosition(*group, h) : -1;
    if (group)
        backs[Id(*group) - 1].seam = seam;
    if (group && group->vertical) {
        int d = MulDiv(2 * opt.radius, dpi, 96), tail = depth;
        bool left = group->vertical == 1;
        int edge = left ? r.right - tail : tail;
        HRGN rail = CreateRectRgn(left ? 0 : edge, 0,
            left ? edge : r.right, r.bottom);
        if (!rail)
            return;
        if (d) {
            HRGN round = CreateRoundRectRgn(left ? 0 : -d, 0,
                left ? r.right + d : r.right + 1, r.bottom + 1, d, d);
            if (round) {
                CombineRgn(rail, rail, round, RGN_AND);
                DeleteObject(round);
            }
        }
        HRGN band = CreateRectRgn(0, 0, 0, 0);
        if (band) {
            // Rotate the top strip's corner mask into the seam. The first
            // column fills the frame edge, the next columns taper inward.
            for (int dx = 0; dx < tail; dx++) {
                int n = CornerSpan(tail, dx);
                if (!n)
                    break;
                int u = left ? edge + dx : edge - 1 - dx;
                for (int v : {
                    0, int(r.bottom) - n
                }) {
                    SetRectRgn(band, u, v, u + 1, v + n);
                    CombineRgn(rail, rail, band, RGN_OR);
                }
                if (seam >= 0) {
                    const int reach = SeamSpan(tail, dx);
                    SetRectRgn(band, u, (std::max)(0, seam - reach), u + 1,
                        (std::min)(int(r.bottom), seam + reach + 1));
                    CombineRgn(rail, rail, band, RGN_OR);
                }
            }
            DeleteObject(band);
        }
        if (rail && !SetWindowRgn(h, rail, TRUE))
            DeleteObject(rail);
        return;
    }
    int tail = depth;
    int body = r.bottom - tail;
    if (body < 1)
        return;
    int radius = MulDiv(opt.radius, dpi, 96);
    if (radius > body / 2)
        radius = body / 2;
    HRGN shape = CreateRectRgn(0, 0, r.right, body);
    if (!shape)
        return;
    if (radius > 0) {
        HRGN rounded = CreateRoundRectRgn(0, 0, r.right + 1, body + radius + 1,
            2 * radius, 2 * radius);
        if (rounded) {
            CombineRgn(shape, shape, rounded, RGN_AND);
            DeleteObject(rounded);
        }
    }
    HRGN span = CreateRectRgn(0, 0, 0, 0);
    if (span) {
        for (int y = 0; y < tail; y++) {
            int w = CornerSpan(tail, y);
            if (w < 1)
                break;
            SetRectRgn(span, 0, body + y, w, body + y + 1);
            CombineRgn(shape, shape, span, RGN_OR);
            SetRectRgn(span, r.right - w, body + y, r.right, body + y + 1);
            CombineRgn(shape, shape, span, RGN_OR);
        }
        if (seam >= 0) {
            for (int y = 0; y < tail; y++) {
                int width = SeamSpan(tail, y);
                SetRectRgn(span, (std::max)(0, seam - width), body + y,
                    (std::min)(int(r.right), seam + width + 1), body + y + 1);
                CombineRgn(shape, shape, span, RGN_OR);
            }
        }
        DeleteObject(span);
    }
    if (!SetWindowRgn(h, shape, TRUE))
        DeleteObject(shape);
}

// Edit in the strip itself. The control is a child, with no top-level dialog.
struct NameEdit {
    HWND h = nullptr, bar = nullptr, item = nullptr, anchor = nullptr,
        previous = nullptr;
    HFONT font = nullptr;
    bool groupName = false;
};
NameEdit naming;
bool HoldSidebar(HWND bar) {
    return bar && (naming.bar == bar || menuOwner.load() == bar ||
        sliding.h || drag.item.h);
}

void FinishName(bool save, bool restoreFocus) {
    auto e = naming;
    if (!e.h)
        return;
    naming = {};
    auto g = FindGroup(e.item);
    if (save && g && !g->locked && g == FindGroup(e.anchor) && IsWindow(e.h)) {
        auto& t = g->tabs[g->Index(e.item)];
        Info x;
        if (!t.closed && Inspect(e.item, x) &&
            SameIdentity(t.member.initial, x)) {
            wchar_t name[81]{};
            GetWindowTextW(e.h, name, 81);
            if (e.groupName)
                g->name = name;
            else
                t.alias = name;
        }
    }
    if (IsWindow(e.h))
        DestroyWindow(e.h);
    if (e.font)
        DeleteObject(e.font);
    if (IsWindow(e.bar))
        InvalidateRect(e.bar, nullptr, FALSE);
    if (restoreFocus && GetForegroundWindow() == e.bar)
        SetForegroundWindow(IsWindow(e.previous) ? e.previous : e.anchor);
}

void BeginName(HWND bar, Group& g, int index, bool groupName, HWND previous) {
    if (naming.h || panel.h || g.locked || index < 0 || index >= g.count)
        return;
    auto b = Background(bar);
    HWND anchor = b ? b->anchor : displayed;
    if (FindGroup(anchor) != &g)
        return;
    UINT dpi = b ? b->dpi : scale;
    auto px = [dpi](int n) {
        return MulDiv(n, dpi, 96);
    };
    RECT r{};
    if (!GetClientRect(bar, &r))
        return;
    auto row = RowFor(g, r.right, dpi, anchor);
    SplitOrder order(g);
    int slot = order.slot(groupName ? g.Index(anchor) : index);
    auto rail = RailFor(g, r.right, r.bottom, dpi, anchor);
    if (g.vertical) {
        row.first = rail.first;
        row.count = rail.count;
    }
    if (slot < row.first || slot >= row.first + row.count)
        slot = order.slot(index);
    if (slot < row.first || slot >= row.first + row.count)
        return;
    auto& t = g.tabs[index];
    auto& label = LabelsFor(g)[order.tab(slot)];
    int left = row.left(slot) + px(opt.icons &&
        label.icon ? (label.favicon ? 36 : 29) : 10);
    int right = row.left(slot + 1) - (g.tabs[order.tab(slot)].pinned ? px(24) :
        b || !row.closeWidth ? px(9) : row.closeWidth);
    if (right - left < px(36)) {
        left = row.left(slot) + px(4);
        right = row.left(slot + 1) - px(4);
    }
    int height = px(opt.textSize + 5);
    int top = (r.bottom - CornerDepth(dpi) - height) / 2;
    if (g.vertical) {
        top = rail.start(slot) + (rail.unit - height) / 2;
        left = px(8) + (g.vertical == 2 ? CornerDepth(dpi) : 0);
        right = r.right - (g.vertical == 1 ? CornerDepth(dpi) : 0) - px(26) -
            (g.iconsOnly && g.vertical == 2 ? px(42) : 0);
    }
    if (CompactTab(g, g.tabs[order.tab(slot)])) {
        int space = r.right - (g.vertical ? CornerDepth(dpi) : 0) - px(8);
        int width = (std::min)(space, px(180));
        int start = px(4) + (g.vertical == 2 ? CornerDepth(dpi) : 0);
        int mid = g.vertical ? start + space / 2 :
            (row.left(slot) + row.left(slot + 1)) / 2;
        left = (std::clamp)(mid - width / 2, start, start + space - width);
        right = left + width;
    }
    if (right <= left || top < 0)
        return;
    std::wstring text = groupName ? g.name : t.alias;
    if (!groupName && text.empty() && label.h == t.member.h &&
        label.text.size() <= 80)
        text = label.text;
    if (opt.transparency || g.customAlpha[opt.light ? 1 : 0] > 0) {
        SetStripLayer(bar, false);
        InvalidateRect(bar, nullptr, FALSE);
    }
    HWND edit = CreateWindowExW(0, L"EDIT", text.c_str(),
        WS_CHILD | ES_AUTOHSCROLL, left, top, right - left, height, bar,
        reinterpret_cast<HMENU>((INT_PTR)(groupName ? groupField : tabField)),
        GetModuleHandleW(nullptr), nullptr);
    if (!edit) {
        if (IsWindow(previous))
            SetForegroundWindow(previous);
        return;
    }
    naming = {edit, bar, t.member.h, anchor, previous,
        MenuTypeface(dpi, opt.textSize), groupName};
    SendMessageW(edit, WM_SETFONT, (WPARAM) naming.font, FALSE);
    SendMessageW(edit, EM_SETLIMITTEXT, 80, 0);
    SendMessageW(edit, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
        MAKELPARAM(px(3), px(3)));
    ReleaseStripLayer();
    SetForegroundWindow(bar);
    SetActiveWindow(bar);
    ShowWindow(edit, SW_SHOW);
    SetFocus(edit);
    SendMessageW(edit, EM_SETSEL, 0, -1);
    if (GetFocus() != edit)
        FinishName(false, true);
}

void OpenFinder();
void EndPeek();
void SpaceMenu(HWND);
constexpr UINT spaceChoice = 41997, searchChoice = 41998;
// Windhawk storage can be shared by Windows accounts. Never fall back to
// an unqualified key when the observer cannot identify the current account.
std::wstring storageSid;
std::wstring StorageSid(HANDLE token) {
    alignas(TOKEN_USER) BYTE buffer[sizeof(TOKEN_USER) +
        SECURITY_MAX_SID_SIZE]{};
    DWORD bytes = 0;
    if (!GetTokenInformation(token, TokenUser, buffer, sizeof(buffer), &bytes))
        return {};
    PWSTR text = nullptr;
    if (!ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buffer)->User.Sid,
        &text))
        return {};
    std::wstring result(text);
    LocalFree(text);
    return result;
}

// Native adaptation of the Toolbox Draw picker (D6.1 content.js).
constexpr wchar_t pickerClass[] = L"Nami.WindowTabs.Colors284";
constexpr COLORREF toolboxColors[] = {
    RGB(255, 255, 255), RGB(226, 226, 226), RGB(187, 187, 187), RGB(136, 136,
        136), RGB(85, 85, 85), RGB(36, 36, 36), RGB(0, 0, 0), RGB(233, 60, 60),
        RGB(241, 119, 37), RGB(255, 212, 60), RGB(145, 19, 27), RGB(189, 51,
        51), RGB(239, 69, 69), RGB(250, 131, 61), RGB(255, 209, 102), RGB(243,
        230, 110), RGB(171, 210, 50), RGB(25, 186, 92), RGB(35, 184, 160),
        RGB(50, 197, 223), RGB(255, 77, 85), RGB(246, 141, 156), RGB(213, 161,
        242), RGB(156, 134, 236), RGB(101, 103, 216), RGB(65, 140, 222), RGB(26,
        171, 236), RGB(34, 221, 213), RGB(80, 217, 95), RGB(181, 227, 106),
    RGB(237, 182, 176), RGB(245, 203, 130), RGB(172, 202, 186),
        RGB(129, 218, 179), RGB(122, 207, 209), RGB(146, 188, 229),
        RGB(183, 173, 240), RGB(217, 170, 224), RGB(238, 145, 197), RGB(173,
        128, 215), RGB(123, 64, 29), RGB(180, 123, 75), RGB(57, 86, 66),
        RGB(25, 77, 76), RGB(41, 73, 102), RGB(48, 60, 135), RGB(104, 59, 145),
        RGB(148, 51, 108), RGB(196, 68, 116), RGB(212, 143, 116),
};
struct PickerHSV {
    double h = 0, s = 0, v = 0;
    COLORREF rgb() const {
        double c = v * s, x = c * (1 - std::abs(std::fmod(h / 60, 2.) - 1)),
            m = v - c;
        const double channels[6][3] = {{c, x, 0}, {x, c, 0}, {0, c, x}, {0, x,
            c}, {x, 0, c}, {c, 0, x}};
        auto p = channels[int(h / 60) % 6];
        return RGB(int((p[0] + m) * 255 + .5), int((p[1] + m) * 255 + .5),
            int((p[2] + m) * 255 + .5));
    }
    void set(COLORREF color) {
        double r = GetRValue(color) / 255., g = GetGValue(color) / 255.,
            b = GetBValue(color) / 255.;
        v = (std::max)({r, g, b});
        double d = v - (std::min)({r, g, b});
        s = v ? d / v : 0;
        if (d) {
            h = 60 * (v == r ? (g - b) / d : v == g ? 2 + (b - r) /
                d : 4 + (r - g) / d);
            if (h < 0)
                h += 360;
        }
    }
};
COLORREF PickerHex(std::wstring text) {
    if (!text.empty() && text[0] == L'#')
        text.erase(0, 1);
    if (text.size() == 3) {
        auto copy = text;
        text.clear();
        for (auto c : copy) {
            text += c;
            text += c;
        }
    }
    if (text.size() != 6)
        return 0xffffffffu;
    return StripTint(text.c_str(), 0xffffffffu);
}

struct ColorEditor {
    HWND h = nullptr, bar = nullptr, edit[4]{};
    HFONT font = nullptr;
    Group* group = nullptr;
    int theme = 0, opacity = 100, dragging = 0, axis = 1;
    UINT dpi = 96;
    int hoverKind = -1;
    bool outline = false, done = false, accept = false, syncing = false,
        error = false, invalid = false;
    PickerHSV hsv;
    std::vector<DWORD> saved;
    int px(int n) const {
        return MulDiv(n, dpi, 96);
    }
    RECT box(int x, int y, int w, int height) const {
        return {px(x), px(y), px(x + w), px(y + height)};
    }
    RECT field(int i) const {
        return box(i ? 118 + (i - 1) * 61 : 16, 452, i ? 56 : 96, 26);
    }
    RECT cell(int i) const {
        return box(16 + i % 10 * 28, 216 + i / 10 * 23, 24, 19);
    }
    RECT slot(int i) const {
        return box(16 + i % 6 * 47, 377 + i / 6 * 25, 43, 21);
    }
    DWORD entry() const {
        return hsv.rgb() | (DWORD(opacity) << 24);
    }
    bool canSave() const {
        return saved.size() < 12 && std::find(saved.begin(), saved.end(),
            entry()) == saved.end();
    }
    void store(bool write) {
        if (storageSid.empty()) {
            error = true;
            return;
        }
        const auto key = L"PickerColors-" + storageSid;
        DWORD values[12]{};
        if (write) {
            if (saved.size() > 12) {
                error = true;
                return;
            }
            std::copy(saved.begin(), saved.end(), values);
            error = !Wh_SetBinaryValue(key.c_str(), values, sizeof(values));
            return;
        }
        saved.clear();
        if (Wh_GetBinaryValue(key.c_str(), values, sizeof(values)) !=
            sizeof(values))
            return;
        for (DWORD value : values) {
            const DWORD alpha = value >> 24;
            if (alpha >= 10 && alpha <= 100)
                saved.push_back(value);
        }
    }
    void sync(int skip = -1) {
        syncing = true;
        invalid = false;
        auto c = hsv.rgb();
        unsigned parts[] = {0, GetRValue(c), GetGValue(c), GetBValue(c)};
        wchar_t hex[10]{};
        swprintf(hex, 10, L"#%02X%02X%02X", parts[1], parts[2], parts[3]);
        for (int i = 0; i < 4; i++)
            if (i != skip)
                SetWindowTextW(edit[i],
                    i ? std::to_wstring(parts[i]).c_str() : hex);
        syncing = false;
        if (hoverKind >= 0) {
            group->hoverStyle.tone[hoverKind][theme] = c;
            group->hoverStyle.opacity[hoverKind][theme] = opacity;
        } else if (outline) {
            group->customInk[theme] = c;
            group->inkOpacity[theme] = opacity;
        } else {
            group->stripTint[theme] = c;
            group->customAlpha[theme] = 100 - opacity;
        }
        InvalidateRect(bar, nullptr, FALSE);
        InvalidateRect(h, nullptr, FALSE);
    }
    void changed(int i) {
        wchar_t buf[12]{};
        GetWindowTextW(edit[i], buf, 12);
        invalid = true;
        InvalidateRect(h, nullptr, FALSE);
        if (!*buf)
            return;
        COLORREF c = hsv.rgb();
        if (!i) {
            c = PickerHex(buf);
            if (c == 0xffffffffu)
                return;
        } else {
            for (auto ch : std::wstring(buf))
                if (ch < L'0' || ch > L'9')
                    return;
            int value = _wtoi(buf);
            if (value < 0 || value > 255)
                return;
            int shift = (i - 1) * 8;
            c = (c & ~(255u << shift)) | (unsigned(value) << shift);
        }
        hsv.set(c);
        sync(i);
    }
    void slide(POINT pt) {
        auto fraction = [](int n, int d) {
            return (std::clamp)(double(n) / d, 0., 1.);
        };
        if (dragging == 1) {
            hsv.s = fraction(pt.x - px(16), px(278));
            hsv.v = 1 - fraction(pt.y - px(42), px(124));
        } else {
            double u = fraction(pt.x - px(53), px(240));
            if (dragging == 2)
                hsv.h = u * 359;
            else
                opacity = 10 + int(90 * u + .5);
        }
        sync();
    }
    void click(POINT pt) {
        auto hit = [&](RECT r) {
            return PtInRect(&r, pt) != FALSE;
        };
        SetFocus(h);
        if (hit(box(8, 3, 32, 34))) {
            done = true;
            return;
        }
        if (hit(box(241, 488, 54, 30))) {
            if (!invalid)
                done = accept = true;
            return;
        }
        dragging = hit(box(16, 42, 279, 125)) ? 1 : hit(box(47, 174, 254, 15)) ?
            2 : hit(box(47, 189, 254, 17)) ? 3 : 0;
        if (dragging) {
            axis = dragging;
            SetCapture(h);
            slide(pt);
            return;
        }
        for (int i = 0; i < 50; i++)
            if (hit(cell(i))) {
                hsv.set(toolboxColors[i]);
                sync();
                return;
            }
        if (hit(box(240, 344, 55, 26)) && !invalid && canSave()) {
            saved.push_back(entry());
            store(true);
            sync();
            return;
        }
        for (int i = 0; i < int(saved.size()); i++)
            if (hit(slot(i))) {
                if (pt.x >= slot(i).right - px(16)) {
                    saved.erase(saved.begin() + i);
                    store(true);
                }
                else {
                    hsv.set(saved[i] & 0xffffff);
                    opacity = int(saved[i] >> 24);
                }
                sync();
                return;
            }
    }
    void paint() {
        PAINTSTRUCT ps{};
        HDC screen = BeginPaint(h, &ps);
        RECT r{};
        GetClientRect(h, &r);
        HDC dc = CreateCompatibleDC(screen);
        auto bmp = CreateCompatibleBitmap(screen, r.right, r.bottom);
        if (!dc || !bmp) {
            if (dc)
                DeleteDC(dc);
            if (bmp)
                DeleteObject(bmp);
            EndPaint(h, &ps);
            return;
        }
        auto image = SelectObject(dc, bmp), old = SelectObject(dc, font);
        auto bg = PanelBase(), ink = PanelInk(), fieldBg = PanelField(),
            color = hsv.rgb();
        COLORREF line = opt.light ? RGB(203, 205, 209) : RGB(89, 91, 95);
        COLORREF dim = opt.light ? RGB(89, 94, 105) : RGB(191, 196, 205);
        Fill(dc, r, bg);
        SetBkMode(dc, TRANSPARENT);
        auto label = [&](RECT b, const std::wstring& text, COLORREF fg,
            bool centered = false) {
            SetTextColor(dc, fg);
            DrawTextW(dc, text.c_str(), -1, &b, DT_NOPREFIX | DT_SINGLELINE |
                DT_VCENTER | (centered ? DT_CENTER : DT_LEFT));
        };
        label(box(9, 4, 26, 30), L"‹", ink, true);
        label(box(41, 4, 250, 30), hoverKind == 0 ? L"Hover background color" :
            hoverKind == 1 ? L"Hover outline color" : outline ?
            L"Tab outline color" : L"Custom color · Tab strip", ink);
        static DWORD pixels[125][279];
        auto hue = PickerHSV{hsv.h, 1, 1}.rgb();
        for (int x = 0; x < 279; x++) {
            auto part = [&](int c) {
                return 255 - (255 - c) * x / 278;
            };
            int red = part(GetRValue(hue)), green = part(GetGValue(hue)),
                blue = part(GetBValue(hue));
            for (int y = 0; y < 125; y++)
                pixels[y][x] = RGB(blue * (124 - y) / 124,
                    green * (124 - y) / 124, red * (124 - y) / 124);
        }
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = 279;
        bi.bmiHeader.biHeight = -125;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        int state = SaveDC(dc);
        auto clip = CreateRoundRectRgn(px(16), px(42), px(295) + 1,
            px(167) + 1, px(10), px(10));
        if (clip) {
            ExtSelectClipRgn(dc, clip, RGN_AND);
            DeleteObject(clip);
        }
        StretchDIBits(dc, px(16), px(42), px(279), px(125), 0, 0, 279, 125,
            pixels, &bi, DIB_RGB_COLORS, SRCCOPY);
        RestoreDC(dc, state);
        auto ring = [&](int x, int y) {
            auto pen = CreatePen(PS_SOLID, px(2), RGB(255, 255, 255));
            auto prev = SelectObject(dc, pen), brush = SelectObject(dc,
                GetStockObject(HOLLOW_BRUSH));
            Ellipse(dc, x - px(5), y - px(5), x + px(5), y + px(5));
            SelectObject(dc, GetStockObject(BLACK_PEN));
            Ellipse(dc, x - px(6), y - px(6), x + px(6), y + px(6));
            SelectObject(dc, prev);
            SelectObject(dc, brush);
            DeleteObject(pen);
        };
        ring(px(16) + int(px(278) * hsv.s),
            px(42) + int(px(124) * (1 - hsv.v)));
        Pill(dc, box(16, 176, 28, 28), px(14), bg, line,
            PickerMix(bg, color, opacity), 1);
        for (int x = 0; x <= px(240); x++) {
            int u = px(53) + x;
            Fill(dc, {u, px(179), u + 1, px(185)},
                PickerHSV{359. * x / px(240), 1, 1}.rgb());
            for (int y = px(193); y < px(200); y++) {
                auto tile = (x / px(4) + y / px(4)) % 2 ? RGB(201, 201,
                    201) : RGB(255, 255, 255);
                SetPixelV(dc, u, y, PickerMix(tile, color,
                    10 + 90 * x / px(240)));
            }
        }
        for (int i = 0; i < 2; i++) {
            int x = px(53) + int(px(240) * (i ? (opacity - 10) / 90. : hsv.h /
                359.)), y = px(i ? 196 : 182);
            Pill(dc, {x - px(6), y - px(6), x + px(6), y + px(6)}, px(6), bg,
                dim, RGB(255, 255, 255), 1);
        }
        for (int i = 0; i < 50; i++) {
            auto c = toolboxColors[i];
            Pill(dc, cell(i), px(3), bg, c == color ? ink : PickerMix(c,
                RGB(0, 0, 0), 24), c, c == color ? px(2) : 1);
        }
        Fill(dc, box(16, 337, 279, 1), line);
        label(box(16, 344, 190, 26), L"Saved colors   " +
            std::to_wstring(saved.size()) + L"/12", ink);
        Pill(dc, box(240, 344, 55, 26), px(5), bg, line, fieldBg, 1);
        label(box(240, 344, 55, 26), L"+ Save", canSave() ? ink : dim, true);
        if (saved.empty())
            label(box(16, 376, 275, 26), L"No saved colors yet", dim);
        for (int i = 0; i < int(saved.size()); i++) {
            auto b = slot(i);
            auto c = b;
            c.right -= px(17);
            Pill(dc, c, px(3), bg, saved[i] == entry() ? ink : line,
                PickerMix(bg, saved[i], saved[i] >> 24), 1);
            b.left = c.right;
            label(b, L"×", dim, true);
        }
        const wchar_t* names[] = {L"HEX", L"R", L"G", L"B"};
        for (int i = 0; i < 4; i++) {
            auto b = field(i);
            Pill(dc, b, px(4), bg, line, fieldBg, 1);
            b.bottom = b.top;
            b.top -= px(21);
            label(b, names[i], dim);
        }
        label(box(16, 489, 220, 28),
            invalid ? std::wstring(L"Check HEX or RGB (0–255)") : error ?
            std::wstring(L"Could not save palette") : L"Opacity " +
            std::to_wstring(opacity) + L"%", dim);
        Pill(dc, box(241, 488, 54, 30), px(6), bg, line, fieldBg, 1);
        label(box(241, 488, 54, 30), L"Done", ink, true);
        BitBlt(screen, 0, 0, r.right, r.bottom, dc, 0, 0, SRCCOPY);
        SelectObject(dc, old);
        SelectObject(dc, image);
        DeleteObject(bmp);
        DeleteDC(dc);
        EndPaint(h, &ps);
    }
};
LRESULT CALLBACK ColorProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    auto p = reinterpret_cast<ColorEditor*>(GetWindowLongPtrW(h,
        GWLP_USERDATA));
    if (!p)
        return DefWindowProcW(h, msg, wp, lp);
    POINT pt{short(LOWORD(lp)), short(HIWORD(lp))};
    switch (msg) {
        case WM_CLOSE:
            p->done = true;
            return 0;
        case WM_ACTIVATE:
            if (LOWORD(wp) == WA_INACTIVE)
                p->done = true;
            break;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
            p->paint();
            return 0;
        case WM_LBUTTONDOWN:
            p->click(pt);
            return 0;
        case WM_MOUSEMOVE:
            if (p->dragging)
                p->slide(pt);
            return 0;
        case WM_LBUTTONUP:
            if (GetCapture() == h)
                ReleaseCapture();
            return 0;
        case WM_CAPTURECHANGED:
            p->dragging = 0;
            return 0;
        case WM_CTLCOLOREDIT: {
            auto dc = reinterpret_cast<HDC>(wp);
            SetTextColor(dc, PanelInk());
            SetBkColor(dc, PanelField());
            SetDCBrushColor(dc, PanelField());
            return reinterpret_cast<LRESULT>(GetStockObject(DC_BRUSH));
        }
        case WM_COMMAND:
            if (!p->syncing && HIWORD(wp) == EN_CHANGE && LOWORD(wp) >= 1 &&
                LOWORD(wp) <= 4)
                p->changed(LOWORD(wp) - 1);
            return 0;
        case WM_KEYDOWN:
            if (wp >= VK_LEFT && wp <= VK_DOWN) {
                int step = (wp == VK_LEFT || wp == VK_DOWN) ? -1 : 1;
                if (p->axis == 3)
                    p->opacity = (std::clamp)(p->opacity + step, 10, 100);
                else if (p->axis == 2)
                    p->hsv.h = std::fmod(p->hsv.h + 360 + step, 360.);
                else {
                    auto& val = (wp == VK_LEFT || wp == VK_RIGHT) ?
                        p->hsv.s : p->hsv.v;
                    val = (std::clamp)(val + step * .01, 0., 1.);
                }
                p->sync();
                return 0;
            }
    }
    return DefWindowProcW(h, msg, wp, lp);
}

void EditColor(HWND bar, Group& g, HWND item, POINT pt, HWND previous,
    bool outline, int hoverKind = -1) {
    ColorEditor p;
    p.bar = bar;
    p.group = &g;
    p.theme = opt.light ? 1 : 0;
    p.outline = outline;
    p.hoverKind = hoverKind;
    int k = g.Index(item);
    if (k < 0 || g.locked || menuOwner.load())
        return;
    Member member = g.tabs[k].member;
    auto& target = hoverKind >= 0 ? g.hoverStyle.tone[hoverKind][p.theme] :
        outline ? g.customInk[p.theme] :
        g.stripTint[p.theme];
    auto& alpha = hoverKind >= 0 ? g.hoverStyle.opacity[hoverKind][p.theme] :
        outline ? g.inkOpacity[p.theme] :
        g.customAlpha[p.theme];
    unsigned before = target;
    int prior = alpha;
    COLORREF base = g.stripTint[p.theme];
    if (base == 0xffffffffu)
        base = opt.mica ? TintBlend(wallpaperColor, opt.light) : opt.light ?
            opt.day : opt.night;
    bool bright = 299 * GetRValue(base) + 587 * GetGValue(base) + 114 *
        GetBValue(base) >= 140000;
    p.hsv.set(hoverKind >= 0 ? HoverTone(g.hoverStyle, hoverKind, p.theme,
        bright) : outline ? (target == 0xffffffffu ? GroupInk(g.color,
        bright) : target) : base);
    p.opacity = (outline || hoverKind >= 0) ? alpha : 100 -
        (alpha < 0 ? opt.transparency : alpha);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST), &mi))
        return;
    auto w = mi.rcWork;
    p.dpi = (std::min)({(std::max)(96u, GetDpiForWindow(bar)), UINT((w.right -
        w.left) * 96 / 312), UINT((w.bottom - w.top) * 96 / 530)});
    if (p.dpi < 60)
        return;
    int width = p.px(312), height = p.px(530);
    ReleaseStripLayer();
    p.h = CreateWindowExW(WS_EX_TOOLWINDOW, pickerClass, L"Custom color",
        WS_POPUP | WS_CLIPCHILDREN, (std::clamp)(pt.x, w.left, w.right - width),
        (std::clamp)(pt.y, w.top, w.bottom - height), width, height, bar,
        nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!p.h)
        return;
    menuOwner.store(bar);
    SetWindowLongPtrW(p.h, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&p));
    auto clip = CreateRoundRectRgn(0, 0, width + 1, height + 1,
        p.px(20), p.px(20));
    if (clip && !SetWindowRgn(p.h, clip, FALSE))
        DeleteObject(clip);
    p.font = MenuTypeface(p.dpi, 12);
    p.store(false);
    p.syncing = true;
    for (int i = 0; i < 4; i++) {
        auto r = p.field(i);
        p.edit[i] = CreateWindowExW(0, L"EDIT", L"", WS_CHILD |
            WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL | (i ? ES_NUMBER : 0),
            r.left + p.px(4), r.top + p.px(5), r.right - r.left - p.px(8),
            p.px(17), p.h, reinterpret_cast<HMENU>(INT_PTR(i + 1)),
            GetModuleHandleW(nullptr), nullptr);
        if (!p.edit[i]) {
            p.done = true;
            break;
        }
        SendMessageW(p.edit[i], WM_SETFONT, (WPARAM) p.font, FALSE);
        SendMessageW(p.edit[i], EM_SETLIMITTEXT, i ? 3 : 7, 0);
    }
    if (!p.done) {
        p.sync();
        ShowWindow(p.h, SW_SHOW);
        SetForegroundWindow(p.h);
        SetFocus(p.h);
    }
    MSG msg{};
    while (!p.done && IsWindow(p.h) && FindGroup(item) == &g &&
        !OverlayVisible(GetForegroundWindow())) {
        DWORD rc = MsgWaitForMultipleObjectsEx(1, &stopEvent, 125, QS_ALLINPUT,
            MWMO_INPUTAVAILABLE);
        if (rc == WAIT_TIMEOUT)
            continue;
        if (rc != WAIT_OBJECT_0 + 1)
            break;
        for (int n = 0; n < 64 && !p.done && PeekMessageW(&msg, nullptr, 0, 0,
            PM_REMOVE); ++n) {
            if (msg.message == WM_QUIT) {
                PostQuitMessage(int(msg.wParam));
                p.done = true;
                break;
            }
            if (msg.message == WM_HOTKEY) {
                p.done = true;
                break;
            }
            if (msg.message == WM_KEYDOWN) {
                if (msg.wParam == VK_RETURN && p.invalid)
                    continue;
                if (msg.wParam == VK_UP || msg.wParam == VK_DOWN) {
                    int j = 1;
                    while (j < 4 && msg.hwnd != p.edit[j])
                        ++j;
                    if (j < 4) {
                        auto rgb = p.hsv.rgb();
                        int shift = (j - 1) * 8;
                        unsigned n = (std::clamp)(int((rgb >> shift) & 255) +
                            (msg.wParam == VK_UP ? 1 : -1), 0, 255);
                        p.hsv.set((rgb & ~(255u << shift)) | (n << shift));
                        p.sync();
                        SendMessageW(p.edit[j], EM_SETSEL, 0, -1);
                        continue;
                    }
                }
                if (msg.wParam == VK_ESCAPE || msg.wParam == VK_RETURN) {
                    p.accept = msg.wParam == VK_RETURN;
                    p.done = true;
                    break;
                }
                if (msg.wParam == VK_TAB) {
                    int j = 0;
                    while (j < 4 && p.edit[j] != GetFocus())
                        ++j;
                    j = (j + (GetKeyState(VK_SHIFT) < 0 ? 4 : 1)) % 5;
                    SetFocus(j == 4 ? p.h : p.edit[j]);
                    continue;
                }
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    Info latest;
    if (FindGroup(item) == &g) {
        if (!p.accept || p.invalid || !Inspect(item, latest) ||
            !SameIdentity(member.initial, latest)) {
            target = before;
            alpha = prior;
        } else if (hoverKind >= 0)
            g.hoverStyle.mode = hoverKind;
    }
    bool ours = GetForegroundWindow() == p.h;
    if (GetCapture() == p.h)
        ReleaseCapture();
    if (IsWindow(p.h)) {
        SetWindowLongPtrW(p.h, GWLP_USERDATA, 0);
        DestroyWindow(p.h);
    }
    if (p.font)
        DeleteObject(p.font);
    menuOwner.store(nullptr);
    if (ours && IsWindow(previous))
        SetForegroundWindow(previous);
    InvalidateRect(bar, nullptr, FALSE);
    RefreshStrip();
}

void TabPopup(HWND bar, Group& g, int index, bool empty = false) {
    EndPeek();
    if (index < 0 || index >= g.count || panel.h || menuOwner.load())
        return;
    HWND item = g.tabs[index].member.h;
    HWND previous = GetForegroundWindow();
    POINT pt{};
    if (!GetCursorPos(&pt))
        return;
    PopList m;
    if (g.fixed) {
        MenuRow(m, 43005, L"End split view", L"\uE8A1", L"",
            g.locked || g.zoom);
        MenuRow(m, 43013, g.third ? L"Swap columns" : L"Swap panes", L"\uE8AB",
            L"", g.locked || g.zoom);
        PopDivider(m);
    }
    bool pinned = g.tabs[index].pinned;
    if (!empty) {
        MenuRow(m, pinTab, pinned ? L"Unpin tab" : L"Pin tab",
            pinned ? L"\uE77A" : L"\uE718", L"", g.locked);
        MenuRow(m, duplicateOne, L"Duplicate tab", L"\uE8C8", L"",
            !CanDuplicate(g, index));
        MenuRow(m, tabField, L"Rename tab…", L"\uE8AC", L"", g.locked);
        PopDivider(m);
    }
    auto& layouts = Branch(m, L"Layout", L"\uE8A1");
    m.back().disabled = g.locked;
    auto itemLayout = [&](UINT id, PCWSTR name, bool on,
        bool disabled = false) {
        MenuRow(layouts, id, name, on ? L"\uE73E" : L"", L"", disabled);
    };
    itemLayout(43000, L"Tabs on top", !g.vertical && !g.tabList);
    itemLayout(43001, L"Tabs on the left", g.vertical == 1 && !g.iconsOnly);
    itemLayout(43002, L"Tabs on the right", g.vertical == 2 && !g.iconsOnly);
    itemLayout(43006, L"Icon rail on the left", g.vertical == 1 && g.iconsOnly);
    itemLayout(43007, L"Icon rail on the right", g.vertical == 2 &&
        g.iconsOnly);
    itemLayout(43008, L"Top tabs with dropdown", g.tabList);
    PopDivider(layouts);
    itemLayout(43003, L"Split left", !g.third && g.fixed == item &&
        g.fixedSide == -1, g.zoom);
    itemLayout(43004, L"Split right", !g.third && g.fixed == item &&
        g.fixedSide == 1, g.zoom);
    itemLayout(43011, L"Split top", g.fixed == item &&
        g.fixedSide == -2, g.zoom);
    itemLayout(43012, L"Split bottom", g.fixed == item &&
        g.fixedSide == 2, g.zoom);
    itemLayout(43014, L"Three panes", g.third && !g.fourth,
        g.zoom || g.count < 3);
    itemLayout(43015, L"Four panes", g.fourth != nullptr,
        g.zoom || g.count < 4);
    PopDivider(layouts);
    itemLayout(43016, L"View other tabs individually", !g.followPane &&
        !g.fixedPartner);
    itemLayout(43009, L"Keep selected pane fixed", g.fixedPartner);
    itemLayout(43010, L"Replace focused pane", g.followPane);
    MenuRow(m, spaceChoice, L"Workspaces…", L"\uE8A9");
    MenuRow(m, searchChoice, L"Search tabs…", L"\uE721");
    PopDivider(m);
    HistoryBranch(m, g);
    PopDivider(m);
    auto& styles = Branch(m, L"Tab style", L"\uE8A1");
    m.back().disabled = g.locked;
    auto section = [&](UINT base, PCWSTR title) {
        int common = -1;
        VisitStyleTargets(g, index, base, [&](Group& target, int i) {
            int value = int(base == styleOne ? target.tabs[i].style :
                target.tabDefault);
            if (common == -1)
                common = value;
            else if (common != value)
                common = -2;
        });
        if (!styles.empty())
            PopDivider(styles);
        MenuRow(styles, 0, title, L"", L"", true);
        MenuRow(styles, base, base == styleOne ? L"Follow group" : L"Default",
            common == 0 ? L"\uE73E" : L"");
        MenuRow(styles, base + 1, L"Icon only", common == 1 ? L"\uE73E" : L"");
        MenuRow(styles, base + 2, L"Full width", common == 2 ? L"\uE73E" : L"");
    };
    if (!empty)
        section(styleOne, L"This tab");
    section(styleGroup, L"This group · current and new tabs");
    for (auto& other : groups)
        if (&other != &g && other.count && !other.locked) {
            section(styleAll, L"All unlocked groups");
            break;
        }
    constexpr GroupTone backgrounds[] = {
        {L"Pearl", RGB(245, 245, 245), RGB(44, 44, 44)},
        {L"Slate", RGB(219, 226, 235), RGB(36, 43, 54)},
        {L"Sky", RGB(212, 233, 251), RGB(26, 48, 70)},
        {L"Mint", RGB(212, 237, 228), RGB(28, 55, 48)},
        {L"Explorer mint", RGB(236, 247, 242), RGB(33, 48, 45)},
        {L"Sand", RGB(245, 231, 207), RGB(62, 49, 32)},
        {L"Rose", RGB(246, 221, 228), RGB(66, 38, 48)},
        {L"Lavender", RGB(232, 224, 249), RGB(49, 39, 69)},
        {L"Glacier", RGB(232, 245, 251), RGB(31, 47, 58)},
        {L"Sea glass", RGB(226, 245, 243), RGB(29, 51, 52)},
        {L"Sage", RGB(234, 243, 229), RGB(39, 51, 38)},
        {L"Buttercream", RGB(252, 247, 224), RGB(56, 50, 33)},
        {L"Apricot", RGB(253, 237, 224), RGB(62, 43, 33)},
        {L"Blush", RGB(251, 233, 238), RGB(59, 38, 47)},
        {L"Orchid", RGB(246, 234, 249), RGB(54, 39, 62)},
        {L"Periwinkle", RGB(233, 236, 253), RGB(37, 42, 65)}
    };
    constexpr UINT tintBase = 43100, tintCustom = 43120, inkCustom = 43121;
    int theme = opt.light ? 1 : 0;
    auto& tint = g.stripTint[theme];
    auto& palette = Branch(m, L"Strip color", L"\uE790");
    m.back().disabled = g.locked;
    MenuRow(palette, tintBase, L"Default", tint == 0xffffffffu ?
        L"\uE73E" : L"");
    UINT swatch = tintBase;
    for (auto& bg : backgrounds) {
        MenuRow(palette, ++swatch, bg.name,
            tint == (theme ? bg.day : bg.night) ? L"\uE73E" : L"");
        palette.back().swatch = theme ? bg.day : bg.night;
    }
    PopDivider(palette);
    MenuRow(palette, tintCustom, L"Custom color…", L"\uE70F");
    auto& colors = Branch(m, L"Tab outline color", L"\uE790");
    m.back().disabled = g.locked;
    for (UINT j = 0; j < toneCount; ++j)
        MenuRow(colors, toneFirst + j, tones[j].name, g.customInk[theme] ==
            0xffffffffu && g.color == j ? L"\uE73E" : L"", L"", g.locked);
    PopDivider(colors);
    MenuRow(colors, inkCustom, L"Custom color…", g.customInk[theme] ==
        0xffffffffu ? L"\uE70F" : L"\uE73E", L"", g.locked);
    constexpr UINT hoverDefault = 43130, hoverFill = 43131, hoverEdge = 43132,
        hoverCustom = 43133, hoverCustomEdge = 43134, hoverReset = 43135;
    auto& hoverMenu = Branch(m, L"Tab hover", L"\uE790");
    m.back().disabled = g.locked;
    const auto& hs = g.hoverStyle;
    MenuRow(hoverMenu, hoverDefault, L"Use default style",
        hs.mode < 0 ? L"\uE73E" : L"");
    MenuRow(hoverMenu, hoverFill, L"Filled", hs.mode == 0 ? L"\uE73E" : L"");
    MenuRow(hoverMenu, hoverEdge, L"Outline only",
        hs.mode == 1 ? L"\uE73E" : L"");
    PopDivider(hoverMenu);
    COLORREF surface = tint == 0xffffffffu ?
        (opt.mica ? TintBlend(wallpaperColor, opt.light) : theme ? opt.day :
        opt.night) : tint;
    for (int k = 0; k < 2; k++) {
        MenuRow(hoverMenu, hoverCustom + k, k ? L"Outline color…" :
            L"Background color…");
        hoverMenu.back().swatch = PickerMix(surface,
            HoverTone(hs, k, theme, BrightTab(surface)), hs.opacity[k][theme]);
    }
    PopDivider(hoverMenu);
    MenuRow(hoverMenu, hoverReset, theme ? L"Reset light hover colors" :
        L"Reset dark hover colors", L"\uE72C");
    SettingsBranch(m);
    PopDivider(m);
    MenuRow(m, groupField, L"Rename group…", L"\uE8AC", L"", g.locked);
    MenuRow(m, toggleLock, g.locked ? L"Unlock group" : L"Lock group",
        g.locked ? L"\uE785" : L"\uE72E");
    if (!empty)
        MenuRow(m, detachOne, L"Detach tab", L"\uE8A7", L"",
            g.locked || pinned);
    MenuRow(m, detachAll, L"Ungroup windows", L"\uE8B4", L"", g.locked);
    PopDivider(m);
    if (!empty)
        MenuRow(m, closeOne, L"Close window", L"\uE711", L"",
            g.locked || pinned);
    MenuRow(m, closeAll, L"Close all windows…", L"\uE8BB", L"", g.locked);
    UINT choice = ShowCompactMenu(bar, m, pt.x, pt.y, 211);
    if (!choice || WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0 ||
        FindGroup(item) != &g || g.Index(item) != index ||
        g.tabs[index].closed || (g.locked && choice != toggleLock &&
        choice != searchChoice && choice != spaceChoice &&
        !(choice >= quickFirst && choice < reopenCmd))) {
        if (GetForegroundWindow() == bar && IsWindow(previous))
            SetForegroundWindow(previous);
        return;
    }
    if (choice >= quickFirst) {
        if (GetForegroundWindow() == bar && IsWindow(previous))
            SetForegroundWindow(previous);
        if (choice < reopenCmd)
            QuickAction(choice);
        else
            ReopenTab(bar, g, item, choice == reopenCmd ? 0 :
                choice - historyFirst);
        return;
    }
    if (choice >= hoverDefault && choice <= hoverReset) {
        if (choice == hoverCustom || choice == hoverCustomEdge) {
            EditColor(bar, g, item, pt, previous, false,
                int(choice - hoverCustom));
            return;
        }
        if (choice == hoverReset) {
            for (int k = 0; k < 2; k++) {
                g.hoverStyle.tone[k][theme] = 0xffffffffu;
                g.hoverStyle.opacity[k][theme] = 100;
            }
        } else
            g.hoverStyle.mode = int(choice - hoverDefault) - 1;
        if (GetForegroundWindow() == bar && IsWindow(previous))
            SetForegroundWindow(previous);
        InvalidateRect(bar, nullptr, FALSE);
        RefreshStrip();
        return;
    }
    if (choice == tintCustom || choice == inkCustom) {
        EditColor(bar, g, item, pt, previous, choice == inkCustom);
        return;
    }
    if (choice >= tintBase && choice <= swatch) {
        g.customAlpha[theme] = -1;
        tint = 0xffffffffu;
        if (choice != tintBase) {
            auto& bg = backgrounds[choice - tintBase - 1];
            tint = theme ? bg.day : bg.night;
        }
        InvalidateRect(bar, nullptr, FALSE);
        if (GetForegroundWindow() == bar && IsWindow(previous))
            SetForegroundWindow(previous);
        RefreshStrip();
        ShapeBar(bar);
        return;
    }
    if (choice >= 43000 && choice <= 43016) {
        if (choice == 43014 || choice == 43015) {
            if (!TilePanes(g, item, choice == 43014 ? 3 : 4))
                Wh_Log(L"multi-pane layout needs restored windows and enough work area");
        } else if (choice == 43013) {
            if (!SwapPanes(g))
                Wh_Log(L"could not swap panes");
        } else if (choice == 43011 || choice == 43012) {
            if (!ChangeSplit(g, item, choice == 43011 ? -2 : 2))
                Wh_Log(L"stacked split requires available restored windows");
        } else if (choice >= 43009) {
            g.followPane = choice == 43010;
            g.fixedPartner = choice == 43009;
        } else if (choice <= 43002 || choice >= 43006) {
            UINT dpi = GetDpiForWindow(item);
            RECT footprint = SidebarDelta(g.shared, g.vertical,
                -ReservedWidth(g, dpi));
            g.hoverInset = 0;
            g.iconsOnly = choice == 43006 || choice == 43007;
            g.tabList = choice == 43008;
            g.expanded = false;
            g.vertical = g.tabList ? 0 : g.iconsOnly ? int(choice - 43005) :
                int(choice - 43000);
            if (!g.zoom && dpi)
                ReflowSidebar(g, SidebarDelta(footprint, g.vertical,
                    ReservedWidth(g, dpi)));
            g.cachedBounds = {};
        } else if (!ChangeSplit(g, choice == 43005 ? nullptr : item,
            choice == 43003 ? -1 : 1))
            Wh_Log(L"split requires available restored windows");
        if (GetForegroundWindow() == bar && IsWindow(previous))
            SetForegroundWindow(previous);
        RefreshStrip();
        ShapeBar(bar);
        InvalidateRect(bar, nullptr, FALSE);
        return;
    }
    if (choice == spaceChoice) {
        if (GetForegroundWindow() == bar && IsWindow(previous))
            SetForegroundWindow(previous);
        SpaceMenu(bar);
        return;
    }
    if (choice == searchChoice) {
        if (GetForegroundWindow() == bar && IsWindow(previous))
            SetForegroundWindow(previous);
        OpenFinder();
        return;
    }
    if (choice == tabField || choice == groupField) {
        BeginName(bar, g, index, choice == groupField, previous);
        return;
    }
    if (choice == closeAll) {
        OpenCloseConfirmation(g, index);
        return;
    }
    if (choice >= (empty ? styleGroup : styleOne) && choice <= styleAll + 2) {
        CancelDrag();
        UINT base = choice >= styleAll ? styleAll : choice >= styleGroup ?
            styleGroup : styleOne;
        auto selected = static_cast<TabStyle>(choice - base);
        bool changed[maxGroups]{};
        VisitStyleTargets(g, index, base, [&](Group& target, int i) {
            if (!ApplyTabStyle(target, i, base, selected))
                return;
            LabelsFor(target)[i].reset();
            changed[Id(target) - 1] = true;
        });
        closeDown = pressed = nullptr;
        hotClose = hover = -1;
        for (int i = 0; i < maxGroups; i++)
            if (changed[i]) {
                auto& surface = backs[i];
                surface.down = nullptr;
                surface.hot = surface.over = -1;
                Playback::buttons[i] = Playback::Buttons{};
                if (surface.h)
                    InvalidateRect(surface.h, nullptr, FALSE);
            }
        if (strip)
            InvalidateRect(strip, nullptr, FALSE);
    } else if (choice == pinTab || (choice >= toneFirst &&
        choice < toneFirst + toneCount)) {
        if (choice == pinTab) {
            CancelDrag();
            TogglePin(g, index);
            if (FindGroup(mark.h) == &g)
                mark = Member{};
            hotClose = hover = -1;
            closeDown = nullptr;
        } else {
            g.color = choice - toneFirst;
            g.customInk[theme] = 0xffffffffu;
            g.inkOpacity[theme] = 100;
        }
        InvalidateRect(bar, nullptr, FALSE);
        InvalidateRect(strip, nullptr, FALSE);
        auto& bgBar = backs[Id(g) - 1];
        if (bgBar.h)
            InvalidateRect(bgBar.h, nullptr, FALSE);
    } else if (choice == duplicateOne) {
        if (DuplicateTab(g, index))
            return;
    } else if (choice == toggleLock)
        ToggleLock(g);
    else if (choice == detachAll)
        ReleaseGroup(g, L"menu");
    else if (choice == detachOne)
        EditTab(g, index, nullptr, true, false, bar);
    else if (choice == closeOne) {
        CloseTab(g, index, true);
    }
    if (GetForegroundWindow() == bar && IsWindow(previous))
        SetForegroundWindow(previous);
    RefreshStrip();
}

void GroupX(Group& g, HWND anchor) {
    if (g.locked || panel.h || g.Index(anchor) < 0 ||
        g.count < 2 || !opt.groupX)
        return;
    for (int i = 0; i < g.count; i++)
        if (g.tabs[i].closed)
            return;
    if (!opt.closeGroup) {
        ReleaseGroup(g, L"group-x");
        RefreshStrip();
        return;
    }
    OpenCloseConfirmation(g, g.Index(anchor));
}

void FocusStripMember(Group& g, HWND target, bool move = false,
    bool immediate = false) {
    CancelPreparedSwitch();
    POINT down{};
    move = move && GetCursorPos(&down);
    int k = g.Index(target);
    Info a;
    if (k < 0 || panel.h || menuOwner.load() || !Live(g.tabs[k], a))
        return;
    if (!move && !immediate && PrepareSwitch(g, k, a))
        return;
    if (g.tabs[k].shadowInset && !a.minimized && !a.maximized &&
        !SetShadowInset(g.tabs[k], g.shared, 0))
        return;
    if (a.minimized)
        StateRequest(g.tabs[k], SW_SHOWNOACTIVATE);
    if (move) {
        CancelDrag();
        ArmSlide(g, target, down, a);
    }
    if (GetForegroundWindow() != target) {
        requestedAt = GetTickCount64();
        pending = target;
        if (!SetForegroundWindow(target)) {
            Wh_Log(L"strip focus pending group=%d tab=%d", Id(g), k + 1);
            pending = nullptr;
        }
    }
    if (GetForegroundWindow() == target) {
        RefreshStrip();
        if (move && sliding.h == target && displayed == target)
            sliding.awaitingFocus = false;
    }
}

void GroupList(HWND h, Group& g, HWND anchor, UINT dpi) {
    if (menuOwner.load() || panel.h || naming.h || !g.tabList)
        return;
    RECT rect{};
    if (!GetWindowRect(h, &rect))
        return;
    auto row = RowFor(g, rect.right - rect.left, dpi, anchor);
    PopList m;
    HWND order[maxTabs]{};
    for (int i = 0; i < g.count; i++) {
        auto& t = g.tabs[i];
        order[i] = t.member.h;
        auto& label = LabelsFor(g)[i];
        auto text = t.alias.empty() ? (label.h == order[i] &&
            !label.text.empty() ? label.text : t.member.initial.app) :
            t.alias;
        if (Attention::marked(t))
            text = L"●  " + text;
        MenuRow(m, UINT(i + 1), text.c_str(), order[i] == anchor ? L"\uE73E" :
            t.pinned ? L"\uE718" : L"", L"", t.closed || t.unavailable);
    }
    HWND prior = GetForegroundWindow();
    UINT id = ShowCompactMenu(h, m, rect.left + row.end() + row.plus,
        rect.bottom - CornerDepth(dpi), 294);
    if (id && id <= maxTabs && order[id - 1] && FindGroup(order[id - 1]) ==
        &g && WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT)
        FocusStripMember(g, order[id - 1]);
    else if (GetForegroundWindow() == h && IsWindow(prior))
        SetForegroundWindow(prior);
}

void TrackBar(HWND h) {
    TRACKMOUSEEVENT track{sizeof(TRACKMOUSEEVENT), TME_LEAVE, h, 0};
    TrackMouseEvent(&track);
}

// Separate top-level surfaces keep thumbnails out of strip hit testing.
constexpr wchar_t lensClass[] = L"Nami.WindowTabs.Lens284";

struct PeekState {
    HWND h = nullptr, item = nullptr, bar = nullptr;
    HTHUMBNAIL thumb = nullptr;
    ULONGLONG since = 0;
    RECT bounds{};
    std::wstring title;
    UINT dpi = 96;
    bool tried = false;
}

peek;
void EndPeek() {
    if (!peek.item && !peek.h && !peek.thumb)
        return;
    HWND window = peek.h;
    auto thumb = peek.thumb;
    peek = PeekState{};
    if (thumb)
        DwmUnregisterThumbnail(thumb);
    if (window)
        DestroyWindow(window);
}

struct MatchRow {
    Member item;
    std::wstring title, detail, key;
    unsigned color = 0;
};
struct FinderState {
    HWND h = nullptr, edit = nullptr, previous = nullptr;
    HFONT font = nullptr;
    HBRUSH field = nullptr;
    UINT dpi = 96;
    std::vector<MatchRow> rows;
    std::vector<int> hits;
    int pos = 0, first = 0, hot = -1, shown = 7;
    int px(int n) const {
        return MulDiv(n, dpi, 96);
    }
    int height() const {
        return px(48);
    }
    int start() const {
        return px(54);
    }
    void select(int i) {
        int n = (int) hits.size();
        pos = i < 0 ? 0 : i >= n ? (n ? n - 1 : 0) : i;
        if (pos < first)
            first = pos;
        if (pos >= first + shown)
            first = pos - shown + 1;
    }
}

finder;
std::wstring LensTitle(const Tab& t) {
    wchar_t text[1024]{};
    GetWindowTextW(t.member.h, text, 1024);
    return *text ? std::wstring(text) : t.member.initial.app;
}

std::wstring FoldKey(std::wstring text) {
    if (!text.empty())
        CharLowerBuffW(&text[0], (DWORD) text.size());
    return text;
}

bool MatchesWords(const std::wstring& key, const std::wstring& query) {
    size_t i = query.find_first_not_of(L" \t");
    while (i != std::wstring::npos) {
        size_t end = query.find_first_of(L" \t", i);
        if (key.find(query.substr(i, end - i)) == std::wstring::npos)
            return false;
        if (end == std::wstring::npos)
            break;
        i = query.find_first_not_of(L" \t", end);
    }
    return true;
}

void Refilter() {
    auto& f = finder;
    wchar_t text[257]{};
    GetWindowTextW(f.edit, text, 257);
    auto query = FoldKey(text);
    f.hits.clear();
    for (int i = 0; i < (int) f.rows.size(); ++i)
        if (MatchesWords(f.rows[i].key, query))
            f.hits.push_back(i);
    f.first = f.pos = 0;
    f.hot = -1;
    InvalidateRect(f.h, nullptr, FALSE);
}

void EndFinder(bool restore) {
    auto& f = finder;
    if (!f.h)
        return;
    HWND h = f.h, old = f.previous;
    f.h = nullptr;
    if (restore && GetForegroundWindow() == h && IsWindow(old))
        SetForegroundWindow(old);
    DestroyWindow(h);
    if (f.font)
        DeleteObject(f.font);
    if (f.field)
        DeleteObject(f.field);
    f = FinderState{};
}

void PickHit(int index) {
    auto& f = finder;
    if (!f.h || index < 0 || index >= (int) f.hits.size())
        return;
    auto item = f.rows[f.hits[index]].item;
    auto g = FindGroup(item.h);
    int k = g ? g->Index(item.h) : -1;
    Info x;
    if (k < 0 || !Live(g->tabs[k], x) || !SameIdentity(item.initial, x)) {
        f.hits.erase(f.hits.begin() + index);
        f.select(index);
        f.hot = -1;
        InvalidateRect(f.h, nullptr, FALSE);
        return;
    }
    if (mark.h && FindGroup(mark.h) == g)
        mark = Member{};
    FocusStripMember(*g, item.h);
    EndFinder(false);
}

void RoundLens(HWND h, int w, int height, UINT dpi) {
    int d = MulDiv(18, dpi, 96);
    HRGN mask = CreateRoundRectRgn(0, 0, w + 1, height + 1, d, d);
    if (mask && !SetWindowRgn(h, mask, FALSE))
        DeleteObject(mask);
}

void PaintLens(HWND h) {
    PAINTSTRUCT ps{};
    HDC screen = BeginPaint(h, &ps);
    RECT r{};
    GetClientRect(h, &r);
    HDC buffer = CreateCompatibleDC(screen);
    HBITMAP image = buffer ? CreateCompatibleBitmap(screen, r.right,
        r.bottom) : nullptr;
    auto previous = image ? SelectObject(buffer, image) : nullptr;
    HDC dc = previous ? buffer : screen;
    bool search = h == finder.h;
    UINT dpi = search ? finder.dpi : peek.dpi;
    auto px = [dpi](int n) {
        return MulDiv(n, dpi, 96);
    };
    auto base = PanelBase(), ink = PanelInk(), dim = opt.light ? RGB(91, 94,
        99) : RGB(186, 190, 195);
    auto line = opt.light ? RGB(198, 201, 206) : RGB(77, 80, 85);
    Fill(dc, r, base);
    Pill(dc, r, px(9), base, line, base, px(1));
    SetBkMode(dc, TRANSPARENT);
    HFONT font = MenuTypeface(dpi, 13), small = MenuTypeface(dpi, 11);
    auto old = SelectObject(dc, font);
    auto label = [&](RECT b, PCWSTR title, COLORREF color, HFONT face) {
        SelectObject(dc, face);
        SetTextColor(dc, color);
        DrawTextW(dc, title, -1, &b, DT_SINGLELINE | DT_VCENTER |
            DT_END_ELLIPSIS | DT_NOPREFIX);
    };
    if (!search) {
        label({px(12), 0, r.right - px(10), px(34)},
            peek.title.c_str(), ink, font);
        if (!peek.thumb)
            label({px(12), px(32), r.right - px(12), r.bottom - px(7)},
                L"Preview unavailable", dim, small);
    } else {
        auto& f = finder;
        Pill(dc, {px(9), px(9), r.right - px(9), px(46)}, px(6), base, line,
            PanelField(), px(1));
        Fill(dc, {px(14), px(44), r.right - px(14), px(46)},
            GroupInk(0, opt.light));
        int n = (int) f.hits.size();
        if (!n)
            label({px(20), f.start(), r.right - px(10), f.start() + f.height()},
                L"No matching tabs", dim, font);
        for (int i = f.first; i < n && i < f.first + f.shown; ++i) {
            const auto& row = f.rows[f.hits[i]];
            int y = f.start() + (i - f.first) * f.height();
            auto color = GroupInk(row.color, opt.light), bg = base;
            if (i == f.pos || i == f.hot) {
                bg = opt.light ? RGB(233, 235, 239) : RGB(54, 56, 60);
                Pill(dc, {px(7), y, r.right - px(10), y + f.height() - 1},
                    px(6), base, bg, bg, 1);
            }
            int cx = px(21), cy = y + f.height() / 2, rad = px(4);
            Pill(dc, {cx - rad, cy - rad, cx + rad, cy + rad}, rad,
                bg, color, color, 1);
            if (i == f.pos)
                Fill(dc, {px(7), y + px(12), px(10), y + px(36)}, color);
            label({px(35), y + px(3), r.right - px(18), y + px(26)},
                row.title.c_str(), ink, font);
            label({px(35), y + px(24), r.right - px(18), y + px(43)},
                row.detail.c_str(), dim, small);
        }
        if (n > f.shown) {
            int track = f.height() * f.shown;
            int y = f.start() + track * f.first / n;
            Fill(dc, {r.right - px(6), y, r.right - px(3),
                y + track * f.shown / n}, line);
        }
        auto footer = std::to_wstring(n) + (n == 1 ? L" tab" : L" tabs") +
            L"     ↑ ↓  Select      Enter  Switch      Esc  Cancel";
        label({px(15), r.bottom - px(30), r.right - px(10), r.bottom},
            footer.c_str(), dim, small);
    }
    SelectObject(dc, old);
    DeleteObject(font);
    DeleteObject(small);
    if (previous) {
        BitBlt(screen, 0, 0, r.right, r.bottom, dc, 0, 0, SRCCOPY);
        SelectObject(dc, previous);
    }
    if (image)
        DeleteObject(image);
    if (buffer)
        DeleteDC(buffer);
    EndPaint(h, &ps);
}

LRESULT CALLBACK LensProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    auto& f = finder;
    if (msg == WM_ERASEBKGND)
        return 1;
    if (msg == WM_PAINT) {
        PaintLens(h);
        return 0;
    }
    if (h == peek.h && msg == WM_MOUSEACTIVATE)
        return MA_NOACTIVATE;
    if (h == f.h) {
        if (msg == WM_ACTIVATE && LOWORD(wp) == WA_INACTIVE) {
            PostMessageW(h, WM_APP + 62, 0, 0);
            return 0;
        }
        if (msg == WM_APP + 62 && GetForegroundWindow() == h)
            return 0;
        if (msg == WM_APP + 62 || msg == WM_CLOSE) {
            EndFinder(msg == WM_CLOSE);
            return 0;
        }
        if (msg == WM_TIMER && (GetForegroundWindow() != h ||
            OverlayVisible(GetForegroundWindow()) || !AnyGroups())) {
            EndFinder(false);
            return 0;
        }
        if (msg == WM_CTLCOLOREDIT) {
            auto dc = reinterpret_cast<HDC>(wp);
            SetBkColor(dc, PanelField());
            SetTextColor(dc, PanelInk());
            return reinterpret_cast<LRESULT>(f.field);
        }
        if (msg == WM_COMMAND && HIWORD(wp) == EN_CHANGE && f.edit) {
            Refilter();
            return 0;
        }
        if (msg == WM_MOUSEWHEEL) {
            f.select(f.pos - (short) HIWORD(wp) / WHEEL_DELTA);
            f.hot = -1;
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        }
        if (msg == WM_MOUSEMOVE || msg == WM_LBUTTONDOWN ||
            msg == WM_MOUSELEAVE) {
            int y = (short) HIWORD(lp) - f.start();
            int hit = msg == WM_MOUSELEAVE || y < 0 ||
                y >= f.shown * f.height() ? -1 : f.first + y / f.height();
            if (hit >= (int) f.hits.size())
                hit = -1;
            if (msg == WM_LBUTTONDOWN) {
                PickHit(hit);
                return 0;
            }
            if (hit != f.hot) {
                f.hot = hit;
                if (hit >= 0)
                    TrackBar(h);
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        }
    }
    return DefWindowProcW(h, msg, wp, lp);
}

bool FinderKey(WPARAM key) {
    auto& f = finder;
    if (key == VK_ESCAPE)
        EndFinder(true);
    else if (key == VK_RETURN)
        PickHit(f.pos);
    else if (key == VK_UP || key == VK_DOWN || key == VK_PRIOR ||
        key == VK_NEXT) {
        int amount = key == VK_PRIOR || key == VK_NEXT ? f.shown : 1;
        f.select(f.pos + (key == VK_UP || key == VK_PRIOR ? -amount : amount));
        f.hot = -1;
        InvalidateRect(f.h, nullptr, FALSE);
    } else
        return false;
    return true;
}

void OpenFinder() {
    if (finder.h || !AnyGroups() || panel.h || naming.h || menuOwner.load() ||
        nativeMove || OverlayVisible(GetForegroundWindow()))
        return;
    EndPeek();
    ReleaseStripLayer();
    auto& f = finder;
    f = FinderState{};
    f.previous = GetForegroundWindow();
    auto first = FindGroup(f.previous);
    for (int pass = 0; pass < 2; ++pass)
        for (auto& g : groups) {
            if ((&g == first) != (pass == 0))
                continue;
            for (int i = 0; i < g.count; ++i) {
                const auto& t = g.tabs[i];
                if (t.closed || !IsWindow(t.member.h))
                    continue;
                auto title = LensTitle(t);
                std::wstring group = L"Group " + std::to_wstring(Id(g));
                if (!g.name.empty())
                    group += L" · " + g.name;
                auto detail = group + L" · " + t.member.initial.app;
                if (t.pinned)
                    detail += L" · Pinned";
                if (IsIconic(t.member.h))
                    detail += L" · Minimized";
                f.rows.push_back({t.member, t.alias.empty() ? title : t.alias,
                    detail, FoldKey(t.alias + L" " + title + L" " + detail),
                    g.color});
            }
        }
    MONITORINFO m{};
    m.cbSize = sizeof(m);
    if (f.rows.empty() || !GetMonitorInfoW(MonitorFromWindow(f.previous,
        MONITOR_DEFAULTTOPRIMARY), &m)) {
        f = FinderState{};
        return;
    }
    auto area = m.rcWork;
    f.dpi = GetDpiForWindow(f.previous);
    if (!f.dpi)
        f.dpi = 96;
    auto px = [&](int n) {
        return f.px(n);
    };
    int w = px(460);
    if (w > area.right - area.left)
        w = area.right - area.left;
    f.shown = (int) f.rows.size();
    if (f.shown > 7)
        f.shown = 7;
    while (f.shown > 1 && f.start() + f.shown * f.height() + px(32) >
        area.bottom - area.top)
        --f.shown;
    int ht = f.start() + f.shown * f.height() + px(32);
    f.h = CreateWindowExW(WS_EX_TOOLWINDOW, lensClass, L"Search tabs",
        WS_POPUP | WS_CLIPCHILDREN, area.left + (area.right - area.left - w) /
        2, area.top + (area.bottom - area.top - ht) / 3, w, ht, nullptr,
        nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!f.h) {
        f = FinderState{};
        return;
    }
    RoundLens(f.h, w, ht, f.dpi);
    f.font = MenuTypeface(f.dpi, 14);
    f.field = CreateSolidBrush(PanelField());
    f.edit = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE |
        ES_AUTOHSCROLL, px(19), px(18), w - px(38), px(22), f.h, nullptr,
        GetModuleHandleW(nullptr), nullptr);
    if (!f.edit || !SetTimer(f.h, 1, 125, nullptr)) {
        EndFinder(false);
        return;
    }
    SendMessageW(f.edit, WM_SETFONT, (WPARAM) f.font, TRUE);
    SendMessageW(f.edit, EM_SETLIMITTEXT, 256, 0);
    SendMessageW(f.edit, EM_SETCUEBANNER, TRUE, (LPARAM) L"Search tabs, apps or groups");
    Refilter();
    ShowWindow(f.h, SW_SHOW);
    SetForegroundWindow(f.h);
    SetFocus(f.edit);
}

RECT LensFit(int sw, int sh, int width, int height) {
    if (sw < 1 || sh < 1 || width < 1 || height < 1)
        return {};
    int w = width, h = height;
    if ((long long) sw * height > (long long) sh * width)
        h = MulDiv(width, sh, sw);
    else
        w = MulDiv(height, sw, sh);
    if (w < 1)
        w = 1;
    if (h < 1)
        h = 1;
    int x = (width - w) / 2, y = (height - h) / 2;
    return {x, y, x + w, y + h};
}

void ShowPeek(const Tab& t, int center, UINT dpi) {
    peek.tried = true;
    MONITORINFO m{};
    m.cbSize = sizeof(m);
    if (!GetMonitorInfoW(MonitorFromWindow(peek.bar,
        MONITOR_DEFAULTTONULL), &m))
        return;
    auto px = [dpi](int n) {
        return MulDiv(n, dpi, 96);
    };
    peek.dpi = dpi;
    peek.title = t.alias.empty() ? LensTitle(t) : t.alias;
    int w = px(280), height = px(66);
    auto a = m.rcWork;
    if (w > a.right - a.left)
        w = a.right - a.left;
    peek.h = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, lensClass,
        L"Tab preview", WS_POPUP, a.left, a.top, w, px(206), nullptr, nullptr,
        GetModuleHandleW(nullptr), nullptr);
    if (!peek.h)
        return;
    SIZE source{};
    if (SUCCEEDED(DwmRegisterThumbnail(peek.h, peek.item, &peek.thumb))) {
        bool ok = false;
        if (SUCCEEDED(DwmQueryThumbnailSourceSize(peek.thumb, &source)) &&
            source.cx > 0 && source.cy > 0) {
            RECT dest = LensFit(source.cx, source.cy, w - 2 * px(8), px(164));
            OffsetRect(&dest, px(8), px(34) - dest.top);
            DWM_THUMBNAIL_PROPERTIES props{};
            props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE |
                DWM_TNP_OPACITY;
            props.rcDestination = dest;
            props.fVisible = TRUE;
            props.opacity = 255;
            ok = SUCCEEDED(DwmUpdateThumbnailProperties(peek.thumb, &props));
            if (ok)
                height = dest.bottom + px(8);
        }
        if (!ok) {
            DwmUnregisterThumbnail(peek.thumb);
            peek.thumb = nullptr;
        }
    }
    auto group = FindGroup(t.member.h);
    int x = center - w / 2, y = peek.bounds.bottom -
        (group ? CornerDepth(dpi) : 0) + px(5);
    if (group && group->vertical) {
        x = group->vertical == 1 ? peek.bounds.right + px(5) :
            peek.bounds.left - w - px(5);
        POINT cursor{};
        GetCursorPos(&cursor);
        y = (std::max)(int(a.top), (std::min)(int(a.bottom) - height,
            int(cursor.y) - px(16)));
    }
    if (x + w > a.right)
        x = a.right - w;
    if (x < a.left)
        x = a.left;
    if (y + height > a.bottom)
        y = peek.bounds.top - px(5) - height;
    if (y < a.top || y + height > a.bottom) {
        EndPeek();
        return;
    }
    RoundLens(peek.h, w, height, dpi);
    if (!SetWindowPos(peek.h, HWND_TOP, x, y, w, height,
        SWP_SHOWWINDOW | SWP_NOACTIVATE | SWP_NOOWNERZORDER))
        EndPeek();
}

// OLE reports actual data drags. Do not request the payload or accept a drop
// on the strip. The destination application remains the only drop handler.
struct DragDwell {
    HWND bar = nullptr, window = nullptr;
    ULONGLONG since = 0;
    bool fired = false;
    void track(HWND surface, HWND member, ULONGLONG now) {
        if (surface != bar || member != window) {
            bar = surface;
            window = member;
            since = now;
            fired = false;
        }
    }
    bool ready(ULONGLONG now, UINT delay) {
        if (!bar || !window || fired || now - since < delay)
            return false;
        fired = true;
        return true;
    }
}

dataHover;
// A drag image can cover the pointer. Reject unrelated foreground windows.
HWND oleSurface = nullptr;
constexpr UINT fileHoverTimer = 11;
constexpr UINT fileHoverNotice = WM_APP + 97;
bool fileSamplePosted = false;
void QueueFileSample() {
    if (!fileSamplePosted && oleSurface)
        fileSamplePosted = PostMessageW(controller, fileHoverNotice,
            0, 0) != FALSE;
}

void ClearFileHover() {
    dataHover = {};
    SetFileHover(nullptr, nullptr);
}

void StopFileHover() {
    if (oleSurface)
        KillTimer(controller, fileHoverTimer);
    oleSurface = nullptr;
    ClearFileHover();
}

struct HeldDrag {
    bool outside = false, suppressed = false;
    bool sample(bool held, bool cancel, bool internal, bool onStrip, bool ole) {
        if (!held) {
            outside = suppressed = false;
            return false;
        }
        if (cancel || internal)
            suppressed = true;
        if (!onStrip)
            outside = true;
        return !suppressed && (outside || ole) && onStrip;
    }
}

heldDrag;
HWND HoverSurface(POINT pt) {
    HWND hit = WindowFromPoint(pt);
    if (hit == strip && strip != controller)
        return hit;
    if (Background(hit))
        return hit;
    if (oleSurface) {
        RECT r{};
        if (IsWindowVisible(oleSurface) && GetWindowRect(oleSurface, &r) &&
            PtInRect(&r, pt))
            return oleSurface;
    }
    wchar_t cls[64]{};
    if (hit)
        GetClassNameW(hit, cls, 64);
    if (!hit || (!_wcsicmp(cls, L"SysDragImage") || !_wcsicmp(cls, L"DragImage")
        || (GetWindowLongPtrW(hit, GWL_EXSTYLE) & WS_EX_TRANSPARENT))) {
        for (auto& b : backs) {
            RECT r{};
            if (b.h && IsWindowVisible(b.h) && GetWindowRect(b.h, &r) &&
                PtInRect(&r, pt))
                return b.h;
        }
    }
    return nullptr;
}

HWND DataTab(HWND bar, POINT pt) {
    if (!opt.dataSwitch || !bar || !IsWindowVisible(bar) || menuOwner.load() ||
        panel.h || naming.h || finder.h || sliding.h || nativeMove ||
        drag.item.h || pressed || closeDown)
        return nullptr;
    auto b = Background(bar);
    HWND anchor = b ? b->anchor : displayed;
    auto g = FindGroup(anchor);
    RECT r{};
    if (!g || g->sleeping || !GetWindowRect(bar, &r) || !PtInRect(&r, pt))
        return nullptr;
    UINT dpi = b ? b->dpi : scale;
    if (!g->vertical && pt.y >= r.bottom - CornerDepth(dpi))
        return nullptr;
    auto hit = PointOnBar(*g, r.right - r.left, r.bottom - r.top, dpi, anchor,
        pt.x - r.left, pt.y - r.top);
    if (hit.index < 0 || hit.index >= g->count)
        return nullptr;
    const auto& t = g->tabs[hit.index];
    return t.closed || t.unavailable ? nullptr : t.member.h;
}

void PollDataHover() {
    POINT pt{};
    if (!opt.dataSwitch || !Down(Primary()) || !GetCursorPos(&pt)) {
        StopFileHover();
        heldDrag = {};
        return;
    }
    HWND bar = oleSurface ? oleSurface : HoverSurface(pt);
    GUITHREADINFO ui{};
    ui.cbSize = sizeof(ui);
    bool sizing = !oleSurface && GetGUIThreadInfo(0, &ui) &&
        (ui.flags & GUI_INMOVESIZE);
    bool internal = sizing || AdjustingDivider() || nativeMove || sliding.h ||
        drag.item.h || pressed || closeDown || menuOwner.load() || panel.h ||
        naming.h || finder.h;
    bool ole = bar && bar == oleSurface;
    if (!heldDrag.sample(true, Down(VK_ESCAPE), internal,
        bar != nullptr, ole)) {
        ClearFileHover();
        return;
    }
    HWND target = DataTab(bar, pt);
    if (!target) {
        ClearFileHover();
        return;
    }
    auto now = GetTickCount64();
    if (dataHover.window != target || dataHover.bar != bar) {
        if (OverlayVisible(GetForegroundWindow())) {
            ClearFileHover();
            return;
        }
        EndPeek();
        SetFileHover(bar, target);
        dataHover.track(bar, target, now);
    }
    if (dataHover.fired || target == GetForegroundWindow())
        return;
    // Use the last part of the dwell to restore the background window.
    // Quick passes across other tabs never trigger a resize.
    if (opt.reduceShadows && now - dataHover.since + 80 >= opt.dataDelay &&
        now - dataHover.since < opt.dataDelay) {
        auto group = FindGroup(target);
        int index = group ? group->Index(target) : -1;
        if (index >= 0 && group->tabs[index].shadowInset && !group->fixed &&
            !group->zoom && !OverlayVisible(GetForegroundWindow())) {
            auto& tab = group->tabs[index];
            Info info;
            if (Live(tab, info) && !info.minimized && !info.maximized) {
                group->shadowHoldUntil = now + 220;
                SetShadowInset(tab, group->shared, 0);
            }
        }
        return;
    }
    if (now - dataHover.since < opt.dataDelay)
        return;
    auto g = FindGroup(target);
    if (!g || OverlayVisible(GetForegroundWindow()) || !Down(Primary()) ||
        !GetCursorPos(&pt) || HoverSurface(pt) != bar ||
        DataTab(bar, pt) != target)
        return;
    if (!dataHover.ready(now, opt.dataDelay))
        return;
    EndPeek();
    FocusStripMember(*g, target, false, true);
    // Windows may keep foreground ownership with the source while the mouse
    // is captured. Expose the destination beneath its strip without taking
    // capture, accepting the data or changing the window's topmost status.
    bool raised = false;
    if (GetForegroundWindow() != target && Down(Primary()) &&
        FindGroup(target) == g) {
        Info info;
        int k = g->Index(target);
        if (k >= 0 && Live(g->tabs[k], info) && !info.minimized &&
            IsWindowVisible(bar))
            raised = SetWindowPos(target, BelowStrip(bar), 0, 0, 0, 0,
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                SWP_ASYNCWINDOWPOS) != FALSE;
    }
    Wh_Log(L"item switch group=%d active=%d raiseRequested=%d", Id(*g),
        GetForegroundWindow() == target, raised);
}

// Let the shell keep its drag image in sync while the pointer crosses
// the strip. Never advertise copy, move or link on the strip itself.
IDropTargetHelper* fileDragImage = nullptr;
class StripDrop final : public IDropTarget {
    POINT lastImage{};
    LONG refs = 1;
    HWND bar;
    void clear() {
        if (oleSurface == bar)
            StopFileHover();
    }
    public:
    explicit StripDrop(HWND h) : bar(h) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (!out)
            return E_POINTER;
        *out = nullptr;
        if (!IsEqualIID(iid, IID_IUnknown) && !IsEqualIID(iid, IID_IDropTarget))
            return E_NOINTERFACE;
        *out = static_cast<IDropTarget*>(this);
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return InterlockedIncrement(&refs);
    }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG n = InterlockedDecrement(&refs);
        if (!n)
            delete this;
        return n;
    }
    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* data, DWORD keys,
        POINTL pt, DWORD* effect) override {
        if (!effect)
            return E_POINTER;
        *effect = DROPEFFECT_NONE;
        if (opt.dataSwitch && (keys & MK_LBUTTON)) {
            oleSurface = bar;
            SetTimer(controller, fileHoverTimer, 16, nullptr);
            QueueFileSample();
        }
        POINT point{pt.x, pt.y};
        lastImage = point;
        if (fileDragImage && data)
            fileDragImage->DragEnter(bar, data, &point, *effect);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragOver(DWORD keys, POINTL pt,
        DWORD* effect) override {
        if (!effect)
            return E_POINTER;
        *effect = DROPEFFECT_NONE;
        if (!opt.dataSwitch || !(keys & MK_LBUTTON))
            clear();
        POINT point{pt.x, pt.y};
        if (fileDragImage && (pt.x != lastImage.x || pt.y != lastImage.y)) {
            lastImage = point;
            fileDragImage->DragOver(&point, *effect);
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragLeave() override {
        clear();
        if (fileDragImage)
            fileDragImage->DragLeave();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Drop(IDataObject*, DWORD, POINTL,
        DWORD* effect) override {
        if (effect)
            *effect = DROPEFFECT_NONE;
        return DragLeave();
    }
};

// Read the active Explorer shell view, including virtual folders like Home.
HICON ExplorerViewIcon(HWND frame) {
    for (auto child : ShellTabs(frame))
        if (IsWindowVisible(child)) {
            FolderId folder;
            if (!ReadOrNavigate(frame, child, folder, false) || !folder)
                continue;
            SHFILEINFOW fi{};
            if (SHGetFileInfoW(reinterpret_cast<LPCWSTR>(folder.get()), 0, &fi,
                sizeof(fi), SHGFI_PIDL | SHGFI_ICON | SHGFI_SMALLICON))
                               return fi.hIcon;
        }
    return nullptr;
}

bool KnownBrowser(const Info& x) {
    for (auto name : {
        L"firefox.exe", L"librewolf.exe", L"chrome.exe", L"msedge.exe",
            L"brave.exe", L"vivaldi.exe", L"waterfox.exe", L"chromium.exe"
    })
        if (!_wcsicmp(name, x.app.c_str()))
            return true;
    return false;
}

bool TabMatch(IAccessible* obj, VARIANT child, RECT& r) {
    VARIANT role{}, state{};
    bool ok = SUCCEEDED(obj->get_accRole(child, &role)) && role.vt == VT_I4 &&
        role.lVal == ROLE_SYSTEM_PAGETAB && SUCCEEDED(obj->get_accState(child,
        &state)) && state.vt == VT_I4 && (state.lVal & STATE_SYSTEM_SELECTED) &&
        !(state.lVal & (STATE_SYSTEM_OFFSCREEN | STATE_SYSTEM_INVISIBLE));
    VariantClear(&role);
    VariantClear(&state);
    LONG x = 0, y = 0, w = 0, h = 0;
    if (!ok || FAILED(obj->accLocation(&x, &y, &w, &h, child)) ||
        w < 1 || h < 1)
        return false;
    r = {x, y, x + w, y + h};
    return true;
}

bool SelectedTabAt(POINT pt, RECT& r) {
    ShellRef<IAccessible> node;
    VARIANT id{};
    if (FAILED(AccessibleObjectFromPoint(pt, &node.p, &id)) || !node.p)
        return false;
    VARIANT self{};
    self.vt = VT_I4;
    self.lVal = CHILDID_SELF;
    bool match = TabMatch(node.p, id, r);
    VariantClear(&id);
    if (match)
        return true;
    for (int depth = 0; depth < 4; depth++) {
        VARIANT role{};
        bool list = SUCCEEDED(node.p->get_accRole(self, &role)) &&
            role.vt == VT_I4 && role.lVal == ROLE_SYSTEM_PAGETABLIST;
        VariantClear(&role);
        if (list) {
            VARIANT selected{};
            if (SUCCEEDED(node.p->get_accSelection(&selected))) {
                if (selected.vt == VT_I4)
                    match = TabMatch(node.p, selected, r);
                else if (selected.vt == VT_DISPATCH && selected.pdispVal) {
                    ShellRef<IAccessible> tab;
                    if (SUCCEEDED(selected.pdispVal->QueryInterface(IID_PPV_ARGS(&tab.p))))
                        match = TabMatch(tab.p, self, r);
                }
            }
            VariantClear(&selected);
            return match;
        }
        ShellRef<IDispatch> parent;
        if (FAILED(node.p->get_accParent(&parent.p)) || !parent.p)
            break;
        IAccessible* up = nullptr;
        if (FAILED(parent.p->QueryInterface(IID_PPV_ARGS(&up))) || !up)
            break;
        node.p->Release();
        node.p = up;
        if (TabMatch(node.p, self, r))
            return true;
    }
    return false;
}

bool BrowserIconBox(const RECT& frame, const RECT& tab, UINT dpi, RECT& box) {
    auto px = [dpi](int n) {
        return MulDiv(n, dpi, 96);
    };
    LONG w = tab.right - tab.left, h = tab.bottom - tab.top;
    if (w < px(28) || h < px(18) || h > px(64) || tab.left < frame.left ||
        tab.top < frame.top || tab.right > frame.right ||
        tab.bottom > frame.top + px(105))
           return false;
    int size = px(16);
    LONG x = tab.left + (w < px(58) ? (w - size) / 2 : px(10)),
        y = tab.top + (h - size) / 2;
    box = {x, y, x + size, y + size};
    return true;
}

bool OwnPixel(HWND frame, POINT pt) {
    HWND h = WindowFromPoint(pt);
    return h && GetAncestor(h, GA_ROOT) == frame;
}

// Only the selected tab's visible icon square is copied. Never read a profile,
// query a site, capture a page or persist the pixels.
HICON BrowserViewIcon(HWND frame, UINT dpi) {
    RECT bounds{}, tab{}, box{};
    if (!dpi || GetForegroundWindow() != frame ||
        !GetWindowRect(frame, &bounds))
        return nullptr;
    auto px = [dpi](int n) {
        return MulDiv(n, dpi, 96);
    };
    bool found = false;
    auto start = GetTickCount64();
    for (int attempt = 0; attempt < 12 && GetTickCount64() -
        start < 45; attempt++) {
        LONG width = bounds.right - bounds.left;
        POINT pt{bounds.left + width * (1 + 2 * (attempt % 6)) / 12,
            bounds.top + px(attempt < 6 ? 24 : 40)};
        if (OwnPixel(frame, pt) && SelectedTabAt(pt, tab) &&
            BrowserIconBox(bounds, tab, dpi, box)) {
            found = true;
            break;
        }
    }
    if (!found || GetForegroundWindow() != frame)
        return nullptr;
    for (LONG x : {
        box.left, box.right - 1
    })
        for (LONG y : {
            box.top, box.bottom - 1
        })
            if (!OwnPixel(frame, {x, y}))
                return nullptr;
    int n = box.right - box.left;
    if (n < 8 || n > 96)
        return nullptr;
    HDC screen = GetDC(nullptr);
    if (!screen)
        return nullptr;
    HDC dc = CreateCompatibleDC(screen);
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = n;
    info.bmiHeader.biHeight = -n;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* buffer = nullptr;
    auto image = CreateDIBSection(screen, &info, DIB_RGB_COLORS,
        &buffer, nullptr, 0);
    HICON icon = nullptr;
    if (dc && image && buffer) {
        auto old = SelectObject(dc, image);
        bool ok = old && BitBlt(dc, 0, 0, n, n, screen, box.left,
            box.top, SRCCOPY);
        GdiFlush();
        if (old)
            SelectObject(dc, old);
        if (ok && GetForegroundWindow() == frame) {
            auto pixels = static_cast<DWORD*>(buffer);
            DWORD bg = pixels[0];
            int visible = 0;
            for (int i = 0; i < n * n; i++) {
                auto c = pixels[i];
                int delta = std::abs(int(GetRValue(bg)) - int(GetRValue(c))) +
                    std::abs(int(GetGValue(bg)) - int(GetGValue(c))) +
                    std::abs(int(GetBValue(bg)) - int(GetBValue(c)));
                if (delta < 22)
                    pixels[i] = 0;
                else {
                    pixels[i] = c | 0xff000000u;
                    ++visible;
                }
            }
            if (visible >= n && visible < n * n * 97 / 100) {
                std::vector<BYTE> zero(((n + 15) / 16) * 2 * n, 0);
                HBITMAP mask = CreateBitmap(n, n, 1, 1, zero.data());
                if (mask) {
                    ICONINFO ii{};
                    ii.fIcon = TRUE;
                    ii.hbmColor = image;
                    ii.hbmMask = mask;
                    icon = CreateIconIndirect(&ii);
                    DeleteObject(mask);
                }
            }
        }
    }
    if (image)
        DeleteObject(image);
    if (dc)
        DeleteDC(dc);
    ReleaseDC(nullptr, screen);
    return icon;
}

void RefreshContentIcon() {
    if ((!opt.folderIcons && !opt.browserIcons) || dataHover.bar ||
        Down(Primary()) || nativeMove || drag.item.h ||
        OverlayVisible(GetForegroundWindow()))
           return;
    HWND h = GetForegroundWindow();
    auto g = FindGroup(h);
    if (!g || g->sleeping || displayed != h)
        return;
    int i = g->Index(h);
    if (i < 0 || g->tabs[i].unavailable || g->tabs[i].closed)
        return;
    if (!opt.icons && !CompactTab(*g, g->tabs[i]))
        return;
    auto& member = g->tabs[i].member;
    bool explorer = opt.folderIcons && ExplorerFolder(member.initial);
    if (!explorer && !(opt.browserIcons && KnownBrowser(member.initial)))
        return;
    auto& l = LabelsFor(*g)[i];
    auto now = GetTickCount64();
    if (l.h != h || now < l.nextContent)
        return;
    UINT dpi = l.dpi;
    l.nextContent = now + 1800;
    auto icon = explorer ? ExplorerViewIcon(h) : BrowserViewIcon(h, dpi);
    if (GetForegroundWindow() != h || FindGroup(h) != g || g->Index(h) != i ||
        l.h != h || l.dpi != dpi) {
        if (icon)
            DestroyIcon(icon);
        return;
    }
    if (!explorer && opt.browserBadge) {
        if (!icon && !l.favicon && l.icon)
            return;
        if (l.favicon)
            DestroyIcon(l.favicon);
        l.favicon = icon;
        if (!l.icon)
            l.icon = WindowIcon(h, dpi);
        InvalidateRect(strip, nullptr, FALSE);
        return;
    }
    bool dynamic = icon != nullptr;
    if (!icon && !l.dynamicIcon)
        return;
    if (!icon)
        icon = WindowIcon(h, dpi);
    if (!icon)
        return;
    if (l.icon)
        DestroyIcon(l.icon);
    l.icon = icon;
    l.dynamicIcon = dynamic;
    InvalidateRect(strip, nullptr, FALSE);
}

void PollPeek() {
    POINT pt{};
    if (!opt.previews || finder.h || panel.h || naming.h || menuOwner.load() ||
        nativeMove || sliding.h || drag.item.h || pressed || closeDown ||
        Down(Primary()) || Down(VK_RBUTTON) || !GetCursorPos(&pt)) {
        EndPeek();
        return;
    }
    HWND bar = WindowFromPoint(pt);
    auto b = Background(bar);
    if (bar != strip && !b) {
        EndPeek();
        return;
    }
    HWND anchor = b ? b->anchor : displayed;
    auto g = FindGroup(anchor);
    RECT bounds{};
    UINT dpi = b ? b->dpi : scale;
    if (!g || !GetWindowRect(bar, &bounds) ||
        pt.y >= bounds.bottom - (g->vertical ? 0 : CornerDepth(dpi)) ||
        OverlayVisible(GetForegroundWindow())) {
        EndPeek();
        return;
    }
    if (opt.resizeStrip && !g->zoom && GripAt(pt.x - bounds.left,
        pt.y - bounds.top, bounds.right - bounds.left,
        bounds.bottom - bounds.top - CornerDepth(dpi), dpi)) {
        EndPeek();
        return;
    }
    auto row = RowFor(*g, bounds.right - bounds.left, dpi, anchor);
    auto point = PointOnBar(*g, bounds.right - bounds.left, bounds.bottom -
        bounds.top, dpi, anchor, pt.x - bounds.left, pt.y - bounds.top);
    int i = point.index;
    if (Playback::hit(bar, {pt.x - bounds.left, pt.y - bounds.top}).item) {
        EndPeek();
        return;
    }
    if (i < 0 || i >= g->count || (!g->tabs[i].pinned && point.cross)) {
        EndPeek();
        return;
    }
    auto& t = g->tabs[i];
    HWND item = t.member.h;
    // PaintStrip uses the same anchor, including on an unfocused strip.
    if (!item || InSplit(*g, item) || item == anchor || item == pending ||
        item == GetForegroundWindow() || t.closed || t.unavailable ||
        !IsWindowVisible(item) || IsIconic(item)) {
        EndPeek();
        return;
    }
    auto now = GetTickCount64();
    if (item != peek.item || peek.bar != bar ||
        !EqualRect(&bounds, &peek.bounds)) {
        EndPeek();
        peek.item = item;
        peek.bar = bar;
        peek.bounds = bounds;
        peek.since = now;
    }
    if (now - peek.since < (ULONGLONG) opt.previewDelay)
        return;
    // The active strip's View already revalidates every member on this tick.
    // Background strips only validate their anchor, so keep checking their source.
    if (peek.tried && !b && displayed == GetForegroundWindow())
        return;
    Info info;
    if (!Live(t, info)) {
        EndPeek();
        return;
    }
    int pos = SplitOrder(*g).slot(i);
    if (!peek.tried)
        ShowPeek(t, bounds.left + (row.left(pos) + row.left(pos + 1)) / 2, dpi);
}

LRESULT PassiveInput(Passive& b, HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_PAINT) {
        PaintStrip(h);
        return 0;
    }
    if (msg == WM_MOUSEACTIVATE) {
        // Accept the physical click before transferring focus to the app.
        // Leave menu buttons and right-clicks nonactivating.
        if (HIWORD(lp) == WM_LBUTTONDOWN) {
            POINT pt{};
            RECT bar{};
            auto g = FindGroup(b.anchor);
            if (g && GetCursorPos(&pt) && GetWindowRect(h, &bar)) {
                int i = PointOnBar(*g, bar.right - bar.left,
                    bar.bottom - bar.top, b.dpi, b.anchor, pt.x - bar.left,
                    pt.y - bar.top).index;
                if (i == -1)
                    return MA_ACTIVATE;
            }
        }
        return MA_NOACTIVATE;
    }
    if (msg == WM_ERASEBKGND)
        return 1;
    if (msg == WM_CLOSE)
        return 0;
    if (msg == WM_MOUSELEAVE || msg == WM_CANCELMODE) {
        b.down = nullptr;
        b.nearX = b.downX = false;
        b.over = b.hot = -1;
        InvalidateRect(h, nullptr, FALSE);
        return 0;
    }
    if (msg != WM_MOUSEMOVE && msg != WM_LBUTTONDOWN && msg != WM_LBUTTONUP &&
        msg != WM_RBUTTONUP)
        return DefWindowProcW(h, msg, wp, lp);
    auto g = FindGroup(b.anchor);
    if (!g || &backs[Id(*g) - 1] != &b)
        return 0;
    RECT rect{};
    GetClientRect(h, &rect);
    auto row = RowFor(*g, rect.right, b.dpi, b.anchor);
    auto point = PointOnBar(*g, rect.right, rect.bottom, b.dpi, b.anchor,
        LOWORD(lp), HIWORD(lp));
    int i = point.index;
    bool cross = i >= 0 && i < g->count && point.cross && !g->tabs[i].pinned &&
        !g->tabs[i].unavailable && !g->tabs[i].closed;
    if (msg == WM_MOUSEMOVE) {
        TrackBar(h);
        bool reveal = point.reveal;
        if (b.over != i || b.nearX != reveal || b.hot != (cross ? i : -1)) {
            b.hot = cross ? i : -1;
            b.over = i;
            b.nearX = reveal;
            InvalidateRect(h, nullptr, FALSE);
        }
        return 0;
    }
    if (msg == WM_LBUTTONUP && sliding.h) {
        Slide();
        if (!sliding.finishing)
            EndSlide();
        return 0;
    }
    if (msg == WM_LBUTTONDOWN && AddMarkedWindow(*g, i, wp))
        return 0;
    if (cross && msg == WM_LBUTTONDOWN) {
        b.down = g->tabs[i].member.h;
        b.downX = false;
        TrackBar(h);
        return 0;
    }
    if (msg == WM_LBUTTONUP && b.down && !b.downX) {
        HWND down = b.down;
        b.down = nullptr;
        if (cross && down == g->tabs[i].member.h)
            CloseTab(*g, i, true);
        return 0;
    }
    bool move = i == -1 || (i >= 0 && (wp & MK_SHIFT));
    if (i == -6 && msg == WM_LBUTTONDOWN) {
        GroupList(h, *g, b.anchor, b.dpi);
        return 0;
    }
    if (i == -5 && msg == WM_LBUTTONDOWN) {
        ShowPlus(h, *g, b.anchor, row.end());
        return 0;
    }
    if (i == -2 || i == -3) {
        int step = i == -2 ? -1 : 1;
        i = (g->Index(b.anchor) + step + g->count) % g->count;
    }
    HWND target = i >= 0 ? g->tabs[i].member.h : b.anchor;
    if (msg == WM_LBUTTONDOWN) {
        b.down = nullptr;
        b.downX = false;
        if (i == -4) {
            TrackBar(h);
            b.down = b.nearX ? target : nullptr;
            b.downX = b.nearX;
        } else {
            FocusStripMember(*g, target, move && ((wp & MK_LBUTTON) ||
                Down(Primary())));
        }
        return 0;
    }
    bool groupX = b.downX && i == -4 && b.down == target;
    b.down = nullptr;
    b.downX = false;
    if (msg == WM_RBUTTONUP) {
        TabPopup(h, *g, i >= 0 ? i : g->Index(b.anchor), i < 0);
        return 0;
    }
    if (msg == WM_LBUTTONUP && groupX)
        GroupX(*g, b.anchor);
    return 0;
}

int BarGrip(HWND h) {
    if (!opt.resizeStrip || naming.h || panel.h || menuOwner.load() ||
        nativeMove || drag.item.h)
        return 0;
    if (sliding.h)
        return sliding.edge;
    auto b = Background(h);
    HWND anchor = b ? b->anchor : displayed;
    auto g = FindGroup(anchor);
    if (!g || g->sleeping || g->zoom || IsZoomed(anchor) || IsIconic(anchor))
        return 0;
    RECT rect{};
    POINT pt{};
    if (!GetCursorPos(&pt) || !GetWindowRect(h, &rect))
        return 0;
    UINT dpi = b ? b->dpi : scale;
    if (g->vertical) {
        int edge = GripAt(pt.x - rect.left, pt.y - rect.top,
            rect.right - rect.left, rect.bottom - rect.top, dpi);
        return edge & (gripTop | (g->vertical == 1 ? gripLeft : gripRight));
    }
    return GripAt(pt.x - rect.left, pt.y - rect.top, rect.right - rect.left,
        rect.bottom - rect.top - CornerDepth(dpi), dpi);
}

void ResizeCursor(int edge) {
    int id = edge == (gripLeft | gripTop) ? 32642 : edge ==
        (gripRight | gripTop) ? 32643 :
           edge == gripTop ? 32645 : 32644;
    SetCursor(LoadCursorW(nullptr, MAKEINTRESOURCEW(id)));
}

// Workspace snapshots contain no handles, command lines or document contents.
struct SavedTab {
    std::wstring path, cls, alias;
    unsigned title = 0;
    bool pinned = false;
    TabStyle style = TabStyle::Default;
};
struct SavedGroup {
    int third = -1, fourth = -1, rowRatio = halfSplit;
    int splitRatio = halfSplit;
    TabStyle tabDefault = TabStyle::Default;
    int vertical = 0, side = 0, fixed = -1, other = -1;
    bool followPane = false, fixedPartner = false;
    std::wstring name;
    RECT rect{};
    UINT dpi = 96, color = 0;
    int selected = 0;
    bool locked = false;
    std::vector<SavedTab> tabs;
};
using Workspace = std::vector<SavedGroup>;
using Blob = std::vector<wchar_t>;
// Budget for every allowed path, class, alias and group name plus record fields.
constexpr size_t blobLimit = 4 + maxGroups * (560 + maxTabs * 1810);
struct Writer {
    Blob data;
    void number(unsigned v) {
        data.push_back(wchar_t(v & 65535));
        data.push_back(wchar_t(v >> 16));
    }
    void str(const std::wstring& v) {
        number(unsigned(v.size()));
        data.insert(data.end(), v.begin(), v.end());
    }
};
struct Reader {
    const Blob & data;
    size_t at = 0;
    bool ok = true;
    unsigned number(unsigned limit = 0xffffffffu) {
        if (data.size() - at < 2) {
            ok = false;
            return 0;
        }
        unsigned n = unsigned(data[at]) | (unsigned(data[at + 1]) << 16);
        at += 2;
        if (n > limit) {
            ok = false;
            return 0;
        }
        return n;
    }
    std::wstring str(unsigned limit) {
        unsigned n = number(limit);
        if (!ok || n > data.size() - at) {
            ok = false;
            return {};
        }
        std::wstring v(data.data() + at, n);
        at += n;
        if (v.find(L'\0') != std::wstring::npos)
            ok = false;
        return v;
    }
};
Blob EncodeSpace(const Workspace& ws) {
    bool styled = false, adjusted = false, stacked = false, tiled = false;
    for (const auto& g : ws) {
        if (g.third >= 0)
            tiled = true;
        if (Stacked(g.side) || tiled)
            stacked = true;
        if (g.side && g.splitRatio != halfSplit)
            adjusted = true;
        if (g.tabDefault != TabStyle::Default)
            styled = true;
        for (const auto& t : g.tabs)
            if (t.style != TabStyle::Default)
                styled = true;
    }
    Writer w;
    if (stacked)
        adjusted = true;
    w.number(tiled ? 0x57540107 : stacked ? 0x57540106 : adjusted ? 0x57540105 :
        styled ? 0x57540104 : 0x57540102);
    w.number(unsigned(ws.size()));
    for (auto& g : ws) {
        if (styled || adjusted)
            w.number(unsigned(g.tabDefault));
        if (adjusted)
            w.number(g.side ? g.splitRatio : halfSplit);
        w.number(g.vertical + (g.followPane ? 8 : g.fixedPartner ? 16 : 0));
        w.number(g.side + (stacked ? 2 : 1));
        w.number(g.fixed + 1);
        w.number(g.other + 1);
        if (tiled) {
            w.number(g.third + 1);
            w.number(g.fourth + 1);
            w.number(g.rowRatio);
        }
        w.str(g.name);
        w.number(g.color);
        w.number(g.locked);
        w.number(g.dpi);
        for (auto x : {
            g.rect.left, g.rect.top, g.rect.right, g.rect.bottom
        })
            w.number(unsigned(x));
        w.number(unsigned(g.tabs.size()));
        w.number(g.selected);
        for (auto& t : g.tabs) {
            w.str(t.path);
            w.str(t.cls);
            w.str(t.alias);
            w.number(t.title);
            w.number(unsigned(t.pinned) | (unsigned(t.style) << 1));
        }
    }
    return std::move(w.data);
}

Workspace DecodeSpace(const Blob & data) {
    Reader r{data};
    unsigned format = r.number();
    if (data.size() > blobLimit || (format != 0x57540101 &&
        format != 0x57540102 && format != 0x57540103 && format != 0x57540104 &&
        format != 0x57540105 && format != 0x57540106 && format != 0x57540107))
        return {};
    Workspace ws(r.number(maxGroups));
    for (auto& g : ws) {
        if (format >= 0x57540104)
            g.tabDefault = static_cast<TabStyle>(r.number(2));
        if (format >= 0x57540105) {
            g.splitRatio = int(r.number(splitUnit - minSplit));
            if (g.splitRatio < minSplit)
                return {};
        }
        if (format >= 0x57540102) {
            unsigned layout = r.number(21);
            if ((layout & 7) > 5)
                return {};
            g.followPane = (layout & 8) != 0;
            g.fixedPartner = (layout & 16) != 0;
            g.vertical = int(layout & 7);
            g.side = format >= 0x57540106 ? int(r.number(4)) - 2 :
                int(r.number(2)) - 1;
            g.fixed = int(r.number(maxTabs)) - 1;
            g.other = int(r.number(maxTabs)) - 1;
            if (format >= 0x57540107) {
                g.third = int(r.number(maxTabs)) - 1;
                g.fourth = int(r.number(maxTabs)) - 1;
                g.rowRatio = int(r.number(splitUnit - minSplit));
                if (g.rowRatio < minSplit)
                    return {};
            }
        }
        g.name = r.str(512);
        g.color = r.number(toneCount - 1);
        g.locked = r.number(1);
        g.dpi = r.number(960);
        for (auto x : {
            &g.rect.left, &g.rect.top, &g.rect.right, &g.rect.bottom
        }) {
            *x = static_cast<int>(r.number());
            if (*x < -1000000 || *x > 1000000)
                return {};
        }
        if (g.dpi < 48 || g.rect.right <= g.rect.left ||
            g.rect.bottom <= g.rect.top)
            return {};
        unsigned n = r.number(maxTabs);
        if (n < 2)
            return {};
        if (g.side && (g.fixed < 0 || g.fixed >= int(n) || g.other < 0 ||
            g.other >= int(n) || g.fixed == g.other))
            return {};
        if (g.third >= 0 || g.fourth >= 0) {
            if (!g.side || Stacked(g.side) || g.third < 0 ||
                g.third >= int(n) || g.third == g.fixed || g.third == g.other ||
                g.fourth >= int(n) || g.fourth == g.third ||
                g.fourth == g.fixed || g.fourth == g.other)
                return {};
        }
        g.selected = int(r.number(n - 1));
        g.tabs.resize(n);
        bool ordinary = false;
        for (auto& t : g.tabs) {
            t.path = r.str(1024);
            t.cls = r.str(256);
            t.alias = r.str(512);
            t.title = r.number();
            unsigned flags = r.number(format >= 0x57540103 ? 5 : 1);
            t.pinned = (flags & 1) != 0;
            t.style = static_cast<TabStyle>(flags >> 1);
            if (!r.ok || t.path.empty() || t.cls.empty() ||
                (ordinary && t.pinned))
                return {};
            if (!t.pinned)
                ordinary = true;
        }
        // Older bulk commands wrote identical overrides to every member.
        if (format == 0x57540103) {
            auto first = g.tabs.front().style;
            bool uniform = true;
            for (auto& t : g.tabs)
                if (t.style != first)
                    uniform = false;
            if (uniform) {
                g.tabDefault = first;
                for (auto& t : g.tabs)
                    t.style = TabStyle::Default;
            }
        }
    }
    if (!r.ok || r.at != data.size())
        return {};
    return ws;
}

std::wstring Slot(int slot) {
    return slot ? L"Workspace " + std::to_wstring(slot) : L"Last session";
}

// Portable Windhawk binary settings are too small for a full workspace.
std::wstring SpacePath(int slot) {
    if (slot < 0 || slot > 4 || storageSid.empty())
        return {};
    std::wstring path(32768, L'\0');
    const size_t length = Wh_GetModStoragePath(path.data(), path.size());
    if (!length || length >= path.size())
        return {};
    path.resize(length);
    if (!CreateDirectoryW(path.c_str(), nullptr) &&
        GetLastError() != ERROR_ALREADY_EXISTS)
        return {};
    if (path.back() != L'\\')
        path += L'\\';
    return path + L"Workspace-" + storageSid + L"-" +
        std::to_wstring(slot) + L".bin";
}

// An unreadable snapshot is occupied. Never autosave over an unknown format.
Workspace ReadSpace(int slot, bool* occupied = nullptr) {
    if (occupied)
        *occupied = true;
    const auto path = SpacePath(slot);
    if (path.empty())
        return {};
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
        FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        const DWORD error = GetLastError();
        if (occupied && (error == ERROR_FILE_NOT_FOUND ||
            error == ERROR_PATH_NOT_FOUND))
            *occupied = false;
        return {};
    }
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file, &size) || size.QuadPart <= 0 ||
        size.QuadPart > static_cast<LONGLONG>(blobLimit * sizeof(wchar_t)) ||
        size.QuadPart % sizeof(wchar_t)) {
        CloseHandle(file);
        return {};
    }
    const DWORD bytes = static_cast<DWORD>(size.QuadPart);
    Blob data(bytes / sizeof(wchar_t));
    DWORD read = 0;
    const bool ok = ReadFile(file, data.data(), bytes, &read, nullptr) &&
        read == bytes;
    CloseHandle(file);
    return ok ? DecodeSpace(data) : Workspace{};
}

bool WriteSpace(int slot, const Blob& data) {
    const auto path = SpacePath(slot);
    if (path.empty())
        return false;
    if (data.empty())
        return DeleteFileW(path.c_str()) != FALSE;
    if (data.size() > blobLimit || DecodeSpace(data).empty())
        return false;

    // Publish only a complete snapshot. Leave the previous file intact on failure.
    const auto temp = path + L"." + std::to_wstring(GetCurrentProcessId()) +
        L"." + std::to_wstring(GetTickCount64()) + L".tmp";
    HANDLE file = CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr,
        CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    const DWORD bytes = static_cast<DWORD>(data.size() * sizeof(wchar_t));
    DWORD written = 0;
    const bool ok = WriteFile(file, data.data(), bytes, &written, nullptr) &&
        written == bytes && FlushFileBuffers(file);
    const bool closed = CloseHandle(file) != FALSE;
    if (ok && closed && MoveFileExW(temp.c_str(), path.c_str(),
        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        return true;
    DeleteFileW(temp.c_str());
    return false;
}

unsigned TitleTag(HWND h) {
    wchar_t text[512]{};
    if (!GetWindowTextW(h, text, 512))
        return 0;
    unsigned v = 2166136261u;
    for (auto p = text; *p; ++p)
        v = (v ^ unsigned(*p)) * 16777619u;
    return v;
}

Workspace CaptureSpace() {
    Workspace ws;
    for (auto& g : groups)
        if (g.count >= 2) {
            SavedGroup a;
            a.vertical = g.tabList ? 5 : g.vertical + (g.iconsOnly ? 2 : 0);
            a.tabDefault = g.tabDefault;
            a.followPane = g.followPane;
            a.fixedPartner = g.fixedPartner;
            a.side = g.fixedSide;
            a.splitRatio = g.splitRatio;
            a.fixed = g.Index(g.fixed);
            a.other = g.Index(g.other);
            a.third = g.Index(g.third);
            a.fourth = g.Index(g.fourth);
            a.rowRatio = g.rowRatio;
            a.name = g.name;
            a.color = g.color;
            a.locked = g.locked;
            a.rect = SidebarDelta(g.shared, g.vertical, -g.hoverInset);
            a.selected = (std::max)(0, g.Index(g.lead));
            for (int i = 0; i < g.count; i++) {
                auto& t = g.tabs[i];
                Info x;
                SavedTab b;
                if (t.closed || !Inspect(t.member.h, x, &b.path) ||
                    !SameIdentity(t.member.initial, x) ||
                    b.path.empty() || !x.dpi)
                    return {};
                if (!i)
                    a.dpi = x.dpi;
                b.cls = x.cls;
                b.alias = t.alias;
                b.pinned = t.pinned;
                b.style = t.style;
                b.title = TitleTag(t.member.h);
                a.tabs.push_back(std::move(b));
            }
            ws.push_back(std::move(a));
        }
    return ws;
}

struct MatchWindow {
    Member member;
    std::wstring path;
    unsigned title;
};
using Candidates = std::vector<MatchWindow>;
struct Reconnect {
    Workspace todo;
    ULONGLONG until = 0;
    int slot = -1;
    Paths missing;
    // A window can belong to just one restored group during this attempt.
    std::vector<Member> assigned;
}

reconnect;
void ExcludeAssigned(Candidates& pool) {
    if (reconnect.assigned.empty())
        return;
    pool.erase(std::remove_if(pool.begin(), pool.end(),
        [](const MatchWindow& w) {
        for (const auto& m : reconnect.assigned)
            if (m.h == w.member.h && SameIdentity(m.initial, w.member.initial))
                return true;
        return false;
    }), pool.end());
}

bool FitsSaved(const SavedTab& t, const MatchWindow& w) {
    return !_wcsicmp(t.path.c_str(), w.path.c_str()) &&
        t.cls == w.member.initial.cls;
}

bool Wanted(const Info& x, const std::wstring& image) {
    for (auto& g : reconnect.todo)
        for (auto& t : g.tabs)
            if (x.cls == t.cls && !_wcsicmp(t.path.c_str(), image.c_str()))
                return true;
    return false;
}

BOOL CALLBACK ScanSpace(HWND h, LPARAM param) {
    if (!IsWindowVisible(h) || GetWindow(h, GW_OWNER))
        return TRUE;
    wchar_t cls[256]{};
    if (!GetClassNameW(h, cls, 256))
        return TRUE;
    for (auto& g : reconnect.todo)
        for (auto& t : g.tabs)
            if (t.cls == cls) {
                Info a;
                std::wstring path;
                if (Inspect(h, a, &path) && Wanted(a, path))
                    reinterpret_cast<Candidates*>(param)->push_back({{h, a},
                        path, TitleTag(h)});
                return TRUE;
            }
    return TRUE;
}

// Resolve ambiguous windows only when the saved caption fingerprint is unique.
HWND MatchTab(const SavedTab& t, const Candidates& pool, const Workspace& ws) {
    HWND found = nullptr, exact = nullptr;
    unsigned count = 0, hits = 0, needed = 0, identical = 0;
    for (auto& w : pool)
        if (FitsSaved(t, w)) {
            ++count;
            found = w.member.h;
            if (t.title && t.title == w.title) {
                ++hits;
                exact = found;
            }
        }
    for (auto& g : ws)
        for (auto& b : g.tabs)
            if (b.cls == t.cls && !_wcsicmp(b.path.c_str(), t.path.c_str())) {
            ++needed;
            if (b.title == t.title)
                ++identical;
        }
    if (hits == 1 && identical == 1)
        return exact;
    return count == 1 && needed == 1 ? found : nullptr;
}

RECT FitSpace(const SavedGroup& g, const RECT& work, UINT dpi) {
    LONG margin = g.vertical && g.vertical != 5 ? 0 :
        MulDiv(opt.height, dpi, 96);
    LONG w = (std::min)(work.right - work.left,
        LONG(MulDiv(g.rect.right - g.rect.left, dpi, g.dpi)));
    LONG h = (std::min)(work.bottom - work.top - margin,
        LONG(MulDiv(g.rect.bottom - g.rect.top, dpi, g.dpi)));
    LONG x = (std::max)(work.left, (std::min)(work.right - w, g.rect.left));
    LONG y = (std::max)(work.top + margin,
        (std::min)(work.bottom - h, g.rect.top));
    return {x, y, x + w, y + h};
}

bool ApplySaved(const SavedGroup& a, const Candidates& pool) {
    Group next;
    Group* slot = nullptr;
    RECT original[maxTabs]{};
    for (auto& b : a.tabs) {
        HWND h = MatchTab(b, pool, reconnect.todo);
        if (!h || next.Index(h) >= 0)
            return false;
        auto found = std::find_if(pool.begin(), pool.end(), [h](auto& w) {
            return w.member.h == h;
        });
        Info x;
        if (found == pool.end() || !Current(found->member, x))
            return false;
        if (!next.count)
            slot = FindGroup(h);
        else if (FindGroup(h) != slot || !Compatible(next.tabs[0].member.h,
            next.tabs[0].member.initial, h, x))
            return false;
        auto& t = next.tabs[next.count];
        if (slot) {
            if (slot->count != int(a.tabs.size()) || slot->sleeping ||
                slot->zoom || slot->locked)
                return false;
            auto& old = slot->tabs[slot->Index(h)];
            if (old.closed || !SameIdentity(old.member.initial, x))
                return false;
            t.member = old.member;
            t.attention = old.attention;
        } else
            t.member = {h, x};
        original[next.count] = x.rect;
        t.alias = b.alias;
        t.pinned = b.pinned;
        t.style = b.style;
        t.restore = true;
        if (next.count)
            FitBorders(t, next);
        ++next.count;
    }
    if (!slot)
        for (auto& g : groups)
            if (!g.count) {
                slot = &g;
                break;
            }
    if (!slot)
        return false;
    auto& first = next.tabs[0].member;
    MONITORINFO m{};
    m.cbSize = sizeof(m);
    if (!GetMonitorInfoW(MonitorFromWindow(first.h, MONITOR_DEFAULTTONULL), &m))
        return false;
    next.shared = FitSpace(a, m.rcWork, GetDpiForWindow(first.h));
    if (next.shared.right - next.shared.left < 160 ||
        next.shared.bottom - next.shared.top < 100)
        return false;
    next.tabList = a.vertical == 5;
    next.iconsOnly = a.vertical == 3 || a.vertical == 4;
    next.vertical = next.tabList ? 0 : next.iconsOnly ?
        a.vertical - 2 : a.vertical;
    if (next.vertical) {
        auto frame = next.shared;
        next.shared = ReserveBar(next, frame, frame, m.rcWork,
            GetDpiForWindow(first.h), false);
        if (next.shared.right - next.shared.left < 160)
            return false;
    }
    next.tabDefault = a.tabDefault;
    next.followPane = a.followPane;
    next.fixedPartner = a.fixedPartner;
    if (a.side && SplitExtent(next.shared, a.side) >=
        (Stacked(a.side) ? 300 : 480)) {
        next.splitRatio = ClampSplit(next.shared, a.splitRatio,
            GetDpiForWindow(first.h), a.side);
        const bool tiled = a.third >= 0 && SplitExtent(next.shared, 2) >=
            MulDiv(360, GetDpiForWindow(first.h), 96);
        next.rowRatio = ClampSplit(next.shared, a.rowRatio,
            GetDpiForWindow(first.h), 2);
        AssignPanes(next, next.tabs[a.fixed].member.h,
            a.side, next.tabs[a.other].member.h,
            tiled ? next.tabs[a.third].member.h : nullptr, tiled &&
            a.fourth >= 0 ? next.tabs[a.fourth].member.h : nullptr);
    }
    next.name = a.name;
    next.locked = a.locked;
    next.color = a.color;
    next.lead = next.tabs[a.selected].member.h;
    HWND fg = GetForegroundWindow();
    if (next.Index(fg) >= 0)
        next.lead = fg;
    bool firstGroup = !AnyGroups();
    if (firstGroup && !SetTimer(controller, 1, 125, nullptr))
        return false;
    for (int i = 0; i < next.count; i++) {
        auto& t = next.tabs[i];
        Info x;
        if (!Current(t.member, x) || !Request(t, next.shared)) {
            for (int j = 0; j < i; j++) {
                Info y;
                if (Current(next.tabs[j].member, y))
                    Place(next.tabs[j].member.h, original[j]);
            }
            if (firstGroup)
                KillTimer(controller, 1);
            return false;
        }
    }
    // Keep unrelated foreground windows above the group. Put followers beneath
    // the selected member without activating a restored background window.
    for (int i = 0; i < next.count; i++) {
        HWND h = next.tabs[i].member.h;
        ForgetExplorer(h);
        if (h != next.lead && h != GetForegroundWindow())
            SetWindowPos(h, next.lead, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE |
                SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
    }
    for (HWND h : {next.fixed, next.other, next.third, next.fourth}) {
        if (h && h != next.lead && h != GetForegroundWindow())
            SetWindowPos(h, next.lead, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE |
                SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS);
    }
    next.lastActive = GetTickCount64();
    *slot = std::move(next);
    for (int k = 0; k < slot->count; k++)
        reconnect.assigned.push_back(slot->tabs[k].member);
    for (auto& l : groupLabels[Id(*slot) - 1])
        l.reset();
    InvalidateRect(backs[Id(*slot) - 1].h, nullptr, FALSE);
    Wh_Log(L"restored group=%d tabs=%d", Id(*slot), slot->count);
    return true;
}

Blob lastSession;
bool protectSession = false;
std::wstring spaceStatus;
void StopSpace() {
    KillTimer(controller, 7);
    reconnect = Reconnect{};
}

void SaveSession() {
    if (AdjustingDivider() || !opt.session || protectSession || !AnyGroups() ||
        !reconnect.todo.empty() || nativeMove || sliding.h || drag.item.h)
        return;
    auto ws = CaptureSpace();
    if (ws.empty())
        return;
    auto data = EncodeSpace(ws);
    if (data == lastSession)
        return;
    if (WriteSpace(0, data)) {
        lastSession = std::move(data);
    } else
        Wh_Log(L"session save failed");
}

void CheckSpace() {
    if (reconnect.todo.empty() || menuOwner.load())
        return;
    if (GetTickCount64() >= reconnect.until) {
        if (reconnect.slot == 0)
            protectSession = true;
        spaceStatus = L"Restore timed out. Restore again to retry.";
        StopSpace();
        return;
    }
    if (menuOwner.load() || panel.h || naming.h || finder.h || nativeMove ||
        sliding.h || drag.item.h || Down(Primary()) || launch.until ||
        OverlayVisible(GetForegroundWindow()))
            return;
    Candidates pool;
    if (!EnumWindows(ScanSpace, reinterpret_cast<LPARAM>(&pool)))
        return;
    bool changed = false;
    reconnect.missing.clear();
    ExcludeAssigned(pool);
    auto& ws = reconnect.todo;
    for (size_t i = 0; i < ws.size();) {
        auto& g = ws[i];
        if (ApplySaved(g, pool)) {
            ExcludeAssigned(pool);
            ws.erase(ws.begin() + i);
            changed = true;
            continue;
        }
        ++i;
    }
    // Count only outstanding groups against remaining windows.
    for (const auto& g : ws) {
        for (auto& b : g.tabs) {
            int needed = 0;
            for (auto& pendingGroup : ws)
                for (auto& t : pendingGroup.tabs)
                    if (b.cls == t.cls && !_wcsicmp(t.path.c_str(),
                        b.path.c_str()))
                        ++needed;
            auto available = std::count_if(pool.begin(),
                pool.end(), [&](auto& w) {
                return FitsSaved(b, w);
            });
            if (available < needed && std::find(reconnect.missing.begin(),
                reconnect.missing.end(), b.path) == reconnect.missing.end())
                reconnect.missing.push_back(b.path);
        }
    }
    if (ws.empty()) {
        if (reconnect.slot == 0)
            protectSession = false;
        spaceStatus = L"Workspace restored";
        StopSpace();
    }
    if (changed)
        RefreshStrip();
}

void StartSpace(int slot) {
    auto ws = ReadSpace(slot);
    if (ws.empty()) {
        spaceStatus = L"No valid snapshot";
        return;
    }
    StopSpace();
    if (slot == 0)
        protectSession = true;
    if (!SetTimer(controller, 7, 1250, nullptr)) {
        spaceStatus = L"Could not start restore";
        return;
    }
    reconnect.todo = std::move(ws);
    reconnect.slot = slot;
    reconnect.until = GetTickCount64() + 90000;
    CheckSpace();
}

void ConfigureSession(bool startup) {
    KillTimer(controller, 8);
    if (opt.session) {
        bool occupied = false;
        auto saved = ReadSpace(0, &occupied);
        if (occupied && saved.empty()) {
            protectSession = true;
            spaceStatus = L"Last session is unreadable. Saving paused.";
        } else if (startup && !saved.empty())
            StartSpace(0);
        if (!SetTimer(controller, 8, 6000, nullptr)) {
            spaceStatus = L"Session autosave timer unavailable";
            Wh_Log(L"session timer failed error=%lu", GetLastError());
        }
    } else if (reconnect.slot == 0)
        StopSpace();
}

bool MayOpen(const std::wstring& path) {
    return LocalPath(path) && IsAppPath(path) &&
        path.find_first_of(L"\"\r\n") == std::wstring::npos &&
        path.find(L':', 2) == std::wstring::npos && ExecutableExists(path);
}

void SpaceMenu(HWND bar) {
    if (currentPopup || panel.h || naming.h || finder.h || menuOwner.load())
        return;
    EndPeek();
    POINT pt{};
    if (!GetCursorPos(&pt))
        return;
    HWND previous = GetForegroundWindow();
    for (;;) {
        PopList m;
        bool waiting = !reconnect.todo.empty();
        if (waiting) {
            std::wstring label = Slot(reconnect.slot) + L" · waiting for " +
                std::to_wstring(reconnect.todo.size()) + L" group(s)";
            MenuRow(m, 0, label.c_str(), L"",
                L"Use restored windows on the same display", true);
            if (!reconnect.missing.empty()) {
                auto& launchList = Branch(m, L"Open missing app", L"\uE8A7");
                for (size_t j = 0; j < reconnect.missing.size(); j++) {
                    auto& p = reconnect.missing[j];
                    MenuRow(launchList, 100 + UINT(j),
                        p.substr(p.find_last_of(L'\\') + 1).c_str(), L"\uE71D",
                        p.c_str(), !MayOpen(p));
                }
            }
            MenuRow(m, 50, L"Stop waiting", L"\uE711");
            PopDivider(m);
        } else if (!spaceStatus.empty())
            MenuRow(m, 0, spaceStatus.c_str(), L"", L"", true);
        if (!waiting && protectSession && opt.session)
            MenuRow(m, 52, L"Resume session saving…", L"\uE74E",
                L"Autosave paused to keep Last session");
        UINT pairId = 0;
        if (!waiting && CanReopen() && !FindGroup(previous)) {
            for (auto& t : closedTabs)
                if (t.survivor.h == previous) {
                    Info check;
                    if (!Current(t.survivor, check))
                        continue;
                    pairId = t.id;
                    MenuRow(m, 51, L"Reopen closed tab here",
                        L"\uE7A7", t.app.c_str());
                    PopDivider(m);
                    break;
                }
        }
        for (int i = 1; i <= 5; i++) {
            int slot = i % 5;
            bool occupied = false;
            auto ws = ReadSpace(slot, &occupied);
            if (!slot && !occupied)
                continue;
            auto& actions = Branch(m, Slot(slot).c_str(), L"\uE8A9");
            std::wstring detail;
            for (auto& g : ws) {
                if (!detail.empty())
                    detail += L" · ";
                detail += (g.name.empty() ? std::to_wstring(g.tabs.size()) +
                    L" tabs" : g.name);
            }
            m.back().detail = detail.empty() ?
                (occupied ? L"Unreadable or newer format" : L"Empty") :
                detail;
            MenuRow(actions, 10 + slot, L"Restore", L"\uE8A7", L"",
                ws.empty() || waiting);
            if (slot)
                MenuRow(actions, 20 + slot, occupied ?
                    L"Replace with current groups" : L"Save all groups",
                    L"\uE74E", L"", !AnyGroups() || waiting);
            if (occupied)
                MenuRow(actions, 30 + slot, L"Delete snapshot",
                    L"\uE74D", L"", waiting);
        }
        UINT cmd = ShowCompactMenu(bar, m, pt.x, pt.y, 310);
        if (!cmd || WaitForSingleObject(stopEvent, 0) != WAIT_TIMEOUT)
            break;
        if (cmd == 51 && pairId) {
            if (GetForegroundWindow() == bar && IsWindow(previous))
                SetForegroundWindow(previous);
            for (auto& t : closedTabs)
                if (t.id == pairId) {
                    Info current;
                    if (!FindGroup(previous) && t.survivor.h == previous &&
                        Current(t.survivor, current)) {
                        AddTarget dest;
                        dest.anchor = t.survivor;
                        StartReopen(bar, dest, t);
                    }
                    break;
                }
            break;
        }
        if (cmd == 52 && protectSession && opt.session && !waiting) {
            PopList confirm;
            MenuRow(confirm, 0, L"Allow replacing Last session?",
                L"", L"", true);
            MenuRow(confirm, 1, L"Cancel");
            MenuRow(confirm, 2, L"Resume session saving");
            if (ShowCompactMenu(bar, confirm, pt.x, pt.y, 240) == 2 &&
                WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT) {
                protectSession = false;
                lastSession.clear();
                spaceStatus = L"Session saving resumed";
            }
            break;
        }
        if (cmd == 50) {
            StopSpace();
            spaceStatus = L"Stopped waiting";
            break;
        }
        if (cmd >= 100 && cmd - 100 < reconnect.missing.size()) {
            auto path = reconnect.missing[cmd - 100];
            if (MayOpen(path)) {
                reconnect.until = GetTickCount64() + 90000;
                HRESULT result = ShellExecuteFromDesktop(path.c_str());
                Wh_Log(L"workspace app open hr=0x%08lX", DWORD(result));
            }
            break;
        }
        int slot = int(cmd % 10);
        if (cmd >= 10 && cmd <= 14) {
            if (GetForegroundWindow() == bar && IsWindow(previous))
                SetForegroundWindow(previous);
            StartSpace(slot);
            if (reconnect.todo.empty())
                break;
            continue;
        }
        bool occupied = false;
        if (cmd >= 20 && cmd <= 34)
            ReadSpace(slot, &occupied);
        if (occupied) {
            PopList confirm;
            auto q = (cmd >= 30 ? L"Delete " : L"Replace ") + Slot(slot) + L"?";
            MenuRow(confirm, 0, q.c_str(), L"", L"", true);
            MenuRow(confirm, 1, L"Cancel");
            MenuRow(confirm, 2, cmd >= 30 ? L"Delete snapshot" :
                L"Replace snapshot");
            if (ShowCompactMenu(bar, confirm, pt.x, pt.y, 240) != 2 ||
                WaitForSingleObject(stopEvent, 0) != WAIT_TIMEOUT)
                    break;
        }
        if (cmd >= 21 && cmd <= 24) {
            auto ws = CaptureSpace();
            bool ok = !ws.empty() && WriteSpace(slot, EncodeSpace(ws));
            spaceStatus = ok ? Slot(slot) + L" saved" :
                L"Save failed. Check unavailable windows.";
        } else if (cmd >= 30 && cmd <= 34) {
            if (WriteSpace(slot, {})) {
                if (!slot) {
                    protectSession = false;
                    lastSession = EncodeSpace(CaptureSpace());
                }
                spaceStatus = Slot(slot) + L" deleted";
            } else
                spaceStatus = L"Delete failed";
        }
    }
    if (GetForegroundWindow() == bar && IsWindow(previous))
        SetForegroundWindow(previous);
}

bool RestoringSpace() {
    return !reconnect.todo.empty();
}

void SweepMembers();
void CheckClosed();
constexpr UINT environmentNotice = WM_APP + 95;
void ResetDisplayState(Group& g) {
    g.sampled = nullptr;
    g.cachedBounds = g.cachedFrame = {};
    for (int i = 0; i < g.count; i++) {
        auto& t = g.tabs[i];
        t.motionChecked = t.wordHiddenAt = t.missingAt = 0;
        t.attempts = 0;
        t.blocked = false;
        if (t.member.h != g.lead)
            t.catchUp = true;
    }
}

// The divider is a narrow, non-activating hit surface over the shared border.
// Keep it off the desktop while a group moves, sleeps or loses focus.
HWND divider = nullptr, rowDivider = nullptr;
struct DividerDrag {
    bool row = false;
    HWND third = nullptr, fourth = nullptr;
    HWND owner = nullptr, fixed = nullptr, other = nullptr;
    RECT bounds{};
    LONG origin = 0;
    int initial = halfSplit, accepted = halfSplit;
    bool pending = false, released = false;
    int desired = halfSplit;
    ULONGLONG sent = 0;
};
DividerDrag dividerDrag;
bool dividerHot = false, horizontalDivider = false, rowHot = false;
int dividerAlpha = -1;
COLORREF dividerPaint = 0xffffffffu;

bool AdjustingDivider() {
    return dividerDrag.owner != nullptr;
}

void DividerHighlight(bool hot, bool row = false) {
    HWND handle = row ? rowDivider : divider;
    if (!handle)
        return;
    const int opacity = hot ? opt.dividerHover : opt.dividerIdle;
    // Alpha zero would make a layered window transparent to pointer input.
    const int alpha = (std::max)(1, MulDiv(opacity, 255, 100));
    const COLORREF color = opt.light ? opt.dividerLight : opt.dividerDark;
    if (row) {
        rowHot = hot;
        static int previousAlpha = -1;
        static COLORREF previousColor = 0xffffffffu;
        if (alpha != previousAlpha || previousColor != color) {
            if (SetLayeredWindowAttributes(handle, 0,
                static_cast<BYTE>(alpha), LWA_ALPHA))
                previousAlpha = alpha;
            previousColor = color;
            InvalidateRect(handle, nullptr, FALSE);
        }
        return;
    }
    dividerHot = hot;
    if (alpha == dividerAlpha && dividerPaint == color)
        return;
    if (SetLayeredWindowAttributes(divider, 0,
        static_cast<BYTE>(alpha), LWA_ALPHA))
        dividerAlpha = alpha;
    dividerPaint = color;
    InvalidateRect(divider, nullptr, FALSE);
}

void HideRows() {
    if (rowDivider && IsWindowVisible(rowDivider))
        ShowWindow(rowDivider, SW_HIDE);
    if (rowHot)
        DividerHighlight(false, true);
}

// All outer strip corners use ShapeBar. Only pane junctions need backing.
// These small windows sit below the native frames, outside the input path.
struct Junctions {
    RECT boxes[5]{};
    int count = 0;
};
Junctions SplitJunctions(const Group& g, UINT dpi, RECT f) {
    Junctions out;
    const LONG d = CornerDepth(dpi) + 2;
    if (!g.fixed || f.right - f.left < 4 * d || f.bottom - f.top < 4 * d)
        return out;
    const LONG x = DividerCoordinate(g);
    if (Stacked(g.fixedSide)) {
        if (x < f.top + d || x > f.bottom - d)
            return out;
        out.boxes[out.count++] = {f.left, x - d, f.left + d, x + d};
        out.boxes[out.count++] = {f.right - d, x - d, f.right, x + d};
        return out;
    }
    if (x < f.left + d || x > f.right - d)
        return out;
    out.boxes[out.count++] = {x - d, f.top, x + d, f.top + d};
    out.boxes[out.count++] = {x - d, f.bottom - d, x + d, f.bottom};
    if (!g.third)
        return out;
    const LONG y = g.shared.top + SplitWidth(SplitExtent(g.shared, 2),
        g.rowRatio);
    if (y < f.top + d || y > f.bottom - d)
        return out;
    out.boxes[out.count++] = {x - d, y - d, x + d, y + d};
    if (g.fourth || g.fixedSide > 0)
        out.boxes[out.count++] = {f.left, y - d, f.left + d, y + d};
    if (g.fourth || g.fixedSide < 0)
        out.boxes[out.count++] = {f.right - d, y - d, f.right, y + d};
    return out;
}

void HideJunctions(Passive& b) {
    for (HWND h : b.joints)
        if (h && IsWindowVisible(h))
            ShowWindow(h, SW_HIDE);
}

HWND CreateJoint() {
    HWND h = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT |
        WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, L"Nami.WindowTabs.Divider",
        L"Window Tabs junction", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
        GetModuleHandleW(nullptr), nullptr);
    if (h && !SetLayeredWindowAttributes(h, 0, 255, LWA_ALPHA)) {
        DestroyWindow(h);
        return nullptr;
    }
    return h;
}

void PositionJunctions(const Group& g, HWND anchor, UINT dpi, RECT frame) {
    auto& surface = backs[Id(g) - 1];
    if (!InSplit(g, anchor) || g.zoom || g.sleeping || (surface.h == strip &&
        (nativeMove || sliding.h)) || !IsWindowVisible(surface.h)) {
        HideJunctions(surface);
        return;
    }
    // Derive the perimeter from the native frames. The cached whole
    // frame can include invisible borders from the focused pane.
    RECT perimeter{LONG_MIN, LONG_MIN, LONG_MAX, LONG_MAX};
    for (HWND peer : {g.fixed, g.other, g.third, g.fourth}) {
        if (!peer)
            continue;
        int k = g.Index(peer);
        DWORD pid = 0, cloak = 0;
        RECT rect{};
        if (k < 0 || g.tabs[k].closed || g.tabs[k].unavailable ||
            GetWindowThreadProcessId(peer, &pid) != g.tabs[k].member.initial.tid
            || pid != g.tabs[k].member.initial.pid || IsIconic(peer) ||
            IsZoomed(peer) || !IsWindowVisible(peer) ||
            FAILED(DwmGetWindowAttribute(peer, DWMWA_CLOAKED, &cloak,
            sizeof(cloak))) || cloak || FAILED(DwmGetWindowAttribute(peer,
            DWMWA_EXTENDED_FRAME_BOUNDS, &rect, sizeof(rect)))) {
            HideJunctions(surface);
            return;
        }
        const auto& t = g.tabs[k];
        const int column = Stacked(t.pane) ? 0 : t.pane;
        const int row = Stacked(t.pane) ? t.pane : t.rowSide;
        if (column <= 0)
            perimeter.left = (std::max)(perimeter.left, rect.left);
        if (column >= 0)
            perimeter.right = (std::min)(perimeter.right, rect.right);
        if (row <= 0)
            perimeter.top = (std::max)(perimeter.top, rect.top);
        if (row >= 0)
            perimeter.bottom = (std::min)(perimeter.bottom, rect.bottom);
    }
    if (perimeter.left >= perimeter.right || perimeter.top >= perimeter.bottom
        || perimeter.left == LONG_MIN || perimeter.top == LONG_MIN ||
        perimeter.right == LONG_MAX || perimeter.bottom == LONG_MAX) {
        HideJunctions(surface);
        return;
    }
    frame = perimeter;
    HWND behind = anchor;
    int remaining = g.fourth ? 3 : g.third ? 2 : 1;
    for (int n = 0; remaining && n < 64; ++n) {
        behind = GetWindow(behind, GW_HWNDNEXT);
        if (!behind)
            break;
        if (InSplit(g, behind))
            --remaining;
    }
    if (remaining) {
        HideJunctions(surface);
        return;
    }
    auto layout = SplitJunctions(g, dpi, frame);
    const COLORREF color = StripSurface(g);
    const bool repaint = color != surface.jointColor;
    surface.jointColor = color;
    for (int i = 0; i < 5; ++i) {
        HWND& h = surface.joints[i];
        if (i >= layout.count) {
            if (h && IsWindowVisible(h))
                ShowWindow(h, SW_HIDE);
            continue;
        }
        if (!h)
            h = CreateJoint();
        if (!h)
            continue;
        RECT old{}, b = layout.boxes[i];
        if (!IsWindowVisible(h) || !GetWindowRect(h, &old) ||
            !EqualRect(&b, &old) || GetWindow(h, GW_HWNDPREV) != behind) {
            if (!SetWindowPos(h, behind, b.left, b.top, b.right - b.left,
                b.bottom - b.top, SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                SWP_SHOWWINDOW)) {
                HideJunctions(surface);
                return;
            }
        }
        if (repaint)
            InvalidateRect(h, nullptr, FALSE);
        behind = h;
    }
}

void HideHandles() {
    HideRows();
    if (!divider)
        return;
    if (AdjustingDivider())
        KillTimer(divider, 1);
    dividerDrag = {};
    DividerHighlight(false);
    if (IsWindowVisible(divider))
        ShowWindow(divider, SW_HIDE);
}

void HideDivider() {
    for (auto& b : backs)
        if (b.h && b.h == strip)
            HideJunctions(b);
    HideHandles();
}

RECT DividerBounds(const Group& g, UINT dpi) {
    const LONG pad = MulDiv(10, dpi, 96);
    const LONG size = (std::max)(3L, LONG(MulDiv(opt.dividerWidth, dpi, 96)));
    const LONG edge = DividerCoordinate(g) - size / 2;
    if (Stacked(g.fixedSide))
        return {g.shared.left + pad, edge, g.shared.right - pad, edge + size};
    return {edge, g.shared.top + pad, edge + size, g.shared.bottom - pad};
}

RECT RowDividerBounds(const Group& g, UINT dpi) {
    const LONG pad = MulDiv(10, dpi, 96);
    const LONG size = (std::max)(3L, LONG(MulDiv(opt.dividerWidth, dpi, 96)));
    LONG y = g.shared.top + SplitWidth(SplitExtent(g.shared, 2),
        g.rowRatio) - size / 2;
    RECT r{g.shared.left + pad, y, g.shared.right - pad, y + size};
    if (!g.fourth) {
        if (g.fixedSide < 0)
            r.left = DividerCoordinate(g) + size / 2;
        else
            r.right = DividerCoordinate(g) - size / 2;
    }
    return r;
}

void PositionDivider(Group& g) {
    if (strip && backs[Id(g) - 1].seam != SeamPosition(g, strip))
        ShapeBar(strip);
    PositionJunctions(g, displayed, scale, g.cachedFrame);
    if (!divider)
        return;
    if (g.locked || !InSplit(g, displayed)) {
        HideHandles();
        return;
    }
    const int a = g.Index(g.fixed), b = g.Index(g.other);
    if (!g.fixed || a < 0 || b < 0 || a == b || g.zoom || g.sleeping ||
        g.tabs[a].unavailable || g.tabs[b].unavailable || g.tabs[a].closed ||
        g.tabs[b].closed || !InSplit(g, displayed) || displayed !=
        GetForegroundWindow() || IsIconic(g.fixed) || IsIconic(g.other) ||
        nativeMove || sliding.h || !IsWindowVisible(strip)) {
        HideDivider();
        return;
    }
    if (g.third && rowDivider) {
        for (HWND h : {g.third, g.fourth}) {
            if (!h)
                continue;
            int k = g.Index(h);
            if (k < 0 || g.tabs[k].unavailable || g.tabs[k].closed ||
                IsIconic(h)) {
                HideDivider();
                return;
            }
        }
        RECT row = RowDividerBounds(g, scale), prior{};
        DividerHighlight(rowHot, true);
        if (row.right <= row.left)
            HideRows();
        else if (!IsWindowVisible(rowDivider) ||
            !GetWindowRect(rowDivider, &prior) || !EqualRect(&row, &prior) ||
            BehindMember(rowDivider, displayed)) {
            if (!SetWindowPos(rowDivider, BelowStrip(strip), row.left,
                row.top, row.right - row.left, row.bottom - row.top,
                SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW))
                HideRows();
        }
    } else
        HideRows();
    horizontalDivider = Stacked(g.fixedSide);
    DividerHighlight(dividerHot);
    RECT bounds = DividerBounds(g, scale);
    RECT old{};
    if (bounds.bottom <= bounds.top || bounds.right <= bounds.left) {
        HideDivider();
        return;
    }
    if (IsWindowVisible(divider) && GetWindowRect(divider, &old) &&
        EqualRect(&old, &bounds) && !BehindMember(divider, displayed))
        return;
    if (!SetWindowPos(divider, BelowStrip(strip), bounds.left, bounds.top,
        bounds.right - bounds.left, bounds.bottom - bounds.top,
        SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW))
        HideDivider();
}

bool UsesDivider(const Tab& t, bool row) {
    return row ? t.rowSide != 0 : t.pane != 0;
}

// Validate participating panes before issuing any moves. Roll back submitted requests
// on failure, so geometry and the saved proportion always describe one layout.
bool SetSplitRatio(Group& g, int ratio, bool row = false) {
    if (row && !g.third)
        return false;
    int& current = row ? g.rowRatio : g.splitRatio;
    if (!g.fixed || g.locked || g.zoom || g.sleeping || ratio < minSplit ||
        ratio > splitUnit - minSplit)
        return false;
    if (ratio == current)
        return true;
    for (int i = 0; i < g.count; ++i) {
        if (!UsesDivider(g.tabs[i], row))
            continue;
        Info info;
        if (!MotionLive(g.tabs[i], info) || !CanFollow(g.tabs[i], info) ||
            info.dpi != scale)
            return false;
    }
    if (g.Index(GetForegroundWindow()) < 0)
        return false;
    for (int i = 0; i < g.count; ++i) {
        auto& t = g.tabs[i];
        (row ? t.rowRatio : t.splitRatio) = ratio;
        // Full-size tabs and unsplit columns have no edge on this divider.
        if (!UsesDivider(t, row))
            continue;
        if (!Request(t, g.shared)) {
            (row ? t.rowRatio : t.splitRatio) = current;
            for (int j = 0; j < i; ++j) {
                auto& previous = g.tabs[j];
                (row ? previous.rowRatio : previous.splitRatio) = current;
                if (UsesDivider(previous, row))
                    previous.catchUp = !Request(previous, g.shared);
            }
            return false;
        }
    }
    current = ratio;
    g.sampled = nullptr;
    return true;
}

bool DividerArrived(const Group& g, bool row) {
    for (int i = 0; i < g.count; ++i) {
        const auto& t = g.tabs[i];
        if (!UsesDivider(t, row))
            continue;
        RECT actual{}, expected = OuterAt(t, g.shared);
        if (!GetWindowRect(t.member.h, &actual) ||
            !EqualRect(&actual, &expected))
            return false;
    }
    return true;
}

void FinishDivider() {
    if (!AdjustingDivider())
        return;
    KillTimer(divider, 1);
    dividerDrag = {};
    DividerHighlight(false);
    if (rowHot)
        DividerHighlight(false, true);
    RefreshStrip();
}

void PollDivider() {
    auto& d = dividerDrag;
    if (!d.owner)
        return;
    auto g = FindGroup(d.owner);
    if (!g || g->fixed != d.fixed || g->other != d.other || g->third != d.third
        || g->fourth != d.fourth || g->locked || g->zoom || g->sleeping ||
        !EqualRect(&g->shared, &d.bounds) || GetForegroundWindow() != d.owner ||
        nativeMove || sliding.h || OverlayVisible(d.owner)) {
        HideDivider();
        return;
    }
    if (Down(VK_ESCAPE)) {
        SetSplitRatio(*g, d.initial, d.row);
        FinishDivider();
        return;
    }
    if (!d.released) {
        POINT pt{};
        if (!GetCursorPos(&pt)) {
            FinishDivider();
            return;
        }
        const int axis = d.row ? 2 : g->fixedSide;
        const LONG extent = SplitExtent(d.bounds, axis);
        const LONG delta = (Stacked(axis) ? pt.y : pt.x) - d.origin;
        d.desired = delta ? ClampSplit(d.bounds, d.initial + MulDiv(delta,
            splitUnit, extent), scale, axis) : d.initial;
        d.released = !Down(Primary());
    }
    // Keep only the latest pointer position while native resize messages are queued.
    if (d.pending) {
        if (!DividerArrived(*g, d.row)) {
            if (GetTickCount64() - d.sent < 250)
                return;
            // An application may insist on a larger minimum size.
            SetSplitRatio(*g, d.accepted, d.row);
            FinishDivider();
            return;
        }
        d.pending = false;
        d.accepted = d.row ? g->rowRatio : g->splitRatio;
    }
    if ((d.row ? g->rowRatio : g->splitRatio) == d.desired) {
        if (d.released)
            FinishDivider();
        return;
    }
    if (!SetSplitRatio(*g, d.desired, d.row)) {
        FinishDivider();
        return;
    }
    d.pending = true;
    d.sent = GetTickCount64();
    PositionDivider(*g);
}

void BeginDivider(bool reset, bool row = false) {
    if (AdjustingDivider())
        return;
    auto g = FindGroup(displayed);
    POINT pt{};
    if (!g || !g->fixed || !g->other || g->zoom || g->locked || g->sleeping ||
        displayed != GetForegroundWindow() || !InSplit(*g, displayed) ||
        (row && !g->third) || SplitExtent(g->shared, g->fixedSide) <= 0 ||
        nativeMove || sliding.h || drag.item.h || menuOwner.load() ||
        naming.h || panel.h || finder.h || !GetCursorPos(&pt) ||
        !DividerArrived(*g, row) || !SetTimer(divider, 1, 16, nullptr))
        return;
    EndPeek();
    auto& d = dividerDrag;
    d.owner = displayed;
    d.fixed = g->fixed;
    d.other = g->other;
    d.bounds = g->shared;
    d.third = g->third;
    d.fourth = g->fourth;
    d.row = row;
    d.origin = (row || Stacked(g->fixedSide)) ? pt.y : pt.x;
    d.initial = d.accepted = row ? g->rowRatio : g->splitRatio;
    d.released = reset;
    d.desired = reset ? halfSplit : d.initial;
    DividerHighlight(true, row);
    if (reset)
        PollDivider();
}

LRESULT CALLBACK DividerProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (h != divider && h != rowDivider) {
        if (msg == WM_NCHITTEST)
            return HTTRANSPARENT;
        if (msg == WM_ERASEBKGND)
            return 1;
        if (msg == WM_PAINT) {
            PAINTSTRUCT ps{};
            HDC dc = BeginPaint(h, &ps);
            for (const auto& b : backs)
                for (HWND joint : b.joints)
                    if (joint == h)
                        Fill(dc, ps.rcPaint, b.jointColor);
            EndPaint(h, &ps);
            return 0;
        }
        return DefWindowProcW(h, msg, wp, lp);
    }
    const bool row = h == rowDivider;
    switch (msg) {
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr,
                MAKEINTRESOURCEW((row || horizontalDivider) ? 32645 : 32644)));
            return TRUE;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC dc = BeginPaint(h, &ps);
            Fill(dc, ps.rcPaint, opt.light ? opt.dividerLight :
                opt.dividerDark);
            EndPaint(h, &ps);
            return 0;
        }
        case WM_MOUSEMOVE:
            if (!(row ? rowHot : dividerHot)) {
                TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, h, 0};
                TrackMouseEvent(&track);
                DividerHighlight(true, row);
            }
            return 0;
        case WM_MOUSELEAVE:
            if (!AdjustingDivider())
                DividerHighlight(false, row);
            return 0;
        case WM_LBUTTONDOWN:
            BeginDivider(false, row);
            return 0;
        case WM_LBUTTONDBLCLK:
            BeginDivider(true, row);
            return 0;
        case WM_LBUTTONUP:
        case WM_TIMER:
            PollDivider();
            return 0;
        case WM_CANCELMODE:
            FinishDivider();
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

LRESULT CALLBACK StripProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (h == controller && msg == WM_QUERYENDSESSION) {
        RestoreSessionShadows();
        return TRUE;
    }
    if (h == controller && msg == WM_ENDSESSION) {
        if (wp)
            RestoreSessionShadows();
        else
            sessionEnding = false;
        return 0;
    }
    if (h == controller && msg == WM_TIMER && wp == closeRestoreTimer) {
        PollCloseRestore();
        return 0;
    }
    if (prepared.group && (msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN ||
        msg == WM_MBUTTONDOWN || msg == environmentNotice ||
        msg == WM_CANCELMODE))
        CancelPreparedSwitch();
    if (h == controller && msg == WM_TIMER && wp == 1 && AdjustingDivider())
        return 0;
    if (h == controller && msg == fileHoverNotice) {
        fileSamplePosted = false;
        if (oleSurface)
            PollDataHover();
        return 0;
    }
    if (h == controller && msg == WM_TIMER && wp == switchTimer) {
        if (sliding.h || nativeMove || drag.item.h || menuOwner.load() ||
            panel.h || naming.h || finder.h) {
            CancelPreparedSwitch();
            return 0;
        }
        HWND target = ReadySwitch();
        if (!target)
            return 0;
        auto group = FindGroup(target);
        if (!group)
            return 0;
        FocusStripMember(*group, target, false, true);
        if (GetForegroundWindow() == target && mark.h &&
            FindGroup(mark.h) == group) {
            mark = Member{};
            InvalidateRect(strip, nullptr, FALSE);
        }
        return 0;
    }
    if (h == controller && (msg == WM_DISPLAYCHANGE || (msg == WM_SETTINGCHANGE
        && wp == SPI_SETWORKAREA) || (msg == WM_POWERBROADCAST &&
        (wp == PBT_APMRESUMEAUTOMATIC || wp == PBT_APMRESUMESUSPEND)))) {
        // Defer work until after Windows finishes the synchronous notification.
        PostMessageW(h, environmentNotice, 0, 0);
        if (msg == WM_POWERBROADCAST)
            return TRUE;
    }
    if (h == controller && msg == environmentNotice) {
        HideDivider();
        EndPeek();
        StopNativeTracking();
        EndSlide();
        CancelDrag();
        StopFileHover();
        heldDrag = {};
        closeDown = undoDown = nullptr;
        pressX = revealX = false;
        hotClose = hover = -1;
        Playback::down = {};
        for (auto& b : Playback::buttons)
            b = Playback::Buttons{};
        for (auto& b : backs) {
            b.down = nullptr;
            b.nearX = b.downX = false;
            b.hot = b.over = -1;
            if (b.h)
                InvalidateRect(b.h, nullptr, FALSE);
        }
        for (auto& group : groups)
            if (group.count)
                ResetDisplayState(group);
        nextThemeCheck = 0;
        tintDirty = true;
        PostMessageW(h, focusNotice, 0, 0);
        return 0;
    }
    if (h == controller && Attention::registered && msg == Attention::message) {
        // HSHELL_FLASH = HSHELL_HIGHBIT | HSHELL_REDRAW. Ignore ordinary redraws.
        if (wp == HSHELL_FLASH)
            Attention::flash(reinterpret_cast<HWND>(lp));
        else if (wp == HSHELL_WINDOWACTIVATED || wp == HSHELL_RUDEAPPACTIVATED)
            Attention::acknowledge(GetForegroundWindow());
        return 0;
    }
    if (h == controller && (msg == WM_SETTINGCHANGE ||
        msg == WM_DWMCOLORIZATIONCOLORCHANGED || msg == WM_THEMECHANGED ||
        msg == WM_DWMCOMPOSITIONCHANGED)) {
        if ((msg == WM_SETTINGCHANGE && wp == SPI_SETDESKWALLPAPER) ||
            msg == WM_DWMCOLORIZATIONCOLORCHANGED)
            tintDirty = true;
        nextThemeCheck = 0;
        for (auto& b : backs)
            if (b.h) {
                InvalidateRect(b.h, nullptr, FALSE);
            }
        PostMessageW(controller, focusNotice, 0, 0);
    }
    if (naming.h && h == naming.bar) {
        if (msg == WM_MOUSEACTIVATE)
            return MA_ACTIVATE;
        if (msg == WM_CTLCOLOREDIT && reinterpret_cast<HWND>(lp) == naming.h) {
            HDC dc = reinterpret_cast<HDC>(wp);
            SetTextColor(dc, PanelInk());
            SetBkColor(dc, PanelField());
            SetDCBrushColor(dc, PanelField());
            return reinterpret_cast<LRESULT>(GetStockObject(DC_BRUSH));
        }
        if (msg == WM_COMMAND && HIWORD(wp) == EN_KILLFOCUS &&
            reinterpret_cast<HWND>(lp) == naming.h)
            PostMessageW(h, WM_APP + 86, 0, lp);
        if (msg == WM_APP + 86 && reinterpret_cast<HWND>(lp) == naming.h &&
            GetFocus() != naming.h) {
            FinishName(false, false);
            return 0;
        }
        if (msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN ||
            msg == WM_MBUTTONDOWN) {
            FinishName(false, true);
            return 0;
        }
    }

    if (peek.item && (msg == WM_LBUTTONDOWN || msg == WM_RBUTTONDOWN ||
        msg == WM_MBUTTONDOWN || msg == WM_MOUSEWHEEL ||
        (msg == WM_MOUSELEAVE && peek.bar == h)))
            EndPeek();
    if (msg == WM_CANCELMODE && menuOwner.load() == h && !currentPopup)
        EndMenu();
    if (msg == WM_LBUTTONDOWN || msg == WM_CANCELMODE ||
        (msg == WM_MOUSELEAVE && undoDown == h))
        undoDown = nullptr;
    if (h != hint && h != controller && (msg == WM_LBUTTONDOWN ||
        (msg == WM_LBUTTONUP && undoDown))) {
        auto b = Background(h);
        HWND anchor = b ? b->anchor : displayed;
        auto group = FindGroup(anchor);
        RECT r{};
        if (group && GetClientRect(h, &r)) {
            int hit = PointOnBar(*group, r.right, r.bottom, b ? b->dpi : scale,
                anchor, LOWORD(lp), HIWORD(lp)).index;
            if (msg == WM_LBUTTONUP) {
                bool clicked = undoDown == h && hit == -7;
                undoDown = nullptr;
                if (clicked)
                    ReopenTab(h, *group, anchor);
                return 0;
            }
            if (hit == -7) {
                TrackBar(h);
                undoDown = h;
                return 0;
            }
        }
    }
    if (h != hint && msg == WM_NCHITTEST) {
        RECT bounds{};
        auto b = Background(h);
        auto g = FindGroup(b ? b->anchor : displayed);
        if (g && g->vertical && GetWindowRect(h, &bounds)) {
            int x = static_cast<short>(LOWORD(lp)), tail =
                CornerDepth(b ? b->dpi : scale);
            if (g->vertical == 1 ? x >= bounds.right - tail : x <
                bounds.left + tail)
                return HTTRANSPARENT;
        }
        // The last solid pixel and the tapered corners are decorative.
        if (g && !g->vertical && GetWindowRect(h, &bounds) &&
            static_cast<short>(HIWORD(lp)) >= bounds.bottom -
            CornerDepth(b ? b->dpi : scale) - 1)
            return HTTRANSPARENT;
    }
    if (msg == WM_MOUSEMOVE && sliding.h && h == strip &&
        !sliding.awaitingFocus) {
        Slide(true);
        return 0;
    }
    if (h != hint && h != controller && (msg == WM_MOUSEMOVE ||
        msg == WM_MOUSELEAVE)) {
        auto b = Background(h);
        auto group = FindGroup(b ? b->anchor : displayed);
        if (group && group->iconsOnly && !sliding.h && !drag.item.h &&
            !naming.h && !menuOwner.load()) {
            bool expand = msg == WM_MOUSEMOVE;
            if (expand != group->expanded && !nativeMove) {
                ExpandSidebar(*group, expand, b ? b->dpi : scale);
                if (expand && group->expanded)
                    TrackBar(h);
                PostMessageW(controller, focusNotice, 0, 0);
            }
        }
    }
    if (msg == WM_SIZE && h != hint && (h == strip || Background(h))) {
        static bool shaping = false;
        if (!shaping) {
            shaping = true;
            ShapeBar(h);
            shaping = false;
            InvalidateRect(h, nullptr, FALSE);
        }
    }
    if (h != hint && h != controller && (msg == WM_SETCURSOR || msg ==
        WM_MOUSEACTIVATE || msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK)) {
        int edge = BarGrip(h);
        if (edge) {
            if (msg == WM_SETCURSOR) {
                ResizeCursor(edge);
                return TRUE;
            }
            if (msg == WM_MOUSEACTIVATE)
                return Background(h) && HIWORD(lp) == WM_LBUTTONDOWN ?
                    MA_ACTIVATE : MA_NOACTIVATE;
            if (!sliding.h) {
                auto b = Background(h);
                HWND anchor = b ? b->anchor : displayed;
                auto g = FindGroup(anchor);
                if (g) {
                    FocusStripMember(*g, anchor, true);
                    if (sliding.h == anchor) {
                        sliding.edge = edge;
                        ResizeCursor(edge);
                    }
                }
            }
            return 0;
        }
    }
    if (h != hint && h != controller) {
        if (Playback::down.bar == h && (msg == WM_CANCELMODE ||
            msg == WM_CAPTURECHANGED || msg == WM_DESTROY)) {
            Playback::down = {};
            if (GetCapture() == h)
                ReleaseCapture();
        }
        if (msg == WM_LBUTTONUP && Playback::down.bar == h) {
            auto button = Playback::down;
            Playback::down = {};
            auto at = Playback::hit(h, {short(LOWORD(lp)), short(HIWORD(lp))});
            bool valid = GetCapture() == h && at.item == button.item &&
                at.pid == button.pid && at.muted == button.muted;
            if (GetCapture() == h)
                ReleaseCapture();
            if (valid)
                Playback::click(button);
            return 0;
        }
        if ((msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK) && !sliding.h) {
            auto button = Playback::hit(h, {short(LOWORD(lp)),
                short(HIWORD(lp))});
            if (button.item) {
                EndPeek();
                SetCapture(h);
                if (GetCapture() == h)
                    Playback::down = button;
                return 0;
            }
        }
        if (msg == WM_SETCURSOR || msg == WM_MOUSEMOVE ||
            msg == WM_MOUSELEAVE) {
            POINT pt{};
            bool hot = msg != WM_MOUSELEAVE && GetCursorPos(&pt) &&
                ScreenToClient(h, &pt) && Playback::hit(h, pt).item;
            if (msg == WM_SETCURSOR && hot) {
                SetCursor(LoadCursorW(nullptr, MAKEINTRESOURCEW(32649)));
                return TRUE;
            }
            if (msg != WM_SETCURSOR) {
                static HWND hotBar = nullptr;
                if (hotBar == h && !hot) {
                    hotBar = nullptr;
                    InvalidateRect(h, nullptr, FALSE);
                }
                if (hot && hotBar != h) {
                    hotBar = h;
                    InvalidateRect(h, nullptr, FALSE);
                }
            }
        }
    }
    if (msg == WM_LBUTTONDBLCLK) {
        auto b = Background(h);
        HWND anchor = b ? b->anchor : displayed;
        auto g = FindGroup(anchor);
        if (!g || h == hint)
            return 0;
        RECT rect{};
        GetClientRect(h, &rect);
        int hit = PointOnBar(*g, rect.right, rect.bottom, b ? b->dpi : scale,
            anchor, LOWORD(lp), HIWORD(lp)).index;
        if (hit == -1 && LOWORD(lp) < rect.right) {
            EndSlide();
            CancelDrag();
            BarDouble(*g, anchor, (wp & MK_SHIFT) != 0);
        }
        return 0;
    }
    if (auto b = Background(h))
        return PassiveInput(*b, h, msg, wp, lp);
    if (h == hint && msg == WM_PAINT) {
        PaintHint(h);
        return 0;
    }
    if (h == hint && msg == WM_NCHITTEST)
        return HTTRANSPARENT;
    switch (msg) {
        case focusNotice:
            if (!panel.h && !naming.h && !menuOwner.load() &&
                !sliding.h && !drag.item.h)
                RefreshStrip();
            return 0;
        case slideNotice:
            if (h == controller && sliding.h &&
                reinterpret_cast<HWND>(lp) == sliding.h) {
                sliding.queued = false;
                if (sliding.pending)
                    Slide();
            }
            return 0;
        case motionNotice:
            if (h == controller && nativeMove &&
                reinterpret_cast<HWND>(lp) == nativeMove) {
                motionQueued = false;
                if (!sliding.h && displayed == nativeMove &&
                    GetForegroundWindow() == nativeMove)
                    if (auto group = FindGroup(nativeMove))
                        TrackNative(*group, nativeMove);
            }
            return 0;
        case moveNotice: {
            HWND item = reinterpret_cast<HWND>(lp);
            if (wp == EVENT_SYSTEM_MOVESIZESTART &&
                item == GetForegroundWindow() && FindGroup(item)) {
                if (displayed != item)
                    RefreshStrip();
                if (displayed == item)
                    StartNativeTracking(item);
            }
            if (wp == EVENT_SYSTEM_MOVESIZEEND && item == nativeMove)
                FollowDrag(true);
            if (wp == EVENT_SYSTEM_MOVESIZESTART && !drag.item.h && item ==
                GetForegroundWindow() && Down(Primary()) && !FindGroup(item)) {
                BeginDrag(item, false);
                if (drag.item.h)
                    Wh_Log(L"move start %ls", drag.item.initial.app.c_str());
            } else if (wp == EVENT_SYSTEM_MOVESIZEEND &&
                item == drag.item.h && !drag.tab)
                PollDrag(true);
            return 0;
        }
        case WM_RBUTTONUP: {
            auto g = FindGroup(displayed);
            if (!g || sliding.h || drag.item.h)
                return 0;
            RECT r{};
            GetClientRect(h, &r);
            int i = PointOnBar(*g, r.right, r.bottom, scale, displayed,
                LOWORD(lp), HIWORD(lp)).index;
            CancelDrag();
            closeDown = nullptr;
            TabPopup(h, *g, i >= 0 ? i : g->Index(displayed), i < 0);
            return 0;
        }
        case WM_MOUSEWHEEL: {
            auto g = FindGroup(displayed);
            if (!g || !opt.wheel || sliding.h || drag.item.h || closeDown ||
                displayed != GetForegroundWindow())
                return 0;
            int delta = GET_WHEEL_DELTA_WPARAM(wp);
            if ((delta < 0) != (wheelDelta < 0))
                wheelDelta = 0;
            wheelDelta += delta;
            if (std::abs(wheelDelta) >= WHEEL_DELTA) {
                wheelDelta %= WHEEL_DELTA;
                Cycle(*g, delta > 0 ? -1 : 1);
            }
            return 0;
        }
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
            PaintStrip(h);
            return 0;
        case WM_TIMER:
            if (h == controller && wp == fileHoverTimer) {
                if (oleSurface)
                    PollDataHover();
                return 0;
            }
            if (wp == 1 && naming.h) {
                if (!FindGroup(naming.item) ||
                    !IsWindowVisible(naming.bar) || GetFocus() != naming.h ||
                    OverlayVisible(GetForegroundWindow()))
                    FinishName(false, false);
                return 0;
            }
            if (wp == 1 && nativeMove && !sliding.h) {
                // Timer 3 and location events already track the active group.
                // Keep the normal refresh for DPI/zoom changes and overlays.
                auto g = FindGroup(nativeMove);
                if (g && displayed == nativeMove &&
                    GetForegroundWindow() == nativeMove && !g->zoom &&
                    !IsZoomed(nativeMove) && !IsIconic(nativeMove) &&
                    GetDpiForWindow(nativeMove) == scale &&
                    IsWindowVisible(strip) && !OverlayVisible(nativeMove))
                    return 0;
            }
            if (wp == 1 && !menuOwner.load() && !sliding.h) {
                if (oleSurface) {
                    PollDataHover();
                    if (oleSurface)
                        return 0;
                }
                SweepMembers();
                CheckClosed();
                CheckLaunch();
                CheckExplorer();
                CheckNative();
                CheckDesktopReturn();
                RefreshStrip();
                PollDataHover();
                Playback::poll();
                RefreshContentIcon();
                PollPeek();
            }
            if (wp == 6) {
                if (!AnyGroups() && !finder.h && !menuOwner.load())
                    CheckExplorer();
                bool waiting = false;
                for (auto& f : fresh)
                    if (f.h && GetTickCount64() < f.until)
                        waiting = true;
                if (AnyGroups() || !waiting) {
                    KillTimer(controller, 6);
                    seedTimer = false;
                }
            }
            if (wp == 2)
                PollDrag();
            if (wp == 3 && nativeMove)
                FollowDrag();
            if (wp == 4)
                Slide();
            if (wp == 9) {
                if (!launch.until || !launch.target.reopen.id ||
                    launch.target.count)
                    KillTimer(controller, 9);
                else if (!menuOwner.load() && !AnyGroups())
                    CheckLaunch();
            }
            if (wp == 7)
                CheckSpace();
            if (wp == 8 && !menuOwner.load() && !naming.h && !panel.h)
                SaveSession();
            return 0;
        case WM_CANCELMODE:
            pressX = false;
            if (!sliding.awaitingFocus && !sliding.finishing &&
                !Down(Primary()))
                EndSlide();
            closeDown = nullptr;
            CancelDrag();
            return 0;
        case WM_MOUSELEAVE:
            pressX = revealX = false;
            closeDown = nullptr;
            hotClose = -1;
            if (!drag.tab)
                pressed = nullptr;
            hover = -1;
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        case WM_MOUSEMOVE:
        case WM_LBUTTONUP:
        case WM_MBUTTONDOWN:
        case WM_LBUTTONDOWN: {
            RECT r{};
            GetClientRect(h, &r);
            auto p = FindGroup(displayed);
            if (!p)
                return 0;
            if (sliding.h) {
                if (msg == WM_LBUTTONUP)
                    Slide();
                return 0;
            }
            auto row = RowFor(*p, r.right);
            int x = LOWORD(lp);
            auto point = PointOnBar(*p, r.right, r.bottom, scale,
                displayed, x, HIWORD(lp));
            int i = point.index;
            if (msg == WM_MOUSEMOVE && revealX != point.reveal) {
                revealX = point.reveal;
                TrackBar(h);
                InvalidateRect(h, nullptr, FALSE);
            }
            if (msg == WM_LBUTTONUP && pressX) {
                pressX = false;
                if (i == -4 && displayed == GetForegroundWindow())
                    GroupX(*p, displayed);
                return 0;
            }
            if (msg == WM_LBUTTONDOWN && i == -4 && revealX &&
                displayed == GetForegroundWindow()) {
                CancelDrag();
                closeDown = nullptr;
                pressX = true;
                TrackBar(h);
                return 0;
            }
            bool close = i >= 0 && !p->tabs[i].pinned && point.cross &&
                !p->tabs[i].unavailable;
            if (msg == WM_MOUSEMOVE && hotClose != (close ? i : -1)) {
                hotClose = close ? i : -1;
                InvalidateRect(h, nullptr, FALSE);
            }
            if (msg == WM_LBUTTONUP && closeDown) {
                HWND saved = closeDown;
                closeDown = nullptr;
                if (close && saved == p->tabs[i].member.h)
                    CloseTab(*p, i);
                return 0;
            }
            if (msg == WM_LBUTTONDOWN) {
                closeDown = nullptr;
                if (AddMarkedWindow(*p, i, wp)) {
                    pressed = nullptr;
                    return 0;
                }
                if (displayed != GetForegroundWindow()) {
                    if (i >= 0 || i == -1)
                        FocusStripMember(*p, i >= 0 ? p->tabs[i].member.h :
                            displayed, (i == -1 || (wp & MK_SHIFT)) &&
                            ((wp & MK_LBUTTON) || Down(Primary())));
                    return 0;
                }
                if (i == -6) {
                    CancelDrag();
                    GroupList(h, *p, displayed, scale);
                    return 0;
                }
                if (i == -5) {
                    CancelDrag();
                    ShowPlus(h, *p, displayed, row.end());
                    return 0;
                }
                if (i == -2 || i == -3) {
                    Cycle(*p, i == -2 ? -1 : 1);
                    return 0;
                }
                if ((i == -1 && x < r.right) || (i >= 0 && (wp & MK_SHIFT))) {
                    CancelDrag();
                    StartSlide(*p);
                    return 0;
                }
                if (close && !(wp & MK_CONTROL)) {
                    CancelDrag();
                    closeDown = p->tabs[i].member.h;
                    TRACKMOUSEEVENT track{sizeof(TRACKMOUSEEVENT),
                        TME_LEAVE, h, 0};
                    TrackMouseEvent(&track);
                    return 0;
                }
            }
            if (i < 0) {
                if (msg == WM_LBUTTONUP && pressed) {
                    HWND fromPane = pressed;
                    const bool unsplit = i == -1 && drag.tab && drag.moved &&
                        drag.item.h == pressed && InSplit(*p, pressed) &&
                        drag.focus && drag.focus == GetForegroundWindow() &&
                        !Down(VK_ESCAPE) && x < r.right &&
                        HIWORD(lp) < r.bottom && !p->locked && !p->zoom;
                    CancelDrag();
                    if (unsplit && LeavePane(*p, fromPane)) {
                        RefreshStrip();
                        ShapeBar(h);
                    }
                }
                int next = (i == -7 || i == -6 || i == -5 || i == -4) ? i : -1;
                if (hover != next) {
                    hover = next;
                    TrackBar(h);
                    InvalidateRect(h, nullptr, FALSE);
                }
                return 0;
            }
            if (msg == WM_MOUSEMOVE && drag.tab && pressed && !drag.moved &&
                pressed != p->tabs[i].member.h && Down(Primary())) {
                drag.moved = true;
                InvalidateRect(h, nullptr, FALSE);
            }
            if (msg == WM_MOUSEMOVE && hover != i) {
                TRACKMOUSEEVENT track{sizeof(TRACKMOUSEEVENT), TME_LEAVE, h, 0};
                TrackMouseEvent(&track);
                hover = i;
                InvalidateRect(h, nullptr, FALSE);
            }
            if (displayed != GetForegroundWindow() || p->tabs[i].closed ||
                p->tabs[i].unavailable) {
                pressed = nullptr;
                return 0;
            }
            if (msg == WM_LBUTTONDOWN) {
                TRACKMOUSEEVENT track{sizeof(TRACKMOUSEEVENT), TME_LEAVE, h, 0};
                TrackMouseEvent(&track);
                if (!p->locked && !p->tabs[i].pinned)
                    BeginDrag(p->tabs[i].member.h, true);
                pressed = p->tabs[i].member.h;
                hover = i;
                InvalidateRect(h, nullptr, FALSE);
            } else if (msg == WM_MBUTTONDOWN) {
                CancelDrag();
                EditTab(*p, i, nullptr, true, false);
            } else if (msg == WM_LBUTTONUP && pressed) {
                HWND from = pressed;
                bool reorder = drag.tab && drag.moved;
                if (reorder && (!drag.focus ||
                    drag.focus != GetForegroundWindow() || Down(VK_ESCAPE))) {
                    CancelDrag();
                    return 0;
                }
                if (reorder && from != p->tabs[i].member.h &&
                    (drag.mode == Drop::Split || (drag.mode == Drop::Unsplit &&
                    drag.target.h == p->tabs[i].member.h))) {
                    const HWND target = p->tabs[i].member.h;
                    RECT bar{};
                    Info check;
                    const bool valid = drag.focus &&
                        drag.focus == GetForegroundWindow() &&
                        drag.item.h == from && drag.target.h == target &&
                        !Down(VK_ESCAPE) && (ReadySplitTarget() == target ||
                        IsWindowVisible(hint)) && GetWindowRect(h, &bar) &&
                        EqualRect(&bar, &drag.zone) && SplitTarget(*p, from,
                        bar, {bar.left + x, bar.top + HIWORD(lp)}) == i &&
                        Current(drag.item, check) && Current(drag.target,
                        check) && drag.focus == GetForegroundWindow();
                    CancelDrag();
                    if (valid && DropSplit(*p, from, target)) {
                        RefreshStrip();
                        ShapeBar(h);
                    }
                    return 0;
                }
                CancelDrag();
                InvalidateRect(h, nullptr, FALSE);
                HWND dest = p->tabs[i].member.h;
                if ((wp & MK_CONTROL) && from == dest)
                    EditTab(*p, i, mark.h, false, true);
                else if (from != dest && reorder) {
                    if (InSplit(*p, from)) {
                        const bool partner = InSplit(*p, dest);
                        if (!LeavePane(*p, from))
                            return 0;
                        RefreshStrip();
                        if (partner)
                            return 0;
                    }
                    EditTab(*p, i, from, false, false);
                }
                else if (from == dest && dest != displayed)
                    Command(switchKey, dest);
            }
            return 0;
        }
        case WM_CLOSE:
            Command(releaseKey);
            return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

void Restore(Tab& t) {
    if (t.closed)
        return;
    if (t.reservedZoom.bottom > t.reservedZoom.top) {
        Info z;
        if (Live(t, z) && z.maximized && EqualRect(&z.rect, &t.reservedZoom)) {
            Place(t.member.h, t.beforeZoom);
            return;
        }
    }
    if (!t.restore && !t.pane && !t.shadowInset)
        return;
    Info x;
    RECT original = t.restore ? t.member.initial.rect :
        ShiftEdges(t.managed, t.offset);
    RECT managedOuter = OuterAt(t, t.managed);
    bool ok = Current(t.member, x) && x.dpi == t.member.initial.dpi &&
        MonitorFromRect(&original, MONITOR_DEFAULTTONULL) &&
        EqualRect(&x.rect, &managedOuter) && Place(t.member.h, original);
    Wh_Log(L"restore hwnd=%p requested=%d", (void*) t.member.h, ok);
}

void ReleaseGroup(Group& g, PCWSTR why) {
    if (prepared.group == &g)
        CancelPreparedSwitch();
    EndPeek();
    CancelPendingFor(g);
    HideBack(backs[Id(g) - 1]);
    for (auto& l : groupLabels[Id(g) - 1])
        l.reset();
    if (FindGroup(displayed) == &g)
        HideStrip();
    if (FindGroup(pending) == &g)
        pending = nullptr;
    if (FindGroup(mark.h) == &g)
        mark = Member{};
    for (int i = 0; i < g.count; ++i) {
        if (!g.tabs[i].closed && (!wcscmp(why, L"hotkey") ||
            !wcscmp(why, L"menu") || !wcscmp(why, L"group-x")))
            KeepSeparate(g.tabs[i].member.h, g.tabs[i].member.initial);
        Restore(g.tabs[i]);
    }
    Wh_Log(L"release group=%d reason=%ls", Id(g), why);
    g = Group{};
    if (!AnyGroups()) {
        StopGroupJobs();
        KillTimer(controller, 1);
        ClearLabels();
        Playback::poll();
    }
}

void RemoveAt(Group& g, int i) {
    for (int j = i + 1; j < g.count; ++j)
        g.tabs[j - 1] = g.tabs[j];
    g.tabs[--g.count] = Tab{};
    g.cachedBounds = {};
    g.sampled = nullptr;
}

void InsertAt(Group& g, int i, const Tab& t) {
    for (int j = g.count; j > i; --j)
        g.tabs[j] = g.tabs[j - 1];
    g.tabs[i] = t;
    ++g.count;
}

void EditTab(Group& g, int index, HWND from, bool detach,
    bool transfer, HWND menu) {
    if (index < 0 || index > g.count || (!transfer && index == g.count) ||
        (FindGroup(GetForegroundWindow()) != &g && !(detach && menu &&
        menu == GetForegroundWindow())))
            return;
    auto src = detach ? &g : FindGroup(from);
    if (!src || src->locked || g.locked || (transfer &&
        (src == &g || g.count >= maxTabs)) || (!transfer && src != &g))
        return;
    int k = detach ? index : src->Index(from);
    if (k < 0 || src->tabs[k].pinned)
        return;
    if (!detach && index < PinCount(g))
        index = PinCount(g);
    Info a[maxTabs], b[maxTabs];
    if (!ReadGroup(*src, a))
        return;
    if (!detach && !transfer) {
        if (k == index)
            return;
        auto move = [k, index](auto* items) {
            if (k < index)
                std::rotate(items + k, items + k + 1, items + index + 1);
            else
                std::rotate(items + index, items + k, items + k + 1);
        };
        move(g.tabs);
        move(LabelsFor(g));
        g.sampled = nullptr;
        hover = index;
        hotClose = -1;
        InvalidateRect(strip, nullptr, FALSE);
        RefreshStrip();
        return;
    }
    Tab t = src->tabs[k];
    if (transfer) {
        if (!ReadGroup(g, b) || !Compatible(t.member.h, a[k],
            g.tabs[0].member.h, b[0]))
            return;
        for (int j = 0; j < g.count; ++j)
            if (!EqualRect(&b[j].rect, &g.shared))
                return;
        FitBorders(t, g);
        if (FindGroup(GetForegroundWindow()) != &g || !Request(t, g.shared))
            return;
        t.restore = true;
    }
    HideStrip();
    mark = Member{};
    pending = nullptr;
    RemoveAt(*src, k);
    if (!detach)
        InsertAt(g, index, t);
    else {
        KeepSeparate(t.member.h, t.member.initial);
        Restore(t);
    }
    Wh_Log(L"%ls source=%d tab=%d group=%d slot=%d", detach ? L"detach" :
        transfer ? L"transfer" : L"reorder", Id(*src), k + 1, Id(g), index + 1);
    if (transfer || detach)
        RepairPanes(*src);
    if (transfer) {
        Wh_Log(L"moved app=%ls sourceRemaining=%d destinationTabs=%d",
            t.member.initial.app.c_str(), src->count, g.count);
        // A lone survivor is independent. Leave it at the source position.
        if (src->count == 1)
            src->tabs[0].restore = false;
    }
    if (src->count < 2)
        ReleaseGroup(*src, L"single-remaining");
    RefreshStrip();
}

bool CommitDrop(const Gesture& d, POINT pt) {
    Info a, b;
    HWND h = d.item.h, target = d.target.h;
    Group* src = FindGroup(h);
    if ((src && src->locked) || !d.moved || d.tab != (src != nullptr) ||
        !Current(d.item, a) || d.focus != GetForegroundWindow() ||
        (src ? FindGroup(d.focus) != src : d.focus != h))
            return false;
    int k = src ? src->Index(h) : -1;
    Tab t;
    if (src) {
        Info members[maxTabs];
        if (!ReadGroup(*src, members))
            return false;
        if (src->tabs[k].pinned)
            return false;
        t = src->tabs[k];
    } else
        t.member = d.item;
    const bool detach = d.mode == Drop::Detach;
    Group* dest = nullptr;
    if (detach) {
        RECT bar{};
        MONITORINFO m{};
        m.cbSize = sizeof(m);
        if (!src || !GetWindowRect(strip, &bar) || !Far(pt, bar,
            MulDiv(32, a.dpi, 96)) || !GetMonitorInfoW(MonitorFromWindow(h,
            MONITOR_DEFAULTTONULL), &m) || !PtInRect(&m.rcWork, pt))
            return false;
        RECT full = ShadowBounds(a.rect, -t.shadowInset);
        LONG w = full.right - full.left, height = full.bottom - full.top;
        LONG x = pt.x - w / 2, y = pt.y;
        if (x + w > m.rcWork.right)
            x = m.rcWork.right - w;
        if (y + height > m.rcWork.bottom)
            y = m.rcWork.bottom - height;
        if (x < m.rcWork.left)
            x = m.rcWork.left;
        if (y < m.rcWork.top)
            y = m.rcWork.top;
        if (!Place(h, {x, y, x + w, y + height}))
            return false;
    } else {
        if (d.mode != Drop::Join || !target || !PtInRect(&d.zone, pt) ||
            Under(pt) != target || !Current(d.target, b) || !EqualRect(&b.rect,
            &d.target.initial.rect) || !Compatible(h, a, target, b))
            return false;
        dest = FindGroup(target);
        if (dest) {
            Info members[maxTabs];
            if (dest->locked || dest == src || dest->count >= maxTabs ||
                !ReadGroup(*dest, members))
                return false;
            for (int i = 0; i < dest->count; ++i)
                if (!EqualRect(&members[i].rect, &dest->shared))
                    return false;
        } else {
            for (auto& slot : groups)
                if (!slot.count) {
                    dest = &slot;
                    break;
                }
            if (!dest)
                return false;
        }
        if (GetForegroundWindow() != d.focus || (!AnyGroups() &&
            !SetTimer(controller, 1, 125, nullptr)))
            return false;
        // An existing group owns the destination geometry.
        RECT placement = dest->count ? dest->shared : b.rect;
        FitBorders(t, *dest, target);
        if (!Request(t, placement)) {
            if (!AnyGroups()) {
                KillTimer(controller, 1);
                ClearLabels();
            }
            return false;
        }
        if (!dest->count) {
            dest->shared = b.rect;
            Tab base;
            base.member = {target, b};
            base.managed = b.rect;
            InsertAt(*dest, 0, base);
        }
        t.restore = true;
        InsertAt(*dest, dest->count, t);
        dest->sampled = nullptr;
    }
    HideStrip();
    pending = nullptr;
    mark = Member{};
    if (src) {
        const bool leavingPair = InSplit(*src, h);
        RemoveAt(*src, k);
        RepairPanes(*src, leavingPair && !src->third);
        if (src->count == 1) {
            src->tabs[0].restore = false;
            ReleaseGroup(*src, L"single-remaining");
        }
    }
    if (detach)
        KeepSeparate(h, a);
    Wh_Log(L"drop action=%ls app=%ls group=%d tabs=%d",
        detach ? L"detach" : src ? L"transfer" : L"join", a.app.c_str(),
        dest ? Id(*dest) : 0, dest ? dest->count : 0);
    if (src && !detach && d.focus != h)
        SetForegroundWindow(h);
    RefreshStrip();
    return true;
}

void FinishDrop(POINT pt) {
    if ((drag.mode == Drop::Join || drag.mode == Drop::Detach) &&
        IsWindowVisible(hint)) {
        if (!CommitDrop(drag, pt))
            Wh_Log(L"drop canceled during validation");
    }
    CancelDrag();
}

void CALLBACK OnDestroy(HWINEVENTHOOK, DWORD, HWND h, LONG obj,
    LONG child, DWORD, DWORD) {
    if (!h || obj != OBJID_WINDOW || child != 0)
        return;
    InvalidateTransfer(h);
    ForgetManual(h);
    ForgetExplorer(h);
    if (closeDown == h)
        closeDown = nullptr;
    if (drag.item.h == h || drag.target.h == h)
        drag.focus = nullptr;
    if (mark.h == h)
        mark = Member{};
    if (auto g = FindGroup(h)) {
        g->tabs[g->Index(h)].closed = true;
        auto& b = backs[Id(*g) - 1];
        b.down = nullptr;
        b.downX = false;
        for (auto& l : groupLabels[Id(*g) - 1])
            if (l.h == h)
                l.reset();
    }
}

// Word can keep a closed frame hidden while another document is open.
void SweepMembers() {
    auto now = GetTickCount64();
    static ULONGLONG lastSweep = 0;
    bool full = !lastSweep || now - lastSweep >= 1000;
    if (full)
        lastSweep = now;
    for (auto& g : groups)
        for (int i = 0; i < g.count; ++i) {
            auto& t = g.tabs[i];
            if (t.closed)
                continue;
            bool word = !_wcsicmp(t.member.initial.app.c_str(), L"WINWORD.EXE");
            if (!word && !full && !t.missingAt)
                continue;
            HWND h = t.member.h;
            DWORD pid = 0, tid = GetWindowThreadProcessId(h, &pid);
            bool gone = !tid || tid != t.member.initial.tid ||
                pid != t.member.initial.pid;
            if (!gone)
                t.missingAt = 0;
            if (!word && !gone)
                continue;
            if (!tid && !word) {
                if (!t.missingAt)
                    t.missingAt = now;
                if (now - t.missingAt < 500)
                    continue;
            }
            if (!gone && (IsWindowVisible(h) || IsIconic(h))) {
                t.wordHiddenAt = 0;
                continue;
            }
            if (!gone) {
                // The shell can hide a live Word frame on another desktop.
                // App-cloaked frames still follow the normal Office close grace period.
                DWORD cloak = 0;
                if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloak,
                    sizeof(cloak))) && (cloak & 0x2u)) {
                    t.wordHiddenAt = 0;
                    continue;
                }
                if (!t.wordHiddenAt)
                    t.wordHiddenAt = now;
                if (now - t.wordHiddenAt < 1500)
                    continue;
            }
            Wh_Log(L"stale member retired hwnd=%p gone=%d",
                (void*) h, int(gone));
            // A reused handle may already refer to a newly opened, unrelated window.
            // Leave that window's pending creation record alone.
            if (tid && gone) {
                t.closed = true;
                if (mark.h == h)
                    mark = Member{};
                if (closeDown == h)
                    closeDown = nullptr;
                if (drag.item.h == h || drag.target.h == h)
                    drag.focus = nullptr;
                ForgetManual(h);
            } else
                OnDestroy(nullptr, 0, h, OBJID_WINDOW, 0, 0, 0);
        }
}

void CheckClosed() {
    for (auto& g : groups) {
        int n = 0;
        while (n < g.count && !g.tabs[n].closed)
            ++n;
        if (n == g.count)
            continue;
        for (int i = g.count - 1; i >= n; --i)
            if (g.tabs[i].closed) {
                Member survivor{};
                if (g.count == 2 && !g.tabs[1 - i].closed)
                    survivor = g.tabs[1 - i].member;
                RememberClosed(g.tabs[i], i, std::move(survivor), g.tabDefault,
                    g.count == 2 ? g.tabs[1 - i].style : TabStyle::Default);
            }
        CancelPendingFor(g);
        // Look up owners before compacting the array over a retired tab.
        bool shown = displayed && g.Index(displayed) >= 0;
        bool activating = pending && g.Index(pending) >= 0;
        bool marked = mark.h && g.Index(mark.h) >= 0;
        if (peek.item && g.Index(peek.item) >= 0)
            EndPeek();
        for (int i = n + 1; i < g.count; ++i)
            if (!g.tabs[i].closed)
                g.tabs[n++] = std::move(g.tabs[i]);
        if (shown)
            HideStrip();
        if (activating)
            pending = nullptr;
        if (marked)
            mark = Member{};
        for (int i = n; i < g.count; ++i)
            g.tabs[i] = Tab{};
        g.count = n;
        RepairPanes(g);
        if (g.Index(g.lead) < 0)
            g.lead = nullptr;
        auto& back = backs[Id(g) - 1];
        back.down = nullptr;
        back.downX = false;
        back.over = back.hot = -1;
        if (back.h)
            InvalidateRect(back.h, nullptr, FALSE);
        g.cachedBounds = {};
        g.sampled = nullptr;
        if (n < 2)
            ReleaseGroup(g, L"member-closed");
        else
            Wh_Log(L"remaining group=%d tabs=%d", Id(g), n);
    }
}

constexpr int mergeKey = markKey + 3;
void Join(HWND fg, bool mergeAll) {
    auto firstGroup = FindGroup(mark.h), secondGroup = FindGroup(fg);
    if ((firstGroup && firstGroup->locked) || (secondGroup &&
        secondGroup->locked)) {
        Wh_Log(L"join blocked by group lock");
        return;
    }
    if (mergeAll && (!FindGroup(mark.h) || !FindGroup(fg) ||
        FindGroup(mark.h) == FindGroup(fg))) {
        Wh_Log(L"merge needs two distinct groups");
        return;
    }
    Info x, y;
    if (!Usable(fg, x)) {
        Wh_Log(L"unavailable hwnd=%p app=%ls status=%ls reason=%ls err=%lu il=%lu top=%d class=%ls",
            (void*) fg, x.app.c_str(), Classify(x), x.reason, x.queryError,
            x.integrity, (int) x.top, x.cls.c_str());
        return;
    }
    if (x.taskManager)
        Wh_Log(L"Task Manager accepted host=%lu il=%lu",
            observerLevel, x.integrity);
    if (!mark.h) {
        mark = {fg, x};
        Wh_Log(L"marked %ls", x.app.c_str());
        return;
    }
    Member first = mark;
    mark = Member{};
    auto dest = FindGroup(first.h);
    auto src = FindGroup(fg);
    if (first.h == fg && x.taskManager && !src) {
        mark = first;
        Wh_Log(L"Task Manager still marked. Ctrl+click a destination tab or focus another window and press Join.");
        return;
    }
    if (first.h == fg || (src && src == dest)) {
        Wh_Log(L"mark canceled");
        return;
    }
    if (!Current(first, y) || !Compatible(first.h, y, fg, x)) {
        Wh_Log(L"incompatible or unavailable");
        return;
    }
    if (dest && src) {
        // First selection is the source. Never fall through to merge on a rejected move.
        if (!mergeAll) {
            mark = first;
            EditTab(*src, src->count, first.h, false, true);
            if (mark.h)
                Wh_Log(L"transfer blocked, check capacity and restore or align all windows");
            return;
        }
        auto markedGroup = dest;
        dest = src;
        src = markedGroup;
        Wh_Log(L"explicit merge source=%d destination=%d", Id(*src), Id(*dest));
    }
    HWND added = fg;
    if (!dest && src) {
        dest = src;
        src = nullptr;
        added = first.h;
        Info temp = x;
        x = y;
        y = temp;
    }
    const bool fresh = !dest;
    if (fresh)
        for (auto& slot : groups)
            if (!slot.count) {
                dest = &slot;
                break;
            }
    int total = (fresh ? 1 : dest->count) + (src ? src->count : 1);
    if (!dest || total > maxTabs) {
        Wh_Log(L"group or tab limit");
        return;
    }
    Info d[maxTabs], s[maxTabs];
    if ((!fresh && !ReadGroup(*dest, d)) || (src && !ReadGroup(*src, s))) {
        Wh_Log(L"restore all members first");
        return;
    }
    for (int i = 0; i < dest->count; ++i) {
        if (!EqualRect(&d[i].rect, &dest->shared)) {
            Wh_Log(L"destination still moving or misaligned");
            return;
        }
    }
    if (fg != GetForegroundWindow())
        return;
    if (!AnyGroups() && !SetTimer(controller, 1, 125, nullptr)) {
        Wh_Log(L"timer failed");
        return;
    }
    if (fresh) {
        dest->shared = y.rect;
        dest->tabs[0] = Tab{};
        dest->tabs[0].member = {first.h, y};
        dest->tabs[0].managed = y.rect;
        dest->count = 1;
    }
    HideStrip();
    int accepted = 0;
    for (int i = 0; i < (src ? src->count : 1); ++i) {
        Tab t;
        if (src)
            t = src->tabs[i];
        else
            t.member = {added, x};
        t.restore = true;
        FitBorders(t, *dest);
        if (!Request(t, dest->shared)) {
            Wh_Log(L"placement failed");
            if (src) {
                for (int j = 0; j < i; ++j)
                    Place(src->tabs[j].member.h,
                        OuterAt(src->tabs[j], s[j].rect));
                dest->count -= i;
            }
            if (fresh)
                ReleaseGroup(*dest, L"placement-failed");
            return;
        } else
            ++accepted;
        dest->tabs[dest->count++] = t;
    }
    if (src) {
        // Keep placement rollback in the original order until the entire merge succeeds.
        int old = dest->count - src->count;
        int prefix = 0;
        while (prefix < old && dest->tabs[prefix].pinned)
            ++prefix;
        std::rotate(dest->tabs + prefix, dest->tabs + old,
            dest->tabs + old + PinCount(*src));
        HideBack(backs[Id(*src) - 1]);
        for (auto& l : groupLabels[Id(*src) - 1])
            l.reset();
        *src = Group{};
    }
    dest->sampled = nullptr;
    lastState = L"";
    paintLogged = false;
    Wh_Log(L"group=%d tabs=%d placementRequests=%d", Id(*dest),
        dest->count, accepted);
    RefreshStrip();
}

void Command(int key, HWND desired) {
    CheckClosed();
    HWND fg = GetForegroundWindow();
    auto p = FindGroup(fg);
    if (key == releaseKey) {
        if (mark.h) {
            mark = Member{};
            InvalidateRect(strip, nullptr, FALSE);
            Wh_Log(L"mark canceled");
        }
        else if (p && !p->locked)
            ReleaseGroup(*p, L"hotkey");
        return;
    }
    if (key == markKey || key == mergeKey) {
        Join(fg, key == mergeKey);
        InvalidateRect(strip, nullptr, FALSE);
        return;
    }
    if (key != switchKey || !p)
        return;
    Info now[maxTabs];
    if (!View(*p, fg, now) || fg != GetForegroundWindow())
        return;
    int k = p->Index(desired ? desired : CycleStart(*p, fg));
    CancelPreparedSwitch();
    if (!desired)
        for (int n = 0; n < p->count; ++n) {
            k = (k + 1) % p->count;
            if (!p->tabs[k].unavailable)
                break;
        }
    if (k < 0 || p->tabs[k].unavailable)
        return;
    if (p->tabs[k].member.h == fg)
        return;
    Confirm(fg);
    bool aligned = Sync(*p, fg, now, true);
    if (p->tabs[k].closed || GetForegroundWindow() != fg)
        return;
    if (PrepareSwitch(*p, k, now[k]))
        return;
    requestedAt = GetTickCount64();
    pending = p->tabs[k].member.h;
    if (now[k].minimized)
        StateRequest(p->tabs[k], SW_SHOWNOACTIVATE);
    BOOL requested = SetForegroundWindow(pending);
    if (requested && mark.h && FindGroup(mark.h) == p) {
        mark = Member{};
        InvalidateRect(strip, nullptr, FALSE);
    }
    Wh_Log(L"switch group=%d tab=%d aligned=%d requested=%d click=%d", Id(*p),
        k + 1, aligned, (int) requested, desired != nullptr);
    HWND next = GetForegroundWindow();
    Confirm(next);
    if (next != fg && FindGroup(next) == p)
        RefreshStrip();
}

struct Binding {
    UINT mods = 0, key = 0;
};
Binding bindings[6];
bool registered[6]{};
unsigned BindKeys() {
    const PCWSTR names[] = {L"Shortcuts.JoinKey", L"Shortcuts.CycleKey",
        L"Shortcuts.ReleaseKey", L"Shortcuts.MergeKey", L"Shortcuts.SearchKey",
        L"Shortcuts.WorkspaceKey"};
    UINT mods = MOD_NOREPEAT | MOD_CONTROL;
    if (Wh_GetIntSetting(L"Shortcuts.WithShift"))
        mods |= MOD_SHIFT;
    if (Wh_GetIntSetting(L"Shortcuts.WithAlt"))
        mods |= MOD_ALT;
    Binding desired[6]{};
    bool valid = true;
    for (int i = 0; i < 6; i++) {
        int f = Wh_GetIntSetting(names[i]);
        if (f < 0 || f > 24)
            valid = false;
        if (f > 0 && f <= 24)
            desired[i] = {mods, UINT(VK_F1 + f - 1)};
        for (int j = 0; j < i; j++)
            if (desired[i].key && desired[j].key == desired[i].key)
                valid = false;
    }
    bool unchanged = true;
    for (int i = 0; i < 6; i++) {
        if (desired[i].key != bindings[i].key || desired[i].mods !=
            bindings[i].mods || registered[i] != (desired[i].key != 0))
            unchanged = false;
    }
    if (!valid)
        Wh_Log(L"invalid or duplicate shortcut, keeping previous bindings");
    else if (!unchanged) {
        for (int i = 0; i < 6; i++)
            if (registered[i])
                UnregisterHotKey(nullptr, markKey + i);
        bool failed = false;
        for (int i = 0; i < 6; i++) {
            auto b = desired[i];
            registered[i] = b.key && RegisterHotKey(nullptr,
                markKey + i, b.mods, b.key);
            if (b.key && !registered[i]) {
                Wh_Log(L"shortcut F%u unavailable error=%lu", b.key - VK_F1 + 1,
                    GetLastError());
                failed = true;
            }
        }
        bool previous = false;
        for (auto b : bindings)
            if (b.key)
                previous = true;
        if (failed && previous) {
            for (int i = 0; i < 6; i++)
                if (registered[i])
                    UnregisterHotKey(nullptr, markKey + i);
            for (int i = 0; i < 6; i++) {
                auto b = bindings[i];
                registered[i] = b.key && RegisterHotKey(nullptr,
                    markKey + i, b.mods, b.key);
            }
            Wh_Log(L"attempted to restore previous shortcuts");
        } else
            for (int i = 0; i < 6; i++)
                bindings[i] = registered[i] ? desired[i] : Binding{};
    }
    unsigned count = 0;
    for (bool ok : registered)
        if (ok)
            ++count;
    return count;
}

DWORD WINAPI RunObserver(void*) {
    sessionEnding = false;
    Info self;
    observerLevel = IntegrityOf(GetCurrentProcess(), self);
    HANDLE selfToken = nullptr;
    DWORD access = 0, bytes = 0;
    observerUIAccess = false;
    storageSid.clear();
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &selfToken)) {
        storageSid = StorageSid(selfToken);
        observerUIAccess = GetTokenInformation(selfToken, TokenUIAccess,
            &access, sizeof(access), &bytes) && access;
        CloseHandle(selfToken);
    }
    Wh_Log(L"observer integrity=%lu uiAccess=%d", observerLevel,
        (int) observerUIAccess);
    HRESULT co = OleInitialize(nullptr);
    MSG msg{};
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    auto previous =
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HWINEVENTHOOK hook = SetWinEventHook(EVENT_OBJECT_DESTROY,
        EVENT_OBJECT_DESTROY, nullptr, OnDestroy, 0, 0,
        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    unsigned count = 0;
    WNDCLASSW wc{};
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = StripProc;
    wc.lpszClassName = stripClass;
    wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32649));
    ATOM atom = RegisterClassW(&wc);
    if (atom)
        strip = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, stripClass,
            L"Window Tabs", WS_POPUP | WS_CLIPCHILDREN, 0, 0, 0, 0, nullptr,
            nullptr, wc.hInstance, nullptr);
    controller = strip;
    WNDCLASSW dividerWC = wc;
    dividerWC.lpfnWndProc = DividerProc;
    dividerWC.lpszClassName = L"Nami.WindowTabs.Divider";
    dividerWC.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32644));
    ATOM dividerAtom = RegisterClassW(&dividerWC);
    if (dividerAtom && strip) {
        divider = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW |
            WS_EX_NOACTIVATE, dividerWC.lpszClassName, L"Window Tabs divider",
            WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
        if (divider && !SetLayeredWindowAttributes(divider, 0, 1, LWA_ALPHA)) {
            DestroyWindow(divider);
            divider = nullptr;
        }
        if (divider) {
            rowDivider = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW |
                WS_EX_NOACTIVATE, dividerWC.lpszClassName,
                L"Window Tabs row divider", WS_POPUP, 0, 0, 0, 0, nullptr,
                nullptr, wc.hInstance, nullptr);
        }
    }
    HWINEVENTHOOK moves = nullptr;
    if (strip)
        for (auto& b : backs)
            b.h = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                stripClass, L"Window Tabs Background",
                WS_POPUP | WS_CLIPCHILDREN, 0, 0, 0, 0, nullptr, nullptr,
                wc.hInstance, nullptr);
    if (strip)
        hint = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT |
            WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, stripClass,
            L"Window Tabs Drop", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
            wc.hInstance, nullptr);
    if (hint && SetLayeredWindowAttributes(hint, 0, 245, LWA_ALPHA))
        moves = SetWinEventHook(EVENT_SYSTEM_MOVESIZESTART,
            EVENT_SYSTEM_MOVESIZEEND, nullptr, MoveEvent, 0, 0,
            WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    Wh_Log(L"indicator=%d moveHook=%d", hint != nullptr, moves != nullptr);
    if (!strip)
        Wh_Log(L"strip creation failed error=%lu", GetLastError());
    WNDCLASSW panelWC{};
    panelWC.hInstance = wc.hInstance;
    panelWC.style = CS_DROPSHADOW;
    panelWC.lpfnWndProc = PanelProc;
    panelWC.lpszClassName = panelClass;
    panelWC.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    panelWC.hbrBackground = nullptr;
    ATOM panelAtom = RegisterClassW(&panelWC);
    WNDCLASSW popupWC = panelWC;
    popupWC.lpfnWndProc = PopupProc;
    popupWC.lpszClassName = popupClass;
    ATOM popupAtom = RegisterClassW(&popupWC);
    WNDCLASSW colorWC = panelWC;
    colorWC.lpfnWndProc = ColorProc;
    colorWC.lpszClassName = pickerClass;
    ATOM colorAtom = RegisterClassW(&colorWC);
    if (!colorAtom)
        Wh_Log(L"color picker unavailable error=%lu", GetLastError());
    WNDCLASSW lensWC = panelWC;
    lensWC.lpfnWndProc = LensProc;
    lensWC.lpszClassName = lensClass;
    ATOM lensAtom = RegisterClassW(&lensWC);
    if (!divider)
        Wh_Log(L"split divider unavailable");
    bool barsReady = strip != nullptr;
    for (auto& b : backs)
        if (!b.h)
            barsReady = false;
    if (previous && hook && barsReady)
        count = BindKeys();
    started = previous && hook && barsReady && moves && panelAtom &&
        popupAtom && lensAtom;
    Wh_Log(L"version=%ls ready=%d hooks=%d dpi=%d keys=%u", WH_MOD_VERSION, started,
        hook != nullptr, previous != nullptr, count);
    SetEvent(readyEvent);
    HWINEVENTHOOK history = started ? SetWinEventHook(EVENT_SYSTEM_FOREGROUND,
        EVENT_SYSTEM_FOREGROUND, nullptr, RecentFocus, 0, 0,
        WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS) : nullptr;
    focusHookReady = history != nullptr;
    if (history)
        RecentFocus(history, 0, GetForegroundWindow(), 0, 0, 0, 0);
    HWINEVENTHOOK explorerHook = nullptr;
    auto configureExplorer = [&]() {
        desktopJump = {};
        for (auto& f : fresh)
            f = {};
        KillTimer(controller, 6);
        seedTimer = false;
        LoadRules();
        Wh_Log(L"rules enabled=%d count=%u create=%d fallback=%d",
            int(opt.autoRules), (unsigned) rules.size(), int(opt.makeGroups),
            int(opt.sameApp));
        if (!opt.autoExplorer && !opt.autoRules && explorerHook) {
            UnhookWinEvent(explorerHook);
            explorerHook = nullptr;
        }
        if ((opt.autoExplorer || opt.autoRules) && !explorerHook) {
            explorerHook = SetWinEventHook(EVENT_OBJECT_CREATE,
                EVENT_OBJECT_CREATE, nullptr, ExplorerCreated, 0, 0,
                WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
            Wh_Log(L"automatic grouping hook=%d", explorerHook != nullptr);
        }
    };
    lastSession.clear();
    protectSession = false;
    spaceStatus.clear();
    if (started) {
        ReadOptions();
        dirty.store(false);
        Attention::configure(opt.attentionIndicators);
        RefreshTint();
        configureExplorer();
        ConfigureSession(true);
    }
    bool registeredDrop[maxGroups]{};
    if (started && SUCCEEDED(co))
        CoCreateInstance(CLSID_DragDropHelper, nullptr, CLSCTX_INPROC_SERVER,
            IID_IDropTargetHelper, reinterpret_cast<void**>(&fileDragImage));
    if (started && SUCCEEDED(co))
        for (int i = 0; i < maxGroups; i++) {
            auto target = new StripDrop(backs[i].h);
            HRESULT result = RegisterDragDrop(backs[i].h, target);
            registeredDrop[i] = SUCCEEDED(result);
            target->Release();
            if (FAILED(result))
                Wh_Log(L"drag registration failed group=%d hr=0x%08lX",
                    i + 1, DWORD(result));
        }
    bool run = started;
    while (run) {
        HANDLE events[] = {stopEvent, settingsEvent};
        DWORD rc = MsgWaitForMultipleObjectsEx(2, events, INFINITE, QS_ALLINPUT,
            MWMO_INPUTAVAILABLE);
        if (rc == WAIT_OBJECT_0 + 1) {
            EndPeek();
            EndFinder(true);
            BindKeys();
            dirty.store(true);
            RefreshStrip();
            configureExplorer();
            ConfigureSession(false);
            for (auto& b : backs)
                if (b.h)
                    ShapeBar(b.h);
            continue;
        }
        if (rc != WAIT_OBJECT_0 + 2)
            break;
        for (int n = 0; n < 64 && PeekMessageW(&msg, nullptr, 0, 0,
            PM_REMOVE); ++n) {
            if (msg.message == WM_QUIT || WaitForSingleObject(stopEvent,
                0) != WAIT_TIMEOUT) {
                run = false;
                break;
            }
            if (naming.h && msg.hwnd == naming.h && msg.message == WM_KEYDOWN &&
                (msg.wParam == VK_RETURN || msg.wParam == VK_ESCAPE)) {
                FinishName(msg.wParam == VK_RETURN, true);
                continue;
            }
            if (finder.h && msg.hwnd == finder.edit &&
                msg.message == WM_KEYDOWN && FinderKey(msg.wParam))
                continue;
            if ((panel.h || naming.h || finder.h || AdjustingDivider()) &&
                msg.message == WM_HOTKEY)
                continue;
            if (msg.message == WM_HOTKEY && !msg.hwnd) {
                int id = static_cast<int>(msg.wParam) - markKey;
                if (id < 0 || id >= 6 || !registered[id] ||
                    HIWORD(msg.lParam) != bindings[id].key ||
                    (LOWORD(msg.lParam) & ~MOD_NOREPEAT) !=
                    (bindings[id].mods & ~MOD_NOREPEAT))
                        continue;
            }
            if (panel.h && (msg.hwnd == panel.h ||
                IsChild(panel.h, msg.hwnd))) {
                if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) {
                    DestroyWindow(panel.h);
                    continue;
                }
                if (IsDialogMessageW(panel.h, &msg))
                    continue;
            }
            if (msg.message == WM_HOTKEY && !msg.hwnd) {
                EndPeek();
                EndSlide();
                CancelDrag();
                if (msg.wParam == markKey + 5)
                    SpaceMenu(strip);
                else if (msg.wParam == markKey + 4)
                    OpenFinder();
                else
                    Command((int) msg.wParam);
            }
            else {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
        CheckClosed();
    }
    focusHookReady = false;
    ReleaseStripLayer();
    SetEvent(stopEvent);
    for (int i = 0; i < 6; i++) {
        if (registered[i])
            UnregisterHotKey(nullptr, markKey + i);
        registered[i] = false;
        bindings[i] = Binding{};
    }
    Attention::configure(false);
    Playback::stop();
    Playback::down = {};
    for (auto& b : Playback::buttons)
        b = Playback::Buttons{};
    for (int i = 0; i < maxGroups; i++)
        if (registeredDrop[i])
            RevokeDragDrop(backs[i].h);
    StopFileHover();
    if (fileDragImage) {
        fileDragImage->Release();
        fileDragImage = nullptr;
    }
    heldDrag = {};
    HideDivider();
    for (auto& b : backs) {
        for (auto& h : b.joints) {
            if (h)
                DestroyWindow(h);
            h = nullptr;
        }
    }
    if (rowDivider)
        DestroyWindow(rowDivider);
    rowDivider = nullptr;
    if (divider)
        DestroyWindow(divider);
    divider = nullptr;
    dividerAlpha = -1;
    if (dividerAtom)
        UnregisterClassW(dividerWC.lpszClassName, wc.hInstance);
    if (started)
        SaveSession();
    StopSpace();
    KillTimer(controller, 8);
    FinishName(false, false);
    if (panel.h)
        DestroyWindow(panel.h);
    EndPeek();
    EndFinder(false);
    if (lensAtom)
        UnregisterClassW(lensClass, wc.hInstance);
    if (colorAtom)
        UnregisterClassW(pickerClass, wc.hInstance);
    if (popupAtom)
        UnregisterClassW(popupClass, wc.hInstance);
    if (panelAtom)
        UnregisterClassW(panelClass, wc.hInstance);
    StopNativeTracking();
    launch = Launch{};
    if (strip)
        EndSlide();
    desktopJump = {};
    transferFolder = FolderTransfer{};
    if (explorerHook)
        UnhookWinEvent(explorerHook);
    if (history)
        UnhookWinEvent(history);
    closedTabs.clear();
    recentApps.clear();
    pickedFolders.clear();
    if (moves)
        UnhookWinEvent(moves);
    if (strip)
        CancelDrag();
    if (hint)
        DestroyWindow(hint);
    hint = nullptr;
    if (hook)
        UnhookWinEvent(hook);
    for (auto& g : groups)
        if (g.count)
            ReleaseGroup(g, L"unload");
    ClearLabels();
    rules.clear();
    manualWindows.clear();
    for (auto& b : backs) {
        if (b.h)
            DestroyWindow(b.h);
        b.h = nullptr;
    }
    if (controller)
        DestroyWindow(controller);
    strip = controller = nullptr;
    if (atom)
        UnregisterClassW(stripClass, wc.hInstance);
    if (previous)
        SetThreadDpiAwarenessContext(previous);
    if (SUCCEEDED(co))
        OleUninitialize();
    Wh_Log(L"stopped");
    return 0;
}

void StopObserver() {
    if (stopEvent)
        SetEvent(stopEvent);
    if (HWND dialog = browseDialog.load()) {
        if (worker && GetWindowThreadProcessId(dialog, nullptr) ==
            GetThreadId(worker) && GetWindow(dialog, GW_OWNER) ==
            menuOwner.load())
            PostMessageW(dialog, WM_CLOSE, 0, 0);
    }
    if (HWND h = menuOwner.load()) {
        if (worker && GetWindowThreadProcessId(h, nullptr) ==
            GetThreadId(worker))
            PostMessageW(h, WM_CANCELMODE, 0, 0);
    }
    if (worker) {
        JoinWorker(worker, L"observer");
        CloseHandle(worker);
    }
    if (settingsEvent)
        CloseHandle(settingsEvent);
    settingsEvent = nullptr;
    if (readyEvent)
        CloseHandle(readyEvent);
    if (stopEvent)
        CloseHandle(stopEvent);
    worker = readyEvent = stopEvent = nullptr;
}
} // namespace

BOOL WhTool_ModInit() {
    started = false;
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    settingsEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (settingsEvent && stopEvent && readyEvent)
        worker = CreateThread(nullptr, 0, RunObserver, nullptr, 0, nullptr);
    if (!worker || WaitForSingleObject(readyEvent, 5000) != WAIT_OBJECT_0 ||
        !started) {
        StopObserver();
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    if (settingsEvent)
        SetEvent(settingsEvent);
}

void WhTool_ModUninit() {
    StopObserver();
}

// Legacy launcher from nami's Screen Edge Actions 1.0.1 (MIT).
#if !WT_NATIVE_TOOL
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
#endif
