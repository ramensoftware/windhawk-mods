// ==WindhawkMod==
// @id              everything-explorer-search
// @name            Everything Explorer Search
// @description     File Explorer's own search box shows Everything results instead of Windows Search
// @version         1.0.0
// @author          Frixed
// @github          https://github.com/frixed
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lshell32 -lshlwapi -luuid -lpropsys -ladvapi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Everything Explorer Search

Type in File Explorer's normal search box and the tab shows results from
[Everything](https://www.voidtools.com/) instead of Windows Search. There is no
extra window or hotkey: the search box is the native one.

## Requirements
- [Everything](https://www.voidtools.com/) running (app or service). If it
  doesn't respond, the search falls back to Windows Search with the same text
  and folder.
- `Everything64.dll` from the [Everything SDK](https://www.voidtools.com/support/everything/sdk/).
  The mod needs it to query Everything and does not work without it: download
  the SDK, extract `Everything64.dll` from its `dll` folder, put it anywhere you
  like (for example next to `Everything.exe`) and set that path in the mod
  settings. On ARM64 Windows, use an ARM64 build of the Everything SDK DLL: the
  x64 one can't be loaded into Explorer and every search falls back to Windows
  Search.
- Windows 11 24H2 (build 26100). The mod hooks functions of `ExplorerFrame.dll`
  by symbol name, so another Windows build may need an update. If the symbols
  are not found, Explorer keeps using Windows Search.

## How it works
- The mod hooks the search text notifications that Explorer's own search target
  receives while you type. After a short pause (see the settings) the tab
  navigates to the Everything results and Windows Search never starts.
- Texts shorter than a minimum (2 characters by default) are not searched while you type,
  so a single letter does not produce a huge list.
- Emptying the search box (for example deleting the word you searched) takes the tab
  back to the normal view of the folder the search started from. Going to another
  folder empties the box, like a normal search does.
- Opening another tab, or switching to one, also empties the search box.
- Control Panel windows keep their own search.
- The results are a virtual shell folder that lives inside this mod. Its
  registration is answered from memory: nothing is written to your registry.
  It lists real files: context menu, drag and drop, icons and properties are
  delegated to the shell. It refreshes by itself when a result is deleted or
  renamed.
- The current folder is used as the search scope: `"C:\folder\" text`.
- Explorer hands the keyboard focus to the file list when it shows the results.
  The mod gives it back to the search box so you can keep typing (setting
  "Keep the keyboard focus in the search box").

## Windows keywords
The text is sent to Everything with its own syntax (`ext:`, `size:`, `dm:`, `"exact phrase"`,
`a|b`, `!a`...). These Windows keywords are translated when the setting is on:
`kind:` (`document`, `folder`, `music`, `picture`, `video`, `program`), `datemodified:` /
`modified:` / `date:`, `datecreated:` / `created:`, `dateaccessed:` / `accessed:`, and `AND`,
`OR`, `NOT` in upper case.

## Known limitations
- Explorer normally empties the search box when it navigates to a folder that is
  not a Windows search. The mod discards that order for a few seconds after it
  shows results, so what you typed stays in the box. If those symbols are not
  found in your build, the box is emptied and you have to type again.
- Searching again from inside the results folder uses the last valid scope.
- The syntax is Everything's: other Windows keywords and the "Search Tools" tab filters do
  not apply, and file contents are not searched.
- Locations that Everything does not index (some network or cloud folders) show no results.
- After the results appear the mod gives the keyboard focus back to the search box and sends
  an End key press so the next letter is appended instead of replacing the text.
- Explorer decides the command bar of the window from the folder it shows. For the
  results the mod makes it decide as for the folder the search started from, so the
  Windows 11 command bar stays. If those symbols are not found in your build, the
  window can switch to the old Windows 7 style bar (Organize, Include in library...)
  until you open another tab or window.
- The index warning option only changes what Explorer reads while the mod is
  loaded (`WholeFileSystem = 1` in the search preferences). The registry is not
  modified.

## Support the project

If you enjoy using this mod and would like to support its development, you can make a donation through PayPal. Every contribution is appreciated!

[**Donate with PayPal**](https://www.paypal.com/donate?hosted_button_id=W7BHDHGZP6CHY)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- everythingDll: '%ProgramFiles%\Everything\Everything64.dll'
  $name: Everything64.dll path
  $description: Full path to Everything64.dll from the Everything SDK (download the SDK from voidtools.com and extract it). Environment variables such as %ProgramFiles% are accepted.
- maxResults: 1000
  $name: Maximum results
- searchDelay: 300
  $name: Delay before searching (ms)
  $description: How long to wait after the last keystroke before the tab shows the results.
- minLiveChars: 2
  $name: Minimum characters to search while typing
  $description: Shorter texts are not searched while you type, which avoids huge result lists for a single letter (1 to 10).
- translateSyntax: true
  $name: Translate Windows search keywords
  $description: Converts the most common Windows search keywords (kind:, datemodified:, datecreated:, dateaccessed:, AND, OR, NOT) to Everything syntax. Anything else is passed through unchanged.
- restoreSearchFocus: true
  $name: Keep the keyboard focus in the search box
  $description: Explorer gives the focus to the file list after it shows the results. With this on, the focus goes back to the search box so you can keep typing.
- disableIndexWarning: true
  $name: Disable the Windows Search indexing warning
  $description: Explorer reads WholeFileSystem = 1 from the search preferences while the mod is loaded. Nothing is written to the registry.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <exdisp.h>
#include <knownfolders.h>
#include <propsys.h>
#include <propvarutil.h>
#include <commctrl.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cwctype>
#include <functional>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#ifndef SBSP_WRITENOHISTORY
#define SBSP_WRITENOHISTORY 0x08000000
#endif
#ifndef SFVM_WINDOWCREATED
#define SFVM_WINDOWCREATED 15
#endif

// ---------------------------------------------------------------------------
// Own constants and GUIDs (the PKEY_* values from propkey.h are not in mingw's libuuid)
// ---------------------------------------------------------------------------

// {7E3C2A10-4B5D-4F0E-9A57-3D6E8B2C1F44}
static const CLSID CLSID_EvFolder = {0x7e3c2a10, 0x4b5d, 0x4f0e, {0x9a, 0x57, 0x3d, 0x6e, 0x8b, 0x2c, 0x1f, 0x44}};
static const wchar_t kClsidStr[] = L"{7E3C2A10-4B5D-4F0E-9A57-3D6E8B2C1F44}";


#define MKKEY(a, b, c, d0, d1, d2, d3, d4, d5, d6, d7, pid) \
    {{a, b, c, {d0, d1, d2, d3, d4, d5, d6, d7}}, pid}
static const PROPERTYKEY kPkName   = MKKEY(0xB725F130, 0x47EF, 0x101A, 0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC, 10);
static const PROPERTYKEY kPkType   = MKKEY(0xB725F130, 0x47EF, 0x101A, 0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC, 4);
static const PROPERTYKEY kPkSize   = MKKEY(0xB725F130, 0x47EF, 0x101A, 0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC, 12);
static const PROPERTYKEY kPkDate   = MKKEY(0xB725F130, 0x47EF, 0x101A, 0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC, 14);
static const PROPERTYKEY kPkFolder = MKKEY(0xE3E0584C, 0xB788, 0x4A5A, 0xBB, 0x20, 0x7F, 0x5A, 0x44, 0xC9, 0xAC, 0xDD, 6);

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

static std::wstring g_dllPath;  // protected by g_evMutex
static std::atomic<DWORD> g_maxResults{1000};
static std::atomic<DWORD> g_searchDelay{300};
static std::atomic<size_t> g_minLiveChars{2};
static std::atomic<bool> g_restoreFocus{true};
static std::atomic<bool> g_translateSyntax{true};

static HMODULE g_self = nullptr;
static std::atomic<bool> g_disableIndexWarning{true};

// COM objects and windows of the mod that the shell still keeps alive. When unloading,
// wait for them to reach zero: their code lives in this DLL.
static std::atomic<LONG> g_liveObjects{0};
enum LiveKind { LK_ENUM, LK_FOLDER, LK_VIEWCB, LK_NOTIFYWND, LK_FACTORY, LK_BINDDATA, LK_COUNT };
static std::atomic<LONG> g_liveByKind[LK_COUNT];
static inline void LiveInc(LiveKind k) {
    g_liveByKind[k]++;
    g_liveObjects++;
}
static inline void LiveDec(LiveKind k) {
    g_liveByKind[k]--;
    g_liveObjects--;
}

static bool IsSpanishUi() {
    return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_SPANISH;
}

static std::wstring Trim(const std::wstring& s) {
    size_t a = s.find_first_not_of(L" \t\r\n");
    if (a == std::wstring::npos) return L"";
    size_t b = s.find_last_not_of(L" \t\r\n");
    return s.substr(a, b - a + 1);
}

static std::wstring StringSetting(PCWSTR name) {
    return WindhawkUtils::StringSetting::make(name).get();
}

static std::mutex g_evMutex;  // the SDK2 uses global state: serialize everything

static void LoadSettings() {
    // The path accepts environment variables (%LocalAppData%, etc.).
    std::wstring dll = StringSetting(L"everythingDll");
    WCHAR expanded[MAX_PATH] = {};
    DWORD n = ExpandEnvironmentStringsW(dll.c_str(), expanded, ARRAYSIZE(expanded));
    {
        std::lock_guard<std::mutex> lk(g_evMutex);
        g_dllPath = (n && n <= ARRAYSIZE(expanded)) ? expanded : dll;
    }
    int m = Wh_GetIntSetting(L"maxResults");
    g_maxResults = m > 0 ? (DWORD)m : 1000;
    int mc = Wh_GetIntSetting(L"minLiveChars");
    g_minLiveChars = mc >= 1 && mc <= 10 ? (size_t)mc : 2;
    int d = Wh_GetIntSetting(L"searchDelay");
    g_searchDelay = d >= 0 && d <= 5000 ? (DWORD)d : 300;
    g_restoreFocus = Wh_GetIntSetting(L"restoreSearchFocus") != 0;
    g_translateSyntax = Wh_GetIntSetting(L"translateSyntax") != 0;
    g_disableIndexWarning = Wh_GetIntSetting(L"disableIndexWarning") != 0;
}

// ---------------------------------------------------------------------------
// Everything SDK (Everything64.dll), loaded dynamically
// ---------------------------------------------------------------------------

struct EvApi {
    HMODULE h = nullptr;
    void(WINAPI* SetSearchW)(LPCWSTR) = nullptr;
    void(WINAPI* SetMax)(DWORD) = nullptr;
    BOOL(WINAPI* QueryW)(BOOL) = nullptr;
    DWORD(WINAPI* GetNumResults)() = nullptr;
    DWORD(WINAPI* GetResultFullPathNameW)(DWORD, LPWSTR, DWORD) = nullptr;
    void(WINAPI* Reset)() = nullptr;
    // Optional (Everything 1.4.1+ SDK): metadata of each result, read from Everything's index
    // so the shell does not have to read the disk to build the items.
    void(WINAPI* SetRequestFlags)(DWORD) = nullptr;
    BOOL(WINAPI* GetResultSize)(DWORD, LARGE_INTEGER*) = nullptr;
    BOOL(WINAPI* GetResultDateModified)(DWORD, FILETIME*) = nullptr;
    DWORD(WINAPI* GetResultAttributes)(DWORD) = nullptr;
    BOOL(WINAPI* IsFolderResult)(DWORD) = nullptr;
};

// EVERYTHING_REQUEST_* (Everything.h)
static const DWORD kEvReqFullPath = 0x00000004;
static const DWORD kEvReqSize = 0x00000010;
static const DWORD kEvReqDateModified = 0x00000040;
static const DWORD kEvReqAttributes = 0x00000100;
static EvApi g_ev;
static std::atomic<bool> g_evLoaded{false};

// Last answer of EvAvailable and when it was obtained (0 = none: ask again).
static const ULONGLONG kEvCheckTtlMs = 2000;
static std::atomic<ULONGLONG> g_evCheckTick{0};
static std::atomic<bool> g_evCheckOk{false};
static void ForgetEvCheck() { g_evCheckTick = 0; }

static bool LoadEverything() {
    std::lock_guard<std::mutex> lk(g_evMutex);
    ForgetEvCheck();
    g_evLoaded = false;
    if (g_ev.h) {
        FreeLibrary(g_ev.h);
        g_ev = EvApi{};
    }
    g_ev.h = LoadLibraryW(g_dllPath.c_str());
    if (!g_ev.h) return false;
#define LOADFN(n) g_ev.n = reinterpret_cast<decltype(g_ev.n)>(GetProcAddress(g_ev.h, "Everything_" #n))
    LOADFN(SetSearchW);
    LOADFN(SetMax);
    LOADFN(QueryW);
    LOADFN(GetNumResults);
    LOADFN(GetResultFullPathNameW);
    LOADFN(Reset);
    LOADFN(SetRequestFlags);
    LOADFN(GetResultSize);
    LOADFN(GetResultDateModified);
    LOADFN(GetResultAttributes);
    LOADFN(IsFolderResult);
#undef LOADFN
    g_evLoaded = g_ev.SetSearchW && g_ev.SetMax && g_ev.QueryW && g_ev.GetNumResults && g_ev.GetResultFullPathNameW;
    return g_evLoaded;
}

// Everything has to be running for its IPC to answer. This runs on Explorer's
// UI thread, so it does not use the SDK (an unbounded SendMessage, and a long query
// from another window may hold its lock): it asks Everything's IPC window for
// its version with a timeout.
// It is asked on every key press: the answer is kept for kEvCheckTtlMs so typing does not
// send a cross-process message per letter (each one can wait up to 500 ms).
static bool EvAvailable() {
    if (!g_evLoaded) return false;
    ULONGLONG now = GetTickCount64();
    ULONGLONG tick = g_evCheckTick;
    if (tick && now - tick < kEvCheckTtlMs) return g_evCheckOk;
    HWND ev = FindWindowW(L"EVERYTHING_TASKBAR_NOTIFICATION", nullptr);
    if (!ev) ev = FindWindowW(L"EVERYTHING_TASKBAR_NOTIFICATION_(1.5a)", nullptr);
    const UINT kGetMajorVersion = 0;  // EVERYTHING_IPC_GET_MAJOR_VERSION, sent with WM_USER
    DWORD_PTR major = 0;
    bool ok = ev && SendMessageTimeoutW(ev, WM_USER, kGetMajorVersion, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 500, &major) && major > 0;
    g_evCheckOk = ok;
    g_evCheckTick = GetTickCount64() | 1;  // never 0, which means "no answer"
    return ok;
}

// ---------------------------------------------------------------------------
// PIDLs propios
//   SIG_QUERY: child of the root; text = full Everything query
//   SIG_FILE : child of a query folder; data = real absolute PIDL + path (older versions)
//   SIG_FILE2: same, with the metadata Everything gave between the PIDL and the path
// ---------------------------------------------------------------------------

#pragma pack(push, 1)
struct EvId {
    USHORT cb;
    USHORT sig;
};

// Metadata of a result as Everything reported it. It answers the Size, Date modified and
// Folder columns (and sorting by them) without asking the shell.
struct EvFileMeta {
    ULONGLONG size;
    FILETIME mtime;
    DWORD attributes;  // FILE_ATTRIBUTE_*; DIRECTORY is always right when EVM_KIND is set
    BYTE flags;        // EVM_*
};
#pragma pack(pop)

enum : BYTE {
    EVM_KIND = 1,  // it is known whether the result is a file or a folder
    EVM_SIZE = 2,
    EVM_DATE = 4,
};

static const USHORT SIG_QUERY = 0x5145;
static const USHORT SIG_FILE = 0x4546;
static const USHORT SIG_FILE2 = 0x4746;

static PITEMID_CHILD MakeItem(USHORT sig, const void* data, UINT bytes) {
    UINT cb = sizeof(EvId) + bytes;
    if (cb > 0xFFFF - sizeof(USHORT)) return nullptr;
    BYTE* p = (BYTE*)CoTaskMemAlloc(cb + sizeof(USHORT));
    if (!p) return nullptr;
    EvId* id = (EvId*)p;
    id->cb = (USHORT)cb;
    id->sig = sig;
    memcpy(p + sizeof(EvId), data, bytes);
    *(USHORT*)(p + cb) = 0;
    return (PITEMID_CHILD)p;
}

// Result item: real absolute PIDL, the metadata from Everything and the path (to sort and
// fill the columns without asking the shell).
// Written straight into the final block (same layout as MakeItem), without an intermediate copy.
static PITEMID_CHILD MakeFileItem(PCIDLIST_ABSOLUTE abs, const EvFileMeta& meta, const wchar_t* path) {
    UINT pidlBytes = ILGetSize(abs);
    UINT pathBytes = (UINT)((wcslen(path) + 1) * sizeof(WCHAR));
    UINT cb = sizeof(EvId) + pidlBytes + sizeof(EvFileMeta) + pathBytes;
    if (cb > 0xFFFF - sizeof(USHORT)) return nullptr;
    BYTE* p = (BYTE*)CoTaskMemAlloc(cb + sizeof(USHORT));
    if (!p) return nullptr;
    EvId* id = (EvId*)p;
    id->cb = (USHORT)cb;
    id->sig = SIG_FILE2;
    BYTE* d = p + sizeof(EvId);
    memcpy(d, abs, pidlBytes);
    d += pidlBytes;
    memcpy(d, &meta, sizeof(EvFileMeta));
    d += sizeof(EvFileMeta);
    memcpy(d, path, pathBytes);
    *(USHORT*)(p + cb) = 0;
    return (PITEMID_CHILD)p;
}

static PITEMID_CHILD MakeQueryItem(const std::wstring& q) {
    return MakeItem(SIG_QUERY, q.c_str(), (UINT)((q.size() + 1) * sizeof(WCHAR)));
}

static const EvId* AsEv(const ITEMIDLIST* pidl, USHORT sig) {
    const EvId* id = (const EvId*)pidl;
    return (id && id->cb >= sizeof(EvId) && id->sig == sig) ? id : nullptr;
}

// A result item, in the current format or in the one of older versions (they can still be in
// the history of a tab).
static const EvId* AsFile(const ITEMIDLIST* pidl) {
    const EvId* id = AsEv(pidl, SIG_FILE2);
    return id ? id : AsEv(pidl, SIG_FILE);
}

static std::wstring QueryText(const EvId* id) {
    return std::wstring((const WCHAR*)((const BYTE*)id + sizeof(EvId)));
}

static PCIDLIST_ABSOLUTE RealPidl(const EvId* id) {
    return (PCIDLIST_ABSOLUTE)((const BYTE*)id + sizeof(EvId));
}

// Metadata stored after the real PIDL; false for items from older versions.
static bool ItemMeta(const EvId* id, EvFileMeta& out) {
    if (id->sig != SIG_FILE2) return false;
    UINT used = sizeof(EvId) + ILGetSize(RealPidl(id));
    if (id->cb < used + sizeof(EvFileMeta)) return false;
    memcpy(&out, (const BYTE*)id + used, sizeof(EvFileMeta));  // unaligned: copy it out
    return true;
}

// Path stored after the real PIDL (and the metadata); nullptr for items from older versions.
static const wchar_t* ItemPath(const EvId* id) {
    UINT used = sizeof(EvId) + ILGetSize(RealPidl(id)) + (id->sig == SIG_FILE2 ? sizeof(EvFileMeta) : 0);
    if (id->cb < used + 2 * sizeof(WCHAR)) return nullptr;
    const wchar_t* p = (const wchar_t*)((const BYTE*)id + used);
    return p[(id->cb - used) / sizeof(WCHAR) - 1] == 0 ? p : nullptr;
}

// Resolves the real item behind a SIG_FILE item.
struct Real {
    IShellFolder* parent = nullptr;
    PCUITEMID_CHILD child = nullptr;
    PCIDLIST_ABSOLUTE abs = nullptr;
    ~Real() {
        if (parent) parent->Release();
    }
};

static HRESULT BindReal(PCUITEMID_CHILD pidl, Real& r) {
    const EvId* id = AsFile(pidl);
    if (!id) return E_INVALIDARG;
    r.abs = RealPidl(id);
    return SHBindToParent(r.abs, IID_PPV_ARGS(&r.parent), &r.child);
}

static bool SameKey(const PROPERTYKEY& a, const PROPERTYKEY& b) { return a.pid == b.pid && a.fmtid == b.fmtid; }

// Values the mod knows without the shell: Size and Date modified from Everything's metadata,
// Folder from the stored path. E_NOTIMPL: ask the shell.
// The Name column is left to the shell: its text depends on "hide file name extensions".
static HRESULT LocalProp(const EvId* id, const PROPERTYKEY& key, PROPVARIANT* pv) {
    PropVariantInit(pv);
    if (SameKey(key, kPkFolder)) {
        const wchar_t* path = ItemPath(id);
        if (!path) return E_NOTIMPL;
        const wchar_t* name = PathFindFileNameW(path);
        size_t len = (size_t)(name - path);
        // "C:\a\b\x.txt" -> "C:\a\b"; "C:\x.txt" -> "C:\" (a root keeps its backslash).
        if (len > 3 && path[len - 1] == L'\\') len--;
        if (!len) return E_NOTIMPL;
        std::wstring dir(path, len);
        pv->vt = VT_LPWSTR;
        HRESULT hr = SHStrDupW(dir.c_str(), &pv->pwszVal);
        if (FAILED(hr)) PropVariantInit(pv);
        return hr;
    }
    bool size = SameKey(key, kPkSize);
    if (!size && !SameKey(key, kPkDate)) return E_NOTIMPL;
    EvFileMeta m;
    if (!ItemMeta(id, m) || !(m.flags & EVM_KIND)) return E_NOTIMPL;
    if (size) {
        if (m.attributes & FILE_ATTRIBUTE_DIRECTORY) return S_OK;  // folders have no size: VT_EMPTY, as in Explorer
        if (!(m.flags & EVM_SIZE)) return E_NOTIMPL;
        pv->vt = VT_UI8;
        pv->uhVal.QuadPart = m.size;
        return S_OK;
    }
    if (!(m.flags & EVM_DATE)) return E_NOTIMPL;
    pv->vt = VT_FILETIME;
    pv->filetime = m.mtime;
    return S_OK;
}

static HRESULT GetProp(PCUITEMID_CHILD pidl, const PROPERTYKEY& key, PROPVARIANT* pv) {
    const EvId* id = AsFile(pidl);
    if (!id) return E_INVALIDARG;
    HRESULT hr0 = LocalProp(id, key, pv);
    if (hr0 != E_NOTIMPL) return hr0;
    IShellItem2* si = nullptr;
    HRESULT hr = SHCreateItemFromIDList(RealPidl(id), IID_PPV_ARGS(&si));
    if (FAILED(hr)) return hr;
    hr = si->GetProperty(key, pv);
    si->Release();
    return hr;
}

static HRESULT StringToStrRet(PCWSTR s, STRRET* psr) {
    psr->uType = STRRET_WSTR;
    return SHStrDupW(s, &psr->pOleStr);
}

static HRESULT Cmp(int r) {
    return MAKE_HRESULT(SEVERITY_SUCCESS, 0, (USHORT)(short)(r < 0 ? -1 : (r > 0 ? 1 : 0)));
}

// StrCmpLogicalW (the "natural" order of Explorer) on the first na / nb characters of a and b.
// Sorting calls it for every comparison: the prefixes are copied into stack buffers when they
// fit, so nothing is allocated in the usual case.
static int CmpLogicalPrefix(const wchar_t* a, size_t na, const wchar_t* b, size_t nb) {
    wchar_t ba[MAX_PATH + 1], bb[MAX_PATH + 1];
    if (na <= MAX_PATH && nb <= MAX_PATH) {
        wmemcpy(ba, a, na);
        ba[na] = 0;
        wmemcpy(bb, b, nb);
        bb[nb] = 0;
        return StrCmpLogicalW(ba, bb);
    }
    std::wstring da(a, na), db(b, nb);
    return StrCmpLogicalW(da.c_str(), db.c_str());
}

// Hash for unordered maps keyed by std::wstring that are looked up with a wchar_t* or a
// wstring_view, without building a std::wstring for each lookup.
struct WStrHash {
    using is_transparent = void;
    size_t operator()(std::wstring_view s) const noexcept { return std::hash<std::wstring_view>{}(s); }
};

static std::wstring Lower(std::wstring s) {
    if (!s.empty()) CharLowerBuffW(&s[0], (DWORD)s.size());
    return s;
}

// "C:\folder\" -> "C:\folder"; drive roots ("C:\") stay as they are.
static std::wstring StripSlash(std::wstring s) {
    while (s.size() > 3 && s.back() == L'\\') s.pop_back();
    return s;
}

// The stored query has the form `"C:\folder\" text` (or just `text` without a scope).
static void SplitQuery(const std::wstring& full, std::wstring& scope, std::wstring& text) {
    scope.clear();
    text = full;
    if (full.size() > 2 && full[0] == L'"') {
        size_t e = full.find(L"\" ", 1);
        if (e != std::wstring::npos) {
            scope = full.substr(1, e - 1);
            text = full.substr(e + 2);
        }
    }
}

// Name the shell shows for the folder (localized: "Downloads", "This PC"...).
static std::wstring FolderLabel(const std::wstring& path) {
    static std::mutex m;
    static std::wstring lastPath, lastLabel;
    {
        std::lock_guard<std::mutex> lk(m);
        if (path == lastPath) return lastLabel;
    }
    std::wstring clean = StripSlash(path);
    std::wstring label;
    PIDLIST_ABSOLUTE p = nullptr;
    if (SUCCEEDED(SHParseDisplayName(clean.c_str(), nullptr, &p, 0, nullptr)) && p) {
        PWSTR s = nullptr;
        if (SUCCEEDED(SHGetNameFromIDList(p, SIGDN_NORMALDISPLAY, &s))) {
            label = s;
            CoTaskMemFree(s);
        }
        ILFree(p);
    }
    if (label.empty()) label = PathFindFileNameW(clean.c_str());
    std::lock_guard<std::mutex> lk(m);
    lastPath = path;
    lastLabel = label;
    return label;
}

// Tab title: "text — in Downloads" (or "en Descargas" with Windows in Spanish).
static std::wstring SearchTitle(const std::wstring& text, const std::wstring& scope) {
    if (scope.empty()) return text;
    return text + (IsSpanishUi() ? L" \u2014 en " : L" \u2014 in ") + FolderLabel(scope);
}

// ---------------------------------------------------------------------------
// Columnas
// ---------------------------------------------------------------------------

struct Col {
    const wchar_t* name;
    const PROPERTYKEY* key;
    int cx;
    SHCOLSTATEF state;
};
static const Col kCols[] = {
    {L"Name", &kPkName, 32, SHCOLSTATE_TYPE_STR | SHCOLSTATE_ONBYDEFAULT},
    {L"Folder", &kPkFolder, 44, SHCOLSTATE_TYPE_STR | SHCOLSTATE_ONBYDEFAULT},
    {L"Type", &kPkType, 20, SHCOLSTATE_TYPE_STR | SHCOLSTATE_ONBYDEFAULT},
    {L"Size", &kPkSize, 12, SHCOLSTATE_TYPE_INT | SHCOLSTATE_ONBYDEFAULT},
    {L"Date modified", &kPkDate, 22, SHCOLSTATE_TYPE_DATE | SHCOLSTATE_ONBYDEFAULT},
};

// ---------------------------------------------------------------------------
// IEnumIDList over a vector
// ---------------------------------------------------------------------------

class EvEnum : public IEnumIDList {
    LONG m_ref = 1;
    std::vector<PITEMID_CHILD> m_items;
    size_t m_pos = 0;

public:
    explicit EvEnum(std::vector<PITEMID_CHILD>&& v) : m_items(std::move(v)) { LiveInc(LK_ENUM); }
    virtual ~EvEnum() {
        for (auto p : m_items) CoTaskMemFree(p);
        LiveDec(LK_ENUM);
    }
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == __uuidof(IEnumIDList)) {
            *ppv = static_cast<IEnumIDList*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&m_ref); }
    STDMETHODIMP_(ULONG) Release() override {
        ULONG r = InterlockedDecrement(&m_ref);
        if (!r) delete this;
        return r;
    }
    STDMETHODIMP Next(ULONG celt, PITEMID_CHILD* rgelt, ULONG* pf) override {
        ULONG n = 0;
        while (n < celt && m_pos < m_items.size()) rgelt[n++] = (PITEMID_CHILD)ILClone(m_items[m_pos++]);
        if (pf) *pf = n;
        return n == celt ? S_OK : S_FALSE;
    }
    STDMETHODIMP Skip(ULONG c) override {
        m_pos = (m_pos + c > m_items.size()) ? m_items.size() : m_pos + c;
        return m_pos < m_items.size() ? S_OK : S_FALSE;
    }
    STDMETHODIMP Reset() override {
        m_pos = 0;
        return S_OK;
    }
    STDMETHODIMP Clone(IEnumIDList**) override { return E_NOTIMPL; }
};

// ---------------------------------------------------------------------------
// File system bind data
//   Put in a bind context under STR_FILE_SYS_BIND_DATA (with STGM_CREATE), the shell's
//   parser takes the attributes, size and date of the last element from here instead of
//   reading the disk. Everything already has that data in its index.
//   IFileSystemBindData is declared here with its own name so it does not depend on the
//   mingw headers; the vtable is the same (SetFindData, GetFindData).
// ---------------------------------------------------------------------------

// {01E18D10-4D8B-11D2-855D-006008059367}
static const IID kIID_IFileSystemBindData = {0x01e18d10, 0x4d8b, 0x11d2, {0x85, 0x5d, 0x00, 0x60, 0x08, 0x05, 0x93, 0x67}};
static const wchar_t kStrFileSysBindData[] = L"File System Bind Data";  // STR_FILE_SYS_BIND_DATA

struct IEvFileSystemBindData : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE SetFindData(const WIN32_FIND_DATAW* pfd) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetFindData(WIN32_FIND_DATAW* pfd) = 0;
};

class FsBindData : public IEvFileSystemBindData {
    LONG m_ref = 1;
    WIN32_FIND_DATAW m_fd = {};

public:
    FsBindData() { LiveInc(LK_BINDDATA); }
    virtual ~FsBindData() { LiveDec(LK_BINDDATA); }
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == kIID_IFileSystemBindData) {
            *ppv = static_cast<IEvFileSystemBindData*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&m_ref); }
    STDMETHODIMP_(ULONG) Release() override {
        ULONG r = InterlockedDecrement(&m_ref);
        if (!r) delete this;
        return r;
    }
    STDMETHODIMP SetFindData(const WIN32_FIND_DATAW* pfd) override {
        if (!pfd) return E_INVALIDARG;
        m_fd = *pfd;
        return S_OK;
    }
    STDMETHODIMP GetFindData(WIN32_FIND_DATAW* pfd) override {
        if (!pfd) return E_INVALIDARG;
        *pfd = m_fd;
        return S_OK;
    }
};

