// ==WindhawkMod==
// @id              hdr-solo
// @name            HDR Solo
// @description     Toggle HDR on one display by shortcut. Choose the primary monitor, a fixed display, the pointer or the active window.
// @description:ar  اختصار واحد لتبديل HDR على الشاشة الرئيسية أو شاشة محددة أو الشاشة تحت المؤشر.
// @version         1.0.2
// @author          blx-q
// @github          https://github.com/blx-q
// @include         windhawk.exe
// @compilerOptions -luser32 -lgdi32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# HDR Solo

**Alt + B** previews the Windows primary display first. Turn off Preview and save to toggle HDR. Disable any previous
Primary HDR mod first. Use extended desktop mode. Save settings after editing.

**Saved setting.** With Preview off, the shortcut changes the selected display’s
Windows HDR setting. Windows keeps the last setting after the mod is disabled
or removed and after a restart. To change it back, use the shortcut again or
open Windows Settings > System > Display > HDR.

## اختيار الشاشة
عند إيقاف المعاينة يغيّر الاختصار إعداد HDR للشاشة المختارة في ويندوز.
يبقى آخر اختيار محفوظًا بعد تعطيل المود أو حذفه أو إعادة التشغيل.
لتغييره استخدم الاختصار مجددًا أو غيّر إعداد HDR من إعدادات العرض في ويندوز.

- **الرئيسية** تتبع الشاشة الرئيسية في إعدادات ويندوز، حتى لو تغيّرت.
- **تحت المؤشر** حرّك الماوس إلى الشاشة المطلوبة ثم اضغط الاختصار.
- **النافذة النشطة** تختار الشاشة التي تعرض أكبر جزء من النافذة.
- في Windhawk 2.0 يمكنك اختيار شاشة من القائمة بالاسم والمنفذ.
  بعد تغيير المنفذ أعد اختيار الشاشة. لتحديث القائمة أوقف المود وشغّله.
- إذا تكرر الاسم حدد الشاشة حسب رقم مخرج ويندوز أو استخدم المؤشر.
- المعاينة مفعلة أول مرة. جرّب الاختصار ثم عطّل المعاينة واحفظ لتشغيل التبديل.
- عند تعارض الاختصار عطّل النسخة القديمة أو غيّر الاختصار واحفظ الإعدادات.

## Setup
Select a target and save. Preview identifies it without changing HDR. On Windhawk
2.0 the list also shows monitor names and Windows display paths. A fixed selection
uses the Windows device path. After changing ports or drivers you may need to
select it again. Disable and re-enable the mod to refresh the list.
On older versions use primary, pointer, window or a unique model fragment.
A missing, ambiguous or mirrored target is skipped. No automatic fallback to
another display. The primary option follows Windows if the primary screen changes.
A brief black screen during a switch is possible. The status banner can be hidden.
Windows 11 24H2+ uses the HDR-specific API. Older systems use Advanced Color.
The mod registers a global shortcut. It leaves Win+Alt+B with Game Bar.
No network requests. Monitor identifiers and preferences stay in Windhawk.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Target: primary
  $name: Target display
  $name:ar: الشاشة المستهدفة
  $description: Choose one display. Named devices appear on Windhawk 2.0.
  $description:ar: اختر الرئيسية أو المؤشر أو النافذة أو الموديل. قائمة الأسماء تتطلب Windhawk 2.0.
  $options:
    - primary: Primary display
    - pointer: Display under the pointer
    - window: Display with the active window
    - model: Match a monitor model
  $options:ar:
    - primary: الرئيسية
    - pointer: تحت المؤشر
    - window: النافذة النشطة
    - model: مطابقة اسم الموديل
  #! $dynamicSelect: true
- Model: ""
  $name: Monitor model fragment
  $name:ar: جزء مميز من اسم الشاشة
  $description: Used only for model matching. Enter a unique fragment such as PG27 or AW32.
  $description:ar: يُستخدم فقط عند اختيار الموديل. مثال PG27 أو AW32. يتوقف التبديل إذا تطابق أكثر من اسم.
  #! $showIf: {Target: model}
- Key: Alt+B
  $name: Keyboard shortcut
  $name:ar: الاختصار
  $description: Use Ctrl, Shift or Alt with A-Z, 0-9 or F1-F12. Examples include Alt+B and Ctrl+Alt+H.
  $description:ar: مثال Alt+B أو Ctrl+Alt+H أو Shift+F9.
