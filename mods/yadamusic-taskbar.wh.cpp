// ==WindhawkMod==
// @id              yadamusic-taskbar
// @name            YadaMusic Taskbar Now Playing
// @description     Reserve a native taskbar slot for the YadaMusic desktop player
// @version         0.2.1
// @author          IKurokami
// @github          https://github.com/IKurokami
// @homepage        https://github.com/IKurokami/YadaMusic
// @license         GPL-3.0-only
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ldcomp -lole32 -lruntimeobject -lwindowsapp -lcomctl32 -luser32 -ladvapi32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
## YadaMusic Taskbar Now Playing

Control music from the Windows 11 taskbar. Hover to open Now Playing,
seek in a song, change the volume or browse the queue.

![Horizontal taskbar](https://raw.githubusercontent.com/IKurokami/YadaMusic/refs/tags/v2.5.1/media/v251-bottom.png)

1. Install [YadaMusic 2.5.1 or later](https://github.com/IKurokami/YadaMusic/releases/latest)
   for Windows x64. Both Full and Lite work, including portable builds.
2. Enable this mod. Allow Windhawk to finish resolving symbols.
3. In YadaMusic, enable **Settings → General → Startup and closing →
   Taskbar Now Playing** and start a song. Reconnection can take 30 seconds.

This mod reserves space next to the system tray while the player is connected.
YadaMusic draws the controls and handles playback. Closing the player completely
or switching off the setting releases the space.

YadaMusic also supports the Windows media controls used by general media
widgets. This integration additionally opens the player's own interactive
Up next queue, favorite button and per-track controls. The app handles their
state and renders the transition from the taskbar into the same player panel.

The mod checks for Windows 11 x64 build 22621, 22631, 26100, 26200 or 26300
and a compatible XAML system tray. Custom taskbars may change this layout.
On vertical taskbars, the compact player hides the song title.

[Setup, screenshots and troubleshooting](https://github.com/IKurokami/YadaMusic/tree/main/windhawk)
*/
// ==/WindhawkModReadme==

// SPDX-License-Identifier: GPL-3.0-only
#include <windows.h>
#include <sddl.h>
#include <cstdint>
#include <string>
#include <array>
#include <atomic>
#include <utility>
#include <chrono>
#include <functional>

namespace yada::wire {
using U = uint32_t;
inline constexpr U signature = 0x42544d59;
inline constexpr uint16_t version = 1;
enum class Op : uint16_t {
    Hello = 1,
    Welcome,
    Create,
    Resize,
    Destroy,
    Layout,
    Removed,
    Tap,
    Ping,
    Pong,
    Hover
};
enum Capability : U {
    Surface = 1,
    Pointer = 2,
    Dynamic = 4,
    Multiple = 8,
    Style = 16,
    HoverInput = 32
};
enum Flag : U {
    Visible = 1,
    Vertical = 2,
    Dark = 4,
    HighContrast = 8,
    RightClick = 16,
    Leave = 32
};
inline constexpr U required = Surface | Pointer | Dynamic | Style,
                   capabilities = required | Multiple | HoverInput;
inline constexpr U maxSlots = 16, heartbeat = 5000, lease = 16000;
struct Message {
    U magic = signature;
    uint16_t revision = version;
    Op op{};
    U flags{}, slot{}, serial{}, width{}, height{}, dpi{};
    int32_t x{}, y{};
    uint64_t surface{};
    explicit Message(Op value = {}) : op(value) {}
    bool valid() const {
        if (magic != signature || revision != version || slot > maxSlots)
            return false;
        const bool empty = !surface && !x && !y && !dpi && !height;
        switch (op) {
            case Op::Hello:
            case Op::Welcome:
                return empty && !slot && !serial && !width &&
                       (flags & required) == required;
            case Op::Create:
            case Op::Resize:
                return empty && !flags && !slot && !serial && width >= 64 &&
                       width <= 512;
            case Op::Destroy:
            case Op::Ping:
            case Op::Pong:
                return empty && !flags && !slot && !width && !serial;
            case Op::Layout:
                return slot && serial && surface && surface <= UINT32_MAX &&
                       width && height && width <= 4096 && height <= 4096 &&
                       width * height <= 2097152 && dpi >= 48 && dpi <= 768 &&
                       !(flags & ~U(Visible | Vertical | Dark | HighContrast));
            case Op::Tap:
            case Op::Hover:
                return slot && serial && !surface && !width && !height &&
                       !dpi && x >= 0 && y >= 0 && x < 4096 && y < 4096 &&
                       (!flags || (op == Op::Tap ? flags == RightClick
                                                 : flags == Leave && !x && !y));
            case Op::Removed:
                return slot && serial && empty && !width && !flags;
        }
        return false;
    }
};
static_assert(sizeof(Message) == 48);
struct Handle {
    HANDLE h = nullptr;
    Handle() = default;
    explicit Handle(HANDLE raw)
        : h(raw == INVALID_HANDLE_VALUE ? nullptr : raw) {}
    Handle(const Handle&) = delete;
    Handle(Handle&& other) noexcept : h(std::exchange(other.h, nullptr)) {}
    Handle& operator=(Handle&& other) noexcept {
        if (this != &other) {
            if (h)
                CloseHandle(h);
            h = std::exchange(other.h, nullptr);
        }
        return *this;
    }
    ~Handle() {
        if (h)
            CloseHandle(h);
    }
    explicit operator bool() const { return h != nullptr; }
};
inline Handle event(bool manual = false) {
    return Handle(CreateEventW(nullptr, manual, FALSE, nullptr));
}
inline std::wstring pipeName() {
    DWORD id{};
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &id))
        return {};
    return L"\\\\.\\pipe\\YadaMusic.NowPlaying.v1." + std::to_wstring(id);
}
inline std::wstring userSid(HANDLE process) {
    HANDLE token{};
    if (!OpenProcessToken(process, TOKEN_QUERY, &token))
        return {};
    Handle owner(token);
    alignas(TOKEN_USER) unsigned char
        data[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
    DWORD size{};
    if (!GetTokenInformation(token, TokenUser, data, sizeof(data), &size))
        return {};
    LPWSTR sid = nullptr;
    if (!ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(data)->User.Sid,
                                &sid))
        return {};
    std::wstring result(sid);
    LocalFree(sid);
    return result;
}
inline bool sameUser(HANDLE process, DWORD pid) {
    DWORD a{}, b{};
    auto self = userSid(GetCurrentProcess());
    return !self.empty() && self == userSid(process) &&
           ProcessIdToSessionId(pid, &a) &&
           ProcessIdToSessionId(GetCurrentProcessId(), &b) && a == b;
}
inline Handle serverPipe(std::wstring name = pipeName()) {
    auto sid = userSid(GetCurrentProcess());
    if (sid.empty() || name.empty())
        return {};
    auto acl = L"D:P(A;;GA;;;" + sid + L")";
    PSECURITY_DESCRIPTOR desc{};
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(
            acl.c_str(), SDDL_REVISION_1, &desc, nullptr))
        return {};
    SECURITY_ATTRIBUTES sa{sizeof(sa), desc, FALSE};
    Handle h(CreateNamedPipeW(
        name.c_str(),
        PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED |
            FILE_FLAG_FIRST_PIPE_INSTANCE,
        PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_REJECT_REMOTE_CLIENTS,
        1, 8192, 8192, 0, &sa));
    LocalFree(desc);
    return h;
}
inline Handle clientPipe(std::wstring name = pipeName()) {
    if (name.empty())
        return {};
    Handle pipe(CreateFileW(
        name.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING,
        FILE_FLAG_OVERLAPPED | SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION,
        nullptr));
    DWORD mode = PIPE_READMODE_MESSAGE;
    if (!pipe || !SetNamedPipeHandleState(pipe.h, &mode, nullptr, nullptr))
        return {};
    return pipe;
}
// Only worker threads own pipe I/O. Every pending request is retired before
// its OVERLAPPED structure or its message can leave scope.
struct Transfer {
    HANDLE pipe;
    Handle done = event(true);
    OVERLAPPED op{};
    bool pending = false;
    explicit Transfer(HANDLE p) : pipe(p) { op.hEvent = done.h; }
    ~Transfer() {
        if (pending) {
            DWORD n{};
            CancelIoEx(pipe, &op);
            GetOverlappedResult(pipe, &op, &n, TRUE);
        }
    }
    bool start(BOOL success) {
        if (!success && GetLastError() != ERROR_IO_PENDING)
            return false;
        pending = true;
        if (success)
            SetEvent(done.h);
        return true;
    }
    bool finish(bool connect = false) {
        pending = false;
        DWORD n{};
        return GetOverlappedResult(pipe, &op, &n, FALSE) &&
               (connect || n == sizeof(Message));
    }
    bool wait(HANDLE stop, DWORD ms, bool connect = false) {
        HANDLE events[]{stop, done.h};
        return WaitForMultipleObjects(2, events, FALSE, ms) ==
                   WAIT_OBJECT_0 + 1 &&
               finish(connect);
    }
};
inline bool accept(HANDLE pipe, HANDLE stop) {
    Transfer io(pipe);
    if (!io.done)
        return false;
    BOOL ok = ConnectNamedPipe(pipe, &io.op);
    if (!ok && GetLastError() == ERROR_PIPE_CONNECTED)
        return true;
    return io.start(ok) && io.wait(stop, INFINITE, true);
}
struct Deadline {
    using Clock = std::chrono::steady_clock;
    Clock::time_point at = Clock::time_point::max();
    std::function<bool()> fire;
    void after(int ms) { at = Clock::now() + std::chrono::milliseconds(ms); }
    void cancel() { at = Clock::time_point::max(); }
};
struct Channel {
    HANDLE pipe, stop;
    bool send(const Message& m) const {
        Transfer io(pipe);
        return m.valid() && io.done &&
               io.start(WriteFile(pipe, &m, sizeof(m), nullptr, &io.op)) &&
               io.wait(stop, 1500);
    }
    template <class Receive, class Changed>
    void run(HANDLE change,
             Receive receive,
             Changed changed,
             Deadline* timer = nullptr,
             bool pump = false) const {
        Message m;
        Transfer read(pipe);
        if (!read.done)
            return;
        HANDLE events[]{stop, read.done.h, change};
        auto last = GetTickCount64(), due = last + heartbeat;
        bool first = true;
        for (;;) {
            if (!read.pending) {
                read.op = {};
                read.op.hEvent = read.done.h;
                ResetEvent(read.done.h);
                if (!read.start(
                        ReadFile(pipe, &m, sizeof(m), nullptr, &read.op)))
                    return;
            }
            auto now = GetTickCount64();
            if (now - last >= lease)
                return;
            if (now >= due) {
                if (first)
                    return;
                if (!send(Message(Op::Ping)))
                    return;
                due = now + heartbeat;
            }
            DWORD wait = DWORD(due - now);
            if (timer && timer->at != Deadline::Clock::time_point::max()) {
                auto left = std::chrono::ceil<std::chrono::milliseconds>(
                                timer->at - Deadline::Clock::now())
                                .count();
                if (left <= 0) {
                    timer->cancel();
                    if (!timer->fire())
                        return;
                    continue;
                }
                if (left < wait)
                    wait = DWORD(left);
            }
            auto result =
                pump ? MsgWaitForMultipleObjectsEx(3, events, wait, QS_ALLINPUT,
                                                   MWMO_INPUTAVAILABLE)
                     : WaitForMultipleObjects(3, events, FALSE, wait);
            if (pump && result == WAIT_OBJECT_0 + 3) {
                MSG message{};
                for (int n = 0;
                     n < 32 && PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE);
                     ++n) {
                    if (message.message == WM_QUIT)
                        return;
                    DispatchMessageW(&message);
                }
                continue;
            }
            if (result == WAIT_TIMEOUT)
                continue;
            if (result == WAIT_OBJECT_0 + 2) {
                if (!changed())
                    return;
                continue;
            }
            if (result != WAIT_OBJECT_0 + 1 || !read.finish() || !m.valid())
                return;
            if (first && m.op != Op::Hello && m.op != Op::Welcome)
                return;
            first = false;
            last = GetTickCount64();
            if (m.op == Op::Ping) {
                if (!send(Message(Op::Pong)))
                    return;
            } else if (m.op != Op::Pong && !receive(m))
                return;
        }
    }
};
}  // namespace yada::wire

