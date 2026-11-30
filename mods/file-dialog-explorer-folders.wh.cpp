// ==WindhawkMod==
// @id              file-dialog-explorer-folders
// @name            Explorer Folders in File Dialogs
// @description     Shows the folders you have open in File Explorer next to every Open/Save dialog, so you can jump to them with one click
// @version         1.6
// @author          Mulhamx4
// @github          https://github.com/Mulhamx4
// @homepage        https://github.com/Mulhamx4/windhawk-file-dialog-explorer-folders
// @include         *
// @compilerOptions -lole32 -loleaut32 -lshell32 -lgdi32 -ldwmapi -lcomctl32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Folders in File Dialogs

When an **Open** or **Save As** dialog appears in any program, a small panel
shows up next to it with:

![The panel next to Notepad's Save As dialog](https://raw.githubusercontent.com/Mulhamx4/windhawk-file-dialog-explorer-folders/cd60b23b0d17d0002532d78cd717a221a05796aa/images/screenshot.png)


* **The folders open in File Explorer right now.** The most recently used
  window comes first, and Windows 11 Explorer tabs are supported.
* **Recently used folders.**
* **Pinned folders** that always stay at the top, with the same numbers.

Click a folder and the dialog jumps there right away. If you typed a file
name in a Save dialog, the mod keeps it.

Right-click a folder to pin or unpin it, remove it from the recent list, open
it in File Explorer, or copy its path. Hover over a folder to see its full
path. Click the panel title to collapse the panel to a thin bar, and again to
expand it. The folder the dialog is showing right now is marked with a bar.

## Keyboard shortcuts (inside an Open/Save dialog)
* `Ctrl+G` jumps to the last active File Explorer folder.
* `Alt+1` … `Alt+9` jump to the numbered folders in the panel. Pinned folders
  come first, so their numbers don't change.

## Options
* **Auto-jump:** when a dialog opens, it goes straight to the folder you were
  last working on in File Explorer, or to the last folder you used in that
  program.
* **Quick Access:** also list the folders pinned or frequent in File
  Explorer's Quick Access.
* **Excluded programs:** programs where the mod stays off, for example
  `photoshop.exe`. Changes apply right away. (Windhawk's
  own process exclusion list, in the mod's *Advanced* tab, works too.)
* Light/dark theme (or follow Windows), English/Arabic interface, panel width,
  and number of recent folders.

## Notes
* The mod works with the standard Windows Open/Save dialogs, which almost all
  programs use. Programs that draw their own custom dialog are not supported.
* A program running as administrator can't read the File Explorer windows of
  a normal user session, so only the recent folders are shown for it.
* Clicking a folder only moves the dialog there; it never presses Save or
  Open. In a "Select folder" dialog, press *Select Folder* yourself.
* Microsoft Office shows its own Save/Open page first. Click *Browse* (or
  *More options*) to get the Windows dialog, and the panel appears.
* The mod stays idle until a program loads the Windows file dialog library
  (comdlg32.dll), and it only acts on dialogs that belong to that library.

## How is this different from Quick Explorer Switcher?
[Quick Explorer Switcher](https://windhawk.net/mods/quick-explorer-switcher)
adds the open File Explorer folders *into* the dialog's navigation pane. This
mod doesn't change the dialog at all: it shows a separate panel next to it.
Both can be installed together. This mod also:
* works with the older Explorer-style dialogs, which Quick Explorer
  Switcher doesn't support;
* adds pinned, Quick Access and recent folders, which are useful when File
  Explorer isn't open;
* has number shortcuts (`Alt+1` … `Alt+9`) and `Ctrl+G`;
* can open each program's dialogs in the last folder used in that program.

---

## بالعربي
عند ظهور نافذة **فتح** أو **حفظ باسم** في أي برنامج، تظهر بجانبها لوحة فيها
المجلدات المفتوحة الآن في مستكشف الملفات والمجلدات المستخدمة مؤخراً. اضغط على
أي مجلد لتنتقل إليه النافذة فوراً، ويبقى اسم الملف الذي كتبته كما هو.
الاختصارات: `Ctrl+G` لآخر مجلد في المستكشف، و`Alt+1` … `Alt+9` للمجلدات المرقّمة.
اضغط بالزر الأيمن على أي مجلد لتثبيته أعلى اللوحة، أو حذفه من الحديثة، أو فتحه
في المستكشف، أو نسخ مساره. اضغط على عنوان اللوحة لتصغيرها أو تكبيرها.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showPanel: true
  $name: Show the folders panel
  $description: Show a panel with File Explorer folders next to Open/Save dialogs
- autoNavigate: false
  $name: Auto-jump when a dialog opens
  $description: When an Open/Save dialog appears, jump automatically to a folder (see the next option)
- autoNavigateTarget: explorer
  $name: Auto-jump target
  $options:
  - explorer: The last File Explorer folder
  - program: The last folder used in this program (else the last File Explorer folder)
- showQuickAccess: true
  $name: Show Quick Access folders
  $description: Also list the folders pinned or frequent in File Explorer's Quick Access
- excludedPrograms: [""]
  $name: Excluded programs
  $description: File names of programs where the mod does nothing, for example photoshop.exe
- hotkeys: true
  $name: Keyboard shortcuts
  $description: "Inside an Open/Save dialog: Ctrl+G jumps to the last Explorer folder, Alt+1 to Alt+9 jump to the numbered folders"
- showRecent: true
  $name: Show recent folders
  $description: Also list folders you used recently that are no longer open in File Explorer
- recentCount: 8
  $name: Number of recent folders
- panelWidth: 320
  $name: Panel width
  $description: Width of the panel, in pixels at 100% scaling (200 to 800)
- theme: auto
  $name: Theme
  $options:
  - auto: Follow Windows
  - light: Light
  - dark: Dark
- language: auto
  $name: Language
  $options:
  - auto: Follow Windows
  - en: English
  - ar: العربية (Arabic)
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <exdisp.h>
#include <servprov.h>
#include <shlobj.h>
#include <shobjidl.h>

#include <algorithm>
#include <atomic>
#include <string>
#include <unordered_map>
#include <vector>

// ---------------------------------------------------------------------------
// COM identifiers (defined locally to avoid depending on uuid libraries)
// ---------------------------------------------------------------------------
static const CLSID kCLSID_ShellWindows = {0x9BA05972, 0xF6A8, 0x11CF, {0xA4, 0x42, 0x00, 0xA0, 0xC9, 0x0A, 0x8F, 0x39}};
static const IID kIID_IShellWindows = {0x85CB6900, 0x4D95, 0x11CF, {0x96, 0x0C, 0x00, 0x80, 0xC7, 0xF4, 0xEE, 0x85}};
static const IID kIID_IWebBrowserApp = {0x0002DF05, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const IID kIID_IServiceProvider = {0x6D5140C1, 0x7436, 0x11CE, {0x80, 0x34, 0x00, 0xAA, 0x00, 0x60, 0x09, 0xFA}};
static const GUID kSID_STopLevelBrowser = {0x4C96BE40, 0x915C, 0x11CF, {0x99, 0xD3, 0x00, 0xAA, 0x00, 0x4A, 0xE8, 0x37}};
static const IID kIID_IShellBrowser = {0x000214E2, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const IID kIID_IFolderView = {0xCDE725B0, 0xCCC9, 0x4519, {0x91, 0x7E, 0x32, 0x5D, 0x72, 0xFA, 0xB4, 0xCE}};
static const IID kIID_IPersistFolder2 = {0x1AC3D9F0, 0x175C, 0x11D1, {0x95, 0xBE, 0x00, 0x60, 0x97, 0x97, 0xEA, 0x4F}};
static const IID kIID_IShellItem = {0x43826D1E, 0xE718, 0x42EE, {0xBC, 0x55, 0xA1, 0xE2, 0x61, 0xC3, 0x7B, 0xFE}};
static const IID kIID_IEnumShellItems = {0x70629033, 0xE363, 0x4A28, {0xA5, 0x67, 0x0D, 0xB7, 0x80, 0x06, 0xE6, 0xD7}};
static const GUID kBHID_EnumItems = {0x94F60519, 0x2850, 0x4924, {0xAA, 0x5A, 0xD1, 0x5E, 0x84, 0x86, 0x80, 0x39}};
constexpr wchar_t kQuickAccessFolder[] = L"shell:::{679f85cb-0220-4080-b29b-5540cc05aab6}";

template <typename T>
class ComPtr {
   public:
    ComPtr() = default;
    ~ComPtr() { Reset(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    T* Get() const { return p_; }
    T* operator->() const { return p_; }
    explicit operator bool() const { return p_ != nullptr; }
    T** Put() {
        Reset();
        return &p_;
    }
    void** PutVoid() { return reinterpret_cast<void**>(Put()); }
    void Reset() {
        if (p_) {
            p_->Release();
            p_ = nullptr;
        }
    }

   private:
    T* p_ = nullptr;
};

// ---------------------------------------------------------------------------
// Constants and state
// ---------------------------------------------------------------------------
constexpr wchar_t kPanelClass[] = L"WhFileDialogExplorerFoldersPanel";
constexpr wchar_t kMessageClass[] = L"WhFileDialogExplorerFoldersMessages";
constexpr UINT WM_APP_HOTKEY = WM_APP + 1;
constexpr UINT WM_APP_SETTINGS = WM_APP + 2;
constexpr UINT_PTR TIMER_WATCH = 1;
constexpr UINT_PTR TIMER_REFRESH = 2;
constexpr UINT_PTR TIMER_AUTONAV = 3;
constexpr UINT_PTR TIMER_TOOLTIP = 4;
constexpr UINT_PTR TIMER_FADE = 5;
constexpr WPARAM kNavMagic = 0x46444546;  // guards our registered message
constexpr int kHotkeyLastExplorer = 100;  // Ctrl+G; Alt+digit sends 0..8
constexpr size_t kMaxStoredRecent = 30;
constexpr size_t kMaxPinned = 20;
// Stored lists: "<key>Count" plus one value per entry, "<key>0", "<key>1"...
// (one value per entry works with portable Windhawk, whose INI storage can't
// hold line breaks). Keys from 1.4 and earlier held all entries in one
// newline-separated value; they are migrated once.
constexpr PCWSTR kRecentKey = L"recent";
constexpr PCWSTR kPinnedKey = L"pinned";
constexpr PCWSTR kProgramFoldersKey = L"program";  // entries are "app.exe|path"
constexpr PCWSTR kLegacyRecentKey = L"recentFolders";
constexpr PCWSTR kLegacyPinnedKey = L"pinnedFolders";
constexpr PCWSTR kLegacyProgramFoldersKey = L"programFolders";  // "app.exe\tpath" lines
constexpr PCWSTR kCollapsedKey = L"panelCollapsed";
constexpr size_t kMaxProgramFolders = 60;
constexpr int kMaxQuickAccess = 8;

enum MenuCommand : UINT {
    CMD_PIN = 1,
    CMD_UNPIN,
    CMD_REMOVE_RECENT,
    CMD_OPEN_EXPLORER,
    CMD_COPY_PATH,
};
constexpr int kFileNameComboId = 1148;    // cmb13
constexpr int kFileNameEditId = 1152;     // edt1

enum class Theme { Auto, Light, Dark };

enum class AutoTarget { Explorer, Program };

struct Settings {
    bool showPanel = true;
    bool autoNavigate = false;
    AutoTarget autoTarget = AutoTarget::Explorer;
    bool showQuickAccess = true;
    bool excluded = false;  // this program is in the excluded list
    bool hotkeys = true;
    bool showRecent = true;
    int recentCount = 8;
    int panelWidth = 320;
    Theme theme = Theme::Auto;
    bool arabic = false;
};

// To add a language: add a Strings table, then pick it in Str() and in the
// "language" setting.
struct Strings {
    PCWSTR title;
    PCWSTR pinnedSection;
    PCWSTR quickAccessSection;
    PCWSTR openSection;
    PCWSTR recentSection;
    PCWSTR noExplorer;
    PCWSTR menuPin;
    PCWSTR menuUnpin;
    PCWSTR menuRemoveRecent;
    PCWSTR menuOpenExplorer;
    PCWSTR menuCopyPath;
};

const Strings kStringsEn = {
    L"Explorer folders",
    L"PINNED",
    L"QUICK ACCESS",
    L"OPEN IN FILE EXPLORER",
    L"RECENT",
    L"No File Explorer windows are open.",
    L"Pin to top",
    L"Unpin",
    L"Remove from recent",
    L"Open in File Explorer",
    L"Copy path",
};
const Strings kStringsAr = {
    L"مجلدات المستكشف",
    L"مثبّتة",
    L"الوصول السريع",
    L"مفتوحة الآن في المستكشف",
    L"مستخدمة مؤخراً",
    L"لا توجد نوافذ مستكشف ملفات مفتوحة.",
    L"تثبيت في الأعلى",
    L"إلغاء التثبيت",
    L"حذف من المستخدمة مؤخراً",
    L"فتح في مستكشف الملفات",
    L"نسخ المسار",
};

enum class ItemKind { Section, Folder, Message };
enum class FolderSource { None, Pinned, QuickAccess, Open, Recent };

struct Item {
    ItemKind kind;
    std::wstring text;
    std::wstring path;
    HICON icon = nullptr;
    int number = 0;
    int top = 0;
    int height = 0;
    FolderSource source = FolderSource::None;
    bool current = false;  // the folder the dialog is showing
};

struct FolderInfo {
    std::wstring name;
    HICON icon = nullptr;
};

struct Colors {
    COLORREF bg, border, text, sub, hover, accent, section, separator;
};

// Shared with hooks running on dialog threads.
HANDLE g_thread;
HANDLE g_readyEvent;
DWORD g_threadId;
std::atomic<bool> g_workerStarted{false};
UINT g_navMsg;
std::atomic<HWND> g_msgWindow{nullptr};  // the worker's message-only window
std::atomic<HWND> g_curDlg{nullptr};
std::atomic<bool> g_hotkeysEnabled{true};
// Calls of our hook procedures still running on other threads. The worker
// waits for zero before it exits, so the mod isn't unloaded under them.
std::atomic<int> g_activeHookCalls{0};
// Sequence number of the dialog request currently allowed to run, so a
// request whose sender timed out can't run late.
std::atomic<unsigned> g_activeRequestSeq{0};

// Owned by the worker thread.
Settings g_settings;
HWND g_panel;
bool g_classRegistered;
HWINEVENTHOOK g_winEventHook;
HHOOK g_kbHook;
DWORD g_kbThread;
bool g_panelVisible;
bool g_dialogMoving;
RECT g_lastDlgRect;
UINT g_dpi = 96;
std::vector<Item> g_items;
std::wstring g_signature;
int g_contentHeight;
int g_hover = -1;
int g_pressed = -1;
int g_scroll;
bool g_trackingMouse;
bool g_pressedTitle;
bool g_collapsed;
bool g_menuOpen;
int g_fadeAlpha = 255;
int g_nonFileDialogTicks;  // Watch() ticks with a non-file #32770 in front
std::wstring g_exeName;                  // lower case, e.g. "notepad.exe"
std::vector<std::wstring> g_quickAccess;  // read once per dialog
std::vector<std::wstring> g_lastOpenFolders;  // Explorer folders at the last refresh
std::wstring g_autoNavTarget;            // chosen when the dialog appears
std::wstring g_lastRecordedFolder;
HWND g_tooltip;
int g_tooltipItem = -1;
std::unordered_map<std::wstring, FolderInfo> g_folderCache;
HFONT g_fontTitle, g_fontName, g_fontPath, g_fontSection, g_fontBadge;
UINT g_fontDpi;
Colors g_colors;

// Work done on the dialog's own thread (see RunOnDialogThread).
enum class DialogOp { Navigate, GetFolder };

struct DialogRequest {
    HWND dlg;
    DialogOp op;
    std::wstring path;  // in for Navigate, out for GetFolder
    bool done = false;
    unsigned seq = 0;
};

// Counts a hook procedure call for as long as the object lives.
struct HookCallScope {
    HookCallScope() { g_activeHookCalls++; }
    ~HookCallScope() { g_activeHookCalls--; }
    HookCallScope(const HookCallScope&) = delete;
    HookCallScope& operator=(const HookCallScope&) = delete;
};

void HideTooltip();
bool LoadCollapsed();

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------
const Strings& Str() {
    return g_settings.arabic ? kStringsAr : kStringsEn;
}

int Sc(int v) {
    return MulDiv(v, g_dpi, 96);
}

std::wstring GetClassStr(HWND hwnd) {
    wchar_t buf[64];
    int n = GetClassNameW(hwnd, buf, ARRAYSIZE(buf));
    return std::wstring(buf, n > 0 ? n : 0);
}

std::wstring ToLower(std::wstring s) {
    if (!s.empty()) {
        CharLowerBuffW(s.data(), static_cast<DWORD>(s.size()));
    }
    return s;
}

bool SamePath(const std::wstring& a, const std::wstring& b) {
    return CompareStringOrdinal(a.c_str(), -1, b.c_str(), -1, TRUE) == CSTR_EQUAL;
}

bool IsUncPath(const std::wstring& p) {
    return p.size() >= 2 && p[0] == L'\\' && p[1] == L'\\';
}

// UNC paths and mapped network drives. Touching them can block for a long
// time when the server is offline, so they're never checked.
bool IsRemotePath(const std::wstring& p) {
    if (IsUncPath(p)) {
        return true;
    }
    if (p.size() >= 2 && p[1] == L':') {
        wchar_t root[] = {p[0], L':', L'\\', L'\0'};
        return GetDriveTypeW(root) == DRIVE_REMOTE;
    }
    return false;
}

bool DirExistsQuick(const std::wstring& p) {
    if (IsRemotePath(p)) {
        return true;  // don't block on network paths
    }
    DWORD attr = GetFileAttributesW(p.c_str());
    return attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY);
}

bool IsOwnProcessWindow(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return pid == GetCurrentProcessId();
}

// The worker thread is per-monitor DPI aware (see WorkerThread), so all
// coordinates it handles are physical pixels, whatever the host program's
// own DPI awareness is.
void MakeThreadPerMonitorDpiAware() {
    // DPI_AWARENESS_CONTEXT values, written out so this doesn't depend on the
    // WINVER the headers are compiled with.
    const HANDLE kPerMonitorAwareV2 = reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-4));
    const HANDLE kPerMonitorAware = reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-3));
    using SetThreadDpiAwarenessContext_t = HANDLE(WINAPI*)(HANDLE);
    auto set = reinterpret_cast<SetThreadDpiAwarenessContext_t>(reinterpret_cast<void*>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext")));
    if (set) {  // Windows 10 1607 and later
        if (!set(kPerMonitorAwareV2)) {
            set(kPerMonitorAware);
        }
    }
}

// The effective DPI of the monitor that shows |rc| (physical coordinates).
UINT GetMonitorDpi(const RECT& rc) {
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto getDpiForMonitor = [] {
        HMODULE shcore = LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        return shcore ? reinterpret_cast<GetDpiForMonitor_t>(
                            reinterpret_cast<void*>(GetProcAddress(shcore, "GetDpiForMonitor")))
                      : nullptr;
    }();
    if (getDpiForMonitor) {
        UINT dpiX = 0;
        UINT dpiY = 0;
        HMONITOR monitor = MonitorFromRect(&rc, MONITOR_DEFAULTTONEAREST);
        if (SUCCEEDED(getDpiForMonitor(monitor, 0 /* MDT_EFFECTIVE_DPI */, &dpiX, &dpiY)) && dpiY) {
            return dpiY;
        }
    }
    HDC dc = GetDC(nullptr);
    UINT dpi = GetDeviceCaps(dc, LOGPIXELSY);
    ReleaseDC(nullptr, dc);
    return dpi ? dpi : 96;
}

void GetVisibleRect(HWND hwnd, RECT* rc) {
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, rc, sizeof(*rc)))) {
        GetWindowRect(hwnd, rc);
    }
}

