// ==WindhawkMod==
// @id              taskmgr-multi-search
// @name            Task Manager Multi Search
// @description     Type several comma-separated terms in Task Managers search box "firefox, roblox" and see all of them at once
// @version         1.0.0
// @author          Gav2011
// @github          https://github.com/Gav2011
// @include         Taskmgr.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Task Manager Multi Search
Type several comma-separated terms in Task Managers search box to see rows
matching any of them, for example: "firefox, roblox"
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <wchar.h>
#include <wctype.h>
struct MsvcWString {
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    size_t size;
    size_t cap;
};

static const wchar_t* WStrData(const MsvcWString* s) {
    return s->cap > 7 ? s->ptr : s->buf;
}

using Compare_t = bool (*)(const MsvcWString*, const MsvcWString*);
Compare_t Compare_Original;

static bool ContainsIgnoreCase(const wchar_t* hay, size_t hayLen,
                               const wchar_t* term, size_t termLen) {
    if (termLen == 0) return true;
    if (termLen > hayLen) return false;
    for (size_t i = 0; i + termLen <= hayLen; i++) {
        if (CompareStringOrdinal(hay + i, (int)termLen, term, (int)termLen,
                                 TRUE) == CSTR_EQUAL) {
            return true;
        }
    }
    return false;
}

bool Compare_Hook(const MsvcWString* hay, const MsvcWString* needle) {
    const wchar_t* n = WStrData(needle);
    size_t nlen = needle->size;

    if (!wmemchr(n, L',', nlen)) {
        return Compare_Original(hay, needle);
    }

    const wchar_t* h = WStrData(hay);
    size_t hlen = hay->size;

    bool anyTerm = false;
    size_t i = 0;
    while (i <= nlen) {
        size_t start = i;
        while (i < nlen && n[i] != L',') i++;

        size_t a = start, b = i;
        while (a < b && iswspace(n[a])) a++;
        while (b > a && iswspace(n[b - 1])) b--;

        if (b > a) {
            anyTerm = true;
            if (ContainsIgnoreCase(h, hlen, n + a, b - a)) {
                return true;
            }
        }
        i++;
    }
    return !anyTerm;
}

BOOL Wh_ModInit() {
    HMODULE module = GetModuleHandle(nullptr);

    WH_FIND_SYMBOL findSymbol;
    HANDLE find = Wh_FindFirstSymbol(module, nullptr, &findSymbol);
    if (!find) {
        Wh_Log(L"Could not read symbols for Taskmgr.exe");
        return FALSE;
    }
    
    void* target = nullptr;
    do {
        if (!wcsstr(findSymbol.symbol, L"ViewModels::Filter::Compare(")) {
            continue;
        }
        Wh_Log(L"Candidate: %s at %p", findSymbol.symbol, findSymbol.address);
        if (!target && wcsstr(findSymbol.symbol, L"basic_string<") &&
            !wcsstr(findSymbol.symbol, L"basic_string_view")) {
            Wh_Log(L"Using this one");
            target = findSymbol.address;
        }
    } while (Wh_FindNextSymbol(find, &findSymbol));
    Wh_FindCloseSymbol(find);

    if (!target) {
        Wh_Log(L"Filter::Compare not found");
        return FALSE;
    }

    Wh_SetFunctionHook(target, (void*)Compare_Hook, (void**)&Compare_Original);
    return TRUE;
}
