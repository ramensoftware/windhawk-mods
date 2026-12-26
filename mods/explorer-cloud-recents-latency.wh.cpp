// ==WindhawkMod==
// @id              explorer-cloud-recents-latency
// @name            Explorer file operation completion
// @description     Skips blocking cloud Recent-item lookups and delivers the Recycle Bin Restore refresh asynchronously. Finds its hook points by code signature, so it keeps working across normal Windows updates.
// @version         1.0
// @author          tojala1998
// @github          https://github.com/tojala1998
// @include         %SystemRoot%\explorer.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer file operation completion

Removes two waits at the end of Explorer file operations:

* **Copy, move and delete:** when an operation finishes, Explorer looks up cloud "Recent
  items" information (Microsoft 365 / OneDrive activity) before it considers the job done.
  On a slow or busy connection that holds up the end of the operation. The mod makes that
  lookup return "nothing available", the same result Explorer already handles when you're
  offline or signed out, so the rest of the finishing work runs straight away.
* **Recycle Bin → Restore:** after restoring, Explorer waits for every open folder window to
  process the change notifications before it continues. The mod switches that one final
  flush to the Shell's asynchronous mode, so the windows refresh in the background.

Nothing else is changed: other callers of the same functions get the normal behavior.

## How it finds its hook points

The two spots are internal to `windows.storage.dll` and `shell32.dll`. The mod scans those
files for the exact code shape of each spot and only hooks when each pattern matches exactly
once (and, for Restore, only when the call really goes to `SHChangeNotify`). If a Windows
update changes that code, the pattern stops matching: the mod logs it and leaves that part of
Explorer alone.

Verified on Windows 11 24H2/25H2 x64 (windows.storage.dll 10.0.26100.9711, .9974, .10068 and
.10248).
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <shlobj.h>
#include <windhawk_utils.h>

namespace {

// x64 MSVC returns this shared_ptr through uninitialized caller-owned storage.
// A normal empty result has no object pointer or control block.
struct ManagerResult {
    void* manager;
    void* controlBlock;
};

static_assert(sizeof(ManagerResult) == 16);
using GetManager = ManagerResult* (*)(ManagerResult*);
GetManager originalGetManager;
const unsigned char* completionReturnAddresses[2];

// Both calls are in CHomeOperationSink::FinishOperations. Returning the native
// empty-manager result here takes its existing branch past the Graph metadata
// block. The rest of FinishOperations still runs.
ManagerResult* GetManagerHook(ManagerResult* result) {
    const void* caller = __builtin_return_address(0);
    if (caller == completionReturnAddresses[0] ||
        caller == completionReturnAddresses[1]) {
        result->manager = nullptr;
        result->controlBlock = nullptr;
        return result;
    }

    return originalGetManager(result);
}

bool IsWindowsExplorer() {
    wchar_t actual[MAX_PATH];
    wchar_t expected[MAX_PATH];
    const DWORD actualLength = GetModuleFileNameW(nullptr, actual, ARRAYSIZE(actual));
    const UINT expectedLength = GetWindowsDirectoryW(expected, ARRAYSIZE(expected));
    constexpr wchar_t suffix[] = L"\\explorer.exe";
    if (actualLength == 0 || actualLength >= ARRAYSIZE(actual) ||
        expectedLength == 0 || expectedLength + ARRAYSIZE(suffix) > ARRAYSIZE(expected)) {
        return false;
    }
    std::wmemcpy(expected + expectedLength, suffix, ARRAYSIZE(suffix));
    return _wcsicmp(actual, expected) == 0;
}

// ---SCANNER-BEGIN---
// Signature scanning. Patterns are byte strings with a parallel mask: a mask
// byte of 1 means "must match", 0 means "any byte" (used for rel32/disp32).

bool ImageBounds(HMODULE module, const unsigned char** base, size_t* size) {
    if (!module) {
        return false;
    }
    const auto* image = reinterpret_cast<const unsigned char*>(module);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew < 0x40 ||
        dos->e_lfanew > 0x1000) {
        return false;
    }
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(image + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE ||
        nt->FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64) {
        return false;
    }
    *base = image;
    *size = nt->OptionalHeader.SizeOfImage;
    return true;
}

template <typename Visit>
void ScanExecutable(HMODULE module, const unsigned char* pattern,
                    const unsigned char* mask, size_t length, Visit visit) {
    const unsigned char* base;
    size_t imageSize;
    if (!ImageBounds(module, &base, &imageSize)) {
        return;
    }
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    const IMAGE_SECTION_HEADER* section = IMAGE_FIRST_SECTION(nt);
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++section) {
        if (!(section->Characteristics & IMAGE_SCN_MEM_EXECUTE) ||
            (section->Characteristics & IMAGE_SCN_MEM_DISCARDABLE)) {
            continue;
        }
        const size_t sectionSize =
            section->Misc.VirtualSize ? section->Misc.VirtualSize : section->SizeOfRawData;
        if (section->VirtualAddress >= imageSize ||
            sectionSize > imageSize - section->VirtualAddress || sectionSize < length) {
            continue;
        }
        const unsigned char* start = base + section->VirtualAddress;
        for (size_t offset = 0; offset + length <= sectionSize; ++offset) {
            const unsigned char* p = start + offset;
            if (p[0] != pattern[0]) {
                continue;
            }
            bool match = true;
            for (size_t k = 1; k < length; ++k) {
                if (mask[k] && p[k] != pattern[k]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                visit(p);
            }
        }
    }
}

