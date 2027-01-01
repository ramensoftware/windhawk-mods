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

With no remembered group and nothing playing, a click tries to resume the
current Windows media session. If Windows exposes no sessions, the mod sends
the Play/Pause command to the taskbar. Apps that only listen for physical
media keys may ignore it.
Browsers can group tabs or omit them. Enable media key support in your player.

The Play/Pause action in [Click on empty taskbar space](https://windhawk.net/mods/taskbar-empty-space-clicks)
sends a media key for Windows to route to one player. This mod remembers
which players accepted Pause so it can resume them together.

Scrolling, taskbar buttons and system tray controls retain their usual actions.
Avoid assigning the same gesture in another mod.

## Español

Pulsa la rueda en un hueco de la barra de tareas de Windows 11 en cualquier
monitor. Se pausan todas las sesiones en reproducción que acepten la orden
de Windows. Otra pulsación reanuda solo las que pausó el mod. Las que ya
estaban en pausa siguen en pausa. Si empieza a sonar otra aplicación antes
del siguiente clic, se pausa el nuevo grupo activo.

Si no hay un grupo anterior ni nada en reproducción, se intenta reanudar
la sesión elegida por Windows. Si Windows no muestra ninguna sesión, el mod
envía la orden de reproducción o pausa a la barra de tareas. Las aplicaciones
que solo responden a teclas multimedia físicas pueden ignorarla.
Los navegadores pueden agrupar u omitir pestañas. Activa la compatibilidad
con teclas multimedia en el reproductor.

La acción de reproducción o pausa de [Click on empty taskbar space](https://windhawk.net/mods/taskbar-empty-space-clicks)
envía una tecla multimedia y Windows elige un reproductor. Este mod recuerda
qué reproductores aceptaron la pausa para reanudarlos juntos.

El giro de la rueda, los botones de la barra y el área de notificación
conservan sus funciones. Evita asignar el mismo gesto en otro mod.
*/
// ==/WindhawkModReadme==

#include <roapi.h>
#include <windhawk_utils.h>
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

HANDLE stopEvent;

// Keep the worker interruptible, including when a player stops responding.
// No completion delegate may outlive this DLL.
auto AwaitMedia(auto const& operation) {
    using winrt::Windows::Foundation::AsyncStatus;
    if (!operation) {
        throw winrt::hresult_error(E_POINTER);
    }
    ULONGLONG start = GetTickCount64();
    while (operation.Status() == AsyncStatus::Started) {
        if (GetTickCount64() - start >= 3000 ||
            WaitForSingleObject(stopEvent, 15) != WAIT_TIMEOUT) {
            operation.Cancel();
            throw winrt::hresult_error(E_ABORT);
        }
    }
    return operation.GetResults();
}

void SendTaskbarCommand(HWND taskbar) {
    PostMessageW(taskbar, WM_APPCOMMAND, reinterpret_cast<WPARAM>(taskbar),
                 MAKELPARAM(0, APPCOMMAND_MEDIA_PLAY_PAUSE));
}

// The template lets tests exercise this exact logic with simulated players.
// Keep the actual session objects. An app id can refer to multiple players.
// Never resume a different tab by matching a title or a process name.
template <typename Player, typename Range>
void ToggleGroup(const Range& sessions, std::vector<Player>& paused,
                 auto&& fallback) {
    bool playing = false;
    std::vector<Player> newlyPaused;
    for (auto const& session : sessions) {
        if (WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) {
            return;
        }
        try {
            if (!session) {
                continue;
            }
            auto info = session.GetPlaybackInfo();
            if (info && info.PlaybackStatus() == Status::Playing) {
                playing = true;
                if (AwaitMedia(session.TryPauseAsync())) {
                    newlyPaused.push_back(session);
                }
            }
        } catch (const winrt::hresult_error&) {
            Wh_Log(L"Session unavailable or pause failed");
        }
    }

    // A non-pausable stream can keep reporting Playing on the second click.
    // Don't lose the saved group or wake up an unrelated player in that case.
    if (!newlyPaused.empty()) {
        paused = std::move(newlyPaused);
    } else if (!paused.empty()) {
        for (auto const& player : paused) {
            if (WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) {
                return;
            }
            try {
                auto info = player.GetPlaybackInfo();
                if (info && info.PlaybackStatus() == Status::Paused) {
                    AwaitMedia(player.TryPlayAsync());
                }
            } catch (const winrt::hresult_error&) {
                Wh_Log(L"Session no longer available");
            }
        }
        paused.clear();
    } else if (!playing && WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT) {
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
                manager = AwaitMedia(Manager::RequestAsync());
            }
            if (manager) {
                auto sessions = manager.GetSessions();
                if (!sessions) {
                    return;
                }
                ToggleGroup(sessions, paused, [&] {
                    if (sessions.Size() == 0) {
                        SendTaskbarCommand(taskbar);
                        return;
                    }
                    if (auto current = manager.GetCurrentSession()) {
                        auto info = current.GetPlaybackInfo();
                        if (info && info.PlaybackStatus() == Status::Paused) {
                            AwaitMedia(current.TryPlayAsync());
                        }
                    }
                });
                return;
            }
        } catch (const winrt::hresult_error&) {
            manager = nullptr;
        }
        // A failed command might already have taken effect. Don't toggle again.
        Wh_Log(L"Media controls unavailable");
    }
};