// Metadata of result i of the last query. With g_evMutex held. Everything reports an unknown
// size or date as all ones; the SDK functions are missing in old versions of the DLL.
static void ReadMeta(DWORD i, EvFileMeta& m) {
    m = {};
    DWORD attr = g_ev.GetResultAttributes ? g_ev.GetResultAttributes(i) : INVALID_FILE_ATTRIBUTES;
    if (g_ev.IsFolderResult) {
        bool folder = g_ev.IsFolderResult(i) != FALSE;
        m.attributes = attr != INVALID_FILE_ATTRIBUTES ? attr : 0;
        if (folder)
            m.attributes |= FILE_ATTRIBUTE_DIRECTORY;
        else
            m.attributes &= ~FILE_ATTRIBUTE_DIRECTORY;
        m.flags |= EVM_KIND;
    } else if (attr != INVALID_FILE_ATTRIBUTES) {
        m.attributes = attr;
        m.flags |= EVM_KIND;
    }
    LARGE_INTEGER size;
    if (g_ev.GetResultSize && g_ev.GetResultSize(i, &size) && size.QuadPart >= 0) {
        m.size = (ULONGLONG)size.QuadPart;
        m.flags |= EVM_SIZE;
    }
    FILETIME ft;
    if (g_ev.GetResultDateModified && g_ev.GetResultDateModified(i, &ft)) {
        ULONGLONG v = ((ULONGLONG)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
        if (v != 0 && v != ~0ULL) {
            m.mtime = ft;
            m.flags |= EVM_DATE;
        }
    }
}

// One bind context for a whole enumeration: the find data is changed before each parse.
class FastParser {
    IBindCtx* m_bc = nullptr;
    FsBindData* m_bd = nullptr;

public:
    FastParser() {
        if (FAILED(CreateBindCtx(0, &m_bc))) {
            m_bc = nullptr;
            return;
        }
        BIND_OPTS bo = {sizeof(bo), 0, STGM_CREATE, 0};  // "need not exist": the parser does not check the disk
        m_bd = new FsBindData;
        if (FAILED(m_bc->SetBindOptions(&bo)) ||
            FAILED(m_bc->RegisterObjectParam(const_cast<LPOLESTR>(kStrFileSysBindData), m_bd))) {
            m_bc->Release();
            m_bc = nullptr;
        }
    }
    ~FastParser() {
        if (m_bc) {
            m_bc->RevokeObjectParam(const_cast<LPOLESTR>(kStrFileSysBindData));
            m_bc->Release();
        }
        if (m_bd) m_bd->Release();
    }
    FastParser(const FastParser&) = delete;
    FastParser& operator=(const FastParser&) = delete;

    // nullptr if it cannot be built this way (the caller falls back to ILCreateFromPathW).
    PIDLIST_ABSOLUTE Parse(const std::wstring& path, const EvFileMeta& m) {
        if (!m_bc || !(m.flags & EVM_KIND)) return nullptr;
        WIN32_FIND_DATAW fd = {};
        fd.dwFileAttributes = m.attributes ? m.attributes : FILE_ATTRIBUTE_NORMAL;
        if (m.flags & EVM_SIZE) {
            fd.nFileSizeLow = (DWORD)m.size;
            fd.nFileSizeHigh = (DWORD)(m.size >> 32);
        }
        if (m.flags & EVM_DATE) fd.ftLastWriteTime = fd.ftCreationTime = fd.ftLastAccessTime = m.mtime;
        lstrcpynW(fd.cFileName, PathFindFileNameW(path.c_str()), ARRAYSIZE(fd.cFileName));
        m_bd->SetFindData(&fd);
        PIDLIST_ABSOLUTE abs = nullptr;
        if (FAILED(SHParseDisplayName(path.c_str(), m_bc, &abs, 0, nullptr))) return nullptr;
        return abs;
    }
};

// ---------------------------------------------------------------------------
// The virtual folder
//   Root (::{CLSID}): empty; ParseDisplayName(text) -> SIG_QUERY item
//   BindToObject(SIG_QUERY) -> query folder, which lists Everything results
// ---------------------------------------------------------------------------

class EvFolder : public IShellFolder2, public IPersistFolder2 {
    LONG m_ref = 1;
    PIDLIST_ABSOLUTE m_pidl = nullptr;
    std::wstring m_query;
    bool m_isQuery = false;
    // Results of the last enumeration by path (lowercase), each with a copy of its item, to
    // know whether a shell change notification affects any result and to take a deleted one
    // out of the view by itself. Ordered, so a folder's results are found with lower_bound.
    // EnumObjects can run on a background thread of the view.
    using ResultMap = std::map<std::wstring, PITEMID_CHILD, std::less<>>;
    std::mutex m_resMutex;
    ResultMap m_results;

    static void FreeResults(ResultMap& m) {
        for (auto& e : m) CoTaskMemFree(e.second);
        m.clear();
    }

    // Results that are `lower` itself or, with folder = true, inside it. With m_resMutex held.
    template <typename Fn>
    void ForAffectedLocked(const std::wstring& lower, bool folder, Fn fn) {
        auto it = m_results.find(lower);
        if (it != m_results.end()) it = fn(it);
        if (!folder) return;
        std::wstring prefix = lower + L"\\";
        for (it = m_results.lower_bound(prefix); it != m_results.end() && !it->first.compare(0, prefix.size(), prefix);)
            it = fn(it);
    }

    // Cache of shell properties to sort by Type / Size / Date: without it,
    // every comparison creates two IShellItem2 objects and hits the disk. It is keyed by path and
    // cleared on re-enumeration, when it fills up and after a while without sorting.
    struct SortRow {
        PROPVARIANT pv[ARRAYSIZE(kCols)];
        bool have[ARRAYSIZE(kCols)] = {};
        bool ok[ARRAYSIZE(kCols)] = {};
        SortRow() {
            for (auto& v : pv) PropVariantInit(&v);
        }
        ~SortRow() {
            for (auto& v : pv) PropVariantClear(&v);
        }
        SortRow(const SortRow&) = delete;
        SortRow& operator=(const SortRow&) = delete;
    };
    std::recursive_mutex m_sortMutex;
    std::unordered_map<std::wstring, SortRow, WStrHash, std::equal_to<>> m_sortCache;
    ULONGLONG m_sortTick = 0;

    // With m_sortMutex held. The pointer is valid until the cache is cleared.
    // The lookup uses the path as it is: a std::wstring is only built when a row is added.
    const PROPVARIANT* SortProp(PCUITEMID_CHILD pidl, const wchar_t* path, UINT col) {
        auto it = m_sortCache.find(std::wstring_view(path));
        if (it == m_sortCache.end()) it = m_sortCache.try_emplace(std::wstring(path)).first;
        SortRow& row = it->second;
        if (!row.have[col]) {
            row.have[col] = true;
            row.ok[col] = SUCCEEDED(GetProp(pidl, *kCols[col].key, &row.pv[col]));
            if (!row.ok[col]) PropVariantClear(&row.pv[col]);
        }
        return row.ok[col] ? &row.pv[col] : nullptr;
    }

    // Parent folders of the results, keyed by the bytes of their PIDL. The view asks for the
    // attributes, name and UI objects of every item on each repaint, and the results usually
    // share folders: SHBindToParent runs once per folder instead of once per call. Cleared on
    // re-enumeration and when it fills up. The view already uses this folder from its UI and
    // background threads, and the cached folders are used the same way.
    static const size_t kMaxParents = 512;
    std::mutex m_parentMutex;
    std::unordered_map<std::string, IShellFolder*> m_parents;

    void ClearParents() {
        std::unordered_map<std::string, IShellFolder*> old;
        {
            std::lock_guard<std::mutex> lk(m_parentMutex);
            old.swap(m_parents);
        }
        for (auto& e : old) e.second->Release();
    }

    HRESULT BindRealCached(PCUITEMID_CHILD pidl, Real& r) {
        const EvId* id = AsFile(pidl);
        if (!id) return E_INVALIDARG;
        PCIDLIST_ABSOLUTE abs = RealPidl(id);
        if (ILIsEmpty(abs)) return BindReal(pidl, r);
        PCUITEMID_CHILD last = ILFindLastID(abs);
        std::string key((const char*)abs, (size_t)((const BYTE*)last - (const BYTE*)abs));
        r.abs = abs;
        {
            std::lock_guard<std::mutex> lk(m_parentMutex);
            auto it = m_parents.find(key);
            if (it != m_parents.end()) {
                r.parent = it->second;
                r.parent->AddRef();
                r.child = last;
                return S_OK;
            }
        }
        // Outside the lock: binding the folder can be slow and must not hold back other items.
        HRESULT hr = SHBindToParent(abs, IID_PPV_ARGS(&r.parent), &r.child);
        if (FAILED(hr)) return hr;
        std::lock_guard<std::mutex> lk(m_parentMutex);
        if (m_parents.size() >= kMaxParents) {
            for (auto& e : m_parents) e.second->Release();
            m_parents.clear();
        }
        if (m_parents.emplace(std::move(key), r.parent).second) r.parent->AddRef();  // another thread may have won
        return S_OK;
    }

public:
    EvFolder() { LiveInc(LK_FOLDER); }
    virtual ~EvFolder() {
        for (auto& e : m_parents) e.second->Release();
        FreeResults(m_results);
        if (m_pidl) ILFree(m_pidl);
        LiveDec(LK_FOLDER);
    }

    const std::wstring& Query() const { return m_query; }

    // folder = true: also matches if `lower` is a folder that contains a result.
    bool Affects(const std::wstring& lower, bool folder) {
        std::lock_guard<std::mutex> lk(m_resMutex);
        bool hit = false;
        ForAffectedLocked(lower, folder, [&](ResultMap::iterator) {
            hit = true;
            return m_results.end();  // one is enough
        });
        return hit;
    }

    // Takes the affected results out of the list and returns their items (owned by the caller,
    // free them with CoTaskMemFree).
    std::vector<PITEMID_CHILD> TakeAffected(const std::wstring& lower, bool folder) {
        std::vector<PITEMID_CHILD> out;
        std::lock_guard<std::mutex> lk(m_resMutex);
        ForAffectedLocked(lower, folder, [&](ResultMap::iterator it) {
            out.push_back(it->second);
            return m_results.erase(it);
        });
        return out;
    }

    // IUnknown
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        *ppv = nullptr;
        if (riid == IID_IUnknown || riid == __uuidof(IShellFolder) || riid == __uuidof(IShellFolder2))
            *ppv = static_cast<IShellFolder2*>(this);
        else if (riid == __uuidof(IPersist) || riid == __uuidof(IPersistFolder) || riid == __uuidof(IPersistFolder2))
            *ppv = static_cast<IPersistFolder2*>(this);
        else
            return E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&m_ref); }
    STDMETHODIMP_(ULONG) Release() override {
        ULONG r = InterlockedDecrement(&m_ref);
        if (!r) delete this;
        return r;
    }

    // IPersist / IPersistFolder / IPersistFolder2
    STDMETHODIMP GetClassID(CLSID* p) override {
        *p = CLSID_EvFolder;
        return S_OK;
    }
    STDMETHODIMP Initialize(PCIDLIST_ABSOLUTE pidl) override {
        if (m_pidl) ILFree(m_pidl);
        m_pidl = ILCloneFull(pidl);
        return m_pidl ? S_OK : E_OUTOFMEMORY;
    }
    STDMETHODIMP GetCurFolder(PIDLIST_ABSOLUTE* ppidl) override {
        *ppidl = m_pidl ? ILCloneFull(m_pidl) : nullptr;
        return *ppidl ? S_OK : E_FAIL;
    }

    // IShellFolder
    STDMETHODIMP ParseDisplayName(HWND, IBindCtx*, LPWSTR name, ULONG* eaten, PIDLIST_RELATIVE* ppidl, ULONG* attr) override {
        *ppidl = nullptr;
        if (m_isQuery || !name || !*name) return E_INVALIDARG;
        *ppidl = (PIDLIST_RELATIVE)MakeQueryItem(name);
        if (eaten) *eaten = (ULONG)wcslen(name);
        if (attr) *attr &= (SFGAO_FOLDER | SFGAO_BROWSABLE);
        return *ppidl ? S_OK : E_OUTOFMEMORY;
    }

    STDMETHODIMP EnumObjects(HWND, SHCONTF flags, IEnumIDList** ppenum) override {
        // Results are never folders of this folder (GetAttributesOf removes SFGAO_FOLDER):
        // asked for folders only (navigation pane, "has subfolders" checks) there is nothing to
        // list, and Everything is not queried for it. The caches and the result list stay.
        if ((flags & (SHCONTF_FOLDERS | SHCONTF_NONFOLDERS)) == SHCONTF_FOLDERS) {
            *ppenum = new EvEnum(std::vector<PITEMID_CHILD>());
            return S_OK;
        }
        {
            std::lock_guard<std::recursive_mutex> lk(m_sortMutex);
            m_sortCache.clear();  // values may have changed
        }
        ClearParents();  // a folder may have been renamed or deleted
        std::vector<PITEMID_CHILD> items;
        ResultMap results;
        struct Found {
            std::wstring path;
            EvFileMeta meta;
        };
        std::vector<Found> found;
        if (m_isQuery && !m_query.empty()) {
            // Only the IPC query runs under the lock: building the PIDLs can hit the disk and
            // must not block the other windows that query Everything.
            std::lock_guard<std::mutex> lk(g_evMutex);
            if (g_ev.h && g_ev.QueryW) {
                g_ev.SetSearchW(m_query.c_str());
                g_ev.SetMax(g_maxResults);
                if (g_ev.SetRequestFlags)
                    g_ev.SetRequestFlags(kEvReqFullPath | kEvReqSize | kEvReqDateModified | kEvReqAttributes);
                if (g_ev.QueryW(TRUE)) {
                    DWORD n = g_ev.GetNumResults();
                    found.reserve(n);
                    std::vector<WCHAR> buf(32768);
                    for (DWORD i = 0; i < n; i++) {
                        if (!g_ev.GetResultFullPathNameW(i, buf.data(), (DWORD)buf.size())) continue;
                        Found f{buf.data(), {}};
                        ReadMeta(i, f.meta);
                        found.push_back(std::move(f));
                    }
                } else {
                    ForgetEvCheck();  // Everything stopped answering: the next search checks again
                }
                if (g_ev.Reset) g_ev.Reset();  // also clears the request flags
            }
        }
        items.reserve(found.size());
        FastParser parser;
        for (auto& f : found) {
            // With Everything's metadata the PIDL is built without reading the disk. Without it
            // (old SDK or Everything), the shell reads it as before.
            PIDLIST_ABSOLUTE abs = parser.Parse(f.path, f.meta);
            if (!abs) abs = ILCreateFromPathW(f.path.c_str());
            if (!abs) continue;  // deleted between the query and now
            PITEMID_CHILD it = MakeFileItem(abs, f.meta, f.path.c_str());
            ILFree(abs);
            if (!it) continue;
            items.push_back(it);
            if (PITEMID_CHILD copy = (PITEMID_CHILD)ILClone(it)) {
                if (!results.emplace(Lower(f.path), copy).second) CoTaskMemFree(copy);  // repeated path
            }
        }
        {
            std::lock_guard<std::mutex> lk(m_resMutex);
            m_results.swap(results);
        }
        FreeResults(results);  // the previous list
        *ppenum = new EvEnum(std::move(items));
        return S_OK;
    }

    STDMETHODIMP BindToObject(PCUIDLIST_RELATIVE pidl, IBindCtx* pbc, REFIID riid, void** ppv) override {
        *ppv = nullptr;
        if (const EvId* q = AsEv(pidl, SIG_QUERY)) {
            if (m_isQuery) return E_INVALIDARG;
            EvFolder* f = new EvFolder;
            PIDLIST_RELATIVE first = ILCloneFirst(pidl);
            f->m_pidl = first ? ILCombine(m_pidl, first) : nullptr;
            if (first) ILFree(first);
            f->m_isQuery = true;
            f->m_query = QueryText(q);
            HRESULT hr = f->QueryInterface(riid, ppv);
            f->Release();
            return hr;
        }
        // A real item inside the results: delegate to the real folder.
        Real r;
        HRESULT hr = BindRealCached(pidl, r);
        if (FAILED(hr)) return hr;
        return r.parent->BindToObject(r.child, pbc, riid, ppv);
    }

    STDMETHODIMP BindToStorage(PCUIDLIST_RELATIVE, IBindCtx*, REFIID, void** ppv) override {
        *ppv = nullptr;
        return E_NOTIMPL;
    }

    STDMETHODIMP CompareIDs(LPARAM lParam, PCUIDLIST_RELATIVE a, PCUIDLIST_RELATIVE b) override {
        UINT col = (UINT)(lParam & SHCIDS_COLUMNMASK);
        const EvId* fa = AsFile(a);
        const EvId* fb = AsFile(b);
        if (!fa || !fb) {
            const EvId* qa = AsEv(a, SIG_QUERY);
            const EvId* qb = AsEv(b, SIG_QUERY);
            if (qa && qb) return Cmp(StrCmpIW(QueryText(qa).c_str(), QueryText(qb).c_str()));
            return E_INVALIDARG;
        }
        int r = 0;
        const wchar_t* pathA = ItemPath(fa);
        const wchar_t* pathB = ItemPath(fb);
        if (pathA && pathB && (col == 0 || col == 1)) {
            const wchar_t* na = PathFindFileNameW(pathA);
            const wchar_t* nb = PathFindFileNameW(pathB);
            if (col == 0) {
                r = StrCmpLogicalW(na, nb);  // same "natural" order as Explorer
            } else {
                r = CmpLogicalPrefix(pathA, (size_t)(na - pathA), pathB, (size_t)(nb - pathB));
            }
        } else if (col < ARRAYSIZE(kCols)) {
            // Size and Date modified come with the item: compared directly, without the cache
            // or the shell (VT_UI8 / VT_FILETIME, nothing is allocated).
            PROPVARIANT la, lb;
            PropVariantInit(&la);
            PropVariantInit(&lb);
            bool local = LocalProp(fa, *kCols[col].key, &la) == S_OK && LocalProp(fb, *kCols[col].key, &lb) == S_OK;
            if (local) r = PropVariantCompareEx(la, lb, PVCU_DEFAULT, PVCF_DEFAULT);
            PropVariantClear(&la);
            PropVariantClear(&lb);
            if (local) {
                // done
            } else if (pathA && pathB) {
                std::lock_guard<std::recursive_mutex> lk(m_sortMutex);
                ULONGLONG now = GetTickCount64();
                if (now - m_sortTick > 1500 || m_sortCache.size() > 20000) m_sortCache.clear();
                m_sortTick = now;
                const PROPVARIANT* pa = SortProp(a, pathA, col);
                const PROPVARIANT* pb = SortProp(b, pathB, col);
                if (pa && pb) r = PropVariantCompareEx(*pa, *pb, PVCU_DEFAULT, PVCF_DEFAULT);
            } else {  // items from older versions, without a stored path
                PROPVARIANT pa, pb;
                PropVariantInit(&pa);
                PropVariantInit(&pb);
                if (SUCCEEDED(GetProp(a, *kCols[col].key, &pa)) && SUCCEEDED(GetProp(b, *kCols[col].key, &pb)))
                    r = PropVariantCompareEx(pa, pb, PVCU_DEFAULT, PVCF_DEFAULT);
                PropVariantClear(&pa);
                PropVariantClear(&pb);
            }
        }
        if (r == 0) {  // desempate estable
            size_t n = (fa->cb < fb->cb ? fa->cb : fb->cb) - sizeof(EvId);
            r = memcmp((const BYTE*)fa + sizeof(EvId), (const BYTE*)fb + sizeof(EvId), n);
            if (r == 0) r = (int)fa->cb - (int)fb->cb;
        }
        return Cmp(r);
    }

    STDMETHODIMP CreateViewObject(HWND, REFIID riid, void** ppv) override;

    STDMETHODIMP GetAttributesOf(UINT cidl, PCUITEMID_CHILD_ARRAY apidl, SFGAOF* pa) override {
        const SFGAOF kFolderish = SFGAO_FOLDER | SFGAO_BROWSABLE;
        if (cidl == 0) {
            *pa &= kFolderish;
            return S_OK;
        }
        SFGAOF want = *pa, out = want;
        for (UINT i = 0; i < cidl; i++) {
            if (AsEv(apidl[i], SIG_QUERY)) {
                out &= (want & kFolderish);
                continue;
            }
            Real r;
            HRESULT hr = BindRealCached(apidl[i], r);
            if (FAILED(hr)) return hr;
            SFGAOF a = want;
            hr = r.parent->GetAttributesOf(1, &r.child, &a);
            if (FAILED(hr)) return hr;
            // The results are NOT navigable subfolders of this folder:
            // opening a result folder goes through the real context menu.
            a &= ~(SFGAO_FOLDER | SFGAO_BROWSABLE | SFGAO_HASSUBFOLDER | SFGAO_CANRENAME);
            out &= a;
        }
        *pa = out;
        return S_OK;
    }

    STDMETHODIMP GetUIObjectOf(HWND hwnd, UINT cidl, PCUITEMID_CHILD_ARRAY apidl, REFIID riid, UINT*, void** ppv) override {
        *ppv = nullptr;
        if (cidl == 0 || !AsFile(apidl[0])) return E_NOINTERFACE;

        if (riid == __uuidof(IDataObject) || cidl > 1) {
            std::vector<PCIDLIST_ABSOLUTE> abs;
            for (UINT i = 0; i < cidl; i++) {
                const EvId* id = AsFile(apidl[i]);
                if (!id) return E_INVALIDARG;
                abs.push_back(RealPidl(id));
            }
            IShellItemArray* sia = nullptr;
            HRESULT hr = SHCreateShellItemArrayFromIDLists(cidl, abs.data(), &sia);
            if (FAILED(hr)) return hr;
            hr = sia->BindToHandler(nullptr, riid == __uuidof(IDataObject) ? BHID_DataObject : BHID_SFUIObject, riid, ppv);
            sia->Release();
            return hr;
        }

        Real r;
        HRESULT hr = BindRealCached(apidl[0], r);
        if (FAILED(hr)) return hr;
        PCUITEMID_CHILD c = r.child;
        return r.parent->GetUIObjectOf(hwnd, 1, &c, riid, nullptr, ppv);
    }

    STDMETHODIMP GetDisplayNameOf(PCUITEMID_CHILD pidl, SHGDNF flags, STRRET* psr) override {
        if (const EvId* q = AsEv(pidl, SIG_QUERY)) {
            std::wstring t = QueryText(q);
            if (!(flags & SHGDN_FORPARSING)) {
                std::wstring scope, text;
                SplitQuery(t, scope, text);
                t = SearchTitle(text, scope);
            }
            return StringToStrRet(t.c_str(), psr);
        }
        Real r;
        HRESULT hr = BindRealCached(pidl, r);
        if (FAILED(hr)) return hr;
        STRRET sr;
        hr = r.parent->GetDisplayNameOf(r.child, flags, &sr);
        if (FAILED(hr)) return hr;
        PWSTR s = nullptr;
        hr = StrRetToStrW(&sr, r.child, &s);  // STRRET_OFFSET would point into the real PIDL, not ours
        if (FAILED(hr)) return hr;
        psr->uType = STRRET_WSTR;
        psr->pOleStr = s;
        return S_OK;
    }

    STDMETHODIMP SetNameOf(HWND, PCUITEMID_CHILD, LPCWSTR, SHGDNF, PITEMID_CHILD*) override { return E_NOTIMPL; }

    // IShellFolder2
    STDMETHODIMP GetDefaultSearchGUID(GUID*) override { return E_NOTIMPL; }
    STDMETHODIMP EnumSearches(IEnumExtraSearch**) override { return E_NOTIMPL; }
    STDMETHODIMP GetDefaultColumn(DWORD, ULONG* pSort, ULONG* pDisplay) override {
        *pSort = 0;
        *pDisplay = 0;
        return S_OK;
    }
    STDMETHODIMP GetDefaultColumnState(UINT i, SHCOLSTATEF* pcs) override {
        if (i >= ARRAYSIZE(kCols)) return E_INVALIDARG;
        *pcs = kCols[i].state;
        return S_OK;
    }
    STDMETHODIMP GetDetailsEx(PCUITEMID_CHILD pidl, const SHCOLUMNID* pscid, VARIANT* pv) override {
        PROPVARIANT p;
        PropVariantInit(&p);
        HRESULT hr = GetProp(pidl, *pscid, &p);
        if (SUCCEEDED(hr)) {
            // mingw does not declare PropVariantToVariant; it is resolved at runtime from propsys.dll
            using Fn = HRESULT(WINAPI*)(const PROPVARIANT*, VARIANT*);
            static Fn fn = (Fn)GetProcAddress(GetModuleHandleW(L"propsys.dll"), "PropVariantToVariant");
            hr = fn ? fn(&p, pv) : E_NOTIMPL;
        }
        PropVariantClear(&p);
        return hr;
    }
    STDMETHODIMP GetDetailsOf(PCUITEMID_CHILD pidl, UINT i, SHELLDETAILS* psd) override {
        if (i >= ARRAYSIZE(kCols)) return E_FAIL;
        psd->fmt = (i == 3) ? LVCFMT_RIGHT : LVCFMT_LEFT;
        psd->cxChar = kCols[i].cx;
        if (!pidl) {
            // Same headers Explorer shows, in the Windows language.
            IPropertyDescription* desc = nullptr;
            PWSTR label = nullptr;
            if (SUCCEEDED(PSGetPropertyDescription(*kCols[i].key, IID_PPV_ARGS(&desc)))) {
                if (FAILED(desc->GetDisplayName(&label))) label = nullptr;
                desc->Release();
            }
            if (label) {
                psd->str.uType = STRRET_WSTR;
                psd->str.pOleStr = label;
                return S_OK;
            }
            return StringToStrRet(kCols[i].name, &psd->str);
        }
        if (!AsFile(pidl)) return StringToStrRet(L"", &psd->str);
        PROPVARIANT pv;
        PropVariantInit(&pv);
        PWSTR s = nullptr;
        HRESULT hr = GetProp(pidl, *kCols[i].key, &pv);
        if (SUCCEEDED(hr)) hr = PSFormatForDisplayAlloc(*kCols[i].key, pv, PDFF_DEFAULT, &s);
        PropVariantClear(&pv);
        if (FAILED(hr)) return StringToStrRet(L"", &psd->str);
        psd->str.uType = STRRET_WSTR;
        psd->str.pOleStr = s;
        return S_OK;
    }
    STDMETHODIMP MapColumnToSCID(UINT i, SHCOLUMNID* pscid) override {
        if (i >= ARRAYSIZE(kCols)) return E_FAIL;
        *pscid = *kCols[i].key;
        return S_OK;
    }
};

