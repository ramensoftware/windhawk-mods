// ==WindhawkMod==
// @id              taskbar-icon-pop-up-animation
// @name            Taskbar Icon Pop-Up Animation
// @description     Live taskbar button magnification on multiple monitors
// @version         1.1.0
// @author          VibeHurt
// @github          https://github.com/VibeHurt
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -lole32 -lruntimeobject -lwindowsapp -luser32 -lversion -lshell32 -luuid -lgdi32 -ld2d1 -ld3d11 -ldwrite
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Taskbar Icon Pop-Up Animation

Hover over an app to lift its icon beyond the taskbar edge. Nearby icons
follow the pointer in a smooth wave. The taskbar keeps its normal size,
and notification badges and running indicators move with their buttons.

![Taskbar Icon Pop-Up Animation in action](https://raw.githubusercontent.com/VibeHurt/windhawk-mods/overhang-media/preview.gif)

## Icons or text look wrong on hover?

Open this mod’s **Settings** and try turning off the matching experimental option.

- **App icons flicker or change appearance** — turn off **High-resolution app icons**.
- **Clock, date, language or tray symbols flicker or shift** — turn off **Sharp clock and language**.

You can turn off either option or both and keep the pop-up animation.

## Why a separate mod?

Taskbar Dock Animation and Taskbar Dock Animation Plus scale buttons inside
the taskbar, where the edge can clip them. This mod uses a separate
click-through window and live composition surfaces. It manages the window,
tracks button positions and restores the native visuals when the wave ends.
Each taskbar has its own animation window and display scale.
Keeping it separate lets users keep the standard taskbar
size and choose motion without magnification or include the system tray.

## Settings

- **Maximum scale** controls how far icons move and how large they get.
  Turn off **Enlarge icons** for motion at the original size.
- **Effect radius** controls how far the wave spreads to either side.
- **Animate system buttons** includes Start, Search, Task View and Widgets.
  Enable **Animate the system tray** as well for the clock, language
  selector and quick settings. Show desktop stays in place.

- **Enlarge notification icons** controls the small app icons near the
  hidden icons arrow. By default, they move at their original size.

## Image quality in 1.1.0

Both experimental options below are enabled by default and require
**Enlarge icons**.

- **High-resolution app icons** loads 48 px artwork by app ID on demand.
  Windows may take a moment to supply an icon on first hover. If a button
  has no usable app ID or artwork, it keeps its native icon.
- **Sharp clock and language** uses DirectWrite for supported tray text
  and symbols, including the clock and date. Enable both system button
  and tray animations to see the effect.

## Compatibility

Supports horizontal and vertical taskbars on Windows 11 x64.
Use a separate mod to position the taskbar vertically. Disable other taskbar dock animations before use.
Large scale values can soften icons or cause neighboring buttons to overlap.

Vibe-coded by [VibeHurt](https://github.com/VibeHurt) with OpenAI Codex.

## Credits

- Ph0en1x-dev created the original [Taskbar Dock Animation](https://windhawk.net/mods/taskbar-dock-animation).
- incconutwo created the [Taskbar Dock Animation Plus](https://github.com/ramensoftware/windhawk-mods/blob/d8457487c989d6e919c16c2248291af2ae3aa338/mods/taskbar-dock-animation-plus.wh.cpp) fork.
*/
// ==/WindhawkModReadme==
// ==WindhawkModSettings==
/*
- maxScale: 130
  $name: Maximum scale (%)
  $description: "Default: 130%. Range: 100% to 300%. Sets the peak size under the pointer. With enlargement off, it controls how far icons move. At 100%, icons stay still."
- effectRadius: 140
  $name: Effect radius (pixels)
  $description: "Default: 140 px. Range: 1 to 1000 px. The effect fades with distance along the taskbar from the pointer to each button's center."
- animateSystemButtons: true
  $name: Animate system buttons
  $description: "Default: on. Includes Start, Search, Task View and Widgets."
- animateTray: false
  $name: Animate the system tray
  $description: "Default: off. Includes the clock, language selector and other tray buttons when Animate system buttons is on. Show desktop stays in place."
- trayTextHD: true
  $name: Sharp clock and language (experimental)
  $description: "Default: on. Try turning this off if the clock, date, language or tray symbols flicker or shift on hover. Uses DirectWrite for sharper text and symbols. Requires Animate system buttons, Animate the system tray and Enlarge icons."
- enlargeNotificationIcons: false
  $name: Enlarge notification icons
  $description: "Default: off. When off, small icons near the hidden icons arrow move at their original size. Turn on to enlarge them too. Low-resolution icons may look soft. Requires Animate system buttons, Animate the system tray and Enlarge icons."
- magnify: true
  $name: Enlarge icons
  $description: "Default: on. Turn off to move icons at their original size."
- hdAppIcons: true
  $name: High-resolution app icons (experimental)
  $description: "Default: on. Try turning this off if app icons flicker or change appearance on hover. Uses matching 48 px artwork when available. Requires Enlarge icons."
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#undef GetCurrentTime
#include <deque>
#include <d3d11.h>
#include <d2d1_1.h>
#include <dwrite.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.h>
#include <memory>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <dwmapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <array>
#include <cstring>
#include <cwchar>
#include <string>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <mutex>
#include <string_view>
#include <vector>

namespace {
using namespace winrt;
using namespace Windows::UI::Xaml;
using namespace Windows::UI::Composition;
using Hosting::ElementCompositionPreview;
using Media::VisualTreeHelper;
using Windows::Foundation::Rect;

// ICompositorDesktopInterop, declared in the Windows SDK desktop interop
// header.
struct DesktopInterop : IUnknown {
  virtual HRESULT STDMETHODCALLTYPE CreateDesktopWindowTarget(HWND, BOOL,
                                                              void**) = 0;
  virtual HRESULT STDMETHODCALLTYPE EnsureOnThread(DWORD) = 0;
};
constexpr GUID desktopIID{0x29e691fa,
                          0x4567,
                          0x4dca,
                          {0xb3, 0x19, 0xd0, 0xf2, 0x07, 0xeb, 0x68, 0x07}};
constexpr wchar_t className[] = L"Windhawk_" WH_MOD_ID;
extern "C" IMAGE_DOS_HEADER __ImageBase;
HINSTANCE Module() { return reinterpret_cast<HINSTANCE>(&__ImageBase); }

std::atomic<bool> stopping{false};
std::atomic<int> maxPercent{130}, radiusPx{140};
std::atomic<bool> systemButtons{true}, trayButtons{false}, magnify{true};
std::atomic<bool> enlargeNotificationIcons{false};
std::atomic<bool> trayTextHD{true};
std::mutex windowLock;

struct IconPixels {

  static constexpr int side = 48;
  std::array<unsigned char, side * side * 4> data{};
};

// Run on a worker. Only load icons, never launch or resolve the shortcut.
bool ReadIcon(const wchar_t* path, IconPixels& out) {
  winrt::com_ptr<IShellItemImageFactory> factory;
  if (FAILED(SHCreateItemFromParsingName(path, nullptr,
          IID_IShellItemImageFactory, factory.put_void()))) return false;
  HBITMAP bitmap{};
  constexpr int n = IconPixels::side;
  if (FAILED(factory->GetImage({n,n}, SIIGBF_ICONONLY, &bitmap)) || !bitmap)
    return false;
  BITMAP bm{};
  bool ok = false;
  if (GetObjectW(bitmap, sizeof(bm), &bm) && bm.bmWidth == n && bm.bmHeight == n) {
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = n;
    info.bmiHeader.biHeight = -n;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    HDC dc = CreateCompatibleDC(nullptr);
    if (dc) {
      ok = GetDIBits(dc, bitmap, 0, n, out.data.data(), &info, DIB_RGB_COLORS) == n;
      DeleteDC(dc);
    }
  }
  DeleteObject(bitmap);
  if (!ok) return false;
  unsigned covered = 0;
  for (size_t i=0; i<out.data.size(); i+=4) {
    unsigned a = out.data[i+3];
    if (a > 128) ++covered;
    for (int j=0;j<3;++j) if (out.data[i+j] > a) out.data[i+j] = a;
  }
  return covered > 96;
}
// The shell worker owns all path resolution and icon I/O. Only pixels cross threads.
HANDLE wakeEvent{}, iconThread{};
std::atomic<bool> useHD{true};

std::wstring ParseButtonId(std::wstring_view value) {
  constexpr std::wstring_view prefix=L"Appid: ";
  if (!value.starts_with(prefix) || value.size()>2048 ||
      value.find(L'\0')!=value.npos) return {};
  return std::wstring(value.substr(prefix.size()));
}

bool LoadAppIcon(const std::wstring& id, IconPixels& pixels) {
  if (id.empty() || id.size()>2048 || id.find(L'\0')!=id.npos ||
      id.find_first_of(L"/*?\"<>|")!=id.npos) return false;
  std::wstring path;
  if (id.size()>38 && id[0]==L'{' && id[38]==L'\\') {
    GUID folder{};
    if (FAILED(CLSIDFromString(id.substr(0,38).c_str(),&folder))) return false;
    PWSTR raw=nullptr;
    HRESULT result=SHGetKnownFolderPath(folder,KF_FLAG_DONT_VERIFY,nullptr,&raw);
    std::unique_ptr<wchar_t,decltype(&CoTaskMemFree)> root(raw,CoTaskMemFree);
    if (FAILED(result) || !raw) return false;
    path=std::wstring(raw)+id.substr(38);
  } else if (id.find_first_of(L"\\:")!=id.npos) {
    path=id;
  }
  if (!path.empty()) {
    if (path.size()<4 || path[1]!=L':' || path[2]!=L'\\' ||
        !((path[0]>=L'A' && path[0]<=L'Z') || (path[0]>=L'a' && path[0]<=L'z')) ||
        path.find(L':',2)!=path.npos || path.find(L"\\..\\")!=path.npos ||
        path.ends_with(L"\\..") || path.ends_with(L"\\")) return false;
    wchar_t drive[]={path[0],L':',L'\\',0};
    auto type=GetDriveTypeW(drive);
    if (type!=DRIVE_FIXED && type!=DRIVE_REMOVABLE && type!=DRIVE_RAMDISK) return false;
  }
  if (ReadIcon((L"shell:AppsFolder\\"+id).c_str(),pixels)) return true;
  return !path.empty() && ReadIcon(path.c_str(),pixels);
}

enum class IconState { Pending, Ready, Missing };
struct IconJob {
  std::wstring id;
  IconPixels pixels;
  std::atomic<IconState> state{IconState::Pending};
  ULONGLONG expires{};
};
using Job = std::shared_ptr<IconJob>;
std::mutex jobsLock;
std::vector<Job> jobs;
std::deque<Job> requests;

Job RequestIcon(const std::wstring& id, ULONGLONG now) {
  if (id.empty() || !useHD || stopping || !wakeEvent) return {};
  std::lock_guard guard(jobsLock);
  std::erase_if(jobs,[now](const Job& j) {
    return j->state.load()!=IconState::Pending && now>=j->expires;
  });
  for (const auto& j:jobs) if (j->id==id) return j;
  if (requests.size()>=32) return {};
  if (jobs.size()>=96) {
    auto it=std::find_if(jobs.begin(),jobs.end(),[](const Job& j){
      return j->state.load()!=IconState::Pending;
    });
    if(it==jobs.end()) return {};
    jobs.erase(it);
  }
  auto j=std::make_shared<IconJob>();
  j->id=id;
  jobs.push_back(j);
  try { requests.push_back(j); } catch (...) { jobs.pop_back(); throw; }
  SetEvent(wakeEvent);
  return j;
}

DWORD WINAPI InitIcons(void*) {
  if (FAILED(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED))) return 0;
  while (!stopping) {
    MSG m{};
    while (!stopping && PeekMessageW(&m,nullptr,0,0,PM_REMOVE)) {
      TranslateMessage(&m);
      DispatchMessageW(&m);
    }
    if (stopping) break;
    Job job;
    {
      std::lock_guard guard(jobsLock);
      if (!useHD) { requests.clear(); jobs.clear(); }
      if (!requests.empty()) {
        job=requests.front();
        requests.pop_front();
      }
    }
    if (!job) {
      if (MsgWaitForMultipleObjectsEx(1,&wakeEvent,INFINITE,QS_ALLINPUT,
                                      MWMO_INPUTAVAILABLE)==WAIT_FAILED) break;
      continue;
    }
    bool ok=false;
    try { ok=useHD && !stopping && LoadAppIcon(job->id,job->pixels); }
    catch (...) {}
    job->expires=GetTickCount64()+(ok?300000:5000);
    job->state.store(ok?IconState::Ready:IconState::Missing);
  }
  CoUninitialize();
  return 0;
}

using Writable = Media::Imaging::WriteableBitmap;
struct IconOverride {
  Controls::Image image{nullptr};
  Media::ImageSource original{nullptr};
  Writable replacement{nullptr};
  void Reset() noexcept {
    try {
      // Don't undo an icon update made by the application during hover.
      if (image && image.Source() == replacement &&
          !image.GetBindingExpression(Controls::Image::SourceProperty()))
        image.Source(original);
    } catch (...) {}
    image = nullptr;
    original = nullptr;
    replacement = nullptr;
  }
};

// The Windhawk SDK includes only part of windows.ui.composition.interop.h.
struct TrayCompositorInterop : IUnknown {
  virtual HRESULT STDMETHODCALLTYPE ForHandle(HANDLE,void**)=0;
  virtual HRESULT STDMETHODCALLTYPE ForSwapChain(IUnknown*,void**)=0;
  virtual HRESULT STDMETHODCALLTYPE CreateGraphicsDevice(IUnknown*,void**)=0;
};
struct TraySurfaceInterop : IUnknown {
  virtual HRESULT STDMETHODCALLTYPE BeginDraw(const RECT*,REFIID,void**,POINT*)=0;
  virtual HRESULT STDMETHODCALLTYPE EndDraw()=0;
};
constexpr GUID trayCompIID{0x25297d5c,0x3ad4,0x4c9c,{0xb5,0xcf,0xe3,0x6a,0x38,0x51,0x23,0x30}};
constexpr GUID trayDrawIID{0xfd04e6e3,0xfe0c,0x4c3c,{0xab,0x19,0xa0,0x76,0x01,0xa5,0x76,0xee}};
struct TrayDevice {
  com_ptr<IDWriteFactory> write;
  com_ptr<IDWriteFontCollection> fonts;
  CompositionGraphicsDevice graphics{nullptr};
  void Open(Compositor const& comp) {
    if (graphics) return;
    com_ptr<ID3D11Device> gpu;
    check_hresult(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_HARDWARE,nullptr,
      D3D11_CREATE_DEVICE_BGRA_SUPPORT,nullptr,0,D3D11_SDK_VERSION,gpu.put(),nullptr,nullptr));
    auto dxgi=gpu.as<IDXGIDevice>();
    com_ptr<ID2D1Factory1> factory;
    check_hresult(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
        __uuidof(ID2D1Factory1),nullptr,factory.put_void()));
    com_ptr<ID2D1Device> d2d;
    check_hresult(factory->CreateDevice(dxgi.get(),d2d.put()));
    com_ptr<TrayCompositorInterop> interop;
    check_hresult(get_unknown(comp)->QueryInterface(trayCompIID,interop.put_void()));
    com_ptr<IDWriteFactory> dw;
    check_hresult(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(dw.put())));
    com_ptr<IDWriteFontCollection> system;
    check_hresult(dw->GetSystemFontCollection(system.put()));
    check_hresult(interop->CreateGraphicsDevice(d2d.get(),put_abi(graphics)));
    write=std::move(dw);
    fonts=std::move(system);
  }
};
bool OrdinaryText(hstring const& value) {
  bool regular=false;
  for (auto ch:value) {
    if (ch>=0xD800 && ch<=0xF8FF) return false;
    if (ch>32) regular=true;
  }
  return regular;
}
// Some shell strings expose the capacity of a fixed-size buffer.
hstring VisibleTrayString(hstring const& raw) {
  std::wstring_view v(raw);
  auto end=v.find(L'\0');
  if(end!=v.npos) v=v.substr(0,end);
  if(raw.size()>64) {
    constexpr std::wstring_view padding=L" \t\r\n\u00a0\u200b\u200e\u200f\ufeff";
    auto last=v.find_last_not_of(padding);
    if(last==v.npos) return {};
    v=v.substr(0,last+1);
    v.remove_prefix(v.find_first_not_of(padding));
  }
  return v.size()==raw.size()?raw:hstring(v);
}
struct TrayRun {
  bool clock{};
  Controls::TextBlock text{nullptr};
  Visual original{nullptr};
  hstring value, family;
  Rect bounds{};
  Windows::UI::Color color{};
  float size{}, baseline{}, alpha{};
  int weight{};
  TextAlignment align{};
  float sourceX{},sourceY{};
};
void AlignClock(std::vector<TrayRun>& runs, float width) {
  float edge=0;
  for (const auto& r:runs)
    if(r.clock) edge=std::max(edge,r.bounds.X+r.bounds.Width);
  if(edge<=0 || edge>width+1) return;
  for (auto& r:runs) {
    if(!r.clock) continue;
    r.bounds.X=edge-r.bounds.Width;
    r.align=TextAlignment::Right;
  }
}
struct TrayLayer {
  std::vector<TrayRun> runs;
  SpriteVisual layer{nullptr};
  SpriteVisual parent{nullptr};
  size_t hidden{};
  int peak{};
  float dpi{};
  ~TrayLayer() {
    for(size_t i=0;i<hidden;++i) {
      try {
        auto& v=runs[i].original;
        if (v.Opacity()==0) v.Opacity(1);
      } catch (...) {}
    }
    try { if(parent && layer) parent.Children().Remove(layer); } catch (...) {}
  }
};
void ReadTrayRuns(FrameworkElement const& root, FrameworkElement const& node,
                  std::vector<TrayRun>& runs, int& budget, int depth=0) {
  if (!node || depth>14 || --budget<0 || runs.size()>=8 ||
      node.Visibility()!=Visibility::Visible || node.Opacity()<=0) return;
  if (auto t=node.try_as<Controls::TextBlock>()) {
    const auto raw=t.Text();
    auto str=VisibleTrayString(raw);
    const auto name=t.Name();
    const std::wstring_view id(name);
    bool clock=id.find(L"TimeInnerTextBlock")!=id.npos ||
               id.find(L"DateInnerTextBlock")!=id.npos ||
               (raw.size()==255 && OrdinaryText(str));
    if (str.empty() || str.size()>(clock?256u:64u) || t.ActualWidth()<1 || t.ActualHeight()<1 ||
        t.FlowDirection()!=FlowDirection::LeftToRight || (t.IsTextTrimmed() && !clock) ||
        std::wstring_view(str).find_first_of(L"\r\n")!=std::wstring_view::npos) {
      return;
    }
    auto brush=t.Foreground().try_as<Media::SolidColorBrush>();
    if (!brush || !t.FontFamily()) return;
    auto v=ElementCompositionPreview::GetElementVisual(t);
    auto implicit=v.ImplicitAnimations();
    if (v.Opacity()!=1 || (implicit && implicit.HasKey(L"Opacity"))) {
      return;
    }
    auto tr=t.TransformToVisual(root);
    auto p=tr.TransformPoint({0,0}), q=tr.TransformPoint({1,1});
    if (std::abs(q.X-p.X-1)>.01 || std::abs(q.Y-p.Y-1)>.01) return;
    auto padding=t.Padding();
    Rect r{float(p.X+padding.Left),float(p.Y),
           float(t.ActualWidth()-padding.Left-padding.Right),float(t.ActualHeight())};
    if(r.Width<=0 || r.X < -1 || r.Y < -1 || r.X+r.Width>root.ActualWidth()+1 ||
       r.Y+r.Height>root.ActualHeight()+1) return;
    auto family=t.FontFamily().Source();
    if(family==L"XamlAutoFontFamily") family=L"Segoe UI Variable Text";
    runs.push_back({clock,t,v,str,family,r,brush.Color(),float(t.FontSize()),
                    float(t.BaselineOffset()),float(brush.Opacity()),
                    int(t.FontWeight().Weight),t.TextAlignment(),p.X,p.Y});
    return;
  }
  for(int i=0,n=VisualTreeHelper::GetChildrenCount(node);i<n && budget>0;++i)
    ReadTrayRuns(root,VisualTreeHelper::GetChild(node,i).try_as<FrameworkElement>(),
                 runs,budget,depth+1);
}

struct Button {
  std::unique_ptr<TrayLayer> trayText;
  ULONGLONG nextTextCheck{};
  FrameworkElement owner{nullptr}, content{nullptr};
  Visual native{nullptr};
  Visual copy{nullptr};
  bool direct{}, app{};
  Job job;
  Controls::Image pendingImage{nullptr};
  std::wstring appliedId;
  Media::ImageSource pendingSource{nullptr};
  void CancelIcon() noexcept {
    job.reset();
    pendingImage=nullptr;
    pendingSource=nullptr;
  }
  IconOverride hd;
  CompositionVisualSurface surface{nullptr};
  float originalOpacity{}, scale{1};
  Rect lastBounds{};
  float lastScale{};
  bool hidden{};
  bool lastZoom{};
  bool trayButton{};
  bool notificationIcon{};
  bool systemButton{};
  bool appOpacityAnimation{};
  float angle{};
  bool angleKnown{};
  ULONGLONG preparingSince{};
  Windows::Foundation::IAsyncAction prepared{nullptr};
  Windows::Foundation::IAsyncAction restoreCommit{nullptr};
  ULONGLONG fadeStart{};
};
struct Session {
  TrayDevice trayDevice;
  ULONGLONG graphicsRetry{};
  struct Entry { Rect r; float distance; };
  std::vector<Entry> entries;
  const DWORD thread = GetCurrentThreadId();
  HWND bar{}, window{};
  FrameworkElement frame{nullptr};
  bool watchingTrayEntry{};
  bool settled{};
  POINT lastCursor{};
  Compositor compositor{nullptr};
  Desktop::DesktopWindowTarget target{nullptr};
  ContainerVisual scene{nullptr};
  std::vector<Button> buttons;
  std::vector<Button> scanBuffer;
  POINT rootOrigin{};
  RECT barRect{};
  std::vector<std::pair<std::weak_ptr<IconJob>,Writable>> bitmaps;
  bool directFailed{};
  int overlayDepth{};
  float dpi{};
  ULONGLONG lastTick{}, lastScan{};
  ULONGLONG idleSince{};
  bool invalidated{};
};
// Taskbars can share a XAML thread. Only their owner thread may use the
// returned session. Unload requests destruction through the popup's HWND.
std::vector<Session*> sessions;
Session* FindSession(HWND hwnd) {
  const DWORD thread = GetCurrentThreadId();
  std::lock_guard guard(windowLock);
  for (auto s : sessions)
    if (s->thread == thread && (s->bar == hwnd || s->window == hwnd))
      return s;
  return nullptr;
}
bool Publish(Session* s) {
  std::lock_guard guard(windowLock);
  if (stopping) return false;
  for (auto other : sessions)
    if (other->bar == s->bar) return false;
  sessions.push_back(s);
  return true;
}
bool IsTaskbar(HWND bar) {
  wchar_t cls[64]{};
  DWORD pid{};
  return bar && GetWindowThreadProcessId(bar, &pid) &&
         pid == GetCurrentProcessId() && GetClassNameW(bar, cls, 64) &&
         (!wcscmp(cls, L"Shell_TrayWnd") ||
          !wcscmp(cls, L"Shell_SecondaryTrayWnd"));
}
bool Contains(std::wstring_view s, std::wstring_view key) {
  return s.find(key) != s.npos;
}
// Do not animate our own visibility changes. Do not edit the collection
// in place: the shell can share it with unrelated buttons.
void SetAppOpacity(const Visual& visual, float value) {
  auto animations = visual.ImplicitAnimations();
  if (!animations || !animations.HasKey(L"Opacity")) {
    visual.Opacity(value);
    return;
  }
  visual.ImplicitAnimations(nullptr);
  try {
    visual.Opacity(value);
  } catch (...) {
    visual.ImplicitAnimations(animations);
    throw;
  }
  visual.ImplicitAnimations(animations);
}
void Restore(Button& b, Session& s) noexcept {
  b.trayText.reset();
  b.nextTextCheck=0;
  b.direct=false;
  b.CancelIcon();
  b.appliedId.clear();
  // Release the source before the shell reuses the taskbar button.
  b.hd.Reset();
  if (b.hidden) {
    try {
      if (b.app) SetAppOpacity(b.native, b.originalOpacity);
      else b.native.Opacity(b.originalOpacity);
    } catch (...) {
      try { b.native.Opacity(b.originalOpacity); } catch (...) {}
    }
    b.hidden = false;
  }
  if (b.copy) {
    try {
      s.scene.Children().Remove(b.copy);
    } catch (...) {
    }
    b.copy = nullptr;
    b.surface = nullptr;
  }
  b.scale = 1;
  b.lastScale = 0;
  b.preparingSince = 0;
  b.prepared = nullptr;
  b.restoreCommit = nullptr;
  b.fadeStart = 0;
}
void ReturnToNative(Button& b, Session& s, ULONGLONG now) {
  // Restore while the original is still hidden, before the handoff commit.
  b.hd.Reset();
  // Avoid drawing translucent system glyphs twice during the handoff.
  if (b.systemButton || b.appOpacityAnimation) {
    Restore(b, s);
    return;
  }
  // The original can have an implicit fade-in. Keep the live surface at
  // its native position until the restore has reached the compositor.
  if (b.hidden) {
    b.native.Opacity(b.originalOpacity);
    b.hidden = false;
    b.restoreCommit = s.compositor.RequestCommitAsync();
  }
  if (b.restoreCommit &&
      b.restoreCommit.Status() == Windows::Foundation::AsyncStatus::Started)
    return;
  // With no explicit opacity trigger, retain the release fallback only
  // through the restore commit. No extra 180 ms fade for applications.
  if (b.app) {
    Restore(b, s);
    return;
  }
  if (!b.fadeStart) b.fadeStart = now;
  const auto elapsed = now - b.fadeStart;
  if (elapsed >= 180)
    Restore(b, s);
  else if (elapsed > 80)
    b.copy.Opacity(b.originalOpacity * (180 - elapsed) / 100.f);
}
void Idle(Session& s) {
  for (auto& b : s.buttons) Restore(b, s);
  s.buttons.clear();
  s.scanBuffer.clear();
  KillTimer(s.window, 1);
  ShowWindow(s.window, SW_HIDE);
  s.lastScan = s.lastTick = 0;
  s.watchingTrayEntry = false;
  s.settled = false;
  s.idleSince = GetTickCount64();
  if (!stopping) SetTimer(s.window, 3, 120000, nullptr);
  KillTimer(s.window, 2);
  POINT cursor{};
  RECT bounds{};
  if (!stopping && !s.invalidated && systemButtons && trayButtons &&
      GetCursorPos(&cursor) &&
      GetWindowRect(s.bar, &bounds) && PtInRect(&bounds, cursor) &&
      GetAncestor(WindowFromPoint(cursor), GA_ROOT) == s.bar)
    SetTimer(s.window, 2, 45, nullptr);
}
bool HasLanguageLabel(DependencyObject const& node, int& budget) {
  if (!node || --budget < 0) return false;
  if (auto text=node.try_as<Controls::TextBlock>()) {
    auto value=text.Text();
    for (wchar_t ch:value)
      if (ch>32 && ch<0xD800) return true;
    return false;
  }
  for (int i=0,n=VisualTreeHelper::GetChildrenCount(node);i<n && budget>0;++i)
    if (HasLanguageLabel(VisualTreeHelper::GetChild(node,i),budget)) return true;
  return false;
}
bool IsNotificationIcon(FrameworkElement const& element, std::wstring_view cls) {
  if (cls==L"SystemTray.NotifyIconView") return true;
  if (cls!=L"SystemTray.IconView") return false;
  auto parent=VisualTreeHelper::GetParent(element);
  for (int i=0;parent && i<16;++i,parent=VisualTreeHelper::GetParent(parent)) {
    auto f=parent.try_as<FrameworkElement>();
    if (!f) continue;
    auto name=f.Name();
    if (name==L"MainStack") return true;
    if (name==L"NonActivatableStack") {
      int budget=40;
      return !HasLanguageLabel(element,budget);
    }
  }
  return false;
}
void Collect(DependencyObject const& node, std::vector<Button>& out,
             int depth = 0) {
  if (!node || depth > 24) return;
  auto element = node.try_as<FrameworkElement>();
  if (element) {
    auto cls = get_class_name(element);
    auto name = element.Name();
    // The far-edge button contains an ordinary SystemTray.IconView.
    // Skip its whole stack before considering any of those descendants.
    if (Contains(name, L"ShowDesktop") || Contains(cls, L"ShowDesktop")) return;
    const bool tray = cls.starts_with(L"SystemTray.");
    if ((tray || Contains(name, L"SystemTray")) &&
        !(systemButtons && trayButtons))
      return;
    const bool trayButton = tray && (cls == L"SystemTray.OmniButton" ||
                                     cls == L"SystemTray.NotifyIconView" ||
                                     cls == L"SystemTray.ChevronIconView" ||
                                     cls == L"SystemTray.IconView" ||
                                     cls == L"SystemTray.CopilotIcon");
    const bool button =
        cls == L"Taskbar.TaskListButton" || trayButton ||
        (systemButtons &&
         (Contains(cls, L"ExperienceToggleButton") ||
          Contains(cls, L"SearchBoxButton") ||
          Contains(cls, L"SearchIconButton") ||
          Contains(cls, L"TaskViewButton") || Contains(cls, L"WidgetsButton") ||
          Contains(cls, L"SearchButton") ||
          Contains(cls, L"AugmentedEntryPointButton") ||
          name == L"StartButton" || name == L"TaskViewButton" ||
          name == L"WidgetsButton"));
    if (button && VisualTreeHelper::GetChildrenCount(node) == 1) {
      auto child =
          VisualTreeHelper::GetChild(node, 0).try_as<FrameworkElement>();
      if (child && child.ActualWidth() > 0 && child.ActualHeight() > 0) {
        Button b;
        b.owner = element;
        b.content = child;
        b.trayButton = trayButton;
        b.notificationIcon = trayButton && IsNotificationIcon(element,cls);
        b.app = cls == L"Taskbar.TaskListButton";
        b.systemButton = !trayButton && cls != L"Taskbar.TaskListButton";
        b.native = ElementCompositionPreview::GetElementVisual(element);
        out.push_back(std::move(b));
      }
      return;
    }
  }
  for (int i = 0, n = VisualTreeHelper::GetChildrenCount(node); i < n; ++i)
    Collect(VisualTreeHelper::GetChild(node, i), out, depth + 1);
}
bool PanelAvailable(HWND bar, RECT& rect) {
  DWORD cloaked{};
  if (!bar || !IsWindowVisible(bar) ||
      (SUCCEEDED(DwmGetWindowAttribute(bar, DWMWA_CLOAKED, &cloaked,
                                       sizeof(cloaked))) &&
       cloaked) ||
      !GetWindowRect(bar, &rect) ||
      IsRectEmpty(&rect))
    return false;
  HWND fg = GetForegroundWindow();
  if (!fg || fg == bar || fg == GetShellWindow()) return true;
  wchar_t cls[32]{};
  GetClassNameW(fg, cls, 32);
  if (!wcscmp(cls, L"WorkerW") || !wcscmp(cls, L"Progman")) return true;
  MONITORINFO mi{}; mi.cbSize=sizeof(mi);
  RECT r{};
  if (!GetMonitorInfoW(MonitorFromWindow(bar, MONITOR_DEFAULTTONEAREST), &mi))
    return false;
  if (FAILED(DwmGetWindowAttribute(fg, DWMWA_EXTENDED_FRAME_BOUNDS, &r,
                                   sizeof(r))) &&
      !GetWindowRect(fg, &r))
    return false;
  return r.left > mi.rcMonitor.left || r.right < mi.rcMonitor.right ||
         r.top > mi.rcMonitor.top || r.bottom < mi.rcMonitor.bottom;
}

bool AboveTaskbar(HWND window, HWND bar) {
  for (HWND w = GetWindow(bar, GW_HWNDPREV); w; w = GetWindow(w, GW_HWNDPREV))
    if (w == window) return true;
  return false;
}
bool Vertical(const RECT& bar) {
  return bar.bottom - bar.top > bar.right - bar.left;
}
struct Layout {
  bool vertical;
  int depth;
  RECT popup;
  float anchor;
};
Layout Geometry(const RECT& bar, const RECT& monitor, int peak, float dpi,
                int previousDepth) {
  const bool vertical = Vertical(bar);
  const bool nearEdge = vertical
      ? bar.left - monitor.left < monitor.right - bar.right
      : bar.top - monitor.top < monitor.bottom - bar.bottom;
  const int thickness = vertical ? bar.right - bar.left : bar.bottom - bar.top;
  const int depth = std::max({2 * thickness, previousDepth,
      int(std::ceil((thickness + 4 * dpi) * (peak / 100.f)))});
  RECT popup = bar;
  if (vertical) {
    popup.left = nearEdge ? bar.left : bar.right - depth;
    popup.right = popup.left + depth;
  } else {
    popup.top = nearEdge ? bar.top : bar.bottom - depth;
    popup.bottom = popup.top + depth;
  }
  return {vertical, depth, popup, nearEdge ? 0.f : float(depth)};
}
struct Center { float x, y; };
Center Position(const Layout& layout, float screenX, float screenY, float scale) {
  float x = screenX - layout.popup.left;
  float y = screenY - layout.popup.top;
  float& cross = layout.vertical ? x : y;
  cross = layout.anchor + (cross - layout.anchor) * scale;
  return {x, y};
}
// Keep the scaled tray content inside this taskbar, excluding the transparent
// sampling gutter. Use popup-local pixels even on monitors left of the primary.
void FitTrayCenter(Center& center, const Layout& layout, const Rect& bounds,
                   float imageScale) {
  if (imageScale <= 1.f) return;
  const bool vertical = layout.vertical;
  const auto& p = layout.popup;
  const float span = vertical ? p.bottom - p.top : p.right - p.left;
  const float half = (vertical ? bounds.Height : bounds.Width) * imageScale * .5f;
  float& axis = vertical ? center.y : center.x;
  axis = half * 2 >= span ? span * .5f : std::clamp(axis, half, span - half);
}
// Vertical Taskbar can rotate the entire content grid, then counter-rotate
// individual icons. Measure relative to the unrotated XAML host in that case.
UIElement CoordinateRoot(FrameworkElement const& frame, bool vertical) {
  if (vertical) {
    auto parent = VisualTreeHelper::GetParent(frame);
    if (parent) {
      auto host = parent.try_as<UIElement>();
      if (host) return host;
    }
  }
  return frame;
}
// Only consider a native application icon, never badges or tray images.
Controls::Image FindIcon(DependencyObject const& element, int depth = 0,
                         bool inIcon = false) {
  auto f = element.try_as<FrameworkElement>();
  if (!f || depth > 5) return nullptr;
  auto name = f.Name();
  if (Contains(name,L"Badge") || Contains(name,L"Overlay")) return nullptr;
  inIcon = inIcon || name == L"Icon";
  if (inIcon) {
    if (auto image = f.try_as<Controls::Image>()) return image;
  }
  for (int i=0,n=VisualTreeHelper::GetChildrenCount(element);i<n;++i) {
    auto child = FindIcon(VisualTreeHelper::GetChild(element,i),depth+1,inIcon);
    if (child) return child;
  }
  return nullptr;
}
std::wstring ButtonId(const Button& b) {
  auto value=Automation::AutomationProperties::GetAutomationId(b.owner);
  return ParseButtonId(std::wstring_view(value));
}

// Keep XAML bitmaps on the owning thread. A worker result is usable only for
// the same button, Image and source which initiated this hover.
void StartIcon(Button& b, ULONGLONG now) noexcept {
  try {
    const auto id=ButtonId(b);
    if (id.empty()) return;
    auto image=FindIcon(b.content);
    if (!image) return;
    auto source=image.Source();
    if (!source) return;
    auto bitmap=source.try_as<Media::Imaging::BitmapSource>();
    if (!bitmap || bitmap.PixelWidth()<16 || bitmap.PixelWidth()>=48 ||
        bitmap.PixelWidth()!=bitmap.PixelHeight()) return;
    b.job=RequestIcon(id,now);
    if (b.job) {
      b.pendingImage=image;
      b.pendingSource=source;
    }
  } catch (...) { b.CancelIcon(); }
}

void ApplyIcon(Button& b, Session& s) noexcept {
  if (!b.job || b.job->state.load()==IconState::Pending) return;
  auto job=std::move(b.job);
  auto image=std::move(b.pendingImage);
  auto source=std::move(b.pendingSource);
  try {
    if (!useHD || job->state!=IconState::Ready || !image || !image.IsLoaded() ||
        ButtonId(b)!=job->id || FindIcon(b.content)!=image ||
        image.Source()!=source) return;
    auto prop=Controls::Image::SourceProperty();
    if (image.GetBindingExpression(prop) || image.ReadLocalValue(prop)!=source ||
        image.Stretch()==Media::Stretch::None ||
        (!std::isfinite(image.Height()) && !std::isfinite(image.Width()))) return;
    Writable replacement{nullptr};
    for (const auto& item:s.bitmaps)
      if (item.first.lock()==job) { replacement=item.second; break; }
    if (!replacement) {
      replacement=Writable(48,48);
      auto bytes=replacement.PixelBuffer();
      const auto& data=job->pixels.data;
      if (bytes.Length()<data.size()) return;
      std::memcpy(bytes.data(),data.data(),data.size());
      replacement.Invalidate();
      if (s.bitmaps.size()>=48) s.bitmaps.erase(s.bitmaps.begin());
      s.bitmaps.emplace_back(job,replacement);
    }
    b.appliedId=job->id;
    b.hd={image,source,replacement};
    image.Source(replacement);
  } catch (...) { b.hd.Reset(); }
}

bool DrawRun(TrayDevice& dev, ID2D1DeviceContext* dc, TrayRun const& r, float k) {
  auto family=r.family;
  UINT32 index{};
  BOOL exists{};
  if (r.size<=0) return false;
  const bool regular=OrdinaryText(r.value);
  if(!family.empty()) check_hresult(dev.fonts->FindFamilyName(family.c_str(),&index,&exists));
  if(!exists) {
    if(!regular && family!=L"Segoe UI Variable Text") {
      return false;
    }
    family=regular?L"Segoe UI Variable Text":L"Segoe UI";
    check_hresult(dev.fonts->FindFamilyName(family.c_str(),&index,&exists));
    if(!exists) family=L"Segoe UI";
  }
  com_ptr<IDWriteTextFormat> fmt;
  check_hresult(dev.write->CreateTextFormat(family.c_str(),nullptr,
      DWRITE_FONT_WEIGHT(r.weight),DWRITE_FONT_STYLE_NORMAL,
      DWRITE_FONT_STRETCH_NORMAL,r.size*k,L"",fmt.put()));
  check_hresult(fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP));
  com_ptr<IDWriteTextLayout> layout;
  check_hresult(dev.write->CreateTextLayout(r.value.c_str(),r.value.size(),fmt.get(),
        1024,512,layout.put()));
  DWRITE_TEXT_METRICS metrics{};
  DWRITE_LINE_METRICS line{};
  UINT32 count{};
  check_hresult(layout->GetMetrics(&metrics));
  float available=r.bounds.Width*k;
  if(metrics.lineCount!=1 || metrics.width<=0 ||
     metrics.width>available+(regular?std::max(3.f,available*.12f):3.f)) {
    return false;
  }
  if(regular && metrics.width>available+.5f) {
    float corrected=r.size*k*available/metrics.width;
    check_hresult(layout->SetFontSize(corrected,{0,UINT32(r.value.size())}));
    check_hresult(layout->GetMetrics(&metrics));
    if(metrics.width>available+1.f) return false;
  }
  check_hresult(layout->GetLineMetrics(&line,1,&count));
  float x=(4+r.bounds.X)*k;
  float y=(4+r.bounds.Y)*k+(r.baseline>0 ? r.baseline*k-line.baseline :
                                  (r.bounds.Height*k-line.height)*.5f);
  float extra=r.bounds.Width*k-metrics.width;
  if(r.align==TextAlignment::Center) x+=extra*.5f;
  else if(r.align==TextAlignment::Right) x+=extra;
  com_ptr<ID2D1SolidColorBrush> ink;
  auto c=r.color;
  check_hresult(dc->CreateSolidColorBrush(D2D1::ColorF(c.R/255.f,c.G/255.f,
        c.B/255.f,c.A*r.alpha/255.f),ink.put()));
  dc->DrawTextLayout({std::round(x),std::round(y)},layout.get(),ink.get());
  return true;
}
void UpdateTrayText(Button& b, Session& s, ULONGLONG now, int peak) noexcept {
  if (now<b.nextTextCheck || now<s.graphicsRetry) return;
  b.nextTextCheck=now+180;
  try {
    auto& current=b.trayText;
    if(current) {
      bool same=current->peak==peak && current->dpi==s.dpi &&
                current->layer.Size()==b.copy.Size();
      for(auto& r:current->runs) {
        if (!r.text.IsLoaded() || !r.text.FontFamily()) {same=false;break;}
        auto p=r.text.TransformToVisual(b.content).TransformPoint({0,0});
        auto font=r.text.FontFamily().Source();
        if(font==L"XamlAutoFontFamily") font=L"Segoe UI Variable Text";
        auto padding=r.text.Padding();
        if (font!=r.family || std::abs(p.X-r.sourceX)>.01f || std::abs(p.Y-r.sourceY)>.01f ||
            std::abs(r.text.ActualWidth()-padding.Left-padding.Right-r.bounds.Width)>.01 ||
            std::abs(r.text.ActualHeight()-r.bounds.Height)>.01) {same=false;break;}
        auto ink=r.text.Foreground().try_as<Media::SolidColorBrush>();
        if(VisibleTrayString(r.text.Text())!=r.value || !ink ||
           ink.Color()!=r.color || float(ink.Opacity())!=r.alpha ||
           float(r.text.FontSize())!=r.size || int(r.text.FontWeight().Weight)!=r.weight ||
           float(r.text.BaselineOffset())!=r.baseline || r.text.Visibility()!=Visibility::Visible ||
           r.original.Opacity()!=0) { same=false; break; }
      }
      if(same) return;
      current.reset();
    }
    auto layer=std::make_unique<TrayLayer>();
    int budget=96;
    ReadTrayRuns(b.content,b.content,layer->runs,budget);
    if(layer->runs.size()==2 && OrdinaryText(layer->runs[0].value) &&
       OrdinaryText(layer->runs[1].value) &&
       (layer->runs[0].clock || layer->runs[1].clock) &&
       std::abs(layer->runs[0].bounds.Y-layer->runs[1].bounds.Y)>3) {
      layer->runs[0].clock=layer->runs[1].clock=true;
    }
    AlignClock(layer->runs,float(b.content.ActualWidth()));
    if(layer->runs.empty()) { b.nextTextCheck=now+900; return; }
    auto& dev=s.trayDevice;
    dev.Open(s.compositor);
    const float k=s.dpi*std::clamp(peak*.01f,1.f,3.f);
    float w=float(b.content.ActualWidth())+8,h=float(b.content.ActualHeight())+8;
    auto pw=std::round(w*k), ph=std::round(h*k);
    if(pw<1 || ph<1 || pw>2048 || ph>2048) return;
    using namespace Windows::Graphics::DirectX;
    auto surface=dev.graphics.CreateDrawingSurface({pw,ph},
          DirectXPixelFormat::B8G8R8A8UIntNormalized,DirectXAlphaMode::Premultiplied);
    com_ptr<TraySurfaceInterop> interop;
    check_hresult(get_unknown(surface)->QueryInterface(trayDrawIID,interop.put_void()));
    com_ptr<ID2D1DeviceContext> dc;
    POINT offset{};
    check_hresult(interop->BeginDraw(nullptr,__uuidof(ID2D1DeviceContext),dc.put_void(),&offset));
    try {
      dc->SetDpi(96,96);
      dc->SetTransform(D2D1::Matrix3x2F::Translation(float(offset.x),float(offset.y)));
      dc->Clear(D2D1::ColorF(0,0,0,0));
      dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
      std::erase_if(layer->runs,[&](const TrayRun& run){
        return !DrawRun(dev,dc.get(),run,k);
      });
    } catch (...) { interop->EndDraw(); throw; }
    check_hresult(interop->EndDraw());
    if(layer->runs.empty()) { b.nextTextCheck=now+900; return; }
    auto brush=s.compositor.CreateSurfaceBrush(surface);
    brush.Stretch(CompositionStretch::Fill);
    layer->peak=peak;
    layer->dpi=s.dpi;
    layer->parent=b.copy.as<SpriteVisual>();
    layer->layer=s.compositor.CreateSpriteVisual();
    layer->layer.Size(b.copy.Size());
    layer->layer.Brush(brush);
    layer->parent.Children().InsertAtTop(layer->layer);
    for(auto& r:layer->runs) {
      r.original.Opacity(0);
      ++layer->hidden;
    }
    current=std::move(layer);
  } catch (...) {
    const HRESULT error=to_hresult();
    if (error==DXGI_ERROR_DEVICE_REMOVED || error==DXGI_ERROR_DEVICE_RESET ||
        error==DXGI_ERROR_DEVICE_HUNG || error==D2DERR_RECREATE_TARGET) {
      for (auto& button:s.buttons) button.trayText.reset();
      s.trayDevice=TrayDevice{};
      s.graphicsRetry=now+3000;
    } else if (!s.trayDevice.graphics) s.graphicsRetry=now+3000;
    b.trayText.reset();
    b.nextTextCheck=now+3000;
  }
}

void Tick(Session& s) {
  POINT p{};
  RECT bar{};
  const auto now = GetTickCount64();
  if (s.lastTick && now - s.lastTick > 2000) s.invalidated = true;
  if (stopping || s.invalidated || !GetCursorPos(&p) ||
      !PanelAvailable(s.bar, bar) || !EqualRect(&bar, &s.barRect) ||
      !s.frame.IsLoaded()) {
    Idle(s);
    return;
  }
  auto root = s.frame.XamlRoot();
  if (!root || std::abs(root.RasterizationScale() - s.dpi) > 0.001) {
    Idle(s);
    return;
  }
  // Keep the tray entry timer responsive, but skip layout for a stationary gap.
  if (s.watchingTrayEntry && s.lastCursor.x==p.x && s.lastCursor.y==p.y &&
      PtInRect(&bar,p) && now-s.lastScan<350) {
    s.lastTick=now;
    return;
  }
  if (!s.lastScan || now - s.lastScan >= 350) {
    auto& next=s.scanBuffer;
    next.clear();
    Collect(root.Content(), next);
    for (auto& b : next) {
      auto it =
          std::find_if(s.buttons.begin(), s.buttons.end(), [&](auto& old) {
            return old.owner == b.owner && old.content == b.content;
          });
      if (it != s.buttons.end() && it->native == b.native) {
        // Explorer may recycle the same XAML button during a long hover.
        if (it->hd.image || it->job) {
          try {
            if (ButtonId(b)!=(it->job ? it->job->id : it->appliedId)) continue;
          } catch (...) { continue; }
        }
        const bool notification = b.notificationIcon;
        b = std::move(*it);
        b.notificationIcon = notification;
        b.angleKnown = false;
        it->hidden = false;
      }
    }
    for (auto& old : s.buttons) Restore(old, s);
    s.buttons.swap(next);
    next.clear();
    s.lastScan = now;
  }
  MONITORINFO mi{}; mi.cbSize=sizeof(mi);
  if (!GetMonitorInfoW(MonitorFromWindow(s.bar, MONITOR_DEFAULTTONEAREST),
                       &mi)) {
    Idle(s);
    return;
  }
  const int peak = maxPercent.load();
  const bool visible = IsWindowVisible(s.window);
  auto layout = Geometry(bar, mi.rcMonitor, peak, s.dpi,
                         visible ? s.overlayDepth : 0);
  const auto& popup = layout.popup;
  const bool vertical = layout.vertical;
  const float cursor = vertical ? p.y : p.x;
  const float easing =
      1 -
      std::exp(-18.f * std::clamp<float>(
                           s.lastTick ? float(now - s.lastTick) * .001f : .016f,
                           .001f, .05f));
  s.lastTick = now;
  auto content = CoordinateRoot(s.frame, vertical);
  auto& entries=s.entries;
  entries.clear();
  entries.reserve(s.buttons.size());
  bool overButton = false;
  for (auto& b : s.buttons) {
    Rect r{};
    if (b.content.IsLoaded() && b.owner.Visibility() == Visibility::Visible) {
      auto transform = b.content.TransformToVisual(content);
      if (vertical && !b.angleKnown) {
        auto a = transform.TransformPoint({0, 0});
        auto z = transform.TransformPoint({1, 0});
        const float angle = std::abs(z.Y - a.Y) > std::abs(z.X - a.X)
                                ? (z.Y > a.Y ? 90.f : -90.f) : 0.f;
        if (angle != b.angle) b.lastScale = 0;
        b.angle = angle;
        b.angleKnown = true;
      }
      r = transform.TransformBounds(
          {0, 0, float(b.content.ActualWidth()),
           float(b.content.ActualHeight())});
    }
    r.X = r.X * s.dpi + s.rootOrigin.x;
    r.Y = r.Y * s.dpi + s.rootOrigin.y;
    r.Width *= s.dpi;
    r.Height *= s.dpi;
    // An input packet queued before a display switch may still refer to
    // the old desktop coordinates. Never hide a button for an off-bar copy.
    const float centerX = r.X + r.Width * .5f;
    const float centerY = r.Y + r.Height * .5f;
    if (centerX < bar.left || centerX >= bar.right ||
        centerY < bar.top || centerY >= bar.bottom)
      r = {};
    float d = std::abs(cursor - (vertical ? centerY : centerX));
    if (r.Width > 0 && r.Height > 0) {
      if (d <= (vertical ? r.Height : r.Width) / 2 + 2)
        overButton = true;
      else if (b.trayButton && !overButton) {
        // The clock and quick-settings hit targets include padding
        // outside the template child that we mirror.
        const auto hit = b.owner.TransformToVisual(content).TransformBounds(
            {0, 0, float(b.owner.ActualWidth()),
             float(b.owner.ActualHeight())});
        const float start = vertical ? s.rootOrigin.y + hit.Y * s.dpi
                                     : s.rootOrigin.x + hit.X * s.dpi;
        const float length = (vertical ? hit.Height : hit.Width) * s.dpi;
        if (cursor >= start && cursor < start + length) overButton = true;
      }
    }
    entries.push_back({r, d});
  }
  const bool inside = PtInRect(&bar, p);
  if (inside && GetAncestor(WindowFromPoint(p), GA_ROOT) != s.bar) {
    Idle(s);
    return;
  }
  overButton = overButton && inside;
  if (!overButton &&
      std::none_of(s.buttons.begin(), s.buttons.end(),
                   [](const Button& b) { return bool(b.copy); })) {
    // The entry event may land in a gap. Tray children can consume all
    // subsequent movement, so keep tracking until the pointer leaves.
    if (inside && systemButtons && trayButtons) {
      s.lastCursor=p;
      if (!s.watchingTrayEntry) {
        s.settled = false;
        ShowWindow(s.window, SW_HIDE);
        s.watchingTrayEntry = SetTimer(s.window, 1, 32, nullptr) != 0;
        if (!s.watchingTrayEntry) Idle(s);
      }
    } else
      Idle(s);
    return;
  }
  if (s.watchingTrayEntry) {
    s.watchingTrayEntry = false;
    if (!SetTimer(s.window, 1, 16, nullptr)) {
      Idle(s);
      return;
    }
  }
  // The shell can raise its topmost taskbar after a fullscreen switch
  // without clearing WS_VISIBLE on our popup.
  if (!visible || s.overlayDepth != layout.depth ||
      !AboveTaskbar(s.window, s.bar)) {
    if (!SetWindowPos(s.window, HWND_TOPMOST, popup.left, popup.top,
                      popup.right - popup.left, popup.bottom - popup.top,
                      SWP_NOACTIVATE | SWP_SHOWWINDOW) ||
        !AboveTaskbar(s.window, s.bar)) {
      s.invalidated = true;
      Idle(s);
      return;
    }
    s.overlayDepth = layout.depth;
    for (auto& b : s.buttons) b.lastScale = 0;
  }
  DWORD cloaked{};
  if (SUCCEEDED(DwmGetWindowAttribute(s.window, DWMWA_CLOAKED, &cloaked,
                                      sizeof(cloaked))) &&
      cloaked) {
    s.invalidated = true;
    Idle(s);
    return;
  }
  bool needsCommit = false;
  bool settled = overButton;
  const float radius=float(radiusPx.load());
  const bool scaling=magnify.load();
  const bool scaleNotifications=enlargeNotificationIcons.load();
  for (size_t i = 0; i < s.buttons.size(); ++i) {
    auto& b = s.buttons[i];
    auto [r, d] = entries[i];
    const float u = std::min(1.f, d / radius);
    const float target =
        overButton
            ? 1 + (peak * .01f - 1) * (.5f + .5f * std::cos(u * 3.14159265f))
            : 1;
    b.scale += (target - b.scale) * easing;
    if (std::abs(target - b.scale) < .0005f) b.scale = target;
    if (r.Width <= 0 || r.Height <= 0) {
      Restore(b, s);
      continue;
    }
    const bool resting = target <= 1.001f && b.scale <= 1.002f;
    if (resting && b.preparingSince) {
      Restore(b, s);
      continue;
    }
    if (resting && !b.copy) continue;
    if (resting) b.scale = 1;
    if (resting || b.scale != target || !b.copy || b.preparingSince ||
        !b.hidden)
      settled = false;
    const bool zoom = scaling && (!b.notificationIcon || scaleNotifications);
    if (!b.copy) {
      b.direct = b.app && zoom && useHD && !s.directFailed;
      if (b.direct) StartIcon(b,now);
      b.originalOpacity = b.native.Opacity();
      if (b.app) {
        auto animations = b.native.ImplicitAnimations();
        b.appOpacityAnimation = animations && animations.HasKey(L"Opacity");
      }
      if (b.originalOpacity <= 0) { Restore(b,s); continue; }
      auto visual = ElementCompositionPreview::GetElementVisual(b.content);
      if (b.direct) {
        try {
          b.copy=s.compositor.CreateRedirectVisual(visual);
          b.direct=true;
        } catch (...) { b.CancelIcon(); b.hd.Reset(); s.directFailed=true; b.direct=false; }
      }
      if (!b.copy) {
        b.surface = s.compositor.CreateVisualSurface();
        b.surface.SourceVisual(visual);
        auto sprite=s.compositor.CreateSpriteVisual();
        sprite.Brush(s.compositor.CreateSurfaceBrush(b.surface));
        b.copy=sprite;
      }

      b.copy.Opacity((b.systemButton || b.appOpacityAnimation) ? 0.f : b.originalOpacity);
      s.scene.Children().InsertAtTop(b.copy);
      b.preparingSince = now;
      needsCommit = true;
    } else if (b.preparingSince && b.prepared) {
      const auto status = b.prepared.Status();
      if (status == Windows::Foundation::AsyncStatus::Completed) {
        b.preparingSince = 0;
        b.prepared = nullptr;
      } else if (status != Windows::Foundation::AsyncStatus::Started ||
                 now - b.preparingSince > 500) {
        s.invalidated = true;
        Idle(s);
        return;
      }
    }
    if (b.direct && !resting && b.job) ApplyIcon(b,s);
    // Stage the live visual at native size while the original is visible.
    if (b.preparingSince) b.scale = 1;
    const float imageScale = zoom ? b.scale : 1;
    if (b.lastScale != b.scale || b.lastBounds != r || b.lastZoom != zoom) {
      const bool resized = !b.lastScale || b.lastBounds.Width!=r.Width ||
                           b.lastBounds.Height!=r.Height;
      if (b.direct) {
        const float w=(b.angle ? r.Height : r.Width)/s.dpi;
        const float h=(b.angle ? r.Width : r.Height)/s.dpi;
        const auto center=Position(layout,r.X+r.Width*.5f,r.Y+r.Height*.5f,b.scale);
        if (resized) {
          b.copy.Size({w,h});
          b.copy.CenterPoint({w*.5f,h*.5f,0});
          b.copy.RotationAngleInDegrees(b.angle);
        }
        b.copy.Scale({imageScale*s.dpi,imageScale*s.dpi,1});
        b.copy.Offset({center.x-w*.5f,center.y-h*.5f,0});
      } else {
      // A badge or a pressed-state effect may extend beyond the
      // template's layout rectangle. Sample a transparent gutter too.
      constexpr float gutter = 4;
      const float pad = gutter * s.dpi;
      if (resized) {
        b.surface.SourceOffset({-gutter, -gutter});
        b.surface.SourceSize({float(b.content.ActualWidth()) + 2 * gutter,
                              float(b.content.ActualHeight()) + 2 * gutter});
      }
      const float width = (b.angle ? r.Height : r.Width) + 2 * pad;
      const float height = (b.angle ? r.Width : r.Height) + 2 * pad;
      if (resized) b.copy.Size({width, height});
      b.copy.Scale({imageScale, imageScale, 1});
      auto center = Position(layout, r.X + r.Width * .5f, r.Y + r.Height * .5f, b.scale);
      if (b.trayButton) FitTrayCenter(center, layout, r, imageScale);
      float x = center.x - width * .5f * imageScale;
      float y = center.y - height * .5f * imageScale;
      if (vertical) {
        if (resized) {
          b.copy.RotationAngleInDegrees(b.angle);
          b.copy.CenterPoint({width * .5f, height * .5f, 0});
        }
        x = center.x - width * .5f;
        y = center.y - height * .5f;
      }
      b.copy.Offset({zoom ? x : std::round(x), zoom ? y : std::round(y), 0});
      }
      b.lastScale = b.scale;
      b.lastBounds = r;
      b.lastZoom = zoom;
    }
    if (b.trayButton && !b.notificationIcon && !b.direct && !b.preparingSince &&
        !resting && zoom && trayTextHD && b.scale>1.05f) {
      UpdateTrayText(b,s,now,peak);
    } else if (b.trayText) {
      b.trayText.reset();
      b.nextTextCheck=0;
    }
    // Only the ancestor is transparent. The sampled subtree stays live.
    if (resting) {
      ReturnToNative(b, s, now);
    } else if (!b.hidden && !b.preparingSince) {
      b.restoreCommit = nullptr;
      b.fadeStart = 0;
      if (b.trayButton) b.copy.Opacity(b.originalOpacity);
      b.hidden = true;
      if (b.app) SetAppOpacity(b.native, 0.f);
      else b.native.Opacity(0);
      if (!b.trayButton) b.copy.Opacity(b.originalOpacity);
    }
  }
  // Keep checking live layout, but slow down when the wave is stationary.
  s.lastCursor = p;
  if (s.settled != settled) {
    if (!SetTimer(s.window, 1, settled ? 64 : 16, nullptr)) {
      Idle(s);
      return;
    }
    s.settled = settled;
  }
  if (needsCommit) {
    auto commit = s.compositor.RequestCommitAsync();
    for (auto& b : s.buttons)
      if (b.preparingSince && !b.prepared) b.prepared = commit;
  }
}
constexpr UINT closeOverlay = WM_APP + 91;
void PointerInput(IUnknown* self, IUnknown* event, bool tray = false,
                  HWND expectedBar = nullptr);
LRESULT CALLBACK OverlayWndProc(HWND w, UINT m, WPARAM wp, LPARAM lp) {
  if (m == WM_NCHITTEST) return HTTRANSPARENT;
  if (m == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
  if (m == WM_ERASEBKGND) return 1;
  auto session = FindSession(w);
  if (m == WM_TIMER && wp == 3 && session && session->window==w) {
    if (session->lastTick) { KillTimer(w,3); return 0; }
    if (GetTickCount64()-session->idleSince >= 120000) {
      KillTimer(w,3);
      DestroyWindow(w);
    }
    return 0;
  }
  if (m == closeOverlay+1 && session && session->window==w) {
    // Apply changes on the owner thread. Keep unrelated visuals and caches.
    if (wp & 1) {
      for (auto& b:session->buttons) if (b.app) Restore(b,*session);
      session->directFailed=false;
      if (!useHD) session->bitmaps.clear();
    }
    if (wp & 2) {
      for (auto& b:session->buttons) {
        b.trayText.reset();
        b.nextTextCheck=0;
      }
      if (!trayTextHD || !trayButtons || !systemButtons || !magnify)
        session->trayDevice=TrayDevice{};
    }
    if (wp & 4) session->lastScan=0;
    return 0;
  }
  if (m == closeOverlay && stopping && session && session->window == w) {
    DestroyWindow(w);
    return 0;
  }
  if ((m == WM_DISPLAYCHANGE || m == WM_DWMCOMPOSITIONCHANGED ||
       m == WM_DPICHANGED) &&
      session && session->window == w)
    session->invalidated = true;
  // Retry a missed tray entry briefly, only while still over the taskbar.
  if (m == WM_TIMER && wp == 2 && session && session->window == w) {
    if (stopping || !systemButtons || !trayButtons || session->lastTick) {
      KillTimer(w, 2);
      return 0;
    }
    POINT p{};
    RECT current{};
    if (GetCursorPos(&p) && GetWindowRect(session->bar, &current) &&
        PtInRect(&current, p) &&
        GetAncestor(WindowFromPoint(p), GA_ROOT) == session->bar &&
        GetTickCount64() - session->idleSince < 500) {
      // Pin the root: resuming after fullscreen may recreate this HWND.
      auto frame = session->frame;
      PointerInput(get_unknown(frame), nullptr, true, session->bar);
    } else {
      KillTimer(w, 2);
    }
    return 0;
  }
  if (m == WM_TIMER && wp == 1 && session && session->window == w &&
      session->lastTick) {
    try {
      Tick(*session);
    } catch (...) {
      session->invalidated = true;
      Idle(*session);
    }
    return 0;
  }
  if (m == WM_NCDESTROY && session && session->window == w) {
    {
      std::lock_guard guard(windowLock);
      std::erase(sessions, session);
    }
    for (auto& b : session->buttons) Restore(b, *session);
    delete session;
  }
  return DefWindowProcW(w, m, wp, lp);
}

using MovedFn = HRESULT(WINAPI*)(IUnknown*, IUnknown*);
MovedFn TaskbarFrame_OnPointerMoved_Original, frameEnteredOriginal,
    trayEnteredOriginal, trayMovedOriginal;
MovedFn iconEnteredOriginal, omniEnteredOriginal;
void PointerInput(IUnknown* self, IUnknown* event, bool tray, HWND expectedBar) {
  if (stopping) return;
  Session* session = nullptr;
  try {
    POINT p{};
    RECT rect{};
    if (!GetCursorPos(&p)) return;
    HWND hit = WindowFromPoint(p);
    HWND bar = GetAncestor(hit, GA_ROOT);
    if ((expectedBar && expectedBar != bar) || !IsTaskbar(bar) ||
        !PanelAvailable(bar, rect) || !PtInRect(&rect, p))
      return;
    session = FindSession(bar);
    if (tray && session && session->lastTick && !session->settled) return;
    if (session && session->settled &&
        (session->lastCursor.x != p.x || session->lastCursor.y != p.y)) {
      if (SetTimer(session->window, 1, 16, nullptr)) session->settled = false;
    }
    FrameworkElement frame{nullptr};
    if (FAILED(
            self->QueryInterface(guid_of<FrameworkElement>(), put_abi(frame))))
      return;
    auto root = frame.XamlRoot();
    if (!root) return;
    // Both the taskbar and its tray extension drive the same session.
    frame = root.Content().try_as<FrameworkElement>();
    if (!frame || !frame.IsLoaded()) return;
    // A delayed event may arrive after the cursor crossed to another bar.
    if (!session || session->frame != frame) {
      std::lock_guard guard(windowLock);
      for (auto other : sessions)
        if (other->thread == GetCurrentThreadId() && other->bar != bar &&
            get_abi(other->frame) == get_abi(frame))
          return;
    }
    const float dpi = float(root.RasterizationScale());
    const bool cachedOrigin = session && !session->invalidated &&
                              session->frame == frame &&
                              EqualRect(&rect, &session->barRect) &&
                              session->dpi == dpi;
    POINT origin = cachedOrigin ? session->rootOrigin : POINT{};
    const auto now = GetTickCount64();
    const bool restart =
        session && (session->invalidated || session->dpi != dpi ||
                    session->frame != frame ||
                    (session->lastTick && !EqualRect(&rect, &session->barRect)) ||
                    (session->lastTick && now - session->lastTick > 2000));
    // Prefer the XAML island origin. Keep the last good value for delayed input.
    bool located = cachedOrigin && (!event || session->lastTick ||
        (session->idleSince && now-session->idleSince<=2000));
    if (event && (!session || !session->lastTick || restart)) {
      Input::PointerRoutedEventArgs args{nullptr};
      check_hresult(event->QueryInterface(
          guid_of<Input::PointerRoutedEventArgs>(), put_abi(args)));
      auto point = args.GetCurrentPoint(CoordinateRoot(frame, Vertical(rect)));
      auto pt = point.Position();
      POINTER_INFO packet{};
      const bool matched = GetPointerInfo(point.PointerId(), &packet) &&
                           packet.frameId == point.FrameId();
      if (matched && !PtInRect(&rect, packet.ptPixelLocation)) return;
      if (matched || !located) {
        const auto screen = matched ? packet.ptPixelLocation : p;
        origin = {screen.x - LONG(std::lround(pt.X * dpi)),
                  screen.y - LONG(std::lround(pt.Y * dpi))};
        located = true;
      }
    }
    if (restart) {
      if (!DestroyWindow(session->window)) return;
      session = nullptr;
    }
    if (!session) {
      if (stopping) return;
      auto comp =
          ElementCompositionPreview::GetElementVisual(frame).Compositor();
      auto s = std::make_unique<Session>();
      s->compositor = comp;
      s->frame = frame;
      s->bar = bar;
      s->scene = comp.CreateContainerVisual();
      com_ptr<DesktopInterop> interop;
      check_hresult(
          get_unknown(comp)->QueryInterface(desktopIID, interop.put_void()));
      HWND w = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT |
                                   WS_EX_NOREDIRECTIONBITMAP |
                                   WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
                               className, L"", WS_POPUP | WS_DISABLED,
                               rect.left, rect.top, 0,
                               0, bar, nullptr, Module(), nullptr);
      if (!w) return;
      try {
        check_bool(SetLayeredWindowAttributes(w, 0, 255, LWA_ALPHA));
        check_hresult(
            interop->CreateDesktopWindowTarget(w, TRUE, put_abi(s->target)));
        s->target.Root(s->scene);
        s->window = w;
        if (!Publish(s.get())) {
          DestroyWindow(w);
          return;
        }
        session = s.release();
      } catch (...) {
        DestroyWindow(w);
        throw;
      }
    }
    if (!session->lastTick || !EqualRect(&rect, &session->barRect)) {
      // A fast mouse can be several buttons ahead of the routed packet.
      // Prefer the island's client origin if its size matches XamlRoot.
      const auto size = root.Size();
      for (HWND child = hit; child; child = GetParent(child)) {
        RECT client{};
        POINT corner{};
        if (GetClientRect(child, &client) &&
            std::abs(client.right - std::lround(size.Width * dpi)) <= 1 &&
            std::abs(client.bottom - std::lround(size.Height * dpi)) <= 1 &&
            ClientToScreen(child, &corner)) {
          origin = corner;
          located = true;
          break;
        }
        if (child == bar) break;
      }
      if (!located) {
        Idle(*session);
        return;
      }
      session->rootOrigin = origin;
      session->dpi = dpi;
      session->barRect = rect;
      KillTimer(session->window, 2);
      KillTimer(session->window, 3);
      if (SetTimer(session->window, 1, 16, nullptr)) Tick(*session);
    }
  } catch (...) {
    if (session) {
      session->invalidated = true;
      Idle(*session);
    }
    static std::atomic<bool> logged{false};
    if (!logged.exchange(true))
      Wh_Log(L"Cannot attach live taskbar visual: %08X",
             unsigned(to_hresult()));
  }
}
HRESULT WINAPI TaskbarFrame_OnPointerMoved_Hook(IUnknown* self,
                                                IUnknown* event) {
  const HRESULT result = TaskbarFrame_OnPointerMoved_Original(self, event);
  if (SUCCEEDED(result)) PointerInput(self, event);
  return result;
}
template <MovedFn* Next>
HRESULT WINAPI TrayInput(IUnknown* self, IUnknown* event) {
  const HRESULT result = (*Next)(self, event);
  if (SUCCEEDED(result) && systemButtons && trayButtons)
    PointerInput(self, event, true);
  return result;
}
// Older taskbar builds keep the tray classes in the view module.
// Follow the module split used by Windhawk's Taskbar on Top.
HMODULE ViewModule() {
  HMODULE view = GetModuleHandleW(L"Taskbar.View.dll");
  return view ? view : GetModuleHandleW(L"ExplorerExtensions.dll");
}

bool HostsTray(HMODULE view) {
  if (view == GetModuleHandleW(L"ExplorerExtensions.dll")) return true;
  HRSRC resource =
      FindResourceW(view, MAKEINTRESOURCEW(VS_VERSION_INFO), RT_VERSION);
  if (!resource) return false;
  HGLOBAL data = LoadResource(view, resource);
  void* block = data ? LockResource(data) : nullptr;
  void* value = nullptr;
  UINT length = 0;
  if (!block || !VerQueryValueW(block, L"\\", &value, &length) ||
      length < sizeof(VS_FIXEDFILEINFO))
    return false;
  auto info = static_cast<const VS_FIXEDFILEINFO*>(value);
  WORD major = HIWORD(info->dwFileVersionMS);
  return major && major < 2604;
}

bool HookTaskbarModule(HMODULE module, bool includeView, bool includeTray) {
  // Taskbar.View.dll, ExplorerExtensions.dll
  WindhawkUtils::SYMBOL_HOOK viewHooks[] = {
      {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))"},
       &TaskbarFrame_OnPointerMoved_Original,
       TaskbarFrame_OnPointerMoved_Hook},
      {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerEntered(void *))"},
       &frameEnteredOriginal,
       TrayInput<&frameEnteredOriginal>,
       true},
      {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarExtensionElement,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerEntered(void *))"},
       &trayEnteredOriginal,
       TrayInput<&trayEnteredOriginal>,
       true},
      {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarExtensionElement,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))"},
       &trayMovedOriginal,
       TrayInput<&trayMovedOriginal>,
       true}};

  // SystemTray.dll, Taskbar.View.dll, ExplorerExtensions.dll
  WindhawkUtils::SYMBOL_HOOK trayHooks[] = {
      {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::IconView,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerEntered(void *))"},
       &iconEnteredOriginal,
       TrayInput<&iconEnteredOriginal>,
       true},
      {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::OmniButton,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerEntered(void *))"},
       &omniEnteredOriginal,
       TrayInput<&omniEnteredOriginal>,
       true}};

  // HookSymbols caches one set of symbols per DLL. Submit both groups
  // together when they are provided by the same image.
  using COMBINED_SH = WindhawkUtils::SYMBOL_HOOK;
  COMBINED_SH batch[ARRAYSIZE(viewHooks) + ARRAYSIZE(trayHooks)];
  size_t count = 0;
  if (includeView) {
    for (auto& hook : viewHooks) batch[count++] = std::move(hook);
  }
  if (includeTray) {
    for (auto& hook : trayHooks) batch[count++] = std::move(hook);
  }
  return WindhawkUtils::HookSymbols(module, batch, count);
}

// One resolver per group. Never attempt a second hook over a partially
// installed hook. Retry only on a later relevant DLL load, with a cooldown.
struct HookGroup {
  enum State { vacant, resolving, installed, failed };
  std::atomic<State> state{vacant};
  std::atomic<ULONGLONG> retryAfter{};
  bool Available() const {
    auto v=state.load();
    return v==vacant || (v==failed && GetTickCount64()>=retryAfter.load());
  }
  bool Claim() {
    auto v=state.load();
    if (v!=vacant && !(v==failed && GetTickCount64()>=retryAfter.load())) return false;
    return state.compare_exchange_strong(v,resolving);
  }
  void Finish(bool success,bool partial) {
    if (!success) retryAfter=partial ? ~ULONGLONG(0) : GetTickCount64()+5000;
    state=success ? installed : failed;
  }
};
HookGroup viewGroup,trayGroup;
decltype(&LoadLibraryExW) LoadLibraryExW_Original;

bool ModulesClaimed() {
  return viewGroup.state==HookGroup::installed && trayGroup.state==HookGroup::installed;
}

// Claim each group before resolving symbols, which can itself load DLLs.
// Check once during initialization, once after hooks activate, and on late
// loads.
bool InstallAvailableHooks(bool applyNow) {
  if (stopping || ModulesClaimed()) return true;
  HMODULE view = ViewModule();
  HMODULE tray = GetModuleHandleW(L"SystemTray.dll");
  if (!tray && view && trayGroup.Available()) {
    tray = HostsTray(view) ? view : GetModuleHandleW(L"ExplorerExtensions.dll");
  }

  bool pending = false;
  if (view && viewGroup.Claim()) {
    bool inlineTray = tray == view && trayGroup.Claim();
    bool result=HookTaskbarModule(view,true,inlineTray);
    bool partial=!result && (TaskbarFrame_OnPointerMoved_Original || frameEnteredOriginal ||
          trayEnteredOriginal || trayMovedOriginal ||
          (inlineTray && (iconEnteredOriginal || omniEnteredOriginal)));
    viewGroup.Finish(result,partial);
    if(inlineTray) trayGroup.Finish(result,partial);
    if(!result) {
      Wh_Log(L"TaskbarFrame pointer handler unavailable");
      return false;
    }
    pending=true;
  }
  if(tray && tray!=view && trayGroup.Claim()) {
    bool result=HookTaskbarModule(tray,false,true);
    trayGroup.Finish(result,!result && (iconEnteredOriginal || omniEnteredOriginal));
    if(result) pending=true;
    else Wh_Log(L"Tray pointer handlers unavailable");
  }
  if (applyNow && pending && !stopping) Wh_ApplyHookOperations();
  return true;
}

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR path, HANDLE file, DWORD flags) {
  HMODULE loaded = LoadLibraryExW_Original(path, file, flags);
  if (!loaded || stopping || ModulesClaimed() ||
      (flags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE |
                LOAD_LIBRARY_AS_IMAGE_RESOURCE | DONT_RESOLVE_DLL_REFERENCES)))
    return loaded;

  DWORD error = GetLastError();
  if ((viewGroup.Available() && loaded == ViewModule()) ||
      (trayGroup.Available() &&
       (loaded == GetModuleHandleW(L"SystemTray.dll") ||
        loaded == GetModuleHandleW(L"ExplorerExtensions.dll")))) {
    InstallAvailableHooks(true);
  }
  SetLastError(error);
  return loaded;
}

bool InitializeHooks() {
  if (!InstallAvailableHooks(false)) return false;
  if (ModulesClaimed()) return true;
  HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
  auto load = kernelBase ? reinterpret_cast<decltype(&LoadLibraryExW)>(
                               GetProcAddress(kernelBase, "LoadLibraryExW"))
                         : nullptr;
  return load && WindhawkUtils::SetFunctionHook(load, LoadLibraryExW_Hook,
                                                &LoadLibraryExW_Original);
}

void Settings() {
  maxPercent = std::clamp(Wh_GetIntSetting(L"maxScale"), 100, 300);
  radiusPx = std::clamp(Wh_GetIntSetting(L"effectRadius"), 1, 1000);
  systemButtons = Wh_GetIntSetting(L"animateSystemButtons") != 0;
  trayButtons = Wh_GetIntSetting(L"animateTray") != 0;
  trayTextHD = Wh_GetIntSetting(L"trayTextHD") != 0;
  enlargeNotificationIcons = Wh_GetIntSetting(L"enlargeNotificationIcons") != 0;
  magnify = Wh_GetIntSetting(L"magnify") != 0;
  useHD = magnify && Wh_GetIntSetting(L"hdAppIcons") != 0;
}
}  // namespace
BOOL Wh_ModInit() {
  Settings();
  WNDCLASSW wc{};
  wc.lpfnWndProc = OverlayWndProc;
  wc.hInstance = Module();
  wc.lpszClassName = className;
  if (!RegisterClassW(&wc)) return FALSE;
  if (InitializeHooks()) {
    wakeEvent=CreateEventW(nullptr,FALSE,FALSE,nullptr);
    return TRUE;
  }
  UnregisterClassW(className, Module());
  return FALSE;
}
void Wh_ModAfterInit() {
  if (wakeEvent) iconThread=CreateThread(nullptr,0,InitIcons,nullptr,0,nullptr);
  // A DLL may have loaded between the initial scan and hook activation.
  InstallAvailableHooks(true);
}
void Wh_ModSettingsChanged() {
  const bool hd=useHD, zoom=magnify, tray=trayButtons, system=systemButtons, text=trayTextHD;
  const int peak=maxPercent;
  Settings();
  unsigned changed=0;
  if (hd!=useHD || zoom!=magnify) changed|=1;
  if (system!=systemButtons || tray!=trayButtons) changed|=4;
  if (text!=trayTextHD || zoom!=magnify || peak!=maxPercent || (changed&4)) changed|=2;
  if (hd!=useHD && wakeEvent) SetEvent(wakeEvent);
  if (!changed) return;
  std::lock_guard guard(windowLock);
  for (auto s:sessions) PostMessageW(s->window,closeOverlay+1,changed,0);
}
void Wh_ModBeforeUninit() {
  stopping = true;
  if (wakeEvent) SetEvent(wakeEvent);
  std::vector<HWND> windows;
  {
    std::lock_guard guard(windowLock);
    for (auto s : sessions) windows.push_back(s->window);
  }
  for (HWND w : windows)
    if (GetClassLongPtrW(w, GCLP_WNDPROC) == ULONG_PTR(OverlayWndProc))
      {
        auto start=GetTickCount64();
        SendMessageW(w, closeOverlay, 0, 0);
        if(GetTickCount64()-start>500) Wh_Log(L"Slow overlay shutdown");
      }
}
void Wh_ModUninit() {
  if (iconThread) {
    if (WaitForSingleObject(iconThread, 1500)==WAIT_TIMEOUT) {
      Wh_Log(L"Waiting for pending Shell icon operation to finish");
      WaitForSingleObject(iconThread, INFINITE);
    }
    CloseHandle(iconThread);
  }
  if (wakeEvent) CloseHandle(wakeEvent);
  UnregisterClassW(className, Module());
}
