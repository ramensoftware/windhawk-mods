// ==WindhawkMod==
// @id              taskbar-app-memory-win10
// @name            Taskbar App Memory (Windows 10)
// @description     Remembers taskbar positions of all apps and individual windows across close/reopen, explorer.exe restarts, and reboots
// @version         0.1.1
// @author          silidev
// @github          https://github.com/silidev
// @homepage        https://github.com/silidev/taskbar-app-memory-win10
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lversion
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar App Memory (Windows 10)

Windows 10 resets the order of unpinned taskbar buttons whenever `explorer.exe`
restarts or when windows are closed and reopened—even if you carefully arranged
multiple Explorer or app windows with *7+ Taskbar Tweaker*. This mod remembers
the exact taskbar position of every app and individual window on Windows 10's
classic taskbar and inserts reopened windows directly back between their
previous neighbors without visible jumping.

- **Exact multi-window tracking:** Differentiates multiple windows of the same
  app (e.g., separate Explorer folder windows) by `HWND` within the current boot
  session (`explorer.exe` restarts) and by `(AppID, title)` across app
  close/reopen and PC reboots (with `AppID` fallback if a title changes).
- **Pinned landmarks:** Pinned taskbar apps stay in place as stable anchors.
- **Compatible with *7+ Taskbar Tweaker*:** Dragging works normally and updates
  the saved order automatically.

**Tested on:** Windows 10 Pro 64-bit (10.0.19045) with Windhawk 1.7.3 alongside
*7+ Taskbar Tweaker*.
*/
// ==/WindhawkModReadme==

#ifndef TAM_UNIT_TEST
#include <windhawk_utils.h>
#include <commctrl.h>
#include <psapi.h>
#endif

#include <algorithm>
#include <climits>
#include <cstdint>
#include <cwctype>
#include <string>
#include <vector>

namespace tam {

struct OrderEntry {
    uint64_t bootId = 0;
    uint64_t hwnd = 0;
    bool isPinned = false;
    std::wstring appId;
    std::wstring title;
};

struct VisibleButton {
    uint64_t hwnd = 0;
    bool isPinned = false;
    std::wstring appId;
    std::wstring title;
};

inline std::wstring ToLower(const std::wstring& s) {
    std::wstring out = s;
    for (wchar_t& ch : out) {
        ch = static_cast<wchar_t>(std::towlower(ch));
    }
    return out;
}

inline std::wstring EscapeField(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (wchar_t ch : s) {
        if (ch == L'\\') {
            out += L"\\\\";
        } else if (ch == L'\t') {
            out += L"\\t";
        } else if (ch == L'\r') {
            out += L"\\r";
        } else if (ch == L'\n') {
            out += L"\\n";
        } else {
            out += ch;
        }
    }
    return out;
}

inline std::wstring UnescapeField(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == L'\\' && i + 1 < s.size()) {
            wchar_t next = s[i + 1];
            if (next == L'\\') {
                out += L'\\';
                ++i;
                continue;
            }
            if (next == L't') {
                out += L'\t';
                ++i;
                continue;
            }
            if (next == L'r') {
                out += L'\r';
                ++i;
                continue;
            }
            if (next == L'n') {
                out += L'\n';
                ++i;
                continue;
            }
        }
        out += s[i];
    }
    return out;
}

inline std::wstring TrimWhitespace(const std::wstring& s) {
    size_t start = 0;
    while (start < s.size() && std::iswspace(s[start])) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::iswspace(s[end - 1])) {
        --end;
    }
    return s.substr(start, end - start);
}

