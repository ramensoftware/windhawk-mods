// ==WindhawkMod==
// @id              taskbar-shortcut-drawers
// @name            Taskbar Shortcut Drawers
// @description     Horizontal in-taskbar shortcut folders for Windows 11 (all monitors) with multi-open slide drawers, drag-and-drop reordering/grouping, stacked live thumbnail previews, and notification badges.
// @version         1.0.0
// @author          1nsaint
// @github          https://github.com/1nsaint
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luuid -lruntimeobject -lwindowsapp -lshell32 -lgdi32 -luser32 -ld2d1 -lwindowscodecs -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Shortcut Drawers

Adds horizontal, slide-out shortcut folders directly inside the Windows 11
taskbar on all monitors (primary and secondary). Grouped pinned apps are
hidden from the main taskbar row and live cleanly inside their drawers.

![Taskbar Shortcut Drawers](https://raw.githubusercontent.com/1nsaint/windhawk-mods/assets/taskbar-screenshot.png)

## Features
- **Multi-open horizontal drawers**: Click any folder button to smoothly slide
  its shortcuts open right inside the taskbar with a translucent pill
  background. Multiple drawers can stay open simultaneously until clicked again.
- **Full drag-and-drop**:
  - Drag **folder buttons** left/right to reorder your folders.
  - Drag **shortcuts inside a drawer** left/right to reorder them.
  - Drag a shortcut onto **another folder** (closed or open) to move it there.
  - Drag a shortcut **out past the folders** onto the taskbar to ungroup it
    back onto the native taskbar row.
  - Drag any **ungrouped pinned taskbar icon** onto a folder to add it.
- **Native Windows 11 multi-window & right-click support**:
  - Shortcuts with 2+ open windows display the layered stacked-card look.
  - Clicking a multi-window shortcut opens a live DWM thumbnail preview strip
    above the icon so you can switch to or close any window.
  - Right-clicking any shortcut in a drawer opens a Windows 11-style context
    menu above the icon to launch a new window, remove the app from the folder,
    or close a single window / close all windows in the stack at once.
  - Middle-click or Shift+Click launches a new instance.
- **Live running & notification indicators**:
  - Both inner shortcuts and closed folder buttons show Windows 11 running and
    active foreground indicator pills.
  - Notification badges and flashing attention highlights propagate from
    grouped apps to their parent folder button.
- **Built-in outline icons**: Use `builtin:apps`, `builtin:web`, `builtin:code`,
  `builtin:games`, `builtin:3d`, `builtin:windows`, `builtin:folder`, or
  `builtin:tools`, or point `Icon` to any custom `.svg`, `.png`, `.jpg`, or
  `.ico` file. (Built-in outline SVGs are based on Tabler Icons, MIT license.)

## How this differs from similar mods
- **Taskbar Stacks – App Folders** opens a vertical popup panel above the
  taskbar and focuses on the primary taskbar. **Taskbar Shortcut Drawers**
  expands folders horizontally inline inside the taskbar itself, supports
  multiple drawers open simultaneously, runs across all monitors (primary and
  secondary), propagates notification badges to closed folders, and provides a
  live DWM thumbnail preview strip for multi-window apps.
- **Taskbar Folder Menus** opens filesystem folder contents as popup menus
  rather than grouping pinned taskbar apps into inline drawers.

## Notes
- Pinned shortcuts are matched to native taskbar buttons primarily by
  AppUserModelID and target executable path (locale-independent), with a
  display-name fallback that works best on English Windows.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- iconSize: 32
  $name: Icon size
  $description: Width and height of the category and shortcut icons, in pixels.
- slideMs: 180
  $name: Slide duration
  $description: How long the drawer takes to slide open or closed, in milliseconds.
- groups:
  - - name: Apps
      $name: Name
    - icon: 'builtin:apps'
      $name: Icon
      $description: "Built-in keyword (builtin:apps, builtin:web, builtin:code, builtin:games, builtin:3d, builtin:windows, builtin:folder, builtin:tools) or a custom .svg/.png/.ico file path."
    - shortcuts:
      - '%APPDATA%\Microsoft\Internet Explorer\Quick Launch\User Pinned\TaskBar\File Explorer.lnk'
      $name: Shortcuts
      $description: "Paths to pinned .lnk files or shell:AppsFolder\\<AppUserModelId> entries. You can also drag any pinned taskbar icon directly onto a folder."
  $name: Groups
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#undef NTDDI_VERSION
#define NTDDI_VERSION 0x0A000003

#include <windows.h>
#include <windowsx.h>
#include <d2d1_3.h>
#include <d2d1svg.h>
#include <dwmapi.h>
#include <objbase.h>
#include <propkey.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <wincodec.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.h>

using namespace winrt;
using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Automation;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Input;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Media::Imaging;

namespace {

constexpr wchar_t kHostName[] = L"WindhawkTaskbarShortcutDrawers";
constexpr wchar_t kUngroupBarName[] = L"WindhawkTaskbarShortcutUngroupBar";
constexpr wchar_t kDragGhostName[] = L"WindhawkTaskbarShortcutDragGhost";
constexpr wchar_t kMetricsName[] = L"WindhawkTaskbarSystemInfo";
constexpr wchar_t kFlyoutClassName[] = L"WindhawkTaskbarDrawerThumbFlyout";
constexpr wchar_t kCtxMenuClassName[] = L"WindhawkTaskbarDrawerCtxMenu";

struct ShortcutItem {
    std::wstring path;
    std::wstring label;
    std::wstring appId;
    std::wstring targetExe;
};

struct GroupItem {
    std::wstring name;
    std::wstring icon;
    std::vector<ShortcutItem> shortcuts;
};

struct Settings {
    int iconSize = 32;
    int slideMs = 180;
    std::vector<GroupItem> groups;
};

struct ButtonAlert {
    bool hasAttention = false;
    bool hasBadge = false;
    int badgeCount = 0;

    bool operator==(ButtonAlert const&) const = default;
    bool Any() const { return hasAttention || hasBadge || badgeCount > 0; }
};

struct RunningState {
    int count = 0;
    bool active = false;
    bool operator==(RunningState const&) const = default;
};

struct BadgeUi {
    Border cardFront{nullptr};
    Border stackBack{nullptr};
    Image iconImage{nullptr};
    Border pill{nullptr};
    TextBlock text{nullptr};
    Border runningIndicator{nullptr};
};

struct ButtonEvents {
    Border element{nullptr};
    winrt::event_token rightTapped{};
    winrt::event_token pressed{};
    winrt::event_token moved{};
    winrt::event_token released{};
    winrt::event_token captureLost{};
    winrt::event_token canceled{};
    winrt::event_token entered{};
    winrt::event_token exited{};
};

struct ShortcutUi {
    Border button{nullptr};
    ImageSource icon{nullptr};
    BadgeUi badge;
    ButtonEvents events;
    bool hovered = false;
    ButtonAlert alert;
    RunningState running;
};

struct DrawerUi {
    std::wstring groupName;
    Border chrome{nullptr};
    Border category{nullptr};
    BadgeUi categoryBadge;
    Border clip{nullptr};
    StackPanel items{nullptr};
    ButtonEvents categoryEvents;
    std::vector<ShortcutUi> shortcuts;
    bool isOpen = false;
    double targetWidth = 0;
    double currentWidth = 0;
    bool categoryHovered = false;
    ButtonAlert alert;
    RunningState running;
};

struct HiddenButton {
    FrameworkElement button{nullptr};
    Visibility visibility = Visibility::Visible;
    double width = 0;
    double minWidth = 0;
    double opacity = 1;
    bool hitTest = true;
    Thickness margin{};
};

struct ShiftedButton {
    FrameworkElement button{nullptr};
    Thickness baseMargin{};
};

struct FrameLoadedSub {
    winrt::weak_ref<FrameworkElement> frame;
    winrt::event_token token{};
};

enum class DragKind {
    None,
    ExternalTaskButton,
    Folder,
    Shortcut,
};

enum class DragAction {
    None,
    ReorderFolder,
    ReorderInGroup,
    MoveToGroup,
    UngroupToTaskbar,
};

struct TaskbarDrawerInstance {
    HWND hwnd = nullptr;
    bool isSecondary = false;
    Grid root{nullptr};
    FrameworkElement repeater{nullptr};
    StackPanel host{nullptr};
    Border ungroupIndicator{nullptr};
    Border dragGhost{nullptr};
    Image dragGhostImage{nullptr};
    double lastMetricsWidth = 0;

    std::vector<DrawerUi> drawers;
    std::vector<std::wstring> openGroupNames;
    std::vector<HiddenButton> hiddenButtons;
    std::vector<ShiftedButton> shiftedButtons;

    bool syncing = false;
    DispatcherTimer slideTimer{nullptr};
    DispatcherTimer syncTimer{nullptr};
    DispatcherTimer extDragTimer{nullptr};
    winrt::event_token slideTickToken{};
    winrt::event_token syncTickToken{};
    winrt::event_token extDragTickToken{};

    IInspectable pressHandler{nullptr};
    IInspectable moveHandler{nullptr};
    IInspectable releaseHandler{nullptr};
    bool handlersAttached = false;

    bool pointerDown = false;
    bool dragMoved = false;
    DragKind dragKind = DragKind::None;
    DragAction dragAction = DragAction::None;
    int dragSrcGroup = -1;
    int dragSrcShortcut = -1;
    int dragDstGroup = -1;
    int dragDstSlot = -1;
    Point pressPoint{};
    std::wstring dragName;
    std::wstring dragAutoId;
    UIElement dragCapturedEl{nullptr};
    bool dragPointerCaptured = false;
    double dragHostLeft = 0;
    double dragHostRight = 0;
    std::vector<double> dragSlotLefts;
    std::vector<double> dragSlotWidths;
    std::vector<double> dragItemsLefts;
};

struct AppWindowInfo {
    HWND hwnd = nullptr;
    std::wstring title;
    std::wstring exe;
    std::wstring className;
};

struct FlyoutCard {
    HWND targetHwnd = nullptr;
    std::wstring title;
    HICON icon = nullptr;
    HTHUMBNAIL thumb = nullptr;
    RECT cardRect{};
    RECT closeRect{};
    RECT thumbRect{};
};

struct ThumbnailFlyoutState {
    HWND hwnd = nullptr;
    bool classRegistered = false;
    std::wstring ownerKey;
    std::vector<FlyoutCard> cards;
    int hoverCard = -1;
    bool hoverClose = false;
    bool trackingMouse = false;
    HFONT titleFont = nullptr;
    HFONT closeFont = nullptr;
    double dpiScale = 1.0;
};

enum class CtxMenuAction {
    Launch,
    Ungroup,
    CloseAll,
};

struct CtxMenuEntry {
    CtxMenuAction action = CtxMenuAction::Launch;
    std::wstring label;
    wchar_t glyph = 0;
    HICON icon = nullptr;
    RECT rect{};
};

struct ContextMenuState {
    HWND hwnd = nullptr;
    bool classRegistered = false;
    std::vector<CtxMenuEntry> items;
    std::vector<HWND> targetWindows;
    std::wstring shortcutPath;
    int groupIndex = -1;
    int shortcutIndex = -1;
    int hoverItem = -1;
    bool trackingMouse = false;
    HFONT textFont = nullptr;
    HFONT glyphFont = nullptr;
    double dpiScale = 1.0;
};

Settings g_settings;
std::atomic<bool> g_unloading{false};
std::atomic<bool> g_taskbarViewHookAttempted{false};

[[clang::no_destroy]] std::optional<std::vector<std::unique_ptr<TaskbarDrawerInstance>>> g_instances;
std::vector<FrameLoadedSub> g_frameLoadedSubs;
ThumbnailFlyoutState g_flyout;
ContextMenuState g_ctxMenu;

bool BuildUi(TaskbarDrawerInstance& inst, Grid root);
void RemoveUi(TaskbarDrawerInstance& inst);
void ToggleGroup(TaskbarDrawerInstance& inst, size_t groupIndex);
void OpenGroup(TaskbarDrawerInstance& inst, size_t groupIndex);
void UpdateCategoryHighlights(TaskbarDrawerInstance& inst);
void UpdateShortcutHighlight(ShortcutUi& ui);
void ApplyToAllTaskbars();
void HideFlyout();
void HideContextMenu();
void DestroyContextMenuWindow();
void LaunchShortcut(std::wstring const& path, std::wstring const& label = L"");
void CommitShortcutUngroup(int srcGroup, int srcShortcut);
void CancelDrag(TaskbarDrawerInstance& inst);

int ButtonWidthPx() {
    return std::clamp(g_settings.iconSize + 10, 34, 52);
}

int ButtonHeightPx() {
    return std::clamp(g_settings.iconSize + 10, 38, 44);
}

int SlotOuterWidthPx() {
    return ButtonWidthPx() + 2;
}

double ComputeHostWidth(TaskbarDrawerInstance const& inst) {
    double total = 0;
    double catOuter = static_cast<double>(SlotOuterWidthPx());
    for (auto const& drawer : inst.drawers) {
        total += 6.0 + catOuter + std::max(0.0, drawer.currentWidth);
    }
    return total;
}

std::wstring ExpandPath(std::wstring path) {
    if (path.empty()) return path;
    DWORD needed = ExpandEnvironmentStringsW(path.c_str(), nullptr, 0);
    if (!needed) return path;
    std::wstring expanded(needed, L'\0');
    ExpandEnvironmentStringsW(path.c_str(), expanded.data(), needed);
    if (!expanded.empty() && expanded.back() == L'\0') expanded.pop_back();
    return expanded;
}

std::wstring ReadSetting(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value ? value : L"";
    Wh_FreeStringSetting(value);
    return result;
}

std::wstring TrimCopy(std::wstring value) {
    while (!value.empty() && iswspace(value.front())) value.erase(value.begin());
    while (!value.empty() && iswspace(value.back())) value.pop_back();
    return value;
}

std::wstring ToLowerCopy(std::wstring value) {
    std::transform(value.begin(), value.end(), value.begin(), towlower);
    return value;
}

std::wstring CollapseSpaces(std::wstring value) {
    std::wstring out;
    bool space = false;
    for (wchar_t ch : value) {
        if (iswspace(ch)) {
            space = !out.empty();
            continue;
        }
        if (space) {
            out.push_back(L' ');
            space = false;
        }
        out.push_back(static_cast<wchar_t>(towlower(ch)));
    }
    return out;
}

std::wstring ExtractAppsFolderAppId(std::wstring const& path) {
    std::wstring lower = ToLowerCopy(path);
    constexpr wchar_t kPrefix[] = L"shell:appsfolder\\";
    if (lower.rfind(kPrefix, 0) == 0) {
        return TrimCopy(lower.substr(wcslen(kPrefix)));
    }
    return L"";
}

std::wstring ResolveShellDisplayName(std::wstring const& path) {
    if (path.empty()) return L"";
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool uninit = SUCCEEDED(com);
    std::wstring result;
    IShellItem* item = nullptr;
    if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                              IID_PPV_ARGS(&item))) &&
        item) {
        PWSTR name = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) && name) {
            result = TrimCopy(name);
            CoTaskMemFree(name);
        }
        item->Release();
    }
    if (uninit) CoUninitialize();
    return result;
}

std::wstring ResolveShortcutAppId(std::wstring const& path) {
    std::wstring appsFolderId = ExtractAppsFolderAppId(path);
    if (!appsFolderId.empty()) return appsFolderId;
    if (path.size() < 4 || _wcsicmp(path.c_str() + path.size() - 4, L".lnk") != 0) {
        return L"";
    }
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool uninit = SUCCEEDED(com);
    std::wstring appId;
    IShellLinkW* link = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                   IID_IShellLinkW, reinterpret_cast<void**>(&link))) &&
        link) {
        IPersistFile* file = nullptr;
        if (SUCCEEDED(link->QueryInterface(IID_IPersistFile,
                                           reinterpret_cast<void**>(&file))) &&
            file) {
            if (SUCCEEDED(file->Load(path.c_str(), STGM_READ))) {
                IPropertyStore* store = nullptr;
                if (SUCCEEDED(link->QueryInterface(IID_IPropertyStore,
                                                   reinterpret_cast<void**>(&store))) &&
                    store) {
                    PROPVARIANT pv;
                    PropVariantInit(&pv);
                    if (SUCCEEDED(store->GetValue(PKEY_AppUserModel_ID, &pv))) {
                        if (pv.vt == VT_LPWSTR && pv.pwszVal && pv.pwszVal[0]) {
                            appId = TrimCopy(ToLowerCopy(pv.pwszVal));
                        }
                        PropVariantClear(&pv);
                    }
                    store->Release();
                }
            }
            file->Release();
        }
        link->Release();
    }
    if (uninit) CoUninitialize();
    return appId;
}

std::wstring ShortcutLabel(std::wstring const& path) {
    if (!ExtractAppsFolderAppId(path).empty()) {
        std::wstring display = ResolveShellDisplayName(path);
        if (!display.empty()) return display;
    }
    std::wstring label = path;
    size_t slash = label.find_last_of(L"\\/");
    if (slash != std::wstring::npos) label = label.substr(slash + 1);
    if (label.size() > 4 && _wcsicmp(label.c_str() + label.size() - 4, L".lnk") == 0) {
        label.resize(label.size() - 4);
    }
    return TrimCopy(label);
}

std::wstring ResolveShortcutExe(std::wstring const& path) {
    if (path.rfind(L"shell:", 0) == 0) return L"";
    std::wstring target = path;
    std::wstring args;
    if (path.size() >= 4 && _wcsicmp(path.c_str() + path.size() - 4, L".lnk") == 0) {
        HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        bool uninit = SUCCEEDED(com);
        IShellLinkW* link = nullptr;
        if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                       IID_IShellLinkW, reinterpret_cast<void**>(&link))) &&
            link) {
            IPersistFile* file = nullptr;
            if (SUCCEEDED(link->QueryInterface(IID_IPersistFile,
                                               reinterpret_cast<void**>(&file))) &&
                file) {
                if (SUCCEEDED(file->Load(path.c_str(), STGM_READ))) {
                    wchar_t resolved[MAX_PATH]{};
                    if (SUCCEEDED(link->GetPath(resolved, MAX_PATH, nullptr, SLGP_RAWPATH)) &&
                        resolved[0]) {
                        target = resolved;
                    }
                    wchar_t argBuf[1024]{};
                    if (SUCCEEDED(link->GetArguments(argBuf, ARRAYSIZE(argBuf))) &&
                        argBuf[0]) {
                        args = argBuf;
                    }
                }
                file->Release();
            }
            link->Release();
        }
        if (uninit) CoUninitialize();
    }

    size_t slash = target.find_last_of(L"\\/");
    std::wstring exe = ToLowerCopy(slash != std::wstring::npos ? target.substr(slash + 1) : target);

    // Squirrel launchers (Discord, GitHub Desktop) point to Update.exe --processStart App.exe
    if (exe == L"update.exe" && !args.empty()) {
        std::wstring lowerArgs = ToLowerCopy(args);
        size_t pos = lowerArgs.find(L"--processstart");
        if (pos != std::wstring::npos) {
            pos += wcslen(L"--processstart");
            while (pos < args.size() && (iswspace(args[pos]) || args[pos] == L'=' || args[pos] == L'"')) {
                pos++;
            }
            size_t end = pos;
            while (end < args.size() && !iswspace(args[end]) && args[end] != L'"') {
                end++;
            }
            if (end > pos) {
                std::wstring started = ToLowerCopy(args.substr(pos, end - pos));
                size_t s2 = started.find_last_of(L"\\/");
                exe = s2 != std::wstring::npos ? started.substr(s2 + 1) : started;
            }
        }
    }
    return exe;
}

std::wstring NormalizeButtonName(std::wstring name) {
    name = TrimCopy(std::move(name));
    std::wstring lower = CollapseSpaces(name);
    constexpr wchar_t kPinned[] = L" pinned";
    if (lower.size() > wcslen(kPinned) &&
        lower.compare(lower.size() - wcslen(kPinned), wcslen(kPinned), kPinned) == 0) {
        lower.resize(lower.size() - wcslen(kPinned));
        lower = TrimCopy(lower);
    }
    size_t dash = lower.rfind(L" - ");
    if (dash != std::wstring::npos) {
        std::wstring tail = lower.substr(dash + 3);
        if (tail.find(L"running window") != std::wstring::npos) {
            lower.resize(dash);
        }
    }
    return TrimCopy(lower);
}

std::wstring NormalizeAutomationAppId(std::wstring autoId) {
    autoId = TrimCopy(ToLowerCopy(std::move(autoId)));
    constexpr wchar_t kAppIdPrefix[] = L"appid:";
    if (autoId.rfind(kAppIdPrefix, 0) == 0) {
        autoId = TrimCopy(autoId.substr(wcslen(kAppIdPrefix)));
    }
    return autoId;
}

bool NameMatchesShortcut(std::wstring const& buttonName,
                         std::wstring const& shortcutLabel) {
    if (buttonName.empty() || shortcutLabel.empty()) return false;
    return NormalizeButtonName(buttonName) == CollapseSpaces(shortcutLabel);
}

std::wstring ButtonName(FrameworkElement const& button) {
    try {
        auto name = AutomationProperties::GetName(button);
        if (!name.empty()) return name.c_str();
    } catch (...) {
    }
    return L"";
}

std::wstring ButtonAutoId(FrameworkElement const& button) {
    try {
        auto id = AutomationProperties::GetAutomationId(button);
        if (!id.empty()) return id.c_str();
    } catch (...) {
    }
    return L"";
}

std::wstring ButtonHelpText(FrameworkElement const& button) {
    try {
        auto help = AutomationProperties::GetHelpText(button);
        if (!help.empty()) return help.c_str();
    } catch (...) {
    }
    return L"";
}

bool ButtonMatchesShortcut(std::wstring const& buttonName,
                           std::wstring const& normalizedAutoId,
                           ShortcutItem const& shortcut) {
    if (!shortcut.appId.empty() && !normalizedAutoId.empty() &&
        normalizedAutoId == shortcut.appId) {
        return true;
    }
    if (!shortcut.targetExe.empty() && !normalizedAutoId.empty() &&
        shortcut.targetExe != L"update.exe" &&
        shortcut.targetExe != L"chrome_proxy.exe" &&
        shortcut.targetExe != L"launcher.exe") {
        std::wstring suffix = L"\\" + shortcut.targetExe;
        if (normalizedAutoId.size() >= suffix.size() &&
            normalizedAutoId.compare(normalizedAutoId.size() - suffix.size(),
                                     suffix.size(), suffix) == 0) {
            return true;
        }
    }
    return NameMatchesShortcut(buttonName, shortcut.label);
}

struct DropRecord {
    std::wstring groupName;
    std::wstring label;
    std::wstring path;
};

struct UngroupedRecord {
    std::wstring label;
    std::wstring appId;
    std::wstring path;
};

std::wstring ShortcutKey(ShortcutItem const& item) {
    return !item.appId.empty() ? item.appId : CollapseSpaces(item.label);
}

std::wstring ReadLocalString(std::wstring const& key) {
    wchar_t buf[4096]{};
    if (Wh_GetStringValue(key.c_str(), buf, ARRAYSIZE(buf)) && buf[0]) {
        return buf;
    }
    return L"";
}

std::vector<std::wstring> SplitTabs(std::wstring const& s) {
    std::vector<std::wstring> parts;
    size_t start = 0;
    while (start <= s.size()) {
        size_t tab = s.find(L'\t', start);
        if (tab == std::wstring::npos) {
            parts.push_back(s.substr(start));
            break;
        }
        parts.push_back(s.substr(start, tab - start));
        start = tab + 1;
    }
    return parts;
}

std::wstring SanitizeStorageKey(std::wstring const& name) {
    std::wstring out;
    for (wchar_t ch : name) {
        if (iswalnum(ch)) {
            out.push_back(static_cast<wchar_t>(towlower(ch)));
        } else {
            out.push_back(L'_');
        }
    }
    return out.empty() ? L"group" : out;
}

std::vector<DropRecord> ReadAllDrops() {
    std::vector<DropRecord> drops;
    for (int i = 0; i < 64; i++) {
        std::wstring line = ReadLocalString(L"drop" + std::to_wstring(i));
        if (line.empty()) break;
        auto parts = SplitTabs(line);
        if (parts.size() >= 3 && !parts[0].empty() && !parts[1].empty() && !parts[2].empty()) {
            drops.push_back({parts[0], parts[1], parts[2]});
        }
    }
    return drops;
}

void WriteAllDrops(std::vector<DropRecord> const& drops) {
    size_t count = std::min<size_t>(drops.size(), 64);
    for (size_t i = 0; i < count; i++) {
        std::wstring val = drops[i].groupName + L"\t" + drops[i].label + L"\t" + drops[i].path;
        Wh_SetStringValue((L"drop" + std::to_wstring(i)).c_str(), val.c_str());
    }
    for (size_t i = count; i < std::min<size_t>(count + 8, 64); i++) {
        Wh_SetStringValue((L"drop" + std::to_wstring(i)).c_str(), L"");
    }
}

