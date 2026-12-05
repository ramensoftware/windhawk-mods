// ==WindhawkMod==
// @id              taskbar-lock-pinned
// @name            Taskbar Lock Pinned Buttons
// @description     Prevent pinned taskbar buttons from being rearranged
// @version         1.0.0
// @author          grable
// @github          https://github.com/grable0
// @include         explorer.exe
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Lock Pinned Buttons

Prevents pinned taskbar buttons from being rearranged by dragging them.

Normal taskbar interaction remains enabled:
- Left-click to activate applications.
- Right-click to open context menus.
- Middle-click to close applications.
- Un-pinned buttons can still be rearranged

Currently targets the native Windows 11 taskbar.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <shlobj.h>

#define TASKGROUP_IS_PINNED     1

using CTaskGroup_GetFlags_t = DWORD(WINAPI*)(void* pThis);
CTaskGroup_GetFlags_t CTaskGroup_GetFlags_Original = nullptr;

using CTaskListWnd_TryMoveGroup_t = bool(WINAPI*)(void*, void*, DWORD);
CTaskListWnd_TryMoveGroup_t CTaskListWnd_TryMoveGroup_Original = nullptr;

static int pinned_count = -1;
static FILETIME pinned_mtime = {};
static wchar_t pinned_path[MAX_PATH];
static wchar_t pinned_pattern[MAX_PATH];

void init_pinned_paths() {
    wchar_t appdata[MAX_PATH];
    SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, appdata);
    swprintf_s(pinned_path, L"%s\\Microsoft\\Internet Explorer\\Quick Launch\\User Pinned\\TaskBar", appdata);
    swprintf_s(pinned_pattern, L"%s\\*.lnk", pinned_path);
}

int get_pinned_count() {
    WIN32_FILE_ATTRIBUTE_DATA attr;
    if (GetFileAttributesExW(pinned_path, GetFileExInfoStandard, &attr))
        if (memcmp(&attr.ftLastWriteTime, &pinned_mtime, sizeof(FILETIME)) == 0)
            return pinned_count;
    
    Wh_Log(L"Has to find all pinned shortcuts");

    WIN32_FIND_DATAW fd;
    HANDLE hf = FindFirstFileW(pinned_pattern, &fd);
    if (hf == INVALID_HANDLE_VALUE)
        return pinned_count;

    int count = 0;
    do {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
            count++;
    } while (FindNextFileW(hf, &fd));
    FindClose(hf);

    Wh_Log(L"Updated pinned shortcut count");

    pinned_mtime = attr.ftLastWriteTime;
    return pinned_count = count;
}

// Reject pinned taskbar button reorder operations
bool WINAPI CTaskListWnd_TryMoveGroup_Hook(
    void* pThis,
    void* taskGroup,
    DWORD index
) {
    if (CTaskGroup_GetFlags_Original(taskGroup) & TASKGROUP_IS_PINNED || index < get_pinned_count()) {
        Wh_Log(L"Blocked taskbar button reorder");
        return false;
    }
    return CTaskListWnd_TryMoveGroup_Original( pThis, taskGroup, index);
}

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing Taskbar Button Lock");

    init_pinned_paths();

    HMODULE taskbarModule = LoadLibraryExW(
        L"taskbar.dll",
        nullptr,
        LOAD_LIBRARY_SEARCH_SYSTEM32
    );

    if (!taskbarModule) {
        Wh_Log(L"Failed to load taskbar.dll");
        return FALSE;
    }

		// hooks for taskbar.dll
    WindhawkUtils::SYMBOL_HOOK taskbar_hooks[] = {
        {
            {
                LR"(public: virtual unsigned long __cdecl CTaskGroup::GetFlags(void)const )",
            },
            (void**)&CTaskGroup_GetFlags_Original
        },
        {
            {
                LR"(public: virtual bool __cdecl CTaskListWnd::TryMoveGroup(struct ITaskGroup *,unsigned int))"
            },
            (void**)&CTaskListWnd_TryMoveGroup_Original,
            (void*)CTaskListWnd_TryMoveGroup_Hook
        }
    };

    if (!WindhawkUtils::HookSymbols(
            taskbarModule,
            taskbar_hooks,
            ARRAYSIZE(taskbar_hooks)
        )) {
        Wh_Log(L"Failed to hook TryMoveGroup");
        return FALSE;
    }

    Wh_Log(L"Taskbar Button Lock initialized");

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Taskbar Button Lock unloaded");
}
