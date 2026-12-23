// ==WindhawkMod==
// @id              taskbar-bring-here
// @name            Taskbar Bring Here
// @name:ru-RU      Перенос окна на монитор по клику на панели задач
// @description     Move an open window to the clicked taskbar's monitor with a double-click or a modified click
// @description:ru-RU Переносит открытое окно на монитор, где вы дважды нажали на значок или щёлкнули с клавишей
// @version         1.1
// @author          limpompo
// @github          https://github.com/limpompo
// @homepage        https://github.com/limpompo/windhawk-mods-limpompo/tree/main/mods/taskbar-bring-here
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Bring Here

Windows 11 x64, native taskbar. Show taskbar buttons on all displays.
Double-click a running app on the destination taskbar. The first click runs
immediately as usual. The second moves the window instead of toggling it.
Ctrl+click and Shift+click are alternative triggers. On the same monitor
and for pinned launchers without a window, Windows handles the click normally.
Combined buttons are ignored by default. If enabled, the first window in
taskbar order moves, even if a different window was used more recently.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- gesture: double
  $name: Move window with
  $name:ru-RU: Как переносить окно
  $options:
  - double: Double left-click
  - ctrl: Ctrl + left-click
  - shift: Shift + left-click
  $options:ru-RU:
  - double: Двойной щелчок ЛКМ
  - ctrl: Ctrl + ЛКМ
  - shift: Shift + ЛКМ
- interval: 0
  $name: Double-click interval in ms (0 uses Windows settings)
  $name:ru-RU: Интервал двойного щелчка в мс (0 — как в Windows)
- center: false
  $name: Center the window instead of keeping its relative position
  $name:ru-RU: Разместить по центру вместо сохранения относительного положения
- keepMaximized: true
  $name: Keep maximized windows maximized
  $name:ru-RU: Сохранять развёрнутое состояние окна
- moveFirst: false
  $name: Move the first window in taskbar order for combined buttons
  $name:ru-RU: Для группы переносить первое окно по порядку на панели задач
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windowsx.h>

enum class Gesture { Double, Ctrl, Shift };
static Gesture gesture;
static UINT interval;
static bool center, keepMaximized, moveFirst;

static void (WINAPI* originalClick)(void*, void*, int, int, int, int);
static HRESULT (WINAPI* originalHotKey)(void*, short, unsigned short);
static DWORD hotKeyThread;
static int (WINAPI* groupType)(void*);
static int (WINAPI* itemCount)(void*);
static void* (WINAPI* getItem)(void*, int);
static HWND (WINAPI* windowOf)(void*);
static HWND (WINAPI* immersiveWindowOf)(void*);
static void* immersiveTable;

struct Click {
    HWND window;
    HMONITOR monitor;
    POINT point;
    DWORD time;
};
static Click last;

static bool Matches(Click click, int action, bool ctrl, bool shift, bool alt) {
    Click prev = last;
    last = {};
    if (alt || (ctrl && shift)) return false;
    if (gesture == Gesture::Ctrl) return ctrl && (action == 4 || action == 0);
    if (gesture == Gesture::Shift) return shift && (action == 3 || action == 0);
    if (ctrl || shift || action != 0) return false;

    if (prev.window == click.window && prev.monitor == click.monitor &&
        click.time - prev.time <= (interval ? interval : GetDoubleClickTime()) &&
        abs(click.point.x - prev.point.x) <= GetSystemMetrics(SM_CXDOUBLECLK) / 2 &&
        abs(click.point.y - prev.point.y) <= GetSystemMetrics(SM_CYDOUBLECLK) / 2) {
        return true;
    }
    last = click;
    return false;
}

static LONG Offset(LONG pos, LONG oldSpace, LONG newSpace) {
    if (center || oldSpace <= 0) return newSpace / 2;
    return MulDiv(std::clamp(pos, 0L, oldSpace), newSpace, oldSpace);
}

// WINDOWPLACEMENT uses workspace coordinates for ordinary top-level windows.
static RECT Area(const MONITORINFO& mi, bool tool) {
    RECT area = mi.rcWork;
    if (!tool) {
        OffsetRect(&area, mi.rcMonitor.left - area.left, mi.rcMonitor.top - area.top);
    }
    return area;
}

static RECT Place(RECT r, RECT from, RECT to, UINT srcDpi, UINT dstDpi) {
    LONG w = r.right - r.left, h = r.bottom - r.top;
    // Relative offsets use the old size, destination bounds use the new size.
    LONG width = w, height = h;
    if (srcDpi && dstDpi && srcDpi != dstDpi) {
        width = std::max(1, MulDiv(w, dstDpi, srcDpi));
        height = std::max(1, MulDiv(h, dstDpi, srcDpi));
    }
    width = std::min(width, to.right - to.left);
    height = std::min(height, to.bottom - to.top);
    LONG x = to.left + Offset(r.left - from.left, from.right - from.left - w,
                              to.right - to.left - width);
    LONG y = to.top + Offset(r.top - from.top, from.bottom - from.top - h,
                             to.bottom - to.top - height);
    return {x, y, x + width, y + height};
}

