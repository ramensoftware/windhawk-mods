// ==WindhawkMod==
// @id              vdd-focus
// @name            VDD Focus
// @description     Keep primary monitor focus when clicking selected secondary windows. Triple-click or Caps Lock+click activates. F8 toggles.
// @version         0.9.4
// @author          kersonik
// @github          https://github.com/kersonik
// @include         explorer.exe
// @include         Discord.exe
// @include         Spotify.exe
// @include         brave.exe
// @include         ChatGPT.exe
// @include         steam.exe
// @include         steamwebhelper.exe
// @include         Taskmgr.exe
// @include         EpicGamesLauncher.exe
// @include         EpicWebHelper.exe
// @include         EADesktop.exe
// @include         UbisoftConnect.exe
// @include         upc.exe
// @include         PrismLauncher.exe
// @include         Modrinth App.exe
// @include         ModrinthApp.exe
// @include         chrome.exe
// @include         msedge.exe
// @include         firefox.exe
// @include         Copilot.exe
// @include         Code.exe
// @include         Obsidian.exe
// @include         Antigravity.exe
// @include         Arduino IDE.exe
// @include         obs64.exe
// @include         Medal.exe
// @include         HWiNFO64.exe
// @include         HWMonitor.exe
// @include         DiskInfo64.exe
// @include         DiskInfo32.exe
// @include         WizTree64.exe
// @include         WizTree.exe
// @include         voicemeeter.exe
// @include         voicemeeterpro.exe
// @include         voicemeeter8.exe
// @include         voicemeeter_x64.exe
// @include         voicemeeterpro_x64.exe
// @include         voicemeeter8x64.exe
// @include         Peace.exe
// @include         vlc.exe
// @include         notepad.exe
// @include         WindowsTerminal.exe
// @include         CalculatorApp.exe
// @include         WinRAR.exe
// @include         WinSCP.exe
// @include         blender.exe
// @include         gimp-3.0.exe
// @include         gimp-3.2.exe
// @include         RobloxStudioBeta.exe
// @include         PacketTracer.exe
// @include         OpenCode.exe
// @include         Twinkle Tray.exe
// @include         Telegram.exe
// @include         WhatsApp.exe
// @exclude         RobloxPlayerBeta.exe
// @compilerOptions -lcomctl32 -luser32 -lole32 -loleaut32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# VDD Focus
Windows 11. Keep the game on the primary display. Use the other display
for the listed desktop apps. Add more desktop apps by executable name
in Advanced > Custom process inclusion list. Explorer intercepts physical left clicks over marked secondary windows and
posts button messages directly. No keyboard interception. Dragging, double
clicks and controls requiring hardware input may fail. Hold Caps Lock to bypass.

Protection applies even between two windows on secondary displays.
F13 allows one normal left click within 5 seconds. F8 toggles protection. Caps Lock+click bypasses once.
Triple-click the same protected window or recognized taskbar button to activate it.
The first two clicks are routed normally; the third uses normal Windows input.
The timing and distance use Windows double-click settings. Disable TripleClick
in Settings to turn this off.
Discord requires an explicit bypass for text input while protected.
Recognized taskbar buttons raise an open secondary application
window without requesting activation. Taskbar buttons are cached asynchronously.
A cold cache or an unsupported button may still require a brief hover.
Unrecognized buttons, Alt+Tab and tray icons still activate normally.
Other apps retain text cursor and edit control detection.
If selecting page text steals focus, disable TextCursor in Settings.
Click the game to restore keyboard focus after typing.
A thread-local CBT hook vetoes activation of the clicked window for 350 ms.
Some apps can still take focus. Locked mouse capture is not changed.
Enable VerboseLogs (and Windhawk logging) for per-click diagnostics.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- TripleClick: true
  $name: Allow activation with a triple left click
- TextCursor: true
  $name: Allow activation under an I-beam cursor
- VerboseLogs: false
  $name: Detailed per-click and window diagnostics
- Hotkey: true
  $name: Reserve F8 for switching protection
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <uiautomationclient.h>
#include <windhawk_utils.h>

static constexpr wchar_t pauseName[] = L"Local\\VddFocusPaused_712DC9_v9";
static HANDLE paused, stopSignal, worker;
static bool textCursor, controller, verboseLogs;
#define Trace(...) do { if (verboseLogs) Wh_Log(__VA_ARGS__); } while (0)

