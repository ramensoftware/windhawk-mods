// ==WindhawkMod==
// @id              wifi-ethernet
// @name            Show Ethernet icon for Wi-Fi
// @description     Replaces the Wi-Fi signal bars with the Ethernet icon on the primary Windows 11 taskbar.
// @version         1.4
// @author          whoiserick
// @github          https://github.com/whoiserick
// @twitter         https://x.com/6hrn2_4fjc9cvmw
// @license         GPL-3.0-only
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lversion
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
// Adapted from taskbar-tray-system-icon-tweaks 1.3.2 by m417z (GPL-3.0).
// https://github.com/m417z/my-windhawk-mods
// Changes by whoiserick (2026-12-20) replace the original tray styling
// with a reversible overlay for connected Wi-Fi states.

// ==WindhawkModReadme==
/*
# Show Ethernet icon for Wi-Fi

Prefer the wired network icon? This mod shows the Windows Ethernet monitor
and cable in place of the Wi-Fi waves on the primary Windows 11 taskbar.

All signal strengths use the same icon. To check signal strength, open
Quick Settings. Airplane mode and offline icons keep their usual appearance.
The mod leaves your connection, network settings and system files unchanged.

Tested on Windows 11 26H2 (x64), build 26300.10253. The mod uses Explorer's
internal taskbar layout, which can change with Windows updates.

Taskbar access is adapted from [Taskbar tray system icon tweaks](https://windhawk.net/mods/taskbar-tray-system-icon-tweaks)
by m417z, under GPL-3.0-only.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <functional>
#include <string>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

using namespace winrt::Windows::UI::Xaml;
HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    return hTaskbarWnd;
}
FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);

    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            Wh_Log(L"Failed to get child %d of %d", i + 1, childrenCount);
            continue;
        }

        if (enumCallback(child)) {
            return child;
        }
    }

    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement child) {
        return child.Name() == name;
    });
}

FrameworkElement FindChildByClassName(FrameworkElement element,
                                      PCWSTR className) {
    return EnumChildElements(element, [className](FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}

FrameworkElement FindSystemTrayFrame(FrameworkElement xamlRootContent) {
    if (winrt::get_class_name(xamlRootContent) != L"Taskbar.TaskbarFrame") {
        return FindChildByClassName(xamlRootContent,
                                    L"SystemTray.SystemTrayFrame");
    }

    FrameworkElement child = xamlRootContent;
    if (!(child = FindChildByName(child, L"RootGrid")) ||
        !(child = FindChildByName(child, L"TaskbarFrameRepeater"))) {
        return nullptr;
    }

    FrameworkElement systemTrayFrame = nullptr;
    EnumChildElements(child, [&systemTrayFrame](FrameworkElement item) {
        if (winrt::get_class_name(item) != L"Taskbar.TaskbarExtensionElement") {
            return false;
        }

        auto extensionElement = item.try_as<Controls::ContentControl>();
        auto content =
            extensionElement
                ? extensionElement.Content().try_as<FrameworkElement>()
                : nullptr;
        if (!content ||
            winrt::get_class_name(content) != L"SystemTray.SystemTrayFrame") {
            return false;
        }

        systemTrayFrame = content;
        return true;
    });

    return systemTrayFrame;
}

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
            std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]); return nullptr;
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
            std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]); return nullptr;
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
    if (!taskBand) return nullptr;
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

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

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

    return HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}

using namespace winrt::Windows::Foundation;
using TB = Controls::TextBlock;
DispatcherTimer timer{nullptr};
winrt::weak_ref<TB> original;
winrt::weak_ref<Controls::Grid> grid;
TB monitor{nullptr};
winrt::weak_ref<FrameworkElement> iconLayer;
double opacity = 1;
int64_t token = 0;
bool watching = false;

// Match only the Wi-Fi signal glyphs used by the taskbar.
bool wifi(winrt::hstring const& s) {
    if (s.size()!=1) return false;
    auto c=s[0];
    return (c>=0xF8C3 && c<=0xF8C6) || (c>=0xEC3C && c<=0xEC3F)
        || (c>=0xE872 && c<=0xE875);
}

void clearIcon() {
    if (auto t=original.get()) {
        if(watching) t.UnregisterPropertyChangedCallback(TB::TextProperty(),token);
        if(auto layer=iconLayer.get()) layer.Opacity(opacity);
        iconLayer={};
    }
    watching=false;
    if(auto g=grid.get(); g && monitor) {
        uint32_t i;
        if(g.Children().IndexOf(monitor,i)) g.Children().RemoveAt(i);
    }
    monitor=nullptr;
    original={};
    grid={};
}

void update() {
    auto t=original.get();
    if(!t || !monitor) return;
    bool on=wifi(t.Text());
    monitor.Foreground(t.Foreground());
    monitor.Visibility(on?Visibility::Visible:Visibility::Collapsed);
    if(auto layer=iconLayer.get()) layer.Opacity(on?0:opacity);
}


bool scan(FrameworkElement e,int depth) {
    if(!e || depth>28) return false;
    if(auto t=e.try_as<TB>(); t && t.Name()==L"InnerTextBlock" && wifi(t.Text())) {
        auto p=Media::VisualTreeHelper::GetParent(t);
        for(int i=0;p && i<12;i++,p=Media::VisualTreeHelper::GetParent(p)) {
            if(winrt::get_class_name(p)!=L"SystemTray.TextIconContent") continue;
            auto layer=p.as<FrameworkElement>();
            auto g=Media::VisualTreeHelper::GetParent(p).try_as<Controls::Grid>();
            if(!g) continue;
            TB m;
            m.Text(L"\uE839");
            m.FontFamily(Media::FontFamily(L"Segoe Fluent Icons, Segoe MDL2 Assets"));
            m.FontSize(t.FontSize());
            m.HorizontalAlignment(HorizontalAlignment::Center);
            m.VerticalAlignment(VerticalAlignment::Center);
            m.IsHitTestVisible(false);
            Automation::AutomationProperties::SetAccessibilityView(m,Automation::Peers::AccessibilityView::Raw);
            // The signal indicator has multiple layers. Hide the entire
            // original visual but keep its bindings and hit target intact.
            opacity=layer.Opacity();
            iconLayer=winrt::make_weak(layer);
            Controls::Grid::SetColumn(m,Controls::Grid::GetColumn(layer));
            Controls::Grid::SetRow(m,Controls::Grid::GetRow(layer));
            original=winrt::make_weak(t);
            grid=winrt::make_weak(g);
            monitor=m;
            g.Children().Append(m);
            token=t.RegisterPropertyChangedCallback(TB::TextProperty(),[](auto&&,auto&&) noexcept {
                try {update();} catch(...) {}
            });
            watching=true;
            update();
            return true;
        }
    }
    return !!EnumChildElements(e,[depth](FrameworkElement child){return scan(child,depth+1);});
}

void refresh() noexcept {
    try {
        if(auto t=original.get(); t && t.IsLoaded() && monitor && monitor.IsLoaded()) {
            if(wifi(t.Text())) {
                auto layer=iconLayer.get();
                if(layer && (layer.Opacity()!=0 || monitor.Foreground()!=t.Foreground())) update();
                return;
            }
        }
        clearIcon();
        auto h=FindCurrentProcessTaskbarWnd();
        if(!h) return;
        auto root=GetTaskbarXamlRoot(h);
        if(!root || !root.Content()) return;
        auto f=FindSystemTrayFrame(root.Content().as<FrameworkElement>());
        if(!f) return;
        auto g=FindChildByName(f,L"SystemTrayFrameGrid");
        if (g) scan(FindChildByName(g, L"ControlCenterButton"), 0);
    } catch(...) {Wh_Log(L"Taskbar unavailable");}
}

BOOL Wh_ModInit() {return HookTaskbarDllSymbols();}
void startIcon() {
    if(auto h=FindCurrentProcessTaskbarWnd()) RunFromWindowThread(h,[](void*) noexcept {
        try {
            timer=DispatcherTimer();
            timer.Interval(std::chrono::seconds(3));
            timer.Tick([](auto&&,auto&&) noexcept {refresh();});
            timer.Start();
            refresh();
        } catch(...) {Wh_Log(L"Could not start");}
    },nullptr);
}

HANDLE cancelWait=nullptr, startup=nullptr;
void Wh_ModAfterInit() {
    if(FindCurrentProcessTaskbarWnd()) { startIcon(); return; }
    cancelWait=CreateEvent(nullptr,TRUE,FALSE,nullptr);
    if(cancelWait) startup=CreateThread(nullptr,0,[](void*) -> DWORD {
        for(int i=0; i<240 && WaitForSingleObject(cancelWait,250)==WAIT_TIMEOUT; i++) {
            if(FindCurrentProcessTaskbarWnd()) { startIcon(); break; }
        }
        return 0;
    },nullptr,0,nullptr);
}
void Wh_ModBeforeUninit() {
    if(cancelWait) SetEvent(cancelWait);
    if(startup) {WaitForSingleObject(startup,INFINITE);CloseHandle(startup);}
    if(cancelWait) CloseHandle(cancelWait);
    if(auto h=FindCurrentProcessTaskbarWnd()) RunFromWindowThread(h,[](void*) noexcept {
        try {
            if(timer) timer.Stop();
            timer=nullptr;
            clearIcon();
        } catch(...) {}
    },nullptr);
}
