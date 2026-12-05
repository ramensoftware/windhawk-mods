// ==WindhawkMod==
// @id              taskbar-bluetooth-audio-xaml
// @name            Taskbar Bluetooth Audio
// @description     Connect and disconnect paired Bluetooth audio devices from the Windows 11 taskbar. Limitation: its menu cannot open while the Taskbar Fluent Media Player (TFMP) flyout is open.
// @version         1.0.0
// @author          kraventD
// @github          https://github.com/kraventD
// @license         MIT
// @include         windhawk.exe
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -luuid -luser32 -lwindowsapp -lshell32 -ladvapi32 -lcfgmgr32 -lsetupapi -lbthprops
// ==/WindhawkMod==

// Native XAML taskbar integration and Bluetooth UI. The Bluetooth backend is
// amalgamated from src/ below; its algorithms and Named Pipe protocol are kept.
// Integration and Composition effect fragments are adapted from Taskbar Fluent Media Player 1.7.0
// (Copyright (c) 2026 Salyts, MIT); see THIRD_PARTY_NOTICES.md.

// ==WindhawkModReadme==
/*
# Taskbar Bluetooth Audio

Adds a compact native XAML widget to the Windows 11 taskbar for connecting and disconnecting paired Bluetooth audio devices.

## Features
- View paired Bluetooth audio devices and their connection status.
- Connect or disconnect a device from the taskbar menu.
- Cancel a Bluetooth operation while it is running, when supported.
- Keep the widget immediately to the left of the Show hidden icons button.

## Limitation
The Bluetooth menu cannot open while the Taskbar Fluent Media Player (TFMP) flyout is open. Close the TFMP flyout before opening the Bluetooth menu.
*/
// ==/WindhawkModReadme==

