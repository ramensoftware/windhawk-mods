// ==WindhawkMod==
// @id              desktop-column-anchor
// @name            Desktop Column Anchor
// @name:zh-CN      桌面列锚
// @description     Anchors newly created desktop files from external apps to a customizable column with overflow direction control, while leaving desktop right-click "New" and drag-and-drop placements untouched.
// @description:zh-CN 当其他软件向桌面新增文件时，自动将其锚定到自定义列位置（支持正向/反向列计数与列满扩展方向），同时保留桌面右键“新建”和拖拽到桌面的原始落点。
// @version         1.3.1
// @github          https://github.com/chaochenzhudian
// @author          chaochenzhudian
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -lshell32 -lshlwapi -luuid -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Column Anchor（桌面列锚）

Anchor newly added desktop files (saved, downloaded, created by external
software, pasted from other folders via Ctrl+V or right-click **Paste**, or
created via right-click **Compress**) to a specific desktop column, without
interfering with items created via the desktop right-click **New** menu or
files dragged and dropped onto the desktop.

当外部软件向桌面保存、下载、创建新文件，或通过 `Ctrl+V` / 右键 **粘贴**
将其他文件夹中的文件复制/剪切到桌面（以及右键压缩生成压缩包）时，自动将其锚定到指定的桌面列，同时不干扰桌面右键
**新建** 菜单创建的项目以及直接拖拽到桌面的文件。

## Prerequisites / 使用前提

- Right-click the desktop and uncheck **View > Auto arrange icons** so custom
  icon positions can take effect. While Auto Arrange is enabled, this mod skips
  relocating icons.

  请先在桌面右键菜单中取消勾选 **查看 > 自动排列图标**，否则自定义列定位不会生效（检测到“自动排列图标”开启时，本 Mod 会自动跳过锚定）。
- On multi-monitor setups, anchoring targets the **primary monitor's** desktop
  work area (e.g. `-1` is the rightmost column of the primary monitor).

  在多显示器环境下，列锚定默认作用于**主显示器**工作区（例如 `-1` 表示主显示器最右侧第 1 列）。

## Features / 功能特性

- **Customizable target column / 自定义目标列位置**：
  - Positive values count from left to right (`1` = leftmost column, `3` = 3rd
    column from the left).

    正数表示从左向右第 N 列（`1` = 最左第 1 列，`3` = 从左数第 3 列）。
  - Negative values count from right to left (`-1` = rightmost column, `-3` =
    3rd column from the right).

    负数表示从右向左第 N 列（`-1` = 最右第 1 列，`-3` = 从右数第 3 列）。
- **Column capacity & overflow direction / 列容量与相邻列扩展方向**：
  - Configure maximum icons per column (`0` = automatically fit desktop rows).

    可自定义每列最多容纳的图标数量（`0` = 自动适配当前桌面单列最大行数）。
  - Configure overflow direction when the target column is full (search
    rightward or leftward).

    可自定义目标列已满时向相邻列寻找空位的方向（向右或向左寻找可用列）。
  - Edge column rule: when targeting the leftmost column, overflow defaults to
    rightward; when targeting the rightmost column, overflow defaults to
    leftward. If the primary direction reaches the screen edge without free
    slots, the mod falls back to the opposite direction.

    边缘列规则：当目标列为从左数第 1 列时默认向右寻找；当目标列为从右数第 1 列时默认向左寻找。若首选方向直到屏幕边缘都已满，将自动回退向反方向寻找。
- **Smart source filtering / 精准区分来源**：
  - Leaves desktop right-click **New** items and files dragged/dropped onto the
    desktop at their native positions, while anchoring files pasted onto the
    desktop (copy/cut + paste) and archives created via right-click **Compress**.

    桌面右键 **新建** 的项目及直接拖拽到桌面的文件均保留在原落点；从其他文件夹复制或剪切并粘贴到桌面的文件以及右键压缩生成的压缩包会自动锚定到目标列。
  - Anchors visible download/Save-As staging files (`.crdownload`, `.part`,
    etc.) directly in the target column on first appearance so they do not
    appear in the default column first and jump later, while optionally
    ignoring Office/WPS editor lock and tilde scratch files (`~$*`, `.~*`,
    `~*.tmp`, `~*.temp`).

    可见的下载/另存阶段文件（`.crdownload`、`.part` 等）在首次出现时即直接锚定到目标列，避免先出现在默认位置再跳动；同时支持忽略 Office/WPS 等编辑器的锁文件与波浪号临时保存文件（`~$*`、`.~*`、`~*.tmp`、`~*.temp`）。

## Relation to Desktop Icon Arrangement / 与 Desktop Icon Arrangement 的区别

