// ==WindhawkMod==
// @id              start-button-hover-reveal
// @name            Start Button Hover Reveal
// @description     Hides the Start button and shows it only while the mouse is over the taskbar, without hiding the taskbar or the app icons (Windows 11)
// @version         1.0
// @author          Junior Cardenas Moreno
// @github          https://github.com/juniorcmoreno-eng
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Start Button Hover Reveal

Hides the Windows 11 Start button and shows it only while the mouse is over
the taskbar. The taskbar itself and the app icons stay as they are.

- **Fade out** mode keeps the button's space, so the app icons don't move.
- **Collapse** mode removes the space, so centered icons shift when the
  button appears. Since the icon under the mouse can move right before a
  click, fade out mode is recommended.

The button stays visible while the Start menu is open. The Windows key still
opens Start as usual.

## How it differs from similar mods

- **Taskbar tray auto-hide (show on hover)** fades the tray area, and reveals
  it only while the mouse is over the tray itself. This mod fades the Start
  button, and reveals it while the mouse is anywhere over the taskbar.
- **Hide Start Button** and the **Windows 11 Taskbar Styler** can hide the Start
  button permanently, but neither can bring it back on hover.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hideMode: opacity
  $name: Hide mode
  $description: Fade out keeps the button's space; collapse removes it
  $options:
  - opacity: Fade out (icons don't move)
  - collapse: Collapse (icons shift)
- hiddenOpacity: 0
  $name: Opacity when hidden (%)
  $description: Only used in fade out mode. 0 = invisible
- fadeDuration: 150
  $name: Fade duration (ms)
  $description: Only used in fade out mode
- hideDelay: 400
  $name: Hide delay (ms)
  $description: How long the button stays visible after the mouse leaves the taskbar
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <atomic>
#include <memory>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

using namespace winrt::Windows::UI::Xaml;

enum class HideMode { Opacity, Collapse };

struct {
    HideMode hideMode;
    float hiddenOpacity;
    int fadeDuration;
    int hideDelay;
} g_settings;

std::atomic<bool> g_taskbarViewDllLoaded;
std::atomic<bool> g_unloading;

struct FrameState {
    winrt::weak_ref<FrameworkElement> frame;
    winrt::weak_ref<UIElement> hoverRoot;
    winrt::weak_ref<FrameworkElement> startButton;
    winrt::Windows::Foundation::IInspectable enteredHandler{nullptr};
    HideMode appliedMode = HideMode::Opacity;
    HWND taskbarWnd = nullptr;
    bool hovered = false;
    DWORD leaveTick = 0;
};

// Everything below is only touched from the taskbar UI thread.
std::vector<std::unique_ptr<FrameState>> g_frames;
UINT_PTR g_pollTimer = 0;

////////////////////////////////////////////////////////////////////////////////
// Helpers

void LoadSettings() {
    WindhawkUtils::StringSetting mode(Wh_GetStringSetting(L"hideMode"));
    g_settings.hideMode =
        wcscmp(mode, L"collapse") == 0 ? HideMode::Collapse : HideMode::Opacity;

    int opacity = Wh_GetIntSetting(L"hiddenOpacity");
    if (opacity < 0) opacity = 0;
    if (opacity > 100) opacity = 100;
    g_settings.hiddenOpacity = opacity / 100.0f;

    g_settings.fadeDuration = Wh_GetIntSetting(L"fadeDuration");
    if (g_settings.fadeDuration < 0) g_settings.fadeDuration = 0;

    g_settings.hideDelay = Wh_GetIntSetting(L"hideDelay");
    if (g_settings.hideDelay < 0) g_settings.hideDelay = 0;
}

bool IsTaskbarWindow(HWND hWnd) {
    WCHAR cls[64];
    if (!GetClassName(hWnd, cls, ARRAYSIZE(cls))) {
        return false;
    }
    return _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0;
}

// Returns the taskbar window under the cursor (also counts popups/tooltips
// owned by the taskbar), or nullptr.
HWND GetTaskbarUnderCursor() {
    POINT pt;
    if (!GetCursorPos(&pt)) {
        return nullptr;
    }
    HWND hWnd = WindowFromPoint(pt);
    if (!hWnd) {
        return nullptr;
    }
    HWND root = GetAncestor(hWnd, GA_ROOT);
    if (root && IsTaskbarWindow(root)) {
        return root;
    }
    HWND rootOwner = GetAncestor(hWnd, GA_ROOTOWNER);
    if (rootOwner && IsTaskbarWindow(rootOwner)) {
        return rootOwner;
    }
    return nullptr;
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid = 0;
            WCHAR cls[32];
            if (GetWindowThreadProcessId(hWnd, &pid) &&
                pid == GetCurrentProcessId() &&
                GetClassName(hWnd, cls, ARRAYSIZE(cls)) &&
                _wcsicmp(cls, L"Shell_TrayWnd") == 0) {
                *(HWND*)lParam = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        (LPARAM)&result);
    return result;
}

using RunFromWindowThreadProc_t = void (*)(void* parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        void* procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// XAML

FrameworkElement FindChildByClassName(FrameworkElement const& element,
                                      PCWSTR className) {
    int count = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (child && winrt::get_class_name(child) == className) {
            return child;
        }
    }
    return nullptr;
}

// On newer builds, the XAML root content is the taskbar frame itself. On older
// builds, it's a child of the content.
FrameworkElement GetTaskbarFrame(XamlRoot const& xamlRoot) {
    auto content = xamlRoot.Content().try_as<FrameworkElement>();
    if (!content) {
        return nullptr;
    }

    if (winrt::get_class_name(content) == L"Taskbar.TaskbarFrame") {
        return content;
    }

    return FindChildByClassName(content, L"Taskbar.TaskbarFrame");
}

bool IsStartButton(FrameworkElement const& element) {
    return element.Name() == L"LaunchListButton" &&
           Automation::AutomationProperties::GetAutomationId(element) ==
               L"StartButton";
}

FrameworkElement FindChildByName(FrameworkElement const& element,
                                 PCWSTR name) {
    int count = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (child && child.Name() == name) {
            return child;
        }
    }
    return nullptr;
}

