// ==WindhawkMod==
// @id              taskmgr-startup-names
// @name            Fix Task Manager Startup App Names
// @name:zh-CN      修复任务管理器启动应用名称与发布者
// @description     Fixes Win32 startup apps showing raw .exe filenames and empty publishers on first load in Windows 11 Task Manager.
// @description:zh-CN 修复 Windows 11 任务管理器首次打开“启动应用”页时，Win32 程序显示原始 .exe 文件名且发布者空白的问题。
// @version         1.0.0
// @author          poohpiggy
// @github          https://github.com/poohpiggy
// @include         Taskmgr.exe
// @architecture    x86-64
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Fix Task Manager Startup App Names

Fixes a bug in Windows 11 (e.g., 26H2) Task Manager where non-Store (Win32) apps
on the **Startup apps** page initially show raw `.exe` filenames (such as
`OneDrive.exe`, `msedge.exe`, `steam.exe`) and an empty **Publisher** column on
a cold launch, even though the files contain valid version metadata and
**Settings > Apps > Startup** displays them properly.

## Cause & How This Mod Fixes It

Inside `WdcStartupMonitor::SetFileData`, `Taskmgr.exe` kicks off an asynchronous
`FileInfoDataSource::LoadData` call and immediately invokes `GetData` without
waiting for completion. On a cold cache, `GetData` returns `ERROR_NOT_FOUND`
(`0x80070490`), falling back to the raw `.exe` filename, and
`WdcStartupMonitor::DoEnumeration` never refreshes the name/publisher fields
after the background read finishes.

This mod hooks `WdcStartupMonitor::SetFileData` and
`IAsyncDataProvider<wstring, FileInfoDataUnit>::GetData`. When `GetData` returns
`ERROR_NOT_FOUND` while inside `SetFileData`, it briefly waits (in 5 ms steps,
capped at 250 ms per item and 2000 ms per load) for the background read to
complete so real app names and publishers appear immediately on the first load,
without touching the registry or triggering a delayed UI refresh.

*Note: This mod requires symbols for `Taskmgr.exe`, which Windhawk downloads
automatically on the first launch after installation.*

---

# 修复任务管理器启动应用名称与发布者

修复 Windows 11（如 26H2）任务管理器首次打开**“启动应用”**页时，非微软商店（Win32）程序全部显示为原始 `.exe` 文件名（如 `OneDrive.exe`、`msedge.exe`、`steam.exe`）且**发布者**一栏空白的 Bug。

本 Mod 在 `WdcStartupMonitor::SetFileData` 读取文件版本信息时短暂等待后台异步加载完成，使启动页首次打开即可直接显示正确的程序名称和发布者，无需延迟刷新，也不修改任何注册表。
*/
// ==/WindhawkModReadme==

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windhawk_utils.h>

#include <atomic>

namespace {

constexpr HRESULT kHrNotFound = HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
constexpr ULONGLONG kPerItemTimeoutMs = 250;
constexpr ULONGLONG kPerLoadBudgetMs = 2000;
constexpr DWORD kPollIntervalMs = 5;

using SetFileDataFn = HRESULT(__cdecl*)(void* pThis,
                                        wchar_t* path,
                                        bool flag,
                                        void* startupInfo);
using LoadStartupItemsFn = HRESULT(__cdecl*)(void* pThis);
using GetDataFn = HRESULT(__cdecl*)(const void* pThis,
                                    const void* keyWstring,
                                    void* outFileInfoDataUnit);

SetFileDataFn g_originalSetFileData = nullptr;
LoadStartupItemsFn g_originalLoadStartupItems = nullptr;
GetDataFn g_originalGetData = nullptr;
std::atomic<bool> g_unloading{false};

thread_local int g_setFileDataDepth = 0;
thread_local ULONGLONG g_loadDeadlineTick = 0;

struct DepthGuard {
    int& depth;
    explicit DepthGuard(int& d) : depth(d) { ++depth; }
    ~DepthGuard() { --depth; }
};

struct DeadlineGuard {
    ULONGLONG prev;
    explicit DeadlineGuard(ULONGLONG budgetMs) : prev(g_loadDeadlineTick) {
        g_loadDeadlineTick = GetTickCount64() + budgetMs;
    }
    ~DeadlineGuard() { g_loadDeadlineTick = prev; }
};

HRESULT __cdecl LoadStartupItemsHook(void* pThis) {
    DeadlineGuard budget(kPerLoadBudgetMs);
    return g_originalLoadStartupItems(pThis);
}

HRESULT __cdecl SetFileDataHook(void* pThis,
                                wchar_t* path,
                                bool flag,
                                void* startupInfo) {
    DepthGuard guard(g_setFileDataDepth);
    return g_originalSetFileData(pThis, path, flag, startupInfo);
}

HRESULT __cdecl GetDataHook(const void* pThis,
                            const void* keyWstring,
                            void* outFileInfoDataUnit) {
    HRESULT hr = g_originalGetData(pThis, keyWstring, outFileInfoDataUnit);
    if (g_setFileDataDepth <= 0 || hr != kHrNotFound) {
        return hr;
    }

    const ULONGLONG now = GetTickCount64();
    ULONGLONG deadline = now + kPerItemTimeoutMs;
    if (g_loadDeadlineTick != 0 && g_loadDeadlineTick < deadline) {
        deadline = g_loadDeadlineTick;
    }

    while (!g_unloading.load(std::memory_order_relaxed) &&
           GetTickCount64() < deadline) {
        Sleep(kPollIntervalMs);
        hr = g_originalGetData(pThis, keyWstring, outFileInfoDataUnit);
        if (hr != kHrNotFound) {
            break;
        }
    }

    return hr;
}

}  // namespace