HINSTANCE ModuleInstance() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&ModuleInstance), &module);
    return module;
}

// Searches all descendants of |parent|.
struct FindCtx {
    bool (*pred)(HWND, const void*);
    const void* data;
    HWND found;
};

BOOL CALLBACK FindChildProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<FindCtx*>(lParam);
    if (ctx->pred(hwnd, ctx->data)) {
        ctx->found = hwnd;
        return FALSE;
    }
    return TRUE;
}

HWND FindDescendant(HWND parent, bool (*pred)(HWND, const void*), const void* data) {
    FindCtx ctx{pred, data, nullptr};
    EnumChildWindows(parent, FindChildProc, reinterpret_cast<LPARAM>(&ctx));
    return ctx.found;
}

bool PredClassIs(HWND hwnd, const void* data) {
    return GetClassStr(hwnd) == static_cast<PCWSTR>(data);
}

bool PredIdIs(HWND hwnd, const void* data) {
    return GetDlgCtrlID(hwnd) == static_cast<int>(reinterpret_cast<INT_PTR>(data));
}

// Edits inside these containers belong to the address bar or search box.
bool IsInsideExcludedContainer(HWND hwnd, HWND root) {
    for (HWND p = GetParent(hwnd); p && p != root; p = GetParent(p)) {
        std::wstring cls = GetClassStr(p);
        if (cls == L"ReBarWindow32" || cls == L"Address Band Root" || cls == L"Breadcrumb Parent" ||
            cls == L"UniversalSearchBand" || cls == L"SearchEditBoxWrapperClass") {
            return true;
        }
    }
    return false;
}

bool PredFileNameEdit(HWND hwnd, const void* data) {
    HWND root = static_cast<HWND>(const_cast<void*>(data));
    return GetClassStr(hwnd) == L"Edit" && IsWindowVisible(hwnd) && !IsInsideExcludedContainer(hwnd, root);
}

HWND FindFileNameEdit(HWND dlg) {
    if (HWND combo = FindDescendant(dlg, PredIdIs, reinterpret_cast<const void*>(INT_PTR{kFileNameComboId}))) {
        if (GetClassStr(combo) == L"Edit") {
            return combo;
        }
        if (HWND edit = FindDescendant(combo, PredClassIs, L"Edit")) {
            return edit;
        }
    }
    if (HWND edit = FindDescendant(dlg, PredIdIs, reinterpret_cast<const void*>(INT_PTR{kFileNameEditId}))) {
        if (GetClassStr(edit) == L"Edit") {
            return edit;
        }
    }
    return FindDescendant(dlg, PredFileNameEdit, dlg);
}

// True when the dialog's procedure lives in comdlg32.dll. Both the
// IFileDialog (Vista and later) dialogs and the legacy GetOpenFileName /
// GetSaveFileName dialogs use comdlg32's dialog procedure (checked on
// Windows 11, x64 and x86), while message boxes and programs' own dialogs
// don't. Messages such as CWM_GETISHELLBROWSER are only sent to these.
bool IsCommonDialog(HWND hwnd) {
    HMODULE comdlg = GetModuleHandleW(L"comdlg32.dll");
    if (!comdlg) {
        return false;
    }
    LONG_PTR proc = GetWindowLongPtrW(hwnd, DWLP_DLGPROC);
    HMODULE owner = nullptr;
    return proc &&
           GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                              reinterpret_cast<LPCWSTR>(proc), &owner) &&
           owner == comdlg;
}