std::vector<UngroupedRecord> ReadAllUngrouped() {
    std::vector<UngroupedRecord> list;
    for (int i = 0; i < 64; i++) {
        std::wstring line = ReadLocalString(L"ungrouped" + std::to_wstring(i));
        if (line.empty()) break;
        auto parts = SplitTabs(line);
        if (parts.size() >= 3) {
            list.push_back({parts[0], parts[1], parts[2]});
        } else if (!parts.empty() && !parts[0].empty()) {
            list.push_back({parts[0], L"", L""});
        }
    }
    return list;
}

void WriteAllUngrouped(std::vector<UngroupedRecord> const& list) {
    size_t count = std::min<size_t>(list.size(), 64);
    for (size_t i = 0; i < count; i++) {
        std::wstring val = list[i].label + L"\t" + list[i].appId + L"\t" + list[i].path;
        Wh_SetStringValue((L"ungrouped" + std::to_wstring(i)).c_str(), val.c_str());
    }
    for (size_t i = count; i < std::min<size_t>(count + 8, 64); i++) {
        Wh_SetStringValue((L"ungrouped" + std::to_wstring(i)).c_str(), L"");
    }
}

void SaveGroupOrder() {
    std::wstring val;
    for (size_t i = 0; i < g_settings.groups.size(); i++) {
        if (i > 0) val += L"\t";
        val += g_settings.groups[i].name;
    }
    Wh_SetStringValue(L"groupOrder", val.c_str());
}

void SaveGroupShortcutOrder(GroupItem const& group) {
    std::wstring val;
    for (size_t i = 0; i < group.shortcuts.size(); i++) {
        if (i > 0) val += L"\t";
        val += ShortcutKey(group.shortcuts[i]);
    }
    std::wstring key = L"order_" + SanitizeStorageKey(group.name);
    Wh_SetStringValue(key.c_str(), val.c_str());
}

bool ShortcutMatchesIdentity(ShortcutItem const& item,
                             std::wstring const& label,
                             std::wstring const& appId,
                             std::wstring const& path) {
    if (!appId.empty() && !item.appId.empty() && item.appId == appId) return true;
    if (!label.empty() && CollapseSpaces(item.label) == CollapseSpaces(label)) return true;
    if (!path.empty() && ToLowerCopy(ExpandPath(item.path)) == ToLowerCopy(ExpandPath(path))) {
        return true;
    }
    return false;
}

void LoadSettings() {
    g_settings.iconSize = std::clamp(Wh_GetIntSetting(L"iconSize"), 20, 44);
    g_settings.slideMs = std::clamp(Wh_GetIntSetting(L"slideMs"), 0, 600);
    g_settings.groups.clear();

    for (int groupIndex = 0; groupIndex < 16; groupIndex++) {
        std::wstring name =
            ReadSetting((L"groups[" + std::to_wstring(groupIndex) + L"].name").c_str());
        if (name.empty()) break;
        GroupItem group;
        group.name = name;
        group.icon = ExpandPath(ReadSetting(
            (L"groups[" + std::to_wstring(groupIndex) + L"].icon").c_str()));
        for (int shortcutIndex = 0; shortcutIndex < 24; shortcutIndex++) {
            std::wstring path = ExpandPath(ReadSetting(
                (L"groups[" + std::to_wstring(groupIndex) + L"].shortcuts[" +
                 std::to_wstring(shortcutIndex) + L"]")
                    .c_str()));
            if (path.empty()) break;
            group.shortcuts.push_back({path, ShortcutLabel(path),
                                       ResolveShortcutAppId(path),
                                       ResolveShortcutExe(path)});
        }
        g_settings.groups.push_back(std::move(group));
    }

    // Apply dropped / cross-folder moved shortcuts from LocalStorage
    for (auto const& drop : ReadAllDrops()) {
        std::wstring path = ExpandPath(drop.path);
        std::wstring appId = ResolveShortcutAppId(path);
        std::wstring targetExe = ResolveShortcutExe(path);
        for (auto& group : g_settings.groups) {
            auto& shortcuts = group.shortcuts;
            shortcuts.erase(std::remove_if(shortcuts.begin(), shortcuts.end(),
                                           [&](ShortcutItem const& item) {
                                               return ShortcutMatchesIdentity(
                                                   item, drop.label, appId, path);
                                           }),
                            shortcuts.end());
        }
        for (auto& group : g_settings.groups) {
            if (_wcsicmp(group.name.c_str(), drop.groupName.c_str()) == 0) {
                group.shortcuts.push_back({path, drop.label, appId, targetExe});
                break;
            }
        }
    }

    // Apply explicitly ungrouped shortcuts (dragged out onto the taskbar)
    for (auto const& ug : ReadAllUngrouped()) {
        for (auto& group : g_settings.groups) {
            auto& shortcuts = group.shortcuts;
            shortcuts.erase(std::remove_if(shortcuts.begin(), shortcuts.end(),
                                           [&](ShortcutItem const& item) {
                                               return ShortcutMatchesIdentity(
                                                   item, ug.label, ug.appId, ug.path);
                                           }),
                            shortcuts.end());
        }
    }

    // Apply saved folder order
    std::wstring savedGroupOrder = ReadLocalString(L"groupOrder");
    if (!savedGroupOrder.empty()) {
        auto orderNames = SplitTabs(savedGroupOrder);
        std::vector<GroupItem> ordered;
        ordered.reserve(g_settings.groups.size());
        std::vector<bool> used(g_settings.groups.size(), false);
        for (auto const& wantName : orderNames) {
            for (size_t i = 0; i < g_settings.groups.size(); i++) {
                if (!used[i] && _wcsicmp(g_settings.groups[i].name.c_str(), wantName.c_str()) == 0) {
                    ordered.push_back(std::move(g_settings.groups[i]));
                    used[i] = true;
                    break;
                }
            }
        }
        for (size_t i = 0; i < g_settings.groups.size(); i++) {
            if (!used[i]) ordered.push_back(std::move(g_settings.groups[i]));
        }
        g_settings.groups = std::move(ordered);
    }

    // Apply saved per-group shortcut order
    for (auto& group : g_settings.groups) {
        std::wstring savedOrder = ReadLocalString(L"order_" + SanitizeStorageKey(group.name));
        if (savedOrder.empty()) continue;
        auto keys = SplitTabs(savedOrder);
        std::vector<ShortcutItem> ordered;
        ordered.reserve(group.shortcuts.size());
        std::vector<bool> used(group.shortcuts.size(), false);
        for (auto const& wantKey : keys) {
            for (size_t i = 0; i < group.shortcuts.size(); i++) {
                if (!used[i] &&
                    (ShortcutKey(group.shortcuts[i]) == wantKey ||
                     CollapseSpaces(group.shortcuts[i].label) == wantKey)) {
                    ordered.push_back(std::move(group.shortcuts[i]));
                    used[i] = true;
                    break;
                }
            }
        }
        for (size_t i = 0; i < group.shortcuts.size(); i++) {
            if (!used[i]) ordered.push_back(std::move(group.shortcuts[i]));
        }
        group.shortcuts = std::move(ordered);
    }
}

// ============================================================================
// Top-level taskbar window enumeration & matching
// ============================================================================

std::vector<AppWindowInfo> EnumerateTaskbarEligibleWindows() {
    std::vector<AppWindowInfo> result;
    EnumWindows(
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            if (!IsWindowVisible(hwnd)) return TRUE;
            if (GetWindow(hwnd, GW_OWNER) != nullptr) return TRUE;
            LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
            if (ex & WS_EX_TOOLWINDOW) return TRUE;
            int cloaked = 0;
            if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
                cloaked != 0) {
                return TRUE;
            }
            wchar_t titleBuf[256]{};
            if (InternalGetWindowText(hwnd, titleBuf, ARRAYSIZE(titleBuf)) <= 0) return TRUE;
            wchar_t clsBuf[128]{};
            GetClassNameW(hwnd, clsBuf, ARRAYSIZE(clsBuf));
            if (_wcsicmp(clsBuf, kFlyoutClassName) == 0 ||
                _wcsicmp(clsBuf, L"Shell_TrayWnd") == 0 ||
                _wcsicmp(clsBuf, L"Shell_SecondaryTrayWnd") == 0 ||
                _wcsicmp(clsBuf, L"Progman") == 0 ||
                _wcsicmp(clsBuf, L"WorkerW") == 0) {
                return TRUE;
            }

            DWORD pid = 0;
            GetWindowThreadProcessId(hwnd, &pid);
            if (!pid) return TRUE;

            std::wstring exe;
            if (HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
                wchar_t image[MAX_PATH]{};
                DWORD len = MAX_PATH;
                if (QueryFullProcessImageNameW(proc, 0, image, &len)) {
                    std::wstring full = image;
                    size_t slash = full.find_last_of(L"\\/");
                    exe = ToLowerCopy(slash != std::wstring::npos ? full.substr(slash + 1) : full);
                }
                CloseHandle(proc);
            }
            if (exe.empty()) return TRUE;

            // For UWP ApplicationFrameHost windows, also check inner CoreWindow process if possible.
            if (exe == L"applicationframehost.exe") {
                struct CoreFind {
                    DWORD hostPid;
                    std::wstring childExe;
                } cf{pid, L""};
                EnumChildWindows(
                    hwnd,
                    [](HWND child, LPARAM lp) -> BOOL {
                        auto* c = reinterpret_cast<CoreFind*>(lp);
                        DWORD cpid = 0;
                        GetWindowThreadProcessId(child, &cpid);
                        if (cpid && cpid != c->hostPid) {
                            if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, cpid)) {
                                wchar_t img[MAX_PATH]{};
                                DWORD l = MAX_PATH;
                                if (QueryFullProcessImageNameW(p, 0, img, &l)) {
                                    std::wstring full = img;
                                    size_t sl = full.find_last_of(L"\\/");
                                    c->childExe = ToLowerCopy(sl != std::wstring::npos ? full.substr(sl + 1) : full);
                                }
                                CloseHandle(p);
                            }
                            if (!c->childExe.empty()) return FALSE;
                        }
                        return TRUE;
                    },
                    reinterpret_cast<LPARAM>(&cf));
                if (!cf.childExe.empty()) {
                    exe = cf.childExe;
                }
            }

            auto* list = reinterpret_cast<std::vector<AppWindowInfo>*>(lParam);
            list->push_back({hwnd, titleBuf, std::move(exe), clsBuf});
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));

    // Keep consistent left-to-right ordering across repeated opens.
    std::sort(result.begin(), result.end(), [](AppWindowInfo const& a, AppWindowInfo const& b) {
        return reinterpret_cast<uintptr_t>(a.hwnd) < reinterpret_cast<uintptr_t>(b.hwnd);
    });
    return result;
}

bool WindowMatchesShortcut(AppWindowInfo const& win, ShortcutItem const& shortcut) {
    std::wstring labelLower = ToLowerCopy(shortcut.label);
    std::wstring titleLower = ToLowerCopy(win.title);

    // File Explorer
    if (shortcut.targetExe == L"explorer.exe" ||
        shortcut.appId == L"microsoft.windows.explorer" ||
        labelLower == L"file explorer") {
        return win.exe == L"explorer.exe" && _wcsicmp(win.className.c_str(), L"CabinetWClass") == 0;
    }

    // Well-known UWP / Store apps via AppID
    if (!shortcut.appId.empty()) {
        if (shortcut.appId.find(L"outlookforwindows") != std::wstring::npos) {
            return win.exe == L"olk.exe" || titleLower.find(L"outlook") != std::wstring::npos;
        }
        if (shortcut.appId.find(L"windowsterminal") != std::wstring::npos) {
            return win.exe == L"windowsterminal.exe";
        }
        if (shortcut.appId.find(L"yourphone") != std::wstring::npos) {
            return win.exe == L"phoneexperiencehost.exe" ||
                   titleLower.find(L"phone link") != std::wstring::npos;
        }
        if (shortcut.appId.find(L"gamingapp") != std::wstring::npos) {
            return win.exe == L"xboxpcapp.exe" || win.exe == L"xboxapp.exe" ||
                   titleLower == L"xbox" || titleLower.find(L"xbox") != std::wstring::npos;
        }
        if (shortcut.appId.find(L"minecraft") != std::wstring::npos) {
            return win.exe.find(L"minecraft") != std::wstring::npos ||
                   titleLower.find(L"minecraft") != std::wstring::npos;
        }
        if (shortcut.targetExe.empty() && !labelLower.empty() &&
            titleLower.find(labelLower) != std::wstring::npos) {
            return true;
        }
    }

    // Chrome PWA shortcuts (chrome_proxy.exe -> match PWA exe or Chrome window with PWA title)
    if (shortcut.targetExe == L"chrome_proxy.exe") {
        if (!labelLower.empty()) {
            if (win.exe == labelLower + L".exe") return true;
            if ((win.exe == L"chrome.exe" || win.exe == L"chrome_proxy.exe") &&
                titleLower.find(labelLower) != std::wstring::npos) {
                return true;
            }
        }
        return false;
    }

    // Standard Win32 / Electron apps matched by resolved executable name
    if (!shortcut.targetExe.empty()) {
        if (win.exe == shortcut.targetExe) return true;
        // Fusion / launcher wrappers where launcher exe differs from main app exe
        if (shortcut.targetExe == L"fusionlauncher.exe" &&
            (win.exe == L"fusion360.exe" || titleLower.find(L"fusion") != std::wstring::npos)) {
            return true;
        }
        if (shortcut.targetExe == L"launcher.exe" && !labelLower.empty() &&
            titleLower.find(labelLower) != std::wstring::npos) {
            return true;
        }
    }

    return false;
}

std::vector<AppWindowInfo> CollectWindowsForShortcut(
    std::vector<AppWindowInfo> const& allWindows,
    ShortcutItem const& shortcut) {
    std::vector<AppWindowInfo> matched;
    for (auto const& w : allWindows) {
        if (WindowMatchesShortcut(w, shortcut)) {
            matched.push_back(w);
        }
    }
    return matched;
}

// ============================================================================
// Native Windows 11 Live DWM Thumbnail Preview Flyout
// ============================================================================

HICON GetWindowSmallIcon(HWND target) {
    DWORD_PTR res = 0;
    if (SendMessageTimeoutW(target, WM_GETICON, ICON_SMALL2, 0, SMTO_ABORTIFHUNG, 50, &res) && res) {
        return reinterpret_cast<HICON>(res);
    }
    if (SendMessageTimeoutW(target, WM_GETICON, ICON_SMALL, 0, SMTO_ABORTIFHUNG, 50, &res) && res) {
        return reinterpret_cast<HICON>(res);
    }
    if (SendMessageTimeoutW(target, WM_GETICON, ICON_BIG, 0, SMTO_ABORTIFHUNG, 50, &res) && res) {
        return reinterpret_cast<HICON>(res);
    }
    HICON icon = reinterpret_cast<HICON>(GetClassLongPtrW(target, GCLP_HICONSM));
    if (!icon) icon = reinterpret_cast<HICON>(GetClassLongPtrW(target, GCLP_HICON));
    return icon;
}

void ClearFlyoutCards() {
    for (auto& c : g_flyout.cards) {
        if (c.thumb) {
            DwmUnregisterThumbnail(c.thumb);
            c.thumb = nullptr;
        }
    }
    g_flyout.cards.clear();
    g_flyout.hoverCard = -1;
    g_flyout.hoverClose = false;
}

void HideFlyout() {
    ClearFlyoutCards();
    g_flyout.ownerKey.clear();
    if (g_flyout.hwnd && IsWindow(g_flyout.hwnd)) {
        ShowWindow(g_flyout.hwnd, SW_HIDE);
    }
}

void FocusTargetWindow(HWND target) {
    if (!target || !IsWindow(target)) return;
    if (IsIconic(target)) {
        ShowWindowAsync(target, SW_RESTORE);
    }
    SetForegroundWindow(target);
}

void PaintFlyout(HWND hwnd, HDC hdc) {
    RECT rc{};
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ oldBmp = SelectObject(mem, bmp);

    HBRUSH bg = CreateSolidBrush(RGB(32, 32, 34));
    FillRect(mem, &rc, bg);
    DeleteObject(bg);

    SetBkMode(mem, TRANSPARENT);
    double s = g_flyout.dpiScale;
    int iconSz = static_cast<int>(std::round(16 * s));

    for (size_t i = 0; i < g_flyout.cards.size(); i++) {
        auto const& card = g_flyout.cards[i];
        bool hovered = static_cast<int>(i) == g_flyout.hoverCard;

        // Card background
        HBRUSH cardBrush = CreateSolidBrush(hovered ? RGB(54, 54, 58) : RGB(40, 40, 44));
        HPEN cardPen = CreatePen(PS_SOLID, 1, hovered ? RGB(92, 92, 98) : RGB(56, 56, 62));
        HGDIOBJ oldBr = SelectObject(mem, cardBrush);
        HGDIOBJ oldPen = SelectObject(mem, cardPen);
        int rad = static_cast<int>(std::round(8 * s));
        RoundRect(mem, card.cardRect.left, card.cardRect.top,
                  card.cardRect.right, card.cardRect.bottom, rad, rad);
        SelectObject(mem, oldBr);
        SelectObject(mem, oldPen);
        DeleteObject(cardBrush);
        DeleteObject(cardPen);

        // Header icon
        int headerPad = static_cast<int>(std::round(8 * s));
        int headerH = card.thumbRect.top - card.cardRect.top;
        int iconY = card.cardRect.top + (headerH - iconSz) / 2;
        int textLeft = card.cardRect.left + headerPad;
        if (card.icon) {
            DrawIconEx(mem, textLeft, iconY, card.icon, iconSz, iconSz, 0, nullptr, DI_NORMAL);
            textLeft += iconSz + static_cast<int>(std::round(6 * s));
        }

        // Title
        RECT titleRc{textLeft, card.cardRect.top,
                     card.closeRect.left - static_cast<int>(std::round(4 * s)),
                     card.thumbRect.top};
        SetTextColor(mem, RGB(242, 242, 244));
        HGDIOBJ oldFont = SelectObject(mem, g_flyout.titleFont);
        DrawTextW(mem, card.title.c_str(), -1, &titleRc,
                  DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        SelectObject(mem, oldFont);

        // Close '×' button
        if (hovered) {
            if (g_flyout.hoverClose) {
                HBRUSH redBr = CreateSolidBrush(RGB(196, 43, 28));
                HPEN redPen = CreatePen(PS_SOLID, 1, RGB(196, 43, 28));
                HGDIOBJ ob = SelectObject(mem, redBr);
                HGDIOBJ op = SelectObject(mem, redPen);
                int cr = static_cast<int>(std::round(5 * s));
                RoundRect(mem, card.closeRect.left, card.closeRect.top,
                          card.closeRect.right, card.closeRect.bottom, cr, cr);
                SelectObject(mem, ob);
                SelectObject(mem, op);
                DeleteObject(redBr);
                DeleteObject(redPen);
            }
            SetTextColor(mem, RGB(255, 255, 255));
            HGDIOBJ of2 = SelectObject(mem, g_flyout.closeFont);
            RECT cr = card.closeRect;
            DrawTextW(mem, L"\u2715", -1, &cr,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            SelectObject(mem, of2);
        }

        // Subtle dark backing under DWM thumbnail area
        HBRUSH thumbBg = CreateSolidBrush(RGB(22, 22, 24));
        FillRect(mem, &card.thumbRect, thumbBg);
        DeleteObject(thumbBg);
    }

    BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
    SelectObject(mem, oldBmp);
    DeleteObject(bmp);
    DeleteDC(mem);
}

LRESULT CALLBACK FlyoutWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            PaintFlyout(hwnd, hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (!g_flyout.trackingMouse) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                g_flyout.trackingMouse = true;
            }
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int newCard = -1;
            bool newClose = false;
            for (size_t i = 0; i < g_flyout.cards.size(); i++) {
                if (PtInRect(&g_flyout.cards[i].cardRect, pt)) {
                    newCard = static_cast<int>(i);
                    newClose = PtInRect(&g_flyout.cards[i].closeRect, pt) != FALSE;
                    break;
                }
            }
            if (newCard != g_flyout.hoverCard || newClose != g_flyout.hoverClose) {
                g_flyout.hoverCard = newCard;
                g_flyout.hoverClose = newClose;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_flyout.trackingMouse = false;
            if (g_flyout.hoverCard != -1 || g_flyout.hoverClose) {
                g_flyout.hoverCard = -1;
                g_flyout.hoverClose = false;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONUP: {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            for (size_t i = 0; i < g_flyout.cards.size(); i++) {
                if (PtInRect(&g_flyout.cards[i].cardRect, pt)) {
                    HWND target = g_flyout.cards[i].targetHwnd;
                    if (PtInRect(&g_flyout.cards[i].closeRect, pt)) {
                        PostMessageW(target, WM_CLOSE, 0, 0);
                        HideFlyout();
                    } else {
                        HideFlyout();
                        FocusTargetWindow(target);
                    }
                    return 0;
                }
            }
            return 0;
        }
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                HideFlyout();
                return 0;
            }
            break;
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                HideFlyout();
                return 0;
            }
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

HMODULE GetModModuleHandle() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&FlyoutWndProc), &module);
    return module;
}

bool EnsureFlyoutWindow() {
    if (g_flyout.hwnd && IsWindow(g_flyout.hwnd)) return true;
    HMODULE hInst = GetModModuleHandle();
    if (!hInst) return false;
    if (!g_flyout.classRegistered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = FlyoutWndProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = kFlyoutClassName;
        if (!RegisterClassExW(&wc)) {
            return false;
        }
        g_flyout.classRegistered = true;
    }
    g_flyout.hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        kFlyoutClassName, L"",
        WS_POPUP | WS_CLIPCHILDREN,
        0, 0, 100, 100,
        nullptr, nullptr, hInst, nullptr);
    if (!g_flyout.hwnd) return false;

    BOOL dark = TRUE;
    DwmSetWindowAttribute(g_flyout.hwnd, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */,
                          &dark, sizeof(dark));
    DWORD corner = 2; /* DWMWCP_ROUND */
    DwmSetWindowAttribute(g_flyout.hwnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */,
                          &corner, sizeof(corner));
    COLORREF borderCol = RGB(74, 74, 80);
    DwmSetWindowAttribute(g_flyout.hwnd, 34 /* DWMWA_BORDER_COLOR */,
                          &borderCol, sizeof(borderCol));
    return true;
}

void DestroyFlyoutWindow() {
    DestroyContextMenuWindow();
    HideFlyout();
    if (g_flyout.hwnd) {
        if (IsWindow(g_flyout.hwnd)) DestroyWindow(g_flyout.hwnd);
        g_flyout.hwnd = nullptr;
    }
    if (g_flyout.titleFont) {
        DeleteObject(g_flyout.titleFont);
        g_flyout.titleFont = nullptr;
    }
    if (g_flyout.closeFont) {
        DeleteObject(g_flyout.closeFont);
        g_flyout.closeFont = nullptr;
    }
    if (g_flyout.classRegistered) {
        if (HMODULE hInst = GetModModuleHandle()) {
            UnregisterClassW(kFlyoutClassName, hInst);
        }
        g_flyout.classRegistered = false;
    }
}