#include <commctrl.h>
#include <dcomp.h>
#include <windows.ui.composition.interop.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.Devices.Input.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <algorithm>
#include <cmath>
#include <mutex>
#include <thread>
#include <memory>

namespace {
namespace ipc = ::yada::wire;
namespace ui = winrt::Windows::UI;
namespace x = ui::Xaml;
namespace c = x::Controls;
namespace media = x::Media;
using Peer = x::Automation::Peers::FrameworkElementAutomationPeer;
namespace comp = ui::Composition;
namespace foundation = winrt::Windows::Foundation;
using Preview = x::Hosting::ElementCompositionPreview;
using ipc::Message;
using ipc::Op;
using ipc::U;
using Frame = x::FrameworkElement;

// One message-only HWND per root. All XAML references stay on its owning
// thread.
constexpr UINT syncMsg = WM_APP + 1, retireMsg = WM_APP + 2;
struct Entry {
    HWND hwnd{};
    void* identity{};
    DWORD thread{};
};
std::array<Entry, ipc::maxSlots> entries{};
std::mutex gate;
std::atomic_bool stopping{};
std::atomic<U> sequence{};
ipc::Handle stop, changed;

struct Request {
    U epoch{}, extent{};
};
Request desired;
std::array<Message, 64> queue;
size_t used{};

void request(U extent, bool reset) {
    std::lock_guard lock(gate);
    if (reset) {
        ++desired.epoch;
        used = 0;
    }
    desired.extent = extent;
    for (auto& e : entries)
        if (e.hwnd)
            PostMessageW(e.hwnd, syncMsg, 0, 0);
}
void publish(U epoch, const Message& m) {
    if (!m.valid())
        return;
    std::lock_guard lock(gate);
    if (!desired.extent || desired.epoch != epoch || stopping)
        return;
    // A burst of moves must never displace a layout, leave or tap.
    if (m.op == Op::Tap) {
        if (used >= queue.size() - 2 * ipc::maxSlots)
            return;
    } else {
        for (size_t i = 0; i < used; ++i)
            if (queue[i].op != Op::Tap && queue[i].slot == m.slot &&
                (queue[i].op == Op::Hover) == (m.op == Op::Hover)) {
                std::move(queue.begin() + i + 1, queue.begin() + used,
                          queue.begin() + i);
                --used;
                break;
            }
    }
    if (used < queue.size()) {
        queue[used++] = m;
        SetEvent(changed.h);
    }
}
void reportSlotError(const wchar_t* message);
bool authorized(HANDLE pipe) {
    ULONG pid{};
    // The Windhawk 1.7.3 MinGW import library lacks this entry point.
    auto getClient =
        reinterpret_cast<decltype(&GetNamedPipeClientProcessId)>(GetProcAddress(
            GetModuleHandleW(L"kernel32.dll"), "GetNamedPipeClientProcessId"));
    if (!getClient || !getClient(pipe, &pid))
        return false;
    ipc::Handle app(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid));
    WCHAR path[1024];
    DWORD n = std::size(path);
    if (!app || !ipc::sameUser(app.h, pid) ||
        !QueryFullProcessImageNameW(app.h, 0, path, &n))
        return false;
    auto base = wcsrchr(path, L'\\');
    return base && !_wcsicmp(base + 1, L"YadaMusic.exe");
}
void serve(HANDLE pipe) {
    if (!authorized(pipe)) {
        reportSlotError(L"Rejected an unauthorized taskbar client");
        return;
    }
    ipc::Channel link{pipe, stop.h};
    bool welcomed = false, active = false, hover = false;
    link.run(
        changed.h,
        [&](const Message& m) {
            if (!welcomed) {
                if (m.op != Op::Hello || !(m.flags & ipc::Multiple))
                    return false;
                Message reply(Op::Welcome);
                reply.flags = m.flags & ipc::capabilities;
                hover = bool(reply.flags & ipc::HoverInput);
                welcomed = true;
                return link.send(reply);
            }
            if (m.op == Op::Create && !active) {
                active = true;
                request(m.width, true);
                return true;
            }
            if (m.op == Op::Resize && active) {
                request(m.width, false);
                return true;
            }
            if (m.op == Op::Destroy && active) {
                active = false;
                request(0, true);
                return true;
            }
            return false;
        },
        [&] {
            std::array<Message, 64> pending;
            size_t count;
            {
                std::lock_guard lock(gate);
                count = std::exchange(used, 0);
                std::copy_n(queue.begin(), count, pending.begin());
            }
            for (size_t i = 0; i < count; ++i) {
                if (pending[i].op == Op::Hover && !hover)
                    continue;
                if (!link.send(pending[i]))
                    return false;
            }
            return true;
        });
}