bool IsFileDialog(HWND hwnd) {
    if (!hwnd || !IsWindowVisible(hwnd) || GetClassStr(hwnd) != L"#32770" || !IsCommonDialog(hwnd)) {
        return false;
    }
    return FindDescendant(hwnd, PredClassIs, L"SHELLDLL_DefView") && FindFileNameEdit(hwnd);
}

// ---------------------------------------------------------------------------
// Settings and recent folders storage
// ---------------------------------------------------------------------------
bool IsSystemDarkMode() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size) == ERROR_SUCCESS) {
        return value == 0;
    }
    return false;
}

// Lower-case file name of this process, e.g. "notepad.exe".
std::wstring GetExeName() {
    wchar_t path[MAX_PATH * 2];
    DWORD n = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    std::wstring s(path, n < ARRAYSIZE(path) ? n : 0);
    size_t slash = s.find_last_of(L"\\/");
    return ToLower(slash == std::wstring::npos ? s : s.substr(slash + 1));
}

bool IsExcludedProgram(const std::wstring& exeName) {
    // Arrays are read by index; a missing index reads as "". The first entry
    // may be the empty default, so the list ends at the first empty entry
    // after it.
    for (int i = 0; i < 64; i++) {
        PCWSTR value = Wh_GetStringSetting(L"excludedPrograms[%d]", i);
        std::wstring name = value;
        Wh_FreeStringSetting(value);
        if (name.empty() && i > 0) {
            break;
        }
        name.erase(0, name.find_first_not_of(L" \t\""));
        name.erase(name.find_last_not_of(L" \t\"") + 1);
        size_t slash = name.find_last_of(L"\\/");  // accept full paths too
        if (slash != std::wstring::npos) {
            name = name.substr(slash + 1);
        }
        if (!name.empty() && ToLower(name) == exeName) {
            return true;
        }
    }
    return false;
}

void LoadSettings() {
    Settings s;
    s.showPanel = Wh_GetIntSetting(L"showPanel") != 0;
    s.autoNavigate = Wh_GetIntSetting(L"autoNavigate") != 0;
    s.showQuickAccess = Wh_GetIntSetting(L"showQuickAccess") != 0;
    s.excluded = IsExcludedProgram(g_exeName);
    PCWSTR target = Wh_GetStringSetting(L"autoNavigateTarget");
    if (wcscmp(target, L"program") == 0) {
        s.autoTarget = AutoTarget::Program;
    }
    Wh_FreeStringSetting(target);
    s.hotkeys = Wh_GetIntSetting(L"hotkeys") != 0;
    s.showRecent = Wh_GetIntSetting(L"showRecent") != 0;
    s.recentCount = std::clamp(Wh_GetIntSetting(L"recentCount"), 0, 20);
    s.panelWidth = std::clamp(Wh_GetIntSetting(L"panelWidth"), 200, 800);

    PCWSTR theme = Wh_GetStringSetting(L"theme");
    if (wcscmp(theme, L"light") == 0) {
        s.theme = Theme::Light;
    } else if (wcscmp(theme, L"dark") == 0) {
        s.theme = Theme::Dark;
    }
    Wh_FreeStringSetting(theme);

    PCWSTR lang = Wh_GetStringSetting(L"language");
    if (wcscmp(lang, L"ar") == 0) {
        s.arabic = true;
    } else if (wcscmp(lang, L"en") == 0) {
        s.arabic = false;
    } else {
        s.arabic = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_ARABIC;
    }
    Wh_FreeStringSetting(lang);

    g_settings = s;
    g_hotkeysEnabled = s.hotkeys;
    g_collapsed = LoadCollapsed();
}

// Newline-separated lists: the storage format of 1.4 and earlier, read only
// to migrate it.
std::vector<std::wstring> SplitLines(const std::wstring& all) {
    std::vector<std::wstring> list;
    size_t start = 0;
    while (start < all.size()) {
        size_t end = all.find(L'\n', start);
        if (end == std::wstring::npos) {
            end = all.size();
        }
        if (end > start) {
            list.push_back(all.substr(start, end - start));
        }
        start = end + 1;
    }
    return list;
}

std::wstring JoinLines(const std::vector<std::wstring>& list) {
    std::wstring joined;
    for (const auto& p : list) {
        joined += p;
        joined += L'\n';
    }
    return joined;
}

std::wstring LoadStoredString(PCWSTR key) {
    std::vector<wchar_t> buf(32768);  // one path per value, so this always fits
    size_t n = Wh_GetStringValue(key, buf.data(), buf.size());
    return std::wstring(buf.data(), std::min(n, buf.size()));
}

constexpr int kMaxStoredEntries = 200;

std::wstring EntryKey(PCWSTR key, size_t index) {
    return std::wstring(key) + std::to_wstring(index);
}

std::wstring CountKey(PCWSTR key) {
    return std::wstring(key) + L"Count";
}

// Every save writes a new "storageVersion". The lists are kept in memory and
// re-read only when that value changes, so a refresh costs one storage read
// instead of one per entry. Other processes' saves change it too.
constexpr PCWSTR kStorageVersionKey = L"storageVersion";

struct ListCache {
    bool valid = false;
    int version = 0;
    std::vector<std::wstring> list;  // as stored, in order
};
std::unordered_map<std::wstring, ListCache> g_listCache;  // worker thread only

int ReadStorageVersion() {
    return Wh_GetIntValue(kStorageVersionKey, 0);
}

// A new version value, different from |current|. It mixes the process id, a
// counter and the time, so two processes saving at once don't pick the same.
int NewStorageVersion(int current) {
    static unsigned s_counter = 0;
    unsigned mixed = (GetCurrentProcessId() * 2654435761u) ^ (++s_counter * 40503u) ^
                     static_cast<unsigned>(GetTickCount64());
    int version = static_cast<int>(mixed & 0x7FFFFFFF);
    if (version == 0 || version == current) {
        version = (current % 0x7FFFFFFE) + 1;
    }
    return version;
}

// A list is stored as "<key>Count" plus one value per entry ("<key>0"...).
std::vector<std::wstring> ReadListFromStorage(PCWSTR key) {
    std::vector<std::wstring> list;
    int count = std::clamp(Wh_GetIntValue(CountKey(key).c_str(), 0), 0, kMaxStoredEntries);
    for (int i = 0; i < count; i++) {
        std::wstring value = LoadStoredString(EntryKey(key, i).c_str());
        if (!value.empty()) {
            list.push_back(std::move(value));
        }
    }
    return list;
}

std::vector<std::wstring> LoadList(PCWSTR key) {
    int version = ReadStorageVersion();
    ListCache& cache = g_listCache[key];
    if (!cache.valid || cache.version != version) {
        cache.list = ReadListFromStorage(key);
        cache.version = version;
        cache.valid = true;
    }
    return cache.list;
}

// Writes only the entries that changed.
void SaveList(PCWSTR key, const std::vector<std::wstring>& list) {
    const std::vector<std::wstring> old = LoadList(key);
    const int storedCount = std::clamp(Wh_GetIntValue(CountKey(key).c_str(), 0), 0, kMaxStoredEntries);
    const size_t count = std::min(list.size(), static_cast<size_t>(kMaxStoredEntries));
    bool changed = false;
    for (size_t i = 0; i < count; i++) {
        if (i >= old.size() || old[i] != list[i]) {
            Wh_SetStringValue(EntryKey(key, i).c_str(), list[i].c_str());
            changed = true;
        }
    }
    if (static_cast<int>(count) != storedCount) {
        Wh_SetIntValue(CountKey(key).c_str(), static_cast<int>(count));
        changed = true;
    }
    for (size_t i = count; i < static_cast<size_t>(std::max(storedCount, static_cast<int>(old.size()))); i++) {
        Wh_DeleteValue(EntryKey(key, i).c_str());  // entries beyond the new end
        changed = true;
    }
    if (!changed) {
        return;
    }
    int version = NewStorageVersion(ReadStorageVersion());
    Wh_SetIntValue(kStorageVersionKey, version);
    ListCache& cache = g_listCache[key];
    cache.list.assign(list.begin(), list.begin() + count);
    cache.version = version;
    cache.valid = true;
}

// Moves a newline-separated list from 1.4 and earlier to the new format,
// once. |convert| adjusts each entry.
void MigrateLegacyList(PCWSTR legacyKey, PCWSTR key, wchar_t (*convert)(wchar_t) = nullptr) {
    std::wstring legacy = LoadStoredString(legacyKey);
    if (legacy.empty()) {
        return;
    }
    if (Wh_GetIntValue(CountKey(key).c_str(), -1) < 0) {
        std::vector<std::wstring> list = SplitLines(legacy);
        if (convert) {
            for (auto& entry : list) {
                std::transform(entry.begin(), entry.end(), entry.begin(), convert);
            }
        }
        SaveList(key, list);
    }
    Wh_DeleteValue(legacyKey);
}

void MigrateLegacyStorage() {
    MigrateLegacyList(kLegacyRecentKey, kRecentKey);
    MigrateLegacyList(kLegacyPinnedKey, kPinnedKey);
    // "app.exe<TAB>path" becomes "app.exe|path".
    MigrateLegacyList(kLegacyProgramFoldersKey, kProgramFoldersKey,
                      [](wchar_t c) { return c == L'\t' ? L'|' : c; });
}

bool ContainsPath(const std::vector<std::wstring>& list, const std::wstring& path) {
    return std::any_of(list.begin(), list.end(), [&](const std::wstring& p) { return SamePath(p, path); });
}

void RemovePath(std::vector<std::wstring>& list, const std::wstring& path) {
    list.erase(std::remove_if(list.begin(), list.end(), [&](const std::wstring& p) { return SamePath(p, path); }),
               list.end());
}

// Moves |folders| (ordered most recent first) to the front of |list|.
void PushFront(std::vector<std::wstring>& list, const std::vector<std::wstring>& folders, size_t maxSize) {
    for (auto it = folders.rbegin(); it != folders.rend(); ++it) {
        RemovePath(list, *it);
        list.insert(list.begin(), *it);
    }
    if (list.size() > maxSize) {
        list.resize(maxSize);
    }
}

std::vector<std::wstring> LoadRecent() {
    return LoadList(kRecentKey);
}

// |folders| is ordered most recent first.
void RememberFolders(const std::vector<std::wstring>& folders) {
    if (folders.empty()) {
        return;
    }
    std::vector<std::wstring> list = LoadRecent();
    std::vector<std::wstring> before = list;
    PushFront(list, folders, kMaxStoredRecent);
    if (list != before) {
        SaveList(kRecentKey, list);
    }
}

void ForgetRecent(const std::wstring& path) {
    std::vector<std::wstring> list = LoadRecent();
    RemovePath(list, path);
    SaveList(kRecentKey, list);
}

std::vector<std::wstring> LoadPinned() {
    return LoadList(kPinnedKey);
}

void SetPinned(const std::wstring& path, bool pinned) {
    std::vector<std::wstring> list = LoadPinned();
    RemovePath(list, path);
    if (pinned) {
        list.push_back(path);  // new pins go last so existing numbers stay
        if (list.size() > kMaxPinned) {
            list.erase(list.begin());
        }
    }
    SaveList(kPinnedKey, list);
}

bool LoadCollapsed() {
    return LoadStoredString(kCollapsedKey) == L"1";
}

void SaveCollapsed(bool collapsed) {
    Wh_SetStringValue(kCollapsedKey, collapsed ? L"1" : L"0");
}