static constexpr wchar_t tag[] = L"VddFocusTarget_712DC9_v9";
static HWND held;
static DWORD heldPid;
static bool hotkey, discord, tripleClickEnabled;
static INT_PTR app=1;
static bool IsDiscord(HWND root) {
    return GetPropW(root,tag)==(HANDLE)2;
}
static UINT raiseMessage;
static bool RaiseOnly(HWND root) {
    if (!raiseMessage || !PostMessageW(root,raiseMessage,0,0)) {
        Wh_Log(L"RAISE post failed %lu",GetLastError());
        return false;
    }
    return true;
}
static HWND Cover(HWND h) {
    RECT r{};
    if (!GetWindowRect(h,&r)) return nullptr;
    HWND above=h;
    for (int i=0;i<512;++i) {
        above=GetWindow(above,GW_HWNDPREV);
        if (!above) break;
        if (!IsWindowVisible(above) || IsIconic(above) || GetWindow(above,GW_OWNER) ||
            (GetWindowLongPtrW(above,GWL_EXSTYLE)&(WS_EX_TOOLWINDOW|WS_EX_TOPMOST|WS_EX_TRANSPARENT)))
            continue;
        RECT a{},overlap{};
        if (GetWindowRect(above,&a) && IntersectRect(&overlap,&r,&a) &&
            overlap.right-overlap.left>64 && overlap.bottom-overlap.top>64) return above;
    }
    return nullptr;
}
// A short-lived snapshot, not an instruction to activate unknown buttons.
struct Button {
    RECT rect;
    int app;
};
struct ButtonCache {
    HWND bar{};
    RECT bounds{};
    ULONGLONG time{};
    unsigned count{};
    Button buttons[128]{};
    int Lookup(HWND h, RECT boundsNow, POINT pt, ULONGLONG now) const {
        if (!bar || bar!=h || now<time || now-time>600 ||
            bounds.left!=boundsNow.left || bounds.top!=boundsNow.top ||
            bounds.right!=boundsNow.right || bounds.bottom!=boundsNow.bottom) return 0;
        int found=0;
        for (unsigned i=0;i<count;++i) {
            auto& b=buttons[i];
            if (pt.x<b.rect.left || pt.x>=b.rect.right ||
                pt.y<b.rect.top || pt.y>=b.rect.bottom) continue;
            if (!b.app || (found && found!=b.app)) return 0;
            found=b.app;
        }
        return found;
    }
};
static SRWLOCK cacheLock=SRWLOCK_INIT;
static ButtonCache cached{};
static HANDLE scanWake;
static ULONGLONG lastWake;
static bool barHeld;
static bool IsBar(HWND h) {
    wchar_t cls[64]{};
    return h && GetClassNameW(h,cls,64) &&
        (!_wcsicmp(cls,L"Shell_TrayWnd") || !_wcsicmp(cls,L"Shell_SecondaryTrayWnd"));
}
struct AppEntry { const wchar_t* key; int id; };
static constexpr AppEntry executables[] = {
    {L"Discord.exe", 2},
    {L"Spotify.exe", 3},
    {L"brave.exe", 4},
    {L"ChatGPT.exe", 5},
    {L"steam.exe", 6},
    {L"steamwebhelper.exe", 6},
    {L"Taskmgr.exe", 7},
    {L"EpicGamesLauncher.exe", 8},
    {L"EpicWebHelper.exe", 8},
    {L"EADesktop.exe", 9},
    {L"UbisoftConnect.exe", 10},
    {L"upc.exe", 10},
    {L"PrismLauncher.exe", 11},
    {L"Modrinth App.exe", 12},
    {L"ModrinthApp.exe", 12},
    {L"chrome.exe", 13},
    {L"msedge.exe", 14},
    {L"firefox.exe", 15},
    {L"Copilot.exe", 16},
    {L"Code.exe", 17},
    {L"Obsidian.exe", 18},
    {L"Antigravity.exe", 19},
    {L"Arduino IDE.exe", 20},
    {L"obs64.exe", 21},
    {L"Medal.exe", 22},
    {L"HWiNFO64.exe", 23},
    {L"HWMonitor.exe", 24},
    {L"DiskInfo64.exe", 25},
    {L"DiskInfo32.exe", 25},
    {L"WizTree64.exe", 26},
    {L"WizTree.exe", 26},
    {L"voicemeeter.exe", 27},
    {L"voicemeeterpro.exe", 27},
    {L"voicemeeter8.exe", 27},
    {L"voicemeeter_x64.exe", 27},
    {L"voicemeeterpro_x64.exe", 27},
    {L"voicemeeter8x64.exe", 27},
    {L"Peace.exe", 28},
    {L"vlc.exe", 29},
    {L"notepad.exe", 30},
    {L"WindowsTerminal.exe", 31},
    {L"CalculatorApp.exe", 32},
    {L"WinRAR.exe", 33},
    {L"WinSCP.exe", 34},
    {L"blender.exe", 35},
    {L"gimp-3.0.exe", 36},
    {L"gimp-3.2.exe", 36},
    {L"RobloxStudioBeta.exe", 37},
    {L"PacketTracer.exe", 38},
    {L"OpenCode.exe", 39},
    {L"Twinkle Tray.exe", 40},
    {L"Telegram.exe", 41},
    {L"WhatsApp.exe", 42},
};
static constexpr AppEntry aliases[] = {
    {L"Discord", 2},
    {L"Spotify", 3},
    {L"Brave", 4},
    {L"ChatGPT", 5},
    {L"Steam", 6},
    {L"Steam Client", 6},
    {L"Task Manager", 7},
    {L"Správce úloh", 7},
    {L"Taskmgr", 7},
    {L"Epic Games Launcher", 8},
    {L"EpicGamesLauncher", 8},
    {L"Epic Games", 8},
    {L"EpicGames", 8},
    {L"EA app", 9},
    {L"EADesktop", 9},
    {L"Ubisoft Connect", 10},
    {L"UbisoftConnect", 10},
    {L"Uplay", 10},
    {L"Prism Launcher", 11},
    {L"PrismLauncher", 11},
    {L"Modrinth", 12},
    {L"Google Chrome", 13},
    {L"Chrome", 13},
    {L"Microsoft Edge", 14},
    {L"MSEdge", 14},
    {L"Firefox", 15},
    {L"Copilot", 16},
    {L"Visual Studio Code", 17},
    {L"VSCode", 17},
    {L"Microsoft Visual Studio Code", 17},
    {L"Obsidian", 18},
    {L"Antigravity", 19},
    {L"Arduino IDE", 20},
    {L"ArduinoIDE", 20},
    {L"OBS Studio", 21},
    {L"obs64", 21},
    {L"OBS Project", 21},
    {L"OBSProject", 21},
    {L"Medal", 22},
    {L"HWiNFO", 23},
    {L"HWMonitor", 24},
    {L"CrystalDiskInfo", 25},
    {L"DiskInfo64", 25},
    {L"WizTree", 26},
    {L"Voicemeeter", 27},
    {L"Peace", 28},
    {L"VLC", 29},
    {L"Notepad", 30},
    {L"Poznámkový blok", 30},
    {L"Windows Terminal", 31},
    {L"WindowsTerminal", 31},
    {L"Terminál", 31},
    {L"Calculator", 32},
    {L"Kalkulačka", 32},
    {L"WindowsCalculator", 32},
    {L"WinRAR", 33},
    {L"WinSCP", 34},
    {L"Blender", 35},
    {L"GIMP", 36},
    {L"GNU Image Manipulation Program", 36},
    {L"Roblox Studio", 37},
    {L"RobloxStudio", 37},
    {L"Cisco Packet Tracer", 38},
    {L"PacketTracer", 38},
    {L"OpenCode", 39},
    {L"Twinkle Tray", 40},
    {L"TwinkleTray", 40},
    {L"Telegram", 41},
    {L"WhatsApp", 42},
};
static int ProcessIdForApp(const wchar_t* exe) {
    for (auto& row : executables)
        if (!_wcsicmp(exe,row.key)) return row.id;
    return 1;
}
static bool Letter(wchar_t c) {
    return (c>=L'a' && c<=L'z') || (c>=L'A' && c<=L'Z');
}
static int AppId(const wchar_t* text, bool label=false) {
    if (!text || !*text) return 0;
    for (auto& row : aliases) {
        size_t n=wcslen(row.key);
        for (auto p=text; *p; ++p) {
            if (p!=text && (label || (Letter(p[-1]) && row.id>4))) {
                if (label) break;
                continue;
            }
            if (!_wcsnicmp(p,row.key,n) && !Letter(p[n])) return row.id;
        }
    }
    if (label) {
        for (auto& row : aliases) {
            size_t len=wcslen(text), n=wcslen(row.key);
            if (len>n+3 && !_wcsicmp(text+len-n,row.key) &&
                !wcsncmp(text+len-n-3,L" - ",3)) return row.id;
        }
    }
    return 0;
}
// UIA calls run outside the low-level mouse callback.
static bool ReadButton(IUIAutomationElement* e, bool fromCache, Button* b) {
    BSTR id=nullptr,name=nullptr;
    if (fromCache) {
        e->get_CachedAutomationId(&id);
        e->get_CachedName(&name);
    } else {
        e->get_CurrentAutomationId(&id);
        e->get_CurrentName(&name);
    }
    b->app=AppId(id);
    if (!b->app) b->app=AppId(name,true);
    SysFreeString(id);
    SysFreeString(name);
    HRESULT hr=fromCache ? e->get_CachedBoundingRectangle(&b->rect) :
                            e->get_CurrentBoundingRectangle(&b->rect);
    return SUCCEEDED(hr) && b->rect.right>b->rect.left && b->rect.bottom>b->rect.top;
}
static void Snapshot(IUIAutomation* ui, IUIAutomationCondition* condition,
                     IUIAutomationCacheRequest* request, ButtonCache* result) {
    IUIAutomationElement* root=nullptr;
    IUIAutomationElementArray* list=nullptr;
    if (condition && request && SUCCEEDED(ui->ElementFromHandle(result->bar,&root)) && root &&
        SUCCEEDED(root->FindAllBuildCache(TreeScope_Descendants,condition,request,&list)) && list) {
        int length=0;
        if (SUCCEEDED(list->get_Length(&length))) {
            for (int i=0;i<length && result->count<128;++i) {
                IUIAutomationElement* e=nullptr;
                if (SUCCEEDED(list->GetElement(i,&e)) && e) {
                    Button b{};
                    if (ReadButton(e,true,&b)) result->buttons[result->count++]=b;
                    e->Release();
                }
            }
        }
    }
    if (list) list->Release();
    if (root) root->Release();
}
static bool HoverButton(IUIAutomation* ui,IUIAutomationTreeWalker* walker,POINT p,Button* b) {
    IUIAutomationElement* e=nullptr;
    ui->ElementFromPoint(p,&e);
    bool found=false;
    for (int i=0;e && i<10;++i) {
        BSTR cls=nullptr;
        e->get_CurrentClassName(&cls);
        bool button=cls && wcsstr(cls,L"TaskListButton");
        SysFreeString(cls);
        if (button) { found=ReadButton(e,false,b) && PtInRect(&b->rect,p); break; }
        IUIAutomationElement* parent=nullptr;
        walker->GetParentElement(e,&parent);
        e->Release();
        e=parent;
    }
    if (e) e->Release();
    return found;
}
static DWORD WINAPI Scan(void*) {
    if (FAILED(CoInitializeEx(nullptr,COINIT_MULTITHREADED))) return 0;
    auto dpi=SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    IUIAutomation* ui=nullptr;
    IUIAutomationTreeWalker* walker=nullptr;
    IUIAutomationCondition* condition=nullptr;
    IUIAutomationCacheRequest* request=nullptr;
    if (SUCCEEDED(CoCreateInstance(__uuidof(CUIAutomation),nullptr,CLSCTX_INPROC_SERVER,
             __uuidof(IUIAutomation),(void**)&ui)) && ui) {
        ui->get_RawViewWalker(&walker);
        VARIANT cls{};
        cls.vt=VT_BSTR;
        cls.bstrVal=SysAllocString(L"Taskbar.TaskListButtonAutomationPeer");
        if (cls.bstrVal) ui->CreatePropertyCondition(UIA_ClassNamePropertyId,cls,&condition);
        VariantClear(&cls);
        if (SUCCEEDED(ui->CreateCacheRequest(&request)) && request) {
            if (FAILED(request->AddProperty(UIA_AutomationIdPropertyId)) ||
                FAILED(request->AddProperty(UIA_NamePropertyId)) ||
                FAILED(request->AddProperty(UIA_BoundingRectanglePropertyId))) {
                request->Release(); request=nullptr;
            }
        }
    }
    if (!walker) Wh_Log(L"Taskbar UIA unavailable");
    HANDLE events[]={stopSignal,scanWake};
    DWORD delay=0;
    ButtonCache previous{};
    POINT lastPoint{};
    while (walker) {
        DWORD wait=WaitForMultipleObjects(scanWake ? 2 : 1,events,FALSE,delay);
        if (wait==WAIT_OBJECT_0 || wait==WAIT_FAILED) break;
        delay=250;
        POINT p{};
        if (!GetCursorPos(&p)) continue;
        HWND bar=GetAncestor(WindowFromPoint(p),GA_ROOT);
        if (!IsBar(bar)) {
            if (previous.bar) {
                AcquireSRWLockExclusive(&cacheLock);
                cached={};
                ReleaseSRWLockExclusive(&cacheLock);
                previous={};
            }
            continue;
        }
        RECT bounds{};
        if (!GetWindowRect(bar,&bounds)) continue;
        auto now=GetTickCount64();
        bool sameBar=previous.bar==bar && EqualRect(&previous.bounds,&bounds);
        if (sameBar && now-previous.time<250 &&
            (previous.Lookup(bar,bounds,p,now) || (p.x==lastPoint.x && p.y==lastPoint.y))) continue;
        ButtonCache next{};
        next.bar=bar;
        next.bounds=bounds;
        next.time=now; // age from the start of the query, not its completion
        // Publish the hovered button first; collecting a full snapshot can take longer.
        Button hovered{};
        if (HoverButton(ui,walker,p,&hovered)) next.buttons[next.count++]=hovered;
        AcquireSRWLockExclusive(&cacheLock);
        cached=next;
        ReleaseSRWLockExclusive(&cacheLock);
        if (WaitForSingleObject(stopSignal,0)==WAIT_OBJECT_0) break;
        Snapshot(ui,condition,request,&next);
        // If UIA couldn't identify the actual hit, don't trust a snapshot at that point.
        if (!next.count || !next.Lookup(bar,bounds,p,GetTickCount64()) || !hovered.app) {
            for (unsigned i=0;i<next.count;++i)
                if (PtInRect(&next.buttons[i].rect,p)) next.buttons[i].app=0;
        }
        AcquireSRWLockExclusive(&cacheLock);
        cached=next;
        ReleaseSRWLockExclusive(&cacheLock);
        Trace(L"BAR scan count=%u hoverApp=%d elapsed=%llu ms",next.count,hovered.app,GetTickCount64()-now);
        previous=next;
        lastPoint=p;
    }
    if (request) request->Release();
    if (condition) condition->Release();
    if (walker) walker->Release();
    if (ui) ui->Release();
    if (dpi) SetThreadDpiAwarenessContext(dpi);
    CoUninitialize();
    return 0;
}
struct Match { int app; HWND target; };
static BOOL CALLBACK FindApp(HWND h, LPARAM data) {
    auto m=reinterpret_cast<Match*>(data);
    if ((INT_PTR)GetPropW(h,tag)!=m->app || !IsWindowVisible(h) ||
        GetWindow(h,GW_OWNER) || (GetWindowLongPtrW(h,GWL_EXSTYLE)&WS_EX_TOOLWINDOW))
        return TRUE;
    MONITORINFO mi{};
    mi.cbSize=sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromWindow(h,MONITOR_DEFAULTTONULL),&mi) ||
        (mi.dwFlags & MONITORINFOF_PRIMARY)) return TRUE;
    m->target=h;
    return FALSE;
}
static HWND BarTarget(HWND bar, POINT pt, bool diagnostic=false) {
    RECT bounds{};
    if (!GetWindowRect(bar,&bounds)) return nullptr;
    AcquireSRWLockShared(&cacheLock);
    int id=cached.Lookup(bar,bounds,pt,GetTickCount64());
    ReleaseSRWLockShared(&cacheLock);
    if (!id) {
        if (diagnostic) Trace(L"BAR pass: missing, ambiguous or expired button cache");
        return nullptr;
    }
    Match m{id,nullptr};
    EnumWindows(FindApp,reinterpret_cast<LPARAM>(&m));
    if (!m.target && diagnostic) Trace(L"BAR pass: app=%d has no eligible secondary window",id);
    return m.target;
}
static bool BarClick(HWND bar,POINT pt,HWND fg,HWND* routedWindow) {
    HWND target=BarTarget(bar,pt,true);
    if (!target) return false;
    if (fg==target || !RaiseOnly(target)) return false;
    barHeld=true;
    *routedWindow=target;
    Trace(L"BAR queued window=%p fg=%p",target,fg);
    return true;
}
static bool PostButton(HWND h, POINT pt, bool down) {
    if (!ScreenToClient(h,&pt)) return false;
    WPARAM keys = down ? MK_LBUTTON : 0;
    if (GetAsyncKeyState(VK_CONTROL)&0x8000) keys |= MK_CONTROL;
    return PostMessageW(h,down ? WM_LBUTTONDOWN : WM_LBUTTONUP,keys,
                        MAKELPARAM(pt.x,pt.y)) != FALSE;
}
static bool ReleaseHeld(POINT pt) {
    HWND h = held;
    held = nullptr;
    DWORD pid = 0;
    return h && GetWindowThreadProcessId(h,&pid) && pid == heldPid &&
           PostButton(h,pt,false);
}
static constexpr wchar_t clickName[]=L"Local\\VddOneClick_712DC9";
static HANDLE clickEvent;
static ULONGLONG armedUntil;
static UINT_PTR resetTimer;
static bool CapsHeld() {
    HANDLE bypass=OpenEventW(SYNCHRONIZE,FALSE,clickName);
    if (bypass) {
        bool active=WaitForSingleObject(bypass,0)==WAIT_OBJECT_0;
        CloseHandle(bypass);
        if (active) return true;
    }
    if (GetAsyncKeyState(VK_CAPITAL)&0x8000) return true;
    HANDLE event=OpenEventW(SYNCHRONIZE,FALSE,L"Local\\VddPhysicalCaps_712DC9");
    if (!event) return false;
    bool down=WaitForSingleObject(event,0)==WAIT_OBJECT_0;
    CloseHandle(event);
    return down;
}
// Track complete, successfully routed physical clicks only.
struct ClickTarget {
    HWND window{};
    HWND surface{};
    DWORD pid{};
    bool Same(const ClickTarget& other) const {
        return window && window==other.window && surface==other.surface &&
               pid==other.pid;
    }
};
struct TripleClickSequence {
    ClickTarget target{};
    POINT anchor{}, downPoint{};
    ULONGLONG downTime{};
    unsigned completed{};
    bool pending{};