FrameworkElement FindStartButtonDeep(DependencyObject const& element,
                                     int depth = 0);

// The Start button is normally a direct child of RootGrid ->
// TaskbarFrameRepeater. If the layout is different, fall back to a deep search.
FrameworkElement FindStartButton(FrameworkElement const& frame) {
    FrameworkElement repeater = FindChildByName(frame, L"RootGrid");
    if (repeater) {
        repeater = FindChildByName(repeater, L"TaskbarFrameRepeater");
    }

    if (repeater) {
        int count = Media::VisualTreeHelper::GetChildrenCount(repeater);
        for (int i = 0; i < count; i++) {
            auto child = Media::VisualTreeHelper::GetChild(repeater, i)
                             .try_as<FrameworkElement>();
            if (child && IsStartButton(child)) {
                return child;
            }
        }
    }

    return FindStartButtonDeep(frame);
}

FrameworkElement FindStartButtonDeep(DependencyObject const& element,
                                     int depth) {
    if (!element || depth > 12) {
        return nullptr;
    }
    int count = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i);
        auto fe = child.try_as<FrameworkElement>();
        if (fe && IsStartButton(fe)) {
            return fe;
        }
        if (auto found = FindStartButtonDeep(child, depth + 1)) {
            return found;
        }
    }
    return nullptr;
}

// Topmost element of the taskbar's XAML tree, so hovering any part of the
// taskbar (including the tray/clock area) counts.
UIElement GetTopmostAncestor(DependencyObject const& element) {
    DependencyObject current = element;
    while (true) {
        auto parent = Media::VisualTreeHelper::GetParent(current);
        if (!parent) {
            break;
        }
        current = parent;
    }
    return current.try_as<UIElement>();
}

void ApplyShown(FrameworkElement const& button, bool shown, bool animate) {
    if (g_settings.hideMode == HideMode::Collapse) {
        auto v = shown ? Visibility::Visible : Visibility::Collapsed;
        if (button.Visibility() != v) {
            button.Visibility(v);
        }
        return;
    }

    auto visual = Hosting::ElementCompositionPreview::GetElementVisual(button);
    float target = shown ? 1.0f : g_settings.hiddenOpacity;

    if (animate && g_settings.fadeDuration > 0) {
        auto compositor = visual.Compositor();
        auto anim = compositor.CreateScalarKeyFrameAnimation();
        anim.Target(L"Opacity");
        anim.InsertExpressionKeyFrame(1.0f, L"this.FinalValue");
        anim.Duration(std::chrono::milliseconds(g_settings.fadeDuration));
        auto collection = compositor.CreateImplicitAnimationCollection();
        collection.Insert(L"Opacity", anim);
        visual.ImplicitAnimations(collection);
    } else {
        visual.ImplicitAnimations(nullptr);
    }

    visual.Opacity(target);
}

void RestoreButton(FrameworkElement const& button, HideMode appliedMode) {
    if (appliedMode == HideMode::Collapse) {
        button.Visibility(Visibility::Visible);
    } else {
        auto visual =
            Hosting::ElementCompositionPreview::GetElementVisual(button);
        visual.ImplicitAnimations(nullptr);
        visual.Opacity(1.0f);
    }
}

// The Start button is a toggle button that's checked while the Start menu is
// open. If it isn't a toggle button on some build, this just returns false.
bool IsStartMenuOpen(FrameworkElement const& button) {
    auto toggle = button.try_as<Controls::Primitives::ToggleButton>();
    if (!toggle) {
        return false;
    }
    auto checked = toggle.IsChecked();
    return checked && checked.Value();
}

