// ==WindhawkMod==
// @id              triple-caps
// @name            Triple Caps
// @description     Tap once for F13, twice for F14, three times to toggle Caps Lock. Hold for VDD Focus.
// @version         1.2.0
// @author          kersonik
// @github          https://github.com/kersonik
// @include         explorer.exe
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
VDD Focus 0.9.2 uses F13 for the next click. Bind F14 in your game. Single and double taps are
delayed until the tap interval expires. A long hold or a left click while
held cancels the sequence. Use VDD Focus 0.9.2 for immediate click bypass.
This mod only handles Caps Lock. No keystrokes are stored or transmitted.
If input synthesis is rejected by an elevated application, try again
with a normal desktop window active.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Gap: 300
  $name: Maximum gap between taps in ms (120 to 700)
- Hold: 350
  $name: Hold threshold in ms (150 to 1000)
- Single: 13
  $name: Single tap function key (13 to 24, 0 disables)
- Double: 14
  $name: Double tap function key (13 to 24, 0 disables)
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windhawk_utils.h>
static constexpr wchar_t heldName[]=L"Local\\VddPhysicalCaps_712DC9";
static HANDLE quitEvent,worker,heldEvent;
static DWORD gap,hold;
static WORD singleKey,doubleKey;

struct Sequence {
    bool down=false,used=false;
    int count=0;
    ULONGLONG start=0,due=0;
    WORD flush(ULONGLONG now) {
        if (down || !count || now<due) return 0;
        WORD key=count==1 ? singleKey : doubleKey;
        count=0;
        return key;
    }
    void press(ULONGLONG now) {
        if (down) return;
        down=true;
        used=false;
        start=now;
    }
    void click() {
        if (down) { used=true; count=0; }
    }
    WORD release(ULONGLONG now) {
        if (!down) return 0;
        down=false;
        if (used || now-start>=hold) { count=0; return 0; }
        if (++count==3) { count=0; return VK_CAPITAL; }
        due=now+gap;
        return 0;
    }
};
static Sequence seq;
static void emitKey(WORD key) {
    if (!key) return;
    INPUT in[2]{};
    in[0].type=INPUT_KEYBOARD;
    in[0].ki.wVk=key;
    in[0].ki.wScan=(WORD)MapVirtualKeyW(key,MAPVK_VK_TO_VSC);
    in[1]=in[0];
    in[1].ki.dwFlags=KEYEVENTF_KEYUP;
    UINT sent=SendInput(2,in,sizeof(INPUT));
    if (sent==1) SendInput(1,&in[1],sizeof(INPUT));
    if (sent!=2) Wh_Log(L"Output incomplete (%u/2)",sent);
}
static LRESULT CALLBACK Keyboard(int code,WPARAM w,LPARAM l) {
    if (code==HC_ACTION) {
        auto k=reinterpret_cast<KBDLLHOOKSTRUCT*>(l);
        if (k->vkCode==VK_CAPITAL && !(k->flags&LLKHF_INJECTED)) {
            auto now=GetTickCount64();
            if (w==WM_KEYDOWN || w==WM_SYSKEYDOWN) {
                if (!seq.down) {
                    WORD pending=seq.flush(now);
                    seq.press(now);
                    SetEvent(heldEvent);
                    emitKey(pending);
                }
                return 1;
            }
            if ((w==WM_KEYUP || w==WM_SYSKEYUP) && seq.down) {
                ResetEvent(heldEvent);
                emitKey(seq.release(now));
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr,code,w,l);
}
static LRESULT CALLBACK Mouse(int code,WPARAM w,LPARAM l) {
    if (code==HC_ACTION && w==WM_LBUTTONDOWN) seq.click();
    return CallNextHookEx(nullptr,code,w,l);
}
static DWORD WINAPI Run(void*) {
    HANDLE mutex=CreateMutexW(nullptr,FALSE,L"Local\\TripleCapsOwner_712DC9");
    if (!mutex) return 0;
    DWORD result=WaitForSingleObject(mutex,0);
    if (result!=WAIT_OBJECT_0 && result!=WAIT_ABANDONED) {
        CloseHandle(mutex); return 0;
    }
    heldEvent=CreateEventW(nullptr,TRUE,FALSE,heldName);
    HHOOK mouse=nullptr,keyboard=nullptr;
    if (heldEvent) {
        ResetEvent(heldEvent);
        mouse=SetWindowsHookExW(WH_MOUSE_LL,Mouse,GetModuleHandleW(nullptr),0);
        if (mouse) keyboard=SetWindowsHookExW(WH_KEYBOARD_LL,Keyboard,GetModuleHandleW(nullptr),0);
    }
    if (!keyboard) Wh_Log(L"Triple Caps unavailable, error %lu",GetLastError());
    while (keyboard) {
        MSG m;
        while (PeekMessageW(&m,nullptr,0,0,PM_REMOVE)) DispatchMessageW(&m);
        auto now=GetTickCount64();
        emitKey(seq.flush(now));
        DWORD timeout=(!seq.down && seq.count) ? (DWORD)(seq.due-now) : INFINITE;
        DWORD status=MsgWaitForMultipleObjectsEx(1,&quitEvent,timeout,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
        if (status==WAIT_OBJECT_0 || status==WAIT_FAILED) break;
    }
    if (keyboard) UnhookWindowsHookEx(keyboard);
    if (mouse) UnhookWindowsHookEx(mouse);
    if (heldEvent) { ResetEvent(heldEvent); CloseHandle(heldEvent); }
    ReleaseMutex(mutex);
    CloseHandle(mutex);
    return 0;
}
static WORD macroKey(int n) { return n>=13 && n<=24 ? (WORD)(VK_F1+n-1) : 0; }
BOOL Wh_ModInit() {
    gap=Wh_GetIntSetting(L"Gap");
    hold=Wh_GetIntSetting(L"Hold");
    if (gap<120 || gap>700) gap=300;
    if (hold<150 || hold>1000) hold=350;
    singleKey=macroKey(Wh_GetIntSetting(L"Single"));
    doubleKey=macroKey(Wh_GetIntSetting(L"Double"));
    quitEvent=CreateEventW(nullptr,TRUE,FALSE,nullptr);
    if (!quitEvent) return FALSE;
    worker=CreateThread(nullptr,0,Run,nullptr,0,nullptr);
    if (!worker) { CloseHandle(quitEvent); return FALSE; }
    return TRUE;
}
void Wh_ModUninit() {
    SetEvent(quitEvent);
    WaitForSingleObject(worker,INFINITE);
    CloseHandle(worker);
    CloseHandle(quitEvent);
}