inline std::wstring StripVolatileMarkers(const std::wstring& s) {
    std::wstring cur = TrimWhitespace(s);
    // Strip leading unread/dirty prefixes like "(3) ", "(12+) ", "[4] ", "* ", "• ", "● "
    bool changed = true;
    while (changed && !cur.empty()) {
        changed = false;
        if (cur.front() == L'*' || cur.front() == L'\u2022' || cur.front() == L'\u25CF') {
            cur = TrimWhitespace(cur.substr(1));
            changed = true;
            continue;
        }
        if (cur.front() == L'(' || cur.front() == L'[') {
            wchar_t closeCh = (cur.front() == L'(') ? L')' : L']';
            size_t closePos = cur.find(closeCh);
            if (closePos != std::wstring::npos && closePos > 1 && closePos <= 8) {
                bool isCounter = true;
                for (size_t i = 1; i < closePos; ++i) {
                    if (!std::iswdigit(cur[i]) && cur[i] != L'+') {
                        isCounter = false;
                        break;
                    }
                }
                if (isCounter) {
                    cur = TrimWhitespace(cur.substr(closePos + 1));
                    changed = true;
                }
            }
        }
    }
    // Strip trailing dirty indicators like " •" or " *" or trailing " (3)"
    changed = true;
    while (changed && !cur.empty()) {
        changed = false;
        if (cur.back() == L'*' || cur.back() == L'\u2022' || cur.back() == L'\u25CF') {
            cur.pop_back();
            cur = TrimWhitespace(cur);
            changed = true;
            continue;
        }
        if (cur.back() == L')') {
            size_t openPos = cur.rfind(L'(');
            if (openPos != std::wstring::npos && openPos + 1 < cur.size() - 1 &&
                cur.size() - openPos <= 8) {
                bool isCounter = true;
                for (size_t i = openPos + 1; i < cur.size() - 1; ++i) {
                    if (!std::iswdigit(cur[i]) && cur[i] != L'+') {
                        isCounter = false;
                        break;
                    }
                }
                if (isCounter) {
                    cur = TrimWhitespace(cur.substr(0, openPos));
                    changed = true;
                }
            }
        }
    }
    return cur;
}

inline std::wstring NormalizeTitle(const std::wstring& title) {
    return StripVolatileMarkers(ToLower(title));
}

inline std::vector<std::wstring> ExtractTitleSegments(const std::wstring& normTitle) {
    static const wchar_t* kDelims[] = {L" - ", L" \u2014 ", L" \u2013 ", L" | "};
    std::vector<std::wstring> segs;
    size_t pos = 0;
    while (pos <= normTitle.size()) {
        size_t bestPos = std::wstring::npos;
        size_t bestLen = 0;
        for (const wchar_t* d : kDelims) {
            std::wstring_view dv(d);
            size_t found = normTitle.find(dv, pos);
            if (found != std::wstring::npos && (bestPos == std::wstring::npos || found < bestPos)) {
                bestPos = found;
                bestLen = dv.size();
            }
        }
        std::wstring raw = (bestPos == std::wstring::npos)
                               ? normTitle.substr(pos)
                               : normTitle.substr(pos, bestPos - pos);
        std::wstring clean = StripVolatileMarkers(raw);
        if (!clean.empty() &&
            std::find(segs.begin(), segs.end(), clean) == segs.end()) {
            segs.push_back(std::move(clean));
        }
        if (bestPos == std::wstring::npos) {
            break;
        }
        pos = bestPos + bestLen;
    }
    return segs;
}

