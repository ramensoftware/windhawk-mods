// ==WindhawkMod==
// @id              restore-tray-icons-on-explorer-restart
// @name            Restore Tray Icons on Explorer Restart
// @name:zh-CN      资源管理器重启后恢复托盘图标
// @description     Automatically restores missing system tray icons when explorer.exe restarts without restarting your apps.
// @description:zh-CN 当 explorer.exe 重启时，在不重启软件的情况下自动恢复消失的系统托盘图标。
// @version         1.0.1
// @author          yzqb
// @github          https://github.com/yzqb
// @license         MIT
// @compilerOptions -lshell32 -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Restore Tray Icons on Explorer Restart

Automatically restores system tray icons for apps that do not handle Windows'
`TaskbarCreated` message when `explorer.exe` restarts — without closing or
restarting those apps.

## How to use

1. Open the **Advanced** tab of this mod.
2. Add the executable names of apps that lose their tray icon (e.g.
   `nearby_share.exe`) to **Custom process inclusion list** and click **Save**.
   Only add apps that actually lose their tray icon after Explorer restarts.
3. Restart that app once so this mod can record its tray icon; after that, its
   tray icon will automatically come back whenever `explorer.exe` restarts
   (recorded icons are also preserved across mod updates/reloads).

---

# 资源管理器重启后恢复托盘图标

当 `explorer.exe` 重启时，自动为未监听 `TaskbarCreated` 消息的软件原地恢复消失的系统托盘图标，无需关闭或重启软件。

## 使用方法

1. 打开本插件的 **高级** 选项卡。
2. 在 **自定义进程包含列表** 中添加会丢失托盘图标的程序名（例如 `nearby_share.exe`），点击 **保存**。仅添加重启资源管理器后确实会丢图标的程序即可。
3. 首次启用后重启一次该程序以记录其托盘图标，此后每次资源管理器重启都会自动恢复图标（后续更新或重载本插件也会自动保留已记录的图标）。
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <windows.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

extern "C" IMAGE_DOS_HEADER __ImageBase;

namespace {

constexpr UINT kMsgStop = WM_APP + 1;
constexpr UINT_PTR kReplayTimerId = 1;
constexpr UINT_PTR kVerifyTimerId = 2;

constexpr DWORD kInitialReplayDelayMs = 1000;
constexpr DWORD kRetryReplayDelayMs = 1500;
constexpr int kMaxReplayRetries = 12;
constexpr DWORD kVerifyDelayMs = 3000;
constexpr int kMaxVerifyAttempts = 2;
constexpr int kMaxGenerationAttempts = kMaxReplayRetries + kMaxVerifyAttempts + 2;

constexpr wchar_t kListenerWindowClass[] = L"WindhawkRestoreTrayIconsListener";

constexpr uint32_t kSnapshotMagic = 0x54524857;  // 'WHRT'
constexpr uint32_t kSnapshotVersion = 1;
constexpr uint32_t kMaxSnapshotIcons = 64;
constexpr int32_t kMaxSerializedIconDim = 512;
constexpr int32_t kMaxSerializedMaskHeight = 1024;
constexpr ULONGLONG kMaxReloadSnapshotAge100Ns = 60ULL * 10000000ULL;
constexpr ULONGLONG kStaleSnapshotAge100Ns =
    24ULL * 60ULL * 60ULL * 10000000ULL;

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
    uint64_t lastRestoredGen = 0;
    uint64_t lastVerifiedGen = 0;
};

struct NotifyIconInput {
    DWORD dwMessage = 0;
    BOOL callSucceeded = FALSE;
    HWND hwnd = nullptr;
    UINT id = 0;
    UINT flags = 0;
    UINT callbackMsg = 0;
    HICON hIcon = nullptr;
    std::wstring tipText;
    bool hasV2 = false;
    DWORD state = 0;
    DWORD stateMask = 0;
    UINT version = 0;
    bool hasGuidField = false;
    GUID guid{};
};

struct ReplayEntry {
    IconKey key;
    NOTIFYICONDATAW addData{};
    bool hasVersion = false;
    UINT version = 0;
    HICON ownedIcon = nullptr;
};

struct ReplayResult {
    bool anyNeedsRetry = false;
    bool anyRestored = false;
};

