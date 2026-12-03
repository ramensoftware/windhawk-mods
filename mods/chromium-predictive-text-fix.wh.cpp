// ==WindhawkMod==
// @id              chromium-predictive-text-fix
// @name            Chromium / Electron Predictive Text Fix
// @description     Disables Chromium's TSFHonorAutocorrectOff flag at runtime so Windows physical-keyboard predictive text works across all Chromium, Electron, CEF, WebView2, and Qt WebEngine apps even after updates.
// @version         1.0.0
// @author          Terru03
// @github          https://github.com/Terru03
// @include         *
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Chromium / Electron Predictive Text Fix

Chromium (`145+`) introduced `TSFHonorAutocorrectOff` (enabled by default), which
causes `TSFTextStore::RequestLock` to silently revert Windows Text Services
Framework (TSF) predictive-text insertions (`TextInputHost.exe`) in input fields
that set `autocorrect="off"`.

Many Chromium-based browsers, Electron apps, CEF hosts, WebView2 apps, and Qt
WebEngine apps set `autocorrect="off"` on chat boxes and editors, and several
overwrite CLI `--disable-features` switches or replace patched `app.asar` files
on auto-update.

## How it works

This mod works across **all** Chromium-based applications (32-bit, 64-bit, and
ARM64) without maintaining a fixed app list:

- **Automatic detection:** Inspects loaded executables and DLLs (both at mod
  initialization and on delayed DLL loads via `LdrRegisterDllNotification`) for
  standard Chromium / CEF PE export markers (`GetHandleVerifier` +
  `IsSandboxedProcess`, or `cef_version_info`) as well as known embedded engine
  DLLs (`chrome.dll`, `msedge.dll`, `libcef.dll`, `EmbeddedBrowserWebView.dll`,
  `Qt6WebEngineCore.dll`, `Qt5WebEngineCore.dll`, `opera_browser.dll`,
  `vivaldi.dll`, `electron.dll`, `nw.dll`, `browser.dll`).
- **Runtime patch:** Safely locates `"TSFHonorAutocorrectOff"` in readable
  `.rdata` pages and flips the matching `base::Feature` `default_state`
  (`1 -> 0`) in `.data`, clearing cached feature state bits before Chromium
  evaluates it. Because it operates in runtime memory, it survives app updates
  and works in Microsoft Store / MSIX (`WindowsApps`) and integrity-verified
  apps.
- **Additional apps setting:** If a custom or stripped Chromium/WebView fork uses
  an unrecognized executable or DLL name without standard exports, add its name
  or wildcard pattern (e.g. `myapp.exe`, `*webview*.dll`) under **Additional
  modules or executables** in the mod's settings—or enable **Scan all large
  modules**.

> **Notes:**
> - Restart any already-running Chromium/Electron apps once after enabling or
>   disabling the mod so they initialize cleanly (apps that already cached the
>   feature flag at startup may keep their current behavior until restarted).
> - Explicit `--enable-features=TSFHonorAutocorrectOff` CLI overrides or
>   server-side Finch trials take precedence over `default_state`.
> - Ensure Windows **Show text suggestions when typing on the physical
>   keyboard** is enabled in **Settings > Time & language > Typing**.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- additionalModules:
  - ""
  $name: Additional modules or executables
  $description: >-
    Optional EXE or DLL names (or wildcards like custom*.dll) to scan even if
    they do not expose standard Chromium/CEF exports. Click "+" to add entries.
- scanAllLargeModules: false
  $name: Scan all large modules
  $description: >-
    Fallback mode: scan any loaded EXE or DLL at or above the minimum size
    below even if it lacks Chromium/CEF exports. Note: enabling this scans
    every large module on DLL load, which can add noticeable delay in unrelated
    apps; leave off unless a stripped Chromium fork is not detected.
- minLargeModuleSizeMB: 8
  $name: Minimum size for large-module fallback (MB)
  $description: Minimum image size in megabytes when "Scan all large modules" is enabled (1-1024).
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <stdint.h>
#include <string.h>
#include <windows.h>

#include <algorithm>
#include <cstddef>
#include <cwctype>
#include <mutex>
#include <string>
#include <vector>