c::Panel findPanel(const x::DependencyObject& node, int depth = 5) {
    if (!node || depth < 0)
        return nullptr;
    if (auto panel = node.try_as<c::Panel>();
        panel && panel.Name() == L"SystemTrayFrameGrid")
        return panel;
    for (int i = 0, n = media::VisualTreeHelper::GetChildrenCount(node); i < n;
         ++i) {
        auto found =
            findPanel(media::VisualTreeHelper::GetChild(node, i), depth - 1);
        if (found)
            return found;
    }
    return nullptr;
}
template <typename Collection, typename Item>
void eraseOwned(const Collection& list, const Item& value) {
    U at{};
    if (value && list.IndexOf(value, at))
        list.RemoveAt(at);
}
struct Slot {
    HWND hwnd{};
    U index{}, epoch{}, serial{};
    winrt::weak_ref<Frame> frame;
    c::Panel panel{nullptr};
    c::Border host{nullptr};
    Peer hostBounds{nullptr}, frameBounds{nullptr};
    c::ColumnDefinition column{nullptr};
    c::RowDefinition row{nullptr};
    ipc::Handle handle;
    Message last;
    bool vertical{}, scheduled{}, rejected{};
    x::FrameworkElement::Unloaded_revoker unloaded;
    x::FrameworkElement::Loaded_revoker loaded;
    x::FrameworkElement::Loaded_revoker mounted;
    x::FrameworkElement::LayoutUpdated_revoker layout;
    x::FrameworkElement::ActualThemeChanged_revoker theme;
    x::UIElement::Tapped_revoker tap;
    x::UIElement::RightTapped_revoker menu;
    x::UIElement::PointerEntered_revoker entered;
    x::UIElement::PointerMoved_revoker moved;
    x::UIElement::PointerExited_revoker exited;
    x::UIElement::PointerCanceled_revoker canceled;
    x::XamlRoot::Changed_revoker rootChanged;

