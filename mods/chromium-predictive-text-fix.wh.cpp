// ==WindhawkMod==
// @id              chromium-predictive-text-fix
// @name            Chromium / Electron Predictive Text Fix
// @description     Disables Chromium's TSFHonorAutocorrectOff flag at runtime so Windows physical-keyboard predictive text works across Chrome, Edge, WebView2, VS Code, Discord, Cursor, and Electron apps even after updates.
// @version         1.0.0
// @author          Terru03
// @github          https://github.com/Terru03
// @include         *
// @architecture    x86-64
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Chromium / Electron Predictive Text Fix

Chromium (`145+`) introduced `TSFHonorAutocorrectOff` (enabled by default), which
causes `TSFTextStore::RequestLock` to silently revert Windows Text Services
Framework (TSF) predictive-text insertions (`TextInputHost.exe`) in input fields
that set `autocorrect="off"`.

Many Chromium, Electron, CEF, and WebView2 apps set `autocorrect="off"` on chat
inputs and code/text editors (Chrome, Edge, Brave, Opera, Vivaldi, VS Code,
Cursor, Discord, Antigravity, Codex, etc.), and several overwrite CLI
`--disable-features` flags or replace patched `app.asar` files on auto-update.

This mod scans Chromium-based modules as they load (including delayed
`chrome.dll`, `msedge.dll`, `libcef.dll`, `opera_browser.dll`, `vivaldi.dll`,
`electron.dll`, and `nw.dll` loads via `LdrRegisterDllNotification`) and flips
the `base::Feature` `default_state` for `TSFHonorAutocorrectOff` (`1 -> 0`) in
`.data` before Chromium evaluates it. Because it updates runtime memory, it
survives app updates and works on Microsoft Store / MSIX packages
(`WindowsApps`) and integrity-verified Electron apps.

> **Note:** After enabling this mod, restart any already-running Chromium or
> Electron apps once so they initialize with the patched flag. Make sure Windows
> **Show text suggestions when typing on the physical keyboard** is enabled in
> **Settings > Time & language > Typing**.
*/
// ==/WindhawkModReadme==

#include <stdint.h>
#include <string.h>
#include <windows.h>

namespace {

constexpr char kFeatureName[] = "TSFHonorAutocorrectOff";
constexpr SIZE_T kFeatureNameBytes = sizeof(kFeatureName);  // includes '\0'
constexpr DWORD kMinChromiumImageSize = 24u * 1024u * 1024u;

typedef struct _WH_UNICODE_STRING {
    USHORT Length;
    USHORT MaximumLength;
    PWSTR Buffer;
} WH_UNICODE_STRING;

typedef struct _WH_LDR_DLL_LOADED_NOTIFICATION_DATA {
    ULONG Flags;
    const WH_UNICODE_STRING* FullDllName;
    const WH_UNICODE_STRING* BaseDllName;
    PVOID DllBase;
    ULONG SizeOfImage;
} WH_LDR_DLL_LOADED_NOTIFICATION_DATA;

typedef union _WH_LDR_DLL_NOTIFICATION_DATA {
    _WH_LDR_DLL_LOADED_NOTIFICATION_DATA Loaded;
    _WH_LDR_DLL_LOADED_NOTIFICATION_DATA Unloaded;
} WH_LDR_DLL_NOTIFICATION_DATA;

typedef VOID(CALLBACK* WH_LDR_DLL_NOTIFICATION_FUNCTION)(
    ULONG NotificationReason,
    const WH_LDR_DLL_NOTIFICATION_DATA* NotificationData,
    PVOID Context);

typedef LONG(NTAPI* LdrRegisterDllNotification_t)(
    ULONG Flags,
    WH_LDR_DLL_NOTIFICATION_FUNCTION NotificationFunction,
    PVOID Context,
    PVOID* Cookie);

typedef LONG(NTAPI* LdrUnregisterDllNotification_t)(PVOID Cookie);

constexpr ULONG WH_LDR_DLL_NOTIFICATION_REASON_LOADED = 1;

PVOID g_dllNotifyCookie = nullptr;
LdrUnregisterDllNotification_t g_pLdrUnregisterDllNotification = nullptr;

const BYTE* FindBytes(const BYTE* haystack,
                      SIZE_T haystackLen,
                      const void* needle,
                      SIZE_T needleLen) {
    if (!haystack || !needle || needleLen == 0 || haystackLen < needleLen) {
        return nullptr;
    }

    const BYTE first = *static_cast<const BYTE*>(needle);
    const BYTE* cur = haystack;
    const BYTE* limit = haystack + haystackLen - needleLen + 1;
    while (cur < limit) {
        const void* match =
            memchr(cur, first, static_cast<SIZE_T>(limit - cur));
        if (!match) {
            return nullptr;
        }
        const BYTE* candidate = static_cast<const BYTE*>(match);
        if (memcmp(candidate, needle, needleLen) == 0) {
            return candidate;
        }
        cur = candidate + 1;
    }
    return nullptr;
}

bool EqualsIgnoreCaseLen(const WCHAR* a, USHORT byteLen, const WCHAR* b) {
    SIZE_T charLen = byteLen / sizeof(WCHAR);
    SIZE_T bLen = wcslen(b);
    if (charLen != bLen) {
        return false;
    }
    return _wcsnicmp(a, b, charLen) == 0;
}

bool IsTargetChromiumDll(const WH_UNICODE_STRING* baseDllName) {
    if (!baseDllName || !baseDllName->Buffer || baseDllName->Length == 0) {
        return false;
    }

    static const WCHAR* const kTargetDlls[] = {
        L"chrome.dll",        L"msedge.dll",  L"libcef.dll",
        L"opera_browser.dll", L"vivaldi.dll", L"electron.dll",
        L"nw.dll",
    };
    for (const WCHAR* target : kTargetDlls) {
        if (EqualsIgnoreCaseLen(baseDllName->Buffer, baseDllName->Length,
                                target)) {
            return true;
        }
    }
    return false;
}

bool IsReadableMemoryRange(const void* addr, SIZE_T len) {
    MEMORY_BASIC_INFORMATION mbi{};
    if (VirtualQuery(addr, &mbi, sizeof(mbi)) != sizeof(mbi)) {
        return false;
    }
    if (mbi.State != MEM_COMMIT || (mbi.Protect & PAGE_GUARD) ||
        (mbi.Protect & PAGE_NOACCESS)) {
        return false;
    }
    uintptr_t start = reinterpret_cast<uintptr_t>(addr);
    uintptr_t regionEnd =
        reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
    return regionEnd >= start && (regionEnd - start) >= len;
}

bool PatchFeatureInModule(HMODULE hMod) {
    if (!hMod) {
        return false;
    }

    const BYTE* base = reinterpret_cast<const BYTE*>(hMod);
    if (!IsReadableMemoryRange(base, sizeof(IMAGE_DOS_HEADER))) {
        return false;
    }

    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew <= 0 ||
        dos->e_lfanew > 0x1000) {
        return false;
    }

