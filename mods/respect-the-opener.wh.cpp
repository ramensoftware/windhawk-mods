// ==WindhawkMod==
// @id              respect-the-opener
// @name            Respect the Opener
// @description     A new window opens on the virtual desktop and screen of whoever opened it, not over your work
// @version         1.0.10
// @author          eccs0103
// @github          https://github.com/eccs0103
// @include         *
// @license         Apache-2.0
// @compilerOptions -ldwmapi -lole32 -lshell32 -luuid -ladvapi32 -lshlwapi -loleaut32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Respect the Opener

Windows opens every new window on the virtual desktop you are viewing, whoever asked for it.
A script, a build or an AI agent that works on another desktop puts its windows on top of your work and takes your typing.
A link you click can do the opposite: it becomes a tab in a browser window on another desktop.

![On the left the window of a script covers your document, on the right it opens on desktop 2 and you keep typing](https://raw.githubusercontent.com/eccs0103/respect-the-opener/main/assets/demonstration.gif)

With this mod a new window opens on the desktop and screen of the window it was opened from.

- A script in a terminal on desktop 2 starts a program: the program opens on desktop 2, and your typing stays where it is.
- You click a link on desktop 3 and your browser is open only on desktop 2: the link opens in a new browser window on desktop 3.
- A program on your left screen opens a file: the new window opens on the left screen.

What you start from the taskbar, the Start menu or the desktop opens in front of you, as before.

## Programs that reuse a window

Some programs open a new tab in a window they already have, also when that window is on another desktop.
Only the program itself can open a new window instead, so the mod starts it with the program's own option for that.
The settings list these programs. Add your own there if it has such an option.
Firefox skips its windows on other desktops by itself, so it is not in the list.

## Limits

Apps from the Microsoft Store are started by Windows itself, so the program that asks for one leaves a note for it.
A few programs ask in a way the mod does not see. Then the app opens as before.

One program can have windows on both desktops.
When its window on the other desktop opens something by itself while you use the one in front of you, the new window opens in front of you.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- programs:
  - - name: msedge.exe
      $name: Program
    - option: --new-window
      $name: Option
  - - name: chrome.exe
    - option: --new-window
  - - name: brave.exe
    - option: --new-window
  - - name: vivaldi.exe
    - option: --new-window
  - - name: opera.exe
    - option: --new-window
  - - name: Code.exe
    - option: --new-window
  $name: Programs that reuse a window
  $description: The program's own option that opens a new window. It is used only when the program has no window in front of you, or when a program on another desktop asks.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <appmodel.h>
#include <dwmapi.h>
#include <exdisp.h>
#include <shellapi.h>
#include <propkey.h>
#include <shldisp.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <tlhelp32.h>
#include <windhawk_utils.h>
#include <winrt/base.h>

#include <algorithm>
#include <atomic>
#include <cwchar>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

// A window of any program, read from outside.
class Window
{
public:
	static DWORD Process(HWND window)
	{
		DWORD process = 0;
		GetWindowThreadProcessId(window, &process);
		return process;
	}

	// On a virtual desktop you are not viewing.
	static bool IsAway(HWND window)
	{
		DWORD cloak = 0;
		return SUCCEEDED(DwmGetWindowAttribute(window, DWMWA_CLOAKED, &cloak, sizeof(cloak))) && (cloak & DWM_CLOAKED_SHELL) != 0;
	}

	// A window of its own: not a part of another one, and not a menu, a tooltip or another small helper.
	static bool IsOwn(DWORD style, DWORD extended, HWND owner)
	{
		if ((style & WS_CHILD) != 0 || (extended & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) != 0) return false;
		return (style & WS_CAPTION) == WS_CAPTION || (extended & WS_EX_APPWINDOW) != 0 || (owner == nullptr && (extended & WS_EX_TOPMOST) == 0);
	}

	static bool IsOwn(HWND window)
	{
		return IsOwn(GetWindowLongW(window, GWL_STYLE), GetWindowLongW(window, GWL_EXSTYLE), GetWindow(window, GW_OWNER));
	}

	// The windows you can work with, the last used first.
	static std::vector<HWND> Main(const std::function<bool(DWORD process)>& match)
	{
		return List([&match](HWND window) { return IsWindowVisible(window) && GetWindow(window, GW_OWNER) == nullptr && match(Process(window)) && IsTitled(window) && IsOwn(window); });
	}

	static std::vector<HWND> List(const std::function<bool(HWND window)>& match)
	{
		Search search = { match, {} };
		EnumWindows(Visit, reinterpret_cast<LPARAM>(&search));
		return search.found;
	}

private:
	// GetWindowTextLengthW asks the thread of the window. Telegram and other Qt programs open a link on a second thread while that one waits for it, so both would wait forever.
	static bool IsTitled(HWND window)
	{
		wchar_t title[2] = {};
		return InternalGetWindowText(window, title, ARRAYSIZE(title)) > 0;
	}

	struct Search
	{
		const std::function<bool(HWND window)>& match;
		std::vector<HWND> found;
	};

	static BOOL CALLBACK Visit(HWND window, LPARAM state)
	{
		Search& search = *reinterpret_cast<Search*>(state);
		if (search.match(window)) search.found.push_back(window);
		return TRUE;
	}
};

// All running programs at one moment.
class Programs
{
public:
	Programs()
	{
		HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
		if (snapshot == INVALID_HANDLE_VALUE) return;
		PROCESSENTRY32W entry = {};
		entry.dwSize = sizeof(entry);
		for (BOOL more = Process32FirstW(snapshot, &entry); more; more = Process32NextW(snapshot, &entry)) list[entry.th32ProcessID] = { entry.th32ParentProcessID, entry.szExeFile };
		CloseHandle(snapshot);
	}

	// This program and the ones that started it, nearest first.
	std::vector<DWORD> Line() const
	{
		std::vector<DWORD> line;
		DWORD process = GetCurrentProcessId();
		for (auto found = list.find(process); process != 0 && found != list.end() && std::find(line.begin(), line.end(), process) == line.end(); found = list.find(process))
		{
			line.push_back(process);
			process = found->second.parent;
		}
		return line;
	}

	// Other running programs with this name.
	std::vector<DWORD> Copies(const std::wstring& name) const
	{
		std::vector<DWORD> copies;
		for (const auto& [process, program] : list) if (process != GetCurrentProcessId() && _wcsicmp(program.name.c_str(), name.c_str()) == 0) copies.push_back(process);
		return copies;
	}

	// Edge and its test versions have the same name, so the files are compared. A name without a folder fits every copy.
	static bool IsFrom(DWORD process, const std::wstring& path)
	{
		std::wstring own(32768, L'\0');
		DWORD size = static_cast<DWORD>(own.size());
		HANDLE handle = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, process);
		bool known = handle != nullptr && QueryFullProcessImageNameW(handle, 0, own.data(), &size);
		if (handle != nullptr) CloseHandle(handle);
		own.resize(known ? size : 0);
		std::error_code error;
		return path.find(L'\\') == std::wstring::npos || !known || std::filesystem::equivalent(own, path, error) || error;
	}

	static std::wstring Name()
	{
		std::wstring path(32768, L'\0');
		path.resize(GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size())));
		return path.substr(path.rfind(L'\\') + 1);
	}