void StopPollTimer() {
    if (g_pollTimer) {
        KillTimer(nullptr, g_pollTimer);
        g_pollTimer = 0;
    }
}

void CALLBACK PollTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    try {
        HWND under = GetTaskbarUnderCursor();
        DWORD now = GetTickCount();
        bool keepPolling = false;

        for (auto& s : g_frames) {
            if (!s->hovered) {
                continue;
            }

            auto button = s->startButton.get();

            if ((under && under == s->taskbarWnd) ||
                (button && IsStartMenuOpen(button))) {
                s->leaveTick = 0;
                keepPolling = true;
                continue;
            }

            if (!s->leaveTick) {
                s->leaveTick = now ? now : 1;
            }

            if (now - s->leaveTick >= (DWORD)g_settings.hideDelay) {
                s->hovered = false;
                s->leaveTick = 0;
                if (button) {
                    ApplyShown(button, false, true);
                }
            } else {
                keepPolling = true;
            }
        }

        if (!keepPolling) {
            StopPollTimer();
        }
    } catch (...) {
        StopPollTimer();
    }
}

void StartPollTimer() {
    if (!g_pollTimer) {
        g_pollTimer = SetTimer(nullptr, 0, g_settings.hideDelay > 200 ? 100 : 20,
                               PollTimerProc);
    }
}

void OnPointerEntered(FrameState* state) {
    if (g_unloading) {
        return;
    }

    if (HWND under = GetTaskbarUnderCursor()) {
        state->taskbarWnd = under;
    }

    state->leaveTick = 0;
    if (!state->hovered) {
        state->hovered = true;
        if (auto button = state->startButton.get()) {
            ApplyShown(button, true, true);
        }
    }

    StartPollTimer();
}

void HandleFrame(FrameworkElement const& frame, HWND hTaskbarWnd = nullptr) {
    // Drop taskbars that no longer exist (e.g. a monitor was disconnected).
    // The handler captures a pointer to the state, so it's removed before the
    // state is freed.
    for (auto it = g_frames.begin(); it != g_frames.end();) {
        if (!(*it)->frame.get()) {
            try {
                if (auto root = (*it)->hoverRoot.get()) {
                    root.RemoveHandler(UIElement::PointerEnteredEvent(),
                                       (*it)->enteredHandler);
                }
            } catch (...) {
            }
            it = g_frames.erase(it);
        } else {
            ++it;
        }
    }

    FrameState* state = nullptr;
    for (auto& s : g_frames) {
        if (auto f = s->frame.get(); f && f == frame) {
            state = s.get();
            break;
        }
    }

    if (state && hTaskbarWnd && !state->taskbarWnd) {
        state->taskbarWnd = hTaskbarWnd;
    }

    if (!state) {
        // Not in the visual tree yet, try again on the next layout pass.
        if (!Media::VisualTreeHelper::GetParent(frame)) {
            return;
        }

        auto hoverRoot = GetTopmostAncestor(frame);
        if (!hoverRoot) {
            return;
        }

        auto newState = std::make_unique<FrameState>();
        FrameState* raw = newState.get();
        newState->frame = frame;
        newState->hoverRoot = hoverRoot;
        if (hTaskbarWnd) {
            newState->taskbarWnd = hTaskbarWnd;
            newState->hovered = GetTaskbarUnderCursor() == hTaskbarWnd;
        }
        newState->enteredHandler = winrt::box_value(Input::PointerEventHandler(
            [raw](winrt::Windows::Foundation::IInspectable const&,
                  Input::PointerRoutedEventArgs const&) {
                try {
                    OnPointerEntered(raw);
                } catch (...) {
                }
            }));

        hoverRoot.AddHandler(UIElement::PointerEnteredEvent(),
                             newState->enteredHandler, true);

        state = raw;
        g_frames.push_back(std::move(newState));
    }

    auto button = FindStartButton(frame);
    if (!button) {
        return;
    }

    if (auto cached = state->startButton.get(); cached && cached == button) {
        return;
    }

    state->startButton = button;
    state->appliedMode = g_settings.hideMode;
    ApplyShown(button, state->hovered, false);

    if (state->hovered) {
        StartPollTimer();
    }
}

void CleanupAll() {
    StopPollTimer();
    for (auto& s : g_frames) {
        try {
            if (auto root = s->hoverRoot.get()) {
                root.RemoveHandler(UIElement::PointerEnteredEvent(),
                                   s->enteredHandler);
            }
            if (auto button = s->startButton.get()) {
                RestoreButton(button, s->appliedMode);
            }
        } catch (...) {
        }
    }
    g_frames.clear();
}

////////////////////////////////////////////////////////////////////////////////
// Getting the taskbar XAML directly (so the mod applies as soon as it loads,
// without waiting for the taskbar to lay out)