struct VerifyResult {
    bool anyReadded = false;
    bool anyNeedsRetry = false;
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

// Listener-thread-only state.
uint64_t g_restartGeneration = 0;
ULONGLONG g_lastRestartTick = 0;
int g_replayRetriesRemaining = 0;
int g_verifyAttemptsRemaining = 0;
int g_generationBudgetRemaining = 0;

std::mutex g_listenerMutex;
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

DWORD WINAPI ListenerThreadProc(LPVOID);

void EnsureListenerStarted() {
    std::lock_guard<std::mutex> lock(g_listenerMutex);
    if (g_stopping.load() || g_listenerThread != nullptr) {
        return;
    }
    g_listenerThread = CreateThread(nullptr, 0, ListenerThreadProc, nullptr, 0, nullptr);
    if (!g_listenerThread) {
        Wh_Log(L"CreateThread failed: %lu", GetLastError());
    }
}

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

bool IsOwnedLiveWindow(HWND hwnd) {
    if (!IsWindow(hwnd)) {
        return false;
    }
    DWORD pid = 0;
    return GetWindowThreadProcessId(hwnd, &pid) != 0 && pid == GetCurrentProcessId();
}

// --- Reload snapshot persistence (same-process handoff across mod reloads) ---

bool WriteAllBytes(HANDLE file, const void* data, size_t size) {
    const auto* ptr = static_cast<const uint8_t*>(data);
    while (size > 0) {
        DWORD chunk = static_cast<DWORD>(std::min<size_t>(size, 0x100000));
        DWORD written = 0;
        if (!WriteFile(file, ptr, chunk, &written, nullptr) || written != chunk) {
            return false;
        }
        ptr += written;
        size -= written;
    }
    return true;
}

bool ReadAllBytes(HANDLE file, void* data, size_t size) {
    auto* ptr = static_cast<uint8_t*>(data);
    while (size > 0) {
        DWORD chunk = static_cast<DWORD>(std::min<size_t>(size, 0x100000));
        DWORD read = 0;
        if (!ReadFile(file, ptr, chunk, &read, nullptr) || read != chunk) {
            return false;
        }
        ptr += read;
        size -= read;
    }
    return true;
}

template <typename T>
bool WritePod(HANDLE file, const T& value) {
    return WriteAllBytes(file, &value, sizeof(T));
}

template <typename T>
bool ReadPod(HANDLE file, T& value) {
    return ReadAllBytes(file, &value, sizeof(T));
}

std::wstring GetSnapshotDirPath() {
    WCHAR storage[MAX_PATH]{};
    size_t len = Wh_GetModStoragePath(storage, ARRAYSIZE(storage));
    if (len == 0 || len >= ARRAYSIZE(storage)) {
        return L"";
    }
    CreateDirectoryW(storage, nullptr);  // Usually exists already.
    std::wstring dir(storage, len);
    if (dir.back() != L'\\') {
        dir += L'\\';
    }
    return dir;
}

std::wstring GetProcessSnapshotPath() {
    std::wstring snapshotDir = GetSnapshotDirPath();
    if (snapshotDir.empty()) {
        return L"";
    }

    FILETIME creation{}, exitTime{}, kernel{}, user{};
    if (!GetProcessTimes(GetCurrentProcess(), &creation, &exitTime, &kernel, &user)) {
        return L"";
    }

    ULARGE_INTEGER createTime{};
    createTime.LowPart = creation.dwLowDateTime;
    createTime.HighPart = creation.dwHighDateTime;

    wchar_t fileName[128]{};
    wsprintfW(fileName, L"wh_restore_tray_%lu_%08lx%08lx.bin",
              GetCurrentProcessId(), createTime.HighPart, createTime.LowPart);
    return snapshotDir + fileName;
}

void CleanupStaleSnapshots(const std::wstring& selfPath) {
    std::wstring snapshotDir = GetSnapshotDirPath();
    if (snapshotDir.empty()) {
        return;
    }

    FILETIME nowFt{};
    GetSystemTimeAsFileTime(&nowFt);
    ULARGE_INTEGER now{};
    now.LowPart = nowFt.dwLowDateTime;
    now.HighPart = nowFt.dwHighDateTime;

    WIN32_FIND_DATAW fd{};
    HANDLE find = FindFirstFileW((snapshotDir + L"wh_restore_tray_*.bin").c_str(), &fd);
    if (find == INVALID_HANDLE_VALUE) {
        return;
    }

    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            continue;
        }
        std::wstring fullPath = snapshotDir + fd.cFileName;
        if (_wcsicmp(fullPath.c_str(), selfPath.c_str()) == 0) {
            continue;
        }
        ULARGE_INTEGER writeTime{};
        writeTime.LowPart = fd.ftLastWriteTime.dwLowDateTime;
        writeTime.HighPart = fd.ftLastWriteTime.dwHighDateTime;
        if (now.QuadPart > writeTime.QuadPart &&
            (now.QuadPart - writeTime.QuadPart) > kStaleSnapshotAge100Ns) {
            DeleteFileW(fullPath.c_str());
        }
    } while (FindNextFileW(find, &fd));

    FindClose(find);
}