namespace {

constexpr char kFeatureName[] = "TSFHonorAutocorrectOff";
constexpr SIZE_T kFeatureNameBytes = sizeof(kFeatureName);  // includes '\0'
constexpr SIZE_T kPtrSize = sizeof(uintptr_t);
constexpr SIZE_T kFeatureStructMinBytes = kPtrSize + sizeof(LONG) * 2;
constexpr DWORD kMinExportProbeImageSize = 2u * 1024u * 1024u;
constexpr ULONG WH_LDR_DLL_NOTIFICATION_REASON_LOADED = 1;
constexpr ULONG WH_LDR_DLL_NOTIFICATION_REASON_UNLOADED = 2;

const WCHAR* const kKnownChromiumDlls[] = {
    L"chrome.dll",
    L"msedge.dll",
    L"libcef.dll",
    L"EmbeddedBrowserWebView.dll",
    L"Qt6WebEngineCore.dll",
    L"Qt5WebEngineCore.dll",
    L"opera_browser.dll",
    L"vivaldi.dll",
    L"electron.dll",
    L"nw.dll",
    L"browser.dll",
};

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
typedef BOOL(WINAPI* EnumProcessModules_t)(HANDLE hProcess,
                                           HMODULE* lphModule,
                                           DWORD cb,
                                           LPDWORD lpcbNeeded);

struct MemRange {
    const BYTE* start;
    const BYTE* end;
};

struct PatchedFeature {
    HMODULE mod;
    volatile LONG* pDefaultState;
    volatile LONG* pCachedFlags;
};

struct ModSettings {
    std::vector<std::wstring> additionalModules;
    bool scanAllLargeModules = false;
    DWORD minLargeModuleBytes = 8u * 1024u * 1024u;
};

std::mutex g_settingsMutex;
ModSettings g_settings;

std::mutex g_patchedMutex;
std::vector<PatchedFeature> g_patchedFeatures;

PVOID g_dllNotifyCookie = nullptr;
LdrUnregisterDllNotification_t g_pLdrUnregisterDllNotification = nullptr;

std::wstring TrimWhitespace(const std::wstring& s) {
    size_t first = s.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos) {
        return {};
    }
    size_t last = s.find_last_not_of(L" \t\r\n");
    return s.substr(first, last - first + 1);
}

void LoadSettings() {
    ModSettings loaded;

    for (int i = 0;; ++i) {
        auto setting =
            WindhawkUtils::StringSetting::make(L"additionalModules[%d]", i);
        if (!*setting.get()) {
            break;
        }
        std::wstring part = TrimWhitespace(setting.get());
        if (!part.empty()) {
            loaded.additionalModules.push_back(std::move(part));
        }
    }

    loaded.scanAllLargeModules = Wh_GetIntSetting(L"scanAllLargeModules") != 0;
    int minMb = Wh_GetIntSetting(L"minLargeModuleSizeMB");
    if (minMb < 1) {
        minMb = 1;
    } else if (minMb > 1024) {
        minMb = 1024;
    }
    loaded.minLargeModuleBytes = static_cast<DWORD>(minMb) * 1024u * 1024u;

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = std::move(loaded);
}

bool WildcardMatchIgnoreCase(const WCHAR* pattern, const WCHAR* text) {
    if (!pattern || !text) {
        return false;
    }
    const WCHAR* pStar = nullptr;
    const WCHAR* tStar = nullptr;
    while (*text) {
        if (*pattern == L'*') {
            pStar = pattern++;
            tStar = text;
        } else if (*pattern == L'?' ||
                   towlower(static_cast<wint_t>(*pattern)) ==
                       towlower(static_cast<wint_t>(*text))) {
            ++pattern;
            ++text;
        } else if (pStar) {
            pattern = pStar + 1;
            text = ++tStar;
        } else {
            return false;
        }
    }
    while (*pattern == L'*') {
        ++pattern;
    }
    return *pattern == L'\0';
}

const WCHAR* ExtractBaseName(const WCHAR* path) {
    if (!path) {
        return L"";
    }
    const WCHAR* lastSlash = wcsrchr(path, L'\\');
    const WCHAR* lastFwd = wcsrchr(path, L'/');
    const WCHAR* sep =
        (lastSlash && lastFwd)
            ? (lastSlash > lastFwd ? lastSlash : lastFwd)
            : (lastSlash ? lastSlash : lastFwd);
    return sep ? sep + 1 : path;
}