// ---------------------------------------------------------------------------
// Automatic refresh of the results view
//   The view callback creates a hidden child window inside the view
//   (it dies with the view) that listens for shell change notifications. A deleted result
//   is taken out of the view; if one is renamed, the query is repeated after a short delay.
// ---------------------------------------------------------------------------

class EvViewCB : public IShellFolderViewCB {
    LONG m_ref = 1;

public:
    EvFolder* folder;             // referencia propia
    IShellView* view = nullptr;   // weak: the view owns this callback

    explicit EvViewCB(EvFolder* f) : folder(f) {
        folder->AddRef();
        LiveInc(LK_VIEWCB);
    }
    virtual ~EvViewCB() {
        folder->Release();
        LiveDec(LK_VIEWCB);
    }

    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == IID_IShellFolderViewCB) {
            *ppv = static_cast<IShellFolderViewCB*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&m_ref); }
    STDMETHODIMP_(ULONG) Release() override {
        ULONG r = InterlockedDecrement(&m_ref);
        if (!r) delete this;
        return r;
    }
    STDMETHODIMP MessageSFVCB(UINT msg, WPARAM w, LPARAM l) noexcept override;
};

static const UINT kMsgShellChange = WM_APP + 1;
static const UINT_PTR kRefreshTimer = 1;
static const wchar_t kNotifyClass[] = L"EverythingExplorerSearchNotify";
static std::once_flag g_notifyClassOnce;
static bool g_notifyClassRegistered = false;

struct NotifyData {
    EvViewCB* cb;
    ULONG reg;
};

static void RegisterChangeNotify(HWND h, NotifyData* d) {
    std::wstring scope, text;
    SplitQuery(d->cb->folder->Query(), scope, text);
    PIDLIST_ABSOLUTE p = nullptr;
    if (!scope.empty()) SHParseDisplayName(StripSlash(scope).c_str(), nullptr, &p, 0, nullptr);
    bool scoped = p != nullptr;
    if (!p) {  // no scope: the whole namespace (empty PIDL = Desktop)
        p = (PIDLIST_ABSOLUTE)CoTaskMemAlloc(sizeof(USHORT));
        if (!p) return;
        *(USHORT*)p = 0;
    }
    SHChangeNotifyEntry e = {p, TRUE};
    // The interrupt level (changes made outside the shell) only with a scope
    // that is not a drive root, to avoid recursively watching whole drives.
    int src = SHCNRF_ShellLevel | SHCNRF_NewDelivery | (scoped && !PathIsRootW(StripSlash(scope).c_str()) ? SHCNRF_InterruptLevel : 0);
    d->reg = SHChangeNotifyRegister(h, src, SHCNE_DELETE | SHCNE_RMDIR | SHCNE_RENAMEITEM | SHCNE_RENAMEFOLDER, kMsgShellChange, 1, &e);
    ILFree(p);
}

// The notify window lives exactly as long as a results view of the mod: the native search code
// (further down) counts them per Explorer window to know when the user leaves the results.
static void NativeViewCreated();
static void NativeViewDestroyed();

// Takes the results that a delete affects out of the view with IShellFolderView::RemoveObject.
// False when the view does not offer it (the caller refreshes as before). If the view could not
// remove an item, the whole view is refreshed after the usual delay.
// mingw declares IShellFolderView without registering its IID for __uuidof (IID_PPV_ARGS fails
// to link), so it is written here.
// {37A378C0-F82D-11CE-AE65-08002B2E1262}
static const IID kIID_IShellFolderView = {0x37a378c0, 0xf82d, 0x11ce, {0xae, 0x65, 0x08, 0x00, 0x2b, 0x2e, 0x12, 0x62}};

static bool RemoveDeletedResults(HWND h, NotifyData* d, const std::wstring& lower, bool folder) {
    IShellView* view = d->cb->view;
    if (!view) return false;
    IShellFolderView* sfv = nullptr;
    if (FAILED(view->QueryInterface(kIID_IShellFolderView, (void**)&sfv)) || !sfv) return false;
    bool failed = false;
    for (PITEMID_CHILD item : d->cb->folder->TakeAffected(lower, folder)) {
        UINT index = 0;
        if (FAILED(sfv->RemoveObject(item, &index))) failed = true;
        CoTaskMemFree(item);
    }
    sfv->Release();
    if (failed) SetTimer(h, kRefreshTimer, 500, nullptr);
    return true;
}