- Preview: true
  $name: Preview only (no HDR changes)
  $name:ar: معاينة الشاشة دون تغيير HDR
- Banner: true
  $name: Show status after switching
  $name:ar: إظهار حالة الشاشة بعد التبديل
- Arabic: false
  $name: Use Arabic notifications
  $name:ar: رسائل بالعربية
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <string>
#include <vector>
#include <cwchar>
#include <utility>

using S = std::wstring;
struct Screen { S source, name, path; LUID adapter; UINT32 id; };
struct Options { S target, model, key; bool preview, banner, ar; };
static S setting(PCWSTR k) {
    PCWSTR p=Wh_GetStringSetting(k);
    S v=p?p:L"";
    if (p) Wh_FreeStringSetting(p);
    return v;
}
static S upper(S s) {
    for (auto& c:s) if (c>=L'a' && c<=L'z') c-=32;
    return s;
}
static S trim(S s) {
    auto a=s.find_first_not_of(L" \t");
    return a==S::npos ? S() : s.substr(a,s.find_last_not_of(L" \t")-a+1);
}
static bool parseKey(S text, UINT& mods, UINT& vk) {
    text=upper(trim(text)); mods=0; vk=0;
    size_t n;
    while ((n=text.find(L'+'))!=S::npos) {
        S part=trim(text.substr(0,n));
        UINT flag=part==L"ALT"?MOD_ALT:part==L"CTRL"?MOD_CONTROL:part==L"SHIFT"?MOD_SHIFT:0;
        if (!flag || (mods&flag)) return false;
        mods|=flag; text=trim(text.substr(n+1));
    }
    if (!mods || text.empty()) return false;
    wchar_t c=text[0];
    if (text.size()==1 && ((c>=L'A' && c<=L'Z') || (c>=L'0' && c<=L'9'))) vk=c;
    for (int i=1;i<=12;i++) if (text==L"F"+std::to_wstring(i)) vk=VK_F1+i-1;
    return vk!=0;
}
// Encode the complete device path as a storage-safe option key.
static S fixedKey(const S& path) {
    S key=L"id-";
    for (wchar_t c:upper(path)) {
        for (int i=12;i>=0;i-=4) key+=L"0123456789ABCDEF"[(c>>i)&15];
    }
    return key;
}
static int choose(const std::vector<Screen>& screens,const Options& o,const S& source) {
    S query=upper(trim(o.model));
    int picked=-1;
    for (size_t i=0;i<screens.size();++i) {
        const auto& d=screens[i];
        bool match=o.target==L"model" ? !query.empty() && upper(d.name).find(query)!=S::npos :
                   o.target.find(L"id-")==0 ? !d.path.empty() && fixedKey(d.path)==o.target :
                   !source.empty() && d.source==source;
        if (match) { if (picked>=0) return -2; picked=(int)i; }
    }
    if (picked>=0) for (size_t i=0;i<screens.size();i++)
        if ((int)i!=picked && screens[i].source==screens[picked].source) return -2;
    return picked;
}
static bool scan(std::vector<Screen>& out) {
    out.clear();
    for (int attempt=0;attempt<3;attempt++) {
        UINT32 n=0,m=0;
        if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS,&n,&m) || !n || !m) return false;
        std::vector<DISPLAYCONFIG_PATH_INFO> paths(n);
        std::vector<DISPLAYCONFIG_MODE_INFO> modes(m);
        LONG rc=QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS,&n,paths.data(),&m,modes.data(),nullptr);
        if (rc==ERROR_INSUFFICIENT_BUFFER) continue;
        if (rc) return false;
        for (UINT32 i=0;i<n;i++) {
            auto& s=paths[i].sourceInfo;
            auto& t=paths[i].targetInfo;
            DISPLAYCONFIG_SOURCE_DEVICE_NAME src={};
            src.header={DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME,sizeof(src),s.adapterId,s.id};
            DISPLAYCONFIG_TARGET_DEVICE_NAME dst={};
            dst.header={DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_NAME,sizeof(dst),t.adapterId,t.id};
            if (DisplayConfigGetDeviceInfo(&src.header) || DisplayConfigGetDeviceInfo(&dst.header)) return false;
            out.push_back({src.viewGdiDeviceName,dst.monitorFriendlyDeviceName,dst.monitorDevicePath,t.adapterId,t.id});
        }
        return !out.empty();
    }
    return false;
}
static S label(const Screen& d) {
    S suffix=d.source.size()>4?d.source.substr(4):d.source;
    return d.name.empty()?suffix:d.name+L"  /  "+suffix;
}
// Windhawk's documented compatibility method for dynamic select on 1.x and 2.x.
static void publishScreens() {
    std::vector<Screen> list;
    if (!scan(list)) return;
    S prefix=L"::wh_select_option::Target::";
    int count=Wh_GetIntValue(L"DeviceCount",0);
    for (int i=0;i<count && i<128;i++) {
        wchar_t key[1024]={};
        S slot=L"Device"+std::to_wstring(i);
        if (Wh_GetStringValue(slot.c_str(),key,1024) && key[0]) Wh_DeleteValue((prefix+key).c_str());
        Wh_DeleteValue(slot.c_str());
    }
    count=0;
    for (const auto& d:list) if (!d.path.empty() && count<128) {
        S key=fixedKey(d.path);
        Wh_SetStringValue((prefix+key).c_str(),label(d).c_str());
        Wh_SetStringValue((L"Device"+std::to_wstring(count++)).c_str(),key.c_str());
    }
    Wh_SetIntValue(L"DeviceCount",count);
}
static HMONITOR mainScreen() { return MonitorFromPoint(POINT{0,0},MONITOR_DEFAULTTOPRIMARY); }
static S sourceOf(HMONITOR h) {
    MONITORINFOEXW mi={}; mi.cbSize=sizeof(mi);
    if (!h || !GetMonitorInfoW(h,reinterpret_cast<MONITORINFO*>(&mi))) return {};
    return mi.szDevice;
}
static BOOL CALLBACK locate(HMONITOR h,HDC,LPRECT,LPARAM data) {
    auto& pair=*reinterpret_cast<std::pair<S,HMONITOR>*>(data);
    if (sourceOf(h)!=pair.first) return TRUE;
    pair.second=h;
    return FALSE;
}
using Header=DISPLAYCONFIG_DEVICE_INFO_HEADER;
struct Info { Header h; UINT32 flags,encoding,bits,mode; };
struct Request { Header h; UINT32 enable; };
static_assert(sizeof(Info)==36 && sizeof(Request)==24);
struct State { bool modern, on; };
static LONG readState(const Screen& d,State& state) {
    Info p={};
    p.h={static_cast<DISPLAYCONFIG_DEVICE_INFO_TYPE>(15),sizeof(p),d.adapter,d.id};
    LONG rc=DisplayConfigGetDeviceInfo(&p.h);
    state.modern=rc==0;
    if (rc) {
        if (rc!=ERROR_INVALID_PARAMETER && rc!=ERROR_NOT_SUPPORTED &&
            rc!=ERROR_GEN_FAILURE && rc!=ERROR_CALL_NOT_IMPLEMENTED) return rc;
        p.h.type=static_cast<DISPLAYCONFIG_DEVICE_INFO_TYPE>(9);
        p.h.size=32;
        if ((rc=DisplayConfigGetDeviceInfo(&p.h))!=0) return rc;
    }
    if (!(p.flags & (state.modern?16u:1u)) || (p.flags&8u)) return ERROR_NOT_SUPPORTED;
    state.on=state.modern ? p.mode==2 : (p.flags&2u)!=0;
    return 0;
}
static LONG change(const Screen& d, State before) {
    Request req={};
    req.h={static_cast<DISPLAYCONFIG_DEVICE_INFO_TYPE>(before.modern?16:10),sizeof(req),d.adapter,d.id};
    req.enable=before.on?0u:1u;
    return DisplayConfigSetDeviceInfo(&req.h);
}