// Match a button against persisted entries not yet claimed in `used`.
// Priority:
// 1. Same bootId + exact HWND (handles explorer.exe restarts even with identical titles)
// 2. Normalized (appId, title) match (ignores unread counts like "(3) " and dirty markers)
// 3. Distinguishing title-segment overlap (handles Gmail/WhatsApp/Gemini with changing subjects)
// 4. Fallback: appId-only match (handles single-window apps whose title changed completely)
inline int FindBestOrderMatch(const std::vector<OrderEntry>& order,
                              const std::vector<bool>& used,
                              const VisibleButton& btn,
                              uint64_t currentBootId) {
    const std::wstring normAppId = ToLower(btn.appId);
    const std::wstring normTitle = NormalizeTitle(btn.title);

    if (btn.hwnd != 0 && currentBootId != 0) {
        for (size_t i = 0; i < order.size(); ++i) {
            if (!used[i] && order[i].bootId == currentBootId &&
                order[i].hwnd == btn.hwnd) {
                return static_cast<int>(i);
            }
        }
    }

    if (!normAppId.empty() && !normTitle.empty()) {
        for (size_t i = 0; i < order.size(); ++i) {
            if (!used[i] && order[i].isPinned == btn.isPinned &&
                ToLower(order[i].appId) == normAppId &&
                NormalizeTitle(order[i].title) == normTitle) {
                return static_cast<int>(i);
            }
        }
        for (size_t i = 0; i < order.size(); ++i) {
            if (!used[i] && ToLower(order[i].appId) == normAppId &&
                NormalizeTitle(order[i].title) == normTitle) {
                return static_cast<int>(i);
            }
        }

        // Tier 3: Distinguishing segment overlap for multi-window apps (e.g. multiple Edge windows)
        auto btnSegs = ExtractTitleSegments(normTitle);
        if (!btnSegs.empty()) {
            size_t sameAppCount = 0;
            std::vector<std::vector<std::wstring>> entrySegs(order.size());
            for (size_t i = 0; i < order.size(); ++i) {
                if (ToLower(order[i].appId) == normAppId && !order[i].title.empty()) {
                    ++sameAppCount;
                    entrySegs[i] = ExtractTitleSegments(NormalizeTitle(order[i].title));
                }
            }
            if (sameAppCount > 1) {
                int bestIdx = -1;
                int bestScore = 0;
                for (size_t i = 0; i < order.size(); ++i) {
                    if (used[i] || entrySegs[i].empty()) {
                        continue;
                    }
                    int score = 0;
                    for (const auto& seg : btnSegs) {
                        if (std::find(entrySegs[i].begin(), entrySegs[i].end(), seg) ==
                            entrySegs[i].end()) {
                            continue;
                        }
                        size_t freq = 0;
                        for (size_t j = 0; j < order.size(); ++j) {
                            if (std::find(entrySegs[j].begin(), entrySegs[j].end(), seg) !=
                                entrySegs[j].end()) {
                                ++freq;
                            }
                        }
                        if (freq < sameAppCount) {
                            score += static_cast<int>(100 / freq);
                        }
                    }
                    if (score > bestScore) {
                        bestScore = score;
                        bestIdx = static_cast<int>(i);
                    }
                }
                if (bestIdx >= 0) {
                    return bestIdx;
                }
            }
        }
    }

    if (!normAppId.empty()) {
        for (size_t i = 0; i < order.size(); ++i) {
            if (!used[i] && order[i].isPinned == btn.isPinned &&
                ToLower(order[i].appId) == normAppId) {
                return static_cast<int>(i);
            }
        }
        for (size_t i = 0; i < order.size(); ++i) {
            if (!used[i] && ToLower(order[i].appId) == normAppId) {
                return static_cast<int>(i);
            }
        }
    }

    return -1;
}

// Compute the 0-based insertion index in `visibleBeforeInsert` for `newBtn`,
// or INT_MAX if it should be appended at the end.
inline int ComputeInsertIndex(const std::vector<OrderEntry>& order,
                              const std::vector<VisibleButton>& visibleBeforeInsert,
                              const VisibleButton& newBtn,
                              uint64_t currentBootId) {
    if (order.empty()) {
        return INT_MAX;
    }

    std::vector<bool> used(order.size(), false);
    std::vector<int> visibleOrderIdx(visibleBeforeInsert.size(), -1);

    for (size_t v = 0; v < visibleBeforeInsert.size(); ++v) {
        int m = FindBestOrderMatch(order, used, visibleBeforeInsert[v], currentBootId);
        if (m >= 0) {
            used[m] = true;
            visibleOrderIdx[v] = m;
        }
    }

    int targetIdx = FindBestOrderMatch(order, used, newBtn, currentBootId);
    if (targetIdx < 0) {
        return INT_MAX;
    }

    int lastBefore = -1;
    for (size_t v = 0; v < visibleOrderIdx.size(); ++v) {
        if (visibleOrderIdx[v] >= 0 && visibleOrderIdx[v] < targetIdx) {
            lastBefore = static_cast<int>(v);
        }
    }
    if (lastBefore >= 0) {
        return lastBefore + 1;
    }

    for (size_t v = 0; v < visibleOrderIdx.size(); ++v) {
        if (visibleOrderIdx[v] > targetIdx) {
            return static_cast<int>(v);
        }
    }

    return INT_MAX;
}

