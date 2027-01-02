// ==WindhawkMod==
// @id              betterncm
// @name            BetterNCM DLL Injector
// @name:zh-CN      BetterNCM DLL 注入器
// @description     Load BetterNCM into NetEase Cloud Music without msimg32.dll
// @description:zh-CN 让新版网易云音乐重新用上 BetterNCM，并可在设置中指定数据目录
// @include         cloudmusic.exe
// @version         2.0
// @author          loliri
// @github          https://github.com/loliri
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# BetterNCM DLL Injector

## 中文

BetterNCM 原本靠放在网易云音乐目录里的 `msimg32.dll` 注入。新版网易云音乐不再
加载这个文件，这种方式失效了，所以有了本 mod：在 `cloudmusic.exe` 启动时直接
加载 BetterNCM 的 DLL。

它还有一个好处：数据目录直接在 mod 设置里指定，不用设置全局环境变量
`BETTERNCM_PROFILE`。

### 使用方法

1. 把 BetterNCM 的 DLL 放到 `C:\betterncm\betterncm.dll`。放在别处的话，修改
   **DLL 路径列表**。
2. **BetterNCM 数据目录** 默认留空，行为和原来一样：使用 `BETTERNCM_PROFILE`
   环境变量，没有设置时为 `C:\betterncm`。想换位置时再填写。
3. 启用 mod，完全退出网易云音乐后重新打开。

### 说明

- DLL 的位数（32/64 位）要和网易云音乐一致。
- **仅注入会话 1**（默认关）：其他会话的进程不注入。
- **非会话 1 强制结束**（默认关）：仅在上一项开启时生效。进程会被直接结束，
  未保存的数据会丢失。注销后重新登录、使用远程桌面等情况下，你的桌面可能不是
  会话 1。
- 修改数据目录或停用 mod 后，需完全退出网易云音乐才生效。

## English

BetterNCM used to be loaded through an `msimg32.dll` placed in the NetEase Cloud
Music folder. New versions of the app no longer load that file, so this mod loads
the BetterNCM DLL directly when `cloudmusic.exe` starts.

It also lets you choose the data directory in the mod settings, with no
system-wide `BETTERNCM_PROFILE` environment variable.

### Usage

1. Put the BetterNCM DLL at `C:\betterncm\betterncm.dll`, or change
   **DLL path list**.
2. **BetterNCM data directory** is empty by default, which keeps the usual
   behavior (`BETTERNCM_PROFILE` if set, otherwise `C:\betterncm`). Fill it in
   only to use another location.
3. Enable the mod, then quit the app completely and start it again.

### Notes

- The DLL must match the app architecture (32-bit or 64-bit).
- **Only inject in session 1** (off by default): other sessions are not injected.
- **Force-terminate outside session 1** (off by default): works only when the
  switch above is on. Processes are killed and unsaved data is lost. Your desktop
  is not always session 1 (after signing out and back in, over Remote Desktop).
- Quit the app completely after changing the data directory or disabling the mod.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- DllPaths:
    - - Path: "C:\\betterncm\\betterncm.dll"
        $name: DLL path
        $name:zh-CN: DLL 路径
        $description: The full path of the DLL to inject, for example C:\betterncm\betterncm.dll
        $description:zh-CN: 要注入的 DLL 完整路径，例如 C:\betterncm\betterncm.dll
  $name: DLL path list
  $name:zh-CN: DLL 路径列表
  $description: Injected in order; each entry holds the full path of one DLL.
  $description:zh-CN: 按顺序注入，每条记录填写一个 DLL 的完整路径
- BetterNcmProfile: ""
  $name: BetterNCM data directory
  $name:zh-CN: BetterNCM 数据目录
  $description: Same as BETTERNCM_PROFILE, but only for the target process. Leave empty to use the system variable, or C:\betterncm if there is none.
  $description:zh-CN: 作用同 BETTERNCM_PROFILE 环境变量，但只对目标进程生效。留空则使用系统环境变量，没有设置时为 C:\betterncm
- TargetSessionOnly: false
  $name: Only inject in session 1
  $name:zh-CN: 仅注入会话 1
  $description: Skip injection for processes in any other session. The terminate switch below works only while this is on.
  $description:zh-CN: 其他会话中的进程不注入。下面的强制结束开关仅在本项开启时生效
- KillOtherSessions: false
  $name: Force-terminate outside session 1
  $name:zh-CN: 非会话 1 强制结束
  $description: Works only when "Only inject in session 1" is on. Kills matching processes in other sessions, including running ones. Unsaved data is lost.
  $description:zh-CN: 仅在开启“仅注入会话 1”时生效。强制结束其他会话的目标进程（包括已在运行的），未保存的数据会丢失
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <string>
#include <vector>

// The designated session
static constexpr DWORD kTargetSessionId = 1;