bool WriteSerializedIcon(HANDLE file, HICON hIcon) {
    if (!hIcon) {
        uint8_t hasIcon = 0;
        return WritePod(file, hasIcon);
    }

    ICONINFO ii{};
    if (!GetIconInfo(hIcon, &ii)) {
        uint8_t hasIcon = 0;
        return WritePod(file, hasIcon);
    }

    auto cleanupIconInfo = [&]() {
        if (ii.hbmMask) {
            DeleteObject(ii.hbmMask);
            ii.hbmMask = nullptr;
        }
        if (ii.hbmColor) {
            DeleteObject(ii.hbmColor);
            ii.hbmColor = nullptr;
        }
    };

    BITMAP bmMask{};
    if (!ii.hbmMask || !GetObjectW(ii.hbmMask, sizeof(bmMask), &bmMask) ||
        bmMask.bmPlanes != 1 || bmMask.bmBitsPixel != 1 ||
        bmMask.bmWidth <= 0 || bmMask.bmHeight <= 0 ||
        bmMask.bmWidth > kMaxSerializedIconDim ||
        bmMask.bmHeight > kMaxSerializedMaskHeight ||
        bmMask.bmWidthBytes <= 0) {
        cleanupIconInfo();
        uint8_t hasIcon = 0;
        return WritePod(file, hasIcon);
    }

    size_t maskSize =
        static_cast<size_t>(bmMask.bmWidthBytes) * static_cast<size_t>(bmMask.bmHeight);
    std::vector<uint8_t> maskBits(maskSize);
    if (GetBitmapBits(ii.hbmMask, static_cast<LONG>(maskSize), maskBits.data()) !=
        static_cast<LONG>(maskSize)) {
        cleanupIconInfo();
        uint8_t hasIcon = 0;
        return WritePod(file, hasIcon);
    }

    uint8_t hasColor = 0;
    int32_t colorWidth = 0;
    int32_t colorHeight = 0;
    std::vector<uint8_t> colorBits;

    if (ii.hbmColor) {
        BITMAP bmColor{};
        bool colorOk = false;
        if (GetObjectW(ii.hbmColor, sizeof(bmColor), &bmColor) &&
            bmColor.bmWidth > 0 && bmColor.bmHeight > 0 &&
            bmColor.bmWidth <= kMaxSerializedIconDim &&
            bmColor.bmHeight <= kMaxSerializedIconDim) {
            BITMAPINFO bmi{};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = bmColor.bmWidth;
            bmi.bmiHeader.biHeight = -bmColor.bmHeight;
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;

            size_t colorSize = static_cast<size_t>(bmColor.bmWidth) *
                               static_cast<size_t>(bmColor.bmHeight) * 4;
            colorBits.resize(colorSize);
            HDC hdc = GetDC(nullptr);
            if (hdc) {
                int scanlines = GetDIBits(hdc, ii.hbmColor, 0,
                                          static_cast<UINT>(bmColor.bmHeight),
                                          colorBits.data(), &bmi, DIB_RGB_COLORS);
                ReleaseDC(nullptr, hdc);
                if (scanlines == bmColor.bmHeight) {
                    hasColor = 1;
                    colorWidth = bmColor.bmWidth;
                    colorHeight = bmColor.bmHeight;
                    colorOk = true;
                }
            }
        }
        if (!colorOk) {
            // Do not fall back to writing a 1x-tall color icon mask as monochrome.
            cleanupIconInfo();
            uint8_t hasIcon = 0;
            return WritePod(file, hasIcon);
        }
    }

    uint32_t xHotspot = ii.xHotspot;
    uint32_t yHotspot = ii.yHotspot;
    cleanupIconInfo();

    uint8_t hasIcon = 1;
    int32_t maskW = bmMask.bmWidth;
    int32_t maskH = bmMask.bmHeight;
    uint32_t maskBytesLen = static_cast<uint32_t>(maskBits.size());
    uint32_t colorBytesLen = static_cast<uint32_t>(colorBits.size());

    if (!WritePod(file, hasIcon) ||
        !WritePod(file, xHotspot) ||
        !WritePod(file, yHotspot) ||
        !WritePod(file, maskW) ||
        !WritePod(file, maskH) ||
        !WritePod(file, maskBytesLen) ||
        !WriteAllBytes(file, maskBits.data(), maskBits.size()) ||
        !WritePod(file, hasColor) ||
        !WritePod(file, colorWidth) ||
        !WritePod(file, colorHeight) ||
        !WritePod(file, colorBytesLen)) {
        return false;
    }

    if (hasColor && !colorBits.empty()) {
        if (!WriteAllBytes(file, colorBits.data(), colorBits.size())) {
            return false;
        }
    }

    return true;
}

bool ReadSerializedIcon(HANDLE file, HICON& outIcon) {
    outIcon = nullptr;
    uint8_t hasIcon = 0;
    if (!ReadPod(file, hasIcon)) {
        return false;
    }
    if (!hasIcon) {
        return true;
    }

    uint32_t xHotspot = 0;
    uint32_t yHotspot = 0;
    int32_t maskW = 0;
    int32_t maskH = 0;
    uint32_t maskBytesLen = 0;
    if (!ReadPod(file, xHotspot) ||
        !ReadPod(file, yHotspot) ||
        !ReadPod(file, maskW) ||
        !ReadPod(file, maskH) ||
        !ReadPod(file, maskBytesLen)) {
        return false;
    }

    if (maskW <= 0 || maskH <= 0 || maskW > kMaxSerializedIconDim ||
        maskH > kMaxSerializedMaskHeight) {
        return false;
    }
    uint32_t expectedMaskStride = ((static_cast<uint32_t>(maskW) + 15u) / 16u) * 2u;
    if (maskBytesLen != expectedMaskStride * static_cast<uint32_t>(maskH)) {
        return false;
    }

    std::vector<uint8_t> maskBits(maskBytesLen);
    if (!ReadAllBytes(file, maskBits.data(), maskBits.size())) {
        return false;
    }

    uint8_t hasColor = 0;
    int32_t colorWidth = 0;
    int32_t colorHeight = 0;
    uint32_t colorBytesLen = 0;
    if (!ReadPod(file, hasColor) ||
        !ReadPod(file, colorWidth) ||
        !ReadPod(file, colorHeight) ||
        !ReadPod(file, colorBytesLen)) {
        return false;
    }

    std::vector<uint8_t> colorBits;
    if (hasColor) {
        if (colorWidth <= 0 || colorHeight <= 0 ||
            colorWidth > kMaxSerializedIconDim ||
            colorHeight > kMaxSerializedIconDim ||
            colorBytesLen != static_cast<uint32_t>(colorWidth) *
                                 static_cast<uint32_t>(colorHeight) * 4u) {
            return false;
        }
        colorBits.resize(colorBytesLen);
        if (!ReadAllBytes(file, colorBits.data(), colorBits.size())) {
            return false;
        }
    } else if (colorBytesLen != 0) {
        return false;
    }

    HBITMAP hbmMask = CreateBitmap(maskW, maskH, 1, 1, maskBits.data());
    if (!hbmMask) {
        return true;
    }

    HBITMAP hbmColor = nullptr;
    if (hasColor) {
        BITMAPINFO bmi{};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = colorWidth;
        bmi.bmiHeader.biHeight = -colorHeight;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* dibBits = nullptr;
        HDC hdc = GetDC(nullptr);
        if (hdc) {
            hbmColor = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, &dibBits, nullptr, 0);
            ReleaseDC(nullptr, hdc);
            if (hbmColor && dibBits) {
                std::memcpy(dibBits, colorBits.data(), colorBits.size());
            } else if (hbmColor) {
                DeleteObject(hbmColor);
                hbmColor = nullptr;
            }
        }
    }

    if (!hasColor || hbmColor) {
        ICONINFO ii{};
        ii.fIcon = TRUE;
        ii.xHotspot = xHotspot;
        ii.yHotspot = yHotspot;
        ii.hbmMask = hbmMask;
        ii.hbmColor = hbmColor;
        outIcon = CreateIconIndirect(&ii);
    }

    if (hbmColor) {
        DeleteObject(hbmColor);
    }
    DeleteObject(hbmMask);
    return true;
}

