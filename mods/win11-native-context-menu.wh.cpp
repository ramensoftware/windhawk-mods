// ==WindhawkMod==
// @id              win11-native-context-menu
// @name            Windows 11 Native Shortcut Context Menu
// @description     Show the Windows 11 Explorer context menu for launcher shortcuts at the cursor.
// @version         0.1.0
// @author          qu1516
// @github          https://github.com/qu1516
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -lshell32 -luuid
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Windows 11 native context menu for launchers

[Project source and Chinese documentation](https://github.com/qu1516/win11-native-context-menu) · MIT

How can a custom dock or desktop launcher show the modern Windows 11 right-click menu for a shortcut, including the XAML toolbar and **Show more options**, without opening a visible File Explorer window?

This single-file Windhawk mod runs inside the x64 desktop Explorer process. A launcher sends the absolute path of one local `.lnk` or `.url` file. Explorer presents the real menu at the cursor. The desktop's own right-click behavior is unchanged. This is an integration example. You supply the launcher.

## Quick start

1. Use a disposable Windows 11 x64 test session. The code relies on undocumented COM interfaces. A Windows update can break the ABI or crash Explorer.
2. In the source, search for **ExampleLauncher**. The default caller is `%LOCALAPPDATA%\Programs\ExampleLauncher\ExampleLauncher.exe`. Place a test shortcut directly in `%LOCALAPPDATA%\ExampleLauncher\Shortcuts`. Adapt both locations together for your app. Keep the directory and extension checks.
3. Paste the entire `.wh.cpp` into Windhawk's local mod editor, compile and enable. The header provides the target process, architecture and linker flags. No launcher, binary or Windows DLL is bundled.
4. Call the following from your app's right-button release handler. Pass its actual window handle and the shortcut path, including the extension. Keep the caller alive until dismissal.

```cpp
#include <windows.h>
#include <string>

bool RequestNativeMenu(HWND owner, const std::wstring& shortcut) {
    HWND host = FindWindowW(L"NativeShortcutMenu.Host.v1", nullptr);
    DWORD shell = 0, server = 0;
    GetWindowThreadProcessId(GetShellWindow(), &shell);
    GetWindowThreadProcessId(host, &server);
    if (!host || !shell || server != shell || shortcut.size() >= MAX_PATH)
        return false;
    COPYDATASTRUCT request{0x4E534D31,
        static_cast<DWORD>((shortcut.size() + 1) * sizeof(wchar_t)),
        const_cast<wchar_t*>(shortcut.c_str())};
    DWORD_PTR accepted = 0;
    AllowSetForegroundWindow(server);
    return SendMessageTimeoutW(host, WM_COPYDATA, reinterpret_cast<WPARAM>(owner),
        reinterpret_cast<LPARAM>(&request), SMTO_ABORTIFHUNG, 500, &accepted)
        && accepted == 1;
}
```

## Integration contract

| Signal | Meaning |
| --- | --- |
| WM_COPYDATA with tag `0x4E534D31` | One NUL-terminated UTF-16 path, byte count includes the terminator. Only one request can be active. |
| Reply 1 | Queued. The view still has to find and verify the selected file. |
| `GetPropW(host, L"NativeShortcutMenu.Active")` | Nonzero during preparation and display. Poll on a UI timer, with a timeout. |
| `NativeShortcutMenu.Command` | Last routed numeric ID. Read after Active clears and before another request. Zero can also mean a command handled internally by Explorer. |
| `PostMessageW(host, WM_APP + 8, 0, 0)` | Ask the host to dismiss the current menu. |

Your launcher handles inline rename (`0x7913`) and paste (`0x791B`). For paste, use your shortcut directory as the destination and validate clipboard contents. The mod does not rename or paste files itself. Command IDs are build-dependent. A caller-supplied HWND and an executable path check are not authentication. Do not grant privileges based on this IPC or accept arbitrary paths from untrusted clients.

## Why does the menu close without running a command?

- **Site::QueryService** supplies the shell context menu presenter to a hidden `IExplorerBrowser`. Reuse one presenter per STA. Recreating it on each request can cause subsequent menus to fall back to classic style.
- **target** selects one file through `IShellView`, compares `SIGDN_FILESYSPATH` to the request, then posts `WM_CONTEXTMENU` to the shell view.
- **Router::GetWindow** exposes the host through `IOleWindow`. On the tested shell, XAML sends `FILE_EXPLORER_CONTEXTMENU_INVOKEMENUITEM` synchronously. The window procedure forwards the selected ID in wParam to `Presenter::Invoke`. Missing this step can leave only the cancellation callback, Invoke(0). Never infer a command from cursor coordinates.
- **Router::Invoke** routes shell commands, resolves shortcut targets for Open file location and Run as administrator, and delegates view-specific editing to the caller. **DispatchScope** protects against nested timer callbacks during shell operations.

## Verification and limits

Test a disposable shortcut. Open Properties, dismiss with Esc, then repeat on a second file. Check the selected file for Open file location and the actual clipboard text for Copy as path. Verify Show more options opens a classic menu. Pinning, favorites, compression and deletion have real effects. Administrator launch follows Windows elevation policy.

The original integration was tested with Windows 11 x64 shortcuts. The standalone source uses new sample paths and IPC names and was compile-checked separately. Menu availability varies by file type, installed shell extensions and Windows build. This project does not implement the desktop background menu or a multi-selection menu.
*/
// ==/WindhawkModReadme==

#include <shlobj.h>
#include <string>
#include <windows.h>
// SPDX-License-Identifier: MIT
/*
MIT License

Copyright (c) 2026 Native Shortcut Menu contributors

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
static const wchar_t cls[] = L"NativeShortcutMenu.Host.v1";
static HANDLE quitEvent, worker;
static IExplorerBrowser *browser;
static IShellView *view;
static HWND host;
static POINT cursor;
static std::wstring path;
static ULONGLONG started;
static bool showing;
// Undocumented Windows 11 COM interfaces. Preserve method order and verify on OS updates.
static const GUID presenterId = {0x37a472f7, 0x63cf, 0x4ccf, {0xa8, 0x8b, 0x52, 0x31, 0xa3, 0xc7, 0xd8, 0xb6}};
static const GUID presenterClass = {0x86ca1aa0, 0x34aa, 0x4e8b, {0xa5, 0x09, 0x50, 0xc9, 0x05, 0xba, 0xe2, 0xa2}};
struct Presenter : IUnknown
{
    virtual HRESULT STDMETHODCALLTYPE Initialize(BOOL, IUnknown *, HWND, int) = 0;
    virtual HRESULT STDMETHODCALLTYPE Prepare(int, IUnknown *, POINT, IContextMenu *, UINT, UINT, BOOL, const void *,
                                              GUID, IShellItem *) = 0;
    virtual void STDMETHODCALLTYPE Show(HMENU, int, GUID) = 0;
    virtual void STDMETHODCALLTYPE Dismiss(LPCWSTR) = 0;
    virtual BOOL STDMETHODCALLTYPE IsOpen() = 0;
    virtual void STDMETHODCALLTYPE Invoke(UINT id) = 0;
};
static Presenter *modern;
static bool observed, pasteKey;
static unsigned dispatchDepth;
struct DispatchScope
{
    DispatchScope()
    {
        ++dispatchDepth;
    }
    ~DispatchScope()
    {
        --dispatchDepth;
    }
};
static const GUID callbackId = {0x9a19ddcf, 0x9ed4, 0x4a18, {0x89, 0xde, 0xc3, 0xb4, 0xdd, 0x1d, 0x7a, 0xe3}};
struct ViewCommands : IUnknown
{
    virtual void STDMETHODCALLTYPE Invoke(IContextMenu *, IShellItemArray *, HMENU, UINT, POINT) = 0;
    virtual void STDMETHODCALLTYPE Dismiss() = 0;
    virtual void STDMETHODCALLTYPE Expand(POINT, BOOL, GUID *, GUID *, BOOL) = 0;
    virtual void STDMETHODCALLTYPE Focus() = 0;
};
// A single XAML presenter belongs to the STA. Route its callbacks to the current view.
static UINT invokeMessage;
struct Router : ViewCommands, IOleWindow
{
    HRESULT STDMETHODCALLTYPE GetWindow(HWND *out) override
    {
        if (!out)
            return E_POINTER;
        *out = host;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE ContextSensitiveHelp(BOOL) override
    {
        return E_NOTIMPL;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void **out) override
    {
        if (id == IID_IOleWindow)
        {
            *out = static_cast<IOleWindow *>(this);
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        if (id != IID_IUnknown && id != callbackId)
        {
            return view ? view->QueryInterface(id, out) : E_NOINTERFACE;
        }
        *out = static_cast<ViewCommands *>(this);
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override
    {
        return 2;
    }
    ULONG STDMETHODCALLTYPE Release() override
    {
        return 1;
    }
    template <class Fn> void forward(Fn f)
    {
        ViewCommands *current = nullptr;
        if (view && SUCCEEDED(view->QueryInterface(callbackId, (void **)&current)))
        {
            f(current);
            current->Release();
        }
    }
    void STDMETHODCALLTYPE Invoke(IContextMenu *cm, IShellItemArray *a, HMENU m, UINT id, POINT p) override
    {
        DispatchScope busy;
        // The hidden view cannot expose its inline editor. Let the visible tile edit.
        if (!pasteKey)
            SetPropW(host, L"NativeShortcutMenu.Command", reinterpret_cast<HANDLE>(static_cast<UINT_PTR>(id)));
        // Paste into the category rather than passing clipboard data to the linked app.
        if (id == 0x7913 || id == 0x791b)
            return;
        // The shell view allocates standard context commands starting at 0x7901.
        if (cm && id >= 0x7901 && id <= 0x7aff)
        {
            wchar_t verb[128] = {};
            if (SUCCEEDED(cm->GetCommandString(id - 0x7901, GCS_VERBW, nullptr, (LPSTR)verb, 127)))
            {
                bool elevate = !_wcsicmp(verb, L"runas");
                if (elevate || !_wcsicmp(verb, L"opencontaining"))
                {
                    IShellLinkW *link = nullptr;
                    IPersistFile *file = nullptr;
                    PIDLIST_ABSOLUTE target = nullptr;
                    std::wstring exe(32768, 0), args(32768, 0), dir(32768, 0);
                    if (SUCCEEDED(
                            CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&link))))
                    {
                        if (SUCCEEDED(link->QueryInterface(IID_PPV_ARGS(&file))))
                        {
                            if (SUCCEEDED(file->Load(path.c_str(), STGM_READ)))
                            {
                                if (elevate)
                                {
                                    link->GetPath(exe.data(), (int)exe.size(), nullptr, 0);
                                    link->GetArguments(args.data(), (int)args.size());
                                    link->GetWorkingDirectory(dir.data(), (int)dir.size());
                                }
                                else
                                    link->GetIDList(&target);
                            }
                            file->Release();
                        }
                        link->Release();
                    }
                    if (elevate && exe[0])
                    {
                        SHELLEXECUTEINFOW launch = {sizeof(launch)};
                        launch.hwnd = host;
                        launch.lpVerb = L"runas";
                        launch.lpFile = exe.c_str();
                        launch.lpParameters = args[0] ? args.c_str() : nullptr;
                        launch.lpDirectory = dir[0] ? dir.c_str() : nullptr;
                        launch.nShow = SW_SHOWNORMAL;
                        launch.fMask = SEE_MASK_NOASYNC;
                        ShellExecuteExW(&launch);
                        return;
                    }
                    if (target)
                    {
                        auto hr = SHOpenFolderAndSelectItems(target, 0, nullptr, 0);
                        CoTaskMemFree(target);
                        if (SUCCEEDED(hr))
                            return;
                    }
                }
                if (!_wcsicmp(verb, L"pintohomefile") || !_wcsicmp(verb, L"unpinfromhomefile") ||
                    !_wcsicmp(verb, L"PinToStartScreen") || !_wcsicmp(verb, L"UnpinFromStartScreen") ||
                    !_wcsicmp(verb, L"copyaspath"))
                {
                    CMINVOKECOMMANDINFO info = {sizeof(info)};
                    info.fMask = CMIC_MASK_NOASYNC;
                    info.hwnd = host;
                    info.nShow = SW_SHOWNORMAL;
                    info.lpVerb = MAKEINTRESOURCEA(id - 0x7901);
                    cm->InvokeCommand(&info);
                    return;
                }
            }
        }
        forward([&](auto c) { c->Invoke(cm, a, m, id, p); });
    }
    void STDMETHODCALLTYPE Dismiss() override
    {
        forward([](auto c) { c->Dismiss(); });
    }
    void STDMETHODCALLTYPE Expand(POINT p, BOOL b, GUID *i, GUID *j, BOOL x) override
    {
        forward([&](auto c) { c->Expand(p, b, i, j, x); });
    }
    void STDMETHODCALLTYPE Focus() override
    {
        forward([](auto c) { c->Focus(); });
    }
} router;

struct Site : IServiceProvider
{
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void **out) override
    {
        *out = nullptr;
        if (id != IID_IUnknown && id != IID_IServiceProvider)
            return E_NOINTERFACE;
        *out = static_cast<IServiceProvider *>(this);
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override
    {
        return 2;
    }
    ULONG STDMETHODCALLTYPE Release() override
    {
        return 1;
    }
    HRESULT STDMETHODCALLTYPE QueryService(REFGUID sid, REFIID iid, void **out) override
    {
        *out = nullptr;
        const GUID service = {0xb306c5b1, 0xb4f2, 0x473c, {0xb6, 0xff, 0x70, 0x1b, 0x24, 0x6c, 0xe2, 0xd2}};
        if (sid != presenterId && sid != service)
            return E_NOINTERFACE;

        if (!modern)
        {
            Presenter *m = nullptr;
            auto hr = CoCreateInstance(presenterClass, nullptr, CLSCTX_INPROC_SERVER, presenterId, (void **)&m);
            if (FAILED(hr))
                return hr;
            hr = m->Initialize(TRUE, static_cast<ViewCommands *>(&router), host, 1);
            if (FAILED(hr))
            {
                m->Release();
                return hr;
            }
            modern = m;
        }
        return modern->QueryInterface(iid, out);
    }
} site;

static BOOL CALLBACK detectMenu(HWND h, LPARAM data)
{
    if (!IsWindowVisible(h))
        return TRUE;
    wchar_t name[96] = {};
    GetClassNameW(h, name, 96);
    if (!wcscmp(name, L"#32768") || wcsstr(name, L"PopupWindowSiteBridge") || wcsstr(name, L"Xaml_WindowedPopupClass"))
    {
        *reinterpret_cast<bool *>(data) = true;
        return FALSE;
    }
    return TRUE;
}
static bool menuVisible()
{
    bool result = false;
    EnumThreadWindows(GetCurrentThreadId(), detectMenu, reinterpret_cast<LPARAM>(&result));
    return result;
}
static void reset()
{
    DispatchScope resetting;
    if (host)
        KillTimer(host, 1);
    if (modern && modern->IsOpen())
        modern->Dismiss(L"NativeShortcutMenu closed");
    if (host)
        ShowWindow(host, SW_HIDE);
    if (view)
    {
        view->Release();
        view = nullptr;
    }
    if (browser)
    {
        browser->Destroy();
        browser->Release();
        browser = nullptr;
    }
    RemovePropW(host, L"NativeShortcutMenu.Active");
    path.clear();
    showing = false;
}
static bool allowed(const wchar_t *file)
{
    wchar_t local[MAX_PATH];
    if (FAILED(SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr, 0, local)))
        return false;
    // Accept direct children of one local application folder only.
    std::wstring root = std::wstring(local) + L"\\ExampleLauncher\\Shortcuts\\";
    std::wstring name(file);
    if (name.size() < root.size() + 5 || _wcsnicmp(name.c_str(), root.c_str(), root.size()))
        return false;
    auto part = name.substr(root.size());
    if (part.find_first_of(L"/\\:") != std::wstring::npos)
        return false;
    for (auto dir : {std::wstring(local) + L"\\ExampleLauncher", std::wstring(local) + L"\\ExampleLauncher\\Shortcuts"})
    {
        DWORD flags = GetFileAttributesW(dir.c_str());
        if (flags == INVALID_FILE_ATTRIBUTES || !(flags & FILE_ATTRIBUTE_DIRECTORY) ||
            (flags & FILE_ATTRIBUTE_REPARSE_POINT))
            return false;
    }
    auto ext = name.c_str() + name.size() - 4;
    if (_wcsicmp(ext, L".lnk") && _wcsicmp(ext, L".url"))
        return false;
    auto attr = GetFileAttributesW(file);
    return attr != INVALID_FILE_ATTRIBUTES && !(attr & (FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY));
}
static bool prepare()
{
    if (FAILED(CoCreateInstance(CLSID_ExplorerBrowser, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&browser))))
        return false;

    IObjectWithSite *bridge = nullptr;
    if (SUCCEEDED(browser->QueryInterface(IID_PPV_ARGS(&bridge))))
    {
        bridge->SetSite(&site);
        bridge->Release();
    }
    RECT rect = {0, 0, 420, 300};
    FOLDERSETTINGS fs = {FVM_DETAILS, FWF_SINGLESEL | FWF_NOHEADERINALLVIEWS | FWF_NOGROUPING};
    browser->SetOptions((EXPLORER_BROWSER_OPTIONS)(EBO_NOTRAVELLOG | EBO_NOPERSISTVIEWSTATE | EBO_NOWRAPPERWINDOW));
    if (FAILED(browser->Initialize(host, &rect, &fs)))
        return false;
    auto folder = path.substr(0, path.find_last_of(L'\\'));
    auto pidl = ILCreateFromPathW(folder.c_str());
    if (!pidl)
        return false;
    HRESULT result = browser->BrowseToIDList(pidl, SBSP_ABSOLUTE);
    ILFree(pidl);
    return SUCCEEDED(result);
}
// Wait for enumeration. Never show a menu for an unverified selection.
static bool target()
{
    if (!browser || path.empty())
        return false;
    if (!view && FAILED(browser->GetCurrentView(IID_PPV_ARGS(&view))))
        return false;
    auto pidl = ILCreateFromPathW(path.c_str());
    if (!pidl)
        return false;
    HRESULT result =
        view->SelectItem(ILFindLastID(pidl), SVSI_SELECT | SVSI_FOCUSED | SVSI_DESELECTOTHERS | SVSI_ENSUREVISIBLE);
    ILFree(pidl);
    if (FAILED(result))
        return false;
    IShellItemArray *items = nullptr;
    if (FAILED(view->GetItemObject(SVGIO_SELECTION, IID_PPV_ARGS(&items))))
        return false;
    DWORD count = 0;
    IShellItem *file = nullptr;
    PWSTR actual = nullptr;
    bool match = false;
    if (SUCCEEDED(items->GetCount(&count)) && count == 1 && SUCCEEDED(items->GetItemAt(0, &file)))
    {
        if (SUCCEEDED(file->GetDisplayName(SIGDN_FILESYSPATH, &actual)))
        {
            match = !_wcsicmp(actual, path.c_str());
            CoTaskMemFree(actual);
        }
        file->Release();
    }
    items->Release();
    if (!match)
        return false;
    HWND v = nullptr;
    view->GetWindow(&v);
    if (!v)
        return false;
    auto list = FindWindowExW(v, nullptr, L"DirectUIHWND", nullptr);
    if (!list)
        return false;
    SetWindowPos(host, HWND_TOP, cursor.x - 40, cursor.y - 34, 420, 300, SWP_SHOWWINDOW);
    SetForegroundWindow(host);
    observed = false;
    SetFocus(list);
    showing = true;
    started = GetTickCount64();
    return PostMessageW(v, WM_CONTEXTMENU, (WPARAM)list, -1);
}
static LRESULT CALLBACK handler(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    // XAML sends the chosen menu ID synchronously to the callback's IOleWindow.
    if (invokeMessage && msg == invokeMessage)
    {
        if (showing && view && modern && wp && wp <= 0xffff && !lp && InSendMessageEx(nullptr) == ISMEX_NOSEND &&
            modern->IsOpen())
            modern->Invoke(static_cast<UINT>(wp));
        return 0;
    }
    // The sender HWND is supplied by the caller. This check is not authentication.
    if (msg == WM_COPYDATA)
    {
        auto d = (COPYDATASTRUCT *)lp;
        if (dispatchDepth || !path.empty() || !d || d->dwData != 0x4E534D31 || d->cbData < 8 ||
            d->cbData > MAX_PATH * 2 || d->cbData % 2 || !d->lpData)
            return 0;
        auto name = (const wchar_t *)d->lpData;
        if (name[d->cbData / 2 - 1] || wcslen(name) + 1 != d->cbData / 2 || !allowed(name))
            return 0;
        DWORD id = 0;
        GetWindowThreadProcessId((HWND)wp, &id);
        HANDLE app = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, id);
        if (!app)
            return 0;
        wchar_t exe[MAX_PATH], local[MAX_PATH];
        DWORD len = MAX_PATH;
        BOOL ok = QueryFullProcessImageNameW(app, 0, exe, &len);
        CloseHandle(app);
        if (!ok || FAILED(SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr, 0, local)) ||
            _wcsicmp(exe, (std::wstring(local) + L"\\Programs\\ExampleLauncher\\ExampleLauncher.exe").c_str()))
            return 0;
        if (!GetCursorPos(&cursor))
            return 0;
        pasteKey = false;
        RemovePropW(h, L"NativeShortcutMenu.Command");
        if (!SetPropW(h, L"NativeShortcutMenu.Active", (HANDLE)1))
            return 0;
        path = name;
        started = GetTickCount64();
        PostMessageW(h, WM_APP + 7, 0, 0);
        return 1;
    }
    if (msg == WM_APP + 7 && !path.empty() && !browser)
    {
        if (!prepare())
        {
            reset();
            return 0;
        }
        SetTimer(h, 1, 50, nullptr);
        return 0;
    }
    if (msg == WM_TIMER && wp == 1)
    {
        if (dispatchDepth)
            return 0;
        KillTimer(h, 1);
        // KillTimer cannot retract an already queued WM_TIMER. Shell commands pump
        // messages, so stale ticks must not dereference a released browser.
        if (!browser || path.empty())
            return 0;
        DispatchScope tick;
        if (!showing)
        {
            if (GetTickCount64() - started > 2200)
            {
                reset();
                return 0;
            }
            target();
        }
        else
        {
            auto age = GetTickCount64() - started;
            bool visible = menuVisible();
            if (visible)
                observed = true;
            if (!visible && (observed || age > 2200))
            {
                reset();
                return 0;
            }
        }
        SetTimer(h, 1, showing ? 75 : 60, nullptr);
        return 0;
    }
    if (msg == WM_APP + 8 && showing)
    {
        if (modern && modern->IsOpen())
            modern->Dismiss(L"Dock click");
        EndMenu();
        return 0;
    }
    if (msg == WM_CLOSE)
    {
        ShowWindow(h, SW_HIDE);
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}
static DWORD WINAPI threadProc(void *)
{
    DWORD shell = 0;
    while (!GetShellWindow())
        if (WaitForSingleObject(quitEvent, 500) != WAIT_TIMEOUT)
            return 0;
    GetWindowThreadProcessId(GetShellWindow(), &shell);
    if (shell != GetCurrentProcessId())
        return 0;
    if (FAILED(OleInitialize(nullptr)))
        return 1;
    using DpiFn = DPI_AWARENESS_CONTEXT(WINAPI *)(DPI_AWARENESS_CONTEXT);
    auto dpi = (DpiFn)GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext");
    if (dpi)
        dpi(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    invokeMessage = RegisterWindowMessageW(L"FILE_EXPLORER_CONTEXTMENU_INVOKEMENUITEM");
    if (!invokeMessage)
    {
        OleUninitialize();
        return 3;
    }
    WNDCLASSW wc = {};
    wc.lpfnWndProc = handler;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = cls;
    if (!RegisterClassW(&wc))
    {
        OleUninitialize();
        return 2;
    }
    host = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_TRANSPARENT, cls, L"", WS_POPUP, 0, 0, 420, 300,
                           nullptr, nullptr, wc.hInstance, nullptr);
    SetLayeredWindowAttributes(host, 0, 0, LWA_ALPHA);
    while (host && MsgWaitForMultipleObjects(1, &quitEvent, FALSE, INFINITE, QS_ALLINPUT) == WAIT_OBJECT_0 + 1)
    {
        MSG m;
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE))
        {
            if (m.hwnd == host && m.message == invokeMessage)
                continue;
            // Some executable shortcuts omit Paste when the clipboard requests MOVE.
            if (showing && m.message == WM_KEYDOWN && m.wParam == 'V' && (GetKeyState(VK_CONTROL) & 0x8000) && modern &&
                modern->IsOpen() && IsClipboardFormatAvailable(CF_HDROP))
            {
                pasteKey = true;
                SetPropW(host, L"NativeShortcutMenu.Command", (HANDLE)0x791b);
                modern->Dismiss(L"Paste shortcuts");
                continue;
            }
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
    }
    reset();
    if (modern)
        modern->Release();
    DestroyWindow(host);
    UnregisterClassW(cls, wc.hInstance);
    OleUninitialize();
    return 0;
}
BOOL Wh_ModInit()
{

    quitEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!quitEvent)
        return FALSE;
    worker = CreateThread(nullptr, 0, threadProc, nullptr, 0, nullptr);
    if (!worker)
    {
        CloseHandle(quitEvent);
    }
    return worker != nullptr;
}
void Wh_ModUninit()
{
    SetEvent(quitEvent);
    if (host)
        PostMessageW(host, WM_CANCELMODE, 0, 0);
    WaitForSingleObject(worker, INFINITE);
    CloseHandle(worker);
    CloseHandle(quitEvent);
}

