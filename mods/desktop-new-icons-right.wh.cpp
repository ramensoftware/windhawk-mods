// ==WindhawkMod==
// @id              desktop-new-icons-right
// @name            New Desktop Icons on Right
// @description     Places newly created desktop icons from the top-right downward
// @version         2.1.0
// @author          Custom
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32
// ==/WindhawkMod==

#include <windows.h>
#include <commctrl.h>
#include <algorithm>
#include <string>
#include <set>
#include <map>
#include <atomic>
#include <cstdlib>

static HWND g_listView = nullptr;
static HHOOK g_hook = nullptr;

static constexpr UINT_PTR TIMER_ID = 0xD371;
static constexpr UINT_PTR SUBCLASS_ID = 0xD372;

static constexpr UINT TIMER_INTERVAL = 500;
static constexpr ULONGLONG STABLE_DELAY = 2000;
static constexpr ULONGLONG RETRY_DELAY = 1000;
static constexpr int MAX_RETRIES = 3;

static bool g_initialized = false;
static bool g_processing = false;

static std::atomic<bool> g_stopping{false};
static std::atomic<bool> g_attached{false};

static UINT g_attachMessage = 0;
static UINT g_detachMessage = 0;

struct PendingItem {
    ULONGLONG nextAttempt;
    int retries;
};

static std::set<std::wstring> g_knownItems;
static std::map<std::wstring, PendingItem> g_pendingItems;

// --------------------------------------------------
// Find desktop ListView
// --------------------------------------------------

static HWND FindDesktopListView() {

    HWND progman = FindWindowW(L"Progman", nullptr);

    if (progman) {

        HWND defView = FindWindowExW(
            progman,
            nullptr,
            L"SHELLDLL_DefView",
            nullptr);

        if (defView) {

            HWND listView = FindWindowExW(
                defView,
                nullptr,
                L"SysListView32",
                L"FolderView");

            if (listView) {

                Wh_Log(
                    L"Found desktop ListView under Progman: %p",
                    listView);

                return listView;
            }
        }
    }

    HWND worker = nullptr;

    while ((worker = FindWindowExW(
                nullptr,
                worker,
                L"WorkerW",
                nullptr)) != nullptr) {

        HWND defView = FindWindowExW(
            worker,
            nullptr,
            L"SHELLDLL_DefView",
            nullptr);

        if (!defView)
            continue;

        HWND listView = FindWindowExW(
            defView,
            nullptr,
            L"SysListView32",
            L"FolderView");

        if (listView) {

            Wh_Log(
                L"Found desktop ListView under WorkerW: %p",
                listView);

            return listView;
        }
    }

    return nullptr;
}

// --------------------------------------------------
// Get desktop item name
// --------------------------------------------------

static std::wstring GetItemName(
    HWND listView,
    int index) {

    wchar_t buffer[1024] = {};

    LVITEMW item = {};

    item.iSubItem = 0;
    item.pszText = buffer;
    item.cchTextMax = ARRAYSIZE(buffer);

    SendMessageW(
        listView,
        LVM_GETITEMTEXTW,
        static_cast<WPARAM>(index),
        reinterpret_cast<LPARAM>(&item));

    return std::wstring(buffer);
}

// --------------------------------------------------
// Get current desktop items
// --------------------------------------------------

static std::set<std::wstring> GetDesktopItems(
    HWND listView) {

    std::set<std::wstring> items;

    int count = ListView_GetItemCount(listView);

    for (int i = 0; i < count; i++) {

        std::wstring name =
            GetItemName(listView, i);

        if (!name.empty())
            items.insert(name);
    }

    return items;
}

// --------------------------------------------------
// Find item index by name
// --------------------------------------------------

static int FindItemIndex(
    HWND listView,
    const std::wstring& name) {

    int count = ListView_GetItemCount(listView);

    for (int i = 0; i < count; i++) {

        if (GetItemName(listView, i) == name)
            return i;
    }

    return -1;
}

// --------------------------------------------------
// Check mouse dragging
// --------------------------------------------------

static bool IsMouseBusy() {

    return
        (GetAsyncKeyState(VK_LBUTTON) & 0x8000) ||
        (GetAsyncKeyState(VK_RBUTTON) & 0x8000) ||
        (GetAsyncKeyState(VK_MBUTTON) & 0x8000);
}

// --------------------------------------------------
// Disable auto arrange on desktop UI thread
// --------------------------------------------------