// Merge the current visible taskbar sequence into `prevOrder`, preserving
// closed entries in their relative slots between visible neighbors.
inline std::vector<OrderEntry> MergeVisibleIntoOrder(
    const std::vector<OrderEntry>& prevOrder,
    const std::vector<VisibleButton>& visible,
    uint64_t currentBootId) {
    if (visible.empty()) {
        return prevOrder;
    }

    std::vector<bool> used(prevOrder.size(), false);
    std::vector<int> matchedIdx(visible.size(), -1);
    for (size_t v = 0; v < visible.size(); ++v) {
        int m = FindBestOrderMatch(prevOrder, used, visible[v], currentBootId);
        if (m >= 0) {
            used[m] = true;
            matchedIdx[v] = m;
        }
    }

    // Collect closed entries that were not matched by any currently visible button,
    // keyed by the next matched index in `prevOrder` (or prevOrder.size() if trailing).
    std::vector<std::vector<OrderEntry>> closedBefore(prevOrder.size() + 1);
    size_t nextAnchor = prevOrder.size();
    for (size_t i = prevOrder.size(); i-- > 0;) {
        if (used[i]) {
            nextAnchor = i;
        } else {
            closedBefore[nextAnchor].push_back(prevOrder[i]);
        }
    }
    for (auto& bucket : closedBefore) {
        std::reverse(bucket.begin(), bucket.end());
    }

    std::vector<OrderEntry> result;
    result.reserve(visible.size() + prevOrder.size());
    std::vector<bool> bucketEmitted(prevOrder.size() + 1, false);

    for (size_t v = 0; v < visible.size(); ++v) {
        int m = matchedIdx[v];
        if (m >= 0 && !bucketEmitted[m]) {
            bucketEmitted[m] = true;
            for (const auto& c : closedBefore[m]) {
                result.push_back(c);
            }
        }
        OrderEntry entry;
        entry.bootId = currentBootId;
        entry.hwnd = visible[v].hwnd;
        entry.isPinned = visible[v].isPinned;
        entry.appId = visible[v].appId;
        entry.title = visible[v].title;
        result.push_back(std::move(entry));
    }

    for (size_t b = 0; b <= prevOrder.size(); ++b) {
        if (!bucketEmitted[b]) {
            for (const auto& c : closedBefore[b]) {
                result.push_back(c);
            }
        }
    }

    return result;
}

inline std::wstring SerializeOrderTsv(const std::vector<OrderEntry>& order) {
    std::wstring out;
    for (const auto& e : order) {
        out += std::to_wstring(e.bootId);
        out += L'\t';
        out += std::to_wstring(e.hwnd);
        out += L'\t';
        out += (e.isPinned ? L"1" : L"0");
        out += L'\t';
        out += EscapeField(e.appId);
        out += L'\t';
        out += EscapeField(e.title);
        out += L'\n';
    }
    return out;
}

inline std::vector<OrderEntry> DeserializeOrderTsv(const std::wstring& content) {
    std::vector<OrderEntry> entries;
    size_t pos = 0;
    while (pos < content.size()) {
        size_t end = content.find(L'\n', pos);
        if (end == std::wstring::npos) {
            end = content.size();
        }
        std::wstring line = content.substr(pos, end - pos);
        if (!line.empty() && line.back() == L'\r') {
            line.pop_back();
        }
        pos = end + 1;

        if (line.empty()) {
            continue;
        }

        std::vector<std::wstring> cols;
        size_t cpos = 0;
        for (int k = 0; k < 4; ++k) {
            size_t tab = line.find(L'\t', cpos);
            if (tab == std::wstring::npos) {
                break;
            }
            cols.push_back(line.substr(cpos, tab - cpos));
            cpos = tab + 1;
        }
        cols.push_back(line.substr(cpos));

        if (cols.size() != 5) {
            continue;
        }

        OrderEntry e;
        try {
            e.bootId = std::stoull(cols[0]);
            e.hwnd = std::stoull(cols[1]);
        } catch (...) {
            continue;
        }
        e.isPinned = (cols[2] == L"1");
        e.appId = UnescapeField(cols[3]);
        e.title = UnescapeField(cols[4]);
        if (!e.appId.empty() || !e.title.empty() || e.hwnd != 0) {
            entries.push_back(std::move(e));
        }
    }
    return entries;
}

}  // namespace tam