    if (!IsReadableMemoryRange(base + dos->e_lfanew,
                               sizeof(IMAGE_NT_HEADERS64))) {
        return false;
    }

    const auto* nt =
        reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE ||
        nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC) {
        return false;
    }

    const DWORD imageSize = nt->OptionalHeader.SizeOfImage;
    if (imageSize < kMinChromiumImageSize) {
        return false;
    }

    const IMAGE_SECTION_HEADER* sections = IMAGE_FIRST_SECTION(nt);
    const WORD numSections = nt->FileHeader.NumberOfSections;

    const IMAGE_SECTION_HEADER* rdataSec = nullptr;
    const IMAGE_SECTION_HEADER* dataSec = nullptr;
    for (WORD i = 0; i < numSections; ++i) {
        const IMAGE_SECTION_HEADER* sec = &sections[i];
        if (sec->VirtualAddress == 0 || sec->VirtualAddress >= imageSize) {
            continue;
        }
        if ((sec->Characteristics & IMAGE_SCN_MEM_DISCARDABLE) != 0 ||
            (sec->Characteristics & IMAGE_SCN_MEM_READ) == 0) {
            continue;
        }
        if (strncmp(reinterpret_cast<const char*>(sec->Name), ".rdata", 8) ==
            0) {
            rdataSec = sec;
        } else if (strncmp(reinterpret_cast<const char*>(sec->Name), ".data",
                           8) == 0) {
            dataSec = sec;
        }
    }
    if (!rdataSec || !dataSec) {
        return false;
    }

    auto sectionSpan = [imageSize](const IMAGE_SECTION_HEADER* sec) -> SIZE_T {
        SIZE_T rawOrVirt = sec->Misc.VirtualSize ? sec->Misc.VirtualSize
                                                 : sec->SizeOfRawData;
        SIZE_T maxAvail = imageSize - sec->VirtualAddress;
        return rawOrVirt < maxAvail ? rawOrVirt : maxAvail;
    };

    const BYTE* rdataStart = base + rdataSec->VirtualAddress;
    SIZE_T rdataLen = sectionSpan(rdataSec);
    const BYTE* dataStart = base + dataSec->VirtualAddress;
    SIZE_T dataLen = sectionSpan(dataSec);
    if (rdataLen < kFeatureNameBytes || dataLen < 16) {
        return false;
    }

    // Align .data scan to 8-byte pointer boundaries.
    const SIZE_T misalign =
        (8u - (reinterpret_cast<uintptr_t>(dataStart) & 7u)) & 7u;
    if (dataLen <= misalign || (dataLen - misalign) < 16) {
        return false;
    }

    bool patched = false;
    const BYTE* rdataCur = rdataStart;
    const BYTE* rdataEnd = rdataStart + rdataLen;
    while (rdataCur < rdataEnd) {
        const BYTE* strHit =
            FindBytes(rdataCur, static_cast<SIZE_T>(rdataEnd - rdataCur),
                      kFeatureName, kFeatureNameBytes);
        if (!strHit) {
            break;
        }

        const uintptr_t targetNamePtr = reinterpret_cast<uintptr_t>(strHit);
        const BYTE* p = dataStart + misalign;
        const BYTE* pEnd = dataStart + dataLen - 16;
        for (; p <= pEnd; p += 8) {
            if (*reinterpret_cast<const uintptr_t*>(p) != targetNamePtr) {
                continue;
            }
            const LONG defaultState =
                *reinterpret_cast<const volatile LONG*>(p + 8);
            // base::Feature default_state enum is 0 (DISABLED) or 1 (ENABLED).
            if (defaultState == 1) {
                volatile LONG* pDefaultState =
                    reinterpret_cast<volatile LONG*>(const_cast<BYTE*>(p + 8));
                volatile LONG* pCachedFlags =
                    reinterpret_cast<volatile LONG*>(const_cast<BYTE*>(p + 12));
                const bool writable =
                    (dataSec->Characteristics & IMAGE_SCN_MEM_WRITE) != 0;
                DWORD oldProtect = 0;
                BOOL changedProtect = FALSE;
                if (!writable) {
                    changedProtect =
                        VirtualProtect(const_cast<BYTE*>(p + 8), 8,
                                       PAGE_READWRITE, &oldProtect);
                    if (!changedProtect) {
                        continue;
                    }
                }
                InterlockedExchange(pDefaultState, 0);
                // Clear cached context (bits 0..15) and cached state (bits
                // 24..31) so any live FeatureList lookup recomputes from
                // default_state=0.
                InterlockedAnd(pCachedFlags, 0x00FF0000L);
                if (changedProtect) {
                    VirtualProtect(const_cast<BYTE*>(p + 8), 8, oldProtect,
                                   &oldProtect);
                }
                patched = true;
            }
        }

        rdataCur = strHit + 1;
    }

    return patched;
}