static LRESULT CALLBACK NotifyWndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    NotifyData* d = (NotifyData*)GetWindowLongPtrW(h, GWLP_USERDATA);
    switch (m) {
        case WM_NCCREATE: {
            auto* cs = (CREATESTRUCTW*)l;
            d = new NotifyData{(EvViewCB*)cs->lpCreateParams, 0};
            d->cb->AddRef();
            LiveInc(LK_NOTIFYWND);
            SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)d);
            NativeViewCreated();
            break;
        }
        case WM_CREATE:
            RegisterChangeNotify(h, d);
            return 0;
        case kMsgShellChange: {
            PIDLIST_ABSOLUTE* pidls = nullptr;
            LONG ev = 0;
            HANDLE lock = SHChangeNotification_Lock((HANDLE)w, (DWORD)l, &pidls, &ev);
            if (!lock) return 0;
            std::wstring path;
            if (pidls && pidls[0]) {
                PWSTR s = nullptr;
                if (SUCCEEDED(SHGetNameFromIDList(pidls[0], SIGDN_FILESYSPATH, &s))) {
                    path = Lower(s);
                    CoTaskMemFree(s);
                }
            }
            SHChangeNotification_Unlock(lock);
            if (path.empty()) return 0;
            bool folder = (ev & (SHCNE_RMDIR | SHCNE_RENAMEFOLDER)) != 0;
            // A deleted result (or the results inside a deleted folder) leaves the view by
            // itself: no new query, and the selection and scroll position stay.
            if ((ev & (SHCNE_DELETE | SHCNE_RMDIR)) && RemoveDeletedResults(h, d, path, folder)) return 0;
            // A rename needs a new query: the new name may or may not match the search.
            // Delay: Everything takes a few milliseconds to reflect the change and renaming
            // several items generates one notification per item.
            if (d->cb->folder->Affects(path, folder)) SetTimer(h, kRefreshTimer, 500, nullptr);
            return 0;
        }
        case WM_TIMER:
            if (w == kRefreshTimer) {
                KillTimer(h, kRefreshTimer);
                if (d && d->cb->view) d->cb->view->Refresh();
                return 0;
            }
            break;
        case WM_DESTROY:
            if (d && d->reg) SHChangeNotifyDeregister(d->reg);
            break;
        case WM_NCDESTROY:
            if (d) {
                d->cb->Release();
                delete d;
                SetWindowLongPtrW(h, GWLP_USERDATA, 0);
                LiveDec(LK_NOTIFYWND);
                NativeViewDestroyed();
            }
            break;
    }
    return DefWindowProcW(h, m, w, l);
}

STDMETHODIMP EvViewCB::MessageSFVCB(UINT msg, WPARAM w, LPARAM) noexcept {
    if (msg != SFVM_WINDOWCREATED) return E_NOTIMPL;
    std::call_once(g_notifyClassOnce, [] {
        WNDCLASSEXW wc = {};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = NotifyWndProc;
        wc.hInstance = g_self;
        wc.lpszClassName = kNotifyClass;
        g_notifyClassRegistered = RegisterClassExW(&wc) != 0;
    });
    if (g_notifyClassRegistered)
        CreateWindowExW(0, kNotifyClass, L"", WS_CHILD, 0, 0, 0, 0, (HWND)w, nullptr, g_self, this);
    return S_OK;
}

STDMETHODIMP EvFolder::CreateViewObject(HWND, REFIID riid, void** ppv) {
    *ppv = nullptr;
    if (riid != __uuidof(IShellView)) return E_NOINTERFACE;
    EvViewCB* cb = m_isQuery ? new EvViewCB(this) : nullptr;
    SFV_CREATE sfv = {sizeof(sfv), static_cast<IShellFolder*>(this), nullptr, cb};
    IShellView* sv = nullptr;
    HRESULT hr = SHCreateShellFolderView(&sfv, &sv);
    if (cb) {
        if (SUCCEEDED(hr)) cb->view = sv;
        cb->Release();
    }
    *ppv = sv;
    return hr;
}

// ---------------------------------------------------------------------------
// Class factory. COM never loads this DLL: the CoGetClassObject /
// CoCreateInstance hooks return the factory directly when CLSID_EvFolder is requested.
// ---------------------------------------------------------------------------

class EvFactory : public IClassFactory {
public:
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == __uuidof(IClassFactory)) {
            *ppv = static_cast<IClassFactory*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    // Static object: the count only tells whether the shell still uses it.
    STDMETHODIMP_(ULONG) AddRef() override {
        LiveInc(LK_FACTORY);
        return 2;
    }
    STDMETHODIMP_(ULONG) Release() override {
        LiveDec(LK_FACTORY);
        return 1;
    }
    STDMETHODIMP CreateInstance(IUnknown* outer, REFIID riid, void** ppv) override {
        *ppv = nullptr;
        if (outer) return CLASS_E_NOAGGREGATION;
        EvFolder* f = new EvFolder;
        HRESULT hr = f->QueryInterface(riid, ppv);
        f->Release();
        return hr;
    }
    STDMETHODIMP LockServer(BOOL) override { return S_OK; }
};
static EvFactory g_factory;

using CoGetClassObject_t = HRESULT(WINAPI*)(REFCLSID, DWORD, LPVOID, REFIID, LPVOID*);
using CoCreateInstance_t = HRESULT(WINAPI*)(REFCLSID, LPUNKNOWN, DWORD, REFIID, LPVOID*);
using CoCreateInstanceEx_t = HRESULT(WINAPI*)(REFCLSID, IUnknown*, DWORD, COSERVERINFO*, DWORD, MULTI_QI*);
// Each module (combase and ole32) keeps its own original pointer.
static CoGetClassObject_t CoGetClassObject_Combase, CoGetClassObject_Ole32;
static CoCreateInstance_t CoCreateInstance_Combase, CoCreateInstance_Ole32;
static CoCreateInstanceEx_t CoCreateInstanceEx_Combase, CoCreateInstanceEx_Ole32;

static HRESULT ServeClassObject(REFCLSID clsid, DWORD ctx, LPVOID info, REFIID iid, LPVOID* ppv, CoGetClassObject_t original) {
    if (clsid != CLSID_EvFolder) return original(clsid, ctx, info, iid, ppv);
    return g_factory.QueryInterface(iid, ppv);
}
static HRESULT WINAPI CoGetClassObject_HookCombase(REFCLSID c, DWORD x, LPVOID i, REFIID r, LPVOID* p) {
    return ServeClassObject(c, x, i, r, p, CoGetClassObject_Combase);
}
static HRESULT WINAPI CoGetClassObject_HookOle32(REFCLSID c, DWORD x, LPVOID i, REFIID r, LPVOID* p) {
    return ServeClassObject(c, x, i, r, p, CoGetClassObject_Ole32);
}

static HRESULT ServeInstance(REFCLSID clsid, LPUNKNOWN outer, DWORD ctx, REFIID iid, LPVOID* ppv, CoCreateInstance_t original) {
    if (clsid != CLSID_EvFolder) return original(clsid, outer, ctx, iid, ppv);
    return g_factory.CreateInstance(outer, iid, ppv);
}
static HRESULT WINAPI CoCreateInstance_HookCombase(REFCLSID c, LPUNKNOWN o, DWORD x, REFIID r, LPVOID* p) {
    return ServeInstance(c, o, x, r, p, CoCreateInstance_Combase);
}
static HRESULT WINAPI CoCreateInstance_HookOle32(REFCLSID c, LPUNKNOWN o, DWORD x, REFIID r, LPVOID* p) {
    return ServeInstance(c, o, x, r, p, CoCreateInstance_Ole32);
}

static HRESULT ServeInstanceEx(REFCLSID clsid, IUnknown* outer, DWORD ctx, COSERVERINFO* info, DWORD count, MULTI_QI* results,
                               CoCreateInstanceEx_t original) {
    if (clsid != CLSID_EvFolder) return original(clsid, outer, ctx, info, count, results);
    if (!count || !results) return E_INVALIDARG;
    IUnknown* unk = nullptr;
    HRESULT hr = g_factory.CreateInstance(outer, IID_IUnknown, (void**)&unk);
    if (FAILED(hr)) return hr;
    DWORD ok = 0;
    for (DWORD i = 0; i < count; i++) {
        results[i].pItf = nullptr;
        results[i].hr = unk->QueryInterface(*results[i].pIID, (void**)&results[i].pItf);
        if (SUCCEEDED(results[i].hr)) ok++;
    }
    unk->Release();
    return ok == count ? S_OK : ok ? CO_S_NOTALLINTERFACES : E_NOINTERFACE;
}
static HRESULT WINAPI CoCreateInstanceEx_HookCombase(REFCLSID c, IUnknown* o, DWORD x, COSERVERINFO* i, DWORD n, MULTI_QI* r) {
    return ServeInstanceEx(c, o, x, i, n, r, CoCreateInstanceEx_Combase);
}
static HRESULT WINAPI CoCreateInstanceEx_HookOle32(REFCLSID c, IUnknown* o, DWORD x, COSERVERINFO* i, DWORD n, MULTI_QI* r) {
    return ServeInstanceEx(c, o, x, i, n, r, CoCreateInstanceEx_Ole32);
}

template <typename T>
static void HookExport(HMODULE module, const char* name, T hook, T* original, void* skip = nullptr) {
    void* target = module ? (void*)GetProcAddress(module, name) : nullptr;
    // ole32 forwards these functions to combase: if it is the same address, it is already hooked.
    if (target && target != skip) WindhawkUtils::SetFunctionHook((T)target, hook, original);
}

static void HookCom() {
    HMODULE combase = GetModuleHandleW(L"combase.dll");
    HMODULE ole32 = GetModuleHandleW(L"ole32.dll");
    void* gco = combase ? (void*)GetProcAddress(combase, "CoGetClassObject") : nullptr;
    void* cci = combase ? (void*)GetProcAddress(combase, "CoCreateInstance") : nullptr;
    void* ccx = combase ? (void*)GetProcAddress(combase, "CoCreateInstanceEx") : nullptr;
    HookExport(combase, "CoGetClassObject", CoGetClassObject_HookCombase, &CoGetClassObject_Combase);
    HookExport(combase, "CoCreateInstance", CoCreateInstance_HookCombase, &CoCreateInstance_Combase);
    HookExport(combase, "CoCreateInstanceEx", CoCreateInstanceEx_HookCombase, &CoCreateInstanceEx_Combase);
    HookExport(ole32, "CoGetClassObject", CoGetClassObject_HookOle32, &CoGetClassObject_Ole32, gco);
    HookExport(ole32, "CoCreateInstance", CoCreateInstance_HookOle32, &CoCreateInstance_Ole32, cci);
    HookExport(ole32, "CoCreateInstanceEx", CoCreateInstanceEx_HookOle32, &CoCreateInstanceEx_Ole32, ccx);
}

// ---------------------------------------------------------------------------
// Registro virtual
//   The shell needs to see the folder registered (CLSID, ShellFolder, entry in
//   Desktop\NameSpace hidden from the desktop). None of that is written to the
//   user's registry: it lives in a private hive (RegLoadAppKey, a file in
//   the mod's data folder that no other process sees) and the kernelbase
//   read hooks make Explorer find it where it looks.
//   The same mechanism returns WholeFileSystem = 1 in memory only.
// ---------------------------------------------------------------------------

static HKEY g_hive = nullptr;
static std::wstring g_hivePath;

static const wchar_t kNsPath[] = L"hkcu\\software\\microsoft\\windows\\currentversion\\explorer\\desktop\\namespace";
static const wchar_t kHidePath[] = L"hkcu\\software\\microsoft\\windows\\currentversion\\explorer\\hidedesktopicons\\newstartpanel";
static const wchar_t kHidePathClassic[] =
    L"hkcu\\software\\microsoft\\windows\\currentversion\\explorer\\hidedesktopicons\\classicstartmenu";
static const wchar_t kPrefsPath[] = L"hkcu\\software\\microsoft\\windows\\currentversion\\explorer\\search\\preferences";
static const wchar_t kClsidLower[] = L"{7e3c2a10-4b5d-4f0e-9a57-3d6e8b2c1f44}";

using NtQueryKey_t = LONG(NTAPI*)(HANDLE, int, PVOID, ULONG, PULONG);
static NtQueryKey_t g_NtQueryKey = nullptr;

// Handles of the NameSpace / HideDesktopIcons keys opened by Explorer,
// to add the mod's entry when they are enumerated.
static SRWLOCK g_handlesLock = SRWLOCK_INIT;
static std::set<HKEY> g_nsHandles, g_hideHandles;
static std::atomic<LONG> g_trackedCount{0};

static bool ContainsI(const wchar_t* s, const wchar_t* needle) {
    size_t n = wcslen(needle);
    for (; *s; s++) {
        size_t i = 0;
        while (i < n && s[i] && towlower(s[i]) == needle[i]) i++;
        if (i == n) return true;
    }
    return false;
}

static bool MightBeOursSlow(const wchar_t* sub) {
    return ContainsI(sub, L"{7e3c2a10-") || ContainsI(sub, L"namespace") || ContainsI(sub, L"newstartpanel") ||
           ContainsI(sub, L"classicstartmenu") || ContainsI(sub, L"preferences");
}

// Cheap filter before computing the full path of the key. It runs on every registry open of
// Explorer: the subkey is lowered once into a stack buffer and then searched with wcsstr,
// instead of lowering it again for each of the five words. The words are ASCII, so lowering
// A-Z is enough (the same as towlower in the C locale). Longer subkeys take the slow path.
static bool MightBeOurs(const wchar_t* sub) {
    wchar_t buf[512];
    size_t n = 0;
    for (; sub[n]; n++) {
        if (n == ARRAYSIZE(buf) - 1) return MightBeOursSlow(sub);
        wchar_t c = sub[n];
        buf[n] = (c >= L'A' && c <= L'Z') ? (wchar_t)(c + (L'a' - L'A')) : c;
    }
    buf[n] = 0;
    return wcsstr(buf, L"{7e3c2a10-") || wcsstr(buf, L"namespace") || wcsstr(buf, L"newstartpanel") ||
           wcsstr(buf, L"classicstartmenu") || wcsstr(buf, L"preferences");
}

static bool IsOurClsid(const wchar_t* name) { return name && !_wcsicmp(name, kClsidStr); }
static bool IsHidePath(const std::wstring& path) { return path == kHidePath || path == kHidePathClassic; }
static bool StartsWith(const std::wstring& s, const std::wstring& p) { return !s.compare(0, p.size(), p); }

// "classes\..." for any classes root, "hkcu\..." for the current user.
static std::wstring NormalizeKeyPath(std::wstring k) {
    auto cut = [&](const std::wstring& prefix, const std::wstring& to) {
        if (StartsWith(k, prefix) && (k.size() == prefix.size() || k[prefix.size()] == L'\\')) {
            k = to + k.substr(prefix.size());
            return true;
        }
        return false;
    };
    if (cut(L"\\registry\\machine\\software\\classes", L"classes")) return k;
    if (cut(L"\\registry\\machine", L"hklm")) return k;
    if (StartsWith(k, L"\\registry\\user\\")) {
        size_t sidEnd = k.find(L'\\', 15);
        std::wstring sid = k.substr(15, sidEnd == std::wstring::npos ? std::wstring::npos : sidEnd - 15);
        std::wstring rest = sidEnd == std::wstring::npos ? L"" : k.substr(sidEnd);
        if (sid.size() > 8 && !sid.compare(sid.size() - 8, 8, L"_classes")) return L"classes" + rest;
        k = L"hkcu" + rest;
    }
    if (cut(L"hkcu\\software\\classes", L"classes")) return k;
    if (cut(L"hklm\\software\\classes", L"classes")) return k;
    return StartsWith(k, L"classes") || StartsWith(k, L"hkcu") || StartsWith(k, L"hklm") ? k : std::wstring();
}

static std::wstring KeyPath(HKEY h) {
    if (h == HKEY_CLASSES_ROOT) return L"classes";
    if (h == HKEY_CURRENT_USER) return L"hkcu";
    if (h == HKEY_LOCAL_MACHINE) return L"hklm";
    if (!g_NtQueryKey || ((ULONG_PTR)h & 0x80000000) == 0x80000000) return {};
    alignas(8) BYTE buf[4096];
    ULONG len = 0;
    if (g_NtQueryKey(h, 3 /* KeyNameInformation */, buf, sizeof(buf), &len) < 0) return {};
    ULONG nameLen = *(ULONG*)buf;
    if (nameLen > sizeof(buf) - sizeof(ULONG)) return {};
    return NormalizeKeyPath(Lower(std::wstring((wchar_t*)(buf + sizeof(ULONG)), nameLen / 2)));
}

static std::wstring JoinKeyPath(const std::wstring& base, const wchar_t* sub) {
    if (base.empty()) return {};
    std::wstring s = sub ? Lower(sub) : L"";
    while (!s.empty() && s[0] == L'\\') s.erase(0, 1);
    while (!s.empty() && s.back() == L'\\') s.pop_back();
    return NormalizeKeyPath(s.empty() ? base : base + L"\\" + s);
}

// Path inside the private hive that replaces "full", if it is one of the mod's.
static bool MapToHive(const std::wstring& full, std::wstring& out) {
    std::wstring clsid = std::wstring(L"classes\\clsid\\") + kClsidLower;
    if (StartsWith(full, clsid) && (full.size() == clsid.size() || full[clsid.size()] == L'\\')) {
        out = L"Classes\\CLSID\\" + std::wstring(kClsidStr) + full.substr(clsid.size());
        return true;
    }
    std::wstring ns = std::wstring(kNsPath) + L"\\" + kClsidLower;
    if (StartsWith(full, ns) && (full.size() == ns.size() || full[ns.size()] == L'\\')) {
        out = L"NameSpaceNode" + full.substr(ns.size());
        return true;
    }
    return false;
}

static void TrackHandle(HKEY h, bool ns) {
    AcquireSRWLockExclusive(&g_handlesLock);
    (ns ? g_nsHandles : g_hideHandles).insert(h);
    g_trackedCount = (LONG)(g_nsHandles.size() + g_hideHandles.size());
    ReleaseSRWLockExclusive(&g_handlesLock);
}

static bool IsTrackedKey(HKEY h, bool ns) {
    if (!g_trackedCount) return false;
    AcquireSRWLockShared(&g_handlesLock);
    bool found = (ns ? g_nsHandles : g_hideHandles).count(h) > 0;
    ReleaseSRWLockShared(&g_handlesLock);
    if (!found) return false;
    std::wstring path = KeyPath(h);
    return ns ? path == kNsPath : IsHidePath(path);
}

static LSTATUS ServeDword(LPDWORD type, LPBYTE data, LPDWORD cb) {
    if (type) *type = REG_DWORD;
    if (!cb) return data ? ERROR_INVALID_PARAMETER : ERROR_SUCCESS;
    if (data) {
        if (*cb < sizeof(DWORD)) {
            *cb = sizeof(DWORD);
            return ERROR_MORE_DATA;
        }
        *(DWORD*)data = 1;
    }
    *cb = sizeof(DWORD);
    return ERROR_SUCCESS;
}

// Value the mod answers without touching the registry: the hidden desktop CLSID
// and WholeFileSystem = 1 if the setting is on.
static bool ServesValue(const std::wstring& path, const wchar_t* value) {
    if (!value) return false;
    if (IsOurClsid(value)) return IsHidePath(path);
    return g_disableIndexWarning && !_wcsicmp(value, L"WholeFileSystem") && path == kPrefsPath;
}

using RegOpenKeyExW_t = decltype(&RegOpenKeyExW);
using RegCreateKeyExW_t = decltype(&RegCreateKeyExW);
using RegCloseKey_t = decltype(&RegCloseKey);
using RegEnumKeyExW_t = decltype(&RegEnumKeyExW);
using RegQueryInfoKeyW_t = decltype(&RegQueryInfoKeyW);
using RegQueryValueExW_t = decltype(&RegQueryValueExW);
using RegGetValueW_t = decltype(&RegGetValueW);
using RegEnumValueW_t = decltype(&RegEnumValueW);
static RegOpenKeyExW_t RegOpenKeyExW_Original;
static RegCreateKeyExW_t RegCreateKeyExW_Original;
static RegCloseKey_t RegCloseKey_Original;
static RegEnumKeyExW_t RegEnumKeyExW_Original;
static RegQueryInfoKeyW_t RegQueryInfoKeyW_Original;
static RegQueryValueExW_t RegQueryValueExW_Original;
static RegGetValueW_t RegGetValueW_Original;
static RegEnumValueW_t RegEnumValueW_Original;