private:
	struct Program
	{
		DWORD parent;
		std::wstring name;
	};

	std::map<DWORD, Program> list;
};

// The hidden window of a console. A terminal makes itself its owner.
class Console
{
public:
	static constexpr const wchar_t* CLASS = L"PseudoConsoleWindow";

	// The terminal window that shows the console, or null.
	static HWND Terminal(HWND console)
	{
		HWND owner = console == nullptr ? nullptr : GetAncestor(console, GA_ROOTOWNER);
		return owner == console ? nullptr : owner;
	}

	static HWND Of(HWND terminal)
	{
		HWND console = nullptr;
		while ((console = FindWindowExW(nullptr, console, CLASS, nullptr)) != nullptr) if (Terminal(console) == terminal) return console;
		return nullptr;
	}

	// Whether some program works in a terminal on a desktop you are not viewing.
	static bool IsAnyAway()
	{
		HWND console = nullptr;
		while ((console = FindWindowExW(nullptr, console, CLASS, nullptr)) != nullptr) if (HWND terminal = Terminal(console); terminal != nullptr && Window::IsAway(terminal)) return true;
		return false;
	}

	// The console came from the program that started this one.
	static bool IsInherited()
	{
		DWORD process = 0;
		return GetConsoleProcessList(&process, 1) > 1;
	}
};

// The window a program was opened from. Null means in front of you.
class Opener
{
public:
	// Environment variables reach every program started later, also when the programs between them are gone.
	static void Pass(HWND opener)
	{
		if (opener == nullptr) SetEnvironmentVariableW(NAME, nullptr);
		else SetEnvironmentVariableW(NAME, (std::to_wstring(HandleToULong(opener)) + L" " + std::to_wstring(Window::Process(opener))).c_str());
	}

	// Who opens a program that is started by the first one in the line, or nothing when Windows started it for someone else.
	static std::optional<HWND> Find(const std::vector<DWORD>& line, HWND console)
	{
		DWORD parent = line.empty() ? 0 : line[0];
		HWND active = GetForegroundWindow();
		bool direct = active != nullptr && parent != 0 && Window::Process(active) == parent;
		if (parent != 0 && parent == Window::Process(GetShellWindow())) return direct && IsFolder(active) ? active : nullptr;
		if (HWND terminal = Console::Terminal(console); terminal != nullptr) return terminal;
		if (direct) return GetAncestor(active, GA_ROOTOWNER);
		if (HWND passed = Read(); passed != nullptr) return passed;
		for (size_t index = 0; index < line.size() && line[index] != Window::Process(GetShellWindow()); index++)
		{
			std::vector<HWND> windows = Window::Main([&line, index](DWORD process) { return process == line[index]; });
			if (!windows.empty()) return windows.front();
		}
		return std::nullopt;
	}

private:
	static constexpr const wchar_t* NAME = L"RESPECT_THE_OPENER";

	static HWND Read()
	{
		wchar_t text[32] = {};
		if (GetEnvironmentVariableW(NAME, text, ARRAYSIZE(text)) == 0) return nullptr;
		wchar_t* rest = nullptr;
		HWND window = static_cast<HWND>(ULongToHandle(wcstoul(text, &rest, 10)));
		// Windows reuses the numbers of closed windows.
		return IsWindow(window) && Window::Process(window) == wcstoul(rest, nullptr, 10) ? window : nullptr;
	}

	static bool IsFolder(HWND window)
	{
		wchar_t name[32] = {};
		GetClassNameW(window, name, ARRAYSIZE(name));
		return wcscmp(name, L"CabinetWClass") == 0;
	}
};

// A note on a window of another program: its next window is opened from here. A note for a Store app also names the app.
class Note
{
public:
	static void Leave(HWND window, HWND opener, const std::wstring& app = {})
	{
		SetPropW(window, (TIME + app).c_str(), ULongToHandle(GetTickCount()));
		SetPropW(window, (NAME + app).c_str(), opener == nullptr ? ULongToHandle(HERE) : opener);
	}

	static void Remove(HWND window, const std::wstring& app = {})
	{
		RemovePropW(window, (NAME + app).c_str());
		RemovePropW(window, (TIME + app).c_str());
	}

	static bool Has(HWND window, const std::wstring& app = {})
	{
		return GetPropW(window, (NAME + app).c_str()) != nullptr && GetTickCount() - HandleToULong(GetPropW(window, (TIME + app).c_str())) < 10000;
	}

	static HWND Read(HWND window, const std::wstring& app = {})
	{
		HWND opener = static_cast<HWND>(GetPropW(window, (NAME + app).c_str()));
		return HandleToULong(opener) == HERE || !IsWindow(opener) ? nullptr : opener;
	}

private:
	inline static const std::wstring& NAME = *new std::wstring(L"RespectTheOpener.Opener");
	inline static const std::wstring& TIME = *new std::wstring(L"RespectTheOpener.Time");
	static constexpr ULONG HERE = 1;
};

// Apps from the Microsoft Store. Windows starts them itself, so the note for them waits on the desktop's window, which always exists.
class Store
{
public:
	// The program is about to open this file, link or app.
	static void Leave(LPCWSTR file, const std::function<HWND()>& find)
	{
		std::wstring app = Target(file);
		if (app.empty()) return;
		HWND opener = find();
		for (const std::wstring& name : { app, ANY }) Note::Leave(GetShellWindow(), opener, name);
	}

	// Who asked for the app that shows this window, or nothing when it is not a Store app or nobody left a note.
	static std::optional<HWND> Read(HWND window)
	{
		std::wstring app = App(window);
		if (app.empty() || !Note::Has(GetShellWindow(), app)) return std::nullopt;
		return Note::Read(GetShellWindow(), app);
	}