void ShowThumbnailFlyout(TaskbarDrawerInstance const& inst,
                         FrameworkElement const& button,
                         std::wstring const& ownerKey,
                         std::vector<AppWindowInfo> const& windows) {
    if (windows.empty()) return;
    if (g_flyout.hwnd && IsWindowVisible(g_flyout.hwnd) && g_flyout.ownerKey == ownerKey) {
        HideFlyout();
        return;
    }
    if (!EnsureFlyoutWindow()) return;
    ClearFlyoutCards();

    RECT tbRect{};
    GetWindowRect(inst.hwnd, &tbRect);
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static auto pGetDpiForWindow = reinterpret_cast<GetDpiForWindow_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    UINT dpi = pGetDpiForWindow ? pGetDpiForWindow(inst.hwnd) : 96;
    double s = dpi ? (dpi / 96.0) : 1.0;
    g_flyout.dpiScale = s;

    if (g_flyout.titleFont) DeleteObject(g_flyout.titleFont);
    if (g_flyout.closeFont) DeleteObject(g_flyout.closeFont);
    g_flyout.titleFont = CreateFontW(
        -static_cast<int>(std::round(12.5 * s)), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI Variable Text");
    g_flyout.closeFont = CreateFontW(
        -static_cast<int>(std::round(11.0 * s)), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

    HMONITOR mon = MonitorFromWindow(inst.hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    int monW = mi.rcWork.right - mi.rcWork.left;

    int outerPad = static_cast<int>(std::round(8 * s));
    int cardGap = static_cast<int>(std::round(8 * s));
    int headerH = static_cast<int>(std::round(32 * s));
    int innerPad = static_cast<int>(std::round(8 * s));
    int closeSz = static_cast<int>(std::round(22 * s));

    int count = static_cast<int>(windows.size());
    int maxTotalW = std::max(300, monW - static_cast<int>(std::round(32 * s)));
    int cardW = static_cast<int>(std::round(236 * s));
    int totalW = outerPad * 2 + count * cardW + std::max(0, count - 1) * cardGap;
    if (totalW > maxTotalW) {
        cardW = std::max(static_cast<int>(std::round(140 * s)),
                         (maxTotalW - outerPad * 2 - std::max(0, count - 1) * cardGap) / count);
        totalW = outerPad * 2 + count * cardW + std::max(0, count - 1) * cardGap;
    }
    int thumbH = static_cast<int>(std::round(cardW * 0.56));
    int cardH = headerH + thumbH + innerPad;
    int totalH = outerPad * 2 + cardH;

    // Position centered above the clicked drawer button
    double btnLeftDip = 0;
    double btnWidthDip = ButtonWidthPx();
    try {
        btnLeftDip = button.TransformToVisual(inst.root).TransformPoint({0, 0}).X;
        if (button.ActualWidth() > 1) btnWidthDip = button.ActualWidth();
    } catch (...) {
    }
    int btnCenterX = tbRect.left + static_cast<int>(std::round((btnLeftDip + btnWidthDip * 0.5) * s));
    int flyX = btnCenterX - totalW / 2;
    flyX = std::clamp(flyX, static_cast<int>(mi.rcWork.left + outerPad),
                      static_cast<int>(mi.rcWork.right - totalW - outerPad));
    int flyY = tbRect.top - totalH - static_cast<int>(std::round(8 * s));
    if (flyY < mi.rcWork.top + outerPad) flyY = mi.rcWork.top + outerPad;

    g_flyout.ownerKey = ownerKey;
    g_flyout.cards.reserve(windows.size());

    for (int i = 0; i < count; i++) {
        auto const& w = windows[i];
        FlyoutCard card;
        card.targetHwnd = w.hwnd;
        card.title = w.title;
        card.icon = GetWindowSmallIcon(w.hwnd);

        int cx = outerPad + i * (cardW + cardGap);
        int cy = outerPad;
        card.cardRect = {cx, cy, cx + cardW, cy + cardH};
        card.closeRect = {
            card.cardRect.right - innerPad - closeSz,
            card.cardRect.top + (headerH - closeSz) / 2,
            card.cardRect.right - innerPad,
            card.cardRect.top + (headerH - closeSz) / 2 + closeSz};
        card.thumbRect = {
            card.cardRect.left + innerPad,
            card.cardRect.top + headerH,
            card.cardRect.right - innerPad,
            card.cardRect.bottom - innerPad};

        HTHUMBNAIL hThumb = nullptr;
        if (SUCCEEDED(DwmRegisterThumbnail(g_flyout.hwnd, w.hwnd, &hThumb)) && hThumb) {
            card.thumb = hThumb;
            SIZE srcSz{};
            RECT dst = card.thumbRect;
            if (SUCCEEDED(DwmQueryThumbnailSourceSize(hThumb, &srcSz)) &&
                srcSz.cx > 0 && srcSz.cy > 0) {
                int availW = dst.right - dst.left;
                int availH = dst.bottom - dst.top;
                double scale = std::min(static_cast<double>(availW) / srcSz.cx,
                                        static_cast<double>(availH) / srcSz.cy);
                int drawW = std::max(1, static_cast<int>(std::round(srcSz.cx * scale)));
                int drawH = std::max(1, static_cast<int>(std::round(srcSz.cy * scale)));
                int dx = dst.left + (availW - drawW) / 2;
                int dy = dst.top + (availH - drawH) / 2;
                dst = {dx, dy, dx + drawW, dy + drawH};
            }
            DWM_THUMBNAIL_PROPERTIES props{};
            props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE |
                            DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY;
            props.rcDestination = dst;
            props.fVisible = TRUE;
            props.opacity = 255;
            props.fSourceClientAreaOnly = FALSE;
            DwmUpdateThumbnailProperties(hThumb, &props);
        }

        g_flyout.cards.push_back(std::move(card));
    }

    SetWindowPos(g_flyout.hwnd, HWND_TOPMOST, flyX, flyY, totalW, totalH,
                 SWP_SHOWWINDOW);
    SetForegroundWindow(g_flyout.hwnd);
    InvalidateRect(g_flyout.hwnd, nullptr, TRUE);
}

// ============================================================================
// Native Windows 11 Right-Click Context Menu (Launch / Remove / Close Window(s))
// ============================================================================

void HideContextMenu() {
    g_ctxMenu.items.clear();
    g_ctxMenu.targetWindows.clear();
    g_ctxMenu.shortcutPath.clear();
    g_ctxMenu.groupIndex = -1;
    g_ctxMenu.shortcutIndex = -1;
    g_ctxMenu.hoverItem = -1;
    if (g_ctxMenu.hwnd && IsWindow(g_ctxMenu.hwnd)) {
        ShowWindow(g_ctxMenu.hwnd, SW_HIDE);
    }
}

void DestroyContextMenuWindow() {
    HideContextMenu();
    if (g_ctxMenu.hwnd) {
        if (IsWindow(g_ctxMenu.hwnd)) DestroyWindow(g_ctxMenu.hwnd);
        g_ctxMenu.hwnd = nullptr;
    }
    if (g_ctxMenu.textFont) {
        DeleteObject(g_ctxMenu.textFont);
        g_ctxMenu.textFont = nullptr;
    }
    if (g_ctxMenu.glyphFont) {
        DeleteObject(g_ctxMenu.glyphFont);
        g_ctxMenu.glyphFont = nullptr;
    }
    if (g_ctxMenu.classRegistered) {
        if (HMODULE hInst = GetModModuleHandle()) {
            UnregisterClassW(kCtxMenuClassName, hInst);
        }
        g_ctxMenu.classRegistered = false;
    }
}

void PaintContextMenu(HWND hwnd, HDC hdc) {
    RECT rc{};
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    HDC mem = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ oldBmp = SelectObject(mem, bmp);

    HBRUSH bgBrush = CreateSolidBrush(RGB(40, 40, 44));
    FillRect(mem, &rc, bgBrush);
    DeleteObject(bgBrush);

    SetBkMode(mem, TRANSPARENT);
    double s = g_ctxMenu.dpiScale;
    int iconSz = static_cast<int>(std::round(16 * s));
    int leftPad = static_cast<int>(std::round(12 * s));
    int textLeft = leftPad + iconSz + static_cast<int>(std::round(12 * s));

    for (int i = 0; i < static_cast<int>(g_ctxMenu.items.size()); i++) {
        auto const& item = g_ctxMenu.items[i];
        if (i == g_ctxMenu.hoverItem) {
            HBRUSH hovBrush = CreateSolidBrush(RGB(58, 58, 64));
            HPEN nullPen = static_cast<HPEN>(GetStockObject(NULL_PEN));
            HGDIOBJ oldB = SelectObject(mem, hovBrush);
            HGDIOBJ oldP = SelectObject(mem, nullPen);
            int rad = static_cast<int>(std::round(5 * s));
            RoundRect(mem, item.rect.left, item.rect.top, item.rect.right + 1,
                      item.rect.bottom + 1, rad, rad);
            SelectObject(mem, oldB);
            SelectObject(mem, oldP);
            DeleteObject(hovBrush);
        }

        int rowH = item.rect.bottom - item.rect.top;
        int iconY = item.rect.top + (rowH - iconSz) / 2;
        if (item.icon) {
            DrawIconEx(mem, item.rect.left + leftPad, iconY, item.icon, iconSz,
                       iconSz, 0, nullptr, DI_NORMAL);
        } else if (item.glyph && g_ctxMenu.glyphFont) {
            HGDIOBJ oldF = SelectObject(mem, g_ctxMenu.glyphFont);
            SetTextColor(mem, RGB(230, 230, 235));
            RECT gRc{item.rect.left + leftPad, item.rect.top,
                     item.rect.left + leftPad + iconSz + static_cast<int>(std::round(2 * s)),
                     item.rect.bottom};
            wchar_t ch[2]{item.glyph, 0};
            DrawTextW(mem, ch, 1, &gRc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            SelectObject(mem, oldF);
        }

        if (g_ctxMenu.textFont) {
            HGDIOBJ oldF = SelectObject(mem, g_ctxMenu.textFont);
            SetTextColor(mem, RGB(242, 242, 246));
            RECT tRc{item.rect.left + textLeft, item.rect.top,
                     item.rect.right - static_cast<int>(std::round(12 * s)),
                     item.rect.bottom};
            DrawTextW(mem, item.label.c_str(), -1, &tRc,
                      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
            SelectObject(mem, oldF);
        }
    }

    BitBlt(hdc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
    SelectObject(mem, oldBmp);
    DeleteObject(bmp);
    DeleteDC(mem);
}

LRESULT CALLBACK ContextMenuWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            PaintContextMenu(hwnd, hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (!g_ctxMenu.trackingMouse) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                g_ctxMenu.trackingMouse = true;
            }
            int newHover = -1;
            for (int i = 0; i < static_cast<int>(g_ctxMenu.items.size()); i++) {
                if (PtInRect(&g_ctxMenu.items[i].rect, pt)) {
                    newHover = i;
                    break;
                }
            }
            if (newHover != g_ctxMenu.hoverItem) {
                g_ctxMenu.hoverItem = newHover;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_ctxMenu.trackingMouse = false;
            if (g_ctxMenu.hoverItem != -1) {
                g_ctxMenu.hoverItem = -1;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONUP: {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int clicked = -1;
            for (int i = 0; i < static_cast<int>(g_ctxMenu.items.size()); i++) {
                if (PtInRect(&g_ctxMenu.items[i].rect, pt)) {
                    clicked = i;
                    break;
                }
            }
            if (clicked >= 0) {
                auto action = g_ctxMenu.items[clicked].action;
                auto path = g_ctxMenu.shortcutPath;
                auto targets = g_ctxMenu.targetWindows;
                int gi = g_ctxMenu.groupIndex;
                int si = g_ctxMenu.shortcutIndex;
                HideContextMenu();
                if (action == CtxMenuAction::Launch) {
                    LaunchShortcut(path);
                } else if (action == CtxMenuAction::Ungroup) {
                    if (gi >= 0 && si >= 0) {
                        CommitShortcutUngroup(gi, si);
                    }
                } else if (action == CtxMenuAction::CloseAll) {
                    for (HWND target : targets) {
                        if (target && IsWindow(target)) {
                            PostMessageW(target, WM_CLOSE, 0, 0);
                        }
                    }
                }
            } else {
                HideContextMenu();
            }
            return 0;
        }
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                HideContextMenu();
                return 0;
            }
            break;
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                HideContextMenu();
                return 0;
            }
            break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool EnsureContextMenuWindow() {
    if (g_ctxMenu.hwnd && IsWindow(g_ctxMenu.hwnd)) return true;
    HMODULE hInst = GetModModuleHandle();
    if (!hInst) return false;
    if (!g_ctxMenu.classRegistered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = ContextMenuWndProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = kCtxMenuClassName;
        if (!RegisterClassExW(&wc)) return false;
        g_ctxMenu.classRegistered = true;
    }
    g_ctxMenu.hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        kCtxMenuClassName, L"",
        WS_POPUP | WS_CLIPCHILDREN,
        0, 0, 100, 100,
        nullptr, nullptr, hInst, nullptr);
    if (!g_ctxMenu.hwnd) return false;

    BOOL dark = TRUE;
    DwmSetWindowAttribute(g_ctxMenu.hwnd, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */,
                          &dark, sizeof(dark));
    DWORD corner = 2; /* DWMWCP_ROUND */
    DwmSetWindowAttribute(g_ctxMenu.hwnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */,
                          &corner, sizeof(corner));
    COLORREF borderCol = RGB(74, 74, 80);
    DwmSetWindowAttribute(g_ctxMenu.hwnd, 34 /* DWMWA_BORDER_COLOR */,
                          &borderCol, sizeof(borderCol));
    return true;
}

void ShowShortcutContextMenu(TaskbarDrawerInstance const& inst,
                             FrameworkElement const& button,
                             int groupIndex,
                             int shortcutIndex,
                             ShortcutItem const& shortcut) {
    HideFlyout();
    HideContextMenu();
    if (!EnsureContextMenuWindow()) return;

    auto allWindows = EnumerateTaskbarEligibleWindows();
    auto matched = CollectWindowsForShortcut(allWindows, shortcut);

    RECT tbRect{};
    GetWindowRect(inst.hwnd, &tbRect);
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static auto pGetDpiForWindow = reinterpret_cast<GetDpiForWindow_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    UINT dpi = pGetDpiForWindow ? pGetDpiForWindow(inst.hwnd) : 96;
    double s = dpi ? (dpi / 96.0) : 1.0;
    g_ctxMenu.dpiScale = s;

    if (g_ctxMenu.textFont) DeleteObject(g_ctxMenu.textFont);
    if (g_ctxMenu.glyphFont) DeleteObject(g_ctxMenu.glyphFont);
    g_ctxMenu.textFont = CreateFontW(
        -static_cast<int>(std::round(13.5 * s)), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI Variable Text");
    g_ctxMenu.glyphFont = CreateFontW(
        -static_cast<int>(std::round(14.0 * s)), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, L"Segoe Fluent Icons");

    g_ctxMenu.shortcutPath = shortcut.path;
    g_ctxMenu.groupIndex = groupIndex;
    g_ctxMenu.shortcutIndex = shortcutIndex;
    g_ctxMenu.targetWindows.clear();
    for (auto const& w : matched) g_ctxMenu.targetWindows.push_back(w.hwnd);

    HICON appIcon = matched.empty() ? nullptr : GetWindowSmallIcon(matched.front().hwnd);

    g_ctxMenu.items.clear();
    g_ctxMenu.items.push_back({CtxMenuAction::Launch,
                               shortcut.label.empty() ? L"Open" : shortcut.label,
                               L'\uE8A7', appIcon, {}});
    g_ctxMenu.items.push_back({CtxMenuAction::Ungroup, L"Remove from folder",
                               L'\uE77A', nullptr, {}});
    if (matched.size() == 1) {
        g_ctxMenu.items.push_back({CtxMenuAction::CloseAll, L"Close window",
                                   L'\uE8BB', nullptr, {}});
    } else if (matched.size() > 1) {
        g_ctxMenu.items.push_back(
            {CtxMenuAction::CloseAll,
             L"Close all windows (" + std::to_wstring(matched.size()) + L")",
             L'\uE8BB', nullptr, {}});
    }

    int padX = static_cast<int>(std::round(6 * s));
    int padY = static_cast<int>(std::round(6 * s));
    int rowH = static_cast<int>(std::round(36 * s));
    int rowGap = static_cast<int>(std::round(2 * s));
    int minW = static_cast<int>(std::round(220 * s));

    int menuW = minW;
    if (HDC tmpDc = GetDC(g_ctxMenu.hwnd)) {
        HGDIOBJ oldF = g_ctxMenu.textFont ? SelectObject(tmpDc, g_ctxMenu.textFont) : nullptr;
        for (auto const& it : g_ctxMenu.items) {
            SIZE sz{};
            if (GetTextExtentPoint32W(tmpDc, it.label.c_str(),
                                      static_cast<int>(it.label.size()), &sz)) {
                int needed = sz.cx + static_cast<int>(std::round(72 * s));
                if (needed > menuW) menuW = needed;
            }
        }
        if (oldF) SelectObject(tmpDc, oldF);
        ReleaseDC(g_ctxMenu.hwnd, tmpDc);
    }
    menuW = std::min(menuW, static_cast<int>(std::round(320 * s)));

    int n = static_cast<int>(g_ctxMenu.items.size());
    int totalH = padY * 2 + n * rowH + std::max(0, n - 1) * rowGap;
    for (int i = 0; i < n; i++) {
        int top = padY + i * (rowH + rowGap);
        g_ctxMenu.items[i].rect = {padX, top, menuW - padX, top + rowH};
    }

    double btnCenterDip = 0;
    try {
        auto tr = button.TransformToVisual(inst.root);
        auto pt = tr.TransformPoint({0, 0});
        btnCenterDip = pt.X + button.ActualWidth() * 0.5;
    } catch (...) {
    }
    int anchorScreenX = tbRect.left + static_cast<int>(std::round(btnCenterDip * s));
    int menuX = anchorScreenX - menuW / 2;
    int menuY = tbRect.top - totalH - static_cast<int>(std::round(8 * s));

    HMONITOR mon = MonitorFromWindow(inst.hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    if (GetMonitorInfoW(mon, &mi)) {
        int margin = static_cast<int>(std::round(8 * s));
        menuX = std::clamp(menuX, static_cast<int>(mi.rcWork.left) + margin,
                           static_cast<int>(mi.rcWork.right) - menuW - margin);
        if (menuY < mi.rcWork.top + margin) {
            menuY = tbRect.bottom + margin;
        }
    }

    SetWindowPos(g_ctxMenu.hwnd, HWND_TOPMOST, menuX, menuY, menuW, totalH,
                 SWP_SHOWWINDOW);
    SetForegroundWindow(g_ctxMenu.hwnd);
    InvalidateRect(g_ctxMenu.hwnd, nullptr, TRUE);
}

// ============================================================================
// XAML tree helpers, alerts, icons, layout
// ============================================================================

FrameworkElement FindChildRecursive(FrameworkElement root,
                                    bool (*match)(FrameworkElement const&)) {
    if (!root) return nullptr;
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (match(child)) return child;
        if (auto nested = FindChildRecursive(child, match)) return nested;
    }
    return nullptr;
}

FrameworkElement FindDirectChildByName(FrameworkElement parent, PCWSTR name) {
    if (!parent) return nullptr;
    int count = VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        if (child && child.Name() == name) return child;
    }
    return nullptr;
}

bool IsTaskListButtonClass(hstring const& className) {
    return className == L"Taskbar.TaskListButton" ||
           className == L"Taskbar.TaskListLabeledButton";
}

bool IsMovableShortcutClass(hstring const& className) {
    return IsTaskListButtonClass(className) ||
           className == L"Taskbar.OverflowToggleButton";
}

void CollectTaskButtons(FrameworkElement root,
                        std::vector<FrameworkElement>& buttons) {
    if (!root) return;
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (IsTaskListButtonClass(winrt::get_class_name(child))) {
            buttons.push_back(child);
            continue;
        }
        CollectTaskButtons(child, buttons);
    }
}

void CollectMovableButtons(FrameworkElement root,
                           std::vector<FrameworkElement>& buttons) {
    if (!root) return;
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (IsMovableShortcutClass(winrt::get_class_name(child))) {
            buttons.push_back(child);
            continue;
        }
        CollectMovableButtons(child, buttons);
    }
}

double ElementLeft(FrameworkElement root, FrameworkElement element) {
    if (!root || !element) return 0;
    try {
        return element.TransformToVisual(root).TransformPoint({0, 0}).X;
    } catch (...) {
        return 0;
    }
}

double ElementTop(FrameworkElement root, FrameworkElement element) {
    if (!root || !element) return 0;
    try {
        return element.TransformToVisual(root).TransformPoint({0, 0}).Y;
    } catch (...) {
        return 0;
    }
}

double ElementRight(FrameworkElement root, FrameworkElement element) {
    if (!root || !element) return 0;
    try {
        auto point = element.TransformToVisual(root).TransformPoint({0, 0});
        return point.X + element.ActualWidth();
    } catch (...) {
        return 0;
    }
}

double GetTranslateX(FrameworkElement const& element) {
    if (!element) return 0;
    try {
        if (auto tx = element.RenderTransform().try_as<TranslateTransform>()) {
            return tx.X();
        }
    } catch (...) {
    }
    return 0;
}

bool ParseFirstInt(std::wstring const& text, int& outValue) {
    int value = 0;
    bool found = false;
    for (wchar_t ch : text) {
        if (ch >= L'0' && ch <= L'9') {
            found = true;
            if (value < 9999) value = value * 10 + (ch - L'0');
        } else if (found) {
            break;
        }
    }
    outValue = found ? value : 0;
    return found;
}

void InspectBadgeElement(FrameworkElement const& badge, ButtonAlert& alert, int depth) {
    if (!badge || depth <= 0) return;
    if (badge.Visibility() != Visibility::Visible || badge.Opacity() <= 0.01) return;
    if (auto tb = badge.try_as<TextBlock>()) {
        std::wstring t = TrimCopy(tb.Text().c_str());
        if (!t.empty()) {
            int n = 0;
            if (ParseFirstInt(t, n)) {
                if (n > 0) {
                    alert.hasBadge = true;
                    if (n > alert.badgeCount) alert.badgeCount = n;
                }
            } else {
                alert.hasBadge = true;
            }
        }
    } else if (auto fi = badge.try_as<FontIcon>()) {
        if (!fi.Glyph().empty()) alert.hasBadge = true;
    } else if (auto img = badge.try_as<Image>()) {
        if (img.Source() != nullptr) alert.hasBadge = true;
    }
    int count = VisualTreeHelper::GetChildrenCount(badge);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(badge, i).try_as<FrameworkElement>();
        if (child) InspectBadgeElement(child, alert, depth - 1);
    }
}

void InspectButtonTreeForAlert(FrameworkElement const& elem,
                               ButtonAlert& alert,
                               RunningState& nativeRun,
                               int depth) {
    if (!elem || depth <= 0) return;
    try {
        if (auto groups = VisualStateManager::GetVisualStateGroups(elem)) {
            for (auto const& group : groups) {
                if (auto state = group.CurrentState()) {
                    std::wstring name = ToLowerCopy(state.Name().c_str());
                    if (name.find(L"requestingattention") != std::wstring::npos ||
                        name.find(L"flashing") != std::wstring::npos) {
                        alert.hasAttention = true;
                    } else if (name.find(L"activerunningindicator") != std::wstring::npos &&
                               name.find(L"inactive") == std::wstring::npos) {
                        if (nativeRun.count < 1) nativeRun.count = 1;
                        nativeRun.active = true;
                    } else if (name.find(L"inactiverunningindicator") != std::wstring::npos) {
                        if (nativeRun.count < 1) nativeRun.count = 1;
                    }
                }
            }
        }
    } catch (...) {
    }

    auto cls = winrt::get_class_name(elem);
    auto name = elem.Name();
    if (cls == L"Taskbar.Badge" || name == L"BadgeControl") {
        if (elem.Visibility() == Visibility::Visible && elem.Opacity() > 0.01) {
            InspectBadgeElement(elem, alert, 4);
        }
        return;
    }
    if (name == L"OverlayIcon") {
        if (auto img = elem.try_as<Image>()) {
            if (img.Visibility() == Visibility::Visible && img.Opacity() > 0.01 &&
                img.Source() != nullptr) {
                alert.hasBadge = true;
            }
        }
        return;
    }

    int count = VisualTreeHelper::GetChildrenCount(elem);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(elem, i).try_as<FrameworkElement>();
        if (child) InspectButtonTreeForAlert(child, alert, nativeRun, depth - 1);
    }
}

ButtonAlert InspectButtonAlert(FrameworkElement const& button, RunningState& nativeRun) {
    ButtonAlert alert;
    nativeRun = {};
    if (!button) return alert;
    try {
        std::wstring help = TrimCopy(ButtonHelpText(button));
        if (!help.empty()) {
            int n = 0;
            if (ParseFirstInt(help, n)) {
                if (n > 0) {
                    alert.hasBadge = true;
                    alert.badgeCount = n;
                }
            } else {
                alert.hasBadge = true;
            }
        }
        InspectButtonTreeForAlert(button, alert, nativeRun, 5);
    } catch (...) {
    }
    return alert;
}

ImageSource IconFromSvgBytes(std::string const& bytes, int rasterSize) {
    if (bytes.empty() || bytes.size() > 2 * 1024 * 1024) return nullptr;

    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes.size());
    if (!hMem) return nullptr;
    void* pMem = GlobalLock(hMem);
    if (!pMem) {
        GlobalFree(hMem);
        return nullptr;
    }
    memcpy(pMem, bytes.data(), bytes.size());
    GlobalUnlock(hMem);

    IStream* stream = nullptr;
    if (FAILED(CreateStreamOnHGlobal(hMem, TRUE, &stream)) || !stream) {
        GlobalFree(hMem);
        return nullptr;
    }

    ImageSource result = nullptr;
    IWICImagingFactory* wic = nullptr;
    IWICBitmap* wicBmp = nullptr;
    ID2D1Factory* factory = nullptr;
    ID2D1RenderTarget* rt = nullptr;
    ID2D1DeviceContext5* dc5 = nullptr;
    ID2D1SvgDocument* doc = nullptr;

    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                   CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic))) &&
        wic &&
        SUCCEEDED(wic->CreateBitmap(rasterSize, rasterSize,
                                    GUID_WICPixelFormat32bppPBGRA,
                                    WICBitmapCacheOnDemand, &wicBmp)) &&
        wicBmp &&
        SUCCEEDED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &factory)) &&
        factory) {
        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        if (SUCCEEDED(factory->CreateWicBitmapRenderTarget(wicBmp, props, &rt)) &&
            rt && SUCCEEDED(rt->QueryInterface(IID_PPV_ARGS(&dc5))) && dc5 &&
            SUCCEEDED(dc5->CreateSvgDocument(
                stream,
                D2D1::SizeF(static_cast<float>(rasterSize),
                            static_cast<float>(rasterSize)),
                &doc)) &&
            doc) {
            ID2D1SvgElement* root = nullptr;
            doc->GetRoot(&root);
            if (root) {
                D2D1_SVG_VIEWBOX vb{};
                if (FAILED(root->GetAttributeValue(
                        L"viewBox", D2D1_SVG_ATTRIBUTE_POD_TYPE_VIEWBOX, &vb,
                        sizeof(vb))) ||
                    vb.width <= 0 || vb.height <= 0) {
                    D2D1_SVG_LENGTH wLen{}, hLen{};
                    if (SUCCEEDED(root->GetAttributeValue(L"width", &wLen)) &&
                        SUCCEEDED(root->GetAttributeValue(L"height", &hLen)) &&
                        wLen.value > 0 && hLen.value > 0) {
                        vb = {0.0f, 0.0f, wLen.value, hLen.value};
                        root->SetAttributeValue(
                            L"viewBox", D2D1_SVG_ATTRIBUTE_POD_TYPE_VIEWBOX, &vb,
                            sizeof(vb));
                    }
                }
                root->RemoveAttribute(L"width");
                root->RemoveAttribute(L"height");
                root->Release();
            }

            dc5->BeginDraw();
            dc5->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
            dc5->DrawSvgDocument(doc);
            if (SUCCEEDED(dc5->EndDraw())) {
                WICRect lockRect{0, 0, rasterSize, rasterSize};
                IWICBitmapLock* lock = nullptr;
                if (SUCCEEDED(wicBmp->Lock(&lockRect, WICBitmapLockRead, &lock)) &&
                    lock) {
                    UINT bufSize = 0, stride = 0;
                    BYTE* ptr = nullptr;
                    if (SUCCEEDED(lock->GetStride(&stride)) &&
                        SUCCEEDED(lock->GetDataPointer(&bufSize, &ptr)) && ptr) {
                        WriteableBitmap writeable(rasterSize, rasterSize);
                        auto buffer = writeable.PixelBuffer();
                        BYTE* dst = buffer.data();
                        size_t rowBytes = static_cast<size_t>(rasterSize) * 4;
                        for (int y = 0; y < rasterSize; y++) {
                            memcpy(dst + y * rowBytes, ptr + y * stride, rowBytes);
                        }
                        writeable.Invalidate();
                        result = writeable;
                    }
                    lock->Release();
                }
            }
        }
    }

    if (doc) doc->Release();
    if (dc5) dc5->Release();
    if (rt) rt->Release();
    if (factory) factory->Release();
    if (wicBmp) wicBmp->Release();
    if (wic) wic->Release();
    stream->Release();
    return result;
}

