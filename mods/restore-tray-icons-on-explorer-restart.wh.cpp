// ==WindhawkMod==
// @id              restore-tray-icons-on-explorer-restart
// @name            Restore Tray Icons on Explorer Restart
// @name:zh-CN      资源管理器重启后恢复托盘图标
// @description     Automatically restores missing system tray icons when explorer.exe restarts without restarting your apps.
// @description:zh-CN 当 explorer.exe 重启时，在不重启软件的情况下自动恢复消失的系统托盘图标。
// @version         1.0.0
// @author          yzqb
// @github          https://github.com/yzqb
// @license         MIT
// @compilerOptions -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Restore Tray Icons on Explorer Restart

Automatically restores system tray icons for apps that do not handle Windows'
`TaskbarCreated` message when `explorer.exe` restarts — without closing or
restarting those apps.

## How to use

1. Open the **Advanced** tab of this mod.
2. Add the target app's executable name (e.g. `nearby_share.exe`) to **Custom
   process inclusion list** and click **Save**.
3. Restart that app once so this mod can record its tray icon; after that, its
   tray icon will automatically come back whenever `explorer.exe` restarts.

---

# 资源管理器重启后恢复托盘图标

当 `explorer.exe` 重启时，自动为未监听 `TaskbarCreated` 消息的软件原地恢复消失的系统托盘图标，无需关闭或重启软件。

## 使用方法

1. 打开本插件的 **高级** 选项卡。
2. 在 **自定义进程包含列表** 中添加需要修复的程序名（例如 `nearby_share.exe`），点击 **保存**。
3. 首次启用后重启一次该程序以记录其托盘图标，此后每次资源管理器重启都会自动恢复图标。
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <shellapi.h>

#include <atomic>
#include <cstddef>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

namespace {

constexpr UINT kMsgStop = WM_APP + 1;
constexpr UINT_PTR kReplayTimerId = 1;
constexpr DWORD kInitialReplayDelayMs = 1000;
constexpr DWORD kRetryReplayDelayMs = 1500;
constexpr int kMaxReplayRetries = 3;
constexpr wchar_t kListenerWindowClass[] = L"WindhawkRestoreTrayIconsListener";

struct IconKey {
    bool useGuid = false;
    GUID guid{};
    HWND hwnd = nullptr;
    UINT id = 0;

    bool operator==(const IconKey& other) const {
        if (useGuid != other.useGuid) {
            return false;
        }
        if (useGuid) {
            return IsEqualGUID(guid, other.guid) != FALSE;
        }
        return hwnd == other.hwnd && id == other.id;
    }
};

struct StoredIcon {
    IconKey key;
    HWND hwnd = nullptr;
    UINT id = 0;
    bool hasGuid = false;
    GUID guid{};
    bool hasCallback = false;
    UINT callbackMessage = 0;
    HICON icon = nullptr;
    bool hasTip = false;
    std::wstring tip;
    bool hasState = false;
    DWORD state = 0;
    DWORD stateMask = 0;
    bool showTip = false;
    bool hasVersion = false;
    UINT version = 0;
    ULONGLONG lastNativeAddTick = 0;
    ULONGLONG lastRestoredBroadcastTick = 0;
};

struct ReplayEntry {
    IconKey key;
    NOTIFYICONDATAW addData{};
    bool hasVersion = false;
    UINT version = 0;
    HICON ownedIcon = nullptr;
};

struct HookReentrancyGuard {
    bool entered = false;

    explicit HookReentrancyGuard(bool& flag) : flag_(flag) {
        if (!flag_) {
            flag_ = true;
            entered = true;
        }
    }

    ~HookReentrancyGuard() {
        if (entered) {
            flag_ = false;
        }
    }