	static void Finish(HWND window)
	{
		std::wstring app = App(window);
		if (!app.empty()) for (const std::wstring& name : { app, ANY }) Note::Remove(GetShellWindow(), name);
	}

	static bool IsFrame()
	{
		return framing;
	}

	// A web app has its own window, but the browser never puts a link into it. Its id has a "_", which the id of a browser never has, unless the browser itself comes from the Store.
	static bool IsWebApp(HWND window)
	{
		std::wstring id = Id(window);
		if (id.find(L'_') == std::wstring::npos) return false;
		wchar_t own[MAX_PATH] = {};
		UINT32 length = ARRAYSIZE(own);
		HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, Window::Process(window));
		bool packaged = process != nullptr && GetApplicationUserModelId(process, &length, own) == ERROR_SUCCESS;
		if (process != nullptr) CloseHandle(process);
		return !packaged || id != own;
	}

private:
	// The shared frame can show a window before it knows whose it is.
	inline static const std::wstring& ANY = *new std::wstring(L".Any");
	// One Windows program shows the windows of all apps that have none of their own.
	inline static bool framing = _wcsicmp(Programs::Name().c_str(), L"ApplicationFrameHost.exe") == 0;

	static std::wstring Family(const std::wstring& id)
	{
		size_t end = id.find(L'!');
		return end == std::wstring::npos ? L"" : L"." + id.substr(0, end);
	}

	static std::wstring Target(LPCWSTR file)
	{
		static constexpr wchar_t FOLDER[] = L"shell:AppsFolder\\";
		if (file == nullptr) return {};
		if (_wcsnicmp(file, FOLDER, ARRAYSIZE(FOLDER) - 1) == 0) return Family(file + ARRAYSIZE(FOLDER) - 1);
		std::wstring scheme(file, wcscspn(file, L":\\/"));
		// One letter before the colon is a drive.
		bool link = scheme.size() > 1 && file[scheme.size()] == L':';
		wchar_t id[256] = {};
		DWORD size = ARRAYSIZE(id);
		if (FAILED(AssocQueryStringW(link ? ASSOCF_IS_PROTOCOL : ASSOCF_NONE, ASSOCSTR_APPID, link ? scheme.c_str() : PathFindExtensionW(file), nullptr, id, &size))) return {};
		return Family(id);
	}

	static std::wstring App(HWND window)
	{
		if (!framing) return Own();
		std::wstring app = Family(Id(window));
		return app.empty() || !Note::Has(GetShellWindow(), app) ? ANY : app;
	}

	// An app inside the shared frame does not place its window itself.
	static std::wstring Own()
	{
		DWORD inside = 0, size = sizeof(inside);
		wchar_t name[128] = {};
		UINT32 length = ARRAYSIZE(name);
		if (!GetTokenInformation(GetCurrentProcessToken(), TokenIsAppContainer, &inside, sizeof(inside), &size) || inside != 0) return {};
		return GetCurrentPackageFamilyName(&length, name) == ERROR_SUCCESS ? L"." + std::wstring(name) : L"";
	}

	static std::wstring Id(HWND window)
	{
		IPropertyStore* store = nullptr;
		if (window == nullptr || FAILED(SHGetPropertyStoreForWindow(window, IID_PPV_ARGS(&store)))) return {};
		PROPVARIANT value = {};
		std::wstring id = SUCCEEDED(store->GetValue(PKEY_AppUserModel_ID, &value)) && value.vt == VT_LPWSTR ? value.pwszVal : L"";
		PropVariantClear(&value);
		store->Release();
		return id;
	}
};

// Windows' own service for virtual desktops. It moves only windows of the calling program.
class Desktops
{
public:
	Desktops() : entered(SUCCEEDED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)))
	{
		if (FAILED(CoCreateInstance(CLSID_VirtualDesktopManager, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&manager)))) manager = nullptr;
	}

	Desktops(const Desktops&) = delete;
	Desktops& operator=(const Desktops&) = delete;

	~Desktops()
	{
		if (manager != nullptr) manager->Release();
		if (entered) CoUninitialize();
	}

	bool IsTogether(HWND window, HWND other) const
	{
		GUID first = {}, second = {};
		return manager != nullptr && SUCCEEDED(manager->GetWindowDesktopId(window, &first)) && SUCCEEDED(manager->GetWindowDesktopId(other, &second)) && first == second;
	}

	bool Join(HWND window, HWND other) const
	{
		GUID desktop = {};
		return manager != nullptr && SUCCEEDED(manager->GetWindowDesktopId(other, &desktop)) && SUCCEEDED(manager->MoveWindowToDesktop(window, desktop));
	}

private:
	IVirtualDesktopManager* manager = nullptr;
	bool entered;
};

// While it lives, the window is invisible and cannot become active.
class Curtain
{
public:
	explicit Curtain(HWND window) : window(window), active(GetForegroundWindow())
	{
		Cloak(TRUE);
		SetPropW(window, NAME, reinterpret_cast<HANDLE>(1));
		hook = SetWindowsHookExW(WH_CBT, Guard, nullptr, GetCurrentThreadId());
	}

	Curtain(const Curtain&) = delete;
	Curtain& operator=(const Curtain&) = delete;

	~Curtain()
	{
		if (hook != nullptr) UnhookWindowsHookEx(hook);
		RemovePropW(window, NAME);
		Cloak(FALSE);
	}

	// A refused window leaves no window active, and your typing would go nowhere.
	void Return() const
	{
		if (GetForegroundWindow() == nullptr && active != nullptr) SetForegroundWindow(active);
	}

	// Windows takes the window off your desktop a moment after it is shown.
	void Wait() const
	{
		for (int round = 0; round < 40 && IsWindowVisible(window) && !Window::IsAway(window); round++) Sleep(5);
	}

private:
	static constexpr const wchar_t* NAME = L"RespectTheOpener.Curtain";

	HWND window;
	HWND active;
	HHOOK hook;

	void Cloak(BOOL on) const
	{
		DwmSetWindowAttribute(window, DWMWA_CLOAK, &on, sizeof(on));
	}

	static LRESULT CALLBACK Guard(int code, WPARAM first, LPARAM second)
	{
		if (code == HCBT_ACTIVATE && GetPropW(reinterpret_cast<HWND>(first), NAME) != nullptr) return 1;
		return CallNextHookEx(nullptr, code, first, second);
	}
};