// Replacement key in the hive for NameSpace / HideDesktopIcons / Preferences when
// the real one does not exist and it is opened read-only.
static LSTATUS OpenStandIn(const std::wstring& full, REGSAM sam, PHKEY result) {
    const REGSAM kWrite = KEY_SET_VALUE | KEY_CREATE_SUB_KEY | KEY_CREATE_LINK | WRITE_DAC | WRITE_OWNER | DELETE |
                          GENERIC_WRITE | GENERIC_ALL | MAXIMUM_ALLOWED;
    if (sam & kWrite) return ERROR_FILE_NOT_FOUND;
    const wchar_t* standIn = full == kNsPath          ? L"NameSpace"
                             : IsHidePath(full)       ? L"HideDesktopIcons"
                             : full == kPrefsPath && g_disableIndexWarning ? L"SearchPreferences"
                                                                            : nullptr;
    if (!standIn) return ERROR_FILE_NOT_FOUND;
    return RegOpenKeyExW_Original(g_hive, standIn, 0, KEY_READ, result);
}

static LSTATUS WINAPI RegOpenKeyExW_Hook(HKEY hKey, LPCWSTR sub, DWORD options, REGSAM sam, PHKEY result) {
    HKEY hive = g_hive;
    if (!hive || !sub || !*sub || !result || !MightBeOurs(sub)) return RegOpenKeyExW_Original(hKey, sub, options, sam, result);
    std::wstring full = JoinKeyPath(KeyPath(hKey), sub);
    std::wstring hivePath;
    if (!full.empty() && MapToHive(full, hivePath))
        return RegOpenKeyExW_Original(hive, hivePath.c_str(), 0, sam & ~(KEY_WOW64_32KEY | KEY_WOW64_64KEY), result);
    LSTATUS status = RegOpenKeyExW_Original(hKey, sub, options, sam, result);
    if (status == ERROR_FILE_NOT_FOUND) status = OpenStandIn(full, sam, result);
    bool ns = full == kNsPath;
    if (status == ERROR_SUCCESS && (ns || IsHidePath(full))) TrackHandle(*result, ns);
    return status;
}

static LSTATUS WINAPI RegCreateKeyExW_Hook(HKEY hKey, LPCWSTR sub, DWORD reserved, LPWSTR cls, DWORD options, REGSAM sam,
                                           const LPSECURITY_ATTRIBUTES security, PHKEY result, LPDWORD disposition) {
    HKEY hive = g_hive;
    if (!hive || !sub || !*sub || !result || !MightBeOurs(sub))
        return RegCreateKeyExW_Original(hKey, sub, reserved, cls, options, sam, security, result, disposition);
    std::wstring full = JoinKeyPath(KeyPath(hKey), sub);
    std::wstring hivePath;
    if (!full.empty() && MapToHive(full, hivePath))
        return RegCreateKeyExW_Original(hive, hivePath.c_str(), 0, nullptr, 0, sam & ~(KEY_WOW64_32KEY | KEY_WOW64_64KEY), nullptr,
                                        result, disposition);
    LSTATUS status = RegCreateKeyExW_Original(hKey, sub, reserved, cls, options, sam, security, result, disposition);
    bool ns = full == kNsPath;
    if (status == ERROR_SUCCESS && (ns || IsHidePath(full))) TrackHandle(*result, ns);
    return status;
}

// Every RegCloseKey of the process passes here. While any handle is tracked, the shared lock is
// enough to see that this one is not (almost always), and the exclusive one is only taken to
// remove a tracked handle. If it was removed by another thread in between, erase finds nothing.
static bool IsAnyTrackedHandle(HKEY h) {
    AcquireSRWLockShared(&g_handlesLock);
    bool found = g_nsHandles.count(h) || g_hideHandles.count(h);
    ReleaseSRWLockShared(&g_handlesLock);
    return found;
}

static LSTATUS WINAPI RegCloseKey_Hook(HKEY hKey) {
    if (g_trackedCount && IsAnyTrackedHandle(hKey)) {
        AcquireSRWLockExclusive(&g_handlesLock);
        g_nsHandles.erase(hKey);
        g_hideHandles.erase(hKey);
        g_trackedCount = (LONG)(g_nsHandles.size() + g_hideHandles.size());
        ReleaseSRWLockExclusive(&g_handlesLock);
    }
    return RegCloseKey_Original(hKey);
}

// Adds the mod's CLSID after the real NameSpace entries.
static LSTATUS WINAPI RegEnumKeyExW_Hook(HKEY hKey, DWORD index, LPWSTR name, LPDWORD nameLen, LPDWORD reserved, LPWSTR cls,
                                         LPDWORD clsLen, PFILETIME lastWrite) {
    LSTATUS status = RegEnumKeyExW_Original(hKey, index, name, nameLen, reserved, cls, clsLen, lastWrite);
    if (status != ERROR_NO_MORE_ITEMS || !g_hive || !IsTrackedKey(hKey, true)) return status;
    DWORD real = 0;
    if (RegQueryInfoKeyW_Original(hKey, nullptr, nullptr, nullptr, &real, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
                                  nullptr) != ERROR_SUCCESS ||
        index != real)
        return status;
    DWORD len = (DWORD)wcslen(kClsidStr);
    if (!nameLen) return ERROR_INVALID_PARAMETER;
    if (!name || *nameLen <= len) {
        *nameLen = len + 1;
        return ERROR_MORE_DATA;
    }
    wcscpy_s(name, *nameLen, kClsidStr);
    *nameLen = len;
    if (cls && clsLen && *clsLen) cls[0] = 0;
    if (clsLen) *clsLen = 0;
    if (lastWrite) GetSystemTimeAsFileTime(lastWrite);
    return ERROR_SUCCESS;
}

static LSTATUS WINAPI RegQueryInfoKeyW_Hook(HKEY hKey, LPWSTR cls, LPDWORD clsLen, LPDWORD reserved, LPDWORD subKeys,
                                            LPDWORD maxSubKeyLen, LPDWORD maxClassLen, LPDWORD values, LPDWORD maxValueNameLen,
                                            LPDWORD maxValueLen, LPDWORD securityLen, PFILETIME lastWrite) {
    LSTATUS status = RegQueryInfoKeyW_Original(hKey, cls, clsLen, reserved, subKeys, maxSubKeyLen, maxClassLen, values,
                                               maxValueNameLen, maxValueLen, securityLen, lastWrite);
    if (status != ERROR_SUCCESS || !g_hive || !g_trackedCount) return status;
    DWORD len = (DWORD)wcslen(kClsidStr);
    if (subKeys && IsTrackedKey(hKey, true)) {
        *subKeys += 1;
        if (maxSubKeyLen && *maxSubKeyLen < len) *maxSubKeyLen = len;
    } else if (values && IsTrackedKey(hKey, false)) {
        *values += 1;
        if (maxValueNameLen && *maxValueNameLen < len) *maxValueNameLen = len;
        if (maxValueLen && *maxValueLen < sizeof(DWORD)) *maxValueLen = sizeof(DWORD);
    }
    return status;
}

static LSTATUS WINAPI RegQueryValueExW_Hook(HKEY hKey, LPCWSTR value, LPDWORD reserved, LPDWORD type, LPBYTE data, LPDWORD cb) {
    if (g_hive && value && (IsOurClsid(value) || !_wcsicmp(value, L"WholeFileSystem")) && ServesValue(KeyPath(hKey), value))
        return ServeDword(type, data, cb);
    return RegQueryValueExW_Original(hKey, value, reserved, type, data, cb);
}

// Adds the value "{CLSID}" = 1 after the real HideDesktopIcons values.
static LSTATUS WINAPI RegEnumValueW_Hook(HKEY hKey, DWORD index, LPWSTR name, LPDWORD nameLen, LPDWORD reserved, LPDWORD type,
                                         LPBYTE data, LPDWORD cb) {
    LSTATUS status = RegEnumValueW_Original(hKey, index, name, nameLen, reserved, type, data, cb);
    if (status != ERROR_NO_MORE_ITEMS || !g_hive || !IsTrackedKey(hKey, false)) return status;
    DWORD real = 0;
    if (RegQueryInfoKeyW_Original(hKey, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, &real, nullptr, nullptr, nullptr,
                                  nullptr) != ERROR_SUCCESS ||
        index != real)
        return status;
    DWORD len = (DWORD)wcslen(kClsidStr);
    if (!nameLen) return ERROR_INVALID_PARAMETER;
    if (!name || *nameLen <= len) {
        *nameLen = len + 1;
        return ERROR_MORE_DATA;
    }
    wcscpy_s(name, *nameLen, kClsidStr);
    *nameLen = len;
    return ServeDword(type, data, cb);
}

static LSTATUS WINAPI RegGetValueW_Hook(HKEY hKey, LPCWSTR sub, LPCWSTR value, DWORD flags, LPDWORD type, PVOID data,
                                        LPDWORD cb) {
    HKEY hive = g_hive;
    bool valueOfInterest = value && (IsOurClsid(value) || !_wcsicmp(value, L"WholeFileSystem"));
    if (hive && ((sub && *sub && MightBeOurs(sub)) || valueOfInterest)) {
        std::wstring full = JoinKeyPath(KeyPath(hKey), sub);
        std::wstring hivePath;
        if (sub && *sub && !full.empty() && MapToHive(full, hivePath)) {
            HKEY key;
            LSTATUS status = RegOpenKeyExW_Original(hive, hivePath.c_str(), 0, KEY_QUERY_VALUE, &key);
            if (status != ERROR_SUCCESS) return status;
            status = RegGetValueW_Original(key, nullptr, value, flags, type, data, cb);
            RegCloseKey_Original(key);
            return status;
        }
        if (valueOfInterest && ServesValue(full, value)) {
            if (!(flags & RRF_RT_REG_DWORD)) return ERROR_UNSUPPORTED_TYPE;
            return ServeDword(type, (LPBYTE)data, cb);
        }
    }
    return RegGetValueW_Original(hKey, sub, value, flags, type, data, cb);
}

static void HiveDword(const wchar_t* key, const wchar_t* name, DWORD v) {
    RegSetKeyValueW(g_hive, key, name, REG_DWORD, &v, sizeof(v));
}
static void HiveString(const wchar_t* key, const wchar_t* name, const wchar_t* v, DWORD type = REG_SZ) {
    RegSetKeyValueW(g_hive, key, name, type, v, (DWORD)((wcslen(v) + 1) * sizeof(WCHAR)));
}

// Creates the mod's private hive with what Explorer has to find.
static bool OpenHive() {
    WCHAR storage[MAX_PATH] = {};
    WCHAR user[256] = {};
    DWORD userLen = ARRAYSIZE(user);
    if (!Wh_GetModStoragePath(storage, ARRAYSIZE(storage)) || !GetUserNameW(user, &userLen)) return false;
    SHCreateDirectoryExW(nullptr, storage, nullptr);
    // One file per process: with "launch folder windows in a separate process" there is more than
    // one explorer.exe per user and an application hive cannot be shared.
    std::wstring prefix = std::wstring(storage) + L"\\" + user + L"-";
    WIN32_FIND_DATAW fd;
    HANDLE find = FindFirstFileW((prefix + L"*").c_str(), &fd);
    if (find != INVALID_HANDLE_VALUE) {  // leftovers from previous processes (those in use are not deleted)
        do DeleteFileW((std::wstring(storage) + L"\\" + fd.cFileName).c_str());
        while (FindNextFileW(find, &fd));
        FindClose(find);
    }
    g_hivePath = prefix + std::to_wstring(GetCurrentProcessId()) + L".hiv";
    HKEY hive = nullptr;
    if (RegLoadAppKeyW(g_hivePath.c_str(), &hive, KEY_ALL_ACCESS, 0, 0) != ERROR_SUCCESS) return false;
    g_hive = hive;

    std::wstring base = std::wstring(L"Classes\\CLSID\\") + kClsidStr;
    HiveString(base.c_str(), nullptr, L"Everything");
    HiveDword(base.c_str(), L"System.IsPinnedToNameSpaceTree", 0);
    // The shell requires an InprocServer32 before asking COM for the class, and there the
    // CoGetClassObject / CoCreateInstance hooks deliver the factory. It cannot
    // be shell32.dll (shell32 recognizes its own DLL and skips COM) nor this mod:
    // shdocvw.dll is used because, if anything reached COM without going through the hooks, it would only
    // answer that it does not know the class. COM never loads this DLL.
    HiveString((base + L"\\InprocServer32").c_str(), nullptr, L"%SystemRoot%\\system32\\shdocvw.dll", REG_EXPAND_SZ);
    HiveString((base + L"\\InprocServer32").c_str(), L"ThreadingModel", L"Both");
    HiveDword((base + L"\\ShellFolder").c_str(), L"Attributes", SFGAO_FOLDER | SFGAO_BROWSABLE);
    HiveString(L"NameSpaceNode", nullptr, L"Everything");
    HiveDword(L"SearchPreferences", L"WholeFileSystem", 1);
    // Replacement keys for NameSpace / HideDesktopIcons (OpenStandIn). Their kernel
    // path is not recognized as that of the real keys, so the enumeration
    // hooks add nothing to them: the data goes directly into the hive.
    HiveString((std::wstring(L"NameSpace\\") + kClsidStr).c_str(), nullptr, L"Everything");
    HiveDword(L"HideDesktopIcons", kClsidStr, 1);
    return true;
}

static void CloseHive() {
    HKEY hive = g_hive;
    g_hive = nullptr;
    if (!hive) return;
    RegCloseKey(hive);
    // If Explorer still has any key of the hive open, the file is still
    // in use: it is deleted on the next start.
    DeleteFileW(g_hivePath.c_str());
}

template <typename T>
static bool HookKernelBase(const char* name, T hook, T* original) {
    HMODULE module = GetModuleHandleW(L"kernelbase.dll");
    void* target = module ? (void*)GetProcAddress(module, name) : nullptr;
    return target && WindhawkUtils::SetFunctionHook((T)target, hook, original);
}

static bool HookRegistry() {
    g_NtQueryKey = (NtQueryKey_t)(void*)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryKey");
    return g_NtQueryKey && HookKernelBase("RegOpenKeyExW", RegOpenKeyExW_Hook, &RegOpenKeyExW_Original) &&
           HookKernelBase("RegCreateKeyExW", RegCreateKeyExW_Hook, &RegCreateKeyExW_Original) &&
           HookKernelBase("RegCloseKey", RegCloseKey_Hook, &RegCloseKey_Original) &&
           HookKernelBase("RegEnumKeyExW", RegEnumKeyExW_Hook, &RegEnumKeyExW_Original) &&
           HookKernelBase("RegQueryInfoKeyW", RegQueryInfoKeyW_Hook, &RegQueryInfoKeyW_Original) &&
           HookKernelBase("RegQueryValueExW", RegQueryValueExW_Hook, &RegQueryValueExW_Original) &&
           HookKernelBase("RegGetValueW", RegGetValueW_Hook, &RegGetValueW_Original) &&
           HookKernelBase("RegEnumValueW", RegEnumValueW_Hook, &RegEnumValueW_Original);
}

// ---------------------------------------------------------------------------
// Navigation
// ---------------------------------------------------------------------------

static std::wstring g_lastScope;
static std::mutex g_scopeMutex;  // each Explorer window runs on its own thread

static IShellBrowser* FindShellBrowser(HWND frame, HWND tab);

// Browser of a tab of a window that runs on the current thread. FindShellBrowser asks every
// Explorer window through ShellWindows (cross-thread COM calls that wait for the other
// windows), so the result is cached per tab; see AcquireBrowser.
static IShellBrowser* AcquireBrowser(HWND frame, HWND tab);

static IShellBrowser* FindShellBrowser(HWND frame, HWND tab) {
    IShellWindows* psw = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&psw)))) return nullptr;
    IShellBrowser* best = nullptr;
    IShellBrowser* fallback = nullptr;
    long n = 0;
    psw->get_Count(&n);
    for (long i = 0; i < n && !best; i++) {
        VARIANT v;
        VariantInit(&v);
        v.vt = VT_I4;
        v.lVal = i;
        IDispatch* disp = nullptr;
        if (FAILED(psw->Item(v, &disp)) || !disp) continue;
        IServiceProvider* sp = nullptr;
        if (SUCCEEDED(disp->QueryInterface(IID_PPV_ARGS(&sp)))) {
            IShellBrowser* sb = nullptr;
            if (SUCCEEDED(sp->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&sb)))) {
                HWND h = nullptr;
                sb->GetWindow(&h);
                if (tab && h == tab) {
                    best = sb;
                } else if (h == frame || h == tab) {
                    if (!fallback) {
                        fallback = sb;
                        sb = nullptr;
                    }
                }
                if (sb && sb != best) sb->Release();
            }
            sp->Release();
        }
        disp->Release();
    }
    psw->Release();
    if (best) {
        if (fallback) fallback->Release();
        return best;
    }
    return fallback;
}

static bool LooksLikeFsPath(const std::wstring& s) {
    return (s.size() >= 3 && iswalpha(s[0]) && s[1] == L':' && s[2] == L'\\') || (s.size() > 2 && s[0] == L'\\' && s[1] == L'\\');
}

// PIDL of the folder the tab shows (free it with ILFree).
static PIDLIST_ABSOLUTE CurrentFolder(IShellBrowser* sb) {
    PIDLIST_ABSOLUTE cur = nullptr;
    IShellView* sv = nullptr;
    if (SUCCEEDED(sb->QueryActiveShellView(&sv))) {
        IFolderView* fv = nullptr;
        if (SUCCEEDED(sv->QueryInterface(IID_PPV_ARGS(&fv)))) {
            IPersistFolder2* pf = nullptr;
            if (SUCCEEDED(fv->GetFolder(IID_PPV_ARGS(&pf)))) {
                if (FAILED(pf->GetCurFolder(&cur))) cur = nullptr;
                pf->Release();
            }
            fv->Release();
        }
        sv->Release();
    }
    return cur;
}

static bool IsInsideRoot(PCIDLIST_ABSOLUTE root, PCIDLIST_ABSOLUTE cur) {
    return root && cur && (ILIsEqual(root, cur) || ILIsParent(root, cur, FALSE));
}

// Current folder as the search scope (empty = all of Everything).
static std::wstring GetScope(IShellBrowser* sb, PCIDLIST_ABSOLUTE root) {
    std::wstring scope;
    bool inOurFolder = false;
    PIDLIST_ABSOLUTE cur = CurrentFolder(sb);
    if (cur) {
        inOurFolder = IsInsideRoot(root, cur);
        PWSTR s = nullptr;
        if (SUCCEEDED(SHGetNameFromIDList(cur, SIGDN_FILESYSPATH, &s))) {
            scope = s;
            CoTaskMemFree(s);
        } else if (SUCCEEDED(SHGetNameFromIDList(cur, SIGDN_URL, &s))) {
            std::wstring url = s;
            CoTaskMemFree(s);
            size_t p = url.find(L"crumb=location:");
            if (p != std::wstring::npos) {
                p += 15;
                size_t e = url.find(L'&', p);
                std::wstring enc = url.substr(p, e == std::wstring::npos ? e : e - p);
                std::vector<WCHAR> b(enc.begin(), enc.end());
                b.push_back(0);
                UrlUnescapeW(b.data(), nullptr, nullptr, URL_UNESCAPE_INPLACE);
                scope = b.data();
            }
        }
        ILFree(cur);
    }
    std::lock_guard<std::mutex> lk(g_scopeMutex);
    if (LooksLikeFsPath(scope)) {
        g_lastScope = scope;
        return scope;
    }
    return inOurFolder ? g_lastScope : L"";
}

#pragma pack(push, 1)
struct RegItemPidl {
    USHORT cb;
    BYTE type;
    BYTE order;
    GUID clsid;
    USHORT term;
};
#pragma pack(pop)

// Control Panel is also an Explorer CabinetWClass window and its search box
// searches settings: nothing is replaced there.
static bool IsControlPanelTab(HWND frame, HWND tab);

// PIDL of a "regitem" (folder identified by a CLSID) child of the Desktop, built by hand.
static PIDLIST_ABSOLUTE MakeRootPidl() {
    RegItemPidl* r = (RegItemPidl*)CoTaskMemAlloc(sizeof(RegItemPidl));
    if (!r) return nullptr;
    r->cb = sizeof(RegItemPidl) - sizeof(USHORT);
    r->type = 0x1F;
    r->order = 0x50;
    r->clsid = CLSID_EvFolder;
    r->term = 0;
    return (PIDLIST_ABSOLUTE)r;
}

