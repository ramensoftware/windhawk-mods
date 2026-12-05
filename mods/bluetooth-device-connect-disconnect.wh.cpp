// ==WindhawkMod==
// @id              bluetooth-device-connect-disconnect
// @name            Bluetooth Device Actions
// @name:pl-PL      Akcje urządzeń Bluetooth
// @description     Connect, disconnect and remove Bluetooth devices directly from Quick Settings, including game controllers.
// @description:pl-PL Łaączenie, rozłączanie i usuwanie urządzeń Bluetooth, w tym kontrolerów, bezpośrednio w szybkich ustawieniach.
// @version         1.0.0
// @author          juliazero
// @github          https://github.com/juliazero
// @include         SystemSettings.exe
// @include         ShellHost.exe
// @architecture    amd64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lbthprops -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Bluetooth Device Actions

Adds Connect, Disconnect and Remove buttons to Bluetooth devices in Windows 11
Quick Settings, including game controllers.

Click a device to expand its actions, or right-click it to open the context
menu. Connect and Disconnect preserve pairing. Remove immediately removes the
pairing, without a confirmation step.

The buttons use native Windows controls and localized system labels.

## Compatibility

This mod uses private Windows interfaces guarded by verified module identities.
Tested on Windows 11 x64 build 26300 with Windhawk 1.7.3. Only the verified
module versions are supported; other Windows builds may not work. Some Bluetooth
profiles do not support host-initiated connections.