ImageSource IconFromSvgDirect2D(std::wstring const& path, int rasterSize) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return nullptr;
    DWORD fileSize = GetFileSize(file, nullptr);
    if (fileSize == INVALID_FILE_SIZE || fileSize == 0 || fileSize > 2 * 1024 * 1024) {
        CloseHandle(file);
        return nullptr;
    }
    std::string bytes(fileSize, '\0');
    DWORD read = 0;
    BOOL ok = ReadFile(file, bytes.data(), fileSize, &read, nullptr);
    CloseHandle(file);
    if (!ok || read == 0) return nullptr;
    bytes.resize(read);
    return IconFromSvgBytes(bytes, rasterSize);
}

std::string BuiltinSvgXml(std::wstring const& spec) {
    std::wstring key = ToLowerCopy(TrimCopy(spec));
    constexpr wchar_t kPrefix[] = L"builtin:";
    if (key.rfind(kPrefix, 0) != 0) return "";
    key = key.substr(wcslen(kPrefix));

    if (key == L"code") {
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="#FFFFFF" stroke-width="1.4" stroke-linecap="round" stroke-linejoin="round"><path d="M7 8l-4 4l4 4"/><path d="M17 8l4 4l-4 4"/><path d="M14 4l-4 16"/></svg>)";
    }
    if (key == L"3d" || key == L"cube") {
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="#FFFFFF" stroke-width="1.4" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3l8 4.5v9l-8 4.5l-8 -4.5v-9l8 -4.5"/><path d="M12 12l8 -4.5"/><path d="M12 12v9"/><path d="M12 12l-8 -4.5"/></svg>)";
    }
    if (key == L"games" || key == L"game") {
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="#FFFFFF" stroke-width="1.4" stroke-linecap="round" stroke-linejoin="round"><path d="M6.5 6h11a3.5 3.5 0 0 1 3.4 2.7l1.05 5.4a2.6 2.6 0 0 1 -4.42 2.32l-2.38 -2.42h-6.3l-2.38 2.42a2.6 2.6 0 0 1 -4.42 -2.32l1.05 -5.4a3.5 3.5 0 0 1 3.4 -2.7z"/><path d="M8 9.2v3.6"/><path d="M6.2 11h3.6"/><circle cx="15.2" cy="10.2" r="0.6" fill="#FFFFFF" stroke="none"/><circle cx="17.2" cy="11.8" r="0.6" fill="#FFFFFF" stroke="none"/></svg>)";
    }
    if (key == L"web" || key == L"globe") {
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="#FFFFFF" stroke-width="1.4" stroke-linecap="round" stroke-linejoin="round"><path d="M3 12a9 9 0 1 0 18 0a9 9 0 0 0 -18 0"/><path d="M3.6 9h16.8"/><path d="M3.6 15h16.8"/><path d="M11.5 3a17 17 0 0 0 0 18"/><path d="M12.5 3a17 17 0 0 1 0 18"/></svg>)";
    }
    if (key == L"apps" || key == L"grid") {
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="#FFFFFF" stroke-width="1.4" stroke-linecap="round" stroke-linejoin="round"><circle cx="5.5" cy="5.5" r="1.5"/><circle cx="12" cy="5.5" r="1.5"/><circle cx="18.5" cy="5.5" r="1.5"/><circle cx="5.5" cy="12" r="1.5"/><circle cx="12" cy="12" r="1.5"/><circle cx="18.5" cy="12" r="1.5"/><circle cx="5.5" cy="18.5" r="1.5"/><circle cx="12" cy="18.5" r="1.5"/><circle cx="18.5" cy="18.5" r="1.5"/></svg>)";
    }
    if (key == L"windows" || key == L"win") {
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="#FFFFFF" stroke-width="1.4" stroke-linecap="round" stroke-linejoin="round"><path d="M17.8 20l-12 -1.5c-1 -.1 -1.8 -.9 -1.8 -1.9v-9.2c0 -1 .8 -1.8 1.8 -1.9l12 -1.5c1.2 -.1 2.2 .8 2.2 1.9v12.1c0 1.2 -1.1 2.1 -2.2 1.9z"/><path d="M12 5l0 14"/><path d="M4 12l16 0"/></svg>)";
    }
    if (key == L"tools" || key == L"tool") {
        return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="#FFFFFF" stroke-width="1.4" stroke-linecap="round" stroke-linejoin="round"><path d="M7 10h3v-3l-3.5 -3.5a6 6 0 0 1 8 8l6 6a2 2 0 0 1 -3 3l-6 -6a6 6 0 0 1 -8 -8l3.5 3.5"/></svg>)";
    }
    return R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" fill="none" stroke="#FFFFFF" stroke-width="1.4" stroke-linecap="round" stroke-linejoin="round"><path d="M5 4h4l3 3h7a2 2 0 0 1 2 2v8a2 2 0 0 1 -2 2h-14a2 2 0 0 1 -2 -2v-11a2 2 0 0 1 2 -2"/></svg>)";
}

ImageSource IconFromFile(std::wstring const& path) {
    if (path.empty() || GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
        return nullptr;
    }
    try {
        std::wstring lower = ToLowerCopy(path);
        if (lower.size() >= 4 && lower.ends_with(L".svg")) {
            if (auto bmp = IconFromSvgDirect2D(path, 128)) return bmp;
            std::wstring uriPath = path;
            std::replace(uriPath.begin(), uriPath.end(), L'\\', L'/');
            SvgImageSource svg;
            svg.UriSource(Uri(L"file:///" + uriPath));
            return svg;
        }
        std::wstring uriPath = path;
        std::replace(uriPath.begin(), uriPath.end(), L'\\', L'/');
        BitmapImage bitmap;
        bitmap.UriSource(Uri(L"file:///" + uriPath));
        return bitmap;
    } catch (...) {
        return nullptr;
    }
}

std::wstring ResolveShortcutTarget(std::wstring const& path) {
    if (path.size() < 4 || _wcsicmp(path.c_str() + path.size() - 4, L".lnk") != 0) {
        return path;
    }
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool uninit = SUCCEEDED(com);
    IShellLinkW* link = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_IShellLinkW, reinterpret_cast<void**>(&link))) ||
        !link) {
        if (uninit) CoUninitialize();
        return path;
    }
    IPersistFile* file = nullptr;
    std::wstring target = path;
    if (SUCCEEDED(link->QueryInterface(IID_IPersistFile,
                                       reinterpret_cast<void**>(&file))) &&
        file) {
        if (SUCCEEDED(file->Load(path.c_str(), STGM_READ))) {
            wchar_t resolved[MAX_PATH]{};
            if (SUCCEEDED(link->GetPath(resolved, MAX_PATH, nullptr, SLGP_RAWPATH)) &&
                resolved[0]) {
                target = resolved;
            }
        }
        file->Release();
    }
    link->Release();
    if (uninit) CoUninitialize();
    return target;
}

ImageSource HBitmapToWriteableBitmap(HBITMAP bitmapHandle) {
    if (!bitmapHandle) return nullptr;
    BITMAP bitmap{};
    if (!GetObjectW(bitmapHandle, sizeof(bitmap), &bitmap) ||
        bitmap.bmWidth <= 0 || bitmap.bmHeight <= 0) {
        return nullptr;
    }
    int width = bitmap.bmWidth;
    int height = bitmap.bmHeight;
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = width;
    bi.bmiHeader.biHeight = -height;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    std::vector<uint8_t> pixels(static_cast<size_t>(width) * height * 4, 0);
    HDC screen = GetDC(nullptr);
    int lines = GetDIBits(screen, bitmapHandle, 0, height, pixels.data(), &bi,
                          DIB_RGB_COLORS);
    ReleaseDC(nullptr, screen);
    if (!lines) return nullptr;

    bool anyAlpha = false;
    for (size_t i = 3; i < pixels.size(); i += 4) {
        if (pixels[i] != 0) {
            anyAlpha = true;
            break;
        }
    }
    if (!anyAlpha) {
        for (size_t i = 3; i < pixels.size(); i += 4) pixels[i] = 255;
    }

    WriteableBitmap writeable(width, height);
    auto buffer = writeable.PixelBuffer();
    memcpy(buffer.data(), pixels.data(), pixels.size());
    writeable.Invalidate();
    return writeable;
}

ImageSource IconFromShellItem(std::wstring const& path) {
    if (path.empty()) return nullptr;
    IShellItemImageFactory* factory = nullptr;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                           IID_PPV_ARGS(&factory))) ||
        !factory) {
        return nullptr;
    }
    HBITMAP bitmapHandle = nullptr;
    SIZE size{64, 64};
    HRESULT hr = factory->GetImage(size, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK,
                                   &bitmapHandle);
    factory->Release();
    if (FAILED(hr) || !bitmapHandle) return nullptr;
    ImageSource result = HBitmapToWriteableBitmap(bitmapHandle);
    DeleteObject(bitmapHandle);
    return result;
}

ImageSource IconFromShell(std::wstring const& path) {
    std::wstring iconPath = ResolveShortcutTarget(path);
    SHFILEINFOW info{};
    if (!SHGetFileInfoW(iconPath.c_str(), 0, &info, sizeof(info),
                        SHGFI_ICON | SHGFI_LARGEICON) ||
        !info.hIcon) {
        return nullptr;
    }
    ImageSource result = nullptr;
    ICONINFO iconInfo{};
    if (GetIconInfo(info.hIcon, &iconInfo)) {
        BITMAP bitmap{};
        if (GetObjectW(iconInfo.hbmColor ? iconInfo.hbmColor : iconInfo.hbmMask,
                       sizeof(bitmap), &bitmap)) {
            int width = bitmap.bmWidth;
            int height = iconInfo.hbmColor ? bitmap.bmHeight : bitmap.bmHeight / 2;
            if (width > 0 && height > 0) {
                BITMAPINFO bi{};
                bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                bi.bmiHeader.biWidth = width;
                bi.bmiHeader.biHeight = -height;
                bi.bmiHeader.biPlanes = 1;
                bi.bmiHeader.biBitCount = 32;
                bi.bmiHeader.biCompression = BI_RGB;
                void* bits = nullptr;
                HDC screen = GetDC(nullptr);
                HDC memory = CreateCompatibleDC(screen);
                HBITMAP dib = CreateDIBSection(memory, &bi, DIB_RGB_COLORS, &bits,
                                               nullptr, 0);
                if (dib && bits) {
                    memset(bits, 0, static_cast<size_t>(width) * height * 4);
                    HGDIOBJ old = SelectObject(memory, dib);
                    DrawIconEx(memory, 0, 0, info.hIcon, width, height, 0, nullptr,
                               DI_NORMAL);
                    SelectObject(memory, old);

                    WriteableBitmap writeable(width, height);
                    auto buffer = writeable.PixelBuffer();
                    memcpy(buffer.data(), bits,
                           static_cast<size_t>(width) * height * 4);
                    writeable.Invalidate();
                    result = writeable;
                }
                if (dib) DeleteObject(dib);
                DeleteDC(memory);
                ReleaseDC(nullptr, screen);
            }
        }
        if (iconInfo.hbmColor) DeleteObject(iconInfo.hbmColor);
        if (iconInfo.hbmMask) DeleteObject(iconInfo.hbmMask);
    }
    DestroyIcon(info.hIcon);
    return result;
}

std::wstring ResolveBestAppxLogoFile(std::wstring const& installDir,
                                     std::wstring const& relLogo) {
    if (installDir.empty() || relLogo.empty()) return L"";
    std::wstring full = installDir;
    if (full.back() != L'\\' && full.back() != L'/') full.push_back(L'\\');
    full += relLogo;

    size_t slash = full.find_last_of(L"\\/");
    if (slash == std::wstring::npos) return L"";
    std::wstring dir = full.substr(0, slash);
    std::wstring filename = full.substr(slash + 1);
    size_t dot = filename.find_last_of(L'.');
    std::wstring stem = dot != std::wstring::npos ? filename.substr(0, dot) : filename;
    std::wstring ext = dot != std::wstring::npos ? filename.substr(dot) : L".png";
    if (stem.empty()) return L"";

    std::wstring bestPath;
    int bestScore = -1;

    std::wstring pattern = dir + L"\\" + stem + L"*" + ext;
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(pattern.c_str(), &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        std::wstring stemLower = ToLowerCopy(stem);
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            std::wstring candName = fd.cFileName;
            std::wstring lower = ToLowerCopy(candName);
            // Ensure stem boundary (exact match or followed by '.' or '_')
            if (lower.size() > stemLower.size()) {
                wchar_t next = lower[stemLower.size()];
                if (next != L'.' && next != L'_') continue;
            }
            if (lower.find(L"contrast-") != std::wstring::npos ||
                lower.find(L"lightunplated") != std::wstring::npos ||
                lower.find(L"theme-light") != std::wstring::npos) {
                continue;
            }
            int score = 100;
            if (lower.find(L"altform-unplated") != std::wstring::npos) score += 2000;
            if (lower.find(L"targetsize-64") != std::wstring::npos) score += 500;
            else if (lower.find(L"targetsize-48") != std::wstring::npos) score += 480;
            else if (lower.find(L"targetsize-96") != std::wstring::npos) score += 460;
            else if (lower.find(L"targetsize-256") != std::wstring::npos) score += 440;
            else if (lower.find(L"targetsize-32") != std::wstring::npos) score += 350;
            else if (lower.find(L"scale-200") != std::wstring::npos) score += 420;
            else if (lower.find(L"scale-150") != std::wstring::npos) score += 400;
            else if (lower.find(L"scale-125") != std::wstring::npos) score += 380;
            else if (lower.find(L"scale-100") != std::wstring::npos) score += 300;
            if (score > bestScore) {
                bestScore = score;
                bestPath = dir + L"\\" + candName;
            }
        } while (FindNextFileW(hFind, &fd));
        FindClose(hFind);
    }

    if (!bestPath.empty()) return bestPath;
    if (GetFileAttributesW(full.c_str()) != INVALID_FILE_ATTRIBUTES) return full;
    return L"";
}

ImageSource IconFromAppxPackage(std::wstring const& path) {
    if (ExtractAppsFolderAppId(path).empty()) return nullptr;
    IShellItem2* item2 = nullptr;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr,
                                           IID_PPV_ARGS(&item2))) ||
        !item2) {
        return nullptr;
    }
    // PKEY_AppUserModel_PackageInstallPath = {9F4C2855-9F79-4B39-A8D0-E1D42DE1D5F3}, 15
    // PKEY_Tile_SmallLogoPath              = {86D40B4D-9069-443C-819A-2A54090DCCEC}, 2
    static constexpr PROPERTYKEY kInstallPathKey = {
        {0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}},
        15};
    static constexpr PROPERTYKEY kSmallLogoKey = {
        {0x86D40B4D, 0x9069, 0x443C, {0x81, 0x9A, 0x2A, 0x54, 0x09, 0x0D, 0xCC, 0xEC}},
        2};

    PWSTR installPath = nullptr;
    PWSTR logoRel = nullptr;
    std::wstring logoFile;
    if (SUCCEEDED(item2->GetString(kInstallPathKey, &installPath)) && installPath &&
        SUCCEEDED(item2->GetString(kSmallLogoKey, &logoRel)) && logoRel) {
        logoFile = ResolveBestAppxLogoFile(installPath, logoRel);
    }
    if (installPath) CoTaskMemFree(installPath);
    if (logoRel) CoTaskMemFree(logoRel);
    item2->Release();

    if (logoFile.empty()) return nullptr;
    return IconFromFile(logoFile);
}

std::wstring ResolveLnkIconLocation(std::wstring const& path) {
    if (path.size() < 4 || _wcsicmp(path.c_str() + path.size() - 4, L".lnk") != 0) {
        return L"";
    }
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool uninit = SUCCEEDED(com);
    std::wstring iconFile;
    IShellLinkW* link = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                   IID_IShellLinkW, reinterpret_cast<void**>(&link))) &&
        link) {
        IPersistFile* file = nullptr;
        if (SUCCEEDED(link->QueryInterface(IID_IPersistFile,
                                           reinterpret_cast<void**>(&file))) &&
            file) {
            if (SUCCEEDED(file->Load(path.c_str(), STGM_READ))) {
                wchar_t iconBuf[MAX_PATH]{};
                int idx = 0;
                if (SUCCEEDED(link->GetIconLocation(iconBuf, MAX_PATH, &idx)) &&
                    iconBuf[0]) {
                    std::wstring expanded = ExpandPath(iconBuf);
                    std::wstring extLower = ToLowerCopy(expanded);
                    bool isImageFile =
                        (extLower.size() > 4 &&
                         (extLower.ends_with(L".ico") || extLower.ends_with(L".png") ||
                          extLower.ends_with(L".svg") || extLower.ends_with(L".jpg") ||
                          extLower.ends_with(L".bmp"))) ||
                        (extLower.size() > 5 && extLower.ends_with(L".jpeg"));
                    if (isImageFile &&
                        GetFileAttributesW(expanded.c_str()) != INVALID_FILE_ATTRIBUTES) {
                        iconFile = expanded;
                    }
                }
            }
            file->Release();
        }
        link->Release();
    }
    if (uninit) CoUninitialize();
    return iconFile;
}

std::wstring FindBrowserPwaShortcut(std::wstring const& label,
                                    std::wstring const& appId) {
    static constexpr const wchar_t* kPwaDirs[] = {
        L"%APPDATA%\\Microsoft\\Windows\\Start Menu\\Programs\\Chrome Apps",
        L"%APPDATA%\\Microsoft\\Windows\\Start Menu\\Programs\\Edge Apps",
        L"%APPDATA%\\Microsoft\\Windows\\Start Menu\\Programs\\Brave Apps",
    };
    std::wstring crxPrefix;
    std::wstring crxSuffix;
    size_t crxPos = appId.find(L"_crx_");
    if (crxPos != std::wstring::npos) {
        std::wstring rest = appId.substr(crxPos + 5);
        if (rest.size() >= 10) crxPrefix = rest.substr(0, 10);
        if (rest.size() >= 10) crxSuffix = rest.substr(rest.size() - 10);
    }

    for (auto const* rawDir : kPwaDirs) {
        std::wstring dir = ExpandPath(rawDir);
        WIN32_FIND_DATAW fd{};
        HANDLE hFind = FindFirstFileW((dir + L"\\*.lnk").c_str(), &fd);
        if (hFind == INVALID_HANDLE_VALUE) continue;
        std::wstring matched;
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            std::wstring full = dir + L"\\" + fd.cFileName;
            if (!label.empty() &&
                CollapseSpaces(ShortcutLabel(full)) == CollapseSpaces(label)) {
                matched = full;
                break;
            }
            if (!crxPrefix.empty()) {
                HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
                bool uninit = SUCCEEDED(com);
                IShellLinkW* link = nullptr;
                if (SUCCEEDED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                               IID_IShellLinkW, reinterpret_cast<void**>(&link))) &&
                    link) {
                    IPersistFile* file = nullptr;
                    if (SUCCEEDED(link->QueryInterface(IID_IPersistFile,
                                                       reinterpret_cast<void**>(&file))) &&
                        file) {
                        if (SUCCEEDED(file->Load(full.c_str(), STGM_READ))) {
                            wchar_t argBuf[1024]{};
                            if (SUCCEEDED(link->GetArguments(argBuf, ARRAYSIZE(argBuf))) &&
                                argBuf[0]) {
                                std::wstring argsLower = ToLowerCopy(argBuf);
                                if (argsLower.find(crxPrefix) != std::wstring::npos &&
                                    (crxSuffix.empty() ||
                                     argsLower.find(crxSuffix) != std::wstring::npos)) {
                                    matched = full;
                                }
                            }
                        }
                        file->Release();
                    }
                    link->Release();
                }
                if (uninit) CoUninitialize();
                if (!matched.empty()) break;
            }
        } while (FindNextFileW(hFind, &fd));
        FindClose(hFind);
        if (!matched.empty()) return matched;
    }
    return L"";
}

ImageSource LoadIcon(std::wstring const& customIcon,
                     std::wstring const& fallbackShortcut,
                     std::wstring const& fallbackLabel = L"") {
    if (!customIcon.empty()) {
        std::string builtin = BuiltinSvgXml(customIcon);
        if (!builtin.empty()) {
            if (auto bmp = IconFromSvgBytes(builtin, 128)) return bmp;
        }
        if (auto custom = IconFromFile(customIcon)) return custom;
    }
    if (auto appx = IconFromAppxPackage(fallbackShortcut)) return appx;
    if (auto lnkIcon = ResolveLnkIconLocation(fallbackShortcut); !lnkIcon.empty()) {
        if (auto fromIco = IconFromFile(lnkIcon)) return fromIco;
    }
    if (auto shellItem = IconFromShellItem(fallbackShortcut)) return shellItem;
    if (auto shell = IconFromShell(fallbackShortcut)) return shell;
    std::wstring appId = ExtractAppsFolderAppId(fallbackShortcut);
    if (!appId.empty() || !fallbackLabel.empty()) {
        if (auto pwaLnk = FindBrowserPwaShortcut(fallbackLabel, appId); !pwaLnk.empty()) {
            if (auto lnkIcon = ResolveLnkIconLocation(pwaLnk); !lnkIcon.empty()) {
                if (auto fromIco = IconFromFile(lnkIcon)) return fromIco;
            }
            if (auto shellItem = IconFromShellItem(pwaLnk)) return shellItem;
        }
    }
    if (auto file = IconFromFile(fallbackShortcut)) return file;
    return IconFromSvgBytes(BuiltinSvgXml(L"builtin:folder"), 128);
}

