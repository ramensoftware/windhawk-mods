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

Prevents pinned taskbar buttons from being rearranged, and keeps the other
buttons from being moved in front of them.

- Pinned buttons can't be moved, by dragging or with Alt+Shift+arrow keys.
- Other buttons can be rearranged among themselves, and moved past a pinned
  button toward the end of the taskbar, but not in front of a pinned button.
- An app pinned by dragging it to the taskbar is placed where it's dropped.

To rearrange the pinned buttons, disable the mod temporarily.

An app pinned while other apps are running can get its button after theirs,
for example when it's pinned from the Start menu or from its own taskbar
button. Unpinning a running app leaves its button among the pinned ones. In
both cases, drag the buttons of the apps that aren't pinned to the end of the
taskbar to keep the pinned buttons together.

A secondary taskbar that doesn't show the pinned apps ("Show my taskbar apps
on" set to one of the "taskbar where window is open" options) has no pinned
buttons to keep in place, so its buttons can be rearranged freely.

Only the Windows 11 taskbar is supported.

Co-authored by **m417z**
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <commctrl.h>

constexpr DWORD kTaskGroupFlagPinned = 1;

using CTaskGroup_GetFlags_t = DWORD(WINAPI*)(void* pThis);
CTaskGroup_GetFlags_t CTaskGroup_GetFlags;

using CTaskBtnGroup_GetGroup_t = void*(WINAPI*)(void* pThis);
CTaskBtnGroup_GetGroup_t CTaskBtnGroup_GetGroup;

using CTaskListWnd_GetButtonGroupCount_t = int(WINAPI*)(void* pThis);
CTaskListWnd_GetButtonGroupCount_t CTaskListWnd_GetButtonGroupCount;

using CTaskListWnd_ContainsPinnedItems_t = BOOL(WINAPI*)(void* pThis);
CTaskListWnd_ContainsPinnedItems_t CTaskListWnd_ContainsPinnedItems;

// The index, in pointers, of the button group array in CTaskListWnd's
// ITaskListUI part.
size_t g_buttonGroupsOffset;

// The group of the app that CTaskBand::InsertPinnedItem is pinning.
thread_local void* g_newPinTaskGroup;

bool IsTaskGroupPinned(void* taskGroup) {
    return CTaskGroup_GetFlags(taskGroup) & kTaskGroupFlagPinned;
}

// CTaskListWnd::GetButtonGroupCount returns DPA_GetPtrCount of the array
// member. Called with an array of pointers to the ints 0, 1, 2..., it returns
// the member's index instead.
bool InitButtonGroupsOffset() {
    constexpr int kSize = 256;
    int ints[kSize];
    int* intPtrs[kSize];
    for (int i = 0; i < kSize; i++) {
        ints[i] = i;
        intPtrs[i] = &ints[i];
    }

    int offset = CTaskListWnd_GetButtonGroupCount(intPtrs);
    if (offset <= 0 || offset >= kSize) {
        return false;
    }

    g_buttonGroupsOffset = offset;
    return true;
}

// A pinned button doesn't move, and another button doesn't pass a pinned one
// toward the start of the taskbar. `index` is the button's position after the
// move, as CTaskListWnd::TryMoveGroup takes it.
bool IsMoveAllowed(void* taskListUI, void* taskGroup, UINT index) {
    if (IsTaskGroupPinned(taskGroup)) {
        return false;
    }

    HDPA buttonGroups = (HDPA)((void**)taskListUI)[g_buttonGroupsOffset];
    if (!buttonGroups) {
        return true;
    }

    // The button's current position, found the way TryMoveGroup finds it.
    int count = DPA_GetPtrCount(buttonGroups);
    int from = -1;
    for (int i = 0; i < count; i++) {
        if (CTaskBtnGroup_GetGroup(DPA_FastGetPtr(buttonGroups, i)) ==
            taskGroup) {
            from = i;
            break;
        }
    }

    if (from == -1) {
        return true;
    }

    for (UINT i = index; i < (UINT)from; i++) {
        void* group = CTaskBtnGroup_GetGroup(DPA_FastGetPtr(buttonGroups, i));
        if (group && IsTaskGroupPinned(group)) {
            return false;
        }
    }

    return true;
}