#ifndef TAM_UNIT_TEST

#include <atomic>
#include <map>
#include <mutex>

namespace {

std::mutex g_stateMutex;
std::vector<tam::OrderEntry> g_order;
uint64_t g_bootId = 0;
std::wstring g_storageFile;
HDPA g_primaryTaskListHdpa = nullptr;
std::atomic<bool> g_initialized{false};

void* CTaskBtnGroup_ITaskBtnGroup_vftable = nullptr;

using CTaskBtnGroup_GetGroup_t = void*(WINAPI*)(void* pThis);
CTaskBtnGroup_GetGroup_t CTaskBtnGroup_GetGroup = nullptr;

using CTaskBtnGroup_GetGroupType_t = int(WINAPI*)(void* pThis);
CTaskBtnGroup_GetGroupType_t CTaskBtnGroup_GetGroupType = nullptr;

using CTaskGroup_GetAppID_t = PCWSTR(WINAPI*)(void* pThis);
CTaskGroup_GetAppID_t CTaskGroup_GetAppID = nullptr;

using CTaskGroup_GetNumItems_t = int(WINAPI*)(void* pThis);
CTaskGroup_GetNumItems_t CTaskGroup_GetNumItems = nullptr;

using CTaskGroup_GetTitleText_t = HRESULT(WINAPI*)(void* pThis,
                                                 void* taskItem,
                                                 PWSTR pszTitle,
                                                 int cchTitle);
CTaskGroup_GetTitleText_t CTaskGroup_GetTitleText = nullptr;

using CWindowTaskItem_GetWindow_t = HWND(WINAPI*)(void* pThis);
CWindowTaskItem_GetWindow_t CWindowTaskItem_GetWindow = nullptr;

using CImmersiveTaskItem_GetWindow_t = HWND(WINAPI*)(void* pThis);
CImmersiveTaskItem_GetWindow_t CImmersiveTaskItem_GetWindow = nullptr;
void* CImmersiveTaskItem_vftable = nullptr;

using CTaskBtnGroup_GetTaskItem_t = void*(WINAPI*)(void* pThis, int index);
CTaskBtnGroup_GetTaskItem_t CTaskBtnGroup_GetTaskItem = nullptr;

std::map<void*, void*> g_groupToTaskItem;

thread_local void* g_createTBGroup_taskGroup = nullptr;
thread_local void* g_createTBGroup_taskItem = nullptr;

bool IsButtonGroup(void* p) {
    return p && *(void**)p == CTaskBtnGroup_ITaskBtnGroup_vftable;
}

bool IsButtonGroupOf(void* p, void* taskGroup) {
    return taskGroup && IsButtonGroup(p) &&
           CTaskBtnGroup_GetGroup(p) == taskGroup;
}

uint64_t ComputeBootId() {
    FILETIME ft{};
    GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER now{};
    now.LowPart = ft.dwLowDateTime;
    now.HighPart = ft.dwHighDateTime;
    uint64_t uptime100ns = GetTickCount64() * 10000ULL;
    // Round to nearest 10 seconds so minor tick jitter yields the same bootId
    uint64_t boot100ns = now.QuadPart > uptime100ns ? (now.QuadPart - uptime100ns) : 0;
    return boot100ns / 100000000ULL;
}

std::wstring ReadStorageFile(const std::wstring& path) {
    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                               nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                               nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return L"";
    }
    LARGE_INTEGER size{};
    std::wstring content;
    if (GetFileSizeEx(hFile, &size) && size.QuadPart > 0 &&
        size.QuadPart < 4 * 1024 * 1024) {
        std::string utf8(static_cast<size_t>(size.QuadPart), '\0');
        DWORD read = 0;
        if (ReadFile(hFile, utf8.data(), static_cast<DWORD>(utf8.size()), &read,
                     nullptr)) {
            utf8.resize(read);
            int wlen = MultiByteToWideChar(CP_UTF8, 0, utf8.data(),
                                           static_cast<int>(utf8.size()),
                                           nullptr, 0);
            if (wlen > 0) {
                content.resize(wlen);
                MultiByteToWideChar(CP_UTF8, 0, utf8.data(),
                                    static_cast<int>(utf8.size()),
                                    content.data(), wlen);
            }
        }
    }
    CloseHandle(hFile);
    return content;
}