BOOL Wh_ModInit() {
    HMODULE hTaskmgr = GetModuleHandleW(nullptr);
    if (!hTaskmgr) {
        return FALSE;
    }

    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {
                L"public: long __cdecl WdcStartupMonitor::SetFileData(unsigned short *,bool,struct _WDC_STARTUP_INFO *)",
                L"public: long __cdecl WdcStartupMonitor::SetFileData(unsigned short * __ptr64,bool,struct _WDC_STARTUP_INFO * __ptr64) __ptr64",
            },
            &g_originalSetFileData,
            SetFileDataHook,
            false,
        },
        {
            {
                L"public: long __cdecl TaskManager::DataSources::IAsyncDataProvider<class std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class std::allocator<unsigned short> >,class TaskManager::DataUnits::FileInfoDataUnit>::GetData(class std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class std::allocator<unsigned short> > const &,class TaskManager::DataUnits::FileInfoDataUnit &)const ",
                L"public: long __cdecl TaskManager::DataSources::IAsyncDataProvider<class std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class std::allocator<unsigned short> >,class TaskManager::DataUnits::FileInfoDataUnit>::GetData(class std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class std::allocator<unsigned short> > const &,class TaskManager::DataUnits::FileInfoDataUnit &) const",
                L"public: long __cdecl TaskManager::DataSources::IAsyncDataProvider<class std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class std::allocator<unsigned short> >,class TaskManager::DataUnits::FileInfoDataUnit>::GetData(class std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class std::allocator<unsigned short> > const &,class TaskManager::DataUnits::FileInfoDataUnit &)const",
                L"public: long __cdecl TaskManager::DataSources::IAsyncDataProvider<class std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class std::allocator<unsigned short> >,class TaskManager::DataUnits::FileInfoDataUnit>::GetData(class std::basic_string<unsigned short,struct std::char_traits<unsigned short>,class std::allocator<unsigned short> > const & __ptr64,class TaskManager::DataUnits::FileInfoDataUnit & __ptr64)const __ptr64",
            },
            &g_originalGetData,
            GetDataHook,
            false,
        },
        {
            {
                L"private: long __cdecl WdcStartupMonitor::_LoadStartupItems(void)",
                L"private: long __cdecl WdcStartupMonitor::_LoadStartupItems(void) __ptr64",
            },
            &g_originalLoadStartupItems,
            LoadStartupItemsHook,
            true,
        },
    };

    if (!WindhawkUtils::HookSymbols(hTaskmgr, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"Failed to hook WdcStartupMonitor::SetFileData / FileInfoDataSource::GetData");
        return FALSE;
    }

    Wh_Log(L"Task Manager startup names fix initialized.");
    return TRUE;
}

void Wh_ModBeforeUninit() {
    g_unloading.store(true, std::memory_order_relaxed);
}

void Wh_ModUninit() {}