    void Clear() { *this={}; }
    static bool Near(POINT a, POINT b, int rx, int ry) {
        long long dx=(long long)a.x-b.x, dy=(long long)a.y-b.y;
        return dx>=-rx && dx<=rx && dy>=-ry && dy<=ry;
    }
    bool Continues(ClickTarget next, POINT pt, ULONGLONG now,
                   DWORD gap, int rx, int ry) const {
        return completed && !pending && target.Same(next) &&
               now>=downTime && now-downTime<=gap && Near(anchor,pt,rx,ry);
    }
    bool Third(ClickTarget next, POINT pt, ULONGLONG now,
               DWORD gap, int rx, int ry) const {
        return completed==2 && Continues(next,pt,now,gap,rx,ry);
    }
    void RoutedDown(ClickTarget next, POINT pt, ULONGLONG now,
                    DWORD gap, int rx, int ry) {
        if (!next.window || !next.pid) { Clear(); return; }
        if (completed>=2 || !Continues(next,pt,now,gap,rx,ry)) {
            Clear();
            target=next;
            anchor=pt;
        }
        pending=true;
        downPoint=pt;
        downTime=now;
    }
    void Move(POINT pt, int rx, int ry) {
        if ((pending && !Near(downPoint,pt,rx,ry)) ||
            (completed && !Near(anchor,pt,rx,ry))) Clear();
    }
    void Released(POINT pt, ULONGLONG now, DWORD gap, int rx, int ry) {
        if (!pending) return;
        if (now<downTime || now-downTime>gap || !Near(downPoint,pt,rx,ry) ||
            !Near(anchor,pt,rx,ry)) { Clear(); return; }
        pending=false;
        ++completed;
    }
};
static TripleClickSequence tripleClick;
static int ClickRadius(int metric) {
    int radius=GetSystemMetrics(metric)/2;
    return radius>0 ? radius : 1;
}
static ClickTarget ClickTargetAt(POINT pt) {
    HWND root=GetAncestor(WindowFromPoint(pt),GA_ROOT);
    if (!root) return {};
    HWND target=nullptr;
    if (IsBar(root)) {
        target=BarTarget(root,pt);
    } else {
        MONITORINFO mi{};
        mi.cbSize=sizeof(mi);
        if (!GetMonitorInfoW(MonitorFromPoint(pt,MONITOR_DEFAULTTONULL),&mi) ||
            (mi.dwFlags & MONITORINFOF_PRIMARY) || !GetPropW(root,tag)) return {};
        target=root;
    }
    if (!target || target==GetForegroundWindow()) return {};
    DWORD pid=0;
    GetWindowThreadProcessId(target,&pid);
    return pid ? ClickTarget{target,root,pid} : ClickTarget{};
}
// Shared with the existing F13 one-click bypass.
static bool AllowOneClick() {
    if (!clickEvent) return false;
    resetTimer=SetTimer(nullptr,0,500,nullptr);
    if (!resetTimer) return false;
    if (SetEvent(clickEvent)) return true;
    KillTimer(nullptr,resetTimer);
    resetTimer=0;
    return false;
}
static bool Route(POINT pt,HWND* routedWindow) {
    if (CapsHeld() ||
        WaitForSingleObject(paused,0)!=WAIT_TIMEOUT) return false;
    HWND bar=GetAncestor(WindowFromPoint(pt),GA_ROOT);
    if (IsBar(bar)) return BarClick(bar,pt,GetForegroundWindow(),routedWindow);
    MONITORINFO mi{};
    mi.cbSize=sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromPoint(pt,MONITOR_DEFAULTTONULL),&mi) ||
        (mi.dwFlags & MONITORINFOF_PRIMARY)) return false;
    HWND h=WindowFromPoint(pt);
    HWND root=GetAncestor(h,GA_ROOT);
    HWND fg=GetForegroundWindow();
    if (!root || fg==root || !GetPropW(root,tag) || !IsWindowEnabled(h)) return false;
    DWORD pid=0, rootPid=0;
    GetWindowThreadProcessId(h,&pid);
    GetWindowThreadProcessId(root,&rootPid);
    if (!pid) return false;
    // Some desktop apps host a child window in a separate web process.
    if (pid!=rootPid && GetAncestor(h,GA_ROOT)!=root) return false;
    RECT rc;
    POINT local=pt;
    if (!ScreenToClient(h,&local) || !GetClientRect(h,&rc) || !PtInRect(&rc,local))
        return false;
    if (!IsDiscord(root)) {
    wchar_t cls[128]{};
    GetClassNameW(h,cls,128);
    if (!_wcsicmp(cls,L"Edit") || !_wcsnicmp(cls,L"RichEdit",8)) return false;
    CURSORINFO ci{};
    ci.cbSize=sizeof(ci);
    if (textCursor && GetCursorInfo(&ci) &&
        ci.hCursor==LoadCursorW(nullptr,MAKEINTRESOURCEW(32513))) return false;
    }
    if (!PostButton(h,pt,true)) {
        Wh_Log(L"POST failed %lu",GetLastError());
        return false;
    }
    if (!GetWindow(root,GW_OWNER)) RaiseOnly(root);
    held=h;
    heldPid=pid;
    *routedWindow=root;
    Trace(L"ROUTE down fg=%p root=%p hit=%p",fg,root,h);
    return true;
}
static LRESULT CALLBACK Mouse(int code,WPARAM w,LPARAM l) {
    if (code!=HC_ACTION || (w!=WM_LBUTTONDOWN && w!=WM_LBUTTONUP &&
        w!=WM_MOUSEMOVE && w!=WM_RBUTTONDOWN && w!=WM_MBUTTONDOWN &&
        w!=WM_XBUTTONDOWN && w!=WM_MOUSEWHEEL && w!=WM_MOUSEHWHEEL))
        return CallNextHookEx(nullptr,code,w,l);

    auto m=reinterpret_cast<MSLLHOOKSTRUCT*>(l);
    if (m->flags & LLMHF_INJECTED)
        return CallNextHookEx(nullptr,code,w,l);
    if (w==WM_MOUSEMOVE) {
        auto tick=GetTickCount64();
        if (scanWake && tick-lastWake>=40) { lastWake=tick; SetEvent(scanWake); }
        if (tripleClick.pending || tripleClick.completed)
            tripleClick.Move(m->pt,ClickRadius(SM_CXDOUBLECLK),ClickRadius(SM_CYDOUBLECLK));
        return CallNextHookEx(nullptr,code,w,l);
    }
    if (w!=WM_LBUTTONDOWN && w!=WM_LBUTTONUP) {
        tripleClick.Clear();
        return CallNextHookEx(nullptr,code,w,l);
    }

    auto now=GetTickCount64();
    DWORD gap=GetDoubleClickTime();
    int rx=ClickRadius(SM_CXDOUBLECLK), ry=ClickRadius(SM_CYDOUBLECLK);
    if (w==WM_LBUTTONDOWN) {
        if (clickEvent) {
            if (resetTimer) { KillTimer(nullptr,resetTimer); resetTimer=0; }
            ResetEvent(clickEvent);
            bool take=now<armedUntil;
            armedUntil=0;
            if (take) {
                tripleClick.Clear();
                if (AllowOneClick()) return CallNextHookEx(nullptr,code,w,l);
            }
        }
        ClickTarget target{};
        if (tripleClickEnabled && clickEvent && !CapsHeld() &&
            WaitForSingleObject(paused,0)==WAIT_TIMEOUT)
            target=ClickTargetAt(m->pt);
        if (tripleClick.Third(target,m->pt,now,gap,rx,ry)) {
            tripleClick.Clear();
            if (AllowOneClick()) {
                Wh_Log(L"TRIPLE next click activates hwnd=%p",target.window);
                return CallNextHookEx(nullptr,code,w,l);
            }
        }
        HWND routedWindow=nullptr;
        if (Route(m->pt,&routedWindow)) {
            if (routedWindow && routedWindow==target.window)
                tripleClick.RoutedDown(target,m->pt,now,gap,rx,ry);
            else tripleClick.Clear();
            return 1;
        }
        tripleClick.Clear();
    } else {
        if (barHeld) {
            barHeld=false;
            tripleClick.Released(m->pt,now,gap,rx,ry);
            Trace(L"BAR up fg=%p",GetForegroundWindow());
            return 1;
        }
        if (held) {
            if (ReleaseHeld(m->pt)) tripleClick.Released(m->pt,now,gap,rx,ry);
            else tripleClick.Clear();
            Trace(L"ROUTE up fg=%p",GetForegroundWindow());
            return 1;
        }
        tripleClick.Clear();
    }
    return CallNextHookEx(nullptr,code,w,l);
}
static DWORD WINAPI Control(void*) {
    HANDLE singleton=CreateMutexW(nullptr,FALSE,L"Local\\VddFocusMouse_712DC9_v9");
    if (!singleton) return 0;
    DWORD lock=WaitForSingleObject(singleton,0);
    if (lock!=WAIT_OBJECT_0 && lock!=WAIT_ABANDONED) { CloseHandle(singleton); return 0; }
    auto dpi=SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HHOOK mouse=SetWindowsHookExW(WH_MOUSE_LL,Mouse,GetModuleHandleW(nullptr),0);
    if (mouse) Wh_Log(L"ROUTE ready");
    else Wh_Log(L"ROUTE failed %lu",GetLastError());
    if (hotkey && !RegisterHotKey(nullptr, 1, MOD_NOREPEAT, VK_F8)) {
        Wh_Log(L"F8 registration failed: %lu", GetLastError());
    }
    clickEvent=CreateEventW(nullptr,TRUE,FALSE,clickName);
    bool f13=mouse && clickEvent && RegisterHotKey(nullptr,13,MOD_NOREPEAT,VK_F13);
    if (!f13) Wh_Log(L"F13 unavailable");
    scanWake=CreateEventW(nullptr,FALSE,FALSE,nullptr);
    HANDLE scanner=CreateThread(nullptr,0,Scan,nullptr,0,nullptr);
    if (!scanner) Wh_Log(L"Taskbar scanner failed %lu",GetLastError());
    while (MsgWaitForMultipleObjects(1, &stopSignal, FALSE, INFINITE,
                                     QS_ALLINPUT) == WAIT_OBJECT_0 + 1) {
        MSG m;
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            if (m.message==WM_TIMER && resetTimer && m.wParam==resetTimer) {
                KillTimer(nullptr,resetTimer);
                resetTimer=0;
                ResetEvent(clickEvent);
            } else if (m.message==WM_HOTKEY && m.wParam==13 && f13) {
                tripleClick.Clear();
                armedUntil=GetTickCount64()+5000;
                Wh_Log(L"F13 next click");
            } else if (m.message == WM_HOTKEY && m.wParam == 1) {
                tripleClick.Clear();
                armedUntil=0;
                bool resume = WaitForSingleObject(paused, 0) == WAIT_OBJECT_0;
                if (resume) ResetEvent(paused);
                else SetEvent(paused);
                Wh_Log(L"Protection %s",resume ? L"ON" : L"OFF");
                Beep(resume ? 1050 : 470, 75);
            } else {
                DispatchMessageW(&m);
            }
        }
    }
    if (mouse) UnhookWindowsHookEx(mouse);
    if (f13) UnregisterHotKey(nullptr,13);
    if (resetTimer) KillTimer(nullptr,resetTimer);
    if (clickEvent) { ResetEvent(clickEvent); CloseHandle(clickEvent); }
    POINT p{};
    GetCursorPos(&p);
    ReleaseHeld(p);
    if (scanner) { WaitForSingleObject(scanner,INFINITE); CloseHandle(scanner); }
    if (scanWake) { CloseHandle(scanWake); scanWake=nullptr; }
    if (hotkey) UnregisterHotKey(nullptr, 1);
    if (dpi) SetThreadDpiAwarenessContext(dpi);
    ReleaseMutex(singleton);
    CloseHandle(singleton);
    return 0;
}

