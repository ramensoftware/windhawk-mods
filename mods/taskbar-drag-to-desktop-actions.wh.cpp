// ==WindhawkMod==
// @id              taskbar-drag-to-desktop-actions
// @name            Taskbar drag-to-desktop actions
// @name:es-ES      Acciones al arrastrar al escritorio
// @description     Choose what happens when a taskbar button is dragged towards the desktop: jump list, new instance, close, terminate, act on all grouped windows, and more
// @description:es-ES Elige qué pasa al arrastrar un botón de la barra de tareas hacia el escritorio: jump list, nueva instancia, cerrar, terminar, actuar sobre todas las ventanas agrupadas y más
// @version         1.0.0
// @author          Leox23
// @github          https://github.com/leox23
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -luser32 -lole32 -luuid
// ==/WindhawkMod==

// On Windows 11 (XAML taskbar) Explorer does nothing when a button is dragged
// towards the desktop, so this mod detects the gesture itself with a low level
// mouse hook. The pressed button is found by position among the buttons
// Explorer itself reported (CTaskBtnGroup::SetBounds, _SetActiveItem), so the
// list is never enumerated (GetButtonGroupCount is 0 on the live instance, and
// the functions that list the groups return MSVC STL types).

// ==WindhawkModReadme==
/*
# Taskbar drag-to-desktop actions

Choose what happens when a taskbar button is dragged towards the desktop with
the left mouse button. On Windows 11 that drag does nothing by default; this
mod runs the action you pick as soon as the pointer leaves the taskbar.

| Action | What it does |
|---|---|
| Jump list | Opens the button's jump list |
| Disabled | Nothing (Windows behavior) |
| New instance | Starts another instance of the app, like a middle click |
| Close | Closes the window of the group used most recently |
| Terminate process | Ends the processes of the group's windows |
| Minimize / Close / Maximize / Restore all grouped windows | Applies to every window of the button |
| Maximize / Restore | Applies only to the window used most recently |
| Sort grouped items alphabetically | Orders the group's windows by title |

## Requirements

- Windows 11, taskbar at the bottom of the screen. Tested on 25H2 (build
  26200).
- The "all grouped windows" actions and the alphabetical sort need combined
  taskbar buttons: Settings > Personalization > Taskbar > Taskbar behaviors >
  **Combine taskbar buttons and hide labels** > **Always**. With **Never**,
  every window has its own button, so those actions only affect that window
  and the sort has nothing to order.
- Windows of apps running as administrator can't be minimized, maximized,
  restored, closed or terminated from Explorer; the mod logs it and skips them.

## Notes

- A plain click, and a drag inside the taskbar (reordering), are not affected.
- Sorting removes each window from the taskbar and adds it back in order
  (`ITaskbarList`). Until the app sets them again, a re-added window loses its
  thumbnail toolbar buttons, progress bar and overlay icon. Store apps are
  skipped.
- **Side tolerance** (default 24 px): how far the button may drift left or
  right during the drag and still count as the pressed button. Raise it if a
  very sensitive mouse cancels the drag.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- leftDrag: newInstance
  $name: Left button drag
  $name:es-ES: Arrastrar con el botón izquierdo
  $description: What to do when a taskbar button is dragged towards the desktop
  $description:es-ES: Qué hacer al arrastrar un botón de la barra de tareas hacia el escritorio
  $options:
  - jumpList: Jump list
  - disabled: Disabled
  - newInstance: New instance
  - closeOne: Close
  - terminate: Terminate process
  - minimize: Minimize all grouped windows
  - close: Close all grouped windows
  - maximize: Maximize all grouped windows
  - restore: Restore all grouped windows
  - maximizeOne: Maximize
  - restoreOne: Restore
  - sortAlpha: Sort grouped items alphabetically
  $options:es-ES:
  - jumpList: Jump list
  - disabled: Deshabilitado
  - newInstance: Nueva instancia
  - closeOne: Cerrar
  - terminate: Terminar proceso
  - minimize: Minimizar todos los elementos agrupados
  - close: Cerrar todos los elementos agrupados
  - maximize: Maximizar todos los elementos agrupados
  - restore: Restaurar todos los elementos agrupados
  - maximizeOne: Maximizar
  - restoreOne: Restaurar
  - sortAlpha: Alinear alfabéticamente los elementos agrupados
- sideTolerance: 24
  $name: Side tolerance (px)
  $name:es-ES: Tolerancia lateral (px)
  $description: How many pixels the button may drift left or right during the drag without cancelling the action
  $description:es-ES: Cuántos píxeles puede desviarse el botón a izquierda o derecha durante el arrastre sin que se cancele la acción
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <shobjidl.h>

#include <atomic>
#include <cstdlib>
#include <mutex>
#include <utility>

namespace {

enum Action {
    kActionDisabled = 1,
    kActionMinimize = 3,
    kActionClose,
    kActionNewInstance,
    kActionTerminate,
    kActionMaximize,
    kActionRestore,
    kActionJumpList,
    kActionSortAlpha = 11,
    kActionMaximizeOne,
    kActionRestoreOne,
    kActionCloseOne,
};

// Written on the engine thread, read on the hook and taskbar threads.
std::atomic<Action> g_action{kActionNewInstance};
std::atomic<int> g_sideTolerance{24};

// eCLICKACTION value for "launch a new instance" (middle click / Shift+click).
constexpr int kClickActionNewInstance = 3;

// Posted from the mouse hook thread to the task list window so that the action
// runs on the taskbar's own thread. Registered: the window is Explorer's.
UINT g_msgDragToDesktop;

// ---------------------------------------------------------------------------
// Symbols (all verified against the public PDB of Windows 11 25H2, 26200).

using TaskListWndProc_t = LRESULT(WINAPI*)(void* pThis,
                                           HWND hwnd,
                                           UINT msg,
                                           WPARAM wParam,
                                           LPARAM lParam);
TaskListWndProc_t TaskListWndProc_Original;

using HandleClick_t = void(WINAPI*)(void* pThis,
                                    void* taskBtnGroup,
                                    int itemIndex,
                                    int clickAction,
                                    int x,
                                    int y);
HandleClick_t HandleClick_Original;

using GetLocation_t = void(WINAPI*)(void* pThis, void* taskItem, RECT* rect);
GetLocation_t GetLocation_Original;

using GetGroup_t = void*(WINAPI*)(void* pThis);
GetGroup_t GetGroup_Original;

// The task list's current button for a task group (no AddRef: plain lookup).
using GetTBGroupFromGroup_t = void*(WINAPI*)(void* pThis,
                                            void* taskGroup,
                                            int* index);
GetTBGroupFromGroup_t GetTBGroupFromGroup_Original;

using ShowJumpView_t = HRESULT(WINAPI*)(void* pThis,
                                        void* taskGroup,
                                        void* taskItem,
                                        bool flag);
ShowJumpView_t ShowJumpView_Original;

using GetNumItems_t = int(WINAPI*)(void* pThis);
GetNumItems_t GetNumItems_Original;

using GetTaskItem_t = void*(WINAPI*)(void* pThis, int index);
GetTaskItem_t GetTaskItem_Original;

using TaskItemGetWindow_t = HWND(WINAPI*)(void* pThis);
TaskItemGetWindow_t WindowTaskItem_GetWindow_Original;
TaskItemGetWindow_t ImmersiveTaskItem_GetWindow_Original;
void* ImmersiveTaskItem_vftable;
void* TaskListUI_vftable;  // CTaskListWnd's ITaskListUI part (ShowJumpView)

// Explorer hands taskbar buttons (ITaskBtnGroup) to these calls, so they feed
// a cache of known buttons instead of enumerating the list. On 25H2 the XAML
// view calls SetBounds on every button it lays out. _SetActiveItem is kept as
// an extra source only: it reports the FOREGROUND app's button, not the
// pressed one.
using SetActiveItem_t = void(WINAPI*)(void* pThis, void* btnGroup, int index);
SetActiveItem_t SetActiveItem_Original;

// winrt::Windows::Foundation::Rect is 16 bytes, so the x64 ABI passes it by
// pointer.
struct WinrtRect {
    float X, Y, Width, Height;
};
using SetBounds_t = void(WINAPI*)(void* pThis, const WinrtRect* rect);
SetBounds_t SetBounds_Original;

using BtnGroupDtor_t = void(WINAPI*)(void* pThis);
BtnGroupDtor_t BtnGroupDtor_Original;

using BtnGroupDeletingDtor_t = void*(WINAPI*)(void* pThis, unsigned int flags);
BtnGroupDeletingDtor_t BtnGroupDeletingDtor_Original;
BtnGroupDeletingDtor_t BtnGroupVectorDeletingDtor_Original;

// Called when a button leaves the taskbar (window closed, or its window is on
// another virtual desktop). The object may stay alive afterwards (the
// destructor does not run on a desktop switch), so this is where it is
// forgotten, or its old rect would overlap the buttons shown now.
using BtnGroupShutdown_t = void(WINAPI*)(void* pThis);
BtnGroupShutdown_t BtnGroupShutdown_Original;

// CTaskBtnGroup's vtable for its ITaskBtnGroup part: a pointer is only used if
// its first field is this vtable (a destroyed object no longer has it).
void* BtnGroup_vftable;

// ---------------------------------------------------------------------------
// Known buttons. Filled and refreshed on the taskbar thread (where the objects
// are alive), emptied by the destructor hooks, read by the mouse hook thread,
// which only reads the stored RECTs and never calls into Explorer objects.

struct KnownButton {
    void* btnGroup;
    RECT rect;  // CTaskBtnGroup::GetLocation; x is in screen pixels on 25H2
    unsigned seq;  // value of g_setBoundsSeq at its last SetBounds
};

// Hidden buttons (other virtual desktops) are not always removed, so when the
// cache is full the entry with the oldest SetBounds is replaced.
constexpr int kMaxButtons = 256;
KnownButton g_buttons[kMaxButtons];
int g_buttonCount = 0;
unsigned g_setBoundsSeq = 0;
std::mutex g_buttonsMutex;

std::atomic<bool> g_loggedSetBounds;
std::atomic<bool> g_loggedSetActiveItem;
std::atomic<bool> g_loggedDtor;
std::atomic<bool> g_loggedVtableMismatch;

bool IsLiveBtnGroup(void* btnGroup) {
    if (!btnGroup || !BtnGroup_vftable) {
        return false;
    }
    if (*(void**)btnGroup == BtnGroup_vftable) {
        return true;
    }
    if (!g_loggedVtableMismatch.exchange(true)) {
        Wh_Log(L"btnGroup %p has vtable %p, expected %p: ignored",
               btnGroup, *(void**)btnGroup, BtnGroup_vftable);
    }
    return false;
}

// Taskbar thread only. Only SetBounds (a real layout) bumps the sequence.
void RememberButton(void* btnGroup, bool fromSetBounds) {
    if (!IsLiveBtnGroup(btnGroup)) {
        return;
    }
    RECT rect = {};
    GetLocation_Original(btnGroup, nullptr, &rect);

    std::lock_guard<std::mutex> lock(g_buttonsMutex);
    unsigned seq = fromSetBounds ? ++g_setBoundsSeq : 0;
    for (int i = 0; i < g_buttonCount; i++) {
        if (g_buttons[i].btnGroup == btnGroup) {
            g_buttons[i].rect = rect;
            if (fromSetBounds) {
                g_buttons[i].seq = seq;
            }
            return;
        }
    }
    if (g_buttonCount < kMaxButtons) {
        g_buttons[g_buttonCount++] = {btnGroup, rect, seq};
        return;
    }
    int oldest = 0;
    for (int i = 1; i < g_buttonCount; i++) {
        if (g_buttons[i].seq < g_buttons[oldest].seq) {
            oldest = i;
        }
    }
    g_buttons[oldest] = {btnGroup, rect, seq};
}

// The destructor's `this` may be the full object, a few bytes before the
// ITaskBtnGroup pointer, so every entry just after it is dropped too.
int ForgetButton(void* object) {
    constexpr ULONG_PTR kSlack = 0x40;
    ULONG_PTR obj = (ULONG_PTR)object;
    int removed = 0;
    std::lock_guard<std::mutex> lock(g_buttonsMutex);
    for (int i = 0; i < g_buttonCount;) {
        ULONG_PTR p = (ULONG_PTR)g_buttons[i].btnGroup;
        if (p >= obj && p <= obj + kSlack) {
            g_buttons[i] = g_buttons[--g_buttonCount];
            removed++;
        } else {
            i++;
        }
    }
    return removed;
}

bool IsKnownButton(void* btnGroup) {
    std::lock_guard<std::mutex> lock(g_buttonsMutex);
    for (int i = 0; i < g_buttonCount; i++) {
        if (g_buttons[i].btnGroup == btnGroup) {
            return true;
        }
    }
    return false;
}

// Buttons whose stored x range contains the press point. Several can match:
// buttons hidden by a virtual desktop switch, or the pinned button an app
// replaced when it started, stay alive with their old rect. The taskbar thread
// picks the current one at drag end (ResolveButton).
struct Candidates {
    void* btnGroup[16];
    int count;
};

// Mouse hook thread. shortcut: x only (horizontal taskbar, y of GetLocation is
// not in screen pixels); a vertical taskbar would need y too.
void FindButtonsAt(POINT point, Candidates* found, int* known) {
    std::lock_guard<std::mutex> lock(g_buttonsMutex);
    *known = g_buttonCount;
    found->count = 0;
    for (int i = 0; i < g_buttonCount; i++) {
        const RECT& r = g_buttons[i].rect;
        if (r.right > r.left && point.x >= r.left && point.x < r.right &&
            found->count < (int)ARRAYSIZE(found->btnGroup)) {
            found->btnGroup[found->count++] = g_buttons[i].btnGroup;
            Wh_Log(L"match %d: btnGroup=%p rect=%d..%d", found->count,
                   g_buttons[i].btnGroup, r.left, r.right);
        }
    }
}

void WINAPI SetBounds_Hook(void* pThis, const WinrtRect* rect) {
    SetBounds_Original(pThis, rect);
    RememberButton(pThis, true);
    if (!g_loggedSetBounds.exchange(true)) {
        Wh_Log(L"SetBounds first call: btnGroup=%p bounds=%d,%d %dx%d",
               pThis, (int)rect->X, (int)rect->Y, (int)rect->Width,
               (int)rect->Height);
    }
}

void WINAPI SetActiveItem_Hook(void* pThis, void* btnGroup, int index) {
    SetActiveItem_Original(pThis, btnGroup, index);
    RememberButton(btnGroup, false);
    if (!g_loggedSetActiveItem.exchange(true)) {
        Wh_Log(L"_SetActiveItem first call: pThis=%p btnGroup=%p "
               L"index=%d",
               pThis, btnGroup, index);
    }
}

void WINAPI BtnGroupDtor_Hook(void* pThis) {
    int removed = ForgetButton(pThis);
    if (!g_loggedDtor.exchange(true)) {
        Wh_Log(L"CTaskBtnGroup destructor first call: %p (forgot %d)",
               pThis, removed);
    }
    BtnGroupDtor_Original(pThis);
}

void WINAPI BtnGroupShutdown_Hook(void* pThis) {
    int removed = ForgetButton(pThis);
    Wh_Log(L"button removed from the taskbar: %p (forgot %d)", pThis,
           removed);
    BtnGroupShutdown_Original(pThis);
}

void* WINAPI BtnGroupDeletingDtor_Hook(void* pThis, unsigned int flags) {
    ForgetButton(pThis);
    return BtnGroupDeletingDtor_Original(pThis, flags);
}

void* WINAPI BtnGroupVectorDeletingDtor_Hook(void* pThis, unsigned int flags) {
    ForgetButton(pThis);
    return BtnGroupVectorDeletingDtor_Original(pThis, flags);
}

// ---------------------------------------------------------------------------
// Settings.

Action ParseAction(PCWSTR value) {
    // Unknown values: disabled.
    if (wcscmp(value, L"minimize") == 0) return kActionMinimize;
    if (wcscmp(value, L"close") == 0) return kActionClose;
    if (wcscmp(value, L"newInstance") == 0) return kActionNewInstance;
    if (wcscmp(value, L"terminate") == 0) return kActionTerminate;
    if (wcscmp(value, L"maximize") == 0) return kActionMaximize;
    if (wcscmp(value, L"restore") == 0) return kActionRestore;
    if (wcscmp(value, L"jumpList") == 0) return kActionJumpList;
    if (wcscmp(value, L"sortAlpha") == 0) return kActionSortAlpha;
    if (wcscmp(value, L"maximizeOne") == 0) return kActionMaximizeOne;
    if (wcscmp(value, L"restoreOne") == 0) return kActionRestoreOne;
    if (wcscmp(value, L"closeOne") == 0) return kActionCloseOne;
    return kActionDisabled;
}

void LoadSettings() {
    g_action = ParseAction(
        WindhawkUtils::StringSetting::make(L"leftDrag").get());
    int tolerance = Wh_GetIntSetting(L"sideTolerance");
    g_sideTolerance = tolerance < 0 ? 0 : tolerance;
}

// ---------------------------------------------------------------------------
// Actions.

HWND TaskItemWindow(void* taskItem) {
    if (*(void**)taskItem == ImmersiveTaskItem_vftable) {
        return ImmersiveTaskItem_GetWindow_Original(taskItem);
    }
    return WindowTaskItem_GetWindow_Original(taskItem);
}

void ForEachGroupWindow(void* btnGroup, void (*callback)(HWND)) {
    int count = GetNumItems_Original(btnGroup);
    for (int i = 0; i < count; i++) {
        void* taskItem = GetTaskItem_Original(btnGroup, i);
        if (!taskItem) {
            continue;
        }
        HWND hwnd = TaskItemWindow(taskItem);
        if (hwnd) {
            callback(hwnd);
        }
    }
}

// For the log: the title of the group's first window, so a test shows which
// app the action went to. Taskbar thread only.
struct Title {
    WCHAR title[128];
};

Title ButtonTitle(void* btnGroup) {
    Title t = {L"(no windows)"};
    if (GetNumItems_Original(btnGroup) > 0) {
        void* taskItem = GetTaskItem_Original(btnGroup, 0);
        HWND hwnd = taskItem ? TaskItemWindow(taskItem) : nullptr;
        if (hwnd) {
            GetWindowTextW(hwnd, t.title, ARRAYSIZE(t.title));
        }
    }
    return t;
}

// Every window action is a posted message: nothing here waits on another
// process or re-enters Explorer while the taskbar thread is in our hook.
void PostToWindow(HWND hwnd, UINT msg, WPARAM wParam) {
    BOOL ok = PostMessage(hwnd, msg, wParam, 0);
    Wh_Log(L"window %p: message %u/%u %s", hwnd, msg, (UINT)wParam,
           ok ? L"posted" : L"refused (elevated window?)");
}

void MinimizeWindow(HWND hwnd) {
    PostToWindow(hwnd, WM_SYSCOMMAND, SC_MINIMIZE);
}

void MaximizeWindow(HWND hwnd) {
    PostToWindow(hwnd, WM_SYSCOMMAND, SC_MAXIMIZE);
}

void RestoreWindow(HWND hwnd) {
    PostToWindow(hwnd, WM_SYSCOMMAND, SC_RESTORE);
}

void PostCloseWindow(HWND hwnd) {
    PostToWindow(hwnd, WM_CLOSE, 0);
}

// Worker threads run code from this DLL, so Wh_ModUninit waits for them before
// the mod is unloaded.
HANDLE g_workers[8];
std::mutex g_workersMutex;

bool StartWorker(LPTHREAD_START_ROUTINE proc, void* param) {
    std::lock_guard<std::mutex> lock(g_workersMutex);
    for (HANDLE& slot : g_workers) {
        if (slot && WaitForSingleObject(slot, 0) == WAIT_OBJECT_0) {
            CloseHandle(slot);
            slot = nullptr;
        }
        if (!slot) {
            slot = CreateThread(nullptr, 0, proc, param, 0, nullptr);
            return slot != nullptr;
        }
    }
    Wh_Log(L"too many actions still running: not executed");
    return false;
}

void WaitForWorkers() {
    std::lock_guard<std::mutex> lock(g_workersMutex);
    for (HANDLE& slot : g_workers) {
        if (slot) {
            WaitForSingleObject(slot, INFINITE);
            CloseHandle(slot);
            slot = nullptr;
        }
    }
}

// Group windows, both kinds of task item. Taskbar thread only.
constexpr int kMaxGroupWindows = 64;
struct WindowList {
    HWND hwnds[kMaxGroupWindows];
    bool immersive[kMaxGroupWindows];
    int count;
};

WindowList CollectGroupWindows(void* btnGroup) {
    WindowList list = {};
    int count = GetNumItems_Original(btnGroup);
    for (int i = 0; i < count && list.count < (int)ARRAYSIZE(list.hwnds); i++) {
        void* taskItem = GetTaskItem_Original(btnGroup, i);
        HWND hwnd = taskItem ? TaskItemWindow(taskItem) : nullptr;
        if (hwnd) {
            list.immersive[list.count] =
                *(void**)taskItem == ImmersiveTaskItem_vftable;
            list.hwnds[list.count++] = hwnd;
        }
    }
    return list;
}

// Terminate: the process ids are collected first and killed on a separate
// thread after the taskbar thread has left our hook, so Explorer never walks
// its button while the app's windows are being torn down. Store apps are
// skipped: their frame belongs to ApplicationFrameHost.exe, which hosts every
// running Store app.
struct KillList {
    DWORD pids[kMaxGroupWindows];
    int count;
};

DWORD WINAPI KillThread(void* param) {
    KillList* list = (KillList*)param;
    Sleep(100);  // let the taskbar thread return from the hook first
    for (int i = 0; i < list->count; i++) {
        HANDLE process = OpenProcess(PROCESS_TERMINATE, FALSE, list->pids[i]);
        BOOL ok = process && TerminateProcess(process, 0xDEAD777);
        if (process) {
            CloseHandle(process);
        }
        Wh_Log(L"process %u: %s", list->pids[i],
               ok ? L"terminated" : L"couldn't terminate (elevated?)");
    }
    delete list;
    return 0;
}

void TerminateGroupProcesses(void* btnGroup) {
    WindowList windows = CollectGroupWindows(btnGroup);
    KillList* list = new KillList();
    for (int i = 0; i < windows.count; i++) {
        if (windows.immersive[i]) {
            Wh_Log(L"terminate: window %p is a Store app, skipped",
                   windows.hwnds[i]);
            continue;
        }
        DWORD processId = 0;
        GetWindowThreadProcessId(windows.hwnds[i], &processId);
        if (!processId || processId == GetCurrentProcessId()) {
            continue;
        }
        bool seen = false;
        for (int j = 0; j < list->count && !seen; j++) {
            seen = list->pids[j] == processId;
        }
        if (!seen) {
            list->pids[list->count++] = processId;
        }
    }
    if (!list->count) {
        Wh_Log(L"terminate: no process to end");
        delete list;
        return;
    }
    if (!StartWorker(KillThread, list)) {
        delete list;
    }
}

// Sort: public ITaskbarList on a worker thread. A window removed with
// DeleteTab and added back with AddTab goes to the end of its group, so
// re-adding the windows one by one in title order leaves the group sorted.
struct SortList {
    HWND hwnds[kMaxGroupWindows];
    WCHAR titles[kMaxGroupWindows][128];
    int count;
};

DWORD WINAPI SortThread(void* param) {
    SortList* list = (SortList*)param;
    Sleep(100);  // let the taskbar thread return from the hook first
    for (int i = 0; i < list->count; i++) {
        GetWindowTextW(list->hwnds[i], list->titles[i], 128);
    }
    for (int i = 1; i < list->count; i++) {  // insertion sort, n <= 64
        for (int j = i; j > 0 && lstrcmpiW(list->titles[j - 1],
                                           list->titles[j]) > 0;
             j--) {
            std::swap(list->hwnds[j - 1], list->hwnds[j]);
            std::swap(list->titles[j - 1], list->titles[j]);
        }
    }

    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool comReady = SUCCEEDED(hr);
    ITaskbarList* taskbarList = nullptr;
    if (comReady) {
        hr = CoCreateInstance(CLSID_TaskbarList, nullptr, CLSCTX_INPROC_SERVER,
                              IID_ITaskbarList, (void**)&taskbarList);
    }
    if (taskbarList) {
        hr = taskbarList->HrInit();
    }
    if (!taskbarList || FAILED(hr)) {
        Wh_Log(L"sort: ITaskbarList not available, hr=%08X",
               (unsigned)hr);
    } else {
        for (int i = 0; i < list->count; i++) {
            HRESULT hrDelete = taskbarList->DeleteTab(list->hwnds[i]);
            // Always add back, even if the delete failed.
            HRESULT hrAdd = taskbarList->AddTab(list->hwnds[i]);
            Wh_Log(L"sort %d: %s DeleteTab hr=%08X AddTab hr=%08X", i,
                   list->titles[i], (unsigned)hrDelete, (unsigned)hrAdd);
        }
    }
    if (taskbarList) {
        taskbarList->Release();  // our own COM object, not Explorer's
    }
    if (comReady) {
        CoUninitialize();
    }
    delete list;
    return 0;
}

void SortGroupAlphabetically(void* btnGroup) {
    WindowList windows = CollectGroupWindows(btnGroup);
    SortList* list = new SortList();
    for (int i = 0; i < windows.count; i++) {
        if (!windows.immersive[i]) {  // Store apps: their frame is not ours
            list->hwnds[list->count++] = windows.hwnds[i];
        }
    }
    if (list->count < 2) {
        Wh_Log(L"sort: fewer than 2 windows, nothing to sort");
        delete list;
        return;
    }
    if (!StartWorker(SortThread, list)) {
        delete list;
    }
}

// The group's window highest in the z-order is the one used last.
HWND g_topWindow;  // taskbar thread only
void PickTopWindow(HWND hwnd) {
    if (!g_topWindow) {
        g_topWindow = hwnd;
        return;
    }
    // Finding hwnd below the current pick means the pick stays.
    for (HWND w = g_topWindow; w; w = GetWindow(w, GW_HWNDNEXT)) {
        if (w == hwnd) {
            return;
        }
    }
    g_topWindow = hwnd;
}

HWND TopGroupWindow(void* btnGroup) {
    g_topWindow = nullptr;
    ForEachGroupWindow(btnGroup, PickTopWindow);
    return g_topWindow;
}

// ShowJumpView is virtual: it takes the ITaskListUI part of the object, not
// the v_WndProc pThis (on 25H2 a right-click passes pThis + 0x28). That part is
// found by its vtable inside the live object; if it isn't, nothing is called.

void* FindTaskListUI(void* pThis) {
    if (!TaskListUI_vftable) {
        return nullptr;
    }
    for (int offset = 0; offset <= 0x100; offset += sizeof(void*)) {
        void* part = (char*)pThis + offset;
        if (*(void**)part == TaskListUI_vftable) {
            return part;
        }
    }
    return nullptr;
}

void ShowGroupJumpList(void* pThis, void* btnGroup) {
    void* jumpThis = FindTaskListUI(pThis);
    if (!jumpThis || !ShowJumpView_Original) {
        Wh_Log(L"jump list: not available on this Windows build");
        return;
    }
    void* group = GetGroup_Original(btnGroup);
    if (!group) {
        Wh_Log(L"jump list: the button has no group");
        return;
    }
    HRESULT hr = ShowJumpView_Original(jumpThis, group, nullptr, false);
    Wh_Log(L"jump list: this=%p (pThis+0x%X) group=%p hr=%08X",
           jumpThis, (unsigned)((char*)jumpThis - (char*)pThis), group,
           (unsigned)hr);
}

void ExecuteAction(Action action, void* pThis, void* btnGroup) {
    switch (action) {
        case kActionDisabled:
            return;

        case kActionNewInstance: {
            // Launch point: center of the button, like a real click would pass.
            int x = 0;
            int y = 0;
            RECT rect = {};
            GetLocation_Original(btnGroup, nullptr, &rect);
            if (rect.right > rect.left && rect.bottom > rect.top) {
                x = (rect.left + rect.right) / 2;
                y = (rect.top + rect.bottom) / 2;
            }
            // -1 = the group itself, no specific item.
            HandleClick_Original(pThis, btnGroup, -1, kClickActionNewInstance, x,
                                 y);
            return;
        }

        case kActionMinimize:
            ForEachGroupWindow(btnGroup, MinimizeWindow);
            return;
        case kActionMaximize:
            ForEachGroupWindow(btnGroup, MaximizeWindow);
            return;
        case kActionRestore:
            ForEachGroupWindow(btnGroup, RestoreWindow);
            return;
        case kActionClose:
            ForEachGroupWindow(btnGroup, PostCloseWindow);
            return;
        case kActionTerminate:
            TerminateGroupProcesses(btnGroup);
            return;

        case kActionMaximizeOne:
        case kActionRestoreOne:
        case kActionCloseOne: {
            HWND hwnd = TopGroupWindow(btnGroup);
            if (!hwnd) {
                Wh_Log(L"the group has no windows");
            } else if (action == kActionMaximizeOne) {
                MaximizeWindow(hwnd);
            } else if (action == kActionRestoreOne) {
                RestoreWindow(hwnd);
            } else {
                PostCloseWindow(hwnd);
            }
            return;
        }

        case kActionJumpList:
            ShowGroupJumpList(pThis, btnGroup);
            return;

        case kActionSortAlpha:
            SortGroupAlphabetically(btnGroup);
            return;
    }
}

// ---------------------------------------------------------------------------
// Marshaling: the mouse hook thread stores the captured button and posts a
// message to the live task list window, whose hooked v_WndProc runs the action
// on the taskbar's own thread with its own pThis.

Candidates g_pending;  // under g_buttonsMutex

// Taskbar thread. Explorer's own map from a task group to its current button
// tells a shown button from a hidden or replaced one with the same rect.
unsigned GetButtonSeq(void* btnGroup) {
    std::lock_guard<std::mutex> lock(g_buttonsMutex);
    for (int i = 0; i < g_buttonCount; i++) {
        if (g_buttons[i].btnGroup == btnGroup) {
            return g_buttons[i].seq;
        }
    }
    return 0;
}

// Only pointers are logged for candidates: a hidden or replaced button may
// hold released task items, so nothing is read through its items here.
void* ResolveButton(void* pThis, const Candidates& cands, POINT press) {
    void* current = nullptr;
    int currentCount = 0;
    void* unmapped[ARRAYSIZE(cands.btnGroup)];
    void* unmappedGroup[ARRAYSIZE(cands.btnGroup)];
    int unmappedCount = 0;
    for (int i = 0; i < cands.count; i++) {
        void* c = cands.btnGroup[i];
        if (!IsKnownButton(c) || !IsLiveBtnGroup(c)) {
            Wh_Log(L"candidate %p: gone", c);
            continue;
        }
        // The cached rect may be stale: read it fresh, the objects are alive
        // on this thread. The side tolerance absorbs a small sideways shift.
        RememberButton(c, false);
        RECT now = {};
        GetLocation_Original(c, nullptr, &now);
        if (press.x < now.left - g_sideTolerance ||
            press.x >= now.right + g_sideTolerance) {
            Wh_Log(L"candidate %p: now at %d..%d, not under x=%d", c,
                   now.left, now.right, press.x);
            continue;
        }
        void* group = GetGroup_Original(c);
        int index = -1;
        void* mapped = group && GetTBGroupFromGroup_Original
                           ? GetTBGroupFromGroup_Original(pThis, group, &index)
                           : nullptr;
        Wh_Log(L"candidate %p: rect=%d..%d group=%p mapped=%p index=%d "
               L"seq=%u",
               c, now.left, now.right, group, mapped, index, GetButtonSeq(c));
        if (mapped == c) {
            current = c;
            currentCount++;
        } else if (mapped) {
            // The group has another button now: this one was replaced.
            ForgetButton(c);
        } else if (group) {
            unmapped[unmappedCount] = c;
            unmappedGroup[unmappedCount] = group;
            unmappedCount++;
        }
    }
    if (currentCount == 1) {
        return current;
    }
    // No current one (the map may not know this list). Candidates of one and
    // the same group are the same app (e.g. its pinned and running buttons):
    // the most recently laid out one is used. Different groups: refuse.
    if (currentCount == 0 && unmappedCount > 0) {
        void* best = unmapped[0];
        for (int i = 1; i < unmappedCount; i++) {
            if (unmappedGroup[i] != unmappedGroup[0]) {
                Wh_Log(L"%d unmapped candidates of different apps: "
                       L"ambiguous, not executed",
                       unmappedCount);
                return nullptr;
            }
            if (GetButtonSeq(unmapped[i]) > GetButtonSeq(best)) {
                best = unmapped[i];
            }
        }
        return best;
    }
    Wh_Log(L"%d current candidates: ambiguous, not executed",
           currentCount);
    return nullptr;
}

LPARAM PackPoint(POINT pt) {
    return (LPARAM)((ULONG)(LONG)pt.x) |
           ((LPARAM)((ULONG)(LONG)pt.y) << 32);
}

POINT UnpackPoint(LPARAM value) {
    POINT pt;
    pt.x = (LONG)(DWORD)(value & 0xFFFFFFFF);
    pt.y = (LONG)(DWORD)((ULONGLONG)value >> 32);
    return pt;
}

LRESULT WINAPI TaskListWndProc_Hook(void* pThis,
                                    HWND hwnd,
                                    UINT msg,
                                    WPARAM wParam,
                                    LPARAM lParam) {
    if (msg == g_msgDragToDesktop) {
        POINT pressPoint = UnpackPoint(lParam);
        Candidates cands;
        {
            std::lock_guard<std::mutex> lock(g_buttonsMutex);
            cands = g_pending;
            g_pending.count = 0;
        }

        Wh_Log(L"drag end: press=%d,%d pThis=%p candidates=%d",
               pressPoint.x, pressPoint.y, pThis, cands.count);

        void* btnGroup = ResolveButton(pThis, cands, pressPoint);
        if (!btnGroup) {
            Wh_Log(L"no button resolved: not executed");
            return 0;
        }

        Wh_Log(L"button %p app: %s", btnGroup,
               ButtonTitle(btnGroup).title);
        Action action = g_action;
        Wh_Log(L"running action %d", action);
        ExecuteAction(action, pThis, btnGroup);
        Wh_Log(L"action %d executed", action);
        return 0;
    }

    return TaskListWndProc_Original(pThis, hwnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Taskbar window discovery (thread-safe: only reads the window tree).

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD processId = 0;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &processId) &&
                processId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    return hTaskbarWnd;
}

// The task list window that receives the posted message and whose v_WndProc
// runs the action. The live CTaskListWnd reports GetHWND = null, but this
// window is the one Explorer uses for it (proven on 25H2: its v_WndProc pThis
// is the same object that handles every taskbar click).
HWND FindTaskListWnd() {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return nullptr;
    }
    HWND hTaskSwWnd = (HWND)GetProp(hTaskbarWnd, L"TaskbandHWND");
    if (!hTaskSwWnd) {
        return nullptr;
    }
    return FindWindowEx(hTaskSwWnd, nullptr, L"MSTaskListWClass", nullptr);
}

// ---------------------------------------------------------------------------
// Drag gesture detection (left button only), on the low level mouse hook.

struct Gesture {
    bool tracking = false;
    bool isDrag = false;
    POINT startPoint = {};
    Candidates candidates = {};
    int upPolls = 0;  // consecutive polls reading the button as up
};

Gesture g_gesture;

void FinishGesture(POINT point);
void OnMouseMove(POINT point);
HWND GetTaskbarWnd();

// Explorer consumes the button-up of a taskbar button drag, so a 50 ms timer
// on the hook thread finishes the gesture once the button is no longer down.
UINT_PTR g_pollTimer = 0;

// The first press after the mod loads makes Explorer report its buttons
// (SetBounds) about 100 ms later, often after the pointer already left the
// taskbar. Then the poll timer looks the button up again, up to 10 x 50 ms.
constexpr int kLateLookupTries = 10;
int g_lateTries = 0;  // > 0 while a finished drag waits for its button
POINT g_latePress;

void StopPollTimer() {
    if (g_lateTries) {
        return;  // the late lookup still needs the timer
    }
    if (g_pollTimer) {
        KillTimer(nullptr, g_pollTimer);
        g_pollTimer = 0;
    }
}

void StartPollTimer() {
    if (!g_pollTimer) {
        g_pollTimer = SetTimer(nullptr, 0, 50, nullptr);
    }
}

int DragThreshold() {
    int threshold = GetSystemMetrics(SM_CXDRAG) * 4;
    return threshold < 12 ? 12 : threshold;
}

void OnButtonDown(POINT point) {
    g_gesture = {};

    if (g_action == kActionDisabled) {
        return;
    }

    HWND hTaskbarWnd = GetTaskbarWnd();
    RECT taskbarRect = {};
    if (!hTaskbarWnd || !GetWindowRect(hTaskbarWnd, &taskbarRect) ||
        !PtInRect(&taskbarRect, point)) {
        // The press is not on the taskbar.
        return;
    }
    // A fullscreen or topmost window can cover the taskbar: the press must
    // hit the taskbar window itself.
    HWND hit = WindowFromPoint(point);
    if (!hit || GetAncestor(hit, GA_ROOT) != hTaskbarWnd) {
        Wh_Log(L"press at %d,%d: window %p covers the taskbar, ignored",
               point.x, point.y, hit);
        return;
    }

    // The pressed button is the known button under the pointer. Buttons laid
    // out before the mod loaded become known only when this first press makes
    // Explorer lay them out again, so with no match the gesture is still
    // followed and the taskbar thread looks the button up again at drag end.
    int knownCount = 0;
    FindButtonsAt(point, &g_gesture.candidates, &knownCount);
    if (!g_gesture.candidates.count) {
        Wh_Log(L"press at %d,%d: no known button there yet (%d known), "
               L"looked up again at drag end",
               point.x, point.y, knownCount);
    } else {
        Wh_Log(L"press at %d,%d: %d candidates (%d known)", point.x,
               point.y, g_gesture.candidates.count, knownCount);
    }

    g_gesture.tracking = true;
    g_gesture.startPoint = point;
    StartPollTimer();
    Wh_Log(L"drag start at %d,%d", point.x, point.y);
}

void PostDragEnd(const Candidates& cands, POINT press);

void LateLookup() {
    Candidates cands;
    int known = 0;
    FindButtonsAt(g_latePress, &cands, &known);
    if (!cands.count && g_lateTries < kLateLookupTries) {
        g_lateTries++;
        return;
    }
    Wh_Log(L"late lookup after %d ms: %d candidates (%d known)",
           g_lateTries * 50, cands.count, known);
    g_lateTries = 0;
    if (cands.count) {
        PostDragEnd(cands, g_latePress);
    }
}

void OnPoll() {
    if (g_lateTries) {
        LateLookup();
    }
    if (!g_gesture.tracking) {
        StopPollTimer();
        return;
    }
    // While the pointer is over an elevated window the mouse hook gets no
    // events, but GetCursorPos still works: feed it as a move.
    POINT cursor = {};
    if (GetCursorPos(&cursor)) {
        OnMouseMove(cursor);
        if (!g_gesture.tracking) {
            return;
        }
    }
    if (GetAsyncKeyState(VK_LBUTTON) & 0x8000) {
        g_gesture.upPolls = 0;
        return;
    }
    // With an elevated window in front (e.g. an admin terminal), Explorer
    // reads the button as up while it is still held. So only a long run of
    // "up" readings ends the gesture here; leaving the taskbar is caught above.
    constexpr int kUpPollsToFinish = 20;  // 20 x 50 ms = 1 s
    if (++g_gesture.upPolls == 1) {
        Wh_Log(L"button reads up but no button-up seen yet (elevated "
               L"window in front?)");
    }
    if (g_gesture.upPolls < kUpPollsToFinish) {
        return;
    }
    POINT point = {};
    GetCursorPos(&point);
    Wh_Log(L"button up missed, finished by polling at %d,%d", point.x,
           point.y);
    FinishGesture(point);
}

HWND g_taskbarWnd = nullptr;

HWND GetTaskbarWnd() {
    if (!g_taskbarWnd || !IsWindow(g_taskbarWnd)) {
        g_taskbarWnd = FindCurrentProcessTaskbarWnd();
    }
    return g_taskbarWnd;
}

void OnMouseMove(POINT point) {
    if (!g_gesture.tracking) {
        return;
    }

    if (!g_gesture.isDrag) {
        int threshold = DragThreshold();
        if (abs(point.x - g_gesture.startPoint.x) <= threshold &&
            abs(point.y - g_gesture.startPoint.y) <= threshold) {
            return;
        }
        g_gesture.isDrag = true;
        Wh_Log(L"drag detected");
    }

    // Act as soon as the pointer leaves the taskbar: Explorer swallows the
    // button-up of a taskbar button drag, so waiting for the release is not
    // reliable.
    HWND hTaskbarWnd = GetTaskbarWnd();
    RECT taskbarRect = {};
    if (hTaskbarWnd && GetWindowRect(hTaskbarWnd, &taskbarRect) &&
        !PtInRect(&taskbarRect, point)) {
        Wh_Log(L"pointer left the taskbar at %d,%d", point.x, point.y);
        FinishGesture(point);
    }
}

void FinishGesture(POINT point) {
    StopPollTimer();

    Gesture gesture = g_gesture;
    g_gesture = {};

    if (!gesture.isDrag) {
        Wh_Log(L"release without drag (plain click)");
        return;
    }

    HWND hTaskbarWnd = GetTaskbarWnd();
    if (!hTaskbarWnd) {
        Wh_Log(L"taskbar window is gone");
        return;
    }

    // Released back on the taskbar: keep the normal reorder behaviour.
    RECT taskbarRect = {};
    if (!GetWindowRect(hTaskbarWnd, &taskbarRect)) {
        Wh_Log(L"couldn't get the taskbar rect");
        return;
    }
    if (PtInRect(&taskbarRect, point)) {
        Wh_Log(L"drag ended inside the taskbar (reorder)");
        return;
    }

    HWND hListWnd = FindTaskListWnd();
    if (!hListWnd) {
        Wh_Log(L"no task list window to post to");
        return;
    }

    Wh_Log(L"drag ended outside the taskbar at %d,%d", point.x,
           point.y);

    if (!gesture.candidates.count) {
        Wh_Log(L"no button known at %d,%d yet: looking it up again "
               L"every 50 ms",
               gesture.startPoint.x, gesture.startPoint.y);
        g_latePress = gesture.startPoint;
        g_lateTries = 1;
        StartPollTimer();
        return;
    }
    PostDragEnd(gesture.candidates, gesture.startPoint);
}

void PostDragEnd(const Candidates& cands, POINT press) {
    HWND hListWnd = FindTaskListWnd();
    if (!hListWnd) {
        Wh_Log(L"no task list window to post to");
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_buttonsMutex);
        g_pending = cands;
    }
    PostMessage(hListWnd, g_msgDragToDesktop, 0, PackPoint(press));
}

void OnButtonUp(POINT point) {
    Wh_Log(L"button up at %d,%d (tracking=%d)", point.x, point.y,
           g_gesture.tracking ? 1 : 0);
    if (g_gesture.tracking) {
        // Moves may have been missed (elevated window): check the release
        // point as a move first.
        OnMouseMove(point);
        if (g_gesture.tracking) {
            FinishGesture(point);
        }
    }
}

LRESULT CALLBACK MouseHookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code >= 0) {
        auto* data = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);
        if (data && !(data->flags & LLMHF_INJECTED)) {
            switch (wParam) {
                case WM_LBUTTONDOWN:
                    OnButtonDown(data->pt);
                    break;
                case WM_MOUSEMOVE:
                    OnMouseMove(data->pt);
                    break;
                case WM_LBUTTONUP:
                    OnButtonUp(data->pt);
                    break;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

HANDLE g_hookThread = nullptr;
DWORD g_hookThreadId = 0;

DWORD WINAPI MouseHookThread(void* readyEvent) {
    // Create the message queue before Wh_ModInit returns, so the WM_QUIT
    // posted by Wh_ModUninit always arrives.
    MSG msg;
    PeekMessage(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetEvent((HANDLE)readyEvent);

    HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, MouseHookProc, nullptr, 0);
    if (!hook) {
        Wh_Log(L"SetWindowsHookEx failed: %u", GetLastError());
        return 0;
    }
    Wh_Log(L"mouse hook installed");

    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        if (msg.hwnd == nullptr && msg.message == WM_TIMER) {
            OnPoll();
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    g_lateTries = 0;
    StopPollTimer();
    UnhookWindowsHookEx(hook);
    Wh_Log(L"mouse hook removed");
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    HMODULE taskbarModule = LoadLibraryEx(L"taskbar.dll", nullptr,
                                          LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!taskbarModule) {
        Wh_Log(L"Couldn't load taskbar.dll, only Windows 11 is supported");
        return FALSE;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {
                LR"(protected: virtual __int64 __cdecl CTaskListWnd::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))",
                LR"(?v_WndProc@CTaskListWnd@@MEAA_JPEAUHWND__@@I_K_J@Z)",
            },
            &TaskListWndProc_Original,
            TaskListWndProc_Hook,
        },
        {
            {
                LR"(public: virtual void __cdecl CTaskBtnGroup::SetBounds(struct winrt::Windows::Foundation::Rect))",
                LR"(?SetBounds@CTaskBtnGroup@@UEAAXURect@Foundation@Windows@winrt@@@Z)",
            },
            &SetBounds_Original,
            SetBounds_Hook,
        },
        {
            {
                LR"(private: virtual __cdecl CTaskBtnGroup::~CTaskBtnGroup(void))",
                LR"(??1CTaskBtnGroup@@EEAA@XZ)",
            },
            &BtnGroupDtor_Original,
            BtnGroupDtor_Hook,
        },
        {
            {
                LR"(private: virtual void * __cdecl CTaskBtnGroup::`scalar deleting destructor'(unsigned int))",
                LR"(??_GCTaskBtnGroup@@EEAAPEAXI@Z)",
            },
            &BtnGroupDeletingDtor_Original,
            BtnGroupDeletingDtor_Hook,
            true,  // optional: the destructor hook above is enough on its own
        },
        {
            {
                LR"(private: virtual void * __cdecl CTaskBtnGroup::`vector deleting destructor'(unsigned int))",
                LR"(??_ECTaskBtnGroup@@EEAAPEAXI@Z)",
            },
            &BtnGroupVectorDeletingDtor_Original,
            BtnGroupVectorDeletingDtor_Hook,
            true,  // optional: may inline the destructor body
        },
        {
            {
                LR"(public: virtual void __cdecl CTaskBtnGroup::Shutdown(void))",
                LR"(?Shutdown@CTaskBtnGroup@@UEAAXXZ)",
            },
            &BtnGroupShutdown_Original,
            BtnGroupShutdown_Hook,
        },
        {
            {
                LR"(public: virtual long __cdecl CTaskListWnd::ShowJumpView(struct ITaskGroup *,struct ITaskItem *,bool))",
                LR"(?ShowJumpView@CTaskListWnd@@UEAAJPEAUITaskGroup@@PEAUITaskItem@@_N@Z)",
            },
            &ShowJumpView_Original,
            nullptr,
            true,  // optional: without it only the jump list action is lost
        },
        {
            {
                LR"(const CTaskBtnGroup::`vftable'{for `ITaskBtnGroup'})",
            },
            &BtnGroup_vftable,
        },
        {
            {
                LR"(protected: void __cdecl CTaskListWnd::_SetActiveItem(struct ITaskBtnGroup *,int))",
                LR"(?_SetActiveItem@CTaskListWnd@@IEAAXPEAUITaskBtnGroup@@H@Z)",
            },
            &SetActiveItem_Original,
            SetActiveItem_Hook,
        },
        {
            {
                LR"(protected: void __cdecl CTaskListWnd::_HandleClick(struct ITaskBtnGroup *,int,enum CTaskListWnd::eCLICKACTION,int,int))",
                LR"(?_HandleClick@CTaskListWnd@@IEAAXPEAUITaskBtnGroup@@HW4eCLICKACTION@1@HH@Z)",
            },
            &HandleClick_Original,
        },
        {
            {
                LR"(public: virtual void __cdecl CTaskBtnGroup::GetLocation(struct ITaskItem *,struct tagRECT *))",
                LR"(?GetLocation@CTaskBtnGroup@@UEAAXPEAUITaskItem@@PEAUtagRECT@@@Z)",
            },
            &GetLocation_Original,
        },
        {
            {
                LR"(public: virtual struct ITaskGroup * __cdecl CTaskBtnGroup::GetGroup(void))",
                LR"(?GetGroup@CTaskBtnGroup@@UEAAPEAUITaskGroup@@XZ)",
            },
            &GetGroup_Original,
        },
        {
            {
                LR"(protected: struct ITaskBtnGroup * __cdecl CTaskListWnd::_GetTBGroupFromGroup(struct ITaskGroup *,int *))",
                LR"(?_GetTBGroupFromGroup@CTaskListWnd@@IEAAPEAUITaskBtnGroup@@PEAUITaskGroup@@PEAH@Z)",
            },
            &GetTBGroupFromGroup_Original,
            nullptr,
            true,  // optional: without it only one candidate can be used
        },
        {
            {
                LR"(public: virtual int __cdecl CTaskBtnGroup::GetNumItems(void))",
                LR"(?GetNumItems@CTaskBtnGroup@@UEAAHXZ)",
            },
            &GetNumItems_Original,
        },
        {
            {
                LR"(public: virtual struct ITaskItem * __cdecl CTaskBtnGroup::GetTaskItem(int))",
                LR"(?GetTaskItem@CTaskBtnGroup@@UEAAPEAUITaskItem@@H@Z)",
            },
            &GetTaskItem_Original,
        },
        {
            {
                LR"(public: virtual struct HWND__ * __cdecl CWindowTaskItem::GetWindow(void))",
                LR"(?GetWindow@CWindowTaskItem@@UEAAPEAUHWND__@@XZ)",
            },
            &WindowTaskItem_GetWindow_Original,
        },
        {
            {
                LR"(public: virtual struct HWND__ * __cdecl CImmersiveTaskItem::GetWindow(void))",
                LR"(?GetWindow@CImmersiveTaskItem@@UEAAPEAUHWND__@@XZ)",
            },
            &ImmersiveTaskItem_GetWindow_Original,
        },
        {
            {
                LR"(const CImmersiveTaskItem::`vftable'{for `ITaskItem'})",
            },
            &ImmersiveTaskItem_vftable,
        },
        {
            {
                LR"(const CTaskListWnd::`vftable'{for `ITaskListUI'})",
            },
            &TaskListUI_vftable,
            nullptr,
            true,  // optional: without it only the jump list action is lost
        },
    };

    if (!WindhawkUtils::HookSymbols(taskbarModule, taskbarDllHooks,
                                    ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"HookSymbols failed");
        return FALSE;
    }

    g_msgDragToDesktop =
        RegisterWindowMessage(L"Windhawk_DragToDesktop_" WH_MOD_ID);

    HANDLE ready = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!ready) {
        Wh_Log(L"CreateEvent failed: %u", GetLastError());
        return FALSE;
    }
    g_hookThread = CreateThread(nullptr, 0, MouseHookThread, ready, 0,
                                &g_hookThreadId);
    if (g_hookThread) {
        WaitForSingleObject(ready, INFINITE);
    }
    CloseHandle(ready);
    if (!g_hookThread) {
        Wh_Log(L"CreateThread failed: %u", GetLastError());
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L">");

    if (g_hookThread) {
        PostThreadMessage(g_hookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hookThread, INFINITE);
        CloseHandle(g_hookThread);
        g_hookThread = nullptr;
    }

    WaitForWorkers();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    LoadSettings();
}