void SaveIconsSnapshot() {
    std::wstring path = GetProcessSnapshotPath();
    if (path.empty()) {
        return;
    }

    std::lock_guard<std::mutex> lock(g_iconsMutex);

    std::vector<const StoredIcon*> liveIcons;
    liveIcons.reserve(std::min<size_t>(g_icons.size(), kMaxSnapshotIcons));
    for (const auto& entry : g_icons) {
        if (liveIcons.size() >= kMaxSnapshotIcons) {
            break;
        }
        if (IsOwnedLiveWindow(entry.hwnd)) {
            liveIcons.push_back(&entry);
        }
    }

    if (liveIcons.empty()) {
        DeleteFileW(path.c_str());
        return;
    }

    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        Wh_Log(L"Failed to create reload snapshot: %lu", GetLastError());
        return;
    }

    uint32_t count = static_cast<uint32_t>(liveIcons.size());
    bool ok = WritePod(file, kSnapshotMagic) &&
              WritePod(file, kSnapshotVersion) &&
              WritePod(file, count);

    for (const StoredIcon* entry : liveIcons) {
        if (!ok) {
            break;
        }
        uint64_t hwndVal = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(entry->hwnd));
        uint32_t idVal = entry->id;
        uint8_t hasGuid = entry->hasGuid ? 1 : 0;
        uint8_t hasCallback = entry->hasCallback ? 1 : 0;
        uint32_t callbackMsg = entry->callbackMessage;
        uint8_t hasTip = entry->hasTip ? 1 : 0;
        uint32_t tipChars = static_cast<uint32_t>(entry->tip.size());
        uint8_t hasState = entry->hasState ? 1 : 0;
        uint32_t state = entry->state;
        uint32_t stateMask = entry->stateMask;
        uint8_t showTip = entry->showTip ? 1 : 0;
        uint8_t hasVersion = entry->hasVersion ? 1 : 0;
        uint32_t version = entry->version;

        ok = WritePod(file, hwndVal) &&
             WritePod(file, idVal) &&
             WritePod(file, hasGuid) &&
             WritePod(file, entry->guid) &&
             WritePod(file, hasCallback) &&
             WritePod(file, callbackMsg) &&
             WritePod(file, hasTip) &&
             WritePod(file, tipChars) &&
             (tipChars == 0 || WriteAllBytes(file, entry->tip.data(),
                                             tipChars * sizeof(wchar_t))) &&
             WritePod(file, hasState) &&
             WritePod(file, state) &&
             WritePod(file, stateMask) &&
             WritePod(file, showTip) &&
             WritePod(file, hasVersion) &&
             WritePod(file, version) &&
             WriteSerializedIcon(file, entry->icon);
    }

    CloseHandle(file);

    if (!ok) {
        DeleteFileW(path.c_str());
        Wh_Log(L"Failed writing reload snapshot");
    } else {
        Wh_Log(L"Saved %u tracked tray icon(s) for mod reload", count);
    }
}