[Desktop Icon Arrangement](https://windhawk.net/mods/desktop-icon-arrangement)
is an out-of-process tool mod (`@include windhawk.exe`) that never injects into
`explorer.exe`. It polls the desktop after changes and corrects icon positions
afterward, including moving dropped files to the target column. If you prefer a
lightweight, zero-Explorer-injection tool mod and don't mind brief post-paint
repositioning or having dropped files relocated, use **Desktop Icon
Arrangement**.

**Desktop Column Anchor** uses a fundamentally different in-process architecture
(`@include explorer.exe`) with COM/OLE hooks (`IDropTarget`, `DoDragDrop`,
`IFolderView`, `IShellView2`) and desktop view subclassing (`WM_PAINT` pre-paint
positioning). This enables two things an out-of-process tool mod cannot achieve
without injecting into Explorer: placing new items before their first paint
without visible jumping, and accurately intercepting drag-and-drop and desktop
right-click **New** operations to preserve their native positions. Because
Windhawk's injection target (`windhawk.exe` vs. `explorer.exe`) cannot be
toggled off by a runtime setting, merging the two would force Explorer injection
and hook complexity onto **Desktop Icon Arrangement** users, while staying
out-of-process would give up pre-paint placement and drop/context-menu
interception. This mod also supports right-to-left column indexing, per-column
capacity, overflow direction control, and anchoring download staging files
directly in the target column while ignoring editor lock files.

[Desktop Icon Arrangement](https://windhawk.net/mods/desktop-icon-arrangement)
是运行在独立进程（`@include windhawk.exe`）中的进程外工具型 Mod，完全不注入
`explorer.exe`，在桌面变化后通过轮询事后修正位置（拖放的文件也会被挪到目标列）。如果你更看重零
`explorer.exe` 注入的轻量与隔离性，且不介意图标先出现再跳动归位或拖放文件被移动，建议使用
**Desktop Icon Arrangement**。

本 Mod 采用截然不同的 `explorer.exe` 进程内架构（`@include explorer.exe`），结合
COM/OLE Hook（`IDropTarget`、`DoDragDrop`、`IFolderView`、`IShellView2`）与桌面视图子类化（`WM_PAINT`
绘制前定位），实现了进程外工具无法在不注入 Explorer 的前提下做到的两项核心能力：首次绘制前无可见跳变定位，以及精准拦截并保留桌面右键“新建”和直接拖拽的原生落点。由于
Windhawk 的进程注入目标无法通过运行期开关关闭，将两者合并会让 **Desktop Icon Arrangement**
用户失去“零注入 `explorer.exe`”的架构优势，而改回进程外轮询则会失去绘制前零跳变与拖拽/右键拦截能力。此外本 Mod
还支持从右向左列计数、单列容量、溢出方向控制，以及下载阶段文件直接入列与忽略编辑器锁文件。
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- anchorColumn: -1
  $name: Anchor column
  $name:zh-CN: 目标列位置
  $description: >-
    Positive numbers count from left to right (e.g. 1 = leftmost column, 3 =
    3rd column from left). Negative numbers count from right to left (e.g. -1 =
    rightmost column, -3 = 3rd column from right). 0 is treated as 1.
  $description:zh-CN: >-
    正数表示从左向右第 N 列（例如 1 为最左第 1 列，3 为从左数第 3 列）；
    负数表示从右向左第 N 列（例如 -1 为最右第 1 列，-3 为从右数第 3 列）。
    填 0 时按 1 处理。
- overflowDirection: "-1"
  $name: Overflow direction when column is full
  $name:zh-CN: 目标列已满时的相邻列扩展方向
  $description: >-
    Direction to search for the next available column when the target column is
    full. Note: when targeting the leftmost column, it defaults to rightward;
    when targeting the rightmost column, it defaults to leftward.
  $description:zh-CN: >-
    当设定的目标列已满时，向相邻列寻找可用空位的方向。
    注意：当目标列为从左数第 1 列时默认向右寻找；当目标列为从右数第 1 列时默认向左寻找。
    若首选方向直到屏幕边缘都已满，将自动回退向反方向寻找。
  $options:
  - "1": Rightward
  - "-1": Leftward
  $options:zh-CN:
  - "1": 向右寻找可用列
  - "-1": 向左寻找可用列
- columnCapacity: 0
  $name: Column capacity (0 = auto)
  $name:zh-CN: 单列容量（0 表示自动）
  $description: >-
    Maximum number of icons allowed in each column before overflowing to an
    adjacent column. Set to 0 to automatically use the full row count of the
    current desktop grid.
  $description:zh-CN: >-
    每列最多容纳的图标数量，超过后向相邻列继续新增。
    设为 0 表示自动适配当前桌面网格单列最大行数；设为正整数时不超过桌面实际最大行数。
- anchorDelayMs: 350
  $name: Context menu disambiguation delay (ms)
  $name:zh-CN: 右键菜单消歧延迟（毫秒）
  $description: >-
    Delay in milliseconds applied only right after closing the desktop
    right-click menu, to avoid racing with right-click "New" inline rename.
    External app file creations are anchored immediately before the first paint
    without waiting for this delay. Range: 100-3000.
  $description:zh-CN: >-
    仅在桌面右键菜单刚关闭后的短暂窗口内生效的消歧等待时间（范围 100-3000，默认 350），
    用于避免与桌面右键“新建”进入重命名状态竞争；其他软件新增文件会在首次绘制前直接同步锚定，
    不受此延迟阻塞。
- ignoreEditorLockFiles: true
  $name: Ignore editor lock & scratch files
  $name:zh-CN: 忽略编辑器锁文件与波浪号临时文件
  $description: >-
    Skip anchoring editor lock and tilde scratch files (~$*, .~*, ~*.tmp,
    ~*.temp, e.g. from Office/WPS) while editing existing desktop documents.
    Visible download staging files (.crdownload, .part, etc.) are anchored
    directly in the target column on first appearance.
  $description:zh-CN: >-
    忽略编辑桌面已有文档时产生的编辑器锁文件与波浪号临时保存文件（如 ~$*、.~*、~*.tmp、~*.temp，常见于 Office/WPS）。
    可见的下载或另存阶段文件（.crdownload、.part 等）会直接锚定到目标列。
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <commctrl.h>
#include <exdisp.h>
#include <knownfolders.h>
#include <ole2.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>

#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <cwctype>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

extern "C" IMAGE_DOS_HEADER __ImageBase;

namespace {

HINSTANCE GetModInstance() {
    return reinterpret_cast<HINSTANCE>(&__ImageBase);
}

// ============================================================================
// Constants & Settings
// ============================================================================

constexpr PCWSTR kMsgWindowClassName = L"Windhawk_DesktopColumnAnchor_MsgWnd";

constexpr UINT_PTR kTimerSyncDesktop = 1;
constexpr UINT_PTR kTimerRetryInit = 2;
constexpr UINT_PTR kTimerPendingFlush = 3;
constexpr UINT_PTR kTimerGuardCheck = 4;
constexpr UINT_PTR kTimerReeditFallback = 5;
constexpr UINT_PTR kTimerReattachDesktop = 6;

constexpr ULONGLONG kDropExcludeTtlMs = 60000;
constexpr ULONGLONG kDropBurstWindowMs = 3000;
constexpr ULONGLONG kExplicitPosDropWindowMs = 5000;
constexpr ULONGLONG kExplicitPosBgMenuWindowMs = 15000;
constexpr ULONGLONG kShellExplicitExcludeTtlMs = 20000;
constexpr ULONGLONG kContextMenuWindowMs = 2500;
constexpr ULONGLONG kContextMenuOpenMaxMs = 60000;
constexpr ULONGLONG kLabelEditExcludeTtlMs = 20000;
constexpr ULONGLONG kPendingViewItemTtlMs = 5000;
constexpr ULONGLONG kRecentRemovedKnownTtlMs = 2000;
constexpr ULONGLONG kAnchoredGuardTtlMs = 4000;
constexpr ULONGLONG kViewRefreshWindowMs = 2000;
constexpr ULONGLONG kViewIncompleteDeferMaxMs = 1500;
constexpr UINT kPendingFlushIntervalMs = 250;
constexpr UINT kGuardCheckIntervalMs = 80;
constexpr UINT kViewRefreshRetryMs = 150;
constexpr ULONGLONG kActiveDragSessionTtlMs = 30000;
constexpr int kAnchoredGuardMaxReasserts = 10;
constexpr int kMaxReattachRetries = 60;

constexpr UINT WM_APP_SHCHANGE = WM_APP + 101;
constexpr UINT WM_APP_SETTINGS_CHANGED = WM_APP + 103;
constexpr UINT WM_APP_CLEANUP = WM_APP + 104;
constexpr UINT WM_APP_SYNC_NOW = WM_APP + 105;
constexpr UINT WM_APP_REEDIT_ITEM = WM_APP + 106;

// Verified COM vtable indices (0-based) against Windows SDK / MinGW headers:
// - IDropTarget (oleidl.h): QueryInterface(0), AddRef(1), Release(2),
//   DragEnter(3), DragOver(4), DragLeave(5), Drop(6)
constexpr size_t kVtblIdx_IDropTarget_DragEnter = 3;
constexpr size_t kVtblIdx_IDropTarget_DragOver = 4;
constexpr size_t kVtblIdx_IDropTarget_DragLeave = 5;
constexpr size_t kVtblIdx_IDropTarget_Drop = 6;
// - IShellView (shobjidl.h): IUnknown(0..2), IOleWindow(3..4),
//   TranslateAccelerator(5), EnableModeless(6), UIActivate(7), Refresh(8),
//   CreateViewWindow(9)..SaveViewState(13), SelectItem(14), GetItemObject(15)
constexpr size_t kVtblIdx_IShellView_Refresh = 8;
constexpr size_t kVtblIdx_IShellView_SelectItem = 14;
// - IShellView2 (shobjidl.h): IUnknown(0..2), IOleWindow(3..4),
//   IShellView(5..15), GetView(16), CreateViewWindow2(17), HandleRename(18),
//   SelectAndPositionItem(19)
constexpr size_t kVtblIdx_IShellView2_SelectAndPositionItem = 19;
// - IFolderView (shobjidl.h): IUnknown(0..2), GetCurrentViewMode(3)..
//   SelectItem(15), SelectAndPositionItems(16)
constexpr size_t kVtblIdx_IFolderView_SelectAndPositionItems = 16;

struct ModSettings {
    int anchorColumn = -1;
    int overflowDirection = -1;  // 1 = right, -1 = left
    int columnCapacity = 0;     // 0 = auto (gridRows)
    int anchorDelayMs = 350;
    bool ignoreTempFiles = true;
};

struct ExcludeEntry {
    ULONGLONG expireTick = 0;
    std::wstring reason;
};

struct DropStemEntry {
    std::wstring stemLower;
    std::wstring extLower;     // Lowercase extension incl. '.', or "" for folders/no-ext
    bool matchAnyExt = false;  // True only for EndLabelEdit when extensions are hidden
    ULONGLONG expireTick = 0;
};

enum class FsEventType {
    Added,
    Removed,
    Renamed,
};

struct FsEvent {
    FsEventType type = FsEventType::Added;
    std::wstring name1;  // Lowercase filename (or old name for Renamed)
    std::wstring name2;  // Lowercase new filename for Renamed
};

struct AnchoredGuard {
    std::wstring key;
    PITEMID_CHILD pidl = nullptr;  // Owned via ILCloneChild, freed via CoTaskMemFree
    POINT targetPos{};
    int tolX = 24;
    int tolY = 24;
    ULONGLONG expireTick = 0;
    int reassertCount = 0;
};

struct DesktopItemInfo {
    std::wstring key;         // Normalized lowercase filename (with extension)
    std::wstring displayName; // Raw display/parsing name for logging
    std::wstring fullPath;    // Full filesystem path (when isFileSystem is true)
    POINT pos{};
    bool hasPos = false;
    bool isFileSystem = true; // False for virtual shell items (This PC, Recycle Bin, etc.)
    bool isDirectory = false; // True for filesystem directories (not .zip archives)
    int viewIndex = -1;       // 0-based index in IFolderView2
    PITEMID_CHILD pidl = nullptr;  // Owned, freed via CoTaskMemFree
};

struct CachedPidlMeta {
    std::wstring key;
    std::wstring displayName;
    std::wstring fullPath;
    bool isFileSystem = true;
    bool isDirectory = false;
};

struct DesktopGridMetrics {
    RECT workArea{};
    int cellW = 0;
    int cellH = 0;
    int originX = 0;
    int originY = 0;
    int totalCols = 1;
    int gridRows = 1;
    bool valid = false;
};

// ============================================================================
// Minimal RAII Helpers (No ATL dependency)
// ============================================================================

template <typename T>
class ComPtr {
   public:
    ComPtr() = default;
    ~ComPtr() { Reset(); }

    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;

    ComPtr(ComPtr&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }

    ComPtr& operator=(ComPtr&& other) noexcept {
        if (this != &other) {
            Reset();
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    T* Get() const { return ptr_; }
    T* operator->() const { return ptr_; }
    explicit operator bool() const { return ptr_ != nullptr; }

    T** Put() {
        Reset();
        return &ptr_;
    }

    void** PutVoid() { return reinterpret_cast<void**>(Put()); }

    void Reset() {
        if (ptr_) {
            ptr_->Release();
            ptr_ = nullptr;
        }
    }

   private:
    T* ptr_ = nullptr;
};

template <typename T>
class CoTaskMemPtr {
   public:
    CoTaskMemPtr() = default;
    ~CoTaskMemPtr() { Reset(); }

    CoTaskMemPtr(const CoTaskMemPtr&) = delete;
    CoTaskMemPtr& operator=(const CoTaskMemPtr&) = delete;

    T* Get() const { return ptr_; }
    explicit operator bool() const { return ptr_ != nullptr; }

    T** Put() {
        Reset();
        return &ptr_;
    }

    void Reset() {
        if (ptr_) {
            CoTaskMemFree(ptr_);
            ptr_ = nullptr;
        }
    }

   private:
    T* ptr_ = nullptr;
};

// ============================================================================
// Global State
// ============================================================================

std::mutex g_settingsMutex;
ModSettings g_settings;

std::atomic<bool> g_unloading{false};
std::atomic<bool> g_comHooksInstalled{false};
std::atomic<bool> g_hasDesktopViewDropHook{false};
std::atomic<bool> g_baselineLoaded{false};
std::atomic<bool> g_syncQueued{false};
std::atomic<int> g_lastGridCellW{0};
std::atomic<int> g_lastGridCellH{0};

std::atomic<HWND> g_hDefView{nullptr};
std::atomic<HWND> g_hListView{nullptr};
std::atomic<HWND> g_hMsgWnd{nullptr};
std::atomic<DWORD> g_desktopThreadId{0};
std::atomic<void*> g_desktopDropTargetPtr{nullptr};
std::atomic<void*> g_lvDropTargetPtr{nullptr};
std::atomic<void*> g_defViewDropTargetPtr{nullptr};

bool g_msgWndClassRegistered = false;
HANDLE g_initThread = nullptr;
HANDLE g_fsWatchThread = nullptr;
HANDLE g_stopEvent = nullptr;

// Lock-free fast-path hint checked at WM_PAINT entry before drawing.
std::atomic<bool> g_pendingAnchorCheck{false};

// File-system watcher queue (written by g_fsWatchThread, drained on desktop UI thread).
std::mutex g_fsMutex;
std::vector<FsEvent> g_fsEvents;

// Only accessed on the desktop UI thread.
ULONG g_shNotifyUser = 0;
ULONG g_shNotifyPublic = 0;
bool g_defViewSubclassed = false;
bool g_listViewSubclassed = false;
int g_lastObservedLvCount = -1;
bool g_pendingFlushTimerActive = false;
bool g_guardCheckTimerActive = false;
[[clang::no_destroy]] ComPtr<IFolderView2> g_cachedFolderView2;
[[clang::no_destroy]] ComPtr<IShellFolder> g_cachedDesktopFolder;
std::unordered_set<std::wstring> g_knownItems;
std::unordered_map<std::wstring, std::wstring> g_knownItemPaths;
std::unordered_set<std::wstring> g_knownDirectories;
std::unordered_set<std::wstring> g_knownVirtualItems;
std::unordered_map<std::string, CachedPidlMeta> g_pidlMetaCache;
std::unordered_map<std::wstring, ULONGLONG> g_pendingViewItems;
std::unordered_map<std::wstring, ULONGLONG> g_recentlyRemovedKnown;
std::vector<AnchoredGuard> g_recentAnchoredGuards;
ULONGLONG g_lastViewRefreshTick = 0;
ULONGLONG g_viewIncompleteStartTick = 0;
bool g_inViewRefresh = false;
bool g_labelEditShouldExclude = false;
bool g_editingNewItemToAnchor = false;
std::wstring g_labelEditOrigExtLower;
std::wstring g_editingItemKeyLower;
std::wstring g_pendingReeditItemKeyLower;
ULONGLONG g_pendingReeditExpireTick = 0;
PITEMID_CHILD g_pendingReeditPidl = nullptr;  // Owned via ILCloneChild
PITEMID_CHILD g_pendingReeditFallbackPidl = nullptr;  // Owned via IFolderView2::Item
POINT g_pendingReeditPos{};
bool g_pendingReeditHasPos = false;
std::wstring g_reeditSuppressKeyLower;
ULONGLONG g_reeditSuppressExpireTick = 0;
int g_reattachRetryCount = 0;
std::wstring g_desktopUserDirLower;
std::wstring g_desktopPublicDirLower;

// Exclusion tracking (protected by g_excludeMutex for safety across hooks).
std::mutex g_excludeMutex;
std::unordered_map<std::wstring, ExcludeEntry> g_excludedNames;
std::unordered_map<std::wstring, int> g_inFlightDragNames;
std::vector<DropStemEntry> g_recentDropStems;
ULONGLONG g_lastOpaqueDropTick = 0;
ULONGLONG g_lastAnyDesktopDropTick = 0;
ULONGLONG g_lastContextMenuTick = 0;
POINT g_lastContextMenuClientPt{0, 0};
bool g_hasContextMenuPt = false;
bool g_lastContextMenuOnBackground = false;
bool g_inDesktopContextMenu = false;
bool g_contextMenuPendingClose = false;
void* g_activeDesktopDragTarget = nullptr;
void* g_activeDesktopDragDataObj = nullptr;
ULONGLONG g_activeDesktopDragTick = 0;
bool g_activeDesktopDragHasMouseBtn = false;
std::atomic<int> g_activeDragDropCount{0};

thread_local bool g_inSelfPositioning = false;
thread_local bool g_inPrePaintSync = false;

// Original function pointers for Windhawk hooks.
using DragEnterFn = HRESULT(STDMETHODCALLTYPE*)(IDropTarget* pThis,
                                                IDataObject* pDataObj,
                                                DWORD grfKeyState,
                                                POINTL pt,
                                                DWORD* pdwEffect);
using DragOverFn = HRESULT(STDMETHODCALLTYPE*)(IDropTarget* pThis,
                                               DWORD grfKeyState,
                                               POINTL pt,
                                               DWORD* pdwEffect);
using DragLeaveFn = HRESULT(STDMETHODCALLTYPE*)(IDropTarget* pThis);
using DropFn = HRESULT(STDMETHODCALLTYPE*)(IDropTarget* pThis,
                                           IDataObject* pDataObj,
                                           DWORD grfKeyState,
                                           POINTL pt,
                                           DWORD* pdwEffect);
using ShellViewRefreshFn = HRESULT(STDMETHODCALLTYPE*)(IShellView* pThis);
using ShellViewSelectItemFn = HRESULT(STDMETHODCALLTYPE*)(
    IShellView* pThis,
    PCUITEMID_CHILD pidlItem,
    SVSIF uFlags);
using SelectAndPositionItemsFn =
    HRESULT(STDMETHODCALLTYPE*)(IFolderView* pThis,
                                UINT cidl,
                                PCUITEMID_CHILD_ARRAY apidl,
                                POINT* apt,
                                DWORD dwFlags);
using SelectAndPositionItemFn =
    HRESULT(STDMETHODCALLTYPE*)(IShellView2* pThis,
                                PCUITEMID_CHILD pidlItem,
                                UINT uFlags,
                                POINT* ppt);
using DoDragDropFn = HRESULT(WINAPI*)(IDataObject* pDataObj,
                                      IDropSource* pDropSource,
                                      DWORD dwOKEffects,
                                      DWORD* pdwEffect);
using SHDoDragDropFn = HRESULT(WINAPI*)(HWND hwnd,
                                        IDataObject* pdtobj,
                                        IDropSource* pdsrc,
                                        DWORD dwEffect,
                                        DWORD* pdwEffect);

constexpr size_t kMaxDropHookSlots = 4;
DragEnterFn g_origDragEnterSlots[kMaxDropHookSlots] = {};
void* g_hookedDragEnterAddrs[kMaxDropHookSlots] = {};
size_t g_dragEnterHookSlotCount = 0;

DragOverFn g_origDragOverSlots[kMaxDropHookSlots] = {};
void* g_hookedDragOverAddrs[kMaxDropHookSlots] = {};
size_t g_dragOverHookSlotCount = 0;

DragLeaveFn g_origDragLeaveSlots[kMaxDropHookSlots] = {};
void* g_hookedDragLeaveAddrs[kMaxDropHookSlots] = {};
size_t g_dragLeaveHookSlotCount = 0;

DropFn g_origDropSlots[kMaxDropHookSlots] = {};
void* g_hookedDropAddrs[kMaxDropHookSlots] = {};
bool g_dropHookIsDesktopView[kMaxDropHookSlots] = {};
size_t g_dropHookSlotCount = 0;

ShellViewRefreshFn g_origShellViewRefresh = nullptr;
ShellViewSelectItemFn g_origShellViewSelectItem = nullptr;
SelectAndPositionItemsFn g_origSelectAndPositionItems = nullptr;
SelectAndPositionItemFn g_origSelectAndPositionItem = nullptr;
DoDragDropFn g_origDoDragDrop = nullptr;
SHDoDragDropFn g_origSHDoDragDrop = nullptr;

void ClearAnchoredGuards();
void ExtendAnchoredGuardsForRefresh();
void ScheduleDesktopSync(UINT delayMs);
void MarkDesktopViewRefresh();
void SyncDesktopAndAnchorNewItems(bool fromPrePaint = false);
void ScheduleDesktopReattach();

void SyncNewItemsBeforeInlineEdit() {
    if (g_unloading.load() || g_inPrePaintSync || g_inSelfPositioning ||
        g_inViewRefresh || !g_baselineLoaded.load()) {
        return;
    }
    struct ScopedEditSyncGuard {
        ScopedEditSyncGuard() { g_inPrePaintSync = true; }
        ~ScopedEditSyncGuard() { g_inPrePaintSync = false; }
    } guard;
    SyncDesktopAndAnchorNewItems(/*fromPrePaint=*/true);
}

// ============================================================================
// String & Path Helpers
// ============================================================================

std::wstring ToLower(std::wstring s) {
    for (auto& ch : s) {
        ch = static_cast<wchar_t>(std::towlower(ch));
    }
    return s;
}

std::wstring ExtractFileNameFromPath(const std::wstring& path) {
    if (path.empty()) {
        return {};
    }
    size_t end = path.size();
    while (end > 0 && (path[end - 1] == L'\\' || path[end - 1] == L'/')) {
        --end;
    }
    if (end == 0) {
        return {};
    }
    size_t pos = path.find_last_of(L"\\/", end - 1);
    if (pos == std::wstring::npos) {
        return path.substr(0, end);
    }
    return path.substr(pos + 1, end - pos - 1);
}

std::wstring ExtractStemLower(const std::wstring& fileNameLower) {
    size_t dot = fileNameLower.find_last_of(L'.');
    if (dot == std::wstring::npos || dot == 0) {
        return fileNameLower;
    }
    return fileNameLower.substr(0, dot);
}

std::wstring ExtractExtensionLower(const std::wstring& fileNameLower) {
    size_t dot = fileNameLower.find_last_of(L'.');
    if (dot == std::wstring::npos || dot == 0) {
        return {};
    }
    return fileNameLower.substr(dot);
}

bool EndsWith(const std::wstring& value, const std::wstring& suffix) {
    if (suffix.size() > value.size()) {
        return false;
    }
    return std::equal(suffix.rbegin(), suffix.rend(), value.rbegin());
}

bool IsTemporaryFileName(const std::wstring& nameLower) {
    if (nameLower.empty()) {
        return true;
    }
    // Ignore editor lock / atomic-save scratch files (e.g. Office/WPS ~$* and
    // ~WRLxxxx.tmp), while allowing visible download/Save-As staging files
    // (.crdownload, .part, .download, non-tilde .tmp, etc.) to be anchored
    // directly into the target column on first appearance so they never appear
    // in the default column first and jump seconds later upon rename.
    if (nameLower.rfind(L"~$", 0) == 0 || nameLower.rfind(L".~", 0) == 0) {
        return true;
    }
    if (nameLower[0] == L'~' &&
        (EndsWith(nameLower, L".tmp") || EndsWith(nameLower, L".temp"))) {
        return true;
    }
    return false;
}

std::wstring GetDesktopKnownFolderLower(REFKNOWNFOLDERID rfid) {
    CoTaskMemPtr<WCHAR> path;
    if (FAILED(SHGetKnownFolderPath(rfid, 0, nullptr, path.Put())) || !path) {
        return {};
    }
    std::wstring result = ToLower(path.Get());
    while (!result.empty() && result.back() == L'\\') {
        result.pop_back();
    }
    return result;
}

bool IsDirectChildOfDesktop(const std::wstring& fullPathLower,
                            std::wstring* outFileNameLower) {
    if (fullPathLower.empty()) {
        return false;
    }
    size_t slash = fullPathLower.find_last_of(L'\\');
    if (slash == std::wstring::npos || slash == 0 ||
        slash + 1 >= fullPathLower.size()) {
        return false;
    }
    std::wstring parent = fullPathLower.substr(0, slash);
    if ((!g_desktopUserDirLower.empty() && parent == g_desktopUserDirLower) ||
        (!g_desktopPublicDirLower.empty() &&
         parent == g_desktopPublicDirLower)) {
        if (outFileNameLower) {
            *outFileNameLower = fullPathLower.substr(slash + 1);
        }
        return true;
    }
    return false;
}

int ScalePxByDesktopDpi(int px96, HWND hWnd) {
    using GetDpiForWindowFn = UINT(WINAPI*)(HWND);
    using GetDpiForSystemFn = UINT(WINAPI*)();
    static auto pGetDpiForWindow = []() -> GetDpiForWindowFn {
        HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
        return hUser32 ? reinterpret_cast<GetDpiForWindowFn>(
                             GetProcAddress(hUser32, "GetDpiForWindow"))
                       : nullptr;
    }();
    static auto pGetDpiForSystem = []() -> GetDpiForSystemFn {
        HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
        return hUser32 ? reinterpret_cast<GetDpiForSystemFn>(
                             GetProcAddress(hUser32, "GetDpiForSystem"))
                       : nullptr;
    }();

    UINT dpi = 96;
    if (pGetDpiForWindow && hWnd) {
        UINT d = pGetDpiForWindow(hWnd);
        if (d > 0) {
            dpi = d;
        }
    } else if (pGetDpiForSystem) {
        UINT d = pGetDpiForSystem();
        if (d > 0) {
            dpi = d;
        }
    }
    return MulDiv(px96, static_cast<int>(dpi), 96);
}

// ============================================================================
// Settings Loading
// ============================================================================

ModSettings GetSettingsCopy() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

void LoadSettings() {
    ModSettings loaded;

    loaded.anchorColumn = Wh_GetIntSetting(L"anchorColumn");
    if (loaded.anchorColumn == 0) {
        loaded.anchorColumn = 1;
    }

    auto overflowStr = WindhawkUtils::StringSetting::make(L"overflowDirection");
    int parsed = (overflowStr[0] != L'\0') ? _wtoi(overflowStr.get()) : -1;
    loaded.overflowDirection = (parsed > 0) ? 1 : -1;

    loaded.columnCapacity = Wh_GetIntSetting(L"columnCapacity");
    if (loaded.columnCapacity < 0) {
        loaded.columnCapacity = 0;
    }

    loaded.anchorDelayMs = Wh_GetIntSetting(L"anchorDelayMs");
    if (loaded.anchorDelayMs < 100) {
        loaded.anchorDelayMs = 100;
    } else if (loaded.anchorDelayMs > 3000) {
        loaded.anchorDelayMs = 3000;
    }

    loaded.ignoreTempFiles = Wh_GetIntSetting(L"ignoreEditorLockFiles") != 0;

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = loaded;
    }

    Wh_Log(
        L"Settings loaded: anchorColumn=%d, overflowDirection=%d, "
        L"columnCapacity=%d, anchorDelayMs=%d, ignoreEditorLockFiles=%d",
        loaded.anchorColumn, loaded.overflowDirection, loaded.columnCapacity,
        loaded.anchorDelayMs, loaded.ignoreTempFiles ? 1 : 0);
}

// ============================================================================
// Exclusion Tracking (Right-Click New & Drag-and-Drop)
// ============================================================================

void PruneExclusionsLocked(ULONGLONG now) {
    for (auto it = g_excludedNames.begin(); it != g_excludedNames.end();) {
        if (it->second.expireTick <= now) {
            it = g_excludedNames.erase(it);
        } else {
            ++it;
        }
    }
    g_recentDropStems.erase(
        std::remove_if(g_recentDropStems.begin(), g_recentDropStems.end(),
                       [now](const DropStemEntry& e) {
                           return e.expireTick <= now;
                       }),
        g_recentDropStems.end());
}

void MarkNameExcluded(const std::wstring& rawName,
                      ULONGLONG ttlMs,
                      PCWSTR reason,
                      bool alsoTrackDropStem = false) {
    std::wstring name = ExtractFileNameFromPath(rawName);
    if (name.empty()) {
        return;
    }
    std::wstring key = ToLower(name);
    ULONGLONG now = GetTickCount64();
    ULONGLONG expire = now + ttlMs;

    std::lock_guard<std::mutex> lock(g_excludeMutex);
    PruneExclusionsLocked(now);
    auto it = g_excludedNames.find(key);
    if (it == g_excludedNames.end() || it->second.expireTick < expire) {
        g_excludedNames[key] = ExcludeEntry{expire, reason ? reason : L""};
    }

    if (alsoTrackDropStem) {
        std::wstring stem = ExtractStemLower(key);
        std::wstring ext = ExtractExtensionLower(key);
        if (!stem.empty()) {
            g_recentDropStems.push_back(
                DropStemEntry{stem, ext, /*matchAnyExt=*/false, expire});
        }
    }

    Wh_Log(L"Excluded [%ls] (%ls, ttl=%llums)", key.c_str(),
           reason ? reason : L"", ttlMs);
}

void ClearExclusionsForNames(const std::vector<std::wstring>& rawNames) {
    if (rawNames.empty()) {
        return;
    }
    std::unordered_set<std::wstring> keys;
    std::vector<std::pair<std::wstring, std::wstring>> stems;
    keys.reserve(rawNames.size());
    stems.reserve(rawNames.size());
    for (const auto& raw : rawNames) {
        std::wstring key = ToLower(ExtractFileNameFromPath(raw));
        if (key.empty()) {
            continue;
        }
        stems.emplace_back(ExtractStemLower(key), ExtractExtensionLower(key));
        keys.insert(std::move(key));
    }
    if (keys.empty()) {
        return;
    }
    std::lock_guard<std::mutex> lock(g_excludeMutex);
    for (const auto& key : keys) {
        g_excludedNames.erase(key);
    }
    g_recentDropStems.erase(
        std::remove_if(
            g_recentDropStems.begin(), g_recentDropStems.end(),
            [&stems](const DropStemEntry& e) {
                for (const auto& [stem, ext] : stems) {
                    if (e.stemLower == stem &&
                        (e.matchAnyExt || e.extLower == ext)) {
                        return true;
                    }
                }
                return false;
            }),
        g_recentDropStems.end());
}

void CollectClipboardDropFileNames(std::vector<std::wstring>& outNames) {
    outNames.clear();
    if (!IsClipboardFormatAvailable(CF_HDROP)) {
        return;
    }
    if (!OpenClipboard(nullptr)) {
        return;
    }
    HANDLE hData = GetClipboardData(CF_HDROP);
    if (hData) {
        auto hDrop = static_cast<HDROP>(hData);
        UINT count = DragQueryFileW(hDrop, 0xFFFFFFFF, nullptr, 0);
        outNames.reserve(count);
        for (UINT i = 0; i < count; ++i) {
            UINT len = DragQueryFileW(hDrop, i, nullptr, 0);
            if (len > 0) {
                std::wstring path(len + 1, L'\0');
                if (DragQueryFileW(hDrop, i, path.data(), len + 1) > 0) {
                    path.resize(len);
                    std::wstring name = ExtractFileNameFromPath(path);
                    if (!name.empty()) {
                        outNames.push_back(std::move(name));
                    }
                }
            }
        }
    }
    CloseClipboard();
}

bool IsNameInClipboardDropFiles(const std::wstring& keyLower) {
    if (keyLower.empty() || !IsClipboardFormatAvailable(CF_HDROP)) {
        return false;
    }
    std::vector<std::wstring> clipNames;
    CollectClipboardDropFileNames(clipNames);
    if (clipNames.empty()) {
        return false;
    }
    std::wstring targetStem = ExtractStemLower(keyLower);
    std::wstring targetExt = ExtractExtensionLower(keyLower);
    for (const auto& raw : clipNames) {
        std::wstring clipKey = ToLower(raw);
        if (clipKey == keyLower) {
            return true;
        }
        if (ExtractExtensionLower(clipKey) != targetExt) {
            continue;
        }
        std::wstring clipStem = ExtractStemLower(clipKey);
        if (!clipStem.empty() && targetStem.size() > clipStem.size() + 2 &&
            targetStem.rfind(clipStem, 0) == 0) {
            wchar_t nextCh = targetStem[clipStem.size()];
            if (nextCh == L' ' || nextCh == L'(' || nextCh == L'-') {
                return true;
            }
        }
    }
    return false;
}

bool IsItemExcluded(const std::wstring& keyLower,
                    const POINT& currentPos,
                    bool isSelectedOrEditing,
                    const DesktopGridMetrics& grid,
                    std::wstring* outReason) {
    ULONGLONG now = GetTickCount64();
    bool matchedContextMenuNearby = false;

    {
        std::lock_guard<std::mutex> lock(g_excludeMutex);
        PruneExclusionsLocked(now);

        // 1. Direct filename match (Drop, SelectAndPositionItem(s), EditLabel).
        auto it = g_excludedNames.find(keyLower);
        if (it != g_excludedNames.end()) {
            if (outReason) {
                *outReason = it->second.reason;
            }
            return true;
        }

        // 1b. Active in-flight Explorer drag-and-drop payload (covers immediate
        //     file creation before DoDragDrop returns, e.g. replace dialogs).
        if (g_inFlightDragNames.find(keyLower) != g_inFlightDragNames.end()) {
            if (outReason) {
                *outReason = L"InFlightDragDrop";
            }
            return true;
        }

        // 2. Drop duplicate-copy naming fallback (e.g., "foo - Copy.txt",
        //    "foo - 副本.txt", "foo (2).txt") while drop stems are still active.
        //    Require matching extension for drop stems so extracting "foo.zip"
        //    into folder "foo" or "foo.exe" is never falsely excluded.
        if (!g_recentDropStems.empty()) {
            std::wstring stem = ExtractStemLower(keyLower);
            std::wstring ext = ExtractExtensionLower(keyLower);
            for (const auto& entry : g_recentDropStems) {
                if (!entry.matchAnyExt && ext != entry.extLower) {
                    continue;
                }
                if (stem == entry.stemLower) {
                    if (outReason) {
                        *outReason = L"DropStemExact";
                    }
                    return true;
                }
                if (!entry.matchAnyExt &&
                    stem.size() > entry.stemLower.size() + 2 &&
                    stem.rfind(entry.stemLower, 0) == 0) {
                    wchar_t nextCh = stem[entry.stemLower.size()];
                    if (nextCh == L' ' || nextCh == L'(' || nextCh == L'-') {
                        if (outReason) {
                            *outReason = L"DropStemDuplicate";
                        }
                        return true;
                    }
                }
            }
        }

        // 3. Short burst window immediately after an opaque desktop drop whose
        //    IDataObject did not expose filenames (handles virtual drop payloads
        //    without CF_HDROP / HIDA / CFSTR_FILEDESCRIPTORW).
        if (g_lastOpaqueDropTick != 0 && now >= g_lastOpaqueDropTick &&
            (now - g_lastOpaqueDropTick) <= kDropBurstWindowMs) {
            if (outReason) {
                *outReason = L"RecentDropBurst";
            }
            return true;
        }

        // 4. Recent desktop background right-click menu placement near the
        //    right-click point (extra safeguard for Win11 XAML context menu /
        //    New -> Shortcut; never triggered by right-clicking an existing icon).
        if (g_lastContextMenuOnBackground && g_hasContextMenuPt &&
            g_lastContextMenuTick != 0 && now >= g_lastContextMenuTick &&
            (now - g_lastContextMenuTick) <= kContextMenuWindowMs &&
            grid.valid && isSelectedOrEditing) {
            int dx = std::abs(currentPos.x - g_lastContextMenuClientPt.x);
            int dy = std::abs(currentPos.y - g_lastContextMenuClientPt.y);
            int minThresh = ScalePxByDesktopDpi(160, g_hListView.load());
            int threshX = std::max(grid.cellW * 2, minThresh);
            int threshY = std::max(grid.cellH * 2, minThresh);
            if (dx <= threshX && dy <= threshY) {
                matchedContextMenuNearby = true;
            }
        }
    }

    if (matchedContextMenuNearby) {
        if (IsNameInClipboardDropFiles(keyLower)) {
            return false;
        }
        if (outReason) {
            *outReason = L"RecentContextMenuNearby";
        }
        return true;
    }

    return false;
}

bool IsRecentBackgroundContextMenuActiveLocked(ULONGLONG now) {
    return g_lastContextMenuOnBackground && g_lastContextMenuTick != 0 &&
           now >= g_lastContextMenuTick &&
           (now - g_lastContextMenuTick) <= kExplicitPosBgMenuWindowMs;
}

bool IsRecentBackgroundContextMenuActive() {
    ULONGLONG now = GetTickCount64();
    std::lock_guard<std::mutex> lock(g_excludeMutex);
    return IsRecentBackgroundContextMenuActiveLocked(now);
}

bool MatchesInFlightDragNameLocked(const std::wstring& keyLower) {
    if (keyLower.empty() || g_inFlightDragNames.empty()) {
        return false;
    }
    if (g_inFlightDragNames.find(keyLower) != g_inFlightDragNames.end()) {
        return true;
    }
    std::wstring stem = ExtractStemLower(keyLower);
    std::wstring ext = ExtractExtensionLower(keyLower);
    if (stem.empty()) {
        return false;
    }
    for (const auto& [dragKey, refCount] : g_inFlightDragNames) {
        if (refCount <= 0) {
            continue;
        }
        if (ExtractExtensionLower(dragKey) != ext) {
            continue;
        }
        std::wstring dragStem = ExtractStemLower(dragKey);
        if (dragStem.empty()) {
            continue;
        }
        if (stem == dragStem) {
            return true;
        }
        if (stem.size() > dragStem.size() + 2 &&
            stem.rfind(dragStem, 0) == 0) {
            wchar_t nextCh = stem[dragStem.size()];
            if (nextCh == L' ' || nextCh == L'(' || nextCh == L'-') {
                return true;
            }
        }
    }
    return false;
}

bool MatchesDropExclusionLocked(const std::wstring& keyLower) {
    if (keyLower.empty()) {
        return false;
    }
    if (g_excludedNames.find(keyLower) != g_excludedNames.end()) {
        return true;
    }
    if (!g_recentDropStems.empty()) {
        std::wstring stem = ExtractStemLower(keyLower);
        std::wstring ext = ExtractExtensionLower(keyLower);
        for (const auto& entry : g_recentDropStems) {
            if (!entry.matchAnyExt && ext != entry.extLower) {
                continue;
            }
            if (stem == entry.stemLower) {
                return true;
            }
            if (!entry.matchAnyExt &&
                stem.size() > entry.stemLower.size() + 2 &&
                stem.rfind(entry.stemLower, 0) == 0) {
                wchar_t nextCh = stem[entry.stemLower.size()];
                if (nextCh == L' ' || nextCh == L'(' || nextCh == L'-') {
                    return true;
                }
            }
        }
    }
    return false;
}

bool ShouldExcludeExplicitShellPosition(const POINT* apt,
                                        const std::wstring& itemNameLower) {
    ULONGLONG now = GetTickCount64();
    bool matchedBgMenu = false;
    {
        std::lock_guard<std::mutex> lock(g_excludeMutex);
        PruneExclusionsLocked(now);

        // 1. Active drag-and-drop matching this item, or recent desktop drop
        //    placement (scoped to matched drop names unless the drop was opaque,
        //    so extracting an archive shortly after dropping it is not excluded).
        if (MatchesInFlightDragNameLocked(itemNameLower)) {
            return true;
        }
        if (g_lastAnyDesktopDropTick != 0 && now >= g_lastAnyDesktopDropTick &&
            (now - g_lastAnyDesktopDropTick) <= kExplicitPosDropWindowMs) {
            bool recentOpaque =
                g_lastOpaqueDropTick != 0 && now >= g_lastOpaqueDropTick &&
                (now - g_lastOpaqueDropTick) <= kExplicitPosDropWindowMs;
            if (recentOpaque || MatchesDropExclusionLocked(itemNameLower)) {
                return true;
            }
        }

        // 2. Desktop background right-click "New" placement (e.g. New -> Shortcut
        //    wizard finishing without SVSI_EDIT) near the right-click point.
        if (IsRecentBackgroundContextMenuActiveLocked(now) &&
            g_hasContextMenuPt && apt != nullptr) {
            int dx = std::abs(apt->x - g_lastContextMenuClientPt.x);
            int dy = std::abs(apt->y - g_lastContextMenuClientPt.y);
            int cellW = g_lastGridCellW.load(std::memory_order_relaxed);
            int cellH = g_lastGridCellH.load(std::memory_order_relaxed);
            HWND hLV = g_hListView.load();
            int threshX =
                (cellW > 0) ? (cellW * 3) : ScalePxByDesktopDpi(240, hLV);
            int threshY =
                (cellH > 0) ? (cellH * 3) : ScalePxByDesktopDpi(240, hLV);
            if (dx <= threshX && dy <= threshY) {
                matchedBgMenu = true;
            }
        }
    }

    if (matchedBgMenu) {
        // Right-click "Paste" places copied/cut clipboard files near the menu
        // point too; never mistake a pasted clipboard item for right-click "New".
        if (IsNameInClipboardDropFiles(itemNameLower)) {
            return false;
        }
        return true;
    }

    return false;
}

bool IsForegroundOutsideDesktopContextMenu() {
    HWND hFg = GetForegroundWindow();
    if (!hFg) {
        return false;
    }

    WCHAR cls[64] = {};
    bool hasCls = GetClassNameW(hFg, cls, ARRAYSIZE(cls)) > 0;
    if (hasCls) {
        if (_wcsicmp(cls, L"#32768") == 0 ||
            _wcsicmp(cls, L"Xaml_WindowedPopupClass") == 0 ||
            _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
            return false;
        }
    }

    DWORD fgPid = 0;
    GetWindowThreadProcessId(hFg, &fgPid);
    if (fgPid == 0) {
        return false;
    }
    if (fgPid != GetCurrentProcessId()) {
        return true;
    }

    // Same process (explorer.exe): Explorer folder windows (CabinetWClass),
    // Extract All wizards (#32770), and copy/extract progress dialogs
    // (OperationStatusWindow) are outside the desktop context menu.
    HWND hDef = g_hDefView.load();
    HWND hLV = g_hListView.load();
    if ((hDef && (hFg == hDef || IsChild(hFg, hDef))) ||
        (hLV && (hFg == hLV || IsChild(hFg, hLV)))) {
        return false;
    }
    if (hasCls &&
        (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0 ||
         _wcsicmp(cls, L"SHELLDLL_DefView") == 0 ||
         _wcsicmp(cls, L"SysListView32") == 0)) {
        return false;
    }
    return true;
}

bool IsDesktopContextMenuGraceActive(ULONGLONG now, ULONGLONG graceMs) {
    bool outsideMenu = IsForegroundOutsideDesktopContextMenu();
    std::lock_guard<std::mutex> lock(g_excludeMutex);

    if (!g_lastContextMenuOnBackground) {
        g_inDesktopContextMenu = false;
        g_contextMenuPendingClose = false;
        return false;
    }

    if (g_inDesktopContextMenu) {
        return true;
    }

    if (g_contextMenuPendingClose) {
        if (outsideMenu) {
            g_contextMenuPendingClose = false;
            return false;
        }
        if (g_lastContextMenuTick != 0 && now >= g_lastContextMenuTick &&
            (now - g_lastContextMenuTick) <= kContextMenuOpenMaxMs) {
            return true;
        }
        g_contextMenuPendingClose = false;
    }

    if (!outsideMenu && g_lastContextMenuTick != 0 &&
        now >= g_lastContextMenuTick &&
        (now - g_lastContextMenuTick) <= graceMs) {
        return true;
    }

    return false;
}

// ============================================================================
// Desktop Window & Shell COM Helpers
// ============================================================================

HWND GetOwnProcessProgman() {
    HWND hProgman = FindWindowW(L"Progman", nullptr);
    if (!hProgman) {
        return nullptr;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hProgman, &pid);
    if (pid != GetCurrentProcessId()) {
        return nullptr;
    }
    return hProgman;
}

struct EnumDefViewData {
    DWORD currentPid = 0;
    HWND hDefView = nullptr;
};

BOOL CALLBACK EnumWorkerWForDefView(HWND hWnd, LPARAM lParam) {
    auto* data = reinterpret_cast<EnumDefViewData*>(lParam);
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid != data->currentPid) {
        return TRUE;
    }
    WCHAR cls[32] = {};
    if (!GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) ||
        _wcsicmp(cls, L"WorkerW") != 0) {
        return TRUE;
    }
    HWND hDef = FindWindowExW(hWnd, nullptr, L"SHELLDLL_DefView", nullptr);
    if (hDef) {
        data->hDefView = hDef;
        return FALSE;
    }
    return TRUE;
}

bool FindDesktopWindows(HWND* outDefView, HWND* outListView) {
    HWND hProgman = GetOwnProcessProgman();
    if (!hProgman) {
        return false;
    }

    HWND hDefView =
        FindWindowExW(hProgman, nullptr, L"SHELLDLL_DefView", nullptr);
    if (!hDefView) {
        EnumDefViewData data{GetCurrentProcessId(), nullptr};
        EnumWindows(EnumWorkerWForDefView, reinterpret_cast<LPARAM>(&data));
        hDefView = data.hDefView;
    }

    if (!hDefView) {
        return false;
    }

    HWND hListView = FindWindowExW(hDefView, nullptr, L"SysListView32", nullptr);
    if (!hListView) {
        return false;
    }

    if (outDefView) {
        *outDefView = hDefView;
    }
    if (outListView) {
        *outListView = hListView;
    }
    return true;
}

HRESULT AcquireDesktopShellView(ComPtr<IShellView>& outView) {
    ComPtr<IShellWindows> spShellWindows;
    HRESULT hr = CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL,
                                  IID_PPV_ARGS(spShellWindows.Put()));
    if (FAILED(hr) || !spShellWindows) {
        return FAILED(hr) ? hr : E_FAIL;
    }

    VARIANT vtLoc{};
    vtLoc.vt = VT_I4;
    vtLoc.lVal = CSIDL_DESKTOP;
    VARIANT vtEmpty{};
    long lhwnd = 0;
    ComPtr<IDispatch> spDisp;

    hr = spShellWindows->FindWindowSW(&vtLoc, &vtEmpty, SWC_DESKTOP, &lhwnd,
                                      SWFO_NEEDDISPATCH, spDisp.Put());
    if (FAILED(hr) || !spDisp) {
        return FAILED(hr) ? hr : E_FAIL;
    }

    ComPtr<IServiceProvider> spProv;
    hr = spDisp->QueryInterface(IID_PPV_ARGS(spProv.Put()));
    if (FAILED(hr) || !spProv) {
        return FAILED(hr) ? hr : E_FAIL;
    }

    ComPtr<IShellBrowser> spBrowser;
    hr = spProv->QueryService(SID_STopLevelBrowser,
                              IID_PPV_ARGS(spBrowser.Put()));
    if (FAILED(hr) || !spBrowser) {
        return FAILED(hr) ? hr : E_FAIL;
    }

    return spBrowser->QueryActiveShellView(outView.Put());
}

HRESULT AcquireDesktopFolderView2(ComPtr<IFolderView2>& outFolderView2) {
    ComPtr<IShellView> spView;
    HRESULT hr = AcquireDesktopShellView(spView);
    if (FAILED(hr) || !spView) {
        return FAILED(hr) ? hr : E_FAIL;
    }
    return spView->QueryInterface(IID_PPV_ARGS(outFolderView2.Put()));
}

void ResetDesktopComCache() {
    g_cachedDesktopFolder.Reset();
    g_cachedFolderView2.Reset();
    g_pidlMetaCache.clear();
}

IFolderView2* GetDesktopFolderView2Cached() {
    if (g_cachedFolderView2) {
        return g_cachedFolderView2.Get();
    }
    ComPtr<IFolderView2> spFv2;
    if (SUCCEEDED(AcquireDesktopFolderView2(spFv2)) && spFv2) {
        g_cachedFolderView2 = std::move(spFv2);
        g_cachedDesktopFolder.Reset();
        g_cachedFolderView2->GetFolder(
            IID_PPV_ARGS(g_cachedDesktopFolder.Put()));
        return g_cachedFolderView2.Get();
    }
    return nullptr;
}

std::wstring GetPidlItemName(IShellFolder* pFolder, PCUITEMID_CHILD pidl) {
    if (!pFolder || !pidl) {
        return {};
    }
    STRRET sr{};
    if (SUCCEEDED(pFolder->GetDisplayNameOf(
            pidl, SHGDN_INFOLDER | SHGDN_FORPARSING, &sr))) {
        WCHAR buf[MAX_PATH * 2] = {};
        if (SUCCEEDED(StrRetToBufW(&sr, pidl, buf, ARRAYSIZE(buf))) &&
            buf[0] != L'\0') {
            return ExtractFileNameFromPath(buf);
        }
    }
    STRRET srNormal{};
    if (SUCCEEDED(pFolder->GetDisplayNameOf(pidl, SHGDN_NORMAL, &srNormal))) {
        WCHAR buf[MAX_PATH * 2] = {};
        if (SUCCEEDED(StrRetToBufW(&srNormal, pidl, buf, ARRAYSIZE(buf))) &&
            buf[0] != L'\0') {
            return buf;
        }
    }
    return {};
}

bool IsDesktopComObject(IUnknown* pUnk) {
    if (!pUnk) {
        return false;
    }
    HWND hDefView = g_hDefView.load();
    if (!hDefView) {
        return false;
    }
    DWORD desktopTid = g_desktopThreadId.load();
    if (desktopTid != 0 && GetCurrentThreadId() != desktopTid) {
        return false;
    }

    ComPtr<IShellView> spView;
    if (SUCCEEDED(pUnk->QueryInterface(IID_PPV_ARGS(spView.Put()))) && spView) {
        HWND hWnd = nullptr;
        if (SUCCEEDED(spView->GetWindow(&hWnd)) && hWnd == hDefView) {
            return true;
        }
        return false;
    }
    return pUnk == g_desktopDropTargetPtr.load();
}

bool IsPointOverDesktop(POINT screenPt) {
    HWND hUnder = WindowFromPoint(screenPt);
    if (!hUnder) {
        return false;
    }
    HWND hLV = g_hListView.load();
    HWND hDef = g_hDefView.load();
    for (HWND cur = hUnder; cur != nullptr; cur = GetParent(cur)) {
        if ((hLV && cur == hLV) || (hDef && cur == hDef)) {
            return true;
        }
        WCHAR cls[64] = {};
        if (GetClassNameW(cur, cls, ARRAYSIZE(cls))) {
            if (_wcsicmp(cls, L"Progman") == 0) {
                return true;
            }
            if (_wcsicmp(cls, L"WorkerW") == 0 && hDef &&
                IsChild(cur, hDef)) {
                return true;
            }
        }
    }
    return false;
}

bool IsAddressInComProxyModule(void* addr, std::wstring* outModuleName = nullptr) {
    HMODULE hMod = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(addr), &hMod) ||
        !hMod) {
        return false;
    }
    WCHAR modPath[MAX_PATH] = {};
    if (GetModuleFileNameW(hMod, modPath, ARRAYSIZE(modPath)) == 0) {
        return false;
    }
    std::wstring name = ToLower(ExtractFileNameFromPath(modPath));
    if (outModuleName) {
        *outModuleName = name;
    }
    return name == L"combase.dll" || name == L"rpcrt4.dll";
}