void WriteStorageFileAtomic(const std::wstring& path, const std::wstring& content) {
    if (path.empty()) {
        return;
    }
    int len = WideCharToMultiByte(CP_UTF8, 0, content.data(),
                                  static_cast<int>(content.size()),
                                  nullptr, 0, nullptr, nullptr);
    if (len < 0) {
        return;
    }
    std::string utf8(static_cast<size_t>(len), '\0');
    if (len > 0) {
        WideCharToMultiByte(CP_UTF8, 0, content.data(),
                            static_cast<int>(content.size()),
                            utf8.data(), len, nullptr, nullptr);
    }

    std::wstring tmpPath = path + L".tmp";
    HANDLE hFile = CreateFileW(tmpPath.c_str(), GENERIC_WRITE, 0, nullptr,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return;
    }
    DWORD written = 0;
    BOOL ok = WriteFile(hFile, utf8.data(), static_cast<DWORD>(utf8.size()),
                        &written, nullptr);
    CloseHandle(hFile);
    if (ok && written == utf8.size()) {
        MoveFileExW(tmpPath.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
    } else {
        DeleteFileW(tmpPath.c_str());
    }
}

tam::VisibleButton DescribeGroup(void* btnGroup,
                                 void* taskGroup,
                                 void* taskItemHint,
                                 bool isPinned) {
    tam::VisibleButton btn;
    btn.isPinned = isPinned;

    if (taskGroup && CTaskGroup_GetAppID) {
        PCWSTR appId = CTaskGroup_GetAppID(taskGroup);
        if (appId) {
            btn.appId = appId;
        }
    }

    void* taskItem = taskItemHint;
    if (!taskItem && btnGroup && CTaskBtnGroup_GetTaskItem) {
        taskItem = CTaskBtnGroup_GetTaskItem(btnGroup, 0);
    }
    if (!taskItem && taskGroup) {
        auto it = g_groupToTaskItem.find(taskGroup);
        if (it != g_groupToTaskItem.end()) {
            taskItem = it->second;
        }
    }

    if (taskItem) {
        HWND hWnd = nullptr;
        if (CImmersiveTaskItem_vftable &&
            *(void**)taskItem == CImmersiveTaskItem_vftable &&
            CImmersiveTaskItem_GetWindow) {
            hWnd = CImmersiveTaskItem_GetWindow(taskItem);
        } else if (CWindowTaskItem_GetWindow) {
            hWnd = CWindowTaskItem_GetWindow(taskItem);
        }
        if (hWnd && IsWindow(hWnd)) {
            btn.hwnd = reinterpret_cast<uint64_t>(hWnd);
            WCHAR titleBuf[512]{};
            if (GetWindowTextW(hWnd, titleBuf, ARRAYSIZE(titleBuf)) > 0) {
                btn.title = titleBuf;
            }
        }
    }

    if (btn.title.empty() && taskGroup && taskItem && CTaskGroup_GetTitleText) {
        WCHAR titleBuf[512]{};
        if (SUCCEEDED(CTaskGroup_GetTitleText(taskGroup, taskItem, titleBuf,
                                              ARRAYSIZE(titleBuf)))) {
            btn.title = titleBuf;
        }
    }

    return btn;
}

std::vector<tam::VisibleButton> ReadVisibleButtons(HDPA hdpa) {
    std::vector<tam::VisibleButton> visible;
    if (!hdpa) {
        return visible;
    }
    int count = DPA_GetPtrCount(hdpa);
    visible.reserve(count);
    for (int i = 0; i < count; ++i) {
        void* btnGroup = DPA_GetPtr(hdpa, i);
        if (!IsButtonGroup(btnGroup)) {
            continue;
        }
        void* taskGroup = CTaskBtnGroup_GetGroup(btnGroup);
        bool isPinned = CTaskBtnGroup_GetGroupType &&
                        (CTaskBtnGroup_GetGroupType(btnGroup) == 2);
        visible.push_back(DescribeGroup(btnGroup, taskGroup, nullptr, isPinned));
    }
    return visible;
}

void SnapshotAndPersist(HDPA hdpa) {
    if (!hdpa) {
        return;
    }
    auto visible = ReadVisibleButtons(hdpa);
    if (visible.empty()) {
        return;
    }
    std::wstring serialized;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_order = tam::MergeVisibleIntoOrder(g_order, visible, g_bootId);
        serialized = tam::SerializeOrderTsv(g_order);
    }
    WriteStorageFileAtomic(g_storageFile, serialized);
}