// The last folder a dialog showed in each program ("app.exe|path" entries,
// most recent first; "|" can't appear in file names or paths).
std::wstring LoadProgramFolder(const std::wstring& exe) {
    for (const auto& line : LoadList(kProgramFoldersKey)) {
        size_t bar = line.find(L'|');
        if (bar != std::wstring::npos && line.compare(0, bar, exe) == 0) {
            return line.substr(bar + 1);
        }
    }
    return {};
}

void SaveProgramFolder(const std::wstring& exe, const std::wstring& path) {
    if (exe.empty() || path.empty()) {
        return;
    }
    std::vector<std::wstring> lines = LoadList(kProgramFoldersKey);
    const std::wstring prefix = exe + L"|";
    const std::wstring entry = prefix + path;
    auto it = std::find_if(lines.begin(), lines.end(),
                           [&](const std::wstring& l) { return l.compare(0, prefix.size(), prefix) == 0; });
    if (it != lines.end()) {
        if (*it == entry) {
            return;
        }
        *it = entry;  // in place, so only this one value is written
    } else {
        // A new program goes first; the oldest additions drop off the end.
        lines.insert(lines.begin(), entry);
        if (lines.size() > kMaxProgramFolders) {
            lines.resize(kMaxProgramFolders);
        }
    }
    SaveList(kProgramFoldersKey, lines);
}

// ---------------------------------------------------------------------------
// Reading the folders open in File Explorer
// ---------------------------------------------------------------------------
std::wstring GetBrowserFolderPath(IShellBrowser* browser) {
    ComPtr<IShellView> view;
    if (FAILED(browser->QueryActiveShellView(view.Put())) || !view) {
        return {};
    }
    ComPtr<IFolderView> folderView;
    if (FAILED(view->QueryInterface(kIID_IFolderView, folderView.PutVoid()))) {
        return {};
    }
    ComPtr<IPersistFolder2> persistFolder;
    if (FAILED(folderView->GetFolder(kIID_IPersistFolder2, persistFolder.PutVoid()))) {
        return {};
    }
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(persistFolder->GetCurFolder(&pidl)) || !pidl) {
        return {};
    }
    std::wstring result;
    PWSTR name = nullptr;
    // Fails for virtual folders such as This PC or Recycle Bin, which we skip.
    if (SUCCEEDED(SHGetNameFromIDList(pidl, SIGDN_FILESYSPATH, &name)) && name) {
        result = name;
        CoTaskMemFree(name);
    }
    CoTaskMemFree(pidl);
    return result;
}

BOOL CALLBACK CollectExplorerWindowsProc(HWND hwnd, LPARAM lParam) {
    if (GetClassStr(hwnd) == L"CabinetWClass") {
        reinterpret_cast<std::vector<HWND>*>(lParam)->push_back(hwnd);
    }
    return TRUE;
}

// Most recently used window first; within a window, the visible tab first.
std::vector<std::wstring> GetOpenExplorerFolders() {
    std::vector<std::wstring> result;

    ComPtr<IShellWindows> shellWindows;
    if (FAILED(CoCreateInstance(kCLSID_ShellWindows, nullptr, CLSCTX_ALL, kIID_IShellWindows,
                                shellWindows.PutVoid()))) {
        return result;
    }

    struct Entry {
        HWND hwnd;
        std::wstring path;
        bool activeTab;
    };
    std::vector<Entry> entries;

    long count = 0;
    shellWindows->get_Count(&count);
    for (long i = 0; i < count; i++) {
        VARIANT index;
        VariantInit(&index);
        index.vt = VT_I4;
        index.lVal = i;

        ComPtr<IDispatch> dispatch;
        if (FAILED(shellWindows->Item(index, dispatch.Put())) || !dispatch) {
            continue;
        }
        ComPtr<IWebBrowserApp> app;
        SHANDLE_PTR handle = 0;
        if (FAILED(dispatch->QueryInterface(kIID_IWebBrowserApp, app.PutVoid())) || FAILED(app->get_HWND(&handle))) {
            continue;
        }
        ComPtr<IServiceProvider> provider;
        ComPtr<IShellBrowser> browser;
        if (FAILED(dispatch->QueryInterface(kIID_IServiceProvider, provider.PutVoid())) ||
            FAILED(provider->QueryService(kSID_STopLevelBrowser, kIID_IShellBrowser, browser.PutVoid()))) {
            continue;
        }
        std::wstring path = GetBrowserFolderPath(browser.Get());
        if (path.empty()) {
            continue;
        }
        HWND top = reinterpret_cast<HWND>(handle);
        HWND activeTab = FindWindowExW(top, nullptr, L"ShellTabWindowClass", nullptr);
        HWND thisTab = nullptr;
        browser->GetWindow(&thisTab);
        entries.push_back({top, path, !activeTab || thisTab == activeTab});
    }

    auto add = [&](const std::wstring& p) {
        for (const auto& existing : result) {
            if (SamePath(existing, p)) {
                return;
            }
        }
        result.push_back(p);
    };

    std::vector<HWND> zOrder;
    EnumWindows(CollectExplorerWindowsProc, reinterpret_cast<LPARAM>(&zOrder));
    for (HWND hwnd : zOrder) {
        for (const auto& e : entries) {
            if (e.hwnd == hwnd && e.activeTab) {
                add(e.path);
            }
        }
        for (const auto& e : entries) {
            if (e.hwnd == hwnd && !e.activeTab) {
                add(e.path);
            }
        }
    }
    for (const auto& e : entries) {
        add(e.path);
    }
    return result;
}

// File system folders in File Explorer's Quick Access (pinned and frequent).
// Read once per dialog, on the worker thread.
std::vector<std::wstring> GetQuickAccessFolders(int maxCount) {
    std::vector<std::wstring> result;
    ComPtr<IShellItem> root;
    if (FAILED(SHCreateItemFromParsingName(kQuickAccessFolder, nullptr, kIID_IShellItem, root.PutVoid()))) {
        return result;
    }
    ComPtr<IEnumShellItems> items;
    if (FAILED(root->BindToHandler(nullptr, kBHID_EnumItems, kIID_IEnumShellItems, items.PutVoid())) || !items) {
        return result;
    }
    // Quick Access also lists drives and libraries; keep plain folders only,
    // and stop after a bounded number of entries.
    for (int seen = 0; seen < 64 && static_cast<int>(result.size()) < maxCount; seen++) {
        ComPtr<IShellItem> item;
        ULONG fetched = 0;
        if (items->Next(1, item.Put(), &fetched) != S_OK || fetched != 1 || !item) {
            break;
        }
        SFGAOF attrs = 0;
        const SFGAOF wanted = SFGAO_FOLDER | SFGAO_FILESYSTEM;
        if (FAILED(item->GetAttributes(wanted, &attrs)) || (attrs & wanted) != wanted) {
            continue;
        }
        PWSTR path = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) && path) {
            std::wstring p = path;
            CoTaskMemFree(path);
            if (p.size() > 3 && !ContainsPath(result, p)) {  // skip drive roots like "C:\"
                result.push_back(p);
            }
        }
    }
    return result;
}

// ---------------------------------------------------------------------------
// Work on the dialog's own thread (navigating, reading its folder). It runs
// through a short-lived WH_CALLWNDPROC hook, because the dialog's COM objects
// belong to that thread.
// ---------------------------------------------------------------------------
constexpr UINT kGetIShellBrowser = WM_USER + 7;  // CWM_GETISHELLBROWSER