void LoadIconsSnapshot() {
    std::wstring path = GetProcessSnapshotPath();
    if (path.empty()) {
        return;
    }

    CleanupStaleSnapshots(path);

    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return;
    }

    // Only restore snapshots from an immediate mod update/reload; ignore older
    // snapshots left by a long disable so stale/deleted icons are not revived.
    BY_HANDLE_FILE_INFORMATION fileInfo{};
    FILETIME nowFt{};
    GetSystemTimeAsFileTime(&nowFt);
    if (GetFileInformationByHandle(file, &fileInfo)) {
        ULARGE_INTEGER now{};
        now.LowPart = nowFt.dwLowDateTime;
        now.HighPart = nowFt.dwHighDateTime;
        ULARGE_INTEGER writeTime{};
        writeTime.LowPart = fileInfo.ftLastWriteTime.dwLowDateTime;
        writeTime.HighPart = fileInfo.ftLastWriteTime.dwHighDateTime;
        if (now.QuadPart > writeTime.QuadPart &&
            (now.QuadPart - writeTime.QuadPart) > kMaxReloadSnapshotAge100Ns) {
            CloseHandle(file);
            DeleteFileW(path.c_str());
            Wh_Log(L"Discarded stale reload snapshot");
            return;
        }
    }

    uint32_t magic = 0;
    uint32_t version = 0;
    uint32_t count = 0;
    bool ok = ReadPod(file, magic) &&
              ReadPod(file, version) &&
              ReadPod(file, count) &&
              magic == kSnapshotMagic &&
              version == kSnapshotVersion &&
              count <= kMaxSnapshotIcons;

    std::vector<StoredIcon> restored;
    if (ok) {
        restored.reserve(count);
        for (uint32_t i = 0; i < count; ++i) {
            uint64_t hwndVal = 0;
            uint32_t idVal = 0;
            uint8_t hasGuid = 0;
            GUID guid{};
            uint8_t hasCallback = 0;
            uint32_t callbackMsg = 0;
            uint8_t hasTip = 0;
            uint32_t tipChars = 0;
            uint8_t hasState = 0;
            uint32_t state = 0;
            uint32_t stateMask = 0;
            uint8_t showTip = 0;
            uint8_t hasVersion = 0;
            uint32_t iconVersion = 0;

            if (!ReadPod(file, hwndVal) ||
                !ReadPod(file, idVal) ||
                !ReadPod(file, hasGuid) ||
                !ReadPod(file, guid) ||
                !ReadPod(file, hasCallback) ||
                !ReadPod(file, callbackMsg) ||
                !ReadPod(file, hasTip) ||
                !ReadPod(file, tipChars) ||
                tipChars > 256) {
                ok = false;
                break;
            }

            std::wstring tip(tipChars, L'\0');
            if (tipChars > 0 &&
                !ReadAllBytes(file, tip.data(), tipChars * sizeof(wchar_t))) {
                ok = false;
                break;
            }

            HICON icon = nullptr;
            if (!ReadPod(file, hasState) ||
                !ReadPod(file, state) ||
                !ReadPod(file, stateMask) ||
                !ReadPod(file, showTip) ||
                !ReadPod(file, hasVersion) ||
                !ReadPod(file, iconVersion) ||
                !ReadSerializedIcon(file, icon)) {
                if (icon) {
                    DestroyIcon(icon);
                }
                ok = false;
                break;
            }

            HWND hwnd = reinterpret_cast<HWND>(static_cast<uintptr_t>(hwndVal));
            if (!IsOwnedLiveWindow(hwnd)) {
                if (icon) {
                    DestroyIcon(icon);
                }
                continue;
            }

            StoredIcon entry;
            entry.hwnd = hwnd;
            entry.id = idVal;
            entry.hasGuid = (hasGuid != 0);
            entry.guid = guid;
            if (entry.hasGuid) {
                entry.key.useGuid = true;
                entry.key.guid = guid;
            } else {
                entry.key.useGuid = false;
                entry.key.hwnd = hwnd;
                entry.key.id = idVal;
            }
            entry.hasCallback = (hasCallback != 0);
            entry.callbackMessage = callbackMsg;
            entry.icon = icon;
            entry.hasTip = (hasTip != 0);
            entry.tip = std::move(tip);
            entry.hasState = (hasState != 0);
            entry.state = state;
            entry.stateMask = stateMask;
            entry.showTip = (showTip != 0);
            entry.hasVersion = (hasVersion != 0);
            entry.version = iconVersion;
            restored.push_back(std::move(entry));
        }
    }

    CloseHandle(file);
    DeleteFileW(path.c_str());

    if (!ok) {
        for (auto& entry : restored) {
            DestroyStoredIcon(entry);
        }
        return;
    }

    size_t loadedCount = 0;
    {
        std::lock_guard<std::mutex> lock(g_iconsMutex);
        for (auto& entry : restored) {
            bool duplicate = false;
            for (const auto& existing : g_icons) {
                if (existing.key == entry.key) {
                    duplicate = true;
                    break;
                }
            }
            if (duplicate) {
                DestroyStoredIcon(entry);
                continue;
            }
            g_icons.push_back(std::move(entry));
            ++loadedCount;
        }
    }

    if (loadedCount > 0) {
        Wh_Log(L"Restored %zu tracked tray icon(s) from reload snapshot", loadedCount);
        EnsureListenerStarted();
    }
}