static bool MoveHere(HWND hwnd, HMONITOR from, HMONITOR to, HWND tray) {
    MONITORINFO src{sizeof(src)}, dst{sizeof(dst)};
    WINDOWPLACEMENT wp{sizeof(wp)};
    if (!GetMonitorInfo(from, &src) || !GetMonitorInfo(to, &dst) ||
        !GetWindowPlacement(hwnd, &wp) || IsRectEmpty(&wp.rcNormalPosition)) {
        return false;
    }
    bool maximize = keepMaximized &&
        (wp.showCmd == SW_SHOWMAXIMIZED || (wp.flags & WPF_RESTORETOMAXIMIZED));
    bool tool = GetWindowLongPtr(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW;
    auto awareness = GetAwarenessFromDpiAwarenessContext(GetWindowDpiAwarenessContext(hwnd));
    UINT srcDpi = awareness == DPI_AWARENESS_PER_MONITOR_AWARE ? GetDpiForWindow(hwnd) : 0;
    wp.rcNormalPosition = Place(wp.rcNormalPosition, Area(src, tool), Area(dst, tool),
                                srcDpi, GetDpiForWindow(tray));
    wp.flags = WPF_ASYNCWINDOWPLACEMENT;
    wp.ptMaxPosition = {-1, -1};
    wp.showCmd = SW_SHOWNORMAL;
    if (!SetWindowPlacement(hwnd, &wp)) return false;
    if (maximize) ShowWindowAsync(hwnd, SW_MAXIMIZE);
    SetForegroundWindow(hwnd);
    return true;
}

static HWND Target(void* group, int index) {
    if (!group) return nullptr;
    int type = groupType(group);
    if (type == 3 && moveFirst) index = 0;
    else if (type != 1) return nullptr;
    if (index < 0 || index >= itemCount(group)) return nullptr;
    void* item = getItem(group, index);
    if (!item) return nullptr;
    return *static_cast<void**>(item) == immersiveTable
        ? immersiveWindowOf(item) : windowOf(item);
}

static HRESULT WINAPI OnHotKey(void* self, short key, unsigned short flags) {
    DWORD previous = hotKeyThread;
    hotKeyThread = GetCurrentThreadId();
    HRESULT result = originalHotKey(self, key, flags);
    hotKeyThread = previous;
    return result;
}

static HWND ClickedTaskbar(POINT pt) {
    INPUT_MESSAGE_SOURCE source{};
    if (hotKeyThread == GetCurrentThreadId() ||
        (GetCurrentInputMessageSource(&source) && source.deviceType == IMDT_KEYBOARD) ||
        GetKeyState(VK_LWIN) < 0 || GetKeyState(VK_RWIN) < 0 ||
        GetKeyState(VK_RETURN) < 0 || GetKeyState(VK_SPACE) < 0) {
        return nullptr;
    }

    HWND tray = GetAncestor(WindowFromPoint(pt), GA_ROOT);
    WCHAR name[64];
    if (!tray || !GetClassNameW(tray, name, ARRAYSIZE(name))) return nullptr;
    if (wcscmp(name, L"Shell_TrayWnd") && wcscmp(name, L"Shell_SecondaryTrayWnd")) {
        return nullptr;
    }
    return tray;
}

static void WINAPI OnClick(void* self, void* group, int index, int action,
                           int a, int b) {
    DWORD pos = GetMessagePos();
    POINT pt{GET_X_LPARAM(pos), GET_Y_LPARAM(pos)};
    HWND tray = ClickedTaskbar(pt);
    HWND hwnd = tray ? Target(group, index) : nullptr;
    HMONITOR to = tray ? MonitorFromWindow(tray, MONITOR_DEFAULTTONULL) : nullptr;
    HMONITOR from = hwnd ? MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL) : nullptr;
    if (!from || !to || from == to) {
        last = {};
    } else if (Matches({hwnd, to, pt, static_cast<DWORD>(GetMessageTime())}, action,
                       GetKeyState(VK_CONTROL) < 0, GetKeyState(VK_SHIFT) < 0,
                       GetKeyState(VK_MENU) < 0) && MoveHere(hwnd, from, to, tray)) {
        return;
    }
    originalClick(self, group, index, action, a, b);
}

static HMODULE taskbar;

BOOL Wh_ModInit() {
    WindhawkUtils::StringSetting value(Wh_GetStringSetting(L"gesture"));
    gesture = !wcscmp(value, L"ctrl") ? Gesture::Ctrl :
              !wcscmp(value, L"shift") ? Gesture::Shift : Gesture::Double;
    interval = std::max(0, Wh_GetIntSetting(L"interval"));
    center = Wh_GetIntSetting(L"center");
    keepMaximized = Wh_GetIntSetting(L"keepMaximized");
    moveFirst = Wh_GetIntSetting(L"moveFirst");

    taskbar = LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!taskbar) return FALSE;
    // taskbar.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{L"public: virtual enum eTBGROUPTYPE __cdecl CTaskBtnGroup::GetGroupType(void)"}, &groupType},
        {{L"public: virtual int __cdecl CTaskBtnGroup::GetNumItems(void)"}, &itemCount},
        {{L"public: virtual struct ITaskItem * __cdecl CTaskBtnGroup::GetTaskItem(int)"}, &getItem},
        {{L"public: virtual struct HWND__ * __cdecl CWindowTaskItem::GetWindow(void)"}, &windowOf},
        {{L"public: virtual struct HWND__ * __cdecl CImmersiveTaskItem::GetWindow(void)"}, &immersiveWindowOf},
        {{L"const CImmersiveTaskItem::`vftable'{for `ITaskItem'}"}, &immersiveTable},
        {{L"public: virtual long __cdecl CTaskListWnd::HandleWinNumHotKey(short,unsigned short)"}, &originalHotKey, OnHotKey},
        {{L"protected: void __cdecl CTaskListWnd::_HandleClick(struct ITaskBtnGroup *,int,enum CTaskListWnd::eCLICKACTION,int,int)"}, &originalClick, OnClick},
    };
    if (!WindhawkUtils::HookSymbols(taskbar, hooks, ARRAYSIZE(hooks))) {
        FreeLibrary(taskbar);
        taskbar = nullptr;
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
    if (taskbar) FreeLibrary(taskbar);
}

BOOL Wh_ModSettingsChanged(BOOL* reload) {
    *reload = TRUE;
    return TRUE;
}