// windows.storage.dll: two calls to the same "get manager" function, each
// followed by:  mov rdx,rax / lea rcx,[rsp+58h] / call ... / mov rcx,[rsp+50h] /
// test rcx,rcx / jz.
//   E8 rel32 | 48 8B D0 48 8D 4C 24 58 | E8 rel32 | 48 8B 4C 24 50 48 85 C9 74
constexpr unsigned char kFinishPattern[] = {
    0xE8, 0, 0, 0, 0, 0x48, 0x8B, 0xD0, 0x48, 0x8D, 0x4C, 0x24, 0x58,
    0xE8, 0, 0, 0, 0, 0x48, 0x8B, 0x4C, 0x24, 0x50, 0x48, 0x85, 0xC9, 0x74};
constexpr unsigned char kFinishMask[] = {
    1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1};
static_assert(sizeof(kFinishPattern) == sizeof(kFinishMask));
// The function being called starts with:  mov [rsp+10h],rbx / push rbp / mov rbp,rsp
constexpr unsigned char kManagerPrologue[] = {0x48, 0x89, 0x5C, 0x24, 0x10, 0x55, 0x48, 0x8B, 0xEC};

struct ManagerSites {
    const unsigned char* function;
    const unsigned char* returns[2];
};

bool FindManagerSites(HMODULE storage, ManagerSites* out) {
    const unsigned char* base;
    size_t imageSize;
    if (!ImageBounds(storage, &base, &imageSize)) {
        return false;
    }

    struct Hit {
        const unsigned char* target;
        const unsigned char* returnAddress;
    };
    Hit hits[8];
    size_t count = 0;
    size_t overflow = 0;
    ScanExecutable(storage, kFinishPattern, kFinishMask, sizeof(kFinishPattern),
                   [&](const unsigned char* p) {
        int32_t displacement;
        std::memcpy(&displacement, p + 1, sizeof(displacement));
        const unsigned char* target = p + 5 + displacement;
        if (target < base || target + sizeof(kManagerPrologue) > base + imageSize ||
            std::memcmp(target, kManagerPrologue, sizeof(kManagerPrologue)) != 0) {
            return;
        }
        if (count < ARRAYSIZE(hits)) {
            hits[count++] = {target, p + 5};
        } else {
            ++overflow;
        }
    });

    // Exactly the two FinishOperations call sites, both to the same function.
    if (overflow != 0 || count != 2 || hits[0].target != hits[1].target) {
        return false;
    }
    out->function = hits[0].target;
    out->returns[0] = hits[0].returnAddress;
    out->returns[1] = hits[1].returnAddress;
    return true;
}

// shell32.dll: the flush at the end of Recycle Bin Restore:
//   xor r9d,r9d / xor ecx,ecx / xor r8d,r8d / mov edx,1000h (SHCNF_FLUSH) /
//   call [rip+disp32] (the SHChangeNotify import) / nop5 / mov rcx,[rbx+..]
constexpr unsigned char kRestorePattern[] = {
    0x45, 0x33, 0xC9, 0x33, 0xC9, 0x45, 0x33, 0xC0, 0xBA, 0x00, 0x10, 0x00, 0x00,
    0x48, 0xFF, 0x15, 0, 0, 0, 0,
    0x0F, 0x1F, 0x44, 0x00, 0x00, 0x48, 0x8B, 0x4B};
constexpr unsigned char kRestoreMask[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 0, 0, 0, 0,
    1, 1, 1, 1, 1, 1, 1, 1};
static_assert(sizeof(kRestorePattern) == sizeof(kRestoreMask));
constexpr size_t kRestoreCallLength = 20;  // bytes up to and including the disp32

struct RestoreSite {
    const unsigned char* returnAddress;
    const unsigned char* importSlot;
};