static bool EnsureManualArrange(HWND listView) {

    LONG_PTR style = GetWindowLongPtrW(
        listView,
        GWL_STYLE);

    if (!(style & LVS_AUTOARRANGE))
        return true;

    Wh_Log(L"Auto arrange detected");

    SetLastError(ERROR_SUCCESS);

    LONG_PTR previousStyle = SetWindowLongPtrW(
        listView,
        GWL_STYLE,
        style & ~static_cast<LONG_PTR>(LVS_AUTOARRANGE));

    if (previousStyle == 0 &&
        GetLastError() != ERROR_SUCCESS) {

        Wh_Log(
            L"Failed to disable auto arrange: %lu",
            GetLastError());

        return false;
    }

    LONG_PTR newStyle = GetWindowLongPtrW(
        listView,
        GWL_STYLE);

    if (newStyle & LVS_AUTOARRANGE) {

        Wh_Log(L"Auto arrange is still enabled");

        return false;
    }

    Wh_Log(L"Auto arrange disabled");

    return true;
}

// --------------------------------------------------
// Find free position on primary monitor
// --------------------------------------------------

static bool GetTargetPosition(
    HWND listView,
    int newItemIndex,
    POINT* result) {

    HMONITOR monitor = MonitorFromPoint(
        POINT{0, 0},
        MONITOR_DEFAULTTOPRIMARY);

    MONITORINFO mi = {};

    mi.cbSize = sizeof(mi);

    if (!GetMonitorInfoW(monitor, &mi)) {

        Wh_Log(L"GetMonitorInfo failed");

        return false;
    }

    RECT work = mi.rcWork;

    DWORD spacing = static_cast<DWORD>(
        SendMessageW(
            listView,
            LVM_GETITEMSPACING,
            FALSE,
            0));

    int cellWidth = LOWORD(spacing);
    int cellHeight = HIWORD(spacing);

    if (cellWidth < 32)
        cellWidth = 96;

    if (cellHeight < 32)
        cellHeight = 84;

    int usableWidth = static_cast<int>(
        work.right - work.left);

    int usableHeight = static_cast<int>(
        work.bottom - work.top);

    int rows = std::max<int>(
        1,
        usableHeight / cellHeight);

    int cols = std::max<int>(
        1,
        usableWidth / cellWidth);

    int count = ListView_GetItemCount(listView);

    Wh_Log(
        L"Work area=(%ld,%ld)-(%ld,%ld), spacing=%dx%d",
        work.left,
        work.top,
        work.right,
        work.bottom,
        cellWidth,
        cellHeight);

    Wh_Log(
        L"Desktop grid: cols=%d rows=%d items=%d",
        cols,
        rows,
        count);

    // Search from right to left.
    for (int col = 0; col < cols; col++) {

        // Search from top to bottom.
        for (int row = 0; row < rows; row++) {

            POINT target = {
                work.right - cellWidth
                    - col * cellWidth,

                work.top + row * cellHeight
            };

            if (!ScreenToClient(
                    listView,
                    &target)) {

                continue;
            }

            RECT targetRect = {
                target.x,
                target.y,
                target.x + cellWidth,
                target.y + cellHeight
            };

            bool occupied = false;

            for (int i = 0; i < count; i++) {

                if (i == newItemIndex)
                    continue;

                RECT iconRect = {};

                if (!ListView_GetItemRect(
                        listView,
                        i,
                        &iconRect,
                        LVIR_BOUNDS)) {

                    continue;
                }

                RECT intersection = {};

                if (IntersectRect(
                        &intersection,
                        &targetRect,
                        &iconRect)) {

                    occupied = true;

                    break;
                }
            }

            if (!occupied) {

                *result = target;

                Wh_Log(
                    L"Free slot: col=%d row=%d x=%ld y=%ld",
                    col,
                    row,
                    target.x,
                    target.y);

                return true;
            }
        }
    }

    Wh_Log(L"No free desktop slot");

    return false;
}

// --------------------------------------------------
// Move desktop item
// --------------------------------------------------

