// ==WindhawkMod==
// @id              corner-window-panel
// @name            Corner Window Panel
// @description     Hover the top-left corner to control the current window and virtual desktops.
// @version         1.0.0
// @author          LNNerou
// @github          https://github.com/LNNerou
// @include         windhawk.exe
// @architecture    amd64
// @compilerOptions -lgdiplus -lgdi32 -lole32 -luuid -lcomdlg32 -lruntimeobject -lversion -lshlwapi -ldwmapi -lcoremessaging
// ==/WindhawkMod==

#ifdef WH_MOD
__declspec(dllexport) void WhTool_ModEntryPoint();
#include <windhawk_tool_mod.h>
#endif
#include <windows.h>
#include <windowsx.h>
#include <gdiplus.h>
#include <dwmapi.h>
#include <objectarray.h>
#include <shobjidl.h>
#include <servprov.h>
#include <inspectable.h>
#include <dispatcherqueue.h>
#include <windows.ui.composition.h>
#include <roapi.h>
#include <winstring.h>
#include <shlwapi.h>
#include <wrl/client.h>
#include <commdlg.h>
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

using Microsoft::WRL::ComPtr;
using std::wstring;
namespace {
GUID guid(const wchar_t* s) {
    GUID value{};
    CLSIDFromString(s, &value);
    return value;
}
// Windows 11 24H2+ shell contracts. Bind by exact IID before calling any method.
struct View : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Focus()=0, Switch()=0, Back()=0, Thumbnail()=0, Monitor()=0,
        Visibility()=0, Cloak()=0, Position()=0, SetPosition()=0, Insert()=0, Frame()=0;
    virtual HRESULT STDMETHODCALLTYPE AppId(PWSTR*)=0;
};
struct Views : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE All()=0, Ordered()=0, ForApp()=0;
    virtual HRESULT STDMETHODCALLTYPE ForWindow(HWND,View**)=0;
};
struct Desk : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Visible(View*,BOOL*)=0;
    virtual HRESULT STDMETHODCALLTYPE Id(GUID*)=0;
    virtual HRESULT STDMETHODCALLTYPE Name(HSTRING*)=0;
};
struct Manager : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Count(UINT*)=0;
    virtual HRESULT STDMETHODCALLTYPE Move(View*,Desk*)=0;
    virtual HRESULT STDMETHODCALLTYPE Movable(View*,BOOL*)=0;
    virtual HRESULT STDMETHODCALLTYPE Current(Desk**)=0;
    virtual HRESULT STDMETHODCALLTYPE List(IObjectArray**)=0;
    virtual HRESULT STDMETHODCALLTYPE Adjacent(Desk*,int,Desk**)=0;
    virtual HRESULT STDMETHODCALLTYPE Switch(Desk*)=0;
    virtual HRESULT STDMETHODCALLTYPE SwitchAndMove(Desk*)=0;
    virtual HRESULT STDMETHODCALLTYPE Create(Desk**)=0;
    virtual HRESULT STDMETHODCALLTYPE Reorder(Desk*,int)=0;
    virtual HRESULT STDMETHODCALLTYPE Remove(Desk*,Desk*)=0;
    virtual HRESULT STDMETHODCALLTYPE Find(const GUID&,Desk**)=0;
    virtual HRESULT STDMETHODCALLTYPE Filters()=0;
    virtual HRESULT STDMETHODCALLTYPE Rename(Desk*,HSTRING)=0;
    virtual HRESULT STDMETHODCALLTYPE Wallpaper(Desk*,HSTRING)=0;
    virtual HRESULT STDMETHODCALLTYPE WallpaperAll(HSTRING)=0;
};
struct Pins : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE AppPinned(PCWSTR,BOOL*)=0, PinApp(PCWSTR)=0, UnpinApp(PCWSTR)=0;
    virtual HRESULT STDMETHODCALLTYPE ViewPinned(View*,BOOL*)=0, PinView(View*)=0, UnpinView(View*)=0;
};
struct Entry {
    GUID id; wstring name;
    bool populated=false;
    float ring=0, ringFrom=0, hoverPhase=0;
};
ComPtr<IVirtualDesktopManager> publicDesktops;
BOOL CALLBACK markPopulated(HWND w, LPARAM context) {
    auto& entries=*reinterpret_cast<std::vector<Entry>*>(context);
    DWORD pid=0;GetWindowThreadProcessId(w,&pid);
    LONG_PTR ex=GetWindowLongPtrW(w,GWL_EXSTYLE);
    if(pid==GetCurrentProcessId() || !IsWindowVisible(w) || w==GetShellWindow() ||
       !GetWindowTextLengthW(w) || (ex&(WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE)) ||
       (!(ex&WS_EX_APPWINDOW) && GetAncestor(w,GA_ROOTOWNER)!=w)) return TRUE;
    GUID id{};
    if(SUCCEEDED(publicDesktops->GetWindowDesktopId(w,&id)))
        for(auto& d:entries) if(d.id==id){d.populated=true;break;}
    return TRUE;
}
ComPtr<Manager> manager;
ComPtr<Views> views;
ComPtr<Pins> pins;
std::vector<Entry> desks;
GUID current{};
void connectShell() {
    ComPtr<IServiceProvider> shell;
    if (FAILED(CoCreateInstance(guid(L"{C2F03A33-21F5-47FA-B4BB-156362A2F239}"), nullptr,
        CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(&shell)))) return;
    auto service = [&](auto& dest, PCWSTR cls, PCWSTR iid) {
        shell->QueryService(guid(cls),guid(iid),reinterpret_cast<void**>(dest.ReleaseAndGetAddressOf()));
    };
    service(manager,L"{C5E0CDCA-7B6E-41B2-9FC4-D93975CC467B}",L"{53F5CA0B-158F-4124-900C-057158060B27}");
    const auto vi=L"{1841C6D7-4F9D-42C0-AF41-8747538F10E5}";
    service(views,vi,vi);
    service(pins,L"{B5A399E7-1C87-46B8-88E9-FC5747B171BD}",L"{4CE81583-1E4C-4632-A621-07A53543148F}");
}
bool refreshDesks() {
    if (!manager) connectShell();
    ComPtr<IObjectArray> list;
    ComPtr<Desk> active;
    UINT count=0;
    if (!manager || FAILED(manager->List(&list)) || FAILED(list->GetCount(&count)) ||
        FAILED(manager->Current(&active)) || FAILED(active->Id(&current))) {
        manager.Reset();
        desks.clear();
        return false;
    }
    std::vector<Entry> next;
    for (UINT i=0;i<count;++i) {
        ComPtr<Desk> d;
        Entry e{};
        if (FAILED(list->GetAt(i,guid(L"{3F07F4BE-B107-441A-AF0F-39D82529072C}"),
            reinterpret_cast<void**>(d.GetAddressOf()))) || FAILED(d->Id(&e.id))) return false;
        HSTRING name{};
        if (SUCCEEDED(d->Name(&name)) && name) e.name=WindowsGetStringRawBuffer(name,nullptr);
        WindowsDeleteString(name);
        if (e.name.empty()) e.name=L"Рабочий стол "+std::to_wstring(i+1);
        for(const auto& old:desks) if(old.id==e.id){
            e.ring=old.ring;e.ringFrom=old.ringFrom;e.hoverPhase=old.hoverPhase;e.populated=old.populated;break;
        }
        next.push_back(std::move(e));
    }
    static ULONGLONG scanAt=0;
    if(GetTickCount64()>=scanAt){
        scanAt=GetTickCount64()+1000;
        if(!publicDesktops) CoCreateInstance(CLSID_VirtualDesktopManager,nullptr,CLSCTX_ALL,IID_PPV_ARGS(&publicDesktops));
        if(publicDesktops){
            for(auto& e:next)e.populated=false;
            EnumWindows(markPopulated,reinterpret_cast<LPARAM>(&next));
        }
    }
    desks.swap(next);
    return true;
}
ComPtr<Desk> findDesk(GUID id) {
    ComPtr<Desk> d;
    if(manager) manager->Find(id,&d);
    return d;
}
HWND panel{},target{};
DWORD targetPid{};
bool inMenu=false;
wstring title;
float width=0, wanted=0, reveal=0, marker=-1, scale=1, dotStep=18;
float buttonPhase[3]{}, buttonPress[3]{};
float markerFrom=0;
ULONGLONG switchAt=0, holdUntil=0;
bool openingAfterSwitch=false;
float smooth(float t){return t*t*(3-2*t);}
float approach(float value,float goal,float step){
    return value<goal?std::min(goal,value+step):std::max(goal,value-step);
}
Gdiplus::Color blend(DWORD a,DWORD b,float t){
    auto channel=[&](int shift){return BYTE(std::lerp(float((a>>shift)&255),float((b>>shift)&255),t));};
    return Gdiplus::Color(channel(24),channel(16),channel(8),channel(0));
}
int textEnd=0, hover=-1, pressed=-1;
HWND pressedWindow{};
DWORD pressedPid{};
GUID pressedDesk{};
constexpr int height=34;
constexpr wchar_t panelClass[]=L"CornerWindowPanel.Windhawk";
int px(float x){return static_cast<int>(std::lround(x*scale));}
HWND foreground(){
    HWND w=GetForegroundWindow();
    if (!w || w==GetShellWindow() || w==GetDesktopWindow() || w==panel || !IsWindowVisible(w)) return nullptr;
    wchar_t cls[128]{};
    GetClassNameW(w,cls,128);
    if (!wcscmp(cls,L"WorkerW") || !wcscmp(cls,L"Shell_TrayWnd") || !wcscmp(cls,L"Shell_SecondaryTrayWnd") ||
        !wcscmp(cls,L"Progman") || (GetWindowLongPtrW(w,GWL_EXSTYLE)&WS_EX_TOOLWINDOW)) return nullptr;
    return w;
}
wstring appName(HWND window,DWORD pid){
    HANDLE p=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid);
    wchar_t path[32768]; DWORD size=ARRAYSIZE(path);
    bool ok=p && QueryFullProcessImageNameW(p,0,path,&size);
    if(p) CloseHandle(p);
    if(!ok){wchar_t text[256]{};GetWindowTextW(window,text,256);return text;}
    DWORD unused{};
    std::vector<BYTE> data(GetFileVersionInfoSizeW(path,&unused));
    if(!data.empty() && GetFileVersionInfoW(path,0,data.size(),data.data())){
        struct Lang {WORD lang,code;}; Lang* langs{}; UINT bytes{};
        if(VerQueryValueW(data.data(),L"\\VarFileInfo\\Translation",(void**)&langs,&bytes) && bytes>=sizeof(Lang)){
            for(auto key:{L"ProductName",L"FileDescription"}){
                wchar_t query[100]; swprintf_s(query,L"\\StringFileInfo\\%04x%04x\\%ls",langs->lang,langs->code,key);
                wchar_t* value{}; UINT len{};
                if(VerQueryValueW(data.data(),query,(void**)&value,&len) && len>1) return value;
            }
        }
    }
    PathRemoveExtensionW(path);
    return PathFindFileNameW(path);
}
int buttonStart(){return std::lround(width)-(target?62:0)-std::lround(dotStep*desks.size())-17;}
float dotStart(){return width-17-dotStep*desks.size();}
int hit(int x,int y){
    if(y<0 || y>=px(height) || reveal<0.92f) return -1;
    float dx=x/scale;
    if(target && dx>=buttonStart() && dx<buttonStart()+54) return int(dx-buttonStart())/18;
    if(dx>=dotStart() && dx<width-17 && !desks.empty()) return 3+int((dx-dotStart())/dotStep);
    return -1;
}
void layout(){
    Gdiplus::Graphics graphics(panel);
    Gdiplus::Font font(L"Segoe UI",13*scale,Gdiplus::FontStyleBold,Gdiplus::UnitPixel);
    Gdiplus::RectF bounds;
    graphics.MeasureString(title.c_str(),-1,&font,Gdiplus::PointF(0,0),&bounds);
    float available=GetSystemMetrics(SM_CXSCREEN)/scale;
    dotStep=desks.empty()?18.f:std::min(18.f,(available-106)/desks.size());
    textEnd=target?std::clamp(int(bounds.Width/scale)+4,12,320):0;
    wanted=std::min(available,27.f+(target?textEnd+72:0)+dotStep*desks.size());
}
// The top lip meets the display edge, then curves inward into the right wall.
void islandPath(Gdiplus::GraphicsPath& path,float w,float h){
    float lip=std::min(7.f,w*.14f), wall=w-lip-.5f;
    float radius=std::min({11.5f,h*.48f,wall*.45f}), bottom=h-.5f;
    path.StartFigure();
    path.AddLine(-1.f,-.5f,w,-.5f);
    path.AddBezier(w,-.5f,wall+lip*.45f,0.f,wall,lip*.45f,wall,lip);
    path.AddLine(wall,lip,wall,bottom-radius);
    path.AddArc(wall-2*radius,bottom-2*radius,2*radius,2*radius,0.f,90.f);
    path.AddLine(wall-radius,bottom,-1.f,bottom);
    path.CloseFigure();
}
void clipGlassWindow(HWND hwnd,int w,int h){
    Gdiplus::GraphicsPath path;
    islandPath(path,w/scale,h/scale);
    Gdiplus::Matrix transform;
    transform.Scale(scale,scale);
    path.Transform(&transform);
    Gdiplus::Region region(&path);
    HDC screen=GetDC(nullptr);
    Gdiplus::Graphics graphics(screen);
    HRGN clip=region.GetHRGN(&graphics);
    ReleaseDC(nullptr,screen);
    if(clip && !SetWindowRgn(hwnd,clip,FALSE))DeleteObject(clip);
}
namespace comp = ABI::Windows::UI::Composition;
// Desktop interop and ICompositor3 supplement the older MinGW ABI declarations.
struct DesktopInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateDesktopWindowTarget(HWND,BOOL,IInspectable**)=0;
};
struct HostBrushFactory : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE CreateHostBackdropBrush(IInspectable**)=0;
};
struct GlassBackdrop {
    HWND window{};
    ComPtr<ABI::Windows::System::IDispatcherQueueController> queue;
    ComPtr<comp::ICompositor> compositor;
    ComPtr<comp::ICompositionTarget> target;
    ComPtr<comp::IVisual> visual;
    bool initialize(){
        if(FAILED(CreateDispatcherQueueController({sizeof(DispatcherQueueOptions),DQTYPE_THREAD_CURRENT,DQTAT_COM_NONE},&queue)))return false;
        HSTRING_HEADER header{}; HSTRING name{};
        constexpr wchar_t type[]=L"Windows.UI.Composition.Compositor";
        WindowsCreateStringReference(type,ARRAYSIZE(type)-1,&header,&name);
        ComPtr<IInspectable> instance, desktop, hostBrush;
        ComPtr<DesktopInterop> interop;
        ComPtr<HostBrushFactory> factory;
        ComPtr<comp::ISpriteVisual> sprite;
        ComPtr<comp::ICompositionBrush> brush;
        if(FAILED(RoActivateInstance(name,&instance)) || FAILED(instance.As(&compositor)) ||
           FAILED(instance->QueryInterface(guid(L"{29E691FA-4567-4DCA-B319-D0F207EB6807}"),(void**)interop.GetAddressOf())) ||
           FAILED(instance->QueryInterface(guid(L"{C9DD8EF0-6EB1-4E3C-A658-675D9C64D4AB}"),(void**)factory.GetAddressOf())) ||
           FAILED(factory->CreateHostBackdropBrush(&hostBrush)) || FAILED(hostBrush.As(&brush)))return false;
        window=CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP|WS_EX_TOPMOST|WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW|WS_EX_TRANSPARENT,
            L"STATIC",L"Corner panel glass",WS_POPUP|WS_DISABLED,0,0,1,1,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
        BOOL enabled=TRUE;
        if(!window || FAILED(DwmSetWindowAttribute(window,17,&enabled,sizeof(enabled))) ||
           FAILED(interop->CreateDesktopWindowTarget(window,FALSE,&desktop)) || FAILED(desktop.As(&target)) ||
           FAILED(compositor->CreateSpriteVisual(&sprite)) || FAILED(sprite->put_Brush(brush.Get())) ||
           FAILED(sprite.As(&visual)) || FAILED(target->put_Root(visual.Get())))return false;
        return true;
    }
    void position(HWND above,int w,int h,int y,float opacity){
        if(!visual)return;
        visual->put_Size({float(w),float(h)});
        // Blend 30% of the compositor's live frosted backdrop over the scene.
        visual->put_Opacity(.30f*opacity);
        clipGlassWindow(window,w,h);
        SetWindowPos(window,above,0,y,w,h,SWP_NOACTIVATE|SWP_SHOWWINDOW);
    }
    void close(){
        visual.Reset();target.Reset();compositor.Reset();
        if(window){DestroyWindow(window);window=nullptr;}
        queue.Reset();
    }
} glass;
void paint(HDC dc){
    RECT r;GetClientRect(panel,&r);
    const int w=std::max<LONG>(1,r.right),h=std::max(1,px(height));
    BITMAPINFO info{};info.bmiHeader={sizeof(BITMAPINFOHEADER),w,-h,1,32,BI_RGB};
    void* bits{};HBITMAP dib=CreateDIBSection(dc,&info,DIB_RGB_COLORS,&bits,nullptr,0);
    if(!dib)return;
    HDC buffer=CreateCompatibleDC(dc);
    if(!buffer){DeleteObject(dib);return;}
    HGDIOBJ previous=SelectObject(buffer,dib);
    {
    Gdiplus::Bitmap frame(w,h,w*4,PixelFormat32bppPARGB,static_cast<BYTE*>(bits));
    Gdiplus::Graphics g(&frame);g.Clear(Gdiplus::Color(0,0,0,0));
    g.ScaleTransform(scale,scale);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
    Gdiplus::SolidBrush white(Gdiplus::Color(255,244,244,247));
    // Neutral shading preserves the hue of the live backdrop.
    float right=w/scale, bottom=h/scale;
    Gdiplus::GraphicsPath body;
    islandPath(body,right,bottom);
    Gdiplus::LinearGradientBrush candy(Gdiplus::PointF(0,0),Gdiplus::PointF(0,bottom),
        Gdiplus::Color(102,18,18,18),Gdiplus::Color(141,12,12,12));
    g.FillPath(&candy,&body);
    Gdiplus::LinearGradientBrush reflection(Gdiplus::PointF(0,0),Gdiplus::PointF(right,bottom),
        Gdiplus::Color(24,255,255,255),Gdiplus::Color(0,255,255,255));
    g.FillPath(&reflection,&body);
    Gdiplus::LinearGradientBrush edge(Gdiplus::PointF(0,0),Gdiplus::PointF(0,bottom),
        Gdiplus::Color(82,255,255,255),Gdiplus::Color(147,255,255,255));
    Gdiplus::Pen rim(&edge,.95f);g.DrawPath(&rim,&body);
    if(target){
        Gdiplus::Font font(L"Segoe UI",13,Gdiplus::FontStyleBold,Gdiplus::UnitPixel);
        Gdiplus::StringFormat fmt;fmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        fmt.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);fmt.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        g.DrawString(title.c_str(),-1,&font,Gdiplus::RectF(12,0,std::max(0,buttonStart()-16),height),&fmt,&white);
        const DWORD colors[]={0xffffbd2e,0xff28c840,0xffff5f57};
        const wchar_t* symbols[]={L"−",IsZoomed(target)?L"↙":L"+",L"×"};
        Gdiplus::Font symbolFont(L"Segoe UI",9,Gdiplus::FontStyleBold,Gdiplus::UnitPixel);
        fmt.SetAlignment(Gdiplus::StringAlignmentCenter);
        for(int i=0;i<3;i++){
            float x=buttonStart()+(i+.5f)*18, y=height*.5f;
            float progress=smooth(buttonPhase[i]);
            float diameter=11+3*progress-1.6f*smooth(buttonPress[i]);
            Gdiplus::SolidBrush fill(colors[i]);
            g.FillEllipse(&fill,x-diameter/2,y-diameter/2,diameter,diameter);
            Gdiplus::SolidBrush ink(Gdiplus::Color(BYTE(255*progress),25,23,23));
            g.DrawString(symbols[i],-1,&symbolFont,Gdiplus::RectF(x-9,y-9,18,18),&fmt,&ink);
        }
    }
    for(size_t i=0;i<desks.size();++i){
        const auto& d=desks[i];
        float x=dotStart()+(i+.5f)*dotStep, y=height*.5f;
        float diameter=std::min(dotStep,std::lerp(11.f+smooth(d.hoverPhase),15.f,d.ring));
        float stroke=std::lerp(.9f,1.2f,d.ring);
        Gdiplus::SolidBrush surface(blend(0x392a3b50,0x482f5a7c,d.ring));
        Gdiplus::Pen outline(blend(d.populated?0xaac7deee:0x838faec7,0xd4b9e2ff,d.ring),stroke);
        g.FillEllipse(&surface,x-diameter/2,y-diameter/2,diameter,diameter);
        float span=std::max(0.f,diameter-stroke);
        g.DrawEllipse(&outline,x-span/2,y-span/2,span,span);
    }
    if(marker>=0 && !desks.empty()){
        float x=dotStart()+(marker+.5f)*dotStep;
        Gdiplus::SolidBrush center(0xffe3f4ff);
        float size=std::min(6.5f,dotStep);
        g.FillEllipse(&center,x-size/2,(height-size)/2,size,size);
    }
    g.Flush(Gdiplus::FlushIntentionSync);
    }
    SIZE size{w,h};POINT origin{};
    BLENDFUNCTION alpha{AC_SRC_OVER,0,BYTE(std::lround(255*reveal)),AC_SRC_ALPHA};
    UpdateLayeredWindow(panel,nullptr,nullptr,&size,buffer,&origin,0,&alpha,ULW_ALPHA);
    SelectObject(buffer,previous);DeleteDC(buffer);DeleteObject(dib);
}
INT_PTR CALLBACK renameProc(HWND dlg,UINT msg,WPARAM wp,LPARAM lp){
    if(msg==WM_INITDIALOG){
        SetWindowLongPtrW(dlg,DWLP_USER,lp);
        auto name=reinterpret_cast<wstring*>(lp);
        HWND edit=CreateWindowExW(WS_EX_CLIENTEDGE,L"EDIT",name->c_str(),WS_CHILD|WS_VISIBLE|WS_TABSTOP|ES_AUTOHSCROLL,
            12,12,240,26,dlg,(HMENU)100,nullptr,nullptr);
        CreateWindowW(L"BUTTON",L"OK",WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_DEFPUSHBUTTON,90,48,70,26,dlg,(HMENU)IDOK,nullptr,nullptr);
        CreateWindowW(L"BUTTON",L"Отмена",WS_CHILD|WS_VISIBLE|WS_TABSTOP,170,48,82,26,dlg,(HMENU)IDCANCEL,nullptr,nullptr);
        SetWindowTextW(dlg,L"Имя рабочего стола");SetFocus(edit);SendMessageW(edit,EM_SETSEL,0,-1);
        return FALSE;
    }
    if(msg==WM_COMMAND && LOWORD(wp)==IDOK){
        wchar_t buf[256]{};GetDlgItemTextW(dlg,100,buf,256);
        if(*buf){*reinterpret_cast<wstring*>(GetWindowLongPtrW(dlg,DWLP_USER))=buf;EndDialog(dlg,IDOK);}
        return TRUE;
    }
    if(msg==WM_CLOSE || (msg==WM_COMMAND && LOWORD(wp)==IDCANCEL)){EndDialog(dlg,IDCANCEL);return TRUE;}
    return FALSE;
}
void desktopMenu(size_t index,POINT point){
    if(index>=desks.size() || !manager) return;
    auto entries=desks;auto selected=entries[index];
    auto desk=findDesk(selected.id);if(!desk) return;
    ComPtr<View> view;
    if(target && views && foreground()==target) views->ForWindow(target,&view);
    BOOL pinnedWindow{},pinnedApp{};
    PWSTR rawApp{};wstring app;
    if(view && SUCCEEDED(view->AppId(&rawApp)) && rawApp) app=rawApp;
    CoTaskMemFree(rawApp);
    HMENU menu=CreatePopupMenu();if(!menu)return;
    AppendMenuW(menu,MF_STRING,1,L"Переименовать…");
    if(entries.size()>1) AppendMenuW(menu,MF_STRING,2,L"Удалить рабочий стол");
    AppendMenuW(menu,MF_STRING,3,L"Создать рабочий стол");
    if(view){
        AppendMenuW(menu,MF_SEPARATOR,0,nullptr);
        AppendMenuW(menu,MF_STRING,4,L"Переместить окно сюда");
        HMENU moves=CreatePopupMenu();
        for(size_t i=0;i<entries.size();i++) AppendMenuW(moves,MF_STRING,100+i,entries[i].name.c_str());
        AppendMenuW(menu,MF_POPUP,(UINT_PTR)moves,L"Переместить окно на");
        if(pins && SUCCEEDED(pins->ViewPinned(view.Get(),&pinnedWindow)))
            AppendMenuW(menu,MF_STRING,5,pinnedWindow?L"Открепить окно":L"Показать окно на всех столах");
        if(pins && !app.empty() && SUCCEEDED(pins->AppPinned(app.c_str(),&pinnedApp)))
            AppendMenuW(menu,MF_STRING,6,pinnedApp?L"Открепить приложение":L"Показать приложение на всех столах");
    }
    AppendMenuW(menu,MF_SEPARATOR,0,nullptr);
    AppendMenuW(menu,MF_STRING,7,L"Обои для этого стола…");
    AppendMenuW(menu,MF_STRING,8,L"Обои для всех столов…");
    inMenu=true;
    UINT cmd=TrackPopupMenuEx(menu,TPM_RETURNCMD|TPM_RIGHTBUTTON,point.x,point.y,panel,nullptr);
    DestroyMenu(menu);
    wstring value;
    if(cmd==1){
        struct {DLGTEMPLATE dlg; WORD menu,cls,title;} temp{};
        temp.dlg.style=WS_POPUP|WS_CAPTION|WS_SYSMENU|DS_MODALFRAME|DS_CENTER;
        temp.dlg.cx=190;temp.dlg.cy=66;
        value=selected.name;
        if(DialogBoxIndirectParamW(nullptr,&temp.dlg,panel,renameProc,(LPARAM)&value)!=IDOK) value.clear();
    }
    if(cmd==7 || cmd==8){
        wchar_t path[32768]{};OPENFILENAMEW of{sizeof(of)};
        of.hwndOwner=panel;of.lpstrFile=path;of.nMaxFile=ARRAYSIZE(path);
        of.lpstrFilter=L"Изображения\0*.bmp;*.jpg;*.jpeg;*.png;*.webp\0";of.Flags=OFN_FILEMUSTEXIST|OFN_NOCHANGEDIR;
        if(GetOpenFileNameW(&of)) value=path;
    }
    HRESULT result=S_OK;
    if(!value.empty()){
        HSTRING str{};
        result=WindowsCreateString(value.c_str(),value.size(),&str);
        if(SUCCEEDED(result)){
            if(cmd==1) result=manager->Rename(desk.Get(),str);
            if(cmd==7) result=manager->Wallpaper(desk.Get(),str);
            if(cmd==8) result=manager->WallpaperAll(str);
            WindowsDeleteString(str);
        }
    }
    if(cmd==2 && entries.size()>1){
        auto fallback=findDesk(entries[index?index-1:1].id);
        if(fallback) result=manager->Remove(desk.Get(),fallback.Get());
    }
    if(cmd==3){ComPtr<Desk> created;result=manager->Create(&created);}
    if(cmd==4 && view) result=manager->Move(view.Get(),desk.Get());
    if(cmd>=100 && cmd-100<entries.size() && view){
        auto dest=findDesk(entries[cmd-100].id);if(dest) result=manager->Move(view.Get(),dest.Get());
    }
    if(cmd==5 && view && pins) result=pinnedWindow?pins->UnpinView(view.Get()):pins->PinView(view.Get());
    if(cmd==6 && pins) result=pinnedApp?pins->UnpinApp(app.c_str()):pins->PinApp(app.c_str());
    if(FAILED(result)) MessageBeep(MB_ICONWARNING);
    inMenu=false;
}
void tick(){
    static ULONGLONG nextRefresh=0,previous=0;
    static bool fastTimer=false, wasInside=false;
    static ULONGLONG hoverChangedAt=0;
    static float revealPhase=0;
    constexpr unsigned enterDelayMs=90, leaveDelayMs=220;
    constexpr float openMs=510.f, closeMs=580.f;
    ULONGLONG now=GetTickCount64();
    float elapsed=std::min<ULONGLONG>(now-previous,80); previous=now;
    float ease=1.f-std::exp(-elapsed/72.f);
    if(inMenu)return;
    bool changed=false;
    HWND active=foreground();DWORD pid=0;if(active)GetWindowThreadProcessId(active,&pid);
    if(active!=target || targetPid!=pid){
        target=active;targetPid=pid;title=target?appName(target,pid):L"";changed=true;
    }
    if(now>=nextRefresh){
        GUID previousDesk=current;
        bool hadDesks=!desks.empty();
        if(refreshDesks() && hadDesks && current!=previousDesk){
            openingAfterSwitch=true;
            switchAt=now;
            markerFrom=marker;
            for(size_t i=0;i<desks.size();++i){
                auto& d=desks[i];
                if(!reveal && d.id==previousDesk)markerFrom=float(i);
                d.ringFrom=reveal?d.ring:float(d.id==previousDesk);
            }
        }
        nextRefresh=now+160;changed=true;
    }
    if(changed || !wanted)layout();
    POINT pt;GetCursorPos(&pt);
    bool inside=pt.x>=0 && pt.y>=0 && pt.x<px(std::max(width,wanted)) && pt.y<px(height);
    if(inside!=wasInside){
        wasInside=inside;
        hoverChangedAt=now;
    }
    bool hovered=inside && (revealPhase>0 || now-hoverChangedAt>=enterDelayMs);
    bool linger=!inside && revealPhase>0 && now-hoverChangedAt<leaveDelayMs;
    bool show=(hovered || linger || openingAfterSwitch || now<holdUntil) && (target || !desks.empty());
    bool fast=inside || show || revealPhase>0;
    if(fast!=fastTimer){SetTimer(panel,1,fast?16:65,nullptr);fastTimer=fast;}
    float before=reveal, previousMarker=marker, previousWidth=width;
    // Keep the playhead on the same curve when hover changes mid-transition.
    float motionStep=std::min(elapsed,32.f);
    revealPhase=approach(revealPhase,float(show),motionStep/(show?openMs:closeMs));
    float t=revealPhase;
    reveal=std::clamp(t*t*t*(t*(t*6.f-15.f)+10.f),0.f,1.f);
    if(!width || !reveal) width=wanted;
    width+=(wanted-width)*ease;if(std::abs(wanted-width)<.15f)width=wanted;
    if(openingAfterSwitch && revealPhase==1){
        openingAfterSwitch=false;
        holdUntil=now+320;
    }
    float progress=switchAt?smooth(std::min(1.f,(now-switchAt)/230.f)):1.f;
    for(size_t i=0;i<desks.size();++i){
        auto& d=desks[i];
        bool active=d.id==current;
        d.ring=std::lerp(d.ringFrom,float(active),progress);
        if(active)marker=std::lerp(std::clamp(markerFrom,0.f,float(desks.size()-1)),float(i),progress);
    }
    if(revealPhase==0){if(before){ShowWindow(panel,SW_HIDE);if(glass.window)ShowWindow(glass.window,SW_HIDE);} return;}
    int w=px(width),h=px(height),y=px(height*(reveal-1));
    RECT old{};GetWindowRect(panel,&old);
    if(old.right-old.left!=w || old.bottom-old.top!=h || old.top!=y || !before){
        SetWindowPos(panel,HWND_TOPMOST,0,y,w,h,SWP_NOACTIVATE|SWP_SHOWWINDOW);
        glass.position(panel,w,h,y,reveal);
        clipGlassWindow(panel,w,h);
    }
    if(glass.visual && before!=reveal)glass.visual->put_Opacity(.30f*reveal);
    int previousHover=hover;hover=hit(pt.x,pt.y-y);
    auto animate=[&](float& phase,bool on,float duration){
        float next=approach(phase,float(on),elapsed/duration);
        changed|=phase!=next;phase=next;
    };
    for(int i=0;i<3;++i){
        animate(buttonPhase[i],hover==i,120);
        animate(buttonPress[i],hover==i && pressed==i,70);
    }
    for(size_t i=0;i<desks.size();++i)animate(desks[i].hoverPhase,hover==3+int(i),120);
    if(changed || progress<1 || previousHover!=hover || before!=reveal || previousWidth!=width || previousMarker!=marker) InvalidateRect(panel,nullptr,FALSE);
}
LRESULT CALLBACK proc(HWND w,UINT msg,WPARAM wp,LPARAM lp){
    switch(msg){
    case WM_MOUSEACTIVATE:return MA_NOACTIVATE;
    case WM_ERASEBKGND:return 1;
    case WM_TIMER:tick();return 0;
    case WM_DPICHANGED:scale=HIWORD(wp)/96.f;layout();return 0;
    case WM_PAINT:{PAINTSTRUCT ps;auto dc=BeginPaint(w,&ps);paint(dc);EndPaint(w,&ps);return 0;}
    case WM_LBUTTONDOWN:case WM_RBUTTONDOWN:{
        pressed=hit(GET_X_LPARAM(lp),GET_Y_LPARAM(lp));pressedWindow=target;pressedPid=targetPid;
        if(pressed>=3 && size_t(pressed-3)<desks.size())pressedDesk=desks[pressed-3].id;
        SetCapture(w);return 0;
    }
    case WM_CAPTURECHANGED:pressed=-1;return 0;
    case WM_LBUTTONUP:case WM_RBUTTONUP:{
        int item=pressed;ReleaseCapture();
        if(item<0 || item!=hit(GET_X_LPARAM(lp),GET_Y_LPARAM(lp)))return 0;
        if(item>=3){
            size_t i=item-3;if(i>=desks.size() || desks[i].id!=pressedDesk)return 0;
            if(msg==WM_RBUTTONUP){POINT point;GetCursorPos(&point);desktopMenu(i,point);}
            else if(auto d=findDesk(pressedDesk))manager->Switch(d.Get());
        } else if(msg==WM_LBUTTONUP && foreground()==pressedWindow && target==pressedWindow){
            DWORD pid=0;GetWindowThreadProcessId(target,&pid);
            if(pid && pid==pressedPid){
                UINT command=item==0?SC_MINIMIZE:item==2?SC_CLOSE:IsZoomed(target)?SC_RESTORE:SC_MAXIMIZE;
                PostMessageW(target,WM_SYSCOMMAND,command,0);
            }
        }
        return 0;
    }
    case WM_DESTROY:PostQuitMessage(0);return 0;
    }
    return DefWindowProcW(w,msg,wp,lp);
}
void run(){
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRESULT init=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
    ULONG_PTR token{};Gdiplus::GdiplusStartupInput input;
    if(Gdiplus::GdiplusStartup(&token,&input,nullptr)!=Gdiplus::Ok)return;
    WNDCLASSW cls{};cls.hInstance=GetModuleHandleW(nullptr);cls.lpfnWndProc=proc;
    cls.lpszClassName=panelClass;cls.hCursor=LoadCursorW(nullptr,IDC_ARROW);
    if(RegisterClassW(&cls)){
        panel=CreateWindowExW(WS_EX_TOPMOST|WS_EX_LAYERED|WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW,
            panelClass,L"Corner Window Panel",WS_POPUP,0,0,1,1,nullptr,nullptr,cls.hInstance,nullptr);
        if(panel){
            if(!glass.initialize())glass.close();
            scale=GetDpiForWindow(panel)/96.f;
            SetTimer(panel,1,65,nullptr);
            MSG message;
            while(GetMessageW(&message,nullptr,0,0)>0){TranslateMessage(&message);DispatchMessageW(&message);}
        }
        glass.close();
        UnregisterClassW(panelClass,cls.hInstance);
    }
    publicDesktops.Reset();pins.Reset();views.Reset();manager.Reset();Gdiplus::GdiplusShutdown(token);
    if(SUCCEEDED(init)) CoUninitialize();
}
} // namespace
#ifdef WH_MOD
void WhTool_ModEntryPoint(){run();}
#endif