// Only enqueue middle clicks. UI Automation may call back into Explorer,
// so all hit tests and media operations run off the taskbar thread.
HANDLE worker;
HANDLE clickEvent;
struct Click {
    HWND taskbar;
    POINT point;
};
SRWLOCK clickLock = SRWLOCK_INIT;
Click clicks[8];
size_t firstClick, clickCount;
decltype(&DispatchMessageW) dispatchOriginal;

void QueueClick(Click click) {
    AcquireSRWLockExclusive(&clickLock);
    if (clickCount < ARRAYSIZE(clicks)) {
        clicks[(firstClick + clickCount) % ARRAYSIZE(clicks)] = click;
        ++clickCount;
        SetEvent(clickEvent);
    }
    ReleaseSRWLockExclusive(&clickLock);
}

bool NextClick(Click& click) {
    HANDLE events[]{stopEvent, clickEvent};
    if (WaitForMultipleObjects(ARRAYSIZE(events), events, FALSE, INFINITE) !=
        WAIT_OBJECT_0 + 1) {
        return false;
    }
    AcquireSRWLockExclusive(&clickLock);
    click = clicks[firstClick];
    firstClick = (firstClick + 1) % ARRAYSIZE(clicks);
    if (--clickCount == 0) {
        ResetEvent(clickEvent);
    }
    ReleaseSRWLockExclusive(&clickLock);
    return true;
}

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
            QueueClick({root, msg->pt});
        }
    }
    return dispatchOriginal(msg);
}

void RunWorker() {
    Click click;
    winrt::com_ptr<IUIAutomation> automation;
    Media media;
    while (NextClick(click)) {
        if (!automation &&
            FAILED(CoCreateInstance(CLSID_CUIAutomation, nullptr,
                                    CLSCTX_INPROC_SERVER,
                                    IID_PPV_ARGS(automation.put())))) {
            continue;
        }
        if (automation && IsEmpty(automation.get(), click.taskbar, click.point) &&
            WaitForSingleObject(stopEvent, 0) == WAIT_TIMEOUT) {
            Wh_Log(L"Middle click on empty taskbar");
            media.Toggle(click.taskbar);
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

void StopWorker() {
    if (worker) {
        SetEvent(stopEvent);
        WaitForSingleObject(worker, INFINITE);
        CloseHandle(worker);
        worker = nullptr;
    }
    if (clickEvent) {
        CloseHandle(clickEvent);
        clickEvent = nullptr;
    }
    if (stopEvent) {
        CloseHandle(stopEvent);
        stopEvent = nullptr;
    }
}
}  // namespace

BOOL Wh_ModInit() {
    firstClick = clickCount = 0;
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    clickEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (stopEvent && clickEvent) {
        worker = CreateThread(nullptr, 0, WorkerMain, nullptr, 0, nullptr);
    }
    if (!worker || !WindhawkUtils::SetFunctionHook(DispatchMessageW, DispatchHook,
                                                   &dispatchOriginal)) {
        StopWorker();
        return FALSE;
    }
    return TRUE;
}

void Wh_ModBeforeUninit() {
    SetEvent(stopEvent);
}

void Wh_ModUninit() {
    StopWorker();
}