// Explorer has your normal rights, and what it starts gets them too, also when this program runs as administrator or for another account.
class Explorer
{
public:
	// Below zero for a restricted program, above zero for an administrator.
	static int Rights()
	{
		alignas(TOKEN_MANDATORY_LABEL) BYTE data[sizeof(TOKEN_MANDATORY_LABEL) + SECURITY_MAX_SID_SIZE] = {};
		DWORD size = 0;
		if (!GetTokenInformation(GetCurrentProcessToken(), TokenIntegrityLevel, data, sizeof(data), &size)) return -1;
		PSID label = reinterpret_cast<TOKEN_MANDATORY_LABEL*>(data)->Label.Sid;
		DWORD level = *GetSidSubAuthority(label, *GetSidSubAuthorityCount(label) - 1);
		return level >= SECURITY_MANDATORY_HIGH_RID ? 1 : level < SECURITY_MANDATORY_MEDIUM_RID ? -1 : 0;
	}

	// The program finds its opener in a note, because Explorer starts it.
	static bool Start(const std::wstring& program, const std::wstring& options, HWND opener)
	{
		const std::wstring name = Name(program);
		Note::Leave(GetShellWindow(), opener, name);
		AllowSetForegroundWindow(Window::Process(GetShellWindow()));
		bool entered = SUCCEEDED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)), good = SUCCEEDED(Ask(program, options));
		if (entered) CoUninitialize();
		if (!good) Note::Remove(GetShellWindow(), name);
		return good;
	}

	// Who asked Explorer to start this program, or nothing.
	static std::optional<HWND> Take()
	{
		const std::wstring name = Name(Programs::Name());
		if (!Note::Has(GetShellWindow(), name)) return std::nullopt;
		HWND opener = Note::Read(GetShellWindow(), name);
		Note::Remove(GetShellWindow(), name);
		return opener;
	}

private:
	static std::wstring Name(const std::wstring& path)
	{
		return L"." + path.substr(path.rfind(L'\\') + 1);
	}

	static HRESULT Ask(const std::wstring& program, const std::wstring& options)
	{
		winrt::com_ptr<IShellWindows> windows;
		winrt::com_ptr<IDispatch> desktop, background, application;
		winrt::com_ptr<IShellBrowser> browser;
		winrt::com_ptr<IShellView> view;
		VARIANT place = {}, empty = {};
		place.vt = VT_I4;
		place.lVal = CSIDL_DESKTOP;
		long window = 0;
		HRESULT result = CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(windows.put()));
		if (SUCCEEDED(result)) result = windows->FindWindowSW(&place, &empty, SWC_DESKTOP, &window, SWFO_NEEDDISPATCH, desktop.put());
		if (SUCCEEDED(result)) result = IUnknown_QueryService(desktop.get(), SID_STopLevelBrowser, IID_PPV_ARGS(browser.put()));
		if (SUCCEEDED(result)) result = browser->QueryActiveShellView(view.put());
		if (SUCCEEDED(result)) result = view->GetItemObject(SVGIO_BACKGROUND, IID_PPV_ARGS(background.put()));
		winrt::com_ptr<IShellFolderViewDual> folder = SUCCEEDED(result) ? background.try_as<IShellFolderViewDual>() : nullptr;
		if (folder == nullptr || FAILED(folder->get_Application(application.put()))) return E_FAIL;
		winrt::com_ptr<IShellDispatch2> shell = application.try_as<IShellDispatch2>();
		if (shell == nullptr) return E_FAIL;
		VARIANT text = {};
		text.vt = VT_BSTR;
		text.bstrVal = SysAllocString(options.c_str());
		BSTR file = SysAllocString(program.c_str());
		result = shell->ShellExecute(file, text, empty, empty, empty);
		SysFreeString(file);
		SysFreeString(text.bstrVal);
		return result;
	}
};

// This program: where it was opened from, and where its windows belong.
class Launch
{
public:
	static void Read()
	{
		opened = !Windows().empty();
		Programs programs;
		std::vector<DWORD> line = programs.Line();
		line.erase(line.begin(), line.begin() + std::min<size_t>(line.size(), 1));
		std::optional<HWND> found = Explorer::Take().or_else([&line] { return Opener::Find(line, Console::IsInherited() ? GetConsoleWindow() : nullptr); });
		std::vector<DWORD> copies = programs.Copies(Programs::Name());
		opener = found.or_else([] { return Store::Read(nullptr); }).or_else([&copies] { return std::optional<HWND>(Take(copies)); }).value();
		Opener::Pass(opener);
		if (HWND console = GetConsoleWindow(); console != nullptr)
		{
			if (!Note::Has(console)) Note::Leave(console, opener);
			return;
		}
		if (found.has_value() && !opened) Tell(copies);
	}

	// Where a new window of this program belongs. Null means in front of you.
	static HWND Home(HWND window)
	{
		if (HWND note = Noted(); note != nullptr) return Note::Read(note);
		if (std::optional<HWND> found = Store::Read(window); found.has_value()) return *found;
		bool starting = GetTickCount64() - begin < 60000;
		if (!opened && starting) return opener;
		// Shown again, such as from the tray by a key. Some programs also hide and show their window while they start.
		if (!starting && GetPropW(window, PLACED) != nullptr) return nullptr;
		DWORD own = GetCurrentProcessId(), active = Window::Process(GetForegroundWindow());
		// You opened it: from this program, the taskbar, the tray or a key such as Win+E.
		if (DWORD shell = Window::Process(GetShellWindow()); active == own || active == shell || own == shell || IsAsked()) return nullptr;
		std::vector<HWND> others = Windows();
		std::erase(others, window);
		if (others.empty()) return IsWindow(opener) ? opener : nullptr;
		return std::all_of(others.begin(), others.end(), Window::IsAway) ? others.front() : nullptr;
	}

	// The next window of this program is opened by the program itself.
	static void Finish(HWND window)
	{
		if (HWND note = Noted(); note != nullptr) Note::Remove(note);
		if (!opened.exchange(true)) for (HWND other : told) Note::Remove(other);
		Store::Finish(window);
		SetPropW(window, PLACED, reinterpret_cast<HANDLE>(1));
		Opener::Pass(window);
	}

private:
	static constexpr const wchar_t* PLACED = L"RespectTheOpener.Placed";

