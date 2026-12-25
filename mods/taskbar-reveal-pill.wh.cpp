// ==WindhawkMod==
// @id              taskbar-reveal-pill
// @name            Taskbar Reveal Pill
// @name:ru-RU      Taskbar Reveal Pill — полоска панели задач
// @description     Click or hover over a small bar at the bottom of each monitor to show the Windows 11 taskbar without resizing maximized windows.
// @description:ru-RU Показывает панель задач Windows 11 по щелчку или наведению на полоску внизу каждого экрана, не меняя размер развёрнутых окон.
// @version         1.3.0
// @author          Rival
// @github          https://github.com/Tri3XFox
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Reveal Pill

## English

**Windows 11 x64, bottom taskbar.** Turn on **Settings → Personalization →
Taskbar → Taskbar behaviors → Automatically hide the taskbar**. To use the
pill on other displays, also enable **Show my taskbar on all displays**.
The taskbar appears over your windows without shrinking their work area.

- **Click:** click the pill to open the taskbar. It stays open until you click
  the pill again. You can keep the pill at the bottom or move it above the
  open taskbar. If the pill overlaps icons, turn off “Keep the pill at the bottom”.
- **Hover:** point at the pill to reveal the taskbar. Windows handles hiding.
- **Windows default:** no pill on that display.

The primary display and secondary displays have separate settings. Secondary
displays share one set of options, but each taskbar opens independently.
Sizes are in pixels at 100% scaling. Appearance changes keep open taskbars open.

**Optional:** with the FluentGlass theme in Windows 11 Taskbar Styler, set
the style constant `BottomGap` to at least the bottom offset plus the pill
thickness plus 4. For example, use `BottomGap=24` for a 10 px offset and a
10 px pill. The mod does not change your theme or Windows settings.

Tested on Windows 11 build 26300.10253 with two displays. This mod uses
internal Explorer symbols, which may change after Windows updates.
Disable the mod to return to Windows' normal auto-hide behavior.

## Русский

**Windows 11 x64, панель задач внизу.** Включите «Параметры → Персонализация →
Панель задач → Поведение панели задач → Автоматически скрывать панель задач».
Для других экранов включите показ панели задач на всех дисплеях.
Панель открывается поверх окон, не уменьшая их рабочую область.

- **Щелчок:** нажмите на полоску, чтобы открыть панель, и ещё раз, чтобы закрыть.
  Полоску можно оставить внизу или переместить над открытой панелью.
  Если полоска перекрывает значки, отключите «Оставлять полоску снизу».
- **Наведение:** подведите указатель к полоске. Скрытием панели управляет Windows.
- **Без полоски:** обычное поведение Windows на этом экране.

Настройки основного и дополнительных экранов разделены. Все дополнительные
экраны используют одни настройки, но панели открываются независимо.
Размеры указаны в пикселях при масштабе 100%. Изменение оформления не закрывает панели.

**Необязательно:** для темы FluentGlass в Windows 11 Taskbar Styler задайте
константу `BottomGap` не меньше суммы отступа снизу, толщины полоски и 4 пикселей.
Пример для отступа 10 и толщины 10: `BottomGap=24`.
Мод не меняет тему и настройки Windows.

Проверено на Windows 11, сборка 26300.10253, с двумя экранами. После обновления
Windows внутренние функции Проводника могут измениться. Для возврата к обычному
автоскрытию отключите мод.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- mainMode: click
  $name: Primary display — activation
  $options:
    - click: Click to open or close
    - hover: Hover
    - native: Windows default (no pill)
  $name:ru-RU: Основной экран — режим
  $options:ru-RU:
    - click: Щелчок — открыть / закрыть
    - hover: Наведение
    - native: Без полоски (Windows)
- mainWidth: 260
  $name: Primary display — width (48–800 px)
  $name:ru-RU: Основной экран — ширина (48–800)
- mainGap: 5
  $name: Primary display — bottom offset (0–16 px)
  $name:ru-RU: Основной экран — отступ от низа экрана (0–16)
