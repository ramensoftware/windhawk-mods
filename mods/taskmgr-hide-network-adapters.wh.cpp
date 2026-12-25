// ==WindhawkMod==
// @id              taskmgr-hide-network-adapters
// @name            Hide Network Adapters in Task Manager
// @name:ru-RU      Скрытие сетевых адаптеров в Диспетчере задач
// @description     Hide virtual, VPN, and unwanted network adapters (Hamachi, Radmin VPN, VMware, VirtualBox, Hyper-V, etc.) from Task Manager without disabling them
// @description:ru-RU Скрывает виртуальные, VPN и лишние сетевые адаптеры (Hamachi, Radmin VPN, VMware, VirtualBox, Hyper-V и др.) из Диспетчера задач без их отключения
// @version         1.0.0
// @author          wdn
// @github          https://github.com/wdnno
// @include         Taskmgr.exe
// @license         MIT
// @compilerOptions -DWIN32_LEAN_AND_MEAN
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Hide Network Adapters in Task Manager

Hides virtual, VPN, and unwanted network adapters from the **Performance** tab in
Windows Task Manager (`Taskmgr.exe`) **without disabling, uninstalling, or affecting
any network connections**.

**Before:**

![Before](https://raw.githubusercontent.com/wdnno/images/main/before.png)

**After:**

![After](https://raw.githubusercontent.com/wdnno/images/main/after.png)

## Supported presets (enabled by default)
- **LogMeIn Hamachi**
- **Radmin VPN**
- **VMware** (`VMnet1`, `VMnet8`, etc.)
- **VirtualBox** (`Host-Only`, etc.)
- **Hyper-V / WSL / Virtual Machine** (`vEthernet`, `Hyper-V`, `Virtual Machine`, `DockerNAT`, `VirtIO`, `QEMU`, `Parallels`)
- **ZeroTier / Tailscale**
- **VPN Tunnels** (`OpenVPN`, `TAP-Windows`, `Wintun`, `WireGuard`, `NordLynx`, `ProtonVPN`, `AmneziaVPN`, `Outline`, `SoftEther`)
- **Loopback / Npcap** (`Npcap Loopback Adapter`, `Microsoft KM-TEST Loopback Adapter`)
- **Custom adapter keywords** — add any case-insensitive substring matching an adapter's name or description.

## Notes
- **Restart Task Manager** after enabling the mod or changing settings (`taskkill /f /im taskmgr.exe`, then reopen it). On Windows 11, closing the window with `X` may leave `Taskmgr.exe` running in the background.
- If your primary internet connection runs through a **Hyper-V External Switch** (`vEthernet`) or inside a **Hyper-V virtual machine**, uncheck **Hide Hyper-V / WSL / Virtual Machine adapters** in settings.
- If you want to monitor traffic on your active VPN (e.g. WireGuard or OpenVPN), uncheck **Hide VPN tunnel adapters** in settings.

---

# Скрытие сетевых адаптеров в Диспетчере задач

Скрывает виртуальные, VPN и любые ненужные сетевые адаптеры со вкладки
**«Производительность»** в Диспетчере задач (`Taskmgr.exe`) **без их отключения и без
влияния на работу сети**.

## Примечания
- После включения мода или изменения настроек **полностью перезапустите Диспетчер задач** (`taskkill /f /im taskmgr.exe`, затем откройте заново).
- Если ваш основной интернет работает через внешний коммутатор **Hyper-V** (`vEthernet`) или внутри виртуальной машины Hyper-V, снимите галочку **«Скрывать адаптеры Hyper-V / WSL / Virtual Machine»**.
- Если вы хотите видеть график скорости вашего активного VPN (WireGuard, OpenVPN и т.п.), снимите галочку **«Скрывать VPN-туннели»**.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hideHamachi: true
  $name: Hide LogMeIn Hamachi
  $name:ru-RU: Скрывать LogMeIn Hamachi
- hideRadminVpn: true
  $name: Hide Radmin VPN
  $name:ru-RU: Скрывать Radmin VPN
- hideVmware: true
  $name: Hide VMware adapters
  $name:ru-RU: Скрывать адаптеры VMware
  $description: Hides VMware Network Adapter VMnet1, VMnet8, etc.
  $description:ru-RU: Скрывает VMware Network Adapter VMnet1, VMnet8 и т.п.
- hideVirtualBox: true
  $name: Hide VirtualBox adapters
  $name:ru-RU: Скрывать адаптеры VirtualBox
  $description: Hides VirtualBox Host-Only Ethernet Adapters
  $description:ru-RU: Скрывает VirtualBox Host-Only Ethernet Adapter
- hideVirtualMachine: true
  $name: Hide Hyper-V / WSL / Virtual Machine adapters
  $name:ru-RU: Скрывать адаптеры Hyper-V / WSL / Virtual Machine
  $description: >-
    Hides vEthernet (Default Switch, WSL, DockerNAT), Hyper-V, Virtual Machine,
    QEMU, VirtIO, and Parallels adapters. Uncheck if your main connection uses a
    Hyper-V External Switch or runs inside a Hyper-V VM.
  $description:ru-RU: >-
    Скрывает vEthernet (Default Switch, WSL, DockerNAT), Hyper-V, Virtual Machine,
    QEMU, VirtIO и Parallels. Отключите, если основной интернет работает через
    внешний коммутатор Hyper-V или внутри виртуальной машины Hyper-V.
- hideVirtualLan: true
  $name: Hide ZeroTier / Tailscale
  $name:ru-RU: Скрывать ZeroTier / Tailscale
- hideVpnTunnels: true
  $name: Hide VPN tunnel adapters (OpenVPN, WireGuard, TAP, Wintun)
  $name:ru-RU: Скрывать VPN-туннели (OpenVPN, WireGuard, TAP, Wintun)
  $description: >-
    Hides OpenVPN, TAP-Windows, Wintun, WireGuard, NordLynx, ProtonVPN,
    AmneziaVPN, Outline, and SoftEther adapters.
  $description:ru-RU: >-
    Скрывает адаптеры OpenVPN, TAP-Windows, Wintun, WireGuard, NordLynx,
    ProtonVPN, AmneziaVPN, Outline и SoftEther.
- hideLoopback: true
  $name: Hide Loopback & Npcap adapters
  $name:ru-RU: Скрывать Loopback и Npcap адаптеры
  $description: Hides Microsoft KM-TEST Loopback Adapter and Npcap Loopback Adapter
  $description:ru-RU: Скрывает Microsoft KM-TEST Loopback Adapter и Npcap Loopback Adapter
- customAdapters:
  - ""
  $name: Custom adapter keywords
  $name:ru-RU: Свои ключевые слова адаптеров
  $description: >-
    Case-insensitive substring of an adapter's name (FriendlyName) or
    description (Description). Click "+" to add more entries.
  $description:ru-RU: >-
    Часть названия подключения (FriendlyName) или описания адаптера (Description)
    без учёта регистра. Нажмите «+», чтобы добавить ещё.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>

#include <algorithm>
#include <cstring>
#include <cwchar>
#include <initializer_list>
#include <iterator>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <string_view>
#include <vector>

namespace {

std::shared_mutex g_settingsMutex;
std::vector<std::wstring> g_hiddenPatterns;

thread_local int g_hookDepth = 0;

struct HookDepthGuard {
    HookDepthGuard() { ++g_hookDepth; }
    ~HookDepthGuard() { --g_hookDepth; }
};

std::wstring ToLower(std::wstring_view str) {
    if (str.empty()) {
        return {};
    }

    int len = LCMapStringEx(
        LOCALE_NAME_INVARIANT,
        LCMAP_LOWERCASE,
        str.data(),
        static_cast<int>(str.size()),
        nullptr,
        0,
        nullptr,
        nullptr,
        0);
    if (len <= 0) {
        return std::wstring(str);
    }

    std::wstring result(len, L'\0');
    LCMapStringEx(
        LOCALE_NAME_INVARIANT,
        LCMAP_LOWERCASE,
        str.data(),
        static_cast<int>(str.size()),
        result.data(),
        len,
        nullptr,
        nullptr,
        0);
    return result;
}

std::wstring_view SafeView(PCWSTR str) {
    return str ? std::wstring_view(str) : std::wstring_view{};
}

std::wstring_view SafeFixedView(const wchar_t* str, size_t maxLen) {
    if (!str) {
        return {};
    }
    return std::wstring_view(str, wcsnlen(str, maxLen));
}

void AddPreset(std::vector<std::wstring>& patterns,
               PCWSTR settingName,
               std::initializer_list<PCWSTR> keywords) {
    if (Wh_GetIntSetting(settingName)) {
        for (PCWSTR keyword : keywords) {
            patterns.emplace_back(keyword);
        }
    }
}

void LoadSettings() {
    std::vector<std::wstring> patterns;

    AddPreset(patterns, L"hideHamachi", {L"hamachi"});
    AddPreset(patterns, L"hideRadminVpn", {L"radmin vpn", L"radminvpn", L"famatech radmin"});
    AddPreset(patterns, L"hideVmware", {L"vmware"});
    AddPreset(patterns, L"hideVirtualBox", {L"virtualbox"});
    AddPreset(patterns, L"hideVirtualMachine", {
        L"vethernet",
        L"hyper-v",
        L"virtual machine",
        L"dockernat",
        L"virtio",
        L"qemu",
        L"parallels",
    });
    AddPreset(patterns, L"hideVirtualLan", {L"zerotier", L"tailscale"});
    AddPreset(patterns, L"hideVpnTunnels", {
        L"openvpn",
        L"tap-windows",
        L"wintun",
        L"wireguard",
        L"nordlynx",
        L"nordvpn",
        L"protonvpn",
        L"amnezia",
        L"outline-tap",
        L"sing-tun",
        L"clash",
        L"vpn client adapter",
    });
    AddPreset(patterns, L"hideLoopback", {
        L"npcap",
        L"km-test loopback",
        L"loopback adapter",
    });

    for (int i = 0;; ++i) {
        auto value = WindhawkUtils::StringSetting::make(L"customAdapters[%d]", i);
        if (!value.get()[0]) {
            break;
        }

        std::wstring lower = ToLower(value.get());
        if (!lower.empty()) {
            patterns.push_back(std::move(lower));
        }
    }

    std::unique_lock lock(g_settingsMutex);
    g_hiddenPatterns = std::move(patterns);
}

bool ShouldHideAdapter(std::wstring_view friendlyName, std::wstring_view description) {
    std::shared_lock lock(g_settingsMutex);
    if (g_hiddenPatterns.empty()) {
        return false;
    }

    std::wstring friendlyLower = ToLower(friendlyName);
    std::wstring descLower = ToLower(description);

    for (const auto& pattern : g_hiddenPatterns) {
        if (!friendlyLower.empty() && friendlyLower.find(pattern) != std::wstring::npos) {
            return true;
        }
        if (!descLower.empty() && descLower.find(pattern) != std::wstring::npos) {
            return true;
        }
    }

    return false;
}

using GetAdaptersAddresses_t = decltype(&GetAdaptersAddresses);
GetAdaptersAddresses_t GetAdaptersAddresses_Original = nullptr;

ULONG WINAPI GetAdaptersAddresses_Hook(
    ULONG Family,
    ULONG Flags,
    PVOID Reserved,
    PIP_ADAPTER_ADDRESSES AdapterAddresses,
    PULONG SizePointer) {
    if (g_hookDepth > 0 || !GetAdaptersAddresses_Original) {
        return GetAdaptersAddresses_Original(Family, Flags, Reserved, AdapterAddresses, SizePointer);
    }

    HookDepthGuard guard;
    ULONG ret = GetAdaptersAddresses_Original(Family, Flags, Reserved, AdapterAddresses, SizePointer);
    if (ret != ERROR_SUCCESS || !AdapterAddresses) {
        return ret;
    }

    while (ShouldHideAdapter(SafeView(AdapterAddresses->FriendlyName),
                             SafeView(AdapterAddresses->Description))) {
        Wh_Log(L"[GetAdaptersAddresses] Hiding head: FriendlyName='%s', Description='%s'",
               AdapterAddresses->FriendlyName ? AdapterAddresses->FriendlyName : L"(null)",
               AdapterAddresses->Description ? AdapterAddresses->Description : L"(null)");

        if (AdapterAddresses->Next) {
            PIP_ADAPTER_ADDRESSES next = AdapterAddresses->Next;
            ULONG copyLen = std::min<ULONG>(next->Length, sizeof(*AdapterAddresses));
            if (copyLen > 0) {
                std::memmove(AdapterAddresses, next, copyLen);
            } else {
                *AdapterAddresses = *next;
            }
        } else {
            return ERROR_NO_DATA;
        }
    }

    Wh_Log(L"[GetAdaptersAddresses] Keeping head: FriendlyName='%s', Description='%s'",
           AdapterAddresses->FriendlyName ? AdapterAddresses->FriendlyName : L"(null)",
           AdapterAddresses->Description ? AdapterAddresses->Description : L"(null)");

    PIP_ADAPTER_ADDRESSES prev = AdapterAddresses;
    PIP_ADAPTER_ADDRESSES curr = prev->Next;
    while (curr) {
        if (ShouldHideAdapter(SafeView(curr->FriendlyName), SafeView(curr->Description))) {
            Wh_Log(L"[GetAdaptersAddresses] Hiding: FriendlyName='%s', Description='%s'",
                   curr->FriendlyName ? curr->FriendlyName : L"(null)",
                   curr->Description ? curr->Description : L"(null)");
            prev->Next = curr->Next;
            curr = prev->Next;
        } else {
            Wh_Log(L"[GetAdaptersAddresses] Keeping: FriendlyName='%s', Description='%s'",
                   curr->FriendlyName ? curr->FriendlyName : L"(null)",
                   curr->Description ? curr->Description : L"(null)");
            prev = curr;
            curr = curr->Next;
        }
    }

    return ret;
}

void FilterIfTable2(PMIB_IF_TABLE2 table, PCWSTR sourceName) {
    if (!table) {
        return;
    }

    ULONG writeIdx = 0;
    for (ULONG i = 0; i < table->NumEntries; ++i) {
        const MIB_IF_ROW2& row = table->Table[i];
        std::wstring_view alias = SafeFixedView(row.Alias, std::size(row.Alias));
        std::wstring_view desc = SafeFixedView(row.Description, std::size(row.Description));

        if (ShouldHideAdapter(alias, desc)) {
            Wh_Log(L"[%s] Hiding: Alias='%.*s', Description='%.*s'",
                   sourceName,
                   static_cast<int>(alias.size()), alias.data(),
                   static_cast<int>(desc.size()), desc.data());
            continue;
        }

        Wh_Log(L"[%s] Keeping: Alias='%.*s', Description='%.*s'",
               sourceName,
               static_cast<int>(alias.size()), alias.data(),
               static_cast<int>(desc.size()), desc.data());
        if (writeIdx != i) {
            table->Table[writeIdx] = table->Table[i];
        }
        ++writeIdx;
    }
    table->NumEntries = writeIdx;
}

using GetIfTable2_t = decltype(&GetIfTable2);
GetIfTable2_t GetIfTable2_Original = nullptr;

DWORD WINAPI GetIfTable2_Hook(PMIB_IF_TABLE2* Table) {
    if (g_hookDepth > 0 || !GetIfTable2_Original) {
        return GetIfTable2_Original(Table);
    }

    HookDepthGuard guard;
    DWORD ret = GetIfTable2_Original(Table);
    if (ret == NO_ERROR && Table && *Table) {
        FilterIfTable2(*Table, L"GetIfTable2");
    }
    return ret;
}

using GetIfTable2Ex_t = decltype(&GetIfTable2Ex);
GetIfTable2Ex_t GetIfTable2Ex_Original = nullptr;

DWORD WINAPI GetIfTable2Ex_Hook(MIB_IF_TABLE_LEVEL Level, PMIB_IF_TABLE2* Table) {
    if (g_hookDepth > 0 || !GetIfTable2Ex_Original) {
        return GetIfTable2Ex_Original(Level, Table);
    }

    HookDepthGuard guard;
    DWORD ret = GetIfTable2Ex_Original(Level, Table);
    if (ret == NO_ERROR && Table && *Table) {
        FilterIfTable2(*Table, L"GetIfTable2Ex");
    }
    return ret;
}

template <typename OrigFn>
DWORD HandleGetIfEntry2(OrigFn origFn, PMIB_IF_ROW2 Row, PCWSTR sourceName) {
    if (g_hookDepth > 0 || !Row) {
        return origFn(Row);
    }

    HookDepthGuard guard;
    NET_LUID origLuid = Row->InterfaceLuid;
    NET_IFINDEX origIndex = Row->InterfaceIndex;

    DWORD ret = origFn(Row);
    if (ret == NO_ERROR) {
        std::wstring_view alias = SafeFixedView(Row->Alias, std::size(Row->Alias));
        std::wstring_view desc = SafeFixedView(Row->Description, std::size(Row->Description));
        if (ShouldHideAdapter(alias, desc)) {
            Wh_Log(L"[%s] Hiding: Alias='%.*s', Description='%.*s'",
                   sourceName,
                   static_cast<int>(alias.size()), alias.data(),
                   static_cast<int>(desc.size()), desc.data());
            std::memset(Row, 0, sizeof(*Row));
            Row->InterfaceLuid = origLuid;
            Row->InterfaceIndex = origIndex;
            return ERROR_FILE_NOT_FOUND;
        }
    }
    return ret;
}

using GetIfEntry2_t = decltype(&GetIfEntry2);
GetIfEntry2_t GetIfEntry2_Original = nullptr;

DWORD WINAPI GetIfEntry2_Hook(PMIB_IF_ROW2 Row) {
    return HandleGetIfEntry2(GetIfEntry2_Original, Row, L"GetIfEntry2");
}

using GetIfEntry2Ex_t = DWORD(WINAPI*)(int Level, PMIB_IF_ROW2 Row);
GetIfEntry2Ex_t GetIfEntry2Ex_Original = nullptr;

DWORD WINAPI GetIfEntry2Ex_Hook(int Level, PMIB_IF_ROW2 Row) {
    return HandleGetIfEntry2(
        [Level](PMIB_IF_ROW2 r) { return GetIfEntry2Ex_Original(Level, r); },
        Row,
        L"GetIfEntry2Ex");
}

template <typename FnPtr>
bool HookIphlpapiFunction(HMODULE hModule, PCSTR procName, FnPtr hookFn, FnPtr* origFn) {
    auto targetFn = reinterpret_cast<FnPtr>(GetProcAddress(hModule, procName));
    if (!targetFn) {
        return false;
    }
    return WindhawkUtils::SetFunctionHook(targetFn, hookFn, origFn) != FALSE;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing");
    LoadSettings();

    HMODULE hIphlpapi = GetModuleHandleW(L"iphlpapi.dll");
    if (!hIphlpapi) {
        hIphlpapi = LoadLibraryExW(L"iphlpapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!hIphlpapi) {
        Wh_Log(L"Failed to load iphlpapi.dll");
        return FALSE;
    }

    bool hookedAny = false;
    hookedAny |= HookIphlpapiFunction(
        hIphlpapi, "GetAdaptersAddresses", GetAdaptersAddresses_Hook, &GetAdaptersAddresses_Original);
    hookedAny |= HookIphlpapiFunction(
        hIphlpapi, "GetIfTable2", GetIfTable2_Hook, &GetIfTable2_Original);
    hookedAny |= HookIphlpapiFunction(
        hIphlpapi, "GetIfTable2Ex", GetIfTable2Ex_Hook, &GetIfTable2Ex_Original);
    hookedAny |= HookIphlpapiFunction(
        hIphlpapi, "GetIfEntry2", GetIfEntry2_Hook, &GetIfEntry2_Original);
    hookedAny |= HookIphlpapiFunction(
        hIphlpapi, "GetIfEntry2Ex", GetIfEntry2Ex_Hook, &GetIfEntry2Ex_Original);

    return hookedAny ? TRUE : FALSE;
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Settings changed");
    LoadSettings();
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing");
}