Source and issues:
[GitHub](https://github.com/juliazero/Bluetooth-Device-Actions).
*/
// ==/WindhawkModReadme==

#include <windows.h>
#undef GetCurrentTime
#include <bluetoothapis.h>
#include <windhawk_api.h>
#include <winrt/Windows.Devices.Bluetooth.GenericAttributeProfile.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cwctype>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using namespace winrt;
using namespace Windows::Foundation;
using namespace Windows::Foundation::Collections;
using namespace Windows::Devices::Enumeration;
using namespace Windows::Devices::Bluetooth;
using namespace Windows::Devices::Bluetooth::GenericAttributeProfile;
using namespace Windows::UI::Core;
using namespace Windows::UI::Xaml;
using namespace Windows::UI::Xaml::Controls;
using namespace std::chrono_literals;

static std::atomic_bool stopping{false};
static std::wstring Str(hstring const& h) {
    return {h.c_str(), h.size()};
}
static bool Equal(std::wstring const& a, std::wstring const& b) {
    return _wcsicmp(a.c_str(), b.c_str()) == 0;
}
static std::wstring Address(std::wstring const& s) {
    std::wstring r;
    for (auto c : s) {
        if (c == L':' || c == L'-')
            continue;
        if (!iswxdigit(c))
            return {};
        r += static_cast<wchar_t>(towlower(c));
    }
    return r.size() == 12 ? r : L"";
}
static std::wstring Guid(std::wstring s) {
    if (s.size() == 38 && s.front() == L'{' && s.back() == L'}')
        s = s.substr(1, 36);
    if (s.size() != 36)
        return {};
    for (size_t i = 0; i < s.size(); ++i) {
        if (i == 8 || i == 13 || i == 18 || i == 23) {
            if (s[i] != L'-')
                return {};
        } else if (!iswxdigit(s[i]))
            return {};
        s[i] = static_cast<wchar_t>(towlower(s[i]));
    }
    return s;
}
static std::wstring Text(IInspectable const& v) {
    auto p = v.try_as<IPropertyValue>();
    if (p) {
        if (p.Type() == PropertyType::String)
            return Str(p.GetString());
        if (p.Type() == PropertyType::Guid)
            return Str(to_hstring(p.GetGuid()));
    }
    return {};
}
struct Identity {
    std::vector<std::wstring> ids, names;
};
struct Work {
    Identity identity;
    bool connect;
    bool unpair = false;
};
static auto& workMutex = *new std::mutex;
static auto& workCv = *new std::condition_variable;
static auto& queue = *new std::deque<Work>;
static HANDLE worker = nullptr;
static void Enqueue(Identity const& i, bool connect) {
    std::lock_guard lock(workMutex);
    if (!stopping) {
        queue.push_back({i, connect});
        workCv.notify_one();
    }
}
static void EnqueueUnpair(Identity const& i) {
    std::lock_guard lock(workMutex);
    if (!stopping) {
        queue.push_back({i, false, true});
        workCv.notify_one();
    }
}
template <typename T>
static T Await(IAsyncOperation<T> const& op) {
    auto status = op.Status();
    for (int i = 0; i < 120 && !stopping && status == AsyncStatus::Started;
         ++i) {
        Sleep(100);
        status = op.Status();
    }
    if (status != AsyncStatus::Completed || stopping) {
        op.Cancel();
        throw hresult_error(HRESULT_FROM_WIN32(ERROR_TIMEOUT));
    }
    return op.GetResults();
}
static std::wstring Prop(DeviceInformation const& d, hstring const& k) {
    auto p = d.Properties();
    return p.HasKey(k) ? Text(p.Lookup(k)) : L"";
}
static int State(DeviceInformation const& d) {
    auto p = d.Properties();
    hstring k = L"System.Devices.Aep.IsConnected";
    if (p.HasKey(k)) {
        auto v = p.Lookup(k).try_as<IPropertyValue>();
        if (v && v.Type() == PropertyType::Boolean)
            return v.GetBoolean() ? 1 : 0;
    }
    return -1;
}
struct Device {
    DeviceInformation info{nullptr};
    bool le;
    std::wstring address, container;
};
static std::vector<Device> Enumerate() {
    std::vector<Device> out;
    auto props = single_threaded_vector<hstring>(
        {L"System.Devices.Aep.DeviceAddress", L"System.Devices.Aep.ContainerId",
         L"System.Devices.Aep.IsConnected"});
    for (bool le : {false, true}) {
        auto selector =
            le ? BluetoothLEDevice::GetDeviceSelectorFromPairingState(true)
               : BluetoothDevice::GetDeviceSelectorFromPairingState(true);
        for (auto const& d : Await(DeviceInformation::FindAllAsync(
                 selector, props,
                 DeviceInformationKind::AssociationEndpoint))) {
            if (d.Pairing().IsPaired())
                out.push_back(
                    {d, le,
                     Address(Prop(d, L"System.Devices.Aep.DeviceAddress")),
                     Guid(Prop(d, L"System.Devices.Aep.ContainerId"))});
        }
    }
    return out;
}
static int Score(Identity const& i, Device const& d) {
    int score = 0;
    for (auto const& v : i.ids) {
        if (Equal(v, Str(d.info.Id())))
            score = std::max(score, 100);
        auto a = Address(v), g = Guid(v);
        // Match only known Bluetooth identifier formats, not arbitrary
        // substrings or display names. An AEP may contain a local address too.
        if (a.empty()) {
            auto lower = v;
            for (auto& c : lower)
                c = static_cast<wchar_t>(towlower(c));
            auto marker = lower.find(L"\\dev_");
            if (marker != std::wstring::npos && lower.size() >= marker + 17 &&
                (lower.size() == marker + 17 ||
                 lower[marker + 17] == wchar_t(92)))
                a = Address(lower.substr(marker + 5, 12));
            if (a.empty() && (lower.starts_with(L"bluetoothle#bluetoothle") ||
                              lower.starts_with(L"bluetooth#bluetooth"))) {
                auto split = lower.rfind(L'-');
                if (split != std::wstring::npos)
                    a = Address(lower.substr(split + 1));
            }
        }
        if (!a.empty() && a == d.address)
            score = std::max(score, 90);
        if (!g.empty() && g == d.container)
            score = std::max(score, 80);
    }
    for (auto const& v : i.names)
        if (!v.empty() && Equal(v, Str(d.info.Name())))
            score = std::max(score, 20);
    return score;
}
// Documented WDK Bluetooth IOCTLs. Never unpair or change PnP state.
#pragma pack(push, 1)
struct SdpConnect {
    unsigned long long address;
    ULONG flags;
    ULONG_PTR handle;
    UCHAR timeout;
};
#pragma pack(pop)
static_assert(sizeof(SdpConnect) == 21);
static bool RadioAction(unsigned long long address, bool connect, bool le) {
    BLUETOOTH_FIND_RADIO_PARAMS p{sizeof(p)};
    HANDLE radio = nullptr;
    auto f = BluetoothFindFirstRadio(&p, &radio);
    if (!f)
        return false;
    bool ok = false;
    do {
        DWORD n = 0;
        if (connect) {
            SdpConnect s{address, 0, 0, 10};  // no PIN / cached SDP
            ok = DeviceIoControl(radio, 0x00410200, &s, sizeof(s), &s,
                                 sizeof(s), &n, nullptr) != FALSE;
            if (ok && s.handle) {
                for (int i = 0; i < 10 && !stopping; ++i)
                    Sleep(100);
                DeviceIoControl(radio, 0x00410204, &s.handle, sizeof(s.handle),
                                nullptr, 0, &n, nullptr);
            }
        } else if (le) {
            // Extended BthPort disconnect: LE transport flag, aligned BTH_ADDR.
            struct LeDisconnect {
                DWORD flags;
                DWORD reserved;
                unsigned long long address;
            };
            static_assert(sizeof(LeDisconnect) == 16);
            LeDisconnect req{0x8000, 0, address};
            ok = DeviceIoControl(radio, 0x004100D8, &req, sizeof(req), nullptr,
                                 0, &n, nullptr) != FALSE;
        } else {
            ok = DeviceIoControl(radio, 0x0041000C, &address, sizeof(address),
                                 nullptr, 0, &n, nullptr) != FALSE;
        }
        if (!ok && !stopping)
            Wh_Log(L"Bluetooth IOCTL failed: %lu", GetLastError());
        CloseHandle(radio);
        if (ok || stopping)
            break;
    } while (BluetoothFindNextRadio(f, &radio));
    BluetoothFindRadioClose(f);
    return ok;
}
static bool WaitState(hstring const& id, bool state) {
    auto props =
        single_threaded_vector<hstring>({L"System.Devices.Aep.IsConnected"});
    for (int i = 0; i < 6 && !stopping; ++i) {
        try {
            auto d = Await(DeviceInformation::CreateFromIdAsync(
                id, props, DeviceInformationKind::AssociationEndpoint));
            if (d && State(d) == static_cast<int>(state))
                return true;
        } catch (...) {
        }
        Sleep(350);
    }
    return false;
}
static void Execute(Work const& w) {
    if (stopping)
        return;
    auto devices = Enumerate();
    if (stopping)
        return;
    Device* target = nullptr;
    int best = 0;
    bool ambiguous = false;
    for (auto& d : devices) {
        int score = Score(w.identity, d);
        if (score > best) {
            best = score;
            target = &d;
            ambiguous = false;
        } else if (score && score == best)
            ambiguous = true;
    }
    if (!target || ambiguous) {
        Wh_Log(L"No unique paired Bluetooth endpoint; action skipped");
        MessageBeep(MB_ICONWARNING);
        return;
    }
    if (stopping)
        return;
    if (w.unpair) {
        if (best < 80) {
            Wh_Log(L"Unpair refused: no stable device identifier");
            MessageBeep(MB_ICONWARNING);
            return;
        }
        Wh_Log(L"Unpair matched device with score %d", best);
        auto result = Await(target->info.Pairing().UnpairAsync());
        auto status = result.Status();
        if (!stopping)
            Wh_Log(L"Unpair status=%d", static_cast<int>(status));
        if (status != DeviceUnpairingResultStatus::Unpaired &&
            status != DeviceUnpairingResultStatus::AlreadyUnpaired)
            MessageBeep(MB_ICONWARNING);
        return;
    }
    if (State(target->info) == static_cast<int>(w.connect))
        return;
    auto id = target->info.Id();
    bool requested = false;
    if (target->le && w.connect) {
        auto d = Await(BluetoothLEDevice::FromIdAsync(id));
        if (!d)
            throw hresult_error(E_FAIL);
        auto s = Await(GattSession::FromDeviceIdAsync(d.BluetoothDeviceId()));
        if (!s)
            throw hresult_error(E_FAIL);
        if (s.CanMaintainConnection()) {
            s.MaintainConnection(true);
            for (int i = 0; i < 120 && !stopping; ++i) {
                if (d.ConnectionStatus() ==
                    BluetoothConnectionStatus::Connected) {
                    requested = true;
                    break;
                }
                Sleep(100);
            }
            if (requested)
                for (int i = 0; i < 15 && !stopping; ++i)
                    Sleep(100);
            // Give the native profile a chance to take over; don't keep an
            // automatic reconnect session fighting another host.
            s.MaintainConnection(false);
        } else {
            auto r =
                Await(d.GetGattServicesAsync(BluetoothCacheMode::Uncached));
            requested = r.Status() == GattCommunicationStatus::Success;
            for (auto const& service : r.Services())
                service.Close();
        }
        s.Close();
        d.Close();
    } else {
        unsigned long long a = 0;
        if (!target->address.empty())
            a = std::stoull(target->address, nullptr, 16);
        else if (target->le) {
            auto d = Await(BluetoothLEDevice::FromIdAsync(id));
            if (d) {
                a = d.BluetoothAddress();
                d.Close();
            }
        } else {
            auto d = Await(BluetoothDevice::FromIdAsync(id));
            if (d) {
                a = d.BluetoothAddress();
                d.Close();
            }
        }
        if (a && !stopping)
            requested = RadioAction(a, w.connect, target->le);
    }
    bool verified = !stopping && WaitState(id, w.connect);
    if (!stopping)
        Wh_Log(L"Bluetooth %s: request=%d, observed=%d",
               w.connect ? L"connect" : L"disconnect", requested, verified);
    if (!verified && !stopping)
        MessageBeep(MB_ICONWARNING);
}
static void Worker() {
    try {
        init_apartment(apartment_type::multi_threaded);
        for (;;) {
            Work w;
            {
                std::unique_lock lock(workMutex);
                workCv.wait(lock, [] { return stopping || !queue.empty(); });
                if (stopping)
                    break;
                w = std::move(queue.front());
                queue.pop_front();
            }
            try {
                Execute(w);
            } catch (hresult_error const& e) {
                if (stopping)
                    break;
                Wh_Log(L"Bluetooth error 0x%08X: %s",
                       static_cast<unsigned>(e.code().value),
                       e.message().c_str());
                MessageBeep(MB_ICONWARNING);
            } catch (...) {
                if (!stopping)
                    Wh_Log(L"Bluetooth operation failed");
            }
        }
        uninit_apartment();
    } catch (...) {
        if (!stopping)
            Wh_Log(L"Worker initialization failed");
    }
}

// Private native view model ABI verified against the build 26300 PDB.
// Fail closed if symbol names or vtable slots have changed.
static constexpr GUID vmIID{0xe2f808f4,
                            0xafa1,
                            0x36c2,
                            {0xb4, 0xac, 0x8b, 0x9c, 0x49, 0xc1, 0xaa, 0x4d}};
static constexpr GUID privateIID{
    0xf8d738af,
    0x064a,
    0x3273,
    {0xbf, 0xc9, 0x5c, 0xed, 0x7c, 0x5b, 0x75, 0x34}};
static void *pairedAddress = nullptr, *stateAddress = nullptr,
            *nameAddress = nullptr, *idAddress = nullptr,
            *deviceTypeAddress = nullptr;
using BoolGetter = HRESULT(WINAPI*)(void*, bool*);
using SetGetter = HRESULT(WINAPI*)(void*, void**);
static void* Slot(com_ptr<::IUnknown> const& p, size_t index) {
    return (*reinterpret_cast<void***>(p.get()))[index];
}
static void ReadSet(com_ptr<::IUnknown> const& p,
                    size_t slot,
                    void* expected,
                    std::vector<std::wstring>& values) {
    if (!p || Slot(p, slot) != expected)
        return;
    void* raw = nullptr;
    if (FAILED(reinterpret_cast<SetGetter>(expected)(p.get(), &raw)) || !raw)
        return;
    IInspectable obj{nullptr};
    attach_abi(obj, raw);
    auto props = obj.try_as<IPropertySet>();
    if (!props)
        return;
    for (auto const& e : props) {
        auto s = Text(e.Value());
        if (!s.empty())
            values.push_back(std::move(s));
    }
}
static constexpr GUID modelDeviceBaseIID{
    0xa67a4b35,
    0xf931,
    0x421a,
    {0x8d, 0x6f, 0x62, 0xab, 0xea, 0x43, 0x29, 0x3e}};
static void ReadNativeDeviceId(com_ptr<::IUnknown> const& model,
                               Identity& identity) {
    // The verified DeviceIdentifierProperties implementation reads the
    // underlying device interface at +0xd8 of this exact private interface.
    if (!model || Slot(model, 11) != idAddress)
        return;
    auto raw = *reinterpret_cast<::IUnknown**>(
        reinterpret_cast<unsigned char*>(model.get()) + 0xd8);
    if (!raw)
        return;
    com_ptr<::IUnknown> device;
    if (FAILED(raw->QueryInterface(modelDeviceBaseIID, device.put_void())))
        return;
    using IntGetter = HRESULT(WINAPI*)(void*, int*);
    int type = 0;
    if (FAILED(reinterpret_cast<IntGetter>(Slot(device, 8))(device.get(),
                                                            &type)) ||
        type != 3)
        return;
    void* id = nullptr;
    if (SUCCEEDED(
            reinterpret_cast<SetGetter>(Slot(device, 6))(device.get(), &id)) &&
        id) {
        hstring value;
        attach_abi(value, id);
        if (!value.empty())
            identity.ids.push_back(Str(value));
    }
}
static bool GetIdentity(void* item, Identity& i, bool* connected = nullptr) {
    if (!item)
        return false;
    IInspectable m{nullptr};
    copy_from_abi(m, item);
    auto unk = reinterpret_cast<::IUnknown*>(item);
    com_ptr<::IUnknown> vm, p;
    if (FAILED(unk->QueryInterface(vmIID, vm.put_void())) ||
        Slot(vm, 21) != pairedAddress || Slot(vm, 22) != stateAddress)
        return false;
    bool paired = false, active = false;
    if (FAILED(
            reinterpret_cast<BoolGetter>(pairedAddress)(vm.get(), &paired)) ||
        !paired ||
        FAILED(reinterpret_cast<BoolGetter>(stateAddress)(vm.get(), &active)))
        return false;
    if (connected)
        *connected = active;
    ReadSet(vm, 10, nameAddress, i.names);
    if (SUCCEEDED(unk->QueryInterface(privateIID, p.put_void()))) {
        ReadNativeDeviceId(p, i);
        ReadSet(p, 11, idAddress, i.ids);
    }
    return !i.ids.empty() || !i.names.empty();
}
static bool IsDeviceModel(IInspectable const& v) {
    if (!v)
        return false;
    com_ptr<::IUnknown> q;
    auto u = reinterpret_cast<::IUnknown*>(get_abi(v));
    return SUCCEEDED(u->QueryInterface(vmIID, q.put_void())) &&
           Slot(q, 21) == pairedAddress && Slot(q, 22) == stateAddress;
}
static bool IsBluetoothModel(IInspectable const& v) {
    if (!IsDeviceModel(v))
        return false;
    com_ptr<::IUnknown> q;
    auto u = reinterpret_cast<::IUnknown*>(get_abi(v));
    if (FAILED(u->QueryInterface(vmIID, q.put_void())) || !deviceTypeAddress ||
        Slot(q, 8) != deviceTypeAddress)
        return false;
    int type = 0;
    using TypeGetter = HRESULT(WINAPI*)(void*, int*);
    return SUCCEEDED(reinterpret_cast<TypeGetter>(deviceTypeAddress)(q.get(),
                                                                     &type)) &&
           type == 3;
}
// Resolve the same localized resources that Windows uses for its own Bluetooth
// UI.
struct SystemLabels {
    hstring connect, disconnect, pair, remove;
};
static hstring ShellString(wchar_t const* key,
                           wchar_t const* fallback,
                           bool settings = false,
                           bool network = false) {
    using LoadIndirect = HRESULT(WINAPI*)(PCWSTR, PWSTR, UINT, void**);
    static HMODULE lib =
        LoadLibraryExW(L"shlwapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    static auto load = lib ? reinterpret_cast<LoadIndirect>(
                                 GetProcAddress(lib, "SHLoadIndirectString"))
                           : nullptr;
    wchar_t windows[MAX_PATH]{}, buffer[512]{};
    auto n = GetSystemWindowsDirectoryW(windows, MAX_PATH);
    if (load && n && n < MAX_PATH) {
        std::wstring uri = L"@{";
        uri += windows;
        uri += settings
                   ? L"\\SystemResources\\Windows.UI."
                     L"SettingsAppThreshold\\Windows.UI.SettingsAppThreshold."
                     L"pri?ms-resource://Windows.UI.SettingsAppThreshold/"
                     L"SystemSettings/Resources/"
                   : L"\\SystemResources\\Windows.UI.ShellCommon\\Windows.UI."
                     L"ShellCommon.pri?ms-resource://Windows.UI.ShellCommon/";
        if (!settings)
            uri +=
                network ? L"NetworkUX/Resources/" : L"DevicesFlowUI/Resources/";
        uri += key;
        uri += L"}";
        if (SUCCEEDED(load(uri.c_str(), buffer, ARRAYSIZE(buffer), nullptr)) &&
            buffer[0])
            return hstring(buffer);
    }
    Wh_Log(L"System Bluetooth string unavailable: %s", key);
    return hstring(fallback);
}
static SystemLabels const& Labels() {
    static const SystemLabels labels{
        ShellString(L"PairingOkButton/Content", L"Connect"),
        ShellString(L"DisconnectDevice/Content", L"Disconnect"),
        ShellString(L"SystemSettings_Devices_Bluetooth_PairButton_Text",
                    L"Pair", true),
        ShellString(L"RemoveDevice/Content", L"Remove")};
    return labels;
}

using ItemClickFn = void(WINAPI*)(void*, void*);
static ItemClickFn origItemClick = nullptr;
struct InlineRow {
    weak_ref<ListViewItem> row;
    weak_ref<IInspectable> model;
    CoreDispatcher dispatcher{nullptr};
    Grid grid{nullptr};
    StackPanel stack{nullptr}, actions{nullptr};
    Button link{nullptr}, pair{nullptr};
    IInspectable sender{nullptr};
    ItemClickEventArgs args{nullptr};
    event_token linkClick{}, pairClick{}, unloaded{}, changed{};
    DispatcherTimer timer{nullptr};
    event_token tick{};
    RowDefinition addedRow{nullptr}, firstRow{nullptr};
    double oldHeight{}, oldRowHeight{};
    bool changedHeight = false, changedRowHeight = false, removed = false;
    int previousState = -1;
};
static auto& inlineMutex = *new std::mutex;
static auto& inlineRows = *new std::vector<std::shared_ptr<InlineRow>>;
static bool IsPairedState(IInspectable const& model,
                          bool& paired,
                          bool& active) {
    if (!IsDeviceModel(model))
        return false;
    com_ptr<::IUnknown> q;
    auto u = reinterpret_cast<::IUnknown*>(get_abi(model));
    if (FAILED(u->QueryInterface(vmIID, q.put_void())))
        return false;
    return SUCCEEDED(
               reinterpret_cast<BoolGetter>(pairedAddress)(q.get(), &paired)) &&
           SUCCEEDED(
               reinterpret_cast<BoolGetter>(stateAddress)(q.get(), &active));
}
static bool SameInlineModel(std::shared_ptr<InlineRow> const& p,
                            IInspectable& model) {
    if (stopping || p->removed)
        return false;
    auto row = p->row.get();
    model = p->model.get();
    return row && model && row.Content() == model;
}
static void RetainModuleForProcessLifetime();
static void CollapseInline(std::shared_ptr<InlineRow> const& p) {
    if (p->removed)
        return;
    p->removed = true;
    // Each event is revoked independently, even if a stale XAML object throws.
    auto attempt = [](auto operation) {
        try {
            operation();
        } catch (...) {
            RetainModuleForProcessLifetime();
        }
    };
    attempt([&] {
        if (p->timer) {
            p->timer.Stop();
            p->timer.Tick(p->tick);
        }
    });
    attempt([&] {
        if (p->link)
            p->link.Click(p->linkClick);
    });
    attempt([&] {
        if (p->pair)
            p->pair.Click(p->pairClick);
    });
    if (auto row = p->row.get()) {
        attempt([&] { row.Unloaded(p->unloaded); });
        attempt([&] { row.DataContextChanged(p->changed); });
        attempt([&] {
            if (p->changedRowHeight)
                row.Height(p->oldRowHeight);
        });
    }
    if (p->grid) {
        attempt([&] {
            uint32_t i = 0;
            if (p->grid.Children().IndexOf(p->actions, i))
                p->grid.Children().RemoveAt(i);
        });
        attempt([&] {
            uint32_t i = 0;
            auto rows = p->grid.RowDefinitions();
            if (p->addedRow && rows.IndexOf(p->addedRow, i))
                rows.RemoveAt(i);
        });
        attempt([&] {
            uint32_t i = 0;
            auto rows = p->grid.RowDefinitions();
            if (p->firstRow && rows.IndexOf(p->firstRow, i))
                rows.RemoveAt(i);
        });
        attempt([&] {
            if (p->changedHeight)
                p->grid.Height(p->oldHeight);
        });
    }
    if (p->stack) {
        attempt([&] {
            uint32_t i = 0;
            if (p->stack.Children().IndexOf(p->actions, i))
                p->stack.Children().RemoveAt(i);
        });
        attempt([&] {
            if (p->changedHeight)
                p->stack.Height(p->oldHeight);
        });
    }
    p->timer = nullptr;
    p->link = nullptr;
    p->pair = nullptr;
    p->actions = nullptr;
    p->grid = nullptr;
    p->stack = nullptr;
    p->addedRow = nullptr;
    p->firstRow = nullptr;
    p->args = nullptr;
    p->sender = nullptr;
    p->row = {};
    p->model = {};
    std::lock_guard lock(inlineMutex);
    inlineRows.erase(std::remove(inlineRows.begin(), inlineRows.end(), p),
                     inlineRows.end());
}
static void UpdateInline(std::shared_ptr<InlineRow> const& p) {
    IInspectable model{nullptr};
    bool paired = false, active = false;
    if (!SameInlineModel(p, model) || !IsPairedState(model, paired, active)) {
        CollapseInline(p);
        return;
    }
    auto const& labels = Labels();
    int state = (paired ? 1 : 0) | (active ? 2 : 0);
    if (state == p->previousState)
        return;
    p->previousState = state;
    p->link.Visibility(paired ? Visibility::Visible : Visibility::Collapsed);
    p->link.Content(box_value(active ? labels.disconnect : labels.connect));
    p->pair.Content(box_value(paired ? labels.remove : labels.pair));
}
static FrameworkElement FindTileRoot(DependencyObject const& node,
                                     IInspectable const& model,
                                     int depth = 0) {
    if (!node || depth > 12)
        return nullptr;
    if (auto presenter = node.try_as<ContentPresenter>()) {
        if ((presenter.Content() == model ||
             presenter.DataContext() == model) &&
            Media::VisualTreeHelper::GetChildrenCount(node) > 0) {
            auto child = Media::VisualTreeHelper::GetChild(node, 0);
            if (auto grid = child.try_as<Grid>())
                return grid;
            if (auto stack = child.try_as<StackPanel>())
                if (stack.Orientation() == Orientation::Vertical)
                    return stack;
        }
    }
    int count = Media::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; ++i) {
        if (auto r = FindTileRoot(Media::VisualTreeHelper::GetChild(node, i),
                                  model, depth + 1))
            return r;
    }
    return nullptr;
}
static bool ToggleInline(IInspectable const& sender,
                         ItemClickEventArgs const& args) {
    auto list = sender.try_as<ListViewBase>();
    auto model = args.ClickedItem();
    if (!list || !IsDeviceModel(model))
        return false;
    auto row = list.ContainerFromItem(model).try_as<ListViewItem>();
    if (!row || row.Content() != model)
        return false;
    // Non-audio Bluetooth rows use a different template and need not pass
    // through BluetoothDeviceTileSelector. Validate the actual device class.
    std::vector<std::shared_ptr<InlineRow>> old;
    {
        std::lock_guard lock(inlineMutex);
        old = inlineRows;
    }
    bool already = false;
    for (auto const& p : old)
        if (p->dispatcher.HasThreadAccess()) {
            if (p->row.get() == row)
                already = true;
            CollapseInline(p);
        }
    if (already)
        return true;
    row.ApplyTemplate();
    auto root = FindTileRoot(row, model);
    if (!root) {
        row.UpdateLayout();
        root = FindTileRoot(row, model);
    }
    if (!root) {
        Wh_Log(L"Bluetooth inline tile root unavailable");
        return false;
    }
    auto p = std::make_shared<InlineRow>();
    p->row = make_weak(row);
    p->model = make_weak(model);
    p->dispatcher = row.Dispatcher();
    p->sender = sender;
    p->args = args;
    p->grid = root.try_as<Grid>();
    p->stack = root.try_as<StackPanel>();
    p->actions = StackPanel();
    p->actions.Orientation(Orientation::Horizontal);
    p->actions.HorizontalAlignment(HorizontalAlignment::Right);
    p->actions.Spacing(6);
    p->actions.Margin(Thickness{12, 6, 12, 8});
    p->link = Button();
    p->pair = Button();
    p->actions.Children().Append(p->link);
    p->actions.Children().Append(p->pair);
    std::weak_ptr<InlineRow> weak = p;
    p->linkClick = p->link.Click([weak](auto const&, auto const&) {
        try {
            if (auto q = weak.lock()) {
                IInspectable m{nullptr};
                Identity i;
                bool active = false;
                if (SameInlineModel(q, m) &&
                    GetIdentity(get_abi(m), i, &active)) {
                    Enqueue(i, !active);
                    UpdateInline(q);
                }
            }
        } catch (...) {
            Wh_Log(L"Inline connect action failed");
        }
    });
    p->pairClick = p->pair.Click([weak](auto const&, auto const&) {
        try {
            if (auto q = weak.lock()) {
                IInspectable m{nullptr};
                bool paired = false, active = false;
                if (!SameInlineModel(q, m) || !IsPairedState(m, paired, active))
                    return;
                if (!paired) {
                    auto s = q->sender;
                    auto a = q->args;
                    CollapseInline(q);
                    origItemClick(get_abi(s), get_abi(a));
                } else {
                    Identity i;
                    if (GetIdentity(get_abi(m), i, &active)) {
                        Wh_Log(L"Remove requested: %zu device identifiers",
                               i.ids.size());
                        EnqueueUnpair(i);
                        CollapseInline(q);
                    } else {
                        Wh_Log(L"Remove failed: no device identity");
                        MessageBeep(MB_ICONWARNING);
                    }
                }
            }
        } catch (...) {
            Wh_Log(L"Inline pairing action failed");
        }
    });
    p->unloaded = row.Unloaded([weak](auto const&, auto const&) {
        try {
            if (auto q = weak.lock())
                CollapseInline(q);
        } catch (...) {
        }
    });
    p->changed = row.DataContextChanged([weak](auto const&, auto const&) {
        try {
            if (auto q = weak.lock()) {
                IInspectable m{nullptr};
                if (!SameInlineModel(q, m))
                    CollapseInline(q);
            }
        } catch (...) {
        }
    });
    try {
        p->oldHeight = root.Height();
        p->oldRowHeight = row.Height();
        if (!std::isnan(p->oldHeight)) {
            p->changedHeight = true;
            root.Height(NAN);
        }
        if (!std::isnan(p->oldRowHeight)) {
            p->changedRowHeight = true;
            row.Height(NAN);
        }
        if (p->grid) {
            auto rows = p->grid.RowDefinitions();
            if (rows.Size() == 0) {
                p->firstRow = RowDefinition();
                p->firstRow.Height(GridLength{1, GridUnitType::Auto});
                rows.Append(p->firstRow);
            }
            auto index = rows.Size();
            p->addedRow = RowDefinition();
            p->addedRow.Height(GridLength{1, GridUnitType::Auto});
            rows.Append(p->addedRow);
            Grid::SetRow(p->actions, index);
            Grid::SetColumnSpan(
                p->actions, std::max(1u, p->grid.ColumnDefinitions().Size()));
            p->grid.Children().Append(p->actions);
        } else if (p->stack)
            p->stack.Children().Append(p->actions);
        {
            std::lock_guard lock(inlineMutex);
            inlineRows.push_back(p);
        }
        p->timer = DispatcherTimer();
        p->timer.Interval(500ms);
        p->tick = p->timer.Tick([weak](auto const&, auto const&) {
            try {
                if (auto q = weak.lock())
                    UpdateInline(q);
            } catch (...) {
            }
        });
        UpdateInline(p);
        if (!p->removed)
            p->timer.Start();
        return true;
    } catch (...) {
        CollapseInline(p);
        throw;
    }
}