	inline static HWND opener = nullptr;
	// Windows of one program can open on several threads at once.
	inline static std::atomic<bool> opened = false;
	inline static ULONGLONG begin = GetTickCount64();
	inline static std::vector<HWND> told;

	// Windows lets a program come to the front when your last key or click was for it, such as its hotkey. It also lets a program that just started, and every program after a long pause, so only a key or click since the start counts.
	static bool IsAsked()
	{
		DWORD pause = 0;
		LASTINPUTINFO input = { sizeof(input), 0 };
		return GetForegroundWindow() != nullptr && SystemParametersInfoW(SPI_GETFOREGROUNDLOCKTIMEOUT, 0, &pause, 0) && GetLastInputInfo(&input) && GetTickCount() - input.dwTime < std::min<ULONGLONG>(pause, GetTickCount64() - begin) && AllowSetForegroundWindow(GetCurrentProcessId());
	}

	static std::vector<HWND> Windows()
	{
		return Window::Main([](DWORD process) { return process == GetCurrentProcessId(); });
	}

	// Windows can start a new copy for a request that another copy brought, as it does for folders. The note waits on the older copies.
	static HWND Take(const std::vector<DWORD>& copies)
	{
		std::vector<HWND> notes = Window::List([&copies](HWND window) { return Note::Has(window) && std::find(copies.begin(), copies.end(), Window::Process(window)) != copies.end(); });
		HWND found = notes.empty() ? nullptr : Note::Read(notes.front());
		for (HWND window : notes) Note::Remove(window);
		return found;
	}

	static HWND Noted()
	{
		DWORD own = GetCurrentProcessId();
		std::vector<HWND> notes = Window::List([own](HWND window) { return Window::Process(window) == own && Note::Has(window); });
		return notes.empty() ? nullptr : notes.front();
	}

	// A program that is already running often takes the request over and opens the window itself.
	static void Tell(std::vector<DWORD> copies)
	{
		told = Window::List([&copies](HWND window) { return std::erase(copies, Window::Process(window)) > 0; });
		for (HWND window : told) Note::Leave(window, opener);
	}
};

// A program that is about to be started. Its command is changed before it starts, because many programs read it before a mod is loaded into them.
class Request
{
public:
	// The command with the program's option for a new window, or empty when it stays as it is.
	static std::wstring Extend(LPCWSTR application, LPCWSTR command, DWORD flags, LPCVOID environment)
	{
		if (command == nullptr) return {};
		int count = 0;
		LPWSTR* parts = CommandLineToArgvW(command, &count);
		if (parts == nullptr) return {};
		std::wstring name = application != nullptr ? application : parts[0];
		// The command names something to open, not only options.
		bool opening = std::any_of(parts + std::min(count, 1), parts + count, [](LPCWSTR part) { return part[0] != L'-' && part[0] != L'\0'; });
		bool script = count > 1 && std::wstring_view(parts[1]).ends_with(L".js") && IsScript(flags, environment);
		LocalFree(parts);
		std::wstring option = opening ? Option(name) : L"", line = command;
		if (option.empty() || line.find(option) != std::wstring::npos || line.find(L" --type=") != std::wstring::npos || script || !IsNeeded(name)) return {};
		size_t end = line[0] == L'"' ? line.find(L'"', 1) : line.find(L' ');
		if (end == std::wstring::npos) return {};
		return line.insert(line[0] == L'"' ? end + 1 : end, L" " + option);
	}

	// The option for a new window when this program would put what it opens into a window elsewhere, or empty.
	static std::wstring Needed(const std::wstring& path)
	{
		std::wstring option = Option(path);
		return !option.empty() && IsNeeded(path) ? option : L"";
	}

private:
	// The command "code" runs Code.exe as Node.js, which refuses the options of the editor. The editor that it starts then gets the option.
	static bool IsScript(DWORD flags, LPCVOID environment)
	{
		if (environment == nullptr) return GetEnvironmentVariableW(L"ELECTRON_RUN_AS_NODE", nullptr, 0) != 0;
		if ((flags & CREATE_UNICODE_ENVIRONMENT) != 0) return Has(static_cast<const wchar_t*>(environment), std::wstring_view(L"ELECTRON_RUN_AS_NODE="));
		return Has(static_cast<const char*>(environment), std::string_view("ELECTRON_RUN_AS_NODE="));
	}

	template <typename Letter>
	static bool Has(const Letter* block, std::basic_string_view<Letter> name)
	{
		for (std::basic_string_view<Letter> line = block; !line.empty(); line = line.data() + line.size() + 1) if (line.starts_with(name)) return true;
		return false;
	}

	static std::wstring Name(const std::wstring& path)
	{
		return path.substr(path.rfind(L'\\') + 1);
	}

	static bool IsNeeded(const std::wstring& path)
	{
		Programs programs;
		std::vector<DWORD> copies = programs.Copies(Name(path));
		HWND opener = Opener::Find(programs.Line(), GetConsoleWindow()).value_or(nullptr);
		std::vector<HWND> windows = Window::Main([&copies](DWORD process) { return std::find(copies.begin(), copies.end(), process) != copies.end(); });
		std::erase_if(windows, [&path](HWND window) { return !Programs::IsFrom(Window::Process(window), path) || Store::IsWebApp(window); });
		// The program itself looks only for a window on the desktop you are viewing.
		return !windows.empty() && ((opener != nullptr && Window::IsAway(opener)) || std::all_of(windows.begin(), windows.end(), Window::IsAway));
	}

	static std::wstring Option(const std::wstring& path)
	{
		std::wstring program = Name(path);
		for (int index = 0;; index++)
		{
			auto name = WindhawkUtils::StringSetting::make(L"programs[%d].name", index);
			if (*name.get() == L'\0') return {};
			if (_wcsicmp(name.get(), program.c_str()) == 0) return WindhawkUtils::StringSetting::make(L"programs[%d].option", index).get();
		}
	}
};

// A web link and the browser for it.
class Link
{
public:
	std::wstring program;
	std::wstring options;