/*
Third-party code notice: adapted taskbar XAML integration fragments and
backend snippets identified in THIRD_PARTY_NOTICES.md.

MIT License
Copyright (c) 2026 Chris Poulter
Copyright (c) 2026 Jeremy Leff
Copyright (c) 2026 Salyts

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

/*
BSD 2-Clause License

Copyright (c) 2023, Jing Xia

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#define BT_AUDIO_FORCE_LEGACY_TOOL_MOD_ADAPTER
#include <windows.h>
#undef GetCurrentTime
#include <unknwn.h>
#include <sddl.h>
#include <process.h>
#include <windhawk_utils.h>

#if !defined(BT_AUDIO_FORCE_LEGACY_TOOL_MOD_ADAPTER) && \
    __has_include(<windhawk_tool_mod.h>)
#define WH_TOOL_MOD_HYBRID
#include <windhawk_tool_mod.h>
#define BT_AUDIO_NATIVE_TOOL_MOD_HEADER 1
#else
// Windhawk 1.7.3 has no windhawk_tool_mod.h. The documented legacy adapter
// below provides the dedicated host role for that release.
#define BT_AUDIO_LEGACY_TOOL_MOD_ADAPTER 1
#include <shellapi.h>
BOOL WhTool_ModInit();
void WhTool_ModUninit();
#endif

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.Graphics.Effects.h>

// BEGIN BACKEND AMALGAMATION DECLARATIONS


// Source: src/ks_control.h

// MinGW's ks.h and devicetopology.h each declare IKsControl with a different
// return type for KsProperty (NTSTATUS vs HRESULT).  Include ks.h while the
// IUnknown header guards are hidden so that ks.h skips its own declaration,
// then use the COM-compatible definition from devicetopology.h.
#include <windows.h>
#include <unknwn.h>

#ifdef _UNKNOWN_H_
#define BT_AUDIO_TEST_RESTORE_UNKNOWN_H
#endif
#ifdef __IUnknown_INTERFACE_DEFINED__
#define BT_AUDIO_TEST_RESTORE_IUNKNOWN_INTERFACE_DEFINED
#endif
#undef _UNKNOWN_H_
#undef __IUnknown_INTERFACE_DEFINED__
#include <ks.h>
#ifdef BT_AUDIO_TEST_RESTORE_UNKNOWN_H
#define _UNKNOWN_H_
#undef BT_AUDIO_TEST_RESTORE_UNKNOWN_H
#endif
#ifdef BT_AUDIO_TEST_RESTORE_IUNKNOWN_INTERFACE_DEFINED
#define __IUnknown_INTERFACE_DEFINED__
#undef BT_AUDIO_TEST_RESTORE_IUNKNOWN_INTERFACE_DEFINED
#endif
#include <devicetopology.h>

// IID_IKsControl, independent of the include-order quirk above.
static const GUID kIidIKsControlLocal = {
    0x28f54685, 0x06fd, 0x11d2, {0xb2, 0x7a, 0x00, 0xa0, 0xc9, 0x22, 0x31, 0x96}};


// Source: src/device_model.h

#include <mmdeviceapi.h>

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include <wrl/client.h>

namespace btat {

enum class ConnectionSource {
    None,
    BluetoothApi,
    AudioEndpoint,
    Both,
};

struct BatteryReading {
    std::uint8_t percent = 0;
    std::wstring source;       // e.g. L"DEVPKEY_Bluetooth_BatteryLevel (HFP devnode)"
    std::wstring instanceId;   // devnode that published the value
    std::wstring updatedUtc;   // optional, formatted FILETIME from pid 7
};

struct AudioEndpointRecord {
    std::wstring id;             // Core Audio endpoint id, persistent while driver config is stable
    std::wstring friendlyName;
    EDataFlow flow = eRender;
    DWORD state = 0;             // DEVICE_STATE_*
    GUID containerId = GUID_NULL;
    bool hasContainerId = false;
    bool bluetoothFilterFound = false;
};

struct AudioFilterRecord {
    std::wstring deviceId;       // \\?\bthenum... or \\?\bthhfenum...
    Microsoft::WRL::ComPtr<IKsControl> ks;
    bool btAudioSupported = false;
};

struct BluetoothDeviceRecord {
    // Canonical, persistent identifier: 12 uppercase hex digits (BR/EDR MAC).
    std::wstring id;
    std::wstring name;
    std::wstring mac;
    GUID containerId = GUID_NULL;
    bool hasContainerId = false;

    bool paired = false;
    bool connected = false;
    ConnectionSource connectionSource = ConnectionSource::None;
    bool audioCapable = false;

    std::vector<AudioEndpointRecord> endpoints;
    std::vector<AudioFilterRecord> filters;

    std::optional<BatteryReading> battery;
};

std::wstring ConnectionSourceToString(ConnectionSource source);

}  // namespace btat


// Source: src/common.h

#include <windows.h>

#include <string>
#include <vector>

namespace btat {

// MinGW does not ship the Core Audio GUID definitions in libuuid.a, so the
// few GUIDs this tool needs are declared locally with stable documented values.
static const GUID kLocalClsidMmDeviceEnumerator = {
    0xbcde0395, 0xe52f, 0x467c, 0x8e, 0x3d, 0xc4, 0x57, 0x92, 0x91, 0x69, 0x2e};
static const GUID kLocalIidMmDeviceEnumerator = {
    0xa95664d2, 0x9614, 0x4f35, 0xa7, 0x46, 0xde, 0x8d, 0xb6, 0x36, 0x17, 0xe6};
static const GUID kLocalIidDeviceTopology = {
    0x2a07407e, 0x6497, 0x4a18, 0x97, 0x87, 0x32, 0xf7, 0x9b, 0xd0, 0xd9, 0x8f};

std::wstring Utf8ToWide(const std::string& value);
std::string WideToUtf8(const std::wstring& value);

std::wstring ToUpperInvariant(std::wstring value);
bool EqualsIgnoreCase(const std::wstring& lhs, const std::wstring& rhs);
bool ContainsIgnoreCase(const std::wstring& haystack, const std::wstring& needle);

// Accepts "88E9FE93AB12", "88:E9:FE:93:AB:12", "88-E9-FE-93-AB-12" and
// "88 e9 fe 93 ab 12". Returns 12 uppercase hex digits, or an empty string.
std::wstring NormalizeMac(std::wstring value);

std::wstring GuidToString(const GUID& guid);
std::wstring FormatHr(HRESULT hr);
std::wstring FormatWin32(DWORD error);

std::wstring Trim(const std::wstring& value);

}  // namespace btat


// Source: src/core_audio.h

#include <windows.h>
#include <mmdeviceapi.h>

#include <string>
#include <vector>

namespace btat {

// Enumerates render and capture endpoints with DEVICE_STATEMASK_ALL, including
// paired-but-unplugged Bluetooth endpoints.
HRESULT EnumerateAudioEndpoints(std::vector<AudioEndpointRecord>& out);

// Walks IDeviceTopology from each endpoint to the connected kernel streaming
// filter (BTHENUM / BTHHFENUM) and opens IKsControl on it.
void PopulateFilters(IMMDeviceEnumerator* enumerator,
                     const AudioEndpointRecord& endpoint,
                     std::vector<AudioFilterRecord>& out);

// KSPROPSETID_BtAudio / KSPROPERTY_ONESHOT_RECONNECT (id 0) and
// KSPROPERTY_ONESHOT_DISCONNECT (id 1) are driver-level operations: they do not
// pair/unpair and do not touch the Bluetooth adapter.
HRESULT SendBtAudioOneShot(IKsControl* ks, ULONG propertyId);

ULONG OneShotReconnectId();
ULONG OneShotDisconnectId();

// BASICSUPPORT probe. Non-Bluetooth audio drivers normally return ERROR_NOT_FOUND.
bool SupportsBtAudioPropertySet(IKsControl* ks);

HRESULT GetDefaultRenderEndpointId(std::wstring& out);

// Uses undocumented IPolicyConfig::SetDefaultEndpoint for Console, Multimedia
// and Communications roles, then reads back the effective default.
HRESULT SetDefaultRenderEndpoint(const std::wstring& endpointId);

const wchar_t* DeviceStateToString(DWORD state);

}  // namespace btat


// Source: src/bluetooth_devices.h

#include <string>
#include <vector>

namespace btat {

struct DeviceInventory {
    std::vector<BluetoothDeviceRecord> devices;
    std::vector<std::wstring> warnings;
};

// Builds a deduplicated inventory:
//  * paired BR/EDR devices from BluetoothFindFirstDevice (no inquiry, no pairing changes)
//  * Core Audio endpoints (render + capture, including unplugged)
//  * PnP/KS filter nodes, joined by device container GUID and BR/EDR MAC
// Battery is attached only from real device properties; no estimation is made.
HRESULT BuildDeviceInventory(DeviceInventory& out);

// Accepts MAC (with or without separators), container GUID, Core Audio endpoint
// id, or a case-insensitive substring of the friendly name.
const BluetoothDeviceRecord* FindDevice(const DeviceInventory& inventory, const std::wstring& query);

}  // namespace btat


// Source: src/commands.h

#include <functional>
#include <string>

namespace btat {

int RunList(const DeviceInventory& inventory, bool json);
int RunStatus(const DeviceInventory& inventory, const std::wstring& query, bool json);
int RunBattery(const DeviceInventory& inventory, const std::wstring& query, bool json);
int RunConnect(const std::wstring& query);
int RunDisconnect(const std::wstring& query);
int RunToggle(const std::wstring& query);
int RunSetDefault(const std::wstring& query);

void PrintHelp();

// The CLI writes to stdout. A persistent backend can redirect each worker
// thread to its own buffer without touching global streams. Passing nullptr
// restores the normal CLI behaviour.
void SetThreadOutput(std::wstring* buffer);

// Cooperative cancellation. A one-shot KS property request cannot be
// interrupted once sent; cancellation is checked between retries and waits.
void ResetCancellation();
void RequestCancellation();
bool IsCancellationRequested();
bool IsOperationInterruptible();
bool HasPendingOneShotWorkers();
void WaitForOneShotWorkers();

// Progress reported by connect/disconnect retries. phase values:
// "starting", "ks-send", "verifying", "waiting-retry", "done", "canceling".
using ProgressCallback = std::function<void(const std::wstring&, int)>;
void SetProgressCallback(ProgressCallback callback);

}  // namespace btat


// Source: src/server.h

#include <windows.h>

namespace btat {

// Starts the persistent local IPC server. Returns 0 on clean shutdown; if
// another instance is already running this returns immediately.
// In managed-persistent mode, the caller-owned manual-reset stop event ends
// the server and must remain valid until RunServer returns. Standalone mode
// preserves the existing ten-minute idle shutdown behavior.
int RunServer(bool managedPersistent = false, HANDLE stopEvent = nullptr);

}  // namespace btat

// END BACKEND AMALGAMATION DECLARATIONS

#include <atomic>
#include <algorithm>
#include <deque>
#include <vector>
#include <mutex>
#include <set>
#include <string_view>
#include <cwchar>

using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Shapes;
using winrt::Windows::UI::Color;

struct IGraphicsEffectD2D1Interop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, int* mapping) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) = 0;
};
__CRT_UUID_DECL(IGraphicsEffectD2D1Interop, 0x2fc57384, 0xa068, 0x44d7, 0xa3, 0x31, 0x30, 0x98,
                0x2f, 0xcf, 0x71, 0x77)

namespace {

constexpr wchar_t kElementName[] = L"TaskbarBluetoothAudioXamlPrototype";
constexpr DWORD kOperationPollMs = 700;
constexpr DWORD kDevicePollIntervalMs = 2000;
constexpr DWORD kBackendRetryMs = 5000;
constexpr DWORD kPipeIoTimeoutMs = 5000;
constexpr DWORD kTaskbarInjectRetryIntervalMs = 250;
constexpr int kTaskbarInjectRetryAttempts = 20;
std::atomic<bool> g_unloading{false};
std::atomic<bool> g_quit{false};
std::atomic<bool> g_widgetAttached{false};
constexpr int kWidgetPosition = 0; // immediately before the hidden-icons button
HWND g_taskbarWindow = nullptr;
Panel g_trayPanel{nullptr};
FrameworkElement g_taskbarElement{nullptr};
bool g_insertedGridColumn = false;
int g_insertedColumn = -1;
HANDLE g_workerThread = nullptr;
HANDLE g_actionEvent = nullptr;
HANDLE g_taskbarInjectRetryThread = nullptr;
HANDLE g_taskbarInjectRetryStopEvent = nullptr;
std::mutex g_actionMutex;
std::deque<std::wstring> g_pendingActions;

struct DeviceInfo {
    std::wstring id, name, connectionSource;
    bool connected = false, renderActive = false, defaultOut = false, paired = false;
};
enum class UiOperationState { Idle, Running, Canceling, Error };
std::vector<DeviceInfo> g_devices;
std::wstring g_selectedId, g_errorText, g_operationKind, g_operationPhase,
              g_operationDeviceId;
UiOperationState g_operationState = UiOperationState::Idle;
int g_operationAttempt = 0;
std::atomic<ULONGLONG> g_operationId{0};
DWORD g_errorTick = 0, g_operationErrorTick = 0;
winrt::Windows::UI::Xaml::Controls::Button g_widgetButton{nullptr};
winrt::Windows::UI::Xaml::Controls::Button g_toggleButton{nullptr};
winrt::Windows::UI::Xaml::Controls::Button g_menuButton{nullptr};
winrt::Windows::UI::Xaml::Controls::Button g_cancelOperationButton{nullptr};
winrt::Windows::UI::Xaml::Controls::Flyout g_menuFlyout{nullptr};
bool g_menuFlyoutOpen = false;
bool g_menuFlyoutClosingFromArrow = false;
bool g_menuProgrammaticHide = false;
winrt::Windows::UI::Xaml::Controls::StackPanel g_deviceRows{nullptr};
winrt::Windows::UI::Xaml::Controls::TextBlock g_widgetIcon{nullptr};
winrt::Windows::UI::Xaml::Controls::TextBlock g_widgetChevron{nullptr};
winrt::Windows::UI::Xaml::Controls::TextBlock g_menuStatus{nullptr};
winrt::Windows::UI::Xaml::Controls::TextBlock g_menuFooter{nullptr};
std::wstring g_selectedIdPath;
winrt::Windows::UI::Xaml::Controls::Border g_backdropHost{nullptr};
Grid g_menuSurface{nullptr};
winrt::Windows::UI::Composition::SpriteVisual g_backdropSprite{nullptr};
winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry g_menuClip{nullptr};
winrt::event_token g_menuSurfaceSizeToken{};
bool g_menuSurfaceSizeSubscribed = false;

using CTaskBandGetTaskbarHost_t = void*(WINAPI*)(void*, void*);
using TaskbarHostFrameHeight_t = int(WINAPI*)(void*);
using StdRefDecref_t = void(WINAPI*)(void*);
using TrayUIStartTaskbar_t = void(WINAPI*)(void*);

void* g_taskBandVftable = nullptr;
void* g_secondaryTaskBandVftable = nullptr;
CTaskBandGetTaskbarHost_t g_getTaskbarHost = nullptr;
CTaskBandGetTaskbarHost_t g_getSecondaryTaskbarHost = nullptr;
TaskbarHostFrameHeight_t g_taskbarHostFrameHeight = nullptr;
StdRefDecref_t g_stdRefDecref = nullptr;
TrayUIStartTaskbar_t g_startTaskbarOriginal = nullptr;

// Minimal D2D effect interop adapted from TFMP 1.7.0's MakeXsEffect. This
// creates a native GaussianBlur graph without Win2D or another dependency.
constexpr GUID kD2D1GaussianBlurEffect =
    {0x1feb6d69, 0x2fe6, 0x4ac9, {0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5}};

struct D2DEffectGraph
    : winrt::implements<D2DEffectGraph, winrt::Windows::Graphics::Effects::IGraphicsEffect,
                        winrt::Windows::Graphics::Effects::IGraphicsEffectSource,
                        IGraphicsEffectD2D1Interop> {
    GUID effectId{};
    std::vector<winrt::Windows::Foundation::IPropertyValue> properties;
    std::vector<winrt::Windows::Graphics::Effects::IGraphicsEffectSource> sources;
    winrt::hstring name;
    winrt::hstring Name() const { return name; }
    void Name(winrt::hstring const& value) { name=value; }
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* out) override {
        if(!out) return E_POINTER; *out=effectId; return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR,UINT*,int*) override { return E_INVALIDARG; }
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) override {
        if(!count) return E_POINTER; *count=static_cast<UINT>(properties.size()); return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index,void** value) override {
        if(!value) return E_POINTER; *value=nullptr;
        if(index>=properties.size()) return E_INVALIDARG;
        winrt::copy_to_abi(properties[index],*value); return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSource(UINT index,void** source) override {
        if(!source) return E_POINTER; *source=nullptr;
        if(index>=sources.size()) return E_INVALIDARG;
        winrt::copy_to_abi(sources[index],*source); return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) override {
        if(!count) return E_POINTER; *count=static_cast<UINT>(sources.size()); return S_OK;
    }
};

winrt::Windows::Graphics::Effects::IGraphicsEffect MakeGaussianBlurEffect(
    winrt::Windows::Graphics::Effects::IGraphicsEffectSource const& source,double sigma) {
    auto effect=winrt::make_self<D2DEffectGraph>();
    effect->effectId=kD2D1GaussianBlurEffect;
    effect->properties.push_back(winrt::Windows::Foundation::PropertyValue::CreateSingle(static_cast<float>(sigma)).as<winrt::Windows::Foundation::IPropertyValue>());
    effect->properties.push_back(winrt::Windows::Foundation::PropertyValue::CreateUInt32(1).as<winrt::Windows::Foundation::IPropertyValue>()); // hard border
    effect->properties.push_back(winrt::Windows::Foundation::PropertyValue::CreateUInt32(1).as<winrt::Windows::Foundation::IPropertyValue>()); // balanced
    effect->sources.push_back(source);
    return effect.as<winrt::Windows::Graphics::Effects::IGraphicsEffect>();
}

winrt::Windows::UI::Composition::CompositionEffectBrush MakeBackdropBlurBrush(
    winrt::Windows::UI::Composition::Compositor const& compositor) {
    using namespace winrt::Windows::UI::Composition;
    auto backdrop=compositor.CreateHostBackdropBrush();
    CompositionEffectSourceParameter source{L"TaskbarBluetoothBackdrop"};
    auto effect=MakeGaussianBlurEffect(source,10.0);
    auto brush=compositor.CreateEffectFactory(effect).CreateBrush();
    brush.SetSourceParameter(L"TaskbarBluetoothBackdrop",backdrop);
    return brush;
}

void AttachCompositionBackdrop(Grid const& surface, Border const& host);
void ClearCompositionBackdrop();

bool IsReadableMemoryRange(const void* address, size_t size) {
    if (!address || !size) return false;
    MEMORY_BASIC_INFORMATION mbi{};
    if (!VirtualQuery(address, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT ||
        (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS))) {
        return false;
    }
    const auto start = reinterpret_cast<uintptr_t>(address);
    const auto regionStart = reinterpret_cast<uintptr_t>(mbi.BaseAddress);
    const auto regionEnd = regionStart + mbi.RegionSize;
    return start >= regionStart && start <= regionEnd &&
           size <= regionEnd - start;
}

using WindowThreadProc = void(*)(void*);

// Adapted from TFMP 1.7.0 RunFromWindowThread: XAML mutations and reference
// releases are dispatched to the owning taskbar's UI thread.
bool RunFromWindowThread(HWND window, WindowThreadProc procedure, void* context) {
    static const UINT message = RegisterWindowMessageW(
        L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    struct Payload { WindowThreadProc procedure; void* context; };
    static std::mutex payloadMutex;
    static std::set<const void*> livePayloads;

    if (!window || !IsWindow(window) || !procedure || !message) return false;
    const DWORD threadId = GetWindowThreadProcessId(window, nullptr);
    if (!threadId) return false;
    if (threadId == GetCurrentThreadId()) {
        procedure(context);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) CALLBACK -> LRESULT {
            if (code == HC_ACTION && lParam) {
                const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == message) {
                    auto* payload = reinterpret_cast<Payload*>(cwp->lParam);
                    bool ours = false;
                    {
                        std::lock_guard<std::mutex> lock(payloadMutex);
                        ours = livePayloads.erase(payload) == 1;
                    }
                    if (ours && payload->procedure)
                        payload->procedure(payload->context);
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        }, nullptr, threadId);
    if (!hook) return false;

    Payload payload{procedure, context};
    {
        std::lock_guard<std::mutex> lock(payloadMutex);
        livePayloads.insert(&payload);
    }
    SendMessageW(window, message, 0, reinterpret_cast<LPARAM>(&payload));
    bool ran = false;
    {
        std::lock_guard<std::mutex> lock(payloadMutex);
        ran = livePayloads.erase(&payload) == 0;
    }
    UnhookWindowsHookEx(hook);
    return ran;
}

std::wstring Utf8ToWide(const std::string& value) {
    if (value.empty()) return {};
    const int n = MultiByteToWideChar(CP_UTF8, 0, value.data(),
                                     static_cast<int>(value.size()), nullptr, 0);
    if (n <= 0) return {};
    std::wstring out(static_cast<size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, value.data(), static_cast<int>(value.size()),
                        out.data(), n);
    return out;
}
std::string WideToUtf8(const std::wstring& value) {
    if (value.empty()) return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, value.data(),
        static_cast<int>(value.size()), nullptr, 0, nullptr, nullptr);
    if (n <= 0) return {};
    std::string out(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, value.data(), static_cast<int>(value.size()),
                        out.data(), n, nullptr, nullptr);
    return out;
}
std::wstring JsonEscape(const std::wstring& s) {
    std::wstring out;
    for (wchar_t c : s) {
        if (c == L'\\' || c == L'"') out.push_back(L'\\');
        if (c == L'\n') { out += L"\\n"; continue; }
        if (c == L'\r') { out += L"\\r"; continue; }
        out.push_back(c);
    }
    return out;
}
std::wstring JsonString(const std::wstring& json, const wchar_t* field) {
    const std::wstring key = L"\"" + std::wstring(field) + L"\"";
    size_t p = json.find(key);
    if (p == std::wstring::npos || (p = json.find(L':', p + key.size())) == std::wstring::npos) return {};
    p = json.find(L'"', p + 1);
    if (p == std::wstring::npos) return {};
    std::wstring out;
    for (++p; p < json.size(); ++p) {
        wchar_t c = json[p];
        if (c == L'"') return out;
        if (c == L'\\' && ++p < json.size()) {
            c = json[p];
            if (c == L'n') c = L'\n'; else if (c == L'r') c = L'\r';
        }
        out.push_back(c);
    }
    return {};
}
bool JsonBool(const std::wstring& j, const wchar_t* f) {
    const std::wstring key = L"\"" + std::wstring(f) + L"\"";
    size_t p = j.find(key);
    if (p == std::wstring::npos || (p = j.find(L':', p + key.size())) == std::wstring::npos) return false;
    p=j.find_first_not_of(L" \t\r\n",p+1);
    return p!=std::wstring::npos && j.compare(p,4,L"true")==0;
}
int JsonInt(const std::wstring& j, const wchar_t* f, int fallback = -1) {
    const std::wstring key = L"\"" + std::wstring(f) + L"\"";
    size_t p = j.find(key);
    if (p == std::wstring::npos || (p = j.find(L':', p + key.size())) == std::wstring::npos) return fallback;
    wchar_t* end = nullptr;
    long v = wcstol(j.c_str() + p + 1, &end, 10);
    return end == j.c_str() + p + 1 ? fallback : static_cast<int>(v);
}
ULONGLONG JsonUInt64(const std::wstring& j, const wchar_t* f) {
    const std::wstring key=L"\""+std::wstring(f)+L"\"";
    size_t p=j.find(key); if(p==std::wstring::npos || (p=j.find(L':',p+key.size()))==std::wstring::npos) return 0;
    wchar_t* end=nullptr; const auto value=_wcstoui64(j.c_str()+p+1,&end,10);
    return end==j.c_str()+p+1?0:value;
}
std::wstring JsonValue(const std::wstring& j, const wchar_t* f) {
    const std::wstring key = L"\"" + std::wstring(f) + L"\"";
    size_t p = j.find(key);
    if (p == std::wstring::npos || (p = j.find(L':', p + key.size())) == std::wstring::npos) return {};
    p = j.find_first_not_of(L" \t\r\n", p + 1);
    if (p == std::wstring::npos || j[p] != L'[') return {};
    int depth = 0; bool quoted = false, escaped = false;
    for (size_t i = p; i < j.size(); ++i) {
        wchar_t c = j[i];
        if (quoted) { if (escaped) escaped = false; else if (c == L'\\') escaped = true; else if (c == L'"') quoted = false; continue; }
        if (c == L'"') quoted = true; else if (c == L'[') ++depth; else if (c == L']' && --depth == 0) return j.substr(p, i-p+1);
    }
    return {};
}
std::vector<std::wstring> JsonObjects(const std::wstring& array) {
    std::vector<std::wstring> out;
    int depth = 0; bool quoted = false, escaped = false; size_t start = std::wstring::npos;
    for (size_t i=0; i<array.size(); ++i) {
        wchar_t c=array[i];
        if (quoted) { if (escaped) escaped=false; else if(c==L'\\') escaped=true; else if(c==L'"') quoted=false; continue; }
        if (c==L'"') quoted=true; else if(c==L'{') { if(!depth) start=i; ++depth; }
        else if(c==L'}' && --depth==0 && start!=std::wstring::npos) { out.push_back(array.substr(start,i-start+1)); start=std::wstring::npos; }
    }
    return out;
}

DeviceInfo ParseDevice(const std::wstring& j) {
    DeviceInfo d;
    d.id=JsonString(j,L"id"); d.name=JsonString(j,L"name");
    d.connectionSource=JsonString(j,L"connectionSource");
    d.connected=JsonBool(j,L"connected"); d.renderActive=JsonBool(j,L"renderActive");
    d.defaultOut=JsonBool(j,L"defaultOut"); d.paired=JsonBool(j,L"paired");
    return d;
}

void RefreshXamlUi();
void HandleIpcResponse(const std::wstring& response);
void QueueAction(const std::wstring& action) {
    { std::lock_guard<std::mutex> lock(g_actionMutex); g_pendingActions.push_back(action); }
    if (g_actionEvent) SetEvent(g_actionEvent);
}
bool TakeAction(std::wstring& action) {
    std::lock_guard<std::mutex> lock(g_actionMutex);
    if (g_pendingActions.empty()) return false;
    action=std::move(g_pendingActions.front()); g_pendingActions.pop_front(); return true;
}
void ApplyResponseOnUi(void* p) {
    if (!g_unloading.load(std::memory_order_acquire))
        HandleIpcResponse(*static_cast<std::wstring*>(p));
}
void PostResponseToUi(const std::wstring& response) {
    HWND hwnd=g_taskbarWindow;
    if (hwnd && !g_unloading.load(std::memory_order_acquire))
        RunFromWindowThread(hwnd,ApplyResponseOnUi,const_cast<std::wstring*>(&response));
}
std::wstring UserSid() {
    HANDLE token=nullptr; if(!OpenProcessToken(GetCurrentProcess(),TOKEN_QUERY,&token)) return {};
    DWORD n=0; GetTokenInformation(token,TokenUser,nullptr,0,&n);
    std::vector<BYTE> b(n); std::wstring result;
    if(n && GetTokenInformation(token,TokenUser,b.data(),n,&n)) {
        LPWSTR sid=nullptr;
        if(ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(b.data())->User.Sid,&sid)) { result=sid; LocalFree(sid); }
    }
    CloseHandle(token); return result;
}
std::wstring PipeName() {
    static const std::wstring name=[] {
        unsigned long long h=1469598103934665603ULL;
        for(unsigned char c:WideToUtf8(UserSid())) { h^=c; h*=1099511628211ULL; }
        wchar_t buf[17]{}; swprintf(buf,17,L"%016llX",h);
        return std::wstring(L"\\\\.\\pipe\\TaskbarBluetoothAudio_")+buf;
    }(); return name;
}
HANDLE ConnectBackendPipe() {
    WaitNamedPipeW(PipeName().c_str(),1500);
    HANDLE p=CreateFileW(PipeName().c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,
                         OPEN_EXISTING,FILE_FLAG_OVERLAPPED,nullptr);
    if(p==INVALID_HANDLE_VALUE) return nullptr;
    DWORD mode=PIPE_READMODE_MESSAGE; SetNamedPipeHandleState(p,&mode,nullptr,nullptr); return p;
}
bool CompletePipeIo(HANDLE pipe, OVERLAPPED& overlapped, DWORD& transferred,
                    BOOL started, DWORD startError) {
    if (started) return GetOverlappedResult(pipe,&overlapped,&transferred,FALSE)!=FALSE;
    if (startError!=ERROR_IO_PENDING) return false;
    const DWORD startedAt=GetTickCount();
    while(!g_quit.load(std::memory_order_acquire)) {
        const DWORD elapsed=GetTickCount()-startedAt;
        if(elapsed>=kPipeIoTimeoutMs) break;
        const DWORD wait=WaitForSingleObject(overlapped.hEvent,
            std::min<DWORD>(100,kPipeIoTimeoutMs-elapsed));
        if(wait==WAIT_OBJECT_0)
            return GetOverlappedResult(pipe,&overlapped,&transferred,FALSE)!=FALSE;
        if(wait!=WAIT_TIMEOUT) break;
    }
    CancelIoEx(pipe,&overlapped);
    GetOverlappedResult(pipe,&overlapped,&transferred,TRUE);
    return false;
}
bool PipeIo(HANDLE pipe, bool write, void* buffer, DWORD size, DWORD& transferred) {
    OVERLAPPED overlapped{};
    overlapped.hEvent=CreateEventW(nullptr,TRUE,FALSE,nullptr);
    if(!overlapped.hEvent) return false;
    const BOOL started=write
        ? WriteFile(pipe,buffer,size,nullptr,&overlapped)
        : ReadFile(pipe,buffer,size,nullptr,&overlapped);
    const DWORD startError=started?ERROR_SUCCESS:GetLastError();
    const bool result=CompletePipeIo(pipe,overlapped,transferred,started,startError);
    CloseHandle(overlapped.hEvent);
    return result;
}
bool SendRequest(HANDLE pipe,const std::wstring& request,std::wstring& response) {
    std::string bytes=WideToUtf8(request); DWORD n=0;
    if(!PipeIo(pipe,true,bytes.data(),static_cast<DWORD>(bytes.size()),n)) return false;
    std::vector<char> b(65536);
    if(!PipeIo(pipe,false,b.data(),static_cast<DWORD>(b.size()),n)) return false;
    response=Utf8ToWide(std::string(b.data(),n)); return !response.empty();
}
std::wstring Request(const std::wstring& cmd,const std::wstring& id={}) {
    std::wstring r=L"{\"cmd\":\""+JsonEscape(cmd)+L"\"";
    if(!id.empty()) r+=L",\"id\":\""+JsonEscape(id)+L"\"";
    return r+L"}";
}
unsigned int WINAPI BackendWorker(LPVOID) {
    HANDLE pipe=nullptr; DWORD lastPoll=0,lastOperation=0,lastError=0;
    while(!g_quit.load()) {
        std::wstring action; bool has=TakeAction(action);
        if(!pipe) {
            pipe=ConnectBackendPipe();
            if(pipe) PostResponseToUi(L"{\"kind\":\"connected\",\"code\":0}");
        }
        if(pipe) {
            std::wstring response;
            if(has) {
                size_t sep=action.find(L'|');
                if(!SendRequest(pipe,Request(action.substr(0,sep),sep==std::wstring::npos?L"":action.substr(sep+1)),response)) { CloseHandle(pipe); pipe=nullptr; }
                else PostResponseToUi(response);
            }
            DWORD now=GetTickCount();
            if(pipe && g_operationId.load() && now-lastOperation>=kOperationPollMs) {
                lastOperation=now;
                if(SendRequest(pipe,Request(L"operation"),response)) PostResponseToUi(response);
                else { CloseHandle(pipe); pipe=nullptr; }
            }
            if(pipe && now-lastPoll>=kDevicePollIntervalMs) {
                lastPoll=now;
                if(SendRequest(pipe,Request(L"list"),response)) PostResponseToUi(response);
                else { CloseHandle(pipe); pipe=nullptr; }
            }
        } else if(!has && GetTickCount()-lastError>=kBackendRetryMs) {
            lastError=GetTickCount(); PostResponseToUi(L"{\"kind\":\"error\",\"output\":\"Backend no disponible; reintentando\",\"code\":1}");
        }
        WaitForSingleObject(g_actionEvent,100); ResetEvent(g_actionEvent);
    }
    if(pipe) CloseHandle(pipe);
    return 0;
}

HWND FindTaskbarWindowForCurrentThread() {
    struct Context { DWORD threadId; HWND result; } context{GetCurrentThreadId(), nullptr};
    EnumWindows([](HWND window, LPARAM parameter) CALLBACK -> BOOL {
        auto* context = reinterpret_cast<Context*>(parameter);
        DWORD processId = 0;
        wchar_t className[64]{};
        if (GetWindowThreadProcessId(window, &processId) == context->threadId &&
            processId == GetCurrentProcessId() &&
            GetClassNameW(window, className, ARRAYSIZE(className)) &&
            (_wcsicmp(className, L"Shell_TrayWnd") == 0 ||
             _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0)) {
            context->result = window;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&context));
    return context.result;
}

HWND FindPrimaryTaskbarWindow() {
    struct Context { HWND result; } context{nullptr};
    EnumWindows([](HWND window, LPARAM parameter) CALLBACK -> BOOL {
        auto* context = reinterpret_cast<Context*>(parameter);
        DWORD processId = 0;
        wchar_t className[64]{};
        if (GetWindowThreadProcessId(window, &processId) &&
            processId == GetCurrentProcessId() &&
            GetClassNameW(window, className, ARRAYSIZE(className)) &&
            _wcsicmp(className, L"Shell_TrayWnd") == 0) {
            context->result = window;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&context));
    return context.result;
}

XamlRoot GetTaskbarXamlRoot(HWND taskbarWindow) {
    wchar_t className[64]{};
    GetClassNameW(taskbarWindow, className, ARRAYSIZE(className));
    const bool secondary = _wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0;
    HWND taskSwitchWindow = secondary
        ? FindWindowExW(taskbarWindow, nullptr, L"WorkerW", nullptr)
        : reinterpret_cast<HWND>(GetPropW(taskbarWindow, L"TaskbandHWND"));
    if (!taskSwitchWindow) return nullptr;

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(taskSwitchWindow, 0));
    if (!taskBand) return nullptr;
    void* expectedVftable = secondary ? g_secondaryTaskBandVftable : g_taskBandVftable;
    auto getTaskbarHost = secondary ? g_getSecondaryTaskbarHost : g_getTaskbarHost;
    if (!expectedVftable || !getTaskbarHost || !g_taskbarHostFrameHeight) return nullptr;

    void* taskBandForSite = taskBand;
    for (int i = 0;; ++i) {
        if (!IsReadableMemoryRange(taskBandForSite, sizeof(void*))) return nullptr;
        if (*reinterpret_cast<void**>(taskBandForSite) == expectedVftable) break;
        if (i == 20) return nullptr;
        taskBandForSite = reinterpret_cast<void**>(taskBandForSite) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    getTaskbarHost(taskBandForSite, taskbarHostSharedPtr);
    if (!taskbarHostSharedPtr[0]) return nullptr;

    size_t elementOffset = 0x10;
#if defined(_M_X64) || defined(__x86_64__)
    const BYTE* code = reinterpret_cast<const BYTE*>(g_taskbarHostFrameHeight);
    if (code && code[0] == 0x48 && code[1] == 0x83 && code[2] == 0xEC &&
        code[4] == 0x48 && code[5] == 0x83 && code[6] == 0xC1 && code[7] <= 0x7F) {
        elementOffset = code[7];
    } else {
        Wh_Log(L"XAML prototype: unsupported TaskbarHost::FrameHeight pattern");
        if (taskbarHostSharedPtr[1] && g_stdRefDecref)
            g_stdRefDecref(taskbarHostSharedPtr[1]);
        return nullptr;
    }
#endif

    auto* elementUnknown = *reinterpret_cast<IUnknown**>(
        reinterpret_cast<BYTE*>(taskbarHostSharedPtr[0]) + elementOffset);
    if (!elementUnknown) {
        if (taskbarHostSharedPtr[1] && g_stdRefDecref)
            g_stdRefDecref(taskbarHostSharedPtr[1]);
        return nullptr;
    }

    FrameworkElement taskbarElement{nullptr};
    elementUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                   winrt::put_abi(taskbarElement));
    auto root = taskbarElement ? taskbarElement.XamlRoot() : nullptr;
    if (taskbarHostSharedPtr[1] && g_stdRefDecref)
        g_stdRefDecref(taskbarHostSharedPtr[1]);
    return root;
}

FrameworkElement FindChildByName(FrameworkElement const& parent,
                                 std::wstring_view name, int depth = 32) {
    if (!parent || depth <= 0) return nullptr;
    const int count = VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (child.Name() == name) return child;
        if (auto found = FindChildByName(child, name, depth - 1)) return found;
    }
    return nullptr;
}

FrameworkElement FindDirectChild(Panel const& panel, FrameworkElement const& descendant) {
    DependencyObject current = descendant;
    while (current) {
        auto parent = VisualTreeHelper::GetParent(current);
        if (parent == panel) return current.try_as<FrameworkElement>();
        current = parent;
    }
    return nullptr;
}

Color C(BYTE a, BYTE r, BYTE g, BYTE b) { return Color{a,r,g,b}; }
SolidColorBrush Brush(BYTE a, BYTE r, BYTE g, BYTE b) { return SolidColorBrush(C(a,r,g,b)); }
TextBlock MakeText(const std::wstring& text, double size, Color color, int weight=400) {
    TextBlock t; t.Text(text); t.FontFamily(FontFamily(L"Segoe UI")); t.FontSize(size);
    t.Foreground(SolidColorBrush(color)); t.FontWeight(winrt::Windows::UI::Text::FontWeight{static_cast<uint16_t>(weight)});
    t.VerticalAlignment(VerticalAlignment::Center); t.TextTrimming(TextTrimming::CharacterEllipsis);
    return t;
}
bool OperationActiveFor(const DeviceInfo& d) {
    return (g_operationState==UiOperationState::Running || g_operationState==UiOperationState::Canceling) && g_operationDeviceId==d.id;
}
DeviceInfo* FindDevice(const std::wstring& id) {
    for(auto& d:g_devices) if(d.id==id) return &d; return nullptr;
}
DeviceInfo* SelectedDevice() { return FindDevice(g_selectedId); }
Color Accent(const DeviceInfo* d) {
    if(d && OperationActiveFor(*d)) return C(255,229,188,123);
    if(d && g_operationState==UiOperationState::Error && g_operationDeviceId==d->id) return C(255,225,138,138);
    return d && d->connected ? C(255,162,205,161) : C(255,146,152,163);
}
std::wstring Status(const DeviceInfo& d) {
    if(OperationActiveFor(d)) {
        if(g_operationState==UiOperationState::Canceling) return L"Cancelando…";
        return g_operationKind==L"disconnect" ? L"Desconectando…" : L"Conectando…";
    }
    if(g_operationState==UiOperationState::Error && g_operationDeviceId==d.id)
        return L"La operación terminó con error";
    if(d.connected) return L"Conectado";
    return L"Desconectado";
}
void StartToggle(const std::wstring& id) {
    if(g_operationId.load()) return;
    DeviceInfo* d=FindDevice(id); const bool connected=d && d->connected;
    g_operationKind=connected?L"disconnect":L"connect";
    g_operationDeviceId=id; g_operationState=UiOperationState::Running; g_operationPhase=L"starting";
    g_operationAttempt=0; g_errorText.clear(); QueueAction(g_operationKind+L"|"+id); RefreshXamlUi();
}
void CancelOperation() {
    const ULONGLONG id=g_operationId.load(); if(!id) return;
    QueueAction(L"cancel|"+std::to_wstring(id)); g_operationState=UiOperationState::Canceling;
    g_operationPhase=L"canceling"; RefreshXamlUi();
}
void AddMenuRow(const DeviceInfo& d);
Flyout BuildMenu();

Grid BuildHeadphonesPrototype() {
    Grid item; item.Name(kElementName); item.Height(36); item.Width(61);
    item.HorizontalAlignment(HorizontalAlignment::Center); item.VerticalAlignment(VerticalAlignment::Center);
    StackPanel layout; layout.Orientation(Orientation::Horizontal); layout.Spacing(6);
    layout.VerticalAlignment(VerticalAlignment::Center);
    g_widgetIcon=MakeText(L"\uE7F6",16,C(255,184,195,212));
    g_widgetIcon.FontFamily(FontFamily(L"Segoe MDL2 Assets")); g_widgetIcon.Width(23); g_widgetIcon.HorizontalTextAlignment(TextAlignment::Center);
    g_widgetIcon.IsHitTestVisible(false);
    g_widgetChevron=MakeText(L"\uE70D",10,C(255,191,196,207)); g_widgetChevron.FontFamily(FontFamily(L"Segoe MDL2 Assets")); g_widgetChevron.IsHitTestVisible(false);
    layout.Children().Append(g_widgetIcon);
    g_toggleButton=Button(); g_toggleButton.Content(layout); g_toggleButton.Padding(Thickness{8,0,8,0});
    g_toggleButton.BorderThickness(Thickness{0,0,0,0}); g_toggleButton.Background(Brush(0,0,0,0));
    g_toggleButton.MinWidth(0); g_toggleButton.Height(36); g_toggleButton.HorizontalAlignment(HorizontalAlignment::Stretch);
    g_toggleButton.HorizontalContentAlignment(HorizontalAlignment::Stretch);
    g_toggleButton.Click([](auto const&,auto const&) { if(auto d=SelectedDevice()) StartToggle(d->id); });
    g_toggleButton.PointerEntered([](winrt::Windows::Foundation::IInspectable const& s,winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const&) { s.as<Button>().Background(Brush(15,255,255,255)); });
    g_toggleButton.PointerExited([](winrt::Windows::Foundation::IInspectable const& s,winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const&) { s.as<Button>().Background(Brush(0,0,0,0)); });
    item.Children().Append(g_toggleButton);
    g_widgetChevron=MakeText(L"\uE70D",10,C(255,191,196,207)); g_widgetChevron.FontFamily(FontFamily(L"Segoe MDL2 Assets"));
    g_widgetChevron.IsHitTestVisible(false);
    g_menuButton=Button(); g_menuButton.Content(g_widgetChevron); g_menuButton.Width(22); g_menuButton.Height(36);
    g_menuButton.HorizontalAlignment(HorizontalAlignment::Right); g_menuButton.VerticalAlignment(VerticalAlignment::Center);
    g_menuButton.Padding(Thickness{0,0,0,0}); g_menuButton.BorderThickness(Thickness{0,0,0,0}); g_menuButton.Background(Brush(0,0,0,0));
    g_menuButton.Click([](auto const&,auto const&) {
        if(!g_menuFlyout || !g_menuButton) return;
        try {
            Wh_Log(L"Taskbar Bluetooth Audio: arrow Click; open=%d", g_menuFlyout.IsOpen());
            if(g_menuFlyout.IsOpen()) {
                g_menuFlyoutOpen=false;
                g_menuProgrammaticHide=true;
                g_menuFlyout.Hide();
                return;
            }
            // Trust the actual Flyout state here. A prior light-dismiss can update
            // its logical Closed event before this button receives a later click.
            g_menuFlyoutOpen=false;
            g_menuFlyoutClosingFromArrow=false;
            g_menuProgrammaticHide=false;
            RefreshXamlUi();
            auto root=g_menuButton.XamlRoot();
            auto rootContent=root?root.Content().try_as<FrameworkElement>():nullptr;
            if(!rootContent) return;
            auto transform=g_menuButton.TransformToVisual(rootContent);
            const auto origin=transform.TransformPoint({0.f,0.f});
            const float right=origin.X+static_cast<float>(g_menuButton.ActualWidth());
            const auto placement=winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutPlacementMode::TopEdgeAlignedRight;
            g_menuFlyout.OverlayInputPassThroughElement(rootContent);
            g_menuFlyout.ShouldConstrainToRootBounds(false);
            g_menuFlyout.Placement(placement);
            winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutShowOptions options;
            options.Placement(placement);
            options.Position(winrt::Windows::Foundation::Point{right,origin.Y});
            g_menuFlyout.ShowAt(rootContent,options);
            Wh_Log(L"Taskbar Bluetooth Audio: arrow requested Flyout.ShowAt");
        } catch(...) { Wh_Log(L"Taskbar Bluetooth Audio: could not open the XAML flyout"); }
    });
    g_menuButton.PointerEntered([](winrt::Windows::Foundation::IInspectable const& s,winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const&) { s.as<Button>().Background(Brush(15,255,255,255)); });
    g_menuButton.PointerExited([](winrt::Windows::Foundation::IInspectable const& s,winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const&) { s.as<Button>().Background(Brush(0,0,0,0)); });
    item.Children().Append(g_menuButton);
    g_menuFlyout=BuildMenu();
    g_widgetButton=g_toggleButton;
    return item;
}

void RefreshXamlUi() {
    if(g_unloading.load(std::memory_order_acquire)) return;
    try {
        DeviceInfo* d=SelectedDevice(); const Color accent=Accent(d);
        if(g_widgetIcon) g_widgetIcon.Foreground(SolidColorBrush(accent));
        if(g_taskbarElement) {
            constexpr double width=61.0;
            g_taskbarElement.Width(width);
            if(g_toggleButton) g_toggleButton.Width(width);
            if(g_menuButton) g_menuButton.Width(22);
        }
        if(g_deviceRows) {
            g_deviceRows.Children().Clear();
            for(const auto& device:g_devices) AddMenuRow(device);
        }
        if(g_menuStatus) {
            g_menuStatus.Text(g_errorText); g_menuStatus.Visibility(g_errorText.empty()?Visibility::Collapsed:Visibility::Visible);
        }
        if(g_menuFooter) {
            g_menuFooter.Text(d ? (d->name.empty()?d->id:d->name)+L" seleccionado" : L"Sin dispositivos emparejados");
        }
        if(g_cancelOperationButton) {
            const bool canCancel = g_operationState==UiOperationState::Running && g_operationId.load()!=0;
            g_cancelOperationButton.Visibility(canCancel?Visibility::Visible:Visibility::Collapsed);
        }
    } catch(...) { Wh_Log(L"Taskbar Bluetooth Audio: XAML refresh exception"); }
}

void HandleIpcResponse(const std::wstring& response) {
    const std::wstring kind=JsonString(response,L"kind");
    const int code=JsonInt(response,L"code",0);
    const std::wstring output=JsonString(response,L"output");
    if(kind==L"data") {
        const std::wstring data=JsonValue(response,L"data"); std::vector<DeviceInfo> next;
        for(const auto& object:JsonObjects(data)) { auto d=ParseDevice(object); if(!d.id.empty()) next.push_back(std::move(d)); }
        g_devices.swap(next);
        for(const auto& d:g_devices) if(d.defaultOut && d.connected) { g_selectedId=d.id; break; }
        if(!FindDevice(g_selectedId)) {
            auto it=std::find_if(g_devices.begin(),g_devices.end(),[](const DeviceInfo& x){return x.connected;});
            if(it==g_devices.end() && !g_devices.empty()) it=g_devices.begin();
            g_selectedId=it==g_devices.end()?L"":it->id;
        }
        const bool holdOperationError=g_operationState==UiOperationState::Error &&
            g_operationErrorTick!=0 && GetTickCount()-g_operationErrorTick<8000;
        if(!holdOperationError) {
            g_errorText.clear();
            if(g_operationState==UiOperationState::Error) g_operationState=UiOperationState::Idle;
        }
        RefreshXamlUi(); return;
    }
    if(kind==L"operation-start") {
        g_operationId.store(JsonUInt64(response,L"opId"));
        g_operationKind=JsonString(response,L"opKind"); g_operationDeviceId=JsonString(response,L"opDeviceId");
        g_operationAttempt=0; g_operationPhase=L"starting"; g_operationState=UiOperationState::Running; RefreshXamlUi(); return;
    }
    if(kind==L"operation") {
        const std::wstring state=JsonString(response,L"opState");
        if(state==L"running") { g_operationPhase=JsonString(response,L"opPhase"); g_operationAttempt=JsonInt(response,L"opAttempt",0); RefreshXamlUi(); return; }
        g_operationId.store(0); g_operationPhase.clear();
        if(state==L"done") {
            g_operationState=UiOperationState::Idle;
        } else if(state==L"canceled") { g_operationState=UiOperationState::Idle; g_errorText=L"Operación cancelada"; g_errorTick=GetTickCount(); }
        else if(state==L"none" || state==L"missing") { g_operationState=UiOperationState::Idle; QueueAction(L"list|"); }
        else { g_operationState=UiOperationState::Error; g_errorText=output.empty()?L"La operación terminó con error":output; g_errorTick=g_operationErrorTick=GetTickCount(); }
        QueueAction(L"list|"); RefreshXamlUi(); return;
    }
    if(kind==L"cancel") { g_operationState=UiOperationState::Canceling; g_operationPhase=L"canceling"; RefreshXamlUi(); return; }
    if(kind==L"connected") {
        const bool holdOperationError=g_operationState==UiOperationState::Error &&
            g_operationErrorTick!=0 && GetTickCount()-g_operationErrorTick<8000;
        if(!holdOperationError) { g_errorText.clear(); if(g_operationState==UiOperationState::Error) g_operationState=UiOperationState::Idle; }
        RefreshXamlUi(); return;
    }
    if(kind==L"error") { g_errorText=output.empty()?L"Error del backend":output; g_errorTick=GetTickCount(); g_operationState=UiOperationState::Error; RefreshXamlUi(); return; }
}

void AddMenuRow(const DeviceInfo& d) {
    Border row; row.CornerRadius(CornerRadius{8,8,8,8}); row.Padding(Thickness{8,8,8,8});
    row.Background(Brush(d.id==g_selectedId?13:0,255,255,255));
    Grid grid; grid.ColumnDefinitions().Append(ColumnDefinition()); grid.ColumnDefinitions().Append(ColumnDefinition());
    grid.ColumnDefinitions().GetAt(0).Width({1.0,GridUnitType::Star}); grid.ColumnDefinitions().GetAt(1).Width({1.0,GridUnitType::Auto});
    StackPanel left; left.Orientation(Orientation::Horizontal); left.Spacing(10);
    TextBlock icon=MakeText(L"\uE7F6",18,Accent(&d)); icon.FontFamily(FontFamily(L"Segoe MDL2 Assets")); icon.Width(28); icon.HorizontalTextAlignment(TextAlignment::Center);
    StackPanel labels; labels.Spacing(3); labels.VerticalAlignment(VerticalAlignment::Center);
    labels.Children().Append(MakeText(d.name.empty()?d.id:d.name,13,C(255,244,244,246),500));
    TextBlock state=MakeText(Status(d),11,C(255,174,179,189));
    StackPanel status; status.Orientation(Orientation::Horizontal); status.Spacing(6);
    winrt::Windows::UI::Xaml::Shapes::Ellipse dot;
    dot.Width(6);
    dot.Height(6);
    dot.Fill(SolidColorBrush(Accent(&d)));
    dot.VerticalAlignment(VerticalAlignment::Center);
    status.Children().Append(dot); status.Children().Append(state); labels.Children().Append(status);
    left.Children().Append(icon); left.Children().Append(labels);
    Grid::SetColumn(left,0); grid.Children().Append(left);
    StackPanel actions; actions.Orientation(Orientation::Horizontal); actions.Spacing(5); actions.VerticalAlignment(VerticalAlignment::Center);
    Button power; power.Content(MakeText(OperationActiveFor(d)?L"…":(d.connected?L"⏻":L"⏻"),18,Accent(&d)));
    power.Width(34); power.Height(34); power.Padding(Thickness{0,0,0,0}); power.BorderThickness(Thickness{0,0,0,0});
    power.Background(Brush(20,Accent(&d).R,Accent(&d).G,Accent(&d).B)); power.Click([id=d.id](auto const&,auto const&) { auto current=FindDevice(id); if(!current) return; if(OperationActiveFor(*current)) CancelOperation(); else StartToggle(id); });
    actions.Children().Append(power);
    Grid::SetColumn(actions,1); grid.Children().Append(actions); row.Child(grid);
    row.PointerEntered([](winrt::Windows::Foundation::IInspectable const& s,winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const&) { s.as<Border>().Background(Brush(10,255,255,255)); });
    row.PointerExited([id=d.id](winrt::Windows::Foundation::IInspectable const& s,winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const&) { s.as<Border>().Background(Brush(id==g_selectedId?13:0,255,255,255)); });
    row.Tapped([id=d.id](winrt::Windows::Foundation::IInspectable const&,winrt::Windows::UI::Xaml::Input::TappedRoutedEventArgs const&) { g_selectedId=id; RefreshXamlUi(); });
    g_deviceRows.Children().Append(row);
}

Flyout BuildMenu() {
    Flyout fly; Grid shell;
    fly.ShouldConstrainToRootBounds(false);
    fly.Placement(winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutPlacementMode::TopEdgeAlignedRight);
    Border background; background.CornerRadius(CornerRadius{12,12,12,12}); background.BorderThickness(Thickness{0,0,0,0});
    try {
        AcrylicBrush acrylic;
        acrylic.BackgroundSource(AcrylicBackgroundSource::Backdrop);
        acrylic.TintColor(C(255,31,34,41));
        acrylic.TintOpacity(0.50);
        acrylic.TintLuminosityOpacity(0.96);
        acrylic.FallbackColor(C(255,31,34,41));
        acrylic.AlwaysUseFallback(false);
        background.Background(acrylic);
    } catch(...) { background.Background(Brush(0xB3,31,34,41)); }
    Grid surface; g_menuSurface=surface;
    Border backdropHost; backdropHost.IsHitTestVisible(false); backdropHost.Background(Brush(0,0,0,0));
    backdropHost.HorizontalAlignment(HorizontalAlignment::Stretch); backdropHost.VerticalAlignment(VerticalAlignment::Stretch);
    g_backdropHost=backdropHost;
    Border tint; tint.IsHitTestVisible(false); tint.Background(Brush(0,31,34,41));
    tint.HorizontalAlignment(HorizontalAlignment::Stretch); tint.VerticalAlignment(VerticalAlignment::Stretch);
    StackPanel content; content.Width(320); content.Padding(Thickness{16,14,16,14}); content.Spacing(0);
    content.Children().Append(MakeText(L"Audio Bluetooth",18,C(255,244,244,246),600));
    TextBlock subtitle=MakeText(L"Dispositivos emparejados",12,C(255,174,179,189)); subtitle.Margin(Thickness{0,4,0,10}); content.Children().Append(subtitle);
    g_deviceRows=StackPanel(); g_deviceRows.Spacing(4); content.Children().Append(g_deviceRows);
    g_menuStatus=MakeText(L"",12,C(255,225,138,138)); g_menuStatus.Margin(Thickness{0,8,0,0}); content.Children().Append(g_menuStatus);
    Border separator;
    separator.Height(1);
    separator.Margin(Thickness{0,12,0,10});
    separator.Background(Brush(18,255,255,255));
    content.Children().Append(separator);
    g_menuFooter=MakeText(L"",11,C(255,146,153,167)); content.Children().Append(g_menuFooter);
    g_cancelOperationButton=Button();
    g_cancelOperationButton.Content(MakeText(L"Cancelar operación",12,C(255,225,188,123)));
    g_cancelOperationButton.HorizontalAlignment(HorizontalAlignment::Right);
    g_cancelOperationButton.Margin(Thickness{0,6,0,0});
    g_cancelOperationButton.Padding(Thickness{8,4,8,4});
    g_cancelOperationButton.Background(Brush(0,0,0,0));
    g_cancelOperationButton.BorderThickness(Thickness{0,0,0,0});
    g_cancelOperationButton.Visibility(Visibility::Collapsed);
    g_cancelOperationButton.Click([](auto const&,auto const&) { CancelOperation(); });
    content.Children().Append(g_cancelOperationButton);
    surface.Children().Append(backdropHost); surface.Children().Append(tint); surface.Children().Append(content);
    background.Child(surface); shell.Children().Append(background); fly.Content(shell);
    Style presenter(winrt::xaml_typename<FlyoutPresenter>());
    presenter.Setters().Append(Setter(Control::BackgroundProperty(),winrt::box_value(Brush(0,0,0,0))));
    presenter.Setters().Append(Setter(FrameworkElement::MarginProperty(),winrt::box_value(Thickness{0,0,0,0})));
    presenter.Setters().Append(Setter(Control::PaddingProperty(),winrt::box_value(Thickness{0,0,0,0})));
    presenter.Setters().Append(Setter(Control::BorderThicknessProperty(),winrt::box_value(Thickness{0,0,0,0})));
    presenter.Setters().Append(Setter(Control::BorderBrushProperty(),winrt::box_value(Brush(0,0,0,0))));
    presenter.Setters().Append(Setter(FrameworkElement::MaxWidthProperty(),winrt::box_value(10000.0)));
    presenter.Setters().Append(Setter(FrameworkElement::MaxHeightProperty(),winrt::box_value(10000.0)));
    presenter.Setters().Append(Setter(Control::CornerRadiusProperty(),winrt::box_value(CornerRadius{12,12,12,12})));
    fly.FlyoutPresenterStyle(presenter);
    fly.Opened([shell,surface,backdropHost](auto const&,auto const&) {
        g_menuFlyoutOpen=true;
        g_menuFlyoutClosingFromArrow=false;
        g_menuProgrammaticHide=false;
        try {
            winrt::Windows::UI::Xaml::DependencyObject node=shell;
            FlyoutPresenter presenter{nullptr};
            for(int i=0;i<16 && node;++i) {
                if(auto found=node.try_as<FlyoutPresenter>()) { presenter=found; break; }
                node=VisualTreeHelper::GetParent(node);
            }
            if(!presenter) return;
            const int children=VisualTreeHelper::GetChildrenCount(presenter);
            for(int i=0;i<children;++i) {
                if(auto border=VisualTreeHelper::GetChild(presenter,i).try_as<Border>()) {
                    border.Shadow(nullptr); break;
                }
            }
        } catch(...) { Wh_Log(L"Taskbar Bluetooth Audio: failed to clear Flyout shadow"); }
    });
    fly.Closing([](auto const&,winrt::Windows::UI::Xaml::Controls::Primitives::FlyoutBaseClosingEventArgs const& args) {
        const bool pointerOnArrow = g_menuButton && g_menuButton.IsPointerOver();
        const bool leftButtonDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        g_menuFlyoutClosingFromArrow = !g_menuProgrammaticHide && pointerOnArrow && leftButtonDown;
        if(g_menuFlyoutClosingFromArrow) args.Cancel(true);
        Wh_Log(L"Taskbar Bluetooth Audio: Flyout closing; arrow=%d explicit=%d",
               g_menuFlyoutClosingFromArrow, g_menuProgrammaticHide);
    });
    fly.Closed([](auto const&,auto const&) {
        ClearCompositionBackdrop();
        // Preserve the logical state only when the pass-through close originated
        // from a pressed arrow; its Click then consumes the toggle without reopening.
        g_menuFlyoutOpen=false;
        g_menuFlyoutClosingFromArrow=false;
        g_menuProgrammaticHide=false;
    });
    return fly;
}

void AttachCompositionBackdrop(Grid const& surface, Border const& host) {
    if(!surface || !host) return;
    try {
        namespace wuc=winrt::Windows::UI::Composition;
        using wuxh=winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview;
        const auto hostVisual=wuxh::GetElementVisual(host);
        const wuc::Compositor compositor=hostVisual.Compositor();
        const auto sprite=compositor.CreateSpriteVisual();
        sprite.RelativeSizeAdjustment({1.0f,1.0f});
        sprite.Brush(MakeBackdropBlurBrush(compositor));
        wuxh::SetElementChildVisual(host,sprite);
        g_backdropSprite=sprite;
        const auto surfaceVisual=wuxh::GetElementVisual(surface);
        const auto clip=compositor.CreateRoundedRectangleGeometry();
        clip.CornerRadius({12.0f,12.0f});
        clip.Size({static_cast<float>(surface.ActualWidth()),static_cast<float>(surface.ActualHeight())});
        surfaceVisual.Clip(compositor.CreateGeometricClip(clip));
        g_menuClip=clip;
        g_menuSurfaceSizeToken=surface.SizeChanged([clip](
            winrt::Windows::Foundation::IInspectable const&,
            winrt::Windows::UI::Xaml::SizeChangedEventArgs const& args) {
                try { clip.Size({static_cast<float>(args.NewSize().Width),static_cast<float>(args.NewSize().Height)}); }
                catch(...) { Wh_Log(L"Taskbar Bluetooth Audio: backdrop clip resize failed"); }
            });
        g_menuSurfaceSizeSubscribed=true;
        Wh_Log(L"Taskbar Bluetooth Audio: attached 10-DIP HostBackdrop composition layer");
    } catch(...) { Wh_Log(L"Taskbar Bluetooth Audio: HostBackdrop composition layer unavailable"); }
}

void ClearCompositionBackdrop() {
    try {
        using wuxh=winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview;
        if(g_menuSurface && g_menuSurfaceSizeSubscribed) g_menuSurface.SizeChanged(g_menuSurfaceSizeToken);
        if(g_backdropHost) wuxh::SetElementChildVisual(g_backdropHost,nullptr);
        if(g_menuSurface) wuxh::GetElementVisual(g_menuSurface).Clip(nullptr);
    } catch(...) { Wh_Log(L"Taskbar Bluetooth Audio: failed to release backdrop layer"); }
    g_menuSurfaceSizeSubscribed=false; g_menuSurfaceSizeToken={};
    g_backdropSprite=nullptr; g_menuClip=nullptr; g_backdropHost=nullptr; g_menuSurface=nullptr;
}

void InsertGridColumn(Grid const& grid, int column) {
    ColumnDefinition definition;
    definition.Width({1.0, GridUnitType::Auto});
    const int count = static_cast<int>(grid.ColumnDefinitions().Size());
    if (column >= count) {
        grid.ColumnDefinitions().Append(definition);
        return;
    }
    grid.ColumnDefinitions().InsertAt(column, definition);
    for (uint32_t i = 0; i < grid.Children().Size(); ++i) {
        auto child = grid.Children().GetAt(i).try_as<FrameworkElement>();
        if (child && Grid::GetColumn(child) >= column)
            Grid::SetColumn(child, Grid::GetColumn(child) + 1);
    }
}

void RemoveInjectedElementOnThread(void*) {
    g_widgetAttached.store(false, std::memory_order_release);
    try { if(g_menuFlyout) { g_menuProgrammaticHide=true; g_menuFlyout.Hide(); } } catch(...) {}
    ClearCompositionBackdrop();
    if (!g_trayPanel || !g_taskbarElement) {
        g_trayPanel = nullptr;
        g_taskbarElement = nullptr;
        g_insertedGridColumn = false;
        g_insertedColumn = -1;
        return;
    }
    try {
        uint32_t index = 0;
        if (g_trayPanel.Children().IndexOf(g_taskbarElement, index))
            g_trayPanel.Children().RemoveAt(index);
        if (g_insertedGridColumn) {
            auto grid = g_trayPanel.try_as<Grid>();
            if (grid && grid.ColumnDefinitions().Size() > 0) {
                const uint32_t column = static_cast<uint32_t>(g_insertedColumn);
                if (column < grid.ColumnDefinitions().Size())
                    grid.ColumnDefinitions().RemoveAt(column);
                for (uint32_t i = 0; i < grid.Children().Size(); ++i) {
                    auto child = grid.Children().GetAt(i).try_as<FrameworkElement>();
                    if (child && child != g_taskbarElement &&
                        Grid::GetColumn(child) > g_insertedColumn)
                        Grid::SetColumn(child, Grid::GetColumn(child) - 1);
                }
            }
        }
    } catch (...) {
        Wh_Log(L"XAML prototype: exception removing injected element");
    }
    g_trayPanel = nullptr;
    g_taskbarElement = nullptr;
    g_widgetButton=nullptr; g_toggleButton=nullptr; g_menuButton=nullptr;
    g_menuFlyout=nullptr; g_menuButton=nullptr; g_cancelOperationButton=nullptr;
    g_menuFlyoutOpen=false; g_menuFlyoutClosingFromArrow=false; g_menuProgrammaticHide=false;
    g_deviceRows=nullptr;
    g_widgetIcon=nullptr; g_widgetChevron=nullptr; g_menuStatus=nullptr; g_menuFooter=nullptr;
    g_insertedGridColumn = false;
    g_insertedColumn = -1;
}

void InjectOnTaskbarThread(void* parameter) {
    HWND taskbarWindow = reinterpret_cast<HWND>(parameter);
    if (g_unloading.load(std::memory_order_acquire) || !taskbarWindow || !IsWindow(taskbarWindow))
        return;
    try {
        auto root = GetTaskbarXamlRoot(taskbarWindow);
        auto rootContent = root ? root.Content().try_as<FrameworkElement>() : nullptr;
        auto trayElement = rootContent
            ? FindChildByName(rootContent, L"SystemTrayFrameGrid") : nullptr;
        auto panel = trayElement ? trayElement.try_as<Panel>() : nullptr;
        if (!panel) {
            Wh_Log(L"XAML prototype: SystemTrayFrameGrid was not found");
            return;
        }

        if (g_taskbarElement && g_taskbarWindow == taskbarWindow &&
            VisualTreeHelper::GetParent(g_taskbarElement) == panel) {
            g_widgetAttached.store(true, std::memory_order_release);
            return;
        }
        g_widgetAttached.store(false, std::memory_order_release);
        g_taskbarElement = nullptr;
        g_widgetButton=nullptr; g_toggleButton=nullptr; g_menuButton=nullptr;
        g_menuFlyout=nullptr; g_menuButton=nullptr; g_cancelOperationButton=nullptr;
        g_menuFlyoutOpen=false; g_menuFlyoutClosingFromArrow=false; g_menuProgrammaticHide=false;
        g_deviceRows=nullptr;
        g_widgetIcon=nullptr; g_widgetChevron=nullptr; g_menuStatus=nullptr; g_menuFooter=nullptr;
        g_trayPanel = nullptr;
        g_insertedGridColumn = false;

        const int position = kWidgetPosition;
        const wchar_t* anchorName = position == 0 ? L"NotifyIconStack" :
            position == 1 ? L"NotificationAreaIcons" :
            position == 2 ? L"NotificationCenterButton" : L"ShowDesktopStack";
        FrameworkElement anchorElement = FindChildByName(panel, anchorName);
        if (position == 2 && !anchorElement)
            anchorElement = FindChildByName(panel, L"ClockButton");
        FrameworkElement anchor = FindDirectChild(panel, anchorElement);
        if (!anchor && position != 0) {
            Wh_Log(L"Taskbar Bluetooth Audio: anchor %s for position %d missing; falling back before hidden icons",
                   anchorName, position + 1);
            anchor = FindDirectChild(panel,
                FindChildByName(panel, L"NotifyIconStack"));
        }
        auto item = BuildHeadphonesPrototype();
        if (auto stack = panel.try_as<StackPanel>()) {
            uint32_t index = 0;
            if (!anchor || !stack.Children().IndexOf(anchor, index))
                index = 0;
            stack.Children().InsertAt(index, item);
            Wh_Log(L"Taskbar Bluetooth Audio: inserted at widget position %d in StackPanel",
                   position + 1);
        } else if (auto grid = panel.try_as<Grid>()) {
            int column = anchor ? Grid::GetColumn(anchor) : 0;
            column = std::max(0, std::min(column,
                static_cast<int>(grid.ColumnDefinitions().Size())));
            InsertGridColumn(grid, column);
            Grid::SetColumn(item, column);
            grid.Children().Append(item);
            g_insertedGridColumn = true;
            g_insertedColumn = column;
            Wh_Log(L"Taskbar Bluetooth Audio: inserted at widget position %d in Grid column %d",
                   position + 1, column);
        } else {
            Wh_Log(L"XAML prototype: unsupported SystemTrayFrameGrid panel type");
            return;
        }
        g_taskbarWindow = taskbarWindow;
        g_trayPanel = panel;
        g_taskbarElement = item;
        item.UpdateLayout();
        panel.UpdateLayout();
        RefreshXamlUi();
        g_widgetAttached.store(true, std::memory_order_release);
    } catch (...) {
        Wh_Log(L"XAML prototype: exception during taskbar injection");
    }
}

unsigned int WINAPI TaskbarInjectionRetryWorker(void*) {
    for (int attempt = 0; attempt < kTaskbarInjectRetryAttempts; ++attempt) {
        if (g_unloading.load(std::memory_order_acquire) ||
            g_widgetAttached.load(std::memory_order_acquire)) {
            return 0;
        }
        if (g_taskbarInjectRetryStopEvent &&
            WaitForSingleObject(g_taskbarInjectRetryStopEvent,
                                kTaskbarInjectRetryIntervalMs) == WAIT_OBJECT_0) {
            return 0;
        }
        if (g_unloading.load(std::memory_order_acquire) ||
            g_widgetAttached.load(std::memory_order_acquire)) {
            return 0;
        }
        HWND taskbarWindow = FindPrimaryTaskbarWindow();
        if (taskbarWindow)
            RunFromWindowThread(taskbarWindow, InjectOnTaskbarThread, taskbarWindow);
    }

    if (!g_unloading.load(std::memory_order_acquire) &&
        !g_widgetAttached.load(std::memory_order_acquire)) {
        Wh_Log(L"Taskbar Bluetooth Audio: taskbar XAML was not ready after %d retries",
               kTaskbarInjectRetryAttempts);
    }
    return 0;
}

void WINAPI TrayUIStartTaskbarHook(void* thisPointer) {
    if (g_startTaskbarOriginal) g_startTaskbarOriginal(thisPointer);
    if (g_unloading.load(std::memory_order_acquire)) return;

    HWND taskbarWindow = FindTaskbarWindowForCurrentThread();
    if (!taskbarWindow) taskbarWindow = FindPrimaryTaskbarWindow();
    if (!taskbarWindow) {
        Wh_Log(L"XAML prototype: taskbar window not found after StartTaskbar");
        return;
    }

    // StartTaskbar rebuilds the XAML tree. Drop stale handles and attach to the
    // new tree after the original method returns, on this same UI thread.
    g_taskbarWindow = nullptr;
    g_trayPanel = nullptr;
    g_taskbarElement = nullptr;
    g_widgetAttached.store(false, std::memory_order_release);
    g_insertedGridColumn = false;
    g_insertedColumn = -1;
    InjectOnTaskbarThread(taskbarWindow);
}

bool HookTaskbarDllSymbols() {
    HMODULE taskbarDll = LoadLibraryExW(L"taskbar.dll", nullptr,
                                        LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!taskbarDll) return false;
    // taskbar.dll
    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &g_taskBandVftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &g_getTaskbarHost},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &g_secondaryTaskBandVftable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
         &g_getSecondaryTaskbarHost},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
         &g_taskbarHostFrameHeight},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
         &g_stdRefDecref},
        {{LR"(public: virtual void __cdecl TrayUI::StartTaskbar(void))"},
         &g_startTaskbarOriginal, TrayUIStartTaskbarHook},
    };
    return WindhawkUtils::HookSymbols(taskbarDll, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}

} // namespace

#if defined(BT_AUDIO_LEGACY_TOOL_MOD_ADAPTER)
#define Wh_ModInit TaskbarBluetoothAudio_XamlModInit
#define Wh_ModAfterInit TaskbarBluetoothAudio_XamlModAfterInit
#define Wh_ModUninit TaskbarBluetoothAudio_XamlModUninit
#endif

BOOL Wh_ModInit() {
    g_unloading.store(false, std::memory_order_release);
    g_quit.store(false, std::memory_order_release);
    if (!HookTaskbarDllSymbols()) {
        Wh_Log(L"XAML prototype: taskbar.dll symbols could not be hooked");
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    if (HWND taskbarWindow = FindPrimaryTaskbarWindow())
        RunFromWindowThread(taskbarWindow, InjectOnTaskbarThread, taskbarWindow);
    g_taskbarInjectRetryStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_taskbarInjectRetryStopEvent) {
        g_taskbarInjectRetryThread = reinterpret_cast<HANDLE>(
            _beginthreadex(nullptr, 0, TaskbarInjectionRetryWorker, nullptr, 0, nullptr));
        if (!g_taskbarInjectRetryThread) {
            CloseHandle(g_taskbarInjectRetryStopEvent);
            g_taskbarInjectRetryStopEvent = nullptr;
            Wh_Log(L"Taskbar Bluetooth Audio: couldn't start the taskbar XAML retry worker");
        }
    } else {
        Wh_Log(L"Taskbar Bluetooth Audio: couldn't create the taskbar XAML retry event");
    }
    g_actionEvent=CreateEventW(nullptr,TRUE,FALSE,nullptr);
    if(g_actionEvent) {
        g_workerThread=reinterpret_cast<HANDLE>(_beginthreadex(nullptr,0,BackendWorker,nullptr,0,nullptr));
        if(g_workerThread) QueueAction(L"list|");
    }
}

void Wh_ModUninit() {
    g_unloading.store(true, std::memory_order_release);
    g_quit.store(true, std::memory_order_release);
    if (g_taskbarInjectRetryStopEvent)
        SetEvent(g_taskbarInjectRetryStopEvent);
    if (g_taskbarInjectRetryThread) {
        WaitForSingleObject(g_taskbarInjectRetryThread, INFINITE);
        CloseHandle(g_taskbarInjectRetryThread);
        g_taskbarInjectRetryThread = nullptr;
    }
    if (g_taskbarInjectRetryStopEvent) {
        CloseHandle(g_taskbarInjectRetryStopEvent);
        g_taskbarInjectRetryStopEvent = nullptr;
    }
    if(g_actionEvent) SetEvent(g_actionEvent);
    if(g_workerThread) {
        // Do not let Windhawk unload this DLL while the worker can still call
        // into its code. The worker has bounded pipe reconnect waits and sees
        // g_quit between each request.
        WaitForSingleObject(g_workerThread,INFINITE);
        CloseHandle(g_workerThread); g_workerThread=nullptr;
    }
    if(g_actionEvent) { CloseHandle(g_actionEvent); g_actionEvent=nullptr; }
    if (g_taskbarWindow && IsWindow(g_taskbarWindow)) {
        RunFromWindowThread(g_taskbarWindow, RemoveInjectedElementOnThread, nullptr);
    } else {
        // If Explorer is already rebuilding or the taskbar vanished, don't
        // release XAML references from a foreign thread during DLL unload.
        winrt::detach_abi(g_taskbarElement);
        winrt::detach_abi(g_trayPanel);
    }
}

#if defined(BT_AUDIO_LEGACY_TOOL_MOD_ADAPTER)
#undef Wh_ModInit
#undef Wh_ModAfterInit
#undef Wh_ModUninit

namespace {

enum class LegacyModRole { Unknown, Launcher, DedicatedHost, Explorer };
LegacyModRole g_legacyModRole = LegacyModRole::Unknown;
HANDLE g_legacyToolMutex = nullptr;

bool LegacyIsProcessNamed(PCWSTR expected) {
    wchar_t path[MAX_PATH]{};
    const DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length >= ARRAYSIZE(path)) return false;
    const wchar_t* name = wcsrchr(path, L'\\');
    return _wcsicmp(name ? name + 1 : path, expected) == 0;
}

bool LegacyHasExcludedServiceArgument() {
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return true;
    bool excluded = false;
    for (int i = 1; i < argc; ++i) {
        if (!_wcsicmp(argv[i], L"-service") ||
            !_wcsicmp(argv[i], L"-service-start") ||
            !_wcsicmp(argv[i], L"-service-stop")) {
            excluded = true;
            break;
        }
    }
    LocalFree(argv);
    return excluded;
}

bool LegacyIsCurrentToolProcess() {
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return false;
    bool current = false;
    for (int i = 1; i + 1 < argc; ++i) {
        if (!_wcsicmp(argv[i], L"-tool-mod")) {
            current = !_wcsicmp(argv[i + 1], WH_MOD_ID);
            break;
        }
    }
    LocalFree(argv);
    return current;
}

bool LegacyHasToolProcessArgument() {
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return false;
    bool hasToolProcess = false;
    for (int i = 1; i < argc; ++i) {
        if (!_wcsicmp(argv[i], L"-tool-mod") ||
            !_wcsicmp(argv[i], L"-windhawk-tool-mod")) {
            hasToolProcess = true;
            break;
        }
    }
    LocalFree(argv);
    return hasToolProcess;
}

BOOL LegacyLaunchDedicatedProcess() {
    wchar_t path[MAX_PATH]{};
    const DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length >= ARRAYSIZE(path)) {
        Wh_Log(L"Legacy tool adapter: GetModuleFileName failed");
        return FALSE;
    }

    wchar_t commandLine[MAX_PATH + 64]{};
    if (swprintf_s(commandLine, ARRAYSIZE(commandLine),
                   L"\"%s\" -tool-mod \"%s\"", path, WH_MOD_ID) < 0) {
        Wh_Log(L"Legacy tool adapter: command line is too long");
        return FALSE;
    }

    HMODULE kernelModule = GetModuleHandleW(L"kernelbase.dll");
    if (!kernelModule) kernelModule = GetModuleHandleW(L"kernel32.dll");
    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES,
        BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW,
        LPPROCESS_INFORMATION, PHANDLE);
    auto createProcessInternal = kernelModule
        ? reinterpret_cast<CreateProcessInternalW_t>(
              GetProcAddress(kernelModule, "CreateProcessInternalW"))
        : nullptr;
    if (!createProcessInternal) {
        Wh_Log(L"Legacy tool adapter: CreateProcessInternalW unavailable");
        return FALSE;
    }

    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION process{};
    if (!createProcessInternal(nullptr, path, commandLine, nullptr, nullptr,
                               FALSE, NORMAL_PRIORITY_CLASS, nullptr, nullptr,
                               &startup, &process, nullptr)) {
        Wh_Log(L"Legacy tool adapter: CreateProcess failed");
        return FALSE;
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    Wh_Log(L"Legacy tool adapter: launched dedicated host");
    return TRUE;
}

void WINAPI LegacyEntryPointHook() {
    Wh_Log(L"Legacy tool adapter: dedicated host entry point returned");
    ExitThread(0);
}

BOOL LegacyStartDedicatedRole() {
    g_legacyToolMutex = CreateMutexW(nullptr, TRUE,
                                     L"windhawk-tool-mod_" WH_MOD_ID);
    const DWORD mutexError = GetLastError();
    if (!g_legacyToolMutex || mutexError == ERROR_ALREADY_EXISTS) {
        Wh_Log(L"Legacy tool adapter: host instance already exists or mutex failed");
        if (g_legacyToolMutex) CloseHandle(g_legacyToolMutex);
        g_legacyToolMutex = nullptr;
        return FALSE;
    }
    if (!WhTool_ModInit()) {
        CloseHandle(g_legacyToolMutex);
        g_legacyToolMutex = nullptr;
        return FALSE;
    }

    auto* dosHeader = reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandleW(nullptr));
    if (!dosHeader || dosHeader->e_magic != IMAGE_DOS_SIGNATURE) {
        WhTool_ModUninit();
        CloseHandle(g_legacyToolMutex);
        g_legacyToolMutex = nullptr;
        return FALSE;
    }
    auto* ntHeaders = reinterpret_cast<IMAGE_NT_HEADERS*>(
        reinterpret_cast<BYTE*>(dosHeader) + dosHeader->e_lfanew);
    void* entryPoint = reinterpret_cast<BYTE*>(dosHeader) +
                       ntHeaders->OptionalHeader.AddressOfEntryPoint;
    if (!Wh_SetFunctionHook(entryPoint,
                            reinterpret_cast<void*>(LegacyEntryPointHook),
                            nullptr)) {
        Wh_Log(L"Legacy tool adapter: entry point hook failed");
        WhTool_ModUninit();
        CloseHandle(g_legacyToolMutex);
        g_legacyToolMutex = nullptr;
        return FALSE;
    }
    g_legacyModRole = LegacyModRole::DedicatedHost;
    return TRUE;
}

}  // namespace

BOOL Wh_ModInit() {
    DWORD sessionId = 0;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0)
        return FALSE;

    if (LegacyIsProcessNamed(L"explorer.exe")) {
        g_legacyModRole = LegacyModRole::Explorer;
        return TaskbarBluetoothAudio_XamlModInit();
    }
    if (LegacyHasExcludedServiceArgument()) return FALSE;

    const bool isWindhawkApp = LegacyIsProcessNamed(L"windhawk.exe");
    const bool isWindhawkHost = LegacyIsProcessNamed(L"windhawk-mod.exe") ||
                                LegacyIsProcessNamed(L"windhawk-mod-uiaccess.exe") ||
                                LegacyIsProcessNamed(L"windhawk-mod-elevated.exe");
    if (LegacyIsCurrentToolProcess()) {
        return (isWindhawkApp || isWindhawkHost)
                   ? LegacyStartDedicatedRole()
                   : FALSE;
    }
    if (!isWindhawkApp || LegacyHasToolProcessArgument()) return FALSE;

    g_legacyModRole = LegacyModRole::Launcher;
    return TRUE;
}

void Wh_ModAfterInit() {
    switch (g_legacyModRole) {
        case LegacyModRole::Launcher:
            LegacyLaunchDedicatedProcess();
            break;
        case LegacyModRole::Explorer:
            TaskbarBluetoothAudio_XamlModAfterInit();
            break;
        default:
            break;
    }
}

void Wh_ModUninit() {
    switch (g_legacyModRole) {
        case LegacyModRole::DedicatedHost:
            WhTool_ModUninit();
            if (g_legacyToolMutex) CloseHandle(g_legacyToolMutex);
            ExitProcess(0);
        case LegacyModRole::Explorer:
            TaskbarBluetoothAudio_XamlModUninit();
            break;
        default:
            break;
    }
}
#endif

// BEGIN BACKEND AMALGAMATION IMPLEMENTATIONS


// Source: src/common.cpp

#line 1 "src/common.cpp"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <iomanip>
#include <sstream>

namespace btat {

std::wstring Utf8ToWide(const std::string& value) {
    if (value.empty()) {
        return {};
    }
    const int length = MultiByteToWideChar(CP_UTF8, 0, value.data(), static_cast<int>(value.size()), nullptr, 0);
    if (length <= 0) {
        return {};
    }
    std::wstring result(static_cast<size_t>(length), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, value.data(), static_cast<int>(value.size()), result.data(), length);
    return result;
}

std::string WideToUtf8(const std::wstring& value) {
    if (value.empty()) {
        return {};
    }
    const int length = WideCharToMultiByte(CP_UTF8, 0, value.data(), static_cast<int>(value.size()), nullptr, 0, nullptr, nullptr);
    if (length <= 0) {
        return {};
    }
    std::string result(static_cast<size_t>(length), '\0');
    WideCharToMultiByte(CP_UTF8, 0, value.data(), static_cast<int>(value.size()), result.data(), length, nullptr, nullptr);
    return result;
}

std::wstring ToUpperInvariant(std::wstring value) {
    std::transform(value.begin(), value.end(), value.begin(), [](wchar_t c) {
        return static_cast<wchar_t>(towupper(static_cast<wchar_t>(c)));
    });
    return value;
}

bool EqualsIgnoreCase(const std::wstring& lhs, const std::wstring& rhs) {
    return ToUpperInvariant(lhs) == ToUpperInvariant(rhs);
}

bool ContainsIgnoreCase(const std::wstring& haystack, const std::wstring& needle) {
    if (needle.empty()) {
        return true;
    }
    return ToUpperInvariant(haystack).find(ToUpperInvariant(needle)) != std::wstring::npos;
}

std::wstring NormalizeMac(std::wstring value) {
    std::wstring digits;
    for (const wchar_t c : value) {
        if (c >= L'0' && c <= L'9') {
            digits.push_back(c);
        } else if (c >= L'a' && c <= L'f') {
            digits.push_back(static_cast<wchar_t>(c - L'a' + L'A'));
        } else if (c >= L'A' && c <= L'F') {
            digits.push_back(c);
        } else if (c == L':' || c == L'-' || c == L' ' || c == L'\t') {
            continue;
        } else {
            return {};
        }
    }
    if (digits.size() != 12) {
        return {};
    }
    return digits;
}

std::wstring GuidToString(const GUID& guid) {
    wchar_t buffer[40] = {};
    swprintf(buffer, ARRAYSIZE(buffer), L"{%08lX-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}",
             static_cast<unsigned long>(guid.Data1), guid.Data2, guid.Data3,
             guid.Data4[0], guid.Data4[1], guid.Data4[2], guid.Data4[3],
             guid.Data4[4], guid.Data4[5], guid.Data4[6], guid.Data4[7]);
    return buffer;
}

std::wstring FormatHr(HRESULT hr) {
    wchar_t* message = nullptr;
    const DWORD flags = FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS;
    if (FormatMessageW(flags, nullptr, static_cast<DWORD>(hr), 0, reinterpret_cast<LPWSTR>(&message), 0, nullptr) != 0 && message) {
        std::wstring text(message);
        LocalFree(message);
        while (!text.empty() && (text.back() == L'\r' || text.back() == L'\n')) {
            text.pop_back();
        }
        wchar_t prefix[32] = {};
        swprintf(prefix, ARRAYSIZE(prefix), L"0x%08lX: ", static_cast<unsigned long>(hr));
        return prefix + text;
    }
    wchar_t buffer[32] = {};
    swprintf(buffer, ARRAYSIZE(buffer), L"0x%08lX", static_cast<unsigned long>(hr));
    return buffer;
}

std::wstring FormatWin32(DWORD error) {
    if (error == 0) {
        return L"0: no error";
    }
    wchar_t* message = nullptr;
    const DWORD flags = FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS;
    if (FormatMessageW(flags, nullptr, error, 0, reinterpret_cast<LPWSTR>(&message), 0, nullptr) != 0 && message) {
        std::wstring text(message);
        LocalFree(message);
        while (!text.empty() && (text.back() == L'\r' || text.back() == L'\n')) {
            text.pop_back();
        }
        wchar_t prefix[32] = {};
        swprintf(prefix, ARRAYSIZE(prefix), L"%lu: ", static_cast<unsigned long>(error));
        return prefix + text;
    }
    wchar_t buffer[32] = {};
    swprintf(buffer, ARRAYSIZE(buffer), L"%lu", static_cast<unsigned long>(error));
    return buffer;
}

std::wstring Trim(const std::wstring& value) {
    const auto first = value.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos) {
        return {};
    }
    const auto last = value.find_last_not_of(L" \t\r\n");
    return value.substr(first, last - first + 1);
}

}  // namespace btat

#line 1 "taskbar-bluetooth-audio-xaml.wh.cpp"


// Source: src/core_audio.cpp

#line 1 "src/core_audio.cpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <set>

#include <devicetopology.h>
#include <functiondiscoverykeys_devpkey.h>
#include <ks.h>
#include <propvarutil.h>

namespace btat {
namespace {

// Undocumented but stable across Windows 10/11. Verified against ToothTray,
// bluetooth-audio-switch and BTAudioSysTrayTool (see TECHNICAL_REPORT.md).
const GUID kKsPropertySetBtAudio = {
    0x7fa06c40, 0xb8f6, 0x4c7e, 0x85, 0x56, 0xe8, 0xc3, 0x3a, 0x12, 0xe5, 0x4d};

constexpr ULONG kOneShotReconnect = 0;
constexpr ULONG kOneShotDisconnect = 1;

// CLSID_CPolicyConfigClient / IPolicyConfig, as used by BTAudioSysTrayTool.
const GUID kClsidPolicyConfigClient = {
    0x870af99c, 0x171d, 0x4f9e, 0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9};
const GUID kIidPolicyConfig = {
    0xf8679f50, 0x850a, 0x41cf, 0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8};

// IPolicyConfig is undocumented. Calling SetDefaultEndpoint through a C++
// interface declaration crashed on the observed Windows 11 build, while a
// direct vtable call to slot 13 with a DWORD role works reliably. Keep the
// call at the raw ABI boundary and document the slot in the report.
using PolicySetDefaultEndpointFn = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR, ULONG);
constexpr int kPolicySetDefaultEndpointSlot = 13;

std::wstring PropertyString(IPropertyStore* store, const PROPERTYKEY& key) {
    PROPVARIANT value;
    PropVariantInit(&value);
    if (FAILED(store->GetValue(key, &value)) || value.vt != VT_LPWSTR || !value.pwszVal) {
        PropVariantClear(&value);
        return {};
    }
    std::wstring result(value.pwszVal);
    PropVariantClear(&value);
    return result;
}

bool PropertyGuid(IPropertyStore* store, const PROPERTYKEY& key, GUID& out) {
    PROPVARIANT value;
    PropVariantInit(&value);
    if (FAILED(store->GetValue(key, &value)) || value.vt != VT_CLSID || !value.puuid) {
        PropVariantClear(&value);
        return false;
    }
    out = *value.puuid;
    PropVariantClear(&value);
    return true;
}

bool IsBluetoothFilterId(const std::wstring& id) {
    return ContainsIgnoreCase(id, L"\\\\?\\bthenum") || ContainsIgnoreCase(id, L"\\\\?\\bthhfenum") ||
           ContainsIgnoreCase(id, L"\\?\\bthenum") || ContainsIgnoreCase(id, L"\\?\\bthhfenum");
}

HRESULT KsBtAudioProperty(IKsControl* ks, ULONG id, ULONG flags, void* data, ULONG dataLength) {
    if (!ks) {
        return E_POINTER;
    }
    KSPROPERTY property{};
    property.Set = kKsPropertySetBtAudio;
    property.Id = id;
    property.Flags = flags;

    ULONG bytesReturned = 0;
    return ks->KsProperty(&property, sizeof(property), data, dataLength, &bytesReturned);
}

}  // namespace

bool SupportsBtAudioPropertySet(IKsControl* ks) {
    BYTE buffer[64] = {};
    return SUCCEEDED(KsBtAudioProperty(ks, kOneShotReconnect, KSPROPERTY_TYPE_BASICSUPPORT, buffer, sizeof(buffer)));
}

HRESULT SendBtAudioOneShot(IKsControl* ks, ULONG propertyId) {
    return KsBtAudioProperty(ks, propertyId, KSPROPERTY_TYPE_GET, nullptr, 0);
}

HRESULT EnumerateAudioEndpoints(std::vector<AudioEndpointRecord>& out) {
    out.clear();
    Microsoft::WRL::ComPtr<IMMDeviceEnumerator> enumerator;
    HRESULT hr = CoCreateInstance(kLocalClsidMmDeviceEnumerator, nullptr, CLSCTX_ALL,
                                  kLocalIidMmDeviceEnumerator, &enumerator);
    if (FAILED(hr)) {
        return hr;
    }

    for (const EDataFlow flow : {eRender, eCapture}) {
        Microsoft::WRL::ComPtr<IMMDeviceCollection> collection;
        hr = enumerator->EnumAudioEndpoints(flow, DEVICE_STATEMASK_ALL, &collection);
        if (FAILED(hr)) {
            return hr;
        }
        UINT count = 0;
        hr = collection->GetCount(&count);
        if (FAILED(hr)) {
            return hr;
        }
        for (UINT i = 0; i < count; ++i) {
            Microsoft::WRL::ComPtr<IMMDevice> device;
            if (FAILED(collection->Item(i, &device))) {
                continue;
            }

            AudioEndpointRecord record;
            record.flow = flow;
            device->GetState(&record.state);

            LPWSTR id = nullptr;
            if (SUCCEEDED(device->GetId(&id)) && id) {
                record.id = id;
                CoTaskMemFree(id);
            }

            Microsoft::WRL::ComPtr<IPropertyStore> store;
            if (SUCCEEDED(device->OpenPropertyStore(STGM_READ, &store))) {
                record.friendlyName = PropertyString(store.Get(), PKEY_Device_FriendlyName);
                if (record.friendlyName.empty()) {
                    record.friendlyName = PropertyString(store.Get(), PKEY_DeviceInterface_FriendlyName);
                }
                record.hasContainerId = PropertyGuid(store.Get(), PKEY_Device_ContainerId, record.containerId);
            }

            std::vector<AudioFilterRecord> filters;
            PopulateFilters(enumerator.Get(), record, filters);
            record.bluetoothFilterFound = !filters.empty();

            out.push_back(std::move(record));
        }
    }
    return S_OK;
}

void PopulateFilters(IMMDeviceEnumerator* enumerator,
                     const AudioEndpointRecord& endpoint,
                     std::vector<AudioFilterRecord>& out) {
    if (!enumerator || endpoint.id.empty()) {
        return;
    }

    Microsoft::WRL::ComPtr<IMMDevice> endpointDevice;
    if (FAILED(enumerator->GetDevice(endpoint.id.c_str(), &endpointDevice))) {
        return;
    }

    std::set<std::wstring> seen;
    for (const auto& existing : out) {
        seen.insert(ToUpperInvariant(existing.deviceId));
    }

    Microsoft::WRL::ComPtr<IDeviceTopology> topology;
    if (SUCCEEDED(endpointDevice->Activate(kLocalIidDeviceTopology, CLSCTX_ALL, nullptr, &topology))) {
        UINT connectorCount = 0;
        if (SUCCEEDED(topology->GetConnectorCount(&connectorCount))) {
            for (UINT i = 0; i < connectorCount; ++i) {
                Microsoft::WRL::ComPtr<IConnector> connector;
                if (FAILED(topology->GetConnector(i, &connector))) {
                    continue;
                }
                LPWSTR connectedDeviceId = nullptr;
                if (FAILED(connector->GetDeviceIdConnectedTo(&connectedDeviceId)) || !connectedDeviceId) {
                    continue;
                }
                std::wstring filterId(connectedDeviceId);
                CoTaskMemFree(connectedDeviceId);

                if (!IsBluetoothFilterId(filterId) || !seen.insert(ToUpperInvariant(filterId)).second) {
                    continue;
                }

                Microsoft::WRL::ComPtr<IMMDevice> filterDevice;
                if (FAILED(enumerator->GetDevice(filterId.c_str(), &filterDevice))) {
                    continue;
                }
                Microsoft::WRL::ComPtr<IKsControl> ks;
                if (FAILED(filterDevice->Activate(kIidIKsControlLocal, CLSCTX_ALL, nullptr, &ks))) {
                    continue;
                }

                AudioFilterRecord filter;
                filter.deviceId = std::move(filterId);
                filter.btAudioSupported = SupportsBtAudioPropertySet(ks.Get());
                filter.ks = std::move(ks);
                out.push_back(std::move(filter));
            }
        }
    }

    // Some offload configurations connect HFP to a non-BTHENUM filter. Probing
    // IKsControl directly on the endpoint covers that case without assuming a
    // particular filter path.
    Microsoft::WRL::ComPtr<IKsControl> endpointKs;
    if (SUCCEEDED(endpointDevice->Activate(kIidIKsControlLocal, CLSCTX_ALL, nullptr, &endpointKs)) &&
        SupportsBtAudioPropertySet(endpointKs.Get())) {
        const std::wstring key = L"endpoint:" + ToUpperInvariant(endpoint.id);
        if (seen.insert(key).second) {
            AudioFilterRecord filter;
            filter.deviceId = std::move(key);
            filter.btAudioSupported = true;
            filter.ks = std::move(endpointKs);
            out.push_back(std::move(filter));
        }
    }
}

HRESULT GetDefaultRenderEndpointId(std::wstring& out) {
    out.clear();
    Microsoft::WRL::ComPtr<IMMDeviceEnumerator> enumerator;
    HRESULT hr = CoCreateInstance(kLocalClsidMmDeviceEnumerator, nullptr, CLSCTX_ALL,
                                  kLocalIidMmDeviceEnumerator, &enumerator);
    if (FAILED(hr)) {
        return hr;
    }
    Microsoft::WRL::ComPtr<IMMDevice> device;
    hr = enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, &device);
    if (FAILED(hr)) {
        return hr;
    }
    LPWSTR id = nullptr;
    hr = device->GetId(&id);
    if (FAILED(hr) || !id) {
        return FAILED(hr) ? hr : E_POINTER;
    }
    out = id;
    CoTaskMemFree(id);
    return S_OK;
}

HRESULT SetDefaultRenderEndpoint(const std::wstring& endpointId) {
    Microsoft::WRL::ComPtr<IUnknown> policy;
    HRESULT hr = CoCreateInstance(kClsidPolicyConfigClient, nullptr, CLSCTX_ALL,
                                  kIidPolicyConfig, &policy);
    if (FAILED(hr)) {
        return hr;
    }

    void** vtable = *reinterpret_cast<void***>(policy.Get());
    if (!vtable || !vtable[kPolicySetDefaultEndpointSlot]) {
        return E_NOINTERFACE;
    }
    const auto setDefault = reinterpret_cast<PolicySetDefaultEndpointFn>(
        vtable[kPolicySetDefaultEndpointSlot]);

    HRESULT firstFailure = S_OK;
    for (const ERole role : {eConsole, eMultimedia, eCommunications}) {
        const HRESULT roleHr = setDefault(policy.Get(), endpointId.c_str(),
                                          static_cast<ULONG>(role));
        if (FAILED(roleHr) && SUCCEEDED(firstFailure)) {
            firstFailure = roleHr;
        }
    }
    if (FAILED(firstFailure)) {
        return firstFailure;
    }

    std::wstring effective;
    hr = GetDefaultRenderEndpointId(effective);
    if (FAILED(hr)) {
        return hr;
    }
    if (!EqualsIgnoreCase(effective, endpointId)) {
        return E_FAIL;
    }
    return S_OK;
}

const wchar_t* DeviceStateToString(DWORD state) {
    switch (state) {
        case DEVICE_STATE_ACTIVE:
            return L"active";
        case DEVICE_STATE_DISABLED:
            return L"disabled";
        case DEVICE_STATE_NOTPRESENT:
            return L"not-present";
        case DEVICE_STATE_UNPLUGGED:
            return L"unplugged";
        default:
            return L"unknown";
    }
}

ULONG OneShotReconnectId() { return kOneShotReconnect; }
ULONG OneShotDisconnectId() { return kOneShotDisconnect; }

}  // namespace btat

#line 1 "taskbar-bluetooth-audio-xaml.wh.cpp"


// Source: src/bluetooth_devices.cpp

#line 1 "src/bluetooth_devices.cpp"

#include <algorithm>
#include <cstdio>
#include <map>
#include <set>

#include <cfgmgr32.h>
#include <functiondiscoverykeys_devpkey.h>
#include <mmdeviceapi.h>
#include <stringapiset.h>

namespace btat {
namespace {

// Layout from the Windows SDK bluetoothapis.h. MinGW does not ship that header,
// so the two structures used by the enumeration API are declared locally.
struct BluetoothAddress {
    union {
        ULONGLONG ullLong;
        BYTE rgBytes[6];
    };
};

struct BluetoothDeviceInfo {
    DWORD dwSize;
    BluetoothAddress Address;
    ULONG ulClassofDevice;
    BOOL fConnected;
    BOOL fRemembered;
    BOOL fAuthenticated;
    SYSTEMTIME stLastSeen;
    SYSTEMTIME stLastUsed;
    WCHAR szName[248];
};

struct BluetoothDeviceSearchParams {
    DWORD dwSize;
    BOOL fReturnAuthenticated;
    BOOL fReturnRemembered;
    BOOL fReturnUnknown;
    BOOL fReturnConnected;
    BOOL fIssueInquiry;
    UCHAR cTimeoutMultiplier;
    HANDLE hRadio;
};

using FindFirstDeviceFn = HANDLE(WINAPI*)(const BluetoothDeviceSearchParams*, BluetoothDeviceInfo*);
using FindNextDeviceFn = BOOL(WINAPI*)(HANDLE, BluetoothDeviceInfo*);
using FindDeviceCloseFn = BOOL(WINAPI*)(HANDLE);

// DEVPROPKEY for the percentage published by the BR/EDR Hands-Free profile node.
// {104EA319-6EE2-4701-BD47-8DDBF425BBE5} pid 2, DEVPROP_TYPE_BYTE.
const DEVPROPKEY kBluetoothBatteryLevel = {
    {0x104ea319, 0x6ee2, 0x4701, {0xbd, 0x47, 0x8d, 0xdb, 0xf4, 0x25, 0xbb, 0xe5}}, 2};
// Same GUID, pid 7, DEVPROP_TYPE_FILETIME: last time Windows updated the level.
const DEVPROPKEY kBluetoothBatteryUpdated = {
    {0x104ea319, 0x6ee2, 0x4701, {0xbd, 0x47, 0x8d, 0xdb, 0xf4, 0x25, 0xbb, 0xe5}}, 7};
// {2BD67D8B-8BEB-48D5-87E0-6CDA3428040A} pid 1, DEVPROP_TYPE_STRING.
const DEVPROPKEY kBluetoothDeviceAddress = {
    {0x2bd67d8b, 0x8beb, 0x48d5, {0x87, 0xe0, 0x6c, 0xda, 0x34, 0x28, 0x04, 0x0a}}, 1};
// Same values as PKEY_Device_ContainerId / PKEY_Device_FriendlyName, expressed
// as DEVPROPKEY for CM_Get_DevNode_PropertyW.
const DEVPROPKEY kDevpkeyDeviceContainerId = {
    {0x8c7ed206, 0x3f8a, 0x4827, {0xb3, 0xab, 0xae, 0x9e, 0x1f, 0xae, 0xfc, 0x6c}}, 2};
const DEVPROPKEY kDevpkeyDeviceFriendlyName = {
    {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};

struct PnpNode {
    std::wstring instanceId;
    std::wstring mac;
    GUID containerId = GUID_NULL;
    bool hasContainerId = false;
    std::optional<std::uint8_t> battery;
    std::wstring batteryInstanceId;
    FILETIME batteryTime = {};
    bool hasBatteryTime = false;
    std::wstring friendlyName;
};

// A connected headset can keep publishing an old level for a long time. Treat
// readings older than 15 minutes as stale instead of presenting them as live.
constexpr ULONGLONG kMaxBatteryAge100ns = 15ULL * 60ULL * 10000000ULL;

bool BatteryReadingIsFresh(const PnpNode& node) {
    if (!node.hasBatteryTime) {
        return true;
    }
    FILETIME nowFt = {};
    GetSystemTimeAsFileTime(&nowFt);
    ULARGE_INTEGER now = {};
    now.LowPart = nowFt.dwLowDateTime;
    now.HighPart = nowFt.dwHighDateTime;
    ULARGE_INTEGER then = {};
    then.LowPart = node.batteryTime.dwLowDateTime;
    then.HighPart = node.batteryTime.dwHighDateTime;
    return now.QuadPart >= then.QuadPart && now.QuadPart - then.QuadPart <= kMaxBatteryAge100ns;
}

std::wstring MacFromAddress(const BluetoothAddress& address) {
    wchar_t buffer[13] = {};
    swprintf(buffer, ARRAYSIZE(buffer), L"%02X%02X%02X%02X%02X%02X",
             address.rgBytes[5], address.rgBytes[4], address.rgBytes[3],
             address.rgBytes[2], address.rgBytes[1], address.rgBytes[0]);
    return buffer;
}

template <typename T>
bool ReadFixedProperty(DEVINST devInst, const DEVPROPKEY& key, DEVPROPTYPE expectedType, T& out) {
    DEVPROPTYPE type = DEVPROP_TYPE_EMPTY;
    ULONG size = sizeof(out);
    const CONFIGRET status = CM_Get_DevNode_PropertyW(devInst, &key, &type, reinterpret_cast<PBYTE>(&out), &size, 0);
    if (status != CR_SUCCESS || type != expectedType || size != sizeof(out)) {
        return false;
    }
    return true;
}

std::wstring ReadStringProperty(DEVINST devInst, const DEVPROPKEY& key) {
    DEVPROPTYPE type = DEVPROP_TYPE_EMPTY;
    ULONG size = 0;
    CONFIGRET status = CM_Get_DevNode_PropertyW(devInst, &key, &type, nullptr, &size, 0);
    if (status != CR_BUFFER_SMALL || type != DEVPROP_TYPE_STRING || size == 0 || size > 4096) {
        return {};
    }
    std::wstring buffer(size / sizeof(wchar_t), L'\0');
    status = CM_Get_DevNode_PropertyW(devInst, &key, &type, reinterpret_cast<PBYTE>(buffer.data()), &size, 0);
    if (status != CR_SUCCESS || type != DEVPROP_TYPE_STRING) {
        return {};
    }
    if (!buffer.empty() && buffer.back() == L'\0') {
        buffer.pop_back();
    }
    return buffer;
}

std::wstring FormatUtc(const FILETIME& ft) {
    SYSTEMTIME st = {};
    if (!FileTimeToSystemTime(&ft, &st)) {
        return {};
    }
    wchar_t buffer[32] = {};
    swprintf(buffer, ARRAYSIZE(buffer), L"%04d-%02d-%02dT%02d:%02d:%02dZ",
             st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    return buffer;
}

std::vector<PnpNode> EnumeratePnpNodes() {
    std::vector<PnpNode> nodes;
    ULONG listSize = 0;
    if (CM_Get_Device_ID_List_SizeW(&listSize, nullptr, CM_GETIDLIST_FILTER_PRESENT) != CR_SUCCESS || listSize == 0) {
        return nodes;
    }

    std::vector<wchar_t> idList(listSize, L'\0');
    if (CM_Get_Device_ID_ListW(nullptr, idList.data(), listSize, CM_GETIDLIST_FILTER_PRESENT) != CR_SUCCESS) {
        return nodes;
    }

    for (const wchar_t* id = idList.data(); *id; id += wcslen(id) + 1) {
        const std::wstring instanceId(id);
        if (!ContainsIgnoreCase(instanceId, L"bthenum") && !ContainsIgnoreCase(instanceId, L"bthle")) {
            continue;
        }

        DEVINST devInst = 0;
        if (CM_Locate_DevNodeW(&devInst, const_cast<wchar_t*>(id), CM_LOCATE_DEVNODE_NORMAL) != CR_SUCCESS) {
            continue;
        }

        PnpNode node;
        node.instanceId = instanceId;
        node.mac = NormalizeMac(ReadStringProperty(devInst, kBluetoothDeviceAddress));
        node.hasContainerId = ReadFixedProperty(devInst, kDevpkeyDeviceContainerId, DEVPROP_TYPE_GUID, node.containerId);
        node.friendlyName = ReadStringProperty(devInst, kDevpkeyDeviceFriendlyName);

        std::uint8_t level = 0;
        if (ReadFixedProperty(devInst, kBluetoothBatteryLevel, DEVPROP_TYPE_BYTE, level) && level > 0 && level <= 100) {
            node.battery = level;
            node.batteryInstanceId = instanceId;
            node.hasBatteryTime = ReadFixedProperty(devInst, kBluetoothBatteryUpdated, DEVPROP_TYPE_FILETIME, node.batteryTime);
        }
        nodes.push_back(std::move(node));
    }
    return nodes;
}

void EnumeratePairedClassic(std::vector<BluetoothDeviceRecord>& out, std::vector<std::wstring>& warnings) {
    HMODULE library = LoadLibraryW(L"BluetoothAPIs.dll");
    if (!library) {
        library = LoadLibraryW(L"bthprops.cpl");
    }
    if (!library) {
        warnings.push_back(L"BluetoothFindFirstDevice unavailable: " + FormatWin32(GetLastError()));
        return;
    }

    auto findFirst = reinterpret_cast<FindFirstDeviceFn>(GetProcAddress(library, "BluetoothFindFirstDevice"));
    auto findNext = reinterpret_cast<FindNextDeviceFn>(GetProcAddress(library, "BluetoothFindNextDevice"));
    auto closeFind = reinterpret_cast<FindDeviceCloseFn>(GetProcAddress(library, "BluetoothFindDeviceClose"));
    if (!findFirst || !findNext || !closeFind) {
        warnings.push_back(L"Bluetooth enumeration entry points missing from BluetoothAPIs.dll");
        FreeLibrary(library);
        return;
    }

    BluetoothDeviceSearchParams params = {};
    params.dwSize = sizeof(params);
    params.fReturnAuthenticated = TRUE;
    params.fReturnRemembered = TRUE;
    params.fReturnUnknown = FALSE;
    params.fReturnConnected = TRUE;
    params.fIssueInquiry = FALSE;       // never trigger discovery
    params.cTimeoutMultiplier = 0;

    BluetoothDeviceInfo info = {};
    info.dwSize = sizeof(info);
    const HANDLE find = findFirst(&params, &info);
    if (!find) {
        const DWORD error = GetLastError();
        if (error != ERROR_NO_MORE_ITEMS) {
            warnings.push_back(L"BluetoothFindFirstDevice: " + FormatWin32(error));
        }
        FreeLibrary(library);
        return;
    }

    do {
        if (!info.fRemembered && !info.fAuthenticated) {
            continue;
        }
        BluetoothDeviceRecord device;
        device.mac = MacFromAddress(info.Address);
        device.id = device.mac;
        device.name = info.szName[0] ? Trim(info.szName) : device.mac;
        device.paired = true;
        device.connected = info.fConnected != FALSE;
        device.connectionSource = device.connected ? ConnectionSource::BluetoothApi : ConnectionSource::None;
        out.push_back(std::move(device));
    } while (findNext(find, &info));

    closeFind(find);
    FreeLibrary(library);
}

BluetoothDeviceRecord* FindByContainer(std::vector<BluetoothDeviceRecord>& devices, const GUID& containerId) {
    for (auto& device : devices) {
        if (device.hasContainerId && IsEqualGUID(device.containerId, containerId)) {
            return &device;
        }
    }
    return nullptr;
}

BluetoothDeviceRecord* FindByMac(std::vector<BluetoothDeviceRecord>& devices, const std::wstring& mac) {
    if (mac.empty()) {
        return nullptr;
    }
    for (auto& device : devices) {
        if (device.mac == mac) {
            return &device;
        }
    }
    return nullptr;
}

}  // namespace

std::wstring ConnectionSourceToString(ConnectionSource source) {
    switch (source) {
        case ConnectionSource::BluetoothApi:
            return L"Bluetooth API";
        case ConnectionSource::AudioEndpoint:
            return L"audio endpoint state";
        case ConnectionSource::Both:
            return L"Bluetooth API + audio endpoint state";
        case ConnectionSource::None:
        default:
            return L"unknown";
    }
}

HRESULT BuildDeviceInventory(DeviceInventory& out) {
    out = {};
    std::vector<AudioEndpointRecord> endpoints;
    const HRESULT audioHr = EnumerateAudioEndpoints(endpoints);
    if (FAILED(audioHr)) {
        return audioHr;
    }

    const std::vector<PnpNode> nodes = EnumeratePnpNodes();
    EnumeratePairedClassic(out.devices, out.warnings);

    // Attach container ids and names from the PnP tree to the paired records.
    for (auto& device : out.devices) {
        for (const auto& node : nodes) {
            if (node.mac != device.mac) {
                continue;
            }
            if (node.hasContainerId) {
                device.containerId = node.containerId;
                device.hasContainerId = true;
            }
            if (device.name.empty() || ContainsIgnoreCase(device.name, device.mac)) {
                device.name = node.friendlyName.empty() ? device.name : node.friendlyName;
            }
            break;
        }
    }

    // A paired 2.1 speaker/headset with an audio filter but no BR/EDR record is
    // still useful; PnP nodes give it a stable container id and MAC.
    for (const auto& node : nodes) {
        if (node.mac.empty() || FindByMac(out.devices, node.mac)) {
            continue;
        }
        BluetoothDeviceRecord device;
        device.mac = node.mac;
        device.id = node.mac;
        device.name = node.friendlyName.empty() ? node.mac : node.friendlyName;
        device.paired = true;
        device.containerId = node.containerId;
        device.hasContainerId = node.hasContainerId;
        out.devices.push_back(std::move(device));
    }

    Microsoft::WRL::ComPtr<IMMDeviceEnumerator> enumerator;
    if (FAILED(CoCreateInstance(kLocalClsidMmDeviceEnumerator, nullptr, CLSCTX_ALL,
                                kLocalIidMmDeviceEnumerator, &enumerator))) {
        out.warnings.push_back(L"Could not open Core Audio enumerator for IKsControl collection");
    }

    for (const auto& endpoint : endpoints) {
        BluetoothDeviceRecord* device = nullptr;
        if (endpoint.hasContainerId) {
            device = FindByContainer(out.devices, endpoint.containerId);
        }
        if (!device && endpoint.bluetoothFilterFound) {
            // Fall back to a name token shared with a paired device.
            for (auto& candidate : out.devices) {
                if (!candidate.name.empty() && ContainsIgnoreCase(endpoint.friendlyName, candidate.name)) {
                    device = &candidate;
                    break;
                }
            }
        }
        if (!device && endpoint.bluetoothFilterFound) {
            BluetoothDeviceRecord created;
            created.id = endpoint.hasContainerId ? GuidToString(endpoint.containerId) : endpoint.id;
            created.name = endpoint.friendlyName;
            created.containerId = endpoint.containerId;
            created.hasContainerId = endpoint.hasContainerId;
            created.paired = true;
            out.devices.push_back(std::move(created));
            device = &out.devices.back();
        }
        if (!device) {
            continue;
        }

        device->audioCapable = true;
        device->endpoints.push_back(endpoint);
        if (enumerator) {
            std::vector<AudioFilterRecord> filters;
            PopulateFilters(enumerator.Get(), endpoint, filters);
            std::set<std::wstring> seen;
            for (const auto& filter : device->filters) {
                seen.insert(ToUpperInvariant(filter.deviceId));
            }
            for (auto& filter : filters) {
                if (seen.insert(ToUpperInvariant(filter.deviceId)).second) {
                    device->filters.push_back(std::move(filter));
                }
            }
        }

        if (endpoint.state == DEVICE_STATE_ACTIVE) {
            if (device->connected) {
                device->connectionSource = ConnectionSource::Both;
            } else {
                device->connected = true;
                device->connectionSource = ConnectionSource::AudioEndpoint;
            }
        }
    }

    // Battery comes only from real Windows properties. A disconnected BR/EDR
    // headset keeps the last value in the devnode, so never report it as live.
    for (auto& device : out.devices) {
        if (!device.connected) {
            continue;
        }
        const PnpNode* best = nullptr;
        for (const auto& node : nodes) {
            if (!node.battery.has_value() || !BatteryReadingIsFresh(node)) {
                continue;
            }
            const bool containerMatch = device.hasContainerId && node.hasContainerId &&
                                        IsEqualGUID(device.containerId, node.containerId);
            const bool macMatch = !device.mac.empty() && node.mac == device.mac;
            if (!containerMatch && !macMatch) {
                continue;
            }
            if (!best || *node.battery > *best->battery) {
                best = &node;
            }
        }
        if (best) {
            BatteryReading reading;
            reading.percent = *best->battery;
            reading.source = L"DEVPKEY_Bluetooth_BatteryLevel (BR/EDR HFP devnode)";
            reading.instanceId = best->batteryInstanceId;
            if (best->hasBatteryTime) {
                reading.updatedUtc = FormatUtc(best->batteryTime);
            }
            device.battery = std::move(reading);
        }
    }

    // A device created only from an endpoint may have got its container from
    // the endpoint rather than from PnP; keep endpoint ids addressable.
    for (auto& device : out.devices) {
        if (device.id.empty()) {
            device.id = device.hasContainerId ? GuidToString(device.containerId) : device.name;
        }
    }

    return S_OK;
}

const BluetoothDeviceRecord* FindDevice(const DeviceInventory& inventory, const std::wstring& query) {
    if (query.empty()) {
        return nullptr;
    }

    const std::wstring mac = NormalizeMac(query);
    if (!mac.empty()) {
        for (const auto& device : inventory.devices) {
            if (device.mac == mac || device.id == mac) {
                return &device;
            }
        }
    }

    GUID container = GUID_NULL;
    if (SUCCEEDED(CLSIDFromString(query.c_str(), &container))) {
        for (const auto& device : inventory.devices) {
            if (device.hasContainerId && IsEqualGUID(device.containerId, container)) {
                return &device;
            }
        }
    }

    for (const auto& device : inventory.devices) {
        if (EqualsIgnoreCase(device.id, query) || EqualsIgnoreCase(device.name, query)) {
            return &device;
        }
    }
    for (const auto& device : inventory.devices) {
        if (ContainsIgnoreCase(device.name, query)) {
            return &device;
        }
        for (const auto& endpoint : device.endpoints) {
            if (EqualsIgnoreCase(endpoint.id, query) || ContainsIgnoreCase(endpoint.friendlyName, query)) {
                return &device;
            }
        }
    }
    return nullptr;
}

}  // namespace btat

#line 1 "taskbar-bluetooth-audio-xaml.wh.cpp"


// Source: src/commands.cpp

#line 1 "src/commands.cpp"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <functional>
#include <iostream>
#include <mutex>
#include <string>
#include <vector>

namespace btat {
namespace {

std::atomic<bool> g_cancelRequested{false};
std::atomic<bool> g_interruptible{true};
ProgressCallback g_progressCallback;

void ReportProgress(const std::wstring& phase, int attempt = 0) {
    if (g_progressCallback) {
        g_progressCallback(phase, attempt);
    }
}

constexpr DWORD kOneShotTimeoutMs = 15000;
constexpr DWORD kStatePollTimeoutMs = 4000;
constexpr DWORD kRetryDelayMs = 5000;
constexpr int kMaxConnectAttempts = 5;   // initial send + 4 retries (~40 s normally)
constexpr int kMaxDisconnectAttempts = 2;

thread_local std::wstring* t_outputBuffer = nullptr;

struct OneShotContext {
    std::vector<Microsoft::WRL::ComPtr<IKsControl>> controls;
    ULONG propertyId = 0;
    volatile LONG completed = 0;
    HRESULT hr = E_FAIL;
    int attempted = 0;
    int succeeded = 0;
};

struct OrphanedOneShotWorker {
    HANDLE thread = nullptr;
    OneShotContext* context = nullptr;
};

std::mutex g_orphanedOneShotWorkersMutex;
std::vector<OrphanedOneShotWorker> g_orphanedOneShotWorkers;

void ReapCompletedOneShotWorkers() {
    std::lock_guard<std::mutex> lock(g_orphanedOneShotWorkersMutex);
    auto it = g_orphanedOneShotWorkers.begin();
    while (it != g_orphanedOneShotWorkers.end()) {
        if (WaitForSingleObject(it->thread, 0) == WAIT_OBJECT_0) {
            CloseHandle(it->thread);
            delete it->context;
            it = g_orphanedOneShotWorkers.erase(it);
        } else {
            ++it;
        }
    }
}

void RetainOneShotWorker(HANDLE thread, OneShotContext* context) {
    try {
        std::lock_guard<std::mutex> lock(g_orphanedOneShotWorkersMutex);
        g_orphanedOneShotWorkers.push_back({thread, context});
    } catch (...) {
        // Preserve module safety even if bookkeeping allocation fails.
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
        delete context;
    }
}

void PrintLine(const std::wstring& text) {
    if (t_outputBuffer) {
        *t_outputBuffer += text;
        t_outputBuffer->push_back(L'\n');
        return;
    }
    std::cout << WideToUtf8(text) << '\n';
}

std::wstring JsonEscape(const std::wstring& value) {
    std::wstring result;
    for (const wchar_t c : value) {
        switch (c) {
            case L'\\': result += L"\\\\"; break;
            case L'"': result += L"\\\""; break;
            case L'\n': result += L"\\n"; break;
            case L'\r': result += L"\\r"; break;
            case L'\t': result += L"\\t"; break;
            default: result.push_back(c); break;
        }
    }
    return result;
}

std::wstring BoolText(bool value) { return value ? L"yes" : L"no"; }

std::wstring BatteryText(const BluetoothDeviceRecord& device) {
    if (!device.battery) {
        return device.connected ? L"unavailable (no real property published)" : L"unavailable (device disconnected)";
    }
    wchar_t buffer[16] = {};
    swprintf(buffer, ARRAYSIZE(buffer), L"%u%%", static_cast<unsigned>(device.battery->percent));
    return buffer;
}

std::wstring EndpointList(const BluetoothDeviceRecord& device) {
    if (device.endpoints.empty()) {
        return L"-";
    }
    std::wstring result;
    for (const auto& endpoint : device.endpoints) {
        if (!result.empty()) {
            result += L", ";
        }
        wchar_t marker[8] = {};
        swprintf(marker, ARRAYSIZE(marker), L"%c:", endpoint.flow == eRender ? L'R' : L'C');
        result += marker;
        result += DeviceStateToString(endpoint.state);
    }
    return result;
}

std::wstring DeviceToJson(const BluetoothDeviceRecord& device,
                          const std::wstring& defaultEndpointId) {
    bool renderActive = false;
    bool isDefault = false;
    for (const auto& endpoint : device.endpoints) {
        if (endpoint.flow != eRender) {
            continue;
        }
        if (endpoint.state == DEVICE_STATE_ACTIVE) {
            renderActive = true;
        }
        if (!defaultEndpointId.empty() && endpoint.id == defaultEndpointId) {
            isDefault = true;
        }
    }

    std::wstring json = L"{";
    json += L"\"id\":\"" + JsonEscape(device.id) + L"\",";
    json += L"\"mac\":\"" + JsonEscape(device.mac) + L"\",";
    json += L"\"name\":\"" + JsonEscape(device.name) + L"\",";
    json += L"\"containerId\":\"" + JsonEscape(device.hasContainerId ? GuidToString(device.containerId) : L"") + L"\",";
    json += L"\"paired\":" + std::wstring(device.paired ? L"true" : L"false") + L",";
    json += L"\"connected\":" + std::wstring(device.connected ? L"true" : L"false") + L",";
    json += L"\"renderActive\":" + std::wstring(renderActive ? L"true" : L"false") + L",";
    json += L"\"defaultOut\":" + std::wstring(isDefault ? L"true" : L"false") + L",";
    json += L"\"connectionSource\":\"" + JsonEscape(ConnectionSourceToString(device.connectionSource)) + L"\",";
    json += L"\"audioCapable\":" + std::wstring(device.audioCapable ? L"true" : L"false") + L",";
    json += L"\"battery\":";
    json += device.battery ? std::to_wstring(device.battery->percent) : L"null";
    json += L",\"batterySource\":\"" + JsonEscape(device.battery ? device.battery->source : L"") + L"\",";
    json += L"\"batteryUpdatedUtc\":\"" + JsonEscape(device.battery ? device.battery->updatedUtc : L"") + L"\",";
    json += L"\"filterCount\":" + std::to_wstring(device.filters.size()) + L",";
    json += L"\"endpoints\":[";
    bool first = true;
    for (const auto& endpoint : device.endpoints) {
        if (!first) {
            json += L",";
        }
        first = false;
        json += L"{\"id\":\"" + JsonEscape(endpoint.id) + L"\",\"name\":\"" +
                JsonEscape(endpoint.friendlyName) + L"\",\"flow\":\"" +
                (endpoint.flow == eRender ? L"render" : L"capture") + L"\",\"state\":\"" +
                DeviceStateToString(endpoint.state) + L"\"}";
    }
    json += L"]}";
    return json;
}

DWORD WINAPI OneShotThread(LPVOID parameter) {
    auto* context = static_cast<OneShotContext*>(parameter);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    for (const auto& control : context->controls) {
        if (IsCancellationRequested()) {
            break;
        }
        ++context->attempted;
        g_interruptible.store(false);
        ReportProgress(L"ks-send", 0);
        const HRESULT hr = SendBtAudioOneShot(control.Get(), context->propertyId);
        g_interruptible.store(true);
        context->hr = hr;
        if (SUCCEEDED(hr)) {
            ++context->succeeded;
        }
    }
    CoUninitialize();
    InterlockedExchange(&context->completed, 1);
    return 0;
}

bool AudioStateMatches(const BluetoothDeviceRecord& device, bool desired) {
    if (device.connected != desired) {
        return false;
    }
    bool hasRender = false;
    bool renderActive = false;
    for (const auto& endpoint : device.endpoints) {
        if (endpoint.flow != eRender) {
            continue;
        }
        hasRender = true;
        if (endpoint.state == DEVICE_STATE_ACTIVE) {
            renderActive = true;
        }
    }
    // A Bluetooth link without an active render endpoint is not a successful
    // audio connection. Devices without render endpoints fall back to the
    // Bluetooth link state alone.
    return desired ? (!hasRender || renderActive) : !renderActive;
}

bool SleepCancelable(DWORD milliseconds) {
    const DWORD start = GetTickCount();
    while (!IsCancellationRequested() && GetTickCount() - start < milliseconds) {
        Sleep(50);
    }
    return !IsCancellationRequested();
}

bool WaitForConnectionState(const std::wstring& id, bool desired, DWORD timeoutMs) {
    const DWORD start = GetTickCount();
    do {
        if (IsCancellationRequested()) {
            return false;
        }
        DeviceInventory inventory;
        if (SUCCEEDED(BuildDeviceInventory(inventory))) {
            const BluetoothDeviceRecord* device = FindDevice(inventory, id);
            if (!device) {
                if (!desired) {
                    return true;
                }
            } else if (AudioStateMatches(*device, desired)) {
                return true;
            }
        }
        if (!SleepCancelable(250)) {
            return false;
        }
    } while (GetTickCount() - start < timeoutMs);
    return false;
}

int ExecuteOneShot(const std::wstring& query, bool connect) {
    ReapCompletedOneShotWorkers();
    DeviceInventory inventory;
    if (FAILED(BuildDeviceInventory(inventory))) {
        PrintLine(L"error: no se pudo construir el inventario de dispositivos");
        return 4;
    }
    const BluetoothDeviceRecord* device = FindDevice(inventory, query);
    if (!device) {
        PrintLine(L"error: dispositivo no encontrado: " + query);
        return 2;
    }
    if (device->filters.empty()) {
        PrintLine(L"error: no se encontró ningún filtro KS de audio Bluetooth para " + device->id);
        return 4;
    }

    std::vector<Microsoft::WRL::ComPtr<IKsControl>> controls;
    for (const auto& filter : device->filters) {
        if (filter.ks) {
            controls.push_back(filter.ks);
        }
    }
    if (controls.empty()) {
        PrintLine(L"error: los filtros no exponen IKsControl");
        return 4;
    }

    PrintLine(L"operación: " + std::wstring(connect ? L"conectar" : L"desconectar") + L" " + device->id +
              L" (" + device->name + L"), filtros=" + std::to_wstring(controls.size()));

    const int maxAttempts = connect ? kMaxConnectAttempts : kMaxDisconnectAttempts;
    const std::wstring stateId = device->mac.empty() ? device->id : device->mac;
    bool stateReached = false;
    ReportProgress(L"starting", 0);

    for (int attempt = 1; attempt <= maxAttempts; ++attempt) {
        if (IsCancellationRequested()) {
            ReportProgress(L"canceling", attempt);
            PrintLine(L"operación cancelada antes del intento " + std::to_wstring(attempt));
            return 5;
        }
        auto context = new OneShotContext();
        context->propertyId = connect ? OneShotReconnectId() : OneShotDisconnectId();
        context->controls = controls;

        const HANDLE thread = CreateThread(nullptr, 0, OneShotThread, context, 0, nullptr);
        if (!thread) {
            delete context;
            PrintLine(L"error: CreateThread falló: " + FormatWin32(GetLastError()));
            return 4;
        }

        const DWORD wait = WaitForSingleObject(thread, kOneShotTimeoutMs);
        if (wait == WAIT_TIMEOUT) {
            // Keep the handle and context until the worker finishes. The CLI
            // process still exits as before, while the persistent server joins
            // this worker during managed shutdown.
            RetainOneShotWorker(thread, context);
            PrintLine(L"error: timeout después de " + std::to_wstring(kOneShotTimeoutMs) +
                      L" ms; el dispositivo puede estar fuera de alcance o apagado");
            return 4;
        }
        if (wait != WAIT_OBJECT_0) {
            RetainOneShotWorker(thread, context);
            PrintLine(L"error: no se pudo esperar el hilo de operación: " +
                      FormatWin32(GetLastError()));
            return 4;
        }
        CloseHandle(thread);

        if (context->succeeded == 0) {
            PrintLine(L"error: ningún filtro aceptó la propiedad KS; último HRESULT=" +
                      FormatHr(context->hr));
            delete context;
            return 4;
        }

        if (attempt == 1) {
            PrintLine(L"propiedad KS aceptada por " + std::to_wstring(context->succeeded) + L"/" +
                      std::to_wstring(context->attempted) + L" filtros");
        } else {
            PrintLine(L"reintento " + std::to_wstring(attempt) + L" aceptado por " +
                      std::to_wstring(context->succeeded) + L"/" +
                      std::to_wstring(context->attempted) + L" filtros");
        }
        delete context;

        ReportProgress(L"verifying", attempt);
        stateReached = WaitForConnectionState(stateId, connect, kStatePollTimeoutMs);
        if (stateReached) {
            break;
        }
        if (IsCancellationRequested()) {
            ReportProgress(L"canceling", attempt);
            PrintLine(L"operación cancelada durante la verificación");
            return 5;
        }
        if (attempt < maxAttempts) {
            PrintLine(L"aviso: el estado aún no cambió; reintentando en " +
                      std::to_wstring(kRetryDelayMs) + L" ms");
            ReportProgress(L"waiting-retry", attempt + 1);
            if (!SleepCancelable(kRetryDelayMs)) {
                ReportProgress(L"canceling", attempt + 1);
                PrintLine(L"operación cancelada durante la espera de reintento");
                return 5;
            }
        }
    }

    if (stateReached) {
        ReportProgress(L"done", maxAttempts);
        PrintLine(L"estado verificado: " + std::wstring(connect ? L"conectado" : L"desconectado"));
        return 0;
    }
    ReportProgress(L"done", maxAttempts);
    PrintLine(L"aviso: la propiedad fue aceptada pero el estado no cambió después de " +
              std::to_wstring(maxAttempts) + L" intentos");
    return 3;
}

}  // namespace

void SetThreadOutput(std::wstring* buffer) { t_outputBuffer = buffer; }

void ResetCancellation() {
    g_cancelRequested.store(false);
    g_interruptible.store(true);
}

void RequestCancellation() { g_cancelRequested.store(true); }

bool IsCancellationRequested() { return g_cancelRequested.load(); }

bool IsOperationInterruptible() { return g_interruptible.load(); }

bool HasPendingOneShotWorkers() {
    ReapCompletedOneShotWorkers();
    std::lock_guard<std::mutex> lock(g_orphanedOneShotWorkersMutex);
    return !g_orphanedOneShotWorkers.empty();
}

void WaitForOneShotWorkers() {
    std::lock_guard<std::mutex> lock(g_orphanedOneShotWorkersMutex);
    for (const auto& worker : g_orphanedOneShotWorkers) {
        WaitForSingleObject(worker.thread, INFINITE);
        CloseHandle(worker.thread);
        delete worker.context;
    }
    g_orphanedOneShotWorkers.clear();
}

void SetProgressCallback(ProgressCallback callback) {
    g_progressCallback = std::move(callback);
}

void PrintHelp() {
    PrintLine(L"bt-audio-test - diagnóstico de audio Bluetooth (Win32/Core Audio/KS)");
    PrintLine(L"");
    PrintLine(L"Uso:");
    PrintLine(L"  bt-audio-test.exe list [--json]");
    PrintLine(L"  bt-audio-test.exe status <device-id> [--json]");
    PrintLine(L"  bt-audio-test.exe connect <device-id>");
    PrintLine(L"  bt-audio-test.exe disconnect <device-id>");
    PrintLine(L"  bt-audio-test.exe toggle <device-id>");
    PrintLine(L"  bt-audio-test.exe battery <device-id> [--json]");
    PrintLine(L"  bt-audio-test.exe set-default <device-id>");
    PrintLine(L"");
    PrintLine(L"device-id acepta: MAC (88E9FE93AB12 o 88:E9:...), GUID de contenedor,");
    PrintLine(L"id de endpoint de Core Audio o subcadena del nombre.");
}

int RunList(const DeviceInventory& inventory, bool json) {
    if (json) {
        std::wstring defaultEndpoint;
        GetDefaultRenderEndpointId(defaultEndpoint);
        std::wstring output = L"[";
        bool first = true;
        for (const auto& device : inventory.devices) {
            if (!first) {
                output += L",";
            }
            first = false;
            output += DeviceToJson(device, defaultEndpoint);
        }
        output += L"]";
        PrintLine(output);
    } else {
        PrintLine(L"Dispositivos Bluetooth con capacidades de audio:");
        if (inventory.devices.empty()) {
            PrintLine(L"  (ninguno)");
        }
        for (const auto& device : inventory.devices) {
            PrintLine(L"  id=" + device.id + L"  name=" + device.name);
            PrintLine(L"      paired=" + BoolText(device.paired) + L"  connected=" +
                      BoolText(device.connected) + L" (" + ConnectionSourceToString(device.connectionSource) + L")");
            PrintLine(L"      battery=" + BatteryText(device) + L"  endpoints=" +
                      std::to_wstring(device.endpoints.size()) + L" [" + EndpointList(device) + L"]" +
                      L"  KS filters=" + std::to_wstring(device.filters.size()));
            if (device.hasContainerId) {
                PrintLine(L"      container=" + GuidToString(device.containerId));
            }
        }
    }
    for (const auto& warning : inventory.warnings) {
        PrintLine(L"aviso: " + warning);
    }
    return 0;
}

int RunStatus(const DeviceInventory& inventory, const std::wstring& query, bool json) {
    const BluetoothDeviceRecord* device = FindDevice(inventory, query);
    if (!device) {
        PrintLine(L"error: dispositivo no encontrado: " + query);
        return 2;
    }
    if (json) {
        std::wstring defaultEndpoint;
        GetDefaultRenderEndpointId(defaultEndpoint);
        PrintLine(DeviceToJson(*device, defaultEndpoint));
        return 0;
    }

    PrintLine(L"id:          " + device->id);
    PrintLine(L"name:        " + device->name);
    PrintLine(L"mac:         " + device->mac);
    if (device->hasContainerId) {
        PrintLine(L"container:   " + GuidToString(device->containerId));
    }
    PrintLine(L"paired:      " + BoolText(device->paired));
    PrintLine(L"connected:   " + BoolText(device->connected) + L" (fuente: " +
              ConnectionSourceToString(device->connectionSource) + L")");
    PrintLine(L"battery:     " + BatteryText(*device));
    PrintLine(L"endpoints:   " + EndpointList(*device));
    PrintLine(L"KS filters:  " + std::to_wstring(device->filters.size()));
    for (const auto& filter : device->filters) {
        PrintLine(L"  " + filter.deviceId + L"  BtAudio=" + BoolText(filter.btAudioSupported));
    }
    std::wstring currentDefault;
    if (SUCCEEDED(GetDefaultRenderEndpointId(currentDefault))) {
        PrintLine(L"default out: " + currentDefault);
    }
    return 0;
}

int RunBattery(const DeviceInventory& inventory, const std::wstring& query, bool json) {
    const BluetoothDeviceRecord* device = FindDevice(inventory, query);
    if (!device) {
        PrintLine(L"error: dispositivo no encontrado: " + query);
        return 2;
    }
    if (json) {
        std::wstring output = L"{\"id\":\"" + JsonEscape(device->id) + L"\",\"percent\":";
        output += device->battery ? std::to_wstring(device->battery->percent) : L"null";
        output += L",\"source\":\"" + JsonEscape(device->battery ? device->battery->source : L"") + L"\"}";
        PrintLine(output);
        return device->battery ? 0 : 1;
    }
    if (!device->battery) {
        PrintLine(L"batería: " + BatteryText(*device) + L" (id=" + device->id + L")");
        return 1;
    }
    PrintLine(L"batería: " + std::to_wstring(device->battery->percent) + L"% (id=" + device->id + L")");
    PrintLine(L"fuente:  " + device->battery->source);
    PrintLine(L"nodo:    " + device->battery->instanceId);
    if (!device->battery->updatedUtc.empty()) {
        PrintLine(L"actualizado (UTC): " + device->battery->updatedUtc);
    }
    return 0;
}

int RunConnect(const std::wstring& query) { return ExecuteOneShot(query, true); }

int RunDisconnect(const std::wstring& query) { return ExecuteOneShot(query, false); }

int RunToggle(const std::wstring& query) {
    DeviceInventory inventory;
    if (FAILED(BuildDeviceInventory(inventory))) {
        PrintLine(L"error: no se pudo construir el inventario de dispositivos");
        return 4;
    }
    const BluetoothDeviceRecord* device = FindDevice(inventory, query);
    if (!device) {
        PrintLine(L"error: dispositivo no encontrado: " + query);
        return 2;
    }
    return device->connected ? ExecuteOneShot(query, false) : ExecuteOneShot(query, true);
}

int RunSetDefault(const std::wstring& query) {
    DeviceInventory inventory;
    if (FAILED(BuildDeviceInventory(inventory))) {
        PrintLine(L"error: no se pudo construir el inventario de dispositivos");
        return 4;
    }
    const BluetoothDeviceRecord* device = FindDevice(inventory, query);
    if (!device) {
        PrintLine(L"error: dispositivo no encontrado: " + query);
        return 2;
    }

    const AudioEndpointRecord* chosen = nullptr;
    for (const auto& endpoint : device->endpoints) {
        if (endpoint.flow != eRender) {
            continue;
        }
        if (!chosen || (chosen->state != DEVICE_STATE_ACTIVE && endpoint.state == DEVICE_STATE_ACTIVE)) {
            chosen = &endpoint;
        }
    }
    if (!chosen) {
        PrintLine(L"error: el dispositivo no tiene un endpoint de reproducción (" + device->id + L")");
        return 4;
    }

    PrintLine(L"endpoint de salida: " + chosen->id + L" [" + DeviceStateToString(chosen->state) + L"]");
    const HRESULT hr = SetDefaultRenderEndpoint(chosen->id);
    if (FAILED(hr)) {
        PrintLine(L"error al establecer salida predeterminada: " + FormatHr(hr));
        return 4;
    }
    std::wstring effective;
    GetDefaultRenderEndpointId(effective);
    PrintLine(L"salida predeterminada verificada: " + effective);
    return 0;
}

}  // namespace btat

#line 1 "taskbar-bluetooth-audio-xaml.wh.cpp"


// Source: src/server.cpp

#line 1 "src/server.cpp"

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include <sddl.h>

namespace btat {
namespace {

constexpr DWORD kIdleShutdownMs = 10 * 60 * 1000;
constexpr DWORD kPipeBufferSize = 64 * 1024;
constexpr int kPipeInstanceCount = 16;

std::atomic<bool> g_shutdownRequested{false};
std::atomic<bool> g_serverStopping{false};
std::atomic<DWORD> g_lastActivity{0};
std::atomic<int> g_clientCount{0};
HANDLE g_shutdownEvent = nullptr;
std::mutex g_operationThreadMutex;
std::thread g_operationThread;

struct Operation {
    ULONGLONG id = 0;
    std::wstring kind;
    std::wstring deviceId;
    std::wstring state = L"running";
    std::wstring phase = L"starting";
    std::wstring output;
    int attempt = 0;
    int code = -1;
    bool done = false;
    bool cancelable = true;
    bool cancelPending = false;
    DWORD startedTick = 0;
};

std::mutex g_operationsMutex;
std::map<ULONGLONG, Operation> g_operations;
std::atomic<ULONGLONG> g_activeOperation{0};
std::atomic<ULONGLONG> g_lastOperation{0};
std::atomic<ULONGLONG> g_nextOperationId{1};

std::wstring ServerJsonEscape(const std::wstring& value) {
    std::wstring result;
    for (const wchar_t c : value) {
        switch (c) {
            case L'\\': result += L"\\\\"; break;
            case L'"': result += L"\\\""; break;
            case L'\n': result += L"\\n"; break;
            case L'\r': result += L"\\r"; break;
            case L'\t': result += L"\\t"; break;
            default: result.push_back(c); break;
        }
    }
    return result;
}

std::wstring Response(bool ok, int code, const std::wstring& kind,
                      const std::wstring& extraFields) {
    std::wstring result = L"{";
    result += L"\"ok\":" + std::wstring(ok ? L"true" : L"false") + L",";
    result += L"\"code\":" + std::to_wstring(code) + L",";
    result += L"\"kind\":\"" + ServerJsonEscape(kind) + L"\"";
    if (!extraFields.empty()) {
        result += L"," + extraFields;
    }
    result += L"}";
    return result;
}

bool GetStringField(const std::wstring& json, const std::wstring& name,
                    std::wstring& value) {
    const std::wstring key = L"\"" + name + L"\"";
    const size_t keyPos = json.find(key);
    if (keyPos == std::wstring::npos) {
        return false;
    }
    size_t pos = json.find(L':', keyPos + key.size());
    if (pos == std::wstring::npos) {
        return false;
    }
    pos = json.find(L'"', pos + 1);
    if (pos == std::wstring::npos) {
        return false;
    }
    ++pos;
    std::wstring result;
    while (pos < json.size()) {
        const wchar_t c = json[pos++];
        if (c == L'"') {
            value = result;
            return true;
        }
        if (c == L'\\' && pos < json.size()) {
            const wchar_t escaped = json[pos++];
            switch (escaped) {
                case L'n': result.push_back(L'\n'); break;
                case L'r': result.push_back(L'\r'); break;
                case L't': result.push_back(L'\t'); break;
                case L'"': result.push_back(L'"'); break;
                case L'\\': result.push_back(L'\\'); break;
                default: result.push_back(escaped); break;
            }
            continue;
        }
        result.push_back(c);
    }
    return false;
}

std::wstring CurrentUserSidString() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return {};
    }
    DWORD length = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &length);
    std::vector<BYTE> buffer(length ? length : 1024);
    if (!GetTokenInformation(token, TokenUser, buffer.data(),
                             static_cast<DWORD>(buffer.size()), &length)) {
        CloseHandle(token);
        return {};
    }
    auto* user = reinterpret_cast<TOKEN_USER*>(buffer.data());
    LPWSTR sidString = nullptr;
    if (!ConvertSidToStringSidW(user->User.Sid, &sidString)) {
        CloseHandle(token);
        return {};
    }
    std::wstring result(sidString);
    LocalFree(sidString);
    CloseHandle(token);
    return result;
}

std::wstring UserTokenHash(const std::wstring& sid) {
    const std::string bytes = WideToUtf8(sid);
    unsigned long long hash = 1469598103934665603ULL;
    for (const unsigned char c : bytes) {
        hash ^= c;
        hash *= 1099511628211ULL;
    }
    wchar_t buffer[32] = {};
    swprintf(buffer, ARRAYSIZE(buffer), L"%016llX", hash);
    return buffer;
}

std::wstring PipeName() {
    static const std::wstring name = L"\\\\.\\pipe\\TaskbarBluetoothAudio_" +
                                     UserTokenHash(CurrentUserSidString());
    return name;
}

std::wstring MutexName() {
    static const std::wstring name = L"Local\\TaskbarBluetoothAudio_SingleInstance_" +
                                     UserTokenHash(CurrentUserSidString());
    return name;
}

PSECURITY_DESCRIPTOR CreateUserOnlySecurityDescriptor(std::wstring& sddl) {
    const std::wstring sid = CurrentUserSidString();
    if (sid.empty()) {
        return nullptr;
    }
    sddl = L"O:" + sid + L"G:BAD:P(A;;GA;;;" + sid + L")";
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(
            sddl.c_str(), SDDL_REVISION_1, &descriptor, nullptr)) {
        return nullptr;
    }
    return descriptor;
}

HANDLE CreatePipeInstance(PSECURITY_DESCRIPTOR descriptor) {
    SECURITY_ATTRIBUTES security{};
    security.nLength = sizeof(security);
    security.lpSecurityDescriptor = descriptor;
    security.bInheritHandle = FALSE;

    return CreateNamedPipeW(
        PipeName().c_str(),
        PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED,
        PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT |
            PIPE_REJECT_REMOTE_CLIENTS,
        kPipeInstanceCount, kPipeBufferSize, kPipeBufferSize, 0, &security);
}

template <typename Fn>
void UpdateOperation(ULONGLONG id, Fn&& update) {
    std::lock_guard<std::mutex> lock(g_operationsMutex);
    auto it = g_operations.find(id);
    if (it != g_operations.end()) {
        update(it->second);
    }
}

std::wstring OperationJson(const Operation& op) {
    std::wstring result = L"{";
    result += L"\"opId\":" + std::to_wstring(op.id) + L",";
    result += L"\"opKind\":\"" + ServerJsonEscape(op.kind) + L"\",";
    result += L"\"opDeviceId\":\"" + ServerJsonEscape(op.deviceId) + L"\",";
    result += L"\"opState\":\"" + ServerJsonEscape(op.state) + L"\",";
    result += L"\"opPhase\":\"" + ServerJsonEscape(op.phase) + L"\",";
    result += L"\"opAttempt\":" + std::to_wstring(op.attempt) + L",";
    result += L"\"opCancelable\":" + std::wstring(op.cancelable ? L"true" : L"false") + L",";
    result += L"\"opCancelPending\":" + std::wstring(op.cancelPending ? L"true" : L"false") + L",";
    result += L"\"opCode\":" + (op.code < 0 ? L"null" : std::to_wstring(op.code)) + L",";
    result += L"\"opElapsedMs\":" + std::to_wstring(GetTickCount() - op.startedTick) + L",";
    result += L"\"output\":\"" + ServerJsonEscape(op.output) + L"\"}";
    return result;
}

std::wstring GetOperationFields(ULONGLONG id) {
    std::lock_guard<std::mutex> lock(g_operationsMutex);
    const auto it = g_operations.find(id);
    if (it == g_operations.end()) {
        return L"\"opState\":\"missing\"";
    }
    return OperationJson(it->second).substr(1, OperationJson(it->second).size() - 2);
}

void OperationThread(ULONGLONG id) {
    Operation snapshot;
    {
        std::lock_guard<std::mutex> lock(g_operationsMutex);
        const auto it = g_operations.find(id);
        if (it == g_operations.end()) {
            return;
        }
        snapshot = it->second;
    }

    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    std::wstring output;
    SetThreadOutput(&output);
    int code = 4;
    if (snapshot.kind == L"connect") {
        code = RunConnect(snapshot.deviceId);
    } else if (snapshot.kind == L"disconnect") {
        code = RunDisconnect(snapshot.deviceId);
    } else if (snapshot.kind == L"toggle") {
        code = RunToggle(snapshot.deviceId);
    }
    SetThreadOutput(nullptr);

    const std::wstring state = code == 5 ? L"canceled" : (code == 0 ? L"done" : L"error");
    UpdateOperation(id, [&](Operation& op) {
        op.output = output;
        op.code = code;
        op.done = true;
        op.state = state;
        op.phase = L"done";
        op.cancelable = true;
        op.cancelPending = false;
    });
    g_lastOperation.store(id);
    g_activeOperation.store(0);
    CoUninitialize();
}

ULONGLONG StartOperation(const std::wstring& kind, const std::wstring& deviceId) {
    std::lock_guard<std::mutex> threadLock(g_operationThreadMutex);
    if (g_serverStopping.load()) {
        return 0;
    }
    const ULONGLONG active = g_activeOperation.load();
    if (active != 0) {
        return 0;
    }
    if (HasPendingOneShotWorkers()) {
        return 0;
    }
    if (g_operationThread.joinable()) {
        g_operationThread.join();
    }
    ResetCancellation();
    const ULONGLONG id = g_nextOperationId.fetch_add(1);
    Operation op;
    op.id = id;
    op.kind = kind;
    op.deviceId = deviceId;
    op.startedTick = GetTickCount();
    {
        std::lock_guard<std::mutex> lock(g_operationsMutex);
        g_operations[id] = std::move(op);
    }
    g_activeOperation.store(id);
    try {
        g_operationThread = std::thread(OperationThread, id);
    } catch (...) {
        g_activeOperation.store(0);
        std::lock_guard<std::mutex> lock(g_operationsMutex);
        g_operations.erase(id);
        return 0;
    }
    return id;
}

std::wstring HandleRequest(const std::wstring& request, bool& shutdown) {
    g_lastActivity.store(GetTickCount());

    std::wstring cmd;
    if (!GetStringField(request, L"cmd", cmd)) {
        return Response(false, 1, L"error", L"\"error\":\"missing cmd\"");
    }

    if (cmd == L"ping") {
        return Response(true, 0, L"pong", L"\"server\":\"taskbar-bluetooth-audio\"");
    }

    if (cmd == L"shutdown") {
        RequestCancellation();
        shutdown = true;
        return Response(true, 0, L"shutdown", L"\"accepted\":true");
    }

    if (cmd == L"cancel") {
        const ULONGLONG active = g_activeOperation.load();
        bool accepted = false;
        bool deferred = false;
        if (active != 0) {
            UpdateOperation(active, [&](Operation& op) {
                deferred = !op.cancelable || !IsOperationInterruptible();
                op.cancelPending = true;
            });
            RequestCancellation();
            accepted = true;
        }
        return Response(true, 0, L"cancel",
                        L"\"cancelAccepted\":" + std::wstring(accepted ? L"true" : L"false") +
                            L",\"cancelDeferred\":" +
                            std::wstring(deferred ? L"true" : L"false"));
    }

    if (cmd == L"operation") {
        ULONGLONG id = 0;
        std::wstring requested;
        if (GetStringField(request, L"opId", requested)) {
            id = wcstoull(requested.c_str(), nullptr, 10);
        }
        if (id == 0) {
            id = g_activeOperation.load();
        }
        if (id == 0) {
            id = g_lastOperation.load();
        }
        if (id == 0) {
            return Response(true, 0, L"operation", L"\"opState\":\"none\"");
        }
        return Response(true, 0, L"operation", GetOperationFields(id));
    }

    if (cmd == L"connect" || cmd == L"disconnect" || cmd == L"toggle") {
        std::wstring id;
        if (!GetStringField(request, L"id", id) || id.empty()) {
            return Response(false, 1, L"error", L"\"error\":\"missing id\"");
        }
        const ULONGLONG opId = StartOperation(cmd, id);
        if (opId == 0) {
            return Response(false, 6, L"error",
                            L"\"error\":\"another operation is running\"");
        }
        return Response(true, 0, L"operation-start",
                        L"\"opId\":" + std::to_wstring(opId) +
                            L",\"opKind\":\"" + ServerJsonEscape(cmd) + L"\",\"" +
                            L"opDeviceId\":\"" + ServerJsonEscape(id) + L"\"");
    }

    std::wstring output;
    SetThreadOutput(&output);
    int code = 1;
    std::wstring data;
    std::wstring kind = L"result";

    if (cmd == L"list") {
        DeviceInventory inventory;
        const HRESULT hr = BuildDeviceInventory(inventory);
        if (FAILED(hr)) {
            code = 4;
            output = L"error: BuildDeviceInventory: " + FormatHr(hr);
        } else {
            code = RunList(inventory, true);
            data = output;
            output.clear();
        }
        kind = L"data";
    } else if (cmd == L"status" || cmd == L"battery") {
        std::wstring id;
        if (!GetStringField(request, L"id", id) || id.empty()) {
            SetThreadOutput(nullptr);
            return Response(false, 1, L"error", L"\"error\":\"missing id\"");
        }
        DeviceInventory inventory;
        const HRESULT hr = BuildDeviceInventory(inventory);
        if (FAILED(hr)) {
            code = 4;
            output = L"error: BuildDeviceInventory: " + FormatHr(hr);
        } else {
            code = cmd == L"status" ? RunStatus(inventory, id, true)
                                    : RunBattery(inventory, id, true);
            data = output;
            output.clear();
        }
        kind = L"data";
    } else if (cmd == L"set-default") {
        std::wstring id;
        if (!GetStringField(request, L"id", id) || id.empty()) {
            SetThreadOutput(nullptr);
            return Response(false, 1, L"error", L"\"error\":\"missing id\"");
        }
        code = RunSetDefault(id);
        kind = L"set-default";
    } else {
        SetThreadOutput(nullptr);
        return Response(false, 1, L"error", L"\"error\":\"unknown command\"");
    }
    SetThreadOutput(nullptr);

    std::wstring extra = L"\"data\":" + (data.empty() ? L"null" : data);
    if (!output.empty()) {
        extra += L",\"output\":\"" + ServerJsonEscape(output) + L"\"";
    } else {
        extra += L",\"output\":\"\"";
    }
    return Response(code == 0, code, kind, extra);
}

bool ReadPipeMessage(HANDLE pipe, std::string& message) {
    std::vector<char> buffer(kPipeBufferSize);
    OVERLAPPED overlapped{};
    overlapped.hEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!overlapped.hEvent) {
        return false;
    }

    DWORD bytes = 0;
    BOOL ok = ReadFile(pipe, buffer.data(), static_cast<DWORD>(buffer.size()),
                       &bytes, &overlapped);
    DWORD error = ok ? ERROR_SUCCESS : GetLastError();
    if (!ok && error == ERROR_IO_PENDING) {
        const HANDLE waits[] = {overlapped.hEvent, g_shutdownEvent};
        const DWORD wait = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
        if (wait != WAIT_OBJECT_0) {
            CancelIoEx(pipe, &overlapped);
            DWORD ignored = 0;
            GetOverlappedResult(pipe, &overlapped, &ignored, TRUE);
            CloseHandle(overlapped.hEvent);
            return false;
        }
        ok = GetOverlappedResult(pipe, &overlapped, &bytes, TRUE);
    }
    CloseHandle(overlapped.hEvent);
    if (!ok || bytes == 0) {
        return false;
    }
    message.assign(buffer.data(), bytes);
    return true;
}

bool WritePipeMessage(HANDLE pipe, const std::wstring& message) {
    const std::string bytes = WideToUtf8(message);
    OVERLAPPED overlapped{};
    overlapped.hEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!overlapped.hEvent) {
        return false;
    }
    DWORD written = 0;
    BOOL ok = WriteFile(pipe, bytes.data(), static_cast<DWORD>(bytes.size()),
                        &written, &overlapped);
    DWORD error = ok ? ERROR_SUCCESS : GetLastError();
    if (!ok && error == ERROR_IO_PENDING) {
        const HANDLE waits[] = {overlapped.hEvent, g_shutdownEvent};
        const DWORD wait = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
        if (wait != WAIT_OBJECT_0) {
            CancelIoEx(pipe, &overlapped);
            DWORD ignored = 0;
            GetOverlappedResult(pipe, &overlapped, &ignored, TRUE);
            CloseHandle(overlapped.hEvent);
            return false;
        }
        ok = GetOverlappedResult(pipe, &overlapped, &written, TRUE);
    }
    CloseHandle(overlapped.hEvent);
    return ok != FALSE;
}

void ClientThread(HANDLE pipe, PSECURITY_DESCRIPTOR descriptor) {
    g_clientCount.fetch_add(1);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    while (!g_shutdownRequested.load()) {
        OVERLAPPED overlapped{};
        overlapped.hEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
        if (!overlapped.hEvent) {
            break;
        }
        BOOL connected = ConnectNamedPipe(pipe, &overlapped);
        DWORD error = connected ? ERROR_SUCCESS : GetLastError();
        if (!connected && error == ERROR_IO_PENDING) {
            const HANDLE waits[] = {overlapped.hEvent, g_shutdownEvent};
            const DWORD wait = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
            if (wait == WAIT_OBJECT_0 + 1) {
                CancelIoEx(pipe, &overlapped);
                DWORD ignored = 0;
                GetOverlappedResult(pipe, &overlapped, &ignored, TRUE);
                CloseHandle(overlapped.hEvent);
                break;
            }
            connected = GetOverlappedResult(pipe, &overlapped, &error, TRUE);
        }
        CloseHandle(overlapped.hEvent);
        if (!connected && error != ERROR_PIPE_CONNECTED) {
            break;
        }

        bool shutdown = false;
        while (!g_shutdownRequested.load()) {
            std::string requestBytes;
            if (!ReadPipeMessage(pipe, requestBytes)) {
                break;
            }
            const std::wstring request = Utf8ToWide(requestBytes);
            const std::wstring response = HandleRequest(request, shutdown);
            if (!WritePipeMessage(pipe, response)) {
                break;
            }
            if (shutdown) {
                SetEvent(g_shutdownEvent);
                break;
            }
        }
        if (shutdown) {
            // Give the client a moment to read the shutdown response before
            // DisconnectNamedPipe discards unread message data.
            Sleep(200);
        }
        DisconnectNamedPipe(pipe);
        if (shutdown) {
            break;
        }
    }
    CoUninitialize();
    g_clientCount.fetch_sub(1);
    CloseHandle(pipe);
    (void)descriptor;
}

}  // namespace

int RunServer(bool managedPersistent, HANDLE stopEvent) {
    if (managedPersistent && !stopEvent) {
        return 2;
    }
    std::wstring sddl;
    PSECURITY_DESCRIPTOR descriptor = CreateUserOnlySecurityDescriptor(sddl);
    if (!descriptor) {
        return 2;
    }
    SECURITY_ATTRIBUTES security{};
    security.nLength = sizeof(security);
    security.lpSecurityDescriptor = descriptor;
    security.bInheritHandle = FALSE;

    HANDLE mutex = CreateMutexW(&security, TRUE, MutexName().c_str());
    if (!mutex) {
        LocalFree(descriptor);
        return 2;
    }
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        ReleaseMutex(mutex);
        CloseHandle(mutex);
        LocalFree(descriptor);
        // Keep standalone CLI behavior, but report host contention explicitly
        // to the dedicated Windhawk process instead of claiming it owns IPC.
        return managedPersistent ? 3 : 0;
    }

    g_shutdownRequested.store(false);
    g_serverStopping.store(false);
    g_clientCount.store(0);
    g_activeOperation.store(0);
    g_lastOperation.store(0);
    g_nextOperationId.store(1);
    g_lastActivity.store(0);

    g_shutdownEvent = CreateEventW(&security, TRUE, FALSE, nullptr);
    if (!g_shutdownEvent) {
        ReleaseMutex(mutex);
        CloseHandle(mutex);
        LocalFree(descriptor);
        return 2;
    }
    g_lastActivity.store(GetTickCount());
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    SetProgressCallback([](const std::wstring& phase, int attempt) {
        const ULONGLONG id = g_activeOperation.load();
        if (id == 0) {
            return;
        }
        UpdateOperation(id, [&](Operation& op) {
            op.phase = phase;
            op.attempt = attempt;
            op.cancelable = IsOperationInterruptible();
        });
    });

    std::vector<std::thread> clientThreads;
    for (int i = 0; i < kPipeInstanceCount; ++i) {
        HANDLE pipe = CreatePipeInstance(descriptor);
        if (pipe == INVALID_HANDLE_VALUE) {
            continue;
        }
        try {
            clientThreads.emplace_back(ClientThread, pipe, descriptor);
        } catch (...) {
            CloseHandle(pipe);
        }
    }

    for (;;) {
        DWORD waitResult;
        if (managedPersistent) {
            const HANDLE waits[] = {g_shutdownEvent, stopEvent};
            waitResult = WaitForMultipleObjects(ARRAYSIZE(waits), waits, FALSE, INFINITE);
            if (waitResult == WAIT_OBJECT_0 + 1) {
                SetEvent(g_shutdownEvent);
                break;
            }
        } else {
            waitResult = WaitForSingleObject(g_shutdownEvent, 1000);
        }

        if (waitResult == WAIT_OBJECT_0) {
            break;
        }
        if (waitResult == WAIT_TIMEOUT && !managedPersistent) {
            const DWORD last = g_lastActivity.load();
            if (last != 0 && GetTickCount() - last > kIdleShutdownMs &&
                g_activeOperation.load() == 0) {
                SetEvent(g_shutdownEvent);
                break;
            }
        } else if (waitResult != WAIT_TIMEOUT) {
            SetEvent(g_shutdownEvent);
            break;
        }
    }

    {
        std::lock_guard<std::mutex> threadLock(g_operationThreadMutex);
        g_serverStopping.store(true);
    }
    g_shutdownRequested.store(true);
    RequestCancellation();
    SetEvent(g_shutdownEvent);

    for (std::thread& clientThread : clientThreads) {
        if (clientThread.joinable()) {
            clientThread.join();
        }
    }
    {
        std::lock_guard<std::mutex> threadLock(g_operationThreadMutex);
        if (g_operationThread.joinable()) {
            g_operationThread.join();
        }
    }
    WaitForOneShotWorkers();
    SetProgressCallback({});

    CoUninitialize();
    CloseHandle(g_shutdownEvent);
    g_shutdownEvent = nullptr;
    ReleaseMutex(mutex);
    CloseHandle(mutex);
    LocalFree(descriptor);
    g_serverStopping.store(false);
    return 0;
}

}  // namespace btat

#line 1 "taskbar-bluetooth-audio-xaml.wh.cpp"

// END BACKEND AMALGAMATION IMPLEMENTATIONS

// Dedicated backend host callbacks (Windhawk 2.0 tool role and the legacy
// Windhawk 1.7.3 adapter both route to these callbacks).
namespace {
HANDLE g_backendHostStopEvent = nullptr;
HANDLE g_backendHostThread = nullptr;

unsigned int WINAPI BackendHostThreadProc(void*) {
    const DWORD pid = GetCurrentProcessId();
    Wh_Log(L"Taskbar Bluetooth Audio backend host starting: PID=%u", pid);
    const int result = btat::RunServer(true, g_backendHostStopEvent);
    Wh_Log(L"Taskbar Bluetooth Audio backend host stopped: PID=%u result=%d",
           pid, result);
    return static_cast<unsigned int>(result);
}
}  // namespace

BOOL WhTool_ModInit() {
    g_backendHostStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_backendHostStopEvent) {
        Wh_Log(L"Taskbar Bluetooth Audio: failed to create backend stop event");
        return FALSE;
    }
    g_backendHostThread = reinterpret_cast<HANDLE>(
        _beginthreadex(nullptr, 0, BackendHostThreadProc, nullptr, 0, nullptr));
    if (!g_backendHostThread) {
        Wh_Log(L"Taskbar Bluetooth Audio: failed to start backend server thread");
        CloseHandle(g_backendHostStopEvent);
        g_backendHostStopEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModUninit() {
    if (g_backendHostStopEvent) SetEvent(g_backendHostStopEvent);
    if (g_backendHostThread) {
        // This may wait for a synchronous Bluetooth driver call, but only in
        // the dedicated host. Explorer owns a separate module instance.
        WaitForSingleObject(g_backendHostThread, INFINITE);
        CloseHandle(g_backendHostThread);
        g_backendHostThread = nullptr;
    }
    if (g_backendHostStopEvent) {
        CloseHandle(g_backendHostStopEvent);
        g_backendHostStopEvent = nullptr;
    }
}