static thread_local HWND protectedRoot;
static thread_local ULONGLONG untilTick;

static const wchar_t* PassReason(HWND root, LPARAM info) {
    if (HIWORD(info) != WM_LBUTTONDOWN && HIWORD(info) != WM_LBUTTONDBLCLK)
        return L"other mouse button";
    if (LOWORD(info) != HTCLIENT) return L"non-client area";
    if (CapsHeld()) return L"explicit one-click / Caps Lock bypass";
    if (WaitForSingleObject(paused,0) != WAIT_TIMEOUT) return L"paused";
    if (!root) return L"missing target root";
    // Decide by destination alone. The foreground can be transiently NULL.
    HMONITOR dst = MonitorFromWindow(root,MONITOR_DEFAULTTONULL);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!dst || !GetMonitorInfoW(dst,&mi)) return L"target monitor unavailable";
    if (mi.dwFlags & MONITORINFOF_PRIMARY) return L"target on primary";
    if (discord) return nullptr;
    POINT pt;
    if (GetCursorPos(&pt)) {
        wchar_t cls[128]{};
        GetClassNameW(WindowFromPoint(pt),cls,128);
        if (!_wcsicmp(cls,L"Edit") || !_wcsnicmp(cls,L"RichEdit",8))
            return L"edit control";
    }
    CURSORINFO ci{};
    ci.cbSize = sizeof(ci);
    if (textCursor && GetCursorInfo(&ci) &&
        ci.hCursor == LoadCursorW(nullptr,MAKEINTRESOURCEW(32513))) return L"I-beam";
    return nullptr;
}