using CTaskListWnd__CreateTBGroup_t =
    void*(WINAPI*)(void* pThis, void* taskGroup, int index);
CTaskListWnd__CreateTBGroup_t CTaskListWnd__CreateTBGroup_Original = nullptr;
void* WINAPI CTaskListWnd__CreateTBGroup_Hook(void* pThis,
                                              void* taskGroup,
                                              int index) {
    g_createTBGroup_taskGroup = taskGroup;
    void* ret = CTaskListWnd__CreateTBGroup_Original(pThis, taskGroup, index);
    g_createTBGroup_taskGroup = nullptr;
    if (g_primaryTaskListHdpa) {
        SnapshotAndPersist(g_primaryTaskListHdpa);
    }
    return ret;
}

using CTaskListWnd__MoveTaskBtnGroup_t =
    HRESULT(WINAPI*)(void* pThis, int indexFrom, int indexTo);
CTaskListWnd__MoveTaskBtnGroup_t CTaskListWnd__MoveTaskBtnGroup_Original =
    nullptr;
HRESULT WINAPI CTaskListWnd__MoveTaskBtnGroup_Hook(void* pThis,
                                                   int indexFrom,
                                                   int indexTo) {
    HRESULT hr =
        CTaskListWnd__MoveTaskBtnGroup_Original(pThis, indexFrom, indexTo);
    if (SUCCEEDED(hr) && g_primaryTaskListHdpa) {
        SnapshotAndPersist(g_primaryTaskListHdpa);
    }
    return hr;
}

using CTaskListWnd_TaskCreated_t = HRESULT(WINAPI*)(void* pThis,
                                                    void* taskGroup,
                                                    void* taskItem);
CTaskListWnd_TaskCreated_t CTaskListWnd_TaskCreated_Original = nullptr;
HRESULT WINAPI CTaskListWnd_TaskCreated_Hook(void* pThis,
                                             void* taskGroup,
                                             void* taskItem) {
    if (taskGroup && taskItem) {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_groupToTaskItem[taskGroup] = taskItem;
    }
    g_createTBGroup_taskItem = taskItem;
    HRESULT hr =
        CTaskListWnd_TaskCreated_Original(pThis, taskGroup, taskItem);
    g_createTBGroup_taskItem = nullptr;
    if (SUCCEEDED(hr) && g_primaryTaskListHdpa) {
        SnapshotAndPersist(g_primaryTaskListHdpa);
    }
    return hr;
}

using DPA_InsertPtr_t = decltype(&DPA_InsertPtr);
DPA_InsertPtr_t DPA_InsertPtr_Original = nullptr;
int WINAPI DPA_InsertPtr_Hook(HDPA hdpa, int i, void* p) {
    if (g_createTBGroup_taskGroup && IsButtonGroupOf(p, g_createTBGroup_taskGroup)) {
        if (!g_primaryTaskListHdpa) {
            g_primaryTaskListHdpa = hdpa;
        }
        if (hdpa == g_primaryTaskListHdpa && i == INT_MAX) {
            bool isPinned = CTaskBtnGroup_GetGroupType &&
                            (CTaskBtnGroup_GetGroupType(p) == 2);
            tam::VisibleButton newBtn = DescribeGroup(
                p, g_createTBGroup_taskGroup, g_createTBGroup_taskItem, isPinned);
            auto visible = ReadVisibleButtons(hdpa);
            std::lock_guard<std::mutex> lock(g_stateMutex);
            int targetIdx = tam::ComputeInsertIndex(g_order, visible, newBtn,
                                                    g_bootId);
            if (targetIdx != INT_MAX) {
                Wh_Log(L"Inserting %s (%s) at slot %d", newBtn.appId.c_str(),
                       newBtn.title.c_str(), targetIdx);
                i = targetIdx;
            }
        }
    }
    return DPA_InsertPtr_Original(hdpa, i, p);
}