struct PendingInline {
    IInspectable sender{nullptr};
    ItemClickEventArgs args{nullptr};
    CoreDispatcher dispatcher{nullptr};
    DispatcherTimer timer{nullptr};
    event_token tick{};
    unsigned attempts = 0;
};
static auto& pendingMutex = *new std::mutex;
static auto& pendingInline = *new std::vector<std::shared_ptr<PendingInline>>;
static void StopPending(std::shared_ptr<PendingInline> const& p) {
    if (p->timer) {
        p->timer.Stop();
        p->timer.Tick(p->tick);
        p->timer = nullptr;
    }
    p->sender = nullptr;
    p->args = nullptr;
    std::lock_guard lock(pendingMutex);
    pendingInline.erase(
        std::remove(pendingInline.begin(), pendingInline.end(), p),
        pendingInline.end());
}
static void CancelPendingOnThread() {
    std::vector<std::shared_ptr<PendingInline>> pending;
    {
        std::lock_guard lock(pendingMutex);
        pending = pendingInline;
    }
    for (auto const& p : pending)
        if (p->dispatcher.HasThreadAccess())
            StopPending(p);
}
static bool KnownBluetooth(IInspectable const& model) {
    return IsBluetoothModel(model);
}
static void RetryInline(IInspectable const& sender,
                        ItemClickEventArgs const& args) {
    auto list = sender.try_as<ListViewBase>();
    if (!list)
        return;
    auto p = std::make_shared<PendingInline>();
    p->sender = sender;
    p->args = args;
    p->dispatcher = list.Dispatcher();
    p->timer = DispatcherTimer();
    p->timer.Interval(50ms);
    std::weak_ptr<PendingInline> weak = p;
    p->tick = p->timer.Tick([weak](auto const&, auto const&) {
        if (auto q = weak.lock()) {
            try {
                if (stopping || !q->sender || !q->args || ++q->attempts > 12) {
                    StopPending(q);
                    return;
                }
                auto list = q->sender.try_as<ListViewBase>();
                auto model = q->args.ClickedItem();
                uint32_t index = 0;
                if (!list || !list.Items().IndexOf(model, index)) {
                    StopPending(q);
                    return;
                }
                if (ToggleInline(q->sender, q->args))
                    StopPending(q);
            } catch (...) {
                Wh_Log(L"Deferred Bluetooth expansion failed");
                StopPending(q);
            }
        }
    });
    {
        std::lock_guard lock(pendingMutex);
        pendingInline.push_back(p);
    }
    p->timer.Start();
}
// Native list items consume RightTapped before bubbling. Hook the verified
// override and create a private flyout on demand, without template changes.
using ExecuteItemFn = void(WINAPI*)(void*, void*);
using RightTapFn = HRESULT(WINAPI*)(void*, void*);
static ExecuteItemFn executeNativeItem = nullptr;
static RightTapFn originalRowTap = nullptr, originalListTap = nullptr;
static void *launcherAddress = nullptr, *launcherCanAddress = nullptr,
            *launcherCommandAddress = nullptr,
            *deviceSettingsCommandAddress = nullptr;