static bool Block(HWND h) {
    return h && protectedRoot && GetTickCount64() < untilTick &&
           GetAncestor(h, GA_ROOT) == protectedRoot &&
           !CapsHeld() &&
           WaitForSingleObject(paused,0) == WAIT_TIMEOUT;
}
// One local CBT hook per participating UI thread. No system-wide hook.
static SRWLOCK guardLock = SRWLOCK_INIT;
static HHOOK guards[64]{};
static bool closing;
static thread_local bool guarded;

static LRESULT CALLBACK BeforeActivation(int code, WPARAM w, LPARAM l) {
    if ((code == HCBT_ACTIVATE || code == HCBT_SETFOCUS) && protectedRoot &&
        GetTickCount64() < untilTick) {
        HWND h = reinterpret_cast<HWND>(w);
        if (Block(h)) {
            Trace(L"CBT VETO %s hwnd=%p", code == HCBT_ACTIVATE ?
                   L"ACTIVATE" : L"SETFOCUS", h);
            return 1;
        }
    }
    return CallNextHookEx(nullptr,code,w,l);
}

static void EnsureGuard() {
    if (guarded) return;
    DWORD error = ERROR_NOT_ENOUGH_MEMORY;
    AcquireSRWLockExclusive(&guardLock);
    if (!closing) {
        for (auto& hook : guards) {
            if (hook) continue;
            hook = SetWindowsHookExW(WH_CBT,BeforeActivation,nullptr,GetCurrentThreadId());
            if (!hook) error = GetLastError();
            guarded = hook != nullptr;
            break;
        }
    }
    ReleaseSRWLockExclusive(&guardLock);
    if (guarded) Trace(L"CBT ready thread=%lu", GetCurrentThreadId());
    else Wh_Log(L"CBT failed error=%lu",error);
}