bool IsKnownDesktopViewDropTarget(IDropTarget* pThis) {
    if (!pThis) {
        return false;
    }
    if (pThis == g_lvDropTargetPtr.load() ||
        pThis == g_defViewDropTargetPtr.load() ||
        pThis == g_desktopDropTargetPtr.load()) {
        return true;
    }
    HWND hLV = g_hListView.load();
    if (hLV &&
        GetPropW(hLV, L"OleDropTargetInterface") ==
            reinterpret_cast<HANDLE>(pThis)) {
        return true;
    }
    HWND hDef = g_hDefView.load();
    if (hDef &&
        GetPropW(hDef, L"OleDropTargetInterface") ==
            reinterpret_cast<HANDLE>(pThis)) {
        return true;
    }
    return IsDesktopComObject(pThis);
}

bool IsSyntheticZeroDropPoint(POINTL pt) {
    if (pt.x != 0 || pt.y != 0) {
        return false;
    }
    POINT curPt{};
    if (!GetCursorPos(&curPt)) {
        return true;
    }
    return std::abs(curPt.x) > 32 || std::abs(curPt.y) > 32;
}

bool IsDesktopDropInvocation(size_t slot, IDropTarget* pThis, POINTL pt) {
    if (!pThis) {
        return false;
    }

    // 1. Direct Desktop view drop target (SysListView32 / SHELLDLL_DefView /
    //    Desktop IShellView): reject only synthetic (0,0) calls whose cursor is
    //    nowhere near (0,0), e.g. programmatic SHSimulateDrop.
    if (IsKnownDesktopViewDropTarget(pThis)) {
        return !IsSyntheticZeroDropPoint(pt);
    }

    // 2. Non-view IDropTarget instance (e.g. a standalone CFSDropTarget created
    //    by zipfldr.dll "Extract All" via SHSimulateDrop, Paste, or another
    //    folder window): when a Desktop view drop hook is already installed,
    //    every real user drag-and-drop onto Desktop enters that view hook first,
    //    so standalone CFSDropTarget::Drop calls must NOT be treated as desktop
    //    drag-and-drop.
    if (g_hasDesktopViewDropHook.load() ||
        (slot < kMaxDropHookSlots && g_dropHookIsDesktopView[slot])) {
        return false;
    }

    // 3. Rare fallback (no Desktop view drop hook installed): require a real
    //    mouse drop whose screen point matches the live cursor over Desktop.
    if (IsSyntheticZeroDropPoint(pt)) {
        return false;
    }
    POINT curPt{};
    if (!GetCursorPos(&curPt)) {
        return false;
    }
    int maxDelta = ScalePxByDesktopDpi(96, g_hListView.load());
    if (std::abs(curPt.x - pt.x) > maxDelta ||
        std::abs(curPt.y - pt.y) > maxDelta) {
        return false;
    }
    return IsPointOverDesktop(POINT{pt.x, pt.y});
}

// ============================================================================
// COM & OLE Drag-and-Drop Hooks
// ============================================================================

void ExtractNamesFromDataObject(IDataObject* pDataObj,
                                std::vector<std::wstring>& outNames,
                                bool allowHdrop = true) {
    outNames.clear();
    if (!pDataObj) {
        return;
    }

    auto addName = [&outNames](const std::wstring& raw) {
        std::wstring name = ExtractFileNameFromPath(raw);
        if (!name.empty()) {
            outNames.push_back(std::move(name));
        }
    };

    // 1. CFSTR_SHELLIDLIST (HIDA - lightweight native Explorer shell item list).
    static UINT cfShellIdList = RegisterClipboardFormatW(CFSTR_SHELLIDLIST);
    if (cfShellIdList != 0) {
        FORMATETC fmtIda{};
        fmtIda.cfFormat = static_cast<CLIPFORMAT>(cfShellIdList);
        fmtIda.ptd = nullptr;
        fmtIda.dwAspect = DVASPECT_CONTENT;
        fmtIda.lindex = -1;
        fmtIda.tymed = TYMED_HGLOBAL;

        STGMEDIUM stgIda{};
        if (SUCCEEDED(pDataObj->GetData(&fmtIda, &stgIda))) {
            if (stgIda.tymed == TYMED_HGLOBAL && stgIda.hGlobal) {
                auto* cida =
                    static_cast<const CIDA*>(GlobalLock(stgIda.hGlobal));
                if (cida && cida->cidl > 0) {
                    const auto* base = reinterpret_cast<const BYTE*>(cida);
                    auto parentPidl = reinterpret_cast<PCIDLIST_ABSOLUTE>(
                        base + cida->aoffset[0]);
                    for (UINT i = 1; i <= cida->cidl; ++i) {
                        auto childPidl = reinterpret_cast<PCUIDLIST_RELATIVE>(
                            base + cida->aoffset[i]);
                        CoTaskMemPtr<ITEMIDLIST_ABSOLUTE> fullPidl;
                        *fullPidl.Put() = ILCombine(parentPidl, childPidl);
                        if (fullPidl) {
                            WCHAR pathBuf[MAX_PATH * 2] = {};
                            if (SHGetPathFromIDListW(fullPidl.Get(), pathBuf) &&
                                pathBuf[0] != L'\0') {
                                addName(pathBuf);
                            } else {
                                CoTaskMemPtr<WCHAR> parsingName;
                                if (SUCCEEDED(SHGetNameFromIDList(
                                        fullPidl.Get(),
                                        SIGDN_PARENTRELATIVEPARSING,
                                        parsingName.Put())) &&
                                    parsingName && parsingName.Get()[0] != L'\0') {
                                    addName(parsingName.Get());
                                }
                            }
                        }
                    }
                }
                if (cida) {
                    GlobalUnlock(stgIda.hGlobal);
                }
            }
            ReleaseStgMedium(&stgIda);
            if (!outNames.empty()) {
                return;
            }
        }
    }

    // 2. CFSTR_FILEDESCRIPTORW (lightweight metadata for archives / virtual folders).
    static UINT cfFileDescW = RegisterClipboardFormatW(CFSTR_FILEDESCRIPTORW);
    if (cfFileDescW != 0) {
        FORMATETC fmtDesc{};
        fmtDesc.cfFormat = static_cast<CLIPFORMAT>(cfFileDescW);
        fmtDesc.ptd = nullptr;
        fmtDesc.dwAspect = DVASPECT_CONTENT;
        fmtDesc.lindex = -1;
        fmtDesc.tymed = TYMED_HGLOBAL;

        STGMEDIUM stgDesc{};
        if (SUCCEEDED(pDataObj->GetData(&fmtDesc, &stgDesc))) {
            if (stgDesc.tymed == TYMED_HGLOBAL && stgDesc.hGlobal) {
                auto* fgd = static_cast<FILEGROUPDESCRIPTORW*>(
                    GlobalLock(stgDesc.hGlobal));
                if (fgd) {
                    for (UINT i = 0; i < fgd->cItems; ++i) {
                        if (fgd->fgd[i].cFileName[0] != L'\0') {
                            addName(fgd->fgd[i].cFileName);
                        }
                    }
                    GlobalUnlock(stgDesc.hGlobal);
                }
            }
            ReleaseStgMedium(&stgDesc);
            if (!outNames.empty()) {
                return;
            }
        }
    }

    // 3. Standard CF_HDROP fallback (only requested on actual desktop drop to
    //    avoid materializing virtual sources such as archives/MTP/FTP on drag start).
    if (!allowHdrop) {
        return;
    }
    FORMATETC fmtHdrop{};
    fmtHdrop.cfFormat = CF_HDROP;
    fmtHdrop.ptd = nullptr;
    fmtHdrop.dwAspect = DVASPECT_CONTENT;
    fmtHdrop.lindex = -1;
    fmtHdrop.tymed = TYMED_HGLOBAL;

    STGMEDIUM stg{};
    if (SUCCEEDED(pDataObj->GetData(&fmtHdrop, &stg))) {
        if (stg.tymed == TYMED_HGLOBAL && stg.hGlobal) {
            auto hDrop = static_cast<HDROP>(stg.hGlobal);
            UINT count = DragQueryFileW(hDrop, 0xFFFFFFFF, nullptr, 0);
            for (UINT i = 0; i < count; ++i) {
                UINT len = DragQueryFileW(hDrop, i, nullptr, 0);
                if (len > 0) {
                    std::wstring path(len + 1, L'\0');
                    if (DragQueryFileW(hDrop, i, path.data(), len + 1) > 0) {
                        path.resize(len);
                        addName(path);
                    }
                }
            }
        }
        ReleaseStgMedium(&stg);
    }
}

void RecordDroppedDataObject(IDataObject* pDataObj,
                             bool updateBurstWindow,
                             ULONGLONG ttlMs,
                             PCWSTR reason) {
    std::vector<std::wstring> names;
    ExtractNamesFromDataObject(pDataObj, names);

    if (updateBurstWindow) {
        ULONGLONG now = GetTickCount64();
        std::lock_guard<std::mutex> lock(g_excludeMutex);
        g_lastAnyDesktopDropTick = now;
        if (names.empty()) {
            g_lastOpaqueDropTick = now;
        }
    }

    for (const auto& name : names) {
        MarkNameExcluded(name, ttlMs, reason, true);
    }
}

void ClearBackgroundContextMenuState() {
    std::lock_guard<std::mutex> lock(g_excludeMutex);
    g_lastContextMenuOnBackground = false;
    g_hasContextMenuPt = false;
    g_inDesktopContextMenu = false;
    g_contextMenuPendingClose = false;
    g_lastContextMenuTick = 0;
}

bool HasAnyMouseButtonDown(DWORD grfKeyState) {
    if ((grfKeyState & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON)) != 0) {
        return true;
    }
    return (GetAsyncKeyState(VK_LBUTTON) < 0) ||
           (GetAsyncKeyState(VK_RBUTTON) < 0) ||
           (GetAsyncKeyState(VK_MBUTTON) < 0);
}

void RecordDesktopDragEnterOrOver(IDropTarget* pThis,
                                  IDataObject* pDataObj,
                                  DWORD grfKeyState,
                                  bool isEnter) {
    if (!pThis || !IsKnownDesktopViewDropTarget(pThis)) {
        return;
    }
    bool hasMouseBtn =
        HasAnyMouseButtonDown(grfKeyState) ||
        (g_activeDragDropCount.load(std::memory_order_acquire) > 0);
    ULONGLONG now = GetTickCount64();
    std::lock_guard<std::mutex> lock(g_excludeMutex);
    if (hasMouseBtn) {
        g_activeDesktopDragTarget = pThis;
        if (isEnter) {
            g_activeDesktopDragDataObj = pDataObj;
        }
        g_activeDesktopDragTick = now;
        g_activeDesktopDragHasMouseBtn = true;
    } else if (isEnter && g_activeDesktopDragTarget == pThis) {
        g_activeDesktopDragTarget = nullptr;
        g_activeDesktopDragDataObj = nullptr;
        g_activeDesktopDragTick = 0;
        g_activeDesktopDragHasMouseBtn = false;
    }
}

void RecordDesktopDragLeave(IDropTarget* pThis) {
    if (!pThis) {
        return;
    }
    std::lock_guard<std::mutex> lock(g_excludeMutex);
    if (g_activeDesktopDragTarget == pThis) {
        g_activeDesktopDragTarget = nullptr;
        g_activeDesktopDragDataObj = nullptr;
        g_activeDesktopDragTick = 0;
        g_activeDesktopDragHasMouseBtn = false;
    }
}

bool ConsumeRealDesktopDragForDrop(IDropTarget* pThis, IDataObject* pDataObj) {
    bool inProcessDrag =
        g_activeDragDropCount.load(std::memory_order_acquire) > 0;
    ULONGLONG now = GetTickCount64();
    bool hasRealDragSession = false;
    {
        std::lock_guard<std::mutex> lock(g_excludeMutex);
        hasRealDragSession =
            g_activeDesktopDragHasMouseBtn &&
            g_activeDesktopDragTarget == pThis &&
            g_activeDesktopDragTick != 0 && now >= g_activeDesktopDragTick &&
            (now - g_activeDesktopDragTick) <= kActiveDragSessionTtlMs &&
            (g_activeDesktopDragDataObj == nullptr ||
             g_activeDesktopDragDataObj == pDataObj);
        if (g_activeDesktopDragTarget == pThis) {
            g_activeDesktopDragTarget = nullptr;
            g_activeDesktopDragDataObj = nullptr;
            g_activeDesktopDragTick = 0;
            g_activeDesktopDragHasMouseBtn = false;
        }
    }
    if (inProcessDrag || hasRealDragSession) {
        return true;
    }
    return false;
}

HRESULT HandleDragEnterHookSlot(size_t slot,
                                IDropTarget* pThis,
                                IDataObject* pDataObj,
                                DWORD grfKeyState,
                                POINTL pt,
                                DWORD* pdwEffect) {
    if (!g_unloading.load()) {
        RecordDesktopDragEnterOrOver(pThis, pDataObj, grfKeyState,
                                     /*isEnter=*/true);
    }
    return g_origDragEnterSlots[slot](pThis, pDataObj, grfKeyState, pt,
                                      pdwEffect);
}

HRESULT HandleDragOverHookSlot(size_t slot,
                               IDropTarget* pThis,
                               DWORD grfKeyState,
                               POINTL pt,
                               DWORD* pdwEffect) {
    if (!g_unloading.load()) {
        RecordDesktopDragEnterOrOver(pThis, nullptr, grfKeyState,
                                     /*isEnter=*/false);
    }
    return g_origDragOverSlots[slot](pThis, grfKeyState, pt, pdwEffect);
}

HRESULT HandleDragLeaveHookSlot(size_t slot, IDropTarget* pThis) {
    if (!g_unloading.load()) {
        RecordDesktopDragLeave(pThis);
    }
    return g_origDragLeaveSlots[slot](pThis);
}

HRESULT HandleDropHookSlot(size_t slot,
                           IDropTarget* pThis,
                           IDataObject* pDataObj,
                           DWORD grfKeyState,
                           POINTL pt,
                           DWORD* pdwEffect) {
    if (!g_unloading.load()) {
        bool isKnownViewTarget = IsKnownDesktopViewDropTarget(pThis);
        bool isDesktopDrop = IsDesktopDropInvocation(slot, pThis, pt);
        bool isRealDrag = ConsumeRealDesktopDragForDrop(pThis, pDataObj);
        if (isDesktopDrop && isRealDrag) {
            Wh_Log(L"Desktop IDropTarget::Drop[slot %zu] real drag at (%ld, %ld)",
                   slot, pt.x, pt.y);
            RecordDroppedDataObject(pDataObj, /*updateBurstWindow=*/true,
                                    kDropExcludeTtlMs, L"IDropTarget::Drop");
        } else if (isKnownViewTarget || isDesktopDrop ||
                   IsRecentBackgroundContextMenuActive()) {
            // Paste (Ctrl+V or right-click Paste) and programmatic
            // SHSimulateDrop invoke IDropTarget::Drop without a real mouse
            // drag session. Do not exclude these items, clear any stale drag
            // exclusions for the pasted filenames, and clear background
            // context-menu state so right-click Paste anchors immediately.
            std::vector<std::wstring> pastedNames;
            ExtractNamesFromDataObject(pDataObj, pastedNames);
            ClearExclusionsForNames(pastedNames);
            ClearBackgroundContextMenuState();
            Wh_Log(
                L"Desktop IDropTarget::Drop[slot %zu] treated as paste/simulated "
                L"drop at (%ld, %ld) (%zu item(s)); anchoring enabled",
                slot, pt.x, pt.y, pastedNames.size());
        }
    }
    return g_origDropSlots[slot](pThis, pDataObj, grfKeyState, pt, pdwEffect);
}

template <size_t Slot>
HRESULT STDMETHODCALLTYPE DragEnter_HookSlot(IDropTarget* pThis,
                                             IDataObject* pDataObj,
                                             DWORD grfKeyState,
                                             POINTL pt,
                                             DWORD* pdwEffect) {
    return HandleDragEnterHookSlot(Slot, pThis, pDataObj, grfKeyState, pt,
                                   pdwEffect);
}

template <size_t Slot>
HRESULT STDMETHODCALLTYPE DragOver_HookSlot(IDropTarget* pThis,
                                            DWORD grfKeyState,
                                            POINTL pt,
                                            DWORD* pdwEffect) {
    return HandleDragOverHookSlot(Slot, pThis, grfKeyState, pt, pdwEffect);
}

template <size_t Slot>
HRESULT STDMETHODCALLTYPE DragLeave_HookSlot(IDropTarget* pThis) {
    return HandleDragLeaveHookSlot(Slot, pThis);
}

template <size_t Slot>
HRESULT STDMETHODCALLTYPE Drop_HookSlot(IDropTarget* pThis,
                                        IDataObject* pDataObj,
                                        DWORD grfKeyState,
                                        POINTL pt,
                                        DWORD* pdwEffect) {
    return HandleDropHookSlot(Slot, pThis, pDataObj, grfKeyState, pt,
                              pdwEffect);
}

constexpr DragEnterFn kDragEnterHookThunks[kMaxDropHookSlots] = {
    DragEnter_HookSlot<0>,
    DragEnter_HookSlot<1>,
    DragEnter_HookSlot<2>,
    DragEnter_HookSlot<3>,
};

constexpr DragOverFn kDragOverHookThunks[kMaxDropHookSlots] = {
    DragOver_HookSlot<0>,
    DragOver_HookSlot<1>,
    DragOver_HookSlot<2>,
    DragOver_HookSlot<3>,
};

constexpr DragLeaveFn kDragLeaveHookThunks[kMaxDropHookSlots] = {
    DragLeave_HookSlot<0>,
    DragLeave_HookSlot<1>,
    DragLeave_HookSlot<2>,
    DragLeave_HookSlot<3>,
};

constexpr DropFn kDropHookThunks[kMaxDropHookSlots] = {
    Drop_HookSlot<0>,
    Drop_HookSlot<1>,
    Drop_HookSlot<2>,
    Drop_HookSlot<3>,
};

template <typename FnType>
bool RegisterUniqueVtblHook(void* targetAddr,
                            void* (&hookedAddrs)[kMaxDropHookSlots],
                            FnType (&origSlots)[kMaxDropHookSlots],
                            const FnType (&thunks)[kMaxDropHookSlots],
                            size_t& slotCount,
                            PCWSTR methodName,
                            PCWSTR label) {
    if (!targetAddr || slotCount >= kMaxDropHookSlots) {
        return false;
    }
    std::wstring modName;
    if (IsAddressInComProxyModule(targetAddr, &modName)) {
        return false;
    }
    for (size_t i = 0; i < slotCount; ++i) {
        if (hookedAddrs[i] == targetAddr) {
            return false;
        }
    }
    size_t slot = slotCount;
    auto targetFn = reinterpret_cast<FnType>(targetAddr);
    if (WindhawkUtils::SetFunctionHook(targetFn, thunks[slot],
                                       &origSlots[slot])) {
        hookedAddrs[slot] = targetAddr;
        slotCount++;
        Wh_Log(L"Hooked IDropTarget::%ls [%ls] in %ls at %p (slot %zu)",
               methodName, label, modName.c_str(), targetAddr, slot);
        return true;
    }
    return false;
}

bool RegisterUniqueDropHook(IDropTarget* pDropTarget,
                            PCWSTR label,
                            bool isDesktopViewDrop) {
    if (!pDropTarget || g_dropHookSlotCount >= kMaxDropHookSlots) {
        return false;
    }
    void** vtbl = *reinterpret_cast<void***>(pDropTarget);
    if (!vtbl) {
        return false;
    }

    bool anyHooked = false;
    if (isDesktopViewDrop) {
        if (RegisterUniqueVtblHook(vtbl[kVtblIdx_IDropTarget_DragEnter],
                                   g_hookedDragEnterAddrs, g_origDragEnterSlots,
                                   kDragEnterHookThunks,
                                   g_dragEnterHookSlotCount, L"DragEnter",
                                   label)) {
            anyHooked = true;
        }
        if (RegisterUniqueVtblHook(vtbl[kVtblIdx_IDropTarget_DragOver],
                                   g_hookedDragOverAddrs, g_origDragOverSlots,
                                   kDragOverHookThunks, g_dragOverHookSlotCount,
                                   L"DragOver", label)) {
            anyHooked = true;
        }
        if (RegisterUniqueVtblHook(vtbl[kVtblIdx_IDropTarget_DragLeave],
                                   g_hookedDragLeaveAddrs, g_origDragLeaveSlots,
                                   kDragLeaveHookThunks,
                                   g_dragLeaveHookSlotCount, L"DragLeave",
                                   label)) {
            anyHooked = true;
        }
    }

    void* targetAddr = vtbl[kVtblIdx_IDropTarget_Drop];
    if (!targetAddr) {
        return anyHooked;
    }

    std::wstring modName;
    if (IsAddressInComProxyModule(targetAddr, &modName)) {
        Wh_Log(L"Skip hooking COM proxy Drop for [%ls] in %ls (%p)", label,
               modName.c_str(), targetAddr);
        return anyHooked;
    }

    for (size_t i = 0; i < g_dropHookSlotCount; ++i) {
        if (g_hookedDropAddrs[i] == targetAddr) {
            if (isDesktopViewDrop) {
                g_dropHookIsDesktopView[i] = true;
                g_hasDesktopViewDropHook.store(true);
            }
            Wh_Log(L"Drop for [%ls] shares already-hooked addr %p (slot %zu)",
                   label, targetAddr, i);
            return anyHooked;
        }
    }

    size_t slot = g_dropHookSlotCount;
    auto targetDrop = reinterpret_cast<DropFn>(targetAddr);
    if (WindhawkUtils::SetFunctionHook(targetDrop, kDropHookThunks[slot],
                                       &g_origDropSlots[slot])) {
        g_hookedDropAddrs[slot] = targetAddr;
        g_dropHookIsDesktopView[slot] = isDesktopViewDrop;
        g_dropHookSlotCount++;
        if (isDesktopViewDrop) {
            g_hasDesktopViewDropHook.store(true);
        }
        Wh_Log(L"Hooked IDropTarget::Drop [%ls] in %ls at %p (slot %zu, view=%d)",
               label, modName.c_str(), targetAddr, slot,
               isDesktopViewDrop ? 1 : 0);
        return true;
    }
    return anyHooked;
}