static constexpr GUID launcherIID{
    0xa3904dd0,
    0x96b2,
    0x3120,
    {0xac, 0xdf, 0x4a, 0xeb, 0xaf, 0x4f, 0x7a, 0x45}};
using Windows::UI::Xaml::Input::ICommand;
static ICommand DevicePropertiesCommand(IInspectable const& model) {
    if (!IsBluetoothModel(model))
        return nullptr;
    com_ptr<::IUnknown> q, launcher;
    auto raw = reinterpret_cast<::IUnknown*>(get_abi(model));
    if (FAILED(raw->QueryInterface(vmIID, q.put_void())) ||
        Slot(q, 13) != launcherAddress)
        return nullptr;
    void* v = nullptr;
    if (FAILED(reinterpret_cast<SetGetter>(launcherAddress)(q.get(), &v)) || !v)
        return nullptr;
    IInspectable obj{nullptr};
    attach_abi(obj, v);
    auto u = reinterpret_cast<::IUnknown*>(get_abi(obj));
    if (FAILED(u->QueryInterface(launcherIID, launcher.put_void())) ||
        Slot(launcher, 6) != launcherCommandAddress ||
        Slot(launcher, 7) != launcherCanAddress)
        return nullptr;
    bool can = false;
    if (FAILED(reinterpret_cast<BoolGetter>(launcherCanAddress)(launcher.get(),
                                                                &can)) ||
        !can)
        return nullptr;
    v = nullptr;
    if (FAILED(reinterpret_cast<SetGetter>(launcherCommandAddress)(
            launcher.get(), &v)) ||
        !v)
        return nullptr;
    ICommand command{nullptr};
    attach_abi(command, v);
    return command;
}
static ICommand DeviceSettingsCommand(IInspectable const& model) {
    if (!IsBluetoothModel(model))
        return nullptr;
    com_ptr<::IUnknown> q;
    auto raw = reinterpret_cast<::IUnknown*>(get_abi(model));
    if (FAILED(raw->QueryInterface(privateIID, q.put_void())) ||
        Slot(q, 9) != deviceSettingsCommandAddress)
        return nullptr;
    void* v = nullptr;
    if (FAILED(reinterpret_cast<SetGetter>(deviceSettingsCommandAddress)(
            q.get(), &v)) ||
        !v)
        return nullptr;
    ICommand command{nullptr};
    attach_abi(command, v);
    return command;
}
static void OpenBluetoothSettings() {
    using ShellExecuteFn =
        HINSTANCE(WINAPI*)(HWND, LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR, INT);
    HMODULE shell =
        LoadLibraryExW(L"shell32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!shell)
        return;
    auto launch = reinterpret_cast<ShellExecuteFn>(
        GetProcAddress(shell, "ShellExecuteW"));
    if (launch)
        launch(nullptr, L"open", L"ms-settings:bluetooth", nullptr, nullptr,
               SW_SHOWNORMAL);
    FreeLibrary(shell);
}
static bool TryExecute(ICommand const& command) {
    if (command && command.CanExecute(nullptr)) {
        command.Execute(nullptr);
        return true;
    }
    return false;
}
static void SetMenuIcon(MenuFlyoutItem const& item, wchar_t const* glyph) {
    FontIcon icon;
    icon.FontFamily(Media::FontFamily(L"Segoe Fluent Icons"));
    icon.Glyph(glyph);
    item.Icon(icon);
}
// Matched link icons: identical two diagonal link shapes, with or without
// a central connecting segment. Native PathIcon inherits the menu foreground.
static void SetLinkMenuIcon(MenuFlyoutItem const& item, bool disconnect) {
    try {
        std::wstring data =
            L"F1 M5.9 7.7 L4.5 9.1 C3.8 9.8 3.8 10.9 4.5 11.6 C5.2 12.3 6.3 "
            L"12.3 7 11.6 L8.4 10.2 L9.4 11.2 L8 12.6 C6.75 13.85 4.75 13.85 "
            L"3.5 12.6 C2.25 11.35 2.25 9.35 3.5 8.1 L4.9 6.7 Z M7.6 5.8 L9 "
            L"4.4 C9.7 3.7 10.8 3.7 11.5 4.4 C12.2 5.1 12.2 6.2 11.5 6.9 L10.1 "
            L"8.3 L11.1 9.3 L12.5 7.9 C13.75 6.65 13.75 4.65 12.5 3.4 C11.25 "
            L"2.15 9.25 2.15 8 3.4 L6.6 4.8 Z";
        if (!disconnect)
            data +=
                L" M5.8 9.2 L9.2 5.8 C9.48 5.52 9.92 5.52 10.2 5.8 C10.48 6.08 "
                L"10.48 6.52 10.2 6.8 L6.8 10.2 C6.52 10.48 6.08 10.48 5.8 "
                L"10.2 C5.52 9.92 5.52 9.48 5.8 9.2 Z";
        auto markup =
            std::wstring(
                L"<PathIcon "
                L"xmlns=\"http://schemas.microsoft.com/winfx/2006/xaml/"
                L"presentation\" Width=\"16\" Height=\"16\" Data=\"") +
            data + L"\"/>";
        auto icon = Windows::UI::Xaml::Markup::XamlReader::Load(markup)
                        .try_as<PathIcon>();
        if (icon) {
            item.Icon(icon);
            return;
        }
    } catch (...) {
        Wh_Log(L"Link PathIcon unavailable");
    }
    SetMenuIcon(item, disconnect ? L"\uE711" : L"\uE71B");
}
struct ContextList {
    weak_ref<ListViewBase> list;
    CoreDispatcher dispatcher{nullptr};
    event_token unloaded{};
    MenuFlyout menu{nullptr};
    MenuFlyoutItem link{nullptr}, remove{nullptr}, properties{nullptr};
    event_token linkClick{}, removeClick{}, propertiesClick{};
    bool removed = false;
};
static auto& contextMutex = *new std::mutex;
static auto& contextLists = *new std::vector<std::shared_ptr<ContextList>>;
static void ClearContextMenu(std::shared_ptr<ContextList> const& p) {
    auto attempt = [](auto operation) {
        try {
            operation();
        } catch (...) {
            RetainModuleForProcessLifetime();
        }
    };
    if (p->link)
        attempt([&] { p->link.Click(p->linkClick); });
    if (p->remove)
        attempt([&] { p->remove.Click(p->removeClick); });
    if (p->properties)
        attempt([&] { p->properties.Click(p->propertiesClick); });
    if (p->menu)
        attempt([&] { p->menu.Hide(); });
    p->link = nullptr;
    p->remove = nullptr;
    p->properties = nullptr;
    p->menu = nullptr;
}
static void RemoveContextList(std::shared_ptr<ContextList> const& p) {
    if (p->removed)
        return;
    p->removed = true;
    ClearContextMenu(p);
    if (auto list = p->list.get())
        try {
            list.Unloaded(p->unloaded);
        } catch (...) {
            RetainModuleForProcessLifetime();
        }
    p->list = {};
    std::lock_guard lock(contextMutex);
    contextLists.erase(std::remove(contextLists.begin(), contextLists.end(), p),
                       contextLists.end());
}
static std::shared_ptr<ContextList> GetContextList(ListViewBase const& list) {
    if (stopping || !list)
        return {};
    std::shared_ptr<ContextList> p;
    {
        std::lock_guard lock(contextMutex);
        if (stopping)
            return {};
        for (auto const& q : contextLists)
            if (q->list.get() == list && !q->removed)
                return q;
        p = std::make_shared<ContextList>();
        p->list = make_weak(list);
        p->dispatcher = list.Dispatcher();
        contextLists.push_back(p);
    }
    try {
        std::weak_ptr<ContextList> weak = p;
        p->unloaded = list.Unloaded([weak](auto const&, auto const&) {
            if (auto q = weak.lock())
                try {
                    RemoveContextList(q);
                } catch (...) {
                    RetainModuleForProcessLifetime();
                }
        });
    } catch (...) {
        RemoveContextList(p);
        throw;
    }
    return p;
}
static bool ShowDeviceContext(
    Windows::UI::Xaml::Input::RightTappedRoutedEventArgs const& args) {
    if (stopping || !args)
        return false;
    auto node = args.OriginalSource().try_as<DependencyObject>();
    ListViewItem row{nullptr};
    ListViewBase list{nullptr};
    for (int depth = 0; node && depth < 40; ++depth) {
        if (!row)
            row = node.try_as<ListViewItem>();
        if (row)
            if (auto l = node.try_as<ListViewBase>()) {
                list = l;
                break;
            }
        node = Media::VisualTreeHelper::GetParent(node);
    }
    if (!row || !list)
        return false;
    auto model = row.Content();
    if (!IsBluetoothModel(model) || list.ContainerFromItem(model) != row)
        return false;
    bool paired = false, active = false;
    if (!IsPairedState(model, paired, active))
        return false;
    auto p = GetContextList(list);
    if (!p)
        return false;
    ClearContextMenu(p);
    auto weak = std::weak_ptr<ContextList>(p);
    auto weakModel = make_weak(model);
    auto weakRow = make_weak(row);
    p->menu = MenuFlyout();
    p->link = MenuFlyoutItem();
    p->link.Text(paired ? (active ? Labels().disconnect : Labels().connect)
                        : Labels().pair);
    if (paired)
        SetLinkMenuIcon(p->link, active);
    else
        SetMenuIcon(p->link, L"\uE702");
    p->linkClick =
        p->link.Click([weak, weakModel, weakRow](auto const&, auto const&) {
            try {
                auto q = weak.lock();
                auto m = weakModel.get();
                auto row = weakRow.get();
                if (stopping || !q || q->removed || !m || !row ||
                    row.Content() != m)
                    return;
                auto list = q->list.get();
                if (!list || list.ContainerFromItem(m) != row)
                    return;
                bool paired = false, active = false;
                if (!IsPairedState(m, paired, active))
                    return;
                if (paired) {
                    Identity i;
                    if (GetIdentity(get_abi(m), i, &active))
                        Enqueue(i, !active);
                } else if (executeNativeItem)
                    executeNativeItem(get_abi(list), get_abi(m));
            } catch (...) {
                Wh_Log(L"Bluetooth context action failed");
            }
        });
    p->menu.Items().Append(p->link);
    if (paired) {
        p->remove = MenuFlyoutItem();
        p->remove.Text(Labels().remove);
        SetMenuIcon(p->remove, L"\uE74D");
        p->removeClick = p->remove.Click(
            [weak, weakModel, weakRow](auto const&, auto const&) {
                try {
                    auto q = weak.lock();
                    auto m = weakModel.get();
                    auto row = weakRow.get();
                    if (stopping || !q || q->removed || !m || !row ||
                        row.Content() != m)
                        return;
                    auto list = q->list.get();
                    if (!list || list.ContainerFromItem(m) != row)
                        return;
                    Identity i;
                    if (GetIdentity(get_abi(m), i))
                        EnqueueUnpair(i);
                } catch (...) {
                    Wh_Log(L"Bluetooth context remove failed");
                }
            });
        p->menu.Items().Append(p->remove);
        {
            p->menu.Items().Append(MenuFlyoutSeparator());
            p->properties = MenuFlyoutItem();
            auto advanced = DevicePropertiesCommand(model);
            p->properties.Text(
                advanced && advanced.CanExecute(nullptr)
                    ? ShellString(L"ContextMenuWiFiProperties", L"Properties",
                                  false, true)
                    : ShellString(L"LaunchDeviceSettingsPage/Content",
                                  L"Open device settings"));
            SetMenuIcon(p->properties, L"\uE946");
            p->propertiesClick = p->properties.Click(
                [weak, weakModel, weakRow](auto const&, auto const&) {
                    try {
                        auto q = weak.lock();
                        auto m = weakModel.get();
                        auto row = weakRow.get();
                        if (stopping || !q || q->removed || !m || !row ||
                            row.Content() != m)
                            return;
                        auto list = q->list.get();
                        if (!list || list.ContainerFromItem(m) != row)
                            return;
                        if (!TryExecute(DevicePropertiesCommand(m)) &&
                            !TryExecute(DeviceSettingsCommand(m)))
                            OpenBluetoothSettings();
                    } catch (...) {
                        Wh_Log(L"Bluetooth native properties action failed");
                    }
                });
            p->menu.Items().Append(p->properties);
        }
    }
    p->menu.ShowAt(row, args.GetPosition(row));
    args.Handled(true);
    Wh_Log(L"Bluetooth context menu opened");
    return true;
}
static HRESULT HandleRightTap(RightTapFn original, void* self, void* event) {
    if (!stopping && event)
        try {
            Windows::UI::Xaml::Input::RightTappedRoutedEventArgs args{nullptr};
            copy_from_abi(args, event);
            if (args.Handled())
                return S_OK;
            if (ShowDeviceContext(args))
                return S_OK;
        } catch (hresult_error const& e) {
            Wh_Log(L"Bluetooth right tap error 0x%08X",
                   static_cast<unsigned>(e.code().value));
        } catch (...) {
            Wh_Log(L"Bluetooth right tap failed");
        }
    return original(self, event);
}
static HRESULT WINAPI RowTapHook(void* self, void* event) {
    return HandleRightTap(originalRowTap, self, event);
}
static HRESULT WINAPI ListTapHook(void* self, void* event) {
    return HandleRightTap(originalListTap, self, event);
}
static void WINAPI ItemClickHook(void* sender, void* args) {
    bool bluetooth = false;
    if (!stopping) {
        try {
            IInspectable s{nullptr}, a{nullptr};
            copy_from_abi(s, sender);
            copy_from_abi(a, args);
            auto event = a.try_as<ItemClickEventArgs>();
            if (event) {
                bluetooth = KnownBluetooth(event.ClickedItem());
                if (bluetooth) {
                    CancelPendingOnThread();
                    if (!ToggleInline(s, event))
                        RetryInline(s, event);
                    return;
                }
            }
        } catch (...) {
            Wh_Log(
                L"Bluetooth inline row failed; native action suppressed for "
                L"recognized Bluetooth items");
            if (bluetooth)
                return;
        }
    }
    origItemClick(sender, args);
}

static bool CheckPdb(HMODULE module, GUID const& expected);
static bool Hook(HMODULE module) {
    constexpr GUID pdb{0x54ef3eb2,
                       0xa5af,
                       0x6ca8,
                       {0xfc, 0xe6, 0x2c, 0xd9, 0x72, 0xad, 0x0d, 0x20}};
    if (!CheckPdb(module, pdb)) {
        Wh_Log(L"Unsupported DevicesFlowUI build");
        return false;
    }
    auto base = reinterpret_cast<unsigned char*>(module);
    pairedAddress = base + 0x1AA740;
    stateAddress = base + 0x1AA720;
    nameAddress = base + 0x1AA6E0;
    idAddress = base + 0xE4DE0;
    deviceTypeAddress = base + 0x1AA6C0;
    executeNativeItem = reinterpret_cast<ExecuteItemFn>(base + 0x675F8);
    bool item = Wh_SetFunctionHook(base + 0x679B0,
                                   reinterpret_cast<void*>(ItemClickHook),
                                   reinterpret_cast<void**>(&origItemClick));
    launcherAddress = base + 0x1AA660;
    launcherCanAddress = base + 0xE4250;
    launcherCommandAddress = base + 0xE42A0;
    deviceSettingsCommandAddress = base + 0xE4E80;
    if (item) {
        Wh_SetFunctionHook(base + 0x78F34, reinterpret_cast<void*>(RowTapHook),
                           reinterpret_cast<void**>(&originalRowTap));
        Wh_SetFunctionHook(base + 0x78E64, reinterpret_cast<void*>(ListTapHook),
                           reinterpret_cast<void**>(&originalListTap));
    }
    return item;
}
static constexpr GUID deviceBaseIID{
    0xa67a4b35,
    0xf931,
    0x421a,
    {0x8d, 0x6f, 0x62, 0xab, 0xea, 0x43, 0x29, 0x3e}};
using SettingBool = bool(WINAPI*)(void*);
using SettingInvoke = void(WINAPI*)(void*, void*, void*);
static SettingBool origApplicable = nullptr, origEnabled = nullptr;
static SettingInvoke origInvoke = nullptr;

// SettingsHandlers_Devices build-specific layout. The RSDS identity must match
// before accessing the lock or device pointer.
static bool SettingsInfo(void* self,
                         Identity* identity,
                         bool* connected,
                         bool* busy) {
    auto bytes = static_cast<unsigned char*>(self);
    auto lock = reinterpret_cast<PSRWLOCK>(bytes + 0xb0);
    com_ptr<::IUnknown> device;
    AcquireSRWLockShared(lock);
    auto raw = *reinterpret_cast<::IUnknown**>(bytes + 0xb8);
    if (raw)
        raw->QueryInterface(deviceBaseIID, device.put_void());
    ReleaseSRWLockShared(lock);
    if (!device)
        return false;
    using IntGetter = HRESULT(WINAPI*)(void*, int*);
    using StringGetter = HRESULT(WINAPI*)(void*, void**);
    int type = 0;
    bool paired = false, active = false, inProgress = false;
    if (FAILED(reinterpret_cast<IntGetter>(Slot(device, 8))(device.get(),
                                                            &type)) ||
        type != 3 ||
        FAILED(reinterpret_cast<BoolGetter>(Slot(device, 30))(device.get(),
                                                              &paired)) ||
        !paired ||
        FAILED(reinterpret_cast<BoolGetter>(Slot(device, 9))(device.get(),
                                                             &active)) ||
        FAILED(reinterpret_cast<BoolGetter>(Slot(device, 10))(device.get(),
                                                              &inProgress)))
        return false;
    void* id = nullptr;
    if (FAILED(reinterpret_cast<StringGetter>(Slot(device, 6))(device.get(),
                                                               &id)) ||
        !id)
        return false;
    hstring idString;
    attach_abi(idString, id);
    std::wstring key = Str(idString);
    if (key.empty())
        return false;
    if (identity)
        identity->ids.push_back(key);
    if (connected)
        *connected = active;
    if (busy)
        *busy = inProgress;
    return true;
}
static bool WINAPI ApplicableHook(void* self) {
    if (origApplicable(self))
        return true;
    if (stopping)
        return false;
    try {
        bool ok = SettingsInfo(self, nullptr, nullptr, nullptr);
        if (ok)
            Wh_Log(L"Native Bluetooth action enabled for paired device");
        return ok;
    } catch (...) {
        return false;
    }
}
static bool WINAPI EnabledHook(void* self) {
    if (stopping || origApplicable(self))
        return origEnabled(self);
    try {
        bool busy = false;
        if (SettingsInfo(self, nullptr, nullptr, &busy))
            return !busy;
    } catch (...) {
    }
    return origEnabled(self);
}
static void WINAPI InvokeHook(void* self, void* window, void* rect) {
    if (stopping || origApplicable(self)) {
        origInvoke(self, window, rect);
        return;
    }
    try {
        Identity i;
        bool active = false, busy = false;
        if (SettingsInfo(self, &i, &active, &busy)) {
            if (!busy)
                Enqueue(i, !active);
            return;
        }
    } catch (...) {
    }
    origInvoke(self, window, rect);
}
static bool CheckPdb(HMODULE module, GUID const& expected) {
    auto b = reinterpret_cast<const unsigned char*>(module);
    auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(b);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE)
        return false;
    auto nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(b + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE)
        return false;
    auto dd = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG];
    if (!dd.VirtualAddress || !dd.Size)
        return false;
    auto dirs =
        reinterpret_cast<const IMAGE_DEBUG_DIRECTORY*>(b + dd.VirtualAddress);
    for (size_t i = 0; i < dd.Size / sizeof(*dirs); ++i) {
        auto const& d = dirs[i];
        if (d.Type != IMAGE_DEBUG_TYPE_CODEVIEW || d.SizeOfData < 24 ||
            !d.AddressOfRawData)
            continue;
        auto cv = b + d.AddressOfRawData;
        if (memcmp(cv, "RSDS", 4) == 0 && memcmp(cv + 4, &expected, 16) == 0)
            return true;
    }
    return false;
}
static bool HookSettings(HMODULE module) {
    constexpr GUID pdb{0xb743be98,
                       0xa836,
                       0x73dd,
                       {0x2c, 0xb8, 0x06, 0x01, 0x4b, 0xbf, 0x0b, 0x6c}};
    if (!CheckPdb(module, pdb)) {
        Wh_Log(L"Unsupported SettingsHandlers_Devices build");
        return false;
    }
    WH_FIND_SYMBOL_OPTIONS options{sizeof(options), nullptr, TRUE};
    WH_FIND_SYMBOL sym{};
    HANDLE h = Wh_FindFirstSymbol(module, &options, &sym);
    if (!h)
        return false;
    void *a = nullptr, *e = nullptr, *i = nullptr;
    do {
        if (!sym.symbolDecorated)
            continue;
        std::wstring n = sym.symbolDecorated;
        if (n ==
            L"?get@?QISettingItem@DataModel@SystemSettings@@IsApplicable@"
            L"DeviceConnectAction@DevicesHandler@3@UE$AAA_NXZ")
            a = sym.address;
        if (n ==
            L"?get@?QISettingItem@DataModel@SystemSettings@@IsEnabled@"
            L"DeviceConnectAction@DevicesHandler@3@UE$AAA_NXZ")
            e = sym.address;
        if (n ==
            L"?Invoke@?QISettingItem@DataModel@SystemSettings@@"
            L"DeviceConnectAction@DevicesHandler@3@UE$AAAXPE$AAVCoreWindow@"
            L"Core@UI@Windows@@VRect@Foundation@9@@Z")
            i = sym.address;
    } while (Wh_FindNextSymbol(h, &sym));
    Wh_FindCloseSymbol(h);
    if (!a || !e || !i) {
        Wh_Log(L"Settings symbols not found");
        return false;
    }
    if (!Wh_SetFunctionHook(a, reinterpret_cast<void*>(ApplicableHook),
                            reinterpret_cast<void**>(&origApplicable)))
        return false;
    if (!Wh_SetFunctionHook(e, reinterpret_cast<void*>(EnabledHook),
                            reinterpret_cast<void**>(&origEnabled)))
        return false;
    if (!Wh_SetFunctionHook(i, reinterpret_cast<void*>(InvokeHook),
                            reinterpret_cast<void**>(&origInvoke)))
        return false;
    Wh_Log(L"Native Settings Bluetooth hooks installed");
    return true;
}