- mainBottom: true
  $name: Primary display — keep the pill at the bottom when the taskbar is open
  $name:ru-RU: Основной экран — оставлять полоску снизу при открытой панели
  $description: Click mode only. Turn off to move the pill above the open taskbar.
  $description:ru-RU: В режиме щелчка. Если выключить, полоска переместится над панелью.
- mainTransparency: 22
  $name: Primary display — transparency (0–95%, 0 is opaque)
  $name:ru-RU: Основной экран — прозрачность в % (0 — сплошная, до 95)
- secondMode: click
  $name: Secondary displays — activation
  $options:
    - click: Click to open or close
    - hover: Hover
    - native: Windows default (no pill)
  $name:ru-RU: Дополнительные экраны — режим
  $options:ru-RU:
    - click: Щелчок — открыть / закрыть
    - hover: Наведение
    - native: Без полоски (Windows)
- secondWidth: 260
  $name: Secondary displays — width (48–800 px)
  $name:ru-RU: Дополнительные экраны — ширина (48–800)
- secondGap: 5
  $name: Secondary displays — bottom offset (0–16 px)
  $name:ru-RU: Дополнительные экраны — отступ от низа экрана (0–16)
- secondBottom: true
  $name: Secondary displays — keep the pill at the bottom when the taskbar is open
  $name:ru-RU: Дополнительные экраны — оставлять полоску снизу при открытой панели
  $description: Click mode only. Turn off to move the pill above the open taskbar.
  $description:ru-RU: В режиме щелчка. Если выключить, полоска переместится над панелью.
- secondTransparency: 22
  $name: Secondary displays — transparency (0–95%, 0 is opaque)
  $name:ru-RU: Дополнительные экраны — прозрачность в % (0 — сплошная, до 95)
- height: 5
  $name: Pill thickness (2–16 px)
  $name:ru-RU: Толщина (2–16)
- trigger: 12
  $name: Hover only — activation height from the bottom edge (1–36 px)
  $name:ru-RU: Только для наведения — высота зоны от края (1–36)
- tone: light
  $name: Pill color
  $name:ru-RU: Цвет
  $options:
    - light: Light
    - dark: Dark
    - accent: Windows accent color
  $options:ru-RU:
    - light: Светлый
    - dark: Тёмный
    - accent: Акцентный цвет Windows
- delay: 50
  $name: Hover delay (0–1000 ms)
  $name:ru-RU: Задержка наведения в мс (0–1000)
- onlyPill: true
  $name: Hover only — reveal the taskbar only over the pill
  $name:ru-RU: Только для наведения — ограничить вызов мышью полоской
- guard: true
  $name: Hide the pill in full-screen apps and games
  $name:ru-RU: Скрывать полоску в полноэкранных приложениях и играх
  $description: Turn off to show the pill over full-screen windows. Does not affect maximized windows.
  $description:ru-RU: Выключите для показа поверх полноэкранного окна. На обычные развёрнутые окна не влияет.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <dwmapi.h>
#include <algorithm>
#include <atomic>
#include <mutex>
#include <unordered_map>
#include <vector>