static bool MoveItemToRight(
    HWND listView,
    int index) {

    if (g_stopping)
        return false;

    if (!IsWindow(listView))
        return false;

    if (IsMouseBusy())
        return false;

    int count = ListView_GetItemCount(listView);

    if (index < 0 || index >= count)
        return false;

    std::wstring name =
        GetItemName(listView, index);

    if (name.empty())
        return false;

    // Disable auto arrange only when needed.
    if (!EnsureManualArrange(listView))
        return false;

    POINT target = {};

    if (!GetTargetPosition(
            listView,
            index,
            &target)) {

        return false;
    }

    // Check the item again before moving.
    if (GetItemName(listView, index) != name) {

        Wh_Log(L"Item index changed. Move deferred");

        return false;
    }

    POINT before = {};

    ListView_GetItemPosition(
        listView,
        index,
        &before);

    Wh_Log(
        L"Moving '%ls', index=%d",
        name.c_str(),
        index);

    Wh_Log(
        L"Before position=(%ld,%ld)",
        before.x,
        before.y);

    Wh_Log(
        L"Target position=(%ld,%ld)",
        target.x,
        target.y);

    LRESULT result = SendMessageW(
        listView,
        LVM_SETITEMPOSITION32,
        static_cast<WPARAM>(index),
        reinterpret_cast<LPARAM>(&target));

    Wh_Log(
        L"Move result=%lld",
        static_cast<long long>(result));

    POINT actual = {};

    if (!ListView_GetItemPosition(
            listView,
            index,
            &actual)) {

        Wh_Log(L"Failed to read actual position");

        return false;
    }

    Wh_Log(
        L"Actual position=(%ld,%ld)",
        actual.x,
        actual.y);

    // Allow a small difference caused by grid snapping.
    LONG dx = std::abs(actual.x - target.x);
    LONG dy = std::abs(actual.y - target.y);

    if (dx > 48 || dy > 48) {

        Wh_Log(
            L"Position mismatch: dx=%ld dy=%ld",
            dx,
            dy);

        return false;
    }

    Wh_Log(L"Icon moved successfully");

    return true;
}

// --------------------------------------------------
// Check desktop changes
// Executed on Explorer UI thread
// --------------------------------------------------

static void CheckDesktop(HWND listView) {

    if (g_stopping || g_processing)
        return;

    if (!IsWindow(listView))
        return;

    if (IsMouseBusy())
        return;

    g_processing = true;

    struct ProcessingGuard {

        bool& flag;

        ~ProcessingGuard() {
            flag = false;
        }

    } guard{g_processing};

    auto currentItems =
        GetDesktopItems(listView);

    ULONGLONG now = GetTickCount64();

    // Preserve existing icons at startup.
    if (!g_initialized) {

        g_knownItems = currentItems;

        g_initialized = true;

        Wh_Log(
            L"Initial desktop snapshot: %zu items",
            g_knownItems.size());

        return;
    }

    // Detect newly created desktop items.
    for (const auto& name : currentItems) {

        if (g_knownItems.find(name)
                == g_knownItems.end()) {

            g_pendingItems.emplace(
                name,
                PendingItem{
                    now + STABLE_DELAY,
                    0
                });

            Wh_Log(
                L"New item detected: %ls",
                name.c_str());
        }
    }

    // Remove deleted items from the pending list.
    for (auto it = g_pendingItems.begin();
         it != g_pendingItems.end();) {

        if (currentItems.find(it->first)
                == currentItems.end()) {

            it = g_pendingItems.erase(it);

        } else {

            ++it;
        }
    }

    g_knownItems = currentItems;

    // Process one item per timer tick.
    for (auto it = g_pendingItems.begin();
         it != g_pendingItems.end(); ++it) {

        if (now < it->second.nextAttempt)
            continue;

        std::wstring name = it->first;

        int index = FindItemIndex(
            listView,
            name);

        if (index < 0) {

            g_pendingItems.erase(it);

            break;
        }

        Wh_Log(
            L"Processing '%ls', attempt=%d",
            name.c_str(),
            it->second.retries + 1);

        bool moved = MoveItemToRight(
            listView,
            index);

        if (moved) {

            g_pendingItems.erase(it);

        } else {

            it->second.retries++;

            if (it->second.retries >= MAX_RETRIES) {

                Wh_Log(
                    L"Move abandoned: %ls",
                    name.c_str());

                g_pendingItems.erase(it);

            } else {

                it->second.nextAttempt =
                    GetTickCount64() + RETRY_DELAY;

                Wh_Log(
                    L"Move deferred. Retry=%d",
                    it->second.retries);
            }
        }

        break;
    }
}

// --------------------------------------------------
// Desktop ListView subclass
// --------------------------------------------------

static LRESULT CALLBACK DesktopSubclassProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam,
    UINT_PTR subclassId,
    DWORD_PTR refData) {

    if (msg == WM_TIMER &&
        wParam == TIMER_ID) {

        if (!g_stopping)
            CheckDesktop(hwnd);

        return 0;
    }

    if (msg == WM_NCDESTROY) {

        KillTimer(hwnd, TIMER_ID);

        RemoveWindowSubclass(
            hwnd,
            DesktopSubclassProc,
            SUBCLASS_ID);

        g_attached = false;

        g_initialized = false;

        g_knownItems.clear();
        g_pendingItems.clear();
    }

    return DefSubclassProc(
        hwnd,
        msg,
        wParam,
        lParam);
}