Border MakeIconButton(ImageSource icon,
                      std::wstring const& tooltip,
                      int glyphSize,
                      bool includeRunningIndicator,
                      BadgeUi& outBadge) {
    int bw = ButtonWidthPx();
    int bh = ButtonHeightPx();
    int gs = std::clamp(glyphSize, 16, std::min(bw - 4, bh - 4));

    Border button;
    button.Width(bw);
    button.Height(bh);
    button.Margin({1, 0, 1, 0});
    button.Background(SolidColorBrush(Windows::UI::Colors::Transparent()));
    button.CornerRadius({6, 6, 6, 6});
    button.HorizontalAlignment(HorizontalAlignment::Center);
    button.VerticalAlignment(VerticalAlignment::Center);
    ToolTipService::SetToolTip(button, box_value(tooltip));

    Grid content;
    content.Width(bw);
    content.Height(bh);

    if (includeRunningIndicator) {
        Border stackBack;
        stackBack.CornerRadius({6, 6, 6, 6});
        stackBack.Margin({5, 1, 0, 1});
        stackBack.BorderThickness({1, 1, 1, 1});
        stackBack.Background(SolidColorBrush(Windows::UI::Colors::Transparent()));
        stackBack.BorderBrush(SolidColorBrush(Windows::UI::Colors::Transparent()));
        stackBack.Visibility(Visibility::Collapsed);
        stackBack.IsHitTestVisible(false);
        content.Children().Append(stackBack);
        outBadge.stackBack = stackBack;

        Border cardFront;
        cardFront.CornerRadius({6, 6, 6, 6});
        cardFront.Margin({0, 0, 0, 0});
        cardFront.BorderThickness({0, 0, 0, 0});
        cardFront.Background(SolidColorBrush(Windows::UI::Colors::Transparent()));
        cardFront.BorderBrush(SolidColorBrush(Windows::UI::Colors::Transparent()));
        cardFront.IsHitTestVisible(false);
        content.Children().Append(cardFront);
        outBadge.cardFront = cardFront;
    }

    Image image;
    image.Width(gs);
    image.Height(gs);
    image.HorizontalAlignment(HorizontalAlignment::Center);
    image.VerticalAlignment(VerticalAlignment::Center);
    image.Stretch(Stretch::Uniform);
    if (icon) image.Source(icon);
    content.Children().Append(image);
    outBadge.iconImage = image;

    TextBlock badgeText;
    badgeText.FontSize(10);
    badgeText.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    badgeText.Foreground(SolidColorBrush(Windows::UI::Colors::White()));
    badgeText.HorizontalAlignment(HorizontalAlignment::Center);
    badgeText.VerticalAlignment(VerticalAlignment::Center);
    badgeText.TextAlignment(TextAlignment::Center);
    badgeText.IsHitTestVisible(false);

    Border badgePill;
    badgePill.HorizontalAlignment(HorizontalAlignment::Right);
    badgePill.VerticalAlignment(VerticalAlignment::Top);
    badgePill.Margin({0, 1, 1, 0});
    badgePill.BorderThickness({1, 1, 1, 1});
    badgePill.BorderBrush(SolidColorBrush(Windows::UI::Color{170, 20, 20, 20}));
    badgePill.Visibility(Visibility::Collapsed);
    badgePill.IsHitTestVisible(false);
    badgePill.Child(badgeText);
    content.Children().Append(badgePill);

    outBadge.pill = badgePill;
    outBadge.text = badgeText;

    if (includeRunningIndicator) {
        Border indicator;
        indicator.Width(6);
        indicator.Height(3);
        indicator.CornerRadius({1.5, 1.5, 1.5, 1.5});
        indicator.HorizontalAlignment(HorizontalAlignment::Center);
        indicator.VerticalAlignment(VerticalAlignment::Bottom);
        indicator.Margin({0, 0, 0, 1});
        indicator.Visibility(Visibility::Collapsed);
        indicator.IsHitTestVisible(false);
        content.Children().Append(indicator);
        outBadge.runningIndicator = indicator;
    }

    button.Child(content);
    return button;
}

void ApplyBadgeUi(BadgeUi& ui, ButtonAlert const& alert) {
    if (!ui.pill || !ui.text) return;
    if (!alert.Any()) {
        ui.pill.Visibility(Visibility::Collapsed);
        return;
    }
    ui.pill.Visibility(Visibility::Visible);
    if (alert.badgeCount > 0) {
        ui.pill.Width(NAN);
        ui.pill.MinWidth(16);
        ui.pill.Height(16);
        ui.pill.Padding({4, 0, 4, 0});
        ui.pill.CornerRadius({8, 8, 8, 8});
        ui.pill.Background(SolidColorBrush(
            alert.hasAttention ? Windows::UI::Color{255, 232, 92, 36}
                               : Windows::UI::Color{255, 240, 148, 28}));
        ui.text.Visibility(Visibility::Visible);
        ui.text.Text(alert.badgeCount > 99 ? L"99+"
                                           : std::to_wstring(alert.badgeCount));
    } else {
        ui.pill.MinWidth(10);
        ui.pill.Width(10);
        ui.pill.Height(10);
        ui.pill.Padding({0, 0, 0, 0});
        ui.pill.CornerRadius({5, 5, 5, 5});
        ui.pill.Background(SolidColorBrush(
            alert.hasAttention ? Windows::UI::Color{255, 242, 112, 34}
                               : Windows::UI::Color{255, 240, 148, 28}));
        ui.text.Visibility(Visibility::Collapsed);
        ui.text.Text(L"");
    }
}

void ApplyRunningUi(BadgeUi& ui, RunningState const& st) {
    if (!ui.runningIndicator) return;
    if (st.count <= 0) {
        ui.runningIndicator.Visibility(Visibility::Collapsed);
        return;
    }
    ui.runningIndicator.Visibility(Visibility::Visible);
    double w = st.active ? (st.count >= 2 ? 18.0 : 16.0)
                         : (st.count >= 2 ? 12.0 : 6.0);
    ui.runningIndicator.Width(w);
    ui.runningIndicator.Background(SolidColorBrush(
        st.active ? Windows::UI::Color{255, 96, 205, 255}
                  : (st.count >= 2 ? Windows::UI::Color{225, 255, 255, 255}
                                   : Windows::UI::Color{185, 255, 255, 255})));
}

void LaunchShortcut(std::wstring const& path, std::wstring const& label) {
    std::wstring target = path;
    std::wstring appId = ExtractAppsFolderAppId(path);
    if (!appId.empty() && appId.find(L"_crx_") != std::wstring::npos) {
        if (auto pwaLnk = FindBrowserPwaShortcut(label, appId); !pwaLnk.empty()) {
            target = pwaLnk;
        }
    }
    ShellExecuteW(nullptr, L"open", target.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

void ActivateShortcutItem(TaskbarDrawerInstance const& inst,
                          FrameworkElement const& button,
                          ShortcutItem const& shortcut) {
    // Shift+Click always launches a new instance (native Windows taskbar behavior)
    if (GetKeyState(VK_SHIFT) & 0x8000) {
        HideFlyout();
        LaunchShortcut(shortcut.path, shortcut.label);
        return;
    }

    auto allWindows = EnumerateTaskbarEligibleWindows();
    auto matched = CollectWindowsForShortcut(allWindows, shortcut);

    if (matched.empty()) {
        HideFlyout();
        LaunchShortcut(shortcut.path, shortcut.label);
        return;
    }
    if (matched.size() == 1) {
        HideFlyout();
        HWND target = matched[0].hwnd;
        if (GetForegroundWindow() == target && !IsIconic(target)) {
            ShowWindowAsync(target, SW_MINIMIZE);
        } else {
            FocusTargetWindow(target);
        }
        return;
    }

    // 2+ windows open -> show native live DWM thumbnail preview flyout!
    std::wstring key = std::to_wstring(reinterpret_cast<uintptr_t>(inst.hwnd)) +
                       L"|" + shortcut.path;
    ShowThumbnailFlyout(inst, button, key, matched);
}

void RestoreSingleHiddenButton(HiddenButton const& hidden) {
    try {
        if (!hidden.button) return;
        hidden.button.Visibility(hidden.visibility);
        if (std::isnan(hidden.width)) {
            hidden.button.ClearValue(FrameworkElement::WidthProperty());
        } else {
            hidden.button.Width(hidden.width);
        }
        if (std::isnan(hidden.minWidth) || hidden.minWidth == 0.0) {
            hidden.button.ClearValue(FrameworkElement::MinWidthProperty());
        } else {
            hidden.button.MinWidth(hidden.minWidth);
        }
        hidden.button.Opacity(hidden.opacity);
        hidden.button.IsHitTestVisible(hidden.hitTest);
        hidden.button.Margin(hidden.margin);
    } catch (...) {
    }
}

void RestoreHiddenButtons(TaskbarDrawerInstance& inst) {
    for (auto& hidden : inst.hiddenButtons) {
        RestoreSingleHiddenButton(hidden);
    }
    inst.hiddenButtons.clear();
}

void UnhideButton(TaskbarDrawerInstance& inst, FrameworkElement const& button) {
    if (!button) return;
    for (size_t i = 0; i < inst.hiddenButtons.size(); i++) {
        if (inst.hiddenButtons[i].button == button) {
            RestoreSingleHiddenButton(inst.hiddenButtons[i]);
            inst.hiddenButtons.erase(inst.hiddenButtons.begin() + static_cast<ptrdiff_t>(i));
            return;
        }
    }
    // Safeguard: recover a recycled button that still carries our HideButton signature
    // (explicit Width==0 + MinWidth==0 + !IsHitTestVisible), even if Taskbar.View
    // already reset its Visibility back to Visible.
    try {
        if (button.Width() == 0.0 && button.MinWidth() == 0.0 &&
            !button.IsHitTestVisible()) {
            button.Visibility(Visibility::Visible);
            button.ClearValue(FrameworkElement::WidthProperty());
            button.ClearValue(FrameworkElement::MinWidthProperty());
            button.Opacity(1.0);
            button.IsHitTestVisible(true);
            button.ClearValue(FrameworkElement::MarginProperty());
        }
    } catch (...) {
    }
}

bool IsOnTaskbarRow(FrameworkElement const& root, FrameworkElement const& element) {
    if (!root || !element) return false;
    double top = ElementTop(root, element);
    double rootH = root.ActualHeight();
    if (!std::isfinite(rootH) || rootH < 10.0) rootH = 64.0;
    // ItemsRepeater parks recycled TaskListButton containers far offscreen (e.g. Y = -10032).
    return std::isfinite(top) && top > -rootH * 2.0 && top < rootH * 2.0;
}

void RestoreShiftedButton(TaskbarDrawerInstance& inst, FrameworkElement const& button) {
    if (!button) return;
    for (size_t i = 0; i < inst.shiftedButtons.size(); i++) {
        if (inst.shiftedButtons[i].button == button) {
            try {
                button.Margin(inst.shiftedButtons[i].baseMargin);
            } catch (...) {
            }
            inst.shiftedButtons.erase(inst.shiftedButtons.begin() + static_cast<ptrdiff_t>(i));
            return;
        }
    }
    try {
        auto m = button.Margin();
        if (std::abs(m.Left) > 20.0 && std::abs(m.Left + m.Right) < 1.0) {
            button.Margin({0.0, m.Top, 0.0, m.Bottom});
        }
    } catch (...) {
    }
}

void RestoreShiftedButtons(TaskbarDrawerInstance& inst) {
    for (auto& shifted : inst.shiftedButtons) {
        try {
            if (shifted.button) shifted.button.Margin(shifted.baseMargin);
        } catch (...) {
        }
    }
    inst.shiftedButtons.clear();
}

bool AlreadyHidden(TaskbarDrawerInstance const& inst, FrameworkElement const& button) {
    for (auto const& hidden : inst.hiddenButtons) {
        if (hidden.button == button) return true;
    }
    return false;
}

void HideButton(TaskbarDrawerInstance& inst, FrameworkElement const& button) {
    if (!button) return;
    if (!AlreadyHidden(inst, button)) {
        HiddenButton hidden;
        hidden.button = button;
        hidden.visibility = button.Visibility();
        hidden.width = button.Width();
        hidden.minWidth = button.MinWidth();
        hidden.opacity = button.Opacity();
        hidden.hitTest = button.IsHitTestVisible();
        hidden.margin = button.Margin();
        inst.hiddenButtons.push_back(hidden);
    }
    if (button.Visibility() != Visibility::Collapsed) {
        button.Visibility(Visibility::Collapsed);
    }
    button.Width(0);
    button.MinWidth(0);
    button.Margin({0, 0, 0, 0});
    button.IsHitTestVisible(false);
}

void CollapseAndSyncAlerts(TaskbarDrawerInstance& inst) {
    if (!inst.root) return;
    std::vector<FrameworkElement> buttons;
    CollectTaskButtons(inst.root, buttons);

    std::vector<ButtonAlert> groupAlerts(inst.drawers.size());
    std::vector<std::vector<ButtonAlert>> shortcutAlerts(inst.drawers.size());
    std::vector<std::vector<RunningState>> nativeShortcutRun(inst.drawers.size());
    for (size_t gi = 0; gi < inst.drawers.size(); gi++) {
        shortcutAlerts[gi].resize(inst.drawers[gi].shortcuts.size());
        nativeShortcutRun[gi].resize(inst.drawers[gi].shortcuts.size());
    }

    for (auto const& button : buttons) {
        // ItemsRepeater parks recycled TaskListButton containers far offscreen (Y = -10032).
        // Clean them up instead of reading stale alerts or letting them affect layout.
        if (!IsOnTaskbarRow(inst.root, button)) {
            UnhideButton(inst, button);
            RestoreShiftedButton(inst, button);
            continue;
        }

        std::wstring name = ButtonName(button);
        std::wstring autoId = NormalizeAutomationAppId(ButtonAutoId(button));
        bool matchedAny = false;
        ButtonAlert btnAlert;
        RunningState btnNativeRun;
        bool inspected = false;

        for (size_t gi = 0; gi < g_settings.groups.size() && gi < inst.drawers.size(); gi++) {
            auto const& group = g_settings.groups[gi];
            for (size_t si = 0; si < group.shortcuts.size() && si < inst.drawers[gi].shortcuts.size(); si++) {
                if (ButtonMatchesShortcut(name, autoId, group.shortcuts[si])) {
                    matchedAny = true;
                    if (!inspected) {
                        btnAlert = InspectButtonAlert(button, btnNativeRun);
                        inspected = true;
                    }
                    auto& sa = shortcutAlerts[gi][si];
                    sa.hasAttention = sa.hasAttention || btnAlert.hasAttention;
                    sa.hasBadge = sa.hasBadge || btnAlert.hasBadge;
                    sa.badgeCount = std::max(sa.badgeCount, btnAlert.badgeCount);

                    auto& nr = nativeShortcutRun[gi][si];
                    nr.count = std::max(nr.count, btnNativeRun.count);
                    nr.active = nr.active || btnNativeRun.active;

                    auto& ga = groupAlerts[gi];
                    ga.hasAttention = ga.hasAttention || btnAlert.hasAttention;
                    ga.hasBadge = ga.hasBadge || btnAlert.hasBadge;
                    if (btnAlert.badgeCount > 0) ga.badgeCount += btnAlert.badgeCount;
                }
            }
        }
        if (matchedAny) {
            HideButton(inst, button);
        } else {
            UnhideButton(inst, button);
        }
    }

    // Prune detached recycled buttons from hiddenButtons / shiftedButtons.
    inst.hiddenButtons.erase(
        std::remove_if(inst.hiddenButtons.begin(), inst.hiddenButtons.end(),
                       [](HiddenButton const& h) {
                           if (!h.button) return true;
                           try {
                               return VisualTreeHelper::GetParent(h.button) == nullptr;
                           } catch (...) {
                               return true;
                           }
                       }),
        inst.hiddenButtons.end());
    inst.shiftedButtons.erase(
        std::remove_if(inst.shiftedButtons.begin(), inst.shiftedButtons.end(),
                       [](ShiftedButton const& s) {
                           if (!s.button) return true;
                           try {
                               return VisualTreeHelper::GetParent(s.button) == nullptr;
                           } catch (...) {
                               return true;
                           }
                       }),
        inst.shiftedButtons.end());

    // Enumerate top-level windows once to update running/active indicators for
    // both folder buttons (even when closed) and inner drawer shortcuts.
    auto allWindows = EnumerateTaskbarEligibleWindows();
    HWND fg = GetForegroundWindow();

    bool anyGroupHighlightChanged = false;
    for (size_t gi = 0; gi < inst.drawers.size(); gi++) {
        auto& drawer = inst.drawers[gi];
        RunningState groupRunning;
        for (size_t si = 0; si < drawer.shortcuts.size(); si++) {
            auto& sui = drawer.shortcuts[si];
            if (sui.alert != shortcutAlerts[gi][si]) {
                sui.alert = shortcutAlerts[gi][si];
                ApplyBadgeUi(sui.badge, sui.alert);
                UpdateShortcutHighlight(sui);
            }
            if (gi < g_settings.groups.size() && si < g_settings.groups[gi].shortcuts.size()) {
                auto matched = CollectWindowsForShortcut(allWindows, g_settings.groups[gi].shortcuts[si]);
                RunningState rs;
                rs.count = static_cast<int>(matched.size());
                for (auto const& mw : matched) {
                    if (mw.hwnd == fg) {
                        rs.active = true;
                        break;
                    }
                }
                if (nativeShortcutRun[gi][si].count > rs.count) {
                    rs.count = nativeShortcutRun[gi][si].count;
                }
                if (nativeShortcutRun[gi][si].active) {
                    rs.active = true;
                }

                groupRunning.count += rs.count;
                if (rs.active) groupRunning.active = true;

                if (sui.running != rs) {
                    sui.running = rs;
                    ApplyRunningUi(sui.badge, sui.running);
                    UpdateShortcutHighlight(sui);
                }
            }
        }
        if (drawer.alert != groupAlerts[gi]) {
            drawer.alert = groupAlerts[gi];
            ApplyBadgeUi(drawer.categoryBadge, drawer.alert);
            anyGroupHighlightChanged = true;
        }
        if (drawer.running != groupRunning) {
            drawer.running = groupRunning;
            ApplyRunningUi(drawer.categoryBadge, drawer.running);
            anyGroupHighlightChanged = true;
        }
    }
    if (anyGroupHighlightChanged) UpdateCategoryHighlights(inst);
}

bool ElementContainsPoint(FrameworkElement root, FrameworkElement element, Point point) {
    if (!root || !element || element.Visibility() != Visibility::Visible ||
        element.ActualWidth() < 1) {
        return false;
    }
    double left = ElementLeft(root, element);
    double top = ElementTop(root, element);
    return point.X >= left && point.X <= left + element.ActualWidth() &&
           point.Y >= top && point.Y <= top + element.ActualHeight();
}

bool FindExternalButtonAtPoint(TaskbarDrawerInstance const& inst,
                               Point point,
                               std::wstring& outLabel,
                               std::wstring& outAutoId) {
    outLabel.clear();
    outAutoId.clear();
    if (!inst.root) return false;
    std::vector<FrameworkElement> buttons;
    CollectTaskButtons(inst.root, buttons);
    for (auto const& button : buttons) {
        if (button.Visibility() != Visibility::Visible || button.ActualWidth() < 1 ||
            !IsOnTaskbarRow(inst.root, button)) {
            continue;
        }
        if (ElementContainsPoint(inst.root, button, point)) {
            outLabel = NormalizeButtonName(ButtonName(button));
            outAutoId = NormalizeAutomationAppId(ButtonAutoId(button));
            return !outLabel.empty();
        }
    }
    return false;
}

int CategoryIndexAtPoint(TaskbarDrawerInstance const& inst, Point point) {
    for (size_t i = 0; i < inst.drawers.size(); i++) {
        if (ElementContainsPoint(inst.root, inst.drawers[i].chrome, point) ||
            ElementContainsPoint(inst.root, inst.drawers[i].category, point)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

std::wstring FindPinnedShortcutPath(std::wstring const& label) {
    std::wstring folder = ExpandPath(
        L"%APPDATA%\\Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar");
    WIN32_FIND_DATAW data{};
    HANDLE find = FindFirstFileW((folder + L"\\*.lnk").c_str(), &data);
    if (find == INVALID_HANDLE_VALUE) return L"";
    std::wstring found;
    do {
        std::wstring path = folder + L"\\" + data.cFileName;
        if (CollapseSpaces(ShortcutLabel(path)) == CollapseSpaces(label)) {
            found = path;
            break;
        }
    } while (FindNextFileW(find, &data));
    FindClose(find);
    return found;
}

std::wstring FindAppsFolderLaunch(std::wstring const& label) {
    HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool uninit = SUCCEEDED(com);
    std::wstring result;
    IShellItem* folder = nullptr;
    if (SUCCEEDED(SHCreateItemFromParsingName(L"shell:AppsFolder", nullptr,
                                              IID_PPV_ARGS(&folder))) &&
        folder) {
        IEnumShellItems* items = nullptr;
        if (SUCCEEDED(folder->BindToHandler(nullptr, BHID_EnumItems,
                                            IID_PPV_ARGS(&items))) &&
            items) {
            IShellItem* item = nullptr;
            while (items->Next(1, &item, nullptr) == S_OK && item) {
                PWSTR name = nullptr;
                PWSTR parsing = nullptr;
                if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) &&
                    name && CollapseSpaces(name) == CollapseSpaces(label) &&
                    SUCCEEDED(item->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING,
                                                   &parsing)) &&
                    parsing) {
                    result = parsing;
                    if (result.rfind(L"shell:", 0) != 0) {
                        result = L"shell:AppsFolder\\" + result;
                    }
                }
                if (name) CoTaskMemFree(name);
                if (parsing) CoTaskMemFree(parsing);
                item->Release();
                item = nullptr;
                if (!result.empty()) break;
            }
            items->Release();
        }
        folder->Release();
    }
    if (uninit) CoUninitialize();
    return result;
}

void RemoveFromUngrouped(std::wstring const& label,
                         std::wstring const& appId,
                         std::wstring const& path) {
    auto list = ReadAllUngrouped();
    size_t before = list.size();
    list.erase(std::remove_if(list.begin(), list.end(), [&](UngroupedRecord const& u) {
        if (!appId.empty() && !u.appId.empty() && u.appId == appId) return true;
        if (!label.empty() && CollapseSpaces(u.label) == CollapseSpaces(label)) return true;
        if (!path.empty() && !u.path.empty() &&
            ToLowerCopy(ExpandPath(u.path)) == ToLowerCopy(ExpandPath(path))) {
            return true;
        }
        return false;
    }), list.end());
    if (list.size() != before) WriteAllUngrouped(list);
}

void SaveDroppedShortcut(std::wstring const& groupName,
                         std::wstring const& label,
                         std::wstring const& path) {
    std::wstring appId = ExtractAppsFolderAppId(path);
    RemoveFromUngrouped(label, appId, path);
    auto drops = ReadAllDrops();
    drops.erase(std::remove_if(drops.begin(), drops.end(), [&](DropRecord const& d) {
        std::wstring dAppId = ExtractAppsFolderAppId(d.path);
        if (!appId.empty() && !dAppId.empty() && dAppId == appId) return true;
        if (!label.empty() && CollapseSpaces(d.label) == CollapseSpaces(label)) return true;
        if (!path.empty() && ToLowerCopy(ExpandPath(d.path)) == ToLowerCopy(ExpandPath(path))) {
            return true;
        }
        return false;
    }), drops.end());
    drops.push_back({groupName, label, path});
    WriteAllDrops(drops);
}

void CommitFolderReorder(int srcGroup, int dstGroup) {
    int n = static_cast<int>(g_settings.groups.size());
    if (srcGroup < 0 || srcGroup >= n || dstGroup < 0 || dstGroup >= n ||
        srcGroup == dstGroup) {
        return;
    }
    GroupItem moved = std::move(g_settings.groups[srcGroup]);
    g_settings.groups.erase(g_settings.groups.begin() + srcGroup);
    g_settings.groups.insert(g_settings.groups.begin() + dstGroup, std::move(moved));
    SaveGroupOrder();
    ApplyToAllTaskbars();
}

void CommitShortcutReorder(int groupIdx, int srcIdx, int dstIdx) {
    if (groupIdx < 0 || groupIdx >= static_cast<int>(g_settings.groups.size())) return;
    auto& list = g_settings.groups[groupIdx].shortcuts;
    int n = static_cast<int>(list.size());
    if (srcIdx < 0 || srcIdx >= n || dstIdx < 0 || dstIdx >= n || srcIdx == dstIdx) {
        return;
    }
    ShortcutItem moved = std::move(list[srcIdx]);
    list.erase(list.begin() + srcIdx);
    list.insert(list.begin() + dstIdx, std::move(moved));
    SaveGroupShortcutOrder(g_settings.groups[groupIdx]);
    ApplyToAllTaskbars();
}

void CommitShortcutMoveToGroup(int srcGroup, int srcIdx, int dstGroup, int dstSlot) {
    int gn = static_cast<int>(g_settings.groups.size());
    if (srcGroup < 0 || srcGroup >= gn || dstGroup < 0 || dstGroup >= gn ||
        srcGroup == dstGroup) {
        return;
    }
    auto& srcList = g_settings.groups[srcGroup].shortcuts;
    if (srcIdx < 0 || srcIdx >= static_cast<int>(srcList.size())) return;
    ShortcutItem item = srcList[srcIdx];

    SaveDroppedShortcut(g_settings.groups[dstGroup].name, item.label, item.path);

    srcList.erase(srcList.begin() + srcIdx);
    auto& dstList = g_settings.groups[dstGroup].shortcuts;
    dstList.erase(std::remove_if(dstList.begin(), dstList.end(), [&](ShortcutItem const& s) {
        return ShortcutMatchesIdentity(s, item.label, item.appId, item.path);
    }), dstList.end());
    int insertAt = (dstSlot < 0 || dstSlot > static_cast<int>(dstList.size()))
                       ? static_cast<int>(dstList.size())
                       : dstSlot;
    dstList.insert(dstList.begin() + insertAt, std::move(item));

    SaveGroupShortcutOrder(g_settings.groups[srcGroup]);
    SaveGroupShortcutOrder(g_settings.groups[dstGroup]);
    ApplyToAllTaskbars();
}

void CommitShortcutUngroup(int srcGroup, int srcIdx) {
    if (srcGroup < 0 || srcGroup >= static_cast<int>(g_settings.groups.size())) return;
    auto& srcList = g_settings.groups[srcGroup].shortcuts;
    if (srcIdx < 0 || srcIdx >= static_cast<int>(srcList.size())) return;
    ShortcutItem item = srcList[srcIdx];

    // Remove from drops if present
    auto drops = ReadAllDrops();
    drops.erase(std::remove_if(drops.begin(), drops.end(), [&](DropRecord const& d) {
        std::wstring dAppId = ExtractAppsFolderAppId(d.path);
        return ShortcutMatchesIdentity(item, d.label, dAppId, d.path);
    }), drops.end());
    WriteAllDrops(drops);

    // Add to ungrouped list (deduped)
    auto ug = ReadAllUngrouped();
    ug.erase(std::remove_if(ug.begin(), ug.end(), [&](UngroupedRecord const& u) {
        return ShortcutMatchesIdentity(item, u.label, u.appId, u.path);
    }), ug.end());
    ug.push_back({item.label, item.appId, item.path});
    WriteAllUngrouped(ug);

    srcList.erase(srcList.begin() + srcIdx);
    SaveGroupShortcutOrder(g_settings.groups[srcGroup]);
    ApplyToAllTaskbars();
}

void AcceptDroppedShortcut(TaskbarDrawerInstance& inst,
                           int groupIndex,
                           std::wstring const& label,
                           std::wstring const& autoId,
                           int dstSlot) {
    if (groupIndex < 0 || groupIndex >= static_cast<int>(g_settings.groups.size()) ||
        (label.empty() && autoId.empty())) {
        return;
    }
    std::wstring resolvedLabel = label;
    std::wstring path;

    // First check if this app was previously ungrouped so we restore its exact path/label
    for (auto const& u : ReadAllUngrouped()) {
        if ((!autoId.empty() && !u.appId.empty() && u.appId == autoId) ||
            (!label.empty() && CollapseSpaces(u.label) == CollapseSpaces(label))) {
            path = u.path;
            if (!u.label.empty()) resolvedLabel = u.label;
            break;
        }
    }
    if (path.empty() && !label.empty()) path = FindPinnedShortcutPath(label);
    if (path.empty() && !label.empty()) path = FindAppsFolderLaunch(label);
    if (path.empty() && !autoId.empty()) path = L"shell:AppsFolder\\" + autoId;
    if (path.empty()) {
        Wh_Log(L"No launch path for dropped shortcut %s", label.c_str());
        return;
    }
    std::wstring groupName = g_settings.groups[groupIndex].name;
    SaveDroppedShortcut(groupName, resolvedLabel, path);
    LoadSettings();

    // Find target group index after LoadSettings and insert at dstSlot if requested
    int liveGroupIdx = -1;
    for (size_t i = 0; i < g_settings.groups.size(); i++) {
        if (_wcsicmp(g_settings.groups[i].name.c_str(), groupName.c_str()) == 0) {
            liveGroupIdx = static_cast<int>(i);
            break;
        }
    }
    if (liveGroupIdx >= 0 && dstSlot >= 0) {
        auto& list = g_settings.groups[liveGroupIdx].shortcuts;
        int curIdx = -1;
        std::wstring appId = ExtractAppsFolderAppId(path);
        for (size_t i = 0; i < list.size(); i++) {
            if (ShortcutMatchesIdentity(list[i], resolvedLabel, appId, path)) {
                curIdx = static_cast<int>(i);
                break;
            }
        }
        if (curIdx >= 0) {
            int clamped = std::clamp(dstSlot, 0, static_cast<int>(list.size()) - 1);
            if (curIdx != clamped) {
                ShortcutItem moved = std::move(list[curIdx]);
                list.erase(list.begin() + curIdx);
                list.insert(list.begin() + clamped, std::move(moved));
            }
            SaveGroupShortcutOrder(g_settings.groups[liveGroupIdx]);
        }
    } else if (liveGroupIdx >= 0) {
        SaveGroupShortcutOrder(g_settings.groups[liveGroupIdx]);
    }

    ApplyToAllTaskbars();
    if (liveGroupIdx >= 0) {
        OpenGroup(inst, static_cast<size_t>(liveGroupIdx));
    }
}

FrameworkElement FindAnchorSystemButton(TaskbarDrawerInstance const& inst) {
    if (!inst.root || !inst.repeater) return nullptr;
    double rootWidth = inst.root.ActualWidth();
    double halfLimit = rootWidth > 100 ? rootWidth * 0.45 : 600.0;
    FrameworkElement best{nullptr};
    double bestRight = -1.0;

    int count = VisualTreeHelper::GetChildrenCount(inst.repeater);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(inst.repeater, i).try_as<FrameworkElement>();
        if (!child || child.Visibility() != Visibility::Visible ||
            child.ActualWidth() < 1) {
            continue;
        }
        if (IsMovableShortcutClass(winrt::get_class_name(child))) continue;
        double right = ElementRight(inst.root, child);
        if (right > bestRight && right <= halfLimit) {
            bestRight = right;
            best = child;
        }
    }
    return best;
}

Thickness& GetOrRecordBaseMargin(TaskbarDrawerInstance& inst,
                                 FrameworkElement const& button) {
    for (auto& entry : inst.shiftedButtons) {
        if (entry.button == button) return entry.baseMargin;
    }
    auto m = button.Margin();
    // Never snapshot a previously applied symmetric shift (+shift, -shift) as base margin.
    if (std::abs(m.Left) > 20.0 && std::abs(m.Left + m.Right) < 1.0) {
        m.Left = 0.0;
        m.Right = 0.0;
    }
    inst.shiftedButtons.push_back({button, m});
    return inst.shiftedButtons.back().baseMargin;
}

double ComputeRightBoundary(TaskbarDrawerInstance const& inst) {
    double bound = inst.root ? inst.root.ActualWidth() - 16.0 : 2000.0;
    if (!inst.root) return bound;
    double mid = inst.root.ActualWidth() * 0.5;
    int count = VisualTreeHelper::GetChildrenCount(inst.root);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(inst.root, i).try_as<FrameworkElement>();
        if (!child || child == inst.host || child == inst.repeater ||
            child.Visibility() != Visibility::Visible ||
            child.ActualWidth() < 1) {
            continue;
        }
        auto name = child.Name();
        if (name == kMetricsName || name == kHostName || name == kUngroupBarName ||
            name == kDragGhostName) {
            continue;
        }
        if (winrt::get_class_name(child) == L"Taskbar.TaskbarBackground") continue;
        double left = ElementLeft(inst.root, child);
        if (left >= mid && left < bound) bound = left;
    }
    return bound;
}