bool HookTaskbarSymbols() {
    HMODULE module = GetModuleHandle(nullptr);
    // explorer.exe
    WindhawkUtils::SYMBOL_HOOK explorerExeHooks[] = {
        {
            {LR"(const CTaskBtnGroup::`vftable'{for `ITaskBtnGroup'})"},
            &CTaskBtnGroup_ITaskBtnGroup_vftable,
        },
        {
            {LR"(public: virtual struct ITaskGroup * __cdecl CTaskBtnGroup::GetGroup(void))"},
            &CTaskBtnGroup_GetGroup,
        },
        {
            {LR"(public: virtual enum eTBGROUPTYPE __cdecl CTaskBtnGroup::GetGroupType(void))"},
            &CTaskBtnGroup_GetGroupType,
        },
        {
            {LR"(public: virtual unsigned short const * __cdecl CTaskGroup::GetAppID(void))"},
            &CTaskGroup_GetAppID,
        },
        {
            {LR"(protected: struct ITaskBtnGroup * __cdecl CTaskListWnd::_CreateTBGroup(struct ITaskGroup *,int))"},
            &CTaskListWnd__CreateTBGroup_Original,
            CTaskListWnd__CreateTBGroup_Hook,
        },
        {
            {LR"(protected: long __cdecl CTaskListWnd::_MoveTaskBtnGroup(int,int))"},
            &CTaskListWnd__MoveTaskBtnGroup_Original,
            CTaskListWnd__MoveTaskBtnGroup_Hook,
        },
        {
            {LR"(public: virtual long __cdecl CTaskListWnd::TaskCreated(struct ITaskGroup *,struct ITaskItem *))"},
            &CTaskListWnd_TaskCreated_Original,
            CTaskListWnd_TaskCreated_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl CTaskGroup::GetNumItems(void))"},
            &CTaskGroup_GetNumItems,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual long __cdecl CTaskGroup::GetTitleText(struct ITaskItem *,unsigned short *,int))"},
            &CTaskGroup_GetTitleText,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual struct HWND__ * __cdecl CWindowTaskItem::GetWindow(void))"},
            &CWindowTaskItem_GetWindow,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual struct HWND__ * __cdecl CImmersiveTaskItem::GetWindow(void))"},
            &CImmersiveTaskItem_GetWindow,
            nullptr,
            true,
        },
        {
            {LR"(const CImmersiveTaskItem::`vftable'{for `ITaskItem'})"},
            &CImmersiveTaskItem_vftable,
            nullptr,
            true,
        },
        {
            {LR"(public: virtual struct ITaskItem * __cdecl CTaskBtnGroup::GetTaskItem(int))"},
            &CTaskBtnGroup_GetTaskItem,
            nullptr,
            true,
        },
    };

    return HookSymbols(module, explorerExeHooks, ARRAYSIZE(explorerExeHooks));
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing taskbar-app-memory-win10");

    WCHAR storageDir[MAX_PATH]{};
    if (Wh_GetModStoragePath(storageDir, ARRAYSIZE(storageDir)) > 0) {
        CreateDirectoryW(storageDir, nullptr);
        g_storageFile = std::wstring(storageDir) + L"\\order.tsv";
    }

    g_bootId = ComputeBootId();
    if (!g_storageFile.empty()) {
        std::wstring saved = ReadStorageFile(g_storageFile);
        if (!saved.empty()) {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            g_order = tam::DeserializeOrderTsv(saved);
            Wh_Log(L"Loaded %zu remembered taskbar entries", g_order.size());
        }
    }

    if (!HookTaskbarSymbols()) {
        Wh_Log(L"HookTaskbarSymbols failed");
        return FALSE;
    }

    WindhawkUtils::SetFunctionHook(DPA_InsertPtr, DPA_InsertPtr_Hook,
                                   &DPA_InsertPtr_Original);

    g_initialized = true;
    return TRUE;
}

void Wh_ModUninit() {
    if (g_primaryTaskListHdpa) {
        SnapshotAndPersist(g_primaryTaskListHdpa);
    }
}

#endif  // TAM_UNIT_TEST