// The root never changes: it is parsed once and kept until the mod is unloaded (the parse goes
// through the desktop folder and the registry hooks, and it was done on every timer and
// navigation). Built on first use, on an Explorer thread, as before. While the parse fails it
// is tried again on every call, and the hand-built PIDL (also kept) is used meanwhile.
static std::atomic<PIDLIST_ABSOLUTE> g_rootPidl{nullptr};
static std::atomic<PIDLIST_ABSOLUTE> g_rootPidlMade{nullptr};

static PCIDLIST_ABSOLUTE KeepPidl(std::atomic<PIDLIST_ABSOLUTE>& slot, PIDLIST_ABSOLUTE fresh) {
    PIDLIST_ABSOLUTE expected = nullptr;
    if (slot.compare_exchange_strong(expected, fresh)) return fresh;
    ILFree(fresh);  // another thread kept its own first
    return expected;
}

static PCIDLIST_ABSOLUTE RootPidl() {
    if (PCIDLIST_ABSOLUTE p = g_rootPidl.load()) return p;
    PIDLIST_ABSOLUTE parsed = nullptr;
    std::wstring rootName = std::wstring(L"::") + kClsidStr;
    if (SUCCEEDED(SHParseDisplayName(rootName.c_str(), nullptr, &parsed, 0, nullptr)) && parsed)
        return KeepPidl(g_rootPidl, parsed);
    if (PCIDLIST_ABSOLUTE p = g_rootPidlMade.load()) return p;
    PIDLIST_ABSOLUTE made = MakeRootPidl();
    return made ? KeepPidl(g_rootPidlMade, made) : nullptr;
}

static void FreeRootPidl() {
    if (PIDLIST_ABSOLUTE p = g_rootPidl.exchange(nullptr)) ILFree(p);
    if (PIDLIST_ABSOLUTE p = g_rootPidlMade.exchange(nullptr)) ILFree(p);
}

// The real folder behind a location of the mod (results or the empty root): the scope of the
// search, or This PC when it has none. Free it with ILFree.
static PIDLIST_ABSOLUTE ResultsOriginFolder(PCIDLIST_ABSOLUTE loc) {
    PIDLIST_ABSOLUTE target = nullptr;
    if (const EvId* q = AsEv(ILFindLastID(loc), SIG_QUERY)) {
        std::wstring scope, text;
        SplitQuery(QueryText(q), scope, text);
        if (!scope.empty() && FAILED(SHParseDisplayName(StripSlash(scope).c_str(), nullptr, &target, 0, nullptr)))
            target = nullptr;
    }
    if (!target && FAILED(SHGetKnownFolderIDList(FOLDERID_ComputerFolder, 0, nullptr, &target))) target = nullptr;
    return target;
}

// Explorer picks the bar of the window from the location it navigates to, and the mod's
// virtual folder makes it fall back to the old Windows 7 command bar for the whole window.
// For a location of the mod this returns the folder the search started from, so Explorer
// decides as it does there. nullptr: not a location of the mod (use the item as it is).
static IShellItem* BarStandIn(IShellItem* item) {
    if (!item) return nullptr;
    PCIDLIST_ABSOLUTE root = RootPidl();
    if (!root) return nullptr;
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(SHGetIDListFromObject(item, &pidl)) || !pidl) return nullptr;
    IShellItem* standIn = nullptr;
    if (IsInsideRoot(root, pidl)) {
        if (PIDLIST_ABSOLUTE target = ResultsOriginFolder(pidl)) {
            if (FAILED(SHCreateItemFromIDList(target, IID_PPV_ARGS(&standIn)))) standIn = nullptr;
            ILFree(target);
        }
    }
    ILFree(pidl);
    return standIn;
}

static std::wstring UrlEncode(const std::wstring& s) {
    int n = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0, nullptr, nullptr);
    std::string u(n > 0 ? n : 0, '\0');
    if (n > 0) WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), &u[0], n, nullptr, nullptr);
    static const wchar_t hex[] = L"0123456789ABCDEF";
    std::wstring r;
    for (unsigned char c : u) {
        bool plain = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' ||
                     c == '~';
        if (plain) {
            r += (wchar_t)c;
        } else {
            r += L'%';
            r += hex[c >> 4];
            r += hex[c & 15];
        }
    }
    return r;
}

// Everything does not answer: same search with Windows Search.
static bool NavigateWindowsSearch(IShellBrowser* sb, const std::wstring& scope, const std::wstring& q) {
    std::wstring url = L"search-ms:displayname=" + UrlEncode(SearchTitle(q, scope)) + L"&query=" + UrlEncode(q);
    if (!scope.empty()) url += L"&crumb=location:" + UrlEncode(StripSlash(scope));
    PIDLIST_ABSOLUTE p = nullptr;
    HRESULT hr = SHParseDisplayName(url.c_str(), nullptr, &p, 0, nullptr);
    if (FAILED(hr) || !p) return false;
    hr = sb->BrowseObject(p, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
    ILFree(p);
    return SUCCEEDED(hr);
}

// Windows search keywords that have a direct Everything equivalent. Anything else is left as
// typed, so Everything syntax keeps working. AND / OR / NOT are only recognized in upper
// case, as Windows does.
static std::wstring ToEverythingQuery(const std::wstring& q) {
    struct Rename {
        const wchar_t* from;
        const wchar_t* to;
    };
    static const Rename keys[] = {{L"datemodified:", L"dm:"}, {L"modified:", L"dm:"},   {L"date:", L"dm:"},
                                  {L"datecreated:", L"dc:"},  {L"created:", L"dc:"},     {L"dateaccessed:", L"da:"},
                                  {L"accessed:", L"da:"}};
    static const Rename kinds[] = {{L"document", L"doc:"},  {L"documents", L"doc:"},  {L"folder", L"folder:"},
                                   {L"folders", L"folder:"}, {L"music", L"audio:"},    {L"audio", L"audio:"},
                                   {L"picture", L"pic:"},    {L"pictures", L"pic:"},   {L"video", L"video:"},
                                   {L"videos", L"video:"},   {L"movie", L"video:"},    {L"program", L"exe:"},
                                   {L"programs", L"exe:"}};
    auto lower = [](std::wstring s) {
        for (auto& c : s) c = (wchar_t)towlower(c);
        return s;
    };

    std::vector<std::wstring> tokens;  // split on spaces outside quotes
    std::wstring cur;
    bool inQuote = false;
    for (wchar_t c : q) {
        if (c == L'"') inQuote = !inQuote;
        if (!inQuote && iswspace(c)) {
            if (!cur.empty()) tokens.push_back(cur);
            cur.clear();
        } else {
            cur += c;
        }
    }
    if (!cur.empty()) tokens.push_back(cur);

    std::wstring out;
    bool negate = false;
    for (const std::wstring& tok : tokens) {
        std::wstring t = tok;
        if (tok == L"AND") continue;  // a space already means AND in Everything
        if (tok == L"NOT") {
            negate = true;
            continue;
        }
        if (tok == L"OR") {
            t = L"|";
        } else {
            size_t colon = tok.find(L':'), quote = tok.find(L'"');
            if (colon != std::wstring::npos && (quote == std::wstring::npos || colon < quote)) {
                std::wstring key = lower(tok.substr(0, colon + 1));
                std::wstring val = tok.substr(colon + 1);
                if (key == L"kind:") {
                    for (const Rename& r : kinds)
                        if (lower(val) == r.from) t = r.to;
                } else {
                    for (const Rename& r : keys)
                        if (key == r.from) t = std::wstring(r.to) + val;
                }
            }
        }
        if (negate) t = L"!" + t;
        negate = false;
        if (!out.empty()) out += L' ';
        out += t;
    }
    return out;
}

// fallback: if Everything does not answer, search with Windows Search instead of returning false.
// sbspExtra: additional flags for BrowseObject (e.g. SBSP_WRITENOHISTORY).
static bool NavigateSearch(HWND frame, HWND tab, const std::wstring& q, bool fallback, UINT sbspExtra) {
    if (q.empty()) return false;
    bool ev = EvAvailable();
    if (!ev && !fallback) return false;
    IShellBrowser* sb = AcquireBrowser(frame, tab);
    if (!sb) return false;
    PCIDLIST_ABSOLUTE root = RootPidl();
    if (!root) {
        sb->Release();
        return false;
    }

    std::wstring scope = GetScope(sb, root);
    bool ok = false;
    if (!ev) {
        ok = NavigateWindowsSearch(sb, scope, q);
    } else {
        std::wstring text = g_translateSyntax ? ToEverythingQuery(q) : q;
        std::wstring full = text;
        if (!scope.empty()) {
            if (scope.back() != L'\\') scope += L'\\';
            full = L"\"" + scope + L"\" " + text;
        }
        PITEMID_CHILD item = MakeQueryItem(full);
        if (item) {
            PIDLIST_ABSOLUTE abs = ILCombine(root, item);
            if (abs) {
                ok = SUCCEEDED(sb->BrowseObject(abs, SBSP_SAMEBROWSER | SBSP_ABSOLUTE | sbspExtra));
                ILFree(abs);
            }
            CoTaskMemFree(item);
        }
    }
    if (!ok && ev && fallback) {
        Wh_Log(L"the Everything results could not be shown, using Windows Search");
        ok = NavigateWindowsSearch(sb, scope, q);
    }
    sb->Release();
    return ok;
}

// Before unloading the mod: tabs that show results use code
// from this DLL, so they are sent back to the origin folder (or to This PC).
static void EvacuateThreadBrowsers() {
    PCIDLIST_ABSOLUTE root = RootPidl();
    if (!root) return;
    IShellWindows* psw = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&psw)))) return;
    long n = 0;
    psw->get_Count(&n);
    for (long i = 0; i < n; i++) {
        VARIANT v;
        VariantInit(&v);
        v.vt = VT_I4;
        v.lVal = i;
        IDispatch* disp = nullptr;
        if (FAILED(psw->Item(v, &disp)) || !disp) continue;
        IServiceProvider* sp = nullptr;
        IShellBrowser* sb = nullptr;
        if (SUCCEEDED(disp->QueryInterface(IID_PPV_ARGS(&sp)))) {
            sp->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&sb));
            sp->Release();
        }
        disp->Release();
        if (!sb) continue;
        HWND h = nullptr;
        sb->GetWindow(&h);
        PIDLIST_ABSOLUTE cur = (h && GetWindowThreadProcessId(h, nullptr) == GetCurrentThreadId()) ? CurrentFolder(sb) : nullptr;
        if (IsInsideRoot(root, cur)) {
            if (PIDLIST_ABSOLUTE target = ResultsOriginFolder(cur)) {
                sb->BrowseObject(target, SBSP_SAMEBROWSER | SBSP_ABSOLUTE | SBSP_WRITENOHISTORY);
                ILFree(target);
            }
        }
        if (cur) ILFree(cur);
        sb->Release();
    }
    psw->Release();
}


// ---------------------------------------------------------------------------
// Tabs and evacuation
// ---------------------------------------------------------------------------

static UINT g_msgEvacuate = 0;
static UINT g_msgNativeNav = 0;
// Evacuation before unloading: one event per Explorer window thread.
static std::mutex g_evacMutex;
static std::vector<std::pair<DWORD, HANDLE>> g_evacEvents;

static BOOL CALLBACK FindTabProc(HWND h, LPARAM l) {
    WCHAR cls[64];
    if (GetClassNameW(h, cls, ARRAYSIZE(cls)) && !_wcsicmp(cls, L"ShellTabWindowClass") && IsWindowVisible(h)) {
        *(HWND*)l = h;
        return FALSE;
    }
    return TRUE;
}

// The visible tab of an Explorer window (each tab is a ShellTabWindowClass window).
// It is called many times per key press: the tabs are looked for among the direct children of
// the window first, which does not walk the whole DirectUI tree below them. If no visible tab
// is found there (another Windows build could nest them), the whole tree is searched as before.
static HWND FindActiveTab(HWND frame) {
    if (!frame) return nullptr;
    for (HWND h = nullptr; (h = FindWindowExW(frame, h, L"ShellTabWindowClass", nullptr));)
        if (IsWindowVisible(h)) return h;
    HWND r = nullptr;
    EnumChildWindows(frame, FindTabProc, (LPARAM)&r);
    return r;
}

static bool IsControlPanelTab(HWND frame, HWND tab) {
    IShellBrowser* sb = AcquireBrowser(frame, tab ? tab : FindActiveTab(frame));
    if (!sb) return false;
    bool cpl = false;
    if (PIDLIST_ABSOLUTE cur = CurrentFolder(sb)) {
        PWSTR s = nullptr;
        if (SUCCEEDED(SHGetNameFromIDList(cur, SIGDN_DESKTOPABSOLUTEPARSING, &s))) {
            // Category view and "All Control Panel items".
            cpl = StrStrIW(s, L"{26EE0668-A00A-44D7-9371-BEB064C98683}") || StrStrIW(s, L"{21EC2020-3AEA-1069-A2DD-08002B30309D}");
            CoTaskMemFree(s);
        }
        ILFree(cur);
    }
    sb->Release();
    return cpl;
}

static bool ThreadHasExited(DWORD tid) {
    HANDLE th = OpenThread(SYNCHRONIZE, FALSE, tid);
    if (!th) return true;  // it no longer exists (or cannot be opened): not alive
    bool exited = WaitForSingleObject(th, 0) == WAIT_OBJECT_0;
    CloseHandle(th);
    return exited;
}

// ---------------------------------------------------------------------------
// Native search box -> Everything
//
// While you type in Explorer's search box, CTabSearchTarget receives
// OnSearchTextNotify with the text (code 8 in build 26100.9974). The mod keeps that
// notification: the text is stored and, after a pause in typing, the tab navigates to the
// Everything results. Windows Search never starts. The navigation runs in a message of
// the window's own thread, not inside the search call.
// ---------------------------------------------------------------------------

static const int kNotifyTextChanged = 8;
static std::atomic<bool> g_active{false};

// ---- Per-window state ----------------------------------------------------------
// Every Explorer window runs on its own thread, and all the hooks, messages and timers
// of the mod for that window run on that thread: its state is only touched from there.

enum TimerKind { TK_LIVE, TK_FOCUS, TK_END, TK_BACK, TK_TAB, TK_COUNT };

// Messages posted to the window thread (see GetMsgProc).
enum NativeNavKind { NAV_ENTER = 0, NAV_LIVE = 1, NAV_LEFT = 2, NAV_TABSWITCH = 3 };

struct ClearRoute {
    int which = -1;  // 0 NavBarViewAdapter::SetSearchText, 1 controller SetSearchText, 2 controller SetText
    void* self = nullptr;
    int flags = 0;
    HWND tab = nullptr;  // the active tab when Explorer used it: the pointer is only used while it still is
};

struct WindowState {
    WindowState() = default;
    WindowState(const WindowState&) = delete;
    WindowState& operator=(const WindowState&) = delete;
    ~WindowState() { ForgetOrigin(); }

    // The folder the current series of searches started from (owned: freed with ILFree).
    PIDLIST_ABSOLUTE origin = nullptr;
    void ForgetOrigin() {
        if (origin) ILFree(origin);
        origin = nullptr;
    }

    std::wstring pending;       // text waiting for the pause in typing
    ULONGLONG lastNavTick = 0;  // last navigation made by the mod (0 = none or already left)
    bool inSeries = false;      // the tab shows mod results that the user has not left
    ULONGLONG emptiedTick = 0;  // when the user emptied the search box (0 = it has text)
    bool sawResults = false;    // the tab was seen showing the results of the last navigation
    UINT_PTR timers[TK_COUNT] = {};
    HWND seriesTab = nullptr;  // the tab where the current series of searches runs
    int views = 0;             // results views of the mod alive in this window (see NativeViewCreated)
    bool navPending = false;   // a navigation of the mod was started and its view is not created yet
    bool boxCleared = false;   // the box was emptied because the window switched to another tab
    int tabChecks = 0;         // checks left for a possible tab switch (see NAV_TABSWITCH)

    // Pointers that Explorer passed to its own functions. No reference is held on them, so they
    // are saved together with the tab that was active and used only while that tab exists and
    // is still the active one.
    void* adapter = nullptr;  // NavBarViewAdapter (the XAML bar)
    HWND adapterTab = nullptr;    // the tab that was active when it was seen (used to notice tab switches)
    HWND adapterFrame = nullptr;  // the window it belongs to: the bar is the window's, each tab only gives it its search target
    ULONGLONG adapterTick = 0;
    int focusChecks = 0;          // checks left for the focus of the search box after a search
    ClearRoute clearRoute;  // how Explorer last emptied the search box

    IShellBrowser* browser = nullptr;  // cached browser of browserTab (valid while that window exists)
    HWND browserTab = nullptr;
};

static std::mutex g_stateMutex;
static std::map<DWORD, WindowState> g_states;  // a std::map: its entries do not move

// WinState() is called many times per key press and from frequent Explorer calls
// (IsSearchBoxFocused). Each thread keeps a pointer to its own entry, so the global lock and
// the map lookup only happen the first time. Every erase of the map bumps g_statesGen (with
// the lock held), and a pointer saved under another generation is looked up again.
// The thread_local is a plain struct with no destructor, which is safe in a DLL that is unloaded.
static std::atomic<unsigned> g_statesGen{0};
struct StateCache {
    WindowState* state;
    unsigned gen;
};
static thread_local StateCache t_stateCache = {nullptr, 0};

static WindowState& WinState() {
    StateCache c = t_stateCache;
    if (c.state && c.gen == g_statesGen.load(std::memory_order_acquire)) return *c.state;
    std::lock_guard<std::mutex> lk(g_stateMutex);
    WindowState& st = g_states[GetCurrentThreadId()];
    t_stateCache = {&st, g_statesGen.load(std::memory_order_relaxed)};
    return st;
}

// With g_stateMutex held, after erasing entries: the saved pointers of every thread are stale.
static void StatesErasedLocked() { g_statesGen.fetch_add(1, std::memory_order_release); }

// A new window can reuse the thread id of a closed one: its old pointers are not valid.
static void DropState(DWORD tid) {
    std::lock_guard<std::mutex> lk(g_stateMutex);
    if (g_states.erase(tid)) StatesErasedLocked();
}

static void PruneDeadStates() {
    std::lock_guard<std::mutex> lk(g_stateMutex);
    bool erased = false;
    for (auto it = g_states.begin(); it != g_states.end();) {
        if (ThreadHasExited(it->first)) {
            it = g_states.erase(it);
            erased = true;
        } else {
            ++it;
        }
    }
    if (erased) StatesErasedLocked();
}

static bool NativeFrameOk(HWND fg) {
    WCHAR cls[64];
    return fg && GetWindowThreadProcessId(fg, nullptr) == GetCurrentThreadId() &&
           GetClassNameW(fg, cls, ARRAYSIZE(cls)) && !_wcsicmp(cls, L"CabinetWClass");
}

static BOOL CALLBACK ThreadFrameProc(HWND h, LPARAM lp) {
    WCHAR cls[64];
    if (GetClassNameW(h, cls, ARRAYSIZE(cls)) && !_wcsicmp(cls, L"CabinetWClass")) {
        *(HWND*)lp = h;
        return FALSE;
    }
    return TRUE;
}

// The Explorer window that runs on the current thread.
static HWND ThreadFrame() {
    HWND frame = nullptr;
    EnumThreadWindows(GetCurrentThreadId(), ThreadFrameProc, (LPARAM)&frame);
    return frame;
}

// The active tab of the Explorer window that runs on the current thread.
static HWND ThreadActiveTab() {
    HWND frame = ThreadFrame();
    return frame ? FindActiveTab(frame) : nullptr;
}

// Was the pointer saved while `tab` was the active tab, and is that still true?
// While the view is switching the active tab can not be found: that counts as "still the same".
static bool SavedPointerUsable(HWND tab) {
    if (!tab || !IsWindow(tab)) return false;
    HWND active = ThreadActiveTab();
    return !active || active == tab;
}

// The browser of a tab is looked up through ShellWindows once and then kept: it lives on this
// thread and as long as its tab window, so the raw pointer is checked with IsWindow and no
// reference is held (a reference could not be released from here if the window is gone).
static IShellBrowser* AcquireBrowser(HWND frame, HWND tab) {
    if (!tab || !frame || GetWindowThreadProcessId(frame, nullptr) != GetCurrentThreadId())
        return FindShellBrowser(frame, tab);
    WindowState& st = WinState();
    if (st.browser && st.browserTab == tab && IsWindow(tab)) {
        st.browser->AddRef();
        return st.browser;
    }
    IShellBrowser* sb = FindShellBrowser(frame, tab);
    st.browser = sb;
    st.browserTab = sb ? tab : nullptr;
    return sb;  // the caller releases its own reference
}