    void schedule() noexcept {
        if (!scheduled && !stopping)
            scheduled = PostMessageW(hwnd, syncMsg, 0, 0) != FALSE;
    }
    void clear() noexcept {
        entered.revoke();
        moved.revoke();
        exited.revoke();
        canceled.revoke();
        mounted.revoke();
        layout.revoke();
        theme.revoke();
        tap.revoke();
        menu.revoke();
        rootChanged.revoke();
        if (last.slot) {
            Message m(Op::Removed);
            m.serial = serial;
            m.slot = index;
            publish(epoch, m);
            last = Message();
        }
        if (host)
            try {
                Preview::SetElementChildVisual(host, nullptr);
            } catch (...) {
            }
        if (panel) {
            try {
                eraseOwned(panel.Children(), host);
            } catch (...) {
            }
            try {
                if (column)
                    eraseOwned(panel.as<c::Grid>().ColumnDefinitions(), column);
            } catch (...) {
            }
            try {
                if (row)
                    eraseOwned(panel.as<c::Grid>().RowDefinitions(), row);
            } catch (...) {
            }
        }
        column = nullptr;
        row = nullptr;
        hostBounds = nullptr;
        frameBounds = nullptr;
        host = nullptr;
        panel = nullptr;
        handle = {};
    }
    ~Slot() {
        loaded.revoke();
        unloaded.revoke();
        clear();
    }
    void input(foundation::Point point, bool right) noexcept {
        if (!last.slot)
            return;
        Message m(Op::Tap);
        m.slot = index;
        m.serial = serial;
        m.flags = right ? ipc::RightClick : 0;
        m.x = int(point.X * last.dpi / 96);
        m.y = int(point.Y * last.dpi / 96);
        publish(epoch, m);
    }
    void hover(const x::Input::PointerRoutedEventArgs& e, bool leave) noexcept {
        if (!last.slot || !(last.flags & ipc::Visible))
            return;
        try {
            if (e.Pointer().PointerDeviceType() ==
                winrt::Windows::Devices::Input::PointerDeviceType::Touch)
                return;
            Message m(Op::Hover);
            m.slot = index;
            m.serial = serial;
            if (!leave) {
                auto p = e.GetCurrentPoint(host).Position();
                m.x = int(std::floor(p.X * last.dpi / 96));
                m.y = int(std::floor(p.Y * last.dpi / 96));
                leave = U(m.x) >= last.width || U(m.y) >= last.height;
            }
            if (leave) {
                m.flags = ipc::Leave;
                m.x = m.y = 0;
            }
            publish(epoch, m);
        } catch (...) {
        }
    }
    void surface() {
        HANDLE raw{};
        winrt::check_hresult(DCompositionCreateSurfaceHandle(
            COMPOSITIONOBJECT_ALL_ACCESS, nullptr, &raw));
        handle = ipc::Handle(raw);
        auto compositor = Preview::GetElementVisual(host).Compositor();
        auto interop =
            compositor.as<ABI::Windows::UI::Composition::ICompositorInterop>();
        comp::ICompositionSurface surface{nullptr};
        winrt::check_hresult(interop->CreateCompositionSurfaceForHandle(
            raw, reinterpret_cast<
                     ABI::Windows::UI::Composition::ICompositionSurface**>(
                     winrt::put_abi(surface))));
        auto visual = compositor.CreateSpriteVisual();
        visual.RelativeSizeAdjustment({1, 1});
        visual.Clip(compositor.CreateInsetClip());
        auto brush = compositor.CreateSurfaceBrush(surface);
        brush.Stretch(comp::CompositionStretch::Fill);
        visual.Brush(brush);
        Preview::SetElementChildVisual(host, visual);
    }