static HANDLE hookWorker = nullptr;
static bool shellMode = false;
static bool shellHooked = false;
static DWORD WINAPI BluetoothWorkerProc(void*) {
    Worker();
    return 0;
}
static DWORD WINAPI HookWorkerProc(void*) {
    while (!stopping) {
        if (auto m = GetModuleHandleW(L"DevicesFlowUI.dll")) {
            if (!stopping && Hook(m) && !stopping)
                Wh_ApplyHookOperations();
            return 0;
        }
        Sleep(100);
    }
    return 0;
}
static void RetainModuleForProcessLifetime() {
    HMODULE self = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
        reinterpret_cast<LPCWSTR>(&RetainModuleForProcessLifetime), &self);
}
static bool StopThread(HANDLE& h, DWORD timeout) {
    if (!h)
        return true;
    bool ok = WaitForSingleObject(h, timeout) == WAIT_OBJECT_0;
    if (!ok)
        RetainModuleForProcessLifetime();
    CloseHandle(h);
    h = nullptr;
    return ok;
}
BOOL Wh_ModInit() {
    stopping = false;
    wchar_t exe[MAX_PATH]{};
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    if (_wcsicmp(
            wcsrchr(exe, wchar_t(92)) ? wcsrchr(exe, wchar_t(92)) + 1 : exe,
            L"SystemSettings.exe") == 0) {
        auto m = GetModuleHandleW(L"SettingsHandlers_Devices.dll");
        if (!m)
            m = LoadLibraryExW(L"SettingsHandlers_Devices.dll", nullptr,
                               LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!m || !HookSettings(m))
            return FALSE;
    } else {
        shellMode = true;
        if (auto m = GetModuleHandleW(L"DevicesFlowUI.dll"))
            shellHooked = Hook(m);
    }
    // A native handle has no terminating C++ destructor during shell exit.
    worker = CreateThread(nullptr, 0, BluetoothWorkerProc, nullptr, 0, nullptr);
    return worker != nullptr;
}
void Wh_ModAfterInit() {
    if (shellMode && !shellHooked)
        hookWorker =
            CreateThread(nullptr, 0, HookWorkerProc, nullptr, 0, nullptr);
}
template <typename T, typename F>
static void CleanupOnDispatcher(std::shared_ptr<T> const& p, F cleanup) {
    try {
        if (p->dispatcher.HasThreadAccess()) {
            cleanup(p);
            return;
        }
        auto action = p->dispatcher.RunAsync(
            CoreDispatcherPriority::Normal, [p, cleanup] {
                try {
                    cleanup(p);
                } catch (...) {
                    RetainModuleForProcessLifetime();
                }
            });
        // Never block the engine indefinitely on a suspended or closing UI.
        if (action.wait_for(250ms) != AsyncStatus::Completed)
            RetainModuleForProcessLifetime();
    } catch (...) {
        RetainModuleForProcessLifetime();
    }
}
void Wh_ModBeforeUninit() {
    stopping = true;
    workCv.notify_all();
    StopThread(hookWorker, 1000);
    std::vector<std::shared_ptr<PendingInline>> pending;
    {
        std::lock_guard lock(pendingMutex);
        pending = pendingInline;
    }
    for (auto const& p : pending)
        CleanupOnDispatcher(p, StopPending);
    std::vector<std::shared_ptr<InlineRow>> expanded;
    {
        std::lock_guard lock(inlineMutex);
        expanded = inlineRows;
    }
    for (auto const& p : expanded)
        CleanupOnDispatcher(p, CollapseInline);
    std::vector<std::shared_ptr<ContextList>> menus;
    {
        std::lock_guard lock(contextMutex);
        menus = contextLists;
    }
    for (auto const& p : menus)
        CleanupOnDispatcher(p, RemoveContextList);
    StopThread(worker, 1500);
    {
        std::lock_guard lock(workMutex);
        queue.clear();
    }
}
