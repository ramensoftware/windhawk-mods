// ==WindhawkMod==
// @id              bluetooth-device-actions
// @name            Bluetooth Device Actions
// @name:pl-PL      Akcje urządzeń Bluetooth
// @description     Connect supported Bluetooth devices, and disconnect or remove paired devices directly from Quick Settings.
// @description:pl-PL Łączenie obsługiwanych urządzeń Bluetooth oraz rozłączanie i usuwanie sparowanych urządzeń bezpośrednio w szybkich ustawieniach.
// @version         1.0.0
// @author          juliazero
// @github          https://github.com/juliazero
// @include         SystemSettings.exe
// @include         ShellHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lbthprops -luser32 -lshlwapi -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Bluetooth Device Actions

Adds native Connect actions for supported Bluetooth devices, and Disconnect and
Remove actions for paired devices in Windows 11 Quick Settings, including game
controllers.

Click a device to expand its actions, or right-click it to open the context
menu. Connect is shown only when Windows reports a native connection action;
Disconnect is shown for connected devices. Both preserve pairing. Remove
immediately removes the pairing, without a confirmation step.

The buttons use native Windows controls and localized system labels.

In Settings > Bluetooth & devices, the mod also exposes Disconnect
for connected paired non-audio Bluetooth devices. Native actions are unchanged.

