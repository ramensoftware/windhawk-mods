// ==WindhawkMod==
// @id              explorer-view-memory
// @name            Explorer View Memory
// @name:de         Explorer-Ansicht merken
// @description     Stops Ctrl+wheel down at Details and saves views per folder or for all folders
// @description:de  Hält Strg+Mausrad runter bei Details an und speichert Ansichten einzeln oder für alle Ordner
// @version         0.3.0
// @author          Nerdworld
// @github          https://github.com/nerdworldDE
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ladvapi32 -lcomctl32 -lole32 -lshell32 -luuid
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer View Memory

Hold **Ctrl** and scroll down over the File Explorer file pane to reach
**Details**. Further downward scrolling keeps Details selected. Scroll up or
use the **View** menu to pick another layout. Small icons, List, Tiles and
Content go directly to Details on the next downward step.

![Large icons and Details in the same folder](https://raw.githubusercontent.com/nerdworldDE/windhawk-mods/93e1cd2025a3c05234cbdf95cb99ffaaa63e1f61/explorer-view-memory.png)

The mod saves file-system folders' views and icon sizes by path, separately
from Explorer's folder view history. Enable **Use one view for all folders**
to share the last chosen
layout across open File Explorer windows and newly opened folders. The shared
view starts at Details and follows your subsequent changes. Turn the option
off to return to the saved folder views. While the option is on, Explorer's
own view-state saving is paused for those folders. Changes to other view
preferences, such as sorting or column widths, may only last until you
leave the folder.

The mod targets 64-bit Windows 11. Start, Gallery, the desktop and file dialogs
keep their own behavior.

[Large Icons View for File Explorer](https://windhawk.net/mods/explorer-large-icons-view)
applies a preset icon layout. Explorer View Memory follows the layout you
choose, including Details, List and icon views.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- sharedView: false
  $name: Use one view for all folders
  $name:de: Eine Ansicht für alle Ordner
  $description: Apply the last chosen view to open and newly opened folders.
  $description:de: Die zuletzt gewählte Ansicht gilt für offene und neu geöffnete Ordner.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <shlobj.h>
#include <windowsx.h>
#include <wrl/client.h>

#include <atomic>
#include <cstdint>
#include <cwchar>
#include <iterator>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

using Microsoft::WRL::ComPtr;

constexpr UINT kGetShellBrowser = WM_USER + 7;

struct Layout {
    FOLDERVIEWMODE mode = FVM_AUTO;
    int iconSize = -1;

    bool operator==(const Layout&) const = default;

    bool IsValid() const {
        return mode >= FVM_FIRST && mode <= FVM_LAST && iconSize >= -1;
    }
};

struct View {
    ComPtr<IFolderView2> folderView;
    std::wstring storageKey;
    std::optional<Layout> observed;
    std::optional<Layout> beforeShared;
    bool active = false;
    bool restoring = false;
    bool handlingWheel = false;
    bool ownsNoSaveFlag = false;
    int wheelDown = 0;
    DWORD lastWheelTick = 0;
};

using ViewRef = std::shared_ptr<View>;
std::mutex g_windowsMutex;
[[clang::no_destroy]] std::unordered_map<HWND, ViewRef> g_windows;
std::atomic<bool> g_stopping = false;
std::atomic<bool> g_sharedView = false;
uint64_t g_userKeySeed;
wchar_t g_sharedLayoutKey[24];
UINT g_detachMessage;
UINT g_attachMessage;
UINT g_syncMessage;

using UIActivate_t = HRESULT(WINAPI*)(IUnknown*, UINT);
UIActivate_t g_originalUIActivate;
using SwitchLayout_t = void(WINAPI*)(IUnknown*, FOLDERVIEWMODE, int);
SwitchLayout_t g_originalSwitchLayout;
decltype(&DispatchMessageW) g_originalDispatchMessageW;

LRESULT CALLBACK ViewSubclassProc(HWND, UINT, WPARAM, LPARAM, DWORD_PTR);
void QueueExplorerViews(bool currentProcessOnly, UINT message);

bool HasClass(HWND window, PCWSTR name) {
    wchar_t buffer[32];
    return GetClassNameW(window, buffer, std::size(buffer)) != 0 &&
           wcscmp(buffer, name) == 0;
}

ViewRef GetView(HWND window) {
    std::lock_guard lock(g_windowsMutex);
    auto it = g_windows.find(window);
    return it != g_windows.end() ? it->second : nullptr;
}

std::optional<Layout> GetLayout(IFolderView2* view) {
    Layout layout;
    if (FAILED(view->GetViewModeAndIconSize(&layout.mode, &layout.iconSize)) ||
        !layout.IsValid()) {
        return std::nullopt;
    }
    return layout;
}

std::optional<Layout> LoadLayout(PCWSTR key) {
    Layout layout;
    if (Wh_GetBinaryValue(key, &layout, sizeof(layout)) != sizeof(layout) ||
        !layout.IsValid()) {
        return std::nullopt;
    }
    return layout;
}

bool SaveLayout(PCWSTR key, const Layout& layout) {
    return Wh_SetBinaryValue(key, &layout, sizeof(layout));
}

void ApplyLayout(View& view, const Layout& target) {
    if (view.restoring) {
        return;
    }
    view.restoring = true;
    if (GetLayout(view.folderView.Get()) != target) {
        view.folderView->SetViewModeAndIconSize(target.mode, target.iconSize);
    }
    view.observed = GetLayout(view.folderView.Get());
    view.restoring = false;
}

void SuppressNativeViewSave(View& view) {
    DWORD flags = 0;
    if (SUCCEEDED(view.folderView->GetCurrentFolderFlags(&flags)) &&
        !(flags & FWF_NOBROWSERVIEWSTATE)) {
        view.restoring = true;
        view.ownsNoSaveFlag = SUCCEEDED(view.folderView->SetCurrentFolderFlags(
            FWF_NOBROWSERVIEWSTATE, FWF_NOBROWSERVIEWSTATE));
        view.restoring = false;
    }
}

void RestoreNativeViewSave(View& view) {
    if (view.ownsNoSaveFlag) {
        view.restoring = true;
        view.folderView->SetCurrentFolderFlags(FWF_NOBROWSERVIEWSTATE, 0);
        view.restoring = false;
        view.ownsNoSaveFlag = false;
    }
}

void SyncLayout(View& view, bool shared) {
    if (view.restoring) {
        return;
    }
    if (shared) {
        if (!view.beforeShared) {
            view.beforeShared = GetLayout(view.folderView.Get());
            if (!view.beforeShared) {
                return;
            }
            SuppressNativeViewSave(view);
        }
        ApplyLayout(view, LoadLayout(g_sharedLayoutKey).value_or(Layout{FVM_DETAILS, -1}));
    } else {
        auto saved = LoadLayout(view.storageKey.c_str());
        if (auto target = saved ? saved : view.beforeShared) {
            ApplyLayout(view, *target);
        } else {
            view.observed = GetLayout(view.folderView.Get());
        }
        RestoreNativeViewSave(view);
        view.beforeShared.reset();
    }
}

void RememberLayout(HWND window, View& view, bool wheel = false) {
    if (g_stopping || view.restoring || !view.active || !IsWindowVisible(window)) {
        return;
    }
    auto current = GetLayout(view.folderView.Get());
    if (!current || current == view.observed) {
        return;
    }
    if (!g_sharedView) {
        if (SaveLayout(view.storageKey.c_str(), *current)) {
            view.observed = current;
        }
        return;
    }
    if (!view.beforeShared) {
        return;
    }

    // Shell-initiated changes in background windows cannot replace the shared
    // selection. Wheel messages can also target an unfocused window.
    HWND cabinet = GetAncestor(window, GA_ROOT);
    if (!wheel && cabinet != GetAncestor(GetForegroundWindow(), GA_ROOTOWNER)) {
        PostMessageW(window, g_syncMessage, 0, 0);
        return;
    }
    if (SaveLayout(g_sharedLayoutKey, *current)) {
        view.observed = current;
        QueueExplorerViews(false, g_syncMessage);
    }
}

void ActivateView(View& view) {
    if (!view.active || g_sharedView || view.beforeShared) {
        view.active = true;
        SyncLayout(view, g_sharedView);
    }
}

LRESULT CALLBACK ViewSubclassProc(HWND window, UINT message, WPARAM wParam,
                                  LPARAM lParam, DWORD_PTR) {
    ViewRef view;
    if (message == g_detachMessage || message == WM_NCDESTROY) {
        {
            std::lock_guard lock(g_windowsMutex);
            if (auto entry = g_windows.extract(window)) {
                view = std::move(entry.mapped());
            }
        }
        if (message == g_detachMessage) {
            if (view && view->beforeShared) {
                ApplyLayout(*view, *view->beforeShared);
                RestoreNativeViewSave(*view);
            }
            return 0;
        }
    }
    if (message == WM_SHOWWINDOW && wParam && !g_stopping) {
        PostMessageW(window, g_attachMessage, 0, 0);
    }
    return DefSubclassProc(window, message, wParam, lParam);
}

struct FreeShellMemory {
    void operator()(void* ptr) const { CoTaskMemFree(ptr); }
};

std::wstring GetFolderPath(IFolderView2* view) {
    ComPtr<IPersistFolder2> folder;
    PIDLIST_ABSOLUTE rawPidl = nullptr;
    if (FAILED(view->GetFolder(IID_PPV_ARGS(&folder))) ||
        FAILED(folder->GetCurFolder(&rawPidl)) || !rawPidl) {
        return {};
    }
    std::unique_ptr<ITEMIDLIST, FreeShellMemory> pidl(rawPidl);
    PWSTR rawPath = nullptr;
    if (FAILED(SHGetNameFromIDList(pidl.get(), SIGDN_FILESYSPATH, &rawPath)) ||
        !rawPath) {
        return {};
    }
    std::unique_ptr<wchar_t, FreeShellMemory> path(rawPath);
    return path.get();
}

bool InitStorageKeys() {
    alignas(TOKEN_USER) BYTE tokenData[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
    DWORD size = 0;
    if (!GetTokenInformation(GetCurrentProcessToken(), TokenUser, tokenData,
                             sizeof(tokenData), &size)) {
        return false;
    }
    auto* user = reinterpret_cast<const TOKEN_USER*>(tokenData);
    auto* sid = static_cast<const BYTE*>(user->User.Sid);
    g_userKeySeed = 14695981039346656037ull;
    DWORD sidSize = GetLengthSid(user->User.Sid);
    for (DWORD i = 0; i < sidSize; ++i) {
        g_userKeySeed ^= sid[i];
        g_userKeySeed *= 1099511628211ull;
    }
    swprintf(g_sharedLayoutKey, std::size(g_sharedLayoutKey), L"Shared-%016llx",
             static_cast<unsigned long long>(g_userKeySeed));
    return true;
}

// Keep storage names short and compatible with Windhawk's portable INI
// backend, including paths that contain equal signs or non-ASCII characters.
std::wstring FolderStorageKey(const std::wstring& path) {
    std::wstring folded(path.size(), L'\0');
    if (!LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE,
                       path.data(), static_cast<int>(path.size()), folded.data(),
                       static_cast<int>(folded.size()), nullptr, nullptr, 0)) {
        folded = path;
    }
    uint64_t hash = g_userKeySeed;
    for (wchar_t character : folded) {
        hash ^= static_cast<uint16_t>(character);
        hash *= 1099511628211ull;
    }
    wchar_t key[24];
    swprintf(key, std::size(key), L"Folder-%016llx",
             static_cast<unsigned long long>(hash));
    return key;
}

ViewRef AttachView(HWND window, IShellView* shellView) {
    auto view = std::make_shared<View>();
    if (FAILED(shellView->QueryInterface(IID_PPV_ARGS(&view->folderView)))) {
        return {};
    }
    auto path = GetFolderPath(view->folderView.Get());
    if (path.empty()) {
        return {};
    }

    view->storageKey = FolderStorageKey(path);
    std::lock_guard lock(g_windowsMutex);
    if (g_stopping || !WindhawkUtils::SetWindowSubclassFromAnyThread(window, ViewSubclassProc, 0)) {
        return {};
    }
    return g_windows.try_emplace(window, view).first->second;
}

void AttachExistingView(HWND window) {
    if (auto view = GetView(window)) {
        SyncLayout(*view, g_sharedView);
        return;
    }

    // Only query the browser on the GUI thread that owns the folder view.
    for (HWND parent = GetParent(window); parent; parent = GetParent(parent)) {
        if (GetWindowThreadProcessId(parent, nullptr) != GetCurrentThreadId()) {
            return;
        }
        if (!HasClass(parent, L"ShellTabWindowClass") &&
            !HasClass(parent, L"CabinetWClass")) {
            continue;
        }
        auto* browser = reinterpret_cast<IShellBrowser*>(
            SendMessageW(parent, kGetShellBrowser, 0, 0));
        ComPtr<IShellView> shellView;
        HWND activeWindow = nullptr;
        if (browser && SUCCEEDED(browser->QueryActiveShellView(&shellView)) &&
            SUCCEEDED(shellView->GetWindow(&activeWindow)) && activeWindow == window) {
            if (auto view = AttachView(window, shellView.Get())) {
                ActivateView(*view);
            }
            return;
        }
    }
}

BOOL CALLBACK QueueFolderView(HWND window, LPARAM message) {
    if (IsWindowVisible(window) && HasClass(window, L"SHELLDLL_DefView")) {
        PostMessageW(window, static_cast<UINT>(message), 0, 0);
    }
    return TRUE;
}

void QueueExplorerViews(bool currentProcessOnly, UINT message) {
    struct Request {
        bool currentProcessOnly;
        UINT message;
    } request{currentProcessOnly, message};

    EnumWindows([](HWND window, LPARAM data) -> BOOL {
        auto& request = *reinterpret_cast<const Request*>(data);
        DWORD pid = 0;
        GetWindowThreadProcessId(window, &pid);
        if ((!request.currentProcessOnly || pid == GetCurrentProcessId()) &&
            HasClass(window, L"CabinetWClass")) {
            EnumChildWindows(window, QueueFolderView, request.message);
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&request));
}

HRESULT WINAPI UIActivateHook(IUnknown* defView, UINT state) {
    if (g_stopping ||
        (state != SVUIA_DEACTIVATE && state != SVUIA_ACTIVATE_FOCUS &&
         state != SVUIA_ACTIVATE_NOFOCUS)) {
        return g_originalUIActivate(defView, state);
    }

    ComPtr<IShellView> shellView;
    if (FAILED(defView->QueryInterface(IID_PPV_ARGS(&shellView)))) {
        return g_originalUIActivate(defView, state);
    }
    HWND window = nullptr;
    if (state == SVUIA_DEACTIVATE && SUCCEEDED(shellView->GetWindow(&window))) {
        if (auto view = GetView(window)) {
            view->active = false;
            view->wheelDown = 0;
        }
    }

    HRESULT result = g_originalUIActivate(defView, state);
    if (g_stopping || FAILED(result) || state == SVUIA_DEACTIVATE ||
        FAILED(shellView->GetWindow(&window)) ||
        !HasClass(window, L"SHELLDLL_DefView") ||
        !HasClass(GetAncestor(window, GA_ROOT), L"CabinetWClass")) {
        return result;
    }

    auto view = GetView(window);
    if (!view) {
        view = AttachView(window, shellView.Get());
    }
    if (view) {
        ActivateView(*view);
    }
    return result;
}

void WINAPI SwitchLayoutHook(IUnknown* defView, FOLDERVIEWMODE mode, int size) {
    g_originalSwitchLayout(defView, mode, size);
    if (g_stopping) {
        return;
    }
    ComPtr<IShellView> shellView;
    HWND window = nullptr;
    if (SUCCEEDED(defView->QueryInterface(IID_PPV_ARGS(&shellView))) &&
        SUCCEEDED(shellView->GetWindow(&window))) {
        if (auto view = GetView(window); view && !view->handlingWheel) {
            RememberLayout(window, *view);
        }
    }
}

bool NearBottom(const Layout& layout) {
    return layout.mode == FVM_LIST || layout.mode == FVM_TILE ||
           layout.mode == FVM_CONTENT || layout.mode == FVM_SMALLICON ||
           (layout.mode == FVM_ICON && layout.iconSize > 0 &&
            layout.iconSize <= 16);
}

bool HandleWheelDown(View& view, int delta) {
    auto layout = GetLayout(view.folderView.Get());
    if (layout && layout->mode == FVM_DETAILS) {
        view.wheelDown = 0;
        return true;
    }
    if (!layout || !NearBottom(*layout)) {
        view.wheelDown = 0;
        return false;
    }

    // Precision devices may send several messages for a single notch.
    DWORD now = GetTickCount();
    if (now - view.lastWheelTick > 500) {
        view.wheelDown = 0;
    }
    view.lastWheelTick = now;
    view.wheelDown -= delta;
    if (view.wheelDown < WHEEL_DELTA) {
        return true;
    }
    view.wheelDown = 0;
    return SUCCEEDED(view.folderView->SetCurrentViewMode(FVM_DETAILS));
}

HWND ViewUnderWheel(const MSG& message) {
    POINT point{GET_X_LPARAM(message.lParam), GET_Y_LPARAM(message.lParam)};
    HWND underPointer = WindowFromPoint(point);
    if (GetWindowThreadProcessId(underPointer, nullptr) != GetCurrentThreadId() ||
        HasClass(underPointer, L"Edit") || HasClass(message.hwnd, L"Edit")) {
        return {};
    }

    for (HWND window = underPointer; window;
         window = GetAncestor(window, GA_PARENT)) {
        if (HasClass(window, L"SHELLDLL_DefView")) {
            if (message.hwnd == window || IsChild(window, message.hwnd) ||
                IsChild(message.hwnd, window)) {
                return window;
            }
            break;
        }
    }
    return {};
}

LRESULT WINAPI DispatchMessageHook(const MSG* message) {
    if (g_stopping || !message) {
        return g_originalDispatchMessageW(message);
    }
    if (message->message == g_attachMessage || message->message == g_syncMessage) {
        if (HasClass(message->hwnd, L"SHELLDLL_DefView") &&
            HasClass(GetAncestor(message->hwnd, GA_ROOT), L"CabinetWClass")) {
            if (message->message == g_attachMessage) {
                AttachExistingView(message->hwnd);
            } else if (auto view = GetView(message->hwnd); view && g_sharedView) {
                SyncLayout(*view, true);
            }
        }
        return 0;
    }
    if (message->message != WM_MOUSEWHEEL ||
        !(GET_KEYSTATE_WPARAM(message->wParam) & MK_CONTROL)) {
        return g_originalDispatchMessageW(message);
    }

    HWND window = ViewUnderWheel(*message);
    auto view = window ? GetView(window) : nullptr;
    if (!view || !view->active || view->restoring || view->handlingWheel) {
        return g_originalDispatchMessageW(message);
    }
    view->handlingWheel = true;
    int delta = GET_WHEEL_DELTA_WPARAM(message->wParam);
    if (delta < 0 && HandleWheelDown(*view, delta)) {
        view->handlingWheel = false;
        RememberLayout(window, *view, true);
        return 0;
    }
    if (delta > 0) {
        view->wheelDown = 0;
    }

    LRESULT result = g_originalDispatchMessageW(message);
    view->handlingWheel = false;
    RememberLayout(window, *view, true);
    return result;
}

}  // namespace

BOOL Wh_ModInit() {
    if (!InitStorageKeys()) {
        return FALSE;
    }
    g_sharedView = Wh_GetIntSetting(L"sharedView") != 0;
    g_detachMessage = RegisterWindowMessageW(L"Windhawk.ExplorerViewMemory.Detach");
    g_attachMessage = RegisterWindowMessageW(L"Windhawk.ExplorerViewMemory.Attach");
    g_syncMessage = RegisterWindowMessageW(L"Windhawk.ExplorerViewMemory.Sync");
    HMODULE shell32 = GetModuleHandleW(L"shell32.dll");
    if (!g_detachMessage || !g_attachMessage || !g_syncMessage || !shell32) {
        return FALSE;
    }
    // On x64 the IShellView implementation uses the unified Windows ABI.
    const WindhawkUtils::SYMBOL_HOOK shell32DllHooks[] = {
        {{L"public: virtual long __cdecl CDefView::UIActivate(unsigned int)",
          L"long __cdecl CDefView::UIActivate(unsigned int)"},
         &g_originalUIActivate, UIActivateHook},
        {{L"private: void __cdecl CDefView::_SwitchToViewModeAndIconSize(enum FOLDERVIEWMODE,int)",
          L"void __cdecl CDefView::_SwitchToViewModeAndIconSize(enum FOLDERVIEWMODE,int)"},
         &g_originalSwitchLayout, SwitchLayoutHook},
    };
    if (!WindhawkUtils::HookSymbols(shell32, shell32DllHooks,
                                    std::size(shell32DllHooks))) {
        Wh_Log(L"Couldn't resolve Explorer view symbols in shell32.dll");
        return FALSE;
    }
    return WindhawkUtils::SetFunctionHook(DispatchMessageW,
                                          DispatchMessageHook,
                                          &g_originalDispatchMessageW);
}

void Wh_ModAfterInit() {
    QueueExplorerViews(true, g_attachMessage);
}

void Wh_ModSettingsChanged() {
    g_sharedView = Wh_GetIntSetting(L"sharedView") != 0;
    QueueExplorerViews(true, g_attachMessage);
}

void Wh_ModBeforeUninit() {
    g_stopping = true;
    std::vector<HWND> windows;
    {
        std::lock_guard lock(g_windowsMutex);
        for (const auto& entry : g_windows) {
            windows.push_back(entry.first);
        }
    }
    for (HWND window : windows) {
        SendMessageW(window, g_detachMessage, 0, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, ViewSubclassProc);
    }
}

void Wh_ModUninit() {
    std::lock_guard lock(g_windowsMutex);
    if (g_windows.empty()) {
        decltype(g_windows){}.swap(g_windows);
    }
}