    void attach(const x::XamlRoot& root, double extent) {
        serial = ++sequence;
        host = c::Border();
        host.Name(L"YadaMusicNowPlaying");
        host.Background(media::SolidColorBrush(ui::Colors::Transparent()));
        if (vertical)
            host.Height(extent);
        else
            host.Width(extent);
        surface();
        auto over = [this](auto&&, const auto& e) noexcept { hover(e, false); };
        auto out = [this](auto&&, const auto& e) noexcept { hover(e, true); };
        entered = host.PointerEntered(winrt::auto_revoke, over);
        moved = host.PointerMoved(winrt::auto_revoke, over);
        exited = host.PointerExited(winrt::auto_revoke, out);
        canceled = host.PointerCanceled(winrt::auto_revoke, out);
        tap = host.Tapped(winrt::auto_revoke,
                          [this](auto&&, const auto& e) noexcept {
                              try {
                                  input(e.GetPosition(host), false);
                                  e.Handled(true);
                              } catch (...) {
                              }
                          });
        menu = host.RightTapped(winrt::auto_revoke,
                                [this](auto&&, const auto& e) noexcept {
                                    try {
                                        input(e.GetPosition(host), true);
                                        e.Handled(true);
                                    } catch (...) {
                                    }
                                });
        mounted = host.Loaded(winrt::auto_revoke,
                              [this](auto&&, auto&&) noexcept { schedule(); });
        layout =
            host.LayoutUpdated(winrt::auto_revoke,
                               [this](auto&&, auto&&) noexcept { schedule(); });
        theme = host.ActualThemeChanged(
            winrt::auto_revoke,
            [this](auto&&, auto&&) noexcept { schedule(); });
        rootChanged =
            root.Changed(winrt::auto_revoke,
                         [this](auto&&, auto&&) noexcept { schedule(); });
        if (auto stack = panel.try_as<c::StackPanel>()) {
            if ((stack.Orientation() == c::Orientation::Vertical) != vertical)
                winrt::throw_hresult(E_NOTIMPL);
            stack.Children().InsertAt(0, host);
        } else {
            // Leave the shell's original indexes, bindings and spans untouched.
            auto grid = panel.as<c::Grid>();
            auto n = vertical ? grid.RowDefinitions().Size()
                              : grid.ColumnDefinitions().Size();
            if (!n)
                winrt::throw_hresult(E_NOTIMPL);
            for (auto item : grid.Children()) {
                auto child = item.as<Frame>();
                int end = vertical ? c::Grid::GetRow(child) +
                                         c::Grid::GetRowSpan(child)
                                   : c::Grid::GetColumn(child) +
                                         c::Grid::GetColumnSpan(child);
                if (end > int(n))
                    winrt::throw_hresult(E_NOTIMPL);
            }
            if (vertical) {
                row = c::RowDefinition();
                row.Height({1, x::GridUnitType::Auto});
                c::Grid::SetRow(host, n);
                c::Grid::SetColumnSpan(
                    host, std::max(1u, grid.ColumnDefinitions().Size()));
                grid.RowDefinitions().Append(row);
            } else {
                column = c::ColumnDefinition();
                column.Width({1, x::GridUnitType::Auto});
                c::Grid::SetColumn(host, n);
                c::Grid::SetRowSpan(host,
                                    std::max(1u, grid.RowDefinitions().Size()));
                grid.ColumnDefinitions().Append(column);
            }
            grid.Children().Append(host);
        }
    }
    void report(const x::XamlRoot& root) {
        auto width = host.ActualWidth(), height = host.ActualHeight();
        if (width <= 0 || height <= 0)
            return;
        auto scale = root.RasterizationScale();
        auto rect = host.TransformToVisual(panel).TransformBounds(
            {0, 0, float(width), float(height)});
        for (auto child : panel.Children()) {
            if (child == host || child.Visibility() == x::Visibility::Collapsed)
                continue;
            auto size = child.RenderSize();
            if (size.Width <= 0 || size.Height <= 0)
                continue;
            auto b = child.TransformToVisual(panel).TransformBounds(
                {0, 0, size.Width, size.Height});
            float dx = std::min(b.X + b.Width, rect.X + rect.Width) -
                       std::max(b.X, rect.X);
            float dy = std::min(b.Y + b.Height, rect.Y + rect.Height) -
                       std::max(b.Y, rect.Y);
            if (std::min(dx, dy) * scale > 1)
                winrt::throw_hresult(E_BOUNDS);
        }
        Message m(Op::Layout);
        m.slot = index;
        m.serial = serial;
        m.surface = uintptr_t(handle.h);
        m.width = std::lround(width * scale);
        m.height = std::lround(height * scale);
        m.dpi = std::lround(96 * scale);
        if (!hostBounds)
            hostBounds = Peer(host);
        auto location = hostBounds.GetBoundingRectangle();
        m.x = std::lround(location.X);
        m.y = std::lround(location.Y);
        if (root.IsHostVisible() && host.IsLoaded() &&
            host.Visibility() == x::Visibility::Visible)
            m.flags |= ipc::Visible;
        if (vertical)
            m.flags |= ipc::Vertical;
        if (host.ActualTheme() == x::ElementTheme::Dark)
            m.flags |= ipc::Dark;
        HIGHCONTRASTW hc{sizeof(hc)};
        if (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
            (hc.dwFlags & HCF_HIGHCONTRASTON))
            m.flags |= ipc::HighContrast;
        if (!m.valid())
            winrt::throw_hresult(E_BOUNDS);
        if (memcmp(&last, &m, sizeof(m))) {
            last = m;
            publish(epoch, m);
        }
    }
    void sync() noexcept {
        scheduled = false;
        Request req;
        {
            std::lock_guard lock(gate);
            req = desired;
        }
        try {
            if (epoch != req.epoch) {
                clear();
                epoch = req.epoch;
                rejected = false;
            }
            if (!req.extent || rejected || stopping)
                return;
            auto parent = frame.get();
            if (!parent)
                return;
            auto root = parent.XamlRoot();
            if (!root)
                return;
            if (host && media::VisualTreeHelper::GetParent(host) != panel)
                clear();
            if (!panel)
                panel = findPanel(parent);
            if (!panel)
                return;
            auto size = root.Size();
            bool upright = size.Height > size.Width;
            if (auto stack = panel.try_as<c::StackPanel>())
                upright = stack.Orientation() == c::Orientation::Vertical;
            if (host && upright != vertical) {
                clear();
                schedule();
                return;
            }
            vertical = upright;
            // Use the taskbar island's available length, including secondary
            // displays. Some hosts size their XAML root to the notification
            // area alone.
            double length = std::max(size.Width, size.Height);
            if (!frameBounds)
                frameBounds = Peer(parent);
            auto bounds = frameBounds.GetBoundingRectangle();
            POINT p{LONG(bounds.X + bounds.Width / 2),
                    LONG(bounds.Y + bounds.Height / 2)};
            MONITORINFO info{sizeof(info)};
            if (GetMonitorInfoW(MonitorFromPoint(p, MONITOR_DEFAULTTONEAREST),
                                &info)) {
                auto r = info.rcMonitor;
                length = (vertical ? r.bottom - r.top : r.right - r.left) /
                         root.RasterizationScale();
            }
            double native =
                vertical ? panel.ActualHeight() : panel.ActualWidth();
            if (host)
                native -= vertical ? host.ActualHeight() : host.ActualWidth();
            double extent = std::floor(std::min(
                {double(req.extent), length * .22, length * .5 - native}));
            if (extent < 64) {
                clear();
                return;
            }
            if (!host) {
                attach(root, extent);
                return;
            }
            if ((vertical ? host.Height() : host.Width()) != extent) {
                if (vertical)
                    host.Height(extent);
                else
                    host.Width(extent);
                return;
            }
            report(root);
        } catch (...) {
            clear();
            rejected = true;
            reportSlotError(
                L"Unsupported taskbar layout or composition surface");
        }
    }
};

