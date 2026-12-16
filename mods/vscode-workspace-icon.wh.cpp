// ==WindhawkMod==
// @id              vscode-workspace-icon
// @name            VS Code Workspace Icon
// @description     Adds a per-workspace overlay icon to the VS Code taskbar button
// @version         1.0.0
// @author          Yves Goergen
// @github          https://github.com/ygoe
// @homepage        https://ygoe.de/
// @include         Code.exe
// @include         Code - Insiders.exe
// @include         VSCodium.exe
// @compilerOptions -lole32 -lgdi32 -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# VS Code Workspace Icon
Adds an overlay icon to the taskbar button of each VS Code window, so you can
tell windows apart by the folder or workspace they have open.

If the file `.editoricon.ico` exists in the opened folder (or next to the
opened `.code-workspace` file), it is used as the overlay icon. Otherwise a
two-letter icon is generated from the folder name, with a color derived from
the full path.

Ported from the Visual Studio Solution Icon mod (lm-vs-solution-icon).

![Example](https://i.imgur.com/4emR4sn.png)

## Required VS Code setting
VS Code doesn't tell other programs which folder a window has open. This mod
reads it from the window title, so the title must contain the full path.
Add this to your VS Code user `settings.json`:

```json
"window.title": "${dirty}${activeEditorShort}${separator}${rootPath}${separator}${appName}"
```

Any title layout works as long as `${rootPath}` is one of the
`${separator}`-delimited parts and no other full-path variable comes before it. If you
changed `window.titleSeparator`, set the same separator in this mod's settings.

Remote folders (WSL, SSH, containers) get a generated icon. `.editoricon.ico`
is only looked up for local paths.

## Notes
- With combined taskbar buttons, all VS Code windows share one button. The
  button then shows the overlay of the most recently active window. Set
  "Combine taskbar buttons" to "Never" to see one icon per window.
- A folder path that itself contains the separator (` - `) can't be detected.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- separator: " - "
  $name: Title separator
  $description: Must match VS Code's window.titleSeparator setting
- iconFileName: ".editoricon.ico"
  $name: Custom icon file name
  $description: Icon file looked up in the opened folder (or next to the .code-workspace file). Leave empty to always generate an icon.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <shobjidl.h>

#include <atomic>
#include <cwctype>
#include <filesystem>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

// wParam - TRUE to subclass, FALSE to unsubclass
const UINT g_subclassMsg = RegisterWindowMessageW(
    L"Windhawk_SetWindowSubclassFromAnyThread_vscode-workspace-icon");
const UINT g_reapplyMsg =
    RegisterWindowMessageW(L"Windhawk_Reapply_vscode-workspace-icon");
const UINT g_taskbarButtonCreatedMsg =
    RegisterWindowMessageW(L"TaskbarButtonCreated");
const UINT g_taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");

constexpr int kBaseIconSize = 16;

struct Settings {
    std::wstring separator = L" - ";
    std::wstring iconFileName = L".editoricon.ico";
};

std::mutex g_mutex;
Settings g_settings;
// Tracked windows -> workspace path that was last applied to them.
std::unordered_map<HWND, std::wstring> g_windows;
std::atomic<bool> g_unloading{false};

Settings GetSettings() {
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_settings;
}

void LoadSettings() {
    Settings s;
    PCWSTR sep = Wh_GetStringSetting(L"separator");
    if (sep && *sep) {
        s.separator = sep;
    }
    Wh_FreeStringSetting(sep);

    PCWSTR iconFile = Wh_GetStringSetting(L"iconFileName");
    s.iconFileName = iconFile ? iconFile : L"";
    Wh_FreeStringSetting(iconFile);

    std::lock_guard<std::mutex> lock(g_mutex);
    g_settings = s;
}

// ---------------------------------------------------------------------------
// Subclassing from any thread (same technique as lm-vs-solution-icon)

struct SET_WINDOW_SUBCLASS_FROM_ANY_THREAD_PARAM {
    SUBCLASSPROC pfnSubclass;
    UINT_PTR uIdSubclass;
    DWORD_PTR dwRefData;
    BOOL result;
};

LRESULT CALLBACK CallWndProcForWindowSubclass(int nCode, WPARAM wParam,
                                              LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
        if (cwp->message == g_subclassMsg && cwp->wParam) {
            auto* param =
                (SET_WINDOW_SUBCLASS_FROM_ANY_THREAD_PARAM*)cwp->lParam;
            param->result =
                SetWindowSubclass(cwp->hwnd, param->pfnSubclass,
                                  param->uIdSubclass, param->dwRefData);
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

BOOL SetWindowSubclassFromAnyThread(HWND hWnd, SUBCLASSPROC pfnSubclass,
                                    UINT_PTR uIdSubclass,
                                    DWORD_PTR dwRefData) {
    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (threadId == 0) {
        return FALSE;
    }
    if (threadId == GetCurrentThreadId()) {
        return SetWindowSubclass(hWnd, pfnSubclass, uIdSubclass, dwRefData);
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC, CallWndProcForWindowSubclass, nullptr, threadId);
    if (!hook) {
        return FALSE;
    }

    SET_WINDOW_SUBCLASS_FROM_ANY_THREAD_PARAM param{pfnSubclass, uIdSubclass,
                                                    dwRefData, FALSE};
    SendMessageW(hWnd, g_subclassMsg, TRUE, (LPARAM)&param);
    UnhookWindowsHookEx(hook);
    return param.result;
}

// ---------------------------------------------------------------------------
// Title parsing

std::wstring Trim(const std::wstring& s) {
    size_t b = s.find_first_not_of(L" \t\r\n");
    if (b == std::wstring::npos) {
        return L"";
    }
    size_t e = s.find_last_not_of(L" \t\r\n");
    return s.substr(b, e - b + 1);
}

bool IsRemotePath(const std::wstring& s) {
    return !s.empty() && s[0] == L'/';
}

bool LooksLikePath(const std::wstring& s) {
    if (s.size() >= 3 && iswalpha(s[0]) && s[1] == L':' &&
        (s[2] == L'\\' || s[2] == L'/')) {
        return true;  // C:\...
    }
    if (s.size() >= 3 && s[0] == L'\\' && s[1] == L'\\') {
        return true;  // \\server\share
    }
    return s.size() >= 2 && IsRemotePath(s);  // /home/user/... (remote)
}

// Returns the first separator-delimited part of the title that is an absolute
// path, which is ${rootPath} with the recommended window.title setting.
std::wstring WorkspaceFromTitle(const std::wstring& title,
                                const std::wstring& separator) {
    size_t start = 0;
    while (start <= title.size()) {
        size_t end = title.find(separator, start);
        std::wstring part = Trim(title.substr(
            start, end == std::wstring::npos ? std::wstring::npos
                                             : end - start));
        // ${dirty} prefix
        if (!part.empty() && part[0] == L'\u25CF') {
            part = Trim(part.substr(1));
        }
        if (LooksLikePath(part)) {
            return part;
        }
        if (end == std::wstring::npos) {
            break;
        }
        start = end + separator.size();
    }
    return L"";
}

// ---------------------------------------------------------------------------
// Icon generation

// "C:\Source\DevTools\Unclassified.ObjectData" -> "OD"
// "C:\Web\frontfire2" -> "FR", "C:\x\my-project" -> "MP"
std::wstring LettersFromWorkspace(const std::wstring& workspace) {
    std::wstring trimmed = workspace;
    while (trimmed.size() > 1 &&
           (trimmed.back() == L'\\' || trimmed.back() == L'/')) {
        trimmed.pop_back();
    }

    std::filesystem::path path(trimmed);
    std::wstring name;
    std::error_code ec;
    if (!IsRemotePath(trimmed) &&
        std::filesystem::is_regular_file(path, ec)) {
        name = path.stem().wstring();  // MyApp.code-workspace -> MyApp
    } else {
        name = path.filename().wstring();
    }

    // Cut off a "CompanyName." prefix
    size_t dot = name.find_last_of(L'.');
    if (dot != std::wstring::npos && dot + 1 < name.size()) {
        name = name.substr(dot + 1);
    }
    if (name.empty()) {
        return L"";
    }

    std::wstring result(1, name[0]);
    wchar_t second = 0;
    for (size_t i = 1; i < name.size() && !second; i++) {
        if (iswupper(name[i])) {
            second = name[i];  // CamelCase
        }
    }
    for (size_t i = 1; i + 1 < name.size() && !second; i++) {
        if (name[i] == L'-' || name[i] == L'_' || name[i] == L' ') {
            second = name[i + 1];  // kebab-case, snake_case, two words
        }
    }
    if (!second && name.size() > 1) {
        second = name[1];
    }
    if (second) {
        result += second;
    }
    for (auto& c : result) {
        c = towupper(c);
    }
    return result;
}

// Ported from https://github.com/ashmind/SolutionIcon
COLORREF ColorFor(const std::wstring& key) {
    static const COLORREF colors[] = {
        RGB(0x1a, 0xbc, 0x9c), RGB(0x2e, 0xcc, 0x71), RGB(0x34, 0x98, 0xdb),
        RGB(0x9b, 0x59, 0xb6), RGB(0x34, 0x49, 0x5e), RGB(0x16, 0xa0, 0x85),
        RGB(0x27, 0xae, 0x60), RGB(0x29, 0x80, 0xb9), RGB(0x8e, 0x44, 0xad),
        RGB(0x2c, 0x3e, 0x50), RGB(0xf1, 0xc4, 0x0f), RGB(0xe6, 0x7e, 0x22),
        RGB(0x95, 0xa5, 0xa6), RGB(0xf3, 0x9c, 0x12), RGB(0x7f, 0x8c, 0x8d),
    };

    UINT hash = 0;
    for (wchar_t c : key) {
        hash += towlower(c);  // Windows paths are case-insensitive
        hash += (hash << 10);
        hash ^= (hash >> 6);
    }
    hash += (hash << 3);
    hash ^= (hash >> 11);
    hash += (hash << 15);
    return colors[hash % ARRAYSIZE(colors)];
}

HICON CreateLetterIcon(const std::wstring& key, const std::wstring& text,
                       int size) {
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;  // top-down
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    HDC hdc = CreateCompatibleDC(nullptr);
    void* bits = nullptr;
    HBITMAP color =
        hdc ? CreateDIBSection(hdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0)
            : nullptr;
    if (!color) {
        if (hdc) {
            DeleteDC(hdc);
        }
        return nullptr;
    }

    HGDIOBJ oldBitmap = SelectObject(hdc, color);
    RECT rc = {0, 0, size, size};

    HBRUSH bg = CreateSolidBrush(ColorFor(key));
    FillRect(hdc, &rc, bg);
    DeleteObject(bg);

    LOGFONTW lf = {};
    lf.lfHeight = -MulDiv(size, 3, 4);
    lf.lfWeight = FW_BOLD;
    lf.lfQuality = ANTIALIASED_QUALITY;  // no ClearType on a transparent DIB
    wcscpy_s(lf.lfFaceName, L"Segoe UI");
    HFONT font = CreateFontIndirectW(&lf);
    if (font) {
        HGDIOBJ oldFont = SelectObject(hdc, font);
        SetTextColor(hdc, RGB(255, 255, 255));
        SetBkMode(hdc, TRANSPARENT);
        DrawTextW(hdc, text.c_str(), (int)text.size(), &rc,
                  DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_NOPREFIX |
                      DT_NOCLIP);
        SelectObject(hdc, oldFont);
        DeleteObject(font);
    }
    SelectObject(hdc, oldBitmap);
    GdiFlush();

    // GDI leaves alpha at 0; make every pixel opaque.
    DWORD* pixels = (DWORD*)bits;
    for (int i = 0; i < size * size; i++) {
        pixels[i] |= 0xFF000000;
    }

    std::vector<BYTE> maskBits(((size + 15) / 16) * 2 * size, 0);
    HBITMAP mask = CreateBitmap(size, size, 1, 1, maskBits.data());

    ICONINFO ii = {};
    ii.fIcon = TRUE;
    ii.hbmMask = mask;
    ii.hbmColor = color;
    HICON icon = CreateIconIndirect(&ii);

    DeleteObject(mask);
    DeleteObject(color);
    DeleteDC(hdc);
    return icon;
}

HICON LoadCustomIcon(const std::wstring& workspace,
                     const std::wstring& iconFileName, int size) {
    if (iconFileName.empty() || IsRemotePath(workspace)) {
        return nullptr;
    }

    std::error_code ec;
    std::filesystem::path path(workspace);
    if (std::filesystem::is_directory(path, ec)) {
        path /= iconFileName;
    } else if (std::filesystem::is_regular_file(path, ec)) {
        path.replace_filename(iconFileName);  // next to .code-workspace
    } else {
        return nullptr;
    }

    if (!std::filesystem::exists(path, ec)) {
        return nullptr;
    }
    HICON icon = (HICON)LoadImageW(nullptr, path.c_str(), IMAGE_ICON, size,
                                   size, LR_LOADFROMFILE);
    Wh_Log(L"Custom icon %s (loaded: %p)", path.c_str(), icon);
    return icon;
}

// ---------------------------------------------------------------------------
// Taskbar overlay

void SetOverlay(HWND hwnd, const std::wstring& workspace) {
    HRESULT hrInit = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    ITaskbarList3* taskbar = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_TaskbarList, nullptr,
                                  CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(&taskbar));
    if (SUCCEEDED(hr)) {
        hr = taskbar->HrInit();
    }

    if (SUCCEEDED(hr)) {
        HICON icon = nullptr;
        if (!workspace.empty()) {
            UINT dpi = GetDpiForWindow(hwnd);
            int size = MulDiv(kBaseIconSize, dpi ? dpi : 96, 96);

            icon = LoadCustomIcon(workspace, GetSettings().iconFileName, size);
            if (!icon) {
                std::wstring letters = LettersFromWorkspace(workspace);
                if (!letters.empty()) {
                    icon = CreateLetterIcon(workspace, letters, size);
                }
            }
        }

        hr = taskbar->SetOverlayIcon(hwnd, icon,
                                     icon ? workspace.c_str() : nullptr);
        Wh_Log(L"Overlay for %p '%s': 0x%08X", hwnd, workspace.c_str(),
               (unsigned)hr);
        if (icon) {
            DestroyIcon(icon);
        }
    } else {
        Wh_Log(L"TaskbarList unavailable: 0x%08X", (unsigned)hr);
    }

    if (taskbar) {
        taskbar->Release();
    }
    if (SUCCEEDED(hrInit)) {
        CoUninitialize();
    }
}

bool IsVSCodeWindow(HWND hwnd) {
    if (!hwnd || GetParent(hwnd) || GetWindow(hwnd, GW_OWNER)) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId()) {
        return false;
    }
    wchar_t className[64];
    if (!GetClassNameW(hwnd, className, ARRAYSIZE(className))) {
        return false;
    }
    return wcsncmp(className, L"Chrome_WidgetWin_", 17) == 0;
}

// Called on the window's thread.
void UpdateWindowOverlay(HWND hwnd, bool force) {
    wchar_t title[2048];
    int len = GetWindowTextW(hwnd, title, ARRAYSIZE(title));
    std::wstring workspace = WorkspaceFromTitle(
        std::wstring(title, len > 0 ? len : 0), GetSettings().separator);

    {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto it = g_windows.find(hwnd);
        if (it == g_windows.end()) {
            return;
        }
        if (!force && it->second == workspace) {
            return;  // only the active editor changed
        }
        it->second = workspace;
    }

    SetOverlay(hwnd, workspace);
}

void UntrackWindow(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_windows.erase(hwnd);
}

LRESULT CALLBACK WindowSubclassProc(HWND hwnd, UINT msg, WPARAM wParam,
                                    LPARAM lParam, UINT_PTR, DWORD_PTR);

void TrackWindow(HWND hwnd) {
    if (g_unloading) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (!g_windows.emplace(hwnd, L"").second) {
            return;  // already tracked
        }
    }
    if (!SetWindowSubclassFromAnyThread(hwnd, WindowSubclassProc, 0, 0)) {
        UntrackWindow(hwnd);
    }
}