void ApplyLayout(TaskbarDrawerInstance& inst) {
    if (!inst.root || !inst.host || inst.pointerDown) return;
    if (!inst.repeater) {
        inst.repeater = FindDirectChildByName(inst.root, L"TaskbarFrameRepeater");
    }
    if (!inst.repeater) return;

    auto anchor = FindAnchorSystemButton(inst);
    double systemRight = anchor ? ElementRight(inst.root, anchor) : 96.0;

    double metricsRight = systemRight;
    if (auto metrics = FindDirectChildByName(inst.root, kMetricsName)) {
        if (metrics.Visibility() == Visibility::Visible &&
            metrics.ActualWidth() > 1) {
            double mr = ElementRight(inst.root, metrics);
            if (mr > systemRight) metricsRight = mr;
            inst.lastMetricsWidth = metrics.ActualWidth();
        } else {
            // Metrics widget is present in RootGrid but temporarily Collapsed;
            // keep its slot open so it can immediately reappear without deadlock.
            double mw = (std::isfinite(metrics.Width()) && metrics.Width() > 1.0)
                            ? metrics.Width()
                            : (inst.lastMetricsWidth > 1.0 ? inst.lastMetricsWidth : 410.0);
            double ml = metrics.Margin().Left;
            double reservedRight = (std::isfinite(ml) && ml > systemRight)
                                       ? (ml + mw)
                                       : (systemRight + 12.0 + mw);
            if (reservedRight > metricsRight) metricsRight = reservedRight;
        }
    }

    double hostLeft = metricsRight + 8.0;
    double hostWidth = ComputeHostWidth(inst);
    double wantedButtonsLeft = hostLeft + hostWidth + 8.0;

    auto hostMargin = inst.host.Margin();
    if (std::abs(hostMargin.Left - hostLeft) > 0.5) {
        inst.host.Margin({hostLeft, 0, 0, 0});
    }
    inst.host.HorizontalAlignment(HorizontalAlignment::Left);
    inst.host.VerticalAlignment(VerticalAlignment::Center);

    std::vector<FrameworkElement> buttons;
    CollectMovableButtons(inst.repeater, buttons);
    std::vector<FrameworkElement> visibleButtons;
    visibleButtons.reserve(buttons.size());
    for (auto const& btn : buttons) {
        if (!IsOnTaskbarRow(inst.root, btn)) {
            RestoreShiftedButton(inst, btn);
            continue;
        }
        if (btn.Visibility() == Visibility::Visible && btn.ActualWidth() >= 1 &&
            !AlreadyHidden(inst, btn)) {
            visibleButtons.push_back(btn);
        }
    }

    double rightBound = ComputeRightBoundary(inst);
    double totalVisibleWidth = 0;
    for (auto const& btn : visibleButtons) totalVisibleWidth += btn.ActualWidth();
    if (wantedButtonsLeft + totalVisibleWidth > rightBound - 8.0) {
        double maxLeft = std::max(hostLeft + 20.0, rightBound - 8.0 - totalVisibleWidth);
        wantedButtonsLeft = std::min(wantedButtonsLeft, maxLeft);
    }

    if (!visibleButtons.empty()) {
        double firstSlotX = 1e9;
        for (auto const& btn : visibleButtons) {
            auto const& base = GetOrRecordBaseMargin(inst, btn);
            double applied = btn.Margin().Left - base.Left;
            double tx = GetTranslateX(btn);
            double slotX = ElementLeft(inst.root, btn) - applied - tx;
            if (!std::isfinite(slotX)) continue;
            // A live taskbar button's natural slot cannot lie left of Start/Search.
            slotX = std::max(slotX, systemRight - 2.0);
            firstSlotX = std::min(firstSlotX, slotX);
        }
        if (firstSlotX < 1e8) {
            double rootWidth = inst.root.ActualWidth();
            double maxShift = rootWidth > 100.0 ? std::max(0.0, rootWidth - systemRight) : 2000.0;
            double shift = std::clamp(wantedButtonsLeft - firstSlotX, 0.0, maxShift);
            for (auto const& btn : visibleButtons) {
                auto const& base = GetOrRecordBaseMargin(inst, btn);
                Thickness target{base.Left + shift, base.Top,
                                 base.Right - shift, base.Bottom};
                auto cur = btn.Margin();
                if (std::abs(cur.Left - target.Left) > 0.5 ||
                    std::abs(cur.Right - target.Right) > 0.5) {
                    btn.Margin(target);
                }
            }
        }
    }
}

void SyncTaskbar(TaskbarDrawerInstance& inst) {
    if (g_unloading || inst.syncing || !inst.root || !inst.host) return;
    if (!inst.hwnd || !IsWindow(inst.hwnd)) {
        RemoveUi(inst);
        return;
    }
    if (inst.pointerDown && inst.dragKind != DragKind::ExternalTaskButton &&
        (GetAsyncKeyState(VK_LBUTTON) & 0x8000) == 0) {
        CancelDrag(inst);
    }
    if (inst.pointerDown) return;
    inst.syncing = true;
    try {
        CollapseAndSyncAlerts(inst);
        ApplyLayout(inst);
    } catch (...) {
        Wh_Log(L"Shortcut drawer sync failed: %08X",
               static_cast<unsigned>(winrt::to_hresult()));
    }
    inst.syncing = false;
}

void ApplyClipWidth(DrawerUi& drawer, double width) {
    if (!drawer.clip) return;
    double clamped = std::max(0.0, width);
    if (clamped <= 0.5) {
        drawer.clip.Width(0);
        drawer.clip.Clip(nullptr);
        if (drawer.clip.Visibility() != Visibility::Collapsed) {
            drawer.clip.Visibility(Visibility::Collapsed);
        }
    } else {
        if (drawer.clip.Visibility() != Visibility::Visible) {
            drawer.clip.Visibility(Visibility::Visible);
        }
        drawer.clip.Width(clamped);
        RectangleGeometry geom;
        geom.Rect({0.0f, 0.0f, static_cast<float>(clamped),
                   static_cast<float>(ButtonHeightPx())});
        drawer.clip.Clip(geom);
    }
}

void TickSlide(TaskbarDrawerInstance& inst) {
    if (g_unloading) {
        if (inst.slideTimer) inst.slideTimer.Stop();
        return;
    }
    bool moving = false;
    double stepBase = g_settings.slideMs <= 0 ? 1.0 : (16.0 / g_settings.slideMs);
    for (auto& drawer : inst.drawers) {
        double delta = drawer.targetWidth - drawer.currentWidth;
        if (std::abs(delta) < 0.6) {
            drawer.currentWidth = drawer.targetWidth;
        } else {
            drawer.currentWidth += delta * std::min(1.0, stepBase * 2.4);
            moving = true;
        }
        ApplyClipWidth(drawer, drawer.currentWidth);
    }
    ApplyLayout(inst);
    if (!moving && inst.slideTimer) inst.slideTimer.Stop();
}

void UpdateShortcutHighlight(ShortcutUi& ui) {
    if (!ui.button) return;
    bool stacked = ui.running.count >= 2;
    auto front = ui.badge.cardFront ? ui.badge.cardFront : ui.button;

    if (stacked && ui.badge.cardFront && ui.badge.stackBack) {
        // Native Windows 11 stacked-card look: front card narrowed 4px on right,
        // back card peeking 4px behind it on the right with subtle layered borders.
        ui.badge.cardFront.Margin({0, 0, 4, 0});
        ui.badge.cardFront.BorderThickness({1, 1, 1, 1});
        ui.badge.stackBack.Visibility(Visibility::Visible);
        if (ui.badge.iconImage) ui.badge.iconImage.Margin({0, 0, 4, 0});
        if (ui.badge.runningIndicator) ui.badge.runningIndicator.Margin({0, 0, 4, 1});

        Windows::UI::Color frontBg, frontBorder, backBg, backBorder;
        if (ui.alert.hasAttention) {
            frontBg = ui.hovered ? Windows::UI::Color{124, 245, 132, 34}
                                 : Windows::UI::Color{92, 235, 118, 24};
            frontBorder = Windows::UI::Color{120, 255, 170, 90};
            backBg = ui.hovered ? Windows::UI::Color{76, 235, 118, 24}
                                : Windows::UI::Color{56, 220, 105, 20};
            backBorder = Windows::UI::Color{80, 255, 160, 80};
        } else if (ui.hovered) {
            frontBg = Windows::UI::Color{40, 255, 255, 255};
            frontBorder = Windows::UI::Color{52, 255, 255, 255};
            backBg = Windows::UI::Color{20, 255, 255, 255};
            backBorder = Windows::UI::Color{32, 255, 255, 255};
        } else if (ui.running.active) {
            frontBg = Windows::UI::Color{30, 255, 255, 255};
            frontBorder = Windows::UI::Color{42, 255, 255, 255};
            backBg = Windows::UI::Color{15, 255, 255, 255};
            backBorder = Windows::UI::Color{26, 255, 255, 255};
        } else {
            frontBg = Windows::UI::Color{15, 255, 255, 255};
            frontBorder = Windows::UI::Color{24, 255, 255, 255};
            backBg = Windows::UI::Color{8, 255, 255, 255};
            backBorder = Windows::UI::Color{16, 255, 255, 255};
        }
        ui.badge.cardFront.Background(SolidColorBrush(frontBg));
        ui.badge.cardFront.BorderBrush(SolidColorBrush(frontBorder));
        ui.badge.stackBack.Background(SolidColorBrush(backBg));
        ui.badge.stackBack.BorderBrush(SolidColorBrush(backBorder));
        ui.button.Background(SolidColorBrush(Windows::UI::Colors::Transparent()));
        return;
    }

    if (ui.badge.stackBack) ui.badge.stackBack.Visibility(Visibility::Collapsed);
    if (ui.badge.cardFront) {
        ui.badge.cardFront.Margin({0, 0, 0, 0});
        ui.badge.cardFront.BorderThickness({0, 0, 0, 0});
        ui.badge.cardFront.BorderBrush(nullptr);
    }
    if (ui.badge.iconImage) ui.badge.iconImage.Margin({0, 0, 0, 0});
    if (ui.badge.runningIndicator) ui.badge.runningIndicator.Margin({0, 0, 0, 1});

    Windows::UI::Color color = Windows::UI::Colors::Transparent();
    if (ui.alert.hasAttention) {
        color = ui.hovered ? Windows::UI::Color{124, 245, 132, 34}
                           : Windows::UI::Color{92, 235, 118, 24};
    } else if (ui.hovered) {
        color = Windows::UI::Color{32, 255, 255, 255};
    } else if (ui.running.active) {
        color = Windows::UI::Color{24, 255, 255, 255};
    }
    front.Background(SolidColorBrush(color));
    if (front != ui.button) {
        ui.button.Background(SolidColorBrush(Windows::UI::Colors::Transparent()));
    }
}

void UpdateCategoryHighlights(TaskbarDrawerInstance& inst) {
    for (auto& drawer : inst.drawers) {
        if (!drawer.category) continue;
        bool open = drawer.isOpen;
        bool attn = drawer.alert.hasAttention;

        if (drawer.chrome) {
            if (open) {
                drawer.chrome.Background(SolidColorBrush(
                    attn ? Windows::UI::Color{44, 245, 145, 45}
                         : Windows::UI::Color{34, 255, 255, 255}));
                drawer.chrome.BorderBrush(SolidColorBrush(
                    attn ? Windows::UI::Color{96, 250, 150, 50}
                         : Windows::UI::Color{52, 255, 255, 255}));
            } else {
                drawer.chrome.Background(
                    SolidColorBrush(Windows::UI::Colors::Transparent()));
                drawer.chrome.BorderBrush(
                    SolidColorBrush(Windows::UI::Colors::Transparent()));
            }
        }

        Windows::UI::Color catColor = Windows::UI::Colors::Transparent();
        if (attn) {
            catColor = drawer.categoryHovered
                           ? Windows::UI::Color{124, 245, 132, 34}
                           : Windows::UI::Color{92, 235, 118, 24};
        } else if (open) {
            catColor = drawer.categoryHovered
                           ? Windows::UI::Color{44, 255, 255, 255}
                           : Windows::UI::Color{28, 255, 255, 255};
        } else if (drawer.categoryHovered) {
            catColor = Windows::UI::Color{26, 255, 255, 255};
        } else if (drawer.running.active) {
            catColor = Windows::UI::Color{22, 255, 255, 255};
        }
        drawer.category.Background(SolidColorBrush(catColor));
    }
}

void SaveOpenGroupNames(TaskbarDrawerInstance& inst) {
    inst.openGroupNames.clear();
    for (auto const& drawer : inst.drawers) {
        if (drawer.isOpen) inst.openGroupNames.push_back(drawer.groupName);
    }
}

bool WasGroupOpen(TaskbarDrawerInstance const& inst, std::wstring const& name) {
    for (auto const& openName : inst.openGroupNames) {
        if (openName == name) return true;
    }
    return false;
}

void ApplyDrawerTargets(TaskbarDrawerInstance& inst, bool immediate) {
    double slotW = static_cast<double>(SlotOuterWidthPx());
    for (size_t i = 0; i < inst.drawers.size(); i++) {
        double width = 0;
        if (inst.drawers[i].isOpen && i < g_settings.groups.size()) {
            width = g_settings.groups[i].shortcuts.size() * slotW;
        }
        inst.drawers[i].targetWidth = width;
        if (immediate || g_settings.slideMs <= 0) {
            inst.drawers[i].currentWidth = width;
            ApplyClipWidth(inst.drawers[i], width);
        }
    }
    UpdateCategoryHighlights(inst);
    if (immediate || g_settings.slideMs <= 0) {
        ApplyLayout(inst);
        return;
    }
    if (!inst.slideTimer) {
        TaskbarDrawerInstance* instPtr = &inst;
        inst.slideTimer = DispatcherTimer();
        inst.slideTimer.Interval(std::chrono::milliseconds(16));
        inst.slideTickToken = inst.slideTimer.Tick(
            [instPtr](auto const&, auto const&) { TickSlide(*instPtr); });
    }
    inst.slideTimer.Start();
}

void ToggleGroup(TaskbarDrawerInstance& inst, size_t groupIndex) {
    if (groupIndex >= inst.drawers.size()) return;
    HideFlyout();
    inst.drawers[groupIndex].isOpen = !inst.drawers[groupIndex].isOpen;
    SaveOpenGroupNames(inst);
    ApplyDrawerTargets(inst, false);
    SyncTaskbar(inst);
}

void OpenGroup(TaskbarDrawerInstance& inst, size_t groupIndex) {
    if (groupIndex >= inst.drawers.size()) return;
    inst.drawers[groupIndex].isOpen = true;
    SaveOpenGroupNames(inst);
    ApplyDrawerTargets(inst, false);
    SyncTaskbar(inst);
}

void RevokeButtonEvents(ButtonEvents& ev) {
    if (!ev.element) return;
    try {
        if (ev.rightTapped.value) ev.element.RightTapped(ev.rightTapped);
        if (ev.pressed.value) ev.element.PointerPressed(ev.pressed);
        if (ev.moved.value) ev.element.PointerMoved(ev.moved);
        if (ev.released.value) ev.element.PointerReleased(ev.released);
        if (ev.captureLost.value) ev.element.PointerCaptureLost(ev.captureLost);
        if (ev.canceled.value) ev.element.PointerCanceled(ev.canceled);
        if (ev.entered.value) ev.element.PointerEntered(ev.entered);
        if (ev.exited.value) ev.element.PointerExited(ev.exited);
    } catch (...) {
    }
    ev.rightTapped = {};
    ev.pressed = {};
    ev.moved = {};
    ev.released = {};
    ev.captureLost = {};
    ev.canceled = {};
    ev.entered = {};
    ev.exited = {};
    ev.element = nullptr;
}

void SetElementTranslate(FrameworkElement const& el, double x, double y) {
    if (!el) return;
    try {
        if (std::abs(x) < 0.05 && std::abs(y) < 0.05) {
            el.RenderTransform(nullptr);
            return;
        }
        auto tx = el.RenderTransform().try_as<TranslateTransform>();
        if (!tx) {
            tx = TranslateTransform();
            el.RenderTransform(tx);
        }
        tx.X(x);
        tx.Y(y);
    } catch (...) {
    }
}

