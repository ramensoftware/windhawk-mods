// ==WindhawkMod==
// @id              always-on-top-for-windows
// @name            Always on top for Windows
// @description     A Linux-like Always on Top option in the window right-click and Alt+Space menu to pin any window on Windows 10 & 11. Keeps TGIsland above pinned windows when TGIsland is in Always on Top mode.
// @version         1.0.0
// @author          Tejash
// @github          https://github.com/Tejash2649
// @include         *
// @compilerOptions -luser32
// @license         Apache-2.0
// ==/WindhawkMod==

// Copyright (c) 2026 Tejash (https://github.com/Tejash2649)
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at http://www.apache.org/licenses/LICENSE-2.0

// ==WindhawkModReadme==
/*
# Always on top for Windows

A Linux-like (GNOME / KDE / XFCE) **"Always on Top"** toggle integrated directly into the native Windows 10 & Windows 11 window right-click menu (`Restore`, `Move`, `Size`, `Minimize`, `Maximize`, `Close`), which allows you to pin or unpin any window above others with a single click.

## How to Use
- **Right-click** any window's title bar (or top-left window icon), or press **`Alt + Space`**, or **`Shift + Right-click`** a taskbar button.
- Click **"Always on Top"** (or press **`T`** while the menu is open) to pin or unpin the window.
- A native checkmark appears next to **"Always on Top"** whenever the window is pinned above other windows.

## Features
- **Works on both Windows 10 & Windows 11** (light mode & dark mode, 32-bit & 64-bit apps).
- **Works on normal and maximized windows** across classic Win32 apps, File Explorer, Notepad, Windows Terminal, Chrome/Edge/Brave, Electron/VS Code, and UWP frames.
- **Zero background polling or overlays:** Uses lightweight native Win32 menu hooks and cleanly removes its menu entry when the mod is disabled.
- **TGIsland compatibility:** If [TGIsland](https://github.com/ramensoftware/windhawk-mods/pull/8448) (`Windhawk.TGIslandHud`, when installed) is visible and topmost on the same monitor as a window pinned by this mod, it stays above that pinned window asynchronously without affecting any other topmost windows. If TGIsland is hidden (Desktop-only mode) or not installed, nothing happens.
- **Customizable:** Change the menu label or where **"Always on Top"** appears in the menu via Mod Settings.

> **Note:** Windows running as Administrator can only be pinned from their own title bar menu when Windhawk is installed normally (service mode), or from the taskbar if Windhawk/Explorer permissions match.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- menuLabel: "Always on &Top"
  $name: Menu item text
  $description: >-
    Text displayed in the window right-click / Alt+Space system menu.
    Put "&" before a letter to assign its Alt+Space keyboard shortcut (for example "T" in "Always on &Top").
- menuPosition: belowMaximize
  $name: Menu position
  $description: Where to insert "Always on Top" inside the window system menu.
  $options:
  - belowMaximize: Below Maximize (Linux style)
  - aboveClose: Above Close (separate section)
  - top: Top of menu
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>

#include <algorithm>
#include <string>
#include <vector>

namespace {

// Custom system menu command ID: must be < 0xF000 and have low 4 bits == 0.
// Distinct from always-on-top's 0xEFE0 to avoid command-ID collisions.
constexpr UINT kCmdAlwaysOnTop = 0xEFA0;
constexpr ULONG_PTR kAlwaysOnTopTag = 0x4C414F54;  // 'LAOT'
constexpr ULONG_PTR kSeparatorTag = 0x4C414F53;    // 'LAOS'

enum class MenuPosition {
    BelowMaximize,
    AboveClose,
    Top,
};

struct Settings {
    std::wstring menuLabel = L"Always on &Top";
    MenuPosition menuPosition = MenuPosition::BelowMaximize;
};

struct TrackedMenu {
    HWND hwnd;
    HMENU hMenu;
};

SRWLOCK g_settingsLock = SRWLOCK_INIT;
Settings g_settings;

SRWLOCK g_menusLock = SRWLOCK_INIT;
std::vector<TrackedMenu> g_trackedMenus;

SRWLOCK g_pinnedLock = SRWLOCK_INIT;
std::vector<HWND> g_pinnedWindows;

thread_local int g_trackPopupDepth = 0;

struct DepthGuard {
    int& depth;
    explicit DepthGuard(int& d) : depth(d) { ++depth; }
    ~DepthGuard() { --depth; }
};

using GetSystemMenu_t = decltype(&GetSystemMenu);
using TrackPopupMenu_t = decltype(&TrackPopupMenu);
using TrackPopupMenuEx_t = decltype(&TrackPopupMenuEx);
using DefWindowProcW_t = decltype(&DefWindowProcW);
using DefWindowProcA_t = decltype(&DefWindowProcA);
using DefDlgProcW_t = decltype(&DefDlgProcW);
using DefDlgProcA_t = decltype(&DefDlgProcA);
using DefFrameProcW_t = decltype(&DefFrameProcW);
using DefFrameProcA_t = decltype(&DefFrameProcA);
using DefMDIChildProcW_t = decltype(&DefMDIChildProcW);
using DefMDIChildProcA_t = decltype(&DefMDIChildProcA);
using DispatchMessageW_t = decltype(&DispatchMessageW);
using DispatchMessageA_t = decltype(&DispatchMessageA);

GetSystemMenu_t GetSystemMenu_Original = nullptr;
TrackPopupMenu_t TrackPopupMenu_Original = nullptr;
TrackPopupMenuEx_t TrackPopupMenuEx_Original = nullptr;
DefWindowProcW_t DefWindowProcW_Original = nullptr;
DefWindowProcA_t DefWindowProcA_Original = nullptr;
DefDlgProcW_t DefDlgProcW_Original = nullptr;
DefDlgProcA_t DefDlgProcA_Original = nullptr;
DefFrameProcW_t DefFrameProcW_Original = nullptr;
DefFrameProcA_t DefFrameProcA_Original = nullptr;
DefMDIChildProcW_t DefMDIChildProcW_Original = nullptr;
DefMDIChildProcA_t DefMDIChildProcA_Original = nullptr;
DispatchMessageW_t DispatchMessageW_Original = nullptr;
DispatchMessageA_t DispatchMessageA_Original = nullptr;

bool IsWin32kBlocked() {
    PROCESS_MITIGATION_SYSTEM_CALL_DISABLE_POLICY policy{};
    return GetProcessMitigationPolicy(GetCurrentProcess(),
                                      ProcessSystemCallDisablePolicy,
                                      &policy, sizeof(policy)) &&
           policy.DisallowWin32kSystemCalls != 0;
}

Settings GetSettingsCopy() {
    AcquireSRWLockShared(&g_settingsLock);
    Settings copy = g_settings;
    ReleaseSRWLockShared(&g_settingsLock);
    return copy;
}

void LoadSettings() {
    Settings next;

    auto label = WindhawkUtils::StringSetting::make(L"menuLabel");
    next.menuLabel = *label.get() ? label.get() : L"Always on &Top";

    auto pos = WindhawkUtils::StringSetting::make(L"menuPosition");
    next.menuPosition = MenuPosition::BelowMaximize;
    if (wcscmp(pos, L"aboveClose") == 0) {
        next.menuPosition = MenuPosition::AboveClose;
    } else if (wcscmp(pos, L"top") == 0) {
        next.menuPosition = MenuPosition::Top;
    }

    AcquireSRWLockExclusive(&g_settingsLock);
    g_settings = std::move(next);
    ReleaseSRWLockExclusive(&g_settingsLock);
}

HWND ResolveTargetWindow(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd)) {
        return nullptr;
    }
    if (GetWindowLongPtrW(hWnd, GWL_EXSTYLE) & WS_EX_MDICHILD) {
        return nullptr;
    }
    if (GetWindowLongPtrW(hWnd, GWL_STYLE) & WS_CHILD) {
        HWND root = GetAncestor(hWnd, GA_ROOT);
        if (root && IsWindow(root)) {
            return root;
        }
    }
    return hWnd;
}

bool IsEligibleWindow(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd)) {
        return false;
    }
    LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_STYLE);
    if (style & WS_CHILD) {
        return false;
    }
    LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_MDICHILD) {
        return false;
    }

    WCHAR cls[64] = {};
    if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) > 0) {
        if (wcscmp(cls, L"Progman") == 0 ||
            wcscmp(cls, L"WorkerW") == 0 ||
            wcscmp(cls, L"Shell_TrayWnd") == 0 ||
            wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            wcscmp(cls, L"#32768") == 0 ||
            wcscmp(cls, L"tooltips_class32") == 0) {
            return false;
        }
    }
    return true;
}

int FindMenuItemPosById(HMENU hMenu, UINT id) {
    int count = GetMenuItemCount(hMenu);
    for (int i = 0; i < count; ++i) {
        MENUITEMINFOW info{};
        info.cbSize = sizeof(info);
        info.fMask = MIIM_ID | MIIM_FTYPE;
        if (GetMenuItemInfoW(hMenu, static_cast<UINT>(i), TRUE, &info) &&
            !(info.fType & MFT_SEPARATOR) &&
            info.wID == id) {
            return i;
        }
    }
    return -1;
}

int FindOurMenuItemPos(HMENU hMenu) {
    int count = GetMenuItemCount(hMenu);
    for (int i = 0; i < count; ++i) {
        MENUITEMINFOW info{};
        info.cbSize = sizeof(info);
        info.fMask = MIIM_ID | MIIM_DATA;
        if (GetMenuItemInfoW(hMenu, static_cast<UINT>(i), TRUE, &info) &&
            info.wID == kCmdAlwaysOnTop &&
            info.dwItemData == kAlwaysOnTopTag) {
            return i;
        }
    }
    return -1;
}

bool IsSeparatorAtPos(HMENU hMenu, int pos, bool requireOurTag) {
    if (pos < 0 || pos >= GetMenuItemCount(hMenu)) {
        return false;
    }
    MENUITEMINFOW info{};
    info.cbSize = sizeof(info);
    info.fMask = MIIM_FTYPE | MIIM_DATA;
    if (!GetMenuItemInfoW(hMenu, static_cast<UINT>(pos), TRUE, &info)) {
        return false;
    }
    if (!(info.fType & MFT_SEPARATOR)) {
        return false;
    }
    return !requireOurTag || info.dwItemData == kSeparatorTag;
}

bool LooksLikeSystemMenu(HMENU hMenu) {
    if (!hMenu || !IsMenu(hMenu)) {
        return false;
    }
    return GetMenuState(hMenu, SC_CLOSE, MF_BYCOMMAND) != static_cast<UINT>(-1) &&
           GetMenuState(hMenu, SC_MOVE, MF_BYCOMMAND) != static_cast<UINT>(-1);
}

void RecordTrackedMenu(HWND hWnd, HMENU hMenu) {
    AcquireSRWLockExclusive(&g_menusLock);
    g_trackedMenus.erase(
        std::remove_if(g_trackedMenus.begin(), g_trackedMenus.end(),
                       [](const TrackedMenu& m) {
                           return !IsWindow(m.hwnd) || !IsMenu(m.hMenu);
                       }),
        g_trackedMenus.end());

    for (auto& entry : g_trackedMenus) {
        if (entry.hMenu == hMenu) {
            entry.hwnd = hWnd;
            ReleaseSRWLockExclusive(&g_menusLock);
            return;
        }
    }
    g_trackedMenus.push_back({hWnd, hMenu});
    ReleaseSRWLockExclusive(&g_menusLock);
}

void UntrackWindow(HWND hWnd) {
    AcquireSRWLockExclusive(&g_menusLock);
    g_trackedMenus.erase(
        std::remove_if(g_trackedMenus.begin(), g_trackedMenus.end(),
                       [hWnd](const TrackedMenu& m) {
                           return m.hwnd == hWnd || !IsWindow(m.hwnd) || !IsMenu(m.hMenu);
                       }),
        g_trackedMenus.end());
    ReleaseSRWLockExclusive(&g_menusLock);
}

HWND LookupTrackedWindowForMenu(HMENU hMenu) {
    HWND result = nullptr;
    AcquireSRWLockShared(&g_menusLock);
    for (const auto& entry : g_trackedMenus) {
        if (entry.hMenu == hMenu && IsWindow(entry.hwnd)) {
            result = entry.hwnd;
            break;
        }
    }
    ReleaseSRWLockShared(&g_menusLock);
    return result;
}

HMENU LookupTrackedMenuForWindow(HWND hWnd) {
    HMENU result = nullptr;
    AcquireSRWLockShared(&g_menusLock);
    for (const auto& entry : g_trackedMenus) {
        if (entry.hwnd == hWnd && IsMenu(entry.hMenu)) {
            result = entry.hMenu;
            break;
        }
    }
    ReleaseSRWLockShared(&g_menusLock);
    return result;
}

void EnsureSystemMenuItem(HWND hWnd, HMENU hMenu) {
    if (!hWnd || !hMenu || !IsWindow(hWnd) || !IsMenu(hMenu)) {
        return;
    }
    if (!IsEligibleWindow(hWnd)) {
        return;
    }

    Settings s = GetSettingsCopy();
    const bool isTopmost = (GetWindowLongPtrW(hWnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    const UINT desiredState = isTopmost ? MFS_CHECKED : MFS_UNCHECKED;

    MENUITEMINFOW existing{};
    existing.cbSize = sizeof(existing);
    existing.fMask = MIIM_DATA | MIIM_STATE;
    if (GetMenuItemInfoW(hMenu, kCmdAlwaysOnTop, FALSE, &existing)) {
        if (existing.dwItemData != kAlwaysOnTopTag) {
            return;
        }
        MENUITEMINFOW update{};
        update.cbSize = sizeof(update);
        update.fMask = MIIM_STATE | MIIM_STRING;
        update.fState = desiredState;
        update.dwTypeData = const_cast<LPWSTR>(s.menuLabel.c_str());
        SetMenuItemInfoW(hMenu, kCmdAlwaysOnTop, FALSE, &update);
        RecordTrackedMenu(hWnd, hMenu);
        return;
    }

    int insertPos = GetMenuItemCount(hMenu);
    if (insertPos < 0) {
        return;
    }
    bool insertTrailingSep = false;

    const int itemCountBefore = GetMenuItemCount(hMenu);
    const int closePos = FindMenuItemPosById(hMenu, SC_CLOSE);
    switch (s.menuPosition) {
        case MenuPosition::Top:
            insertPos = 0;
            insertTrailingSep = (itemCountBefore > 0);
            break;

        case MenuPosition::AboveClose:
            if (closePos >= 0) {
                insertPos = closePos;
                insertTrailingSep = true;
            }
            break;

        case MenuPosition::BelowMaximize:
        default:
            if (closePos > 0 && IsSeparatorAtPos(hMenu, closePos - 1, false)) {
                insertPos = closePos - 1;
            } else if (closePos >= 0) {
                insertPos = closePos;
            }
            break;
    }

    MENUITEMINFOW item{};
    item.cbSize = sizeof(item);
    item.fMask = MIIM_ID | MIIM_STATE | MIIM_STRING | MIIM_DATA;
    item.wID = kCmdAlwaysOnTop;
    item.fState = desiredState;
    item.dwTypeData = const_cast<LPWSTR>(s.menuLabel.c_str());
    item.dwItemData = kAlwaysOnTopTag;

    if (!InsertMenuItemW(hMenu, static_cast<UINT>(insertPos), TRUE, &item)) {
        return;
    }

    if (insertTrailingSep) {
        MENUITEMINFOW sep{};
        sep.cbSize = sizeof(sep);
        sep.fMask = MIIM_FTYPE | MIIM_DATA;
        sep.fType = MFT_SEPARATOR;
        sep.dwItemData = kSeparatorTag;
        InsertMenuItemW(hMenu, static_cast<UINT>(insertPos + 1), TRUE, &sep);
    }

    RecordTrackedMenu(hWnd, hMenu);
}

void TrackPinnedWindow(HWND hWnd, bool pinned) {
    AcquireSRWLockExclusive(&g_pinnedLock);
    g_pinnedWindows.erase(
        std::remove_if(g_pinnedWindows.begin(), g_pinnedWindows.end(),
                       [hWnd](HWND w) { return w == hWnd || !IsWindow(w); }),
        g_pinnedWindows.end());
    if (pinned && IsWindow(hWnd)) {
        g_pinnedWindows.push_back(hWnd);
    }
    ReleaseSRWLockExclusive(&g_pinnedLock);
}

bool IsPinnedByUs(HWND hWnd) {
    if (!hWnd) {
        return false;
    }
    bool found = false;
    AcquireSRWLockShared(&g_pinnedLock);
    for (HWND w : g_pinnedWindows) {
        if (w == hWnd) {
            found = true;
            break;
        }
    }
    ReleaseSRWLockShared(&g_pinnedLock);
    return found;
}

void ClearPinnedWindows() {
    AcquireSRWLockExclusive(&g_pinnedLock);
    g_pinnedWindows.clear();
    ReleaseSRWLockExclusive(&g_pinnedLock);
}

void RemoveAllInjectedMenuItems() {
    std::vector<TrackedMenu> snapshot;
    AcquireSRWLockExclusive(&g_menusLock);
    snapshot.swap(g_trackedMenus);
    ReleaseSRWLockExclusive(&g_menusLock);

    for (const auto& entry : snapshot) {
        if (!IsWindow(entry.hwnd) || !IsMenu(entry.hMenu)) {
            continue;
        }
        int pos = FindOurMenuItemPos(entry.hMenu);
        if (pos >= 0) {
            if (IsSeparatorAtPos(entry.hMenu, pos + 1, true)) {
                DeleteMenu(entry.hMenu, static_cast<UINT>(pos + 1), MF_BYPOSITION);
            }
            DeleteMenu(entry.hMenu, static_cast<UINT>(pos), MF_BYPOSITION);
        }
    }
}

bool IsOurCommandForWindow(HWND target) {
    if (!target) {
        return false;
    }
    HMENU menu = LookupTrackedMenuForWindow(target);
    return menu && FindOurMenuItemPos(menu) >= 0;
}

bool IsTgIslandWindow(HWND hWnd) {
    if (!hWnd) {
        return false;
    }
    WCHAR cls[64] = {};
    if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) == 0) {
        return false;
    }
    return wcscmp(cls, L"Windhawk.TGIslandHud") == 0 ||
           wcscmp(cls, L"Windhawk.TGIslandMenu") == 0;
}

bool IsWindowAbove(HWND candidateAbove, HWND targetBelow) {
    if (!candidateAbove || !targetBelow || candidateAbove == targetBelow) {
        return true;
    }
    HWND cur = targetBelow;
    for (int steps = 0; steps < 256; ++steps) {
        cur = GetWindow(cur, GW_HWNDPREV);
        if (!cur) {
            return false;
        }
        if (cur == candidateAbove) {
            return true;
        }
    }
    return false;
}

void KeepTgIslandAbovePinnedWindow(HWND pinnedHwnd) {
    if (!pinnedHwnd || !IsWindow(pinnedHwnd) || IsTgIslandWindow(pinnedHwnd)) {
        return;
    }
    if ((GetWindowLongPtrW(pinnedHwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) == 0) {
        return;
    }

    HWND tgHud = FindWindowW(L"Windhawk.TGIslandHud", L"TGIsland");
    if (!tgHud || !IsWindow(tgHud) || !IsWindowVisible(tgHud)) {
        return;
    }
    if ((GetWindowLongPtrW(tgHud, GWL_EXSTYLE) & WS_EX_TOPMOST) == 0) {
        return;
    }
    // Only keep TGIsland above pinnedHwnd if TGIsland is on the same monitor
    // (where Desktop-only mode hides TGIsland behind visible app windows).
    if (MonitorFromWindow(tgHud, MONITOR_DEFAULTTONEAREST) !=
        MonitorFromWindow(pinnedHwnd, MONITOR_DEFAULTTONEAREST)) {
        return;
    }

    constexpr UINT kRaiseFlags =
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_ASYNCWINDOWPOS;

    if (!IsWindowAbove(tgHud, pinnedHwnd)) {
        SetWindowPos(tgHud, HWND_TOPMOST, 0, 0, 0, 0, kRaiseFlags);
    }

    HWND tgMenu = FindWindowW(L"Windhawk.TGIslandMenu", L"TGIslandMenu");
    if (tgMenu && IsWindow(tgMenu) && IsWindowVisible(tgMenu) &&
        !IsWindowAbove(tgMenu, tgHud)) {
        SetWindowPos(tgMenu, HWND_TOPMOST, 0, 0, 0, 0, kRaiseFlags);
    }
}

bool ToggleAlwaysOnTop(HWND hWnd) {
    if (!IsEligibleWindow(hWnd)) {
        return false;
    }
    const bool currentlyTopmost = (GetWindowLongPtrW(hWnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    const HWND insertAfter = currentlyTopmost ? HWND_NOTOPMOST : HWND_TOPMOST;
    if (!SetWindowPos(hWnd, insertAfter, 0, 0, 0, 0,
                      SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE)) {
        return false;
    }

    if (currentlyTopmost) {
        TrackPinnedWindow(hWnd, false);
    } else {
        TrackPinnedWindow(hWnd, true);
        KeepTgIslandAbovePinnedWindow(hWnd);
    }

    HMENU trackedMenu = LookupTrackedMenuForWindow(hWnd);
    if (trackedMenu) {
        EnsureSystemMenuItem(hWnd, trackedMenu);
    }
    return true;
}

void PrepareSystemMenuForWindow(HWND hWnd) {
    HWND target = ResolveTargetWindow(hWnd);
    if (!IsEligibleWindow(target)) {
        return;
    }
    if (!(GetWindowLongPtrW(target, GWL_STYLE) & WS_SYSMENU)) {
        return;
    }
    HMENU hMenu = GetSystemMenu_Original(target, FALSE);
    if (hMenu) {
        EnsureSystemMenuItem(target, hMenu);
    }
}

bool HandleSystemMenuMessage(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT* outResult) {
    if (uMsg == WM_INITMENUPOPUP && HIWORD(lParam) == TRUE) {
        HWND target = ResolveTargetWindow(hWnd);
        if (IsEligibleWindow(target)) {
            EnsureSystemMenuItem(target, reinterpret_cast<HMENU>(wParam));
        }
    } else if (uMsg == WM_SYSCOMMAND && (wParam & 0xFFF0) == kCmdAlwaysOnTop) {
        HWND target = ResolveTargetWindow(hWnd);
        if (IsEligibleWindow(target) && IsOurCommandForWindow(target)) {
            ToggleAlwaysOnTop(target);
            *outResult = 0;
            return true;
        }
    } else if (uMsg == WM_NCDESTROY && !(GetWindowLongPtrW(hWnd, GWL_STYLE) & WS_CHILD)) {
        TrackPinnedWindow(hWnd, false);
        UntrackWindow(hWnd);
    } else if ((uMsg == WM_WINDOWPOSCHANGED && lParam &&
                !(reinterpret_cast<const WINDOWPOS*>(lParam)->flags & SWP_NOZORDER)) ||
               (uMsg == WM_ACTIVATE && LOWORD(wParam) != WA_INACTIVE) ||
               (uMsg == WM_NCACTIVATE && wParam == TRUE)) {
        if ((GetWindowLongPtrW(hWnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0 &&
            IsPinnedByUs(hWnd) &&
            IsEligibleWindow(hWnd)) {
            KeepTgIslandAbovePinnedWindow(hWnd);
        }
    }
    return false;
}

// ======================= Hooks =======================

HMENU WINAPI GetSystemMenu_Hook(HWND hWnd, BOOL bRevert) {
    if (bRevert) {
        UntrackWindow(hWnd);
        return GetSystemMenu_Original(hWnd, TRUE);
    }

    HMENU hMenu = GetSystemMenu_Original(hWnd, FALSE);
    if (hMenu && IsEligibleWindow(hWnd)) {
        RecordTrackedMenu(hWnd, hMenu);
    }
    return hMenu;
}

HWND PrepareTrackedPopupTarget(HMENU hMenu, HWND hWnd) {
    HWND tracked = LookupTrackedWindowForMenu(hMenu);
    if (tracked) {
        EnsureSystemMenuItem(tracked, hMenu);
        return tracked;
    }
    HWND target = ResolveTargetWindow(hWnd);
    if (target && IsEligibleWindow(target) && LooksLikeSystemMenu(hMenu)) {
        EnsureSystemMenuItem(target, hMenu);
        return target;
    }
    return nullptr;
}

BOOL HandleTrackedPopupReturn(HMENU hMenu, HWND target, UINT uFlags, BOOL result) {
    if (g_trackPopupDepth == 1 &&
        target &&
        (uFlags & TPM_RETURNCMD) &&
        result != 0 &&
        (static_cast<UINT>(result) & 0xFFF0) == kCmdAlwaysOnTop &&
        FindOurMenuItemPos(hMenu) >= 0) {
        ToggleAlwaysOnTop(target);
        return 0;
    }
    return result;
}

BOOL WINAPI TrackPopupMenu_Hook(HMENU hMenu,
                                UINT uFlags,
                                int x,
                                int y,
                                int nReserved,
                                HWND hWnd,
                                CONST RECT* prcRect) {
    DepthGuard guard(g_trackPopupDepth);
    HWND target = (g_trackPopupDepth == 1) ? PrepareTrackedPopupTarget(hMenu, hWnd) : nullptr;
    BOOL result = TrackPopupMenu_Original(hMenu, uFlags, x, y, nReserved, hWnd, prcRect);
    return HandleTrackedPopupReturn(hMenu, target, uFlags, result);
}

BOOL WINAPI TrackPopupMenuEx_Hook(HMENU hMenu,
                                  UINT uFlags,
                                  int x,
                                  int y,
                                  HWND hWnd,
                                  LPTPMPARAMS lptpm) {
    DepthGuard guard(g_trackPopupDepth);
    HWND target = (g_trackPopupDepth == 1) ? PrepareTrackedPopupTarget(hMenu, hWnd) : nullptr;
    BOOL result = TrackPopupMenuEx_Original(hMenu, uFlags, x, y, hWnd, lptpm);
    return HandleTrackedPopupReturn(hMenu, target, uFlags, result);
}

template <auto& OriginalFn>
LRESULT WINAPI DefProc4_Hook(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    LRESULT res = 0;
    if (HandleSystemMenuMessage(hWnd, uMsg, wParam, lParam, &res)) {
        return res;
    }
    return OriginalFn(hWnd, uMsg, wParam, lParam);
}

template <auto& OriginalFn>
LRESULT WINAPI DefFrameProc_Hook(HWND hWnd,
                                 HWND hWndMDIClient,
                                 UINT uMsg,
                                 WPARAM wParam,
                                 LPARAM lParam) {
    LRESULT res = 0;
    if (HandleSystemMenuMessage(hWnd, uMsg, wParam, lParam, &res)) {
        return res;
    }
    return OriginalFn(hWnd, hWndMDIClient, uMsg, wParam, lParam);
}

template <auto& OriginalFn>
LRESULT WINAPI DispatchMessage_Hook(const MSG* lpMsg) {
    if (lpMsg && lpMsg->hwnd) {
        switch (lpMsg->message) {
            case WM_SYSCOMMAND:
                if ((lpMsg->wParam & 0xFFF0) == kCmdAlwaysOnTop) {
                    HWND target = ResolveTargetWindow(lpMsg->hwnd);
                    if (IsEligibleWindow(target) && IsOurCommandForWindow(target)) {
                        ToggleAlwaysOnTop(target);
                        return 0;
                    }
                }
                break;

            case WM_NCRBUTTONUP:
                if (lpMsg->wParam == HTCAPTION || lpMsg->wParam == HTSYSMENU) {
                    PrepareSystemMenuForWindow(lpMsg->hwnd);
                }
                break;

            case WM_NCLBUTTONDOWN:
                if (lpMsg->wParam == HTSYSMENU) {
                    PrepareSystemMenuForWindow(lpMsg->hwnd);
                }
                break;

            case WM_SYSKEYDOWN:
                if (lpMsg->wParam == VK_SPACE && (GetKeyState(VK_MENU) & 0x8000)) {
                    PrepareSystemMenuForWindow(lpMsg->hwnd);
                }
                break;
        }
    }
    return OriginalFn(lpMsg);
}

}  // namespace

BOOL Wh_ModInit() {
    if (IsWin32kBlocked()) {
        return FALSE;
    }

    LoadSettings();

    if (!WindhawkUtils::SetFunctionHook(GetSystemMenu, GetSystemMenu_Hook, &GetSystemMenu_Original) ||
        !WindhawkUtils::SetFunctionHook(TrackPopupMenu, TrackPopupMenu_Hook, &TrackPopupMenu_Original) ||
        !WindhawkUtils::SetFunctionHook(TrackPopupMenuEx, TrackPopupMenuEx_Hook, &TrackPopupMenuEx_Original) ||
        !WindhawkUtils::SetFunctionHook(DefWindowProcW, DefProc4_Hook<DefWindowProcW_Original>, &DefWindowProcW_Original) ||
        !WindhawkUtils::SetFunctionHook(DefWindowProcA, DefProc4_Hook<DefWindowProcA_Original>, &DefWindowProcA_Original) ||
        !WindhawkUtils::SetFunctionHook(DefDlgProcW, DefProc4_Hook<DefDlgProcW_Original>, &DefDlgProcW_Original) ||
        !WindhawkUtils::SetFunctionHook(DefDlgProcA, DefProc4_Hook<DefDlgProcA_Original>, &DefDlgProcA_Original) ||
        !WindhawkUtils::SetFunctionHook(DefFrameProcW, DefFrameProc_Hook<DefFrameProcW_Original>, &DefFrameProcW_Original) ||
        !WindhawkUtils::SetFunctionHook(DefFrameProcA, DefFrameProc_Hook<DefFrameProcA_Original>, &DefFrameProcA_Original) ||
        !WindhawkUtils::SetFunctionHook(DefMDIChildProcW, DefProc4_Hook<DefMDIChildProcW_Original>, &DefMDIChildProcW_Original) ||
        !WindhawkUtils::SetFunctionHook(DefMDIChildProcA, DefProc4_Hook<DefMDIChildProcA_Original>, &DefMDIChildProcA_Original) ||
        !WindhawkUtils::SetFunctionHook(DispatchMessageW, DispatchMessage_Hook<DispatchMessageW_Original>, &DispatchMessageW_Original) ||
        !WindhawkUtils::SetFunctionHook(DispatchMessageA, DispatchMessage_Hook<DispatchMessageA_Original>, &DispatchMessageA_Original)) {
        Wh_Log(L"Failed to hook one or more user32 functions");
        return FALSE;
    }

    Wh_Log(L"Initialized always-on-top-for-windows");
    return TRUE;
}

void Wh_ModUninit() {
    RemoveAllInjectedMenuItems();
    ClearPinnedWindows();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    RemoveAllInjectedMenuItems();
}