void HandleOnDialogThread(DialogRequest* req) {
    // The dialog's own IShellBrowser. Navigating through it never touches the
    // file name box and never presses OK, so it cannot save or open a file.
    // (Typing "path\" into the file name box and sending IDOK was used before,
    // but some dialogs, such as Notepad's, then saved under the old name.)
    auto* browser = reinterpret_cast<IShellBrowser*>(SendMessageW(req->dlg, kGetIShellBrowser, 0, 0));
    if (!browser) {
        if (req->op == DialogOp::Navigate) {
            Wh_Log(L"Dialog did not return an IShellBrowser; not navigating");
        }
        return;
    }
    if (req->op == DialogOp::GetFolder) {
        req->path = GetBrowserFolderPath(browser);
        req->done = !req->path.empty();
        return;
    }
    PIDLIST_ABSOLUTE pidl = nullptr;
    HRESULT hr = SHParseDisplayName(req->path.c_str(), nullptr, &pidl, 0, nullptr);
    if (FAILED(hr) || !pidl) {
        Wh_Log(L"SHParseDisplayName failed: 0x%08X", static_cast<unsigned>(hr));
        return;
    }
    hr = browser->BrowseObject(pidl, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
    CoTaskMemFree(pidl);
    if (FAILED(hr)) {
        Wh_Log(L"BrowseObject failed: 0x%08X", static_cast<unsigned>(hr));
        return;
    }
    req->done = true;
}

LRESULT CALLBACK DialogCallWndProc(int code, WPARAM wParam, LPARAM lParam) {
    HookCallScope scope;
    if (code == HC_ACTION) {
        auto* cwp = reinterpret_cast<CWPSTRUCT*>(lParam);
        if (cwp->message == g_navMsg && cwp->wParam == kNavMagic && cwp->lParam) {
            auto* req = reinterpret_cast<DialogRequest*>(cwp->lParam);
            // A request whose sender already gave up is stale; skip it.
            if (req->seq != 0 && req->seq == g_activeRequestSeq.load()) {
                HandleOnDialogThread(req);
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// Runs |req| on the dialog's thread. Returns false if it could not run; the
// request is then leaked on purpose, as the dialog thread may still hold it
// (it won't act on it: its sequence number is no longer the active one).
bool RunOnDialogThread(DialogRequest* req, UINT timeoutMs) {
    static unsigned s_nextSeq = 0;
    if (++s_nextSeq == 0) {
        ++s_nextSeq;  // 0 means "none"
    }
    req->seq = s_nextSeq;
    DWORD tid = GetWindowThreadProcessId(req->dlg, nullptr);
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, DialogCallWndProc, nullptr, tid);
    if (!hook) {
        Wh_Log(L"SetWindowsHookEx failed: %u", GetLastError());
        delete req;
        return false;
    }
    g_activeRequestSeq = req->seq;
    DWORD_PTR result = 0;
    LRESULT sent = SendMessageTimeoutW(req->dlg, g_navMsg, kNavMagic, reinterpret_cast<LPARAM>(req),
                                       SMTO_NORMAL | SMTO_ABORTIFHUNG, timeoutMs, &result);
    g_activeRequestSeq = 0;
    UnhookWindowsHookEx(hook);
    if (!sent) {
        Wh_Log(L"Dialog thread did not answer");
        return false;
    }
    return true;
}

bool NavigateDialog(HWND dlg, const std::wstring& path) {
    if (!dlg || !IsWindow(dlg) || path.empty()) {
        return false;
    }
    if (!DirExistsQuick(path)) {
        MessageBeep(MB_ICONWARNING);
        return false;
    }
    auto* req = new DialogRequest{dlg, DialogOp::Navigate, path};
    if (!RunOnDialogThread(req, 5000)) {
        return false;
    }
    bool done = req->done;
    delete req;
    if (done) {
        RememberFolders({path});
    }
    Wh_Log(L"Navigate to %s: %s", path.c_str(), done ? L"done" : L"failed");
    return done;
}

// The folder the dialog shows now, or empty (virtual folder, or no answer).
std::wstring GetDialogFolder(HWND dlg) {
    if (!dlg || !IsWindow(dlg)) {
        return {};
    }
    auto* req = new DialogRequest{dlg, DialogOp::GetFolder};
    if (!RunOnDialogThread(req, 500)) {
        return {};
    }
    std::wstring path = req->done ? req->path : std::wstring();
    delete req;
    return path;
}

// ---------------------------------------------------------------------------
// Keyboard shortcuts (hook on the dialog's thread)
// ---------------------------------------------------------------------------
void SendMaskKey() {
    // Stops Windows from treating the Alt release as a lone Alt press (menu mode).
    INPUT inputs[2] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = 0xE8;  // unassigned virtual key
    inputs[1] = inputs[0];
    inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, inputs, sizeof(INPUT));
}

LRESULT CALLBACK KeyboardProc(int code, WPARAM wParam, LPARAM lParam) {
    HookCallScope scope;
    bool keyDown = !(lParam & 0x80000000);
    if (code == HC_ACTION && keyDown && g_hotkeysEnabled) {
        HWND dlg = g_curDlg.load();
        HWND focus = GetFocus();
        if (dlg && focus && GetAncestor(focus, GA_ROOT) == dlg) {
            bool ctrl = GetKeyState(VK_CONTROL) < 0;
            bool alt = GetKeyState(VK_MENU) < 0;
            bool shift = GetKeyState(VK_SHIFT) < 0;
            int index = -1;
            if (ctrl && !alt && !shift && wParam == 'G') {
                index = kHotkeyLastExplorer;
            } else if (alt && !ctrl && !shift && wParam >= '1' && wParam <= '9') {
                index = static_cast<int>(wParam - '1');
            }
            if (index >= 0) {
                bool repeat = (lParam & 0x40000000) != 0;
                if (!repeat) {
                    if (alt) {
                        SendMaskKey();
                    }
                    // To a window, not the thread: thread messages are lost
                    // while a modal loop (such as a menu) runs.
                    if (HWND target = g_msgWindow.load()) {
                        PostMessageW(target, WM_APP_HOTKEY, index, reinterpret_cast<LPARAM>(dlg));
                    }
                }
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

void RemoveKeyboardHook() {
    if (g_kbHook) {
        UnhookWindowsHookEx(g_kbHook);
        g_kbHook = nullptr;
        g_kbThread = 0;
    }
}

void EnsureKeyboardHook(HWND dlg) {
    DWORD tid = GetWindowThreadProcessId(dlg, nullptr);
    if (g_kbHook && g_kbThread == tid) {
        return;
    }
    RemoveKeyboardHook();
    g_kbHook = SetWindowsHookExW(WH_KEYBOARD, KeyboardProc, nullptr, tid);
    g_kbThread = g_kbHook ? tid : 0;
}

// ---------------------------------------------------------------------------
// Panel contents
// ---------------------------------------------------------------------------
const FolderInfo& GetFolderInfo(const std::wstring& path) {
    std::wstring key = ToLower(path);
    auto it = g_folderCache.find(key);
    if (it != g_folderCache.end()) {
        return it->second;
    }
    FolderInfo info;
    SHFILEINFOW sfi = {};
    UINT flags = SHGFI_ICON | SHGFI_LARGEICON | SHGFI_DISPLAYNAME;
    if (IsRemotePath(path)) {
        flags |= SHGFI_USEFILEATTRIBUTES;  // don't touch the network
    }
    if (SHGetFileInfoW(path.c_str(), FILE_ATTRIBUTE_DIRECTORY, &sfi, sizeof(sfi), flags)) {
        info.icon = sfi.hIcon;
        info.name = sfi.szDisplayName;
    }
    if (info.name.empty()) {
        std::wstring trimmed = path;
        while (trimmed.size() > 3 && trimmed.back() == L'\\') {
            trimmed.pop_back();
        }
        size_t slash = trimmed.find_last_of(L'\\');
        info.name = (slash != std::wstring::npos && slash + 1 < trimmed.size()) ? trimmed.substr(slash + 1) : trimmed;
    }
    return g_folderCache.emplace(key, info).first->second;
}

void ClearFolderCache() {
    for (auto& [key, info] : g_folderCache) {
        if (info.icon) {
            DestroyIcon(info.icon);
        }
    }
    g_folderCache.clear();
}

void LayoutItems() {
    int y = 0;
    for (auto& item : g_items) {
        item.top = y;
        switch (item.kind) {
            case ItemKind::Section:
                item.height = Sc(30);
                break;
            case ItemKind::Folder:
                item.height = Sc(46);
                break;
            case ItemKind::Message:
                item.height = Sc(44);
                break;
        }
        y += item.height;
    }
    g_contentHeight = y;
}

int TitleHeight() {
    return Sc(38);
}

void ClampScroll() {
    RECT rc;
    GetClientRect(g_panel, &rc);
    int viewport = rc.bottom - TitleHeight() - Sc(8);
    int maxScroll = std::max(0, g_contentHeight - viewport);
    g_scroll = std::clamp(g_scroll, 0, maxScroll);
}

// The last path component, e.g. "Photos" for "D:\Work\Photos".
std::wstring LeafName(std::wstring path) {
    while (path.size() > 3 && path.back() == L'\\') {
        path.pop_back();
    }
    size_t slash = path.find_last_of(L'\\');
    return (slash != std::wstring::npos && slash + 1 < path.size()) ? path.substr(slash + 1) : path;
}

std::wstring ParentPath(std::wstring path) {
    while (path.size() > 3 && path.back() == L'\\') {
        path.pop_back();
    }
    size_t slash = path.find_last_of(L'\\');
    return slash == std::wstring::npos ? std::wstring() : path.substr(0, slash);
}

// Folders with the same name (e.g. two "PNG" folders) get their parent
// folder's name added, so they can be told apart.
void DisambiguateNames(std::vector<Item>& items) {
    std::unordered_map<std::wstring, int> counts;
    for (const auto& item : items) {
        if (item.kind == ItemKind::Folder) {
            counts[ToLower(item.text)]++;
        }
    }
    for (auto& item : items) {
        if (item.kind != ItemKind::Folder || counts[ToLower(item.text)] < 2) {
            continue;
        }
        std::wstring parent = LeafName(ParentPath(item.path));
        if (!parent.empty()) {
            item.text += L"  \x00B7  " + parent;
        }
    }
}

void RefreshItems(bool force) {
    std::vector<std::wstring> open = GetOpenExplorerFolders();
    // Record only folders that weren't open at the last refresh. Switching
    // between Explorer windows reorders |open| but saves nothing.
    std::vector<std::wstring> newlyOpen;
    for (const auto& p : open) {
        if (!ContainsPath(g_lastOpenFolders, p)) {
            newlyOpen.push_back(p);
        }
    }
    RememberFolders(newlyOpen);
    g_lastOpenFolders = open;

    std::vector<std::wstring> pinned;
    for (const auto& p : LoadPinned()) {
        if (DirExistsQuick(p)) {
            pinned.push_back(p);
        }
    }
    std::vector<std::wstring> openShown;
    for (const auto& p : open) {
        if (!ContainsPath(pinned, p)) {
            openShown.push_back(p);
        }
    }
    std::vector<std::wstring> quick;
    if (g_settings.showQuickAccess) {
        for (const auto& p : g_quickAccess) {
            if (!ContainsPath(pinned, p) && !ContainsPath(open, p) && DirExistsQuick(p)) {
                quick.push_back(p);
            }
        }
    }
    std::vector<std::wstring> recent;
    if (g_settings.showRecent && g_settings.recentCount > 0) {
        for (const auto& p : LoadRecent()) {
            if (static_cast<int>(recent.size()) >= g_settings.recentCount) {
                break;
            }
            if (!ContainsPath(open, p) && !ContainsPath(pinned, p) && !ContainsPath(quick, p) && DirExistsQuick(p)) {
                recent.push_back(p);
            }
        }
    }
    const std::wstring current = GetDialogFolder(g_curDlg);
    if (!current.empty() && !SamePath(current, g_lastRecordedFolder)) {
        // Remembered for "Auto-jump target: the last folder used in this program".
        SaveProgramFolder(g_exeName, current);
        g_lastRecordedFolder = current;
    }

    std::wstring signature = current + L"\x02";
    for (const auto* list : {&pinned, &openShown, &quick, &recent}) {
        for (const auto& p : *list) {
            signature += p + L"\n";
        }
        signature += L"\x01";
    }
    if (!force && signature == g_signature) {
        return;
    }
    g_signature = signature;

    if (g_folderCache.size() > 200) {
        ClearFolderCache();
    }

    g_items.clear();
    int number = 0;
    auto addFolder = [&](const std::wstring& p, FolderSource source) {
        const FolderInfo& info = GetFolderInfo(p);
        Item item{ItemKind::Folder, info.name, p, info.icon};
        item.number = ++number;
        item.source = source;
        item.current = !current.empty() && SamePath(p, current);
        g_items.push_back(item);
    };

    if (!pinned.empty()) {
        g_items.push_back({ItemKind::Section, Str().pinnedSection});
        for (const auto& p : pinned) {
            addFolder(p, FolderSource::Pinned);
        }
    }
    if (open.empty()) {
        g_items.push_back({ItemKind::Section, Str().openSection});
        g_items.push_back({ItemKind::Message, Str().noExplorer});
    } else if (!openShown.empty()) {  // empty when every open folder is pinned
        g_items.push_back({ItemKind::Section, Str().openSection});
        for (const auto& p : openShown) {
            addFolder(p, FolderSource::Open);
        }
    }
    if (!quick.empty()) {
        g_items.push_back({ItemKind::Section, Str().quickAccessSection});
        for (const auto& p : quick) {
            addFolder(p, FolderSource::QuickAccess);
        }
    }
    if (!recent.empty()) {
        g_items.push_back({ItemKind::Section, Str().recentSection});
        for (const auto& p : recent) {
            addFolder(p, FolderSource::Recent);
        }
    }
    DisambiguateNames(g_items);

    LayoutItems();
    if (g_panel) {
        HideTooltip();
        ClampScroll();
        g_hover = -1;
        InvalidateRect(g_panel, nullptr, FALSE);
    }
}

const Item* NumberedFolder(int index) {
    for (const auto& item : g_items) {
        if (item.kind == ItemKind::Folder && item.number == index + 1) {
            return &item;
        }
    }
    return nullptr;
}

// ---------------------------------------------------------------------------
// Panel drawing
// ---------------------------------------------------------------------------
void UpdateColors() {
    bool dark = g_settings.theme == Theme::Dark || (g_settings.theme == Theme::Auto && IsSystemDarkMode());
    if (dark) {
        g_colors = {RGB(32, 32, 32),   RGB(70, 70, 70),    RGB(240, 240, 240), RGB(165, 165, 165),
                    RGB(55, 58, 62),   RGB(96, 205, 255),  RGB(150, 150, 150), RGB(52, 52, 52)};
    } else {
        g_colors = {RGB(250, 250, 250), RGB(205, 205, 205), RGB(26, 26, 26),   RGB(105, 105, 105),
                    RGB(225, 238, 250), RGB(0, 103, 192),   RGB(105, 105, 105), RGB(232, 232, 232)};
    }
}

HFONT MakeFont(int tenthsOfPoint, int weight) {
    return CreateFontW(-MulDiv(tenthsOfPoint, static_cast<int>(g_dpi), 720), 0, 0, 0, weight, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH,
                       L"Segoe UI");
}

void DeleteFonts() {
    for (HFONT* f : {&g_fontTitle, &g_fontName, &g_fontPath, &g_fontSection, &g_fontBadge}) {
        if (*f) {
            DeleteObject(*f);
            *f = nullptr;
        }
    }
    g_fontDpi = 0;
}

void EnsureFonts() {
    if (g_fontDpi == g_dpi && g_fontName) {
        return;
    }
    DeleteFonts();
    g_fontTitle = MakeFont(105, FW_SEMIBOLD);
    g_fontName = MakeFont(95, FW_NORMAL);
    g_fontPath = MakeFont(80, FW_NORMAL);
    g_fontSection = MakeFont(80, FW_SEMIBOLD);
    g_fontBadge = MakeFont(80, FW_SEMIBOLD);
    g_fontDpi = g_dpi;
}

RECT Mirror(RECT r, int width) {
    if (!g_settings.arabic) {
        return r;
    }
    return {width - r.right, r.top, width - r.left, r.bottom};
}

// True when the first strongly directional character is right-to-left
// (Arabic, Hebrew, ...). Such names are drawn as RTL paragraphs so that,
// for example, "<arabic> 5" reads in the right order in an English panel.
bool StartsWithRtl(const std::wstring& text) {
    if (text.empty()) {
        return false;
    }
    std::vector<WORD> types(text.size());
    if (!GetStringTypeW(CT_CTYPE2, text.c_str(), static_cast<int>(text.size()), types.data())) {
        return false;
    }
    for (WORD t : types) {
        if (t == C2_RIGHTTOLEFT) {
            return true;
        }
        if (t == C2_LEFTTORIGHT) {
            return false;
        }
    }
    return false;
}

void FillSolid(HDC dc, const RECT& r, COLORREF color) {
    SetBkColor(dc, color);
    ExtTextOutW(dc, 0, 0, ETO_OPAQUE, &r, nullptr, 0, nullptr);
}

void FillRound(HDC dc, const RECT& r, COLORREF color, int radius) {
    HBRUSH brush = CreateSolidBrush(color);
    HGDIOBJ oldBrush = SelectObject(dc, brush);
    HGDIOBJ oldPen = SelectObject(dc, GetStockObject(NULL_PEN));
    RoundRect(dc, r.left, r.top, r.right + 1, r.bottom + 1, radius, radius);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    DeleteObject(brush);
}

void FrameRound(HDC dc, const RECT& r, COLORREF color, int radius) {
    HPEN pen = CreatePen(PS_SOLID, std::max(1, Sc(1)), color);
    HGDIOBJ oldPen = SelectObject(dc, pen);
    HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(NULL_BRUSH));
    RoundRect(dc, r.left, r.top, r.right, r.bottom, radius, radius);
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(pen);
}

void PaintPanel(HDC target) {
    RECT rc;
    GetClientRect(g_panel, &rc);
    const int W = rc.right;
    const int H = rc.bottom;
    if (W <= 0 || H <= 0) {
        return;
    }
    EnsureFonts();
    const bool rtl = g_settings.arabic;
    const UINT align = rtl ? (DT_RIGHT | DT_RTLREADING) : DT_LEFT;

    HDC dc = CreateCompatibleDC(target);
    HBITMAP bitmap = CreateCompatibleBitmap(target, W, H);
    HGDIOBJ oldBitmap = SelectObject(dc, bitmap);
    HGDIOBJ oldFont = SelectObject(dc, g_fontName);
    SetBkMode(dc, TRANSPARENT);

    FillSolid(dc, rc, g_colors.bg);

    const int pad = Sc(10);
    const int titleH = TitleHeight();

    // Title, with an arrow that shows the title collapses/expands the panel
    const int arrow = Sc(5);
    RECT titleRc = Mirror({pad + Sc(4), 0, W - pad - Sc(4) - arrow * 3, titleH}, W);
    SelectObject(dc, g_fontTitle);
    SetTextColor(dc, g_colors.text);
    SetBkMode(dc, TRANSPARENT);
    DrawTextW(dc, Str().title, -1, &titleRc, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX | align);
    {
        const int cx = rtl ? pad + Sc(4) + arrow : W - pad - Sc(4) - arrow;
        const int cy = titleH / 2;
        // Points up when expanded (click to collapse), down when collapsed.
        const int dir = g_collapsed ? 1 : -1;
        POINT tri[3] = {{cx - arrow, cy - dir * arrow / 2}, {cx + arrow, cy - dir * arrow / 2},
                        {cx, cy + dir * arrow / 2 + dir}};
        HBRUSH brush = CreateSolidBrush(g_colors.sub);
        HGDIOBJ oldBrush = SelectObject(dc, brush);
        HGDIOBJ oldPen = SelectObject(dc, GetStockObject(NULL_PEN));
        Polygon(dc, tri, 3);
        SelectObject(dc, oldPen);
        SelectObject(dc, oldBrush);
        DeleteObject(brush);
    }
    if (!g_collapsed) {
        FillSolid(dc, {0, titleH - 1, W, titleH}, g_colors.separator);
    }
    SetBkMode(dc, TRANSPARENT);

    // Items
    HRGN clip = CreateRectRgn(0, titleH, W, H);
    SelectClipRgn(dc, clip);
    const int base = titleH + Sc(4) - g_scroll;
    for (size_t i = 0; i < (g_collapsed ? 0 : g_items.size()); i++) {
        const Item& item = g_items[i];
        const int y = base + item.top;
        if (y + item.height < titleH || y > H) {
            continue;
        }
        switch (item.kind) {
            case ItemKind::Section: {
                RECT r = {pad + Sc(4), y + Sc(10), W - pad - Sc(4), y + item.height};
                SelectObject(dc, g_fontSection);
                SetTextColor(dc, g_colors.section);
                DrawTextW(dc, item.text.c_str(), -1, &r, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX | align);
                break;
            }
            case ItemKind::Message: {
                RECT r = {pad + Sc(4), y + Sc(6), W - pad - Sc(4), y + item.height};
                SelectObject(dc, g_fontPath);
                SetTextColor(dc, g_colors.sub);
                DrawTextW(dc, item.text.c_str(), -1, &r, DT_WORDBREAK | DT_NOPREFIX | align);
                break;
            }
            case ItemKind::Folder: {
                RECT row = {pad / 2, y + Sc(2), W - pad / 2, y + item.height - Sc(2)};
                if (static_cast<int>(i) == g_hover) {
                    FillRound(dc, row, g_colors.hover, Sc(8));
                }
                if (item.current) {
                    // Accent bar: the dialog is showing this folder now.
                    const int barH = Sc(16);
                    RECT bar = Mirror({row.left, y + (item.height - barH) / 2, row.left + Sc(3),
                                       y + (item.height - barH) / 2 + barH},
                                      W);
                    FillRound(dc, bar, g_colors.accent, Sc(3));
                }

                const int iconSize = Sc(24);
                const int x0 = pad + Sc(4);
                RECT iconRc = Mirror({x0, y + (item.height - iconSize) / 2, x0 + iconSize, 0}, W);
                if (item.icon) {
                    DrawIconEx(dc, iconRc.left, iconRc.top, item.icon, iconSize, iconSize, 0, nullptr, DI_NORMAL);
                }

                int textLeft = x0 + iconSize + Sc(10);
                int textRight = W - pad - Sc(6);

                if (g_settings.hotkeys && item.number >= 1 && item.number <= 9) {
                    const int badge = Sc(18);
                    RECT b = {textRight - badge, y + (item.height - badge) / 2, textRight,
                              y + (item.height - badge) / 2 + badge};
                    textRight = b.left - Sc(8);
                    b = Mirror(b, W);
                    FrameRound(dc, b, g_colors.accent, Sc(6));
                    wchar_t num[4];
                    wsprintfW(num, L"%d", item.number);
                    SelectObject(dc, g_fontBadge);
                    SetTextColor(dc, g_colors.accent);
                    DrawTextW(dc, num, -1, &b, DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_NOPREFIX);
                }

                RECT nameRc = Mirror({textLeft, y + Sc(4), textRight, y + item.height / 2 + Sc(1)}, W);
                SelectObject(dc, g_fontName);
                SetTextColor(dc, g_colors.text);
                const UINT nameAlign =
                    (rtl || StartsWithRtl(item.text)) ? (DT_RIGHT | DT_RTLREADING) : DT_LEFT;
                DrawTextW(dc, item.text.c_str(), -1, &nameRc,
                          DT_SINGLELINE | DT_BOTTOM | DT_END_ELLIPSIS | DT_NOPREFIX | nameAlign);

                RECT pathRc = Mirror({textLeft, y + item.height / 2 + Sc(2), textRight, y + item.height - Sc(4)}, W);
                SelectObject(dc, g_fontPath);
                SetTextColor(dc, g_colors.sub);
                // Paths are left-to-right text even in an Arabic interface.
                DrawTextW(dc, item.path.c_str(), -1, &pathRc,
                          DT_SINGLELINE | DT_TOP | DT_PATH_ELLIPSIS | DT_NOPREFIX | (rtl ? DT_RIGHT : DT_LEFT));
                break;
            }
        }
    }
    SelectClipRgn(dc, nullptr);
    DeleteObject(clip);

    // Scroll indicator
    int viewport = H - titleH - Sc(8);
    if (!g_collapsed && g_contentHeight > viewport && viewport > 0) {
        int trackH = H - titleH - Sc(8);
        int thumbH = std::max(Sc(24), trackH * viewport / g_contentHeight);
        int maxScroll = g_contentHeight - viewport;
        int thumbY = titleH + Sc(4) + (trackH - thumbH) * g_scroll / std::max(1, maxScroll);
        RECT thumb = Mirror({W - Sc(5), thumbY, W - Sc(2), thumbY + thumbH}, W);
        FillRound(dc, thumb, g_colors.border, Sc(3));
    }

    // Border
    HBRUSH borderBrush = CreateSolidBrush(g_colors.border);
    FrameRect(dc, &rc, borderBrush);
    DeleteObject(borderBrush);

    BitBlt(target, 0, 0, W, H, dc, 0, 0, SRCCOPY);
    SelectObject(dc, oldFont);
    SelectObject(dc, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(dc);
}

bool IsOnTitle(int y) {
    return y >= 0 && y < TitleHeight();
}

int HitTest(int y) {
    const int titleH = TitleHeight();
    if (g_collapsed || y < titleH) {
        return -1;
    }
    const int base = titleH + Sc(4) - g_scroll;
    for (size_t i = 0; i < g_items.size(); i++) {
        const Item& item = g_items[i];
        if (item.kind == ItemKind::Folder && y >= base + item.top && y < base + item.top + item.height) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// ---------------------------------------------------------------------------
// Panel window
// ---------------------------------------------------------------------------
// Full-path tooltip, shown after the pointer rests on a folder for a moment.
// The V2 size works with both comctl32 v5 and v6, whichever the host loaded.
TTTOOLINFOW ToolInfo() {
    TTTOOLINFOW ti = {};
    ti.cbSize = static_cast<UINT>(TTTOOLINFOW_V2_SIZE);
    ti.hwnd = g_panel;
    ti.uId = 1;
    return ti;
}

void HideTooltip() {
    KillTimer(g_panel, TIMER_TOOLTIP);
    if (g_tooltip && g_tooltipItem >= 0) {
        TTTOOLINFOW ti = ToolInfo();
        ti.hwnd = g_panel;
        ti.uId = 1;
        SendMessageW(g_tooltip, TTM_TRACKACTIVATE, FALSE, reinterpret_cast<LPARAM>(&ti));
    }
    g_tooltipItem = -1;
}

void ShowTooltip() {
    if (!g_tooltip || g_hover < 0 || g_hover >= static_cast<int>(g_items.size())) {
        return;
    }
    TTTOOLINFOW ti = ToolInfo();
    ti.hwnd = g_panel;
    ti.uId = 1;
    ti.lpszText = const_cast<PWSTR>(g_items[g_hover].path.c_str());
    SendMessageW(g_tooltip, TTM_UPDATETIPTEXTW, 0, reinterpret_cast<LPARAM>(&ti));
    POINT pt;
    GetCursorPos(&pt);
    SendMessageW(g_tooltip, TTM_TRACKPOSITION, 0, MAKELPARAM(pt.x + Sc(12), pt.y + Sc(18)));
    SendMessageW(g_tooltip, TTM_TRACKACTIVATE, TRUE, reinterpret_cast<LPARAM>(&ti));
    g_tooltipItem = g_hover;
}

void CreateTooltip() {
    INITCOMMONCONTROLSEX icc = {sizeof(icc), ICC_WIN95_CLASSES};
    InitCommonControlsEx(&icc);
    g_tooltip = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, TOOLTIPS_CLASSW, nullptr,
                                WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP, 0, 0, 0, 0, g_panel, nullptr,
                                ModuleInstance(), nullptr);
    if (!g_tooltip) {
        return;  // optional; the panel works without it
    }
    TTTOOLINFOW ti = ToolInfo();
    ti.uFlags = TTF_TRACK | TTF_ABSOLUTE;
    ti.hwnd = g_panel;
    ti.uId = 1;
    ti.lpszText = const_cast<PWSTR>(L"");
    SendMessageW(g_tooltip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&ti));
    SendMessageW(g_tooltip, TTM_SETMAXTIPWIDTH, 0, 600);
}

void HidePanel() {
    HideTooltip();
    if (g_panelVisible) {
        KillTimer(g_panel, TIMER_FADE);
        ShowWindow(g_panel, SW_HIDE);
        KillTimer(g_panel, TIMER_REFRESH);
        g_panelVisible = false;
        g_hover = -1;
    }
}

void PlacePanel(bool force) {
    HWND dlg = g_curDlg;
    if (!dlg || !IsWindow(dlg)) {
        return;
    }
    RECT d;
    GetVisibleRect(dlg, &d);
    if (g_panelVisible && !force && EqualRect(&d, &g_lastDlgRect)) {
        return;
    }
    g_lastDlgRect = d;

    // Scale for the monitor the dialog is on. (GetDpiForWindow would return
    // 96 for a DPI-unaware dialog, even on a 150% monitor.)
    UINT dpi = GetMonitorDpi(d);
    if (dpi != g_dpi) {
        g_dpi = dpi;
        LayoutItems();
    }

    MONITORINFO mi = {sizeof(mi)};
    GetMonitorInfoW(MonitorFromRect(&d, MONITOR_DEFAULTTONEAREST), &mi);
    const RECT& work = mi.rcWork;

    const int pw = Sc(g_settings.panelWidth);
    const int gap = Sc(6);
    int ph = std::max(static_cast<int>(d.bottom - d.top), Sc(260));
    int x;
    int y = d.top;
    if (d.right + gap + pw <= work.right) {
        x = d.right + gap;
    } else if (d.left - gap - pw >= work.left) {
        x = d.left - gap - pw;
    } else {
        // No room beside the dialog (maximized, or as wide as the screen).
        // Overlay the right side of the file list only, so the address bar,
        // search box, file name box and Save/Cancel buttons stay usable.
        HWND view = FindDescendant(dlg, PredClassIs, L"SHELLDLL_DefView");
        RECT v;
        if (!view || !GetWindowRect(view, &v)) {
            HidePanel();
            return;
        }
        const int scrollBar = Sc(18);
        const int right = std::min(static_cast<int>(v.right), static_cast<int>(work.right)) - scrollBar;
        const int top = std::max(static_cast<int>(v.top), static_cast<int>(work.top)) + Sc(4);
        const int bottom = std::min(static_cast<int>(v.bottom), static_cast<int>(work.bottom)) - Sc(4);
        if (bottom - top < Sc(160) || right - pw < v.left) {
            HidePanel();  // too small to be useful; the hotkeys still work
            return;
        }
        x = right - pw;
        y = top;
        ph = bottom - top;
    }
    if (g_collapsed) {
        ph = TitleHeight();
    }
    if (y + ph > work.bottom) {
        y = std::max(static_cast<int>(work.top), static_cast<int>(work.bottom) - ph);
    }

    bool show = !g_panelVisible;
    if (show) {
        UpdateColors();
        // Fade in (see TIMER_FADE); the panel is a layered window for this.
        g_fadeAlpha = 0;
        SetLayeredWindowAttributes(g_panel, 0, 0, LWA_ALPHA);
        SetTimer(g_panel, TIMER_FADE, 15, nullptr);
    }
    SetWindowPos(g_panel, HWND_TOPMOST, x, y, pw, ph, SWP_NOACTIVATE | (show ? SWP_SHOWWINDOW : 0));
    ClampScroll();
    InvalidateRect(g_panel, nullptr, FALSE);
    if (show) {
        g_panelVisible = true;
        SetTimer(g_panel, TIMER_REFRESH, 2000, nullptr);
    }
}

void Watch() {
    if (g_menuOpen) {
        return;  // the panel owns the foreground while its menu is open
    }
    if (g_settings.excluded) {
        HidePanel();
        KillTimer(g_panel, TIMER_WATCH);
        return;
    }
    HWND fg = GetForegroundWindow();
    HWND cur = g_curDlg;
    bool fgOurs = fg && fg != g_panel && IsOwnProcessWindow(fg);
    bool fgIsDialog = fgOurs && (fg == cur ? IsWindow(fg) != FALSE : IsFileDialog(fg));

    if (!fgIsDialog) {
        HidePanel();
        if (cur && !IsWindow(cur)) {
            cur = nullptr;
            g_curDlg = nullptr;
            RemoveKeyboardHook();
        }
        // A #32770 in front may be a file dialog still building its controls,
        // so keep checking it for a few seconds. A message box or property
        // sheet never becomes one, so stop after that.
        bool maybeLoading = fgOurs && GetClassStr(fg) == L"#32770" && g_nonFileDialogTicks++ < 20;
        if (!cur && !maybeLoading) {
            KillTimer(g_panel, TIMER_WATCH);  // nothing to watch until the next dialog
        }
        return;
    }
    g_nonFileDialogTicks = 0;

    if (fg != cur) {
        // A new Open/Save dialog.
        g_curDlg = fg;
        g_scroll = 0;
        EnsureKeyboardHook(fg);
        // Read the program's last folder before RefreshItems() records the
        // folder this dialog opened in.
        g_autoNavTarget.clear();
        if (g_settings.autoNavigate && g_settings.autoTarget == AutoTarget::Program) {
            g_autoNavTarget = LoadProgramFolder(g_exeName);
        }
        g_quickAccess = g_settings.showQuickAccess ? GetQuickAccessFolders(kMaxQuickAccess)
                                                   : std::vector<std::wstring>();
        RefreshItems(true);
        Wh_Log(L"Dialog found in %s: %d items, %d Quick Access folders, program folder '%s'",
                    g_exeName.c_str(), static_cast<int>(g_items.size()), static_cast<int>(g_quickAccess.size()),
                    g_autoNavTarget.c_str());
        if (g_settings.autoNavigate) {
            SetTimer(g_panel, TIMER_AUTONAV, 300, nullptr);
        }
    }

    if (!g_settings.showPanel || g_dialogMoving) {
        HidePanel();
        return;
    }
    if (!g_panelVisible) {
        RefreshItems(false);
    }
    PlacePanel(false);
}

// Marks |path| as the dialog's folder right away; the next refresh confirms it.
void MarkCurrent(const std::wstring& path) {
    for (auto& item : g_items) {
        item.current = item.kind == ItemKind::Folder && SamePath(item.path, path);
    }
    if (g_panel) {
        InvalidateRect(g_panel, nullptr, FALSE);
    }
}

void GoTo(HWND dlg, const std::wstring& path) {
    if (NavigateDialog(dlg, path)) {
        MarkCurrent(path);
    }
}

void OnHotkey(int index, HWND dlg) {
    if (!dlg || dlg != g_curDlg.load()) {
        return;
    }
    if (index == kHotkeyLastExplorer) {
        std::vector<std::wstring> open = GetOpenExplorerFolders();
        if (open.empty()) {
            MessageBeep(MB_OK);
        } else {
            GoTo(dlg, open.front());
        }
        return;
    }
    RefreshItems(false);
    if (const Item* item = NumberedFolder(index)) {
        std::wstring path = item->path;
        GoTo(dlg, path);
    } else {
        MessageBeep(MB_OK);
    }
}

void CopyTextToClipboard(HWND owner, const std::wstring& text) {
    if (!OpenClipboard(owner)) {
        return;
    }
    EmptyClipboard();
    size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    if (HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, bytes)) {
        if (void* p = GlobalLock(mem)) {
            memcpy(p, text.c_str(), bytes);
            GlobalUnlock(mem);
            if (!SetClipboardData(CF_UNICODETEXT, mem)) {
                GlobalFree(mem);
            }
        } else {
            GlobalFree(mem);
        }
    }
    CloseClipboard();
}

void ShowFolderMenu(HWND hwnd, int index, POINT screenPt) {
    if (index < 0 || index >= static_cast<int>(g_items.size())) {
        return;
    }
    const Item item = g_items[index];  // copy: the list may refresh meanwhile
    HMENU menu = CreatePopupMenu();
    if (!menu) {
        return;
    }
    const Strings& s = Str();
    if (item.source == FolderSource::Pinned) {
        AppendMenuW(menu, MF_STRING, CMD_UNPIN, s.menuUnpin);
    } else {
        AppendMenuW(menu, MF_STRING, CMD_PIN, s.menuPin);
    }
    if (item.source == FolderSource::Recent) {
        AppendMenuW(menu, MF_STRING, CMD_REMOVE_RECENT, s.menuRemoveRecent);
    }
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, CMD_OPEN_EXPLORER, s.menuOpenExplorer);
    AppendMenuW(menu, MF_STRING, CMD_COPY_PATH, s.menuCopyPath);

    // A menu needs its owner in the foreground, or it won't close when the
    // user clicks elsewhere. Our process owns the foreground (the dialog), so
    // this is allowed; Watch() pauses meanwhile, and the dialog gets the
    // foreground back afterwards.
    HWND dlg = g_curDlg;
    HideTooltip();
    g_menuOpen = true;
    SetForegroundWindow(hwnd);
    UINT flags = TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY | (g_settings.arabic ? TPM_LAYOUTRTL : 0);
    UINT cmd = static_cast<UINT>(TrackPopupMenuEx(menu, flags, screenPt.x, screenPt.y, hwnd, nullptr));
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);
    g_menuOpen = false;

    if (cmd != CMD_OPEN_EXPLORER && dlg && IsWindow(dlg)) {
        SetForegroundWindow(dlg);
    }
    switch (cmd) {
        case CMD_PIN:
            SetPinned(item.path, true);
            break;
        case CMD_UNPIN:
            SetPinned(item.path, false);
            break;
        case CMD_REMOVE_RECENT:
            ForgetRecent(item.path);
            break;
        case CMD_OPEN_EXPLORER:
            ShellExecuteW(nullptr, L"open", item.path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            break;
        case CMD_COPY_PATH:
            CopyTextToClipboard(hwnd, item.path);
            break;
    }
    if (cmd == CMD_PIN || cmd == CMD_UNPIN || cmd == CMD_REMOVE_RECENT) {
        RefreshItems(true);
    }
}

void ToggleCollapsed() {
    g_collapsed = !g_collapsed;
    SaveCollapsed(g_collapsed);
    g_hover = -1;
    HideTooltip();
    PlacePanel(true);
}

LRESULT CALLBACK PanelWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(hwnd, &ps);
            PaintPanel(dc);
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT) {
                POINT pt;
                GetCursorPos(&pt);
                ScreenToClient(hwnd, &pt);
                bool clickable = g_hover >= 0 || IsOnTitle(pt.y);
                SetCursor(LoadCursorW(nullptr, clickable ? IDC_HAND : IDC_ARROW));
                return TRUE;
            }
            break;

        case WM_MOUSEMOVE: {
            if (!g_trackingMouse) {
                TRACKMOUSEEVENT tme = {sizeof(tme), TME_LEAVE, hwnd, 0};
                g_trackingMouse = TrackMouseEvent(&tme) != FALSE;
            }
            int hit = HitTest(GET_Y_LPARAM(lParam));
            if (hit != g_hover) {
                g_hover = hit;
                HideTooltip();
                if (hit >= 0) {
                    SetTimer(hwnd, TIMER_TOOLTIP, 700, nullptr);
                }
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            g_trackingMouse = false;
            g_pressed = -1;
            g_pressedTitle = false;
            HideTooltip();
            if (g_hover != -1) {
                g_hover = -1;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;

        case WM_LBUTTONDOWN:
            HideTooltip();
            g_pressed = HitTest(GET_Y_LPARAM(lParam));
            g_pressedTitle = IsOnTitle(GET_Y_LPARAM(lParam));
            return 0;

        case WM_LBUTTONUP: {
            int y = GET_Y_LPARAM(lParam);
            int hit = HitTest(y);
            if (g_pressedTitle && IsOnTitle(y)) {
                ToggleCollapsed();
            } else if (hit >= 0 && hit == g_pressed) {
                std::wstring path = g_items[hit].path;
                GoTo(g_curDlg, path);
            }
            g_pressed = -1;
            g_pressedTitle = false;
            return 0;
        }

        case WM_RBUTTONUP: {
            int hit = HitTest(GET_Y_LPARAM(lParam));
            if (hit >= 0) {
                POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ClientToScreen(hwnd, &pt);
                ShowFolderMenu(hwnd, hit, pt);
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            HideTooltip();
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            g_scroll -= delta * Sc(46) / WHEEL_DELTA;
            ClampScroll();
            POINT pt = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(hwnd, &pt);
            g_hover = HitTest(pt.y);
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }

        case WM_TIMER:
            switch (wParam) {
                case TIMER_WATCH:
                    Watch();
                    break;
                case TIMER_REFRESH:
                    if (g_panelVisible) {
                        RefreshItems(false);
                    }
                    break;
                case TIMER_AUTONAV: {
                    KillTimer(hwnd, TIMER_AUTONAV);
                    HWND dlg = g_curDlg;
                    if (dlg && GetForegroundWindow() == dlg) {
                        std::wstring target = g_autoNavTarget;
                        if (target.empty() || !DirExistsQuick(target)) {
                            std::vector<std::wstring> open = GetOpenExplorerFolders();
                            target = open.empty() ? std::wstring() : open.front();
                        }
                        if (!target.empty()) {
                            GoTo(dlg, target);
                        }
                    }
                    break;
                }
                case TIMER_TOOLTIP:
                    KillTimer(hwnd, TIMER_TOOLTIP);
                    ShowTooltip();
                    break;
                case TIMER_FADE:
                    g_fadeAlpha = std::min(255, g_fadeAlpha + 51);
                    SetLayeredWindowAttributes(hwnd, 0, static_cast<BYTE>(g_fadeAlpha), LWA_ALPHA);
                    if (g_fadeAlpha >= 255) {
                        KillTimer(hwnd, TIMER_FADE);
                    }
                    break;
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool EnsurePanel() {
    if (g_panel) {
        return true;
    }
    HINSTANCE instance = ModuleInstance();
    if (!g_classRegistered) {
        WNDCLASSEXW wc = {sizeof(wc)};
        wc.style = CS_DROPSHADOW;
        wc.lpfnWndProc = PanelWndProc;
        wc.hInstance = instance;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = kPanelClass;
        if (!RegisterClassExW(&wc)) {
            Wh_Log(L"RegisterClassEx failed: %u", GetLastError());
            return false;
        }
        g_classRegistered = true;
    }
    g_panel = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_LAYERED, kPanelClass,
                              L"Explorer folders", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr, instance, nullptr);
    if (!g_panel) {
        Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
        return false;
    }
    SetLayeredWindowAttributes(g_panel, 0, 255, LWA_ALPHA);  // a layered window is invisible until set
    DWORD corners = 2;  // DWMWCP_ROUND (Windows 11)
    DwmSetWindowAttribute(g_panel, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &corners, sizeof(corners));
    CreateTooltip();
    UpdateColors();
    return true;
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject, LONG, DWORD, DWORD) {
    if (!hwnd || idObject != OBJID_WINDOW) {
        return;
    }
    switch (event) {
        case EVENT_SYSTEM_MOVESIZESTART:
            if (hwnd == g_curDlg.load()) {
                g_dialogMoving = true;
                HidePanel();
            }
            break;
        case EVENT_SYSTEM_MOVESIZEEND:
            if (g_dialogMoving) {
                g_dialogMoving = false;
                if (g_panel) {
                    Watch();
                }
            }
            break;
        case EVENT_SYSTEM_FOREGROUND:
        case EVENT_SYSTEM_DIALOGSTART:
            if (!g_settings.excluded && GetClassStr(hwnd) == L"#32770" && EnsurePanel()) {
                g_nonFileDialogTicks = 0;
                SetTimer(g_panel, TIMER_WATCH, 150, nullptr);
                Watch();
            }
            break;
    }
}

// ---------------------------------------------------------------------------
// Worker thread
// ---------------------------------------------------------------------------
constexpr UINT WM_APP_QUIT = WM_APP + 3;

void OnSettingsChanged() {
    LoadSettings();
    g_signature.clear();
    if (!g_panel) {
        return;
    }
    UpdateColors();
    if (g_settings.excluded) {
        HidePanel();
        RemoveKeyboardHook();
        g_curDlg = nullptr;
    } else if (!g_settings.showPanel) {
        HidePanel();
    } else if (g_panelVisible) {
        RefreshItems(true);
        PlacePanel(true);
    }
}

// Receives the hotkey, settings and quit requests. A window is used instead
// of thread messages, which are lost while a modal loop (a menu) runs.
LRESULT CALLBACK MessageWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_APP_HOTKEY:
            OnHotkey(static_cast<int>(wParam), reinterpret_cast<HWND>(lParam));
            return 0;
        case WM_APP_SETTINGS:
            OnSettingsChanged();
            return 0;
        case WM_APP_QUIT:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

HWND CreateMessageWindow() {
    WNDCLASSEXW wc = {sizeof(wc)};
    wc.lpfnWndProc = MessageWndProc;
    wc.hInstance = ModuleInstance();
    wc.lpszClassName = kMessageClass;
    if (!RegisterClassExW(&wc)) {
        Wh_Log(L"RegisterClassEx (messages) failed: %u", GetLastError());
        return nullptr;
    }
    HWND hwnd = CreateWindowExW(0, kMessageClass, nullptr, 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance,
                                nullptr);
    if (!hwnd) {
        Wh_Log(L"CreateWindowEx (messages) failed: %u", GetLastError());
        UnregisterClassW(kMessageClass, wc.hInstance);
    }
    return hwnd;
}

DWORD WINAPI WorkerThread(LPVOID) {
    // Physical pixels everywhere on this thread, whatever the host program's
    // DPI awareness is. Must come before any window is created.
    MakeThreadPerMonitorDpiAware();

    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // create the message queue

    HRESULT hrCom = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    g_navMsg = RegisterWindowMessageW(L"WhFileDialogExplorerFolders.Navigate");
    MigrateLegacyStorage();
    LoadSettings();
    HWND msgWindow = CreateMessageWindow();
    g_msgWindow = msgWindow;
    SetEvent(g_readyEvent);

    g_winEventHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_DIALOGSTART, nullptr, WinEventProc,
                                     GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNTHREAD);
    // When loading comdlg32 for a dialog is what started this worker, that
    // dialog may already be in front: its foreground event can fire before
    // the hook above existed. Check once, as if the event had arrived.
    if (HWND fg = GetForegroundWindow(); fg && IsOwnProcessWindow(fg)) {
        WinEventProc(g_winEventHook, EVENT_SYSTEM_FOREGROUND, fg, OBJID_WINDOW, CHILDID_SELF, 0, 0);
    }

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_winEventHook) {
        UnhookWinEvent(g_winEventHook);
        g_winEventHook = nullptr;
    }
    RemoveKeyboardHook();
    if (g_panel) {
        DestroyWindow(g_panel);  // also destroys the tooltip it owns
        g_panel = nullptr;
        g_tooltip = nullptr;
    }
    g_msgWindow = nullptr;
    if (msgWindow) {
        DestroyWindow(msgWindow);
        UnregisterClassW(kMessageClass, ModuleInstance());
    }
    if (g_classRegistered) {
        UnregisterClassW(kPanelClass, ModuleInstance());
        g_classRegistered = false;
    }
    // Our hooks are removed, but a call that started before may still run on
    // a dialog thread (UnhookWindowsHookEx doesn't wait for it). Wait for it
    // to return before the mod can be unloaded.
    while (g_activeHookCalls.load() > 0) {
        Sleep(10);
    }
    g_items.clear();
    ClearFolderCache();
    DeleteFonts();
    if (SUCCEEDED(hrCom)) {
        CoUninitialize();
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Starting the worker only once a program can show a file dialog
// ---------------------------------------------------------------------------
// Both dialog kinds (IFileDialog and GetOpenFileName/GetSaveFileName) live in
// comdlg32.dll. Programs that never load it (services, console tools, most
// background processes) get no thread, no COM and no hook from this mod.
SRWLOCK g_startLock = SRWLOCK_INIT;
bool g_unloading;

void StartWorkerOnce() {
    AcquireSRWLockExclusive(&g_startLock);
    if (!g_unloading && !g_workerStarted) {
        g_thread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, &g_threadId);
        if (g_thread) {
            g_workerStarted = true;
        } else {
            Wh_Log(L"CreateThread failed: %u", GetLastError());
        }
    }
    ReleaseSRWLockExclusive(&g_startLock);
}

using LoadLibraryExW_t = HMODULE(WINAPI*)(LPCWSTR, HANDLE, DWORD);
LoadLibraryExW_t LoadLibraryExW_Original;

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR fileName, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(fileName, file, flags);
    if (module && !g_workerStarted && GetModuleHandleW(L"comdlg32.dll")) {
        StartWorkerOnce();
    }
    return module;
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------
BOOL Wh_ModInit() {
    g_exeName = GetExeName();
    if (IsExcludedProgram(g_exeName)) {
        Wh_Log(L"%s is excluded in the settings", g_exeName.c_str());
        return FALSE;
    }
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_readyEvent) {
        return FALSE;
    }
    if (GetModuleHandleW(L"comdlg32.dll")) {
        StartWorkerOnce();
        return TRUE;
    }
    HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
    void* target = kernelBase ? reinterpret_cast<void*>(GetProcAddress(kernelBase, "LoadLibraryExW")) : nullptr;
    if (!target || !Wh_SetFunctionHook(target, reinterpret_cast<void*>(LoadLibraryExW_Hook),
                                       reinterpret_cast<void**>(&LoadLibraryExW_Original))) {
        Wh_Log(L"Couldn't hook LoadLibraryExW; starting now");
        StartWorkerOnce();
    }
    return TRUE;
}

void Wh_ModUninit() {
    AcquireSRWLockExclusive(&g_startLock);
    g_unloading = true;  // no worker can start after this
    ReleaseSRWLockExclusive(&g_startLock);

    if (g_workerStarted && g_thread) {
        WaitForSingleObject(g_readyEvent, INFINITE);
        if (HWND msgWindow = g_msgWindow.load()) {
            PostMessageW(msgWindow, WM_APP_QUIT, 0, 0);
        } else {
            PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        }
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    if (HWND msgWindow = g_msgWindow.load()) {
        PostMessageW(msgWindow, WM_APP_SETTINGS, 0, 0);
    }
}