// Timers of the mod belong to the thread of the window that created them and must be
// removed there before the mod is unloaded: their callback lives in this DLL.
// kind < 0: all the timers of the current thread.
static void DisarmTimer(int kind) {
    WindowState& st = WinState();
    for (int k = 0; k < TK_COUNT; k++) {
        if ((kind < 0 || kind == k) && st.timers[k]) {
            KillTimer(nullptr, st.timers[k]);
            st.timers[k] = 0;
        }
    }
}

static void ArmTimer(int kind, UINT ms, TIMERPROC proc) {
    DisarmTimer(kind);
    WinState().timers[kind] = SetTimer(nullptr, 0, ms, proc);
}

static void NativeCancelPending() {
    WinState().pending.clear();
    DisarmTimer(TK_LIVE);
}

static void NativeCancelAll() {
    WindowState& st = WinState();
    st.pending.clear();
    st.inSeries = false;
    st.lastNavTick = 0;
    st.seriesTab = nullptr;
    st.views = 0;
    st.navPending = false;
    st.boxCleared = false;
    st.adapter = nullptr;
    st.adapterTab = nullptr;
    st.adapterFrame = nullptr;
    st.focusChecks = 0;
    st.clearRoute = ClearRoute();
    st.browser = nullptr;
    st.browserTab = nullptr;
    st.ForgetOrigin();
    DisarmTimer(-1);
}

// ---- Explorer's search box functions --------------------------------------------

typedef long(__cdecl* SetSearchText_t)(void*, const wchar_t*, int);
static SetSearchText_t NavBarSetSearchText_Original;
static SetSearchText_t ControllerSetSearchText_Original;
static SetSearchText_t ControllerSetText_Original;

typedef long(__cdecl* NavBarVoid_t)(void*);
typedef long(__cdecl* NavBarPInt_t)(void*, int*);
typedef long(__cdecl* NavBarState_t)(void*, unsigned long);
static NavBarVoid_t NavBarSetSearchFocus_Original;
static NavBarPInt_t NavBarIsSearchBoxFocused_Original;
static NavBarState_t NavBarSetNavigationState_Original;
typedef long(__cdecl* NavBarTarget_t)(void*, void*);
static NavBarTarget_t NavBarSetSearchTarget_Original;

// Does the active tab of this thread's window still show the mod's results? When it cannot
// be told, the answer is `unknown`.
// 1 = the active tab of this thread's window shows the mod's results, 0 = it shows something
// else, -1 = it cannot be told (the window is not the foreground one, or Explorer did not answer).
static int TabResultsState(HWND frame) {
    if (!NativeFrameOk(frame)) return -1;
    int state = -1;
    if (IShellBrowser* sb = AcquireBrowser(frame, FindActiveTab(frame))) {
        if (PCIDLIST_ABSOLUTE root = RootPidl()) {
            if (PIDLIST_ABSOLUTE cur = CurrentFolder(sb)) {
                state = IsInsideRoot(root, cur) ? 1 : 0;
                ILFree(cur);
            }
        }
        sb->Release();
    }
    return state;
}

static bool TabShowsResults(HWND frame, bool unknown) {
    int state = TabResultsState(frame);
    return state < 0 ? unknown : state == 1;
}

// The navigation of the mod can take a while to be confirmed: until then the current folder is
// still the previous one, which does not mean the user left. A navigation that is never
// confirmed is given up after kNavGiveUpMs.
static const ULONGLONG kNavCommitMs = 800;
static const ULONGLONG kNavGiveUpMs = 10000;
// Short pause after the user empties the box before going back, so that typing again right
// away cancels the return.
static const UINT kEmptyDecisionMs = 200;
// Explorer empties the search box when it finishes navigating to a folder that is not a
// search of its own. That order is discarded if it arrives shortly after a navigation of the mod.
static const ULONGLONG kClearWindowMs = 5000;

// Did the user leave the results the mod showed? Only after the tab was seen showing them.
// False only when the series is known to belong to a tab that is gone or that is not the
// active one. If the tab was not found when the series started, or cannot be found right now
// (the view is switching), it is assumed to be the active one.
static bool SeriesTabActive(const WindowState& st) {
    if (!st.seriesTab) return true;
    if (!IsWindow(st.seriesTab)) return false;
    HWND active = ThreadActiveTab();
    return !active || active == st.seriesTab;
}

static bool NavLeftResults(WindowState& st) {
    if (st.lastNavTick == 0) return false;
    if (st.seriesTab && !IsWindow(st.seriesTab)) return true;  // the tab with the results was closed
    HWND fg = GetForegroundWindow();
    if (st.seriesTab && NativeFrameOk(fg) && FindActiveTab(fg) != st.seriesTab) return false;  // another tab is active
    int state = TabResultsState(fg);
    if (state < 0) return false;
    if (state == 1) {
        st.sawResults = true;
        return false;
    }
    return st.sawResults || GetTickCount64() - st.lastNavTick >= kNavGiveUpMs;
}

// Is this an order to empty the box that arrives right after a navigation of the mod?
static bool IsClearAfterOurNavigation(const wchar_t* text) {
    if (!g_active || (text && *text)) return false;  // there is text: not a clear
    WindowState& st = WinState();
    if (st.lastNavTick == 0 || GetTickCount64() - st.lastNavTick >= kClearWindowMs) return false;
    if (!SeriesTabActive(st)) return false;  // the order is about another tab
    return !NavLeftResults(st);  // if the user already went elsewhere, Explorer empties the box
}

// ---- Keyboard focus of the search box ---------------------------------------------
// When it finishes navigating, Explorer gives the focus to the file list and what you keep
// typing no longer reaches the box. NavBarViewAdapter is the XAML bar of each window: its
// pointer is noted when Explorer calls it and then it is asked for the focus.

// Frequent calls (IsSearchBoxFocused) do not enumerate the windows every time.
// Asks the window thread to check whether the window switched to another tab while the box
// still shows the text of the results. It is posted: this runs inside Explorer's own calls.
static void PostTabSwitchCheck() {
    WindowState& st = WinState();
    if (g_active && g_msgNativeNav && st.inSeries && !st.boxCleared)
        PostThreadMessageW(GetCurrentThreadId(), g_msgNativeNav, NAV_TABSWITCH, 0);
}

static void RememberAdapter(void* self) {
    WindowState& st = WinState();
    ULONGLONG now = GetTickCount64();
    if (st.adapter == self && st.adapterTab && now - st.adapterTick < 250) return;
    st.adapter = self;
    st.adapterFrame = ThreadFrame();
    st.adapterTab = st.adapterFrame ? FindActiveTab(st.adapterFrame) : nullptr;
    st.adapterTick = now;
    if (st.adapterTab && st.seriesTab && st.adapterTab != st.seriesTab) PostTabSwitchCheck();
}

// The focus may leave all the text selected: End moves the cursor to the end so the next
// letter is appended. Skipped while a modifier key is held.
static VOID CALLBACK EndKeyTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    DisarmTimer(TK_END);
    if (!g_active || !NativeFrameOk(GetForegroundWindow())) return;
    if ((GetAsyncKeyState(VK_CONTROL) | GetAsyncKeyState(VK_SHIFT) | GetAsyncKeyState(VK_MENU)) & 0x8000) return;
    INPUT in[2] = {};
    for (int i = 0; i < 2; i++) {
        in[i].type = INPUT_KEYBOARD;
        in[i].ki.wVk = VK_END;
        in[i].ki.dwFlags = KEYEVENTF_EXTENDEDKEY | (i ? KEYEVENTF_KEYUP : 0);
    }
    SendInput(2, in, sizeof(INPUT));
}

// Gives the focus back to the search box if the results took it. The bar belongs to the window,
// so it is valid while that window exists, whichever tab is active.
static void TryRestoreFocus(WindowState& st) {
    if (!st.adapter || !NavBarSetSearchFocus_Original || !NavBarIsSearchBoxFocused_Original) return;
    if (!st.adapterFrame || !IsWindow(st.adapterFrame) || st.adapterFrame != ThreadFrame()) return;
    int focused = 0;
    if (FAILED(NavBarIsSearchBoxFocused_Original(st.adapter, &focused)) || focused) return;
    Wh_Log(L"search focus: the box lost the focus after the results, restoring it");
    NavBarSetSearchFocus_Original(st.adapter);
    ArmTimer(TK_END, 60, EndKeyTimerProc);
}

// The view can take the focus a little after the navigation: a few checks, one after the other.
static VOID CALLBACK FocusFixTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    DisarmTimer(TK_FOCUS);
    if (!g_active || !g_restoreFocus || !NativeFrameOk(GetForegroundWindow())) return;
    WindowState& st = WinState();
    if (NavLeftResults(st) || !SeriesTabActive(st)) return;
    TryRestoreFocus(st);
    if (--st.focusChecks > 0) ArmTimer(TK_FOCUS, 300, FocusFixTimerProc);
}

static void ScheduleFocusFix() {
    if (!g_restoreFocus) return;
    WinState().focusChecks = 3;
    ArmTimer(TK_FOCUS, 120, FocusFixTimerProc);
}

// ---- Navigation -------------------------------------------------------------------

// The user left the results: the box must end up empty, like after a normal search. Explorer
// is asked the same way it emptied the box before (same function, object and flags).
// requireActiveTab: only if the tab where Explorer used the pointer is still the active one. When
// the window switched to another tab, it is enough that that tab still exists.
static void ClearSearchBoxText(const WindowState& st, bool requireActiveTab) {
    const ClearRoute& r = st.clearRoute;
    SetSearchText_t fn = r.which == 0   ? NavBarSetSearchText_Original
                         : r.which == 1 ? ControllerSetSearchText_Original
                         : r.which == 2 ? ControllerSetText_Original
                                        : nullptr;
    if (!fn || !r.self) {  // Explorer has not shown how it empties the box yet
        Wh_Log(L"search box: no way to empty it learned yet");
        return;
    }
    // If the tab was not known when Explorer used the pointer, the tab of the series stands in.
    HWND tab = r.tab ? r.tab : st.seriesTab;
    if (requireActiveTab ? !SavedPointerUsable(tab) : !(tab && IsWindow(tab))) {
        Wh_Log(L"search box: the saved way of emptying it cannot be used (tab %p)", tab);
        return;
    }
    fn(r.self, L"", r.flags);
}

// The user left the results: the box must end up empty, like after a normal search.
static void NativeLeftResults() {
    WindowState& st = WinState();
    if (!st.inSeries || st.views > 0) return;  // a new view was created in the meantime
    st.lastNavTick = 0;  // nothing is discarded or restored any more
    st.inSeries = false;
    st.ForgetOrigin();
    ClearSearchBoxText(st, true);
}

// The window switched to another tab (a new one, or an existing one) while the box still shows
// the text of the results: empty it, like when going to another folder. The series stays, so
// coming back to its tab keeps working.
static void NativeCheckTabSwitch() {
    WindowState& st = WinState();
    if (!g_active || !st.inSeries || !st.seriesTab || !IsWindow(st.seriesTab)) return;
    HWND active = ThreadActiveTab();
    if (!active) return;
    if (active == st.seriesTab) {
        st.boxCleared = false;
        return;
    }
    if (st.boxCleared) return;
    st.boxCleared = true;
    Wh_Log(L"another tab is active: emptying the search box");
    ClearSearchBoxText(st, false);
}

// Second look a moment later: the tab can still be changing when Explorer first reports it.
static VOID CALLBACK TabSwitchTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    DisarmTimer(TK_TAB);
    NativeCheckTabSwitch();
    WindowState& st = WinState();
    if (g_active && st.inSeries && !st.boxCleared && st.tabChecks-- > 0) ArmTimer(TK_TAB, 300, TabSwitchTimerProc);
}

// The notify window of a results view is created and destroyed together with the view, so
// counting them tells when the user leaves the results (another folder, or the tab is closed).
// A navigation of the mod replaces the view: the old one can go before the new one exists, so
// that does not count as leaving. The reaction is posted, not run here: this is the middle of
// the destruction of a window.
static void NativeViewCreated() {
    WindowState& st = WinState();
    st.views++;
    st.navPending = false;
    st.sawResults = true;
    ScheduleFocusFix();  // the new view is the one that takes the focus
}

static void NativeViewDestroyed() {
    WindowState& st = WinState();
    if (st.views > 0) st.views--;
    if (st.views > 0 || !g_active || !st.inSeries || !g_msgNativeNav) return;
    if (st.navPending && GetTickCount64() - st.lastNavTick < kNavGiveUpMs) return;
    PostThreadMessageW(GetCurrentThreadId(), g_msgNativeNav, NAV_LEFT, 0);
}

// If the tab already shows mod results, they are replaced without filling the history.
static void NativeNavigate(HWND fg, const std::wstring& q) {
    WindowState& st = WinState();
    // A previous navigation of the mod that is still being confirmed also counts as being in
    // the series: until then the tab still shows the folder the search started from.
    bool inResults = TabShowsResults(fg, false) ||
                     (st.inSeries && !st.sawResults && st.lastNavTick && GetTickCount64() - st.lastNavTick < kNavGiveUpMs);
    UINT extra = inResults ? SBSP_WRITENOHISTORY : 0;
    HWND tab = FindActiveTab(fg);
    if (!inResults) {  // a new series of searches: remember the folder it starts from
        if (IShellBrowser* sb = AcquireBrowser(fg, tab)) {
            st.ForgetOrigin();
            st.origin = CurrentFolder(sb);
            sb->Release();
        }
    }
    st.sawResults = false;
    st.boxCleared = false;
    st.tabChecks = 0;
    st.seriesTab = tab;
    st.lastNavTick = GetTickCount64();
    st.navPending = true;
    if (NavigateSearch(fg, tab, q, true, extra)) {
        st.inSeries = true;
    } else {
        st.navPending = false;
        Wh_Log(L"could not show any results for \"%s\"", q.substr(0, 60).c_str());
    }
    st.lastNavTick = GetTickCount64();
    ScheduleFocusFix();
}

// The user emptied the search box: back to the folder the search started from. Going there
// explicitly (and not with the Back button) is needed because the replaced results still
// leave their entries in the travel log.
static void NativeGoBack(HWND fg) {
    WindowState& st = WinState();
    st.emptiedTick = 0;
    bool shows = TabShowsResults(fg, false);
    if (!st.inSeries || !shows || !SeriesTabActive(st)) return;
    st.inSeries = false;
    st.lastNavTick = 0;
    NativeCancelPending();
    if (IShellBrowser* sb = AcquireBrowser(fg, FindActiveTab(fg))) {
        if (st.origin)
            sb->BrowseObject(st.origin, SBSP_SAMEBROWSER | SBSP_ABSOLUTE);
        else
            sb->BrowseObject(nullptr, SBSP_NAVIGATEBACK | SBSP_SAMEBROWSER);
        sb->Release();
    }
    st.ForgetOrigin();
}

// Runs a moment after the user emptied the box: if it is still empty, go back.
static VOID CALLBACK BackTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    DisarmTimer(TK_BACK);
    HWND fg = GetForegroundWindow();
    WindowState& st = WinState();
    if (!g_active || !st.emptiedTick || !NativeFrameOk(fg)) return;
    if (!st.sawResults && TabResultsState(fg) == 0 && GetTickCount64() - st.lastNavTick < kNavGiveUpMs) {
        ArmTimer(TK_BACK, 300, BackTimerProc);  // the results are not on screen yet: wait for them
        return;
    }
    NativeGoBack(fg);
}

static VOID CALLBACK NativeLiveTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    DisarmTimer(TK_LIVE);
    WindowState& st = WinState();
    std::wstring q;
    q.swap(st.pending);
    HWND fg = GetForegroundWindow();
    if (g_active && !q.empty() && NativeFrameOk(fg)) NativeNavigate(fg, q);
}

// ---- Message hook ---------------------------------------------------------------

// Runs outside the hook, from the thread's message loop.
static void SignalEvacuated() {
    std::lock_guard<std::mutex> lk(g_evacMutex);
    for (auto& e : g_evacEvents)
        if (e.first == GetCurrentThreadId()) SetEvent(e.second);
}

static VOID CALLBACK EvacuateTimerProc(HWND, UINT, UINT_PTR id, DWORD) {
    KillTimer(nullptr, id);
    NativeCancelAll();  // pending timers would point into unloaded code
    EvacuateThreadBrowsers();
    SignalEvacuated();
}

// Messages that reach the UI thread of an Explorer window from the mod's hooks.
static LRESULT CALLBACK GetMsgProc(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && w == PM_REMOVE) {
        MSG* m = (MSG*)l;
        if (g_msgEvacuate && m->message == g_msgEvacuate) {
            m->message = WM_NULL;
            if (!SetTimer(nullptr, 0, 0, EvacuateTimerProc)) SignalEvacuated();
            return 0;
        }
        if (g_msgNativeNav && m->message == g_msgNativeNav) {
            std::wstring* q = (std::wstring*)m->lParam;
            WPARAM kind = m->wParam;
            m->message = WM_NULL;
            m->lParam = 0;
            if (kind == NAV_LEFT) {  // the view of the results is gone
                if (g_active) NativeLeftResults();
                return 0;
            }
            if (kind == NAV_TABSWITCH) {  // maybe another tab is active now
                if (g_active) {
                    WinState().tabChecks = 5;  // the new tab can take a while to become the active one
                    NativeCheckTabSwitch();
                    ArmTimer(TK_TAB, 250, TabSwitchTimerProc);
                }
                return 0;
            }
            HWND fg = GetForegroundWindow();
            if (g_active && NativeFrameOk(fg)) {
                if (q && kind == NAV_LIVE) {  // key by key: wait for a pause in typing
                    WinState().pending = *q;
                    ArmTimer(TK_LIVE, g_searchDelay, NativeLiveTimerProc);
                } else if (q) {
                    NativeCancelPending();
                    NativeNavigate(fg, *q);
                }
            }
            delete q;
            return 0;
        }
    }
    return CallNextHookEx(nullptr, code, w, l);
}

struct HookSet {
    DWORD tid;
    HHOOK gm;
};
static std::mutex g_hookMutex;
static std::vector<HookSet> g_msgHooks;

// Removes from g_msgHooks the entries whose thread has exited (window closed).
// Call with g_hookMutex held.
static void PruneDeadHooksLocked() {
    for (size_t i = 0; i < g_msgHooks.size();) {
        if (ThreadHasExited(g_msgHooks[i].tid)) {
            UnhookWindowsHookEx(g_msgHooks[i].gm);
            g_msgHooks.erase(g_msgHooks.begin() + i);
        } else {
            i++;
        }
    }
}

static void InstallMsgHook(DWORD tid) {
    std::lock_guard<std::mutex> lk(g_hookMutex);
    PruneDeadHooksLocked();
    for (size_t i = 0; i < g_msgHooks.size(); i++) {
        if (g_msgHooks[i].tid == tid) {  // the tid may have been reused: install again
            UnhookWindowsHookEx(g_msgHooks[i].gm);
            g_msgHooks.erase(g_msgHooks.begin() + i);
            break;
        }
    }
    if (HHOOK gm = SetWindowsHookExW(WH_GETMESSAGE, GetMsgProc, nullptr, tid)) g_msgHooks.push_back({tid, gm});
}

static bool ThreadHasMsgHook(DWORD tid) {
    std::lock_guard<std::mutex> lk(g_hookMutex);
    for (auto& p : g_msgHooks)
        if (p.tid == tid) return true;
    return false;
}

static BOOL CALLBACK EnumExplorerProc(HWND h, LPARAM) {
    WCHAR cls[64];
    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(h, &pid);
    if (pid == GetCurrentProcessId() && GetClassNameW(h, cls, ARRAYSIZE(cls)) && !_wcsicmp(cls, L"CabinetWClass"))
        InstallMsgHook(tid);
    return TRUE;
}

// Sends every Explorer window thread to take its tabs out of the results folder and
// waits for each one to finish or stop existing.
static BOOL CALLBACK CollectCabinetThreadsProc(HWND h, LPARAM lp) {
    WCHAR cls[64];
    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(h, &pid);
    if (tid && pid == GetCurrentProcessId() && GetClassNameW(h, cls, ARRAYSIZE(cls)) &&
        !_wcsicmp(cls, L"CabinetWClass")) {
        auto* v = (std::vector<DWORD>*)lp;
        if (std::find(v->begin(), v->end(), tid) == v->end()) v->push_back(tid);
    }
    return TRUE;
}