// --------------------------------------------------
// Install and remove subclass on desktop UI thread
// --------------------------------------------------

static LRESULT CALLBACK DesktopThreadHook(
    int code,
    WPARAM wParam,
    LPARAM lParam) {

    if (code >= 0) {

        const CWPSTRUCT* message =
            reinterpret_cast<const CWPSTRUCT*>(
                lParam);

        if (message->hwnd == g_listView) {

            if (message->message ==
                    g_attachMessage &&
                !g_stopping &&
                !g_attached) {

                if (SetWindowSubclass(
                        g_listView,
                        DesktopSubclassProc,
                        SUBCLASS_ID,
                        0)) {

                    if (SetTimer(
                            g_listView,
                            TIMER_ID,
                            TIMER_INTERVAL,
                            nullptr)) {

                        g_attached = true;

                        Wh_Log(
                            L"Desktop UI timer installed");

                        CheckDesktop(g_listView);

                    } else {

                        RemoveWindowSubclass(
                            g_listView,
                            DesktopSubclassProc,
                            SUBCLASS_ID);

                        Wh_Log(L"SetTimer failed");
                    }

                } else {

                    Wh_Log(L"SetWindowSubclass failed");
                }
            }

            if (message->message ==
                    g_detachMessage) {

                KillTimer(
                    g_listView,
                    TIMER_ID);

                RemoveWindowSubclass(
                    g_listView,
                    DesktopSubclassProc,
                    SUBCLASS_ID);

                g_attached = false;

                Wh_Log(
                    L"Desktop UI timer removed");
            }
        }
    }

    return CallNextHookEx(
        nullptr,
        code,
        wParam,
        lParam);
}

// --------------------------------------------------
// Windhawk initialization
// --------------------------------------------------

BOOL Wh_ModInit() {

    Wh_Log(L"Initializing v2.1.0");

    g_stopping = false;
    g_attached = false;

    g_attachMessage = RegisterWindowMessageW(
        L"DesktopNewIconsRight.Attach.v21");

    g_detachMessage = RegisterWindowMessageW(
        L"DesktopNewIconsRight.Detach.v21");

    if (!g_attachMessage ||
        !g_detachMessage) {

        return FALSE;
    }

    return TRUE;
}

// --------------------------------------------------
// After initialization
// --------------------------------------------------

void Wh_ModAfterInit() {

    g_listView = FindDesktopListView();

    if (!g_listView) {

        Wh_Log(L"Desktop ListView not found");

        return;
    }

    DWORD processId = 0;

    DWORD threadId = GetWindowThreadProcessId(
        g_listView,
        &processId);

    if (!threadId ||
        processId != GetCurrentProcessId()) {

        Wh_Log(L"Invalid desktop thread");

        g_listView = nullptr;

        return;
    }

    Wh_Log(
        L"Desktop thread ID=%lu",
        threadId);

    g_hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        DesktopThreadHook,
        nullptr,
        threadId);

    if (!g_hook) {

        Wh_Log(
            L"SetWindowsHookEx failed: %lu",
            GetLastError());

        g_listView = nullptr;

        return;
    }

    DWORD_PTR result = 0;

    if (!SendMessageTimeoutW(
            g_listView,
            g_attachMessage,
            0,
            0,
            SMTO_ABORTIFHUNG | SMTO_BLOCK,
            3000,
            &result)) {

        Wh_Log(L"Desktop attach timed out");
    }

    Wh_Log(
        L"Desktop attached=%d",
        g_attached.load() ? 1 : 0);
}

// --------------------------------------------------
// Windhawk uninitialization
// --------------------------------------------------

void Wh_ModUninit() {

    Wh_Log(L"Uninitializing v2.1.0");

    g_stopping = true;

    if (g_listView &&
        IsWindow(g_listView)) {

        // Remove callbacks before unloading the mod.
        SendMessageW(
            g_listView,
            g_detachMessage,
            0,
            0);
    }

    if (g_hook) {

        UnhookWindowsHookEx(g_hook);

        g_hook = nullptr;
    }

    g_listView = nullptr;

    g_attached = false;
    g_initialized = false;
    g_processing = false;

    g_knownItems.clear();
    g_pendingItems.clear();

    Wh_Log(L"Uninitialization completed");
}