// Called with the taskbar's ITaskListUI part when a button is dropped after
// a drag or rearranged with the keyboard, and when an app pinned by dragging
// it to the taskbar is moved to where it was dropped.
using CTaskListWnd_TryMoveGroup_t = bool(WINAPI*)(void* pThis,
                                                  void* taskGroup,
                                                  UINT index);
CTaskListWnd_TryMoveGroup_t CTaskListWnd_TryMoveGroup_Original;
bool WINAPI CTaskListWnd_TryMoveGroup_Hook(void* pThis,
                                           void* taskGroup,
                                           UINT index) {
    if (taskGroup != g_newPinTaskGroup &&
        CTaskListWnd_ContainsPinnedItems(pThis) &&
        !IsMoveAllowed(pThis, taskGroup, index)) {
        Wh_Log(L"Blocked a move to %u", index);
        return false;
    }

    return CTaskListWnd_TryMoveGroup_Original(pThis, taskGroup, index);
}

// Pins an app dropped on the taskbar, then moves its button to `index` with
// TryMoveGroup. Only a group that isn't pinned yet is let through, so the
// buttons that are already pinned stay locked.
using CTaskBand_InsertPinnedItem_t = HRESULT(WINAPI*)(void* pThis,
                                                      void* taskListUI,
                                                      void* dataObject,
                                                      void* taskGroup,
                                                      int index);
CTaskBand_InsertPinnedItem_t CTaskBand_InsertPinnedItem_Original;
HRESULT WINAPI CTaskBand_InsertPinnedItem_Hook(void* pThis,
                                               void* taskListUI,
                                               void* dataObject,
                                               void* taskGroup,
                                               int index) {
    void* prevNewPinTaskGroup = g_newPinTaskGroup;
    g_newPinTaskGroup =
        taskGroup && !IsTaskGroupPinned(taskGroup) ? taskGroup : nullptr;

    HRESULT ret = CTaskBand_InsertPinnedItem_Original(
        pThis, taskListUI, dataObject, taskGroup, index);

    g_newPinTaskGroup = prevNewPinTaskGroup;
    return ret;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    HMODULE taskbarModule =
        LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!taskbarModule) {
        Wh_Log(L"Failed to load taskbar.dll");
        return FALSE;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(public: virtual unsigned long __cdecl CTaskGroup::GetFlags(void)const )"},
            &CTaskGroup_GetFlags,
        },
        {
            {LR"(public: virtual struct ITaskGroup * __cdecl CTaskBtnGroup::GetGroup(void))"},
            &CTaskBtnGroup_GetGroup,
        },
        {
            {LR"(public: virtual int __cdecl CTaskListWnd::GetButtonGroupCount(void))"},
            &CTaskListWnd_GetButtonGroupCount,
        },
        {
            {LR"(public: virtual int __cdecl CTaskListWnd::ContainsPinnedItems(void))"},
            &CTaskListWnd_ContainsPinnedItems,
        },
        {
            {LR"(public: virtual bool __cdecl CTaskListWnd::TryMoveGroup(struct ITaskGroup *,unsigned int))"},
            &CTaskListWnd_TryMoveGroup_Original,
            CTaskListWnd_TryMoveGroup_Hook,
        },
        {
            {LR"(public: virtual long __cdecl CTaskBand::InsertPinnedItem(struct ITaskListUI *,struct IDataObject *,struct ITaskGroup *,int))"},
            &CTaskBand_InsertPinnedItem_Original,
            CTaskBand_InsertPinnedItem_Hook,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(taskbarModule, taskbarDllHooks,
                                    ARRAYSIZE(taskbarDllHooks))) {
        Wh_Log(L"Failed to hook taskbar.dll");
        return FALSE;
    }

    if (!InitButtonGroupsOffset()) {
        Wh_Log(L"Failed to find the button group array");
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L">");
}