class InFlightDragScope {
   public:
    explicit InFlightDragScope(IDataObject* pDataObj) {
        if (g_unloading.load()) {
            return;
        }
        g_activeDragDropCount.fetch_add(1, std::memory_order_acq_rel);
        counted_ = true;
        if (!pDataObj) {
            return;
        }
        ExtractNamesFromDataObject(pDataObj, rawNames_, /*allowHdrop=*/false);
        if (rawNames_.empty()) {
            return;
        }
        keys_.reserve(rawNames_.size());
        std::lock_guard<std::mutex> lock(g_excludeMutex);
        for (const auto& name : rawNames_) {
            std::wstring key = ToLower(name);
            if (!key.empty()) {
                g_inFlightDragNames[key]++;
                keys_.push_back(std::move(key));
            }
        }
    }

    ~InFlightDragScope() {
        if (counted_) {
            g_activeDragDropCount.fetch_sub(1, std::memory_order_acq_rel);
        }
        if (keys_.empty()) {
            return;
        }
        std::lock_guard<std::mutex> lock(g_excludeMutex);
        for (const auto& key : keys_) {
            auto it = g_inFlightDragNames.find(key);
            if (it != g_inFlightDragNames.end()) {
                if (--it->second <= 0) {
                    g_inFlightDragNames.erase(it);
                }
            }
        }
    }

    void CommitDropped(bool droppedOnDesktop, PCWSTR sourceLabel) const {
        if (!droppedOnDesktop) {
            return;
        }
        {
            ULONGLONG now = GetTickCount64();
            std::lock_guard<std::mutex> lock(g_excludeMutex);
            g_lastAnyDesktopDropTick = now;
            if (rawNames_.empty()) {
                g_lastOpaqueDropTick = now;
            }
        }
        for (const auto& name : rawNames_) {
            MarkNameExcluded(name, kDropExcludeTtlMs, sourceLabel, true);
        }
    }

   private:
    bool counted_ = false;
    std::vector<std::wstring> rawNames_;
    std::vector<std::wstring> keys_;
};

HRESULT WINAPI DoDragDrop_Hook(IDataObject* pDataObj,
                               IDropSource* pDropSource,
                               DWORD dwOKEffects,
                               DWORD* pdwEffect) {
    InFlightDragScope scope(pDataObj);
    HRESULT hr = g_origDoDragDrop(pDataObj, pDropSource, dwOKEffects, pdwEffect);
    if (!g_unloading.load() && hr == DRAGDROP_S_DROP &&
        (!pdwEffect || *pdwEffect != DROPEFFECT_NONE)) {
        POINT pt{};
        GetCursorPos(&pt);
        bool onDesktop = IsPointOverDesktop(pt);
        Wh_Log(L"DoDragDrop completed (DRAGDROP_S_DROP, onDesktop=%d, pt=%ld,%ld)",
               onDesktop ? 1 : 0, pt.x, pt.y);
        scope.CommitDropped(onDesktop, L"DoDragDrop");
    }
    return hr;
}

HRESULT WINAPI SHDoDragDrop_Hook(HWND hwnd,
                                 IDataObject* pdtobj,
                                 IDropSource* pdsrc,
                                 DWORD dwEffect,
                                 DWORD* pdwEffect) {
    InFlightDragScope scope(pdtobj);
    HRESULT hr = g_origSHDoDragDrop(hwnd, pdtobj, pdsrc, dwEffect, pdwEffect);
    if (!g_unloading.load() && hr == DRAGDROP_S_DROP &&
        (!pdwEffect || *pdwEffect != DROPEFFECT_NONE)) {
        POINT pt{};
        GetCursorPos(&pt);
        bool onDesktop = IsPointOverDesktop(pt);
        Wh_Log(
            L"SHDoDragDrop completed (DRAGDROP_S_DROP, onDesktop=%d, pt=%ld,%ld)",
            onDesktop ? 1 : 0, pt.x, pt.y);
        scope.CommitDropped(onDesktop, L"SHDoDragDrop");
    }
    return hr;
}

void InstallProcessDragDropHooks() {
    if (HMODULE hOle32 = GetModuleHandleW(L"ole32.dll")) {
        auto pDoDragDrop = reinterpret_cast<DoDragDropFn>(
            GetProcAddress(hOle32, "DoDragDrop"));
        if (pDoDragDrop &&
            WindhawkUtils::SetFunctionHook(pDoDragDrop, DoDragDrop_Hook,
                                           &g_origDoDragDrop)) {
            Wh_Log(L"Hooked ole32!DoDragDrop at %p", pDoDragDrop);
        }
    }
    if (HMODULE hShell32 = GetModuleHandleW(L"shell32.dll")) {
        auto pSHDoDragDrop = reinterpret_cast<SHDoDragDropFn>(
            GetProcAddress(hShell32, "SHDoDragDrop"));
        if (pSHDoDragDrop &&
            WindhawkUtils::SetFunctionHook(pSHDoDragDrop, SHDoDragDrop_Hook,
                                           &g_origSHDoDragDrop)) {
            Wh_Log(L"Hooked shell32!SHDoDragDrop at %p", pSHDoDragDrop);
        }
    }
}

bool ShouldExcludeShellEditItem(const std::wstring& rawName) {
    if (IsRecentBackgroundContextMenuActive()) {
        return true;
    }
    DWORD desktopTid = g_desktopThreadId.load();
    if (desktopTid != 0 && GetCurrentThreadId() == desktopTid) {
        std::wstring key = ToLower(ExtractFileNameFromPath(rawName));
        if (!key.empty() && g_knownItems.find(key) != g_knownItems.end()) {
            return true;
        }
    }
    return false;
}

HRESULT STDMETHODCALLTYPE SelectAndPositionItems_Hook(
    IFolderView* pThis,
    UINT cidl,
    PCUITEMID_CHILD_ARRAY apidl,
    POINT* apt,
    DWORD dwFlags) {
    bool anchorBeforeEdit = false;
    bool stripPositionFlag = false;
    if (!g_unloading.load() && !g_inSelfPositioning &&
        IsDesktopComObject(pThis)) {
        bool isShellEdit = (dwFlags & SVSI_EDIT) != 0;
        bool isExplicitPos =
            ((dwFlags & SVSI_POSITIONITEM) != 0) && (apt != nullptr);
        if ((isShellEdit || isExplicitPos) && cidl > 0 && apidl != nullptr) {
            ComPtr<IShellFolder> spFolder;
            if (SUCCEEDED(pThis->GetFolder(IID_PPV_ARGS(spFolder.Put()))) &&
                spFolder) {
                bool anyExcludedPos = false;
                for (UINT i = 0; i < cidl; ++i) {
                    std::wstring name = GetPidlItemName(spFolder.Get(), apidl[i]);
                    if (name.empty()) {
                        continue;
                    }
                    std::wstring keyLower = ToLower(ExtractFileNameFromPath(name));
                    bool excludeExplicit =
                        isExplicitPos &&
                        ShouldExcludeExplicitShellPosition(&apt[i], keyLower);
                    if (excludeExplicit) {
                        anyExcludedPos = true;
                    }
                    if (!isShellEdit && !excludeExplicit) {
                        continue;
                    }
                    bool excludeEdit =
                        isShellEdit && ShouldExcludeShellEditItem(name);
                    if (excludeEdit || excludeExplicit) {
                        MarkNameExcluded(
                            name, kShellExplicitExcludeTtlMs,
                            excludeEdit ? L"SelectAndPositionItems(SVSI_EDIT)"
                                        : L"SelectAndPositionItems(ExplicitPos)");
                    } else if (isShellEdit) {
                        anchorBeforeEdit = true;
                    }
                }
                if (anchorBeforeEdit && isExplicitPos && !anyExcludedPos) {
                    stripPositionFlag = true;
                }
            }
        }
    }
    if (anchorBeforeEdit) {
        SyncNewItemsBeforeInlineEdit();
        if (stripPositionFlag) {
            dwFlags &= ~static_cast<DWORD>(SVSI_POSITIONITEM);
            apt = nullptr;
        }
    }
    return g_origSelectAndPositionItems(pThis, cidl, apidl, apt, dwFlags);
}

HRESULT STDMETHODCALLTYPE SelectAndPositionItem_Hook(IShellView2* pThis,
                                                     PCUITEMID_CHILD pidlItem,
                                                     UINT uFlags,
                                                     POINT* ppt) {
    bool anchorBeforeEdit = false;
    bool stripPositionFlag = false;
    if (!g_unloading.load() && !g_inSelfPositioning &&
        IsDesktopComObject(pThis)) {
        bool isShellEdit = (uFlags & SVSI_EDIT) != 0;
        bool isExplicitPos =
            ((uFlags & SVSI_POSITIONITEM) != 0) && (ppt != nullptr);
        if ((isShellEdit || isExplicitPos) && pidlItem != nullptr) {
            ComPtr<IFolderView> spFv;
            ComPtr<IShellFolder> spFolder;
            if (SUCCEEDED(pThis->QueryInterface(IID_PPV_ARGS(spFv.Put()))) &&
                spFv &&
                SUCCEEDED(spFv->GetFolder(IID_PPV_ARGS(spFolder.Put()))) &&
                spFolder) {
                std::wstring name = GetPidlItemName(spFolder.Get(), pidlItem);
                if (!name.empty()) {
                    std::wstring keyLower =
                        ToLower(ExtractFileNameFromPath(name));
                    bool excludeExplicit =
                        isExplicitPos &&
                        ShouldExcludeExplicitShellPosition(ppt, keyLower);
                    bool excludeEdit =
                        isShellEdit && ShouldExcludeShellEditItem(name);
                    if (excludeEdit || excludeExplicit) {
                        MarkNameExcluded(
                            name, kShellExplicitExcludeTtlMs,
                            excludeEdit ? L"SelectAndPositionItem(SVSI_EDIT)"
                                        : L"SelectAndPositionItem(ExplicitPos)");
                    } else if (isShellEdit) {
                        anchorBeforeEdit = true;
                        if (isExplicitPos) {
                            stripPositionFlag = true;
                        }
                    }
                }
            }
        }
    }
    if (anchorBeforeEdit) {
        SyncNewItemsBeforeInlineEdit();
        if (stripPositionFlag) {
            uFlags &= ~static_cast<UINT>(SVSI_POSITIONITEM);
            ppt = nullptr;
        }
    }
    return g_origSelectAndPositionItem(pThis, pidlItem, uFlags, ppt);
}

void ClearPendingReedit() {
    HWND hMsg = g_hMsgWnd.load();
    if (hMsg) {
        KillTimer(hMsg, kTimerReeditFallback);
    }
    if (g_pendingReeditPidl) {
        CoTaskMemFree(g_pendingReeditPidl);
        g_pendingReeditPidl = nullptr;
    }
    if (g_pendingReeditFallbackPidl) {
        CoTaskMemFree(g_pendingReeditFallbackPidl);
        g_pendingReeditFallbackPidl = nullptr;
    }
    g_pendingReeditPos = {};
    g_pendingReeditHasPos = false;
    g_pendingReeditItemKeyLower.clear();
    g_pendingReeditExpireTick = 0;
}

void TriggerPendingReedit(PCUITEMID_CHILD pidl,
                          const std::wstring& keyLower,
                          bool hasPos,
                          POINT targetPos) {
    if (!pidl || g_unloading.load()) {
        ClearPendingReedit();
        return;
    }
    PITEMID_CHILD cloned = ILCloneChild(pidl);
    if (!cloned) {
        ClearPendingReedit();
        return;
    }
    std::wstring keyCopy = keyLower;
    ClearPendingReedit();

    HWND hMsg = g_hMsgWnd.load();
    if (!hMsg || g_unloading.load()) {
        CoTaskMemFree(cloned);
        return;
    }

    g_pendingReeditPidl = cloned;
    g_pendingReeditPos = targetPos;
    g_pendingReeditHasPos = hasPos;
    g_reeditSuppressKeyLower = std::move(keyCopy);
    g_reeditSuppressExpireTick = GetTickCount64() + 2000;
    if (!PostMessageW(hMsg, WM_APP_REEDIT_ITEM, 0, 0)) {
        CoTaskMemFree(g_pendingReeditPidl);
        g_pendingReeditPidl = nullptr;
        g_pendingReeditPos = {};
        g_pendingReeditHasPos = false;
    }
}

void TriggerPendingReeditFallbackIfActive() {
    if (g_pendingReeditItemKeyLower.empty()) {
        return;
    }
    PITEMID_CHILD fallbackPidl = g_pendingReeditFallbackPidl;
    g_pendingReeditFallbackPidl = nullptr;
    std::wstring keyCopy = g_pendingReeditItemKeyLower;
    ClearPendingReedit();

    if (!fallbackPidl || g_unloading.load()) {
        if (fallbackPidl) {
            CoTaskMemFree(fallbackPidl);
        }
        return;
    }

    HWND hMsg = g_hMsgWnd.load();
    if (!hMsg) {
        CoTaskMemFree(fallbackPidl);
        return;
    }

    g_pendingReeditPidl = fallbackPidl;
    g_pendingReeditPos = {};
    g_pendingReeditHasPos = false;
    g_reeditSuppressKeyLower = keyCopy;
    g_reeditSuppressExpireTick = GetTickCount64() + 2000;
    Wh_Log(L"Re-opening label edit in place for [%ls] (fallback)",
           keyCopy.c_str());
    if (!PostMessageW(hMsg, WM_APP_REEDIT_ITEM, 0, 0)) {
        CoTaskMemFree(g_pendingReeditPidl);
        g_pendingReeditPidl = nullptr;
    }
}

HRESULT STDMETHODCALLTYPE ShellViewSelectItem_Hook(IShellView* pThis,
                                                   PCUITEMID_CHILD pidlItem,
                                                   SVSIF uFlags) {
    bool anchorBeforeEdit = false;
    if (!g_unloading.load() && !g_inSelfPositioning &&
        IsDesktopComObject(pThis) && ((uFlags & SVSI_EDIT) != 0) &&
        pidlItem != nullptr) {
        ComPtr<IFolderView> spFv;
        ComPtr<IShellFolder> spFolder;
        if (SUCCEEDED(pThis->QueryInterface(IID_PPV_ARGS(spFv.Put()))) &&
            spFv &&
            SUCCEEDED(spFv->GetFolder(IID_PPV_ARGS(spFolder.Put()))) &&
            spFolder) {
            std::wstring name = GetPidlItemName(spFolder.Get(), pidlItem);
            if (!name.empty()) {
                if (ShouldExcludeShellEditItem(name)) {
                    MarkNameExcluded(name, kShellExplicitExcludeTtlMs,
                                     L"IShellView::SelectItem(SVSI_EDIT)");
                } else {
                    anchorBeforeEdit = true;
                }
            }
        }
    }
    if (anchorBeforeEdit) {
        SyncNewItemsBeforeInlineEdit();
    }
    return g_origShellViewSelectItem(pThis, pidlItem, uFlags);
}

HRESULT STDMETHODCALLTYPE ShellViewRefresh_Hook(IShellView* pThis) {
    if (!g_unloading.load() && IsDesktopComObject(pThis)) {
        Wh_Log(L"Desktop IShellView::Refresh intercepted");
        ExtendAnchoredGuardsForRefresh();
        g_pidlMetaCache.clear();
        MarkDesktopViewRefresh();
        struct ScopedRefreshFlag {
            bool prev = false;
            ScopedRefreshFlag() : prev(g_inViewRefresh) {
                g_inViewRefresh = true;
            }
            ~ScopedRefreshFlag() {
                g_inViewRefresh = prev;
                MarkDesktopViewRefresh();
                if (!g_recentAnchoredGuards.empty()) {
                    ScheduleDesktopSync(kViewRefreshRetryMs);
                }
            }
        } guard;
        return g_origShellViewRefresh(pThis);
    }
    return g_origShellViewRefresh(pThis);
}

bool InstallDesktopComHooks(IShellView* pView,
                            HWND hDefView,
                            HWND hListView,
                            bool allowRebind = false) {
    if (!allowRebind && g_comHooksInstalled.load()) {
        return false;
    }

    bool anyNewHookRegistered = false;

    // 1. Direct in-process IDropTarget registered on desktop SysListView32
    //    (e.g. CListViewHost) and SHELLDLL_DefView via RegisterDragDrop.
    if (hListView) {
        auto* pLvDrop = reinterpret_cast<IDropTarget*>(
            GetPropW(hListView, L"OleDropTargetInterface"));
        if (pLvDrop) {
            g_lvDropTargetPtr.store(pLvDrop);
            if (RegisterUniqueDropHook(pLvDrop, L"SysListView32.OleDropTarget",
                                       /*isDesktopViewDrop=*/true)) {
                anyNewHookRegistered = true;
            }
        }
    }
    if (hDefView) {
        auto* pDefDrop = reinterpret_cast<IDropTarget*>(
            GetPropW(hDefView, L"OleDropTargetInterface"));
        if (pDefDrop) {
            g_defViewDropTargetPtr.store(pDefDrop);
            if (RegisterUniqueDropHook(pDefDrop, L"DefView.OleDropTarget",
                                       /*isDesktopViewDrop=*/true)) {
                anyNewHookRegistered = true;
            }
        }
    }

    // 2. IShellView::QueryInterface(IID_IDropTarget) if not a COM proxy.
    if (pView) {
        ComPtr<IDropTarget> spDropTarget;
        if (SUCCEEDED(pView->QueryInterface(IID_PPV_ARGS(spDropTarget.Put()))) &&
            spDropTarget) {
            g_desktopDropTargetPtr.store(spDropTarget.Get());
            if (RegisterUniqueDropHook(spDropTarget.Get(),
                                       L"DesktopView.IDropTarget",
                                       /*isDesktopViewDrop=*/true)) {
                anyNewHookRegistered = true;
            }
        }
    }

    // 3. Desktop ShellFolder drop target (CDesktopFolder / CFSDropTarget) via
    //    SHGetDesktopFolder()->CreateViewObject. Always hook it alongside the
    //    desktop view drop target so Paste (Ctrl+V / right-click Paste) routed
    //    directly through CFSDropTarget::Drop also clears context-menu / stale
    //    exclusion state, while IsDesktopDropInvocation still rejects it as a
    //    real desktop drag when a view drop hook is installed.
    {
        ComPtr<IShellFolder> spDeskFolder;
        if (SUCCEEDED(SHGetDesktopFolder(spDeskFolder.Put())) && spDeskFolder) {
            ComPtr<IDropTarget> spFolderDrop;
            if (SUCCEEDED(spDeskFolder->CreateViewObject(
                    hDefView, IID_PPV_ARGS(spFolderDrop.Put()))) &&
                spFolderDrop) {
                if (RegisterUniqueDropHook(spFolderDrop.Get(),
                                           L"DesktopFolder.CreateViewObject",
                                           /*isDesktopViewDrop=*/false)) {
                    anyNewHookRegistered = true;
                }
            }
        }
    }

    if (pView) {
        // 4. IFolderView::SelectAndPositionItems (skip COM proxy stubs).
        if (!g_origSelectAndPositionItems) {
            ComPtr<IFolderView> spFolderView;
            if (SUCCEEDED(
                    pView->QueryInterface(IID_PPV_ARGS(spFolderView.Put()))) &&
                spFolderView) {
                void** vtbl = *reinterpret_cast<void***>(spFolderView.Get());
                void* targetAddr =
                    vtbl[kVtblIdx_IFolderView_SelectAndPositionItems];
                std::wstring modName;
                if (targetAddr &&
                    !IsAddressInComProxyModule(targetAddr, &modName)) {
                    auto targetPosItems =
                        reinterpret_cast<SelectAndPositionItemsFn>(targetAddr);
                    if (WindhawkUtils::SetFunctionHook(
                            targetPosItems, SelectAndPositionItems_Hook,
                            &g_origSelectAndPositionItems)) {
                        Wh_Log(
                            L"Hooked IFolderView::SelectAndPositionItems in "
                            L"%ls at %p",
                            modName.c_str(), targetAddr);
                        anyNewHookRegistered = true;
                    }
                }
            }
        }

        // 5. IShellView2::SelectAndPositionItem (skip COM proxy stubs).
        if (!g_origSelectAndPositionItem) {
            ComPtr<IShellView2> spShellView2;
            if (SUCCEEDED(
                    pView->QueryInterface(IID_PPV_ARGS(spShellView2.Put()))) &&
                spShellView2) {
                void** vtbl = *reinterpret_cast<void***>(spShellView2.Get());
                void* targetAddr =
                    vtbl[kVtblIdx_IShellView2_SelectAndPositionItem];
                std::wstring modName;
                if (targetAddr &&
                    !IsAddressInComProxyModule(targetAddr, &modName)) {
                    auto targetPosItem =
                        reinterpret_cast<SelectAndPositionItemFn>(targetAddr);
                    if (WindhawkUtils::SetFunctionHook(
                            targetPosItem, SelectAndPositionItem_Hook,
                            &g_origSelectAndPositionItem)) {
                        Wh_Log(
                            L"Hooked IShellView2::SelectAndPositionItem in %ls "
                            L"at %p",
                            modName.c_str(), targetAddr);
                        anyNewHookRegistered = true;
                    }
                }
            }
        }
        // 6. IShellView::Refresh (detect right-click Refresh / F5 view resets).
        if (!g_origShellViewRefresh) {
            void** vtbl = *reinterpret_cast<void***>(pView);
            void* targetAddr =
                vtbl ? vtbl[kVtblIdx_IShellView_Refresh] : nullptr;
            std::wstring modName;
            if (targetAddr && !IsAddressInComProxyModule(targetAddr, &modName)) {
                auto targetRefresh =
                    reinterpret_cast<ShellViewRefreshFn>(targetAddr);
                if (WindhawkUtils::SetFunctionHook(targetRefresh,
                                                   ShellViewRefresh_Hook,
                                                   &g_origShellViewRefresh)) {
                    Wh_Log(L"Hooked IShellView::Refresh in %ls at %p",
                           modName.c_str(), targetAddr);
                    anyNewHookRegistered = true;
                }
            }
        }
        // 7. IShellView::SelectItem (intercept SVSI_EDIT invoked via
        //    IShellView directly, e.g. Win11 Compress / SendTo zipfldr).
        if (!g_origShellViewSelectItem) {
            void** vtbl = *reinterpret_cast<void***>(pView);
            void* targetAddr =
                vtbl ? vtbl[kVtblIdx_IShellView_SelectItem] : nullptr;
            std::wstring modName;
            if (targetAddr && !IsAddressInComProxyModule(targetAddr, &modName)) {
                auto targetSelectItem =
                    reinterpret_cast<ShellViewSelectItemFn>(targetAddr);
                if (WindhawkUtils::SetFunctionHook(
                        targetSelectItem, ShellViewSelectItem_Hook,
                        &g_origShellViewSelectItem)) {
                    Wh_Log(L"Hooked IShellView::SelectItem in %ls at %p",
                           modName.c_str(), targetAddr);
                    anyNewHookRegistered = true;
                }
            }
        }
    }

    if (anyNewHookRegistered) {
        g_comHooksInstalled.store(true);
    }
    return anyNewHookRegistered;
}

// ============================================================================
// Desktop Grid Geometry & Column Anchor Layout Engine
// ============================================================================

void FreeDesktopItems(std::vector<DesktopItemInfo>& items) {
    for (auto& item : items) {
        if (item.pidl) {
            CoTaskMemFree(item.pidl);
            item.pidl = nullptr;
        }
    }
    items.clear();
}

std::string MakePidlCacheKey(PCUITEMID_CHILD pidl) {
    if (!pidl) {
        return {};
    }
    UINT size = ILGetSize(pidl);
    if (size <= sizeof(USHORT)) {
        return {};
    }
    return std::string(reinterpret_cast<const char*>(pidl), size);
}