bool IsProtectionReadable(DWORD protect) {
    if (protect == 0 || (protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0) {
        return false;
    }
    const DWORD baseProtect = protect & 0xFFu;
    return baseProtect == PAGE_READONLY || baseProtect == PAGE_READWRITE ||
           baseProtect == PAGE_WRITECOPY || baseProtect == PAGE_EXECUTE_READ ||
           baseProtect == PAGE_EXECUTE_READWRITE ||
           baseProtect == PAGE_EXECUTE_WRITECOPY;
}

bool IsProtectionWritable(DWORD protect) {
    if (protect == 0 || (protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0) {
        return false;
    }
    const DWORD baseProtect = protect & 0xFFu;
    return baseProtect == PAGE_READWRITE || baseProtect == PAGE_WRITECOPY ||
           baseProtect == PAGE_EXECUTE_READWRITE ||
           baseProtect == PAGE_EXECUTE_WRITECOPY;
}

bool IsReadableMemoryRange(const void* addr, SIZE_T len) {
    if (!addr || len == 0) {
        return false;
    }
    const BYTE* cur = static_cast<const BYTE*>(addr);
    const BYTE* end = cur + len;
    if (end < cur) {
        return false;
    }
    while (cur < end) {
        MEMORY_BASIC_INFORMATION mbi{};
        if (VirtualQuery(cur, &mbi, sizeof(mbi)) != sizeof(mbi)) {
            return false;
        }
        if (mbi.State != MEM_COMMIT || !IsProtectionReadable(mbi.Protect)) {
            return false;
        }
        const BYTE* regionEnd =
            static_cast<const BYTE*>(mbi.BaseAddress) + mbi.RegionSize;
        if (regionEnd <= cur) {
            return false;
        }
        cur = regionEnd;
    }
    return true;
}

std::vector<MemRange> CollectReadableRanges(const BYTE* start, SIZE_T len) {
    std::vector<MemRange> ranges;
    if (!start || len == 0) {
        return ranges;
    }
    const BYTE* cur = start;
    const BYTE* limit = start + len;
    if (limit < cur) {
        return ranges;
    }
    while (cur < limit) {
        MEMORY_BASIC_INFORMATION mbi{};
        if (VirtualQuery(cur, &mbi, sizeof(mbi)) != sizeof(mbi)) {
            break;
        }
        const BYTE* regionEnd =
            static_cast<const BYTE*>(mbi.BaseAddress) + mbi.RegionSize;
        if (regionEnd <= cur) {
            break;
        }
        const BYTE* chunkEnd = regionEnd < limit ? regionEnd : limit;
        if (mbi.State == MEM_COMMIT && IsProtectionReadable(mbi.Protect)) {
            if (!ranges.empty() && ranges.back().end == cur) {
                ranges.back().end = chunkEnd;
            } else {
                ranges.push_back({cur, chunkEnd});
            }
        }
        cur = chunkEnd;
    }
    return ranges;
}

const IMAGE_NT_HEADERS* GetValidatedNtHeaders(HMODULE hMod) {
    if (!hMod) {
        return nullptr;
    }
    const BYTE* base = reinterpret_cast<const BYTE*>(hMod);
    if (!IsReadableMemoryRange(base, sizeof(IMAGE_DOS_HEADER))) {
        return nullptr;
    }
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew <= 0 ||
        dos->e_lfanew > 0x1000) {
        return nullptr;
    }
    const BYTE* ntAddr = base + dos->e_lfanew;
    if (!IsReadableMemoryRange(ntAddr, sizeof(IMAGE_NT_HEADERS))) {
        return nullptr;
    }
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(ntAddr);
    if (nt->Signature != IMAGE_NT_SIGNATURE ||
        nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR_MAGIC) {
        return nullptr;
    }
    if (nt->OptionalHeader.SizeOfImage < sizeof(IMAGE_NT_HEADERS)) {
        return nullptr;
    }
    return nt;
}

bool CompareExportNameSafe(const BYTE* base,
                           DWORD imageSize,
                           DWORD nameRva,
                           const char* targetName,
                           int* outCmp) {
    if (nameRva == 0 || nameRva >= imageSize) {
        return false;
    }
    const BYTE* cur = base + nameRva;
    const DWORD maxBytes = imageSize - nameRva;
    const BYTE* cachedRegionEnd = nullptr;

    for (DWORD i = 0; i < maxBytes; ++i) {
        if (cur + i >= cachedRegionEnd) {
            MEMORY_BASIC_INFORMATION mbi{};
            if (VirtualQuery(cur + i, &mbi, sizeof(mbi)) != sizeof(mbi) ||
                mbi.State != MEM_COMMIT || !IsProtectionReadable(mbi.Protect)) {
                return false;
            }
            cachedRegionEnd =
                static_cast<const BYTE*>(mbi.BaseAddress) + mbi.RegionSize;
        }

        const unsigned char c1 = cur[i];
        const unsigned char c2 = static_cast<unsigned char>(targetName[i]);
        if (c1 != c2) {
            *outCmp = (c1 < c2) ? -1 : 1;
            return true;
        }
        if (c1 == '\0') {
            *outCmp = 0;
            return true;
        }
    }
    return false;
}

bool ModuleHasExport(HMODULE hMod,
                     const IMAGE_NT_HEADERS* nt,
                     const char* targetName) {
    if (!hMod || !nt || !targetName) {
        return false;
    }
    if (nt->OptionalHeader.NumberOfRvaAndSizes <= IMAGE_DIRECTORY_ENTRY_EXPORT) {
        return false;
    }
    const IMAGE_DATA_DIRECTORY& expDataDir =
        nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];
    const DWORD imageSize = nt->OptionalHeader.SizeOfImage;
    if (expDataDir.VirtualAddress == 0 ||
        expDataDir.Size < sizeof(IMAGE_EXPORT_DIRECTORY) ||
        expDataDir.VirtualAddress >= imageSize) {
        return false;
    }

    const BYTE* base = reinterpret_cast<const BYTE*>(hMod);
    const BYTE* expAddr = base + expDataDir.VirtualAddress;
    if (!IsReadableMemoryRange(expAddr, sizeof(IMAGE_EXPORT_DIRECTORY))) {
        return false;
    }
    const auto* expDir = reinterpret_cast<const IMAGE_EXPORT_DIRECTORY*>(expAddr);
    if (expDir->NumberOfNames == 0 || expDir->NumberOfNames > 500000u ||
        expDir->AddressOfNames == 0 || expDir->AddressOfNames >= imageSize) {
        return false;
    }

    const SIZE_T tableBytes =
        static_cast<SIZE_T>(expDir->NumberOfNames) * sizeof(DWORD);
    if (tableBytes > imageSize - expDir->AddressOfNames) {
        return false;
    }
    const DWORD* nameRvas =
        reinterpret_cast<const DWORD*>(base + expDir->AddressOfNames);
    if (!IsReadableMemoryRange(nameRvas, tableBytes)) {
        return false;
    }

    DWORD low = 0;
    DWORD high = expDir->NumberOfNames;
    while (low < high) {
        DWORD mid = low + (high - low) / 2;
        int cmp = 0;
        if (!CompareExportNameSafe(base, imageSize, nameRvas[mid], targetName,
                                   &cmp)) {
            return false;
        }
        if (cmp == 0) {
            return true;
        }
        if (cmp < 0) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    return false;
}

bool HasChromiumExports(HMODULE hMod, const IMAGE_NT_HEADERS* nt) {
    if (!nt || nt->OptionalHeader.SizeOfImage < kMinExportProbeImageSize) {
        return false;
    }
    if (ModuleHasExport(hMod, nt, "GetHandleVerifier") &&
        ModuleHasExport(hMod, nt, "IsSandboxedProcess")) {
        return true;
    }
    return ModuleHasExport(hMod, nt, "cef_version_info");
}

bool IsKnownChromiumDllName(const WCHAR* baseName) {
    if (!baseName || !*baseName) {
        return false;
    }
    for (const WCHAR* known : kKnownChromiumDlls) {
        if (_wcsicmp(baseName, known) == 0) {
            return true;
        }
    }
    return false;
}

bool MatchesAdditionalModules(const ModSettings& settings,
                              const WCHAR* fullPath,
                              const WCHAR* baseName) {
    for (const std::wstring& pattern : settings.additionalModules) {
        if (WildcardMatchIgnoreCase(pattern.c_str(), baseName) ||
            (fullPath && *fullPath &&
             WildcardMatchIgnoreCase(pattern.c_str(), fullPath))) {
            return true;
        }
    }
    return false;
}

bool ShouldScanModule(HMODULE hMod,
                      const IMAGE_NT_HEADERS* nt,
                      const WCHAR* fullPath,
                      const WCHAR* baseName,
                      const ModSettings& settings) {
    if (!nt) {
        return false;
    }
    if (MatchesAdditionalModules(settings, fullPath, baseName)) {
        return true;
    }
    if (IsKnownChromiumDllName(baseName)) {
        return true;
    }
    if (HasChromiumExports(hMod, nt)) {
        return true;
    }
    if (settings.scanAllLargeModules &&
        nt->OptionalHeader.SizeOfImage >= settings.minLargeModuleBytes) {
        return true;
    }
    return false;
}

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

bool UpdateFeatureState(volatile LONG* pDefaultState,
                        volatile LONG* pCachedFlags,
                        LONG expectedState,
                        LONG newState) {
    if (!IsReadableMemoryRange(const_cast<const LONG*>(pDefaultState),
                               sizeof(LONG) * 2)) {
        return false;
    }

    MEMORY_BASIC_INFORMATION mbi{};
    if (VirtualQuery(const_cast<const LONG*>(pDefaultState), &mbi,
                     sizeof(mbi)) != sizeof(mbi) ||
        mbi.State != MEM_COMMIT || !IsProtectionReadable(mbi.Protect)) {
        return false;
    }

    const bool writable = IsProtectionWritable(mbi.Protect);
    DWORD oldProtect = 0;
    BOOL changedProtect = FALSE;
    if (!writable) {
        changedProtect = VirtualProtect(const_cast<LONG*>(pDefaultState),
                                        sizeof(LONG) * 2, PAGE_READWRITE,
                                        &oldProtect);
        if (!changedProtect) {
            return false;
        }
    }

    bool updated = false;
    if (InterlockedCompareExchange(pDefaultState, newState, expectedState) ==
        expectedState) {
        // Clear cached context (bits 0..15) and cached state (bits 24..31) so
        // any live FeatureList lookup recomputes from default_state.
        InterlockedAnd(pCachedFlags, 0x00FF0000L);
        updated = true;
    }

    if (changedProtect) {
        VirtualProtect(const_cast<LONG*>(pDefaultState), sizeof(LONG) * 2,
                       oldProtect, &oldProtect);
    }
    return updated;
}

bool PatchFeatureInModule(HMODULE hMod,
                          const IMAGE_NT_HEADERS* nt,
                          const WCHAR* moduleLabel) {
    if (!hMod || !nt) {
        return false;
    }

    const DWORD imageSize = nt->OptionalHeader.SizeOfImage;
    const BYTE* base = reinterpret_cast<const BYTE*>(hMod);
    const BYTE* ntEnd = reinterpret_cast<const BYTE*>(nt) +
                        offsetof(IMAGE_NT_HEADERS, OptionalHeader) +
                        nt->FileHeader.SizeOfOptionalHeader;
    const WORD numSections = nt->FileHeader.NumberOfSections;
    const SIZE_T sectionTableBytes =
        static_cast<SIZE_T>(numSections) * sizeof(IMAGE_SECTION_HEADER);
    if (!IsReadableMemoryRange(ntEnd, sectionTableBytes)) {
        return false;
    }

    const IMAGE_SECTION_HEADER* sections = IMAGE_FIRST_SECTION(nt);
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

    const SIZE_T rdataLen = sectionSpan(rdataSec);
    const SIZE_T dataLen = sectionSpan(dataSec);
    if (rdataLen < kFeatureNameBytes || dataLen < kFeatureStructMinBytes) {
        return false;
    }

    std::vector<MemRange> rdataRanges =
        CollectReadableRanges(base + rdataSec->VirtualAddress, rdataLen);
    std::vector<uintptr_t> stringPtrs;
    for (const MemRange& r : rdataRanges) {
        const BYTE* cur = r.start;
        while (cur < r.end) {
            const BYTE* hit =
                FindBytes(cur, static_cast<SIZE_T>(r.end - cur), kFeatureName,
                          kFeatureNameBytes);
            if (!hit) {
                break;
            }
            stringPtrs.push_back(reinterpret_cast<uintptr_t>(hit));
            cur = hit + 1;
        }
    }
    if (stringPtrs.empty()) {
        return false;
    }

    std::vector<MemRange> dataRanges =
        CollectReadableRanges(base + dataSec->VirtualAddress, dataLen);

    SIZE_T patchedCount = 0;
    SIZE_T matchedDisabledCount = 0;
    std::vector<PatchedFeature> newlyPatched;

    for (const MemRange& r : dataRanges) {
        const SIZE_T rangeLen = static_cast<SIZE_T>(r.end - r.start);
        const SIZE_T misalign =
            (kPtrSize - (reinterpret_cast<uintptr_t>(r.start) & (kPtrSize - 1))) &
            (kPtrSize - 1);
        if (rangeLen <= misalign ||
            (rangeLen - misalign) < kFeatureStructMinBytes) {
            continue;
        }

        const BYTE* p = r.start + misalign;
        const BYTE* pEnd = r.end - kFeatureStructMinBytes;
        for (; p <= pEnd; p += kPtrSize) {
            const uintptr_t candidate = *reinterpret_cast<const uintptr_t*>(p);
            bool ptrMatches = false;
            for (uintptr_t targetPtr : stringPtrs) {
                if (candidate == targetPtr) {
                    ptrMatches = true;
                    break;
                }
            }
            if (!ptrMatches) {
                continue;
            }

            volatile LONG* pDefaultState =
                reinterpret_cast<volatile LONG*>(const_cast<BYTE*>(p + kPtrSize));
            volatile LONG* pCachedFlags = reinterpret_cast<volatile LONG*>(
                const_cast<BYTE*>(p + kPtrSize + sizeof(LONG)));
            const LONG defaultState = *pDefaultState;
            if (defaultState == 1) {
                if (UpdateFeatureState(pDefaultState, pCachedFlags, 1, 0)) {
                    newlyPatched.push_back({hMod, pDefaultState, pCachedFlags});
                    ++patchedCount;
                }
            } else if (defaultState == 0) {
                ++matchedDisabledCount;
            }
        }
    }

    if (!newlyPatched.empty()) {
        std::lock_guard<std::mutex> lock(g_patchedMutex);
        for (const PatchedFeature& item : newlyPatched) {
            const bool alreadyTracked = std::any_of(
                g_patchedFeatures.begin(), g_patchedFeatures.end(),
                [&item](const PatchedFeature& existing) {
                    return existing.pDefaultState == item.pDefaultState;
                });
            if (!alreadyTracked) {
                g_patchedFeatures.push_back(item);
            }
        }
    }

    if (patchedCount > 0) {
        Wh_Log(L"Patched %zu TSFHonorAutocorrectOff feature(s) in %s",
               patchedCount, moduleLabel ? moduleLabel : L"<unknown>");
        return true;
    }

    if (matchedDisabledCount == 0) {
        Wh_Log(L"Found TSFHonorAutocorrectOff string in %s without a matching "
               L"base::Feature struct",
               moduleLabel ? moduleLabel : L"<unknown>");
    }
    return false;
}

void TryPatchModule(HMODULE hMod,
                    const WCHAR* fullPathHint,
                    const WCHAR* baseNameHint) {
    if (!hMod) {
        return;
    }

    const IMAGE_NT_HEADERS* nt = GetValidatedNtHeaders(hMod);
    if (!nt) {
        return;
    }

    WCHAR pathBuf[MAX_PATH];
    const WCHAR* fullPath = fullPathHint;
    const WCHAR* baseName = baseNameHint;
    if (!baseName || !*baseName) {
        DWORD len = GetModuleFileNameW(hMod, pathBuf, MAX_PATH);
        if (len > 0 && len < MAX_PATH) {
            fullPath = pathBuf;
            baseName = ExtractBaseName(pathBuf);
        } else {
            fullPath = L"";
            baseName = L"";
        }
    }

    ModSettings settingsSnapshot;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        settingsSnapshot = g_settings;
    }

    if (ShouldScanModule(hMod, nt, fullPath, baseName, settingsSnapshot)) {
        PatchFeatureInModule(hMod, nt, baseName);
    }
}