    bool& flag_;
};

thread_local bool g_inNotifyIconHook = false;

std::mutex g_iconsMutex;
std::vector<StoredIcon> g_icons;

std::atomic<ULONGLONG> g_lastTaskbarCreatedTick{0};
int g_replayRetriesRemaining = 0;

HANDLE g_listenerThread = nullptr;
std::atomic<HWND> g_listenerHwnd{nullptr};
std::atomic<bool> g_stopping{false};
UINT g_taskbarCreatedMsg = 0;

using Shell_NotifyIconW_t = decltype(&Shell_NotifyIconW);
Shell_NotifyIconW_t Shell_NotifyIconW_orig = nullptr;

using Shell_NotifyIconA_t = decltype(&Shell_NotifyIconA);
Shell_NotifyIconA_t Shell_NotifyIconA_orig = nullptr;

constexpr size_t kGuidEndOffsetW =
    offsetof(NOTIFYICONDATAW, guidItem) + sizeof(GUID);
constexpr size_t kGuidEndOffsetA =
    offsetof(NOTIFYICONDATAA, guidItem) + sizeof(GUID);

std::wstring AnsiToWide(const char* str, size_t maxChars) {
    if (!str) {
        return L"";
    }
    size_t len = strnlen(str, maxChars);
    if (len == 0) {
        return L"";
    }
    int needed = MultiByteToWideChar(CP_ACP, 0, str, static_cast<int>(len), nullptr, 0);
    if (needed <= 0) {
        return L"";
    }
    std::wstring out(static_cast<size_t>(needed), L'\0');
    MultiByteToWideChar(CP_ACP, 0, str, static_cast<int>(len), out.data(), needed);
    return out;
}

std::wstring WideFromBuffer(const wchar_t* str, size_t maxChars) {
    if (!str) {
        return L"";
    }
    size_t len = wcsnlen(str, maxChars);
    return std::wstring(str, len);
}

void DestroyStoredIcon(StoredIcon& entry) {
    if (entry.icon) {
        DestroyIcon(entry.icon);
        entry.icon = nullptr;
    }
}

void ClearAllStoredIcons() {
    std::lock_guard<std::mutex> lock(g_iconsMutex);
    for (auto& entry : g_icons) {
        DestroyStoredIcon(entry);
    }
    g_icons.clear();
}

void RecordNotifyIcon(DWORD dwMessage,
                      BOOL callSucceeded,
                      HWND hwnd,
                      UINT id,
                      UINT flags,
                      UINT callbackMsg,
                      HICON hIcon,
                      bool hasTipField,
                      const std::wstring& tipText,
                      bool hasStateField,
                      DWORD state,
                      DWORD stateMask,
                      bool hasGuidField,
                      const GUID& guid,
                      bool hasVersionField,
                      UINT version) {
    if (!hwnd) {
        return;
    }

    IconKey key;
    if (hasGuidField && (flags & NIF_GUID)) {
        key.useGuid = true;
        key.guid = guid;
    } else {
        key.useGuid = false;
        key.hwnd = hwnd;
        key.id = id;
    }

    std::lock_guard<std::mutex> lock(g_iconsMutex);

    auto findIt = [&]() {
        for (auto it = g_icons.begin(); it != g_icons.end(); ++it) {
            if (it->key == key) {
                return it;
            }
        }
        return g_icons.end();
    };

    if (dwMessage == NIM_DELETE) {
        auto it = findIt();
        if (it != g_icons.end()) {
            DestroyStoredIcon(*it);
            g_icons.erase(it);
            Wh_Log(L"Removed tracked tray icon (hwnd=%p, id=%u)", hwnd, id);
        }
        return;
    }

    if (dwMessage == NIM_SETVERSION) {
        if (!hasVersionField) {
            return;
        }
        auto it = findIt();
        if (it != g_icons.end()) {
            it->hasVersion = true;
            it->version = version;
            Wh_Log(L"Recorded tray icon version %u (hwnd=%p, id=%u)", version, hwnd, id);
        }
        return;
    }

    if (dwMessage != NIM_ADD && dwMessage != NIM_MODIFY) {
        return;
    }

    auto it = findIt();
    if (dwMessage == NIM_ADD) {
        if (it != g_icons.end()) {
            if (callSucceeded) {
                DestroyStoredIcon(*it);
                *it = StoredIcon{};
            }
        } else {
            g_icons.emplace_back();
            it = g_icons.end() - 1;
        }
        it->key = key;
        it->hwnd = hwnd;
        it->id = id;
        it->hasGuid = key.useGuid;
        if (key.useGuid) {
            it->guid = guid;
        }
        if (callSucceeded) {
            it->lastNativeAddTick = GetTickCount64();
        }
    } else {
        if (it == g_icons.end()) {
            g_icons.emplace_back();
            it = g_icons.end() - 1;
            it->key = key;
            it->hwnd = hwnd;
            it->id = id;
            it->hasGuid = key.useGuid;
            if (key.useGuid) {
                it->guid = guid;
            }
        } else {
            it->hwnd = hwnd;
            it->id = id;
        }
    }

    if (flags & NIF_MESSAGE) {
        it->hasCallback = true;
        it->callbackMessage = callbackMsg;
    }
    if (flags & NIF_ICON) {
        HICON copied = hIcon ? CopyIcon(hIcon) : nullptr;
        if (it->icon) {
            DestroyIcon(it->icon);
        }
        it->icon = copied;
    }
    if ((flags & NIF_TIP) && hasTipField) {
        it->hasTip = true;
        it->tip = tipText;
    }
    if ((flags & NIF_STATE) && hasStateField) {
        it->hasState = true;
        it->stateMask |= stateMask;
        it->state = (it->state & ~stateMask) | (state & stateMask);
    }
    if (flags & NIF_SHOWTIP) {
        it->showTip = true;
    }

    Wh_Log(L"Tracked tray icon (msg=%lu, hwnd=%p, id=%u, guid=%d, hasIcon=%d)",
           dwMessage, hwnd, id, it->hasGuid ? 1 : 0, it->icon ? 1 : 0);
}

BOOL WINAPI Shell_NotifyIconW_hook(DWORD dwMessage, PNOTIFYICONDATAW lpData) {
    HookReentrancyGuard guard(g_inNotifyIconHook);
    BOOL result = Shell_NotifyIconW_orig(dwMessage, lpData);
    if (!guard.entered || !lpData || lpData->cbSize < NOTIFYICONDATAW_V1_SIZE) {
        return result;
    }

    bool hasV2 = lpData->cbSize >= NOTIFYICONDATAW_V2_SIZE;
    bool hasGuid = lpData->cbSize >= kGuidEndOffsetW;
    size_t maxTip = hasV2 ? 128 : 64;
    std::wstring tip;
    if (lpData->uFlags & NIF_TIP) {
        tip = WideFromBuffer(lpData->szTip, maxTip);
    }

    RecordNotifyIcon(
        dwMessage,
        result,
        lpData->hWnd,
        lpData->uID,
        lpData->uFlags,
        lpData->uCallbackMessage,
        lpData->hIcon,
        true,
        tip,
        hasV2,
        hasV2 ? lpData->dwState : 0,
        hasV2 ? lpData->dwStateMask : 0,
        hasGuid,
        hasGuid ? lpData->guidItem : GUID{},
        hasV2,
        hasV2 ? lpData->uVersion : 0);

    return result;
}

BOOL WINAPI Shell_NotifyIconA_hook(DWORD dwMessage, PNOTIFYICONDATAA lpData) {
    HookReentrancyGuard guard(g_inNotifyIconHook);
    BOOL result = Shell_NotifyIconA_orig(dwMessage, lpData);
    if (!guard.entered || !lpData || lpData->cbSize < NOTIFYICONDATAA_V1_SIZE) {
        return result;
    }

    bool hasV2 = lpData->cbSize >= NOTIFYICONDATAA_V2_SIZE;
    bool hasGuid = lpData->cbSize >= kGuidEndOffsetA;
    size_t maxTip = hasV2 ? 128 : 64;
    std::wstring tip;
    if (lpData->uFlags & NIF_TIP) {
        tip = AnsiToWide(lpData->szTip, maxTip);
    }

    RecordNotifyIcon(
        dwMessage,
        result,
        lpData->hWnd,
        lpData->uID,
        lpData->uFlags,
        lpData->uCallbackMessage,
        lpData->hIcon,
        true,
        tip,
        hasV2,
        hasV2 ? lpData->dwState : 0,
        hasV2 ? lpData->dwStateMask : 0,
        hasGuid,
        hasGuid ? lpData->guidItem : GUID{},
        hasV2,
        hasV2 ? lpData->uVersion : 0);

    return result;
}

bool IconAlreadyPresentInTray(const NOTIFYICONDATAW& nid) {
    NOTIFYICONIDENTIFIER id{};
    id.cbSize = sizeof(id);
    if (nid.uFlags & NIF_GUID) {
        id.guidItem = nid.guidItem;
    } else {
        id.hWnd = nid.hWnd;
        id.uID = nid.uID;
    }
    RECT rect{};
    return SUCCEEDED(Shell_NotifyIconGetRect(&id, &rect));
}

void MarkIconRestored(const IconKey& key, ULONGLONG broadcastTick) {
    std::lock_guard<std::mutex> lock(g_iconsMutex);
    for (auto& entry : g_icons) {
        if (entry.key == key) {
            entry.lastRestoredBroadcastTick = broadcastTick;
            break;
        }
    }
}

bool ReplayTrackedIcons() {
    ULONGLONG broadcastTick = g_lastTaskbarCreatedTick.load(std::memory_order_relaxed);
    std::vector<ReplayEntry> batch;

    {
        std::lock_guard<std::mutex> lock(g_iconsMutex);
        for (auto it = g_icons.begin(); it != g_icons.end();) {
            if (!IsWindow(it->hwnd)) {
                DestroyStoredIcon(*it);
                it = g_icons.erase(it);
                continue;
            }
            if (it->lastNativeAddTick >= broadcastTick ||
                it->lastRestoredBroadcastTick >= broadcastTick) {
                ++it;
                continue;
            }

            ReplayEntry entry;
            entry.key = it->key;
            NOTIFYICONDATAW& nid = entry.addData;
            nid.cbSize = sizeof(NOTIFYICONDATAW);
            nid.hWnd = it->hwnd;
            nid.uID = it->id;
            nid.uFlags = 0;

            if (it->hasGuid) {
                nid.uFlags |= NIF_GUID;
                nid.guidItem = it->guid;
            }
            if (it->hasCallback) {
                nid.uFlags |= NIF_MESSAGE;
                nid.uCallbackMessage = it->callbackMessage;
            }
            if (it->icon) {
                entry.ownedIcon = CopyIcon(it->icon);
                if (entry.ownedIcon) {
                    nid.uFlags |= NIF_ICON;
                    nid.hIcon = entry.ownedIcon;
                }
            }
            if (it->hasTip) {
                nid.uFlags |= NIF_TIP;
                wcsncpy_s(nid.szTip, it->tip.c_str(), _TRUNCATE);
            }
            if (it->hasState) {
                nid.uFlags |= NIF_STATE;
                nid.dwState = it->state;
                nid.dwStateMask = it->stateMask;
            }
            if (it->showTip) {
                nid.uFlags |= NIF_SHOWTIP;
            }

            entry.hasVersion = it->hasVersion;
            entry.version = it->version;
            batch.push_back(entry);
            ++it;
        }
    }

    bool anyNeedsRetry = false;

    for (auto& entry : batch) {
        BOOL ok = Shell_NotifyIconW_orig(NIM_ADD, &entry.addData);
        if (ok) {
            Wh_Log(L"Replayed NIM_ADD (hwnd=%p, id=%u)",
                   entry.addData.hWnd, entry.addData.uID);
            if (entry.hasVersion) {
                NOTIFYICONDATAW ver{};
                ver.cbSize = sizeof(NOTIFYICONDATAW);
                ver.hWnd = entry.addData.hWnd;
                ver.uID = entry.addData.uID;
                if (entry.addData.uFlags & NIF_GUID) {
                    ver.uFlags = NIF_GUID;
                    ver.guidItem = entry.addData.guidItem;
                }
                ver.uVersion = entry.version;
                Shell_NotifyIconW_orig(NIM_SETVERSION, &ver);
            }
            MarkIconRestored(entry.key, broadcastTick);
        } else if (IconAlreadyPresentInTray(entry.addData)) {
            Wh_Log(L"Tray icon already present (hwnd=%p, id=%u); skipping retry",
                   entry.addData.hWnd, entry.addData.uID);
            MarkIconRestored(entry.key, broadcastTick);
        } else {
            Wh_Log(L"NIM_ADD failed (hwnd=%p, id=%u, err=%lu); will retry",
                   entry.addData.hWnd, entry.addData.uID, GetLastError());
            anyNeedsRetry = true;
        }

        if (entry.ownedIcon) {
            DestroyIcon(entry.ownedIcon);
            entry.ownedIcon = nullptr;
        }
    }

    return anyNeedsRetry;
}

LRESULT CALLBACK ListenerWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (g_taskbarCreatedMsg != 0 && msg == g_taskbarCreatedMsg) {
        Wh_Log(L"Received TaskbarCreated broadcast");
        g_lastTaskbarCreatedTick.store(GetTickCount64(), std::memory_order_relaxed);
        g_replayRetriesRemaining = kMaxReplayRetries;
        SetTimer(hwnd, kReplayTimerId, kInitialReplayDelayMs, nullptr);
        return 0;
    }

