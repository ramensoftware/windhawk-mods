// ==WindhawkMod==
// @id              finder-style-explorer-free
// @name            Finder-style Explorer for Windows (Free)
// @description     Light-only Finder-inspired layouts and custom grid, list, columns, gallery and inline rename for Windows 11.
// @version         1.3.0
// @author          Abhay
// @github          https://github.com/abhaypratapsinghsambyal
// @license         MIT
// @include         explorer.exe
// @architecture    amd64
// @compilerOptions -ldwmapi -ld2d1 -ldwrite -lwindowsapp -luser32 -lgdi32 -lshell32 -lshlwapi -lole32 -loleaut32 -lcomctl32 -luxtheme -luuid -ladvapi32 -lmsimg32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Finder-style Explorer for Windows (Free)

The mod stays light even when Windows is dark. This project is unofficial and not affiliated with Apple. The project page, installation notes and updates are available [on GitHub](https://github.com/abhaypratapsinghsambyal/finder-style-explorer-free).

Finder-inspired Explorer 1.3.0 for x64 Windows 11. Developed by Abhay with AI assistance.
- Rename a single filesystem item using F2 or the Rename context menu; Enter saves, Esc or clicking away cancels. Turn off other Explorer mods during live testing.
- Click This PC then double-click a drive, or click C: in Locations.
- No tab strip in Finder mode. Use Ctrl+Tab and Ctrl+Shift+Tab to switch tabs.
- Use the ellipsis or view menu for Centered, Compact or Open dialog layout.
- The dialog layout is an Explorer view. It does not change app-owned file pickers.
- Color tags are per window and last until that window closes or the mod reloads.
- Choose icons, details, path columns or gallery. The panel button toggles file information.
- The file view uses real Explorer items, cached images and Finder-style folder artwork.
- Scroll with two fingers or drag the file and sidebar scrollbars.
- Right-click an item or empty space for Finder commands. More Options opens Shell extensions.
- Drag files onto folders, writable sidebar locations or another Explorer window.
- Open the ellipsis menu and choose Show native Explorer for the address bar and extended file operations.
  Return to Finder restores the custom controls.
- Switch off overlapping caption mods during testing. High contrast, tiny windows
  and folders without a compatible view use native Explorer.
*/
// ==/WindhawkModReadme==

/*
MIT License

Copyright (c) 2026 Abhay

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

// ==WindhawkModSettings==
/*
- layout: centered
  $name: Window layout
  $options:
  - centered: Centered title and search field
  - compact: Compact inline title
  - picker: Open dialog layout
- blur: 62
  $name: Sidebar blur (0 to 100)
  $description: Zero uses an opaque panel. Windows transparency settings and compositor support take priority.
- accent: "#007AFF"
  $name: "Accent in #RRGGBB"
  $description: Used for sidebar icons and file selection tints.
- sidebar: 212
  $name: Sidebar width in logical pixels (166 to 300)
- status: true
  $name: Show bottom item count and icon size slider
- pathbar: false
  $name: Show clickable folder path above the item count
- rows: true
  $name: Alternate list row backgrounds
- selections: true
  $name: Round list selections
- xaml: false
  $name: Use optional WinUI 3 command bar hooks
  $description: Optional extra styling. The new layout hides native bands without private symbols.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <d2d1.h>
#include <dwrite.h>
#include <uxtheme.h>
#include <vsstyle.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <directmanipulation.h>
#undef GetCurrentTime
#undef GetObject
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Microsoft.UI.Content.h>
#include <winrt/Microsoft.UI.Xaml.h>

#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include <utility>
#include <cwctype>

#undef min
#undef max
using std::wstring;
using std::vector;
using winrt::com_ptr;
namespace X = winrt::Microsoft::UI::Xaml;
namespace C = winrt::Windows::UI::Composition;
namespace E = winrt::Windows::Graphics::Effects;
namespace F = winrt::Windows::Foundation;

// Equivalent declarations for the two SDK interop headers absent in llvm-mingw.
// Out parameters carry the ABI pointer of the requested WinRT interface.
struct FxInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetEffectId(GUID*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR, UINT*, UINT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProperty(UINT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSource(UINT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSourceCount(UINT*) = 0;
};
template<> inline constexpr winrt::guid winrt::impl::guid_v<FxInterop>{
    0x2fc57384,0xa068,0x44d7,{0xa3,0x31,0x30,0x98,0x2f,0xcf,0x71,0x77}};
struct DesktopInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateDesktopWindowTarget(HWND, BOOL, void**) = 0;
};
template<> inline constexpr winrt::guid winrt::impl::guid_v<DesktopInterop>{
    0x29e691fa,0x4567,0x4dca,{0xb3,0x19,0xd0,0xf2,0x07,0xeb,0x68,0x07}};

namespace fg {
using Color = unsigned; // RGB, most significant byte first
static constexpr wchar_t kState[] = L"WH.FinderGlass.state." WH_MOD_ID;
static constexpr wchar_t kSkin[] = L"WH.FinderGlass.enabled." WH_MOD_ID;
static UINT msgInit, msgEnd, msgLayout;
static std::atomic_bool stopping{false};
static std::atomic_int calls{0};
static HANDLE quitEvent, resolver;
static HMODULE extensions;
static decltype(&CreateWindowExW) createOriginal;
static decltype(&DwmSetWindowAttribute) dwmOriginal;

struct Call {
    Call() { ++calls; }
    ~Call() { --calls; }
};
enum LayoutKind { Classic=50, Compact, Picker };
struct Options {
    int blur = 62, width = 212, chrome=Classic;
    Color accent = 0x007aff;
    bool status = true, pathbar = false, rows = true, selections = true, xaml = false;
};
static Options opt;
static wstring setting(PCWSTR name) {
    auto str = Wh_GetStringSetting(name);
    if (!str) return {};
    wstring s(str);
    Wh_FreeStringSetting(str);
    return s;
}
static void readOptions() {
    auto chosen=setting(L"layout");
    opt.chrome=chosen==L"compact"?Compact:chosen==L"picker"?Picker:Classic;
    opt.width = std::clamp(Wh_GetIntSetting(L"sidebar"),166,300);
    opt.blur = std::clamp(Wh_GetIntSetting(L"blur"),0,100);
    auto accent = setting(L"accent");
    if (accent.size()==7 && accent[0]==L'#' &&
        std::all_of(accent.begin()+1,accent.end(),[](wchar_t c){return !!iswxdigit(c);}))
        opt.accent = wcstoul(accent.c_str()+1,nullptr,16);
    opt.status = Wh_GetIntSetting(L"status");
    opt.pathbar = Wh_GetIntSetting(L"pathbar");
    opt.rows = Wh_GetIntSetting(L"rows");
    opt.selections = Wh_GetIntSetting(L"selections");
    opt.xaml = Wh_GetIntSetting(L"xaml");
}
static bool personalization(PCWSTR value) {
    DWORD d = 1, n = sizeof d;
    RegGetValueW(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        value,RRF_RT_REG_DWORD,nullptr,&d,&n);
    return d != 0;
}
static bool highContrast() {
    HIGHCONTRASTW hc{sizeof hc};
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof hc,&hc,0) &&
           (hc.dwFlags & HCF_HIGHCONTRASTON);
}
static bool isClass(HWND h, PCWSTR cls) {
    wchar_t buf[128];
    return h && GetClassNameW(h,buf,128) && !_wcsicmp(buf,cls);
}
static bool cabinet(HWND h) {
    DWORD pid = 0;
    return h && GetWindowThreadProcessId(h,&pid) && pid == GetCurrentProcessId() &&
        isClass(h,L"CabinetWClass") && !(GetWindowLongPtrW(h,GWL_STYLE)&WS_CHILD);
}
static bool local(HWND h) {
    return h && GetWindowThreadProcessId(h,nullptr)==GetCurrentThreadId();
}
static RECT inParent(HWND h, HWND p) {
    RECT r{};
    GetWindowRect(h,&r);
    MapWindowPoints(nullptr,p,reinterpret_cast<POINT*>(&r),2);
    return r;
}
static int width(RECT r) {return r.right-r.left;}
static int height(RECT r) {return r.bottom-r.top;}
static int px(int n, UINT dpi) {return MulDiv(n,dpi,96);}
static Color mix(Color a, Color b, float amount) {
    auto channel = [&](int i) {return (unsigned)std::lround(((a>>i)&255)*(1-amount)+((b>>i)&255)*amount);};
    return channel(16)<<16 | channel(8)<<8 | channel(0);
}
static COLORREF cref(Color c) {return RGB(c>>16,(c>>8)&255,c&255);}

// A standard D2D Gaussian blur graph. Composition gets a named source parameter,
// never a screen capture or a bitmap of other windows.
struct Gaussian : winrt::implements<Gaussian,E::IGraphicsEffect,E::IGraphicsEffectSource,FxInterop> {
    float sigma;
    winrt::hstring label{L"SidebarBlur"};
    E::IGraphicsEffectSource source{nullptr};
    Gaussian(float sd, E::IGraphicsEffectSource const& s) : sigma(sd),source(s) {}
    winrt::hstring Name() const {return label;}
    void Name(winrt::hstring const& v) {label=v;}
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* g) noexcept override {
        *g={0x1feb6d69,0x2fe6,0x4ac9,{0x8c,0x58,0x1d,0x7f,0x93,0xe7,0xa6,0xa5}};
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name,UINT* i,UINT* m) noexcept override {
        if (!name || _wcsicmp(name,L"StandardDeviation")) return E_INVALIDARG;
        *i=0; *m=1; return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* n) noexcept override {*n=3;return S_OK;}
    HRESULT STDMETHODCALLTYPE GetProperty(UINT i,void** value) noexcept override try {
        *value=nullptr;
        if (i>2) return E_INVALIDARG;
        auto v=i==0 ? F::PropertyValue::CreateSingle(sigma) : F::PropertyValue::CreateUInt32(1);
        *value=winrt::detach_abi(v.as<F::IPropertyValue>());
        return S_OK;
    } catch (...) {return winrt::to_hresult();}
    HRESULT STDMETHODCALLTYPE GetSource(UINT i,void** s) noexcept override {
        *s=nullptr;
        if (i) return E_INVALIDARG;
        winrt::copy_to_abi(source,*s);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* n) noexcept override {*n=1;return S_OK;}
};
struct Glass {
    C::Compositor comp{nullptr};
    C::Desktop::DesktopWindowTarget target{nullptr};
    void reset() noexcept {
        try {if (target) {target.Root(nullptr); target.Close();}} catch (...) {}
        target=nullptr;
        try {if (comp) comp.Close();} catch (...) {}
        comp=nullptr;
    }
    ~Glass(){reset();}
    bool start(HWND h,UINT dpi) noexcept try {
        if (!opt.blur || !personalization(L"EnableTransparency") ||
            !winrt::Windows::System::DispatcherQueue::GetForCurrentThread()) return false;
        comp=C::Compositor();
        winrt::check_hresult(comp.as<DesktopInterop>()->CreateDesktopWindowTarget(
            h,TRUE,winrt::put_abi(target)));
        auto surface=comp.CreateSpriteVisual();
        auto src=C::CompositionEffectSourceParameter(L"Desktop");
        float radius=std::min(80.f,(3.f+opt.blur*.35f)*dpi/96.f);
        auto effect=winrt::make<Gaussian>(radius,src);
        auto brush=comp.CreateEffectFactory(effect).CreateBrush();
        brush.SetSourceParameter(L"Desktop",comp.CreateHostBackdropBrush());
        surface.Brush(brush);
        surface.RelativeSizeAdjustment({1.f,1.f});
        target.Root(surface);
        return true;
    } catch (...) {
        Wh_Log(L"Composition unavailable (0x%08X), using solid sidebar",winrt::to_hresult().value);
        reset(); return false;
    }
};

// DWM values belong to the frame. Some builds reject reads for attributes 17
// and 34 even when writes work. Use their documented defaults in that case.
// Keep subsequent requests from Explorer for restoration on detach.
struct Attr {
    DWORD key, previous=0, own=0;
    bool live=false;
};
struct Frame {
    Attr attrs[4]{{20},{33},{34},{38}};
    Attr host{17};
    bool writing=false;
    void set(HWND h,Attr& a,DWORD v) {
        if (!a.live && FAILED(DwmGetWindowAttribute(h,a.key,&a.previous,4))) {
            if(a.key==17) a.previous=FALSE;
            else if(a.key==34) a.previous=0xffffffff; // DWMWA_COLOR_DEFAULT
            else return;
        }
        if (SUCCEEDED(dwmOriginal(h,a.key,&v,4))) {a.live=true; a.own=v;}
    }
    void apply(HWND h) {
        writing=true;
        set(h,attrs[0],FALSE);
        set(h,attrs[1],2);          // DWMWCP_ROUND
        set(h,attrs[2],0xfffffffe); // DWMWA_COLOR_NONE
        set(h,attrs[3],opt.blur && personalization(L"EnableTransparency") ? 2 : 1);
        if(opt.blur) set(h,host,TRUE); // DWMWA_USE_HOSTBACKDROPBRUSH
        writing=false;
    }
    void restore(HWND h) {
        writing=true;
        auto revert=[&](Attr& a) {
            if (!a.live) return;
            DWORD current=0;
            if (FAILED(DwmGetWindowAttribute(h,a.key,&current,4)) || current==a.own)
                dwmOriginal(h,a.key,&a.previous,4);
            a.live=false;
        };
        for(auto& a:attrs) revert(a);
        revert(host);
        writing=false;
    }
};

struct Change {
    winrt::weak_ref<X::FrameworkElement> element;
    X::DependencyProperty property{nullptr};
    F::IInspectable original{nullptr}, written{nullptr};
    bool clear=false;
    void restore() noexcept try {
        auto e=element.get();
        if (!e) return;
        auto current=e.GetValue(property);
        bool same=false;
        if (property==X::UIElement::OpacityProperty())
            same=winrt::unbox_value<double>(current)==0.;
        else if(property==X::UIElement::IsHitTestVisibleProperty())
            same=!winrt::unbox_value<bool>(current);
        else same=winrt::unbox_value<X::ElementTheme>(current)==winrt::unbox_value<X::ElementTheme>(written);
        if (!same) return;
        if(clear) e.ClearValue(property);
        else e.SetValue(property,original);
    } catch (...) {}
};
struct XamlEdits {
    vector<Change> changes;
    vector<winrt::weak_ref<X::XamlRoot>> roots;
    void undo() noexcept {
        for (auto it=changes.rbegin(); it!=changes.rend(); ++it) it->restore();
        changes.clear();
    }
    template<class T> void update(X::FrameworkElement const& e,X::DependencyProperty const& p,T val) {
        if (changes.size()>=96 || winrt::unbox_value<T>(e.GetValue(p))==val) return;
        auto old=e.ReadLocalValue(p);
        bool clear=(old==X::DependencyProperty::UnsetValue());
        // A binding expression cannot safely be assigned back as a local value.
        if (!clear && !old.try_as<F::IPropertyValue>()) return;
        for(auto& c:changes) if(c.property==p && c.element.get()==e) return;
        auto boxed=winrt::box_value(val);
        changes.push_back({winrt::make_weak(e),p,old,boxed,clear});
        try {e.SetValue(p,boxed);} catch(...) {changes.pop_back();throw;}
    }
    void inspect(X::DependencyObject const& obj,int depth,int& budget) noexcept try {
        if(!obj || depth>42 || --budget<0) return;
        if(auto e=obj.try_as<X::FrameworkElement>()) {
            auto name=winrt::get_class_name(e);
            std::wstring_view type=name;
            bool command=type==L"FileExplorerExtensions.CommandBarControl" ||
                         type==L"FileExplorerExtensions.CommandBarControl_Wave1";
            bool nav=type==L"FileExplorerExtensions.NavigationBarControl";
            if (command || nav) {
                update(e,X::FrameworkElement::RequestedThemeProperty(),X::ElementTheme::Light);
                if (command) {
                    update(e,X::UIElement::OpacityProperty(),0.);
                    update(e,X::UIElement::IsHitTestVisibleProperty(),false);
                }
                return;
            }
        }
        using V=X::Media::VisualTreeHelper;
        int n=V::GetChildrenCount(obj);
        for(int i=0;i<n && budget>0;i++) inspect(V::GetChild(obj,i),depth+1,budget);
    } catch (...) {}
    void rescan() noexcept {
        std::erase_if(changes,[](auto const& c){return !c.element.get();});
        std::erase_if(roots,[](auto const& r){return !r.get();});
        for (auto& weak:roots) try {
            int budget=1100;
            if(auto root=weak.get()) inspect(root.Content(),0,budget);
        } catch (...) {}
    }
};

enum Part { Side, Bar, Bottom, Return, Body, PaneCount };
enum Action {
    None=0, Close=1, Minimize, Zoom, Back, Next, Icons, Details, List, Thumb,
    More, Search, Path, Native, Up, Refresh, PreviousTab, NextTab, NewTab,
    Preview, Smaller, Bigger, CloseTab, ViewMenu, Arrange, Tag, Share, Scale, NewFolder, Cancel, Open,
    SortName, SortDate, SortSize, SortKind, PathBar=54, ToPC, SystemDisk, ApplyTag=60, Place=100, Parent=500, Ancestor=700, FileBase=100000
};
struct Hit {RECT r;int id;};
struct PlaceInfo {wstring label,glyph,path;};
struct Rail {
    RECT bounds{};
    int head=0,length=0;
    bool dragging=false,hover=false;
    int anchor=0;
    int travel() const {return bounds.bottom-bounds.top-length;}
};
struct Pane {
    HWND hwnd{};
    vector<Hit> hits;
    int hot=0,pressed=0,drop=0;
    Rail rail;
    int fraction=0;
    bool registered=false;
};

struct Pixels { int w=0,h=0;vector<DWORD> argb; };
struct Entry {
    int index=-1;
    wstring label,path,kind,size,date,ext;
    bool folder=false,drive=false,selected=false;
    com_ptr<IShellItem> shell;
    std::shared_ptr<Pixels> pixels;
};
struct Page {
    int columns=1,visible=1,first=0,limit=0,step=30,cut=0;
    int start=0,top=0,span=0,available=0,preview=0;
    vector<Entry> entries;
    vector<PlaceInfo> ancestors;
    int count=0;
};
struct Hidden {HWND h{}; bool visible=false; bool otherThread=false;};
// One independent Direct Manipulation viewport per Finder pane. Only vertical
// translation is enabled. No scaling is converted into scroll distance.
struct Pad {
    com_ptr<IDirectManipulationManager> manager;
    com_ptr<IDirectManipulationViewport> viewport;
    com_ptr<IDirectManipulationUpdateManager> updates;
    com_ptr<IDirectManipulationContent> content;
    HWND window{};
    UINT_PTR timer{};
    ULONGLONG last{};
    float previous=0;
    double residual=0;
    bool tried=false;
    void stopTimer() {
        if(timer)KillTimer(window,std::exchange(timer,0));
    }
    void close() {
        stopTimer();
        if(viewport){viewport->Stop();viewport->Disable();viewport->Abandon();}
        if(manager && window)manager->Deactivate(window);
        content=nullptr;viewport=nullptr;updates=nullptr;manager=nullptr;
        window=nullptr;tried=false;residual=0;
    }
    bool init(HWND h) {
        if(tried)return !!content;
        tried=true;
        constexpr CLSID cls={0x54e211b6,0x3650,0x4f75,{0x83,0x34,0xfa,0x35,0x95,0x98,0xe1,0xc5}};
        auto config=DIRECTMANIPULATION_CONFIGURATION(
            DIRECTMANIPULATION_CONFIGURATION_INTERACTION |
            DIRECTMANIPULATION_CONFIGURATION_TRANSLATION_Y |
            DIRECTMANIPULATION_CONFIGURATION_TRANSLATION_INERTIA);
        RECT view{0,0,4096,4096},extent{0,-1000000,4096,1000000};
        window=h;
        HRESULT hr;
        if(FAILED(hr=CoCreateInstance(cls,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(manager.put()))) ||
           FAILED(hr=manager->GetUpdateManager(IID_PPV_ARGS(updates.put()))) ||
           FAILED(hr=manager->CreateViewport(nullptr,h,IID_PPV_ARGS(viewport.put()))) ||
           FAILED(hr=viewport->ActivateConfiguration(config)) ||
           FAILED(hr=viewport->SetViewportOptions(DIRECTMANIPULATION_VIEWPORT_OPTIONS_MANUALUPDATE)) ||
           FAILED(hr=viewport->SetViewportRect(&view)) ||
           FAILED(hr=viewport->GetPrimaryContent(IID_PPV_ARGS(content.put()))) ||
           FAILED(hr=content->SetContentRect(&extent)) ||
           FAILED(hr=manager->Activate(h)) || FAILED(hr=viewport->Enable())) {
            Wh_Log(L"Touchpad fallback to Windows wheel delivery (%08X)",hr);
            close();tried=true;return false;
        }
        updates->Update(nullptr);
        return true;
    }
    float y() {
        float values[6]{};
        if(!content || FAILED(content->GetContentTransform(values,6)) || !std::isfinite(values[5]))return previous;
        return values[5];
    }
    bool contact(UINT32 pointer) {
        if(!content)return false;
        bool pending=timer!=0;
        previous=y();last=GetTickCount64();
        if(!timer)timer=SetTimer(window,UINT_PTR(this),12,nullptr);
        if(!timer)return false;
        if(FAILED(viewport->SetContact(pointer))){
            if(!pending)stopTimer();
            return false;
        }
        return true;
    }
    int pixels(float now,UINT dpi) {
        residual+=(previous-now)*96.0/std::max(1u,dpi);
        previous=now;
        int whole=int(std::trunc(residual));residual-=whole;
        return whole;
    }
};
struct State {
    HWND hwnd{},backing{},view{},items{},lastFocus{},edit{};
    HFONT editFont{},renameFont{};
    HWND renameEdit{},renameTab{};
    com_ptr<IShellItem> renameItem;
    wstring renamePath,renameFolder;
    int renameIndex=-1;
    RECT renameRect{};
    bool searchOpen=false;
    Pane panes[PaneCount]{};
    Frame frame;
    XamlEdits xaml;
    Glass glass;
    vector<PlaceInfo> places;
    int chrome=opt.chrome,tabCount=1;
    vector<wstring> tags[4];
    int scroll=0,maxScroll=0;
    UINT dpi=96;
    UINT_PTR timer=0;
    int files=-1,selected=0;
    vector<Hidden> bands;
    Page page;
    RECT lastBody{};
    POINT clickPoint{};
    int focus=-1,offsetY=0,tile=62,style=Icons,clickIndex=-1;
    int panPart=-1,panY=0;
    Pad bodyPad,sidePad;
    Pad& pad(int part){return part==Side?sidePad:bodyPad;}
    vector<HWND> wheelClients;
    bool scrollOnly=false,ole=false,dragging=false,waitSelect=false;
    HWND popup{};
    int armed=-1;
    POINT press{};
    com_ptr<IShellItem> dragItem;
    DWORD clickTime=0;
    HWND current{};
    wstring folder;
    com_ptr<IShellItem> lastItem;
    com_ptr<IContextMenu2> menu2;
    com_ptr<IContextMenu3> menu3;
    bool preview=false,reload=true,pathBar=opt.pathbar;
    bool active=false,native=false,dead=false, busy=false, queued=false;
    bool inMenu=false, glassOn=false, themeDirty=true, scan=true, logged=false;
    bool focused=true;
    unsigned ticks=0;
    wstring title,path;
    State(HWND h):hwnd(h){}
    ~State() {if(editFont) DeleteObject(editFont);if(renameFont) DeleteObject(renameFont);}
    int u(int v) const {return px(v,dpi);}
    void redraw(int i) {if(panes[i].hwnd) InvalidateRect(panes[i].hwnd,nullptr,FALSE);}
    void redrawAll() {for(int i=0;i<PaneCount;i++) redraw(i);}
    void schedule() {
        if(!queued && !dead) queued=PostMessageW(hwnd,msgLayout,0,0)!=0;
    }
};
using Ref=std::shared_ptr<State>;
static Ref lookup(HWND h) {
    if(!local(h)) return {};
    auto p=static_cast<Ref*>(GetPropW(h,kState));
    return p ? *p : Ref{};
}
static LRESULT CALLBACK renameProc(HWND,UINT,WPARAM,LPARAM,UINT_PTR,DWORD_PTR);
static void cancelRename(State& s,bool focus=false) {
    HWND h=std::exchange(s.renameEdit,nullptr);
    if(!h)return;
    s.renameItem=nullptr;s.renamePath.clear();s.renameFolder.clear();s.renameTab=nullptr;
    s.renameIndex=-1;s.renameRect={};
    RemoveWindowSubclass(h,renameProc,1);
    if(IsWindow(h))DestroyWindow(h);
    if(s.renameFont)DeleteObject(std::exchange(s.renameFont,nullptr));
    if(focus && s.active && !s.dead && s.panes[Body].hwnd)SetFocus(s.panes[Body].hwnd);
    if(!s.dead)s.redraw(Body);
}
static HRESULT WINAPI setDwm(HWND h,DWORD key,LPCVOID ptr,DWORD n) {
    if ((key==17 || key==20 || key==33 || key==34 || key==38) && n==4 && ptr &&
        !stopping && GetPropW(h,kSkin) && local(h)) {
        auto s=lookup(h);
        if(s && s->active && !s->frame.writing) {
            if(key==17 && s->frame.host.live) {
                memcpy(&s->frame.host.previous,ptr,4);
                DWORD v=s->frame.host.own;
                return dwmOriginal(h,key,&v,4);
            }
            for(auto& a:s->frame.attrs) if(a.key==key && a.live) {
                memcpy(&a.previous,ptr,4);
                DWORD v=a.own;
                return dwmOriginal(h,key,&v,4);
            }
        }
    }
    return dwmOriginal(h,key,ptr,n);
}
static wstring known(REFKNOWNFOLDERID id) {
    PWSTR path=nullptr;
    wstring out;
    if(SUCCEEDED(SHGetKnownFolderPath(id,KF_FLAG_DONT_VERIFY,nullptr,&path))) {
        out=path; CoTaskMemFree(path);
    }
    return out;
}
static constexpr Color tagColors[]{0xff3b30,0xffbf00,0x28bd42,0x0084ff};
static constexpr PCWSTR tagNames[]{L"Red",L"Yellow",L"Green",L"Blue"};
static void loadPlaces(State& s) {
    auto& p=s.places;
    p.clear();s.scroll=0;
    auto folder=[&](PCWSTR name,PCWSTR glyph,REFKNOWNFOLDERID id) {
        auto path=known(id);if(!path.empty()) p.push_back({name,glyph,path});
    };
    if(s.chrome==Classic) p.push_back({L"Favorites",{},{}});
    if(s.chrome!=Picker) {
        folder(L"Recents",L"\uE81C",FOLDERID_Recent);
        folder(L"Shared",L"\uE716",FOLDERID_Public);
    }
    p.push_back({s.chrome==Classic?L"Spaces":L"Favourites",{},{}});
    if(s.chrome==Picker) {
        folder(L"Downloads",L"\uE896",FOLDERID_Downloads);
        folder(L"Documents",L"\uE8A5",FOLDERID_Documents);
        folder(L"Home",L"\uE8B7",FOLDERID_Profile);
    }
    p.push_back({L"Applications",L"\uECAA",L"shell:AppsFolder"});
    if(s.chrome!=Picker) {
        folder(L"Documents",L"\uE8A5",FOLDERID_Documents);
        folder(L"Music",L"\uE8D6",FOLDERID_Music);
    }
    folder(L"Pictures",L"\uE91B",FOLDERID_Pictures);
    if(s.chrome!=Picker) {
        folder(L"Videos",L"\uE8B2",FOLDERID_Videos);
        folder(L"Home",L"\uE8B7",FOLDERID_Profile);
        folder(L"Downloads",L"\uE896",FOLDERID_Downloads);
        folder(L"Desktop",L"\uE7F4",FOLDERID_Desktop);
        p.push_back({L"Tags",{},{}});
        for(int i=0;i<4;i++)p.push_back({tagNames[i],{},L"tag:"+std::to_wstring(i)});
    }
    p.push_back({L"Locations",{},{}});
    p.push_back({L"This PC",L"\uE770",L"shell:MyComputerFolder"});
    DWORD mask=GetLogicalDrives();
    for(int i=0;i<26;i++) if(mask&(1u<<i)) {
        wstring root=L"A:\\";root[0]+=i;
        auto t=GetDriveTypeW(root.c_str());
        if(t==DRIVE_FIXED || t==DRIVE_REMOVABLE) p.push_back({root.substr(0,2),L"\uEDA2",root});
    }
    wchar_t cloud[1024]{};
    auto size=GetEnvironmentVariableW(L"OneDrive",cloud,1024);
    if(size && size<1024) p.push_back({L"OneDrive",L"\uE753",cloud});
    auto profile=known(FOLDERID_Profile);
    if(!profile.empty()) {
        auto icloud=profile+L"\\iCloudDrive";
        if(GetFileAttributesW(icloud.c_str())!=INVALID_FILE_ATTRIBUTES)
            p.push_back({L"iCloud Drive",L"\uE753",icloud});
    }
    p.push_back({L"Network",L"\uE968",L"shell:NetworkPlacesFolder"});
    p.push_back({L"Trash",L"\uE74D",L"shell:RecycleBinFolder"});
}
static float searchSpan(const State& s,float w) {
    if(s.searchOpen) return std::min(218.f,w-(s.chrome==Picker?104.f:151.f));
    if(s.chrome==Picker) return std::clamp(w*.27f,80.f,196.f);
    return s.chrome==Classic && w>525?std::clamp(w*.205f,110.f,180.f):36.f;
}
static HWND activeTab(HWND h) {
    HWND tab=nullptr;
    while((tab=FindWindowExW(h,tab,L"ShellTabWindowClass",nullptr))) {
        if (IsWindowVisible(tab) && local(tab)) return tab;
    }
    return nullptr;
}
// ShellTabWindowClass returns a borrowed IShellBrowser. This private message is
// used only on the tab's owner thread. A missing response leaves Explorer alone.
static com_ptr<IShellBrowser> browser(HWND tab) {
    com_ptr<IShellBrowser> b;
    if(local(tab) && isClass(tab,L"ShellTabWindowClass"))
        b.copy_from(reinterpret_cast<IShellBrowser*>(SendMessageW(tab,WM_USER+7,0,0)));
    return b;
}
static com_ptr<IFolderView2> getFolder(HWND tab) {
    com_ptr<IShellView> v;
    auto b=browser(tab);
    if (b && SUCCEEDED(b->QueryActiveShellView(v.put())) && v) return v.try_as<IFolderView2>();
    return {};
}
static wstring displayName(IShellItem* item,SIGDN kind) {
    PWSTR p=nullptr;
    wstring result;
    if(item && SUCCEEDED(item->GetDisplayName(kind,&p)) && p) {result=p;CoTaskMemFree(p);}
    return result;
}
static wstring formatSize(ULONGLONG n) {
    wchar_t buf[60]{};
    StrFormatByteSizeW((LONGLONG)n,buf,60);
    return buf;
}
static std::shared_ptr<Pixels> thumbnail(IShellItem* item,int wanted) {
    // Request cached pixels only. Never invoke a thumbnail extractor on the UI thread.
    com_ptr<IShellItemImageFactory> f;
    if(FAILED(item->QueryInterface(IID_PPV_ARGS(f.put())))) return {};
    HBITMAP b=nullptr;
    if(FAILED(f->GetImage({wanted,wanted},(SIIGBF)(SIIGBF_INCACHEONLY|SIIGBF_BIGGERSIZEOK),&b)) || !b) return {};
    struct Owner {HBITMAP handle; ~Owner(){DeleteObject(handle);}} owner{b};
    BITMAP info{};
    if(!GetObjectW(b,sizeof info,&info) || info.bmWidth<=0 || info.bmHeight<=0 ||
        info.bmWidth>512 || info.bmHeight>512) return {};
    auto image=std::make_shared<Pixels>();
    image->w=info.bmWidth;image->h=info.bmHeight;
    image->argb.resize(image->w*image->h);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);bi.bmiHeader.biWidth=image->w;bi.bmiHeader.biHeight=-image->h;
    bi.bmiHeader.biPlanes=1;bi.bmiHeader.biBitCount=32;
    HDC dc=GetDC(nullptr);
    int read=GetDIBits(dc,b,0,image->h,image->argb.data(),&bi,DIB_RGB_COLORS);
    ReleaseDC(nullptr,dc);
    if(read!=image->h) return {};
    if(std::none_of(image->argb.begin(),image->argb.end(),[](DWORD v){return v>>24;}))
        for(auto& c:image->argb)c|=0xff000000;
    return image;
}
static bool diskRoot(const wstring& p) {
    return p.size()==3 && iswalpha(p[0]) && p[1]==L':' && p[2]==L'\\';
}
static Entry describe(IFolderView2* f,int index,bool large,bool info) {
    Entry e;
    e.index=index;
    if(FAILED(f->GetItem(index,IID_PPV_ARGS(e.shell.put()))) || !e.shell) return e;
    e.label=displayName(e.shell.get(),SIGDN_NORMALDISPLAY);
    e.path=displayName(e.shell.get(),SIGDN_FILESYSPATH);
    SFGAOF attr=0;
    e.shell->GetAttributes(SFGAO_FOLDER|SFGAO_STREAM|SFGAO_LINK,&attr);
    e.drive=diskRoot(e.path);
    e.folder=e.drive || ((attr&SFGAO_FOLDER) && !(attr&(SFGAO_STREAM|SFGAO_LINK)));
    PITEMID_CHILD child=nullptr;
    if(SUCCEEDED(f->Item(index,&child)) && child) {
        DWORD flags=0;
        if(SUCCEEDED(f->GetSelectionState(child,&flags))) e.selected=(flags&SVSI_SELECT)!=0;
        CoTaskMemFree(child);
    }
    if(e.drive) {
        e.kind=L"Volume";
        if(GetDriveTypeW(e.path.c_str())==DRIVE_FIXED) {
            ULARGE_INTEGER free{},total{};
            if(GetDiskFreeSpaceExW(e.path.c_str(),&free,&total,nullptr))
                e.size=formatSize(free.QuadPart)+L" free";
        }
    } else if(e.folder) e.kind=L"Folder";
    else {
        auto dot=e.label.find_last_of(L'.');
        const auto& full=e.path.empty()?e.label:e.path;
        auto suffix=full.find_last_of(L'.');
        if(suffix!=wstring::npos && suffix+1<full.size() && full.size()-suffix<=8) {
            e.ext=full.substr(suffix+1);
            if(e.ext.find_first_of(L"\\/")!=wstring::npos) e.ext.clear();
            for(auto& c:e.ext) c=towupper(c);
            if(dot==wstring::npos && !e.ext.empty() && e.ext!=L"LNK" && e.ext!=L"URL")
                e.label+=full.substr(suffix);
        }
        e.kind=e.ext.empty()?L"Document":e.ext+L" file";
        e.pixels=thumbnail(e.shell.get(),large?256:64);
    }
    if(info && !e.drive && !e.path.empty() && e.path.size()>2 &&
       e.path[1]==L':' && GetDriveTypeW(e.path.substr(0,3).c_str())==DRIVE_FIXED) {
        WIN32_FILE_ATTRIBUTE_DATA data{};
        if(GetFileAttributesExW(e.path.c_str(),GetFileExInfoStandard,&data)) {
            if(!e.folder) e.size=formatSize((ULONGLONG(data.nFileSizeHigh)<<32)|data.nFileSizeLow);
            SYSTEMTIME time{},here{};
            wchar_t date[60]{};
            if(FileTimeToSystemTime(&data.ftLastWriteTime,&time) &&
               SystemTimeToTzSpecificLocalTime(nullptr,&time,&here) &&
               GetDateFormatW(LOCALE_USER_DEFAULT,DATE_SHORTDATE,&here,nullptr,date,60))
                e.date=date;
        }
    }
    return e;
}
static void geometry(State& s,Page& pg,int w,int h) {
    pg.count=std::max(0,s.files);
    pg.preview=(s.preview || s.style==List || s.style==Thumb) && w>=520?
               std::min(w/3,274):0;
    pg.start=s.style==List && w>=580 ? std::min(w/4,184):0;
    pg.span=std::max(w-pg.preview-pg.start,100);
    bool grid=s.style==Icons || s.style==Thumb;
    int card=s.style==Thumb?172:std::clamp(s.tile+(s.chrome==Picker?56:68),98,172);
    pg.columns=grid?std::max(1,(pg.span-16)/card):1;
    pg.step=grid?(s.style==Thumb?174:s.tile+(s.chrome==Picker?68:77)):30;
    pg.top=grid?(s.chrome==Picker?18:9):s.style==Details?34:10;
    pg.available=std::max(1,h-pg.top);
    // Scrolling is in logical pixels, including partial rows at both edges.
    auto rows=(int)((static_cast<long long>(pg.count)+pg.columns-1)/pg.columns);
    pg.limit=int(std::clamp<long long>(1LL*rows*pg.step-pg.available,0,INT_MAX));
    s.offsetY=std::clamp(s.offsetY,0,pg.limit);
    pg.cut=s.offsetY%pg.step;
    pg.first=s.offsetY/pg.step*pg.columns;
    pg.visible=std::max(1,(pg.available+pg.cut+pg.step-1)/pg.step);
}
static void populate(State& s,IFolderView2* f) {
    RECT r{};GetClientRect(s.panes[Body].hwnd,&r);
    Page next;
    geometry(s,next,MulDiv(width(r),96,s.dpi),MulDiv(height(r),96,s.dpi));
    if(next.start || s.pathBar) {
        wstring path=s.path;
        while(!path.empty() && next.ancestors.size()<16) {
            auto slash=path.find_last_of(L'\\');
            bool root=PathIsRootW(path.c_str());
            wstring label=root?path:path.substr(slash==wstring::npos?0:slash+1);
            next.ancestors.push_back({label,{},path});
            if(root || slash==wstring::npos || slash<2) break;
            path.resize(slash==2 && path[1]==L':'?3:slash);
        }
        next.ancestors.push_back({L"This PC",{},L"shell:MyComputerFolder"});
        std::reverse(next.ancestors.begin(),next.ancestors.end());
    }
    int end=std::min(next.count,next.first+std::min(320,next.visible*next.columns));
    for(int i=next.first;i<end && !s.dead;i++) {
        int old=i-s.page.first;
        bool reuse=s.scrollOnly && s.page.count==next.count &&
            old>=0 && size_t(old)<s.page.entries.size() && s.page.entries[old].index==i;
        auto e=reuse?s.page.entries[old]:describe(f,i,s.style==Thumb,s.style==Details || next.preview);
        if(e.selected && (s.focus<0 || s.selected==1)) s.focus=i;
        next.entries.push_back(std::move(e));
    }
    if(s.dead || !s.active) return;
    if(s.renameEdit) {
        const int off=s.renameIndex-next.first;
        bool same=off>=0 && size_t(off)<next.entries.size() &&
            next.entries[off].path==s.renamePath && next.entries[off].selected &&
            next.first==s.page.first && next.cut==s.page.cut && next.columns==s.page.columns &&
            next.start==s.page.start && next.span==s.page.span && next.step==s.page.step &&
            next.top==s.page.top;
        if(!same)cancelRename(s);
    }
    s.scrollOnly=false;s.page=std::move(next);
    s.redraw(Body);
    if(s.pathBar) s.redraw(Bottom);
}
static void syncInfo(State& s,HWND tab) {
    auto f=getFolder(tab);
    if(!f) {s.files=-1;return;}
    int count=-1,selected=0;
    if(FAILED(f->ItemCount(SVGIO_ALLVIEW,&count)) || count<0) {s.files=-1;return;}
    f->ItemCount(SVGIO_SELECTION,&selected);
    com_ptr<IPersistFolder2> pf;
    wstring path,title,folder;
    if(SUCCEEDED(f->GetFolder(IID_PPV_ARGS(pf.put()))) && pf) {
        PIDLIST_ABSOLUTE id=nullptr;
        if(SUCCEEDED(pf->GetCurFolder(&id)) && id) {
            auto name=[&](SIGDN type) {
                PWSTR str=nullptr;wstring value;
                if(SUCCEEDED(SHGetNameFromIDList(id,type,&str)) && str) {value=str;CoTaskMemFree(str);}
                return value;
            };
            path=name(SIGDN_FILESYSPATH);title=name(SIGDN_NORMALDISPLAY);
            folder=path.empty()?name(SIGDN_DESKTOPABSOLUTEPARSING):path;
            CoTaskMemFree(id);
        }
    }
    if(title.empty()) {wchar_t buf[512]{};GetWindowTextW(s.hwnd,buf,512);title=buf;}
    bool moved=tab!=s.current || folder!=s.folder || title!=s.title;
    bool update=moved || s.files!=count || s.selected!=selected;
    if(moved) {
        cancelRename(s);
        s.panes[Body].fraction=0;
        s.offsetY=0;s.focus=-1;s.clickIndex=-1;
        s.page=Page{};
        s.title=title;s.path=path;s.folder=folder;
        s.scan=true;s.redrawAll();
    }
    if(update) {s.scrollOnly=false;s.files=count;s.selected=selected;s.reload=true;s.redraw(Bottom);}
    if(s.focus>=count) s.focus=-1;
    s.tabCount=0;
    for(HWND t=GetWindow(s.hwnd,GW_CHILD);t;t=GetWindow(t,GW_HWNDNEXT))
        if(isClass(t,L"ShellTabWindowClass")) ++s.tabCount;
    s.current=tab;
}
static void refresh(State& s) {
    if(s.dead) return;
    s.scrollOnly=false;s.reload=true;s.schedule();
}
static bool openPidl(State& s,PCIDLIST_ABSOLUTE id,UINT flags) {
    auto b=browser(activeTab(s.hwnd));
    if(!b || s.dead) return false;
    HRESULT hr=b->BrowseObject(id,flags|SBSP_SAMEBROWSER);
    if(FAILED(hr) && id && flags==SBSP_ABSOLUTE && !s.dead)
        hr=b->BrowseObject(id,SBSP_ABSOLUTE|SBSP_SAMEBROWSER|SBSP_EXPLOREMODE);
    if(FAILED(hr)) Wh_Log(L"Shell navigation declined: %08X",hr);
    if(SUCCEEDED(hr)) refresh(s);
    return SUCCEEDED(hr);
}
static bool browse(State& s,PCWSTR path,UINT flags=SBSP_ABSOLUTE) {
    if(!path) return openPidl(s,nullptr,flags);
    wstring dest(path);
    if(dest.size()==2 && iswalpha(dest[0]) && dest[1]==L':') dest+=L'\\';
    PIDLIST_ABSOLUTE id=nullptr;
    HRESULT hr=SHParseDisplayName(dest.c_str(),nullptr,&id,0,nullptr);
    bool ok=SUCCEEDED(hr) && id && openPidl(s,id,flags);
    CoTaskMemFree(id);
    if(!ok && diskRoot(dest) && !s.dead) {
        // A real drive root is safe to pass to the shell's folder verb.
        ok=(INT_PTR)ShellExecuteW(s.hwnd,L"explore",dest.c_str(),nullptr,nullptr,SW_SHOWNORMAL)>32;
    }
    return ok;
}

struct Canvas {
    State& s; Pane& p;
    float w,h,k;
    com_ptr<ID2D1DCRenderTarget> rt;
    com_ptr<ID2D1SolidColorBrush> brush;
    com_ptr<IDWriteFactory> write;
    com_ptr<IDWriteTextFormat> fonts[7];
    Color paper,ink,sub,line,pill,side,accent;
    Canvas(State& st,int index,int x,int y,HDC dc):s(st),p(s.panes[index]),k(s.dpi/96.f) {
        w=x/k; h=y/k;
        paper=0xffffff; ink=0x27272a;
        sub=0x6b6b72; line=0xdfdfe1;
        pill=0xfafafa; side=0xefeff0; accent=opt.accent;
        com_ptr<ID2D1Factory> factory;
        winrt::check_hresult(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,factory.put()));
        auto props=D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED),s.dpi,s.dpi);
        winrt::check_hresult(factory->CreateDCRenderTarget(&props,rt.put()));
        RECT area{0,0,x,y};
        winrt::check_hresult(rt->BindDC(dc,&area));
        winrt::check_hresult(rt->CreateSolidColorBrush(D2D1::ColorF(0u),brush.put()));
        winrt::check_hresult(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(write.put())));
        rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        p.hits.clear();
    }
    ID2D1SolidColorBrush* color(Color c,float alpha=1) {
        brush->SetColor(D2D1::ColorF(c,alpha));return brush.get();
    }
    void fill(float x,float y,float a,float b,float radius,Color c,float alpha=1) {
        if(a<=0 || b<=0) return;
        rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x,y,x+a,y+b),radius,radius),color(c,alpha));
    }
    void stroke(float x,float y,float a,float b,float r,Color c,float t=1) {
        rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(x,y,x+a,y+b),r,r),color(c),t);
    }
    void segment(float x,float y,float a,float b,Color c,float t=1) {
        rt->DrawLine({x,y},{a,b},color(c),t);
    }
    void circle(float x,float y,float r,Color c) {
        rt->FillEllipse({{x,y},r,r},color(c));
    }
    void text(const wstring& str,float x,float y,float a,float b,int f,Color c,bool center=false) {
        if(a<=1 || str.empty()) return;
        auto& fmt=fonts[f];
        if(!fmt) {
            float sizes[]{14,15,12,12,18,16};
            winrt::check_hresult(write->CreateTextFormat(f>=4?L"Segoe Fluent Icons":L"Segoe UI Variable Text",
                nullptr,f==1 || f==2 ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,sizes[f],L"en-US",fmt.put()));
            fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            DWRITE_TRIMMING tr{DWRITE_TRIMMING_GRANULARITY_CHARACTER,0,0};
            com_ptr<IDWriteInlineObject> dots;
            if(SUCCEEDED(write->CreateEllipsisTrimmingSign(fmt.get(),dots.put()))) fmt->SetTrimming(&tr,dots.get());
        }
        fmt->SetTextAlignment(center ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_LEADING);
        rt->DrawText(str.c_str(),UINT32(str.size()),fmt.get(),D2D1::RectF(x,y,x+a,y+b),
                     color(c),D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
    void hit(int id,float x,float y,float a,float b) {
        auto toPx=[&](float v){return LONG(std::lround(v*k));};
        p.hits.push_back({{toPx(x),toPx(y),toPx(x+a),toPx(y+b)},id});
    }
    void capsule(float x,float y,float a,float b) {
        fill(x,y+1,a,b,b/2,0,.065f);
        fill(x,y,a,b,b/2,pill);
        stroke(x+.5f,y+.5f,a-1,b-1,(b-1)/2,mix(line,pill,.28f));
        segment(x+14,y+1,x+a-14,y+1,mix(pill,0xffffff,.16f),.65f);
    }
    void lights(float yy=27,float xx=22,float step=20,float radius=6.1f) {
        bool hover=p.hot>=Close && p.hot<=Zoom;
        bool live=s.focused || hover;
        for(int j=0;j<3;j++) {
            float x=xx+j*step,y=yy;
            Color colors[]={0xff5f57,0xfebc2e,0x28c840};
            Color c=live?colors[j]:mix(side,sub,.48f);
            if (p.pressed==Close+j) c=mix(c,0,.23f);
            circle(x,y,radius+.55f,mix(c,0,.12f)); circle(x,y,radius,c);
            hit(Close+j,x-9,y-10,18,20);
            if(!hover) continue;
            Color g=mix(c,0,.66f);
            if(!j) {
                segment(x-2.65f,y-2.65f,x+2.65f,y+2.65f,g,1.32f);
                segment(x-2.65f,y+2.65f,x+2.65f,y-2.65f,g,1.32f);
            } else if(j==1) segment(x-3.8f,y,x+3.8f,y,g,1.35f);
            else {
                fill(x-3,y-3,6,6,.8f,g);
                segment(x-3.8f,y-3.8f,x+3.8f,y+3.8f,c,1.5f);
            }
        }
    }
    void rail(float right,float start,int viewport,int position,int limit) {
        auto& r=p.rail;
        if(!limit || h-start<24) {r.bounds={};r.length=0;return;}
        auto toPx=[&](float x){return LONG(std::lround(x*k));};
        r.bounds={toPx(right-12),toPx(start+2),toPx(right),toPx(h-3)};
        int track=height(r.bounds);
        r.length=std::clamp(int(std::lround(double(track)*viewport/(double(viewport)+limit))),
                             std::min(track-1,s.u(22)),track-1);
        r.head=r.bounds.top+MulDiv(position,r.travel(),limit);
        bool hot=r.hover || r.dragging;
        float size=hot?7:4;
        if(hot)fill(right-11,start,11,h-start,0,sub,.07f);
        fill(right-5.5f-size/2,r.head/k,size,r.length/k,size/2,sub,hot?.78f:.46f);
    }
    void sidebar() {
        bool compact=s.chrome==Compact, dialog=s.chrome==Picker;
        rt->Clear(D2D1::ColorF(side,s.glassOn ? .9f:1.f));
        fill(w-1,0,1,h,0,0x000000,.10f);
        if(compact) lights();
        float offset=compact?55:dialog?9:1;
        float row=compact?35:32;
        float total=0;
        for(auto& b:s.places) total+=b.path.empty()?32:row;
        s.maxScroll=std::max(0,(int)std::ceil(total+offset+9-h));
        s.scroll=std::clamp(s.scroll,0,s.maxScroll);
        float y=offset-s.scroll;
        rt->PushAxisAlignedClip(D2D1::RectF(0,offset,w,h),D2D1_ANTIALIAS_MODE_ALIASED);
        bool loc=false;
        for(int i=0;i<(int)s.places.size();i++) {
            auto& b=s.places[i];
            if(b.path.empty()) {
                loc=b.label==L"Locations";
                text(b.label,dialog?16:13,y+6,w-28,23,2,sub);
                y+=32;continue;
            }
            if(y+row>offset && y<h) {
                bool on=!_wcsicmp(b.path.c_str(),s.path.c_str()) ||
                    (s.path.empty() && !_wcsicmp(b.label.c_str(),s.title.c_str()));
                bool tag=b.path.starts_with(L"tag:");
                if(p.drop==Place+i) fill(11,y+1,w-22,row-2,dialog?9:7,accent,.24f);
                else if(on || p.hot==Place+i)
                    fill(11,y+1,w-22,row-2,dialog?9:7,0,on?.09f:.046f);
                if(tag) circle(32,y+row/2,7,tagColors[b.path.back()-L'0']);
                else text(b.glyph,16,y,30,row,4,loc && dialog?sub:accent,true);
                text(b.label,dialog?46:49,y,w-(dialog?61:65),row,on?1:0,ink);
                hit(Place+i,11,std::max(y,offset),w-22,y+row-std::max(y,offset));
            }
            y+=row;
        }
        rt->PopAxisAlignedClip();
        rail(w,offset,int(h-offset),s.scroll,s.maxScroll);
    }
    void viewIcon(int i,float x,float y,Color c) {
        if(!i) for(int j=0;j<4;j++) stroke(x-7+(j%2)*8,y-7+(j/2)*8,5.7f,5.7f,1,c,1.35f);
        if(i==1) for(int j=-1;j<=1;j++) {
            circle(x-7,y+j*5,1.15f,c); segment(x-3.5f,y+j*5,x+8,y+j*5,c,1.55f);
        }
        if(i==2) {
            stroke(x-8,y-6.5f,16,13,1.6f,c,1.35f);
            for(int j:{-1,1}) segment(x+j*2.75f,y-6,x+j*2.75f,y+6,c,1.2f);
        }
        if(i==3) {
            stroke(x-8,y-6.5f,16,9,1.6f,c,1.35f);
            for(int j=-1;j<=1;j++) fill(x-2+j*5.65f,y+4.5f,4.4f,2.5f,.6f,c);
        }
    }
    void bar() {
        bool classic=s.chrome==Classic, picker=s.chrome==Picker;
        Color toolbar=0xfcfcfc;
        rt->Clear(D2D1::ColorF(picker?paper:toolbar));
        float cy=classic?54.f:h/2,top=cy-18;
        if(classic) {
            float split=std::min(w*.43f,float(opt.width));
            fill(0,0,split,h,0,side);
            for(int i=0;i<60;i++) fill(split-20+i,0,1.1f,h,0,mix(side,toolbar,i/59.f));
            lights(20,23,25,7.3f);
            float tw=std::clamp((float)s.title.size()*7.8f+26,66.f,std::min(368.f,w-240));
            float x=(w-tw)/2;
            if(s.title==L"Recents" || s.title==L"Recent Items") text(L"\uE81C",x,5,20,27,5,sub,true);
            else folderSymbol(x,10,17);
            text(s.title,x+21,5,tw-14,27,1,ink);
            hit(Path,x,4,tw+5,26);
        }
        fill(0,h-1,w,1,0,line);
        auto box=[&](float x,float a) {
            if(picker)fill(x,cy-12,a,24,6,0xededee);
            else capsule(x,top,a,36);
        };
        auto down=[&](float x,float y) {
            segment(x-3,y-1.4f,x,y+1.5f,ink,1.6f);segment(x,y+1.5f,x+3,y-1.4f,ink,1.6f);
        };
        float bx=picker?20:8,bw=picker?49:80;
        box(bx,bw);fill(bx+bw/2,cy-(picker?7:10),1,picker?14:20,0,line);
        for(int j=0;j<=1;j++) {
            float x=bx+bw*(.25f+.5f*j),sign=j?1:-1,a=picker?2.5f:3.5f;
            if(p.hot==Back+j) fill(x-bw/4+2,cy-(picker?10:15),bw/2-4,picker?20:30,12,line);
            Color c=j && p.hot!=Next ? sub : ink;
            segment(x-a*sign,cy-6,x+a*sign,cy,c,1.6f);
            segment(x+a*sign,cy,x-a*sign,cy+6,c,1.6f);
            hit(Back+j,bx+j*bw/2,cy-15,bw/2,30);
        }
        float searchWidth=searchSpan(s,w),right=w-(picker?19:9);
        float sx=right-searchWidth;
        if(!picker) capsule(sx,top,searchWidth,36);
        else {
            fill(sx,cy-13,searchWidth,26,6,paper);
            stroke(sx,cy-13,searchWidth,26,6,line);
        }
        text(L"\uE721",sx+4,cy-14,27,28,5,searchWidth>44?sub:ink,true);
        if(s.searchOpen) {
            stroke(sx,cy-(picker?13:18),searchWidth,picker?26:36,picker?6:18,accent,1.4f);
            text(L"\uE711",right-25,cy-13,21,26,5,sub,true);
        } else if(searchWidth>68) text(L"Search",sx+30,cy-14,searchWidth-35,28,0,sub);
        hit(Search,sx,cy-15,searchWidth,30);
        float end=sx-8;
        auto views=[&](float x,float a,bool single){
            box(x,a);
            if(single) {
                viewIcon(s.style-Icons,x+(picker?21:17),cy,ink);
                down(x+a-13,cy);hit(ViewMenu,x,cy-15,a,30);return;
            }
            float cell=(a-6)/4;
            for(int j=0;j<4;j++) {
                float pos=x+3+cell*j;
                if(s.style==Icons+j || p.hot==Icons+j)
                    fill(pos,top+3,cell,30,15,0,s.style==Icons+j?.11f:.055f);
                else if(j && s.style!=Icons+j-1)fill(pos,cy-9,1,18,0,line);
                viewIcon(j,pos+cell/2,cy,ink);hit(Icons+j,pos,top+2,cell,32);
            }
        };
        auto arrange=[&](float x,float a) {
            box(x,a);
            float mid=x+(a-14)*.5f;
            for(int j=-1;j<2;j++) {
                if(!j) for(int k=-1;k<2;k++) stroke(mid+k*5.7f-2,cy-1.8f,4,3.6f,.45f,ink,1.1f);
                else stroke(mid-7.7f,cy+j*5.6f-1.3f,15.4f,2.6f,.45f,ink,1.1f);
            }
            down(x+a-12,cy);hit(Arrange,x,cy-15,a,30);
        };
        if(picker) {
            float start=77;
            if(end-start>=65) {views(start,65,true);start+=74;}
            if(end-start>=120) {arrange(start,65);start+=72;}
            if(end-start>=68) {
                float a=std::min(230.f,end-start-8.f);
                float x=start+(end-start-a)/2;
                box(x,a);folderSymbol(x+9,cy-8,16);
                text(s.title,x+30,cy-12,a-52,24,0,ink);
                down(x+a-13,cy+2);
                hit(Path,x,cy-13,a,26);
            }
            return;
        }
        bool extended=end>470;
        float actions=extended?122:36;
        end-=actions;
        box(end,actions);
        if(extended) {
            float x=end+19;
            auto tint=s.selected?ink:sub;
            segment(x-7,cy-3,x-7,cy+8,tint,1.2f);
            segment(x+7,cy-3,x+7,cy+8,tint,1.2f);
            segment(x-7,cy+8,x+7,cy+8,tint,1.2f);
            segment(x,cy+2,x,cy-10,tint,1.3f);
            segment(x-4,cy-6,x,cy-10,tint,1.3f);
            segment(x+4,cy-6,x,cy-10,tint,1.3f);
            text(L"\uE8EC",end+41,cy-15,40,30,4,tint,true);
            hit(Share,end,cy-16,40,32);hit(Tag,end+40,cy-16,41,32);
        }
        float x=end+actions-(extended?20:18);
        for(int j=-1;j<=1;j++) circle(x+j*6,cy,1.7f,ink);
        hit(More,x-17,cy-17,34,34);
        end-=8;
        if(end>=340) {end-=55;arrange(end,55);end-=8;}
        if(classic) {
            float a=end>=280?174:52;
            float pos=std::min(float(opt.width),end-a);
            if(pos>=96) views(pos,a,a<100);
        } else {
            if(end>=242) {end-=51;views(end,51,true);end-=9;}
            if(end>134) {
                text(s.title,102,0,end-106,h,1,ink);
                hit(Path,98,cy-12,end-100,24);
            }
        }
    }
    void folderSymbol(float x,float y,float a) {
        float u=a/64.f;
        fill(x+u,y+10*u,62*u,47*u,6*u,0x121f30,.18f);
        fill(x+u,y+6*u,26*u,13*u,5*u,0x389fea);
        fill(x+u,y+11*u,62*u,43*u,5*u,0x349af0);
        fill(x+3*u,y+14*u,58*u,21*u,3*u,0xdef5ff);
        fill(x+u,y+17*u,62*u,39*u,5*u,0x278ace);
        fill(x+u,y+17*u,62*u,37.8f*u,5*u,0x6fc9ff);
        for(int i=0;i<27;i++) {
            float yy=y+(22+i)*u;
            fill(x+u,yy,62*u,1.3f*u,0,mix(0x6fc9ff,0x42aef5,i/27.f));
        }
        fill(x+u,y+44*u,62*u,10.8f*u,4.9f*u,0x42aef5);
        fill(x+4*u,y+17*u,56*u,1.15f*u,.5f*u,0xbdeaff);
    }
    void symbol(const Entry& e,float x,float y,float size) {
        float u=size/64;
        if(e.drive) {
            fill(x+4*u,y+9*u,56*u,49*u,7*u,0x575e68);
            fill(x+4*u,y+6*u,56*u,46*u,7*u,0xbac1c9);
            fill(x+5*u,y+7*u,54*u,43*u,6*u,0xe3e6ec);
            fill(x+11*u,y+12*u,42*u,32*u,4*u,0xd2d7de);
            fill(x+17*u,y+15*u,30*u,4*u,u,0xf9fafc);
            fill(x+10*u,y+54*u,28*u,1.6f*u,u,0x333943);
            circle(x+51*u,y+54.5f*u,1.55f*u,0x65f28d);
            return;
        }
        if(e.folder) {folderSymbol(x,y,size);return;}
        if(e.pixels) {
            auto& b=*e.pixels;
            com_ptr<ID2D1Bitmap> bm;
            auto props=D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                D2D1_ALPHA_MODE_PREMULTIPLIED));
            if(SUCCEEDED(rt->CreateBitmap(D2D1::SizeU(b.w,b.h),b.argb.data(),b.w*4,&props,bm.put()))) {
                float scale=size/std::max(b.w,b.h),a=b.w*scale,t=b.h*scale;
                float l=x+(size-a)/2,top=y+(size-t)/2;
                rt->DrawBitmap(bm.get(),D2D1::RectF(l,top,l+a,top+t));
                return;
            }
        }
        auto c=e.ext==L"PDF"?0xdb4050:e.ext==L"EXE"?0x6357d4:
            e.ext==L"ZIP"?0xd89126:e.ext==L"XLSX"?0x15a46b:0x3d8ae8;
        fill(x+10*u,y+4*u,44*u,60*u,4*u,0,.14f);
        fill(x+10*u,y+2*u,44*u,59*u,4*u,0xfdfdff);
        stroke(x+10*u,y+2*u,44*u,59*u,4*u,0xc3c9d2,std::max(.7f,u));
        for(int j=0;j<3;j++)fill(x+17*u,y+(13+6*j)*u,(j==2?20:29)*u,1.8f*u,u,0xc4cad4);
        fill(x+6*u,y+34*u,50*u,18*u,3*u,c);
        if(size>45) text(e.ext.empty()?L"FILE":e.ext.substr(0,5),x+6*u,y+34*u,50*u,18*u,2,0xffffff,true);
    }
    void filename(const wstring& label,float x,float y,float a,bool selected) {

        auto& fmt=fonts[6];
        if(!fmt) {
            winrt::check_hresult(write->CreateTextFormat(L"Segoe UI Variable Text",nullptr,
              DWRITE_FONT_WEIGHT_NORMAL,DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,
              13.f,L"en-US",fmt.put()));
            fmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_EMERGENCY_BREAK);
            fmt->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM,16.f,12.6f);
            DWRITE_TRIMMING tr{DWRITE_TRIMMING_GRANULARITY_CHARACTER,0,0};
            com_ptr<IDWriteInlineObject> dots;
            if(SUCCEEDED(write->CreateEllipsisTrimmingSign(fmt.get(),dots.put()))) fmt->SetTrimming(&tr,dots.get());
        }
        if(a<10 || label.empty()) return;
        com_ptr<IDWriteTextLayout> layout;
        if(FAILED(write->CreateTextLayout(label.c_str(),UINT32(label.size()),fmt.get(),a-8,33,layout.put())))return;
        if(selected) {
            DWRITE_TEXT_METRICS ms{};
            layout->GetMetrics(&ms);
            float padWidth=std::min(a-2,ms.width+12.f);
            fill(x+(a-padWidth)/2,y,padWidth,ms.lineCount>1?36.f:20.f,5,accent);
        }
        rt->DrawTextLayout({x+4,y+2},layout.get(),color(selected?0xffffff:ink),D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
    void body() {
        Color bg=0xffffff;
        rt->Clear(D2D1::ColorF(bg));
        auto& pg=s.page;
        float x=pg.start,span=pg.span;
        bool details=s.style==Details,grid=s.style==Icons || s.style==Thumb;
        bool wide=span>=500;
        if(pg.start) {
            fill(x-1,0,1,h,0,line);
            float y=10;
            for(int i=0;i<(int)pg.ancestors.size() && y<h;i++,y+=30) {
                if(i==(int)pg.ancestors.size()-1 || p.hot==Ancestor+i || p.drop==Ancestor+i)
                    fill(7,y,x-15,28,6,mix(bg,ink,.09f));
                folderSymbol(14,y+4,20);
                text(pg.ancestors[i].label,42,y,x-69,28,0,ink);
                text(L"\u203a",x-30,y,20,28,1,sub,true);
                hit(Ancestor+i,7,y,x-15,28);
            }
        }
        float split=span*(wide?.51f:.68f);
        if(details) {
            fill(0,0,span,30,0,mix(bg,ink,.026f));
            text(L"Name",20,0,split-22,30,2,sub);
            if(wide)text(L"Date modified",split,0,span*.26f,30,2,sub);
            text(L"Size",wide?span*.79f:split,0,span*.2f,30,2,sub);
            fill(0,29,span,1,0,line);
        }
        if(!s.files) text(L"This folder is empty",x+8,0,span-16,h,1,sub,true);
        const Entry* picked=nullptr;
        rt->PushAxisAlignedClip(D2D1::RectF(x,pg.top,x+span,h),D2D1_ANTIALIAS_MODE_ALIASED);
        auto rowHit=[&](int id,float left,float y,float width,float height) {
            float t=std::max(y,float(pg.top)),b=std::min(h,y+height);
            if(b>t) hit(id,left,t,width,b-t);
        };
        for(auto& e:pg.entries) {
            if(!e.shell && e.label.empty()) continue;
            int n=e.index-pg.first;
            float y=pg.top+(n/pg.columns)*pg.step-pg.cut;
            int id=FileBase+e.index;
            if(e.selected && (!picked || e.index==s.focus)) picked=&e;
            if(grid) {
                float step=(span-16)/pg.columns;
                float a=s.style==Thumb?104.f:float(s.tile);
                float xx=x+8+(n%pg.columns)*step;
                float mid=xx+step/2,top=y+7;
                if(e.selected || p.hot==id)
                    fill(mid-a/2-6,top-6,a+12,a+12,10,mix(bg,ink,e.selected?.15f:.06f));
                symbol(e,mid-a/2,top,a);
                filename(e.label,xx+3,top+a+8,step-6,e.selected);
                int mark=0;
                if(!e.path.empty()) for(int j=0;j<4;j++)
                    if(std::find(s.tags[j].begin(),s.tags[j].end(),e.path)!=s.tags[j].end())
                        circle(mid+a/2-8*mark++,top+4,4,tagColors[j]);
                if(p.drop==id)stroke(xx+4,y+1,step-8,pg.step-6,9,accent,2);
                rowHit(id,xx+6,y,step-12,std::min(pg.step-3.f,a+50));
            } else {
                bool editing=s.renameEdit && s.renameIndex==e.index;
                if(e.selected || p.hot==id || (opt.rows && (e.index&1)))
                    fill(x+8,y,span-17,29,opt.selections?6:0,editing?mix(bg,accent,.16f):e.selected?accent:
                         mix(bg,ink,p.hot==id?.086f:.041f));
                symbol(e,x+16,y+4,21);
                Color txt=e.selected&&!editing?0xffffff:ink,aux=e.selected&&!editing?0xffffff:sub;
                text(e.label,x+45,y,(details?split:span)-72,29,0,txt);
                if(details) {
                    if(wide) text(e.date,x+split,y,span*.26f,29,3,aux);
                    text(e.size.empty()?L"\u2014":e.size,x+(wide?span*.79f:split),y,span*.2f-4,29,3,aux);
                } else if(e.folder) text(L"\u203a",x+span-33,y,20,29,1,aux,true);
                if(p.drop==id)stroke(x+8,y+1,span-17,27,6,accent,2);
                rowHit(id,x+8,y,span-17,29);
            }
        }
        rt->PopAxisAlignedClip();
        if(pg.preview) {
            float a=w-pg.preview,b=pg.preview;
            fill(a,0,b,h,0,mix(bg,ink,.016f));fill(a,0,1,h,0,line);
            if(picked) {
                float z=std::min(b-46.f,h*.39f);
                symbol(*picked,a+(b-z)/2,23,z);
                filename(picked->label,a+8,z+42,b-16,false);
                text(picked->kind,a+12,z+82,b-24,21,3,sub,true);
                fill(a+18,z+121,b-36,1,0,line);
                text(L"Information",a+18,z+134,b-36,24,1,ink);
                text(picked->size,a+18,z+164,b-36,22,0,sub);
                text(picked->date,a+18,z+190,b-36,22,0,sub);
            } else text(L"No selection",a+8,0,b-16,h,0,sub,true);
        }
        if(p.drop==-1)stroke(x+1,pg.top+1,span-2,h-pg.top-2,6,accent,2);
        rail(x+span,pg.top,pg.available,s.offsetY,pg.limit);
        if(s.renameEdit) {
            auto r=s.renameRect;
            float a=(r.right-r.left)/k,b=(r.bottom-r.top)/k;
            fill(r.left/k,r.top/k,a,b,4,paper);
            stroke(r.left/k+.75f,r.top/k+.75f,a-1.5f,b-1.5f,4,accent,1.5f);
        }
    }
    void bottom() {
        rt->Clear(D2D1::ColorF(0xfdfdfd));
        fill(0,0,w,1,0,line);
        if(s.chrome==Picker) {
            auto button=[&](float x,float a,PCWSTR label,int id,bool enabled=true) {
                fill(x,h/2-12,a,24,6,p.hot==id?line:0xededee);
                text(label,x,h/2-12,a,24,0,enabled?ink:mix(ink,paper,.68f),true);
                if(enabled)hit(id,x,h/2-12,a,24);
            };
            float inset=w>=320?20:7;
            button(inset,94,L"New Folder",NewFolder);
            button(w-inset-162,78,L"Cancel",Cancel);
            button(w-inset-78,78,L"Open",Open,s.selected>0);
            return;
        }
        float y0=0;
        if(s.pathBar) {
            // Keep the most specific folders when horizontal space runs out.
            auto& path=s.page.ancestors;
            int n=int(path.size());
            auto span=[&](int i){return std::min(166.f,35.f+float(path[i].label.size())*7.3f);};
            int first=n;
            float used=0;
            while(first>0 && used+span(first-1)+14<=w-50) {
                used+=span(--first)+14;
            }
            float x=10;
            if(first>0) {
                text(L"\u2026",x,0,25,27,1,sub,true);hit(Path,x,1,25,25);x+=29;
            }
            for(int i=first;i<n;i++) {
                float a=span(i);
                if(p.hot==Ancestor+i) fill(x,3,a,22,5,pill);
                folderSymbol(x+3,5,18);
                text(path[i].label,x+25,1,a-27,26,3,ink);
                hit(Ancestor+i,x,1,a,25);
                if(i+1<n) text(L"\u203a",x+a,0,13,26,1,sub,true);
                x+=a+14;
            }
            if(!n) {text(s.title,14,1,w-28,25,3,ink);hit(Path,10,1,w-20,25);}
            y0=28;
            if(opt.status)fill(0,27,w,1,0,line);
        }
        if(!opt.status) return;
        wstring status=std::to_wstring(std::max(0,s.files))+(s.files==1?L" item":L" items");
        if(s.selected>0) status=std::to_wstring(s.selected)+L" of "+status+L" selected";
        float a=w>=335?w-245:w-16;
        text(status,(w-a)/2,y0+1,a,h-y0-2,3,sub,true);
        hit(Path,(w-a)/2,y0+1,a,h-y0-2);
        if(w>=335) {
            float x=w-114,y=(h+y0)/2;
            float t=(s.tile-40)/60.f;
            fill(x,y-2,100,4,2,line);
            fill(x,y-2,t*100,4,2,accent);
            circle(x+t*100,y+1,8,mix(line,0,.12f));
            circle(x+t*100,y,7.5f,0xffffff);
            hit(Scale,x-7,y-11,114,22);
        }
    }
    void render(int i) {
        rt->BeginDraw();
        if(i==Body) body();

        if(i==Side) sidebar();
        if(i==Bar) bar();
        if(i==Bottom) bottom();
        if(i==Return) {
            rt->Clear(D2D1::ColorF(paper));
            fill(1,1,w-2,h-2,7,p.hot?line:pill);
            text(L"Return to Finder",0,0,w,h,2,ink,true); hit(Native,0,0,w,h);
        }
        winrt::check_hresult(rt->EndDraw());
    }
};
struct BitmapDC {
    HDC dc=CreateCompatibleDC(nullptr);
    HBITMAP bmp=nullptr; HGDIOBJ old=nullptr;
    void* bits=nullptr;
    BitmapDC(int w,int h) {
        BITMAPINFO info{};
        info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth=w; info.bmiHeader.biHeight=-h;
        info.bmiHeader.biPlanes=1; info.bmiHeader.biBitCount=32;
        bmp=CreateDIBSection(dc,&info,DIB_RGB_COLORS,&bits,nullptr,0);
        if(bmp && dc) old=SelectObject(dc,bmp);
    }
    ~BitmapDC(){if(old) SelectObject(dc,old); if(bmp) DeleteObject(bmp); if(dc) DeleteDC(dc);}
};
static bool paint(State& s,int i,HWND h,HDC dest) noexcept try {
    RECT r{}; GetClientRect(h,&r);
    int w=width(r),y=height(r);
    if(w<=0 || y<=0) return true;
    BitmapDC surface(w,y);
    if(!surface.old) return false;
    Canvas(s,i,w,y,surface.dc).render(i);
    if(i==Side && s.glassOn) {
        SIZE size{w,y}; POINT origin{};
        BLENDFUNCTION blend{AC_SRC_OVER,0,255,AC_SRC_ALPHA};
        return UpdateLayeredWindow(h,nullptr,nullptr,&size,surface.dc,&origin,0,&blend,ULW_ALPHA);
    }
    return BitBlt(dest,0,0,w,y,surface.dc,0,0,SRCCOPY);
} catch(...) {
    Wh_Log(L"Direct2D paint failed: %08X",winrt::to_hresult().value);return false;
}

static HWND findSurface(HWND parent,bool list) {
    struct Match {bool list; HWND found; long long area;};
    Match match{list,nullptr,0};
    EnumChildWindows(parent,[](HWND h,LPARAM l)->BOOL {
        auto& a=*reinterpret_cast<Match*>(l);
        if(!local(h) || !IsWindowVisible(h)) return TRUE;
        if(a.list ? !(isClass(h,L"DirectUIHWND") || isClass(h,L"SysListView32")) :
                    !isClass(h,L"SHELLDLL_DefView")) return TRUE;
        RECT r{};GetClientRect(h,&r);
        long long area=1LL*width(r)*height(r);
        if(area>a.area){a.area=area;a.found=h;}
        return TRUE;
    },(LPARAM)&match);
    return match.found;
}

static void position(HWND h,RECT r,HWND z=nullptr,bool stack=false) {
    if(!h || width(r)<=0 || height(r)<=0) return;
    auto now=inParent(h,GetParent(h));
    bool moved=!EqualRect(&now,&r);
    if(!moved && !stack && IsWindowVisible(h)) return;
    UINT flags=SWP_NOACTIVATE|SWP_NOOWNERZORDER|SWP_SHOWWINDOW;
    if(!stack) flags|=SWP_NOZORDER;
    if(!moved) flags|=SWP_NOMOVE|SWP_NOSIZE;
    SetWindowPos(h,z,r.left,r.top,width(r),height(r),flags);
}
static void hideSearch(State& s) {
    if(!s.searchOpen) return;
    s.searchOpen=false;
    if (s.edit) {
        ShowWindow(s.edit,SW_HIDE);
        SetWindowTextW(s.edit,L"");
    }
    s.redraw(Bar);
}
static wstring escapeQuery(PCWSTR text) {
    int n=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,text,-1,nullptr,0,nullptr,nullptr);
    if(n<=1) return {};
    std::string bytes(n,'\0');
    if(!WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,text,-1,bytes.data(),n,nullptr,nullptr)) return {};
    constexpr wchar_t hex[]=L"0123456789ABCDEF";
    wstring out;
    bytes.pop_back();
    for(unsigned char c:bytes) {
        if((c>='A' && c<='Z') || (c>='a' && c<='z') || (c>='0' && c<='9') ||
           c=='-' || c=='.' || c=='_' || c=='~') out+=wchar_t(c);
        else {out+=L'%';out+=hex[c>>4];out+=hex[c&15];}
    }
    return out;
}
static LRESULT CALLBACK searchProc(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR owner) {
    Call call;
    auto s=lookup((HWND)owner);
    if(m==WM_NCDESTROY) {
        RemoveWindowSubclass(h,searchProc,id);
        if(s) s->edit=nullptr;
    }
    if(s && !s->dead && !stopping) {
        if(m==WM_GETDLGCODE) return DLGC_WANTALLKEYS|DLGC_WANTCHARS|DLGC_WANTARROWS;
        if(m==WM_CHAR && (w==VK_RETURN || w==VK_ESCAPE)) return 0;
        if(m==WM_KEYDOWN && (w==VK_ESCAPE || w==VK_RETURN)) {
            wchar_t query[513]={};
            GetWindowTextW(h,query,513);
            bool ok=true;
            if(w==VK_RETURN && query[0]) try {
                auto location=escapeQuery(s->path.c_str()),term=escapeQuery(query);
                if(!location.empty() && !term.empty()) {
                    auto uri=L"search-ms:query="+term+L"&crumb=location:"+location;
                    ok=browse(*s,uri.c_str());
                } else ok=false;
            } catch(...) {ok=false;}
            if(!ok) {
                MessageBeep(MB_ICONINFORMATION);
                SendMessageW(h,EM_SETSEL,0,-1);
            } else if(!s->dead) {
                hideSearch(*s);
                if(local(s->items)) SetFocus(s->items);
                s->schedule();
            }
            return 0;
        }
    }
    return DefSubclassProc(h,m,w,l);
}
static void positionSearch(State& s) {
    if(!s.searchOpen || !s.edit) return;
    RECT r{}; GetClientRect(s.panes[Bar].hwnd,&r);
    int w=width(r),box=s.u(int(searchSpan(s,MulDiv(w,96,s.dpi))));
    int right=w-s.u(s.chrome==Picker?19:9),y=s.u(s.chrome==Classic?54:s.chrome==Picker?32:28);
    position(s.edit,{right-box+s.u(30),y-s.u(10),right-s.u(26),y+s.u(11)});
}
static bool toggleSearch(State& s) {
    if(s.searchOpen) {hideSearch(s);if(local(s.items)) SetFocus(s.items);return true;}
    if(s.path.empty()) return false;
    if(!s.edit) {
        HWND h=CreateWindowExW(WS_EX_NOPARENTNOTIFY,L"Edit",L"",WS_CHILD|ES_AUTOHSCROLL,
            0,0,1,1,s.panes[Bar].hwnd,nullptr,GetModuleHandleW(nullptr),nullptr);
        if(!h) return false;
        if(!SetWindowSubclass(h,searchProc,1,(DWORD_PTR)s.hwnd)) {DestroyWindow(h);return false;}
        s.edit=h;
        SendMessageW(h,EM_SETLIMITTEXT,512,0);
        SendMessageW(h,EM_SETCUEBANNER,TRUE,(LPARAM)L"Search this folder");
    }
    HFONT font=CreateFontW(-s.u(15),0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
    if(font) {
        SendMessageW(s.edit,WM_SETFONT,(WPARAM)font,FALSE);
        if(s.editFont) DeleteObject(s.editFont);
        s.editFont=font;
    }
    s.searchOpen=true;
    positionSearch(s);s.redraw(Bar);
    SetFocus(s.edit);
    return true;
}
// Unlike the file view, WinUI chrome has its own composition and input sites.
// Suppress the actual band host, not just its color or sibling z order.
static LRESULT CALLBACK bandProc(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR parent) {
    Call call;
    if(m==WM_NCDESTROY) {
        RemovePropW(h,kSkin);
        RemoveWindowSubclass(h,bandProc,id);
        if(auto s=lookup((HWND)parent)) std::erase_if(s->bands,[&](auto& b){return b.h==h;});
    }
    if(m==WM_WINDOWPOSCHANGING && l && !stopping && GetPropW((HWND)parent,kSkin)) {
        auto wp=(WINDOWPOS*)l;
        if(wp->flags&SWP_SHOWWINDOW) {
            wp->flags&=~SWP_SHOWWINDOW;
            wp->flags|=SWP_HIDEWINDOW;
        }
    }
    return DefSubclassProc(h,m,w,l);
}
static void hideBands(State& s,HWND tab) {
    vector<HWND> hosts;
    for(HWND parent:{s.hwnd,tab}) {
        {
            for(HWND a=GetWindow(parent,GW_CHILD);a;a=GetWindow(a,GW_HWNDNEXT)) {
                DWORD pid=0;
                GetWindowThreadProcessId(a,&pid);
                if(pid!=GetCurrentProcessId() || a==tab || !IsWindowVisible(a) ||
                   isClass(a,L"ShellTabWindowClass") || isClass(a,L"SHELLDLL_DefView") ||
                   a==s.backing || a==s.view || IsChild(a,s.view)) continue;
                bool ours=false;
                for(auto& p:s.panes) if(p.hwnd==a) ours=true;
                if(ours) continue;
                RECT r=inParent(a,s.hwnd);
                bool band=r.top<s.u(180) && r.bottom>0 && height(r)<=s.u(240) && width(r)>s.u(110);
                bool island=isClass(a,L"XamlExplorerHostIslandWindow") ||
                    isClass(a,L"Microsoft.UI.Content.DesktopChildSiteBridge") ||
                    isClass(a,L"Windows.UI.Composition.DesktopWindowContentBridge") ||
                    isClass(a,L"Windows.UI.Input.InputSite.WindowClass") ||
                    isClass(a,L"Microsoft.UI.Input.InputSite.WindowClass") ||
                    isClass(a,L"DesktopWindowXamlSource") || isClass(a,L"WorkerW") ||
                    isClass(a,L"ReBarWindow32");
                if((parent==s.hwnd && (island || (local(a) && band))) ||
                   (parent==tab && island && band)) hosts.push_back(a);
            }
        }
    }
    for(HWND h:hosts) {
        if(s.dead || !s.active) break;
        if(std::none_of(s.bands.begin(),s.bands.end(),[&](auto& b){return b.h==h;})) {
            const bool other=!local(h);
            if(!other && !SetWindowSubclass(h,bandProc,(UINT_PTR)&bandProc,(DWORD_PTR)s.hwnd)) continue;
            if(!SetPropW(h,kSkin,(HANDLE)s.hwnd)) {
                if(!other) RemoveWindowSubclass(h,bandProc,(UINT_PTR)&bandProc);
                continue;
            }
            s.bands.push_back({h,true,other});
            wchar_t name[120]{};GetClassNameW(h,name,120);
            Wh_Log(L"Suspending native header %s",name);
        }
        SetWindowPos(h,nullptr,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|
                     SWP_HIDEWINDOW|(local(h)?0:SWP_ASYNCWINDOWPOS));
    }
}
static void restoreBands(State& s,bool destroying) {
    auto bands=std::exchange(s.bands,{});
    for(auto& b:bands) {
        if(GetPropW(b.h,kSkin)!=(HANDLE)s.hwnd) continue;
        RemovePropW(b.h,kSkin);
        if(!b.otherThread) RemoveWindowSubclass(b.h,bandProc,(UINT_PTR)&bandProc);
        if(!destroying && b.visible) SetWindowPos(b.h,nullptr,0,0,0,0,
            SWP_NOZORDER|SWP_NOSIZE|SWP_NOMOVE|SWP_NOACTIVATE|SWP_SHOWWINDOW|
            (b.otherThread?SWP_ASYNCWINDOWPOS:0));
    }
}
static void recalc(HWND h) {
    SetWindowPos(h,nullptr,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOZORDER|SWP_FRAMECHANGED);
    RedrawWindow(h,nullptr,nullptr,RDW_FRAME|RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);
}
static void disableGlass(State& s) {
    s.glass.reset(); s.glassOn=false;
    if(s.backing) ShowWindow(s.backing,SW_HIDE);
    HWND left=s.panes[Side].hwnd;
    if(left) SetWindowLongPtrW(left,GWL_EXSTYLE,GetWindowLongPtrW(left,GWL_EXSTYLE)&~WS_EX_LAYERED);
}
static void appearance(State& s) {
    s.themeDirty=false;
    disableGlass(s);
    s.frame.apply(s.hwnd);
    if(s.frame.host.live && s.backing && s.glass.start(s.backing,s.dpi)) {
        HWND left=s.panes[Side].hwnd;
        SetWindowLongPtrW(left,GWL_EXSTYLE,GetWindowLongPtrW(left,GWL_EXSTYLE)|WS_EX_LAYERED);
        s.glassOn=(GetWindowLongPtrW(left,GWL_EXSTYLE)&WS_EX_LAYERED)!=0;
    }
    Wh_Log(L"Frame %p: light, sidebar %s",s.hwnd,s.glassOn?L"blur":L"solid");
    s.redrawAll();
}
static int at(Pane const& p,POINT pt);
static bool sameItem(IShellItem* a,IShellItem* b);
static void scrollTo(State& s,int part,long long to);
static int scrollPos(const State& s,int part);

static com_ptr<IShellItem> destinationItem(const wstring& dest) {
    com_ptr<IShellItem> result;
    if(!dest.empty())SHCreateItemFromParsingName(dest.c_str(),nullptr,IID_PPV_ARGS(result.put()));
    return result;
}
static com_ptr<IDropTarget> folderTarget(HWND owner,IShellItem* item) {
    com_ptr<IDropTarget> result;
    SFGAOF a=0;
    if(!item || FAILED(item->GetAttributes(SFGAO_FOLDER|SFGAO_FILESYSTEM|SFGAO_STREAM|SFGAO_LINK,&a)) ||
       !(a&SFGAO_FILESYSTEM) || !(a&SFGAO_FOLDER) || (a&(SFGAO_STREAM|SFGAO_LINK))) return {};
    if(FAILED(item->BindToHandler(nullptr,BHID_SFUIObject,IID_PPV_ARGS(result.put()))) || !result) {
        com_ptr<IShellFolder> folder;
        if(SUCCEEDED(item->BindToHandler(nullptr,BHID_SFObject,IID_PPV_ARGS(folder.put()))) && folder)
            folder->CreateViewObject(owner,IID_PPV_ARGS(result.put()));
    }
    return result;
}
struct Destination {
    wstring path;
    int hit=0;
    com_ptr<IShellItem> item;
};
static Destination dropAt(State& s,int part,POINTL where) {
    if(!s.active || s.dead || stopping || s.current!=activeTab(s.hwnd))return {};
    Pane& pane=s.panes[part];POINT point{where.x,where.y};
    RECT bounds{};GetClientRect(pane.hwnd,&bounds);
    ScreenToClient(pane.hwnd,&point);
    if(!PtInRect(&bounds,point))return {};
    int hit=at(pane,point);
    if(part==Side) {
        if(hit<Place || size_t(hit-Place)>=s.places.size()) return {};
        auto& path=s.places[hit-Place].path;
        if(path.empty() || path.starts_with(L"tag:") || path.starts_with(L"shell:"))return {};
        return {path,hit,{}};
    }
    if(hit>=FileBase) {
        int offset=hit-FileBase-s.page.first;
        if(offset<0 || size_t(offset)>=s.page.entries.size())return {};
        auto& e=s.page.entries[offset];
        if(e.folder) {
            if(e.path.empty() || (s.dragging && e.selected))return {};
            return {e.path,hit,e.shell};
        }
    } else if(hit>=Ancestor && size_t(hit-Ancestor)<s.page.ancestors.size()) {
        auto& path=s.page.ancestors[hit-Ancestor].path;
        if(path.starts_with(L"shell:"))return {};
        return {path,hit,{}};
    }
    if(s.path.empty() || s.dragging)return {};
    return {s.path,-1,{}};
}
// Delegate to the destination's own Shell drop handler. It decides which data
// formats, modifier keys and effects are legal, including conflict dialogs.
class FolderDrop final : public IDropTarget {
    std::atomic<ULONG> refs{1};
    HWND owner;
    int part;
    com_ptr<IDataObject> data;
    com_ptr<IDropTarget> target;
    wstring current;
    DWORD allowed=0;
    ULONGLONG lastEdge=0;
    Call lifetime;
    void mark(int hit) {
        if(auto s=lookup(owner);s && !s->dead) {
            auto& p=s->panes[part];
            if(p.drop!=hit){p.drop=hit;s->redraw(part);}
        }
    }
    void leave() noexcept {
        auto t=std::exchange(target,{});current.clear();mark(0);
        if(t)t->DragLeave();
    }
    HRESULT hover(DWORD keys,POINTL point,DWORD* effect) {
        DWORD request=*effect&allowed;*effect=DROPEFFECT_NONE;
        auto state=lookup(owner);
        if(!data || !state || !state->active || state->dead || stopping) {leave();return S_OK;}
        auto& s=*state;
        auto now=GetTickCount64();
        if(now-lastEdge>95) {
            RECT r{};GetWindowRect(s.panes[part].hwnd,&r);
            int direction=point.y<r.top+s.u(20)?-1:point.y>=r.bottom-s.u(20)?1:0;
            if(direction){scrollTo(s,part,1LL*scrollPos(s,part)+direction*22);lastEdge=now;}
        }
        auto dest=dropAt(s,part,point);
        if(dest.path.empty() || (s.dragging && !_wcsicmp(s.path.c_str(),dest.path.c_str()))) {
            leave();return S_OK;
        }
        HRESULT hr;
        if(!target || dest.path!=current) {
            leave();
            auto item=dest.item?dest.item:destinationItem(dest.path);
            if(s.dead || !item)return S_OK;
            auto candidate=folderTarget(owner,item.get());
            if(!candidate || s.dead)return S_OK;
            hr=candidate->DragEnter(data.get(),keys,point,&request);
            if(FAILED(hr))return S_OK;
            target=candidate;current=dest.path;
        } else {
            auto t=target;
            hr=t->DragOver(keys,point,&request);
        }
        if(FAILED(hr) || s.dead || !s.active || stopping) {leave();return S_OK;}
        *effect=request&allowed;
        mark(*effect?dest.hit:0);return S_OK;
    }
public:
    FolderDrop(HWND h,int n):owner(h),part(n){}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid,void** out) override {
        if(!out)return E_POINTER;
        *out=nullptr;if(iid!=IID_IUnknown && iid!=IID_IDropTarget)return E_NOINTERFACE;
        *out=static_cast<IDropTarget*>(this);AddRef();return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {return ++refs;}
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r=--refs;if(!r)delete this;return r;
    }
    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* object,DWORD keys,POINTL point,DWORD* effect) override {
        if(!effect || !object)return E_POINTER;
        leave();data.copy_from(object);allowed=*effect;
        return DragOver(keys,point,effect);
    }
    HRESULT STDMETHODCALLTYPE DragOver(DWORD keys,POINTL point,DWORD* effect) override {
        if(!effect)return E_POINTER;
        try{return hover(keys,point,effect);}catch(...){leave();*effect=0;return E_FAIL;}
    }
    HRESULT STDMETHODCALLTYPE DragLeave() override {
        leave();data=nullptr;allowed=0;return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Drop(IDataObject* obj,DWORD keys,POINTL point,DWORD* effect) override {
        if(!effect || !obj)return E_POINTER;
        if(FAILED(DragOver(keys,point,effect)) || !target || !*effect) {
            DragLeave();*effect=0;return S_OK;
        }
        auto dest=std::exchange(target,{});current.clear();mark(0);
        data=nullptr;allowed=0;
        HRESULT hr=dest->Drop(obj,keys,point,effect);
        if(auto s=lookup(owner);s && !s->dead)refresh(*s);
        return hr;
    }
};
static void unregisterPane(Pane& p) {
    if(std::exchange(p.registered,false) && p.hwnd)RevokeDragDrop(p.hwnd);
}
static void registerDrops(State& s) {
    // Balance even S_FALSE on the same STA that owns the panes.
    s.ole=SUCCEEDED(OleInitialize(nullptr));
    if(!s.ole){Wh_Log(L"OLE unavailable on this Explorer thread");return;}
    for(int i:{Body,Side}){
        auto& p=s.panes[i];
        com_ptr<IDropTarget> target;
        target.attach(new FolderDrop(s.hwnd,i));
        HRESULT hr=RegisterDragDrop(p.hwnd,target.get());
        p.registered=SUCCEEDED(hr);
        if(FAILED(hr))Wh_Log(L"Drop target %d failed: %08X",i,hr);
    }
}
static com_ptr<IDataObject> selectionData(State& s,int index,IShellItem* expected,DWORD& allowed) {
    if(!expected || s.current!=activeTab(s.hwnd))return {};
    auto f=getFolder(s.current);
    com_ptr<IShellItem> check;
    if(!f || FAILED(f->GetItem(index,IID_PPV_ARGS(check.put()))) ||
        !sameItem(check.get(),expected))return {};
    PITEMID_CHILD id=nullptr;
    if(FAILED(f->Item(index,&id)) || !id)return {};
    DWORD flags=0;
    HRESULT hr=f->GetSelectionState(id,&flags);CoTaskMemFree(id);
    if(FAILED(hr) || !(flags&SVSI_SELECT))return {};
    auto view=f.try_as<IShellView>();
    com_ptr<IDataObject> obj;
    if(!view || FAILED(view->GetItemObject(SVGIO_SELECTION,IID_PPV_ARGS(obj.put()))) || !obj)return {};
    com_ptr<IShellItemArray> set;
    if(FAILED(f->GetSelection(FALSE,set.put())) || !set)return {};
    SFGAOF caps=0;
    if(FAILED(set->GetAttributes(SIATTRIBFLAGS_AND,SFGAO_CANCOPY|SFGAO_CANMOVE|SFGAO_CANLINK,&caps)))return {};
    allowed=((caps&SFGAO_CANCOPY)?DROPEFFECT_COPY:0) |
            ((caps&SFGAO_CANMOVE)?DROPEFFECT_MOVE:0) |
            ((caps&SFGAO_CANLINK)?DROPEFFECT_LINK:0);
    return obj;
}
static void startDrag(State& s,int index,IShellItem* expected) {
    DWORD allowed=0,effect=0;
    auto obj=selectionData(s,index,expected,allowed);
    if(!obj || !allowed || s.dead || !s.active || !s.ole || stopping)return;
    s.dragging=true;
    HRESULT hr=SHDoDragDrop(s.panes[Body].hwnd,obj.get(),nullptr,allowed,&effect);
    s.dragging=false;
    if(FAILED(hr))Wh_Log(L"Shell drag failed: %08X",hr);
    if(!s.dead)refresh(s);
}

static int scrollMax(const State& s,int part) {return part==Side?s.maxScroll:s.page.limit;}
static int scrollPos(const State& s,int part) {return part==Side?s.scroll:s.offsetY;}
static void scrollTo(State& s,int part,long long to) {
    if(!s.active || s.dead || (part!=Side && part!=Body))return;
    int y=int(std::clamp<long long>(to,0,scrollMax(s,part)));
    if(y==scrollPos(s,part))return;
    if(part==Body)cancelRename(s);
    auto& p=s.panes[part];p.hot=0;
    if(part==Side){s.scroll=y;s.redraw(Side);}
    else {
        s.offsetY=y;s.clickIndex=-1;
        if(!s.reload)s.scrollOnly=true;
        s.reload=true;s.schedule();
    }
}
static void wheel(State& s,int part,int delta) {
    auto& fraction=s.panes[part].fraction;
    int rate=part==Side?80:s.style==Icons || s.style==Thumb?104:90;
    int sum=delta*rate+fraction;
    fraction=sum%WHEEL_DELTA;
    scrollTo(s,part,1LL*scrollPos(s,part)-sum/WHEEL_DELTA);
}
static int underPointer(State& s,POINT screen,int fallback) {
    for(int i:{Side,Body}){
        RECT r{};
        if(GetWindowRect(s.panes[i].hwnd,&r) && PtInRect(&r,screen))return i;
    }
    return fallback==Side?Side:Body;
}
static bool scrollMessage(State& s,int source,UINT m,WPARAM w,LPARAM l) {
    if(m==WM_TIMER && (source==Side || source==Body)) {
        auto& pad=s.pad(source);
        if(!pad.timer || w!=pad.timer)return false;
        if(!s.active || s.dead || stopping || !pad.updates){pad.stopTimer();return true;}
        auto updates=pad.updates;
        updates->Update(nullptr);
        if(!pad.viewport || !pad.timer)return true;
        int delta=pad.pixels(pad.y(),s.dpi);
        auto now=GetTickCount64();
        if(delta) {
            pad.last=now;
            if(!s.inMenu && !s.popup)scrollTo(s,source,1LL*scrollPos(s,source)+delta);
        }
        DIRECTMANIPULATION_STATUS status{};
        pad.viewport->GetStatus(&status);
        if(now-pad.last>150 && status!=DIRECTMANIPULATION_RUNNING &&
           status!=DIRECTMANIPULATION_INERTIA) pad.stopTimer();
        return true;
    }
    if(!s.active || s.dead || s.inMenu || s.popup || stopping)return false;
    if(m==DM_POINTERHITTEST || m==WM_POINTERDOWN) {
        UINT32 id=GET_POINTERID_WPARAM(w);
        POINTER_INPUT_TYPE type{};
        if(!GetPointerType(id,&type) || type!=PT_TOUCHPAD)return false;
        POINT pt{};GetCursorPos(&pt);
        int part=underPointer(s,pt,source);
        if(!s.pad(part).contact(id))return false;
        return true;
    }
    if(m==WM_MOUSEWHEEL || m==WM_POINTERWHEEL) {
        // WM_POINTERWHEEL stores the pointer ID in LOWORD, not mouse key flags.
        if((m==WM_MOUSEWHEEL && (GET_KEYSTATE_WPARAM(w)&MK_CONTROL)) ||
           (GetKeyState(VK_CONTROL)&0x8000))return true;
        POINT pt{GET_X_LPARAM(l),GET_Y_LPARAM(l)};
        int part=underPointer(s,pt,source);
        wheel(s,part,GET_WHEEL_DELTA_WPARAM(w));return true;
    }
    if(m==WM_VSCROLL && !l && (source==Body || source==Side || source==-1)) {
        int part=source==Side?Side:Body;
        int step=part==Side?32:30, page=part==Side?std::max(32,height(inParent(s.panes[Side].hwnd,s.hwnd))*96/int(s.dpi)-56):s.page.available;
        long long pos=scrollPos(s,part);
        switch(LOWORD(w)) {
            case SB_LINEUP:pos-=step;break;
            case SB_LINEDOWN:pos+=step;break;
            case SB_PAGEUP:pos-=page;break;
            case SB_PAGEDOWN:pos+=page;break;
            case SB_TOP:pos=0;break;
            case SB_BOTTOM:pos=scrollMax(s,part);break;
            case SB_THUMBTRACK:case SB_THUMBPOSITION:pos=HIWORD(w);break;
            default:return false;
        }
        scrollTo(s,part,pos);return true;
    }
    if(m==WM_GESTURE) {
        GESTUREINFO gi{sizeof gi};
        auto handle=reinterpret_cast<HGESTUREINFO>(l);
        if(!GetGestureInfo(handle,&gi) || gi.dwID!=GID_PAN)return false;
        POINT pt{gi.ptsLocation.x,gi.ptsLocation.y};
        if((gi.dwFlags&GF_BEGIN) || s.panPart<0)s.panPart=underPointer(s,pt,source);
        else scrollTo(s,s.panPart,1LL*scrollPos(s,s.panPart)+MulDiv(s.panY-pt.y,96,s.dpi));
        s.panY=pt.y;
        if(gi.dwFlags&GF_END)s.panPart=-1;
        CloseGestureInfoHandle(handle);return true;
    }
    return false;
}
// A precision touchpad may send wheel input to the focused Shell child even when
// the pointer is on a different pane. Only subclass children of this folder.
static LRESULT CALLBACK nativeWheel(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR owner) {
    Call call;
    if(m==WM_NCDESTROY) {
        RemoveWindowSubclass(h,nativeWheel,id);
        if(auto s=lookup(HWND(owner)))std::erase(s->wheelClients,h);
    } else if(m==WM_MOUSEWHEEL || m==WM_POINTERWHEEL || m==WM_GESTURE ||
              m==DM_POINTERHITTEST || m==WM_POINTERDOWN) {
        if(auto s=lookup(HWND(owner));s && scrollMessage(*s,-1,m,w,l))return 0;
    }
    return DefSubclassProc(h,m,w,l);
}
static void watchWheel(State& s,bool enable) {
    HWND focus=GetFocus();
    if(focus && (!IsChild(s.hwnd,focus) || (focus==s.edit || focus==s.renameEdit)))focus=nullptr;
    for(auto& p:s.panes)if(focus==p.hwnd)focus=nullptr;
    std::array<HWND,4> targets{s.current,s.view,s.items,focus};
    auto& v=s.wheelClients;
    std::erase_if(v,[&](HWND h) {
        if(enable && std::find(targets.begin(),targets.end(),h)!=targets.end())return false;
        if(local(h))RemoveWindowSubclass(h,nativeWheel,UINT_PTR(s.hwnd));
        return true;
    });
    if(!enable)return;
    v.reserve(targets.size());
    for(auto h:targets)if(h && local(h) && IsChild(s.hwnd,h) &&
       std::find(v.begin(),v.end(),h)==v.end() &&
       SetWindowSubclass(h,nativeWheel,UINT_PTR(s.hwnd),DWORD_PTR(s.hwnd)))v.push_back(h);
}
static bool railInput(State& s,int part,UINT m,POINT pt) {
    auto& p=s.panes[part];auto& r=p.rail;
    auto h=p.hwnd;
    if(m==WM_CAPTURECHANGED || m==WM_CANCELMODE) {
        if(r.dragging){r.dragging=false;s.redraw(part);}
        return false;
    }
    if(!s.active || (part!=Body && part!=Side))return false;
    bool inside=PtInRect(&r.bounds,pt) && r.travel()>0;
    if(m==WM_MOUSELEAVE || m==WM_MOUSEMOVE) {
        bool on=m==WM_MOUSEMOVE && inside;
        if(r.hover!=on){r.hover=on;s.redraw(part);}
    }
    if((m==WM_LBUTTONDOWN || m==WM_LBUTTONDBLCLK) && inside) {
        r.anchor=pt.y>=r.head && pt.y<r.head+r.length?pt.y-r.head:r.length/2;
        p.pressed=0;p.hot=0;s.clickIndex=-1;SetCapture(h);
        r.dragging=GetCapture()==h;
        s.redraw(part);
        if(!r.dragging)return true;
    } else if(!r.dragging || (m!=WM_MOUSEMOVE && m!=WM_LBUTTONUP))return false;
    int travel=r.travel();
    if(travel>0) {
        int offset=std::clamp(int(pt.y)-int(r.bounds.top)-r.anchor,0,travel);
        scrollTo(s,part,MulDiv(offset,scrollMax(s,part),travel));
    }
    if(m==WM_LBUTTONUP) {
        r.dragging=false;if(GetCapture()==h)ReleaseCapture();s.redraw(part);
    }
    return true;
}

static void deactivate(State& s,bool destroying=false) {
    if(!s.active) return;
    s.active=false;
    cancelRename(s);
    watchWheel(s,false);
    s.bodyPad.close();s.sidePad.close();
    s.panPart=-1;s.armed=-1;s.dragItem=nullptr;s.waitSelect=false;
    for(auto& p:s.panes){
        if(p.hwnd && GetCapture()==p.hwnd)ReleaseCapture();
        p.rail={};p.drop=0;p.fraction=0;
    }
    hideSearch(s);
    RemovePropW(s.hwnd,kSkin);
    s.items=nullptr;s.current=nullptr;
    s.page=Page{};s.lastItem=nullptr;
    restoreBands(s,destroying);
    s.view=nullptr;
    s.xaml.undo();
    disableGlass(s);
    for(auto& p:s.panes) if(p.hwnd) ShowWindow(p.hwnd,SW_HIDE);
    if(!destroying) {

        s.frame.restore(s.hwnd);
        recalc(s.hwnd);
    }
    s.themeDirty=s.scan=true;
}
static void showReturn(State& s) {
    RECT r{}; GetClientRect(s.hwnd,&r);
    position(s.panes[Return].hwnd,{std::max(0L,r.right-s.u(145)),r.bottom-s.u(27),r.right-s.u(4),r.bottom},
        HWND_TOP,GetWindow(s.hwnd,GW_CHILD)!=s.panes[Return].hwnd);
}
static void nativeMode(State& s,bool enabled) {
    if(s.dead) return;
    s.native=enabled;
    if(enabled) {deactivate(s);showReturn(s);}
    else {ShowWindow(s.panes[Return].hwnd,SW_HIDE);s.schedule();}
}
static void layout(State& s,bool tick) {
    if(s.busy || s.dead || stopping || IsIconic(s.hwnd) || !IsWindowVisible(s.hwnd)) return;
    struct Guard {bool& flag;~Guard(){flag=false;}} guard{s.busy}; s.busy=true;
    UINT dpi=GetDpiForWindow(s.hwnd);
    if(dpi && dpi!=s.dpi) {cancelRename(s);s.dpi=dpi; s.themeDirty=true;}
    if(s.native) {showReturn(s);return;}
    HWND tab=activeTab(s.hwnd);
    HWND view=tab ? findSurface(tab,false):nullptr;
    RECT rc{};GetClientRect(s.hwnd,&rc);
    if(!tab || !view || highContrast() || width(rc)<s.u(420) || height(rc)<s.u(200) ||
       (GetWindowLongPtrW(s.hwnd,GWL_EXSTYLE)&WS_EX_LAYOUTRTL) ||
       !(GetWindowLongPtrW(s.hwnd,GWL_STYLE)&WS_THICKFRAME)) {
        if(!view && !s.logged && s.ticks>3) {
            Wh_Log(L"Native layout retained: no visible, same-thread ShellTabWindowClass / SHELLDLL_DefView");
            s.logged=true;
        }
        deactivate(s);return;
    }
    bool appearing=!s.active;
    if(appearing || tick || s.scan || tab!=s.current) syncInfo(s,tab);
    if(s.dead || s.files<0 || tab!=activeTab(s.hwnd)) {deactivate(s);return;}
    if(appearing) {
        s.active=true;
        SetPropW(s.hwnd,kSkin,(HANDLE)1);
        recalc(s.hwnd);
        if(s.dead) return;
        GetClientRect(s.hwnd,&rc);
        s.reload=true;
        Wh_Log(L"Attached Finder 1.3.0 to %p at %u DPI",s.hwnd,dpi);
    }
    if(s.themeDirty){cancelRename(s);appearance(s);}
    if(s.dead) return;
    if(s.view!=view || !s.items) {
        s.view=view;s.items=findSurface(view,true);s.scan=true;s.reload=true;
    }
    watchWheel(s,true);
    hideBands(s,tab);
    if(s.dead || !s.active) return;
    int w=width(rc),h=height(rc);
    int nominal=s.chrome==Picker?152:s.chrome==Compact?opt.width+30:opt.width;
    int left=std::min(s.u(nominal),std::max(s.u(145),w-s.u(313)));
    int top=s.u(s.chrome==Classic?81:s.chrome==Picker?64:56);
    int bottom=s.chrome==Picker?s.u(64):s.u((opt.status?29:0)+(s.pathBar?28:0));
    int offset=s.chrome==Classic?top:0;
    HWND prior=HWND_TOP;
    auto pin=[&](HWND a,RECT rect){
        if(!a) return;
        position(a,rect,prior,GetWindow(a,GW_HWNDPREV)!=prior);
        prior=a;
    };
    pin(s.panes[Side].hwnd,{0,offset,left,h});
    pin(s.panes[Bar].hwnd,{s.chrome==Classic?0:left,0,w,top});
    if(bottom) pin(s.panes[Bottom].hwnd,{left,h-bottom,w,h});
    else if(IsWindowVisible(s.panes[Bottom].hwnd)) ShowWindow(s.panes[Bottom].hwnd,SW_HIDE);
    RECT body{left,top,w,h-bottom};
    if(!EqualRect(&body,&s.lastBody)) {cancelRename(s);s.lastBody=body;s.scrollOnly=false;s.reload=true;}
    pin(s.panes[Body].hwnd,body);
    if(appearing && !s.dead) {
        bool files=s.bodyPad.init(s.panes[Body].hwnd);
        bool sidebar=s.sidePad.init(s.panes[Side].hwnd);
        Wh_Log(L"Touchpad direct input: files=%d sidebar=%d",files,sidebar);
    }
    if(s.searchOpen) positionSearch(s);
    if(s.glassOn) pin(s.backing,{0,offset,left,h});
    if(s.dead || !s.active) return;
    if(s.scan) {s.scan=false;s.xaml.rescan();}
    if(s.reload || (tick && !(s.ticks%5))) {
        s.reload=false;
        if(auto f=getFolder(tab)) populate(s,f.get());
        else {deactivate(s);return;}
    }
    // The first show can validate an offscreen static child before WM_PAINT.
    // Establish the toolbar hit rectangles now, even if the window is occluded.
    if(!s.dead && s.active && (appearing || s.panes[Bar].hits.empty()))
        RedrawWindow(s.panes[Bar].hwnd,nullptr,nullptr,RDW_INVALIDATE|RDW_UPDATENOW);
    if(s.dead || !s.active) return;
    bool fg=GetForegroundWindow()==s.hwnd;
    if(fg!=s.focused) {s.focused=fg;s.redraw(Side);}
}
struct MenuLine {
    int id{};
    wstring title,icon,key;
    bool enabled=true,checked=false;
    int y=0;
    int size()const{return id?27:11;}
};
using Menu=vector<MenuLine>;
struct FinderMenu {
    State& s;
    Menu lines;
    int hot=-1,offset=0,total=0,view=0;
    static constexpr int pad=16,wide=276;
    FinderMenu(State& state,Menu m,int height):s(state),lines(std::move(m)) {
        for(auto& row:lines){row.y=total;total+=row.size();}
        view=std::min(total,std::max(40,height-2*pad-12));
    }
    int w()const{return s.u(wide);}
    int h()const{return s.u(view+2*pad+12);}
    int which(POINT pt)const{
        if(pt.x<s.u(pad) || pt.x>=w()-s.u(pad))return -1;
        int y=MulDiv(pt.y,96,s.dpi)-pad-6;
        if(y<0 || y>=view)return -1;
        y+=offset;
        for(size_t i=0;i<lines.size();++i) {
            auto& r=lines[i];if(y>=r.y && y<r.y+r.size())return r.enabled&&r.id?int(i):-1;
        }
        return -1;
    }
    void step(int dir){
        int n=int(lines.size()),i=hot;
        if(i<0)i=dir>0?-1:0;
        for(int j=0;j<n;++j) {
            i=(i+dir+n)%n;
            auto& e=lines[i];
            if(e.enabled && e.id) {
                hot=i;
                offset=std::clamp(offset,std::max(0,e.y+e.size()-view),e.y);
                break;
            }
        }
    }
    void draw(HDC dc) {
        // Return is hidden while the Finder surface is active.
        Canvas c(s,Return,w(),h(),dc);
        c.rt->BeginDraw();c.rt->Clear(D2D1::ColorF(0u,0));
        float x=pad,y=pad,a=wide-2*pad,b=view+12;
        for(int i=12;i>=1;--i)c.fill(x-i,y-i+4,a+2*i,b+2*i,11+i,0,.009f+(12-i)*.002f);
        Color paper=0xf8f8f9;
        c.fill(x,y,a,b,11,paper,.995f);
        c.stroke(x+.5f,y+.5f,a-1,b-1,10.5f,0xd0d0d4,.9f);
        c.rt->PushAxisAlignedClip(D2D1::RectF(x,y+6,x+a,y+6+view),D2D1_ANTIALIAS_MODE_ALIASED);
        for(int i=0;i<int(lines.size());i++) {
            auto& e=lines[i];float t=y+6+e.y-offset;
            if(!e.id){c.fill(x+13,t+5,a-26,1,0,c.sub,.26f);continue;}
            bool active=i==hot && e.enabled;
            Color ink=active?0xffffff:e.enabled?c.ink:mix(c.ink,paper,.60f);
            if(active)c.fill(x+5,t,a-10,27,6,opt.accent);
            if(e.checked)c.text(L"\uE73E",x+8,t,25,27,5,ink,true);
            else if(e.id>=ApplyTag && e.id<ApplyTag+4 && e.title==tagNames[e.id-ApplyTag])
                c.circle(x+21,t+13.5f,6,tagColors[e.id-ApplyTag]);
            else if(!e.icon.empty())c.text(e.icon,x+8,t,25,27,5,ink,true);
            c.text(e.title,x+36,t,a-(e.key.empty()?47:106),27,0,ink);
            if(!e.key.empty())c.text(e.key,x+a-67,t,61,27,3,active?ink:c.sub,true);
        }
        c.rt->PopAxisAlignedClip();
        if(total>view)c.fill(x+a-4,y+6+float(offset)*view/total,2,float(view)*view/total,1,c.sub,.6f);
        winrt::check_hresult(c.rt->EndDraw());
    }
    int show(POINT pt,const RECT& work) {
        if(lines.empty() || s.popup || s.dead || !s.active)return 0;
        HWND hMenu=CreateWindowExW(WS_EX_LAYERED|WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,
            L"Static",L"",WS_POPUP|SS_NOTIFY,0,0,w(),h(),s.hwnd,nullptr,GetModuleHandle(nullptr),nullptr);
        if(!hMenu)return 0;
        s.popup=hMenu;
        struct Guard {
            State& state; HWND window;
            ~Guard(){
                if(GetCapture()==window)ReleaseCapture();
                if(state.popup==window)state.popup=nullptr;
                if(IsWindow(window) && GetWindow(window,GW_OWNER)==state.hwnd)DestroyWindow(window);
            }
        } cleanup{s,hMenu};
        POINT pos{std::clamp(pt.x-s.u(pad+3),work.left,std::max(work.left,work.right-w())),
                  std::clamp(pt.y-s.u(pad+2),work.top,std::max(work.top,work.bottom-h()))};
        BitmapDC dc(w(),h());if(!dc.old)return 0;
        auto paintMenu=[&]() {
            draw(dc.dc);
            BLENDFUNCTION blend{AC_SRC_OVER,0,255,AC_SRC_ALPHA};
            SIZE size{w(),h()};POINT zero{};
            return UpdateLayeredWindow(hMenu,nullptr,&pos,&size,dc.dc,&zero,0,&blend,ULW_ALPHA);
        };
        if(!paintMenu())return 0;
        ShowWindow(hMenu,SW_SHOWNOACTIVATE);SetCapture(hMenu);
        int wheelSum=0;
        while(!s.dead && s.active && s.popup==hMenu && !stopping && GetCapture()==hMenu) {
            MSG msg{};
            if(!PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){
                MsgWaitForMultipleObjectsEx(0,nullptr,65,QS_ALLINPUT,MWMO_INPUTAVAILABLE);continue;
            }
            if(msg.message==WM_ACTIVATEAPP && !msg.wParam){DispatchMessageW(&msg);return 0;}
            if(msg.message==WM_QUIT){PostQuitMessage(int(msg.wParam));return 0;}
            int prev=hot,old=offset;
            if(msg.message==WM_KEYDOWN || msg.message==WM_SYSKEYDOWN) {
                switch(msg.wParam) {
                    case VK_UP:step(-1);break;
                    case VK_DOWN:step(1);break;
                    case VK_RETURN:case VK_SPACE:return hot<0?0:lines[hot].id;
                    case VK_ESCAPE:case VK_MENU:case VK_TAB:return 0;
                }
            } else if(msg.message==WM_MOUSEWHEEL || msg.message==WM_POINTERWHEEL) {
                if(msg.message==WM_MOUSEWHEEL && (GET_KEYSTATE_WPARAM(msg.wParam)&MK_CONTROL))continue;
                wheelSum+=GET_WHEEL_DELTA_WPARAM(msg.wParam)*63;
                offset=std::clamp(offset-wheelSum/120,0,total-view);wheelSum%=120;
                hot=-1;
            } else if(msg.message>=WM_MOUSEFIRST && msg.message<=WM_MOUSELAST) {
                POINT q=msg.pt;ScreenToClient(hMenu,&q);
                hot=which(q);
                if(msg.message==WM_LBUTTONUP || msg.message==WM_RBUTTONUP)return hot<0?0:lines[hot].id;
                if((msg.message==WM_LBUTTONDOWN || msg.message==WM_RBUTTONDOWN) &&
                   (q.x<s.u(pad) || q.x>=w()-s.u(pad) || q.y<s.u(pad) || q.y>=h()-s.u(pad)))return 0;
            } else {
                if(msg.message==WM_CANCELMODE && msg.hwnd==hMenu)return 0;
                TranslateMessage(&msg);DispatchMessageW(&msg);
            }
            if((hot!=prev || old!=offset) && !s.dead && !stopping && !paintMenu())return 0;
        }
        return 0;
    }
};
static int finderChoice(State& s,Menu rows) {
    POINT at{};GetCursorPos(&at);
    MONITORINFO mon{sizeof mon};
    if(!GetMonitorInfoW(MonitorFromPoint(at,MONITOR_DEFAULTTONEAREST),&mon))return 0;
    FinderMenu menu(s,std::move(rows),MulDiv(height(mon.rcWork),96,s.dpi));
    return menu.show(at,mon.rcWork);
}
static int menuChoice(State& s,HMENU m) {
    struct Owner {HMENU handle;~Owner(){DestroyMenu(handle);}} owner{m};
    Menu rows;
    int n=GetMenuItemCount(m);
    for(int i=0;i<n;i++) {
        wchar_t title[1024]{};
        MENUITEMINFOW mi{sizeof mi};
        mi.fMask=MIIM_ID|MIIM_FTYPE|MIIM_STATE|MIIM_STRING;mi.dwTypeData=title;mi.cch=1023;
        if(!GetMenuItemInfoW(m,i,TRUE,&mi))continue;
        if(mi.fType&MFT_SEPARATOR)rows.push_back({});
        else rows.push_back({int(mi.wID),title,{},{},!(mi.fState&MFS_DISABLED),bool(mi.fState&MFS_CHECKED)});
    }
    return finderChoice(s,std::move(rows));
}

static void pathMenu(State& s) {
    HMENU m=CreatePopupMenu();
    if(!m) return;
    vector<wstring> segments;
    wstring part=s.path;
    while(!part.empty() && segments.size()<128) {
        AppendMenuW(m,MF_STRING,Parent+segments.size(),part.c_str());
        segments.push_back(part);
        // Avoid PathRemoveFileSpec's MAX_PATH limit.
        if(part.size()<=3 || PathIsRootW(part.c_str())) break;
        size_t last=part.find_last_of(L"\\/");
        if(last==wstring::npos || last==0) break;
        part.resize(last==2 && part[1]==L':'?3:last);
    }
    AppendMenuW(m,MF_STRING,Up,L"Go up one level");
    int id=menuChoice(s,m);
    if(id==Up) browse(s,nullptr,SBSP_PARENT);
    else if(id>=Parent && size_t(id-Parent)<segments.size()) browse(s,segments[id-Parent].c_str());
}
// Send standard Explorer accelerators only for explicit commands on a currently
// foreground folder. Never leave a synthetic modifier down after a short write.
static void shortcut(State& s,WORD mod,WORD key,bool shift=false) {
    if(s.dead || GetForegroundWindow()!=s.hwnd || !IsWindowEnabled(s.hwnd)) return;
    for(int keyCode:{VK_CONTROL,VK_MENU,VK_SHIFT,VK_LWIN,VK_RWIN})
        if(GetAsyncKeyState(keyCode)&0x8000) return;
    INPUT seq[6]{}; UINT n=0;
    auto add=[&](WORD vk,bool up=false){
        auto& x=seq[n++]; x.type=INPUT_KEYBOARD;x.ki.wVk=vk;x.ki.dwFlags=up?KEYEVENTF_KEYUP:0;
    };
    if(mod) add(mod);
    if(shift) add(VK_SHIFT);
    add(key); add(key,true);
    if(shift) add(VK_SHIFT,true);
    if(mod) add(mod,true);
    UINT sent=SendInput(n,seq,sizeof(INPUT));
    if(sent && sent<n) {
        UINT first=std::max(sent,n-sent);
        SendInput(n-first,seq+first,sizeof(INPUT));
    }
}
static bool sameItem(IShellItem* a,IShellItem* b) {
    int order=1;
    return a && b && SUCCEEDED(a->Compare(b,SICHINT_CANONICAL,&order)) && !order;
}
enum MenuCommand {
    ItemOpen=8100,ItemInfo,ItemRename,ItemCopy,ItemCut,ItemDelete,ItemPaste,ItemMore,
    AllItems,PlaceOpen,PlaceInfo
};
static void dispatch(State& s,int id);
static void itemMenu(State& s,int index,IFolderView2* f,IShellItem* item);
static bool validLeafName(const wstring& name) {
    if(name.empty() || name.size()>255 || name==L"." || name==L".." ||
       name.back()==L'.' || name.back()==L' ' ||
       name.find_first_of(L"<>:\"/\\|?*")!=wstring::npos)return false;
    if(std::any_of(name.begin(),name.end(),[](wchar_t c){return c<32;}))return false;
    auto stem=name.substr(0,name.find(L'.'));
    while(!stem.empty() && stem.back()==L' ')stem.pop_back();
    std::transform(stem.begin(),stem.end(),stem.begin(),[](wchar_t c){return wchar_t(towupper(c));});
    if(stem==L"CON"||stem==L"PRN"||stem==L"AUX"||stem==L"NUL")return false;
    if(stem.size()==4 && (stem.starts_with(L"COM")||stem.starts_with(L"LPT")) &&
       ((stem[3]>=L'0'&&stem[3]<=L'9')||stem[3]==0x00b9||stem[3]==0x00b2||stem[3]==0x00b3))return false;
    return true;
}
static bool singleSelection(IFolderView2* f,IShellItem* expected) {
    com_ptr<IShellItemArray> selection;DWORD n=0;
    com_ptr<IShellItem> item;
    return f&&expected&&SUCCEEDED(f->GetSelection(FALSE,selection.put()))&&selection&&
        SUCCEEDED(selection->GetCount(&n))&&n==1&&SUCCEEDED(selection->GetItemAt(0,item.put()))&&
        sameItem(item.get(),expected);
}
static bool renameBounds(State& s,int index,RECT& r) {
    auto& pg=s.page;
    const int n=index-pg.first;
    if(n<0 || pg.columns<1 || size_t(n)>=pg.entries.size())return false;
    float y=float(pg.top)+(n/pg.columns)*pg.step-pg.cut;
    float x=pg.start,span=pg.span,l=0,t=0,w=0;
    if(s.style==Icons || s.style==Thumb) {
        const float step=(span-16)/pg.columns;
        const float a=s.style==Thumb?104.f:float(s.tile);
        l=x+8+(n%pg.columns)*step+5;t=y+7+a+8;w=step-10;
    } else {
        float split=span*(span>=500?.51f:.68f);
        l=x+43;t=y+3;w=(s.style==Details?split:span)-68;
    }
    RECT client{};GetClientRect(s.panes[Body].hwnd,&client);
    r={s.u(int(l)),s.u(int(t)),s.u(int(l+w)),s.u(int(t+23))};
    if(width(r)<s.u(70) || r.top<s.u(pg.top) || r.bottom>client.bottom ||
       r.left<0 || r.right>client.right)return false;
    return true;
}
static bool beginRename(State& s,int index,IShellItem* expected=nullptr) {
    if(s.dead||!s.active||s.current!=activeTab(s.hwnd)||s.dragging)return false;
    int n=index-s.page.first;
    if(n<0||size_t(n)>=s.page.entries.size())return false;
    auto& e=s.page.entries[n];
    auto f=getFolder(s.current);com_ptr<IShellItem> item;
    if(!f||FAILED(f->GetItem(index,IID_PPV_ARGS(item.put())))||!item||
       !sameItem(e.shell.get(),item.get())||(expected&&!sameItem(expected,item.get()))||
       !singleSelection(f.get(),item.get()))return false;
    SFGAOF attr=0;
    if(FAILED(item->GetAttributes(SFGAO_CANRENAME|SFGAO_FILESYSTEM,&attr))||
       (attr&(SFGAO_CANRENAME|SFGAO_FILESYSTEM))!=(SFGAO_CANRENAME|SFGAO_FILESYSTEM))return false;
    auto path=displayName(item.get(),SIGDN_FILESYSPATH);auto slash=path.find_last_of(L"\\/");
    if(path.empty()||slash==wstring::npos||slash+1>=path.size()||diskRoot(path)||path!=e.path)return false;
    auto leaf=path.substr(slash+1);RECT r{};
    if(!renameBounds(s,index,r))return false;
    cancelRename(s);hideSearch(s);
    HWND h=CreateWindowExW(WS_EX_NOPARENTNOTIFY,L"Edit",leaf.c_str(),WS_CHILD|WS_TABSTOP|ES_AUTOHSCROLL,
        0,0,1,1,s.panes[Body].hwnd,nullptr,GetModuleHandleW(nullptr),nullptr);
    if(!h)return false;
    if(!SetWindowSubclass(h,renameProc,1,(DWORD_PTR)s.hwnd)){DestroyWindow(h);return false;}
    s.renameEdit=h;s.renameTab=s.current;s.renameFolder=s.folder;s.renameItem=item;
    s.renamePath=path;s.renameIndex=index;s.renameRect=r;
    SetWindowTheme(h,L"",L"");
    s.renameFont=CreateFontW(-s.u(14),0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
    if(s.renameFont)SendMessageW(h,WM_SETFONT,(WPARAM)s.renameFont,FALSE);
    SendMessageW(h,EM_SETLIMITTEXT,255,0);
    SendMessageW(h,EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELPARAM(s.u(3),s.u(3)));
    const int margin=s.u(3);
    SetWindowPos(h,HWND_TOP,r.left+margin,r.top+margin,width(r)-2*margin,height(r)-2*margin,SWP_SHOWWINDOW);
    s.redraw(Body);SetFocus(h);
    if(GetFocus()!=h){cancelRename(s);return false;}
    auto dot=leaf.find_last_of(L'.');
    SendMessageW(h,EM_SETSEL,0,e.folder||dot==wstring::npos||dot==0?leaf.size():dot);
    return true;
}
static bool renameDestinationAvailable(const wstring& from,const wstring& dest) {
    if(GetFileAttributesW(dest.c_str())==INVALID_FILE_ATTRIBUTES) {
        DWORD err=GetLastError();
        return err==ERROR_FILE_NOT_FOUND;
    }
    if(_wcsicmp(from.c_str(),dest.c_str()))return false;
    // On case-sensitive folders, a case-only target can actually be a different
    // file. Verify file identity before allowing the operation.
    auto open=[](const wstring& path) {
        return CreateFileW(path.c_str(),FILE_READ_ATTRIBUTES,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
            nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS,nullptr);
    };
    HANDLE a=open(from),b=open(dest);BY_HANDLE_FILE_INFORMATION x{},y{};
    bool same=a!=INVALID_HANDLE_VALUE&&b!=INVALID_HANDLE_VALUE&&
        GetFileInformationByHandle(a,&x)&&GetFileInformationByHandle(b,&y)&&
        x.dwVolumeSerialNumber==y.dwVolumeSerialNumber&&x.nFileIndexHigh==y.nFileIndexHigh&&
        x.nFileIndexLow==y.nFileIndexLow;
    if(a!=INVALID_HANDLE_VALUE)CloseHandle(a);
    if(b!=INVALID_HANDLE_VALUE)CloseHandle(b);
    return same;
}
static HRESULT renameFilesystemItem(IShellItem* item,const wstring& from,const wstring& leaf,HWND owner) {
    if(!item||!validLeafName(leaf)||displayName(item,SIGDN_FILESYSPATH)!=from)return E_INVALIDARG;
    auto slash=from.find_last_of(L"\\/");
    if(slash==wstring::npos||slash+1>=from.size())return E_INVALIDARG;
    if(leaf==from.substr(slash+1))return S_OK;
    if(!renameDestinationAvailable(from,from.substr(0,slash+1)+leaf))return HRESULT_FROM_WIN32(ERROR_ALREADY_EXISTS);
    com_ptr<IFileOperation> op;
    BOOL aborted=FALSE;
    HRESULT hr=CoCreateInstance(CLSID_FileOperation,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(op.put()));
    if(FAILED(hr)||!op)return FAILED(hr)?hr:E_FAIL;
    if(owner && FAILED(hr=op->SetOwnerWindow(owner)))return hr;
    if(FAILED(hr=op->SetOperationFlags(FOF_ALLOWUNDO)))return hr;
    if(FAILED(hr=op->RenameItem(item,leaf.c_str(),nullptr)))return hr;
    if(FAILED(hr=op->PerformOperations()))return hr;
    if(FAILED(hr=op->GetAnyOperationsAborted(&aborted)))return hr;
    return aborted?HRESULT_FROM_WIN32(ERROR_CANCELLED):S_OK;
}

static void commitRename(State& s) {
    HWND h=s.renameEdit;
    if(!h)return;
    wchar_t raw[256]{};GetWindowTextW(h,raw,256);wstring leaf(raw);
    if(!validLeafName(leaf)){MessageBeep(MB_ICONWARNING);return;}
    auto from=s.renamePath,folder=s.renameFolder;auto item=s.renameItem;HWND tab=s.renameTab;
    auto slash=from.find_last_of(L"\\/");
    if(slash==wstring::npos||!s.active||s.current!=tab||tab!=activeTab(s.hwnd)||s.folder!=folder||
       !item||displayName(item.get(),SIGDN_FILESYSPATH)!=from) {cancelRename(s,true);return;}
    auto f=getFolder(tab);com_ptr<IShellItem> fresh;
    if(!f||FAILED(f->GetItem(s.renameIndex,IID_PPV_ARGS(fresh.put())))||
       !sameItem(item.get(),fresh.get())||!singleSelection(f.get(),fresh.get())||
       displayName(fresh.get(),SIGDN_FILESYSPATH)!=from){cancelRename(s,true);return;}
    if(leaf==from.substr(slash+1)){cancelRename(s,true);return;}
    auto dest=from.substr(0,slash+1)+leaf;
    if(!renameDestinationAvailable(from,dest)){MessageBeep(MB_ICONWARNING);return;}
    // Use Shell file operations instead of activating the native Explorer rename UI.
    cancelRename(s,true);
    if(FAILED(renameFilesystemItem(fresh.get(),from,leaf,s.hwnd)))MessageBeep(MB_ICONWARNING);
    if(!s.dead)refresh(s);
}
static LRESULT CALLBACK renameProc(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR id,DWORD_PTR owner) {
    Call call;auto s=lookup((HWND)owner);
    if(m==WM_NCDESTROY) {
        RemoveWindowSubclass(h,renameProc,id);
        if(s&&s->renameEdit==h)s->renameEdit=nullptr;
    } else if(s&&s->renameEdit==h&&!s->dead&&!stopping) {
        if(m==WM_GETDLGCODE)return DLGC_WANTALLKEYS|DLGC_WANTCHARS|DLGC_WANTARROWS;
        if(m==WM_CHAR&&(w==VK_RETURN||w==VK_ESCAPE))return 0;
        if(m==WM_KEYDOWN&&w==VK_ESCAPE){cancelRename(*s,true);return 0;}
        if(m==WM_KEYDOWN&&w==VK_RETURN) {
            try{commitRename(*s);}catch(...){MessageBeep(MB_ICONWARNING);cancelRename(*s,true);}
            return 0;
        }
        if(m==WM_KILLFOCUS){cancelRename(*s);return 0;}
    }
    return DefSubclassProc(h,m,w,l);
}
static Menu commands(State& s,bool item,int count,bool canRename,bool canDelete,bool canCopy,bool canCut) {
    if(!item)return {
        {NewFolder,L"New Folder",L"\uE8F4"},
        {ItemPaste,L"Paste",L"\uE77F",L"Ctrl+V",!s.path.empty()},
        {AllItems,L"Select All",L"\uE8B3",L"Ctrl+A",s.files>0},{},
        {Icons,L"View as Icons",L"\uE80A",{},true,s.style==Icons},
        {Details,L"View as List",L"\uEA37",{},true,s.style==Details},
        {List,L"View as Columns",L"\uE8FD",{},true,s.style==List},
        {Thumb,L"View as Gallery",L"\uEB9F",{},true,s.style==Thumb},{},
        {Arrange,L"Sort By\u2026",L"\uE8CB"},
        {Refresh,L"Refresh",L"\uE72C",L"F5"},
        {ItemMore,L"More Options\u2026",L"\uE712"}
    };
    bool one=count==1;
    return {
        {ItemOpen,L"Open",L"\uE8E5",L"Enter",one},
        {ItemInfo,L"Get Info",L"\uE946"},
        {ItemRename,L"Rename",L"\uE8AC",L"F2",one&&canRename},{},
        {ItemCut,L"Cut",L"\uE8C6",L"Ctrl+X",canCut},
        {ItemCopy,one?L"Copy":L"Copy "+std::to_wstring(count)+L" Items",L"\uE8C8",L"Ctrl+C",canCopy},
        {ItemDelete,L"Delete\u2026",L"\uE74D",{},canDelete},{},
        {Share,L"Share\u2026",L"\uE72D"},
        {Tag,L"Tags\u2026",L"\uE8EC"},{},
        {ItemMore,L"More Options\u2026",L"\uE712"}
    };
}
// Only the explicit More Options command displays the platform extension menu.
static void shellCommand(State& s,IShellView* view,bool item,int action) {
    if(s.dead || !view || stopping)return;
    com_ptr<IContextMenu> menu;
    if(FAILED(view->GetItemObject(item?SVGIO_SELECTION:SVGIO_BACKGROUND,IID_PPV_ARGS(menu.put()))) || !menu) {
        MessageBeep(MB_ICONINFORMATION);return;
    }
    HMENU h=CreatePopupMenu();if(!h)return;
    struct Owner {HMENU h;~Owner(){DestroyMenu(h);}} owner{h};
    HRESULT hr=menu->QueryContextMenu(h,0,1,0x6fff,CMF_NORMAL|CMF_CANRENAME);
    if(FAILED(hr) || s.dead)return;
    CMINVOKECOMMANDINFO ci{sizeof ci};ci.hwnd=s.hwnd;ci.nShow=SW_SHOWNORMAL;
    if(action==ItemMore) {
        s.menu3=menu.try_as<IContextMenu3>();s.menu2=menu.try_as<IContextMenu2>();
        POINT pt{};GetCursorPos(&pt);s.inMenu=true;
        int id=TrackPopupMenu(h,TPM_RETURNCMD|TPM_RIGHTBUTTON,pt.x,pt.y,0,s.hwnd,nullptr);
        s.inMenu=false;s.menu3=nullptr;s.menu2=nullptr;
        if(!id || s.dead || stopping)return;
        ci.lpVerb=MAKEINTRESOURCEA(id-1);
    } else {
        switch(action) {
            case ItemCopy:ci.lpVerb="copy";break;
            case ItemCut:ci.lpVerb="cut";break;
            case ItemPaste:ci.lpVerb="paste";break;
            case ItemInfo:ci.lpVerb="properties";break;
            case ItemDelete:
                if(MessageBoxW(s.hwnd,L"Delete the selected items? Some locations do not support the Recycle Bin.",
                               L"Finder Glass",MB_YESNO|MB_DEFBUTTON2|MB_ICONWARNING)!=IDYES || s.dead || stopping)return;
                ci.lpVerb="delete";break;
            default:return;
        }
    }
    if(FAILED(menu->InvokeCommand(&ci)))MessageBeep(MB_ICONINFORMATION);
    if(!s.dead)refresh(s);
}
static bool selectAllItems(IFolderView2* f) {
    int n=0;if(FAILED(f->ItemCount(SVGIO_ALLVIEW,&n)) || n<1)return false;
    // Shell views vary in support for sentinel indices. Supply actual child PIDLs.
    for(int base=0;base<n;base+=128) {
        struct Items {
            std::array<PITEMID_CHILD,128> children{};
            ~Items(){for(auto ptr:children)CoTaskMemFree(ptr);}
        } batch;
        std::array<PCUITEMID_CHILD,128> ids{};
        int size=std::min(128,n-base);
        for(int j=0;j<size;j++){
            if(FAILED(f->Item(base+j,&batch.children[j])) || !batch.children[j])return false;
            ids[j]=batch.children[j];
        }
        if(FAILED(f->SelectAndPositionItems(size,ids.data(),nullptr,SVSI_SELECT))) {
            for(int j=0;j<size;j++) if(FAILED(f->SelectItem(base+j,SVSI_SELECT)))return false;
        }
    }
    return true;
}
static void backgroundMenu(State& s) {
    auto folder=s.folder;HWND tab=s.current;
    int id=finderChoice(s,commands(s,false,0,false,false,false,false));
    if(!id || s.dead || !s.active || tab!=activeTab(s.hwnd) || folder!=s.folder)return;
    auto f=getFolder(tab);if(!f)return;
    if(id==ItemPaste || id==ItemMore)shellCommand(s,f.try_as<IShellView>().get(),false,id);
    else if(id==AllItems) {
        if(!selectAllItems(f.get()))MessageBeep(MB_ICONINFORMATION);
        refresh(s);
    } else if(id==Refresh) {
        if(auto view=f.try_as<IShellView>())view->Refresh();
        refresh(s);
    } else dispatch(s,id);
}
static void placeMenu(State& s,int hit) {
    if(hit<Place || size_t(hit-Place)>=s.places.size())return;
    auto dest=s.places[hit-Place];
    bool disk=!dest.path.starts_with(L"shell:") && !dest.path.starts_with(L"tag:");
    int id=finderChoice(s,{{PlaceOpen,L"Open",L"\uE8E5"},{PlaceInfo,L"Get Info",L"\uE946",{},disk}});
    if(!id || s.dead || !s.active)return;
    if(id==PlaceInfo && disk)SHObjectProperties(s.hwnd,SHOP_FILEPATH,dest.path.c_str(),nullptr);
    else if(id==PlaceOpen && size_t(hit-Place)<s.places.size() && dest.path==s.places[hit-Place].path)dispatch(s,hit);
}

static void fileAction(State& s,int i,bool open,bool context=false,bool keys=false) {
    if(s.dead || !s.active || s.current!=activeTab(s.hwnd)) return;
    auto f=getFolder(s.current);
    if(!f) return;
    if(i<0) {
        f->SelectItem(-1,SVSI_DESELECTOTHERS);
        s.focus=-1;s.clickIndex=-1;refresh(s);return;
    }
    if(i>=s.files) return;
    com_ptr<IShellItem> expected;
    bool selected=false;
    for(auto& e:s.page.entries) if(e.index==i) {expected=e.shell;selected=e.selected;break;}
    com_ptr<IShellItem> item;
    if(FAILED(f->GetItem(i,IID_PPV_ARGS(item.put()))) || !item ||
       ((!keys || open) && !sameItem(expected.get(),item.get()))) {refresh(s);return;}
    if(!context || !selected) {
        DWORD flags=SVSI_SELECT|SVSI_FOCUSED|SVSI_ENSUREVISIBLE|SVSI_SELECTIONMARK;
        if(!open && !context && (GetKeyState(VK_CONTROL)&0x8000)) {
            if(selected) flags&=~SVSI_SELECT;
        } else if(!open && !context && (GetKeyState(VK_SHIFT)&0x8000)) flags|=SVSI_KEYBOARDSELECT;
        else flags|=SVSI_DESELECTOTHERS;
        f->SelectItem(i,flags);
    }
    s.focus=i;
    if(context) {
        itemMenu(s,i,f.get(),item.get());
    } else if(open) {
        auto path=displayName(item.get(),SIGDN_FILESYSPATH);
        SFGAOF flags=0;
        item->GetAttributes(SFGAO_FOLDER|SFGAO_STREAM|SFGAO_LINK,&flags);
        if(diskRoot(path)) {
            if(!browse(s,path.c_str())) MessageBeep(MB_ICONWARNING);
        } else {
            PIDLIST_ABSOLUTE pidl=nullptr;
            if(SUCCEEDED(SHGetIDListFromObject(item.get(),&pidl)) && pidl) {
                if((flags&SFGAO_FOLDER) && !(flags&(SFGAO_LINK|SFGAO_STREAM))) {
                    if(!openPidl(s,pidl,SBSP_ABSOLUTE)) MessageBeep(MB_ICONWARNING);
                } else {
                    // Use the shell's default action. Never build a command line from a file name.
                    SHELLEXECUTEINFOW sei{sizeof sei};
                    sei.fMask=SEE_MASK_IDLIST;sei.lpIDList=pidl;sei.hwnd=s.hwnd;sei.nShow=SW_SHOWNORMAL;
                    ShellExecuteExW(&sei);
                }
                CoTaskMemFree(pidl);
            }
        }
    }
    if(s.dead) return;
    if(keys && s.page.columns) {
        int y=int(std::min<long long>(INT_MAX-s.page.step,1LL*(i/s.page.columns)*s.page.step));
        if(y<s.offsetY) s.offsetY=y;
        else if(y+s.page.step>s.offsetY+s.page.available) s.offsetY=y+s.page.step-s.page.available;
    }
    refresh(s);
}
static void sizeAt(State& s,int clientX) {
    RECT r{};GetClientRect(s.panes[Bottom].hwnd,&r);
    int scale=std::clamp(MulDiv(clientX-r.right,96,s.dpi)+114,0,100);
    int value=40+MulDiv(scale,60,100);
    if(s.tile==value && s.style==Icons) return;
    s.tile=value;s.style=Icons;s.offsetY=0;s.reload=true;
    s.redraw(Bar);s.redraw(Bottom);s.schedule();
}
static void setChrome(State& s,int chrome) {
    hideSearch(s);
    s.chrome=chrome;s.offsetY=0;s.themeDirty=s.reload=true;s.scrollOnly=false;
    loadPlaces(s);s.redrawAll();s.schedule();
}
static void toggleTag(State& s,int color) {
    auto& list=s.tags[color];
    bool changed=false;
    for(auto& e:s.page.entries) if(e.selected && !e.path.empty()) {
        auto found=std::find(list.begin(),list.end(),e.path);
        if(found==list.end()) list.push_back(e.path);
        else list.erase(found);
        changed=true;
    }
    if(!changed) MessageBeep(MB_ICONINFORMATION);
    s.redraw(Body);
}
static void tagList(State& s,int color) {
    auto paths=s.tags[color];
    HMENU m=CreatePopupMenu();if(!m)return;
    AppendMenuW(m,MF_STRING|(s.selected?MF_ENABLED:MF_GRAYED),1,L"Toggle tag on visible selection");
    if(!paths.empty()) AppendMenuW(m,MF_SEPARATOR,0,nullptr);
    for(size_t i=0;i<paths.size();i++)AppendMenuW(m,MF_STRING,2+i,paths[i].c_str());
    int id=menuChoice(s,m);
    if(id==1) toggleTag(s,color);
    else if(id>=2 && size_t(id-2)<paths.size()) {
        auto& path=paths[id-2];
        auto attr=GetFileAttributesW(path.c_str());
        if(attr==INVALID_FILE_ATTRIBUTES) {MessageBeep(MB_ICONWARNING);return;}
        if(attr&FILE_ATTRIBUTE_DIRECTORY) browse(s,path.c_str());
        else {
            PIDLIST_ABSOLUTE pidl=ILCreateFromPathW(path.c_str());
            if(pidl) {SHOpenFolderAndSelectItems(pidl,0,nullptr,0);ILFree(pidl);}
        }
    }
}
static bool shareSelection(State& s) {
    auto f=getFolder(s.current);
    if(!f) return false;
    com_ptr<IContextMenu> menu;
    auto sh=f.try_as<IShellView>();
    if(!sh || FAILED(sh->GetItemObject(SVGIO_SELECTION,IID_PPV_ARGS(menu.put()))) || !menu) return false;
    CMINVOKECOMMANDINFO ci{sizeof ci};
    ci.hwnd=s.hwnd;ci.nShow=SW_SHOWNORMAL;
    ci.lpVerb="Windows.ModernShare";
    return SUCCEEDED(menu->InvokeCommand(&ci));
}
static void itemMenu(State& s,int index,IFolderView2* f,IShellItem* item) {
    com_ptr<IShellItemArray> set;
    DWORD count=0;SFGAOF caps=0;
    if(FAILED(f->GetSelection(FALSE,set.put())) || !set || FAILED(set->GetCount(&count)) || !count)return;
    set->GetAttributes(SIATTRIBFLAGS_AND,SFGAO_CANRENAME|SFGAO_CANDELETE|SFGAO_CANCOPY|SFGAO_CANMOVE,&caps);
    auto folder=s.folder;HWND tab=s.current;
    s.selected=int(count);s.redraw(Bottom);refresh(s);
    int id=finderChoice(s,commands(s,true,int(count),caps&SFGAO_CANRENAME,caps&SFGAO_CANDELETE,
                                    caps&SFGAO_CANCOPY,caps&SFGAO_CANMOVE));
    if(!id || stopping || s.dead || !s.active || folder!=s.folder || tab!=activeTab(s.hwnd))return;
    auto fresh=getFolder(tab);com_ptr<IShellItem> check;
    if(!fresh || FAILED(fresh->GetItem(index,IID_PPV_ARGS(check.put()))) ||
       !sameItem(item,check.get()))return;
    com_ptr<IShellItemArray> now;DWORD current=0;
    if(FAILED(fresh->GetSelection(FALSE,now.put())) || !now || FAILED(now->GetCount(&current)) || current!=count)return;
    for(DWORD i=0;i<count;i++) {
        com_ptr<IShellItem> a,b;
        if(FAILED(set->GetItemAt(i,a.put())) || FAILED(now->GetItemAt(i,b.put())) ||
           !sameItem(a.get(),b.get()))return;
    }
    if(id==ItemOpen)fileAction(s,index,true);
    else if(id==ItemRename) {
        if(!beginRename(s,index,check.get()))MessageBeep(MB_ICONINFORMATION);
    } else if(id==Tag)dispatch(s,Tag);
    else if(id==Share){if(!shareSelection(s))MessageBeep(MB_ICONINFORMATION);}
    else shellCommand(s,fresh.try_as<IShellView>().get(),true,id);
}

static void dispatch(State& s,int id) {
    if(s.dead || stopping || !id) return;
    cancelRename(s);
    if(id==More || id==ViewMenu || id==Arrange || id==Tag) {
        HMENU m=CreatePopupMenu();
        if(!m) return;
        auto cmd=[&](int item,PCWSTR label,bool check=false){
            AppendMenuW(m,MF_STRING|(check?MF_CHECKED:0),item,label);
        };
        auto line=[&]{AppendMenuW(m,MF_SEPARATOR,0,nullptr);};
        if(id==Tag) {
            for(int i=0;i<4;i++) cmd(ApplyTag+i,tagNames[i]);
        } else {
            if(id==Arrange) {
                cmd(SortName,L"Sort by name");cmd(SortDate,L"Sort by date modified");
                cmd(SortSize,L"Sort by size");cmd(SortKind,L"Sort by kind");line();
            }
            if(id==More) {
                cmd(Up,L"Go up one level");cmd(Refresh,L"Refresh");cmd(NewFolder,L"New Folder");
                cmd(ToPC,L"This PC");if(GetLogicalDrives()&4)cmd(SystemDisk,L"Open C:\\");line();
                cmd(Preview,L"Show information",s.preview);cmd(Tag,L"Color tag for visible selection");line();
            }
            cmd(Icons,L"Icons",s.style==Icons);cmd(Details,L"List",s.style==Details);
            cmd(List,L"Path columns",s.style==List);cmd(Thumb,L"Gallery",s.style==Thumb);
            cmd(Smaller,L"Smaller icons");cmd(Bigger,L"Larger icons");line();
            if(s.chrome!=Picker)cmd(PathBar,L"Show path bar",s.pathBar);
            cmd(Classic,L"Centered toolbar",s.chrome==Classic);
            cmd(Compact,L"Compact toolbar",s.chrome==Compact);
            cmd(Picker,L"Open dialog layout",s.chrome==Picker);
            line();cmd(NewTab,L"New tab");cmd(PreviousTab,L"Previous tab");cmd(NextTab,L"Next tab");
            if(s.tabCount>1)cmd(CloseTab,L"Close current tab");
            line();cmd(Native,L"Show native Explorer");
        }
        int choice=menuChoice(s,m);
        if(choice)dispatch(s,choice);
        return;
    }
    if(id>=ApplyTag && id<ApplyTag+4) {toggleTag(s,id-ApplyTag);return;}
    if(id>=SortName && id<=SortKind) {
        if(auto f=getFolder(s.current)) {
            constexpr DWORD propIds[]{10,14,12,4};
            SORTCOLUMN col{{{0xb725f130,0x47ef,0x101a,{0xa5,0xf1,0x02,0x60,0x8c,0x9e,0xeb,0xac}},
                           propIds[id-SortName]},(id==SortName || id==SortKind)?SORT_ASCENDING:SORT_DESCENDING};
            if(FAILED(f->SetSortColumns(&col,1))) MessageBeep(MB_ICONINFORMATION);
            s.offsetY=0;s.focus=-1;refresh(s);
        }
        return;
    }
    if(id>=Classic && id<=Picker) {setChrome(s,id);return;}
    if(id==Share) {
        if(s.selected && shareSelection(s)) return;
        if(s.focus>=0) fileAction(s,s.focus,false,true);
        else MessageBeep(MB_ICONINFORMATION);
        return;
    }
    if(id==Cancel) {setChrome(s,opt.chrome);if(s.chrome==Picker)setChrome(s,Classic);return;}
    if(id==Open) {if(s.focus>=0 && s.selected) fileAction(s,s.focus,true);return;}
    if(id==NewFolder) {nativeMode(s,true);shortcut(s,VK_CONTROL,'N',true);return;}
    if(id>=Ancestor && size_t(id-Ancestor)<s.page.ancestors.size()) {
        auto path=s.page.ancestors[id-Ancestor].path;
        browse(s,path.c_str());return;
    }
    if(id>=Place && size_t(id-Place)<s.places.size()) {
        auto& p=s.places[id-Place];
        if(p.path.starts_with(L"tag:")) {tagList(s,p.path.back()-L'0');return;}
        if(!p.path.empty() && !browse(s,p.path.c_str())) MessageBeep(MB_ICONINFORMATION);
    } else switch(id) {
        case Native: nativeMode(s,!s.native);return;
        case Close: case Zoom: case Minimize: {
            WPARAM cmd=id==Close?SC_CLOSE:id==Minimize?SC_MINIMIZE:IsZoomed(s.hwnd)?SC_RESTORE:SC_MAXIMIZE;
            PostMessageW(s.hwnd,WM_SYSCOMMAND,cmd,0);return;
        }
        case PathBar: s.pathBar=!s.pathBar;s.reload=true;s.redraw(Bottom);s.schedule();return;
        case ToPC: browse(s,L"shell:MyComputerFolder");return;
        case SystemDisk: browse(s,L"C:\\");return;
        case Path: pathMenu(s);break;
        case Back: case Next: case Up:
            browse(s,nullptr,id==Back?SBSP_NAVIGATEBACK:id==Next?SBSP_NAVIGATEFORWARD:SBSP_PARENT);
            break;
        case Search:
            if(!toggleSearch(s)) {nativeMode(s,true);shortcut(s,VK_CONTROL,'F');}
            return;
        case Preview: s.preview=!s.preview;s.offsetY=0;refresh(s);break;
        case CloseTab: if(s.tabCount>1) shortcut(s,VK_CONTROL,'W');return;
        case Refresh: shortcut(s,0,VK_F5);break;
        case PreviousTab: case NextTab: shortcut(s,VK_CONTROL,VK_TAB,id==PreviousTab);break;
        case NewTab: shortcut(s,VK_CONTROL,'T');break;
        case Icons:case Details:case List:case Thumb:case Bigger:case Smaller:
            if(id==Smaller || id==Bigger) {
                s.tile=std::clamp(s.tile+(id==Bigger?8:-8),40,100);
                s.style=Icons;
            } else s.style=id;
            s.offsetY=0;s.focus=-1;s.clickIndex=-1;
            s.redraw(Bar);s.redraw(Bottom);refresh(s);break;
    }
    if(!s.dead) {s.scan=true;s.schedule();}
}
static LRESULT border(State& s,POINT pt) {
    if(IsZoomed(s.hwnd)) return 0;
    RECT r{};GetWindowRect(s.hwnd,&r);
    int t=s.u(5);
    bool l=pt.x<r.left+t, right=pt.x>=r.right-t;
    if(pt.y<r.top+t) return l?HTTOPLEFT:right?HTTOPRIGHT:HTTOP;
    if(pt.y>=r.bottom-t) return l?HTBOTTOMLEFT:right?HTBOTTOMRIGHT:HTBOTTOM;
    return l?HTLEFT:right?HTRIGHT:0;
}
static int at(Pane const& p,POINT pt) {
    for(auto& b:p.hits) if(PtInRect(&b.r,pt)) return b.id;
    return 0;
}
static LRESULT CALLBACK paneProc(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR index,DWORD_PTR owner) {
    Call call;
    auto ref=lookup((HWND)owner);
    if(m==WM_NCDESTROY) {
        RemoveWindowSubclass(h,paneProc,index);
        if(ref) {unregisterPane(ref->panes[index]);ref->panes[index].hwnd=nullptr;}
        return DefSubclassProc(h,m,w,l);
    }
    if(!ref || ref->dead || stopping) return DefSubclassProc(h,m,w,l);
    auto& s=*ref;
    auto& p=s.panes[index];
    POINT pt{GET_X_LPARAM(l),GET_Y_LPARAM(l)};
    if(scrollMessage(s,int(index),m,w,l) || railInput(s,int(index),m,pt))return 0;
    if(index==Bottom && s.active && s.chrome!=Picker) {
        if((m==WM_LBUTTONDOWN || m==WM_LBUTTONDBLCLK) && at(p,pt)==Scale) {
            p.pressed=Scale;SetCapture(h);sizeAt(s,pt.x);return 0;
        }
        if(m==WM_MOUSEMOVE && p.pressed==Scale && GetCapture()==h) {sizeAt(s,pt.x);return 0;}
        if(m==WM_LBUTTONUP && p.pressed==Scale) {
            p.pressed=0;if(GetCapture()==h)ReleaseCapture();return 0;
        }
    }
    if(s.active && !s.popup && (m==WM_RBUTTONUP || m==WM_CONTEXTMENU)) {
        if(m==WM_CONTEXTMENU)ScreenToClient(h,&pt);
        int hit=at(p,pt);
        try {
            if(index==Body && m==WM_CONTEXTMENU && l==-1 && s.focus>=0)hit=FileBase+s.focus;
            if(index==Body && hit>=FileBase)fileAction(s,hit-FileBase,false,true);
            else if(index==Side && hit>=Place)placeMenu(s,hit);
            else backgroundMenu(s);
        } catch(...) {Wh_Log(L"Context menu unavailable");}
        return 0;
    }
    if(index==Body && s.active) try {
        auto hit=at(p,pt);
        if(s.armed>=0) {
            bool move=m==WM_MOUSEMOVE && (w&MK_LBUTTON) &&
                (std::abs(pt.x-s.press.x)>=GetSystemMetricsForDpi(SM_CXDRAG,s.dpi) ||
                 std::abs(pt.y-s.press.y)>=GetSystemMetricsForDpi(SM_CYDRAG,s.dpi));
            if(move || m==WM_LBUTTONUP || m==WM_CANCELMODE || m==WM_CAPTURECHANGED) {
                int i=std::exchange(s.armed,-1);
                auto expected=std::exchange(s.dragItem,{});
                bool single=std::exchange(s.waitSelect,false);
                if(m!=WM_CAPTURECHANGED && GetCapture()==h)ReleaseCapture();
                if(move) {
                    s.clickIndex=-1;s.lastItem=nullptr;startDrag(s,i,expected.get());return 0;
                }
                if(m==WM_LBUTTONUP && single && hit==i+FileBase)fileAction(s,i,false);
                if(m==WM_LBUTTONUP)return 0;
            }
        }
        switch(m) {
            case WM_XBUTTONUP:dispatch(s,GET_XBUTTON_WPARAM(w)==XBUTTON1?Back:Next);return TRUE;
            case WM_LBUTTONDOWN:case WM_LBUTTONDBLCLK:
                if(hit>=FileBase || !hit) {
                    SetFocus(h);
                    int i=hit?hit-FileBase:-1;
                    DWORD now=GetMessageTime();
                    bool twice=i>=0 && s.clickIndex==i && now-s.clickTime<=GetDoubleClickTime() &&
                        std::abs(pt.x-s.clickPoint.x)<=GetSystemMetrics(SM_CXDOUBLECLK) &&
                        std::abs(pt.y-s.clickPoint.y)<=GetSystemMetrics(SM_CYDOUBLECLK);
                    s.clickPoint=pt;s.clickTime=now;s.clickIndex=twice?-1:i;
                    if(twice && !s.page.entries.empty()) {
                        int off=i-s.page.first;
                        if(off<0 || size_t(off)>=s.page.entries.size() ||
                           !sameItem(s.lastItem.get(),s.page.entries[off].shell.get())) twice=false;
                    }
                    if(!twice && i>=s.page.first && size_t(i-s.page.first)<s.page.entries.size())
                        s.lastItem=s.page.entries[i-s.page.first].shell;
                    else s.lastItem=nullptr;
                    // A drag starting on a selected row keeps the whole selection.
                    // Collapse it only on mouse-up if no drag was started.
                    int off=i-s.page.first;
                    bool arm=!twice && i>=0 && off>=0 && size_t(off)<s.page.entries.size() &&
                             s.page.entries[off].shell && !s.dragging && s.ole;
                    bool defer=arm && s.page.entries[off].selected && s.selected>1 && !(w&(MK_CONTROL|MK_SHIFT));
                    auto expected=arm?s.page.entries[off].shell:com_ptr<IShellItem>{};
                    if(!defer)fileAction(s,i,twice);
                    if(arm && !s.dead && s.active) {
                        SetCapture(h);
                        if(GetCapture()==h){s.armed=i;s.press=pt;s.waitSelect=defer;s.dragItem=expected;}
                    }
                    return 0;
                }
                break;
            case WM_GETDLGCODE:return DLGC_WANTARROWS|DLGC_WANTCHARS;
            case WM_KEYDOWN: {
                bool ctrl=(GetKeyState(VK_CONTROL)&0x8000)!=0;
                if(ctrl && (w=='F' || w=='E')) {dispatch(s,Search);return 0;}
                if(ctrl && w=='A'){
                    if(auto f=getFolder(s.current))selectAllItems(f.get());
                    refresh(s);return 0;
                }
                if(ctrl && w=='L') {nativeMode(s,true);return 0;}
                if(w==VK_RETURN && s.focus>=0) {fileAction(s,s.focus,true,false,true);return 0;}
                if(w==VK_BACK) {dispatch(s,Back);return 0;}
                if(w==VK_ESCAPE) {fileAction(s,-1,false);return 0;}
                if((GetKeyState(VK_MENU)&0x8000)!=0) break;
                int i=std::max(0,s.focus);
                int jump=std::max(1,s.page.columns);
                if(w==VK_HOME) i=0;
                else if(w==VK_END) i=s.files-1;
                else if(w==VK_DOWN) i+=jump;
                else if(w==VK_UP) i-=jump;
                else if(w==VK_RIGHT) ++i;
                else if(w==VK_LEFT) --i;
                else if(w==VK_NEXT) i+=jump*s.page.visible;
                else if(w==VK_PRIOR) i-=jump*s.page.visible;
                else if(w==VK_F2) {if(s.focus<0 || !beginRename(s,s.focus))MessageBeep(MB_ICONINFORMATION);return 0;}
                else if(w==VK_DELETE || (ctrl && (w=='V' || w=='C'||w=='X'))) {
                    HWND items=s.items;
                    if(w==VK_DELETE) {
                        nativeMode(s,true);
                        if(local(items)) SetFocus(items);
                        return 0;
                    }
                    if(local(items)) {SetFocus(items);PostMessageW(items,m,w,l);}
                    return 0;
                } else break;
                if(s.files>0) fileAction(s,std::clamp(i,0,s.files-1),false,false,true);
                return 0;
            }
        }
    } catch (...) {Wh_Log(L"File action failed");refresh(s);return 0;}
    switch(m) {
        case WM_PAINT: {
            PAINTSTRUCT ps{}; HDC dc=BeginPaint(h,&ps);
            bool ok=paint(s,index,h,dc);
            EndPaint(h,&ps);
            if(!ok && !s.dead) {
                if(index==Side && s.glassOn) {disableGlass(s);s.redraw(Side);}
                else if(index!=Return) nativeMode(s,true);
            }
            return 0;
        }
        case WM_CTLCOLOREDIT: {
            HDC dc=(HDC)w;
            if((HWND)l==s.renameEdit) {
                Color c=0xffffff;
                SetBkColor(dc,cref(c));SetTextColor(dc,cref(0x27272a));
                SetDCBrushColor(dc,cref(c));return (LRESULT)GetStockObject(DC_BRUSH);
            }
            Color c=s.chrome==Picker?(0xffffff):(0xfafafa);
            SetBkColor(dc,cref(c));SetTextColor(dc,cref(0x27272a));
            SetDCBrushColor(dc,cref(c));
            return (LRESULT)GetStockObject(DC_BRUSH);
        }
        case WM_ERASEBKGND:return TRUE;
        case WM_NCHITTEST: {
            if(s.active) if(auto edge=border(s,pt)) return edge;
            ScreenToClient(h,&pt);
            if(!at(p,pt) && (index==Bar || (index==Side && s.chrome==Compact && pt.y<s.u(50)))) return HTCAPTION;
            return HTCLIENT;
        }
        // Forward nonclient input explicitly. HTTRANSPARENT would let the
        // covered address band or the shell tree receive these drags.
        case WM_NCLBUTTONDOWN: case WM_NCLBUTTONDBLCLK: case WM_NCRBUTTONUP:
            if(s.active) return SendMessageW(s.hwnd,m,w,l);
            break;
        case WM_NCMOUSEMOVE:
            if(p.hot) {p.hot=0;s.redraw(index);}
            break;
        case WM_SETCURSOR:
            switch(LOWORD(l)) {
                case HTLEFT:case HTRIGHT:SetCursor(LoadCursorW(nullptr,IDC_SIZEWE));break;
                case HTTOP:case HTBOTTOM:SetCursor(LoadCursorW(nullptr,IDC_SIZENS));break;
                case HTTOPLEFT:case HTBOTTOMRIGHT:SetCursor(LoadCursorW(nullptr,IDC_SIZENWSE));break;
                case HTTOPRIGHT:case HTBOTTOMLEFT:SetCursor(LoadCursorW(nullptr,IDC_SIZENESW));break;
                default:SetCursor(LoadCursorW(nullptr,p.hot?IDC_HAND:IDC_ARROW));break;
            }
            return TRUE;
        case WM_MOUSEMOVE: {
            TRACKMOUSEEVENT t{sizeof t,TME_LEAVE,h,0};TrackMouseEvent(&t);
            int hit=at(p,pt); if(p.hot!=hit) {p.hot=hit;s.redraw(index);}
            return 0;
        }
        case WM_MOUSELEAVE:p.hot=0;s.redraw(index);return 0;
        case WM_LBUTTONDOWN: case WM_LBUTTONDBLCLK:
            p.pressed=at(p,pt);
            if(p.pressed) {SetCapture(h);s.redraw(index);}
            return 0;
        case WM_CAPTURECHANGED:p.pressed=0;s.redraw(index);return 0;
        case WM_LBUTTONUP: {
            int old=std::exchange(p.pressed,0);
            if(GetCapture()==h) ReleaseCapture();
            if(old && old==at(p,pt)) try {dispatch(s,old);} catch (...) {Wh_Log(L"Command failed");}
            s.redraw(index); return 0;
        }
    }
    return DefSubclassProc(h,m,w,l);
}
static bool addPanes(State& s) {
    for(int i=0;i<PaneCount;i++) {
        HWND h=CreateWindowExW(WS_EX_NOPARENTNOTIFY|WS_EX_NOACTIVATE,L"Static",L"",
            WS_CHILD|WS_CLIPCHILDREN|WS_CLIPSIBLINGS|SS_NOTIFY,0,0,1,1,s.hwnd,nullptr,GetModuleHandleW(nullptr),nullptr);
        if(!h) return false;
        s.panes[i].hwnd=h;
        if(!SetWindowSubclass(h,paneProc,i,(DWORD_PTR)s.hwnd)) return false;
    }
    if(opt.blur) s.backing=CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP|WS_EX_NOPARENTNOTIFY|
        WS_EX_NOACTIVATE|WS_EX_TRANSPARENT,L"Static",L"",WS_CHILD|WS_CLIPSIBLINGS,
        0,0,1,1,s.hwnd,nullptr,GetModuleHandleW(nullptr),nullptr);
    return true;
}
static void teardown(State& s,bool destroying) {
    if(s.dead) return;
    s.dead=true;
    cancelRename(s);
    if(s.popup && GetCapture()==s.popup)ReleaseCapture();
    if(s.inMenu) EndMenu();
    if(s.timer) KillTimer(s.hwnd,s.timer);
    deactivate(s,destroying);
    if(s.edit) {
        RemoveWindowSubclass(s.edit,searchProc,1);
        if(!destroying) DestroyWindow(s.edit);
        s.edit=nullptr;
    }
    for(UINT_PTR i=0;i<PaneCount;i++) {
        unregisterPane(s.panes[i]);
        if(HWND h=std::exchange(s.panes[i].hwnd,nullptr);h && GetParent(h)==s.hwnd) {
            RemoveWindowSubclass(h,paneProc,i);
            if(!destroying) DestroyWindow(h);
        }
    }
    if(!destroying && s.backing && GetParent(s.backing)==s.hwnd) DestroyWindow(s.backing);
    s.backing=nullptr;
    delete static_cast<Ref*>(RemovePropW(s.hwnd,kState));
    if(std::exchange(s.ole,false))OleUninitialize();
}
static LRESULT CALLBACK cabinetProc(HWND h,UINT m,WPARAM w,LPARAM l,DWORD_PTR) {
    Call call;
    auto ref=lookup(h);
    if(m==msgEnd || m==WM_NCDESTROY) {
        if(ref) teardown(*ref,m==WM_NCDESTROY);
        if(m==msgEnd) return 0;
        return DefSubclassProc(h,m,w,l);
    }
    if(stopping) return DefSubclassProc(h,m,w,l);
    if(m==msgInit) {
        if(ref || !cabinet(h)) return 0;
        try {
            ref=std::make_shared<State>(h);
            auto holder=std::make_unique<Ref>(ref);
            if(!SetPropW(h,kState,holder.get())) return 0;
            holder.release();
            loadPlaces(*ref);
            if(ref->dead) return 0;
            if(!addPanes(*ref) || !(ref->timer=SetTimer(h,(UINT_PTR)&msgLayout,440,nullptr))) {
                teardown(*ref,false);return 0;
            }
            registerDrops(*ref);
            ref->schedule();
        } catch (...) {if(ref && lookup(h)) teardown(*ref,false);}
        return 0;
    }
    if(!ref || ref->dead) return DefSubclassProc(h,m,w,l);
    State& s=*ref;
    if(scrollMessage(s,-1,m,w,l))return 0;
    if(s.inMenu && (m==WM_INITMENUPOPUP || m==WM_DRAWITEM || m==WM_MEASUREITEM || m==WM_MENUCHAR)) {
        LRESULT result=0;
        if(s.menu3 && SUCCEEDED(s.menu3->HandleMenuMsg2(m,w,l,&result))) return result;
        if(!s.menu3 && s.menu2 && SUCCEEDED(s.menu2->HandleMenuMsg(m,w,l))) return 0;
    }
    if(m==msgLayout || (m==WM_TIMER && w==s.timer)) {
        if(m==msgLayout) s.queued=false;
        else {
            ++s.ticks;
        }
        try {layout(s,m==WM_TIMER);} catch(...) {
            Wh_Log(L"Layout failed, restoring native frame");
            nativeMode(s,true);
        }
        return 0;
    }
    if(m==WM_THEMECHANGED || m==WM_SETTINGCHANGE || m==WM_DWMCOLORIZATIONCOLORCHANGED ||
       m==WM_DPICHANGED) {s.themeDirty=true;s.schedule();}
    if(m==WM_PARENTNOTIFY && LOWORD(w)==WM_CREATE) s.schedule();
    if(m==WM_SIZE || m==WM_SHOWWINDOW || m==WM_ACTIVATE || m==WM_EXITSIZEMOVE) s.schedule();
    if(m==WM_DEVICECHANGE && !s.busy) {
        s.places.clear();try{loadPlaces(s);}catch(...){}s.redraw(Side);
    }
    if(s.active) {
        if(m==WM_NCCALCSIZE && l) {
            auto r=reinterpret_cast<RECT*>(l);
            if(IsZoomed(h)) {
                MONITORINFO info{sizeof info};
                if(GetMonitorInfoW(MonitorFromRect(r,MONITOR_DEFAULTTONEAREST),&info)) {
                    RECT clipped{};
                    if(IntersectRect(&clipped,r,&info.rcWork)) *r=clipped;
                }
            }
            return 0;
        }
        if(m==WM_NCHITTEST) {
            POINT pt{GET_X_LPARAM(l),GET_Y_LPARAM(l)};
            if(auto edge=border(s,pt)) return edge;
            // The child surfaces own caption hit testing. Returning HTCAPTION
            // here would steal the traffic lights and the active search edit.
            return HTCLIENT;
        }
        if(m==WM_NCLBUTTONDBLCLK && w==HTCAPTION) {dispatch(s,Zoom);return 0;}
        if(m==WM_NCRBUTTONUP && w==HTCAPTION) {
            try {
                int command=finderChoice(s,{{Path,L"Show Enclosing Folders\u2026",L"\uE8B7"},{},
                    {Minimize,L"Minimize",L"\uE921"},{Zoom,IsZoomed(h)?L"Restore":L"Zoom",L"\uE922"},
                    {Close,L"Close Window",L"\uE711",L"Alt+F4"}});
                if(command)dispatch(s,command);
            } catch(...) {Wh_Log(L"Title menu unavailable");}
            return 0;
        }
    }
    return DefSubclassProc(h,m,w,l);
}

// The WinUI layer is deliberately optional. Watch the command bar's connection
// to a XamlRoot on the UI thread, then edit the tree on a later message turn.
// The HWND conversion follows Microsoft.UI.Interop.h. Do not guess a window
// from the foreground HWND, which could belong to a different folder or tab.
static void observeRoot(X::XamlRoot const& root) noexcept try {
    if(stopping || !root) return;
    auto env=root.ContentIslandEnvironment();
    if(!env) return;
    auto id=env.AppWindowId();
    using Convert=HRESULT(WINAPI*)(UINT64,HWND*);
    HWND h=nullptr;
    for(auto module:{L"Microsoft.Internal.FrameworkUdk.dll",L"Microsoft.UI.Windowing.Core.dll"}) {
        if(auto dll=GetModuleHandleW(module)) {
            auto convert=reinterpret_cast<Convert>(GetProcAddress(dll,"Windowing_GetWindowFromWindowId"));
            if(convert && SUCCEEDED(convert(id.Value,&h)) && h) break;
        }
    }
    if(!h) return;
    h=GetAncestor(h,GA_ROOT);
    auto s=lookup(h);
    if(!s || s->dead) return;
    auto& roots=s->xaml.roots;
    std::erase_if(roots,[](auto const& r){return !r.get();});
    if(roots.size()<16 && std::none_of(roots.begin(),roots.end(),[&](auto& r){return r.get()==root;})) {
        roots.push_back(winrt::make_weak(root));
        Wh_Log(L"WinUI 3 root attached to %p",h);
    }
    s->scan=true;s->schedule();
} catch(...) {Wh_Log(L"WinUI root skipped: %08X",winrt::to_hresult().value);}

using ManagerFn=void(*)(void*,void* const*);
static ManagerFn managerOriginal;
static void managerChanged(void* self,void* const* arg) {
    Call call;
    managerOriginal(self,arg);
    if(stopping || !arg || !*arg) return;
    try {
        F::IInspectable unknown{nullptr};
        winrt::copy_from_abi(unknown,*arg);
        if(auto e=unknown.try_as<X::FrameworkElement>()) observeRoot(e.XamlRoot());
    } catch(...) {}
}
// MSVC x64 non-static method ABI: this, return storage for fire_and_forget,
// then indirect by-value C++/WinRT handles. Retain the root before the callee
// consumes the by-value argument. Match only the two exact signatures below.
using ChangedFn=void*(*)(void*,void*,void* const*,void*);
static ChangedFn changedOriginal[2];
template<int V> static void* rootChanged(void* self,void* result,void* const* sender,void* args) {
    Call call;
    X::XamlRoot keep{nullptr};
    if(!stopping && sender && *sender) winrt::copy_from_abi(keep,*sender);
    void* out=changedOriginal[V](self,result,sender,args);
    if(keep) observeRoot(keep);
    return out;
}
static DWORD WINAPI resolveSymbols(void*) noexcept try {
    HMODULE dll=nullptr;
    while(!stopping && !GetModuleHandleExW(0,L"FileExplorerExtensions.dll",&dll))
        if(WaitForSingleObject(quitEvent,650)!=WAIT_TIMEOUT) return 0;
    if(!dll) return 0;
    // Keep this module referenced for as long as the detours exist.
    extensions=dll;
    WindhawkUtils::SYMBOL_HOOK hooks[]{
        {{LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::CommandBarManager::CommandBar(struct winrt::Microsoft::UI::Xaml::Controls::CommandBar const &))"},
         &managerOriginal,managerChanged,true},
        {{LR"(public: struct winrt::fire_and_forget __cdecl winrt::FileExplorerExtensions::implementation::CommandBarControl::OnDpiChanged(struct winrt::Microsoft::UI::Xaml::XamlRoot,struct winrt::Microsoft::UI::Xaml::XamlRootChangedEventArgs))"},
         &changedOriginal[0],rootChanged<0>,true},
        {{LR"(public: struct winrt::fire_and_forget __cdecl winrt::FileExplorerExtensions::implementation::CommandBarControl_Wave1::OnDpiChanged(struct winrt::Microsoft::UI::Xaml::XamlRoot,struct winrt::Microsoft::UI::Xaml::XamlRootChangedEventArgs))"},
         &changedOriginal[1],rootChanged<1>,true}
    };
    if(stopping) return 0;
    Wh_Log(L"Resolving optional FileExplorerExtensions.dll symbols");
    bool ok=WindhawkUtils::HookSymbols(dll,hooks,ARRAYSIZE(hooks));
    if(!stopping && ok && (managerOriginal || changedOriginal[0] || changedOriginal[1]) &&
        Wh_ApplyHookOperations()) {
        Wh_Log(L"WinUI hooks ready. Resize the window or open a new folder window to discover its root.");
    } else if(!stopping) Wh_Log(L"WinUI symbols unavailable. Keeping HWND frame only.");
    return 0;
} catch(...) {
    Wh_Log(L"Optional symbol resolver failed. Keeping HWND frame only.");return 0;
}
static void attach(HWND h) {
    if(stopping || !cabinet(h) || GetPropW(h,kState)) return;
    if(WindhawkUtils::SetWindowSubclassFromAnyThread(h,cabinetProc,0)) {
        if(stopping) WindhawkUtils::RemoveWindowSubclassFromAnyThread(h,cabinetProc);
        else PostMessageW(h,msgInit,0,0);
    }
}
static HWND WINAPI createWindow(DWORD ex,LPCWSTR cls,LPCWSTR title,DWORD style,int x,int y,
                              int w,int h,HWND parent,HMENU menu,HINSTANCE instance,LPVOID arg) {
    HWND result=createOriginal(ex,cls,title,style,x,y,w,h,parent,menu,instance,arg);
    if(result && !(style&WS_CHILD) && !stopping) {
        DWORD err=GetLastError();
        {Call call;attach(result);}
        SetLastError(err);
    }
    return result;
}
static BOOL CALLBACK visit(HWND h,LPARAM removing) {
    DWORD pid=0;
    GetWindowThreadProcessId(h,&pid);
    if(pid!=GetCurrentProcessId() || !isClass(h,L"CabinetWClass")) return TRUE;
    if(!removing) attach(h);
    else {
        if(GetPropW(h,kState)) SendMessageW(h,msgEnd,0,0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(h,cabinetProc);
    }
    return TRUE;
}
template<class Fn> static bool hook(Fn target,Fn replacement,Fn& original) {
    return Wh_SetFunctionHook(reinterpret_cast<void*>(target),reinterpret_cast<void*>(replacement),
                              reinterpret_cast<void**>(&original));
}
} // namespace fg

BOOL Wh_ModInit() {
    using namespace fg;
    readOptions();
    msgInit=RegisterWindowMessageW(L"Windhawk.FinderGlass.init." WH_MOD_ID);
    msgEnd=RegisterWindowMessageW(L"Windhawk.FinderGlass.end." WH_MOD_ID);
    msgLayout=RegisterWindowMessageW(L"Windhawk.FinderGlass.layout." WH_MOD_ID);
    if(!msgInit || !msgEnd || !msgLayout) return FALSE;
    if(!hook(CreateWindowExW,createWindow,createOriginal) ||
       !hook(DwmSetWindowAttribute,setDwm,dwmOriginal)) {
        Wh_Log(L"Core hooks could not be installed");return FALSE;
    }
    Wh_Log(L"Finder Glass initialized for x64 Explorer");
    return TRUE;
}
void Wh_ModAfterInit() {
    using namespace fg;
    EnumWindows(visit,0);
    if(opt.xaml) {
        quitEvent=CreateEventW(nullptr,TRUE,FALSE,nullptr);
        if(quitEvent) resolver=CreateThread(nullptr,0,resolveSymbols,nullptr,0,nullptr);
        if(!resolver) Wh_Log(L"Could not start optional symbol resolver");
    }
}
BOOL Wh_ModSettingsChanged(BOOL* reload) {
    *reload=TRUE;return TRUE;
}
void Wh_ModBeforeUninit() {
    using namespace fg;
    stopping=true;
    if(quitEvent) SetEvent(quitEvent);
    EnumWindows(visit,1);
    if(resolver) {WaitForSingleObject(resolver,INFINITE);CloseHandle(resolver);resolver=nullptr;}
    if(quitEvent) {CloseHandle(quitEvent);quitEvent=nullptr;}
    // Wait for nested menu loops and any racing window creation to unwind.
    while(calls.load()) Sleep(10);
    EnumWindows(visit,1);
}
void Wh_ModUninit() {
    using namespace fg;
    // Windhawk has removed the function hooks. The final sweep covers a
    // cabinet which was being constructed during the first enumeration.
    dwmOriginal=DwmSetWindowAttribute;
    EnumWindows(visit,1);
    while(calls.load()) Sleep(10);
    if(extensions) {FreeLibrary(extensions);extensions=nullptr;}
    Wh_Log(L"Finder Glass detached");
}