static void StopGuards() {
    AcquireSRWLockExclusive(&guardLock);
    closing = true;
    ReleaseSRWLockExclusive(&guardLock);
    for (auto hook : guards) if (hook) UnhookWindowsHookEx(hook);
}

static decltype(&SetFocus) focusFn;
static decltype(&SetActiveWindow) activeFn;
static decltype(&SetForegroundWindow) frontFn;
static HWND WINAPI FocusHook(HWND h) {
    if (!Block(h)) return focusFn(h);
    Trace(L"Blocked SetFocus");
    return nullptr;
}
static HWND WINAPI ActiveHook(HWND h) {
    if (!Block(h)) return activeFn(h);
    Trace(L"Blocked SetActiveWindow");
    return nullptr;
}
static BOOL WINAPI FrontHook(HWND h) {
    if (!Block(h)) return frontFn(h);
    Trace(L"Blocked SetForegroundWindow");
    return FALSE;
}
static void ShowInPlace(HWND h) {
    MONITORINFO mi{};
    mi.cbSize=sizeof(mi);
    if (!IsWindowVisible(h) || GetWindow(h,GW_OWNER) ||
        !GetMonitorInfoW(MonitorFromWindow(h,MONITOR_DEFAULTTONULL),&mi) ||
        (mi.dwFlags & MONITORINFOF_PRIMARY)) return;
    HWND fg=GetForegroundWindow();
    if (fg==h) return;
    EnsureGuard();
    protectedRoot=h;
    untilTick=GetTickCount64()+350;
    bool wasMin=IsIconic(h);
    if (wasMin) ShowWindow(h,SW_SHOWNOACTIVATE);
    constexpr UINT flags=SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOOWNERZORDER|SWP_SHOWWINDOW;
    bool pinned=(GetWindowLongPtrW(h,GWL_EXSTYLE)&WS_EX_TOPMOST)!=0;
    HWND insert=pinned ? HWND_TOPMOST : HWND_TOP;
    if (!pinned && fg && !(GetWindowLongPtrW(fg,GWL_EXSTYLE)&WS_EX_TOPMOST) &&
        MonitorFromWindow(fg,MONITOR_DEFAULTTONULL)!=MonitorFromWindow(h,MONITOR_DEFAULTTONULL))
        insert=fg;
    BOOL ok=SetWindowPos(h,insert,0,0,0,0,flags);
    DWORD err=ok ? 0 : GetLastError();
    HWND above=Cover(h);
    if (!pinned && (above || !ok) && IsWindow(h) && !GetWindow(h,GW_OWNER)) {
        if (SetWindowPos(h,HWND_TOPMOST,0,0,0,0,flags)) {
            if (!SetWindowPos(h,HWND_NOTOPMOST,0,0,0,0,flags)) {
                Wh_Log(L"RAISE restoring normal order failed %lu",GetLastError());
                SetWindowPos(h,HWND_NOTOPMOST,0,0,0,0,flags);
            }
        }
    }
    Trace(L"RAISE hwnd=%p err=%lu minimized=%d->%d cover=%p->%p fg=%p->%p",
        h,err,(int)wasMin,(int)IsIconic(h),above,Cover(h),fg,GetForegroundWindow());
}
static LRESULT CALLBACK Filter(HWND h, UINT msg, WPARAM w, LPARAM l, DWORD_PTR) {
    if (raiseMessage && msg==raiseMessage && GetPropW(h,tag)) {
        ShowInPlace(h);
        return 0;
    }
    if (msg == WM_MOUSEACTIVATE) {
        protectedRoot = nullptr;
        HWND root = GetAncestor(h,GA_ROOT);
        HWND fg = GetForegroundWindow();
        Trace(L"MOUSE root=%p foreground=%p state=%s", root, fg,
               !fg ? L"none" : fg == root ? L"target" : L"other");
        auto reason = PassReason(root,l);
        if (!reason) {
            EnsureGuard();
            protectedRoot = root;
            untilTick = GetTickCount64() + 350;
            Trace(L"KEEP root=%p hit=%p",root,h);
            return MA_NOACTIVATE;
        }
        Trace(L"PASS %s",reason);
    } else if (msg == WM_ACTIVATE && LOWORD(w) != WA_INACTIVE) {
        Trace(L"ACTIVATED %p type=%u foreground=%p",h,(unsigned)LOWORD(w),GetForegroundWindow());
        protectedRoot = nullptr;
    } else if (msg == WM_LBUTTONDOWN) {
        HWND root=GetAncestor(h,GA_ROOT);
        if (root && GetForegroundWindow()!=root &&
            !PassReason(root,MAKELPARAM(HTCLIENT,WM_LBUTTONDOWN))) {
            EnsureGuard();
            protectedRoot=root;
            untilTick=GetTickCount64()+350;
        }
        Trace(L"CLICK %p foreground=%p",h,GetForegroundWindow());
    }
    return DefSubclassProc(h,msg,w,l);
}