	static std::optional<Link> Read(const SHELLEXECUTEINFOW& request)
	{
		static constexpr ULONG OTHER = SEE_MASK_CLASSNAME | SEE_MASK_CLASSKEY | SEE_MASK_INVOKEIDLIST;
		if (request.cbSize != sizeof(request) || request.lpFile == nullptr || (request.fMask & OTHER) != 0) return std::nullopt;
		if (request.lpVerb != nullptr && request.lpVerb[0] != L'\0' && _wcsicmp(request.lpVerb, L"open") != 0) return std::nullopt;
		std::wstring address = request.lpFile;
		// Visual Studio Code and other Electron programs put the address in quotes.
		if (address.size() > 1 && address.front() == L'"' && address.back() == L'"') address = address.substr(1, address.size() - 2);
		std::wstring scheme = address.substr(0, address.find(L':'));
		if (_wcsicmp(scheme.c_str(), L"https") != 0 && _wcsicmp(scheme.c_str(), L"http") != 0) return std::nullopt;
		// Such an address could add options of its own to the command.
		if (std::any_of(address.begin(), address.end(), [](wchar_t letter) { return letter <= L' ' || letter == L'"'; })) return std::nullopt;
		std::wstring command = Ask(ASSOCSTR_COMMAND, scheme);
		std::wstring options = PathGetArgsW(command.c_str());
		size_t place = options.find(L"%1");
		if (place == std::wstring::npos) return std::nullopt;
		return Link{ Ask(ASSOCSTR_EXECUTABLE, scheme), options.replace(place, 2, address) };
	}

private:
	static std::wstring Ask(ASSOCSTR kind, const std::wstring& scheme)
	{
		wchar_t text[2048] = {};
		DWORD size = ARRAYSIZE(text);
		return SUCCEEDED(AssocQueryStringW(ASSOCF_IS_PROTOCOL | ASSOCF_NOTRUNCATE, kind, scheme.c_str(), L"open", text, &size)) ? text : L"";
	}
};

class Keeper
{
public:
	static bool Start()
	{
		if (IsHelper()) return false;
		// Windows Terminal shows consoles of other programs, so the program in the console says who opened it.
		hosting = _wcsicmp(Programs::Name().c_str(), L"WindowsTerminal.exe") == 0;
		consoling = _wcsicmp(Programs::Name().c_str(), L"conhost.exe") == 0 || _wcsicmp(Programs::Name().c_str(), L"OpenConsole.exe") == 0;
		Launch::Read();
		return Hook(Inner(L"kernelbase.dll", "CreateProcessW", CreateProcessW), Create, &createOriginal) && Hook(Inner(L"kernelbase.dll", "CreateProcessAsUserW", CreateProcessAsUserW), CreateAs, &asOriginal) && Hook(ShowWindow, Show, &showOriginal) && Hook(ShowWindowAsync, ShowLater, &laterOriginal) && Hook(SetWindowPos, Position, &positionOriginal) && Hook(SetWindowPlacement, Place, &placeOriginal) && Hook(CreateWindowExW, CreateWide, &wideOriginal) && Hook(CreateWindowExA, CreateNarrow, &narrowOriginal) && Hook(SetFocus, Focus, &focusOriginal) && Hook(SetActiveWindow, Activate, &activateOriginal) && Hook(SetForegroundWindow, Foreground, &foregroundOriginal) && Hook(Inner(L"windows.storage.dll", "ShellExecuteExW", ShellExecuteExW), Execute, &executeOriginal);
	}

	static void Stop()
	{
		std::lock_guard lock(gate);
		for (std::thread& decision : decisions) decision.join();
		std::vector<std::thread>().swap(decisions);
	}

private:
	using CreateFunction = BOOL WINAPI(LPCWSTR application, LPWSTR command, LPSECURITY_ATTRIBUTES process, LPSECURITY_ATTRIBUTES thread, BOOL inherit, DWORD flags, LPVOID environment, LPCWSTR folder, LPSTARTUPINFOW start, LPPROCESS_INFORMATION result);
	using AsFunction = BOOL WINAPI(HANDLE user, LPCWSTR application, LPWSTR command, LPSECURITY_ATTRIBUTES process, LPSECURITY_ATTRIBUTES thread, BOOL inherit, DWORD flags, LPVOID environment, LPCWSTR folder, LPSTARTUPINFOW start, LPPROCESS_INFORMATION result);
	using ShowFunction = BOOL WINAPI(HWND window, int command);
	using PositionFunction = BOOL WINAPI(HWND window, HWND after, int x, int y, int width, int height, UINT flags);
	using PlaceFunction = BOOL WINAPI(HWND window, const WINDOWPLACEMENT* placement);
	using WideFunction = HWND WINAPI(DWORD extended, LPCWSTR type, LPCWSTR title, DWORD style, int x, int y, int width, int height, HWND parent, HMENU menu, HINSTANCE module, LPVOID data);
	using NarrowFunction = HWND WINAPI(DWORD extended, LPCSTR type, LPCSTR title, DWORD style, int x, int y, int width, int height, HWND parent, HMENU menu, HINSTANCE module, LPVOID data);
	using FocusFunction = HWND WINAPI(HWND window);
	using ForegroundFunction = BOOL WINAPI(HWND window);
	using ExecuteFunction = BOOL WINAPI(SHELLEXECUTEINFOW* request);

	inline static CreateFunction* createOriginal = nullptr;
	inline static AsFunction* asOriginal = nullptr;
	inline static ShowFunction* showOriginal = nullptr;
	inline static ShowFunction* laterOriginal = nullptr;
	inline static PositionFunction* positionOriginal = nullptr;
	inline static PlaceFunction* placeOriginal = nullptr;
	inline static WideFunction* wideOriginal = nullptr;
	inline static NarrowFunction* narrowOriginal = nullptr;
	inline static FocusFunction* focusOriginal = nullptr;
	inline static FocusFunction* activateOriginal = nullptr;
	inline static ForegroundFunction* foregroundOriginal = nullptr;
	inline static ExecuteFunction* executeOriginal = nullptr;
	inline static bool hosting = false;
	inline static bool consoling = false;
	inline static std::mutex gate;
	// Never destroyed: a thread that still runs when the program ends would crash it.
	[[clang::no_destroy]] inline static std::vector<std::thread> decisions;

	// A service, or a part of a browser that never shows a window. Windhawk unloads the mod from it.
	static bool IsHelper()
	{
		DWORD session = 0;
		return (ProcessIdToSessionId(GetCurrentProcessId(), &session) && session == 0) || wcsstr(GetCommandLineW(), L" --type=") != nullptr;
	}

	template <typename Function>
	static bool Hook(Function* target, Function* replacement, Function** original)
	{
		return Wh_SetFunctionHook(reinterpret_cast<void*>(target), reinterpret_cast<void*>(replacement), reinterpret_cast<void**>(original));
	}