bool EnumerateDesktopItems(IFolderView2* pFolderView2,
                           std::vector<DesktopItemInfo>& outItems) {
    FreeDesktopItems(outItems);
    if (!pFolderView2) {
        return false;
    }

    IShellFolder* pFolder = nullptr;
    ComPtr<IShellFolder> spFolderLocal;
    if (pFolderView2 == g_cachedFolderView2.Get() && g_cachedDesktopFolder) {
        pFolder = g_cachedDesktopFolder.Get();
    } else {
        if (FAILED(pFolderView2->GetFolder(IID_PPV_ARGS(spFolderLocal.Put()))) ||
            !spFolderLocal) {
            return false;
        }
        pFolder = spFolderLocal.Get();
    }

    int count = 0;
    if (FAILED(pFolderView2->ItemCount(SVGIO_ALLVIEW, &count)) || count < 0) {
        return false;
    }

    outItems.reserve(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) {
        PITEMID_CHILD pidl = nullptr;
        if (FAILED(pFolderView2->Item(i, &pidl)) || !pidl) {
            continue;
        }

        POINT pt{};
        bool hasPos = SUCCEEDED(pFolderView2->GetItemPosition(pidl, &pt));

        std::string pidlKey = MakePidlCacheKey(pidl);
        auto cacheIt =
            !pidlKey.empty() ? g_pidlMetaCache.find(pidlKey) : g_pidlMetaCache.end();

        if (cacheIt != g_pidlMetaCache.end()) {
            const CachedPidlMeta& meta = cacheIt->second;
            DesktopItemInfo info;
            info.key = meta.key;
            info.displayName = meta.displayName;
            info.fullPath = meta.fullPath;
            info.pos = pt;
            info.hasPos = hasPos;
            info.isFileSystem = meta.isFileSystem;
            info.isDirectory = meta.isDirectory;
            info.viewIndex = i;
            info.pidl = pidl;
            outItems.push_back(std::move(info));
            continue;
        }

        std::wstring name = GetPidlItemName(pFolder, pidl);
        if (name.empty()) {
            CoTaskMemFree(pidl);
            continue;
        }
        std::wstring key = ToLower(name);

        SFGAOF attrs = SFGAO_FILESYSTEM | SFGAO_FOLDER | SFGAO_STREAM;
        PCUITEMID_CHILD pidlConst = pidl;
        bool isFs = (key.rfind(L"::{", 0) != 0);
        bool isDir = false;
        if (isFs &&
            SUCCEEDED(pFolder->GetAttributesOf(1, &pidlConst, &attrs))) {
            isFs = (attrs & SFGAO_FILESYSTEM) != 0;
            isDir = isFs && ((attrs & SFGAO_FOLDER) != 0) &&
                    ((attrs & SFGAO_STREAM) == 0);
        }

        std::wstring fullPath;
        if (isFs) {
            STRRET srFull{};
            if (SUCCEEDED(pFolder->GetDisplayNameOf(pidl, SHGDN_FORPARSING,
                                                    &srFull))) {
                WCHAR pathBuf[MAX_PATH * 2] = {};
                if (SUCCEEDED(StrRetToBufW(&srFull, pidl, pathBuf,
                                           ARRAYSIZE(pathBuf))) &&
                    pathBuf[0] != L'\0') {
                    fullPath = pathBuf;
                }
            }
        }

        if (!pidlKey.empty()) {
            g_pidlMetaCache.emplace(
                std::move(pidlKey),
                CachedPidlMeta{key, name, fullPath, isFs, isDir});
        }

        DesktopItemInfo info;
        info.key = std::move(key);
        info.displayName = std::move(name);
        info.fullPath = std::move(fullPath);
        info.pos = pt;
        info.hasPos = hasPos;
        info.isFileSystem = isFs;
        info.isDirectory = isDir;
        info.viewIndex = i;
        info.pidl = pidl;
        outItems.push_back(std::move(info));
    }

    // Periodically prune stale entries from deleted/renamed PIDLs.
    if (g_pidlMetaCache.size() > outItems.size() * 2 + 64) {
        std::unordered_map<std::string, CachedPidlMeta> compacted;
        compacted.reserve(outItems.size());
        for (const auto& item : outItems) {
            std::string pidlKey = MakePidlCacheKey(item.pidl);
            if (!pidlKey.empty()) {
                auto it = g_pidlMetaCache.find(pidlKey);
                if (it != g_pidlMetaCache.end()) {
                    compacted.emplace(std::move(pidlKey), std::move(it->second));
                }
            }
        }
        g_pidlMetaCache.swap(compacted);
    }

    return true;
}

RECT GetPrimaryDesktopWorkAreaInListViewCoords(HWND hListView) {
    // 1. Try SysListView32 work areas directly (already in ListView client
    //    coordinates and already adjusted for the taskbar).
    if (hListView && IsWindow(hListView)) {
        UINT nWork = 0;
        SendMessageW(hListView, LVM_GETNUMBEROFWORKAREAS, 0,
                     reinterpret_cast<LPARAM>(&nWork));
        if (nWork > 0 && nWork <= 16) {
            std::vector<RECT> areas(nWork);
            SendMessageW(hListView, LVM_GETWORKAREAS, nWork,
                         reinterpret_cast<LPARAM>(areas.data()));
            // Prefer the work area corresponding to the primary monitor.
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            HMONITOR hPrimary = MonitorFromPoint(POINT{0, 0},
                                                 MONITOR_DEFAULTTOPRIMARY);
            RECT primaryClient{};
            bool hasPrimary = false;
            if (hPrimary && GetMonitorInfoW(hPrimary, &mi)) {
                primaryClient = mi.rcWork;
                MapWindowPoints(nullptr, hListView,
                                reinterpret_cast<LPPOINT>(&primaryClient), 2);
                hasPrimary = true;
            }
            if (hasPrimary) {
                for (const RECT& rc : areas) {
                    if (rc.right > rc.left && rc.bottom > rc.top) {
                        RECT inter{};
                        if (IntersectRect(&inter, &rc, &primaryClient)) {
                            return rc;
                        }
                    }
                }
            }
            for (const RECT& rc : areas) {
                if (rc.right > rc.left && rc.bottom > rc.top) {
                    return rc;
                }
            }
        }
    }

    // 2. Fallback to primary monitor work area mapped into ListView client.
    RECT rcWork{};
    HMONITOR hPrimary = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (hPrimary && GetMonitorInfoW(hPrimary, &mi)) {
        rcWork = mi.rcWork;
    } else {
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &rcWork, 0);
    }

    if (hListView && IsWindow(hListView)) {
        MapWindowPoints(nullptr, hListView, reinterpret_cast<LPPOINT>(&rcWork),
                        2);
    }
    return rcWork;
}

DesktopGridMetrics ComputeDesktopGridMetrics(
    IFolderView2* pFolderView2,
    HWND hListView,
    const std::vector<POINT>& calibrationPositions) {
    DesktopGridMetrics grid{};
    if (!pFolderView2) {
        return grid;
    }

    POINT spacing{};
    if (FAILED(pFolderView2->GetSpacing(&spacing)) || spacing.x <= 0 ||
        spacing.y <= 0) {
        if (hListView && IsWindow(hListView)) {
            DWORD lvSpacing = static_cast<DWORD>(
                SendMessageW(hListView, LVM_GETITEMSPACING, FALSE, 0));
            spacing.x = LOWORD(lvSpacing);
            spacing.y = HIWORD(lvSpacing);
        }
        if (spacing.x <= 0 || spacing.y <= 0) {
            pFolderView2->GetDefaultSpacing(&spacing);
        }
    }

    if (spacing.x <= 0 || spacing.y <= 0) {
        return grid;
    }

    grid.cellW = spacing.x;
    grid.cellH = spacing.y;
    g_lastGridCellW.store(grid.cellW, std::memory_order_relaxed);
    g_lastGridCellH.store(grid.cellH, std::memory_order_relaxed);
    grid.workArea = GetPrimaryDesktopWorkAreaInListViewCoords(hListView);

    long workW = grid.workArea.right - grid.workArea.left;
    long workH = grid.workArea.bottom - grid.workArea.top;
    if (workW < grid.cellW || workH < grid.cellH) {
        return grid;
    }

    int rawCols = std::max(1, static_cast<int>(workW / grid.cellW));
    int rawRows = std::max(1, static_cast<int>(workH / grid.cellH));

    // Calibrate grid origin (originX, originY) from existing desktop icons
    // inside this work area using modal modulo offset.
    std::map<int, int> remXFreq;
    std::map<int, int> remYFreq;
    for (const POINT& pos : calibrationPositions) {
        if (pos.x < grid.workArea.left || pos.x >= grid.workArea.right ||
            pos.y < grid.workArea.top || pos.y >= grid.workArea.bottom) {
            continue;
        }
        int rx = static_cast<int>(pos.x - grid.workArea.left) % grid.cellW;
        int ry = static_cast<int>(pos.y - grid.workArea.top) % grid.cellH;
        if (rx < 0) rx += grid.cellW;
        if (ry < 0) ry += grid.cellH;
        remXFreq[rx]++;
        remYFreq[ry]++;
    }

    auto pickMode = [](const std::map<int, int>& freq, int fallback) -> int {
        int bestKey = fallback;
        int bestCount = 0;
        for (const auto& [k, c] : freq) {
            if (c > bestCount) {
                bestCount = c;
                bestKey = k;
            }
        }
        return bestKey;
    };

    int defaultMarginX =
        static_cast<int>((workW - static_cast<long>(rawCols) * grid.cellW) / 2);
    int defaultMarginY =
        static_cast<int>((workH - static_cast<long>(rawRows) * grid.cellH) / 2);
    defaultMarginX = std::clamp(defaultMarginX, 0, grid.cellW - 1);
    defaultMarginY = std::clamp(defaultMarginY, 0, grid.cellH - 1);

    int offsetX = pickMode(remXFreq, defaultMarginX);
    int offsetY = pickMode(remYFreq, defaultMarginY);

    grid.originX = static_cast<int>(grid.workArea.left) + offsetX;
    grid.originY = static_cast<int>(grid.workArea.top) + offsetY;

    // Recompute exact fitting column and row counts from the calibrated origin.
    long availW = grid.workArea.right - grid.originX;
    long availH = grid.workArea.bottom - grid.originY;
    grid.totalCols = std::max(1, static_cast<int>((availW + 4) / grid.cellW));
    grid.gridRows = std::max(1, static_cast<int>((availH + 4) / grid.cellH));

    // Ensure the rightmost column's center stays inside the work area.
    while (grid.totalCols > 1 &&
           grid.originX + (grid.totalCols - 1) * grid.cellW + grid.cellW / 2 >
               grid.workArea.right) {
        grid.totalCols--;
    }
    while (grid.gridRows > 1 &&
           grid.originY + (grid.gridRows - 1) * grid.cellH + grid.cellH / 2 >
               grid.workArea.bottom) {
        grid.gridRows--;
    }

    grid.valid = true;
    return grid;
}

std::vector<int> BuildColumnSearchOrder(int anchorColumn,
                                        int overflowDirection,
                                        int totalCols) {
    int normalizedCol = (anchorColumn == 0) ? 1 : anchorColumn;
    int targetIdx = 0;
    if (normalizedCol > 0) {
        targetIdx = std::clamp(normalizedCol - 1, 0, totalCols - 1);
    } else {
        targetIdx = std::clamp(totalCols + normalizedCol, 0, totalCols - 1);
    }

    // Requirement 3:
    // - Leftmost column (1 or index 0): default rightward (+1)
    // - Rightmost column (-1 or index totalCols-1): default leftward (-1)
    // - Otherwise follow user setting (1 = right, -1 = left)
    int primaryDir = (overflowDirection < 0) ? -1 : 1;
    if (normalizedCol == 1 || targetIdx == 0) {
        primaryDir = 1;
    } else if (normalizedCol == -1 || targetIdx == totalCols - 1) {
        primaryDir = -1;
    }

    std::vector<int> order;
    order.reserve(static_cast<size_t>(totalCols));
    order.push_back(targetIdx);

    // Search primary direction to the desktop edge.
    for (int c = targetIdx + primaryDir; c >= 0 && c < totalCols;
         c += primaryDir) {
        order.push_back(c);
    }

    // Fallback to the opposite direction if primary side is completely full.
    for (int c = targetIdx - primaryDir; c >= 0 && c < totalCols;
         c -= primaryDir) {
        order.push_back(c);
    }

    return order;
}

std::optional<POINT> FindNextAvailableSlot(
    const DesktopGridMetrics& grid,
    const ModSettings& settings,
    const std::vector<POINT>& occupiedPositions) {
    if (!grid.valid) {
        return std::nullopt;
    }

    bool hasCapLimit = settings.columnCapacity > 0;
    int effectiveRows = grid.gridRows;
    if (hasCapLimit) {
        effectiveRows = std::min(settings.columnCapacity, grid.gridRows);
    }
    if (effectiveRows < 1) {
        effectiveRows = 1;
    }

    std::vector<int> colOrder = BuildColumnSearchOrder(
        settings.anchorColumn, settings.overflowDirection, grid.totalCols);

    int collideThreshX = std::max(1, (grid.cellW * 6) / 10);
    int collideThreshY = std::max(1, (grid.cellH * 6) / 10);

    for (int col : colOrder) {
        int slotX = grid.originX + col * grid.cellW;
        if (!hasCapLimit) {
            for (int row = 0; row < effectiveRows; ++row) {
                int slotY = grid.originY + row * grid.cellH;
                bool occupied = false;
                for (const POINT& pt : occupiedPositions) {
                    if (std::abs(pt.x - slotX) < collideThreshX &&
                        std::abs(pt.y - slotY) < collideThreshY) {
                        occupied = true;
                        break;
                    }
                }
                if (!occupied) {
                    return POINT{slotX, slotY};
                }
            }
            continue;
        }

        // Enforce both: (1) total occupied slots across the entire column
        // stays below effectiveRows, and (2) newly anchored items land within
        // rows [0, effectiveRows).
        int colOccupiedSlots = 0;
        std::optional<POINT> firstFreeSlot;
        for (int row = 0; row < grid.gridRows; ++row) {
            int slotY = grid.originY + row * grid.cellH;
            bool occupied = false;
            for (const POINT& pt : occupiedPositions) {
                if (std::abs(pt.x - slotX) < collideThreshX &&
                    std::abs(pt.y - slotY) < collideThreshY) {
                    occupied = true;
                    break;
                }
            }
            if (occupied) {
                colOccupiedSlots++;
                if (colOccupiedSlots >= effectiveRows) {
                    break;
                }
            } else if (row < effectiveRows && !firstFreeSlot.has_value()) {
                firstFreeSlot = POINT{slotX, slotY};
            }
        }
        if (colOccupiedSlots < effectiveRows && firstFreeSlot.has_value()) {
            return *firstFreeSlot;
        }
    }

    return std::nullopt;
}

// ============================================================================
// Desktop Sync & Anchoring Logic (Runs strictly on Desktop UI Thread)
// ============================================================================

void ScheduleDesktopSync(UINT delayMs) {
    HWND hMsg = g_hMsgWnd.load();
    if (!hMsg || g_unloading.load()) {
        return;
    }
    SetTimer(hMsg, kTimerSyncDesktop, delayMs, nullptr);
}

void PostImmediateDesktopSync() {
    g_pendingAnchorCheck.store(true, std::memory_order_release);
    HWND hMsg = g_hMsgWnd.load();
    if (!hMsg || g_unloading.load() ||
        g_syncQueued.exchange(true, std::memory_order_acq_rel)) {
        return;
    }
    if (!PostMessageW(hMsg, WM_APP_SYNC_NOW, 0, 0)) {
        g_syncQueued.store(false, std::memory_order_release);
    }
}

void SetPendingFlushTimer(bool enable) {
    HWND hMsg = g_hMsgWnd.load();
    if (!hMsg || g_unloading.load()) {
        g_pendingFlushTimerActive = false;
        return;
    }
    if (enable) {
        if (!g_pendingFlushTimerActive) {
            SetTimer(hMsg, kTimerPendingFlush, kPendingFlushIntervalMs, nullptr);
            g_pendingFlushTimerActive = true;
        }
    } else {
        if (g_pendingFlushTimerActive) {
            KillTimer(hMsg, kTimerPendingFlush);
            g_pendingFlushTimerActive = false;
        }
    }
}

void SetGuardCheckTimer(bool enable) {
    HWND hMsg = g_hMsgWnd.load();
    if (!hMsg || g_unloading.load()) {
        g_guardCheckTimerActive = false;
        return;
    }
    if (enable) {
        if (!g_guardCheckTimerActive) {
            SetTimer(hMsg, kTimerGuardCheck, kGuardCheckIntervalMs, nullptr);
            g_guardCheckTimerActive = true;
        }
    } else {
        if (g_guardCheckTimerActive) {
            KillTimer(hMsg, kTimerGuardCheck);
            g_guardCheckTimerActive = false;
        }
    }
}

void ClearAnchoredGuards() {
    for (auto& g : g_recentAnchoredGuards) {
        if (g.pidl) {
            CoTaskMemFree(g.pidl);
            g.pidl = nullptr;
        }
    }
    g_recentAnchoredGuards.clear();
    SetGuardCheckTimer(false);
}

void ExtendAnchoredGuardsForRefresh() {
    if (g_recentAnchoredGuards.empty()) {
        return;
    }
    ULONGLONG minExpire = GetTickCount64() + kViewRefreshWindowMs + 1500;
    for (auto& g : g_recentAnchoredGuards) {
        if (g.expireTick < minExpire) {
            g.expireTick = minExpire;
        }
        g.reassertCount = 0;
    }
    SetGuardCheckTimer(true);
}

void RemoveAnchoredGuardByKey(const std::wstring& keyLower) {
    if (keyLower.empty() || g_recentAnchoredGuards.empty()) {
        return;
    }
    for (auto it = g_recentAnchoredGuards.begin();
         it != g_recentAnchoredGuards.end();) {
        if (it->key == keyLower) {
            if (it->pidl) {
                CoTaskMemFree(it->pidl);
            }
            it = g_recentAnchoredGuards.erase(it);
        } else {
            ++it;
        }
    }
    if (g_recentAnchoredGuards.empty()) {
        SetGuardCheckTimer(false);
    }
}

PITEMID_CHILD FindCurrentPidlByKey(IFolderView2* pFolderView2,
                                   const std::wstring& keyLower) {
    if (!pFolderView2 || keyLower.empty()) {
        return nullptr;
    }
    IShellFolder* pFolder = nullptr;
    ComPtr<IShellFolder> spFolderLocal;
    if (pFolderView2 == g_cachedFolderView2.Get() && g_cachedDesktopFolder) {
        pFolder = g_cachedDesktopFolder.Get();
    } else if (SUCCEEDED(pFolderView2->GetFolder(
                   IID_PPV_ARGS(spFolderLocal.Put()))) &&
               spFolderLocal) {
        pFolder = spFolderLocal.Get();
    }
    if (!pFolder) {
        return nullptr;
    }

    int count = 0;
    if (FAILED(pFolderView2->ItemCount(SVGIO_ALLVIEW, &count)) || count <= 0) {
        return nullptr;
    }

    for (int i = 0; i < count; ++i) {
        PITEMID_CHILD pidl = nullptr;
        if (FAILED(pFolderView2->Item(i, &pidl)) || !pidl) {
            continue;
        }
        std::wstring itemKey;
        std::string pidlKey = MakePidlCacheKey(pidl);
        if (!pidlKey.empty()) {
            auto cacheIt = g_pidlMetaCache.find(pidlKey);
            if (cacheIt != g_pidlMetaCache.end()) {
                itemKey = cacheIt->second.key;
            }
        }
        if (itemKey.empty()) {
            itemKey = ToLower(GetPidlItemName(pFolder, pidl));
        }
        if (itemKey == keyLower) {
            return pidl;
        }
        CoTaskMemFree(pidl);
    }
    return nullptr;
}

void ClearAnchoredGuardAtClientPoint(HWND hListView, POINT clientPt) {
    if (g_recentAnchoredGuards.empty() || !hListView || !IsWindow(hListView)) {
        return;
    }
    LVHITTESTINFO hti{};
    hti.pt = clientPt;
    int hit = static_cast<int>(
        SendMessageW(hListView, LVM_HITTEST, 0, reinterpret_cast<LPARAM>(&hti)));
    if (hit < 0 || (hti.flags & LVHT_ONITEM) == 0) {
        return;
    }
    if (IFolderView2* pFv2 = GetDesktopFolderView2Cached()) {
        IShellFolder* pFolder = g_cachedDesktopFolder.Get();
        ComPtr<IShellFolder> spFolderLocal;
        if (!pFolder &&
            SUCCEEDED(pFv2->GetFolder(IID_PPV_ARGS(spFolderLocal.Put()))) &&
            spFolderLocal) {
            pFolder = spFolderLocal.Get();
        }
        PITEMID_CHILD pidl = nullptr;
        if (pFolder && SUCCEEDED(pFv2->Item(hit, &pidl)) && pidl) {
            std::wstring key = ToLower(GetPidlItemName(pFolder, pidl));
            CoTaskMemFree(pidl);
            if (!key.empty()) {
                RemoveAnchoredGuardByKey(key);
                return;
            }
        }
    }
    ClearAnchoredGuards();
}

enum class DiskPresence {
    ExistsVisible,
    ExistsHiddenOrSystem,
    NotFound,
    Unknown,
};

bool IsVirtualShellKey(const std::wstring& keyLower) {
    return keyLower.rfind(L"::{", 0) == 0 ||
           g_knownVirtualItems.find(keyLower) != g_knownVirtualItems.end();
}

DiskPresence CheckPathOnDisk(const std::wstring& path) {
    if (path.empty()) {
        return DiskPresence::Unknown;
    }
    DWORD attrs = GetFileAttributesW(path.c_str());
    if (attrs != INVALID_FILE_ATTRIBUTES) {
        if ((attrs & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) != 0) {
            return DiskPresence::ExistsHiddenOrSystem;
        }
        return DiskPresence::ExistsVisible;
    }
    DWORD err = GetLastError();
    if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND) {
        return DiskPresence::NotFound;
    }
    return DiskPresence::Unknown;
}

DiskPresence CheckKnownDesktopItemOnDisk(const std::wstring& keyLower) {
    bool checkedAny = false;
    bool sawUnknown = false;

    auto tryPath = [&](const std::wstring& path) -> DiskPresence {
        if (path.empty()) {
            return DiskPresence::Unknown;
        }
        checkedAny = true;
        DiskPresence p = CheckPathOnDisk(path);
        if (p == DiskPresence::Unknown) {
            sawUnknown = true;
        }
        return p;
    };

    auto pathIt = g_knownItemPaths.find(keyLower);
    if (pathIt != g_knownItemPaths.end() && !pathIt->second.empty()) {
        DiskPresence p = tryPath(pathIt->second);
        if (p == DiskPresence::ExistsVisible ||
            p == DiskPresence::ExistsHiddenOrSystem) {
            return p;
        }
    }

    if (!g_desktopUserDirLower.empty()) {
        DiskPresence p = tryPath(g_desktopUserDirLower + L"\\" + keyLower);
        if (p == DiskPresence::ExistsVisible ||
            p == DiskPresence::ExistsHiddenOrSystem) {
            return p;
        }
    }

    if (!g_desktopPublicDirLower.empty()) {
        DiskPresence p = tryPath(g_desktopPublicDirLower + L"\\" + keyLower);
        if (p == DiskPresence::ExistsVisible ||
            p == DiskPresence::ExistsHiddenOrSystem) {
            return p;
        }
    }

    if (!checkedAny || sawUnknown) {
        return DiskPresence::Unknown;
    }
    return DiskPresence::NotFound;
}

void MarkDesktopViewRefresh() {
    g_lastViewRefreshTick = GetTickCount64();
}

bool IsDesktopViewRefreshActive(ULONGLONG now) {
    if (g_inViewRefresh) {
        return true;
    }
    return g_lastViewRefreshTick != 0 && now >= g_lastViewRefreshTick &&
           (now - g_lastViewRefreshTick) <= kViewRefreshWindowMs;
}

void AddAnchoredGuard(const std::wstring& key,
                      PCUITEMID_CHILD pidl,
                      POINT targetPos,
                      const DesktopGridMetrics& grid,
                      ULONGLONG now) {
    if (!pidl) {
        return;
    }
    PITEMID_CHILD cloned = ILCloneChild(pidl);
    if (!cloned) {
        return;
    }

    int tolX = grid.valid ? std::max(16, grid.cellW / 3) : 24;
    int tolY = grid.valid ? std::max(16, grid.cellH / 3) : 24;

    for (auto& existing : g_recentAnchoredGuards) {
        if (existing.key == key) {
            if (existing.pidl) {
                CoTaskMemFree(existing.pidl);
            }
            existing.pidl = cloned;
            existing.targetPos = targetPos;
            existing.tolX = tolX;
            existing.tolY = tolY;
            existing.expireTick = now + kAnchoredGuardTtlMs;
            existing.reassertCount = 0;
            SetGuardCheckTimer(true);
            return;
        }
    }

    AnchoredGuard guard;
    guard.key = key;
    guard.pidl = cloned;
    guard.targetPos = targetPos;
    guard.tolX = tolX;
    guard.tolY = tolY;
    guard.expireTick = now + kAnchoredGuardTtlMs;
    guard.reassertCount = 0;
    g_recentAnchoredGuards.push_back(std::move(guard));
    SetGuardCheckTimer(true);
}

void InvalidateIconSlotRect(HWND hListView,
                            POINT pos,
                            int cellW,
                            int cellH) {
    if (!hListView || !IsWindow(hListView)) {
        return;
    }
    int w = std::max(cellW, 80);
    int h = std::max(cellH, 80);
    RECT rc{pos.x - 8, pos.y - 8, pos.x + w + 8, pos.y + h + 8};
    InvalidateRect(hListView, &rc, TRUE);
}

void CheckAnchoredGuardsBeforePaint(HWND hListView, IFolderView2* pFolderView2) {
    if (g_recentAnchoredGuards.empty() || !pFolderView2 ||
        g_inSelfPositioning || g_inViewRefresh) {
        return;
    }

    ULONGLONG now = GetTickCount64();
    bool refreshActive = IsDesktopViewRefreshActive(now);

    // If user enabled Auto Arrange, release all guards immediately.
    DWORD folderFlags = 0;
    if (SUCCEEDED(pFolderView2->GetCurrentFolderFlags(&folderFlags)) &&
        ((folderFlags & FWF_AUTOARRANGE) != 0)) {
        ClearAnchoredGuards();
        return;
    }

    std::vector<PCUITEMID_CHILD> fixPidls;
    std::vector<POINT> fixPts;
    std::vector<size_t> fixIndices;

    for (size_t i = 0; i < g_recentAnchoredGuards.size();) {
        auto& g = g_recentAnchoredGuards[i];
        if (g.expireTick <= now || g.reassertCount >= kAnchoredGuardMaxReasserts ||
            !g.pidl) {
            if (g.pidl) {
                CoTaskMemFree(g.pidl);
            }
            g_recentAnchoredGuards.erase(g_recentAnchoredGuards.begin() +
                                         static_cast<ptrdiff_t>(i));
            continue;
        }

        POINT curPos{};
        if (FAILED(pFolderView2->GetItemPosition(g.pidl, &curPos))) {
            // PIDL may have changed after extraction finished writing metadata
            // or after a desktop view refresh: look up the current PIDL by key.
            PITEMID_CHILD refreshed = FindCurrentPidlByKey(pFolderView2, g.key);
            if (refreshed &&
                SUCCEEDED(pFolderView2->GetItemPosition(refreshed, &curPos))) {
                CoTaskMemFree(g.pidl);
                g.pidl = refreshed;
            } else {
                if (refreshed) {
                    CoTaskMemFree(refreshed);
                }
                if (refreshActive ||
                    CheckKnownDesktopItemOnDisk(g.key) !=
                        DiskPresence::NotFound) {
                    ++i;
                    continue;
                }
                CoTaskMemFree(g.pidl);
                g_recentAnchoredGuards.erase(g_recentAnchoredGuards.begin() +
                                             static_cast<ptrdiff_t>(i));
                continue;
            }
        }

        if (std::abs(curPos.x - g.targetPos.x) > g.tolX ||
            std::abs(curPos.y - g.targetPos.y) > g.tolY) {
            fixPidls.push_back(g.pidl);
            fixPts.push_back(g.targetPos);
            fixIndices.push_back(i);
        }
        ++i;
    }

    if (g_recentAnchoredGuards.empty()) {
        SetGuardCheckTimer(false);
    }

    if (fixPidls.empty()) {
        return;
    }

    g_inSelfPositioning = true;
    HRESULT hr = pFolderView2->SelectAndPositionItems(
        static_cast<UINT>(fixPidls.size()), fixPidls.data(), fixPts.data(),
        SVSI_POSITIONITEM);
    g_inSelfPositioning = false;

    if (SUCCEEDED(hr)) {
        for (size_t idx : fixIndices) {
            auto& g = g_recentAnchoredGuards[idx];
            g.reassertCount++;
            InvalidateIconSlotRect(hListView, g.targetPos, g.tolX * 3,
                                   g.tolY * 3);
            Wh_Log(L"Re-asserted anchored [%ls] -> (%ld,%ld) before paint (#%d)",
                   g.key.c_str(), g.targetPos.x, g.targetPos.y,
                   g.reassertCount);
        }
    }
}