LRESULT CALLBACK
dispatch(HWND hwnd, UINT msg, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR data) {
    auto slot = reinterpret_cast<Slot*>(data);
    if (msg == syncMsg) {
        slot->sync();
        return 0;
    }
    if (msg == retireMsg) {
        DestroyWindow(hwnd);
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(hwnd, dispatch, id);
        {
            std::lock_guard lock(gate);
            entries[slot->index - 1] = {};
        }
        delete slot;
    }
    return DefSubclassProc(hwnd, msg, w, l);
}

void observe(const Frame& parent) {
    DWORD tid = GetCurrentThreadId();
    void* key = winrt::get_abi(parent);
    {
        std::lock_guard lock(gate);
        for (auto& e : entries)
            if (e.identity == key && e.thread == tid) {
                if (desired.extent)
                    PostMessageW(e.hwnd, syncMsg, 0, 0);
                return;
            }
    }
    auto slot = std::make_unique<Slot>();
    slot->frame = winrt::make_weak(parent);
    HWND hwnd = CreateWindowExW(0, L"Static", nullptr, 0, 0, 0, 0, 0,
                                HWND_MESSAGE, nullptr, nullptr, nullptr);
    if (!hwnd)
        return;
    slot->hwnd = hwnd;
    try {
        slot->loaded =
            parent.Loaded(winrt::auto_revoke, [hwnd](auto&&, auto&&) noexcept {
                PostMessageW(hwnd, syncMsg, 0, 0);
            });
        slot->unloaded = parent.Unloaded(
            winrt::auto_revoke, [hwnd](auto&&, auto&&) noexcept {
                PostMessageW(hwnd, retireMsg, 0, 0);
            });
        std::lock_guard lock(gate);
        if (!stopping)
            for (U i = 0; i < entries.size(); ++i)
                if (!entries[i].hwnd) {
                    slot->index = i + 1;
                    if (!SetWindowSubclass(hwnd, dispatch, 1,
                                           DWORD_PTR(slot.get())))
                        break;
                    entries[i] = {hwnd, key, tid};
                    if (desired.extent)
                        slot->schedule();
                    slot.release();
                    return;
                }
    } catch (...) {
    }
    DestroyWindow(hwnd);
}

}  // namespace

