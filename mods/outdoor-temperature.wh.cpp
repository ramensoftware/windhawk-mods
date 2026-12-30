// ==WindhawkMod==
// @id              outdoor-temperature
// @name            Outdoor Temperature
// @description     Show outdoor temperature in °C or °F with adaptive colors in the system tray or on the taskbar.
// @version         1.3
// @author          KontataGood
// @github          https://github.com/KontataGood
// @homepage        https://github.com/KontataGood/outdoor-temperature
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Outdoor Temperature

See the current outdoor temperature beside your clock or on the primary
taskbar. Choose a city and switch between Celsius and Fahrenheit. No API key
is required. Designed for Windows 11 x64.

## First setup

1. Open **Settings** and enter a **City**. Local spellings are supported.
2. Add a two-letter **Country code** such as GB or US to narrow the search.
   The first matching location is used.
3. Save settings and hover over the tray icon to check the city, region,
   country and temperature to one decimal place.

## Choose where the temperature appears

- **System tray** shows the rounded number. Drag the icon from the hidden
  icons menu to keep it near the clock. Windows controls its position.
- **Left edge**, **Center** and **Left of the notification area** show the
  number and unit on a dark rounded background. Clicks pass through to
  the buttons underneath. The overlay does not reserve taskbar space.

To place the reading beside the tray, choose **Left of the notification area**
and start with **Horizontal offset** set to 0. Try -24 to move left or 24 to
move right. The offset scales with display DPI and only affects the overlay.

## Reading the colors

The digits blend from icy blue at -15 °C (5 °F) through mint at 10 °C
(50 °F) and gold at 20 °C (68 °F) to orange at 30 °C (86 °F) and coral at
40 °C (104 °F). Switching units preserves the color for the same temperature.

## Updates and troubleshooting

- **…** means the first weather request is in progress.
- **?** means the city is missing, the search found no match or the weather
  service could not be reached. Hover in tray mode for details. Try another
  spelling and check the country code. Failed requests retry after two minutes.
- If the overlay is hidden, check the primary horizontal taskbar outside
  full-screen apps. Switch to tray mode to verify the weather lookup.

## Data and privacy