bool FindRestoreSite(HMODULE shell, RestoreSite* out) {
    const unsigned char* base;
    size_t imageSize;
    if (!ImageBounds(shell, &base, &imageSize)) {
        return false;
    }

    size_t count = 0;
    RestoreSite found{};
    ScanExecutable(shell, kRestorePattern, kRestoreMask, sizeof(kRestorePattern),
                   [&](const unsigned char* p) {
        ++count;
        int32_t displacement;
        std::memcpy(&displacement, p + 16, sizeof(displacement));
        found.returnAddress = p + kRestoreCallLength;
        found.importSlot = p + kRestoreCallLength + displacement;
    });

    if (count != 1 || found.importSlot < base ||
        found.importSlot + sizeof(void*) > base + imageSize) {
        return false;
    }
    *out = found;
    return true;
}
// True if `slot` is the delay-load IAT entry for the function `name`. A
// delay-load slot holds a stub until the first call, so comparing its value to
// the real export is unreliable right after startup; the import table is not.
bool DelayImportsFunction(HMODULE module, const unsigned char* slot, const char* name) {
    const unsigned char* base;
    size_t imageSize;
    if (!ImageBounds(module, &base, &imageSize)) {
        return false;
    }
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    const IMAGE_DATA_DIRECTORY& dir =
        nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT];
    if (dir.VirtualAddress == 0 || dir.Size == 0 ||
        dir.VirtualAddress >= imageSize || dir.Size > imageSize - dir.VirtualAddress) {
        return false;
    }

    struct DelayDescriptor {
        DWORD attributes, dllName, moduleHandle, iat, int_, boundIat, unloadIat, timestamp;
    };
    const size_t slotRva = static_cast<size_t>(slot - base);
    const auto* descriptor = reinterpret_cast<const DelayDescriptor*>(base + dir.VirtualAddress);
    const auto* end = reinterpret_cast<const DelayDescriptor*>(base + dir.VirtualAddress + dir.Size);
    for (; descriptor < end && descriptor->dllName != 0; ++descriptor) {
        if (!(descriptor->attributes & 1) || descriptor->int_ == 0 ||
            descriptor->int_ >= imageSize || descriptor->iat >= imageSize) {
            continue;
        }
        const auto* names = reinterpret_cast<const uint64_t*>(base + descriptor->int_);
        for (size_t i = 0; names[i] != 0; ++i) {
            if (descriptor->iat + i * sizeof(uint64_t) != slotRva) {
                continue;
            }
            if ((names[i] & (1ull << 63)) != 0 || (names[i] & 0xffffffff) + 2 >= imageSize) {
                return false;  // imported by ordinal, or malformed
            }
            const char* imported =
                reinterpret_cast<const char*>(base + (names[i] & 0xffffffff) + 2);
            return std::strcmp(imported, name) == 0;
        }
    }
    return false;
}
// ---SCANNER-END---

using ChangeNotify = void (WINAPI*)(LONG, UINT, LPCVOID, LPCVOID);
ChangeNotify originalChangeNotify;
const unsigned char* restoreNotifyReturnAddress;

void WINAPI ChangeNotifyHook(LONG eventId, UINT flags, LPCVOID item1, LPCVOID item2) {
    // Restore ends with an empty event that flushes the folder changes already
    // queued by the file moves. Use the Shell's async delivery mode at this call.
    if (__builtin_return_address(0) == restoreNotifyReturnAddress &&
        eventId == 0 && flags == SHCNF_FLUSH && item1 == nullptr && item2 == nullptr) {
        flags = SHCNF_FLUSHNOWAIT;
    }
    originalChangeNotify(eventId, flags, item1, item2);
}

bool InstallRestoreNotificationHook(HMODULE storage) {
    HMODULE shell = GetModuleHandleW(L"shell32.dll");
    RestoreSite site;
    if (!FindRestoreSite(shell, &site)) {
        Wh_Log(L"Restore notification: signature not found in shell32.dll (code changed?). Skipping.");
        return false;
    }

    const auto notify = reinterpret_cast<ChangeNotify>(GetProcAddress(storage, "SHChangeNotify"));
    ChangeNotify importedNotify;
    std::memcpy(&importedNotify, site.importSlot, sizeof(importedNotify));
    if (!notify ||
        (notify != importedNotify && !DelayImportsFunction(shell, site.importSlot, "SHChangeNotify"))) {
        Wh_Log(L"Restore notification: the call site does not import SHChangeNotify. Skipping.");
        return false;
    }

    restoreNotifyReturnAddress = site.returnAddress;
    const bool ok = WindhawkUtils::SetFunctionHook(notify, ChangeNotifyHook, &originalChangeNotify);
    if (ok) {
        Wh_Log(L"Restore notification hook installed.");
    } else {
        Wh_Log(L"Restore notification hook failed.");
    }
    return ok;
}

} // namespace

BOOL Wh_ModInit() {
    if (!IsWindowsExplorer()) {
        return FALSE;
    }

    HMODULE storage = GetModuleHandleW(L"windows.storage.dll");
    if (!storage) {
        storage = LoadLibraryExW(L"windows.storage.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!storage) {
        return FALSE;
    }

    const bool restoreHook = InstallRestoreNotificationHook(storage);

    ManagerSites sites;
    if (!FindManagerSites(storage, &sites)) {
        Wh_Log(L"Cloud Recents: signature not found in windows.storage.dll (code changed?). Skipping.");
        return restoreHook;
    }
    completionReturnAddresses[0] = sites.returns[0];
    completionReturnAddresses[1] = sites.returns[1];

    const bool cloudHook = WindhawkUtils::SetFunctionHook(
        reinterpret_cast<GetManager>(const_cast<unsigned char*>(sites.function)),
        GetManagerHook, &originalGetManager);
    if (cloudHook) {
        Wh_Log(L"Cloud Recents hook installed.");
    } else {
        Wh_Log(L"Cloud Recents hook failed.");
    }
    return cloudHook || restoreHook;
}