// ──────────────────────────────────────────────
// Reads the settings and returns the list of DLL paths
// ──────────────────────────────────────────────
static std::vector<std::wstring> LoadDllPaths() {
    std::vector<std::wstring> paths;

    for (int i = 0; ; i++) {
        PCWSTR raw = Wh_GetStringSetting(L"DllPaths[%d].Path", i);
        // An empty string marks the end of the list
        if (!raw || raw[0] == L'\0') {
            Wh_FreeStringSetting(raw);
            break;
        }

        // Expand environment variables (supports %USERPROFILE% and the like)
        wchar_t expanded[MAX_PATH * 2];
        if (ExpandEnvironmentStringsW(raw, expanded, ARRAYSIZE(expanded)) > 0) {
            paths.emplace_back(expanded);
        } else {
            paths.emplace_back(raw);
        }

        Wh_FreeStringSetting(raw);
    }

    return paths;
}

// ──────────────────────────────────────────────
// Sets BETTERNCM_PROFILE for this process (child processes inherit it)
// ──────────────────────────────────────────────
static void ApplyProfilePath() {
    PCWSTR raw = Wh_GetStringSetting(L"BetterNcmProfile");

    // Left empty: keep whatever the process inherited
    if (raw[0] != L'\0') {
        wchar_t expanded[MAX_PATH * 2];
        DWORD len = ExpandEnvironmentStringsW(raw, expanded, ARRAYSIZE(expanded));
        PCWSTR value = (len > 0 && len <= ARRAYSIZE(expanded)) ? expanded : raw;

        SetEnvironmentVariableW(L"BETTERNCM_PROFILE", value);

        // BetterNCM reads it with getenv() from the shared UCRT, which may
        // already hold its own copy of the environment, so update that too
        using WPutEnvS = int(__cdecl*)(const wchar_t*, const wchar_t*);
        HMODULE ucrt = LoadLibraryExW(L"ucrtbase.dll", nullptr,
                                      LOAD_LIBRARY_SEARCH_SYSTEM32);
        auto putEnv = ucrt ? reinterpret_cast<WPutEnvS>(
                                 GetProcAddress(ucrt, "_wputenv_s"))
                           : nullptr;
        if (putEnv && putEnv(L"BETTERNCM_PROFILE", value) == 0) {
            Wh_Log(L"[BetterNCM] BETTERNCM_PROFILE=%s", value);
        } else {
            Wh_Log(L"[BetterNCM] Could not update the CRT environment");
        }
    }

    Wh_FreeStringSetting(raw);
}

// ──────────────────────────────────────────────
// Injects every DLL
// ──────────────────────────────────────────────
static void InjectAll() {
    auto paths = LoadDllPaths();

    if (paths.empty()) {
        Wh_Log(L"[BetterNCM] No DLL path configured, skipping injection");
        return;
    }

    // Has to be set before BetterNCM is loaded
    ApplyProfilePath();

    for (const auto& path : paths) {
        Wh_Log(L"[BetterNCM] Loading: %s", path.c_str());

        HMODULE hMod = LoadLibraryW(path.c_str());
        if (hMod) {
            Wh_Log(L"[BetterNCM] Succeeded: %s (handle=0x%p)", path.c_str(), (void*)hMod);
        } else {
            DWORD err = GetLastError();
            Wh_Log(L"[BetterNCM] Failed: %s (error=%lu)", path.c_str(), err);
        }
    }
}

// ──────────────────────────────────────────────
// Applies the session switches, then injects if allowed
// TargetSessionOnly off: inject in every session, KillOtherSessions is ignored
// TargetSessionOnly on:  other sessions are skipped, or terminated if
//                        KillOtherSessions is also on
// ──────────────────────────────────────────────
static void ApplySettings() {
    if (!Wh_GetIntSetting(L"TargetSessionOnly")) {
        InjectAll();
        return;
    }

    DWORD sessionId = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &sessionId)) {
        // Unknown session: neither inject nor terminate
        Wh_Log(L"[BetterNCM] ProcessIdToSessionId failed (error=%lu)",
               GetLastError());
        return;
    }

    if (sessionId == kTargetSessionId) {
        InjectAll();
        return;
    }

    if (Wh_GetIntSetting(L"KillOtherSessions")) {
        Wh_Log(L"[BetterNCM] Process is in session %lu, terminating",
               sessionId);
        TerminateProcess(GetCurrentProcess(), 1);
    } else {
        Wh_Log(L"[BetterNCM] Process is in session %lu, skipping injection",
               sessionId);
    }
}

// ──────────────────────────────────────────────
// Windhawk lifecycle callbacks
// ──────────────────────────────────────────────

BOOL Wh_ModInit() {
    Wh_Log(L"[BetterNCM] Wh_ModInit");

    // Stay loaded in every session, so that switching a setting also reaches
    // processes that are already running
    ApplySettings();
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L"[BetterNCM] Wh_ModAfterInit");
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"[BetterNCM] Wh_ModBeforeUninit");
    // Note: a DLL already loaded through LoadLibraryW is not unloaded here.
    // To unload it, keep its HMODULE and call FreeLibrary at this point.
}

void Wh_ModUninit() {
    Wh_Log(L"[BetterNCM] Wh_ModUninit");
}

// Applies the switches again when the settings change. DLLs that are already
// loaded are not initialized again, and are not unloaded either.
void Wh_ModSettingsChanged() {
    Wh_Log(L"[BetterNCM] Settings changed, applying again");
    ApplySettings();
}