static BOOL CALLBACK Visit(HWND h, LPARAM add) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h, &pid);
    if (pid != GetCurrentProcessId()) return TRUE;
    if (!add) {
        RemovePropW(h,tag);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(h, Filter);
    } else {
        bool ok = WindhawkUtils::SetWindowSubclassFromAnyThread(h, Filter, 0);
        if (ok && GetAncestor(h,GA_ROOT)==h) SetPropW(h,tag,(HANDLE)app);
        if (!ok) Wh_Log(L"Window %p attach failed",h);
        else if (!(GetWindowLongPtrW(h,GWL_STYLE) & WS_CHILD))
            Trace(L"Window %p attached",h);
    }
    return TRUE;
}

static BOOL CALLBACK Tree(HWND h, LPARAM add) {
    DWORD pid = 0;
    GetWindowThreadProcessId(h,&pid);
    if (pid == GetCurrentProcessId()) {
        Visit(h,add);
        EnumChildWindows(h,Visit,add);
    }
    return TRUE;
}

static decltype(&CreateWindowExW) original;
static HWND WINAPI CreateHook(DWORD ex, LPCWSTR cls, LPCWSTR title, DWORD style,
    int x, int y, int width, int height, HWND parent, HMENU menu,
    HINSTANCE inst, LPVOID param) {
    HWND h = original(ex, cls, title, style, x, y, width, height,
                      parent, menu, inst, param);
    DWORD err = GetLastError();
    if (h && parent != HWND_MESSAGE) Visit(h, 1);
    SetLastError(err);
    return h;
}