LRESULT CALLBACK WindowSubclassProc(HWND hwnd, UINT msg, WPARAM wParam,
                                    LPARAM lParam, UINT_PTR, DWORD_PTR) {
    if (msg == g_taskbarButtonCreatedMsg || msg == g_taskbarCreatedMsg) {
        LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
        UpdateWindowOverlay(hwnd, true);
        return result;
    }
    if (msg == g_reapplyMsg) {
        UpdateWindowOverlay(hwnd, true);
        return 0;
    }
    if (msg == g_subclassMsg && !wParam) {
        SetOverlay(hwnd, L"");
        UntrackWindow(hwnd);
        RemoveWindowSubclass(hwnd, WindowSubclassProc, 0);
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        UntrackWindow(hwnd);
        RemoveWindowSubclass(hwnd, WindowSubclassProc, 0);
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

std::vector<HWND> TrackedWindows() {
    std::lock_guard<std::mutex> lock(g_mutex);
    std::vector<HWND> result;
    for (const auto& entry : g_windows) {
        result.push_back(entry.first);
    }
    return result;
}

// ---------------------------------------------------------------------------
// Hook: Chromium sets the native title with SetWindowTextW on the UI thread.

using SetWindowTextW_t = decltype(&SetWindowTextW);
SetWindowTextW_t SetWindowTextW_Original;

BOOL WINAPI SetWindowTextW_Hook(HWND hwnd, LPCWSTR text) {
    BOOL result = SetWindowTextW_Original(hwnd, text);
    if (result && !g_unloading && IsVSCodeWindow(hwnd)) {
        TrackWindow(hwnd);
        UpdateWindowOverlay(hwnd, false);
    }
    return result;
}

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM) {
    if (IsVSCodeWindow(hwnd)) {
        TrackWindow(hwnd);
    }
    return TRUE;
}

}  // namespace

BOOL Wh_ModInit() {
    // Only the main (browser) process owns the windows; skip renderer, GPU
    // and utility processes.
    if (wcsstr(GetCommandLineW(), L"--type=")) {
        return FALSE;
    }

    LoadSettings();

    if (!Wh_SetFunctionHook((void*)SetWindowTextW, (void*)SetWindowTextW_Hook,
                            (void**)&SetWindowTextW_Original)) {
        Wh_Log(L"Failed to hook SetWindowTextW");
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    // Pick up windows that existed before the mod was loaded.
    EnumWindows(EnumWindowsProc, 0);
    for (HWND hwnd : TrackedWindows()) {
        SendMessageW(hwnd, g_reapplyMsg, 0, 0);
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    for (HWND hwnd : TrackedWindows()) {
        SendMessageW(hwnd, g_reapplyMsg, 0, 0);
    }
}

void Wh_ModUninit() {
    g_unloading = true;
    for (HWND hwnd : TrackedWindows()) {
        // Clears the overlay and removes the subclass on the window's thread.
        SendMessageW(hwnd, g_subclassMsg, FALSE, 0);
    }
}