![Expanded Bluetooth device actions and context menu (English-translated
preview)](https://raw.githubusercontent.com/juliazero/Bluetooth-Device-Actions/52660b8e79d8f0638a2e57ae3b3ae7c19f8a0900/assets/bluetooth-device-actions-preview.webp)

_English-language preview adapted from a screenshot._

## Compatibility

This mod uses symbol-resolved private Windows interfaces with runtime layout
checks. Tested on Windows 11 x64 build 26300 with Windhawk 1.7.3. Other Windows
builds may work if the required symbols and layouts are recognized. Some
Bluetooth devices initiate their own connections; no synthetic SDP or GATT
connection requests are made. LE disconnect
uses a private Bluetooth driver request and is enabled when the installed
bthport.sys matches a recognized request layout. Driver implementations from
Windows builds 22000, 22621, 26100 and 28000 were checked offline; other
versions may also work. Unknown layouts are rejected.

Source and issues:
[GitHub](https://github.com/juliazero/Bluetooth-Device-Actions).
*/
// ==/WindhawkModReadme==

#include <windows.h>
#undef GetCurrentTime
#include <bluetoothapis.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Data.h>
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
#include <optional>
#include <string>
#include <vector>

using namespace winrt;
using namespace Windows::Foundation;
using namespace Windows::Foundation::Collections;
using namespace Windows::Devices::Enumeration;
using namespace Windows::Devices::Bluetooth;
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
    bool unpair = false;
    std::shared_ptr<std::atomic_bool> completed;
};
static std::mutex workMutex;
static std::condition_variable workCv;
static std::deque<Work> queue;
static HANDLE worker = nullptr;
static bool Enqueue(Identity const& i,
                    bool unpair = false,
                    std::shared_ptr<std::atomic_bool> completed = {}) {
    std::lock_guard lock(workMutex);
    if (stopping)
        return false;
    queue.push_back({i, unpair, std::move(completed)});
    workCv.notify_one();
    return true;
}
template <typename T>
static T Await(IAsyncOperation<T> const& op) {
    auto status = op.Status();
    for (int i = 0; i < 120 && !stopping && status == AsyncStatus::Started;
         ++i) {
        Sleep(100);
        status = op.Status();
    }
    if (stopping || status == AsyncStatus::Started) {
        op.Cancel();
        throw hresult_error(
            HRESULT_FROM_WIN32(stopping ? ERROR_CANCELLED : ERROR_TIMEOUT));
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
// The Classic disconnect IOCTL is documented by the WDK.
// The private extended disconnect request uses a transport flag at offset 0
// and BTH_ADDR at offset 8. Check the installed driver implementation rather
// than rejecting every Windows update with a different version number.
static bool MatchesBytes(const unsigned char* data,
                         size_t size,
                         std::initializer_list<int> pattern) {
    return size >= pattern.size() &&
           std::equal(pattern.begin(), pattern.end(), data,
                      [](int expected, unsigned char actual) {
                          return expected < 0 || expected == actual;
                      });
}

static bool HasLeDisconnectHandler(const unsigned char* data, size_t size) {
    // Verified x64 variants of the extended IOCTL handler. The signatures
    // cover the control code, IRP SystemBuffer, flags, address offset, allowed
    // transport mask, mutually exclusive transports, and Classic flag branch.
    // Only relative jumps and the local stack slot are wildcards.
    const std::initializer_list<int> variants[] = {
        {0x3D, 0xD8, 0,    0x41, 0,    0x0F, 0x85, -1,   -1,   -1,   -1,
         0x49, 0x8B, 0x46, 0x18, 0x8B, 0x18, 0x48, 0x8D, 0x78, 8,    0xF7,
         0xC3, 0xFF, 0x3F, 0xFF, 0xFF, 0x0F, 0x85, -1,   -1,   -1,   -1,
         0x81, 0xFB, 0,    0xC0, 0,    0,    0x0F, 0x84, -1,   -1,   -1,
         -1,   0x44, 0x8B, 0xFB, 0x89, 0x5C, 0x24, -1,   0x41, 0x81, 0xE7,
         0,    0x40, 0,    0,    0x74, -1},
        {0x3D, 0xD8, 0,    0x41, 0,    0x0F, 0x85, -1,   -1, -1,   -1,   0x48,
         0x8B, 0x45, 0x18, 0x8B, 0x18, 0x48, 0x8D, 0x78, 8,  0xF7, 0xC3, 0xFF,
         0x3F, 0xFF, 0xFF, 0x0F, 0x85, -1,   -1,   -1,   -1, 0x81, 0xFB, 0,
         0xC0, 0,    0,    0x0F, 0x84, -1,   -1,   -1,   -1, 0x8B, 0xEB, 0x89,
         0x5C, 0x24, -1,   0x81, 0xE5, 0,    0x40, 0,    0,  0x74, -1},
        {0x3D, 0xD8, 0,    0x41, 0,    0x0F, 0x85, -1,   -1,   -1, -1,   0x4C,
         0x8B, 0x47, 0x18, 0x41, 0x8B, 0x30, 0x49, 0x8D, 0x78, 8,  0xF7, 0xC6,
         0xFF, 0x3F, 0xFF, 0xFF, 0x0F, 0x85, -1,   -1,   -1,   -1, 0x81, 0xFE,
         0,    0xC0, 0,    0,    0x0F, 0x84, -1,   -1,   -1,   -1, 0x8B, 0xDE,
         0x81, 0xE3, 0,    0x40, 0,    0,    0x74, -1},
    };

    for (size_t offset = 0; offset < size; ++offset) {
        if (data[offset] != 0x3D)
            continue;
        for (size_t i = 0; i < ARRAYSIZE(variants); ++i) {
            auto pattern = variants[i];
            if (!MatchesBytes(data + offset, size - offset, pattern))
                continue;
            // Follow the conditional branch to the LE path, where bit 15
            // of the same transport flags must be tested. Some variants
            // save the flags to a local stack slot first.
            auto next = offset + pattern.size();
            int displacement = static_cast<signed char>(data[next - 1]);
            if (displacement < 0 ||
                static_cast<size_t>(displacement) >= size - next)
                continue;
            auto le = next + displacement;
            if (MatchesBytes(data + le, size - le, {0x89, 0x5C, 0x24, -1}))
                le += 4;
            if (le <= size &&
                MatchesBytes(data + le, size - le,
                             {0x0F, 0xBA, i == 2 ? 0xE6 : 0xE3, 0x0F}))
                return true;
        }
    }
    return false;
}

// Inspect executable sections of the on-disk PE without loading driver code.
static bool HasLeDisconnectLayout(const std::vector<unsigned char>& file) {
    auto read = [&]<typename T>(size_t offset, T& value) {
        if (offset > file.size() || sizeof(value) > file.size() - offset)
            return false;
        memcpy(&value, file.data() + offset, sizeof(value));
        return true;
    };
    IMAGE_DOS_HEADER dos{};
    if (!read(0, dos) || dos.e_magic != IMAGE_DOS_SIGNATURE || dos.e_lfanew < 0)
        return false;
    IMAGE_NT_HEADERS64 nt{};
    size_t peOffset = dos.e_lfanew;
    if (!read(peOffset, nt) || nt.Signature != IMAGE_NT_SIGNATURE ||
        nt.FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 ||
        nt.OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC ||
        nt.FileHeader.SizeOfOptionalHeader != sizeof(IMAGE_OPTIONAL_HEADER64))
        return false;
    size_t sectionOffset = peOffset + sizeof(nt);
    for (unsigned i = 0; i < nt.FileHeader.NumberOfSections; ++i) {
        IMAGE_SECTION_HEADER section{};
        if (!read(sectionOffset, section))
            return false;
        sectionOffset += sizeof(section);
        if (!(section.Characteristics & IMAGE_SCN_MEM_EXECUTE) ||
            !section.SizeOfRawData)
            continue;
        size_t start = section.PointerToRawData;
        size_t size = std::min(section.SizeOfRawData, section.Misc.VirtualSize);
        if (start > file.size() || size > file.size() - start)
            return false;
        if (HasLeDisconnectHandler(file.data() + start, size))
            return true;
    }
    return false;
}

static bool CheckLeDisconnectDriver() {
    wchar_t system[MAX_PATH]{};
    auto length = GetSystemDirectoryW(system, ARRAYSIZE(system));
    if (!length || length >= ARRAYSIZE(system))
        return false;
    auto path = std::wstring(system) + L"\\drivers\\bthport.sys";
    HANDLE handle = CreateFileW(path.c_str(), GENERIC_READ,
                                FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr,
                                OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (handle == INVALID_HANDLE_VALUE)
        return false;
    LARGE_INTEGER size{};
    bool ok = GetFileSizeEx(handle, &size) && size.QuadPart > 0 &&
              size.QuadPart <= 16 * 1024 * 1024;
    std::vector<unsigned char> data;
    if (ok) {
        try {
            data.resize(static_cast<size_t>(size.QuadPart));
        } catch (...) {
            CloseHandle(handle);
            throw;
        }
        DWORD bytes = 0;
        ok = ReadFile(handle, data.data(), static_cast<DWORD>(data.size()),
                      &bytes, nullptr) &&
             bytes == data.size();
    }
    CloseHandle(handle);
    return ok && HasLeDisconnectLayout(data);
}
// Cache the on-disk layout check once per loaded mod instance in each process.
static bool VerifiedLeDisconnectDriver() {
    static const bool verified = CheckLeDisconnectDriver();
    return verified;
}

static bool RadioDisconnect(unsigned long long address, bool le) {
    if (le && !VerifiedLeDisconnectDriver()) {
        Wh_Log(L"LE disconnect skipped: driver layout is not verified");
        return false;
    }
    BLUETOOTH_FIND_RADIO_PARAMS p{sizeof(p)};
    HANDLE radio = nullptr;
    auto f = BluetoothFindFirstRadio(&p, &radio);
    if (!f)
        return false;
    bool ok = false;
    do {
        DWORD n = 0;
        if (le) {
            // Undocumented extended BthPort disconnect: LE transport flag and
            // an aligned BTH_ADDR, from the verified driver implementation.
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
static bool WaitDisconnected(hstring const& id) {
    auto props =
        single_threaded_vector<hstring>({L"System.Devices.Aep.IsConnected"});
    for (int i = 0; i < 6 && !stopping; ++i) {
        try {
            auto d = Await(DeviceInformation::CreateFromIdAsync(
                id, props, DeviceInformationKind::AssociationEndpoint));
            if (d && State(d) == 0)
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
    if (State(target->info) == 0)
        return;
    auto id = target->info.Id();
    unsigned long long address = 0;
    if (!target->address.empty())
        address = std::stoull(target->address, nullptr, 16);
    else if (target->le) {
        auto d = Await(BluetoothLEDevice::FromIdAsync(id));
        if (d) {
            address = d.BluetoothAddress();
            d.Close();
        }
    } else {
        auto d = Await(BluetoothDevice::FromIdAsync(id));
        if (d) {
            address = d.BluetoothAddress();
            d.Close();
        }
    }
    bool requested =
        address && !stopping && RadioDisconnect(address, target->le);
    bool verified = !stopping && WaitDisconnected(id);
    if (!stopping)
        Wh_Log(L"Bluetooth disconnect: request=%d, observed=%d", requested,
               verified);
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
                if (stopping) {
                    if (w.completed)
                        *w.completed = true;
                    break;
                }
                Wh_Log(L"Bluetooth error 0x%08X: %s",
                       static_cast<unsigned>(e.code().value),
                       e.message().c_str());
                MessageBeep(MB_ICONWARNING);
            } catch (...) {
                if (!stopping)
                    Wh_Log(L"Bluetooth operation failed");
            }
            if (w.completed)
                *w.completed = true;
        }
        uninit_apartment();
    } catch (...) {
        if (!stopping)
            Wh_Log(L"Worker initialization failed");
        std::lock_guard lock(workMutex);
        for (auto const& w : queue)
            if (w.completed)
                *w.completed = true;
        queue.clear();
    }
}

#if defined(__x86_64__) || defined(_M_X64)
struct Instruction {
    const unsigned char* address;
    size_t length;

    bool Matches(std::initializer_list<unsigned char> bytes) const {
        return length >= bytes.size() &&
               std::equal(bytes.begin(), bytes.end(), address);
    }
    int32_t Displacement(size_t offset) const {
        int32_t value = 0;
        if (offset + sizeof(value) <= length)
            memcpy(&value, address + offset, sizeof(value));
        return value;
    }
};

// Bound decoding by the symbol's x64 unwind entry and real instruction
// boundaries. Never scan arbitrary memory or infer offsets from a build number.
static std::vector<Instruction> FunctionInstructions(void* function,
                                                     size_t limit = 512) {
    if (!function)
        return {};
    DWORD64 imageBase = 0;
    auto address = reinterpret_cast<DWORD64>(function);
    auto entry = RtlLookupFunctionEntry(address, &imageBase, nullptr);
    if (!entry || imageBase + entry->BeginAddress != address ||
        entry->EndAddress <= entry->BeginAddress)
        return {};
    auto begin = static_cast<const unsigned char*>(function);
    auto length =
        std::min<size_t>(entry->EndAddress - entry->BeginAddress, limit);
    std::vector<Instruction> result;
    for (size_t offset = 0; offset < length;) {
        WH_DISASM_RESULT instruction{};
        if (!Wh_Disasm(const_cast<unsigned char*>(begin + offset),
                       &instruction) ||
            !instruction.length || instruction.length > 15 ||
            instruction.length > length - offset)
            break;
        result.push_back({begin + offset, instruction.length});
        offset += instruction.length;
    }
    return result;
}

static bool IsObjectOffset(int32_t value) {
    return value >= 0x30 && value <= 0x1000 && value % sizeof(void*) == 0;
}

// The getter loads the device from the same field for two distinct virtual
// calls (slots 31 and 33). Accept only when both sequences agree and the
// prologue saves the incoming this pointer in RDI.
static size_t DecodeModelDeviceOffset(void* getter) {
    auto code = FunctionInstructions(getter);
    bool savedThis = false;
    int32_t offset = 0;
    unsigned matches = 0;
    for (size_t i = 0; i + 5 < code.size(); ++i) {
        auto const& ins = code[i];
        if (ins.address - static_cast<const unsigned char*>(getter) < 80 &&
            ins.Matches({0x48, 0x8B, 0xF9}))
            savedThis = true;
        if (!savedThis || ins.length != 7 || !ins.Matches({0x48, 0x8B, 0x8F}) ||
            !code[i + 1].Matches({0x44, 0x89, 0x65}) ||
            !code[i + 2].Matches({0x48, 0x8B, 0x01}) ||
            !code[i + 3].Matches({0x48, 0x8D, 0x55}) ||
            !code[i + 4].Matches({0x48, 0x8B, 0x80}) ||
            !code[i + 5].Matches({0xE8}))
            continue;
        auto slot = code[i + 4].Displacement(3);
        if (slot != 31 * sizeof(void*) && slot != 33 * sizeof(void*))
            continue;
        auto candidate = ins.Displacement(3);
        if (!IsObjectOffset(candidate) || (offset && offset != candidate))
            return 0;
        offset = candidate;
        matches |= slot == 31 * sizeof(void*) ? 1 : 2;
    }
    return matches == 3 ? offset : 0;
}

static bool IsSharedLockAcquire(Instruction const& call) {
    if (call.length != 6 || !call.Matches({0xFF, 0x15}))
        return false;
    void* target = nullptr;
    auto cell = call.address + 6 + call.Displacement(2);
    MEMORY_BASIC_INFORMATION memory{};
    if (!VirtualQuery(cell, &memory, sizeof(memory)) ||
        memory.State != MEM_COMMIT ||
        (memory.Protect & (PAGE_GUARD | PAGE_NOACCESS)) ||
        reinterpret_cast<uintptr_t>(cell) + sizeof(target) >
            reinterpret_cast<uintptr_t>(memory.BaseAddress) + memory.RegionSize)
        return false;
    memcpy(&target, cell, sizeof(target));
    auto kernel = GetModuleHandleW(L"kernel32.dll");
    auto ntdll = GetModuleHandleW(L"ntdll.dll");
    return target &&
           ((kernel && target == reinterpret_cast<void*>(GetProcAddress(
                                     kernel, "AcquireSRWLockShared"))) ||
            (ntdll && target == reinterpret_cast<void*>(GetProcAddress(
                                    ntdll, "RtlAcquireSRWLockShared"))));
}

static size_t DecodeSettingsLockOffset(void* getter) {
    auto code = FunctionInstructions(getter, 96);
    for (size_t i = 0; i + 2 < code.size(); ++i) {
        auto const& ins = code[i];
        if (ins.length != 7 || !ins.Matches({0x48, 0x8D, 0x99}))
            continue;
        size_t j = i + 1;
        if (code[j].Matches({0x48, 0x8B, 0xF9}))
            ++j;
        if (j + 1 >= code.size() || !code[j].Matches({0x48, 0x8B, 0xCB}) ||
            !IsSharedLockAcquire(code[j + 1]))
            continue;
        auto offset = ins.Displacement(3);
        if (IsObjectOffset(offset))
            return offset;
    }
    return 0;
}

static size_t DecodeSettingsDeviceOffset(void* applicable) {
    auto code = FunctionInstructions(applicable);
    bool savedThis = false;
    int32_t offset = 0;
    unsigned uses = 0;
    for (size_t i = 0; i + 3 < code.size(); ++i) {
        auto const& ins = code[i];
        if (ins.address - static_cast<const unsigned char*>(applicable) < 32 &&
            ins.Matches({0x48, 0x8B, 0xF9}))
            savedThis = true;
        if (!savedThis || ins.length != 7)
            continue;
        // First use passes the device to a helper with the class identifier.
        if (ins.Matches({0x48, 0x8B, 0x97}) &&
            code[i + 1].Matches({0x40, 0xB6, 0x01}) &&
            code[i + 2].Matches({0x40, 0x8A, 0xCE}) &&
            code[i + 3].Matches({0xE8})) {
            auto candidate = ins.Displacement(3);
            if (!IsObjectOffset(candidate) || (offset && offset != candidate))
                return 0;
            offset = candidate;
        }
        // Subsequent calls take this same device as their first argument.
        if (offset && ins.Matches({0x48, 0x8B, 0x8F}) &&
            code[i + 1].Matches({0xE8}) && ins.Displacement(3) == offset)
            ++uses;
    }
    return uses >= 2 ? offset : 0;
}
#else
static size_t DecodeModelDeviceOffset(void*) {
    return 0;
}
static size_t DecodeSettingsLockOffset(void*) {
    return 0;
}
static size_t DecodeSettingsDeviceOffset(void*) {
    return 0;
}
#endif

// Private native view model ABI. Resolve functions from symbols and fail closed
// when interface identities or vtable slots do not match.
static constexpr GUID vmIID{0xe2f808f4,
                            0xafa1,
                            0x36c2,
                            {0xb4, 0xac, 0x8b, 0x9c, 0x49, 0xc1, 0xaa, 0x4d}};
static constexpr GUID privateIID{
    0xf8d738af,
    0x064a,
    0x3273,
    {0xbf, 0xc9, 0x5c, 0xed, 0x7c, 0x5b, 0x75, 0x34}};
static void* nativeBusyAddress = nullptr;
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
static void* deviceIdentifierImpl = nullptr;
static size_t modelDeviceOffset = 0;
static constexpr GUID modelDeviceBaseIID{
    0xa67a4b35,
    0xf931,
    0x421a,
    {0x8d, 0x6f, 0x62, 0xab, 0xea, 0x43, 0x29, 0x3e}};
static com_ptr<::IUnknown> NativeDeviceBase(com_ptr<::IUnknown> const& model) {
    // Only read the private field if it was decoded from the verified getter.
    if (!model || !modelDeviceOffset || !deviceIdentifierImpl ||
        Slot(model, 11) != idAddress || Slot(model, 19) != deviceIdentifierImpl)
        return {};
    auto raw = *reinterpret_cast<::IUnknown**>(
        reinterpret_cast<unsigned char*>(model.get()) + modelDeviceOffset);
    com_ptr<::IUnknown> device;
    if (raw)
        raw->QueryInterface(modelDeviceBaseIID, device.put_void());
    return device;
}

static void ReadNativeDeviceId(com_ptr<::IUnknown> const& model,
                               Identity& identity) {
    auto device = NativeDeviceBase(model);
    if (!device)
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
static bool NativeBusy(IInspectable const& v) {
    if (!v || !nativeBusyAddress)
        return false;
    com_ptr<::IUnknown> q;
    auto u = reinterpret_cast<::IUnknown*>(get_abi(v));
    bool busy = false;
    return SUCCEEDED(u->QueryInterface(vmIID, q.put_void())) &&
           Slot(q, 15) == nativeBusyAddress &&
           SUCCEEDED(reinterpret_cast<BoolGetter>(nativeBusyAddress)(q.get(),
                                                                     &busy)) &&
           busy;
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
    hstring disconnecting, removing, connected, disconnected, paired;
};
static hstring ShellString(wchar_t const* key,
                           wchar_t const* fallback,
                           bool settings = false,
                           bool network = false) {
    wchar_t windows[MAX_PATH]{}, buffer[512]{};
    auto n = GetSystemWindowsDirectoryW(windows, MAX_PATH);
    if (n && n < MAX_PATH) {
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
        if (SUCCEEDED(SHLoadIndirectString(uri.c_str(), buffer,
                                           ARRAYSIZE(buffer), nullptr)) &&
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
        ShellString(L"RemoveDevice/Content", L"Remove"),
        ShellString(L"Disconnecting", L"Disconnecting"),
        ShellString(L"Removing", L"Removing device"),
        ShellString(L"Connected", L"Connected"),
        ShellString(L"Disconnected", L"Not connected"),
        ShellString(L"Paired", L"Paired")};
    return labels;
}

using ItemClickFn = void(WINAPI*)(void*, void*);
static ItemClickFn origItemClick = nullptr;
using GetNativeCommandFn = void*(WINAPI*)(void*);
static GetNativeCommandFn getNativeCommand = nullptr;
using ExecuteItemFn = void(WINAPI*)(void*, void*);
static ExecuteItemFn executeNativeItem = nullptr;

// Match the native Settings DeviceConnectAction applicability check.
// DeviceCapability is a property of the device, not its current interaction
// or UI state. IDeviceBase (fixed IID) exposes it at slot 22.
static Input::ICommand NativeConnectCommand(ListViewBase const& list,
                                            IInspectable const& model) {
    if (!getNativeCommand || !executeNativeItem || !list || !model ||
        NativeBusy(model))
        return nullptr;
    com_ptr<::IUnknown> vm;
    auto raw = reinterpret_cast<::IUnknown*>(get_abi(model));
    if (FAILED(raw->QueryInterface(privateIID, vm.put_void())))
        return nullptr;
    auto device = NativeDeviceBase(vm);
    if (!device)
        return nullptr;
    using IntGetter = HRESULT(WINAPI*)(void*, int*);
    int type = 0, capability = 0;
    if (FAILED(reinterpret_cast<IntGetter>(Slot(device, 8))(device.get(),
                                                            &type)) ||
        type != 3 ||
        FAILED(reinterpret_cast<IntGetter>(Slot(device, 22))(device.get(),
                                                             &capability)) ||
        capability != 2)
        return nullptr;
    auto dependency = list.as<DependencyObject>();
    Input::ICommand command{nullptr};
    attach_abi(command, getNativeCommand(get_abi(dependency)));
    if (!command || !command.CanExecute(model))
        return nullptr;
    return command;
}

static bool CanNativeConnect(ListViewBase const& list,
                             IInspectable const& model) {
    try {
        return !!NativeConnectCommand(list, model);
    } catch (...) {
        return false;
    }
}

static bool TryNativeConnect(ListViewBase const& list,
                             IInspectable const& model) {
    if (!NativeConnectCommand(list, model))
        return false;
    Wh_Log(L"Using native Bluetooth connection command");
    executeNativeItem(get_abi(list), get_abi(model));
    return true;
}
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
static std::mutex uiDispatcherMutex;
[[clang::no_destroy]] static std::optional<std::vector<CoreDispatcher>>
    uiDispatchers{std::in_place};

static void RememberDispatcher(CoreDispatcher const& dispatcher) {
    std::lock_guard lock(uiDispatcherMutex);
    if (!stopping && dispatcher &&
        std::find(uiDispatchers->begin(), uiDispatchers->end(), dispatcher) ==
            uiDispatchers->end())
        uiDispatchers->push_back(dispatcher);
}

enum class Operation { Disconnect, Remove };
struct ProgressRow {
    weak_ref<ListViewItem> row;
    weak_ref<IInspectable> model;
    CoreDispatcher dispatcher{nullptr};
    std::shared_ptr<std::atomic_bool> completed =
        std::make_shared<std::atomic_bool>(false);
    Operation operation = Operation::Disconnect;
    TextBlock nativeStatus{nullptr}, status{nullptr};
    Controls::Panel parent{nullptr};
    IInspectable oldVisibility{nullptr};
    bool nativeHidden = false, removed = false;
    DispatcherTimer timer{nullptr};
    event_token tick{}, unloaded{}, changed{};
};

static std::mutex progressMutex;
[[clang::no_destroy]] static std::optional<
    std::vector<std::shared_ptr<ProgressRow>>> progressRows{std::in_place};

static hstring ProgressLabel(Operation operation) {
    auto const& labels = Labels();
    return operation == Operation::Remove ? labels.removing
                                          : labels.disconnecting;
}

static std::shared_ptr<ProgressRow> FindProgress(ListViewItem const& row,
                                                 IInspectable const& model) {
    std::lock_guard lock(progressMutex);
    for (auto const& p : *progressRows)
        if (p->dispatcher.HasThreadAccess() && !p->removed &&
            p->row.get() == row && p->model.get() == model)
            return p;
    return {};
}

static TextBlock FindNativeStatus(DependencyObject const& node, int depth = 0) {
    if (!node || depth > 16)
        return nullptr;
    if (auto text = node.try_as<TextBlock>();
        text && text.Visibility() == Visibility::Visible) {
        auto const& labels = Labels();
        auto value = Str(text.Text());
        auto connected = Str(labels.connected);
        // Prefer the actual DeviceStatus binding; text is a fallback for
        // compiled XAML templates and battery-bearing connection labels.
        auto expression = text.GetBindingExpression(TextBlock::TextProperty());
        if (expression) {
            auto path = expression.ParentBinding().Path();
            if (path &&
                Str(path.Path()).find(L"DeviceStatus") != std::wstring::npos)
                return text;
        }
        if (value == Str(labels.disconnected) || value == Str(labels.paired) ||
            value == connected ||
            (!connected.empty() && value.starts_with(connected + L",")))
            return text;
    }
    int count = Media::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; ++i)
        if (auto status = FindNativeStatus(
                Media::VisualTreeHelper::GetChild(node, i), depth + 1))
            return status;
    return nullptr;
}

static void RemoveProgress(std::shared_ptr<ProgressRow> const& p) {
    if (p->removed)
        return;
    p->removed = true;
    auto attempt = [](auto operation) {
        try {
            operation();
        } catch (...) {
            Wh_Log(L"Bluetooth progress cleanup failed");
        }
    };
    attempt([&] {
        if (p->timer)
            p->timer.Stop();
    });
    attempt([&] {
        if (p->timer)
            p->timer.Tick(p->tick);
    });
    if (auto row = p->row.get()) {
        attempt([&] { row.Unloaded(p->unloaded); });
        attempt([&] { row.DataContextChanged(p->changed); });
    }
    attempt([&] {
        uint32_t index = 0;
        if (p->parent && p->status &&
            p->parent.Children().IndexOf(p->status, index))
            p->parent.Children().RemoveAt(index);
    });
    attempt([&] {
        if (p->nativeHidden && p->nativeStatus &&
            p->nativeStatus.Visibility() == Visibility::Collapsed) {
            if (p->oldVisibility == DependencyProperty::UnsetValue())
                p->nativeStatus.ClearValue(UIElement::VisibilityProperty());
            else
                p->nativeStatus.SetValue(UIElement::VisibilityProperty(),
                                         p->oldVisibility);
        }
    });
    p->timer = nullptr;
    p->status = nullptr;
    p->nativeStatus = nullptr;
    p->parent = nullptr;
    p->oldVisibility = nullptr;
    p->row = {};
    p->model = {};
    std::lock_guard lock(progressMutex);
    auto& rows = *progressRows;
    rows.erase(std::remove(rows.begin(), rows.end(), p), rows.end());
}

static void ShowProgressStatus(std::shared_ptr<ProgressRow> const& p,
                               ListViewItem const& row) {
    auto native = FindNativeStatus(row);
    if (!native || native.Visibility() != Visibility::Visible ||
        native.GetBindingExpression(UIElement::VisibilityProperty()))
        return;
    auto parent =
        Media::VisualTreeHelper::GetParent(native).try_as<Controls::Panel>();
    if (!parent || (!parent.try_as<Grid>() && !parent.try_as<StackPanel>()))
        return;
    uint32_t index = 0;
    if (!parent.Children().IndexOf(native, index))
        return;
    p->nativeStatus = native;
    p->parent = parent;
    p->oldVisibility = native.ReadLocalValue(UIElement::VisibilityProperty());
    p->status = TextBlock();
    auto status = p->status;
    status.Style(native.Style());
    status.FontFamily(native.FontFamily());
    status.FontSize(native.FontSize());
    status.FontWeight(native.FontWeight());
    status.Foreground(native.Foreground());
    status.Margin(native.Margin());
    status.HorizontalAlignment(native.HorizontalAlignment());
    status.VerticalAlignment(native.VerticalAlignment());
    status.TextTrimming(native.TextTrimming());
    status.Text(ProgressLabel(p->operation));
    status.IsHitTestVisible(false);
    if (parent.try_as<Grid>()) {
        Grid::SetRow(status, Grid::GetRow(native));
        Grid::SetColumn(status, Grid::GetColumn(native));
        Grid::SetRowSpan(status, Grid::GetRowSpan(native));
        Grid::SetColumnSpan(status, Grid::GetColumnSpan(native));
    }
    parent.Children().InsertAt(index, status);
    native.Visibility(Visibility::Collapsed);
    p->nativeHidden = true;
}

static bool StartProgress(ListViewItem const& row,
                          IInspectable const& model,
                          Identity const& identity,
                          Operation operation) {
    if (stopping || FindProgress(row, model))
        return false;
    auto p = std::make_shared<ProgressRow>();
    p->row = make_weak(row);
    p->model = make_weak(model);
    p->dispatcher = row.Dispatcher();
    p->operation = operation;
    RememberDispatcher(p->dispatcher);
    {
        std::lock_guard lock(progressMutex);
        if (stopping)
            return false;
        progressRows->push_back(p);
    }
    try {
        std::weak_ptr<ProgressRow> weak = p;
        p->unloaded = row.Unloaded([weak](auto const&, auto const&) {
            if (auto q = weak.lock())
                RemoveProgress(q);
        });
        p->changed = row.DataContextChanged([weak](auto const&, auto const&) {
            if (auto q = weak.lock()) {
                auto r = q->row.get();
                if (!r || r.Content() != q->model.get())
                    RemoveProgress(q);
            }
        });
        try {
            ShowProgressStatus(p, row);
        } catch (...) {
            Wh_Log(L"Native Bluetooth progress display failed");
        }
        Wh_Log(L"Bluetooth operation status: native=%d", p->nativeHidden);
        p->timer = DispatcherTimer();
        p->timer.Interval(100ms);
        p->tick = p->timer.Tick([weak](auto const&, auto const&) {
            if (auto q = weak.lock()) {
                try {
                    auto r = q->row.get();
                    if (stopping || *q->completed || !r ||
                        r.Content() != q->model.get())
                        RemoveProgress(q);
                } catch (...) {
                    RemoveProgress(q);
                }
            }
        });
        p->timer.Start();
        if (!Enqueue(identity, operation == Operation::Remove, p->completed)) {
            RemoveProgress(p);
            return false;
        }
        return true;
    } catch (...) {
        RemoveProgress(p);
        throw;
    }
}

static std::mutex inlineMutex;
[[clang::no_destroy]] static std::optional<
    std::vector<std::shared_ptr<InlineRow>>> inlineRowsStorage{std::in_place};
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

static void CollapseInline(std::shared_ptr<InlineRow> const& p) {
    if (p->removed)
        return;
    p->removed = true;
    // Each event is revoked independently, even if a stale XAML object throws.
    auto attempt = [](auto operation) {
        try {
            operation();
        } catch (...) {
            Wh_Log(L"Bluetooth UI cleanup operation failed");
        }
    };
    attempt([&] {
        if (p->timer)
            p->timer.Stop();
    });
    attempt([&] {
        if (p->timer)
            p->timer.Tick(p->tick);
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
    inlineRowsStorage->erase(
        std::remove(inlineRowsStorage->begin(), inlineRowsStorage->end(), p),
        inlineRowsStorage->end());
}
static void UpdateInline(std::shared_ptr<InlineRow> const& p) {
    IInspectable model{nullptr};
    bool paired = false, active = false;
    if (!SameInlineModel(p, model) || !IsPairedState(model, paired, active)) {
        CollapseInline(p);
        return;
    }
    auto const& labels = Labels();
    auto progress = FindProgress(p->row.get(), model);
    if (progress || NativeBusy(model)) {
        p->previousState = -1;
        p->link.IsEnabled(false);
        p->pair.IsEnabled(false);
        // If a template has no usable native status element, still show
        // progress on the action that initiated the operation.
        if (progress && !progress->nativeHidden) {
            auto button =
                progress->operation == Operation::Remove ? p->pair : p->link;
            button.Content(box_value(ProgressLabel(progress->operation)));
        }
        return;
    }
    p->link.IsEnabled(true);
    p->pair.IsEnabled(true);
    bool showLink =
        paired &&
        (active || CanNativeConnect(p->sender.try_as<ListViewBase>(), model));
    int state = (paired ? 1 : 0) | (active ? 2 : 0) | (showLink ? 4 : 0);
    if (state == p->previousState)
        return;
    p->previousState = state;
    p->link.Visibility(showLink ? Visibility::Visible : Visibility::Collapsed);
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
    if (FindProgress(row, model) || NativeBusy(model))
        return true;
    // Non-audio Bluetooth rows use a different template and need not pass
    // through BluetoothDeviceTileSelector. Validate the actual device class.
    std::vector<std::shared_ptr<InlineRow>> old;
    {
        std::lock_guard lock(inlineMutex);
        for (auto const& p : *inlineRowsStorage)
            if (p->dispatcher.HasThreadAccess())
                old.push_back(p);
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
    RememberDispatcher(p->dispatcher);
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
    {
        std::lock_guard lock(inlineMutex);
        if (stopping)
            return false;
        inlineRowsStorage->push_back(p);
    }
    try {
        std::weak_ptr<InlineRow> weak = p;
        p->linkClick = p->link.Click([weak](auto const&, auto const&) {
            try {
                if (auto q = weak.lock()) {
                    IInspectable m{nullptr};
                    Identity i;
                    bool active = false;
                    bool paired = false;
                    if (!SameInlineModel(q, m) ||
                        !IsPairedState(m, paired, active) || !paired ||
                        NativeBusy(m))
                        return;
                    if (!active) {
                        TryNativeConnect(q->sender.try_as<ListViewBase>(), m);
                    } else if (GetIdentity(get_abi(m), i, &active) && active) {
                        if (auto row = q->row.get())
                            StartProgress(row, m, i, Operation::Disconnect);
                    }
                    if (!q->removed)
                        UpdateInline(q);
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
                    if (!SameInlineModel(q, m) ||
                        !IsPairedState(m, paired, active))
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
                            if (auto row = q->row.get())
                                StartProgress(row, m, i, Operation::Remove);
                            UpdateInline(q);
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
static std::mutex pendingMutex;
[[clang::no_destroy]] static std::optional<
    std::vector<std::shared_ptr<PendingInline>>> pendingInlineStorage{
    std::in_place};
static void StopPending(std::shared_ptr<PendingInline> const& p) {
    if (p->timer) {
        try {
            p->timer.Stop();
        } catch (...) {
            Wh_Log(L"Deferred Bluetooth timer stop failed");
        }
        try {
            p->timer.Tick(p->tick);
        } catch (...) {
            Wh_Log(L"Deferred Bluetooth timer handler removal failed");
        }
        p->timer = nullptr;
    }
    p->sender = nullptr;
    p->args = nullptr;
    std::lock_guard lock(pendingMutex);
    pendingInlineStorage->erase(std::remove(pendingInlineStorage->begin(),
                                            pendingInlineStorage->end(), p),
                                pendingInlineStorage->end());
}
static void CancelPendingOnThread() {
    std::vector<std::shared_ptr<PendingInline>> pending;
    {
        std::lock_guard lock(pendingMutex);
        for (auto const& p : *pendingInlineStorage)
            if (p->dispatcher.HasThreadAccess())
                pending.push_back(p);
    }
    for (auto const& p : pending)
        if (p->dispatcher.HasThreadAccess())
            StopPending(p);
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
    RememberDispatcher(p->dispatcher);
    p->timer = DispatcherTimer();
    p->timer.Interval(50ms);
    {
        std::lock_guard lock(pendingMutex);
        if (stopping)
            return;
        pendingInlineStorage->push_back(p);
    }
    try {
        std::weak_ptr<PendingInline> weak = p;
        p->tick = p->timer.Tick([weak](auto const&, auto const&) {
            if (auto q = weak.lock()) {
                try {
                    if (stopping || !q->sender || !q->args ||
                        ++q->attempts > 12) {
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
        p->timer.Start();
    } catch (...) {
        StopPending(p);
        throw;
    }
}
// Native list items consume RightTapped before bubbling. Hook the verified
// override and create a private flyout on demand, without template changes.
using RightTapFn = HRESULT(WINAPI*)(void*, void*);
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
    ShellExecuteW(nullptr, L"open", L"ms-settings:bluetooth", nullptr, nullptr,
                  SW_SHOWNORMAL);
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
static std::mutex contextMutex;
[[clang::no_destroy]] static std::optional<
    std::vector<std::shared_ptr<ContextList>>> contextListsStorage{
    std::in_place};
static void ClearContextMenu(std::shared_ptr<ContextList> const& p) {
    auto attempt = [](auto operation) {
        try {
            operation();
        } catch (...) {
            Wh_Log(L"Bluetooth UI cleanup operation failed");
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
            Wh_Log(L"Bluetooth UI cleanup operation failed");
        }
    p->list = {};
    std::lock_guard lock(contextMutex);
    contextListsStorage->erase(std::remove(contextListsStorage->begin(),
                                           contextListsStorage->end(), p),
                               contextListsStorage->end());
}
static std::shared_ptr<ContextList> GetContextList(ListViewBase const& list) {
    if (stopping || !list)
        return {};
    std::shared_ptr<ContextList> p;
    {
        std::lock_guard lock(contextMutex);
        if (stopping)
            return {};
        for (auto const& q : *contextListsStorage)
            if (q->list.get() == list && !q->removed)
                return q;
        p = std::make_shared<ContextList>();
        p->list = make_weak(list);
        p->dispatcher = list.Dispatcher();
        RememberDispatcher(p->dispatcher);
        contextListsStorage->push_back(p);
    }
    try {
        std::weak_ptr<ContextList> weak = p;
        p->unloaded = list.Unloaded([weak](auto const&, auto const&) {
            if (auto q = weak.lock())
                try {
                    RemoveContextList(q);
                } catch (...) {
                    Wh_Log(L"Bluetooth UI cleanup operation failed");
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
    if (FindProgress(row, model) || NativeBusy(model)) {
        args.Handled(true);
        return true;
    }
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
    if (!paired || active || CanNativeConnect(list, model)) {
        p->link = MenuFlyoutItem();
        p->link.Text(paired ? (active ? Labels().disconnect : Labels().connect)
                            : Labels().pair);
        if (paired)
            SetLinkMenuIcon(p->link, active);
        else
            SetMenuIcon(p->link, L"\uE702");
        p->linkClick =
            p->link.Click([weak, weakModel, weakRow, wasPaired = paired,
                           wasActive = active](auto const&, auto const&) {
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
                    if (!IsPairedState(m, paired, active) ||
                        paired != wasPaired || active != wasActive ||
                        NativeBusy(m) || FindProgress(row, m))
                        return;
                    if (paired) {
                        if (!active) {
                            TryNativeConnect(list, m);
                        } else {
                            Identity i;
                            if (GetIdentity(get_abi(m), i, &active) && active)
                                StartProgress(row, m, i, Operation::Disconnect);
                        }
                    } else if (executeNativeItem)
                        executeNativeItem(get_abi(list), get_abi(m));
                } catch (...) {
                    Wh_Log(L"Bluetooth context action failed");
                }
            });
        p->menu.Items().Append(p->link);
    }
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
                        StartProgress(row, m, i, Operation::Remove);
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
                bluetooth = IsBluetoothModel(event.ClickedItem());
                if (bluetooth) {
                    if (auto list = s.try_as<ListViewBase>())
                        RememberDispatcher(list.Dispatcher());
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

static bool Hook(HMODULE module) {
    const WindhawkUtils::SYMBOL_HOOK devicesFlowUIDllHooks[] = {
        {{L"public: static struct Windows::UI::Xaml::Input::ICommand ^ __cdecl "
          L"DevicesFlowUI::View::ListViewItemClickCommand::GetCommand(class "
          L"Windows::UI::Xaml::DependencyObject ^)"},
         &getNativeCommand,
         nullptr,
         true},
        {{L"[thunk]:public: virtual long __cdecl "
          L"DevicesFlowUI::ViewModel::ConnectableDeviceViewModel::["
          L"DevicesFlowUI::ViewModel::IConnectableDeviceViewModel]::__abi_"
          L"DevicesFlowUI_ViewModel_IConnectableDeviceViewModel____abi_get_"
          L"IsActionInProgress`adjustor{16}' (bool *)"},
         &nativeBusyAddress,
         nullptr,
         true},
        {{L"private: static void __cdecl "
          L"DevicesFlowUI::View::ListViewItemClickCommand::OnItemClick(class "
          L"Platform::Object ^,class "
          L"Windows::UI::Xaml::Controls::ItemClickEventArgs ^)"},
         &origItemClick,
         ItemClickHook},
        {{L"public: virtual long __cdecl "
          L"DevicesFlowUI::View::NoKeyboardFocusListViewItem::[Windows::UI::"
          L"Xaml::Controls::IControlOverrides]::__abi_Windows_UI_Xaml_Controls_"
          L"IControlOverrides____abi_OnRightTapped(class "
          L"Windows::UI::Xaml::Input::RightTappedRoutedEventArgs ^)"},
         &originalRowTap,
         RowTapHook},
        {{L"public: virtual long __cdecl "
          L"DevicesFlowUI::View::NoKeyboardFocusListView::[Windows::UI::Xaml::"
          L"Controls::IControlOverrides]::__abi_Windows_UI_Xaml_Controls_"
          L"IControlOverrides____abi_OnRightTapped(class "
          L"Windows::UI::Xaml::Input::RightTappedRoutedEventArgs ^)"},
         &originalListTap,
         ListTapHook},
        {{L"[thunk]:public: virtual long __cdecl "
          L"DevicesFlowUI::ViewModel::ConnectableDeviceViewModel::["
          L"DevicesFlowUI::ViewModel::IConnectableDeviceViewModel]::__abi_"
          L"DevicesFlowUI_ViewModel_IConnectableDeviceViewModel____abi_get_"
          L"IsPaired`adjustor{16}' (bool *)"},
         &pairedAddress},
        {{L"[thunk]:public: virtual long __cdecl "
          L"DevicesFlowUI::ViewModel::ConnectableDeviceViewModel::["
          L"DevicesFlowUI::ViewModel::IConnectableDeviceViewModel]::__abi_"
          L"DevicesFlowUI_ViewModel_IConnectableDeviceViewModel____abi_get_"
          L"IsDeviceConnected`adjustor{16}' (bool *)"},
         &stateAddress},
        {{L"[thunk]:public: virtual long __cdecl "
          L"DevicesFlowUI::ViewModel::ConnectableDeviceViewModel::["
          L"DevicesFlowUI::ViewModel::IConnectableDeviceViewModel]::__abi_"
          L"DevicesFlowUI_ViewModel_IConnectableDeviceViewModel____abi_get_"
          L"FriendlyNameProperties`adjustor{16}' (class "
          L"Windows::Foundation::Collections::ValueSet ^ *)"},
         &nameAddress},
        {{L"public: virtual long __cdecl "
          L"DevicesFlowUI::ViewModel::ConnectableDeviceViewModel::["
          L"DevicesFlowUI::ViewModel::__"
          L"IConnectableDeviceViewModelPublicNonVirtuals]::__abi_DevicesFlowUI_"
          L"ViewModel___IConnectableDeviceViewModelPublicNonVirtuals____abi_"
          L"get_DeviceIdentifierProperties(class "
          L"Windows::Foundation::Collections::ValueSet ^ *)"},
         &idAddress},
        {{L"public: virtual class Windows::Foundation::Collections::ValueSet ^ "
          L"__cdecl "
          L"DevicesFlowUI::ViewModel::ConnectableDeviceViewModel::"
          L"DeviceIdentifierProperties::[DevicesFlowUI::ViewModel::__"
          L"IConnectableDeviceViewModelPublicNonVirtuals::"
          L"DeviceIdentifierProperties]::get(void)"},
         &deviceIdentifierImpl,
         nullptr,
         true},
        {{L"[thunk]:public: virtual long __cdecl "
          L"DevicesFlowUI::ViewModel::ConnectableDeviceViewModel::["
          L"DevicesFlowUI::ViewModel::IConnectableDeviceViewModel]::__abi_"
          L"DevicesFlowUI_ViewModel_IConnectableDeviceViewModel____abi_get_"
          L"DeviceType`adjustor{16}' (enum DeviceFlows::DataModel::DeviceClass "
          L"*)"},
         &deviceTypeAddress},
        {{L"public: static void __cdecl "
          L"DevicesFlowUI::View::ListViewItemClickCommand::ExecuteItemCommand("
          L"class Platform::Object ^,class Platform::Object ^)"},
         &executeNativeItem},
        {{L"[thunk]:public: virtual long __cdecl "
          L"DevicesFlowUI::ViewModel::ConnectableDeviceViewModel::["
          L"DevicesFlowUI::ViewModel::IConnectableDeviceViewModel]::__abi_"
          L"DevicesFlowUI_ViewModel_IConnectableDeviceViewModel____abi_get_"
          L"AdvancedPageLauncherViewModel`adjustor{16}' (class "
          L"DevicesFlowUI::ViewModel::DevicesFlowViewModelBase ^ *)"},
         &launcherAddress},
        {{L"public: virtual long __cdecl "
          L"DevicesFlowUI::ViewModel::BluetoothAdvancedPageLauncherViewModel::["
          L"DevicesFlowUI::ViewModel::__"
          L"IBluetoothAdvancedPageLauncherViewModelPublicNonVirtuals]::__abi_"
          L"DevicesFlowUI_ViewModel___"
          L"IBluetoothAdvancedPageLauncherViewModelPublicNonVirtuals____abi_"
          L"get_CanLaunchAdvancedPage(bool *)"},
         &launcherCanAddress},
        {{L"public: virtual long __cdecl "
          L"DevicesFlowUI::ViewModel::BluetoothAdvancedPageLauncherViewModel::["
          L"DevicesFlowUI::ViewModel::__"
          L"IBluetoothAdvancedPageLauncherViewModelPublicNonVirtuals]::__abi_"
          L"DevicesFlowUI_ViewModel___"
          L"IBluetoothAdvancedPageLauncherViewModelPublicNonVirtuals____abi_"
          L"get_LaunchAdvancedPageCommand(struct "
          L"Windows::UI::Xaml::Input::ICommand ^ *)"},
         &launcherCommandAddress},
        {{L"public: virtual long __cdecl "
          L"DevicesFlowUI::ViewModel::ConnectableDeviceViewModel::["
          L"DevicesFlowUI::ViewModel::__"
          L"IConnectableDeviceViewModelPublicNonVirtuals]::__abi_DevicesFlowUI_"
          L"ViewModel___IConnectableDeviceViewModelPublicNonVirtuals____abi_"
          L"get_LaunchDeviceSettingsPageCommand(struct "
          L"Windows::UI::Xaml::Input::ICommand ^ *)"},
         &deviceSettingsCommandAddress},
    };
    if (!WindhawkUtils::HookSymbols(module, devicesFlowUIDllHooks,
                                    ARRAYSIZE(devicesFlowUIDllHooks)))
        return false;
    modelDeviceOffset = DecodeModelDeviceOffset(deviceIdentifierImpl);
    Wh_Log(L"DevicesFlowUI symbols resolved, device field offset: 0x%zx",
           modelDeviceOffset);
    return true;
}
using SettingBool = bool(WINAPI*)(void*);
using SettingInvoke = void(WINAPI*)(void*, void*, void*);
static SettingBool origApplicable = nullptr, origEnabled = nullptr;
static SettingInvoke origInvoke = nullptr;

static size_t settingsLockOffset = 0;
static size_t settingsDeviceOffset = 0;

// The offsets must be validated from the symbol-resolved methods before use.
static bool SettingsInfo(void* self,
                         Identity* identity,
                         bool* connected,
                         bool* busy) {
    if (!self || !settingsLockOffset || !settingsDeviceOffset)
        return false;
    auto bytes = static_cast<unsigned char*>(self);
    auto lock = reinterpret_cast<PSRWLOCK>(bytes + settingsLockOffset);
    com_ptr<::IUnknown> device;
    AcquireSRWLockShared(lock);
    auto raw = *reinterpret_cast<::IUnknown**>(bytes + settingsDeviceOffset);
    if (raw)
        raw->QueryInterface(modelDeviceBaseIID, device.put_void());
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
        bool active = false;
        bool ok = SettingsInfo(self, nullptr, &active, nullptr) && active;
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
        bool active = false, busy = false;
        if (SettingsInfo(self, nullptr, &active, &busy))
            return active && !busy;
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
            if (active && !busy)
                Enqueue(i);
            return;
        }
    } catch (...) {
    }
    origInvoke(self, window, rect);
}
static bool HookSettings(HMODULE module) {
    SettingBool applicableAddress = nullptr, enabledAddress = nullptr;
    SettingInvoke invokeAddress = nullptr;
    const WindhawkUtils::SYMBOL_HOOK settingsHandlers_DevicesDllHooks[] = {
        {{L"public: virtual bool __cdecl "
          L"SystemSettings::DevicesHandler::DeviceConnectAction::IsApplicable::"
          L"[SystemSettings::DataModel::ISettingItem]::get(void)"},
         &applicableAddress},
        {{L"public: virtual bool __cdecl "
          L"SystemSettings::DevicesHandler::DeviceConnectAction::IsEnabled::["
          L"SystemSettings::DataModel::ISettingItem]::get(void)"},
         &enabledAddress},
        {{L"public: virtual void __cdecl "
          L"SystemSettings::DevicesHandler::DeviceConnectAction::["
          L"SystemSettings::DataModel::ISettingItem]::Invoke(class "
          L"Windows::UI::Core::CoreWindow ^,class Windows::Foundation::Rect)"},
         &invokeAddress},
    };
    if (!WindhawkUtils::HookSymbols(
            module, settingsHandlers_DevicesDllHooks,
            ARRAYSIZE(settingsHandlers_DevicesDllHooks)))
        return false;
    auto applicable = reinterpret_cast<void*>(applicableAddress);
    auto enabled = reinterpret_cast<void*>(enabledAddress);
    auto lock = DecodeSettingsLockOffset(applicable);
    auto device = DecodeSettingsDeviceOffset(applicable);
    // Both getters must use the same SRW lock and the device pointer must be
    // the immediately following field. Unknown layouts are not modified.
    if (!lock || lock != DecodeSettingsLockOffset(enabled) ||
        device != lock + sizeof(SRWLOCK)) {
        Wh_Log(
            L"Settings device layout not recognized (lock 0x%zx, device 0x%zx)",
            lock, device);
        return false;
    }
    settingsLockOffset = lock;
    settingsDeviceOffset = device;
    if (!WindhawkUtils::SetFunctionHook(applicableAddress, ApplicableHook,
                                        &origApplicable) ||
        !WindhawkUtils::SetFunctionHook(enabledAddress, EnabledHook,
                                        &origEnabled) ||
        !WindhawkUtils::SetFunctionHook(invokeAddress, InvokeHook, &origInvoke))
        return false;
    Wh_Log(L"Settings symbols resolved, lock 0x%zx, device 0x%zx", lock,
           device);
    return true;
}
static bool shellMode = false;
static std::atomic<int> moduleHookState{0};
static std::mutex hookInstallMutex;

using LoadLibraryExFn = HMODULE(WINAPI*)(LPCWSTR, HANDLE, DWORD);
static LoadLibraryExFn originalLoadLibraryEx = nullptr;

static wchar_t const* TargetModule() {
    return shellMode ? L"DevicesFlowUI.dll" : L"SettingsHandlers_Devices.dll";
}

static bool HookTargetModule(HMODULE module, bool applyNow) {
    // Resolving symbols can itself load DLLs.
    if (stopping || moduleHookState.load() != 0)
        return moduleHookState.load() == 2;
    std::lock_guard lock(hookInstallMutex);
    if (stopping || moduleHookState.load() != 0)
        return moduleHookState.load() == 2;
    moduleHookState = 1;
    bool ok = shellMode ? Hook(module) : HookSettings(module);
    if (ok && applyNow)
        ok = Wh_ApplyHookOperations();
    moduleHookState = ok ? 2 : 3;
    Wh_Log(L"Bluetooth target hooks %s", ok ? L"installed" : L"failed");
    return ok;
}

static HMODULE WINAPI LoadLibraryExHook(LPCWSTR path,
                                        HANDLE file,
                                        DWORD flags) {
    auto result = originalLoadLibraryEx(path, file, flags);
    if (result && !stopping && moduleHookState.load() == 0 &&
        !(flags &
          (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE |
           LOAD_LIBRARY_AS_IMAGE_RESOURCE)) &&
        result == GetModuleHandleW(TargetModule())) {
        HookTargetModule(result, true);
    }
    return result;
}

static bool InitializeHooks() {
    if (auto module = GetModuleHandleW(TargetModule()))
        return HookTargetModule(module, false);
    auto kernelBase = GetModuleHandleW(L"kernelbase.dll");
    auto loadLibraryEx = kernelBase
                             ? reinterpret_cast<LoadLibraryExFn>(
                                   GetProcAddress(kernelBase, "LoadLibraryExW"))
                             : nullptr;
    if (!loadLibraryEx ||
        !WindhawkUtils::SetFunctionHook(loadLibraryEx, LoadLibraryExHook,
                                        &originalLoadLibraryEx))
        return false;
    if (auto module = GetModuleHandleW(TargetModule()))
        return HookTargetModule(module, false);
    Wh_Log(L"Waiting for %s", TargetModule());
    return true;
}

static DWORD WINAPI BluetoothWorkerProc(void*) {
    Worker();
    return 0;
}

BOOL Wh_ModInit() {
    wchar_t exe[MAX_PATH]{};
    GetModuleFileNameW(nullptr, exe, ARRAYSIZE(exe));
    auto filename = wcsrchr(exe, L'\\');
    shellMode =
        _wcsicmp(filename ? filename + 1 : exe, L"SystemSettings.exe") != 0;
    stopping = false;
    if (!InitializeHooks())
        return FALSE;
    worker = CreateThread(nullptr, 0, BluetoothWorkerProc, nullptr, 0, nullptr);
    return worker != nullptr;
}

void Wh_ModAfterInit() {
    if (auto module = GetModuleHandleW(TargetModule()))
        HookTargetModule(module, true);
}

template <typename F>
static bool CleanupOnDispatcher(CoreDispatcher const& dispatcher, F cleanup) {
    try {
        if (dispatcher.HasThreadAccess()) {
            cleanup();
            return true;
        }
        auto completed = std::make_shared<std::atomic_bool>(false);
        auto action = dispatcher.RunAsync(
            CoreDispatcherPriority::High, [cleanup, completed] {
                try {
                    cleanup();
                    *completed = true;
                } catch (...) {
                    Wh_Log(L"Bluetooth UI teardown failed");
                }
            });
        // Do not unload this module while a dispatched callback can still run.
        while (action.Status() == AsyncStatus::Started)
            Sleep(1);
        return action.Status() == AsyncStatus::Completed && completed->load();
    } catch (...) {
        Wh_Log(L"Bluetooth UI dispatcher unavailable during teardown");
        return false;
    }
}

template <typename T>
static void CollectDispatchers(std::mutex& mutex,
                               std::vector<std::shared_ptr<T>> const& items,
                               std::vector<CoreDispatcher>& dispatchers) {
    std::lock_guard lock(mutex);
    for (auto const& item : items) {
        auto dispatcher = item->dispatcher;
        if (dispatcher && std::find(dispatchers.begin(), dispatchers.end(),
                                    dispatcher) == dispatchers.end())
            dispatchers.push_back(dispatcher);
    }
}

template <typename T, typename F>
static void CleanupOnCurrentThread(std::mutex& mutex,
                                   std::vector<std::shared_ptr<T>>& items,
                                   F cleanup) {
    std::vector<std::shared_ptr<T>> snapshot;
    {
        std::lock_guard lock(mutex);
        for (auto const& item : items)
            if (item->dispatcher.HasThreadAccess())
                snapshot.push_back(item);
    }
    for (auto const& item : snapshot) {
        try {
            cleanup(item);
        } catch (...) {
            Wh_Log(L"Bluetooth UI object teardown failed");
        }
    }
}

void Wh_ModBeforeUninit() {
    {
        std::lock_guard lock(workMutex);
        stopping = true;
    }
    workCv.notify_all();
    // Allow any late symbol installation to finish before Windhawk removes
    // hooks.
    std::lock_guard lock(hookInstallMutex);
    if (worker)
        CancelSynchronousIo(worker);
}

void Wh_ModUninit() {
    // Hooks have been removed. No hook can create another row after this point.
    // Copy only the agile dispatchers here; copy and release XAML state on its
    // owning thread.
    std::vector<CoreDispatcher> dispatchers;
    {
        std::lock_guard lock(uiDispatcherMutex);
        dispatchers = *uiDispatchers;
    }
    CollectDispatchers(progressMutex, *progressRows, dispatchers);
    CollectDispatchers(pendingMutex, *pendingInlineStorage, dispatchers);
    CollectDispatchers(inlineMutex, *inlineRowsStorage, dispatchers);
    CollectDispatchers(contextMutex, *contextListsStorage, dispatchers);
    for (auto const& dispatcher : dispatchers) {
        if (!CleanupOnDispatcher(dispatcher, [] {
                CleanupOnCurrentThread(progressMutex, *progressRows,
                                       RemoveProgress);
                CleanupOnCurrentThread(pendingMutex, *pendingInlineStorage,
                                       StopPending);
                CleanupOnCurrentThread(inlineMutex, *inlineRowsStorage,
                                       CollapseInline);
                CleanupOnCurrentThread(contextMutex, *contextListsStorage,
                                       RemoveContextList);
            })) {
            Wh_Log(
                L"Bluetooth UI dispatcher shut down before cleanup completed");
        }
    }
    // A worker might have been about to enter a synchronous IOCTL when the
    // first cancellation was issued. Repeat until the worker has exited.
    if (worker) {
        while (WaitForSingleObject(worker, 100) == WAIT_TIMEOUT)
            CancelSynchronousIo(worker);
        CloseHandle(worker);
        worker = nullptr;
    }
    {
        std::lock_guard lock(workMutex);
        queue.clear();
    }
    // Normally all four collections are empty following UI-thread teardown.
    // If a dispatcher has already shut down, avoid releasing its thread-affine
    // objects from the engine thread.
    if (progressRows->empty())
        progressRows.reset();
    if (pendingInlineStorage->empty())
        pendingInlineStorage.reset();
    if (inlineRowsStorage->empty())
        inlineRowsStorage.reset();
    if (contextListsStorage->empty())
        contextListsStorage.reset();
    uiDispatchers.reset();
}