	static BOOL WINAPI Create(LPCWSTR application, LPWSTR command, LPSECURITY_ATTRIBUTES process, LPSECURITY_ATTRIBUTES thread, BOOL inherit, DWORD flags, LPVOID environment, LPCWSTR folder, LPSTARTUPINFOW start, LPPROCESS_INFORMATION result)
	{
		DWORD error = GetLastError();
		std::wstring line = Request::Extend(application, command, flags, environment);
		SetLastError(error);
		return createOriginal(application, line.empty() ? command : line.data(), process, thread, inherit, flags, environment, folder, start, result);
	}

	static BOOL WINAPI CreateAs(HANDLE user, LPCWSTR application, LPWSTR command, LPSECURITY_ATTRIBUTES process, LPSECURITY_ATTRIBUTES thread, BOOL inherit, DWORD flags, LPVOID environment, LPCWSTR folder, LPSTARTUPINFOW start, LPPROCESS_INFORMATION result)
	{
		DWORD error = GetLastError();
		std::wstring line = Request::Extend(application, command, flags, environment);
		SetLastError(error);
		return asOriginal(user, application, line.empty() ? command : line.data(), process, thread, inherit, flags, environment, folder, start, result);
	}

	static BOOL WINAPI Execute(SHELLEXECUTEINFOW* request)
	{
		DWORD error = GetLastError();
		if (request != nullptr) Store::Leave(request->lpFile, [] { return Opener::Find(Programs().Line(), GetConsoleWindow()).value_or(nullptr); });
		bool opened = request != nullptr && Browse(*request);
		SetLastError(error);
		return opened || executeOriginal(request);
	}

	// Windows gives a web link to OpenWith.exe, which starts the browser before the mod is inside it. So the browser is started from here.
	static bool Browse(SHELLEXECUTEINFOW& request)
	{
		std::optional<Link> link = Link::Read(request);
		std::wstring option = link.has_value() ? Request::Needed(link->program) : L"";
		if (option.empty()) return false;
		std::wstring options = option + L" " + link->options;
		// A browser started from here gets the rights of this program: too few from a restricted one, too many from an administrator.
		int rights = Explorer::Rights();
		if (rights < 0) return false;
		if (rights > 0)
		{
			if (!Explorer::Start(link->program, options, Opener::Find(Programs().Line(), GetConsoleWindow()).value_or(nullptr))) return false;
			request.hInstApp = reinterpret_cast<HINSTANCE>(42);
			return true;
		}
		SHELLEXECUTEINFOW direct = request;
		direct.fMask |= SEE_MASK_FLAG_NO_UI;
		direct.lpFile = link->program.c_str();
		direct.lpParameters = options.c_str();
		if (!executeOriginal(&direct)) return false;
		request.hInstApp = direct.hInstApp;
		request.hProcess = direct.hProcess;
		return true;
	}