static void EvacuateAll() {
    // The threads are computed now, from the CabinetWClass windows that exist at this
    // moment. An old tid in g_msgHooks may have been reused by another thread without our
    // hook, which would never answer.
    std::vector<DWORD> windowTids;
    EnumWindows(CollectCabinetThreadsProc, (LPARAM)&windowTids);
    std::vector<DWORD> tids;
    {
        std::lock_guard<std::mutex> lk(g_hookMutex);
        PruneDeadHooksLocked();
        // Only the window threads that also have our hook installed.
        for (DWORD tid : windowTids)
            for (auto& p : g_msgHooks)
                if (p.tid == tid) {
                    tids.push_back(tid);
                    break;
                }
    }
    std::vector<std::pair<HANDLE, HANDLE>> waits;  // event, thread
    for (DWORD tid : tids) {
        HANDLE th = OpenThread(SYNCHRONIZE | THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid);
        if (!th) continue;
        if (GetProcessIdOfThread(th) != GetCurrentProcessId()) {
            CloseHandle(th);
            continue;
        }
        HANDLE ev = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        {
            std::lock_guard<std::mutex> lk(g_evacMutex);
            g_evacEvents.push_back({tid, ev});
        }
        if (PostThreadMessageW(tid, g_msgEvacuate, 0, 0)) {
            waits.push_back({ev, th});
        } else {
            SetEvent(ev);
            CloseHandle(th);
        }
    }
    for (auto& w : waits) {
        HANDLE hs[2] = {w.first, w.second};
        WaitForMultipleObjects(2, hs, FALSE, INFINITE);
        CloseHandle(w.second);
    }
    std::lock_guard<std::mutex> lk(g_evacMutex);
    for (auto& e : g_evacEvents) CloseHandle(e.second);
    g_evacEvents.clear();
}

// New Explorer windows get the message hook.
using CreateWindowExW_t = decltype(&CreateWindowExW);
static CreateWindowExW_t CreateWindowExW_Original;

static HWND WINAPI CreateWindowExW_Hook(DWORD ex, LPCWSTR cls, LPCWSTR name, DWORD style, int x, int y, int w, int h,
                                        HWND parent, HMENU menu, HINSTANCE inst, LPVOID param) {
    HWND hwnd = CreateWindowExW_Original(ex, cls, name, style, x, y, w, h, parent, menu, inst, param);
    if (hwnd && !parent && !IS_INTRESOURCE(cls) && !_wcsicmp(cls, L"CabinetWClass")) {
        DropState(GetCurrentThreadId());
        PruneDeadStates();
        InstallMsgHook(GetCurrentThreadId());
    } else if (hwnd && parent && !IS_INTRESOURCE(cls) && (cls[0] == L'S' || cls[0] == L's') &&
               !_wcsicmp(cls, L"ShellTabWindowClass")) {
        // A new tab: if the box still shows the text of the results, it has to be emptied.
        Wh_Log(L"a tab window was created");
        PostTabSwitchCheck();
    }
    return hwnd;
}

// ---------------------------------------------------------------------------
// Hooks in ExplorerFrame.dll and Windows.UI.FileExplorer.dll
// ---------------------------------------------------------------------------

typedef long(__cdecl* TabSearch_t)(void*, const wchar_t*, unsigned long);
static TabSearch_t TabSearch_Original;
typedef long(__cdecl* TabNotify_t)(void*, const wchar_t*, const wchar_t*, int);
static TabNotify_t TabNotify_Original;

// Returns true if the search is now in the hands of Everything (and the original must
// not be called).
static bool NativeRedirect(const wchar_t* text, bool live) {
    if (!g_active || !text) return false;
    std::wstring q = Trim(std::wstring(text, wcsnlen(text, 2048)));
    if (q.empty()) return false;  // emptied text: Explorer handles it
    DWORD tid = GetCurrentThreadId();
    HWND fg = GetForegroundWindow();
    const wchar_t* why = nullptr;
    if (!g_msgNativeNav)
        why = L"no message id";
    else if (!NativeFrameOk(fg))
        why = L"foreground window is not an Explorer window of this thread";
    else if (!ThreadHasMsgHook(tid))
        why = L"this thread has no message hook";
    else if (!EvAvailable())
        why = L"Everything is not available";
    else if (!(WinState().inSeries && SeriesTabActive(WinState())) && IsControlPanelTab(fg, nullptr))
        why = L"control panel tab";
    if (!why && live && q.size() < g_minLiveChars) {
        // Too short to search while typing: the notification stays with the mod, so Windows
        // Search does not start either, and a pending search of a longer text is dropped.
        NativeCancelPending();
        return true;
    }
    if (!why) {
        std::wstring* s = new std::wstring(q);
        if (PostThreadMessageW(tid, g_msgNativeNav, live ? NAV_LIVE : NAV_ENTER, (LPARAM)s)) return true;
        delete s;
    }
    return false;  // Windows Search keeps this search
}

// The text box was emptied and it was not an order of Explorer that the mod discarded: the
// user deleted it. Pending searches are dropped and, if the tab shows results, it goes back
// to the folder the search started from. If the last navigation of the mod is still being
// confirmed, it waits for it first. Typing again cancels the return.
static void NativeOnBoxEmptied() {
    NativeCancelPending();
    WindowState& st = WinState();
    st.emptiedTick = GetTickCount64();
    if (!g_active || !st.inSeries || !SeriesTabActive(st) || !NativeFrameOk(GetForegroundWindow())) return;
    // When Explorer navigates to the mod's results it empties the box with an order that the
    // mod discards (no empty text is notified); an empty text that arrives is the user's.
    // Explorer reacts to it by asking the bar to set an empty text too: that order is discarded
    // like any other clear. If the last navigation of the mod is still being confirmed, wait.
    ULONGLONG age = st.emptiedTick - st.lastNavTick;
    UINT delay = kEmptyDecisionMs;
    if (age < kNavCommitMs && kNavCommitMs - age + 50 > delay) delay = (UINT)(kNavCommitMs - age + 50);
    ArmTimer(TK_BACK, delay, BackTimerProc);
}

// The box keeps what was typed: Explorer tries to empty it when it finishes navigating.
static void KeepSearchText(int which, void* self, int flags) {
    WindowState& st = WinState();
    st.clearRoute = {which, self, flags, ThreadActiveTab()};
    ScheduleFocusFix();
}

static long __cdecl NavBarSetSearchText_Hook(void* self, const wchar_t* t, int flags) {
    RememberAdapter(self);
    if (IsClearAfterOurNavigation(t)) {
        KeepSearchText(0, self, flags);
        return S_OK;
    }
    return NavBarSetSearchText_Original(self, t, flags);
}

static long __cdecl ControllerSetSearchText_Hook(void* self, const wchar_t* t, int flags) {
    if (IsClearAfterOurNavigation(t)) {
        KeepSearchText(1, self, flags);
        return S_OK;
    }
    return ControllerSetSearchText_Original(self, t, flags);
}

static long __cdecl ControllerSetText_Hook(void* self, const wchar_t* t, int flags) {
    if (IsClearAfterOurNavigation(t)) {
        KeepSearchText(2, self, flags);
        return S_OK;
    }
    return ControllerSetText_Original(self, t, flags);
}

// These only note the XAML bar of the window; everything else goes to Explorer unchanged.
static long __cdecl NavBarSetSearchFocus_Hook(void* self) {
    RememberAdapter(self);
    return NavBarSetSearchFocus_Original(self);
}

static long __cdecl NavBarIsSearchBoxFocused_Hook(void* self, int* out) {
    RememberAdapter(self);
    return NavBarIsSearchBoxFocused_Original(self, out);
}

// Explorer sets the search target of the tab that becomes active.
static long __cdecl NavBarSetSearchTarget_Hook(void* self, void* target) {
    RememberAdapter(self);
    PostTabSwitchCheck();
    return NavBarSetSearchTarget_Original(self, target);
}

static long __cdecl NavBarSetNavigationState_Hook(void* self, unsigned long state) {
    RememberAdapter(self);
    return NavBarSetNavigationState_Original(self, state);
}

// Enter (if Explorer sends it through here).
static long __cdecl TabSearch_Hook(void* self, const wchar_t* text, unsigned long flags) {
    if (NativeRedirect(text, false)) return S_OK;
    return TabSearch_Original(self, text, flags);
}

// One call per key while typing. Other notifications go to Explorer untouched.
static long __cdecl TabNotify_Hook(void* self, const wchar_t* a, const wchar_t* b, int what) {
    if (what == kNotifyTextChanged) {
        if (!a || !*a) {
            // When the clear hooks work, Explorer's own clear never gets here, so an empty text
            // is the user's. Only while Explorer has not shown how it clears the box yet, an
            // empty text right after a navigation of the mod is taken as Explorer's own.
            if (WinState().clearRoute.which < 0 && IsClearAfterOurNavigation(a))
                ScheduleFocusFix();
            else
                NativeOnBoxEmptied();
        } else {
            WinState().emptiedTick = 0;  // there is text again: the return is cancelled
            DisarmTimer(TK_BACK);
            if (NativeRedirect(a, true)) return S_OK;
        }
    }
    return TabNotify_Original(self, a, b, what);
}

// ---- Command bar of the window ------------------------------------------------------
// Explorer decides from the location it navigates to whether the window keeps the Windows 11
// command bar; for the mod's virtual folder it fell back to the old Windows 7 one, for the
// whole window, until another tab or window was opened. The two decisions are asked about
// the folder the search started from instead. FallBackToExplorerRibbon is only logged, to see
// in the log whether something else still causes it. All three are optional.

typedef int(__cdecl* GetRibbonModeForLocation_t)(IShellItem*);  // returns enum RIBBON_MODE
static GetRibbonModeForLocation_t GetRibbonModeForLocation_Original;
typedef bool(__cdecl* ShouldShowRibbon_t)(void*, IShellItem*);
static ShouldShowRibbon_t ShouldShowRibbon_Original;
typedef void(__cdecl* FallBackToExplorerRibbon_t)(void*);
static FallBackToExplorerRibbon_t FallBackToExplorerRibbon_Original;

static int __cdecl GetRibbonModeForLocation_Hook(IShellItem* item) {
    IShellItem* standIn = g_active ? BarStandIn(item) : nullptr;
    int mode = GetRibbonModeForLocation_Original(standIn ? standIn : item);
    if (standIn) standIn->Release();
    return mode;
}

static bool __cdecl ShouldShowRibbon_Hook(void* self, IShellItem* item) {
    IShellItem* standIn = g_active ? BarStandIn(item) : nullptr;
    bool show = ShouldShowRibbon_Original(self, standIn ? standIn : item);
    if (standIn) standIn->Release();
    return show;
}

static void __cdecl FallBackToExplorerRibbon_Hook(void* self) {
    if (g_active)
        Wh_Log(L"command bar: the window falls back to the old command bar (search series active: %d)",
               (int)WinState().inSeries);
    FallBackToExplorerRibbon_Original(self);
}

static HMODULE SystemModule(PCWSTR name) {
    HMODULE m = GetModuleHandleW(name);
    return m ? m : LoadLibraryExW(name, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
}

// Functions of the XAML search box (Windows.UI.FileExplorer.dll) that Explorer uses to set
// or empty the text. If they are not found, only keeping the text is lost.
static void HookSearchBoxText() {
    HMODULE fe = SystemModule(L"Windows.UI.FileExplorer.dll");
    if (!fe) return;
    // Windows.UI.FileExplorer.dll
    WindhawkUtils::SYMBOL_HOOK windowsUiFileExplorerHooks[] = {
        {{LR"(public: virtual long __cdecl NavBarViewAdapter::SetSearchText(unsigned short const *,enum tagSBSST_FLAGS))"},
         (void**)&NavBarSetSearchText_Original, (void*)NavBarSetSearchText_Hook, true},
        {{LR"(public: virtual long __cdecl winrt::WindowsUdk::UI::Shell::implementation::FileExplorerSearchController::SetSearchText(unsigned short const *,enum tagSBSST_FLAGS))"},
         (void**)&ControllerSetSearchText_Original, (void*)ControllerSetSearchText_Hook, true},
        {{LR"(public: virtual long __cdecl winrt::WindowsUdk::UI::Shell::implementation::FileExplorerSearchController::SetText(unsigned short const *,enum SSCTEXTFLAGS))"},
         (void**)&ControllerSetText_Original, (void*)ControllerSetText_Hook, true},
        {{LR"(public: virtual long __cdecl NavBarViewAdapter::SetSearchFocus(void))"},
         (void**)&NavBarSetSearchFocus_Original, (void*)NavBarSetSearchFocus_Hook, true},
        {{LR"(public: virtual long __cdecl NavBarViewAdapter::IsSearchBoxFocused(int *))"},
         (void**)&NavBarIsSearchBoxFocused_Original, (void*)NavBarIsSearchBoxFocused_Hook, true},
        {{LR"(public: virtual long __cdecl NavBarViewAdapter::SetNavigationState(unsigned long))"},
         (void**)&NavBarSetNavigationState_Original, (void*)NavBarSetNavigationState_Hook, true},
        {{LR"(public: virtual long __cdecl NavBarViewAdapter::SetSearchTarget(struct IShellSearchTarget *))"},
         (void**)&NavBarSetSearchTarget_Original, (void*)NavBarSetSearchTarget_Hook, true},
    };
    if (!WindhawkUtils::HookSymbols(fe, windowsUiFileExplorerHooks, ARRAYSIZE(windowsUiFileExplorerHooks)))
        Wh_Log(L"search box text symbols not found");
}

static bool HookNativeSearch() {
    HMODULE ef = SystemModule(L"ExplorerFrame.dll");
    if (!ef) return false;
    HookSearchBoxText();
    WindhawkUtils::SYMBOL_HOOK explorerFrameDllHooks[] = {
        {{LR"(public: virtual long __cdecl CTabSearchTarget::Search(unsigned short const *,unsigned long))"},
         (void**)&TabSearch_Original, (void*)TabSearch_Hook, true},
        {{LR"(public: virtual long __cdecl CTabSearchTarget::OnSearchTextNotify(unsigned short const *,unsigned short const *,enum SHELLSEARCHNOTIFY))"},
         (void**)&TabNotify_Original, (void*)TabNotify_Hook, false},
        // Command bar of the window (see GetRibbonModeForLocation_Hook). Undecorated and decorated names.
        {{LR"(enum RIBBON_MODE __cdecl GetRibbonModeForLocation(struct IShellItem *))",
          LR"(?GetRibbonModeForLocation@@YA?AW4RIBBON_MODE@@PEAUIShellItem@@@Z)"},
         (void**)&GetRibbonModeForLocation_Original, (void*)GetRibbonModeForLocation_Hook, true},
        {{LR"(private: bool __cdecl CShellBrowser::_ShouldShowRibbon(struct IShellItem *))",
          LR"(?_ShouldShowRibbon@CShellBrowser@@AEAA_NPEAUIShellItem@@@Z)"},
         (void**)&ShouldShowRibbon_Original, (void*)ShouldShowRibbon_Hook, true},
        {{LR"(private: void __cdecl CExplorerFrame::FallBackToExplorerRibbon(void))",
          LR"(?FallBackToExplorerRibbon@CExplorerFrame@@AEAAXXZ)"},
         (void**)&FallBackToExplorerRibbon_Original, (void*)FallBackToExplorerRibbon_Hook, true},
    };
    bool ok = WindhawkUtils::HookSymbols(ef, explorerFrameDllHooks, ARRAYSIZE(explorerFrameDllHooks));
    if (ok && !(GetRibbonModeForLocation_Original && ShouldShowRibbon_Original && FallBackToExplorerRibbon_Original))
        Wh_Log(L"command bar symbols missing in this build (the old bar may appear): GetRibbonModeForLocation=%d _ShouldShowRibbon=%d FallBackToExplorerRibbon=%d",
               GetRibbonModeForLocation_Original != nullptr, ShouldShowRibbon_Original != nullptr,
               FallBackToExplorerRibbon_Original != nullptr);
    return ok;
}

// ---------------------------------------------------------------------------
// Mod lifecycle
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&Wh_ModInit, &g_self);
    LoadSettings();
    g_msgEvacuate = RegisterWindowMessageW(L"EverythingExplorerSearch_Evacuate");
    g_msgNativeNav = RegisterWindowMessageW(L"EverythingExplorerSearch_NativeNav");
    // Without the search box functions the mod has nothing to do: do not hook Explorer for
    // nothing (Windhawk tries again when the settings change).
    if (!HookNativeSearch()) {
        Wh_Log(L"ExplorerFrame.dll search symbols not found: this Windows build is not supported");
        return FALSE;
    }
    LoadEverything();
    // Without the hive or the read hooks Explorer would not find the results folder:
    // the search falls back to Windows Search and the rest of the mod keeps going.
    if (!OpenHive() || !HookRegistry()) CloseHive();
    HookCom();
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);
    EnumWindows(EnumExplorerProc, 0);  // windows that were already open
    g_active = true;
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    LoadEverything();
}

// With the hooks still active: new searches stop being accepted and the tabs are taken
// out of the results folder.
void Wh_ModBeforeUninit() {
    g_active = false;
    EvacuateAll();
}

void Wh_ModUninit() {
    {
        std::lock_guard<std::mutex> lk(g_hookMutex);
        for (auto& p : g_msgHooks) UnhookWindowsHookEx(p.gm);
        g_msgHooks.clear();
    }
    // The views that showed results release the folder, the enumerator and the
    // notification window a moment after navigating away. This runs on Windhawk's thread, so
    // the Explorer UI threads keep running and can release their objects meanwhile. It waits
    // until the count reaches zero: Windhawk unloads the mod with a single FreeLibrary and a
    // pinned DLL would never be unloaded.
    // If the shell keeps an object for longer than kUninitWaitMs (a leaked reference), waiting
    // more would block Windhawk forever and unloading would crash Explorer the next time it
    // calls that object. Then the DLL is pinned instead: it stays loaded until Explorer
    // restarts, with its hooks already removed, and what live objects use is not freed.
    const ULONGLONG kUninitWaitMs = 30000;
    ULONGLONG start = GetTickCount64();
    ULONGLONG lastLog = start;
    while (g_liveObjects > 0) {
        Sleep(50);
        ULONGLONG now = GetTickCount64();
        if (g_liveObjects > 0 && now - start >= kUninitWaitMs) {
            Wh_Log(L"Uninit: %ld objects still alive after %llu ms (enumerators=%ld, folders=%ld, view callbacks=%ld, notify windows=%ld, factory refs=%ld, bind data=%ld): "
                   L"the mod stays loaded until Explorer restarts",
                   (long)g_liveObjects.load(), now - start, (long)g_liveByKind[LK_ENUM].load(),
                   (long)g_liveByKind[LK_FOLDER].load(), (long)g_liveByKind[LK_VIEWCB].load(),
                   (long)g_liveByKind[LK_NOTIFYWND].load(), (long)g_liveByKind[LK_FACTORY].load(), (long)g_liveByKind[LK_BINDDATA].load());
            HMODULE pinned = nullptr;
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN, (LPCWSTR)&Wh_ModInit, &pinned);
            // Nothing alive reads the hive any more (the registry hooks are gone) nor the root PIDL
            // (only the hooks used it). The notify window class, Everything64.dll and the per
            // window states are left as they are: live views and folders may still use them.
            FreeRootPidl();
            CloseHive();
            return;
        }
        if (g_liveObjects > 0 && now - lastLog >= 5000) {
            lastLog = now;
            Wh_Log(L"Uninit: %ld objects still alive after %llu ms (enumerators=%ld, folders=%ld, view callbacks=%ld, notify windows=%ld, factory refs=%ld, bind data=%ld)",
                   (long)g_liveObjects.load(), now - start, (long)g_liveByKind[LK_ENUM].load(),
                   (long)g_liveByKind[LK_FOLDER].load(), (long)g_liveByKind[LK_VIEWCB].load(),
                   (long)g_liveByKind[LK_NOTIFYWND].load(), (long)g_liveByKind[LK_FACTORY].load(), (long)g_liveByKind[LK_BINDDATA].load());
        }
    }
    // The count reaches zero slightly before the mod's code has finished running: it is
    // decremented inside the destructors and WM_NCDESTROY, and afterwards the member
    // destructors and the return through DefWindowProcW still run.
    Sleep(200);
    if (g_notifyClassRegistered) UnregisterClassW(kNotifyClass, g_self);
    FreeRootPidl();
    CloseHive();
    {
        std::lock_guard<std::mutex> lk(g_stateMutex);
        g_states.clear();
        StatesErasedLocked();
    }
    std::lock_guard<std::mutex> lk(g_evMutex);
    g_evLoaded = false;
    if (g_ev.h) FreeLibrary(g_ev.h);
    g_ev = EvApi{};
}