VOID CALLBACK
DllNotificationCallback(ULONG NotificationReason,
                        const WH_LDR_DLL_NOTIFICATION_DATA* NotificationData,
                        PVOID Context) {
    if (NotificationReason != WH_LDR_DLL_NOTIFICATION_REASON_LOADED ||
        !NotificationData || !NotificationData->Loaded.DllBase) {
        return;
    }

    if (IsTargetChromiumDll(NotificationData->Loaded.BaseDllName)) {
        PatchFeatureInModule(
            static_cast<HMODULE>(NotificationData->Loaded.DllBase));
    }
}

void ScanAlreadyLoadedModules() {
    PatchFeatureInModule(GetModuleHandleW(nullptr));
    static const WCHAR* const kModules[] = {
        L"chrome.dll",        L"msedge.dll",  L"libcef.dll",
        L"opera_browser.dll", L"vivaldi.dll", L"electron.dll",
        L"nw.dll",
    };
    for (const WCHAR* modName : kModules) {
        PatchFeatureInModule(GetModuleHandleW(modName));
    }
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing Chromium Predictive Text Fix");

    ScanAlreadyLoadedModules();

    HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    if (ntdll) {
        auto pRegister = reinterpret_cast<LdrRegisterDllNotification_t>(
            GetProcAddress(ntdll, "LdrRegisterDllNotification"));
        g_pLdrUnregisterDllNotification =
            reinterpret_cast<LdrUnregisterDllNotification_t>(
                GetProcAddress(ntdll, "LdrUnregisterDllNotification"));
        if (pRegister) {
            pRegister(0, DllNotificationCallback, nullptr, &g_dllNotifyCookie);
        }
    }

    return TRUE;
}

void Wh_ModUninit() {
    if (g_dllNotifyCookie && g_pLdrUnregisterDllNotification) {
        g_pLdrUnregisterDllNotification(g_dllNotifyCookie);
        g_dllNotifyCookie = nullptr;
    }
}