The mod sends the city and optional country code to
[Open-Meteo Geocoding](https://open-meteo.com/en/docs/geocoding-api).
It keeps the matched coordinates in memory and requests the current
two-meter air temperature every 15 minutes. This is a model estimate for
the area. The mod does not access device GPS.

Weather by [Open-Meteo](https://open-meteo.com/). Location data by
[GeoNames](https://www.geonames.org/).

[Source code](https://github.com/KontataGood/outdoor-temperature) ·
[Report an issue](https://github.com/KontataGood/outdoor-temperature/issues)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- City: ""
  $name: City
  $description: Enter a city in English or its local language.
- Country: ""
  $name: Country code (optional)
  $description: Two letters, e.g. US, GB or RU
- Unit: celsius
  $name: Temperature unit
  $options:
  - celsius: Celsius (°C)
  - fahrenheit: Fahrenheit (°F)
- Position: tray
  $name: Taskbar position
  $options:
  - tray: System tray near the clock
  - left: Left edge
  - center: Center
  - right: Left of the notification area
- Offset: 0
  $name: Horizontal offset
  $description: Positive moves right, negative moves left. Ignored in tray mode.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <string>
#include <cmath>
using namespace std;
// The worker owns the tray icon. The event wakes it during shutdown or reload.
static HANDLE stopEvent,worker;

// Copy the Windhawk string before releasing it, then trim spaces and tabs.
static wstring setting(PCWSTR key){
    auto p=Wh_GetStringSetting(key);
    wstring s=p?p:L"";
    Wh_FreeStringSetting(p);
    auto i=s.find_first_not_of(L" \t");
    return i==wstring::npos?L"":s.substr(i,s.find_last_not_of(L" \t")-i+1);
}
// Percent-encode UTF-8 bytes so Cyrillic names and spaces are safe in a URL.
static wstring encode(const wstring& s){
    char bytes[1024];
    int n=WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),bytes,sizeof bytes,nullptr,nullptr);
    wstring out;
    for(int i=0;i<n;i++){
        wchar_t b[4];
        swprintf(b,4,L"%%%02X",(unsigned char)bytes[i]);
        out+=b;
    }
    return out;
}
// Read a small HTTP 200 response and convert UTF-8 to Windows wide characters.
static wstring fetch(wstring url){
    auto p=Wh_GetUrlContent(url.c_str(),nullptr);
    wstring result;
    if(p && p->statusCode==200 && p->data && p->length<100000){
        result.resize(p->length);
        result.resize(MultiByteToWideChar(CP_UTF8,0,p->data,(int)p->length,result.data(),(int)p->length));
    }
    Wh_FreeUrlContent(p);
    return result;
}
// Extract simple strings or decimal numbers from the expected Open-Meteo response only.
static wstring field(const wstring& s,wstring key){
    auto pos=s.find(L"\""+key+L"\"");
    if(pos==wstring::npos)return {};
    pos=s.find(L':',pos+key.size()+2);
    if(pos==wstring::npos)return {};
    pos=s.find_first_not_of(L" \r\n\t",pos+1);
    if(pos==wstring::npos)return {};
    if(s[pos]==L'"'){
        ++pos;
        return s.substr(pos,s.find(L'"',pos)-pos);
    }
    return s.substr(pos,s.find_first_not_of(L"-0123456789.",pos)-pos);
}
static HANDLE overlayThread;
// Use physical temperature before converting the display unit to Fahrenheit.
static constexpr COLORREF background=RGB(25,29,37);
static constexpr COLORREF neutral=RGB(203,213,225);
static COLORREF temperatureColor(double c){
    static constexpr struct Stop { double c; int r,g,b; } stops[]={
        {-15,104,181,255}, {0,127,221,255}, {10,130,234,207},
        {20,255,225,129}, {30,255,164,88}, {40,255,126,94}
    };
    for(int i=1;i<6;i++){
        const auto& a=stops[i-1];
        const auto& b=stops[i];
        if(c<=b.c){
            double t=fmax(0.0,(c-a.c)/(b.c-a.c));
            auto mix=[t](int x,int y){return (int)lround(x+(y-x)*t);};
            return RGB(mix(a.r,b.r),mix(a.g,b.g),mix(a.b,b.b));
        }
    }
    return RGB(255,126,94);
}
static COLORREF captionColor=neutral;
static SRWLOCK lockText=SRWLOCK_INIT;
static wchar_t caption[32]=L"…";
static wstring position;
static int offset;
static bool fahrenheit;

// Keep the overlay responsive while the weather thread waits for the network.
static DWORD WINAPI overlay(void*){
    auto user=GetModuleHandleW(L"user32.dll");
    auto setDpi=(DPI_AWARENESS_CONTEXT(WINAPI*)(DPI_AWARENESS_CONTEXT))GetProcAddress(user,"SetThreadDpiAwarenessContext");
    auto windowDpi=(UINT(WINAPI*)(HWND))GetProcAddress(user,"GetDpiForWindow");
    if(setDpi)setDpi(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HWND panel=CreateWindowExW(WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW,
        L"STATIC",L"",WS_POPUP,0,0,0,0,nullptr,nullptr,nullptr,nullptr);
    if(!panel)return 1;
    auto dc=CreateCompatibleDC(nullptr);
    auto brush=CreateSolidBrush(background);
    RECT previous{};
    wstring last; COLORREF lastColor=neutral;
    for(;;){
        MSG msg;
        while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE))DispatchMessageW(&msg);
        HWND bar=FindWindowW(L"Shell_TrayWnd",nullptr);
        RECT r{},tray{};
        if(bar && IsWindowVisible(bar) && GetWindowRect(bar,&r) && r.right-r.left>r.bottom-r.top){
            int dpi=windowDpi?windowDpi(bar):96;
            int width=MulDiv(72,dpi,96),height=MulDiv(28,dpi,96);
            int x=r.left+8;
            if(position==L"center")x=(r.left+r.right-width)/2;
            if(position==L"right"){
                HWND area=FindWindowExW(bar,nullptr,L"TrayNotifyWnd",nullptr);
                x=(area && GetWindowRect(area,&tray)?tray.left:r.right-MulDiv(220,dpi,96))-width-8;
            }
            x=(int)fmax(r.left,fmin(r.right-width,double(x)+MulDiv(offset,dpi,96)));
            int y=(r.top+r.bottom-height)/2;
            // Hide when a full-screen window covers this part of the taskbar.
            HWND under=WindowFromPoint({x+width/2,y+height/2});
            if(under!=panel && under!=bar && GetAncestor(under,GA_ROOT)!=bar){
                ShowWindow(panel,SW_HIDE);
            }else{
                wchar_t copy[32];
                AcquireSRWLockShared(&lockText);
                lstrcpynW(copy,caption,32); COLORREF color=captionColor;
                ReleaseSRWLockShared(&lockText);
                RECT bounds{x,y,x+width,y+height};
                if(lastColor!=color || last!=copy || !EqualRect(&bounds,&previous) || !IsWindowVisible(panel)){
                    HDC screen=GetDC(nullptr);
                    auto bitmap=CreateCompatibleBitmap(screen,width,height);
                    auto old=SelectObject(dc,bitmap);
                    auto font=CreateFontW(-height*3/5,0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Segoe UI");
                    auto before=SelectObject(dc,font);
                    RECT box{0,0,width,height};
                    constexpr COLORREF key=RGB(255,0,255);
                    SetDCBrushColor(dc,key);
                    FillRect(dc,&box,(HBRUSH)GetStockObject(DC_BRUSH));
                    auto oldBrush=SelectObject(dc,brush);
                    auto oldPen=SelectObject(dc,GetStockObject(NULL_PEN));
                    RoundRect(dc,0,0,width+1,height+1,height*2/3,height*2/3);
                    SelectObject(dc,oldPen);SelectObject(dc,oldBrush);
                    SetBkMode(dc,TRANSPARENT);
                    SetTextColor(dc,color);
                    DrawTextW(dc,copy,-1,&box,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
                    POINT dest{x,y},source{};
                    SIZE size{width,height};
                    
                    UpdateLayeredWindow(panel,screen,&dest,&size,dc,&source,key,nullptr,ULW_COLORKEY);
                    SetWindowPos(panel,HWND_TOPMOST,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_SHOWWINDOW|SWP_NOACTIVATE);
                    SelectObject(dc,before);SelectObject(dc,old);
                    DeleteObject(font);DeleteObject(bitmap);ReleaseDC(nullptr,screen);
                    lastColor=color;last=copy;previous=bounds;
                }
                // Explorer may raise the taskbar above an already topmost popup.
                // Reset the topmost flag only when the taskbar is actually above us.
                for(HWND above=GetWindow(panel,GW_HWNDPREV);above;above=GetWindow(above,GW_HWNDPREV)){
                    if(above==bar){
                        UINT flags=SWP_NOACTIVATE|SWP_NOMOVE|SWP_NOSIZE;
                        SetWindowPos(panel,HWND_NOTOPMOST,0,0,0,0,flags);
                        SetWindowPos(panel,HWND_TOPMOST,0,0,0,0,flags);
                        break;
                    }
                }
            }
        }else ShowWindow(panel,SW_HIDE);
        if(MsgWaitForMultipleObjects(1,&stopEvent,FALSE,350,QS_ALLINPUT)==WAIT_OBJECT_0)break;
    }
    DeleteObject(brush);DeleteDC(dc);DestroyWindow(panel);
    return 0;
}
// Render the temperature as a square icon. The tooltip keeps the decimal value.
static void show(HWND window,wstring label,wstring tip,COLORREF color=neutral){
    if(position!=L"tray"){
        if(label!=L"?" && label!=L"…")label+=fahrenheit?L" °F":L" °C";
        AcquireSRWLockExclusive(&lockText);
        lstrcpynW(caption,label.c_str(),32); captionColor=color;
        ReleaseSRWLockExclusive(&lockText);
        return;
    }
    HDC dc=CreateCompatibleDC(nullptr);
    BITMAPINFO bi{};
    bi.bmiHeader={sizeof(BITMAPINFOHEADER),64,-64,1,32,BI_RGB};
    void* bits=nullptr;
    auto bmp=CreateDIBSection(dc,&bi,DIB_RGB_COLORS,&bits,nullptr,0);
    if(!bmp){DeleteDC(dc);return;}
    auto old=SelectObject(dc,bmp);
    RECT r{0,0,64,64};
    auto brush=CreateSolidBrush(background);
    FillRect(dc,&r,brush);
    DeleteObject(brush);
    SetBkMode(dc,TRANSPARENT);
    SetTextColor(dc,color);
    auto font=CreateFontW(-55,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Arial");
    auto prev=SelectObject(dc,font);
    SIZE size{};
    GetTextExtentPoint32W(dc,label.c_str(),(int)label.size(),&size);
    // Compress only the horizontal axis to fit negative temperatures such as -25.
    if(size.cx>60){
        SetMapMode(dc,MM_ANISOTROPIC);
        SetWindowExtEx(dc,size.cx,64,nullptr);
        SetViewportExtEx(dc,60,64,nullptr);
        SetViewportOrgEx(dc,2,0,nullptr);
        r.right=size.cx;
    }
    DrawTextW(dc,label.c_str(),-1,&r,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    // Finish GDI drawing before setting the alpha channel of every pixel to opaque.
    GdiFlush();
    for(int i=0;i<4096;i++)((DWORD*)bits)[i]|=0xff000000;
    SelectObject(dc,prev);SelectObject(dc,old);
    DeleteObject(font);DeleteDC(dc);
    WORD zeros[256]{};
    ICONINFO info{TRUE,0,0,CreateBitmap(64,64,1,1,zeros),bmp};
    NOTIFYICONDATAW d{sizeof(d)};
    d.hWnd=window;d.uID=1;d.uFlags=NIF_ICON|NIF_TIP;
    d.hIcon=CreateIconIndirect(&info);
    DeleteObject(info.hbmMask);DeleteObject(bmp);
    lstrcpynW(d.szTip,tip.c_str(),128);
    // Add the icon on first use or if the shell has lost it.
    if(!Shell_NotifyIconW(NIM_MODIFY,&d))Shell_NotifyIconW(NIM_ADD,&d);
    DestroyIcon(d.hIcon);
}
// Keep network requests off the Explorer UI thread.
static DWORD WINAPI run(void*){
    // A message-only window gives the tray icon a unique owner without a visible window.
    HWND w=CreateWindowExW(0,L"STATIC",L"",0,0,0,0,0,HWND_MESSAGE,nullptr,nullptr,nullptr);
    if(!w)return 1;
    position=setting(L"Position");
    if(position.empty())position=L"tray";
    offset=Wh_GetIntSetting(L"Offset");
    fahrenheit=setting(L"Unit")==L"fahrenheit";
    if(position!=L"tray"){
        overlayThread=CreateThread(nullptr,0,overlay,nullptr,0,nullptr);
        if(!overlayThread)position=L"tray";
    }
    auto city=setting(L"City"),country=setting(L"Country");
    wstring url,place;
    ULONGLONG next=0;
    wstring label=L"…",tip=L"Loading weather";
    COLORREF color=neutral;
    do{
        if(GetTickCount64()>=next){
            show(w,label,tip,color);
            color=neutral;label=L"?";tip=L"Enter a city in Windhawk settings";
            // Resolve the first matching city once and reuse its coordinates until reload.
            if(!city.empty() && url.empty()){
                // Open-Meteo can miss Cyrillic city names in its English index.
                auto query=L"&name="+encode(city)+(country.empty()?L"":L"&countryCode="+encode(country));
                auto geo=fetch(L"https://geocoding-api.open-meteo.com/v1/search?count=1&language=en"+query);
                if(field(geo,L"latitude").empty() && city.find_first_not_of(L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ -")!=wstring::npos)
                    geo=fetch(L"https://geocoding-api.open-meteo.com/v1/search?count=1&language=ru"+query);
                auto lat=field(geo,L"latitude"),lon=field(geo,L"longitude");
                tip=geo.empty()?L"Lookup failed. Check your connection and country code.":L"City not found";
                if(!lat.empty()&&!lon.empty()){
                    place=field(geo,L"name")+L", "+field(geo,L"admin1")+L" "+field(geo,L"country_code");
                    url=L"https://api.open-meteo.com/v1/forecast?current=temperature_2m&latitude="+lat+L"&longitude="+lon;
                }
            }
            if(!url.empty() && WaitForSingleObject(stopEvent,0)==WAIT_TIMEOUT){
                auto data=fetch(url);
                // Start at the current object to skip the temperature unit in current_units.
                auto i=data.find(L"\"current\"");
                auto t=i==wstring::npos?wstring():field(data.substr(i),L"temperature_2m");
                tip=place+L" — Weather unavailable";
                if(!t.empty()){
                    double temp=wcstod(t.c_str(),nullptr);
                    color=temperatureColor(temp);
                    // Open-Meteo returns Celsius. Convert before rounding for display.
                    if(fahrenheit)temp=temp*1.8+32;
                    wchar_t value[32];
                    swprintf(value,32,L"%.1f °%lc",temp,fahrenheit?L'F':L'C');
                    label=to_wstring(lround(temp));
                    tip=place+L"\n"+value+L" · Open-Meteo";
                }
            }
            // Refresh after 15 minutes, retry errors after 2 minutes, or idle if no city is set.
            next=GetTickCount64()+(city.empty()?86400000:label==L"?"?120000:900000);
        }
        // Restore a missing icon every 30 seconds without fetching new weather.
        show(w,label,tip,color);
    }while(WaitForSingleObject(stopEvent,30000)==WAIT_TIMEOUT);
    NOTIFYICONDATAW d{sizeof(d)};
    d.hWnd=w;d.uID=1;
    if(overlayThread){
        WaitForSingleObject(overlayThread,INFINITE);
        CloseHandle(overlayThread);
        overlayThread=nullptr;
    }else Shell_NotifyIconW(NIM_DELETE,&d);
    DestroyWindow(w);
    return 0;
}
BOOL Wh_ModInit(){
    stopEvent=CreateEventW(nullptr,TRUE,FALSE,nullptr);
    if(!stopEvent)return FALSE;
    worker=CreateThread(nullptr,0,run,nullptr,0,nullptr);
    if(!worker)CloseHandle(stopEvent);
    return worker!=nullptr;
}
// Wait for the worker to remove its icon and exit before unloading the module.
void Wh_ModUninit(){
    SetEvent(stopEvent);
    WaitForSingleObject(worker,INFINITE);
    CloseHandle(worker);CloseHandle(stopEvent);
}
// Reload to discard cached coordinates and look up the newly selected city.
BOOL Wh_ModSettingsChanged(BOOL* reload){
    *reload=TRUE;
    return TRUE;
}