#include <windhawk_utils.h>
#include <optional>
namespace {
void reportSlotError(const wchar_t* message) {
    Wh_Log(L"%ls", message);
}
[[clang::no_destroy]] std::optional<std::thread> worker;
using Measure = int(WINAPI*)(void*, foundation::Size, foundation::Size*);
Measure original;
int WINAPI measure(void* self,
                   foundation::Size available,
                   foundation::Size* result) {
    auto status = original(self, available, result);
    if (SUCCEEDED(status) && !stopping)
        try {
            Frame frame{nullptr};
            if (SUCCEEDED(static_cast<IUnknown*>(self)->QueryInterface(
                    winrt::guid_of<Frame>(), winrt::put_abi(frame))) &&
                frame)
                observe(frame);
        } catch (...) {
        }
    return status;
}
bool install(HMODULE module) {
    // SystemTray.dll, Taskbar.View.dll
    WindhawkUtils::SYMBOL_HOOK symbols[] = {
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
         &original,
         measure}};
    return WindhawkUtils::HookSymbols(module, symbols, std::size(symbols));
}
bool compatible() {
    using Version = LONG(WINAPI*)(OSVERSIONINFOW*);
    auto version = reinterpret_cast<Version>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion"));
    OSVERSIONINFOW v{sizeof(v)};
    if (!version || version(&v) || v.dwMajorVersion != 10)
        return false;
    switch (v.dwBuildNumber) {
        case 22621:
        case 22631:
        case 26100:
        case 26200:
        case 26300:
            return true;
        default:
            return false;
    }
}
HMODULE trayModule() {
    if (auto module = GetModuleHandleW(L"SystemTray.dll"))
        return module;
    auto view = GetModuleHandleW(L"Taskbar.View.dll");
    if (!view)
        return nullptr;
    WCHAR path[MAX_PATH];
    auto count = GetModuleFileNameW(view, path, MAX_PATH);
    if (count && count < MAX_PATH) {
        std::wstring sibling(path, count);
        sibling.resize(sibling.find_last_of(L'\\') + 1);
        sibling += L"SystemTray.dll";
        if (GetFileAttributesW(sibling.c_str()) != INVALID_FILE_ATTRIBUTES)
            return nullptr;
    }
    return view;
}
// A slow shell startup may load the tray well after the mod. Only wake
// the worker here. Resolving symbols or touching XAML on a loader thread
// can block startup. The event retains a notification during worker startup.
ipc::Handle trayLoaded;
std::atomic_bool waitingForTray{};
using LoadLibraryFn = decltype(&LoadLibraryExW);
LoadLibraryFn loadLibraryOriginal;
HMODULE WINAPI onLibraryLoaded(LPCWSTR name, HANDLE file, DWORD flags) {
    auto module = loadLibraryOriginal(name, file, flags);
    if (module && waitingForTray.load(std::memory_order_relaxed)) {
        auto error = GetLastError();
        if (module == GetModuleHandleW(L"SystemTray.dll") ||
            module == GetModuleHandleW(L"Taskbar.View.dll"))
            SetEvent(trayLoaded.h);
        SetLastError(error);
    }
    return module;
}