void SnapshotDragGeometry(TaskbarDrawerInstance& inst) {
    inst.dragSlotLefts.clear();
    inst.dragSlotWidths.clear();
    inst.dragItemsLefts.clear();
    if (!inst.root || !inst.host) return;
    inst.dragHostLeft = ElementLeft(inst.root, inst.host);
    inst.dragHostRight = inst.dragHostLeft + inst.host.ActualWidth();
    for (auto const& drawer : inst.drawers) {
        double left = drawer.chrome ? ElementLeft(inst.root, drawer.chrome) : 0.0;
        double width = drawer.chrome ? (drawer.chrome.ActualWidth() + 2.0) : 0.0;
        double itemsLeft = (drawer.items && drawer.isOpen)
                               ? ElementLeft(inst.root, drawer.items)
                               : (left + width);
        inst.dragSlotLefts.push_back(left);
        inst.dragSlotWidths.push_back(width);
        inst.dragItemsLefts.push_back(itemsLeft);
    }
}

void ClearDragVisuals(TaskbarDrawerInstance& inst) {
    for (auto& drawer : inst.drawers) {
        drawer.categoryHovered = false;
        if (drawer.chrome) {
            SetElementTranslate(drawer.chrome, 0.0, 0.0);
            drawer.chrome.Opacity(1.0);
            Canvas::SetZIndex(drawer.chrome, 0);
        }
        ApplyClipWidth(drawer, drawer.currentWidth);
        for (auto& sui : drawer.shortcuts) {
            sui.hovered = false;
            if (sui.button) {
                SetElementTranslate(sui.button, 0.0, 0.0);
                sui.button.Opacity(1.0);
                sui.button.BorderThickness({0, 0, 0, 0});
                sui.button.BorderBrush(nullptr);
                Canvas::SetZIndex(sui.button, 0);
            }
            UpdateShortcutHighlight(sui);
        }
    }
    if (inst.ungroupIndicator) {
        inst.ungroupIndicator.Visibility(Visibility::Collapsed);
    }
    if (inst.dragGhost) {
        inst.dragGhost.Visibility(Visibility::Collapsed);
        SetElementTranslate(inst.dragGhost, 0.0, 0.0);
    }
    UpdateCategoryHighlights(inst);
}

void ResetDragState(TaskbarDrawerInstance& inst) {
    if (inst.extDragTimer) {
        try {
            inst.extDragTimer.Stop();
        } catch (...) {
        }
    }
    auto captured = inst.dragCapturedEl;
    bool wasCaptured = inst.dragPointerCaptured;
    inst.pointerDown = false;
    inst.dragMoved = false;
    inst.dragKind = DragKind::None;
    inst.dragAction = DragAction::None;
    inst.dragSrcGroup = -1;
    inst.dragSrcShortcut = -1;
    inst.dragDstGroup = -1;
    inst.dragDstSlot = -1;
    inst.dragName.clear();
    inst.dragAutoId.clear();
    inst.dragCapturedEl = nullptr;
    inst.dragPointerCaptured = false;
    if (wasCaptured && captured) {
        try {
            captured.ReleasePointerCaptures();
        } catch (...) {
        }
    }
}

void CancelDrag(TaskbarDrawerInstance& inst) {
    ClearDragVisuals(inst);
    ResetDragState(inst);
}

void UpdateDrag(TaskbarDrawerInstance& inst, Point point) {
    if (!inst.root || !inst.host) return;
    double slotW = static_cast<double>(SlotOuterWidthPx());
    int groupCount = static_cast<int>(inst.drawers.size());
    if (static_cast<int>(inst.dragSlotLefts.size()) != groupCount) return;

    if (inst.dragKind == DragKind::Folder) {
        int src = inst.dragSrcGroup;
        if (src < 0 || src >= groupCount) return;
        double srcLeft = inst.dragSlotLefts[src];
        double srcW = inst.dragSlotWidths[src];
        double rawDx = point.X - inst.pressPoint.X;
        double minDx = inst.dragHostLeft - srcLeft - 12.0;
        double maxDx = inst.dragHostRight - (srcLeft + srcW) + 12.0;
        double dx = std::clamp(rawDx, minDx, maxDx);

        if (auto chrome = inst.drawers[src].chrome) {
            Canvas::SetZIndex(chrome, 100);
            chrome.Opacity(0.92);
            SetElementTranslate(chrome, dx, -2.0);
        }

        double center = srcLeft + srcW * 0.5 + dx;
        int dst = 0;
        for (int j = 0; j < groupCount; j++) {
            if (j == src) continue;
            double mid = inst.dragSlotLefts[j] + inst.dragSlotWidths[j] * 0.5;
            if (mid < center) dst++;
        }
        dst = std::clamp(dst, 0, groupCount - 1);
        inst.dragAction = DragAction::ReorderFolder;
        inst.dragDstGroup = dst;

        for (int j = 0; j < groupCount; j++) {
            if (j == src) continue;
            double tx = 0.0;
            if (src < dst && j > src && j <= dst) tx = -srcW;
            else if (src > dst && j >= dst && j < src) tx = srcW;
            SetElementTranslate(inst.drawers[j].chrome, tx, 0.0);
        }
        return;
    }

    if (inst.dragKind == DragKind::Shortcut) {
        int srcG = inst.dragSrcGroup;
        int srcS = inst.dragSrcShortcut;
        if (srcG < 0 || srcG >= groupCount) return;
        auto& srcDrawer = inst.drawers[srcG];
        if (srcS < 0 || srcS >= static_cast<int>(srcDrawer.shortcuts.size())) return;
        auto srcBtn = srcDrawer.shortcuts[srcS].button;
        if (!srcBtn) return;

        // Clear source drawer clip so the picked-up icon glides freely over the whole taskbar
        if (srcDrawer.clip) srcDrawer.clip.Clip(nullptr);
        if (srcDrawer.chrome) Canvas::SetZIndex(srcDrawer.chrome, 100);
        Canvas::SetZIndex(srcBtn, 100);
        srcBtn.Opacity(0.92);

        double dx = point.X - inst.pressPoint.X;
        double dy = std::clamp((point.Y - inst.pressPoint.Y) * 0.2, -4.0, 4.0) - 2.0;
        SetElementTranslate(srcBtn, dx, dy);

        // Reset sibling transforms and drop highlights before applying current target feedback
        UpdateCategoryHighlights(inst);
        for (int gi = 0; gi < groupCount; gi++) {
            auto& d = inst.drawers[gi];
            for (size_t si = 0; si < d.shortcuts.size(); si++) {
                if (gi == srcG && static_cast<int>(si) == srcS) continue;
                SetElementTranslate(d.shortcuts[si].button, 0.0, 0.0);
            }
        }
        srcBtn.BorderThickness({0, 0, 0, 0});
        srcBtn.BorderBrush(nullptr);
        if (inst.ungroupIndicator) inst.ungroupIndicator.Visibility(Visibility::Collapsed);
        if (inst.dragGhost) inst.dragGhost.Visibility(Visibility::Collapsed);

        double srcLeft = inst.dragSlotLefts[srcG];
        double srcRight = srcLeft + inst.dragSlotWidths[srcG];

        // Zone 1: Inside source drawer -> live reorder within same drawer
        if (point.X >= srcLeft - 4.0 && point.X <= srcRight + 4.0) {
            int n = static_cast<int>(srcDrawer.shortcuts.size());
            int rawSlot = static_cast<int>(
                std::floor((point.X - inst.dragItemsLefts[srcG]) / slotW));
            int dstSlot = std::clamp(rawSlot, 0, std::max(0, n - 1));
            inst.dragAction = DragAction::ReorderInGroup;
            inst.dragDstGroup = srcG;
            inst.dragDstSlot = dstSlot;

            for (int k = 0; k < n; k++) {
                if (k == srcS) continue;
                double tx = 0.0;
                if (srcS < dstSlot && k > srcS && k <= dstSlot) tx = -slotW;
                else if (srcS > dstSlot && k >= dstSlot && k < srcS) tx = slotW;
                SetElementTranslate(srcDrawer.shortcuts[k].button, tx, 0.0);
            }
            return;
        }

        // Outside source drawer -> float an unclipped ghost icon under the cursor
        SetElementTranslate(srcBtn, 0.0, 0.0);
        srcBtn.Opacity(0.25);
        if (inst.dragGhost && inst.dragGhostImage) {
            inst.dragGhostImage.Source(srcDrawer.shortcuts[srcS].icon);
            double ghostLeft = point.X - static_cast<double>(ButtonWidthPx()) * 0.5;
            inst.dragGhost.Margin({std::max(0.0, ghostLeft), 0, 0, 0});
            SetElementTranslate(inst.dragGhost, 0.0, dy);
            inst.dragGhost.BorderBrush(
                SolidColorBrush(Windows::UI::Color{210, 96, 205, 255}));
            inst.dragGhost.Visibility(Visibility::Visible);
        }

        // Zone 2: Over another folder (closed or open) -> move to that folder
        for (int gi = 0; gi < groupCount; gi++) {
            if (gi == srcG) continue;
            double gl = inst.dragSlotLefts[gi];
            double gr = gl + inst.dragSlotWidths[gi];
            if (point.X >= gl && point.X <= gr) {
                inst.dragAction = DragAction::MoveToGroup;
                inst.dragDstGroup = gi;
                inst.dragDstSlot = -1;
                if (auto targetChrome = inst.drawers[gi].chrome) {
                    targetChrome.Background(
                        SolidColorBrush(Windows::UI::Color{48, 96, 205, 255}));
                    targetChrome.BorderBrush(
                        SolidColorBrush(Windows::UI::Color{220, 96, 205, 255}));
                }
                if (inst.drawers[gi].isOpen && point.X >= inst.dragItemsLefts[gi] - 6.0) {
                    int n = static_cast<int>(inst.drawers[gi].shortcuts.size());
                    int rawSlot = static_cast<int>(
                        std::round((point.X - inst.dragItemsLefts[gi]) / slotW));
                    int dstSlot = std::clamp(rawSlot, 0, n);
                    inst.dragDstSlot = dstSlot;
                    for (int k = 0; k < n; k++) {
                        double tx = (k >= dstSlot) ? 6.0 : -3.0;
                        SetElementTranslate(inst.drawers[gi].shortcuts[k].button, tx, 0.0);
                    }
                }
                return;
            }
        }

        // Zone 3: Outside all folders -> ungroup onto the native Windows taskbar
        inst.dragAction = DragAction::UngroupToTaskbar;
        inst.dragDstGroup = -1;
        inst.dragDstSlot = -1;
        if (inst.ungroupIndicator) {
            inst.ungroupIndicator.Margin({inst.dragHostRight + 3.0, 0, 0, 0});
            inst.ungroupIndicator.Visibility(Visibility::Visible);
        }
        return;
    }

    if (inst.dragKind == DragKind::ExternalTaskButton) {
        UpdateCategoryHighlights(inst);
        inst.dragDstGroup = -1;
        inst.dragDstSlot = -1;
        for (int gi = 0; gi < groupCount; gi++) {
            double gl = inst.dragSlotLefts[gi];
            double gr = gl + inst.dragSlotWidths[gi];
            if (point.X >= gl && point.X <= gr) {
                inst.dragDstGroup = gi;
                if (auto targetChrome = inst.drawers[gi].chrome) {
                    targetChrome.Background(
                        SolidColorBrush(Windows::UI::Color{48, 96, 205, 255}));
                    targetChrome.BorderBrush(
                        SolidColorBrush(Windows::UI::Color{220, 96, 205, 255}));
                }
                if (inst.drawers[gi].isOpen && point.X >= inst.dragItemsLefts[gi] - 6.0) {
                    int n = static_cast<int>(inst.drawers[gi].shortcuts.size());
                    int rawSlot = static_cast<int>(
                        std::round((point.X - inst.dragItemsLefts[gi]) / slotW));
                    inst.dragDstSlot = std::clamp(rawSlot, 0, n);
                }
                break;
            }
        }
    }
}

void FinishDrag(TaskbarDrawerInstance& inst, Point point) {
    DragKind kind = inst.dragKind;
    DragAction action = inst.dragAction;
    bool moved = inst.dragMoved;
    int srcG = inst.dragSrcGroup;
    int srcS = inst.dragSrcShortcut;
    int dstG = inst.dragDstGroup;
    int dstSlot = inst.dragDstSlot;
    std::wstring extLabel = inst.dragName;
    std::wstring extAutoId = inst.dragAutoId;

    if (moved) {
        UpdateDrag(inst, point);
        action = inst.dragAction;
        dstG = inst.dragDstGroup;
        dstSlot = inst.dragDstSlot;
    }

    ClearDragVisuals(inst);
    ResetDragState(inst);

    if (!moved) {
        SyncTaskbar(inst);
        return;
    }

    if (kind == DragKind::Folder && action == DragAction::ReorderFolder &&
        dstG >= 0 && dstG != srcG) {
        CommitFolderReorder(srcG, dstG);
        return;
    }
    if (kind == DragKind::Shortcut) {
        if (action == DragAction::ReorderInGroup && dstSlot >= 0 && dstSlot != srcS) {
            CommitShortcutReorder(srcG, srcS, dstSlot);
            return;
        }
        if (action == DragAction::MoveToGroup && dstG >= 0 && dstG != srcG) {
            CommitShortcutMoveToGroup(srcG, srcS, dstG, dstSlot);
            return;
        }
        if (action == DragAction::UngroupToTaskbar) {
            CommitShortcutUngroup(srcG, srcS);
            return;
        }
    }
    if (kind == DragKind::ExternalTaskButton && (!extLabel.empty() || !extAutoId.empty())) {
        int dropGroup = dstG >= 0 ? dstG : CategoryIndexAtPoint(inst, point);
        if (dropGroup >= 0) {
            AcceptDroppedShortcut(inst, dropGroup, extLabel, extAutoId, dstSlot);
            return;
        }
    }
    SyncTaskbar(inst);
}

Point CursorPointInRoot(TaskbarDrawerInstance const& inst) {
    POINT sp{};
    GetCursorPos(&sp);
    if (inst.hwnd) ScreenToClient(inst.hwnd, &sp);
    double scale = 1.0;
    try {
        if (inst.root) {
            if (auto xr = inst.root.XamlRoot()) {
                double rs = xr.RasterizationScale();
                if (std::isfinite(rs) && rs > 0.1) scale = rs;
            }
        }
    } catch (...) {
    }
    return {static_cast<float>(sp.x / scale), static_cast<float>(sp.y / scale)};
}

void TickExternalDrag(TaskbarDrawerInstance& inst) {
    if (g_unloading || !inst.pointerDown || !inst.root ||
        inst.dragKind != DragKind::ExternalTaskButton) {
        if (inst.extDragTimer) inst.extDragTimer.Stop();
        return;
    }
    Point pt = CursorPointInRoot(inst);
    if (!inst.dragMoved &&
        (std::abs(pt.X - inst.pressPoint.X) > 6.0 ||
         std::abs(pt.Y - inst.pressPoint.Y) > 6.0)) {
        inst.dragMoved = true;
    }
    if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) == 0) {
        if (inst.extDragTimer) inst.extDragTimer.Stop();
        FinishDrag(inst, pt);
        return;
    }
    if (inst.dragMoved) {
        UpdateDrag(inst, pt);
    }
}

void StartExternalDragPoll(TaskbarDrawerInstance& inst) {
    if (!inst.extDragTimer) {
        TaskbarDrawerInstance* instPtr = &inst;
        inst.extDragTimer = DispatcherTimer();
        inst.extDragTimer.Interval(std::chrono::milliseconds(16));
        inst.extDragTickToken = inst.extDragTimer.Tick(
            [instPtr](auto const&, auto const&) { TickExternalDrag(*instPtr); });
    }
    inst.extDragTimer.Start();
}

void RemoveUi(TaskbarDrawerInstance& inst) {
    if (inst.extDragTimer) {
        try {
            inst.extDragTimer.Stop();
            if (inst.extDragTickToken.value) inst.extDragTimer.Tick(inst.extDragTickToken);
        } catch (...) {
        }
        inst.extDragTickToken = {};
        inst.extDragTimer = nullptr;
    }
    if (inst.slideTimer) {
        try {
            inst.slideTimer.Stop();
            if (inst.slideTickToken.value) inst.slideTimer.Tick(inst.slideTickToken);
        } catch (...) {
        }
        inst.slideTickToken = {};
        inst.slideTimer = nullptr;
    }
    if (inst.syncTimer) {
        try {
            inst.syncTimer.Stop();
            if (inst.syncTickToken.value) inst.syncTimer.Tick(inst.syncTickToken);
        } catch (...) {
        }
        inst.syncTickToken = {};
        inst.syncTimer = nullptr;
    }

    for (auto& drawer : inst.drawers) {
        RevokeButtonEvents(drawer.categoryEvents);
        for (auto& sui : drawer.shortcuts) {
            RevokeButtonEvents(sui.events);
            sui.button = nullptr;
            sui.badge.cardFront = nullptr;
            sui.badge.stackBack = nullptr;
            sui.badge.iconImage = nullptr;
            sui.badge.pill = nullptr;
            sui.badge.text = nullptr;
            sui.badge.runningIndicator = nullptr;
        }
        drawer.shortcuts.clear();
        drawer.chrome = nullptr;
        drawer.category = nullptr;
        drawer.categoryBadge.cardFront = nullptr;
        drawer.categoryBadge.stackBack = nullptr;
        drawer.categoryBadge.iconImage = nullptr;
        drawer.categoryBadge.pill = nullptr;
        drawer.categoryBadge.text = nullptr;
        drawer.categoryBadge.runningIndicator = nullptr;
        drawer.clip = nullptr;
        drawer.items = nullptr;
    }
    inst.drawers.clear();

    RestoreHiddenButtons(inst);
    RestoreShiftedButtons(inst);

    if (inst.root && inst.handlersAttached) {
        try {
            if (inst.pressHandler)
                inst.root.RemoveHandler(UIElement::PointerPressedEvent(),
                                        inst.pressHandler);
            if (inst.moveHandler)
                inst.root.RemoveHandler(UIElement::PointerMovedEvent(),
                                        inst.moveHandler);
            if (inst.releaseHandler)
                inst.root.RemoveHandler(UIElement::PointerReleasedEvent(),
                                        inst.releaseHandler);
        } catch (...) {
        }
    }
    inst.pressHandler = nullptr;
    inst.moveHandler = nullptr;
    inst.releaseHandler = nullptr;
    inst.handlersAttached = false;

    ResetDragState(inst);

    if (inst.root) {
        try {
            auto children = inst.root.Children();
            for (uint32_t i = 0; i < children.Size();) {
                auto element = children.GetAt(i).try_as<FrameworkElement>();
                if (element && (element.Name() == kHostName ||
                                element.Name() == kUngroupBarName ||
                                element.Name() == kDragGhostName)) {
                    children.RemoveAt(i);
                    continue;
                }
                i++;
            }
        } catch (...) {
        }
    }

    inst.dragGhostImage = nullptr;
    inst.dragGhost = nullptr;
    inst.ungroupIndicator = nullptr;
    inst.host = nullptr;
    inst.repeater = nullptr;
    inst.root = nullptr;
}

void UninitAllOnUiThread(void*) {
    if (g_instances) {
        for (auto& inst : *g_instances) {
            if (inst) {
                try {
                    RemoveUi(*inst);
                } catch (...) {
                }
            }
        }
        g_instances.reset();
    }
    DestroyFlyoutWindow();
    for (auto& sub : g_frameLoadedSubs) {
        try {
            if (auto frame = sub.frame.get(); frame && sub.token.value) {
                frame.Loaded(sub.token);
            }
        } catch (...) {
        }
    }
    g_frameLoadedSubs.clear();
}