BOOL Wh_ModInit() {
    raiseMessage=RegisterWindowMessageW(L"VddFocus.Raise.712DC9.v9");
    if (!raiseMessage) return FALSE;
    wchar_t path[MAX_PATH]{};
    DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (!n || n >= MAX_PATH) return FALSE;
    auto name = wcsrchr(path, L'\\');
    if (!name) return FALSE;
    verboseLogs = Wh_GetIntSetting(L"VerboseLogs") != 0;
    Trace(L"VDD 0.9.4 loaded %s PID %lu",name+1,GetCurrentProcessId());
    controller = !_wcsicmp(name + 1, L"explorer.exe");
    app=ProcessIdForApp(name+1);
    discord=app==2;
    textCursor = Wh_GetIntSetting(L"TextCursor") != 0;
    tripleClickEnabled = Wh_GetIntSetting(L"TripleClick") != 0;
    paused = controller ? nullptr : OpenEventW(SYNCHRONIZE,FALSE,pauseName);
    if (!paused) paused=CreateEventW(nullptr,TRUE,FALSE,pauseName);
    if (!paused) { Wh_Log(L"Event error %lu",GetLastError()); return FALSE; }
    if (controller) {
        hotkey=Wh_GetIntSetting(L"Hotkey")!=0;
        {
            stopSignal = CreateEventW(nullptr, TRUE, FALSE, nullptr);
            if (stopSignal) worker = CreateThread(nullptr, 0, Control, nullptr, 0, nullptr);
        }
    } else if (!Wh_SetFunctionHook((void*)SetFocus,(void*)FocusHook,(void**)&focusFn) ||
               !Wh_SetFunctionHook((void*)SetActiveWindow,(void*)ActiveHook,(void**)&activeFn) ||
               !Wh_SetFunctionHook((void*)SetForegroundWindow,(void*)FrontHook,(void**)&frontFn) ||
               !Wh_SetFunctionHook((void*)CreateWindowExW, (void*)CreateHook,
                                     (void**)&original)) {
        Wh_Log(L"Hook setup failed");
        CloseHandle(paused);
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!controller) EnumWindows(Tree, 1);
}

void Wh_ModUninit() {
    if (!controller) { StopGuards(); EnumWindows(Tree, 0); }
    if (worker) {
        SetEvent(stopSignal);
        WaitForSingleObject(worker, INFINITE);
        CloseHandle(worker);
    }
    if (stopSignal) CloseHandle(stopSignal);
    CloseHandle(paused);
}