	// The public function only jumps to the one inside, and some programs, such as cmd.exe, call that one directly.
	template <typename Function>
	static Function* Inner(const wchar_t* library, const char* name, Function* known)
	{
		HMODULE module = LoadLibraryExW(library, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
		FARPROC found = module == nullptr ? nullptr : GetProcAddress(module, name);
		return found == nullptr ? known : reinterpret_cast<Function*>(reinterpret_cast<void*>(found));
	}

	// A tool can show a window of another program, which is not its to place. A console window names the program inside it, not the one that shows it.
	static bool IsOpening(HWND window)
	{
		return !IsWindowVisible(window) && Window::IsOwn(window) && (consoling || Window::Process(window) == GetCurrentProcessId());
	}

	// A dialog belongs to its window. Windows keeps both on one desktop.
	static HWND Owner(HWND window)
	{
		HWND owner = GetWindow(window, GW_OWNER);
		return owner != nullptr && IsWindowVisible(owner) ? owner : nullptr;
	}

	// Shows a window for the first time, where it belongs.
	static BOOL Open(HWND window, const std::function<BOOL()>& show)
	{
		HWND owner = Owner(window);
		if (hosting && owner == nullptr) return Host(window, show);
		HWND home = owner != nullptr ? owner : Launch::Home(window);
		if (owner == nullptr) Launch::Finish(window);
		if (home == nullptr) return show();
		if (owner == nullptr) Enter(window, home);
		if (owner == nullptr && Store::IsFrame()) return Settle(window, home, show);
		if (!Window::IsAway(home) || (owner == nullptr && !Desktops().Join(window, home))) return show();
		Curtain curtain(window);
		BOOL result = show();
		curtain.Return();
		curtain.Wait();
		return result;
	}

	// Windows gives the frame of a Store app a desktop only after it is shown, and then again when the app is ready.
	static BOOL Settle(HWND window, HWND home, const std::function<BOOL()>& show)
	{
		if (!Window::IsAway(home)) return show();
		std::unique_ptr<Curtain> curtain = std::make_unique<Curtain>(window);
		BOOL result = show();
		curtain->Return();
		Follow(Hold, window, home, std::move(curtain));
		return result;
	}

	// Windows Terminal runs for days, so the finished threads go before a new one starts.
	template <typename... Arguments>
	static void Follow(Arguments&&... arguments)
	{
		std::lock_guard lock(gate);
		std::erase_if(decisions, [](std::thread& decision)
		{
			if (WaitForSingleObject(reinterpret_cast<HANDLE>(decision.native_handle()), 0) != WAIT_OBJECT_0) return false;
			decision.join();
			return true;
		});
		decisions.emplace_back(std::forward<Arguments>(arguments)...);
	}

	static void Hold(HWND window, HWND home, std::unique_ptr<Curtain>)
	{
		Desktops desktops;
		for (int round = 0; round < 200 && IsWindow(window) && IsWindow(home); round++)
		{
			if (!desktops.IsTogether(window, home)) desktops.Join(window, home);
			Sleep(10);
		}
	}

	// The console says who opened it only after the window is shown, so the window stays invisible until then.
	static BOOL Host(HWND window, const std::function<BOOL()>& show)
	{
		std::unique_ptr<Curtain> curtain = Console::IsAnyAway() ? std::make_unique<Curtain>(window) : nullptr;
		BOOL result = show();
		if (curtain != nullptr) curtain->Return();
		Follow(Decide, window, std::move(curtain));
		return result;
	}

	static void Decide(HWND window, std::unique_ptr<Curtain> curtain)
	{
		HWND console = nullptr;
		for (int round = 0; round < 100 && IsWindow(window) && (console = Console::Of(window)) == nullptr; round++) Sleep(10);
		// The program and its terminal start at the same time, so the note can come a moment later.
		for (int round = 0; round < 10 && console != nullptr && !Note::Has(console); round++) Sleep(10);
		HWND home = console != nullptr && Note::Has(console) ? Note::Read(console) : nullptr;
		bool moved = home != nullptr && home != window && Window::IsAway(home) && Desktops().Join(window, home);
		if (home != nullptr) Enter(window, home);
		if (curtain == nullptr) return;
		if (moved) curtain->Wait();
		curtain.reset();
		if (!moved) SetForegroundWindow(window);
	}

	// How far the window has to move to stand on the screen of its home, at the same place it had on its own screen.
	static POINT Way(const RECT& place, HMONITOR source, HWND home)
	{
		HMONITOR target = MonitorFromWindow(home, MONITOR_DEFAULTTONEAREST);
		MONITORINFO there = {};
		there.cbSize = sizeof(there);
		MONITORINFO here = there;
		if (target == source || !GetMonitorInfoW(target, &there) || !GetMonitorInfoW(source, &here)) return {};
		int x = there.rcWork.left + std::clamp<int>(place.left - here.rcWork.left, 0, std::max<int>(0, there.rcWork.right - there.rcWork.left - (place.right - place.left)));
		int y = there.rcWork.top + std::clamp<int>(place.top - here.rcWork.top, 0, std::max<int>(0, there.rcWork.bottom - there.rcWork.top - (place.bottom - place.top)));
		return { x - place.left, y - place.top };
	}

	static void Enter(HWND window, HWND home)
	{
		RECT place = {};
		if (!GetWindowRect(window, &place)) return;
		POINT way = Way(place, MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), home);
		if (way.x != 0 || way.y != 0) positionOriginal(window, nullptr, place.left + way.x, place.top + way.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
	}

	// Windows gives the keyboard to a dialog while it is still hidden, which would take your typing before the window is shown.
	static bool IsIntruding(HWND window)
	{
		HWND root = GetAncestor(window, GA_ROOT);
		if (root == nullptr || !IsOpening(root)) return false;
		HWND owner = Owner(root);
		// Whose console it is comes out later. If it is yours, it becomes active then.
		if (hosting && owner == nullptr) return Console::IsAnyAway();
		HWND home = owner != nullptr ? owner : Launch::Home(root);
		return home != nullptr && Window::IsAway(home);
	}

	static HWND WINAPI Focus(HWND window)
	{
		return IsIntruding(window) ? nullptr : focusOriginal(window);
	}

	static HWND WINAPI Activate(HWND window)
	{
		return IsIntruding(window) ? nullptr : activateOriginal(window);
	}

	static BOOL WINAPI Foreground(HWND window)
	{
		return IsIntruding(window) ? FALSE : foregroundOriginal(window);
	}

	static BOOL WINAPI Show(HWND window, int command)
	{
		if (command == SW_HIDE || !IsOpening(window)) return showOriginal(window, command);
		return Open(window, [window, command]() { return showOriginal(window, command); });
	}

	static BOOL WINAPI ShowLater(HWND window, int command)
	{
		return GetWindowThreadProcessId(window, nullptr) == GetCurrentThreadId() ? Show(window, command) : laterOriginal(window, command);
	}

	// Browsers show a maximized window this way. The placement names the screen, so it is changed too.
	static BOOL WINAPI Place(HWND window, const WINDOWPLACEMENT* placement)
	{
		if (placement == nullptr || placement->showCmd == SW_HIDE || !IsOpening(window)) return placeOriginal(window, placement);
		WINDOWPLACEMENT own = *placement;
		HWND home = hosting || Owner(window) != nullptr ? nullptr : Launch::Home(window);
		if (home != nullptr)
		{
			POINT way = Way(own.rcNormalPosition, MonitorFromRect(&own.rcNormalPosition, MONITOR_DEFAULTTONEAREST), home);
			OffsetRect(&own.rcNormalPosition, way.x, way.y);
		}
		return Open(window, [window, &own]() { return placeOriginal(window, &own); });
	}

	static BOOL WINAPI Position(HWND window, HWND after, int x, int y, int width, int height, UINT flags)
	{
		if (!IsOpening(window)) return positionOriginal(window, after, x, y, width, height, flags);
		// BringWindowToTop arrives here too and would activate the hidden window.
		if ((flags & SWP_SHOWWINDOW) == 0) return positionOriginal(window, after, x, y, width, height, (flags & SWP_NOACTIVATE) == 0 && IsIntruding(window) ? flags | SWP_NOACTIVATE : flags);
		BOOL result = positionOriginal(window, after, x, y, width, height, (flags & ~SWP_SHOWWINDOW) | SWP_NOACTIVATE);
		Show(window, (flags & SWP_NOACTIVATE) != 0 ? SW_SHOWNA : SW_SHOW);
		return result;
	}

	static int Command(DWORD style)
	{
		if ((style & WS_MAXIMIZE) != 0) return SW_SHOWMAXIMIZED;
		return (style & WS_MINIMIZE) != 0 ? SW_SHOWMINIMIZED : SW_SHOW;
	}

	// A window created visible would be seen before it could be moved, so it is created hidden and then shown.
	static HWND WINAPI CreateWide(DWORD extended, LPCWSTR type, LPCWSTR title, DWORD style, int x, int y, int width, int height, HWND parent, HMENU menu, HINSTANCE module, LPVOID data)
	{
		bool opening = (style & WS_VISIBLE) != 0 && Window::IsOwn(style, extended, parent);
		HWND window = wideOriginal(extended, type, title, opening ? style & ~WS_VISIBLE : style, x, y, width, height, parent, menu, module, data);
		if (opening && window != nullptr) Show(window, Command(style));
		return window;
	}

	static HWND WINAPI CreateNarrow(DWORD extended, LPCSTR type, LPCSTR title, DWORD style, int x, int y, int width, int height, HWND parent, HMENU menu, HINSTANCE module, LPVOID data)
	{
		bool opening = (style & WS_VISIBLE) != 0 && Window::IsOwn(style, extended, parent);
		HWND window = narrowOriginal(extended, type, title, opening ? style & ~WS_VISIBLE : style, x, y, width, height, parent, menu, module, data);
		if (opening && window != nullptr) Show(window, Command(style));
		return window;
	}
};

BOOL Wh_ModInit()
{
	return Keeper::Start();
}

void Wh_ModUninit()
{
	Keeper::Stop();
}