void PruneDesktopTrackingMaps(ULONGLONG now) {
    for (auto it = g_pendingViewItems.begin();
         it != g_pendingViewItems.end();) {
        if (it->second <= now) {
            it = g_pendingViewItems.erase(it);
        } else {
            ++it;
        }
    }
    for (auto it = g_recentlyRemovedKnown.begin();
         it != g_recentlyRemovedKnown.end();) {
        if (it->second <= now) {
            it = g_recentlyRemovedKnown.erase(it);
        } else {
            ++it;
        }
    }
}

void ConsumeFsEventsOnDesktopThread(const ModSettings& settings, ULONGLONG now) {
    std::vector<FsEvent> drained;
    {
        std::lock_guard<std::mutex> lock(g_fsMutex);
        if (g_fsEvents.empty()) {
            return;
        }
        drained.swap(g_fsEvents);
    }

    for (const auto& ev : drained) {
        switch (ev.type) {
            case FsEventType::Removed: {
                if (!ev.name1.empty()) {
                    g_pendingViewItems.erase(ev.name1);
                    bool wasDir = (g_knownDirectories.erase(ev.name1) > 0);
                    if (!wasDir &&
                        g_knownItems.find(ev.name1) != g_knownItems.end()) {
                        g_recentlyRemovedKnown[ev.name1] =
                            now + kRecentRemovedKnownTtlMs;
                    }
                }
                break;
            }
            case FsEventType::Renamed: {
                if (ev.name1.empty() || ev.name2.empty()) {
                    break;
                }
                bool oldWasKnown =
                    (g_knownItems.find(ev.name1) != g_knownItems.end());
                if (oldWasKnown) {
                    bool wasDir = (g_knownDirectories.erase(ev.name1) > 0);
                    g_knownItems.erase(ev.name1);
                    g_knownItemPaths.erase(ev.name1);
                    // Record old name for files regardless of whether ev.name2
                    // looks temporary (e.g. .bak / .orig backups during atomic
                    // save). Skip for directories so re-extracting a deleted or
                    // renamed folder is never mistaken for an atomic overwrite.
                    if (!wasDir) {
                        g_recentlyRemovedKnown[ev.name1] =
                            now + kRecentRemovedKnownTtlMs;
                    }
                    if (!settings.ignoreTempFiles ||
                        !IsTemporaryFileName(ev.name2)) {
                        g_knownItems.insert(ev.name2);
                        if (wasDir) {
                            g_knownDirectories.insert(ev.name2);
                        }
                        g_pendingViewItems.erase(ev.name2);
                        Wh_Log(L"FS rename tracked (existing): [%ls] -> [%ls]",
                               ev.name1.c_str(), ev.name2.c_str());
                    }
                } else {
                    // Previously untracked (e.g. temp download file) renamed
                    // to final filename.
                    auto remIt = g_recentlyRemovedKnown.find(ev.name2);
                    if (remIt != g_recentlyRemovedKnown.end() &&
                        remIt->second > now) {
                        // Atomic overwrite of an existing desktop file.
                        g_knownItems.insert(ev.name2);
                        g_recentlyRemovedKnown.erase(remIt);
                        g_pendingViewItems.erase(ev.name2);
                        Wh_Log(L"Atomic overwrite preserved: [%ls]",
                               ev.name2.c_str());
                    } else if (!settings.ignoreTempFiles ||
                               !IsTemporaryFileName(ev.name2)) {
                        g_pendingViewItems[ev.name2] =
                            now + kPendingViewItemTtlMs;
                    }
                }
                break;
            }
            case FsEventType::Added: {
                if (ev.name1.empty()) {
                    break;
                }
                if (settings.ignoreTempFiles && IsTemporaryFileName(ev.name1)) {
                    break;
                }
                auto remIt = g_recentlyRemovedKnown.find(ev.name1);
                if (remIt != g_recentlyRemovedKnown.end() &&
                    remIt->second > now) {
                    // Re-created within atomic overwrite window.
                    g_knownItems.insert(ev.name1);
                    g_recentlyRemovedKnown.erase(remIt);
                    break;
                }
                if (g_knownItems.find(ev.name1) == g_knownItems.end()) {
                    g_pendingViewItems[ev.name1] = now + kPendingViewItemTtlMs;
                }
                break;
            }
        }
    }
}

bool IsListViewItemSelectedOrEditing(HWND hListView,
                                     IFolderView2* pFolderView2,
                                     const std::wstring& keyLower) {
    // Check if the desktop ListView is currently in inline rename edit mode.
    if (hListView && IsWindow(hListView)) {
        if (ListView_GetEditControl(hListView) != nullptr) {
            int focusedIdx = -1;
            if (pFolderView2 &&
                SUCCEEDED(pFolderView2->GetFocusedItem(&focusedIdx)) &&
                focusedIdx >= 0) {
                PITEMID_CHILD pidl = nullptr;
                ComPtr<IShellFolder> spFolder;
                if (SUCCEEDED(pFolderView2->GetFolder(
                        IID_PPV_ARGS(spFolder.Put()))) &&
                    spFolder &&
                    SUCCEEDED(pFolderView2->Item(focusedIdx, &pidl)) && pidl) {
                    std::wstring focusedName =
                        ToLower(GetPidlItemName(spFolder.Get(), pidl));
                    CoTaskMemFree(pidl);
                    if (focusedName == keyLower) {
                        return true;
                    }
                }
            }
        }
    }

    // Check whether the item is currently selected in the view.
    if (pFolderView2) {
        ComPtr<IShellFolder> spFolder;
        ComPtr<IEnumIDList> spSelEnum;
        if (SUCCEEDED(pFolderView2->GetFolder(IID_PPV_ARGS(spFolder.Put()))) &&
            spFolder &&
            SUCCEEDED(pFolderView2->Items(SVGIO_SELECTION,
                                          IID_PPV_ARGS(spSelEnum.Put()))) &&
            spSelEnum) {
            PITEMID_CHILD pidl = nullptr;
            while (spSelEnum->Next(1, &pidl, nullptr) == S_OK && pidl) {
                std::wstring selName =
                    ToLower(GetPidlItemName(spFolder.Get(), pidl));
                CoTaskMemFree(pidl);
                pidl = nullptr;
                if (selName == keyLower) {
                    return true;
                }
            }
        }
    }

    return false;
}

void AddDiskEntriesToBaseline(const std::wstring& dirLower,
                              bool ignoreTempFiles) {
    if (dirLower.empty()) {
        return;
    }
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileExW((dirLower + L"\\*").c_str(), FindExInfoBasic,
                                    &fd, FindExSearchNameMatch, nullptr, 0);
    if (hFind == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        if (wcscmp(fd.cFileName, L".") == 0 ||
            wcscmp(fd.cFileName, L"..") == 0 ||
            _wcsicmp(fd.cFileName, L"desktop.ini") == 0) {
            continue;
        }
        std::wstring key = ToLower(fd.cFileName);
        if (ignoreTempFiles && IsTemporaryFileName(key)) {
            continue;
        }
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) {
            g_knownDirectories.insert(key);
        }
        g_knownItemPaths.try_emplace(key, dirLower + L"\\" + key);
        g_knownItems.insert(std::move(key));
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);
}

void SyncDesktopAndAnchorNewItems(bool fromPrePaint) {
    if (g_unloading.load() || g_inViewRefresh) {
        return;
    }

    HWND hListView = g_hListView.load();
    IFolderView2* pFolderView2 = GetDesktopFolderView2Cached();
    if (!pFolderView2) {
        Wh_Log(L"GetDesktopFolderView2Cached failed");
        return;
    }

    ModSettings settings = GetSettingsCopy();
    ULONGLONG now = GetTickCount64();

    // Drain kernel-level directory change events before inspecting the view
    // so existing-file renames and atomic overwrites are recognized even
    // before SHChangeNotify arrives.
    PruneDesktopTrackingMaps(now);
    ConsumeFsEventsOnDesktopThread(settings, now);

    std::vector<DesktopItemInfo> allItems;
    if (!EnumerateDesktopItems(pFolderView2, allItems)) {
        ResetDesktopComCache();
        pFolderView2 = GetDesktopFolderView2Cached();
        if (!pFolderView2 || !EnumerateDesktopItems(pFolderView2, allItems)) {
            return;
        }
    }

    int curLvCount = -1;
    if (hListView && IsWindow(hListView)) {
        curLvCount = static_cast<int>(
            SendMessageW(hListView, LVM_GETITEMCOUNT, 0, 0));
    }

    // Initial baseline snapshot: record existing items from both the view and
    // the desktop folders on disk without moving anything, so icons that finish
    // loading later (or hidden files shown later) are never treated as new.
    if (!g_baselineLoaded.load()) {
        g_knownItems.clear();
        g_knownItemPaths.clear();
        g_knownDirectories.clear();
        g_knownVirtualItems.clear();
        for (const auto& item : allItems) {
            if (item.isFileSystem && settings.ignoreTempFiles &&
                IsTemporaryFileName(item.key)) {
                continue;
            }
            g_knownItems.insert(item.key);
            if (item.isFileSystem) {
                if (!item.fullPath.empty()) {
                    g_knownItemPaths[item.key] = item.fullPath;
                }
                if (item.isDirectory) {
                    g_knownDirectories.insert(item.key);
                }
            } else {
                g_knownVirtualItems.insert(item.key);
            }
        }
        AddDiskEntriesToBaseline(g_desktopUserDirLower,
                                 settings.ignoreTempFiles);
        AddDiskEntriesToBaseline(g_desktopPublicDirLower,
                                 settings.ignoreTempFiles);
        g_lastObservedLvCount =
            (curLvCount >= 0) ? curLvCount : static_cast<int>(allItems.size());
        g_pendingViewItems.clear();
        g_viewIncompleteStartTick = 0;
        g_pendingAnchorCheck.store(false, std::memory_order_release);
        g_baselineLoaded.store(true);
        Wh_Log(L"Initial desktop baseline captured: %zu items (view=%zu)",
               g_knownItems.size(), allItems.size());
        FreeDesktopItems(allItems);
        return;
    }

    // Build current key set and detect newly appeared non-temporary items.
    std::unordered_set<std::wstring> currentKeys;
    currentKeys.reserve(allItems.size());

    std::vector<size_t> newItemIndices;
    for (size_t i = 0; i < allItems.size(); ++i) {
        const auto& item = allItems[i];
        currentKeys.insert(item.key);
        g_pendingViewItems.erase(item.key);

        if (item.isFileSystem) {
            if (!item.fullPath.empty()) {
                g_knownItemPaths[item.key] = item.fullPath;
            }
            if (item.isDirectory) {
                g_knownDirectories.insert(item.key);
            } else {
                g_knownDirectories.erase(item.key);
            }
            g_knownVirtualItems.erase(item.key);
        } else {
            g_knownDirectories.erase(item.key);
            g_knownVirtualItems.insert(item.key);
        }

        if (g_knownItems.find(item.key) == g_knownItems.end()) {
            if (!item.isFileSystem) {
                // Virtual shell items (This PC, Recycle Bin, Spotlight, etc.)
                // are not user files and must never be relocated.
                g_knownItems.insert(item.key);
                continue;
            }
            if (settings.ignoreTempFiles && IsTemporaryFileName(item.key)) {
                Wh_Log(L"Skipping temp file [%ls] until finalized",
                       item.displayName.c_str());
                continue;
            }
            auto remIt = g_recentlyRemovedKnown.find(item.key);
            if (remIt != g_recentlyRemovedKnown.end() && remIt->second > now) {
                if (CheckKnownDesktopItemOnDisk(item.key) !=
                    DiskPresence::NotFound) {
                    g_knownItems.insert(item.key);
                    g_recentlyRemovedKnown.erase(remIt);
                }
                continue;
            }
            newItemIndices.push_back(i);
        }
    }

    // Remove genuinely deleted items from g_knownItems so recreating a deleted
    // filename will be treated as a new file. NEVER drop items that still exist
    // on disk (or virtual shell items during a view refresh), because right-
    // click Refresh / F5 temporarily clears or partially repopulates the view.
    bool refreshActive = IsDesktopViewRefreshActive(now);
    size_t missingStillOnDiskCount = 0;

    for (auto it = g_knownItems.begin(); it != g_knownItems.end();) {
        if (currentKeys.find(*it) == currentKeys.end()) {
            if (IsVirtualShellKey(*it)) {
                if (refreshActive || allItems.empty()) {
                    ++it;
                    continue;
                }
                g_knownVirtualItems.erase(*it);
                it = g_knownItems.erase(it);
                continue;
            }

            DiskPresence disk = CheckKnownDesktopItemOnDisk(*it);
            if (disk == DiskPresence::ExistsVisible) {
                missingStillOnDiskCount++;
                ++it;
                continue;
            }
            if (disk == DiskPresence::ExistsHiddenOrSystem ||
                disk == DiskPresence::Unknown) {
                ++it;
                continue;
            }

            bool wasDir = (g_knownDirectories.erase(*it) > 0);
            if (!wasDir) {
                g_recentlyRemovedKnown[*it] = now + kRecentRemovedKnownTtlMs;
            }
            g_knownItemPaths.erase(*it);
            it = g_knownItems.erase(it);
        } else {
            ++it;
        }
    }

    bool viewIncomplete = (missingStillOnDiskCount > 0);
    if (viewIncomplete) {
        if (g_viewIncompleteStartTick == 0) {
            g_viewIncompleteStartTick = now;
            Wh_Log(L"Desktop view incomplete (refresh/repopulate): %zu known "
                   L"items still on disk, preserving baseline",
                   missingStillOnDiskCount);
        }
    } else {
        g_viewIncompleteStartTick = 0;
    }

    if (curLvCount >= 0) {
        g_lastObservedLvCount = curLvCount;
    }

    if (!g_pendingReeditItemKeyLower.empty() &&
        now > g_pendingReeditExpireTick) {
        TriggerPendingReeditFallbackIfActive();
    }

    if (newItemIndices.empty()) {
        if (!g_pendingReeditItemKeyLower.empty() &&
            g_knownItems.find(g_pendingReeditItemKeyLower) !=
                g_knownItems.end()) {
            TriggerPendingReeditFallbackIfActive();
        }
        // Still verify any recently anchored items in case the shell's async
        // layout engine tried to snap them back before painting.
        CheckAnchoredGuardsBeforePaint(hListView, pFolderView2);

        if (g_pendingViewItems.empty()) {
            g_pendingAnchorCheck.store(false, std::memory_order_release);
            SetPendingFlushTimer(false);
        } else {
            // Disk file was created/renamed, but CDefView has not inserted it
            // into IFolderView2 yet: keep pre-paint hook armed and poll
            // briefly as a fallback in case the desktop is occluded.
            g_pendingAnchorCheck.store(true, std::memory_order_release);
            SetPendingFlushTimer(true);
        }
        FreeDesktopItems(allItems);
        return;
    }

    // If a desktop refresh is mid-repopulation (some known items still on disk
    // have not returned to the view yet), defer anchoring genuinely new items
    // briefly so occupiedPositions reflects the complete desktop layout.
    // Only defer during an explicit refresh or when multiple items are missing,
    // so a single non-viewable disk entry never delays normal file saves.
    bool deferForIncompleteView =
        viewIncomplete &&
        (refreshActive ||
         (missingStillOnDiskCount >= 3 && g_viewIncompleteStartTick != 0 &&
          now >= g_viewIncompleteStartTick &&
          (now - g_viewIncompleteStartTick) <= kViewIncompleteDeferMaxMs));
    if (deferForIncompleteView) {
        Wh_Log(L"Deferring %zu new item(s): desktop view still repopulating "
               L"(%zu known items pending)",
               newItemIndices.size(), missingStillOnDiskCount);
        ScheduleDesktopSync(kViewRefreshRetryMs);
        FreeDesktopItems(allItems);
        return;
    }

    // Check whether Auto Arrange was manually re-enabled by the user.
    DWORD folderFlags = 0;
    bool autoArrangeOn =
        SUCCEEDED(pFolderView2->GetCurrentFolderFlags(&folderFlags)) &&
        ((folderFlags & FWF_AUTOARRANGE) != 0);

    // Collect existing (already known) items for grid calibration and occupancy.
    std::unordered_set<size_t> newIndexSet(newItemIndices.begin(),
                                           newItemIndices.end());
    std::vector<POINT> calibrationPositions;
    std::vector<POINT> occupiedPositions;
    calibrationPositions.reserve(allItems.size());
    occupiedPositions.reserve(allItems.size());

    for (size_t i = 0; i < allItems.size(); ++i) {
        if (newIndexSet.find(i) == newIndexSet.end() && allItems[i].hasPos) {
            calibrationPositions.push_back(allItems[i].pos);
            occupiedPositions.push_back(allItems[i].pos);
        }
    }
    for (const auto& g : g_recentAnchoredGuards) {
        if (g.expireTick > now) {
            occupiedPositions.push_back(g.targetPos);
        }
    }

    if (calibrationPositions.empty()) {
        for (const auto& item : allItems) {
            if (item.hasPos) {
                calibrationPositions.push_back(item.pos);
            }
        }
    }

    DesktopGridMetrics grid = ComputeDesktopGridMetrics(
        pFolderView2, hListView, calibrationPositions);

    if (grid.valid) {
        Wh_Log(
            L"Grid metrics (%ls): work=(%ld,%ld)-(%ld,%ld) cell=(%d,%d) "
            L"origin=(%d,%d) cols=%d rows=%d",
            fromPrePaint ? L"pre-paint" : L"sync", grid.workArea.left,
            grid.workArea.top, grid.workArea.right, grid.workArea.bottom,
            grid.cellW, grid.cellH, grid.originX, grid.originY, grid.totalCols,
            grid.gridRows);
    }

    ULONGLONG contextGraceMs =
        static_cast<ULONGLONG>(settings.anchorDelayMs);
    bool inContextMenuGrace =
        IsDesktopContextMenuGraceActive(now, contextGraceMs);

    bool deferredAny = false;
    bool retryAny = false;

    struct PendingAnchorOp {
        size_t itemIndex = 0;
        POINT targetPt{};
    };
    std::vector<PendingAnchorOp> batchOps;
    std::vector<PCUITEMID_CHILD> batchPidls;
    std::vector<POINT> batchPts;
    batchOps.reserve(newItemIndices.size());
    batchPidls.reserve(newItemIndices.size());
    batchPts.reserve(newItemIndices.size());

    for (size_t idx : newItemIndices) {
        const auto& item = allItems[idx];

        if (autoArrangeOn) {
            g_knownItems.insert(item.key);
            if (item.key == g_pendingReeditItemKeyLower) {
                TriggerPendingReeditFallbackIfActive();
            }
            Wh_Log(L"Skip [%ls]: Auto Arrange is currently enabled",
                   item.displayName.c_str());
            if (item.hasPos) {
                occupiedPositions.push_back(item.pos);
            }
            continue;
        }

        // Check if currently in inline label editing for this item.
        bool isEditingThis = false;
        if (hListView && IsWindow(hListView) &&
            ListView_GetEditControl(hListView) != nullptr) {
            int focusedIdx = -1;
            if (SUCCEEDED(pFolderView2->GetFocusedItem(&focusedIdx)) &&
                focusedIdx >= 0 && item.viewIndex == focusedIdx) {
                isEditingThis = true;
            }
        }

        if (isEditingThis) {
            std::wstring editExcludeReason;
            if (IsRecentBackgroundContextMenuActive() ||
                IsItemExcluded(item.key, item.pos, /*isSelectedOrEditing=*/true,
                               grid, &editExcludeReason)) {
                g_knownItems.insert(item.key);
                Wh_Log(L"Skip [%ls]: excluded item in inline label edit mode",
                       item.displayName.c_str());
            } else {
                // Newly created item (e.g. archive created via right-click
                // Compress) entered inline rename: wait until editing finishes
                // before anchoring so we do not disrupt the user's rename box.
                g_editingNewItemToAnchor = true;
                g_labelEditShouldExclude = false;
                Wh_Log(L"Defer [%ls]: new item in inline label edit mode",
                       item.displayName.c_str());
            }
            if (item.hasPos) {
                occupiedPositions.push_back(item.pos);
            }
            continue;
        }

        bool isSelected = IsListViewItemSelectedOrEditing(
            hListView, pFolderView2, item.key);

        std::wstring excludeReason;
        if (IsItemExcluded(item.key, item.pos, isSelected, grid,
                           &excludeReason)) {
            g_knownItems.insert(item.key);
            if (item.key == g_pendingReeditItemKeyLower) {
                TriggerPendingReeditFallbackIfActive();
            }
            Wh_Log(L"Skip [%ls]: excluded by [%ls]", item.displayName.c_str(),
                   excludeReason.c_str());
            if (item.hasPos) {
                occupiedPositions.push_back(item.pos);
            }
            continue;
        }

        // Right after closing the desktop context menu, defer briefly so
        // right-click "New" has time to invoke SelectAndPositionItem(SVSI_EDIT)
        // and enter inline rename without racing. External app creations never
        // hit this branch and anchor synchronously before the first paint.
        if (inContextMenuGrace) {
            deferredAny = true;
            Wh_Log(L"Defer [%ls]: desktop context menu grace active",
                   item.displayName.c_str());
            if (item.hasPos) {
                occupiedPositions.push_back(item.pos);
            }
            continue;
        }

        auto slot = FindNextAvailableSlot(grid, settings, occupiedPositions);
        if (!slot.has_value()) {
            g_knownItems.insert(item.key);
            if (item.key == g_pendingReeditItemKeyLower) {
                TriggerPendingReeditFallbackIfActive();
            }
            Wh_Log(L"Skip [%ls]: no available grid slot on desktop",
                   item.displayName.c_str());
            if (item.hasPos) {
                occupiedPositions.push_back(item.pos);
            }
            continue;
        }

        batchOps.push_back(PendingAnchorOp{idx, *slot});
        batchPidls.push_back(item.pidl);
        batchPts.push_back(*slot);
        occupiedPositions.push_back(*slot);
    }

    if (!batchOps.empty()) {
        g_inSelfPositioning = true;
        HRESULT batchHr = pFolderView2->SelectAndPositionItems(
            static_cast<UINT>(batchPidls.size()), batchPidls.data(),
            batchPts.data(), SVSI_POSITIONITEM);
        g_inSelfPositioning = false;

        auto scheduleReeditIfNeeded = [&](const DesktopItemInfo& item,
                                          POINT targetPt) {
            if (!g_pendingReeditItemKeyLower.empty() &&
                now <= g_pendingReeditExpireTick &&
                item.key == g_pendingReeditItemKeyLower && item.pidl) {
                TriggerPendingReedit(item.pidl, item.key, /*hasPos=*/true,
                                     targetPt);
            }
        };

        if (SUCCEEDED(batchHr)) {
            for (const auto& op : batchOps) {
                const auto& item = allItems[op.itemIndex];
                g_knownItems.insert(item.key);
                AddAnchoredGuard(item.key, item.pidl, op.targetPt, grid, now);
                if (fromPrePaint && grid.valid) {
                    if (item.hasPos) {
                        InvalidateIconSlotRect(hListView, item.pos, grid.cellW,
                                               grid.cellH);
                    }
                    InvalidateIconSlotRect(hListView, op.targetPt, grid.cellW,
                                           grid.cellH);
                }
                Wh_Log(L"Anchored [%ls] (%ls) from (%ld,%ld) -> (%ld,%ld)",
                       item.displayName.c_str(),
                       fromPrePaint ? L"pre-paint" : L"sync", item.pos.x,
                       item.pos.y, op.targetPt.x, op.targetPt.y);
                scheduleReeditIfNeeded(item, op.targetPt);
            }
        } else {
            // Fallback to per-item positioning if batch call fails.
            for (const auto& op : batchOps) {
                const auto& item = allItems[op.itemIndex];
                PCUITEMID_CHILD onePidl[1] = {item.pidl};
                POINT onePt = op.targetPt;
                g_inSelfPositioning = true;
                HRESULT posHr = pFolderView2->SelectAndPositionItems(
                    1, onePidl, &onePt, SVSI_POSITIONITEM);
                g_inSelfPositioning = false;

                if (SUCCEEDED(posHr)) {
                    g_knownItems.insert(item.key);
                    AddAnchoredGuard(item.key, item.pidl, onePt, grid, now);
                    if (fromPrePaint && grid.valid) {
                        if (item.hasPos) {
                            InvalidateIconSlotRect(hListView, item.pos,
                                                   grid.cellW, grid.cellH);
                        }
                        InvalidateIconSlotRect(hListView, onePt, grid.cellW,
                                               grid.cellH);
                    }
                    Wh_Log(L"Anchored [%ls] (%ls) from (%ld,%ld) -> (%ld,%ld)",
                           item.displayName.c_str(),
                           fromPrePaint ? L"pre-paint" : L"sync", item.pos.x,
                           item.pos.y, onePt.x, onePt.y);
                    scheduleReeditIfNeeded(item, onePt);
                } else {
                    if (item.key == g_pendingReeditItemKeyLower) {
                        TriggerPendingReeditFallbackIfActive();
                    }
                    Wh_Log(L"SelectAndPositionItems failed for [%ls]: 0x%08lX",
                           item.displayName.c_str(), posHr);
                    retryAny = true;
                }
            }
        }
    }

    // Re-check guards for previously anchored items if any are still active.
    CheckAnchoredGuardsBeforePaint(hListView, pFolderView2);

    if (deferredAny) {
        ScheduleDesktopSync(static_cast<UINT>(settings.anchorDelayMs));
    }

    if (retryAny || !g_pendingViewItems.empty()) {
        g_pendingAnchorCheck.store(true, std::memory_order_release);
        SetPendingFlushTimer(true);
    } else {
        g_pendingAnchorCheck.store(false, std::memory_order_release);
        SetPendingFlushTimer(false);
    }

    FreeDesktopItems(allItems);
}

