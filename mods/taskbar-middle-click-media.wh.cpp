// ==WindhawkMod==
// @id              taskbar-middle-click-media
// @name            Taskbar Middle Click Media
// @name:es         Multimedia con clic central en la barra de tareas
// @description     Middle-click empty taskbar space to pause all playing media sessions and resume them together
// @description:es  Pulsa la rueda sobre un hueco de la barra para pausar y reanudar las sesiones multimedia activas
// @version         1.0.0
// @author          Radiotbo3d
// @github          https://github.com/Radiotbo3d
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lwindowsapp -luser32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Middle Click Media

Press the mouse wheel over a blank part of the Windows 11 taskbar on any
monitor. All playing sessions that accept Windows media commands pause.
Click again to resume the sessions paused by this mod. Sessions that were
already paused stay paused. If another player starts first, the next click
pauses the currently playing group instead.

With no remembered group, a click resumes the current Windows media session.
If Windows exposes no sessions, the mod sends the standard Play/Pause command.
Browsers can group tabs or omit them. Enable media key support in your player.

Scrolling, taskbar buttons and system tray controls retain their usual actions.
Avoid assigning the same gesture in another mod.

## Español

Pulsa la rueda sin girarla en un hueco de la barra de tareas de Windows 11.
Otra pulsación reanuda las sesiones que el mod ha pausado. Si empieza a
sonar otra aplicación, la siguiente pulsación pausa el nuevo grupo activo.
Sin un grupo anterior, se intenta reanudar la sesión elegida por Windows.
El navegador puede ofrecer una sola sesión para varias pestañas.
*/
// ==/WindhawkModReadme==

#include <roapi.h>
#include <windowsx.h>
#include <initguid.h>
#include <uiautomation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <vector>

