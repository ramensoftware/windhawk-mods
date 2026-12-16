// ==WindhawkMod==
// @id              this-pc-classic-folders
// @name            Classic This PC folders
// @name:zh-CN      「此电脑」显示用户文件夹
// @description     Restores the Desktop, Documents, Downloads, Music, Pictures and Videos folders in This PC on Windows 11
// @description:zh-CN  在「此电脑」中重新显示桌面、文档、下载、音乐、图片、视频文件夹
// @version         0.3
// @author          laodaoOo
// @github          https://github.com/laodaoOo
// @license         MIT
// @architecture    x86-64
// @include         explorer.exe
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Classic This PC folders

Before:

![Before](https://raw.githubusercontent.com/laodaoOo/windhawk-mods/assets/images/this-pc-before.png)

After:

![After](https://raw.githubusercontent.com/laodaoOo/windhawk-mods/assets/images/this-pc-after.png)

On Windows 11, the Desktop, Documents, Downloads, Music, Pictures and Videos
folders are no longer listed in This PC. They were moved to Home, and This PC
was reduced to a list of drives. This mod lists the folders in This PC again.

## How it works

For every folder that can appear in This PC, the shell checks two values under
`HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\Explorer\MyComputer\NameSpace\{GUID}`:

- `HiddenByDefault`
- `HideIfEnabled`

The mod hooks `ntdll!NtQueryValueKey` inside `explorer.exe` and, only for those
two values of the six user folder keys, reports `HiddenByDefault` as 0 and
`HideIfEnabled` as missing.

Nothing is written to the registry or to the file system. The change exists
only in the memory of the Explorer process.

## Supported versions

Windows 11, 64-bit. The folders are hidden since build 25136, so older builds
have nothing to restore. Tested on Windows 11 24H2 (build 26100). Windows 10
is not supported.

## Restarting Explorer

Explorer caches the folder list, so restart it after enabling the mod, and
again after disabling it. For example, use Task Manager, right-click "Windows
Explorer" and choose "Restart".

## Notes

- Only Explorer windows are affected. File dialogs of other applications are
  unchanged, because the mod is injected into `explorer.exe` only.
- The folders are listed in the shell's default order, which is alphabetical
  in most display languages, not the Windows 10 order.
- Only the six folders above are affected. Other namespace entries that are
  hidden through the same values are left alone.

## Uninstalling

Disable or remove the mod in Windhawk, then restart Explorer. Nothing is left
behind.

## 中文说明

Windows 11 把桌面、文档、下载、音乐、图片、视频这六个文件夹从「此电脑」挪到了
「主页」，「此电脑」里只剩下驱动器。本 Mod 让这六个文件夹重新出现在「此电脑」里。

实现方式是在 `explorer.exe` 内 hook `ntdll!NtQueryValueKey`，只对上述六个文件夹
对应的两个注册表值做改写，**不写注册表、不改任何文件**。

启用后需要重启一次资源管理器才能看到效果，停用后同样需要重启一次才会恢复原样。
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <winternl.h>

#include <windhawk_utils.h>

#include <string>

namespace {

constexpr const wchar_t kNameSpaceMachine[] =
    L"\\REGISTRY\\MACHINE\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion"
    L"\\Explorer\\MyComputer\\NameSpace";

// The six folders that Windows 11 no longer lists in This PC, by the GUID of
// their current namespace key.
constexpr const wchar_t* kUserFolderGuids[] = {
    L"{B4BFCC3A-DB2C-424C-B029-7FE99A87C641}",  // Desktop
    L"{d3162b92-9365-467a-956b-92703aca08af}",  // Documents
    L"{088e3905-0323-4b02-9826-5d99428e115f}",  // Downloads
    L"{3dfdf296-dbec-4fb4-81d1-6a3438bcf4de}",  // Music
    L"{24ad3ad4-a569-4530-98e1-ab02f9417aa8}",  // Pictures
    L"{f86fa3ab-70d2-4fc7-9c99-fcbf05467f3a}",  // Videos
};

constexpr NTSTATUS kStatusObjectNameNotFound = (NTSTATUS)0xC0000034L;
constexpr int kKeyValuePartialInformation = 2;

struct KVP_INFO {
    ULONG TitleIndex;
    ULONG Type;
    ULONG DataLength;
    UCHAR Data[1];
};

struct KEY_NAME_INFO {
    ULONG NameLength;
    WCHAR Name[1];
};

using NtQueryKey_t = NTSTATUS(NTAPI*)(HANDLE, int, void*, ULONG, ULONG*);
using NtQueryValueKey_t = NTSTATUS(NTAPI*)(HANDLE, PUNICODE_STRING, int, void*,
                                          ULONG, ULONG*);

NtQueryKey_t NtQueryKey_Original = nullptr;
NtQueryValueKey_t NtQueryValueKey_Original = nullptr;

std::wstring QueryKeyPath(HANDLE hKey) {
    if (!NtQueryKey_Original || !hKey) return {};

    ULONG size = 0;
    NtQueryKey_Original(hKey, 3 /* KeyNameInformation */, nullptr, 0, &size);
    if (size < sizeof(KEY_NAME_INFO)) return {};

    std::wstring storage(size / sizeof(wchar_t) + 2, L'\0');
    ULONG result = 0;
    if (NtQueryKey_Original(hKey, 3, storage.data(), size, &result) < 0)
        return {};

    auto* info = reinterpret_cast<const KEY_NAME_INFO*>(storage.data());
    return std::wstring(info->Name, info->NameLength / sizeof(wchar_t));
}

std::wstring LastComponent(const std::wstring& path) {
    auto pos = path.find_last_of(L'\\');
    return pos == std::wstring::npos ? path : path.substr(pos + 1);
}

// True for "...\Explorer\MyComputer\NameSpace\{GUID}", with the key being a
// direct child, so DelegateFolders and similar nested keys are not matched.
bool IsUserFolderKeyPath(const std::wstring& path) {
    constexpr size_t kLen = sizeof(kNameSpaceMachine) / sizeof(wchar_t) - 1;
    if (path.size() <= kLen + 1) return false;
    if (_wcsnicmp(path.c_str(), kNameSpaceMachine, kLen) != 0) return false;
    if (path[kLen] != L'\\') return false;
    return path.find(L'\\', kLen + 1) == std::wstring::npos;
}

bool IsUserFolderGuid(const std::wstring& guid) {
    for (const wchar_t* candidate : kUserFolderGuids) {
        if (_wcsicmp(guid.c_str(), candidate) == 0) return true;
    }
    return false;
}

// The value name passed by NtQueryValueKey is not null-terminated.
bool EqualsNoNull(const UNICODE_STRING* str, const wchar_t* literal) {
    if (!str || !str->Buffer) return false;
    const size_t length = str->Length / sizeof(wchar_t);
    const size_t literalLength = wcslen(literal);
    if (length != literalLength) return false;
    return _wcsnicmp(str->Buffer, literal, literalLength) == 0;
}

NTSTATUS NTAPI NtQueryValueKey_Hook(HANDLE KeyHandle, PUNICODE_STRING ValueName,
                                    int KeyValueInformationClass,
                                    void* KeyValueInformation, ULONG Length,
                                    ULONG* ResultLength) {
    NTSTATUS status = NtQueryValueKey_Original(
        KeyHandle, ValueName, KeyValueInformationClass, KeyValueInformation,
        Length, ResultLength);

    if (!ValueName) return status;

    // Cheap check first: only two value names are interesting.
    const bool hiddenByDefault = EqualsNoNull(ValueName, L"HiddenByDefault");
    const bool hideIfEnabled = EqualsNoNull(ValueName, L"HideIfEnabled");
    if (!hiddenByDefault && !hideIfEnabled) return status;

    // Only now resolve the key path.
    const std::wstring path = QueryKeyPath(KeyHandle);
    if (!IsUserFolderKeyPath(path)) return status;

    const std::wstring guid = LastComponent(path);
    if (!IsUserFolderGuid(guid)) return status;

    if (hideIfEnabled) {
        // Pretend the value does not exist, like deleting it would.
        Wh_Log(L"HideIfEnabled: %s", guid.c_str());
        return kStatusObjectNameNotFound;
    }

    if (status == 0 && KeyValueInformationClass == kKeyValuePartialInformation &&
        KeyValueInformation) {
        auto* info = reinterpret_cast<KVP_INFO*>(KeyValueInformation);
        if (info->DataLength >= sizeof(DWORD)) {
            *reinterpret_cast<DWORD*>(info->Data) = 0;
            Wh_Log(L"HiddenByDefault: %s", guid.c_str());
        }
    }

    return status;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Init");

    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (!ntdll) return FALSE;

    NtQueryKey_Original = (NtQueryKey_t)GetProcAddress(ntdll, "NtQueryKey");
    auto queryValueKey =
        (NtQueryValueKey_t)GetProcAddress(ntdll, "NtQueryValueKey");
    if (!NtQueryKey_Original || !queryValueKey) {
        Wh_Log(L"Failed to resolve ntdll exports");
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(
            queryValueKey, NtQueryValueKey_Hook,
            &NtQueryValueKey_Original)) {
        Wh_Log(L"Failed to hook NtQueryValueKey");
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");
}