// An unowned static bitmap, never activated. Its lifetime stays on the worker.
static HANDLE stopEvent=nullptr, worker=nullptr;
struct Card {
    HWND window=nullptr;
    HBITMAP image=nullptr;
    ULONGLONG expires=0;
    void hide() {
        if (window) DestroyWindow(window);
        if (image) DeleteObject(image);
        window=nullptr; image=nullptr; expires=0;
    }
    ~Card() { hide(); }
    void show(HMONITOR h,const S& title,const S& detail,bool ar,bool error=false) {
        hide();
        MONITORINFO mi={}; mi.cbSize=sizeof(mi);
        if (!GetMonitorInfoW(h,&mi) && !GetMonitorInfoW(mainScreen(),&mi)) return;
        const RECT& w=mi.rcWork;
        int scale=(w.bottom-w.top>=1800)?2:1;
        int width=416*scale,height=88*scale;
        int x=(w.left+w.right-width)/2,y=w.top+32*scale;
        window=CreateWindowExW(WS_EX_TOPMOST|WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE|WS_EX_LAYERED|WS_EX_TRANSPARENT,
            L"STATIC",L"",WS_POPUP|SS_BITMAP,x,y,width,height,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
        if (!window) return;
        HDC base=GetDC(window),dc=CreateCompatibleDC(base);
        image=CreateCompatibleBitmap(base,width,height);
        ReleaseDC(window,base);
        if (!image || !dc) { if (dc) DeleteDC(dc); hide(); return; }
        HGDIOBJ old=SelectObject(dc,image);
        COLORREF accent=error?RGB(255,161,107):RGB(94,235,196);
        auto fill=[&](RECT r,COLORREF color) {
            HBRUSH b=CreateSolidBrush(color); FillRect(dc,&r,b); DeleteObject(b);
        };
        fill({0,0,width,height},RGB(19,26,38));
        fill({0,0,5*scale,height},accent);
        SetBkMode(dc,TRANSPARENT);
        auto line=[&](const S& s,int top,int bottom,int size,int weight,COLORREF color,UINT align) {
            HFONT font=CreateFontW(-size*scale,0,0,0,weight,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Segoe UI");
            HGDIOBJ prev=SelectObject(dc,font);
            RECT area={21*scale,top*scale,width-20*scale,bottom*scale};
            SetTextColor(dc,color);
            DrawTextW(dc,s.c_str(),-1,&area,DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX|DT_END_ELLIPSIS|align);
            SelectObject(dc,prev); DeleteObject(font);
        };
        line(title,9,48,21,600,accent,ar?DT_RIGHT|DT_RTLREADING:DT_LEFT);
        line(detail,45,78,16,400,RGB(226,234,245),ar?DT_RIGHT:DT_LEFT);
        SelectObject(dc,old); DeleteDC(dc);
        SendMessageW(window,STM_SETIMAGE,IMAGE_BITMAP,reinterpret_cast<LPARAM>(image));
        HRGN region=CreateRoundRectRgn(0,0,width+1,height+1,22*scale,22*scale);
        if (region && !SetWindowRgn(window,region,FALSE)) DeleteObject(region);
        SetLayeredWindowAttributes(window,0,245,LWA_ALPHA);
        ShowWindow(window,SW_SHOWNOACTIVATE);
        expires=GetTickCount64()+(error?3600:1900);
    }
};
static void run(const Options& o,Card& card) {
    HMONITOR h=mainScreen();
    auto fail=[&](PCWSTR ar,PCWSTR en,const S& detail) {
        Wh_Log(L"%ls - %ls",en,detail.c_str());
        card.show(h,o.ar?ar:en,detail,o.ar,true);
    };
    if (o.target==L"pointer") {
        POINT point={};
        h=GetCursorPos(&point)?MonitorFromPoint(point,MONITOR_DEFAULTTONULL):nullptr;
    } else if (o.target==L"window") {
        HWND window=GetForegroundWindow();
        h=window?MonitorFromWindow(window,MONITOR_DEFAULTTONULL):nullptr;
    } else if (o.target!=L"primary") h=nullptr;
    std::vector<Screen> screens;
    if (!scan(screens)) { fail(L"تعذّر قراءة الشاشات",L"Display scan failed",L"HDR Solo"); return; }
    int index=choose(screens,o,sourceOf(h));
    if (index<0) {
        if (index==-2) fail(L"أكثر من تطابق أو عرض مكرر",L"Ambiguous or mirrored screen",L"HDR Solo");
        else fail(L"الشاشة غير متصلة أو غير محددة",L"Display not found",L"HDR Solo");
        return;
    }
    const Screen& d=screens[index];
    std::pair<S,HMONITOR> place{d.source,nullptr};
    EnumDisplayMonitors(nullptr,nullptr,locate,reinterpret_cast<LPARAM>(&place));
    h=place.second;
    if (!h) { fail(L"تغيّر ترتيب الشاشات",L"Display layout changed",label(d)); return; }
    if (o.preview) { card.show(h,o.ar?L"معاينة فقط  ·  لم يتغيّر شيء":L"Preview  /  No changes",label(d),o.ar); return; }
    State before={};
    LONG rc=readState(d,before);
    if (rc) { fail(L"تعذّر قراءة حالة HDR",L"HDR unavailable",label(d)+L"  #"+std::to_wstring(rc)); return; }
    rc=change(d,before);
    if (rc) { fail(L"تعذّر تغيير HDR",L"HDR switch failed",label(d)+L"  #"+std::to_wstring(rc)); return; }
    for (int i=0;i<8;i++) {
        if (WaitForSingleObject(stopEvent,200)!=WAIT_TIMEOUT) return;
        State after={};
        if (!readState(d,after) && after.on!=before.on) {
            if (o.banner) card.show(h,after.on?(o.ar?L"تم تشغيل HDR":L"HDR  /  ON"):
                                             (o.ar?L"تم إيقاف HDR":L"HDR  /  OFF"),label(d),o.ar);
            return;
        }
    }
    fail(L"لم يتأكد التغيير بعد",L"Change not confirmed yet",label(d));
}
static DWORD WINAPI hotkeys(void*) {
    const Options o={setting(L"Target"),setting(L"Model"),setting(L"Key"),
        Wh_GetIntSetting(L"Preview")!=0,Wh_GetIntSetting(L"Banner")!=0,Wh_GetIntSetting(L"Arabic")!=0};
    publishScreens();
    Card card;
    constexpr int id=0x4811;
    UINT mods=0,vk=0;
    bool valid=parseKey(o.key,mods,vk);
    bool registered=valid && RegisterHotKey(nullptr,id,mods|0x4000,vk);
    if (!registered) {
        Wh_Log(L"Shortcut unavailable: %ls",o.key.c_str());
        card.show(mainScreen(),valid?(o.ar?L"الاختصار مستخدم، اختر غيره":L"Shortcut in use"):
                     (o.ar?L"صيغة الاختصار غير صحيحة":L"Invalid shortcut"),L"HDR Solo  /  "+o.key,o.ar,true);
    }
    for (;;) {
        DWORD delay=INFINITE;
        if (card.expires) {
            auto now=GetTickCount64();
            if (now>=card.expires) card.hide();
            else delay=(DWORD)(card.expires-now);
        }
        DWORD event=MsgWaitForMultipleObjects(1,&stopEvent,FALSE,delay,QS_ALLINPUT);
        if (event==WAIT_TIMEOUT) continue;
        if (event!=WAIT_OBJECT_0+1) break;
        MSG msg;
        while (PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)) {
            if (WaitForSingleObject(stopEvent,0)==WAIT_OBJECT_0) break;
            if (registered && msg.message==WM_HOTKEY && msg.wParam==id) {
                card.hide();
                run(o,card);
                // Drop repeats queued during monitor resynchronization.
                while (PeekMessageW(&msg,nullptr,WM_HOTKEY,WM_HOTKEY,PM_REMOVE)) {}
            } else { TranslateMessage(&msg); DispatchMessageW(&msg); }
        }
    }
    if (registered) UnregisterHotKey(nullptr,id);
    return 0;
}

static bool StartWorker() {
    if (!ResetEvent(stopEvent)) return false;
    worker = CreateThread(nullptr, 0, hotkeys, nullptr, 0, nullptr);
    return worker != nullptr;
}

static void StopWorker() {
    if (!worker) return;
    SetEvent(stopEvent);
    WaitForSingleObject(worker, INFINITE);
    CloseHandle(worker);
    worker = nullptr;
}

BOOL WhTool_ModInit() {
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!stopEvent) return FALSE;
    if (StartWorker()) return TRUE;
    CloseHandle(stopEvent);
    stopEvent = nullptr;
    return FALSE;
}

void WhTool_ModSettingsChanged() {
    StopWorker();
    if (!StartWorker()) {
        Wh_Log(L"Could not restart the HDR shortcut worker (error %lu)", GetLastError());
        MessageBeep(MB_ICONWARNING);
    }
}

void WhTool_ModUninit() {
    StopWorker();
    if (stopEvent) CloseHandle(stopEvent);
    stopEvent = nullptr;
}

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