// ============================================================================
// Desktop Window Subclasses (SHELLDLL_DefView & SysListView32)
// ============================================================================

void RecordLabelEditByListViewIndex(HWND hListView, int iItem) {
    if (!hListView || iItem < 0) {
        return;
    }

    // Prefer exact parsing name (including extension) via IFolderView2 so
    // hidden-extension display names (e.g. "foo" for "foo.zip") cannot collide
    // with an existing folder or file of the same stem (e.g. "foo").
    std::wstring fullName;
    if (IFolderView2* pFv2 = GetDesktopFolderView2Cached()) {
        IShellFolder* pFolder = g_cachedDesktopFolder.Get();
        ComPtr<IShellFolder> spFolderLocal;
        if (!pFolder &&
            SUCCEEDED(pFv2->GetFolder(IID_PPV_ARGS(spFolderLocal.Put()))) &&
            spFolderLocal) {
            pFolder = spFolderLocal.Get();
        }
        if (pFolder) {
            PITEMID_CHILD pidl = nullptr;
            if (SUCCEEDED(pFv2->Item(iItem, &pidl)) && pidl) {
                fullName = GetPidlItemName(pFolder, pidl);
                CoTaskMemFree(pidl);
            }
        }
    }

    std::wstring textName;
    WCHAR text[MAX_PATH] = {};
    LVITEMW lvi{};
    lvi.mask = LVIF_TEXT;
    lvi.iItem = iItem;
    lvi.pszText = text;
    lvi.cchTextMax = ARRAYSIZE(text);
    if (SendMessageW(hListView, LVM_GETITEMTEXTW, static_cast<WPARAM>(iItem),
                     reinterpret_cast<LPARAM>(&lvi)) > 0 &&
        text[0] != L'\0') {
        textName = text;
    }

    const std::wstring& primaryName = !fullName.empty() ? fullName : textName;
    std::wstring keyLower = ToLower(ExtractFileNameFromPath(primaryName));
    g_editingItemKeyLower = keyLower;

    bool isKnownExisting =
        !keyLower.empty() && g_knownItems.find(keyLower) != g_knownItems.end();
    bool isBgContextNew = IsRecentBackgroundContextMenuActive();

    if (isKnownExisting || isBgContextNew) {
        g_labelEditShouldExclude = true;
        g_editingNewItemToAnchor = false;
        g_labelEditOrigExtLower = ExtractExtensionLower(keyLower);
        if (!fullName.empty()) {
            MarkNameExcluded(fullName, kLabelEditExcludeTtlMs,
                             L"LabelEdit(ParsingName)");
        } else if (!textName.empty()) {
            MarkNameExcluded(textName, kLabelEditExcludeTtlMs, L"LabelEdit");
        }
    } else {
        // Non-background new item entering inline rename (e.g. right-click
        // Compress to ZIP/7z/TAR): do NOT exclude it; wait until rename ends
        // and then anchor it to the target column.
        g_labelEditShouldExclude = false;
        g_editingNewItemToAnchor = true;
        g_labelEditOrigExtLower.clear();
        Wh_Log(L"Inline edit on new item [%ls] will anchor after edit finishes",
               primaryName.c_str());
    }
}

void RecordContextMenuPoint(HWND hListView,
                            POINT screenPt,
                            bool fromKeyboard,
                            bool fromContextMenuMsg = false) {
    if (!hListView || !IsWindow(hListView)) {
        return;
    }
    POINT clientPt = screenPt;
    ScreenToClient(hListView, &clientPt);

    bool onBackground = false;
    if (fromKeyboard) {
        onBackground = (ListView_GetSelectedCount(hListView) == 0);
    } else if (fromContextMenuMsg &&
               ListView_GetSelectedCount(hListView) > 0) {
        // By the time WM_CONTEXTMENU fires, SysListView32 has already updated
        // selection for the right-click: any active selection means an item
        // context menu (e.g. Extract All / 7-Zip), never the desktop background.
        onBackground = false;
    } else {
        LVHITTESTINFO hti{};
        hti.pt = clientPt;
        int hit = static_cast<int>(
            SendMessageW(hListView, LVM_HITTEST, 0, reinterpret_cast<LPARAM>(&hti)));
        onBackground = (hit < 0) || ((hti.flags & LVHT_ONITEM) == 0);
        if (onBackground) {
            int selIdx = -1;
            while ((selIdx = ListView_GetNextItem(
                        hListView, selIdx, LVNI_SELECTED)) >= 0) {
                RECT itemRc{};
                if (ListView_GetItemRect(hListView, selIdx, &itemRc,
                                         LVIR_BOUNDS) &&
                    PtInRect(&itemRc, clientPt)) {
                    onBackground = false;
                    break;
                }
            }
        }
    }

    std::lock_guard<std::mutex> lock(g_excludeMutex);
    g_lastContextMenuOnBackground = onBackground;
    if (onBackground) {
        g_lastContextMenuClientPt = clientPt;
        g_lastContextMenuTick = GetTickCount64();
        g_hasContextMenuPt = true;
        g_contextMenuPendingClose = true;
    } else {
        // Right-clicking an existing icon (e.g. archive Extract Here / Extract All)
        // can never invoke desktop background "New", so clear any background menu
        // grace state immediately to avoid delaying or excluding extracted items.
        g_hasContextMenuPt = false;
        g_inDesktopContextMenu = false;
        g_contextMenuPendingClose = false;
        g_lastContextMenuTick = 0;
    }
}

void HandleEndLabelEdit(PCWSTR newText) {
    bool shouldExclude = g_labelEditShouldExclude;
    bool shouldAnchorAfterEdit = g_editingNewItemToAnchor;
    std::wstring origExtLower = std::move(g_labelEditOrigExtLower);

    g_labelEditShouldExclude = false;
    g_editingNewItemToAnchor = false;
    g_labelEditOrigExtLower.clear();

    if (shouldAnchorAfterEdit && !shouldExclude) {
        // Inline edit on a new item (e.g. right-click Compress archive) ended:
        // trigger sync right after the edit control closes and rename commits.
        PostImmediateDesktopSync();
        ScheduleDesktopSync(150);
        return;
    }

    if (!newText || newText[0] == L'\0') {
        return;
    }
    if (!shouldExclude && !IsRecentBackgroundContextMenuActive()) {
        return;
    }

    std::wstring lower = ToLower(ExtractFileNameFromPath(newText));
    if (lower.empty()) {
        return;
    }

    std::wstring newExt = ExtractExtensionLower(lower);
    if (newExt.empty() && !origExtLower.empty()) {
        // Windows hides known file extensions in the label editor: reconstruct
        // exact filename with the original extension instead of matching all
        // extensions (so compressing "foo.txt" -> "foo.zip" isn't excluded).
        MarkNameExcluded(lower + origExtLower, kLabelEditExcludeTtlMs,
                         L"EndLabelEdit");
        return;
    }

    MarkNameExcluded(newText, kLabelEditExcludeTtlMs, L"EndLabelEdit");
    if (newExt.empty() && origExtLower.empty()) {
        std::lock_guard<std::mutex> lock(g_excludeMutex);
        g_recentDropStems.push_back(DropStemEntry{ExtractStemLower(lower),
                                                  ExtractExtensionLower(lower),
                                                  /*matchAnyExt=*/true,
                                                  GetTickCount64() + 5000});
    }
}

void PrePaintSyncDesktopIfNeeded(HWND hListView) {
    if (g_unloading.load() || g_inPrePaintSync || g_inSelfPositioning ||
        g_inViewRefresh || !g_baselineLoaded.load()) {
        return;
    }

    bool dirty = g_pendingAnchorCheck.load(std::memory_order_acquire);
    int curCount = static_cast<int>(
        DefSubclassProc(hListView, LVM_GETITEMCOUNT, 0, 0));
    if (curCount == 0 && !g_knownItems.empty()) {
        MarkDesktopViewRefresh();
        g_lastObservedLvCount = 0;
        return;
    }
    bool countChanged =
        (g_lastObservedLvCount >= 0 && curCount != g_lastObservedLvCount);
    bool hasGuards = !g_recentAnchoredGuards.empty();

    if (!dirty && !countChanged && !hasGuards) {
        return;
    }

    struct ScopedPrePaintGuard {
        ScopedPrePaintGuard() { g_inPrePaintSync = true; }
        ~ScopedPrePaintGuard() { g_inPrePaintSync = false; }
    } guard;

    if (dirty || countChanged) {
        SyncDesktopAndAnchorNewItems(/*fromPrePaint=*/true);
    } else if (hasGuards) {
        IFolderView2* pFv2 = GetDesktopFolderView2Cached();
        if (pFv2) {
            CheckAnchoredGuardsBeforePaint(hListView, pFv2);
        }
    }
}

LRESULT CALLBACK DesktopListViewSubclassProc(HWND hWnd,
                                             UINT uMsg,
                                             WPARAM wParam,
                                             LPARAM lParam,
                                             DWORD_PTR dwRefData) {
    if (!g_unloading.load()) {
        switch (uMsg) {
            case WM_ERASEBKGND: {
                if (g_pendingAnchorCheck.load(std::memory_order_acquire)) {
                    PrePaintSyncDesktopIfNeeded(hWnd);
                }
                break;
            }
            case WM_PAINT:
            case WM_PRINTCLIENT: {
                PrePaintSyncDesktopIfNeeded(hWnd);
                break;
            }
            case LVM_DELETEALLITEMS: {
                ExtendAnchoredGuardsForRefresh();
                MarkDesktopViewRefresh();
                break;
            }
            case LVM_SETITEMCOUNT: {
                LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
                if (wParam == 0) {
                    ExtendAnchoredGuardsForRefresh();
                    MarkDesktopViewRefresh();
                } else {
                    PostImmediateDesktopSync();
                }
                return res;
            }
            case LVM_INSERTITEMW:
            case LVM_INSERTITEMA:
            case LVM_DELETEITEM: {
                LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);
                PostImmediateDesktopSync();
                return res;
            }
            case LVM_EDITLABELW:
            case LVM_EDITLABELA: {
                int iItem = static_cast<int>(wParam);
                if (iItem >= 0) {
                    RecordLabelEditByListViewIndex(hWnd, iItem);
                    if (g_editingNewItemToAnchor) {
                        // Anchor the newly created item (e.g. archive from
                        // right-click Compress) to the target column BEFORE
                        // SysListView32 creates the inline edit box, so the
                        // rename box opens directly on the target column.
                        SyncNewItemsBeforeInlineEdit();
                        RecordLabelEditByListViewIndex(hWnd, iItem);
                    }
                }
                break;
            }
            case WM_LBUTTONDOWN:
            case WM_MBUTTONDOWN: {
                POINT pt{static_cast<short>(LOWORD(lParam)),
                         static_cast<short>(HIWORD(lParam))};
                ClearAnchoredGuardAtClientPoint(hWnd, pt);
                break;
            }
            case WM_KEYDOWN: {
                if (wParam == VK_F5) {
                    ExtendAnchoredGuardsForRefresh();
                    MarkDesktopViewRefresh();
                } else {
                    if (wParam == 'V' && (GetKeyState(VK_CONTROL) & 0x8000)) {
                        std::vector<std::wstring> clipNames;
                        CollectClipboardDropFileNames(clipNames);
                        ClearExclusionsForNames(clipNames);
                        ClearBackgroundContextMenuState();
                    }
                    ClearAnchoredGuards();
                }
                break;
            }
            case WM_RBUTTONDOWN: {
                POINT pt{static_cast<short>(LOWORD(lParam)),
                         static_cast<short>(HIWORD(lParam))};
                ClearAnchoredGuardAtClientPoint(hWnd, pt);
                break;
            }
            case WM_RBUTTONUP: {
                POINT pt{};
                GetCursorPos(&pt);
                RecordContextMenuPoint(hWnd, pt, /*fromKeyboard=*/false);
                break;
            }
            case WM_CONTEXTMENU: {
                POINT pt{};
                bool fromKeyboard = (lParam == static_cast<LPARAM>(-1));
                if (!fromKeyboard) {
                    pt.x = static_cast<short>(LOWORD(lParam));
                    pt.y = static_cast<short>(HIWORD(lParam));
                } else {
                    GetCursorPos(&pt);
                }
                RecordContextMenuPoint(hWnd, pt, fromKeyboard,
                                       /*fromContextMenuMsg=*/true);
                break;
            }
            case WM_SETFOCUS: {
                ULONGLONG now = GetTickCount64();
                std::lock_guard<std::mutex> lock(g_excludeMutex);
                if (g_contextMenuPendingClose) {
                    if (g_lastContextMenuTick != 0 &&
                        now >= g_lastContextMenuTick &&
                        (now - g_lastContextMenuTick) <= kContextMenuOpenMaxMs) {
                        g_lastContextMenuTick = now;
                    }
                    g_contextMenuPendingClose = false;
                }
                break;
            }
            case WM_NCDESTROY: {
                ClearAnchoredGuards();
                ClearPendingReedit();
                ResetDesktopComCache();
                g_listViewSubclassed = false;
                g_hListView.store(nullptr);
                g_lvDropTargetPtr.store(nullptr);
                ScheduleDesktopReattach();
                break;
            }
            default:
                break;
        }
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK DesktopDefViewSubclassProc(HWND hWnd,
                                            UINT uMsg,
                                            WPARAM wParam,
                                            LPARAM lParam,
                                            DWORD_PTR dwRefData) {
    if (!g_unloading.load()) {
        switch (uMsg) {
            case WM_ENTERMENULOOP: {
                std::lock_guard<std::mutex> lock(g_excludeMutex);
                if (g_lastContextMenuOnBackground) {
                    g_inDesktopContextMenu = true;
                    g_contextMenuPendingClose = false;
                    g_lastContextMenuTick = GetTickCount64();
                } else {
                    g_inDesktopContextMenu = false;
                    g_contextMenuPendingClose = false;
                }
                break;
            }
            case WM_EXITMENULOOP: {
                std::lock_guard<std::mutex> lock(g_excludeMutex);
                g_inDesktopContextMenu = false;
                g_contextMenuPendingClose = false;
                if (g_lastContextMenuOnBackground) {
                    g_lastContextMenuTick = GetTickCount64();
                }
                break;
            }
            case WM_CONTEXTMENU: {
                HWND hLV = g_hListView.load();
                POINT pt{};
                bool fromKeyboard = (lParam == static_cast<LPARAM>(-1));
                if (!fromKeyboard) {
                    pt.x = static_cast<short>(LOWORD(lParam));
                    pt.y = static_cast<short>(HIWORD(lParam));
                } else {
                    GetCursorPos(&pt);
                }
                RecordContextMenuPoint(hLV, pt, fromKeyboard,
                                       /*fromContextMenuMsg=*/true);
                break;
            }
            case WM_NOTIFY: {
                auto* nmhdr = reinterpret_cast<const NMHDR*>(lParam);
                if (nmhdr && nmhdr->hwndFrom == g_hListView.load()) {
                    if (nmhdr->code == LVN_BEGINLABELEDITW ||
                        nmhdr->code == LVN_BEGINLABELEDITA) {
                        auto* disp =
                            reinterpret_cast<const NMLVDISPINFOW*>(lParam);
                        RecordLabelEditByListViewIndex(nmhdr->hwndFrom,
                                                       disp->item.iItem);
                        ULONGLONG now = GetTickCount64();
                        bool suppressReeditCancel =
                            g_inSelfPositioning ||
                            (!g_reeditSuppressKeyLower.empty() &&
                             now <= g_reeditSuppressExpireTick &&
                             g_editingItemKeyLower == g_reeditSuppressKeyLower);
                        if (!suppressReeditCancel && g_editingNewItemToAnchor &&
                            !g_editingItemKeyLower.empty()) {
                            // A newly created non-excluded item (e.g. archive
                            // from right-click Compress) bypassed LVM_EDITLABEL
                            // via internal IListView::EditLabel and is about to
                            // open a rename box at the default slot. Cancel
                            // this default-slot edit only when Auto Arrange is
                            // off and we can keep a fallback PIDL to re-open
                            // rename even if anchoring does not proceed.
                            IFolderView2* pFv2 = GetDesktopFolderView2Cached();
                            DWORD folderFlags = 0;
                            bool autoArrangeOn =
                                pFv2 &&
                                SUCCEEDED(pFv2->GetCurrentFolderFlags(
                                    &folderFlags)) &&
                                ((folderFlags & FWF_AUTOARRANGE) != 0);
                            PITEMID_CHILD fallbackPidl = nullptr;
                            if (!autoArrangeOn && pFv2 &&
                                disp->item.iItem >= 0 &&
                                SUCCEEDED(
                                    pFv2->Item(disp->item.iItem,
                                               &fallbackPidl)) &&
                                fallbackPidl) {
                                ClearPendingReedit();
                                g_pendingReeditItemKeyLower =
                                    g_editingItemKeyLower;
                                g_pendingReeditFallbackPidl = fallbackPidl;
                                g_pendingReeditExpireTick = now + 2000;
                                g_editingNewItemToAnchor = false;
                                g_labelEditShouldExclude = false;
                                HWND hMsg = g_hMsgWnd.load();
                                if (hMsg && !g_unloading.load()) {
                                    SetTimer(hMsg, kTimerReeditFallback, 1500,
                                             nullptr);
                                }
                                PostImmediateDesktopSync();
                                Wh_Log(L"Canceled default-slot label edit for "
                                       L"[%ls]; anchoring to target column "
                                       L"first",
                                       g_pendingReeditItemKeyLower.c_str());
                                return TRUE;
                            }
                            if (fallbackPidl) {
                                CoTaskMemFree(fallbackPidl);
                            }
                        }
                    } else if (nmhdr->code == LVN_ENDLABELEDITW) {
                        auto* disp =
                            reinterpret_cast<const NMLVDISPINFOW*>(lParam);
                        HandleEndLabelEdit(disp ? disp->item.pszText : nullptr);
                    } else if (nmhdr->code == LVN_ENDLABELEDITA) {
                        auto* disp =
                            reinterpret_cast<const NMLVDISPINFOA*>(lParam);
                        if (disp && disp->item.pszText &&
                            disp->item.pszText[0] != '\0') {
                            WCHAR wideBuf[MAX_PATH] = {};
                            if (MultiByteToWideChar(
                                    CP_ACP, 0, disp->item.pszText, -1, wideBuf,
                                    ARRAYSIZE(wideBuf)) > 0) {
                                HandleEndLabelEdit(wideBuf);
                            } else {
                                HandleEndLabelEdit(nullptr);
                            }
                        } else {
                            HandleEndLabelEdit(nullptr);
                        }
                    } else if (nmhdr->code == LVN_BEGINDRAG ||
                               nmhdr->code == LVN_BEGINRDRAG) {
                        ClearAnchoredGuards();
                    }
                }
                break;
            }
            case WM_NCDESTROY: {
                ClearAnchoredGuards();
                ClearPendingReedit();
                ResetDesktopComCache();
                g_defViewSubclassed = false;
                g_hDefView.store(nullptr);
                g_defViewDropTargetPtr.store(nullptr);
                g_desktopDropTargetPtr.store(nullptr);
                ScheduleDesktopReattach();
                break;
            }
            default:
                break;
        }
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// ============================================================================
// SHChangeNotify Handling & Desktop-Thread Message Window
// ============================================================================

std::wstring GetPathFromPidl(PCIDLIST_ABSOLUTE pidl) {
    if (!pidl) {
        return {};
    }
    WCHAR path[MAX_PATH * 2] = {};
    if (!SHGetPathFromIDListW(pidl, path) || path[0] == L'\0') {
        return {};
    }
    return ToLower(path);
}

void HandleShellChangeNotify(WPARAM wParam, LPARAM lParam) {
    PIDLIST_ABSOLUTE* ppidl = nullptr;
    LONG event = 0;
    HANDLE hLock = SHChangeNotification_Lock(
        reinterpret_cast<HANDLE>(wParam), static_cast<DWORD>(lParam), &ppidl,
        &event);
    if (!hLock) {
        return;
    }

    std::wstring path1 = (ppidl && ppidl[0]) ? GetPathFromPidl(ppidl[0]) : L"";
    std::wstring path2 = (ppidl && ppidl[1]) ? GetPathFromPidl(ppidl[1]) : L"";
    SHChangeNotification_Unlock(hLock);

    bool needSync = false;

    if (event & (SHCNE_RENAMEITEM | SHCNE_RENAMEFOLDER)) {
        std::wstring oldNameLower;
        std::wstring newNameLower;
        bool oldOnDesktop = IsDirectChildOfDesktop(path1, &oldNameLower);
        bool newOnDesktop = IsDirectChildOfDesktop(path2, &newNameLower);

        if (oldOnDesktop && newOnDesktop) {
            if (g_knownItems.find(oldNameLower) != g_knownItems.end()) {
                // Existing desktop item renamed by user (e.g. F2 or finishing
                // right-click New rename): update baseline without moving it.
                bool wasDir = ((event & SHCNE_RENAMEFOLDER) != 0) ||
                              (g_knownDirectories.erase(oldNameLower) > 0);
                g_knownItems.erase(oldNameLower);
                g_knownItemPaths.erase(oldNameLower);
                if (!wasDir) {
                    g_recentlyRemovedKnown[oldNameLower] =
                        GetTickCount64() + kRecentRemovedKnownTtlMs;
                } else {
                    g_knownDirectories.insert(newNameLower);
                }
                g_knownItems.insert(newNameLower);
                Wh_Log(L"Desktop rename tracked: [%ls] -> [%ls]",
                       oldNameLower.c_str(), newNameLower.c_str());
            } else if (g_knownItems.find(newNameLower) != g_knownItems.end()) {
                // Already handled via low-latency FS watcher / pre-paint sync.
            } else {
                // Previously untracked (e.g. ignored temp file like .crdownload)
                // renamed to final filename: trigger anchor check!
                Wh_Log(L"Temp/untracked file finalized on desktop: [%ls] -> [%ls]",
                       oldNameLower.c_str(), newNameLower.c_str());
                needSync = true;
            }
        } else if (newOnDesktop) {
            // Moved into desktop from another folder.
            if (g_knownItems.find(newNameLower) == g_knownItems.end()) {
                needSync = true;
            }
        } else if (oldOnDesktop) {
            g_knownItems.erase(oldNameLower);
            g_knownItemPaths.erase(oldNameLower);
            g_knownDirectories.erase(oldNameLower);
        }
    } else if (event & (SHCNE_CREATE | SHCNE_MKDIR)) {
        std::wstring nameLower;
        if (IsDirectChildOfDesktop(path1, &nameLower) &&
            g_knownItems.find(nameLower) == g_knownItems.end()) {
            needSync = true;
        }
    } else if (event & (SHCNE_DELETE | SHCNE_RMDIR)) {
        std::wstring nameLower;
        if (IsDirectChildOfDesktop(path1, &nameLower)) {
            bool wasDir = ((event & SHCNE_RMDIR) != 0) ||
                          (g_knownDirectories.erase(nameLower) > 0);
            if (!wasDir && g_knownItems.find(nameLower) != g_knownItems.end()) {
                g_recentlyRemovedKnown[nameLower] =
                    GetTickCount64() + kRecentRemovedKnownTtlMs;
            }
            g_knownItems.erase(nameLower);
            g_knownItemPaths.erase(nameLower);
            g_pendingViewItems.erase(nameLower);
        }
    } else if (event & SHCNE_UPDATEDIR) {
        std::wstring dirLower = path1;
        while (!dirLower.empty() && dirLower.back() == L'\\') {
            dirLower.pop_back();
        }
        if ((!g_desktopUserDirLower.empty() &&
             dirLower == g_desktopUserDirLower) ||
            (!g_desktopPublicDirLower.empty() &&
             dirLower == g_desktopPublicDirLower)) {
            needSync = true;
        }
    }

    if (needSync) {
        PostImmediateDesktopSync();
    }
}

// ============================================================================
// Low-Latency Desktop Directory Watcher (ReadDirectoryChangesW, Overlapped)
// ============================================================================

struct DirWatchSlot {
    std::wstring dirPath;
    HANDLE hDir = INVALID_HANDLE_VALUE;
    HANDLE hEvent = nullptr;
    OVERLAPPED ov{};
    alignas(DWORD) BYTE buffer[16384]{};
    bool pendingIo = false;
    std::wstring pendingRenameOldLower;
};

void CloseDirWatchSlot(DirWatchSlot& slot) {
    if (slot.hDir != INVALID_HANDLE_VALUE) {
        if (slot.pendingIo) {
            CancelIoEx(slot.hDir, &slot.ov);
            DWORD dummy = 0;
            GetOverlappedResult(slot.hDir, &slot.ov, &dummy, TRUE);
            slot.pendingIo = false;
        }
        CloseHandle(slot.hDir);
        slot.hDir = INVALID_HANDLE_VALUE;
    }
    if (slot.hEvent) {
        CloseHandle(slot.hEvent);
        slot.hEvent = nullptr;
    }
}

bool ArmDirWatchSlot(DirWatchSlot& slot) {
    if (slot.hDir == INVALID_HANDLE_VALUE || !slot.hEvent) {
        return false;
    }
    ResetEvent(slot.hEvent);
    ZeroMemory(&slot.ov, sizeof(slot.ov));
    slot.ov.hEvent = slot.hEvent;
    BOOL ok = ReadDirectoryChangesW(
        slot.hDir, slot.buffer, static_cast<DWORD>(sizeof(slot.buffer)),
        /*bWatchSubtree=*/FALSE,
        FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME |
            FILE_NOTIFY_CHANGE_ATTRIBUTES,
        nullptr, &slot.ov, nullptr);
    if (!ok && GetLastError() != ERROR_IO_PENDING) {
        slot.pendingIo = false;
        return false;
    }
    slot.pendingIo = true;
    return true;
}

void ProcessDirWatchBuffer(DirWatchSlot& slot, DWORD bytesTransferred) {
    if (bytesTransferred == 0) {
        // Buffer overflow fallback: trigger a full sync check.
        PostImmediateDesktopSync();
        return;
    }

    std::vector<FsEvent> localEvents;
    bool shouldNotify = false;

    const BYTE* ptr = slot.buffer;
    while (true) {
        const auto* fni =
            reinterpret_cast<const FILE_NOTIFY_INFORMATION*>(ptr);
        size_t chars = fni->FileNameLength / sizeof(WCHAR);
        if (chars > 0) {
            std::wstring rawName(fni->FileName, chars);
            // Only care about direct children of Desktop (no path separators).
            if (rawName.find_first_of(L"\\/") == std::wstring::npos &&
                _wcsicmp(rawName.c_str(), L"desktop.ini") != 0) {
                std::wstring lower = ToLower(rawName);
                auto isHiddenOrSystem = [&slot, &rawName]() -> bool {
                    std::wstring fullPath = slot.dirPath + L"\\" + rawName;
                    DWORD attrs = GetFileAttributesW(fullPath.c_str());
                    return attrs != INVALID_FILE_ATTRIBUTES &&
                           (attrs &
                            (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) !=
                               0;
                };
                switch (fni->Action) {
                    case FILE_ACTION_ADDED: {
                        if (!isHiddenOrSystem()) {
                            localEvents.push_back(
                                FsEvent{FsEventType::Added, lower, {}});
                            shouldNotify = true;
                        }
                        break;
                    }
                    case FILE_ACTION_REMOVED: {
                        localEvents.push_back(
                            FsEvent{FsEventType::Removed, lower, {}});
                        break;
                    }
                    case FILE_ACTION_RENAMED_OLD_NAME: {
                        slot.pendingRenameOldLower = std::move(lower);
                        break;
                    }
                    case FILE_ACTION_RENAMED_NEW_NAME: {
                        if (!slot.pendingRenameOldLower.empty()) {
                            localEvents.push_back(
                                FsEvent{FsEventType::Renamed,
                                        std::move(slot.pendingRenameOldLower),
                                        lower});
                            slot.pendingRenameOldLower.clear();
                            if (!isHiddenOrSystem()) {
                                shouldNotify = true;
                            }
                        } else if (!isHiddenOrSystem()) {
                            localEvents.push_back(
                                FsEvent{FsEventType::Added, lower, {}});
                            shouldNotify = true;
                        }
                        break;
                    }
                    case FILE_ACTION_MODIFIED: {
                        // Catch archives/extractors that create a target file
                        // or folder hidden and unhide it once extraction ends.
                        if (!isHiddenOrSystem()) {
                            localEvents.push_back(
                                FsEvent{FsEventType::Added, lower, {}});
                            shouldNotify = true;
                        }
                        break;
                    }
                    default:
                        break;
                }
            }
        }

        if (fni->NextEntryOffset == 0) {
            break;
        }
        if (static_cast<size_t>((ptr - slot.buffer) + fni->NextEntryOffset) >=
            bytesTransferred) {
            break;
        }
        ptr += fni->NextEntryOffset;
    }

    if (!localEvents.empty()) {
        std::lock_guard<std::mutex> lock(g_fsMutex);
        g_fsEvents.insert(g_fsEvents.end(),
                          std::make_move_iterator(localEvents.begin()),
                          std::make_move_iterator(localEvents.end()));
    }

    if (shouldNotify) {
        // Arm the lock-free pre-paint flag immediately (within <1ms of disk
        // creation) and also post an immediate sync message as fallback.
        PostImmediateDesktopSync();
    }
}

DWORD WINAPI DesktopFsWatchThreadProc(LPVOID) {
    std::vector<std::wstring> dirs;
    std::wstring userDir = GetDesktopKnownFolderLower(FOLDERID_Desktop);
    std::wstring publicDir = GetDesktopKnownFolderLower(FOLDERID_PublicDesktop);
    if (!userDir.empty()) {
        dirs.push_back(std::move(userDir));
    }
    if (!publicDir.empty() &&
        (dirs.empty() || dirs[0] != publicDir)) {
        dirs.push_back(std::move(publicDir));
    }

    std::vector<DirWatchSlot> slots(dirs.size());
    for (size_t i = 0; i < dirs.size(); ++i) {
        slots[i].dirPath = dirs[i];
        slots[i].hDir = CreateFileW(
            dirs[i].c_str(), FILE_LIST_DIRECTORY,
            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
            OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED,
            nullptr);
        if (slots[i].hDir == INVALID_HANDLE_VALUE) {
            Wh_Log(L"FS watcher failed to open [%ls]: %lu", dirs[i].c_str(),
                   GetLastError());
            continue;
        }
        slots[i].hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!slots[i].hEvent || !ArmDirWatchSlot(slots[i])) {
            CloseDirWatchSlot(slots[i]);
        } else {
            Wh_Log(L"FS watcher active on [%ls]", dirs[i].c_str());
        }
    }

    while (!g_unloading.load()) {
        HANDLE waitHandles[3] = {};
        size_t slotMap[3] = {};
        DWORD waitCount = 0;

        if (g_stopEvent) {
            waitHandles[waitCount++] = g_stopEvent;
        }
        for (size_t i = 0; i < slots.size() && waitCount < 3; ++i) {
            if (slots[i].pendingIo && slots[i].hEvent) {
                slotMap[waitCount] = i;
                waitHandles[waitCount++] = slots[i].hEvent;
            }
        }

        if (waitCount <= (g_stopEvent ? 1u : 0u)) {
            break;
        }

        DWORD waitRes =
            WaitForMultipleObjects(waitCount, waitHandles, FALSE, INFINITE);
        if (g_unloading.load()) {
            break;
        }
        if (waitRes == WAIT_OBJECT_0 && g_stopEvent) {
            break;
        }
        if (waitRes > WAIT_OBJECT_0 &&
            waitRes < WAIT_OBJECT_0 + waitCount) {
            size_t idx = slotMap[waitRes - WAIT_OBJECT_0];
            auto& slot = slots[idx];
            slot.pendingIo = false;
            DWORD bytes = 0;
            if (GetOverlappedResult(slot.hDir, &slot.ov, &bytes, FALSE)) {
                ProcessDirWatchBuffer(slot, bytes);
            } else {
                DWORD err = GetLastError();
                if (err == ERROR_NOTIFY_ENUM_DIR) {
                    PostImmediateDesktopSync();
                } else if (err == ERROR_OPERATION_ABORTED) {
                    break;
                }
            }
            if (!g_unloading.load()) {
                ArmDirWatchSlot(slot);
            }
        } else {
            break;
        }
    }

    for (auto& slot : slots) {
        CloseDirWatchSlot(slot);
    }
    Wh_Log(L"FS watcher thread exited");
    return 0;
}

void StartDesktopFsWatcher() {
    if (g_fsWatchThread || g_unloading.load()) {
        return;
    }
    g_fsWatchThread = CreateThread(nullptr, 0, DesktopFsWatchThreadProc,
                                   nullptr, 0, nullptr);
}

ULONG RegisterDesktopFolderNotify(HWND hMsgWnd, REFKNOWNFOLDERID rfid) {
    CoTaskMemPtr<ITEMIDLIST> pidl;
    if (FAILED(SHGetKnownFolderIDList(rfid, 0, nullptr, pidl.Put())) || !pidl) {
        return 0;
    }

    SHChangeNotifyEntry entry{};
    entry.pidl = pidl.Get();
    entry.fRecursive = FALSE;

    return SHChangeNotifyRegister(
        hMsgWnd,
        SHCNRF_ShellLevel | SHCNRF_InterruptLevel | SHCNRF_NewDelivery,
        SHCNE_CREATE | SHCNE_MKDIR | SHCNE_DELETE | SHCNE_RMDIR |
            SHCNE_RENAMEITEM | SHCNE_RENAMEFOLDER | SHCNE_UPDATEDIR,
        WM_APP_SHCHANGE, 1, &entry);
}

void ScheduleDesktopReattach() {
    if (g_unloading.load()) {
        return;
    }
    HWND hMsg = g_hMsgWnd.load();
    if (hMsg && IsWindow(hMsg)) {
        g_reattachRetryCount = 0;
        SetTimer(hMsg, kTimerReattachDesktop, 500, nullptr);
    }
}

bool TryReattachDesktopOnCurrentThread(HWND hMsgWnd) {
    HWND hDefView = nullptr;
    HWND hListView = nullptr;
    if (!FindDesktopWindows(&hDefView, &hListView) || !IsWindow(hDefView) ||
        !IsWindow(hListView)) {
        g_reattachRetryCount++;
        if (g_reattachRetryCount >= kMaxReattachRetries) {
            KillTimer(hMsgWnd, kTimerReattachDesktop);
            Wh_Log(L"Stopped waiting to reattach desktop view after %d attempts",
                   g_reattachRetryCount);
        }
        return false;
    }

    if (GetWindowThreadProcessId(hDefView, nullptr) != GetCurrentThreadId()) {
        KillTimer(hMsgWnd, kTimerReattachDesktop);
        Wh_Log(L"Recreated desktop view belongs to a different thread; "
               L"stopping reattach timer");
        return false;
    }

    HWND oldDef = g_hDefView.load();
    if (g_defViewSubclassed && oldDef && oldDef != hDefView &&
        IsWindow(oldDef)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            oldDef, DesktopDefViewSubclassProc);
        g_defViewSubclassed = false;
    }
    HWND oldLV = g_hListView.load();
    if (g_listViewSubclassed && oldLV && oldLV != hListView &&
        IsWindow(oldLV)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            oldLV, DesktopListViewSubclassProc);
        g_listViewSubclassed = false;
    }

    g_hDefView.store(hDefView);
    g_hListView.store(hListView);
    g_desktopThreadId.store(GetCurrentThreadId());

    ResetDesktopComCache();

    if (!g_defViewSubclassed &&
        WindhawkUtils::SetWindowSubclassFromAnyThread(
            hDefView, DesktopDefViewSubclassProc, 0)) {
        g_defViewSubclassed = true;
    }
    if (!g_listViewSubclassed &&
        WindhawkUtils::SetWindowSubclassFromAnyThread(
            hListView, DesktopListViewSubclassProc, 0)) {
        g_listViewSubclassed = true;
    }

    ComPtr<IShellView> spView;
    AcquireDesktopShellView(spView);
    if (InstallDesktopComHooks(spView.Get(), hDefView, hListView,
                               /*allowRebind=*/true) &&
        !g_unloading.load()) {
        Wh_ApplyHookOperations();
    }

    ClearAnchoredGuards();
    ClearPendingReedit();
    g_lastObservedLvCount = -1;
    g_baselineLoaded.store(false);
    SyncDesktopAndAnchorNewItems(/*fromPrePaint=*/false);
    if (!g_baselineLoaded.load()) {
        SetTimer(hMsgWnd, kTimerRetryInit, 1000, nullptr);
    }

    KillTimer(hMsgWnd, kTimerReattachDesktop);
    g_reattachRetryCount = 0;
    Wh_Log(L"Reattached to recreated desktop view (DefView=%p, ListView=%p)",
           hDefView, hListView);
    return true;
}

void CleanupOnDesktopThread(HWND hMsgWnd) {
    if (hMsgWnd) {
        KillTimer(hMsgWnd, kTimerSyncDesktop);
        KillTimer(hMsgWnd, kTimerRetryInit);
        KillTimer(hMsgWnd, kTimerPendingFlush);
        KillTimer(hMsgWnd, kTimerGuardCheck);
        KillTimer(hMsgWnd, kTimerReeditFallback);
        KillTimer(hMsgWnd, kTimerReattachDesktop);
    }
    g_pendingFlushTimerActive = false;
    g_guardCheckTimerActive = false;
    g_reattachRetryCount = 0;

    if (g_shNotifyUser) {
        SHChangeNotifyDeregister(g_shNotifyUser);
        g_shNotifyUser = 0;
    }
    if (g_shNotifyPublic) {
        SHChangeNotifyDeregister(g_shNotifyPublic);
        g_shNotifyPublic = 0;
    }

    HWND hLV = g_hListView.load();
    if (g_listViewSubclassed && hLV && IsWindow(hLV)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            hLV, DesktopListViewSubclassProc);
    }
    g_listViewSubclassed = false;

    HWND hDef = g_hDefView.load();
    if (g_defViewSubclassed && hDef && IsWindow(hDef)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(
            hDef, DesktopDefViewSubclassProc);
    }
    g_defViewSubclassed = false;

    ClearAnchoredGuards();
    ResetDesktopComCache();

    g_knownItems.clear();
    g_knownItemPaths.clear();
    g_knownDirectories.clear();
    g_knownVirtualItems.clear();
    g_pendingViewItems.clear();
    g_recentlyRemovedKnown.clear();
    g_lastViewRefreshTick = 0;
    g_viewIncompleteStartTick = 0;
    g_inViewRefresh = false;
    g_labelEditShouldExclude = false;
    g_editingNewItemToAnchor = false;
    g_labelEditOrigExtLower.clear();
    g_editingItemKeyLower.clear();
    ClearPendingReedit();
    g_reeditSuppressKeyLower.clear();
    g_reeditSuppressExpireTick = 0;
    g_lvDropTargetPtr.store(nullptr);
    g_defViewDropTargetPtr.store(nullptr);
    g_desktopDropTargetPtr.store(nullptr);
    {
        std::lock_guard<std::mutex> lock(g_excludeMutex);
        g_activeDesktopDragTarget = nullptr;
        g_activeDesktopDragDataObj = nullptr;
        g_activeDesktopDragTick = 0;
        g_activeDesktopDragHasMouseBtn = false;
    }
    g_lastObservedLvCount = -1;
    g_pendingAnchorCheck.store(false, std::memory_order_release);
    g_syncQueued.store(false, std::memory_order_release);
    g_baselineLoaded.store(false);

    if (hMsgWnd) {
        DestroyWindow(hMsgWnd);
    }
    g_hMsgWnd.store(nullptr);
}