VOID CALLBACK
DllNotificationCallback(ULONG NotificationReason,
                        const WH_LDR_DLL_NOTIFICATION_DATA* NotificationData,
                        PVOID Context) {
    if (!NotificationData) {
        return;
    }

    if (NotificationReason == WH_LDR_DLL_NOTIFICATION_REASON_UNLOADED) {
        HMODULE unloadedMod =
            static_cast<HMODULE>(NotificationData->Unloaded.DllBase);
        if (unloadedMod) {
            std::lock_guard<std::mutex> lock(g_patchedMutex);
            std::erase_if(g_patchedFeatures,
                          [unloadedMod](const PatchedFeature& item) {
                              return item.mod == unloadedMod;
                          });
        }
        return;
    }

    if (NotificationReason != WH_LDR_DLL_NOTIFICATION_REASON_LOADED ||
        !NotificationData->Loaded.DllBase) {
        return;
    }

    std::wstring baseName;
    if (NotificationData->Loaded.BaseDllName &&
        NotificationData->Loaded.BaseDllName->Buffer &&
        NotificationData->Loaded.BaseDllName->Length > 0) {
        baseName.assign(
            NotificationData->Loaded.BaseDllName->Buffer,
            NotificationData->Loaded.BaseDllName->Length / sizeof(WCHAR));
    }

    std::wstring fullPath;
    if (NotificationData->Loaded.FullDllName &&
        NotificationData->Loaded.FullDllName->Buffer &&
        NotificationData->Loaded.FullDllName->Length > 0) {
        fullPath.assign(
            NotificationData->Loaded.FullDllName->Buffer,
            NotificationData->Loaded.FullDllName->Length / sizeof(WCHAR));
    }

    TryPatchModule(static_cast<HMODULE>(NotificationData->Loaded.DllBase),
                   fullPath.c_str(), baseName.c_str());
}