// The tray and ViewCoordinator entry points follow the techniques used in
// m417z's taskbar-auto-hide-when-maximized and taskbar-auto-hide-custom-activation-area.
// Secondary tray identities are opaque keys, never dereferenced after a call.
namespace {
enum class Mode { Click, Hover, Native };
struct Screen {
    Mode mode;
    int width, gap, alpha;
    bool bottom=false;
};
struct Config {
    Screen main, second;
    int height, trigger, delay;
    bool only, guard;
    COLORREF color;
} cfg;
// Only the overlay thread publishes changes. Tray callbacks read a copy
// under the lock; never hold it during calls into Explorer or user32.
std::mutex settingsLock;
Config pending;
std::atomic<bool> settingsPending{false};
Config settingsSnapshot() {
    std::lock_guard lock(settingsLock);
    return cfg;
}
constexpr wchar_t kClass[] = L"Rival.TaskbarRevealPill";
UINT reveal;
HANDLE stopEvent, updateEvent, worker;
std::atomic<bool> active{false};
HMODULE taskbarModule;

const Screen& screenFrom(HWND bar,const Config& config) {
    wchar_t cls[48]{};
    GetClassName(bar,cls,ARRAYSIZE(cls));
    return !wcscmp(cls,L"Shell_TrayWnd") ? config.main : config.second;
}
Screen screenFor(HWND bar) {
    auto config=settingsSnapshot();
    return screenFrom(bar,config);
}
struct Zone { RECT hit, line; bool hidden; };
bool geometry(HWND bar, Zone& z) {
    const auto config=settingsSnapshot();
    const auto& screen=screenFrom(bar,config);
    RECT r;
    MONITORINFO mi{};
    mi.cbSize=sizeof(mi);
    if (!bar || !IsWindowVisible(bar) || !GetWindowRect(bar, &r) ||
        !GetMonitorInfo(MonitorFromWindow(bar, MONITOR_DEFAULTTONEAREST), &mi) ||
        screen.mode==Mode::Native) return false;
    auto& m = mi.rcMonitor;
    const int dpi = GetDpiForWindow(bar);
    auto px = [dpi](int x) { return MulDiv(x, dpi, 96); };
    if (!dpi || r.right-r.left < r.bottom-r.top || r.top < m.bottom - (r.bottom-r.top) - px(8)
        || r.top > m.bottom+px(3)) return false;
    z.hidden=r.top>=m.bottom-px(3);
    if (!z.hidden && screen.mode!=Mode::Click) return false;
    int w = std::min<int>(px(screen.width), m.right-m.left);
    int x = m.left + (m.right-m.left-w)/2;
    int y = (z.hidden || screen.bottom) ? m.bottom-px(screen.gap) : r.top-px(11);
    z.line = {x, y-px(config.height), x+w, y};
    z.hit = {x, std::min<LONG>(z.line.top, m.bottom-px(config.trigger)), x+w, m.bottom};
    return true;
}

bool covered(HWND bar) {
    if (!settingsSnapshot().guard) return false;
    HWND f = GetForegroundWindow();
    if (!f || f == bar || f == GetShellWindow() || IsIconic(f)) return false;
    wchar_t cls[64]{};
    GetClassName(f, cls, ARRAYSIZE(cls));
    if (!wcscmp(cls,L"WorkerW") || !wcscmp(cls,L"Progman") ||
        !wcscmp(cls,L"Shell_TrayWnd") || !wcscmp(cls,L"Shell_SecondaryTrayWnd")) return false;
    MONITORINFO mi{};
    mi.cbSize=sizeof(mi);
    RECT c;
    if (!GetMonitorInfo(MonitorFromWindow(bar, MONITOR_DEFAULTTONEAREST), &mi) ||
        !GetClientRect(f, &c)) return false;
    MapWindowPoints(f, nullptr, reinterpret_cast<POINT*>(&c), 2);
    auto& m = mi.rcMonitor;
    if (IsZoomed(f)) return false;
    return c.left <= m.left && c.top <= m.top && c.right >= m.right && c.bottom >= m.bottom;
}

constexpr wchar_t kReady[]=L"Rival.TaskbarRevealPill.Ready";
constexpr wchar_t kPinned[]=L"Rival.TaskbarRevealPill.Pinned";
constexpr WPARAM kBind=1, kToggle=2;
std::atomic<HWND> mainBar{nullptr};
std::mutex bindingLock;
std::unordered_map<void*,HWND> secondBars;
HWND secondBar(void* self) {
    std::lock_guard lock(bindingLock);
    auto it=secondBars.find(self);
    return it==secondBars.end() ? nullptr : it->second;
}
bool lockedOpen(HWND bar) {
    return active && bar && GetProp(bar,kPinned);
}
bool lockedClosed(HWND bar) {
    return active && bar && GetProp(bar,kReady) && screenFor(bar).mode==Mode::Click &&
           !GetProp(bar,kPinned);
}
bool blockEdge(HWND bar) {
    Zone z;
    return active && bar && GetProp(bar,kReady) &&
           (settingsSnapshot().only || screenFor(bar).mode==Mode::Click) &&
           geometry(bar,z) && z.hidden && !covered(bar);
}

using MainProc = LRESULT(WINAPI*)(void*, HWND, UINT, WPARAM, LPARAM, bool*);
using SecondProc = LRESULT(WINAPI*)(void*, HWND, UINT, WPARAM, LPARAM);
using Show = void(WINAPI*)(void*, int, int);
MainProc mainProc;
SecondProc secondProc;
Show showMain, showSecond;
void (WINAPI* hideMain)(void*);
void (WINAPI* hideSecond)(void*,bool);
void WINAPI onHideMain(void* self) {
    HWND bar=mainBar.load();
    if (lockedOpen(bar)) { KillTimer(bar,2); return; }
    hideMain(self);
}
void WINAPI onHideSecond(void* self,bool flag) {
    HWND bar=secondBar(self);
    if (lockedOpen(bar)) { KillTimer(bar,2); return; }
    hideSecond(self,flag);
}
void WINAPI onShowMain(void* self,int flags,int request) {
    if (!lockedClosed(mainBar.load())) showMain(self,flags,request);
}
void WINAPI onShowSecond(void* self,int flags,int request) {
    if (!lockedClosed(secondBar(self))) showSecond(self,flags,request);
}
void* hostTable;
std::atomic<HWND> bypass{nullptr};

// The transparent FluentGlass gap belongs to the tray HWND. Explorer's
// timer would otherwise wait for the mouse to move away after a click.
// Only during the explicit close dispatch on that tray thread, treat a
// point inside our pill as outside the tray. Never move the real cursor.
struct CloseRequest { RECT pill; LONG outsideY; };
thread_local const CloseRequest* closing=nullptr;
decltype(&GetCursorPos) realCursor;
BOOL WINAPI cursorForClose(POINT* pt) {
    BOOL ok=realCursor(pt);
    if (ok && closing && PtInRect(&closing->pill,*pt)) pt->y=closing->outsideY;
    return ok;
}

bool handle(void* self, HWND bar, UINT msg, WPARAM wp, bool primary) {
    if (msg==WM_NCDESTROY || (msg==reveal && wp==kBind)) {
        if (primary) mainBar.store(msg==WM_NCDESTROY ? nullptr : bar);
        else {
            std::lock_guard lock(bindingLock);
            if (msg==WM_NCDESTROY) secondBars.erase(self);
            else secondBars[self]=bar;
        }
        return msg==reveal;
    }
    if (!active) return false;
    if (msg == WM_WINDOWPOSCHANGED || msg == WM_DISPLAYCHANGE || msg == WM_SETTINGCHANGE)
        SetEvent(updateEvent);
    if (msg == WM_TIMER && wp == 3 && bypass != bar && blockEdge(bar)) {
        KillTimer(bar, 3);
        return true;
    }
    if (msg != reveal) return false;
    Zone z;
    POINT pt;
    if (!GetProp(bar,kReady) || !geometry(bar,z) || covered(bar)) return true;
    if (screenFor(bar).mode==Mode::Click) {
        if (wp!=kToggle) return true;
        if (!z.hidden) {
            RemoveProp(bar,kPinned);
            if (screenFor(bar).bottom) {
                RECT r{};
                GetWindowRect(bar,&r);
                CloseRequest request{z.line,r.top-MulDiv(32,GetDpiForWindow(bar),96)};
                auto prev=closing;
                closing=&request;
                SendMessage(bar,WM_TIMER,2,0);
                closing=prev;
                if (geometry(bar,z) && z.hidden) return true;
            }
            SetTimer(bar,2,1,nullptr);
            return true;
        }
        if (!SetProp(bar,kPinned,GetProp(bar,kReady))) return true;
        KillTimer(bar,2);
    } else if (wp || !GetCursorPos(&pt) || !PtInRect(&z.hit,pt)) return true;
    if (!primary) {
        showSecond(self,0,0);
        return true;
    }
    // Find the ITrayComponentHost subobject on the tray thread, bounded
    // by both the readable memory region and the first 64 pointer slots.
    MEMORY_BASIC_INFORMATION mem{};
    if (VirtualQuery(self,&mem,sizeof(mem)) && mem.State == MEM_COMMIT &&
        !(mem.Protect & (PAGE_GUARD|PAGE_NOACCESS))) {
        auto end = reinterpret_cast<ULONG_PTR>(mem.BaseAddress) + mem.RegionSize;
        auto slot = static_cast<void**>(self);
        for (int i=0; i<64 && reinterpret_cast<ULONG_PTR>(slot+1)<=end; ++i,++slot) {
            if (*slot == hostTable) {
                showMain(slot,0,0);
                return true;
            }
        }
    }
    RemoveProp(bar,kPinned);
    bypass = bar; // Don't lock out the native edge on an unfamiliar layout.
    return true;
}

LRESULT WINAPI onMain(void* self, HWND bar, UINT msg, WPARAM wp, LPARAM lp, bool* handled) {
    if (handle(self,bar,msg,wp,true)) {
        if (handled) *handled=true;
        return 0;
    }
    return mainProc(self,bar,msg,wp,lp,handled);
}
LRESULT WINAPI onSecond(void* self, HWND bar, UINT msg, WPARAM wp, LPARAM lp) {
    if (handle(self,bar,msg,wp,false)) return 0;
    return secondProc(self,bar,msg,wp,lp);
}

// Windows 11 also has an XAML pointer path independent of timer 3.
using PointerChange = void(WINAPI*)(void*,HWND,bool,int);
using Expansion = void(WINAPI*)(void*,HWND,int);
PointerChange pointerChange;
Expansion expand;
thread_local bool entering;
void WINAPI onPointer(void* self, HWND bar, bool over, int kind) {
    bool old=entering;
    entering=over;
    pointerChange(self,bar,over,kind);
    entering=old;
}
void WINAPI onExpand(void* self, HWND bar, int reason) {
    if ((reason==8 || (reason==7 && entering)) && bypass!=bar && blockEdge(bar)) return;
    expand(self,bar,reason);
}

void hookView(HMODULE view) {
    // Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewHooks[] = {
        {{L"public: void __cdecl winrt::Taskbar::implementation::ViewCoordinator::HandleIsPointerOverTaskbarFrameChanged(unsigned __int64,bool,enum winrt::WindowsUdk::UI::Shell::InputDeviceKind)"},&pointerChange,onPointer,true},
        {{L"public: void __cdecl winrt::Taskbar::implementation::ViewCoordinator::UpdateIsExpanded(unsigned __int64,enum TaskbarTipTest::TaskbarExpandCollapseReason)"},&expand,onExpand,true}
    };
    if (WindhawkUtils::HookSymbols(view,taskbarViewHooks,ARRAYSIZE(taskbarViewHooks))) Wh_ApplyHookOperations();
}