LRESULT CALLBACK MsgWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_APP_SHCHANGE:
            if (!g_unloading.load()) {
                HandleShellChangeNotify(wParam, lParam);
            }
            return 0;

        case WM_APP_SYNC_NOW:
            g_syncQueued.store(false, std::memory_order_release);
            if (!g_unloading.load()) {
                SyncDesktopAndAnchorNewItems(/*fromPrePaint=*/false);
            }
            return 0;

        case WM_APP_REEDIT_ITEM:
            if (!g_unloading.load() && g_pendingReeditPidl) {
                PITEMID_CHILD pidl = g_pendingReeditPidl;
                POINT pos = g_pendingReeditPos;
                bool hasPos = g_pendingReeditHasPos;
                g_pendingReeditPidl = nullptr;
                g_pendingReeditPos = {};
                g_pendingReeditHasPos = false;
                if (IFolderView2* pFv2 = GetDesktopFolderView2Cached()) {
                    PCUITEMID_CHILD onePidl[1] = {pidl};
                    POINT onePt = pos;
                    DWORD flags = SVSI_SELECT | SVSI_DESELECTOTHERS |
                                  SVSI_ENSUREVISIBLE | SVSI_EDIT;
                    if (hasPos) {
                        flags |= SVSI_POSITIONITEM;
                    }
                    g_inSelfPositioning = true;
                    pFv2->SelectAndPositionItems(
                        1, onePidl, hasPos ? &onePt : nullptr, flags);
                    g_inSelfPositioning = false;
                }
                CoTaskMemFree(pidl);
            }
            return 0;

        case WM_APP_SETTINGS_CHANGED:
            if (!g_unloading.load()) {
                ClearAnchoredGuards();
                LoadSettings();
            }
            return 0;

        case WM_APP_CLEANUP:
            CleanupOnDesktopThread(hWnd);
            return 0;

        case WM_TIMER:
            if (wParam == kTimerSyncDesktop) {
                KillTimer(hWnd, kTimerSyncDesktop);
                if (!g_unloading.load()) {
                    SyncDesktopAndAnchorNewItems(/*fromPrePaint=*/false);
                }
                return 0;
            }
            if (wParam == kTimerPendingFlush) {
                if (g_unloading.load()) {
                    SetPendingFlushTimer(false);
                    return 0;
                }
                SyncDesktopAndAnchorNewItems(/*fromPrePaint=*/false);
                return 0;
            }
            if (wParam == kTimerGuardCheck) {
                if (g_unloading.load() || g_recentAnchoredGuards.empty()) {
                    SetGuardCheckTimer(false);
                    return 0;
                }
                if (!g_inViewRefresh && !g_inSelfPositioning) {
                    IFolderView2* pFv2 = GetDesktopFolderView2Cached();
                    if (pFv2) {
                        CheckAnchoredGuardsBeforePaint(g_hListView.load(), pFv2);
                    }
                }
                return 0;
            }
            if (wParam == kTimerRetryInit) {
                if (g_unloading.load()) {
                    KillTimer(hWnd, kTimerRetryInit);
                    return 0;
                }
                SyncDesktopAndAnchorNewItems(/*fromPrePaint=*/false);
                if (g_baselineLoaded.load()) {
                    KillTimer(hWnd, kTimerRetryInit);
                }
                return 0;
            }
            if (wParam == kTimerReeditFallback) {
                KillTimer(hWnd, kTimerReeditFallback);
                if (!g_unloading.load()) {
                    TriggerPendingReeditFallbackIfActive();
                }
                return 0;
            }
            if (wParam == kTimerReattachDesktop) {
                if (g_unloading.load()) {
                    KillTimer(hWnd, kTimerReattachDesktop);
                    return 0;
                }
                TryReattachDesktopOnCurrentThread(hWnd);
                return 0;
            }
            break;

        default:
            break;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

// Execute a callback synchronously on the thread owning targetWnd.
struct RunOnThreadPayload {
    void (*fn)(void*);
    void* param;
};

UINT GetRunOnThreadMsg() {
    static UINT msg =
        RegisterWindowMessageW(L"Windhawk_DesktopColumnAnchor_RunOnThread");
    return msg;
}

LRESULT CALLBACK RunOnThreadHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        auto* cwp = reinterpret_cast<CWPSTRUCT*>(lParam);
        if (cwp && cwp->message == GetRunOnThreadMsg()) {
            auto* payload = reinterpret_cast<RunOnThreadPayload*>(cwp->lParam);
            if (payload && payload->fn) {
                payload->fn(payload->param);
            }
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

bool RunOnWindowThread(HWND hTargetWnd, void (*fn)(void*), void* param) {
    if (!hTargetWnd || !IsWindow(hTargetWnd) || !fn) {
        return false;
    }
    DWORD targetTid = GetWindowThreadProcessId(hTargetWnd, nullptr);
    if (targetTid == 0) {
        return false;
    }
    if (targetTid == GetCurrentThreadId()) {
        fn(param);
        return true;
    }

    HHOOK hHook = SetWindowsHookExW(WH_CALLWNDPROC, RunOnThreadHookProc,
                                    nullptr, targetTid);
    if (!hHook) {
        return false;
    }

    RunOnThreadPayload payload{fn, param};
    SendMessageW(hTargetWnd, GetRunOnThreadMsg(), 0,
                 reinterpret_cast<LPARAM>(&payload));
    UnhookWindowsHookEx(hHook);
    return true;
}

// ============================================================================
// Desktop Attachment & Initialization
// ============================================================================

struct AttachContext {
    bool calledFromModInit = false;
    bool hooksNeedApply = false;
    bool succeeded = false;
};

void AttachOnDesktopThread(void* rawCtx) {
    auto* ctx = static_cast<AttachContext*>(rawCtx);
    if (g_unloading.load()) {
        return;
    }

    HWND hDefView = nullptr;
    HWND hListView = nullptr;
    if (!FindDesktopWindows(&hDefView, &hListView)) {
        return;
    }

    g_hDefView.store(hDefView);
    g_hListView.store(hListView);
    g_desktopThreadId.store(GetCurrentThreadId());

    g_desktopUserDirLower = GetDesktopKnownFolderLower(FOLDERID_Desktop);
    g_desktopPublicDirLower = GetDesktopKnownFolderLower(FOLDERID_PublicDesktop);

    // Create message-only window owned by the desktop thread.
    HWND hMsg = CreateWindowExW(0, kMsgWindowClassName, L"", 0, 0, 0, 0, 0,
                                HWND_MESSAGE, nullptr, GetModInstance(),
                                nullptr);
    if (!hMsg) {
        Wh_Log(L"CreateWindowExW for message window failed: %lu",
               GetLastError());
        return;
    }
    g_hMsgWnd.store(hMsg);

    // Install COM hooks on desktop drop targets and IShellView.
    ComPtr<IShellView> spView;
    AcquireDesktopShellView(spView);
    if (InstallDesktopComHooks(spView.Get(), hDefView, hListView) &&
        !ctx->calledFromModInit) {
        ctx->hooksNeedApply = true;
    }

    // Subclass SHELLDLL_DefView and SysListView32.
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(
            hDefView, DesktopDefViewSubclassProc, 0)) {
        g_defViewSubclassed = true;
    }
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(
            hListView, DesktopListViewSubclassProc, 0)) {
        g_listViewSubclassed = true;
    }

    // Register shell change notifications for User Desktop & Public Desktop.
    g_shNotifyUser = RegisterDesktopFolderNotify(hMsg, FOLDERID_Desktop);
    g_shNotifyPublic = RegisterDesktopFolderNotify(hMsg, FOLDERID_PublicDesktop);
    Wh_Log(L"SHChangeNotifyRegister user=%lu public=%lu", g_shNotifyUser,
           g_shNotifyPublic);

    // Capture initial desktop baseline.
    SyncDesktopAndAnchorNewItems();
    if (!g_baselineLoaded.load()) {
        SetTimer(hMsg, kTimerRetryInit, 1000, nullptr);
    }

    ctx->succeeded = true;
}

bool TryAttachDesktop(bool calledFromModInit) {
    HWND hDefView = nullptr;
    HWND hListView = nullptr;
    if (!FindDesktopWindows(&hDefView, &hListView)) {
        return false;
    }

    AttachContext ctx{};
    ctx.calledFromModInit = calledFromModInit;
    if (!RunOnWindowThread(hDefView, AttachOnDesktopThread, &ctx)) {
        return false;
    }

    if (ctx.hooksNeedApply && !g_unloading.load()) {
        Wh_ApplyHookOperations();
    }

    if (ctx.succeeded && !g_unloading.load()) {
        StartDesktopFsWatcher();
    }

    return ctx.succeeded;
}

DWORD WINAPI DelayedInitThreadProc(LPVOID) {
    Wh_Log(L"Desktop not ready during Wh_ModInit; waiting for desktop view...");
    for (int attempt = 0; attempt < 240 && !g_unloading.load(); ++attempt) {
        if (TryAttachDesktop(/*calledFromModInit=*/false)) {
            Wh_Log(L"Delayed desktop attachment succeeded on attempt %d",
                   attempt + 1);
            return 0;
        }
        if (g_stopEvent &&
            WaitForSingleObject(g_stopEvent, 500) == WAIT_OBJECT_0) {
            return 0;
        }
    }
    Wh_Log(L"Stopped waiting for desktop view (non-desktop explorer instance)");
    return 0;
}

}  // namespace

// ============================================================================
// Windhawk Mod Lifecycle Entry Points
// ============================================================================

BOOL Wh_ModInit() {
    Wh_Log(L"Desktop Column Anchor (桌面列锚) initializing...");

    g_unloading.store(false);
    g_comHooksInstalled.store(false);
    g_hasDesktopViewDropHook.store(false);
    g_baselineLoaded.store(false);
    g_pendingAnchorCheck.store(false);
    g_syncQueued.store(false);
    g_lastGridCellW.store(0);
    g_lastGridCellH.store(0);

    WNDCLASSW wc{};
    wc.lpfnWndProc = MsgWndProc;
    wc.hInstance = GetModInstance();
    wc.lpszClassName = kMsgWindowClassName;
    if (!RegisterClassW(&wc)) {
        Wh_Log(L"RegisterClassW failed: %lu", GetLastError());
        return FALSE;
    }
    g_msgWndClassRegistered = true;

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);

    LoadSettings();

    // Hook Explorer drag-and-drop initiation APIs early in Wh_ModInit so
    // dragging files from any open folder window onto the desktop is captured
    // reliably even across Explorer UI threads and async drop operations.
    InstallProcessDragDropHooks();

    // If desktop windows are already up in this explorer.exe process, attach
    // synchronously inside Wh_ModInit so Windhawk applies hooks automatically.
    if (TryAttachDesktop(/*calledFromModInit=*/true)) {
        Wh_Log(L"Attached to desktop synchronously in Wh_ModInit");
        return TRUE;
    }

    // Explorer may still be initializing its desktop shell window, or this may
    // be a secondary explorer.exe window process. Wait briefly on a background
    // thread without blocking Explorer startup.
    g_initThread = CreateThread(nullptr, 0, DelayedInitThreadProc, nullptr, 0,
                                nullptr);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Settings changed");
    HWND hMsg = g_hMsgWnd.load();
    if (hMsg && IsWindow(hMsg)) {
        SendMessageW(hMsg, WM_APP_SETTINGS_CHANGED, 0, 0);
    } else {
        LoadSettings();
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"Wh_ModBeforeUninit");
    g_unloading.store(true);

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_initThread) {
        WaitForSingleObject(g_initThread, INFINITE);
        CloseHandle(g_initThread);
        g_initThread = nullptr;
    }
    if (g_fsWatchThread) {
        WaitForSingleObject(g_fsWatchThread, INFINITE);
        CloseHandle(g_fsWatchThread);
        g_fsWatchThread = nullptr;
    }
    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    HWND hMsg = g_hMsgWnd.load();
    if (hMsg && IsWindow(hMsg)) {
        SendMessageW(hMsg, WM_APP_CLEANUP, 0, 0);
    }
}

void Wh_ModUninit() {
    Wh_Log(L"Desktop Column Anchor (桌面列锚) uninitialized");
    if (g_msgWndClassRegistered) {
        UnregisterClassW(kMsgWindowClassName, GetModInstance());
        g_msgWndClassRegistered = false;
    }
}