bool prepareTray() {
    if (original)
        return true;
    HANDLE events[] = {stop.h, trayLoaded.h};
    // Recheck after Windhawk activates the notification hook, covering
    // the window between Wh_ModInit and Wh_ModAfterInit.
    while (!stopping) {
        if (auto module = trayModule()) {
            waitingForTray = false;
            if (!install(module) || stopping || !Wh_ApplyHookOperations()) {
                Wh_Log(L"Could not enable the system tray layout hook");
                return false;
            }
            return true;
        }
        if (WaitForMultipleObjects(2, events, FALSE, INFINITE) !=
            WAIT_OBJECT_0 + 1)
            break;
    }
    return false;
}

void run() noexcept {
    try {
        if (!prepareTray() || stopping)
            return;
        EnumWindows(
            [](HWND h, LPARAM) -> BOOL {
                WCHAR name[64];
                DWORD pid{};
                GetWindowThreadProcessId(h, &pid);
                if (pid == GetCurrentProcessId() &&
                    GetClassNameW(h, name, 64) &&
                    (!wcscmp(name, L"Shell_TrayWnd") ||
                     !wcscmp(name, L"Shell_SecondaryTrayWnd")))
                    PostMessageW(h, WM_THEMECHANGED, 0, 0);
                return TRUE;
            },
            0);
        bool announce = true;
        while (!stopping) {
            auto pipe = ipc::serverPipe();
            if (!pipe) {
                if (WaitForSingleObject(stop.h, 3000) != WAIT_TIMEOUT)
                    return;
                continue;
            }
            if (announce) {
                announce = false;
                if (auto ready = RegisterWindowMessageW(
                        L"YadaMusic.NowPlaying.Ready.v1")) {
                    HWND app = nullptr;
                    while ((app = FindWindowExW(nullptr, app,
                                                L"YadaMusic.Desktop", nullptr)))
                        PostMessageW(app, ready, 0, 0);
                }
            }
            if (!ipc::accept(pipe.h, stop.h)) {
                if (WaitForSingleObject(stop.h, 500) != WAIT_TIMEOUT)
                    break;
                continue;
            }
            serve(pipe.h);
            request(0, true);
            DisconnectNamedPipe(pipe.h);
        }
    } catch (...) {
        request(0, true);
    }
}
}  // namespace

BOOL Wh_ModInit() {
    if (!compatible()) {
        Wh_Log(L"Unsupported Windows build");
        return FALSE;
    }
    stop = ipc::event(true);
    changed = ipc::event();
    if (!stop || !changed)
        return FALSE;
    if (auto module = trayModule()) {
        if (install(module))
            return TRUE;
        Wh_Log(L"Could not resolve the system tray layout symbols");
        return FALSE;
    }
    auto base = GetModuleHandleW(L"kernelbase.dll");
    if (!base)
        return FALSE;
    auto load =
        reinterpret_cast<LoadLibraryFn>(GetProcAddress(base, "LoadLibraryExW"));
    trayLoaded = ipc::event();
    if (!trayLoaded || !load ||
        !WindhawkUtils::SetFunctionHook(load, onLibraryLoaded,
                                        &loadLibraryOriginal))
        return FALSE;
    waitingForTray = true;
    return TRUE;
}
void Wh_ModAfterInit() {
    try {
        worker.emplace(run);
    } catch (...) {
        Wh_Log(L"Unable to start taskbar bridge");
    }
}
void Wh_ModBeforeUninit() {
    stopping = true;
    SetEvent(stop.h);
    waitingForTray = false;
    if (worker) {
        worker->join();
        worker.reset();
    }
    std::array<HWND, ipc::maxSlots> windows{};
    {
        std::lock_guard lock(gate);
        for (U i = 0; i < entries.size(); ++i)
            windows[i] = entries[i].hwnd;
    }
    for (auto hwnd : windows)
        if (hwnd)
            SendMessageW(hwnd, retireMsg, 0, 0);
}
void Wh_ModUninit() {}
