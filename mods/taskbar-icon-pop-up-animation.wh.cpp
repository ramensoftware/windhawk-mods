// ==WindhawkMod==
// @id              taskbar-icon-pop-up-animation
// @name            Taskbar Icon Pop-Up Animation
// @description     Live taskbar button magnification on multiple monitors
// @version         1.0.0
// @author          VibeHurt
// @github          https://github.com/VibeHurt
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -lole32 -lruntimeobject -lwindowsapp -luser32 -lversion
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Taskbar Icon Pop-Up Animation

Hover over an app to lift its icon beyond the taskbar edge. Nearby icons
follow the pointer in a smooth wave. The taskbar keeps its normal height,
and notification badges and running indicators move with their buttons.

![Taskbar Icon Pop-Up Animation in action](https://raw.githubusercontent.com/VibeHurt/windhawk-mods/overhang-media/preview.gif)

## Why a separate mod?

Taskbar Dock Animation and Taskbar Dock Animation Plus scale buttons inside
the taskbar, where the edge can clip them. This mod uses a separate
click-through window and live composition surfaces. It manages the window,
tracks button positions and restores the native visuals when the wave ends.
Each horizontal taskbar has its own animation window and display scale.
Keeping it separate lets users keep the standard taskbar
height and choose motion without magnification or include the system tray.

## Settings

- **Maximum scale** controls how far icons move and how large they get.
  Turn off **Enlarge icons** for motion at the original size.
- **Effect radius** controls how far the wave spreads to either side.
- **Animate system buttons** includes Start, Search, Task View and Widgets.
  Enable **Animate the system tray** as well for the clock, language
  selector and quick settings. Show desktop stays in place.

## Compatibility

Designed for horizontal taskbars at the top or bottom of each
screen on Windows 11 x64. Disable other taskbar dock animations before use.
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
  $description: "Default: 140 px. Range: 1 to 1000 px. The effect fades with horizontal distance from the pointer to each button's center."
- animateSystemButtons: true
  $name: Animate system buttons
  $description: "Default: on. Includes Start, Search, Task View and Widgets."
- animateTray: false
  $name: Animate the system tray
  $description: "Default: off. Includes the clock, language selector and other tray buttons when Animate system buttons is on. Show desktop stays in place."
- magnify: true
  $name: Enlarge icons
  $description: "Default: on. Turn off to move icons at their original size."
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#undef GetCurrentTime
#include <dwmapi.h>
#include <winrt/Windows.Foundation.h>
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
std::mutex windowLock;

// Only the XAML thread that created the popup accesses the session.
struct Button {
  FrameworkElement owner{nullptr}, content{nullptr};
  Visual native{nullptr};
  SpriteVisual copy{nullptr};
  CompositionVisualSurface surface{nullptr};
  float originalOpacity{}, scale{1};
  Rect lastBounds{};
  float lastScale{};
  bool hidden{};
  bool lastZoom{};
  bool trayButton{};
  ULONGLONG preparingSince{};
  Windows::Foundation::IAsyncAction prepared{nullptr};
  Windows::Foundation::IAsyncAction restoreCommit{nullptr};
  ULONGLONG fadeStart{};
};
struct Session {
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
  POINT rootOrigin{};
  RECT barRect{};
  int overlayHeight{};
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
void Restore(Button& b, Session& s) noexcept {
  if (b.hidden) {
    try {
      b.native.Opacity(b.originalOpacity);
    } catch (...) {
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
  KillTimer(s.window, 1);
  ShowWindow(s.window, SW_HIDE);
  s.lastScan = s.lastTick = 0;
  s.watchingTrayEntry = false;
  s.settled = false;
  s.idleSince = GetTickCount64();
  KillTimer(s.window, 2);
  POINT cursor{};
  RECT bounds{};
  if (!stopping && !s.invalidated && systemButtons && trayButtons &&
      GetCursorPos(&cursor) &&
      GetWindowRect(s.bar, &bounds) && PtInRect(&bounds, cursor) &&
      GetAncestor(WindowFromPoint(cursor), GA_ROOT) == s.bar)
    SetTimer(s.window, 2, 45, nullptr);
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
      rect.right - rect.left <= rect.bottom - rect.top)
    return false;
  HWND fg = GetForegroundWindow();
  if (!fg || fg == bar || fg == GetShellWindow()) return true;
  wchar_t cls[32]{};
  GetClassNameW(fg, cls, 32);
  if (!wcscmp(cls, L"WorkerW") || !wcscmp(cls, L"Progman")) return true;
  MONITORINFO mi{sizeof(mi)};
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
  if (!s.lastScan || now - s.lastScan >= 350) {
    std::vector<Button> next;
    Collect(root.Content(), next);
    for (auto& b : next) {
      auto it =
          std::find_if(s.buttons.begin(), s.buttons.end(), [&](auto& old) {
            return old.owner == b.owner && old.content == b.content;
          });
      if (it != s.buttons.end() && it->native == b.native) {
        b = std::move(*it);
        it->hidden = false;
      }
    }
    for (auto& old : s.buttons) Restore(old, s);
    s.buttons = std::move(next);
    s.lastScan = now;
  }
  MONITORINFO mi{sizeof(mi)};
  if (!GetMonitorInfoW(MonitorFromWindow(s.bar, MONITOR_DEFAULTTONEAREST),
                       &mi)) {
    Idle(s);
    return;
  }
  const bool top =
      bar.top - mi.rcMonitor.top < mi.rcMonitor.bottom - bar.bottom;
  const int height = bar.bottom - bar.top;
  const int peak = maxPercent.load();
  const bool visible = IsWindowVisible(s.window);
  // Leave space for the template gutter as well as the magnified button.
  // When the limit is lowered mid-hover, keep room for the return animation.
  const int overlayHeight =
      std::max({2 * height, visible ? s.overlayHeight : 0,
                int(std::ceil((height + 4 * s.dpi) * (peak / 100.f)))});
  const int overlayTop = top ? bar.top : bar.bottom - overlayHeight;
  const float anchor = top ? 0.f : float(overlayHeight);
  const float easing =
      1 -
      std::exp(-18.f * std::clamp<float>(
                           s.lastTick ? float(now - s.lastTick) * .001f : .016f,
                           .001f, .05f));
  s.lastTick = now;
  auto content = root.Content();
  struct Entry {
    Rect r;
    float distance;
  };
  std::vector<Entry> entries;
  entries.reserve(s.buttons.size());
  bool overButton = false;
  for (auto& b : s.buttons) {
    Rect r{};
    if (b.content.IsLoaded() && b.owner.Visibility() == Visibility::Visible) {
      r = b.content.TransformToVisual(content).TransformBounds(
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
    float d = std::abs(p.x - (r.X + r.Width / 2));
    if (r.Width > 0 && r.Height > 0) {
      if (d <= r.Width / 2 + 2)
        overButton = true;
      else if (b.trayButton && !overButton) {
        // The clock and quick-settings hit targets include padding
        // outside the template child that we mirror.
        const auto hit = b.owner.TransformToVisual(content).TransformBounds(
            {0, 0, float(b.owner.ActualWidth()),
             float(b.owner.ActualHeight())});
        const auto left = s.rootOrigin.x + hit.X * s.dpi;
        if (p.x >= left && p.x < left + hit.Width * s.dpi) overButton = true;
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
  if (!visible || s.overlayHeight != overlayHeight ||
      !AboveTaskbar(s.window, s.bar)) {
    if (!SetWindowPos(s.window, HWND_TOPMOST, bar.left, overlayTop,
                      bar.right - bar.left, overlayHeight,
                      SWP_NOACTIVATE | SWP_SHOWWINDOW) ||
        !AboveTaskbar(s.window, s.bar)) {
      s.invalidated = true;
      Idle(s);
      return;
    }
    s.overlayHeight = overlayHeight;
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
  for (size_t i = 0; i < s.buttons.size(); ++i) {
    auto& b = s.buttons[i];
    auto [r, d] = entries[i];
    const float u = std::min(1.f, d / radiusPx.load());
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
    const bool zoom = magnify.load();
    if (!b.copy) {
      b.originalOpacity = b.native.Opacity();
      if (b.originalOpacity <= 0) continue;
      auto visual = ElementCompositionPreview::GetElementVisual(b.content);
      b.surface = s.compositor.CreateVisualSurface();
      b.surface.SourceVisual(visual);
      b.copy = s.compositor.CreateSpriteVisual();
      b.copy.Brush(s.compositor.CreateSurfaceBrush(b.surface));
      b.copy.Opacity(b.originalOpacity);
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
    // Stage the live visual at native size while the original is visible.
    if (b.preparingSince) b.scale = 1;
    const float imageScale = zoom ? b.scale : 1;
    if (b.lastScale != b.scale || b.lastBounds != r || b.lastZoom != zoom) {
      // A badge or a pressed-state effect may extend beyond the
      // template's layout rectangle. Sample a transparent gutter too.
      constexpr float gutter = 4;
      const float pad = gutter * s.dpi;
      b.surface.SourceOffset({-gutter, -gutter});
      b.surface.SourceSize({float(b.content.ActualWidth()) + 2 * gutter,
                            float(b.content.ActualHeight()) + 2 * gutter});
      b.copy.Size({r.Width + 2 * pad, r.Height + 2 * pad});
      b.copy.Scale({imageScale, imageScale, 1});
      const float x =
          r.X - bar.left + (1 - imageScale) * r.Width * .5f - pad * imageScale;
      const float y = anchor +
                      (r.Y - overlayTop + r.Height * .5f - anchor) * b.scale -
                      (r.Height * .5f + pad) * imageScale;
      b.copy.Offset({zoom ? x : std::round(x), zoom ? y : std::round(y), 0});
      b.lastScale = b.scale;
      b.lastBounds = r;
      b.lastZoom = zoom;
    }
    // Only the ancestor is transparent. The sampled subtree stays live.
    if (resting) {
      ReturnToNative(b, s, now);
    } else if (!b.hidden && !b.preparingSince) {
      b.restoreCommit = nullptr;
      b.fadeStart = 0;
      b.copy.Opacity(b.originalOpacity);
      b.native.Opacity(0);
      b.hidden = true;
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
    const bool cachedOrigin = session && session->frame == frame &&
                              EqualRect(&rect, &session->barRect) &&
                              session->dpi == dpi;
    POINT origin = cachedOrigin ? session->rootOrigin : POINT{};
    const auto now = GetTickCount64();
    const bool restart =
        session && (session->invalidated || session->dpi != dpi ||
                    session->frame != frame ||
                    (session->lastTick && !EqualRect(&rect, &session->barRect)) ||
                    (!session->lastTick && session->idleSince &&
                     now - session->idleSince > 2000) ||
                    (session->lastTick && now - session->lastTick > 2000));
    bool located = cachedOrigin;
    if (event && (!session || !session->lastTick || restart)) {
      Input::PointerRoutedEventArgs args{nullptr};
      check_hresult(event->QueryInterface(
          guid_of<Input::PointerRoutedEventArgs>(), put_abi(args)));
      auto point = args.GetCurrentPoint(frame);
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

std::atomic<bool> viewClaimed{}, trayClaimed{};
decltype(&LoadLibraryExW) LoadLibraryExW_Original;

bool ModulesClaimed() { return viewClaimed && trayClaimed; }

// Claim each group before resolving symbols, which can itself load DLLs.
// Check once during initialization, once after hooks activate, and on late
// loads.
bool InstallAvailableHooks(bool applyNow) {
  if (stopping || ModulesClaimed()) return true;
  HMODULE view = ViewModule();
  HMODULE tray = GetModuleHandleW(L"SystemTray.dll");
  if (!tray && view && !trayClaimed) {
    tray = HostsTray(view) ? view : GetModuleHandleW(L"ExplorerExtensions.dll");
  }

  bool pending = false;
  if (view && !viewClaimed.exchange(true)) {
    bool inlineTray = tray == view && !trayClaimed.exchange(true);
    if (!HookTaskbarModule(view, true, inlineTray)) {
      Wh_Log(L"TaskbarFrame pointer handler unavailable");
      return false;
    }
    pending = true;
  }
  if (tray && tray != view && !trayClaimed.exchange(true)) {
    if (HookTaskbarModule(tray, false, true))
      pending = true;
    else
      Wh_Log(L"Tray pointer handlers unavailable");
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
  if ((!viewClaimed && loaded == ViewModule()) ||
      (!trayClaimed &&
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
  magnify = Wh_GetIntSetting(L"magnify") != 0;
}
}  // namespace
BOOL Wh_ModInit() {
  Settings();
  WNDCLASSW wc{};
  wc.lpfnWndProc = OverlayWndProc;
  wc.hInstance = Module();
  wc.lpszClassName = className;
  if (!RegisterClassW(&wc)) return FALSE;
  if (InitializeHooks()) return TRUE;
  UnregisterClassW(className, Module());
  return FALSE;
}
void Wh_ModAfterInit() {
  // A DLL may have loaded between the initial scan and hook activation.
  InstallAvailableHooks(true);
}
void Wh_ModSettingsChanged() { Settings(); }
void Wh_ModBeforeUninit() {
  stopping = true;
  std::vector<HWND> windows;
  {
    std::lock_guard guard(windowLock);
    for (auto s : sessions) windows.push_back(s->window);
  }
  for (HWND w : windows)
    if (GetClassLongPtrW(w, GCLP_WNDPROC) == ULONG_PTR(OverlayWndProc))
      SendMessageW(w, closeOverlay, 0, 0);
}
void Wh_ModUninit() { UnregisterClassW(className, Module()); }