    switch (msg) {
        case WM_TIMER:
            if (wParam == kReplayTimerId) {
                KillTimer(hwnd, kReplayTimerId);
                bool needsRetry = ReplayTrackedIcons();
                if (needsRetry && g_replayRetriesRemaining > 0 && !g_stopping.load()) {
                    --g_replayRetriesRemaining;
                    SetTimer(hwnd, kReplayTimerId, kRetryReplayDelayMs, nullptr);
                }
                return 0;
            }
            break;
        case kMsgStop:
            KillTimer(hwnd, kReplayTimerId);
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI ListenerThreadProc(LPVOID) {
    if (g_stopping.load()) {
        return 0;
    }

    HINSTANCE hInst = GetModuleHandleW(nullptr);
    g_taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = ListenerWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = kListenerWindowClass;

    if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        Wh_Log(L"RegisterClassExW failed: %lu", GetLastError());
        return 0;
    }

    // Hidden unparented top-level tool window (NOT HWND_MESSAGE) so
    // HWND_BROADCAST "TaskbarCreated" notifications are delivered.
    HWND hwnd = CreateWindowExW(
        WS_EX_TOOLWINDOW,
        kListenerWindowClass,
        L"",
        WS_POPUP,
        0, 0, 0, 0,
        nullptr,
        nullptr,
        hInst,
        nullptr);

    if (!hwnd) {
        Wh_Log(L"CreateWindowExW failed: %lu", GetLastError());
        UnregisterClassW(kListenerWindowClass, hInst);
        return 0;
    }

    if (g_taskbarCreatedMsg != 0) {
        // Allow TaskbarCreated from Explorer even if this app runs elevated.
        ChangeWindowMessageFilterEx(hwnd, g_taskbarCreatedMsg, MSGFLT_ALLOW, nullptr);
    }

    g_listenerHwnd.store(hwnd);

    if (g_stopping.load()) {
        DestroyWindow(hwnd);
    } else {
        MSG msg{};
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    g_listenerHwnd.store(nullptr);
    UnregisterClassW(kListenerWindowClass, hInst);
    return 0;
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Init");
    g_stopping.store(false);

    if (!Wh_SetFunctionHook(
            reinterpret_cast<void*>(Shell_NotifyIconW),
            reinterpret_cast<void*>(Shell_NotifyIconW_hook),
            reinterpret_cast<void**>(&Shell_NotifyIconW_orig))) {
        Wh_Log(L"Failed to hook Shell_NotifyIconW");
        return FALSE;
    }

    if (!Wh_SetFunctionHook(
            reinterpret_cast<void*>(Shell_NotifyIconA),
            reinterpret_cast<void*>(Shell_NotifyIconA_hook),
            reinterpret_cast<void**>(&Shell_NotifyIconA_orig))) {
        Wh_Log(L"Failed to hook Shell_NotifyIconA");
        return FALSE;
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"AfterInit");
    g_listenerThread = CreateThread(nullptr, 0, ListenerThreadProc, nullptr, 0, nullptr);
    if (!g_listenerThread) {
        Wh_Log(L"CreateThread failed: %lu", GetLastError());
    }
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");
    g_stopping.store(true);
    HWND hwnd = g_listenerHwnd.load();
    if (hwnd) {
        PostMessageW(hwnd, kMsgStop, 0, 0);
    }
    if (g_listenerThread) {
        WaitForSingleObject(g_listenerThread, INFINITE);
        CloseHandle(g_listenerThread);
        g_listenerThread = nullptr;
    }
    ClearAllStoredIcons();
}