struct Pill {
    HWND bar, window;
    const Screen* screen;
    Zone zone{};
    ULONGLONG since=0;
    ULONGLONG retryAt=0;
    bool visible=false;
};
std::vector<Pill> pills; // only the overlay thread accesses this
LRESULT CALLBACK pillProc(HWND h,UINT msg,WPARAM wp,LPARAM lp) {
    if (msg==WM_SETCURSOR && LOWORD(lp)==HTCLIENT) {
        SetCursor(LoadCursor(nullptr,IDC_ARROW));
        return TRUE;
    }
    if (msg==WM_PAINT) {
        PAINTSTRUCT ps{};
        HDC dc=BeginPaint(h,&ps);
        SetDCBrushColor(dc,cfg.color);
        FillRect(dc,&ps.rcPaint,static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
        EndPaint(h,&ps);
        return 0;
    }
    if (msg==WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    if (msg==WM_LBUTTONDOWN) { SetCapture(h); return 0; }
    if (msg==WM_LBUTTONUP && GetCapture()==h) {
        ReleaseCapture();
        RECT r{};
        POINT pt{static_cast<short>(LOWORD(lp)),static_cast<short>(HIWORD(lp))};
        if (GetClientRect(h,&r) && PtInRect(&r,pt)) {
            HWND bar=reinterpret_cast<HWND>(GetWindowLongPtr(h,GWLP_USERDATA));
            if (bar && GetProp(bar,kReady)==h) PostMessage(bar,reveal,kToggle,0);
        }
        return 0;
    }
    return DefWindowProc(h,msg,wp,lp);
}
void releasePill(Pill& p) {
    RemoveProp(p.bar,kReady);
    if (RemoveProp(p.bar,kPinned)) PostMessage(p.bar,WM_TIMER,2,0);
    DestroyWindow(p.window);
}
BOOL CALLBACK collect(HWND bar, LPARAM data) {
    DWORD pid=0;
    GetWindowThreadProcessId(bar,&pid);
    if (pid!=GetCurrentProcessId()) return TRUE;
    wchar_t cls[48]{};
    GetClassName(bar,cls,ARRAYSIZE(cls));
    if (!wcscmp(cls,L"Shell_TrayWnd") || !wcscmp(cls,L"Shell_SecondaryTrayWnd"))
        reinterpret_cast<std::vector<HWND>*>(data)->push_back(bar);
    return TRUE;
}
void discover(HINSTANCE instance) {
    std::vector<HWND> bars;
    EnumWindows(collect,reinterpret_cast<LPARAM>(&bars));
    std::erase_if(pills,[&](Pill& p){
        if (std::find(bars.begin(),bars.end(),p.bar)!=bars.end()) return false;
        releasePill(p);
        return true;
    });
    for (auto bar : bars) {
        if (std::any_of(pills.begin(),pills.end(),[bar](auto& p){return p.bar==bar;})) continue;
        const auto& sc=screenFrom(bar,cfg);
        if (sc.mode==Mode::Native) continue;
        DWORD pass=sc.mode==Mode::Hover ? WS_EX_TRANSPARENT : 0;
        HWND h=CreateWindowEx(WS_EX_TOOLWINDOW|WS_EX_LAYERED|WS_EX_NOACTIVATE|
            pass|WS_EX_TOPMOST,kClass,L"",WS_POPUP,0,0,0,0,
            nullptr,nullptr,instance,nullptr);
        if (h) {
            SetWindowLongPtr(h,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(bar));
            PostMessage(bar,reveal,kBind,0);
            pills.push_back({bar,h,&sc});
        }
    }
}
void refresh(Pill& p, bool force, bool restyle) {
    Zone z;
    bool visible = bypass!=p.bar && geometry(p.bar,z) && !covered(p.bar);
    if (!visible) {
        if (p.visible) {
            RemoveProp(p.bar,kReady);
            ShowWindow(p.window,SW_HIDE);
        }
        p.visible=false;
        p.since=0;
        p.retryAt=0;
        return;
    }
    if (restyle || !p.visible || !EqualRect(&p.zone.line,&z.line) || p.zone.hidden!=z.hidden) {
        p.zone=z;
        auto& r=z.line;
        int w=r.right-r.left, h=r.bottom-r.top;
        HRGN shape=CreateRoundRectRgn(0,0,w+1,h+1,h,h);
        if (shape && !SetWindowRgn(p.window,shape,FALSE)) DeleteObject(shape);
        SetLayeredWindowAttributes(p.window,0,p.screen->alpha,LWA_ALPHA);
        p.visible=SetWindowPos(p.window,HWND_TOPMOST,r.left,r.top,w,h,
            SWP_NOACTIVATE|SWP_SHOWWINDOW)!=FALSE;
        InvalidateRect(p.window,nullptr,FALSE);
        if (p.visible) SetProp(p.bar,kReady,p.window);
        else RemoveProp(p.bar,kReady);
    } else if (force) {
        SetWindowPos(p.window,HWND_TOPMOST,0,0,0,0,SWP_NOACTIVATE|SWP_NOMOVE|SWP_NOSIZE);
    }
}
DWORD WINAPI run(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    WNDCLASS wc{};
    wc.hInstance=GetModuleHandle(nullptr);
    wc.lpfnWndProc=pillProc;
    wc.hCursor=LoadCursor(nullptr,IDC_ARROW);
    wc.lpszClassName=kClass;
    if (!RegisterClass(&wc)) return 1;
    HANDLE events[]={stopEvent,updateEvent};
    bool viewDone=false;
    ULONGLONG nextScan=0, nextRefresh=0;
    HWND lastForeground=nullptr;
    DWORD wait=0;
    for (;;) {
        DWORD result=MsgWaitForMultipleObjectsEx(2,events,wait,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
        if (result==WAIT_OBJECT_0 || result==WAIT_FAILED) break;
        MSG msg;
        while (PeekMessage(&msg,nullptr,0,0,PM_REMOVE)) DispatchMessage(&msg);
        ULONGLONG now=GetTickCount64();
        HWND foreground=GetForegroundWindow();
        bool force=lastForeground!=foreground;
        lastForeground=foreground;
        bool restyle=false;
        if (settingsPending.load()) {
            const auto old=cfg;
            {
                std::lock_guard lock(settingsLock);
                cfg=pending;
                settingsPending=false;
            }
            // A mode change alters hit testing. Recreate only that monitor's
            // overlay. Otherwise keep HWND, input queue and pin state intact.
            std::erase_if(pills,[&](Pill& p){
                if (screenFrom(p.bar,old).mode!=p.screen->mode) {
                    releasePill(p);
                    return true;
                }
                p.since=p.retryAt=0;
                return false;
            });
            restyle=true;
            nextScan=0;
        }
        if (now>=nextScan) {
            if (!viewDone && (cfg.only || cfg.main.mode==Mode::Click || cfg.second.mode==Mode::Click)) {
                if (auto view=GetModuleHandle(L"Taskbar.View.dll")) {
                    hookView(view);
                    viewDone=true;
                }
            }
            discover(wc.hInstance);
            nextScan=now+3000;
            force=true;
        }
        if (force || result==WAIT_OBJECT_0+1 || now>=nextRefresh) {
            for (auto& p:pills) refresh(p,force,restyle);
            nextRefresh=now+220;
            active=!pills.empty();
        }
        wait=220;
        POINT pt{};
        const bool anyHover=cfg.main.mode==Mode::Hover || cfg.second.mode==Mode::Hover;
        bool cursor=anyHover && GetCursorPos(&pt)!=FALSE;
        for (auto& p:pills) {
            if (!p.visible || p.screen->mode!=Mode::Hover) continue;
            wait=std::min<DWORD>(wait,40);
            if (!cursor || !PtInRect(&p.zone.hit,pt)) { p.since=0; continue; }
            if (now<p.retryAt) continue;
            if (!p.since) p.since=now;
            if (now-p.since>=static_cast<ULONGLONG>(cfg.delay)) {
                PostMessage(p.bar,reveal,0,0);
                p.retryAt=now+500;
                p.since=now;
            } else wait=std::min<DWORD>(wait,cfg.delay-(now-p.since));
        }
    }
    active=false;
    for (auto& p:pills) releasePill(p);
    pills.clear();
    UnregisterClass(kClass,wc.hInstance);
    return 0;
}
} // namespace

static Config readSettings() {
    Config cfg{};
    auto read=[](PCWSTR key,int lo,int hi){return std::clamp(Wh_GetIntSetting(key),lo,hi);};
    auto screen=[&](PCWSTR key,PCWSTR width,PCWSTR gap,PCWSTR transparency) {
        auto mode=Wh_GetStringSetting(key);
        auto value=!wcscmp(mode,L"hover") ? Mode::Hover :
                   !wcscmp(mode,L"native") ? Mode::Native : Mode::Click;
        Wh_FreeStringSetting(mode);
        return Screen{value,read(width,48,800),read(gap,0,16),
                      MulDiv(100-read(transparency,0,95),255,100)};
    };
    cfg.main=screen(L"mainMode",L"mainWidth",L"mainGap",L"mainTransparency");
    cfg.second=screen(L"secondMode",L"secondWidth",L"secondGap",L"secondTransparency");
    cfg.main.bottom=Wh_GetIntSetting(L"mainBottom")!=0;
    cfg.second.bottom=Wh_GetIntSetting(L"secondBottom")!=0;
    cfg.height=read(L"height",2,16);
    cfg.trigger=read(L"trigger",1,36);
    cfg.delay=read(L"delay",0,1000);
    cfg.only=Wh_GetIntSetting(L"onlyPill");
    cfg.guard=Wh_GetIntSetting(L"guard");
    auto tone=Wh_GetStringSetting(L"tone");
    cfg.color=RGB(247,249,255);
    DWORD color; BOOL opaque;
    if (!wcscmp(tone,L"dark")) cfg.color=RGB(27,30,38);
    if (!wcscmp(tone,L"accent") && SUCCEEDED(DwmGetColorizationColor(&color,&opaque)))
        cfg.color=RGB((color>>16)&255,(color>>8)&255,color&255);
    Wh_FreeStringSetting(tone);
    return cfg;
}

BOOL Wh_ModInit() {
    cfg=readSettings();
    reveal=RegisterWindowMessage(L"Rival.TaskbarRevealPill.Show.2");
    taskbarModule=LoadLibraryEx(L"taskbar.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!reveal || !taskbarModule) return FALSE;
    // taskbar.dll
    WindhawkUtils::SYMBOL_HOOK taskbarHooks[] = {
        {{L"const TrayUI::`vftable'{for `ITrayComponentHost'}"},&hostTable},
        {{L"public: virtual void __cdecl TrayUI::Unhide(enum TrayCommon::TrayUnhideFlags,enum TrayCommon::UnhideRequest)"},&showMain,onShowMain},
        {{L"private: void __cdecl CSecondaryTray::_Unhide(enum TrayCommon::TrayUnhideFlags,enum TrayCommon::UnhideRequest)"},&showSecond,onShowSecond},
        {{L"public: void __cdecl TrayUI::_Hide(void)"},&hideMain,onHideMain},
        {{L"private: void __cdecl CSecondaryTray::_AutoHide(bool)"},&hideSecond,onHideSecond},
        {{L"public: virtual __int64 __cdecl TrayUI::WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64,bool *)"},&mainProc,onMain},
        {{L"private: virtual __int64 __cdecl CSecondaryTray::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64)"},&secondProc,onSecond}
    };
    if (!WindhawkUtils::HookSymbols(taskbarModule,taskbarHooks,ARRAYSIZE(taskbarHooks))) {
        FreeLibrary(taskbarModule);
        return FALSE;
    }
    if (!WindhawkUtils::SetFunctionHook(GetCursorPos,cursorForClose,&realCursor)) {
        FreeLibrary(taskbarModule);
        return FALSE;
    }
    stopEvent=CreateEvent(nullptr,TRUE,FALSE,nullptr);
    updateEvent=CreateEvent(nullptr,FALSE,FALSE,nullptr);
    if (!stopEvent || !updateEvent) {
        if(stopEvent) CloseHandle(stopEvent);
        if(updateEvent) CloseHandle(updateEvent);
        FreeLibrary(taskbarModule);
        return FALSE;
    }
    return TRUE;
}
void Wh_ModAfterInit() {
    worker=CreateThread(nullptr,0,run,nullptr,0,nullptr);
}
void Wh_ModBeforeUninit() {
    SetEvent(stopEvent);
    if(worker) WaitForSingleObject(worker,INFINITE);
}
void Wh_ModUninit() {
    if(worker) CloseHandle(worker);
    CloseHandle(stopEvent);
    CloseHandle(updateEvent);
    FreeLibrary(taskbarModule);
}
BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    auto next=readSettings();
    {
        std::lock_guard lock(settingsLock);
        pending=next;
        settingsPending=true;
    }
    *bReload=FALSE;
    SetEvent(updateEvent);
    return TRUE;
}