namespace {
using namespace winrt::Windows::Media::Control;
using Manager = GlobalSystemMediaTransportControlsSessionManager;
using Session = GlobalSystemMediaTransportControlsSession;
using Status = GlobalSystemMediaTransportControlsSessionPlaybackStatus;

bool IsTaskbar(HWND window) {
    WCHAR name[64]{};
    return window && GetClassNameW(window, name, ARRAYSIZE(name)) &&
           (!wcscmp(name, L"Shell_TrayWnd") ||
            !wcscmp(name, L"Shell_SecondaryTrayWnd"));
}

bool IsBackgroundClass(PCWSTR name) {
    return name && (!wcscmp(name, L"Taskbar.TaskbarFrameAutomationPeer") ||
                    !wcscmp(name, L"Windows.UI.Input.InputSite.WindowClass") ||
                    !wcscmp(name, L"Windows.UI.Composition.DesktopWindowContentBridge"));
}

bool IsEmpty(IUIAutomation* automation, HWND taskbar, POINT point) {
    // Test the original point even if the pointer has moved since the click.
    if (!IsTaskbar(taskbar) ||
        GetAncestor(WindowFromPoint(point), GA_ROOT) != taskbar) {
        return false;
    }

    // ElementFromPoint can return a transparent overlay (e.g. NVIDIA).
    // Query only this taskbar's tree, including siblings of the XAML frame
    // such as tray buttons. Fetch all rectangles in a single UIA request.
    winrt::com_ptr<IUIAutomationElement> bar;
    winrt::com_ptr<IUIAutomationCacheRequest> cache;
    winrt::com_ptr<IUIAutomationCondition> all;
    winrt::com_ptr<IUIAutomationElementArray> items;
    if (FAILED(automation->ElementFromHandle(taskbar, bar.put())) || !bar ||
        FAILED(automation->CreateCacheRequest(cache.put())) ||
        FAILED(cache->AddProperty(UIA_ClassNamePropertyId)) ||
        FAILED(cache->AddProperty(UIA_BoundingRectanglePropertyId)) ||
        FAILED(automation->CreateTrueCondition(all.put())) ||
        FAILED(bar->FindAllBuildCache(TreeScope_Descendants, all.get(),
                                      cache.get(), items.put())) || !items) {
        return false;
    }
    int count = 0;
    if (FAILED(items->get_Length(&count))) {
        return false;
    }
    bool insideFrame = false;
    for (int i = 0; i < count; ++i) {
        winrt::com_ptr<IUIAutomationElement> item;
        RECT rect{};
        if (FAILED(items->GetElement(i, item.put())) || !item ||
            FAILED(item->get_CachedBoundingRectangle(&rect))) {
            return false;
        }
        if (!PtInRect(&rect, point)) {
            continue;
        }
        BSTR name = nullptr;
        HRESULT hr = item->get_CachedClassName(&name);
        bool background = SUCCEEDED(hr) && IsBackgroundClass(name);
        if (background && !wcscmp(name, L"Taskbar.TaskbarFrameAutomationPeer")) {
            insideFrame = true;
        }
        SysFreeString(name);
        if (!background) {
            return false;
        }
    }
    return insideFrame;
}

void PlayPauseKey(HWND taskbar) {
    PostMessageW(taskbar, WM_APPCOMMAND, reinterpret_cast<WPARAM>(taskbar),
                 MAKELPARAM(0, APPCOMMAND_MEDIA_PLAY_PAUSE));
}

// Keep the actual session objects. An app id can refer to multiple players.
// Never resume a different tab by matching a title or a process name.
template <typename Player, typename Range>
void ToggleGroup(const Range& sessions, std::vector<Player>& paused,
                 auto&& fallback) {
    std::vector<Player> playing;
    for (auto const& session : sessions) {
        try {
            if (session.GetPlaybackInfo().PlaybackStatus() == Status::Playing) {
                playing.push_back(session);
            }
        } catch (const winrt::hresult_error&) {
            // A session can disappear between enumeration and inspection.
        }
    }
    if (!playing.empty()) {
        paused.clear();
        for (auto const& player : playing) {
            try {
                if (player.TryPauseAsync().get()) {
                    paused.push_back(player);
                }
            } catch (const winrt::hresult_error&) {
                Wh_Log(L"Pause unavailable");
            }
        }
        if (paused.empty()) {
            fallback();
        }
    } else if (!paused.empty()) {
        for (auto const& player : paused) {
            try {
                if (player.GetPlaybackInfo().PlaybackStatus() == Status::Paused) {
                    player.TryPlayAsync().get();
                }
            } catch (const winrt::hresult_error&) {
                Wh_Log(L"Session no longer available");
            }
        }
        paused.clear();
    } else {
        fallback();
    }
}

class Media {
    Manager manager{nullptr};
    std::vector<Session> paused;

public:
    void Toggle(HWND taskbar) {
        try {
            if (!manager) {
                manager = Manager::RequestAsync().get();
            }
            if (manager) {
                auto sessions = manager.GetSessions();
                ToggleGroup(sessions, paused, [&] {
                    auto current = manager.GetCurrentSession();
                    if (current && current.GetPlaybackInfo().PlaybackStatus() ==
                                       Status::Paused) {
                        if (current.TryPlayAsync().get()) {
                            return;
                        }
                    }
                    PlayPauseKey(taskbar);
                });
                return;
            }
        } catch (const winrt::hresult_error&) {
            manager = nullptr;
        }
        PlayPauseKey(taskbar);
    }
};

// Only enqueue middle clicks. UI Automation may call back into Explorer,
// so all hit tests and media operations run off the taskbar thread.
HANDLE worker;
DWORD workerId;
constexpr UINT kClick = WM_APP + 1;
decltype(&DispatchMessageW) dispatchOriginal;

bool MiddleDown(const MSG& msg) {
    if (msg.message == WM_POINTERDOWN && IS_POINTER_THIRDBUTTON_WPARAM(msg.wParam)) {
        POINTER_INPUT_TYPE type{};
        return GetPointerType(GET_POINTERID_WPARAM(msg.wParam), &type) &&
               type == PT_MOUSE;
    }
    return msg.message == WM_MBUTTONDOWN || msg.message == WM_MBUTTONDBLCLK;
}

LRESULT WINAPI DispatchHook(const MSG* msg) {
    if (msg && MiddleDown(*msg)) {
        HWND root = GetAncestor(msg->hwnd, GA_ROOT);
        if (IsTaskbar(root)) {
            // A pointer event can also be promoted to a legacy mouse event.
            static thread_local DWORD pointerTime;
            static thread_local HWND pointerRoot;
            if (msg->message == WM_POINTERDOWN) {
                pointerRoot = root;
                pointerTime = msg->time;
            } else if (pointerRoot == root && msg->time == pointerTime) {
                return dispatchOriginal(msg);
            }
            PostThreadMessageW(workerId, kClick, reinterpret_cast<WPARAM>(root),
                               MAKELPARAM(msg->pt.x, msg->pt.y));
        }
    }
    return dispatchOriginal(msg);
}

void RunWorker() {
    MSG msg{};
    winrt::com_ptr<IUIAutomation> automation;
    Media media;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.hwnd || msg.message != kClick) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            continue;
        }
        if (!automation &&
            FAILED(CoCreateInstance(CLSID_CUIAutomation, nullptr,
                                    CLSCTX_INPROC_SERVER,
                                    IID_PPV_ARGS(automation.put())))) {
            continue;
        }
        HWND taskbar = reinterpret_cast<HWND>(msg.wParam);
        POINT pt{GET_X_LPARAM(msg.lParam), GET_Y_LPARAM(msg.lParam)};
        if (IsEmpty(automation.get(), taskbar, pt)) {
            Wh_Log(L"Middle click on empty taskbar");
            media.Toggle(taskbar);
        }
    }
}

DWORD WINAPI WorkerMain(void*) {
    if (SUCCEEDED(RoInitialize(RO_INIT_MULTITHREADED))) {
        try {
            RunWorker();
        } catch (...) {
            Wh_Log(L"Media worker stopped");
        }
        RoUninitialize();
    }
    return 0;
}
}  // namespace

BOOL Wh_ModInit() {
    if (!Wh_SetFunctionHook(reinterpret_cast<void*>(DispatchMessageW),
                            reinterpret_cast<void*>(DispatchHook),
                            reinterpret_cast<void**>(&dispatchOriginal))) {
        return FALSE;
    }
    worker = CreateThread(nullptr, 0, WorkerMain, nullptr, 0, &workerId);
    return worker != nullptr;
}

void Wh_ModUninit() {
    if (worker) {
        // The message queue might not exist yet if unloaded during startup.
        while (!PostThreadMessageW(workerId, WM_QUIT, 0, 0) &&
               WaitForSingleObject(worker, 10) == WAIT_TIMEOUT) {
        }
        WaitForSingleObject(worker, INFINITE);
        CloseHandle(worker);
    }
}