void RecordNotifyIcon(const NotifyIconInput& input) {
    if (!input.hwnd) {
        return;
    }

    IconKey key;
    if (input.hasGuidField && (input.flags & NIF_GUID)) {
        key.useGuid = true;
        key.guid = input.guid;
    } else {
        key.useGuid = false;
        key.hwnd = input.hwnd;
        key.id = input.id;
    }

    bool trackedIcon = false;

    {
        std::lock_guard<std::mutex> lock(g_iconsMutex);

        auto findIt = [&]() {
            for (auto it = g_icons.begin(); it != g_icons.end(); ++it) {
                if (it->key == key) {
                    return it;
                }
            }
            return g_icons.end();
        };

        if (input.dwMessage == NIM_DELETE) {
            auto it = findIt();
            if (it != g_icons.end()) {
                DestroyStoredIcon(*it);
                g_icons.erase(it);
                Wh_Log(L"Removed tracked tray icon (hwnd=%p, id=%u)", input.hwnd, input.id);
            }
            return;
        }

        if (input.dwMessage == NIM_SETVERSION) {
            if (!input.hasV2) {
                return;
            }
            auto it = findIt();
            if (it != g_icons.end()) {
                it->hasVersion = true;
                it->version = input.version;
                Wh_Log(L"Recorded tray icon version %u (hwnd=%p, id=%u)",
                       input.version, input.hwnd, input.id);
            }
            return;
        }

        if (input.dwMessage != NIM_ADD && input.dwMessage != NIM_MODIFY) {
            return;
        }

        auto it = findIt();
        if (input.dwMessage == NIM_ADD) {
            if (it != g_icons.end()) {
                if (input.callSucceeded) {
                    DestroyStoredIcon(*it);
                    *it = StoredIcon{};
                }
            } else {
                g_icons.emplace_back();
                it = g_icons.end() - 1;
            }
            it->key = key;
            it->hwnd = input.hwnd;
            it->id = input.id;
            it->hasGuid = key.useGuid;
            if (key.useGuid) {
                it->guid = input.guid;
            }
            if (input.callSucceeded) {
                it->lastNativeAddTick = GetTickCount64();
            }
        } else {
            if (it == g_icons.end()) {
                g_icons.emplace_back();
                it = g_icons.end() - 1;
                it->key = key;
                it->hwnd = input.hwnd;
                it->id = input.id;
                it->hasGuid = key.useGuid;
                if (key.useGuid) {
                    it->guid = input.guid;
                }
            } else {
                it->hwnd = input.hwnd;
                it->id = input.id;
            }
        }

        if (input.flags & NIF_MESSAGE) {
            it->hasCallback = true;
            it->callbackMessage = input.callbackMsg;
        }
        if (input.flags & NIF_ICON) {
            HICON copied = input.hIcon ? CopyIcon(input.hIcon) : nullptr;
            if (it->icon) {
                DestroyIcon(it->icon);
            }
            it->icon = copied;
        }
        if (input.flags & NIF_TIP) {
            it->hasTip = true;
            it->tip = input.tipText;
        }
        if ((input.flags & NIF_STATE) && input.hasV2) {
            it->hasState = true;
            it->stateMask |= input.stateMask;
            it->state = (it->state & ~input.stateMask) | (input.state & input.stateMask);
        }
        if (input.flags & NIF_SHOWTIP) {
            it->showTip = true;
        }

        trackedIcon = true;
        Wh_Log(L"Tracked tray icon (msg=%lu, hwnd=%p, id=%u, guid=%d, hasIcon=%d)",
               input.dwMessage, input.hwnd, input.id, it->hasGuid ? 1 : 0, it->icon ? 1 : 0);
    }

    if (trackedIcon) {
        EnsureListenerStarted();
    }
}

BOOL WINAPI Shell_NotifyIconW_hook(DWORD dwMessage, PNOTIFYICONDATAW lpData) {
    HookReentrancyGuard guard(g_inNotifyIconHook);
    BOOL result = Shell_NotifyIconW_orig(dwMessage, lpData);
    if (!guard.entered || !lpData || lpData->cbSize < NOTIFYICONDATAW_V1_SIZE) {
        return result;
    }

    NotifyIconInput input;
    input.dwMessage = dwMessage;
    input.callSucceeded = result;
    input.hwnd = lpData->hWnd;
    input.id = lpData->uID;
    input.flags = lpData->uFlags;
    input.callbackMsg = lpData->uCallbackMessage;
    input.hIcon = lpData->hIcon;
    input.hasV2 = lpData->cbSize >= NOTIFYICONDATAW_V2_SIZE;
    input.hasGuidField = lpData->cbSize >= kGuidEndOffsetW;
    if (lpData->uFlags & NIF_TIP) {
        input.tipText = WideFromBuffer(lpData->szTip, input.hasV2 ? 128 : 64);
    }
    if (input.hasV2) {
        input.state = lpData->dwState;
        input.stateMask = lpData->dwStateMask;
        input.version = lpData->uVersion;
    }
    if (input.hasGuidField) {
        input.guid = lpData->guidItem;
    }

    RecordNotifyIcon(input);
    return result;
}

BOOL WINAPI Shell_NotifyIconA_hook(DWORD dwMessage, PNOTIFYICONDATAA lpData) {
    HookReentrancyGuard guard(g_inNotifyIconHook);
    BOOL result = Shell_NotifyIconA_orig(dwMessage, lpData);
    if (!guard.entered || !lpData || lpData->cbSize < NOTIFYICONDATAA_V1_SIZE) {
        return result;
    }

    NotifyIconInput input;
    input.dwMessage = dwMessage;
    input.callSucceeded = result;
    input.hwnd = lpData->hWnd;
    input.id = lpData->uID;
    input.flags = lpData->uFlags;
    input.callbackMsg = lpData->uCallbackMessage;
    input.hIcon = lpData->hIcon;
    input.hasV2 = lpData->cbSize >= NOTIFYICONDATAA_V2_SIZE;
    input.hasGuidField = lpData->cbSize >= kGuidEndOffsetA;
    if (lpData->uFlags & NIF_TIP) {
        input.tipText = AnsiToWide(lpData->szTip, input.hasV2 ? 128 : 64);
    }
    if (input.hasV2) {
        input.state = lpData->dwState;
        input.stateMask = lpData->dwStateMask;
        input.version = lpData->uVersion;
    }
    if (input.hasGuidField) {
        input.guid = lpData->guidItem;
    }

    RecordNotifyIcon(input);
    return result;
}

ReplayEntry BuildReplayEntry(const StoredIcon& src) {
    ReplayEntry entry;
    entry.key = src.key;
    NOTIFYICONDATAW& nid = entry.addData;
    nid.cbSize = sizeof(NOTIFYICONDATAW);
    nid.hWnd = src.hwnd;
    nid.uID = src.id;
    nid.uFlags = 0;

    if (src.hasGuid) {
        nid.uFlags |= NIF_GUID;
        nid.guidItem = src.guid;
    }
    if (src.hasCallback) {
        nid.uFlags |= NIF_MESSAGE;
        nid.uCallbackMessage = src.callbackMessage;
    }
    if (src.icon) {
        entry.ownedIcon = CopyIcon(src.icon);
        if (entry.ownedIcon) {
            nid.uFlags |= NIF_ICON;
            nid.hIcon = entry.ownedIcon;
        }
    }
    if (src.hasTip) {
        nid.uFlags |= NIF_TIP;
        wcsncpy_s(nid.szTip, src.tip.c_str(), _TRUNCATE);
    }
    if (src.hasState) {
        nid.uFlags |= NIF_STATE;
        nid.dwState = src.state;
        nid.dwStateMask = src.stateMask;
    }
    if (src.showTip) {
        nid.uFlags |= NIF_SHOWTIP;
    }

    entry.hasVersion = src.hasVersion;
    entry.version = src.version;
    return entry;
}