bool BuildUi(TaskbarDrawerInstance& inst, Grid root) {
    SaveOpenGroupNames(inst);
    RemoveUi(inst);
    if (!root || g_settings.groups.empty()) return false;

    StackPanel host;
    host.Name(kHostName);
    host.Orientation(Orientation::Horizontal);
    host.VerticalAlignment(VerticalAlignment::Center);
    host.HorizontalAlignment(HorizontalAlignment::Left);
    Canvas::SetZIndex(host, 20);

    int catGlyphSize = std::clamp(g_settings.iconSize - 2, 24, 34);
    int shortcutGlyphSize = std::clamp(g_settings.iconSize - 4, 22, 34);

    TaskbarDrawerInstance* instPtr = &inst;
    inst.drawers.clear();
    inst.drawers.reserve(g_settings.groups.size());

    for (size_t groupIndex = 0; groupIndex < g_settings.groups.size();
         groupIndex++) {
        auto const& group = g_settings.groups[groupIndex];
        std::wstring fallback =
            group.shortcuts.empty() ? L"" : group.shortcuts.front().path;

        DrawerUi drawer;
        drawer.groupName = group.name;
        drawer.isOpen = WasGroupOpen(inst, group.name);

        auto category = MakeIconButton(LoadIcon(group.icon, fallback), group.name,
                                       catGlyphSize, true, drawer.categoryBadge);
        drawer.category = category;
        drawer.categoryEvents.element = category;
        drawer.categoryEvents.pressed = category.PointerPressed(
            [instPtr, groupIndex, category](auto const&,
                                            PointerRoutedEventArgs const& args) {
                if (g_unloading || !instPtr->root) return;
                try {
                    auto ptObj = args.GetCurrentPoint(instPtr->root);
                    if (!ptObj.Properties().IsLeftButtonPressed()) return;
                    args.Handled(true);
                    instPtr->pointerDown = true;
                    instPtr->dragMoved = false;
                    instPtr->dragKind = DragKind::Folder;
                    instPtr->dragAction = DragAction::None;
                    instPtr->dragSrcGroup = static_cast<int>(groupIndex);
                    instPtr->dragSrcShortcut = -1;
                    instPtr->dragDstGroup = static_cast<int>(groupIndex);
                    instPtr->dragDstSlot = -1;
                    instPtr->pressPoint = ptObj.Position();
                    instPtr->dragCapturedEl = category;
                    instPtr->dragPointerCaptured = category.CapturePointer(args.Pointer());
                    SnapshotDragGeometry(*instPtr);
                } catch (...) {
                }
            });
        drawer.categoryEvents.moved = category.PointerMoved(
            [instPtr](auto const&, PointerRoutedEventArgs const& args) {
                if (g_unloading || !instPtr->root || !instPtr->pointerDown ||
                    instPtr->dragKind != DragKind::Folder) {
                    return;
                }
                try {
                    Point pt = args.GetCurrentPoint(instPtr->root).Position();
                    if (!instPtr->dragMoved &&
                        (std::abs(pt.X - instPtr->pressPoint.X) > 6.0 ||
                         std::abs(pt.Y - instPtr->pressPoint.Y) > 6.0)) {
                        instPtr->dragMoved = true;
                        HideFlyout();
                    }
                    if (instPtr->dragMoved) {
                        args.Handled(true);
                        UpdateDrag(*instPtr, pt);
                    }
                } catch (...) {
                }
            });
        drawer.categoryEvents.released = category.PointerReleased(
            [instPtr, groupIndex](auto const&, PointerRoutedEventArgs const& args) {
                if (g_unloading || !instPtr->root || !instPtr->pointerDown ||
                    instPtr->dragKind != DragKind::Folder) {
                    return;
                }
                try {
                    args.Handled(true);
                    Point pt = args.GetCurrentPoint(instPtr->root).Position();
                    if (!instPtr->dragMoved) {
                        ResetDragState(*instPtr);
                        ToggleGroup(*instPtr, groupIndex);
                    } else {
                        FinishDrag(*instPtr, pt);
                    }
                } catch (...) {
                    CancelDrag(*instPtr);
                }
            });
        drawer.categoryEvents.captureLost = category.PointerCaptureLost(
            [instPtr](auto const&, PointerRoutedEventArgs const&) {
                if (instPtr->pointerDown && instPtr->dragKind == DragKind::Folder) {
                    CancelDrag(*instPtr);
                    SyncTaskbar(*instPtr);
                }
            });
        drawer.categoryEvents.canceled = category.PointerCanceled(
            [instPtr](auto const&, PointerRoutedEventArgs const&) {
                if (instPtr->pointerDown && instPtr->dragKind == DragKind::Folder) {
                    CancelDrag(*instPtr);
                    SyncTaskbar(*instPtr);
                }
            });
        drawer.categoryEvents.entered = category.PointerEntered(
            [instPtr, groupIndex](auto const&, PointerRoutedEventArgs const&) {
                if (g_unloading || groupIndex >= instPtr->drawers.size()) return;
                instPtr->drawers[groupIndex].categoryHovered = true;
                UpdateCategoryHighlights(*instPtr);
            });
        drawer.categoryEvents.exited = category.PointerExited(
            [instPtr, groupIndex](auto const&, PointerRoutedEventArgs const&) {
                if (g_unloading || groupIndex >= instPtr->drawers.size()) return;
                instPtr->drawers[groupIndex].categoryHovered = false;
                UpdateCategoryHighlights(*instPtr);
            });

        StackPanel items;
        items.Orientation(Orientation::Horizontal);
        items.VerticalAlignment(VerticalAlignment::Center);

        drawer.shortcuts.reserve(group.shortcuts.size());
        for (size_t shortcutIndex = 0; shortcutIndex < group.shortcuts.size();
             shortcutIndex++) {
            auto const& shortcut = group.shortcuts[shortcutIndex];
            ShortcutUi sui;
            auto iconSrc = LoadIcon(L"", shortcut.path, shortcut.label);
            auto button = MakeIconButton(iconSrc, shortcut.label,
                                         shortcutGlyphSize, true, sui.badge);
            ShortcutItem itemCopy = shortcut;
            sui.button = button;
            sui.icon = iconSrc;
            sui.events.element = button;
            sui.events.rightTapped = button.RightTapped(
                [instPtr, groupIndex, shortcutIndex, itemCopy, button](
                    auto const&, RightTappedRoutedEventArgs const& args) {
                    if (g_unloading || !instPtr->root) return;
                    args.Handled(true);
                    ShowShortcutContextMenu(*instPtr, button,
                                            static_cast<int>(groupIndex),
                                            static_cast<int>(shortcutIndex),
                                            itemCopy);
                });
            sui.events.pressed = button.PointerPressed(
                [instPtr, groupIndex, shortcutIndex, itemCopy, button](
                    auto const&, PointerRoutedEventArgs const& args) {
                    if (g_unloading || !instPtr->root) return;
                    try {
                        auto ptObj = args.GetCurrentPoint(instPtr->root);
                        auto props = ptObj.Properties();
                        if (props.IsRightButtonPressed()) {
                            args.Handled(true);
                            return;
                        }
                        if (props.IsMiddleButtonPressed()) {
                            args.Handled(true);
                            HideFlyout();
                            HideContextMenu();
                            LaunchShortcut(itemCopy.path, itemCopy.label);
                            return;
                        }
                        if (props.IsLeftButtonPressed()) {
                            args.Handled(true);
                            instPtr->pointerDown = true;
                            instPtr->dragMoved = false;
                            instPtr->dragKind = DragKind::Shortcut;
                            instPtr->dragAction = DragAction::None;
                            instPtr->dragSrcGroup = static_cast<int>(groupIndex);
                            instPtr->dragSrcShortcut = static_cast<int>(shortcutIndex);
                            instPtr->dragDstGroup = static_cast<int>(groupIndex);
                            instPtr->dragDstSlot = static_cast<int>(shortcutIndex);
                            instPtr->pressPoint = ptObj.Position();
                            instPtr->dragCapturedEl = button;
                            instPtr->dragPointerCaptured =
                                button.CapturePointer(args.Pointer());
                            SnapshotDragGeometry(*instPtr);
                        }
                    } catch (...) {
                    }
                });
            sui.events.moved = button.PointerMoved(
                [instPtr](auto const&, PointerRoutedEventArgs const& args) {
                    if (g_unloading || !instPtr->root || !instPtr->pointerDown ||
                        instPtr->dragKind != DragKind::Shortcut) {
                        return;
                    }
                    try {
                        Point pt = args.GetCurrentPoint(instPtr->root).Position();
                        if (!instPtr->dragMoved &&
                            (std::abs(pt.X - instPtr->pressPoint.X) > 6.0 ||
                             std::abs(pt.Y - instPtr->pressPoint.Y) > 6.0)) {
                            instPtr->dragMoved = true;
                            HideFlyout();
                        }
                        if (instPtr->dragMoved) {
                            args.Handled(true);
                            UpdateDrag(*instPtr, pt);
                        }
                    } catch (...) {
                    }
                });
            sui.events.released = button.PointerReleased(
                [instPtr, groupIndex, shortcutIndex, itemCopy](
                    auto const&, PointerRoutedEventArgs const& args) {
                    if (g_unloading || !instPtr->root || !instPtr->pointerDown ||
                        instPtr->dragKind != DragKind::Shortcut) {
                        return;
                    }
                    try {
                        args.Handled(true);
                        Point pt = args.GetCurrentPoint(instPtr->root).Position();
                        if (!instPtr->dragMoved) {
                            ResetDragState(*instPtr);
                            if (groupIndex < instPtr->drawers.size() &&
                                shortcutIndex <
                                    instPtr->drawers[groupIndex].shortcuts.size()) {
                                auto btn =
                                    instPtr->drawers[groupIndex].shortcuts[shortcutIndex].button;
                                ActivateShortcutItem(*instPtr, btn, itemCopy);
                            }
                        } else {
                            FinishDrag(*instPtr, pt);
                        }
                    } catch (...) {
                        CancelDrag(*instPtr);
                    }
                });
            sui.events.captureLost = button.PointerCaptureLost(
                [instPtr](auto const&, PointerRoutedEventArgs const&) {
                    if (instPtr->pointerDown && instPtr->dragKind == DragKind::Shortcut) {
                        CancelDrag(*instPtr);
                        SyncTaskbar(*instPtr);
                    }
                });
            sui.events.canceled = button.PointerCanceled(
                [instPtr](auto const&, PointerRoutedEventArgs const&) {
                    if (instPtr->pointerDown && instPtr->dragKind == DragKind::Shortcut) {
                        CancelDrag(*instPtr);
                        SyncTaskbar(*instPtr);
                    }
                });
            sui.events.entered = button.PointerEntered(
                [instPtr, groupIndex, shortcutIndex](auto const&,
                                                     PointerRoutedEventArgs const&) {
                    if (g_unloading || groupIndex >= instPtr->drawers.size() ||
                        shortcutIndex >= instPtr->drawers[groupIndex].shortcuts.size()) {
                        return;
                    }
                    auto& s = instPtr->drawers[groupIndex].shortcuts[shortcutIndex];
                    s.hovered = true;
                    UpdateShortcutHighlight(s);
                });
            sui.events.exited = button.PointerExited(
                [instPtr, groupIndex, shortcutIndex](auto const&,
                                                     PointerRoutedEventArgs const&) {
                    if (g_unloading || groupIndex >= instPtr->drawers.size() ||
                        shortcutIndex >= instPtr->drawers[groupIndex].shortcuts.size()) {
                        return;
                    }
                    auto& s = instPtr->drawers[groupIndex].shortcuts[shortcutIndex];
                    s.hovered = false;
                    UpdateShortcutHighlight(s);
                });
            drawer.shortcuts.push_back(std::move(sui));
            items.Children().Append(button);
        }

        Border clip;
        clip.Width(0);
        clip.Height(ButtonHeightPx());
        clip.Visibility(Visibility::Collapsed);
        clip.Child(items);
        clip.HorizontalAlignment(HorizontalAlignment::Left);
        clip.VerticalAlignment(VerticalAlignment::Center);

        StackPanel groupPanel;
        groupPanel.Orientation(Orientation::Horizontal);
        groupPanel.VerticalAlignment(VerticalAlignment::Center);
        groupPanel.Children().Append(category);
        groupPanel.Children().Append(clip);

        Border chrome;
        chrome.CornerRadius({8, 8, 8, 8});
        chrome.BorderThickness({1, 1, 1, 1});
        chrome.Padding({1, 1, 1, 1});
        chrome.Margin({1, 0, 1, 0});
        chrome.Background(SolidColorBrush(Windows::UI::Colors::Transparent()));
        chrome.BorderBrush(SolidColorBrush(Windows::UI::Colors::Transparent()));
        chrome.Child(groupPanel);
        host.Children().Append(chrome);

        drawer.chrome = chrome;
        drawer.clip = clip;
        drawer.items = items;
        inst.drawers.push_back(std::move(drawer));
    }

    Border ungroupBar;
    ungroupBar.Name(kUngroupBarName);
    ungroupBar.Width(3);
    ungroupBar.Height(28);
    ungroupBar.CornerRadius({1.5, 1.5, 1.5, 1.5});
    ungroupBar.Background(SolidColorBrush(Windows::UI::Color{255, 96, 205, 255}));
    ungroupBar.HorizontalAlignment(HorizontalAlignment::Left);
    ungroupBar.VerticalAlignment(VerticalAlignment::Center);
    ungroupBar.Visibility(Visibility::Collapsed);
    ungroupBar.IsHitTestVisible(false);
    Canvas::SetZIndex(ungroupBar, 40);

    Border dragGhost;
    dragGhost.Name(kDragGhostName);
    dragGhost.Width(ButtonWidthPx());
    dragGhost.Height(ButtonHeightPx());
    dragGhost.CornerRadius({6, 6, 6, 6});
    dragGhost.BorderThickness({1.5, 1.5, 1.5, 1.5});
    dragGhost.BorderBrush(SolidColorBrush(Windows::UI::Color{210, 96, 205, 255}));
    dragGhost.Background(SolidColorBrush(Windows::UI::Color{180, 32, 34, 40}));
    dragGhost.HorizontalAlignment(HorizontalAlignment::Left);
    dragGhost.VerticalAlignment(VerticalAlignment::Center);
    dragGhost.Visibility(Visibility::Collapsed);
    dragGhost.IsHitTestVisible(false);
    Canvas::SetZIndex(dragGhost, 120);

    Image dragGhostImg;
    dragGhostImg.Width(shortcutGlyphSize);
    dragGhostImg.Height(shortcutGlyphSize);
    dragGhostImg.HorizontalAlignment(HorizontalAlignment::Center);
    dragGhostImg.VerticalAlignment(VerticalAlignment::Center);
    dragGhostImg.Stretch(Stretch::Uniform);
    dragGhost.Child(dragGhostImg);

    root.Children().Append(host);
    root.Children().Append(ungroupBar);
    root.Children().Append(dragGhost);
    inst.root = root;
    inst.host = host;
    inst.ungroupIndicator = ungroupBar;
    inst.dragGhost = dragGhost;
    inst.dragGhostImage = dragGhostImg;

    ApplyDrawerTargets(inst, true);

    inst.pressHandler = box_value(PointerEventHandler(
        [instPtr](IInspectable const&, PointerRoutedEventArgs const& args) {
            if (g_unloading || !instPtr->root) return;
            if (instPtr->dragKind != DragKind::None) return;
            try {
                auto ptObj = args.GetCurrentPoint(instPtr->root);
                if (!ptObj.Properties().IsLeftButtonPressed()) return;
                Point point = ptObj.Position();
                std::wstring label;
                std::wstring autoId;
                if (FindExternalButtonAtPoint(*instPtr, point, label, autoId)) {
                    instPtr->pointerDown = true;
                    instPtr->dragMoved = false;
                    instPtr->dragKind = DragKind::ExternalTaskButton;
                    instPtr->dragAction = DragAction::None;
                    instPtr->dragDstGroup = -1;
                    instPtr->dragDstSlot = -1;
                    instPtr->pressPoint = point;
                    instPtr->dragName = label;
                    instPtr->dragAutoId = autoId;
                    SnapshotDragGeometry(*instPtr);
                    StartExternalDragPoll(*instPtr);
                }
            } catch (...) {
            }
        }));
    inst.moveHandler = box_value(PointerEventHandler(
        [instPtr](IInspectable const&, PointerRoutedEventArgs const& args) {
            if (!instPtr->pointerDown || !instPtr->root ||
                instPtr->dragKind != DragKind::ExternalTaskButton) {
                return;
            }
            try {
                Point point = args.GetCurrentPoint(instPtr->root).Position();
                if (!instPtr->dragMoved &&
                    (std::abs(point.X - instPtr->pressPoint.X) > 6.0 ||
                     std::abs(point.Y - instPtr->pressPoint.Y) > 6.0)) {
                    instPtr->dragMoved = true;
                }
                if (instPtr->dragMoved) {
                    UpdateDrag(*instPtr, point);
                }
            } catch (...) {
            }
        }));
    inst.releaseHandler = box_value(PointerEventHandler(
        [instPtr](IInspectable const&, PointerRoutedEventArgs const& args) {
            if (g_unloading || !instPtr->root) {
                ResetDragState(*instPtr);
                return;
            }
            if (!instPtr->pointerDown ||
                instPtr->dragKind != DragKind::ExternalTaskButton) {
                return;
            }
            try {
                Point point = args.GetCurrentPoint(instPtr->root).Position();
                FinishDrag(*instPtr, point);
            } catch (...) {
                CancelDrag(*instPtr);
            }
        }));

    root.AddHandler(UIElement::PointerPressedEvent(), inst.pressHandler, true);
    root.AddHandler(UIElement::PointerMovedEvent(), inst.moveHandler, true);
    root.AddHandler(UIElement::PointerReleasedEvent(), inst.releaseHandler, true);
    inst.handlersAttached = true;

    SyncTaskbar(inst);

    inst.syncTimer = DispatcherTimer();
    inst.syncTimer.Interval(std::chrono::milliseconds(300));
    inst.syncTickToken = inst.syncTimer.Tick(
        [instPtr](auto const&, auto const&) { SyncTaskbar(*instPtr); });
    inst.syncTimer.Start();

    Wh_Log(L"Shortcut drawers injected on %s taskbar (%p): %u groups",
           inst.isSecondary ? L"secondary" : L"primary", inst.hwnd,
           static_cast<unsigned>(g_settings.groups.size()));
    return true;
}

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void* sharedPtr);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void* sharedPtr);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original = nullptr;
using TaskbarHost_FrameHeight_t = int(WINAPI*)(void* pThis);
TaskbarHost_FrameHeight_t TaskbarHost_FrameHeight_Original = nullptr;
using RefCountBase_Decref_t = void(WINAPI*)(void* pThis);
RefCountBase_Decref_t RefCountBase_Decref_Original = nullptr;
void* CTaskBand_ITaskListWndSite_vftable = nullptr;
void* CSecondaryTaskBand_ITaskListWndSite_vftable = nullptr;

XamlRoot GetTaskbarXamlRoot(HWND taskbarWindow, bool isSecondary) {
    if (!taskbarWindow || !TaskbarHost_FrameHeight_Original ||
        !RefCountBase_Decref_Original) {
        return nullptr;
    }
    auto getHost = isSecondary ? CSecondaryTaskBand_GetTaskbarHost_Original
                               : CTaskBand_GetTaskbarHost_Original;
    void* expectedVftable = isSecondary ? CSecondaryTaskBand_ITaskListWndSite_vftable
                                        : CTaskBand_ITaskListWndSite_vftable;
    if (!getHost || !expectedVftable) return nullptr;

    HWND taskBandWindow =
        isSecondary ? FindWindowExW(taskbarWindow, nullptr, L"WorkerW", nullptr)
                    : reinterpret_cast<HWND>(GetPropW(taskbarWindow, L"TaskbandHWND"));
    if (!taskBandWindow) return nullptr;

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(taskBandWindow, 0));
    if (!taskBand) return nullptr;

    void* site = taskBand;
    for (int i = 0;; i++) {
        if (*reinterpret_cast<void**>(site) == expectedVftable) break;
        if (i == 20) return nullptr;
        site = reinterpret_cast<void**>(site) + 1;
    }

    void* sharedPtr[2]{};
    getHost(site, sharedPtr);
    struct Guard {
        void* reference;
        ~Guard() { if (reference) RefCountBase_Decref_Original(reference); }
    } guard{sharedPtr[1]};
    if (!sharedPtr[0] || !sharedPtr[1]) return nullptr;

    size_t elementOffset = 0;
#if defined(_M_X64)
    {
        const BYTE* code = reinterpret_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
        if (code[0] == 0x48 && code[1] == 0x83 && code[2] == 0xEC && code[4] == 0x48 &&
            code[5] == 0x83 && code[6] == 0xC1 && code[7] <= 0x7F) {
            elementOffset = code[7];
        } else {
            return nullptr;
        }
    }
#elif defined(_M_ARM64)
    {
        const DWORD* p = reinterpret_cast<const DWORD*>(TaskbarHost_FrameHeight_Original);
        if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            elementOffset = (p[3] >> 12) & 0xFF;
        } else {
            return nullptr;
        }
    }
#else
#error "Unsupported architecture"
#endif

    auto* elementUnknown =
        *reinterpret_cast<::IUnknown**>(static_cast<BYTE*>(sharedPtr[0]) + elementOffset);
    if (!elementUnknown) return nullptr;
    FrameworkElement taskbarElement = nullptr;
    elementUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                   winrt::put_abi(taskbarElement));
    return taskbarElement ? taskbarElement.XamlRoot() : nullptr;
}

Grid FindRootGrid(HWND taskbarWindow, bool isSecondary) {
    XamlRoot xamlRoot = GetTaskbarXamlRoot(taskbarWindow, isSecondary);
    if (!xamlRoot) return nullptr;
    auto content = xamlRoot.Content().try_as<FrameworkElement>();
    if (!content) return nullptr;
    FrameworkElement frame =
        winrt::get_class_name(content) == L"Taskbar.TaskbarFrame"
            ? content
            : FindChildRecursive(content, [](FrameworkElement const& child) {
                  return winrt::get_class_name(child) == L"Taskbar.TaskbarFrame";
              });
    if (!frame) return nullptr;
    return FindDirectChildByName(frame, L"RootGrid").try_as<Grid>();
}

struct WindowThreadCall {
    void (*callback)(void*);
    void* context;
    bool invoked = false;
};

LRESULT CALLBACK WindowThreadHook(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        auto* data = reinterpret_cast<const CWPSTRUCT*>(lParam);
        static const UINT registered =
            RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
        if (data->message == registered && data->lParam) {
            auto* call = reinterpret_cast<WindowThreadCall*>(data->lParam);
            call->callback(call->context);
            call->invoked = true;
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

bool RunOnWindowThread(HWND window, void (*callback)(void*), void* context) {
    static const UINT message =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    DWORD threadId = GetWindowThreadProcessId(window, nullptr);
    if (!threadId) return false;
    if (threadId == GetCurrentThreadId()) {
        callback(context);
        return true;
    }
    WindowThreadCall call{callback, context};
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, WindowThreadHook, nullptr, threadId);
    if (!hook) return false;
    SendMessageW(window, message, 0, reinterpret_cast<LPARAM>(&call));
    UnhookWindowsHookEx(hook);
    return call.invoked;
}

struct TaskbarTarget {
    HWND hwnd;
    bool isSecondary;
};

std::vector<TaskbarTarget> EnumerateTaskbars() {
    std::vector<TaskbarTarget> targets;
    DWORD selfPid = GetCurrentProcessId();
    struct Ctx {
        DWORD pid;
        std::vector<TaskbarTarget>* targets;
    } ctx{selfPid, &targets};
    EnumWindows(
        [](HWND hwnd, LPARAM lParam) -> BOOL {
            auto* c = reinterpret_cast<Ctx*>(lParam);
            DWORD pid = 0;
            GetWindowThreadProcessId(hwnd, &pid);
            if (pid != c->pid) return TRUE;
            wchar_t cls[64]{};
            if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return TRUE;
            if (_wcsicmp(cls, L"Shell_TrayWnd") == 0) {
                c->targets->push_back({hwnd, false});
            } else if (_wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
                c->targets->push_back({hwnd, true});
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));
    return targets;
}

TaskbarDrawerInstance* FindOrCreateInstance(HWND hwnd, bool isSecondary) {
    if (!g_instances) g_instances.emplace();
    for (auto& inst : *g_instances) {
        if (inst->hwnd == hwnd) return inst.get();
    }
    auto created = std::make_unique<TaskbarDrawerInstance>();
    created->hwnd = hwnd;
    created->isSecondary = isSecondary;
    auto* ptr = created.get();
    g_instances->push_back(std::move(created));
    return ptr;
}

void ApplyTargetsOnUiThread(void* ctx) {
    if (g_unloading) return;
    bool reloadSettings = ctx != nullptr;
    if (reloadSettings) {
        LoadSettings();
    }
    auto targets = EnumerateTaskbars();

    // Clean up and erase stale instances for disconnected/destroyed taskbars.
    if (g_instances) {
        for (auto it = g_instances->begin(); it != g_instances->end();) {
            bool alive = false;
            for (auto const& t : targets) {
                if (t.hwnd == (*it)->hwnd) {
                    alive = true;
                    break;
                }
            }
            if (!alive) {
                try {
                    RemoveUi(**it);
                } catch (...) {
                }
                it = g_instances->erase(it);
            } else {
                ++it;
            }
        }
    }

    for (auto const& target : targets) {
        if (!target.hwnd || !IsWindow(target.hwnd) || g_unloading) continue;
        try {
            if (auto root = FindRootGrid(target.hwnd, target.isSecondary)) {
                auto* inst = FindOrCreateInstance(target.hwnd, target.isSecondary);
                BuildUi(*inst, root);
            } else {
                Wh_Log(L"%s taskbar RootGrid not ready (%p)",
                       target.isSecondary ? L"Secondary" : L"Primary", target.hwnd);
            }
        } catch (...) {
            Wh_Log(L"Shortcut drawer injection failed: %08X",
                   static_cast<unsigned>(winrt::to_hresult()));
        }
    }
}

void ApplyToAllTaskbars() {
    auto targets = EnumerateTaskbars();
    if (!targets.empty()) {
        RunOnWindowThread(targets.front().hwnd, ApplyTargetsOnUiThread, nullptr);
    }
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) return false;
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &CSecondaryTaskBand_ITaskListWndSite_vftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &CTaskBand_GetTaskbarHost_Original},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
         &CSecondaryTaskBand_GetTaskbarHost_Original},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
         &TaskbarHost_FrameHeight_Original},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
         &RefCountBase_Decref_Original},
    };
    return WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                      std::size(taskbarDllHooks));
}

using TaskbarFrame_Constructor_t = void*(WINAPI*)(void* pThis);
TaskbarFrame_Constructor_t TaskbarFrame_Constructor_Original = nullptr;

void* WINAPI TaskbarFrame_Constructor_Hook(void* pThis) {
    void* result = TaskbarFrame_Constructor_Original(pThis);
    if (g_unloading) return result;
    try {
        FrameworkElement frame = nullptr;
        reinterpret_cast<::IUnknown**>(pThis)[1]->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(frame));
        if (frame) {
            auto token = frame.Loaded([](IInspectable const&, RoutedEventArgs const&) {
                if (!g_unloading) ApplyToAllTaskbars();
            });
            g_frameLoadedSubs.push_back({winrt::make_weak(frame), token});
        }
    } catch (...) {
    }
    return result;
}

bool HookTaskbarView(HMODULE module) {
    if (!module || g_taskbarViewHookAttempted.exchange(true)) {
        return TaskbarFrame_Constructor_Original != nullptr;
    }
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {{
        {LR"(public: __cdecl winrt::Taskbar::implementation::TaskbarFrame::TaskbarFrame(void))"},
        &TaskbarFrame_Constructor_Original,
        TaskbarFrame_Constructor_Hook,
    }};
    if (!WindhawkUtils::HookSymbols(module, taskbarViewHooks,
                                    std::size(taskbarViewHooks))) {
        Wh_Log(L"Taskbar.View symbol hook failed");
        return false;
    }
    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR fileName, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(fileName, file, flags);
    if (module && !g_taskbarViewHookAttempted) {
        HMODULE view = GetModuleHandleW(L"Taskbar.View.dll");
        if (!view) view = GetModuleHandleW(L"ExplorerExtensions.dll");
        if (view && view == module && HookTaskbarView(view)) {
            Wh_ApplyHookOperations();
        }
    }
    return module;
}

}  // namespace

BOOL Wh_ModInit() {
    g_unloading = false;
    LoadSettings();
    if (!HookTaskbarDllSymbols()) {
        Wh_Log(L"taskbar.dll symbols unavailable");
        return FALSE;
    }
    HMODULE view = GetModuleHandleW(L"Taskbar.View.dll");
    if (!view) view = GetModuleHandleW(L"ExplorerExtensions.dll");
    if (view) {
        if (!HookTaskbarView(view)) return FALSE;
    } else {
        HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        auto loadLibraryEx =
            kernelBase ? reinterpret_cast<LoadLibraryExW_t>(
                             GetProcAddress(kernelBase, "LoadLibraryExW"))
                       : nullptr;
        if (!loadLibraryEx ||
            !WindhawkUtils::SetFunctionHook(loadLibraryEx, LoadLibraryExW_Hook,
                                            &LoadLibraryExW_Original)) {
            return FALSE;
        }
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_taskbarViewHookAttempted) {
        HMODULE view = GetModuleHandleW(L"Taskbar.View.dll");
        if (!view) view = GetModuleHandleW(L"ExplorerExtensions.dll");
        if (view && HookTaskbarView(view)) Wh_ApplyHookOperations();
    }
    ApplyToAllTaskbars();
}

void Wh_ModSettingsChanged() {
    auto targets = EnumerateTaskbars();
    if (!targets.empty()) {
        RunOnWindowThread(targets.front().hwnd, ApplyTargetsOnUiThread,
                          reinterpret_cast<void*>(1));
    } else {
        LoadSettings();
    }
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
}

void Wh_ModUninit() {
    auto targets = EnumerateTaskbars();
    if (!targets.empty()) {
        RunOnWindowThread(targets.front().hwnd, UninitAllOnUiThread, nullptr);
    }
}