bool g_taskbarDllReady = false;

void* CTaskBand_ITaskListWndSite_vftable;
void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis,
                                                           void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;

#if defined(_M_X64)
    {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
        if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#elif defined(_M_ARM64)
    {
        // 7f2303d5 pacibsp
        // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
        // fd030091 mov     fp, sp
        // 080c41f8 ldr     x8, [x0, #0x10]!
        const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
        if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#else
#error "Unsupported architecture"
#endif

    auto* taskbarElementIUnknown =
        *(IUnknown**)((BYTE*)taskbarHostSharedPtr[0] +
                      taskbarElementIUnknownOffset);

    FrameworkElement taskbarElement = nullptr;
    taskbarElementIUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(taskbarElement));

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);

    return result;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSwWnd = (HWND)GetProp(hTaskbarWnd, L"TaskbandHWND");
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                      taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd) {
    HWND hTaskSwWnd =
        (HWND)FindWindowEx(hSecondaryTaskbarWnd, nullptr, L"WorkerW", nullptr);
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CSecondaryTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CSecondaryTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                               taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
    };

    if (!WindhawkUtils::HookSymbols(module, taskbarDllHooks,
                                    ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

// Must run on the taskbar thread. Finds each taskbar's XAML and hides the
// Start button right away.
void ApplyToAllTaskbars() {
    if (g_unloading || !g_taskbarDllReady) {
        return;
    }

    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM) -> BOOL {
            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }

            XamlRoot xamlRoot = nullptr;
            if (_wcsicmp(szClassName, L"Shell_TrayWnd") == 0) {
                xamlRoot = GetTaskbarXamlRoot(hWnd);
            } else if (_wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") == 0) {
                xamlRoot = GetSecondaryTaskbarXamlRoot(hWnd);
            } else {
                return TRUE;
            }

            if (!xamlRoot) {
                Wh_Log(L"Getting XamlRoot failed");
                return TRUE;
            }

            try {
                if (auto frame = GetTaskbarFrame(xamlRoot)) {
                    HandleFrame(frame, hWnd);
                }
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Error %08X", hr);
            }

            return TRUE;
        },
        0);
}

////////////////////////////////////////////////////////////////////////////////
// Hooks

using TaskbarFrame_MeasureOverride_t =
    int(WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size size,
                 winrt::Windows::Foundation::Size* resultSize);
TaskbarFrame_MeasureOverride_t TaskbarFrame_MeasureOverride_Original;
int WINAPI TaskbarFrame_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    int ret = TaskbarFrame_MeasureOverride_Original(pThis, size, resultSize);

    if (!g_unloading) {
        try {
            FrameworkElement frame = nullptr;
            ((IUnknown*)pThis)
                ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                 winrt::put_abi(frame));
            if (frame) {
                HandleFrame(frame);
            }
        } catch (...) {
        }
    }

    return ret;
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }
    return module;
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &TaskbarFrame_MeasureOverride_Original,
            TaskbarFrame_MeasureOverride_Hook,
        },
    };

    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module && !g_taskbarViewDllLoaded &&
        GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        Wh_Log(L"Taskbar view module loaded");
        if (HookTaskbarViewDllSymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }
    return module;
}

////////////////////////////////////////////////////////////////////////////////
// Mod lifecycle

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    if (HMODULE module = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoaded = true;
        if (!HookTaskbarViewDllSymbols(module)) {
            Wh_Log(L"Failed to hook taskbar symbols");
            return FALSE;
        }
    } else {
        HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
        auto pLoadLibraryExW =
            (LoadLibraryExW_t)GetProcAddress(kernelBase, "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pLoadLibraryExW, LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    // Used to apply the mod right away. If it fails, the mod still works, but
    // only after the taskbar's next layout pass.
    g_taskbarDllReady = HookTaskbarDllSymbols();

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        RunFromWindowThread(
            hTaskbarWnd, [](void*) { ApplyToAllTaskbars(); }, nullptr);
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");

    g_unloading = true;

    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        RunFromWindowThread(
            hTaskbarWnd, [](void*) { CleanupAll(); }, nullptr);
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) {
        RunFromWindowThread(
            hTaskbarWnd,
            [](void*) {
                LoadSettings();

                // Kept as a fallback in case the taskbar.dll symbols failed.
                std::vector<FrameworkElement> frames;
                for (auto& s : g_frames) {
                    if (auto f = s->frame.get()) {
                        frames.push_back(f);
                    }
                }

                CleanupAll();

                if (g_taskbarDllReady) {
                    ApplyToAllTaskbars();
                } else {
                    for (auto& f : frames) {
                        try {
                            HandleFrame(f);
                        } catch (...) {
                        }
                    }
                }
            },
            nullptr);
    } else {
        LoadSettings();
    }
}