void FreeReplayEntry(ReplayEntry& entry) {
    if (entry.ownedIcon) {
        DestroyIcon(entry.ownedIcon);
        entry.ownedIcon = nullptr;
    }
}

void ApplyIconVersion(const ReplayEntry& entry) {
    if (!entry.hasVersion) {
        return;
    }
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

void DeleteTrayIconBestEffort(const NOTIFYICONDATAW& addData) {
    NOTIFYICONDATAW del{};
    del.cbSize = sizeof(NOTIFYICONDATAW);
    del.hWnd = addData.hWnd;
    del.uID = addData.uID;
    if (addData.uFlags & NIF_GUID) {
        del.uFlags = NIF_GUID;
        del.guidItem = addData.guidItem;
    }
    Shell_NotifyIconW_orig(NIM_DELETE, &del);
}

bool HasModifiableFlags(UINT flags) {
    constexpr UINT kModifiableMask =
        NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_STATE | NIF_SHOWTIP;
    return (flags & kModifiableMask) != 0;
}

bool IconPresentByRect(const NOTIFYICONDATAW& nid) {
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

bool IconAlreadyPresentInTray(NOTIFYICONDATAW& nid) {
    // Prefer NIM_MODIFY when modifiable flags are present: on Windows 11 it
    // reliably probes both pinned taskbar icons and icons hidden in the
    // overflow flyout, and also refreshes icon/tip bindings.
    if (HasModifiableFlags(nid.uFlags) && Shell_NotifyIconW_orig(NIM_MODIFY, &nid)) {
        return true;
    }
    return IconPresentByRect(nid);
}

void MarkIconRestored(const IconKey& key, uint64_t generation) {
    std::lock_guard<std::mutex> lock(g_iconsMutex);
    for (auto& entry : g_icons) {
        if (entry.key == key) {
            entry.lastRestoredGen = generation;
            break;
        }
    }
}

void MarkIconVerified(const IconKey& key, uint64_t generation) {
    std::lock_guard<std::mutex> lock(g_iconsMutex);
    for (auto& entry : g_icons) {
        if (entry.key == key) {
            entry.lastVerifiedGen = generation;
            break;
        }
    }
}

ReplayResult ReplayTrackedIcons(uint64_t generation, ULONGLONG restartTick) {
    std::vector<ReplayEntry> batch;

    {
        std::lock_guard<std::mutex> lock(g_iconsMutex);
        for (auto it = g_icons.begin(); it != g_icons.end();) {
            if (!IsOwnedLiveWindow(it->hwnd)) {
                DestroyStoredIcon(*it);
                it = g_icons.erase(it);
                continue;
            }
            if (it->lastNativeAddTick >= restartTick ||
                it->lastRestoredGen >= generation) {
                ++it;
                continue;
            }

            batch.push_back(BuildReplayEntry(*it));
            ++it;
        }
    }

    ReplayResult result;

    for (auto& entry : batch) {
        BOOL ok = Shell_NotifyIconW_orig(NIM_ADD, &entry.addData);
        DWORD addErr = ok ? 0 : GetLastError();
        if (ok) {
            Wh_Log(L"Replayed NIM_ADD (hwnd=%p, id=%u, gen=%llu)",
                   entry.addData.hWnd, entry.addData.uID,
                   static_cast<unsigned long long>(generation));
            ApplyIconVersion(entry);
            MarkIconRestored(entry.key, generation);
            result.anyRestored = true;
        } else if (IconAlreadyPresentInTray(entry.addData)) {
            Wh_Log(L"Tray icon already present (hwnd=%p, id=%u); scheduling verify",
                   entry.addData.hWnd, entry.addData.uID);
            MarkIconRestored(entry.key, generation);
            result.anyRestored = true;
        } else {
            Wh_Log(L"NIM_ADD failed (hwnd=%p, id=%u, err=%lu); will retry",
                   entry.addData.hWnd, entry.addData.uID, addErr);
            result.anyNeedsRetry = true;
        }

        FreeReplayEntry(entry);
    }

    return result;
}

VerifyResult VerifyRestoredIcons(uint64_t generation) {
    std::vector<ReplayEntry> batch;

    {
        std::lock_guard<std::mutex> lock(g_iconsMutex);
        for (auto it = g_icons.begin(); it != g_icons.end();) {
            if (!IsOwnedLiveWindow(it->hwnd)) {
                DestroyStoredIcon(*it);
                it = g_icons.erase(it);
                continue;
            }
            if (it->lastRestoredGen == generation && it->lastVerifiedGen < generation) {
                batch.push_back(BuildReplayEntry(*it));
            }
            ++it;
        }
    }

    VerifyResult result;

    for (auto& entry : batch) {
        bool alive = false;
        if (HasModifiableFlags(entry.addData.uFlags)) {
            alive = Shell_NotifyIconW_orig(NIM_MODIFY, &entry.addData) != FALSE;
        } else {
            alive = IconPresentByRect(entry.addData);
        }

        if (alive) {
            Wh_Log(L"Verified tray icon alive (hwnd=%p, id=%u, gen=%llu)",
                   entry.addData.hWnd, entry.addData.uID,
                   static_cast<unsigned long long>(generation));
            MarkIconVerified(entry.key, generation);
        } else {
            Wh_Log(L"Post-restore verify detected missing icon (hwnd=%p, id=%u); re-adding",
                   entry.addData.hWnd, entry.addData.uID);
            DeleteTrayIconBestEffort(entry.addData);
            BOOL ok = Shell_NotifyIconW_orig(NIM_ADD, &entry.addData);
            if (ok) {
                Wh_Log(L"Re-added missing tray icon on verify (hwnd=%p, id=%u)",
                       entry.addData.hWnd, entry.addData.uID);
                ApplyIconVersion(entry);
                result.anyReadded = true;
            } else {
                DWORD err = GetLastError();
                Wh_Log(L"Re-add on verify failed (hwnd=%p, id=%u, err=%lu); will retry",
                       entry.addData.hWnd, entry.addData.uID, err);
                MarkIconRestored(entry.key, generation - 1);
                result.anyNeedsRetry = true;
            }
        }

        FreeReplayEntry(entry);
    }

    return result;
}

void TriggerReplayCycle(HWND hwnd) {
    ++g_restartGeneration;
    g_lastRestartTick = GetTickCount64();
    g_replayRetriesRemaining = kMaxReplayRetries;
    g_verifyAttemptsRemaining = kMaxVerifyAttempts;
    g_generationBudgetRemaining = kMaxGenerationAttempts;
    KillTimer(hwnd, kVerifyTimerId);
    SetTimer(hwnd, kReplayTimerId, kInitialReplayDelayMs, nullptr);
    Wh_Log(L"Received TaskbarCreated broadcast (gen=%llu)",
           static_cast<unsigned long long>(g_restartGeneration));
}

LRESULT CALLBACK ListenerWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (g_taskbarCreatedMsg != 0 && msg == g_taskbarCreatedMsg) {
        TriggerReplayCycle(hwnd);
        return 0;
    }

    switch (msg) {
        case WM_TIMER:
            if (wParam == kReplayTimerId) {
                KillTimer(hwnd, kReplayTimerId);
                if (g_generationBudgetRemaining <= 0 || g_stopping.load()) {
                    return 0;
                }
                --g_generationBudgetRemaining;
                ReplayResult res =
                    ReplayTrackedIcons(g_restartGeneration, g_lastRestartTick);
                if (res.anyRestored && g_verifyAttemptsRemaining > 0 &&
                    g_generationBudgetRemaining > 0 && !g_stopping.load()) {
                    SetTimer(hwnd, kVerifyTimerId, kVerifyDelayMs, nullptr);
                }
                if (res.anyNeedsRetry && g_replayRetriesRemaining > 0 &&
                    g_generationBudgetRemaining > 0 && !g_stopping.load()) {
                    --g_replayRetriesRemaining;
                    SetTimer(hwnd, kReplayTimerId, kRetryReplayDelayMs, nullptr);
                }
                return 0;
            }
            if (wParam == kVerifyTimerId) {
                KillTimer(hwnd, kVerifyTimerId);
                if (g_generationBudgetRemaining <= 0 || g_stopping.load()) {
                    return 0;
                }
                --g_generationBudgetRemaining;
                VerifyResult res = VerifyRestoredIcons(g_restartGeneration);
                if (res.anyReadded && g_verifyAttemptsRemaining > 0 &&
                    g_generationBudgetRemaining > 0 && !g_stopping.load()) {
                    --g_verifyAttemptsRemaining;
                    SetTimer(hwnd, kVerifyTimerId, kVerifyDelayMs, nullptr);
                }
                if (res.anyNeedsRetry && g_replayRetriesRemaining > 0 &&
                    g_generationBudgetRemaining > 0 && !g_stopping.load()) {
                    --g_replayRetriesRemaining;
                    SetTimer(hwnd, kReplayTimerId, kRetryReplayDelayMs, nullptr);
                }
                return 0;
            }
            break;
        case kMsgStop:
            KillTimer(hwnd, kReplayTimerId);
            KillTimer(hwnd, kVerifyTimerId);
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

    HINSTANCE hInst = reinterpret_cast<HINSTANCE>(&__ImageBase);
    g_taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = ListenerWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = kListenerWindowClass;

    if (!RegisterClassExW(&wc)) {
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

    if (!WindhawkUtils::SetFunctionHook(
            Shell_NotifyIconW, Shell_NotifyIconW_hook, &Shell_NotifyIconW_orig)) {
        Wh_Log(L"Failed to hook Shell_NotifyIconW");
        return FALSE;
    }

    if (!WindhawkUtils::SetFunctionHook(
            Shell_NotifyIconA, Shell_NotifyIconA_hook, &Shell_NotifyIconA_orig)) {
        Wh_Log(L"Failed to hook Shell_NotifyIconA");
        return FALSE;
    }

    LoadIconsSnapshot();
    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");
    HANDLE threadToJoin = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_listenerMutex);
        g_stopping.store(true);
        threadToJoin = g_listenerThread;
        g_listenerThread = nullptr;
    }
    HWND hwnd = g_listenerHwnd.load();
    if (hwnd) {
        PostMessageW(hwnd, kMsgStop, 0, 0);
    }
    if (threadToJoin) {
        WaitForSingleObject(threadToJoin, INFINITE);
        CloseHandle(threadToJoin);
    }
    SaveIconsSnapshot();
    ClearAllStoredIcons();
}