void ScanLoadedModules() {
    EnumProcessModules_t pEnumProcessModules = nullptr;
    HMODULE kernel32 = GetModuleHandleW(L"kernel32.dll");
    if (kernel32) {
        pEnumProcessModules = reinterpret_cast<EnumProcessModules_t>(
            GetProcAddress(kernel32, "K32EnumProcessModules"));
    }
    if (!pEnumProcessModules) {
        HMODULE psapi = GetModuleHandleW(L"psapi.dll");
        if (psapi) {
            pEnumProcessModules = reinterpret_cast<EnumProcessModules_t>(
                GetProcAddress(psapi, "EnumProcessModules"));
        }
    }

    if (pEnumProcessModules) {
        DWORD needed = 0;
        std::vector<HMODULE> modules(256);
        for (int attempt = 0; attempt < 3; ++attempt) {
            DWORD bytes = static_cast<DWORD>(modules.size() * sizeof(HMODULE));
            if (!pEnumProcessModules(GetCurrentProcess(), modules.data(), bytes,
                                     &needed)) {
                break;
            }
            size_t count = needed / sizeof(HMODULE);
            if (count <= modules.size()) {
                for (size_t i = 0; i < count; ++i) {
                    HMODULE ref = nullptr;
                    if (GetModuleHandleExW(
                            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                            reinterpret_cast<LPCWSTR>(modules[i]), &ref)) {
                        TryPatchModule(ref, nullptr, nullptr);
                        FreeLibrary(ref);
                    }
                }
                return;
            }
            modules.resize(count + 32);
        }
    }

    TryPatchModule(GetModuleHandleW(nullptr), nullptr, nullptr);
    for (const WCHAR* modName : kKnownChromiumDlls) {
        TryPatchModule(GetModuleHandleW(modName), nullptr, modName);
    }
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing Chromium Predictive Text Fix");
    LoadSettings();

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

    ScanLoadedModules();
    return TRUE;
}

void Wh_ModUninit() {
    if (g_dllNotifyCookie && g_pLdrUnregisterDllNotification) {
        g_pLdrUnregisterDllNotification(g_dllNotifyCookie);
        g_dllNotifyCookie = nullptr;
    }

    std::vector<PatchedFeature> toRestore;
    {
        std::lock_guard<std::mutex> lock(g_patchedMutex);
        toRestore.swap(g_patchedFeatures);
    }

    for (const PatchedFeature& item : toRestore) {
        HMODULE ref = nullptr;
        if (GetModuleHandleExW(
                GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                reinterpret_cast<LPCWSTR>(
                    const_cast<const LONG*>(item.pDefaultState)),
                &ref)) {
            if (ref == item.mod) {
                UpdateFeatureState(item.pDefaultState, item.pCachedFlags, 0, 1);
            }
            FreeLibrary(ref);
        }
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    ScanLoadedModules();
}
